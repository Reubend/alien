// [Alien pure view (go) | 103 fns, 0 structs | 0 effectful]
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

// Emit a 0xFD-prefixed SIMD128 memory instruction with (align, offset) memarg.
// local
func xaR5wVmem(sub any, align any, off any, acc any) any {
	return xaObjWasmUleb(off, xaObjWasmUleb(align, xaObjWasmSimd(sub, acc)))
}

// Emit v128.load align=0 offset=off.
// local
func xaR5wVld(off any, acc any) any {
	return xaR5wVmem(0, 0, off, acc)
}

// Emit v128.store align=0 offset=off.
// local
func xaR5wVst(off any, acc any) any {
	return xaR5wVmem(11, 0, off, acc)
}

// Emit v128.load32_zero align=0 offset=off (sub=92).
// local
func xaR5wVld32z(off any, acc any) any {
	return xaR5wVmem(92, 0, off, acc)
}

// Emit v128.load64_zero align=0 offset=off (sub=93).
// local
func xaR5wVld64z(off any, acc any) any {
	return xaR5wVmem(93, 0, off, acc)
}

// Emit v128.store16/32/64_lane (sub=89/90/91) align=0 offset=off lane=lane.
// local
func xaR5wVstLane(sub any, off any, lane any, acc any) any {
	return alCons(lane, xaR5wVmem(sub, 0, off, acc))
}

// Emit i8x16.shuffle (sub=13) with 16 lane bytes.
// local
func xaR5wShuf(lanes any, acc any) any {
	return xaObjWasmSimdBytes(13, lanes, acc)
}

// Emit v128.const with 16 raw immediate bytes.
// local
func xaR5wVconst(bs any, acc any) any {
	return xaObjWasmSimdBytes(12, bs, acc)
}

// Emit local.set dst (i32.wrap_i64 (local.get src)).
// local
func xaR5wWrap(src any, dst any, acc any) any {
	return xaBeWasmAsm(acc, lget(src), op(167), lset(dst))
}

// Emit local.set loc (i32.add (local.get loc) (i32.const imm)).
// local
func xaR5wAdd32(loc any, imm any, acc any) any {
	return xaBeWasmAsm(acc, lget(loc), i32(imm), op(106), lset(loc))
}

// Emit a list of n repeated valtype bytes onto acc.
// local
func xaR5wRep(n any, vt any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaR5wRep(alWrap((n - 1)), vt, alCons(vt, acc))
	}
}

// Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of i32 local `vloc` to [dp=local 6].
// Params/locals: 6=dp, 7=rp, 8=pp, 9=rb, 10=bpp, 11=done, vloc=pixel i32.
// local
func xaR5wPngStPx(vloc any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(10),
		i32(4),
		op(70),
		if_(64),
		lget(6),
		lget(vloc),
		op(54),
		xaObjWasmUleb(0),
		xaObjWasmUleb(0),
		else_(),
		lget(6),
		lget(vloc),
		op(59),
		xaObjWasmUleb(0),
		xaObjWasmUleb(0),
		lget(10),
		i32(3),
		op(70),
		if_(64),
		lget(6),
		lget(vloc),
		i32(16),
		op(118),
		op(58),
		xaObjWasmUleb(0),
		xaObjWasmUleb(2),
		end(),
		end(),
		lget(6),
		lget(10),
		op(106),
		lset(6),
		lget(7),
		lget(10),
		op(106),
		lset(7),
		lget(8),
		lget(10),
		op(106),
		lset(8),
		lget(11),
		lget(10),
		op(106),
		ltee(11),
		i32(4),
		op(106),
		lget(9),
		op(77),
		xaObjWasmBrIf(0),
	)
}

// Emit tight Wasm32 bpp=1 PNG unfilter loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, no pp load), Paeth (4).
// Uses i32 locals: 5=flt, 6=dp, 7=rp, 8=pp, 9=rb, 11=done, 12=cnt, 22=a, 23=c, 24=b, 25=pa/min, 26=pb, 27=pc, 28=pr.
// local
func xaR5wPngBpp1(acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(9),
		i32(0),
		op(74),
		if_(64),
		lget(5),
		i32(1),
		op(70),
		lget(5),
		i32(6),
		op(70),
		op(114),
		if_(64),
		i32(0),
		lset(22),
		lget(9),
		ltee(11),
		lset(12),
		xaObjWasmLoop(64),
		lget(6),
		lget(22),
		lget(7),
		mem(45, 0, 0),
		op(106),
		i32(255),
		op(113),
		ltee(22),
		mem(58, 0, 0),
		xaR5wAdd32(6, 1),
		xaR5wAdd32(7, 1),
		lget(12),
		i32(1),
		op(107),
		ltee(12),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		else_(),
		lget(5),
		i32(3),
		op(70),
		if_(64),
		i32(0),
		lset(22),
		lget(9),
		ltee(11),
		lset(12),
		xaObjWasmLoop(64),
		lget(6),
		lget(22),
		lget(8),
		mem(45, 0, 0),
		op(106),
		i32(1),
		op(118),
		lget(7),
		mem(45, 0, 0),
		op(106),
		i32(255),
		op(113),
		ltee(22),
		mem(58, 0, 0),
		xaR5wAdd32(6, 1),
		xaR5wAdd32(7, 1),
		xaR5wAdd32(8, 1),
		lget(12),
		i32(1),
		op(107),
		ltee(12),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		else_(),
		lget(5),
		i32(5),
		op(70),
		if_(64),
		i32(0),
		lset(22),
		lget(9),
		ltee(11),
		lset(12),
		xaObjWasmLoop(64),
		lget(6),
		lget(22),
		i32(1),
		op(118),
		lget(7),
		mem(45, 0, 0),
		op(106),
		i32(255),
		op(113),
		ltee(22),
		mem(58, 0, 0),
		xaR5wAdd32(6, 1),
		xaR5wAdd32(7, 1),
		lget(12),
		i32(1),
		op(107),
		ltee(12),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		else_(),
		lget(5),
		i32(4),
		op(70),
		if_(64),
		i32(0),
		lset(22),
		i32(0),
		lset(23),
		lget(9),
		ltee(11),
		lset(12),
		xaObjWasmLoop(64),
		lget(8),
		mem(45, 0, 0),
		ltee(24),
		lget(23),
		op(107),
		ltee(25),
		lget(22),
		lget(23),
		op(107),
		ltee(26),
		op(106),
		lset(27),
		lget(25),
		i32(0),
		op(72),
		if_(64),
		i32(0),
		lget(25),
		op(107),
		lset(25),
		end(),
		lget(26),
		i32(0),
		op(72),
		if_(64),
		i32(0),
		lget(26),
		op(107),
		lset(26),
		end(),
		lget(27),
		i32(0),
		op(72),
		if_(64),
		i32(0),
		lget(27),
		op(107),
		lset(27),
		end(),
		lget(22),
		lset(28),
		lget(26),
		lget(25),
		op(72),
		if_(64),
		lget(26),
		lset(25),
		lget(24),
		lset(28),
		end(),
		lget(27),
		lget(25),
		op(72),
		if_(64),
		lget(23),
		lset(28),
		end(),
		lget(6),
		lget(28),
		lget(7),
		mem(45, 0, 0),
		op(106),
		i32(255),
		op(113),
		ltee(22),
		mem(58, 0, 0),
		lget(24),
		lset(23),
		xaR5wAdd32(6, 1),
		xaR5wAdd32(7, 1),
		xaR5wAdd32(8, 1),
		lget(12),
		i32(1),
		op(107),
		ltee(12),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		end(),
		end(),
		end(),
		end(),
		end(),
	)
}

// Emit SIMD128 `rt_r5_png_unfilter_hw(fbm, dp, rp, pp, rb) -> done`.
// Accelerates Up (16B/iter across all bpp), bpp=1 tight loops, and bpp in {2, 3, 4} SIMD loops.
// local
func xaR5wPngUnfilterRec() any {
	body := xaBeWasmAsm(
		nil,
		xaR5wWrap(0, 5),
		xaR5wWrap(1, 6),
		xaR5wWrap(2, 7),
		xaR5wWrap(3, 8),
		xaR5wWrap(4, 9),
		lget(5),
		i32(4),
		op(118),
		i32(15),
		op(113),
		lset(10),
		lget(5),
		i32(15),
		op(113),
		lset(5),
		i32(0),
		lset(11),
		lget(5),
		i32(2),
		op(70),
		if_(64),
		lget(9),
		i32(16),
		op(79),
		if_(64),
		lget(9),
		i32(-16),
		op(113),
		ltee(11),
		lset(12),
		xaObjWasmLoop(64),
		lget(6),
		lget(7),
		xaR5wVld(0),
		lget(8),
		xaR5wVld(0),
		xaObjWasmSimd(110),
		xaR5wVst(0),
		xaR5wAdd32(6, 16),
		xaR5wAdd32(7, 16),
		xaR5wAdd32(8, 16),
		lget(12),
		i32(16),
		op(107),
		ltee(12),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		end(),
		else_(),
		lget(10),
		i32(1),
		op(70),
		if_(64),
		xaR5wPngBpp1(),
		else_(),
		lget(9),
		i32(4),
		op(79),
		lget(10),
		i32(2),
		op(70),
		lget(10),
		i32(3),
		op(70),
		op(114),
		lget(10),
		i32(4),
		op(70),
		op(114),
		op(113),
		if_(64),
		lget(5),
		i32(4),
		op(70),
		if_(64),
		i32(0),
		xaObjWasmSimd(17),
		ltee(13),
		lset(14),
		i32(255),
		xaObjWasmSimd(16),
		lset(21),
		xaObjWasmLoop(64),
		lget(7),
		xaR5wVld32z(0),
		xaObjWasmSimd(137),
		lset(15),
		lget(8),
		xaR5wVld32z(0),
		xaObjWasmSimd(137),
		lset(16),
		lget(16),
		lget(14),
		xaObjWasmSimd(145),
		ltee(17),
		lget(13),
		lget(14),
		xaObjWasmSimd(145),
		ltee(18),
		xaObjWasmSimd(142),
		xaObjWasmSimd(128),
		lset(19),
		lget(17),
		xaObjWasmSimd(128),
		lset(17),
		lget(18),
		xaObjWasmSimd(128),
		lset(18),
		lget(17),
		lget(18),
		xaObjWasmSimd(150),
		lget(19),
		xaObjWasmSimd(150),
		lset(20),
		lget(13),
		lget(16),
		lget(14),
		lget(18),
		lget(20),
		xaObjWasmSimd(45),
		xaObjWasmSimd(82),
		lget(17),
		lget(20),
		xaObjWasmSimd(45),
		xaObjWasmSimd(82),
		lget(15),
		xaObjWasmSimd(142),
		lget(21),
		xaObjWasmSimd(78),
		ltee(13),
		lget(13),
		xaObjWasmSimd(102),
		xaObjWasmSimdBytes(27, []any{0}),
		lset(12),
		lget(16),
		lset(14),
		xaR5wPngStPx(12),
		end(),
		else_(),
		lget(5),
		i32(1),
		op(70),
		lget(5),
		i32(6),
		op(70),
		op(114),
		if_(64),
		i32(0),
		xaObjWasmSimd(17),
		lset(13),
		xaObjWasmLoop(64),
		lget(13),
		lget(7),
		xaR5wVld32z(0),
		xaObjWasmSimd(110),
		ltee(13),
		xaObjWasmSimdBytes(27, []any{0}),
		lset(12),
		xaR5wPngStPx(12),
		end(),
		else_(),
		lget(5),
		i32(3),
		op(70),
		lget(5),
		i32(5),
		op(70),
		op(114),
		if_(64),
		i32(0),
		xaObjWasmSimd(17),
		ltee(13),
		lset(16),
		i32(1),
		xaObjWasmSimd(15),
		lset(21),
		xaObjWasmLoop(64),
		lget(5),
		i32(3),
		op(70),
		if_(64),
		lget(8),
		xaR5wVld32z(0),
		lset(16),
		end(),
		lget(13),
		lget(16),
		xaObjWasmSimd(123),
		lget(13),
		lget(16),
		xaObjWasmSimd(81),
		lget(21),
		xaObjWasmSimd(78),
		xaObjWasmSimd(113),
		lget(7),
		xaR5wVld32z(0),
		xaObjWasmSimd(110),
		ltee(13),
		xaObjWasmSimdBytes(27, []any{0}),
		lset(12),
		xaR5wPngStPx(12),
		end(),
		end(),
		end(),
		end(),
		end(),
		end(),
		end(),
		lget(11),
		op(173),
	)
	return []any{
		"rt_r5_png_unfilter_hw",
		xaR5wRep(5, 126, nil),
		[]any{126},
		xaR5wRep(8, 127, xaR5wRep(9, 123, xaR5wRep(7, 127, nil))),
		body,
	}
}

// Emit SIMD128 VP8L serial modes 5, 6, 10 (exact floor ~avgr_u(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
// Locals: 4=op, 5=dp, 6=pp, 7=px, 8=done, 9=cnt, 10=v_ff/v_L, 11=v_L/v_TL, 12=v_T, 13=v_TR/v_df, 14=v_tmp.
// local
func xaR5wVp8lExt(acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(4),
		i32(5),
		op(70),
		if_(64),
		i32(-1),
		xaObjWasmSimd(15),
		lset(10),
		lget(5),
		i32(4),
		op(107),
		xaR5wVld32z(0),
		lset(11),
		lget(7),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(5),
		lget(11),
		lget(10),
		xaObjWasmSimd(81),
		lget(6),
		xaR5wVld32z(8),
		lget(10),
		xaObjWasmSimd(81),
		xaObjWasmSimd(123),
		lget(6),
		xaR5wVld32z(4),
		lget(10),
		xaObjWasmSimd(81),
		xaObjWasmSimd(123),
		lget(10),
		xaObjWasmSimd(81),
		lget(5),
		xaR5wVld32z(0),
		xaObjWasmSimd(110),
		ltee(11),
		xaR5wVstLane(90, 0, 0),
		xaR5wAdd32(5, 4),
		xaR5wAdd32(6, 4),
		lget(9),
		i32(1),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		else_(),
		lget(4),
		i32(6),
		op(70),
		if_(64),
		i32(-1),
		xaObjWasmSimd(15),
		lset(10),
		lget(5),
		i32(4),
		op(107),
		xaR5wVld32z(0),
		lset(11),
		lget(7),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(5),
		lget(11),
		lget(10),
		xaObjWasmSimd(81),
		lget(6),
		xaR5wVld32z(0),
		lget(10),
		xaObjWasmSimd(81),
		xaObjWasmSimd(123),
		lget(10),
		xaObjWasmSimd(81),
		lget(5),
		xaR5wVld32z(0),
		xaObjWasmSimd(110),
		ltee(11),
		xaR5wVstLane(90, 0, 0),
		xaR5wAdd32(5, 4),
		xaR5wAdd32(6, 4),
		lget(9),
		i32(1),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		else_(),
		lget(4),
		i32(10),
		op(70),
		if_(64),
		i32(-1),
		xaObjWasmSimd(15),
		lset(10),
		lget(5),
		i32(4),
		op(107),
		xaR5wVld32z(0),
		lset(11),
		lget(7),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(5),
		lget(11),
		lget(10),
		xaObjWasmSimd(81),
		lget(6),
		xaR5wVld32z(0),
		lget(10),
		xaObjWasmSimd(81),
		xaObjWasmSimd(123),
		lget(6),
		xaR5wVld32z(4),
		lget(10),
		xaObjWasmSimd(81),
		lget(6),
		xaR5wVld32z(8),
		lget(10),
		xaObjWasmSimd(81),
		xaObjWasmSimd(123),
		xaObjWasmSimd(123),
		lget(10),
		xaObjWasmSimd(81),
		lget(5),
		xaR5wVld32z(0),
		xaObjWasmSimd(110),
		ltee(11),
		xaR5wVstLane(90, 0, 0),
		xaR5wAdd32(5, 4),
		xaR5wAdd32(6, 4),
		lget(9),
		i32(1),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		else_(),
		lget(4),
		i32(12),
		op(70),
		if_(64),
		lget(5),
		i32(4),
		op(107),
		xaR5wVld32z(0),
		lset(11),
		lget(7),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(5),
		lget(11),
		xaObjWasmSimd(137),
		lget(6),
		xaR5wVld32z(4),
		xaObjWasmSimd(137),
		xaObjWasmSimd(142),
		lget(6),
		xaR5wVld32z(0),
		xaObjWasmSimd(137),
		xaObjWasmSimd(145),
		ltee(12),
		lget(12),
		xaObjWasmSimd(102),
		lget(5),
		xaR5wVld32z(0),
		xaObjWasmSimd(110),
		ltee(11),
		xaR5wVstLane(90, 0, 0),
		xaR5wAdd32(5, 4),
		xaR5wAdd32(6, 4),
		lget(9),
		i32(1),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		else_(),
		lget(4),
		i32(13),
		op(70),
		if_(64),
		lget(5),
		i32(4),
		op(107),
		xaR5wVld32z(0),
		lset(11),
		lget(7),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(11),
		xaObjWasmSimd(137),
		lget(6),
		xaR5wVld32z(4),
		xaObjWasmSimd(137),
		xaObjWasmSimd(142),
		i32(1),
		xaObjWasmSimd(141),
		ltee(12),
		lget(6),
		xaR5wVld32z(0),
		xaObjWasmSimd(137),
		xaObjWasmSimd(145),
		ltee(13),
		lget(13),
		i32(15),
		xaObjWasmSimd(141),
		xaObjWasmSimd(142),
		i32(1),
		xaObjWasmSimd(140),
		lget(12),
		xaObjWasmSimd(142),
		lset(14),
		lget(5),
		lget(14),
		lget(14),
		xaObjWasmSimd(102),
		lget(5),
		xaR5wVld32z(0),
		xaObjWasmSimd(110),
		ltee(11),
		xaR5wVstLane(90, 0, 0),
		xaR5wAdd32(5, 4),
		xaR5wAdd32(6, 4),
		lget(9),
		i32(1),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		end(),
		end(),
		end(),
		end(),
		end(),
	)
}

// Emit SIMD128 `rt_r5_vp8l_xform_hw(opm, dp, pp, px) -> done`.
// Accelerates op 0, parallel ops 2/3/4/8/9 (4px/iter), and serial ops 5/6/10/12/13.
// local
func xaR5wVp8lXformRec() any {
	body := xaBeWasmAsm(
		nil,
		xaR5wWrap(0, 4),
		xaR5wWrap(1, 5),
		xaR5wWrap(2, 6),
		xaR5wWrap(3, 7),
		lget(4),
		i32(255),
		op(113),
		lset(4),
		i32(0),
		lset(8),
		lget(4),
		op(69),
		if_(64),
		lget(7),
		i32(4),
		op(79),
		if_(64),
		xaR5wVconst([]any{1, 255, 1, 255, 5, 255, 5, 255, 9, 255, 9, 255, 13, 255, 13, 255}),
		lset(10),
		lget(7),
		i32(-4),
		op(113),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(5),
		lget(5),
		xaR5wVld(0),
		ltee(11),
		lget(11),
		lget(10),
		xaObjWasmSimd(14),
		xaObjWasmSimd(110),
		xaR5wVst(0),
		xaR5wAdd32(5, 16),
		lget(9),
		i32(4),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		end(),
		else_(),
		lget(4),
		i32(14),
		op(70),
		if_(64),
		lget(7),
		i32(4),
		op(79),
		if_(64),
		lget(6),
		op(44),
		op(0),
		op(0),
		i32(65535),
		op(113),
		xaObjWasmSimd(17),
		lset(10),
		lget(6),
		op(44),
		op(0),
		op(1),
		i32(65535),
		op(113),
		xaObjWasmSimd(17),
		lset(11),
		lget(6),
		op(44),
		op(0),
		op(2),
		i32(65535),
		op(113),
		xaObjWasmSimd(17),
		lset(12),
		i32(16711680),
		xaObjWasmSimd(17),
		lset(13),
		i32(255),
		xaObjWasmSimd(17),
		lset(14),
		lget(7),
		i32(-4),
		op(113),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(5),
		xaR5wVld(0),
		ltee(15),
		i32(8),
		xaObjWasmSimd(140),
		ltee(16),
		lget(10),
		xaObjWasmSimd(149),
		i32(5),
		xaObjWasmSimd(140),
		i32(16),
		xaObjWasmSimd(171),
		lget(13),
		xaObjWasmSimd(78),
		lget(15),
		xaObjWasmSimd(110),
		lset(15),
		lget(5),
		lget(15),
		lget(16),
		lget(11),
		xaObjWasmSimd(149),
		i32(5),
		xaObjWasmSimd(140),
		lget(15),
		i32(8),
		xaObjWasmSimd(139),
		i32(8),
		xaObjWasmSimd(140),
		i32(16),
		xaObjWasmSimd(173),
		lget(12),
		xaObjWasmSimd(149),
		i32(5),
		xaObjWasmSimd(140),
		xaObjWasmSimd(142),
		lget(14),
		xaObjWasmSimd(78),
		xaObjWasmSimd(110),
		xaR5wVst(0),
		xaR5wAdd32(5, 16),
		lget(9),
		i32(4),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		end(),
		else_(),
		lget(4),
		i32(2),
		op(70),
		lget(4),
		i32(3),
		op(70),
		op(114),
		lget(4),
		i32(4),
		op(70),
		op(114),
		if_(64),
		lget(7),
		i32(4),
		op(79),
		if_(64),
		lget(4),
		i32(2),
		op(70),
		if_(64),
		xaR5wAdd32(6, 4),
		else_(),
		lget(4),
		i32(3),
		op(70),
		if_(64),
		xaR5wAdd32(6, 8),
		end(),
		end(),
		lget(7),
		i32(-4),
		op(113),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(5),
		lget(5),
		xaR5wVld(0),
		lget(6),
		xaR5wVld(0),
		xaObjWasmSimd(110),
		xaR5wVst(0),
		xaR5wAdd32(5, 16),
		xaR5wAdd32(6, 16),
		lget(9),
		i32(4),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		end(),
		else_(),
		lget(4),
		i32(8),
		op(70),
		lget(4),
		i32(9),
		op(70),
		op(114),
		if_(64),
		lget(7),
		i32(4),
		op(79),
		if_(64),
		lget(4),
		i32(9),
		op(70),
		if_(64),
		xaR5wAdd32(6, 4),
		end(),
		i32(1),
		xaObjWasmSimd(15),
		lset(10),
		lget(7),
		i32(-4),
		op(113),
		ltee(8),
		lset(9),
		xaObjWasmLoop(64),
		lget(6),
		xaR5wVld(0),
		lset(11),
		lget(6),
		xaR5wVld(4),
		lset(12),
		lget(5),
		lget(5),
		xaR5wVld(0),
		lget(11),
		lget(12),
		xaObjWasmSimd(123),
		lget(11),
		lget(12),
		xaObjWasmSimd(81),
		lget(10),
		xaObjWasmSimd(78),
		xaObjWasmSimd(113),
		xaObjWasmSimd(110),
		xaR5wVst(0),
		xaR5wAdd32(5, 16),
		xaR5wAdd32(6, 16),
		lget(9),
		i32(4),
		op(107),
		ltee(9),
		i32(0),
		op(74),
		xaObjWasmBrIf(0),
		end(),
		end(),
		else_(),
		xaR5wVp8lExt(),
		end(),
		end(),
		end(),
		end(),
		lget(8),
		op(173),
	)
	return []any{
		"rt_r5_vp8l_xform_hw",
		xaR5wRep(4, 126, nil),
		[]any{126},
		xaR5wRep(6, 127, xaR5wRep(7, 123, nil)),
		body,
	}
}

// Pack two signed 16-bit constants into one 32-bit word for i32x4.splat.
// local
func xaR5wP16(a any, b any) any {
	return (alMod((a + 65536), 65536) + (alMod((b + 65536), 65536) * 65536))
}

// Emit 8x8 i16 in-register transpose on v128 locals [base..base+7] using scratch [tmp..tmp+7].
// local
func xaR5wTr8x8I16(base any, tmp any, acc any) any {
	lo16 := []any{0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23}
	hi16 := []any{8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31}
	lo32 := []any{0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23}
	hi32 := []any{8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31}
	lo64 := []any{0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23}
	hi64 := []any{8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31}
	r0 := base
	r1 := (base + 1)
	r2 := (base + 2)
	r3 := (base + 3)
	r4 := (base + 4)
	r5 := (base + 5)
	r6 := (base + 6)
	r7 := (base + 7)
	t0 := tmp
	t1 := (tmp + 1)
	t2 := (tmp + 2)
	t3 := (tmp + 3)
	t4 := (tmp + 4)
	t5 := (tmp + 5)
	t6 := (tmp + 6)
	t7 := (tmp + 7)
	return xaBeWasmAsm(
		acc,
		lget(r0),
		lget(r1),
		xaR5wShuf(lo16),
		lset(t0),
		lget(r0),
		lget(r1),
		xaR5wShuf(hi16),
		lset(t1),
		lget(r2),
		lget(r3),
		xaR5wShuf(lo16),
		lset(t2),
		lget(r2),
		lget(r3),
		xaR5wShuf(hi16),
		lset(t3),
		lget(r4),
		lget(r5),
		xaR5wShuf(lo16),
		lset(t4),
		lget(r4),
		lget(r5),
		xaR5wShuf(hi16),
		lset(t5),
		lget(r6),
		lget(r7),
		xaR5wShuf(lo16),
		lset(t6),
		lget(r6),
		lget(r7),
		xaR5wShuf(hi16),
		lset(t7),
		lget(t0),
		lget(t2),
		xaR5wShuf(lo32),
		lset(r0),
		lget(t0),
		lget(t2),
		xaR5wShuf(hi32),
		lset(r1),
		lget(t1),
		lget(t3),
		xaR5wShuf(lo32),
		lset(r2),
		lget(t1),
		lget(t3),
		xaR5wShuf(hi32),
		lset(r3),
		lget(t4),
		lget(t6),
		xaR5wShuf(lo32),
		lset(r4),
		lget(t4),
		lget(t6),
		xaR5wShuf(hi32),
		lset(r5),
		lget(t5),
		lget(t7),
		xaR5wShuf(lo32),
		lset(r6),
		lget(t5),
		lget(t7),
		xaR5wShuf(hi32),
		lset(r7),
		lget(r0),
		lget(r4),
		xaR5wShuf(lo64),
		lset(t0),
		lget(r0),
		lget(r4),
		xaR5wShuf(hi64),
		lset(t1),
		lget(r1),
		lget(r5),
		xaR5wShuf(lo64),
		lset(t2),
		lget(r1),
		lget(r5),
		xaR5wShuf(hi64),
		lset(t3),
		lget(r2),
		lget(r6),
		xaR5wShuf(lo64),
		lset(t4),
		lget(r2),
		lget(r6),
		xaR5wShuf(hi64),
		lset(t5),
		lget(r3),
		lget(r7),
		xaR5wShuf(lo64),
		lset(t6),
		lget(r3),
		lget(r7),
		xaR5wShuf(hi64),
		lset(t7),
		lget(t0),
		lset(r0),
		lget(t1),
		lset(r1),
		lget(t2),
		lset(r2),
		lget(t3),
		lset(r3),
		lget(t4),
		lset(r4),
		lget(t5),
		lset(r5),
		lget(t6),
		lset(r6),
		lget(t7),
		lset(r7),
	)
}

// Push i32x4.dot_i16x8_s(pA, splat(cA)) + i32x4.dot_i16x8_s(pB, splat(cB)) onto Wasm stack.
// local
func xaR5wDot4(pa any, ca any, pb any, cb any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(pa),
		i32(ca),
		xaObjWasmSimd(17),
		xaObjWasmSimd(186),
		lget(pb),
		i32(cb),
		xaObjWasmSimd(17),
		xaObjWasmSimd(186),
		xaObjWasmSimd(174),
	)
}

// Store one IDCT 4-col half output lane k: hi-p=nil stores to t_k (18+k), hi-p=t narrows (t_k, hi_k) to r_k (10+k).
// local
func xaR5wIdctSt(hiP any, shift any, k any, tloc any, opSign any, sloc any, a any) any {
	if alTruthy(hiP) {
		return xaBeWasmAsm(
			a,
			lget((18 + k)),
			lget(tloc),
			lget(sloc),
			xaObjWasmSimd(opSign),
			i32(shift),
			xaObjWasmSimd(172),
			xaObjWasmSimd(133),
			lset((10 + k)),
		)
	} else {
		return xaBeWasmAsm(
			a,
			lget(tloc),
			lget(sloc),
			xaObjWasmSimd(opSign),
			i32(shift),
			xaObjWasmSimd(172),
			lset((18 + k)),
		)
	}
}

// Emit one 4-col IDCT half (hi-p=nil stores 8 i32x4 into t0..t7; hi-p=t narrows (t_k, hi_k) into r0..r7).
// Locals: r0..r7 at base (10..17), t0..t7 at tmp (18..25), e0..e7 at 26..33, p0..p3 at 34..37.
// local
func xaR5wIdctHalf(hiP any, bias any, shift any, acc any) any {
	shf := func() any { if alTruthy(hiP) { return []any{8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31} }; return []any{0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23} }()
	a0 := xaBeWasmAsm(
		acc,
		lget(10),
		lget(14),
		xaR5wShuf(shf),
		lset(34),
		lget(12),
		lget(16),
		xaR5wShuf(shf),
		lset(35),
		lget(17),
		lget(15),
		xaR5wShuf(shf),
		lset(36),
		lget(13),
		lget(11),
		xaR5wShuf(shf),
		lset(37),
		lget(34),
		i32(xaR5wP16(8192, 8192)),
		xaObjWasmSimd(17),
		xaObjWasmSimd(186),
		lset(30),
		lget(34),
		i32(xaR5wP16(8192, -8192)),
		xaObjWasmSimd(17),
		xaObjWasmSimd(186),
		lset(31),
		lget(35),
		i32(xaR5wP16(4433, -10704)),
		xaObjWasmSimd(17),
		xaObjWasmSimd(186),
		lset(32),
		lget(35),
		i32(xaR5wP16(10703, 4433)),
		xaObjWasmSimd(17),
		xaObjWasmSimd(186),
		lset(33),
		lget(30),
		lget(33),
		xaObjWasmSimd(174),
		i32(bias),
		xaObjWasmSimd(17),
		xaObjWasmSimd(174),
		lset(26),
		lget(30),
		lget(33),
		xaObjWasmSimd(177),
		i32(bias),
		xaObjWasmSimd(17),
		xaObjWasmSimd(174),
		lset(27),
		lget(31),
		lget(32),
		xaObjWasmSimd(174),
		i32(bias),
		xaObjWasmSimd(17),
		xaObjWasmSimd(174),
		lset(28),
		lget(31),
		lget(32),
		xaObjWasmSimd(177),
		i32(bias),
		xaObjWasmSimd(17),
		xaObjWasmSimd(174),
		lset(29),
		xaR5wDot4(36, xaR5wP16(-11363, 9633), 37, xaR5wP16(-6436, 2260)),
		lset(30),
		xaR5wDot4(36, xaR5wP16(9633, 2261), 37, xaR5wP16(-11362, 6437)),
		lset(31),
		xaR5wDot4(36, xaR5wP16(-6436, -11362), 37, xaR5wP16(-2259, 9633)),
		lset(32),
		xaR5wDot4(36, xaR5wP16(2260, 6437), 37, xaR5wP16(9633, 11363)),
		lset(33),
	)
	return xaR5wIdctSt(
		hiP,
		shift,
		7,
		26,
		177,
		33,
		xaR5wIdctSt(
			hiP,
			shift,
			6,
			28,
			177,
			32,
			xaR5wIdctSt(
				hiP,
				shift,
				5,
				29,
				177,
				31,
				xaR5wIdctSt(
					hiP,
					shift,
					4,
					27,
					177,
					30,
					xaR5wIdctSt(
						hiP,
						shift,
						3,
						27,
						174,
						30,
						xaR5wIdctSt(
							hiP,
							shift,
							2,
							29,
							174,
							31,
							xaR5wIdctSt(hiP, shift, 1, 28, 174, 32, xaR5wIdctSt(hiP, shift, 0, 26, 174, 33, a0)),
						),
					),
				),
			),
		),
	)
}

// Load 8 i64 coefficients of row `r` from `[cp + r*64]`, OR (cv+1024) into local 8, pack 8 i16s into local (10+r).
// local
func xaR5wIdctLdRow(r any, c any, acc any) any {
	if (c >= 8) {
		return acc
	} else {
		return xaR5wIdctLdRow(
			r,
			alWrap((c + 1)),
			xaBeWasmAsm(
				acc,
				lget(6),
				mem(41, 3, alWrap((alWrap((alWrap((r * 8)) + c)) * 8))),
				ltee(9),
				i64(1024),
				op(124),
				lget(8),
				op(132),
				lset(8),
				lget(9),
				op(167),
				xaObjWasmSimdBytes(26, []any{c}),
			),
		)
	}
}

// Load all 8 rows of i64 coefficients into v128 locals 10..17 with single-pass [-1024, 1023] range accumulator.
// local
func xaR5wIdctLdAll(r any, acc any) any {
	if (r >= 8) {
		return acc
	} else {
		return xaR5wIdctLdAll(
			alWrap((r + 1)),
			xaBeWasmAsm(xaR5wIdctLdRow(r, 0, xaBeWasmAsm(acc, i32(0), xaObjWasmSimd(17))), lset((10 + r))),
		)
	}
}

// Store 8 rows of 8 clamped u8 pixels from v128 locals 10..17 into [dp + r * stride_b].
// local
func xaR5wIdctStAll(r any, acc any) any {
	if (r >= 8) {
		return acc
	} else {
		return xaR5wIdctStAll(
			alWrap((r + 1)),
			xaBeWasmAsm(
				acc,
				lget(4),
				lget((10 + r)),
				i32(128),
				xaObjWasmSimd(16),
				xaObjWasmSimd(142),
				ltee(18),
				lget(18),
				xaObjWasmSimd(102),
				xaR5wVstLane(91, 0, 0),
				lget(4),
				lget(5),
				op(106),
				lset(4),
			),
		)
	}
}

// Emit SIMD128 `rt_r5_idct8x8_hw(dp, stride4, cp, mode) -> 1` (returns 0 if any |c| > 1023).
// local
func xaR5wIdct8x8Rec() any {
	body := xaBeWasmAsm(
		nil,
		xaR5wWrap(0, 4),
		xaR5wWrap(1, 5),
		xaR5wWrap(2, 6),
		lget(5),
		i32(2),
		op(116),
		lset(5),
		i64(0),
		lset(8),
		xaR5wIdctLdAll(0),
		lget(8),
		i64(-2048),
		op(131),
		op(80),
		if_(126),
		xaR5wIdctHalf(nil, 1024, 11),
		xaR5wIdctHalf(true, 1024, 11),
		xaR5wTr8x8I16(10, 18),
		xaR5wIdctHalf(nil, 131072, 18),
		xaR5wIdctHalf(true, 131072, 18),
		xaR5wTr8x8I16(10, 18),
		xaR5wIdctStAll(0),
		i64(1),
		else_(),
		i64(0),
		end(),
	)
	return []any{
		"rt_r5_idct8x8_hw",
		xaR5wRep(4, 126, nil),
		[]any{126},
		xaR5wRep(4, 127, xaR5wRep(2, 126, xaR5wRep(28, 123, nil))),
		body,
	}
}

// Store one FDCT 4-col half output lane k: hi-p=nil stores to t_k (26+k), hi-p=t narrows (t_k, hi_k) to r_k (18+k).
// local
func xaR5wFdctSt(hiP any, k any, a any) any {
	if alTruthy(hiP) {
		return xaBeWasmAsm(a, lset(42), lget((26 + k)), lget(42), xaObjWasmSimd(133), lset((18 + k)))
	} else {
		return xaBeWasmAsm(a, lset((26 + k)))
	}
}

// Emit one 4-col FDCT half on v128 locals 18..25 (hi-p=nil -> t0..t7 at 26..33; hi-p=t -> narrow into 18..25).
// Scratch: b0..b3 at 34..37 (t10,t13,t11,t12 / t4..t7), p0..p3 at 38..41.
// local
func xaR5wFdctHalf(hiP any, p2 any, acc any) any {
	shf := func() any { if alTruthy(hiP) { return []any{8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31} }; return []any{0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23} }()
	bias := func() any { if alTruthy(p2) { return 16384 }; return 1024 }()
	sh := func() any { if alTruthy(p2) { return 15 }; return 11 }()
	a0 := xaBeWasmAsm(
		acc,
		lget(18),
		lget(25),
		xaObjWasmSimd(142),
		lset(34),
		lget(19),
		lget(24),
		xaObjWasmSimd(142),
		lset(35),
		lget(20),
		lget(23),
		xaObjWasmSimd(142),
		lset(36),
		lget(21),
		lget(22),
		xaObjWasmSimd(142),
		lset(37),
		lget(18),
		lget(25),
		xaObjWasmSimd(145),
		lset(38),
		lget(19),
		lget(24),
		xaObjWasmSimd(145),
		lset(39),
		lget(20),
		lget(23),
		xaObjWasmSimd(145),
		lset(40),
		lget(21),
		lget(22),
		xaObjWasmSimd(145),
		lset(41),
		lget(41),
		lget(40),
		xaR5wShuf(shf),
		lset(42),
		lget(39),
		lget(38),
		xaR5wShuf(shf),
		lset(39),
		lget(42),
		lset(38),
		lget(34),
		lget(37),
		xaObjWasmSimd(142),
		lget(35),
		lget(36),
		xaObjWasmSimd(142),
		xaR5wShuf(shf),
		lset(40),
		lget(35),
		lget(36),
		xaObjWasmSimd(145),
		lget(34),
		lget(37),
		xaObjWasmSimd(145),
		xaR5wShuf(shf),
		lset(41),
	)
	a1 := xaR5wFdctSt(
		hiP,
		0,
		func() any {
			if alTruthy(p2) {
				return xaBeWasmAsm(
					a0,
					lget(40),
					i32(xaR5wP16(1, 1)),
					xaObjWasmSimd(17),
					xaObjWasmSimd(186),
					i32(2),
					xaObjWasmSimd(17),
					xaObjWasmSimd(174),
					i32(2),
					xaObjWasmSimd(172),
				)
			} else {
				return xaBeWasmAsm(
					a0,
					lget(40),
					i32(xaR5wP16(1, 1)),
					xaObjWasmSimd(17),
					xaObjWasmSimd(186),
					i32(2),
					xaObjWasmSimd(171),
				)
			}
		}(),
	)
	a2 := xaR5wFdctSt(
		hiP,
		4,
		func() any {
			if alTruthy(p2) {
				return xaBeWasmAsm(
					a1,
					lget(40),
					i32(xaR5wP16(1, -1)),
					xaObjWasmSimd(17),
					xaObjWasmSimd(186),
					i32(2),
					xaObjWasmSimd(17),
					xaObjWasmSimd(174),
					i32(2),
					xaObjWasmSimd(172),
				)
			} else {
				return xaBeWasmAsm(
					a1,
					lget(40),
					i32(xaR5wP16(1, -1)),
					xaObjWasmSimd(17),
					xaObjWasmSimd(186),
					i32(2),
					xaObjWasmSimd(171),
				)
			}
		}(),
	)
	a3 := xaR5wFdctSt(
		hiP,
		2,
		xaBeWasmAsm(
			a2,
			lget(41),
			i32(xaR5wP16(4433, 10703)),
			xaObjWasmSimd(17),
			xaObjWasmSimd(186),
			i32(bias),
			xaObjWasmSimd(17),
			xaObjWasmSimd(174),
			i32(sh),
			xaObjWasmSimd(172),
		),
	)
	a4 := xaR5wFdctSt(
		hiP,
		6,
		xaBeWasmAsm(
			a3,
			lget(41),
			i32(xaR5wP16(-10704, 4433)),
			xaObjWasmSimd(17),
			xaObjWasmSimd(186),
			i32(bias),
			xaObjWasmSimd(17),
			xaObjWasmSimd(174),
			i32(sh),
			xaObjWasmSimd(172),
		),
	)
	a5 := xaR5wFdctSt(
		hiP,
		7,
		xaBeWasmAsm(
			a4,
			xaR5wDot4(38, xaR5wP16(-11363, 9633), 39, xaR5wP16(-6436, 2260)),
			i32(bias),
			xaObjWasmSimd(17),
			xaObjWasmSimd(174),
			i32(sh),
			xaObjWasmSimd(172),
		),
	)
	a6 := xaR5wFdctSt(
		hiP,
		5,
		xaBeWasmAsm(
			a5,
			xaR5wDot4(38, xaR5wP16(9633, 2261), 39, xaR5wP16(-11362, 6437)),
			i32(bias),
			xaObjWasmSimd(17),
			xaObjWasmSimd(174),
			i32(sh),
			xaObjWasmSimd(172),
		),
	)
	a7 := xaR5wFdctSt(
		hiP,
		3,
		xaBeWasmAsm(
			a6,
			xaR5wDot4(38, xaR5wP16(-6436, -11362), 39, xaR5wP16(-2259, 9633)),
			i32(bias),
			xaObjWasmSimd(17),
			xaObjWasmSimd(174),
			i32(sh),
			xaObjWasmSimd(172),
		),
	)
	return xaR5wFdctSt(
		hiP,
		1,
		xaBeWasmAsm(
			a7,
			xaR5wDot4(38, xaR5wP16(2260, 6437), 39, xaR5wP16(9633, 11363)),
			i32(bias),
			xaObjWasmSimd(17),
			xaObjWasmSimd(174),
			i32(sh),
			xaObjWasmSimd(172),
		),
	)
}

// Load 8 rows of 8 u8s - 128 from [sp + r*stride] into v128 locals 18..25.
// local
func xaR5wFdctLdAll(r any, acc any) any {
	if (r >= 8) {
		return acc
	} else {
		return xaR5wFdctLdAll(
			alWrap((r + 1)),
			xaBeWasmAsm(
				acc,
				lget(8),
				xaR5wVld64z(0),
				xaObjWasmSimd(137),
				i32(128),
				xaObjWasmSimd(16),
				xaObjWasmSimd(145),
				lset((18 + r)),
				lget(8),
				lget(9),
				op(106),
				lset(8),
			),
		)
	}
}

// Quantize + zigzag scatter 8 lanes (c=0..7) of current row `v42` at row index `local 12`.
// Uses divide-free 24-bit reciprocal table at `local 11` (`rtab`); updates `local 13` (`lnz`).
// local
func xaR5wFdctQuantCols(c any, acc any) any {
	if (c >= 8) {
		return acc
	} else {
		return xaR5wFdctQuantCols(
			alWrap((c + 1)),
			xaBeWasmAsm(
				acc,
				lget(42),
				xaObjWasmSimdBytes(24, []any{c}),
				ltee(14),
				i32(31),
				op(117),
				ltee(16),
				lget(14),
				op(115),
				lget(16),
				op(107),
				lset(14),
				lget(10),
				lget(12),
				i32(3),
				op(116),
				i32(c),
				op(106),
				i32(3),
				op(116),
				op(106),
				mem(40, 2, 0),
				lset(15),
				lget(14),
				lget(15),
				i32(2),
				op(116),
				op(106),
				i32(3),
				op(118),
				op(173),
				lget(11),
				lget(15),
				i32(2),
				op(116),
				op(106),
				mem(53, 2, 0),
				op(126),
				i64(24),
				op(136),
				lset(17),
				lget(16),
				if_(64),
				i64(0),
				lget(17),
				op(125),
				lset(17),
				end(),
				lget(12),
				i32(c),
				op(106),
				ltee(15),
				i32(7),
				op(76),
				if_(127),
				lget(15),
				lget(15),
				i32(1),
				op(106),
				op(108),
				i32(1),
				op(118),
				lget(15),
				i32(1),
				op(113),
				if_(127),
				lget(12),
				else_(),
				i32(c),
				end(),
				op(106),
				else_(),
				i32(14),
				lget(15),
				op(107),
				lset(14),
				i32(64),
				lget(14),
				i32(1),
				op(106),
				lget(14),
				i32(2),
				op(106),
				op(108),
				i32(1),
				op(118),
				op(107),
				lget(15),
				i32(1),
				op(113),
				if_(127),
				lget(12),
				else_(),
				i32(c),
				end(),
				lget(15),
				i32(7),
				op(107),
				op(107),
				op(106),
				end(),
				lset(14),
				lget(7),
				lget(14),
				i32(3),
				op(116),
				op(106),
				lget(17),
				mem(55, 3, 0),
				lget(17),
				i64(0),
				op(82),
				lget(14),
				lget(13),
				op(74),
				op(113),
				if_(64),
				lget(14),
				lset(13),
				end(),
			),
		)
	}
}

// Emit SIMD128 `rt_r5_fdct8x8_hw(wsp, coff, sp, stride, qp, rtab) -> 1`.
// local
func xaR5wFdct8x8Rec() any {
	body := xaBeWasmAsm(
		nil,
		xaR5wWrap(0, 6),
		xaR5wWrap(1, 7),
		xaR5wWrap(2, 8),
		xaR5wWrap(3, 9),
		xaR5wWrap(4, 10),
		xaR5wWrap(5, 11),
		lget(6),
		lget(7),
		i32(3),
		op(116),
		op(106),
		lset(7),
		xaR5wFdctLdAll(0),
		xaR5wTr8x8I16(18, 26),
		xaR5wFdctHalf(nil, nil),
		xaR5wFdctHalf(true, nil),
		xaR5wTr8x8I16(18, 26),
		xaR5wFdctHalf(nil, true),
		xaR5wFdctHalf(true, true),
		i32(0),
		lset(12),
		i32(0),
		lset(13),
		xaObjWasmLoop(64),
		lget(12),
		op(69),
		if_(123),
		lget(18),
		else_(),
		lget(12),
		i32(1),
		op(70),
		if_(123),
		lget(19),
		else_(),
		lget(12),
		i32(2),
		op(70),
		if_(123),
		lget(20),
		else_(),
		lget(12),
		i32(3),
		op(70),
		if_(123),
		lget(21),
		else_(),
		lget(12),
		i32(4),
		op(70),
		if_(123),
		lget(22),
		else_(),
		lget(12),
		i32(5),
		op(70),
		if_(123),
		lget(23),
		else_(),
		lget(12),
		i32(6),
		op(70),
		if_(123),
		lget(24),
		else_(),
		lget(25),
		end(),
		end(),
		end(),
		end(),
		end(),
		end(),
		end(),
		lset(42),
		xaR5wFdctQuantCols(0),
		lget(12),
		i32(1),
		op(106),
		ltee(12),
		i32(8),
		op(72),
		xaObjWasmBrIf(0),
		end(),
		lget(6),
		lget(13),
		op(173),
		mem(55, 3, 0),
		i64(1),
	)
	return []any{
		"rt_r5_fdct8x8_hw",
		xaR5wRep(6, 126, nil),
		[]any{126},
		xaR5wRep(11, 127, xaR5wRep(1, 126, xaR5wRep(25, 123, nil))),
		body,
	}
}

// Push unsigned byte |a - b| of two v128 locals onto Wasm stack.
// local
func xaR5wLpfAdiff(a any, b any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(a),
		lget(b),
		xaObjWasmSimd(115),
		lget(b),
		lget(a),
		xaObjWasmSimd(115),
		xaObjWasmSimd(80),
	)
}

// Apply signed saturating delta dloc to u8 v128 local rloc via XOR 0x80 (local 29): add-p -> add_sat_s else sub_sat_s.
// local
func xaR5wLpfApply(rloc any, dloc any, addP any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(rloc),
		lget(29),
		xaObjWasmSimd(81),
		lget(dloc),
		xaObjWasmSimd(func() any { if alTruthy(addP) { return 111 }; return 114 }()),
		lget(29),
		xaObjWasmSimd(81),
		lset(rloc),
	)
}

// Compute MB delta (a_nh_lo/hi in 30/31, 63 in 32) * fac + 63 >> 7 -> narrow_s into local 27.
// local
func xaR5wLpfMbDelta(fac any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(30),
		i32(fac),
		xaObjWasmSimd(16),
		xaObjWasmSimd(149),
		lget(32),
		xaObjWasmSimd(142),
		i32(7),
		xaObjWasmSimd(140),
		lget(31),
		i32(fac),
		xaObjWasmSimd(16),
		xaObjWasmSimd(149),
		lget(32),
		xaObjWasmSimd(142),
		i32(7),
		xaObjWasmSimd(140),
		xaObjWasmSimd(101),
		lset(27),
	)
}

// Emit 8x8 u8 in-register transpose on v128 locals 14..21 (p3..q3) using scratch 22..25.
// local
func xaR5wLpfTr8x8(acc any) any {
	lo8 := []any{0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23}
	lo16 := []any{0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23}
	hi16 := []any{8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31}
	lo32 := []any{0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23}
	hi32 := []any{8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31}
	hi64 := []any{8, 9, 10, 11, 12, 13, 14, 15, 8, 9, 10, 11, 12, 13, 14, 15}
	return xaBeWasmAsm(
		acc,
		lget(14),
		lget(15),
		xaR5wShuf(lo8),
		lset(22),
		lget(16),
		lget(17),
		xaR5wShuf(lo8),
		lset(23),
		lget(18),
		lget(19),
		xaR5wShuf(lo8),
		lset(24),
		lget(20),
		lget(21),
		xaR5wShuf(lo8),
		lset(25),
		lget(22),
		lget(23),
		xaR5wShuf(lo16),
		lset(14),
		lget(22),
		lget(23),
		xaR5wShuf(hi16),
		lset(15),
		lget(24),
		lget(25),
		xaR5wShuf(lo16),
		lset(16),
		lget(24),
		lget(25),
		xaR5wShuf(hi16),
		lset(17),
		lget(14),
		lget(16),
		xaR5wShuf(lo32),
		lset(22),
		lget(14),
		lget(16),
		xaR5wShuf(hi32),
		lset(23),
		lget(15),
		lget(17),
		xaR5wShuf(lo32),
		lset(24),
		lget(15),
		lget(17),
		xaR5wShuf(hi32),
		lset(25),
		lget(22),
		lset(14),
		lget(22),
		lget(22),
		xaR5wShuf(hi64),
		lset(15),
		lget(23),
		lset(16),
		lget(23),
		lget(23),
		xaR5wShuf(hi64),
		lset(17),
		lget(24),
		lset(18),
		lget(24),
		lget(24),
		xaR5wShuf(hi64),
		lset(19),
		lget(25),
		lset(20),
		lget(25),
		lget(25),
		xaR5wShuf(hi64),
		lset(21),
	)
}

// Mask upper 8 bytes of v128 local 25 (fmask) when eight-only or when local 7 == 8.
// local
func xaR5wLpfMask8(eightOnly any, acc any) any {
	if alTruthy(eightOnly) {
		return xaBeWasmAsm(
			acc,
			lget(25),
			xaR5wVconst([]any{255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0}),
			xaObjWasmSimd(78),
			lset(25),
		)
	} else {
		return xaBeWasmAsm(
			acc,
			lget(7),
			i32(8),
			op(70),
			if_(64),
			lget(25),
			xaR5wVconst([]any{255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0}),
			xaObjWasmSimd(78),
			lset(25),
			end(),
		)
	}
}

// Emit v128.load64_zero when ld64-p else v128.load.
// local
func xaR5wVldSel(ld64P any, acc any) any {
	if alTruthy(ld64P) {
		return xaR5wVld64z(0, acc)
	} else {
		return xaR5wVld(0, acc)
	}
}

// Emit v128.store64_lane 0 when st64-p else v128.store.
// local
func xaR5wVstSel(st64P any, acc any) any {
	if alTruthy(st64P) {
		return xaR5wVstLane(91, 0, 0, acc)
	} else {
		return xaR5wVst(0, acc)
	}
}

// Core SIMD128 VP8 normal filter on v128 locals 14..21 (p3..q3).
// Inputs: i32 locals 7=cnt, 8=thresh2, 9=lim, 10=hev, 11=is_mb.
// Sets i32 local 12 = any_filtered (0/1), local 13 = nonhev_any (0/1).
// local
func xaR5wLpfCore(eightOnly any, acc any) any {
	return xaBeWasmAsm(
		acc,
		i32(0),
		xaObjWasmSimd(17),
		lset(28),
		i32(128),
		xaObjWasmSimd(15),
		lset(29),
		xaR5wLpfAdiff(16, 17),
		xaR5wLpfAdiff(18, 19),
		xaObjWasmSimd(121),
		ltee(22),
		lget(10),
		xaObjWasmSimd(15),
		xaObjWasmSimd(115),
		lget(28),
		xaObjWasmSimd(35),
		xaObjWasmSimd(77),
		lset(24),
		lget(22),
		xaR5wLpfAdiff(15, 16),
		xaObjWasmSimd(121),
		xaR5wLpfAdiff(19, 20),
		xaObjWasmSimd(121),
		xaR5wLpfAdiff(14, 15),
		xaObjWasmSimd(121),
		xaR5wLpfAdiff(20, 21),
		xaObjWasmSimd(121),
		lget(9),
		xaObjWasmSimd(15),
		xaObjWasmSimd(115),
		lget(28),
		xaObjWasmSimd(35),
		lset(25),
		xaR5wLpfAdiff(17, 18),
		lset(22),
		xaR5wLpfAdiff(16, 19),
		lset(23),
		lget(8),
		i32(1),
		op(106),
		xaObjWasmSimd(16),
		ltee(26),
		lget(22),
		xaObjWasmSimd(137),
		i32(2),
		xaObjWasmSimd(139),
		lget(23),
		xaObjWasmSimd(137),
		xaObjWasmSimd(142),
		xaObjWasmSimd(49),
		lget(26),
		lget(22),
		xaObjWasmSimd(138),
		i32(2),
		xaObjWasmSimd(139),
		lget(23),
		xaObjWasmSimd(138),
		xaObjWasmSimd(142),
		xaObjWasmSimd(49),
		xaObjWasmSimd(101),
		lget(25),
		xaObjWasmSimd(78),
		lset(25),
		xaR5wLpfMask8(eightOnly),
		lget(25),
		xaObjWasmSimd(83),
		ltee(12),
		if_(64),
		lget(25),
		lget(24),
		xaObjWasmSimd(79),
		ltee(26),
		xaObjWasmSimd(83),
		lset(13),
		lget(18),
		xaObjWasmSimd(137),
		lget(17),
		xaObjWasmSimd(137),
		xaObjWasmSimd(145),
		i32(3),
		xaObjWasmSimd(16),
		xaObjWasmSimd(149),
		lset(30),
		lget(18),
		xaObjWasmSimd(138),
		lget(17),
		xaObjWasmSimd(138),
		xaObjWasmSimd(145),
		i32(3),
		xaObjWasmSimd(16),
		xaObjWasmSimd(149),
		lset(31),
		lget(16),
		lget(29),
		xaObjWasmSimd(81),
		lget(19),
		lget(29),
		xaObjWasmSimd(81),
		xaObjWasmSimd(114),
		lset(27),
		lget(30),
		lget(27),
		xaObjWasmSimd(135),
		xaObjWasmSimd(142),
		lget(31),
		lget(27),
		xaObjWasmSimd(136),
		xaObjWasmSimd(142),
		xaObjWasmSimd(101),
		lget(25),
		xaObjWasmSimd(78),
		ltee(27),
		i32(4),
		xaObjWasmSimd(15),
		xaObjWasmSimd(111),
		i32(3),
		xaObjWasmSimd(108),
		lset(22),
		lget(27),
		i32(3),
		xaObjWasmSimd(15),
		xaObjWasmSimd(111),
		i32(3),
		xaObjWasmSimd(108),
		lset(23),
		lget(11),
		if_(64),
		lget(27),
		lget(24),
		xaObjWasmSimd(79),
		ltee(27),
		xaObjWasmSimd(135),
		lset(30),
		lget(27),
		xaObjWasmSimd(136),
		lset(31),
		i32(63),
		xaObjWasmSimd(16),
		lset(32),
		xaR5wLpfMbDelta(27),
		lget(23),
		lget(27),
		lget(24),
		xaObjWasmSimd(82),
		lset(33),
		xaR5wLpfApply(17, 33, true),
		lget(22),
		lget(27),
		lget(24),
		xaObjWasmSimd(82),
		lset(33),
		xaR5wLpfApply(18, 33, nil),
		lget(13),
		if_(64),
		xaR5wLpfMbDelta(18),
		xaR5wLpfApply(16, 27, true),
		xaR5wLpfApply(19, 27, nil),
		xaR5wLpfMbDelta(9),
		xaR5wLpfApply(15, 27, true),
		xaR5wLpfApply(20, 27, nil),
		end(),
		else_(),
		lget(30),
		lget(31),
		xaObjWasmSimd(101),
		lget(26),
		xaObjWasmSimd(78),
		ltee(27),
		i32(4),
		xaObjWasmSimd(15),
		xaObjWasmSimd(111),
		i32(3),
		xaObjWasmSimd(108),
		lset(32),
		lget(27),
		i32(3),
		xaObjWasmSimd(15),
		xaObjWasmSimd(111),
		i32(3),
		xaObjWasmSimd(108),
		lset(33),
		lget(23),
		lget(33),
		lget(24),
		xaObjWasmSimd(82),
		lset(27),
		xaR5wLpfApply(17, 27, true),
		lget(22),
		lget(32),
		lget(24),
		xaObjWasmSimd(82),
		lset(27),
		xaR5wLpfApply(18, 27, nil),
		lget(13),
		if_(64),
		lget(32),
		xaObjWasmSimd(135),
		i32(1),
		xaObjWasmSimd(16),
		xaObjWasmSimd(142),
		i32(1),
		xaObjWasmSimd(140),
		lget(32),
		xaObjWasmSimd(136),
		i32(1),
		xaObjWasmSimd(16),
		xaObjWasmSimd(142),
		i32(1),
		xaObjWasmSimd(140),
		xaObjWasmSimd(101),
		lset(27),
		xaR5wLpfApply(16, 27, true),
		xaR5wLpfApply(19, 27, nil),
		end(),
		end(),
		end(),
	)
}

// Load 8 rows of 16B (or 8B when ld64-p) at [ptr=local 4] advancing by stride (local 6) into v128 locals 14..21.
// local
func xaR5wLpfLd8(r any, ld64P any, acc any) any {
	if (r >= 8) {
		return acc
	} else {
		return xaR5wLpfLd8(
			alWrap((r + 1)),
			ld64P,
			xaBeWasmAsm(
				acc,
				lget(4),
				xaR5wVldSel(ld64P),
				lset((14 + r)),
				lget(4),
				lget(6),
				op(106),
				lset(4),
			),
		)
	}
}

// Store 8 transposed V-chunk rows from v128 locals 14..21 into [local 4 + r*stride]: kind 0=2B, 1=4B, 2=6B.
// local
func xaR5wLpfVst8(r any, kind any, acc any) any {
	if (r >= 8) {
		return acc
	} else {
		return xaR5wLpfVst8(
			alWrap((r + 1)),
			kind,
			func() any {
				if (kind == 0) {
					return xaBeWasmAsm(
						acc,
						lget(4),
						i32(1),
						op(107),
						lget((14 + r)),
						xaObjWasmSimdBytes(29, []any{0}),
						i64(24),
						op(136),
						op(167),
						mem(59, 0, 0),
						lget(4),
						lget(6),
						op(106),
						lset(4),
					)
				} else if (kind == 1) {
					return xaBeWasmAsm(
						acc,
						lget(4),
						i32(2),
						op(107),
						lget((14 + r)),
						xaObjWasmSimdBytes(29, []any{0}),
						i64(16),
						op(136),
						op(167),
						mem(54, 0, 0),
						lget(4),
						lget(6),
						op(106),
						lset(4),
					)
				} else {
					return xaBeWasmAsm(
						acc,
						lget(4),
						i32(3),
						op(107),
						lget((14 + r)),
						xaObjWasmSimdBytes(29, []any{0}),
						i64(8),
						op(136),
						op(167),
						mem(54, 0, 0),
						lget(4),
						i32(1),
						op(106),
						lget((14 + r)),
						xaObjWasmSimdBytes(29, []any{0}),
						i64(40),
						op(136),
						op(167),
						mem(59, 0, 0),
						lget(4),
						lget(6),
						op(106),
						lset(4),
					)
				}
			}(),
		)
	}
}

// Store one H-16 or H-8 LPF row v into [local 4].
// local
func xaR5wLpfHst1(st64P any, v any, acc any) any {
	return xaBeWasmAsm(acc, lget(4), lget(v), xaR5wVstSel(st64P))
}

// Emit H-16 or H-8 store (st64-p=nil -> v128.store; st64-p=t -> v128.store64_lane 0) for p2..q2 respecting HEV/inner.
// local
func xaR5wLpfHst(st64P any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(5),
		lget(6),
		i32(3),
		op(108),
		op(107),
		lset(4),
		lget(13),
		if_(64),
		lget(11),
		if_(64),
		xaR5wLpfHst1(st64P, 15),
		end(),
		lget(4),
		lget(6),
		op(106),
		lset(4),
		xaR5wLpfHst1(st64P, 16),
		lget(4),
		lget(6),
		op(106),
		lset(4),
		xaR5wLpfHst1(st64P, 17),
		lget(4),
		lget(6),
		op(106),
		lset(4),
		xaR5wLpfHst1(st64P, 18),
		lget(4),
		lget(6),
		op(106),
		lset(4),
		xaR5wLpfHst1(st64P, 19),
		lget(4),
		lget(6),
		op(106),
		lset(4),
		lget(11),
		if_(64),
		xaR5wLpfHst1(st64P, 20),
		end(),
		else_(),
		lget(4),
		lget(6),
		i32(2),
		op(108),
		op(106),
		lset(4),
		xaR5wLpfHst1(st64P, 17),
		lget(4),
		lget(6),
		op(106),
		lset(4),
		xaR5wLpfHst1(st64P, 18),
		end(),
	)
}

// Emit SIMD128 `rt_r5_vp8_lpf_hw(mcm, dp, stride, blh) -> cnt` (full H-16/H-8/V-16/V-8 MB & inner).
// local
func xaR5wVp8LpfRec() any {
	body := xaBeWasmAsm(
		nil,
		xaR5wWrap(0, 4),
		xaR5wWrap(1, 5),
		xaR5wWrap(2, 6),
		xaR5wWrap(3, 8),
		lget(4),
		i32(4),
		op(118),
		i32(255),
		op(113),
		lset(7),
		lget(4),
		i32(15),
		op(113),
		ltee(4),
		i32(2),
		op(72),
		lset(11),
		lget(8),
		i32(255),
		op(113),
		lset(10),
		lget(8),
		i32(8),
		op(118),
		i32(255),
		op(113),
		lset(9),
		lget(8),
		i32(16),
		op(118),
		i32(255),
		op(113),
		i32(1),
		op(116),
		i32(1),
		op(106),
		lset(8),
		lget(4),
		i32(1),
		op(113),
		op(69),
		if_(64),
		lget(5),
		lget(6),
		i32(2),
		op(116),
		op(107),
		lset(4),
		lget(7),
		i32(16),
		op(70),
		if_(64),
		xaR5wLpfLd8(0, nil),
		else_(),
		xaR5wLpfLd8(0, true),
		end(),
		xaR5wLpfCore(nil),
		lget(12),
		if_(64),
		lget(7),
		i32(16),
		op(70),
		if_(64),
		xaR5wLpfHst(nil),
		else_(),
		xaR5wLpfHst(true),
		end(),
		end(),
		else_(),
		lget(7),
		i32(3),
		op(118),
		op(173),
		lset(0),
		xaObjWasmLoop(64),
		lget(5),
		i32(4),
		op(107),
		lset(4),
		xaR5wLpfLd8(0, true),
		xaR5wLpfTr8x8(),
		xaR5wLpfCore(true),
		lget(12),
		if_(64),
		xaR5wLpfTr8x8(),
		lget(5),
		lset(4),
		lget(13),
		if_(64),
		lget(11),
		if_(64),
		xaR5wLpfVst8(0, 2),
		else_(),
		xaR5wLpfVst8(0, 1),
		end(),
		else_(),
		xaR5wLpfVst8(0, 0),
		end(),
		end(),
		lget(5),
		lget(6),
		i32(3),
		op(116),
		op(106),
		lset(5),
		lget(0),
		i64(1),
		op(125),
		ltee(0),
		i64(0),
		op(82),
		xaObjWasmBrIf(0),
		end(),
		end(),
		lget(7),
		op(173),
	)
	return []any{
		"rt_r5_vp8_lpf_hw",
		xaR5wRep(4, 126, nil),
		[]any{126},
		xaR5wRep(10, 127, xaR5wRep(20, 123, nil)),
		body,
	}
}

// Dispatch Wasm32 SIMD128 R5 media leaf routines by name (never called when --wasm-no-simd is active).
func xaBeWasmR5MediaLeafRec(nm any) any {
	if alEqual(nm, "rt_r5_png_unfilter_hw") {
		return xaR5wPngUnfilterRec()
	} else if alEqual(nm, "rt_r5_vp8l_xform_hw") {
		return xaR5wVp8lXformRec()
	} else if alEqual(nm, "rt_r5_idct8x8_hw") {
		return xaR5wIdct8x8Rec()
	} else if alEqual(nm, "rt_r5_fdct8x8_hw") {
		return xaR5wFdct8x8Rec()
	} else if alEqual(nm, "rt_r5_vp8_lpf_hw") {
		return xaR5wVp8LpfRec()
	} else {
		return nil
	}
}

// True when any instruction in `insts[i..n)` is an `f64` `l.loadx` (candidates for SIMD128 f64x2 pre-loop).
// local
func xaBeWasmBlkHasF64LoadxP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.loadx") &&
			pairp(ds) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "f64")) {
			return true
		} else {
			return xaBeWasmBlkHasF64LoadxP(insts, alWrap((i + 1)), n)
		}
	}
}

// True when any block in `blks[bi..nb)` contains an `f64` `l.loadx`.
func xaBeWasmFnHasF64LoadxP(blks any, bi any, nb any) any {
	if (bi >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		if alTruthy(xaBeWasmBlkHasF64LoadxP(insts, 0, xaAirVNinsts(insts))) {
			return true
		} else {
			return xaBeWasmFnHasF64LoadxP(blks, alWrap((bi + 1)), nb)
		}
	}
}

// True when block named `bnm` in `blks[0..nb)` is a 0-param, 0-inst block returning `(var iv-nm)` directly.
// local
func xaBeWasmF64x2RetIvBlkP(blks any, i any, nb any, bnm any, ivNm any) any {
	if (i >= nb) {
		return nil
	} else {
		b := xaAirVBlkAt(blks, i)
		if alEqual(alStr(xaAirBlkName(b)), bnm) {
			tm := xaAirBlkTerm(b)
			return ((xaAirBlkParams(b) == nil) &&
				(xaAirVNinsts(xaAirBlkInsts(b)) == 0) &&
				(!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "ret") &&
				(xaListLen(xaAirTermArgs(tm)) == 1) &&
				alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("var")) &&
				alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm)))), ivNm))
		} else {
			return xaBeWasmF64x2RetIvBlkP(blks, alWrap((i + 1)), nb, bnm, ivNm)
		}
	}
}

// True when `ins` matches `(= (d f64) (l.loadx (type f64) base iv (i 1) (i off)))` with `iv` matching `iv-nm` and `base` in `bm`.
// local
func xaBeWasmF64x2LdP(ins any, ivNm any, bm any, tiv32 any) any {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if (alEqual(op, "l.loadx") &&
		pairp(ds) &&
		alEqual(alStr(xaAirVDstType(alHead(ds))), "f64") &&
		(xaListLen(as) == 5) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
		alEqual(alStr(xaAirVOpArg1(nth(2, as))), ivNm) &&
		alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
		(xaAirVOpArg1(nth(3, as)) == 1) &&
		alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
		(xaAirVOpArg1(nth(4, as)) >= 0) &&
		(xaAirVOpArg1(nth(4, as)) <= 4294967295)) {
		bnm := alStr(xaAirVOpArg1(nth(1, as)))
		bloc := alGet(bm, bnm)
		if ((bloc == nil) || ((!(tiv32 == nil)) && (bloc == tiv32))) {
			return nil
		} else {
			return []any{alStr(xaAirVDstName(alHead(ds))), bloc, xaAirVOpArg1(nth(4, as))}
		}
	} else {
		return nil
	}
}

// True when `ins` matches `(= (d f64) (l.fsub (var src-nm) (var rhs)))` returning `(dst-nm . rhs-op)`.
// local
func xaBeWasmF64x2SubP(ins any, srcNm any) any {
	as := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if (alEqual(alStr(xaAirInstOp(ins)), "l.fsub") &&
		pairp(ds) &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, as))), srcNm) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		return alCons(alStr(xaAirVDstName(alHead(ds))), nth(1, as))
	} else {
		return nil
	}
}

// True when `ins` matches `(= (d f64) (l.fmul (var v) (var v)))` returning `dst-nm`.
// local
func xaBeWasmF64x2SqP(ins any, vnm any) any {
	as := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if (alEqual(alStr(xaAirInstOp(ins)), "l.fmul") &&
		pairp(ds) &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, as))), vnm) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEqual(alStr(xaAirVOpArg1(nth(1, as))), vnm)) {
		return alStr(xaAirVDstName(alHead(ds)))
	} else {
		return nil
	}
}

// Verify `b2`'s `jump b0` args: `iv-nm` receives `step-dst`, and every other `b0` param is passed unchanged to itself.
// local
func xaBeWasmF64x2B2ArgsOkP(bps any, jargs any, ivNm any, stepDst any) any {
	if ((bps == nil) && (jargs == nil)) {
		return true
	} else if ((bps == nil) || (jargs == nil)) {
		return nil
	} else {
		pnm := alStr(xaAirVParamName(alHead(bps)))
		a := alHead(jargs)
		want := func() any { if alEqual(pnm, ivNm) { return stepDst }; return pnm }()
		if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(alStr(xaAirVOpArg1(a)), want)) {
			return xaBeWasmF64x2B2ArgsOkP(alTail(bps), alTail(jargs), ivNm, stepDst)
		} else {
			return nil
		}
	}
}

// True when variable name `vnm` is not defined by any instruction in `insts[i..n)`.
// local
func xaBeWasmF64x2NotDefInP(vnm any, insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ds := xaAirInstDsts(xaAirVInstAt(insts, i))
		if (pairp(ds) && alEqual(alStr(xaAirVDstName(alHead(ds))), vnm)) {
			return nil
		} else {
			return xaBeWasmF64x2NotDefInP(vnm, insts, alWrap((i + 1)), n)
		}
	}
}

// True when `op` is a loop-invariant variable (not `iv-nm` and not defined in `b0`, `b1`, or `b2`).
// local
func xaBeWasmF64x2InvVarP(op any, ivNm any, i0 any, n0 any, i1 any, n1 any, i2 any, n2 any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		nm := alStr(xaAirVOpArg1(op))
		return alAnd(
			(!(alEqual(nm, ivNm))),
			func() any {
				return alAnd(
					xaBeWasmF64x2NotDefInP(nm, i0, 0, n0),
					func() any {
						return alAnd(
							xaBeWasmF64x2NotDefInP(nm, i1, 0, n1),
							func() any {
								return xaBeWasmF64x2NotDefInP(nm, i2, 0, n2)
							},
						)
					},
				)
			},
		)
	}
}

// Match canonical 3-block read-only early-exit 2D f64 distance search loop `bi..bi+2` safe for f64x2 SIMD128 pre-loop.
// Returns `(list iv-loc end-op bx-loc by-loc off xi-op yi-op thr-op dir-ret)` or nil.
func xaBeWasmF64x2MatchDist(blks any, bi any, le any, ivSym any, bm any, fx_2 any) any {
	if ((!(alWrap((le - bi)) == 2)) || (ivSym == nil) || (bm == nil)) {
		return nil
	} else {
		ivNm := alStr(ivSym)
		ivLoc := alGet(alGet(fx_2, "loc"), ivNm)
		ivSlot := alGet(alGet(fx_2, "slots"), ivNm)
		b0 := xaAirVBlkAt(blks, bi)
		b1 := xaAirVBlkAt(blks, alWrap((bi + 1)))
		b2 := xaAirVBlkAt(blks, alWrap((bi + 2)))
		i0 := xaAirBlkInsts(b0)
		n0 := xaAirVNinsts(i0)
		i1 := xaAirBlkInsts(b1)
		n1 := xaAirVNinsts(i1)
		i2 := xaAirBlkInsts(b2)
		n2 := xaAirVNinsts(i2)
		t0 := xaAirBlkTerm(b0)
		t1 := xaAirBlkTerm(b1)
		t2 := xaAirBlkTerm(b2)
		if ((ivLoc == nil) ||
			(!(ivSlot == nil)) ||
			(n0 < 2) ||
			(n0 > 3) ||
			(!(n1 == 8)) ||
			(n2 < 1) ||
			(n2 > 2) ||
			(!(xaAirBlkParams(b1) == nil)) ||
			(!(xaAirBlkParams(b2) == nil)) ||
			(!(alEqual(alStr(xaAirTermOp(t0)), "br"))) ||
			(!(xaListLen(xaAirTermArgs(t0)) == 3)) ||
			(!(alEqual(alStr(xaAirTermOp(t1)), "br"))) ||
			(!(xaListLen(xaAirTermArgs(t1)) == 3)) ||
			(!(alEqual(alStr(xaAirTermOp(t2)), "jump"))) ||
			(!(xaListLen(xaAirTermArgs(t2)) == 1))) {
			return nil
		} else {
			in00 := xaAirVInstAt(i0, 0)
			ivbOk := (alEqual(alStr(xaAirInstOp(in00)), "l.val.bits") &&
				alEq(xaAirVOpTag(nth(0, xaAirInstArgs(in00))), alSym("var")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(in00)))), ivNm))
			ivbNm := func() any { if alTruthy(ivbOk) { return alStr(xaAirVDstName(alHead(xaAirInstDsts(in00)))) }; return "" }()
			in0c := xaAirVInstAt(i0, alWrap((n0 - 1)))
			endR := func() any {
				if (n0 == 3) {
					in01 := xaAirVInstAt(i0, 1)
					eok := alEqual(alStr(xaAirInstOp(in01)), "l.val.bits")
					enm := func() any { if alTruthy(eok) { return alStr(xaAirVDstName(alHead(xaAirInstDsts(in01)))) }; return "" }()
					if (alTruthy(eok) &&
						alEqual(alStr(xaAirInstOp(in0c)), "l.lt") &&
						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(in0c))), alSym("var")) &&
						alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(in0c)))), ivbNm) &&
						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(in0c))), alSym("var")) &&
						alEqual(alStr(xaAirVOpArg1(nth(1, xaAirInstArgs(in0c)))), enm)) {
						return nth(0, xaAirInstArgs(in01))
					} else {
						return nil
					}
				} else if (alEqual(alStr(xaAirInstOp(in0c)), "l.lt") &&
					alEq(xaAirVOpTag(nth(0, xaAirInstArgs(in0c))), alSym("var")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(in0c)))), ivbNm) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(in0c))), alSym("imm-i"))) {
					return nth(1, xaAirInstArgs(in0c))
				} else {
					return nil
				}
			}()
			c0Dst := func() any { if (alTruthy(ivbOk) && pairp(xaAirInstDsts(in0c))) { return alStr(xaAirVDstName(alHead(xaAirInstDsts(in0c)))) }; return "" }()
			t0Cond := nth(0, xaAirTermArgs(t0))
			cmp0Ok := alAnd(
				ivbOk,
				func() any {
					return ((!(endR == nil)) &&
						alEq(xaAirVOpTag(t0Cond), alSym("var")) &&
						alEqual(alStr(xaAirVOpArg1(t0Cond)), c0Dst) &&
						(xaAirVOpArg2(nth(1, xaAirTermArgs(t0))) == nil))
				},
			)
			endOp := endR
			b0Thn := alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(t0))))
			b1Els := alStr(xaAirVOpArg1(nth(2, xaAirTermArgs(t1))))
			b2Tgt := alStr(xaAirVOpArg1(nth(0, xaAirTermArgs(t2))))
			tiv32 := alGet(fx_2, "tiv32")
			ld0 := func() any { if alTruthy(cmp0Ok) { return xaBeWasmF64x2LdP(xaAirVInstAt(i1, 0), ivbNm, bm, tiv32) }; return nil }()
			sub0 := func() any { if (ld0 == nil) { return nil }; return xaBeWasmF64x2SubP(xaAirVInstAt(i1, 1), nth(0, ld0)) }()
			ld1 := func() any { if (sub0 == nil) { return nil }; return xaBeWasmF64x2LdP(xaAirVInstAt(i1, 2), ivbNm, bm, tiv32) }()
			sub1 := func() any { if (ld1 == nil) { return nil }; return xaBeWasmF64x2SubP(xaAirVInstAt(i1, 3), nth(0, ld1)) }()
			sq0 := func() any { if (sub1 == nil) { return nil }; return xaBeWasmF64x2SqP(xaAirVInstAt(i1, 4), alHead(sub0)) }()
			sq1 := func() any { if (sq0 == nil) { return nil }; return xaBeWasmF64x2SqP(xaAirVInstAt(i1, 5), alHead(sub1)) }()
			in16 := xaAirVInstAt(i1, 6)
			in17 := xaAirVInstAt(i1, 7)
			addOk := ((!(sq1 == nil)) &&
				alEqual(alStr(xaAirInstOp(in16)), "l.fadd") &&
				alEq(xaAirVOpTag(nth(0, xaAirInstArgs(in16))), alSym("var")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(in16)))), sq0) &&
				alEq(xaAirVOpTag(nth(1, xaAirInstArgs(in16))), alSym("var")) &&
				alEqual(alStr(xaAirVOpArg1(nth(1, xaAirInstArgs(in16)))), sq1))
			sumNm := func() any { if alTruthy(addOk) { return alStr(xaAirVDstName(alHead(xaAirInstDsts(in16)))) }; return "" }()
			t1Cond := nth(0, xaAirTermArgs(t1))
			fcmpOk := alAnd(
				addOk,
				func() any {
					return (alEqual(alStr(xaAirInstOp(in17)), "l.fcmp") &&
						pairp(xaAirInstDsts(in17)) &&
						(xaListLen(xaAirInstArgs(in17)) == 3) &&
						alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(in17)))), "olt") &&
						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(in17))), alSym("var")) &&
						alEqual(alStr(xaAirVOpArg1(nth(1, xaAirInstArgs(in17)))), sumNm) &&
						alEq(xaAirVOpTag(nth(2, xaAirInstArgs(in17))), alSym("var")) &&
						alEq(xaAirVOpTag(t1Cond), alSym("var")) &&
						alEqual(alStr(xaAirVOpArg1(t1Cond)), alStr(xaAirVDstName(alHead(xaAirInstDsts(in17))))) &&
						(xaAirVOpArg2(nth(2, xaAirTermArgs(t1))) == nil))
				},
			)
			in20 := xaAirVInstAt(i2, 0)
			stepOk := (alEqual(alStr(xaAirInstOp(in20)), "l.add") &&
				alEq(xaAirVOpTag(nth(0, xaAirInstArgs(in20))), alSym("var")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(in20)))), ivbNm) &&
				alEq(xaAirVOpTag(nth(1, xaAirInstArgs(in20))), alSym("imm-i")) &&
				(xaAirVOpArg1(nth(1, xaAirInstArgs(in20))) == 8))
			stepAddNm := func() any { if (alTruthy(stepOk) && pairp(xaAirInstDsts(in20))) { return alStr(xaAirVDstName(alHead(xaAirInstDsts(in20)))) }; return "" }()
			stepDst := func() any {
				if (!alTruthy(stepOk)) {
					return nil
				} else if (n2 == 1) {
					return stepAddNm
				} else {
					in21 := xaAirVInstAt(i2, 1)
					if (alEqual(alStr(xaAirInstOp(in21)), "l.fix.word") &&
						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(in21))), alSym("var")) &&
						alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(in21)))), stepAddNm) &&
						pairp(xaAirInstDsts(in21))) {
						return alStr(xaAirVDstName(alHead(xaAirInstDsts(in21))))
					} else {
						return nil
					}
				}
			}()
			b2Jargs := xaAirVOpArg2(nth(0, xaAirTermArgs(t2)))
			b2Ok := alAnd(
				(!(stepDst == nil)),
				func() any {
					return xaBeWasmF64x2B2ArgsOkP(xaAirBlkParams(b0), b2Jargs, ivNm, stepDst)
				},
			)
			if (alTruthy(fcmpOk) &&
				alTruthy(b2Ok) &&
				alEqual(b0Thn, alStr(xaAirBlkName(b1))) &&
				alEqual(b1Els, alStr(xaAirBlkName(b2))) &&
				alEqual(b2Tgt, alStr(xaAirBlkName(b0))) &&
				(nth(2, ld0) == nth(2, ld1)) &&
				alTruthy(xaBeWasmF64x2InvVarP(alTail(sub0), ivNm, i0, n0, i1, n1, i2, n2)) &&
				alTruthy(xaBeWasmF64x2InvVarP(alTail(sub1), ivNm, i0, n0, i1, n1, i2, n2)) &&
				alTruthy(xaBeWasmF64x2InvVarP(nth(2, xaAirInstArgs(in17)), ivNm, i0, n0, i1, n1, i2, n2)) &&
				(alEq(xaAirVOpTag(endOp), alSym("imm-i")) ||
					alTruthy(xaBeWasmF64x2InvVarP(endOp, ivNm, i0, n0, i1, n1, i2, n2))) &&
				(!(alGet(fx_2, "tv3") == nil))) {
				hitNm := alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(t1))))
				dirRet := alAnd(
					(!(alTruthy(alGet(fx_2, "framed")))),
					func() any {
						return alAnd(
							(!(alTruthy(alGet(fx_2, "cold-wrap")))),
							func() any {
								return alAnd(
									(!(alTruthy(alGet(fx_2, "has-hnd")))),
									func() any {
										return alAnd(
											(alOr(alGet(fx_2, "nat"), func() any { return 0 }) == 0),
											func() any {
												return alAnd(
													alEqual(alGet(fx_2, "res"), []any{126}),
													func() any {
														return alAnd(
															(xaAirVOpArg2(nth(1, xaAirTermArgs(t1))) == nil),
															func() any {
																return xaBeWasmF64x2RetIvBlkP(blks, 0, alGet(fx_2, "nb"), hitNm, ivNm)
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
				return []any{
					ivLoc,
					endOp,
					nth(1, ld0),
					nth(1, ld1),
					nth(2, ld0),
					alTail(sub0),
					alTail(sub1),
					nth(2, xaAirInstArgs(in17)),
					dirRet,
				}
			} else {
				return nil
			}
		}
	}
}

// Emit `f64x2.lt(dx*dx + dy*dy, tv2)` for two contiguous f64 lanes at `bx+tiv+off` / `by+tiv+off` using `tmp`.
// local
func xaBeWasmF64x2PairLt(bx any, by any, tiv any, off any, tv0 any, tv1 any, tv2 any, tmp any, acc any) any {
	__th_1 := acc
	__th_2 := xaObjWasmLocalGet(bx, __th_1)
	__th_3 := xaObjWasmLocalGet(tiv, __th_2)
	__th_4 := xaObjWasmOp(106, __th_3)
	__th_5 := xaObjWasmSimd(0, __th_4)
	__th_6 := xaObjWasmUleb(3, __th_5)
	__th_7 := xaObjWasmUleb(off, __th_6)
	__th_8 := xaObjWasmLocalGet(tv0, __th_7)
	__th_9 := xaObjWasmSimd(241, __th_8)
	__th_10 := xaObjWasmLocalTee(tmp, __th_9)
	__th_11 := xaObjWasmLocalGet(tmp, __th_10)
	__th_12 := xaObjWasmSimd(242, __th_11)
	__th_13 := xaObjWasmLocalGet(by, __th_12)
	__th_14 := xaObjWasmLocalGet(tiv, __th_13)
	__th_15 := xaObjWasmOp(106, __th_14)
	__th_16 := xaObjWasmSimd(0, __th_15)
	__th_17 := xaObjWasmUleb(3, __th_16)
	__th_18 := xaObjWasmUleb(off, __th_17)
	__th_19 := xaObjWasmLocalGet(tv1, __th_18)
	__th_20 := xaObjWasmSimd(241, __th_19)
	__th_21 := xaObjWasmLocalTee(tmp, __th_20)
	__th_22 := xaObjWasmLocalGet(tmp, __th_21)
	__th_23 := xaObjWasmSimd(242, __th_22)
	__th_24 := xaObjWasmSimd(240, __th_23)
	__th_25 := xaObjWasmLocalGet(tv2, __th_24)
	return xaObjWasmSimd(73, __th_25)
}

// Emit exact hit-offset exit: `hit = tiv + (((tmsk & 1) == 0) << 3)` -> set `$mvn = 1` + `return`, or `br br-depth`.
// local
func xaBeWasmF64x2HitExit(tiv any, tmsk any, dirRet any, brDepth any, acc any) any {
	ah := xaObjWasmOp(
		106,
		xaObjWasmOp(
			116,
			xaObjWasmI32Const(
				3,
				xaObjWasmOp(
					69,
					xaObjWasmOp(113, xaObjWasmI32Const(1, xaObjWasmLocalGet(tmsk, xaObjWasmLocalGet(tiv, acc)))),
				),
			),
		),
	)
	if alTruthy(dirRet) {
		return xaObjWasmOp(15, xaObjWasmGlobalSet(xaBeWasmGMvn(), xaObjWasmI32Const(1, xaObjWasmOp(173, ah))))
	} else {
		return xaObjWasmBr(brDepth, xaObjWasmLocalSet(tiv, ah))
	}
}

// Emit hoisted v128-local f64x2 SIMD128 2-wide pre-loop with i64x2.bitmask exact hit index for early-exit 2D search.
func xaBeWasmEmitF64x2DistPreloop(m any, fx_2 any, mc any, acc any) any {
	ivLoc := nth(0, m)
	endOp := nth(1, m)
	bx := nth(2, m)
	by := nth(3, m)
	off := nth(4, m)
	xiOp := nth(5, m)
	yiOp := nth(6, m)
	thrOp := nth(7, m)
	dirRet := nth(8, m)
	tiv := alGet(fx_2, "tiv32")
	tend := alGet(fx_2, "ti2")
	tmsk := alGet(fx_2, "ti")
	tv0 := alGet(fx_2, "tv0")
	tv1 := alGet(fx_2, "tv1")
	tv2 := alGet(fx_2, "tv2")
	tv3 := alGet(fx_2, "tv3")
	rEnd := xaBeWasmOp(endOp, 126, nil, fx_2, mc, acc)
	g0 := xaObjWasmOp(
		88,
		xaObjWasmI64Const(2147483632, xaObjWasmLocalTee(alGet(fx_2, "ta"), alHead(rEnd))),
	)
	g1 := xaObjWasmOp(113, xaObjWasmOp(88, xaObjWasmI64Const(2147483632, xaObjWasmLocalGet(ivLoc, g0))))
	a0 := xaObjWasmIf(64, g1)
	a1 := xaObjWasmLocalSet(tend, xaObjWasmOp(167, xaObjWasmLocalGet(alGet(fx_2, "ta"), a0)))
	a2 := xaObjWasmLocalSet(tiv, xaObjWasmOp(167, xaObjWasmLocalGet(ivLoc, a1)))
	a2b := xaObjWasmIf(
		64,
		xaObjWasmOp(
			77,
			xaObjWasmLocalGet(tend, xaObjWasmOp(106, xaObjWasmI32Const(16, xaObjWasmLocalGet(tiv, a2)))),
		),
	)
	a2c := xaObjWasmLocalSet(tend, xaObjWasmOp(107, xaObjWasmI32Const(16, xaObjWasmLocalGet(tend, a2b))))
	rXi := xaBeWasmOp(xiOp, 124, nil, fx_2, alTail(rEnd), a2c)
	aXi := xaObjWasmLocalSet(tv0, xaObjWasmSimd(20, alHead(rXi)))
	rYi := xaBeWasmOp(yiOp, 124, nil, fx_2, alTail(rXi), aXi)
	aYi := xaObjWasmLocalSet(tv1, xaObjWasmSimd(20, alHead(rYi)))
	rTh := xaBeWasmOp(thrOp, 124, nil, fx_2, alTail(rYi), aYi)
	aTh := xaObjWasmLocalSet(tv2, xaObjWasmSimd(20, alHead(rTh)))
	a3 := xaObjWasmLoop(64, xaObjWasmBlock(64, aTh))
	a4 := xaObjWasmBrIf(1, xaObjWasmOp(75, xaObjWasmLocalGet(tend, xaObjWasmLocalGet(tiv, a3))))
	a7 := xaObjWasmIf(
		64,
		xaObjWasmLocalTee(
			tmsk,
			xaObjWasmSimd(196, xaBeWasmF64x2PairLt(bx, by, tiv, off, tv0, tv1, tv2, tv3, a4)),
		),
	)
	a8 := xaObjWasmEnd(xaBeWasmF64x2HitExit(tiv, tmsk, dirRet, 2, a7))
	a10 := xaObjWasmEnd(
		xaObjWasmEnd(
			xaObjWasmBr(
				0,
				xaObjWasmLocalSet(tiv, xaObjWasmOp(106, xaObjWasmI32Const(16, xaObjWasmLocalGet(tiv, a8)))),
			),
		),
	)
	a11 := xaObjWasmEnd(xaObjWasmEnd(xaObjWasmLocalSet(ivLoc, xaObjWasmOp(173, xaObjWasmLocalGet(tiv, a10)))))
	return alCons(a11, alTail(rTh))
}

// Emit SIMD128 (when `not ns`) or scalar 4x-unrolled unchecked 64-bit word fill loop for `rt_w1x_fill64`.
// Params: 0=dp, 1=nw, 2=w64, 3=res; Locals: 6=p32 (i32), 7=cnt32 (i32), 8=v (v128 when `not ns`).
// local
func xaBeWasmFill64Loop(ns any, acc any) any {
	if alTruthy(ns) {
		return xaBeWasmAsm(
			acc,
			lget(7),
			i32(4),
			op(79),
			if_(64),
			xaObjWasmLoop(64),
			lget(6),
			lget(2),
			mem(55, 3, 0),
			lget(6),
			lget(2),
			mem(55, 3, 8),
			lget(6),
			lget(2),
			mem(55, 3, 16),
			lget(6),
			lget(2),
			mem(55, 3, 24),
			lget(6),
			i32(32),
			op(106),
			lset(6),
			lget(7),
			i32(4),
			op(107),
			ltee(7),
			i32(4),
			op(79),
			xaObjWasmBrIf(0),
			end(),
			end(),
			lget(7),
			if_(64),
			xaObjWasmLoop(64),
			lget(6),
			lget(2),
			mem(55, 3, 0),
			lget(6),
			i32(8),
			op(106),
			lset(6),
			lget(7),
			i32(1),
			op(107),
			ltee(7),
			xaObjWasmBrIf(0),
			end(),
			end(),
		)
	} else {
		return xaBeWasmAsm(
			acc,
			lget(2),
			xaObjWasmSimd(18),
			lset(8),
			lget(7),
			i32(4),
			op(79),
			if_(64),
			xaObjWasmLoop(64),
			lget(6),
			lget(8),
			xaR5wVmem(11, 3, 0),
			lget(6),
			lget(8),
			xaR5wVmem(11, 3, 16),
			lget(6),
			i32(32),
			op(106),
			lset(6),
			lget(7),
			i32(4),
			op(107),
			ltee(7),
			i32(4),
			op(79),
			xaObjWasmBrIf(0),
			end(),
			end(),
			lget(7),
			i32(2),
			op(79),
			if_(64),
			lget(6),
			lget(8),
			xaR5wVmem(11, 3, 0),
			lget(6),
			i32(16),
			op(106),
			lset(6),
			lget(7),
			i32(2),
			op(107),
			lset(7),
			end(),
			lget(7),
			if_(64),
			lget(6),
			lget(2),
			mem(55, 3, 0),
			end(),
		)
	}
}

// Native Wasm32 bulk-memory leaf for `rt_w1x_fill64`: single bounds check, `memory.fill` for 0/-1, and unchecked
// SIMD128 (or scalar under `--wasm-no-simd`) stores for arbitrary 64-bit words.
func xaBeWasmFill64Rec(ns any) any {
	body := xaBeWasmAsm(
		nil,
		lget(1),
		i64(0),
		op(87),
		if_(64),
		i32(1),
		gset(xaBeWasmGMvn()),
		lget(3),
		op(15),
		end(),
		lget(1),
		i64(536870911),
		op(86),
		xaBeWasmOobBr(),
		lget(1),
		i64(3),
		op(134),
		ltee(4),
		gget(xaBeWasmGMemlim()),
		ltee(5),
		op(86),
		xaBeWasmOobBr(),
		lget(0),
		i64(4096),
		op(125),
		lget(5),
		lget(4),
		op(125),
		op(86),
		xaBeWasmOobBr(),
		lget(2),
		op(80),
		lget(2),
		i64(-1),
		op(81),
		op(114),
		if_(64),
		lget(0),
		op(167),
		lget(2),
		op(167),
		lget(4),
		op(167),
		mfill(),
		i32(1),
		gset(xaBeWasmGMvn()),
		lget(3),
		op(15),
		end(),
		lget(0),
		op(167),
		lset(6),
		lget(1),
		op(167),
		lset(7),
		xaBeWasmFill64Loop(ns),
		i32(1),
		gset(xaBeWasmGMvn()),
		lget(3),
	)
	return []any{
		"rt_w1x_fill64",
		[]any{126, 126, 126, 126},
		[]any{126},
		func() any { if alTruthy(ns) { return []any{126, 126, 127, 127} }; return []any{126, 126, 127, 127, 123} }(),
		body,
	}
}

// Bulk-memory Wasm32 overrides for strbuf/string/GC copy routines (replaces per-16B `__wasm_chk16` SIMD copy ladders
// with single hardware `memory.copy` ops; compatible with default, `--wasm-compact`, and `--wasm-embedded`).
func xaBeWasmBulkRtOverrides() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_reserve",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("extra"), alSym("i64")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
								248,
							},
							208,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call"), "rt_w1d_strbuf_err", alSym("sb")},
						[]any{alSym("ret"), []any{nil}, 0},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sb")}}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}},
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("n"), alSym("extra")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("need"), 268435456},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_prim_oob"},
						[]any{alSym("ret"), []any{nil}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("extra"), 0},
					[]any{alSym("ret"), alSym("sb"), alSym("n")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("unique"), 0},
						[]any{alSym("<="), alSym("need"), alSym("cap")},
						[]any{alSym("!="), []any{alSym("call"), "rt_w1d_strbuf_writable", alSym("sb")}, 0},
					},
					[]any{alSym("ret"), alSym("sb"), alSym("n")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("next"), alSym("i64"), alSym("cap")}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("next"), alSym("need")},
						[]any{
							alSym("set!"),
							alSym("next"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("next"), 134217728},
								268435456,
								[]any{alSym("shl"), alSym("next"), 1},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{alSym("call"), "rt_w1d_strbuf_alloc", alSym("next"), alSym("n")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("n"), 0},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 19}},
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sb")}, 19}},
								alSym("n"),
							},
						},
						[]any{alSym("ret"), alSym("out"), alSym("n")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_copy_long",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("src_i"), alSym("i64")},
				[]any{alSym("dst_i"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
				[]any{alSym("new_n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), alSym("dst_i")},
				[]any{alSym("i64->ptr"), alSym("src_i")},
				alSym("count"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sb")}},
				3,
				alSym("new_n"),
			},
			[]any{alSym("ret"), alSym("sb")},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_to_str_slow",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("n"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc_any", alSym("n")}}},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 14}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sb")}, 19}},
					alSym("n"),
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_fill_long",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("src_i"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), 16}},
				[]any{alSym("i64->ptr"), alSym("src_i")},
				alSym("n"),
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 2}}},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_copy_2gen",
			[]any{
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{alSym("ret"), alSym("v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("v"), alSym("tg")}},
						[]any{
							alSym("nsz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("ns"), 0},
									[]any{alSym("u>"), alSym("ne"), alSym("ns")},
								},
								[]any{alSym("-"), alSym("ne"), alSym("ns")},
								0,
							},
						},
						[]any{
							alSym("osz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{alSym("!="), alSym("os"), 0},
									[]any{alSym("u>"), alSym("oe"), alSym("os")},
								},
								[]any{alSym("-"), alSym("oe"), alSym("os")},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("os")}, alSym("osz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 5}},
									[]any{alSym("or"), []any{alSym("!="), alSym("is_maj"), 0}, []any{alSym("=="), alSym("os"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69648}},
											0,
										},
										0,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hdr"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 4}, 0},
												[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 144},
											},
											[]any{alSym("call-void"), "rt_w1s_sbin_mark", []any{alSym("-"), alSym("obj"), 16}},
										},
									},
								},
							},
							[]any{alSym("ret"), alSym("v")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
							[]any{alSym("ret"), []any{alSym("or"), []any{alSym("-"), alSym("hdr"), 1}, alSym("tg")}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{alSym("u>="), alSym("totb"), 262144},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("lv"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w1s_los_try_promote", alSym("obj"), alSym("hdr"), alSym("tg"), 1},
										},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("lv"), 0}, []any{alSym("ret"), alSym("lv")}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("dst"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
									},
									[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("to_slot")},
									0,
									[]any{alSym("+"), alSym("dst"), alSym("totb")},
								},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("hdr")},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("totb"), 24},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											8,
											[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											16,
											[]any{alSym("load"), alSym("i64"), alSym("op"), 16},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("totb"), 16},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											8,
											[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("totb"), 32},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("dp"),
													8,
													[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("dp"),
													16,
													[]any{alSym("load"), alSym("i64"), alSym("op"), 16},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("dp"),
													24,
													[]any{alSym("load"), alSym("i64"), alSym("op"), 24},
												},
											},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), 8}},
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
												[]any{alSym("-"), alSym("totb"), 8},
											},
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 0, []any{alSym("or"), alSym("dst"), 1}},
								[]any{alSym("ret"), []any{alSym("or"), alSym("dst"), alSym("tg")}},
							},
						},
					},
				},
			},
		},
	}
}

// Checked Wasm32 no-HW fallback for x86-64-only R5 filter modes 13..17 (inflate/jpeg_emit/jpeg_enc_row/jpeg_dec/vp8l_dec).
// Preserves tag/bounds validation, sandbox fuel, copy-on-write aliasing, and status-zeroing without pulling x86-64 routines.
// local
func xaBeWasmR5NoopExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_wasm_noop_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("flt_v")},
								[]any{alSym("val->i64"), alSym("bpp_v")},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
									},
								},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("flt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
						},
						[]any{
							alSym("rhdr"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rtg"), 5},
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								0,
							},
						},
						[]any{
							alSym("doff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("poff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("flt"), 15},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rhdr"), 248},
							[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("rw")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("flt"), 14},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("rhdr"), 248},
									[]any{alSym("!="), alSym("rhdr"), 184},
								},
								[]any{alSym("tailcall"), "rt_err_type_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 17},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rtg"), 2},
									[]any{alSym("tailcall"), "rt_err_type_val"},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("rtg"), 2}, []any{alSym("!="), alSym("rhdr"), 248}},
									[]any{alSym("tailcall"), "rt_err_type_val"},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("flt"), 13},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 40},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("flt"), 14}, []any{alSym("=="), alSym("flt"), 15}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("dlen"), 64},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 16},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u>"), alSym("poff"), alSym("dlen")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("dlen"), alSym("poff")}, 64},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 80},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("!="), alSym("dw"), alSym("pw")},
										[]any{
											alSym("or"),
											[]any{alSym("!="), alSym("rtg"), 5},
											[]any{alSym("!="), alSym("dw"), alSym("rw")},
										},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("flt"), 13},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("doff"), 32},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 14},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									56,
									[]any{alSym("trunc"), alSym("i32"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("flt"), 15},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											56,
											[]any{alSym("trunc"), alSym("i32"), 0},
										},
										[]any{
											alSym("store"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											60,
											[]any{alSym("trunc"), alSym("i32"), 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("flt"), 16},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("dp")},
												[]any{alSym("+"), alSym("poff"), 48},
												0,
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("dp")},
												[]any{alSym("+"), alSym("poff"), 56},
												0,
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("doff"), 72},
											0,
										},
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Wasm32 override for `rt_w1r5_png_unfilter` routing x86-64-only modes 13..17 to `rt_w1r5_wasm_noop_ext` so decode-only
// Wasm32 builds never retain `rt_w1r5_jpeg_enc_row_ext` or other dead x86-64-only AVX2/SWAR helpers.
func xaBeWasmR5PngOverrides() any {
	return []any{
		xaBeWasmR5NoopExtRoutine(),
		[]any{
			alSym("routine"),
			"rt_w1r5_png_unfilter",
			[]any{
				[]any{alSym("flt_v"), alSym("val")},
				[]any{alSym("bpp_v"), alSym("val")},
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff_v"), alSym("val")},
				[]any{alSym("raw"), alSym("val")},
				[]any{alSym("roff_v"), alSym("val")},
				[]any{alSym("prev"), alSym("val")},
				[]any{alSym("poff_v"), alSym("val")},
				[]any{alSym("rb_v"), alSym("val")},
				[]any{alSym("affine"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("flt_v")}, 7}, 0},
					[]any{alSym("u>"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3}, 6},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("f0"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym(">="), alSym("f0"), 13}, []any{alSym("<="), alSym("f0"), 17}},
						[]any{
							alSym("tailcall"),
							"rt_w1r5_wasm_noop_ext",
							alSym("flt_v"),
							alSym("bpp_v"),
							alSym("dst"),
							alSym("doff_v"),
							alSym("raw"),
							alSym("roff_v"),
							alSym("prev"),
							alSym("poff_v"),
							alSym("rb_v"),
							alSym("affine"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("f0"), 18},
							[]any{
								alSym("tailcall"),
								"rt_w1r5_vp8l_xform_u8_ext",
								alSym("flt_v"),
								alSym("bpp_v"),
								alSym("dst"),
								alSym("doff_v"),
								alSym("raw"),
								alSym("roff_v"),
								alSym("prev"),
								alSym("poff_v"),
								alSym("rb_v"),
								alSym("affine"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("f0"), 19},
								[]any{
									alSym("tailcall"),
									"rt_w1r5_jpeg_prog_ext",
									alSym("flt_v"),
									alSym("bpp_v"),
									alSym("dst"),
									alSym("doff_v"),
									alSym("raw"),
									alSym("roff_v"),
									alSym("prev"),
									alSym("poff_v"),
									alSym("rb_v"),
									alSym("affine"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("f0"), 20},
									[]any{
										alSym("tailcall"),
										"rt_w1r5_vp8_ext",
										alSym("flt_v"),
										alSym("bpp_v"),
										alSym("dst"),
										alSym("doff_v"),
										alSym("raw"),
										alSym("roff_v"),
										alSym("prev"),
										alSym("poff_v"),
										alSym("rb_v"),
										alSym("affine"),
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym(">="), alSym("f0"), 9}, []any{alSym("<="), alSym("f0"), 11}},
										[]any{
											alSym("tailcall"),
											"rt_w1r5_color_ext",
											alSym("flt_v"),
											alSym("bpp_v"),
											alSym("dst"),
											alSym("doff_v"),
											alSym("raw"),
											alSym("roff_v"),
											alSym("prev"),
											alSym("poff_v"),
											alSym("rb_v"),
											alSym("affine"),
										},
										[]any{
											alSym("tailcall"),
											"rt_w1r5_media_ext",
											alSym("flt_v"),
											alSym("bpp_v"),
											alSym("dst"),
											alSym("doff_v"),
											alSym("raw"),
											alSym("roff_v"),
											alSym("prev"),
											alSym("poff_v"),
											alSym("rb_v"),
											alSym("affine"),
										},
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
					[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
					[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("rtg"), 2},
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("rtg"), 5},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
										248,
									},
									248,
								},
							},
						},
						[]any{alSym("tailcall"), "rt_err_type_val"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("flt_v")},
									[]any{alSym("val->i64"), alSym("bpp_v")},
								},
								7,
							},
							0,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("doff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("roff_v")},
										[]any{
											alSym("or"),
											[]any{alSym("val->i64"), alSym("poff_v")},
											[]any{alSym("val->i64"), alSym("rb_v")},
										},
									},
								},
								7,
							},
							0,
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("flt"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
							},
							[]any{
								alSym("bpp"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
							},
							[]any{
								alSym("doff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
							},
							[]any{
								alSym("roff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
							},
							[]any{
								alSym("poff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
							},
							[]any{
								alSym("rb"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
							},
							[]any{
								alSym("dlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
							},
							[]any{
								alSym("plen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
							},
							[]any{
								alSym("rlen"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("rtg"), 2},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
								},
							},
							[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
							[]any{
								alSym("bpp_ok"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("bpp"), 1},
										[]any{alSym("=="), alSym("bpp"), 2},
										[]any{alSym("=="), alSym("bpp"), 3},
										[]any{alSym("=="), alSym("bpp"), 4},
										[]any{alSym("=="), alSym("bpp"), 6},
										[]any{alSym("=="), alSym("bpp"), 8},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("uprev"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">="), alSym("flt"), 2}, []any{alSym("<="), alSym("flt"), 4}},
									1,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("flt"), 6},
								[]any{alSym("=="), alSym("bpp_ok"), 0},
								[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
								[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
								[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
								[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
								[]any{alSym("u>"), alSym("poff"), alSym("plen")},
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("uprev"), 0},
									[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("plen"), alSym("poff")}},
								},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 0}, []any{alSym("ret"), alSym("dst")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sb"), 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), alSym("rb"), 5}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("p_ov"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("uprev"), 0},
											[]any{alSym("=="), alSym("dw"), alSym("pw")},
											[]any{
												alSym("or"),
												[]any{
													alSym("and"),
													[]any{alSym("u<"), alSym("poff"), alSym("doff")},
													[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("poff")}, alSym("rb")},
												},
												[]any{
													alSym("and"),
													[]any{alSym("u<="), alSym("doff"), alSym("poff")},
													[]any{alSym("u<"), []any{alSym("-"), alSym("poff"), alSym("doff")}, alSym("rb")},
												},
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("r_bwd"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("rtg"), 5},
											[]any{alSym("=="), alSym("dw"), alSym("rw")},
											[]any{alSym("u<"), alSym("roff"), alSym("doff")},
											[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("roff")}, alSym("rb")},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("in_p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("affine"), 0},
											[]any{alSym("!="), alSym("sb"), 2},
											[]any{alSym("=="), alSym("p_ov"), 0},
											[]any{alSym("=="), alSym("r_bwd"), 0},
											[]any{
												alSym("=="),
												[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
												1,
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("in_p"), 0},
										alSym("dst"),
										[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
									},
								},
								[]any{
									alSym("dp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
								},
								[]any{
									alSym("rp"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("val->i64"), alSym("raw")},
											[]any{alSym("if"), []any{alSym("=="), alSym("rtg"), 2}, 14, 11},
										},
										alSym("roff"),
									},
								},
								[]any{
									alSym("pp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}, alSym("poff")},
								},
								[]any{alSym("done"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dp"), alSym("rp")},
									[]any{alSym("set!"), alSym("done"), alSym("rb")},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{
												alSym("!="),
												[]any{alSym("val->i64"), alSym("out")},
												[]any{alSym("val->i64"), alSym("raw")},
											},
											[]any{alSym("u<="), []any{alSym("+"), alSym("doff"), alSym("rb")}, alSym("roff")},
											[]any{alSym("u<="), []any{alSym("+"), alSym("roff"), alSym("rb")}, alSym("doff")},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("dp")},
												[]any{alSym("i64->ptr"), alSym("rp")},
												alSym("rb"),
											},
											[]any{alSym("set!"), alSym("done"), alSym("rb")},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("disj"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("rtg"), 2},
													[]any{
														alSym("!="),
														[]any{alSym("val->i64"), alSym("out")},
														[]any{alSym("val->i64"), alSym("raw")},
													},
													[]any{alSym("u<="), []any{alSym("+"), alSym("doff"), alSym("rb")}, alSym("roff")},
													[]any{alSym("u<="), []any{alSym("+"), alSym("roff"), alSym("rb")}, alSym("doff")},
												},
												4096,
												0,
											},
										},
										[]any{
											alSym("fb"),
											alSym("i64"),
											[]any{
												alSym("or"),
												alSym("flt"),
												[]any{alSym("or"), []any{alSym("shl"), alSym("bpp"), 4}, alSym("disj")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_png_unfilter_hw",
														[]any{alSym("or"), alSym("fb"), 256},
														alSym("dp"),
														alSym("rp"),
														alSym("pp"),
														alSym("rb"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("done"), alSym("rb")},
								[]any{
									alSym("call-void"),
									"rt_w1r5_png_unfilter_sw",
									alSym("flt"),
									alSym("bpp"),
									alSym("dp"),
									alSym("rp"),
									alSym("pp"),
									alSym("rb"),
									alSym("done"),
								},
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
	}
}

// Map Wasm valtype byte to canonical declaration group rank (`i64` first so hottest 64-bit locals take `np+0..`).
// local
func xaBeWasmRfVtRank(vt any) any {
	if (vt == 126) {
		return 0
	} else if (vt == 127) {
		return 1
	} else if (vt == 124) {
		return 2
	} else if (vt == 125) {
		return 3
	} else {
		return 4
	}
}

// Scan forward `(loc/call/dbg/byte)` stream counting loop-weighted (`8x` inside `loop`) accesses per local.
// local
func xaBeWasmRfCount(xs any, cstk any, ldepth any, m any) any {
	if (xs == nil) {
		return m
	} else {
		x := alHead(xs)
		if pairp(x) {
			if alEq(alHead(x), alSym("loc")) {
				v := nth(2, x)
				w := func() any { if (ldepth > 0) { return 8 }; return 1 }()
				cur := alGet(m, v)
				nv := alWrap((func() any { if (cur == nil) { return 0 }; return cur }() + w))
				return xaBeWasmRfCount(
					alTail(xs),
					cstk,
					ldepth,
					alPut(m, v, func() any { if (nv > 500000) { return 500000 }; return nv }()),
				)
			} else {
				return xaBeWasmRfCount(alTail(xs), cstk, ldepth, m)
			}
		} else {
			cp := xaObjWasmPpCopyImm(x, alTail(xs), nil)
			cstk2 := func() any {
				if (x == 3) {
					return alCons(true, cstk)
				} else if ((x == 2) || (x == 4) || (x == 6)) {
					return alCons(nil, cstk)
				} else if ((x == 11) || (x == 24)) {
					if pairp(cstk) {
						return alTail(cstk)
					} else {
						return nil
					}
				} else {
					return cstk
				}
			}()
			ld2 := func() any {
				if (x == 3) {
					return alWrap((ldepth + 1))
				} else if (((x == 11) || (x == 24)) && pairp(cstk) && alTruthy(alHead(cstk))) {
					return alWrap((ldepth - 1))
				} else {
					return ldepth
				}
			}()
			return xaBeWasmRfCount(alHead(cp), cstk2, ld2, m)
		}
	}
}

// Build `(sort-key . (neg-w idx vt))` entries for used locals sorted by descending loop-weighted frequency.
// local
func xaBeWasmRfEnts(ls any, i any, cnt any, acc any) any {
	if (ls == nil) {
		return reverse(acc)
	} else {
		w := alGet(cnt, i)
		return xaBeWasmRfEnts(
			alTail(ls),
			alWrap((i + 1)),
			cnt,
			func() any { if (w == nil) { return acc }; return alCons([]any{alWrap((0 - w)), i, alHead(ls)}, acc) }(),
		)
	}
}

// Re-key `(neg-w idx vt)` entries by `(vt-rank * 1000000 - w) * 65536 + idx` for grouped descending-frequency ordering.
// local
func xaBeWasmRfBytype(es any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		nw := nth(0, e)
		idx := nth(1, e)
		vt := nth(2, e)
		k := alWrap((alWrap((alWrap((alWrap((xaBeWasmRfVtRank(vt) * 1000000)) + nw)) * 65536)) + idx))
		return xaBeWasmRfBytype(alTail(es), alCons(alCons(k, e), acc))
	}
}

// Loop-weighted frequency-sorted local relocalizer: top `128 - np` locals in 1-byte ULEB128 indices, `i64` first,
// descending frequency within each valtype run for both raw LEB128 savings and cross-function gzip LZ77 uniformity.
func xaBeWasmRelocalFreq(rev any, np any, locals any) any {
	cnt := xaBeWasmRfCount(reverse(rev), nil, 0, map[any]any{})
	es := xaAirRaSortCar(xaBeWasmRfEnts(locals, np, cnt, nil))
	sp := xaObjWasmPpSplit(es, alWrap((128 - np)), nil)
	hot := xaAirRaSortCar(xaBeWasmRfBytype(alHead(sp), nil))
	cold := xaAirRaSortCar(xaBeWasmRfBytype(alTail(sp), nil))
	a1 := xaObjWasmPpLassign(hot, np, nil, map[any]any{})
	a2 := xaObjWasmPpLassign(cold, alWrap((np + xaObjWasmLen(hot))), alHead(a1), alTail(a1))
	return alCons(reverse(alHead(a2)), alTail(a2))
}

// Tokenize resolved forward Wasm byte stream `xs` into a list of single-instruction token lists (or nil if EH ops exist).
// local
func xaBeWasmHsTok(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(alHead(xs)) {
		return xaBeWasmHsTok(alTail(xs), alCons([]any{alHead(xs)}, acc))
	} else {
		op := alHead(xs)
		if ((op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 24) || (op == 25)) {
			return nil
		} else {
			cp := xaObjWasmPpCopyImm(op, alTail(xs), []any{op})
			return xaBeWasmHsTok(alHead(cp), alCons(reverse(alTail(cp)), acc))
		}
	}
}

// True when instruction `ins` is a pure 0-arity push (`local.get`, `global.get`, or scalar `*.const`).
// local
func xaBeWasmHsPushP(ins any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alAnd(
				(!pairp(alHead(ins))),
				func() any {
					return func() any {
						op := alHead(ins)
						return ((op == 32) || (op == 35) || ((op >= 65) && (op <= 68)))
					}()
				},
			)
		},
	)
}

// True when instruction `ins` is `local.set D` (`33 ...`).
// local
func xaBeWasmHsSetP(ins any) any {
	return (pairp(ins) && (!pairp(alHead(ins))) && (alHead(ins) == 33))
}

// True when instruction `ins` is an unconditional control transfer (`unreachable`/`br`/`br_table`/`return`/`return_call*`).
// local
func xaBeWasmHsUncondP(ins any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alAnd(
				(!pairp(alHead(ins))),
				func() any {
					return func() any {
						op := alHead(ins)
						return ((op == 0) || (op == 12) || (op == 14) || (op == 15) || (op == 18) || (op == 19))
					}()
				},
			)
		},
	)
}

// True when every index in `ends` has a matching `(push; local.set D)` pair at offset `-2*k` equal to `p-ref`/`s-ref`.
// local
func xaBeWasmHsAllEqP(iv any, ends any, start any, k any, pRef any, sRef any, touched any) any {
	if (ends == nil) {
		return true
	} else {
		e := alWrap((alHead(ends) - alWrap((2 * k))))
		p := alWrap((e - 1))
		if ((p > start) &&
			(alGet(touched, e) == nil) &&
			(alGet(touched, p) == nil) &&
			alEqual(alVecRef(iv, e), sRef) &&
			alEqual(alVecRef(iv, p), pRef)) {
			return xaBeWasmHsAllEqP(iv, alTail(ends), start, k, pRef, sRef, touched)
		} else {
			return nil
		}
	}
}

// Count maximal number of matching trailing `(push; local.set D)` copy units across `ends`, returning `(cnt . rev-units)`.
// local
func xaBeWasmHsMatchSuf(iv any, ends any, start any, k any, touched any, acc any) any {
	e0 := alWrap((alHead(ends) - alWrap((2 * k))))
	p0 := alWrap((e0 - 1))
	if (!((p0 > start) && (alGet(touched, e0) == nil) && (alGet(touched, p0) == nil))) {
		return alCons(k, acc)
	} else {
		sRef := alVecRef(iv, e0)
		pRef := alVecRef(iv, p0)
		if (alTruthy(xaBeWasmHsSetP(sRef)) &&
			alTruthy(xaBeWasmHsPushP(pRef)) &&
			alTruthy(xaBeWasmHsAllEqP(iv, alTail(ends), start, k, pRef, sRef, touched))) {
			return xaBeWasmHsMatchSuf(iv, ends, start, alWrap((k + 1)), touched, alCons(pRef, alCons(sRef, acc)))
		} else {
			return alCons(k, acc)
		}
	}
}

// Mark deleted indices `[e - 2*m + 1 .. e]` for every `e` in `ends` into `del-m` and `touched`.
// local
func xaBeWasmHsMarkOne(e any, rem any, delM any, touched any) any {
	if (rem <= 0) {
		return alCons(delM, touched)
	} else {
		return xaBeWasmHsMarkOne(
			alWrap((e - 1)),
			alWrap((rem - 1)),
			alPut(delM, e, true),
			alPut(touched, e, true),
		)
	}
}

// Mark all `m` hoisted copy units across every exit index in `ends`.
// local
func xaBeWasmHsMarkEnds(ends any, nins any, delM any, touched any) any {
	if (ends == nil) {
		return alCons(delM, touched)
	} else {
		r := xaBeWasmHsMarkOne(alHead(ends), nins, delM, touched)
		return xaBeWasmHsMarkEnds(alTail(ends), nins, alHead(r), alTail(r))
	}
}

// Update stack frame at depth `d`: when `is-br` add `pos` to `br-list`, else mark `has-brif = t`.
// local
func xaBeWasmHsStkMark(stk any, d any, pos any, isBr any, prev any) any {
	if (stk == nil) {
		return xaRevPrepend(prev, stk)
	} else if (d == 0) {
		f := alHead(stk)
		f2 := func() any { if alTruthy(isBr) { return []any{nth(0, f), nth(1, f), nth(2, f), alCons(pos, nth(3, f)), nth(4, f), nth(5, f)} }; return []any{nth(0, f), nth(1, f), nth(2, f), nth(3, f), true, nth(5, f)} }()
		return xaRevPrepend(prev, alCons(f2, alTail(stk)))
	} else {
		return xaBeWasmHsStkMark(alTail(stk), alWrap((d - 1)), pos, isBr, alCons(alHead(stk), prev))
	}
}

// Mark all `rem` target depths of a `br_table` instruction on `stk` as `has-brif = t`.
// local
func xaBeWasmHsMarkBrt(bs any, rem any, stk any) any {
	if (rem <= 0) {
		return stk
	} else {
		r := xaObjWasmPpUleb(bs, 0, 1)
		return xaBeWasmHsMarkBrt(alTail(r), alWrap((rem - 1)), xaBeWasmHsStkMark(stk, alHead(r), 0, nil, nil))
	}
}

// Map branch positions `bs` to their immediately preceding instruction indices `(b - 1)`.
// local
func xaBeWasmHsBrPrevs(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaBeWasmHsBrPrevs(alTail(bs), alCons(alWrap((alHead(bs) - 1)), acc))
	}
}

// Try hoisting common trailing `(push; local.set D)` units out of closed frame `fr` at `end-idx`.
// local
func xaBeWasmHsTryEnd(iv any, fr any, endIdx any, delM any, insM any, touched any) any {
	kind := nth(0, fr)
	bt := nth(1, fr)
	st := nth(2, fr)
	brs := nth(3, fr)
	bad := nth(4, fr)
	el := nth(5, fr)
	ends := func() any {
		if (alTruthy(bad) || (!(alGet(touched, endIdx) == nil)) || (!(bt == 64))) {
			return nil
		} else if ((kind == 2) && pairp(brs)) {
			ftOk := ((alWrap((endIdx - 1)) > st) &&
				(!(alTruthy(xaBeWasmHsUncondP(alVecRef(iv, alWrap((endIdx - 1))))))))
			return xaBeWasmHsBrPrevs(
				brs,
				func() any { if alTruthy(ftOk) { return []any{alWrap((endIdx - 1))} }; return nil }(),
			)
		} else if ((kind == 4) &&
			(brs == nil) &&
			(el > st) &&
			(alWrap((el - 1)) > st) &&
			(alWrap((endIdx - 1)) > el) &&
			(!(alTruthy(xaBeWasmHsUncondP(alVecRef(iv, alWrap((el - 1))))))) &&
			(!(alTruthy(xaBeWasmHsUncondP(alVecRef(iv, alWrap((endIdx - 1)))))))) {
			return []any{alWrap((el - 1)), alWrap((endIdx - 1))}
		} else {
			return nil
		}
	}()
	if ((ends == nil) || (alTail(ends) == nil)) {
		return []any{delM, insM, touched, nil}
	} else {
		m := xaBeWasmHsMatchSuf(iv, ends, st, 0, touched, nil)
		cnt := alHead(m)
		if (cnt <= 0) {
			return []any{delM, insM, touched, nil}
		} else {
			mk := xaBeWasmHsMarkEnds(ends, alWrap((2 * cnt)), delM, alPut(touched, endIdx, true))
			return []any{alHead(mk), alPut(insM, endIdx, alTail(m)), alTail(mk), true}
		}
	}
}

// Forward structured scan over instruction vector `iv[i..n)` collecting common-suffix hoists.
// local
func xaBeWasmHsScan(iv any, i any, n any, stk any, delM any, insM any, touched any, chg any) any {
	if (i >= n) {
		return []any{delM, insM, chg}
	} else {
		ins := alVecRef(iv, i)
		op := func() any { if pairp(alHead(ins)) { return -1 }; return alHead(ins) }()
		if ((op == 2) || (op == 3) || (op == 4)) {
			bt := func() any { if pairp(alTail(ins)) { return alHead(alTail(ins)) }; return 0 }()
			return xaBeWasmHsScan(
				iv,
				alWrap((i + 1)),
				n,
				alCons([]any{op, bt, i, nil, nil, -1}, stk),
				delM,
				insM,
				touched,
				chg,
			)
		} else if ((op == 5) && pairp(stk)) {
			f := alHead(stk)
			f2 := []any{nth(0, f), nth(1, f), nth(2, f), nth(3, f), nth(4, f), i}
			return xaBeWasmHsScan(iv, alWrap((i + 1)), n, alCons(f2, alTail(stk)), delM, insM, touched, chg)
		} else if (op == 12) {
			d := alHead(xaObjWasmPpUleb(alTail(ins), 0, 1))
			return xaBeWasmHsScan(
				iv,
				alWrap((i + 1)),
				n,
				xaBeWasmHsStkMark(stk, d, i, true, nil),
				delM,
				insM,
				touched,
				chg,
			)
		} else if (op == 13) {
			d := alHead(xaObjWasmPpUleb(alTail(ins), 0, 1))
			return xaBeWasmHsScan(
				iv,
				alWrap((i + 1)),
				n,
				xaBeWasmHsStkMark(stk, d, i, nil, nil),
				delM,
				insM,
				touched,
				chg,
			)
		} else if (op == 14) {
			rn := xaObjWasmPpUleb(alTail(ins), 0, 1)
			stk2 := xaBeWasmHsMarkBrt(alTail(rn), alWrap((alHead(rn) + 1)), stk)
			return xaBeWasmHsScan(iv, alWrap((i + 1)), n, stk2, delM, insM, touched, chg)
		} else if ((op == 11) && pairp(stk)) {
			r := xaBeWasmHsTryEnd(iv, alHead(stk), i, delM, insM, touched)
			return xaBeWasmHsScan(
				iv,
				alWrap((i + 1)),
				n,
				alTail(stk),
				nth(0, r),
				nth(1, r),
				nth(2, r),
				alOr(chg, func() any { return nth(3, r) }),
			)
		} else {
			return xaBeWasmHsScan(iv, alWrap((i + 1)), n, stk, delM, insM, touched, chg)
		}
	}
}

// Flatten a list of single-instruction token lists onto reversed accumulator `acc`.
// local
func xaBeWasmHsEmitList(insns any, acc any) any {
	if (insns == nil) {
		return acc
	} else {
		return xaBeWasmHsEmitList(alTail(insns), xaRevPrepend(alHead(insns), acc))
	}
}

// Rebuild flat forward byte stream from `iv[i..n)` applying `del-m` deletions and `ins-m` post-`end` insertions.
// local
func xaBeWasmHsRebuild(iv any, i any, n any, delM any, insM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		a1 := func() any { if (!(alGet(delM, i) == nil)) { return acc }; return xaRevPrepend(alVecRef(iv, i), acc) }()
		ex := alGet(insM, i)
		a2 := func() any { if (ex == nil) { return a1 }; return xaBeWasmHsEmitList(ex, a1) }()
		return xaBeWasmHsRebuild(iv, alWrap((i + 1)), n, delM, insM, a2)
	}
}

// Run up to `fuel` passes of `block 64` & `if 64 .. else .. end` common-suffix `(push; local.set)` hoisting.
// local
func xaBeWasmHoistBlkSufFix(xs any, fuel any) any {
	if (fuel <= 0) {
		return xs
	} else {
		toks := xaBeWasmHsTok(xs, nil)
		if (toks == nil) {
			return xs
		} else {
			iv := xaAirListToVec(toks)
			n := alLen(iv)
			sc := xaBeWasmHsScan(iv, 0, n, nil, map[any]any{}, map[any]any{}, map[any]any{}, nil)
			if (!(alTruthy(nth(2, sc)))) {
				return xs
			} else {
				return xaBeWasmHoistBlkSufFix(
					xaBeWasmHsRebuild(iv, 0, n, nth(0, sc), nth(1, sc), nil),
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Hoist identical trailing `(push; local.set D)` edge copies out of `block 64` and `if 64 .. else .. end` frames.
func xaBeWasmHoistBlkSuf(xs any) any {
	return xaBeWasmHoistBlkSufFix(xs, 2)
}

// Body of multi-value 2-slot shadow-stack reload `__wasm_r{a}{b}` `() -> (i64, i64)`.
func xaBeWasmRslot2Body(a any, b any) any {
	return []any{
		nil,
		xaBeWasmAsm(
			nil,
			gget(xaBeWasmGTsb()),
			mem(41, 3, alWrap((8 * a))),
			gget(xaBeWasmGTsb()),
			mem(41, 3, alWrap((8 * b))),
		),
	}
}

// Body of multi-value 3-slot shadow-stack reload `__wasm_r012` `() -> (i64, i64, i64)`.
func xaBeWasmRslot3Body(a any, b any, c any) any {
	return []any{
		nil,
		xaBeWasmAsm(
			nil,
			gget(xaBeWasmGTsb()),
			mem(41, 3, alWrap((8 * a))),
			gget(xaBeWasmGTsb()),
			mem(41, 3, alWrap((8 * b))),
			gget(xaBeWasmGTsb()),
			mem(41, 3, alWrap((8 * c))),
		),
	}
}

// Body of 2-slot shadow-stack spill `__wasm_w{a}{b}` `(i64, i64) -> ()`.
func xaBeWasmWslot2Body(a any, b any) any {
	return []any{
		nil,
		xaBeWasmAsm(
			nil,
			gget(xaBeWasmGTsb()),
			lget(0),
			mem(55, 3, alWrap((8 * a))),
			gget(xaBeWasmGTsb()),
			lget(1),
			mem(55, 3, alWrap((8 * b))),
		),
	}
}

// Body of 3-slot shadow-stack spill `__wasm_w012` `(i64, i64, i64) -> ()`.
func xaBeWasmWslot3Body(a any, b any, c any) any {
	return []any{
		nil,
		xaBeWasmAsm(
			nil,
			gget(xaBeWasmGTsb()),
			lget(0),
			mem(55, 3, alWrap((8 * a))),
			gget(xaBeWasmGTsb()),
			lget(1),
			mem(55, 3, alWrap((8 * b))),
			gget(xaBeWasmGTsb()),
			lget(2),
			mem(55, 3, alWrap((8 * c))),
		),
	}
}

// Register paired reload/spill stub targets into `stub-m` when `--wasm-compact` is active.
func xaBeWasmStubPeepMapExt(mc any, m any) any {
	if (!(alTruthy(xaBeWasmO(mc, "compact")))) {
		return m
	} else {
		r0 := xaBeWasmFnInfo("__wasm_r0", mc)
		r1 := xaBeWasmFnInfo("__wasm_r1", mc)
		r2 := xaBeWasmFnInfo("__wasm_r2", mc)
		r3 := xaBeWasmFnInfo("__wasm_r3", mc)
		w0 := xaBeWasmFnInfo("__wasm_w0", mc)
		w1 := xaBeWasmFnInfo("__wasm_w1", mc)
		w2 := xaBeWasmFnInfo("__wasm_w2", mc)
		w3 := xaBeWasmFnInfo("__wasm_w3", mc)
		r01 := xaBeWasmFnInfo("__wasm_r01", mc)
		r012 := xaBeWasmFnInfo("__wasm_r012", mc)
		r23 := xaBeWasmFnInfo("__wasm_r23", mc)
		w01 := xaBeWasmFnInfo("__wasm_w01", mc)
		w012 := xaBeWasmFnInfo("__wasm_w012", mc)
		w23 := xaBeWasmFnInfo("__wasm_w23", mc)
		m1 := func() any {
			if (alTruthy(r0) && alTruthy(r1) && alTruthy(r01)) {
				return alPut(m, nth(0, r0), []any{
					alSym("rpair"),
					nth(0, r1),
					nth(0, r01),
					func() any { if alTruthy(r2) { return nth(0, r2) }; return -1 }(),
					func() any { if alTruthy(r012) { return nth(0, r012) }; return -1 }(),
				})
			} else {
				return m
			}
		}()
		m2 := func() any { if (alTruthy(r2) && alTruthy(r3) && alTruthy(r23)) { return alPut(m1, nth(0, r2), []any{alSym("rpair"), nth(0, r3), nth(0, r23), -1, -1}) }; return m1 }()
		m3 := func() any {
			if (alTruthy(w0) && alTruthy(w1) && alTruthy(w01)) {
				return alPut(m2, nth(0, w0), []any{
					alSym("wpair"),
					nth(0, w1),
					nth(0, w01),
					func() any { if alTruthy(w2) { return nth(0, w2) }; return -1 }(),
					func() any { if alTruthy(w012) { return nth(0, w012) }; return -1 }(),
				})
			} else {
				return m2
			}
		}()
		m4 := func() any { if (alTruthy(w2) && alTruthy(w3) && alTruthy(w23)) { return alPut(m3, nth(0, w2), []any{alSym("wpair"), nth(0, w3), nth(0, w23), -1, -1}) }; return m3 }()
		m5 := func() any { if alTruthy(r01) { return alPut(m4, alSym("r01"), nth(0, r01)) }; return m4 }()
		m6 := func() any { if alTruthy(r012) { return alPut(m5, alSym("r012"), nth(0, r012)) }; return m5 }()
		m7 := func() any { if alTruthy(r23) { return alPut(m6, alSym("r23"), nth(0, r23)) }; return m6 }()
		m8 := func() any { if alTruthy(w01) { return alPut(m7, alSym("w01"), nth(0, w01)) }; return m7 }()
		m9 := func() any { if alTruthy(w012) { return alPut(m8, alSym("w012"), nth(0, w012)) }; return m8 }()
		if alTruthy(w23) {
			return alPut(m9, alSym("w23"), nth(0, w23))
		} else {
			return m9
		}
	}
}

// Match `local.set L` at head of forward byte stream `xs`, returning `(list L rest dbg-rev)` or nil.
// local
func xaBeWasmMatchLset(xs any, d0 any) any {
	sk := xaObjWasmPpSkipDbg(xs, d0)
	r := alHead(sk)
	if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 33)) {
		u := xaObjWasmPpUleb(alTail(r), 0, 1)
		return []any{alHead(u), alTail(u), alTail(sk)}
	} else {
		return nil
	}
}

// Match `call target` at head of forward byte stream `xs`, returning `(rest . dbg-rev)` or nil.
// local
func xaBeWasmMatchCallFi(xs any, target any, d0 any) any {
	sk := xaObjWasmPpSkipDbg(xs, d0)
	r := alHead(sk)
	if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 16)) {
		u := xaObjWasmPpUleb(alTail(r), 0, 1)
		if (alHead(u) == target) {
			return alCons(alTail(u), alTail(sk))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Fold `call __wasm_r0; lset A; call __wasm_r1; lset B [; call __wasm_r2; lset C]` -> multi-value `r01`/`r012` (distinct locals).
func xaBeWasmPeepRslotPair(ent any, rest any, acc any) any {
	ma := xaBeWasmMatchLset(rest, nil)
	if (ma == nil) {
		return nil
	} else {
		la := nth(0, ma)
		mc1 := xaBeWasmMatchCallFi(nth(1, ma), nth(1, ent), nth(2, ma))
		if (mc1 == nil) {
			return nil
		} else {
			mb := xaBeWasmMatchLset(alHead(mc1), alTail(mc1))
			if ((mb == nil) || (nth(0, mb) == la)) {
				return nil
			} else {
				lb := nth(0, mb)
				f2 := nth(3, ent)
				f012 := nth(4, ent)
				mc2 := func() any { if ((f2 >= 0) && (f012 >= 0)) { return xaBeWasmMatchCallFi(nth(1, mb), f2, nth(2, mb)) }; return nil }()
				mc3 := func() any { if (mc2 == nil) { return nil }; return xaBeWasmMatchLset(alHead(mc2), alTail(mc2)) }()
				if ((!(mc3 == nil)) && (!(nth(0, mc3) == la)) && (!(nth(0, mc3) == lb))) {
					lc := nth(0, mc3)
					a1 := func() any {
						__th_1 := acc
						__th_2 := xaObjWasmCall(f012, __th_1)
						__th_3 := xaObjWasmPpRevcat(reverse(nth(2, mc3)), __th_2)
						__th_4 := xaObjWasmLocalSet(lc, __th_3)
						__th_5 := xaObjWasmLocalSet(lb, __th_4)
						return xaObjWasmLocalSet(la, __th_5)
					}()
					return alCons(nth(1, mc3), a1)
				} else {
					a1 := func() any {
						__th_1 := acc
						__th_2 := xaObjWasmCall(nth(2, ent), __th_1)
						__th_3 := xaObjWasmPpRevcat(reverse(nth(2, mb)), __th_2)
						__th_4 := xaObjWasmLocalSet(lb, __th_3)
						return xaObjWasmLocalSet(la, __th_4)
					}()
					return alCons(nth(1, mb), a1)
				}
			}
		}
	}
}

// Fold `call __wasm_w0; <push1>; call __wasm_w1 [; <push2>; call __wasm_w2]` -> `<push1> [<push2>]; call __wasm_w01/w012`.
func xaBeWasmPeepWslotPair(ent any, rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, nil)
	r := alHead(sk)
	if (!(pairp(r) &&
		(!pairp(alHead(r))) &&
		((alHead(r) == 32) || (alHead(r) == 66) || (alHead(r) == 35)))) {
		return nil
	} else {
		op := alHead(r)
		cp := xaObjWasmPpCopyImm(op, alTail(r), []any{op})
		mc1 := xaBeWasmMatchCallFi(alHead(cp), nth(1, ent), alTail(sk))
		if (mc1 == nil) {
			return nil
		} else {
			f2 := nth(3, ent)
			f012 := nth(4, ent)
			sk2 := func() any { if ((f2 >= 0) && (f012 >= 0)) { return xaObjWasmPpSkipDbg(alHead(mc1), alTail(mc1)) }; return nil }()
			r2 := func() any { if (sk2 == nil) { return nil }; return alHead(sk2) }()
			cp2 := func() any {
				if (pairp(r2) &&
					(!pairp(alHead(r2))) &&
					((alHead(r2) == 32) || (alHead(r2) == 66) || (alHead(r2) == 35))) {
					return xaObjWasmPpCopyImm(alHead(r2), alTail(r2), []any{alHead(r2)})
				} else {
					return nil
				}
			}()
			mc2 := func() any { if (cp2 == nil) { return nil }; return xaBeWasmMatchCallFi(alHead(cp2), f2, alTail(sk2)) }()
			if (!(mc2 == nil)) {
				a1 := xaObjWasmPpRevcat(reverse(alTail(mc2)), acc)
				a2 := xaObjWasmPpRevcat(reverse(alTail(cp)), a1)
				a3 := xaObjWasmPpRevcat(reverse(alTail(cp2)), a2)
				return alCons(alHead(mc2), xaObjWasmCall(f012, a3))
			} else {
				a1 := xaObjWasmPpRevcat(reverse(alTail(mc1)), acc)
				a2 := xaObjWasmPpRevcat(reverse(alTail(cp)), a1)
				return alCons(alHead(mc1), xaObjWasmCall(nth(2, ent), a2))
			}
		}
	}
}

// Fold `i32.wrap_i64 (167); i64.extend_i32_s (172)` -> 1-byte `i64.extend32_s (196)`, preserving `(dbg src)`.
// Defers when followed by `167`, `80`, or `66 0` so downstream `peep-ext-dup`/`peep-ext-z` folds still fire.
func xaBeWasmPeepWrapExt(rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 172)) {
		r2 := alTail(r)
		nx := func() any { if (pairp(r2) && (!pairp(alHead(r2)))) { return alHead(r2) }; return -1 }()
		defer_ := ((nx == 167) ||
			(nx == 80) ||
			((nx == 66) && pairp(alTail(r2)) && (!pairp(alHead(alTail(r2)))) && (alHead(alTail(r2)) == 0)))
		if alTruthy(defer_) {
			return nil
		} else {
			return []any{r2, nil, alCons(196, alTail(sk))}
		}
	} else {
		return nil
	}
}

// True when frame at depth `d` on `cstk` is a void `block` (0) or void `loop` (1).
// local
func xaBeWasmCstkVoidP(cstk any, d any) any {
	if (cstk == nil) {
		return nil
	} else if (d == 0) {
		return ((alHead(cstk) == 0) || (alHead(cstk) == 1))
	} else {
		return xaBeWasmCstkVoidP(alTail(cstk), alWrap((d - 1)))
	}
}

// Post-coloring `i32.eqz` folds: `i32.eqz; if A else B end` -> `if B else A end`, `i32.eqz; br_if L1; br L2` -> `br_if L2; br L1`,
// and `i32.eqz; i32.eqz; (br_if|if)` -> `(br_if|if)`. Returns `(rest . acc)` or nil.
func xaBeWasmPcpEqz(rest any, cstk any, acc any) any {
	nx1 := xaBeWasmPcpNext(rest, nil)
	if ((nx1 == nil) || pairp(alHead(alHead(nx1)))) {
		return nil
	} else {
		op1 := alHead(alHead(nx1))
		r1 := alTail(alHead(nx1))
		d1 := alTail(nx1)
		if ((op1 == 4) && pairp(r1) && (!pairp(alHead(r1)))) {
			sp := xaBeWasmPeepSplitIf(alTail(r1), 0, nil, nil, nil)
			if (sp == nil) {
				return nil
			} else {
				reord := xaAppendFast(nth(1, sp), alCons(5, xaAppendFast(nth(0, sp), alCons(11, nth(2, sp)))))
				return alCons(alCons(4, alCons(alHead(r1), reord)), xaBeWasmPcpEmitDbg(reverse(d1), acc))
			}
		} else if (op1 == 13) {
			u1 := xaObjWasmPpUleb(r1, 0, 1)
			l1 := alHead(u1)
			nx2 := xaBeWasmPcpNext(alTail(u1), d1)
			if ((!(nx2 == nil)) && (!pairp(alHead(alHead(nx2)))) && (alHead(alHead(nx2)) == 12)) {
				u2 := xaObjWasmPpUleb(alTail(alHead(nx2)), 0, 1)
				l2 := alHead(u2)
				if (alTruthy(xaBeWasmCstkVoidP(cstk, l1)) && alTruthy(xaBeWasmCstkVoidP(cstk, l2))) {
					a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), acc)
					return alCons(alTail(u2), xaObjWasmBr(l1, xaObjWasmBrIf(l2, a1)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (op1 == 69) {
			nx2 := xaBeWasmPcpNext(r1, d1)
			if ((!(nx2 == nil)) &&
				(!pairp(alHead(alHead(nx2)))) &&
				((alHead(alHead(nx2)) == 13) || (alHead(alHead(nx2)) == 4))) {
				return alCons(alHead(nx2), xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), acc))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Post-coloring 2-push sinking: `p-rev; (loc 33 X); <push Y>; <push Z>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; <push Z>; p-rev`.
func xaBeWasmPcpSink2(pRev any, after any, np any, gcnt any, stubM any, acc any) any {
	nx1 := xaBeWasmPcpNext(after, nil)
	if (!((!(nx1 == nil)) &&
		pairp(alHead(alHead(nx1))) &&
		alEq(alHead(alHead(alHead(nx1))), alSym("loc")) &&
		(nth(1, alHead(alHead(nx1))) == 33))) {
		return nil
	} else {
		x := nth(2, alHead(alHead(nx1)))
		if (!((x >= np) && alEqual(alGet(gcnt, x), 1))) {
			return nil
		} else {
			nx2 := xaBeWasmPcpNext(alTail(alHead(nx1)), nil)
			if (nx2 == nil) {
				return nil
			} else {
				py := xaBeWasmPcpPush(alHead(nx2), x, stubM)
				if (py == nil) {
					return nil
				} else {
					nx3 := xaBeWasmPcpNext(alHead(py), nil)
					if (nx3 == nil) {
						return nil
					} else {
						pz := xaBeWasmPcpPush(alHead(nx3), x, stubM)
						if (pz == nil) {
							return nil
						} else {
							nx4 := xaBeWasmPcpNext(alHead(pz), nil)
							if ((!(nx4 == nil)) &&
								pairp(alHead(alHead(nx4))) &&
								alEq(alHead(alHead(alHead(nx4))), alSym("loc")) &&
								(nth(1, alHead(alHead(nx4))) == 32) &&
								(nth(2, alHead(alHead(nx4))) == x)) {
								a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), acc)
								a2 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), a1)
								a3 := xaBeWasmPcpEmitDbg(reverse(alTail(py)), a2)
								a4 := xaBeWasmPcpEmitDbg(reverse(alTail(nx3)), a3)
								a5 := xaBeWasmPcpEmitDbg(reverse(alTail(pz)), a4)
								a6 := xaBeWasmPcpEmitDbg(reverse(alTail(nx4)), a5)
								return alCons(alTail(alHead(nx4)), xaBeWasmPcpEmitDbg(reverse(pRev), a6))
							} else {
								return nil
							}
						}
					}
				}
			}
		}
	}
}

// True when `cond-op` is a treed `(l.not b1)` or `(l.ne x 0)` whose inverted form emits fewer bytes (`i64.eqz` vs `i64.eqz; i32.eqz`).
func xaBeWasmBrPreferInvP(condOp any, fx_2 any) any {
	if (!(alEq(xaAirVOpTag(condOp), alSym("var")))) {
		return nil
	} else {
		tr := xaBeWasmTreeOf(xaAirVOpArg1(condOp), fx_2)
		if (tr == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(tr))
			as := xaAirInstArgs(tr)
			return (alEqual(op, "l.not") ||
				(alEqual(op, "l.ne") &&
					pairp(as) &&
					pairp(alTail(as)) &&
					((alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) && (xaAirVOpArg1(nth(1, as)) == 0)) ||
						(alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) && (xaAirVOpArg1(nth(0, as)) == 0)))))
		}
	}
}

// Emit branchless `select` when `br c bt bf` targets the same block `j` with 1 non-`v128` block param, or return nil.
func xaBeWasmEmitBrSelect(c0 any, bt any, bf any, bi any, fx_2 any, mc any, acc any) any {
	ti := xaBeWasmEdgeIdx(bt, fx_2)
	fi := xaBeWasmEdgeIdx(bf, fx_2)
	if (!(ti == fi)) {
		return nil
	} else {
		ps := alGet(alGet(fx_2, "bparams"), ti)
		ta := xaAirVOpArg2(bt)
		fa := xaAirVOpArg2(bf)
		if (!(pairp(ps) &&
			(alTail(ps) == nil) &&
			pairp(ta) &&
			(alTail(ta) == nil) &&
			pairp(fa) &&
			(alTail(fa) == nil))) {
			return nil
		} else {
			p := alHead(ps)
			sk := xaBeWasmSlotOf(p, fx_2)
			vt := func() any { if (sk == nil) { return xaBeWasmLvt(p, fx_2) }; return 126 }()
			if (vt == 123) {
				return nil
			} else {
				inv := xaBeWasmBrPreferInvP(c0, fx_2)
				v1 := func() any { if alTruthy(inv) { return alHead(fa) }; return alHead(ta) }()
				v2 := func() any { if alTruthy(inv) { return alHead(ta) }; return alHead(fa) }()
				a0 := xaBeWasmSlotPre(sk, fx_2, acc)
				r1 := xaBeWasmOp(v1, vt, nil, fx_2, mc, a0)
				r2 := xaBeWasmOp(v2, vt, nil, fx_2, alTail(r1), alHead(r1))
				r3 := xaBeWasmPushBrCond(c0, inv, fx_2, alTail(r2), alHead(r2))
				a1 := xaBeWasmSetPre(p, sk, vt, fx_2, alCons(27, alHead(r3)))
				return alCons(func() any {
					if (ti == alWrap((bi + 1))) {
						return a1
					} else if (ti > bi) {
						return xaObjWasmBr(xaBeWasmFwdDepth(bi, ti, 0, fx_2), a1)
					} else {
						return xaBeWasmBackEdge(bi, ti, 0, fx_2, a1)
					}
				}(), alTail(r3))
			}
		}
	}
}

// True when block `b` is a single-pred param-free non-loop block ending in `(jump (join ...))`.
// local
func xaBeWasmInlif2ArmP(blks1 any, bidx1 any, preds1 any, lend any, ends any, bi any, arm any, join any) any {
	b := xaAirVBlkAt(blks1, arm)
	tm := xaAirBlkTerm(b)
	return (alEqual(alGet(preds1, arm), []any{bi}) &&
		(xaAirBlkParams(b) == nil) &&
		(alGet(lend, arm) == nil) &&
		(alGet(ends, arm) == nil) &&
		(!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		(alGet(bidx1, xaAirVOpArg1(alHead(xaAirTermArgs(tm)))) == join))
}

// Detect 2-arm acyclic `if-else` diamond `(bi -> (bi+1, bi+2) -> bi+3)`, returning `(list t-blk join f-blk inv-p 'sel2)` or nil.
func xaBeWasmScfgInlif2Try(blks1 any, bidx1 any, preds1 any, lend any, ends any, bi any, nr any) any {
	if (alWrap((bi + 3)) >= nr) {
		return nil
	} else {
		b1 := alWrap((bi + 1))
		b2 := alWrap((bi + 2))
		join := alWrap((bi + 3))
		tm := xaAirBlkTerm(xaAirVBlkAt(blks1, bi))
		if (!((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(alGet(ends, bi) == nil) &&
			(alGet(lend, join) == nil) &&
			alTruthy(xaBeWasmInlif2ArmP(blks1, bidx1, preds1, lend, ends, bi, b1, join)) &&
			alTruthy(xaBeWasmInlif2ArmP(blks1, bidx1, preds1, lend, ends, bi, b2, join)))) {
			return nil
		} else {
			args := xaAirTermArgs(tm)
			bt := nth(1, args)
			bf := nth(2, args)
			ti := alGet(bidx1, xaAirVOpArg1(bt))
			fi := alGet(bidx1, xaAirVOpArg1(bf))
			if ((ti == b1) && (fi == b2) && (xaAirVOpArg2(bt) == nil) && (xaAirVOpArg2(bf) == nil)) {
				return []any{b1, join, b2, nil, alSym("sel2")}
			} else if ((ti == b2) && (fi == b1) && (xaAirVOpArg2(bt) == nil) && (xaAirVOpArg2(bf) == nil)) {
				return []any{b1, join, b2, true, alSym("sel2")}
			} else {
				return nil
			}
		}
	}
}

// Emit 2-arm diamond `(bi -> (b1, b2) -> join)` as branchless `select` when pure 1-param, else `if 64 ... else ... end`.
func xaBeWasmScfgEmitInlif2(blks any, bi any, il any, fx_2 any, mc any, acc any) any {
	b1 := nth(0, il)
	join := nth(1, il)
	b2 := nth(2, il)
	invP := nth(3, il)
	b0 := xaAirVBlkAt(blks, bi)
	i0 := xaAirBlkInsts(b0)
	r0 := xaBeWasmEmitInsts(i0, 0, xaAirVNinsts(i0), bi, fx_2, mc, acc)
	c0 := nth(0, xaAirTermArgs(xaAirBlkTerm(b0)))
	ba := xaAirVBlkAt(blks, b1)
	bb := xaAirVBlkAt(blks, b2)
	ia := xaAirBlkInsts(ba)
	ib := xaAirBlkInsts(bb)
	jp := alGet(alGet(fx_2, "bparams"), join)
	ea := xaAirVOpArg2(alHead(xaAirTermArgs(xaAirBlkTerm(ba))))
	eb := xaAirVOpArg2(alHead(xaAirTermArgs(xaAirBlkTerm(bb))))
	if (pairp(jp) &&
		(alTail(jp) == nil) &&
		pairp(ea) &&
		(alTail(ea) == nil) &&
		pairp(eb) &&
		(alTail(eb) == nil) &&
		alTruthy(xaBeWasmInlifAllSkippedP(ia, 0, xaAirVNinsts(ia), fx_2)) &&
		alTruthy(xaBeWasmInlifAllSkippedP(ib, 0, xaAirVNinsts(ib), fx_2)) &&
		(!(func() any {
			sk := xaBeWasmSlotOf(alHead(jp), fx_2)
			if (sk == nil) {
				return xaBeWasmLvt(alHead(jp), fx_2)
			} else {
				return 126
			}
		}() == 123))) {
		p := alHead(jp)
		sk := xaBeWasmSlotOf(p, fx_2)
		vt := func() any { if (sk == nil) { return xaBeWasmLvt(p, fx_2) }; return 126 }()
		a0 := xaBeWasmSlotPre(sk, fx_2, alHead(r0))
		r1 := xaBeWasmOp(alHead(ea), vt, nil, fx_2, alTail(r0), a0)
		r2 := xaBeWasmOp(alHead(eb), vt, nil, fx_2, alTail(r1), alHead(r1))
		r3 := xaBeWasmPushBrCond(c0, invP, fx_2, alTail(r2), alHead(r2))
		return alCons(xaBeWasmSetPre(p, sk, vt, fx_2, alCons(27, alHead(r3))), alTail(r3))
	} else {
		r1 := xaBeWasmPushBrCond(c0, invP, fx_2, alTail(r0), alHead(r0))
		ra0 := xaBeWasmEmitInsts(
			ia,
			0,
			xaAirVNinsts(ia),
			b1,
			alPut(fx_2, "cur-bi", b1),
			alTail(r1),
			xaObjWasmIf(64, alHead(r1)),
		)
		ra1 := xaBeWasmEdgeCopy(
			alHead(xaAirTermArgs(xaAirBlkTerm(ba))),
			join,
			alPut(fx_2, "cur-bi", b1),
			alTail(ra0),
			alHead(ra0),
		)
		rb0 := xaBeWasmEmitInsts(
			ib,
			0,
			xaAirVNinsts(ib),
			b2,
			alPut(fx_2, "cur-bi", b2),
			alTail(ra1),
			xaObjWasmElse(alHead(ra1)),
		)
		rb1 := xaBeWasmEdgeCopy(
			alHead(xaAirTermArgs(xaAirBlkTerm(bb))),
			join,
			alPut(fx_2, "cur-bi", b2),
			alTail(rb0),
			alHead(rb0),
		)
		return alCons(xaObjWasmEnd(alHead(rb1)), alTail(rb1))
	}
}

// Unit self-test for Wave-2 Wasm32 passes (positive + hostile-negative: relocal, hoist, wrap-ext, eqz, pairs, sink2).
func xaBeWasmWave2Selftest() any {
	rfFwd := []any{
		3,
		64,
		[]any{alSym("loc"), 32, 2},
		[]any{alSym("loc"), 33, 2},
		11,
		[]any{alSym("loc"), 32, 1},
		[]any{alSym("loc"), 33, 1},
		11,
	}
	rf := xaBeWasmRelocalFreq(reverse(rfFwd), 1, []any{126, 126})
	hsOk := xaBeWasmHoistBlkSuf([]any{2, 64, 32, 0, 4, 64, 32, 1, 33, 5, 12, 1, 11, 32, 1, 33, 5, 11, 11})
	hsNeg := xaBeWasmHoistBlkSuf([]any{2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11})
	weOk := xaBeWasmPeepWrapExt([]any{172, 11}, nil)
	weDef := xaBeWasmPeepWrapExt([]any{172, 167, 11}, nil)
	eqOk := xaBeWasmPcpEqz([]any{13, 0, 12, 1, 11}, []any{0, 0}, nil)
	eqNv := xaBeWasmPcpEqz([]any{13, 0, 12, 1, 11}, []any{2, 0}, nil)
	sm := alPut(alPut(alPut(alPut(alPut(alPut(map[any]any{}, 100, []any{alSym("rpair"), 101, 105, -1, -1}), 101, alCons(alSym("rslot"), 1)), 102, []any{alSym("wpair"), 103, 106, -1, -1}), 103, alCons(alSym("wslot"), 1)), alSym("r01"), 105), alSym("w01"), 106)
	rpOk := xaBeWasmPeepRslotPair(
		[]any{alSym("rpair"), 101, 105, -1, -1},
		[]any{33, 5, 16, 101, 33, 6, 11},
		nil,
	)
	rpAl := xaBeWasmPeepRslotPair(
		[]any{alSym("rpair"), 101, 105, -1, -1},
		[]any{33, 5, 16, 101, 33, 5, 11},
		nil,
	)
	wpOk := xaBeWasmPeepWslotPair([]any{alSym("wpair"), 103, 106, -1, -1}, []any{32, 6, 16, 103, 11}, nil)
	gc := alPut(map[any]any{}, 5, 1)
	s2Ok := xaBeWasmPcpSink2(
		[]any{[]any{alSym("loc"), 32, 1}},
		[]any{
			[]any{alSym("loc"), 33, 5},
			[]any{alSym("loc"), 32, 2},
			[]any{alSym("loc"), 32, 3},
			[]any{alSym("loc"), 32, 5},
			11,
		},
		1,
		gc,
		sm,
		nil,
	)
	s2Al := xaBeWasmPcpSink2(
		[]any{[]any{alSym("loc"), 32, 1}},
		[]any{
			[]any{alSym("loc"), 33, 5},
			[]any{alSym("loc"), 32, 5},
			[]any{alSym("loc"), 32, 3},
			[]any{alSym("loc"), 32, 5},
			11,
		},
		1,
		gc,
		sm,
		nil,
	)
	return (alEqual(alGet(alTail(rf), 2), 1) &&
		alEqual(alGet(alTail(rf), 1), 2) &&
		alEqual(hsOk, []any{2, 64, 32, 0, 4, 64, 12, 1, 11, 11, 32, 1, 33, 5, 11}) &&
		alEqual(hsNeg, []any{2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11}) &&
		(!(weOk == nil)) &&
		alEqual(nth(2, weOk), []any{196}) &&
		(weDef == nil) &&
		(!(eqOk == nil)) &&
		alEqual(reverse(alTail(eqOk)), []any{13, 1, 12, 0}) &&
		(eqNv == nil) &&
		(!(rpOk == nil)) &&
		alEqual(reverse(alTail(rpOk)), []any{16, 105, 33, 6, 33, 5}) &&
		(rpAl == nil) &&
		(!(wpOk == nil)) &&
		alEqual(reverse(alTail(wpOk)), []any{32, 6, 16, 106}) &&
		(!(s2Ok == nil)) &&
		alEqual(reverse(alTail(s2Ok)), []any{[]any{alSym("loc"), 32, 2}, []any{alSym("loc"), 32, 3}, []any{alSym("loc"), 32, 1}}) &&
		(s2Al == nil))
}

