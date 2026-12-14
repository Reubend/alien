// [Alien pure view (go) | 143 fns, 0 structs | 0 effectful]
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

// One-byte opcode map. Immediate kinds: 0 none, 1 imm8, 2 imm16/32 (`66` selects 16), 3 imm16, 4 imm16/32/64
// (`B8`-`BF`), 5 moffs (8 bytes, 4 with `67`), 6 imm16+imm8 (`enter`), 7 group (`F6`/`F7` /0 and /1 only).
func xaDwcOp1Tbl() any {
	return "1111240011112400111124001111240011112400111124001111240011112400000000000000000000000000000000000001000045230000222222222222222235331111111111110000000000000000::::000024000000222222228888888833600035<060020011112200111111112222222244020000000000??00000011"
}

// Two-byte (`0F xx`) opcode map with the same encoding; `0F 38` and `0F 3A` are escapes handled by the decoder.
func xaDwcOp2Tbl() any {
	return "1111100000101103111111111111111111111111111111110000000011111111111111111111111111111111111111111111111111111111333311101111111144444444444444441111111111111111000131110001311111111111113111111131333100000000111111111111111111111111111111111111111111111111"
}

// Pack a decoded instruction; 0 is reserved for an undecodable byte sequence.
func xaDwcPk(len_2 any, kind any, arg any) any {
	return alWrap((alWrap((len_2 + alWrap(alShl(kind, 5)))) + alWrap(alShl(alWrap((arg + 1099511627776)), 10))))
}

// Byte length of a packed instruction record.
func xaDwcPkLen(pk any) any {
	return (pk & 31)
}

// Kind code of a packed instruction record.
func xaDwcPkKind(pk any) any {
	return (alShr(pk, 5) & 31)
}

// Signed argument of a packed instruction record.
func xaDwcPkArg(pk any) any {
	return alWrap((alShr(pk, 10) - 1099511627776))
}

// Call argument of an indirect call: a displacement no function can have, so it never names an internal target.
func xaDwcNoTarget() any {
	return 549755813888
}

// Read the little-endian signed immediate of `n` bytes (1, 2 or 4) at `i`.
func xaDwcSimm(s any, i any, n any) any {
	if (n == 1) {
		b := alAt(s, i)
		if (b >= 128) {
			return alWrap((b - 256))
		} else {
			return b
		}
	} else if (n == 2) {
		v := (alAt(s, i) | alWrap(alShl(alAt(s, alWrap((i + 1))), 8)))
		if (v >= 32768) {
			return alWrap((v - 65536))
		} else {
			return v
		}
	} else if (n == 4) {
		v := ((alAt(s, i) | alWrap(alShl(alAt(s, alWrap((i + 1))), 8))) | (alWrap(alShl(alAt(s, alWrap((i + 2))), 16)) | alWrap(alShl(alAt(s, alWrap((i + 3))), 24))))
		if (v >= 2147483648) {
			return alWrap((v - 4294967296))
		} else {
			return v
		}
	} else {
		return 0
	}
}

// Byte count of a ModRM byte at `j` plus its SIB byte and displacement, or -1 when they run past `end`.
func xaDwcModrmSize(s any, j any, end any) any {
	if (j >= end) {
		return -1
	} else {
		m := alAt(s, j)
		md := alShr(m, 6)
		rm := (m & 7)
		if (md == 3) {
			return 1
		} else {
			sibP := (rm == 4)
			base := func() any { if (alTruthy(sibP) && (alWrap((j + 1)) < end)) { return (alAt(s, alWrap((j + 1))) & 7) }; return -1 }()
			disp := func() any {
				if (md == 1) {
					return 1
				} else if (md == 2) {
					return 4
				} else if (rm == 5) {
					return 4
				} else if (alTruthy(sibP) && (base == 5)) {
					return 4
				} else {
					return 0
				}
			}()
			n := alWrap((1 + alWrap((func() any { if alTruthy(sibP) { return 1 }; return 0 }() + disp))))
			if (alWrap((j + n)) > end) {
				return -1
			} else {
				return n
			}
		}
	}
}

// Immediate byte count for immediate kind `ik` under prefix flags `fl` (1 = `66`, 2 = `67`), REX byte `rex` and
// ModRM reg field `reg` (only the `F6`/`F7` group depends on it).
func xaDwcImmSize(ik any, op any, fl any, rex any, reg any) any {
	if (ik == 0) {
		return 0
	} else if (ik == 1) {
		return 1
	} else if (ik == 2) {
		if ((fl & 1) == 0) {
			return 4
		} else {
			return 2
		}
	} else if (ik == 3) {
		return 2
	} else if (ik == 4) {
		if (!((rex & 8) == 0)) {
			return 8
		} else if (!((fl & 1) == 0)) {
			return 2
		} else {
			return 4
		}
	} else if (ik == 5) {
		if ((fl & 2) == 0) {
			return 8
		} else {
			return 4
		}
	} else if (ik == 6) {
		return 3
	} else if (reg >= 2) {
		return 0
	} else if (op == 246) {
		return 1
	} else if ((fl & 1) == 0) {
		return 4
	} else {
		return 2
	}
}

// ModRM reg field extended by REX.R.
func xaDwcMreg(m any, rex any) any {
	return ((alShr(m, 3) & 7) | func() any { if ((rex & 4) == 0) { return 0 }; return 8 }())
}

// ModRM rm field extended by REX.B.
func xaDwcMrm(m any, rex any) any {
	return ((m & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }())
}

// Clobber mask (1 = rsp, 2 = rbp) of a write to register `r`; an 8-bit write without any REX prefix names
// AH/CH rather than SPL/BPL and clobbers neither.
func xaDwcDestMask(r any, is8 any, rex any) any {
	if (alTruthy(is8) && (rex == 0)) {
		return 0
	} else if (r == 4) {
		return 1
	} else if (r == 5) {
		return 2
	} else {
		return 0
	}
}

// Clobber mask of a write to the ModRM rm operand: only a register operand (mod 3) is a register write.
func xaDwcRmDestMask(m any, rex any, is8 any) any {
	if (alShr(m, 6) == 3) {
		return xaDwcDestMask(xaDwcMrm(m, rex), is8, rex)
	} else {
		return 0
	}
}

// Packed record for an instruction whose only frame effect is the clobber `mask`.
func xaDwcClobber(len_2 any, mask any) any {
	if (mask == 0) {
		return xaDwcPk(len_2, 0, 0)
	} else {
		return xaDwcPk(len_2, alWrap((12 + mask)), 0)
	}
}

// Classify the `81`/`83` group (and `80`/`82` on byte registers): 64-bit `sub`/`add rsp, imm` are tracked (the
// immediate at `k` has `isz` bytes), a compare writes nothing and every other register write to rsp or rbp is a
// clobber.
func xaDwcClsGrp1(s any, k any, isz any, len_2 any, op any, m any, rex any) any {
	reg := (alShr(m, 3) & 7)
	is8 := ((op == 128) || (op == 130))
	rsp64 := ((alShr(m, 6) == 3) && (xaDwcMrm(m, rex) == 4) && (!((rex & 8) == 0)))
	if (reg == 7) {
		return xaDwcPk(len_2, 0, 0)
	} else if (alTruthy(rsp64) && (!alTruthy(is8)) && (reg == 5)) {
		return xaDwcPk(len_2, 3, xaDwcSimm(s, k, isz))
	} else if (alTruthy(rsp64) && (!alTruthy(is8)) && (reg == 0)) {
		return xaDwcPk(len_2, 4, xaDwcSimm(s, k, isz))
	} else {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, is8))
	}
}

// Classify `89`/`8B` register moves: `mov rbp, rsp` and `mov rsp, rbp` (64-bit) are tracked; any other write to
// rsp or rbp is a clobber. `dst` and `src` are the REX-extended destination and source registers.
func xaDwcClsMov(len_2 any, m any, rex any, dst any, src any) any {
	if ((alShr(m, 6) == 3) && (!((rex & 8) == 0)) && (dst == 5) && (src == 4)) {
		return xaDwcPk(len_2, 5, 0)
	} else if ((alShr(m, 6) == 3) && (!((rex & 8) == 0)) && (dst == 4) && (src == 5)) {
		return xaDwcPk(len_2, 6, 0)
	} else {
		return xaDwcClobber(len_2, xaDwcDestMask(dst, nil, rex))
	}
}

// Classify an `89` store to memory: a 64-bit `mov [rbp-d], reg` of a callee-saved register to an 8-byte slot (a raw
// frame's save, kind 23 with arg `reg + 32 * d`) is tracked; any other store writes no register.
func xaDwcClsStore(s any, j any, len_2 any, m any, rex any) any {
	src := xaDwcMreg(m, rex)
	d := alWrap((0 - xaDwcMemDisp(s, j)))
	if ((!((rex & 8) == 0)) &&
		alTruthy(xaDwcMemRbpP(s, j, rex)) &&
		alTruthy(xaDwcCsRegP(src)) &&
		(d > 0) &&
		((d & 7) == 0)) {
		return xaDwcPk(len_2, 23, alWrap((src + alWrap((32 * d)))))
	} else {
		return xaDwcPk(len_2, 0, 0)
	}
}

// Displacement of the memory operand whose ModRM byte is at `j` (0 when it has none).
func xaDwcMemDisp(s any, j any) any {
	m := alAt(s, j)
	md := alShr(m, 6)
	at := func() any { if ((m & 7) == 4) { return alWrap((j + 2)) }; return alWrap((j + 1)) }()
	if (md == 1) {
		return xaDwcSimm(s, at, 1)
	} else if (md == 2) {
		return xaDwcSimm(s, at, 4)
	} else {
		return 0
	}
}

// True when the ModRM memory operand at `j` is exactly `[rsp + disp]` (SIB base rsp, no index, no REX.B/X).
func xaDwcMemRspP(s any, j any, rex any) any {
	m := alAt(s, j)
	return alAnd(
		(!(alShr(m, 6) == 3)),
		func() any {
			return alAnd(
				((m & 7) == 4),
				func() any {
					return alAnd(
						((rex & 3) == 0),
						func() any {
							return func() any {
								sib := alAt(s, alWrap((j + 1)))
								return (((sib & 7) == 4) && ((alShr(sib, 3) & 7) == 4))
							}()
						},
					)
				},
			)
		},
	)
}

// True when the ModRM memory operand at `j` is exactly `[rbp + disp8/32]` (no SIB, no REX.B).
func xaDwcMemRbpP(s any, j any, rex any) any {
	m := alAt(s, j)
	md := alShr(m, 6)
	return (((md == 1) || (md == 2)) && ((m & 7) == 5) && ((rex & 1) == 0))
}

// Classify `lea`: `lea rsp, [rbp+d]`, `lea rsp, [rsp+d]` and `lea rbp, [rsp+d]` (64-bit) are tracked; any other
// `lea` into rsp or rbp is a clobber.
func xaDwcClsLea(s any, j any, len_2 any, m any, rex any) any {
	dst := xaDwcMreg(m, rex)
	w := (!((rex & 8) == 0))
	if (alTruthy(w) && (dst == 4) && alTruthy(xaDwcMemRbpP(s, j, rex))) {
		return xaDwcPk(len_2, 16, xaDwcMemDisp(s, j))
	} else if (alTruthy(w) && (dst == 4) && alTruthy(xaDwcMemRspP(s, j, rex))) {
		d := xaDwcMemDisp(s, j)
		if (d < 0) {
			return xaDwcPk(len_2, 3, alWrap((0 - d)))
		} else {
			return xaDwcPk(len_2, 4, d)
		}
	} else if (alTruthy(w) && (dst == 5) && alTruthy(xaDwcMemRspP(s, j, rex))) {
		return xaDwcPk(len_2, 17, xaDwcMemDisp(s, j))
	} else {
		return xaDwcClobber(len_2, xaDwcDestMask(dst, nil, rex))
	}
}

// Classify the one-byte ALU block `00`-`3F` (low three bits: 0/1 store to r/m, 2/3 load into reg, 4/5 AL/eAX
// immediate); `cmp` (row 7) writes nothing.
func xaDwcClsAlu(len_2 any, op any, m any, rex any) any {
	lo := (op & 7)
	if (alShr(op, 3) == 7) {
		return xaDwcPk(len_2, 0, 0)
	} else if (lo == 0) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true))
	} else if (lo == 1) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
	} else if (lo == 2) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), true, rex))
	} else if (lo == 3) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), nil, rex))
	} else {
		return xaDwcPk(len_2, 0, 0)
	}
}

// Classify the `FF` group: inc/dec, near/far call, near/far indirect jump and push.
func xaDwcClsFf(len_2 any, m any, rex any) any {
	reg := (alShr(m, 3) & 7)
	if (reg <= 1) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
	} else if (reg <= 3) {
		return xaDwcPk(len_2, 18, xaDwcNoTarget())
	} else if (reg <= 5) {
		return xaDwcPk(len_2, 11, 0)
	} else if (reg == 6) {
		return xaDwcPk(len_2, 1, 16)
	} else {
		return xaDwcPk(len_2, 0, 0)
	}
}

// Classify one-byte opcodes `40`-`9F` that need special handling (push/pop, jcc, group 1, moves, lea, xchg).
func xaDwcCls1bMid(s any, j any, k any, isz any, len_2 any, op any, m any, rex any) any {
	if ((op >= 80) && (op <= 87)) {
		return xaDwcPk(len_2, 1, ((op & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()))
	} else if ((op >= 88) && (op <= 95)) {
		return xaDwcPk(len_2, 2, ((op & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()))
	} else if ((op == 99) || (op == 105) || (op == 107)) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), nil, rex))
	} else if ((op == 104) || (op == 106)) {
		return xaDwcPk(len_2, 1, 16)
	} else if ((op >= 112) && (op <= 127)) {
		return xaDwcPk(len_2, 10, xaDwcSimm(s, k, isz))
	} else if ((op >= 128) && (op <= 131)) {
		return xaDwcClsGrp1(s, k, isz, len_2, op, m, rex)
	} else if ((op == 134) || (op == 135)) {
		return xaDwcClobber(
			len_2,
			(xaDwcDestMask(xaDwcMreg(m, rex), (op == 134), rex) | xaDwcRmDestMask(m, rex, (op == 134))),
		)
	} else if (op == 136) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true))
	} else if (op == 137) {
		if (alShr(m, 6) == 3) {
			return xaDwcClsMov(len_2, m, rex, xaDwcMrm(m, rex), xaDwcMreg(m, rex))
		} else {
			return xaDwcClsStore(s, j, len_2, m, rex)
		}
	} else if (op == 138) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), true, rex))
	} else if (op == 139) {
		return xaDwcClsMov(
			len_2,
			m,
			rex,
			xaDwcMreg(m, rex),
			func() any { if (alShr(m, 6) == 3) { return xaDwcMrm(m, rex) }; return -1 }(),
		)
	} else if (op == 140) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
	} else if (op == 141) {
		return xaDwcClsLea(s, j, len_2, m, rex)
	} else if (op == 143) {
		if (alShr(m, 6) == 3) {
			return xaDwcPk(len_2, 2, xaDwcMrm(m, rex))
		} else {
			return xaDwcPk(len_2, 2, 16)
		}
	} else if ((op >= 145) && (op <= 151)) {
		return xaDwcClobber(
			len_2,
			xaDwcDestMask(
				((op & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()),
				nil,
				rex,
			),
		)
	} else if (op == 144) {
		return xaDwcClobber(
			len_2,
			func() any { if ((rex & 1) == 0) { return 0 }; return xaDwcDestMask(8, nil, rex) }(),
		)
	} else if (op == 156) {
		return xaDwcPk(len_2, 1, 16)
	} else if (op == 157) {
		return xaDwcPk(len_2, 2, 16)
	} else {
		return xaDwcPk(len_2, 0, 0)
	}
}

// Classify one-byte opcodes `A0`-`FF`: moves of immediates, shifts, returns, `leave`, traps, relative
// calls/jumps and the `F6`/`F7`/`FE`/`FF` groups.
func xaDwcCls1bHi(s any, k any, isz any, len_2 any, op any, m any, rex any) any {
	if ((op >= 176) && (op <= 183)) {
		return xaDwcClobber(
			len_2,
			xaDwcDestMask(
				((op & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()),
				true,
				rex,
			),
		)
	} else if ((op >= 184) && (op <= 191)) {
		return xaDwcClobber(
			len_2,
			xaDwcDestMask(
				((op & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()),
				nil,
				rex,
			),
		)
	} else if ((op == 192) || (op == 208) || (op == 210) || (op == 198)) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true))
	} else if ((op == 193) || (op == 209) || (op == 211) || (op == 199)) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
	} else if ((op == 194) || (op == 195) || (op == 202) || (op == 203)) {
		return xaDwcPk(len_2, 8, 0)
	} else if (op == 200) {
		return xaDwcPk(len_2, 15, 0)
	} else if (op == 201) {
		return xaDwcPk(len_2, 7, 0)
	} else if ((op == 204) || (op == 244)) {
		return xaDwcPk(len_2, 12, 0)
	} else if ((op >= 224) && (op <= 227)) {
		return xaDwcPk(len_2, 10, xaDwcSimm(s, k, isz))
	} else if (op == 232) {
		return xaDwcPk(len_2, 18, xaDwcSimm(s, k, isz))
	} else if ((op == 233) || (op == 235)) {
		return xaDwcPk(len_2, 9, xaDwcSimm(s, k, isz))
	} else if ((op == 246) || (op == 247)) {
		reg := (alShr(m, 3) & 7)
		if ((reg == 2) || (reg == 3)) {
			return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, (op == 246)))
		} else {
			return xaDwcPk(len_2, 0, 0)
		}
	} else if (op == 254) {
		if ((alShr(m, 3) & 7) <= 1) {
			return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true))
		} else {
			return xaDwcPk(len_2, 0, 0)
		}
	} else if (op == 255) {
		return xaDwcClsFf(len_2, m, rex)
	} else {
		return xaDwcPk(len_2, 0, 0)
	}
}

// Classify a decoded one-byte-map instruction: `j` is the ModRM offset (or -1), `k` the offset of its `isz`-byte
// immediate.
func xaDwcCls1b(s any, j any, k any, isz any, len_2 any, op any, rex any) any {
	m := func() any { if (j < 0) { return 0 }; return alAt(s, j) }()
	if (op < 64) {
		if (j < 0) {
			return xaDwcPk(len_2, 0, 0)
		} else {
			return xaDwcClsAlu(len_2, op, m, rex)
		}
	} else if (op < 160) {
		return xaDwcCls1bMid(s, j, k, isz, len_2, op, m, rex)
	} else {
		return xaDwcCls1bHi(s, k, isz, len_2, op, m, rex)
	}
}

// Classify a two-byte (`0F xx`) instruction whose immediate (if any) has `isz` bytes at `k`; vector operations never
// write a general-purpose register except the listed move-mask, extract and convert-to-integer forms.
func xaDwcCls0f(s any, k any, isz any, len_2 any, op any, m any, rex any, fl any) any {
	if (op == 11) {
		return xaDwcPk(len_2, 12, 0)
	} else if ((op >= 128) && (op <= 143)) {
		return xaDwcPk(len_2, 10, xaDwcSimm(s, k, isz))
	} else if ((op == 160) || (op == 168)) {
		return xaDwcPk(len_2, 1, 16)
	} else if ((op == 161) || (op == 169)) {
		return xaDwcPk(len_2, 2, 16)
	} else if ((op >= 200) && (op <= 207)) {
		return xaDwcClobber(
			len_2,
			xaDwcDestMask(
				((op & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()),
				nil,
				rex,
			),
		)
	} else if ((op >= 144) && (op <= 159)) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, true))
	} else if (((op >= 64) && (op <= 79)) ||
		(op == 175) ||
		(op == 182) ||
		(op == 183) ||
		(op == 190) ||
		(op == 191) ||
		(op == 184) ||
		(op == 188) ||
		(op == 189) ||
		(op == 80) ||
		(op == 197) ||
		(op == 215) ||
		(op == 44) ||
		(op == 45)) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), nil, rex))
	} else if ((op == 171) ||
		(op == 179) ||
		(op == 187) ||
		(op == 164) ||
		(op == 165) ||
		(op == 172) ||
		(op == 173) ||
		(op == 176) ||
		(op == 177)) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, (op == 176)))
	} else if (op == 186) {
		if ((alShr(m, 3) & 7) >= 5) {
			return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
		} else {
			return xaDwcPk(len_2, 0, 0)
		}
	} else if ((op == 192) || (op == 193)) {
		return xaDwcClobber(
			len_2,
			(xaDwcDestMask(xaDwcMreg(m, rex), (op == 192), rex) | xaDwcRmDestMask(m, rex, (op == 192))),
		)
	} else if (op == 126) {
		if ((fl & 4) == 0) {
			return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
		} else {
			return xaDwcPk(len_2, 0, 0)
		}
	} else {
		return xaDwcPk(len_2, 0, 0)
	}
}

// Classify a VEX/EVEX-encoded instruction of opcode map `mp` (1 = 0F, 2 = 0F38, 3 = 0F3A): the move-mask,
// extract and BMI forms write general-purpose registers (`vv` is the decoded VEX.vvvv register).
func xaDwcClsVex(len_2 any, mp any, op any, m any, rex any, pp any, vv any) any {
	if ((mp == 1) && (op == 126) && (!(pp == 2))) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
	} else if ((mp == 1) && ((op == 80) || (op == 197) || (op == 215) || (op == 147))) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), nil, rex))
	} else if ((mp == 2) && (op == 243)) {
		return xaDwcClobber(len_2, xaDwcDestMask(vv, nil, rex))
	} else if ((mp == 2) && (op == 246)) {
		return xaDwcClobber(len_2, (xaDwcDestMask(xaDwcMreg(m, rex), nil, rex) | xaDwcDestMask(vv, nil, rex)))
	} else if ((mp == 2) && ((op == 242) || (op == 245) || (op == 247))) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), nil, rex))
	} else if ((mp == 3) && (op >= 20) && (op <= 23)) {
		return xaDwcClobber(len_2, xaDwcRmDestMask(m, rex, nil))
	} else if ((mp == 3) && (op == 240)) {
		return xaDwcClobber(len_2, xaDwcDestMask(xaDwcMreg(m, rex), nil, rex))
	} else {
		return xaDwcPk(len_2, 0, 0)
	}
}

// Decode a one-byte-map instruction whose opcode is at `i` (instruction start `st`).
func xaDwcDec1b(s any, st any, i any, end any, fl any, rex any) any {
	op := alAt(s, i)
	code := alWrap((alAt(xaDwcOp1Tbl(), op) - 48))
	j := alWrap((i + 1))
	if ((code & 1) == 0) {
		isz := xaDwcImmSize(alShr(code, 1), op, fl, rex, 0)
		e := alWrap((j + isz))
		if (e > end) {
			return 0
		} else {
			return xaDwcCls1b(s, -1, j, isz, alWrap((e - st)), op, rex)
		}
	} else {
		msz := xaDwcModrmSize(s, j, end)
		if (msz < 0) {
			return 0
		} else {
			k := alWrap((j + msz))
			isz := xaDwcImmSize(alShr(code, 1), op, fl, rex, (alShr(alAt(s, j), 3) & 7))
			e := alWrap((k + isz))
			if (e > end) {
				return 0
			} else {
				return xaDwcCls1b(s, j, k, isz, alWrap((e - st)), op, rex)
			}
		}
	}
}

// Decode a `0F 38` (no immediate) or `0F 3A` (imm8) instruction whose third opcode byte is at `i`.
func xaDwcDec0f3(s any, st any, i any, end any, rex any, imm any) any {
	msz := xaDwcModrmSize(s, alWrap((i + 1)), end)
	if ((i >= end) || (msz < 0)) {
		return 0
	} else {
		op := alAt(s, i)
		j := alWrap((i + 1))
		m := alAt(s, j)
		e := alWrap((alWrap((j + msz)) + imm))
		if (e > end) {
			return 0
		} else if ((imm == 0) && ((op == 240) || (op == 241))) {
			return xaDwcClobber(alWrap((e - st)), xaDwcDestMask(xaDwcMreg(m, rex), nil, rex))
		} else if ((imm == 1) && (op >= 20) && (op <= 23)) {
			return xaDwcClobber(alWrap((e - st)), xaDwcRmDestMask(m, rex, nil))
		} else {
			return xaDwcPk(alWrap((e - st)), 0, 0)
		}
	}
}

// Decode a two-byte (`0F xx`) instruction whose second opcode byte is at `i`.
func xaDwcDec0f(s any, st any, i any, end any, fl any, rex any) any {
	if (i >= end) {
		return 0
	} else {
		op := alAt(s, i)
		if (op == 56) {
			return xaDwcDec0f3(s, st, alWrap((i + 1)), end, rex, 0)
		} else if (op == 58) {
			return xaDwcDec0f3(s, st, alWrap((i + 1)), end, rex, 1)
		} else {
			code := alWrap((alAt(xaDwcOp2Tbl(), op) - 48))
			j := alWrap((i + 1))
			if ((code & 1) == 0) {
				isz := xaDwcImmSize(alShr(code, 1), op, fl, rex, 0)
				e := alWrap((j + isz))
				if (e > end) {
					return 0
				} else {
					return xaDwcCls0f(s, j, isz, alWrap((e - st)), op, 0, rex, fl)
				}
			} else {
				msz := xaDwcModrmSize(s, j, end)
				if (msz < 0) {
					return 0
				} else {
					k := alWrap((j + msz))
					isz := func() any { if (alShr(code, 1) == 1) { return 1 }; return 0 }()
					e := alWrap((k + isz))
					if (e > end) {
						return 0
					} else {
						return xaDwcCls0f(s, k, isz, alWrap((e - st)), op, alAt(s, j), rex, fl)
					}
				}
			}
		}
	}
}

// True for a VEX/EVEX map-1 opcode that carries an imm8 (`pshuf*`/shift groups, `cmpps`, `pinsrw`, `pextrw`,
// `shufps`).
func xaDwcVexImmP(mp any, op any) any {
	return ((mp == 3) ||
		((mp == 1) &&
			(((op >= 112) && (op <= 115)) || (op == 194) || (op == 196) || (op == 197) || (op == 198))))
}

// Decode the opcode, ModRM and immediate of a VEX/EVEX instruction once its prefix bytes end at `i`.
func xaDwcDecVexBody(s any, st any, i any, end any, rex any, mp any, pp any, vv any) any {
	if (i >= end) {
		return 0
	} else {
		op := alAt(s, i)
		j := alWrap((i + 1))
		if ((mp == 1) && (op == 119)) {
			return xaDwcPk(alWrap((j - st)), 0, 0)
		} else {
			msz := xaDwcModrmSize(s, j, end)
			if (msz < 0) {
				return 0
			} else {
				e := alWrap((alWrap((j + msz)) + func() any { if alTruthy(xaDwcVexImmP(mp, op)) { return 1 }; return 0 }()))
				if (e > end) {
					return 0
				} else {
					return xaDwcClsVex(alWrap((e - st)), mp, op, alAt(s, j), rex, pp, vv)
				}
			}
		}
	}
}

// Decode a `C5` (2-byte VEX), `C4` (3-byte VEX) or `62` (EVEX) prefixed instruction whose escape byte is at `i`.
func xaDwcDecVex(s any, st any, i any, end any, b any) any {
	if ((b == 197) && (alWrap((i + 1)) < end)) {
		p := alAt(s, alWrap((i + 1)))
		return xaDwcDecVexBody(
			s,
			st,
			alWrap((i + 2)),
			end,
			func() any { if (p >= 128) { return 64 }; return 68 }(),
			1,
			(p & 3),
			((alShr(p, 3) & 15) ^ 15),
		)
	} else if ((b == 196) && (alWrap((i + 2)) < end)) {
		p0 := alAt(s, alWrap((i + 1)))
		p1 := alAt(s, alWrap((i + 2)))
		rex := (64 | (((alShr(p0, 5) & 7) ^ 7) | func() any { if (p1 >= 128) { return 8 }; return 0 }()))
		return xaDwcDecVexBody(
			s,
			st,
			alWrap((i + 3)),
			end,
			rex,
			(p0 & 31),
			(p1 & 3),
			((alShr(p1, 3) & 15) ^ 15),
		)
	} else if ((b == 98) && (alWrap((i + 3)) < end)) {
		p0 := alAt(s, alWrap((i + 1)))
		p1 := alAt(s, alWrap((i + 2)))
		rex := (64 | (((alShr(p0, 5) & 7) ^ 7) | func() any { if (p1 >= 128) { return 8 }; return 0 }()))
		return xaDwcDecVexBody(
			s,
			st,
			alWrap((i + 4)),
			end,
			rex,
			(p0 & 7),
			(p1 & 3),
			((alShr(p1, 3) & 15) ^ 15),
		)
	} else {
		return 0
	}
}

// True for a legacy prefix byte (lock, rep/repne, segment overrides, operand/address size).
func xaDwcLegacyPfxP(b any) any {
	return ((b == 102) ||
		(b == 103) ||
		(b == 240) ||
		(b == 242) ||
		(b == 243) ||
		(b == 38) ||
		(b == 46) ||
		(b == 54) ||
		(b == 62) ||
		(b == 100) ||
		(b == 101))
}

// Consume legacy prefixes and an optional REX byte at `i`, then dispatch on the opcode map. Prefix flags `fl`:
// 1 = `66`, 2 = `67`, 4 = `F3`, 8 = `F2`; a legacy prefix after REX voids the REX, as the processor does.
func xaDwcDecPfx(s any, st any, i any, end any, fl any, rex any) any {
	if ((i >= end) || (alWrap((i - st)) > 14)) {
		return 0
	} else {
		b := alAt(s, i)
		if alTruthy(xaDwcLegacyPfxP(b)) {
			return xaDwcDecPfx(
				s,
				st,
				alWrap((i + 1)),
				end,
				(fl | func() any {
					if (b == 102) {
						return 1
					} else if (b == 103) {
						return 2
					} else if (b == 243) {
						return 4
					} else if (b == 242) {
						return 8
					} else {
						return 0
					}
				}()),
				0,
			)
		} else if ((b >= 64) && (b <= 79)) {
			return xaDwcDecPfx(s, st, alWrap((i + 1)), end, fl, b)
		} else if (b == 15) {
			return xaDwcDec0f(s, st, alWrap((i + 1)), end, fl, rex)
		} else if ((b == 196) || (b == 197) || (b == 98)) {
			if (rex == 0) {
				return xaDwcDecVex(s, st, i, end, b)
			} else {
				return 0
			}
		} else {
			return xaDwcDec1b(s, st, i, end, fl, rex)
		}
	}
}

// Decode the instruction at offset `i` of `s` (never reading at or past `end`) into a packed record, or 0 when the
// bytes are not a complete instruction.
func xaDwcDecode(s any, i any, end any) any {
	return xaDwcDecPfx(s, i, i, end, 0, 0)
}

// Clamp a stack/frame offset field to its 18-bit range (up to 256 KiB), mapping out-of-range to -1 (unknown).
func xaDwcStFld(x any) any {
	if ((x < -1) || (x > 262142)) {
		return -1
	} else {
		return x
	}
}

// Clamp a caller-rbp save-slot field to its 16-bit range (up to 64 KiB), mapping out-of-range to -1 (unknown).
func xaDwcStSvFld(x any) any {
	if ((x < -1) || (x > 65534)) {
		return -1
	} else {
		return x
	}
}

// Pack a strong frame state (`sp`: bits 0..17, `fp`: 18..35, `sv`: 36..51, `csm`: 52..57, `weak`: 58).
func xaDwcSt(sp any, fp any, sv any) any {
	return alWrap((alWrap((alWrap((xaDwcStFld(sp) + 1)) + alWrap(alShl(alWrap((xaDwcStFld(fp) + 1)), 18)))) + alWrap(alShl(alWrap((xaDwcStSvFld(sv) + 1)), 36))))
}

// CFA - rsp of a state, or -1.
func xaDwcStSp(st any) any {
	return alWrap(((st & 262143) - 1))
}

// CFA - rbp of a state, or -1 when rbp is not the frame pointer.
func xaDwcStFp(st any) any {
	return alWrap(((alShr(st, 18) & 262143) - 1))
}

// Caller-rbp save slot of a state (0 = in rbp, -1 = lost).
func xaDwcStSv(st any) any {
	return alWrap(((alShr(st, 36) & 65535) - 1))
}

// True when a state reached its block only through a call's fall-through.
func xaDwcStWeakP(st any) any {
	return (!((st & 288230376151711744) == 0))
}

// State without its weak bit (the saved callee-saved bitmask stays).
func xaDwcStStrip(st any) any {
	return (st & 288230376151711743)
}

// 6-bit saved callee-saved register bitmask of state `st` (bits 0..4: rbx, r12..r15; bit 5: aggregate/AArch64).
func xaDwcStCsm(st any) any {
	return (alShr(st, 52) & 63)
}

// True when any callee-saved register of the function is in its save slot.
func xaDwcStCsP(st any) any {
	return (!(xaDwcStCsm(st) == 0))
}

// State `st` with callee-saved bitmask `m` (0..63).
func xaDwcStWithCsm(st any, m any) any {
	return ((st & 292733975779082239) | alWrap(alShl((m & 63), 52)))
}

// State `st` with all callee-saved registers marked saved (`on`) or cleared.
func xaDwcStWithCs(st any, on any) any {
	return xaDwcStWithCsm(st, func() any { if alTruthy(on) { return 63 }; return 0 }())
}

// Weak copy of a state.
func xaDwcStWeak(st any) any {
	return (st | 288230376151711744)
}

// Bit (1, 2, 4, 8, 16) for x86-64 callee-saved register `r` (rbx=3, r12..r15), or 0.
func xaDwcCsBit(r any) any {
	if (r == 3) {
		return 1
	} else if ((r >= 12) && (r <= 15)) {
		return alWrap(alShl(1, alWrap((r - 11))))
	} else {
		return 0
	}
}

// Function-entry state: CFA = rsp + 8 (return address on top), caller's rbp still in rbp.
func xaDwcStEntry() any {
	return xaDwcSt(8, -1, 0)
}

// State inside an established `push rbp; mov rbp, rsp` frame (continuation labels entered with that frame live).
func xaDwcStFrame() any {
	return xaDwcSt(-1, 16, 16)
}

// State after a push: the return address moves 8 bytes further from rsp; a push of rbp while it still holds the
// caller's value saves it in the new slot.
func xaDwcStPush(sp any, fp any, sv any, r any) any {
	sp2 := func() any { if (sp < 0) { return -1 }; return alWrap((sp + 8)) }()
	return xaDwcSt(
		sp2,
		fp,
		func() any { if ((r == 5) && (sv == 0) && (sp2 > 0)) { return sp2 }; return sv }(),
	)
}

// State after a pop into register `r` (16 = memory/flags): popping the caller-rbp slot into rbp restores it;
// any other pop into rbp ends the frame pointer, and a pop into rsp loses rsp.
func xaDwcStPop(sp any, fp any, sv any, r any) any {
	sp2 := func() any { if ((sp < 8) || (r == 4)) { return -1 }; return alWrap((sp - 8)) }()
	if (!(r == 5)) {
		return xaDwcSt(sp2, fp, sv)
	} else if ((sp >= 8) && (sv == sp)) {
		return xaDwcSt(sp2, -1, 0)
	} else {
		return xaDwcSt(sp2, -1, func() any { if (sv == 0) { return -1 }; return sv }())
	}
}

// Transfer one decoded instruction `pk` over a state; a weak state stays weak, so a path that only exists if a call
// returns (such as the jump after a call to an error trap) never overrides a real edge. `a64` selects AArch64.
func xaDwcStep(st0 any, pk any, a64 any) any {
	r := xaDwcStepStrong(xaDwcStStrip(st0), pk, a64)
	if alTruthy(xaDwcStWeakP(st0)) {
		return xaDwcStWeak(r)
	} else {
		return r
	}
}

// AArch64 frame-record push `stp x29, x30, [sp, #-n]!`: sp moves `n` bytes further from the CFA and, while x29 still
// holds the caller's value, the pair is saved at the new top (x29 there, x30 above it).
func xaDwcStPairPush(sp any, fp any, sv any, n any) any {
	sp2 := func() any { if (sp < 0) { return -1 }; return alWrap((sp + n)) }()
	return xaDwcSt(sp2, fp, func() any { if ((sv == 0) && (sp2 > 0)) { return sp2 }; return sv }())
}

// AArch64 frame-record pop `ldp x29, x30, [sp], #n`: reloading the pair from its save slot restores it; any other
// reload of x29 ends the frame pointer.
func xaDwcStPairPop(sp any, fp any, sv any, n any) any {
	sp2 := func() any { if (sp < n) { return -1 }; return alWrap((sp - n)) }()
	if ((sp >= n) && (sv == sp)) {
		return xaDwcSt(sp2, -1, 0)
	} else {
		return xaDwcSt(sp2, -1, func() any { if (sv == 0) { return -1 }; return sv }())
	}
}

// AArch64 nested call-bracket pop `ldp x29, x30, [sp], #n` closing a verified `stp x29, x30, [sp, #-n]!; bl; ldp`:
// when it closes the outermost frame push (`sv == sp`), restore as a normal epilogue pop; inside an existing frame
// (`sv != sp`), pop `sp` back by `n` while preserving `fp` and `sv` (the pushed `x29` was restored unchanged).
func xaDwcStPairPopNested(sp any, fp any, sv any, n any) any {
	sp2 := func() any { if (sp < n) { return -1 }; return alWrap((sp - n)) }()
	if ((sp >= n) && (sv == sp)) {
		return xaDwcSt(sp2, -1, 0)
	} else {
		return xaDwcSt(sp2, fp, sv)
	}
}

// Transfer one decoded instruction `pk` over a strong state: the frame fields, then the saved callee-saved bitmask
// (`k=21/25` sets all, `k=26` sets the pushed register's bit, rsp-frame `pop cs-reg` clears only that register's bit,
// and frame teardowns clear all).
func xaDwcStepStrong(st any, pk any, a64 any) any {
	k := xaDwcPkKind(pk)
	a := xaDwcPkArg(pk)
	r := xaDwcStepFrame(st, pk, a64)
	cm := xaDwcStCsm(st)
	if (k == 26) {
		return xaDwcStWithCsm(r, (cm | xaDwcCsBit(a)))
	} else if ((k == 21) || (k == 25)) {
		return xaDwcStWithCsm(r, 63)
	} else if ((k == 6) ||
		(k == 7) ||
		(k == 14) ||
		(k == 15) ||
		(k == 20) ||
		((k == 22) && (xaDwcStSv(r) == 0)) ||
		((k == 2) && (a == 5))) {
		return xaDwcStWithCsm(r, 0)
	} else if ((!alTruthy(a64)) && (xaDwcStFp(st) < 0) && (k == 2) && (!(xaDwcCsBit(a) == 0))) {
		return xaDwcStWithCsm(r, (cm & alWrap((63 - xaDwcCsBit(a)))))
	} else {
		return xaDwcStWithCsm(r, cm)
	}
}

// Frame fields after one decoded instruction `pk`. On AArch64 a call while x30 still holds the return address
// overwrites it, so the pair's rule is lost; kind 21 on AArch64 is a frame-slot store (sp unchanged).
func xaDwcStepFrame(st any, pk any, a64 any) any {
	a := xaDwcPkArg(pk)
	sp := xaDwcStSp(st)
	fp := xaDwcStFp(st)
	sv := xaDwcStSv(st)
	lost := func() any { if (sv == 0) { return -1 }; return sv }()
	__xar_case_k := xaDwcPkKind(pk)
	switch __xar_case_k {
	case 1:
		return xaDwcStPush(sp, fp, sv, a)
	case 21:
		if alTruthy(a64) {
			return st
		} else {
			return xaDwcStPush(sp, fp, sv, a)
		}
	case 26:
		return xaDwcStPush(sp, fp, sv, a)
	case 2:
		return xaDwcStPop(sp, fp, sv, a)
	case 3:
		return xaDwcSt(func() any { if (sp < 0) { return -1 }; return alWrap((sp + a)) }(), fp, sv)
	case 4:
		return xaDwcSt(
			func() any { if ((sp < 0) || (sp < a)) { return -1 }; return alWrap((sp - a)) }(),
			fp,
			sv,
		)
	case 5:
		return xaDwcSt(sp, sp, lost)
	case 6:
		return xaDwcSt(fp, fp, sv)
	case 7:
		return xaDwcStPop(fp, fp, sv, 5)
	case 13:
		return xaDwcSt(-1, fp, sv)
	case 14:
		return xaDwcSt(sp, -1, lost)
	case 15:
		return xaDwcSt(-1, -1, lost)
	case 16:
		return xaDwcSt(func() any { if (fp < 0) { return -1 }; return alWrap((fp - a)) }(), fp, sv)
	case 17:
		return xaDwcSt(sp, func() any { if (sp < 0) { return -1 }; return alWrap((sp - a)) }(), lost)
	case 18:
		if (alTruthy(a64) && (sv == 0)) {
			return xaDwcSt(sp, fp, -1)
		} else {
			return st
		}
	case 19:
		return xaDwcStPairPush(sp, fp, sv, a)
	case 20:
		return xaDwcStPairPop(sp, fp, sv, a)
	case 22:
		return xaDwcStPairPopNested(sp, fp, sv, a)
	default:
		return st
	}
}

// True for an instruction kind after which execution never falls through (return, jump, trap).
func xaDwcPathEndP(kind any) any {
	return ((kind == 8) || (kind == 9) || (kind == 11) || (kind == 12))
}

// Field-wise meet of two strong states: each of sp, fp and the rbp save slot survives only where both agree, so
// two paths that differ only in a hidden rsp offset still share an rbp-based CFA.
func xaDwcMeet(a any, b any) any {
	sp := xaDwcStSp(a)
	fp := xaDwcStFp(a)
	sv := xaDwcStSv(a)
	return xaDwcStWithCsm(
		xaDwcSt(
			func() any { if (sp == xaDwcStSp(b)) { return sp }; return -1 }(),
			func() any { if (fp == xaDwcStFp(b)) { return fp }; return -1 }(),
			func() any { if (sv == xaDwcStSv(b)) { return sv }; return -1 }(),
		),
		(xaDwcStCsm(a) & xaDwcStCsm(b)),
	)
}

// Join an incoming state into a block's state (-1 = none yet): a weak state never overrides a strong one, a strong
// one replaces a weak one, and two states of equal strength meet field-wise.
func xaDwcMerge(old any, new_2 any) any {
	ow := xaDwcStWeakP(old)
	nw := xaDwcStWeakP(new_2)
	if (old < 0) {
		return new_2
	} else if (alTruthy(nw) && (!alTruthy(ow))) {
		return old
	} else if (alTruthy(ow) && (!alTruthy(nw))) {
		return new_2
	} else if alTruthy(ow) {
		return xaDwcStWeak(xaDwcMeet(xaDwcStStrip(old), xaDwcStStrip(new_2)))
	} else {
		return xaDwcMeet(old, new_2)
	}
}

// Decode `[i, end)` of `s`, collecting the non-plain instructions as reversed `(rel . pk)` events (offsets
// relative to `base`). Returns `(ok . events)`: ok is false when a byte sequence does not decode or the last
// instruction overruns `end`.
func xaDwcFnDecode(s any, i any, end any, base any, evs any, a64 any) any {
	if (i >= end) {
		return alCons((i == end), evs)
	} else {
		pk := func() any { if alTruthy(a64) { return xaDwaDecode(s, i, end) }; return xaDwcDecode(s, i, end) }()
		if (pk == 0) {
			return alCons(nil, evs)
		} else {
			return xaDwcFnDecode(
				s,
				alWrap((i + xaDwcPkLen(pk))),
				end,
				base,
				func() any { if (xaDwcPkKind(pk) == 0) { return evs }; return alCons(alCons(alWrap((i - base)), pk), evs) }(),
				a64,
			)
		}
	}
}

// True when every offset of the ascending list `tgts` (relative to `base`) is the start of an instruction of
// `[i, end)`: re-decodes the function, so a branch into the middle of an instruction (a desynchronised decode)
// is caught.
func xaDwcFnCheckTargets(s any, i any, end any, base any, tgts any, a64 any) any {
	if (tgts == nil) {
		return true
	} else if (alHead(tgts) < alWrap((i - base))) {
		return nil
	} else if (alHead(tgts) == alWrap((i - base))) {
		return xaDwcFnCheckTargets(s, i, end, base, alTail(tgts), a64)
	} else if (i >= end) {
		return nil
	} else {
		pk := func() any { if alTruthy(a64) { return xaDwaDecode(s, i, end) }; return xaDwcDecode(s, i, end) }()
		if (pk == 0) {
			return nil
		} else {
			return xaDwcFnCheckTargets(s, alWrap((i + xaDwcPkLen(pk))), end, base, tgts, a64)
		}
	}
}

// Internal target of a jump, conditional jump or direct call event, or -1 for any other event or a target outside
// `[0, fnlen)`. A call with displacement 0 (or -4 on AArch64, where unrelocated `bl`/`b` has imm26 = 0) is an
// unrelocated reference to another section or symbol in an object file, never a local subroutine.
func xaDwcEvTarget(ev any, fnlen any, a64 any) any {
	k := xaDwcPkKind(alTail(ev))
	a := xaDwcPkArg(alTail(ev))
	if (((k == 9) && (!(alTruthy(a64) && (a == -4)))) ||
		(k == 10) ||
		((k == 18) && (!(a == 0)) && (!(alTruthy(a64) && (a == -4))))) {
		t2 := alWrap((alWrap((alHead(ev) + xaDwcPkLen(alTail(ev)))) + a))
		if ((t2 >= 0) && (t2 < fnlen)) {
			return t2
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Internal targets of the (forward) events, unsorted.
func xaDwcFnTargets(evs any, fnlen any, acc any, a64 any) any {
	if (evs == nil) {
		return acc
	} else {
		tg := xaDwcEvTarget(alHead(evs), fnlen, a64)
		return xaDwcFnTargets(
			alTail(evs),
			fnlen,
			func() any { if (tg < 0) { return acc }; return alCons(tg, acc) }(),
			a64,
		)
	}
}

// Ascending block-start offsets contributed by the (forward) events: each event and the instruction after it.
func xaDwcEvPoints(evs any, fnlen any, acc any) any {
	if (evs == nil) {
		return reverse(acc)
	} else {
		ev := alHead(evs)
		nxt := alWrap((alHead(ev) + xaDwcPkLen(alTail(ev))))
		return xaDwcEvPoints(
			alTail(evs),
			fnlen,
			func() any { if (nxt < fnlen) { return alCons(nxt, alCons(alHead(ev), acc)) }; return alCons(alHead(ev), acc) }(),
		)
	}
}

// Merge two ascending integer lists onto a reversed accumulator, returning the merged ascending list.
func xaDwcMergeAsc(a any, b any, acc any) any {
	if (a == nil) {
		return xaDwcRevOnto(acc, b)
	} else if (b == nil) {
		return xaDwcRevOnto(acc, a)
	} else if (alHead(b) < alHead(a)) {
		return xaDwcMergeAsc(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xaDwcMergeAsc(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Prepend the reverse of `rev` onto `tail`.
func xaDwcRevOnto(rev any, tail any) any {
	if (rev == nil) {
		return tail
	} else {
		return xaDwcRevOnto(alTail(rev), alCons(alHead(rev), tail))
	}
}

// One pairwise merge pass over a list of ascending runs.
func xaDwcMergePass(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaDwcMergePass(
			alTail(alTail(runs)),
			alCons(xaDwcMergeAsc(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Merge passes until one run remains.
func xaDwcMergeRuns(runs any) any {
	if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaDwcMergeRuns(xaDwcMergePass(runs, nil))
	}
}

// Split an integer list into ascending runs (one element each when out of order), in order.
func xaDwcRuns(xs any, cur any, acc any) any {
	if (xs == nil) {
		return reverse(func() any { if (cur == nil) { return acc }; return alCons(reverse(cur), acc) }())
	} else if ((cur == nil) || (alHead(xs) >= alHead(cur))) {
		return xaDwcRuns(alTail(xs), alCons(alHead(xs), cur), acc)
	} else {
		return xaDwcRuns(alTail(xs), []any{alHead(xs)}, alCons(reverse(cur), acc))
	}
}

// Ascending merge sort of an integer list (bottom-up over natural runs, tail-recursive throughout).
func xaDwcIsort(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xaDwcMergeRuns(xaDwcRuns(xs, nil, nil))
	}
}

// Drop adjacent duplicates of an ascending integer list.
func xaDwcDedup(xs any, prev any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alHead(xs) == prev) {
		return xaDwcDedup(alTail(xs), prev, acc)
	} else {
		return xaDwcDedup(alTail(xs), alHead(xs), alCons(alHead(xs), acc))
	}
}

// Join a block's fall-through state `cur` (-1 after a path end) with the state branches recorded for it (`pd`,
// or nil); -1 when neither exists.
func xaDwcJoinIn(cur any, pd any) any {
	if ((cur < 0) && (pd == nil)) {
		return -1
	} else if (cur < 0) {
		return pd
	} else if (pd == nil) {
		return cur
	} else {
		return xaDwcMerge(cur, pd)
	}
}

// Record the state flowing along an event's internal edge into `pending` (target -> joined state); returns
// `(pending . changed-behind)`, where changed-behind is true when a target at or before `p` (already visited in
// this sweep) received new information. An internal call's edge carries the callee's entry state, x86-64's
// (return address pushed) or AArch64's (`a64`: return address in x30, nothing pushed).
func xaDwcRecordEdge(pending any, ev any, fnlen any, p any, out any, a64 any) any {
	tg := xaDwcEvTarget(ev, fnlen, a64)
	if (tg < 0) {
		return alCons(pending, nil)
	} else {
		st := func() any { if (xaDwcPkKind(alTail(ev)) == 18) { return func() any { if alTruthy(a64) { return xaDwcStEntryA64() }; return xaDwcStEntry() }() }; return out }()
		old := alGet(pending, tg)
		nw := func() any { if (old == nil) { return st }; return xaDwcMerge(old, st) }()
		if ((!(old == nil)) && (old == nw)) {
			return alCons(pending, nil)
		} else {
			return alCons(alPut(pending, tg, nw), (tg <= p))
		}
	}
}

// Stack depth (bytes below the CFA) right after an instruction that overwrites rsp from another register (such as
// `mov %r10,%rsp` restoring a saved stack pointer), recovered from the stack arithmetic that follows on the way to
// a return or an external tail jump, where the depth must be 8. `evs` are the events after the overwrite, `all`
// every event of the function, `d` the depth change so far and `fuel` an event budget shared by all paths. Internal
// jumps are followed, both arms of a conditional jump are explored (any path that reaches a return fixes the depth
// at the shared start; paths that disagree give -1), and calls keep the depth. -1 when nothing decides it.
func xaDwcSpLookahead(evs any, all any, fnlen any, d any, fuel any) any {
	return xaDwcSpWalk([]any{alCons(evs, d)}, all, fnlen, fuel, -1)
}

// Worklist walk of `xa-dwc-sp-lookahead`: `work` holds `(events . depth-change)` paths, `res` the depth found so far
// (-1 none yet, -2 two paths disagree).
func xaDwcSpWalk(work any, all any, fnlen any, fuel any, res any) any {
	if (res == -2) {
		return -1
	} else if ((work == nil) || (fuel <= 0)) {
		if (res < 0) {
			return -1
		} else {
			return res
		}
	} else if (alHead(alHead(work)) == nil) {
		return xaDwcSpWalk(alTail(work), all, fnlen, alWrap((fuel - 1)), res)
	} else {
		es := alHead(alHead(work))
		d := alTail(alHead(work))
		rest := alTail(work)
		pk := alTail(alHead(es))
		k := xaDwcPkKind(pk)
		a := xaDwcPkArg(pk)
		tg := xaDwcEvTarget(alHead(es), fnlen, nil)
		f := alWrap((fuel - 1))
		if ((k == 1) || (k == 21) || (k == 26)) {
			return xaDwcSpWalk(alCons(alCons(alTail(es), alWrap((d + 8))), rest), all, fnlen, f, res)
		} else if (k == 2) {
			return xaDwcSpWalk(alCons(alCons(alTail(es), alWrap((d - 8))), rest), all, fnlen, f, res)
		} else if (k == 3) {
			return xaDwcSpWalk(alCons(alCons(alTail(es), alWrap((d + a))), rest), all, fnlen, f, res)
		} else if (k == 4) {
			return xaDwcSpWalk(alCons(alCons(alTail(es), alWrap((d - a))), rest), all, fnlen, f, res)
		} else if ((k == 18) || (k == 23) || (k == 25)) {
			return xaDwcSpWalk(alCons(alCons(alTail(es), d), rest), all, fnlen, f, res)
		} else if ((k == 8) || ((k == 9) && (tg < 0))) {
			return xaDwcSpWalk(
				rest,
				all,
				fnlen,
				f,
				xaDwcSpMerge(
					res,
					func() any { if (alWrap((8 - d)) >= 8) { return alWrap((8 - d)) }; return -1 }(),
				),
			)
		} else if (k == 9) {
			return xaDwcSpWalk(alCons(alCons(xaDwcEvsFrom(all, tg), d), rest), all, fnlen, f, res)
		} else if (k == 10) {
			return xaDwcSpWalk(
				alCons(alCons(alTail(es), d), func() any { if (tg < 0) { return rest }; return alCons(alCons(xaDwcEvsFrom(all, tg), d), rest) }()),
				all,
				fnlen,
				f,
				res,
			)
		} else {
			return xaDwcSpWalk(rest, all, fnlen, f, res)
		}
	}
}

// Fold one path's depth `v` (-1 when the path decided nothing) into the walk result `res`.
func xaDwcSpMerge(res any, v any) any {
	if (v < 0) {
		return res
	} else if (res == -1) {
		return v
	} else if (res == v) {
		return res
	} else {
		return -2
	}
}

// The events of `all` from code offset `t2` on (the first event at or after it, and the rest).
func xaDwcEvsFrom(all any, t2 any) any {
	if (all == nil) {
		return nil
	} else if (alHead(alHead(all)) >= t2) {
		return all
	} else {
		return xaDwcEvsFrom(alTail(all), t2)
	}
}

// State after event `pk` of kind `kind` from state `in`: `xa-dwc-step`, except that an x86-64 rsp overwrite whose
// depth `xa-dwc-sp-lookahead` recovers from the following events `rest` (of the function's events `all`) keeps a
// known stack depth (weakness preserved).
func xaDwcStepEv(in any, pk any, kind any, rest any, all any, fnlen any, a64 any) any {
	out := xaDwcStep(in, pk, a64)
	if (alTruthy(a64) || (!(kind == 13))) {
		return out
	} else {
		v := xaDwcSpLookahead(rest, all, fnlen, 0, 64)
		if (v < 0) {
			return out
		} else if alTruthy(xaDwcStWeakP(out)) {
			return xaDwcStWeak(xaDwcSt(v, xaDwcStFp(out), xaDwcStSv(out)))
		} else {
			return xaDwcSt(v, xaDwcStFp(out), xaDwcStSv(out))
		}
	}
}

// The fallback state for blocks no edge reaches, updated from the state `in` entering a block: the latest strong
// frame-pointer state, or the first weak one while no frame-pointer state is known (code after a call that runs
// before the frame is built, such as `rt_lib_enter` in the `export-c` wrappers, is all weak). A state whose
// callee-saved registers are back in place (an epilogue between `mov %rbp,%rsp` and `pop %rbp`) never replaces one
// that has them saved: blocks entered only by an indirect jump (`case` jump-table arms) run inside the frame body.
func xaDwcBodyNext(in any, body any) any {
	if (xaDwcStFp(in) < 0) {
		return body
	} else if (alTruthy(xaDwcStCsP(body)) && (!alTruthy(xaDwcStCsP(in)))) {
		return body
	} else if (!alTruthy(xaDwcStWeakP(in))) {
		return xaDwcStStrip(in)
	} else if (xaDwcStFp(body) < 0) {
		return xaDwcStStrip(in)
	} else {
		return body
	}
}

// Prune any x86-64 rsp-frame callee-saved bit whose save slot lies below the current stack pointer (`slot > sp`).
func xaDwcPruneCsmLoop(cs any, sp any, cm any) any {
	if ((cs == nil) || (cm == 0)) {
		return cm
	} else {
		e := alHead(cs)
		b := xaDwcCsBit(alHead(e))
		return xaDwcPruneCsmLoop(
			alTail(cs),
			sp,
			func() any { if ((!(b == 0)) && (alTail(e) > sp)) { return (cm & alWrap((63 - b))) }; return cm }(),
		)
	}
}

func xaDwcPruneCsm(st any, cs any) any {
	cm := xaDwcStCsm(st)
	if ((cm == 0) || (cs == nil)) {
		return st
	} else {
		return xaDwcStWithCsm(st, xaDwcPruneCsmLoop(cs, xaDwcStSp(st), cm))
	}
}

// One forward sweep over the ascending block starts `pts`, consuming the (forward) events in step. Each block's
// state joins its fall-through and the edges recorded so far; a block with neither (entered only through an
// indirect jump, such as a catch handler, or dead) gets the fallback frame-pointer state of `xa-dwc-body-next`,
// weakly. Rows for every change of the visible rule are pushed onto `ops`. Returns `#(ops pending changed)`;
// changed means a backward edge brought new information.
func xaDwcSweep(pts any, evs any, all any, pending any, fnlen any, cur any, prev any, loc any, body any, changed any, ops any, a64 any, cs any) any {
	if (pts == nil) {
		return []any{ops, pending, changed}
	} else {
		p := alHead(pts)
		in0 := xaDwcJoinIn(cur, alGet(pending, p))
		in := func() any { if (in0 < 0) { return xaDwcStWeak(body) }; return in0 }()
		rule := xaDwcRule(in)
		moved := (!(rule == prev))
		ops2 := func() any {
			if alTruthy(moved) {
				return xaDwcEmitRule(
					prev,
					rule,
					xaDwcEmitAdvance(
						func() any { if alTruthy(a64) { return alShr(alWrap((p - loc)), 2) }; return alWrap((p - loc)) }(),
						ops,
					),
					a64,
					cs,
				)
			} else {
				return ops
			}
		}()
		body2 := xaDwcBodyNext(in, body)
		if (!(pairp(evs) && (alHead(alHead(evs)) == p))) {
			return xaDwcSweep(
				alTail(pts),
				evs,
				all,
				pending,
				fnlen,
				in,
				rule,
				func() any { if alTruthy(moved) { return p }; return loc }(),
				body2,
				changed,
				ops2,
				a64,
				cs,
			)
		} else {
			pk := alTail(alHead(evs))
			kind := xaDwcPkKind(pk)
			out0 := xaDwcStepEv(in, pk, kind, alTail(evs), all, fnlen, a64)
			out := func() any { if ((!alTruthy(a64)) && (xaDwcStFp(out0) < 0)) { return xaDwcPruneCsm(out0, cs) }; return out0 }()
			rec := xaDwcRecordEdge(pending, alHead(evs), fnlen, p, out, a64)
			cur2 := func() any {
				if alTruthy(xaDwcPathEndP(kind)) {
					return -1
				} else if (kind == 18) {
					return xaDwcStWeak(out)
				} else {
					return out
				}
			}()
			return xaDwcSweep(
				alTail(pts),
				alTail(evs),
				all,
				alHead(rec),
				fnlen,
				cur2,
				rule,
				func() any { if alTruthy(moved) { return p }; return loc }(),
				body2,
				alOr(changed, func() any { return alTail(rec) }),
				ops2,
				a64,
				cs,
			)
		}
	}
}

// Sweep until no backward edge changes a state (at most `left` more times); returns the reversed call-frame
// instructions (a single nop when the rule never changes), or nil when the states do not settle.
func xaDwcSweepFix(pts any, evs any, pending any, fnlen any, seed any, left any, a64 any, cs any) any {
	r := xaDwcSweep(
		pts,
		evs,
		evs,
		pending,
		fnlen,
		seed,
		xaDwcRuleEntry(a64),
		0,
		xaDwcStStrip(seed),
		nil,
		nil,
		a64,
		cs,
	)
	if (!(alTruthy(alAt(r, 2)))) {
		if (alAt(r, 0) == nil) {
			return []any{0}
		} else {
			return alAt(r, 0)
		}
	} else if (left <= 0) {
		return nil
	} else {
		return xaDwcSweepFix(pts, evs, alAt(r, 1), fnlen, seed, alWrap((left - 1)), a64, cs)
	}
}

// Reversed call-frame instructions of the function `[off, off+fnlen)` of `s` from entry state `seed`, or nil when
// its decode is not trustworthy (undecodable bytes, an overrun of its end, or a branch into an instruction).
func xaDwcFnRows(s any, off any, fnlen any, seed any, a64 any) any {
	dec := xaDwcFnDecode(s, off, alWrap((off + fnlen)), off, nil, a64)
	evs0 := reverse(alTail(dec))
	tgts := func() any { if alTruthy(alHead(dec)) { return xaDwcDedup(xaDwcIsort(xaDwcFnTargets(evs0, fnlen, nil, a64)), -1, nil) }; return nil }()
	evs1 := func() any { if (alTruthy(a64) && alTruthy(alHead(dec))) { return xaDwaMarkCallBrackets(evs0, fnlen, tgts, nil) }; return evs0 }()
	csr := func() any {
		if (!alTruthy(alHead(dec))) {
			return nil
		} else if alTruthy(a64) {
			if (seed == xaDwcStEntryA64()) {
				return xaDwaCsScan(s, off, fnlen, evs1, tgts)
			} else {
				return nil
			}
		} else if (seed == xaDwcStEntry()) {
			return xaDwcCsScanChecked(s, off, fnlen, evs1, tgts)
		} else {
			return nil
		}
	}()
	evs := func() any {
		if (csr == nil) {
			return evs1
		} else if alTruthy(a64) {
			return xaDwaCsMark(evs1, alTail(csr), nil)
		} else {
			return xaDwcCsMark(evs1, alTail(csr), nil)
		}
	}()
	if ((!alTruthy(alHead(dec))) ||
		(!(alTruthy(xaDwcFnCheckTargets(s, off, alWrap((off + fnlen)), off, tgts, a64))))) {
		return nil
	} else {
		pts := xaDwcDedup(xaDwcMergeAsc(alCons(0, xaDwcEvPoints(evs, fnlen, nil)), tgts, nil), -1, nil)
		return xaDwcSweepFix(
			pts,
			evs,
			map[any]any{},
			fnlen,
			seed,
			8,
			a64,
			func() any { if (csr == nil) { return nil }; return alHead(csr) }(),
		)
	}
}

// True for a register a prologue push may save: rbx (3) or r12-r15.
func xaDwcCsRegP(r any) any {
	return ((r == 3) || ((r >= 12) && (r <= 15)))
}

// True when `evs` contains any rbp-frame instruction (`push rbp`, `mov rbp, rsp`, `lea rbp, [rsp+d]`).
func xaDwcEvsHasRbpP(evs any) any {
	if (evs == nil) {
		return nil
	} else {
		pk := alTail(alHead(evs))
		k := xaDwcPkKind(pk)
		if (((k == 1) && (xaDwcPkArg(pk) == 5)) || (k == 5) || (k == 17)) {
			return true
		} else {
			return xaDwcEvsHasRbpP(alTail(evs))
		}
	}
}

// Tag returned by `xa-dwc-cs-scan-acc` for completed `phase`: `'rsp` for frameless rsp push/pop (`phase == 6`),
// `t` for raw-frame `mov [rbp-d], reg` saves (`phase` 4..5), `nil` for rbp push saves (`phase` 3).
func xaDwcCsPhaseTag(phase any) any {
	if (phase == 6) {
		return alSym("rsp")
	} else if (phase >= 4) {
		return true
	} else {
		return nil
	}
}

// Scan the leading events of a function for the frame prologue: `phase` 0 before `push rbp`, 1 after it, 2 after
// `mov rbp, rsp` (no header push yet), 3 after the optional slot-count/header push or among register pushes, 4 among
// raw-frame `mov [rbp-d], reg` saves without a header push (`slot >= 24`), 5 after a header push (`slot >= 32`,
// never `[rbp-8]`), 6 among a frameless rsp-based compacted prologue's distinct `push cs-reg` saves; `sp` = CFA - rsp
// after the previous event, `end` = offset just past it (-1 before the prologue), `acc` the reversed
// `#(dwarf-reg slot offset)` saves, `tgts` the internal branch targets. Returns `(tag . acc)` or nil.
func xaDwcCsScanAcc(evs any, phase any, sp any, end any, acc any, tgts any) any {
	if (evs == nil) {
		if (acc == nil) {
			return nil
		} else {
			return alCons(xaDwcCsPhaseTag(phase), acc)
		}
	} else {
		ev := alHead(evs)
		k := xaDwcPkKind(alTail(ev))
		a := xaDwcPkArg(alTail(ev))
		adj := (alHead(ev) == end)
		nend := alWrap((alHead(ev) + xaDwcPkLen(alTail(ev))))
		if ((phase == 0) && ((k == 10) || (k == 23))) {
			return xaDwcCsScanAcc(alTail(evs), 0, 8, -1, nil, tgts)
		} else if ((phase == 0) && (k == 1) && (a == 5)) {
			return xaDwcCsScanAcc(alTail(evs), 1, 16, nend, nil, tgts)
		} else if ((phase == 0) &&
			(k == 1) &&
			alTruthy(xaDwcCsRegP(a)) &&
			((alHead(ev) == 0) || (!(alTruthy(xaDwcCsTargetInP(tgts, alHead(ev)))))) &&
			(!alTruthy(xaDwcEvsHasRbpP(alTail(evs))))) {
			return xaDwcCsScanAcc(alTail(evs), 6, 16, nend, []any{[]any{a, 16, alHead(ev)}}, tgts)
		} else if (phase == 0) {
			return nil
		} else if (!alTruthy(adj)) {
			if (acc == nil) {
				return nil
			} else {
				return alCons(xaDwcCsPhaseTag(phase), acc)
			}
		} else if alTruthy(xaDwcCsTargetInP(tgts, alHead(ev))) {
			if ((phase >= 4) && (phase <= 5)) {
				if (acc == nil) {
					return nil
				} else {
					return alCons(true, acc)
				}
			} else if alTruthy(xaDwcCsConsumesP(phase, k, a, sp, acc)) {
				return nil
			} else {
				if (acc == nil) {
					return nil
				} else {
					return alCons(xaDwcCsPhaseTag(phase), acc)
				}
			}
		} else if ((phase == 1) && (k == 5)) {
			return xaDwcCsScanAcc(alTail(evs), 2, sp, nend, nil, tgts)
		} else if ((phase == 2) && (k == 1) && (a == 16)) {
			return xaDwcCsScanAcc(alTail(evs), 3, alWrap((sp + 8)), nend, nil, tgts)
		} else if ((phase >= 2) && (phase <= 3) && (k == 1) && alTruthy(xaDwcCsRegP(a))) {
			return xaDwcCsScanAcc(
				alTail(evs),
				3,
				alWrap((sp + 8)),
				nend,
				alCons([]any{a, alWrap((sp + 8)), alHead(ev)}, acc),
				tgts,
			)
		} else if ((phase >= 2) && (phase <= 3) && (k == 3) && (acc == nil)) {
			return xaDwcCsScanAcc(
				alTail(evs),
				func() any { if (phase == 3) { return 5 }; return 4 }(),
				alWrap((sp + a)),
				nend,
				nil,
				tgts,
			)
		} else if ((phase >= 4) &&
			(phase <= 5) &&
			(k == 23) &&
			alTruthy(func() any {
				slot := alWrap((16 + alShr(a, 5)))
				r := (a & 31)
				return ((slot >= func() any { if (phase == 5) { return 32 }; return 24 }()) &&
					(slot <= sp) &&
					(!(alTruthy(xaDwcCsHasRegP(acc, r)))) &&
					(!(alTruthy(xaDwcCsHasSlotP(acc, slot)))))
			}())) {
			return xaDwcCsScanAcc(
				alTail(evs),
				phase,
				sp,
				nend,
				alCons([]any{(a & 31), alWrap((16 + alShr(a, 5))), alHead(ev)}, acc),
				tgts,
			)
		} else if ((phase == 6) && (k == 1) && alTruthy(xaDwcCsRegP(a)) && (!(alTruthy(xaDwcCsHasRegP(acc, a))))) {
			return xaDwcCsScanAcc(
				alTail(evs),
				6,
				alWrap((sp + 8)),
				nend,
				alCons([]any{a, alWrap((sp + 8)), alHead(ev)}, acc),
				tgts,
			)
		} else {
			if (acc == nil) {
				return nil
			} else {
				return alCons(xaDwcCsPhaseTag(phase), acc)
			}
		}
	}
}

// Scan the leading events of a function for its callee-saved prologue; returns `(saves . mark-spec)` or nil.
func xaDwcCsScan(evs any, phase any, sp any, end any, acc any, tgts any) any {
	r := xaDwcCsScanAcc(evs, phase, sp, end, acc, tgts)
	if (r == nil) {
		return nil
	} else if alEq(alHead(r), alSym("rsp")) {
		return xaDwcCsResultRsp(alTail(r))
	} else {
		return xaDwcCsResult(alTail(r))
	}
}

// Scan the prologue of `[off, off+fnlen)` and, for raw-frame `mov [rbp-d], reg` saves, drop any trailing candidate
// whose `[rbp-d]` slot is written or address-taken later in the body (such as `l.cpu.has`'s `tmp0` scratch save).
func xaDwcCsScanChecked(s any, off any, fnlen any, evs any, tgts any) any {
	r := xaDwcCsScanAcc(evs, 0, 0, -1, nil, tgts)
	if (r == nil) {
		return nil
	} else if alEq(alHead(r), alSym("rsp")) {
		return xaDwcCsResultRsp(alTail(r))
	} else if (!alTruthy(alHead(r))) {
		return xaDwcCsResult(alTail(r))
	} else {
		acc := alTail(r)
		lastOff := alAt(alHead(acc), 2)
		pk := xaDwcDecode(s, alWrap((off + lastOff)), alWrap((off + fnlen)))
		start := alWrap((alWrap((off + lastOff)) + xaDwcPkLen(pk)))
		saves := xaDwcCsSaves(acc, nil)
		bad := xaDwcCsRawClobbers(s, start, alWrap((off + fnlen)), saves, 0, nil)
		if alEq(bad, alSym("all")) {
			return nil
		} else {
			return xaDwcCsResult(xaDwcCsKeepClean(reverse(acc), bad, nil))
		}
	}
}

// True when `saves` (`(reg . slot)` list) contains the exact `(r . slot)` pair.
func xaDwcCsMatchSaveP(saves any, r any, slot any) any {
	if (saves == nil) {
		return nil
	} else if ((alHead(alHead(saves)) == r) && (alTail(alHead(saves)) == slot)) {
		return true
	} else {
		return xaDwcCsMatchSaveP(alTail(saves), r, slot)
	}
}

// True when a write/lea covering `[disp, disp+w)` relative to `rbp` overlaps CFA slot `slot` (`[rbp-(slot-16), +8)`).
func xaDwcCsSlotHitP(slot any, disp any, w any) any {
	lo := alWrap((16 - slot))
	return ((disp < alWrap((lo + 8))) && (alWrap((disp + w)) > lo))
}

// True when any `(disp . w)` entry in `bad` overlaps CFA slot `slot`.
func xaDwcCsSlotClobP(slot any, bad any) any {
	if (bad == nil) {
		return nil
	} else if alTruthy(xaDwcCsSlotHitP(slot, alHead(alHead(bad)), alTail(alHead(bad)))) {
		return true
	} else {
		return xaDwcCsSlotClobP(slot, alTail(bad))
	}
}

// Keep the longest forward prefix of raw-frame save records `fwd` whose slots are never clobbered in `bad`, returned
// reversed (matching `xa-dwc-cs-result`).
func xaDwcCsKeepClean(fwd any, bad any, acc any) any {
	if (fwd == nil) {
		return acc
	} else if alTruthy(xaDwcCsSlotClobP(alAt(alHead(fwd), 1), bad)) {
		return acc
	} else {
		return xaDwcCsKeepClean(alTail(fwd), bad, alCons(alHead(fwd), acc))
	}
}

// True when the ModRM memory operand at `j` is SIB-indexed with base `rbp` (`mod` 1 or 2, `rm=4`, `base=5`, no REX.B).
func xaDwcMemRbpSibP(s any, j any, rex any, end any) any {
	m := alAt(s, j)
	md := alShr(m, 6)
	return (((md == 1) || (md == 2)) &&
		((m & 7) == 4) &&
		((rex & 1) == 0) &&
		(alWrap((j + 1)) < end) &&
		((alAt(s, alWrap((j + 1))) & 7) == 5))
}

// Classify the `[rbp + disp]` write/lea range of a memory ModRM at `j` of width `w`: `(disp . w)`, `'all` for an
// indexed `rbp` SIB write, or nil when the operand does not address `rbp`.
func xaDwcRbpWrModrm(s any, j any, rex any, end any, w any) any {
	if ((w <= 0) || (j >= end) || (alShr(alAt(s, j), 6) == 3)) {
		return nil
	} else if alTruthy(xaDwcMemRbpP(s, j, rex)) {
		return alCons(xaDwcMemDisp(s, j), w)
	} else if alTruthy(xaDwcMemRbpSibP(s, j, rex, end)) {
		return alSym("all")
	} else {
		return nil
	}
}

// Write width (bytes) of a 1-byte opcode `op` whose ModRM reg field is `reg` when writing to memory (or `lea`), else 0.
func xaDwcWrW1b(op any, reg any) any {
	if ((op < 56) && ((op & 7) <= 1)) {
		return 8
	} else if ((op >= 128) && (op <= 131) && (!(reg == 7))) {
		return 8
	} else if ((op == 134) ||
		(op == 135) ||
		(op == 136) ||
		(op == 137) ||
		(op == 140) ||
		(op == 141) ||
		(op == 143) ||
		(op == 192) ||
		(op == 193) ||
		(op == 198) ||
		(op == 199) ||
		((op >= 208) && (op <= 211))) {
		return 8
	} else if (((op == 246) || (op == 247)) && ((reg == 2) || (reg == 3))) {
		return 8
	} else if (((op == 254) || (op == 255)) && (reg <= 1)) {
		return 8
	} else {
		return 0
	}
}

// Write width (bytes) of a `0F xx` opcode `op` with prefix flags `fl` and ModRM reg field `reg`, else 0.
func xaDwcWrW0f(op any, reg any, fl any) any {
	if ((op == 17) ||
		(op == 19) ||
		(op == 23) ||
		(op == 41) ||
		(op == 43) ||
		(op == 127) ||
		(op == 214) ||
		(op == 231) ||
		((op == 126) && ((fl & 4) == 0))) {
		return 16
	} else if (((op >= 144) && (op <= 159)) ||
		(op == 164) ||
		(op == 165) ||
		(op == 171) ||
		(op == 172) ||
		(op == 173) ||
		(op == 176) ||
		(op == 177) ||
		(op == 179) ||
		(op == 187) ||
		(op == 192) ||
		(op == 193) ||
		((op == 186) && (reg >= 5))) {
		return 8
	} else {
		return 0
	}
}

// Write width (bytes) of a VEX/EVEX opcode `op` in map `mp` with pp field `pp`, else 0.
func xaDwcWrWVex(mp any, op any, pp any) any {
	if ((mp == 1) &&
		((op == 17) ||
			(op == 19) ||
			(op == 23) ||
			(op == 41) ||
			(op == 43) ||
			(op == 127) ||
			(op == 214) ||
			(op == 231) ||
			((op == 126) && (!(pp == 2))))) {
		return 32
	} else if ((mp == 3) && (((op >= 20) && (op <= 23)) || (op == 25) || (op == 29) || (op == 57))) {
		return 16
	} else {
		return 0
	}
}

// `[rbp + disp]` write/lea range `(disp . w)` or `'all` of the instruction starting at `i` (after prefixes `fl`/`rex`),
// or nil when it does not write or take the address of an `rbp`-relative stack slot.
func xaDwcRbpWrPfx(s any, st any, i any, end any, fl any, rex any) any {
	if ((i >= end) || (alWrap((i - st)) > 14)) {
		return nil
	} else {
		b := alAt(s, i)
		if alTruthy(xaDwcLegacyPfxP(b)) {
			return xaDwcRbpWrPfx(
				s,
				st,
				alWrap((i + 1)),
				end,
				(fl | func() any {
					if (b == 102) {
						return 1
					} else if (b == 103) {
						return 2
					} else if (b == 243) {
						return 4
					} else if (b == 242) {
						return 8
					} else {
						return 0
					}
				}()),
				0,
			)
		} else if ((b >= 64) && (b <= 79)) {
			return xaDwcRbpWrPfx(s, st, alWrap((i + 1)), end, fl, b)
		} else if (b == 15) {
			return xaDwcRbpWr0f(s, alWrap((i + 1)), end, fl, rex)
		} else if ((rex == 0) && ((b == 196) || (b == 197) || (b == 98))) {
			return xaDwcRbpWrVex(s, i, end, b)
		} else {
			code := alWrap((alAt(xaDwcOp1Tbl(), b) - 48))
			j := alWrap((i + 1))
			if (((code & 1) == 0) || (j >= end)) {
				return nil
			} else {
				return xaDwcRbpWrModrm(s, j, rex, end, xaDwcWrW1b(b, (alShr(alAt(s, j), 3) & 7)))
			}
		}
	}
}

// `[rbp + disp]` write/lea range of a `0F` instruction whose second opcode byte is at `i`.
func xaDwcRbpWr0f(s any, i any, end any, fl any, rex any) any {
	if (i >= end) {
		return nil
	} else {
		op := alAt(s, i)
		if ((op == 56) || (op == 58)) {
			if (alWrap((i + 2)) >= end) {
				return nil
			} else {
				op3 := alAt(s, alWrap((i + 1)))
				j := alWrap((i + 2))
				return xaDwcRbpWrModrm(
					s,
					j,
					rex,
					end,
					func() any { if (((op == 56) && (op3 == 241)) || ((op == 58) && (op3 >= 20) && (op3 <= 23))) { return 8 }; return 0 }(),
				)
			}
		} else {
			code := alWrap((alAt(xaDwcOp2Tbl(), op) - 48))
			j := alWrap((i + 1))
			if (((code & 1) == 0) || (j >= end)) {
				return nil
			} else {
				return xaDwcRbpWrModrm(s, j, rex, end, xaDwcWrW0f(op, (alShr(alAt(s, j), 3) & 7), fl))
			}
		}
	}
}

// `[rbp + disp]` write/lea range of a VEX/EVEX instruction whose escape byte `b` is at `i`.
func xaDwcRbpWrVex(s any, i any, end any, b any) any {
	if ((b == 197) && (alWrap((i + 3)) < end)) {
		p := alAt(s, alWrap((i + 1)))
		return xaDwcRbpWrModrm(
			s,
			alWrap((i + 3)),
			func() any { if (p >= 128) { return 64 }; return 68 }(),
			end,
			xaDwcWrWVex(1, alAt(s, alWrap((i + 2))), (p & 3)),
		)
	} else if ((b == 196) && (alWrap((i + 4)) < end)) {
		p0 := alAt(s, alWrap((i + 1)))
		p1 := alAt(s, alWrap((i + 2)))
		rex := (64 | (((alShr(p0, 5) & 7) ^ 7) | func() any { if (p1 >= 128) { return 8 }; return 0 }()))
		return xaDwcRbpWrModrm(
			s,
			alWrap((i + 4)),
			rex,
			end,
			xaDwcWrWVex((p0 & 31), alAt(s, alWrap((i + 3))), (p1 & 3)),
		)
	} else if ((b == 98) && (alWrap((i + 5)) < end)) {
		p0 := alAt(s, alWrap((i + 1)))
		p1 := alAt(s, alWrap((i + 2)))
		rex := (64 | (((alShr(p0, 5) & 7) ^ 7) | func() any { if (p1 >= 128) { return 8 }; return 0 }()))
		return xaDwcRbpWrModrm(
			s,
			alWrap((i + 5)),
			rex,
			end,
			xaDwcWrWVex((p0 & 7), alAt(s, alWrap((i + 4))), (p1 & 3)),
		)
	} else {
		return nil
	}
}

// Scan `[i, end)` after the candidate raw-frame prologue saves and collect every `[rbp + disp]` write/lea `(disp . w)`
// (or `'all` on an indexed `rbp` write), exempting identical saves inside a shrink-wrapped duplicate prologue (`dup`).
func xaDwcCsRawClobbers(s any, i any, end any, saves any, dup any, acc any) any {
	if (i >= end) {
		return acc
	} else {
		pk := xaDwcDecode(s, i, end)
		if (pk == 0) {
			return alSym("all")
		} else {
			len_2 := xaDwcPkLen(pk)
			k := xaDwcPkKind(pk)
			a := xaDwcPkArg(pk)
			ni := alWrap((i + len_2))
			dupSave := alAnd(
				(dup == 4),
				func() any {
					return alAnd(
						(k == 23),
						func() any {
							return xaDwcCsMatchSaveP(saves, (a & 31), alWrap((16 + alShr(a, 5))))
						},
					)
				},
			)
			ndup := func() any {
				if alTruthy(dupSave) {
					return 4
				} else if ((k == 1) && (a == 5)) {
					return 1
				} else if ((dup == 1) && (k == 5)) {
					return 2
				} else if ((dup == 2) && (k == 1) && (a == 16)) {
					return 3
				} else if (((dup == 2) || (dup == 3)) && (k == 3)) {
					return 4
				} else {
					return 0
				}
			}()
			if alTruthy(dupSave) {
				return xaDwcCsRawClobbers(s, ni, end, saves, 4, acc)
			} else {
				wr := xaDwcRbpWrPfx(s, i, i, end, 0, 0)
				if alEq(wr, alSym("all")) {
					return alSym("all")
				} else if (wr == nil) {
					return xaDwcCsRawClobbers(s, ni, end, saves, ndup, acc)
				} else {
					return xaDwcCsRawClobbers(s, ni, end, saves, ndup, alCons(wr, acc))
				}
			}
		}
	}
}

// True when xa-dwc-cs-scan-acc would take event kind `k` (arg `a`) into the frame setup at `phase` (1..3): a branch
// target there enters the prologue midway (no rules), while one on the first body instruction keeps completed saves.
func xaDwcCsConsumesP(phase any, k any, a any, sp any, acc any) any {
	return alOr(
		((phase == 1) && (k == 5)),
		func() any {
			return alOr(
				((phase == 2) && (k == 1) && (a == 16)),
				func() any {
					return alOr(
						alAnd(
							(phase >= 2),
							func() any {
								return alAnd(
									(phase <= 3),
									func() any {
										return alOr(
											alAnd((k == 1), func() any { return xaDwcCsRegP(a) }),
											func() any {
												return ((k == 3) && (acc == nil))
											},
										)
									},
								)
							},
						),
						func() any {
							return alAnd(
								(phase == 6),
								func() any {
									return alAnd(
										(k == 1),
										func() any {
											return alAnd(xaDwcCsRegP(a), func() any { return (!(alTruthy(xaDwcCsHasRegP(acc, a)))) })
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

// True when the reversed save records `acc` already hold register `r` (a second store is not a prologue save).
func xaDwcCsHasRegP(acc any, r any) any {
	if (acc == nil) {
		return nil
	} else if (alAt(alHead(acc), 0) == r) {
		return true
	} else {
		return xaDwcCsHasRegP(alTail(acc), r)
	}
}

// True when the reversed save records `acc` already use CFA slot `slot` (overlapping saves are not a prologue).
func xaDwcCsHasSlotP(acc any, slot any) any {
	if (acc == nil) {
		return nil
	} else if (alAt(alHead(acc), 1) == slot) {
		return true
	} else {
		return xaDwcCsHasSlotP(alTail(acc), slot)
	}
}

// True when an internal branch target equals offset `p`.
func xaDwcCsTargetInP(tgts any, p any) any {
	if (tgts == nil) {
		return nil
	} else if (alHead(tgts) == p) {
		return true
	} else {
		return xaDwcCsTargetInP(alTail(tgts), p)
	}
}

// `(saves . completing-offset)` from the reversed `#(reg slot offset)` pushes, or nil when there are none.
func xaDwcCsResult(acc any) any {
	if (acc == nil) {
		return nil
	} else {
		return alCons(xaDwcCsSaves(acc, nil), alAt(alHead(acc), 2))
	}
}

// `(saves . push-offsets)` for frameless rsp-based push/pop frames (each push marked kind 26 for per-register rules).
func xaDwcCsResultRsp(acc any) any {
	if (acc == nil) {
		return nil
	} else {
		return alCons(xaDwcCsSaves(acc, nil), xaDwcCsOffs(acc, nil))
	}
}

// Ascending offset list of the reversed `#(reg slot offset)` pushes.
func xaDwcCsOffs(acc any, out any) any {
	if (acc == nil) {
		return out
	} else {
		return xaDwcCsOffs(alTail(acc), alCons(alAt(alHead(acc), 2), out))
	}
}

// `(dwarf-reg . slot)` of the pushes (DWARF numbers equal hardware numbers for rbx and r12-r15).
func xaDwcCsSaves(acc any, out any) any {
	if (acc == nil) {
		return out
	} else {
		return xaDwcCsSaves(alTail(acc), alCons(alCons(alAt(alHead(acc), 0), alAt(alHead(acc), 1)), out))
	}
}

// Re-kind every push at an offset in ascending list `ps` as kind 26 (per-register rsp-frame callee-saved push).
func xaDwcCsMarkRsp(evs any, ps any, acc any) any {
	if ((evs == nil) || (ps == nil)) {
		return xaDwcRevOnto(acc, evs)
	} else if (alHead(alHead(evs)) == alHead(ps)) {
		pk := alTail(alHead(evs))
		return xaDwcCsMarkRsp(
			alTail(evs),
			alTail(ps),
			alCons(alCons(alHead(ps), xaDwcPk(xaDwcPkLen(pk), 26, xaDwcPkArg(pk))), acc),
		)
	} else {
		return xaDwcCsMarkRsp(alTail(evs), ps, alCons(alHead(evs), acc))
	}
}

// Events with the push (or raw-frame store) at offset `p` re-kinded 21 (or 25), or each offset in list `p` re-kinded 26.
func xaDwcCsMark(evs any, p any, acc any) any {
	if pairp(p) {
		return xaDwcCsMarkRsp(evs, p, acc)
	} else if (evs == nil) {
		return reverse(acc)
	} else if (alHead(alHead(evs)) == p) {
		pk := alTail(alHead(evs))
		k2 := func() any { if (xaDwcPkKind(pk) == 23) { return 25 }; return 21 }()
		return xaDwcRevOnto(alCons(alCons(p, xaDwcPk(xaDwcPkLen(pk), k2, xaDwcPkArg(pk))), acc), alTail(evs))
	} else {
		return xaDwcCsMark(alTail(evs), p, alCons(alHead(evs), acc))
	}
}

// Push the ULEB128 encoding of a non-negative integer onto a reversed byte list.
func xaDwcUleb(v any, acc any) any {
	lo := (v & 127)
	hi := alShr(v, 7)
	if (hi == 0) {
		return alCons(lo, acc)
	} else {
		return xaDwcUleb(hi, alCons((lo | 128), acc))
	}
}

// Push a little-endian unsigned integer of `n` bytes onto a reversed byte list.
func xaDwcUint(v any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaDwcUint(alShr(v, 8), alWrap((n - 1)), alCons((v & 255), acc))
	}
}

// Visible CFA rule of a state: 0 when the CFA is unknown, else `reg | off << 3 | (sv-rule + 1) << 24 | csm << 44`,
// where reg is 6 (rbp) or 7 (rsp), the rbp rule is its save slot, 0 (same value) or -1 (undefined), and `csm` is
// the 6-bit saved callee-saved register mask.
func xaDwcRule(st0 any) any {
	st := xaDwcStStrip(st0)
	sp := xaDwcStSp(st)
	fp := xaDwcStFp(st)
	sv := xaDwcStSv(st)
	svr := func() any { if ((sv > 0) && (!((sv & 7) == 0))) { return -1 }; return sv }()
	csm := alWrap(alShl(xaDwcStCsm(st), 44))
	if (fp >= 0) {
		return alWrap((alWrap((alWrap((6 + alWrap(alShl(fp, 3)))) + alWrap(alShl(alWrap((svr + 1)), 24)))) + csm))
	} else if (sp >= 0) {
		return alWrap((alWrap((alWrap((7 + alWrap(alShl(sp, 3)))) + alWrap(alShl(alWrap((svr + 1)), 24)))) + csm))
	} else {
		return 0
	}
}

// 6-bit callee-saved register bitmask of rule `r`.
func xaDwcRuleCsm(r any) any {
	return (alShr(r, 44) & 63)
}

// True when rule `r` has any callee-saved register in its save slot.
func xaDwcRuleCsP(r any) any {
	return (!(xaDwcRuleCsm(r) == 0))
}

// Frame-pointer rule field of rule `r` (save slot + 1).
func xaDwcRuleSv(r any) any {
	return (alShr(r, 24) & 524287)
}

// Push the rules of the callee-saved registers `cs` (`(dwarf-reg . slot)`): in their slots, or restored.
func xaDwcEmitCs(cs any, on any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xaDwcEmitCs(
			alTail(cs),
			on,
			func() any { if alTruthy(on) { return xaDwcUleb(alWrap(alDiv(alTail(alHead(cs)), 8)), alCons((128 | alHead(alHead(cs))), acc)) }; return alCons((192 | alHead(alHead(cs))), acc) }(),
		)
	}
}

// Emit per-register `DW_CFA_offset` / `DW_CFA_restore` transitions between masks `pm` and `cm`.
func xaDwcEmitCsDiffX64(cs any, pm any, cm any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		e := alHead(cs)
		r := alHead(e)
		b := xaDwcCsBit(r)
		on0 := (!((pm & b) == 0))
		on1 := (!((cm & b) == 0))
		return xaDwcEmitCsDiffX64(
			alTail(cs),
			pm,
			cm,
			func() any {
				if alEq(on0, on1) {
					return acc
				} else if alTruthy(on1) {
					return xaDwcUleb(alWrap(alDiv(alTail(e), 8)), alCons((128 | r), acc))
				} else {
					return alCons((192 | r), acc)
				}
			}(),
		)
	}
}

func xaDwcEmitCsDiff(cs any, pm any, cm any, a64 any, acc any) any {
	if ((cs == nil) || (pm == cm)) {
		return acc
	} else if alTruthy(a64) {
		on0 := (!(pm == 0))
		on1 := (!(cm == 0))
		if alEq(on0, on1) {
			return acc
		} else {
			return xaDwcEmitCs(cs, on1, acc)
		}
	} else {
		return xaDwcEmitCsDiffX64(cs, pm, cm, acc)
	}
}

// Rule of the CIE's initial instructions: CFA = rsp + 8 (x86-64) or sp + 0 (AArch64), frame pointer unchanged.
func xaDwcRuleEntry(a64 any) any {
	return xaDwcRule(func() any { if alTruthy(a64) { return xaDwcStEntryA64() }; return xaDwcStEntry() }())
}

// AArch64 function-entry state: CFA = sp (the return address is in x30), caller's x29 still in x29.
func xaDwcStEntryA64() any {
	return xaDwcSt(0, -1, 0)
}

// Push the AArch64 rule of DWARF register `r` for save slot `slot` (0 = same value, -1 = undefined).
func xaDwcEmitA64Reg(r any, slot any, acc any) any {
	if (slot > 0) {
		return xaDwcUleb(alWrap(alDiv(slot, 8)), alCons((128 | r), acc))
	} else if (slot == 0) {
		return alCons((192 | r), acc)
	} else {
		return alCons(r, alCons(7, acc))
	}
}

// Push the AArch64 rules of the frame record for x29 save slot `svr`: x29 there and x30 eight bytes above it.
func xaDwcEmitA64Pair(svr any, acc any) any {
	return xaDwcEmitA64Reg(
		30,
		func() any { if (svr > 0) { return alWrap((svr - 8)) }; return svr }(),
		xaDwcEmitA64Reg(29, svr, acc),
	)
}

// Push the rbp rule `svr` (save slot, 0 = same value, -1 = undefined).
func xaDwcEmitRbp(svr any, acc any) any {
	if (svr > 0) {
		return xaDwcUleb(alWrap(alDiv(svr, 8)), alCons(134, acc))
	} else if (svr == 0) {
		return alCons(198, acc)
	} else {
		return alCons(6, alCons(7, acc))
	}
}

// Push the call-frame instructions that change rule `prev` into rule `cur` (AArch64 when `a64`: the CFA register is
// x29 or sp, and the frame-record rules cover x29 and the return-address register x30), including the rules of the
// function's callee-saved registers `cs` when their saved state changes. An unknown CFA also restores them, so a
// `prev` of 0 always means that none are described.
func xaDwcEmitRule(prev any, cur any, acc any, a64 any, cs any) any {
	if (cur == 0) {
		if (prev == 0) {
			return acc
		} else if alTruthy(xaDwcRuleCsP(prev)) {
			return xaDwcEmitCsDiff(
				cs,
				xaDwcRuleCsm(prev),
				0,
				a64,
				alCons(func() any { if alTruthy(a64) { return 30 }; return 16 }(), alCons(7, acc)),
			)
		} else {
			return alCons(func() any { if alTruthy(a64) { return 30 }; return 16 }(), alCons(7, acc))
		}
	} else {
		a1 := func() any { if ((prev == 0) && (!alTruthy(a64))) { return alCons(1, alCons(144, acc)) }; return acc }()
		cfaSame := ((!(prev == 0)) && ((prev & 16777215) == (cur & 16777215)))
		reg := func() any { if alTruthy(a64) { return func() any { if ((cur & 7) == 6) { return 29 }; return 31 }() }; return (cur & 7) }()
		a2 := func() any { if alTruthy(cfaSame) { return a1 }; return xaDwcUleb((alShr(cur, 3) & 2097151), xaDwcUleb(reg, alCons(12, a1))) }()
		svr := alWrap((xaDwcRuleSv(cur) - 1))
		a3 := func() any {
			if ((!(prev == 0)) && (xaDwcRuleSv(prev) == xaDwcRuleSv(cur))) {
				return a2
			} else if alTruthy(a64) {
				return xaDwcEmitA64Pair(svr, a2)
			} else {
				return xaDwcEmitRbp(svr, a2)
			}
		}()
		pm := func() any { if (prev == 0) { return 0 }; return xaDwcRuleCsm(prev) }()
		return xaDwcEmitCsDiff(cs, pm, xaDwcRuleCsm(cur), a64, a3)
	}
}

// Push a `DW_CFA_advance_loc*` moving the location forward by `d` code-alignment units (bytes on x86-64, 4-byte
// instructions on AArch64).
func xaDwcEmitAdvance(d any, acc any) any {
	if (d <= 0) {
		return acc
	} else if (d < 64) {
		return alCons((64 | d), acc)
	} else if (d < 256) {
		return alCons(d, alCons(2, acc))
	} else if (d < 65536) {
		return xaDwcUint(d, 2, alCons(3, acc))
	} else {
		return xaDwcUint(d, 4, alCons(4, acc))
	}
}

// Reversed call-frame instructions of one function at offset `off` of `s`, or nil when it cannot be described.
// Seed kinds: 0 ordinary entry, 1 continuation label inside an established frame, 2 outermost (the process entry:
// there is no return address, so unwinding stops here).
func xaDwcFnOps(s any, off any, fnlen any, seedKind any, a64 any) any {
	if (seedKind == 2) {
		return []any{func() any { if alTruthy(a64) { return 30 }; return 16 }(), 7}
	} else if (seedKind == 1) {
		return xaDwcFnRows(s, off, fnlen, xaDwcStFrame(), a64)
	} else {
		return xaDwcFnRows(
			s,
			off,
			fnlen,
			func() any { if alTruthy(a64) { return xaDwcStEntryA64() }; return xaDwcStEntry() }(),
			a64,
		)
	}
}

// Byte string of a reversed byte list (head = last byte).
func xaDwcBytes(rev any) any {
	if (rev == nil) {
		return ""
	} else {
		return bytesConcat(xaDwcBytesLoop(rev, nil))
	}
}

// Turn a reversed list of byte values into the forward list of their one-byte strings.
func xaDwcBytesLoop(rev any, acc any) any {
	if (rev == nil) {
		return acc
	} else {
		return xaDwcBytesLoop(alTail(rev), alCons(bytesByte(alHead(rev)), acc))
	}
}

// Push `DW_CFA_nop` padding so a record of `n` bytes grows to a multiple of 8.
func xaDwcPad8(n any, acc any) any {
	if ((n & 7) == 0) {
		return acc
	} else {
		return xaDwcPad8(alWrap((n + 1)), alCons(0, acc))
	}
}

// The CIE: version 1, empty augmentation, data alignment -8; x86-64: code alignment 1, return address column 16,
// initial rule CFA = rsp + 8 with the return address at CFA - 8; AArch64: code alignment 4, return address column
// 30 (x30), initial rule CFA = sp with x30 unchanged (24 bytes with the padding).
func xaDwcCie(a64 any) any {
	body := reverse(func() any { if alTruthy(a64) { return []any{255, 255, 255, 255, 1, 0, 4, 120, 30, 12, 31, 0, 8, 30} }; return []any{255, 255, 255, 255, 1, 0, 1, 120, 16, 12, 7, 8, 144, 1} }())
	n := alWrap((4 + alLen(body)))
	padded := xaDwcPad8(n, body)
	total := alWrap((n + alWrap((alLen(padded) - alLen(body)))))
	return xaDwcBytes(append(padded, xaDwcUint(alWrap((total - 4)), 4, nil)))
}

// One FDE (CIE pointer 0) covering `flen` bytes at address `addr` with reversed instructions `ops`.
func xaDwcFde(addr any, flen any, ops any) any {
	n := alWrap((24 + alLen(ops)))
	pad := (alWrap((8 - (n & 7))) & 7)
	hdr := xaDwcUint(
		flen,
		8,
		xaDwcUint(addr, 8, xaDwcUint(0, 4, xaDwcUint(alWrap((alWrap((n + pad)) - 4)), 4, nil))),
	)
	return xaDwcBytes(xaDwcPad8(n, append(ops, hdr)))
}

// Build the FDEs of `funcs` (each `(off len seed-kind)`, `off` into `s`, address `base + off`); returns
// `#(fde-bytes count failed relocs)` where relocs lists `(field-offset . code-offset)` for every initial-location
// field, measured from the start of the FDE list (the CIE precedes it).
func xaDwcFramesLoop(s any, base any, funcs any, pos any, acc any, rel any, nf any, nbad any, a64 any) any {
	if (funcs == nil) {
		return []any{
			func() any { if (acc == nil) { return "" }; return bytesConcat(reverse(acc)) }(),
			nf,
			nbad,
			reverse(rel),
		}
	} else {
		f := alHead(funcs)
		off := nth(0, f)
		flen := nth(1, f)
		ops := func() any { if (flen <= 0) { return nil }; return xaDwcFnOps(s, off, flen, nth(2, f), a64) }()
		if (ops == nil) {
			return xaDwcFramesLoop(
				s,
				base,
				alTail(funcs),
				pos,
				acc,
				rel,
				nf,
				func() any { if (flen <= 0) { return nbad }; return alWrap((nbad + 1)) }(),
				a64,
			)
		} else {
			fde := xaDwcFde(alWrap((base + off)), flen, ops)
			return xaDwcFramesLoop(
				s,
				base,
				alTail(funcs),
				alWrap((pos + alLen(fde))),
				alCons(fde, acc),
				alCons(alCons(alWrap((pos + 8)), off), rel),
				alWrap((nf + 1)),
				nbad,
				a64,
			)
		}
	}
}

// Assemble `.debug_frame` for `funcs` over the code string `s` mapped at address `base` (AArch64 code when `a64`):
// the CIE followed by one FDE per describable function. Returns `#(section fde-count failed-count loc-relocs)` with
// relocation field offsets relative to the section start.
func xaDwcDebugFrame(s any, base any, funcs any, a64 any) any {
	cie := xaDwcCie(a64)
	r := xaDwcFramesLoop(s, base, funcs, alLen(cie), nil, nil, 0, 0, a64)
	return []any{bytesConcat([]any{cie, alAt(r, 0)}), alAt(r, 1), alAt(r, 2), alAt(r, 3)}
}

