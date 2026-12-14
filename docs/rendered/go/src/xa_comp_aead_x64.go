// [Alien pure view (go) | 276 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
// local
func xaAeadEmitBytes(acc any, bs any) any {
	return xaAsm(acc, ascii(xaMdBytesLoop(bs, nil)))
}

// Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
// local
func xaAeadStoreU32s(acc any, tmp any, off any, ws any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaAeadStoreU32s(
			xaAsm(acc, movRi(tmp, alHead(ws)), movMr32(4, off, tmp)),
			tmp,
			(off + 4),
			alTail(ws),
		)
	}
}

// Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
// local
func xaAeadLoadXmm128(acc any, xmm any, tmp any, off any, ws any) any {
	return xaAsm(xaAeadStoreU32s(acc, tmp, off, ws), movdquXm(xmm, 4, off))
}

// Emit `66 [REX] 0F opc2 ModRM` (e.g., pand=0xDB, por=0xEB).
// local
func xaAeadSse2(acc any, opc2 any, dst any, src any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaAeadEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, opc2, m} }; return []any{102, rex, 15, opc2, m} }(),
	)
}

// Emit `66 [REX] 0F 38 opc3 ModRM` (aesenc=0xDC, aesenclast=0xDD).
// local
func xaAeadSse38(acc any, opc3 any, dst any, src any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaAeadEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, 56, opc3, m} }; return []any{102, rex, 15, 56, opc3, m} }(),
	)
}

// Emit `66 [REX] 0F 3A opc3 ModRM imm8` (aeskeygenassist=0xDF, pclmulqdq=0x44).
// local
func xaAeadSse3aImm(acc any, opc3 any, dst any, src any, imm any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaAeadEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, 58, opc3, m, imm} }; return []any{102, rex, 15, 58, opc3, m, imm} }(),
	)
}

// Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslldq/psrldq/psllq/psrlq/psrad).
// local
func xaAeadSseShift(acc any, opc any, ext any, dst any, imm any) any {
	rex := xaMdRex(0, dst)
	m := xaMdModrm(ext, dst)
	return xaAeadEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, opc, m, imm} }; return []any{102, rex, 15, opc, m, imm} }(),
	)
}

// Emit 3-byte VEX (L=1, pp=66, W=0) instruction with optional trailing imm8 (imm < 0 omits imm8).
// local
func xaAeadVex256(acc any, mmmmm any, vvvv any, opc any, reg any, rm any, imm any) any {
	rInv := func() any { if (reg >= 8) { return 0 }; return 128 }()
	bInv := func() any { if (rm >= 8) { return 0 }; return 32 }()
	b1 := (rInv + 64 + bInv + mmmmm)
	b2 := (((15 - vvvv) * 8) + 5)
	m := xaMdModrm(reg, rm)
	return xaAeadEmitBytes(
		acc,
		func() any { if (imm < 0) { return []any{196, b1, b2, opc, m} }; return []any{196, b1, b2, opc, m, imm} }(),
	)
}

// Emit `aesenc dst, src`.
// local
func xaAeadAesenc(acc any, dst any, src any) any {
	return xaAeadSse38(acc, 220, dst, src)
}

// Emit `aesenclast dst, src`.
// local
func xaAeadAesenclast(acc any, dst any, src any) any {
	return xaAeadSse38(acc, 221, dst, src)
}

// Emit `aeskeygenassist dst, src, imm8`.
// local
func xaAeadAeskeygen(acc any, dst any, src any, imm any) any {
	return xaAeadSse3aImm(acc, 223, dst, src, imm)
}

// Emit `pclmulqdq dst, src, imm8`.
// local
func xaAeadPclmul(acc any, dst any, src any, imm any) any {
	return xaAeadSse3aImm(acc, 68, dst, src, imm)
}

// Emit `pslldq dst, imm8` (byte shift left).
// local
func xaAeadPslldq(acc any, dst any, imm any) any {
	return xaAeadSseShift(acc, 115, 7, dst, imm)
}

// Emit `psrldq dst, imm8` (byte shift right).
// local
func xaAeadPsrldq(acc any, dst any, imm any) any {
	return xaAeadSseShift(acc, 115, 3, dst, imm)
}

// Emit `psllq dst, imm8` (64-bit lane shift left).
// local
func xaAeadPsllq(acc any, dst any, imm any) any {
	return xaAeadSseShift(acc, 115, 6, dst, imm)
}

// Emit `psrlq dst, imm8` (64-bit lane shift right).
// local
func xaAeadPsrlq(acc any, dst any, imm any) any {
	return xaAeadSseShift(acc, 115, 2, dst, imm)
}

// Emit `psrad dst, imm8` (32-bit lane arithmetic shift right).
// local
func xaAeadPsrad(acc any, dst any, imm any) any {
	return xaAeadSseShift(acc, 114, 4, dst, imm)
}

// Emit `pand dst, src`.
// local
func xaAeadPand(acc any, dst any, src any) any {
	return xaAeadSse2(acc, 219, dst, src)
}

// Emit `por dst, src`.
// local
func xaAeadPor(acc any, dst any, src any) any {
	return xaAeadSse2(acc, 235, dst, src)
}

// Emit `vpshufd dst, src, imm8` (256-bit AVX2).
// local
func xaAeadVpshufd(acc any, dst any, src any, imm any) any {
	return xaAeadVex256(acc, 1, 0, 112, dst, src, imm)
}

// Emit `vpslld dst, src, imm8` (256-bit AVX2).
// local
func xaAeadVpslld(acc any, dst any, src any, imm any) any {
	return xaAeadVex256(acc, 1, dst, 114, 6, src, imm)
}

// Emit `vpsrld dst, src, imm8` (256-bit AVX2).
// local
func xaAeadVpsrld(acc any, dst any, src any, imm any) any {
	return xaAeadVex256(acc, 1, dst, 114, 2, src, imm)
}

// Emit `vpor dst, src1, src2` (256-bit AVX2).
// local
func xaAeadVpor(acc any, dst any, src1 any, src2 any) any {
	return xaAeadVex256(acc, 1, src1, 235, dst, src2, -1)
}

// Emit `vinserti128 dst, src1, xmm_src2, imm8`.
// local
func xaAeadVinserti128(acc any, dst any, src1 any, src2 any, imm any) any {
	return xaAeadVex256(acc, 3, src1, 56, dst, src2, imm)
}

// Emit `vextracti128 xmm_dst, ymm_src, imm8`.
// local
func xaAeadVextracti128(acc any, dst any, src any, imm any) any {
	return xaAeadVex256(acc, 3, 0, 57, src, dst, imm)
}

// Little-endian bytes of the displacement `v` as disp8 (`n` = 1) or disp32 (`n` = 4).
// local
func xaAeadLe(v any, n any) any {
	if (n == 1) {
		return []any{(v & 255)}
	} else {
		return []any{(v & 255), (alShr(v, 8) & 255), (alShr(v, 16) & 255), (alShr(v, 24) & 255)}
	}
}

// ModRM [+ SIB] + displacement bytes for `[base + disp]` with ModRM.reg = `reg` (disp8 = disp / `sc` when that is
// exact and fits, else disp32; `sc` is the EVEX disp8*N scale, 1 otherwise; an rsp/r12 base takes the SIB byte 0x24,
// and rbp/r13 never use the displacement-free mod 00 form).
// local
func xaAeadMemopn(reg any, base any, disp any, sc any) any {
	rm := alMod(base, 8)
	q := alDiv(disp, sc)
	n := func() any { if (((q * sc) == disp) && (q >= -128) && (q <= 127)) { return 1 }; return 4 }()
	m := (func() any { if (n == 1) { return 64 }; return 128 }() + (alMod(reg, 8) * 8) + rm)
	d := func() any { if (n == 1) { return xaAeadLe(q, 1) }; return xaAeadLe(disp, 4) }()
	return alCons(m, func() any { if (rm == 4) { return alCons(36, d) }; return d }())
}

// ModRM [+ SIB] + displacement bytes for `[base + disp]` (legacy, VEX and GPR forms: unscaled disp8).
// local
func xaAeadMemop(reg any, base any, disp any) any {
	return xaAeadMemopn(reg, base, disp, 1)
}

// Emit a REX.W general-purpose instruction with opcode bytes `opcs`, ModRM.reg `reg`, a `[base + disp]` operand
// and trailing bytes `tail` (an imm8 or nil).
// local
func xaAeadGm(acc any, opcs any, reg any, base any, disp any, tail any) any {
	return xaAeadEmitBytes(
		acc,
		alCons((72 + func() any { if (reg >= 8) { return 4 }; return 0 }() + func() any { if (base >= 8) { return 1 }; return 0 }()), append(opcs, append(xaAeadMemop(reg, base, disp), tail))),
	)
}

// Emit `mov r64, [base + disp]`.
// local
func xaAeadLdq(acc any, r any, base any, disp any) any {
	return xaAeadGm(acc, []any{139}, r, base, disp, nil)
}

// Emit `mov [base + disp], r64`.
// local
func xaAeadStq(acc any, base any, disp any, r any) any {
	return xaAeadGm(acc, []any{137}, r, base, disp, nil)
}

// Emit `add r64, [base + disp]`.
// local
func xaAeadAddqM(acc any, r any, base any, disp any) any {
	return xaAeadGm(acc, []any{3}, r, base, disp, nil)
}

// Emit `adc r64, [base + disp]`.
// local
func xaAeadAdcqM(acc any, r any, base any, disp any) any {
	return xaAeadGm(acc, []any{19}, r, base, disp, nil)
}

// Emit `xor r64, [base + disp]`.
// local
func xaAeadXorqM(acc any, r any, base any, disp any) any {
	return xaAeadGm(acc, []any{51}, r, base, disp, nil)
}

// Emit `imul r64, [base + disp]` (low 64 bits of the product).
// local
func xaAeadImulqM(acc any, r any, base any, disp any) any {
	return xaAeadGm(acc, []any{15, 175}, r, base, disp, nil)
}

// Emit `adc r64, imm8` (sign-extended imm8).
// local
func xaAeadAdcRi8(acc any, r any, imm any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			(72 + func() any { if (r >= 8) { return 1 }; return 0 }()),
			131,
			(208 + alMod(r, 8)),
			(imm & 255),
		},
	)
}

// Emit a 3-byte VEX instruction: `l` = 0 (xmm) or 1 (ymm), `pp` (1 = 66, 2 = F3), map `mm` (1 = 0F, 2 = 0F38,
// 3 = 0F3A), second source `v` (register 0 when unused), ModRM.reg `reg` and register `rm`; `imm` < 0 omits imm8.
// local
func xaAeadVx(acc any, l any, pp any, mm any, v any, opc any, reg any, rm any, imm any) any {
	b1 := (func() any { if (reg >= 8) { return 0 }; return 128 }() + 64 + func() any { if (rm >= 8) { return 0 }; return 32 }() + mm)
	b2 := (((15 - v) * 8) + (l * 4) + pp)
	m := xaMdModrm(reg, rm)
	return xaAeadEmitBytes(
		acc,
		func() any { if (imm < 0) { return []any{196, b1, b2, opc, m} }; return []any{196, b1, b2, opc, m, imm} }(),
	)
}

// As `xa-aead-vx` with a `[base + disp]` memory operand in place of the register `rm`.
// local
func xaAeadVxm(acc any, l any, pp any, mm any, v any, opc any, reg any, base any, disp any, imm any) any {
	b1 := (func() any { if (reg >= 8) { return 0 }; return 128 }() + 64 + func() any { if (base >= 8) { return 0 }; return 32 }() + mm)
	b2 := (((15 - v) * 8) + (l * 4) + pp)
	return xaAeadEmitBytes(
		acc,
		alCons(196, alCons(b1, alCons(b2, alCons(opc, append(
			xaAeadMemop(reg, base, disp),
			func() any { if (imm < 0) { return nil }; return []any{imm} }(),
		))))),
	)
}

// Emit `vmovdqu ymm, [base + disp]`.
// local
func xaAeadYld(acc any, y any, base any, disp any) any {
	return xaAeadVxm(acc, 1, 2, 1, 0, 111, y, base, disp, -1)
}

// Emit `vmovdqu [base + disp], ymm`.
// local
func xaAeadYst(acc any, base any, disp any, y any) any {
	return xaAeadVxm(acc, 1, 2, 1, 0, 127, y, base, disp, -1)
}

// Emit `vpaddd ymm_dst, ymm_src, [base + disp]`.
// local
func xaAeadYpadddM(acc any, dst any, src any, base any, disp any) any {
	return xaAeadVxm(acc, 1, 1, 1, src, 254, dst, base, disp, -1)
}

// Emit `vpxor ymm_dst, ymm_src, [base + disp]`.
// local
func xaAeadYpxorM(acc any, dst any, src any, base any, disp any) any {
	return xaAeadVxm(acc, 1, 1, 1, src, 239, dst, base, disp, -1)
}

// Emit `vpshufb ymm_dst, ymm_src, [base + disp]`.
// local
func xaAeadYpshufbM(acc any, dst any, src any, base any, disp any) any {
	return xaAeadVxm(acc, 1, 1, 2, src, 0, dst, base, disp, -1)
}

// Emit `vbroadcasti128 ymm, [base + disp]`.
// local
func xaAeadYbcastM(acc any, y any, base any, disp any) any {
	return xaAeadVxm(acc, 1, 1, 2, 0, 90, y, base, disp, -1)
}

// Emit `vperm2i128 ymm_dst, ymm_src1, ymm_src2, imm8`.
// local
func xaAeadVperm2i128(acc any, dst any, src1 any, src2 any, imm any) any {
	return xaAeadVx(acc, 1, 1, 3, src1, 70, dst, src2, imm)
}

// Emit EVEX `vprold ymm_dst, ymm_src, imm8` (AVX-512VL rotate left within 32-bit lanes; registers 0..15).
// local
func xaAeadVprold(acc any, dst any, src any, imm any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			98,
			(209 + func() any { if (src >= 8) { return 0 }; return 32 }()),
			(((15 - dst) * 8) + 5),
			40,
			114,
			(200 + alMod(src, 8)),
			imm,
		},
	)
}

// EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm), `pp`, map
// `mm`, W bit `w`, second source `v` and ModRM.reg `reg` (registers 0..31); `rm` is a register, or a base GPR when
// `mem` (EVEX.X stays set).
func xaAeadEvp(ll any, pp any, mm any, w any, v any, reg any, rm any, mem any) any {
	return []any{
		98,
		(func() any { if ((reg & 8) == 0) { return 128 }; return 0 }() + func() any { if (alTruthy(mem) || (rm < 16)) { return 64 }; return 0 }() + func() any { if ((rm & 8) == 0) { return 32 }; return 0 }() + func() any { if (reg < 16) { return 16 }; return 0 }() + mm),
		((w * 128) + ((15 - (v & 15)) * 8) + 4 + pp),
		((ll * 32) + func() any { if (v < 16) { return 8 }; return 0 }()),
	}
}

// Emit an EVEX register-form instruction (fields as in `xa-aead-evp`); `imm` < 0 omits imm8.
// local
func xaAeadEv(acc any, ll any, pp any, mm any, w any, v any, opc any, reg any, rm any, imm any) any {
	return xaAeadEmitBytes(
		acc,
		append(
			xaAeadEvp(ll, pp, mm, w, v, reg, rm, nil),
			alCons(opc, alCons(xaMdModrm(reg, rm), func() any { if (imm < 0) { return nil }; return []any{imm} }())),
		),
	)
}

// As `xa-aead-ev` with a `[base + disp]` operand whose disp8 is compressed by the memory operand size `n`.
// local
func xaAeadEvm(acc any, ll any, pp any, mm any, w any, v any, opc any, reg any, base any, disp any, n any, imm any) any {
	return xaAeadEmitBytes(
		acc,
		append(
			xaAeadEvp(ll, pp, mm, w, v, reg, base, true),
			alCons(opc, append(
				xaAeadMemopn(reg, base, disp, n),
				func() any { if (imm < 0) { return nil }; return []any{imm} }(),
			)),
		),
	)
}

// Emit a 512-bit EVEX.66 register-form `dst <- a op b` in map `mm` with W bit `w` (vpxord, vpaddd, vpshufb, vaesenc,
// vpclmulqdq, vpternlogq, vshufi64x2).
// local
func xaAeadZ3(acc any, mm any, w any, opc any, dst any, a any, b any, imm any) any {
	return xaAeadEv(acc, 2, 1, mm, w, a, opc, dst, b, imm)
}

// Emit `vmovdqu64 zmm, [base + disp]`.
// local
func xaAeadZld(acc any, z any, base any, disp any) any {
	return xaAeadEvm(acc, 2, 2, 1, 1, 0, 111, z, base, disp, 64, -1)
}

// Emit `vmovdqu64 [base + disp], zmm`.
// local
func xaAeadZst(acc any, base any, disp any, z any) any {
	return xaAeadEvm(acc, 2, 2, 1, 1, 0, 127, z, base, disp, 64, -1)
}

// Emit `vpxord zmm_dst, zmm_a, zmm_b`.
// local
func xaAeadZxor(acc any, dst any, a any, b any) any {
	return xaAeadZ3(acc, 1, 0, 239, dst, a, b, -1)
}

// Emit `vbroadcasti32x4 zmm, [rsp + off]` (the 16 bytes into all 4 lanes).
// local
func xaAeadZbcast(acc any, z any, off any) any {
	return xaAeadEvm(acc, 2, 1, 2, 0, 0, 90, z, 4, off, 16, -1)
}

// Emit BMI2 `mulx hi, lo, src` (hi:lo = rdx * src, flags untouched).
// local
func xaAeadMulx(acc any, hi any, lo any, src any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			196,
			(func() any { if (hi >= 8) { return 0 }; return 128 }() + 64 + func() any { if (src >= 8) { return 0 }; return 32 }() + 2),
			(128 + ((15 - lo) * 8) + 3),
			246,
			xaMdModrm(hi, src),
		},
	)
}

// Emit BMI2 `mulx hi, lo, [base + disp]`.
// local
func xaAeadMulxM(acc any, hi any, lo any, base any, disp any) any {
	return xaAeadEmitBytes(
		acc,
		alCons(196, alCons((func() any { if (hi >= 8) { return 0 }; return 128 }() + 64 + func() any { if (base >= 8) { return 0 }; return 32 }() + 2), alCons((128 + ((15 - lo) * 8) + 3), alCons(246, xaAeadMemop(hi, base, disp))))),
	)
}

// Emit `vzeroall` (clears every ymm register, including key and keystream material).
// local
func xaAeadVzeroall(acc any) any {
	return xaAeadEmitBytes(acc, []any{197, 252, 119})
}

// Store `n` zero 16-byte words (xmm1 must be zero) from `[rsp + off]` with legacy SSE stores.
// local
func xaAeadWipe16(acc any, off any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaAeadWipe16(xaAsm(acc, movdquMx(4, off, 1)), (off + 16), (n - 1))
	}
}

// Zero xmm`i`..xmm15 with legacy `pxor` (no AVX requirement).
// local
func xaAeadZeroXmms(acc any, i any) any {
	if (i > 15) {
		return acc
	} else {
		return xaAeadZeroXmms(xaAsm(acc, pxorXx(i, i)), (i + 1))
	}
}

// Store `n` zero ymm words (ymm0 must be zero) from `[rsp + off]`, wiping a stack frame region.
// local
func xaAeadWipeFrame(acc any, off any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaAeadWipeFrame(xaAeadYst(acc, 4, off, 0), (off + 32), (n - 1))
	}
}

// Emit `rt_aead_hw_probe(rdi=dummy) -> rax=flags` (bit layout above; 1 = portable only).
// `ALIEN_NO_HW_AEAD=1` forces 1, `=2` clears bits 3, 4, 6 and 7 (4-block AES-NI / AVX2 leaves), `=3` clears bits
// 6 and 7 (no 512-bit VAES/IFMA loops), and `=4` clears only bit 7 (AVX-512 vpmuludq instead of IFMA).
// local
func xaRtAeadProbeOnto(acc any) any {
	return xaAsm(
		acc,
		label("rt_aead_hw_probe"),
		movRi(7, -1),
		movRrip(8, "rt_cli_envp"),
		cmpRi(8, 0),
		jcc("e", ".Laead_probe_cpuid"),
		subRi(4, 24),
		movRi(0, 1162431553),
		movMr32(4, 0, 0),
		movRi(0, 1330536270),
		movMr32(4, 4, 0),
		movRi(0, 1599555679),
		movMr32(4, 8, 0),
		movRi(0, 1145128257),
		movMr32(4, 12, 0),
		movRi(0, 61),
		movMr8(4, 16, 0),
		label(".Laead_env_lp"),
		movRm(9, 8, 0),
		cmpRi(9, 0),
		jcc("e", ".Laead_env_none"),
		addRi(8, 8),
		movRr(10, 4),
		movRi(11, 17),
		label(".Laead_env_cmp"),
		cmpRi(11, 0),
		jcc("e", ".Laead_env_hit"),
		movzxRm8(0, 9, 0),
		movzxRm8(2, 10, 0),
		cmpRr(0, 2),
		jcc("ne", ".Laead_env_lp"),
		addRi(9, 1),
		addRi(10, 1),
		subRi(11, 1),
		jmp(".Laead_env_cmp"),
		label(".Laead_env_hit"),
		movzxRm8(0, 9, 0),
		cmpRi(0, 0),
		jcc("e", ".Laead_env_lp"),
		movzxRm8(10, 9, 1),
		cmpRi(10, 0),
		jcc("ne", ".Laead_env_lp"),
		cmpRi(0, 49),
		jcc("e", ".Laead_env_sw"),
		movRi(7, -193),
		cmpRi(0, 51),
		jcc("e", ".Laead_env_none"),
		movRi(7, -129),
		cmpRi(0, 52),
		jcc("e", ".Laead_env_none"),
		movRi(7, -1),
		cmpRi(0, 50),
		jcc("ne", ".Laead_env_lp"),
		movRi(7, -217),
		jmp(".Laead_env_none"),
		label(".Laead_env_sw"),
		addRi(4, 24),
		movRi(0, 1),
		ret(),
		label(".Laead_env_none"),
		addRi(4, 24),
		label(".Laead_probe_cpuid"),
		push(3),
		movRi(8, 1),
		movRi(0, 1),
		xorRr(1, 1),
		cpuid(),
		movRr(9, 1),
		movRr(10, 9),
		andRi(10, 33554946),
		cmpRi(10, 33554946),
		jcc("ne", ".Laead_probe_chk_avx2"),
		orRi(8, 2),
		label(".Laead_probe_chk_avx2"),
		movRr(10, 9),
		andRi(10, 402653184),
		cmpRi(10, 402653184),
		jcc("ne", ".Laead_probe_done"),
		xorRr(1, 1),
		xgetbv(),
		movRr(11, 0),
		andRi(0, 6),
		cmpRi(0, 6),
		jcc("ne", ".Laead_probe_done"),
		xorRr(0, 0),
		cpuid(),
		cmpRi(0, 7),
		jcc("b", ".Laead_probe_done"),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		testRi(3, 32),
		jcc("e", ".Laead_probe_done"),
		orRi(8, 4),
		movRr(10, 1),
		andRi(10, 1536),
		cmpRi(10, 1536),
		jcc("ne", ".Laead_probe_avx512"),
		testRi(8, 2),
		jcc("e", ".Laead_probe_avx512"),
		orRi(8, 8),
		label(".Laead_probe_avx512"),
		movRi(9, 2147549440),
		movRr(10, 3),
		andRr(10, 9),
		cmpRr(10, 9),
		jcc("ne", ".Laead_probe_done"),
		andRi(11, 230),
		cmpRi(11, 230),
		jcc("ne", ".Laead_probe_done"),
		orRi(8, 16),
		testRi(3, 2097152),
		jcc("e", ".Laead_probe_bw"),
		orRi(8, 128),
		label(".Laead_probe_bw"),
		testRi(3, 1073741824),
		jcc("e", ".Laead_probe_done"),
		testRi(8, 8),
		jcc("e", ".Laead_probe_done"),
		orRi(8, 64),
		label(".Laead_probe_done"),
		andRr(8, 7),
		xorRr(11, 11),
		pop(3),
		movRr(0, 8),
		ret(),
	)
}

// Expand one AES round key into xmm `dst` from lane `shuf` of aeskeygenassist(`src`, rcon) and store it to
// `[rsp + off]` (clobbers xmm1, xmm2). AES-128 uses dst = src = xmm0 with lane 0xFF.
// local
func xaAeadRkStep(acc any, dst any, src any, rcon any, shuf any, off any) any {
	a1 := xaAeadAeskeygen(acc, 1, src, rcon)
	a2 := xaAsm(a1, pshufdXxi(1, 1, shuf), movdqaXx(2, dst))
	a3 := xaAeadPslldq(a2, 2, 4)
	a4 := xaAsm(a3, pxorXx(dst, 2))
	a5 := xaAeadPslldq(a4, 2, 4)
	a6 := xaAsm(a5, pxorXx(dst, 2))
	a7 := xaAeadPslldq(a6, 2, 4)
	return xaAsm(a7, pxorXx(dst, 2), pxorXx(dst, 1), movdquMx(4, off, dst))
}

// Expand AES-128 round keys 1..10 from `xmm0` (key) into `[rsp + 16..175]`.
// local
func xaAeadAes128ExpandLoop(acc any, rcons any, off any) any {
	if (rcons == nil) {
		return acc
	} else {
		return xaAeadAes128ExpandLoop(
			xaAeadRkStep(acc, 0, 0, alHead(rcons), 255, off),
			alTail(rcons),
			(off + 16),
		)
	}
}

// Emit AES-128 key expansion from `[rdi]` (key_ptr) into `[rsp + 0..175]`.
// local
func xaAeadAes128ExpandOnto(acc any) any {
	return xaAeadAes128ExpandLoop(
		xaAsm(acc, movdquXm(0, 7, 0), movdquMx(4, 0, 0)),
		[]any{1, 2, 4, 8, 16, 32, 64, 128, 27, 54},
		16,
	)
}

// Expand AES-256 round-key pairs into `[rsp + off]`: even keys take SubWord(RotWord) + rcon of xmm3's last word,
// odd keys take SubWord of xmm0's last word (FIPS 197 section 5.2, Nk = 8).
// local
func xaAeadAes256ExpandLoop(acc any, rcons any, off any) any {
	a1 := xaAeadRkStep(acc, 0, 3, alHead(rcons), 255, off)
	if (alTail(rcons) == nil) {
		return a1
	} else {
		return xaAeadAes256ExpandLoop(xaAeadRkStep(a1, 3, 0, 0, 170, (off + 16)), alTail(rcons), (off + 32))
	}
}

// Emit AES-256 key expansion from `[rdi]` (32-byte key_ptr) into `[rsp + 0..239]`.
// local
func xaAeadAes256ExpandOnto(acc any) any {
	return xaAeadAes256ExpandLoop(
		xaAsm(acc, movdquXm(0, 7, 0), movdquXm(3, 7, 16), movdquMx(4, 0, 0), movdquMx(4, 16, 3)),
		[]any{1, 2, 4, 8, 16, 32, 64},
		32,
	)
}

// Emit the AES-128 (`nr` = 10) or AES-256 (`nr` = 14) key schedule from `[rdi]` into `[rsp + 0 .. 16 * nr + 15]`.
// local
func xaAeadExpandOnto(acc any, nr any) any {
	if (nr == 14) {
		return xaAeadAes256ExpandOnto(acc)
	} else {
		return xaAeadAes128ExpandOnto(acc)
	}
}

// Apply the remaining AES rounds to `xmm_blk` using round keys at `[rsp + rk-off .. last]` (clobbers xmm15).
// local
func xaAeadEnc1Loop(acc any, blk any, rkOff any, last any) any {
	if (rkOff == last) {
		return xaAeadAesenclast(xaAsm(acc, movdquXm(15, 4, last)), blk, 15)
	} else {
		return xaAeadEnc1Loop(
			xaAeadAesenc(xaAsm(acc, movdquXm(15, 4, rkOff)), blk, 15),
			blk,
			(rkOff + 16),
			last,
		)
	}
}

// Encrypt 1 block in `xmm_blk` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
func xaAeadEnc1(acc any, blk any, nr any) any {
	return xaAeadEnc1Loop(xaAsm(acc, movdquXm(15, 4, 0), pxorXx(blk, 15)), blk, 16, (nr * 16))
}

// Apply the remaining AES rounds to 4 independent blocks in `xmm0..xmm3` (4 aesenc chains in flight, clobbers xmm15).
// local
func xaAeadEnc4Loop(acc any, rkOff any, last any) any {
	if (rkOff == last) {
		a0 := xaAsm(acc, movdquXm(15, 4, last))
		a1 := xaAeadAesenclast(a0, 0, 15)
		a2 := xaAeadAesenclast(a1, 1, 15)
		a3 := xaAeadAesenclast(a2, 2, 15)
		return xaAeadAesenclast(a3, 3, 15)
	} else {
		a0 := xaAsm(acc, movdquXm(15, 4, rkOff))
		a1 := xaAeadAesenc(a0, 0, 15)
		a2 := xaAeadAesenc(a1, 1, 15)
		a3 := xaAeadAesenc(a2, 2, 15)
		a4 := xaAeadAesenc(a3, 3, 15)
		return xaAeadEnc4Loop(a4, (rkOff + 16), last)
	}
}

// Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
func xaAeadEnc4(acc any, nr any) any {
	return xaAeadEnc4Loop(
		xaAsm(acc, movdquXm(15, 4, 0), pxorXx(0, 15), pxorXx(1, 15), pxorXx(2, 15), pxorXx(3, 15)),
		16,
		(nr * 16),
	)
}

// Encrypt 1 block in `xmm_blk` with AES-128 round keys at `[base + off..last]` (clobbers xmm15).
// local
func xaAeadEnc1BaseLoop(acc any, base any, blk any, off any, last any) any {
	a0 := xaAsm(acc, movdquXm(15, base, off))
	a1 := func() any { if (off == last) { return xaAeadAesenclast(a0, blk, 15) }; return xaAeadAesenc(a0, blk, 15) }()
	if (off == last) {
		return a1
	} else {
		return xaAeadEnc1BaseLoop(a1, base, blk, (off + 16), last)
	}
}

// Emit `rt_aead_aes128_ecb_hw(rdi=ctx) -> 0`: ctx = {key_ptr, in_ptr, out_ptr, cache_ptr, cache_mode}.
// On cache HIT (cache_mode == 2), encrypts directly from `[cache_ptr + 64..224]` with zero stack frame or key expansion.
// local
func xaRtAeadEcbOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_aead_aes128_ecb_hw"),
		movRr(8, 7),
		movRm(0, 8, 32),
		cmpRi(0, 2),
		jcc("ne", ".Lecb_slow"),
		movRm(10, 8, 24),
		movRm(6, 8, 8),
		movRm(2, 8, 16),
		movdquXm(3, 6, 0),
		movdquXm(15, 10, 64),
		pxorXx(3, 15),
	)
	a1 := xaAsm(
		xaAeadEnc1BaseLoop(a0, 10, 3, 80, 224),
		movdquMx(2, 0, 3),
		pxorXx(3, 3),
		pxorXx(15, 15),
		xorRr(0, 0),
		ret(),
		label(".Lecb_slow"),
		subRi(4, 184),
		movRm(7, 8, 0),
	)
	a2 := xaAsm(
		xaAeadAes128ExpandOnto(a1),
		movRm(0, 8, 32),
		cmpRi(0, 1),
		jcc("ne", ".Lecb_enc"),
		movRm(10, 8, 24),
	)
	a3 := xaAsm(
		xaAeadGcmCopy16(a2, 10, 64, 4, 0, 11),
		label(".Lecb_enc"),
		movRm(6, 8, 8),
		movdquXm(3, 6, 0),
	)
	a4 := xaAeadEnc1(a3, 3, 10)
	return xaAsm(
		xaAeadZeroXmms(
			xaAeadWipe16(xaAsm(a4, movRm(2, 8, 16), movdquMx(2, 0, 3), pxorXx(1, 1)), 0, 11),
			0,
		),
		addRi(4, 184),
		xorRr(0, 0),
		ret(),
	)
}

// Reduce the 256-bit product [xmm13 : xmm12] modulo the reflected GCM polynomial (xmm7) into xmm10
// with two PCLMULQDQ folds (clobbers xmm12, xmm14).
// local
func xaAeadGhashReduce(acc any) any {
	a8 := xaAsm(acc, movdqaXx(14, 12))
	a9 := xaAeadPclmul(a8, 14, 7, 0)
	a10 := xaAsm(a9, pshufdXxi(12, 12, 78), pxorXx(12, 14), movdqaXx(14, 12))
	a11 := xaAeadPclmul(a10, 14, 7, 0)
	return xaAsm(a11, pshufdXxi(12, 12, 78), pxorXx(12, 14), movdqaXx(10, 13), pxorXx(10, 12))
}

// Fold the accumulated Karatsuba middle (xmm14, before the lo/hi correction) into [xmm13 : xmm12], then reduce
// into xmm10 (clobbers xmm12..xmm15). Reduction is linear, so 4 accumulated products need only one fold.
// local
func xaAeadGhashFold(acc any) any {
	a4 := xaAsm(acc, pxorXx(14, 12), pxorXx(14, 13), movdqaXx(15, 14))
	a5 := xaAeadPslldq(a4, 15, 8)
	a6 := xaAeadPsrldq(a5, 14, 8)
	return xaAeadGhashReduce(xaAsm(a6, pxorXx(12, 15), pxorXx(13, 14)))
}

// Emit reflected GF(2^128) multiply-reduce: xmm10 = GHASH_mul(xmm10, xmm8=H1, xmm9=H_mid, xmm7=poly).
// Clobbers xmm12, xmm13, xmm14, xmm15.
// local
func xaAeadGhashMul(acc any) any {
	a0 := xaAsm(acc, movdqaXx(12, 10), movdqaXx(13, 10), pshufdXxi(14, 10, 78), pxorXx(14, 10))
	a1 := xaAeadPclmul(a0, 12, 8, 0)
	a2 := xaAeadPclmul(a1, 13, 8, 17)
	a3 := xaAeadPclmul(a2, 14, 9, 0)
	return xaAeadGhashFold(a3)
}

// Emit `H1 = (H_ref << 1) mod P_r` from `xmm8 = H_ref`, and `xmm9 = pshufd(H1, 0x4E) ^ H1`.
// Clobbers xmm12, xmm13, xmm14 and the `[rsp + 256]` scratch.
// local
func xaAeadGhashInitH(acc any) any {
	a0 := xaAsm(acc, pshufdXxi(12, 8, 255))
	a1 := xaAeadPsrad(a0, 12, 31)
	a2 := xaAsm(a1, movdqaXx(13, 8), movdqaXx(14, 8))
	a3 := xaAeadPsllq(a2, 13, 1)
	a4 := xaAeadPsrlq(a3, 14, 63)
	a5 := xaAeadPslldq(a4, 14, 8)
	a6 := xaAeadPor(a5, 13, 14)
	a7 := xaAeadLoadXmm128(a6, 14, 0, 256, []any{1, 0, 0, 3254779904})
	a8 := xaAeadPand(a7, 12, 14)
	return xaAsm(a8, movdqaXx(8, 13), pxorXx(8, 12), pshufdXxi(9, 8, 78), pxorXx(9, 8))
}

// Store xmm10 as H^k' at `[rsp + hoff]` and its Karatsuba middle at `[rsp + hoff + 64]` (clobbers xmm12).
// local
func xaAeadStoreHpow(acc any, hoff any) any {
	return xaAsm(
		acc,
		movdquMx(4, hoff, 10),
		pshufdXxi(12, 10, 78),
		pxorXx(12, 10),
		movdquMx(4, (hoff + 64), 12),
	)
}

// Precompute H^1'..H^4' (H^(k+1)' = GHASH_mul(H^k', H)) and their Karatsuba middles into `[rsp + 320..447]`.
// local
func xaAeadGcmHpowersOnto(acc any) any {
	a0 := xaAsm(acc, movdquMx(4, 320, 8), movdquMx(4, 384, 9), movdqaXx(10, 8))
	a1 := xaAeadStoreHpow(xaAeadGhashMul(a0), 336)
	a2 := xaAeadStoreHpow(xaAeadGhashMul(a1), 352)
	return xaAeadStoreHpow(xaAeadGhashMul(a2), 368)
}

// Emit GHASH feed of a single 16-byte big-endian block in `xmm_blk` into `xmm10` (clobbers xmm_blk, xmm12..15).
// local
func xaAeadGhashBlock(acc any, blk any) any {
	return xaAeadGhashMul(xaAsm(acc, pshufbXx(blk, 6), pxorXx(10, blk)))
}

// Accumulate the Karatsuba partial products of byte-swapped `xmm_blk` times H^k' (`[rsp + hoff]`, middle at
// `[rsp + moff]`) into lo/hi/mid xmm12/xmm13/xmm14; `first` initializes them (clobbers xmm_blk, xmm4, xmm5, xmm15).
// local
func xaAeadGhashAcc(acc any, blk any, hoff any, moff any, first any) any {
	a0 := xaAsm(acc, movdquXm(15, 4, hoff), movdqaXx(4, blk), movdqaXx(5, blk))
	a1 := xaAeadPclmul(xaAeadPclmul(a0, 4, 15, 0), 5, 15, 17)
	a2 := xaAsm(a1, pshufdXxi(15, blk, 78), pxorXx(15, blk), movdquXm(blk, 4, moff))
	a3 := xaAeadPclmul(a2, 15, blk, 0)
	if alTruthy(first) {
		return xaAsm(a3, movdqaXx(12, 4), movdqaXx(13, 5), movdqaXx(14, 15))
	} else {
		return xaAsm(a3, pxorXx(12, 4), pxorXx(13, 5), pxorXx(14, 15))
	}
}

// Emit aggregated 4-block GHASH of big-endian blocks in `xmm0..xmm3`:
// X = (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H with a single reduction (clobbers xmm0..xmm5, xmm12..xmm15).
// local
func xaAeadGhash4(acc any) any {
	a0 := xaAsm(acc, pshufbXx(0, 6), pshufbXx(1, 6), pshufbXx(2, 6), pshufbXx(3, 6), pxorXx(0, 10))
	a1 := xaAeadGhashAcc(a0, 0, 368, 432, true)
	a2 := xaAeadGhashAcc(a1, 1, 352, 416, nil)
	a3 := xaAeadGhashAcc(a2, 2, 336, 400, nil)
	a4 := xaAeadGhashAcc(a3, 3, 320, 384, nil)
	return xaAeadGhashFold(a4)
}

// GHASH a zero-padded remainder (rsi=src, rcx=1..15). Exact 5/12-byte AAD loads pack in registers and may clobber xmm1.
// The generic path uses `[rsp+256..271]`. Callers must not rely on the input cursor advancing.
// local
func xaAeadGhashPartial(acc any, lblPfx any, fastAadP any) any {
	a0 := func() any {
		if alTruthy(fastAadP) {
			return xaAsm(
				acc,
				cmpRi(1, 12),
				jcc("e", alCat(lblPfx, "_12")),
				cmpRi(1, 5),
				jcc("ne", alCat(lblPfx, "_cp")),
				movRm32(0, 6, 0),
				movzxRm8(2, 6, 4),
				shlRi(2, 32),
				orRr(0, 2),
				movqXr(0, 0),
				jmp(alCat(lblPfx, "_gh")),
				label(alCat(lblPfx, "_cp")),
			)
		} else {
			return acc
		}
	}()
	a1 := xaAsm(
		a0,
		pxorXx(0, 0),
		movdquMx(4, 256, 0),
		xorRr(2, 2),
		label(alCat(lblPfx, "_cpl")),
		movzxRm8(0, 6, 0),
		movRr(10, 4),
		addRi(10, 256),
		addRr(10, 2),
		movMr8(10, 0, 0),
		addRi(6, 1),
		addRi(2, 1),
		cmpRr(2, 1),
		jcc("b", alCat(lblPfx, "_cpl")),
		movdquXm(0, 4, 256),
	)
	a2 := func() any {
		if alTruthy(fastAadP) {
			return xaAsm(
				xaAeadSse2(
					xaAeadEmitBytes(
						xaAsm(a1, jmp(alCat(lblPfx, "_gh")), label(alCat(lblPfx, "_12"))),
						[]any{243, 15, 126, 6, 102, 15, 110, 78, 8},
					),
					108,
					0,
					1,
				),
				label(alCat(lblPfx, "_gh")),
			)
		} else {
			return a1
		}
	}()
	return xaAeadGhashBlock(a2, 0)
}

// Emit `vaesenc ymm, ymm, [rsp + off]` (`last` selects vaesenclast).
// local
func xaAeadYaesM(acc any, y any, off any, last any) any {
	return xaAeadVxm(
		acc,
		1,
		1,
		2,
		y,
		func() any { if alTruthy(last) { return 221 }; return 220 }(),
		y,
		4,
		off,
		-1,
	)
}

// Emit `vpclmulqdq ymm_dst, ymm_src, [rsp + off], imm8`.
// local
func xaAeadYclmulM(acc any, dst any, src any, off any, imm any) any {
	return xaAeadVxm(acc, 1, 1, 3, src, 68, dst, 4, off, imm)
}

// Emit a VEX.128 `vpxor xmm_dst, xmm_a, xmm_b` (zeroes the upper lane of the destination).
// local
func xaAeadXvpxor(acc any, dst any, a any, b any) any {
	return xaAeadVx(acc, 0, 1, 1, a, 239, dst, b, -1)
}

// Apply AES rounds r..nr to ymm0..ymm3 with the broadcast round keys at `[rsp + 448 + 32 r]`.
// local
func xaAeadYenc4Loop(acc any, r any, nr any) any {
	off := (448 + (32 * r))
	lst := (r == nr)
	a0 := xaAeadYaesM(
		xaAeadYaesM(xaAeadYaesM(xaAeadYaesM(acc, 0, off, lst), 1, off, lst), 2, off, lst),
		3,
		off,
		lst,
	)
	if alTruthy(lst) {
		return a0
	} else {
		return xaAeadYenc4Loop(a0, (r + 1), nr)
	}
}

// Encrypt the 8 counter blocks in ymm0..ymm3 with `nr` rounds (round 0 is the key whitening XOR).
// local
func xaAeadYenc4(acc any, nr any) any {
	return xaAeadYenc4Loop(
		xaAeadYpxorM(
			xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448),
			3,
			3,
			4,
			448,
		),
		1,
		nr,
	)
}

// Accumulate the 4 carry-less products of block pair ymm `c` by H pair slot `j` into lo ymm12, hi ymm13 and middle
// ymm14 (`first` initializes them; temporary ymm15, and `c` is consumed).
// local
func xaAeadYghashAcc(acc any, c any, j any, first any) any {
	off := (928 + (32 * j))
	if alTruthy(first) {
		return xaAsm(
			xaAeadYclmulM(
				xaAeadYclmulM(xaAeadYclmulM(xaAeadYclmulM(acc, 12, c, off, 0), 13, c, off, 17), 14, c, off, 1),
				15,
				c,
				off,
				16,
			),
			vpxorYyy(14, 14, 15),
		)
	} else {
		a0 := xaAsm(xaAeadYclmulM(acc, 15, c, off, 0), vpxorYyy(12, 12, 15))
		a1 := xaAsm(xaAeadYclmulM(a0, 15, c, off, 17), vpxorYyy(13, 13, 15))
		a2 := xaAsm(xaAeadYclmulM(a1, 15, c, off, 1), vpxorYyy(14, 14, 15))
		return xaAsm(xaAeadYclmulM(a2, c, c, off, 16), vpxorYyy(14, 14, c))
	}
}

// Fold the two 128-bit lanes of ymm `r` into xmm `r` (VEX.128, temporary xmm15).
// local
func xaAeadYfoldLanes(acc any, r any) any {
	return xaAeadXvpxor(xaAeadVextracti128(acc, 15, r, 1), r, r, 15)
}

// Emit the aggregated 8-block GHASH of the big-endian block pairs in ymm `c0`..`c3` (memory order) into xmm10:
// X = (X ^ C0) * H^8 ^ C1 * H^7 ^ ... ^ C7 * H. The block products do not depend on X; X * H^8 is added after the
// lane fold, so the loop-carried chain is one 128-bit multiply plus the reduction. VEX-encoded throughout.
// local
func xaAeadYghash8(acc any, c0 any, c1 any, c2 any, c3 any) any {
	a0 := xaAeadYpshufbM(
		xaAeadYpshufbM(
			xaAeadYpshufbM(xaAeadYpshufbM(acc, c0, c0, 4, 1216), c1, c1, 4, 1216),
			c2,
			c2,
			4,
			1216,
		),
		c3,
		c3,
		4,
		1216,
	)
	a1 := xaAeadYghashAcc(xaAeadYghashAcc(a0, c0, 0, true), c1, 1, nil)
	a2 := xaAeadYghashAcc(xaAeadYghashAcc(a1, c2, 2, nil), c3, 3, nil)
	a3 := xaAeadYfoldLanes(xaAeadYfoldLanes(xaAeadYfoldLanes(a2, 12), 13), 14)
	a4 := xaAeadXvpxor(xaAeadVxm(a3, 0, 1, 3, 10, 68, 15, 4, 928, 0), 12, 12, 15)
	a5 := xaAeadXvpxor(xaAeadVxm(a4, 0, 1, 3, 10, 68, 15, 4, 928, 17), 13, 13, 15)
	a6 := xaAeadXvpxor(xaAeadVxm(a5, 0, 1, 3, 10, 68, 15, 4, 928, 1), 14, 14, 15)
	a7 := xaAeadXvpxor(xaAeadVxm(a6, 0, 1, 3, 10, 68, 15, 4, 928, 16), 14, 14, 15)
	a8 := xaAeadXvpxor(
		xaAeadXvpxor(
			xaAeadVx(xaAeadVx(a7, 0, 1, 1, 15, 115, 7, 14, 8), 0, 1, 1, 14, 115, 3, 14, 8),
			12,
			12,
			15,
		),
		13,
		13,
		14,
	)
	a9 := xaAeadXvpxor(
		xaAeadVx(xaAeadVx(a8, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78),
		12,
		12,
		14,
	)
	a10 := xaAeadXvpxor(
		xaAeadVx(xaAeadVx(a9, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78),
		12,
		12,
		14,
	)
	return xaAeadXvpxor(a10, 10, 13, 12)
}

// Move up to `k` instructions from the forward list `xs` onto the reverse accumulator `acc`; returns (acc . rest).
func xaAeadPushN(acc any, xs any, k any) any {
	if ((k == 0) || (xs == nil)) {
		return alCons(acc, xs)
	} else {
		return xaAeadPushN(alCons(alHead(xs), acc), alTail(xs), (k - 1))
	}
}

// Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on ymm0..ymm3.
// local
func xaAeadYround(acc any, r any, nr any) any {
	if (r == 0) {
		return xaAeadYpxorM(
			xaAeadYpxorM(xaAeadYpxorM(xaAeadYpxorM(acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448),
			3,
			3,
			4,
			448,
		)
	} else {
		off := (448 + (32 * r))
		lst := (r == nr)
		return xaAeadYaesM(
			xaAeadYaesM(xaAeadYaesM(xaAeadYaesM(acc, 0, off, lst), 1, off, lst), 2, off, lst),
			3,
			off,
			lst,
		)
	}
}

// Emit AES rounds r..nr on ymm0..ymm3 (zmm0..zmm3 when `z`), each followed by the next `k` instructions of the
// forward list `g` (the stitched GHASH), so the AES and carry-less multiply pipes overlap; any leftover instructions
// follow the last round.
// local
func xaAeadYstitch(acc any, r any, nr any, g any, k any, z any) any {
	pr := xaAeadPushN(
		func() any { if alTruthy(z) { return xaAeadZround(acc, r, nr) }; return xaAeadYround(acc, r, nr) }(),
		g,
		k,
	)
	if (r == nr) {
		return alHead(xaAeadPushN(alHead(pr), alTail(pr), 1000000))
	} else {
		return xaAeadYstitch(alHead(pr), (r + 1), nr, alTail(pr), k, z)
	}
}

// Emit 8 AES-CTR blocks with `nr` rounds stitched with the 8-block GHASH of ymm4, ymm5, ymm8, ymm9.
// local
func xaAeadYencGhash(acc any, nr any) any {
	g := reverse(xaAeadYghash8(nil, 4, 5, 8, 9))
	k := alDiv((alLen(g) + nr), (nr + 1))
	return xaAeadYstitch(acc, 0, nr, g, k, nil)
}

// Emit the 4 next counter-block pairs into ymm0..ymm3 (byte-swapped to big-endian) and advance ymm11 by 8.
// local
func xaAeadYctr(acc any) any {
	a0 := xaAeadYpadddM(
		xaAeadYpadddM(xaAeadYpadddM(xaAeadYpadddM(acc, 0, 11, 4, 1056), 1, 11, 4, 1088), 2, 11, 4, 1120),
		3,
		11,
		4,
		1152,
	)
	return xaAeadYpshufbM(
		xaAeadYpshufbM(
			xaAeadYpshufbM(xaAeadYpshufbM(xaAeadYpadddM(a0, 11, 11, 4, 1184), 0, 0, 4, 1216), 1, 1, 4, 1216),
			2,
			2,
			4,
			1216,
		),
		3,
		3,
		4,
		1216,
	)
}

// Emit `ymm(d_i) = ymm_i ^ [rsi + 32 i]; [rdx + 32 i] = ymm(d_i)` for the 4 keystream pairs into registers `ds`.
// local
func xaAeadYxorOut(acc any, ds any, i any) any {
	if (ds == nil) {
		return acc
	} else {
		return xaAeadYxorOut(
			xaAeadYst(xaAeadVxm(acc, 1, 1, 1, i, 239, alHead(ds), 6, (32 * i), -1), 2, (32 * i), alHead(ds)),
			alTail(ds),
			(i + 1),
		)
	}
}

// Emit `rsi += 128; rdx += 128; rcx -= 128`.
// local
func xaAeadYadvance(acc any) any {
	return xaAsm(acc, addRi(6, 128), addRi(2, 128), subRi(1, 128))
}

// Duplicate the 128-bit value at `[rsp + src]` into both lanes of the 32-byte slot at `[rsp + dst]` (clobbers xmm15).
// local
func xaAeadDupSlot(acc any, src any, dst any) any {
	return xaAsm(acc, movdquXm(15, 4, src), movdquMx(4, dst, 15), movdquMx(4, (dst + 16), 15))
}

// Copy round keys rk[r..nr] into their broadcast slots.
// local
func xaAeadYrkLoop(acc any, r any, nr any) any {
	if (r > nr) {
		return acc
	} else {
		return xaAeadYrkLoop(xaAeadDupSlot(acc, (16 * r), (448 + (32 * r))), (r + 1), nr)
	}
}

// Store the H^k' values at `[rsp + lo-src]` and `[rsp + hi-src]` as one 32-byte pair slot at `[rsp + dst]`.
// local
func xaAeadHpair(acc any, loSrc any, hiSrc any, dst any) any {
	return xaAsm(
		acc,
		movdquXm(15, 4, loSrc),
		movdquMx(4, dst, 15),
		movdquXm(15, 4, hiSrc),
		movdquMx(4, (dst + 16), 15),
	)
}

// Fill the VAES broadcast round keys, counter steps, and byte-swap mask in `[rsp + 448..1247]`.
// local
func xaAeadVaesFrameTail(acc any, nr any) any {
	a6 := xaAeadStoreU32s(
		xaAeadStoreU32s(
			xaAeadYrkLoop(acc, 0, nr),
			0,
			1056,
			[]any{1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0},
		),
		0,
		1120,
		[]any{5, 0, 0, 0, 6, 0, 0, 0, 7, 0, 0, 0, 8, 0, 0, 0},
	)
	a7 := xaAeadStoreU32s(a6, 0, 1184, []any{8, 0, 0, 0, 8, 0, 0, 0})
	return xaAeadStoreU32s(
		a7,
		0,
		1216,
		[]any{202182159, 134810123, 67438087, 66051, 202182159, 134810123, 67438087, 66051},
	)
}

// With flags bit 3 (r8 = ctx, xmm10 = H^4'), compute H^5'..H^8' and fill the VAES frame: broadcast round keys,
// H pairs, counter steps and the ymm byte-swap mask (label prefix `p`).
// local
func xaAeadVaesSetup(acc any, nr any, p any) any {
	a0 := xaAsm(acc, movRm(0, 8, 72), andRi(0, 72), cmpRi(0, 8), jcc("ne", alCat(p, "_novaes")))
	a1 := xaAsm(xaAeadGhashMul(a0), movdquMx(4, 1248, 10))
	a2 := xaAsm(xaAeadGhashMul(a1), movdquMx(4, 1264, 10))
	a3 := xaAsm(xaAeadGhashMul(a2), movdquMx(4, 1280, 10))
	a4 := xaAsm(xaAeadGhashMul(a3), movdquMx(4, 1296, 10))
	a5 := xaAeadHpair(
		xaAeadHpair(xaAeadHpair(xaAeadHpair(a4, 1296, 1280, 928), 1264, 1248, 960), 368, 352, 992),
		336,
		320,
		1024,
	)
	return xaAsm(xaAeadVaesFrameTail(a5, nr), label(alCat(p, "_novaes")))
}

// Emit the VAES CTR loops (128 bytes per iteration), entered with rsi = in, rdx = out, rcx = remaining,
// r9 = is_decrypt, r8 = ctx; both fall through to the 4-block loop with fewer than 128 bytes left. Seal hashes the
// previous iteration's ciphertext (kept in ymm4, ymm5, ymm8, ymm9) while encrypting the next 8 blocks; open hashes the
// 8 ciphertext blocks it is decrypting.
// local
func xaAeadVaesCtr(acc any, nr any, p any) any {
	a0 := xaAsm(
		xaAeadVinserti128(
			xaAsm(
				acc,
				movRm(0, 8, 72),
				andRi(0, 72),
				cmpRi(0, 8),
				jcc("ne", alCat(p, "_bulk4")),
				cmpRi(1, 128),
				jcc("b", alCat(p, "_bulk4")),
				vzeroupper(),
			),
			11,
			11,
			11,
			1,
		),
		cmpRi(9, 0),
		jcc("ne", alCat(p, "_v8o")),
	)
	a1 := xaAeadYadvance(xaAeadYxorOut(xaAeadYenc4(xaAeadYctr(a0), nr), []any{4, 5, 8, 9}, 0))
	a2 := xaAsm(a1, label(alCat(p, "_v8s")), cmpRi(1, 128), jcc("b", alCat(p, "_v8s_end")))
	a3 := xaAeadYadvance(xaAeadYxorOut(xaAeadYencGhash(xaAeadYctr(a2), nr), []any{4, 5, 8, 9}, 0))
	a4 := xaAeadYghash8(xaAsm(a3, jmp(alCat(p, "_v8s")), label(alCat(p, "_v8s_end"))), 4, 5, 8, 9)
	a5 := xaAsm(
		a4,
		jmp(alCat(p, "_v8_end")),
		label(alCat(p, "_v8o")),
		cmpRi(1, 128),
		jcc("b", alCat(p, "_v8_end")),
	)
	a6 := xaAeadYctr(xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a5, 4, 6, 0), 5, 6, 32), 8, 6, 64), 9, 6, 96))
	a7 := xaAeadYadvance(xaAeadYxorOut(xaAeadYencGhash(a6, nr), []any{0, 1, 2, 3}, 0))
	return xaAsm(
		a7,
		jmp(alCat(p, "_v8o")),
		label(alCat(p, "_v8_end")),
		vzeroupper(),
		movdquXm(8, 4, 320),
		movdquXm(9, 4, 384),
	)
}

// Fold the middle zmm `mid` into zmm `lo` / `hi` and reduce every 128-bit lane into `hi` with the constant at
// `[rsp + 1472]` (two folds, as in `xa-aead-ghash-reduce`; temporary `t`).
// local
func xaAeadZreduce(acc any, lo any, hi any, mid any, t any) any {
	a0 := xaAeadEv(xaAeadEv(acc, 2, 1, 1, 0, t, 115, 7, mid, 8), 2, 1, 1, 0, mid, 115, 3, mid, 8)
	a1 := xaAeadEvm(
		xaAeadZxor(xaAeadZxor(a0, lo, lo, t), hi, hi, mid),
		2,
		1,
		3,
		0,
		lo,
		68,
		t,
		4,
		1472,
		64,
		0,
	)
	a2 := xaAeadEvm(
		xaAeadZxor(xaAeadEv(a1, 2, 1, 1, 0, 0, 112, lo, lo, 78), lo, lo, t),
		2,
		1,
		3,
		0,
		lo,
		68,
		t,
		4,
		1472,
		64,
		0,
	)
	return xaAeadZ3(xaAeadEv(a2, 2, 1, 1, 0, 0, 112, lo, lo, 78), 3, 1, 37, hi, lo, t, 150)
}

// Emit one 16-block paired Karatsuba GHASH part over big-endian block quads zmm4..zmm7 with H quads at `[r10 + q]`
// and Karatsuba middles at `[r10 + qk]`: `init` starts new lo / hi / mid_k sums, `xin` folds X into the first block,
// and `red` finishes `mid = mid_k ^ lo ^ hi`, reduces, and folds the 4 lanes into xmm10 (X).
// local
func xaAeadZghashPart(acc any, nr any, q any, qk any, xin any, init any, red any) any {
	a0 := xaAeadGcmZghashKPair(xaAeadGcmZghashKPair(acc, 0, init, nr, q, qk, xin), 2, nil, nr, q, qk, xin)
	if alTruthy(red) {
		return xaAeadXvpxor(
			xaAeadVextracti128(
				xaAeadVx(
					xaAeadEv(
						xaAeadZreduce(xaAeadZ3(a0, 3, 1, 37, 14, 8, 9, 150), 8, 9, 14, 12),
						2,
						1,
						3,
						1,
						0,
						59,
						9,
						12,
						1,
					),
					1,
					1,
					1,
					9,
					239,
					9,
					12,
					-1,
				),
				12,
				9,
				1,
			),
			10,
			9,
			12,
		)
	} else {
		return a0
	}
}

// Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on zmm0..zmm3 with round key zmm(16 + r).
// local
func xaAeadZround(acc any, r any, nr any) any {
	k := (16 + r)
	o := func() any {
		if (r == 0) {
			return 239
		} else if (r == nr) {
			return 221
		} else {
			return 220
		}
	}()
	m := func() any { if (r == 0) { return 1 }; return 2 }()
	return xaAeadZ3(
		xaAeadZ3(
			xaAeadZ3(xaAeadZ3(acc, m, 0, o, 0, 0, k, -1), m, 0, o, 1, 1, k, -1),
			m,
			0,
			o,
			2,
			2,
			k,
			-1,
		),
		m,
		0,
		o,
		3,
		3,
		k,
		-1,
	)
}

// Emit the next 16 byte-swapped counter blocks into zmm0..zmm3 and advance zmm13 by 16.
// local
func xaAeadZctr(acc any) any {
	a0 := xaAeadZ3(xaAeadZ3(acc, 1, 0, 254, 1, 13, 15, -1), 2, 0, 0, 0, 13, 31, -1)
	a1 := xaAeadZ3(xaAeadZ3(a0, 1, 0, 254, 2, 1, 15, -1), 2, 0, 0, 1, 1, 31, -1)
	a2 := xaAeadZ3(xaAeadZ3(a1, 1, 0, 254, 3, 2, 15, -1), 2, 0, 0, 2, 2, 31, -1)
	return xaAeadZ3(xaAeadZ3(a2, 1, 0, 254, 13, 3, 15, -1), 2, 0, 0, 3, 3, 31, -1)
}

// Emit `zmm(d_i) = zmm_i ^ [rsi + 64 i]; [rdx + 64 i] = zmm(d_i)` for the 4 keystream quads into registers `ds`,
// then `rsi += 256; rdx += 256; rcx -= 256` once `ds` is exhausted.
// local
func xaAeadZxorOut(acc any, ds any, i any) any {
	if (ds == nil) {
		return xaAsm(acc, addRi(6, 256), addRi(2, 256), subRi(1, 256))
	} else {
		return xaAeadZxorOut(
			xaAeadZst(
				xaAeadEvm(acc, 2, 1, 1, 0, i, 239, alHead(ds), 6, (64 * i), 64, -1),
				2,
				(64 * i),
				alHead(ds),
			),
			alTail(ds),
			(i + 1),
		)
	}
}

// Emit one 256-byte iteration: the next 16 counter blocks, `nr` AES rounds stitched with the reverse instruction
// list `g` (a GHASH part, or nil), and the output XOR into registers `ds`.
// local
func xaAeadZstep(acc any, nr any, g any, ds any) any {
	gl := reverse(g)
	return xaAeadZxorOut(
		xaAeadYstitch(xaAeadZctr(acc), 0, nr, gl, alDiv((alLen(gl) + nr), (nr + 1)), true),
		ds,
		0,
	)
}

// Load the 4 ciphertext quads at `[rsi]` into zmm4..zmm7.
// local
func xaAeadZld4(acc any) any {
	return xaAeadZld(xaAeadZld(xaAeadZld(xaAeadZld(acc, 4, 6, 0), 5, 6, 64), 6, 6, 128), 7, 6, 192)
}

// Broadcast round keys rk[r..nr] from `[base + off0 + 16*r]` into zmm(16 + r).
// local
func xaAeadZrkLoop(acc any, base any, off0 any, r any, nr any) any {
	if (r > nr) {
		return acc
	} else {
		return xaAeadZrkLoop(
			xaAeadEvm(acc, 2, 1, 2, 0, 0, 90, (16 + r), base, (off0 + (16 * r)), 16, -1),
			base,
			off0,
			(r + 1),
			nr,
		)
	}
}

// Fill the zmm state: counters xmm11 + 1..4 in zmm13, byte-swap mask, reduction constant, counter step (zmm15),
// round keys (directly from cache on cached calls to avoid store-to-load stalls), and base pointer r10.
// local
func xaAeadZsetup(acc any, nr any, p any) any {
	a0 := xaAeadVxm(
		xaAeadVxm(
			xaAeadVxm(xaAeadVxm(acc, 0, 1, 1, 11, 254, 0, 4, 304, -1), 0, 1, 1, 0, 254, 1, 4, 304, -1),
			0,
			1,
			1,
			1,
			254,
			2,
			4,
			304,
			-1,
		),
		0,
		1,
		1,
		2,
		254,
		3,
		4,
		304,
		-1,
	)
	a1 := xaAeadEv(
		xaAeadEv(xaAeadEv(a0, 2, 1, 3, 0, 0, 56, 13, 1, 1), 2, 1, 3, 0, 13, 56, 13, 2, 2),
		2,
		1,
		3,
		0,
		13,
		56,
		13,
		3,
		3,
	)
	a2 := xaAeadZbcast(xaAsm(a1, movdquMx(4, 1536, 6)), 31, 1536)
	a3 := xaAeadZst(xaAeadZbcast(xaAsm(a2, movdquMx(4, 256, 7)), 12, 256), 4, 1472, 12)
	a4 := xaAsm(a3, movRm(0, 8, 96), cmpRi(0, 0), jcc("ne", alCat(p, "_z_ch")))
	a5 := xaAeadGcmZhpowTo(xaAeadZrkLoop(a4, 4, 0, 0, nr), 4)
	a6 := func() any {
		if (nr == 10) {
			return xaAeadEv(
				xaAeadEv(
					xaAeadEv(xaAeadEv(a5, 2, 1, 1, 1, 0, 111, 27, 8, -1), 2, 1, 1, 1, 0, 111, 28, 4, -1),
					2,
					1,
					1,
					1,
					0,
					111,
					29,
					2,
					-1,
				),
				2,
				1,
				1,
				1,
				0,
				111,
				30,
				0,
				-1,
			)
		} else {
			return a5
		}
	}()
	a7 := xaAeadZrkLoop(
		xaAsm(a6, movRr(10, 4), jmp(alCat(p, "_z_hd")), label(alCat(p, "_z_ch")), movRm(10, 8, 88)),
		10,
		64,
		0,
		nr,
	)
	a8 := func() any {
		if (nr == 10) {
			return xaAeadZld(
				xaAeadZld(xaAeadZld(xaAeadZld(a7, 27, 10, 960), 28, 10, 1024), 29, 10, 1088),
				30,
				10,
				1152,
			)
		} else {
			return a7
		}
	}()
	return xaAeadZbcast(
		xaAeadStoreU32s(xaAsm(a8, label(alCat(p, "_z_hd"))), 0, 256, []any{4, 0, 0, 0}),
		15,
		256,
	)
}

// Zero zmm`i`..zmm31 (vzeroupper does not reach them).
// local
func xaAeadZwipeRegs(acc any, i any) any {
	if (i > 31) {
		return acc
	} else {
		return xaAeadZwipeRegs(xaAeadZxor(acc, i, i, i), (i + 1))
	}
}

// Leave the zmm path: last used counter into xmm11, clear the upper register state, reload the xmm constants
// (mask, reduction constant, H^1' and its middle) and wipe zmm16..zmm31 (frame slots are wiped in xa-aead-gcm-wipe-any).
// local
func xaAeadZexit(acc any) any {
	a0 := xaAeadVxm(xaAeadEv(acc, 2, 1, 3, 0, 0, 57, 13, 11, 0), 0, 1, 1, 11, 250, 11, 4, 304, -1)
	a1 := xaAsm(
		a0,
		vzeroupper(),
		movdquXm(6, 4, 1536),
		movdquXm(7, 4, 1472),
		movdquXm(8, 4, 320),
		movdquXm(9, 4, 384),
	)
	return xaAeadZwipeRegs(xaAeadZxor(a1, 16, 16, 16), 17)
}

// Emit the 16-block CTR loops for flags bit 6 with at least 256 bytes, entered like `xa-aead-vaes-ctr` and leaving
// fewer than 64 bytes (draining 64..255 B remainders via `xa-aead-gcm-ztail`). Seal hashes each iteration's ciphertext
// (zmm4..zmm7) during the next one: the first 16 blocks of each 32-block group by Q4..Q7, the second by Q0..Q3 with
// the reduction; a pending group half is flushed after the loop. Open hashes 32 blocks per two iterations, last 16 by Q0..Q3.
// local
func xaAeadZaesCtr(acc any, nr any, p any) any {
	a0 := xaAsm(
		acc,
		movRm(0, 8, 72),
		testRi(0, 64),
		jcc("e", alCat(p, "_z_skip")),
		cmpRi(1, 256),
		jcc("b", alCat(p, "_z_skip")),
		vzeroupper(),
	)
	a1 := xaAsm(
		xaAeadZstep(
			xaAsm(xaAeadZsetup(a0, nr, p), cmpRi(9, 0), jcc("ne", alCat(p, "_zo"))),
			nr,
			nil,
			[]any{4, 5, 6, 7},
		),
		label(alCat(p, "_zs1")),
		cmpRi(1, 256),
		jcc("b", alCat(p, "_zf1")),
	)
	a2 := xaAsm(
		xaAeadZstep(a1, nr, xaAeadZghashPart(nil, nr, 1216, 704, true, true, nil), []any{4, 5, 6, 7}),
		cmpRi(1, 256),
		jcc("b", alCat(p, "_zf2")),
	)
	a3 := xaAsm(
		xaAeadZstep(a2, nr, xaAeadZghashPart(nil, nr, 960, 448, nil, nil, true), []any{4, 5, 6, 7}),
		jmp(alCat(p, "_zs1")),
		label(alCat(p, "_zf1")),
	)
	a4 := xaAsm(
		xaAeadZghashPart(a3, nr, 960, 448, true, true, true),
		jmp(alCat(p, "_zx")),
		label(alCat(p, "_zf2")),
		cmpRi(1, 176),
		jcc("b", alCat(p, "_zf2p")),
	)
	a4b := xaAsm(
		xaAeadGcmZtail11Stitched(a4, nr, p, xaAeadZghashPart(nil, nr, 960, 448, nil, nil, true)),
		label(alCat(p, "_zf2p")),
	)
	a5 := xaAsm(
		xaAeadZghashPart(a4b, nr, 960, 448, nil, nil, true),
		jmp(alCat(p, "_zx")),
		label(alCat(p, "_zo")),
		cmpRi(1, 512),
		jcc("b", alCat(p, "_zo1")),
	)
	a6 := xaAeadZstep(
		xaAeadZld4(a5),
		nr,
		xaAeadZghashPart(nil, nr, 1216, 704, true, true, nil),
		[]any{0, 1, 2, 3},
	)
	a7 := xaAsm(
		xaAeadZstep(
			xaAeadZld4(a6),
			nr,
			xaAeadZghashPart(nil, nr, 960, 448, nil, nil, true),
			[]any{0, 1, 2, 3},
		),
		jmp(alCat(p, "_zo")),
		label(alCat(p, "_zo1")),
		cmpRi(1, 256),
		jcc("b", alCat(p, "_zx")),
	)
	a8 := xaAeadZstep(
		xaAeadZld4(a7),
		nr,
		xaAeadZghashPart(nil, nr, 960, 448, true, true, true),
		[]any{0, 1, 2, 3},
	)
	return xaAsm(
		xaAeadZexit(xaAeadGcmZtail(xaAsm(a8, label(alCat(p, "_zx"))), nr, p)),
		label(alCat(p, "_z_skip")),
	)
}

// Emit the 4-block (64 B per iteration) AES-CTR + aggregated GHASH bulk loop with `nr` rounds and label prefix `p`.
// On entry: rsi=in_ptr, rdx=out_ptr, rcx=rem_len, r9=is_decrypt.
// local
func xaAeadGcmBulk4Onto(acc any, nr any, p any) any {
	a0 := xaAsm(
		acc,
		label(alCat(p, "_bulk4")),
		cmpRi(1, 64),
		jcc("b", alCat(p, "_bulk1")),
		movdquXm(12, 4, 304),
		padddXx(11, 12),
		movdqaXx(0, 11),
		pshufbXx(0, 6),
		padddXx(11, 12),
		movdqaXx(1, 11),
		pshufbXx(1, 6),
		padddXx(11, 12),
		movdqaXx(2, 11),
		pshufbXx(2, 6),
		padddXx(11, 12),
		movdqaXx(3, 11),
		pshufbXx(3, 6),
	)
	a1 := xaAeadEnc4(a0, nr)
	a2 := xaAsm(
		a1,
		movdquXm(4, 6, 0),
		movdquXm(5, 6, 16),
		pxorXx(0, 4),
		pxorXx(1, 5),
		movdquMx(2, 0, 0),
		movdquMx(2, 16, 1),
		movdquXm(12, 6, 32),
		movdquXm(13, 6, 48),
		pxorXx(2, 12),
		pxorXx(3, 13),
		movdquMx(2, 32, 2),
		movdquMx(2, 48, 3),
		cmpRi(9, 0),
		jcc("e", alCat(p, "_bulk4_h")),
		movdqaXx(0, 4),
		movdqaXx(1, 5),
		movdqaXx(2, 12),
		movdqaXx(3, 13),
		label(alCat(p, "_bulk4_h")),
	)
	a3 := xaAeadGhash4(a2)
	return xaAsm(a3, addRi(6, 64), addRi(2, 64), subRi(1, 64), jmp(alCat(p, "_bulk4")))
}

// Emit the 1-block + partial-tail AES-CTR + GHASH epilogue with `nr` rounds and label prefix `p` (seal hashes the
// ciphertext it writes, open the ciphertext it reads).
// local
func xaAeadGcmTailOnto(acc any, nr any, p any) any {
	a0 := xaAsm(
		acc,
		label(alCat(p, "_bulk1")),
		cmpRi(1, 16),
		jcc("b", alCat(p, "_rem")),
		movdquXm(12, 4, 304),
		padddXx(11, 12),
		movdqaXx(0, 11),
		pshufbXx(0, 6),
	)
	a1 := xaAeadEnc1(a0, 0, nr)
	a2 := xaAsm(
		a1,
		movdquXm(4, 6, 0),
		pxorXx(0, 4),
		movdquMx(2, 0, 0),
		cmpRi(9, 0),
		jcc("e", alCat(p, "_bulk1_h")),
		movdqaXx(0, 4),
		label(alCat(p, "_bulk1_h")),
	)
	a3 := xaAeadGhashBlock(a2, 0)
	a4 := xaAsm(
		a3,
		addRi(6, 16),
		addRi(2, 16),
		subRi(1, 16),
		jmp(alCat(p, "_bulk1")),
		label(alCat(p, "_rem")),
		movRm(8, 4, 272),
		movRm(0, 8, 104),
		cmpRi(1, 0),
		jcc("ne", alCat(p, "_rem_go")),
		cmpRi(9, 0),
		jcc("ne", alCat(p, "_payload_done")),
		cmpRi(0, 0),
		jcc("e", alCat(p, "_payload_done")),
		label(alCat(p, "_rem_go")),
		movdquXm(12, 4, 304),
		padddXx(11, 12),
		movdqaXx(0, 11),
		pshufbXx(0, 6),
	)
	a5 := xaAeadEnc1(a4, 0, nr)
	a6 := xaAsm(
		a5,
		movdquMx(4, 256, 0),
		pxorXx(1, 1),
		movdquMx(4, 288, 1),
		xorRr(10, 10),
		cmpRi(1, 0),
		jcc("e", alCat(p, "_rem_tail")),
		label(alCat(p, "_rem_lp")),
		movzxRm8(0, 6, 0),
		movRr(11, 4),
		addRi(11, 256),
		addRr(11, 10),
		movzxRm8(8, 11, 0),
		xorRr(8, 0),
		movMr8(2, 0, 8),
		cmpRi(9, 0),
		cmovcc("ne", 8, 0),
		movRr(11, 4),
		addRi(11, 288),
		addRr(11, 10),
		movMr8(11, 0, 8),
		addRi(6, 1),
		addRi(2, 1),
		addRi(10, 1),
		cmpRr(10, 1),
		jcc("b", alCat(p, "_rem_lp")),
		label(alCat(p, "_rem_tail")),
		cmpRi(9, 0),
		jcc("ne", alCat(p, "_rem_gh")),
		movRm(8, 4, 272),
		movRm(0, 8, 104),
		cmpRi(0, 0),
		jcc("e", alCat(p, "_rem_gh")),
		andRi(0, 255),
		movRr(11, 4),
		addRi(11, 256),
		addRr(11, 10),
		movzxRm8(8, 11, 0),
		xorRr(8, 0),
		movMr8(2, 0, 8),
		movRr(11, 4),
		addRi(11, 288),
		addRr(11, 10),
		movMr8(11, 0, 8),
		label(alCat(p, "_rem_gh")),
		movdquXm(0, 4, 288),
	)
	return xaAeadGhashBlock(a6, 0)
}

// Build J0 in big-endian byte order into xmm11 (clobbers rax, rcx, rdx, rsi, r10, xmm0, xmm10, xmm12..15; keeps r8 = ctx).
// Fast path when ctx[80] == 12: J0 = nonce(12) || 0x00000001; else NIST SP 800-38D §7.1 GHASH(H, iv || pad || len).
// local
func xaAeadGcmJ0Onto(acc any, p any) any {
	a0 := xaAsm(
		acc,
		movRm(6, 8, 8),
		movRm(1, 8, 80),
		cmpRi(1, 12),
		jcc("ne", alCat(p, "_j0_iv")),
		movRm(0, 6, 0),
		movMr(4, 256, 0),
		movRm32(0, 6, 8),
		movMr32(4, 264, 0),
		movRi(0, 16777216),
		movMr32(4, 268, 0),
		movdquXm(11, 4, 256),
		jmp(alCat(p, "_j0_done")),
		label(alCat(p, "_j0_iv")),
		pxorXx(10, 10),
		label(alCat(p, "_iv_lp")),
		cmpRi(1, 16),
		jcc("b", alCat(p, "_iv_rem")),
		movdquXm(0, 6, 0),
	)
	a1 := xaAeadGhashBlock(a0, 0)
	a2 := xaAsm(
		a1,
		addRi(6, 16),
		subRi(1, 16),
		jmp(alCat(p, "_iv_lp")),
		label(alCat(p, "_iv_rem")),
		cmpRi(1, 0),
		jcc("e", alCat(p, "_iv_len")),
	)
	a3 := xaAsm(
		xaAeadGhashPartial(a2, alCat(p, "_iv"), nil),
		label(alCat(p, "_iv_len")),
		movRm(0, 8, 80),
		shlRi(0, 3),
		movMr(4, 256, 0),
		xorRr(0, 0),
		movMr(4, 264, 0),
		movdquXm(0, 4, 256),
		pxorXx(10, 0),
	)
	a4 := xaAeadGhashMul(a3)
	return xaAsm(a4, movdqaXx(11, 10), pshufbXx(11, 6), label(alCat(p, "_j0_done")))
}

// Emit GCM key-schedule + H-power setup with optional pre-expanded cache (ctx[88]=cache_ptr, ctx[96]=0 uncached /
// 1 MISS populate / 2 HIT reuse). Leaves r8 = ctx, xmm6 = bswap, xmm7 = poly, xmm8 = H^1', xmm9 = H^1'_k.
// local
func xaAeadGcmKeySetup(acc any, nr any, p any) any {
	a0 := xaAeadLoadXmm128(
		xaAeadLoadXmm128(
			xaAeadStoreU32s(acc, 0, 304, []any{1, 0, 0, 0}),
			6,
			0,
			256,
			[]any{202182159, 134810123, 67438087, 66051},
		),
		7,
		0,
		256,
		[]any{0, 3254779904, 0, 0},
	)
	a1 := xaAsm(
		a0,
		movRm(8, 4, 272),
		movRm(0, 8, 96),
		cmpRi(0, 2),
		jcc("e", alCat(p, "_chit")),
		movRm(7, 8, 0),
	)
	a2 := xaAeadEnc1(xaAsm(xaAeadExpandOnto(a1, nr), pxorXx(8, 8)), 8, nr)
	a3 := xaAeadVaesSetup(
		xaAsm(xaAeadGcmHpowersOnto(xaAeadGhashInitH(xaAsm(a2, pshufbXx(8, 6)))), movRm(8, 4, 272)),
		nr,
		p,
	)
	a4 := xaAsm(a3, movRm(0, 8, 96), cmpRi(0, 1), jcc("ne", alCat(p, "_sj0")), movRm(10, 8, 88))
	a5 := xaAeadGcmCopy16(xaAeadGcmCopy16(a4, 10, 64, 4, 0, (nr + 1)), 10, 320, 4, 320, 8)
	a6 := xaAsm(
		a5,
		movRm(0, 8, 72),
		testRi(0, 64),
		jcc("ne", alCat(p, "_cmz")),
		andRi(0, 72),
		cmpRi(0, 8),
		jcc("ne", alCat(p, "_sj0")),
	)
	a7 := xaAsm(
		xaAeadGcmCopy16(a6, 10, 1472, 4, 928, 8),
		jmp(alCat(p, "_sj0")),
		label(alCat(p, "_cmz")),
		vzeroupper(),
		movdquMx(4, 1536, 6),
		movdquMx(4, 256, 7),
	)
	a8 := xaAeadGcmZhpowTo(xaAeadZst(xaAeadZbcast(a7, 12, 256), 4, 1472, 12), 10)
	a9 := xaAsm(
		a8,
		vzeroupper(),
		movdquXm(6, 4, 1536),
		movdquXm(7, 4, 1472),
		movdquXm(8, 4, 320),
		movdquXm(9, 4, 384),
		jmp(alCat(p, "_sj0")),
		label(alCat(p, "_chit")),
		movRm(10, 8, 88),
	)
	a10 := xaAsm(
		xaAeadGcmCopy16(a9, 4, 0, 10, 64, (nr + 1)),
		movdquXm(8, 10, 320),
		movdquXm(9, 10, 384),
		movRm(0, 8, 72),
		testRi(0, 64),
		jcc("e", alCat(p, "_ch4")),
		movRm(0, 8, 40),
		cmpRi(0, 256),
		jcc("b", alCat(p, "_ch4")),
		movdquMx(4, 320, 8),
		movdquMx(4, 384, 9),
		jmp(alCat(p, "_sj0")),
		label(alCat(p, "_ch4")),
	)
	a11 := xaAsm(
		xaAeadGcmCopy16(a10, 4, 320, 10, 320, 8),
		movRm(0, 8, 72),
		andRi(0, 72),
		cmpRi(0, 8),
		jcc("ne", alCat(p, "_sj0")),
	)
	return xaAsm(
		xaAeadVaesFrameTail(xaAeadGcmCopy16(a11, 4, 928, 10, 1472, 8), nr),
		label(alCat(p, "_sj0")),
	)
}

// Emit GCM setup for `nr` rounds: key schedule / cache load, constants, H^1..H^4, VAES setup, J0 and E(K, J0), zero X,
// then GHASH AAD. Leaves r8 = ctx.
// local
func xaAeadGcmSetupOnto(acc any, nr any, p any) any {
	a5 := xaAsm(xaAeadGcmJ0Onto(xaAeadGcmKeySetup(acc, nr, p), p), movdqaXx(0, 11))
	a6 := xaAeadEnc1(a5, 0, nr)
	a7 := xaAsm(
		a6,
		movdquMx(4, 240, 0),
		pshufbXx(11, 6),
		pxorXx(10, 10),
		movRm(6, 8, 16),
		movRm(1, 8, 24),
		label(alCat(p, "_aad_lp")),
		cmpRi(1, 16),
		jcc("b", alCat(p, "_aad_rem")),
		movdquXm(0, 6, 0),
	)
	a8 := xaAeadGhashBlock(a7, 0)
	a9 := xaAsm(
		a8,
		addRi(6, 16),
		subRi(1, 16),
		jmp(alCat(p, "_aad_lp")),
		label(alCat(p, "_aad_rem")),
		cmpRi(1, 0),
		jcc("e", alCat(p, "_aad_done")),
	)
	return xaAsm(
		xaAeadGhashPartial(a9, alCat(p, "_aad"), true),
		label(alCat(p, "_aad_done")),
		movRm(8, 4, 272),
	)
}

// Zero the first 1472 bytes of the GCM frame (round keys, H powers, Q/Qk, keystream and tag scratch) and xmm0..xmm15
// before return (legacy SSE only, so the AES-NI path never needs AVX; the VAES loops already ran vzeroupper and the
// zmm loop wiped zmm16..zmm31).
// local
func xaAeadGcmWipe(acc any) any {
	return xaAeadZeroXmms(xaAeadWipe16(xaAsm(acc, pxorXx(1, 1)), 0, 92), 0)
}

// Zero the first 1472 frame bytes with 23 512-bit stores, then every zmm0..zmm15 (`vzeroall`), when flags bit 6 is set
// (r8 = ctx), else run `xa-aead-gcm-wipe`; label prefix `p`.
// local
func xaAeadGcmWipeAny(acc any, p any) any {
	a0 := xaAsm(acc, movRm(9, 8, 72), testRi(9, 64), jcc("e", alCat(p, "_wsse")))
	return xaAsm(
		xaAeadGcmWipe(
			xaAsm(
				xaAeadVzeroall(xaAeadZwipeFrame(xaAeadZxor(a0, 0, 0, 0), 0, 23)),
				jmp(alCat(p, "_wdone")),
				label(alCat(p, "_wsse")),
			),
		),
		label(alCat(p, "_wdone")),
	)
}

// Store `n` zero zmm words (zmm0 must be zero) from `[rsp + off]`.
// local
func xaAeadZwipeFrame(acc any, off any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaAeadZwipeFrame(xaAeadZst(acc, 4, off, 0), (off + 64), (n - 1))
	}
}

// Emit AES-NI/PCLMULQDQ GCM `name` with `nr` rounds and local label prefix `p`, one pass over the payload. Seal
// writes the tag; open hashes the ciphertext while decrypting, compares the tag in constant time and wipes the output
// on mismatch. Return 1 on success, 0 on tag mismatch.
// local
func xaRtAeadGcmOnto(acc any, nr any, name any, p any) any {
	a0 := xaAsm(acc, label(name), subRi(4, 1600), movMr(4, 272, 7))
	a11 := xaAsm(
		xaAeadGcmSetupOnto(a0, nr, p),
		movRm(8, 4, 272),
		movRm(6, 8, 32),
		movRm(1, 8, 40),
		movRm(2, 8, 48),
		movRm(9, 8, 64),
	)
	a13 := xaAeadGcmTailOnto(
		xaAeadGcmBulk4Onto(xaAeadVaesCtr(xaAeadZaesCtr(a11, nr, p), nr, p), nr, p),
		nr,
		p,
	)
	a14 := xaAsm(
		a13,
		label(alCat(p, "_payload_done")),
		movRm(8, 4, 272),
		movRm(0, 8, 40),
		cmpRi(9, 0),
		jcc("ne", alCat(p, "_len_nt")),
		movRm(10, 8, 104),
		cmpRi(10, 0),
		jcc("e", alCat(p, "_len_nt")),
		addRi(0, 1),
		label(alCat(p, "_len_nt")),
		shlRi(0, 3),
		movMr(4, 256, 0),
		movRm(0, 8, 24),
		shlRi(0, 3),
		movMr(4, 264, 0),
		movdquXm(0, 4, 256),
		pxorXx(10, 0),
	)
	a15 := xaAeadGhashMul(a14)
	a16 := xaAsm(
		a15,
		pshufbXx(10, 6),
		movdquXm(0, 4, 240),
		pxorXx(10, 0),
		movRm(2, 8, 56),
		cmpRi(9, 0),
		jcc("e", alCat(p, "_store_tag")),
		movdquXm(0, 2, 0),
		pxorXx(10, 0),
		movdquMx(4, 256, 10),
		movRm(0, 4, 256),
		movRm(2, 4, 264),
		orRr(0, 2),
		jcc("e", alCat(p, "_success")),
		movRm(1, 8, 40),
		movRm(7, 8, 48),
		xorRr(0, 0),
		ascii(xaMdBytesLoop([]any{243, 170}, nil)),
		xorRr(0, 0),
		jmp(alCat(p, "_exit")),
		label(alCat(p, "_store_tag")),
		movdquMx(2, 0, 10),
		label(alCat(p, "_success")),
		movRi(0, 1),
		label(alCat(p, "_exit")),
		movRm(8, 4, 272),
	)
	return xaAsm(xaAeadGcmWipeAny(a16, p), addRi(4, 1600), ret())
}

// Emit the AES-128-GCM leaf `rt_aead_aes128_gcm_hw` (10 rounds).
// local
func xaRtAeadGcm128Onto(acc any) any {
	return xaRtAeadGcmOnto(acc, 10, "rt_aead_aes128_gcm_hw", ".Lgcm")
}

// Emit the AES-256-GCM leaf `rt_aead_aes256_gcm_hw` (14 rounds).
// local
func xaRtAeadGcm256Onto(acc any) any {
	return xaRtAeadGcmOnto(acc, 14, "rt_aead_aes256_gcm_hw", ".Lg256")
}

// Emit the Poly1305 multiply head for `h + m + 2^128` (m = 16 bytes at `[base + disp]`): with `bmi2` via mulx,
// else via mul. Leaves d0 = r8:r14 = h0*r0 + h1*s1 and r10:r9 = h0*r1 + h1*r0 (clobbers rax, rdx).
// local
func xaAeadPolyHead(acc any, base any, disp any, bmi2 any) any {
	a0 := xaAeadAdcRi8(xaAeadAdcqM(xaAeadAddqM(acc, 14, base, disp), 3, base, (disp + 8)), 5, 1)
	if alTruthy(bmi2) {
		a1 := xaAeadMulxM(xaAeadMulx(xaAsm(a0, movRr(2, 14)), 8, 14, 11), 10, 9, 4, 920)
		a2 := xaAeadMulxM(xaAsm(a1, movRr(2, 3)), 3, 0, 4, 928)
		return xaAsm(xaAeadMulx(xaAsm(a2, addRr(14, 0), adcRr(8, 3)), 3, 0, 11), addRr(9, 0), adcRr(10, 3))
	} else {
		a1 := xaAsm(
			xaAeadLdq(a0, 0, 4, 920),
			mulR(14),
			movRr(9, 0),
			movRr(10, 2),
			movRr(0, 11),
			mulR(14),
			movRr(14, 0),
			movRr(8, 2),
			movRr(0, 11),
			mulR(3),
			addRr(9, 0),
			adcRr(10, 2),
		)
		return xaAsm(xaAeadLdq(a1, 0, 4, 928), mulR(3), addRr(14, 0), adcRr(8, 2))
	}
}

// Emit one Poly1305 block `h = (h + m + 2^128) * r mod 2^130 - 5` (partially reduced, h2 <= 4) for the 16 bytes at
// `[base + disp]` (clobbers rax, rdx, r8..r10).
// local
func xaAeadPolyBlk(acc any, base any, disp any, bmi2 any) any {
	a0 := xaAeadAdcRi8(
		xaAsm(
			xaAeadImulqM(xaAsm(xaAeadPolyHead(acc, base, disp, bmi2), movRr(3, 5)), 3, 4, 928),
			addRr(9, 3),
			movRr(3, 8),
		),
		10,
		0,
	)
	return xaAeadAdcRi8(
		xaAeadAdcRi8(
			xaAsm(
				a0,
				imulRr(5, 11),
				addRr(3, 9),
				movRi(0, -4),
				adcRr(10, 5),
				andRr(0, 10),
				movRr(5, 10),
				shrRi(10, 2),
				andRi(5, 3),
				addRr(0, 10),
				addRr(14, 0),
			),
			3,
			0,
		),
		5,
		0,
	)
}

// Emit a padded Poly1305 pass over `rsi` bytes at `rcx` (16-byte blocks, then a zero-padded final block built at
// `[rsp + 896]` through the up-counting index rdi < rsi, so every stack store has a provable 16-byte bound);
// label prefix `p` (advances rcx, clobbers rsi, rdi, rax, rdx, r8..r10).
// local
func xaAeadPolyBuf(acc any, p any) any {
	a0 := xaAsm(acc, label(alCat(p, "_16")), cmpRi(6, 16), jcc("b", alCat(p, "_rem")))
	a1 := xaAsm(
		xaAeadPolyBlk(a0, 1, 0, nil),
		addRi(1, 16),
		subRi(6, 16),
		jmp(alCat(p, "_16")),
		label(alCat(p, "_rem")),
		cmpRi(6, 0),
		jcc("e", alCat(p, "_done")),
		xorRr(0, 0),
	)
	a2 := xaAsm(
		xaAeadStq(xaAeadStq(a1, 4, 896, 0), 4, 904, 0),
		xorRr(7, 7),
		label(alCat(p, "_cp")),
		movzxRm8(0, 1, 0),
		movRr(8, 4),
		addRi(8, 896),
		addRr(8, 7),
		movMr8(8, 0, 0),
		addRi(1, 1),
		addRi(7, 1),
		cmpRr(7, 6),
		jcc("b", alCat(p, "_cp")),
	)
	return xaAsm(xaAeadPolyBlk(a2, 4, 896, nil), label(alCat(p, "_done")))
}

// Emit `ymm_b <<<= n` within 32-bit lanes: one AVX-512VL vprold when `v512`, else shifts through `tmp`.
// local
func xaAeadYrot(acc any, b any, tmp any, n any, v512 any) any {
	if alTruthy(v512) {
		return xaAeadVprold(acc, b, b, n)
	} else {
		return xaAeadVpor(xaAeadVpslld(xaAeadVpsrld(acc, tmp, b, (32 - n)), b, b, n), b, b, tmp)
	}
}

// Emit `a += b; d ^= a; d <<<= (16 or 8)` for all 4 groups: vprold when `v512`, else the vpshufb byte-rotate mask
// at `[rsp + moff]` (224 for 16, 256 for 8).
// local
func xaAeadCc8Ad(acc any, moff any, v512 any) any {
	a0 := xaAsm(
		acc,
		vpadddYyy(0, 0, 1),
		vpadddYyy(4, 4, 5),
		vpadddYyy(8, 8, 9),
		vpadddYyy(12, 12, 13),
		vpxorYyy(3, 3, 0),
		vpxorYyy(7, 7, 4),
		vpxorYyy(11, 11, 8),
		vpxorYyy(15, 15, 12),
	)
	n := func() any { if (moff == 224) { return 16 }; return 8 }()
	if alTruthy(v512) {
		return xaAeadVprold(
			xaAeadVprold(xaAeadVprold(xaAeadVprold(a0, 3, 3, n), 7, 7, n), 11, 11, n),
			15,
			15,
			n,
		)
	} else {
		return xaAeadYpshufbM(
			xaAeadYpshufbM(
				xaAeadYpshufbM(xaAeadYpshufbM(a0, 3, 3, 4, moff), 7, 7, 4, moff),
				11,
				11,
				4,
				moff,
			),
			15,
			15,
			4,
			moff,
		)
	}
}

// Emit `c += d; b ^= c; b <<<= n` for all 4 groups; without `v512`, ymm11/ymm15 are spilled and borrowed as
// rotate temporaries.
// local
func xaAeadCc8Cb(acc any, n any, v512 any) any {
	a0 := xaAsm(
		acc,
		vpadddYyy(2, 2, 3),
		vpadddYyy(6, 6, 7),
		vpadddYyy(10, 10, 11),
		vpadddYyy(14, 14, 15),
		vpxorYyy(1, 1, 2),
		vpxorYyy(5, 5, 6),
		vpxorYyy(9, 9, 10),
		vpxorYyy(13, 13, 14),
	)
	if alTruthy(v512) {
		return xaAeadYrot(
			xaAeadYrot(xaAeadYrot(xaAeadYrot(a0, 1, 0, n, true), 5, 0, n, true), 9, 0, n, true),
			13,
			0,
			n,
			true,
		)
	} else {
		a1 := xaAeadYst(xaAeadYst(a0, 4, 320, 11), 4, 352, 15)
		a2 := xaAeadYrot(
			xaAeadYrot(xaAeadYrot(xaAeadYrot(a1, 1, 11, n, nil), 5, 15, n, nil), 9, 11, n, nil),
			13,
			15,
			n,
			nil,
		)
		return xaAeadYld(xaAeadYld(a2, 11, 4, 320), 15, 4, 352)
	}
}

// Emit `vpshufd` lane rotations `ib`, `ic`, `id` of rows b, c, d in all 4 groups (diagonalize / undiagonalize).
// local
func xaAeadCc8Shuf(acc any, ib any, ic any, id any) any {
	a0 := xaAeadVpshufd(
		xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(acc, 1, 1, ib), 5, 5, ib), 9, 9, ib),
		13,
		13,
		ib,
	)
	a1 := xaAeadVpshufd(
		xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(a0, 2, 2, ic), 6, 6, ic), 10, 10, ic),
		14,
		14,
		ic,
	)
	return xaAeadVpshufd(
		xaAeadVpshufd(xaAeadVpshufd(xaAeadVpshufd(a1, 3, 3, id), 7, 7, id), 11, 11, id),
		15,
		15,
		id,
	)
}

// Emit one Poly1305 block at `[rcx + disp]` when `poly` is true (interleaved with the vector rounds; mulx with
// `fast`).
// local
func xaAeadCc8MaybePoly(acc any, poly any, disp any, fast any) any {
	if alTruthy(poly) {
		return xaAeadPolyBlk(acc, 1, disp, fast)
	} else {
		return acc
	}
}

// Emit one ChaCha20 double round on all 8 blocks; with `poly`, also hash 3 ciphertext blocks at `[rcx + 0..47]`.
// `fast` selects the AVX-512VL rotates and the BMI2 multiplies.
// local
func xaAeadCc8Dround(acc any, poly any, fast any) any {
	a0 := xaAeadCc8MaybePoly(xaAeadCc8Cb(xaAeadCc8Ad(acc, 224, fast), 12, fast), poly, 0, fast)
	a1 := xaAeadCc8MaybePoly(xaAeadCc8Cb(xaAeadCc8Ad(a0, 256, fast), 7, fast), poly, 16, fast)
	a2 := xaAeadCc8Cb(xaAeadCc8Ad(xaAeadCc8Shuf(a1, 57, 78, 147), 224, fast), 12, fast)
	a3 := xaAeadCc8Cb(xaAeadCc8Ad(xaAeadCc8MaybePoly(a2, poly, 32, fast), 256, fast), 7, fast)
	return xaAeadCc8Shuf(a3, 147, 78, 57)
}

// Emit the feed-forward and output of group `g` using the temporary `t`: XOR with `[rsi]` into `[rdi]` (`ks` nil)
// or store the raw keystream to `[rsp + 384]` (`ks` true). Block 2g lands at offset 128g, block 2g + 1 at 128g + 64.
// local
func xaAeadCc8Out(acc any, g any, t any, ks any) any {
	a := (4 * g)
	b := (a + 1)
	c := (a + 2)
	d := (a + 3)
	off := (128 * g)
	a0 := xaAeadYpadddM(
		xaAeadYpadddM(xaAeadYpadddM(xaAeadYpadddM(acc, a, a, 4, 0), b, b, 4, 32), c, c, 4, 64),
		d,
		d,
		4,
		(96 + (32 * g)),
	)
	a1 := xaAeadVperm2i128(
		xaAeadVperm2i128(xaAeadVperm2i128(xaAeadVperm2i128(a0, t, a, b, 32), a, a, b, 49), b, c, d, 32),
		c,
		c,
		d,
		49,
	)
	if alTruthy(ks) {
		return xaAeadYst(
			xaAeadYst(xaAeadYst(xaAeadYst(a1, 4, (384 + off), t), 4, (416 + off), b), 4, (448 + off), a),
			4,
			(480 + off),
			c,
		)
	} else {
		x0 := xaAeadYst(xaAeadYpxorM(a1, t, t, 6, off), 7, off, t)
		x1 := xaAeadYst(xaAeadYpxorM(x0, b, b, 6, (off + 32)), 7, (off + 32), b)
		x2 := xaAeadYst(xaAeadYpxorM(x1, a, a, 6, (off + 64)), 7, (off + 64), a)
		return xaAeadYst(xaAeadYpxorM(x2, c, c, 6, (off + 96)), 7, (off + 96), c)
	}
}

// Emit `[rsp + off] += 8 blocks` for the 4 row-3 counter words at `[rsp + 96..223]` (clobbers ymm0).
// local
func xaAeadCc8StepCtrs(acc any, off any) any {
	if (off > 192) {
		return acc
	} else {
		return xaAeadCc8StepCtrs(
			xaAeadYst(xaAeadYpadddM(xaAeadYld(acc, 0, 4, off), 0, 0, 4, 288), 4, off, 0),
			(off + 32),
		)
	}
}

// Emit one 512-byte ChaCha20 batch with label prefix `p`: 10 double rounds (hashing the 32 ciphertext blocks at
// `[rcx]` when `poly`, advancing rcx by 512), output per `ks`, and the 4 row-3 counters advanced by 8 blocks.
// local
func xaAeadCc8Batch(acc any, p any, poly any, ks any, fast any) any {
	a4 := xaAeadCc8Dround(
		xaAsm(xaAeadStq(xaAsm(xaAeadCc8Ld(acc), movRi(0, 10)), 4, 960, 0), label(alCat(p, "_rnd"))),
		poly,
		fast,
	)
	a5 := xaAeadStq(
		xaAsm(
			xaAeadLdq(
				func() any { if alTruthy(poly) { return xaAsm(a4, addRi(1, 48)) }; return a4 }(),
				0,
				4,
				960,
			),
			subRi(0, 1),
		),
		4,
		960,
		0,
	)
	a6 := xaAsm(a5, jcc("ne", alCat(p, "_rnd")))
	return xaAeadCc8Fin(
		func() any { if alTruthy(poly) { return xaAsm(xaAeadPolyBlk(xaAeadPolyBlk(a6, 1, 0, fast), 1, 16, fast), addRi(1, 32)) }; return a6 }(),
		ks,
	)
}

// Emit the batch state load (rows 0..2 shared, row 3 per group) into ymm0..15.
// local
func xaAeadCc8Ld(acc any) any {
	a0 := xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(acc, 0, 4, 0), 1, 4, 32), 2, 4, 64), 3, 4, 96)
	a1 := xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a0, 4, 4, 0), 5, 4, 32), 6, 4, 64), 7, 4, 128)
	a2 := xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a1, 8, 4, 0), 9, 4, 32), 10, 4, 64), 11, 4, 160)
	return xaAeadYld(xaAeadYld(xaAeadYld(xaAeadYld(a2, 12, 4, 0), 13, 4, 32), 14, 4, 64), 15, 4, 192)
}

// Emit the feed-forward and output of all 4 groups (per `ks`) and step the counters by 8 blocks.
// local
func xaAeadCc8Fin(acc any, ks any) any {
	a8 := xaAeadCc8Out(
		xaAeadCc8Out(xaAeadCc8Out(xaAeadYst(acc, 4, 320, 15), 0, 15, ks), 1, 15, ks),
		2,
		15,
		ks,
	)
	return xaAeadCc8StepCtrs(xaAeadCc8Out(xaAeadYld(a8, 15, 4, 320), 3, 0, ks), 96)
}

// Emit the Poly1305 key setup from the OTK r || s at `[rsp + off]`: clamped r0 in r11, r1 and s1 at `[rsp + 920/928]`,
// pad s at `[rsp + 936..951]`, and h = 0.
// local
func xaAeadCc8PolyKey(acc any, off any) any {
	a0 := xaAeadLdq(acc, 11, 4, off)
	a1 := xaAeadLdq(xaAsm(a0, movRi(8, 1152921487695413247), andRr(11, 8)), 9, 4, (off + 8))
	a2 := xaAeadStq(xaAsm(a1, movRi(8, 1152921487695413244), andRr(9, 8)), 4, 920, 9)
	a3 := xaAeadStq(xaAsm(a2, movRr(10, 9), shrRi(10, 2), addRr(10, 9)), 4, 928, 10)
	a4 := xaAeadStq(
		xaAeadLdq(xaAeadStq(xaAeadLdq(a3, 8, 4, (off + 16)), 4, 936, 8), 8, 4, (off + 24)),
		4,
		944,
		8,
	)
	return xaAsm(a4, xorRr(14, 14), xorRr(3, 3), xorRr(5, 5))
}

// Emit the leaf prologue: callee-saved pushes, frame, ChaCha20 rows, counters and masks; then in_len <= 448 branches to
// `.Lcc_small`, in_len >= 512 to `.Lcc_vg` (block 0 stitched into batch 0; an open goes on to `.Lcc_mb`), and 449..511
// falls through (`.Lcc_mb`).
// local
func xaAeadCc8Setup(acc any) any {
	a0 := xaAeadStq(
		xaAsm(acc, label("rt_aead_chacha20_avx2"), push(3), push(5), push(14), subRi(4, 2272)),
		4,
		912,
		7,
	)
	a1 := xaAeadStoreU32s(
		a0,
		0,
		0,
		[]any{
			1634760805,
			857760878,
			2036477234,
			1797285236,
			1634760805,
			857760878,
			2036477234,
			1797285236,
		},
	)
	a2 := xaAeadYbcastM(xaAeadLdq(a1, 0, 7, 0), 0, 0, 0)
	a3 := xaAeadYst(xaAeadYbcastM(xaAeadYst(a2, 4, 32, 0), 0, 0, 16), 4, 64, 0)
	a4 := xaAsm(
		xaAeadLdq(a3, 6, 7, 8),
		movRi(0, 1),
		movMr32(4, 896, 0),
		movRm32(0, 6, 0),
		movMr32(4, 900, 0),
		movRm32(0, 6, 4),
		movMr32(4, 904, 0),
		movRm32(0, 6, 8),
		movMr32(4, 908, 0),
	)
	a5 := xaAeadYpadddM(
		xaAeadStoreU32s(xaAeadYbcastM(a4, 0, 4, 896), 0, 320, []any{0, 0, 0, 0, 1, 0, 0, 0}),
		0,
		0,
		4,
		320,
	)
	a6 := xaAeadStoreU32s(xaAeadYst(a5, 4, 96, 0), 0, 320, []any{2, 0, 0, 0, 2, 0, 0, 0})
	a7 := xaAeadYst(
		xaAeadYpadddM(xaAeadYst(xaAeadYpadddM(a6, 0, 0, 4, 320), 4, 128, 0), 0, 0, 4, 320),
		4,
		160,
		0,
	)
	a8 := xaAeadYst(xaAeadYpadddM(a7, 0, 0, 4, 320), 4, 192, 0)
	a9 := xaAeadStoreU32s(
		a8,
		0,
		224,
		[]any{16777986, 84150022, 151522058, 218894094, 16777986, 84150022, 151522058, 218894094},
	)
	a10 := xaAeadStoreU32s(
		a9,
		0,
		256,
		[]any{33619971, 100992007, 168364043, 235736079, 33619971, 100992007, 168364043, 235736079},
	)
	return xaAsm(
		xaAeadLdq(xaAeadStoreU32s(a10, 0, 288, []any{8, 0, 0, 0, 8, 0, 0, 0}), 8, 7, 40),
		cmpRi(8, 448),
		jcc("be", ".Lcc_small"),
		cmpRi(8, 512),
		jcc("ae", ".Lcc_vg"),
	)
}

// in_len <= 448: block 7's counter 8 -> 0, so one keystream batch gives blocks 1..7 at `[rsp + 384..831]` and block 0
// (the OTK) at `[rsp + 832]`; then the AAD pass and the shared tail XOR (zero scalar block-0 call).
// local
func xaAeadCc8Small(acc any) any {
	a0 := xaAeadCc8Batch(
		xaAsm(acc, label(".Lcc_small"), movRi(0, 0), movMr32(4, 208, 0)),
		".Lcc_bs",
		nil,
		true,
		nil,
	)
	return xaAsm(
		xaAeadLdq(xaAeadCc8Aad(xaAeadCc8PolyKey(a0, 832), ".Lcc_saad"), 0, 4, 952),
		cmpRi(0, 0),
		jcc("e", ".Lcc_hrest"),
		jmp(".Lcc_tgo"),
	)
}

// Emit the AAD pass (label prefix `p`) and the CTR state: rsi = in, rdi = out, rcx = ciphertext base (in for open,
// out for seal), remaining length at `[rsp + 952]`, ciphertext base at `[rsp + 968]`.
// local
func xaAeadCc8Aad(acc any, p any) any {
	return xaAeadCc8Io(xaAeadPolyBuf(xaAeadLdq(xaAeadLdq(xaAeadLdq(acc, 7, 4, 912), 1, 7, 16), 6, 7, 24), p))
}

// Emit the CTR state only (rsi, rdi, rcx, `[rsp + 952]`, `[rsp + 968]` as above).
// local
func xaAeadCc8Io(acc any) any {
	a2 := xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(acc, 0, 4, 912), 6, 0, 32), 7, 0, 48), 8, 0, 40)
	a3 := xaAeadLdq(xaAsm(xaAeadStq(a2, 4, 952, 8), movRr(1, 7)), 8, 0, 64)
	return xaAeadStq(xaAsm(a3, testRr(8, 8), cmovcc("ne", 1, 6)), 4, 968, 1)
}

// Emit `rsi += 512; rdi += 512; [rsp + 952] -= 512`.
// local
func xaAeadCc8Advance(acc any) any {
	return xaAeadStq(
		xaAsm(xaAeadLdq(xaAsm(acc, addRi(6, 512), addRi(7, 512)), 0, 4, 952), subRi(0, 512)),
		4,
		952,
		0,
	)
}

// Emit a batch loop with label prefix `p` (`fast` = AVX-512VL + BMI2), entered after the stitched first batch
// (`.Lcc_vg`): each batch hashes the previous batch's ciphertext; exits to `.Lcc_tail` with fewer than 512 bytes left.
// local
func xaAeadCc8Bulk(acc any, p any, fast any) any {
	a2 := xaAsm(
		xaAeadLdq(xaAsm(acc, label(alCat(p, "_loop"))), 0, 4, 952),
		cmpRi(0, 512),
		jcc("b", ".Lcc_tail"),
	)
	return xaAsm(
		xaAeadCc8Advance(xaAeadCc8Batch(a2, alCat(p, "_b1"), true, nil, fast)),
		jmp(alCat(p, "_loop")),
	)
}

// Emit the 1..511-byte tail (one keystream batch into `[rsp + 384]`, XOR 8 then 1 bytes at a time), the remaining
// ciphertext hash from rcx to the end, and the length block.
// local
func xaAeadCc8Tail(acc any) any {
	a0 := xaAsm(xaAeadLdq(xaAsm(acc, label(".Lcc_tail")), 0, 4, 952), cmpRi(0, 0), jcc("e", ".Lcc_hrest"))
	a2 := xaSimdKsTail(xaAeadCc8Batch(a0, ".Lcc_bt", nil, true, nil), ".Lcc_txor", 952, 384, ".Lcc_hrest")
	a3 := xaAeadLdq(xaAeadAddqM(xaAeadLdq(xaAeadLdq(a2, 0, 4, 912), 6, 0, 40), 6, 4, 968), 0, 4, 912)
	a4 := xaAeadPolyBuf(xaAsm(a3, subRr(6, 1)), ".Lcc_ct")
	a5 := xaAeadLdq(xaAeadStq(xaAeadLdq(xaAeadLdq(a4, 0, 4, 912), 8, 0, 24), 4, 896, 8), 8, 0, 40)
	return xaAeadPolyBlk(xaAeadStq(a5, 4, 904, 8), 4, 896, nil)
}

// Emit the final reduction, tag store (seal) or constant-time compare (open: a match decrypts at `.Lcc_dec` and comes
// back with r8 = 1, a mismatch returns 0 with the output untouched), frame wipe, `vzeroall`, GPR clears, epilogue.
// local
func xaAeadCc8Final(acc any) any {
	a0 := xaAeadAdcRi8(xaAsm(acc, movRr(8, 14), addRi(8, 5), movRr(9, 3)), 9, 0)
	a1 := xaAsm(xaAeadAdcRi8(a0, 5, 0), shrRi(5, 2), cmovcc("ne", 14, 8), cmovcc("ne", 3, 9))
	a2 := xaAeadAdcqM(xaAeadAddqM(a1, 14, 4, 936), 3, 4, 944)
	a3 := xaAeadLdq(xaAeadLdq(xaAeadLdq(a2, 0, 4, 912), 2, 0, 56), 8, 0, 64)
	a4 := xaAsm(
		xaAeadStq(xaAeadStq(xaAsm(a3, testRr(8, 8), jcc("ne", ".Lcc_chk")), 2, 0, 14), 2, 8, 3),
		movRi(8, 1),
		jmp(".Lcc_exit"),
		label(".Lcc_chk"),
	)
	a5 := xaAsm(
		xaAeadXorqM(xaAeadXorqM(a4, 14, 2, 0), 3, 2, 8),
		xorRr(8, 8),
		orRr(14, 3),
		jcc("e", ".Lcc_dec"),
	)
	a7 := xaAeadWipeFrame(xaAsm(a5, label(".Lcc_exit"), vpxorYyy(0, 0, 0)), 0, 31)
	return xaAsm(
		xaAeadVzeroall(a7),
		movRr(0, 8),
		xorRr(11, 11),
		xorRr(10, 10),
		xorRr(9, 9),
		xorRr(8, 8),
		xorRr(2, 2),
		xorRr(1, 1),
		xorRr(6, 6),
		xorRr(7, 7),
		addRi(4, 2272),
		pop(14),
		pop(5),
		pop(3),
		ret(),
	)
}

// Emit the fused ChaCha20-Poly1305 leaf `rt_aead_chacha20_avx2(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
// local
func xaRtAeadChacha20Onto(acc any) any {
	a0 := xaSimdCc8Mid(xaAeadCc8Setup(acc))
	return xaSimdCc8Dec(xaSimdCc8Vg(xaAeadCc8Small(xaAeadCc8Final(xaAeadCc8Tail(xaAeadCc8Bulk(xaAeadCc8Bulk(a0, ".Lcz", true), ".Lcc", nil))))))
}

// Emit BMI2 `rorx dst, src, imm8` (64-bit rotate right without flags).
// local
func xaAeadRorx(acc any, dst any, src any, imm any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			196,
			(func() any { if (dst >= 8) { return 0 }; return 128 }() + 64 + func() any { if (src >= 8) { return 0 }; return 32 }() + 3),
			251,
			240,
			xaMdModrm(dst, src),
			imm,
		},
	)
}

// Emit BMI1 `andn dst, a, b` (dst = ~a & b).
// local
func xaAeadAndn(acc any, dst any, a any, b any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			196,
			(func() any { if (dst >= 8) { return 0 }; return 128 }() + 64 + func() any { if (b >= 8) { return 0 }; return 32 }() + 2),
			(128 + ((15 - a) * 8)),
			242,
			xaMdModrm(dst, b),
		},
	)
}

// Emit VEX.128 `vpsrlq` (`ext` 2) or `vpsllq` (`ext` 6) `xmm_dst, xmm_src, imm8`.
// local
func xaAeadXshq(acc any, ext any, dst any, src any, imm any) any {
	return xaAeadVx(acc, 0, 1, 1, dst, 115, ext, src, imm)
}

// Emit VEX.128 `vpaddq xmm_dst, xmm_a, xmm_b`.
// local
func xaAeadXpaddq(acc any, dst any, a any, b any) any {
	return xaAeadVx(acc, 0, 1, 1, a, 212, dst, b, -1)
}

// Emit `t ^= rotr(x, r)` on both 64-bit lanes of xmm `x` (temporary `u`).
// local
func xaAeadXrotrAcc(acc any, t any, u any, x any, r any) any {
	return xaAeadXvpxor(
		xaAeadXvpxor(xaAeadXshq(xaAeadXshq(acc, 2, u, x, r), 6, 12, x, (64 - r)), t, t, u),
		t,
		t,
		12,
	)
}

// Emit `t = rotr(x, r1) ^ rotr(x, r2) ^ (x >> s)` on both lanes of xmm `x` (temporaries `u`, xmm12): s0 or s1.
// local
func xaAeadXsigma(acc any, t any, u any, x any, r1 any, r2 any, s any) any {
	return xaAeadXrotrAcc(xaAeadXrotrAcc(xaAeadXshq(acc, 2, t, x, s), t, u, x, r1), t, u, x, r2)
}

// Emit schedule step `s` (0..31) for words 2s + 16 and 2s + 17 into the ring register xmm(s mod 8), then store
// W + K for them at [rsp + 128 + 16 s] (K from its frame copy at [rsp + 704]).
// local
func xaAeadSha512Xsched(acc any, s any) any {
	j := alMod(s, 8)
	x0 := j
	x1 := alMod((j + 1), 8)
	x4 := alMod((j + 4), 8)
	x5 := alMod((j + 5), 8)
	x7 := alMod((j + 7), 8)
	a0 := xaAeadVx(xaAeadVx(acc, 0, 1, 3, x1, 15, 8, x0, 8), 0, 1, 3, x5, 15, 9, x4, 8)
	a1 := xaAeadXsigma(xaAeadXsigma(a0, 10, 11, 8, 1, 8, 7), 8, 11, x7, 19, 61, 6)
	a2 := xaAeadXpaddq(xaAeadXpaddq(xaAeadXpaddq(a1, x0, x0, 10), x0, x0, 9), x0, x0, 8)
	return xaAeadVxm(
		xaAeadVxm(a2, 0, 1, 1, x0, 212, 9, 4, (832 + (16 * s)), -1),
		0,
		2,
		1,
		0,
		127,
		9,
		4,
		(128 + (16 * s)),
		-1,
	)
}

// Emit the 16 big-endian message words of the block at rsi into xmm0..xmm7 and W + K into [rsp + 0..127].
// local
func xaAeadSha512Xload(acc any, i any) any {
	if (i > 7) {
		return acc
	} else {
		a0 := xaAeadVxm(xaAeadVxm(acc, 0, 2, 1, 0, 111, i, 6, (16 * i), -1), 0, 1, 2, i, 0, i, 4, 640, -1)
		a1 := xaAeadVxm(
			xaAeadVxm(a0, 0, 1, 1, i, 212, 9, 4, (704 + (16 * i)), -1),
			0,
			2,
			1,
			0,
			127,
			9,
			4,
			(16 * i),
			-1,
		)
		return xaAeadSha512Xload(a1, (i + 1))
	}
}

// Emit round `t` on state registers `sv` = (a b c d e f g h); `bc` holds b ^ c and receives a ^ b for the next round
// in `ab` (the two alternate), temporaries r10, r11.
// local
func xaAeadSha512Round(acc any, t any, sv any, bc any, ab any) any {
	a := nth(0, sv)
	b := nth(1, sv)
	c := nth(2, sv)
	d := nth(3, sv)
	e := nth(4, sv)
	f := nth(5, sv)
	g := nth(6, sv)
	h := nth(7, sv)
	a0 := xaAeadAddqM(xaAeadRorx(xaAeadRorx(acc, 10, e, 14), 11, e, 18), h, 4, (8 * t))
	a1 := xaAeadAndn(xaAsm(xaAeadRorx(xaAsm(a0, xorRr(10, 11)), 11, e, 41), xorRr(10, 11)), 11, e, g)
	a2 := xaAsm(a1, addRr(10, 11), movRr(11, e), andRr(11, f), addRr(10, 11), addRr(h, 10), addRr(d, h))
	a3 := xaAsm(
		xaAeadRorx(xaAsm(xaAeadRorx(xaAeadRorx(a2, 10, a, 28), 11, a, 34), xorRr(10, 11)), 11, a, 39),
		xorRr(10, 11),
	)
	return xaAsm(a3, addRr(h, 10), movRr(ab, a), xorRr(ab, b), andRr(bc, ab), xorRr(bc, b), addRr(h, bc))
}

// Move items alternately from the forward lists `r` (2 at a time) and `v` (1 at a time) onto the reverse
// accumulator until both are empty.
// local
func xaAeadInterleave(acc any, r any, v any) any {
	if ((r == nil) && (v == nil)) {
		return acc
	} else {
		pr := xaAeadPushN(acc, r, 2)
		pv := xaAeadPushN(alHead(pr), v, 1)
		return xaAeadInterleave(alHead(pv), alTail(pr), alTail(pv))
	}
}

// State register names after one round: (h a b c d e f g).
func xaAeadSha512Rot(sv any) any {
	return []any{
		nth(7, sv),
		nth(0, sv),
		nth(1, sv),
		nth(2, sv),
		nth(3, sv),
		nth(4, sv),
		nth(5, sv),
		nth(6, sv),
	}
}

// Emit rounds t..79 two at a time; while t < 64 each pair is interleaved with schedule step t / 2.
// local
func xaAeadSha512Rounds(acc any, t any, sv any, bc any, ab any) any {
	if (t > 79) {
		return acc
	} else {
		r := reverse(xaAeadSha512Round(xaAeadSha512Round(nil, t, sv, bc, ab), (t + 1), xaAeadSha512Rot(sv), ab, bc))
		v := func() any { if (t < 64) { return reverse(xaAeadSha512Xsched(nil, alDiv(t, 2))) }; return nil }()
		return xaAeadSha512Rounds(
			xaAeadInterleave(acc, r, v),
			(t + 2),
			xaAeadSha512Rot(xaAeadSha512Rot(sv)),
			bc,
			ab,
		)
	}
}

// Emit `[r14 + 8 i] += reg` for the state registers `regs` from word i (r14 = st).
// local
func xaAeadSha512Addback(acc any, regs any, i any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaAeadSha512Addback(
			xaAeadGm(acc, []any{1}, alHead(regs), 14, (8 * i), nil),
			alTail(regs),
			(i + 1),
		)
	}
}

// Emit `reg = [r14 + 8 i]` for the state registers `regs` from word i.
// local
func xaAeadSha512Loadst(acc any, regs any, i any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaAeadSha512Loadst(xaAeadLdq(acc, alHead(regs), 14, (8 * i)), alTail(regs), (i + 1))
	}
}

// Copy the 640-byte K table at rcx into [rsp + 704..1343] (16 bytes at a time through xmm8), so the interleaved
// schedule addresses it from rsp while every other GPR holds round state.
// local
func xaAeadSha512Kcopy(acc any, i any) any {
	if (i > 39) {
		return acc
	} else {
		return xaAeadSha512Kcopy(
			xaAsm(acc, movdquXm(8, 1, (16 * i)), movdquMx(4, (704 + (16 * i)), 8)),
			(i + 1),
		)
	}
}

// Zero the 1344-byte SHA-512 frame (W + K, mask, saved pointers and K copy; xmm1 = 0) and then xmm0..xmm15.
// local
func xaAeadSha512Wipe(acc any) any {
	return xaAeadZeroXmms(xaAeadWipe16(acc, 0, 84), 0)
}

// Emit `rt_sha512_blocks_hw` (state a..h in rax, rbx, rcx, rdx, rsi, rdi, r8, r9; after 80 rounds the names have
// rotated back to the start, since 80 is a multiple of 8). The frame and every xmm register are zeroed before return.
// local
func xaRtSha512BlocksOnto(acc any) any {
	sv := []any{0, 3, 1, 2, 6, 7, 8, 9}
	a0 := xaAeadSha512Kcopy(
		xaAsm(acc, label("rt_sha512_blocks_hw"), push(3), push(5), push(14), subRi(4, 1344)),
		0,
	)
	a1 := xaAeadStq(xaAeadStq(xaAeadStq(xaAeadStq(a0, 4, 656, 7), 4, 664, 6), 4, 672, 2), 4, 680, 1)
	a2 := xaAeadStoreU32s(a1, 0, 640, []any{67438087, 66051, 202182159, 134810123})
	a3 := xaAsm(a2, label(".Lsha512_blk"), movRm(6, 4, 664))
	a4 := xaAeadSha512Loadst(xaAsm(xaAeadSha512Xload(a3, 0), movRm(14, 4, 656)), sv, 0)
	a5 := xaAeadSha512Rounds(xaAsm(a4, movRr(5, 3), xorRr(5, 1)), 0, sv, 5, 14)
	a6 := xaAeadSha512Addback(xaAsm(a5, movRm(14, 4, 656)), sv, 0)
	return xaAsm(
		a6,
		movRm(0, 4, 664),
		addRi(0, 128),
		movMr(4, 664, 0),
		movRm(0, 4, 672),
		subRi(0, 1),
		movMr(4, 672, 0),
		jcc("ne", ".Lsha512_blk"),
		pxorXx(1, 1),
		xaAeadSha512Wipe,
		xorRr(10, 10),
		xorRr(11, 11),
		xorRr(9, 9),
		xorRr(8, 8),
		xorRr(7, 7),
		xorRr(6, 6),
		xorRr(2, 2),
		xorRr(1, 1),
		movRi(0, 1),
		addRi(4, 1344),
		pop(14),
		pop(5),
		pop(3),
		ret(),
	)
}

// Emit `rt_sha512_hw_probe(rdi) -> rax`: 3 when AVX is usable, CPUID.7.0:EBX has BMI1 (bit 3) and BMI2 (bit 8) and
// the environment has no `ALIEN_NO_HW_SHA=1`, else 1 (portable).
// local
func xaRtSha512ProbeOnto(acc any) any {
	return xaAsm(
		acc,
		label("rt_sha512_hw_probe"),
		xorRr(11, 11),
		movRrip(8, "rt_cli_envp"),
		cmpRi(8, 0),
		jcc("e", ".Lshap_cpuid"),
		subRi(4, 24),
		movRi(0, 1162431553),
		movMr32(4, 0, 0),
		movRi(0, 1330536270),
		movMr32(4, 4, 0),
		movRi(0, 1599555679),
		movMr32(4, 8, 0),
		movRi(0, 1027688531),
		movMr32(4, 12, 0),
		label(".Lshap_env_lp"),
		movRm(9, 8, 0),
		cmpRi(9, 0),
		jcc("e", ".Lshap_env_none"),
		addRi(8, 8),
		movRr(10, 4),
		movRi(11, 16),
		label(".Lshap_env_cmp"),
		cmpRi(11, 0),
		jcc("e", ".Lshap_env_hit"),
		movzxRm8(0, 9, 0),
		movzxRm8(2, 10, 0),
		cmpRr(0, 2),
		jcc("ne", ".Lshap_env_lp"),
		addRi(9, 1),
		addRi(10, 1),
		subRi(11, 1),
		jmp(".Lshap_env_cmp"),
		label(".Lshap_env_hit"),
		movzxRm8(0, 9, 0),
		cmpRi(0, 49),
		jcc("ne", ".Lshap_env_chk2"),
		movzxRm8(0, 9, 1),
		cmpRi(0, 0),
		jcc("ne", ".Lshap_env_lp"),
		addRi(4, 24),
		movRi(0, 1),
		ret(),
		label(".Lshap_env_chk2"),
		cmpRi(0, 50),
		jcc("ne", ".Lshap_env_lp"),
		movzxRm8(0, 9, 1),
		cmpRi(0, 0),
		jcc("ne", ".Lshap_env_lp"),
		movRi(11, 1),
		jmp(".Lshap_env_done"),
		label(".Lshap_env_none"),
		xorRr(11, 11),
		label(".Lshap_env_done"),
		addRi(4, 24),
		label(".Lshap_cpuid"),
		push(3),
		movRi(8, 1),
		movRi(0, 1),
		xorRr(1, 1),
		cpuid(),
		andRi(1, 402653184),
		cmpRi(1, 402653184),
		jcc("ne", ".Lshap_done"),
		xorRr(1, 1),
		xgetbv(),
		movRr(10, 0),
		andRi(0, 6),
		cmpRi(0, 6),
		jcc("ne", ".Lshap_done"),
		xorRr(0, 0),
		xorRr(1, 1),
		cpuid(),
		cmpRi(0, 7),
		jcc("b", ".Lshap_done"),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		movRr(9, 3),
		andRi(3, 264),
		cmpRi(3, 264),
		jcc("ne", ".Lshap_done"),
		movRi(8, 3),
		testRr(11, 11),
		jcc("ne", ".Lshap_done"),
		andRi(10, 230),
		cmpRi(10, 230),
		jcc("ne", ".Lshap_done"),
		movRi(0, 3221291040),
		andRr(9, 0),
		cmpRr(9, 0),
		jcc("ne", ".Lshap_done"),
		movRi(8, 7),
		label(".Lshap_done"),
		pop(3),
		movRr(0, 8),
		ret(),
	)
}

// Emit a VEX.256.66 register-form instruction `opc` in map mm (1 = 0F, 2 = 0F38, 3 = 0F3A): dst <- src1 op src2.
// local
func xaPqV3(acc any, mm any, opc any, dst any, src1 any, src2 any, imm any) any {
	return xaAeadVx(acc, 1, 1, mm, src1, opc, dst, src2, imm)
}

// Emit a VEX.256.66.0F shift-by-immediate (opc 0x72 dword / 0x73 qword, ModRM.reg = ext) of src into dst.
// local
func xaPqVsh(acc any, opc any, ext any, dst any, src any, imm any) any {
	return xaAeadVx(acc, 1, 1, 1, dst, opc, ext, src, imm)
}

// Broadcast the 32-bit constant k into every dword of ymm y through eax (`vmovd` + `vpbroadcastd`).
// local
func xaPqBcast(acc any, y any, k any) any {
	return xaAeadVx(xaAeadVx(xaAsm(acc, movRi(0, k)), 0, 1, 1, 0, 110, y, 0, -1), 1, 1, 2, 0, 88, y, y, -1)
}

// Keccak rho rotation offset of lane i = x + 5y.
func xaPqKkRho(i any) any {
	return nth(
		i,
		[]any{
			0,
			1,
			62,
			28,
			27,
			36,
			44,
			6,
			55,
			20,
			3,
			10,
			43,
			25,
			39,
			41,
			45,
			15,
			21,
			8,
			18,
			2,
			61,
			56,
			14,
		},
	)
}

// Theta column parities C[x] into ymm x (x..4) from the state at base register s.
// local
func xaPqKkCols(acc any, s any, x any) any {
	if (x > 4) {
		return acc
	} else {
		return xaPqKkCols(
			xaAeadYpxorM(
				xaAeadYpxorM(
					xaAeadYpxorM(
						xaAeadYpxorM(xaAeadYld(acc, x, s, (32 * x)), x, x, s, (32 * (x + 5))),
						x,
						x,
						s,
						(32 * (x + 10)),
					),
					x,
					x,
					s,
					(32 * (x + 15)),
				),
				x,
				x,
				s,
				(32 * (x + 20)),
			),
			s,
			(x + 1),
		)
	}
}

// Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into ymm(5 + x) for x..4 (ymm10, ymm11 scratch).
// local
func xaPqKkDs(acc any, x any) any {
	if (x > 4) {
		return acc
	} else {
		c1 := alMod((x + 1), 5)
		c4 := alMod((x + 4), 5)
		return xaPqKkDs(
			xaPqV3(
				xaPqV3(xaPqV3(xaPqVsh(acc, 115, 2, 10, c1, 63), 1, 212, 11, c1, c1, -1), 1, 235, 10, 10, 11, -1),
				1,
				239,
				(5 + x),
				10,
				c4,
				-1,
			),
			(x + 1),
		)
	}
}

// B[xo] into ymm xo for output row yo: source lane i = x + 5 xo with x = (3 yo + xo) mod 5 (the pi inverse),
// theta-applied from memory and rotated by rho[i] (ymm10 scratch).
// local
func xaPqKkBload(acc any, s any, yo any, xo any) any {
	xs := alMod(((3 * yo) + xo), 5)
	i := (xs + (5 * xo))
	r := xaPqKkRho(i)
	a1 := xaAeadYpxorM(acc, xo, (5 + xs), s, (32 * i))
	if (r == 0) {
		return a1
	} else {
		return xaPqV3(
			xaPqVsh(xaPqVsh(a1, 115, 6, 10, xo, r), 115, 2, xo, xo, (64 - r)),
			1,
			235,
			xo,
			xo,
			10,
			-1,
		)
	}
}

// Load B[xo..4] of output row yo.
// local
func xaPqKkBloads(acc any, s any, yo any, xo any) any {
	if (xo > 4) {
		return acc
	} else {
		return xaPqKkBloads(xaPqKkBload(acc, s, yo, xo), s, yo, (xo + 1))
	}
}

// Chi outputs B[x] ^ (~B[x + 1] & B[x + 2]) of row yo for x = xo..4 to base register d, iota (ymm12) on lane 0.
// local
func xaPqKkChi(acc any, d any, yo any, xo any) any {
	if (xo > 4) {
		return acc
	} else {
		a1 := xaPqV3(
			xaPqV3(acc, 1, 223, 10, alMod((xo + 1), 5), alMod((xo + 2), 5), -1),
			1,
			239,
			10,
			10,
			xo,
			-1,
		)
		a2 := func() any { if ((yo == 0) && (xo == 0)) { return xaPqV3(a1, 1, 239, 10, 10, 12, -1) }; return a1 }()
		return xaPqKkChi(xaAeadYst(a2, d, (32 * (xo + (5 * yo))), 10), d, yo, (xo + 1))
	}
}

// Rho, pi, chi and iota for output rows yo..4.
// local
func xaPqKkRows(acc any, s any, d any, yo any) any {
	if (yo > 4) {
		return acc
	} else {
		return xaPqKkRows(xaPqKkChi(xaPqKkBloads(acc, s, yo, 0), d, yo, 0), s, d, (yo + 1))
	}
}

// One Keccak-f[1600] round on all four states, from base register s to base register d; rsi advances one constant.
// local
func xaPqKkRound(acc any, s any, d any) any {
	a1 := xaPqKkDs(xaPqKkCols(acc, s, 0), 0)
	return xaPqKkRows(xaAsm(xaAeadVxm(a1, 1, 1, 2, 0, 89, 12, 6, 0, -1), addRi(6, 8)), s, d, 0)
}

// Emit `rt_keccak4x_hw`: 12 iterations of two rounds (rdi -> frame -> rdi), then wipe the frame and every ymm.
// local
func xaRtKeccak4xOnto(acc any) any {
	a0 := xaAsm(acc, label("rt_keccak4x_hw"), subRi(4, 800), movRi(1, 12), label(".Lk4_loop"))
	a1 := xaPqKkRound(xaPqKkRound(a0, 7, 4), 4, 7)
	a2 := xaAsm(a1, subRi(1, 1), jcc("ne", ".Lk4_loop"))
	a3 := xaAeadWipeFrame(xaPqV3(a2, 1, 239, 0, 0, 0, -1), 0, 25)
	return xaAsm(xaAeadVzeroall(a3), addRi(4, 800), movRi(0, 1), ret())
}

// Scalar Keccak register of lane column x: B / C lanes in rax, rbx, rcx, rdx, rbp; D lanes in r8..r12.
// local
func xaPqSkB(x any) any {
	return nth(x, []any{0, 3, 1, 2, 5})
}

// Theta column parities C[x..4] into the B registers from the state at base register s.
// local
func xaPqSkCols(acc any, s any, x any) any {
	if (x > 4) {
		return acc
	} else {
		c := xaPqSkB(x)
		return xaPqSkCols(
			xaAeadXorqM(
				xaAeadXorqM(
					xaAeadXorqM(
						xaAeadXorqM(xaAeadLdq(acc, c, s, (8 * x)), c, s, (8 * (x + 5))),
						c,
						s,
						(8 * (x + 10)),
					),
					c,
					s,
					(8 * (x + 15)),
				),
				c,
				s,
				(8 * (x + 20)),
			),
			s,
			(x + 1),
		)
	}
}

// Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into r(8 + x) for x..4.
// local
func xaPqSkDs(acc any, x any) any {
	if (x > 4) {
		return acc
	} else {
		d := (8 + x)
		return xaPqSkDs(
			xaAsm(
				acc,
				movRr(d, xaPqSkB(alMod((x + 1), 5))),
				rorRi64(d, 63),
				xorRr(d, xaPqSkB(alMod((x + 4), 5))),
			),
			(x + 1),
		)
	}
}

// B[xo..4] of output row yo into the B registers: the pi-inverse source lane, theta-applied and rho-rotated.
// local
func xaPqSkBloads(acc any, s any, yo any, xo any) any {
	if (xo > 4) {
		return acc
	} else {
		xs := alMod(((3 * yo) + xo), 5)
		i := (xs + (5 * xo))
		r := xaPqKkRho(i)
		b := xaPqSkB(xo)
		a1 := xaAsm(xaAeadLdq(acc, b, s, (8 * i)), xorRr(b, (8 + xs)))
		return xaPqSkBloads(
			func() any { if (r == 0) { return a1 }; return xaAsm(a1, rorRi64(b, (64 - r))) }(),
			s,
			yo,
			(xo + 1),
		)
	}
}

// Chi outputs of row yo for x = xo..4 to base register d through r13, iota from [rsi] on lane 0.
// local
func xaPqSkChi(acc any, d any, yo any, xo any) any {
	if (xo > 4) {
		return acc
	} else {
		a1 := xaAsm(
			acc,
			movRr(13, xaPqSkB(alMod((xo + 1), 5))),
			notR(13),
			andRr(13, xaPqSkB(alMod((xo + 2), 5))),
			xorRr(13, xaPqSkB(xo)),
		)
		a2 := func() any { if ((yo == 0) && (xo == 0)) { return xaAeadXorqM(a1, 13, 6, 0) }; return a1 }()
		return xaPqSkChi(xaAeadStq(a2, d, (8 * (xo + (5 * yo))), 13), d, yo, (xo + 1))
	}
}

// Rho, pi, chi and iota for output rows yo..4.
// local
func xaPqSkRows(acc any, s any, d any, yo any) any {
	if (yo > 4) {
		return acc
	} else {
		return xaPqSkRows(xaPqSkChi(xaPqSkBloads(acc, s, yo, 0), d, yo, 0), s, d, (yo + 1))
	}
}

// One scalar Keccak-f[1600] round from base register s to base register d; rsi advances one constant.
// local
func xaPqSkRound(acc any, s any, d any) any {
	return xaAsm(xaPqSkRows(xaPqSkDs(xaPqSkCols(acc, s, 0), 0), s, d, 0), addRi(6, 8))
}

// Store rax (zero) over the 25 frame lanes i..24.
// local
func xaPqSkWipe(acc any, i any) any {
	if (i > 24) {
		return acc
	} else {
		return xaPqSkWipe(xaAeadStq(acc, 4, (8 * i), 0), (i + 1))
	}
}

// Emit `rt_keccak1x_hw(rdi = 25-lane state, rsi = iota table) -> rax = 1`: scalar Keccak-f[1600] in 12 iterations of
// two rounds (rdi -> 200-byte frame -> rdi); the frame and every scratch register are cleared before return.
// local
func xaRtKeccak1xOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_keccak1x_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 200),
		movRi(15, 12),
		label(".Lk1_loop"),
	)
	a1 := xaPqSkRound(xaPqSkRound(a0, 7, 4), 4, 7)
	a2 := xaPqSkWipe(xaAsm(a1, subRi(15, 1), jcc("ne", ".Lk1_loop"), xorRr(0, 0)), 0)
	return xaAsm(
		a2,
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		addRi(4, 200),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(5),
		pop(3),
		movRi(0, 1),
		ret(),
	)
}

// ML-DSA Montgomery reduction of the 64-bit products in ymm r: low dword of r = (x - t q) >> 32 (scratch t).
// local
func xaPqDmont(acc any, r any, t any) any {
	return xaPqVsh(
		xaPqV3(xaPqV3(xaPqV3(acc, 2, 40, t, r, 14, -1), 2, 40, t, t, 15, -1), 1, 251, r, r, t, -1),
		115,
		2,
		r,
		r,
		32,
	)
}

// ML-DSA reduce32 of the dwords of ymm r: r - ((r + 2^22) >> 23) q (scratch t).
// local
func xaPqDred(acc any, r any, t any) any {
	return xaPqV3(
		xaPqV3(xaPqVsh(xaPqV3(acc, 1, 254, t, r, 13, -1), 114, 4, t, t, 23), 2, 64, t, t, 15, -1),
		1,
		250,
		r,
		r,
		t,
		-1,
	)
}

// ML-KEM Montgomery reduction of the dword products in ymm r: (x - sext16(x q^-1) q) >> 16 (scratch t).
// local
func xaPqKmont(acc any, r any, t any) any {
	return xaPqVsh(
		xaPqV3(
			xaPqV3(
				xaPqVsh(xaPqVsh(xaPqV3(acc, 2, 64, t, r, 14, -1), 114, 6, t, t, 16), 114, 4, t, t, 16),
				2,
				64,
				t,
				t,
				15,
				-1,
			),
			1,
			250,
			r,
			r,
			t,
			-1,
		),
		114,
		4,
		r,
		r,
		16,
	)
}

// ML-KEM Barrett reduction of the dwords of ymm r: r - ((20159 r + 2^25) >> 26) q (scratch t).
// local
func xaPqKbarrett(acc any, r any, t any) any {
	return xaPqV3(
		xaPqV3(
			xaPqVsh(xaPqV3(xaPqV3(acc, 2, 64, t, r, 12, -1), 1, 254, t, t, 13, -1), 114, 4, t, t, 26),
			2,
			64,
			t,
			t,
			15,
			-1,
		),
		1,
		250,
		r,
		r,
		t,
		-1,
	)
}

// Sign-extend the low dword of every qword of ymm r (scratch t).
// local
func xaPqFix(acc any, r any, t any) any {
	return xaPqV3(xaAeadVx(xaPqVsh(acc, 114, 4, t, r, 31), 1, 1, 1, 0, 112, t, t, 160), 3, 2, r, r, t, 170)
}

// One vector butterfly on A = ymm0, B = ymm1 into top ymm3 and bottom ymm4 (ymm2, ymm5 scratch, twiddles ymm11):
// bf 0 = ML-DSA forward, 1 = ML-DSA inverse, 2 = ML-KEM forward, 3 = ML-KEM inverse, 4 = ML-KEM inverse with
// Barrett on the sum.
// local
func xaPqBf(acc any, bf any) any {
	if (bf == 0) {
		return xaPqDred(
			xaPqDred(
				xaPqV3(
					xaPqV3(xaPqDmont(xaPqV3(acc, 2, 40, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1),
					1,
					250,
					4,
					0,
					1,
					-1,
				),
				3,
				2,
			),
			4,
			5,
		)
	} else if (bf == 1) {
		return xaPqDmont(
			xaPqV3(
				xaPqV3(xaPqDred(xaPqV3(acc, 1, 254, 3, 0, 1, -1), 3, 2), 1, 250, 4, 0, 1, -1),
				2,
				40,
				4,
				11,
				4,
				-1,
			),
			4,
			5,
		)
	} else if (bf == 2) {
		return xaPqV3(
			xaPqV3(xaPqKmont(xaPqV3(acc, 2, 64, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1),
			1,
			250,
			4,
			0,
			1,
			-1,
		)
	} else {
		a1 := xaPqV3(acc, 1, 254, 3, 0, 1, -1)
		return xaPqKmont(
			xaPqV3(
				xaPqV3(
					func() any { if (bf == 4) { return xaPqKbarrett(a1, 3, 2) }; return a1 }(),
					1,
					250,
					4,
					1,
					0,
					-1,
				),
				2,
				64,
				4,
				11,
				4,
				-1,
			),
			4,
			5,
		)
	}
}

// Advance the twiddle pointer r9 by dz bytes (+4 forward, -4 inverse).
// local
func xaPqZstep(acc any, dz any) any {
	if (dz < 0) {
		return xaAsm(acc, subRi(9, (0 - dz)))
	} else {
		return xaAsm(acc, addRi(9, dz))
	}
}

// One layer with step s >= 4 coefficients: 128 / s blocks, each broadcasting its twiddle from [r9] (negated from
// ymm10 = 0 when neg) and running s / 4 memory butterflies bf at distance 8 s bytes.
// local
func xaPqNttLayer(acc any, lbl any, s any, dz any, neg any, bf any) any {
	a0 := xaAsm(acc, movRr(8, 7), movRi(10, alDiv(128, s)), label(alCat(lbl, "b")))
	a1 := xaAeadVxm(a0, 1, 1, 2, 0, 88, 11, 9, 0, -1)
	a2 := xaPqZstep(
		func() any { if alTruthy(neg) { return xaPqV3(a1, 1, 250, 11, 10, 11, -1) }; return a1 }(),
		dz,
	)
	a3 := xaAsm(a2, movRr(0, 8), movRi(11, alDiv(s, 4)), label(alCat(lbl, "i")))
	a4 := xaPqBf(xaAeadYld(xaAeadYld(a3, 0, 0, 0), 1, 0, (8 * s)), bf)
	a5 := xaAeadYst(xaAeadYst(a4, 0, 0, 3), 0, (8 * s), 4)
	return xaAsm(
		a5,
		addRi(0, 32),
		subRi(11, 1),
		jcc("ne", alCat(lbl, "i")),
		addRi(8, (16 * s)),
		subRi(10, 1),
		jcc("ne", alCat(lbl, "b")),
	)
}

// Regroup X = ymm5, Y = ymm6 into butterfly inputs ymm0 / ymm1 (kind 2: step 2 halves, kind 1: step 1 qwords).
// local
func xaPqSplit(acc any, kind any) any {
	if (kind == 2) {
		return xaAeadVperm2i128(xaAeadVperm2i128(acc, 0, 5, 6, 32), 1, 5, 6, 49)
	} else {
		return xaPqV3(xaPqV3(acc, 1, 108, 0, 5, 6, -1), 1, 109, 1, 5, 6, -1)
	}
}

// Inverse of xa-pq-split from the butterfly outputs ymm3 / ymm4 back into X = ymm5, Y = ymm6.
// local
func xaPqJoin(acc any, kind any) any {
	if (kind == 2) {
		return xaAeadVperm2i128(xaAeadVperm2i128(acc, 5, 3, 4, 32), 6, 3, 4, 49)
	} else {
		return xaPqV3(xaPqV3(acc, 1, 108, 5, 3, 4, -1), 1, 109, 6, 3, 4, -1)
	}
}

// One small-step layer (kind 2 = step 2, kind 1 = step 1) over 32 vector pairs with per-lane twiddles read
// (vpmovsxdq) from the small-step table at rcx + aoff.
// local
func xaPqNttSmall(acc any, lbl any, kind any, aoff any, bf any) any {
	a0 := xaAsm(acc, movRr(0, 7), movRr(8, 1), addRi(8, aoff), movRi(10, 32), label(lbl))
	a1 := xaPqSplit(xaAeadYld(xaAeadYld(a0, 5, 0, 0), 6, 0, 32), kind)
	a2 := xaPqJoin(xaPqBf(xaAeadVxm(a1, 1, 1, 2, 0, 37, 11, 8, 0, -1), bf), kind)
	a3 := xaAeadYst(xaAeadYst(a2, 0, 0, 5), 0, 32, 6)
	return xaAsm(a3, addRi(0, 64), addRi(8, 16), subRi(10, 1), jcc("ne", lbl))
}

// Final pass over all 64 vectors: fin 0 = sign-extend only (ML-DSA forward), 1 = Montgomery scale by ymm11 (ML-DSA
// inverse), 2 = Barrett (ML-KEM forward), each followed by the sign extension.
// local
func xaPqNttFinal(acc any, lbl any, fin any) any {
	a0 := xaAeadYld(xaAsm(acc, movRr(0, 7), movRi(10, 64), label(lbl)), 0, 0, 0)
	a1 := func() any {
		if (fin == 0) {
			return a0
		} else if (fin == 2) {
			return xaPqKbarrett(a0, 0, 2)
		} else {
			return xaPqDmont(xaPqV3(a0, 2, 40, 0, 0, 11, -1), 0, 2)
		}
	}()
	a2 := xaAeadYst(xaPqFix(a1, 0, 2), 0, 0, 0)
	return xaAsm(a2, addRi(0, 32), subRi(10, 1), jcc("ne", lbl))
}

// ML-KEM inverse layer 128 fused with the scale: a' = mont(1441 (a + b)), b' = mont(1397 (b - a)), sign-extended.
// local
func xaPqNttKemLast(acc any, lbl any) any {
	a0 := xaAsm(xaPqBcast(xaPqBcast(acc, 11, 1441), 10, 1397), movRr(0, 7), movRi(10, 32), label(lbl))
	a1 := xaPqV3(
		xaPqV3(xaAeadYld(xaAeadYld(a0, 0, 0, 0), 1, 0, 1024), 1, 254, 3, 0, 1, -1),
		2,
		64,
		3,
		3,
		11,
		-1,
	)
	a2 := xaPqV3(xaPqV3(xaPqKmont(a1, 3, 2), 1, 250, 4, 1, 0, -1), 2, 64, 4, 4, 10, -1)
	a3 := xaPqFix(xaPqFix(xaPqKmont(a2, 4, 5), 3, 2), 4, 5)
	a4 := xaAeadYst(xaAeadYst(a3, 0, 0, 3), 0, 1024, 4)
	return xaAsm(a4, addRi(0, 32), subRi(10, 1), jcc("ne", lbl))
}

// Load the ML-DSA (dsa) or ML-KEM modulus constants into ymm12..15.
// local
func xaPqNttConsts(acc any, dsa any) any {
	if alTruthy(dsa) {
		return xaPqBcast(xaPqBcast(xaPqBcast(acc, 15, 8380417), 14, 58728449), 13, 4194304)
	} else {
		return xaPqBcast(xaPqBcast(xaPqBcast(xaPqBcast(acc, 15, 3329), 14, 62209), 13, 33554432), 12, 20159)
	}
}

// Forward large-step layers s..4 (steps halving), twiddles from r9 = rdx + 4 onwards.
// local
func xaPqNttFwdLayers(acc any, pfx any, s any, bf any) any {
	if (s < 4) {
		return acc
	} else {
		return xaPqNttFwdLayers(xaPqNttLayer(acc, alCat(pfx, alStr(s)), s, 4, nil, bf), pfx, alDiv(s, 2), bf)
	}
}

// Inverse large-step layers s..top (steps doubling), each starting at twiddle 256 / s - 1 and walking down; bf 3
// layers of step 8 and 32 add the Barrett reduction (bf 4).
// local
func xaPqNttInvLayers(acc any, pfx any, s any, top any, neg any, bf any) any {
	if (s > top) {
		return acc
	} else {
		return xaPqNttInvLayers(
			xaPqNttLayer(
				xaAsm(acc, movRr(9, 2), addRi(9, (4 * (alDiv(256, s) - 1)))),
				alCat(pfx, alStr(s)),
				s,
				-4,
				neg,
				func() any { if ((bf == 3) && ((s == 8) || (s == 32))) { return 4 }; return bf }(),
			),
			pfx,
			(s * 2),
			top,
			neg,
			bf,
		)
	}
}

// The four transform programs of `rt_ntt_avx2` (labels .Lntt_m0 .. .Lntt_m3), each ending with a jump to the exit.
// local
func xaPqNttModes(acc any) any {
	m0 := xaPqNttFinal(
		xaPqNttSmall(
			xaPqNttSmall(
				xaPqNttFwdLayers(
					xaAsm(xaPqNttConsts(xaAsm(acc, label(".Lntt_m0")), true), movRr(9, 2), addRi(9, 4)),
					".Lntt0_",
					128,
					0,
				),
				".Lntt0_s2",
				2,
				0,
				0,
			),
			".Lntt0_s1",
			1,
			512,
			0,
		),
		".Lntt0_f",
		0,
	)
	m1a := xaPqNttSmall(
		xaPqNttSmall(
			xaPqV3(
				xaPqNttConsts(xaAsm(m0, jmp(".Lntt_done"), label(".Lntt_m1")), true),
				1,
				239,
				10,
				10,
				10,
				-1,
			),
			".Lntt1_s1",
			1,
			1024,
			1,
		),
		".Lntt1_s2",
		2,
		1536,
		1,
	)
	m1 := xaPqNttFinal(
		xaPqBcast(xaPqNttInvLayers(m1a, ".Lntt1_", 4, 128, true, 1), 11, 41978),
		".Lntt1_f",
		1,
	)
	m2 := xaPqNttFinal(
		xaPqNttSmall(
			xaPqNttFwdLayers(
				xaAsm(
					xaPqNttConsts(xaAsm(m1, jmp(".Lntt_done"), label(".Lntt_m2")), nil),
					movRr(9, 2),
					addRi(9, 4),
				),
				".Lntt2_",
				128,
				2,
			),
			".Lntt2_s2",
			2,
			2048,
			2,
		),
		".Lntt2_f",
		2,
	)
	m3 := xaPqNttInvLayers(
		xaPqNttSmall(
			xaPqNttConsts(xaAsm(m2, jmp(".Lntt_done"), label(".Lntt_m3")), nil),
			".Lntt3_s2",
			2,
			2560,
			3,
		),
		".Lntt3_",
		4,
		64,
		nil,
		3,
	)
	return xaPqNttKemLast(m3, ".Lntt3_last")
}

// Emit `vmovq xmm x, rax` (VEX.128.66.0F.W1 6E; x in 0..7).
// local
func xaPqVmovqRax(acc any, x any) any {
	return xaAeadEmitBytes(acc, []any{196, 225, 249, 110, (192 + (8 * x))})
}

// Range gate for mode label pfx: unless every lane x of the polynomial at rdi has -2^b <= x < 2^b, i.e. the logical
// (x + 2^b) >> (b + 1) is zero (OR-accumulated in ymm8, one branch on the aggregate), jump to .Lntt_skip.
// local
func xaPqNttGate(acc any, pfx any, b any) any {
	a0 := xaAeadVx(xaPqVmovqRax(xaAsm(acc, movRi(0, 1), shlRi(0, b)), 1), 1, 1, 2, 0, 89, 9, 1, -1)
	a1 := xaAsm(xaPqV3(a0, 1, 239, 8, 8, 8, -1), movRr(0, 7), movRi(10, 64), label(alCat(pfx, "g")))
	a2 := xaPqV3(
		xaPqVsh(xaPqV3(xaAeadYld(a1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (b + 1)),
		1,
		235,
		8,
		8,
		0,
		-1,
	)
	return xaAsm(
		xaAeadVx(
			xaAsm(a2, addRi(0, 32), subRi(10, 1), jcc("ne", alCat(pfx, "g"))),
			1,
			1,
			2,
			0,
			23,
			8,
			8,
			-1,
		),
		jcc("ne", ".Lntt_skip"),
	)
}

// Emit `rt_ntt_avx2`: dispatch on the mode in rsi, gate the input range, run the program, clear every ymm and
// return 1; an unknown mode or an out-of-range lane returns 0 with the polynomial untouched.
// local
func xaRtNttAvx2Onto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_ntt_avx2"),
		cmpRi(6, 0),
		jcc("e", ".Lntt_g0"),
		cmpRi(6, 1),
		jcc("e", ".Lntt_g1"),
		cmpRi(6, 2),
		jcc("e", ".Lntt_g2"),
		cmpRi(6, 3),
		jcc("e", ".Lntt_g3"),
		xorRr(0, 0),
		ret(),
	)
	g0 := xaAsm(xaPqNttGate(xaAsm(a0, label(".Lntt_g0")), ".Lntt_g0", 30), jmp(".Lntt_m0"))
	g1 := xaAsm(xaPqNttGate(xaAsm(g0, label(".Lntt_g1")), ".Lntt_g1", 29), jmp(".Lntt_m1"))
	g2 := xaAsm(xaPqNttGate(xaAsm(g1, label(".Lntt_g2")), ".Lntt_g2", 15), jmp(".Lntt_m2"))
	g3 := xaAsm(xaPqNttGate(xaAsm(g2, label(".Lntt_g3")), ".Lntt_g3", 13), jmp(".Lntt_m3"))
	sk := xaAsm(xaAeadVzeroall(xaAsm(g3, label(".Lntt_skip"))), xorRr(0, 0), ret())
	return xaAsm(xaAeadVzeroall(xaAsm(xaPqNttModes(sk), label(".Lntt_done"))), movRi(0, 1), ret())
}

// Range gate over the n vectors at base register base (rax and r10 scratch): OR-accumulate (x + 2^b) >> (b + 1)
// per qword into ymm8 (ymm9 = 2^b broadcast); the caller tests ymm8 once after every gated operand.
// local
func xaPqGateLoop(acc any, pfx any, base any, n any, b any) any {
	a1 := xaAsm(acc, movRr(0, base), movRi(10, n), label(pfx))
	return xaAsm(
		xaPqV3(
			xaPqVsh(xaPqV3(xaAeadYld(a1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (b + 1)),
			1,
			235,
			8,
			8,
			0,
			-1,
		),
		addRi(0, 32),
		subRi(10, 1),
		jcc("ne", pfx),
	)
}

// Set ymm9 = 2^b in every qword and clear the ymm8 accumulator.
// local
func xaPqGateInit(acc any, b any) any {
	return xaPqV3(
		xaAeadVx(xaPqVmovqRax(xaAsm(acc, movRi(0, 1), shlRi(0, b)), 1), 1, 1, 2, 0, 89, 9, 1, -1),
		1,
		239,
		8,
		8,
		8,
		-1,
	)
}

// ML-DSA pointwise products over 64 vectors: d = mont(a b), or reduce32(mont(a b) + d) when acc (ymm13..15 hold
// 2^22, q^-1 and q), each sign-extended into its qword.
// local
func xaPqMulDsa(acc any, lbl any, accp any) any {
	a0 := xaAsm(acc, movRi(10, 64), label(lbl))
	a1 := xaPqDmont(xaPqV3(xaAeadYld(xaAeadYld(a0, 0, 6, 0), 1, 2, 0), 2, 40, 0, 0, 1, -1), 0, 2)
	a2 := func() any { if alTruthy(accp) { return xaPqDred(xaPqV3(xaAeadYld(a1, 1, 7, 0), 1, 254, 0, 0, 1, -1), 0, 2) }; return a1 }()
	a3 := xaAeadYst(xaPqFix(a2, 0, 2), 7, 0, 0)
	return xaAsm(a3, addRi(6, 32), addRi(2, 32), addRi(7, 32), subRi(10, 1), jcc("ne", lbl))
}

// One ML-KEM BaseCaseMultiply term for the vector at rsi + r11 and rdx + r11 (two coefficient pairs): ymm3 += a b
// (diagonal products) and ymm4 += a swap(b) (cross products), 64-bit lanes.
// local
func xaPqKemTerm(acc any) any {
	a0 := xaAeadYld(xaAeadYld(acc, 0, 0, 0), 1, 10, 0)
	a1 := xaPqV3(xaPqV3(a0, 2, 40, 2, 0, 1, -1), 1, 212, 3, 3, 2, -1)
	return xaPqV3(xaPqV3(xaAeadVx(a1, 1, 1, 1, 0, 112, 1, 1, 78), 2, 40, 2, 0, 1, -1), 1, 212, 4, 4, 2, -1)
}

// ML-KEM Montgomery reduction of the 64-bit sums in ymm r: low dword of r = (x - sext16(x q^-1) q) >> 16 (scratch t);
// the 16 low bits of the difference are zero, so a logical qword shift keeps the exact low dword.
// local
func xaPqKmont64(acc any, r any, t any) any {
	return xaPqVsh(
		xaPqV3(
			xaPqV3(
				xaPqVsh(xaPqVsh(xaPqV3(acc, 2, 64, t, r, 14, -1), 114, 6, t, t, 16), 114, 4, t, t, 16),
				2,
				40,
				t,
				t,
				15,
				-1,
			),
			1,
			251,
			r,
			r,
			t,
			-1,
		),
		115,
		2,
		r,
		r,
		16,
	)
}

// ML-KEM BaseCaseMultiply over 64 vectors with k terms (rbx), a term stride r8 bytes, b term stride 2048 bytes and
// per-vector twiddles [z 0 -z 0] read (vpmovsxdq) from the table at r9: r0 = mont(S00 + mont(S11) z) in the even lanes
// and r1 = mont(S01) in the odd lanes.
// local
func xaPqMulKem(acc any, lbl any) any {
	a0 := xaAsm(acc, movRi(11, 64), label(lbl), movRr(0, 6), movRr(10, 2), movRr(1, 3))
	a1 := xaPqV3(xaPqV3(a0, 1, 239, 3, 3, 3, -1), 1, 239, 4, 4, 4, -1)
	a2 := xaAsm(
		xaPqKemTerm(xaAsm(a1, label(alCat(lbl, "t")))),
		addRr(0, 8),
		addRi(10, 2048),
		subRi(1, 1),
		jcc("ne", alCat(lbl, "t")),
	)
	a3 := xaPqV3(xaAeadVx(a2, 1, 1, 1, 0, 112, 5, 4, 78), 1, 212, 4, 4, 5, -1)
	a4 := xaAeadVx(xaPqKmont64(xaPqV3(a3, 1, 235, 5, 3, 3, -1), 5, 2), 1, 1, 1, 0, 112, 5, 5, 78)
	a5 := xaPqV3(
		xaPqV3(xaAeadVxm(a4, 1, 1, 2, 0, 37, 6, 9, 0, -1), 2, 40, 5, 5, 6, -1),
		1,
		212,
		5,
		5,
		3,
		-1,
	)
	a6 := xaPqKmont64(xaPqKmont64(a5, 5, 2), 4, 2)
	a7 := xaAeadYst(xaPqFix(xaPqV3(a6, 3, 2, 5, 5, 4, 204), 5, 2), 7, 0, 5)
	return xaAsm(a7, addRi(6, 32), addRi(2, 32), addRi(7, 32), addRi(9, 16), subRi(11, 1), jcc("ne", lbl))
}

// ML-KEM range gate over the k a terms (stride r8 from rsi) and the k b terms (2048-byte stride from rdx), k in rbx;
// rax, rcx, r10 and r11 are scratch.
// local
func xaPqKemGate(acc any) any {
	a1 := xaAsm(acc, movRr(1, 6), movRr(11, 3), label(".Lpm_kga2"))
	a2 := xaAsm(
		xaPqGateLoop(a1, ".Lpm_kga", 1, 64, 15),
		addRr(1, 8),
		subRi(11, 1),
		jcc("ne", ".Lpm_kga2"),
		movRr(1, 2),
		movRr(11, 3),
		label(".Lpm_kgb2"),
	)
	return xaAsm(
		xaPqGateLoop(a2, ".Lpm_kgb", 1, 64, 15),
		addRi(1, 2048),
		subRi(11, 1),
		jcc("ne", ".Lpm_kgb2"),
	)
}

// Emit `rt_pqmul_avx2(rdi = d lanes, rsi = a lanes, rdx = b lanes, rcx = mode | k << 2, r8 = a term stride in bytes,
// r9 = ML-KEM pair twiddle table) -> rax`: 1 after the product (the `i64-vec-pqmul` modes 0..2), or 0 with d untouched
// when an operand lane is outside the exact range (|x| < 2^29 for ML-DSA a, b and, when accumulating, d; |x| < 2^15 for
// every ML-KEM term); every ymm is cleared and rbx restored before return.
// local
func xaRtPqmulAvx2Onto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_pqmul_avx2"),
		push(3),
		movRr(3, 1),
		shrRi(3, 2),
		cmpRi(1, 2),
		jcc("ae", ".Lpm_kem"),
	)
	g0 := xaPqGateLoop(xaPqGateLoop(xaPqGateInit(a0, 29), ".Lpm_ga", 6, 64, 29), ".Lpm_gb", 2, 64, 29)
	g1 := xaAsm(g0, cmpRi(1, 0), jcc("e", ".Lpm_gd"))
	g2 := xaAsm(xaPqGateLoop(g1, ".Lpm_gc", 7, 64, 29), label(".Lpm_gd"))
	g3 := xaAsm(xaAeadVx(g2, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip"))
	d0 := xaPqBcast(xaPqBcast(xaPqBcast(g3, 15, 8380417), 14, 58728449), 13, 4194304)
	d1 := xaAsm(d0, cmpRi(1, 0), jcc("ne", ".Lpm_dacc"))
	d2 := xaAsm(xaPqMulDsa(d1, ".Lpm_d0", nil), jmp(".Lpm_done"), label(".Lpm_dacc"))
	d3 := xaAsm(xaPqMulDsa(d2, ".Lpm_d1", true), jmp(".Lpm_done"), label(".Lpm_kem"))
	k1 := xaPqKemGate(xaPqGateInit(d3, 15))
	k2 := xaAsm(xaAeadVx(k1, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip"))
	k3 := xaPqMulKem(xaPqBcast(xaPqBcast(k2, 15, 3329), 14, 62209), ".Lpm_k")
	sk := xaAsm(
		xaAeadVzeroall(xaAsm(k3, jmp(".Lpm_done"), label(".Lpm_skip"))),
		pop(3),
		xorRr(0, 0),
		ret(),
	)
	return xaAsm(xaAeadVzeroall(xaAsm(sk, label(".Lpm_done"))), pop(3), movRi(0, 1), ret())
}

// Emit an environment + CPUID capability probe at label lbl (local labels prefixed pfx): returns 1 (portable) when
// the 16-byte variable name with the four little-endian words envw is set to "1", fail-val when AVX state
// (CPUID.1:ECX OSXSAVE + AVX, XCR0 bits 1-2) or any CPUID.7.0:EBX bit of ebx-mask is missing, ok-val otherwise,
// and upgrades to zval when zmask > 0, the env var is not "2", XCR0 has bits 1,2,5,6,7 (0xE6) and EBX has zmask.
// local
func xaRtEnvCpuidProbeOnto(acc any, lbl any, pfx any, envw any, ebxMask any, failVal any, okVal any, zmask any, zval any) any {
	a0 := xaAsm(
		acc,
		label(lbl),
		xorRr(11, 11),
		movRrip(8, "rt_cli_envp"),
		cmpRi(8, 0),
		jcc("e", alCat(pfx, "cpuid")),
		subRi(4, 24),
		movRi(0, nth(0, envw)),
		movMr32(4, 0, 0),
		movRi(0, nth(1, envw)),
		movMr32(4, 4, 0),
		movRi(0, nth(2, envw)),
		movMr32(4, 8, 0),
		movRi(0, nth(3, envw)),
		movMr32(4, 12, 0),
		label(alCat(pfx, "env_lp")),
		movRm(9, 8, 0),
		cmpRi(9, 0),
		jcc("e", alCat(pfx, "env_none")),
		addRi(8, 8),
		movRr(10, 4),
		movRi(11, 16),
		label(alCat(pfx, "env_cmp")),
		cmpRi(11, 0),
		jcc("e", alCat(pfx, "env_hit")),
		movzxRm8(0, 9, 0),
		movzxRm8(2, 10, 0),
		cmpRr(0, 2),
		jcc("ne", alCat(pfx, "env_lp")),
		addRi(9, 1),
		addRi(10, 1),
		subRi(11, 1),
		jmp(alCat(pfx, "env_cmp")),
		label(alCat(pfx, "env_hit")),
		movzxRm8(0, 9, 0),
		cmpRi(0, 49),
		jcc(
			"ne",
			func() any { if (zmask > 0) { return alCat(pfx, "env_c2") }; return alCat(pfx, "env_lp") }(),
		),
		movzxRm8(0, 9, 1),
		cmpRi(0, 0),
		jcc("ne", alCat(pfx, "env_lp")),
		addRi(4, 24),
		movRi(0, 1),
		ret(),
	)
	a1 := func() any {
		if (zmask > 0) {
			return xaAsm(
				a0,
				label(alCat(pfx, "env_c2")),
				cmpRi(0, 50),
				jcc("ne", alCat(pfx, "env_lp")),
				movzxRm8(0, 9, 1),
				cmpRi(0, 0),
				jcc("ne", alCat(pfx, "env_lp")),
				movRi(11, 1),
				jmp(alCat(pfx, "env_done")),
				label(alCat(pfx, "env_none")),
				xorRr(11, 11),
				label(alCat(pfx, "env_done")),
				addRi(4, 24),
			)
		} else {
			return xaAsm(a0, label(alCat(pfx, "env_none")), addRi(4, 24))
		}
	}()
	a2 := xaAsm(
		a1,
		label(alCat(pfx, "cpuid")),
		push(3),
		movRi(8, failVal),
		movRi(0, 1),
		xorRr(1, 1),
		cpuid(),
		andRi(1, 402653184),
		cmpRi(1, 402653184),
		jcc("ne", alCat(pfx, "done")),
		xorRr(1, 1),
		xgetbv(),
		movRr(10, 0),
		andRi(0, 6),
		cmpRi(0, 6),
		jcc("ne", alCat(pfx, "done")),
		xorRr(0, 0),
		xorRr(1, 1),
		cpuid(),
		cmpRi(0, 7),
		jcc("b", alCat(pfx, "done")),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		movRr(9, 3),
		andRi(3, ebxMask),
		cmpRi(3, ebxMask),
		jcc("ne", alCat(pfx, "done")),
		movRi(8, okVal),
	)
	a3 := func() any {
		if (zmask > 0) {
			return xaAsm(
				a2,
				testRr(11, 11),
				jcc("ne", alCat(pfx, "done")),
				andRi(10, 230),
				cmpRi(10, 230),
				jcc("ne", alCat(pfx, "done")),
				movRi(0, zmask),
				andRr(9, 0),
				cmpRr(9, 0),
				jcc("ne", alCat(pfx, "done")),
				movRi(8, zval),
			)
		} else {
			return a2
		}
	}()
	return xaAsm(a3, label(alCat(pfx, "done")), pop(3), movRr(0, 8), ret())
}

// Emit `rt_pqc_hw_probe(rdi) -> rax`: 1 (portable Keccak and NTT) when `ALIEN_NO_HW_PQC=1`, else bit 2 (scalar
// Keccak leaf) plus bit 1 when AVX2 (EBX bit 5) is usable, plus bit 3 (AVX-512VL Keccak) when AVX512F+AVX512VL
// (EBX bits 16,31) and XCR0 0xE6 are usable and `ALIEN_NO_HW_PQC` is not "2": 15, 7 or 5.
// local
func xaRtPqcProbeOnto(acc any) any {
	return xaRtEnvCpuidProbeOnto(
		acc,
		"rt_pqc_hw_probe",
		".Lpqp_",
		[]any{1162431553, 1330536270, 1599555679, 1027821904},
		32,
		5,
		7,
		2147549184,
		15,
	)
}

// True when any AEAD runtime entry is present in the shaken runtime routine set `rt-names`.
func xaRtAeadNeededP(rtNames any) any {
	return alOr(
		(!(xaSbHasP("rt_b_bytes_aes128_ecb_block", rtNames) == nil)),
		func() any {
			return alOr(
				(!(xaSbHasP("rt_b_bytes_aes128_gcm_seal", rtNames) == nil)),
				func() any {
					return alOr(
						(!(xaSbHasP("rt_b_bytes_aes128_gcm_open", rtNames) == nil)),
						func() any {
							return alOr(
								(!(xaSbHasP("rt_b_bytes_aes256_gcm_seal", rtNames) == nil)),
								func() any {
									return alOr(
										(!(xaSbHasP("rt_b_bytes_aes256_gcm_open", rtNames) == nil)),
										func() any {
											return alOr(
												(!(xaSbHasP("rt_b_bytes_aes128_gcm_seal_iv", rtNames) == nil)),
												func() any {
													return alOr(
														(!(xaSbHasP("rt_b_bytes_aes128_gcm_open_iv", rtNames) == nil)),
														func() any {
															return alOr(
																(!(xaSbHasP("rt_b_bytes_aes256_gcm_seal_iv", rtNames) == nil)),
																func() any {
																	return alOr(
																		(!(xaSbHasP("rt_b_bytes_aes256_gcm_open_iv", rtNames) == nil)),
																		func() any {
																			return alOr(
																				(!(xaSbHasP("rt_b_bytes_chacha20_poly1305_seal", rtNames) == nil)),
																				func() any {
																					return alOr(
																						(!(xaSbHasP("rt_b_bytes_chacha20_poly1305_open", rtNames) == nil)),
																						func() any {
																							return alOr(
																								(!(xaSbHasP("rt_b_bytes_aes256_gcm_siv_seal", rtNames) == nil)),
																								func() any {
																									return alOr(
																										(!(xaSbHasP("rt_b_bytes_aes256_gcm_siv_open", rtNames) == nil)),
																										func() any {
																											return alOr(
																												(!(xaSbHasP("rt_b_secret_slot_aead_seal", rtNames) == nil)),
																												func() any {
																													return alOr(
																														(!(xaSbHasP("rt_b_secret_slot_aead_open", rtNames) == nil)),
																														func() any {
																															return alOr(
																																(!(xaSbHasP("rt_b_secret_slot_aead_seal_into", rtNames) == nil)),
																																func() any {
																																	return alOr(
																																		(!(xaSbHasP("rt_fbip_secret_slot_aead_seal_into", rtNames) == nil)),
																																		func() any {
																																			return alOr(
																																				(!(xaSbHasP("rt_b_secret_slot_aead_open_into", rtNames) == nil)),
																																				func() any {
																																					return alOr(
																																						(!(xaSbHasP("rt_fbip_secret_slot_aead_open_into", rtNames) == nil)),
																																						func() any {
																																							return alOr(
																																								(!(xaSbHasP("rt_b_secret_slot_tls13_seal", rtNames) == nil)),
																																								func() any {
																																									return alOr(
																																										(!(xaSbHasP("rt_b_secret_slot_tls13_open", rtNames) == nil)),
																																										func() any {
																																											return alOr(
																																												(!(xaSbHasP("rt_b_secret_slot_quic_1rtt_seal_into", rtNames) == nil)),
																																												func() any {
																																													return alOr(
																																														(!(xaSbHasP("rt_fbip_secret_slot_quic_1rtt_seal_into", rtNames) == nil)),
																																														func() any {
																																															return alOr(
																																																(!(xaSbHasP("rt_b_secret_slot_quic_1rtt_open_into", rtNames) == nil)),
																																																func() any {
																																																	return alOr(
																																																		(!(xaSbHasP("rt_fbip_secret_slot_quic_1rtt_open_into", rtNames) == nil)),
																																																		func() any {
																																																			return alOr(
																																																				(!(xaSbHasP("rt_b_secret_slot_aes128_ecb", rtNames) == nil)),
																																																				func() any {
																																																					return alOr(
																																																						(!(xaSbHasP("rt_b_secret_slot_hmac_into", rtNames) == nil)),
																																																						func() any {
																																																							return alOr(
																																																								(!(xaSbHasP("rt_b_secret_slot_hkdf_expand", rtNames) == nil)),
																																																								func() any {
																																																									return alOr(
																																																										(!(xaSbHasP("rt_b_bytes_sha512", rtNames) == nil)),
																																																										func() any {
																																																											return alOr(
																																																												(!(xaSbHasP("rt_b_bytes_sha384", rtNames) == nil)),
																																																												func() any {
																																																													return alOr(
																																																														(!(xaSbHasP("rt_b_i32_vec_argon2_fill_block", rtNames) == nil)),
																																																														func() any {
																																																															return alOr(
																																																																(!(xaSbHasP("rt_fbip_i32_vec_argon2_fill_block", rtNames) == nil)),
																																																																func() any {
																																																																	return alOr(
																																																																		(!(xaSbHasP("rt_w1d_aead_hw_flags", rtNames) == nil)),
																																																																		func() any {
																																																																			return alOr(
																																																																				(!(xaSbHasP("rt_w1d_pqc_hw_flags", rtNames) == nil)),
																																																																				func() any {
																																																																					return xaRtAeadSimdNeededP(rtNames)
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

// Emit all x86-64 hardware AEAD leaves as an xa-asm IR list (constants materialized via instructions).
func xaRtAeadX64Ir() any {
	return xaAppendFast(
		reverse(
			func() any {
				__th_1 := nil
				__th_2 := xaRtAeadProbeOnto(__th_1)
				__th_3 := xaRtAeadEcbOnto(__th_2)
				__th_4 := xaRtAeadGcm128Onto(__th_3)
				__th_5 := xaRtAeadGcm256Onto(__th_4)
				__th_6 := xaRtAeadChacha20Onto(__th_5)
				__th_7 := xaRtSha512ProbeOnto(__th_6)
				__th_8 := xaRtSha512BlocksOnto(__th_7)
				__th_9 := xaRtPqcProbeOnto(__th_8)
				__th_10 := xaRtKeccak1xOnto(__th_9)
				__th_11 := xaRtKeccak4xOnto(__th_10)
				__th_12 := xaRtNttAvx2Onto(__th_11)
				return xaRtPqmulAvx2Onto(__th_12)
			}(),
		),
		xaRtAeadSimdX64Ir(),
	)
}

// Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, r64 src`.
// local
func xaEccAdx(acc any, pfx any, dst any, src any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			pfx,
			(72 + func() any { if (dst >= 8) { return 4 }; return 0 }() + func() any { if (src >= 8) { return 1 }; return 0 }()),
			15,
			56,
			246,
			xaMdModrm(dst, src),
		},
	)
}

// Emit a REX.W group-1 `op r64, imm8` (ext 5 = sub, 3 = sbb; imm sign-extended).
// local
func xaEccGrp1I8(acc any, ext any, r any, imm any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			(72 + func() any { if (r >= 8) { return 1 }; return 0 }()),
			131,
			(192 + (ext * 8) + alMod(r, 8)),
			(imm & 255),
		},
	)
}

// Emit `cmovc r64 dst, r64 src`.
// local
func xaEccCmovc(acc any, dst any, src any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			(72 + func() any { if (dst >= 8) { return 4 }; return 0 }() + func() any { if (src >= 8) { return 1 }; return 0 }()),
			15,
			66,
			xaMdModrm(dst, src),
		},
	)
}

// One product row i >= 1: t[i..i+4) += a * b_i with t[i+4] fresh (rcx, rbp scratch, rax zeroed with the flags).
// local
func xaEccRow(acc any, i any, bb any) any {
	t := (8 + i)
	a0 := xaAsm(xaAeadLdq(acc, 2, bb, (8 * i)), xorRr(0, 0))
	a1 := xaEccAdx(xaEccAdx(xaAeadMulxM(a0, 5, 1, 6, 0), 102, t, 1), 243, (t + 1), 5)
	a2 := xaEccAdx(xaEccAdx(xaAeadMulxM(a1, 5, 1, 6, 8), 102, (t + 1), 1), 243, (t + 2), 5)
	a3 := xaEccAdx(xaEccAdx(xaAeadMulxM(a2, 5, 1, 6, 16), 102, (t + 2), 1), 243, (t + 3), 5)
	return xaEccAdx(
		xaEccAdx(xaEccAdx(xaAeadMulxM(a3, (t + 4), 1, 6, 24), 102, (t + 3), 1), 243, (t + 4), 0),
		102,
		(t + 4),
		0,
	)
}

// t[0..8) in r8..r15 = [rsi] * [bb] (bb = rbx for a product, rsi for a square).
// local
func xaEccProd(acc any, bb any) any {
	a0 := xaAeadMulxM(xaAeadLdq(acc, 2, bb, 0), 9, 8, 6, 0)
	a1 := xaAsm(xaAeadMulxM(a0, 10, 1, 6, 8), addRr(9, 1))
	a2 := xaAsm(xaAeadMulxM(a1, 11, 1, 6, 16), adcRr(10, 1))
	a3 := xaAeadAdcRi8(xaAsm(xaAeadMulxM(a2, 12, 1, 6, 24), adcRr(11, 1)), 12, 0)
	return xaEccRow(xaEccRow(xaEccRow(a3, 1, bb), 2, bb), 3, bb)
}

// t[0..8) in r8..r15 = [rsi]^2: the six cross products on the adcx / adox chains, doubled, plus the four squares
// (rcx, rbp, rbx scratch).
// local
func xaEccSqr(acc any) any {
	a0 := xaAeadMulxM(xaAeadMulxM(xaAeadLdq(acc, 2, 6, 0), 10, 9, 6, 8), 11, 1, 6, 16)
	a1 := xaAsm(
		xaAeadMulxM(xaAsm(a0, xorRr(0, 0), adcRr(10, 1)), 12, 5, 6, 24),
		movRm(2, 6, 8),
		adcRr(11, 5),
	)
	a2 := xaEccAdx(
		xaEccAdx(xaAeadMulxM(xaAsm(xaAeadAdcRi8(a1, 12, 0), xorRr(13, 13)), 5, 1, 6, 16), 102, 11, 1),
		243,
		12,
		5,
	)
	a3 := xaEccAdx(xaEccAdx(xaAsm(xaAeadMulxM(a2, 5, 1, 6, 24), movRm(2, 6, 16)), 102, 12, 1), 243, 13, 5)
	a4 := xaAsm(xaAeadMulxM(xaAeadAdcRi8(a3, 13, 0), 14, 1, 6, 24), movRm(2, 6, 0), xorRr(15, 15))
	a5 := xaEccAdx(xaEccAdx(xaEccAdx(xaEccAdx(a4, 102, 9, 9), 243, 13, 1), 102, 10, 10), 243, 14, 15)
	a6 := xaEccAdx(
		xaEccAdx(xaEccAdx(xaAsm(xaAeadMulx(a5, 5, 8, 2), movRm(2, 6, 8)), 102, 11, 11), 243, 9, 5),
		102,
		12,
		12,
	)
	a7 := xaEccAdx(
		xaEccAdx(xaEccAdx(xaAsm(xaAeadMulx(a6, 3, 1, 2), movRm(2, 6, 16)), 102, 13, 13), 243, 10, 1),
		102,
		14,
		14,
	)
	a8 := xaEccAdx(
		xaEccAdx(
			xaEccAdx(xaEccAdx(xaAsm(xaAeadMulx(a7, 5, 1, 2), movRm(2, 6, 24)), 243, 11, 3), 102, 15, 15),
			243,
			12,
			1,
		),
		243,
		13,
		5,
	)
	return xaEccAdx(xaEccAdx(xaAeadMulx(a8, 3, 1, 2), 243, 14, 1), 243, 15, 3)
}

// Store r(base)..r(base + 3) to [rdi].
// local
func xaEccStore4(acc any, base any) any {
	return xaAeadStq(
		xaAeadStq(xaAeadStq(xaAeadStq(acc, 7, 0, base), 7, 8, (base + 1)), 7, 16, (base + 2)),
		7,
		24,
		(base + 3),
	)
}

// [rdi] = r8..r11 + 38 r12..r15, folded below 2^256.
// local
func xaEccRed25519(acc any) any {
	a0 := xaAsm(acc, movRi(2, 38), xorRr(0, 0))
	a1 := xaEccAdx(xaEccAdx(xaAeadMulx(a0, 5, 1, 12), 102, 8, 1), 243, 9, 5)
	a2 := xaEccAdx(xaEccAdx(xaAeadMulx(a1, 5, 1, 13), 102, 9, 1), 243, 10, 5)
	a3 := xaEccAdx(xaEccAdx(xaAeadMulx(a2, 5, 1, 14), 102, 10, 1), 243, 11, 5)
	a4 := xaEccAdx(xaEccAdx(xaEccAdx(xaAeadMulx(a3, 12, 1, 15), 102, 11, 1), 243, 12, 0), 102, 12, 0)
	a5 := xaAsm(
		xaAeadMulx(a4, 5, 1, 12),
		addRr(8, 1),
		adcRr(9, 0),
		adcRr(10, 0),
		adcRr(11, 0),
		sbbRr(1, 1),
		andRi(1, 38),
		addRr(8, 1),
	)
	return xaEccStore4(a5, 8)
}

// One Montgomery step on t[i] = m: t += m p 2^(64 i) (p = 2^256 - 2^224 + 2^192 + 2^96 - 1, rsi = p[3]),
// deferring the carry out of t[i+4] into dead register r(8+i) (for i < 3) or rbx (i = 3) — zero adc0 tail.
// local
func xaEccPstep(acc any, i any) any {
	t := (8 + i)
	c := func() any { if (i == 3) { return 3 }; return t }()
	a0 := xaAsm(xaAeadMulx(xaAsm(acc, movRr(2, t)), 5, 1, 6), movRr(0, t), shlRi(0, 32), shrRi(2, 32))
	a1 := func() any { if (i == 3) { return a0 }; return xaAsm(a0, xorRr(t, t)) }()
	return xaAeadAdcRi8(
		xaAsm(a1, addRr((t + 1), 0), adcRr((t + 2), 2), adcRr((t + 3), 1), adcRr((t + 4), 5)),
		c,
		0,
	)
}

// Reduce `r8..r15 * 2^-256 mod p` into canonical `r12..r15` (four deferred-carry steps, 4-op fold, cmovc sub p).
// local
func xaEccRedp256Reg(acc any) any {
	a0 := xaAsm(acc, movRi(6, -4294967295), xorRr(3, 3))
	a1 := xaEccPstep(xaEccPstep(xaEccPstep(xaEccPstep(a0, 0), 1), 2), 3)
	a2 := xaAsm(
		xaAeadAdcRi8(xaAsm(a1, addRr(13, 8), adcRr(14, 9), adcRr(15, 10)), 3, 0),
		movRr(8, 12),
		movRr(9, 13),
		movRr(10, 14),
		movRr(11, 15),
		movRi(0, 4294967295),
	)
	a3 := xaEccGrp1I8(xaAsm(xaEccGrp1I8(a2, 5, 12, -1), sbbRr(13, 0)), 3, 14, 0)
	a4 := xaEccGrp1I8(xaAsm(a3, sbbRr(15, 6)), 3, 3, 0)
	return xaEccCmovc(xaEccCmovc(xaEccCmovc(xaEccCmovc(a4, 12, 8), 13, 9), 14, 10), 15, 11)
}

// [rdi] = r8..r15 * 2^-256 mod p, canonical.
// local
func xaEccRedp256(acc any) any {
	return xaEccStore4(xaEccRedp256Reg(acc), 12)
}

// Reduction for field f (0 = 2^255 - 19, 1 = P-256).
// local
func xaEccRed(acc any, f any) any {
	if (f == 0) {
		return xaEccRed25519(acc)
	} else {
		return xaEccRedp256(acc)
	}
}

// Zero the scratch GPRs, restore rbx, rbp, r12..r15 and return 1.
// local
func xaEccExit(acc any) any {
	return xaAsm(
		acc,
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(6, 6),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(5),
		pop(3),
		movRi(0, 1),
		ret(),
	)
}

// Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a * b in field f.
// local
func xaRtEccMulOnto(acc any, lbl any, f any) any {
	a0 := xaAsm(acc, label(lbl), push(3), push(5), push(12), push(13), push(14), push(15), movRr(3, 2))
	return xaEccExit(xaEccRed(xaEccProd(a0, 3), f))
}

// Emit `lbl(rdi = d, rsi = a, rdx = n)`: d = a^(2^n) in field f (n >= 1 squarings; the public count lives at [rsp]).
// local
func xaRtEccSqOnto(acc any, lbl any, f any) any {
	lp := alCat(".L", lbl, "_lp")
	a0 := xaAsm(
		acc,
		label(lbl),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		push(2),
		label(lp),
	)
	a1 := xaEccRed(xaEccSqr(a0), f)
	return xaEccExit(
		xaAsm(
			a1,
			movRr(6, 7),
			movRm(0, 4, 0),
			subRi(0, 1),
			movMr(4, 0, 0),
			jcc("ne", lp),
			pop(0),
			xorRr(0, 0),
		),
	)
}

// Load [rsi] into r8..r11 and add (sub-p nil) or subtract [rdx] with the carry chain.
// local
func xaEccLoadOp(acc any, subP any) any {
	a0 := xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(acc, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24)
	return xaAeadGm(
		xaAeadGm(
			xaAeadGm(
				xaAeadGm(
					a0,
					func() any { if alTruthy(subP) { return []any{43} }; return []any{3} }(),
					8,
					2,
					0,
					nil,
				),
				func() any { if alTruthy(subP) { return []any{27} }; return []any{19} }(),
				9,
				2,
				8,
				nil,
			),
			func() any { if alTruthy(subP) { return []any{27} }; return []any{19} }(),
			10,
			2,
			16,
			nil,
		),
		func() any { if alTruthy(subP) { return []any{27} }; return []any{19} }(),
		11,
		2,
		24,
		nil,
	)
}

// Fold the carry (add) or borrow (sub) of r8..r11 twice as +-38 (GF(2^255 - 19), result below 2^256).
// local
func xaEccFold38(acc any, subP any) any {
	e := func() any { if alTruthy(subP) { return 3 }; return 2 }()
	a0 := xaAsm(acc, sbbRr(0, 0), andRi(0, 38))
	a1 := func() any { if alTruthy(subP) { return xaAsm(a0, subRr(8, 0)) }; return xaAsm(a0, addRr(8, 0)) }()
	a2 := xaEccGrp1I8(xaEccGrp1I8(xaEccGrp1I8(a1, e, 9, 0), e, 10, 0), e, 11, 0)
	a3 := xaAsm(a2, sbbRr(0, 0), andRi(0, 38))
	if alTruthy(subP) {
		return xaAsm(a3, subRr(8, 0))
	} else {
		return xaAsm(a3, addRr(8, 0))
	}
}

// With rax = 0 (keep) or -1 (add p): r8..r11 += p & rax (rcx, rdx clobbered).
// local
func xaEccAddpMask(acc any) any {
	return xaAsm(
		acc,
		movRi(1, 4294967295),
		movRi(2, -4294967295),
		andRr(1, 0),
		andRr(2, 0),
		addRr(8, 0),
		adcRr(9, 1),
		adcRr(10, 6),
		adcRr(11, 2),
	)
}

// Core add / sub body on `[rsi]` and `[rdx]` into `[rdi]` in field f (clobbers rax, rcx, rdx, rsi, r8..r11).
// local
func xaEccAddsubBody(acc any, f any, subP any) any {
	a0 := xaAsm(acc, xorRr(0, 0))
	a1 := xaEccLoadOp(a0, subP)
	a2 := func() any {
		if (f == 0) {
			return xaEccFold38(a1, subP)
		} else if alTruthy(subP) {
			return xaEccAddpMask(xaAsm(a1, sbbRr(0, 0), xorRr(6, 6)))
		} else {
			return xaEccAddpMask(
				xaEccGrp1I8(
					xaAsm(
						xaEccGrp1I8(
							xaAsm(a1, adcRr(0, 0), movRi(1, 4294967295), movRi(2, -4294967295), xorRr(6, 6)),
							5,
							8,
							-1,
						),
						sbbRr(9, 1),
						sbbRr(10, 6),
						sbbRr(11, 2),
					),
					3,
					0,
					0,
				),
			)
		}
	}()
	return xaEccStore4(a2, 8)
}

// Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a + b (sub-p nil) or a - b in field f; caller-saved registers only.
// local
func xaRtEccAddsubOnto(acc any, lbl any, f any, subP any) any {
	return xaAsm(
		xaEccAddsubBody(xaAsm(acc, label(lbl)), f, subP),
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(6, 6),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		movRi(0, 1),
		ret(),
	)
}

// Emit `vmovq xmm_dst, r64_src` (VEX.66.0F.W1 6E /r).
// local
func xaEccVmovq(acc any, xmm any, gpr any) any {
	return xaAeadEmitBytes(
		acc,
		[]any{
			196,
			(func() any { if (xmm >= 8) { return 0 }; return 128 }() + 64 + func() any { if (gpr >= 8) { return 0 }; return 32 }() + 1),
			249,
			110,
			xaMdModrm(xmm, gpr),
		},
	)
}

// Load the address of operand `op` (int = rsp+op, (p . off) = [rsp+po]+off, (q . off) = [rsp+qo]+off) into `reg`.
// local
func xaEccAddr(acc any, reg any, op any, po any, qo any) any {
	if (!pairp(op)) {
		return xaAsm(acc, leaRm(reg, 4, op))
	} else {
		so := func() any { if alEq(alHead(op), alSym("p")) { return po }; return qo }()
		d := alTail(op)
		a0 := xaAsm(acc, movRm(reg, 4, so))
		if (d == 0) {
			return a0
		} else {
			return xaAsm(a0, addRi(reg, d))
		}
	}
}

// Conditional subtract P-256 from `(rax : r8..r11)` after an addition (clobbers rax, rcx, rdx, rsi).
// local
func xaEccP256Csub(acc any) any {
	return xaEccAddpMask(
		xaEccGrp1I8(
			xaAsm(
				xaEccGrp1I8(
					xaAsm(acc, adcRr(0, 0), movRi(1, 4294967295), movRi(2, -4294967295), xorRr(6, 6)),
					5,
					8,
					-1,
				),
				sbbRr(9, 1),
				sbbRr(10, 6),
				sbbRr(11, 2),
			),
			3,
			0,
			0,
		),
	)
}

// Double `r8..r11` modulo P-256 in registers (zero memory traffic; preserves r12..r15).
// local
func xaEccP256DblReg(acc any) any {
	return xaEccP256Csub(xaAsm(acc, xorRr(0, 0), addRr(8, 8), adcRr(9, 9), adcRr(10, 10), adcRr(11, 11)))
}

// Copy `r12..r15` into `r8..r11` (zero-latency mov-elimination on Zen 4).
// local
func xaEccMv128(acc any) any {
	return xaAsm(acc, movRr(8, 12), movRr(9, 13), movRr(10, 14), movRr(11, 15))
}

// Emit one fused field operation (mul / sqr / add / sub / copy / dbl / mul-dbl / sqr-dbl3 / mul-dbl48 / mul-mul3).
// local
func xaEccEmitOp(acc any, f any, po any, qo any, ins any) any {
	k := alHead(ins)
	d := nth(1, ins)
	a := nth(2, ins)
	if alEq(k, alSym("mul")) {
		a0 := xaEccAddr(xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
		return xaEccRed(xaEccProd(a0, 3), f)
	} else if alEq(k, alSym("sqr")) {
		a0 := xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo)
		return xaEccRed(xaEccSqr(a0), f)
	} else if alEq(k, alSym("copy")) {
		a0 := xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo)
		return xaEccStore4(
			xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
			8,
		)
	} else if alEq(k, alSym("dbl")) {
		a0 := xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo)
		a1 := xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24)
		return xaEccStore4(xaEccP256DblReg(a1), 8)
	} else if alEq(k, alSym("mul-dbl")) {
		a0 := xaEccAddr(xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
		a1 := xaEccMv128(xaEccRedp256Reg(xaEccProd(a0, 3)))
		return xaEccStore4(xaEccP256DblReg(a1), 8)
	} else if alEq(k, alSym("sqr-dbl3")) {
		a0 := xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo)
		a1 := xaEccMv128(xaEccRedp256Reg(xaEccSqr(a0)))
		return xaEccStore4(xaEccP256DblReg(xaEccP256DblReg(xaEccP256DblReg(a1))), 8)
	} else if alEq(k, alSym("mul-dbl48")) {
		a0 := xaEccAddr(xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
		a1 := xaEccMv128(xaEccRedp256Reg(xaEccProd(a0, 3)))
		a2 := xaEccStore4(xaEccP256DblReg(xaEccP256DblReg(a1)), 8)
		return xaEccStore4(xaEccAddr(xaEccP256DblReg(a2), 7, nth(4, ins), po, qo), 8)
	} else if alEq(k, alSym("mul-mul3")) {
		a0 := xaEccAddr(xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
		a1 := xaEccP256DblReg(xaEccMv128(xaEccRedp256Reg(xaEccProd(a0, 3))))
		a2 := xaEccP256Csub(xaAsm(a1, xorRr(0, 0), addRr(8, 12), adcRr(9, 13), adcRr(10, 14), adcRr(11, 15)))
		return xaEccStore4(a2, 8)
	} else {
		a0 := xaEccAddr(xaEccAddr(xaEccAddr(acc, 7, d, po, qo), 6, a, po, qo), 2, nth(3, ins), po, qo)
		return xaEccAddsubBody(a0, f, alEq(k, alSym("sub")))
	}
}

// Emit a sequence of fused field operations in field `f`.
// local
func xaEccRunSeq(acc any, f any, po any, qo any, ops any) any {
	if (ops == nil) {
		return acc
	} else {
		return xaEccRunSeq(xaEccEmitOp(acc, f, po, qo, alHead(ops)), f, po, qo, alTail(ops))
	}
}

// Constant-time scalar swap of four 64-bit lanes between `[rsp + oa]` and `[rsp + ob]` masked by `rax`.
// local
func xaEccCswap4(acc any, oa any, ob any, k any) any {
	if (k == 32) {
		return acc
	} else {
		return xaEccCswap4(
			xaAeadStq(
				xaAeadStq(
					xaAsm(
						xaAeadLdq(xaAeadLdq(acc, 8, 4, (oa + k)), 9, 4, (ob + k)),
						movRr(10, 8),
						xorRr(10, 9),
						andRr(10, 0),
						xorRr(8, 10),
						xorRr(9, 10),
					),
					4,
					(oa + k),
					8,
				),
				4,
				(ob + k),
				9,
			),
			oa,
			ob,
			(k + 8),
		)
	}
}

// Constant-time scalar swap of 32-byte stack slots `[rsp + oa]` and `[rsp + ob]` when `bit-off` low bit is 1.
// local
func xaEccCswapStk(acc any, oa any, ob any, bitOff any) any {
	return xaEccCswap4(xaAsm(acc, movRm(0, 4, bitOff), andRi(0, 1), negR(0)), oa, ob, 0)
}

// Fused leaf epilogue: wipe `ny` 32-byte stack slots via legacy SSE2 (zero AVX transition penalty), release `fsz`
// bytes, zero scratch GPRs and return 1.
// local
func xaEccFusedExit(acc any, fsz any, ny any) any {
	return xaEccExit(xaAsm(xaAeadWipe16(xaAsm(acc, pxorXx(1, 1)), 0, (ny * 2)), addRi(4, fsz)))
}

// Emit `rt_p256_dbl_hw(rdi = P, rsi = count)`: `count >= 1` Jacobian a = -3 doublings of P = (x, y, z).
// local
func xaRtP256DblOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_p256_dbl_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 256),
		movMr(4, 224, 7),
		movMr(4, 232, 6),
		label(".Lpdbl_lp"),
	)
	ops := []any{
		[]any{alSym("sqr"), 0, alCons(alSym("p"), 64)},
		[]any{alSym("sqr"), 32, alCons(alSym("p"), 32)},
		[]any{alSym("mul-dbl48"), 128, alCons(alSym("p"), 0), 32, 160},
		[]any{alSym("sub"), 96, alCons(alSym("p"), 0), 0},
		[]any{alSym("add"), 64, alCons(alSym("p"), 0), 0},
		[]any{alSym("mul-mul3"), 96, 96, 64},
		[]any{alSym("sqr"), 192, 96},
		[]any{alSym("sub"), alCons(alSym("p"), 0), 192, 160},
		[]any{alSym("mul-dbl"), alCons(alSym("p"), 64), alCons(alSym("p"), 32), alCons(alSym("p"), 64)},
		[]any{alSym("sub"), 160, 128, alCons(alSym("p"), 0)},
		[]any{alSym("mul"), 160, 96, 160},
		[]any{alSym("sqr-dbl3"), 192, 32},
		[]any{alSym("sub"), alCons(alSym("p"), 32), 160, 192},
	}
	a1 := xaEccRunSeq(a0, 1, 224, 224, ops)
	return xaEccFusedExit(
		xaAsm(a1, movRm(0, 4, 232), subRi(0, 1), movMr(4, 232, 0), jcc("ne", ".Lpdbl_lp")),
		256,
		8,
	)
}

// Emit `rt_p256_madd_hw(rdi = P, rsi = Q, rdx = neg, rcx = out_st)`: incomplete Jacobian mixed add P += +-Q,
// storing fixnum status `(z==0) | ((R==0) << 1)` at `[out_st]` (constant-time conditional negate, zero secret branches).
// local
func xaRtP256MaddOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_p256_madd_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 320),
		movMr(4, 256, 7),
		movMr(4, 264, 6),
		movMr(4, 272, 1),
		movRr(5, 2),
	)
	a1 := xaEccAddpMask(
		xaAsm(
			xaAeadLdq(xaAeadLdq(xaAeadLdq(xaAeadLdq(a0, 12, 6, 32), 13, 6, 40), 14, 6, 48), 15, 6, 56),
			xorRr(8, 8),
			xorRr(9, 9),
			xorRr(10, 10),
			xorRr(11, 11),
			subRr(8, 12),
			sbbRr(9, 13),
			sbbRr(10, 14),
			sbbRr(11, 15),
			sbbRr(0, 0),
			xorRr(6, 6),
		),
	)
	a2 := xaEccStore4(
		xaAsm(
			xaEccCmovc(
				xaEccCmovc(xaEccCmovc(xaEccCmovc(xaAsm(a1, shrRi(5, 1)), 12, 8), 13, 9), 14, 10),
				15,
				11,
			),
			leaRm(7, 4, 224),
		),
		12,
	)
	a3 := xaAsm(
		xaEccRunSeq(
			a2,
			1,
			256,
			264,
			[]any{
				[]any{alSym("sqr"), 0, alCons(alSym("p"), 64)},
				[]any{alSym("mul"), 32, alCons(alSym("q"), 0), 0},
				[]any{alSym("mul"), 64, alCons(alSym("p"), 64), 0},
				[]any{alSym("sub"), 0, 32, alCons(alSym("p"), 0)},
				[]any{alSym("mul"), 64, 224, 64},
				[]any{alSym("sqr"), 128, 0},
				[]any{alSym("sub"), 32, 64, alCons(alSym("p"), 32)},
			},
		),
		orRr(8, 9),
		orRr(10, 11),
		orRr(8, 10),
		movMr(4, 288, 8),
	)
	a4 := xaAsm(
		xaEccRunSeq(
			a3,
			1,
			256,
			264,
			[]any{
				[]any{alSym("mul"), 96, 0, 128},
				[]any{alSym("sqr"), 160, 32},
				[]any{alSym("mul"), 64, alCons(alSym("p"), 0), 128},
				[]any{alSym("sub"), 160, 160, 96},
				[]any{alSym("dbl"), 192, 64},
				[]any{alSym("mul"), 128, alCons(alSym("p"), 32), 96},
				[]any{alSym("sub"), alCons(alSym("p"), 0), 160, 192},
				[]any{alSym("sub"), 160, 64, alCons(alSym("p"), 0)},
				[]any{alSym("mul"), alCons(alSym("p"), 64), alCons(alSym("p"), 64), 0},
			},
		),
		orRr(12, 13),
		orRr(14, 15),
		orRr(12, 14),
		movMr(4, 280, 12),
	)
	a5 := xaAsm(
		xaEccRunSeq(
			a4,
			1,
			256,
			264,
			[]any{[]any{alSym("mul"), 160, 32, 160}, []any{alSym("sub"), alCons(alSym("p"), 32), 160, 128}},
		),
		movRm(8, 4, 280),
		movRr(9, 8),
		negR(9),
		orRr(8, 9),
		shrRi(8, 63),
		xorRi(8, 1),
		movRm(10, 4, 288),
		movRr(11, 10),
		negR(11),
		orRr(10, 11),
		shrRi(10, 63),
		xorRi(10, 1),
		shlRi(10, 1),
		orRr(8, 10),
		movRm(7, 4, 272),
		movMr(7, 0, 8),
	)
	return xaEccFusedExit(a5, 320, 10)
}

// Emit `rt_fe25519_ed_dbl_hw(rdi = P, rsi = count, rdx = want_t)`: `count >= 1` extended Edwards doublings of P,
// computing T = E * H after the final iteration when public `want_t != 0`.
// local
func xaRtEdDblOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_fe25519_ed_dbl_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 256),
		movMr(4, 224, 7),
		movMr(4, 232, 6),
		movMr(4, 240, 2),
		label(".Ledbl_lp"),
	)
	ops := []any{
		[]any{alSym("sqr"), 0, alCons(alSym("p"), 0)},
		[]any{alSym("sqr"), 32, alCons(alSym("p"), 32)},
		[]any{alSym("sqr"), 64, alCons(alSym("p"), 64)},
		[]any{alSym("add"), 64, 64, 64},
		[]any{alSym("add"), 192, 0, 32},
		[]any{alSym("add"), 96, alCons(alSym("p"), 0), alCons(alSym("p"), 32)},
		[]any{alSym("sqr"), 96, 96},
		[]any{alSym("sub"), 96, 192, 96},
		[]any{alSym("sub"), 160, 0, 32},
		[]any{alSym("add"), 128, 64, 160},
		[]any{alSym("mul"), alCons(alSym("p"), 0), 96, 128},
		[]any{alSym("mul"), alCons(alSym("p"), 32), 160, 192},
		[]any{alSym("mul"), alCons(alSym("p"), 64), 128, 160},
	}
	a1 := xaAsm(
		xaEccRunSeq(a0, 0, 224, 224, ops),
		movRm(0, 4, 232),
		subRi(0, 1),
		movMr(4, 232, 0),
		jcc("ne", ".Ledbl_lp"),
		movRm(0, 4, 240),
		cmpRi(0, 0),
		jcc("e", ".Ledbl_dn"),
	)
	a2 := xaEccRunSeq(a1, 0, 224, 224, []any{[]any{alSym("mul"), alCons(alSym("p"), 96), 96, 192}})
	return xaEccFusedExit(xaAsm(a2, label(".Ledbl_dn")), 256, 8)
}

// Emit `rt_fe25519_ed_add_hw(rdi = P, rsi = Q, rdx = neg, rcx = flags)`: extended Edwards addition P += +-Q
// (`flags` bit 0 = want_t, bit 1 = cached 4-slot Q vs Niels 3-slot Q; constant-time masked swap for `neg`).
// local
func xaRtEdAddOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_fe25519_ed_add_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 352),
		movMr(4, 320, 7),
		movMr(4, 328, 6),
		movMr(4, 336, 2),
		movMr(4, 344, 1),
	)
	a1 := xaEccCswapStk(
		xaEccRunSeq(
			a0,
			0,
			320,
			328,
			[]any{
				[]any{alSym("copy"), 256, alCons(alSym("q"), 0)},
				[]any{alSym("copy"), 288, alCons(alSym("q"), 32)},
			},
		),
		256,
		288,
		336,
	)
	a2 := xaAsm(
		xaEccRunSeq(
			a1,
			0,
			320,
			328,
			[]any{
				[]any{alSym("sub"), 0, alCons(alSym("p"), 32), alCons(alSym("p"), 0)},
				[]any{alSym("add"), 32, alCons(alSym("p"), 32), alCons(alSym("p"), 0)},
				[]any{alSym("mul"), 0, 0, 288},
				[]any{alSym("mul"), 32, 32, 256},
			},
		),
		movRm(0, 4, 344),
		andRi(0, 2),
		cmpRi(0, 0),
		jcc("ne", ".Leda_c"),
	)
	a3 := xaAsm(
		xaEccRunSeq(
			a2,
			0,
			320,
			328,
			[]any{
				[]any{alSym("mul"), 64, alCons(alSym("p"), 96), alCons(alSym("q"), 64)},
				[]any{alSym("add"), 96, alCons(alSym("p"), 64), alCons(alSym("p"), 64)},
			},
		),
		jmp(".Leda_t"),
		label(".Leda_c"),
	)
	a4 := xaEccRunSeq(
		a3,
		0,
		320,
		328,
		[]any{
			[]any{alSym("mul"), 64, alCons(alSym("p"), 96), alCons(alSym("q"), 96)},
			[]any{alSym("mul"), 96, alCons(alSym("p"), 64), alCons(alSym("q"), 64)},
		},
	)
	a5 := xaEccCswapStk(
		xaEccRunSeq(
			xaAsm(a4, label(".Leda_t")),
			0,
			320,
			328,
			[]any{
				[]any{alSym("sub"), 128, 32, 0},
				[]any{alSym("add"), 224, 32, 0},
				[]any{alSym("sub"), 160, 96, 64},
				[]any{alSym("add"), 192, 96, 64},
			},
		),
		160,
		192,
		336,
	)
	a6 := xaAsm(
		xaEccRunSeq(
			a5,
			0,
			320,
			328,
			[]any{
				[]any{alSym("mul"), alCons(alSym("p"), 0), 128, 160},
				[]any{alSym("mul"), alCons(alSym("p"), 32), 192, 224},
				[]any{alSym("mul"), alCons(alSym("p"), 64), 160, 192},
			},
		),
		movRm(0, 4, 344),
		andRi(0, 1),
		cmpRi(0, 0),
		jcc("e", ".Leda_d"),
	)
	a7 := xaEccRunSeq(a6, 0, 320, 328, []any{[]any{alSym("mul"), alCons(alSym("p"), 96), 128, 224}})
	return xaEccFusedExit(xaAsm(a7, label(".Leda_d")), 352, 11)
}

// One AVX2 masked-scan loop body for `c` 32-byte slots (2 or 3): masks `[rsi + 32*s]` by `ymm3` into `ymm(s)`.
// local
func xaEccLkpBody(acc any, c any, lp any) any {
	a0 := xaAsm(
		acc,
		label(lp),
		movRr(10, 9),
		xorRr(10, 8),
		movRr(11, 10),
		negR(11),
		orRr(10, 11),
		sarRi(10, 63),
		notR(10),
	)
	a1 := xaAeadVx(xaEccVmovq(a0, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1)
	a2 := xaAeadVpor(xaAeadVxm(a1, 1, 1, 1, 3, 219, 4, 6, 0, -1), 0, 0, 4)
	a3 := xaAeadVpor(xaAeadVxm(a2, 1, 1, 1, 3, 219, 4, 6, 32, -1), 1, 1, 4)
	a4 := func() any { if (c == 3) { return xaAeadVpor(xaAeadVxm(a3, 1, 1, 1, 3, 219, 4, 6, 64, -1), 2, 2, 4) }; return a3 }()
	return xaAsm(a4, addRi(6, (c * 32)), addRi(9, 1), cmpRr(9, 1), jcc("b", lp))
}

// Shared secret-wiping epilogue for `rt_ecc_lookup_hw`: clears all YMMs and scratch GPRs/flags and returns 1.
// local
func xaEccLkpExit(acc any) any {
	return xaAsm(
		xaAeadVzeroall(acc),
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(6, 6),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		movRi(0, 1),
		ret(),
	)
}

// Emit `rt_ecc_lookup_hw(rdi = dp, rsi = tp, rdx = c, rcx = e, r8 = k)`: constant-time AVX2 masked table lookup
// for `c = 2` (P-256) or `c = 3` (Ed25519) 32-byte slots across `e` entries; caller-saved registers only.
// local
func xaRtEccLookupOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_ecc_lookup_hw"),
		cmpRi(2, 3),
		jcc("e", ".Llkp_c3"),
		cmpRi(1, 8),
		jcc("ne", ".Llkp_c2"),
		movRi(10, 8),
		cmpRi(8, 8),
		cmovcc("b", 10, 8),
	)
	a1 := xaAeadVx(
		xaAeadVpsrld(
			xaAeadVx(
				xaAeadVx(xaAeadVx(xaEccVmovq(a0, 7, 10), 1, 1, 2, 0, 88, 7, 7, -1), 1, 1, 1, 8, 239, 8, 8, -1),
				1,
				1,
				1,
				8,
				118,
				9,
				8,
				-1,
			),
			9,
			9,
			31,
		),
		1,
		1,
		1,
		9,
		254,
		6,
		9,
		-1,
	)
	a2 := xaAsm(
		xaAeadVzeroall(xaAsm(xaEccLkpExit(xaEccLkpC2e8(a1, 0)), label(".Llkp_c2"))),
		xorRr(9, 9),
		cmpRi(1, 0),
		jcc("e", ".Llkp_st"),
	)
	a3 := xaAsm(
		xaAeadVzeroall(xaAsm(xaEccLkpBody(a2, 2, ".Llkp_2"), jmp(".Llkp_st"), label(".Llkp_c3"))),
		xorRr(9, 9),
		cmpRi(1, 0),
		jcc("e", ".Llkp_st"),
	)
	a4 := xaAsm(xaEccLkpBody(a3, 3, ".Llkp_3"), label(".Llkp_st"))
	a5 := xaAsm(xaAeadYst(xaAeadYst(a4, 7, 0, 0), 7, 32, 1), cmpRi(2, 3), jcc("ne", ".Llkp_dn"))
	return xaEccLkpExit(xaAsm(xaAeadYst(a5, 7, 64, 2), label(".Llkp_dn")))
}

// Emit `rt_ecc_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_ECC=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
// and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
// local
func xaRtEccProbeOnto(acc any) any {
	return xaRtEnvCpuidProbeOnto(
		acc,
		"rt_ecc_hw_probe",
		".Lecp_",
		[]any{1162431553, 1330536270, 1599555679, 1027818309},
		524576,
		1,
		3,
		0,
		0,
	)
}

// True when the field VM is present in the shaken runtime routine set `rt-names`.
func xaRtEccNeededP(rtNames any) any {
	return (!(xaSbHasP("rt_w1d_ecc_hw_flags", rtNames) == nil))
}

// Emit the ECC probe, eight field arithmetic leaves, four fused point-op leaves, the AVX2 lookup leaf, and the P-384 leaves.
func xaRtEccX64Ir() any {
	return xaAppendFast(
		reverse(
			xaRtEccLookupOnto(
				xaRtEdAddOnto(
					xaRtEdDblOnto(
						xaRtP256MaddOnto(
							xaRtP256DblOnto(
								xaRtEccAddsubOnto(
									xaRtEccAddsubOnto(
										xaRtEccAddsubOnto(
											xaRtEccAddsubOnto(
												xaRtEccSqOnto(
													xaRtEccMulOnto(
														xaRtEccSqOnto(
															xaRtEccMulOnto(xaRtEccProbeOnto(nil), "rt_fe25519_mul_hw", 0),
															"rt_fe25519_sq_hw",
															0,
														),
														"rt_p256_mont_mul_hw",
														1,
													),
													"rt_p256_mont_sq_hw",
													1,
												),
												"rt_fe25519_add_hw",
												0,
												nil,
											),
											"rt_fe25519_sub_hw",
											0,
											true,
										),
										"rt_p256_add_hw",
										1,
										nil,
									),
									"rt_p256_sub_hw",
									1,
									true,
								),
							),
						),
					),
				),
			),
		),
		xaRtP384X64Ir(),
	)
}

// Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, [base + disp]`.
// local
func xaModexpAdxM(acc any, pfx any, dst any, base any, disp any) any {
	return xaAeadEmitBytes(
		acc,
		alCons(pfx, alCons((72 + func() any { if (dst >= 8) { return 4 }; return 0 }() + func() any { if (base >= 8) { return 1 }; return 0 }()), alCons(15, alCons(56, alCons(246, xaAeadMemop(dst, base, disp)))))),
	)
}

// Emit `sbb r64, [base + disp]`.
// local
func xaModexpSbbqM(acc any, dst any, base any, disp any) any {
	return xaAeadGm(acc, []any{27}, dst, base, disp, nil)
}

// Emit one limb of a 4x-unrolled multiply-add loop (`[rdi + o] += [rsi + o] * rdx`) using `lo` and alternating `hi`.
// local
func xaModexpLimb(acc any, k any, lo any, hiDst any, hiPrev any) any {
	o := (k * 8)
	a0 := xaAeadMulxM(acc, hiDst, lo, 6, o)
	a1 := xaModexpAdxM(a0, 102, lo, 7, o)
	a2 := xaEccAdx(a1, 243, lo, hiPrev)
	return xaAeadStq(a2, 7, o, lo)
}

// Emit 4 limbs `k0..k0+3` of a multiply-add loop (`[rdi + o] += [rsi + o] * rdx`).
// local
func xaModexpLimb4(acc any, k0 any) any {
	return xaModexpLimb(
		xaModexpLimb(
			xaModexpLimb(xaModexpLimb(acc, k0, 0, 11, 10), (k0 + 1), 9, 10, 11),
			(k0 + 2),
			0,
			11,
			10,
		),
		(k0 + 3),
		9,
		10,
		11,
	)
}

// Emit a 16x+8x+4x-unrolled multiply-add loop (`[rdi] += [rsi] * rdx`) over `rcx` limbs (`r8 == 0`, carry in `r10`).
// local
func xaModexpMaddLoop(acc any, lp8 any, lp4 any, lp1c any, lp1 any, lpd any) any {
	lp16 := alCat(lp8, "x")
	a0 := xaAsm(acc, cmpRi(1, 16), jcc("b", alCat(lp8, "c")), label(lp16), xorRr(0, 0))
	a1 := xaModexpLimb4(xaModexpLimb4(xaModexpLimb4(xaModexpLimb4(a0, 0), 4), 8), 12)
	a2 := xaAsm(
		xaEccAdx(xaEccAdx(a1, 102, 10, 8), 243, 10, 8),
		addRi(6, 128),
		addRi(7, 128),
		subRi(1, 16),
		cmpRi(1, 16),
		jcc("ae", lp16),
		label(alCat(lp8, "c")),
		cmpRi(1, 8),
		jcc("b", alCat(lp4, "c")),
		label(lp8),
		xorRr(0, 0),
	)
	a3 := xaModexpLimb4(xaModexpLimb4(a2, 0), 4)
	a4 := xaAsm(
		xaEccAdx(xaEccAdx(a3, 102, 10, 8), 243, 10, 8),
		addRi(6, 64),
		addRi(7, 64),
		subRi(1, 8),
		label(alCat(lp4, "c")),
		cmpRi(1, 4),
		jcc("b", lp1c),
		label(lp4),
		xorRr(0, 0),
	)
	a5 := xaModexpLimb4(a4, 0)
	a6 := xaAsm(
		xaEccAdx(xaEccAdx(a5, 102, 10, 8), 243, 10, 8),
		addRi(6, 32),
		addRi(7, 32),
		subRi(1, 4),
		label(lp1c),
		cmpRi(1, 0),
		jcc("e", lpd),
		label(lp1),
		xorRr(0, 0),
	)
	a7 := xaModexpLimb(a6, 0, 0, 11, 10)
	return xaAsm(
		xaEccAdx(xaEccAdx(xaAsm(a7, movRr(10, 11)), 102, 10, 8), 243, 10, 8),
		addRi(6, 8),
		addRi(7, 8),
		subRi(1, 1),
		jcc("ne", lp1),
		label(lpd),
	)
}

// Emit SOS Montgomery reduction (`t[0..2n-1]` -> canonical `dst[0..n-1]`) with `n0_inv` at `[r14 + 1040]`,
// `[rsp+0] = dst`, `r13 = mod`, `r14 = tbuf`, `r15 = nlimbs`, `rbx = 8 * nlimbs`, local labels prefixed `pfx`.
// local
func xaModexpSosReduce(acc any, pfx any) any {
	a0 := xaAsm(
		acc,
		xorRr(8, 8),
		xorRr(12, 12),
		movRr(5, 15),
		movMr(4, 8, 14),
		label(alCat(pfx, "ro")),
		movRm(7, 4, 8),
	)
	a1 := xaAeadImulqM(xaAeadLdq(a0, 2, 7, 0), 2, 14, 1040)
	a2 := xaAsm(a1, movRr(6, 13), movRr(1, 15), xorRr(10, 10))
	a3 := xaModexpMaddLoop(
		a2,
		alCat(pfx, "r8"),
		alCat(pfx, "r4"),
		alCat(pfx, "r1c"),
		alCat(pfx, "r1"),
		alCat(pfx, "rd"),
	)
	a4 := xaAeadStq(
		xaAsm(xaAeadLdq(a3, 0, 7, 0), addRr(0, 10), movRr(9, 8), adcRr(9, 8), addRr(0, 12), adcRr(9, 8)),
		7,
		0,
		0,
	)
	a5 := xaAsm(
		a4,
		movRr(12, 9),
		movRm(0, 4, 8),
		addRi(0, 8),
		movMr(4, 8, 0),
		subRi(5, 1),
		jcc("ne", alCat(pfx, "ro")),
		movRm(7, 4, 0),
		movRr(6, 14),
		addRr(6, 3),
		movRr(8, 13),
		movRr(1, 15),
		xorRr(9, 9),
		label(alCat(pfx, "sb")),
	)
	a6 := xaAeadStq(
		xaAsm(xaModexpSbbqM(xaAsm(xaAeadLdq(a5, 0, 6, 0), addRr(9, 9)), 0, 8, 0), sbbRr(9, 9)),
		7,
		0,
		0,
	)
	a7 := xaAsm(
		a6,
		addRi(6, 8),
		addRi(8, 8),
		addRi(7, 8),
		subRi(1, 1),
		jcc("ne", alCat(pfx, "sb")),
		movRr(0, 12),
		addRr(9, 9),
	)
	a8 := xaAsm(
		xaEccGrp1I8(a7, 3, 0, 0),
		sbbRr(9, 9),
		movRm(7, 4, 0),
		movRr(6, 14),
		addRr(6, 3),
		movRr(1, 15),
		label(alCat(pfx, "sl")),
	)
	a9 := xaAsm(xaAeadLdq(xaAeadLdq(a8, 0, 7, 0), 2, 6, 0), xorRr(2, 0), andRr(2, 9), xorRr(0, 2))
	return xaAsm(
		xaAeadStq(a9, 7, 0, 0),
		addRi(7, 8),
		addRi(6, 8),
		subRi(1, 1),
		jcc("ne", alCat(pfx, "sl")),
	)
}

// Shared epilogue for `rt_mont_mul_hw` and `rt_mont_sqr_hw`: free `fsz` public stack bytes, restore callee-saved, scrub.
// local
func xaModexpLeafExit(acc any, fsz any) any {
	return xaAsm(
		acc,
		addRi(4, fsz),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(5),
		pop(3),
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(6, 6),
		xorRr(7, 7),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		movRi(0, 1),
		ret(),
	)
}

// Emit `rt_mont_mul_hw(rdi = dst, rsi = a, rdx = b, rcx = mod, r8 = tbuf, r9 = nlimbs) -> 1`:
// 4x-unrolled BMI2+ADX SOS Montgomery multiply; reads `n0_inv` at `[tbuf+1040]`, zero stack secrets, full GPR scrub.
// local
func xaRtMontMulHwOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_mont_mul_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 24),
		movMr(4, 0, 7),
		movMr(4, 8, 2),
		movRr(12, 6),
		movRr(13, 1),
		movRr(14, 8),
		movRr(15, 9),
		movRr(3, 9),
		shlRi(3, 3),
		xorRr(0, 0),
		movRr(7, 14),
		movRr(1, 15),
		shlRi(1, 1),
		label(".Lmm_z"),
	)
	a1 := xaAsm(
		xaAeadStq(a0, 7, 0, 0),
		addRi(7, 8),
		subRi(1, 1),
		jcc("ne", ".Lmm_z"),
		movRr(5, 15),
		xorRr(8, 8),
		movMr(4, 16, 14),
		label(".Lmm_out"),
		movRm(0, 4, 8),
	)
	a2 := xaAsm(
		xaAeadLdq(a1, 2, 0, 0),
		addRi(0, 8),
		movMr(4, 8, 0),
		movRr(6, 12),
		movRm(7, 4, 16),
		movRr(1, 15),
		xorRr(10, 10),
	)
	a3 := xaModexpMaddLoop(a2, ".Lmm_m8", ".Lmm_m4", ".Lmm_m1c", ".Lmm_m1", ".Lmm_md")
	a4 := xaAsm(
		xaAeadStq(a3, 7, 0, 10),
		movRm(0, 4, 16),
		addRi(0, 8),
		movMr(4, 16, 0),
		subRi(5, 1),
		jcc("ne", ".Lmm_out"),
	)
	return xaModexpLeafExit(xaModexpSosReduce(a4, ".Lmm_"), 24)
}

// Emit `rt_mont_sqr_hw(rdi = dst, rsi = a, rdx = mod, rcx = tbuf, r8 = nlimbs, r9 = count) -> 1`:
// Runs `count >= 1` consecutive BMI2+ADX SOS Montgomery squarings (triangular product + fused double/diag + SOS reduce).
// local
func xaRtMontSqrHwOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_mont_sqr_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 40),
		movMr(4, 0, 7),
		movMr(4, 16, 9),
		movRr(12, 6),
		movRr(13, 2),
		movRr(14, 1),
		movRr(15, 8),
		movRr(3, 8),
		shlRi(3, 3),
		label(".Lms_cnt"),
		xorRr(0, 0),
		movRr(7, 14),
		movRr(1, 15),
		shlRi(1, 1),
		label(".Lms_z"),
	)
	a1 := xaAsm(
		xaAeadStq(a0, 7, 0, 0),
		addRi(7, 8),
		subRi(1, 1),
		jcc("ne", ".Lms_z"),
		cmpRi(15, 1),
		jcc("be", ".Lms_dg0"),
		xorRr(8, 8),
		movRr(5, 15),
		subRi(5, 1),
		movMr(4, 24, 12),
		movRr(0, 14),
		addRi(0, 8),
		movMr(4, 32, 0),
		label(".Lms_tri"),
		movRm(6, 4, 24),
	)
	a2 := xaAsm(
		xaAeadLdq(a1, 2, 6, 0),
		addRi(6, 8),
		movMr(4, 24, 6),
		movRm(7, 4, 32),
		movRr(1, 5),
		xorRr(10, 10),
	)
	a3 := xaModexpMaddLoop(a2, ".Lms_t8", ".Lms_t4", ".Lms_t1c", ".Lms_t1", ".Lms_td")
	a4 := xaAsm(
		xaAeadStq(a3, 7, 0, 10),
		movRm(0, 4, 32),
		addRi(0, 16),
		movMr(4, 32, 0),
		subRi(5, 1),
		jcc("ne", ".Lms_tri"),
		label(".Lms_dg0"),
		movRr(6, 12),
		movRr(7, 14),
		movRr(1, 15),
		xorRr(10, 10),
		xorRr(11, 11),
		label(".Lms_dg"),
	)
	a5 := xaAeadLdq(xaAeadLdq(xaAeadMulx(xaAeadLdq(a4, 2, 6, 0), 9, 0, 2), 8, 7, 0), 5, 7, 8)
	a6 := xaAsm(
		a5,
		addRr(8, 8),
		adcRr(5, 5),
		sbbRr(2, 2),
		negR(2),
		orRr(8, 10),
		movRr(10, 2),
		addRr(11, 11),
		adcRr(8, 0),
		adcRr(5, 9),
		sbbRr(11, 11),
	)
	a7 := xaAsm(
		xaAeadStq(xaAeadStq(a6, 7, 0, 8), 7, 8, 5),
		addRi(6, 8),
		addRi(7, 16),
		subRi(1, 1),
		jcc("ne", ".Lms_dg"),
	)
	a8 := xaAsm(
		xaModexpSosReduce(a7, ".Lms_"),
		movRm(12, 4, 0),
		movRm(0, 4, 16),
		subRi(0, 1),
		movMr(4, 16, 0),
		jcc("ne", ".Lms_cnt"),
	)
	return xaModexpLeafExit(a8, 40)
}

// Emit `rt_mont_gather_hw(rdi = dst, rsi = tbl, rdx = idx, rcx = nlimbs) -> 1`:
// Constant-time AVX2 linear masked gather over all 16 table entries (`idx` secret, `vzeroall` + GPR scrub).
// local
func xaRtMontGatherHwOnto(acc any) any {
	a0 := xaAsm(
		xaAeadVzeroall(xaAsm(acc, label("rt_mont_gather_hw"), push(3))),
		shlRi(1, 3),
		movRr(8, 7),
		movRr(9, 1),
		xorRr(0, 0),
		label(".Lmg_z"),
	)
	a1 := xaAsm(
		xaAeadStq(a0, 8, 0, 0),
		addRi(8, 8),
		subRi(9, 8),
		jcc("ne", ".Lmg_z"),
		xorRr(8, 8),
		label(".Lmg_out"),
		movRr(10, 8),
		xorRr(10, 2),
		movRr(11, 10),
		negR(11),
		orRr(10, 11),
		sarRi(10, 63),
		notR(10),
	)
	a2 := xaAsm(
		xaAeadVx(xaEccVmovq(a1, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1),
		movRr(0, 7),
		movRr(9, 1),
		cmpRi(9, 32),
		jcc("b", ".Lmg_1c"),
		label(".Lmg_4"),
	)
	a3 := xaAeadYst(
		xaAeadVpor(xaAeadVxm(xaAeadYld(a2, 0, 0, 0), 1, 1, 1, 3, 219, 1, 6, 0, -1), 0, 0, 1),
		0,
		0,
		0,
	)
	a4 := xaAsm(
		a3,
		addRi(0, 32),
		addRi(6, 32),
		subRi(9, 32),
		cmpRi(9, 32),
		jcc("ae", ".Lmg_4"),
		label(".Lmg_1c"),
		cmpRi(9, 0),
		jcc("e", ".Lmg_nx"),
		label(".Lmg_1"),
	)
	a5 := xaAeadStq(
		xaAsm(xaAeadLdq(xaAeadLdq(a4, 11, 6, 0), 3, 0, 0), andRr(11, 10), orRr(3, 11)),
		0,
		0,
		3,
	)
	a6 := xaAsm(
		a5,
		addRi(0, 8),
		addRi(6, 8),
		subRi(9, 8),
		jcc("ne", ".Lmg_1"),
		label(".Lmg_nx"),
		addRi(8, 1),
		cmpRi(8, 16),
		jcc("b", ".Lmg_out"),
	)
	return xaAsm(
		xaAeadVzeroall(a6),
		pop(3),
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(6, 6),
		xorRr(7, 7),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		movRi(0, 1),
		ret(),
	)
}

// Emit `rt_mont_rmodn_hw(rdi = dst, rsi = mod, rdx = tmp, rcx = nlimbs) -> 1`:
// Constant-time computation of `R mod N = 2^(64*nlimbs) mod N` via `64*nlimbs` fused x86-64 modular doublings.
// local
func xaRtMontRmodnHwOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_mont_rmodn_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		movRr(12, 7),
		movRr(13, 6),
		movRr(14, 2),
		movRr(15, 1),
		xorRr(0, 0),
		movRr(7, 12),
		movRr(1, 15),
		label(".Lmr_z"),
	)
	a1 := xaAsm(xaAeadStq(a0, 7, 0, 0), addRi(7, 8), subRi(1, 1), jcc("ne", ".Lmr_z"), movRi(0, 1))
	a2 := xaAsm(
		xaAeadStq(a1, 12, 0, 0),
		movRr(5, 15),
		shlRi(5, 6),
		label(".Lmr_bit"),
		movRr(7, 12),
		movRr(6, 13),
		movRr(3, 14),
		movRr(1, 15),
		xorRr(8, 8),
		xorRr(9, 9),
		label(".Lmr_p1"),
	)
	a3 := xaAsm(
		xaAeadLdq(a2, 0, 7, 0),
		movRr(10, 0),
		shlRi(10, 1),
		orRr(10, 8),
		shrRi(0, 63),
		movRr(8, 0),
	)
	a4 := xaAeadStq(
		xaAsm(xaModexpSbbqM(xaAsm(xaAeadStq(a3, 7, 0, 10), addRr(9, 9)), 10, 6, 0), sbbRr(9, 9)),
		3,
		0,
		10,
	)
	a5 := xaAsm(
		a4,
		addRi(7, 8),
		addRi(6, 8),
		addRi(3, 8),
		subRi(1, 1),
		jcc("ne", ".Lmr_p1"),
		movRr(0, 8),
		addRr(9, 9),
	)
	a6 := xaAsm(
		xaEccGrp1I8(a5, 3, 0, 0),
		sbbRr(9, 9),
		movRr(7, 12),
		movRr(3, 14),
		movRr(1, 15),
		label(".Lmr_p2"),
	)
	a7 := xaAsm(xaAeadLdq(xaAeadLdq(a6, 0, 3, 0), 2, 7, 0), xorRr(2, 0), andRr(2, 9), xorRr(0, 2))
	a8 := xaAsm(
		xaAeadStq(a7, 7, 0, 0),
		addRi(7, 8),
		addRi(3, 8),
		subRi(1, 1),
		jcc("ne", ".Lmr_p2"),
		subRi(5, 1),
		jcc("ne", ".Lmr_bit"),
	)
	return xaAsm(
		a8,
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(5),
		pop(3),
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(6, 6),
		xorRr(7, 7),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		movRi(0, 1),
		ret(),
	)
}

// Emit `rt_modexp_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_MOD=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
// and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
// local
func xaRtModexpProbeOnto(acc any) any {
	return xaRtEnvCpuidProbeOnto(
		acc,
		"rt_modexp_hw_probe",
		".Lmep_",
		[]any{1162431553, 1330536270, 1599555679, 1027886925},
		524576,
		1,
		3,
		0,
		0,
	)
}

// True when `bytes-modexp-ct` is present in the shaken runtime routine set `rt-names`.
func xaRtModexpNeededP(rtNames any) any {
	return (!(xaSbHasP("rt_w1d_modexp_hw_flags", rtNames) == nil))
}

// Emit the modexp CPUID probe, BMI2+ADX SOS multiply/squaring leaves, R mod N leaf, and AVX2 constant-time gather leaf.
func xaRtModexpX64Ir() any {
	return reverse(xaRtMontRmodnHwOnto(xaRtMontGatherHwOnto(xaRtMontSqrHwOnto(xaRtMontMulHwOnto(xaRtModexpProbeOnto(nil))))))
}

