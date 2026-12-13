// [Alien pure view (go) | 153 fns, 0 structs | 2 effectful]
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
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Emit a 0xFD-prefixed SIMD128 memory instruction with `(align, offset)` memarg.
// local
func xaR4wVmem(sub any, align any, off any, acc any) any {
	return xaObjWasmUleb(off, xaObjWasmUleb(align, xaObjWasmSimd(sub, acc)))
}

// Emit `v128.load align=0 offset=off`.
// local
func xaR4wVld(off any, acc any) any {
	return xaR4wVmem(0, 0, off, acc)
}

// Emit `v128.store align=0 offset=off`.
// local
func xaR4wVst(off any, acc any) any {
	return xaR4wVmem(11, 0, off, acc)
}

// Emit `i8x16.shuffle` with 16 lane-index immediate bytes.
// local
func xaR4wShuf(lanes any, acc any) any {
	return xaObjWasmSimdBytes(13, lanes, acc)
}

// Emit `v128.const` with 16 raw immediate bytes.
// local
func xaR4wVconst(bs any, acc any) any {
	return xaObjWasmSimdBytes(12, bs, acc)
}

// Emit `v128.const` all-zero vector.
// local
func xaR4wVzero(acc any) any {
	return xaR4wVconst([]any{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, acc)
}

// Emit `local.set dst (i32.wrap_i64 (local.get src))`.
// local
func xaR4wWrap(src any, dst any, acc any) any {
	return xaBeWasmAsm(acc, lget(src), op(167), lset(dst))
}

// Emit `local.set loc (i32.add (local.get loc) (i32.const imm))`.
// local
func xaR4wAdd32(loc any, imm any, acc any) any {
	return xaBeWasmAsm(acc, lget(loc), i32(imm), op(106), lset(loc))
}

// Emit `if ((local.tee loc (i32.sub (local.get loc) step)) > 0) br_if 0`.
// local
func xaR4wLoopDec(loc any, step any, acc any) any {
	return xaBeWasmAsm(acc, lget(loc), i32(step), op(107), ltee(loc), i32(0), op(74), xaObjWasmBrIf(0))
}

// Emit a list of `n` repeated valtype bytes onto `acc`.
// local
func xaR4wRep(n any, vt any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaR4wRep(alWrap((n - 1)), vt, alCons(vt, acc))
	}
}

// Emit one 16B/iter SIMD128 byte-op loop for `rt_r4_byte_op_hw` (locals: 6=dp, 7=ap, 8=bp, 9=rem, 11=va, 12=vb, 13=vone).
// local
func xaR4wByteOpLoop(kind any, acc any) any {
	a0 := xaBeWasmAsm(acc, xaObjWasmLoop(64), lget(6), lget(7), xaR4wVld(0), lget(8), xaR4wVld(0))
	a1 := func() any {
		if (kind == 0) {
			return xaObjWasmSimd(110, a0)
		} else if (kind == 1) {
			return xaObjWasmSimd(113, a0)
		} else if (kind == 2) {
			return xaBeWasmAsm(
				a0,
				lset(12),
				lset(11),
				lget(11),
				lget(12),
				xaObjWasmSimd(123),
				lget(11),
				lget(12),
				xaObjWasmSimd(81),
				lget(13),
				xaObjWasmSimd(78),
				xaObjWasmSimd(113),
			)
		} else if (kind == 3) {
			return xaBeWasmAsm(
				a0,
				lset(12),
				lset(11),
				lget(11),
				lget(12),
				xaObjWasmSimd(121),
				lget(11),
				lget(12),
				xaObjWasmSimd(119),
				xaObjWasmSimd(113),
			)
		} else if (kind == 4) {
			return xaObjWasmSimd(119, a0)
		} else {
			return xaObjWasmSimd(121, a0)
		}
	}()
	return xaBeWasmAsm(
		a1,
		xaR4wVst(0),
		xaR4wAdd32(6, 16),
		xaR4wAdd32(7, 16),
		xaR4wAdd32(8, 16),
		xaR4wLoopDec(9, 16),
		end(),
	)
}

// Emit `rt_r4_byte_op_hw(op, dst, a, b, cnt16, mode) -> 0` using 16B/iter SIMD128 ops 0..5.
// local
func xaR4wByteOpRec() any {
	body := xaBeWasmAsm(
		nil,
		xaR4wWrap(1, 6),
		xaR4wWrap(2, 7),
		xaR4wWrap(3, 8),
		xaR4wWrap(4, 9),
		xaR4wWrap(0, 10),
		lget(10),
		op(69),
		if_(64),
		xaR4wByteOpLoop(0),
		else_(),
		lget(10),
		i32(1),
		op(70),
		if_(64),
		xaR4wByteOpLoop(1),
		else_(),
		lget(10),
		i32(2),
		op(70),
		if_(64),
		i32(1),
		xaObjWasmSimd(15),
		lset(13),
		xaR4wByteOpLoop(2),
		else_(),
		lget(10),
		i32(3),
		op(70),
		if_(64),
		xaR4wByteOpLoop(3),
		else_(),
		lget(10),
		i32(4),
		op(70),
		if_(64),
		xaR4wByteOpLoop(4),
		else_(),
		xaR4wByteOpLoop(5),
		end(),
		end(),
		end(),
		end(),
		end(),
		i64(0),
	)
	return []any{
		"rt_r4_byte_op_hw",
		xaR4wRep(6, 126, nil),
		[]any{126},
		[]any{127, 127, 127, 127, 127, 123, 123, 123},
		body,
	}
}

// Pack one 3-bit swizzle lane `k` (0..3) from local 7 (`perm`) into locals 9 (`idx4`) and 10 (`or4`).
// local
func xaR4wSwizzleLane(k any, acc any) any {
	sh := alWrap((k * 3))
	bsh := alWrap((k * 8))
	return xaBeWasmAsm(
		acc,
		lget(7),
		i32(sh),
		op(118),
		i32(7),
		op(113),
		ltee(11),
		i32(4),
		op(72),
		if_(127),
		lget(11),
		else_(),
		i32(255),
		end(),
		i32(bsh),
		op(116),
		lget(9),
		op(114),
		lset(9),
		lget(11),
		i32(5),
		op(70),
		if_(64),
		lget(10),
		i32(255),
		i32(bsh),
		op(116),
		op(114),
		lset(10),
		end(),
	)
}

// Emit `rt_r4_swizzle4_hw(dst, src, perm, cnt_px4, mode) -> 0` using `i8x16.swizzle` + `v128.or` at 4 px/iter.
// local
func xaR4wSwizzle4Rec() any {
	body := xaBeWasmAsm(
		nil,
		xaR4wWrap(0, 5),
		xaR4wWrap(1, 6),
		xaR4wWrap(2, 7),
		xaR4wWrap(3, 8),
		xaR4wSwizzleLane(0),
		xaR4wSwizzleLane(1),
		xaR4wSwizzleLane(2),
		xaR4wSwizzleLane(3),
		lget(9),
		xaObjWasmSimd(17),
		xaR4wVconst([]any{0, 0, 0, 0, 4, 4, 4, 4, 8, 8, 8, 8, 12, 12, 12, 12}),
		xaObjWasmSimd(112),
		lset(12),
		lget(10),
		xaObjWasmSimd(17),
		lset(13),
		xaObjWasmLoop(64),
		lget(5),
		lget(6),
		xaR4wVld(0),
		lget(12),
		xaObjWasmSimd(14),
		lget(13),
		xaObjWasmSimd(80),
		xaR4wVst(0),
		xaR4wAdd32(5, 16),
		xaR4wAdd32(6, 16),
		xaR4wLoopDec(8, 4),
		end(),
		i64(0),
	)
	return []any{
		"rt_r4_swizzle4_hw",
		xaR4wRep(5, 126, nil),
		[]any{126},
		[]any{127, 127, 127, 127, 127, 127, 127, 123, 123},
		body,
	}
}

// Emit the 2-channel 16-pixel deinterleave loop onto `acc` (6=d0, 7=d1, 10=sp, 11=rem, 14=v0, 15=v1).
// local
func xaR4wDeint2Loop(acc any) any {
	return xaBeWasmAsm(
		acc,
		xaObjWasmLoop(64),
		lget(10),
		xaR4wVld(0),
		lset(14),
		lget(10),
		xaR4wVld(16),
		lset(15),
		lget(6),
		lget(14),
		lget(15),
		xaR4wShuf([]any{0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30}),
		xaR4wVst(0),
		lget(7),
		lget(14),
		lget(15),
		xaR4wShuf([]any{1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31}),
		xaR4wVst(0),
		xaR4wAdd32(6, 16),
		xaR4wAdd32(7, 16),
		xaR4wAdd32(10, 32),
		xaR4wLoopDec(11, 16),
		end(),
	)
}

// Emit the 3-channel 16-pixel deinterleave loop onto `acc` (6..8=d0..d2, 10=sp, 11=rem, 14..16=v0..v2).
// local
func xaR4wDeint3Loop(acc any) any {
	return xaBeWasmAsm(
		acc,
		xaObjWasmLoop(64),
		lget(10),
		xaR4wVld(0),
		lset(14),
		lget(10),
		xaR4wVld(16),
		lset(15),
		lget(10),
		xaR4wVld(32),
		lset(16),
		lget(6),
		lget(14),
		lget(15),
		xaR4wShuf([]any{0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 0, 0, 0, 0, 0}),
		lget(16),
		xaR4wShuf([]any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 17, 20, 23, 26, 29}),
		xaR4wVst(0),
		lget(7),
		lget(14),
		lget(15),
		xaR4wShuf([]any{1, 4, 7, 10, 13, 16, 19, 22, 25, 28, 31, 0, 0, 0, 0, 0}),
		lget(16),
		xaR4wShuf([]any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 18, 21, 24, 27, 30}),
		xaR4wVst(0),
		lget(8),
		lget(14),
		lget(15),
		xaR4wShuf([]any{2, 5, 8, 11, 14, 17, 20, 23, 26, 29, 0, 0, 0, 0, 0, 0}),
		lget(16),
		xaR4wShuf([]any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 16, 19, 22, 25, 28, 31}),
		xaR4wVst(0),
		xaR4wAdd32(6, 16),
		xaR4wAdd32(7, 16),
		xaR4wAdd32(8, 16),
		xaR4wAdd32(10, 48),
		xaR4wLoopDec(11, 16),
		end(),
	)
}

// Emit the 4-channel 16-pixel deinterleave loop onto `acc` (6..9=d0..d3, 10=sp, 11=rem, 14..21=v0..v3,t0..t3).
// local
func xaR4wDeint4Loop(acc any) any {
	lo8 := []any{0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23}
	hi8 := []any{8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31}
	g01 := []any{0, 4, 8, 12, 16, 20, 24, 28, 1, 5, 9, 13, 17, 21, 25, 29}
	g23 := []any{2, 6, 10, 14, 18, 22, 26, 30, 3, 7, 11, 15, 19, 23, 27, 31}
	return xaBeWasmAsm(
		acc,
		xaObjWasmLoop(64),
		lget(10),
		xaR4wVld(0),
		lset(14),
		lget(10),
		xaR4wVld(16),
		lset(15),
		lget(10),
		xaR4wVld(32),
		lset(16),
		lget(10),
		xaR4wVld(48),
		lset(17),
		lget(14),
		lget(15),
		xaR4wShuf(g01),
		lset(18),
		lget(16),
		lget(17),
		xaR4wShuf(g01),
		lset(19),
		lget(14),
		lget(15),
		xaR4wShuf(g23),
		lset(20),
		lget(16),
		lget(17),
		xaR4wShuf(g23),
		lset(21),
		lget(6),
		lget(18),
		lget(19),
		xaR4wShuf(lo8),
		xaR4wVst(0),
		lget(7),
		lget(18),
		lget(19),
		xaR4wShuf(hi8),
		xaR4wVst(0),
		lget(8),
		lget(20),
		lget(21),
		xaR4wShuf(lo8),
		xaR4wVst(0),
		lget(9),
		lget(20),
		lget(21),
		xaR4wShuf(hi8),
		xaR4wVst(0),
		xaR4wAdd32(6, 16),
		xaR4wAdd32(7, 16),
		xaR4wAdd32(8, 16),
		xaR4wAdd32(9, 16),
		xaR4wAdd32(10, 64),
		xaR4wLoopDec(11, 16),
		end(),
	)
}

// Emit `rt_r4_deinterleave_hw(dst, dstr, src, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
// local
func xaR4wDeinterleaveRec() any {
	body := xaBeWasmAsm(
		nil,
		xaR4wWrap(0, 6),
		xaR4wWrap(1, 13),
		xaR4wWrap(2, 10),
		xaR4wWrap(3, 12),
		xaR4wWrap(4, 11),
		lget(6),
		lget(13),
		op(106),
		ltee(7),
		lget(13),
		op(106),
		ltee(8),
		lget(13),
		op(106),
		lset(9),
		lget(12),
		i32(2),
		op(70),
		if_(64),
		xaR4wDeint2Loop(),
		else_(),
		lget(12),
		i32(3),
		op(70),
		if_(64),
		xaR4wDeint3Loop(),
		else_(),
		xaR4wDeint4Loop(),
		end(),
		end(),
		i64(0),
	)
	return []any{
		"rt_r4_deinterleave_hw",
		xaR4wRep(6, 126, nil),
		[]any{126},
		xaR4wRep(8, 127, xaR4wRep(8, 123, nil)),
		body,
	}
}

// Emit the 2-channel 16-pixel interleave loop onto `acc` (6=dp, 7=s0, 8=s1, 11=rem, 14=c0, 15=c1).
// local
func xaR4wInt2Loop(acc any) any {
	return xaBeWasmAsm(
		acc,
		xaObjWasmLoop(64),
		lget(7),
		xaR4wVld(0),
		lset(14),
		lget(8),
		xaR4wVld(0),
		lset(15),
		lget(6),
		lget(14),
		lget(15),
		xaR4wShuf([]any{0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23}),
		xaR4wVst(0),
		lget(6),
		lget(14),
		lget(15),
		xaR4wShuf([]any{8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31}),
		xaR4wVst(16),
		xaR4wAdd32(6, 32),
		xaR4wAdd32(7, 16),
		xaR4wAdd32(8, 16),
		xaR4wLoopDec(11, 16),
		end(),
	)
}

// Emit the 3-channel 16-pixel interleave loop onto `acc` (6=dp, 7..9=s0..s2, 11=rem, 14..16=c0..c2).
// local
func xaR4wInt3Loop(acc any) any {
	return xaBeWasmAsm(
		acc,
		xaObjWasmLoop(64),
		lget(7),
		xaR4wVld(0),
		lset(14),
		lget(8),
		xaR4wVld(0),
		lset(15),
		lget(9),
		xaR4wVld(0),
		lset(16),
		lget(6),
		lget(14),
		lget(15),
		xaR4wShuf([]any{0, 16, 0, 1, 17, 0, 2, 18, 0, 3, 19, 0, 4, 20, 0, 5}),
		lget(16),
		xaR4wShuf([]any{0, 1, 16, 3, 4, 17, 6, 7, 18, 9, 10, 19, 12, 13, 20, 15}),
		xaR4wVst(0),
		lget(6),
		lget(14),
		lget(15),
		xaR4wShuf([]any{21, 0, 6, 22, 0, 7, 23, 0, 8, 24, 0, 9, 25, 0, 10, 26}),
		lget(16),
		xaR4wShuf([]any{0, 21, 2, 3, 22, 5, 6, 23, 8, 9, 24, 11, 12, 25, 14, 15}),
		xaR4wVst(16),
		lget(6),
		lget(14),
		lget(15),
		xaR4wShuf([]any{0, 11, 27, 0, 12, 28, 0, 13, 29, 0, 14, 30, 0, 15, 31, 0}),
		lget(16),
		xaR4wShuf([]any{26, 1, 2, 27, 4, 5, 28, 7, 8, 29, 10, 11, 30, 13, 14, 31}),
		xaR4wVst(32),
		xaR4wAdd32(6, 48),
		xaR4wAdd32(7, 16),
		xaR4wAdd32(8, 16),
		xaR4wAdd32(9, 16),
		xaR4wLoopDec(11, 16),
		end(),
	)
}

// Emit the 4-channel 16-pixel interleave loop onto `acc` (6=dp, 7..10=s0..s3, 11=rem, 14..21=c0..c3,t0..t3).
// local
func xaR4wInt4Loop(acc any) any {
	z0 := []any{0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23}
	z1 := []any{8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31}
	w0 := []any{0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23}
	w1 := []any{8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31}
	return xaBeWasmAsm(
		acc,
		xaObjWasmLoop(64),
		lget(7),
		xaR4wVld(0),
		lset(14),
		lget(8),
		xaR4wVld(0),
		lset(15),
		lget(9),
		xaR4wVld(0),
		lset(16),
		lget(10),
		xaR4wVld(0),
		lset(17),
		lget(14),
		lget(15),
		xaR4wShuf(z0),
		lset(18),
		lget(14),
		lget(15),
		xaR4wShuf(z1),
		lset(19),
		lget(16),
		lget(17),
		xaR4wShuf(z0),
		lset(20),
		lget(16),
		lget(17),
		xaR4wShuf(z1),
		lset(21),
		lget(6),
		lget(18),
		lget(20),
		xaR4wShuf(w0),
		xaR4wVst(0),
		lget(6),
		lget(18),
		lget(20),
		xaR4wShuf(w1),
		xaR4wVst(16),
		lget(6),
		lget(19),
		lget(21),
		xaR4wShuf(w0),
		xaR4wVst(32),
		lget(6),
		lget(19),
		lget(21),
		xaR4wShuf(w1),
		xaR4wVst(48),
		xaR4wAdd32(6, 64),
		xaR4wAdd32(7, 16),
		xaR4wAdd32(8, 16),
		xaR4wAdd32(9, 16),
		xaR4wAdd32(10, 16),
		xaR4wLoopDec(11, 16),
		end(),
	)
}

// Emit `rt_r4_interleave_hw(dst, src, sstr, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
// local
func xaR4wInterleaveRec() any {
	body := xaBeWasmAsm(
		nil,
		xaR4wWrap(0, 6),
		xaR4wWrap(1, 7),
		xaR4wWrap(2, 13),
		xaR4wWrap(3, 12),
		xaR4wWrap(4, 11),
		lget(7),
		lget(13),
		op(106),
		ltee(8),
		lget(13),
		op(106),
		ltee(9),
		lget(13),
		op(106),
		lset(10),
		lget(12),
		i32(2),
		op(70),
		if_(64),
		xaR4wInt2Loop(),
		else_(),
		lget(12),
		i32(3),
		op(70),
		if_(64),
		xaR4wInt3Loop(),
		else_(),
		xaR4wInt4Loop(),
		end(),
		end(),
		i64(0),
	)
	return []any{
		"rt_r4_interleave_hw",
		xaR4wRep(6, 126, nil),
		[]any{126},
		xaR4wRep(8, 127, xaR4wRep(8, 123, nil)),
		body,
	}
}

// Emit the 7-stride 16B lane loader for `rt_r4_macc_u8_hw` (12=cur_p, 13=stk, 23=v, 27=t0, 28=t1).
// local
func xaR4wMaccLoad(acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(13),
		i32(1),
		op(70),
		if_(64),
		lget(12),
		xaR4wVld(0),
		lset(23),
		xaR4wAdd32(12, 16),
		else_(),
		lget(13),
		i32(-4),
		op(70),
		if_(64),
		lget(12),
		xaR4wVld(0),
		ltee(27),
		lget(27),
		xaR4wShuf([]any{0, 0, 2, 2, 4, 4, 6, 6, 8, 8, 10, 10, 12, 12, 14, 14}),
		lset(23),
		xaR4wAdd32(12, 16),
		else_(),
		lget(13),
		i32(-2),
		op(70),
		if_(64),
		lget(12),
		xaR4wVmem(93, 0, 0),
		ltee(27),
		lget(27),
		xaR4wShuf([]any{0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7}),
		lset(23),
		xaR4wAdd32(12, 8),
		else_(),
		lget(13),
		op(69),
		if_(64),
		lget(12),
		xaR4wVmem(7, 0, 0),
		lset(23),
		else_(),
		lget(13),
		i32(2),
		op(70),
		if_(64),
		lget(12),
		xaR4wVld(0),
		lget(12),
		xaR4wVld(16),
		xaR4wShuf([]any{0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30}),
		lset(23),
		xaR4wAdd32(12, 32),
		else_(),
		lget(13),
		i32(3),
		op(70),
		if_(64),
		lget(12),
		xaR4wVld(0),
		lget(12),
		xaR4wVld(16),
		xaR4wShuf([]any{0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 0, 0, 0, 0, 0}),
		lget(12),
		xaR4wVld(32),
		xaR4wShuf([]any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 17, 20, 23, 26, 29}),
		lset(23),
		xaR4wAdd32(12, 48),
		else_(),
		lget(12),
		xaR4wVld(0),
		lget(12),
		xaR4wVld(16),
		xaR4wShuf([]any{0, 4, 8, 12, 16, 20, 24, 28, 0, 0, 0, 0, 0, 0, 0, 0}),
		lset(27),
		lget(12),
		xaR4wVld(32),
		lget(12),
		xaR4wVld(48),
		xaR4wShuf([]any{0, 4, 8, 12, 16, 20, 24, 28, 0, 0, 0, 0, 0, 0, 0, 0}),
		lset(28),
		lget(27),
		lget(28),
		xaR4wShuf([]any{0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23}),
		lset(23),
		xaR4wAdd32(12, 64),
		end(),
		end(),
		end(),
		end(),
		end(),
		end(),
	)
}

// Emit `acc_loc = i32x4.add(acc_loc, i32x4.mul(extend(src_loc), vc))` for one quarter of 16 bytes.
// local
func xaR4wMaccQ(accLoc any, srcLoc any, extOp any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(accLoc),
		lget(srcLoc),
		xaObjWasmSimd(extOp),
		lget(24),
		xaObjWasmSimd(181),
		xaObjWasmSimd(174),
		lset(accLoc),
	)
}

// Emit `rt_r4_macc_u8_hw(dst, ptrs, spec, cnt16, mode) -> 0` with exact 32-bit SIMD128 accumulation at 16 B/iter.
// local
func xaR4wMaccU8Rec() any {
	body := xaBeWasmAsm(
		nil,
		xaR4wWrap(0, 5),
		xaR4wWrap(1, 6),
		xaR4wWrap(2, 7),
		xaR4wWrap(3, 8),
		lget(6),
		mem(40, 2, 0),
		lset(14),
		lget(6),
		mem(40, 2, 8),
		lset(15),
		lget(6),
		mem(40, 2, 16),
		lset(16),
		lget(6),
		mem(40, 2, 24),
		lset(17),
		lget(7),
		mem(40, 2, 0),
		lset(9),
		lget(7),
		mem(40, 2, 80),
		xaObjWasmSimd(17),
		lset(18),
		lget(7),
		mem(40, 2, 88),
		lset(10),
		xaObjWasmLoop(64),
		lget(18),
		lset(19),
		lget(18),
		lset(20),
		lget(18),
		lset(21),
		lget(18),
		lset(22),
		i32(0),
		lset(11),
		xaObjWasmLoop(64),
		lget(11),
		op(69),
		if_(127),
		lget(14),
		else_(),
		lget(11),
		i32(1),
		op(70),
		if_(127),
		lget(15),
		else_(),
		lget(11),
		i32(2),
		op(70),
		if_(127),
		lget(16),
		else_(),
		lget(17),
		end(),
		end(),
		end(),
		lset(12),
		lget(7),
		lget(11),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 48),
		lset(13),
		xaR4wMaccLoad(),
		lget(11),
		op(69),
		if_(64),
		lget(12),
		lset(14),
		else_(),
		lget(11),
		i32(1),
		op(70),
		if_(64),
		lget(12),
		lset(15),
		else_(),
		lget(11),
		i32(2),
		op(70),
		if_(64),
		lget(12),
		lset(16),
		else_(),
		lget(12),
		lset(17),
		end(),
		end(),
		end(),
		lget(7),
		lget(11),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 16),
		xaObjWasmSimd(17),
		lset(24),
		lget(23),
		xaObjWasmSimd(137),
		lset(25),
		lget(23),
		xaObjWasmSimd(138),
		lset(26),
		xaR4wMaccQ(19, 25, 169),
		xaR4wMaccQ(20, 25, 170),
		xaR4wMaccQ(21, 26, 169),
		xaR4wMaccQ(22, 26, 170),
		lget(11),
		i32(1),
		op(106),
		ltee(11),
		lget(9),
		op(72),
		xaObjWasmBrIf(0),
		end(),
		lget(5),
		lget(19),
		lget(10),
		xaObjWasmSimd(172),
		lget(20),
		lget(10),
		xaObjWasmSimd(172),
		xaObjWasmSimd(133),
		lget(21),
		lget(10),
		xaObjWasmSimd(172),
		lget(22),
		lget(10),
		xaObjWasmSimd(172),
		xaObjWasmSimd(133),
		xaObjWasmSimd(102),
		xaR4wVst(0),
		xaR4wAdd32(5, 16),
		xaR4wLoopDec(8, 16),
		end(),
		i64(0),
	)
	return []any{
		"rt_r4_macc_u8_hw",
		xaR4wRep(5, 126, nil),
		[]any{126},
		xaR4wRep(13, 127, xaR4wRep(11, 123, nil)),
		body,
	}
}

// Finalize one 64-bit accumulator lane of `rt_r4_resample_h_hw` and store clamped i32 at `[dp + off]`.
// local
func xaR4wRhStoreLane(vloc any, lane any, off any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(6),
		lget(vloc),
		xaObjWasmSimdLane(29, lane),
		lset(19),
		lget(13),
		if_(126),
		lget(19),
		i64(8),
		op(134),
		lget(17),
		op(124),
		lget(18),
		op(128),
		else_(),
		lget(19),
		lget(17),
		op(124),
		lget(18),
		op(135),
		end(),
		ltee(19),
		i64(-2147483648),
		op(83),
		if_(126),
		i64(-2147483648),
		else_(),
		lget(19),
		i64(2147483647),
		op(85),
		if_(126),
		i64(2147483647),
		else_(),
		lget(19),
		end(),
		end(),
		op(167),
		mem(54, 2, off),
	)
}

// Emit `rt_r4_resample_h_hw(dst16, src, tidx, tw, toff, params) -> 0` using exact 64-bit `i64x2.extmul` (ch == 4).
// local
func xaR4wResampleHRec() any {
	body := xaBeWasmAsm(
		nil,
		xaR4wWrap(0, 6),
		xaR4wWrap(1, 7),
		xaR4wWrap(2, 8),
		xaR4wWrap(3, 9),
		xaR4wWrap(4, 10),
		xaR4wWrap(5, 11),
		lget(11),
		mem(40, 2, 0),
		lset(12),
		lget(11),
		mem(40, 2, 16),
		lset(13),
		lget(11),
		mem(41, 3, 24),
		lset(17),
		lget(11),
		mem(41, 3, 32),
		lset(18),
		i32(0),
		lset(14),
		xaObjWasmBlock(64),
		xaObjWasmLoop(64),
		lget(14),
		lget(12),
		op(78),
		xaObjWasmBrIf(1),
		lget(10),
		lget(14),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 0),
		lset(15),
		lget(10),
		lget(14),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 8),
		lset(16),
		xaR4wVzero(),
		lset(20),
		xaR4wVzero(),
		lset(21),
		xaObjWasmBlock(64),
		xaObjWasmLoop(64),
		lget(15),
		lget(16),
		op(78),
		xaObjWasmBrIf(1),
		lget(7),
		lget(8),
		lget(15),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 0),
		i32(2),
		op(116),
		op(106),
		xaR4wVmem(92, 0, 0),
		xaObjWasmSimd(137),
		xaObjWasmSimd(169),
		lset(22),
		lget(9),
		lget(15),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 0),
		xaObjWasmSimd(17),
		lset(23),
		lget(20),
		lget(22),
		lget(23),
		xaObjWasmSimd(220),
		xaObjWasmSimd(206),
		lset(20),
		lget(21),
		lget(22),
		lget(23),
		xaObjWasmSimd(221),
		xaObjWasmSimd(206),
		lset(21),
		xaR4wAdd32(15, 1),
		br(0),
		end(),
		end(),
		xaR4wRhStoreLane(20, 0, 0),
		xaR4wRhStoreLane(20, 1, 4),
		xaR4wRhStoreLane(21, 0, 8),
		xaR4wRhStoreLane(21, 1, 12),
		xaR4wAdd32(6, 16),
		xaR4wAdd32(14, 1),
		br(0),
		end(),
		end(),
		i64(0),
	)
	return []any{
		"rt_r4_resample_h_hw",
		xaR4wRep(6, 126, nil),
		[]any{126},
		xaR4wRep(11, 127, xaR4wRep(3, 126, xaR4wRep(4, 123, nil))),
		body,
	}
}

// Finalize one 64-bit accumulator lane of `rt_r4_resample_v16_hw` and store clamped u8 at `[dp + off]`.
// local
func xaR4wRvStoreLane(vloc any, lane any, off any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(6),
		lget(vloc),
		xaObjWasmSimdLane(29, lane),
		lget(19),
		op(124),
		lset(21),
		lget(14),
		if_(126),
		lget(21),
		i64(0),
		op(87),
		if_(126),
		i64(0),
		else_(),
		lget(21),
		lget(20),
		op(128),
		end(),
		else_(),
		lget(21),
		lget(20),
		op(135),
		end(),
		ltee(21),
		i64(0),
		op(83),
		if_(126),
		i64(0),
		else_(),
		lget(21),
		i64(255),
		op(85),
		if_(126),
		i64(255),
		else_(),
		lget(21),
		end(),
		end(),
		op(167),
		mem(58, 0, off),
	)
}

// Emit `rt_r4_resample_v16_hw(dst, hbuf, hstr, tidx, tw, desc) -> 0` using exact 64-bit `i64x2.extmul` at 4 B/iter.
// local
func xaR4wResampleV16Rec() any {
	body := xaBeWasmAsm(
		nil,
		xaR4wWrap(0, 6),
		xaR4wWrap(1, 7),
		xaR4wWrap(2, 8),
		xaR4wWrap(3, 9),
		xaR4wWrap(4, 10),
		xaR4wWrap(5, 11),
		lget(11),
		mem(40, 2, 8),
		lset(12),
		lget(11),
		mem(40, 2, 16),
		lset(18),
		lget(11),
		mem(40, 2, 24),
		lset(17),
		lget(11),
		mem(40, 2, 32),
		lset(13),
		lget(11),
		mem(40, 2, 40),
		lset(14),
		lget(11),
		mem(41, 3, 48),
		lset(19),
		lget(11),
		mem(41, 3, 56),
		lset(20),
		i32(0),
		lset(15),
		xaObjWasmBlock(64),
		xaObjWasmLoop(64),
		lget(15),
		lget(12),
		op(78),
		xaObjWasmBrIf(1),
		lget(18),
		lset(16),
		xaR4wVzero(),
		lset(22),
		xaR4wVzero(),
		lset(23),
		xaObjWasmBlock(64),
		xaObjWasmLoop(64),
		lget(16),
		lget(17),
		op(78),
		xaObjWasmBrIf(1),
		lget(7),
		lget(9),
		lget(16),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 0),
		lget(13),
		op(107),
		lget(8),
		op(108),
		lget(15),
		op(106),
		i32(2),
		op(116),
		op(106),
		xaR4wVld(0),
		lset(24),
		lget(10),
		lget(16),
		i32(3),
		op(116),
		op(106),
		mem(40, 2, 0),
		xaObjWasmSimd(17),
		lset(25),
		lget(22),
		lget(24),
		lget(25),
		xaObjWasmSimd(220),
		xaObjWasmSimd(206),
		lset(22),
		lget(23),
		lget(24),
		lget(25),
		xaObjWasmSimd(221),
		xaObjWasmSimd(206),
		lset(23),
		xaR4wAdd32(16, 1),
		br(0),
		end(),
		end(),
		xaR4wRvStoreLane(22, 0, 0),
		xaR4wRvStoreLane(22, 1, 1),
		xaR4wRvStoreLane(23, 0, 2),
		xaR4wRvStoreLane(23, 1, 3),
		xaR4wAdd32(6, 4),
		xaR4wAdd32(15, 4),
		br(0),
		end(),
		end(),
		i64(0),
	)
	return []any{
		"rt_r4_resample_v16_hw",
		xaR4wRep(6, 126, nil),
		[]any{126},
		xaR4wRep(13, 127, xaR4wRep(3, 126, xaR4wRep(4, 123, nil))),
		body,
	}
}

// Returns true when nm is a registered Wasm32 R4 or R5 media leaf routine name.
// local
func xaBeWasmMediaLeafKnownP(nm any) any {
	return (alEqual(nm, "rt_r4_byte_op_hw") ||
		alEqual(nm, "rt_r4_swizzle4_hw") ||
		alEqual(nm, "rt_r4_deinterleave_hw") ||
		alEqual(nm, "rt_r4_interleave_hw") ||
		alEqual(nm, "rt_r4_macc_u8_hw") ||
		alEqual(nm, "rt_r4_resample_h_hw") ||
		alEqual(nm, "rt_r4_resample_v16_hw") ||
		alEqual(nm, "rt_r5_png_unfilter_hw") ||
		alEqual(nm, "rt_r5_vp8l_xform_hw") ||
		alEqual(nm, "rt_r5_idct8x8_hw") ||
		alEqual(nm, "rt_r5_fdct8x8_hw") ||
		alEqual(nm, "rt_r5_vp8_lpf_hw"))
}

// Dispatch Wasm32 SIMD128 R4/R5 media leaf routines and `rt_media_hw_probe`; fails closed on any unregistered
// rt_r4_* / rt_r5_* leaf name even under --wasm-no-simd, and returns nil for known leaves when --wasm-no-simd is set.
func xaBeWasmMediaLeafRec(nm any, ns any) any {
	if alEqual(nm, "rt_media_hw_probe") {
		return []any{
			nm,
			[]any{126},
			[]any{126},
			nil,
			xaObjWasmI64Const(func() any { if alTruthy(ns) { return 0 }; return 1 }(), nil),
		}
	} else if alEqual(nm, "rt_w1x_fill64") {
		return xaBeWasmFill64Rec(ns)
	} else if (stringp(nm) &&
		(alLen(nm) >= 6) &&
		(alTruthy(stringEqAt(nm, 0, "rt_r4_")) || alTruthy(stringEqAt(nm, 0, "rt_r5_"))) &&
		(!alTruthy(xaBeWasmMediaLeafKnownP(nm)))) {
		panic(alCat("xa-be-wasm-media-leaf-rec: unknown wasm media leaf ", nm))
	} else if alTruthy(ns) {
		return nil
	} else if alEqual(nm, "rt_r4_byte_op_hw") {
		return xaR4wByteOpRec()
	} else if alEqual(nm, "rt_r4_swizzle4_hw") {
		return xaR4wSwizzle4Rec()
	} else if alEqual(nm, "rt_r4_deinterleave_hw") {
		return xaR4wDeinterleaveRec()
	} else if alEqual(nm, "rt_r4_interleave_hw") {
		return xaR4wInterleaveRec()
	} else if alEqual(nm, "rt_r4_macc_u8_hw") {
		return xaR4wMaccU8Rec()
	} else if alEqual(nm, "rt_r4_resample_h_hw") {
		return xaR4wResampleHRec()
	} else if alEqual(nm, "rt_r4_resample_v16_hw") {
		return xaR4wResampleV16Rec()
	} else {
		return xaBeWasmR5MediaLeafRec(nm)
	}
}

// AIR fixture (part A) with negative diamond/bounds/strbuf/veclen counterexamples that MUST NOT outline.
// local
func xaBeWasmDietNegFixtureA() any {
	return []any{
		alSym("air-module"),
		alSym("wasmdietnega"),
		[]any{
			alSym("func"),
			alSym("neg_stricter_bounds"),
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("v"), alSym("val")}},
				[]any{
					alSym("="),
					[]any{alSym("c1"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("i"), 1}},
				},
				[]any{alSym("="), []any{alSym("w"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("v")}},
				[]any{
					alSym("="),
					[]any{alSym("tg"), alSym("i64")},
					[]any{alSym("l.and"), alSym("w"), []any{alSym("i"), 7}},
				},
				[]any{
					alSym("="),
					[]any{alSym("is5"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("tg"), []any{alSym("i"), 5}},
				},
				[]any{alSym("br"), alSym("is5"), alSym("bsub"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bsub"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("h"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("v"), []any{alSym("i"), -5}},
				},
				[]any{
					alSym("="),
					[]any{alSym("s"), alSym("i64")},
					[]any{alSym("l.and"), alSym("h"), []any{alSym("i"), 248}},
				},
				[]any{
					alSym("="),
					[]any{alSym("i104"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("s"), []any{alSym("i"), 104}},
				},
				[]any{alSym("br"), alSym("i104"), alSym("bt"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bt"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ln"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("v"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("="),
					[]any{alSym("ok"), alSym("b1")},
					[]any{alSym("l.ult"), []any{alSym("i"), 2}, alSym("ln")},
				},
				[]any{alSym("br"), alSym("ok"), alSym("bld"), alSym("btr")},
			},
			[]any{
				alSym("block"),
				alSym("bld"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("val")}, alSym("v"), []any{alSym("i"), 19}},
				},
				[]any{alSym("jump"), alSym("bj"), alSym("r")},
			},
			[]any{
				alSym("block"),
				alSym("btr"),
				nil,
				[]any{alSym("trap"), []any{alSym("sym"), alSym("bounds")}},
			},
			[]any{
				alSym("block"),
				alSym("bc"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r2"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_vec_ref")}, alSym("v"), alSym("c1")},
				},
				[]any{alSym("jump"), alSym("bj"), alSym("r2")},
			},
			[]any{
				alSym("block"),
				alSym("bj"),
				[]any{[]any{alSym("res"), alSym("val")}},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_k1_unrel"),
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("p"), alSym("b1")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("p"), alSym("b1")}},
				[]any{
					alSym("="),
					[]any{alSym("c1"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("i"), 1}},
				},
				[]any{alSym("br"), alSym("p"), alSym("bld"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bld"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("val")}, alSym("v"), []any{alSym("i"), 19}},
				},
				[]any{alSym("jump"), alSym("bj"), alSym("r")},
			},
			[]any{
				alSym("block"),
				alSym("bc"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r2"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_vec_ref")}, alSym("v"), alSym("c1")},
				},
				[]any{alSym("jump"), alSym("bj"), alSym("r2")},
			},
			[]any{
				alSym("block"),
				alSym("bj"),
				[]any{[]any{alSym("res"), alSym("val")}},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_veclen_2arg"),
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("ex"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), []any{alSym("effects"), alSym("read")}, []any{alSym("caps")}},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("ex"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("h"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("v"), []any{alSym("i"), -5}},
				},
				[]any{
					alSym("="),
					[]any{alSym("s"), alSym("i64")},
					[]any{alSym("l.and"), alSym("h"), []any{alSym("i"), 248}},
				},
				[]any{
					alSym("="),
					[]any{alSym("i104"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("s"), []any{alSym("i"), 104}},
				},
				[]any{alSym("br"), alSym("i104"), alSym("b104"), alSym("braw")},
			},
			[]any{
				alSym("block"),
				alSym("b104"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("d0"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("v"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("="),
					[]any{alSym("d1"), alSym("i64")},
					[]any{alSym("l.shl"), alSym("d0"), []any{alSym("i"), 3}},
				},
				[]any{alSym("="), []any{alSym("d2"), alSym("val")}, []any{alSym("l.fix.word"), alSym("d1")}},
				[]any{alSym("jump"), alSym("bj"), alSym("d2"), alSym("ex")},
			},
			[]any{
				alSym("block"),
				alSym("braw"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("e0"), alSym("i64")},
					[]any{alSym("l.shr"), alSym("h"), []any{alSym("i"), 8}},
				},
				[]any{
					alSym("="),
					[]any{alSym("e1"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("e0"), []any{alSym("i"), 8}},
				},
				[]any{alSym("="), []any{alSym("e2"), alSym("val")}, []any{alSym("l.fix.word"), alSym("e1")}},
				[]any{alSym("jump"), alSym("bj"), alSym("e2"), alSym("ex")},
			},
			[]any{
				alSym("block"),
				alSym("bj"),
				[]any{[]any{alSym("res"), alSym("val")}, []any{alSym("y"), alSym("i64")}},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_sb_extra"),
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
				[]any{
					alSym("="),
					[]any{alSym("s0"), alSym("i64")},
					[]any{
						alSym("l.tc.load"),
						[]any{alSym("type"), alSym("i64")},
						[]any{alSym("sym"), alSym("sandbox")},
					},
				},
				[]any{
					alSym("="),
					[]any{alSym("c0"), alSym("b1")},
					[]any{alSym("l.ne"), alSym("s0"), []any{alSym("i"), 2}},
				},
				[]any{alSym("br"), alSym("c0"), alSym("bw"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bw"),
				nil,
				[]any{alSym("="), []any{alSym("vw"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("sb")}},
				[]any{
					alSym("="),
					[]any{alSym("ob"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("vw"), []any{alSym("i"), 5}},
				},
				[]any{
					alSym("="),
					[]any{alSym("ow"), alSym("i64")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_w1d_vec_writable")}, alSym("ob")},
				},
				[]any{
					alSym("="),
					[]any{alSym("cw"), alSym("b1")},
					[]any{alSym("l.ne"), alSym("ow"), []any{alSym("i"), 0}},
				},
				[]any{alSym("br"), alSym("cw"), alSym("bcap"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bcap"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("nr"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("sb"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("="),
					[]any{alSym("cp"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("sb"), []any{alSym("i"), 11}},
				},
				[]any{
					alSym("="),
					[]any{alSym("cc"), alSym("b1")},
					[]any{alSym("l.ult"), alSym("nr"), alSym("cp")},
				},
				[]any{alSym("br"), alSym("cc"), alSym("bst"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bst"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("b8"), alSym("i8")},
					[]any{alSym("l.trunc"), []any{alSym("type"), alSym("i8")}, []any{alSym("i"), 99}},
				},
				[]any{
					alSym("l.storex"),
					[]any{alSym("type"), alSym("i8")},
					alSym("sb"),
					alSym("nr"),
					[]any{alSym("i"), 1},
					[]any{alSym("i"), 19},
					alSym("b8"),
				},
				[]any{
					alSym("="),
					[]any{alSym("n1"), alSym("i64")},
					[]any{alSym("l.add"), alSym("nr"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("l.store"),
					[]any{alSym("type"), alSym("i64")},
					alSym("sb"),
					[]any{alSym("i"), 3},
					alSym("n1"),
				},
				[]any{alSym("jump"), alSym("bj"), alSym("sb")},
			},
			[]any{
				alSym("block"),
				alSym("bc"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{
						alSym("call.rt"),
						[]any{alSym("sym"), alSym("rt_fbip_strbuf_push_byte")},
						alSym("sb"),
						alSym("x"),
					},
				},
				[]any{alSym("jump"), alSym("bj"), alSym("r")},
			},
			[]any{
				alSym("block"),
				alSym("bj"),
				[]any{[]any{alSym("res"), alSym("val")}},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_sb_nonpwf"),
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
				[]any{
					alSym("="),
					[]any{alSym("s0"), alSym("i64")},
					[]any{
						alSym("l.tc.load"),
						[]any{alSym("type"), alSym("i64")},
						[]any{alSym("sym"), alSym("sandbox")},
					},
				},
				[]any{
					alSym("="),
					[]any{alSym("c0"), alSym("b1")},
					[]any{alSym("l.ne"), alSym("s0"), []any{alSym("i"), 2}},
				},
				[]any{alSym("br"), alSym("c0"), alSym("bw"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bw"),
				nil,
				[]any{alSym("="), []any{alSym("vw"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("sb")}},
				[]any{
					alSym("="),
					[]any{alSym("ob"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("vw"), []any{alSym("i"), 5}},
				},
				[]any{
					alSym("="),
					[]any{alSym("ow"), alSym("i64")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_w1d_vec_writable")}, alSym("ob")},
				},
				[]any{
					alSym("="),
					[]any{alSym("cw"), alSym("b1")},
					[]any{alSym("l.ne"), alSym("ow"), []any{alSym("i"), 0}},
				},
				[]any{alSym("br"), alSym("cw"), alSym("bcap"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bcap"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("nr"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("sb"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("="),
					[]any{alSym("cp"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("sb"), []any{alSym("i"), 11}},
				},
				[]any{
					alSym("="),
					[]any{alSym("cc"), alSym("b1")},
					[]any{alSym("l.ult"), alSym("nr"), alSym("cp")},
				},
				[]any{alSym("br"), alSym("cc"), alSym("bst"), alSym("bc")},
			},
			[]any{
				alSym("block"),
				alSym("bst"),
				nil,
				[]any{alSym("="), []any{alSym("xw"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("x")}},
				[]any{
					alSym("="),
					[]any{alSym("rv"), alSym("i64")},
					[]any{alSym("l.sar"), alSym("xw"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("="),
					[]any{alSym("b8"), alSym("i8")},
					[]any{alSym("l.trunc"), []any{alSym("type"), alSym("i8")}, alSym("rv")},
				},
				[]any{
					alSym("l.storex"),
					[]any{alSym("type"), alSym("i8")},
					alSym("sb"),
					alSym("nr"),
					[]any{alSym("i"), 1},
					[]any{alSym("i"), 19},
					alSym("b8"),
				},
				[]any{
					alSym("="),
					[]any{alSym("n1"), alSym("i64")},
					[]any{alSym("l.add"), alSym("nr"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("l.store"),
					[]any{alSym("type"), alSym("i64")},
					alSym("sb"),
					[]any{alSym("i"), 3},
					alSym("n1"),
				},
				[]any{alSym("jump"), alSym("bj"), alSym("sb"), []any{alSym("i"), 42}},
			},
			[]any{
				alSym("block"),
				alSym("bc"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{
						alSym("call.rt"),
						[]any{alSym("sym"), alSym("rt_fbip_strbuf_push_byte")},
						alSym("sb"),
						alSym("x"),
					},
				},
				[]any{alSym("jump"), alSym("bj"), alSym("r"), []any{alSym("i"), 0}},
			},
			[]any{
				alSym("block"),
				alSym("bj"),
				[]any{[]any{alSym("res"), alSym("val")}, []any{alSym("liveflag"), alSym("i64")}},
				[]any{alSym("ret"), alSym("res")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_veclen_shared_braw"),
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("p"), alSym("b1")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{alSym("effects"), alSym("read"), alSym("div")},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("p"), alSym("b1")}},
				[]any{
					alSym("="),
					[]any{alSym("h"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("v"), []any{alSym("i"), -5}},
				},
				[]any{
					alSym("="),
					[]any{alSym("s"), alSym("i64")},
					[]any{alSym("l.and"), alSym("h"), []any{alSym("i"), 248}},
				},
				[]any{
					alSym("="),
					[]any{alSym("i104"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("s"), []any{alSym("i"), 104}},
				},
				[]any{alSym("br"), alSym("i104"), alSym("b104"), alSym("braw")},
			},
			[]any{
				alSym("block"),
				alSym("b104"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("d0"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("v"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("="),
					[]any{alSym("d1"), alSym("i64")},
					[]any{alSym("l.shl"), alSym("d0"), []any{alSym("i"), 3}},
				},
				[]any{alSym("="), []any{alSym("d2"), alSym("val")}, []any{alSym("l.fix.word"), alSym("d1")}},
				[]any{alSym("jump"), alSym("bj"), alSym("d2")},
			},
			[]any{
				alSym("block"),
				alSym("braw"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("e0"), alSym("i64")},
					[]any{alSym("l.shr"), alSym("h"), []any{alSym("i"), 8}},
				},
				[]any{
					alSym("="),
					[]any{alSym("e1"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("e0"), []any{alSym("i"), 8}},
				},
				[]any{alSym("="), []any{alSym("e2"), alSym("val")}, []any{alSym("l.fix.word"), alSym("e1")}},
				[]any{alSym("jump"), alSym("bj"), alSym("e2")},
			},
			[]any{
				alSym("block"),
				alSym("bj"),
				[]any{[]any{alSym("res"), alSym("val")}},
				[]any{alSym("br"), alSym("p"), alSym("bret"), alSym("braw")},
			},
			[]any{alSym("block"), alSym("bret"), nil, []any{alSym("ret"), alSym("res")}},
		},
	}
}

// AIR fixture (part B) with negative match2/ADT/const-ret counterexamples and valid positive patterns.
// local
func xaBeWasmDietNegFixtureB() any {
	return []any{
		alSym("air-module"),
		alSym("wasmdietnegb"),
		[]any{alSym("data"), alSym("str_rt"), alSym("string"), "Runtime type error"},
		[]any{alSym("data"), alSym("str_ma"), alSym("string"), "corrupted ADT arity"},
		[]any{alSym("data"), alSym("str_mf"), alSym("string"), "Match failure"},
		[]any{
			alSym("func"),
			alSym("neg_match2_esc"),
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("vl"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("vl"), alSym("val")}},
				[]any{alSym("="), []any{alSym("lb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("vl")}},
				[]any{
					alSym("="),
					[]any{alSym("c0"), alSym("b1")},
					[]any{alSym("l.ge"), alSym("lb"), []any{alSym("i"), 8}},
				},
				[]any{alSym("br"), alSym("c0"), alSym("brt"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("brt"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_wasm_vref0")}, alSym("v")},
				},
				[]any{alSym("jump"), alSym("bt"), alSym("r")},
			},
			[]any{
				alSym("block"),
				alSym("bt"),
				[]any{[]any{alSym("tp"), alSym("val")}},
				[]any{alSym("="), []any{alSym("eb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("tp")}},
				[]any{
					alSym("="),
					[]any{alSym("ce0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 80}},
				},
				[]any{alSym("br"), alSym("ce0"), alSym("ch0"), alSym("cx1")},
			},
			[]any{
				alSym("block"),
				alSym("ch0"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci0"), alSym("a0"), alSym("bma")},
			},
			[]any{
				alSym("block"),
				alSym("cx1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("xi1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 88}},
				},
				[]any{alSym("br"), alSym("xi1"), alSym("ch1"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("ch1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci1"), alSym("a1"), alSym("bma")},
			},
			[]any{alSym("block"), alSym("a0"), nil, []any{alSym("ret"), alSym("tp")}},
			[]any{alSym("block"), alSym("a1"), nil, []any{alSym("ret"), alSym("v")}},
			[]any{
				alSym("block"),
				alSym("bma"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("em"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_ma")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("em")},
			},
			[]any{
				alSym("block"),
				alSym("bmf"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ef"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_mf")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("ef")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_adt_inv"),
			[]any{[]any{alSym("a"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("a"), alSym("val")}},
				[]any{alSym("="), []any{alSym("l0"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("a")}},
				[]any{
					alSym("="),
					[]any{alSym("l1"), alSym("i64")},
					[]any{alSym("l.and"), alSym("l0"), []any{alSym("i"), 7}},
				},
				[]any{
					alSym("="),
					[]any{alSym("l2"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("l1"), []any{alSym("i"), 5}},
				},
				[]any{alSym("br"), alSym("l2"), alSym("lb0"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("lb0"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("l3"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("a"), []any{alSym("i"), -5}},
				},
				[]any{
					alSym("="),
					[]any{alSym("l4"), alSym("i64")},
					[]any{alSym("l.and"), alSym("l3"), []any{alSym("i"), 248}},
				},
				[]any{
					alSym("="),
					[]any{alSym("l5"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("l4"), []any{alSym("i"), 104}},
				},
				[]any{alSym("br"), alSym("l5"), alSym("and2"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("and2"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("l8"), alSym("i64")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i64")}, alSym("a"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("="),
					[]any{alSym("c8"), alSym("b1")},
					[]any{alSym("l.ge"), alSym("l8"), []any{alSym("i"), 1}},
				},
				[]any{alSym("br"), alSym("c8"), alSym("and4"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("and4"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("v10"), alSym("val")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("val")}, alSym("a"), []any{alSym("i"), 11}},
				},
				[]any{alSym("="), []any{alSym("l11"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("v10")}},
				[]any{
					alSym("="),
					[]any{alSym("l12"), alSym("i64")},
					[]any{alSym("l.and"), alSym("l11"), []any{alSym("i"), 7}},
				},
				[]any{
					alSym("="),
					[]any{alSym("c11"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("l12"), []any{alSym("i"), 0}},
				},
				[]any{alSym("br"), alSym("c11"), alSym("and6"), alSym("lb3")},
			},
			[]any{
				alSym("block"),
				alSym("and6"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("c14"), alSym("b1")},
					[]any{alSym("l.ge"), alSym("l11"), []any{alSym("i"), 80}},
				},
				[]any{alSym("br"), alSym("c14"), alSym("and7"), []any{alSym("lb4"), alSym("c11")}},
			},
			[]any{
				alSym("block"),
				alSym("and7"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("c16"), alSym("b1")},
					[]any{alSym("l.lt"), alSym("l11"), []any{alSym("i"), 96}},
				},
				[]any{alSym("br"), alSym("c16"), alSym("ok"), []any{alSym("lb4"), alSym("c11")}},
			},
			[]any{
				alSym("block"),
				alSym("lb3"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("l18"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("l12"), []any{alSym("i"), 6}},
				},
				[]any{alSym("br"), alSym("l18"), alSym("and8"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("lb4"),
				[]any{[]any{alSym("l19"), alSym("b1")}},
				[]any{alSym("br"), alSym("l19"), alSym("and8"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("and8"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("v19"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("i"), 10}},
				},
				[]any{alSym("br"), alSym("c11"), alSym("lb5"), alSym("lb6")},
			},
			[]any{
				alSym("block"),
				alSym("lb5"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("l26"), alSym("b1")},
					[]any{alSym("l.ge"), alSym("l11"), []any{alSym("i"), 80}},
				},
				[]any{alSym("br"), alSym("l26"), alSym("and9"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("lb6"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("l27"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_ge")}, alSym("v10"), alSym("v19")},
				},
				[]any{alSym("="), []any{alSym("l28"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("l27")}},
				[]any{
					alSym("="),
					[]any{alSym("l29"), alSym("b1")},
					[]any{alSym("l.ne"), alSym("l28"), []any{alSym("i"), 7}},
				},
				[]any{alSym("br"), alSym("l29"), alSym("and9"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("and9"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("v21"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("i"), 12}},
				},
				[]any{alSym("="), []any{alSym("l30"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("v10")}},
				[]any{
					alSym("="),
					[]any{alSym("l31"), alSym("i64")},
					[]any{alSym("l.and"), alSym("l30"), []any{alSym("i"), 7}},
				},
				[]any{
					alSym("="),
					[]any{alSym("l32"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("l31"), []any{alSym("i"), 0}},
				},
				[]any{alSym("br"), alSym("l32"), alSym("lb8"), alSym("lb9")},
			},
			[]any{
				alSym("block"),
				alSym("lb8"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("l33"), alSym("b1")},
					[]any{alSym("l.lt"), alSym("l30"), []any{alSym("i"), 96}},
				},
				[]any{alSym("br"), alSym("l33"), alSym("ok"), alSym("els1")},
			},
			[]any{
				alSym("block"),
				alSym("lb9"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("l34"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_lt")}, alSym("v10"), alSym("v21")},
				},
				[]any{alSym("="), []any{alSym("l35"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("l34")}},
				[]any{
					alSym("="),
					[]any{alSym("l36"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("l35"), []any{alSym("i"), 7}},
				},
				[]any{alSym("br"), alSym("l36"), alSym("ok"), alSym("els1")},
			},
			[]any{alSym("block"), alSym("ok"), nil, []any{alSym("ret"), alSym("a")}},
			[]any{
				alSym("block"),
				alSym("els1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("er"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_rt")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("er")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_constret_coll"),
			[]any{[]any{alSym("p"), alSym("b1")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("p"), alSym("b1")}},
				[]any{alSym("br"), alSym("p"), alSym("b0"), alSym("b1")},
			},
			[]any{
				alSym("block"),
				alSym("b0"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("x0"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("sym"), alSym("a,s:b")}},
				},
				[]any{
					alSym("="),
					[]any{alSym("x1"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("sym"), alSym("c")}},
				},
				[]any{
					alSym("="),
					[]any{alSym("r0"), alSym("val")},
					[]any{
						alSym("call.rt"),
						[]any{alSym("sym"), alSym("rt_alloc_vec2_wasm")},
						alSym("x0"),
						alSym("x1"),
					},
				},
				[]any{alSym("ret"), alSym("r0")},
			},
			[]any{
				alSym("block"),
				alSym("b1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("y0"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("sym"), alSym("a")}},
				},
				[]any{
					alSym("="),
					[]any{alSym("y1"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("sym"), alSym("b,s:c")}},
				},
				[]any{
					alSym("="),
					[]any{alSym("r1"), alSym("val")},
					[]any{
						alSym("call.rt"),
						[]any{alSym("sym"), alSym("rt_alloc_vec2_wasm")},
						alSym("y0"),
						alSym("y1"),
					},
				},
				[]any{alSym("ret"), alSym("r1")},
			},
		},
		[]any{
			alSym("func"),
			alSym("pos_constret_same"),
			[]any{[]any{alSym("p"), alSym("b1")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), []any{alSym("effects")}, []any{alSym("caps")}},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("p"), alSym("b1")}},
				[]any{alSym("br"), alSym("p"), alSym("b0"), alSym("b1")},
			},
			[]any{
				alSym("block"),
				alSym("b0"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("x0"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("i"), 7}},
				},
				[]any{alSym("ret"), alSym("x0")},
			},
			[]any{
				alSym("block"),
				alSym("b1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("x1"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("i"), 7}},
				},
				[]any{alSym("ret"), alSym("x1")},
			},
		},
		[]any{
			alSym("func"),
			alSym("pos_match2_ok"),
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("vl"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("vl"), alSym("val")}},
				[]any{alSym("="), []any{alSym("lb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("vl")}},
				[]any{
					alSym("="),
					[]any{alSym("c0"), alSym("b1")},
					[]any{alSym("l.ge"), alSym("lb"), []any{alSym("i"), 8}},
				},
				[]any{alSym("br"), alSym("c0"), alSym("brt"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("brt"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_wasm_vref0")}, alSym("v")},
				},
				[]any{alSym("jump"), alSym("bt"), alSym("r")},
			},
			[]any{
				alSym("block"),
				alSym("bt"),
				[]any{[]any{alSym("tp"), alSym("val")}},
				[]any{alSym("="), []any{alSym("eb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("tp")}},
				[]any{
					alSym("="),
					[]any{alSym("ce0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 80}},
				},
				[]any{alSym("br"), alSym("ce0"), alSym("ch0"), alSym("cx1")},
			},
			[]any{
				alSym("block"),
				alSym("ch0"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci0"), alSym("a0"), alSym("bma")},
			},
			[]any{
				alSym("block"),
				alSym("cx1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("xi1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 88}},
				},
				[]any{alSym("br"), alSym("xi1"), alSym("ch1"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("ch1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci1"), alSym("a1"), alSym("bma")},
			},
			[]any{alSym("block"), alSym("a0"), nil, []any{alSym("ret"), alSym("v")}},
			[]any{alSym("block"), alSym("a1"), nil, []any{alSym("ret"), alSym("vl")}},
			[]any{
				alSym("block"),
				alSym("bma"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("em"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_ma")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("em")},
			},
			[]any{
				alSym("block"),
				alSym("bmf"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ef"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_mf")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("ef")},
			},
		},
		[]any{
			alSym("func"),
			alSym("neg_match2_shared_ch0"),
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("vl"), alSym("val")},
				[]any{alSym("p"), alSym("b1")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{
					[]any{alSym("v"), alSym("val")},
					[]any{alSym("vl"), alSym("val")},
					[]any{alSym("p"), alSym("b1")},
				},
				[]any{alSym("="), []any{alSym("lb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("vl")}},
				[]any{
					alSym("="),
					[]any{alSym("c0"), alSym("b1")},
					[]any{alSym("l.ge"), alSym("lb"), []any{alSym("i"), 8}},
				},
				[]any{alSym("br"), alSym("c0"), alSym("brt"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("brt"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_wasm_vref0")}, alSym("v")},
				},
				[]any{alSym("jump"), alSym("bt"), alSym("r")},
			},
			[]any{
				alSym("block"),
				alSym("bt"),
				[]any{[]any{alSym("tp"), alSym("val")}},
				[]any{alSym("="), []any{alSym("eb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("tp")}},
				[]any{
					alSym("="),
					[]any{alSym("ce0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 80}},
				},
				[]any{alSym("br"), alSym("ce0"), alSym("ch0"), alSym("cx1")},
			},
			[]any{
				alSym("block"),
				alSym("ch0"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci0"), alSym("a0"), alSym("bma")},
			},
			[]any{
				alSym("block"),
				alSym("cx1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("xi1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 88}},
				},
				[]any{alSym("br"), alSym("xi1"), alSym("ch1"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("ch1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci1"), alSym("a1"), alSym("bma")},
			},
			[]any{
				alSym("block"),
				alSym("a0"),
				nil,
				[]any{alSym("br"), alSym("p"), alSym("a1"), alSym("ch0")},
			},
			[]any{alSym("block"), alSym("a1"), nil, []any{alSym("ret"), alSym("vl")}},
			[]any{
				alSym("block"),
				alSym("bma"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("em"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_ma")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("em")},
			},
			[]any{
				alSym("block"),
				alSym("bmf"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ef"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_mf")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("ef")},
			},
		},
		[]any{
			alSym("func"),
			alSym("pos_match2_coll"),
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("vl"), alSym("val")},
				[]any{alSym("__wm2a_0"), alSym("val")},
				[]any{alSym("__wm2f_0"), alSym("val")},
				[]any{alSym("__wm2r_0"), alSym("val")},
				[]any{alSym("__wm2c_0"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("attrs"),
				[]any{
					alSym("effects"),
					alSym("read"),
					alSym("write"),
					alSym("alloc"),
					alSym("move"),
					alSym("hp"),
					alSym("trap"),
					alSym("div"),
					alSym("noreturn"),
				},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{
					[]any{alSym("v"), alSym("val")},
					[]any{alSym("vl"), alSym("val")},
					[]any{alSym("__wm2a_0"), alSym("val")},
					[]any{alSym("__wm2f_0"), alSym("val")},
					[]any{alSym("__wm2r_0"), alSym("val")},
					[]any{alSym("__wm2c_0"), alSym("val")},
				},
				[]any{alSym("="), []any{alSym("lb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("vl")}},
				[]any{
					alSym("="),
					[]any{alSym("c0"), alSym("b1")},
					[]any{alSym("l.ge"), alSym("lb"), []any{alSym("i"), 8}},
				},
				[]any{alSym("br"), alSym("c0"), alSym("brt"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("brt"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("val")},
					[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_wasm_vref0")}, alSym("v")},
				},
				[]any{alSym("jump"), alSym("bt"), alSym("r")},
			},
			[]any{
				alSym("block"),
				alSym("bt"),
				[]any{[]any{alSym("tp"), alSym("val")}},
				[]any{alSym("="), []any{alSym("eb"), alSym("i64")}, []any{alSym("l.val.bits"), alSym("tp")}},
				[]any{
					alSym("="),
					[]any{alSym("ce0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 80}},
				},
				[]any{alSym("br"), alSym("ce0"), alSym("ch0"), alSym("cx1")},
			},
			[]any{
				alSym("block"),
				alSym("ch0"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci0"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci0"), alSym("a0"), alSym("bma")},
			},
			[]any{
				alSym("block"),
				alSym("cx1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("xi1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("eb"), []any{alSym("i"), 88}},
				},
				[]any{alSym("br"), alSym("xi1"), alSym("ch1"), alSym("bmf")},
			},
			[]any{
				alSym("block"),
				alSym("ch1"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ci1"), alSym("b1")},
					[]any{alSym("l.eq"), alSym("lb"), []any{alSym("i"), 16}},
				},
				[]any{alSym("br"), alSym("ci1"), alSym("a1"), alSym("bma")},
			},
			[]any{alSym("block"), alSym("a0"), nil, []any{alSym("ret"), alSym("__wm2a_0")}},
			[]any{alSym("block"), alSym("a1"), nil, []any{alSym("ret"), alSym("__wm2r_0")}},
			[]any{
				alSym("block"),
				alSym("bma"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("em"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_ma")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("em")},
			},
			[]any{
				alSym("block"),
				alSym("bmf"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("ef"), alSym("val")},
					[]any{alSym("h.const"), []any{alSym("data"), alSym("str_mf")}},
				},
				[]any{alSym("trap"), []any{alSym("sym"), alSym("user")}, alSym("ef")},
			},
		},
	}
}

// Return true iff AIR function `fn` contains a `call.rt` to `callee`.
// local
func xaBeWasmDietFnCallsP(fn any, callee any) any {
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	return xaBeWasmDietBlksCallP(blks, 0, nb, callee)
}

// Scan `blks[bi..nb-1]` for a `call.rt` to `callee`.
// local
func xaBeWasmDietBlksCallP(blks any, bi any, nb any, callee any) any {
	if (bi >= nb) {
		return nil
	} else {
		is := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		ni := xaAirVNinsts(is)
		if alTruthy(xaBeWasmDietInstsCallP(is, 0, ni, callee)) {
			return true
		} else {
			return xaBeWasmDietBlksCallP(blks, alWrap((bi + 1)), nb, callee)
		}
	}
}

// Scan `insts[i..ni-1]` for a `call.rt` to `callee`.
// local
func xaBeWasmDietInstsCallP(insts any, i any, ni any, callee any) any {
	if (i >= ni) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		a := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "call.rt") &&
			pairp(a) &&
			alEq(xaAirVOpTag(alHead(a)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(a))), callee)) {
			return true
		} else {
			return xaBeWasmDietInstsCallP(insts, alWrap((i + 1)), ni, callee)
		}
	}
}

// Normalize internal `"user_str"` traps back to `"user"` across `blks[bi..nb-1]` for post-diet AIR verification.
// local
func xaBeWasmDietNormUstrBlks(blks any, bi any, nb any, acc any) any {
	if (bi >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "trap")) { return xaAirTermArgs(tm) }; return nil }()
		ntm := func() any {
			if ((xaListLen(ta) == 2) && alEqual(alStr(xaAirVOpArg1(alHead(ta))), "user_str")) {
				return xaAirMkTerm(
					"trap",
					[]any{[]any{alSym("imm-sym"), "user"}, nth(1, ta)},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else {
				return tm
			}
		}()
		return xaBeWasmDietNormUstrBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			alCons(xaAirMkBlk(
				xaAirBlkId(b),
				xaAirBlkName(b),
				xaAirBlkParams(b),
				xaAirBlkInsts(b),
				ntm,
				xaAirBlkAttrs(b),
			), acc),
		)
	}
}

// Normalize `"user_str"` traps across all functions in `fns` for post-diet AIR verification.
// local
func xaBeWasmDietNormUstrFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		bs := xaAirFnBlocks(fn)
		return xaBeWasmDietNormUstrFns(
			alTail(fns),
			alCons(xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaBeWasmDietNormUstrBlks(bs, 0, xaAirVNblks(bs), nil),
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				xaAirFnAttrs(fn),
			), acc),
		)
	}
}

// Verify post-diet AIR module `m` with `xa-air-verify-mod-opts` after normalizing internal `user_str` traps.
// local
func xaBeWasmDietVerifyPost(m any) any {
	m1 := xaAirMkMod(
		xaAirModName(m),
		xaAirModData(m),
		xaBeWasmDietNormUstrFns(xaAirModFuncs(m), nil),
		xaAirModAttrs(m),
	)
	chk := xaAirVerifyModOpts(m1, true)
	if alTruthy(alHead(chk)) {
		return true
	} else {
		panic(alCat("post-diet AIR verify failed: ", xaAirDrvJoinErrs(nth(1, chk), "")))
	}
}

// CLI self-test (`alien-compiler --call xa-be-wasm-diet-neg-selftest-cli`) verifying all negative diamond/guard/dedup
// counterexamples stay un-rewritten and positive rewrites pass `xa-air-verify-mod-opts` post-diet.
// !caps: (!io !try)
func xaBeWasmDietNegSelftestCli() any {
	pa := xaAirParseMod(xaBeWasmDietNegFixtureA())
	ma := func() any { if alTruthy(xaAirErrP(pa)) { return func() any { panic(alTail(pa)) }() }; return alTail(pa) }()
	ca := xaAirVerifyModOpts(ma, true)
	_a0 := func() any { if alTruthy(alHead(ca)) { return true }; return func() any { panic(xaAirDrvJoinErrs(nth(1, ca), "")) }() }()
	pb := xaAirParseMod(xaBeWasmDietNegFixtureB())
	mb0 := func() any { if alTruthy(xaAirErrP(pb)) { return func() any { panic(alTail(pb)) }() }; return alTail(pb) }()
	cb := xaAirVerifyModOpts(mb0, true)
	_b0 := func() any { if alTruthy(alHead(cb)) { return true }; return func() any { panic(xaAirDrvJoinErrs(nth(1, cb), "")) }() }()
	dmb := xaAirBuildDataMapLoop(xaAirModData(mb0), map[any]any{})
	mb := xaBeWasmSpecPrintMod(mb0, dmb)
	tdCmp := []any{nil, nil, nil, nil, nil, nil, nil, nil, alPut(map[any]any{}, "compact", true)}
	tdDbg := []any{
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		alPut(alPut(map[any]any{}, "compact", true), "dbg", true),
	}
	oa := xaBeWasmSpecF64Mod(ma, nil, tdCmp)
	ob := xaBeWasmSpecF64Mod(mb, nil, tdCmp)
	obd := xaBeWasmSpecF64Mod(mb, nil, tdDbg)
	_v1 := xaBeWasmDietVerifyPost(oa)
	_v2 := xaBeWasmDietVerifyPost(ob)
	_v3 := xaBeWasmDietVerifyPost(obd)
	fa := xaAirModFuncs(oa)
	fb := xaAirModFuncs(ob)
	fbd := xaAirModFuncs(obd)
	ok := alAnd(
		(!(alTruthy(xaBeWasmDietFnCallsP(nth(0, fa), "rt_wasm_vref1")))),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeWasmDietFnCallsP(nth(1, fa), "rt_wasm_vref1")))),
				func() any {
					return alAnd(
						(!(alTruthy(xaBeWasmDietFnCallsP(nth(2, fa), "rt_b_vec_len")))),
						func() any {
							return alAnd(
								(xaAirVNblks(xaAirFnBlocks(nth(3, fa))) == 6),
								func() any {
									return alAnd(
										(xaAirVNblks(xaAirFnBlocks(nth(4, fa))) == 6),
										func() any {
											return alAnd(
												(!(alTruthy(xaBeWasmDietFnCallsP(nth(5, fa), "rt_b_vec_len")))),
												func() any {
													return alAnd(
														(!(alTruthy(xaBeWasmDietFnCallsP(nth(0, fb), "rt_wasm_match_adt2")))),
														func() any {
															return alAnd(
																(!(alTruthy(xaBeWasmDietFnCallsP(nth(1, fb), "rt_wasm_chk_adt")))),
																func() any {
																	return alAnd(
																		(xaAirVNblks(xaAirFnBlocks(nth(2, fb))) == 3),
																		func() any {
																			return alAnd(
																				(xaAirVNblks(xaAirFnBlocks(nth(3, fb))) == 2),
																				func() any {
																					return alAnd(
																						(xaAirVNblks(xaAirFnBlocks(nth(3, fbd))) == 3),
																						func() any {
																							return alAnd(
																								xaBeWasmDietFnCallsP(nth(4, fb), "rt_wasm_match_adt2"),
																								func() any {
																									return alAnd(
																										(!(alTruthy(xaBeWasmDietFnCallsP(nth(5, fb), "rt_wasm_match_adt2")))),
																										func() any {
																											return xaBeWasmDietFnCallsP(nth(6, fb), "rt_wasm_match_adt2")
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
	if alTruthy(ok) {
		print("[PASS] wasm compact diet negative/positive + post-diet AIR verify self-test")
		return 0
	} else {
		panic("wasm compact diet negative/positive assertion failed")
	}
}

// Verify a 0-param non-handler 1-inst compare-and-branch block `(= (c b1) (op (var lhs) (imm-i imm))) ; (br c ok err)`.
// local
func xaBeWasmGdAdtCmpBrP(blk any, op any, lhs any, imm any, ok any, err any, uc any) any {
	if ((blk == nil) ||
		pairp(xaAirBlkParams(blk)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(blk)) == 1))) {
		return nil
	} else {
		i0 := xaAirVInstAt(xaAirBlkInsts(blk), 0)
		c := xaBeWasmGdDst(i0)
		a0 := xaAirInstArgs(i0)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		return alAnd(
			c,
			func() any {
				return (alEqual(alGet(uc, c), 1) &&
					alEqual(alStr(xaAirInstOp(i0)), op) &&
					(xaListLen(a0) == 2) &&
					alEq(xaAirVOpTag(nth(0, a0)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a0)), lhs) &&
					alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, a0)), imm) &&
					(xaListLen(ta) == 3) &&
					alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, ta)), c) &&
					alEqual(nth(1, nth(1, ta)), ok) &&
					(nth(2, nth(1, ta)) == nil) &&
					alEqual(nth(1, nth(2, ta)), err) &&
					(nth(2, nth(2, ta)) == nil))
			},
		)
	}
}

// Return dst name when `ins` is a single-use `(= (d val) (h.const (i k)))`, else nil.
// local
func xaBeWasmGdHconstI(ins any, k any, uc any) any {
	hd := xaBeWasmGdDst(ins)
	ha := xaAirInstArgs(ins)
	if (alTruthy(hd) &&
		alEqual(alGet(uc, hd), 1) &&
		alEqual(alStr(xaAirInstOp(ins)), "h.const") &&
		(xaListLen(ha) == 1) &&
		alEq(xaAirVOpTag(alHead(ha)), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(alHead(ha)), k)) {
		return hd
	} else {
		return nil
	}
}

// Verify a 0-param non-handler BigInt compare block (`[h.const k-imm]; call.rt rnm a0 a1; l.val.bits; l.ne 7; br ok err`).
// local
func xaBeWasmGdAdtRtBrP(blk any, rnm any, a0 any, a1 any, kImm any, ok any, err any, uc any) any {
	is := func() any { if (blk == nil) { return nil }; return xaAirBlkInsts(blk) }()
	ni := func() any { if (is == nil) { return 0 }; return xaAirVNinsts(is) }()
	off := func() any { if (a1 == nil) { return 1 }; return 0 }()
	if ((blk == nil) ||
		pairp(xaAirBlkParams(blk)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
		(!(ni == alWrap((3 + off))))) {
		return nil
	} else {
		kv := func() any { if (off == 0) { return a1 }; return xaBeWasmGdHconstI(xaAirVInstAt(is, 0), kImm, uc) }()
		i0 := xaAirVInstAt(is, off)
		i1 := xaAirVInstAt(is, alWrap((off + 1)))
		i2 := xaAirVInstAt(is, alWrap((off + 2)))
		r := xaBeWasmGdDst(i0)
		w := xaBeWasmGdDst(i1)
		c := xaBeWasmGdDst(i2)
		g0 := xaAirInstArgs(i0)
		g1 := xaAirInstArgs(i1)
		g2 := xaAirInstArgs(i2)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		return alAnd(
			kv,
			func() any {
				return alAnd(
					r,
					func() any {
						return alAnd(
							w,
							func() any {
								return alAnd(
									c,
									func() any {
										return (alEqual(alGet(uc, r), 1) &&
											alEqual(alGet(uc, w), 1) &&
											alEqual(alGet(uc, c), 1) &&
											alEqual(alStr(xaAirInstOp(i0)), "call.rt") &&
											(xaListLen(g0) == 3) &&
											alEq(xaAirVOpTag(nth(0, g0)), alSym("imm-sym")) &&
											alEqual(alStr(xaAirVOpArg1(nth(0, g0))), rnm) &&
											alEq(xaAirVOpTag(nth(1, g0)), alSym("var")) &&
											alEqual(xaAirVOpArg1(nth(1, g0)), a0) &&
											alEq(xaAirVOpTag(nth(2, g0)), alSym("var")) &&
											alEqual(xaAirVOpArg1(nth(2, g0)), kv) &&
											alEqual(alStr(xaAirInstOp(i1)), "l.val.bits") &&
											(xaListLen(g1) == 1) &&
											alEq(xaAirVOpTag(alHead(g1)), alSym("var")) &&
											alEqual(xaAirVOpArg1(alHead(g1)), r) &&
											alEqual(alStr(xaAirInstOp(i2)), "l.ne") &&
											(xaListLen(g2) == 2) &&
											alEq(xaAirVOpTag(nth(0, g2)), alSym("var")) &&
											alEqual(xaAirVOpArg1(nth(0, g2)), w) &&
											alEq(xaAirVOpTag(nth(1, g2)), alSym("imm-i")) &&
											alEqual(xaAirVOpArg1(nth(1, g2)), 7) &&
											(xaListLen(ta) == 3) &&
											alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
											alEqual(xaAirVOpArg1(nth(0, ta)), c) &&
											alEqual(nth(1, nth(1, ta)), ok) &&
											(nth(2, nth(1, ta)) == nil) &&
											alEqual(nth(1, nth(2, ta)), err) &&
											(nth(2, nth(2, ta)) == nil))
									},
								)
							},
						)
					},
				)
			},
		)
	}
}

// Verify upper-bound tail `b14 -> {b15, blt} -> {ok, err}` of the ADT slow BigInt range check (sunk or unsunk `h.const`).
// local
func xaBeWasmGdAdtHiOkP(b14 any, tv any, hi_w any, ok any, err any, bmap any, uc any) any {
	ni := func() any { if (b14 == nil) { return -1 }; return xaAirVNinsts(xaAirBlkInsts(b14)) }()
	if ((b14 == nil) ||
		pairp(xaAirBlkParams(b14)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b14), "handler")) ||
		((!(ni == 4)) && (!(ni == 3)))) {
		return nil
	} else {
		is := xaAirBlkInsts(b14)
		off := func() any { if (ni == 4) { return 1 }; return 0 }()
		hiK := alShr(hi_w, 3)
		v21 := func() any { if (off == 0) { return nil }; return xaBeWasmGdHconstI(xaAirVInstAt(is, 0), hiK, uc) }()
		n1 := xaAirVInstAt(is, off)
		n2 := xaAirVInstAt(is, alWrap((off + 1)))
		n3 := xaAirVInstAt(is, alWrap((off + 2)))
		w14 := xaBeWasmGdDst(n1)
		t14 := xaBeWasmGdDst(n2)
		c14 := xaBeWasmGdDst(n3)
		a1 := xaAirInstArgs(n1)
		a2 := xaAirInstArgs(n2)
		a3 := xaAirInstArgs(n3)
		tm := xaAirBlkTerm(b14)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		return alAnd(
			alOr((off == 0), func() any { return v21 }),
			func() any {
				return alAnd(
					w14,
					func() any {
						return alAnd(
							t14,
							func() any {
								return alAnd(
									c14,
									func() any {
										return alAnd(
											alEqual(alGet(uc, w14), 2),
											func() any {
												return alAnd(
													alEqual(alGet(uc, t14), 1),
													func() any {
														return alAnd(
															alEqual(alGet(uc, c14), 1),
															func() any {
																return alAnd(
																	alEqual(alStr(xaAirInstOp(n1)), "l.val.bits"),
																	func() any {
																		return alAnd(
																			(xaListLen(a1) == 1),
																			func() any {
																				return alAnd(
																					alEq(xaAirVOpTag(alHead(a1)), alSym("var")),
																					func() any {
																						return alAnd(
																							alEqual(xaAirVOpArg1(alHead(a1)), tv),
																							func() any {
																								return alAnd(
																									alEqual(alStr(xaAirInstOp(n2)), "l.and"),
																									func() any {
																										return alAnd(
																											(xaListLen(a2) == 2),
																											func() any {
																												return alAnd(
																													alEq(xaAirVOpTag(nth(0, a2)), alSym("var")),
																													func() any {
																														return alAnd(
																															alEqual(xaAirVOpArg1(nth(0, a2)), w14),
																															func() any {
																																return alAnd(
																																	alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")),
																																	func() any {
																																		return alAnd(
																																			alEqual(xaAirVOpArg1(nth(1, a2)), 7),
																																			func() any {
																																				return alAnd(
																																					alEqual(alStr(xaAirInstOp(n3)), "l.eq"),
																																					func() any {
																																						return alAnd(
																																							(xaListLen(a3) == 2),
																																							func() any {
																																								return alAnd(
																																									alEq(xaAirVOpTag(nth(0, a3)), alSym("var")),
																																									func() any {
																																										return alAnd(
																																											alEqual(xaAirVOpArg1(nth(0, a3)), t14),
																																											func() any {
																																												return alAnd(
																																													alEq(xaAirVOpTag(nth(1, a3)), alSym("imm-i")),
																																													func() any {
																																														return alAnd(
																																															alEqual(xaAirVOpArg1(nth(1, a3)), 0),
																																															func() any {
																																																return alAnd(
																																																	(xaListLen(ta) == 3),
																																																	func() any {
																																																		return alAnd(
																																																			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")),
																																																			func() any {
																																																				return alAnd(
																																																					alEqual(xaAirVOpArg1(nth(0, ta)), c14),
																																																					func() any {
																																																						return alAnd(
																																																							(nth(2, nth(1, ta)) == nil),
																																																							func() any {
																																																								return alAnd(
																																																									(nth(2, nth(2, ta)) == nil),
																																																									func() any {
																																																										return alAnd(
																																																											xaBeWasmGdAdtCmpBrP(alGet(bmap, nth(1, nth(1, ta))), "l.lt", w14, hi_w, ok, err, uc),
																																																											func() any {
																																																												return xaBeWasmGdAdtRtBrP(alGet(bmap, nth(1, nth(2, ta))), "rt_b_lt", tv, v21, hiK, ok, err, uc)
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
}

// Verify `b_a13 -> {b12, bge} -> b14 -> {b15, blt}` tail of ADT slow BigInt range check (sunk or unsunk `h.const`).
// local
func xaBeWasmGdAdtA13OkP(b_a13 any, cseCt any, tv any, tb any, ta any, ct0 any, lo_w any, hi_w any, ok any, err any, bmap any, uc any) any {
	ni := func() any { if (b_a13 == nil) { return -1 }; return xaAirVNinsts(xaAirBlkInsts(b_a13)) }()
	base := func() any { if alTruthy(cseCt) { return 0 }; return 1 }()
	sunk := (ni == base)
	if ((b_a13 == nil) ||
		pairp(xaAirBlkParams(b_a13)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b_a13), "handler")) ||
		((!alTruthy(sunk)) && (!(ni == alWrap((base + 1)))))) {
		return nil
	} else {
		is := xaAirBlkInsts(b_a13)
		loK := alShr(lo_w, 3)
		v19 := func() any { if alTruthy(sunk) { return nil }; return xaBeWasmGdHconstI(xaAirVInstAt(is, 0), loK, uc) }()
		tm3 := xaAirBlkTerm(b_a13)
		t3a := func() any { if ((!(tm3 == nil)) && alEqual(alStr(xaAirTermOp(tm3)), "br")) { return xaAirTermArgs(tm3) }; return nil }()
		bcOk := func() any {
			if alTruthy(cseCt) {
				return ((xaListLen(t3a) == 3) &&
					alEq(xaAirVOpTag(nth(0, t3a)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, t3a)), ct0))
			} else {
				k1 := xaAirVInstAt(is, func() any { if alTruthy(sunk) { return 0 }; return 1 }())
				ck := xaBeWasmGdDst(k1)
				ka1 := xaAirInstArgs(k1)
				return alAnd(
					ck,
					func() any {
						return (alEqual(alGet(uc, ck), 1) &&
							alEqual(alStr(xaAirInstOp(k1)), "l.eq") &&
							(xaListLen(ka1) == 2) &&
							alEq(xaAirVOpTag(nth(0, ka1)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(0, ka1)), ta) &&
							alEq(xaAirVOpTag(nth(1, ka1)), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(nth(1, ka1)), 0) &&
							(xaListLen(t3a) == 3) &&
							alEq(xaAirVOpTag(nth(0, t3a)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(0, t3a)), ck))
					},
				)
			}
		}()
		if (alTruthy(bcOk) &&
			(alTruthy(sunk) || alTruthy(v19)) &&
			(nth(2, nth(1, t3a)) == nil) &&
			(nth(2, nth(2, t3a)) == nil)) {
			b12 := alGet(bmap, nth(1, nth(1, t3a)))
			bge := alGet(bmap, nth(1, nth(2, t3a)))
			t12 := func() any {
				if ((!(b12 == nil)) &&
					(!(xaAirBlkTerm(b12) == nil)) &&
					alEqual(alStr(xaAirTermOp(xaAirBlkTerm(b12))), "br")) {
					return xaAirTermArgs(xaAirBlkTerm(b12))
				} else {
					return nil
				}
			}()
			b14Nm := func() any { if (xaListLen(t12) == 3) { return nth(1, nth(1, t12)) }; return nil }()
			return alAnd(
				(!(b14Nm == nil)),
				func() any {
					return alAnd(
						xaBeWasmGdAdtCmpBrP(b12, "l.ge", tb, lo_w, b14Nm, err, uc),
						func() any {
							return alAnd(
								xaBeWasmGdAdtRtBrP(bge, "rt_b_ge", tv, v19, loK, b14Nm, err, uc),
								func() any {
									return xaBeWasmGdAdtHiOkP(alGet(bmap, b14Nm), tv, hi_w, ok, err, bmap, uc)
								},
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	}
}

// Verify every block, operand, truth conversion, and use-count in the ADT slow BigInt range check
// (`b_big -> [b_j ->] b_a13 -> {b12, bge} -> b14 -> {b15, blt}`) across both CSE'd `ct0` and block-local `b1` shapes.
func xaBeWasmGdAdtSlowOkP(b_big any, b_j any, bj_nm any, tv any, tb any, ta any, ct0 any, lo_w any, hi_w any, ok any, err any, bmap any, uc any) any {
	if ((b_big == nil) ||
		(b_j == nil) ||
		pairp(xaAirBlkParams(b_big)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b_big), "handler")) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b_j), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(b_big)) == 1))) {
		return nil
	} else {
		cseCt := alEqual(alGet(uc, ct0), 4)
		j0 := xaAirVInstAt(xaAirBlkInsts(b_big), 0)
		j0d := xaBeWasmGdDst(j0)
		ja0 := xaAirInstArgs(j0)
		tm1 := xaAirBlkTerm(b_big)
		tm1Op := func() any { if (tm1 == nil) { return "" }; return alStr(xaAirTermOp(tm1)) }()
		t1a := func() any { if (tm1 == nil) { return nil }; return xaAirTermArgs(tm1) }()
		tm2 := xaAirBlkTerm(b_j)
		t2a := func() any { if ((!(tm2 == nil)) && alEqual(alStr(xaAirTermOp(tm2)), "br")) { return xaAirTermArgs(tm2) }; return nil }()
		bjp := xaAirBlkParams(b_j)
		bjni := xaAirVNinsts(xaAirBlkInsts(b_j))
		jRes := func() any {
			if alTruthy(cseCt) {
				if ((xaListLen(bjp) == 1) &&
					(bjni == 0) &&
					alEqual(alGet(uc, alHead(alHead(bjp))), 1) &&
					(xaListLen(t2a) == 3) &&
					alEq(xaAirVOpTag(nth(0, t2a)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, t2a)), alHead(alHead(bjp))) &&
					(nth(2, nth(1, t2a)) == nil) &&
					alEqual(nth(1, nth(2, t2a)), err) &&
					(nth(2, nth(2, t2a)) == nil)) {
					return alCons(nth(1, nth(1, t2a)), 2)
				} else {
					return nil
				}
			} else if ((bjp == nil) && (bjni == 1)) {
				m1 := xaBeWasmDmEqBr(b_j, ta, 0, uc)
				if (m1 == nil) {
					return nil
				} else if alEqual(nth(2, m1), xaAirBlkName(b_big)) {
					return alCons(nth(1, m1), 4)
				} else {
					return alCons(bj_nm, 3)
				}
			} else if ((bjp == nil) && (bjni == 2)) {
				return alCons(bj_nm, 3)
			} else {
				return nil
			}
		}()
		a13Nm := func() any { if (jRes == nil) { return nil }; return alHead(jRes) }()
		tm1Ok := alAnd(
			(!(jRes == nil)),
			func() any {
				return alAnd(
					alEqual(alGet(uc, ta), alTail(jRes)),
					func() any {
						return alAnd(
							j0d,
							func() any {
								return alAnd(
									alEqual(alGet(uc, j0d), 1),
									func() any {
										return alAnd(
											alEqual(alStr(xaAirInstOp(j0)), "l.eq"),
											func() any {
												return alAnd(
													(xaListLen(ja0) == 2),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(nth(0, ja0)), alSym("var")),
															func() any {
																return alAnd(
																	alEqual(xaAirVOpArg1(nth(0, ja0)), ta),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(nth(1, ja0)), alSym("imm-i")),
																			func() any {
																				return alAnd(
																					alEqual(xaAirVOpArg1(nth(1, ja0)), 6),
																					func() any {
																						return alOr(
																							alAnd(
																								cseCt,
																								func() any {
																									return (alEqual(tm1Op, "jump") &&
																										(xaListLen(t1a) == 1) &&
																										alEq(alHead(alHead(t1a)), alSym("blk-ref")) &&
																										alEqual(nth(1, alHead(t1a)), bj_nm) &&
																										(xaListLen(nth(2, alHead(t1a))) == 1) &&
																										alEq(xaAirVOpTag(alHead(nth(2, alHead(t1a)))), alSym("var")) &&
																										alEqual(xaAirVOpArg1(alHead(nth(2, alHead(t1a)))), j0d))
																								},
																							),
																							func() any {
																								return (alEqual(tm1Op, "br") &&
																									(xaListLen(t1a) == 3) &&
																									alEq(xaAirVOpTag(nth(0, t1a)), alSym("var")) &&
																									alEqual(xaAirVOpArg1(nth(0, t1a)), j0d) &&
																									alEqual(nth(1, nth(1, t1a)), a13Nm) &&
																									(nth(2, nth(1, t1a)) == nil) &&
																									alEqual(nth(1, nth(2, t1a)), err) &&
																									(nth(2, nth(2, t1a)) == nil))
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
		if alTruthy(tm1Ok) {
			return xaBeWasmGdAdtA13OkP(alGet(bmap, a13Nm), cseCt, tv, tb, ta, ct0, lo_w, hi_w, ok, err, bmap, uc)
		} else {
			return nil
		}
	}
}

// Increment incoming edge counts in `m` for every `(blk-ref tgt ...)` operand in terminator args `ops`.
// local
func xaBeWasmGdPredOps(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		x := alHead(ops)
		if (pairp(x) && alEq(alHead(x), alSym("blk-ref"))) {
			tn := nth(1, x)
			c := alGet(m, tn)
			return xaBeWasmGdPredOps(
				alTail(ops),
				alPut(m, tn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else if (pairp(x) &&
			alEq(alHead(x), alSym("sw-arm")) &&
			pairp(nth(2, x)) &&
			alEq(alHead(nth(2, x)), alSym("blk-ref"))) {
			tn := nth(1, nth(2, x))
			c := alGet(m, tn)
			return xaBeWasmGdPredOps(
				alTail(ops),
				alPut(m, tn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else {
			return xaBeWasmGdPredOps(alTail(ops), m)
		}
	}
}

// Count incoming terminator edge references for every block across `blks[bi..nb-1]`.
func xaBeWasmGdPredCounts(blks any, bi any, nb any, m any) any {
	if (bi >= nb) {
		return m
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, bi))
		return xaBeWasmGdPredCounts(
			blks,
			alWrap((bi + 1)),
			nb,
			func() any { if (tm == nil) { return m }; return xaBeWasmGdPredOps(xaAirTermArgs(tm), m) }(),
		)
	}
}

// Match a 0-param 1-inst non-handler jump block `(= (r val) (l.load (type val) v (i off))) ; (jump j r)` with `uc[r]==1`.
func xaBeWasmDmLoadJump(blk any, uc any) any {
	if ((blk == nil) ||
		pairp(xaAirBlkParams(blk)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(blk)) == 1))) {
		return nil
	} else {
		i0 := xaAirVInstAt(xaAirBlkInsts(blk), 0)
		dn := xaBeWasmGdDst(i0)
		a0 := xaAirInstArgs(i0)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "jump")) { return xaAirTermArgs(tm) }; return nil }()
		if (alTruthy(dn) &&
			alEqual(alGet(uc, dn), 1) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
			(xaListLen(a0) == 3) &&
			alEqual(xaAirVOpArg1(nth(0, a0)), "val") &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
			(xaListLen(ta) == 1) &&
			alEq(alHead(alHead(ta)), alSym("blk-ref")) &&
			(xaListLen(nth(2, alHead(ta))) == 1) &&
			alEq(xaAirVOpTag(alHead(nth(2, alHead(ta)))), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(nth(2, alHead(ta)))), dn)) {
			return []any{xaAirVOpArg1(nth(1, a0)), xaAirVOpArg1(nth(2, a0)), nth(1, alHead(ta))}
		} else {
			return nil
		}
	}
}

// Match a 0-param non-handler jump block `(= (r val) (call.rt (sym rnm) args...)) ; (jump j r [(i 0)])` with `uc[r]==1`,
// allowing a cold-sunk single-use `(= (kv val) (h.const (i 1)))` prefix feeding `rt_b_vec_ref` (dropped by `rt_wasm_vref1`).
func xaBeWasmDmRtJump(blk any, uc any) any {
	is := func() any { if (blk == nil) { return nil }; return xaAirBlkInsts(blk) }()
	ni := func() any { if (is == nil) { return 0 }; return xaAirVNinsts(is) }()
	h1 := func() any { if (ni == 2) { return xaBeWasmGdHconstI(xaAirVInstAt(is, 0), 1, uc) }; return nil }()
	if ((blk == nil) ||
		pairp(xaAirBlkParams(blk)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
		((!(ni == 1)) && (!alTruthy(h1)))) {
		return nil
	} else {
		i0 := xaAirVInstAt(is, func() any { if alTruthy(h1) { return 1 }; return 0 }())
		dn := xaBeWasmGdDst(i0)
		a0 := xaAirInstArgs(i0)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "jump")) { return xaAirTermArgs(tm) }; return nil }()
		ja := func() any { if ((xaListLen(ta) == 1) && alEq(alHead(alHead(ta)), alSym("blk-ref"))) { return nth(2, alHead(ta)) }; return nil }()
		ex := func() any { if pairp(ja) { return alTail(ja) }; return nil }()
		if (alTruthy(dn) &&
			alEqual(alGet(uc, dn), 1) &&
			alEqual(alStr(xaAirInstOp(i0)), "call.rt") &&
			pairp(a0) &&
			alEq(xaAirVOpTag(alHead(a0)), alSym("imm-sym")) &&
			((!alTruthy(h1)) ||
				(alEqual(alStr(xaAirVOpArg1(alHead(a0))), "rt_b_vec_ref") &&
					(xaListLen(a0) == 3) &&
					alEq(xaAirVOpTag(nth(2, a0)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(2, a0)), h1))) &&
			pairp(ja) &&
			alEq(xaAirVOpTag(alHead(ja)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(ja)), dn) &&
			((ex == nil) ||
				((alTail(ex) == nil) &&
					alEq(xaAirVOpTag(alHead(ex)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(alHead(ex)), 0)))) {
			return []any{alStr(xaAirVOpArg1(alHead(a0))), alTail(a0), nth(1, alHead(ta)), ex}
		} else {
			return nil
		}
	}
}

// Match a 0-param non-handler 1-inst `l.eq` branch block `(= (c b1) (l.eq (var lhs) (imm-i imm))) ; (br c t f)` with `uc[c]==1`.
// local
func xaBeWasmDmEqBr(blk any, lhs any, imm any, uc any) any {
	if ((blk == nil) ||
		pairp(xaAirBlkParams(blk)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(blk)) == 1))) {
		return nil
	} else {
		i0 := xaAirVInstAt(xaAirBlkInsts(blk), 0)
		c := xaBeWasmGdDst(i0)
		a0 := xaAirInstArgs(i0)
		tm := xaAirBlkTerm(blk)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		if (alTruthy(c) &&
			alEqual(alGet(uc, c), 1) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.eq") &&
			(xaListLen(a0) == 2) &&
			alEq(xaAirVOpTag(nth(0, a0)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a0)), lhs) &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i")) &&
			((imm == nil) || alEqual(xaAirVOpArg1(nth(1, a0)), imm)) &&
			(xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ta)), c) &&
			(nth(2, nth(1, ta)) == nil) &&
			(nth(2, nth(2, ta)) == nil)) {
			return []any{xaAirVOpArg1(nth(1, a0)), nth(1, nth(1, ta)), nth(1, nth(2, ta))}
		} else {
			return nil
		}
	}
}

// Match a 2-arm 1-field ADT dispatch starting at `b` with zero escaping defs and single-predecessor `bt`.
// Returns `(list v-op vlen-op t0-imm t1-imm ma-str mf-str arm0 arm1)` or nil.
// local
func xaBeWasmGdMatch2Check(is any, ni any, ta any, entry any, bmap any, uc any, inCnt any) any {
	if ((ni < 2) ||
		(!(xaListLen(ta) == 3)) ||
		(!(alEq(xaAirVOpTag(nth(0, ta)), alSym("var")))) ||
		(!(nth(2, nth(1, ta)) == nil)) ||
		(!(nth(2, nth(2, ta)) == nil))) {
		return nil
	} else {
		i0 := xaAirVInstAt(is, alWrap((ni - 2)))
		i1 := xaAirVInstAt(is, alWrap((ni - 1)))
		lb := xaBeWasmGdDst(i0)
		c0 := xaBeWasmGdDst(i1)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		rt0Nm := nth(1, nth(1, ta))
		errNm := nth(1, nth(2, ta))
		rt0 := xaBeWasmDmRtJump(alGet(bmap, rt0Nm), uc)
		mf := xaBeWasmGdErrStr(alGet(bmap, errNm))
		btNm := func() any { if (rt0 == nil) { return nil }; return nth(2, rt0) }()
		bt := func() any {
			if (alTruthy(lb) &&
				alTruthy(c0) &&
				alTruthy(rt0) &&
				alTruthy(mf) &&
				alEqual(alGet(uc, lb), 3) &&
				alEqual(alGet(uc, c0), 1) &&
				alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
				(xaListLen(a0) == 1) &&
				alEq(xaAirVOpTag(alHead(a0)), alSym("var")) &&
				alEqual(alStr(xaAirInstOp(i1)), "l.ge") &&
				(xaListLen(a1) == 2) &&
				alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, a1)), lb) &&
				alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, a1)), 8) &&
				alEqual(xaAirVOpArg1(nth(0, ta)), c0) &&
				alEqual(nth(0, rt0), "rt_wasm_vref0") &&
				(xaListLen(nth(1, rt0)) == 1) &&
				alEq(xaAirVOpTag(alHead(nth(1, rt0))), alSym("var")) &&
				(nth(3, rt0) == nil) &&
				(!(alEqual(rt0Nm, entry))) &&
				alEqual(alGet(inCnt, rt0Nm), 1) &&
				(!(alEqual(btNm, entry))) &&
				alEqual(alGet(inCnt, btNm), 1)) {
				return alGet(bmap, btNm)
			} else {
				return nil
			}
		}()
		if ((!(bt == nil)) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bt), "handler")))) &&
			(xaListLen(xaAirBlkParams(bt)) == 1) &&
			(xaAirVNinsts(xaAirBlkInsts(bt)) == 2) &&
			(!(xaAirBlkTerm(bt) == nil)) &&
			alEqual(alStr(xaAirTermOp(xaAirBlkTerm(bt))), "br")) {
			tp := alHead(alHead(xaAirBlkParams(bt)))
			tis := xaAirBlkInsts(bt)
			tta := xaAirTermArgs(xaAirBlkTerm(bt))
			t0 := xaAirVInstAt(tis, 0)
			t1 := xaAirVInstAt(tis, 1)
			eb := xaBeWasmGdDst(t0)
			ce0 := xaBeWasmGdDst(t1)
			ta0 := xaAirInstArgs(t0)
			ta1 := xaAirInstArgs(t1)
			btOk := alAnd(
				eb,
				func() any {
					return alAnd(
						ce0,
						func() any {
							return (alEqual(alGet(uc, tp), 1) &&
								alEqual(alGet(uc, eb), 2) &&
								alEqual(alGet(uc, ce0), 1) &&
								alEqual(alStr(xaAirInstOp(t0)), "l.val.bits") &&
								(xaListLen(ta0) == 1) &&
								alEq(xaAirVOpTag(alHead(ta0)), alSym("var")) &&
								alEqual(xaAirVOpArg1(alHead(ta0)), tp) &&
								alEqual(alStr(xaAirInstOp(t1)), "l.eq") &&
								(xaListLen(ta1) == 2) &&
								alEq(xaAirVOpTag(nth(0, ta1)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(0, ta1)), eb) &&
								alEq(xaAirVOpTag(nth(1, ta1)), alSym("imm-i")) &&
								(xaListLen(tta) == 3) &&
								alEq(xaAirVOpTag(nth(0, tta)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(0, tta)), ce0) &&
								(nth(2, nth(1, tta)) == nil) &&
								(nth(2, nth(2, tta)) == nil))
						},
					)
				},
			)
			ch0Nm := func() any { if alTruthy(btOk) { return nth(1, nth(1, tta)) }; return nil }()
			cx1Nm := func() any { if alTruthy(btOk) { return nth(1, nth(2, tta)) }; return nil }()
			mCh0 := func() any { if (alTruthy(btOk) && (!(alEqual(ch0Nm, entry))) && alEqual(alGet(inCnt, ch0Nm), 1)) { return xaBeWasmDmEqBr(alGet(bmap, ch0Nm), lb, 16, uc) }; return nil }()
			mCx1 := func() any { if ((!(mCh0 == nil)) && (!(alEqual(cx1Nm, entry))) && alEqual(alGet(inCnt, cx1Nm), 1)) { return xaBeWasmDmEqBr(alGet(bmap, cx1Nm), eb, nil, uc) }; return nil }()
			ch1Nm := func() any { if ((!(mCx1 == nil)) && alEqual(nth(2, mCx1), errNm)) { return nth(1, mCx1) }; return nil }()
			mCh1 := func() any { if ((!(ch1Nm == nil)) && (!(alEqual(ch1Nm, entry))) && alEqual(alGet(inCnt, ch1Nm), 1)) { return xaBeWasmDmEqBr(alGet(bmap, ch1Nm), lb, 16, uc) }; return nil }()
			ma0 := func() any { if (mCh0 == nil) { return nil }; return xaBeWasmGdErrStr(alGet(bmap, nth(2, mCh0))) }()
			ma1 := func() any { if (mCh1 == nil) { return nil }; return xaBeWasmGdErrStr(alGet(bmap, nth(2, mCh1))) }()
			if (alTruthy(ma0) && alEqual(ma1, ma0)) {
				arm0 := nth(1, mCh0)
				arm1 := nth(1, mCh1)
				if (alEqual(arm0, rt0Nm) ||
					alEqual(arm0, btNm) ||
					alEqual(arm0, ch0Nm) ||
					alEqual(arm0, cx1Nm) ||
					alEqual(arm0, ch1Nm) ||
					alEqual(arm1, rt0Nm) ||
					alEqual(arm1, btNm) ||
					alEqual(arm1, ch0Nm) ||
					alEqual(arm1, cx1Nm) ||
					alEqual(arm1, ch1Nm)) {
					return nil
				} else {
					return []any{
						alHead(nth(1, rt0)),
						alHead(a0),
						xaAirVOpArg1(nth(1, ta1)),
						nth(0, mCx1),
						ma0,
						mf,
						arm0,
						arm1,
					}
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Collapse 2-arm 1-field ADT `match` (`l.val.bits vlen; l.ge 8 -> rt_wasm_vref0 -> ==t0/==16 | ==t1/==16`)
// into one `rt_wasm_match_adt2` call across `blks[bi..nb-1]`.
func xaBeWasmGdMatch2Blks(blks any, bi any, nb any, entry any, bmap any, uc any, inCnt any, vt any, nid any, acc any) any {
	if (bi >= nb) {
		return []any{xaAirListToVec(reverse(acc)), vt, nid}
	} else {
		b := xaAirVBlkAt(blks, bi)
		is := xaAirBlkInsts(b)
		ni := xaAirVNinsts(is)
		tm := xaAirBlkTerm(b)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		m2 := func() any { if (ta == nil) { return nil }; return xaBeWasmGdMatch2Check(is, ni, ta, entry, bmap, uc, inCnt) }()
		if (m2 == nil) {
			return xaBeWasmGdMatch2Blks(
				blks,
				alWrap((bi + 1)),
				nb,
				entry,
				bmap,
				uc,
				inCnt,
				vt,
				nid,
				alCons(b, acc),
			)
		} else {
			tsrc := xaAirTermSrc(tm)
			vma := alHead(xaBeWasmGdFresh("__wm2a_", vt, uc, nid))
			vmf := alHead(xaBeWasmGdFresh("__wm2f_", vt, uc, nid))
			vr := alHead(xaBeWasmGdFresh("__wm2r_", vt, uc, nid))
			vc := alHead(xaBeWasmGdFresh("__wm2c_", vt, uc, nid))
			p0 := xaBeWasmGdPrefixRev(is, 0, alWrap((ni - 2)), nil)
			p1 := alCons(xaAirMkInst(
				[]any{[]any{vc, "b1"}},
				"l.ne",
				[]any{[]any{alSym("var"), vr}, []any{alSym("imm-i"), 0}},
				nil,
				tsrc,
				nil,
			), alCons(xaAirMkInst(
				[]any{[]any{vr, "i64"}},
				"call.rt",
				[]any{
					[]any{alSym("imm-sym"), "rt_wasm_match_adt2"},
					nth(0, m2),
					nth(1, m2),
					[]any{alSym("imm-i"), nth(2, m2)},
					[]any{alSym("imm-i"), nth(3, m2)},
					[]any{alSym("var"), vma},
					[]any{alSym("var"), vmf},
				},
				nil,
				tsrc,
				nil,
			), alCons(xaAirMkInst(
				[]any{[]any{vmf, "val"}},
				"h.const",
				[]any{[]any{alSym("imm-data"), nth(5, m2)}},
				nil,
				tsrc,
				nil,
			), alCons(xaAirMkInst(
				[]any{[]any{vma, "val"}},
				"h.const",
				[]any{[]any{alSym("imm-data"), nth(4, m2)}},
				nil,
				tsrc,
				nil,
			), p0))))
			vt1 := alPut(alPut(alPut(alPut(vt, vma, []any{vma, "val", nil}), vmf, []any{vmf, "val", nil}), vr, []any{vr, "i64", nil}), vc, []any{vc, "b1", nil})
			return xaBeWasmGdMatch2Blks(
				blks,
				alWrap((bi + 1)),
				nb,
				entry,
				bmap,
				uc,
				inCnt,
				vt1,
				alWrap((nid + 1)),
				alCons(xaAirMkBlk(
					xaAirBlkId(b),
					xaAirBlkName(b),
					xaAirBlkParams(b),
					xaAirListToVec(reverse(p1)),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), vc},
							[]any{alSym("blk-ref"), nth(6, m2), nil},
							[]any{alSym("blk-ref"), nth(7, m2), nil},
						},
						tsrc,
						nil,
					),
					xaAirBlkAttrs(b),
				), acc),
			)
		}
	}
}

// Scan `insts[i..n-1]` collecting `h.const (i k)` (`icm`), `l.load -5` (`hdrm`), `l.and 248` (`subm`),
// `l.eq 104` (`s104m`), `l.val.bits` (`vbitsm`), `l.sar 3` of `val.bits` (`usarm`), and `l.fix.word` (`fixm`).
// local
func xaBeWasmDmScanInsts(insts any, i any, n any, icm any, hdrm any, subm any, s104m any, vbitsm any, usarm any, fixm any) any {
	if (i >= n) {
		return []any{icm, hdrm, subm, s104m, vbitsm, usarm, fixm}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		dn := xaBeWasmGdDst(ins)
		a := xaAirInstArgs(ins)
		icm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "h.const") &&
				(xaListLen(a) == 1) &&
				alEq(xaAirVOpTag(alHead(a)), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(alHead(a)))) {
				return alPut(icm, dn, xaAirVOpArg1(alHead(a)))
			} else {
				return icm
			}
		}()
		hdrm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.load") &&
				(xaListLen(a) == 3) &&
				alEqual(xaAirVOpArg1(nth(0, a)), "i64") &&
				alEq(xaAirVOpTag(nth(1, a)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(2, a)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(2, a)), -5)) {
				return alPut(hdrm, dn, xaAirVOpArg1(nth(1, a)))
			} else {
				return hdrm
			}
		}()
		subm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.and") &&
				(xaListLen(a) == 2) &&
				alEq(xaAirVOpTag(nth(0, a)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, a)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, a)), 248)) {
				v := alGet(hdrm1, xaAirVOpArg1(nth(0, a)))
				if (v == nil) {
					return subm
				} else {
					return alPut(subm, dn, v)
				}
			} else {
				return subm
			}
		}()
		s104m1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.eq") &&
				(xaListLen(a) == 2) &&
				alEq(xaAirVOpTag(nth(0, a)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, a)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, a)), 104)) {
				v := alGet(subm1, xaAirVOpArg1(nth(0, a)))
				if (v == nil) {
					return s104m
				} else {
					return alPut(s104m, dn, v)
				}
			} else {
				return s104m
			}
		}()
		vbitsm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.val.bits") &&
				(xaListLen(a) == 1) &&
				alEq(xaAirVOpTag(alHead(a)), alSym("var"))) {
				return alPut(vbitsm, dn, xaAirVOpArg1(alHead(a)))
			} else {
				return vbitsm
			}
		}()
		usarm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.sar") &&
				(xaListLen(a) == 2) &&
				alEq(xaAirVOpTag(nth(0, a)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, a)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, a)), 3)) {
				v := alGet(vbitsm1, xaAirVOpArg1(nth(0, a)))
				if (v == nil) {
					return usarm
				} else {
					return alPut(usarm, dn, v)
				}
			} else {
				return usarm
			}
		}()
		fixm1 := func() any {
			if (alTruthy(dn) &&
				alEqual(op, "l.fix.word") &&
				(xaListLen(a) == 1) &&
				alEq(xaAirVOpTag(alHead(a)), alSym("var"))) {
				return alPut(fixm, dn, xaAirVOpArg1(alHead(a)))
			} else {
				return fixm
			}
		}()
		return xaBeWasmDmScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			icm1,
			hdrm1,
			subm1,
			s104m1,
			vbitsm1,
			usarm1,
			fixm1,
		)
	}
}

// Collect `(list icm hdrm subm s104m vbitsm usarm fixm)` across blocks `blks[bi..nb-1]`.
// local
func xaBeWasmDmScanBlks(blks any, bi any, nb any, icm any, hdrm any, subm any, s104m any, vbitsm any, usarm any, fixm any) any {
	if (bi >= nb) {
		return []any{icm, hdrm, subm, s104m, vbitsm, usarm, fixm}
	} else {
		is := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		r := xaBeWasmDmScanInsts(is, 0, xaAirVNinsts(is), icm, hdrm, subm, s104m, vbitsm, usarm, fixm)
		return xaBeWasmDmScanBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
			nth(4, r),
			nth(5, r),
			nth(6, r),
		)
	}
}

// Match `b_104` / `b_raw` blocks of a `vec-len` diamond for `v` -> `j` with exact 1-arg joins and no escaping defs.
// local
func xaBeWasmDmVeclenArmsP(b104 any, braw any, v any, hv any, j any, uc any) any {
	if ((b104 == nil) ||
		(braw == nil) ||
		pairp(xaAirBlkParams(b104)) ||
		pairp(xaAirBlkParams(braw)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b104), "handler")) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(braw), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(b104)) == 3)) ||
		(!(xaAirVNinsts(xaAirBlkInsts(braw)) == 3))) {
		return nil
	} else {
		is1 := xaAirBlkInsts(b104)
		tm1 := xaAirBlkTerm(b104)
		is2 := xaAirBlkInsts(braw)
		tm2 := xaAirBlkTerm(braw)
		p0 := xaAirVInstAt(is1, 0)
		p1 := xaAirVInstAt(is1, 1)
		p2 := xaAirVInstAt(is1, 2)
		q0 := xaAirVInstAt(is2, 0)
		q1 := xaAirVInstAt(is2, 1)
		q2 := xaAirVInstAt(is2, 2)
		d0 := xaBeWasmGdDst(p0)
		d1 := xaBeWasmGdDst(p1)
		d2 := xaBeWasmGdDst(p2)
		e0 := xaBeWasmGdDst(q0)
		e1 := xaBeWasmGdDst(q1)
		e2 := xaBeWasmGdDst(q2)
		t1a := func() any { if ((!(tm1 == nil)) && alEqual(alStr(xaAirTermOp(tm1)), "jump")) { return xaAirTermArgs(tm1) }; return nil }()
		t2a := func() any { if ((!(tm2 == nil)) && alEqual(alStr(xaAirTermOp(tm2)), "jump")) { return xaAirTermArgs(tm2) }; return nil }()
		return alAnd(
			d0,
			func() any {
				return alAnd(
					d1,
					func() any {
						return alAnd(
							d2,
							func() any {
								return alAnd(
									e0,
									func() any {
										return alAnd(
											e1,
											func() any {
												return alAnd(
													e2,
													func() any {
														return (alEqual(alGet(uc, d0), 1) &&
															alEqual(alGet(uc, d1), 1) &&
															alEqual(alGet(uc, d2), 1) &&
															alEqual(alGet(uc, e0), 1) &&
															alEqual(alGet(uc, e1), 1) &&
															alEqual(alGet(uc, e2), 1) &&
															alEqual(alStr(xaAirInstOp(p0)), "l.load") &&
															(xaListLen(xaAirInstArgs(p0)) == 3) &&
															alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(p0))), "i64") &&
															alEq(xaAirVOpTag(nth(1, xaAirInstArgs(p0))), alSym("var")) &&
															alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(p0))), v) &&
															alEq(xaAirVOpTag(nth(2, xaAirInstArgs(p0))), alSym("imm-i")) &&
															alEqual(xaAirVOpArg1(nth(2, xaAirInstArgs(p0))), 3) &&
															alEqual(alStr(xaAirInstOp(p1)), "l.shl") &&
															(xaListLen(xaAirInstArgs(p1)) == 2) &&
															alEq(xaAirVOpTag(nth(0, xaAirInstArgs(p1))), alSym("var")) &&
															alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(p1))), d0) &&
															alEq(xaAirVOpTag(nth(1, xaAirInstArgs(p1))), alSym("imm-i")) &&
															alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(p1))), 3) &&
															alEqual(alStr(xaAirInstOp(p2)), "l.fix.word") &&
															(xaListLen(xaAirInstArgs(p2)) == 1) &&
															alEq(xaAirVOpTag(alHead(xaAirInstArgs(p2))), alSym("var")) &&
															alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(p2))), d1) &&
															(xaListLen(t1a) == 1) &&
															alEq(alHead(alHead(t1a)), alSym("blk-ref")) &&
															alEqual(nth(1, alHead(t1a)), j) &&
															(xaListLen(nth(2, alHead(t1a))) == 1) &&
															alEq(xaAirVOpTag(alHead(nth(2, alHead(t1a)))), alSym("var")) &&
															alEqual(xaAirVOpArg1(alHead(nth(2, alHead(t1a)))), d2) &&
															alEqual(alStr(xaAirInstOp(q0)), "l.shr") &&
															(xaListLen(xaAirInstArgs(q0)) == 2) &&
															alEq(xaAirVOpTag(nth(0, xaAirInstArgs(q0))), alSym("var")) &&
															alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(q0))), hv) &&
															alEq(xaAirVOpTag(nth(1, xaAirInstArgs(q0))), alSym("imm-i")) &&
															alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(q0))), 8) &&
															alEqual(alStr(xaAirInstOp(q1)), "l.sub") &&
															(xaListLen(xaAirInstArgs(q1)) == 2) &&
															alEq(xaAirVOpTag(nth(0, xaAirInstArgs(q1))), alSym("var")) &&
															alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(q1))), e0) &&
															alEq(xaAirVOpTag(nth(1, xaAirInstArgs(q1))), alSym("imm-i")) &&
															alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(q1))), 8) &&
															alEqual(alStr(xaAirInstOp(q2)), "l.fix.word") &&
															(xaListLen(xaAirInstArgs(q2)) == 1) &&
															alEq(xaAirVOpTag(alHead(xaAirInstArgs(q2))), alSym("var")) &&
															alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(q2))), e1) &&
															(xaListLen(t2a) == 1) &&
															alEq(alHead(alHead(t2a)), alSym("blk-ref")) &&
															alEqual(nth(1, alHead(t2a)), j) &&
															(xaListLen(nth(2, alHead(t2a))) == 1) &&
															alEq(xaAirVOpTag(alHead(nth(2, alHead(t2a)))), alSym("var")) &&
															alEqual(xaAirVOpArg1(alHead(nth(2, alHead(t2a)))), e2))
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
}

// Return byte width (`1`/`2`/`4`/`8`) for the 4 FBIP strbuf scalar push runtime helpers, else 0.
// local
func xaBeWasmDmSbpushWidth(rnm any) any {
	if alEqual(rnm, "rt_fbip_strbuf_push_byte") {
		return 1
	} else if alEqual(rnm, "rt_fbip_strbuf_push_u16") {
		return 2
	} else if alEqual(rnm, "rt_fbip_strbuf_push_u32") {
		return 4
	} else if alEqual(rnm, "rt_fbip_strbuf_push_u64") {
		return 8
	} else {
		return 0
	}
}

// Verify `sis[0..r-end-1]` computes `raw-op == sar(val.bits(xv), 3)` with zero extra instructions or escaping defs.
// local
func xaBeWasmDmSbpushRawP(sis any, rEnd any, rawOp any, xv any, xc any, uc any, vbitsm any, usarm any, fixm any) any {
	if (rEnd == 0) {
		return ((alEq(xaAirVOpTag(rawOp), alSym("imm-i")) && (!(xc == nil)) && alEqual(xaAirVOpArg1(rawOp), xc)) ||
			(alEq(xaAirVOpTag(rawOp), alSym("var")) && alEqual(alGet(usarm, xaAirVOpArg1(rawOp)), xv)))
	} else if (rEnd == 1) {
		i0 := xaAirVInstAt(sis, 0)
		rv := xaBeWasmGdDst(i0)
		a0 := xaAirInstArgs(i0)
		return alAnd(
			rv,
			func() any {
				return alAnd(
					alEqual(alGet(uc, rv), 1),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(rawOp), alSym("var")),
							func() any {
								return alAnd(
									alEqual(xaAirVOpArg1(rawOp), rv),
									func() any {
										return alAnd(
											alEqual(alStr(xaAirInstOp(i0)), "l.sar"),
											func() any {
												return alAnd(
													(xaListLen(a0) == 2),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(nth(0, a0)), alSym("var")),
															func() any {
																return alAnd(
																	func() any {
																		xw := xaAirVOpArg1(nth(0, a0))
																		return (alEqual(alGet(vbitsm, xw), xv) || alEqual(alGet(fixm, xv), xw))
																	}(),
																	func() any {
																		return (alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(1, a0)), 3))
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
	} else if (rEnd == 2) {
		i0 := xaAirVInstAt(sis, 0)
		i1 := xaAirVInstAt(sis, 1)
		xw := xaBeWasmGdDst(i0)
		rv := xaBeWasmGdDst(i1)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		return alAnd(
			xw,
			func() any {
				return alAnd(
					rv,
					func() any {
						return (alEqual(alGet(uc, xw), 1) &&
							alEqual(alGet(uc, rv), 1) &&
							alEq(xaAirVOpTag(rawOp), alSym("var")) &&
							alEqual(xaAirVOpArg1(rawOp), rv) &&
							alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
							(xaListLen(a0) == 1) &&
							alEq(xaAirVOpTag(alHead(a0)), alSym("var")) &&
							alEqual(xaAirVOpArg1(alHead(a0)), xv) &&
							alEqual(alStr(xaAirInstOp(i1)), "l.sar") &&
							(xaListLen(a1) == 2) &&
							alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(0, a1)), xw) &&
							alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(nth(1, a1)), 3))
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Verify every instruction, store width/address/payload, length bump, and join edge of fast strbuf store block `bst`.
// local
func xaBeWasmDmSbpushStoreP(bst any, sb any, xv any, nr any, endr any, k any, j any, ex any, uc any, icm any, vbitsm any, usarm any, fixm any) any {
	if ((bst == nil) ||
		pairp(xaAirBlkParams(bst)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bst), "handler"))) {
		return nil
	} else {
		sis := xaAirBlkInsts(bst)
		sni := xaAirVNinsts(sis)
		stm := xaAirBlkTerm(bst)
		sta := func() any { if ((!(stm == nil)) && alEqual(alStr(xaAirTermOp(stm)), "jump")) { return xaAirTermArgs(stm) }; return nil }()
		ja := func() any {
			if ((xaListLen(sta) == 1) &&
				alEq(alHead(alHead(sta)), alSym("blk-ref")) &&
				alEqual(nth(1, alHead(sta)), j)) {
				return nth(2, alHead(sta))
			} else {
				return nil
			}
		}()
		jaOk := alAnd(
			pairp(ja),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(alHead(ja)), alSym("var")),
					func() any {
						return alAnd(
							alEqual(xaAirVOpArg1(alHead(ja)), sb),
							func() any {
								return func() any {
									if (ex == nil) {
										return (alTail(ja) == nil)
									} else {
										return ((xaListLen(ja) == 2) &&
											alEq(xaAirVOpTag(nth(1, ja)), alSym("imm-i")) &&
											alEqual(xaAirVOpArg1(nth(1, ja)), 1))
									}
								}()
							},
						)
					},
				)
			},
		)
		stLen := func() any { if (alTruthy(jaOk) && (sni >= 2)) { return xaAirVInstAt(sis, alWrap((sni - 1))) }; return nil }()
		la := func() any { if (stLen == nil) { return nil }; return xaAirInstArgs(stLen) }()
		n1 := func() any {
			if ((!(stLen == nil)) &&
				(xaAirInstDsts(stLen) == nil) &&
				alEqual(alStr(xaAirInstOp(stLen)), "l.store") &&
				(xaListLen(la) == 4) &&
				alEqual(xaAirVOpArg1(nth(0, la)), "i64") &&
				alEq(xaAirVOpTag(nth(1, la)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(1, la)), sb) &&
				alEq(xaAirVOpTag(nth(2, la)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(2, la)), 3) &&
				alEq(xaAirVOpTag(nth(3, la)), alSym("var"))) {
				return xaAirVOpArg1(nth(3, la))
			} else {
				return nil
			}
		}()
		si := func() any {
			if (n1 == nil) {
				return -1
			} else if ((!(endr == nil)) &&
				alEqual(n1, endr) &&
				alEqual(alGet(uc, nr), 2) &&
				alEqual(alGet(uc, endr), 2)) {
				return alWrap((sni - 2))
			} else if ((sni >= 3) && alEqual(alGet(uc, nr), 3) && ((endr == nil) || alEqual(alGet(uc, endr), 1))) {
				ai := xaAirVInstAt(sis, alWrap((sni - 2)))
				aa := xaAirInstArgs(ai)
				if (alEqual(xaBeWasmGdDst(ai), n1) &&
					alEqual(alGet(uc, n1), 1) &&
					alEqual(alStr(xaAirInstOp(ai)), "l.add") &&
					(xaListLen(aa) == 2) &&
					alEq(xaAirVOpTag(nth(0, aa)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, aa)), nr) &&
					alEq(xaAirVOpTag(nth(1, aa)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, aa)), k)) {
					return alWrap((sni - 3))
				} else {
					return -1
				}
			} else {
				return -1
			}
		}()
		sty := func() any {
			if (k == 1) {
				return "i8"
			} else if (k == 2) {
				return "i16"
			} else if (k == 4) {
				return "i32"
			} else {
				return "i64"
			}
		}()
		stV := func() any { if (si >= 0) { return xaAirVInstAt(sis, si) }; return nil }()
		va := func() any { if (stV == nil) { return nil }; return xaAirInstArgs(stV) }()
		if ((!(stV == nil)) &&
			(xaAirInstDsts(stV) == nil) &&
			alEqual(alStr(xaAirInstOp(stV)), "l.storex") &&
			(xaListLen(va) == 6) &&
			alEqual(xaAirVOpArg1(nth(0, va)), sty) &&
			alEq(xaAirVOpTag(nth(1, va)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, va)), sb) &&
			alEq(xaAirVOpTag(nth(2, va)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(2, va)), nr) &&
			alEq(xaAirVOpTag(nth(3, va)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, va)), 1) &&
			alEq(xaAirVOpTag(nth(4, va)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(4, va)), 19)) {
			vop := nth(5, va)
			xc := alGet(icm, xv)
			if (k == 8) {
				return xaBeWasmDmSbpushRawP(sis, si, vop, xv, xc, uc, vbitsm, usarm, fixm)
			} else if ((si == 0) && alEq(xaAirVOpTag(vop), alSym("imm-i")) && (!(xc == nil))) {
				mask := func() any {
					if (k == 1) {
						return 255
					} else if (k == 2) {
						return 65535
					} else {
						return 4294967295
					}
				}()
				return alEqual((xaAirVOpArg1(vop) & mask), (xc & mask))
			} else if (si >= 1) {
				ti := xaAirVInstAt(sis, alWrap((si - 1)))
				tr := xaBeWasmGdDst(ti)
				ta := xaAirInstArgs(ti)
				return alAnd(
					tr,
					func() any {
						return alAnd(
							alEqual(alGet(uc, tr), 1),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(vop), alSym("var")),
									func() any {
										return alAnd(
											alEqual(xaAirVOpArg1(vop), tr),
											func() any {
												return alAnd(
													alEqual(alStr(xaAirInstOp(ti)), "l.trunc"),
													func() any {
														return alAnd(
															(xaListLen(ta) == 2),
															func() any {
																return alAnd(
																	alEqual(xaAirVOpArg1(nth(0, ta)), sty),
																	func() any {
																		return xaBeWasmDmSbpushRawP(sis, alWrap((si - 1)), nth(1, ta), xv, xc, uc, vbitsm, usarm, fixm)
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
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Verify ownership probe block `bw` (`[val.bits sb;] sub 5; rt_w1d_vec_writable; ne 0; br bcap bc`); return `bcap-nm` or nil.
// local
func xaBeWasmDmSbpushOwn(bw any, bcNm any, sb any, uc any, vbitsm any) any {
	wni := func() any {
		if ((bw == nil) ||
			pairp(xaAirBlkParams(bw)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bw), "handler"))) {
			return -1
		} else {
			return xaAirVNinsts(xaAirBlkInsts(bw))
		}
	}()
	if ((!(wni == 3)) && (!(wni == 4))) {
		return nil
	} else {
		wis := xaAirBlkInsts(bw)
		o := alWrap((wni - 3))
		w0 := xaAirVInstAt(wis, 0)
		wsub := xaAirVInstAt(wis, o)
		wcall := xaAirVInstAt(wis, alWrap((o + 1)))
		wne := xaAirVInstAt(wis, alWrap((o + 2)))
		dsub := xaBeWasmGdDst(wsub)
		dcall := xaBeWasmGdDst(wcall)
		dne := xaBeWasmGdDst(wne)
		asub := xaAirInstArgs(wsub)
		acall := xaAirInstArgs(wcall)
		ane := xaAirInstArgs(wne)
		wtm := xaAirBlkTerm(bw)
		wta := func() any { if ((!(wtm == nil)) && alEqual(alStr(xaAirTermOp(wtm)), "br")) { return xaAirTermArgs(wtm) }; return nil }()
		vwOk := func() any {
			if (wni == 4) {
				d0 := xaBeWasmGdDst(w0)
				a0 := xaAirInstArgs(w0)
				return alAnd(
					d0,
					func() any {
						return (alEqual(alGet(uc, d0), 1) &&
							alEqual(alStr(xaAirInstOp(w0)), "l.val.bits") &&
							(xaListLen(a0) == 1) &&
							alEq(xaAirVOpTag(alHead(a0)), alSym("var")) &&
							alEqual(xaAirVOpArg1(alHead(a0)), sb) &&
							alEq(xaAirVOpTag(nth(0, asub)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(0, asub)), d0))
					},
				)
			} else {
				return (alEq(xaAirVOpTag(nth(0, asub)), alSym("var")) &&
					alEqual(alGet(vbitsm, xaAirVOpArg1(nth(0, asub))), sb))
			}
		}()
		if (alTruthy(vwOk) &&
			alTruthy(dsub) &&
			alTruthy(dcall) &&
			alTruthy(dne) &&
			alEqual(alGet(uc, dsub), 1) &&
			alEqual(alGet(uc, dcall), 1) &&
			alEqual(alGet(uc, dne), 1) &&
			alEqual(alStr(xaAirInstOp(wsub)), "l.sub") &&
			(xaListLen(asub) == 2) &&
			alEq(xaAirVOpTag(nth(1, asub)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, asub)), 5) &&
			alEqual(alStr(xaAirInstOp(wcall)), "call.rt") &&
			(xaListLen(acall) == 2) &&
			alEq(xaAirVOpTag(nth(0, acall)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, acall))), "rt_w1d_vec_writable") &&
			alEq(xaAirVOpTag(nth(1, acall)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, acall)), dsub) &&
			alEqual(alStr(xaAirInstOp(wne)), "l.ne") &&
			(xaListLen(ane) == 2) &&
			alEq(xaAirVOpTag(nth(0, ane)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ane)), dcall) &&
			alEq(xaAirVOpTag(nth(1, ane)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, ane)), 0) &&
			(xaListLen(wta) == 3) &&
			alEq(xaAirVOpTag(nth(0, wta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, wta)), dne) &&
			(nth(2, nth(1, wta)) == nil) &&
			alEqual(nth(1, nth(2, wta)), bcNm) &&
			(nth(2, nth(2, wta)) == nil)) {
			return nth(1, nth(1, wta))
		} else {
			return nil
		}
	}
}

// Verify full `bw -> bcap -> bst -> jump j (sb [1])` body of a `strbuf-push-{byte,u16,u32,u64}` diamond; return `bcap-nm` or nil.
// local
func xaBeWasmDmSbpushBody(bwNm any, bcNm any, k any, sb any, xv any, j any, ex any, bmap any, uc any, icm any, vbitsm any, usarm any, fixm any) any {
	jb := alGet(bmap, j)
	jps := func() any { if (jb == nil) { return nil }; return xaAirBlkParams(jb) }()
	jpOk := alAnd(
		(!(jb == nil)),
		func() any {
			return func() any {
				if (ex == nil) {
					return (xaListLen(jps) == 1)
				} else {
					return alAnd(
						(xaListLen(jps) == 2),
						func() any {
							return alAnd(
								alEqual(nth(1, nth(1, jps)), "i64"),
								func() any {
									return stringEqAt(alHead(nth(1, jps)), 0, "pwf_")
								},
							)
						},
					)
				}
			}()
		},
	)
	bcapNm := func() any { if alTruthy(jpOk) { return xaBeWasmDmSbpushOwn(alGet(bmap, bwNm), bcNm, sb, uc, vbitsm) }; return nil }()
	bc := func() any { if (bcapNm == nil) { return nil }; return alGet(bmap, bcapNm) }()
	cni := func() any {
		if ((bc == nil) ||
			pairp(xaAirBlkParams(bc)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bc), "handler"))) {
			return -1
		} else {
			return xaAirVNinsts(xaAirBlkInsts(bc))
		}
	}()
	wantCni := func() any { if (k == 1) { return 3 }; return 4 }()
	if (!(cni == wantCni)) {
		return nil
	} else {
		cis := xaAirBlkInsts(bc)
		c0 := xaAirVInstAt(cis, 0)
		c1 := xaAirVInstAt(cis, 1)
		nr := xaBeWasmGdDst(c0)
		cap_2 := xaBeWasmGdDst(c1)
		a0 := xaAirInstArgs(c0)
		a1 := xaAirInstArgs(c1)
		ctm := xaAirBlkTerm(bc)
		cta := func() any { if ((!(ctm == nil)) && alEqual(alStr(xaAirTermOp(ctm)), "br")) { return xaAirTermArgs(ctm) }; return nil }()
		hdrOk := alAnd(
			nr,
			func() any {
				return alAnd(
					cap_2,
					func() any {
						return (alEqual(alGet(uc, cap_2), 1) &&
							alEqual(alStr(xaAirInstOp(c0)), "l.load") &&
							(xaListLen(a0) == 3) &&
							alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
							alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(1, a0)), sb) &&
							alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(nth(2, a0)), 3) &&
							alEqual(alStr(xaAirInstOp(c1)), "l.load") &&
							(xaListLen(a1) == 3) &&
							alEqual(xaAirVOpArg1(nth(0, a1)), "i64") &&
							alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(1, a1)), sb) &&
							alEq(xaAirVOpTag(nth(2, a1)), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(nth(2, a1)), 11) &&
							(xaListLen(cta) == 3) &&
							alEq(xaAirVOpTag(nth(0, cta)), alSym("var")) &&
							(nth(2, nth(1, cta)) == nil) &&
							alEqual(nth(1, nth(2, cta)), bcNm) &&
							(nth(2, nth(2, cta)) == nil))
					},
				)
			},
		)
		capRes := func() any {
			if (!alTruthy(hdrOk)) {
				return nil
			} else if (k == 1) {
				c2 := xaAirVInstAt(cis, 2)
				cc := xaBeWasmGdDst(c2)
				a2 := xaAirInstArgs(c2)
				if (alTruthy(cc) &&
					alEqual(alGet(uc, cc), 1) &&
					alEqual(xaAirVOpArg1(nth(0, cta)), cc) &&
					alEqual(alStr(xaAirInstOp(c2)), "l.ult") &&
					(xaListLen(a2) == 2) &&
					alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a2)), nr) &&
					alEq(xaAirVOpTag(nth(1, a2)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a2)), cap_2)) {
					return alCons(true, nil)
				} else {
					return nil
				}
			} else {
				c2 := xaAirVInstAt(cis, 2)
				c3 := xaAirVInstAt(cis, 3)
				endr := xaBeWasmGdDst(c2)
				cc := xaBeWasmGdDst(c3)
				a2 := xaAirInstArgs(c2)
				a3 := xaAirInstArgs(c3)
				if (alTruthy(endr) &&
					alTruthy(cc) &&
					alEqual(alGet(uc, cc), 1) &&
					alEqual(xaAirVOpArg1(nth(0, cta)), cc) &&
					alEqual(alStr(xaAirInstOp(c2)), "l.add") &&
					(xaListLen(a2) == 2) &&
					alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a2)), nr) &&
					alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, a2)), k) &&
					alEqual(alStr(xaAirInstOp(c3)), "l.ule") &&
					(xaListLen(a3) == 2) &&
					alEq(xaAirVOpTag(nth(0, a3)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a3)), endr) &&
					alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a3)), cap_2)) {
					return alCons(true, endr)
				} else {
					return nil
				}
			}
		}()
		if ((!(capRes == nil)) &&
			alTruthy(xaBeWasmDmSbpushStoreP(
				alGet(bmap, nth(1, nth(1, cta))),
				sb,
				xv,
				nr,
				alTail(capRes),
				k,
				j,
				ex,
				uc,
				icm,
				vbitsm,
				usarm,
				fixm,
			))) {
			return bcapNm
		} else {
			return nil
		}
	}
}

// True when `i0`/`i1` are `sv = l.tc.load sandbox; cv = l.ne sv 2` with `cv == cn` and single uses.
// local
func xaBeWasmDmSandboxPairP(i0 any, i1 any, cn any, uc any) any {
	sv := xaBeWasmGdDst(i0)
	cv := xaBeWasmGdDst(i1)
	a0 := xaAirInstArgs(i0)
	a1 := xaAirInstArgs(i1)
	return alAnd(
		sv,
		func() any {
			return alAnd(
				cv,
				func() any {
					return (alEqual(cv, cn) &&
						alEqual(alGet(uc, sv), 1) &&
						alEqual(alGet(uc, cv), 1) &&
						alEqual(alStr(xaAirInstOp(i0)), "l.tc.load") &&
						(xaListLen(a0) == 2) &&
						alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
						alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-sym")) &&
						alEqual(alStr(xaAirVOpArg1(nth(1, a0))), "sandbox") &&
						alEqual(alStr(xaAirInstOp(i1)), "l.ne") &&
						(xaListLen(a1) == 2) &&
						alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, a1)), sv) &&
						alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(1, a1)), 2))
				},
			)
		},
	)
}

// Match direct `(l.tc.load sandbox; l.ne 2; br bw bc)` or `pwf` `(l.eq pwf_* 0; br pwfb bcap)` strbuf-push diamond.
// local
func xaBeWasmDmMatchSbpush(insts any, ni any, cn any, t1 any, f1 any, bmap any, uc any, icm any, vbitsm any, usarm any, fixm any) any {
	rtj := xaBeWasmDmRtJump(alGet(bmap, f1), uc)
	k1 := func() any { if (rtj == nil) { return 0 }; return xaBeWasmDmSbpushWidth(nth(0, rtj)) }()
	if ((ni >= 2) &&
		(k1 > 0) &&
		(xaListLen(nth(1, rtj)) == 2) &&
		alEq(xaAirVOpTag(nth(0, nth(1, rtj))), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, nth(1, rtj))), alSym("var")) &&
		alTruthy(xaBeWasmDmSandboxPairP(
			xaAirVInstAt(insts, alWrap((ni - 2))),
			xaAirVInstAt(insts, alWrap((ni - 1))),
			cn,
			uc,
		)) &&
		(!(xaBeWasmDmSbpushBody(
			t1,
			f1,
			k1,
			xaAirVOpArg1(nth(0, nth(1, rtj))),
			xaAirVOpArg1(nth(1, nth(1, rtj))),
			nth(2, rtj),
			nth(3, rtj),
			bmap,
			uc,
			icm,
			vbitsm,
			usarm,
			fixm,
		) == nil))) {
		return alCons(2, rtj)
	} else if ((ni >= 1) &&
		alTruthy(func() any {
			i0 := xaAirVInstAt(insts, alWrap((ni - 1)))
			pv := xaBeWasmGdDst(i0)
			a0 := xaAirInstArgs(i0)
			pwfb := alGet(bmap, t1)
			return alAnd(
				pv,
				func() any {
					return alAnd(
						alEqual(pv, cn),
						func() any {
							return alAnd(
								alEqual(alGet(uc, pv), 1),
								func() any {
									return alAnd(
										alEqual(alStr(xaAirInstOp(i0)), "l.eq"),
										func() any {
											return alAnd(
												(xaListLen(a0) == 2),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(0, a0)), alSym("var")),
														func() any {
															return alAnd(
																stringEqAt(xaAirVOpArg1(nth(0, a0)), 0, "pwf_"),
																func() any {
																	return (alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i")) &&
																		alEqual(xaAirVOpArg1(nth(1, a0)), 0) &&
																		(!(pwfb == nil)) &&
																		(xaAirBlkParams(pwfb) == nil) &&
																		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(pwfb), "handler")))) &&
																		(xaAirVNinsts(xaAirBlkInsts(pwfb)) == 2) &&
																		(!(xaAirBlkTerm(pwfb) == nil)) &&
																		alEqual(alStr(xaAirTermOp(xaAirBlkTerm(pwfb))), "br"))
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
		}())) {
		pwfb := alGet(bmap, t1)
		pta := xaAirTermArgs(xaAirBlkTerm(pwfb))
		p0 := xaAirVInstAt(xaAirBlkInsts(pwfb), 0)
		p1 := xaAirVInstAt(xaAirBlkInsts(pwfb), 1)
		pcn := func() any {
			if ((xaListLen(pta) == 3) &&
				alEq(xaAirVOpTag(nth(0, pta)), alSym("var")) &&
				(nth(2, nth(1, pta)) == nil) &&
				(nth(2, nth(2, pta)) == nil)) {
				return xaAirVOpArg1(nth(0, pta))
			} else {
				return nil
			}
		}()
		rtj2 := func() any { if (pcn == nil) { return nil }; return xaBeWasmDmRtJump(alGet(bmap, nth(1, nth(2, pta))), uc) }()
		k2 := func() any { if (rtj2 == nil) { return 0 }; return xaBeWasmDmSbpushWidth(nth(0, rtj2)) }()
		if ((k2 > 0) &&
			(xaListLen(nth(1, rtj2)) == 2) &&
			alEq(xaAirVOpTag(nth(0, nth(1, rtj2))), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, nth(1, rtj2))), alSym("var")) &&
			alTruthy(xaBeWasmDmSandboxPairP(p0, p1, pcn, uc)) &&
			alEqual(xaBeWasmDmSbpushBody(
				nth(1, nth(1, pta)),
				nth(1, nth(2, pta)),
				k2,
				xaAirVOpArg1(nth(0, nth(1, rtj2))),
				xaAirVOpArg1(nth(1, nth(1, rtj2))),
				nth(2, rtj2),
				nth(3, rtj2),
				bmap,
				uc,
				icm,
				vbitsm,
				usarm,
				fixm,
			), f1)) {
			return alCons(1, rtj2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Verify bounds-check block `bt` (`lr = l.load i64 v 3; bc = (k < lr); br bc load_blk trap_bounds`) for exact index `k >= 0`.
// local
func xaBeWasmDmBoundsBlkP(bt any, v any, k any, j any, bmap any, uc any) any {
	if ((bt == nil) ||
		pairp(xaAirBlkParams(bt)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bt), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(bt)) == 2))) {
		return nil
	} else {
		bis := xaAirBlkInsts(bt)
		b0 := xaAirVInstAt(bis, 0)
		b1 := xaAirVInstAt(bis, 1)
		lr := xaBeWasmGdDst(b0)
		bc := xaBeWasmGdDst(b1)
		a0 := xaAirInstArgs(b0)
		a1 := xaAirInstArgs(b1)
		op1 := alStr(xaAirInstOp(b1))
		cmpOk := ((xaListLen(a1) == 2) &&
			(((alEqual(op1, "l.ult") || alEqual(op1, "l.lt")) &&
					alEq(xaAirVOpTag(nth(0, a1)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(0, a1)), k) &&
					alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a1)), lr)) ||
				((alEqual(op1, "l.ugt") || alEqual(op1, "l.gt")) &&
					alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a1)), lr) &&
					alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, a1)), k))))
		btm := xaAirBlkTerm(bt)
		bta := func() any { if ((!(btm == nil)) && alEqual(alStr(xaAirTermOp(btm)), "br")) { return xaAirTermArgs(btm) }; return nil }()
		lj1 := func() any { if ((xaListLen(bta) == 3) && (nth(2, nth(1, bta)) == nil) && (nth(2, nth(2, bta)) == nil)) { return xaBeWasmDmLoadJump(alGet(bmap, nth(1, nth(1, bta))), uc) }; return nil }()
		eb := func() any { if (lj1 == nil) { return nil }; return alGet(bmap, nth(1, nth(2, bta))) }()
		return alAnd(
			lr,
			func() any {
				return alAnd(
					bc,
					func() any {
						return alAnd(
							cmpOk,
							func() any {
								return (alEqual(alGet(uc, lr), 1) &&
									alEqual(alGet(uc, bc), 1) &&
									alEqual(alStr(xaAirInstOp(b0)), "l.load") &&
									(xaListLen(a0) == 3) &&
									alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
									alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
									alEqual(xaAirVOpArg1(nth(1, a0)), v) &&
									alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
									alEqual(xaAirVOpArg1(nth(2, a0)), 3) &&
									alEq(xaAirVOpTag(nth(0, bta)), alSym("var")) &&
									alEqual(xaAirVOpArg1(nth(0, bta)), bc) &&
									(!(lj1 == nil)) &&
									alEqual(nth(0, lj1), v) &&
									alEqual(nth(1, lj1), alWrap((11 + alWrap((8 * k))))) &&
									alEqual(nth(2, lj1), j) &&
									(!(eb == nil)) &&
									(xaAirBlkParams(eb) == nil) &&
									(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler")))) &&
									(xaAirVNinsts(xaAirBlkInsts(eb)) == 0) &&
									(!(xaAirBlkTerm(eb) == nil)) &&
									alEqual(alStr(xaAirTermOp(xaAirBlkTerm(eb))), "trap") &&
									(xaListLen(xaAirTermArgs(xaAirBlkTerm(eb))) == 1) &&
									alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(xaAirBlkTerm(eb))))), "bounds"))
							},
						)
					},
				)
			},
		)
	}
}

// Verify `b120 -> b152 -> {braw-nm, bc-nm}` raw-struct subtag dispatch on `sv`; return `braw-nm` or nil.
// local
func xaBeWasmDmRawSubChain(f1 any, sv any, bcNm any, bmap any, uc any) any {
	m120 := xaBeWasmDmEqBr(alGet(bmap, f1), sv, 120, uc)
	if (m120 == nil) {
		return nil
	} else {
		brawNm := nth(1, m120)
		m152 := xaBeWasmDmEqBr(alGet(bmap, nth(2, m120)), sv, 152, uc)
		if ((!(m152 == nil)) && alEqual(nth(1, m152), brawNm) && alEqual(nth(2, m152), bcNm)) {
			return brawNm
		} else {
			return nil
		}
	}
}

// Match full `tag==5 -> sub==104[/120/152] -> [bounds] -> load` vs `cold rt_b_vec_ref` / `rt_b_vec_len`; return `(list rnm args j nil)` or nil.
// local
func xaBeWasmDmMatchTag5Vec(v any, bsubNm any, bcNm any, bmap any, uc any, icm any) any {
	rtj := xaBeWasmDmRtJump(alGet(bmap, bcNm), uc)
	rnm := func() any { if (rtj == nil) { return "" }; return nth(0, rtj) }()
	ra := func() any { if (rtj == nil) { return nil }; return nth(1, rtj) }()
	j := func() any { if (rtj == nil) { return nil }; return nth(2, rtj) }()
	bsub := alGet(bmap, bsubNm)
	if ((rtj == nil) ||
		(!(nth(3, rtj) == nil)) ||
		(bsub == nil) ||
		pairp(xaAirBlkParams(bsub)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bsub), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(bsub)) == 3)) ||
		(xaAirBlkTerm(bsub) == nil) ||
		(!(alEqual(alStr(xaAirTermOp(xaAirBlkTerm(bsub))), "br"))) ||
		(!pairp(ra)) ||
		(!(alEq(xaAirVOpTag(alHead(ra)), alSym("var")))) ||
		(!(alEqual(xaAirVOpArg1(alHead(ra)), v)))) {
		return nil
	} else {
		is := xaAirBlkInsts(bsub)
		ta := xaAirTermArgs(xaAirBlkTerm(bsub))
		i0 := xaAirVInstAt(is, 0)
		i1 := xaAirVInstAt(is, 1)
		i2 := xaAirVInstAt(is, 2)
		hv := xaBeWasmGdDst(i0)
		sv := xaBeWasmGdDst(i1)
		c1 := xaBeWasmGdDst(i2)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		okHdr := alAnd(
			hv,
			func() any {
				return alAnd(
					sv,
					func() any {
						return alAnd(
							c1,
							func() any {
								return (alEqual(alGet(uc, c1), 1) &&
									alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
									(xaListLen(a0) == 3) &&
									alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
									alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
									alEqual(xaAirVOpArg1(nth(1, a0)), v) &&
									alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
									alEqual(xaAirVOpArg1(nth(2, a0)), -5) &&
									alEqual(alStr(xaAirInstOp(i1)), "l.and") &&
									(xaListLen(a1) == 2) &&
									alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
									alEqual(xaAirVOpArg1(nth(0, a1)), hv) &&
									alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
									alEqual(xaAirVOpArg1(nth(1, a1)), 248) &&
									alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
									(xaListLen(a2) == 2) &&
									alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
									alEqual(xaAirVOpArg1(nth(0, a2)), sv) &&
									alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
									alEqual(xaAirVOpArg1(nth(1, a2)), 104) &&
									(xaListLen(ta) == 3) &&
									alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
									alEqual(xaAirVOpArg1(nth(0, ta)), c1) &&
									(nth(2, nth(1, ta)) == nil) &&
									(nth(2, nth(2, ta)) == nil))
							},
						)
					},
				)
			},
		)
		t1 := func() any { if alTruthy(okHdr) { return nth(1, nth(1, ta)) }; return nil }()
		f1 := func() any { if alTruthy(okHdr) { return nth(1, nth(2, ta)) }; return nil }()
		if (!alTruthy(okHdr)) {
			return nil
		} else if (alEqual(rnm, "rt_b_vec_len") &&
			(xaListLen(ra) == 1) &&
			alEqual(alGet(uc, hv), 2) &&
			alEqual(alGet(uc, sv), 3)) {
			brawNm := xaBeWasmDmRawSubChain(f1, sv, bcNm, bmap, uc)
			if ((!(brawNm == nil)) &&
				alTruthy(xaBeWasmDmVeclenArmsP(alGet(bmap, t1), alGet(bmap, brawNm), v, hv, j, uc))) {
				return rtj
			} else {
				return nil
			}
		} else if (alEqual(rnm, "rt_b_vec_ref") &&
			(xaListLen(ra) == 2) &&
			alEq(xaAirVOpTag(nth(1, ra)), alSym("var"))) {
			k0 := alGet(icm, xaAirVOpArg1(nth(1, ra)))
			k := func() any { if ((!(k0 == nil)) && (k0 >= 0)) { return k0 }; return nil }()
			bt := alGet(bmap, t1)
			lj0 := func() any { if (k == nil) { return nil }; return xaBeWasmDmLoadJump(bt, uc) }()
			tOk := alAnd(
				(!(k == nil)),
				func() any {
					return alOr(
						((!(lj0 == nil)) &&
							alEqual(nth(0, lj0), v) &&
							alEqual(nth(1, lj0), alWrap((11 + alWrap((8 * k))))) &&
							alEqual(nth(2, lj0), j)),
						func() any {
							return xaBeWasmDmBoundsBlkP(bt, v, k, j, bmap, uc)
						},
					)
				},
			)
			if (!alTruthy(tOk)) {
				return nil
			} else if (alEqual(f1, bcNm) && alEqual(alGet(uc, hv), 1) && alEqual(alGet(uc, sv), 1)) {
				if (k == 1) {
					return []any{"rt_wasm_vref1", []any{alHead(ra)}, j, nil}
				} else {
					return rtj
				}
			} else if ((k == 0) && alEqual(alGet(uc, hv), 1) && alEqual(alGet(uc, sv), 3)) {
				brawNm := xaBeWasmDmRawSubChain(f1, sv, bcNm, bmap, uc)
				ljr := func() any { if (brawNm == nil) { return nil }; return xaBeWasmDmLoadJump(alGet(bmap, brawNm), uc) }()
				if ((!(ljr == nil)) &&
					alEqual(nth(0, ljr), v) &&
					alEqual(nth(1, ljr), 3) &&
					alEqual(nth(2, ljr), j)) {
					return rtj
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Prefix length before `cn`: drops a trailing single-use `(= (cn b1) (l.eq sv 104))` left by AIR-L local-b1 GVN.
// local
func xaBeWasmDmTrimCn(insts any, ni any, cn any, uc any) any {
	if ((ni >= 1) &&
		alEqual(xaBeWasmGdDst(xaAirVInstAt(insts, alWrap((ni - 1)))), cn) &&
		alEqual(alGet(uc, cn), 1)) {
		return alWrap((ni - 1))
	} else {
		return ni
	}
}

// Construct rewritten block ending with `(= (rv val) (call.rt (sym rnm) args...))` and `(jump (blk-ref j (rv . extra)))`.
// local
func xaBeWasmDmMkBlk(b any, p0 any, rv any, rnm any, args any, j any, ex any, tsrc any) any {
	p1 := alCons(xaAirMkInst(
		[]any{[]any{rv, "val"}},
		"call.rt",
		alCons([]any{alSym("imm-sym"), rnm}, args),
		nil,
		tsrc,
		nil,
	), p0)
	return xaAirMkBlk(
		xaAirBlkId(b),
		xaAirBlkName(b),
		xaAirBlkParams(b),
		xaAirListToVec(reverse(p1)),
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), j, alCons([]any{alSym("var"), rv}, ex)}},
			tsrc,
			nil,
		),
		xaAirBlkAttrs(b),
	)
}

// Pass 1 of diamond outlining: collapse fast `vref`/`vref0`, full `vec-ref`/`vec-len`, and `strbuf-push-*` diamonds.
// local
func xaBeWasmDmPass1(blks any, bi any, nb any, bmap any, uc any, icm any, s104m any, vbitsm any, usarm any, fixm any, vt any, nid any, acc any) any {
	if (bi >= nb) {
		return []any{xaAirListToVec(reverse(acc)), vt, nid}
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		ni := xaAirVNinsts(insts)
		tm := xaAirBlkTerm(b)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		brOk := ((xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			(nth(2, nth(1, ta)) == nil) &&
			(nth(2, nth(2, ta)) == nil))
		cn := func() any { if alTruthy(brOk) { return xaAirVOpArg1(nth(0, ta)) }; return nil }()
		t1 := func() any { if alTruthy(brOk) { return nth(1, nth(1, ta)) }; return nil }()
		f1 := func() any { if alTruthy(brOk) { return nth(1, nth(2, ta)) }; return nil }()
		tsrc := func() any { if (tm == nil) { return nil }; return xaAirTermSrc(tm) }()
		sbm := func() any { if alTruthy(brOk) { return xaBeWasmDmMatchSbpush(insts, ni, cn, t1, f1, bmap, uc, icm, vbitsm, usarm, fixm) }; return nil }()
		tt := func() any { if (alTruthy(brOk) && (sbm == nil)) { return xaBeWasmGdTagTail(insts, ni) }; return nil }()
		t5m := func() any { if ((!(tt == nil)) && alEqual(nth(3, tt), cn) && (nth(4, tt) == 5)) { return xaBeWasmDmMatchTag5Vec(nth(0, tt), t1, f1, bmap, uc, icm) }; return nil }()
		lj1 := func() any { if (alTruthy(brOk) && (sbm == nil) && (t5m == nil)) { return xaBeWasmDmLoadJump(alGet(bmap, t1), uc) }; return nil }()
		rtj := func() any { if (!(lj1 == nil)) { return xaBeWasmDmRtJump(alGet(bmap, f1), uc) }; return nil }()
		lj2 := func() any { if ((!(lj1 == nil)) && (rtj == nil)) { return xaBeWasmDmLoadJump(alGet(bmap, f1), uc) }; return nil }()
		fr := xaBeWasmGdFresh("__wdm_", vt, uc, nid)
		rv := alHead(fr)
		nid1 := alTail(fr)
		if (!(sbm == nil)) {
			return xaBeWasmDmPass1(
				blks,
				alWrap((bi + 1)),
				nb,
				bmap,
				uc,
				icm,
				s104m,
				vbitsm,
				usarm,
				fixm,
				alPut(vt, rv, []any{rv, "val", nil}),
				nid1,
				alCons(xaBeWasmDmMkBlk(
					b,
					xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - nth(0, sbm))), nil),
					rv,
					nth(1, sbm),
					nth(2, sbm),
					nth(3, sbm),
					nth(4, sbm),
					tsrc,
				), acc),
			)
		} else if (!(t5m == nil)) {
			p0 := xaBeWasmGdKeepTail(
				insts,
				ni,
				nth(1, tt),
				nth(2, tt),
				nth(3, tt),
				uc,
				xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil),
			)
			return xaBeWasmDmPass1(
				blks,
				alWrap((bi + 1)),
				nb,
				bmap,
				uc,
				icm,
				s104m,
				vbitsm,
				usarm,
				fixm,
				alPut(vt, rv, []any{rv, "val", nil}),
				nid1,
				alCons(xaBeWasmDmMkBlk(b, p0, rv, nth(0, t5m), nth(1, t5m), nth(2, t5m), nil, tsrc), acc),
			)
		} else if ((!(lj1 == nil)) &&
			(!(rtj == nil)) &&
			(nth(3, rtj) == nil) &&
			alEqual(alGet(s104m, cn), nth(0, lj1)) &&
			alEqual(nth(0, rtj), "rt_b_vec_ref") &&
			(xaListLen(nth(1, rtj)) == 2) &&
			alEq(xaAirVOpTag(alHead(nth(1, rtj))), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(nth(1, rtj))), nth(0, lj1)) &&
			alEqual(nth(2, rtj), nth(2, lj1)) &&
			alEq(xaAirVOpTag(nth(1, nth(1, rtj))), alSym("var")) &&
			alTruthy(func() any {
				k := alGet(icm, xaAirVOpArg1(nth(1, nth(1, rtj))))
				return ((!(k == nil)) && (k >= 1) && alEqual(nth(1, lj1), alWrap((11 + alWrap((8 * k))))))
			}())) {
			k := alGet(icm, xaAirVOpArg1(nth(1, nth(1, rtj))))
			return xaBeWasmDmPass1(
				blks,
				alWrap((bi + 1)),
				nb,
				bmap,
				uc,
				icm,
				s104m,
				vbitsm,
				usarm,
				fixm,
				alPut(vt, rv, []any{rv, "val", nil}),
				nid1,
				alCons(xaBeWasmDmMkBlk(
					b,
					xaBeWasmGdPrefixRev(insts, 0, xaBeWasmDmTrimCn(insts, ni, cn, uc), nil),
					rv,
					func() any { if (k == 1) { return "rt_wasm_vref1" }; return "rt_b_vec_ref" }(),
					func() any { if (k == 1) { return []any{alHead(nth(1, rtj))} }; return nth(1, rtj) }(),
					nth(2, lj1),
					nil,
					tsrc,
				), acc),
			)
		} else if ((!(lj1 == nil)) &&
			(!(lj2 == nil)) &&
			alEqual(nth(0, lj1), alGet(s104m, cn)) &&
			alEqual(nth(0, lj2), nth(0, lj1)) &&
			alEqual(nth(2, lj1), nth(2, lj2)) &&
			alEqual(nth(1, lj1), 11) &&
			alEqual(nth(1, lj2), 3)) {
			return xaBeWasmDmPass1(
				blks,
				alWrap((bi + 1)),
				nb,
				bmap,
				uc,
				icm,
				s104m,
				vbitsm,
				usarm,
				fixm,
				alPut(vt, rv, []any{rv, "val", nil}),
				nid1,
				alCons(xaBeWasmDmMkBlk(
					b,
					xaBeWasmGdPrefixRev(insts, 0, xaBeWasmDmTrimCn(insts, ni, cn, uc), nil),
					rv,
					"rt_wasm_vref0",
					[]any{[]any{alSym("var"), nth(0, lj1)}},
					nth(2, lj1),
					nil,
					tsrc,
				), acc),
			)
		} else {
			return xaBeWasmDmPass1(
				blks,
				alWrap((bi + 1)),
				nb,
				bmap,
				uc,
				icm,
				s104m,
				vbitsm,
				usarm,
				fixm,
				vt,
				nid,
				alCons(b, acc),
			)
		}
	}
}

// Pass 2 of diamond outlining: collapse known-vec `sub == 104` `vec-len` diamonds once `is104` has no external uses.
// local
func xaBeWasmDmPass2(blks any, bi any, nb any, entry any, bmap any, uc any, inCnt any, vt any, nid any, acc any) any {
	if (bi >= nb) {
		return []any{xaAirListToVec(reverse(acc)), vt, nid}
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		ni := xaAirVNinsts(insts)
		tm := xaAirBlkTerm(b)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		hit := func() any {
			if ((ni >= 3) &&
				(xaListLen(ta) == 3) &&
				alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
				(nth(2, nth(1, ta)) == nil) &&
				(nth(2, nth(2, ta)) == nil)) {
				i0 := xaAirVInstAt(insts, alWrap((ni - 3)))
				i1 := xaAirVInstAt(insts, alWrap((ni - 2)))
				i2 := xaAirVInstAt(insts, alWrap((ni - 1)))
				hv := xaBeWasmGdDst(i0)
				sv := xaBeWasmGdDst(i1)
				c1 := xaBeWasmGdDst(i2)
				a0 := xaAirInstArgs(i0)
				a1 := xaAirInstArgs(i1)
				a2 := xaAirInstArgs(i2)
				brawNm := nth(1, nth(2, ta))
				b104 := alGet(bmap, nth(1, nth(1, ta)))
				braw := alGet(bmap, brawNm)
				j := func() any {
					if ((!(b104 == nil)) &&
						(!(xaAirBlkTerm(b104) == nil)) &&
						alEqual(alStr(xaAirTermOp(xaAirBlkTerm(b104))), "jump")) {
						return nth(1, alHead(xaAirTermArgs(xaAirBlkTerm(b104))))
					} else {
						return nil
					}
				}()
				if (alTruthy(hv) &&
					alTruthy(sv) &&
					alTruthy(c1) &&
					alTruthy(j) &&
					alEqual(xaAirVOpArg1(nth(0, ta)), c1) &&
					(!(alEqual(brawNm, entry))) &&
					alEqual(alGet(inCnt, brawNm), 1) &&
					alEqual(alGet(uc, hv), 2) &&
					alEqual(alGet(uc, sv), 1) &&
					alEqual(alGet(uc, c1), 1) &&
					alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
					(xaListLen(a0) == 3) &&
					alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
					alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, a0)), -5) &&
					alEqual(alStr(xaAirInstOp(i1)), "l.and") &&
					(xaListLen(a1) == 2) &&
					alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a1)), hv) &&
					alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, a1)), 248) &&
					alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
					(xaListLen(a2) == 2) &&
					alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a2)), sv) &&
					alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, a2)), 104) &&
					alTruthy(xaBeWasmDmVeclenArmsP(b104, braw, xaAirVOpArg1(nth(1, a0)), hv, j, uc))) {
					return alCons(xaAirVOpArg1(nth(1, a0)), j)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if (!(hit == nil)) {
			fr := xaBeWasmGdFresh("__wdm_", vt, uc, nid)
			rv := alHead(fr)
			return xaBeWasmDmPass2(
				blks,
				alWrap((bi + 1)),
				nb,
				entry,
				bmap,
				uc,
				inCnt,
				alPut(vt, rv, []any{rv, "val", nil}),
				alTail(fr),
				alCons(xaBeWasmDmMkBlk(
					b,
					xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil),
					rv,
					"rt_b_vec_len",
					[]any{[]any{alSym("var"), alHead(hit)}},
					alTail(hit),
					nil,
					xaAirTermSrc(tm),
				), acc),
			)
		} else {
			return xaBeWasmDmPass2(blks, alWrap((bi + 1)), nb, entry, bmap, uc, inCnt, vt, nid, alCons(b, acc))
		}
	}
}

// Apply compact Wasm32 fast/slow diamond outlining across all functions in `fns`.
func xaBeWasmDietDiamondsFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		blks0 := xaAirFnBlocks(fn)
		nb := xaAirVNblks(blks0)
		return xaBeWasmDietDiamondsFns(
			alTail(fns),
			alCons(func() any {
				if (nb <= 1) {
					return fn
				} else {
					sc0 := xaBeWasmGdScanBlks(blks0, 0, nb, map[any]any{}, map[any]any{})
					dm0 := xaBeWasmDmScanBlks(
						blks0,
						0,
						nb,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
					vt0 := func() any {
						v := xaAirFnValtbl(fn)
						if (v == nil) {
							return map[any]any{}
						} else {
							return v
						}
					}()
					r1 := xaBeWasmDmPass1(
						blks0,
						0,
						nb,
						alHead(sc0),
						alTail(sc0),
						nth(0, dm0),
						nth(3, dm0),
						nth(4, dm0),
						nth(5, dm0),
						nth(6, dm0),
						vt0,
						0,
						nil,
					)
					blks1 := nth(0, r1)
					sc1 := xaBeWasmGdScanBlks(blks1, 0, nb, map[any]any{}, map[any]any{})
					in1 := xaBeWasmGdPredCounts(blks1, 0, nb, map[any]any{})
					entry := xaAirBlkName(xaAirVBlkAt(blks1, 0))
					r2 := xaBeWasmDmPass2(blks1, 0, nb, entry, alHead(sc1), alTail(sc1), in1, nth(1, r1), nth(2, r1), nil)
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						nth(0, r2),
						nth(1, r2),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						xaAirFnAttrs(fn),
					)
				}
			}(), acc),
		)
	}
}

// Merge linear jump chain starting from `head-b` (currently at `cur-b`) into `(cons merged-blk consumed-set)`.
// local
func xaBeWasmGdMergeChain(headB any, curB any, entry any, bmap any, inCnt any, emitted any, consumed any, irev any) any {
	tm := xaAirBlkTerm(curB)
	ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "jump")) { return xaAirTermArgs(tm) }; return nil }()
	tn := func() any {
		if ((xaListLen(ta) == 1) &&
			alEq(alHead(alHead(ta)), alSym("blk-ref")) &&
			(nth(2, alHead(ta)) == nil)) {
			return nth(1, alHead(ta))
		} else {
			return nil
		}
	}()
	tb := func() any {
		if ((!(tn == nil)) &&
			(!(alEqual(tn, entry))) &&
			(!(alEqual(tn, xaAirBlkName(curB)))) &&
			(!(alEqual(tn, xaAirBlkName(headB)))) &&
			(alGet(emitted, tn) == nil) &&
			(alGet(consumed, tn) == nil) &&
			alEqual(alGet(inCnt, tn), 1)) {
			return alGet(bmap, tn)
		} else {
			return nil
		}
	}()
	if ((!(tb == nil)) &&
		(xaAirBlkParams(tb) == nil) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "handler"))))) {
		tis := xaAirBlkInsts(tb)
		irev1 := xaBeWasmGdPrefixRev(tis, 0, xaAirVNinsts(tis), irev)
		return xaBeWasmGdMergeChain(headB, tb, entry, bmap, inCnt, emitted, alPut(consumed, tn, true), irev1)
	} else {
		return alCons(xaAirMkBlk(
			xaAirBlkId(headB),
			xaAirBlkName(headB),
			xaAirBlkParams(headB),
			xaAirListToVec(reverse(irev)),
			tm,
			xaAirBlkAttrs(headB),
		), consumed)
	}
}

// Filter `blks[bi..nb-1]` to reachable non-consumed blocks and merge single-predecessor jump chains.
func xaBeWasmGdPruneMerge(blks any, bi any, nb any, entry any, reach any, bmap any, inCnt any, emitted any, consumed any, acc any) any {
	if (bi >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		if ((alGet(reach, bn) == nil) || (!(alGet(consumed, bn) == nil))) {
			return xaBeWasmGdPruneMerge(
				blks,
				alWrap((bi + 1)),
				nb,
				entry,
				reach,
				bmap,
				inCnt,
				emitted,
				consumed,
				acc,
			)
		} else {
			is := xaAirBlkInsts(b)
			pr := xaBeWasmGdMergeChain(
				b,
				b,
				entry,
				bmap,
				inCnt,
				alPut(emitted, bn, true),
				consumed,
				xaBeWasmGdPrefixRev(is, 0, xaAirVNinsts(is), nil),
			)
			return xaBeWasmGdPruneMerge(
				blks,
				alWrap((bi + 1)),
				nb,
				entry,
				reach,
				bmap,
				inCnt,
				alPut(emitted, bn, true),
				alTail(pr),
				alCons(alHead(pr), acc),
			)
		}
	}
}

// True when no other loop header in `hs` lies strictly inside `(lh, le]`.
func xaBeWasmLhInnermostP(hs any, lh any, le any) any {
	if (hs == nil) {
		return true
	} else if ((alHead(hs) > lh) && (alHead(hs) <= le)) {
		return nil
	} else {
		return xaBeWasmLhInnermostP(alTail(hs), lh, le)
	}
}

// Try to match a fused 2x128-bit `v.load`/`v.store` pair at `(bi, ii)` against loop counter `iv-nm`, updating `cands`.
func xaBeWasmLhMatchVpair(insts any, ii any, n any, bi any, isBody any, ivNm any, defs any, hpm any, invMap any, valtbl any, aff any, sar3 any, vpPos any, cands any) any {
	key := alWrap((alWrap((bi * 4294967296)) + ii))
	if ((alWrap((ii + 1)) >= n) || (vpPos == nil) || (alGet(vpPos, key) == nil)) {
		return nil
	} else {
		ins0 := xaAirVInstAt(insts, ii)
		ins1 := xaAirVInstAt(insts, alWrap((ii + 1)))
		op0 := alStr(xaAirInstOp(ins0))
		op1 := alStr(xaAirInstOp(ins1))
		if (!(alEqual(op0, op1) && (alEqual(op0, "v.load") || alEqual(op0, "v.store")))) {
			return nil
		} else {
			a0 := xaAirInstArgs(ins0)
			a1 := xaAirInstArgs(ins1)
			bop0 := nth(1, a0)
			oop0 := nth(2, a0)
			bop1 := nth(1, a1)
			oop1 := nth(2, a1)
			v128Ok := func() any {
				if alEqual(op0, "v.load") {
					return alAnd(
						xaBeWasmV128TyP(xaAirVDstType(alHead(xaAirInstDsts(ins0)))),
						func() any {
							return xaBeWasmV128TyP(xaAirVDstType(alHead(xaAirInstDsts(ins1))))
						},
					)
				} else {
					return alAnd(
						xaBeWasmV128TyP(xaAirVOpType(nth(3, a0), valtbl)),
						func() any {
							return xaBeWasmV128TyP(xaAirVOpType(nth(3, a1), valtbl))
						},
					)
				}
			}()
			if (!(alTruthy(v128Ok) &&
				alEqual(bop0, bop1) &&
				alEq(xaAirVOpTag(bop0), alSym("var")) &&
				alEq(xaAirVOpTag(oop0), alSym("var")) &&
				alEq(xaAirVOpTag(oop1), alSym("var")))) {
				return nil
			} else {
				bsym := xaAirVOpArg1(bop0)
				bnm := alStr(bsym)
				onm0 := alStr(xaAirVOpArg1(oop0))
				onm1 := alStr(xaAirVOpArg1(oop1))
				m0 := xaBeWasmLhMatchIdx(onm0, 1, 0, ivNm, aff, sar3)
				m1 := xaBeWasmLhMatchIdx(onm1, 1, 0, ivNm, aff, sar3)
				if ((!(m0 == nil)) &&
					(!(m1 == nil)) &&
					(alHead(m0) == alHead(m1)) &&
					(alTail(m1) == (alTail(m0) + 16)) &&
					alTruthy(xaBeWasmLhInvP(bnm, defs, hpm, invMap))) {
					sh := alHead(m0)
					k := alTail(m0)
					e := (k + 32)
					ck := alCat(bnm, alCat(bytesByte(0), alCat("1:", alStr(sh))))
					prev := alGet(cands, ck)
					ent := func() any {
						if (prev == nil) {
							return []any{bsym, 1, sh, k, e, nil, isBody, []any{key}}
						} else {
							return []any{
								bsym,
								1,
								sh,
								func() any { if (k < nth(3, prev)) { return k }; return nth(3, prev) }(),
								func() any { if (e > nth(4, prev)) { return e }; return nth(4, prev) }(),
								nth(5, prev),
								alOr(nth(6, prev), func() any { return isBody }),
								alCons(key, nth(7, prev)),
							}
						}
					}()
					return alPut(cands, ck, ent)
				} else {
					return nil
				}
			}
		}
	}
}

// Collect all eligible `l.loadx`/`l.storex`/32B-`vpair` candidates across blocks `bi..le` for guarded hoisting.
func xaBeWasmLhCollectAllBlks(blks any, bi any, le any, ivNm any, defs any, hpm any, invMap any, valtbl any, aff any, sar3 any, vpPos any, cands any) any {
	if (bi > le) {
		return cands
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		c2 := xaBeWasmLhCollectInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			bi,
			true,
			ivNm,
			defs,
			hpm,
			invMap,
			valtbl,
			aff,
			sar3,
			vpPos,
			cands,
		)
		return xaBeWasmLhCollectAllBlks(
			blks,
			alWrap((bi + 1)),
			le,
			ivNm,
			defs,
			hpm,
			invMap,
			valtbl,
			aff,
			sar3,
			vpPos,
			c2,
		)
	}
}

// Commit valid candidate spans from `cands` into `(list skip vp-skip hoist-list)` for a loop.
func xaBeWasmLhCommitV(cks any, cands any, ivSym any, limOp any, step any, leP any, skip any, vpSkip any, hacc any) any {
	if (cks == nil) {
		return []any{skip, vpSkip, hacc}
	} else {
		e := alGet(cands, alHead(cks))
		lo := nth(3, e)
		hi := nth(4, e)
		if (alTruthy(nth(6, e)) &&
			(lo >= -2147483648) &&
			(hi <= 2147483647) &&
			((hi - lo) <= 4096) &&
			(hi > lo)) {
			return xaBeWasmLhCommitV(
				alTail(cks),
				cands,
				ivSym,
				limOp,
				step,
				leP,
				xaBeWasmLhMarkSkip(nth(5, e), skip),
				xaBeWasmLhMarkSkip(nth(7, e), vpSkip),
				alCons([]any{nth(0, e), ivSym, limOp, nth(1, e), nth(2, e), step, lo, hi, leP}, hacc),
			)
		} else {
			return xaBeWasmLhCommitV(alTail(cks), cands, ivSym, limOp, step, leP, skip, vpSkip, hacc)
		}
	}
}

// Plan Mode 1 (trapping preheader) or Mode 2 (non-trapping guarded fast/slow split) hoisting for one validated loop.
func xaBeWasmLhPlanLoop(blks any, lh any, le any, bodyBi any, bidx any, allHs any, ivSym any, ivNm any, limNorm any, step any, leP any, trapOk any, ninsts any, defs any, hpm any, invMap any, valtbl any, aff any, sar3 any, vpPos any, skip any, vpSkip any, lhoist any, ghoist any) any {
	cm1 := func() any {
		if alTruthy(trapOk) {
			c1 := xaBeWasmLhCollectChain(
				blks,
				bodyBi,
				lh,
				le,
				bidx,
				ivNm,
				defs,
				hpm,
				invMap,
				valtbl,
				aff,
				xaBeWasmLhSar3Zero(mapKeys(sar3), sar3, map[any]any{}),
				vpPos,
				map[any]any{},
			)
			return xaBeWasmLhCommitV(mapKeys(c1), c1, ivSym, limNorm, step, leP, skip, vpSkip, nil)
		} else {
			return nil
		}
	}()
	if ((!(cm1 == nil)) && (!(nth(2, cm1) == nil))) {
		return []any{nth(0, cm1), nth(1, cm1), alPut(lhoist, lh, nth(2, cm1)), ghoist}
	} else if (alTruthy(xaBeWasmLhInnermostP(allHs, lh, le)) && (ninsts <= 80)) {
		c2 := xaBeWasmLhCollectAllBlks(
			blks,
			alWrap((lh + 1)),
			le,
			ivNm,
			defs,
			hpm,
			invMap,
			valtbl,
			aff,
			sar3,
			vpPos,
			map[any]any{},
		)
		cm2 := xaBeWasmLhCommitV(mapKeys(c2), c2, ivSym, limNorm, step, leP, map[any]any{}, map[any]any{}, nil)
		if (nth(2, cm2) == nil) {
			return []any{skip, vpSkip, lhoist, ghoist}
		} else {
			return []any{skip, vpSkip, lhoist, alPut(ghoist, lh, []any{nth(2, cm2), nth(0, cm2), nth(1, cm2)})}
		}
	} else {
		return []any{skip, vpSkip, lhoist, ghoist}
	}
}

// Merge all keys `ks` from map `src` into map `dst` (with value `t`).
func xaBeWasmLhMergeMap(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		return xaBeWasmLhMergeMap(
			alTail(ks),
			src,
			func() any { if (alGet(src, k) == nil) { return dst }; return alPut(dst, k, true) }(),
		)
	}
}

// Emit non-trapping `oob_lo | oob_hi` check for one entry in `hlst` (`tb` holds precomputed `iv_max`).
// local
func xaBeWasmGhoistEmitOneChk(ent any, ivOp any, tb any, fx_2 any, mc any, acc any, firstP any) any {
	baseOp := []any{alSym("var"), nth(0, ent)}
	sc := nth(3, ent)
	sh := nth(4, ent)
	lo := nth(6, ent)
	span := (nth(7, ent) - lo)
	r0 := xaBeWasmOp(baseOp, 126, nil, fx_2, mc, acc)
	r1 := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r0), alHead(r0))
	a1 := func() any {
		__th_1 := xaBeWasmLhoistScale(sc, sh, alHead(r1))
		__th_2 := xaObjWasmOp(124, __th_1)
		__th_3 := xaObjWasmI64Const((lo - 4096), __th_2)
		__th_4 := xaObjWasmOp(124, __th_3)
		return xaBeWasmChkLimitFx(span, fx_2, __th_4)
	}()
	a1b := func() any { if alTruthy(firstP) { return a1 }; return xaObjWasmOp(114, a1) }()
	r2 := xaBeWasmOp(baseOp, 126, nil, fx_2, alTail(r1), a1b)
	a2 := func() any {
		__th_1 := xaObjWasmLocalGet(tb, alHead(r2))
		__th_2 := xaBeWasmLhoistScale(sc, sh, __th_1)
		__th_3 := xaObjWasmOp(124, __th_2)
		__th_4 := xaObjWasmI64Const((lo - 4096), __th_3)
		__th_5 := xaObjWasmOp(124, __th_4)
		__th_6 := xaBeWasmChkLimitFx(span, fx_2, __th_5)
		return xaObjWasmOp(114, __th_6)
	}()
	return alCons(a2, alTail(r2))
}

// Emit OR-ed OOB checks for every hoisted span in `hlst`, leaving `0` iff all spans are in `[4096, g_memlim)`.
// local
func xaBeWasmGhoistEmitChks(hlst any, ivOp any, tb any, fx_2 any, mc any, acc any, firstP any) any {
	if (hlst == nil) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmGhoistEmitOneChk(alHead(hlst), ivOp, tb, fx_2, mc, acc, firstP)
		return xaBeWasmGhoistEmitChks(alTail(hlst), ivOp, tb, fx_2, alTail(r), alHead(r), nil)
	}
}

// Emit non-trapping preheader boolean guard (`i32` 1 = all hoisted spans safe for fast loop, 0 = run slow fallback).
func xaBeWasmGhoistEmitGuard(hlst any, fx_2 any, mc any, acc any) any {
	e0 := alHead(hlst)
	ivOp := []any{alSym("var"), nth(1, e0)}
	limOp := nth(2, e0)
	step := nth(5, e0)
	leP := nth(8, e0)
	isImm := alEq(xaAirVOpTag(limOp), alSym("imm-i"))
	tb := alGet(fx_2, "tb")
	r0 := xaBeWasmOp(ivOp, 126, nil, fx_2, mc, acc)
	r1 := xaBeWasmOp(limOp, 126, nil, fx_2, alTail(r0), alHead(r0))
	a1 := xaObjWasmOp(func() any { if alTruthy(leP) { return 87 }; return 83 }(), alHead(r1))
	r2 := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r1), a1)
	a2 := func() any {
		__th_1 := alHead(r2)
		__th_2 := xaObjWasmI64Const(-34359738368, __th_1)
		__th_3 := xaObjWasmOp(89, __th_2)
		return xaObjWasmOp(113, __th_3)
	}()
	r3 := func() any {
		if alTruthy(isImm) {
			return alCons(a2, alTail(r2))
		} else {
			rl := xaBeWasmOp(limOp, 126, nil, fx_2, alTail(r2), a2)
			return alCons(func() any {
				__th_1 := alHead(rl)
				__th_2 := xaObjWasmI64Const(34359738368, __th_1)
				__th_3 := xaObjWasmOp(87, __th_2)
				return xaObjWasmOp(113, __th_3)
			}(), alTail(rl))
		}
	}()
	aIf := xaObjWasmIf(127, alHead(r3))
	rmx := xaBeWasmLhoistPushIvmax(ivOp, limOp, step, leP, fx_2, alTail(r3), aIf)
	amx := xaObjWasmLocalSet(tb, alHead(rmx))
	rc := xaBeWasmGhoistEmitChks(hlst, ivOp, tb, fx_2, alTail(rmx), amx, true)
	aEnd := func() any {
		__th_1 := alHead(rc)
		__th_2 := xaObjWasmOp(69, __th_1)
		__th_3 := xaObjWasmElse(__th_2)
		__th_4 := xaObjWasmI32Const(0, __th_3)
		return xaObjWasmEnd(__th_4)
	}()
	return alCons(aEnd, alTail(rc))
}

// Emit blocks `cur..end-bi` inside an already-opened innermost `(loop 64)`, preserving `lstack` and `inlif`.
// local
func xaBeWasmScfgEmitRange(blks any, cur any, hdrBi any, endBi any, nlbl any, inlif any, iskip any, lstack any, fx_2 any, mc any, acc any) any {
	if (cur > endBi) {
		return []any{lstack, acc, mc}
	} else if (!(alGet(iskip, cur) == nil)) {
		return xaBeWasmScfgEmitRange(
			blks,
			alWrap((cur + 1)),
			hdrBi,
			endBi,
			nlbl,
			inlif,
			iskip,
			lstack,
			fx_2,
			mc,
			acc,
		)
	} else {
		closeB := ((cur > hdrBi) &&
			pairp(lstack) &&
			alEq(alHead(alHead(lstack)), alSym("blk")) &&
			(alTail(alHead(lstack)) == cur))
		_chk := func() any { if ((cur > hdrBi) && (!(alGet(nlbl, cur) == nil)) && (!alTruthy(closeB))) { return func() any { panic("xa-be-wasm: misaligned structured block label in guarded loop") }() }; return true }()
		ls1 := func() any { if alTruthy(closeB) { return alTail(lstack) }; return lstack }()
		a1 := func() any { if alTruthy(closeB) { return xaObjWasmEnd(acc) }; return acc }()
		fx1 := alPut(alPut(fx_2, "lstack", ls1), "cur-bi", cur)
		il := alGet(inlif, cur)
		r := func() any { if (il == nil) { return xaBeWasmEmitBlk(xaAirVBlkAt(blks, cur), cur, fx1, mc, a1) }; return xaBeWasmScfgEmitInlif(blks, cur, il, fx1, mc, a1) }()
		return xaBeWasmScfgEmitRange(
			blks,
			alWrap((cur + 1)),
			hdrBi,
			endBi,
			nlbl,
			inlif,
			iskip,
			ls1,
			fx_2,
			alTail(r),
			alHead(r),
		)
	}
}

// Emit one innermost `(loop 64 ... end)` for `bi..le` with label stack `ls-base` and function context `fx`.
// Map `iv-nm` and all zero-offset affine copy aliases of `iv-nm` in `aff` to `tiv32` in `bm`.
// local
func xaBeWasmHoistIvAliases(ks any, aff any, ivNm any, tiv32 any, bm any) any {
	if (ks == nil) {
		return bm
	} else {
		k := alHead(ks)
		ap := alGet(aff, k)
		return xaBeWasmHoistIvAliases(
			alTail(ks),
			aff,
			ivNm,
			tiv32,
			func() any { if ((!(ap == nil)) && alEqual(alHead(ap), ivNm) && (alTail(ap) == 0)) { return alPut(bm, k, tiv32) }; return bm }(),
		)
	}
}

// Hoist up to 2 unique loop-invariant base pointers from `hlst` into `tb32a`/`tb32b` before entering a fast loop.
// local
func xaBeWasmHoistB32Bases(hlst any, slots any, bm any, fx_2 any, mc any, acc any) any {
	if ((hlst == nil) || (slots == nil)) {
		return []any{bm, acc, mc}
	} else {
		bsym := nth(0, alHead(hlst))
		bnm := alStr(bsym)
		if (!(alGet(bm, bnm) == nil)) {
			return xaBeWasmHoistB32Bases(alTail(hlst), slots, bm, fx_2, mc, acc)
		} else {
			r := xaBeWasmOp([]any{alSym("var"), bsym}, 126, nil, fx_2, mc, acc)
			a1 := xaObjWasmLocalSet(alHead(slots), xaObjWasmOp(167, alHead(r)))
			return xaBeWasmHoistB32Bases(
				alTail(hlst),
				alTail(slots),
				alPut(bm, bnm, alHead(slots)),
				fx_2,
				alTail(r),
				a1,
			)
		}
	}
}

// local
func xaBeWasmScfgEmitInnerLoop(blks any, bi any, le any, nlbl any, stgts any, inlif any, iskip any, lsBase any, fx_2 any, mc any, acc any, ivSym any) any {
	ls2 := alCons(alCons(alSym("loop"), bi), lsBase)
	a2 := xaObjWasmLoop(64, acc)
	ivR := func() any {
		if ((!(ivSym == nil)) && (!(alGet(fx_2, "tiv32") == nil))) {
			r := xaBeWasmOp([]any{alSym("var"), ivSym}, 126, nil, fx_2, mc, a2)
			return alCons(xaObjWasmLocalSet(alGet(fx_2, "tiv32"), xaObjWasmOp(167, alHead(r))), alTail(r))
		} else {
			return alCons(a2, mc)
		}
	}()
	opn := xaBeWasmScfgOpenBlks(alGet(stgts, bi), ls2, alHead(ivR))
	rr := xaBeWasmScfgEmitRange(
		blks,
		bi,
		bi,
		le,
		nlbl,
		inlif,
		iskip,
		alHead(opn),
		fx_2,
		alTail(ivR),
		alTail(opn),
	)
	lsEnd := nth(0, rr)
	if (pairp(lsEnd) && alEq(alHead(alHead(lsEnd)), alSym("loop")) && (alTail(alHead(lsEnd)) == bi)) {
		return alCons(xaObjWasmEnd(nth(1, rr)), nth(2, rr))
	} else {
		panic("xa-be-wasm: misaligned inner loop close in guarded split")
	}
}

// Emit a Mode 2 non-trapping guarded fast/slow loop split for innermost loop `bi..le` and close any outer loops at `le`.
func xaBeWasmScfgEmitGuardedLoop(blks any, bi any, le any, lend any, nlbl any, stgts any, inlif any, iskip any, gh any, ls1 any, fx_2 any, mc any, acc any) any {
	hlst := nth(0, gh)
	fskip := nth(1, gh)
	fvp := nth(2, gh)
	gr := xaBeWasmGhoistEmitGuard(hlst, fx_2, mc, acc)
	lsIf := alCons(alCons(alSym("guard"), bi), ls1)
	aIf := xaObjWasmIf(64, alHead(gr))
	sk0 := func() any {
		s := alGet(fx_2, "mchk-skip")
		if (s == nil) {
			return map[any]any{}
		} else {
			return s
		}
	}()
	skFast := xaBeWasmLhMergeMap(mapKeys(fskip), fskip, sk0)
	vp0 := func() any {
		sp := alGet(fx_2, "mchk-span")
		v := func() any { if (sp == nil) { return nil }; return alGet(sp, "vp-skip") }()
		if (v == nil) {
			return map[any]any{}
		} else {
			return v
		}
	}()
	vpFast := xaBeWasmLhMergeMap(mapKeys(fvp), fvp, vp0)
	canB32 := ((alGet(fx_2, "b32-map") == nil) && (!(alGet(fx_2, "tb32a") == nil)) && pairp(hlst))
	hb := func() any {
		if alTruthy(canB32) {
			return xaBeWasmHoistB32Bases(
				hlst,
				[]any{alGet(fx_2, "tb32a"), alGet(fx_2, "tb32b")},
				map[any]any{},
				fx_2,
				alTail(gr),
				aIf,
			)
		} else {
			return []any{nil, aIf, alTail(gr)}
		}
	}()
	ivSym := func() any { if alTruthy(canB32) { return nth(1, alHead(hlst)) }; return nil }()
	aff0 := func() any {
		sp := alGet(fx_2, "mchk-span")
		if (sp == nil) {
			return nil
		} else {
			return alGet(sp, "aff")
		}
	}()
	bm1 := func() any {
		if (alTruthy(canB32) && (!(ivSym == nil)) && (!(alGet(fx_2, "tiv32") == nil))) {
			bm0 := alPut(nth(0, hb), alStr(ivSym), alGet(fx_2, "tiv32"))
			if (aff0 == nil) {
				return bm0
			} else {
				return xaBeWasmHoistIvAliases(mapKeys(aff0), aff0, alStr(ivSym), alGet(fx_2, "tiv32"), bm0)
			}
		} else {
			return nth(0, hb)
		}
	}()
	fxFast0 := alPut(alPut(fx_2, "mchk-skip", skFast), "vp-skip", vpFast)
	fxFast := func() any { if (!(bm1 == nil)) { return alPut(fxFast0, "b32-map", bm1) }; return fxFast0 }()
	simdM := func() any {
		if (alTruthy(canB32) &&
			(!(alTruthy(xaBeWasmO(mc, "no-simd")))) &&
			(!(alTruthy(xaBeWasmO(mc, "compact"))))) {
			return xaBeWasmF64x2MatchDist(blks, bi, le, ivSym, bm1, fxFast)
		} else {
			return nil
		}
	}()
	preR := func() any { if (simdM == nil) { return alCons(nth(1, hb), nth(2, hb)) }; return xaBeWasmEmitF64x2DistPreloop(simdM, fxFast, nth(2, hb), nth(1, hb)) }()
	rf := xaBeWasmScfgEmitInnerLoop(
		blks,
		bi,
		le,
		nlbl,
		stgts,
		inlif,
		iskip,
		lsIf,
		fxFast,
		alTail(preR),
		alHead(preR),
		ivSym,
	)
	rs := xaBeWasmScfgEmitInnerLoop(
		blks,
		bi,
		le,
		nlbl,
		stgts,
		inlif,
		iskip,
		lsIf,
		fx_2,
		alTail(rf),
		xaObjWasmElse(alHead(rf)),
		nil,
	)
	aEnd := xaObjWasmEnd(alHead(rs))
	cl := xaBeWasmScfgCloseLoops(le, lend, ls1, aEnd)
	return []any{alHead(cl), alTail(cl), alTail(rs)}
}

// Compile one AIR-L fixture function with `mc` and type index `ti`, returning `(list ti locals body)`.
// local
func xaBeWasmAirlFxFn(fn any, ti any, mc any) any {
	fx_2 := xaBeWasmMkFx(fn, nil, nil, nil, mc)
	r := xaBeWasmEmitBody(fn, fx_2, mc)
	pv := xaBeWasmParamVts(xaAirFnParams(fn), nil)
	rv := xaBeWasmResVts(xaAirFnRets(fn))
	pp := xaObjWasmPpBody(reverse(alHead(r)), xaListLen(pv), reverse(alGet(fx_2, "ltypes")), rv, 0)
	rm := alPut(alPut(map[any]any{}, 0, 0), 1, 1)
	return []any{ti, nth(2, pp), xaObjWasmPpFix(nth(0, pp), rm, nth(3, pp), nil)}
}

// Compile all AIR-L fixture functions `fs` starting at type `ti` / func `fi`, collecting types, bodies, exports, names.
// local
func xaBeWasmAirlFxLoop(fs any, ti any, fi any, mc any, tys any, fns any, exps any, nms any) any {
	if (fs == nil) {
		return []any{reverse(tys), reverse(fns), reverse(exps), reverse(nms)}
	} else {
		fn := alHead(fs)
		nm := alStr(xaAirFnName(fn))
		pv := xaBeWasmParamVts(xaAirFnParams(fn), nil)
		rv := xaBeWasmResVts(xaAirFnRets(fn))
		return xaBeWasmAirlFxLoop(
			alTail(fs),
			alWrap((ti + 1)),
			alWrap((fi + 1)),
			mc,
			alCons([]any{pv, rv}, tys),
			alCons(xaBeWasmAirlFxFn(fn, ti, mc), fns),
			alCons([]any{nm, 0, fi}, exps),
			alCons(nm, nms),
		)
	}
}

// CLI entry (`--call xa-be-wasm-airl-fixture-cli -- IN.air OUT.wasm`) lowering an AIR-L module to a runnable `.wasm`.
// !caps: (!io !fs)
func xaBeWasmAirlFixtureCli() any {
	av := xaObjCliAfterDd(sysArgv())
	pr := xaAirParseStr(readFile(nth(0, av)))
	m := func() any { if alTruthy(xaAirErrP(pr)) { return func() any { panic(alTail(pr)) }() }; return alTail(pr) }()
	chk := xaAirVerifyModOpts(m, true)
	fs := func() any { if alTruthy(alHead(chk)) { return xaAirModFuncs(m) }; return func() any { panic(xaAirDrvJoinErrs(nth(1, chk), "")) }() }()
	infos := alPut(alPut(map[any]any{}, "rt_wasm_oob_trap", []any{0}), "rt_div_zero", []any{1})
	mc := alPut(alPut(alPut(map[any]any{}, "nogc", map[any]any{}), "fns", infos), "wo", map[any]any{})
	r := xaBeWasmAirlFxLoop(
		fs,
		1,
		2,
		mc,
		[]any{[]any{nil, nil}},
		nil,
		[]any{[]any{"memory", 2, 0}},
		[]any{"host:div0", "host:trap"},
	)
	bytes := xaObjWasmEmit(
		[]any{
			alCons(alSym("types"), nth(0, r)),
			alCons(alSym("imports"), []any{[]any{"host", "trap", 0}, []any{"host", "div0", 0}}),
			alCons(alSym("funcs"), nth(1, r)),
			alCons(alSym("memory"), []any{2, 2}),
			alCons(alSym("globals"), xaBeWasmGlobals(126976, 0, 0, map[any]any{})),
			alCons(alSym("exports"), nth(2, r)),
			alCons(alSym("names"), nth(3, r)),
		},
	)
	xaObjWriteFile(nth(1, av), bytes)
	return 0
}

// Return the shadow-stack slot index of SSA destination `name` when slot-resident, or nil.
func xaBeWasmSlotOf(name any, fx_2 any) any {
	srm := alGet(fx_2, "slot-res")
	if (srm == nil) {
		return nil
	} else {
		return alGet(srm, name)
	}
}

// Pre-push `local.get $tsb` ahead of a single-value producer targeting slot-resident slot `sk` (omitted for `__wasm_w<k>`).
func xaBeWasmSlotPre(sk any, fx_2 any, acc any) any {
	if ((sk == nil) || (!(xaBeWasmWslotId(sk, fx_2) == nil))) {
		return acc
	} else {
		return xaObjWasmLocalGet(alGet(fx_2, "tsb"), acc)
	}
}

// Store the top-of-stack value (valtype `from`) directly into slot `sk` (`__wasm_w<k>` or pre-pushed `$tsb`) or its local.
func xaBeWasmSetPre(name any, sk any, from any, fx_2 any, acc any) any {
	if (!(sk == nil)) {
		wf := xaBeWasmWslotId(sk, fx_2)
		a1 := xaBeWasmConv(from, 126, acc)
		if (!(wf == nil)) {
			return xaObjWasmCall(wf, a1)
		} else {
			return xaObjWasmMem(55, 3, alWrap((8 * sk)), a1)
		}
	} else {
		return xaObjWasmLocalSet(xaBeWasmLoc(name, fx_2), xaBeWasmConv(from, xaBeWasmLvt(name, fx_2), acc))
	}
}

// Store i64 value already held in Wasm local `src-loc` into destination `name` (direct slot store when slot-resident).
func xaBeWasmSetFromLocal(name any, srcLoc any, fx_2 any, acc any) any {
	sk := xaBeWasmSlotOf(name, fx_2)
	wf := xaBeWasmWslotId(sk, fx_2)
	if (!(wf == nil)) {
		return xaObjWasmCall(wf, xaObjWasmLocalGet(srcLoc, acc))
	} else if (!(sk == nil)) {
		return xaObjWasmMem(
			55,
			3,
			alWrap((8 * sk)),
			xaObjWasmLocalGet(srcLoc, xaObjWasmLocalGet(alGet(fx_2, "tsb"), acc)),
		)
	} else {
		return xaObjWasmLocalSet(
			xaBeWasmLoc(name, fx_2),
			xaBeWasmConv(126, xaBeWasmLvt(name, fx_2), xaObjWasmLocalGet(srcLoc, acc)),
		)
	}
}

// Build set map `param-name -> t` of edge destination parameters.
// local
func xaBeWasmEdgePset(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeWasmEdgePset(alTail(ps), alPut(m, alHead(ps), true))
	}
}

// Tail-recursively check whether operand worklist `ops` (unfolding treed defs) references any variable name in `pset`.
// local
func xaBeWasmEdgeUsesAnyP(ops any, pset any, fx_2 any) any {
	if (ops == nil) {
		return nil
	} else {
		op := alHead(ops)
		if alEq(xaAirVOpTag(op), alSym("var")) {
			nm := xaAirVOpArg1(op)
			if (!(alGet(pset, nm) == nil)) {
				return true
			} else {
				tr := xaBeWasmTreeOf(nm, fx_2)
				return xaBeWasmEdgeUsesAnyP(
					func() any { if (tr == nil) { return alTail(ops) }; return xaAppendFast(xaAirInstArgs(tr), alTail(ops)) }(),
					pset,
					fx_2,
				)
			}
		} else {
			return xaBeWasmEdgeUsesAnyP(alTail(ops), pset, fx_2)
		}
	}
}

// Emit a conflict-free multi-parameter edge sequentially, pre-pushing `$tsb` for every slot-resident target.
// local
func xaBeWasmEdgeSeq(eargs any, params any, fx_2 any, mc any, acc any) any {
	if ((eargs == nil) || (params == nil)) {
		return alCons(acc, mc)
	} else {
		nm := alHead(params)
		sk := xaBeWasmSlotOf(nm, fx_2)
		vt := func() any { if (sk == nil) { return xaBeWasmLvt(nm, fx_2) }; return 126 }()
		r := xaBeWasmOp(alHead(eargs), vt, nil, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
		return xaBeWasmEdgeSeq(
			alTail(eargs),
			alTail(params),
			fx_2,
			alTail(r),
			xaBeWasmSetPre(nm, sk, vt, fx_2, alHead(r)),
		)
	}
}

// Emit edge copy for `(eargs, params)`: drops trivial self-moves, peels conflict-free sequential stores, stack-copies cycles.
func xaBeWasmEdgeCopyOpt(eargs any, params any, fx_2 any, mc any, acc any) any {
	if ((params == nil) && (eargs == nil)) {
		return alCons(acc, mc)
	} else if (!(xaListLen(eargs) == xaListLen(params))) {
		r := xaBeWasmEdgePush(eargs, params, fx_2, mc, acc)
		return alCons(xaBeWasmEdgePop(reverse(params), fx_2, alHead(r)), alTail(r))
	} else {
		return xaBeWasmEdgeCopyTopo(eargs, params, fx_2, mc, acc)
	}
}

// Peek next non-`dbg` item in forward post-coloring stream `xs`, returning `(cons rest-from-item dbg-rev)` or nil.
// local
func xaBeWasmPcpNext(xs any, drev any) any {
	if (xs == nil) {
		return nil
	} else if (pairp(alHead(xs)) && alEq(alHead(alHead(xs)), alSym("dbg"))) {
		return xaBeWasmPcpNext(alTail(xs), alCons(alHead(xs), drev))
	} else {
		return alCons(xs, drev)
	}
}

// Prepend reversed debug markers `drev` onto reversed output accumulator `acc`.
// local
func xaBeWasmPcpEmitDbg(drev any, acc any) any {
	if (drev == nil) {
		return acc
	} else {
		return xaBeWasmPcpEmitDbg(alTail(drev), alCons(alHead(drev), acc))
	}
}

// Match post-coloring `if 64; end` -> `drop` or `if 64; br L; end` -> `br_if (L - 1)` / `drop`, preserving `(dbg src)`.
// local
func xaBeWasmPcpIf(rest any, acc any) any {
	if (!(pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 64))) {
		return nil
	} else {
		nx1 := xaBeWasmPcpNext(alTail(rest), nil)
		if (nx1 == nil) {
			return nil
		} else {
			y := alHead(alHead(nx1))
			yr := alTail(alHead(nx1))
			d1 := alTail(nx1)
			if ((!pairp(y)) && (y == 11)) {
				return alCons(yr, xaBeWasmPcpEmitDbg(reverse(d1), alCons(26, acc)))
			} else if ((!pairp(y)) && (y == 12)) {
				ul := xaObjWasmPpUleb(yr, 0, 1)
				lvl := alHead(ul)
				nx2 := xaBeWasmPcpNext(alTail(ul), d1)
				if ((!(nx2 == nil)) && (!pairp(alHead(alHead(nx2)))) && (alHead(alHead(nx2)) == 11)) {
					a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), acc)
					return alCons(alTail(alHead(nx2)), func() any { if (lvl == 0) { return alCons(26, a1) }; return xaObjWasmBrIf(alWrap((lvl - 1)), a1) }())
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Instruction-aligned forward pass over post-coloring `(loc/call/dbg/byte)` stream eliding self-moves and dead `if`s.
// local
func xaBeWasmPcpPass(xs any, acc any, changed any) any {
	if (xs == nil) {
		return alCons(acc, changed)
	} else {
		x := alHead(xs)
		if pairp(x) {
			if alEq(alHead(x), alSym("loc")) {
				op := nth(1, x)
				v := nth(2, x)
				nx := xaBeWasmPcpNext(alTail(xs), nil)
				y := func() any { if (nx == nil) { return nil }; return alHead(alHead(nx)) }()
				yr := func() any { if (nx == nil) { return nil }; return alTail(alHead(nx)) }()
				dr := func() any { if (nx == nil) { return nil }; return alTail(nx) }()
				if ((op == 32) &&
					pairp(y) &&
					alEq(alHead(y), alSym("loc")) &&
					(nth(1, y) == 33) &&
					(nth(2, y) == v)) {
					return xaBeWasmPcpPass(yr, xaBeWasmPcpEmitDbg(reverse(dr), acc), true)
				} else if ((op == 32) &&
					pairp(y) &&
					alEq(alHead(y), alSym("loc")) &&
					(nth(1, y) == 34) &&
					(nth(2, y) == v)) {
					return xaBeWasmPcpPass(yr, xaBeWasmPcpEmitDbg(reverse(dr), alCons(x, acc)), true)
				} else if ((op == 32) && (!pairp(y)) && numberp(y) && (y == 26)) {
					return xaBeWasmPcpPass(yr, xaBeWasmPcpEmitDbg(reverse(dr), acc), true)
				} else if ((op == 33) &&
					pairp(y) &&
					alEq(alHead(y), alSym("loc")) &&
					(nth(1, y) == 32) &&
					(nth(2, y) == v)) {
					return xaBeWasmPcpPass(
						yr,
						alCons([]any{alSym("loc"), 34, v}, xaBeWasmPcpEmitDbg(reverse(dr), acc)),
						true,
					)
				} else if ((op == 34) && (!pairp(y)) && numberp(y) && (y == 26)) {
					return xaBeWasmPcpPass(
						yr,
						xaBeWasmPcpEmitDbg(reverse(dr), alCons([]any{alSym("loc"), 33, v}, acc)),
						true,
					)
				} else {
					return xaBeWasmPcpPass(alTail(xs), alCons(x, acc), changed)
				}
			} else {
				return xaBeWasmPcpPass(alTail(xs), alCons(x, acc), changed)
			}
		} else if (x == 4) {
			m := xaBeWasmPcpIf(alTail(xs), acc)
			if (!(m == nil)) {
				return xaBeWasmPcpPass(alHead(m), alTail(m), true)
			} else {
				cp := xaObjWasmPpCopyImm(x, alTail(xs), alCons(x, acc))
				return xaBeWasmPcpPass(alHead(cp), alTail(cp), changed)
			}
		} else {
			cp := xaObjWasmPpCopyImm(x, alTail(xs), alCons(x, acc))
			return xaBeWasmPcpPass(alHead(cp), alTail(cp), changed)
		}
	}
}

// Fixpoint driver for post-coloring local and `if` peepholes (bounded by `fuel` passes).
// local
func xaBeWasmPcpFix(crev any, fuel any) any {
	if (fuel <= 0) {
		return crev
	} else {
		r := xaBeWasmPcpPass(reverse(crev), nil, nil)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaBeWasmPcpFix(alHead(r), alWrap((fuel - 1)))
		}
	}
}

// Run post-coloring local and `if` peepholes to fixpoint on reversed `pp-body-rw` stream `crev`, preserving `(dbg src)`.
func xaBeWasmPostColorPeep(crev any) any {
	return xaBeWasmPcpFix(crev, 16)
}

// Decode signed LEB128 integer from forward byte stream `xs`, returning `(val . rest)`.
func xaBeWasmPeepSleb(xs any, v any, sh any) any {
	if ((xs == nil) || pairp(alHead(xs))) {
		return alCons(0, xs)
	} else {
		b := alHead(xs)
		v1 := (v + ((b & 127) * sh))
		sh1 := (sh * 128)
		if ((b & 128) == 0) {
			return alCons(func() any { if (!((b & 64) == 0)) { return (v1 - sh1) }; return v1 }(), alTail(xs))
		} else {
			return xaBeWasmPeepSleb(alTail(xs), v1, sh1)
		}
	}
}

// Match `i64.const C` (1 <= C <= 0xffffffff) + `i64.and` + `i64.const 0` + `i64.ne` + `(br_if|if)` -> 32-bit masked test.
func xaBeWasmPeepI64andNe0(rest any, acc any) any {
	sr := xaBeWasmPeepSleb(rest, 0, 1)
	c := alHead(sr)
	if ((c < 1) || (c > 4294967295)) {
		return nil
	} else {
		sk1 := xaObjWasmPpSkipDbg(alTail(sr), acc)
		r1 := alHead(sk1)
		if (!(pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 131))) {
			return nil
		} else {
			sk2 := xaObjWasmPpSkipDbg(alTail(r1), alTail(sk1))
			r2 := alHead(sk2)
			if (!(pairp(r2) &&
				(!pairp(alHead(r2))) &&
				(alHead(r2) == 66) &&
				pairp(alTail(r2)) &&
				(!pairp(alHead(alTail(r2)))) &&
				(alHead(alTail(r2)) == 0))) {
				return nil
			} else {
				sk3 := xaObjWasmPpSkipDbg(alTail(alTail(r2)), alTail(sk2))
				r3 := alHead(sk3)
				if (!(pairp(r3) && (!pairp(alHead(r3))) && (alHead(r3) == 82))) {
					return nil
				} else {
					sk4 := xaObjWasmPpSkipDbg(alTail(r3), alTail(sk3))
					r4 := alHead(sk4)
					if (pairp(r4) && (!pairp(alHead(r4))) && ((alHead(r4) == 13) || (alHead(r4) == 4))) {
						return alCons(r4, alCons(113, xaObjWasmI32Const(c, alCons(167, alTail(sk4)))))
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Match `i64.extend_i32_{s,u}` followed by `i64.eqz`, `i64.const 0; i64.eq`, or `i64.const 0; i64.ne; (br_if|if)`.
func xaBeWasmPeepExtZ(rest any, acc any) any {
	sk1 := xaObjWasmPpSkipDbg(rest, acc)
	r1 := alHead(sk1)
	if (!(pairp(r1) && (!pairp(alHead(r1))))) {
		return nil
	} else if (alHead(r1) == 167) {
		return alCons(alTail(r1), alCons(nil, alTail(sk1)))
	} else if (alHead(r1) == 80) {
		return alCons(alTail(r1), alCons(alSym("eqz"), alCons(69, alTail(sk1))))
	} else if ((alHead(r1) == 66) &&
		pairp(alTail(r1)) &&
		(!pairp(alHead(alTail(r1)))) &&
		(alHead(alTail(r1)) == 0)) {
		sk2 := xaObjWasmPpSkipDbg(alTail(alTail(r1)), alTail(sk1))
		r2 := alHead(sk2)
		if (!(pairp(r2) && (!pairp(alHead(r2))))) {
			return nil
		} else if (alHead(r2) == 81) {
			return alCons(alTail(r2), alCons(alSym("eqz"), alCons(69, alTail(sk2))))
		} else if (alHead(r2) == 82) {
			sk3 := xaObjWasmPpSkipDbg(alTail(r2), alTail(sk2))
			r3 := alHead(sk3)
			if (pairp(r3) && (!pairp(alHead(r3))) && ((alHead(r3) == 13) || (alHead(r3) == 4))) {
				return alCons(r3, alCons(nil, alTail(sk3)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Match `if 64; br L; end` -> splice `br_if 0` back onto input when `L == 1` (enabling `brif0-br` fusion),
// else `br_if (L - 1)` when `L >= 2` or `drop` when `L == 0`, preserving `(dbg src)` markers.
func xaBeWasmPeepIfBr(rest any, prevOp any, acc any) any {
	if (!(pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 64))) {
		return nil
	} else {
		sk1 := xaObjWasmPpSkipDbg(alTail(rest), acc)
		r1 := alHead(sk1)
		if (!(pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 12))) {
			return nil
		} else {
			ul := xaObjWasmPpUleb(alTail(r1), 0, 1)
			lvl := alHead(ul)
			sk2 := xaObjWasmPpSkipDbg(alTail(ul), alTail(sk1))
			r2 := alHead(sk2)
			if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 11)) {
				if (lvl == 0) {
					return []any{alTail(r2), nil, alCons(26, alTail(sk2))}
				} else if (lvl == 1) {
					return []any{alCons(13, alCons(0, alTail(r2))), prevOp, alTail(sk2)}
				} else {
					return []any{alTail(r2), nil, xaObjWasmBrIf(alWrap((lvl - 1)), alTail(sk2))}
				}
			} else {
				return nil
			}
		}
	}
}

// Pop one known byte from reversed `acc` across any trailing `(dbg src)` markers, re-pushing `repl` (list of bytes) + dbgs.
// local
func xaBeWasmPeepPop1Repl(acc any, n any, repl any, dbgs any) any {
	if (acc == nil) {
		return nil
	} else if (pairp(alHead(acc)) && alEq(alHead(alHead(acc)), alSym("dbg"))) {
		return xaBeWasmPeepPop1Repl(alTail(acc), n, repl, alCons(alHead(acc), dbgs))
	} else if (n > 1) {
		return xaBeWasmPeepPop1Repl(alTail(acc), alWrap((n - 1)), repl, dbgs)
	} else {
		return xaBeWasmPcpEmitDbg(dbgs, xaBeWasmPcpEmitDbg(repl, alTail(acc)))
	}
}

// Invert preceding `i32.eqz`, comparison, or `i64.const 0; i64.ne` on `br_if 0; br L; end` inside `block 64`.
func xaBeWasmPeepBrif0Br(rest any, cstk any, prevOp any, acc any) any {
	if (!(pairp(cstk) &&
		(alHead(cstk) == 0) &&
		pairp(rest) &&
		(!pairp(alHead(rest))) &&
		(alHead(rest) == 0))) {
		return nil
	} else {
		sk1 := xaObjWasmPpSkipDbg(alTail(rest), nil)
		r1 := alHead(sk1)
		if (!(pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 12))) {
			return nil
		} else {
			ul := xaObjWasmPpUleb(alTail(r1), 0, 1)
			lvl := alHead(ul)
			sk2 := xaObjWasmPpSkipDbg(alTail(ul), alTail(sk1))
			r2 := alHead(sk2)
			if (!(pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 11))) {
				return nil
			} else if (lvl == 0) {
				return alCons(r2, xaBeWasmPcpEmitDbg(reverse(alTail(sk2)), alCons(26, acc)))
			} else if alEq(prevOp, alSym("eqz")) {
				a1 := xaBeWasmPeepPop1Repl(acc, 1, nil, nil)
				return alCons(r2, xaObjWasmBrIf(lvl, xaBeWasmPcpEmitDbg(reverse(alTail(sk2)), a1)))
			} else if (pairp(prevOp) && alEq(alHead(prevOp), alSym("inv"))) {
				inv := xaObjWasmPpInvCmp(alTail(prevOp))
				a1 := xaBeWasmPeepPop1Repl(acc, 1, []any{inv}, nil)
				return alCons(r2, xaObjWasmBrIf(lvl, xaBeWasmPcpEmitDbg(reverse(alTail(sk2)), a1)))
			} else if alEq(prevOp, alSym("i64ne0")) {
				a1 := xaBeWasmPeepPop1Repl(acc, 3, []any{80}, nil)
				return alCons(r2, xaObjWasmBrIf(lvl, xaBeWasmPcpEmitDbg(reverse(alTail(sk2)), a1)))
			} else {
				return nil
			}
		}
	}
}

// Mark frame at depth `d` on open-frame stack `stk` (`(kind . id)`) as targeted in `used`.
// local
func xaBeWasmDblkMark(stk any, d any, used any) any {
	if (stk == nil) {
		return used
	} else if (d <= 0) {
		return alPut(used, alTail(alHead(stk)), true)
	} else {
		return xaBeWasmDblkMark(alTail(stk), alWrap((d - 1)), used)
	}
}

// Mark all `rem` target depths of a `br_table` in `xs` onto `used`.
// local
func xaBeWasmDblkMarkBrt(xs any, rem any, stk any, used any) any {
	if (rem <= 0) {
		return alCons(xs, used)
	} else {
		r := xaObjWasmPpUleb(xs, 0, 1)
		return xaBeWasmDblkMarkBrt(alTail(r), alWrap((rem - 1)), stk, xaBeWasmDblkMark(stk, alHead(r), used))
	}
}

// Scan forward body `xs` recording every `block 64` id targeted by any branch; returns `(has-try . used-map)`.
// local
func xaBeWasmDblkScan(xs any, stk any, nid any, used any) any {
	if (xs == nil) {
		return alCons(nil, used)
	} else if pairp(alHead(xs)) {
		return xaBeWasmDblkScan(alTail(xs), stk, nid, used)
	} else {
		op := alHead(xs)
		if ((op == 6) || (op == 24)) {
			return alCons(true, used)
		} else if (op == 2) {
			bt := alHead(alTail(xs))
			kind := func() any { if (bt == 64) { return 0 }; return 1 }()
			return xaBeWasmDblkScan(alTail(alTail(xs)), alCons(alCons(kind, nid), stk), alWrap((nid + 1)), used)
		} else if ((op == 3) || (op == 4)) {
			return xaBeWasmDblkScan(alTail(alTail(xs)), alCons(alCons(1, nid), stk), alWrap((nid + 1)), used)
		} else if (op == 11) {
			return xaBeWasmDblkScan(
				alTail(xs),
				func() any { if pairp(stk) { return alTail(stk) }; return nil }(),
				nid,
				used,
			)
		} else if ((op == 12) || (op == 13)) {
			r := xaObjWasmPpUleb(alTail(xs), 0, 1)
			return xaBeWasmDblkScan(alTail(r), stk, nid, xaBeWasmDblkMark(stk, alHead(r), used))
		} else if (op == 14) {
			r0 := xaObjWasmPpUleb(alTail(xs), 0, 1)
			r1 := xaBeWasmDblkMarkBrt(alTail(r0), alWrap((alHead(r0) + 1)), stk, used)
			return xaBeWasmDblkScan(alHead(r1), stk, nid, alTail(r1))
		} else {
			cp := xaObjWasmPpCopyImm(op, alTail(xs), nil)
			return xaBeWasmDblkScan(alHead(cp), stk, nid, used)
		}
	}
}

// Count how many kept frames sit strictly above depth `d` on kept-flag stack `kstk`.
// local
func xaBeWasmDblkDepth(kstk any, d any, n any) any {
	if (d <= 0) {
		return n
	} else if (kstk == nil) {
		return alWrap((n + d))
	} else {
		return xaBeWasmDblkDepth(
			alTail(kstk),
			alWrap((d - 1)),
			func() any { if alTruthy(alHead(kstk)) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Remap `rem` target depths of a `br_table` through `kstk`.
// local
func xaBeWasmDblkRwBrt(xs any, rem any, kstk any, acc any) any {
	if (rem <= 0) {
		return alCons(xs, acc)
	} else {
		r := xaObjWasmPpUleb(xs, 0, 1)
		return xaBeWasmDblkRwBrt(
			alTail(r),
			alWrap((rem - 1)),
			kstk,
			xaObjWasmUleb(xaBeWasmDblkDepth(kstk, alHead(r), 0), acc),
		)
	}
}

// Strip unreferenced `block 64 ... end` wrappers from `xs` and remap branch depths crossing them.
// local
func xaBeWasmDblkRw(xs any, kstk any, nid any, used any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(alHead(xs)) {
		return xaBeWasmDblkRw(alTail(xs), kstk, nid, used, alCons(alHead(xs), acc))
	} else {
		op := alHead(xs)
		if (op == 2) {
			bt := alHead(alTail(xs))
			keep := ((!(bt == 64)) || (!(alGet(used, nid) == nil)))
			return xaBeWasmDblkRw(
				alTail(alTail(xs)),
				alCons(keep, kstk),
				alWrap((nid + 1)),
				used,
				func() any { if alTruthy(keep) { return alCons(bt, alCons(2, acc)) }; return acc }(),
			)
		} else if ((op == 3) || (op == 4)) {
			bt := alHead(alTail(xs))
			return xaBeWasmDblkRw(
				alTail(alTail(xs)),
				alCons(true, kstk),
				alWrap((nid + 1)),
				used,
				alCons(bt, alCons(op, acc)),
			)
		} else if (op == 11) {
			keep := func() any { if pairp(kstk) { return alHead(kstk) }; return true }()
			return xaBeWasmDblkRw(
				alTail(xs),
				func() any { if pairp(kstk) { return alTail(kstk) }; return nil }(),
				nid,
				used,
				func() any { if alTruthy(keep) { return alCons(11, acc) }; return acc }(),
			)
		} else if ((op == 12) || (op == 13)) {
			r := xaObjWasmPpUleb(alTail(xs), 0, 1)
			nd := xaBeWasmDblkDepth(kstk, alHead(r), 0)
			return xaBeWasmDblkRw(alTail(r), kstk, nid, used, xaObjWasmUleb(nd, alCons(op, acc)))
		} else if (op == 14) {
			r0 := xaObjWasmPpUleb(alTail(xs), 0, 1)
			r1 := xaBeWasmDblkRwBrt(
				alTail(r0),
				alWrap((alHead(r0) + 1)),
				kstk,
				xaObjWasmUleb(alHead(r0), alCons(14, acc)),
			)
			return xaBeWasmDblkRw(alHead(r1), kstk, nid, used, alTail(r1))
		} else {
			cp := xaObjWasmPpCopyImm(op, alTail(xs), alCons(op, acc))
			return xaBeWasmDblkRw(alHead(cp), kstk, nid, used, alTail(cp))
		}
	}
}

// Remove unreferenced `block 64 ... end` wrappers when no `try`/`delegate` is present, remapping branch depths cleanly.
func xaBeWasmPeepDeadBlocks(xs any) any {
	sc := xaBeWasmDblkScan(xs, nil, 0, map[any]any{})
	if alTruthy(alHead(sc)) {
		return xs
	} else {
		return xaBeWasmDblkRw(xs, nil, 0, alTail(sc), nil)
	}
}

// Return Wasm local index of `op` if it is a plain, non-treed, non-kconst, non-slot-resident i64 SSA var, else nil.
// local
func xaBeWasmPlainI64Loc(op any, fx_2 any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		nm := xaAirVOpArg1(op)
		if ((xaBeWasmTreeOf(nm, fx_2) == nil) &&
			(xaBeWasmKconstOf(nm, fx_2) == nil) &&
			(xaBeWasmSlotOf(nm, fx_2) == nil) &&
			(xaBeWasmLvt(nm, fx_2) == 126)) {
			return xaBeWasmLoc(nm, fx_2)
		} else {
			return nil
		}
	}
}

// Bind i64 operand `op` to its existing plain Wasm local or spill into scratch local `tmp`, returning `(list loc acc mc)`.
// local
func xaBeWasmBindI64(op any, tmp any, fx_2 any, mc any, acc any) any {
	lp := xaBeWasmPlainI64Loc(op, fx_2)
	if (!(lp == nil)) {
		return []any{lp, acc, mc}
	} else {
		r := xaBeWasmOp(op, 126, nil, fx_2, mc, acc)
		return []any{tmp, xaObjWasmLocalSet(tmp, alHead(r)), alTail(r)}
	}
}

// Emit `add.ovf`/`sub.ovf` with constant RHS `k` (exact 1-compare overflow test, 0 temp spill for plain local LHS).
// local
func xaBeWasmOvfConstRhs(aOp any, k any, addP any, rn any, fn0 any, fx_2 any, mc any, acc any) any {
	if (k == 0) {
		sk := xaBeWasmSlotOf(rn, fx_2)
		r := xaBeWasmOp(aOp, 126, nil, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
		a1 := xaBeWasmSetPre(rn, sk, 126, fx_2, alHead(r))
		a2 := func() any { if (fn0 == nil) { return a1 }; return xaBeWasmSet(fn0, 127, fx_2, xaObjWasmI32Const(0, a1)) }()
		return alCons(a2, alTail(r))
	} else {
		ba := xaBeWasmBindI64(aOp, alGet(fx_2, "ta"), fx_2, mc, acc)
		la := nth(0, ba)
		a0 := nth(1, ba)
		mc1 := nth(2, ba)
		sk := xaBeWasmSlotOf(rn, fx_2)
		lr := func() any { if (sk == nil) { return xaBeWasmLoc(rn, fx_2) }; return alGet(fx_2, "tc") }()
		cmp := func() any {
			if alTruthy(addP) {
				if (k > 0) {
					return 83
				} else {
					return 85
				}
			} else if (k > 0) {
				return 85
			} else {
				return 83
			}
		}()
		a1 := xaBeWasmAsm(
			a0,
			lget(la),
			i64(k),
			op(func() any { if alTruthy(addP) { return 124 }; return 125 }()),
			ltee(lr),
			lget(la),
			op(cmp),
		)
		a2 := func() any { if (fn0 == nil) { return xaObjWasmDrop(a1) }; return xaBeWasmSet(fn0, 127, fx_2, a1) }()
		a3 := func() any { if (sk == nil) { return a2 }; return xaBeWasmSetFromLocal(rn, lr, fx_2, a2) }()
		return alCons(a3, mc1)
	}
}

// Emit `mul.ovf` with any signed i64 constant `k` (`k != 0, 1` and not handled by pow2), or `a * a` squaring.
// local
func xaBeWasmMulOvfRange(aOp any, k any, sqP any, rn any, fn0 any, fx_2 any, mc any, acc any) any {
	ba := xaBeWasmBindI64(aOp, alGet(fx_2, "ta"), fx_2, mc, acc)
	la := nth(0, ba)
	a0 := nth(1, ba)
	mc1 := nth(2, ba)
	sk := xaBeWasmSlotOf(rn, fx_2)
	a1 := func() any {
		if alTruthy(sqP) {
			return xaBeWasmSetPre(
				rn,
				sk,
				126,
				fx_2,
				alCons(126, xaObjWasmLocalGet(la, xaObjWasmLocalGet(la, xaBeWasmSlotPre(sk, fx_2, a0)))),
			)
		} else {
			return xaBeWasmSetPre(
				rn,
				sk,
				126,
				fx_2,
				alCons(126, xaObjWasmI64Const(k, xaObjWasmLocalGet(la, xaBeWasmSlotPre(sk, fx_2, a0)))),
			)
		}
	}()
	lo := func() any {
		if alTruthy(sqP) {
			return -3037000499
		} else if (k > 0) {
			return (0 - alDiv(alBigInt("9223372036854775808"), k))
		} else {
			return (0 - alDiv(9223372036854775807, (0 - k)))
		}
	}()
	hi := func() any {
		if alTruthy(sqP) {
			return 3037000499
		} else if (k > 0) {
			return alDiv(9223372036854775807, k)
		} else {
			return alDiv(alBigInt("9223372036854775808"), (0 - k))
		}
	}()
	span := (hi - lo)
	a2 := func() any { if (fn0 == nil) { return a1 }; return xaBeWasmSet(fn0, 127, fx_2, xaBeWasmAsm(a1, lget(la), i64(lo), op(125), i64(span), op(86))) }()
	return alCons(a2, mc1)
}

// Emit `l.mul.ovf` with fast paths for constant multipliers (0, 1, -1, pow2, general constant range) and `a * a`.
func xaBeWasmMulOvfFast(ins any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	a := nth(0, args)
	b := nth(1, args)
	dsts := xaAirInstDsts(ins)
	rn := xaAirVDstName(nth(0, dsts))
	fn0 := func() any { if (xaListLen(dsts) >= 2) { return xaAirVDstName(nth(1, dsts)) }; return nil }()
	bImm := alEq(xaAirVOpTag(b), alSym("imm-i"))
	aImm := ((!alTruthy(bImm)) && alEq(xaAirVOpTag(a), alSym("imm-i")))
	vop := func() any {
		if alTruthy(bImm) {
			return a
		} else if alTruthy(aImm) {
			return b
		} else {
			return nil
		}
	}()
	k := func() any {
		if alTruthy(bImm) {
			return xaObjWasmNormI64(xaAirVOpArg1(b))
		} else if alTruthy(aImm) {
			return xaObjWasmNormI64(xaAirVOpArg1(a))
		} else {
			return nil
		}
	}()
	if ((!(k == nil)) && (k == 0)) {
		sk := xaBeWasmSlotOf(rn, fx_2)
		a1 := xaBeWasmSetPre(rn, sk, 126, fx_2, xaObjWasmI64Const(0, xaBeWasmSlotPre(sk, fx_2, acc)))
		a2 := func() any { if (fn0 == nil) { return a1 }; return xaBeWasmSet(fn0, 127, fx_2, xaObjWasmI32Const(0, a1)) }()
		return alCons(a2, mc)
	} else if ((!(k == nil)) && (k == 1)) {
		sk := xaBeWasmSlotOf(rn, fx_2)
		r := xaBeWasmOp(vop, 126, nil, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
		a1 := xaBeWasmSetPre(rn, sk, 126, fx_2, alHead(r))
		a2 := func() any { if (fn0 == nil) { return a1 }; return xaBeWasmSet(fn0, 127, fx_2, xaObjWasmI32Const(0, a1)) }()
		return alCons(a2, alTail(r))
	} else if ((!(k == nil)) && (k == -1)) {
		ba := xaBeWasmBindI64(vop, alGet(fx_2, "ta"), fx_2, mc, acc)
		la := nth(0, ba)
		sk := xaBeWasmSlotOf(rn, fx_2)
		a1 := xaBeWasmSetPre(
			rn,
			sk,
			126,
			fx_2,
			alCons(125, xaObjWasmLocalGet(la, xaObjWasmI64Const(0, xaBeWasmSlotPre(sk, fx_2, nth(1, ba))))),
		)
		a2 := func() any { if (fn0 == nil) { return a1 }; return xaBeWasmSet(fn0, 127, fx_2, xaBeWasmAsm(a1, lget(la), i64(-9223372036854775808), op(81))) }()
		return alCons(a2, nth(2, ba))
	} else if ((!(k == nil)) &&
		(k > 0) &&
		alTruthy(func() any {
			p := xaAirOptU64Pow2Exp(k)
			return ((p > 0) && (p < 63))
		}())) {
		p := xaAirOptU64Pow2Exp(k)
		ba := xaBeWasmBindI64(vop, alGet(fx_2, "ta"), fx_2, mc, acc)
		la := nth(0, ba)
		sk := xaBeWasmSlotOf(rn, fx_2)
		lr := func() any { if (sk == nil) { return xaBeWasmLoc(rn, fx_2) }; return alGet(fx_2, "tc") }()
		a1 := xaBeWasmAsm(nth(1, ba), lget(la), i64(p), op(134), ltee(lr), i64(p), op(135), lget(la), op(82))
		a2 := func() any { if (fn0 == nil) { return xaObjWasmDrop(a1) }; return xaBeWasmSet(fn0, 127, fx_2, a1) }()
		a3 := func() any { if (sk == nil) { return a2 }; return xaBeWasmSetFromLocal(rn, lr, fx_2, a2) }()
		return alCons(a3, nth(2, ba))
	} else if (!(k == nil)) {
		return xaBeWasmMulOvfRange(vop, k, nil, rn, fn0, fx_2, mc, acc)
	} else if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(a, b)) {
		return xaBeWasmMulOvfRange(a, 0, true, rn, fn0, fx_2, mc, acc)
	} else {
		return xaBeWasmOvfFast(ins, "mul", fx_2, mc, acc)
	}
}

// Emit overflow-checked and carry ops with constant-RHS fast paths and direct plain-local reads (avoiding `ta`/`tb`/`tc`).
func xaBeWasmOvfFast(ins any, kind any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	a := nth(0, args)
	b := nth(1, args)
	dsts := xaAirInstDsts(ins)
	rn := xaAirVDstName(nth(0, dsts))
	fn0 := func() any { if (xaListLen(dsts) >= 2) { return xaAirVDstName(nth(1, dsts)) }; return nil }()
	if (alEqual(kind, "add") && alEq(xaAirVOpTag(b), alSym("imm-i"))) {
		return xaBeWasmOvfConstRhs(a, xaObjWasmNormI64(xaAirVOpArg1(b)), true, rn, fn0, fx_2, mc, acc)
	} else if (alEqual(kind, "add") && alEq(xaAirVOpTag(a), alSym("imm-i"))) {
		return xaBeWasmOvfConstRhs(b, xaObjWasmNormI64(xaAirVOpArg1(a)), true, rn, fn0, fx_2, mc, acc)
	} else if (alEqual(kind, "sub") && alEq(xaAirVOpTag(b), alSym("imm-i"))) {
		return xaBeWasmOvfConstRhs(a, xaObjWasmNormI64(xaAirVOpArg1(b)), nil, rn, fn0, fx_2, mc, acc)
	} else if (alEqual(kind, "sub") && alEq(xaAirVOpTag(a), alSym("imm-i")) && (xaAirVOpArg1(a) == 0)) {
		bb := xaBeWasmBindI64(b, alGet(fx_2, "tb"), fx_2, mc, acc)
		lb := nth(0, bb)
		sk := xaBeWasmSlotOf(rn, fx_2)
		a1 := xaBeWasmSetPre(
			rn,
			sk,
			126,
			fx_2,
			alCons(125, xaObjWasmLocalGet(lb, xaObjWasmI64Const(0, xaBeWasmSlotPre(sk, fx_2, nth(1, bb))))),
		)
		a2 := func() any { if (fn0 == nil) { return a1 }; return xaBeWasmSet(fn0, 127, fx_2, xaBeWasmAsm(a1, lget(lb), i64(-9223372036854775808), op(81))) }()
		return alCons(a2, nth(2, bb))
	} else {
		ba := xaBeWasmBindI64(a, alGet(fx_2, "ta"), fx_2, mc, acc)
		la := nth(0, ba)
		bb := xaBeWasmBindI64(b, alGet(fx_2, "tb"), fx_2, nth(2, ba), nth(1, ba))
		lb := nth(0, bb)
		a1 := nth(1, bb)
		mc2 := nth(2, bb)
		sk := xaBeWasmSlotOf(rn, fx_2)
		lr := func() any { if (sk == nil) { return xaBeWasmLoc(rn, fx_2) }; return alGet(fx_2, "tc") }()
		a2 := xaBeWasmStrCase(
			kind,
			"add"(
				xaBeWasmAsm(
					a1,
					lget(la),
					lget(lb),
					op(124),
					ltee(lr),
					lget(la),
					op(133),
					lget(lr),
					lget(lb),
					op(133),
					op(131),
					i64(0),
					op(83),
				),
			),
			"sub"(
				xaBeWasmAsm(
					a1,
					lget(la),
					lget(lb),
					op(125),
					lset(lr),
					lget(la),
					lget(lb),
					op(133),
					lget(la),
					lget(lr),
					op(133),
					op(131),
					i64(0),
					op(83),
				),
			),
			"addc"(xaBeWasmAsm(a1, lget(la), lget(lb), op(124), ltee(lr), lget(la), op(84))),
			"subc"(xaBeWasmAsm(a1, lget(la), lget(lb), op(125), lset(lr), lget(la), lget(lb), op(84))),
			else_(
				xaBeWasmAsm(
					a1,
					lget(la),
					lget(lb),
					op(126),
					lset(lr),
					lget(la),
					op(80),
					if_(127),
					i32(0),
					else_(),
					lget(la),
					i64(-1),
					op(81),
					if_(127),
					lget(lb),
					i64(-9223372036854775808),
					op(81),
					else_(),
					lget(lr),
					lget(la),
					op(127),
					lget(lb),
					op(82),
					end(),
					end(),
				),
			),
		)
		a3 := func() any { if (fn0 == nil) { return xaObjWasmDrop(a2) }; return xaBeWasmSet(fn0, 127, fx_2, a2) }()
		a4 := func() any { if (sk == nil) { return a3 }; return xaBeWasmSetFromLocal(rn, lr, fx_2, a3) }()
		return alCons(a4, mc2)
	}
}

// True when `st` is a positive power-of-two SIMD induction step in `{1, 8, 16, 32, 64, 128, 256}`.
// local
func xaBeWasmVlhStepP(st any) any {
	return ((st == 1) || (st == 8) || (st == 16) || (st == 32) || (st == 64) || (st == 128) || (st == 256))
}

// True when AIR type `ty` is a 64-bit integer/word type (`i64`, `val`, or `ptr`).
func xaBeWasmVlhI64TyP(ty any) any {
	s := xaBeWasmTyname(ty)
	return (alEqual(s, "i64") || alEqual(s, "val") || alEqual(s, "ptr"))
}

// Collect `(l.sar x (i sh))` (`sh in {1, 2, 3}`) and `(l.shl sar-v (i k))` (`k in {1, 2, 3}`) into `sarm` (`dn -> (root sh sc delta)`).
// local
func xaBeWasmVlhSarInst(ins any, aff any, sarm any) any {
	op := alStr(xaAirInstOp(ins))
	ds := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	if (!(pairp(ds) &&
		(alTail(ds) == nil) &&
		alTruthy(xaBeWasmVlhI64TyP(xaAirVDstType(alHead(ds)))) &&
		pairp(args) &&
		pairp(alTail(args)))) {
		return sarm
	} else {
		a0 := nth(0, args)
		a1 := nth(1, args)
		dn := alStr(xaAirVDstName(alHead(ds)))
		if (alEqual(op, "l.sar") &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("imm-i"))) {
			sh := xaAirVOpArg1(a1)
			if ((sh == 1) || (sh == 2) || (sh == 3)) {
				vn := alStr(xaAirVOpArg1(a0))
				p := alGet(aff, vn)
				pow := func() any {
					if (sh == 1) {
						return 2
					} else if (sh == 2) {
						return 4
					} else {
						return 8
					}
				}()
				if (p == nil) {
					return alPut(sarm, dn, []any{vn, sh, 1, 0})
				} else if ((alDiv(alTail(p), pow) * pow) == alTail(p)) {
					return alPut(sarm, dn, []any{alHead(p), sh, 1, alDiv(alTail(p), pow)})
				} else {
					return sarm
				}
			} else {
				return sarm
			}
		} else if (alEqual(op, "l.shl") &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("imm-i"))) {
			k := xaAirVOpArg1(a1)
			if ((k == 1) || (k == 2) || (k == 3)) {
				vn := alStr(xaAirVOpArg1(a0))
				sp := alGet(sarm, vn)
				sc := func() any {
					if (k == 1) {
						return 2
					} else if (k == 2) {
						return 4
					} else {
						return 8
					}
				}()
				if ((!(sp == nil)) && (nth(2, sp) == 1)) {
					return alPut(sarm, dn, []any{nth(0, sp), nth(1, sp), sc, (nth(3, sp) * sc)})
				} else {
					return sarm
				}
			} else {
				return sarm
			}
		} else {
			return sarm
		}
	}
}

// Collect shift/scale index descriptors across instructions `ii..n-1` of one block.
// local
func xaBeWasmVlhSarInsts(insts any, ii any, n any, aff any, sarm any) any {
	if (ii >= n) {
		return sarm
	} else {
		return xaBeWasmVlhSarInsts(
			insts,
			alWrap((ii + 1)),
			n,
			aff,
			xaBeWasmVlhSarInst(xaAirVInstAt(insts, ii), aff, sarm),
		)
	}
}

// Collect shift/scale index descriptors across all blocks `bi..nb-1`.
// local
func xaBeWasmVlhSarBlks(blks any, bi any, nb any, aff any, sarm any) any {
	if (bi >= nb) {
		return sarm
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		return xaBeWasmVlhSarBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			aff,
			xaBeWasmVlhSarInsts(insts, 0, xaAirVNinsts(insts), aff, sarm),
		)
	}
}

// Match SIMD byte-offset var `onm` against `((iv >> sh) * sc) + k`, returning `(list sh sc k)` or nil.
// local
func xaBeWasmVlhMatchOff(onm any, ivNm any, aff any, sarm any) any {
	ap := alGet(aff, onm)
	u := func() any { if (ap == nil) { return onm }; return alHead(ap) }()
	du := func() any { if (ap == nil) { return 0 }; return alTail(ap) }()
	if alEqual(u, ivNm) {
		return []any{0, 1, du}
	} else {
		sp := alGet(sarm, u)
		if ((!(sp == nil)) && alEqual(nth(0, sp), ivNm)) {
			return []any{nth(1, sp), nth(2, sp), (nth(3, sp) + du)}
		} else {
			return nil
		}
	}
}

// Scan body instructions `ii..n-1` collecting hoistable `v.load`/`v.store` spans `(base, sh, sc) -> (bsym sh sc lo hi keys)`.
// local
func xaBeWasmVlhCollect(insts any, ii any, n any, bi any, ivNm any, defs any, hpm any, invMap any, aff any, sarm any, cands any) any {
	if (ii >= n) {
		return cands
	} else {
		ins := xaAirVInstAt(insts, ii)
		op := alStr(xaAirInstOp(ins))
		if (!(alEqual(op, "v.load") || alEqual(op, "v.store"))) {
			return xaBeWasmVlhCollect(insts, alWrap((ii + 1)), n, bi, ivNm, defs, hpm, invMap, aff, sarm, cands)
		} else {
			args := xaAirInstArgs(ins)
			bop := nth(1, args)
			oop := nth(2, args)
			if (!(alEq(xaAirVOpTag(bop), alSym("var")) && alEq(xaAirVOpTag(oop), alSym("var")))) {
				return xaBeWasmVlhCollect(insts, alWrap((ii + 1)), n, bi, ivNm, defs, hpm, invMap, aff, sarm, cands)
			} else {
				bsym := xaAirVOpArg1(bop)
				bnm := alStr(bsym)
				invOk := func() any { if (!(alGet(hpm, bnm) == nil)) { return (!(alGet(invMap, bnm) == nil)) }; return (alGet(defs, bnm) == nil) }()
				mt := func() any { if alTruthy(invOk) { return xaBeWasmVlhMatchOff(alStr(xaAirVOpArg1(oop)), ivNm, aff, sarm) }; return nil }()
				if (mt == nil) {
					return xaBeWasmVlhCollect(insts, alWrap((ii + 1)), n, bi, ivNm, defs, hpm, invMap, aff, sarm, cands)
				} else {
					sh := nth(0, mt)
					sc := nth(1, mt)
					k := nth(2, mt)
					e := (k + 16)
					ck := alCat(bnm, alCat(bytesByte(0), alCat(alStr(sh), alCat(":", alStr(sc)))))
					prev := alGet(cands, ck)
					key := alWrap((alWrap((bi * 4294967296)) + ii))
					ent := func() any {
						if (prev == nil) {
							return []any{bsym, sh, sc, k, e, []any{key}}
						} else {
							return []any{
								bsym,
								sh,
								sc,
								func() any { if (k < nth(3, prev)) { return k }; return nth(3, prev) }(),
								func() any { if (e > nth(4, prev)) { return e }; return nth(4, prev) }(),
								alCons(key, nth(5, prev)),
							}
						}
					}()
					return xaBeWasmVlhCollect(
						insts,
						alWrap((ii + 1)),
						n,
						bi,
						ivNm,
						defs,
						hpm,
						invMap,
						aff,
						sarm,
						alPut(cands, ck, ent),
					)
				}
			}
		}
	}
}

// Verify a 2-block loop `(lh, body)` has no safepoints/growth and collect all defs in `lh..body`.
// local
func xaBeWasmVlhScanPure(insts any, ii any, n any, ng any, defs any) any {
	if (ii >= n) {
		return alCons(true, defs)
	} else {
		ins := xaAirVInstAt(insts, ii)
		if (alTruthy(xaBeWasmSafepointP(ins, ng)) || alTruthy(xaBeWasmMayGrowP(ins, ng))) {
			return alCons(nil, defs)
		} else {
			return xaBeWasmVlhScanPure(
				insts,
				alWrap((ii + 1)),
				n,
				ng,
				xaBeWasmLhAddParams(xaAirInstDsts(ins), defs),
			)
		}
	}
}

// Validate single back-edge from `body` to `lh`, returning `(cons step inv-map)` or nil.
// local
func xaBeWasmVlhChkBack(args any, ivPi any, ivNm any, hps any, aff any, hpm any) any {
	if (ivPi >= xaListLen(args)) {
		return nil
	} else {
		a := nth(ivPi, args)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return nil
		} else {
			ap := alGet(aff, alStr(xaAirVOpArg1(a)))
			if ((!(ap == nil)) && alEqual(alHead(ap), ivNm) && alTruthy(xaBeWasmVlhStepP(alTail(ap)))) {
				return alCons(alTail(ap), xaBeWasmVlhKeepInv(hps, args, hpm))
			} else {
				return nil
			}
		}
	}
}

// Keep only header params in `inv` passed unchanged on the back-edge.
// local
func xaBeWasmVlhKeepInv(hps any, args any, inv any) any {
	if ((hps == nil) || (args == nil)) {
		return inv
	} else {
		pn := alStr(xaAirVDstName(alHead(hps)))
		a := alHead(args)
		same := (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(alStr(xaAirVOpArg1(a)), pn))
		return xaBeWasmVlhKeepInv(
			alTail(hps),
			alTail(args),
			func() any { if alTruthy(same) { return inv }; return alPut(inv, pn, nil) }(),
		)
	}
}

// Find instruction defining `nm` in `insts` (0..n-1), or nil.
// local
func xaBeWasmVlhFindDef(insts any, ii any, n any, nm any) any {
	if (ii >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, ii)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && alEqual(alStr(xaAirVDstName(alHead(ds))), nm)) {
			return ins
		} else {
			return xaBeWasmVlhFindDef(insts, alWrap((ii + 1)), n, nm)
		}
	}
}

// Find index of header parameter named `nm` in `ps`, or -1.
// local
func xaBeWasmVlhParamIdx(ps any, nm any, i any) any {
	if (ps == nil) {
		return -1
	} else if alEqual(alStr(xaAirVDstName(alHead(ps))), nm) {
		return i
	} else {
		return xaBeWasmVlhParamIdx(alTail(ps), nm, alWrap((i + 1)))
	}
}

// Build header parameter name map `pn -> t`.
// local
func xaBeWasmVlhHpm(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeWasmVlhHpm(alTail(ps), alPut(m, alStr(xaAirVDstName(alHead(ps))), true))
	}
}

// Normalize `inm` through `aff` with scale 1, returning `(root . delta)`.
// local
func xaBeWasmVlhNorm1(inm any, aff any) any {
	ap := alGet(aff, inm)
	if (ap == nil) {
		return alCons(inm, 0)
	} else {
		return ap
	}
}

// Commit valid SIMD candidate spans `cks` into `(cons skip-map check-specs)`.
// local
func xaBeWasmVlhCommit(cks any, cands any, ivSym any, limOp any, step any, inclP any, skip any, specs any) any {
	if (cks == nil) {
		return alCons(skip, specs)
	} else {
		e := alGet(cands, alHead(cks))
		lo := nth(3, e)
		hi := nth(4, e)
		if ((hi > lo) && ((hi - lo) <= 4096) && (lo >= -2147483648) && (hi <= 2147483647)) {
			return xaBeWasmVlhCommit(
				alTail(cks),
				cands,
				ivSym,
				limOp,
				step,
				inclP,
				xaBeWasmVlhAddKeys(nth(5, e), skip),
				alCons([]any{nth(0, e), ivSym, limOp, nth(1, e), nth(2, e), step, lo, hi, inclP}, specs),
			)
		} else {
			return xaBeWasmVlhCommit(alTail(cks), cands, ivSym, limOp, step, inclP, skip, specs)
		}
	}
}

// Add instruction keys `ks` into skip map `m`.
// local
func xaBeWasmVlhAddKeys(ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaBeWasmVlhAddKeys(alTail(ks), alPut(m, alHead(ks), true))
	}
}

// Analyze one clean 2-block SIMD loop `(lh, lh+1)` for 2-version hoisted bounds checks, returning `(cons skip specs)` or nil.
// local
func xaBeWasmVlhOneLoop(blks any, lh any, le any, stgts any, bidx any, ng any, valtbl any, aff any, sarm any) any {
	if ((!(le == alWrap((lh + 1)))) || (!(alGet(stgts, lh) == nil))) {
		return nil
	} else {
		hb := xaAirVBlkAt(blks, lh)
		bb := xaAirVBlkAt(blks, le)
		htm := xaAirBlkTerm(hb)
		btm := xaAirBlkTerm(bb)
		if (!((!(htm == nil)) &&
			alEqual(alStr(xaAirTermOp(htm)), "br") &&
			(!(btm == nil)) &&
			alEqual(alStr(xaAirTermOp(btm)), "jump") &&
			(xaAirBlkParams(bb) == nil) &&
			alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(btm)))), alStr(xaAirBlkName(hb))))) {
			return nil
		} else {
			targs := xaAirTermArgs(htm)
			ti0 := alGet(bidx, alStr(xaAirVOpArg1(nth(1, targs))))
			ti1 := alGet(bidx, alStr(xaAirVOpArg1(nth(2, targs))))
			bodyTrue := (alEqual(ti0, le) && (!(ti1 == nil)) && ((ti1 < lh) || (ti1 > le)))
			exitTrue := (alEqual(ti1, le) && (!(ti0 == nil)) && ((ti0 < lh) || (ti0 > le)))
			if (!(alTruthy(bodyTrue) || alTruthy(exitTrue))) {
				return nil
			} else {
				hinsts := xaAirBlkInsts(hb)
				binsts := xaAirBlkInsts(bb)
				ca := nth(0, targs)
				cins := func() any { if alEq(xaAirVOpTag(ca), alSym("var")) { return xaBeWasmVlhFindDef(hinsts, 0, xaAirVNinsts(hinsts), alStr(xaAirVOpArg1(ca))) }; return nil }()
				cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
				inclP := alOr(
					alAnd(bodyTrue, func() any { return alEqual(cop, "l.le") }),
					func() any {
						return alAnd(exitTrue, func() any { return alEqual(cop, "l.gt") })
					},
				)
				exclP := alOr(
					alAnd(bodyTrue, func() any { return alEqual(cop, "l.lt") }),
					func() any {
						return alAnd(exitTrue, func() any { return alEqual(cop, "l.ge") })
					},
				)
				if (!(alTruthy(inclP) || alTruthy(exclP))) {
					return nil
				} else {
					cargs := xaAirInstArgs(cins)
					lhs := nth(0, cargs)
					limOp := nth(1, cargs)
					ivAp := func() any { if alEq(xaAirVOpTag(lhs), alSym("var")) { return xaBeWasmVlhNorm1(alStr(xaAirVOpArg1(lhs)), aff) }; return nil }()
					hps := xaAirBlkParams(hb)
					ivNm := func() any { if ((!(ivAp == nil)) && (alTail(ivAp) == 0)) { return alHead(ivAp) }; return nil }()
					ivPi := func() any { if (ivNm == nil) { return -1 }; return xaBeWasmVlhParamIdx(hps, ivNm, 0) }()
					ivOk := alAnd((ivPi >= 0), func() any { return xaBeWasmVlhI64TyP(xaAirVDstType(nth(ivPi, hps))) })
					p1 := func() any { if (!alTruthy(ivOk)) { return alCons(nil, nil) }; return xaBeWasmVlhScanPure(hinsts, 0, xaAirVNinsts(hinsts), ng, map[any]any{}) }()
					p2 := func() any { if (!alTruthy(alHead(p1))) { return alCons(nil, nil) }; return xaBeWasmVlhScanPure(binsts, 0, xaAirVNinsts(binsts), ng, alTail(p1)) }()
					if ((!alTruthy(ivOk)) || (!alTruthy(alHead(p2))) || (xaAirVNinsts(binsts) > 64)) {
						return nil
					} else {
						defs := alTail(p2)
						hpm := xaBeWasmVlhHpm(hps, map[any]any{})
						ber := xaBeWasmVlhChkBack(xaAirVOpArg2(alHead(xaAirTermArgs(btm))), ivPi, ivNm, hps, aff, hpm)
						if (ber == nil) {
							return nil
						} else {
							step := alHead(ber)
							inv := alTail(ber)
							limOk := alOr(
								(alEq(xaAirVOpTag(limOp), alSym("imm-i")) &&
									(xaAirVOpArg1(limOp) > -34359738368) &&
									(xaAirVOpArg1(limOp) <= 34359738368)),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(limOp), alSym("var")),
										func() any {
											return alAnd(
												xaBeWasmVlhI64TyP(xaAirVOpType(limOp, valtbl)),
												func() any {
													return func() any {
														lnm := alStr(xaAirVOpArg1(limOp))
														if (!(alGet(hpm, lnm) == nil)) {
															return (!(alGet(inv, lnm) == nil))
														} else {
															return (alGet(defs, lnm) == nil)
														}
													}()
												},
											)
										},
									)
								},
							)
							if (!alTruthy(limOk)) {
								return nil
							} else {
								cands := xaBeWasmVlhCollect(
									binsts,
									0,
									xaAirVNinsts(binsts),
									le,
									ivNm,
									defs,
									hpm,
									inv,
									aff,
									sarm,
									map[any]any{},
								)
								cm := func() any {
									if (alLen(cands) == 0) {
										return nil
									} else {
										return xaBeWasmVlhCommit(
											mapKeys(cands),
											cands,
											xaAirVDstName(nth(ivPi, hps)),
											limOp,
											step,
											inclP,
											map[any]any{},
											nil,
										)
									}
								}()
								if ((cm == nil) || (alTail(cm) == nil)) {
									return nil
								} else {
									return cm
								}
							}
						}
					}
				}
			}
		}
	}
}

// Plan 2-version SIMD loop bounds-check hoisting across all loops `hs` in `scfg`; returns map `lh -> (skip . specs)`.
// local
func xaBeWasmVlhAll(hs any, blks any, lend any, stgts any, bidx any, ng any, valtbl any, aff any, sarm any, acc any) any {
	if (hs == nil) {
		return acc
	} else {
		lh := alHead(hs)
		r := xaBeWasmVlhOneLoop(blks, lh, alGet(lend, lh), stgts, bidx, ng, valtbl, aff, sarm)
		return xaBeWasmVlhAll(
			alTail(hs),
			blks,
			lend,
			stgts,
			bidx,
			ng,
			valtbl,
			aff,
			sarm,
			func() any { if (r == nil) { return acc }; return alPut(acc, lh, r) }(),
		)
	}
}

// Map block name strings to block indices `0..nb-1` for SIMD loop hoisting.
// local
func xaBeWasmVlhBidx(blks any, bi any, nb any, m any) any {
	if (bi >= nb) {
		return m
	} else {
		return xaBeWasmVlhBidx(
			blks,
			alWrap((bi + 1)),
			nb,
			alPut(m, alStr(xaAirBlkName(xaAirVBlkAt(blks, bi))), bi),
		)
	}
}

// Build map `lh -> (skip-map . check-specs)` of hoistable 2-block SIMD loops for structured CFG `scfg`.
func xaBeWasmVlhPlan(blks any, nb any, scfg any, ng any, valtbl any, aff any) any {
	if (scfg == nil) {
		return map[any]any{}
	} else {
		lend := nth(1, scfg)
		if (alLen(lend) == 0) {
			return map[any]any{}
		} else {
			sarm := xaBeWasmVlhSarBlks(blks, 0, nb, aff, map[any]any{})
			return xaBeWasmVlhAll(
				mapKeys(lend),
				blks,
				lend,
				nth(3, scfg),
				xaBeWasmVlhBidx(blks, 0, nb, map[any]any{}),
				ng,
				valtbl,
				aff,
				sarm,
				map[any]any{},
			)
		}
	}
}

// Apply `(x >> sh) * sc` on i64 top-of-stack for SIMD hoisted bounds check.
// local
func xaBeWasmVlhScale(sh any, sc any, acc any) any {
	a0 := func() any { if (sh > 0) { return xaObjWasmOp(135, xaObjWasmI64Const(sh, acc)) }; return acc }()
	if (sc == 1) {
		return a0
	} else if (sc == 2) {
		return xaObjWasmOp(134, xaObjWasmI64Const(1, a0))
	} else if (sc == 4) {
		return xaObjWasmOp(134, xaObjWasmI64Const(2, a0))
	} else {
		return xaObjWasmOp(134, xaObjWasmI64Const(3, a0))
	}
}

// Push exact last loop-counter value `iv_max` (handles both inclusive `<= lim` and exclusive `< lim`).
// local
func xaBeWasmVlhPushIvmax(ivOp any, limOp any, step any, inclP any, fx_2 any, mc any, acc any) any {
	r0 := xaBeWasmOp(limOp, 126, nil, fx_2, mc, acc)
	a0 := func() any { if alTruthy(inclP) { return alHead(r0) }; return xaObjWasmOp(125, xaObjWasmI64Const(1, alHead(r0))) }()
	if (step == 1) {
		return alCons(a0, alTail(r0))
	} else {
		ta := alGet(fx_2, "ta")
		a1 := xaObjWasmLocalTee(ta, a0)
		r1 := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r0), xaObjWasmLocalGet(ta, a1))
		a2 := func() any {
			__th_1 := alHead(r1)
			__th_2 := xaObjWasmOp(125, __th_1)
			__th_3 := xaObjWasmI64Const((step - 1), __th_2)
			__th_4 := xaObjWasmOp(131, __th_3)
			return xaObjWasmOp(125, __th_4)
		}()
		return alCons(a2, alTail(r1))
	}
}

// Push i32 boolean (`1` = safe, `0` = fallback) checking `[base + off - 4096] <=u (memlim - span)`.
// local
func xaBeWasmVlhChkLe(span any, fx_2 any, acc any) any {
	lim := xaBeWasmGLim(span)
	if (lim == nil) {
		__th_1 := acc
		__th_2 := xaObjWasmGlobalGet(xaBeWasmGMemlim(), __th_1)
		__th_3 := xaObjWasmI64Const(span, __th_2)
		__th_4 := xaObjWasmOp(125, __th_3)
		return xaObjWasmOp(88, __th_4)
	} else {
		return xaObjWasmOp(88, xaObjWasmGlobalGet(lim, acc))
	}
}

// Push non-trapping i32 boolean (`1` if all SIMD accesses in `specs` stay in `[4096, memlim)`, else `0`).
func xaBeWasmVlhEmitGuard(specs any, fx_2 any, mc any, acc any) any {
	s0 := alHead(specs)
	ivOp := []any{alSym("var"), nth(1, s0)}
	limOp := nth(2, s0)
	step := nth(5, s0)
	inclP := nth(8, s0)
	r0 := xaBeWasmOp(ivOp, 126, nil, fx_2, mc, acc)
	r1 := xaBeWasmOp(limOp, 126, nil, fx_2, alTail(r0), alHead(r0))
	a1 := xaObjWasmIf(
		127,
		xaObjWasmOp(func() any { if alTruthy(inclP) { return 85 }; return 89 }(), alHead(r1)),
	)
	a2 := xaObjWasmElse(xaObjWasmI32Const(1, a1))
	r2 := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r1), a2)
	a3 := xaObjWasmOp(89, xaObjWasmI64Const(-34359738368, alHead(r2)))
	r3 := xaBeWasmOp(limOp, 126, nil, fx_2, alTail(r2), a3)
	a4 := xaObjWasmOp(113, xaObjWasmOp(87, xaObjWasmI64Const(34359738368, alHead(r3))))
	r4 := xaBeWasmVlhPushIvmax(ivOp, limOp, step, inclP, fx_2, alTail(r3), a4)
	a5 := xaObjWasmLocalSet(alGet(fx_2, "tb"), alHead(r4))
	r4b := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r4), xaObjWasmLocalGet(alGet(fx_2, "tb"), a5))
	a5b := xaObjWasmOp(
		113,
		xaObjWasmOp(89, xaObjWasmI64Const(alWrap((step * 8)), xaObjWasmOp(125, alHead(r4b)))),
	)
	r5 := xaBeWasmVlhGuardSpecs(specs, ivOp, fx_2, alTail(r4b), a5b)
	return alCons(xaObjWasmEnd(alHead(r5)), alTail(r5))
}

// AND per-spec endpoint checks `[iv_0, iv_max]` onto the i32 guard value on top of stack (`$tb` holds `iv_max`).
// local
func xaBeWasmVlhGuardSpecs(specs any, ivOp any, fx_2 any, mc any, acc any) any {
	if (specs == nil) {
		return alCons(acc, mc)
	} else {
		s := alHead(specs)
		baseOp := []any{alSym("var"), nth(0, s)}
		sh := nth(3, s)
		sc := nth(4, s)
		lo := nth(6, s)
		span := (nth(7, s) - lo)
		r0 := xaBeWasmOp(baseOp, 126, nil, fx_2, mc, acc)
		r1 := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r0), alHead(r0))
		a1 := func() any {
			__th_1 := xaBeWasmVlhScale(sh, sc, alHead(r1))
			__th_2 := xaObjWasmOp(124, __th_1)
			__th_3 := xaObjWasmI64Const((lo - 4096), __th_2)
			__th_4 := xaObjWasmOp(124, __th_3)
			__th_5 := xaBeWasmVlhChkLe(span, fx_2, __th_4)
			return xaObjWasmOp(113, __th_5)
		}()
		r2 := xaBeWasmOp(baseOp, 126, nil, fx_2, alTail(r1), a1)
		a2 := func() any {
			__th_1 := xaBeWasmVlhScale(sh, sc, xaObjWasmLocalGet(alGet(fx_2, "tb"), alHead(r2)))
			__th_2 := xaObjWasmOp(124, __th_1)
			__th_3 := xaObjWasmI64Const((lo - 4096), __th_2)
			__th_4 := xaObjWasmOp(124, __th_3)
			__th_5 := xaBeWasmVlhChkLe(span, fx_2, __th_4)
			return xaObjWasmOp(113, __th_5)
		}()
		return xaBeWasmVlhGuardSpecs(alTail(specs), ivOp, fx_2, alTail(r2), a2)
	}
}

// Emit unchecked i32 address `wrap(base + off)` for a loop-hoisted proven-in-bounds SIMD access; returns `(list acc mc mo)`.
// Compute an already-proven-safe unchecked i32 address `(base + off)` for `v.load`/`v.store`, reusing hoisted
// `b32-map` locals and `mchk-span["aff"]` constant displacements when available so SIMD loops emit `i32.add` + `off=k`.
func xaBeWasmVmemAddrUnck(base any, off any, maxMo any, fx_2 any, mc any, acc any) any {
	bm := alGet(fx_2, "b32-map")
	bl := func() any { if ((!(bm == nil)) && alEq(xaAirVOpTag(base), alSym("var"))) { return alGet(bm, alStr(xaAirVOpArg1(base))) }; return nil }()
	sp := alGet(fx_2, "mchk-span")
	aff := func() any { if (sp == nil) { return nil }; return alGet(sp, "aff") }()
	ap := func() any { if ((!(aff == nil)) && alEq(xaAirVOpTag(off), alSym("var"))) { return alGet(aff, alStr(xaAirVOpArg1(off))) }; return nil }()
	il := func() any { if ((!(bm == nil)) && (!(ap == nil)) && (alTail(ap) >= 0) && (alTail(ap) <= maxMo)) { return alGet(bm, alHead(ap)) }; return nil }()
	if (!(il == nil)) {
		r0 := func() any {
			if (!(bl == nil)) {
				return alCons(xaObjWasmLocalGet(bl, acc), mc)
			} else {
				rb := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
				return alCons(xaObjWasmOp(167, alHead(rb)), alTail(rb))
			}
		}()
		return []any{xaObjWasmOp(106, xaObjWasmLocalGet(il, alHead(r0))), alTail(r0), alTail(ap)}
	} else if alEq(xaAirVOpTag(off), alSym("imm-i")) {
		k := xaAirVOpArg1(off)
		r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
		if ((k >= 0) && (k <= maxMo)) {
			return []any{xaObjWasmOp(167, alHead(r0)), alTail(r0), k}
		} else {
			return []any{xaObjWasmOp(167, xaObjWasmOp(124, xaObjWasmI64Const(k, alHead(r0)))), alTail(r0), 0}
		}
	} else {
		r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
		r1 := xaBeWasmOp(off, 126, nil, fx_2, alTail(r0), alHead(r0))
		return []any{xaObjWasmOp(167, xaObjWasmOp(124, alHead(r1))), alTail(r1), 0}
	}
}

// Merge extra skip keys `ks` from `extra` into `base-skip` map.
func xaBeWasmVlhMergeSkip(ks any, extra any, baseSkip any) any {
	if (ks == nil) {
		return baseSkip
	} else {
		return xaBeWasmVlhMergeSkip(alTail(ks), extra, alPut(baseSkip, alHead(ks), true))
	}
}

// Emit `v.load` or `v.store` (unchecked fast path when `mchk-skip` covers `(bi, ii)`, else `xa-be-wasm-vmem-addr`).
func xaBeWasmEmitVmem(ins any, bi any, ii any, storeP any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	_vi := xaBeWasmVinfo(func() any { if alTruthy(storeP) { return xaBeWasmVopTy(nth(3, args), fx_2) }; return xaAirVDstType(alHead(dsts)) }())
	skip := alGet(fx_2, "mchk-skip")
	unck := ((!(skip == nil)) && (!(alGet(skip, alWrap((alWrap((bi * 4294967296)) + ii))) == nil)))
	r0 := func() any {
		if alTruthy(unck) {
			return xaBeWasmVmemAddrUnck(nth(1, args), nth(2, args), 4096, fx_2, mc, acc)
		} else if alTruthy(xaBeWasmInlineMemP(bi, fx_2, mc)) {
			ri := xaBeWasmAddrInline(nth(1, args), nth(2, args), 16, fx_2, mc, acc)
			return []any{alHead(ri), alTail(ri), xaBeWasmMoff(nth(2, args))}
		} else {
			return xaBeWasmVmemAddr(nth(1, args), nth(2, args), fx_2, mc, acc)
		}
	}()
	if alTruthy(storeP) {
		r1 := xaBeWasmOp(nth(3, args), 123, nil, fx_2, nth(1, r0), alHead(r0))
		return alCons(xaBeWasmStoreTyO("vec", nth(2, r0), alHead(r1)), alTail(r1))
	} else {
		return alCons(xaBeWasmSet(
			xaAirVDstName(alHead(dsts)),
			123,
			fx_2,
			xaBeWasmLoadTyO("vec", nth(2, r0), alHead(r0)),
		), nth(1, r0))
	}
}

// Emit `h.const`, `l.fix.word`, `l.tag`, or `l.addr` with direct shadow-slot pre-push when `d0` is slot-resident.
func xaBeWasmEmitSlotOp(ins any, op any, d0 any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	sk := xaBeWasmSlotOf(d0, fx_2)
	return xaBeWasmStrCase(
		op,
		"h.const"(
			func() any {
				if (!(xaBeWasmKconstOf(d0, fx_2) == nil)) {
					return alCons(acc, mc)
				} else {
					vt := xaBeWasmLvt(d0, fx_2)
					r := xaBeWasmOp(alHead(args), vt, true, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
					return alCons(xaBeWasmSetPre(d0, sk, vt, fx_2, alHead(r)), alTail(r))
				}
			}(),
		),
		"l.fix.word"(
			func() any {
				if alTruthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0")) {
					return xaBeWasmMove(ins, fx_2, mc, acc)
				} else {
					r := xaBeWasmOp(alHead(args), 126, nil, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
					return alCons(xaBeWasmSetPre(d0, sk, 126, fx_2, alCons(131, xaObjWasmI64Const(-8, alHead(r)))), alTail(r))
				}
			}(),
		),
		"l.tag"(
			func() any {
				r := xaBeWasmOp(alHead(args), 126, nil, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
				return alCons(xaBeWasmSetPre(
					d0,
					sk,
					126,
					fx_2,
					alCons(124, xaObjWasmI64Const(xaAirVOpArg1(nth(1, args)), alHead(r))),
				), alTail(r))
			}(),
		),
		else_(
			func() any {
				r := xaBeWasmOp(alHead(args), 126, nil, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
				return alCons(xaBeWasmSetPre(d0, sk, 126, fx_2, alCons(131, xaObjWasmI64Const(-8, alHead(r)))), alTail(r))
			}(),
		),
	)
}

// Fast exact f32 bit pattern for common float constants, avoiding `f64.const + f32.demote_f64` (returns u32 bits or nil).
func xaBeWasmF32ExactBits(f64Bits any) any {
	if (f64Bits == 0) {
		return 0
	} else if (f64Bits == -9223372036854775808) {
		return 2147483648
	} else if (f64Bits == 4607182418800017408) {
		return 1065353216
	} else if (f64Bits == -4616189618054758400) {
		return 3212836864
	} else if (f64Bits == 4602678819172646912) {
		return 1056964608
	} else if (f64Bits == 4611686018427387904) {
		return 1073741824
	} else {
		return nil
	}
}

