// [Alien pure view (go) | 111 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Emit raw x86-64 machine-code bytes onto an xa-asm accumulator.
// local
func xaR5xRaw(acc any, bs any) any {
	return xaAsm(acc, ascii(xaMdBytesLoop(bs, nil)))
}

// Emit legacy `66 [REX] 0F opc dst, src` (reg-reg).
func xaR5xSse2(acc any, opc any, dst any, src any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaR5xRaw(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, opc, m} }; return []any{102, rex, 15, opc, m} }(),
	)
}

// Emit legacy `66 [REX] 0F 38 opc dst, src` (SSSE3 reg-reg, e.g. pshufb=0, pabsw=29).
// local
func xaR5xSse38(acc any, opc any, dst any, src any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaR5xRaw(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, 56, opc, m} }; return []any{102, rex, 15, 56, opc, m} }(),
	)
}

// Emit legacy `66 [REX.B] 0F opc /ext dst, imm8` (e.g. psrlw=113/2, psraw=113/4, psrad=114/4).
// local
func xaR5xSseImm(acc any, opc any, ext any, dst any, imm any) any {
	rex := xaMdRex(0, dst)
	m := xaMdModrm(ext, dst)
	return xaR5xRaw(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, opc, m, imm} }; return []any{102, rex, 15, opc, m, imm} }(),
	)
}

// Emit legacy `pfx [REX] 0F opc xmm/[base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0).
// local
func xaR5xXmmMem(acc any, pfx any, opc any, xmm any, base any, disp any) any {
	rex := xaMdRex(xmm, base)
	m0 := ((alMod(xmm, 8) * 8) + alMod(base, 8))
	d := alMod((disp + 256), 256)
	m := func() any { if (disp == 0) { return m0 }; return (64 + m0) }()
	tail := func() any { if (disp == 0) { return []any{m} }; return []any{m, d} }()
	return xaR5xRaw(
		acc,
		func() any { if (rex == 0) { return alCons(pfx, alCons(15, alCons(opc, tail))) }; return alCons(pfx, alCons(rex, alCons(15, alCons(opc, tail)))) }(),
	)
}

// Emit legacy `movd xmm, [base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0).
// local
func xaR5xMovdXm(acc any, xmm any, base any, disp any) any {
	return xaR5xXmmMem(acc, 102, 110, xmm, base, disp)
}

// Emit legacy `movd [base + disp8], xmm` (base != rsp/rbp/r12/r13).
// local
func xaR5xMovdMx(acc any, base any, disp any, xmm any) any {
	return xaR5xXmmMem(acc, 102, 126, xmm, base, disp)
}

// Emit legacy `movq xmm, [base + disp8]` (`F3 [REX] 0F 7E`, base != rsp/rbp/r12/r13).
// local
func xaR5xMovqXm(acc any, xmm any, base any, disp any) any {
	return xaR5xXmmMem(acc, 243, 126, xmm, base, disp)
}

// Emit legacy `movq [base + disp8], xmm` (`66 [REX] 0F D6`, base != rsp/rbp/r12/r13).
func xaR5xMovqMx(acc any, base any, disp any, xmm any) any {
	return xaR5xXmmMem(acc, 102, 214, xmm, base, disp)
}

// Emit exact 16-bit store `mov [base + disp8], r16` (r < 8, base != rsp/rbp/r12/r13).
// local
func xaR5xSt16(acc any, base any, disp any, r any) any {
	rex := xaMdRex(r, base)
	m0 := ((alMod(r, 8) * 8) + alMod(base, 8))
	d := alMod((disp + 256), 256)
	if (disp == 0) {
		return xaR5xRaw(
			acc,
			func() any { if (rex == 0) { return []any{102, 137, m0} }; return []any{102, rex, 137, m0} }(),
		)
	} else {
		return xaR5xRaw(
			acc,
			func() any { if (rex == 0) { return []any{102, 137, (64 + m0), d} }; return []any{102, rex, 137, (64 + m0), d} }(),
		)
	}
}

// Emit exact 3-byte store of low 24 bits of eax into [base + 0..2] (base != rsp/rbp/r12/r13).
// local
func xaR5xSt3Eax(acc any, base any) any {
	return xaAsm(xaR5xSt16(acc, base, 0, 0), shrRi(0, 16), movMr8(base, 2, 0))
}

// Emit 3-byte VEX memory instruction (`[base + disp]`, handles all 16 GPRs including rsp/rbp/r12/r13).
// local
func xaR5xVmem(acc any, mmmmm any, l any, pp any, opc any, reg any, base any, disp any) any {
	rInv := func() any { if (reg >= 8) { return 0 }; return 128 }()
	bInv := func() any { if (base >= 8) { return 0 }; return 32 }()
	b1 := (rInv + 64 + bInv + mmmmm)
	b2 := (120 + (l * 4) + pp)
	b3 := alMod(base, 8)
	sib := (b3 == 4)
	d0 := ((disp == 0) && (!(b3 == 5)))
	d8 := ((!alTruthy(d0)) && (disp >= -128) && (disp <= 127))
	modb := func() any {
		if alTruthy(d0) {
			return 0
		} else if alTruthy(d8) {
			return 64
		} else {
			return 128
		}
	}()
	mrm := (modb + (alMod(reg, 8) * 8) + b3)
	u32 := func() any { if (disp < 0) { return (disp + 4294967296) }; return disp }()
	tail := func() any {
		if alTruthy(d0) {
			return nil
		} else if alTruthy(d8) {
			return []any{alMod((disp + 256), 256)}
		} else {
			return []any{
				alMod(u32, 256),
				alMod(alDiv(u32, 256), 256),
				alMod(alDiv(u32, 65536), 256),
				alMod(alDiv(u32, 16777216), 256),
			}
		}
	}()
	ms := func() any { if alTruthy(sib) { return alCons(mrm, alCons(36, tail)) }; return alCons(mrm, tail) }()
	return xaR5xRaw(acc, alCons(196, alCons(b1, alCons(b2, alCons(opc, ms)))))
}

// Emit 8-pixel IJG YCbCr->RGB24/RGBA32 AVX2 body (ymm0=Y, ymm1=Cb, ymm2=Cr, r9=bpp, rsi=dp; advances rsi).
// local
func xaR5xIjgYccBody(acc any, lblA any, lblD any) any {
	a0 := xaR5xVex(xaR5xVex(acc, 1, 0, 1, 1, 250, 1, 8, -1), 1, 0, 1, 2, 250, 2, 8, -1)
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a0, 2, 0, 1, 2, 64, 3, 10, -1), 1, 0, 1, 3, 254, 3, 9, -1),
			1,
			0,
			1,
			3,
			114,
			4,
			3,
			16,
		),
		1,
		0,
		1,
		3,
		254,
		3,
		0,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(a1, 2, 0, 1, 1, 64, 4, 11, -1), 2, 0, 1, 2, 64, 5, 12, -1),
					1,
					0,
					1,
					4,
					254,
					4,
					5,
					-1,
				),
				1,
				0,
				1,
				4,
				254,
				4,
				9,
				-1,
			),
			1,
			0,
			1,
			4,
			114,
			4,
			4,
			16,
		),
		1,
		0,
		1,
		4,
		254,
		4,
		0,
		-1,
	)
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a2, 2, 0, 1, 1, 64, 5, 13, -1), 1, 0, 1, 5, 254, 5, 9, -1),
			1,
			0,
			1,
			5,
			114,
			4,
			5,
			16,
		),
		1,
		0,
		1,
		5,
		254,
		5,
		0,
		-1,
	)
	a4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(a3, 1, 0, 1, 6, 239, 6, 6, -1), 2, 0, 1, 3, 61, 3, 6, -1),
						2,
						0,
						1,
						3,
						57,
						3,
						14,
						-1,
					),
					2,
					0,
					1,
					4,
					61,
					4,
					6,
					-1,
				),
				2,
				0,
				1,
				4,
				57,
				4,
				14,
				-1,
			),
			2,
			0,
			1,
			5,
			61,
			5,
			6,
			-1,
		),
		2,
		0,
		1,
		5,
		57,
		5,
		14,
		-1,
	)
	a5 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(a4, 1, 0, 1, 4, 114, 6, 4, 8), 1, 0, 1, 5, 114, 6, 5, 16),
				1,
				0,
				1,
				3,
				235,
				3,
				4,
				-1,
			),
			1,
			0,
			1,
			3,
			235,
			3,
			5,
			-1,
		),
		cmpRi(9, 4),
		jcc("e", lblA),
	)
	a6 := xaR5xVmem(
		xaR5xVex(
			xaR5xVmem(xaR5xVex(a5, 2, 0, 1, 3, 0, 3, 15, -1), 1, 0, 2, 127, 3, 6, 0),
			3,
			0,
			1,
			0,
			57,
			3,
			4,
			1,
		),
		1,
		0,
		2,
		127,
		4,
		6,
		12,
	)
	a7 := xaAsm(a6, addRi(6, 24), jmp(lblD), label(lblA))
	a8 := xaR5xVex(a7, 1, 0, 1, 3, 235, 3, 15, -1)
	return xaAsm(a8, vmovdquMy(6, 0, 3), addRi(6, 32), label(lblD))
}

// Emit 8-pair (16-pixel) fancy h2v2 (9:3:3:1) chroma upsample from [b0-1..b0+8] & [b1-1..b1+8] into 16x i16 in `ymm dst`.
// Uses 4 loads + vpslldq/vpalignr to derive s_cur from s_prev/s_next (0 mid loads!), only xmm3..xmm7 scratch.
// local
func xaR5xUp42016(acc any, dst any, b0 any, b1 any) any {
	a0 := xaR5xVmem(xaR5xVmem(acc, 2, 0, 1, 48, 3, b0, -1), 2, 0, 1, 48, 6, b1, -1)
	a1 := xaR5xVex(
		xaR5xVex(xaR5xVex(a0, 1, 0, 0, 3, 253, 7, 3, -1), 1, 0, 0, 7, 253, 7, 3, -1),
		1,
		0,
		0,
		7,
		253,
		3,
		6,
		-1,
	)
	a4 := xaR5xVmem(xaR5xVmem(a1, 2, 0, 1, 48, 5, b0, 1), 2, 0, 1, 48, 6, b1, 1)
	a5 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(a4, 1, 0, 0, 5, 253, 7, 5, -1), 1, 0, 0, 7, 253, 7, 5, -1),
				1,
				0,
				0,
				7,
				253,
				5,
				6,
				-1,
			),
			1,
			0,
			0,
			4,
			115,
			7,
			3,
			12,
		),
		3,
		0,
		0,
		5,
		15,
		4,
		4,
		14,
	)
	a6 := xaR5xVex(xaR5xVex(a5, 1, 0, 0, 4, 253, 6, 4, -1), 1, 0, 0, 6, 253, 6, 4, -1)
	a7 := xaR5xVex(
		xaR5xVex(
			xaR5xVmem(xaR5xVex(a6, 1, 0, 0, 6, 253, 7, 3, -1), 1, 0, 2, 111, 4, 4, 0),
			1,
			0,
			0,
			7,
			253,
			7,
			4,
			-1,
		),
		1,
		0,
		0,
		7,
		113,
		2,
		7,
		4,
	)
	a8 := xaR5xVex(
		xaR5xVex(
			xaR5xVmem(xaR5xVex(a7, 1, 0, 0, 6, 253, 6, 5, -1), 1, 0, 2, 111, 4, 4, 16),
			1,
			0,
			0,
			6,
			253,
			6,
			4,
			-1,
		),
		1,
		0,
		0,
		6,
		113,
		2,
		6,
		4,
	)
	return xaR5xVex(
		xaR5xVex(xaR5xVex(a8, 1, 0, 0, 7, 97, 3, 6, -1), 1, 0, 0, 7, 105, 4, 6, -1),
		3,
		0,
		1,
		3,
		56,
		dst,
		4,
		1,
	)
}

// Emit 16-pixel 16-bit AVX2 IJG YCbCr->RGB24 body (ymm0=Y u16[16], ymm1=Cb u16[16], ymm2=Cr u16[16], rsi=dp; advances rsi+=48).
// Constants: ymm8=128 (i16), ymm9=16384 (i32), ymm10=13173 (i16), ymm11=25297 (i16), ymm12=(-11277,-23401) (i16 pairs),
// ymm13=rg0, ymm14=b0, [rsp+64]=rg1(32B), [rsp+96]=b1(32B). Exact bit-for-bit IJG parity!
// local
func xaR5xIjgYcc16Rgb24(acc any) any {
	a0 := xaR5xVex(xaR5xVex(acc, 1, 0, 1, 1, 249, 1, 8, -1), 1, 0, 1, 2, 249, 2, 8, -1)
	a1 := xaR5xVex(
		xaR5xVex(xaR5xVex(a0, 2, 0, 1, 2, 11, 3, 10, -1), 1, 0, 1, 3, 253, 3, 2, -1),
		1,
		0,
		1,
		3,
		253,
		3,
		0,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(xaR5xVex(a1, 2, 0, 1, 1, 11, 5, 11, -1), 1, 0, 1, 5, 253, 5, 1, -1),
		1,
		0,
		1,
		5,
		253,
		5,
		0,
		-1,
	)
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a2, 1, 0, 1, 1, 97, 6, 2, -1), 1, 0, 1, 1, 105, 7, 2, -1),
			1,
			0,
			1,
			6,
			245,
			6,
			12,
			-1,
		),
		1,
		0,
		1,
		7,
		245,
		7,
		12,
		-1,
	)
	a4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(a3, 1, 0, 1, 6, 254, 6, 9, -1), 1, 0, 1, 7, 254, 7, 9, -1),
					1,
					0,
					1,
					6,
					114,
					4,
					6,
					15,
				),
				1,
				0,
				1,
				7,
				114,
				4,
				7,
				15,
			),
			1,
			0,
			1,
			6,
			107,
			4,
			7,
			-1,
		),
		1,
		0,
		1,
		4,
		253,
		4,
		0,
		-1,
	)
	a5 := xaR5xVex(xaR5xVex(a4, 1, 0, 1, 3, 103, 3, 4, -1), 1, 0, 1, 5, 103, 5, 5, -1)
	a6 := xaR5xVex(
		xaR5xVex(xaR5xVex(a5, 2, 0, 1, 3, 0, 6, 13, -1), 2, 0, 1, 5, 0, 7, 14, -1),
		1,
		0,
		1,
		6,
		235,
		6,
		7,
		-1,
	)
	a7 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaAsm(a6, vmovdquYm(4, 4, 64), vmovdquYm(7, 4, 96)), 2, 0, 1, 3, 0, 3, 4, -1),
			2,
			0,
			1,
			5,
			0,
			5,
			7,
			-1,
		),
		1,
		0,
		1,
		3,
		235,
		3,
		5,
		-1,
	)
	a8 := xaR5xVmem(
		xaR5xVex(
			xaR5xVmem(
				xaR5xVex(
					xaR5xVmem(xaR5xVmem(a7, 1, 0, 2, 127, 6, 6, 0), 1, 0, 1, 214, 3, 6, 16),
					3,
					0,
					1,
					0,
					57,
					6,
					4,
					1,
				),
				1,
				0,
				2,
				127,
				4,
				6,
				24,
			),
			3,
			0,
			1,
			0,
			57,
			3,
			7,
			1,
		),
		1,
		0,
		1,
		214,
		7,
		6,
		40,
	)
	return xaAsm(a8, addRi(6, 48))
}

// Emit 4-pair fancy h2v2 (9:3:3:1) chroma upsample from [b0-1] and [b1-1] into 8x i32 in `ymm dst`.
// local
func xaR5xUp4208(acc any, dst any, b0 any, b1 any) any {
	a0 := xaR5xVmem(xaR5xVmem(acc, 2, 0, 1, 48, 3, b0, -1), 2, 0, 1, 48, 4, b1, -1)
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(a0, 1, 0, 0, 3, 253, 5, 3, -1), 1, 0, 0, 5, 253, 5, 3, -1),
						1,
						0,
						0,
						5,
						253,
						3,
						4,
						-1,
					),
					1,
					0,
					0,
					4,
					115,
					3,
					3,
					2,
				),
				1,
				0,
				0,
				5,
				115,
				3,
				3,
				4,
			),
			1,
			0,
			0,
			4,
			253,
			6,
			4,
			-1,
		),
		1,
		0,
		0,
		6,
		253,
		6,
		4,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVmem(xaR5xVex(a1, 1, 0, 0, 6, 253, 7, 3, -1), 1, 0, 2, 111, 4, 4, 0),
			1,
			0,
			0,
			7,
			253,
			7,
			4,
			-1,
		),
		1,
		0,
		0,
		7,
		113,
		2,
		7,
		4,
	)
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVmem(xaR5xVex(a2, 1, 0, 0, 6, 253, 6, 5, -1), 1, 0, 2, 111, 4, 4, 16),
			1,
			0,
			0,
			6,
			253,
			6,
			4,
			-1,
		),
		1,
		0,
		0,
		6,
		113,
		2,
		6,
		4,
	)
	return xaR5xVex(xaR5xVex(a3, 1, 0, 0, 7, 97, 7, 6, -1), 2, 0, 1, 0, 51, dst, 7, -1)
}

// Emit simultaneous 256-bit AVX2 fancy 4:2:0 upsample for BOTH U (r1,r10 -> ymm1) and V (r12,r13 -> ymm2) in 1 pass!
// local
func xaR5xUp420Uv16(acc any) any {
	a0 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(acc, 2, 0, 1, 48, 3, 1, -1), 2, 0, 1, 48, 6, 12, -1),
		3,
		0,
		1,
		3,
		56,
		3,
		6,
		1,
	)
	a1 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a0, 2, 0, 1, 48, 4, 10, -1), 2, 0, 1, 48, 6, 13, -1),
		3,
		0,
		1,
		4,
		56,
		4,
		6,
		1,
	)
	a2 := xaR5xVex(
		xaR5xVex(xaR5xVex(a1, 1, 0, 1, 3, 253, 7, 3, -1), 1, 0, 1, 7, 253, 7, 3, -1),
		1,
		0,
		1,
		7,
		253,
		3,
		4,
		-1,
	)
	a3 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a2, 2, 0, 1, 48, 5, 1, 1), 2, 0, 1, 48, 6, 12, 1),
		3,
		0,
		1,
		5,
		56,
		5,
		6,
		1,
	)
	a4 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a3, 2, 0, 1, 48, 4, 10, 1), 2, 0, 1, 48, 6, 13, 1),
		3,
		0,
		1,
		4,
		56,
		4,
		6,
		1,
	)
	a5 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(a4, 1, 0, 1, 5, 253, 7, 5, -1), 1, 0, 1, 7, 253, 7, 5, -1),
				1,
				0,
				1,
				7,
				253,
				5,
				4,
				-1,
			),
			1,
			0,
			1,
			4,
			115,
			7,
			3,
			12,
		),
		3,
		0,
		1,
		5,
		15,
		4,
		4,
		14,
	)
	a6 := xaAsm(
		xaR5xVex(xaR5xVex(a5, 1, 0, 1, 4, 253, 6, 4, -1), 1, 0, 1, 6, 253, 6, 4, -1),
		vmovdquYm(4, 4, 0),
	)
	a7 := xaR5xVex(
		xaR5xVex(xaR5xVex(a6, 1, 0, 1, 6, 253, 7, 3, -1), 1, 0, 1, 7, 253, 7, 4, -1),
		1,
		0,
		1,
		7,
		113,
		2,
		7,
		4,
	)
	a8 := xaR5xVex(
		xaR5xVex(xaR5xVex(a7, 1, 0, 1, 6, 253, 6, 5, -1), 1, 0, 1, 6, 253, 6, 4, -1),
		1,
		0,
		1,
		6,
		113,
		2,
		6,
		4,
	)
	return xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a8, 1, 0, 1, 7, 97, 3, 6, -1), 1, 0, 1, 7, 105, 4, 6, -1),
			3,
			0,
			1,
			3,
			70,
			1,
			4,
			32,
		),
		3,
		0,
		1,
		3,
		70,
		2,
		4,
		49,
	)
}

// Emit flt 10 bpp=5 (Fused 1-pass 16-pixel 16-bit AVX2 vpmulhuw VP8 Fancy 4:2:0 Upsampling + exact libwebp VP8YuvToRgb_C -> RGBA8!).
// local
func xaR5xVp8FancyOnto(acc any) any {
	vf0 := xaAsm(
		acc,
		label("Lr5c_vp8_fancy"),
		push(3),
		push(12),
		push(13),
		push(14),
		subRi(4, 136),
		movMr(4, 96, 11),
		movRr(3, 8),
		addRi(3, 1),
		shrRi(3, 1),
		movRr(11, 3),
		subRi(11, 2),
		cmpRi(11, 8),
		jcc("l", "Lr5c_vf_z"),
		andRi(11, -8),
		shlRi(11, 1),
		movRr(0, 8),
		subRi(0, 2),
		cmpRi(0, 16),
		jcc("l", "Lr5c_vf_z"),
		andRi(0, -16),
		cmpRr(0, 11),
		cmovcc("l", 11, 0),
		movRr(14, 11),
	)
	vf1 := xaR5xVsplat32(
		xaR5xVsplat32(
			xaR5xVsplat32(
				xaR5xVsplat32(
					xaR5xVsplat32(
						xaR5xVsplat32(
							xaR5xVsplat32(
								xaR5xVsplat32(
									xaAsm(
										xaR5xVsplat32(
											xaR5xSt32s(
												xaR5xSt32s(vf0, 0, 0, []any{524296, 524296, 524296, 524296}),
												0,
												16,
												[]any{524296, 524296, 524296, 524296},
											),
											7,
											0,
											xaR5xP16(17685, 17685),
										),
										vmovdquMy(4, 64, 7),
									),
									8,
									0,
									xaR5xP16(19077, 19077),
								),
								9,
								0,
								xaR5xP16(26149, 26149),
							),
							10,
							0,
							xaR5xP16(-14234, -14234),
						),
						11,
						0,
						xaR5xP16(6419, 6419),
					),
					12,
					0,
					xaR5xP16(13320, 13320),
				),
				13,
				0,
				xaR5xP16(8708, 8708),
			),
			14,
			0,
			xaR5xP16(255, 255),
		),
		15,
		0,
		xaR5xP16(33050, 33050),
	)
	vf2 := xaAsm(
		vf1,
		addRi(2, 2),
		addRi(6, 8),
		xorRr(7, 7),
		cmpRi(9, 14),
		jcc("ne", "Lr5c_vf_npl"),
		movRm(10, 1, 8),
		movRm(12, 1, 16),
		movRm(13, 1, 24),
		movRm(1, 1, 0),
		addRi(1, 1),
		addRi(10, 1),
		addRi(12, 1),
		addRi(13, 1),
		jmp("Lr5c_vf_lp"),
		label("Lr5c_vf_npl"),
		addRi(1, 1),
		cmpRi(9, 15),
		jcc("e", "Lr5c_vf_dir"),
		movRr(10, 1),
		addRr(10, 3),
		movRr(12, 10),
		addRr(12, 3),
		movRr(13, 12),
		addRr(13, 3),
		jmp("Lr5c_vf_lp"),
		label("Lr5c_vf_dir"),
		movRm(0, 4, 96),
		movRr(7, 0),
		shrRi(7, 4),
		andRi(7, 3),
		shrRi(0, 8),
		movRr(10, 1),
		cmpRi(7, 1),
		jcc("ne", "Lr5c_vf_dm"),
		addRr(10, 0),
		jmp("Lr5c_vf_dv"),
		label("Lr5c_vf_dm"),
		cmpRi(7, 2),
		jcc("ne", "Lr5c_vf_dv"),
		subRr(10, 0),
		label("Lr5c_vf_dv"),
		movRr(3, 0),
		shlRi(3, 3),
		shlRi(0, 1),
		addRr(3, 0),
		movRr(12, 1),
		addRr(12, 3),
		movRr(13, 10),
		addRr(13, 3),
		cmpRi(7, 3),
		jcc("e", "Lr5c_vf_nr"),
		label("Lr5c_vf_lp"),
	)
	vf2b := xaAsm(xaR5xUp420Uv16(vf2), jmp("Lr5c_vf_cv"), label("Lr5c_vf_nr"))
	vf2n := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVmem(vf2b, 2, 0, 1, 48, 3, 1, 0), 1, 0, 0, 3, 105, 4, 3, -1),
							1,
							0,
							0,
							3,
							97,
							3,
							3,
							-1,
						),
						3,
						0,
						1,
						3,
						56,
						1,
						4,
						1,
					),
					2,
					0,
					1,
					48,
					3,
					12,
					0,
				),
				1,
				0,
				0,
				3,
				105,
				4,
				3,
				-1,
			),
			1,
			0,
			0,
			3,
			97,
			3,
			3,
			-1,
		),
		3,
		0,
		1,
		3,
		56,
		2,
		4,
		1,
	)
	vf3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(xaAsm(vf2n, label("Lr5c_vf_cv")), 2, 1, 1, 48, 0, 2, 0),
				1,
				0,
				1,
				0,
				113,
				6,
				0,
				8,
			),
			1,
			0,
			1,
			1,
			113,
			6,
			1,
			8,
		),
		1,
		0,
		1,
		2,
		113,
		6,
		2,
		8,
	)
	vf4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(vf3, 1, 0, 1, 0, 228, 0, 8, -1), 1, 0, 1, 2, 228, 3, 9, -1),
				1,
				0,
				1,
				0,
				253,
				4,
				10,
				-1,
			),
			1,
			0,
			1,
			3,
			253,
			3,
			4,
			-1,
		),
		1,
		0,
		1,
		3,
		113,
		4,
		3,
		6,
	)
	vf5 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(vf4, 1, 0, 1, 1, 228, 4, 11, -1), 1, 0, 1, 2, 228, 5, 12, -1),
					1,
					0,
					1,
					0,
					253,
					6,
					13,
					-1,
				),
				1,
				0,
				1,
				6,
				249,
				6,
				4,
				-1,
			),
			1,
			0,
			1,
			6,
			249,
			4,
			5,
			-1,
		),
		1,
		0,
		1,
		4,
		113,
		4,
		4,
		6,
	)
	vf6 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaAsm(vf5, vmovdquYm(7, 4, 64)), 1, 0, 1, 1, 228, 5, 15, -1),
				1,
				0,
				1,
				5,
				249,
				5,
				7,
				-1,
			),
			1,
			0,
			1,
			0,
			237,
			5,
			5,
			-1,
		),
		1,
		0,
		1,
		5,
		113,
		4,
		5,
		6,
	)
	vf7 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(vf6, 1, 0, 1, 3, 103, 3, 5, -1), 1, 0, 1, 4, 103, 4, 14, -1),
							1,
							0,
							1,
							3,
							96,
							6,
							4,
							-1,
						),
						1,
						0,
						1,
						3,
						104,
						7,
						4,
						-1,
					),
					1,
					0,
					1,
					6,
					97,
					1,
					7,
					-1,
				),
				1,
				0,
				1,
				6,
				105,
				2,
				7,
				-1,
			),
			3,
			0,
			1,
			1,
			70,
			3,
			2,
			32,
		),
		3,
		0,
		1,
		1,
		70,
		4,
		2,
		49,
	)
	return xaAsm(
		vf7,
		vmovdquMy(6, 0, 3),
		vmovdquMy(6, 32, 4),
		addRi(2, 16),
		addRi(1, 8),
		addRi(10, 8),
		addRi(12, 8),
		addRi(13, 8),
		addRi(6, 64),
		subRi(11, 16),
		jcc("e", "Lr5c_vf_ok"),
		cmpRi(7, 3),
		jcc("ne", "Lr5c_vf_lp"),
		jmp("Lr5c_vf_nr"),
		label("Lr5c_vf_ok"),
		testRi(8, 1),
		jcc("ne", "Lr5c_vf_ret"),
		cmpRi(8, 20),
		jcc("b", "Lr5c_vf_ret"),
		movRr(0, 8),
		subRi(0, 4),
		cmpRr(14, 0),
		jcc("ae", "Lr5c_vf_ret"),
		movRr(3, 14),
		addRi(3, 20),
		subRr(3, 8),
		cmpRi(3, 0),
		jcc("le", "Lr5c_vf_ret"),
		subRr(2, 3),
		movRr(11, 3),
		shlRi(11, 2),
		subRr(6, 11),
		shrRi(3, 1),
		subRr(1, 3),
		subRr(10, 3),
		subRr(12, 3),
		subRr(13, 3),
		movRr(14, 0),
		movRi(11, 16),
		cmpRi(7, 3),
		jcc("ne", "Lr5c_vf_lp"),
		jmp("Lr5c_vf_nr"),
		label("Lr5c_vf_ret"),
		movRr(0, 14),
		jmp("Lr5c_vf_dn"),
		label("Lr5c_vf_z"),
		xorRr(0, 0),
		label("Lr5c_vf_dn"),
		vzeroupper(),
		addRi(4, 136),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		jmp(29),
	)
}

// local
func xaR5xColorYccOnto(acc any) any {
	v0 := xaAsm(
		acc,
		label("Lr5c_vp8_yuv"),
		cmpRi(8, 8),
		jcc("b", 28),
		subRi(4, 72),
		movRr(11, 8),
		andRi(11, -8),
		movMr(4, 64, 11),
		movRr(10, 1),
		addRr(10, 8),
	)
	v1 := xaR5xVsplat32(
		xaR5xVsplat32(
			xaR5xVsplat32(
				xaR5xVsplat32(
					xaR5xVsplat32(
						xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(v0, 8, 0, 19077), 9, 0, 26149), 10, 0, -14234),
						11,
						0,
						6419,
					),
					12,
					0,
					13320,
				),
				13,
				0,
				8708,
			),
			14,
			0,
			33050,
		),
		15,
		0,
		-17685,
	)
	v2 := xaAsm(
		xaR5xVsplat32(xaAsm(xaR5xVsplat32(v1, 7, 0, 255), vmovdquMy(4, 0, 7)), 7, 0, -16777216),
		vmovdquMy(4, 32, 7),
		label("Lr5c_vp8_lp"),
	)
	v3 := xaR5xVmem(
		xaR5xVmem(xaR5xVmem(v2, 2, 1, 1, 49, 0, 2, 0), 2, 1, 1, 49, 1, 1, 0),
		2,
		1,
		1,
		49,
		2,
		10,
		0,
	)
	v4 := xaR5xVex(xaR5xVex(v3, 2, 0, 1, 0, 64, 0, 8, -1), 1, 0, 1, 0, 114, 2, 0, 8)
	v5 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(v4, 2, 0, 1, 2, 64, 3, 9, -1), 1, 0, 1, 3, 114, 2, 3, 8),
				1,
				0,
				1,
				3,
				254,
				3,
				0,
				-1,
			),
			1,
			0,
			1,
			3,
			254,
			3,
			10,
			-1,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		6,
	)
	v6 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(v5, 2, 0, 1, 1, 64, 4, 11, -1), 1, 0, 1, 4, 114, 2, 4, 8),
							2,
							0,
							1,
							2,
							64,
							5,
							12,
							-1,
						),
						1,
						0,
						1,
						5,
						114,
						2,
						5,
						8,
					),
					1,
					0,
					1,
					0,
					250,
					4,
					4,
					-1,
				),
				1,
				0,
				1,
				4,
				250,
				4,
				5,
				-1,
			),
			1,
			0,
			1,
			4,
			254,
			4,
			13,
			-1,
		),
		1,
		0,
		1,
		4,
		114,
		4,
		4,
		6,
	)
	v7 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(v6, 2, 0, 1, 1, 64, 5, 14, -1), 1, 0, 1, 5, 114, 2, 5, 8),
				1,
				0,
				1,
				5,
				254,
				5,
				0,
				-1,
			),
			1,
			0,
			1,
			5,
			254,
			5,
			15,
			-1,
		),
		1,
		0,
		1,
		5,
		114,
		4,
		5,
		6,
	)
	v8 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaAsm(xaR5xVex(v7, 1, 0, 1, 6, 239, 6, 6, -1), vmovdquYm(7, 4, 0)),
							2,
							0,
							1,
							3,
							61,
							3,
							6,
							-1,
						),
						2,
						0,
						1,
						3,
						57,
						3,
						7,
						-1,
					),
					2,
					0,
					1,
					4,
					61,
					4,
					6,
					-1,
				),
				2,
				0,
				1,
				4,
				57,
				4,
				7,
				-1,
			),
			2,
			0,
			1,
			5,
			61,
			5,
			6,
			-1,
		),
		2,
		0,
		1,
		5,
		57,
		5,
		7,
		-1,
	)
	v9 := xaR5xVex(
		xaAsm(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(v8, 1, 0, 1, 4, 114, 6, 4, 8), 1, 0, 1, 5, 114, 6, 5, 16),
					1,
					0,
					1,
					3,
					235,
					3,
					4,
					-1,
				),
				1,
				0,
				1,
				3,
				235,
				3,
				5,
				-1,
			),
			vmovdquYm(7, 4, 32),
		),
		1,
		0,
		1,
		3,
		235,
		3,
		7,
		-1,
	)
	v10 := xaAsm(
		v9,
		vmovdquMy(6, 0, 3),
		addRi(2, 8),
		addRi(1, 8),
		addRi(10, 8),
		addRi(6, 32),
		subRi(11, 8),
		jcc("ne", "Lr5c_vp8_lp"),
		movRm(0, 4, 64),
		addRi(4, 72),
		vzeroupper(),
		jmp(29),
	)
	vf7 := xaR5xVp8FancyOnto(v10)
	c0 := xaAsm(
		vf7,
		label("Lr5c_ycc"),
		movRr(0, 11),
		andRi(0, 15),
		cmpRi(0, 2),
		jcc("ne", 28),
		cmpRi(7, 9),
		jcc("ne", "Lr5c_ycc_chk"),
		cmpRi(9, 5),
		jcc("e", "Lr5c_vp8_yuv"),
		label("Lr5c_ycc_chk"),
		cmpRi(9, 5),
		jcc("e", "Lr5c_vp8_fancy"),
		cmpRi(9, 14),
		jcc("e", "Lr5c_vp8_fancy"),
		cmpRi(9, 15),
		jcc("e", "Lr5c_vp8_fancy"),
		cmpRi(9, 3),
		jcc("e", "Lr5c_ycc_ok"),
		cmpRi(9, 4),
		jcc("e", "Lr5c_ycc_ok"),
		cmpRi(9, 11),
		jcc("e", "Lr5c_ycc_ok"),
		cmpRi(9, 12),
		jcc("ne", 28),
		label("Lr5c_ycc_ok"),
		push(3),
		push(12),
		push(13),
		push(14),
		subRi(4, 136),
		movRr(0, 11),
		shlRi(0, 8),
		movMr(4, 128, 0),
	)
	c0b := xaAsm(
		c0,
		cmpRi(7, 10),
		jcc("ne", "Lr5c_8px_init"),
		cmpRi(9, 3),
		jcc("e", "Lr5c_16_ok"),
		cmpRi(9, 11),
		jcc("e", "Lr5c_16_ok"),
		cmpRi(9, 12),
		jcc("ne", "Lr5c_8px_init"),
		label("Lr5c_16_ok"),
		movRr(3, 8),
		addRi(3, 1),
		shrRi(3, 1),
		movRr(11, 3),
		subRi(11, 2),
		cmpRi(11, 8),
		jcc("l", "Lr5c_8px_init"),
		andRi(11, -8),
		shlRi(11, 1),
		movRr(0, 8),
		subRi(0, 4),
		cmpRi(0, 16),
		jcc("l", "Lr5c_8px_init"),
		andRi(0, -16),
		cmpRr(0, 11),
		cmovcc("l", 11, 0),
		movRr(14, 11),
	)
	c0c := xaR5xVsplat32(
		xaR5xVsplat32(
			xaR5xVsplat32(
				xaR5xVsplat32(
					xaR5xVsplat32(
						xaR5xSt32s(
							xaR5xSt32s(c0b, 0, 0, []any{524296, 524296, 524296, 524296}),
							0,
							16,
							[]any{458759, 458759, 458759, 458759},
						),
						8,
						0,
						xaR5xP16(128, 128),
					),
					9,
					0,
					16384,
				),
				10,
				0,
				xaR5xP16(13173, 13173),
			),
			11,
			0,
			xaR5xP16(25297, 25297),
		),
		12,
		0,
		xaR5xP16(-11277, -23401),
	)
	c0d := xaR5xVex(
		xaR5xVmem(
			xaR5xSt32s(c0c, 0, 32, []any{25167872, 167936009, -2146761856, 92277764}),
			1,
			0,
			2,
			111,
			13,
			4,
			32,
		),
		3,
		0,
		1,
		13,
		56,
		13,
		13,
		1,
	)
	c0e := xaR5xVex(
		xaR5xVmem(
			xaR5xSt32s(c0d, 0, 32, []any{-2147450752, -2139094656, 58753026, -2147188608}),
			1,
			0,
			2,
			111,
			14,
			4,
			32,
		),
		3,
		0,
		1,
		14,
		56,
		14,
		14,
		1,
	)
	c0f := xaAsm(
		xaR5xVex(
			xaR5xVmem(
				xaR5xSt32s(c0e, 0, 64, []any{235307021, -2146498688, -2139062144, -2139062144}),
				1,
				0,
				2,
				111,
				0,
				4,
				64,
			),
			3,
			0,
			1,
			0,
			56,
			0,
			0,
			1,
		),
		vmovdquMy(4, 64, 0),
	)
	c0g := xaAsm(
		xaR5xVex(
			xaR5xVmem(
				xaR5xSt32s(c0f, 0, 96, []any{-2139093632, 125861894, -2139062144, -2139062144}),
				1,
				0,
				2,
				111,
				0,
				4,
				96,
			),
			3,
			0,
			1,
			0,
			56,
			0,
			0,
			1,
		),
		vmovdquMy(4, 96, 0),
		addRi(2, 2),
		addRi(6, 6),
		cmpRi(9, 12),
		jcc("ne", "Lr5c_16_npl"),
		movRm(10, 1, 8),
		movRm(12, 1, 16),
		movRm(13, 1, 24),
		movRm(1, 1, 0),
		addRi(1, 1),
		addRi(10, 1),
		addRi(12, 1),
		addRi(13, 1),
		jmp("Lr5c_420_16lp"),
		label("Lr5c_16_npl"),
		addRi(1, 1),
		cmpRi(9, 11),
		jcc("e", "Lr5c_16_dir"),
		movRr(10, 1),
		addRr(10, 3),
		movRr(12, 10),
		addRr(12, 3),
		movRr(13, 12),
		addRr(13, 3),
		jmp("Lr5c_420_16lp"),
		label("Lr5c_16_dir"),
		movRm(0, 4, 128),
		movRr(3, 0),
		shrRi(3, 16),
		movRr(12, 3),
		shlRi(12, 3),
		addRr(12, 1),
		shrRi(0, 12),
		andRi(0, 3),
		movRr(10, 1),
		movRr(13, 12),
		cmpRi(0, 1),
		jcc("ne", "Lr5c_16_dm2"),
		addRr(10, 3),
		addRr(13, 3),
		jmp("Lr5c_420_16lp"),
		label("Lr5c_16_dm2"),
		cmpRi(0, 2),
		jcc("ne", "Lr5c_16_dm3"),
		subRr(10, 3),
		subRr(13, 3),
		jmp("Lr5c_420_16lp"),
		label("Lr5c_16_dm3"),
		cmpRi(0, 3),
		jcc("ne", "Lr5c_420_16lp"),
	)
	c0g2 := xaAsm(
		xaR5xVmem(
			xaR5xVmem(
				xaR5xVmem(xaR5xVmem(c0g, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16),
				1,
				0,
				2,
				127,
				1,
				4,
				0,
			),
			1,
			0,
			2,
			127,
			0,
			4,
			16,
		),
		label("Lr5c_420_16lp"),
	)
	c0h := xaAsm(
		xaR5xIjgYcc16Rgb24(xaR5xVmem(xaR5xUp42016(xaR5xUp42016(c0g2, 1, 1, 10), 2, 12, 13), 2, 1, 1, 48, 0, 2, 0)),
		addRi(2, 16),
		addRi(1, 8),
		addRi(10, 8),
		addRi(12, 8),
		addRi(13, 8),
		subRi(11, 16),
		jcc("ne", "Lr5c_420_16lp"),
		movRr(0, 14),
		jmp("Lr5c_done"),
		label("Lr5c_8px_init"),
		cmpRi(9, 11),
		jcc("e", "Lr5c_zero"),
		cmpRi(9, 12),
		jcc("e", "Lr5c_zero"),
	)
	c1 := xaR5xVsplat32(
		xaR5xVsplat32(
			xaR5xVsplat32(
				xaR5xVsplat32(
					xaR5xVsplat32(xaR5xVsplat32(xaR5xVsplat32(c0h, 8, 0, 128), 9, 0, 32768), 10, 0, 91881),
					11,
					0,
					-22554,
				),
				12,
				0,
				-46802,
			),
			13,
			0,
			116130,
		),
		14,
		0,
		255,
	)
	c2 := xaAsm(c1, cmpRi(9, 4), jcc("e", "Lr5c_mka"))
	c3 := xaAsm(
		xaR5xVex(
			xaR5xVmem(
				xaR5xSt32s(c2, 0, 32, []any{67240192, 151520773, 235736074, 2155905152}),
				1,
				0,
				2,
				111,
				15,
				4,
				32,
			),
			3,
			0,
			1,
			15,
			56,
			15,
			15,
			1,
		),
		jmp("Lr5c_mkd"),
		label("Lr5c_mka"),
	)
	c4 := xaAsm(
		xaR5xVsplat32(c3, 15, 0, -16777216),
		label("Lr5c_mkd"),
		cmpRi(7, 10),
		jcc("e", "Lr5c_420_init"),
		movRr(11, 8),
		cmpRi(9, 3),
		jcc("ne", "Lr5c_444_c"),
		subRi(11, 2),
		label("Lr5c_444_c"),
		cmpRi(11, 8),
		jcc("l", "Lr5c_zero"),
		andRi(11, -8),
		movRr(14, 11),
		movRr(10, 1),
		addRr(10, 8),
		label("Lr5c_444_lp"),
	)
	c5 := xaR5xIjgYccBody(
		xaR5xVmem(
			xaR5xVmem(xaR5xVmem(c4, 2, 1, 1, 49, 0, 2, 0), 2, 1, 1, 49, 1, 1, 0),
			2,
			1,
			1,
			49,
			2,
			10,
			0,
		),
		"Lr5c_444_a",
		"Lr5c_444_d",
	)
	c6 := xaAsm(
		c5,
		addRi(2, 8),
		addRi(1, 8),
		addRi(10, 8),
		subRi(11, 8),
		jcc("ne", "Lr5c_444_lp"),
		movRr(0, 14),
		jmp("Lr5c_done"),
		label("Lr5c_420_init"),
		movRr(3, 8),
		addRi(3, 1),
		shrRi(3, 1),
		movRr(11, 3),
		subRi(11, 4),
		cmpRi(11, 4),
		jcc("l", "Lr5c_zero"),
		andRi(11, -4),
		shlRi(11, 1),
		movRr(0, 8),
		subRi(0, 2),
		cmpRi(9, 3),
		jcc("ne", "Lr5c_420_m"),
		subRi(0, 2),
		label("Lr5c_420_m"),
		cmpRi(0, 8),
		jcc("l", "Lr5c_zero"),
		andRi(0, -8),
		cmpRr(0, 11),
		cmovcc("l", 11, 0),
		movRr(14, 11),
	)
	c7 := xaAsm(
		xaR5xSt32s(
			xaR5xSt32s(c6, 0, 0, []any{524296, 524296, 524296, 524296}),
			0,
			16,
			[]any{458759, 458759, 458759, 458759},
		),
		addRi(2, 2),
		addRr(6, 9),
		addRr(6, 9),
		addRi(1, 1),
		movRr(10, 1),
		addRr(10, 3),
		movRr(12, 10),
		addRr(12, 3),
		movRr(13, 12),
		addRr(13, 3),
		label("Lr5c_420_lp"),
	)
	c8 := xaR5xIjgYccBody(
		xaR5xVmem(xaR5xUp4208(xaR5xUp4208(c7, 1, 1, 10), 2, 12, 13), 2, 1, 1, 49, 0, 2, 0),
		"Lr5c_420_a",
		"Lr5c_420_d",
	)
	c9 := xaAsm(
		c8,
		addRi(2, 8),
		addRi(1, 4),
		addRi(10, 4),
		addRi(12, 4),
		addRi(13, 4),
		subRi(11, 8),
		jcc("ne", "Lr5c_420_lp"),
		movRr(0, 14),
		jmp("Lr5c_done"),
		label("Lr5c_zero"),
		xorRr(0, 0),
		label("Lr5c_done"),
		vzeroupper(),
		addRi(4, 136),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		jmp(29),
	)
	return c9
}

// Emit 8-pixel RGB24 -> (Y in [ydst], Cb in ymm6, Cr in ymm7) using 4x 16-bit AVX2 vpmaddwd (masks at [rsp+mbase..mbase+95]).
// local
func xaR5xRgb8ToYcc(acc any, src any, ydst any, mbase any) any {
	a0 := xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, src, 0), 1, 0, 2, 126, 1, src, 16)
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVex(xaR5xVmem(a0, 1, 0, 2, 111, 2, 4, mbase), 2, 0, 0, 0, 0, 3, 2, -1),
					1,
					0,
					2,
					111,
					2,
					4,
					(mbase + 16),
				),
				2,
				0,
				0,
				1,
				0,
				4,
				2,
				-1,
			),
			1,
			0,
			0,
			3,
			235,
			3,
			4,
			-1,
		),
		2,
		0,
		0,
		0,
		48,
		3,
		3,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVex(xaR5xVmem(a1, 1, 0, 2, 111, 2, 4, (mbase + 32)), 2, 0, 0, 0, 0, 4, 2, -1),
					1,
					0,
					2,
					111,
					2,
					4,
					(mbase + 48),
				),
				2,
				0,
				0,
				1,
				0,
				5,
				2,
				-1,
			),
			1,
			0,
			0,
			4,
			235,
			4,
			5,
			-1,
		),
		2,
		0,
		0,
		0,
		48,
		4,
		4,
		-1,
	)
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVex(xaR5xVmem(a2, 1, 0, 2, 111, 2, 4, (mbase + 64)), 2, 0, 0, 0, 0, 5, 2, -1),
					1,
					0,
					2,
					111,
					2,
					4,
					(mbase + 80),
				),
				2,
				0,
				0,
				1,
				0,
				6,
				2,
				-1,
			),
			1,
			0,
			0,
			5,
			235,
			5,
			6,
			-1,
		),
		2,
		0,
		0,
		0,
		48,
		5,
		5,
		-1,
	)
	ap := xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a3, 14, 3, 4, 0), 6, 5, 4, 0), 2, 4, 5, 0)
	a4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(ap, 1, 0, 1, 14, 245, 0, 8, -1), 1, 0, 1, 6, 245, 1, 9, -1),
				1,
				0,
				1,
				0,
				254,
				0,
				1,
				-1,
			),
			1,
			0,
			1,
			0,
			254,
			0,
			12,
			-1,
		),
		1,
		0,
		1,
		0,
		114,
		2,
		0,
		16,
	)
	a5 := xaR5xVmem(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a4, 2, 0, 1, 0, 43, 0, 0, -1), 3, 1, 1, 0, 0, 0, 0, 216),
			1,
			0,
			0,
			0,
			103,
			0,
			0,
			-1,
		),
		1,
		0,
		1,
		214,
		0,
		ydst,
		0,
	)
	a6 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(a5, 1, 0, 1, 14, 245, 6, 10, -1), 2, 0, 1, 0, 51, 1, 5, -1),
					1,
					0,
					1,
					1,
					114,
					6,
					1,
					15,
				),
				1,
				0,
				1,
				6,
				254,
				6,
				1,
				-1,
			),
			1,
			0,
			1,
			6,
			254,
			6,
			13,
			-1,
		),
		1,
		0,
		1,
		6,
		114,
		2,
		6,
		16,
	)
	a7 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(a6, 1, 0, 1, 2, 245, 7, 11, -1), 2, 0, 1, 0, 51, 1, 3, -1),
					1,
					0,
					1,
					1,
					114,
					6,
					1,
					15,
				),
				1,
				0,
				1,
				7,
				254,
				7,
				1,
				-1,
			),
			1,
			0,
			1,
			7,
			254,
			7,
			13,
			-1,
		),
		1,
		0,
		1,
		7,
		114,
		2,
		7,
		16,
	)
	return a7
}

// Emit fused AVX2 flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr with IJG +1/+2 bias).
// local
func xaR5xColorRgb420Onto(acc any) any {
	a0 := xaAsm(
		acc,
		label("Lr5c_rgb420"),
		movRr(0, 11),
		andRi(0, 15),
		cmpRi(0, 2),
		jcc("ne", 28),
		cmpRi(9, 3),
		jcc("e", "Lr5c_rgb420_ok"),
		cmpRi(9, 11),
		jcc("ne", 28),
		label("Lr5c_rgb420_ok"),
		cmpRi(8, 8),
		jcc("b", 28),
		push(3),
		push(12),
		push(13),
		push(14),
		subRi(4, 216),
		movRr(14, 8),
		andRi(14, -8),
		cmpRi(9, 11),
		jcc("e", "Lr5c_rgb420_dir"),
		movRr(11, 14),
		movRr(10, 6),
		addRr(10, 8),
		movRr(12, 10),
		addRr(12, 8),
		movRr(0, 8),
		shrRi(0, 1),
		movRr(13, 12),
		addRr(13, 0),
		jmp("Lr5c_rgb420_c"),
		label("Lr5c_rgb420_dir"),
		movRr(3, 11),
		shrRi(3, 8),
		movRr(0, 11),
		shrRi(0, 4),
		andRi(0, 7),
		movRr(10, 6),
		addRr(10, 3),
		movRi(12, 16),
		subRr(12, 0),
		subRr(12, 0),
		imulRr(12, 3),
		addRr(12, 6),
		movRr(13, 3),
		shrRi(13, 1),
		imulRr(13, 0),
		addRr(12, 13),
		movRr(13, 3),
		shlRi(13, 2),
		addRr(13, 12),
		movRr(11, 14),
		label("Lr5c_rgb420_c"),
	)
	a1 := xaR5xSt32s(
		xaR5xSt32s(
			xaR5xSt32s(
				xaR5xSt32s(
					xaR5xSt32s(
						xaR5xSt32s(
							xaR5xSt32s(a0, 0, 0, []any{151388928, 2155876108, 2155905152, 2155905152}),
							0,
							16,
							[]any{2155905152, 84050048, 2155905152, 2155905152},
						),
						0,
						32,
						[]any{168231937, 2155905037, 2155905152, 2155905152},
					),
					0,
					48,
					[]any{2155905152, 100860032, 2155905152, 2155905152},
				),
				0,
				64,
				[]any{185074946, 2155905038, 2155905152, 2155905152},
			),
			0,
			80,
			[]any{2155905152, 117703040, 2155905152, 2155905152},
		),
		0,
		96,
		[]any{1, 2, 1, 2},
	)
	a2 := xaR5xVsplat32(
		xaR5xVsplat32(
			xaR5xVsplat32(
				xaR5xVsplat32(
					xaR5xVsplat32(xaR5xVsplat32(a1, 8, 0, xaR5xP16(19595, 5703)), 9, 0, xaR5xP16(7471, 32767)),
					10,
					0,
					xaR5xP16(-11059, -21709),
				),
				11,
				0,
				xaR5xP16(-27439, -5329),
			),
			12,
			0,
			32768,
		),
		13,
		0,
		8421375,
	)
	a3 := xaAsm(a2, label("Lr5c_rgb420_lp"))
	a4 := xaAsm(xaR5xRgb8ToYcc(a3, 2, 6, 0), vmovdquMy(4, 112, 6), vmovdquMy(4, 144, 7))
	a5 := xaAsm(xaR5xRgb8ToYcc(a4, 1, 10, 0), vmovdquYm(0, 4, 112), vmovdquYm(1, 4, 144))
	a6 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(a5, 1, 0, 1, 0, 254, 0, 6, -1), 1, 0, 1, 1, 254, 1, 7, -1),
					2,
					0,
					1,
					0,
					2,
					0,
					0,
					-1,
				),
				2,
				0,
				1,
				1,
				2,
				1,
				1,
				-1,
			),
			3,
			1,
			1,
			0,
			0,
			0,
			0,
			216,
		),
		3,
		1,
		1,
		0,
		0,
		1,
		1,
		216,
	)
	a7 := xaR5xVmem(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVmem(a6, 1, 0, 2, 111, 2, 4, 96), 1, 0, 0, 0, 254, 0, 2, -1),
					1,
					0,
					0,
					0,
					114,
					2,
					0,
					2,
				),
				2,
				0,
				0,
				0,
				43,
				0,
				0,
				-1,
			),
			1,
			0,
			0,
			0,
			103,
			0,
			0,
			-1,
		),
		1,
		0,
		1,
		126,
		0,
		12,
		0,
	)
	a8 := xaR5xVmem(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(a7, 1, 0, 0, 1, 254, 1, 2, -1), 1, 0, 0, 1, 114, 2, 1, 2),
				2,
				0,
				0,
				1,
				43,
				1,
				1,
				-1,
			),
			1,
			0,
			0,
			1,
			103,
			1,
			1,
			-1,
		),
		1,
		0,
		1,
		126,
		1,
		13,
		0,
	)
	return xaAsm(
		a8,
		addRi(2, 24),
		addRi(1, 24),
		addRi(6, 8),
		addRi(10, 8),
		addRi(12, 4),
		addRi(13, 4),
		subRi(11, 8),
		jcc("ne", "Lr5c_rgb420_lp"),
		movRr(0, 14),
		vzeroupper(),
		addRi(4, 216),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		jmp(29),
	)
}

// Emit 3-byte VEX reg-reg instruction (`pp=66`, `imm < 0` omits imm8).
// local
func xaR5xVex(acc any, mmmmm any, w any, l any, vvvv any, opc any, reg any, rm any, imm any) any {
	rInv := func() any { if (reg >= 8) { return 0 }; return 128 }()
	bInv := func() any { if (rm >= 8) { return 0 }; return 32 }()
	b1 := (rInv + 64 + bInv + mmmmm)
	b2 := ((w * 128) + ((15 - vvvv) * 8) + (l * 4) + 1)
	m := xaMdModrm(reg, rm)
	return xaR5xRaw(
		acc,
		func() any { if (imm < 0) { return []any{196, b1, b2, opc, m} }; return []any{196, b1, b2, opc, m, imm} }(),
	)
}

// Store a list of 32-bit words to [rsp + off] using scratch GPR tmp and load into xmm.
// local
func xaR5xSt32s(acc any, tmp any, off any, ws any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaR5xSt32s(xaAsm(acc, movRi(tmp, alHead(ws)), movMr32(4, off, tmp)), tmp, (off + 4), alTail(ws))
	}
}

// Materialize a 128-bit constant on [rsp + off] and load into xmm.
// local
func xaR5xLd128(acc any, xmm any, tmp any, off any, ws any) any {
	return xaAsm(xaR5xSt32s(acc, tmp, off, ws), movdquXm(xmm, 4, off))
}

// Emit 4x i32 splat of 32-bit immediate into xmm using scratch GPR tmp and [rsp + off].
// local
func xaR5xSplat32(acc any, xmm any, tmp any, imm any) any {
	return xaAsm(xaR5xSse2(xaAsm(acc, movRi(tmp, imm)), 110, xmm, tmp), pshufdXxi(xmm, xmm, 0))
}

// Emit fast 4-byte `movd [rsi], xmm` store + pointer advance by bpp (r9) when disjoint==1 or bpp==4.
// local
func xaR5xPngStoreD4(acc any, src any) any {
	return xaAsm(
		xaR5xMovdMx(acc, 6, 0, src),
		addRr(6, 9),
		addRr(2, 9),
		addRr(1, 9),
		addRr(10, 9),
		movRr(11, 10),
		addRi(11, 4),
		cmpRr(11, 8),
	)
}

// Emit PNG Up filter (AVX2 32B/iter or SSE2 16B/iter) at label 1.
// local
func xaR5xPngUpOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label(1),
		andRi(11, 15),
		cmpRi(11, 2),
		jcc("ne", 3),
		cmpRi(8, 32),
		jcc("b", 3),
		movRr(10, 8),
		andRi(10, -32),
		movRr(0, 10),
		label(2),
		vmovdquYm(0, 2, 0),
		vmovdquYm(1, 1, 0),
	)
	a1 := xaR5xVex(a0, 1, 0, 1, 0, 252, 0, 1, -1)
	a2 := xaAsm(
		a1,
		vmovdquMy(6, 0, 0),
		addRi(6, 32),
		addRi(2, 32),
		addRi(1, 32),
		subRi(10, 32),
		jcc("ne", 2),
		vzeroupper(),
		jmp(29),
		label(3),
		cmpRi(8, 16),
		jcc("b", 28),
		movRr(10, 8),
		andRi(10, -16),
		movRr(0, 10),
		label(4),
		movdquXm(0, 2, 0),
		movdquXm(1, 1, 0),
	)
	a3 := xaR5xSse2(a2, 252, 0, 1)
	return xaAsm(
		a3,
		movdquMx(6, 0, 0),
		addRi(6, 16),
		addRi(2, 16),
		addRi(1, 16),
		subRi(10, 16),
		jcc("ne", 4),
		jmp(29),
	)
}

// Emit PNG Sub (bpp=3 12B Hillis-Steele, bpp=4 16B Hillis-Steele, 1px fallback) and byte-domain Avg/FirstRowAvg.
// local
func xaR5xPngSubAvgOnto(acc any) any {
	a0 := xaAsm(
		xaR5xLd128(
			xaAsm(acc, label(5), cmpRi(8, 16), jcc("b", 11), subRi(4, 16)),
			3,
			11,
			0,
			[]any{151718409, 168364810, 185207051, 0},
		),
		addRi(4, 16),
		pxorXx(2, 2),
		xorRr(10, 10),
		label(6),
		movdquXm(0, 2, 0),
		movdqaXx(1, 0),
	)
	a1 := xaR5xSse2(xaR5xSseImm(a0, 115, 7, 1, 3), 252, 0, 1)
	a2 := xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a1, movdqaXx(1, 0)), 115, 7, 1, 6), 252, 0, 1), 252, 0, 2)
	a3 := xaAsm(
		xaR5xSse38(xaAsm(a2, movdquMx(6, 0, 0), movdqaXx(2, 0)), 0, 2, 3),
		addRi(6, 12),
		addRi(2, 12),
		addRi(10, 12),
		movRr(11, 10),
		addRi(11, 16),
		cmpRr(11, 8),
		jcc("be", 6),
		movRr(0, 10),
		jmp(29),
	)
	a4 := xaR5xSplat32(
		xaAsm(
			a3,
			label(7),
			cmpRi(8, 16),
			jcc("b", 11),
			movRr(10, 8),
			andRi(10, -16),
			movRr(0, 10),
			pxorXx(2, 2),
		),
		3,
		11,
		252579084,
	)
	a5 := xaR5xSse2(
		xaR5xSseImm(xaAsm(a4, label(8), movdquXm(0, 2, 0), movdqaXx(1, 0)), 115, 7, 1, 4),
		252,
		0,
		1,
	)
	a6 := xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a5, movdqaXx(1, 0)), 115, 7, 1, 8), 252, 0, 1), 252, 0, 2)
	a7 := xaAsm(
		xaR5xSse38(xaAsm(a6, movdquMx(6, 0, 0), movdqaXx(2, 0)), 0, 2, 3),
		addRi(6, 16),
		addRi(2, 16),
		subRi(10, 16),
		jcc("ne", 8),
		jmp(29),
	)
	a8 := xaR5xSse2(
		xaR5xMovdXm(xaAsm(a7, label(11), pxorXx(0, 0), xorRr(10, 10), label(12)), 1, 2, 0),
		252,
		0,
		1,
	)
	a9 := xaAsm(xaR5xPngStoreD4(a8, 0), jcc("be", 12), movRr(0, 10), jmp(29))
	a10 := xaAsm(xaR5xSse2(xaAsm(a9, label(9)), 118, 6, 6), movdqaXx(0, 6), xorRr(10, 10), label(10))
	a11 := xaR5xSse2(xaAsm(xaR5xMovdXm(a10, 2, 1, 0), pxorXx(2, 6)), 224, 0, 2)
	a12 := xaR5xSse2(xaAsm(xaR5xMovdXm(a11, 1, 2, 0), pxorXx(0, 6)), 252, 0, 1)
	a13 := xaAsm(xaR5xPngStoreD4(a12, 0), pxorXx(0, 6), jcc("be", 10), movRr(0, 10), jmp(29))
	a14 := xaR5xSplat32(xaAsm(a13, label(13), pxorXx(0, 0), xorRr(10, 10)), 6, 0, 2139062143)
	a15 := xaR5xSse2(
		xaR5xMovdXm(xaR5xSse2(xaR5xSseImm(xaAsm(a14, label(14)), 113, 2, 0, 1), 219, 0, 6), 1, 2, 0),
		252,
		0,
		1,
	)
	return xaAsm(xaR5xPngStoreD4(a15, 0), jcc("be", 14), movRr(0, 10), jmp(29))
}

// Emit PNG Paeth (flt=4): VEX AVX2 18-op vpblendvb loop (6-cycle critical path) + SSSE3 fallback at label 17.
// local
func xaR5xPngPaethOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label(17),
		movRr(0, 11),
		andRi(0, 15),
		cmpRi(0, 2),
		jcc("e", "Lr5p_paeth_avx"),
		pxorXx(0, 0),
		pxorXx(1, 1),
		pxorXx(7, 7),
		xorRr(10, 10),
	)
	a1 := xaR5xSse2(
		xaR5xMovdXm(xaR5xSse2(xaR5xMovdXm(xaAsm(a0, label(18)), 2, 2, 0), 96, 2, 7), 3, 1, 0),
		96,
		3,
		7,
	)
	a2 := xaR5xSse2(xaAsm(xaR5xSse2(xaAsm(a1, movdqaXx(4, 3)), 249, 4, 1), movdqaXx(5, 0)), 249, 5, 1)
	a3 := xaR5xSse38(
		xaR5xSse38(xaR5xSse38(xaR5xSse2(xaAsm(a2, movdqaXx(6, 4)), 253, 6, 5), 29, 4, 4), 29, 5, 5),
		29,
		6,
		6,
	)
	a4 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a3, movdqaXx(8, 4)), 234, 8, 5), 101, 4, 5), 101, 8, 6)
	a5 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a4, movdqaXx(9, 3)), 219, 9, 4), 223, 4, 0), 235, 9, 4)
	a6 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a5, movdqaXx(6, 1)), 219, 6, 8), 223, 8, 9), 235, 6, 8)
	a7 := xaR5xSse2(xaAsm(xaR5xSse2(a6, 252, 2, 6), movdqaXx(0, 2), movdqaXx(1, 3)), 103, 2, 2)
	a8 := xaAsm(xaR5xPngStoreD4(a7, 2), jcc("be", 18), movRr(0, 10), jmp(29))
	v0 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaAsm(a8, label("Lr5p_paeth_avx")), 1, 0, 0, 0, 239, 0, 0, -1),
				1,
				0,
				0,
				1,
				239,
				1,
				1,
				-1,
			),
			1,
			0,
			0,
			7,
			239,
			7,
			7,
			-1,
		),
		xorRr(10, 10),
		label("Lr5p_paeth_avx_lp"),
	)
	v1 := xaR5xVex(
		xaR5xRaw(
			xaR5xVex(xaR5xRaw(v0, []any{197, 249, 110, 18}), 1, 0, 0, 2, 96, 2, 7, -1),
			[]any{197, 249, 110, 25},
		),
		1,
		0,
		0,
		3,
		96,
		3,
		7,
		-1,
	)
	v2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(v1, 1, 0, 0, 3, 249, 4, 1, -1), 1, 0, 0, 0, 249, 5, 1, -1),
					1,
					0,
					0,
					4,
					253,
					6,
					5,
					-1,
				),
				2,
				0,
				0,
				0,
				29,
				4,
				4,
				-1,
			),
			2,
			0,
			0,
			0,
			29,
			5,
			5,
			-1,
		),
		2,
		0,
		0,
		0,
		29,
		6,
		6,
		-1,
	)
	v3 := xaR5xVex(
		xaR5xVex(xaR5xVex(v2, 1, 0, 0, 4, 234, 8, 5, -1), 1, 0, 0, 4, 101, 4, 5, -1),
		1,
		0,
		0,
		8,
		101,
		8,
		6,
		-1,
	)
	v4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(v3, 3, 0, 0, 0, 76, 9, 3, 64), 3, 0, 0, 9, 76, 6, 1, 128),
			1,
			0,
			0,
			2,
			252,
			0,
			6,
			-1,
		),
		1,
		0,
		0,
		0,
		111,
		1,
		3,
		-1,
	)
	v5 := xaR5xRaw(xaR5xVex(v4, 1, 0, 0, 0, 103, 2, 0, -1), []any{197, 249, 126, 22})
	return xaAsm(
		v5,
		addRr(6, 9),
		addRr(2, 9),
		addRr(1, 9),
		addRr(10, 9),
		movRr(11, 10),
		addRi(11, 4),
		cmpRr(11, 8),
		jcc("be", "Lr5p_paeth_avx_lp"),
		movRr(0, 10),
		jmp(29),
	)
}

// Emit extended media-pack kernels on rt_r5_png_unfilter_hw:
//   flt 7: pal8 RGB24 expand (returns -1 if any LUT entry < 0, else rb);
//   flt 8: pal8 RGBA32 expand (returns rb);
//   flt 12: i32-vec -> u8-vec (bpp 0=raw copy, 1=BGRA->RGBA, 2=SubtractGreen+BGRA->RGBA; returns rb).
// Emit 8 pal8 RGB24 pixels (24B): 7 overlapping 32b stores + 1 exact 3B store, dual r10/r0 OOB OR-chains (4-cyc latency!).
// local
func xaR5xPal8Rgb8px(acc any, k any) any {
	a0 := xaR5xRaw(xaAsm(acc, movzxRm8(11, 2, k)), []any{66, 139, 60, 153})
	a1 := func() any {
		if (k == 1) {
			return xaAsm(a0, movRr(0, 7))
		} else if (alMod(k, 2) == 1) {
			return xaAsm(a0, orRr(0, 7))
		} else {
			return xaAsm(a0, orRr(10, 7))
		}
	}()
	if (k == 7) {
		return xaAsm(xaR5xSt16(a1, 6, 21, 7), shrRi(7, 16), movMr8(6, 23, 7), orRr(10, 0))
	} else {
		return xaR5xPal8Rgb8px(xaAsm(a1, movMr32(6, (k * 3), 7)), (k + 1))
	}
}

// Emit flt 7/8 (1-pass pal8 RGB24/RGBA32 LUT expand) and flt 12 (i32-vec -> u8-vec copy/BGRA->RGBA/Green+BGRA->RGBA).
// local
func xaR5xPngExtOnto(acc any) any {
	p00 := xaAsm(
		acc,
		label("Lr5p_pal8_rgb"),
		xorRr(10, 10),
		shrRi(11, 4),
		push(3),
		movRr(3, 11),
		label("Lr5p_pal8_row"),
		cmpRi(3, 0),
		jcc("e", "Lr5p_pal8_go"),
		movzxRm8(0, 2, 0),
		cmpRi(0, 0),
		jcc("ne", "Lr5p_pal8_oob"),
		addRi(2, 1),
		label("Lr5p_pal8_go"),
		movRr(9, 8),
		label("Lr5p_pal8_rgb_lp"),
		cmpRi(9, 8),
		jcc("b", "Lr5p_pal8_rgb_t"),
		movRm(0, 2, 0),
		movRr(11, 0),
	)
	p0r := xaAsm(
		xaR5xRaw(p00, []any{73, 193, 203, 8}),
		cmpRr(0, 11),
		jcc("ne", "Lr5p_pal8_mix"),
		label("Lr5p_pal8_rep_ld"),
		movRr(11, 0),
		andRi(11, 255),
	)
	p0r2 := xaAsm(
		xaR5xRaw(p0r, []any{66, 139, 60, 153}),
		orRr(10, 7),
		andRi(7, 16777215),
		movRr(11, 7),
		shlRi(11, 24),
		orRr(11, 7),
		shlRi(7, 48),
		orRr(11, 7),
		movqXr(0, 11),
		movdqaXx(3, 0),
		movRr(7, 11),
		shlRi(7, 8),
		andRi(11, 16777215),
		shrRi(11, 16),
		orRr(7, 11),
		movqXr(2, 7),
		movqRx(11, 0),
		movRr(7, 11),
		shlRi(7, 16),
		andRi(11, 16777215),
		shrRi(11, 8),
		orRr(7, 11),
		movqXr(1, 7),
	)
	p0r2b := xaR5xMovqMx(
		xaAsm(
			xaR5xRaw(p0r2, []any{102, 15, 108, 194, 102, 15, 108, 209, 102, 15, 108, 203}),
			label("Lr5p_pal8_rep"),
			cmpRi(9, 16),
			jcc("b", "Lr5p_pal8_rep8"),
			movRm(11, 2, 8),
			cmpRr(0, 11),
			jcc("ne", "Lr5p_pal8_rep8"),
			label("Lr5p_pal8_rep16"),
			movdquMx(6, 0, 0),
			movdquMx(6, 16, 1),
			movdquMx(6, 32, 2),
			addRi(2, 16),
			addRi(6, 48),
			subRi(9, 16),
			cmpRi(9, 16),
			jcc("b", "Lr5p_pal8_r8c"),
			movRm(11, 2, 0),
			cmpRr(0, 11),
			jcc("ne", "Lr5p_pal8_rnw"),
			movRm(11, 2, 8),
			cmpRr(0, 11),
			jcc("e", "Lr5p_pal8_rep16"),
			label("Lr5p_pal8_rep8"),
			movdquMx(6, 0, 0),
		),
		6,
		16,
		1,
	)
	p0r3 := xaAsm(
		xaR5xRaw(
			xaAsm(
				p0r2b,
				addRi(2, 8),
				addRi(6, 24),
				subRi(9, 8),
				label("Lr5p_pal8_r8c"),
				cmpRi(9, 8),
				jcc("b", "Lr5p_pal8_rgb_t"),
				movRm(11, 2, 0),
				cmpRr(0, 11),
				jcc("e", "Lr5p_pal8_rep"),
				label("Lr5p_pal8_rnw"),
				movRr(0, 11),
				movRr(11, 0),
			),
			[]any{73, 193, 203, 8},
		),
		cmpRr(0, 11),
		jcc("e", "Lr5p_pal8_rep_ld"),
		label("Lr5p_pal8_mix"),
	)
	p02 := xaR5xPal8Rgb8px(p0r3, 0)
	p0 := xaAsm(
		p02,
		addRi(2, 8),
		addRi(6, 24),
		subRi(9, 8),
		jmp("Lr5p_pal8_rgb_lp"),
		label("Lr5p_pal8_rgb_t"),
		cmpRi(9, 0),
		jcc("e", "Lr5p_pal8_row_dn"),
		movzxRm8(11, 2, 0),
		shlRi(11, 2),
		addRr(11, 1),
		movRm32(0, 11, 0),
		orRr(10, 0),
	)
	p1 := xaAsm(
		xaR5xSt3Eax(p0, 6),
		addRi(2, 1),
		addRi(6, 3),
		subRi(9, 1),
		jmp("Lr5p_pal8_rgb_t"),
		label("Lr5p_pal8_row_dn"),
		cmpRi(3, 1),
		jcc("le", "Lr5p_pal8_rgb_end"),
		subRi(3, 1),
		jmp("Lr5p_pal8_row"),
		label("Lr5p_pal8_rgb_end"),
		pop(3),
		movsxRr(32, 10, 10),
		cmpRi(10, 0),
		jcc("l", "Lr5p_pal8_oob_p"),
		movRr(0, 8),
		jmp(29),
		label("Lr5p_pal8_oob"),
		pop(3),
		label("Lr5p_pal8_oob_p"),
		movRi(0, -1),
		jmp(29),
		label("Lr5p_pal8_rgba"),
		movRr(9, 8),
		label("Lr5p_pal8_rgba_q"),
		cmpRi(9, 4),
		jcc("b", "Lr5p_pal8_rgba_t"),
		movzxRm8(11, 2, 0),
		shlRi(11, 2),
		addRr(11, 1),
		movRm32(0, 11, 0),
		movMr32(6, 0, 0),
		movzxRm8(11, 2, 1),
		shlRi(11, 2),
		addRr(11, 1),
		movRm32(0, 11, 0),
		movMr32(6, 4, 0),
		movzxRm8(11, 2, 2),
		shlRi(11, 2),
		addRr(11, 1),
		movRm32(0, 11, 0),
		movMr32(6, 8, 0),
		movzxRm8(11, 2, 3),
		shlRi(11, 2),
		addRr(11, 1),
		movRm32(0, 11, 0),
		movMr32(6, 12, 0),
		addRi(2, 4),
		addRi(6, 16),
		subRi(9, 4),
		jmp("Lr5p_pal8_rgba_q"),
		label("Lr5p_pal8_rgba_t"),
		cmpRi(9, 0),
		jcc("e", "Lr5p_pal8_rgba_end"),
		movzxRm8(11, 2, 0),
		shlRi(11, 2),
		addRr(11, 1),
		movRm32(0, 11, 0),
		movMr32(6, 0, 0),
		addRi(2, 1),
		addRi(6, 4),
		subRi(9, 1),
		jmp("Lr5p_pal8_rgba_t"),
		label("Lr5p_pal8_rgba_end"),
		movRr(0, 8),
		jmp(29),
	)
	u0 := xaAsm(
		p1,
		label("Lr5p_i32u8"),
		cmpRi(9, 0),
		jcc("e", "Lr5p_i32c_go"),
		cmpRi(9, 3),
		jcc("ne", "Lr5p_i32u8_swz"),
		label("Lr5p_i32c_go"),
		movRr(7, 6),
		movRr(10, 8),
		andRi(11, 15),
		cmpRi(11, 2),
		jcc("ne", "Lr5p_i32c_sse"),
		label("Lr5p_i32c_avx"),
		cmpRi(10, 8),
		jcc("b", "Lr5p_i32c_avxd"),
		vmovdquYm(0, 2, 0),
		vmovdquMy(6, 0, 0),
		addRi(2, 32),
		addRi(6, 32),
		subRi(10, 8),
		jmp("Lr5p_i32c_avx"),
		label("Lr5p_i32c_avxd"),
		vzeroupper(),
		label("Lr5p_i32c_sse"),
		cmpRi(10, 4),
		jcc("b", "Lr5p_i32c_s"),
		movdquXm(0, 2, 0),
		movdquMx(6, 0, 0),
		addRi(2, 16),
		addRi(6, 16),
		subRi(10, 4),
		jmp("Lr5p_i32c_sse"),
		label("Lr5p_i32c_s"),
		cmpRi(10, 0),
		jcc("e", "Lr5p_i32c_p2"),
		movRm32(0, 2, 0),
		movMr32(6, 0, 0),
		addRi(2, 4),
		addRi(6, 4),
		subRi(10, 1),
		jmp("Lr5p_i32c_s"),
		label("Lr5p_i32c_p2"),
		cmpRi(9, 3),
		jcc("ne", "Lr5p_i32c_end"),
		movRi(10, 2047),
		label("Lr5p_p2_lp"),
		movRr(2, 10),
		shlRi(2, 2),
		addRr(2, 7),
		movRm32(0, 2, 0),
		movRr(6, 0),
		subRi(6, 16777216),
		cmpRi(6, 16777216),
		jcc("ae", "Lr5p_p2_nx"),
		movRr(1, 0),
		andRi(1, 15),
		cmpRi(1, 10),
		jcc("a", "Lr5p_p2_nx"),
		movRr(11, 10),
		shrRcl(11),
		shlRi(11, 2),
		addRr(11, 7),
		movRm32(11, 11, 0),
		movRr(6, 11),
		subRi(6, 16777216),
		cmpRi(6, 16777216),
		jcc("ae", "Lr5p_p2_nx"),
		movRr(6, 11),
		andRi(6, 15),
		addRr(6, 1),
		cmpRi(6, 11),
		jcc("a", "Lr5p_p2_nx"),
		andRi(0, 65280),
		andRi(11, 65280),
		shlRi(11, 8),
		orRr(0, 11),
		orRr(0, 6),
		orRi(0, 33554432),
		movMr32(2, 0, 0),
		label("Lr5p_p2_nx"),
		subRi(10, 1),
		jcc("ge", "Lr5p_p2_lp"),
		label("Lr5p_i32c_end"),
		movRr(0, 8),
		jmp(29),
	)
	u1 := xaR5xLd128(
		xaR5xLd128(
			xaAsm(u0, label("Lr5p_i32u8_swz"), subRi(4, 32)),
			2,
			0,
			0,
			[]any{50331906, 117703942, 185075978, 252448014},
		),
		3,
		0,
		16,
		[]any{2147581953, 2147844101, 2148106249, 2148368397},
	)
	u2 := xaAsm(u1, addRi(4, 32), movRr(10, 8), andRi(11, 15), cmpRi(11, 2), jcc("ne", "Lr5p_i32s_sse"))
	u3 := xaAsm(
		xaR5xVex(xaR5xVex(u2, 3, 0, 1, 2, 56, 2, 2, 1), 3, 0, 1, 3, 56, 3, 3, 1),
		cmpRi(9, 2),
		jcc("e", "Lr5p_i32g_avx"),
		label("Lr5p_i32s_avx"),
		cmpRi(10, 8),
		jcc("b", "Lr5p_i32s_avxd"),
		vmovdquYm(0, 2, 0),
	)
	u4 := xaAsm(
		xaR5xVex(u3, 2, 0, 1, 0, 0, 0, 2, -1),
		vmovdquMy(6, 0, 0),
		addRi(2, 32),
		addRi(6, 32),
		subRi(10, 8),
		jmp("Lr5p_i32s_avx"),
		label("Lr5p_i32g_avx"),
		cmpRi(10, 8),
		jcc("b", "Lr5p_i32s_avxd"),
		vmovdquYm(0, 2, 0),
	)
	u5 := xaAsm(
		xaR5xVex(
			xaR5xVex(xaR5xVex(u4, 2, 0, 1, 0, 0, 1, 3, -1), 1, 0, 1, 0, 252, 0, 1, -1),
			2,
			0,
			1,
			0,
			0,
			0,
			2,
			-1,
		),
		vmovdquMy(6, 0, 0),
		addRi(2, 32),
		addRi(6, 32),
		subRi(10, 8),
		jmp("Lr5p_i32g_avx"),
		label("Lr5p_i32s_avxd"),
		vzeroupper(),
		label("Lr5p_i32s_sse"),
		cmpRi(10, 4),
		jcc("b", "Lr5p_i32s_tail"),
		movdquXm(0, 2, 0),
		cmpRi(9, 2),
		jcc("ne", "Lr5p_i32s_sse1"),
		movdqaXx(1, 0),
	)
	u6 := xaAsm(xaR5xSse2(xaR5xSse38(u5, 0, 1, 3), 252, 0, 1), label("Lr5p_i32s_sse1"))
	u7 := xaAsm(
		xaR5xSse38(u6, 0, 0, 2),
		movdquMx(6, 0, 0),
		addRi(2, 16),
		addRi(6, 16),
		subRi(10, 4),
		jmp("Lr5p_i32s_sse"),
		label("Lr5p_i32s_tail"),
		cmpRi(10, 0),
		jcc("e", "Lr5p_i32c_end"),
	)
	u8 := xaAsm(xaR5xMovdXm(u7, 0, 2, 0), cmpRi(9, 2), jcc("ne", "Lr5p_i32s_t1"), movdqaXx(1, 0))
	u9 := xaR5xMovdMx(
		xaR5xSse38(xaAsm(xaR5xSse2(xaR5xSse38(u8, 0, 1, 3), 252, 0, 1), label("Lr5p_i32s_t1")), 0, 0, 2),
		6,
		0,
		0,
	)
	return xaAsm(u9, addRi(2, 4), addRi(6, 4), subRi(10, 1), jmp("Lr5p_i32s_tail"))
}

// Emit PNG bpp=1 (Sub 16B Hillis-Steele, Avg, FirstRowAvg, branchless Paeth) and bpp=2 Sub 16B Hillis-Steele.
// local
func xaR5xPngBpp12Onto(acc any) any {
	a0 := xaR5xSplat32(
		xaAsm(
			acc,
			label(23),
			cmpRi(8, 16),
			jcc("b", 28),
			movRr(10, 8),
			andRi(10, -16),
			movRr(0, 10),
			pxorXx(2, 2),
		),
		3,
		11,
		252645135,
	)
	a1 := xaR5xSse2(
		xaR5xSseImm(xaAsm(a0, label(24), movdquXm(0, 2, 0), movdqaXx(1, 0)), 115, 7, 1, 1),
		252,
		0,
		1,
	)
	a2 := xaR5xSse2(xaR5xSseImm(xaAsm(a1, movdqaXx(1, 0)), 115, 7, 1, 2), 252, 0, 1)
	a3 := xaR5xSse2(xaR5xSseImm(xaAsm(a2, movdqaXx(1, 0)), 115, 7, 1, 4), 252, 0, 1)
	a4 := xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a3, movdqaXx(1, 0)), 115, 7, 1, 8), 252, 0, 1), 252, 0, 2)
	a5 := xaAsm(
		xaR5xSse38(xaAsm(a4, movdquMx(6, 0, 0), movdqaXx(2, 0)), 0, 2, 3),
		addRi(6, 16),
		addRi(2, 16),
		subRi(10, 16),
		jcc("ne", 24),
		jmp(29),
	)
	a6 := xaR5xSplat32(
		xaAsm(
			a5,
			label(25),
			cmpRi(8, 16),
			jcc("b", 15),
			movRr(10, 8),
			andRi(10, -16),
			movRr(0, 10),
			pxorXx(2, 2),
		),
		3,
		11,
		252579598,
	)
	a7 := xaR5xSse2(
		xaR5xSseImm(xaAsm(a6, label(26), movdquXm(0, 2, 0), movdqaXx(1, 0)), 115, 7, 1, 2),
		252,
		0,
		1,
	)
	a8 := xaR5xSse2(xaR5xSseImm(xaAsm(a7, movdqaXx(1, 0)), 115, 7, 1, 4), 252, 0, 1)
	a9 := xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaAsm(a8, movdqaXx(1, 0)), 115, 7, 1, 8), 252, 0, 1), 252, 0, 2)
	a10 := xaAsm(
		xaR5xSse38(xaAsm(a9, movdquMx(6, 0, 0), movdqaXx(2, 0)), 0, 2, 3),
		addRi(6, 16),
		addRi(2, 16),
		subRi(10, 16),
		jcc("ne", 26),
		jmp(29),
		label(15),
		andRi(11, 16),
		cmpRi(11, 0),
		jcc("e", 28),
		jmp(11),
	)
	a11 := xaAsm(
		a10,
		label(27),
		movzxRm8(0, 2, 0),
		movzxRm8(7, 1, 0),
		addRr(9, 7),
		shrRi(9, 1),
		addRr(9, 0),
		andRi(9, 255),
		movMr8(6, 0, 9),
		addRi(6, 1),
		addRi(2, 1),
		addRi(1, 1),
		subRi(10, 1),
		jcc("ne", 27),
		movRr(0, 8),
		jmp(29),
		label(30),
		movzxRm8(0, 2, 0),
		shrRi(9, 1),
		addRr(9, 0),
		andRi(9, 255),
		movMr8(6, 0, 9),
		addRi(6, 1),
		addRi(2, 1),
		subRi(10, 1),
		jcc("ne", 30),
		movRr(0, 8),
		jmp(29),
		label(22),
		cmpRi(8, 0),
		jcc("e", 28),
		cmpRi(7, 1),
		jcc("e", 23),
		cmpRi(7, 6),
		jcc("e", 23),
		xorRr(9, 9),
		movRr(10, 8),
		cmpRi(7, 3),
		jcc("e", 27),
		cmpRi(7, 5),
		jcc("e", 30),
		cmpRi(7, 4),
		jcc("ne", 28),
		push(3),
		push(12),
		push(13),
		push(14),
		xorRr(9, 9),
		xorRr(10, 10),
		movRr(14, 8),
		label(31),
		movzxRm8(11, 1, 0),
		movRr(0, 11),
		subRr(0, 10),
		movRr(7, 9),
		subRr(7, 10),
		movRr(3, 0),
		addRr(3, 7),
		movRr(13, 0),
		negR(13),
		cmovcc("g", 0, 13),
		movRr(13, 7),
		negR(13),
		cmovcc("g", 7, 13),
		movRr(13, 3),
		negR(13),
		cmovcc("g", 3, 13),
		movRr(12, 9),
		cmpRr(7, 0),
		cmovcc("l", 0, 7),
		cmovcc("l", 12, 11),
		cmpRr(3, 0),
		cmovcc("l", 12, 10),
		movzxRm8(0, 2, 0),
		addRr(12, 0),
		andRi(12, 255),
		movMr8(6, 0, 12),
		movRr(9, 12),
		movRr(10, 11),
		addRi(6, 1),
		addRi(2, 1),
		addRi(1, 1),
		subRi(14, 1),
		jcc("ne", 31),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		movRr(0, 8),
		jmp(29),
	)
	return a11
}

// Emit one unrolled branchless 1-lit/2-lit lookup+store step for flt 13 (single branch, zero 1-vs-2 mispredict).
// Entry encoding (u32): [0x01000000..0x02FFFFFF] = valid 1-lit/2-lit ((cnt<<24)|(sym1<<16)|(sym0<<8)|len);
// >= 0x04000000 = empty/EOB/match/secondary. Zero-extended 32-bit SIB load: mov edx, [r15 + rdx*4].
// local
func xaR5xInflateLitStep(acc any, mlbl any) any {
	return xaAsm(
		xaR5xRaw(xaAsm(acc, movRr(2, 0), andRi(2, 2047)), []any{65, 139, 20, 151}),
		movRr(6, 2),
		subRi(6, 16777216),
		cmpRi(6, 33554432),
		jcc("ae", mlbl),
		movRr(1, 2),
		andRi(1, 15),
		shrRcl(0),
		subRr(9, 1),
		shrRi(2, 8),
		movMr16(14, 0, 2),
		shrRi(2, 16),
		addRr(14, 2),
	)
}

// Emit flt 13 (R5 DEFLATE fast inflate): branchless 64-bit refill, branchless 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, dist=1/2/3/4 RLE.
// Table layout (16384B): [0..2047]=11-bit primary lt, [2048..3071]=secondary lt, [3072..4095]=10-bit primary dt (+12288B).
// local
func xaR5xInflateOnto(acc any) any {
	a0 := xaAsm(
		xaR5xSt32s(
			xaAsm(
				acc,
				label("Lr5p_inf"),
				push(5),
				push(3),
				push(12),
				push(13),
				push(14),
				push(15),
				subRi(4, 56),
				movMr(4, 0, 6),
				movRr(5, 2),
				movRr(15, 1),
				addRr(8, 6),
				movMr(4, 8, 8),
			),
			0,
			16,
			[]any{65536, 458755, 2031631, 8323135, 33489151, 134153215, 536809471, 2147450879},
		),
		movRm(10, 8, 0),
		movRm(14, 8, 8),
		movRm(12, 8, 16),
		movRm(13, 8, 24),
		addRr(14, 6),
		addRr(13, 6),
		shrRi(12, 3),
		addRr(12, 5),
		movRr(3, 10),
		shrRi(3, 3),
		addRr(3, 5),
		xorRr(0, 0),
		xorRr(9, 9),
		movRr(1, 10),
		andRi(1, 7),
		cmpRi(1, 0),
		jcc("e", "Lr5p_inf_lp"),
		movzxRm8(0, 3, 0),
		shrRcl(0),
		movRi(9, 8),
		subRr(9, 1),
		addRi(3, 1),
		label("Lr5p_inf_lp"),
		cmpRr(3, 12),
		jcc("a", "Lr5p_inf_done"),
		cmpRr(14, 13),
		jcc("a", "Lr5p_inf_done"),
		movRm(6, 3, 0),
		movRr(1, 9),
		shlRcl(6),
		orRr(0, 6),
		movRi(1, 63),
		subRr(1, 9),
		shrRi(1, 3),
		addRr(3, 1),
		orRi(9, 56),
	)
	a1 := xaR5xInflateLitStep(
		xaR5xInflateLitStep(
			xaR5xInflateLitStep(xaR5xInflateLitStep(a0, "Lr5p_inf_m0"), "Lr5p_inf_m0"),
			"Lr5p_inf_m",
		),
		"Lr5p_inf_m",
	)
	a5a := xaAsm(
		a1,
		jmp("Lr5p_inf_lp"),
		label("Lr5p_inf_m"),
		cmpRi(2, 134217728),
		jcc("b", "Lr5p_inf_done"),
		cmpRi(9, 44),
		jcc("ae", "Lr5p_inf_mr"),
		cmpRr(3, 12),
		jcc("a", "Lr5p_inf_done"),
		movRm(6, 3, 0),
		movRr(1, 9),
		shlRcl(6),
		orRr(0, 6),
		movRi(1, 63),
		subRr(1, 9),
		shrRi(1, 3),
		addRr(3, 1),
		orRi(9, 56),
		jmp("Lr5p_inf_mr"),
		label("Lr5p_inf_m0"),
		cmpRi(2, 134217728),
		jcc("b", "Lr5p_inf_done"),
		label("Lr5p_inf_mr"),
		cmpRi(2, 536870912),
		jcc("b", "Lr5p_inf_mgo"),
		movRr(1, 2),
		andRi(1, 15),
		cmpRi(1, 1),
		jcc("b", "Lr5p_inf_done"),
		cmpRi(1, 4),
		jcc("a", "Lr5p_inf_done"),
		movRr(6, 2),
		shrRi(6, 4),
		andRi(6, 4095),
		movRi(7, 1),
		shlRcl(7),
		subRi(7, 1),
		movRr(11, 0),
		shrRi(11, 11),
		andRr(11, 7),
		addRr(6, 11),
		cmpRi(6, 3072),
		jcc("ae", "Lr5p_inf_done"),
		shlRi(6, 2),
		addRr(6, 15),
		movRm32(2, 6, 0),
		cmpRi(2, 134217728),
		jcc("ae", "Lr5p_inf_mgo"),
		movRr(6, 2),
		subRi(6, 16777216),
		cmpRi(6, 16777216),
		jcc("ae", "Lr5p_inf_done"),
		movRr(1, 2),
		andRi(1, 15),
		cmpRi(1, 12),
		jcc("b", "Lr5p_inf_done"),
		movRr(6, 2),
		shrRi(6, 8),
		movMr8(14, 0, 6),
		addRi(14, 1),
		shrRcl(0),
		subRr(9, 1),
		jmp("Lr5p_inf_lp"),
		label("Lr5p_inf_mgo"),
		cmpRi(2, 268435456),
		jcc("ae", "Lr5p_inf_done"),
		movRr(1, 2),
		andRi(1, 15),
		jcc("e", "Lr5p_inf_done"),
		movRr(6, 2),
		shrRi(6, 22),
		andRi(6, 7),
		movRr(11, 0),
		shrRcl(11),
		movRr(7, 1),
		addRr(7, 6),
	)
	a5b := xaAsm(
		xaR5xRaw(a5a, []any{15, 183, 116, 116, 16}),
		andRr(11, 6),
		shrRi(2, 13),
		andRi(2, 511),
		addRr(2, 11),
		movRr(6, 2),
		subRi(6, 1),
		cmpRi(6, 257),
		jcc("a", "Lr5p_inf_done"),
		movRr(10, 0),
		movRr(1, 7),
		shrRcl(10),
		movRr(6, 10),
		andRi(6, 1023),
	)
	a5c := xaAsm(
		xaR5xRaw(a5b, []any{65, 139, 180, 183, 0, 48, 0, 0}),
		cmpRi(6, 268435456),
		jcc("ae", "Lr5p_inf_done"),
		movRr(1, 6),
		andRi(1, 15),
		jcc("e", "Lr5p_inf_done"),
		movRr(11, 10),
		shrRcl(11),
		movRr(10, 6),
		shrRi(10, 24),
		andRi(10, 15),
		addRr(7, 1),
		addRr(7, 10),
		cmpRr(7, 9),
		jcc("a", "Lr5p_inf_done"),
	)
	a5d := xaAsm(
		xaR5xRaw(a5c, []any{70, 15, 183, 84, 84, 16}),
		andRr(11, 10),
		shrRi(6, 9),
		andRi(6, 32767),
		addRr(6, 11),
		movRm(10, 4, 0),
		movRr(11, 14),
		subRr(11, 10),
		subRi(6, 1),
		cmpRr(6, 11),
		jcc("ae", "Lr5p_inf_done"),
		addRi(6, 1),
		movRr(1, 7),
		shrRcl(0),
		subRr(9, 7),
		movRr(7, 14),
		addRr(14, 2),
		movRr(10, 7),
		subRr(10, 6),
		cmpRi(6, 16),
		jcc("b", "Lr5p_inf_csmall"),
		movdquXm(0, 10, 0),
		movdquMx(7, 0, 0),
		movdquXm(0, 10, 16),
		movdquMx(7, 16, 0),
		cmpRi(2, 32),
		jcc("le", "Lr5p_inf_lp"),
		addRi(10, 32),
		addRi(7, 32),
		subRi(2, 32),
		label("Lr5p_inf_csixteen"),
		movdquXm(0, 10, 0),
		movdquMx(7, 0, 0),
		addRi(10, 16),
		addRi(7, 16),
		subRi(2, 16),
		cmpRi(2, 0),
		jcc("g", "Lr5p_inf_csixteen"),
		jmp("Lr5p_inf_lp"),
		label("Lr5p_inf_csmall"),
		cmpRi(6, 1),
		jcc("ne", "Lr5p_inf_cd2"),
		movzxRm8(11, 10, 0),
		movRi(1, 72340172838076673),
		imulRr(11, 1),
		label("Lr5p_inf_rle"),
		movqXr(0, 11),
	)
	a5e := xaAsm(
		xaR5xRaw(a5d, []any{102, 15, 108, 192}),
		movdquMx(7, 0, 0),
		movdquMx(7, 16, 0),
		cmpRi(2, 32),
		jcc("le", "Lr5p_inf_lp"),
		addRi(7, 32),
		subRi(2, 32),
		label("Lr5p_inf_rle16_lp"),
		movdquMx(7, 0, 0),
		addRi(7, 16),
		subRi(2, 16),
		cmpRi(2, 0),
		jcc("g", "Lr5p_inf_rle16_lp"),
		jmp("Lr5p_inf_lp"),
		label("Lr5p_inf_cd2"),
		cmpRi(6, 2),
		jcc("ne", "Lr5p_inf_cd34"),
		movzxRm16(11, 10, 0),
		movRr(1, 11),
		shlRi(1, 16),
		orRr(11, 1),
		movRr(1, 11),
		shlRi(1, 32),
		orRr(11, 1),
		jmp("Lr5p_inf_rle"),
		label("Lr5p_inf_cd34"),
		cmpRi(6, 4),
		jcc("ne", "Lr5p_inf_cd3"),
		movRm32(11, 10, 0),
		movRr(1, 11),
		shlRi(1, 32),
		orRr(11, 1),
		jmp("Lr5p_inf_rle"),
		label("Lr5p_inf_cd3"),
		cmpRi(6, 3),
		jcc("ne", "Lr5p_inf_ceight"),
		movRm32(11, 10, 0),
		andRi(11, 16777215),
		movRr(1, 11),
		shlRi(1, 24),
		orRr(11, 1),
		label("Lr5p_inf_rle3"),
		movMr(7, 0, 11),
		addRi(7, 6),
		subRi(2, 6),
		jcc("g", "Lr5p_inf_rle3"),
		jmp("Lr5p_inf_lp"),
		label("Lr5p_inf_ceight"),
		cmpRi(6, 8),
		jcc("b", "Lr5p_inf_cone"),
		label("Lr5p_inf_ceight_lp"),
		movRm(11, 10, 0),
		movMr(7, 0, 11),
		addRi(10, 8),
		addRi(7, 8),
		subRi(2, 8),
		jcc("g", "Lr5p_inf_ceight_lp"),
		jmp("Lr5p_inf_lp"),
		label("Lr5p_inf_cone"),
		movzxRm8(11, 10, 0),
		movMr8(7, 0, 11),
		addRi(10, 1),
		addRi(7, 1),
		subRi(2, 1),
		jcc("g", "Lr5p_inf_cone"),
		jmp("Lr5p_inf_lp"),
		label("Lr5p_inf_done"),
		movRm(8, 4, 8),
		movRm(10, 4, 0),
		subRr(3, 5),
		shlRi(3, 3),
		subRr(3, 9),
		movMr(8, 0, 3),
		subRr(14, 10),
		movMr(8, 8, 14),
		addRi(4, 56),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		pop(5),
		movRi(0, 1),
		jmp(29),
	)
	return a5e
}

// Emit 15-diagonal pure-VEX in-register 8x8 i16 Zigzag from xmm0..xmm7 (rows 0..7) -> [rsp+0..127]
// AND builds the exact 64-bit zigzag nonzero bitmask directly into r5(rbp) IN REGISTERS (ZERO [rsp] readback = ZERO store-forwarding stall!).
// Expects rev16 vpshufb mask [14,15,12,13,...,0,1] at [rsp+rev-off] (16B). Clobbers xmm0..xmm15, rax(0), rcx(1), rdx(2), r5(rbp).
// local
func xaR5xZz16Store(acc any, revOff any) any {
	a0 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(acc, 3, 0, 0, 1, 15, 1, 1, 14), 3, 0, 0, 2, 15, 2, 2, 12),
						3,
						0,
						0,
						3,
						15,
						3,
						3,
						10,
					),
					3,
					0,
					0,
					4,
					15,
					4,
					4,
					8,
				),
				3,
				0,
				0,
				5,
				15,
				5,
				5,
				6,
			),
			3,
			0,
			0,
			6,
			15,
			6,
			6,
			4,
		),
		3,
		0,
		0,
		7,
		15,
		7,
		7,
		2,
	)
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVmem(xaR5xTr8x8Reg(a0), 1, 0, 2, 111, 15, 4, revOff), 2, 0, 0, 0, 0, 0, 15, -1),
				2,
				0,
				0,
				4,
				0,
				4,
				15,
				-1,
			),
			2,
			0,
			0,
			8,
			0,
			8,
			15,
			-1,
		),
		2,
		0,
		0,
		10,
		0,
		10,
		15,
		-1,
	)
	m0 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(a1, 1, 0, 0, 15, 239, 15, 15, -1), 1, 0, 0, 0, 117, 12, 15, -1),
					1,
					0,
					0,
					2,
					117,
					13,
					15,
					-1,
				),
				1,
				0,
				0,
				12,
				99,
				12,
				13,
				-1,
			),
			1,
			0,
			0,
			0,
			215,
			0,
			12,
			-1,
		),
		xorRi(0, 65535),
		movRr(5, 0),
		shrRi(5, 7),
		andRi(5, 7),
		movRr(2, 0),
		andRi(2, 127),
		shlRi(2, 36),
		orRr(5, 2),
		shrRi(0, 10),
		shlRi(0, 43),
		orRr(5, 0),
	)
	m1 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(m0, 1, 0, 0, 4, 117, 12, 15, -1), 1, 0, 0, 6, 117, 13, 15, -1),
				1,
				0,
				0,
				12,
				99,
				12,
				13,
				-1,
			),
			1,
			0,
			0,
			0,
			215,
			0,
			12,
			-1,
		),
		xorRi(0, 65535),
		movRr(2, 0),
		shrRi(2, 5),
		andRi(2, 127),
		shlRi(2, 3),
		orRr(5, 2),
		movRr(2, 0),
		andRi(2, 31),
		shlRi(2, 49),
		orRr(5, 2),
		shrRi(0, 12),
		shlRi(0, 54),
		orRr(5, 0),
	)
	m2 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(m1, 1, 0, 0, 8, 117, 12, 15, -1), 1, 0, 0, 9, 117, 13, 15, -1),
				1,
				0,
				0,
				12,
				99,
				12,
				13,
				-1,
			),
			1,
			0,
			0,
			0,
			215,
			0,
			12,
			-1,
		),
		xorRi(0, 65535),
		movRr(2, 0),
		shrRi(2, 3),
		andRi(2, 2047),
		shlRi(2, 10),
		orRr(5, 2),
		movRr(2, 0),
		andRi(2, 7),
		shlRi(2, 58),
		orRr(5, 2),
		shrRi(0, 14),
		shlRi(0, 61),
		orRr(5, 0),
	)
	m3 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(m2, 1, 0, 0, 10, 117, 12, 15, -1), 1, 0, 0, 11, 117, 13, 15, -1),
				1,
				0,
				0,
				12,
				99,
				12,
				13,
				-1,
			),
			1,
			0,
			0,
			0,
			215,
			0,
			12,
			-1,
		),
		xorRi(0, 65535),
		movRr(2, 0),
		shrRi(2, 1),
		shlRi(2, 21),
		orRr(5, 2),
		andRi(0, 1),
		shlRi(0, 63),
		orRr(5, 0),
	)
	a2 := xaAsm(
		xaR5xVex(xaR5xVex(m3, 1, 0, 0, 12, 115, 3, 0, 14), 1, 0, 0, 0, 126, 12, 0, -1),
		movMr16(4, 0, 0),
	)
	a3 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVex(xaR5xVmem(a2, 1, 0, 1, 126, 2, 4, 2), 1, 0, 0, 12, 115, 3, 4, 10),
			1,
			0,
			1,
			214,
			12,
			4,
			6,
		),
		1,
		0,
		1,
		214,
		6,
		4,
		12,
	)
	a4 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVmem(xaR5xVex(a3, 1, 0, 0, 12, 115, 3, 8, 6), 1, 0, 2, 127, 12, 4, 20),
					1,
					0,
					2,
					127,
					9,
					4,
					30,
				),
				1,
				0,
				0,
				12,
				115,
				3,
				10,
				2,
			),
			1,
			0,
			2,
			127,
			12,
			4,
			42,
		),
		1,
		0,
		2,
		127,
		11,
		4,
		56,
	)
	a5 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVex(xaR5xVmem(a4, 1, 0, 2, 127, 0, 4, 72), 1, 0, 0, 12, 115, 3, 2, 4),
						1,
						0,
						2,
						127,
						12,
						4,
						86,
					),
					1,
					0,
					2,
					127,
					4,
					4,
					98,
				),
				1,
				0,
				0,
				12,
				115,
				3,
				6,
				8,
			),
			1,
			0,
			1,
			214,
			12,
			4,
			108,
		),
		1,
		0,
		1,
		214,
		8,
		4,
		116,
	)
	return xaAsm(
		xaR5xVex(
			xaR5xVmem(xaR5xVex(a5, 1, 0, 0, 12, 115, 3, 9, 12), 1, 0, 1, 126, 12, 4, 122),
			1,
			0,
			0,
			0,
			126,
			10,
			0,
			-1,
		),
		movMr16(4, 126, 0),
	)
}

// Emit inline 64-bit bit-buffer append (`rax=bits, rcx=nb, r12=bb, r13=bc-64 in [-64..-1], r14=out`).
// Calls Lr5j_fl64_sub when bc+nb >= 64 (r13 >= 0, SF=0). Fast path is 4 instructions (zero r11/cmp-64!).
// local
func xaR5xJpegPut64(acc any, lblOk any, lblFl any) any {
	return xaAsm(
		acc,
		addRr(13, 1),
		jcc("ns", lblFl),
		shlRcl(12),
		orRr(12, 0),
		jmp(lblOk),
		label(lblFl),
		call("Lr5j_fl64_sub"),
		label(lblOk),
	)
}

// Shared callable 64-bit flush + 8-byte SWAR 0xFF check subroutine (`rax=bits, rcx=nb, r12=bb, r13=rem>=0, r14=out`).
// On entry: r13 = old_bc + nb - 64 = rem in [0..26], so 64 - old_bc = rcx - r13! On exit: r13 = rem - 64 in [-64..-38].
// Note: `call` pushes 8B, so caller's [rsp+624]/[rsp+632] sit at [rsp+632]/[rsp+640]!
// local
func xaR5xJpegFl64SubOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("Lr5j_fl64_sub"),
		subRr(1, 13),
		shlRcl(12),
		movRr(2, 0),
		movRr(1, 13),
		shrRcl(2),
		orRr(12, 2),
		movRr(6, 12),
		xorRi(6, -1),
		movRm(2, 4, 632),
		subRr(6, 2),
		andRr(6, 12),
		movRm(2, 4, 640),
		andRr(6, 2),
		cmpRi(6, 0),
		jcc("ne", "Lr5j_fl64_ff"),
	)
	a1 := xaAsm(
		xaR5xRaw(a0, []any{73, 15, 204}),
		movMr(14, 0, 12),
		addRi(14, 8),
		movRr(12, 0),
		subRi(13, 64),
		ret(),
		label("Lr5j_fl64_ff"),
		movRi(1, 56),
		label("Lr5j_fl64_lp"),
		movRr(6, 12),
		shrRcl(6),
		andRi(6, 255),
		movMr8(14, 0, 6),
		addRi(14, 1),
		cmpRi(6, 255),
		jcc("ne", "Lr5j_fl64_nz"),
		xorRr(6, 6),
		movMr8(14, 0, 6),
		addRi(14, 1),
		label("Lr5j_fl64_nz"),
		subRi(1, 8),
		jcc("ge", "Lr5j_fl64_lp"),
		movRr(12, 0),
		subRi(13, 64),
		ret(),
	)
	return a1
}

// Emit ONE full 16-pixel row of RGB24 -> 16B Y at [ydst] + 8 horizontal Cb pairs in `cdst` (14 or 6) + 8 Cr pairs in `rdst` (15 or 7).
// Shared AVX2 RGB24 -> 16x i16 (R=ymm3, G=ymm4, B=ymm5) deinterleaver over loaded (ymm0=lo16B, ymm1=hi8B).
// local
func xaR5xRgbDeint(acc any) any {
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVex(xaR5xVmem(acc, 2, 1, 1, 90, 2, 4, 1024), 2, 0, 1, 0, 0, 3, 2, -1),
					2,
					1,
					1,
					90,
					2,
					4,
					1040,
				),
				2,
				0,
				1,
				1,
				0,
				4,
				2,
				-1,
			),
			1,
			0,
			1,
			3,
			235,
			3,
			4,
			-1,
		),
		1,
		0,
		1,
		3,
		96,
		3,
		7,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVex(xaR5xVmem(a1, 2, 1, 1, 90, 2, 4, 1056), 2, 0, 1, 0, 0, 4, 2, -1),
					2,
					1,
					1,
					90,
					2,
					4,
					1072,
				),
				2,
				0,
				1,
				1,
				0,
				5,
				2,
				-1,
			),
			1,
			0,
			1,
			4,
			235,
			4,
			5,
			-1,
		),
		1,
		0,
		1,
		4,
		96,
		4,
		7,
		-1,
	)
	return xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVex(xaR5xVmem(a2, 2, 1, 1, 90, 2, 4, 1088), 2, 0, 1, 0, 0, 5, 2, -1),
					2,
					1,
					1,
					90,
					2,
					4,
					1104,
				),
				2,
				0,
				1,
				1,
				0,
				6,
				2,
				-1,
			),
			1,
			0,
			1,
			5,
			235,
			5,
			6,
			-1,
		),
		1,
		0,
		1,
		5,
		96,
		5,
		7,
		-1,
	)
}

// Shared AVX2 YCbCr 16-pixel dot helper: computes Cb_lo->ymm1, Y_lo->ymm0, Y_hi->ymm2 from (R=3,G=4,B=5,zero=7).
// local
func xaR5xRgbYcbLo(acc any) any {
	return xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(
								xaR5xVex(
									xaR5xVex(
										xaR5xVex(
											xaR5xVex(
												xaR5xVex(
													xaR5xVex(
														xaR5xVex(
															xaR5xVex(
																xaR5xVex(
																	xaR5xVex(
																		xaR5xVex(
																			xaR5xVex(xaR5xVex(acc, 1, 0, 1, 3, 97, 0, 4, -1), 1, 0, 1, 0, 245, 1, 10, -1),
																			1,
																			0,
																			1,
																			5,
																			97,
																			2,
																			7,
																			-1,
																		),
																		1,
																		0,
																		1,
																		2,
																		114,
																		6,
																		2,
																		15,
																	),
																	1,
																	0,
																	1,
																	1,
																	254,
																	1,
																	2,
																	-1,
																),
																1,
																0,
																1,
																1,
																254,
																1,
																13,
																-1,
															),
															1,
															0,
															1,
															1,
															114,
															2,
															1,
															16,
														),
														1,
														0,
														1,
														5,
														97,
														2,
														4,
														-1,
													),
													1,
													0,
													1,
													0,
													245,
													0,
													8,
													-1,
												),
												1,
												0,
												1,
												2,
												245,
												2,
												9,
												-1,
											),
											1,
											0,
											1,
											0,
											254,
											0,
											2,
											-1,
										),
										1,
										0,
										1,
										0,
										254,
										0,
										12,
										-1,
									),
									1,
									0,
									1,
									0,
									114,
									2,
									0,
									16,
								),
								1,
								0,
								1,
								3,
								105,
								2,
								4,
								-1,
							),
							1,
							0,
							1,
							5,
							105,
							6,
							4,
							-1,
						),
						1,
						0,
						1,
						2,
						245,
						2,
						8,
						-1,
					),
					1,
					0,
					1,
					6,
					245,
					6,
					9,
					-1,
				),
				1,
				0,
				1,
				2,
				254,
				2,
				6,
				-1,
			),
			1,
			0,
			1,
			2,
			254,
			2,
			12,
			-1,
		),
		1,
		0,
		1,
		2,
		114,
		2,
		2,
		16,
	)
}

// Reuses RG_lo & RG_hi across Y and Cb (-64 VEX ops/MCU!). When add-cb!=0, accumulates Cb directly into ymm14 (freeing ymm6!).
// local
func xaR5xRgb16Row(acc any, src any, ydst any, cdst any, rdst any) any {
	a3 := xaR5xRgbDeint(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVex(
							xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, src, 0), 1, 0, 2, 111, 2, src, 24),
							3,
							0,
							1,
							0,
							56,
							0,
							2,
							1,
						),
						1,
						0,
						2,
						126,
						1,
						src,
						16,
					),
					1,
					0,
					2,
					126,
					2,
					src,
					40,
				),
				3,
				0,
				1,
				1,
				56,
				1,
				2,
				1,
			),
			1,
			0,
			1,
			7,
			239,
			7,
			7,
			-1,
		),
	)
	ay2 := xaR5xVmem(
		xaR5xVex(
			xaR5xVex(xaR5xVex(xaR5xRgbYcbLo(a3), 2, 0, 1, 0, 43, 0, 2, -1), 1, 0, 1, 0, 103, 0, 0, -1),
			3,
			1,
			1,
			0,
			0,
			0,
			0,
			216,
		),
		1,
		0,
		2,
		127,
		0,
		ydst,
		0,
	)
	ac1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(ay2, 1, 0, 1, 3, 105, 0, 4, -1), 1, 0, 1, 0, 245, 0, 10, -1),
							1,
							0,
							1,
							5,
							105,
							2,
							7,
							-1,
						),
						1,
						0,
						1,
						2,
						114,
						6,
						2,
						15,
					),
					1,
					0,
					1,
					0,
					254,
					0,
					2,
					-1,
				),
				1,
				0,
				1,
				0,
				254,
				0,
				13,
				-1,
			),
			1,
			0,
			1,
			0,
			114,
			2,
			0,
			16,
		),
		2,
		0,
		1,
		1,
		2,
		cdst,
		0,
		-1,
	)
	ar0 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(ac1, 1, 0, 1, 4, 97, 0, 5, -1), 1, 0, 1, 0, 245, 0, 11, -1),
						1,
						0,
						1,
						3,
						97,
						2,
						7,
						-1,
					),
					1,
					0,
					1,
					2,
					114,
					6,
					2,
					15,
				),
				1,
				0,
				1,
				0,
				254,
				0,
				2,
				-1,
			),
			1,
			0,
			1,
			0,
			254,
			0,
			13,
			-1,
		),
		1,
		0,
		1,
		0,
		114,
		2,
		0,
		16,
	)
	return xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(ar0, 1, 0, 1, 4, 105, 1, 5, -1), 1, 0, 1, 1, 245, 1, 11, -1),
							1,
							0,
							1,
							3,
							105,
							2,
							7,
							-1,
						),
						1,
						0,
						1,
						2,
						114,
						6,
						2,
						15,
					),
					1,
					0,
					1,
					1,
					254,
					1,
					2,
					-1,
				),
				1,
				0,
				1,
				1,
				254,
				1,
				13,
				-1,
			),
			1,
			0,
			1,
			1,
			114,
			2,
			1,
			16,
		),
		2,
		0,
		1,
		0,
		2,
		rdst,
		1,
		-1,
	)
}

// Helper: pack (ymm_lo, ymm_hi) 32-bit values -> 16B [row 2r (8B) | row 2r+1 (8B)] and store to [dst+0].
// local
func xaR5xRgb8St16(acc any, lo any, hi any, dst any) any {
	return xaR5xVmem(
		xaR5xVex(
			xaR5xVex(xaR5xVex(acc, 2, 0, 1, lo, 43, lo, hi, -1), 1, 0, 1, lo, 103, lo, lo, -1),
			3,
			1,
			1,
			0,
			0,
			lo,
			lo,
			216,
		),
		1,
		0,
		2,
		127,
		lo,
		dst,
		0,
	)
}

// Inline 8x8 RGB24 -> 192B L1-hot stack [rsp+640..831] (Y[64]|Cb[64]|Cr[64]) via 256-bit AVX2 (2 rows/iter, 4 iters).
// local
func xaR5xRgb8L1Onto(acc any) any {
	a0 := xaR5xVsplat32(
		xaR5xVsplat32(
			xaR5xVsplat32(
				xaR5xVsplat32(
					xaR5xVsplat32(
						xaR5xVsplat32(
							xaAsm(
								acc,
								label("Lr5j_rgb8_l1"),
								movRm(0, 4, 432),
								movRr(2, 0),
								shlRi(2, 4),
								shlRi(0, 3),
								addRr(2, 0),
								movRm(0, 4, 392),
								addRr(2, 0),
								movRm(11, 4, 400),
								movRr(1, 2),
								addRr(1, 11),
								movRr(6, 4),
								addRi(6, 640),
								movRr(7, 4),
								addRi(7, 704),
								movRr(9, 4),
								addRi(9, 768),
								movRi(3, 4),
							),
							8,
							0,
							xaR5xP16(19595, 5703),
						),
						9,
						0,
						xaR5xP16(7471, 32767),
					),
					10,
					0,
					xaR5xP16(-11059, -21709),
				),
				11,
				0,
				xaR5xP16(-27439, -5329),
			),
			12,
			0,
			32768,
		),
		13,
		0,
		8421375,
	)
	a4 := xaR5xRgbDeint(
		xaR5xVex(
			xaR5xVex(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVex(
							xaR5xVmem(
								xaR5xVmem(xaAsm(a0, label("Lr5j_r8_lp")), 1, 0, 2, 111, 0, 2, 0),
								1,
								0,
								2,
								111,
								2,
								1,
								0,
							),
							3,
							0,
							1,
							0,
							56,
							0,
							2,
							1,
						),
						1,
						0,
						2,
						126,
						1,
						2,
						16,
					),
					1,
					0,
					2,
					126,
					2,
					1,
					16,
				),
				3,
				0,
				1,
				1,
				56,
				1,
				2,
				1,
			),
			1,
			0,
			1,
			7,
			239,
			7,
			7,
			-1,
		),
	)
	ay := xaR5xRgb8St16(xaR5xRgbYcbLo(a4), 0, 2, 6)
	ac := xaR5xRgb8St16(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(ay, 1, 0, 1, 3, 105, 0, 4, -1), 1, 0, 1, 0, 245, 0, 10, -1),
							1,
							0,
							1,
							5,
							105,
							2,
							7,
							-1,
						),
						1,
						0,
						1,
						2,
						114,
						6,
						2,
						15,
					),
					1,
					0,
					1,
					0,
					254,
					0,
					2,
					-1,
				),
				1,
				0,
				1,
				0,
				254,
				0,
				13,
				-1,
			),
			1,
			0,
			1,
			0,
			114,
			2,
			0,
			16,
		),
		1,
		0,
		7,
	)
	ar := xaR5xRgb8St16(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(
								xaR5xVex(
									xaR5xVex(
										xaR5xVex(
											xaR5xVex(
												xaR5xVex(
													xaR5xVex(
														xaR5xVex(xaR5xVex(ac, 1, 0, 1, 4, 97, 0, 5, -1), 1, 0, 1, 0, 245, 0, 11, -1),
														1,
														0,
														1,
														3,
														97,
														2,
														7,
														-1,
													),
													1,
													0,
													1,
													2,
													114,
													6,
													2,
													15,
												),
												1,
												0,
												1,
												0,
												254,
												0,
												2,
												-1,
											),
											1,
											0,
											1,
											0,
											254,
											0,
											13,
											-1,
										),
										1,
										0,
										1,
										0,
										114,
										2,
										0,
										16,
									),
									1,
									0,
									1,
									4,
									105,
									1,
									5,
									-1,
								),
								1,
								0,
								1,
								1,
								245,
								1,
								11,
								-1,
							),
							1,
							0,
							1,
							3,
							105,
							2,
							7,
							-1,
						),
						1,
						0,
						1,
						2,
						114,
						6,
						2,
						15,
					),
					1,
					0,
					1,
					1,
					254,
					1,
					2,
					-1,
				),
				1,
				0,
				1,
				1,
				254,
				1,
				13,
				-1,
			),
			1,
			0,
			1,
			1,
			114,
			2,
			1,
			16,
		),
		0,
		1,
		9,
	)
	return xaAsm(
		ar,
		movRm(11, 4, 400),
		shlRi(11, 1),
		addRr(2, 11),
		addRr(1, 11),
		addRi(6, 16),
		addRi(7, 16),
		addRi(9, 16),
		subRi(3, 1),
		jcc("ne", "Lr5j_r8_lp"),
		jmp("Lr5j_r16_dn"),
	)
}

// Inline 16x16 RGB24 -> 384B L1-hot stack [rsp+640..1023] converter via true 16-px 256-bit AVX2!
// 8 iterations (32 px/iter), 0 stack spills, 16B Y stores, 8B Cb/Cr stores!
// local
func xaR5xRgb16L1Onto(acc any) any {
	a0 := xaR5xVsplat32(
		xaR5xVsplat32(
			xaR5xVsplat32(
				xaR5xVsplat32(
					xaR5xVsplat32(
						xaR5xVsplat32(
							xaAsm(
								acc,
								label("Lr5j_rgb16_l1"),
								movRm(0, 4, 432),
								movRr(2, 0),
								shlRi(2, 5),
								shlRi(0, 4),
								addRr(2, 0),
								movRm(0, 4, 392),
								addRr(2, 0),
								movRm(11, 4, 400),
								movRr(1, 2),
								addRr(1, 11),
								movRr(6, 4),
								addRi(6, 640),
								movRr(10, 6),
								addRi(10, 16),
								movRr(7, 4),
								addRi(7, 896),
								movRr(9, 4),
								addRi(9, 960),
								movRi(3, 8),
							),
							8,
							0,
							xaR5xP16(19595, 5703),
						),
						9,
						0,
						xaR5xP16(7471, 32767),
					),
					10,
					0,
					xaR5xP16(-11059, -21709),
				),
				11,
				0,
				xaR5xP16(-27439, -5329),
			),
			12,
			0,
			32768,
		),
		13,
		0,
		8421375,
	)
	a1 := xaR5xRgb16Row(xaR5xRgb16Row(xaAsm(a0, label("Lr5j_r16_lp")), 2, 6, 14, 15), 1, 10, 6, 7)
	a2 := xaR5xVmem(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVmem(a1, 2, 1, 1, 90, 2, 4, 1120), 1, 0, 1, 6, 254, 6, 14, -1),
							1,
							0,
							1,
							6,
							254,
							6,
							2,
							-1,
						),
						1,
						0,
						1,
						6,
						114,
						2,
						6,
						2,
					),
					2,
					0,
					1,
					6,
					43,
					6,
					6,
					-1,
				),
				3,
				1,
				1,
				0,
				0,
				6,
				6,
				216,
			),
			1,
			0,
			0,
			6,
			103,
			6,
			6,
			-1,
		),
		1,
		0,
		1,
		214,
		6,
		7,
		0,
	)
	a3 := xaR5xVmem(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(a2, 1, 0, 1, 7, 254, 7, 15, -1), 1, 0, 1, 7, 254, 7, 2, -1),
						1,
						0,
						1,
						7,
						114,
						2,
						7,
						2,
					),
					2,
					0,
					1,
					7,
					43,
					7,
					7,
					-1,
				),
				3,
				1,
				1,
				0,
				0,
				7,
				7,
				216,
			),
			1,
			0,
			0,
			7,
			103,
			7,
			7,
			-1,
		),
		1,
		0,
		1,
		214,
		7,
		9,
		0,
	)
	return xaAsm(
		a3,
		movRm(11, 4, 400),
		shlRi(11, 1),
		addRr(2, 11),
		addRr(1, 11),
		addRi(6, 32),
		addRi(10, 32),
		addRi(7, 8),
		addRi(9, 8),
		subRi(3, 1),
		jcc("ne", "Lr5j_r16_lp"),
		jmp("Lr5j_r16_dn"),
	)
}

// Emit inline 32-bit JPEG SWAR flush (used by flt 14 Lr5j_emit).
// Zero r12 masking needed: bits above bc in r12 are shifted past bit 31 by `shr cl` + ignored by 32-bit bswap32/mov-mr32!
// local
func xaR5xJpegFlush32(acc any, lblSkip any, lblFf any, lblFflp any, lblFfnz any) any {
	return xaAsm(
		acc,
		cmpRi(13, 32),
		jcc("b", lblSkip),
		subRi(13, 32),
		movRr(0, 12),
		movRr(1, 13),
		shrRcl(0),
		shlRi(0, 32),
		shrRi(0, 32),
		movRr(6, 0),
		xorRi(6, -1),
		subRi(6, 16843009),
		andRr(6, 0),
		andRi(6, -2139062144),
		cmpRi(6, 0),
		jcc("ne", lblFf),
		bswap32(0),
		movMr32(14, 0, 0),
		addRi(14, 4),
		jmp(lblSkip),
		label(lblFf),
		movRi(1, 24),
		label(lblFflp),
		movRr(6, 0),
		shrRcl(6),
		andRi(6, 255),
		movMr8(14, 0, 6),
		addRi(14, 1),
		cmpRi(6, 255),
		jcc("ne", lblFfnz),
		xorRr(6, 6),
		movMr8(14, 0, 6),
		addRi(14, 1),
		label(lblFfnz),
		subRi(1, 8),
		jcc("ge", lblFflp),
		label(lblSkip),
	)
}

// Emit flt 14 (R5 JPEG SWAR token bitstream emitter): rdi=14, rsi=dp(out), rdx=rp(toks), rcx=pp(htab), r8=cnt.
// local
func xaR5xJpegEmitOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("Lr5j_emit"),
		push(5),
		push(3),
		push(12),
		push(13),
		push(14),
		push(15),
		movRr(5, 6),
		movRr(3, 2),
		movRr(15, 1),
		movRr(7, 8),
		movRm32(14, 5, 0),
		addRr(14, 5),
		movRm32(8, 5, 4),
		subRi(8, 16),
		addRr(8, 5),
		movRm(12, 5, 12),
		movRm32(13, 5, 20),
		xorRr(9, 9),
		label("Lr5j_emit_lp"),
		cmpRr(9, 7),
		jcc("ae", "Lr5j_emit_done"),
		cmpRr(14, 8),
		jcc("a", "Lr5j_emit_done"),
		movRr(11, 9),
		shlRi(11, 2),
		addRr(11, 3),
		movRm32(2, 11, 0),
		movsxRr(32, 2, 2),
		cmpRi(2, 0),
		jcc("l", "Lr5j_emit_done"),
		cmpRi(2, 67108864),
		jcc("ge", "Lr5j_emit_done"),
		movRr(11, 2),
		shrRi(11, 16),
		andRi(11, 1023),
		shlRi(11, 2),
		addRr(11, 15),
		movRm32(0, 11, 0),
		movRr(6, 0),
		shrRi(6, 16),
		andRi(0, 65535),
		movRr(1, 2),
		shrRi(1, 12),
		andRi(1, 15),
		movRr(10, 6),
		addRr(10, 1),
		cmpRi(10, 32),
		jcc("a", "Lr5j_emit_done"),
		shlRcl(0),
		andRi(2, 4095),
		orRr(0, 2),
		movRr(1, 10),
		shlRcl(12),
		orRr(12, 0),
		addRr(13, 10),
	)
	a1 := xaR5xJpegFlush32(a0, "Lr5j_emit_nf", "Lr5j_emit_ff", "Lr5j_emit_fl", "Lr5j_emit_fn")
	return xaAsm(
		a1,
		addRi(9, 1),
		jmp("Lr5j_emit_lp"),
		label("Lr5j_emit_done"),
		label("Lr5j_emit_dr"),
		cmpRi(13, 8),
		jcc("b", "Lr5j_emit_st"),
		subRi(13, 8),
		movRr(6, 12),
		movRr(1, 13),
		shrRcl(6),
		andRi(6, 255),
		movMr8(14, 0, 6),
		addRi(14, 1),
		cmpRi(6, 255),
		jcc("ne", "Lr5j_emit_dnz"),
		xorRr(6, 6),
		movMr8(14, 0, 6),
		addRi(14, 1),
		label("Lr5j_emit_dnz"),
		movRi(11, 1),
		shlRcl(11),
		subRi(11, 1),
		andRr(12, 11),
		jmp("Lr5j_emit_dr"),
		label("Lr5j_emit_st"),
		subRr(14, 5),
		movMr32(5, 0, 14),
		movMr(5, 12, 12),
		movMr32(5, 20, 13),
		movMr32(5, 56, 9),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		pop(5),
		movRi(0, 1),
		jmp(29),
	)
}

// Pure-VEX 128-bit AVX2 8x8 i16 transpose IN REGISTERS: xmm0..7 -> transposed rows in xmm0,2,4,6,8,9,10,11 (zero stack!).
// local
func xaR5xTr8x8Reg(acc any) any {
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(acc, 1, 0, 0, 0, 105, 8, 1, -1), 1, 0, 0, 0, 97, 0, 1, -1),
							1,
							0,
							0,
							2,
							105,
							9,
							3,
							-1,
						),
						1,
						0,
						0,
						2,
						97,
						2,
						3,
						-1,
					),
					1,
					0,
					0,
					4,
					105,
					10,
					5,
					-1,
				),
				1,
				0,
				0,
				4,
				97,
				4,
				5,
				-1,
			),
			1,
			0,
			0,
			6,
			105,
			11,
			7,
			-1,
		),
		1,
		0,
		0,
		6,
		97,
		6,
		7,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a1, 1, 0, 0, 0, 98, 1, 2, -1), 1, 0, 0, 0, 106, 3, 2, -1),
							1,
							0,
							0,
							8,
							98,
							5,
							9,
							-1,
						),
						1,
						0,
						0,
						8,
						106,
						7,
						9,
						-1,
					),
					1,
					0,
					0,
					4,
					98,
					12,
					6,
					-1,
				),
				1,
				0,
				0,
				4,
				106,
				13,
				6,
				-1,
			),
			1,
			0,
			0,
			10,
			98,
			14,
			11,
			-1,
		),
		1,
		0,
		0,
		10,
		106,
		15,
		11,
		-1,
	)
	return xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a2, 1, 0, 0, 1, 108, 0, 12, -1), 1, 0, 0, 1, 109, 2, 12, -1),
							1,
							0,
							0,
							3,
							108,
							4,
							13,
							-1,
						),
						1,
						0,
						0,
						3,
						109,
						6,
						13,
						-1,
					),
					1,
					0,
					0,
					5,
					108,
					8,
					14,
					-1,
				),
				1,
				0,
				0,
				5,
				109,
				9,
				14,
				-1,
			),
			1,
			0,
			0,
			7,
			108,
			10,
			15,
			-1,
		),
		1,
		0,
		0,
		7,
		109,
		11,
		15,
		-1,
	)
}

// Pack 8x i32 in ymm `src` into 8x i16 in low 128b of ymm `dst` (`vpackssdw` + `vpermq 0xD8`, zero stack!).
// local
func xaR5xPack1I16(acc any, dst any, src any) any {
	return xaR5xVex(xaR5xVex(acc, 1, 0, 1, src, 107, dst, src, -1), 3, 1, 1, 0, 0, dst, dst, 216)
}

// Pure-VEX 128-bit AVX2 8x8 i16 transpose [rsp + src-off] -> [rsp + dst-off] (zero legacy SSE2 transitions).
// local
func xaR5xTr8x8I16Vex(acc any, srcOff any, dstOff any) any {
	a0 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVmem(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVmem(
							xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, 4, srcOff), 1, 0, 2, 111, 1, 4, (srcOff + 16)),
							1,
							0,
							2,
							111,
							2,
							4,
							(srcOff + 32),
						),
						1,
						0,
						2,
						111,
						3,
						4,
						(srcOff + 48),
					),
					1,
					0,
					2,
					111,
					4,
					4,
					(srcOff + 64),
				),
				1,
				0,
				2,
				111,
				5,
				4,
				(srcOff + 80),
			),
			1,
			0,
			2,
			111,
			6,
			4,
			(srcOff + 96),
		),
		1,
		0,
		2,
		111,
		7,
		4,
		(srcOff + 112),
	)
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a0, 1, 0, 0, 0, 105, 8, 1, -1), 1, 0, 0, 0, 97, 0, 1, -1),
							1,
							0,
							0,
							2,
							105,
							9,
							3,
							-1,
						),
						1,
						0,
						0,
						2,
						97,
						2,
						3,
						-1,
					),
					1,
					0,
					0,
					4,
					105,
					10,
					5,
					-1,
				),
				1,
				0,
				0,
				4,
				97,
				4,
				5,
				-1,
			),
			1,
			0,
			0,
			6,
			105,
			11,
			7,
			-1,
		),
		1,
		0,
		0,
		6,
		97,
		6,
		7,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a1, 1, 0, 0, 0, 98, 1, 2, -1), 1, 0, 0, 0, 106, 3, 2, -1),
							1,
							0,
							0,
							8,
							98,
							5,
							9,
							-1,
						),
						1,
						0,
						0,
						8,
						106,
						7,
						9,
						-1,
					),
					1,
					0,
					0,
					4,
					98,
					12,
					6,
					-1,
				),
				1,
				0,
				0,
				4,
				106,
				13,
				6,
				-1,
			),
			1,
			0,
			0,
			10,
			98,
			14,
			11,
			-1,
		),
		1,
		0,
		0,
		10,
		106,
		15,
		11,
		-1,
	)
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a2, 1, 0, 0, 1, 108, 0, 12, -1), 1, 0, 0, 1, 109, 2, 12, -1),
							1,
							0,
							0,
							3,
							108,
							4,
							13,
							-1,
						),
						1,
						0,
						0,
						3,
						109,
						6,
						13,
						-1,
					),
					1,
					0,
					0,
					5,
					108,
					8,
					14,
					-1,
				),
				1,
				0,
				0,
				5,
				109,
				9,
				14,
				-1,
			),
			1,
			0,
			0,
			7,
			108,
			10,
			15,
			-1,
		),
		1,
		0,
		0,
		7,
		109,
		11,
		15,
		-1,
	)
	return xaR5xVmem(
		xaR5xVmem(
			xaR5xVmem(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVmem(
							xaR5xVmem(xaR5xVmem(a3, 1, 0, 2, 127, 0, 4, dstOff), 1, 0, 2, 127, 2, 4, (dstOff + 16)),
							1,
							0,
							2,
							127,
							4,
							4,
							(dstOff + 32),
						),
						1,
						0,
						2,
						127,
						6,
						4,
						(dstOff + 48),
					),
					1,
					0,
					2,
					127,
					8,
					4,
					(dstOff + 64),
				),
				1,
				0,
				2,
				127,
				9,
				4,
				(dstOff + 80),
			),
			1,
			0,
			2,
			127,
			10,
			4,
			(dstOff + 96),
		),
		1,
		0,
		2,
		127,
		11,
		4,
		(dstOff + 112),
	)
}

// Pure-VEX 128-bit AVX2 pack of 8x8 i32 at [rsp + src-off] into 8x8 i16 at [rsp + dst-off] (zero legacy SSE2).
// local
func xaR5xPackI32I16Vex(acc any, srcOff any, dstOff any, r any) any {
	if (r >= 8) {
		return acc
	} else {
		so := (srcOff + (r * 32))
		do := (dstOff + (r * 16))
		a0 := xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, 4, so), 1, 0, 2, 111, 1, 4, (so + 16))
		a1 := xaR5xVmem(xaR5xVex(a0, 1, 0, 0, 0, 107, 0, 1, -1), 1, 0, 2, 127, 0, 4, do)
		return xaR5xPackI32I16Vex(a1, srcOff, dstOff, (r + 1))
	}
}

// Emit 1-instruction `vpbroadcastd disp32(%rsp), %ymmN` (zero GPR clobber, zero GPR->XMM cross-domain stall).
// local
func xaR5xVbcastRsp(acc any, ymm any, disp any) any {
	b1 := (func() any { if (ymm >= 8) { return 0 }; return 128 }() + 64 + 32 + 2)
	mrm := (128 + ((ymm & 7) * 8) + 4)
	d0 := (disp & 255)
	d1 := (alShr(disp, 8) & 255)
	d2 := (alShr(disp, 16) & 255)
	d3 := (alShr(disp, 24) & 255)
	return xaR5xRaw(acc, []any{196, b1, 125, 88, mrm, 36, d0, d1, d2, d3})
}

// Emit `vpmaddwd` 2-pair dot using pre-stored 32-bit constants at [rsp+off1] and [rsp+off2] (zero cross-domain stalls!).
// local
func xaR5xVdot8Rsp(acc any, dst any, p1 any, off1 any, p2 any, off2 any) any {
	return xaR5xVex(
		xaR5xVex(
			xaR5xVbcastRsp(xaR5xVex(xaR5xVbcastRsp(acc, 14, off1), 1, 0, 1, p1, 245, 14, 14, -1), 15, off2),
			1,
			0,
			1,
			p2,
			245,
			15,
			15,
			-1,
		),
		1,
		0,
		1,
		14,
		254,
		dst,
		15,
		-1,
	)
}

// Emit IN-REGISTER 1D AVX2 FDCT core from transposed xmm0,2,4,6,8,9,10,11 (zero stack loads/stores!).
// Outputs 8x i32 rows in ymm0(r0), ymm7(r1), ymm2(r2), ymm6(r3), ymm1(r4), ymm5(r5), ymm3(r6), ymm4(r7).
// local
func xaR5xFdct1dReg(acc any, p2 any, cbase any) any {
	sh := func() any { if alTruthy(p2) { return 15 }; return 11 }()
	boff := (cbase + func() any { if alTruthy(p2) { return 52 }; return 48 }())
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(acc, 1, 0, 0, 0, 253, 12, 11, -1), 1, 0, 0, 2, 253, 13, 10, -1),
							1,
							0,
							0,
							4,
							253,
							14,
							9,
							-1,
						),
						1,
						0,
						0,
						6,
						253,
						15,
						8,
						-1,
					),
					1,
					0,
					0,
					0,
					249,
					0,
					11,
					-1,
				),
				1,
				0,
				0,
				2,
				249,
				2,
				10,
				-1,
			),
			1,
			0,
			0,
			4,
			249,
			4,
			9,
			-1,
		),
		1,
		0,
		0,
		6,
		249,
		6,
		8,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a1, 1, 0, 0, 12, 253, 8, 15, -1), 1, 0, 0, 12, 249, 9, 15, -1),
			1,
			0,
			0,
			13,
			253,
			10,
			14,
			-1,
		),
		1,
		0,
		0,
		13,
		249,
		11,
		14,
		-1,
	)
	a2b := xaR5xVpair8(xaR5xVpair8(a2, 9, 11, 9, 15), 11, 2, 0, 15)
	a5 := xaR5xVpair8(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(a2b, 2, 0, 1, 0, 35, 12, 8, -1), 2, 0, 1, 0, 35, 13, 10, -1),
				1,
				0,
				1,
				12,
				254,
				0,
				13,
				-1,
			),
			1,
			0,
			1,
			12,
			250,
			1,
			13,
			-1,
		),
		10,
		6,
		4,
		15,
	)
	a6 := func() any {
		if alTruthy(p2) {
			b0 := xaR5xVbcastRsp(a5, 12, (cbase + 56))
			return xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(b0, 1, 0, 1, 0, 254, 0, 12, -1), 1, 0, 1, 1, 254, 1, 12, -1),
					1,
					0,
					1,
					0,
					114,
					4,
					0,
					2,
				),
				1,
				0,
				1,
				1,
				114,
				4,
				1,
				2,
			)
		} else {
			return xaR5xVex(xaR5xVex(a5, 1, 0, 1, 0, 114, 6, 0, 2), 1, 0, 1, 1, 114, 6, 1, 2)
		}
	}()
	a7 := xaR5xVbcastRsp(a6, 12, boff)
	a8 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVbcastRsp(a7, 2, (cbase + 8)), 1, 0, 1, 9, 245, 2, 2, -1),
			1,
			0,
			1,
			2,
			254,
			2,
			12,
			-1,
		),
		1,
		0,
		1,
		2,
		114,
		4,
		2,
		sh,
	)
	a9 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVbcastRsp(a8, 3, (cbase + 12)), 1, 0, 1, 9, 245, 3, 3, -1),
			1,
			0,
			1,
			3,
			254,
			3,
			12,
			-1,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		sh,
	)
	a11 := xaR5xVex(
		xaR5xVex(xaR5xVdot8Rsp(a9, 4, 10, (cbase + 16), 11, (cbase + 20)), 1, 0, 1, 4, 254, 4, 12, -1),
		1,
		0,
		1,
		4,
		114,
		4,
		4,
		sh,
	)
	a12 := xaR5xVex(
		xaR5xVex(xaR5xVdot8Rsp(a11, 5, 10, (cbase + 24), 11, (cbase + 28)), 1, 0, 1, 5, 254, 5, 12, -1),
		1,
		0,
		1,
		5,
		114,
		4,
		5,
		sh,
	)
	a13 := xaR5xVex(
		xaR5xVex(xaR5xVdot8Rsp(a12, 6, 10, (cbase + 32), 11, (cbase + 36)), 1, 0, 1, 6, 254, 6, 12, -1),
		1,
		0,
		1,
		6,
		114,
		4,
		6,
		sh,
	)
	return xaR5xVex(
		xaR5xVex(xaR5xVdot8Rsp(a13, 7, 10, (cbase + 40), 11, (cbase + 44)), 1, 0, 1, 7, 254, 7, 12, -1),
		1,
		0,
		1,
		7,
		114,
		4,
		7,
		sh,
	)
}

// Quantize 2 i32 rows (ra, rb) directly in registers via 2-op vpmulhuw -> packed signed i16[16] in ymm `dreg` (ZERO stack!).
// local
func xaR5xQ16Reg(acc any, ra any, rb any, c any, dreg any) any {
	qo := (c * 32)
	a0 := xaR5xVex(
		xaR5xVex(xaR5xVex(acc, 1, 0, 1, ra, 107, 12, rb, -1), 3, 1, 1, 0, 0, 12, 12, 216),
		2,
		0,
		1,
		0,
		29,
		13,
		12,
		-1,
	)
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaAsm(a0, vmovdquYm(14, 8, qo)), 1, 0, 1, 13, 253, 13, 14, -1),
			1,
			0,
			1,
			13,
			113,
			2,
			13,
			3,
		),
		1,
		0,
		1,
		13,
		113,
		6,
		13,
		2,
	)
	a2 := xaR5xVex(
		xaAsm(
			xaR5xVex(xaAsm(a1, vmovdquYm(14, 8, (qo + 128))), 1, 0, 1, 13, 228, 13, 14, -1),
			vmovdquYm(14, 8, (qo + 256)),
		),
		1,
		0,
		1,
		13,
		228,
		13,
		14,
		-1,
	)
	return xaR5xVex(a2, 2, 0, 1, 13, 9, dreg, 12, -1)
}

// Load 1 row of 8 u8 from [r2] -> i16 - 128 (in xmm14) into xmm `dst` via 1-op vpmovzxbw (`0F 38 30`), advance r2 += r1.
// local
func xaR5xLdU8Row(acc any, dst any) any {
	return xaAsm(
		xaR5xVex(xaR5xVmem(acc, 2, 0, 1, 48, dst, 2, 0), 1, 0, 0, dst, 249, dst, 14, -1),
		addRr(2, 1),
	)
}

// Emit ZERO-LOOP IN-REGISTER 8x8 load + 2D FDCT + 4x16-wide vpmulhuw quantize + 15-diag AVX2 Zigzag + 64-bit rbp mask!
// local
func xaR5xJpegEncFdctQ(acc any) any {
	a0 := xaR5xVex(
		xaR5xVex(xaAsm(acc, movRi(0, 8388736)), 1, 0, 0, 0, 110, 14, 0, -1),
		1,
		0,
		0,
		0,
		112,
		14,
		14,
		0,
	)
	a1 := xaR5xLdU8Row(
		xaR5xLdU8Row(
			xaR5xLdU8Row(
				xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(xaR5xLdU8Row(a0, 0), 1), 2), 3), 4),
				5,
			),
			6,
		),
		7,
	)
	a2 := xaR5xFdct1dReg(xaR5xTr8x8Reg(a1), nil, 512)
	a2p := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a2, 1, 0, 1, 0, 107, 12, 7, -1), 3, 1, 1, 0, 0, 12, 12, 216),
							1,
							0,
							1,
							2,
							107,
							13,
							6,
							-1,
						),
						3,
						1,
						1,
						0,
						0,
						13,
						13,
						216,
					),
					1,
					0,
					1,
					1,
					107,
					14,
					5,
					-1,
				),
				3,
				1,
				1,
				0,
				0,
				14,
				14,
				216,
			),
			1,
			0,
			1,
			3,
			107,
			15,
			4,
			-1,
		),
		3,
		1,
		1,
		0,
		0,
		15,
		15,
		216,
	)
	a2q := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a2p, 1, 0, 0, 0, 111, 0, 12, -1), 3, 0, 1, 0, 57, 12, 1, 1),
							1,
							0,
							0,
							0,
							111,
							2,
							13,
							-1,
						),
						3,
						0,
						1,
						0,
						57,
						13,
						3,
						1,
					),
					1,
					0,
					0,
					0,
					111,
					4,
					14,
					-1,
				),
				3,
				0,
				1,
				0,
				57,
				14,
				5,
				1,
			),
			1,
			0,
			0,
			0,
			111,
			6,
			15,
			-1,
		),
		3,
		0,
		1,
		0,
		57,
		15,
		7,
		1,
	)
	a3 := xaR5xFdct1dReg(xaR5xTr8x8Reg(a2q), true, 512)
	a3q := xaR5xQ16Reg(
		xaR5xQ16Reg(xaR5xQ16Reg(xaR5xQ16Reg(a3, 0, 7, 0, 8), 2, 6, 1, 9), 1, 5, 2, 10),
		3,
		4,
		3,
		11,
	)
	a3d := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(a3q, 2, 0, 1, 0, 29, 0, 8, -1), 2, 0, 1, 0, 29, 2, 9, -1),
						2,
						0,
						1,
						0,
						29,
						1,
						10,
						-1,
					),
					1,
					0,
					1,
					2,
					238,
					2,
					1,
					-1,
				),
				2,
				0,
				1,
				0,
				29,
				1,
				11,
				-1,
			),
			1,
			0,
			1,
			2,
			238,
			2,
			1,
			-1,
		),
		1,
		0,
		1,
		0,
		238,
		3,
		2,
		-1,
	)
	a4 := xaAsm(
		xaR5xVex(
			xaR5xVex(xaR5xVbcastRsp(a3d, 1, 596), 1, 0, 1, 3, 101, 4, 1, -1),
			1,
			0,
			1,
			0,
			215,
			0,
			4,
			-1,
		),
		cmpRi(0, 0),
		jcc("e", "Lr5j_rng_ok"),
	)
	a4b := xaAsm(
		xaR5xVex(xaR5xVex(a4, 1, 0, 1, 2, 101, 2, 1, -1), 1, 0, 1, 0, 215, 0, 2, -1),
		cmpRi(0, 0),
		jcc("ne", "Lr5j_enc_err"),
	)
	a4c := xaAsm(
		xaR5xVex(xaR5xVex(a4b, 1, 0, 1, 0, 101, 0, 1, -1), 1, 0, 1, 0, 215, 0, 0, -1),
		andRi(0, -4),
		cmpRi(0, 0),
		jcc("ne", "Lr5j_enc_err"),
	)
	a4d := xaAsm(
		xaR5xVex(
			xaR5xVex(xaR5xVbcastRsp(a4c, 1, 592), 1, 0, 1, 3, 101, 3, 1, -1),
			1,
			0,
			1,
			0,
			215,
			0,
			3,
			-1,
		),
		cmpRi(0, 0),
		jcc("ne", "Lr5j_enc_err"),
		label("Lr5j_rng_ok"),
	)
	a5 := xaAsm(
		xaR5xZz16Store(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(
								xaR5xVex(
									xaR5xVex(xaR5xVex(a4d, 1, 0, 0, 0, 111, 0, 8, -1), 3, 0, 1, 0, 57, 8, 1, 1),
									1,
									0,
									0,
									0,
									111,
									2,
									9,
									-1,
								),
								3,
								0,
								1,
								0,
								57,
								9,
								3,
								1,
							),
							1,
							0,
							0,
							0,
							111,
							4,
							10,
							-1,
						),
						3,
						0,
						1,
						0,
						57,
						10,
						5,
						1,
					),
					1,
					0,
					0,
					0,
					111,
					6,
					11,
					-1,
				),
				3,
				0,
				1,
				0,
				57,
				11,
				7,
				1,
			),
			576,
		),
		label("Lr5j_zz_dn"),
	)
	return a5
}

// Emit Pass-1 Opt-Huffman u32 tokens + histogram increments (mode 4=Gray8, 5=Y420) with branchless sign-magnitude.
// local
func xaR5xJpegEncTokBlk(acc any) any {
	a0 := xaAsm(
		acc,
		label("Lr5j_tok_blk"),
		xorRr(0, 0),
		movRr(11, 5),
		andRi(11, 1),
		cmpRi(11, 0),
		jcc("e", "Lr5j_tdc_z"),
		movRr(11, 4),
	)
	a0b := xaAsm(
		xaR5xRaw(a0, []any{73, 15, 191, 3}),
		label("Lr5j_tdc_z"),
		movRm(7, 4, 448),
		movRr(11, 7),
		shlRi(11, 3),
		addRr(11, 4),
		movRm(2, 11, 464),
		movMr(11, 464, 0),
		subRr(0, 2),
		movRr(6, 0),
		addRi(6, 2047),
		cmpRi(6, 4094),
		jcc("a", "Lr5j_enc_err"),
		xorRr(1, 1),
		xorRr(2, 2),
		cmpRi(0, 0),
		jcc("e", "Lr5j_tdc_em"),
		movRr(6, 0),
		sarRi(6, 63),
		movRr(2, 0),
		xorRr(2, 6),
		subRr(2, 6),
		bsrRr(1, 2),
		addRi(1, 1),
		movRr(2, 0),
		addRr(2, 6),
		movRi(11, 1),
		shlRcl(11),
		subRi(11, 1),
		andRr(2, 11),
		label("Lr5j_tdc_em"),
		xorRr(11, 11),
		cmpRi(7, 0),
		jcc("e", "Lr5j_tdc_b0"),
		movRi(11, 256),
		label("Lr5j_tdc_b0"),
		addRr(11, 1),
		movRm(6, 4, 384),
		movRr(0, 11),
		shlRi(0, 2),
		addRr(6, 0),
		movRm32(0, 6, 64),
		addRi(0, 1),
		movMr32(6, 64, 0),
		shlRi(11, 16),
		shlRi(1, 12),
		orRr(11, 1),
		orRr(11, 2),
		movMr32(14, 0, 11),
		addRi(14, 4),
		movRi(10, 512),
		cmpRi(7, 0),
		jcc("e", "Lr5j_tac_b0"),
		movRi(10, 768),
		label("Lr5j_tac_b0"),
		shrRi(5, 1),
		movRi(3, -1),
		label("Lr5j_tac_lp"),
		cmpRi(5, 0),
		jcc("e", "Lr5j_tac_end"),
	)
	a1 := xaAsm(
		xaR5xRaw(a0b, []any{76, 15, 188, 197}),
		movRr(11, 5),
		subRi(11, 1),
		andRr(5, 11),
		movRr(9, 8),
		subRr(9, 3),
		subRi(9, 1),
		movRr(3, 8),
		movRr(11, 8),
		shlRi(11, 1),
		addRi(11, 2),
		addRr(11, 4),
	)
	a2 := xaAsm(
		xaR5xRaw(a1, []any{73, 15, 191, 3}),
		movRr(6, 0),
		addRi(6, 1023),
		cmpRi(6, 2046),
		jcc("a", "Lr5j_enc_err"),
		label("Lr5j_tzrl_lp"),
		cmpRi(9, 16),
		jcc("b", "Lr5j_tac_sym"),
		subRi(9, 16),
		movRr(11, 10),
		addRi(11, 240),
		movRm(6, 4, 384),
		movRr(2, 11),
		shlRi(2, 2),
		addRr(6, 2),
		movRm32(2, 6, 64),
		addRi(2, 1),
		movMr32(6, 64, 2),
		shlRi(11, 16),
		movMr32(14, 0, 11),
		addRi(14, 4),
		jmp("Lr5j_tzrl_lp"),
		label("Lr5j_tac_sym"),
		movRr(6, 0),
		sarRi(6, 63),
		movRr(2, 0),
		xorRr(2, 6),
		subRr(2, 6),
		bsrRr(1, 2),
		addRi(1, 1),
		movRr(2, 0),
		addRr(2, 6),
		movRi(11, 1),
		shlRcl(11),
		subRi(11, 1),
		andRr(2, 11),
		movRr(11, 9),
		shlRi(11, 4),
		orRr(11, 1),
		addRr(11, 10),
		movRm(6, 4, 384),
		movRr(0, 11),
		shlRi(0, 2),
		addRr(6, 0),
		movRm32(0, 6, 64),
		addRi(0, 1),
		movMr32(6, 64, 0),
		shlRi(11, 16),
		shlRi(1, 12),
		orRr(11, 1),
		orRr(11, 2),
		movMr32(14, 0, 11),
		addRi(14, 4),
		jmp("Lr5j_tac_lp"),
		label("Lr5j_tac_end"),
		cmpRi(3, 62),
		jcc("ge", "Lr5j_blk_done"),
		movRr(11, 10),
		movRm(6, 4, 384),
		movRr(0, 11),
		shlRi(0, 2),
		addRr(6, 0),
		movRm32(0, 6, 64),
		addRi(0, 1),
		movMr32(6, 64, 0),
		shlRi(11, 16),
		movMr32(14, 0, 11),
		addRi(14, 4),
		jmp("Lr5j_blk_done"),
	)
	return a2
}

// Emit direct DC+AC Huffman encoding from zigzag i16[64] at [rsp+0..127] + 64-bit nz_mask in rbp(5) (zero-skip bsf!).
// local
func xaR5xJpegEncHuffBlk(acc any) any {
	a0 := xaAsm(
		acc,
		xorRr(0, 0),
		movRr(11, 5),
		andRi(11, 1),
		cmpRi(11, 0),
		jcc("e", "Lr5j_dc_z"),
		movRr(11, 4),
	)
	a0b := xaAsm(
		xaR5xRaw(a0, []any{73, 15, 191, 3}),
		label("Lr5j_dc_z"),
		movRm(7, 4, 448),
		movRr(11, 7),
		shlRi(11, 3),
		addRr(11, 4),
		movRm(2, 11, 464),
		movMr(11, 464, 0),
		subRr(0, 2),
		movRr(6, 0),
		addRi(6, 1023),
		cmpRi(6, 2046),
		jcc("a", "Lr5j_dc_big"),
		shlRi(6, 2),
		addRr(6, 15),
		movRm32(2, 6, 6148),
		movRr(1, 2),
		shrRi(1, 16),
		andRi(2, 65535),
		jmp("Lr5j_dc_emit"),
		label("Lr5j_dc_big"),
		cmpRi(0, -2047),
		jcc("l", "Lr5j_enc_err"),
		cmpRi(0, 2047),
		jcc("g", "Lr5j_enc_err"),
		movRi(1, 11),
		movRr(6, 0),
		sarRi(6, 63),
		movRr(2, 0),
		addRr(2, 6),
		andRi(2, 2047),
		label("Lr5j_dc_emit"),
		xorRr(11, 11),
		cmpRi(7, 0),
		jcc("e", "Lr5j_dc_b0"),
		movRi(11, 16),
		label("Lr5j_dc_b0"),
		addRr(11, 1),
		shlRi(11, 3),
		addRr(11, 15),
		movRm32(0, 11, 1792),
		movRm32(1, 11, 1796),
		orRr(0, 2),
	)
	a1 := xaR5xJpegPut64(a0b, "Lr5j_dc_nf", "Lr5j_dc_fl")
	a2 := xaAsm(
		a1,
		movRr(10, 15),
		addRi(10, 14336),
		cmpRi(7, 0),
		jcc("e", "Lr5j_ac_b0"),
		addRi(10, 2048),
		label("Lr5j_ac_b0"),
		movRr(7, 15),
		addRi(7, 10240),
		shrRi(5, 1),
		xorRr(3, 3),
		cmpRi(5, 0),
		jcc("e", "Lr5j_ac_end"),
		label("Lr5j_ac_lp"),
	)
	a2b := xaAsm(
		xaR5xRaw(a2, []any{76, 15, 188, 197}),
		movRr(11, 5),
		subRi(11, 1),
		andRr(5, 11),
		movRr(9, 8),
		subRr(9, 3),
		movRr(3, 8),
		addRi(3, 1),
	)
	a2c := xaAsm(
		xaR5xRaw(a2b, []any{74, 15, 191, 68, 68, 2}),
		cmpRi(9, 16),
		jcc("ae", "Lr5j_zrl_lp"),
		label("Lr5j_ac_sym"),
	)
	a4b := xaAsm(xaR5xRaw(a2c, []any{15, 183, 20, 135, 15, 183, 76, 135, 2}), shlRi(9, 4), orRr(9, 1))
	a5 := xaAsm(
		xaR5xRaw(a4b, []any{67, 139, 4, 202, 67, 139, 76, 202, 4}),
		orRr(0, 2),
		addRr(13, 1),
		jcc("ns", "Lr5j_ac_fl"),
		shlRcl(12),
		orRr(12, 0),
		label("Lr5j_ac_nf"),
		cmpRi(5, 0),
		jcc("ne", "Lr5j_ac_lp"),
		label("Lr5j_ac_end"),
		cmpRi(3, 63),
		jcc("ge", "Lr5j_blk_done"),
		movRm32(0, 10, 0),
		movRm32(1, 10, 4),
	)
	a6 := xaR5xJpegPut64(a5, "Lr5j_eb_nf", "Lr5j_eb_fl")
	a7 := xaAsm(
		xaR5xJpegPut64(
			xaAsm(
				a6,
				jmp("Lr5j_blk_done"),
				label("Lr5j_ac_fl"),
				call("Lr5j_fl64_sub"),
				jmp("Lr5j_ac_nf"),
				label("Lr5j_zrl_lp"),
				subRi(9, 16),
				movMr(4, 504, 0),
				movRm32(0, 10, 1920),
				movRm32(1, 10, 1924),
			),
			"Lr5j_zr_nf",
			"Lr5j_zr_fl",
		),
		movRm(0, 4, 504),
		cmpRi(9, 16),
		jcc("ae", "Lr5j_zrl_lp"),
		jmp("Lr5j_ac_sym"),
	)
	return a7
}

// Emit flt 15 (fused MCU-row pure-VEX AVX2 FDCT + 16-bit vpmulhuw quant + 64-bit Huffman/Token encoder).
// Modes: 0=Gray8 fast, 1=Y420 fast, 4=Gray8 opt, 5=Y420 opt, 11=Fused RGB24->Y420 fast, 12=Y444 strip, 13=Fused RGB24->Y444, 15=Fused RGB24->Y420 opt!
// local
func xaR5xJpegEncRowOnto(acc any) any {
	a0 := xaR5xSt32s(
		xaAsm(
			acc,
			label("Lr5j_enc_row"),
			push(5),
			push(3),
			push(12),
			push(13),
			push(14),
			push(15),
			subRi(4, 1216),
			movMr(4, 384, 6),
			movMr(4, 392, 2),
			shrRi(11, 8),
			movMr(4, 400, 11),
			movMr(4, 408, 8),
			movMr(4, 416, 9),
			movRr(15, 1),
		),
		0,
		512,
		[]any{
			xaR5xP16(1, 1),
			xaR5xP16(1, -1),
			xaR5xP16(4433, 10703),
			xaR5xP16(-10704, 4433),
			xaR5xP16(-11363, 9633),
			xaR5xP16(-6436, 2260),
			xaR5xP16(9633, 2261),
			xaR5xP16(-11362, 6437),
			xaR5xP16(-6436, -11362),
			xaR5xP16(-2259, 9633),
			xaR5xP16(2260, 6437),
			xaR5xP16(9633, 11363),
			1024,
			16384,
			2,
			0,
			218894094,
			151522058,
			84150022,
			16777986,
			134154239,
			67044351,
			65536,
			458755,
			2031631,
			8323135,
			33489151,
			134153215,
			16843009,
			16843009,
			-2139062144,
			-2139062144,
		},
	)
	a0m := xaAsm(
		xaR5xSt32s(
			xaR5xSt32s(
				xaR5xSt32s(
					xaR5xSt32s(
						xaR5xSt32s(
							xaR5xSt32s(
								xaR5xSt32s(
									xaAsm(a0, movRr(0, 9), andRi(0, 8), cmpRi(0, 0), jcc("e", "Lr5j_nomsk")),
									0,
									1024,
									[]any{151388928, 2155876108, 2155905152, 2155905152},
								),
								0,
								1040,
								[]any{2155905152, 84050048, 2155905152, 2155905152},
							),
							0,
							1056,
							[]any{168231937, 2155905037, 2155905152, 2155905152},
						),
						0,
						1072,
						[]any{2155905152, 100860032, 2155905152, 2155905152},
					),
					0,
					1088,
					[]any{185074946, 2155905038, 2155905152, 2155905152},
				),
				0,
				1104,
				[]any{2155905152, 117703040, 2155905152, 2155905152},
			),
			0,
			1120,
			[]any{1, 2, 1, 2},
		),
		label("Lr5j_nomsk"),
	)
	a0b := xaAsm(
		a0m,
		movRm32(14, 6, 0),
		addRr(14, 6),
		movRm32(0, 6, 4),
		subRi(0, 3072),
		cmpRi(9, 12),
		jcc("e", "Lr5j_rsv"),
		cmpRi(9, 13),
		jcc("e", "Lr5j_rsv"),
		movRr(1, 9),
		andRi(1, 4),
		cmpRi(1, 0),
		jcc("e", "Lr5j_rsv"),
		addRi(0, 1472),
		label("Lr5j_rsv"),
		addRr(0, 6),
		movMr(4, 424, 0),
		movRm(12, 6, 12),
		movRm32(13, 6, 20),
		subRi(13, 64),
		movRm32(0, 6, 28),
		subRi(0, 2048),
		movMr(4, 464, 0),
		movRm32(0, 6, 32),
		subRi(0, 2048),
		movMr(4, 472, 0),
		movRm32(0, 6, 36),
		subRi(0, 2048),
		movMr(4, 480, 0),
		xorRr(0, 0),
		movMr(4, 432, 0),
		label("Lr5j_mcu_lp"),
		movRm(0, 4, 432),
		movRm(1, 4, 408),
		cmpRr(0, 1),
		jcc("ae", "Lr5j_enc_done"),
		movRm(1, 4, 424),
		cmpRr(14, 1),
		jcc("a", "Lr5j_enc_done"),
		movRm(0, 4, 416),
		cmpRi(0, 13),
		jcc("e", "Lr5j_rgb8_l1"),
		cmpRi(0, 12),
		jcc("e", "Lr5j_r16_dn"),
		andRi(0, 8),
		cmpRi(0, 0),
		jcc("ne", "Lr5j_rgb16_l1"),
		label("Lr5j_r16_dn"),
		xorRr(1, 1),
		movMr(4, 440, 1),
		label("Lr5j_blk_lp"),
		movRm(0, 4, 432),
		movRm(1, 4, 400),
		movRm(2, 4, 392),
		movRm(6, 4, 416),
		cmpRi(6, 12),
		jcc("e", "Lr5j_y444_blk"),
		cmpRi(6, 13),
		jcc("e", "Lr5j_y444_blk"),
		andRi(6, 1),
		cmpRi(6, 0),
		jcc("ne", "Lr5j_y420_blk"),
		shlRi(0, 3),
		addRr(2, 0),
		xorRr(6, 6),
		movMr(4, 448, 6),
		movRr(8, 15),
		jmp("Lr5j_blk_go"),
		label("Lr5j_y444_blk"),
		movRm(7, 4, 440),
		movRm(6, 4, 416),
		cmpRi(6, 12),
		jcc("e", "Lr5j_y444_s"),
		movRr(2, 7),
		shlRi(2, 6),
		addRr(2, 4),
		addRi(2, 640),
		movRi(1, 8),
		jmp("Lr5j_y444_q"),
		label("Lr5j_y444_s"),
		shlRi(0, 3),
		addRr(2, 0),
		movRr(6, 1),
		shlRi(6, 3),
		cmpRi(7, 0),
		jcc("e", "Lr5j_y444_q"),
		addRr(2, 6),
		cmpRi(7, 1),
		jcc("e", "Lr5j_y444_q"),
		addRr(2, 6),
		label("Lr5j_y444_q"),
		movMr(4, 448, 7),
		movRr(8, 15),
		cmpRi(7, 0),
		jcc("e", "Lr5j_blk_go"),
		addRi(8, 384),
		jmp("Lr5j_blk_go"),
		label("Lr5j_y420_blk"),
		movRm(6, 4, 416),
		andRi(6, 8),
		cmpRi(6, 0),
		jcc("e", "Lr5j_y420_s"),
		xorRr(0, 0),
		movRi(1, 16),
		movRr(2, 4),
		addRi(2, 640),
		label("Lr5j_y420_s"),
		movRm(7, 4, 440),
		cmpRi(7, 4),
		jcc("ae", "Lr5j_y420_c"),
		shlRi(0, 4),
		addRr(2, 0),
		movRr(6, 7),
		andRi(6, 1),
		shlRi(6, 3),
		addRr(2, 6),
		cmpRi(7, 2),
		jcc("b", "Lr5j_y420_y0"),
		movRr(6, 1),
		shlRi(6, 3),
		addRr(2, 6),
		label("Lr5j_y420_y0"),
		xorRr(6, 6),
		movMr(4, 448, 6),
		movRr(8, 15),
		jmp("Lr5j_blk_go"),
		label("Lr5j_y420_c"),
		shlRi(0, 3),
		addRr(2, 0),
		movRr(6, 1),
		shlRi(6, 4),
		addRr(2, 6),
		cmpRi(7, 4),
		jcc("e", "Lr5j_y420_cb"),
		movRr(6, 1),
		shlRi(6, 2),
		addRr(2, 6),
		label("Lr5j_y420_cb"),
		shrRi(1, 1),
		subRi(7, 3),
		movMr(4, 448, 7),
		movRr(8, 15),
		addRi(8, 384),
		label("Lr5j_blk_go"),
	)
	a0q := xaAsm(
		xaR5xJpegEncFdctQ(a0b),
		movRm(6, 4, 416),
		cmpRi(6, 12),
		jcc("e", "Lr5j_q_fast"),
		cmpRi(6, 13),
		jcc("e", "Lr5j_q_fast"),
		andRi(6, 4),
		cmpRi(6, 0),
		jcc("ne", "Lr5j_tok_blk"),
		label("Lr5j_q_fast"),
	)
	a1 := xaR5xJpegEncTokBlk(xaAsm(xaR5xJpegEncHuffBlk(a0q), jmp("Lr5j_blk_done")))
	return xaR5xRgb8L1Onto(
		xaR5xRgb16L1Onto(
			xaR5xJpegFl64SubOnto(
				xaAsm(
					a1,
					label("Lr5j_blk_done"),
					movRm(6, 4, 416),
					movRi(0, 3),
					cmpRi(6, 12),
					jcc("e", "Lr5j_bd_c"),
					cmpRi(6, 13),
					jcc("e", "Lr5j_bd_c"),
					andRi(6, 1),
					cmpRi(6, 0),
					jcc("e", "Lr5j_mcu_next"),
					movRi(0, 6),
					label("Lr5j_bd_c"),
					movRm(7, 4, 440),
					addRi(7, 1),
					movMr(4, 440, 7),
					cmpRr(7, 0),
					jcc("b", "Lr5j_blk_lp"),
					label("Lr5j_mcu_next"),
					movRm(0, 4, 432),
					addRi(0, 1),
					movMr(4, 432, 0),
					jmp("Lr5j_mcu_lp"),
					label("Lr5j_enc_err"),
					movRm(6, 4, 384),
					movRi(0, 2),
					movMr32(6, 24, 0),
					label("Lr5j_enc_done"),
					addRi(13, 64),
					movRm(6, 4, 416),
					cmpRi(6, 12),
					jcc("e", "Lr5j_enc_dr"),
					cmpRi(6, 13),
					jcc("e", "Lr5j_enc_dr"),
					andRi(6, 4),
					cmpRi(6, 0),
					jcc("ne", "Lr5j_enc_st"),
					label("Lr5j_enc_dr"),
					cmpRi(13, 8),
					jcc("b", "Lr5j_enc_st"),
					subRi(13, 8),
					movRr(6, 12),
					movRr(1, 13),
					shrRcl(6),
					andRi(6, 255),
					movMr8(14, 0, 6),
					addRi(14, 1),
					cmpRi(6, 255),
					jcc("ne", "Lr5j_enc_dnz"),
					xorRr(6, 6),
					movMr8(14, 0, 6),
					addRi(14, 1),
					label("Lr5j_enc_dnz"),
					movRi(11, 1),
					shlRcl(11),
					subRi(11, 1),
					andRr(12, 11),
					jmp("Lr5j_enc_dr"),
					label("Lr5j_enc_st"),
					movRm(6, 4, 384),
					subRr(14, 6),
					movMr32(6, 0, 14),
					movMr(6, 12, 12),
					movMr32(6, 20, 13),
					movRm(0, 4, 464),
					addRi(0, 2048),
					movMr32(6, 28, 0),
					movRm(0, 4, 472),
					addRi(0, 2048),
					movMr32(6, 32, 0),
					movRm(0, 4, 480),
					addRi(0, 2048),
					movMr32(6, 36, 0),
					movRm(0, 4, 432),
					movMr32(6, 56, 0),
					vzeroupper(),
					addRi(4, 1216),
					pop(15),
					pop(14),
					pop(13),
					pop(12),
					pop(3),
					pop(5),
					movRi(0, 1),
					jmp(29),
				),
			),
		),
	)
}

// Emit IN-REGISTER 1D AVX2 IDCT core from 8 xmm inputs (i0..i7) -> packed i16 output rows in xmm0..xmm7 (zero stack!).
// local
func xaR5xIdct1dI16(acc any, p2 any, cbase any, i0 any, i1 any, i2 any, i3 any, i4 any, i5 any, i6 any, i7 any) any {
	shift := func() any { if alTruthy(p2) { return 18 }; return 11 }()
	boff := (cbase + func() any { if alTruthy(p2) { return 52 }; return 48 }())
	a1 := func() any {
		if (i1 == 1) {
			return xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVpair8(
							xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(acc, 12, i3, i1, 15), 13, i7, i5, 15), 14, i2, i6, 15),
							0,
							i0,
							i4,
							15,
						),
						1,
						0,
						1,
						0,
						111,
						1,
						14,
						-1,
					),
					1,
					0,
					1,
					0,
					111,
					2,
					13,
					-1,
				),
				1,
				0,
				1,
				0,
				111,
				3,
				12,
				-1,
			)
		} else {
			return xaR5xVpair8(
				xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(acc, 3, i3, i1, 15), 2, i7, i5, 15), 1, i2, i6, 15),
				0,
				i0,
				i4,
				15,
			)
		}
	}()
	a2 := xaR5xVex(xaR5xVbcastRsp(a1, 4, cbase), 1, 0, 1, 0, 245, 4, 4, -1)
	a3 := xaR5xVex(xaR5xVbcastRsp(a2, 5, (cbase + 4)), 1, 0, 1, 0, 245, 5, 5, -1)
	a4 := xaR5xVex(xaR5xVbcastRsp(a3, 6, (cbase + 8)), 1, 0, 1, 1, 245, 6, 6, -1)
	a5 := xaR5xVex(xaR5xVbcastRsp(a4, 7, (cbase + 12)), 1, 0, 1, 1, 245, 7, 7, -1)
	a6 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a5, 1, 0, 1, 4, 254, 8, 7, -1), 1, 0, 1, 4, 250, 9, 7, -1),
			1,
			0,
			1,
			5,
			254,
			10,
			6,
			-1,
		),
		1,
		0,
		1,
		5,
		250,
		11,
		6,
		-1,
	)
	a7 := xaR5xVdot8Rsp(a6, 4, 2, (cbase + 16), 3, (cbase + 20))
	a8 := xaR5xVdot8Rsp(a7, 5, 2, (cbase + 24), 3, (cbase + 28))
	a9 := xaR5xVdot8Rsp(a8, 6, 2, (cbase + 32), 3, (cbase + 36))
	a10 := xaR5xVdot8Rsp(a9, 7, 2, (cbase + 40), 3, (cbase + 44))
	a11 := xaR5xVbcastRsp(a10, 12, boff)
	a12 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a11, 1, 0, 1, 8, 254, 8, 12, -1), 1, 0, 1, 9, 254, 9, 12, -1),
			1,
			0,
			1,
			10,
			254,
			10,
			12,
			-1,
		),
		1,
		0,
		1,
		11,
		254,
		11,
		12,
		-1,
	)
	a13 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a12, 1, 0, 1, 8, 254, 0, 7, -1), 1, 0, 1, 8, 250, 1, 7, -1),
							1,
							0,
							1,
							10,
							254,
							2,
							6,
							-1,
						),
						1,
						0,
						1,
						10,
						250,
						3,
						6,
						-1,
					),
					1,
					0,
					1,
					0,
					114,
					4,
					0,
					shift,
				),
				1,
				0,
				1,
				1,
				114,
				4,
				1,
				shift,
			),
			1,
			0,
			1,
			2,
			114,
			4,
			2,
			shift,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		shift,
	)
	c0 := xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(a13, 12, 0), 13, 2), 14, 3), 15, 1)
	c1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(c0, 1, 0, 1, 11, 254, 0, 5, -1), 1, 0, 1, 11, 250, 1, 5, -1),
							1,
							0,
							1,
							9,
							254,
							2,
							4,
							-1,
						),
						1,
						0,
						1,
						9,
						250,
						3,
						4,
						-1,
					),
					1,
					0,
					1,
					0,
					114,
					4,
					0,
					shift,
				),
				1,
				0,
				1,
				1,
				114,
				4,
				1,
				shift,
			),
			1,
			0,
			1,
			2,
			114,
			4,
			2,
			shift,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		shift,
	)
	c2 := xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(c1, 5, 1), 4, 3), 3, 2), 2, 0)
	return xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(c2, 1, 0, 0, 0, 111, 0, 12, -1), 1, 0, 0, 0, 111, 1, 13, -1),
			1,
			0,
			0,
			0,
			111,
			6,
			14,
			-1,
		),
		1,
		0,
		0,
		0,
		111,
		7,
		15,
		-1,
	)
}

// Emit +128, vpackuswb, vmovq [base], xmm_src and advance base += st_reg.
// local
func xaR5xIdctStU8(acc any, src any, c128 any, base any, stReg any, advance any) any {
	a0 := xaR5xVmem(
		xaR5xVex(xaR5xVex(acc, 1, 0, 0, src, 253, src, c128, -1), 1, 0, 0, src, 103, src, src, -1),
		1,
		0,
		1,
		214,
		src,
		base,
		0,
	)
	if alTruthy(advance) {
		return xaAsm(a0, addRr(base, stReg))
	} else {
		return a0
	}
}

// Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT directly from xmm0..xmm7!
// local
func xaR5xIdct2dInregRegs(acc any, cbase any, dstReg any, stReg any) any {
	a1 := xaR5xTr8x8Reg(
		xaR5xIdct1dI16(
			xaR5xTr8x8Reg(xaR5xIdct1dI16(acc, nil, cbase, 0, 1, 2, 3, 4, 5, 6, 7)),
			true,
			cbase,
			0,
			2,
			4,
			6,
			8,
			9,
			10,
			11,
		),
	)
	a2 := xaR5xVex(
		xaR5xVex(xaAsm(a1, movRi(0, 8388736)), 1, 0, 0, 0, 110, 12, 0, -1),
		1,
		0,
		0,
		0,
		112,
		12,
		12,
		0,
	)
	return xaR5xIdctStU8(
		xaR5xIdctStU8(
			xaR5xIdctStU8(
				xaR5xIdctStU8(
					xaR5xIdctStU8(
						xaR5xIdctStU8(
							xaR5xIdctStU8(xaR5xIdctStU8(a2, 0, 12, dstReg, stReg, true), 2, 12, dstReg, stReg, true),
							4,
							12,
							dstReg,
							stReg,
							true,
						),
						6,
						12,
						dstReg,
						stReg,
						true,
					),
					8,
					12,
					dstReg,
					stReg,
					true,
				),
				9,
				12,
				dstReg,
				stReg,
				true,
			),
			10,
			12,
			dstReg,
			stReg,
			true,
		),
		11,
		12,
		dstReg,
		stReg,
		nil,
	)
}

// Emit IN-REGISTER 1D AVX2 4x4 scaled IDCT core (exact IJG jidctred): 7 xmm inputs -> 4 packed i16 xmm0..3.
// local
func xaR5xIdct41d(acc any, p2 any, cbase any, i0 any, i1 any, i2 any, i3 any, i5 any, i6 any, i7 any) any {
	sh := func() any { if alTruthy(p2) { return 19 }; return 12 }()
	boff := (cbase + func() any { if alTruthy(p2) { return 24 }; return 20 }())
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(acc, 13, i2, i6, 15), 10, i7, i5, 15), 11, i3, i1, 15),
			2,
			0,
			1,
			0,
			35,
			12,
			i0,
			-1,
		),
		1,
		0,
		1,
		12,
		114,
		6,
		12,
		14,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVbcastRsp(xaR5xVex(xaR5xVbcastRsp(a1, 14, cbase), 1, 0, 1, 13, 245, 13, 14, -1), 14, boff),
					1,
					0,
					1,
					12,
					254,
					8,
					13,
					-1,
				),
				1,
				0,
				1,
				12,
				250,
				9,
				13,
				-1,
			),
			1,
			0,
			1,
			8,
			254,
			8,
			14,
			-1,
		),
		1,
		0,
		1,
		9,
		254,
		9,
		14,
		-1,
	)
	a3 := xaR5xVdot8Rsp(
		xaR5xVdot8Rsp(a2, 12, 10, (cbase + 4), 11, (cbase + 8)),
		13,
		10,
		(cbase + 12),
		11,
		(cbase + 16),
	)
	a4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a3, 1, 0, 1, 8, 254, 0, 13, -1), 1, 0, 1, 9, 254, 1, 12, -1),
							1,
							0,
							1,
							9,
							250,
							2,
							12,
							-1,
						),
						1,
						0,
						1,
						8,
						250,
						3,
						13,
						-1,
					),
					1,
					0,
					1,
					0,
					114,
					4,
					0,
					sh,
				),
				1,
				0,
				1,
				1,
				114,
				4,
				1,
				sh,
			),
			1,
			0,
			1,
			2,
			114,
			4,
			2,
			sh,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		sh,
	)
	return xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(xaR5xPack1I16(a4, 3, 3), 2, 2), 1, 1), 0, 0)
}

// Emit complete IN-REGISTER 2D AVX2 4x4 scaled IDCT: [rsp+0..127] -> 4x4 u8 at [dst + r*stride].
// local
func xaR5xIdct4x4Inreg(acc any, cbase any, dst any, st any) any {
	a0 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVmem(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16),
						1,
						0,
						2,
						111,
						2,
						4,
						32,
					),
					1,
					0,
					2,
					111,
					3,
					4,
					48,
				),
				1,
				0,
				2,
				111,
				5,
				4,
				80,
			),
			1,
			0,
			2,
			111,
			6,
			4,
			96,
		),
		1,
		0,
		2,
		111,
		7,
		4,
		112,
	)
	a1 := xaR5xTr8x8Reg(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xIdct41d(a0, nil, cbase, 0, 1, 2, 3, 5, 6, 7), 1, 0, 0, 4, 239, 4, 4, -1),
					1,
					0,
					0,
					5,
					239,
					5,
					5,
					-1,
				),
				1,
				0,
				0,
				6,
				239,
				6,
				6,
				-1,
			),
			1,
			0,
			0,
			7,
			239,
			7,
			7,
			-1,
		),
	)
	a2 := xaR5xIdct41d(a1, true, cbase, 0, 2, 4, 6, 9, 10, 11)
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaAsm(a2, movRi(0, 8388736)), 1, 0, 0, 0, 110, 12, 0, -1),
						1,
						0,
						0,
						0,
						112,
						12,
						12,
						0,
					),
					1,
					0,
					0,
					0,
					97,
					4,
					1,
					-1,
				),
				1,
				0,
				0,
				2,
				97,
				5,
				3,
				-1,
			),
			1,
			0,
			0,
			4,
			98,
			0,
			5,
			-1,
		),
		1,
		0,
		0,
		4,
		106,
		1,
		5,
		-1,
	)
	a4 := xaR5xVex(
		xaR5xVex(xaR5xVex(a3, 1, 0, 0, 0, 253, 0, 12, -1), 1, 0, 0, 1, 253, 1, 12, -1),
		1,
		0,
		0,
		0,
		103,
		0,
		1,
		-1,
	)
	return xaR5xVmem(
		xaR5xVex(
			xaAsm(
				xaR5xVmem(
					xaR5xVex(
						xaAsm(
							xaR5xVmem(
								xaR5xVex(
									xaAsm(xaR5xVmem(a4, 1, 0, 1, 126, 0, dst, 0), addRr(dst, st)),
									1,
									0,
									0,
									0,
									115,
									3,
									0,
									4,
								),
								1,
								0,
								1,
								126,
								0,
								dst,
								0,
							),
							addRr(dst, st),
						),
						1,
						0,
						0,
						0,
						115,
						3,
						0,
						4,
					),
					1,
					0,
					1,
					126,
					0,
					dst,
					0,
				),
				addRr(dst, st),
			),
			1,
			0,
			0,
			0,
			115,
			3,
			0,
			4,
		),
		1,
		0,
		1,
		126,
		0,
		dst,
		0,
	)
}

// Emit IN-REGISTER 1D AVX2 2x2 scaled IDCT core (exact IJG jidctred): 5 xmm inputs -> 2 packed i16 xmm0..1.
// local
func xaR5xIdct21d(acc any, p2 any, cbase any, i0 any, i1 any, i3 any, i5 any, i7 any) any {
	sh := func() any { if alTruthy(p2) { return 20 }; return 13 }()
	boff := (cbase + func() any { if alTruthy(p2) { return 40 }; return 36 }())
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVbcastRsp(xaR5xVpair8(xaR5xVpair8(acc, 10, i7, i5, 15), 11, i3, i1, 15), 14, boff),
				2,
				0,
				1,
				0,
				35,
				8,
				i0,
				-1,
			),
			1,
			0,
			1,
			8,
			114,
			6,
			8,
			15,
		),
		1,
		0,
		1,
		8,
		254,
		8,
		14,
		-1,
	)
	a2 := xaR5xVdot8Rsp(a1, 12, 10, (cbase + 28), 11, (cbase + 32))
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a2, 1, 0, 1, 8, 254, 0, 12, -1), 1, 0, 1, 8, 250, 1, 12, -1),
			1,
			0,
			1,
			0,
			114,
			4,
			0,
			sh,
		),
		1,
		0,
		1,
		1,
		114,
		4,
		1,
		sh,
	)
	return xaR5xPack1I16(xaR5xPack1I16(a3, 1, 1), 0, 0)
}

// Emit complete IN-REGISTER 2D AVX2 2x2 scaled IDCT: [rsp+0,16,48,80,112] -> 2x2 u8 at [dst + r*stride].
// local
func xaR5xIdct2x2Inreg(acc any, cbase any, dst any, st any) any {
	a0 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVmem(
				xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16),
				1,
				0,
				2,
				111,
				3,
				4,
				48,
			),
			1,
			0,
			2,
			111,
			5,
			4,
			80,
		),
		1,
		0,
		2,
		111,
		7,
		4,
		112,
	)
	a1 := xaR5xIdct21d(a0, nil, cbase, 0, 1, 3, 5, 7)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(a1, 1, 0, 0, 0, 97, 2, 1, -1), 1, 0, 0, 0, 105, 4, 1, -1),
						1,
						0,
						0,
						0,
						111,
						0,
						2,
						-1,
					),
					1,
					0,
					0,
					1,
					115,
					3,
					2,
					4,
				),
				1,
				0,
				0,
				3,
				115,
				3,
				2,
				12,
			),
			1,
			0,
			0,
			5,
			115,
			3,
			4,
			4,
		),
		1,
		0,
		0,
		7,
		115,
		3,
		4,
		12,
	)
	a3 := xaR5xIdct21d(a2, true, cbase, 0, 1, 3, 5, 7)
	a4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaAsm(a3, movRi(0, 8388736)), 1, 0, 0, 0, 110, 12, 0, -1),
						1,
						0,
						0,
						0,
						112,
						12,
						12,
						0,
					),
					1,
					0,
					0,
					0,
					97,
					0,
					1,
					-1,
				),
				1,
				0,
				0,
				0,
				253,
				0,
				12,
				-1,
			),
			1,
			0,
			0,
			0,
			103,
			0,
			0,
			-1,
		),
		1,
		0,
		0,
		0,
		126,
		0,
		0,
		-1,
	)
	return xaR5xSt16(xaAsm(xaR5xSt16(a4, dst, 0, 0), addRr(dst, st), shrRi(0, 16)), dst, 0, 0)
}

// Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT loading [rsp+0..127] -> xmm0..xmm7!
// local
func xaR5xIdct2dInreg(acc any, cbase any, dstReg any, stReg any) any {
	a0 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVmem(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVmem(
							xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16),
							1,
							0,
							2,
							111,
							2,
							4,
							32,
						),
						1,
						0,
						2,
						111,
						3,
						4,
						48,
					),
					1,
					0,
					2,
					111,
					4,
					4,
					64,
				),
				1,
				0,
				2,
				111,
				5,
				4,
				80,
			),
			1,
			0,
			2,
			111,
			6,
			4,
			96,
		),
		1,
		0,
		2,
		111,
		7,
		4,
		112,
	)
	return xaR5xIdct2dInregRegs(a0, cbase, dstReg, stReg)
}

// Emit pure-VEX 8-column AVX2 IDCT 1D core (NO vzeroupper; caller executes vzeroupper once at end of block/row).
// local
func xaR5xIdct8colAvxNovzu(acc any, inOff any, outOff any, bias any, shift any) any {
	a0 := xaR5xVmem(
		xaR5xVmem(
			xaR5xVmem(
				xaR5xVmem(
					xaR5xVmem(
						xaR5xVmem(
							xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, 4, inOff), 1, 0, 2, 111, 4, 4, (inOff + 64)),
							1,
							0,
							2,
							111,
							1,
							4,
							(inOff + 32),
						),
						1,
						0,
						2,
						111,
						5,
						4,
						(inOff + 96),
					),
					1,
					0,
					2,
					111,
					2,
					4,
					(inOff + 112),
				),
				1,
				0,
				2,
				111,
				6,
				4,
				(inOff + 80),
			),
			1,
			0,
			2,
			111,
			3,
			4,
			(inOff + 48),
		),
		1,
		0,
		2,
		111,
		7,
		4,
		(inOff + 16),
	)
	a1 := xaR5xVpair8(
		xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a0, 0, 0, 4, 15), 1, 1, 5, 15), 2, 2, 6, 15),
		3,
		3,
		7,
		15,
	)
	a2 := xaR5xVex(xaR5xVsplat32(a1, 4, 0, xaR5xP16(8192, 8192)), 1, 0, 1, 0, 245, 4, 4, -1)
	a3 := xaR5xVex(xaR5xVsplat32(a2, 5, 0, xaR5xP16(8192, -8192)), 1, 0, 1, 0, 245, 5, 5, -1)
	a4 := xaR5xVex(xaR5xVsplat32(a3, 6, 0, xaR5xP16(4433, -10704)), 1, 0, 1, 1, 245, 6, 6, -1)
	a5 := xaR5xVex(xaR5xVsplat32(a4, 7, 0, xaR5xP16(10703, 4433)), 1, 0, 1, 1, 245, 7, 7, -1)
	a6 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a5, 1, 0, 1, 4, 254, 8, 7, -1), 1, 0, 1, 4, 250, 9, 7, -1),
			1,
			0,
			1,
			5,
			254,
			10,
			6,
			-1,
		),
		1,
		0,
		1,
		5,
		250,
		11,
		6,
		-1,
	)
	a7 := xaR5xVdot8(a6, 4, 2, xaR5xP16(-11363, 9633), 3, xaR5xP16(-6436, 2260))
	a8 := xaR5xVdot8(a7, 5, 2, xaR5xP16(9633, 2261), 3, xaR5xP16(-11362, 6437))
	a9 := xaR5xVdot8(a8, 6, 2, xaR5xP16(-6436, -11362), 3, xaR5xP16(-2259, 9633))
	a10 := xaR5xVdot8(a9, 7, 2, xaR5xP16(2260, 6437), 3, xaR5xP16(9633, 11363))
	a11 := xaR5xVsplat32(a10, 12, 0, bias)
	a12 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a11, 1, 0, 1, 8, 254, 8, 12, -1), 1, 0, 1, 9, 254, 9, 12, -1),
			1,
			0,
			1,
			10,
			254,
			10,
			12,
			-1,
		),
		1,
		0,
		1,
		11,
		254,
		11,
		12,
		-1,
	)
	a13 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a12, 1, 0, 1, 8, 254, 0, 7, -1), 1, 0, 1, 8, 250, 1, 7, -1),
							1,
							0,
							1,
							10,
							254,
							2,
							6,
							-1,
						),
						1,
						0,
						1,
						10,
						250,
						3,
						6,
						-1,
					),
					1,
					0,
					1,
					0,
					114,
					4,
					0,
					shift,
				),
				1,
				0,
				1,
				1,
				114,
				4,
				1,
				shift,
			),
			1,
			0,
			1,
			2,
			114,
			4,
			2,
			shift,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		shift,
	)
	a14 := xaAsm(
		a13,
		vmovdquMy(4, outOff, 0),
		vmovdquMy(4, (outOff + 224), 1),
		vmovdquMy(4, (outOff + 32), 2),
		vmovdquMy(4, (outOff + 192), 3),
	)
	a15 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a14, 1, 0, 1, 11, 254, 0, 5, -1), 1, 0, 1, 11, 250, 1, 5, -1),
							1,
							0,
							1,
							9,
							254,
							2,
							4,
							-1,
						),
						1,
						0,
						1,
						9,
						250,
						3,
						4,
						-1,
					),
					1,
					0,
					1,
					0,
					114,
					4,
					0,
					shift,
				),
				1,
				0,
				1,
				1,
				114,
				4,
				1,
				shift,
			),
			1,
			0,
			1,
			2,
			114,
			4,
			2,
			shift,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		shift,
	)
	return xaAsm(
		a15,
		vmovdquMy(4, (outOff + 64), 0),
		vmovdquMy(4, (outOff + 160), 1),
		vmovdquMy(4, (outOff + 96), 2),
		vmovdquMy(4, (outOff + 128), 3),
	)
}

// Emit inline MSB-aligned SWAR big-endian 32-bit JPEG refill into (r12=bb_msb, r13=bc) from rbx=src_ptr (rbp=src_safe_end).
// Invariant: valid r13 bits occupy bits [64-r13 .. 63] of r12; bits [0 .. 63-r13] are ALWAYS 0!
// local
func xaR5xJdecRefill(acc any, lblOk any, lblSlow any, lblSlp any, lblSff any, lblSdone any) any {
	return xaAsm(
		acc,
		cmpRi(13, 29),
		jcc("ae", lblOk),
		cmpRr(3, 5),
		jcc("a", lblSlow),
		movRm32(0, 3, 0),
		bswap32(0),
		movRr(6, 0),
		movRi(11, -1),
		shlRi(11, 32),
		shrRi(11, 32),
		xorRr(6, 11),
		subRi(6, 16843009),
		andRr(6, 0),
		andRi(6, -2139062144),
		cmpRi(6, 0),
		jcc("ne", lblSlow),
		movRi(1, 32),
		subRr(1, 13),
		shlRcl(0),
		orRr(12, 0),
		addRi(13, 32),
		addRi(3, 4),
		jmp(lblOk),
		label(lblSlow),
		movRm(2, 4, 424),
		label(lblSlp),
		cmpRi(13, 52),
		jcc("a", lblSdone),
		cmpRr(3, 2),
		jcc("ae", lblSdone),
		movzxRm8(0, 3, 0),
		addRi(3, 1),
		cmpRi(0, 255),
		jcc("ne", lblSff),
		cmpRr(3, 2),
		jcc("ae", alCat(lblSdone, "_b")),
		movzxRm8(6, 3, 0),
		cmpRi(6, 0),
		jcc("ne", alCat(lblSdone, "_b")),
		addRi(3, 1),
		label(lblSff),
		movRi(1, 56),
		subRr(1, 13),
		shlRcl(0),
		orRr(12, 0),
		addRi(13, 8),
		jmp(lblSlp),
		label(alCat(lblSdone, "_b")),
		subRi(3, 1),
		label(lblSdone),
		label(lblOk),
	)
}

// Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned r12 (zero mask shift!).
// local
func xaR5xJdecSlow(acc any, tblOff any, lblLp any, lblNxt any, lblGot any) any {
	a0 := xaR5xJdecRefill(
		acc,
		alCat(lblLp, "_rok"),
		alCat(lblLp, "_rsl"),
		alCat(lblLp, "_rlp"),
		alCat(lblLp, "_rff"),
		alCat(lblLp, "_rdn"),
	)
	return xaAsm(
		a0,
		movRm(11, 4, 560),
		addRi(11, tblOff),
		movRi(6, 1),
		label(lblLp),
		cmpRi(6, 16),
		jcc("a", "Lr5j_dec_rb"),
		cmpRr(6, 13),
		jcc("a", "Lr5j_dec_rb"),
		movRr(2, 6),
		subRi(2, 1),
		shlRi(2, 2),
		addRr(2, 11),
		movRm32(9, 2, 0),
		movsxRr(32, 9, 9),
		movRi(1, 64),
		subRr(1, 6),
		movRr(0, 12),
		shrRcl(0),
		cmpRr(0, 9),
		jcc("ge", lblNxt),
		movRr(1, 6),
		shlRcl(12),
		subRr(13, 6),
		movRm32(9, 2, 64),
		movsxRr(32, 9, 9),
		addRr(0, 9),
		cmpRi(0, 0),
		jcc("l", "Lr5j_dec_rb"),
		cmpRi(0, 255),
		jcc("a", "Lr5j_dec_rb"),
		addRr(0, 11),
		movzxRm8(0, 0, 128),
		jmp(lblGot),
		label(lblNxt),
		addRi(6, 1),
		jmp(lblLp),
	)
}

// Emit Baseline JPEG DC + AC Huffman decode from MSB-aligned r12 (2-instr shr-54 peek, ~r12 sign-extend, 1-load qzz!).
// local
func xaR5xJdecBlkHuff(acc any) any {
	a0 := xaAsm(acc, xorRr(14, 14), movRm(6, 4, 368), cmpRi(6, 1), jcc("e", "Lr5j_hz_sk"))
	a0z := xaAsm(
		xaR5xVex(a0, 1, 0, 1, 0, 239, 0, 0, -1),
		vmovdquMy(4, 0, 0),
		vmovdquMy(4, 32, 0),
		vmovdquMy(4, 64, 0),
		vmovdquMy(4, 96, 0),
		label("Lr5j_hz_sk"),
	)
	a1 := xaR5xJdecRefill(a0z, "Lr5j_dr_ok", "Lr5j_dr_sl", "Lr5j_dr_lp", "Lr5j_dr_ff", "Lr5j_dr_dn")
	a2 := xaAsm(
		a1,
		cmpRi(13, 10),
		jcc("b", "Lr5j_dc_slow"),
		movRr(0, 12),
		shrRi(0, 54),
		movRm(11, 4, 552),
		shlRi(0, 2),
		addRr(11, 0),
		movRm32(0, 11, 0),
		cmpRi(0, 0),
		jcc("e", "Lr5j_dc_slow"),
		movRr(1, 0),
		andRi(1, 31),
		cmpRr(1, 13),
		jcc("a", "Lr5j_dec_rb"),
		shlRcl(12),
		subRr(13, 1),
		movRr(6, 0),
		andRi(6, 32),
		cmpRi(6, 0),
		jcc("e", "Lr5j_dc_unf"),
		shrRi(0, 10),
		subRi(0, 2048),
		jmp("Lr5j_dc_have"),
		label("Lr5j_dc_slow"),
	)
	a2s := xaR5xJdecSlow(a2, 0, "Lr5j_dcs_lp", "Lr5j_dcs_nx", "Lr5j_dc_sym")
	a2u := xaAsm(
		a2s,
		label("Lr5j_dc_unf"),
		shrRi(0, 6),
		label("Lr5j_dc_sym"),
		cmpRi(0, 11),
		jcc("a", "Lr5j_dec_rb"),
		cmpRi(0, 0),
		jcc("e", "Lr5j_dc_have"),
		movRr(9, 0),
	)
	a3 := xaR5xJdecRefill(a2u, "Lr5j_d2_ok", "Lr5j_d2_sl", "Lr5j_d2_lp", "Lr5j_d2_ff", "Lr5j_d2_dn")
	a4 := xaAsm(
		a3,
		cmpRr(9, 13),
		jcc("a", "Lr5j_dec_rb"),
		movRi(1, 64),
		subRr(1, 9),
		movRr(0, 12),
		shrRcl(0),
		movRr(2, 12),
		xorRi(2, -1),
		shrRcl(2),
		negR(2),
		cmpRi(12, 0),
		cmovcc("ge", 0, 2),
		movRr(1, 9),
		shlRcl(12),
		subRr(13, 9),
		label("Lr5j_dc_have"),
		movRm(7, 4, 520),
		movRr(11, 7),
		shlRi(11, 3),
		addRr(11, 4),
		movRm(2, 11, 496),
		addRr(0, 2),
		movMr(11, 496, 0),
		movRm(11, 4, 544),
	)
	a5 := xaAsm(
		xaR5xRaw(a4, []any{73, 15, 191, 83, 2}),
		imulRr(0, 2),
		movMr(4, 568, 0),
		movMr16(4, 0, 0),
		movRr(7, 11),
		movRi(8, 1),
		movRm(10, 4, 552),
		addRi(10, 4096),
		label("Lr5j_da_lp"),
		cmpRi(8, 64),
		jcc("ae", "Lr5j_da_end"),
	)
	a6 := xaR5xJdecRefill(a5, "Lr5j_a1_ok", "Lr5j_a1_sl", "Lr5j_a1_lp", "Lr5j_a1_ff", "Lr5j_a1_dn")
	a7 := xaAsm(
		a6,
		cmpRi(13, 10),
		jcc("b", "Lr5j_da_slow"),
		movRr(0, 12),
		shrRi(0, 54),
		shlRi(0, 2),
		addRr(0, 10),
		movRm32(0, 0, 0),
		cmpRi(0, 0),
		jcc("e", "Lr5j_da_slow"),
		movRr(1, 0),
		andRi(1, 31),
		cmpRr(1, 13),
		jcc("a", "Lr5j_dec_rb"),
		shlRcl(12),
		subRr(13, 1),
		movRr(6, 0),
		andRi(6, 32),
		cmpRi(6, 0),
		jcc("e", "Lr5j_da_unf"),
		movRr(6, 0),
		shrRi(6, 6),
		andRi(6, 15),
		addRr(8, 6),
		cmpRi(8, 64),
		jcc("ae", "Lr5j_dec_rb"),
		shrRi(0, 10),
		subRi(0, 2048),
		jmp("Lr5j_da_st"),
		label("Lr5j_da_slow"),
	)
	a7s := xaR5xJdecSlow(a7, 512, "Lr5j_acs_lp", "Lr5j_acs_nx", "Lr5j_da_sym")
	a7u := xaAsm(
		a7s,
		label("Lr5j_da_unf"),
		shrRi(0, 6),
		label("Lr5j_da_sym"),
		cmpRi(0, 0),
		jcc("e", "Lr5j_da_end"),
		cmpRi(0, 240),
		jcc("ne", "Lr5j_da_rs"),
		addRi(8, 16),
		cmpRi(8, 64),
		jcc("a", "Lr5j_dec_rb"),
		jcc("e", "Lr5j_da_end"),
		jmp("Lr5j_da_lp"),
		label("Lr5j_da_rs"),
		movRr(9, 0),
		andRi(9, 15),
		cmpRi(9, 0),
		jcc("e", "Lr5j_dec_rb"),
		cmpRi(9, 11),
		jcc("a", "Lr5j_dec_rb"),
		shrRi(0, 4),
		addRr(8, 0),
		cmpRi(8, 64),
		jcc("ae", "Lr5j_dec_rb"),
	)
	a8 := xaR5xJdecRefill(a7u, "Lr5j_a2_ok", "Lr5j_a2_sl", "Lr5j_a2_lp", "Lr5j_a2_ff", "Lr5j_a2_dn")
	a9 := xaAsm(
		a8,
		cmpRr(9, 13),
		jcc("a", "Lr5j_dec_rb"),
		movRi(1, 64),
		subRr(1, 9),
		movRr(0, 12),
		shrRcl(0),
		movRr(2, 12),
		xorRi(2, -1),
		shrRcl(2),
		negR(2),
		cmpRi(12, 0),
		cmovcc("ge", 0, 2),
		movRr(1, 9),
		shlRcl(12),
		subRr(13, 9),
		label("Lr5j_da_st"),
		movRm(6, 4, 368),
		cmpRi(6, 1),
		jcc("e", "Lr5j_da_sk1"),
		movRr(11, 8),
		shlRi(11, 2),
		addRr(11, 7),
		movRm32(2, 11, 0),
		movRr(6, 2),
		andRi(6, 65535),
		movsxRr(32, 2, 2),
		sarRi(2, 16),
		imulRr(0, 2),
		movRr(11, 0),
		addRi(11, 1024),
		cmpRi(11, 2047),
		jcc("a", "Lr5j_dec_rb"),
		addRr(6, 4),
		movMr16(6, 0, 0),
		movRi(14, 1),
		label("Lr5j_da_sk1"),
		addRi(8, 1),
		jmp("Lr5j_da_lp"),
		label("Lr5j_da_end"),
	)
	return a9
}

// Helper: emit block address & table selection for flt=16 modes 0..3 (4:2:0 1/1..1/8), 4 (4:4:4), 5 (4:2:2), 6 (Gray).
// local
func xaR5xJdecBlkAddr(acc any) any {
	return xaAsm(
		acc,
		label("Lr5j_db_lp"),
		movRm(0, 4, 432),
		movRm(11, 4, 400),
		movRm(6, 4, 384),
		movRm(7, 4, 440),
		movRm(9, 4, 376),
		cmpRi(9, 4),
		jcc("ae", "Lr5j_db_ext"),
		cmpRi(7, 4),
		jcc("ae", "Lr5j_db_c"),
		movRi(1, 4),
		subRr(1, 9),
		shlRcl(0),
		addRr(6, 0),
		subRi(1, 1),
		movRi(2, 1),
		shlRcl(2),
		movMr(4, 368, 2),
		movRr(2, 7),
		andRi(2, 1),
		shlRcl(2),
		addRr(6, 2),
		cmpRi(7, 2),
		jcc("b", "Lr5j_db_y0"),
		movRr(2, 11),
		shlRcl(2),
		addRr(6, 2),
		label("Lr5j_db_y0"),
		movMr(4, 528, 6),
		movMr(4, 536, 11),
		xorRr(2, 2),
		movMr(4, 520, 2),
		movRr(2, 15),
		addRi(2, 16384),
		movMr(4, 544, 2),
		movMr(4, 552, 15),
		movRr(2, 15),
		addRi(2, 16896),
		movMr(4, 560, 2),
		jmp("Lr5j_db_go"),
		label("Lr5j_db_ext"),
		movRi(2, 8),
		movMr(4, 368, 2),
		cmpRi(9, 5),
		jcc("e", "Lr5j_db_m5"),
		shlRi(0, 3),
		addRr(6, 0),
		cmpRi(7, 0),
		jcc("e", "Lr5j_db_y0"),
		movRr(2, 11),
		shlRi(2, 3),
		addRr(6, 2),
		cmpRi(7, 1),
		jcc("e", "Lr5j_db_m41"),
		addRr(6, 11),
		label("Lr5j_db_m41"),
		shlRi(11, 1),
		addRi(7, 3),
		jmp("Lr5j_db_c2"),
		label("Lr5j_db_m5"),
		cmpRi(7, 2),
		jcc("ae", "Lr5j_db_m5c"),
		shlRi(0, 4),
		addRr(6, 0),
		movRr(2, 7),
		shlRi(2, 3),
		addRr(6, 2),
		jmp("Lr5j_db_y0"),
		label("Lr5j_db_m5c"),
		shlRi(0, 3),
		addRr(6, 0),
		movRr(2, 11),
		shlRi(2, 3),
		addRr(6, 2),
		cmpRi(7, 2),
		jcc("e", "Lr5j_db_m51"),
		movRr(2, 11),
		shlRi(2, 2),
		addRr(6, 2),
		label("Lr5j_db_m51"),
		shrRi(11, 1),
		addRi(7, 2),
		jmp("Lr5j_db_c2"),
		label("Lr5j_db_c"),
		cmpRi(9, 0),
		jcc("ne", "Lr5j_db_cs"),
		shlRi(0, 3),
		addRr(6, 0),
		movRr(2, 11),
		shlRi(2, 4),
		addRr(6, 2),
		cmpRi(7, 4),
		jcc("e", "Lr5j_db_cb"),
		movRr(2, 11),
		shlRi(2, 2),
		addRr(6, 2),
		label("Lr5j_db_cb"),
		shrRi(11, 1),
		movRi(2, 8),
		movMr(4, 368, 2),
		jmp("Lr5j_db_c2"),
		label("Lr5j_db_cs"),
		movRi(1, 4),
		subRr(1, 9),
		shlRcl(0),
		addRr(6, 0),
		movRr(2, 11),
		shlRcl(2),
		addRr(6, 2),
		cmpRi(7, 4),
		jcc("e", "Lr5j_db_cs1"),
		addRr(6, 11),
		label("Lr5j_db_cs1"),
		movRi(2, 1),
		shlRcl(2),
		movMr(4, 368, 2),
		shlRi(11, 1),
		label("Lr5j_db_c2"),
		movMr(4, 528, 6),
		movMr(4, 536, 11),
		subRi(7, 3),
		movMr(4, 520, 7),
		movRr(2, 15),
		addRi(2, 16640),
		movMr(4, 544, 2),
		movRr(2, 15),
		addRi(2, 8192),
		movMr(4, 552, 2),
		movRr(2, 15),
		addRi(2, 17920),
		movMr(4, 560, 2),
		label("Lr5j_db_go"),
	)
}

// Emit flt 15 mode=2 (Baseline JPEG MCU-row decoder: modes 0..3=4:2:0, 4=4:4:4, 5=4:2:2, 6=Gray).
// local
func xaR5xJpegDecRowOnto(acc any) any {
	a0 := xaR5xSt32s(
		xaR5xSt32s(
			xaAsm(
				acc,
				label("Lr5j_dec_row"),
				push(5),
				push(3),
				push(12),
				push(13),
				push(14),
				push(15),
				subRi(4, 640),
				movMr(4, 384, 6),
				movMr(4, 392, 2),
				movRr(15, 1),
			),
			0,
			576,
			[]any{
				xaR5xP16(8192, 8192),
				xaR5xP16(8192, -8192),
				xaR5xP16(4433, -10704),
				xaR5xP16(10703, 4433),
				xaR5xP16(-11363, 9633),
				xaR5xP16(-6436, 2260),
				xaR5xP16(9633, 2261),
				xaR5xP16(-11362, 6437),
				xaR5xP16(-6436, -11362),
				xaR5xP16(-2259, 9633),
				xaR5xP16(2260, 6437),
				xaR5xP16(9633, 11363),
				1024,
				131072,
			},
		),
		0,
		256,
		[]any{
			xaR5xP16(15137, -6270),
			xaR5xP16(-1730, 11893),
			xaR5xP16(-17799, 8697),
			xaR5xP16(-4176, -4926),
			xaR5xP16(7373, 20995),
			2048,
			262144,
			xaR5xP16(-5906, 6967),
			xaR5xP16(-10426, 29692),
			4096,
			524288,
		},
	)
	a0b := xaR5xJdecBlkAddr(
		xaAsm(
			a0,
			movRr(0, 11),
			shrRi(0, 4),
			andRi(0, 15),
			movMr(4, 376, 0),
			movRr(0, 11),
			shrRi(0, 8),
			andRi(0, 16777215),
			movMr(4, 400, 0),
			movRr(0, 11),
			shrRi(0, 32),
			movMr(4, 408, 0),
			addRr(8, 6),
			movMr(4, 416, 8),
			movRm(3, 8, 0),
			addRr(3, 2),
			movRm(12, 8, 8),
			movRm(13, 8, 16),
			cmpRi(13, 0),
			jcc("ne", "Lr5j_in_sh"),
			xorRr(12, 12),
			jmp("Lr5j_in_dn"),
			label("Lr5j_in_sh"),
			movRi(1, 64),
			subRr(1, 13),
			shlRcl(12),
			label("Lr5j_in_dn"),
			movRm(0, 8, 24),
			movMr(4, 496, 0),
			movRm(0, 8, 32),
			movMr(4, 504, 0),
			movRm(0, 8, 40),
			movMr(4, 512, 0),
			movRm(0, 8, 56),
			addRr(0, 2),
			movMr(4, 424, 0),
			movRr(5, 0),
			subRi(5, 4),
			xorRr(0, 0),
			movMr(4, 432, 0),
			label("Lr5j_dm_lp"),
			movRm(0, 4, 432),
			movRm(1, 4, 408),
			cmpRr(0, 1),
			jcc("ae", "Lr5j_dec_ok"),
			movMr(4, 448, 3),
			movMr(4, 456, 12),
			movMr(4, 464, 13),
			movRm(0, 4, 496),
			movMr(4, 472, 0),
			movRm(0, 4, 504),
			movMr(4, 480, 0),
			movRm(0, 4, 512),
			movMr(4, 488, 0),
			xorRr(0, 0),
			movMr(4, 440, 0),
		),
	)
	a1 := xaR5xJdecBlkHuff(a0b)
	a2 := xaAsm(
		a1,
		cmpRi(14, 0),
		jcc("ne", "Lr5j_di_full"),
		movRm(0, 4, 568),
		addRi(0, 4),
		sarRi(0, 3),
		addRi(0, 128),
		xorRr(2, 2),
		cmpRi(0, 0),
		cmovcc("l", 0, 2),
		movRi(2, 255),
		cmpRi(0, 255),
		cmovcc("g", 0, 2),
		movRm(7, 4, 528),
		movRm(6, 4, 536),
		movRm(9, 4, 368),
		cmpRi(9, 1),
		jcc("ne", "Lr5j_di_dc2"),
		movMr8(7, 0, 0),
		jmp("Lr5j_db_next"),
		label("Lr5j_di_dc2"),
		movRr(1, 0),
		shlRi(1, 8),
		orRr(0, 1),
		cmpRi(9, 2),
		jcc("ne", "Lr5j_di_dc4"),
		movMr16(7, 0, 0),
		addRr(7, 6),
		movMr16(7, 0, 0),
		jmp("Lr5j_db_next"),
		label("Lr5j_di_dc4"),
		movRr(1, 0),
		shlRi(1, 16),
		orRr(0, 1),
		cmpRi(9, 4),
		jcc("ne", "Lr5j_di_dc8"),
		movMr32(7, 0, 0),
		addRr(7, 6),
		movMr32(7, 0, 0),
		addRr(7, 6),
		movMr32(7, 0, 0),
		addRr(7, 6),
		movMr32(7, 0, 0),
		jmp("Lr5j_db_next"),
		label("Lr5j_di_dc8"),
		movRr(1, 0),
		shlRi(1, 32),
		orRr(0, 1),
		label("Lr5j_di_dclp"),
		movMr(7, 0, 0),
		addRr(7, 6),
		subRi(9, 1),
		jcc("ne", "Lr5j_di_dclp"),
		jmp("Lr5j_db_next"),
		label("Lr5j_di_full"),
		movRm(0, 4, 568),
		cmpRi(0, -1024),
		jcc("l", "Lr5j_dec_rb"),
		cmpRi(0, 1023),
		jcc("g", "Lr5j_dec_rb"),
		movRm(7, 4, 528),
		movRm(6, 4, 536),
		movRm(9, 4, 368),
		cmpRi(9, 4),
		jcc("e", "Lr5j_di_4x4"),
		cmpRi(9, 2),
		jcc("e", "Lr5j_di_2x2"),
	)
	a3 := xaR5xIdct2x2Inreg(
		xaAsm(
			xaR5xIdct4x4Inreg(
				xaAsm(xaR5xIdct2dInreg(a2, 576, 7, 6), jmp("Lr5j_db_next"), label("Lr5j_di_4x4")),
				256,
				7,
				6,
			),
			jmp("Lr5j_db_next"),
			label("Lr5j_di_2x2"),
		),
		256,
		7,
		6,
	)
	a5 := xaAsm(
		a3,
		label("Lr5j_db_next"),
		movRm(9, 4, 376),
		movRi(0, 6),
		cmpRi(9, 4),
		jcc("b", "Lr5j_db_n2"),
		movRi(0, 3),
		cmpRi(9, 5),
		jcc("ne", "Lr5j_db_n1"),
		movRi(0, 4),
		jmp("Lr5j_db_n2"),
		label("Lr5j_db_n1"),
		cmpRi(9, 6),
		jcc("ne", "Lr5j_db_n2"),
		movRi(0, 1),
		label("Lr5j_db_n2"),
		movRm(7, 4, 440),
		addRi(7, 1),
		movMr(4, 440, 7),
		cmpRr(7, 0),
		jcc("b", "Lr5j_db_lp"),
		movRm(0, 4, 432),
		addRi(0, 1),
		movMr(4, 432, 0),
		jmp("Lr5j_dm_lp"),
		label("Lr5j_dec_rb"),
		movRm(3, 4, 448),
		movRm(12, 4, 456),
		movRm(13, 4, 464),
		movRm(0, 4, 472),
		movMr(4, 496, 0),
		movRm(0, 4, 480),
		movMr(4, 504, 0),
		movRm(0, 4, 488),
		movMr(4, 512, 0),
		movRi(7, 1),
		jmp("Lr5j_dec_fin"),
		label("Lr5j_dec_ok"),
		xorRr(7, 7),
		label("Lr5j_dec_fin"),
		cmpRi(13, 0),
		jcc("ne", "Lr5j_ou_sh"),
		xorRr(12, 12),
		jmp("Lr5j_ou_dn"),
		label("Lr5j_ou_sh"),
		movRi(1, 64),
		subRr(1, 13),
		shrRcl(12),
		label("Lr5j_ou_dn"),
		movRm(8, 4, 416),
		movRm(2, 4, 392),
		subRr(3, 2),
		movMr(8, 0, 3),
		movMr(8, 8, 12),
		movMr(8, 16, 13),
		movRm(0, 4, 496),
		movMr(8, 24, 0),
		movRm(0, 4, 504),
		movMr(8, 32, 0),
		movRm(0, 4, 512),
		movMr(8, 40, 0),
		movRm(0, 4, 432),
		movMr(8, 48, 0),
		movMr(8, 56, 7),
		vzeroupper(),
		addRi(4, 640),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		pop(5),
		movRi(0, 1),
		jmp(29),
	)
	return a5
}

// Emit 15-diagonal pure-VEX in-register 8x8 i16 INVERSE Zigzag: loads dq_zz[0..63] from [rsp+base .. base+127]
// (requires 16B readable padding before base and after base+127) -> natural 8x8 rows in xmm0..xmm7!
// Zero scalar scatter loop, zero [rsp+0..127] writes, zero store-forwarding stall!
// local
func xaR5xIzz16Load(acc any, base any, revOff any) any {
	a0 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(acc, 1, 0, 2, 111, 0, 4, base), 1, 0, 2, 111, 8, 4, (base + 70)),
		3,
		0,
		0,
		0,
		15,
		0,
		8,
		2,
	)
	a1 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a0, 1, 0, 2, 111, 1, 4, (base + 86)), 1, 0, 2, 111, 8, 4, (base - 10)),
		3,
		0,
		0,
		1,
		15,
		1,
		8,
		12,
	)
	a2 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a1, 1, 0, 2, 111, 2, 4, (base + 6)), 1, 0, 2, 111, 8, 4, (base + 92)),
		3,
		0,
		0,
		2,
		15,
		2,
		8,
		6,
	)
	a3 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a2, 1, 0, 2, 111, 3, 4, (base + 108)), 1, 0, 2, 111, 8, 4, (base + 4)),
		3,
		0,
		0,
		3,
		15,
		3,
		8,
		8,
	)
	a4 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a3, 1, 0, 2, 111, 4, 4, (base + 20)), 1, 0, 2, 111, 8, 4, (base + 106)),
		3,
		0,
		0,
		4,
		15,
		4,
		8,
		10,
	)
	a5 := xaR5xVex(
		xaR5xVmem(xaR5xVmem(a4, 1, 0, 2, 111, 5, 4, (base + 122)), 1, 0, 2, 111, 8, 4, (base + 26)),
		3,
		0,
		0,
		5,
		15,
		5,
		8,
		4,
	)
	a6 := xaR5xVmem(
		xaR5xVex(
			xaR5xVmem(xaR5xVmem(a5, 1, 0, 2, 111, 6, 4, (base + 42)), 1, 0, 2, 111, 8, 4, (base + 112)),
			3,
			0,
			0,
			6,
			15,
			6,
			8,
			14,
		),
		1,
		0,
		2,
		111,
		7,
		4,
		(base + 56),
	)
	a7 := xaR5xTr8x8Reg(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVmem(a6, 1, 0, 2, 111, 15, 4, revOff), 2, 0, 0, 0, 0, 0, 15, -1),
					2,
					0,
					0,
					2,
					0,
					2,
					15,
					-1,
				),
				2,
				0,
				0,
				4,
				0,
				4,
				15,
				-1,
			),
			2,
			0,
			0,
			6,
			0,
			6,
			15,
			-1,
		),
	)
	return xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(a7, 3, 0, 0, 2, 15, 1, 2, 2), 3, 0, 0, 4, 15, 2, 4, 4),
						3,
						0,
						0,
						6,
						15,
						3,
						6,
						6,
					),
					3,
					0,
					0,
					8,
					15,
					4,
					8,
					8,
				),
				3,
				0,
				0,
				9,
				15,
				5,
				9,
				10,
			),
			3,
			0,
			0,
			10,
			15,
			6,
			10,
			12,
		),
		3,
		0,
		0,
		11,
		15,
		7,
		11,
		14,
	)
}

// Emit flt 15 bpp=8 (Batched Progressive Strip Dequant + 15-diag In-Reg Inverse Zigzag + Pure-VEX AVX2 IDCT).
// Entry: r11=bw, rsi=dp(strip u8), rdx=rp(coef u8 at by0), rcx=pp(qzz: [0..127]=s16 q[64], [128..191]=u8 zz[64]), r8=nblk_rows.
// local
func xaR5xJpegProgIdctOnto(acc any) any {
	a0 := xaR5xSt32s(
		xaAsm(
			acc,
			label("Lr5j_prog_idct"),
			push(5),
			push(3),
			push(12),
			push(13),
			push(14),
			push(15),
			subRi(4, 640),
			movMr(4, 384, 6),
			movMr(4, 392, 2),
			movRr(15, 1),
			movMr(4, 400, 11),
			movMr(4, 408, 8),
			shlRi(11, 3),
			movMr(4, 416, 11),
		),
		0,
		544,
		[]any{
			218894094,
			151522058,
			84150022,
			16777986,
			0,
			0,
			0,
			0,
			xaR5xP16(8192, 8192),
			xaR5xP16(8192, -8192),
			xaR5xP16(4433, -10704),
			xaR5xP16(10703, 4433),
			xaR5xP16(-11363, 9633),
			xaR5xP16(-6436, 2260),
			xaR5xP16(9633, 2261),
			xaR5xP16(-11362, 6437),
			xaR5xP16(-6436, -11362),
			xaR5xP16(-2259, 9633),
			xaR5xP16(2260, 6437),
			xaR5xP16(9633, 11363),
			1024,
			131072,
		},
	)
	a1 := xaAsm(
		a0,
		xorRr(12, 12),
		label("Lr5jpi_by"),
		movRm(0, 4, 408),
		cmpRr(12, 0),
		jcc("ae", "Lr5jpi_done"),
		xorRr(13, 13),
		label("Lr5jpi_bx"),
		movRm(0, 4, 400),
		cmpRr(13, 0),
		jcc("ae", "Lr5jpi_by_nx"),
		movRr(3, 12),
		imulRr(3, 0),
		addRr(3, 13),
		shlRi(3, 7),
		movRm(6, 4, 392),
		addRr(3, 6),
		movRr(14, 12),
		shlRi(14, 3),
		movRm(6, 4, 416),
		imulRr(14, 6),
		movRr(6, 13),
		shlRi(6, 3),
		addRr(14, 6),
		movRm(6, 4, 384),
		addRr(14, 6),
		vmovdquYm(0, 3, 0),
		vmovdquYm(1, 3, 32),
		vmovdquYm(2, 3, 64),
		vmovdquYm(3, 3, 96),
	)
	a2 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaR5xVex(a1, 1, 0, 1, 1, 235, 4, 2, -1), 1, 0, 1, 4, 235, 4, 3, -1),
						1,
						0,
						1,
						5,
						239,
						5,
						5,
						-1,
					),
					1,
					0,
					1,
					4,
					117,
					4,
					5,
					-1,
				),
				1,
				0,
				1,
				0,
				215,
				0,
				4,
				-1,
			),
			1,
			0,
			1,
			0,
			117,
			6,
			5,
			-1,
		),
		movsxRr(32, 0, 0),
		cmpRi(0, -1),
		jcc("ne", "Lr5jpi_full"),
	)
	a3 := xaAsm(
		xaR5xVex(a2, 1, 0, 1, 0, 215, 0, 6, -1),
		orRi(0, 3),
		movsxRr(32, 0, 0),
		cmpRi(0, -1),
		jcc("ne", "Lr5jpi_full"),
		movRr(11, 3),
	)
	a4 := xaAsm(xaR5xRaw(a3, []any{73, 15, 191, 3}), movRr(11, 15))
	a5 := xaAsm(
		xaR5xRaw(a4, []any{73, 15, 191, 19}),
		imulRr(0, 2),
		addRi(0, 4),
		sarRi(0, 3),
		addRi(0, 128),
		xorRr(2, 2),
		cmpRi(0, 0),
		cmovcc("l", 0, 2),
		movRi(2, 255),
		cmpRi(0, 255),
		cmovcc("g", 0, 2),
		movRr(1, 0),
		shlRi(1, 8),
		orRr(0, 1),
		movRr(1, 0),
		shlRi(1, 16),
		orRr(0, 1),
		movRr(1, 0),
		shlRi(1, 32),
		orRr(0, 1),
		movRm(6, 4, 416),
		movRi(9, 8),
		label("Lr5jpi_dclp"),
		movMr(14, 0, 0),
		addRr(14, 6),
		subRi(9, 1),
		jcc("ne", "Lr5jpi_dclp"),
		jmp("Lr5jpi_bx_nx"),
		label("Lr5jpi_full"),
		vmovdquYm(4, 15, 0),
		vmovdquYm(5, 15, 32),
		vmovdquYm(6, 15, 64),
		vmovdquYm(7, 15, 96),
	)
	a6 := xaAsm(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(a5, 1, 0, 1, 0, 213, 0, 4, -1), 1, 0, 1, 1, 213, 1, 5, -1),
				1,
				0,
				1,
				2,
				213,
				2,
				6,
				-1,
			),
			1,
			0,
			1,
			3,
			213,
			3,
			7,
			-1,
		),
		vmovdquMy(4, 128, 0),
		vmovdquMy(4, 160, 1),
		vmovdquMy(4, 192, 2),
		vmovdquMy(4, 224, 3),
	)
	a14 := xaAsm(
		xaR5xIdct2dInregRegs(xaAsm(xaR5xIzz16Load(a6, 128, 544), movRm(6, 4, 416)), 576, 14, 6),
		label("Lr5jpi_bx_nx"),
		addRi(13, 1),
		jmp("Lr5jpi_bx"),
		label("Lr5jpi_by_nx"),
		addRi(12, 1),
		jmp("Lr5jpi_by"),
		label("Lr5jpi_done"),
		vzeroupper(),
		addRi(4, 640),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(3),
		pop(5),
		movRi(0, 1),
		jmp(29),
	)
	return a14
}

// Emit `rt_r5_png_unfilter_hw(rdi=fbm, rsi=dp, rdx=rp, rcx=pp, r8=rb) -> rax=done`.
// local
func xaR5xPngUnfilterIr() any {
	a0 := xaAsm(
		nil,
		label("rt_r5_png_unfilter_hw"),
		movRr(11, 7),
		shrRi(11, 8),
		movRr(9, 7),
		shrRi(9, 4),
		andRi(9, 15),
		andRi(7, 15),
		cmpRi(7, 13),
		jcc("e", "Lr5p_inf"),
		cmpRi(7, 14),
		jcc("e", "Lr5j_emit"),
		cmpRi(7, 15),
		jcc("ne", "Lr5p_nf15"),
		cmpRi(9, 3),
		jcc("e", "Lr5w_vp8l_dec"),
		cmpRi(9, 6),
		jcc("e", "Lr5j_prog_ac"),
		cmpRi(9, 7),
		jcc("e", "Lr5j_prog_ac"),
		cmpRi(9, 8),
		jcc("e", "Lr5j_prog_idct"),
		cmpRi(9, 9),
		jcc("e", "Lr5j_prog_dc"),
		cmpRi(9, 10),
		jcc("e", "Lr5j_prog_safe"),
		cmpRi(9, 2),
		jcc("e", "Lr5j_dec_row"),
		jmp("Lr5j_enc_row"),
		label("Lr5p_nf15"),
		cmpRi(7, 7),
		jcc("e", "Lr5p_pal8_rgb"),
		cmpRi(7, 8),
		jcc("e", "Lr5p_pal8_rgba"),
		cmpRi(7, 9),
		jcc("e", "Lr5c_ycc"),
		cmpRi(7, 10),
		jcc("e", "Lr5c_ycc"),
		cmpRi(7, 11),
		jcc("e", "Lr5c_rgb420"),
		cmpRi(7, 12),
		jcc("e", "Lr5p_i32u8"),
		cmpRi(7, 2),
		jcc("e", 1),
		cmpRi(9, 1),
		jcc("e", 22),
		cmpRi(8, 4),
		jcc("b", 28),
		cmpRi(9, 2),
		jcc("e", 21),
		cmpRi(9, 3),
		jcc("e", 21),
		cmpRi(9, 4),
		jcc("ne", 28),
		label(21),
		cmpRi(7, 1),
		jcc("e", 16),
		cmpRi(7, 6),
		jcc("e", 16),
		cmpRi(9, 4),
		jcc("e", 19),
		movRr(0, 11),
		andRi(0, 16),
		cmpRi(0, 0),
		jcc("e", 28),
		label(19),
		cmpRi(7, 4),
		jcc("e", 17),
		cmpRi(7, 3),
		jcc("e", 9),
		cmpRi(7, 5),
		jcc("e", 13),
		jmp(28),
		label(16),
		cmpRi(9, 2),
		jcc("e", 25),
		cmpRi(9, 4),
		jcc("e", 7),
		movRr(0, 11),
		andRi(0, 16),
		cmpRi(0, 0),
		jcc("e", 28),
		jmp(5),
	)
	a1 := xaR5xJpegProgSafeOnto(xaR5xJpegProgIdctOnto(xaR5xJpegProgDcOnto(xaR5xJpegProgAcOnto(xaR5xVp8lDecOnto(xaR5xJpegDecRowOnto(xaR5xJpegEncRowOnto(xaR5xJpegEmitOnto(xaR5xInflateOnto(xaR5xColorRgb420Onto(xaR5xColorYccOnto(xaR5xPngExtOnto(xaR5xPngBpp12Onto(xaR5xPngPaethOnto(xaR5xPngSubAvgOnto(xaR5xPngUpOnto(a0))))))))))))))))
	return reverse(xaAsm(a1, label(28), xorRr(0, 0), label(29), ret()))
}

// Emit VP8L op 0 (SubtractGreen): AVX2 8px/iter (label 2) or SSSE3 4px/iter (label 3).
// local
func xaR5xVp8lGreenOnto(acc any) any {
	a0 := xaR5xLd128(xaAsm(acc, label(1)), 2, 0, 0, []any{2147581953, 2147844101, 2148106249, 2148368397})
	a1 := xaAsm(
		a0,
		cmpRi(8, 2),
		jcc("ne", 3),
		cmpRi(1, 8),
		jcc("b", 3),
		movRr(9, 1),
		andRi(9, -8),
		movRr(0, 9),
	)
	a2 := xaAsm(xaR5xVex(a1, 3, 0, 1, 2, 56, 2, 2, 1), label(2), vmovdquYm(0, 6, 0))
	a3 := xaR5xVex(xaR5xVex(a2, 2, 0, 1, 0, 0, 1, 2, -1), 1, 0, 1, 0, 252, 0, 1, -1)
	a4 := xaAsm(
		a3,
		vmovdquMy(6, 0, 0),
		addRi(6, 32),
		subRi(9, 8),
		jcc("ne", 2),
		vzeroupper(),
		jmp(29),
		label(3),
		cmpRi(1, 4),
		jcc("b", 28),
		movRr(9, 1),
		andRi(9, -4),
		movRr(0, 9),
		label(4),
		movdquXm(0, 6, 0),
		movdqaXx(1, 0),
	)
	a5 := xaR5xSse2(xaR5xSse38(a4, 0, 1, 2), 252, 0, 1)
	return xaAsm(a5, movdquMx(6, 0, 0), addRi(6, 16), subRi(9, 4), jcc("ne", 4), jmp(29))
}

// Emit VP8L parallel vector ops {2, 3, 4} (direct paddb) and {8, 9} (floor avg + paddb) at 4px/iter SSE2.
// local
func xaR5xVp8lVecOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label(5),
		cmpRi(1, 4),
		jcc("b", 28),
		movRr(9, 1),
		andRi(9, -4),
		movRr(0, 9),
		label(6),
		movdquXm(0, 6, 0),
		movdquXm(1, 2, 0),
	)
	a1 := xaAsm(
		xaR5xSse2(a0, 252, 0, 1),
		movdquMx(6, 0, 0),
		addRi(6, 16),
		addRi(2, 16),
		subRi(9, 4),
		jcc("ne", 6),
		jmp(29),
	)
	a2 := xaR5xSplat32(
		xaAsm(a1, label(7), cmpRi(1, 4), jcc("b", 28), movRr(9, 1), andRi(9, -4), movRr(0, 9)),
		3,
		10,
		16843009,
	)
	a3 := xaAsm(a2, label(8), movdquXm(0, 2, 0), movdquXm(1, 2, 4), movdqaXx(2, 0))
	a4 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a3, 224, 2, 1), 239, 0, 1), 219, 0, 3), 248, 2, 0)
	a5 := xaR5xSse2(xaAsm(a4, movdquXm(4, 6, 0)), 252, 4, 2)
	return xaAsm(a5, movdquMx(6, 0, 4), addRi(6, 16), addRi(2, 16), subRi(9, 4), jcc("ne", 8), jmp(29))
}

// Emit VP8L serial Mode 11 (Select, psadbw + cmovge, ties -> T), Mode 1 (L), and Mode 7 (avg(L, T)).
// local
func xaR5xVp8lSerialOnto(acc any) any {
	a0 := xaR5xMovdXm(xaAsm(acc, label(11), movRr(0, 1)), 0, 6, -4)
	a1 := xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a0, label(12)), 1, 2, 0), 2, 2, 4), 3, 6, 0)
	a2 := xaR5xSse2(xaAsm(xaR5xSse2(xaAsm(a1, movdqaXx(4, 2)), 246, 4, 1), movdqaXx(5, 0)), 246, 5, 1)
	a3 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a2, 126, 4, 9), 126, 5, 10), 126, 0, 11), 126, 2, 8)
	a4 := xaR5xSse2(xaR5xSse2(xaAsm(a3, cmpRr(9, 10), cmovcc("ge", 11, 8)), 110, 0, 11), 252, 0, 3)
	a5 := xaAsm(xaR5xMovdMx(a4, 6, 0, 0), addRi(6, 4), addRi(2, 4), subRi(1, 1), jcc("ne", 12), jmp(29))
	a6 := xaR5xMovdXm(xaAsm(a5, label(13), movRr(0, 1)), 0, 6, -4)
	a7 := xaR5xMovdMx(xaR5xSse2(xaR5xMovdXm(xaAsm(a6, label(14)), 1, 6, 0), 252, 0, 1), 6, 0, 0)
	a8 := xaAsm(a7, addRi(6, 4), subRi(1, 1), jcc("ne", 14), jmp(29))
	a9 := xaR5xMovdXm(xaR5xSplat32(xaAsm(a8, label(15), movRr(0, 1)), 3, 9, 16843009), 0, 6, -4)
	a10 := xaR5xMovdXm(xaR5xMovdXm(xaAsm(a9, label(16)), 1, 2, 4), 4, 6, 0)
	a11 := xaR5xSse2(
		xaR5xSse2(xaR5xSse2(xaR5xSse2(xaAsm(a10, movdqaXx(2, 0)), 224, 2, 1), 239, 0, 1), 219, 0, 3),
		248,
		2,
		0,
	)
	a12 := xaR5xMovdMx(xaR5xSse2(xaAsm(a11, movdqaXx(0, 2)), 252, 0, 4), 6, 0, 0)
	return xaAsm(a12, addRi(6, 4), addRi(2, 4), subRi(1, 1), jcc("ne", 16), jmp(29))
}

// Emit VP8L remaining serial modes 5, 6, 10 (exact floor ~pavgb(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
// local
func xaR5xVp8lExtOnto(acc any) any {
	a0 := xaR5xMovdXm(xaR5xSse2(xaAsm(acc, label(9), movRr(0, 1)), 116, 7, 7), 0, 6, -4)
	a1 := xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a0, label(10)), 1, 2, 8), 2, 2, 4), 3, 6, 0)
	a2 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a1, 239, 0, 7), 239, 1, 7), 239, 2, 7), 224, 0, 1),
				224,
				0,
				2,
			),
			239,
			0,
			7,
		),
		252,
		0,
		3,
	)
	a3 := xaAsm(xaR5xMovdMx(a2, 6, 0, 0), addRi(6, 4), addRi(2, 4), subRi(1, 1), jcc("ne", 10), jmp(29))
	a4 := xaR5xMovdXm(xaR5xSse2(xaAsm(a3, label(17), movRr(0, 1)), 116, 7, 7), 0, 6, -4)
	a5 := xaR5xMovdXm(xaR5xMovdXm(xaAsm(a4, label(18)), 1, 2, 0), 3, 6, 0)
	a6 := xaR5xSse2(
		xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a5, 239, 0, 7), 239, 1, 7), 224, 0, 1), 239, 0, 7),
		252,
		0,
		3,
	)
	a7 := xaAsm(xaR5xMovdMx(a6, 6, 0, 0), addRi(6, 4), addRi(2, 4), subRi(1, 1), jcc("ne", 18), jmp(29))
	a8 := xaR5xMovdXm(xaR5xSse2(xaAsm(a7, label(19), movRr(0, 1)), 116, 7, 7), 0, 6, -4)
	a9 := xaR5xMovdXm(
		xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a8, label(23)), 1, 2, 0), 2, 2, 4), 4, 2, 8),
		3,
		6,
		0,
	)
	a10 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSse2(
						xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a9, 239, 0, 7), 239, 1, 7), 239, 2, 7), 239, 4, 7),
						224,
						0,
						1,
					),
					224,
					2,
					4,
				),
				224,
				0,
				2,
			),
			239,
			0,
			7,
		),
		252,
		0,
		3,
	)
	a11 := xaAsm(xaR5xMovdMx(a10, 6, 0, 0), addRi(6, 4), addRi(2, 4), subRi(1, 1), jcc("ne", 23), jmp(29))
	a12 := xaR5xMovdXm(xaAsm(a11, label(24), movRr(0, 1), pxorXx(7, 7)), 0, 6, -4)
	a13 := xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a12, label(25)), 1, 2, 0), 2, 2, 4), 3, 6, 0)
	a14 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a13, 96, 0, 7), 96, 1, 7), 96, 2, 7), 253, 0, 2),
				249,
				0,
				1,
			),
			103,
			0,
			0,
		),
		252,
		0,
		3,
	)
	a15 := xaAsm(xaR5xMovdMx(a14, 6, 0, 0), addRi(6, 4), addRi(2, 4), subRi(1, 1), jcc("ne", 25), jmp(29))
	a16 := xaR5xMovdXm(xaAsm(a15, label(26), movRr(0, 1), pxorXx(7, 7)), 0, 6, -4)
	a17 := xaR5xMovdXm(xaR5xMovdXm(xaR5xMovdXm(xaAsm(a16, label(27)), 1, 2, 0), 2, 2, 4), 3, 6, 0)
	a18 := xaR5xSseImm(
		xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a17, 96, 0, 7), 96, 1, 7), 96, 2, 7), 253, 0, 2),
		113,
		2,
		0,
		1,
	)
	a19 := xaR5xSseImm(
		xaAsm(xaR5xSse2(xaAsm(a18, movdqaXx(4, 0)), 249, 4, 1), movdqaXx(5, 4)),
		113,
		2,
		5,
		15,
	)
	a20 := xaR5xSse2(
		xaR5xSse2(xaR5xSse2(xaR5xSseImm(xaR5xSse2(a19, 253, 4, 5), 113, 4, 4, 1), 253, 0, 4), 103, 0, 0),
		252,
		0,
		3,
	)
	return xaAsm(xaR5xMovdMx(a20, 6, 0, 0), addRi(6, 4), addRi(2, 4), subRi(1, 1), jcc("ne", 27), jmp(29))
}

// Splat signed byte [rdx + disp] into even 16-bit lanes of xmm (odd 16-bit lanes = 0).
// local
func xaR5xSplatS8e(acc any, xmm any, disp any) any {
	return xaAsm(
		xaR5xSse2(
			xaAsm(acc, movzxRm8(0, 2, disp), shlRi(0, 56), sarRi(0, 56), andRi(0, 65535)),
			110,
			xmm,
			0,
		),
		pshufdXxi(xmm, xmm, 0),
	)
}

// Emit VP8L op 14 (Cross-Color Transform): AVX2 8px/iter or SSE2 4px/iter on LE 0xAARRGGBB i32-vec.
// local
func xaR5xVp8lCcOnto(acc any) any {
	a0 := xaR5xSplat32(
		xaR5xSplat32(
			xaR5xSplatS8e(
				xaR5xSplatS8e(
					xaR5xSplatS8e(xaAsm(acc, label("Lr5v_cc"), cmpRi(1, 4), jcc("b", 28)), 3, 0),
					4,
					1,
				),
				5,
				2,
			),
			6,
			0,
			16711680,
		),
		7,
		0,
		255,
	)
	a1 := xaAsm(
		a0,
		cmpRi(8, 2),
		jcc("ne", "Lr5v_cc_sse"),
		cmpRi(1, 8),
		jcc("b", "Lr5v_cc_sse"),
		movRr(9, 1),
		andRi(9, -8),
		movRr(0, 9),
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(xaR5xVex(a1, 3, 0, 1, 3, 56, 3, 3, 1), 3, 0, 1, 4, 56, 4, 4, 1),
				3,
				0,
				1,
				5,
				56,
				5,
				5,
				1,
			),
			3,
			0,
			1,
			6,
			56,
			6,
			6,
			1,
		),
		3,
		0,
		1,
		7,
		56,
		7,
		7,
		1,
	)
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(xaAsm(a2, label("Lr5v_cc_avx"), vmovdquYm(0, 6, 0)), 1, 0, 1, 1, 113, 4, 0, 8),
						1,
						0,
						1,
						1,
						213,
						2,
						3,
						-1,
					),
					1,
					0,
					1,
					2,
					113,
					4,
					2,
					5,
				),
				1,
				0,
				1,
				2,
				114,
				6,
				2,
				16,
			),
			1,
			0,
			1,
			2,
			219,
			2,
			6,
			-1,
		),
		1,
		0,
		1,
		0,
		252,
		0,
		2,
		-1,
	)
	a4 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(
								xaR5xVex(
									xaR5xVex(xaR5xVex(a3, 1, 0, 1, 1, 213, 1, 4, -1), 1, 0, 1, 1, 113, 4, 1, 5),
									1,
									0,
									1,
									2,
									113,
									6,
									0,
									8,
								),
								1,
								0,
								1,
								2,
								113,
								4,
								2,
								8,
							),
							1,
							0,
							1,
							2,
							114,
							2,
							2,
							16,
						),
						1,
						0,
						1,
						2,
						213,
						2,
						5,
						-1,
					),
					1,
					0,
					1,
					2,
					113,
					4,
					2,
					5,
				),
				1,
				0,
				1,
				1,
				253,
				1,
				2,
				-1,
			),
			1,
			0,
			1,
			1,
			219,
			1,
			7,
			-1,
		),
		1,
		0,
		1,
		0,
		252,
		0,
		1,
		-1,
	)
	a5 := xaAsm(
		a4,
		vmovdquMy(6, 0, 0),
		addRi(6, 32),
		subRi(9, 8),
		jcc("ne", "Lr5v_cc_avx"),
		vzeroupper(),
		jmp(29),
		label("Lr5v_cc_sse"),
		movRr(9, 1),
		andRi(9, -4),
		movRr(0, 9),
		label("Lr5v_cc_slp"),
		movdquXm(0, 6, 0),
		movdqaXx(1, 0),
	)
	a6 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSseImm(
				xaR5xSseImm(
					xaR5xSse2(xaAsm(xaR5xSseImm(a5, 113, 4, 1, 8), movdqaXx(2, 1)), 213, 2, 3),
					113,
					4,
					2,
					5,
				),
				114,
				6,
				2,
				16,
			),
			219,
			2,
			6,
		),
		252,
		0,
		2,
	)
	a7 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSseImm(
					xaR5xSse2(
						xaR5xSseImm(
							xaR5xSseImm(
								xaR5xSseImm(
									xaAsm(xaR5xSseImm(xaR5xSse2(a6, 213, 1, 4), 113, 4, 1, 5), movdqaXx(2, 0)),
									113,
									6,
									2,
									8,
								),
								113,
								4,
								2,
								8,
							),
							114,
							2,
							2,
							16,
						),
						213,
						2,
						5,
					),
					113,
					4,
					2,
					5,
				),
				253,
				1,
				2,
			),
			219,
			1,
			7,
		),
		252,
		0,
		1,
	)
	return xaAsm(a7, movdquMx(6, 0, 0), addRi(6, 16), subRi(9, 4), jcc("ne", "Lr5v_cc_slp"), jmp(29))
}

// Emit `rt_r5_vp8l_xform_hw(rdi=opm, rsi=dp, rdx=pp, rcx=px) -> rax=done`.
// local
func xaR5xVp8lXformIr() any {
	a0 := xaAsm(
		nil,
		label("rt_r5_vp8l_xform_hw"),
		subRi(4, 24),
		movRr(8, 7),
		shrRi(8, 8),
		andRi(7, 255),
		cmpRi(7, 0),
		jcc("e", 1),
		cmpRi(7, 14),
		jcc("e", "Lr5v_cc"),
		cmpRi(7, 11),
		jcc("e", 11),
		cmpRi(7, 1),
		jcc("e", 13),
		cmpRi(7, 7),
		jcc("e", 15),
		cmpRi(7, 5),
		jcc("e", 9),
		cmpRi(7, 6),
		jcc("e", 17),
		cmpRi(7, 10),
		jcc("e", 19),
		cmpRi(7, 12),
		jcc("e", 24),
		cmpRi(7, 13),
		jcc("e", 26),
		cmpRi(7, 2),
		jcc("e", 20),
		cmpRi(7, 3),
		jcc("e", 21),
		cmpRi(7, 4),
		jcc("e", 5),
		cmpRi(7, 8),
		jcc("e", 7),
		cmpRi(7, 9),
		jcc("e", 22),
		jmp(28),
		label(20),
		addRi(2, 4),
		jmp(5),
		label(21),
		addRi(2, 8),
		jmp(5),
		label(22),
		addRi(2, 4),
		jmp(7),
	)
	a1 := xaR5xVp8lCcOnto(xaR5xVp8lExtOnto(xaR5xVp8lSerialOnto(xaR5xVp8lVecOnto(xaR5xVp8lGreenOnto(a0)))))
	return reverse(xaAsm(a1, label(28), xorRr(0, 0), label(29), addRi(4, 24), ret()))
}

// Transpose 8x8 i16 in memory [rsp + src_off .. +127] into [rsp + dst_off .. +127] (clobbers xmm0..xmm15).
// Loads rows 0..7 -> xmm0..7, runs 3-stage punpck{l,h}{wd,dq,qdq}, stores cols 0..7.
// local
func xaR5xTr8x8I16(acc any, srcOff any, dstOff any) any {
	a0 := xaAsm(
		acc,
		movdquXm(0, 4, srcOff),
		movdquXm(1, 4, (srcOff + 16)),
		movdquXm(2, 4, (srcOff + 32)),
		movdquXm(3, 4, (srcOff + 48)),
		movdquXm(4, 4, (srcOff + 64)),
		movdquXm(5, 4, (srcOff + 80)),
		movdquXm(6, 4, (srcOff + 96)),
		movdquXm(7, 4, (srcOff + 112)),
		movdqaXx(8, 0),
		movdqaXx(9, 2),
		movdqaXx(10, 4),
		movdqaXx(11, 6),
	)
	a1 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a0, 97, 0, 1), 105, 8, 1), 97, 2, 3), 105, 9, 3),
					97,
					4,
					5,
				),
				105,
				10,
				5,
			),
			97,
			6,
			7,
		),
		105,
		11,
		7,
	)
	a2 := xaAsm(
		a1,
		movdqaXx(1, 0),
		movdqaXx(3, 0),
		movdqaXx(5, 8),
		movdqaXx(7, 8),
		movdqaXx(12, 4),
		movdqaXx(13, 4),
		movdqaXx(14, 10),
		movdqaXx(15, 10),
	)
	a3 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a2, 98, 1, 2), 106, 3, 2), 98, 5, 9), 106, 7, 9),
					98,
					12,
					6,
				),
				106,
				13,
				6,
			),
			98,
			14,
			11,
		),
		106,
		15,
		11,
	)
	a4 := xaAsm(
		a3,
		movdqaXx(0, 1),
		movdqaXx(2, 1),
		movdqaXx(4, 3),
		movdqaXx(6, 3),
		movdqaXx(8, 5),
		movdqaXx(9, 5),
		movdqaXx(10, 7),
		movdqaXx(11, 7),
	)
	a5 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a4, 108, 0, 12), 109, 2, 12), 108, 4, 13), 109, 6, 13),
					108,
					8,
					14,
				),
				109,
				9,
				14,
			),
			108,
			10,
			15,
		),
		109,
		11,
		15,
	)
	return xaAsm(
		a5,
		movdquMx(4, dstOff, 0),
		movdquMx(4, (dstOff + 16), 2),
		movdquMx(4, (dstOff + 32), 4),
		movdquMx(4, (dstOff + 48), 6),
		movdquMx(4, (dstOff + 64), 8),
		movdquMx(4, (dstOff + 80), 9),
		movdquMx(4, (dstOff + 96), 10),
		movdquMx(4, (dstOff + 112), 11),
	)
}

// Pack two signed 16-bit constants (a, b) into one 32-bit word for pmaddwd splat.
func xaR5xP16(a any, b any) any {
	return (alMod((a + 65536), 65536) + (alMod((b + 65536), 65536) * 65536))
}

// Compute one 4-col pmaddwd pair: dst = pmaddwd(pA, splat(cA)) + pmaddwd(pB, splat(cB)) (uses xmm14, xmm15).
// local
func xaR5xDot4(acc any, dst any, pa any, ca any, pb any, cb any) any {
	a0 := xaR5xSplat32(acc, 14, 0, ca)
	a1 := xaR5xSse2(a0, 245, 14, pa)
	a2 := xaR5xSplat32(a1, 15, 0, cb)
	a3 := xaR5xSse2(a2, 245, 15, pb)
	return xaR5xSse2(xaAsm(a3, movdqaXx(dst, 14)), 254, dst, 15)
}

// Emit one 4-column IDCT 1D core (Pass 1 when pass2-p=nil, Pass 2 when pass2-p=t) on 4 cols (lo or hi).
// Reads 8 rows from [rsp + in-off + r*16]; writes 8 rows of 4 i32s to [rsp + out-off + r*32 + half*16].
// ZERO 16-bit pre-adds: every pmaddwd uses raw i16 inputs (provably overflow-free for |c|<=1024 and |w_r|<=30607).
// local
func xaR5xIdct4col(acc any, inOff any, outOff any, hiP any, bias any, shift any) any {
	upk := func() any { if alTruthy(hiP) { return 105 }; return 97 }()
	hoff := func() any { if alTruthy(hiP) { return 16 }; return 0 }()
	a0 := xaAsm(
		acc,
		movdquXm(0, 4, inOff),
		movdquXm(4, 4, (inOff + 64)),
		movdquXm(1, 4, (inOff + 32)),
		movdquXm(5, 4, (inOff + 96)),
		movdquXm(2, 4, (inOff + 112)),
		movdquXm(6, 4, (inOff + 80)),
		movdquXm(3, 4, (inOff + 48)),
		movdquXm(7, 4, (inOff + 16)),
	)
	a1 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a0, upk, 0, 4), upk, 1, 5), upk, 2, 6), upk, 3, 7)
	a2 := xaR5xSse2(xaR5xSplat32(a1, 4, 0, xaR5xP16(8192, 8192)), 245, 4, 0)
	a3 := xaR5xSse2(xaR5xSplat32(a2, 5, 0, xaR5xP16(8192, -8192)), 245, 5, 0)
	a4 := xaR5xSse2(xaR5xSplat32(a3, 6, 0, xaR5xP16(4433, -10704)), 245, 6, 1)
	a5 := xaR5xSse2(xaR5xSplat32(a4, 7, 0, xaR5xP16(10703, 4433)), 245, 7, 1)
	a6 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaAsm(a5, movdqaXx(8, 4), movdqaXx(9, 4), movdqaXx(10, 5), movdqaXx(11, 5)),
					254,
					8,
					7,
				),
				250,
				9,
				7,
			),
			254,
			10,
			6,
		),
		250,
		11,
		6,
	)
	a7 := xaR5xDot4(a6, 4, 2, xaR5xP16(-11363, 9633), 3, xaR5xP16(-6436, 2260))
	a8 := xaR5xDot4(a7, 5, 2, xaR5xP16(9633, 2261), 3, xaR5xP16(-11362, 6437))
	a9 := xaR5xDot4(a8, 6, 2, xaR5xP16(-6436, -11362), 3, xaR5xP16(-2259, 9633))
	a10 := xaR5xDot4(a9, 7, 2, xaR5xP16(2260, 6437), 3, xaR5xP16(9633, 11363))
	a11 := xaR5xSplat32(a10, 12, 0, bias)
	a12 := xaR5xSse2(
		xaR5xSse2(xaR5xSse2(xaR5xSse2(a11, 254, 8, 12), 254, 9, 12), 254, 10, 12),
		254,
		11,
		12,
	)
	a13 := xaAsm(a12, movdqaXx(0, 8), movdqaXx(1, 8), movdqaXx(2, 10), movdqaXx(3, 10))
	a14 := xaR5xSseImm(
		xaR5xSseImm(
			xaR5xSseImm(
				xaR5xSseImm(
					xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a13, 254, 0, 7), 250, 1, 7), 254, 2, 6), 250, 3, 6),
					114,
					4,
					0,
					shift,
				),
				114,
				4,
				1,
				shift,
			),
			114,
			4,
			2,
			shift,
		),
		114,
		4,
		3,
		shift,
	)
	a15 := xaAsm(
		a14,
		movdquMx(4, (outOff + hoff), 0),
		movdquMx(4, (outOff + 224 + hoff), 1),
		movdquMx(4, (outOff + 32 + hoff), 2),
		movdquMx(4, (outOff + 192 + hoff), 3),
		movdqaXx(0, 11),
		movdqaXx(1, 11),
		movdqaXx(2, 9),
		movdqaXx(3, 9),
	)
	a16 := xaR5xSseImm(
		xaR5xSseImm(
			xaR5xSseImm(
				xaR5xSseImm(
					xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a15, 254, 0, 5), 250, 1, 5), 254, 2, 4), 250, 3, 4),
					114,
					4,
					0,
					shift,
				),
				114,
				4,
				1,
				shift,
			),
			114,
			4,
			2,
			shift,
		),
		114,
		4,
		3,
		shift,
	)
	return xaAsm(
		a16,
		movdquMx(4, (outOff + 64 + hoff), 0),
		movdquMx(4, (outOff + 160 + hoff), 1),
		movdquMx(4, (outOff + 96 + hoff), 2),
		movdquMx(4, (outOff + 128 + hoff), 3),
	)
}

// Pack 8 rows of 8 i32s at [rsp + src-off] into 8 rows of 8 i16s at [rsp + dst-off] via packssdw.
// local
func xaR5xPackI32I16(acc any, srcOff any, dstOff any, r any) any {
	if (r >= 8) {
		return acc
	} else {
		so := (srcOff + (r * 32))
		do := (dstOff + (r * 16))
		a0 := xaAsm(acc, movdquXm(0, 4, so), movdquXm(1, 4, (so + 16)))
		return xaR5xPackI32I16(xaAsm(xaR5xSse2(a0, 107, 0, 1), movdquMx(4, do, 0)), srcOff, dstOff, (r + 1))
	}
}

// Broadcast 32-bit immediate into all 8 i32 lanes of `ymm` using scratch GPR `tmp`.
// local
func xaR5xVsplat32(acc any, ymm any, tmp any, imm any) any {
	a0 := xaAsm(acc, movRi(tmp, imm))
	a1 := xaR5xVex(a0, 1, 0, 0, 0, 110, ymm, tmp, -1)
	return xaR5xVex(a1, 2, 0, 1, 0, 88, ymm, ymm, -1)
}

// Pack two 8x i16 rows (xmm `a`, xmm `b`) into 8 interleaved (a_k, b_k) pairs in `ymm dst` (clobbers xmm `tmp`).
// local
func xaR5xVpair8(acc any, dst any, a any, b any, tmp any) any {
	a0 := xaR5xVex(acc, 1, 0, 0, a, 97, tmp, b, -1)
	a1 := xaR5xVex(a0, 1, 0, 0, a, 105, dst, b, -1)
	return xaR5xVex(a1, 3, 0, 1, tmp, 56, dst, dst, 1)
}

// Compute 8-column AVX2 pmaddwd pair: ymm `dst` = vpmaddwd(pA, cA) + vpmaddwd(pB, cB) (clobbers ymm14, ymm15, rax).
// local
func xaR5xVdot8(acc any, dst any, pa any, ca any, pb any, cb any) any {
	a0 := xaR5xVex(xaR5xVsplat32(acc, 14, 0, ca), 1, 0, 1, pa, 245, 14, 14, -1)
	a1 := xaR5xVex(xaR5xVsplat32(a0, 15, 0, cb), 1, 0, 1, pb, 245, 15, 15, -1)
	return xaR5xVex(a1, 1, 0, 1, 14, 254, dst, 15, -1)
}

// Emit `rt_r5_idct8x8_hw(rdi=dp, rsi=stride4, rdx=cp, rcx=mode) -> rax=1` (or `rax=0` if any |c| > 1023).
// Stack layout (408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
// local
func xaR5xIdct8x8Ir() any {
	a0 := xaR5xSse2(
		xaAsm(
			xaR5xSse2(
				xaAsm(nil, label("rt_r5_idct8x8_hw"), subRi(4, 408), movRi(0, 1024), movqXr(6, 0)),
				108,
				6,
				6,
			),
			movRi(0, -2048),
			movqXr(5, 0),
		),
		108,
		5,
		5,
	)
	a1 := xaAsm(
		a0,
		pxorXx(7, 7),
		pxorXx(4, 4),
		xorRr(8, 8),
		movRr(9, 4),
		movRr(10, 2),
		label(1),
		movdquXm(0, 10, 0),
		movdquXm(1, 10, 16),
		movdquXm(2, 10, 32),
		movdquXm(3, 10, 48),
		movdqaXx(8, 0),
		movdqaXx(9, 1),
		movdqaXx(10, 2),
		movdqaXx(11, 3),
	)
	a2 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a1, 212, 8, 6), 235, 7, 8), 212, 9, 6), 235, 7, 9),
					212,
					10,
					6,
				),
				235,
				7,
				10,
			),
			212,
			11,
			6,
		),
		235,
		7,
		11,
	)
	a3 := xaAsm(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaAsm(a2, pshufdXxi(0, 0, 8), pshufdXxi(1, 1, 8), pshufdXxi(2, 2, 8), pshufdXxi(3, 3, 8)),
					108,
					0,
					1,
				),
				108,
				2,
				3,
			),
			107,
			0,
			2,
		),
		movdquMx(9, 0, 0),
	)
	a4 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaAsm(a3, addRi(10, 64), addRi(9, 16), addRi(8, 1), cmpRi(8, 8), jcc("b", 1)),
				219,
				7,
				5,
			),
			118,
			7,
			4,
		),
		215,
		0,
		7,
	)
	a5 := xaAsm(a4, cmpRi(0, 65535), jcc("ne", 3), cmpRi(1, 2), jcc("e", 4))
	a6 := xaR5xIdct4col(xaR5xIdct4col(a5, 0, 128, nil, 1024, 11), 0, 128, true, 1024, 11)
	a7 := xaR5xTr8x8I16(xaR5xPackI32I16(a6, 128, 0, 0), 0, 0)
	a8 := xaAsm(
		xaR5xIdct4col(xaR5xIdct4col(a7, 0, 128, nil, 131072, 18), 0, 128, true, 131072, 18),
		jmp(5),
	)
	av1 := xaR5xIdct8colAvxNovzu(xaAsm(a8, label(4)), 0, 128, 1024, 11)
	av2 := xaR5xTr8x8I16Vex(xaR5xPackI32I16Vex(av1, 128, 0, 0), 0, 0)
	av3 := xaR5xIdct8colAvxNovzu(av2, 0, 128, 131072, 18)
	av4 := xaAsm(xaR5xTr8x8I16Vex(xaR5xPackI32I16Vex(av3, 128, 0, 0), 0, 0), vzeroupper(), jmp(6))
	a9 := xaAsm(xaR5xTr8x8I16(xaR5xPackI32I16(xaAsm(av4, label(5)), 128, 0, 0), 0, 0), label(6))
	a10 := xaR5xSplat32(xaAsm(a9, shlRi(6, 2), xorRr(8, 8), movRr(9, 4)), 5, 0, 8388736)
	a11 := xaAsm(a10, label(2), movdquXm(0, 9, 0))
	a12 := xaR5xMovqMx(xaR5xSse2(xaR5xSse2(a11, 253, 0, 5), 103, 0, 0), 7, 0, 0)
	return reverse(
		xaAsm(
			a12,
			addRr(7, 6),
			addRi(9, 16),
			addRi(8, 1),
			cmpRi(8, 8),
			jcc("b", 2),
			movRi(0, 1),
			addRi(4, 408),
			ret(),
			label(3),
			xorRr(0, 0),
			addRi(4, 408),
			ret(),
		),
	)
}

// Emit one 4-column FDCT 1D core (Pass 1 when p2=nil, Pass 2 when p2=t) on 4 cols (lo or hi).
// Reads 8 rows from [rsp+in-off]; writes 8 rows of 4 i32s to [rsp+out-off+r*32+half*16].
// local
func xaR5xFdct4col(acc any, inOff any, outOff any, hiP any, p2 any) any {
	upk := func() any { if alTruthy(hiP) { return 105 }; return 97 }()
	hoff := func() any { if alTruthy(hiP) { return 16 }; return 0 }()
	bias := func() any { if alTruthy(p2) { return 16384 }; return 1024 }()
	sh := func() any { if alTruthy(p2) { return 15 }; return 11 }()
	a0 := xaAsm(
		acc,
		movdquXm(0, 4, inOff),
		movdquXm(1, 4, (inOff + 16)),
		movdquXm(2, 4, (inOff + 32)),
		movdquXm(3, 4, (inOff + 48)),
		movdquXm(4, 4, (inOff + 64)),
		movdquXm(5, 4, (inOff + 80)),
		movdquXm(6, 4, (inOff + 96)),
		movdquXm(7, 4, (inOff + 112)),
		movdqaXx(8, 0),
		movdqaXx(9, 1),
		movdqaXx(10, 2),
		movdqaXx(11, 3),
	)
	a1 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a0, 253, 8, 7), 253, 9, 6), 253, 10, 5), 253, 11, 4),
					249,
					0,
					7,
				),
				249,
				1,
				6,
			),
			249,
			2,
			5,
		),
		249,
		3,
		4,
	)
	a2 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(xaAsm(a1, movdqaXx(4, 8), movdqaXx(5, 8), movdqaXx(6, 9), movdqaXx(7, 9)), 253, 4, 11),
				249,
				5,
				11,
			),
			253,
			6,
			10,
		),
		249,
		7,
		10,
	)
	a3 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaAsm(a2, movdqaXx(8, 4), movdqaXx(9, 7), movdqaXx(10, 3), movdqaXx(11, 1)),
					upk,
					8,
					6,
				),
				upk,
				9,
				5,
			),
			upk,
			10,
			2,
		),
		upk,
		11,
		0,
	)
	a4 := xaR5xSse2(xaR5xSplat32(a3, 0, 0, xaR5xP16(1, 1)), 245, 0, 8)
	a5 := xaR5xSse2(xaR5xSplat32(a4, 1, 0, xaR5xP16(1, -1)), 245, 1, 8)
	a6 := func() any {
		if alTruthy(p2) {
			b0 := xaR5xSplat32(a5, 12, 0, 2)
			return xaR5xSseImm(
				xaR5xSseImm(xaR5xSse2(xaR5xSse2(b0, 254, 0, 12), 254, 1, 12), 114, 4, 0, 2),
				114,
				4,
				1,
				2,
			)
		} else {
			return xaR5xSseImm(xaR5xSseImm(a5, 114, 6, 0, 2), 114, 6, 1, 2)
		}
	}()
	a7 := xaR5xSplat32(
		xaAsm(a6, movdquMx(4, (outOff + hoff), 0), movdquMx(4, (outOff + 128 + hoff), 1)),
		12,
		0,
		bias,
	)
	a8 := xaR5xSseImm(
		xaR5xSse2(xaR5xSse2(xaR5xSplat32(a7, 2, 0, xaR5xP16(4433, 10703)), 245, 2, 9), 254, 2, 12),
		114,
		4,
		2,
		sh,
	)
	a9 := xaR5xSseImm(
		xaR5xSse2(xaR5xSse2(xaR5xSplat32(a8, 3, 0, xaR5xP16(-10704, 4433)), 245, 3, 9), 254, 3, 12),
		114,
		4,
		3,
		sh,
	)
	a10 := xaAsm(a9, movdquMx(4, (outOff + 64 + hoff), 2), movdquMx(4, (outOff + 192 + hoff), 3))
	a11 := xaR5xSseImm(
		xaR5xSse2(xaR5xDot4(a10, 4, 10, xaR5xP16(-11363, 9633), 11, xaR5xP16(-6436, 2260)), 254, 4, 12),
		114,
		4,
		4,
		sh,
	)
	a12 := xaR5xSseImm(
		xaR5xSse2(xaR5xDot4(a11, 5, 10, xaR5xP16(9633, 2261), 11, xaR5xP16(-11362, 6437)), 254, 5, 12),
		114,
		4,
		5,
		sh,
	)
	a13 := xaR5xSseImm(
		xaR5xSse2(xaR5xDot4(a12, 6, 10, xaR5xP16(-6436, -11362), 11, xaR5xP16(-2259, 9633)), 254, 6, 12),
		114,
		4,
		6,
		sh,
	)
	a14 := xaR5xSseImm(
		xaR5xSse2(xaR5xDot4(a13, 7, 10, xaR5xP16(2260, 6437), 11, xaR5xP16(9633, 11363)), 254, 7, 12),
		114,
		4,
		7,
		sh,
	)
	return xaAsm(
		a14,
		movdquMx(4, (outOff + 224 + hoff), 4),
		movdquMx(4, (outOff + 160 + hoff), 5),
		movdquMx(4, (outOff + 96 + hoff), 6),
		movdquMx(4, (outOff + 32 + hoff), 7),
	)
}

// Emit 8-column AVX2 FDCT 1D core (butterflies computed once across all 8 cols, executes vzeroupper before returning).
// local
func xaR5xFdct8colAvx(acc any, inOff any, outOff any, p2 any) any {
	bias := func() any { if alTruthy(p2) { return 16384 }; return 1024 }()
	sh := func() any { if alTruthy(p2) { return 15 }; return 11 }()
	a0 := xaAsm(
		acc,
		movdquXm(0, 4, inOff),
		movdquXm(1, 4, (inOff + 16)),
		movdquXm(2, 4, (inOff + 32)),
		movdquXm(3, 4, (inOff + 48)),
		movdquXm(4, 4, (inOff + 64)),
		movdquXm(5, 4, (inOff + 80)),
		movdquXm(6, 4, (inOff + 96)),
		movdquXm(7, 4, (inOff + 112)),
	)
	a1 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a0, 1, 0, 0, 0, 253, 8, 7, -1), 1, 0, 0, 1, 253, 9, 6, -1),
							1,
							0,
							0,
							2,
							253,
							10,
							5,
							-1,
						),
						1,
						0,
						0,
						3,
						253,
						11,
						4,
						-1,
					),
					1,
					0,
					0,
					0,
					249,
					0,
					7,
					-1,
				),
				1,
				0,
				0,
				1,
				249,
				1,
				6,
				-1,
			),
			1,
			0,
			0,
			2,
			249,
			2,
			5,
			-1,
		),
		1,
		0,
		0,
		3,
		249,
		3,
		4,
		-1,
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a1, 1, 0, 0, 8, 253, 4, 11, -1), 1, 0, 0, 8, 249, 5, 11, -1),
			1,
			0,
			0,
			9,
			253,
			6,
			10,
			-1,
		),
		1,
		0,
		0,
		9,
		249,
		7,
		10,
		-1,
	)
	a3 := xaR5xVpair8(
		xaR5xVpair8(xaR5xVpair8(xaR5xVpair8(a2, 8, 4, 6, 15), 9, 7, 5, 15), 10, 3, 2, 15),
		11,
		1,
		0,
		15,
	)
	a4 := xaR5xVex(xaR5xVsplat32(a3, 0, 0, xaR5xP16(1, 1)), 1, 0, 1, 8, 245, 0, 0, -1)
	a5 := xaR5xVex(xaR5xVsplat32(a4, 1, 0, xaR5xP16(1, -1)), 1, 0, 1, 8, 245, 1, 1, -1)
	a6 := func() any {
		if alTruthy(p2) {
			b0 := xaR5xVsplat32(a5, 12, 0, 2)
			return xaR5xVex(
				xaR5xVex(
					xaR5xVex(xaR5xVex(b0, 1, 0, 1, 0, 254, 0, 12, -1), 1, 0, 1, 1, 254, 1, 12, -1),
					1,
					0,
					1,
					0,
					114,
					4,
					0,
					2,
				),
				1,
				0,
				1,
				1,
				114,
				4,
				1,
				2,
			)
		} else {
			return xaR5xVex(xaR5xVex(a5, 1, 0, 1, 0, 114, 6, 0, 2), 1, 0, 1, 1, 114, 6, 1, 2)
		}
	}()
	a7 := xaR5xVsplat32(xaAsm(a6, vmovdquMy(4, outOff, 0), vmovdquMy(4, (outOff + 128), 1)), 12, 0, bias)
	a8 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVsplat32(a7, 2, 0, xaR5xP16(4433, 10703)), 1, 0, 1, 9, 245, 2, 2, -1),
			1,
			0,
			1,
			2,
			254,
			2,
			12,
			-1,
		),
		1,
		0,
		1,
		2,
		114,
		4,
		2,
		sh,
	)
	a9 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVsplat32(a8, 3, 0, xaR5xP16(-10704, 4433)), 1, 0, 1, 9, 245, 3, 3, -1),
			1,
			0,
			1,
			3,
			254,
			3,
			12,
			-1,
		),
		1,
		0,
		1,
		3,
		114,
		4,
		3,
		sh,
	)
	a10 := xaAsm(a9, vmovdquMy(4, (outOff + 64), 2), vmovdquMy(4, (outOff + 192), 3))
	a11 := xaR5xVex(
		xaR5xVex(
			xaR5xVdot8(a10, 4, 10, xaR5xP16(-11363, 9633), 11, xaR5xP16(-6436, 2260)),
			1,
			0,
			1,
			4,
			254,
			4,
			12,
			-1,
		),
		1,
		0,
		1,
		4,
		114,
		4,
		4,
		sh,
	)
	a12 := xaR5xVex(
		xaR5xVex(
			xaR5xVdot8(a11, 5, 10, xaR5xP16(9633, 2261), 11, xaR5xP16(-11362, 6437)),
			1,
			0,
			1,
			5,
			254,
			5,
			12,
			-1,
		),
		1,
		0,
		1,
		5,
		114,
		4,
		5,
		sh,
	)
	a13 := xaR5xVex(
		xaR5xVex(
			xaR5xVdot8(a12, 6, 10, xaR5xP16(-6436, -11362), 11, xaR5xP16(-2259, 9633)),
			1,
			0,
			1,
			6,
			254,
			6,
			12,
			-1,
		),
		1,
		0,
		1,
		6,
		114,
		4,
		6,
		sh,
	)
	a14 := xaR5xVex(
		xaR5xVex(
			xaR5xVdot8(a13, 7, 10, xaR5xP16(2260, 6437), 11, xaR5xP16(9633, 11363)),
			1,
			0,
			1,
			7,
			254,
			7,
			12,
			-1,
		),
		1,
		0,
		1,
		7,
		114,
		4,
		7,
		sh,
	)
	return xaAsm(
		a14,
		vmovdquMy(4, (outOff + 224), 4),
		vmovdquMy(4, (outOff + 160), 5),
		vmovdquMy(4, (outOff + 96), 6),
		vmovdquMy(4, (outOff + 32), 7),
		vzeroupper(),
	)
}

// Emit exact 100%-branchless, divide-free quantize+zigzag loop onto acc (rbx=rtab, [rbx+1024]=n2z, r12=buf32).
// local
func xaR5xFdctQuantExact(acc any) any {
	return xaAsm(
		acc,
		shlRi(6, 3),
		addRr(6, 7),
		movRr(12, 4),
		addRi(12, 128),
		xorRr(9, 9),
		xorRr(10, 10),
		label(2),
		movRm32(0, 12, 0),
		movsxRr(32, 0, 0),
		movRm(1, 8, 0),
		movRr(2, 0),
		sarRi(2, 63),
		xorRr(0, 2),
		subRr(0, 2),
		movRr(11, 1),
		shlRi(11, 2),
		addRr(0, 11),
		shrRi(0, 3),
		addRr(11, 3),
		movRm32(1, 11, 0),
		imulRr(0, 1),
		shrRi(0, 24),
		xorRr(0, 2),
		subRr(0, 2),
		movRr(11, 3),
		addRr(11, 9),
		movzxRm8(2, 11, 1024),
		movRr(11, 2),
		shlRi(11, 3),
		addRr(11, 6),
		movMr(11, 0, 0),
		movRr(11, 10),
		cmpRr(2, 10),
		cmovcc("g", 11, 2),
		cmpRi(0, 0),
		cmovcc("ne", 10, 11),
		addRi(12, 4),
		addRi(8, 8),
		addRi(9, 1),
		cmpRi(9, 64),
		jcc("b", 2),
		movMr(7, 0, 10),
	)
}

// Emit 16-store zeroing of 64 i64s at [r6 + 0..511] using zeroed ymm0.
// local
func xaR5xZero64qAvx(acc any, k any) any {
	if (k >= 16) {
		return acc
	} else {
		return xaR5xZero64qAvx(xaAsm(acc, vmovdquMy(6, (k * 32), 0)), (k + 1))
	}
}

// Emit AVX2 64-entry i64 range check (1 <= qp[0..63] <= 255) before mutating wsp; jumps to label 11 on OOB.
// local
func xaR5xFdctChkqAvx(acc any) any {
	a0 := xaR5xVex(
		xaR5xVex(xaR5xVex(xaAsm(acc, movRi(0, 1)), 1, 0, 0, 0, 110, 1, 0, -1), 2, 0, 1, 0, 89, 1, 1, -1),
		1,
		0,
		1,
		0,
		239,
		0,
		0,
		-1,
	)
	a1 := xaR5xVex(
		xaR5xVex(xaAsm(a0, movRi(0, 255)), 1, 0, 0, 0, 110, 2, 0, -1),
		2,
		0,
		1,
		0,
		89,
		2,
		2,
		-1,
	)
	a2 := xaAsm(a1, movRr(10, 8), movRi(9, 16), label("Lr5f_chkq_lp"), vmovdquYm(3, 10, 0))
	a3 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a2, 1, 0, 1, 3, 251, 4, 1, -1), 1, 0, 1, 2, 251, 5, 3, -1),
			1,
			0,
			1,
			4,
			235,
			4,
			5,
			-1,
		),
		1,
		0,
		1,
		0,
		235,
		0,
		4,
		-1,
	)
	a4 := xaAsm(a3, addRi(10, 32), subRi(9, 1), jcc("ne", "Lr5f_chkq_lp"))
	return xaAsm(xaR5xRaw(a4, []any{197, 253, 80, 192}), cmpRi(0, 0), jcc("ne", 11))
}

// Emit AVX2 8-wide zero-skip + vectorized vpgatherdd/vpmuludq exact quantize+zigzag.
// Expects rdi=wsp, rsi=coff, r8=qp, rbx=rtab, [rsp+128..383]=buf32; executes vzeroupper.
// local
func xaR5xFdctQuantAvx(acc any) any {
	a0 := xaR5xVex(
		xaAsm(acc, shlRi(6, 3), addRr(6, 7), movRr(12, 4), addRi(12, 128), xorRr(9, 9), xorRr(10, 10)),
		1,
		0,
		1,
		0,
		239,
		0,
		0,
		-1,
	)
	a1 := xaAsm(
		xaR5xZero64qAvx(a0, 0),
		label(8),
		vmovdquYm(1, 12, 0),
		vmovdquYm(3, 8, 0),
		vmovdquYm(4, 8, 32),
	)
	a2 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(xaR5xVex(a1, 2, 0, 1, 0, 30, 2, 1, -1), 1, 0, 1, 0, 112, 3, 3, 8),
							1,
							0,
							1,
							0,
							112,
							4,
							4,
							8,
						),
						3,
						1,
						1,
						0,
						0,
						3,
						3,
						216,
					),
					3,
					1,
					1,
					0,
					0,
					4,
					4,
					216,
				),
				3,
				0,
				1,
				3,
				56,
				3,
				4,
				1,
			),
			1,
			0,
			1,
			5,
			114,
			6,
			3,
			2,
		),
		1,
		0,
		1,
		5,
		102,
		4,
		2,
		-1,
	)
	a3 := xaAsm(xaR5xRaw(a2, []any{197, 252, 80, 196}), xorRi(0, 255), cmpRi(0, 0), jcc("e", 10))
	a4 := xaR5xRaw(
		xaR5xVex(
			xaR5xVex(xaR5xVex(a3, 1, 0, 1, 2, 254, 2, 5, -1), 1, 0, 1, 2, 114, 2, 2, 3),
			1,
			0,
			1,
			7,
			118,
			7,
			7,
			-1,
		),
		[]any{196, 226, 69, 144, 52, 155},
	)
	a5 := xaR5xVex(
		xaR5xVex(
			xaR5xVex(
				xaR5xVex(
					xaR5xVex(
						xaR5xVex(
							xaR5xVex(
								xaR5xVex(xaR5xVex(a4, 1, 0, 1, 2, 244, 5, 6, -1), 1, 0, 1, 5, 115, 2, 5, 24),
								1,
								0,
								1,
								2,
								115,
								3,
								2,
								4,
							),
							1,
							0,
							1,
							6,
							115,
							3,
							6,
							4,
						),
						1,
						0,
						1,
						2,
						244,
						2,
						6,
						-1,
					),
					1,
					0,
					1,
					2,
					115,
					2,
					2,
					24,
				),
				1,
				0,
				1,
				2,
				115,
				7,
				2,
				4,
			),
			1,
			0,
			1,
			5,
			235,
			2,
			2,
			-1,
		),
		2,
		0,
		1,
		2,
		10,
		2,
		1,
		-1,
	)
	a6 := xaAsm(a5, vmovdquMy(4, 16, 2), label(9))
	a7 := xaAsm(
		xaR5xRaw(a6, []any{72, 15, 188, 208}),
		movRr(11, 0),
		subRi(11, 1),
		andRr(0, 11),
		movRr(11, 2),
		shlRi(11, 2),
		addRr(11, 4),
		movRm32(1, 11, 16),
		movsxRr(32, 1, 1),
		movRr(11, 2),
		addRr(11, 9),
		addRr(11, 3),
		movzxRm8(2, 11, 1024),
		movRr(11, 2),
		shlRi(11, 3),
		addRr(11, 6),
		movMr(11, 0, 1),
		movRr(11, 10),
		cmpRr(2, 10),
		cmovcc("g", 11, 2),
		cmpRi(1, 0),
		cmovcc("ne", 10, 11),
		cmpRi(0, 0),
		jcc("ne", 9),
		label(10),
		addRi(12, 32),
		addRi(8, 64),
		addRi(9, 8),
		cmpRi(9, 64),
		jcc("b", 8),
		movMr(7, 0, 10),
		vzeroupper(),
	)
	return a7
}

// Emit `rt_r5_fdct8x8_hw(rdi=wsp, rsi=coff|(avx2<<32), rdx=sp, rcx=stride, r8=qp, r9=rtab) -> rax=1/-1`.
// Stack layout (2 pushes + 392B = 408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
// local
func xaR5xFdct8x8Ir() any {
	a00 := xaAsm(
		nil,
		label("rt_r5_fdct8x8_hw"),
		push(3),
		push(12),
		subRi(4, 392),
		movRr(3, 9),
		movRr(12, 6),
		shrRi(12, 32),
		movRi(0, 4294967295),
		andRr(6, 0),
		cmpRi(12, 0),
		jcc("e", "Lr5f_load"),
	)
	a0 := xaR5xSplat32(
		xaAsm(
			xaR5xFdctChkqAvx(a00),
			vzeroupper(),
			label("Lr5f_load"),
			pxorXx(7, 7),
			xorRr(9, 9),
			movRr(10, 4),
		),
		6,
		0,
		8388736,
	)
	a1 := xaR5xSse2(xaR5xSse2(xaR5xMovqXm(xaAsm(a0, label(1)), 0, 2, 0), 96, 0, 7), 249, 0, 6)
	a2 := xaAsm(a1, movdquMx(10, 0, 0), addRr(2, 1), addRi(10, 16), addRi(9, 1), cmpRi(9, 8), jcc("b", 1))
	a3 := xaAsm(xaR5xTr8x8I16(a2, 0, 0), cmpRi(12, 0), jcc("ne", 6))
	a4 := xaR5xFdct4col(xaR5xFdct4col(a3, 0, 128, nil, nil), 0, 128, true, nil)
	a5 := xaR5xTr8x8I16(xaR5xPackI32I16(a4, 128, 0, 0), 0, 0)
	a6 := xaR5xFdct4col(xaR5xFdct4col(a5, 0, 128, nil, true), 0, 128, true, true)
	a7 := xaAsm(xaR5xFdctQuantExact(a6), jmp(7))
	av1 := xaR5xFdct8colAvx(xaAsm(a7, label(6)), 0, 128, nil)
	av2 := xaR5xTr8x8I16(xaR5xPackI32I16(av1, 128, 0, 0), 0, 0)
	av3 := xaR5xFdct8colAvx(av2, 0, 128, true)
	av4 := xaR5xFdctQuantAvx(av3)
	return reverse(
		xaAsm(
			av4,
			label(7),
			movRi(0, 1),
			addRi(4, 392),
			pop(12),
			pop(3),
			ret(),
			label(11),
			vzeroupper(),
			movRi(0, -1),
			addRi(4, 392),
			pop(12),
			pop(3),
			ret(),
		),
	)
}

// Compute unsigned byte |a - b| into `dst` using scratch `tmp` (clobbers dst, tmp).
// local
func xaR5xLpfAdiff(acc any, dst any, a any, b any, tmp any) any {
	return xaR5xSse2(
		xaR5xSse2(xaR5xSse2(xaAsm(acc, movdqaXx(dst, a), movdqaXx(tmp, b)), 216, dst, b), 216, tmp, a),
		235,
		dst,
		tmp,
	)
}

// Compute `s8_to_u8` / `u8_to_s8` XOR 0x80 on xmm `r` with `xmm15 = 0x80..80`.
// local
func xaR5xLpfXor80(acc any, r any) any {
	return xaR5xSse2(acc, 239, r, 15)
}

// Emit core VP8 normal filter on 16 (or 8) parallel lanes in xmm0..xmm7 (p3,p2,p1,p0,q0,q1,q2,q3).
// Expects r10=is_mb, r8=thresh2, r9=lim, r11=hev; writes nonhev_mask_bits to [rsp+80]; jumps to lskip if mask==0.
// Clobbers xmm8..xmm15, rax.
func xaR5xLpfCore(acc any, lskip any, linner any, eightOnly any) any {
	a0 := xaAsm(acc, pxorXx(14, 14), leaRip(0, "Lr5v_lpf_consts"), movdquXm(15, 0, 0))
	a1 := xaR5xLpfAdiff(xaR5xLpfAdiff(a0, 8, 2, 3, 13), 9, 4, 5, 13)
	a2 := xaR5xSse2(xaAsm(a1, movdqaXx(10, 8)), 222, 10, 9)
	a4 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse38(xaR5xSse2(xaAsm(a2, movdqaXx(11, 10)), 110, 12, 11), 0, 12, 14),
			216,
			11,
			12,
		),
		116,
		11,
		14,
	)
	a5 := xaAsm(xaR5xSse2(xaR5xSse2(a4, 116, 12, 12), 239, 11, 12), movdquMx(4, 0, 11))
	a6 := xaR5xSse2(xaR5xLpfAdiff(a5, 8, 1, 2, 13), 222, 10, 8)
	a7 := xaR5xSse2(xaR5xLpfAdiff(a6, 8, 5, 6, 13), 222, 10, 8)
	a8 := xaR5xSse2(xaR5xLpfAdiff(a7, 8, 0, 1, 13), 222, 10, 8)
	a9 := xaR5xSse2(xaR5xLpfAdiff(a8, 8, 6, 7, 13), 222, 10, 8)
	a10 := xaR5xSse2(xaR5xSse2(xaR5xSse38(xaR5xSse2(a9, 110, 12, 9), 0, 12, 14), 216, 10, 12), 116, 10, 14)
	a11 := xaR5xLpfAdiff(xaR5xLpfAdiff(a10, 8, 3, 4, 13), 9, 2, 5, 13)
	a16 := func() any {
		f0 := xaAsm(a11, cmpRi(8, 509), jcc("a", (linner + 10)), movdquXm(13, 0, 16))
		f1 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSseImm(f0, 113, 2, 9, 1), 219, 9, 13), 220, 8, 8), 220, 8, 9)
		f2 := xaR5xSse2(
			xaR5xSse2(
				xaR5xSse38(xaR5xSse2(xaAsm(f1, movRr(0, 8), shrRi(0, 1)), 110, 12, 0), 0, 12, 14),
				216,
				8,
				12,
			),
			116,
			8,
			14,
		)
		f3 := xaAsm(
			f2,
			movdqaXx(11, 8),
			jmp((linner + 11)),
			label((linner + 10)),
			movRr(0, 8),
			addRi(0, 1),
			imulRri(0, 0, 65537),
		)
		s1 := xaAsm(xaR5xSse2(f3, 110, 12, 0), pshufdXxi(12, 12, 0), movdqaXx(11, 8), movdqaXx(13, 9))
		s2 := xaR5xSse2(
			xaR5xSse2(
				xaR5xSseImm(xaR5xSse2(xaR5xSse2(s1, 96, 11, 14), 96, 13, 14), 113, 6, 11, 2),
				253,
				11,
				13,
			),
			101,
			12,
			11,
		)
		s3 := xaR5xSse2(
			xaAsm(s2, movdqaXx(11, 12), movRr(0, 8), addRi(0, 1), imulRri(0, 0, 65537)),
			110,
			13,
			0,
		)
		s4 := xaR5xSse2(
			xaR5xSse2(
				xaR5xSseImm(
					xaR5xSse2(xaR5xSse2(xaAsm(s3, pshufdXxi(13, 13, 0)), 104, 8, 14), 104, 9, 14),
					113,
					6,
					8,
					2,
				),
				253,
				8,
				9,
			),
			101,
			13,
			8,
		)
		return xaAsm(xaR5xSse2(s4, 99, 11, 13), label((linner + 11)))
	}()
	a17a := xaR5xSse2(a16, 219, 10, 11)
	a17b := func() any {
		if alTruthy(eightOnly) {
			return xaR5xRaw(a17a, []any{243, 69, 15, 126, 210})
		} else {
			return xaAsm(
				xaR5xRaw(
					xaAsm(a17a, movRm(0, 4, 64), cmpRi(0, 8), jcc("ne", (linner + 2))),
					[]any{243, 69, 15, 126, 210},
				),
				label((linner + 2)),
			)
		}
	}()
	a17 := xaR5xSse2(
		xaAsm(
			xaR5xSse2(xaR5xSse2(xaAsm(a17b, movdquXm(12, 4, 0)), 223, 12, 10), 215, 0, 12),
			movMr(4, 80, 0),
		),
		215,
		0,
		10,
	)
	a18 := xaAsm(a17, movdquMx(4, 16, 10), cmpRi(0, 0), jcc("e", lskip))
	a19a := xaR5xSse2(
		xaR5xLpfXor80(xaR5xLpfXor80(xaAsm(a18, movdqaXx(8, 2), movdqaXx(9, 5)), 8), 9),
		232,
		8,
		9,
	)
	a19 := xaAsm(
		xaR5xSse2(xaAsm(a19a, cmpRi(10, 0), jcc("ne", (linner + 20)), movdquXm(12, 4, 0)), 219, 8, 12),
		label((linner + 20)),
	)
	a21b := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSse2(
						xaR5xLpfXor80(xaR5xLpfXor80(xaAsm(a19, movdqaXx(11, 4), movdqaXx(13, 3)), 11), 13),
						232,
						11,
						13,
					),
					236,
					8,
					11,
				),
				236,
				8,
				11,
			),
			236,
			8,
			11,
		),
		219,
		8,
		10,
	)
	a23 := xaR5xSse2(
		xaR5xSse2(
			xaAsm(
				a21b,
				leaRip(0, "Lr5v_lpf_consts"),
				movdquXm(12, 0, 32),
				movdquXm(13, 0, 48),
				movdqaXx(11, 8),
				movdqaXx(10, 8),
			),
			236,
			11,
			12,
		),
		236,
		10,
		13,
	)
	a25 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaR5xSseImm(
						xaR5xSseImm(
							xaR5xLpfXor80(xaR5xLpfXor80(xaAsm(a23, movdquXm(12, 0, 64), movdquXm(13, 0, 80)), 11), 10),
							113,
							2,
							11,
							3,
						),
						113,
						2,
						10,
						3,
					),
					219,
					11,
					12,
				),
				219,
				10,
				12,
			),
			248,
			11,
			13,
		),
		248,
		10,
		13,
	)
	a26 := xaAsm(a25, cmpRi(10, 0), jcc("e", linner), movdquMx(4, 32, 11), movdquMx(4, 48, 10))
	a28 := xaR5xSseImm(
		xaR5xSseImm(
			xaR5xSse2(
				xaR5xSse2(
					xaAsm(xaR5xSse2(xaAsm(a26, movdquXm(12, 4, 0)), 223, 12, 8), movdqaXx(10, 12), movdqaXx(11, 12)),
					96,
					10,
					10,
				),
				104,
				11,
				11,
			),
			113,
			4,
			10,
			8,
		),
		113,
		4,
		11,
		8,
	)
	a29 := xaR5xSplat32(xaR5xSplat32(a28, 14, 0, 4128831), 13, 0, 1769499)
	a30 := xaR5xSse2(
		xaR5xSseImm(
			xaR5xSseImm(
				xaR5xSse2(
					xaR5xSse2(
						xaR5xSse2(xaR5xSse2(xaAsm(a29, movdqaXx(8, 10), movdqaXx(9, 11)), 213, 8, 13), 213, 9, 13),
						253,
						8,
						14,
					),
					253,
					9,
					14,
				),
				113,
				4,
				8,
				7,
			),
			113,
			4,
			9,
			7,
		),
		99,
		8,
		9,
	)
	a31 := xaR5xSse2(
		xaR5xSse2(xaAsm(a30, movdquXm(12, 4, 0), movdquXm(13, 4, 48)), 219, 13, 12),
		235,
		13,
		8,
	)
	a32 := xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a31, 3), 236, 3, 13), 3)
	a33 := xaR5xSse2(xaR5xSse2(xaAsm(a32, movdquXm(13, 4, 32)), 219, 13, 12), 235, 13, 8)
	a34 := xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a33, 4), 232, 4, 13), 4)
	a35 := xaR5xSplat32(a34, 13, 0, 1179666)
	a36 := xaR5xSse2(
		xaR5xSseImm(
			xaR5xSseImm(
				xaR5xSse2(
					xaR5xSse2(
						xaR5xSse2(xaR5xSse2(xaAsm(a35, movdqaXx(8, 10), movdqaXx(9, 11)), 213, 8, 13), 213, 9, 13),
						253,
						8,
						14,
					),
					253,
					9,
					14,
				),
				113,
				4,
				8,
				7,
			),
			113,
			4,
			9,
			7,
		),
		99,
		8,
		9,
	)
	a37 := xaR5xLpfXor80(
		xaR5xSse2(
			xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a36, 2), 236, 2, 8), 2), 5),
			232,
			5,
			8,
		),
		5,
	)
	a38 := xaR5xSplat32(a37, 13, 0, 589833)
	a39 := xaR5xSse2(
		xaR5xSseImm(
			xaR5xSseImm(
				xaR5xSse2(
					xaR5xSse2(
						xaR5xSse2(xaR5xSse2(xaAsm(a38, movdqaXx(8, 10), movdqaXx(9, 11)), 213, 8, 13), 213, 9, 13),
						253,
						8,
						14,
					),
					253,
					9,
					14,
				),
				113,
				4,
				8,
				7,
			),
			113,
			4,
			9,
			7,
		),
		99,
		8,
		9,
	)
	a40 := xaR5xLpfXor80(
		xaR5xSse2(
			xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a39, 1), 236, 1, 8), 1), 6),
			232,
			6,
			8,
		),
		6,
	)
	a41 := xaAsm(a40, jmp((linner + 1)), label(linner))
	a42 := xaR5xLpfXor80(
		xaR5xSse2(
			xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a41, 3), 236, 3, 10), 3), 4),
			232,
			4,
			11,
		),
		4,
	)
	a49 := xaR5xSse2(
		xaR5xSse2(
			xaR5xSseImm(
				xaR5xSse2(
					xaR5xLpfXor80(
						xaAsm(
							xaR5xSse2(xaAsm(a42, movdquXm(10, 4, 0)), 223, 10, 11),
							movdquXm(12, 0, 96),
							movdquXm(13, 0, 16),
							movdquXm(14, 0, 112),
						),
						10,
					),
					252,
					10,
					12,
				),
				113,
				2,
				10,
				1,
			),
			219,
			10,
			13,
		),
		248,
		10,
		14,
	)
	a54 := xaR5xLpfXor80(
		xaR5xSse2(
			xaR5xLpfXor80(xaR5xLpfXor80(xaR5xSse2(xaR5xLpfXor80(a49, 2), 236, 2, 10), 2), 5),
			232,
			5,
			10,
		),
		5,
	)
	return xaAsm(a54, label((linner + 1)))
}

// Transpose 8x8 u8 in xmm0..xmm7 in-place (clobbers xmm8..xmm15).
func xaR5xTr8x8U8(acc any) any {
	a0 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(acc, 96, 0, 1), 96, 2, 3), 96, 4, 5), 96, 6, 7)
	a1 := xaAsm(a0, movdqaXx(8, 0), movdqaXx(9, 4))
	a2 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a1, 97, 0, 2), 105, 8, 2), 97, 4, 6), 105, 9, 6)
	a3 := xaAsm(a2, movdqaXx(1, 0), movdqaXx(2, 8), movdqaXx(3, 8))
	a4 := xaR5xSse2(xaR5xSse2(xaR5xSse2(xaR5xSse2(a3, 98, 0, 4), 106, 1, 4), 98, 2, 9), 106, 3, 9)
	return xaR5xSse2(
		xaR5xSse2(
			xaR5xSse2(
				xaR5xSse2(
					xaAsm(
						a4,
						movdqaXx(4, 2),
						movdqaXx(6, 3),
						movdqaXx(2, 1),
						movdqaXx(1, 0),
						movdqaXx(3, 2),
						movdqaXx(5, 4),
						movdqaXx(7, 6),
					),
					109,
					1,
					0,
				),
				109,
				3,
				2,
			),
			109,
			5,
			4,
		),
		109,
		7,
		6,
	)
}

// Load 8 qwords from [rcx + r*rdx] into lo64 (`hi=nil`) or hi64 (`hi=t`, movhpd `66 0F 16 /r`) of xmm0..xmm7.
func xaR5xLpfLd8(acc any, r any, hi any) any {
	if (r >= 8) {
		return acc
	} else {
		a0 := func() any { if alTruthy(hi) { return xaR5xRaw(acc, []any{102, 15, 22, ((r * 8) + 1)}) }; return xaR5xMovqXm(acc, r, 1, 0) }()
		return xaR5xLpfLd8(xaAsm(a0, addRr(1, 2)), (r + 1), hi)
	}
}

// Emit `movhpd [rcx], xmm_r` (`66 0F 17 /r`, stores hi64 of xmm0..7 directly to [rcx]).
func xaR5xMovhpdMx(acc any, r any) any {
	return xaR5xRaw(acc, []any{102, 15, 23, ((r * 8) + 1)})
}

// Save/load/merge 8 qwords between xmm0..xmm7 and [rcx+0..56] (rcx = rsp+104, disp8 <= 56, base!=rsp!) for 1-pass V-16 LPF.
func xaR5xLpfQ8(acc any, op any, r any) any {
	if (r >= 8) {
		return acc
	} else {
		off := (r * 8)
		return xaR5xLpfQ8(
			func() any {
				if (op == 0) {
					return xaR5xMovqMx(acc, 1, off, r)
				} else if (op == 1) {
					return xaAsm(xaR5xSse2(xaR5xMovqXm(acc, 8, 1, off), 108, 8, r), movdqaXx(r, 8))
				} else if (op == 2) {
					return xaR5xMovqMx(xaAsm(acc, pshufdXxi(8, r, 78)), 1, off, 8)
				} else {
					return xaR5xMovqXm(acc, r, 1, off)
				}
			}(),
			op,
			(r + 1),
		)
	}
}

// Emit `rt_r5_vp8_lpf_hw(rdi=mcm, rsi=dp, rdx=stride, rcx=blh) -> rax=cnt`.
// Unified 1-pass 16-lane SSE2 lpf-core shared by H-16, H-8, V-16 (all 16 rows in 1 core pass!), and V-8!
// Stack (168B = 8 mod 16): [0]=hev, [16]=fmask, [32]=a1_h, [48]=a2_h, [64]=cnt, [72]=v_rem, [80]=nonhev, [104..167]=v16_q8.
// local
func xaR5xVp8LpfIr() any {
	a0 := xaAsm(
		nil,
		label("rt_r5_vp8_lpf_hw"),
		movRr(0, 7),
		andRi(0, 65536),
		cmpRi(0, 0),
		jcc("e", "Lr5v_lpf_go"),
		movRr(0, 7),
		andRi(0, 131072),
		cmpRi(0, 0),
		jcc("e", "Lr5v_dis_res"),
		movRr(0, 7),
		andRi(0, 262144),
		cmpRi(0, 0),
		jcc("e", "Lr5v_dis_idct"),
		movRr(11, 7),
		shrRi(11, 19),
		jmp("Lr5v_vp8_row_recon"),
		label("Lr5v_dis_idct"),
		movRr(0, 7),
		andRi(0, 524288),
		cmpRi(0, 0),
		jcc("e", "Lr5v_dis_idct_go"),
		movRr(11, 7),
		shrRi(11, 20),
		jmp("Lr5v_lpf_plane"),
		label("Lr5v_dis_idct_go"),
		movRr(11, 7),
		shrRi(11, 20),
		jmp("Lr5v_vp8_idct"),
		label("Lr5v_dis_res"),
		movRr(0, 7),
		andRi(0, 262144),
		cmpRi(0, 0),
		jcc("e", "Lr5v_dis_one"),
		movRr(11, 7),
		shrRi(11, 19),
		jmp("Lr5v_vp8_row_res"),
		label("Lr5v_dis_one"),
		movRr(0, 7),
		andRi(0, 524288),
		cmpRi(0, 0),
		jcc("e", "Lr5v_dis_mb"),
		movRr(11, 7),
		shrRi(11, 20),
		jmp("Lr5v_vp8_p0_row"),
		label("Lr5v_dis_mb"),
		movRr(11, 7),
		shrRi(11, 20),
		jmp("Lr5v_vp8_res"),
		label("Lr5v_lpf_go"),
		subRi(4, 168),
		movRr(10, 7),
		shrRi(10, 4),
		andRi(10, 255),
		movMr(4, 64, 10),
		movRr(8, 1),
		shrRi(8, 16),
		andRi(8, 255),
		shlRi(8, 1),
		addRi(8, 1),
		movRr(9, 1),
		shrRi(9, 8),
		andRi(9, 255),
		movRr(11, 1),
		andRi(11, 255),
		andRi(7, 15),
		movRr(10, 7),
		cmpRi(10, 2),
		movRi(0, 0),
		movRi(1, 1),
		cmovcc("b", 0, 1),
		movRr(10, 0),
		testRi(7, 1),
		jcc("ne", 10),
		movRr(1, 6),
		subRr(1, 2),
		subRr(1, 2),
		subRr(1, 2),
		subRr(1, 2),
		movRm(0, 4, 64),
		cmpRi(0, 16),
		jcc("ne", 2),
		movdquXm(0, 1, 0),
		addRr(1, 2),
		movdquXm(1, 1, 0),
		addRr(1, 2),
		movdquXm(2, 1, 0),
		addRr(1, 2),
		movdquXm(3, 1, 0),
		addRr(1, 2),
		movdquXm(4, 1, 0),
		addRr(1, 2),
		movdquXm(5, 1, 0),
		addRr(1, 2),
		movdquXm(6, 1, 0),
		addRr(1, 2),
		movdquXm(7, 1, 0),
		jmp(3),
		label(2),
	)
	a0h := xaR5xLpfLd8(
		xaAsm(
			xaR5xLpfLd8(a0, 0, nil),
			movRm(0, 4, 64),
			cmpRi(0, 17),
			jcc("ne", 3),
			movRr(1, 2),
			shlRi(1, 4),
			movRr(0, 2),
			shlRi(0, 2),
			addRr(1, 0),
			addRr(1, 6),
		),
		0,
		true,
	)
	a2 := xaR5xLpfCore(xaAsm(a0h, label(3)), 29, 4, nil)
	a3 := xaAsm(
		a2,
		testRi(7, 1),
		jcc("ne", 22),
		movRr(1, 6),
		subRr(1, 2),
		subRr(1, 2),
		subRr(1, 2),
		movRm(0, 4, 64),
		cmpRi(0, 16),
		jcc("ne", 19),
		movRm(0, 4, 80),
		cmpRi(0, 0),
		jcc("e", 20),
		cmpRi(10, 0),
		jcc("e", 7),
		movdquMx(1, 0, 1),
		label(7),
		addRr(1, 2),
		movdquMx(1, 0, 2),
		addRr(1, 2),
		movdquMx(1, 0, 3),
		addRr(1, 2),
		movdquMx(1, 0, 4),
		addRr(1, 2),
		movdquMx(1, 0, 5),
		addRr(1, 2),
		cmpRi(10, 0),
		jcc("e", 29),
		movdquMx(1, 0, 6),
		jmp(29),
		label(20),
		addRr(1, 2),
		addRr(1, 2),
		movdquMx(1, 0, 3),
		addRr(1, 2),
		movdquMx(1, 0, 4),
		jmp(29),
		label(19),
		movRm(0, 4, 80),
		cmpRi(0, 0),
		jcc("e", 21),
		cmpRi(10, 0),
		jcc("e", 8),
	)
	a4a := xaR5xMovqMx(
		xaAsm(
			xaR5xMovqMx(
				xaAsm(
					xaR5xMovqMx(
						xaAsm(
							xaR5xMovqMx(
								xaAsm(xaR5xMovqMx(xaAsm(xaR5xMovqMx(a3, 1, 0, 1), label(8), addRr(1, 2)), 1, 0, 2), addRr(1, 2)),
								1,
								0,
								3,
							),
							addRr(1, 2),
						),
						1,
						0,
						4,
					),
					addRr(1, 2),
				),
				1,
				0,
				5,
			),
			addRr(1, 2),
			cmpRi(10, 0),
			jcc("e", 11),
		),
		1,
		0,
		6,
	)
	a4b := xaR5xMovqMx(
		xaAsm(
			xaR5xMovqMx(xaAsm(a4a, jmp(11), label(21), addRr(1, 2), addRr(1, 2)), 1, 0, 3),
			addRr(1, 2),
		),
		1,
		0,
		4,
	)
	a4c := xaR5xMovhpdMx(
		xaAsm(
			xaR5xMovhpdMx(
				xaAsm(
					xaR5xMovhpdMx(
						xaAsm(
							xaR5xMovhpdMx(
								xaAsm(
									xaR5xMovhpdMx(
										xaAsm(
											xaR5xMovhpdMx(
												xaAsm(
													a4b,
													label(11),
													movRm(0, 4, 64),
													cmpRi(0, 17),
													jcc("ne", 29),
													movRr(1, 2),
													shlRi(1, 4),
													movRr(0, 2),
													shlRi(0, 2),
													addRr(1, 0),
													addRr(1, 2),
													addRr(1, 6),
													movRm(0, 4, 80),
													cmpRi(0, 0),
													jcc("e", 13),
													cmpRi(10, 0),
													jcc("e", 12),
												),
												1,
											),
											label(12),
											addRr(1, 2),
										),
										2,
									),
									addRr(1, 2),
								),
								3,
							),
							addRr(1, 2),
						),
						4,
					),
					addRr(1, 2),
				),
				5,
			),
			addRr(1, 2),
			cmpRi(10, 0),
			jcc("e", 29),
		),
		6,
	)
	a4 := xaR5xMovhpdMx(
		xaAsm(xaR5xMovhpdMx(xaAsm(a4c, jmp(29), label(13), addRr(1, 2), addRr(1, 2)), 3), addRr(1, 2)),
		4,
	)
	a5 := xaAsm(
		xaR5xTr8x8U8(xaR5xLpfLd8(xaAsm(a4, jmp(29), label(10), movRr(1, 6), subRi(1, 4)), 0, nil)),
		movRm(0, 4, 64),
		cmpRi(0, 8),
		jcc("e", 3),
		movRr(1, 4),
		addRi(1, 104),
	)
	a6 := xaAsm(
		xaR5xLpfQ8(
			xaAsm(
				xaR5xTr8x8U8(
					xaR5xLpfLd8(
						xaAsm(
							xaR5xLpfQ8(a5, 0, 0),
							movRr(1, 2),
							shlRi(1, 3),
							movRm(0, 4, 64),
							cmpRi(0, 17),
							jcc("ne", 16),
							movRr(0, 1),
							addRr(1, 0),
							addRr(1, 0),
							label(16),
							addRr(1, 6),
							subRi(1, 4),
						),
						0,
						nil,
					),
				),
				movRr(1, 4),
				addRi(1, 104),
			),
			1,
			0,
		),
		jmp(3),
	)
	a7mb := xaAsm(
		xaR5xLpfQ8(
			xaAsm(a6, label(22), movRm(0, 4, 64), cmpRi(0, 8), jcc("e", 23), movRr(1, 4), addRi(1, 104)),
			2,
			0,
		),
		movRi(0, 2),
		movMr(4, 72, 0),
		jmp(25),
		label(23),
		movRi(0, 1),
		movMr(4, 72, 0),
		label(25),
	)
	a8 := xaR5xLpfVstoreMb(xaAsm(xaR5xTr8x8U8(a7mb), movRr(1, 6), subRi(1, 4)), 0)
	a9 := xaAsm(
		xaR5xLpfQ8(
			xaAsm(
				a8,
				movRm(0, 4, 72),
				subRi(0, 1),
				movMr(4, 72, 0),
				jcc("e", 29),
				movRr(0, 2),
				shlRi(0, 3),
				movRm(1, 4, 64),
				cmpRi(1, 17),
				jcc("ne", 28),
				movRr(1, 0),
				addRr(0, 1),
				addRr(0, 1),
				label(28),
				addRr(6, 0),
				movRr(1, 4),
				addRi(1, 104),
			),
			3,
			0,
		),
		jmp(25),
	)
	return reverse(xaR5xVp8LpfPlaneOnto(xaR5xVp8P0RowOnto(xaR5xVp8RowReconOnto(xaR5xVp8RowResOnto(xaR5xVp8IdctOnto(xaR5xVp8ResOnto(xaAsm(a9, label(29), movRm(0, 4, 64), addRi(4, 168), ret()))))))))
}

// Store 8 transposed V-chunk rows from xmm0..xmm7 as 8-byte movq at [rcx] (rcx = edge - 4; p3/q3 untouched -> 0 STLF!).
func xaR5xLpfVstoreMb(acc any, r any) any {
	if (r >= 8) {
		return acc
	} else {
		return xaR5xLpfVstoreMb(xaAsm(xaR5xMovqMx(acc, 1, 0, r), addRr(1, 2)), (r + 1))
	}
}

// Repeat byte `b` 16 times onto `acc` for static 128-bit SIMD constant tables.
// local
func xaR5vRep16(b any, k any, acc any) any {
	if (k >= 16) {
		return acc
	} else {
		return xaR5vRep16(b, (k + 1), alCons(b, acc))
	}
}

// Build packed 128-bit-per-entry constant block from byte list `bs`.
// local
func xaR5vLpfConstsStr(bs any, acc any) any {
	if (bs == nil) {
		return xaMdBytesLoop(reverse(acc), nil)
	} else {
		return xaR5vLpfConstsStr(alTail(bs), xaR5vRep16(alHead(bs), 0, acc))
	}
}

// Emit 256-byte SSSE3 `pshufb` mask table `Lr5pf_shuf`, 128-byte `Lr5v_lpf_consts`, and 16-byte `Lr5vf_fl16` into static data.
func xaR5xVp8P4ShufData(cmod any) any {
	__th_1 := cmod
	__th_2 := xaCmodEmitData([]any{50}, __th_1)
	__th_3 := xaCmodEmitData([]any{0, "Lr5pf_shuf"}, __th_2)
	__th_4 := xaCmodEmitData(
		[]any{
			48,
			xaMdBytesLoop(
				[]any{
					5,
					6,
					7,
					8,
					5,
					6,
					7,
					8,
					5,
					6,
					7,
					8,
					5,
					6,
					7,
					8,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					3,
					3,
					3,
					3,
					2,
					2,
					2,
					2,
					1,
					1,
					1,
					1,
					0,
					0,
					0,
					0,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					4,
					5,
					6,
					7,
					3,
					4,
					5,
					6,
					2,
					3,
					4,
					5,
					1,
					2,
					3,
					4,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					4,
					5,
					6,
					7,
					3,
					128,
					128,
					128,
					2,
					4,
					5,
					6,
					5,
					6,
					7,
					8,
					128,
					128,
					128,
					128,
					128,
					5,
					6,
					7,
					128,
					128,
					128,
					128,
					6,
					7,
					8,
					9,
					7,
					8,
					9,
					10,
					8,
					9,
					10,
					11,
					9,
					10,
					11,
					12,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					6,
					7,
					8,
					9,
					128,
					128,
					128,
					10,
					7,
					8,
					9,
					11,
					6,
					7,
					8,
					9,
					128,
					128,
					128,
					128,
					7,
					8,
					9,
					128,
					128,
					128,
					128,
					128,
					128,
					4,
					5,
					6,
					128,
					3,
					128,
					4,
					128,
					2,
					128,
					3,
					128,
					1,
					128,
					2,
					4,
					128,
					128,
					128,
					3,
					128,
					4,
					128,
					2,
					128,
					3,
					128,
					1,
					128,
					2,
					128,
					128,
					2,
					128,
					1,
					128,
					1,
					128,
					0,
					128,
					0,
					128,
					128,
					128,
					128,
					128,
					128,
					3,
					128,
					2,
					128,
					2,
					128,
					1,
					128,
					1,
					128,
					0,
					0,
					0,
					0,
					0,
					0,
				},
				nil,
			),
		},
		__th_3,
	)
	__th_5 := xaCmodEmitData([]any{0, "Lr5v_lpf_consts"}, __th_4)
	__th_6 := xaCmodEmitData([]any{48, xaR5vLpfConstsStr([]any{128, 127, 4, 3, 31, 16, 1, 64}, nil)}, __th_5)
	__th_7 := xaCmodEmitData([]any{0, "Lr5vf_fl16"}, __th_6)
	__th_8 := xaCmodEmitData(
		[]any{
			48,
			xaMdBytesLoop([]any{4, 6, 6, 2, 37, 39, 39, 35, 69, 71, 71, 67, 101, 103, 103, 99}, nil),
		},
		__th_7,
	)
	__th_9 := xaCmodEmitData([]any{0, "Lr5v_ntu_tab"}, __th_8)
	return xaCmodEmitData(
		[]any{
			48,
			xaMdBytesLoop(
				[]any{
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					1,
					128,
					128,
					128,
					128,
					128,
					128,
					128,
					1,
					2,
					4,
					8,
					16,
					32,
					64,
					128,
					1,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					11,
					4,
					0,
					4,
					0,
					4,
					0,
					4,
					0,
					4,
					0,
					4,
					0,
					4,
					0,
					4,
					0,
				},
				nil,
			),
		},
		__th_9,
	)
}

// Dispatch R5 hand-assembled x86-64 SysV `x64-hw-leaf` routines by name (returns nil if not an R5 leaf).
func xaX64R5MediaLeafIr(fname any) any {
	if alEqual(fname, "rt_r5_png_unfilter_hw") {
		return xaR5xPngUnfilterIr()
	} else if alEqual(fname, "rt_r5_vp8l_xform_hw") {
		return xaR5xVp8lXformIr()
	} else if alEqual(fname, "rt_r5_idct8x8_hw") {
		return xaR5xIdct8x8Ir()
	} else if alEqual(fname, "rt_r5_fdct8x8_hw") {
		return xaR5xFdct8x8Ir()
	} else if alEqual(fname, "rt_r5_vp8_lpf_hw") {
		return xaR5xVp8LpfIr()
	} else {
		return nil
	}
}

