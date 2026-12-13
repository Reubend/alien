// [Alien pure view (go) | 342 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// local
func xaSimdBytesLoop(bs any, acc any) any {
	if (bs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xaSimdBytesLoop(alTail(bs), alCons(bytesByte(alHead(bs)), acc))
	}
}

// local
func xaSimdEmit(acc any, bs any) any {
	return xaAsm(acc, ascii(xaSimdBytesLoop(bs, nil)))
}

// local
func xaSimdLeLoop(v any, n any, acc any) any {
	if (n == 0) {
		return reverse(acc)
	} else {
		return xaSimdLeLoop(alShr(v, 8), (n - 1), alCons((v & 255), acc))
	}
}

// local
func xaSimdLe(v any, n any) any {
	return xaSimdLeLoop(v, n, nil)
}

// local
func xaSimdModrm(reg any, rm any) any {
	return (192 + (alMod(reg, 8) * 8) + alMod(rm, 8))
}

// local
func xaSimdMemopn(reg any, base any, disp any, sc any) any {
	r := alMod(reg, 8)
	b := alMod(base, 8)
	sib := func() any { if (b == 4) { return []any{36} }; return nil }()
	sd := alDiv(disp, sc)
	if ((disp == 0) && (!(b == 5))) {
		return alCons(((r * 8) + b), sib)
	} else if (((sd * sc) == disp) && (sd >= -128) && (sd <= 127)) {
		return alCons((64 + (r * 8) + b), append(sib, []any{(sd & 255)}))
	} else {
		return alCons((128 + (r * 8) + b), append(sib, xaSimdLe(disp, 4)))
	}
}

// local
func xaSimdMemop(reg any, base any, disp any) any {
	return xaSimdMemopn(reg, base, disp, 1)
}

// local
func xaSimdRex(reg any, rm any) any {
	return (64 + func() any { if (reg >= 8) { return 4 }; return 0 }() + func() any { if (rm >= 8) { return 1 }; return 0 }())
}

// local
func xaSimdGm(acc any, opcs any, reg any, base any, disp any, tail any) any {
	rx := (72 + func() any { if (reg >= 8) { return 4 }; return 0 }() + func() any { if (base >= 8) { return 1 }; return 0 }())
	return xaSimdEmit(acc, alCons(rx, append(opcs, append(xaSimdMemop(reg, base, disp), tail))))
}

// local
func xaSimdLdq(acc any, r any, base any, disp any) any {
	return xaSimdGm(acc, []any{139}, r, base, disp, nil)
}

// local
func xaSimdStq(acc any, base any, disp any, r any) any {
	return xaSimdGm(acc, []any{137}, r, base, disp, nil)
}

// local
func xaSimdAddqM(acc any, r any, base any, disp any) any {
	return xaSimdGm(acc, []any{3}, r, base, disp, nil)
}

// local
func xaSimdAdcqM(acc any, r any, base any, disp any) any {
	return xaSimdGm(acc, []any{19}, r, base, disp, nil)
}

// local
func xaSimdXorqM(acc any, r any, base any, disp any) any {
	return xaSimdGm(acc, []any{51}, r, base, disp, nil)
}

// local
func xaSimdImulqM(acc any, r any, base any, disp any) any {
	return xaSimdGm(acc, []any{15, 175}, r, base, disp, nil)
}

// local
func xaSimdAdcRi8(acc any, r any, imm any) any {
	return xaSimdEmit(
		acc,
		[]any{
			(72 + func() any { if (r >= 8) { return 1 }; return 0 }()),
			131,
			(208 + alMod(r, 8)),
			(imm & 255),
		},
	)
}

// local
func xaSimdStoreU32s(acc any, tmp any, off any, ws any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaSimdStoreU32s(
			xaAsm(acc, movRi(tmp, alHead(ws)), movMr32(4, off, tmp)),
			tmp,
			(off + 4),
			alTail(ws),
		)
	}
}

// EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm).
// local
func xaSimdEvp(ll any, pp any, mm any, w any, v any, reg any, rm any, mem any) any {
	return []any{
		98,
		(func() any { if ((reg & 8) == 0) { return 128 }; return 0 }() + func() any { if (alTruthy(mem) || (rm < 16)) { return 64 }; return 0 }() + func() any { if ((rm & 8) == 0) { return 32 }; return 0 }() + func() any { if (reg < 16) { return 16 }; return 0 }() + mm),
		((w * 128) + ((15 - (v & 15)) * 8) + 4 + pp),
		((ll * 32) + func() any { if (v < 16) { return 8 }; return 0 }()),
	}
}

// local
func xaSimdEv(acc any, ll any, pp any, mm any, w any, v any, opc any, reg any, rm any, imm any) any {
	return xaSimdEmit(
		acc,
		append(
			xaSimdEvp(ll, pp, mm, w, v, reg, rm, nil),
			alCons(opc, alCons(xaSimdModrm(reg, rm), func() any { if (imm < 0) { return nil }; return []any{imm} }())),
		),
	)
}

// local
func xaSimdEvm(acc any, ll any, pp any, mm any, w any, v any, opc any, reg any, base any, disp any, n any, imm any) any {
	return xaSimdEmit(
		acc,
		append(
			xaSimdEvp(ll, pp, mm, w, v, reg, base, true),
			alCons(opc, append(
				xaSimdMemopn(reg, base, disp, n),
				func() any { if (imm < 0) { return nil }; return []any{imm} }(),
			)),
		),
	)
}

// ZMM (512-bit) EVEX helpers.
// local
func xaSimdZ3(acc any, mm any, w any, opc any, dst any, a any, b any, imm any) any {
	return xaSimdEv(acc, 2, 1, mm, w, a, opc, dst, b, imm)
}

// local
func xaSimdZld(acc any, z any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 2, 1, 1, 0, 111, z, base, disp, 64, -1)
}

// local
func xaSimdZst(acc any, base any, disp any, z any) any {
	return xaSimdEvm(acc, 2, 2, 1, 1, 0, 127, z, base, disp, 64, -1)
}

// local
func xaSimdZxor(acc any, dst any, a any, b any) any {
	return xaSimdZ3(acc, 1, 0, 239, dst, a, b, -1)
}

// local
func xaSimdZxorm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 1, 0, a, 239, dst, base, disp, 64, -1)
}

// local
func xaSimdZaddd(acc any, dst any, a any, b any) any {
	return xaSimdZ3(acc, 1, 0, 254, dst, a, b, -1)
}

// local
func xaSimdZadddm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 1, 0, a, 254, dst, base, disp, 64, -1)
}

// local
func xaSimdZprold(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 2, 1, 1, 0, dst, 114, 1, src, imm)
}

// local
func xaSimdZpshufd(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 2, 1, 1, 0, 0, 112, dst, src, imm)
}

// local
func xaSimdZshuf64(acc any, dst any, a any, b any, imm any) any {
	return xaSimdZ3(acc, 3, 1, 67, dst, a, b, imm)
}

// local
func xaSimdZpunpckldq(acc any, dst any, a any, b any) any {
	return xaSimdZ3(acc, 1, 0, 98, dst, a, b, -1)
}

// local
func xaSimdZpunpckhdq(acc any, dst any, a any, b any) any {
	return xaSimdZ3(acc, 1, 0, 106, dst, a, b, -1)
}

// local
func xaSimdZbcast(acc any, z any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 2, 0, 0, 90, z, base, disp, 16, -1)
}

// local
func xaSimdZbcastd(acc any, z any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 2, 0, 0, 88, z, base, disp, 4, -1)
}

// local
func xaSimdZbcastq(acc any, z any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 2, 1, 0, 89, z, base, disp, 8, -1)
}

// local
func xaSimdZbcastqr(acc any, z any, x any) any {
	return xaSimdEv(acc, 2, 1, 2, 1, 0, 89, z, x, -1)
}

// local
func xaSimdVmovqRx(acc any, gpr any, x any) any {
	return xaSimdEv(acc, 0, 1, 1, 1, 0, 126, x, gpr, -1)
}

// local
func xaSimdVmovqXr(acc any, x any, gpr any) any {
	return xaSimdEv(acc, 0, 1, 1, 1, 0, 110, x, gpr, -1)
}

// local
func xaSimdVmovq64(acc any, ll any, dst any, src any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, 0, 111, dst, src, -1)
}

// local
func xaSimdVpxorq(acc any, ll any, dst any, a any, b any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, a, 239, dst, b, -1)
}

// local
func xaSimdPmadd52l(acc any, ll any, dst any, a any, b any) any {
	return xaSimdEv(acc, ll, 1, 2, 1, a, 180, dst, b, -1)
}

// local
func xaSimdPmadd52h(acc any, ll any, dst any, a any, b any) any {
	return xaSimdEv(acc, ll, 1, 2, 1, a, 181, dst, b, -1)
}

// local
func xaSimdZpmadd52lm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 2, 1, a, 180, dst, base, disp, 64, -1)
}

// local
func xaSimdZpmadd52hm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 2, 1, a, 181, dst, base, disp, 64, -1)
}

// local
func xaSimdZclmul(acc any, dst any, a any, b any, imm any) any {
	return xaSimdZ3(acc, 3, 0, 68, dst, a, b, imm)
}

// local
func xaSimdZtern(acc any, dst any, a any, b any, imm any) any {
	return xaSimdZ3(acc, 3, 1, 37, dst, a, b, imm)
}

// local
func xaSimdZslldq(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 2, 1, 1, 0, dst, 115, 7, src, imm)
}

// local
func xaSimdZsrldq(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 2, 1, 1, 0, dst, 115, 3, src, imm)
}

// local
func xaSimdXxor(acc any, dst any, a any, b any) any {
	return xaSimdEv(acc, 0, 1, 1, 0, a, 239, dst, b, -1)
}

// local
func xaSimdZaesenc(acc any, dst any, a any, b any, last any) any {
	return xaSimdZ3(
		acc,
		2,
		0,
		func() any { if alTruthy(last) { return 221 }; return 220 }(),
		dst,
		a,
		b,
		-1,
	)
}

// local
func xaSimdP5Unpckl(acc any, dst any, a any, b any) any {
	return xaSimdEv(acc, 2, 1, 1, 1, a, 108, dst, b, -1)
}

// local
func xaSimdP5Unpckh(acc any, dst any, a any, b any) any {
	return xaSimdEv(acc, 2, 1, 1, 1, a, 109, dst, b, -1)
}

// local
func xaSimdP5Mulq(acc any, ll any, dst any, a any, b any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, a, 244, dst, b, -1)
}

// local
func xaSimdP5Addq(acc any, ll any, dst any, a any, b any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, a, 212, dst, b, -1)
}

// local
func xaSimdP5Andq(acc any, ll any, dst any, a any, b any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, a, 219, dst, b, -1)
}

// local
func xaSimdP5Orq(acc any, ll any, dst any, a any, b any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, a, 235, dst, b, -1)
}

// local
func xaSimdP5Srlq(acc any, ll any, dst any, src any, imm any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, dst, 115, 2, src, imm)
}

// local
func xaSimdP5Sllq(acc any, ll any, dst any, src any, imm any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, dst, 115, 6, src, imm)
}

// local
func xaSimdXld64(acc any, x any, base any, disp any) any {
	return xaSimdEvm(acc, 0, 2, 1, 1, 0, 111, x, base, disp, 16, -1)
}

// local
func xaSimdXst64(acc any, base any, disp any, x any) any {
	return xaSimdEvm(acc, 0, 2, 1, 1, 0, 127, x, base, disp, 16, -1)
}

// YMM/XMM EVEX helpers (for 4-word AVX-512VL SHA-512 and 25-lane AVX-512VL Keccak-f[1600]).
// local
func xaSimdXldq(acc any, x any, base any, disp any) any {
	return xaSimdEvm(acc, 0, 2, 1, 1, 0, 126, x, base, disp, 8, -1)
}

// local
func xaSimdXstq(acc any, base any, disp any, x any) any {
	return xaSimdEvm(acc, 0, 1, 1, 1, 0, 214, x, base, disp, 8, -1)
}

// local
func xaSimdXmov64(acc any, dst any, src any) any {
	return xaSimdEv(acc, 0, 1, 1, 1, 0, 111, dst, src, -1)
}

// local
func xaSimdXxorq(acc any, dst any, a any, b any) any {
	return xaSimdEv(acc, 0, 1, 1, 1, a, 239, dst, b, -1)
}

// local
func xaSimdXprolq(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 0, 1, 1, 1, dst, 114, 1, src, imm)
}

// local
func xaSimdYld64(acc any, y any, base any, disp any) any {
	return xaSimdEvm(acc, 1, 2, 1, 1, 0, 111, y, base, disp, 32, -1)
}

// local
func xaSimdYst64(acc any, base any, disp any, y any) any {
	return xaSimdEvm(acc, 1, 2, 1, 1, 0, 127, y, base, disp, 32, -1)
}

// local
func xaSimdYpshufb(acc any, dst any, a any, b any) any {
	return xaSimdEv(acc, 1, 1, 2, 0, a, 0, dst, b, -1)
}

// local
func xaSimdYpaddq(acc any, dst any, a any, b any) any {
	return xaSimdEv(acc, 1, 1, 1, 1, a, 212, dst, b, -1)
}

// local
func xaSimdYpaddqm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdEvm(acc, 1, 1, 1, 1, a, 212, dst, base, disp, 32, -1)
}

// local
func xaSimdXpaddq(acc any, dst any, a any, b any) any {
	return xaSimdEv(acc, 0, 1, 1, 1, a, 212, dst, b, -1)
}

// local
func xaSimdYprorq(acc any, ll any, dst any, src any, imm any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, dst, 114, 0, src, imm)
}

// local
func xaSimdYsrlq(acc any, ll any, dst any, src any, imm any) any {
	return xaSimdEv(acc, ll, 1, 1, 1, dst, 115, 2, src, imm)
}

// local
func xaSimdYtern(acc any, ll any, dst any, a any, b any, imm any) any {
	return xaSimdEv(acc, ll, 1, 3, 1, a, 37, dst, b, imm)
}

// local
func xaSimdYalignq(acc any, dst any, a any, b any, imm any) any {
	return xaSimdEv(acc, 1, 1, 3, 1, a, 3, dst, b, imm)
}

// local
func xaSimdYext128(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 1, 1, 3, 1, 0, 57, src, dst, imm)
}

// local
func xaSimdYext32x4(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 1, 1, 3, 0, 0, 57, src, dst, imm)
}

// local
func xaSimdYins128(acc any, dst any, a any, b any, imm any) any {
	return xaSimdEv(acc, 1, 1, 3, 1, a, 56, dst, b, imm)
}

// Legacy SSE AES-NI / PCLMULQDQ / BMI1 / BMI2 helpers.
// local
func xaSimdSse2(acc any, opc2 any, dst any, src any) any {
	rx := xaSimdRex(dst, src)
	return xaSimdEmit(
		acc,
		append(
			func() any { if (rx == 64) { return []any{102, 15} }; return []any{102, rx, 15} }(),
			[]any{opc2, xaSimdModrm(dst, src)},
		),
	)
}

// local
func xaSimdSse38(acc any, opc3 any, dst any, src any) any {
	rx := xaSimdRex(dst, src)
	return xaSimdEmit(
		acc,
		append(
			func() any { if (rx == 64) { return []any{102, 15, 56} }; return []any{102, rx, 15, 56} }(),
			[]any{opc3, xaSimdModrm(dst, src)},
		),
	)
}

// local
func xaSimdSse3a(acc any, opc3 any, dst any, src any, imm any) any {
	rx := xaSimdRex(dst, src)
	return xaSimdEmit(
		acc,
		append(
			func() any { if (rx == 64) { return []any{102, 15, 58} }; return []any{102, rx, 15, 58} }(),
			[]any{opc3, xaSimdModrm(dst, src), imm},
		),
	)
}

// local
func xaSimdAesenc(acc any, dst any, src any) any {
	return xaSimdSse38(acc, 220, dst, src)
}

// local
func xaSimdAesenclast(acc any, dst any, src any) any {
	return xaSimdSse38(acc, 221, dst, src)
}

// local
func xaSimdAesimc(acc any, dst any, src any) any {
	return xaSimdSse38(acc, 219, dst, src)
}

// local
func xaSimdAesdec(acc any, dst any, src any) any {
	return xaSimdSse38(acc, 222, dst, src)
}

// local
func xaSimdAesdeclast(acc any, dst any, src any) any {
	return xaSimdSse38(acc, 223, dst, src)
}

// local
func xaSimdAeskeygen(acc any, dst any, src any, imm any) any {
	return xaSimdSse3a(acc, 223, dst, src, imm)
}

// local
func xaSimdPclmul(acc any, dst any, src any, imm any) any {
	return xaSimdSse3a(acc, 68, dst, src, imm)
}

// local
func xaSimdPslldq(acc any, dst any, imm any) any {
	rx := xaSimdRex(0, dst)
	return xaSimdEmit(
		acc,
		append(
			func() any { if (rx == 64) { return []any{102, 15} }; return []any{102, rx, 15} }(),
			[]any{115, xaSimdModrm(7, dst), imm},
		),
	)
}

// local
func xaSimdPand(acc any, dst any, src any) any {
	return xaSimdSse2(acc, 219, dst, src)
}

// local
func xaSimdPor(acc any, dst any, src any) any {
	return xaSimdSse2(acc, 235, dst, src)
}

// local
func xaSimdPunpcklqdq(acc any, dst any, src any) any {
	return xaSimdSse2(acc, 108, dst, src)
}

// local
func xaSimdPaddd(acc any, dst any, src any) any {
	return xaSimdSse2(acc, 254, dst, src)
}

// local
func xaSimdRorx(acc any, dst any, src any, imm any) any {
	return xaSimdEmit(
		acc,
		[]any{
			196,
			(func() any { if (dst >= 8) { return 0 }; return 128 }() + 64 + func() any { if (src >= 8) { return 0 }; return 32 }() + 3),
			251,
			240,
			xaSimdModrm(dst, src),
			imm,
		},
	)
}

// local
func xaSimdAndn(acc any, dst any, a any, b any) any {
	return xaSimdEmit(
		acc,
		[]any{
			196,
			(func() any { if (dst >= 8) { return 0 }; return 128 }() + 64 + func() any { if (b >= 8) { return 0 }; return 32 }() + 2),
			(128 + ((15 - a) * 8)),
			242,
			xaSimdModrm(dst, b),
		},
	)
}

// local
func xaSimdMulx(acc any, hi any, lo any, src any) any {
	return xaSimdEmit(
		acc,
		[]any{
			196,
			(func() any { if (hi >= 8) { return 0 }; return 128 }() + 64 + func() any { if (src >= 8) { return 0 }; return 32 }() + 2),
			(128 + ((15 - lo) * 8) + 3),
			246,
			xaSimdModrm(hi, src),
		},
	)
}

// local
func xaSimdMulxM(acc any, hi any, lo any, base any, disp any) any {
	return xaSimdEmit(
		acc,
		alCons(196, alCons((func() any { if (hi >= 8) { return 0 }; return 128 }() + 64 + func() any { if (base >= 8) { return 0 }; return 32 }() + 2), alCons((128 + ((15 - lo) * 8) + 3), alCons(246, xaSimdMemop(hi, base, disp))))),
	)
}

// local
func xaSimdVzeroall(acc any) any {
	return xaSimdEmit(acc, []any{197, 252, 119})
}

// local
func xaSimdVzeroupper(acc any) any {
	return xaSimdEmit(acc, []any{197, 248, 119})
}

// local
func xaSimdZeroHiZmms(acc any, i any, end any) any {
	if (i > end) {
		return acc
	} else {
		return xaSimdZeroHiZmms(xaSimdZxor(acc, i, i, i), (i + 1), end)
	}
}

// local
func xaSimdWipe64(acc any, off any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaSimdWipe64(xaSimdZst(acc, 4, off, 0), (off + 64), (n - 1))
	}
}

// local
func xaSimdWipe16(acc any, off any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaSimdWipe16(xaAsm(acc, movdquMx(4, off, 1)), (off + 16), (n - 1))
	}
}

// local
func xaSimdZeroXmms(acc any, i any) any {
	if (i > 15) {
		return acc
	} else {
		return xaSimdZeroXmms(xaAsm(acc, pxorXx(i, i)), (i + 1))
	}
}

// Accumulate 5-term Poly1305 dot product into `dst` (clobbers 29).
// local
func xaSimdP5Dot(acc any, ll any, dst any, b0 any, b1 any, b2 any, b3 any, b4 any) any {
	a0 := xaSimdP5Mulq(acc, ll, dst, 0, b0)
	a1 := xaSimdP5Addq(xaSimdP5Mulq(a0, ll, 29, 1, b1), ll, dst, dst, 29)
	a2 := xaSimdP5Addq(xaSimdP5Mulq(a1, ll, 29, 2, b2), ll, dst, dst, 29)
	a3 := xaSimdP5Addq(xaSimdP5Mulq(a2, ll, 29, 3, b3), ll, dst, dst, 29)
	return xaSimdP5Addq(xaSimdP5Mulq(a3, ll, 29, 4, b4), ll, dst, dst, 29)
}

// Multiply 5-limb radix-2^26 H (regs 0..4) by R (regs 5..9) and S=5*R[1..4] (regs 10..13), mask 0x3FFFFFF in 14.
// Works identically at ll=0 (scalar XMM r^k setup) and ll=2 (8-way ZMM bulk). Clobbers 24..29.
// local
func xaSimdP5Mul(acc any, ll any) any {
	a0 := xaSimdP5Dot(acc, ll, 24, 5, 13, 12, 11, 10)
	a1 := xaSimdP5Dot(a0, ll, 25, 6, 5, 13, 12, 11)
	a2 := xaSimdP5Dot(a1, ll, 26, 7, 6, 5, 13, 12)
	a3 := xaSimdP5Dot(a2, ll, 27, 8, 7, 6, 5, 13)
	a4 := xaSimdP5Dot(a3, ll, 28, 9, 8, 7, 6, 5)
	a5 := xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a4, ll, 29, 24, 26), ll, 0, 24, 14), ll, 25, 25, 29)
	a6 := xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a5, ll, 29, 25, 26), ll, 1, 25, 14), ll, 26, 26, 29)
	a7 := xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a6, ll, 29, 26, 26), ll, 2, 26, 14), ll, 27, 27, 29)
	a8 := xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a7, ll, 29, 27, 26), ll, 3, 27, 14), ll, 28, 28, 29)
	a9 := xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a8, ll, 29, 28, 26), ll, 4, 28, 14), ll, 0, 0, 29)
	a10 := xaSimdP5Addq(xaSimdP5Sllq(a9, ll, 29, 29, 2), ll, 0, 0, 29)
	return xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a10, ll, 29, 0, 26), ll, 0, 0, 14), ll, 1, 1, 29)
}

// Unpack 8 x 16-byte ciphertext blocks at [rcx + 0..127] (advancing rcx += 128) in lane order (0,4,1,5,2,6,3,7)
// and add them (+2^128 pad bit in zmm15) into ZMM limbs 0..4 (clobbers 24, 25, 29, 30).
// local
func xaSimdP5Addchunk(acc any) any {
	a0 := xaSimdP5Unpckh(
		xaSimdP5Unpckl(xaSimdZld(xaSimdZld(acc, 24, 1, 0), 25, 1, 64), 29, 24, 25),
		30,
		24,
		25,
	)
	a1 := xaSimdP5Addq(xaSimdP5Andq(a0, 2, 24, 29, 14), 2, 0, 0, 24)
	a2 := xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a1, 2, 24, 29, 26), 2, 24, 24, 14), 2, 1, 1, 24)
	a3 := xaSimdP5Addq(
		xaSimdP5Andq(
			xaSimdP5Orq(xaSimdP5Sllq(xaSimdP5Srlq(a2, 2, 24, 29, 52), 2, 25, 30, 12), 2, 24, 24, 25),
			2,
			24,
			24,
			14,
		),
		2,
		2,
		2,
		24,
	)
	a4 := xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a3, 2, 24, 30, 14), 2, 24, 24, 14), 2, 3, 3, 24)
	a5 := xaSimdP5Addq(xaSimdP5Orq(xaSimdP5Srlq(a4, 2, 24, 30, 40), 2, 24, 24, 15), 2, 4, 4, 24)
	return xaAsm(a5, addRi(1, 128))
}

// Store low 64 bits of xmm(li) (li=0..4) into lane `ln` of R_comb ([rsp+1536+64*li+8*ln]) and 5x into S_comb (li>=1).
// local
func xaSimdP5Stlane(acc any, li any, ln any) any {
	if (li > 4) {
		return acc
	} else {
		a0 := xaAsm(
			xaSimdXst64(acc, 4, 2720, li),
			movRm(0, 4, 2720),
			movMr(4, (1536 + (64 * li) + (8 * ln)), 0),
		)
		a1 := func() any {
			if (li > 0) {
				return xaAsm(
					a0,
					movRr(8, 0),
					shlRi(8, 2),
					addRr(8, 0),
					movMr(4, (1856 + (64 * (li - 1)) + (8 * ln)), 8),
				)
			} else {
				return a0
			}
		}()
		return xaSimdP5Stlane(a1, (li + 1), ln)
	}
}

// Precompute r^1..r^8 into R_comb/S_comb (lanes 7,5,3,1,6,4,2,0 for k=1..8) and broadcast r^8 into R8/S8.
// local
func xaSimdP5Pows(acc any, lanes any) any {
	ln := alHead(lanes)
	a0 := xaSimdP5Stlane(acc, 0, ln)
	if (alTail(lanes) == nil) {
		b0 := xaSimdP5BcastR8(a0, 0)
		b1 := xaSimdP5BcastS8(b0, 1)
		return b1
	} else {
		return xaSimdP5Pows(xaSimdP5Mul(a0, 0), alTail(lanes))
	}
}

// local
func xaSimdP5BcastR8(acc any, li any) any {
	if (li > 4) {
		return acc
	} else {
		a0 := xaAsm(xaSimdXst64(acc, 4, 2720, li), movRm(0, 4, 2720), movMr(4, 2728, 0))
		a1 := xaSimdZst(xaSimdZbcast(a0, 24, 4, 2720), 4, (2112 + (64 * li)), 24)
		return xaSimdP5BcastR8(a1, (li + 1))
	}
}

// local
func xaSimdP5BcastS8(acc any, li any) any {
	if (li > 4) {
		return acc
	} else {
		a0 := xaAsm(
			xaSimdXst64(acc, 4, 2720, li),
			movRm(0, 4, 2720),
			movRr(8, 0),
			shlRi(8, 2),
			addRr(8, 0),
			movMr(4, 2720, 8),
			movMr(4, 2728, 8),
		)
		a1 := xaSimdZst(xaSimdZbcast(a0, 24, 4, 2720), 4, (2432 + (64 * (li - 1))), 24)
		return xaSimdP5BcastS8(a1, (li + 1))
	}
}

// Initialize 8-way Poly1305 tables (R_comb, S_comb, R8, S8) + constants M26/PAD24, unpack scalar h_aad into H lane 0.
// local
func xaSimdP5Init(acc any) any {
	a0 := xaSimdXld64(
		xaAsm(
			acc,
			movRi(10, 67108863),
			movRr(0, 11),
			andRr(0, 10),
			movMr(4, 1168, 0),
			movRr(0, 11),
			shrRi(0, 26),
			andRr(0, 10),
			movMr(4, 1176, 0),
			movRm(8, 4, 1064),
			movRr(0, 11),
			shrRi(0, 52),
			movRr(9, 8),
			shlRi(9, 12),
			orRr(0, 9),
			andRr(0, 10),
			movMr(4, 1184, 0),
			movRr(0, 8),
			shrRi(0, 14),
			andRr(0, 10),
			movMr(4, 1192, 0),
			movRr(0, 8),
			shrRi(0, 40),
			movMr(4, 1200, 0),
			movMr(4, 2688, 10),
			movMr(4, 2696, 10),
			movRi(0, 16777216),
			movMr(4, 2704, 0),
			movMr(4, 2712, 0),
		),
		14,
		4,
		2688,
	)
	a1 := xaSimdP5LdR1(a0, 0)
	a2 := xaSimdP5Pows(a1, []any{7, 5, 3, 1, 6, 4, 2, 0})
	a3 := xaSimdWipe64(xaSimdZxor(a2, 0, 0, 0), 1216, 5)
	a4 := xaAsm(
		a3,
		movRi(10, 67108863),
		movRr(0, 14),
		andRr(0, 10),
		movMr(4, 1216, 0),
		movRr(0, 14),
		shrRi(0, 26),
		andRr(0, 10),
		movMr(4, 1280, 0),
		movRr(0, 14),
		shrRi(0, 52),
		movRr(9, 3),
		shlRi(9, 12),
		orRr(0, 9),
		andRr(0, 10),
		movMr(4, 1344, 0),
		movRr(0, 3),
		shrRi(0, 14),
		andRr(0, 10),
		movMr(4, 1408, 0),
		movRr(0, 3),
		shrRi(0, 40),
		movRr(9, 5),
		shlRi(9, 24),
		orRr(0, 9),
		movMr(4, 1472, 0),
	)
	return a4
}

// local
func xaSimdP5LdR1(acc any, li any) any {
	if (li > 4) {
		return acc
	} else {
		a0 := xaSimdXld64(
			xaSimdXld64(
				xaAsm(acc, movRm(0, 4, (1168 + (8 * li))), movMr(4, 2720, 0), xorRr(8, 8), movMr(4, 2728, 8)),
				li,
				4,
				2720,
			),
			(li + 5),
			4,
			2720,
		)
		a1 := func() any { if (li > 0) { return xaSimdP5Addq(xaSimdP5Sllq(a0, 0, (li + 9), li, 2), 0, (li + 9), (li + 9), li) }; return a0 }()
		return xaSimdP5LdR1(a1, (li + 1))
	}
}

// Load ZMM Poly1305 state (H in 0..4, R in 5..9, S in 10..13, M26 in 14, PAD24 in 15) from stack offsets `roff`/`soff`.
// local
func xaSimdP5LoadState(acc any, roff any, soff any) any {
	a0 := xaSimdZld(
		xaSimdZld(xaSimdZld(xaSimdZld(xaSimdZld(acc, 0, 4, 1216), 1, 4, 1280), 2, 4, 1344), 3, 4, 1408),
		4,
		4,
		1472,
	)
	a1 := xaSimdZld(
		xaSimdZld(
			xaSimdZld(xaSimdZld(xaSimdZld(a0, 5, 4, roff), 6, 4, (roff + 64)), 7, 4, (roff + 128)),
			8,
			4,
			(roff + 192),
		),
		9,
		4,
		(roff + 256),
	)
	a2 := xaSimdZld(
		xaSimdZld(xaSimdZld(xaSimdZld(a1, 10, 4, soff), 11, 4, (soff + 64)), 12, 4, (soff + 128)),
		13,
		4,
		(soff + 192),
	)
	return xaSimdZbcast(xaSimdZbcast(a2, 14, 4, 2688), 15, 4, 2704)
}

// local
func xaSimdP5StoreH(acc any) any {
	return xaSimdZst(
		xaSimdZst(xaSimdZst(xaSimdZst(xaSimdZst(acc, 4, 1216, 0), 4, 1280, 1), 4, 1344, 2), 4, 1408, 3),
		4,
		1472,
		4,
	)
}

// Run `cnt` iterations of `H = mul5(H, R8) + chunk` (each chunk = 128 B).
// local
func xaSimdP5Steps(acc any, cnt any) any {
	if (cnt == 0) {
		return acc
	} else {
		return xaSimdP5Steps(xaSimdP5Addchunk(xaSimdP5Mul(acc, 2)), (cnt - 1))
	}
}

// Horizontally sum all 8 qwords of zmm(li) (li=0..4) and store low 64 bits to [rsp + 1168 + 8*li] (uses 24).
// local
func xaSimdP5Hsum(acc any, li any) any {
	if (li > 4) {
		return acc
	} else {
		a0 := xaSimdP5Addq(xaSimdZshuf64(acc, 24, li, li, 238), 2, li, li, 24)
		a1 := xaSimdP5Addq(xaSimdZshuf64(a0, 24, li, li, 85), 2, li, li, 24)
		a2 := xaSimdP5Addq(xaSimdZpshufd(a1, 24, li, 78), 2, li, li, 24)
		a3 := xaAsm(xaSimdXst64(a2, 4, 2720, li), movRm(0, 4, 2720), movMr(4, (1168 + (8 * li)), 0))
		return xaSimdP5Hsum(a3, (li + 1))
	}
}

// Finalize 8-way ZMM Poly1305: multiply H by R_comb, horizontal sum, carry-propagate 5 limbs -> scalar (r14, rbx=3, rbp=5).
// local
func xaSimdP5Finish(acc any) any {
	a0 := xaSimdP5Hsum(xaSimdP5Mul(xaSimdP5LoadState(acc, 1536, 1856), 2), 0)
	return xaAsm(
		a0,
		movRm(8, 4, 1168),
		movRm(9, 4, 1176),
		movRm(10, 4, 1184),
		movRm(2, 4, 1192),
		movRm(0, 4, 1200),
		movRi(14, 67108863),
		movRr(3, 8),
		shrRi(3, 26),
		andRr(8, 14),
		addRr(9, 3),
		movRr(3, 9),
		shrRi(3, 26),
		andRr(9, 14),
		addRr(10, 3),
		movRr(3, 10),
		shrRi(3, 26),
		andRr(10, 14),
		addRr(2, 3),
		movRr(3, 2),
		shrRi(3, 26),
		andRr(2, 14),
		addRr(0, 3),
		movRr(3, 0),
		shrRi(3, 26),
		andRr(0, 14),
		addRr(8, 3),
		shlRi(3, 2),
		addRr(8, 3),
		movRr(3, 8),
		shrRi(3, 26),
		andRr(8, 14),
		addRr(9, 3),
		movRr(3, 9),
		shrRi(3, 26),
		andRr(9, 14),
		addRr(10, 3),
		movRr(3, 10),
		shrRi(3, 26),
		andRr(10, 14),
		addRr(2, 3),
		movRr(3, 2),
		shrRi(3, 26),
		andRr(2, 14),
		addRr(0, 3),
		movRr(14, 9),
		shlRi(14, 26),
		orRr(14, 8),
		movRr(3, 10),
		shlRi(3, 52),
		orRr(14, 3),
		movRr(3, 10),
		shrRi(3, 12),
		shlRi(2, 14),
		orRr(3, 2),
		movRr(5, 0),
		shlRi(5, 40),
		orRr(3, 5),
		movRr(5, 0),
		shrRi(5, 24),
	)
}

// local
func xaSimdPolyBlk(acc any, base any, disp any) any {
	a0 := xaSimdAdcRi8(xaSimdAdcqM(xaSimdAddqM(acc, 14, base, disp), 3, base, (disp + 8)), 5, 1)
	a1 := xaSimdMulxM(xaSimdMulx(xaAsm(a0, movRr(2, 14)), 8, 14, 11), 10, 9, 4, 1064)
	a2 := xaSimdMulxM(xaAsm(a1, movRr(2, 3)), 3, 0, 4, 1072)
	a3 := xaAsm(xaSimdMulx(xaAsm(a2, addRr(14, 0), adcRr(8, 3)), 3, 0, 11), addRr(9, 0), adcRr(10, 3))
	a4 := xaSimdAdcRi8(
		xaAsm(xaSimdImulqM(xaAsm(a3, movRr(3, 5)), 3, 4, 1072), addRr(9, 3), movRr(3, 8)),
		10,
		0,
	)
	return xaSimdAdcRi8(
		xaSimdAdcRi8(
			xaAsm(
				a4,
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

// local
func xaSimdPolyBuf(acc any, p any) any {
	a0 := xaAsm(acc, label(alCat(p, "_16")), cmpRi(6, 16), jcc("b", alCat(p, "_rem")))
	a1 := xaAsm(
		xaSimdPolyBlk(a0, 1, 0),
		addRi(1, 16),
		subRi(6, 16),
		jmp(alCat(p, "_16")),
		label(alCat(p, "_rem")),
		cmpRi(6, 0),
		jcc("e", alCat(p, "_done")),
		xorRr(0, 0),
	)
	a2 := xaAsm(
		xaSimdStq(xaSimdStq(a1, 4, 1024, 0), 4, 1032, 0),
		xorRr(7, 7),
		label(alCat(p, "_cp")),
		movzxRm8(0, 1, 0),
		movRr(8, 4),
		addRi(8, 1024),
		addRr(8, 7),
		movMr8(8, 0, 0),
		addRi(1, 1),
		addRi(7, 1),
		cmpRr(7, 6),
		jcc("b", alCat(p, "_cp")),
	)
	return xaAsm(xaSimdPolyBlk(a2, 4, 1024), label(alCat(p, "_done")))
}

// local
func xaSimdCc16Ad(acc any, rot any) any {
	a0 := xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(acc, 0, 0, 1), 4, 4, 5), 8, 8, 9), 12, 12, 13)
	a1 := xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a0, 3, 3, 0), 7, 7, 4), 11, 11, 8), 15, 15, 12)
	return xaSimdZprold(
		xaSimdZprold(xaSimdZprold(xaSimdZprold(a1, 3, 3, rot), 7, 7, rot), 11, 11, rot),
		15,
		15,
		rot,
	)
}

// local
func xaSimdCc16Cb(acc any, rot any) any {
	a0 := xaSimdZaddd(
		xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(acc, 2, 2, 3), 6, 6, 7), 10, 10, 11),
		14,
		14,
		15,
	)
	a1 := xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a0, 1, 1, 2), 5, 5, 6), 9, 9, 10), 13, 13, 14)
	return xaSimdZprold(
		xaSimdZprold(xaSimdZprold(xaSimdZprold(a1, 1, 1, rot), 5, 5, rot), 9, 9, rot),
		13,
		13,
		rot,
	)
}

// local
func xaSimdCc16Shuf(acc any, ib any, ic any, id any) any {
	a0 := xaSimdZpshufd(
		xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(acc, 1, 1, ib), 5, 5, ib), 9, 9, ib),
		13,
		13,
		ib,
	)
	a1 := xaSimdZpshufd(
		xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(a0, 2, 2, ic), 6, 6, ic), 10, 10, ic),
		14,
		14,
		ic,
	)
	return xaSimdZpshufd(
		xaSimdZpshufd(xaSimdZpshufd(xaSimdZpshufd(a1, 3, 3, id), 7, 7, id), 11, 11, id),
		15,
		15,
		id,
	)
}

// Pure 16-block ZMM ChaCha20 double round (full 4-IPC vector speed, zero scalar stalls).
// local
func xaSimdCc16Dround(acc any) any {
	a0 := xaSimdCc16Cb(xaSimdCc16Ad(acc, 16), 12)
	a1 := xaSimdCc16Cb(xaSimdCc16Ad(a0, 8), 7)
	a2 := xaSimdCc16Cb(xaSimdCc16Ad(xaSimdCc16Shuf(a1, 57, 78, 147), 16), 12)
	a3 := xaSimdCc16Cb(xaSimdCc16Ad(a2, 8), 7)
	return xaSimdCc16Shuf(a3, 147, 78, 57)
}

// Feed-forward + 4x4 128-bit transpose of group `g` (4 blocks = 256 B) using zmm24..27; XOR into [rdi] or store tail.
// local
func xaSimdCc16Out(acc any, g any, ks any) any {
	a := (4 * g)
	b := (a + 1)
	c := (a + 2)
	d := (a + 3)
	off := (256 * g)
	a0 := xaSimdZaddd(
		xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(acc, a, a, 16), b, b, 17), c, c, 18),
		d,
		d,
		(19 + g),
	)
	a1 := xaSimdZshuf64(
		xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(a0, 24, a, b, 68), 25, a, b, 238), 26, c, d, 68),
		27,
		c,
		d,
		238,
	)
	a2 := xaSimdZshuf64(
		xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(a1, a, 24, 26, 136), b, 24, 26, 221), c, 25, 27, 136),
		d,
		25,
		27,
		221,
	)
	if alTruthy(ks) {
		return xaSimdZst(
			xaSimdZst(xaSimdZst(xaSimdZst(a2, 4, off, a), 4, (off + 64), b), 4, (off + 128), c),
			4,
			(off + 192),
			d,
		)
	} else {
		x0 := xaSimdZst(xaSimdZxorm(a2, a, a, 6, off), 7, off, a)
		x1 := xaSimdZst(xaSimdZxorm(x0, b, b, 6, (off + 64)), 7, (off + 64), b)
		x2 := xaSimdZst(xaSimdZxorm(x1, c, c, 6, (off + 128)), 7, (off + 128), c)
		return xaSimdZst(xaSimdZxorm(x2, d, d, 6, (off + 192)), 7, (off + 192), d)
	}
}

// Load 16 blocks from zmm16..22, run 10 double rounds, output, step zmm19..22 += zmm23.
// local
func xaSimdCc16Batch(acc any, p any, ks any) any {
	a4 := xaSimdCc16Dround(xaAsm(xaSimdStq(xaAsm(xaSimdCc16Ld(acc), movRi(0, 10)), 4, 1088, 0), label(alCat(p, "_r"))))
	a5 := xaSimdStq(xaAsm(xaSimdLdq(a4, 0, 4, 1088), subRi(0, 1)), 4, 1088, 0)
	return xaSimdCc16Fin(xaAsm(a5, jcc("ne", alCat(p, "_r"))), ks)
}

// Load the 16 horizontal blocks zmm0..15 from rows zmm16..22 (zmm27 = 0).
// local
func xaSimdCc16Ld(acc any) any {
	a0 := xaSimdZxor(
		xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(acc, 27, 27, 27), 0, 16, 27), 1, 17, 27), 2, 18, 27),
		3,
		19,
		27,
	)
	a1 := xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a0, 4, 16, 27), 5, 17, 27), 6, 18, 27), 7, 20, 27)
	a2 := xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(a1, 8, 16, 27), 9, 17, 27), 10, 18, 27), 11, 21, 27)
	return xaSimdZxor(
		xaSimdZxor(xaSimdZxor(xaSimdZxor(a2, 12, 16, 27), 13, 17, 27), 14, 18, 27),
		15,
		22,
		27,
	)
}

// Output the 16 blocks (per `ks`) and step the row-3 counters zmm19..22 by 16.
// local
func xaSimdCc16Fin(acc any, ks any) any {
	a8 := xaSimdCc16Out(xaSimdCc16Out(xaSimdCc16Out(xaSimdCc16Out(acc, 0, ks), 1, ks), 2, ks), 3, ks)
	return xaSimdZaddd(
		xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(a8, 19, 19, 23), 20, 20, 23), 21, 21, 23),
		22,
		22,
		23,
	)
}

// Horizontal 16-block batch (label prefix `p`) stitched 1:1 with the GPR block-0 double rounds (block 0 at
// [rsp + 1104..1135]), then the output per `ks` (XOR [rsi] -> [rdi] from the reloaded ctx pointers when nil).
// local
func xaSimdCc16BatchG1(acc any, p any, ks any) any {
	a0 := xaAsm(xaSimdG1Init(xaSimdCc16Ld(acc), 1056, 1104), label(alCat(p, "_r")))
	a1 := xaSimdMerge2(a0, reverse(xaSimdG1Dround(nil, 1104)), reverse(xaSimdCc16Dround(nil)))
	a2 := xaSimdG1Fin(
		xaAsm(xaSimdGm(a1, []any{131}, 5, 4, 1152, []any{1}), jcc("ne", alCat(p, "_r"))),
		1056,
		1104,
	)
	return xaSimdCc16Fin(
		func() any { if alTruthy(ks) { return a2 }; return xaAsm(a2, movRm(6, 7, 32), movRm(7, 7, 48)) }(),
		ks,
	)
}

// Poly1305 key from block 0 at [rsp + 1104], then the AAD pass (label prefix `p`) with rsi/rdi saved around it and
// rcx back at the ciphertext base (H_aad left in r14/rbx/rbp).
// local
func xaSimdCc16OtkAad(acc any, p any) any {
	a1 := xaAsm(
		xaSimdStq(xaSimdStq(xaSimdCc16Otk(acc, 4, 1104), 4, 1104, 6), 4, 1112, 7),
		movRm(0, 4, 1056),
		movRm(1, 0, 16),
		movRm(6, 0, 24),
	)
	return xaAsm(xaSimdPolyBuf(a1, p), movRm(6, 4, 1104), movRm(7, 4, 1112), movRm(1, 4, 1096))
}

// One ChaCha20 step `x += y; z ^= x; z <<<= n` for each quarter round (a b c d GPRs) in `qs`, with x, y, z the words at
// positions i, j, k (64-bit add/xor; the 32-bit rotate zero-extends, so only the low 32 bits of a word matter).
// local
func xaSimdG1Step(acc any, qs any, i any, j any, k any, n any) any {
	if (qs == nil) {
		return acc
	} else {
		x := nth(i, alHead(qs))
		y := nth(j, alHead(qs))
		z := nth(k, alHead(qs))
		return xaSimdG1Step(xaAsm(acc, addRr(x, y), xorRr(z, x), rorRi32(z, (32 - n))), alTail(qs), i, j, k, n)
	}
}

// The 4 steps of the quarter rounds `qs`, interleaved step by step.
// local
func xaSimdG1Qr(acc any, qs any) any {
	return xaSimdG1Step(
		xaSimdG1Step(xaSimdG1Step(xaSimdG1Step(acc, qs, 0, 1, 3, 16), qs, 2, 3, 1, 12), qs, 0, 1, 3, 8),
		qs,
		2,
		3,
		1,
		7,
	)
}

// GPR ChaCha20 block 0 of (key = [[ctx]] 32 B, nonce = [[ctx + 8]] 12 B), ctx at [rsp + cslot]: x0..x9 and x12..x15
// are pinned to the 14 GPRs below and x10/x11 share r11, swapping through [rsp + off + 32/40], so 4 independent
// quarter-round chains run with 1-cycle rotates (a 1-block SIMD layout is latency-bound behind its row shuffles).
// Prologue: saves r12, r13, r15 at [rsp + off + 56..79], round counter 10 at [rsp + off + 48], loads the state.
// local
func xaSimdG1Init(acc any, cslot any, off any) any {
	return xaAsm(
		acc,
		movMr(4, (off + 56), 12),
		movMr(4, (off + 64), 13),
		movMr(4, (off + 72), 15),
		movRi(0, 10),
		movMr(4, (off + 48), 0),
		movRm(12, 4, cslot),
		movRm(13, 12, 8),
		movRm(12, 12, 0),
		movRm32(5, 12, 0),
		movRm32(6, 12, 4),
		movRm32(7, 12, 8),
		movRm32(8, 12, 12),
		movRm32(9, 12, 16),
		movRm32(10, 12, 20),
		movRm32(11, 12, 24),
		movRm32(0, 12, 28),
		movMr(4, (off + 40), 0),
		movRm32(15, 13, 8),
		movRm32(14, 13, 4),
		movRm32(13, 13, 0),
		xorRr32(12, 12),
		movRi(0, 1634760805),
		movRi(1, 857760878),
		movRi(2, 2036477234),
		movRi(3, 1797285236),
	)
}

// One GPR double round (column quarter rounds, x10 -> x11 swap, diagonal quarter rounds, x11 -> x10 swap).
// local
func xaSimdG1Dround(acc any, off any) any {
	a1 := xaAsm(
		xaSimdG1Qr(acc, []any{[]any{0, 5, 9, 12}, []any{1, 6, 10, 13}, []any{2, 7, 11, 14}}),
		movMr(4, (off + 32), 11),
		movRm(11, 4, (off + 40)),
	)
	a2 := xaSimdG1Qr(
		xaSimdG1Qr(a1, []any{[]any{3, 8, 11, 15}}),
		[]any{[]any{1, 7, 11, 12}, []any{2, 8, 9, 13}, []any{3, 5, 10, 14}},
	)
	return xaSimdG1Qr(
		xaAsm(a2, movMr(4, (off + 40), 11), movRm(11, 4, (off + 32))),
		[]any{[]any{0, 6, 11, 15}},
	)
}

// Epilogue: feed-forward words 0..7 and store them (the Poly1305 one-time key r || s) at [rsp + off .. off + 31],
// scrub the other GPRs, restore r12, r13, r15 and reload rdi = ctx.
// local
func xaSimdG1Fin(acc any, cslot any, off any) any {
	return xaAsm(
		acc,
		addRi(0, 1634760805),
		addRi(1, 857760878),
		addRi(2, 2036477234),
		addRi(3, 1797285236),
		movRm(9, 4, cslot),
		movRm(9, 9, 0),
		movRm32(10, 9, 0),
		addRr(5, 10),
		movRm32(10, 9, 4),
		addRr(6, 10),
		movRm32(10, 9, 8),
		addRr(7, 10),
		movRm32(10, 9, 12),
		addRr(8, 10),
		movMr32(4, off, 0),
		movMr32(4, (off + 4), 1),
		movMr32(4, (off + 8), 2),
		movMr32(4, (off + 12), 3),
		movMr32(4, (off + 16), 5),
		movMr32(4, (off + 20), 6),
		movMr32(4, (off + 24), 7),
		movMr32(4, (off + 28), 8),
		xorRr(0, 0),
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(3, 3),
		xorRr(5, 5),
		xorRr(6, 6),
		xorRr(8, 8),
		xorRr(9, 9),
		xorRr(10, 10),
		xorRr(11, 11),
		xorRr(14, 14),
		movRm(12, 4, (off + 56)),
		movRm(13, 4, (off + 64)),
		movRm(15, 4, (off + 72)),
		movRm(7, 4, cslot),
	)
}

// Alternate the instruction lists `r` and `v` one by one onto `acc` (stitching independent GPR and ZMM chains).
// local
func xaSimdMerge2(acc any, r any, v any) any {
	if ((r == nil) && (v == nil)) {
		return acc
	} else if (r == nil) {
		return xaSimdMerge2(alCons(alHead(v), acc), r, alTail(v))
	} else if (v == nil) {
		return xaSimdMerge2(alCons(alHead(r), acc), alTail(r), v)
	} else {
		return xaSimdMerge2(alCons(alHead(v), alCons(alHead(r), acc)), alTail(r), alTail(v))
	}
}

// AVX2 leaf, 449..511 bytes or any open above 448 bytes (.Lcc_mb): the keystream batch (blocks 1..8 at
// [rsp + 384..895]) stitched with the GPR block 0, whose key is taken before the keystream store overwrites
// [rsp + 384], then the AAD and the payload (.Lcc_tgo).
// local
func xaSimdCc8Mid(acc any) any {
	a0 := xaAsm(xaSimdG1Init(xaAeadCc8Ld(xaAsm(acc, label(".Lcc_mb"))), 912, 384), label(".Lcc_mb_r"))
	a1 := xaSimdMerge2(a0, reverse(xaSimdG1Dround(nil, 384)), reverse(xaAeadCc8Dround(nil, nil, nil)))
	a2 := xaSimdG1Fin(
		xaAsm(xaSimdGm(a1, []any{131}, 5, 4, 432, []any{1}), jcc("ne", ".Lcc_mb_r")),
		912,
		384,
	)
	return xaAsm(xaAeadCc8Aad(xaAeadCc8Fin(xaAeadCc8PolyKey(a2, 384), true), ".Lcc_maad"), jmp(".Lcc_tgo"))
}

// XOR 16 x 32 bytes at [rsi] with the keystream at [rsp + 384..895] into [rdi] through ymm0 (in == out safe).
// local
func xaSimdKsYxor(acc any, i any) any {
	if (i > 15) {
		return acc
	} else {
		o := (32 * i)
		return xaSimdKsYxor(
			xaAeadYst(xaAeadYpxorM(xaAeadYld(acc, 0, 6, o), 0, 0, 4, (384 + o)), 7, o, 0),
			(i + 1),
		)
	}
}

// VEX ymm ops for the 4-way Poly1305 below (VEX only: the AVX2 leaf also runs on hosts without AVX-512).
// local
func xaSimdVyMulqm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdVxm(acc, 1, 1, 1, 0, a, 244, dst, base, disp, -1)
}

// local
func xaSimdVyAnd(acc any, dst any, a any, b any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, a, 219, dst, b, -1)
}

// local
func xaSimdVyOr(acc any, dst any, a any, b any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, a, 235, dst, b, -1)
}

// local
func xaSimdVyOrm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdVxm(acc, 1, 1, 1, 0, a, 235, dst, base, disp, -1)
}

// local
func xaSimdVySllq(acc any, dst any, src any, imm any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, dst, 115, 6, src, imm)
}

// local
func xaSimdVyUnpck(acc any, dst any, a any, b any, hi any) any {
	return xaSimdVx(
		acc,
		1,
		1,
		1,
		0,
		a,
		func() any { if alTruthy(hi) { return 109 }; return 108 }(),
		dst,
		b,
		-1,
	)
}

// local
func xaSimdVyBlendm(acc any, dst any, a any, base any, disp any, imm any) any {
	return xaSimdVxm(acc, 1, 1, 3, 0, a, 2, dst, base, disp, imm)
}

// local
func xaSimdVyBcastq(acc any, y any, base any, disp any) any {
	return xaSimdVxm(acc, 1, 1, 2, 0, 0, 89, y, base, disp, -1)
}

// local
func xaSimdVxAddq(acc any, dst any, a any, b any) any {
	return xaSimdVx(acc, 0, 1, 1, 0, a, 212, dst, b, -1)
}

// local
func xaSimdVxMovqXr(acc any, x any, gpr any) any {
	return xaSimdVx(acc, 0, 1, 1, 1, 0, 110, x, gpr, -1)
}

// local
func xaSimdVxMovqRx(acc any, gpr any, x any) any {
	return xaSimdVx(acc, 0, 1, 1, 1, 0, 126, x, gpr, -1)
}

// d[k] = sum over i of H[i] * (R[k - i] or 5 R[k - i + 5]) from [rsp + roff] / [rsp + soff].
// local
func xaSimdP4Dot(acc any, k any, roff any, soff any, i any) any {
	if (i > 4) {
		return acc
	} else {
		j := (k - i)
		m := func() any { if (j < 0) { return (soff + (32 * (j + 4))) }; return (roff + (32 * j)) }()
		return xaSimdP4Dot(
			func() any { if (i == 0) { return xaSimdVyMulqm(acc, (5 + k), 0, 4, m) }; return xaSimdVyAddq(xaSimdVyMulqm(acc, 10, i, 4, m), (5 + k), (5 + k), 10) }(),
			k,
			roff,
			soff,
			(i + 1),
		)
	}
}

// Two independent carries: limb[o1] = d[s1] & mask, d[n1] += d[s1] >> 26, and the same for (s2, o2, n2); one when
// s1 = s2.
// local
func xaSimdP4Carry2(acc any, s1 any, o1 any, n1 any, s2 any, o2 any, n2 any) any {
	if (s1 == s2) {
		return xaSimdVyAddq(xaSimdVyAnd(xaSimdVySrlq(acc, 10, s1, 26), o1, s1, 15), n1, n1, 10)
	} else {
		a0 := xaSimdVyAnd(
			xaSimdVyAnd(xaSimdVySrlq(xaSimdVySrlq(acc, 10, s1, 26), 11, s2, 26), o1, s1, 15),
			o2,
			s2,
			15,
		)
		return xaSimdVyAddq(xaSimdVyAddq(a0, n1, n1, 10), n2, n2, 11)
	}
}

// H = H * (R at [rsp + roff], 5 R[1..4] at [rsp + soff]) mod 2^130 - 5, lazily carried into 26-bit limbs through two
// interleaved chains (d0 -> d1 -> d2 -> h3 and d3 -> d4 -> 5 h0 -> h1), then h3 -> h4.
// local
func xaSimdP4Mul(acc any, roff any, soff any) any {
	a0 := xaSimdP4Dot(
		xaSimdP4Dot(
			xaSimdP4Dot(xaSimdP4Dot(xaSimdP4Dot(acc, 0, roff, soff, 0), 1, roff, soff, 0), 2, roff, soff, 0),
			3,
			roff,
			soff,
			0,
		),
		4,
		roff,
		soff,
		0,
	)
	a1 := xaSimdP4Carry2(a0, 5, 0, 6, 8, 3, 9)
	a2 := xaSimdVyAnd(
		xaSimdVyAnd(xaSimdVySrlq(xaSimdVySrlq(a1, 10, 6, 26), 11, 9, 26), 1, 6, 15),
		4,
		9,
		15,
	)
	a3 := xaSimdVyAddq(
		xaSimdVyAddq(xaSimdVySllq(xaSimdVyAddq(a2, 7, 7, 10), 12, 11, 2), 0, 0, 11),
		0,
		0,
		12,
	)
	return xaSimdP4Carry2(xaSimdP4Carry2(a3, 7, 2, 3, 0, 0, 1), 3, 3, 4, 3, 3, 4)
}

// H += the 4 blocks at [rcx] (each with its 2^128 pad bit), rcx += 64.
// local
func xaSimdP4Add(acc any) any {
	a0 := xaSimdVyUnpck(xaSimdVyLd(xaSimdVyLd(acc, 10, 1, 0), 11, 1, 32), 12, 10, 11, nil)
	a1 := xaSimdVyAddq(xaSimdVyAnd(xaSimdVyUnpck(a0, 13, 10, 11, true), 10, 12, 15), 0, 0, 10)
	a2 := xaSimdVyAddq(xaSimdVyAnd(xaSimdVySrlq(a1, 10, 12, 26), 10, 10, 15), 1, 1, 10)
	a3 := xaSimdVyOr(xaSimdVySllq(xaSimdVySrlq(a2, 10, 12, 52), 11, 13, 12), 10, 10, 11)
	a4 := xaSimdVySrlq(xaSimdVyAddq(xaSimdVyAnd(a3, 10, 10, 15), 2, 2, 10), 10, 13, 14)
	a5 := xaSimdVySrlq(xaSimdVyAddq(xaSimdVyAnd(a4, 10, 10, 15), 3, 3, 10), 10, 13, 40)
	return xaAsm(xaSimdVyAddq(xaSimdVyOrm(a5, 10, 10, 4, 1600), 4, 4, 10), addRi(1, 64))
}

// Store ymm0..4 to [rsp + roff] and, when `s`, 5 * ymm1..4 to [rsp + soff].
// local
func xaSimdP4St(acc any, roff any, soff any, s any, i any) any {
	if (i > 4) {
		return acc
	} else {
		a0 := xaSimdVySt(acc, 4, (roff + (32 * i)), i)
		return xaSimdP4St(
			func() any { if ((i == 0) || (!alTruthy(s))) { return a0 }; return xaSimdVySt(xaSimdVyAddq(xaSimdVySllq(a0, 10, i, 2), 10, 10, i), 4, (soff + (32 * i) + -32), 10) }(),
			roff,
			soff,
			s,
			(i + 1),
		)
	}
}

// Split the 130-bit value r14 (low), rbx (mid), rbp (top) into 26-bit limbs rax, r8, r9, r10, rdx (clobbers rbp).
// local
func xaSimdP4Split(acc any) any {
	return xaAsm(
		acc,
		movRi(2, 67108863),
		movRr(0, 14),
		andRr(0, 2),
		movRr(8, 14),
		shrRi(8, 26),
		andRr(8, 2),
		movRr(9, 14),
		shrRi(9, 52),
		movRr(10, 3),
		shlRi(10, 12),
		orRr(9, 10),
		andRr(9, 2),
		movRr(10, 3),
		shrRi(10, 14),
		andRr(10, 2),
		movRr(2, 3),
		shrRi(2, 40),
		shlRi(5, 24),
		orRr(2, 5),
	)
}

// Horizontal sum of the 4 lanes of ymm i into GPR g (vextracti128, vpaddq, vpshufd, vpaddq, vmovq through xmm10).
// local
func xaSimdP4Hsum(acc any, i any, g any) any {
	a0 := xaSimdVx(
		xaSimdVxAddq(xaSimdVx(acc, 1, 1, 3, 0, 0, 57, i, 10, 1), i, i, 10),
		0,
		1,
		1,
		0,
		0,
		112,
		10,
		i,
		78,
	)
	return xaSimdVxMovqRx(xaSimdVxAddq(a0, i, i, 10), g, i)
}

// RC limb i: r^4 (in ymm i) with lanes 1, 2, 3 blended from r^2, r^3 and r.
// local
func xaSimdP4Rc(acc any, i any) any {
	if (i > 4) {
		return acc
	} else {
		o := (32 * i)
		a0 := xaSimdVyBlendm(xaSimdVyBlendm(acc, i, i, 4, (1920 + o), 12), i, i, 4, (2080 + o), 48)
		return xaSimdP4Rc(xaSimdVyBlendm(a0, i, i, 4, (1632 + o), 192), (i + 1))
	}
}

// Carry the summed limbs r8, r9, r10, rax (limb 3), rdx (limb 4) and pack them into r14 (low), rbx (mid), rbp (top).
// local
func xaSimdP4Pack(acc any) any {
	return xaAsm(
		acc,
		movRr(3, 2),
		movRr(2, 0),
		movRr(0, 3),
		movRi(14, 67108863),
		movRr(3, 8),
		shrRi(3, 26),
		andRr(8, 14),
		addRr(9, 3),
		movRr(3, 9),
		shrRi(3, 26),
		andRr(9, 14),
		addRr(10, 3),
		movRr(3, 10),
		shrRi(3, 26),
		andRr(10, 14),
		addRr(2, 3),
		movRr(3, 2),
		shrRi(3, 26),
		andRr(2, 14),
		addRr(0, 3),
		movRr(3, 0),
		shrRi(3, 26),
		andRr(0, 14),
		addRr(8, 3),
		shlRi(3, 2),
		addRr(8, 3),
		movRr(3, 8),
		shrRi(3, 26),
		andRr(8, 14),
		addRr(9, 3),
		movRr(3, 9),
		shrRi(3, 26),
		andRr(9, 14),
		addRr(10, 3),
		movRr(3, 10),
		shrRi(3, 26),
		andRr(10, 14),
		addRr(2, 3),
		movRr(3, 2),
		shrRi(3, 26),
		andRr(2, 14),
		addRr(0, 3),
		movRr(14, 9),
		shlRi(14, 26),
		orRr(14, 8),
		movRr(3, 10),
		shlRi(3, 52),
		orRr(14, 3),
		movRr(3, 10),
		shrRi(3, 12),
		shlRi(2, 14),
		orRr(3, 2),
		movRr(5, 0),
		shlRi(5, 40),
		orRr(3, 5),
		movRr(5, 0),
		shrRi(5, 24),
	)
}

// Open hash pass of the AVX2 leaf for in_len >= 1024 (.Lcc_vp; shorter inputs go straight to .Lcc_hrest): H_aad from
// r14/rbx/rbp enters lane 0, every whole 64-byte chunk at rcx goes through the 4 lanes (H = H * r^4 + chunk), RC folds
// the lanes, the sum is packed back into r14/rbx/rbp, the tables are wiped, and .Lcc_hrest hashes the tail.
// local
func xaSimdCc8Vpoly(acc any) any {
	a0 := xaAsm(
		acc,
		label(".Lcc_vp"),
		movRm(0, 4, 952),
		cmpRi(0, 1024),
		jcc("b", ".Lcc_hrest"),
		movRi(0, 67108863),
		movMr(4, 1568, 0),
		movRi(0, 16777216),
		movMr(4, 1600, 0),
		movMr(4, 2240, 14),
		movMr(4, 2248, 3),
		movMr(4, 2256, 5),
		movRr(14, 11),
		movRm(3, 4, 920),
		xorRr(5, 5),
	)
	a1 := xaSimdVyBcastq(xaSimdVyBcastq(xaSimdP4Split(a0), 15, 4, 1568), 14, 4, 1600)
	a2 := xaAsm(
		xaSimdVySt(xaSimdVySt(a1, 4, 1568, 15), 4, 1600, 14),
		movMr(4, 1632, 0),
		movMr(4, 1664, 8),
		movMr(4, 1696, 9),
		movMr(4, 1728, 10),
		movMr(4, 1760, 2),
	)
	a3 := xaSimdVyBcastq(
		xaSimdVyBcastq(
			xaSimdVyBcastq(xaSimdVyBcastq(xaSimdVyBcastq(a2, 0, 4, 1632), 1, 4, 1664), 2, 4, 1696),
			3,
			4,
			1728,
		),
		4,
		4,
		1760,
	)
	a4 := xaSimdP4Mul(xaSimdP4St(a3, 1632, 1792, true, 0), 1632, 1792)
	a5 := xaSimdP4Mul(xaSimdP4St(a4, 1920, 0, nil, 0), 1632, 1792)
	a6 := xaSimdP4Mul(xaSimdP4St(a5, 2080, 0, nil, 0), 1632, 1792)
	a9 := xaAsm(
		xaSimdP4St(xaSimdP4Rc(xaSimdP4St(a6, 992, 1152, true, 0), 0), 1280, 1440, true, 0),
		movRm(14, 4, 2240),
		movRm(3, 4, 2248),
		movRm(5, 4, 2256),
	)
	a10 := xaSimdVxMovqXr(
		xaSimdVxMovqXr(
			xaSimdVxMovqXr(xaSimdVxMovqXr(xaSimdVxMovqXr(xaSimdP4Split(a9), 0, 0), 1, 8), 2, 9),
			3,
			10,
		),
		4,
		2,
	)
	a11 := xaAsm(xaSimdP4Add(a10), jmp(".Lcc_vpc"), label(".Lcc_vpl"))
	a12 := xaAsm(
		xaSimdAddqM(
			xaAsm(
				xaSimdP4Add(xaSimdP4Mul(a11, 992, 1152)),
				label(".Lcc_vpc"),
				movRm(0, 4, 952),
				andRi(0, -64),
			),
			0,
			4,
			968,
		),
		cmpRr(1, 0),
		jcc("b", ".Lcc_vpl"),
	)
	a13 := xaSimdP4Hsum(xaSimdP4Hsum(xaSimdP4Hsum(xaSimdP4Mul(a12, 1280, 1440), 0, 8), 1, 9), 2, 10)
	a14 := xaSimdP4Pack(xaSimdP4Hsum(xaSimdP4Hsum(a13, 3, 0), 4, 2))
	return xaAsm(xaSimdVyWipe(xaSimdVyXor(a14, 0, 0, 0), 992, 40), jmp(".Lcc_hrest"))
}

// AVX2 payload after the key and AAD (.Lcc_tgo): seal XORs the keystream at [rsp + 384] (.Lcc_txor); open only
// hashes the input ciphertext (.Lcc_vp, then .Lcc_hrest) and, after its tag verified (.Lcc_dec), XORs the first 512
// bytes (or a whole input below 512 bytes) with that kept keystream and the rest with batches from counter 9. Returns
// 1 through .Lcc_exit.
// local
func xaSimdCc8Dec(acc any) any {
	a0 := xaAsm(
		xaSimdCc8Vpoly(
			xaAsm(
				acc,
				label(".Lcc_tgo"),
				movRm(0, 4, 912),
				movRm(0, 0, 64),
				testRr(0, 0),
				jcc("ne", ".Lcc_vp"),
				jmp(".Lcc_txor"),
			),
		),
		label(".Lcc_dec"),
	)
	a1 := xaAsm(xaAeadLdq(xaAeadCc8Io(a0), 0, 4, 952), cmpRi(0, 512), jcc("b", ".Lcc_dt"))
	a2 := xaAsm(
		xaAeadLdq(xaAsm(xaAeadCc8Advance(xaSimdKsYxor(a1, 0)), label(".Lcc_dl")), 0, 4, 952),
		cmpRi(0, 512),
		jcc("b", ".Lcc_dlt"),
	)
	a3 := xaAsm(
		xaAeadCc8Advance(xaAeadCc8Batch(a2, ".Lcc_db", nil, nil, nil)),
		jmp(".Lcc_dl"),
		label(".Lcc_dlt"),
		cmpRi(0, 0),
		jcc("e", ".Lcc_dok"),
	)
	return xaAsm(
		xaSimdKsTail(xaAeadCc8Batch(a3, ".Lcc_dk", nil, true, nil), ".Lcc_dt", 952, 384, ".Lcc_dok"),
		movRi(8, 1),
		jmp(".Lcc_exit"),
	)
}

// AVX2 leaf, seal of in_len >= 512 (an open goes to .Lcc_mb): batch 0 (8 blocks) stitched 1:1 with the GPR block-0
// double rounds, XOR and advance, then the Poly1305 key from [rsp + 384], the AAD (rsi/rdi saved at [rsp + 384/392]),
// and the hashing batch loop.
// local
func xaSimdCc8Vg(acc any) any {
	a0 := xaAsm(
		xaSimdG1Init(
			xaAeadCc8Ld(xaAeadCc8Io(xaAsm(acc, label(".Lcc_vg"), movRm(0, 7, 64), testRr(0, 0), jcc("ne", ".Lcc_mb")))),
			912,
			384,
		),
		label(".Lcc_vg_r"),
	)
	a1 := xaSimdMerge2(a0, reverse(xaSimdG1Dround(nil, 384)), reverse(xaAeadCc8Dround(nil, nil, nil)))
	a2 := xaSimdG1Fin(
		xaAsm(xaSimdGm(a1, []any{131}, 5, 4, 432, []any{1}), jcc("ne", ".Lcc_vg_r")),
		912,
		384,
	)
	a3 := xaAeadCc8Advance(xaAeadCc8Fin(xaAsm(a2, movRm(6, 7, 32), movRm(7, 7, 48)), nil))
	a4 := xaAsm(
		xaAeadStq(xaAeadStq(xaAeadCc8PolyKey(a3, 384), 4, 384, 6), 4, 392, 7),
		movRm(0, 4, 912),
		movRm(1, 0, 16),
		movRm(6, 0, 24),
	)
	return xaAsm(
		xaAeadPolyBuf(a4, ".Lcc_vaad"),
		movRm(6, 4, 384),
		movRm(7, 4, 392),
		movRm(1, 4, 968),
		movRm(0, 4, 912),
		movRm(0, 0, 80),
		testRi(0, 16),
		jcc("e", ".Lcc_loop"),
		jmp(".Lcz_loop"),
	)
}

// Carry-reduce radix-2^44 6-reg accumulator (19..24) into canonical (16..18) using 25..26 and M44=27, M42=28.
// local
func xaSimdIfmaCarry(acc any, ll any) any {
	a0 := xaSimdP5Andq(xaSimdP5Sllq(xaSimdP5Srlq(acc, ll, 25, 19, 44), ll, 20, 20, 8), ll, 16, 19, 27)
	a1 := xaSimdP5Addq(xaSimdP5Addq(a0, ll, 21, 21, 25), ll, 21, 21, 20)
	a2 := xaSimdP5Andq(xaSimdP5Sllq(xaSimdP5Srlq(a1, ll, 25, 21, 44), ll, 22, 22, 8), ll, 17, 21, 27)
	a3 := xaSimdP5Addq(xaSimdP5Addq(a2, ll, 23, 23, 25), ll, 23, 23, 22)
	a4 := xaSimdP5Andq(xaSimdP5Sllq(xaSimdP5Srlq(a3, ll, 25, 23, 42), ll, 24, 24, 10), ll, 18, 23, 28)
	a5 := xaSimdP5Sllq(xaSimdP5Addq(a4, ll, 25, 25, 24), ll, 26, 25, 2)
	a6 := xaSimdP5Addq(xaSimdP5Addq(a5, ll, 16, 16, 25), ll, 16, 16, 26)
	return xaSimdP5Addq(xaSimdP5Andq(xaSimdP5Srlq(a6, ll, 25, 16, 44), ll, 16, 16, 27), ll, 17, 17, 25)
}

// Multiply scalar XMM radix-2^44 H (xmm16..18) by P (xmm3..5) and 20*P[1..2] (xmm6..7) into xmm16..18.
// local
func xaSimdIfmaXmul(acc any) any {
	a0 := xaSimdVpxorq(
		xaSimdVpxorq(
			xaSimdVpxorq(
				xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(acc, 0, 19, 19, 19), 0, 20, 20, 20), 0, 21, 21, 21),
				0,
				22,
				22,
				22,
			),
			0,
			23,
			23,
			23,
		),
		0,
		24,
		24,
		24,
	)
	a1 := xaSimdPmadd52h(
		xaSimdPmadd52l(
			xaSimdPmadd52h(
				xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a0, 0, 19, 16, 3), 0, 20, 16, 3), 0, 21, 16, 4),
				0,
				22,
				16,
				4,
			),
			0,
			23,
			16,
			5,
		),
		0,
		24,
		16,
		5,
	)
	a2 := xaSimdPmadd52h(
		xaSimdPmadd52l(
			xaSimdPmadd52h(
				xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a1, 0, 19, 17, 7), 0, 20, 17, 7), 0, 21, 17, 3),
				0,
				22,
				17,
				3,
			),
			0,
			23,
			17,
			4,
		),
		0,
		24,
		17,
		4,
	)
	a3 := xaSimdPmadd52h(
		xaSimdPmadd52l(
			xaSimdPmadd52h(
				xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a2, 0, 19, 18, 6), 0, 20, 18, 6), 0, 21, 18, 7),
				0,
				22,
				18,
				7,
			),
			0,
			23,
			18,
			3,
		),
		0,
		24,
		18,
		3,
	)
	return xaSimdIfmaCarry(a3, 0)
}

// Accumulate 8-way ZMM H (zmm16..18) * [rsp + roff + {0,64,128,192,256}] into d0..d2 lo/hi (zmm19..24).
// Preloads p0 (used 6x) into zmm25 and s2 (used 4x) into zmm26, keeping zmm30/31 free for counter/step16.
// local
func xaSimdIfmaMacc(acc any, roff any) any {
	a0 := xaSimdZld(xaSimdZld(acc, 25, 4, roff), 26, 4, (roff + 256))
	a1 := xaSimdZpmadd52hm(
		xaSimdZpmadd52lm(
			xaSimdZpmadd52hm(
				xaSimdZpmadd52lm(
					xaSimdPmadd52h(xaSimdPmadd52l(a0, 2, 19, 16, 25), 2, 20, 16, 25),
					21,
					16,
					4,
					(roff + 64),
				),
				22,
				16,
				4,
				(roff + 64),
			),
			23,
			16,
			4,
			(roff + 128),
		),
		24,
		16,
		4,
		(roff + 128),
	)
	a2 := xaSimdZpmadd52hm(
		xaSimdZpmadd52lm(
			xaSimdPmadd52h(
				xaSimdPmadd52l(xaSimdPmadd52h(xaSimdPmadd52l(a1, 2, 19, 17, 26), 2, 20, 17, 26), 2, 21, 17, 25),
				2,
				22,
				17,
				25,
			),
			23,
			17,
			4,
			(roff + 64),
		),
		24,
		17,
		4,
		(roff + 64),
	)
	return xaSimdPmadd52h(
		xaSimdPmadd52l(
			xaSimdPmadd52h(
				xaSimdPmadd52l(
					xaSimdZpmadd52hm(xaSimdZpmadd52lm(a2, 19, 18, 4, (roff + 192)), 20, 18, 4, (roff + 192)),
					2,
					21,
					18,
					26,
				),
				2,
				22,
				18,
				26,
			),
			2,
			23,
			18,
			25,
		),
		2,
		24,
		18,
		25,
	)
}

// Unpack 8 x 16-byte ciphertext blocks at [rcx + off] into radix-2^44 (o0, o1, o2) with +2^128 pad bit.
// local
func xaSimdIfmaUnpack(acc any, o0 any, o1 any, o2 any, off any) any {
	a0 := xaSimdP5Unpckh(
		xaSimdP5Unpckl(xaSimdZld(xaSimdZld(acc, 25, 1, off), 26, 1, (off + 64)), o0, 25, 26),
		o2,
		25,
		26,
	)
	a1 := xaSimdZtern(xaSimdP5Sllq(xaSimdP5Srlq(a0, 2, o1, o0, 44), 2, 25, o2, 20), o1, 25, 27, 168)
	a2 := xaSimdP5Andq(a1, 2, o0, o0, 27)
	return xaSimdP5Orq(xaSimdP5Srlq(a2, 2, o2, o2, 24), 2, o2, o2, 29)
}

// Compute XMM `dst = 20 * src` via `((src << 2) + src) << 2` using xmm25 as scratch.
// local
func xaSimdIfmaMul20(acc any, dst any, src any) any {
	return xaSimdP5Sllq(xaSimdP5Addq(xaSimdP5Sllq(acc, 0, 25, src, 2), 0, 25, 25, src), 0, dst, 25, 2)
}

// Store xmm(16+li) lane 0 into R_comb lane `ln` and 20x into S_comb (li=1,2) via register vmovq (zero STLF).
// local
func xaSimdIfmaStlane(acc any, li any, ln any) any {
	if (li > 2) {
		return acc
	} else {
		a0 := xaAsm(xaSimdVmovqRx(acc, 0, (16 + li)), movMr(4, (2176 + (64 * li) + (8 * ln)), 0))
		a1 := func() any {
			if (li > 0) {
				return xaAsm(
					a0,
					movRr(8, 0),
					shlRi(8, 2),
					addRr(8, 0),
					shlRi(8, 2),
					movMr(4, (2368 + (64 * (li - 1)) + (8 * ln)), 8),
				)
			} else {
				return a0
			}
		}()
		return xaSimdIfmaStlane(a1, (li + 1), ln)
	}
}

// Broadcast xmm16..18 into [rsp + base + {0,64,128}] and 20*xmm17..18 into [rsp + base + {192,256}].
// local
func xaSimdIfmaBcastPow(acc any, base any) any {
	return xaSimdIfmaBcastLp(acc, base, 0)
}

// Recursive limb helper for `xa-simd-ifma-bcast-pow` (reg-to-reg vpbroadcastq, zero STLF).
// local
func xaSimdIfmaBcastLp(acc any, base any, li any) any {
	if (li > 2) {
		return acc
	} else {
		a0 := xaSimdZst(xaSimdZbcastqr(acc, 25, (16 + li)), 4, (base + (64 * li)), 25)
		a1 := func() any {
			if (li > 0) {
				return xaSimdZst(
					xaSimdZbcastqr(xaSimdIfmaMul20(a0, 26, (16 + li)), 25, 26),
					4,
					(base + 192 + (64 * (li - 1))),
					25,
				)
			} else {
				return a0
			}
		}()
		return xaSimdIfmaBcastLp(a1, base, (li + 1))
	}
}

// Populate R_comb/S_comb with r^1..r^8 in lane order (7,5,3,1,6,4,2,0), leaving r^8 in xmm16..18.
// local
func xaSimdIfmaPows(acc any, lanes any) any {
	a0 := xaSimdIfmaStlane(acc, 0, alHead(lanes))
	if (alTail(lanes) == nil) {
		return a0
	} else {
		return xaSimdIfmaPows(xaSimdIfmaXmul(a0), alTail(lanes))
	}
}

// Copy xmm16..18 into multiplier xmm3..5 and set xmm6..7 = 20 * xmm4..5.
// local
func xaSimdIfmaSetMul(acc any) any {
	return xaSimdIfmaMul20(
		xaSimdIfmaMul20(
			xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(acc, 0, 3, 16), 0, 4, 17), 0, 5, 18),
			6,
			4,
		),
		7,
		5,
	)
}

// Initialize IFMA constants (zmm27..29), R_comb/S_comb, R8/S8, R16/S16, R24/S24, R32/S32, and zero H (zmm16..18).
// local
func xaSimdIfmaPolyInit(acc any) any {
	a0 := xaAsm(acc, movRi(10, 17592186044415), movRi(8, 4398046511103), movRi(9, 1099511627776))
	a1 := xaSimdZbcastqr(
		xaSimdZbcastqr(
			xaSimdZbcastqr(xaSimdVmovqXr(xaSimdVmovqXr(xaSimdVmovqXr(a0, 27, 10), 28, 8), 29, 9), 27, 27),
			28,
			28,
		),
		29,
		29,
	)
	a2 := xaSimdVmovqXr(xaAsm(a1, movRr(0, 11), andRr(0, 10)), 16, 0)
	a3 := xaSimdVmovqXr(
		xaAsm(
			a2,
			movRm(8, 4, 1064),
			movRr(0, 11),
			shrRi(0, 44),
			movRr(9, 8),
			shlRi(9, 20),
			orRr(0, 9),
			andRr(0, 10),
		),
		17,
		0,
	)
	a4 := xaSimdVmovqXr(xaAsm(a3, movRr(0, 8), shrRi(0, 24)), 18, 0)
	a5 := xaSimdIfmaSetMul(xaSimdIfmaBcastPow(xaSimdIfmaPows(xaSimdIfmaSetMul(a4), []any{7, 5, 3, 1, 6, 4, 2, 0}), 2496))
	a6 := xaSimdIfmaBcastPow(xaSimdIfmaXmul(a5), 2816)
	a7 := xaSimdIfmaBcastPow(xaSimdIfmaXmul(a6), 3136)
	a8 := xaSimdIfmaBcastPow(xaSimdIfmaXmul(a7), 3456)
	return xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(a8, 2, 16, 16, 16), 2, 17, 17, 17), 2, 18, 18, 18)
}

// Broadcast `n` sequential dwords from `[base + srcoff]` into `[rsp + dstoff + 64*i]` using zmm0.
// local
func xaSimdVccBcastDws(acc any, base any, srcoff any, dstoff any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaSimdVccBcastDws(
			xaSimdZst(xaSimdZbcastd(acc, 0, base, srcoff), 4, dstoff, 0),
			base,
			(srcoff + 4),
			(dstoff + 64),
			(n - 1),
		)
	}
}

// Initialize vertical ChaCha20 S_INIT[0..11, 13..15] at [rsp+1216..2175], counter zmm30, and step-16 zmm31.
// local
func xaSimdVccInit(acc any) any {
	a0 := xaSimdVccBcastDws(
		xaSimdStoreU32s(acc, 0, 3800, []any{1634760805, 857760878, 2036477234, 1797285236}),
		4,
		3800,
		1216,
		4,
	)
	a1 := xaSimdVccBcastDws(xaSimdLdq(xaSimdLdq(a0, 9, 4, 1056), 0, 9, 0), 0, 0, 1472, 8)
	a2 := xaSimdVccBcastDws(xaSimdLdq(a1, 0, 9, 8), 0, 0, 1984, 3)
	a3 := xaSimdZld(
		xaSimdStoreU32s(a2, 0, 3840, []any{1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16}),
		30,
		4,
		3840,
	)
	return xaSimdZbcastd(xaSimdStoreU32s(a3, 0, 3800, []any{16}), 31, 4, 3800)
}

// Emit 2-lane staggered quarter-round half: x += y, z ^= x, z = rol(z, rot) with optional Poly ops after ALU.
// local
func xaSimdVccQr2(acc any, x0 any, x1 any, y0 any, y1 any, z0 any, z1 any, rot any) any {
	return xaSimdZprold(
		xaSimdZprold(
			xaSimdZxor(
				xaSimdZxor(xaSimdZaddd(xaSimdZaddd(acc, x0, x0, y0), x1, x1, y1), z0, z0, x0),
				z1,
				z1,
				x1,
			),
			z0,
			z0,
			rot,
		),
		z1,
		z1,
		rot,
	)
}

// local
func xaSimdVccQr2St(acc any, x0 any, x1 any, y0 any, y1 any, z0 any, z1 any, rot any, pv any) any {
	p1 := xaSimdPushN(xaSimdZaddd(xaSimdZaddd(acc, x0, x0, y0), x1, x1, y1), pv, 1)
	p2 := xaSimdPushN(xaSimdZxor(xaSimdZxor(alHead(p1), z0, z0, x0), z1, z1, x1), alTail(p1), 1)
	return alCons(xaSimdZprold(xaSimdZprold(alHead(p2), z0, z0, rot), z1, z1, rot), alTail(p2))
}

// Emit one full staggered 16-block vertical ChaCha20 double round (96 ZMM ops, hides vprold latency).
// local
func xaSimdVccDround(acc any) any {
	a0 := xaSimdVccQr2(xaSimdVccQr2(acc, 0, 1, 4, 5, 12, 13, 16), 8, 9, 12, 13, 4, 5, 12)
	a1 := xaSimdVccQr2(xaSimdVccQr2(a0, 2, 3, 6, 7, 14, 15, 16), 0, 1, 4, 5, 12, 13, 8)
	a2 := xaSimdVccQr2(xaSimdVccQr2(a1, 10, 11, 14, 15, 6, 7, 12), 8, 9, 12, 13, 4, 5, 7)
	a3 := xaSimdVccQr2(xaSimdVccQr2(a2, 2, 3, 6, 7, 14, 15, 8), 10, 11, 14, 15, 6, 7, 7)
	a4 := xaSimdVccQr2(xaSimdVccQr2(a3, 0, 1, 5, 6, 15, 12, 16), 10, 11, 15, 12, 5, 6, 12)
	a5 := xaSimdVccQr2(xaSimdVccQr2(a4, 2, 3, 7, 4, 13, 14, 16), 0, 1, 5, 6, 15, 12, 8)
	a6 := xaSimdVccQr2(xaSimdVccQr2(a5, 8, 9, 13, 14, 7, 4, 12), 10, 11, 15, 12, 5, 6, 7)
	return xaSimdVccQr2(xaSimdVccQr2(a6, 2, 3, 7, 4, 13, 14, 8), 8, 9, 13, 14, 7, 4, 7)
}

// Emit one staggered vertical ChaCha20 double round smart-stitched with Poly1305 list `pv`.
// local
func xaSimdVccDroundSt(acc any, pv any) any {
	p0 := xaSimdVccQr2St(acc, 0, 1, 4, 5, 12, 13, 16, pv)
	p1 := xaSimdVccQr2St(alHead(p0), 8, 9, 12, 13, 4, 5, 12, alTail(p0))
	p2 := xaSimdVccQr2St(alHead(p1), 2, 3, 6, 7, 14, 15, 16, alTail(p1))
	p3 := xaSimdVccQr2St(alHead(p2), 0, 1, 4, 5, 12, 13, 8, alTail(p2))
	p4 := xaSimdVccQr2St(alHead(p3), 10, 11, 14, 15, 6, 7, 12, alTail(p3))
	p5 := xaSimdVccQr2St(alHead(p4), 8, 9, 12, 13, 4, 5, 7, alTail(p4))
	p6 := xaSimdVccQr2St(alHead(p5), 2, 3, 6, 7, 14, 15, 8, alTail(p5))
	p7 := xaSimdVccQr2St(alHead(p6), 10, 11, 14, 15, 6, 7, 7, alTail(p6))
	p8 := xaSimdVccQr2St(alHead(p7), 0, 1, 5, 6, 15, 12, 16, alTail(p7))
	p9 := xaSimdVccQr2St(alHead(p8), 10, 11, 15, 12, 5, 6, 12, alTail(p8))
	p10 := xaSimdVccQr2St(alHead(p9), 2, 3, 7, 4, 13, 14, 16, alTail(p9))
	p11 := xaSimdVccQr2St(alHead(p10), 0, 1, 5, 6, 15, 12, 8, alTail(p10))
	p12 := xaSimdVccQr2St(alHead(p11), 8, 9, 13, 14, 7, 4, 12, alTail(p11))
	p13 := xaSimdVccQr2St(alHead(p12), 10, 11, 15, 12, 5, 6, 7, alTail(p12))
	p14 := xaSimdVccQr2St(alHead(p13), 2, 3, 7, 4, 13, 14, 8, alTail(p13))
	p15 := xaSimdVccQr2St(alHead(p14), 8, 9, 13, 14, 7, 4, 7, alTail(p14))
	return alHead(xaSimdPushN(alHead(p15), alTail(p15), 64))
}

// Load initial vertical ChaCha20 state zmm0..15 from S_INIT + counter zmm30.
// local
func xaSimdVccLoadLp(acc any, w any) any {
	if (w > 15) {
		return acc
	} else if (w == 12) {
		return xaSimdVccLoadLp(xaSimdVmovq64(acc, 2, 12, 30), 13)
	} else {
		return xaSimdVccLoadLp(
			xaSimdZld(acc, w, 4, (1216 + (64 * func() any { if (w > 12) { return (w - 1) }; return w }()))),
			(w + 1),
		)
	}
}

// Feed-forward zmm0..15 += S_INIT + zmm30 and advance zmm30 += zmm31.
// local
func xaSimdVccFfLp(acc any, w any) any {
	if (w > 15) {
		return xaSimdZaddd(acc, 30, 30, 31)
	} else if (w == 12) {
		return xaSimdVccFfLp(xaSimdZaddd(acc, 12, 12, 30), 13)
	} else {
		return xaSimdVccFfLp(
			xaSimdZadddm(
				acc,
				w,
				w,
				4,
				(1216 + (64 * func() any { if (w > 12) { return (w - 1) }; return w }())),
			),
			(w + 1),
		)
	}
}

// Stage 1+2 of 16x16 vertical ChaCha20 dword transpose for word group g=0..3 (uses zmm19..22).
// local
func xaSimdVccTr12(acc any, g any) any {
	if (g > 3) {
		return acc
	} else {
		a := (4 * g)
		b := (a + 1)
		c := (a + 2)
		d := (a + 3)
		a0 := xaSimdZpunpckhdq(
			xaSimdZpunpckldq(xaSimdZpunpckhdq(xaSimdZpunpckldq(acc, 19, a, b), 20, a, b), 21, c, d),
			22,
			c,
			d,
		)
		a1 := xaSimdP5Unpckh(
			xaSimdP5Unpckl(xaSimdP5Unpckh(xaSimdP5Unpckl(a0, a, 19, 21), b, 19, 21), c, 20, 22),
			d,
			20,
			22,
		)
		return xaSimdVccTr12(a1, (g + 1))
	}
}

// Stage 3+4 of 16x16 transpose + XOR/store for residue r=0..3 (uses zmm19..22).
// local
func xaSimdVccTr34(acc any, r any, ks any) any {
	if (r > 3) {
		return acc
	} else {
		a := r
		b := (r + 4)
		c := (r + 8)
		d := (r + 12)
		off := (256 * r)
		a0 := xaSimdZshuf64(
			xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(acc, 19, a, b, 68), 20, a, b, 238), 21, c, d, 68),
			22,
			c,
			d,
			238,
		)
		a1 := xaSimdZshuf64(
			xaSimdZshuf64(xaSimdZshuf64(xaSimdZshuf64(a0, a, 19, 21, 136), b, 19, 21, 221), c, 20, 22, 136),
			d,
			20,
			22,
			221,
		)
		a2 := func() any {
			if alTruthy(ks) {
				return xaSimdZst(
					xaSimdZst(xaSimdZst(xaSimdZst(a1, 4, off, a), 4, (off + 64), b), 4, (off + 128), c),
					4,
					(off + 192),
					d,
				)
			} else {
				x0 := xaSimdZst(xaSimdZxorm(a1, a, a, 6, off), 7, off, a)
				x1 := xaSimdZst(xaSimdZxorm(x0, b, b, 6, (off + 64)), 7, (off + 64), b)
				x2 := xaSimdZst(xaSimdZxorm(x1, c, c, 6, (off + 128)), 7, (off + 128), c)
				return xaSimdZst(xaSimdZxorm(x2, d, d, 6, (off + 192)), 7, (off + 192), d)
			}
		}()
		return xaSimdVccTr34(a2, (r + 1), ks)
	}
}

// Feed-forward, transpose 16 blocks, and XOR to [rdi] (or store keystream to [rsp+0..1023] when ks=t).
// local
func xaSimdVccOut(acc any, ks any) any {
	return xaSimdVccTr34(xaSimdVccTr12(xaSimdVccFfLp(acc, 0), 0), 0, ks)
}

// Unstitched 16-block vertical ChaCha20 batch using r8 as the 10-round counter.
// local
func xaSimdVccBatch(acc any, p any, ks any) any {
	a0 := xaAsm(xaSimdVccLoadLp(acc, 0), movRi(8, 10), label(alCat(p, "_r")))
	a1 := xaAsm(xaSimdVccDround(a0), subRi(8, 1), jcc("ne", alCat(p, "_r")))
	return xaSimdVccOut(a1, ks)
}

// Emit IFMA Poly1305 slice `s` (0..9) of one 1,024 B (2 x 512 B) 4-chunk delayed-carry step.
// local
func xaSimdIfmaSlice(acc any, s any) any {
	k := alMod(s, 5)
	if (k == 0) {
		return xaSimdIfmaMacc(
			xaSimdVpxorq(
				xaSimdVpxorq(xaSimdVpxorq(xaSimdIfmaUnpack(acc, 19, 21, 23, 384), 2, 20, 20, 20), 2, 22, 22, 22),
				2,
				24,
				24,
				24,
			),
			3456,
		)
	} else if (k == 1) {
		return xaSimdIfmaMacc(xaSimdIfmaUnpack(acc, 16, 17, 18, 0), 3136)
	} else if (k == 2) {
		return xaSimdIfmaMacc(xaSimdIfmaUnpack(acc, 16, 17, 18, 128), 2816)
	} else if (k == 3) {
		return xaSimdIfmaMacc(xaSimdIfmaUnpack(acc, 16, 17, 18, 256), 2496)
	} else {
		return xaAsm(xaSimdIfmaCarry(acc, 2), addRi(1, 512))
	}
}

// Emit 10 vertical ChaCha20 double rounds smart-stitched with the 10 slices of 1,024 B IFMA Poly1305.
// local
func xaSimdIfmaStitchedRnds(acc any, r any) any {
	if (r == 10) {
		return acc
	} else {
		return xaSimdIfmaStitchedRnds(xaSimdVccDroundSt(acc, reverse(xaSimdIfmaSlice(nil, r))), (r + 1))
	}
}

// Emit unstitched 1,024 B IFMA Poly1305 (slices 0..9, used for the final pending SEAL batch).
// local
func xaSimdIfmaPoly1024Lp(acc any, s any) any {
	if (s == 10) {
		return acc
	} else {
		return xaSimdIfmaPoly1024Lp(xaSimdIfmaSlice(acc, s), (s + 1))
	}
}

// Horizontally sum all 8 qwords of zmm(16+li) (li=0..2) into [rsp + 1168 + 8*li] via vmovq (zero STLF).
// local
func xaSimdIfmaHsum(acc any, li any) any {
	if (li > 2) {
		return acc
	} else {
		z := (16 + li)
		a0 := xaSimdP5Addq(xaSimdZshuf64(acc, 25, z, z, 238), 2, z, z, 25)
		a1 := xaSimdP5Addq(xaSimdZshuf64(a0, 25, z, z, 85), 2, z, z, 25)
		a2 := xaSimdP5Addq(xaSimdZpshufd(a1, 25, z, 78), 2, z, z, 25)
		a3 := xaAsm(xaSimdVmovqRx(a2, 0, z), movMr(4, (1168 + (8 * li)), 0))
		return xaSimdIfmaHsum(a3, (li + 1))
	}
}

// Scale scalar H_aad (r14, rbx=3, rbp=5) by (r^64)^M (M = [ctx+40]>>10, public) and add into [rsp+1168..1184].
// Uses xmm0..2 to save/restore acc_aad across base squarings (zero stack spills, zero STLF).
// local
func xaSimdIfmaFoldAad(acc any) any {
	a0 := xaAsm(acc, movRm(0, 4, 1056), movRm(8, 0, 24), cmpRi(8, 0), jcc("e", ".Lifma_fin_pack"))
	a1 := xaSimdIfmaSetMul(
		xaSimdIfmaXmul(
			xaSimdXld64(
				xaSimdXld64(
					xaSimdXld64(
						xaSimdXld64(
							xaSimdXld64(
								xaSimdXld64(xaSimdXld64(xaSimdXld64(a0, 16, 4, 3456), 17, 4, 3520), 18, 4, 3584),
								3,
								4,
								3456,
							),
							4,
							4,
							3520,
						),
						5,
						4,
						3584,
					),
					6,
					4,
					3648,
				),
				7,
				4,
				3712,
			),
		),
	)
	a2 := xaSimdVmovqXr(xaAsm(a1, movRi(10, 17592186044415), movRr(0, 14), andRr(0, 10)), 16, 0)
	a3 := xaSimdVmovqXr(
		xaAsm(a2, movRr(0, 14), shrRi(0, 44), movRr(9, 3), shlRi(9, 20), orRr(0, 9), andRr(0, 10)),
		17,
		0,
	)
	a4 := xaSimdVmovqXr(
		xaAsm(a3, movRr(0, 3), shrRi(0, 24), movRr(9, 5), shlRi(9, 40), orRr(0, 9)),
		18,
		0,
	)
	a5 := xaAsm(
		a4,
		xorRr(0, 0),
		movRm(8, 4, 1056),
		movRm(9, 8, 40),
		shrRi(9, 10),
		label(".Lifma_aad_lp"),
		testRi(9, 1),
		jcc("e", ".Lifma_aad_sq"),
	)
	a6 := xaAsm(
		xaSimdIfmaXmul(a5),
		label(".Lifma_aad_sq"),
		xorRr(0, 0),
		shrRi(9, 1),
		jcc("e", ".Lifma_aad_dn"),
	)
	a7 := xaSimdIfmaSetMul(
		xaSimdIfmaXmul(
			xaSimdVmovq64(
				xaSimdVmovq64(
					xaSimdVmovq64(
						xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(a6, 0, 0, 16), 0, 1, 17), 0, 2, 18),
						0,
						16,
						3,
					),
					0,
					17,
					4,
				),
				0,
				18,
				5,
			),
		),
	)
	a8 := xaAsm(
		xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(a7, 0, 16, 0), 0, 17, 1), 0, 18, 2),
		jmp(".Lifma_aad_lp"),
		label(".Lifma_aad_dn"),
	)
	a9 := xaAsm(xaSimdVmovqRx(a8, 0, 16), movRm(8, 4, 1168), addRr(8, 0), movMr(4, 1168, 8))
	a10 := xaAsm(xaSimdVmovqRx(a9, 0, 17), movRm(8, 4, 1176), addRr(8, 0), movMr(4, 1176, 8))
	return xaAsm(xaSimdVmovqRx(a10, 0, 18), movRm(8, 4, 1184), addRr(8, 0), movMr(4, 1184, 8))
}

// Finalize 8-way ZMM IFMA Poly1305: multiply by R_comb, hsum, fold H_aad, carry-propagate -> scalar (r14, rbx=3, rbp=5).
// local
func xaSimdIfmaFinish(acc any) any {
	a0 := xaSimdVpxorq(
		xaSimdVpxorq(
			xaSimdVpxorq(
				xaSimdVpxorq(xaSimdVpxorq(xaSimdVpxorq(acc, 2, 19, 19, 19), 2, 20, 20, 20), 2, 21, 21, 21),
				2,
				22,
				22,
				22,
			),
			2,
			23,
			23,
			23,
		),
		2,
		24,
		24,
		24,
	)
	a1 := xaSimdIfmaFoldAad(xaSimdIfmaHsum(xaSimdIfmaCarry(xaSimdIfmaMacc(a0, 2176), 2), 0))
	return xaAsm(
		a1,
		label(".Lifma_fin_pack"),
		movRm(8, 4, 1168),
		movRm(9, 4, 1176),
		movRm(10, 4, 1184),
		movRi(2, 17592186044415),
		movRi(0, 4398046511103),
		movRr(3, 8),
		shrRi(3, 44),
		andRr(8, 2),
		addRr(9, 3),
		movRr(3, 9),
		shrRi(3, 44),
		andRr(9, 2),
		addRr(10, 3),
		movRr(3, 10),
		shrRi(3, 42),
		andRr(10, 0),
		addRr(8, 3),
		shlRi(3, 2),
		addRr(8, 3),
		movRr(3, 8),
		shrRi(3, 44),
		andRr(8, 2),
		addRr(9, 3),
		movRr(3, 9),
		shrRi(3, 44),
		andRr(9, 2),
		addRr(10, 3),
		movRr(14, 9),
		shlRi(14, 44),
		orRr(14, 8),
		movRr(3, 9),
		shrRi(3, 20),
		movRr(5, 10),
		shlRi(5, 24),
		orRr(3, 5),
		movRr(5, 10),
		shrRi(5, 40),
	)
}

// Initialize horizontal 16-block ChaCha20 ZMM state (zmm16..23, zmm27=0) for the non-IFMA path (preserves r1,r6,r7,r11).
// local
func xaSimdCc16Hsetup(acc any) any {
	a0 := xaSimdLdq(acc, 9, 4, 1056)
	a1 := xaSimdZbcast(
		xaSimdStoreU32s(a0, 0, 1104, []any{1634760805, 857760878, 2036477234, 1797285236}),
		16,
		4,
		1104,
	)
	a2 := xaSimdZbcast(xaSimdZbcast(xaSimdLdq(a1, 0, 9, 0), 17, 0, 0), 18, 0, 16)
	a3 := xaAsm(
		xaSimdLdq(a2, 8, 9, 8),
		movRi(0, 1),
		movMr32(4, 1024, 0),
		movRm32(0, 8, 0),
		movMr32(4, 1028, 0),
		movRm32(0, 8, 4),
		movMr32(4, 1032, 0),
		movRm32(0, 8, 8),
		movMr32(4, 1036, 0),
	)
	a4 := xaSimdZld(
		xaSimdStoreU32s(
			xaSimdZbcast(a3, 19, 4, 1024),
			0,
			1104,
			[]any{0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0},
		),
		24,
		4,
		1104,
	)
	a5 := xaSimdZbcast(
		xaSimdStoreU32s(xaSimdZaddd(a4, 19, 19, 24), 0, 1104, []any{4, 0, 0, 0}),
		24,
		4,
		1104,
	)
	a6 := xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(a5, 20, 19, 24), 21, 20, 24), 22, 21, 24)
	return xaSimdZxor(
		xaSimdZbcast(xaSimdStoreU32s(a6, 0, 1104, []any{16, 0, 0, 0}), 23, 4, 1104),
		27,
		27,
		27,
	)
}

// Prologue + in-leaf block-0 Poly1305 OTK for rt_aead_chacha20_avx512 (3904 B = 61 x 64 B frame, preserves r7 = ctx).
// local
func xaSimdCc16Setup(acc any) any {
	a0 := xaSimdStq(
		xaAsm(acc, label("rt_aead_chacha20_avx512"), push(3), push(5), push(14), subRi(4, 3904)),
		4,
		1056,
		7,
	)
	return xaSimdCc16Mid(
		xaAsm(
			xaSimdLdq(a0, 8, 7, 40),
			cmpRi(8, 960),
			jcc("be", ".Lcz16_small"),
			movRm(2, 7, 64),
			testRr(2, 2),
			jcc("e", ".Lcz16_se"),
			cmpRi(8, 1024),
			jcc("ae", ".Lcz16_open"),
			label(".Lcz16_se"),
			movRm(2, 7, 80),
			testRi(2, 128),
			jcc("e", ".Lcz16_g1"),
			cmpRi(8, 1024),
			jcc("ae", ".Lifma_go"),
			label(".Lcz16_g1"),
			cmpRi(8, 1024),
			jcc("ae", ".Lcz16_vg"),
		),
	)
}

// 961..1023 bytes: the keystream batch (blocks 1..16 at [rsp + 0..1023]) stitched with the GPR block 0, the key and AAD,
// then the shared tail.
// local
func xaSimdCc16Mid(acc any) any {
	a0 := xaSimdCc16Otk(xaSimdCc16BatchG1(xaSimdCc16Hsetup(acc), ".Lcz16_mb", true), 4, 1104)
	return xaAsm(xaSimdCc16Aadio(a0, ".Lcz16_maad"), jmp(".Lcz16_t8_go"))
}

// Load the Poly1305 one-time key r || s from [base + disp]: clamped r0 in r11, r1 and s1 at [rsp + 1064/1072], pad s
// at [rsp + 1040..1055], and h = 0.
// local
func xaSimdCc16Otk(acc any, base any, disp any) any {
	a1 := xaSimdLdq(acc, 11, base, disp)
	a2 := xaSimdLdq(xaAsm(a1, movRi(8, 1152921487695413247), andRr(11, 8)), 9, base, (disp + 8))
	a3 := xaSimdStq(xaAsm(a2, movRi(8, 1152921487695413244), andRr(9, 8)), 4, 1064, 9)
	a4 := xaSimdStq(xaAsm(a3, movRr(10, 9), shrRi(10, 2), addRr(10, 9)), 4, 1072, 10)
	a5 := xaSimdStq(
		xaSimdLdq(xaSimdStq(xaSimdLdq(a4, 8, base, (disp + 16)), 4, 1040, 8), 8, base, (disp + 24)),
		4,
		1048,
		8,
	)
	return xaAsm(a5, xorRr(14, 14), xorRr(3, 3), xorRr(5, 5))
}

// AAD pass (label prefix `p`) and payload state: rsi = in, rdi = out, rcx = ciphertext base (in for open, out for
// seal), remaining length at [rsp + 1080], ciphertext base at [rsp + 1096]; leaves rax = ctx.
// local
func xaSimdCc16Aadio(acc any, p any) any {
	return xaSimdCc16Io(xaSimdPolyBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0, 4, 1056), 1, 0, 16), 6, 0, 24), p))
}

// Payload state only (rsi, rdi, rcx, [rsp + 1080], [rsp + 1096] as above); leaves rax = ctx.
// local
func xaSimdCc16Io(acc any) any {
	a2 := xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0, 4, 1056), 6, 0, 32), 7, 0, 48), 8, 0, 40)
	return xaSimdStq(
		xaAsm(
			xaSimdLdq(xaAsm(xaSimdStq(a2, 4, 1080, 8), movRr(1, 7)), 8, 0, 64),
			testRr(8, 8),
			cmovcc("ne", 1, 6),
		),
		4,
		1096,
		1,
	)
}

// in_len <= 960: one keystream batch with lane 15 counter 16 -> 0, so blocks 1..15 land at [rsp + 0..959] and
// block 0 (the OTK) at [rsp + 960..1023]; then the AAD pass and the shared tail (zero scalar block-0 call).
// local
func xaSimdCc16Small(acc any) any {
	a0 := xaSimdZst(xaSimdCc16Hsetup(xaAsm(acc, label(".Lcz16_small"))), 4, 1104, 27)
	a1 := xaSimdZxor(xaSimdZld(xaAsm(a0, movRi(0, 16), movMr32(4, 1152, 0)), 24, 4, 1104), 22, 22, 24)
	a2 := xaSimdCc16Aadio(xaSimdCc16Otk(xaSimdCc16Batch(a1, ".Lcz16_bs", true), 4, 960), ".Lcz16_saad")
	return xaAsm(xaSimdLdq(a2, 0, 4, 1080), cmpRi(0, 0), jcc("e", ".Lcz16_hr"), jmp(".Lcz16_t8_go"))
}

// local
func xaSimdCc16Adv(acc any) any {
	return xaSimdStq(
		xaAsm(xaSimdLdq(xaAsm(acc, addRi(6, 1024), addRi(7, 1024)), 0, 4, 1080), subRi(0, 1024)),
		4,
		1080,
		0,
	)
}

// Stitched IFMA bulk seal path (invoked when flags&128 and in_len >= 1024; the open hashing loop is shared).
// local
func xaSimdCc16IfmaPath(acc any) any {
	a0 := xaSimdCc16IfmaB0(xaSimdVccInit(xaSimdCc16Io(xaAsm(acc, label(".Lifma_go")))), ".Lifma_k", nil)
	a2 := xaSimdIfmaPolyInit(xaSimdCc16OtkAad(a0, ".Lifma_aad"))
	a3 := xaAsm(
		xaSimdLdq(
			xaAsm(xaSimdZaddd(xaSimdZld(a2, 30, 4, 3840), 30, 30, 31), label(".Lifma_lp")),
			0,
			4,
			1080,
		),
		cmpRi(0, 1024),
		jcc("b", ".Lifma_lpend"),
	)
	a4 := xaAsm(
		xaSimdCc16Adv(xaSimdVccOut(xaSimdIfmaStitchedRnds(xaSimdVccLoadLp(a3, 0), 0), nil)),
		jmp(".Lifma_lp"),
		label(".Lifma_lpend"),
	)
	a5 := xaSimdIfmaPoly1024Lp(xaAsm(a4, label(".Lifma_ohash")), 0)
	a6 := xaSimdIfmaFinish(xaSimdCc16More(a5, ".Lifma_ohash"))
	a7 := xaAsm(xaSimdLdq(a6, 0, 4, 1080), cmpRi(0, 0), jcc("e", ".Lcz16_hr"))
	return xaAsm(xaSimdVccBatch(a7, ".Lifma_bt", true), jmp(".Lcz16_t8_go"))
}

// IFMA batch 0 (in_len >= 1024, label prefix `p`): vertical 16-block ChaCha20 rounds stitched 1:1 with the GPR block-0
// double rounds (independent integer and vector pipes), so the Poly1305 key costs no extra latency. Seal (`ks` nil)
// XORs [rsi] -> [rdi] and advances (its ciphertext hashing lags one batch); open (`ks` t) keeps the keystream at
// [rsp + 0..1023]. Block 0 lands at [rsp + 1104..1135].
// local
func xaSimdCc16IfmaB0(acc any, p any, ks any) any {
	a0 := xaAsm(xaSimdG1Init(xaSimdVccLoadLp(acc, 0), 1056, 1104), label(alCat(p, "_r")))
	a1 := xaSimdMerge2(a0, reverse(xaSimdG1Dround(nil, 1104)), reverse(xaSimdVccDround(nil)))
	a2 := xaSimdG1Fin(
		xaAsm(xaSimdGm(a1, []any{131}, 5, 4, 1152, []any{1}), jcc("ne", alCat(p, "_r"))),
		1056,
		1104,
	)
	if alTruthy(ks) {
		return xaSimdVccOut(a2, true)
	} else {
		return xaSimdCc16Adv(xaSimdVccOut(xaAsm(a2, movRm(6, 7, 32), movRm(7, 7, 48)), nil))
	}
}

// rsi = in, rdi = out (rax = ctx).
// local
func xaSimdCc16Inout(acc any) any {
	return xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0, 4, 1056), 6, 0, 32), 7, 0, 48)
}

// Jump to `lbl` while rcx is below the ciphertext base + (in_len & -1024), the end of the whole 1024-byte batches.
// local
func xaSimdCc16More(acc any, lbl any) any {
	return xaAsm(
		xaSimdAddqM(xaAsm(xaSimdLdq(xaSimdLdq(acc, 0, 4, 1056), 0, 0, 40), andRi(0, -1024)), 0, 4, 1096),
		cmpRr(1, 0),
		jcc("b", lbl),
	)
}

// Open, in_len >= 1024: block 0 stitched into a keystream batch kept at [rsp + 0..1023] (blocks 1..16), the key and the
// AAD, then every whole ciphertext batch is hashed from the input (IFMA at .Lifma_ohash, else 8-way vpmuludq) and the
// tail at .Lcz16_hr. [rsp + 1080] = 0 routes both finishes to .Lcz16_hr; nothing is written before .Lcz16_dec (rsi and
// rdi are still reloaded with in and out, so even the statically reachable seal-tail XOR only names the output).
// local
func xaSimdCc16Open(acc any) any {
	a0 := xaAsm(
		xaSimdCc16Io(xaAsm(acc, label(".Lcz16_open"))),
		movRm(2, 0, 80),
		testRi(2, 128),
		jcc("e", ".Lcz16_ovp"),
	)
	a1 := xaSimdCc16OtkAad(xaSimdCc16IfmaB0(xaSimdVccInit(a0), ".Lifma_ok", true), ".Lifma_oaad")
	a2 := xaAsm(
		xaSimdStq(xaAsm(xaSimdCc16Inout(xaSimdIfmaPolyInit(a1)), xorRr(0, 0)), 4, 1080, 0),
		jmp(".Lifma_ohash"),
		label(".Lcz16_ovp"),
	)
	a3 := xaSimdCc16OtkAad(xaSimdCc16BatchG1(xaSimdCc16Hsetup(a2), ".Lcz16_og", true), ".Lcz16_oaad")
	a4 := xaSimdP5Steps(
		xaSimdP5Addchunk(xaSimdP5LoadState(xaSimdP5Init(xaSimdCc16Inout(a3)), 2112, 2432)),
		7,
	)
	a5 := xaAsm(
		xaSimdStq(xaAsm(xaSimdP5StoreH(a4), xorRr(0, 0)), 4, 1080, 0),
		jmp(".Lcz16_ohc"),
		label(".Lcz16_ohb"),
	)
	a6 := xaAsm(xaSimdP5StoreH(xaSimdP5Steps(xaSimdP5LoadState(a5, 2112, 2432), 8)), label(".Lcz16_ohc"))
	return xaAsm(xaSimdCc16More(a6, ".Lcz16_ohb"), jmp(".Lcz16_pfin"))
}

// XOR n x 64 bytes at [rsi] with the keystream at [rsp + 0..] into [rdi] through zmm24 (each load precedes its store,
// so in == out is safe).
// local
func xaSimdKsXor(acc any, i any, n any) any {
	if (i >= n) {
		return acc
	} else {
		o := (64 * i)
		return xaSimdKsXor(
			xaSimdZst(xaSimdZxorm(xaSimdZld(acc, 24, 6, o), 24, 24, 4, o), 7, o, 24),
			(i + 1),
			n,
		)
	}
}

// Entry label `p`: XOR the [rsp + rem] remaining bytes at [rsi] with the keystream at [rsp + ks] into [rdi], 8 then 1
// bytes at a time, then fall through to label `done` (clobbers rax, rdx, r9, r10; in == out safe).
// local
func xaSimdKsTail(acc any, p any, rem any, ks any, done any) any {
	a0 := xaAsm(
		xaSimdLdq(xaAsm(acc, label(p)), 0, 4, rem),
		movRr(9, 4),
		addRi(9, ks),
		label(alCat(p, "8")),
		cmpRi(0, 8),
		jcc("b", alCat(p, "1")),
		movRm(10, 6, 0),
	)
	return xaAsm(
		xaSimdXorqM(a0, 10, 9, 0),
		movMr(7, 0, 10),
		addRi(6, 8),
		addRi(7, 8),
		addRi(9, 8),
		subRi(0, 8),
		jmp(alCat(p, "8")),
		label(alCat(p, "1")),
		cmpRi(0, 0),
		jcc("e", done),
		label(alCat(p, "1l")),
		movzxRm8(10, 6, 0),
		movzxRm8(2, 9, 0),
		xorRr(10, 2),
		movMr8(7, 0, 10),
		addRi(6, 1),
		addRi(7, 1),
		addRi(9, 1),
		subRi(0, 1),
		jcc("ne", alCat(p, "1l")),
		label(done),
	)
}

// Open after its tag verified: XOR the input into the output. The first 1024 bytes (or a whole input below 1024 bytes)
// use the keystream kept at [rsp + 0..1023]; later batches continue at counter 17 (vertical when IFMA set up the open,
// else horizontal) and the tail goes through [rsp + 0..1023] again. Returns 1 through .Lcz16_ex.
// local
func xaSimdCc16Dec(acc any) any {
	a0 := xaAsm(
		xaSimdLdq(xaSimdCc16Io(xaAsm(acc, label(".Lcz16_dec"))), 8, 4, 1080),
		cmpRi(8, 1024),
		jcc("b", ".Lcz16_dt"),
	)
	a1 := xaAsm(
		xaSimdCc16Adv(xaSimdKsXor(a0, 0, 16)),
		movRm(0, 4, 1056),
		movRm(0, 0, 80),
		testRi(0, 128),
		jcc("ne", ".Lcz16_dv"),
	)
	a2 := xaSimdZaddd(
		xaSimdZaddd(xaSimdZaddd(xaSimdZaddd(xaSimdCc16Hsetup(a1), 19, 19, 23), 20, 20, 23), 21, 21, 23),
		22,
		22,
		23,
	)
	a3 := xaAsm(
		xaSimdLdq(xaAsm(a2, label(".Lcz16_dhl")), 0, 4, 1080),
		cmpRi(0, 1024),
		jcc("b", ".Lcz16_dht"),
	)
	a4 := xaAsm(
		xaSimdCc16Adv(xaSimdCc16Batch(a3, ".Lcz16_dhb", nil)),
		jmp(".Lcz16_dhl"),
		label(".Lcz16_dht"),
		cmpRi(0, 0),
		jcc("e", ".Lcz16_dok"),
	)
	a5 := xaAsm(xaSimdCc16Batch(a4, ".Lcz16_dhk", true), jmp(".Lcz16_dt"), label(".Lcz16_dv"))
	a6 := xaSimdZaddd(
		xaSimdZld(xaSimdZbcastd(xaSimdStoreU32s(a5, 0, 3800, []any{16}), 31, 4, 3800), 30, 4, 3840),
		30,
		30,
		31,
	)
	a7 := xaAsm(
		xaSimdLdq(xaAsm(a6, label(".Lcz16_dvl")), 0, 4, 1080),
		cmpRi(0, 1024),
		jcc("b", ".Lcz16_dvt"),
	)
	a8 := xaAsm(
		xaSimdCc16Adv(xaSimdVccBatch(a7, ".Lcz16_dvb", nil)),
		jmp(".Lcz16_dvl"),
		label(".Lcz16_dvt"),
		cmpRi(0, 0),
		jcc("e", ".Lcz16_dok"),
	)
	a9 := xaSimdKsTail(xaSimdVccBatch(a8, ".Lcz16_dvk", true), ".Lcz16_dt", 1080, 0, ".Lcz16_dok")
	return xaAsm(a9, movRi(8, 1), jmp(".Lcz16_ex"))
}

// local
func xaSimdCc16Body(acc any) any {
	a4 := xaAsm(acc, label(".Lcz16_vg"))
	a5 := xaSimdP5StoreH(
		xaSimdP5Steps(
			xaSimdP5Addchunk(
				xaSimdP5LoadState(
					xaSimdP5Init(
						xaSimdCc16OtkAad(
							xaSimdCc16Adv(xaSimdCc16BatchG1(xaSimdCc16Hsetup(xaSimdCc16Io(a4)), ".Lcz16_g1b", nil)),
							".Lcz16_vaad",
						),
					),
					2112,
					2432,
				),
			),
			7,
		),
	)
	a6 := xaAsm(
		xaSimdLdq(xaAsm(a5, label(".Lcz16_lp")), 0, 4, 1080),
		cmpRi(0, 1024),
		jcc("b", ".Lcz16_pfin"),
	)
	a7 := xaAsm(
		xaSimdP5StoreH(
			xaSimdP5Steps(
				xaSimdP5LoadState(xaSimdCc16Adv(xaSimdCc16Batch(a6, ".Lcz16_b1", nil)), 2112, 2432),
				8,
			),
		),
		jmp(".Lcz16_lp"),
	)
	a7b := xaAsm(xaSimdP5Finish(xaAsm(a7, label(".Lcz16_pfin"))), jmp(".Lcz16_tail"))
	a7c := xaSimdCc16Small(xaSimdCc16IfmaPath(a7b))
	a8 := xaAsm(
		xaSimdLdq(xaAsm(xaSimdCc16Open(a7c), label(".Lcz16_tail")), 0, 4, 1080),
		cmpRi(0, 0),
		jcc("e", ".Lcz16_hr"),
	)
	a8b := xaAsm(
		xaSimdCc16Batch(a8, ".Lcz16_bt", true),
		label(".Lcz16_t8_go"),
		movRm(0, 4, 1056),
		movRm(8, 0, 64),
		testRr(8, 8),
		jcc("ne", ".Lcz16_hr"),
	)
	a10 := xaSimdKsTail(a8b, ".Lcz16_txor", 1080, 0, ".Lcz16_hr")
	a11 := xaSimdLdq(xaSimdAddqM(xaSimdLdq(xaSimdLdq(a10, 0, 4, 1056), 6, 0, 40), 6, 4, 1096), 0, 4, 1056)
	a12 := xaSimdPolyBuf(xaAsm(a11, subRr(6, 1)), ".Lcz16_ct")
	a13 := xaSimdLdq(xaSimdStq(xaSimdLdq(xaSimdLdq(a12, 0, 4, 1056), 8, 0, 24), 4, 1024, 8), 8, 0, 40)
	return xaSimdPolyBlk(xaSimdStq(a13, 4, 1032, 8), 4, 1024)
}

// local
func xaRtAeadChacha20Avx512Onto(acc any) any {
	a0 := xaSimdCc16Body(xaSimdCc16Setup(acc))
	a1 := xaSimdAdcRi8(xaAsm(a0, movRr(8, 14), addRi(8, 5), movRr(9, 3)), 9, 0)
	a2 := xaAsm(xaSimdAdcRi8(a1, 5, 0), shrRi(5, 2), cmovcc("ne", 14, 8), cmovcc("ne", 3, 9))
	a3 := xaSimdAdcqM(xaSimdAddqM(a2, 14, 4, 1040), 3, 4, 1048)
	a4 := xaSimdLdq(xaSimdLdq(xaSimdLdq(a3, 0, 4, 1056), 2, 0, 56), 8, 0, 64)
	a5 := xaAsm(
		xaSimdStq(xaSimdStq(xaAsm(a4, testRr(8, 8), jcc("ne", ".Lcz16_chk")), 2, 0, 14), 2, 8, 3),
		movRi(8, 1),
		jmp(".Lcz16_ex"),
		label(".Lcz16_chk"),
	)
	a6 := xaAsm(
		xaSimdXorqM(xaSimdXorqM(a5, 14, 2, 0), 3, 2, 8),
		xorRr(8, 8),
		orRr(14, 3),
		jcc("e", ".Lcz16_dec"),
	)
	a8 := xaSimdWipe64(xaSimdZxor(xaAsm(a6, label(".Lcz16_ex")), 0, 0, 0), 0, 61)
	a9 := xaSimdZeroHiZmms(xaSimdVzeroall(a8), 16, 31)
	return xaSimdCc16Dec(
		xaAsm(
			a9,
			movRr(0, 8),
			xorRr(11, 11),
			xorRr(10, 10),
			xorRr(9, 9),
			xorRr(8, 8),
			xorRr(2, 2),
			xorRr(1, 1),
			xorRr(6, 6),
			xorRr(7, 7),
			addRi(4, 3904),
			pop(14),
			pop(5),
			pop(3),
			ret(),
		),
	)
}

// Load and bswap 4x4 message qwords from [r14] into ymm0..3 and store W[0..15]+K[0..15] to [rsp+0..127].
// local
func xaSimdSha512Load(acc any, i any) any {
	if (i > 3) {
		return acc
	} else {
		off := (32 * i)
		a0 := xaSimdYpshufb(xaSimdYld64(acc, i, 14, off), i, i, 15)
		a1 := xaSimdYst64(xaSimdYpaddqm(a0, 4, i, 15, off), 4, off, 4)
		return xaSimdSha512Load(a1, (i + 1))
	}
}

// Compute 4-word schedule step `s` (0..3) into ring ymm(s) and W+K into ymm4 (caller stores ymm4 after round 4s+3).
// local
func xaSimdSha512Sched4(acc any, s any) any {
	y0 := alMod(s, 4)
	y1 := alMod((s + 1), 4)
	y2 := alMod((s + 2), 4)
	y3 := alMod((s + 3), 4)
	off := (32 * s)
	a0 := xaSimdYalignq(xaSimdYalignq(acc, 4, y1, y0, 1), 5, y3, y2, 1)
	a1 := xaSimdYtern(
		xaSimdYsrlq(xaSimdYprorq(xaSimdYprorq(a0, 1, 6, 4, 1), 1, 7, 4, 8), 1, 8, 4, 7),
		1,
		6,
		7,
		8,
		150,
	)
	a2 := xaSimdYpaddq(xaSimdYpaddq(a1, y0, y0, 5), y0, y0, 6)
	a3 := xaSimdYext128(a2, 4, y3, 1)
	a4 := xaSimdXpaddq(
		xaSimdYtern(
			xaSimdYsrlq(xaSimdYprorq(xaSimdYprorq(a3, 0, 6, 4, 19), 0, 7, 4, 61), 0, 8, 4, 6),
			0,
			6,
			7,
			8,
			150,
		),
		6,
		6,
		y0,
	)
	a5 := xaSimdYext128(
		xaSimdYtern(
			xaSimdYsrlq(xaSimdYprorq(xaSimdYprorq(a4, 0, 7, 6, 19), 0, 8, 6, 61), 0, 9, 6, 6),
			0,
			7,
			8,
			9,
			150,
		),
		5,
		y0,
		1,
	)
	a6 := xaSimdYins128(xaSimdXpaddq(a5, 7, 7, 5), y0, 6, 7, 1)
	return xaSimdYpaddqm(a6, 4, y0, 15, off)
}

// 22-ALU zero-interference SHA-512 round: Ch(e,f,g) in r12, Sigma1(e) in r10, Sigma0(a) in r13, and carried
// Maj(a,b,c) = ((a^b)&(b^c))^b in (ab, bc) run in parallel with zero register reuse between the e and a paths.
// local
func xaSimdSha512Rnd(acc any, t any, sv any, bc any, ab any) any {
	a := nth(0, sv)
	b := nth(1, sv)
	c := nth(2, sv)
	d := nth(3, sv)
	e := nth(4, sv)
	f := nth(5, sv)
	g := nth(6, sv)
	h := nth(7, sv)
	a0 := xaAsm(xaSimdAddqM(acc, h, 4, (8 * t)), movRr(12, f), xorRr(12, g))
	a1 := xaSimdRorx(xaSimdRorx(a0, 10, e, 14), 11, e, 18)
	a2 := xaAsm(a1, andRr(12, e), xorRr(10, 11))
	a3 := xaAsm(
		xaSimdRorx(a2, 11, e, 41),
		xorRr(12, g),
		xorRr(10, 11),
		addRr(h, 12),
		addRr(h, 10),
		addRr(d, h),
	)
	a4 := xaSimdRorx(xaSimdRorx(a3, 13, a, 28), 11, a, 34)
	a5 := xaAsm(a4, movRr(ab, a), xorRr(ab, b), xorRr(13, 11))
	a6 := xaAsm(
		xaSimdRorx(a5, 11, a, 39),
		andRr(bc, ab),
		xorRr(13, 11),
		xorRr(bc, b),
		addRr(13, bc),
		addRr(h, 13),
	)
	return a6
}

// local
func xaSimdSha512Rot(sv any) any {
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

// local
func xaSimdPushN(acc any, xs any, n any) any {
	if ((n == 0) || (xs == nil)) {
		return alCons(acc, xs)
	} else {
		return xaSimdPushN(alCons(alHead(xs), acc), alTail(xs), (n - 1))
	}
}

// local
func xaSimdInterleave(acc any, r any, v any) any {
	if ((r == nil) && (v == nil)) {
		return acc
	} else {
		pr := xaSimdPushN(acc, r, 4)
		pv := xaSimdPushN(alHead(pr), v, 1)
		return xaSimdInterleave(alHead(pv), alTail(pr), alTail(pv))
	}
}

// Emit 16 SHA-512 rounds (4 groups of 4); when `sched` is true, interleave `sched4(s)` and store W+K to [rsp+32s].
// local
func xaSimdSha51216(acc any, s any, sv any, bc any, ab any, sched any) any {
	if (s > 3) {
		return acc
	} else {
		t0 := (4 * s)
		sv1 := xaSimdSha512Rot(sv)
		sv2 := xaSimdSha512Rot(sv1)
		sv3 := xaSimdSha512Rot(sv2)
		sv4 := xaSimdSha512Rot(sv3)
		r := reverse(
			xaSimdSha512Rnd(
				xaSimdSha512Rnd(
					xaSimdSha512Rnd(xaSimdSha512Rnd(nil, t0, sv, bc, ab), (t0 + 1), sv1, ab, bc),
					(t0 + 2),
					sv2,
					bc,
					ab,
				),
				(t0 + 3),
				sv3,
				ab,
				bc,
			),
		)
		v := func() any { if alTruthy(sched) { return reverse(xaSimdSha512Sched4(nil, s)) }; return nil }()
		a1 := xaSimdInterleave(acc, r, v)
		a2 := func() any { if alTruthy(sched) { return xaSimdYst64(a1, 4, (32 * s), 4) }; return a1 }()
		return xaSimdSha51216(a2, (s + 1), sv4, bc, ab, sched)
	}
}

// local
func xaSimdSha512Loadst(acc any, regs any, i any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaSimdSha512Loadst(xaSimdLdq(acc, alHead(regs), 14, (8 * i)), alTail(regs), (i + 1))
	}
}

// Davies-Meyer feed-forward keeping updated H[0..7] live in sv registers (zero reload / store-forwarding stall).
// local
func xaSimdSha512Addkeep(acc any, regs any, i any) any {
	if (regs == nil) {
		return acc
	} else {
		r := alHead(regs)
		off := (8 * i)
		return xaSimdSha512Addkeep(xaSimdStq(xaSimdAddqM(acc, r, 14, off), 14, off, r), alTail(regs), (i + 1))
	}
}

// local
func xaSimdWipe32(acc any, off any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaSimdWipe32(xaSimdYst64(acc, 4, off, 0), (off + 32), (n - 1))
	}
}

// Emit `rt_sha512_blocks_avx512(rdi = st, rsi = blk, rdx = nblocks, rcx = kp) -> rax = 1`.
// local
func xaRtSha512Avx512Onto(acc any) any {
	sv := []any{0, 3, 1, 2, 6, 7, 8, 9}
	a0 := xaAsm(
		acc,
		label("rt_sha512_blocks_avx512"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 232),
		movRr(15, 1),
	)
	a1 := xaAsm(
		xaSimdStq(xaSimdStq(xaSimdStq(a0, 4, 160, 7), 4, 168, 6), 4, 176, 2),
		movRr(10, 15),
		addRi(10, 640),
		movMr(4, 184, 10),
	)
	a2 := xaSimdYld64(
		xaSimdStoreU32s(
			a1,
			0,
			128,
			[]any{67438087, 66051, 202182159, 134810123, 67438087, 66051, 202182159, 134810123},
		),
		15,
		4,
		128,
	)
	a3 := xaSimdSha512Loadst(xaAsm(a2, movRm(14, 4, 160)), sv, 0)
	a4 := xaAsm(a3, label(".Lsha512z_blk"), movRm(14, 4, 168))
	a5 := xaAsm(
		xaSimdSha512Load(a4, 0),
		addRi(14, 128),
		movMr(4, 168, 14),
		movRr(5, 3),
		xorRr(5, 1),
		addRi(15, 128),
		label(".Lsha512z_r16"),
	)
	a6 := xaAsm(
		xaSimdSha51216(a5, 0, sv, 5, 14, true),
		addRi(15, 128),
		movRm(10, 4, 184),
		cmpRr(15, 10),
		jcc("b", ".Lsha512z_r16"),
	)
	a7 := xaSimdSha512Addkeep(
		xaAsm(xaSimdSha51216(a6, 0, sv, 5, 14, nil), subRi(15, 640), movRm(14, 4, 160)),
		sv,
		0,
	)
	a8 := xaAsm(
		a7,
		movRm(10, 4, 176),
		subRi(10, 1),
		movMr(4, 176, 10),
		jcc("ne", ".Lsha512z_blk"),
		vpxorYyy(0, 0, 0),
	)
	return xaAsm(
		xaSimdVzeroall(xaSimdWipe32(a8, 0, 7)),
		xorRr(10, 10),
		xorRr(11, 11),
		xorRr(9, 9),
		xorRr(8, 8),
		xorRr(7, 7),
		xorRr(6, 6),
		xorRr(2, 2),
		xorRr(1, 1),
		movRi(0, 1),
		addRi(4, 232),
		pop(15),
		pop(14),
		pop(13),
		pop(12),
		pop(5),
		pop(3),
		ret(),
	)
}

// local
func xaSimdRkStep(acc any, dst any, src any, rcon any, shuf any, off any) any {
	a1 := xaSimdAeskeygen(acc, 1, src, rcon)
	a2 := xaAsm(a1, pshufdXxi(1, 1, shuf), movdqaXx(2, dst))
	a3 := xaAsm(xaSimdPslldq(a2, 2, 4), pxorXx(dst, 2))
	a4 := xaAsm(xaSimdPslldq(a3, 2, 4), pxorXx(dst, 2))
	return xaAsm(xaSimdPslldq(a4, 2, 4), pxorXx(dst, 2), pxorXx(dst, 1), movdquMx(4, off, dst))
}

// local
func xaSimdAes256ExpLp(acc any, rcons any, off any) any {
	a1 := xaSimdRkStep(acc, 0, 3, alHead(rcons), 255, off)
	if (alTail(rcons) == nil) {
		return a1
	} else {
		return xaSimdAes256ExpLp(xaSimdRkStep(a1, 3, 0, 0, 170, (off + 16)), alTail(rcons), (off + 32))
	}
}

// Expand AES-256 key at `[base + disp]` into `[rsp + 0..239]`.
// local
func xaSimdAes256Expand(acc any, base any, disp any) any {
	return xaSimdAes256ExpLp(
		xaAsm(
			acc,
			movdquXm(0, base, disp),
			movdquXm(3, base, (disp + 16)),
			movdquMx(4, 0, 0),
			movdquMx(4, 16, 3),
		),
		[]any{1, 2, 4, 8, 16, 32, 64},
		32,
	)
}

// local
func xaSimdEnc1Lp(acc any, blk any, off any) any {
	if (off == 224) {
		return xaSimdAesenclast(xaAsm(acc, movdquXm(15, 4, 224)), blk, 15)
	} else {
		return xaSimdEnc1Lp(xaSimdAesenc(xaAsm(acc, movdquXm(15, 4, off)), blk, 15), blk, (off + 16))
	}
}

// local
func xaSimdEnc1(acc any, blk any) any {
	return xaSimdEnc1Lp(xaAsm(acc, movdquXm(15, 4, 0), pxorXx(blk, 15)), blk, 16)
}

// local
func xaSimdEnc4Lp(acc any, off any) any {
	if (off == 224) {
		a0 := xaAsm(acc, movdquXm(15, 4, 224))
		a1 := xaSimdAesenclast(xaSimdAesenclast(a0, 0, 15), 1, 15)
		return xaSimdAesenclast(xaSimdAesenclast(a1, 2, 15), 3, 15)
	} else {
		a0 := xaAsm(acc, movdquXm(15, 4, off))
		a1 := xaSimdAesenc(xaSimdAesenc(a0, 0, 15), 1, 15)
		return xaSimdEnc4Lp(xaSimdAesenc(xaSimdAesenc(a1, 2, 15), 3, 15), (off + 16))
	}
}

// local
func xaSimdEnc4(acc any) any {
	return xaSimdEnc4Lp(
		xaAsm(acc, movdquXm(15, 4, 0), pxorXx(0, 15), pxorXx(1, 15), pxorXx(2, 15), pxorXx(3, 15)),
		16,
	)
}

// Two-step Montgomery POLYVAL reduction: dst = mont_red(lo, hi) with POLY at xmm7 (`low64 = 0xC200000000000000`).
// Clobbers lo, hi, t.
// local
func xaSimdPvRed(acc any, dst any, lo any, hi any, t any) any {
	a0 := xaSimdPclmul(xaAsm(acc, movdqaXx(t, lo)), t, 7, 0)
	a1 := xaAsm(a0, pshufdXxi(lo, lo, 78), pxorXx(lo, t))
	a2 := xaSimdPclmul(xaAsm(a1, movdqaXx(t, lo)), t, 7, 0)
	return xaAsm(a2, pshufdXxi(lo, lo, 78), pxorXx(hi, lo), pxorXx(hi, t), movdqaXx(dst, hi))
}

// Single-block POLYVAL multiply: dst = polyval_mul(a, b) (xmm7 = POLY, clobbers xmm0..xmm4).
// local
func xaSimdPvMul(acc any, dst any, a any, b any) any {
	a0 := xaSimdPclmul(xaAsm(acc, movdqaXx(0, a)), 0, b, 0)
	a1 := xaSimdPclmul(xaAsm(a0, movdqaXx(1, a)), 1, b, 17)
	a2 := xaSimdPclmul(
		xaAsm(a1, pshufdXxi(2, a, 78), pxorXx(2, a), pshufdXxi(3, b, 78), pxorXx(3, b)),
		2,
		3,
		0,
	)
	a3 := xaAsm(a2, pxorXx(2, 0), pxorXx(2, 1), movdqaXx(3, 2))
	a4 := xaAsm(xaSimdPslldq(a3, 3, 8), pxorXx(0, 3))
	a5 := xaAsm(xaSimdEmit(a4, []any{102, 15, 115, 218, 8}), pxorXx(1, 2))
	return xaSimdPvRed(a5, dst, 0, 1, 4)
}

// Accumulate one Karatsuba term `(blk * [rsp+hoff])` into lo=xmm12, hi=xmm13, mid=xmm14 (`first` initializes).
// local
func xaSimdPvAcc(acc any, blk any, hoff any, moff any, first any) any {
	a0 := xaSimdPclmul(xaAsm(acc, movdquXm(4, 4, hoff), movdqaXx(5, blk)), 5, 4, 0)
	a1 := xaSimdPclmul(xaAsm(a0, movdqaXx(6, blk)), 6, 4, 17)
	a2 := xaSimdPclmul(xaAsm(a1, movdquXm(4, 4, moff), pshufdXxi(15, blk, 78), pxorXx(15, blk)), 15, 4, 0)
	if alTruthy(first) {
		return xaAsm(a2, movdqaXx(12, 5), movdqaXx(13, 6), movdqaXx(14, 15))
	} else {
		return xaAsm(a2, pxorXx(12, 5), pxorXx(13, 6), pxorXx(14, 15))
	}
}

// Finish Karatsuba fold of xmm12/13/14 and 2-step Montgomery reduction into xmm10.
// local
func xaSimdPvFold4(acc any) any {
	a0 := xaAsm(acc, pxorXx(14, 12), pxorXx(14, 13), movdqaXx(4, 14))
	a1 := xaAsm(xaSimdPslldq(a0, 4, 8), pxorXx(12, 4))
	a2 := xaAsm(xaSimdEmit(a1, []any{102, 65, 15, 115, 222, 8}), pxorXx(13, 14))
	return xaSimdPvRed(a2, 10, 12, 13, 4)
}

// 4-lane ZMM POLYVAL multiply-accumulate of `src` by H-quad `qreg` into lo=zmm8, hi=zmm9, mid=zmm14 (`first` initializes).
// local
func xaSimdZpvAcc(acc any, src any, qreg any, first any) any {
	if alTruthy(first) {
		a0 := xaSimdZclmul(xaSimdZclmul(acc, 8, src, qreg, 0), 9, src, qreg, 17)
		a1 := xaSimdZclmul(xaSimdZclmul(a0, 14, src, qreg, 1), 12, src, qreg, 16)
		return xaSimdZxor(a1, 14, 14, 12)
	} else {
		a0 := xaSimdZclmul(xaSimdZclmul(acc, 11, src, qreg, 0), 12, src, qreg, 17)
		a1 := xaSimdZxor(xaSimdZxor(a0, 8, 8, 11), 9, 9, 12)
		a2 := xaSimdZclmul(xaSimdZclmul(a1, 11, src, qreg, 1), 12, src, qreg, 16)
		return xaSimdZtern(a2, 14, 11, 12, 150)
	}
}

// Fold zmm14 into zmm8/zmm9, 2-step ZMM Montgomery reduce by zmm26 (POLY), horizontal XOR 4 lanes into xmm10.
// local
func xaSimdZpvFold(acc any) any {
	a0 := xaSimdZsrldq(xaSimdZslldq(acc, 12, 14, 8), 14, 14, 8)
	a1 := xaSimdZxor(xaSimdZxor(a0, 8, 8, 12), 9, 9, 14)
	a2 := xaSimdZxor(xaSimdZpshufd(xaSimdZclmul(a1, 12, 8, 26, 0), 8, 8, 78), 8, 8, 12)
	a3 := xaSimdZtern(xaSimdZpshufd(xaSimdZclmul(a2, 12, 8, 26, 0), 8, 8, 78), 9, 8, 12, 150)
	a4 := xaSimdZxor(xaSimdZshuf64(a3, 12, 9, 9, 238), 9, 9, 12)
	a5 := xaSimdZxor(xaSimdZshuf64(a4, 12, 9, 9, 85), 9, 9, 12)
	a6 := xaSimdZxor(a5, 14, 14, 14)
	return xaSimdXxor(a6, 10, 9, 14)
}

// ZMM lane-wise `dst = a * h` (dst != a, h; h in all lanes, POLY in zmm26; clobbers zmm11, zmm12, zmm14).
// local
func xaSimdZpvMul(acc any, dst any, a any, h any) any {
	a0 := xaSimdZclmul(xaSimdZclmul(acc, 11, a, h, 0), dst, a, h, 17)
	a1 := xaSimdZxor(xaSimdZclmul(xaSimdZclmul(a0, 14, a, h, 1), 12, a, h, 16), 14, 14, 12)
	a2 := xaSimdZxor(
		xaSimdZxor(xaSimdZsrldq(xaSimdZslldq(a1, 12, 14, 8), 14, 14, 8), 11, 11, 12),
		dst,
		dst,
		14,
	)
	a3 := xaSimdZxor(xaSimdZpshufd(xaSimdZclmul(a2, 12, 11, 26, 0), 11, 11, 78), 11, 11, 12)
	return xaSimdZtern(xaSimdZpshufd(xaSimdZclmul(a3, 12, 11, 26, 0), 11, 11, 78), dst, 11, 12, 150)
}

// Emit POLYVAL pass over `rcx` bytes at `rsi` into `xmm10`: 16-block ZMM VPCLMULQDQ when flags&64 and len>=256,
// then 4-block XMM PCLMULQDQ, 1-block XMM, and 1..15 zero-padded tail.
// local
func xaSimdPvBuf(acc any, p any) any {
	z0 := xaAsm(
		xaSimdLdq(xaSimdLdq(acc, 0, 4, 464), 0, 0, 72),
		testRi(0, 64),
		jcc("e", alCat(p, "_64")),
		cmpRi(1, 256),
		jcc("b", alCat(p, "_64")),
		movdquXm(0, 4, 368),
		movdquMx(4, 736, 0),
		movdquXm(0, 4, 352),
		movdquMx(4, 752, 0),
		movdquXm(0, 4, 336),
		movdquMx(4, 768, 0),
		movdquXm(0, 4, 320),
		movdquMx(4, 784, 0),
	)
	z1 := xaSimdZld(xaSimdZbcast(xaSimdZbcast(z0, 26, 4, 304), 25, 4, 368), 30, 4, 736)
	z2 := xaSimdZpvMul(xaSimdZpvMul(xaSimdZpvMul(z1, 29, 30, 25), 28, 29, 25), 27, 28, 25)
	z3 := xaSimdXxor(xaSimdZxor(z2, 14, 14, 14), 10, 10, 14)
	z4 := xaAsm(z3, label(alCat(p, "_z256")), cmpRi(1, 256), jcc("b", alCat(p, "_zdn")))
	z5 := xaSimdZld(
		xaSimdZld(xaSimdZld(xaSimdZxor(xaSimdZld(z4, 0, 6, 0), 0, 0, 10), 1, 6, 64), 2, 6, 128),
		3,
		6,
		192,
	)
	z6 := xaSimdZpvFold(
		xaSimdZpvAcc(
			xaSimdZpvAcc(xaSimdZpvAcc(xaSimdZpvAcc(z5, 0, 27, true), 1, 28, nil), 2, 29, nil),
			3,
			30,
			nil,
		),
	)
	z7 := xaAsm(
		xaSimdVzeroupper(
			xaSimdZeroHiZmms(
				xaAsm(z6, addRi(6, 256), subRi(1, 256), jmp(alCat(p, "_z256")), label(alCat(p, "_zdn"))),
				25,
				30,
			),
		),
		movdquXm(7, 4, 304),
		movdquXm(8, 4, 240),
	)
	a0 := xaAsm(
		z7,
		label(alCat(p, "_64")),
		cmpRi(1, 64),
		jcc("b", alCat(p, "_16")),
		movdquXm(0, 6, 0),
		pxorXx(0, 10),
		movdquXm(1, 6, 16),
		movdquXm(2, 6, 32),
		movdquXm(3, 6, 48),
	)
	a1 := xaSimdPvAcc(
		xaSimdPvAcc(xaSimdPvAcc(xaSimdPvAcc(a0, 0, 368, 432, true), 1, 352, 416, nil), 2, 336, 400, nil),
		3,
		320,
		384,
		nil,
	)
	a2 := xaAsm(
		xaSimdPvFold4(a1),
		addRi(6, 64),
		subRi(1, 64),
		jmp(alCat(p, "_64")),
		label(alCat(p, "_16")),
		cmpRi(1, 16),
		jcc("b", alCat(p, "_rem")),
		movdquXm(0, 6, 0),
		pxorXx(10, 0),
	)
	a3 := xaAsm(
		xaSimdPvMul(a2, 10, 10, 8),
		addRi(6, 16),
		subRi(1, 16),
		jmp(alCat(p, "_16")),
		label(alCat(p, "_rem")),
		cmpRi(1, 0),
		jcc("e", alCat(p, "_done")),
		xorRr(0, 0),
	)
	a4 := xaAsm(
		xaSimdStq(xaSimdStq(a3, 4, 288, 0), 4, 296, 0),
		xorRr(9, 9),
		label(alCat(p, "_cp")),
		movzxRm8(0, 6, 0),
		movRr(10, 4),
		addRi(10, 288),
		addRr(10, 9),
		movMr8(10, 0, 0),
		addRi(6, 1),
		addRi(9, 1),
		cmpRr(9, 1),
		jcc("b", alCat(p, "_cp")),
		movdquXm(0, 4, 288),
		pxorXx(10, 0),
	)
	return xaAsm(xaSimdPvMul(a4, 10, 10, 8), label(alCat(p, "_done")))
}

// Broadcast AES-256 round keys [rsp + 0..239] into zmm16..zmm30 (15 round keys).
// local
func xaSimdZLoadRks(acc any, r any) any {
	if (r > 14) {
		return acc
	} else {
		return xaSimdZLoadRks(xaSimdZbcast(acc, (16 + r), 4, (16 * r)), (r + 1))
	}
}

// Emit 14 AES-256 rounds on zmm0..zmm3 using zmm16..zmm30.
// local
func xaSimdZEnc16Lp(acc any, r any) any {
	if (r == 14) {
		return xaSimdZaesenc(
			xaSimdZaesenc(xaSimdZaesenc(xaSimdZaesenc(acc, 0, 0, 30, true), 1, 1, 30, true), 2, 2, 30, true),
			3,
			3,
			30,
			true,
		)
	} else {
		return xaSimdZEnc16Lp(
			xaSimdZaesenc(
				xaSimdZaesenc(
					xaSimdZaesenc(xaSimdZaesenc(acc, 0, 0, (16 + r), nil), 1, 1, (16 + r), nil),
					2,
					2,
					(16 + r),
					nil,
				),
				3,
				3,
				(16 + r),
				nil,
			),
			(r + 1),
		)
	}
}

// local
func xaSimdZEnc16(acc any) any {
	return xaSimdZEnc16Lp(
		xaSimdZxor(xaSimdZxor(xaSimdZxor(xaSimdZxor(acc, 0, 0, 16), 1, 1, 16), 2, 2, 16), 3, 3, 16),
		1,
	)
}

// Emit CTR-LE pass over `rcx` bytes from `rsi` -> `rdi` using counter in `xmm11` (ZMM 16-block when flags&64, else 4-block AES-NI).
// local
func xaSimdSivCtr(acc any, p any) any {
	a0 := xaAsm(
		xaSimdLdq(xaSimdLdq(acc, 0, 4, 464), 0, 0, 72),
		testRi(0, 64),
		jcc("e", alCat(p, "_a4")),
		cmpRi(1, 256),
		jcc("b", alCat(p, "_a4")),
		movdquMx(4, 288, 11),
	)
	a1 := xaSimdZLoadRks(a0, 0)
	a2 := xaSimdZld(
		xaSimdStoreU32s(
			xaSimdZbcast(a1, 13, 4, 288),
			0,
			480,
			[]any{0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0},
		),
		14,
		4,
		480,
	)
	a3 := xaSimdZbcast(
		xaSimdStoreU32s(xaSimdZaddd(a2, 13, 13, 14), 0, 480, []any{4, 0, 0, 0}),
		15,
		4,
		480,
	)
	a4 := xaAsm(a3, label(alCat(p, "_z16")), cmpRi(1, 256), jcc("b", alCat(p, "_zdn")))
	a5 := xaSimdZaddd(
		xaSimdZaddd(
			xaSimdZaddd(xaSimdZaddd(xaSimdZxor(xaSimdZxor(a4, 14, 14, 14), 0, 13, 14), 1, 0, 15), 2, 1, 15),
			3,
			2,
			15,
		),
		13,
		3,
		15,
	)
	a6 := xaSimdZEnc16(a5)
	a7 := xaSimdZst(
		xaSimdZxorm(
			xaSimdZst(
				xaSimdZxorm(
					xaSimdZst(xaSimdZxorm(xaSimdZst(xaSimdZxorm(a6, 0, 0, 6, 0), 7, 0, 0), 1, 1, 6, 64), 7, 64, 1),
					2,
					2,
					6,
					128,
				),
				7,
				128,
				2,
			),
			3,
			3,
			6,
			192,
		),
		7,
		192,
		3,
	)
	a8 := xaAsm(
		xaSimdVzeroupper(
			xaSimdZeroHiZmms(
				xaAsm(
					a7,
					addRi(6, 256),
					addRi(7, 256),
					subRi(1, 256),
					jmp(alCat(p, "_z16")),
					label(alCat(p, "_zdn")),
				),
				16,
				30,
			),
		),
		movdqaXx(11, 13),
	)
	a9 := xaAsm(
		a8,
		label(alCat(p, "_a4")),
		movdquXm(5, 4, 448),
		label(alCat(p, "_64")),
		cmpRi(1, 64),
		jcc("b", alCat(p, "_16")),
		movdqaXx(0, 11),
	)
	a10 := xaSimdPaddd(
		xaAsm(
			xaSimdPaddd(
				xaAsm(xaSimdPaddd(xaAsm(xaSimdPaddd(a9, 11, 5), movdqaXx(1, 11)), 11, 5), movdqaXx(2, 11)),
				11,
				5,
			),
			movdqaXx(3, 11),
		),
		11,
		5,
	)
	a11 := xaAsm(
		xaSimdEnc4(a10),
		movdquXm(4, 6, 0),
		pxorXx(0, 4),
		movdquMx(7, 0, 0),
		movdquXm(4, 6, 16),
		pxorXx(1, 4),
		movdquMx(7, 16, 1),
		movdquXm(4, 6, 32),
		pxorXx(2, 4),
		movdquMx(7, 32, 2),
		movdquXm(4, 6, 48),
		pxorXx(3, 4),
		movdquMx(7, 48, 3),
		addRi(6, 64),
		addRi(7, 64),
		subRi(1, 64),
		jmp(alCat(p, "_64")),
		label(alCat(p, "_16")),
		cmpRi(1, 16),
		jcc("b", alCat(p, "_rem")),
		movdqaXx(0, 11),
	)
	a12 := xaAsm(
		xaSimdEnc1(xaSimdPaddd(a11, 11, 5), 0),
		movdquXm(4, 6, 0),
		pxorXx(0, 4),
		movdquMx(7, 0, 0),
		addRi(6, 16),
		addRi(7, 16),
		subRi(1, 16),
		jmp(alCat(p, "_16")),
		label(alCat(p, "_rem")),
		cmpRi(1, 0),
		jcc("e", alCat(p, "_done")),
		movdqaXx(0, 11),
	)
	a13 := xaAsm(
		xaSimdEnc1(a12, 0),
		movdquMx(4, 288, 0),
		xorRr(9, 9),
		label(alCat(p, "_cp")),
		movzxRm8(0, 6, 0),
		movRr(10, 4),
		addRi(10, 288),
		addRr(10, 9),
		movzxRm8(2, 10, 0),
		xorRr(0, 2),
		movMr8(7, 0, 0),
		addRi(6, 1),
		addRi(7, 1),
		addRi(9, 1),
		cmpRr(9, 1),
		jcc("b", alCat(p, "_cp")),
		label(alCat(p, "_done")),
	)
	return a13
}

// Derive auth_key ([rsp+240], xmm8) and enc_key ([rsp+256..287]) from key_gen_key + nonce, then expand enc_key and H^1..H^4.
// local
func xaSimdSivSetup(acc any) any {
	a0 := xaSimdStq(
		xaAsm(acc, label("rt_aead_aes256_gcm_siv_hw"), push(3), push(5), push(14), subRi(4, 1120)),
		4,
		464,
		7,
	)
	a1 := xaSimdAes256Expand(xaSimdLdq(a0, 7, 7, 0), 7, 0)
	a2 := xaAsm(
		xaSimdLdq(xaSimdLdq(a1, 0, 4, 464), 6, 0, 8),
		xorRr(0, 0),
		movMr32(4, 288, 0),
		movRm32(0, 6, 0),
		movMr32(4, 292, 0),
		movRm32(0, 6, 4),
		movMr32(4, 296, 0),
		movRm32(0, 6, 8),
		movMr32(4, 300, 0),
	)
	a3 := xaAsm(
		xaSimdStoreU32s(a2, 0, 448, []any{1, 0, 0, 0}),
		movdquXm(5, 4, 448),
		movdquXm(0, 4, 288),
		movdqaXx(1, 0),
	)
	a4 := xaSimdPaddd(
		xaAsm(xaSimdPaddd(xaAsm(xaSimdPaddd(a3, 1, 5), movdqaXx(2, 1)), 2, 5), movdqaXx(3, 2)),
		3,
		5,
	)
	a5 := xaSimdPaddd(xaAsm(xaSimdPaddd(xaAsm(a4, movdqaXx(8, 3)), 8, 5), movdqaXx(9, 8)), 9, 5)
	a6 := xaSimdEnc1(xaSimdEnc1(xaSimdEnc4(a5), 8), 9)
	a7 := xaAsm(
		xaSimdPunpcklqdq(xaSimdPunpcklqdq(xaSimdPunpcklqdq(a6, 0, 1), 2, 3), 8, 9),
		movdquMx(4, 240, 0),
		movdquMx(4, 256, 2),
		movdquMx(4, 272, 8),
	)
	a8 := xaSimdAes256Expand(a7, 4, 256)
	a9 := xaAsm(
		xaSimdStoreU32s(a8, 0, 304, []any{0, -1040187392, 0, 0}),
		movdquXm(7, 4, 304),
		movdquXm(8, 4, 240),
		movdquMx(4, 320, 8),
		pshufdXxi(0, 8, 78),
		pxorXx(0, 8),
		movdquMx(4, 384, 0),
	)
	a10 := xaAsm(
		xaSimdPvMul(a9, 9, 8, 8),
		movdquMx(4, 336, 9),
		pshufdXxi(0, 9, 78),
		pxorXx(0, 9),
		movdquMx(4, 400, 0),
	)
	a11 := xaAsm(
		xaSimdPvMul(a10, 9, 9, 8),
		movdquMx(4, 352, 9),
		pshufdXxi(0, 9, 78),
		pxorXx(0, 9),
		movdquMx(4, 416, 0),
	)
	a12 := xaAsm(
		xaSimdPvMul(a11, 9, 9, 8),
		movdquMx(4, 368, 9),
		pshufdXxi(0, 9, 78),
		pxorXx(0, 9),
		movdquMx(4, 432, 0),
	)
	return xaAsm(a12, pxorXx(10, 10))
}

// Finalize POLYVAL length block, XOR nonce, mask bit 127, and encrypt under rk_enc into xmm10.
// local
func xaSimdSivTag(acc any) any {
	a0 := xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 0, 4, 464), 8, 0, 24), 9, 0, 40)
	a1 := xaAsm(a0, shlRi(8, 3), shlRi(9, 3))
	a2 := xaAsm(xaSimdStq(xaSimdStq(a1, 4, 288, 8), 4, 296, 9), movdquXm(0, 4, 288), pxorXx(10, 0))
	a3 := xaSimdPvMul(a2, 10, 10, 8)
	a4 := xaAsm(
		xaSimdLdq(xaSimdLdq(a3, 0, 4, 464), 6, 0, 8),
		movRm(8, 6, 0),
		movMr(4, 288, 8),
		movRm32(8, 6, 8),
		movMr(4, 296, 8),
		movdquXm(0, 4, 288),
		pxorXx(10, 0),
	)
	a5 := xaSimdPand(
		xaAsm(xaSimdStoreU32s(a4, 0, 288, []any{-1, -1, -1, 2147483647}), movdquXm(0, 4, 288)),
		10,
		0,
	)
	return xaSimdEnc1(a5, 10)
}

// Emit `rt_aead_aes256_gcm_siv_hw(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
// local
func xaRtAeadSivOnto(acc any) any {
	a0 := xaSimdSivSetup(acc)
	a1 := xaAsm(xaSimdLdq(xaSimdLdq(a0, 0, 4, 464), 8, 0, 64), testRr(8, 8), jcc("ne", ".Lsiv_open"))
	a2 := xaSimdPvBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(a1, 0, 4, 464), 6, 0, 16), 1, 0, 24), ".Lsiv_sa")
	a3 := xaSimdPvBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(a2, 0, 4, 464), 6, 0, 32), 1, 0, 40), ".Lsiv_sp")
	a4 := xaAsm(xaSimdSivTag(a3), movRm(0, 4, 464), movRm(2, 0, 56), movdquMx(2, 0, 10))
	a5 := xaSimdPor(
		xaAsm(
			xaSimdStoreU32s(a4, 0, 288, []any{0, 0, 0, -2147483648}),
			movdqaXx(11, 10),
			movdquXm(0, 4, 288),
		),
		11,
		0,
	)
	a6 := xaSimdSivCtr(
		xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a5, 0, 4, 464), 6, 0, 32), 1, 0, 40), 7, 0, 48),
		".Lsiv_sc",
	)
	a7 := xaAsm(a6, movRi(8, 1), jmp(".Lsiv_exit"))
	a8 := xaAsm(
		xaSimdLdq(xaSimdLdq(xaAsm(a7, label(".Lsiv_open")), 0, 4, 464), 2, 0, 56),
		movdquXm(11, 2, 0),
	)
	a9 := xaSimdPor(
		xaAsm(xaSimdStoreU32s(a8, 0, 288, []any{0, 0, 0, -2147483648}), movdquXm(0, 4, 288)),
		11,
		0,
	)
	a10 := xaSimdSivCtr(
		xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a9, 0, 4, 464), 6, 0, 32), 1, 0, 40), 7, 0, 48),
		".Lsiv_oc",
	)
	a11 := xaSimdPvBuf(
		xaAsm(xaSimdLdq(xaSimdLdq(xaSimdLdq(a10, 0, 4, 464), 6, 0, 16), 1, 0, 24), pxorXx(10, 10)),
		".Lsiv_oa",
	)
	a12 := xaSimdPvBuf(xaSimdLdq(xaSimdLdq(xaSimdLdq(a11, 0, 4, 464), 6, 0, 48), 1, 0, 40), ".Lsiv_op")
	a13 := xaAsm(
		xaSimdSivTag(a12),
		movdquMx(4, 288, 10),
		movRm(0, 4, 464),
		movRm(2, 0, 56),
		movRm(14, 4, 288),
		movRm(3, 4, 296),
	)
	a14 := xaAsm(
		xaSimdXorqM(xaSimdXorqM(a13, 14, 2, 0), 3, 2, 8),
		movRi(8, 1),
		orRr(14, 3),
		jcc("e", ".Lsiv_exit"),
	)
	a15 := xaAsm(xaSimdLdq(xaSimdLdq(a14, 1, 0, 40), 7, 0, 48), xorRr(0, 0))
	a16 := xaAsm(xaSimdEmit(a15, []any{243, 170}), xorRr(8, 8), label(".Lsiv_exit"))
	a17 := xaSimdZeroXmms(xaSimdWipe16(xaAsm(a16, pxorXx(1, 1)), 0, 70), 0)
	return xaAsm(
		a17,
		movRr(0, 8),
		xorRr(11, 11),
		xorRr(10, 10),
		xorRr(9, 9),
		xorRr(8, 8),
		xorRr(2, 2),
		xorRr(1, 1),
		xorRr(6, 6),
		xorRr(7, 7),
		addRi(4, 1120),
		pop(14),
		pop(5),
		pop(3),
		ret(),
	)
}

// Copy `n` 16-byte blocks from `[src-base + src-off]` to `[dst-base + dst-off]` via xmm15 (legacy SSE only).
func xaAeadGcmCopy16(acc any, dstBase any, dstOff any, srcBase any, srcOff any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaAeadGcmCopy16(
			xaAsm(acc, movdquXm(15, srcBase, srcOff), movdquMx(dstBase, dstOff, 15)),
			dstBase,
			(dstOff + 16),
			srcBase,
			(srcOff + 16),
			(n - 1),
		)
	}
}

// Emit `vpclmulqdq zmm_dst, zmm_a, [base + disp], imm8` (512-bit EVEX, disp8*64 compressed).
// local
func xaSimdZclmulM(acc any, dst any, a any, base any, disp any, imm any) any {
	return xaSimdEvm(acc, 2, 1, 3, 0, a, 68, dst, base, disp, 64, imm)
}

// Emit `vinserti32x4 zmm_dst, zmm_src, [rsp + off], imm8`.
// local
func xaSimdZinsM(acc any, dst any, src any, off any, imm any) any {
	return xaSimdEvm(acc, 2, 1, 3, 0, src, 56, dst, 4, off, 16, imm)
}

// Store Q quad `reg` to `[base + qoff]` and its Karatsuba middle `vpshufd(reg, 0x4E) ^ reg` to `[base + qkoff]`
// (temporary zmm12).
// local
func xaSimdZstQQk(acc any, base any, qoff any, qkoff any, reg any) any {
	return xaSimdZst(
		xaSimdZxor(xaSimdZpshufd(xaSimdZst(acc, base, qoff, reg), 12, reg, 78), 12, 12, reg),
		base,
		qkoff,
		12,
	)
}

// Reduce `[lo, hi, mid]` lane-wise with the reduction constant at `[rsp + 1472]` into `hi` (temporary `t`).
// local
func xaSimdGcmZreduce(acc any, lo any, hi any, mid any, t any) any {
	a0 := xaSimdZsrldq(xaSimdZslldq(acc, t, mid, 8), mid, mid, 8)
	a1 := xaSimdZclmulM(xaSimdZxor(xaSimdZxor(a0, lo, lo, t), hi, hi, mid), t, lo, 4, 1472, 0)
	a2 := xaSimdZclmulM(xaSimdZxor(xaSimdZpshufd(a1, lo, lo, 78), lo, lo, t), t, lo, 4, 1472, 0)
	return xaSimdZtern(xaSimdZpshufd(a2, lo, lo, 78), hi, lo, t, 150)
}

// Lane-wise GF(2^128) product `dst = a * h` reduced mod GCM polynomial at `[rsp + 1472]` (`a`, `h` preserved).
// local
func xaSimdGcmZmulr(acc any, dst any, a any, h any, lo any, mid any, t any) any {
	a0 := xaSimdZclmul(
		xaSimdZclmul(xaSimdZclmul(xaSimdZclmul(acc, lo, a, h, 0), dst, a, h, 17), mid, a, h, 1),
		t,
		a,
		h,
		16,
	)
	return xaSimdGcmZreduce(xaSimdZxor(a0, mid, mid, t), lo, dst, mid, t)
}

// Compute H power quads Q0..Q7 (H^16'..H^1', H^32'..H^17') and their Karatsuba middles Qk0..Qk7 into `[base + 448..1471]`,
// reading H^1'..H^4' from `[rsp + 320..383]` and the broadcast reduction poly from `[rsp + 1472]`. Leaves Q0..Q3 in
// zmm8, zmm4, zmm2, zmm0.
func xaAeadGcmZhpowTo(acc any, base any) any {
	a0 := xaSimdZinsM(
		xaSimdZinsM(xaSimdZinsM(xaSimdZbcast(acc, 0, 4, 368), 0, 0, 352, 1), 0, 0, 336, 2),
		0,
		0,
		320,
		3,
	)
	a1 := xaSimdGcmZmulr(xaSimdZbcast(a0, 1, 4, 368), 2, 0, 1, 3, 5, 6)
	a2 := xaSimdGcmZmulr(
		xaSimdGcmZmulr(xaSimdZshuf64(a1, 3, 2, 2, 0), 4, 0, 3, 5, 6, 7),
		8,
		2,
		3,
		9,
		12,
		14,
	)
	a3 := xaSimdGcmZmulr(
		xaSimdGcmZmulr(xaSimdZshuf64(a2, 15, 8, 8, 0), 1, 8, 15, 3, 5, 6),
		7,
		4,
		15,
		9,
		12,
		14,
	)
	a4 := xaSimdGcmZmulr(xaSimdGcmZmulr(a3, 3, 2, 15, 5, 6, 9), 5, 0, 15, 6, 12, 14)
	a5 := xaSimdZstQQk(
		xaSimdZstQQk(
			xaSimdZstQQk(xaSimdZstQQk(a4, base, 960, 448, 8), base, 1024, 512, 4),
			base,
			1088,
			576,
			2,
		),
		base,
		1152,
		640,
		0,
	)
	return xaSimdZstQQk(
		xaSimdZstQQk(
			xaSimdZstQQk(xaSimdZstQQk(a5, base, 1216, 704, 1), base, 1280, 768, 7),
			base,
			1344,
			832,
			3,
		),
		base,
		1408,
		896,
		5,
	)
}

// Emit `vpclmulqdq zmm_dst, zmm_src, h, imm` where `h` is either a zmm register (`reg >= 0`) or `[r10 + off]` (`reg < 0`).
// local
func xaSimdZclmulQ(acc any, dst any, src any, hreg any, qoff any, imm any) any {
	if (hreg >= 0) {
		return xaSimdZclmul(acc, dst, src, hreg, imm)
	} else {
		return xaSimdZclmulM(acc, dst, src, 10, qoff, imm)
	}
}

// Paired 2-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for quads `(j, j + 1)`: folds both products into
// lo zmm8, hi zmm9, and Karatsuba middle zmm14 using 3-input `vpternlogq` (0x96) and direct memory operands for
// Q / Qk (AES-128 Q0..Q3 stay in zmm27..zmm30; `first` initializes zmm8/zmm9/zmm14; `cA`/`cB` consumed).
func xaAeadGcmZghashKPair(acc any, j any, first any, nr any, q any, qk any, xin any) any {
	ca := (4 + j)
	cb := (5 + j)
	regP := ((nr == 10) && (q == 960))
	ha := func() any { if alTruthy(regP) { return (27 + j) }; return -1 }()
	hb := func() any { if alTruthy(regP) { return (28 + j) }; return -1 }()
	qa := (q + (64 * j))
	qb := (qa + 64)
	qka := (qk + (64 * j))
	qkb := (qka + 64)
	a0 := xaSimdZ3(xaSimdZ3(acc, 2, 0, 0, ca, ca, 31, -1), 2, 0, 0, cb, cb, 31, -1)
	a1 := func() any { if (alTruthy(xin) && (j == 0)) { return xaSimdZxor(a0, ca, ca, 10) }; return a0 }()
	a2 := func() any {
		if alTruthy(first) {
			return xaSimdZxor(xaSimdZclmulQ(xaSimdZclmulQ(a1, 8, ca, ha, qa, 0), 12, cb, hb, qb, 0), 8, 8, 12)
		} else {
			return xaSimdZtern(
				xaSimdZclmulQ(xaSimdZclmulQ(a1, 11, ca, ha, qa, 0), 12, cb, hb, qb, 0),
				8,
				11,
				12,
				150,
			)
		}
	}()
	a3 := func() any {
		if alTruthy(first) {
			return xaSimdZxor(xaSimdZclmulQ(xaSimdZclmulQ(a2, 9, ca, ha, qa, 17), 12, cb, hb, qb, 17), 9, 9, 12)
		} else {
			return xaSimdZtern(
				xaSimdZclmulQ(xaSimdZclmulQ(a2, 11, ca, ha, qa, 17), 12, cb, hb, qb, 17),
				9,
				11,
				12,
				150,
			)
		}
	}()
	a4 := xaSimdZxor(
		xaSimdZxor(xaSimdZpshufd(xaSimdZpshufd(a3, 11, ca, 78), 12, cb, 78), ca, ca, 11),
		cb,
		cb,
		12,
	)
	if alTruthy(first) {
		return xaSimdZxor(xaSimdZclmulM(xaSimdZclmulM(a4, 14, ca, 10, qka, 0), 12, cb, 10, qkb, 0), 14, 14, 12)
	} else {
		return xaSimdZtern(
			xaSimdZclmulM(xaSimdZclmulM(a4, 11, ca, 10, qka, 0), 12, cb, 10, qkb, 0),
			14,
			11,
			12,
			150,
		)
	}
}

// Emit AES rounds `r..nr` in parallel across `n` quads (`zmm0 .. zmm(n-1)`) using `zmm(16 + r)`.
// local
func xaSimdZrndN(acc any, n any, r any, nr any) any {
	k := (16 + r)
	m := func() any { if (r == 0) { return 1 }; return 2 }()
	o := func() any {
		if (r == 0) {
			return 239
		} else if (r == nr) {
			return 221
		} else {
			return 220
		}
	}()
	a0 := xaSimdZ3(acc, m, 0, o, 0, 0, k, -1)
	a1 := func() any { if (n >= 2) { return xaSimdZ3(a0, m, 0, o, 1, 1, k, -1) }; return a0 }()
	a2 := func() any { if (n >= 3) { return xaSimdZ3(a1, m, 0, o, 2, 2, k, -1) }; return a1 }()
	if (r == nr) {
		return a2
	} else {
		return xaSimdZrndN(a2, n, (r + 1), nr)
	}
}

// Single-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for `reg` against Q(qidx) (qidx=1..3 -> Q1..Q3);
// `xin`: 0=none, 1=fold xmm10 into lane 0, 2=fold xmm10 into lane 1. `first`: init or XOR-add into zmm8/9/14.
// local
func xaSimdZghashQ(acc any, reg any, qidx any, first any, nr any, xin any) any {
	h := func() any { if (nr == 10) { return (27 + qidx) }; return -1 }()
	qo := (960 + (64 * qidx))
	qko := (448 + (64 * qidx))
	a0 := xaSimdZ3(acc, 2, 0, 0, reg, reg, 31, -1)
	a1 := func() any {
		if (xin == 1) {
			return xaSimdZxor(a0, reg, reg, 10)
		} else if (xin == 2) {
			return xaSimdZxor(xaSimdEv(xaSimdZxor(a0, 11, 11, 11), 2, 1, 3, 0, 11, 56, 11, 10, 1), reg, reg, 11)
		} else {
			return a0
		}
	}()
	a2 := func() any { if alTruthy(first) { return xaSimdZclmulQ(a1, 8, reg, h, qo, 0) }; return xaSimdZxor(xaSimdZclmulQ(a1, 11, reg, h, qo, 0), 8, 8, 11) }()
	a3 := func() any { if alTruthy(first) { return xaSimdZclmulQ(a2, 9, reg, h, qo, 17) }; return xaSimdZxor(xaSimdZclmulQ(a2, 11, reg, h, qo, 17), 9, 9, 11) }()
	a4 := xaSimdZxor(xaSimdZpshufd(a3, 11, reg, 78), reg, reg, 11)
	if alTruthy(first) {
		return xaSimdZclmulM(a4, 14, reg, 10, qko, 0)
	} else {
		return xaSimdZxor(xaSimdZclmulM(a4, 11, reg, 10, qko, 0), 14, 14, 11)
	}
}

// Finish Karatsuba `zmm14 ^= zmm8 ^ zmm9`, reduce 4 lanes with `[rsp + 1472]`, and fold into xmm10 (zeroing upper 384 bits).
// local
func xaSimdZghashFin(acc any) any {
	a0 := xaSimdZtern(acc, 14, 8, 9, 150)
	a1 := xaSimdZxor(xaSimdZxor(xaSimdZsrldq(xaSimdZslldq(a0, 12, 14, 8), 14, 14, 8), 8, 8, 12), 9, 9, 14)
	a2 := xaSimdZxor(
		xaSimdZpshufd(xaSimdEvm(a1, 2, 1, 3, 0, 8, 68, 12, 4, 1472, 64, 0), 8, 8, 78),
		8,
		8,
		12,
	)
	a3 := xaSimdZtern(
		xaSimdZpshufd(xaSimdEvm(a2, 2, 1, 3, 0, 8, 68, 12, 4, 1472, 64, 0), 8, 8, 78),
		9,
		8,
		12,
		150,
	)
	a4 := xaSimdVpxorq(xaSimdEv(a3, 2, 1, 3, 1, 0, 59, 9, 12, 1), 1, 9, 9, 12)
	return xaSimdVpxorq(xaSimdYext32x4(a4, 12, 9, 1), 0, 10, 9, 12)
}

// Emit AES rounds `r..nr` on `zmm0..zmm2` stitched with forward GHASH instruction list `g` (`k` insns/round).
// local
func xaSimdZrnd3Stitch(acc any, r any, nr any, g any, k any) any {
	m := func() any { if (r == 0) { return 1 }; return 2 }()
	o := func() any {
		if (r == 0) {
			return 239
		} else if (r == nr) {
			return 221
		} else {
			return 220
		}
	}()
	rk := (16 + r)
	a0 := xaSimdZ3(
		xaSimdZ3(xaSimdZ3(acc, m, 0, o, 0, 0, rk, -1), m, 0, o, 1, 1, rk, -1),
		m,
		0,
		o,
		2,
		2,
		rk,
		-1,
	)
	pr := xaSimdPushN(a0, g, k)
	if (r == nr) {
		return alHead(xaSimdPushN(alHead(pr), alTail(pr), 1000000))
	} else {
		return xaSimdZrnd3Stitch(alHead(pr), (r + 1), nr, alTail(pr), k)
	}
}

// Drain 176 B (11 blocks = 48+64+64 B, e.g. 1,200 B QUIC/TLS MTU) in one 3-quad VAES pass + single GHASH reduction.
// When `pre-g` is non-nil (stitched from `_zf2` seal flush), overlaps `pre-g` with the 3-quad VAES rounds!
// local
func xaSimdZtail11Core(acc any, nr any, lp any, jp any, preG any) any {
	a1 := xaSimdZ3(acc, 2, 0, 0, 0, 13, 31, -1)
	a2 := xaSimdZaddd(
		xaSimdZbcast(xaSimdStoreU32s(a1, 0, 256, []any{3, 0, 0, 0}), 11, 4, 256),
		13,
		13,
		11,
	)
	a3 := xaSimdZaddd(
		xaSimdZ3(xaSimdZaddd(xaSimdZ3(a2, 2, 0, 0, 1, 13, 31, -1), 13, 13, 15), 2, 0, 0, 2, 13, 31, -1),
		13,
		13,
		15,
	)
	a4 := func() any {
		if (preG == nil) {
			return xaSimdZrndN(a3, 3, 0, nr)
		} else {
			gl := reverse(preG)
			return xaSimdZrnd3Stitch(a3, 0, nr, gl, alDiv((alLen(gl) + nr), (nr + 1)))
		}
	}()
	a5 := xaSimdYst64(xaSimdVpxorq(xaSimdYld64(a4, 4, 6, 0), 1, 12, 0, 4), 2, 0, 12)
	a6 := xaSimdXst64(
		xaSimdVpxorq(xaSimdXld64(xaSimdEv(a5, 2, 1, 3, 0, 0, 57, 0, 11, 2), 5, 6, 32), 0, 14, 11, 5),
		2,
		32,
		14,
	)
	a7 := xaSimdZst(xaSimdZxor(xaSimdZld(a6, 6, 6, 48), 1, 1, 6), 2, 48, 1)
	a8 := xaAsm(
		xaSimdZst(xaSimdZxor(xaSimdZld(a7, 7, 6, 112), 2, 2, 7), 2, 112, 2),
		cmpRi(9, 0),
		jcc("ne", alCat(lp, "_zt11h")),
	)
	a9 := xaAsm(
		xaSimdVmovq64(
			xaSimdVmovq64(xaSimdVmovq64(xaSimdVmovq64(a8, 1, 4, 12), 0, 5, 14), 2, 6, 1),
			2,
			7,
			2,
		),
		label(alCat(lp, "_zt11h")),
	)
	a10 := xaSimdEv(
		xaSimdEv(
			xaSimdYext32x4(xaSimdEv(xaSimdZxor(a9, 12, 12, 12), 2, 1, 3, 0, 12, 56, 12, 4, 1), 11, 4, 1),
			2,
			1,
			3,
			0,
			12,
			56,
			12,
			11,
			2,
		),
		2,
		1,
		3,
		0,
		12,
		56,
		5,
		5,
		3,
	)
	a11 := xaSimdZghashFin(
		xaSimdZghashQ(
			xaSimdZghashQ(xaSimdZghashQ(a10, 5, 1, true, nr, 2), 6, 2, nil, nr, 0),
			7,
			3,
			nil,
			nr,
			0,
		),
	)
	return xaAsm(a11, addRi(6, 176), addRi(2, 176), subRi(1, 176), jmp(alCat(jp, "_zt4")))
}

// Exported stitched 11-block tail for `_zf2` seal flush (overlaps pending Q0..Q3 GHASH with the 176 B VAES rounds).
func xaAeadGcmZtail11Stitched(acc any, nr any, p any, preG any) any {
	return xaSimdZtail11Core(acc, nr, alCat(p, "_sf"), p, preG)
}

// Drain 176 B (11 blocks) when `rcx >= 176`, else branch to `_zt8`.
// local
func xaSimdZtail11(acc any, nr any, p any) any {
	return xaSimdZtail11Core(xaAsm(acc, cmpRi(1, 176), jcc("b", alCat(p, "_zt8"))), nr, p, p, nil)
}

// Drain 64..255 B remainders inside AVX-512 GCM (`176 B` 11-block, `128 B` 8-block, `64 B` 4-block) before `zexit`.
func xaAeadGcmZtail(acc any, nr any, p any) any {
	a0 := xaAsm(
		xaSimdZtail11(acc, nr, p),
		label(alCat(p, "_zt8")),
		cmpRi(1, 128),
		jcc("b", alCat(p, "_zt4")),
	)
	a1 := xaSimdZaddd(
		xaSimdZ3(xaSimdZaddd(xaSimdZ3(a0, 2, 0, 0, 0, 13, 31, -1), 13, 13, 15), 2, 0, 0, 1, 13, 31, -1),
		13,
		13,
		15,
	)
	a2 := xaSimdZrndN(a1, 2, 0, nr)
	a3 := xaSimdZst(xaSimdZxor(xaSimdZld(a2, 6, 6, 0), 0, 0, 6), 2, 0, 0)
	a4 := xaAsm(
		xaSimdZst(xaSimdZxor(xaSimdZld(a3, 7, 6, 64), 1, 1, 7), 2, 64, 1),
		cmpRi(9, 0),
		jcc("ne", alCat(p, "_zt8h")),
	)
	a5 := xaAsm(xaSimdVmovq64(xaSimdVmovq64(a4, 2, 6, 0), 2, 7, 1), label(alCat(p, "_zt8h")))
	a6 := xaAsm(
		xaSimdZghashFin(xaSimdZghashQ(xaSimdZghashQ(a5, 6, 2, true, nr, 1), 7, 3, nil, nr, 0)),
		addRi(6, 128),
		addRi(2, 128),
		subRi(1, 128),
		label(alCat(p, "_zt4")),
		cmpRi(1, 64),
		jcc("b", alCat(p, "_zt_done")),
	)
	a7 := xaSimdZrndN(xaSimdZaddd(xaSimdZ3(a6, 2, 0, 0, 0, 13, 31, -1), 13, 13, 15), 1, 0, nr)
	a8 := xaAsm(
		xaSimdZst(xaSimdZxor(xaSimdZld(a7, 4, 6, 0), 0, 0, 4), 2, 0, 0),
		cmpRi(9, 0),
		jcc("ne", alCat(p, "_zt4h")),
	)
	a9 := xaAsm(xaSimdVmovq64(a8, 2, 4, 0), label(alCat(p, "_zt4h")))
	return xaAsm(
		xaSimdZghashFin(xaSimdZghashQ(a9, 4, 3, true, nr, 1)),
		addRi(6, 64),
		addRi(2, 64),
		subRi(1, 64),
		label(alCat(p, "_zt_done")),
	)
}

// Keccak rho rotation count of lane i = x + 5y.
// local
func xaSimdKkRho(i any) any {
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

// Load lanes i..24 into xmm(i..24) from [base + 8*i] via EVEX vmovq.
// local
func xaSimdKkLoad(acc any, base any, i any) any {
	if (i > 24) {
		return acc
	} else {
		return xaSimdKkLoad(xaSimdXldq(acc, i, base, (8 * i)), base, (i + 1))
	}
}

// Store lanes i..24 from xmm(i..24) to [base + 8*i] via EVEX vmovq.
// local
func xaSimdKkStore(acc any, base any, i any) any {
	if (i > 24) {
		return acc
	} else {
		return xaSimdKkStore(xaSimdXstq(acc, base, (8 * i), i), base, (i + 1))
	}
}

// Zero xmm(i..31) via 128-bit EVEX vpxorq (zeroes full 512-bit zmm registers without 512-bit transitions).
// local
func xaSimdKkWipe(acc any, i any) any {
	if (i > 31) {
		return acc
	} else {
		return xaSimdKkWipe(xaSimdXxorq(acc, i, i, i), (i + 1))
	}
}

// Theta step 1: compute column parities C[x] in xmm(25+x) via 0-cycle vmovdqa64 + two vpternlogq(0x96).
// local
func xaSimdKkThetaC(acc any, x any) any {
	if (x > 4) {
		return acc
	} else {
		c := (25 + x)
		a0 := xaSimdXmov64(acc, c, x)
		a1 := xaSimdYtern(a0, 0, c, (x + 5), (x + 10), 150)
		a2 := xaSimdYtern(a1, 0, c, (x + 15), (x + 20), 150)
		return xaSimdKkThetaC(a2, (x + 1))
	}
}

// Theta step 2: compute D[0..4] in place into xmm29(D0), xmm25(D1), xmm26(D2), xmm27(D3), xmm28(D4) from C[0..4]
// in xmm25..xmm29 using xmm30/xmm31 (5 independent vprolq+vpxorq pairs, 1 0c move).
// local
func xaSimdKkThetaD(acc any) any {
	a0 := xaSimdXxorq(xaSimdXprolq(acc, 30, 26, 1), 30, 30, 29)
	a1 := xaSimdXxorq(xaSimdXprolq(a0, 31, 28, 1), 26, 26, 31)
	a2 := xaSimdXxorq(xaSimdXprolq(a1, 31, 25, 1), 28, 28, 31)
	a3 := xaSimdXxorq(xaSimdXprolq(a2, 31, 27, 1), 25, 25, 31)
	a4 := xaSimdXxorq(xaSimdXprolq(a3, 31, 29, 1), 27, 27, 31)
	return xaSimdXmov64(a4, 29, 30)
}

// Register holding D[col] after xa-simd-kk-theta-d: D[0]=29, D[1]=25, D[2]=26, D[3]=27, D[4]=28.
// local
func xaSimdKkDreg(lane any) any {
	return nth(alMod(lane, 5), []any{29, 25, 26, 27, 28})
}

// Fused Theta-XOR + Rho + Pi: walk the 24-cycle in reverse, interleaving vpxorq(FP0/3) and vprolq(FP1/2).
// local
func xaSimdKkRhopiLp(acc any, cyc any) any {
	if (alTail(cyc) == nil) {
		return xaSimdXprolq(acc, alHead(cyc), 30, 1)
	} else {
		dst := alHead(cyc)
		src := alHead(alTail(cyc))
		a0 := xaSimdXxorq(acc, 31, src, xaSimdKkDreg(src))
		return xaSimdKkRhopiLp(xaSimdXprolq(a0, dst, 31, xaSimdKkRho(src)), alTail(cyc))
	}
}

// Apply D[0] to lane 0, save A[1]^D[1] in xmm30, then run fused Theta-XOR + Rho + Pi across lanes 1..24.
// local
func xaSimdKkRhopi(acc any) any {
	return xaSimdKkRhopiLp(
		xaSimdXxorq(xaSimdXxorq(acc, 0, 0, 29), 30, 1, 25),
		[]any{1, 6, 9, 22, 14, 20, 2, 12, 13, 19, 23, 15, 4, 24, 21, 8, 16, 5, 3, 18, 17, 11, 7, 10},
	)
}

// Chi across rows y..4 using xmm30/31 scratch while overlapping next-round Theta C[0..4] (xmm25..29) on the fly:
// row 0 + Iota seeds C[0..4], row 2 folds rows 1+2 via vpternlogq(0x96), row 4 folds rows 3+4.
// local
func xaSimdKkChiFold(acc any, x any, r1 any, r2 any) any {
	if (x > 4) {
		return acc
	} else {
		return xaSimdKkChiFold(xaSimdYtern(acc, 0, (25 + x), (r1 + x), (r2 + x), 150), (x + 1), r1, r2)
	}
}

// local
func xaSimdKkChiSeed(acc any, x any) any {
	if (x > 4) {
		return acc
	} else {
		return xaSimdKkChiSeed(xaSimdXmov64(acc, (25 + x), x), (x + 1))
	}
}

// local
func xaSimdKkChi(acc any, y any, rcReg any) any {
	if (y > 4) {
		return acc
	} else {
		r0 := (5 * y)
		r1 := (r0 + 1)
		r2 := (r0 + 2)
		r3 := (r0 + 3)
		r4 := (r0 + 4)
		a0 := xaSimdXmov64(xaSimdXmov64(acc, 30, r0), 31, r1)
		a1 := xaSimdYtern(
			xaSimdYtern(xaSimdYtern(a0, 0, r0, r1, r2, 210), 0, r1, r2, r3, 210),
			0,
			r2,
			r3,
			r4,
			210,
		)
		a2 := xaSimdYtern(xaSimdYtern(a1, 0, r3, r4, 30, 210), 0, r4, 30, 31, 210)
		a3 := func() any {
			if (y == 0) {
				return xaSimdKkChiSeed(xaAsm(xaSimdXxorq(xaSimdXldq(a2, 30, rcReg, 0), 0, 0, 30), addRi(rcReg, 8)), 0)
			} else if (y == 2) {
				return xaSimdKkChiFold(a2, 0, 5, 10)
			} else if (y == 4) {
				return xaSimdKkChiFold(a2, 0, 15, 20)
			} else {
				return a2
			}
		}()
		return xaSimdKkChi(a3, (y + 1), rcReg)
	}
}

// Emit one AVX-512VL Keccak-f[1600] round assuming C[0..4] are already in xmm25..29; leaves next C[0..4] in xmm25..29.
// local
func xaSimdKkRound(acc any, rcReg any) any {
	return xaSimdKkChi(xaSimdKkRhopi(xaSimdKkThetaD(acc)), 0, rcReg)
}

// Emit `rt_keccak1x_avx512(rdi = stp, rsi = rcp) -> rax = 1`: 24-round in-register AVX-512VL Keccak-f[1600].
// local
func xaRtKeccak1xAvx512Onto(acc any) any {
	a0 := xaAsm(
		xaSimdKkThetaC(xaSimdKkLoad(xaAsm(acc, label("rt_keccak1x_avx512")), 7, 0), 0),
		movRi(1, 24),
		label(".Lkk1z_rnd"),
	)
	a1 := xaAsm(xaSimdKkRound(a0, 6), subRi(1, 1), jcc("ne", ".Lkk1z_rnd"))
	a2 := xaSimdKkWipe(xaSimdKkStore(a1, 7, 0), 0)
	return xaAsm(a2, movRi(0, 1), ret())
}

// XOR message lanes hi down to lo from [rsi + 8*k] into xmm(k) using scratch xmm30/xmm31 (strictly 8-byte loads).
// local
func xaSimdKkXorLanes(acc any, hi any, lo any) any {
	if (hi < lo) {
		return acc
	} else {
		tmp := func() any { if ((hi & 1) == 0) { return 30 }; return 31 }()
		return xaSimdKkXorLanes(xaSimdXxorq(xaSimdXldq(acc, tmp, 6, (8 * hi)), hi, hi, tmp), (hi - 1), lo)
	}
}

// Emit `rt_keccak1x_absorb_avx512(rdi = stp, rsi = mp, rdx = nblocks, rcx = rate, r8 = rcp) -> rax = 1/0`:
// absorbs all nblocks full blocks of rate bytes (72/104/136/144/168) keeping xmm0..xmm24 live across blocks.
// local
func xaRtKeccak1xAbsorbAvx512Onto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_keccak1x_absorb_avx512"),
		cmpRi(2, 0),
		jcc("e", ".Lkkab_z"),
		cmpRi(1, 136),
		jcc("e", ".Lkkab_ok"),
		cmpRi(1, 168),
		jcc("e", ".Lkkab_ok"),
		cmpRi(1, 144),
		jcc("e", ".Lkkab_ok"),
		cmpRi(1, 104),
		jcc("e", ".Lkkab_ok"),
		cmpRi(1, 72),
		jcc("e", ".Lkkab_ok"),
		xorRr(0, 0),
		ret(),
		label(".Lkkab_ok"),
	)
	a1 := xaAsm(
		xaSimdKkLoad(a0, 7, 0),
		label(".Lkkab_blk"),
		cmpRi(1, 136),
		jcc("e", ".Lkkab_x17"),
		cmpRi(1, 168),
		jcc("e", ".Lkkab_x21"),
		cmpRi(1, 144),
		jcc("e", ".Lkkab_x18"),
		cmpRi(1, 104),
		jcc("e", ".Lkkab_x13"),
		jmp(".Lkkab_x9"),
		label(".Lkkab_x21"),
	)
	a2 := xaAsm(xaSimdKkXorLanes(a1, 20, 18), label(".Lkkab_x18"))
	a3 := xaAsm(xaSimdKkXorLanes(a2, 17, 17), label(".Lkkab_x17"))
	a4 := xaAsm(xaSimdKkXorLanes(a3, 16, 13), label(".Lkkab_x13"))
	a5 := xaAsm(xaSimdKkXorLanes(a4, 12, 9), label(".Lkkab_x9"))
	a6 := xaAsm(
		xaSimdKkThetaC(xaSimdKkXorLanes(a5, 8, 0), 0),
		addRr(6, 1),
		movRr(9, 8),
		movRi(10, 12),
		label(".Lkkab_rnd"),
	)
	a7 := xaAsm(
		xaSimdKkRound(xaSimdKkRound(a6, 9), 9),
		subRi(10, 1),
		jcc("ne", ".Lkkab_rnd"),
		subRi(2, 1),
		jcc("ne", ".Lkkab_blk"),
	)
	a8 := xaSimdKkWipe(xaSimdKkStore(a7, 7, 0), 0)
	return xaAsm(a8, xorRr(9, 9), xorRr(10, 10), label(".Lkkab_z"), movRi(0, 1), ret())
}

// EVEX.512 `vpermq zmm_dst, zmm_src, imm8` (per-256-bit-lane u64 permutation) and memory-folded `vpxorq`.
// local
func xaSimdZpermq(acc any, dst any, src any, imm any) any {
	return xaSimdEv(acc, 2, 1, 3, 1, 0, 0, dst, src, imm)
}

// local
func xaSimdZxormq(acc any, dst any, a any, base any, disp any) any {
	return xaSimdEvm(acc, 2, 1, 1, 1, a, 239, dst, base, disp, 64, -1)
}

// Half-step of interleaved 2-pair ZMM Argon2 GB: a += b + 2*lo32(a)*lo32(b); d = rotr(d ^ a, rot).
// local
func xaSimdA2zHalf(acc any, a0 any, b0 any, d0 any, a1 any, b1 any, d1 any, rot any) any {
	a := xaSimdP5Mulq(xaSimdP5Mulq(acc, 2, 16, a0, b0), 2, 17, a1, b1)
	a_2 := xaSimdP5Addq(xaSimdP5Addq(a, 2, a0, a0, b0), 2, a1, a1, b1)
	a_3 := xaSimdP5Addq(xaSimdP5Addq(a_2, 2, 16, 16, 16), 2, 17, 17, 17)
	a_4 := xaSimdP5Addq(xaSimdP5Addq(a_3, 2, a0, a0, 16), 2, a1, a1, 17)
	a_5 := xaSimdVpxorq(xaSimdVpxorq(a_4, 2, d0, d0, a0), 2, d1, d1, a1)
	return xaSimdYprorq(xaSimdYprorq(a_5, 2, d0, d0, rot), 2, d1, d1, rot)
}

// One full interleaved 4-way ZMM GB over two 2-row/2-col pairs (a0..d0) and (a1..d1).
// local
func xaSimdA2zGb2(acc any, a0 any, b0 any, c0 any, d0 any, a1 any, b1 any, c1 any, d1 any) any {
	a := xaSimdA2zHalf(acc, a0, b0, d0, a1, b1, d1, 32)
	a_2 := xaSimdA2zHalf(a, c0, d0, b0, c1, d1, b1, 24)
	a_3 := xaSimdA2zHalf(a_2, a0, b0, d0, a1, b1, d1, 16)
	return xaSimdA2zHalf(a_3, c0, d0, b0, c1, d1, b1, 63)
}

// One full interleaved RFC 9106 P permutation over two 2-row/2-col ZMM quads (4 full rows or 4 full columns).
// local
func xaSimdA2zP2(acc any, a0 any, b0 any, c0 any, d0 any, a1 any, b1 any, c1 any, d1 any) any {
	a := xaSimdA2zGb2(acc, a0, b0, c0, d0, a1, b1, c1, d1)
	a_2 := xaSimdZpermq(xaSimdZpermq(a, b0, b0, 57), b1, b1, 57)
	a_3 := xaSimdZpermq(xaSimdZpermq(a_2, c0, c0, 78), c1, c1, 78)
	a_4 := xaSimdZpermq(xaSimdZpermq(a_3, d0, d0, 147), d1, d1, 147)
	a_5 := xaSimdA2zGb2(a_4, a0, b0, c0, d0, a1, b1, c1, d1)
	a_6 := xaSimdZpermq(xaSimdZpermq(a_5, b0, b0, 147), b1, b1, 147)
	a_7 := xaSimdZpermq(xaSimdZpermq(a_6, c0, c0, 78), c1, c1, 78)
	return xaSimdZpermq(xaSimdZpermq(a_7, d0, d0, 57), d1, d1, 57)
}

// Load R = prev ^ ref for row-pairs k..3 into [rsp + 256k] and pack into zmm(4k..4k+3).
// local
func xaSimdA2zLoad(acc any, k any) any {
	if (k == 4) {
		return acc
	} else {
		off := (k * 256)
		z := (k * 4)
		a := xaSimdZst(xaSimdZxormq(xaSimdZld(acc, 16, 6, off), 16, 16, 2, off), 4, off, 16)
		a_2 := xaSimdZst(
			xaSimdZxormq(xaSimdZld(a, 17, 6, (off + 64)), 17, 17, 2, (off + 64)),
			4,
			(off + 64),
			17,
		)
		a_3 := xaSimdZst(
			xaSimdZxormq(xaSimdZld(a_2, 18, 6, (off + 128)), 18, 18, 2, (off + 128)),
			4,
			(off + 128),
			18,
		)
		a_4 := xaSimdZst(
			xaSimdZxormq(xaSimdZld(a_3, 19, 6, (off + 192)), 19, 19, 2, (off + 192)),
			4,
			(off + 192),
			19,
		)
		a_5 := xaSimdZshuf64(xaSimdZshuf64(a_4, z, 16, 18, 68), (z + 1), 16, 18, 238)
		a_6 := xaSimdZshuf64(xaSimdZshuf64(a_5, (z + 2), 17, 19, 68), (z + 3), 17, 19, 238)
		return xaSimdA2zLoad(a_6, (k + 1))
	}
}

// In-register 128-bit lane transpose (0xD8 = 216, self-inverse) over zmm(i..15).
// local
func xaSimdA2zXpose(acc any, i any) any {
	if (i == 16) {
		return acc
	} else {
		return xaSimdA2zXpose(xaSimdZshuf64(acc, i, i, i, 216), (i + 1))
	}
}

// Unpack zmm(4k..4k+3), XOR with saved R in [rsp + 256k] (and [rdi + 256k] when xorp), and store to [rdi + 256k].
// local
func xaSimdA2zStore(acc any, k any, xorp any) any {
	if (k == 4) {
		return acc
	} else {
		off := (k * 256)
		z := (k * 4)
		a := xaSimdZxormq(xaSimdZshuf64(acc, 16, z, (z + 1), 68), 16, 16, 4, off)
		a_2 := xaSimdZxormq(xaSimdZshuf64(a, 17, (z + 2), (z + 3), 68), 17, 17, 4, (off + 64))
		a_3 := xaSimdZxormq(xaSimdZshuf64(a_2, 18, z, (z + 1), 238), 18, 18, 4, (off + 128))
		a_4 := xaSimdZxormq(xaSimdZshuf64(a_3, 19, (z + 2), (z + 3), 238), 19, 19, 4, (off + 192))
		a_5 := func() any {
			if alTruthy(xorp) {
				return xaSimdZxormq(
					xaSimdZxormq(
						xaSimdZxormq(xaSimdZxormq(a_4, 16, 16, 7, off), 17, 17, 7, (off + 64)),
						18,
						18,
						7,
						(off + 128),
					),
					19,
					19,
					7,
					(off + 192),
				)
			} else {
				return a_4
			}
		}()
		a_6 := xaSimdZst(
			xaSimdZst(xaSimdZst(xaSimdZst(a_5, 7, off, 16), 7, (off + 64), 17), 7, (off + 128), 18),
			7,
			(off + 192),
			19,
		)
		return xaSimdA2zStore(a_6, (k + 1), xorp)
	}
}

// Emit `rt_argon2_fill_block_avx512(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
// Keeps the entire 1024-byte Argon2 state resident in zmm0..zmm15 across both passes with zero stack spills.
// local
func xaRtArgon2Avx512Onto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_argon2_fill_block_avx512"),
		cmpRi(6, 0),
		jcc("e", ".La2z_zero"),
		cmpRi(2, 0),
		jcc("e", ".La2z_zero"),
		subRi(4, 1032),
	)
	a1 := xaSimdA2zLoad(a0, 0)
	a2 := xaSimdA2zP2(xaSimdA2zP2(a1, 0, 1, 2, 3, 4, 5, 6, 7), 8, 9, 10, 11, 12, 13, 14, 15)
	a3 := xaSimdA2zXpose(a2, 0)
	a4 := xaSimdA2zP2(xaSimdA2zP2(a3, 0, 4, 8, 12, 1, 5, 9, 13), 2, 6, 10, 14, 3, 7, 11, 15)
	a5 := xaAsm(xaSimdA2zXpose(a4, 0), cmpRi(1, 0), jcc("ne", ".La2z_xor"))
	a6 := xaAsm(xaSimdA2zStore(a5, 0, nil), jmp(".La2z_wipe"), label(".La2z_xor"))
	a7 := xaAsm(xaSimdA2zStore(a6, 0, true), label(".La2z_wipe"))
	a8 := xaSimdZeroHiZmms(xaSimdVzeroall(xaSimdWipe64(xaSimdXxorq(a7, 0, 0, 0), 0, 16)), 16, 19)
	return xaAsm(a8, addRi(4, 1032), movRi(0, 1), ret(), label(".La2z_zero"), xorRr(0, 0), ret())
}

// Compact 3-byte VEX.128/256 helpers for the non-AVX-512 AVX2 Argon2 fallback leaf (zero EVEX bytes).
// local
func xaSimdVxp(l any, pp any, mm any, w any, v any, reg any, rm any) any {
	return []any{
		196,
		(func() any { if (reg < 8) { return 128 }; return 0 }() + 64 + func() any { if (rm < 8) { return 32 }; return 0 }() + mm),
		((w * 128) + ((15 - v) * 8) + (l * 4) + pp),
	}
}

// local
func xaSimdVx(acc any, l any, pp any, mm any, w any, v any, opc any, reg any, rm any, imm any) any {
	return xaSimdEmit(
		acc,
		append(
			xaSimdVxp(l, pp, mm, w, v, reg, rm),
			alCons(opc, alCons(xaSimdModrm(reg, rm), func() any { if (imm < 0) { return nil }; return []any{imm} }())),
		),
	)
}

// local
func xaSimdVxm(acc any, l any, pp any, mm any, w any, v any, opc any, reg any, base any, disp any, imm any) any {
	return xaSimdEmit(
		acc,
		append(
			xaSimdVxp(l, pp, mm, w, v, reg, base),
			alCons(opc, append(
				xaSimdMemop(reg, base, disp),
				func() any { if (imm < 0) { return nil }; return []any{imm} }(),
			)),
		),
	)
}

// local
func xaSimdVyLd(acc any, y any, base any, disp any) any {
	return xaSimdVxm(acc, 1, 2, 1, 0, 0, 111, y, base, disp, -1)
}

// local
func xaSimdVySt(acc any, base any, disp any, y any) any {
	return xaSimdVxm(acc, 1, 2, 1, 0, 0, 127, y, base, disp, -1)
}

// local
func xaSimdVyXor(acc any, dst any, a any, b any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, a, 239, dst, b, -1)
}

// local
func xaSimdVyXorm(acc any, dst any, a any, base any, disp any) any {
	return xaSimdVxm(acc, 1, 1, 1, 0, a, 239, dst, base, disp, -1)
}

// local
func xaSimdVyMulq(acc any, dst any, a any, b any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, a, 244, dst, b, -1)
}

// local
func xaSimdVyAddq(acc any, dst any, a any, b any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, a, 212, dst, b, -1)
}

// local
func xaSimdVyShufd(acc any, dst any, src any, imm any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, 0, 112, dst, src, imm)
}

// local
func xaSimdVyShufb(acc any, dst any, a any, b any) any {
	return xaSimdVx(acc, 1, 1, 2, 0, a, 0, dst, b, -1)
}

// local
func xaSimdVySrlq(acc any, dst any, src any, imm any) any {
	return xaSimdVx(acc, 1, 1, 1, 0, dst, 115, 2, src, imm)
}

// local
func xaSimdVyPermq(acc any, dst any, src any, imm any) any {
	return xaSimdVx(acc, 1, 1, 3, 1, 0, 0, dst, src, imm)
}

// local
func xaSimdVyXld(acc any, x any, base any, disp any) any {
	return xaSimdVxm(acc, 0, 2, 1, 0, 0, 111, x, base, disp, -1)
}

// local
func xaSimdVyXst(acc any, base any, disp any, x any) any {
	return xaSimdVxm(acc, 0, 2, 1, 0, 0, 127, x, base, disp, -1)
}

// local
func xaSimdVyIns128m(acc any, dst any, a any, base any, disp any) any {
	return xaSimdVxm(acc, 1, 1, 3, 0, a, 56, dst, base, disp, 1)
}

// local
func xaSimdVyExt128m(acc any, base any, disp any, src any) any {
	return xaSimdVxm(acc, 1, 1, 3, 0, 0, 57, src, base, disp, 1)
}

// Interleaved 2-row/2-col AVX2 GB over (a0..d0) and (a1..d1), temps ymm8/ymm9, masks ymm14 (ROR24) & ymm15 (ROR16).
// local
func xaSimdA2yAdd2(acc any, a0 any, b0 any, a1 any, b1 any) any {
	a := xaSimdVyMulq(xaSimdVyMulq(acc, 8, a0, b0), 9, a1, b1)
	a_2 := xaSimdVyAddq(xaSimdVyAddq(a, a0, a0, b0), a1, a1, b1)
	a_3 := xaSimdVyAddq(xaSimdVyAddq(a_2, 8, 8, 8), 9, 9, 9)
	return xaSimdVyAddq(xaSimdVyAddq(a_3, a0, a0, 8), a1, a1, 9)
}

// local
func xaSimdA2yGb2(acc any, a0 any, b0 any, c0 any, d0 any, a1 any, b1 any, c1 any, d1 any) any {
	a := xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(acc, a0, b0, a1, b1), d0, d0, a0), d1, d1, a1)
	a_2 := xaSimdVyShufd(xaSimdVyShufd(a, d0, d0, 177), d1, d1, 177)
	a_3 := xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(a_2, c0, d0, c1, d1), b0, b0, c0), b1, b1, c1)
	a_4 := xaSimdVyShufb(xaSimdVyShufb(a_3, b0, b0, 14), b1, b1, 14)
	a_5 := xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(a_4, a0, b0, a1, b1), d0, d0, a0), d1, d1, a1)
	a_6 := xaSimdVyShufb(xaSimdVyShufb(a_5, d0, d0, 15), d1, d1, 15)
	a_7 := xaSimdVyXor(xaSimdVyXor(xaSimdA2yAdd2(a_6, c0, d0, c1, d1), b0, b0, c0), b1, b1, c1)
	a_8 := xaSimdVySrlq(xaSimdVySrlq(a_7, 8, b0, 63), 9, b1, 63)
	a_9 := xaSimdVyAddq(xaSimdVyAddq(a_8, b0, b0, b0), b1, b1, b1)
	return xaSimdVyXor(xaSimdVyXor(a_9, b0, b0, 8), b1, b1, 9)
}

// local
func xaSimdA2yP2(acc any) any {
	a := xaSimdA2yGb2(acc, 0, 1, 2, 3, 4, 5, 6, 7)
	a_2 := xaSimdVyPermq(xaSimdVyPermq(a, 1, 1, 57), 5, 5, 57)
	a_3 := xaSimdVyPermq(xaSimdVyPermq(a_2, 2, 2, 78), 6, 6, 78)
	a_4 := xaSimdVyPermq(xaSimdVyPermq(a_3, 3, 3, 147), 7, 7, 147)
	a_5 := xaSimdA2yGb2(a_4, 0, 1, 2, 3, 4, 5, 6, 7)
	a_6 := xaSimdVyPermq(xaSimdVyPermq(a_5, 1, 1, 147), 5, 5, 147)
	a_7 := xaSimdVyPermq(xaSimdVyPermq(a_6, 2, 2, 78), 6, 6, 78)
	return xaSimdVyPermq(xaSimdVyPermq(a_7, 3, 3, 57), 7, 7, 57)
}

// Constant-rsp unrolled helpers for rt_argon2_fill_block_avx2 (statically verified by alien-ir-verify --ct-leaf).
// local
func xaSimdA2yLoadLp(acc any, k any) any {
	if (k == 8) {
		return acc
	} else {
		off := (k * 128)
		a := xaSimdVyXorm(xaSimdVyLd(acc, 0, 6, off), 0, 0, 2, off)
		a_2 := xaSimdVyXorm(xaSimdVyLd(a, 1, 6, (off + 32)), 1, 1, 2, (off + 32))
		a_3 := xaSimdVyXorm(xaSimdVyLd(a_2, 2, 6, (off + 64)), 2, 2, 2, (off + 64))
		a_4 := xaSimdVyXorm(xaSimdVyLd(a_3, 3, 6, (off + 96)), 3, 3, 2, (off + 96))
		a_5 := xaSimdVySt(
			xaSimdVySt(xaSimdVySt(xaSimdVySt(a_4, 4, off, 0), 4, (off + 32), 1), 4, (off + 64), 2),
			4,
			(off + 96),
			3,
		)
		a_6 := xaSimdVySt(
			xaSimdVySt(
				xaSimdVySt(xaSimdVySt(a_5, 4, (off + 1024), 0), 4, (off + 1056), 1),
				4,
				(off + 1088),
				2,
			),
			4,
			(off + 1120),
			3,
		)
		return xaSimdA2yLoadLp(a_6, (k + 1))
	}
}

// local
func xaSimdA2yRowsLp(acc any, k any) any {
	if (k == 4) {
		return acc
	} else {
		b := (1024 + (k * 256))
		a := xaSimdA2yP2(
			xaSimdVyLd(
				xaSimdVyLd(
					xaSimdVyLd(
						xaSimdVyLd(
							xaSimdVyLd(
								xaSimdVyLd(xaSimdVyLd(xaSimdVyLd(acc, 0, 4, b), 1, 4, (b + 32)), 2, 4, (b + 64)),
								3,
								4,
								(b + 96),
							),
							4,
							4,
							(b + 128),
						),
						5,
						4,
						(b + 160),
					),
					6,
					4,
					(b + 192),
				),
				7,
				4,
				(b + 224),
			),
		)
		a_2 := xaSimdVySt(
			xaSimdVySt(
				xaSimdVySt(
					xaSimdVySt(
						xaSimdVySt(
							xaSimdVySt(xaSimdVySt(xaSimdVySt(a, 4, b, 0), 4, (b + 32), 1), 4, (b + 64), 2),
							4,
							(b + 96),
							3,
						),
						4,
						(b + 128),
						4,
					),
					4,
					(b + 160),
					5,
				),
				4,
				(b + 192),
				6,
			),
			4,
			(b + 224),
			7,
		)
		return xaSimdA2yRowsLp(a_2, (k + 1))
	}
}

// local
func xaSimdA2yColsLp(acc any, k any) any {
	if (k == 4) {
		return acc
	} else {
		b := (1024 + (k * 32))
		a := xaSimdA2yP2(
			xaSimdVyIns128m(
				xaSimdVyXld(
					xaSimdVyIns128m(
						xaSimdVyXld(
							xaSimdVyIns128m(
								xaSimdVyXld(
									xaSimdVyIns128m(
										xaSimdVyXld(
											xaSimdVyIns128m(
												xaSimdVyXld(
													xaSimdVyIns128m(
														xaSimdVyXld(
															xaSimdVyIns128m(
																xaSimdVyXld(xaSimdVyIns128m(xaSimdVyXld(acc, 0, 4, b), 0, 0, 4, (b + 128)), 1, 4, (b + 256)),
																1,
																1,
																4,
																(b + 384),
															),
															2,
															4,
															(b + 512),
														),
														2,
														2,
														4,
														(b + 640),
													),
													3,
													4,
													(b + 768),
												),
												3,
												3,
												4,
												(b + 896),
											),
											4,
											4,
											(b + 16),
										),
										4,
										4,
										4,
										(b + 144),
									),
									5,
									4,
									(b + 272),
								),
								5,
								5,
								4,
								(b + 400),
							),
							6,
							4,
							(b + 528),
						),
						6,
						6,
						4,
						(b + 656),
					),
					7,
					4,
					(b + 784),
				),
				7,
				7,
				4,
				(b + 912),
			),
		)
		a_2 := xaSimdVyExt128m(
			xaSimdVyXst(
				xaSimdVyExt128m(
					xaSimdVyXst(
						xaSimdVyExt128m(
							xaSimdVyXst(
								xaSimdVyExt128m(
									xaSimdVyXst(
										xaSimdVyExt128m(
											xaSimdVyXst(
												xaSimdVyExt128m(
													xaSimdVyXst(
														xaSimdVyExt128m(
															xaSimdVyXst(xaSimdVyExt128m(xaSimdVyXst(a, 4, b, 0), 4, (b + 128), 0), 4, (b + 256), 1),
															4,
															(b + 384),
															1,
														),
														4,
														(b + 512),
														2,
													),
													4,
													(b + 640),
													2,
												),
												4,
												(b + 768),
												3,
											),
											4,
											(b + 896),
											3,
										),
										4,
										(b + 16),
										4,
									),
									4,
									(b + 144),
									4,
								),
								4,
								(b + 272),
								5,
							),
							4,
							(b + 400),
							5,
						),
						4,
						(b + 528),
						6,
					),
					4,
					(b + 656),
					6,
				),
				4,
				(b + 784),
				7,
			),
			4,
			(b + 912),
			7,
		)
		return xaSimdA2yColsLp(a_2, (k + 1))
	}
}

// local
func xaSimdA2yStoreLp(acc any, k any, xorp any) any {
	if (k == 8) {
		return acc
	} else {
		off := (k * 128)
		a := xaSimdVyXorm(xaSimdVyLd(acc, 0, 4, off), 0, 0, 4, (off + 1024))
		a_2 := xaSimdVyXorm(xaSimdVyLd(a, 1, 4, (off + 32)), 1, 1, 4, (off + 1056))
		a_3 := xaSimdVyXorm(xaSimdVyLd(a_2, 2, 4, (off + 64)), 2, 2, 4, (off + 1088))
		a_4 := xaSimdVyXorm(xaSimdVyLd(a_3, 3, 4, (off + 96)), 3, 3, 4, (off + 1120))
		a_5 := func() any {
			if alTruthy(xorp) {
				return xaSimdVyXorm(
					xaSimdVyXorm(
						xaSimdVyXorm(xaSimdVyXorm(a_4, 0, 0, 7, off), 1, 1, 7, (off + 32)),
						2,
						2,
						7,
						(off + 64),
					),
					3,
					3,
					7,
					(off + 96),
				)
			} else {
				return a_4
			}
		}()
		a_6 := xaSimdVySt(
			xaSimdVySt(xaSimdVySt(xaSimdVySt(a_5, 7, off, 0), 7, (off + 32), 1), 7, (off + 64), 2),
			7,
			(off + 96),
			3,
		)
		return xaSimdA2yStoreLp(a_6, (k + 1), xorp)
	}
}

// local
func xaSimdVyWipe(acc any, off any, n any) any {
	if (n == 0) {
		return acc
	} else {
		return xaSimdVyWipe(xaSimdVySt(acc, 4, off, 0), (off + 32), (n - 1))
	}
}

// Emit `rt_argon2_fill_block_avx2(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
// Frame 2120 B: [0..1023] R, [1024..2047] Z, [2048..2079] ROR24 mask, [2080..2111] ROR16 mask (wiped on exit).
// local
func xaRtArgon2Avx2Onto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_argon2_fill_block_avx2"),
		cmpRi(6, 0),
		jcc("e", ".La2y_zero"),
		cmpRi(2, 0),
		jcc("e", ".La2y_zero"),
		subRi(4, 2120),
	)
	a1 := xaSimdVyLd(
		xaSimdVyLd(
			xaSimdStoreU32s(
				xaSimdStoreU32s(
					a0,
					0,
					2048,
					[]any{100992003, 33619975, 235736075, 168364047, 100992003, 33619975, 235736075, 168364047},
				),
				0,
				2080,
				[]any{84148994, 16779014, 218893066, 151523086, 84148994, 16779014, 218893066, 151523086},
			),
			14,
			4,
			2048,
		),
		15,
		4,
		2080,
	)
	a2 := xaSimdA2yColsLp(xaSimdA2yRowsLp(xaSimdA2yLoadLp(a1, 0), 0), 0)
	a3 := xaAsm(a2, cmpRi(1, 0), jcc("ne", ".La2y_stx"))
	a4 := xaAsm(xaSimdA2yStoreLp(a3, 0, nil), jmp(".La2y_wipe"), label(".La2y_stx"))
	a5 := xaAsm(xaSimdA2yStoreLp(a4, 0, true), label(".La2y_wipe"), vpxorYyy(0, 0, 0))
	return xaAsm(
		xaSimdVzeroall(xaSimdVyWipe(a5, 0, 66)),
		addRi(4, 2120),
		movRi(0, 1),
		ret(),
		label(".La2y_zero"),
		xorRr(0, 0),
		ret(),
	)
}

// Emit one two-slot entry's compare, masked loads and optional merge into the accumulators.
// local
func xaEccLkpE2(acc any, idx any, m any, tmp any, a0 any, a1 any, off any, init any) any {
	l0 := xaAeadVxm(
		xaAeadVx(acc, 1, 1, 1, idx, 118, m, 7, -1),
		1,
		1,
		1,
		m,
		219,
		func() any { if alTruthy(init) { return a0 }; return tmp }(),
		6,
		off,
		-1,
	)
	l1 := xaAeadVxm(
		func() any { if alTruthy(init) { return l0 }; return xaAeadVpor(l0, a0, a0, tmp) }(),
		1,
		1,
		1,
		m,
		219,
		func() any { if alTruthy(init) { return a1 }; return tmp }(),
		6,
		(off + 32),
		-1,
	)
	if alTruthy(init) {
		return l1
	} else {
		return xaAeadVpor(l1, a1, a1, tmp)
	}
}

// Unroll the full eight-entry scan with independent even and odd accumulators, then merge and store.
// local
func xaEccLkpC2e8(acc any, j any) any {
	if (j == 4) {
		return xaAeadYst(xaAeadYst(xaAeadVpor(xaAeadVpor(acc, 0, 0, 10), 1, 1, 11), 7, 0, 0), 7, 32, 1)
	} else {
		a0 := func() any { if (j == 0) { return acc }; return xaAeadVx(xaAeadVx(acc, 1, 1, 1, 8, 254, 8, 6, -1), 1, 1, 1, 9, 254, 9, 6, -1) }()
		return xaEccLkpC2e8(
			xaEccLkpE2(
				xaEccLkpE2(a0, 8, 3, 5, 0, 1, (j * 128), (j == 0)),
				9,
				4,
				2,
				10,
				11,
				((j * 128) + 64),
				(j == 0),
			),
			(j + 1),
		)
	}
}

// Expand AES-128 round keys 1..10 from xmm0 into `[rsp + 16..175]`.
// local
func xaSimdAes128ExpLp(acc any, rcons any, off any) any {
	if (rcons == nil) {
		return acc
	} else {
		return xaSimdAes128ExpLp(xaSimdRkStep(acc, 0, 0, alHead(rcons), 255, off), alTail(rcons), (off + 16))
	}
}

// Expand 16-byte AES-128 key at `[base + disp]` into `[rsp + 0..175]`.
// local
func xaSimdAes128Expand(acc any, base any, disp any) any {
	return xaSimdAes128ExpLp(
		xaAsm(acc, movdquXm(0, base, disp), movdquMx(4, 0, 0)),
		[]any{1, 2, 4, 8, 16, 32, 64, 128, 27, 54},
		16,
	)
}

// Apply `nr` AES encryption rounds to `blk` with round keys at `[rsp + 0..16*nr]`.
// local
func xaSimdEnc1NrLp(acc any, blk any, off any, last any) any {
	if (off == last) {
		return xaSimdAesenclast(xaAsm(acc, movdquXm(15, 4, last)), blk, 15)
	} else {
		return xaSimdEnc1NrLp(xaSimdAesenc(xaAsm(acc, movdquXm(15, 4, off)), blk, 15), blk, (off + 16), last)
	}
}

// Encrypt 1 block in `blk` with `nr` rounds (10 or 14) using round keys at `[rsp + 0..]`.
// local
func xaSimdEnc1Nr(acc any, blk any, nr any) any {
	return xaSimdEnc1NrLp(xaAsm(acc, movdquXm(15, 4, 0), pxorXx(blk, 15)), blk, 16, (nr * 16))
}

// Apply `nr` AES decryption rounds to `blk` using forward round keys at `[rsp + 0..16*nr]` via on-the-fly `aesimc`.
// local
func xaSimdDec1NrLp(acc any, blk any, off any) any {
	if (off == 0) {
		return xaSimdAesdeclast(xaAsm(acc, movdquXm(15, 4, 0)), blk, 15)
	} else {
		return xaSimdDec1NrLp(
			xaSimdAesdec(xaSimdAesimc(xaAsm(acc, movdquXm(15, 4, off)), 15, 15), blk, 15),
			blk,
			(off - 16),
		)
	}
}

// Decrypt 1 block in `blk` with `nr` rounds (10 or 14) using forward round keys at `[rsp + 0..]`.
// local
func xaSimdDec1Nr(acc any, blk any, nr any) any {
	top := (nr * 16)
	return xaSimdDec1NrLp(xaAsm(acc, movdquXm(15, 4, top), pxorXx(blk, 15)), blk, (top - 16))
}

// Apply `nr` AES encryption rounds to 4 blocks in `xmm0..xmm3` with round keys at `[rsp + 0..16*nr]`.
// local
func xaSimdEnc4NrLp(acc any, off any, last any) any {
	if (off == last) {
		a0 := xaAsm(acc, movdquXm(15, 4, last))
		a1 := xaSimdAesenclast(xaSimdAesenclast(a0, 0, 15), 1, 15)
		return xaSimdAesenclast(xaSimdAesenclast(a1, 2, 15), 3, 15)
	} else {
		a0 := xaAsm(acc, movdquXm(15, 4, off))
		a1 := xaSimdAesenc(xaSimdAesenc(a0, 0, 15), 1, 15)
		return xaSimdEnc4NrLp(xaSimdAesenc(xaSimdAesenc(a1, 2, 15), 3, 15), (off + 16), last)
	}
}

// Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
func xaSimdEnc4Nr(acc any, nr any) any {
	return xaSimdEnc4NrLp(
		xaAsm(acc, movdquXm(15, 4, 0), pxorXx(0, 15), pxorXx(1, 15), pxorXx(2, 15), pxorXx(3, 15)),
		16,
		(nr * 16),
	)
}

// Emit `rt_aead_aes_ecb_hw(rdi = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
// local
func xaRtAeadAesEcbOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_aead_aes_ecb_hw"),
		subRi(4, 248),
		movRr(8, 7),
		movRm(6, 8, 0),
		movRm(0, 8, 24),
		movRm(1, 8, 32),
		cmpRi(0, 14),
		jcc("e", ".Laecb_256"),
	)
	a1 := xaAsm(
		xaSimdAes128Expand(a0, 6, 0),
		movRm(2, 8, 8),
		movdquXm(3, 2, 0),
		cmpRi(1, 0),
		jcc("ne", ".Laecb_128d"),
	)
	a2 := xaAsm(xaSimdEnc1Nr(a1, 3, 10), jmp(".Laecb_st"), label(".Laecb_128d"))
	a3 := xaAsm(xaSimdDec1Nr(a2, 3, 10), jmp(".Laecb_st"), label(".Laecb_256"))
	a4 := xaAsm(
		xaSimdAes256Expand(a3, 6, 0),
		movRm(2, 8, 8),
		movdquXm(3, 2, 0),
		cmpRi(1, 0),
		jcc("ne", ".Laecb_256d"),
	)
	a5 := xaAsm(xaSimdEnc1Nr(a4, 3, 14), jmp(".Laecb_st"), label(".Laecb_256d"))
	a6 := xaAsm(
		xaSimdDec1Nr(a5, 3, 14),
		label(".Laecb_st"),
		movRm(2, 8, 16),
		movdquMx(2, 0, 3),
		pxorXx(1, 1),
	)
	return xaAsm(xaSimdZeroXmms(xaSimdWipe16(a6, 0, 15), 0), addRi(4, 248), xorRr(0, 0), ret())
}

// Emit `rt_aead_aes128_cbcmac_hw(rdi = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
// local
func xaRtAeadAes128CbcmacOnto(acc any) any {
	a0 := xaAsm(acc, label("rt_aead_aes128_cbcmac_hw"), subRi(4, 184), movRr(8, 7), movRm(6, 8, 0))
	a1 := xaAsm(
		xaSimdAes128Expand(a0, 6, 0),
		movRm(2, 8, 8),
		movdquXm(3, 2, 0),
		movRm(6, 8, 16),
		movRm(1, 8, 24),
		label(".Lacm_lp"),
		cmpRi(1, 0),
		jcc("e", ".Lacm_dn"),
		movdquXm(4, 6, 0),
		pxorXx(3, 4),
	)
	a2 := xaAsm(
		xaSimdEnc1Nr(a1, 3, 10),
		addRi(6, 16),
		subRi(1, 1),
		jmp(".Lacm_lp"),
		label(".Lacm_dn"),
		movRm(2, 8, 32),
		movdquMx(2, 0, 3),
		pxorXx(1, 1),
	)
	return xaAsm(xaSimdZeroXmms(xaSimdWipe16(a2, 0, 11), 0), addRi(4, 184), xorRr(0, 0), ret())
}

// Emit `rt_aead_aes128_ctr_hw(rdi = ctx {key, iv, in, in_len, out}) -> 0` (4-block pipelined CTR32BE, full wipe).
// local
func xaRtAeadAes128CtrOnto(acc any) any {
	a0 := xaAsm(acc, label("rt_aead_aes128_ctr_hw"), subRi(4, 248), movRr(8, 7), movRm(6, 8, 0))
	a1 := xaSimdStoreU32s(
		xaSimdStoreU32s(
			xaSimdAes128Expand(a0, 6, 0),
			0,
			192,
			[]any{202182159, 134810123, 67438087, 66051},
		),
		0,
		208,
		[]any{1, 0, 0, 0},
	)
	a2 := xaAsm(
		a1,
		movdquXm(6, 4, 192),
		movdquXm(7, 4, 208),
		movRm(2, 8, 8),
		movdquXm(11, 2, 0),
		pshufbXx(11, 6),
		movRm(6, 8, 16),
		movRm(1, 8, 24),
		movRm(2, 8, 32),
		label(".Lactr_b4"),
		cmpRi(1, 64),
		jcc("b", ".Lactr_b1"),
		movdqaXx(0, 11),
		movdqaXx(1, 11),
	)
	a3 := xaSimdPaddd(a2, 1, 7)
	a4 := xaSimdPaddd(xaAsm(a3, movdqaXx(2, 1)), 2, 7)
	a5 := xaSimdPaddd(xaAsm(a4, movdqaXx(3, 2)), 3, 7)
	a6 := xaSimdPaddd(xaAsm(a5, movdqaXx(11, 3)), 11, 7)
	a7 := xaAsm(
		xaSimdEnc4Nr(xaAsm(a6, pshufbXx(0, 6), pshufbXx(1, 6), pshufbXx(2, 6), pshufbXx(3, 6)), 10),
		movdquXm(4, 6, 0),
		movdquXm(5, 6, 16),
		movdquXm(12, 6, 32),
		movdquXm(13, 6, 48),
		pxorXx(0, 4),
		pxorXx(1, 5),
		pxorXx(2, 12),
		pxorXx(3, 13),
		movdquMx(2, 0, 0),
		movdquMx(2, 16, 1),
		movdquMx(2, 32, 2),
		movdquMx(2, 48, 3),
		addRi(6, 64),
		addRi(2, 64),
		subRi(1, 64),
		jmp(".Lactr_b4"),
		label(".Lactr_b1"),
		cmpRi(1, 16),
		jcc("b", ".Lactr_rem"),
		movdqaXx(0, 11),
	)
	a8 := xaAsm(
		xaSimdEnc1Nr(xaAsm(xaSimdPaddd(a7, 11, 7), pshufbXx(0, 6)), 0, 10),
		movdquXm(4, 6, 0),
		pxorXx(0, 4),
		movdquMx(2, 0, 0),
		addRi(6, 16),
		addRi(2, 16),
		subRi(1, 16),
		jmp(".Lactr_b1"),
		label(".Lactr_rem"),
		cmpRi(1, 0),
		jcc("e", ".Lactr_dn"),
		movdqaXx(0, 11),
		pshufbXx(0, 6),
	)
	a9 := xaAsm(
		xaSimdEnc1Nr(a8, 0, 10),
		movdquMx(4, 176, 0),
		xorRr(10, 10),
		label(".Lactr_rlp"),
		movzxRm8(0, 6, 0),
		movRr(11, 4),
		addRi(11, 176),
		addRr(11, 10),
		movzxRm8(9, 11, 0),
		xorRr(9, 0),
		movMr8(2, 0, 9),
		addRi(6, 1),
		addRi(2, 1),
		addRi(10, 1),
		cmpRr(10, 1),
		jcc("b", ".Lactr_rlp"),
		label(".Lactr_dn"),
		xorRr(9, 9),
		pxorXx(1, 1),
	)
	return xaAsm(xaSimdZeroXmms(xaSimdWipe16(a9, 0, 15), 0), addRi(4, 248), xorRr(0, 0), ret())
}

// True when any AES block-mode builtin in `xa_air_rt_w1_data_sha1.aln` is present in `rt-names`.
func xaRtAeadSimdNeededP(rtNames any) any {
	return ((!(xaSbHasP("rt_b_bytes_aes256_ecb_block", rtNames) == nil)) ||
		(!(xaSbHasP("rt_b_bytes_aes128_ecb_decrypt_block", rtNames) == nil)) ||
		(!(xaSbHasP("rt_b_bytes_aes256_ecb_decrypt_block", rtNames) == nil)) ||
		(!(xaSbHasP("rt_b_bytes_aes128_cbc_mac", rtNames) == nil)) ||
		(!(xaSbHasP("rt_b_bytes_aes128_ctr32be", rtNames) == nil)))
}

// Collect the SIMD entrypoints so the linker can retain each leaf only when reachable.
func xaRtAeadSimdX64Ir() any {
	return reverse(
		func() any {
			__th_1 := nil
			__th_2 := xaRtAeadChacha20Avx512Onto(__th_1)
			__th_3 := xaRtSha512Avx512Onto(__th_2)
			__th_4 := xaRtAeadSivOnto(__th_3)
			__th_5 := xaRtKeccak1xAvx512Onto(__th_4)
			__th_6 := xaRtKeccak1xAbsorbAvx512Onto(__th_5)
			__th_7 := xaRtArgon2Avx512Onto(__th_6)
			__th_8 := xaRtArgon2Avx2Onto(__th_7)
			__th_9 := xaRtAeadAesEcbOnto(__th_8)
			__th_10 := xaRtAeadAes128CbcmacOnto(__th_9)
			return xaRtAeadAes128CtrOnto(__th_10)
		}(),
	)
}

// Emit `adcx` (`pfx` = 102) or `adox` (`pfx` = 243) `r64 dst, r64 src`.
// local
func xaP384Adx(acc any, pfx any, dst any, src any) any {
	return xaSimdEmit(
		acc,
		[]any{
			pfx,
			(72 + func() any { if (dst >= 8) { return 4 }; return 0 }() + func() any { if (src >= 8) { return 1 }; return 0 }()),
			15,
			56,
			246,
			xaSimdModrm(dst, src),
		},
	)
}

// Emit REX.W group-1 `op r64, imm8` (`ext`: 0 add, 2 adc, 3 sbb, 5 sub; sign-extended imm8).
// local
func xaP384Grp1I8(acc any, ext any, r any, imm any) any {
	return xaSimdEmit(
		acc,
		[]any{
			(72 + func() any { if (r >= 8) { return 1 }; return 0 }()),
			131,
			(192 + (ext * 8) + alMod(r, 8)),
			(imm & 255),
		},
	)
}

// Emit BMI2 `mulx hi, lo, src` (`hi:lo = rdx * src`, flags untouched).
// local
func xaP384Mulx(acc any, hi any, lo any, src any) any {
	return xaSimdVx(acc, 0, 3, 2, 1, lo, 246, hi, src, -1)
}

// Emit BMI2 `mulx hi, lo, [base + disp]` (`hi:lo = rdx * m64`, flags untouched).
// local
func xaP384MulxM(acc any, hi any, lo any, base any, disp any) any {
	return xaSimdVxm(acc, 0, 3, 2, 1, lo, 246, hi, base, disp, -1)
}

// Emit `sub r64, [base + disp]` or `sbb r64, [base + disp]`.
// local
func xaP384SubqM(acc any, r any, base any, disp any) any {
	return xaSimdGm(acc, []any{43}, r, base, disp, nil)
}

// local
func xaP384SbbqM(acc any, r any, base any, disp any) any {
	return xaSimdGm(acc, []any{27}, r, base, disp, nil)
}

// Store six 64-bit registers `r0..r5` into `[base + 0..40]`.
// local
func xaP384Store6(acc any, base any, r0 any, r1 any, r2 any, r3 any, r4 any, r5 any) any {
	return xaSimdStq(
		xaSimdStq(
			xaSimdStq(
				xaSimdStq(xaSimdStq(xaSimdStq(acc, base, 0, r0), base, 8, r1), base, 16, r2),
				base,
				24,
				r3,
			),
			base,
			32,
			r4,
		),
		base,
		40,
		r5,
	)
}

// Zero all caller-saved GPRs and flags, restore `r15..r12, rbp, rbx`, and return `rax = 1`.
// local
func xaP384LeafExit(acc any) any {
	return xaAsm(
		acc,
		xorRr(1, 1),
		xorRr(2, 2),
		xorRr(6, 6),
		xorRr(7, 7),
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

// Emit one multiply-free sparse P-384 Montgomery reduction step on `(t7:t6:t5:t4:t3:t2:t1:t0)`.
// Eliminates `t0` using `-p384^-1 = 2^32 + 1 mod 2^64` and `p384 = 2^384 - 2^128 - 2^96 + 2^32 - 1`.
// When `next-off >= 0`, folds `[rsp + next-off]` into `t7` with carry into freshly zeroed `t0`.
// local
func xaP384RedStep(acc any, t0 any, t1 any, t2 any, t3 any, t4 any, t5 any, t6 any, t7 any, nextOff any) any {
	a0 := xaAsm(acc, movRr(0, t0), shlRi(0, 32), movRr(3, t0), xorRr(5, 5), addRr(3, 0))
	a1 := xaAsm(xaP384Grp1I8(a0, 2, 5, 0), movRr(1, 3), shrRi(1, 32), addRr(5, 1), addRr(t1, 5))
	a2 := xaP384Grp1I8(
		xaP384Grp1I8(xaP384Grp1I8(xaP384Grp1I8(a1, 2, t2, 0), 2, t3, 0), 2, t4, 0),
		2,
		t5,
		0,
	)
	a3 := xaAsm(xaP384Grp1I8(xaAsm(a2, adcRr(t6, 3)), 2, t7, 0), xorRr(5, 5), addRr(1, 3))
	a4 := xaAsm(xaP384Grp1I8(a3, 2, 5, 0), subRr(t1, 0), sbbRr(t2, 1), sbbRr(t3, 5))
	a5 := xaP384Grp1I8(
		xaP384Grp1I8(xaP384Grp1I8(xaP384Grp1I8(a4, 3, t4, 0), 3, t5, 0), 3, t6, 0),
		3,
		t7,
		0,
	)
	if (nextOff < 0) {
		return a5
	} else {
		return xaP384Grp1I8(xaSimdAddqM(xaAsm(a5, xorRr(t0, t0)), t7, 4, nextOff), 2, t0, 0)
	}
}

// Branch-free canonical conditional subtraction of `P384` from `(rtop : r5 : r4 : r3 : r2 : r1 : r0) < 2*P384`.
// Clobbers `rax, rcx, rdx, rbx, rbp, rsi` and `rtop`; preserves `rdi` and `rsp`.
// local
func xaP384Csub(acc any, r0 any, r1 any, r2 any, r3 any, r4 any, r5 any, rtop any) any {
	a0 := xaAsm(
		acc,
		movRi(0, 4294967295),
		movRi(1, -4294967296),
		movRr(3, r0),
		subRr(3, 0),
		movRr(5, r1),
		sbbRr(5, 1),
		movRr(2, r2),
	)
	a1 := xaP384Grp1I8(xaAsm(xaP384Grp1I8(a0, 3, 2, -2), movRr(6, r3)), 3, 6, -1)
	a2 := xaP384Grp1I8(xaAsm(a1, movRr(0, r4)), 3, 0, -1)
	a3 := xaP384Grp1I8(xaAsm(a2, movRr(1, r5)), 3, 1, -1)
	a4 := xaP384Grp1I8(a3, 3, rtop, 0)
	return xaAsm(
		a4,
		cmovcc("ae", r0, 3),
		cmovcc("ae", r1, 5),
		cmovcc("ae", r2, 2),
		cmovcc("ae", r3, 6),
		cmovcc("ae", r4, 0),
		cmovcc("ae", r5, 1),
	)
}

// Emit one CIOS multiply-accumulate row `t0..t7 += [rsi+0..40] * [[rsp+0]+off]` (`t7` zeroed on entry).
// local
func xaP384MulRow(acc any, off any, t0 any, t1 any, t2 any, t3 any, t4 any, t5 any, t6 any, t7 any) any {
	a0 := xaAsm(xaSimdLdq(xaSimdLdq(acc, 2, 4, 0), 2, 2, off), xorRr(t7, t7))
	a1 := xaP384Adx(xaP384Adx(xaP384MulxM(a0, 1, 0, 6, 0), 102, t0, 0), 243, t1, 1)
	a2 := xaP384Adx(xaP384Adx(xaP384MulxM(a1, 1, 0, 6, 8), 102, t1, 0), 243, t2, 1)
	a3 := xaP384Adx(xaP384Adx(xaP384MulxM(a2, 1, 0, 6, 16), 102, t2, 0), 243, t3, 1)
	a4 := xaP384Adx(xaP384Adx(xaP384MulxM(a3, 1, 0, 6, 24), 102, t3, 0), 243, t4, 1)
	a5 := xaP384Adx(xaP384Adx(xaP384MulxM(a4, 1, 0, 6, 32), 102, t4, 0), 243, t5, 1)
	a6 := xaAsm(xaP384Adx(xaP384Adx(xaP384MulxM(a5, 1, 0, 6, 40), 102, t5, 0), 243, t6, 1), movRi(0, 0))
	return xaP384Adx(xaP384Adx(xaP384Adx(a6, 102, t6, 0), 243, t7, 0), 102, t7, 0)
}

// Emit `rt_p384_mont_mul_hw(rdi = d, rsi = a, rdx = b) -> 1`: register-only CIOS 6x64 P-384 Montgomery product.
// Zero stack secrets (only public pointers `d` and `b` are saved); full caller-saved GPR and flag scrub on exit.
// local
func xaRtP384MulOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_p384_mont_mul_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		push(7),
		push(2),
	)
	a1 := xaP384MulxM(xaSimdLdq(a0, 2, 2, 0), 9, 8, 6, 0)
	a2 := xaAsm(xaP384MulxM(a1, 10, 0, 6, 8), addRr(9, 0))
	a3 := xaAsm(xaP384MulxM(a2, 11, 0, 6, 16), adcRr(10, 0))
	a4 := xaAsm(xaP384MulxM(a3, 12, 0, 6, 24), adcRr(11, 0))
	a5 := xaAsm(xaP384MulxM(a4, 13, 0, 6, 32), adcRr(12, 0))
	a6 := xaAsm(xaP384Grp1I8(xaAsm(xaP384MulxM(a5, 14, 0, 6, 40), adcRr(13, 0)), 2, 14, 0), xorRr(15, 15))
	a7 := xaP384RedStep(
		xaP384MulRow(
			xaP384RedStep(a6, 8, 9, 10, 11, 12, 13, 14, 15, -1),
			8,
			9,
			10,
			11,
			12,
			13,
			14,
			15,
			8,
		),
		9,
		10,
		11,
		12,
		13,
		14,
		15,
		8,
		-1,
	)
	a8 := xaP384RedStep(
		xaP384MulRow(a7, 16, 10, 11, 12, 13, 14, 15, 8, 9),
		10,
		11,
		12,
		13,
		14,
		15,
		8,
		9,
		-1,
	)
	a9 := xaP384RedStep(
		xaP384MulRow(a8, 24, 11, 12, 13, 14, 15, 8, 9, 10),
		11,
		12,
		13,
		14,
		15,
		8,
		9,
		10,
		-1,
	)
	a10 := xaP384RedStep(
		xaP384MulRow(a9, 32, 12, 13, 14, 15, 8, 9, 10, 11),
		12,
		13,
		14,
		15,
		8,
		9,
		10,
		11,
		-1,
	)
	a11 := xaP384RedStep(
		xaP384MulRow(a10, 40, 13, 14, 15, 8, 9, 10, 11, 12),
		13,
		14,
		15,
		8,
		9,
		10,
		11,
		12,
		-1,
	)
	a12 := xaAsm(xaP384Csub(a11, 14, 15, 8, 9, 10, 11, 12), pop(2), pop(7))
	return xaP384LeafExit(xaP384Store6(a12, 7, 14, 15, 8, 9, 10, 11))
}

// Emit the 15 triangular cross products of `[rsi]^2` into `[rsp+8..80]` (words `t[1..10]`).
// local
func xaP384SqCross(acc any) any {
	a0 := xaSimdStq(xaP384MulxM(xaSimdLdq(acc, 2, 6, 0), 9, 8, 6, 8), 4, 8, 8)
	a1 := xaAsm(xaP384MulxM(a0, 10, 0, 6, 16), addRr(9, 0))
	a2 := xaAsm(xaP384MulxM(a1, 11, 0, 6, 24), adcRr(10, 0))
	a3 := xaAsm(xaP384MulxM(a2, 12, 0, 6, 32), adcRr(11, 0))
	a4 := xaP384Grp1I8(xaAsm(xaP384MulxM(a3, 13, 0, 6, 40), adcRr(12, 0)), 2, 13, 0)
	a5 := xaAsm(xaSimdLdq(a4, 2, 6, 8), xorRr(14, 14))
	a6 := xaP384Adx(xaP384Adx(xaP384MulxM(a5, 1, 0, 6, 16), 102, 10, 0), 243, 11, 1)
	a7 := xaP384Adx(xaP384Adx(xaP384MulxM(a6, 1, 0, 6, 24), 102, 11, 0), 243, 12, 1)
	a8 := xaP384Adx(xaP384Adx(xaP384MulxM(a7, 1, 0, 6, 32), 102, 12, 0), 243, 13, 1)
	a9 := xaP384Adx(
		xaAsm(xaP384Adx(xaP384Adx(xaP384MulxM(a8, 1, 0, 6, 40), 102, 13, 0), 243, 14, 1), movRi(0, 0)),
		102,
		14,
		0,
	)
	a10 := xaAsm(xaSimdLdq(xaSimdStq(xaSimdStq(a9, 4, 16, 9), 4, 24, 10), 2, 6, 16), xorRr(15, 15))
	a11 := xaP384Adx(xaP384Adx(xaP384MulxM(a10, 1, 0, 6, 24), 102, 12, 0), 243, 13, 1)
	a12 := xaP384Adx(xaP384Adx(xaP384MulxM(a11, 1, 0, 6, 32), 102, 13, 0), 243, 14, 1)
	a13 := xaP384Adx(
		xaAsm(xaP384Adx(xaP384Adx(xaP384MulxM(a12, 1, 0, 6, 40), 102, 14, 0), 243, 15, 1), movRi(0, 0)),
		102,
		15,
		0,
	)
	a14 := xaAsm(xaSimdLdq(xaSimdStq(xaSimdStq(a13, 4, 32, 11), 4, 40, 12), 2, 6, 24), xorRr(8, 8))
	a15 := xaP384Adx(xaP384Adx(xaP384MulxM(a14, 1, 0, 6, 32), 102, 14, 0), 243, 15, 1)
	a16 := xaP384Adx(
		xaAsm(xaP384Adx(xaP384Adx(xaP384MulxM(a15, 1, 0, 6, 40), 102, 15, 0), 243, 8, 1), movRi(0, 0)),
		102,
		8,
		0,
	)
	a17 := xaP384Grp1I8(xaAsm(xaP384MulxM(xaSimdLdq(a16, 2, 6, 32), 9, 0, 6, 40), addRr(8, 0)), 2, 9, 0)
	return xaSimdStq(
		xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(a17, 4, 48, 13), 4, 56, 14), 4, 64, 15), 4, 72, 8),
		4,
		80,
		9,
	)
}

// Double the 10 cross-product words `[rsp+8..80]` and add the 6 diagonal squares `a[0..5]^2` into `[rsp+0..88]`.
// local
func xaP384SqDiag(acc any) any {
	a0 := xaAsm(
		xaSimdLdq(
			xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(acc, 9, 4, 8), 10, 4, 16), 11, 4, 24), 12, 4, 32),
			13,
			4,
			40,
		),
		xorRr(5, 5),
	)
	a1 := xaP384Adx(xaP384Adx(xaP384Mulx(xaSimdLdq(a0, 2, 6, 0), 1, 8, 2), 102, 9, 9), 243, 9, 1)
	a2 := xaP384Adx(
		xaP384Adx(
			xaP384Adx(xaP384Adx(xaP384Mulx(xaSimdLdq(a1, 2, 6, 8), 1, 0, 2), 102, 10, 10), 243, 10, 0),
			102,
			11,
			11,
		),
		243,
		11,
		1,
	)
	a3 := xaP384Adx(
		xaP384Adx(
			xaP384Adx(xaP384Adx(xaP384Mulx(xaSimdLdq(a2, 2, 6, 16), 1, 0, 2), 102, 12, 12), 243, 12, 0),
			102,
			13,
			13,
		),
		243,
		13,
		1,
	)
	a4 := xaP384Adx(xaP384Adx(xaAsm(a3, movRi(3, 0)), 102, 3, 3), 243, 5, 5)
	a5 := xaP384Store6(a4, 4, 8, 9, 10, 11, 12, 13)
	a6 := xaAsm(
		xaSimdLdq(
			xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a5, 8, 4, 48), 9, 4, 56), 10, 4, 64), 11, 4, 72),
			12,
			4,
			80,
		),
		xorRr(13, 13),
	)
	a7 := xaAsm(
		xaP384Mulx(xaSimdLdq(a6, 2, 6, 24), 1, 0, 2),
		addRr(8, 8),
		adcRr(9, 9),
		adcRr(10, 10),
		adcRr(11, 11),
		adcRr(12, 12),
	)
	a8 := xaAsm(xaP384Grp1I8(a7, 2, 13, 0), orRr(8, 3))
	a9 := xaAsm(xaP384Grp1I8(a8, 0, 5, -1), adcRr(8, 0), adcRr(9, 1))
	a10 := xaAsm(xaP384Mulx(xaSimdLdq(a9, 2, 6, 32), 1, 0, 2), adcRr(10, 0), adcRr(11, 1))
	a11 := xaAsm(xaP384Mulx(xaSimdLdq(a10, 2, 6, 40), 1, 0, 2), adcRr(12, 0), adcRr(13, 1))
	return xaSimdStq(
		xaSimdStq(
			xaSimdStq(xaSimdStq(xaSimdStq(xaSimdStq(a11, 4, 48, 8), 4, 56, 9), 4, 64, 10), 4, 72, 11),
			4,
			80,
			12,
		),
		4,
		88,
		13,
	)
}

// Emit `rt_p384_mont_sq_hw(rdi = d, rsi = a, rdx = n) -> 1`: `n >= 1` chained 21-mulx P-384 Montgomery squarings.
// Wipes all 128 stack bytes via SSE2 `movdqu`, scrubs all caller-saved GPRs and flags, and returns `rax = 1`.
// local
func xaRtP384SqOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_p384_mont_sq_hw"),
		push(3),
		push(5),
		push(12),
		push(13),
		push(14),
		push(15),
		subRi(4, 128),
		movMr(4, 96, 7),
		movMr(4, 104, 2),
		label(".Lp384sq_lp"),
	)
	a1 := xaP384SqDiag(xaP384SqCross(a0))
	a2 := xaAsm(
		xaSimdLdq(
			xaSimdLdq(
				xaSimdLdq(
					xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a1, 8, 4, 0), 9, 4, 8), 10, 4, 16), 11, 4, 24),
					12,
					4,
					32,
				),
				13,
				4,
				40,
			),
			14,
			4,
			48,
		),
		xorRr(15, 15),
	)
	a3 := xaP384RedStep(
		xaP384RedStep(
			xaP384RedStep(
				xaP384RedStep(
					xaP384RedStep(
						xaP384RedStep(a2, 8, 9, 10, 11, 12, 13, 14, 15, 56),
						9,
						10,
						11,
						12,
						13,
						14,
						15,
						8,
						64,
					),
					10,
					11,
					12,
					13,
					14,
					15,
					8,
					9,
					72,
				),
				11,
				12,
				13,
				14,
				15,
				8,
				9,
				10,
				80,
			),
			12,
			13,
			14,
			15,
			8,
			9,
			10,
			11,
			88,
		),
		13,
		14,
		15,
		8,
		9,
		10,
		11,
		12,
		-1,
	)
	a4 := xaAsm(xaP384Csub(a3, 14, 15, 8, 9, 10, 11, 12), movRm(7, 4, 96))
	a5 := xaAsm(
		xaP384Store6(a4, 7, 14, 15, 8, 9, 10, 11),
		movRr(6, 7),
		movRm(0, 4, 104),
		subRi(0, 1),
		movMr(4, 104, 0),
		jcc("ne", ".Lp384sq_lp"),
		pxorXx(1, 1),
		movdquMx(4, 0, 1),
		movdquMx(4, 16, 1),
		movdquMx(4, 32, 1),
		movdquMx(4, 48, 1),
		movdquMx(4, 64, 1),
		movdquMx(4, 80, 1),
		movdquMx(4, 96, 1),
		movdquMx(4, 112, 1),
		addRi(4, 128),
	)
	return xaP384LeafExit(a5)
}

// Emit `rt_p384_add_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular addition.
// local
func xaRtP384AddOnto(acc any) any {
	a0 := xaAsm(acc, label("rt_p384_add_hw"), push(3), push(5), push(12), push(13), push(14), push(15))
	a1 := xaSimdLdq(
		xaSimdLdq(
			xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
			12,
			6,
			32,
		),
		13,
		6,
		40,
	)
	a2 := xaP384Grp1I8(
		xaSimdAdcqM(
			xaSimdAdcqM(
				xaSimdAdcqM(
					xaSimdAdcqM(xaSimdAdcqM(xaSimdAddqM(xaAsm(a1, xorRr(14, 14)), 8, 2, 0), 9, 2, 8), 10, 2, 16),
					11,
					2,
					24,
				),
				12,
				2,
				32,
			),
			13,
			2,
			40,
		),
		2,
		14,
		0,
	)
	a3 := xaP384Csub(a2, 8, 9, 10, 11, 12, 13, 14)
	return xaP384LeafExit(xaP384Store6(a3, 7, 8, 9, 10, 11, 12, 13))
}

// Emit `rt_p384_sub_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular subtraction.
// local
func xaRtP384SubOnto(acc any) any {
	a0 := xaAsm(acc, label("rt_p384_sub_hw"), push(3), push(5), push(12), push(13), push(14), push(15))
	a1 := xaSimdLdq(
		xaSimdLdq(
			xaSimdLdq(xaSimdLdq(xaSimdLdq(xaSimdLdq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24),
			12,
			6,
			32,
		),
		13,
		6,
		40,
	)
	a2 := xaAsm(
		xaP384SbbqM(
			xaP384SbbqM(
				xaP384SbbqM(xaP384SbbqM(xaP384SbbqM(xaP384SubqM(a1, 8, 2, 0), 9, 2, 8), 10, 2, 16), 11, 2, 24),
				12,
				2,
				32,
			),
			13,
			2,
			40,
		),
		sbbRr(0, 0),
		movRi(3, 4294967295),
		andRr(3, 0),
		movRi(5, -4294967296),
		andRr(5, 0),
		movRi(1, -2),
		andRr(1, 0),
		addRr(8, 3),
		adcRr(9, 5),
		adcRr(10, 1),
		adcRr(11, 0),
		adcRr(12, 0),
		adcRr(13, 0),
	)
	return xaP384LeafExit(xaP384Store6(a2, 7, 8, 9, 10, 11, 12, 13))
}

// Emit `rt_p384_lookup_hw(rdi = dp, rsi = tp, rdx = k, rcx = e) -> 1`: constant-time AVX2 masked table scan
// selecting a 144-byte Jacobian P-384 point (`k` secret, `-1` selects all zeros); caller-saved regs only.
// local
func xaRtP384LookupOnto(acc any) any {
	a0 := xaAsm(
		xaSimdVzeroall(xaAsm(acc, label("rt_p384_lookup_hw"))),
		xorRr(9, 9),
		cmpRi(1, 0),
		jcc("e", ".Lp384lkp_st"),
		label(".Lp384lkp_lp"),
		movRr(10, 9),
		xorRr(10, 2),
		movRr(11, 10),
		negR(11),
		orRr(10, 11),
		sarRi(10, 63),
		notR(10),
	)
	a1 := xaSimdVx(xaSimdVx(a0, 0, 1, 1, 1, 0, 110, 5, 10, -1), 1, 1, 2, 0, 0, 89, 5, 5, -1)
	a2 := xaSimdVx(xaSimdVxm(a1, 1, 1, 1, 0, 5, 219, 6, 6, 0, -1), 1, 1, 1, 0, 0, 235, 0, 6, -1)
	a3 := xaSimdVx(xaSimdVxm(a2, 1, 1, 1, 0, 5, 219, 6, 6, 32, -1), 1, 1, 1, 0, 1, 235, 1, 6, -1)
	a4 := xaSimdVx(xaSimdVxm(a3, 1, 1, 1, 0, 5, 219, 6, 6, 64, -1), 1, 1, 1, 0, 2, 235, 2, 6, -1)
	a5 := xaSimdVx(xaSimdVxm(a4, 1, 1, 1, 0, 5, 219, 6, 6, 96, -1), 1, 1, 1, 0, 3, 235, 3, 6, -1)
	a6 := xaAsm(
		xaSimdVx(xaSimdVxm(a5, 0, 1, 1, 0, 5, 219, 6, 6, 128, -1), 0, 1, 1, 0, 4, 235, 4, 6, -1),
		addRi(6, 144),
		addRi(9, 1),
		cmpRr(9, 1),
		jcc("b", ".Lp384lkp_lp"),
		label(".Lp384lkp_st"),
	)
	a7 := xaSimdVxm(
		xaSimdVySt(xaSimdVySt(xaSimdVySt(xaSimdVySt(a6, 7, 0, 0), 7, 32, 1), 7, 64, 2), 7, 96, 3),
		0,
		2,
		1,
		0,
		0,
		127,
		4,
		7,
		128,
		-1,
	)
	return xaAsm(
		xaSimdVzeroall(a7),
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

// Emit the five P-384 BMI2+ADX+AVX2 leaves appended to `xa-rt-ecc-x64-ir`.
func xaRtP384X64Ir() any {
	return reverse(xaRtP384LookupOnto(xaRtP384SubOnto(xaRtP384AddOnto(xaRtP384SqOnto(xaRtP384MulOnto(nil))))))
}

