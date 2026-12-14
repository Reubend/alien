// [Alien pure view (go) | 52 fns, 0 structs | 0 effectful]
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

// True for an accepted legacy prefix byte (lock, rep, segment and operand size). The address-size prefix `67` is
// rejected: no emitter uses it and it changes the length of `moffs` and ModRM forms, so accepting it could desync.
func xaXaoAeLegacyPfxP(b int64) bool {
	return ((b == 240) ||
		(b == 242) ||
		(b == 243) ||
		(b == 46) ||
		(b == 54) ||
		(b == 62) ||
		(b == 38) ||
		(b == 100) ||
		(b == 101) ||
		(b == 102))
}

// Byte length of the ModRM operand (ModRM, SIB and displacement) at `p` of `t` bounded by `n`, as `(vec len dlen)`
// with the displacement length, or nil when truncated.
func xaXaoAeModrm(tx string, p int64, n int64) any {
	if (p >= n) {
		return nil
	} else {
		m := alAt(tx, p)
		md := alShr(m, 6)
		rm := (m & 7)
		sib := ((!(md == 3)) && (rm == 4))
		base := func() any { if (alTruthy(sib) && (alWrap((p + 1)) < n)) { return (alAt(tx, alWrap((p + 1))) & 7) }; return -1 }()
		dl := func() any {
			if (md == 3) {
				return 0
			} else if (md == 1) {
				return 1
			} else if (md == 2) {
				return 4
			} else if ((md == 0) && (rm == 5)) {
				return 4
			} else if ((md == 0) && alTruthy(sib) && (base == 5)) {
				return 4
			} else {
				return 0
			}
		}()
		ln := alWrap((1 + alWrap((func() any { if alTruthy(sib) { return 1 }; return 0 }() + dl))))
		if ((alTruthy(sib) && (alWrap((p + 1)) >= n)) || (alWrap((p + ln)) > n)) {
			return nil
		} else {
			return []any{ln, dl}
		}
	}
}

// Operand shape of one-byte opcode `b` as `(vec modrm-p imm-len)` given REX.W `w` and an operand-size prefix `o16`,
// or nil for an opcode invalid in 64-bit mode. A negative immediate length `-k` marks `F6`/`F7`, whose `/0` and `/1`
// (`test`) carry a `k`-byte immediate. REX.W overrides `66`, so a 16-bit immediate needs `66` without REX.W; a
// `66`-prefixed `E8`/`E9` (a `rel16` form) is rejected outright.
func xaXaoAeOp1(b int64, w bool, o16 bool) any {
	iz := func() any { if (alTruthy(o16) && (!alTruthy(w))) { return 2 }; return 4 }()
	if (b < 64) {
		lo := (b & 7)
		if ((b == 6) ||
			(b == 7) ||
			(b == 14) ||
			(b == 22) ||
			(b == 23) ||
			(b == 30) ||
			(b == 31) ||
			(b == 39) ||
			(b == 47) ||
			(b == 55) ||
			(b == 63) ||
			(b == 15)) {
			return nil
		} else if (lo < 4) {
			return []any{true, 0}
		} else if (lo == 4) {
			return []any{nil, 1}
		} else if (lo == 5) {
			return []any{nil, iz}
		} else {
			return nil
		}
	} else if (b < 80) {
		return nil
	} else if (b < 96) {
		return []any{nil, 0}
	} else if (b == 99) {
		return []any{true, 0}
	} else if (b == 104) {
		return []any{nil, iz}
	} else if (b == 105) {
		return []any{true, iz}
	} else if (b == 106) {
		return []any{nil, 1}
	} else if (b == 107) {
		return []any{true, 1}
	} else if ((b >= 108) && (b <= 111)) {
		return []any{nil, 0}
	} else if ((b >= 112) && (b <= 127)) {
		return []any{nil, 1}
	} else if ((b == 128) || (b == 131)) {
		return []any{true, 1}
	} else if (b == 129) {
		return []any{true, iz}
	} else if ((b >= 132) && (b <= 143)) {
		return []any{true, 0}
	} else if ((b >= 144) && (b <= 153)) {
		return []any{nil, 0}
	} else if ((b >= 155) && (b <= 159)) {
		return []any{nil, 0}
	} else if ((b >= 160) && (b <= 163)) {
		return []any{nil, 8}
	} else if ((b >= 164) && (b <= 167)) {
		return []any{nil, 0}
	} else if (b == 168) {
		return []any{nil, 1}
	} else if (b == 169) {
		return []any{nil, iz}
	} else if ((b >= 170) && (b <= 175)) {
		return []any{nil, 0}
	} else if ((b >= 176) && (b <= 183)) {
		return []any{nil, 1}
	} else if ((b >= 184) && (b <= 191)) {
		return []any{nil, func() any { if alTruthy(w) { return 8 }; return iz }()}
	} else if ((b == 192) || (b == 193) || (b == 198)) {
		return []any{true, 1}
	} else if (b == 194) {
		return []any{nil, 2}
	} else if (b == 195) {
		return []any{nil, 0}
	} else if (b == 199) {
		return []any{true, iz}
	} else if (b == 200) {
		return []any{nil, 3}
	} else if ((b == 201) || (b == 203) || (b == 204) || (b == 207)) {
		return []any{nil, 0}
	} else if (b == 202) {
		return []any{nil, 2}
	} else if (b == 205) {
		return []any{nil, 1}
	} else if ((b >= 208) && (b <= 211)) {
		return []any{true, 0}
	} else if (b == 215) {
		return []any{nil, 0}
	} else if ((b >= 216) && (b <= 223)) {
		return []any{true, 0}
	} else if ((b >= 224) && (b <= 231)) {
		return []any{nil, 1}
	} else if ((b == 232) || (b == 233)) {
		if alTruthy(o16) {
			return nil
		} else {
			return []any{nil, 4}
		}
	} else if (b == 235) {
		return []any{nil, 1}
	} else if ((b >= 236) && (b <= 239)) {
		return []any{nil, 0}
	} else if ((b == 241) || (b == 244) || (b == 245)) {
		return []any{nil, 0}
	} else if (b == 246) {
		return []any{true, -1}
	} else if (b == 247) {
		return []any{true, alWrap((0 - iz))}
	} else if ((b >= 248) && (b <= 253)) {
		return []any{nil, 0}
	} else if ((b == 254) || (b == 255)) {
		return []any{true, 0}
	} else {
		return nil
	}
}

// Operand shape of two-byte opcode `0F b` (as xa-xao-ae-op1; 0F 38 / 0F 3A are handled by the caller), or nil for
// an opcode outside the accepted set (system, invalid or unused encodings) or a `66`-prefixed `jcc rel16`.
func xaXaoAeOp2(b int64, o16 bool) any {
	if (alTruthy(o16) && (b >= 128) && (b <= 143)) {
		return nil
	} else if ((b == 5) || (b == 11) || (b == 49) || (b == 162) || (b == 119)) {
		return []any{nil, 0}
	} else if (b == 1) {
		return []any{true, 0}
	} else if (b == 13) {
		return []any{true, 0}
	} else if ((b >= 16) && (b <= 31)) {
		return []any{true, 0}
	} else if ((b >= 40) && (b <= 47)) {
		return []any{true, 0}
	} else if ((b >= 64) && (b <= 79)) {
		return []any{true, 0}
	} else if ((b >= 80) && (b <= 111)) {
		return []any{true, 0}
	} else if ((b >= 112) && (b <= 115)) {
		return []any{true, 1}
	} else if ((b >= 116) && (b <= 118)) {
		return []any{true, 0}
	} else if ((b >= 124) && (b <= 127)) {
		return []any{true, 0}
	} else if ((b >= 128) && (b <= 143)) {
		return []any{nil, 4}
	} else if ((b >= 144) && (b <= 159)) {
		return []any{true, 0}
	} else if ((b == 163) || (b == 165) || (b == 171) || (b == 173) || (b == 174) || (b == 175)) {
		return []any{true, 0}
	} else if ((b == 164) || (b == 172) || (b == 186) || (b == 194) || (b == 196) || (b == 197) || (b == 198)) {
		return []any{true, 1}
	} else if ((b == 176) || (b == 177) || (b == 179) || (b == 182) || (b == 183) || (b == 184)) {
		return []any{true, 0}
	} else if ((b >= 187) && (b <= 193)) {
		return []any{true, 0}
	} else if ((b == 195) || (b == 199)) {
		return []any{true, 0}
	} else if ((b >= 200) && (b <= 207)) {
		return []any{nil, 0}
	} else if ((b >= 208) && (b <= 254)) {
		return []any{true, 0}
	} else {
		return nil
	}
}

// Decoded instruction (see the section comment) from the operand shape `sh` of the opcode whose last byte sits at
// `q - 1` (`op` its class), the instruction starting at `s`; nil when truncated, past 15 bytes, or invalid (`FF /7`,
// `FE /2..7`, `8F /1..7`, `C6`/`C7` with a nonzero reg).
func xaXaoAeFinish(tx string, s int64, q int64, n int64, sh any, op int64) any {
	if (sh == nil) {
		return nil
	} else {
		mr := func() any { if alTruthy(alAt(sh, 0)) { return xaXaoAeModrm(tx, q, n) }; return nil }()
		reg := func() any { if (alTruthy(alAt(sh, 0)) && (q < n)) { return (alShr(alAt(tx, q), 3) & 7) }; return 0 }()
		bad := alOr(
			alAnd(alAt(sh, 0), func() any { return (mr == nil) }),
			func() any {
				return (((op == 255) && (reg == 7)) ||
					((op == 254) && (reg > 1)) ||
					((op == 143) && (reg > 0)) ||
					(((op == 198) || (op == 199)) && (reg > 0)))
			},
		)
		ml := func() any { if (mr == nil) { return 0 }; return alAt(mr, 0) }()
		il0 := alAt(sh, 1)
		il := func() any { if (il0 < 0) { return func() any { if (reg <= 1) { return alWrap((0 - il0)) }; return 0 }() }; return il0 }()
		e := alWrap((q + alWrap((ml + il))))
		if (alTruthy(bad) || (e > n) || (alWrap((e - s)) > 15)) {
			return nil
		} else {
			return []any{
				s,
				alWrap((e - s)),
				func() any { if ((mr == nil) || (alAt(mr, 1) == 0)) { return -1 }; return alWrap((alWrap((q + ml)) - alAt(mr, 1))) }(),
				func() any { if (mr == nil) { return 0 }; return alAt(mr, 1) }(),
				func() any { if (il == 0) { return -1 }; return alWrap((q + ml)) }(),
				il,
				op,
			}
		}
	}
}

// Decoded VEX instruction at `s` whose VEX prefix byte (`C4` or `C5`) sits at `p`, or nil.
func xaXaoAeVex(tx string, s int64, p int64, n int64) any {
	c4 := (alAt(tx, p) == 196)
	mp := func() any {
		if (!alTruthy(c4)) {
			return 1
		} else if (alWrap((p + 1)) < n) {
			return (alAt(tx, alWrap((p + 1))) & 31)
		} else {
			return -1
		}
	}()
	o := alWrap((p + func() any { if alTruthy(c4) { return 3 }; return 2 }()))
	if ((mp < 1) || (mp > 3) || (o >= n)) {
		return nil
	} else {
		b := alAt(tx, o)
		nomr := ((mp == 1) && (b == 119))
		imm := ((mp == 3) ||
			((mp == 1) &&
				(((b >= 112) && (b <= 115)) || (b == 194) || (b == 196) || (b == 197) || (b == 198))))
		return xaXaoAeFinish(
			tx,
			s,
			alWrap((o + 1)),
			n,
			[]any{(!alTruthy(nomr)), func() any { if alTruthy(imm) { return 1 }; return 0 }()},
			alWrap((512 + b)),
		)
	}
}

// Decoded EVEX (AVX-512) instruction at `s` whose `62` prefix byte sits at `p`: three payload bytes, an opcode in map
// 1, 2 or 3 (`0F`, `0F38`, `0F3A`), a ModRM operand (a compressed `disp8*N` is still one byte), and an `imm8` for map 3
// and the immediate forms of map 1 (map 2 has none); nil otherwise, so the unused `MAP5`/`MAP6` fail closed.
func xaXaoAeEvex(tx string, s int64, p int64, n int64) any {
	if (alWrap((p + 4)) >= n) {
		return nil
	} else {
		p0 := alAt(tx, alWrap((p + 1)))
		p1 := alAt(tx, alWrap((p + 2)))
		mp := (p0 & 7)
		b := alAt(tx, alWrap((p + 4)))
		imm := ((mp == 3) ||
			((mp == 1) &&
				(((b >= 112) && (b <= 115)) || (b == 194) || (b == 196) || (b == 197) || (b == 198))))
		if ((!((p0 & 12) == 0)) || ((p1 & 4) == 0) || (!((mp == 1) || (mp == 2) || (mp == 3)))) {
			return nil
		} else {
			return xaXaoAeFinish(
				tx,
				s,
				alWrap((p + 5)),
				n,
				[]any{true, func() any { if alTruthy(imm) { return 1 }; return 0 }()},
				alWrap((1280 + b)),
			)
		}
	}
}

// Decoded instruction at offset `s` of text `t` (length `n`), or nil for an unknown, invalid or truncated encoding.
func xaXaoAeDecode(tx string, s int64, n int64) any {
	return xaXaoAeDecodePfx(tx, s, s, n, nil, nil, 0)
}

// Prefix scan of xa-xao-ae-decode at `p` (`o16` operand-size prefix seen, `rex` the REX byte or nil, `k` prefixes).
func xaXaoAeDecodePfx(tx string, s int64, p int64, n int64, o16 bool, rex any, k int64) any {
	if ((p >= n) || (k > 14)) {
		return nil
	} else {
		b := alAt(tx, p)
		if ((rex == nil) && alTruthy(xaXaoAeLegacyPfxP(b))) {
			return xaXaoAeDecodePfx(
				tx,
				s,
				alWrap((p + 1)),
				n,
				alOr(o16, func() any { return (b == 102) }),
				nil,
				alWrap((k + 1)),
			)
		} else if ((rex == nil) && (b >= 64) && (b <= 79)) {
			return xaXaoAeDecodePfx(tx, s, alWrap((p + 1)), n, o16, b, alWrap((k + 1)))
		} else if ((b == 196) || (b == 197)) {
			if ((!(rex == nil)) || (k > 0)) {
				return nil
			} else {
				return xaXaoAeVex(tx, s, p, n)
			}
		} else if (b == 98) {
			if ((!(rex == nil)) || (k > 0)) {
				return nil
			} else {
				return xaXaoAeEvex(tx, s, p, n)
			}
		} else if (b == 15) {
			return xaXaoAeDecode0f(tx, s, alWrap((p + 1)), n, o16)
		} else {
			return xaXaoAeFinish(
				tx,
				s,
				alWrap((p + 1)),
				n,
				xaXaoAeOp1(b, ((!(rex == nil)) && ((rex & 8) == 8)), o16),
				b,
			)
		}
	}
}

// Two- and three-byte (`0F 38`, `0F 3A`) opcodes whose `0F` escape ends at `p` (`o16`: a `66` prefix was seen).
func xaXaoAeDecode0f(tx string, s int64, p int64, n int64, o16 bool) any {
	if (p >= n) {
		return nil
	} else {
		b := alAt(tx, p)
		if (b == 56) {
			if (alWrap((p + 1)) >= n) {
				return nil
			} else {
				return xaXaoAeFinish(
					tx,
					s,
					alWrap((p + 2)),
					n,
					[]any{true, 0},
					alWrap((768 + alAt(tx, alWrap((p + 1))))),
				)
			}
		} else if (b == 58) {
			if (alWrap((p + 1)) >= n) {
				return nil
			} else {
				return xaXaoAeFinish(
					tx,
					s,
					alWrap((p + 2)),
					n,
					[]any{true, 1},
					alWrap((1024 + alAt(tx, alWrap((p + 1))))),
				)
			}
		} else {
			return xaXaoAeFinish(tx, s, alWrap((p + 1)), n, xaXaoAeOp2(b, o16), alWrap((256 + b)))
		}
	}
}

// Linear decode of `t` from offset `s` to exactly `n`: `(vec insts nil)` with the instructions in order (a vector), or
// `(vec nil off)` with the offset of the first byte no valid instruction covers.
func xaXaoAeDecodeAll(tx string, s int64, n int64, acc []any) []any {
	if (s >= n) {
		return []any{alApply(vec, reverse(acc)), nil}
	} else {
		ins := xaXaoAeDecode(tx, s, n)
		if (ins == nil) {
			return []any{nil, s}
		} else {
			return xaXaoAeDecodeAll(tx, alWrap((s + alAt(ins, 1))), n, alCons(ins, acc))
		}
	}
}

// Index of the decoded instruction (of `iv`, sorted by start) containing byte offset `off`, else -1.
func xaXaoAeFind(iv []any, off int64, lo int64, hi int64) int64 {
	if (lo > hi) {
		return -1
	} else {
		mid := alWrap(alDiv(alWrap((lo + hi)), 2))
		ins := alAt(iv, mid)
		s := alAt(ins, 0)
		if (off < s) {
			return xaXaoAeFind(iv, off, lo, alWrap((mid - 1)))
		} else if (off >= alWrap((s + alAt(ins, 1)))) {
			return xaXaoAeFind(iv, off, alWrap((mid + 1)), hi)
		} else {
			return mid
		}
	}
}

// True when `off` is the start of a decoded instruction of `iv`.
func xaXaoAeBoundaryP(iv []any, off int64) bool {
	k := xaXaoAeFind(iv, off, 0, alWrap((alLen(iv) - 1)))
	return ((k >= 0) && (alAt(alAt(iv, k), 0) == off))
}

// True when the 4-byte field at `off` is exactly the displacement or the 32-bit immediate of one decoded instruction.
func xaXaoAeFieldOkP(iv []any, off int64) bool {
	k := xaXaoAeFind(iv, off, 0, alWrap((alLen(iv) - 1)))
	return ((k >= 0) &&
		alTruthy(func() any {
			ins := alAt(iv, k)
			return (((alAt(ins, 2) == off) && (alAt(ins, 3) == 4)) ||
				((alAt(ins, 4) == off) && (alAt(ins, 5) == 4)))
		}()))
}

// True when the field at `off` is the `rel32` of a 5-byte unprefixed `E8` / `E9` that starts at `off - 1`.
func xaXaoAeDirectP(iv []any, off int64) bool {
	k := xaXaoAeFind(iv, off, 0, alWrap((alLen(iv) - 1)))
	return ((k >= 0) &&
		alTruthy(func() any {
			ins := alAt(iv, k)
			return ((alAt(ins, 0) == alWrap((off - 1))) &&
				(alAt(ins, 1) == 5) &&
				((alAt(ins, 6) == 232) || (alAt(ins, 6) == 233)))
		}()))
}

// Index of `sym` in the packed external symbol table `bin` (`[u32 slen, bytes]*`) from position `pos`, else -1.
func xaXaoAeSymIdx(bin string, pos int64, n int64, k int64, sym string) int64 {
	if (pos >= n) {
		return -1
	} else {
		s, npos := xalReadStrAt(bin, pos)
		if alEqual(s, sym) {
			return k
		} else {
			return xaXaoAeSymIdx(bin, npos, n, alWrap((k + 1)), sym)
		}
	}
}

// Offsets (raw packed offset words) of the `[u32 off, u32 target]` relocations of `rbin` (from `pos`) whose target
// code is the external symbol index `k`.
func xaXaoAeRelsTo(rbin string, pos int64, k int64, acc []any) []any {
	if (alWrap((pos + 8)) > alLen(rbin)) {
		return reverse(acc)
	} else {
		return xaXaoAeRelsTo(
			rbin,
			alWrap((pos + 8)),
			k,
			func() any { if (bytesU32At(rbin, alWrap((pos + 4))) == k) { return alCons(bytesU32At(rbin, pos), acc) }; return acc }(),
		)
	}
}

// Every relocation field offset of the packed text relocation table `rbin` (x86-64: raw offsets).
func xaXaoAeAllOffs(rbin string, pos int64, acc []any) []any {
	if (alWrap((pos + 8)) > alLen(rbin)) {
		return reverse(acc)
	} else {
		return xaXaoAeAllOffs(rbin, alWrap((pos + 8)), alCons(bytesU32At(rbin, pos), acc))
	}
}

// Local `.text` targets (`bit31` set, section 0) of the relocations of `rbin` (text or cdata), as offsets.
func xaXaoAeLocalTextTgts(rbin string, pos int64, acc []any) []any {
	if (alWrap((pos + 8)) > alLen(rbin)) {
		return acc
	} else {
		tc := bytesU32At(rbin, alWrap((pos + 4)))
		return xaXaoAeLocalTextTgts(
			rbin,
			alWrap((pos + 8)),
			func() any { if (((alShr(tc, 31) & 1) == 1) && ((alShr(tc, 29) & 3) == 0)) { return alCons((tc & 536870911), acc) }; return acc }(),
		)
	}
}

// Offsets of the global definitions of the packed table `bin` (`[u32 off, u32 slen, sym]*`), returning `(vec ok offs)`
// and failing closed (`ok = nil`) on truncated headers or overflowing `slen` instead of silently dropping entries.
func xaXaoAeDefOffs(bin string, pos int64, acc []any) []any {
	n := alLen(bin)
	if (pos == n) {
		return []any{true, acc}
	} else if (alWrap((pos + 8)) > n) {
		return []any{nil, nil}
	} else {
		slen := bytesU32At(bin, alWrap((pos + 4)))
		if ((slen < 0) || (slen > alWrap((n - alWrap((pos + 8)))))) {
			return []any{nil, nil}
		} else {
			return xaXaoAeDefOffs(bin, alWrap((alWrap((pos + 8)) + slen)), alCons(bytesU32At(bin, pos), acc))
		}
	}
}

// First offset of `offs` that is not a decoded instruction boundary of `iv`, else -1.
func xaXaoAeOffNotBoundary(iv []any, offs []any) int64 {
	if (offs == nil) {
		return -1
	} else if alTruthy(xaXaoAeBoundaryP(iv, alHead(offs))) {
		return xaXaoAeOffNotBoundary(iv, alTail(offs))
	} else {
		return alHead(offs)
	}
}

// First relocation field offset of `offs` not lying on a decoded displacement or 32-bit immediate, else -1.
func xaXaoAeFieldBad(iv []any, offs []any) int64 {
	if (offs == nil) {
		return -1
	} else if alTruthy(xaXaoAeFieldOkP(iv, alHead(offs))) {
		return xaXaoAeFieldBad(iv, alTail(offs))
	} else {
		return alHead(offs)
	}
}

// Diagnostic (or nil) of the x86-64 text layout of object `obj` (steps 1 to 3 of Section 7.4): one uninterrupted
// linear decode of `[0, |text|)`, every text definition and local text target on a decoded boundary, and every
// `text-rel32` field wholly inside one instruction's displacement or immediate. Also returns the decode: `(vec err iv)`.
func xaXaoAeX64Layout(obj []any) []any {
	tx := alAt(obj, 3)
	d := xaXaoAeDecodeAll(tx, 0, alLen(tx), nil)
	oid := alStr(alAt(obj, 0))
	if (alAt(d, 0) == nil) {
		return []any{
			alCat("Link error: ", alCat(oid, alCat(": .text does not decode as one linear instruction chain at offset ", alStr(alAt(d, 1))))),
			nil,
		}
	} else {
		iv := alAt(d, 0)
		dr := xaXaoAeDefOffs(
			alAt(obj, 7),
			0,
			xaXaoAeLocalTextTgts(alAt(obj, 11), 0, xaXaoAeLocalTextTgts(alAt(obj, 12), 0, nil)),
		)
		defsOk := alAt(dr, 0)
		nb := func() any { if alTruthy(defsOk) { return xaXaoAeOffNotBoundary(iv, alAt(dr, 1)) }; return -1 }()
		fb := func() any { if (alTruthy(defsOk) && (nb < 0)) { return xaXaoAeFieldBad(iv, xaXaoAeAllOffs(alAt(obj, 11), 0, nil)) }; return -1 }()
		if (!alTruthy(defsOk)) {
			return []any{alCat("Link error: ", alCat(oid, ": malformed or truncated text_defs table")), iv}
		} else if (nb >= 0) {
			return []any{
				alCat("Link error: ", alCat(oid, alCat(": text definition at ", alCat(alStr(nb), " is not on a decoded instruction boundary")))),
				iv,
			}
		} else if (fb >= 0) {
			return []any{
				alCat("Link error: ", alCat(oid, alCat(": text relocation at ", alCat(alStr(fb), " splits a decoded instruction")))),
				iv,
			}
		} else {
			return []any{nil, iv}
		}
	}
}

// Diagnostic (or nil) for the relocation fields `offs` of `obj` against a worker alias on x86-64 (step 4).
func xaXaoAeX64Direct(iv []any, offs []any, oid string, sym string) any {
	if (offs == nil) {
		return nil
	} else if alTruthy(xaXaoAeDirectP(iv, alHead(offs))) {
		return xaXaoAeX64Direct(iv, alTail(offs), oid, sym)
	} else {
		return alCat("Link error: relocation against guard-eliding worker alias ", alCat(sym, alCat(" in ", alCat(oid, alCat(" at ", alCat(alStr(alHead(offs)), " is not the rel32 of a direct call or jump"))))))
	}
}

// Diagnostic (or nil) for the packed AArch64 relocations `raws` of `obj` against a worker alias: kind `CALL26` (0) on
// a `bl` word or `JUMP26` (1) on a `b` word, 4-aligned and inside `.text`; `ADR21`, `ABS64` and mismatches fail.
func xaXaoAeA64Direct(tx string, raws []any, oid string, sym string) any {
	if (raws == nil) {
		return nil
	} else {
		raw := alHead(raws)
		kind := alShr(raw, 29)
		off := (raw & 536870911)
		w := func() any { if (((off & 3) == 0) && (alWrap((off + 4)) <= alLen(tx))) { return bytesU32At(tx, off) }; return -1 }()
		top := func() any { if (w < 0) { return -1 }; return (w & 4227858432) }()
		ok := (((kind == 0) && (top == 2483027968)) || ((kind == 1) && (top == 335544320)))
		if alTruthy(ok) {
			return xaXaoAeA64Direct(tx, alTail(raws), oid, sym)
		} else {
			return alCat("Link error: AArch64 relocation against guard-eliding worker alias ", alCat(sym, alCat(" in ", alCat(oid, " is not a CALL26 bl or JUMP26 b"))))
		}
	}
}

// Emitter descriptor (`abi-desc`) the provider object `prov` carries for worker alias `sym`, or nil. The object
// format has no descriptor slot before W13-Z (B's `xa-air-dual-abi-desc` emits none), so every lookup fails closed.
func xaXaoAeProviderDesc(prov []any, sym string) any {
	return nil
}

// Cached x86-64 layout lookup for object `obj` (index `oi`), decoding `.text` at most once per object index.
func xaXaoAeX64LayoutCached(oi int64, obj []any, lcache map[int64][]any) ([]any, map[int64][]any) {
	if alHas(lcache, oi) {
		return lcache[oi], lcache
	} else {
		lay := xaXaoAeX64Layout(obj)
		return lay, alPut(lcache, oi, lay)
	}
}

// Memoized diagnostic (or nil) plus updated layout cache for relocations against worker alias `sym` in `obj` (`oi`).
func xaXaoAeRelDiagCached(sym string, oi int64, obj []any, ctx []any, lcache map[int64][]any) (any, map[int64][]any) {
	k := xaXaoAeSymIdx(alAt(obj, 13), 0, alLen(alAt(obj, 13)), 0, sym)
	trels := func() any { if (k < 0) { return nil }; return xaXaoAeRelsTo(alAt(obj, 11), 0, k, nil) }()
	crels := func() any { if (k < 0) { return nil }; return xaXaoAeRelsTo(alAt(obj, 12), 0, k, nil) }()
	owner := alGet(alAt(ctx, 2), sym)
	oid := alStr(alAt(obj, 0))
	isA64 := alAt(ctx, 1)
	if pairp(crels) {
		return alCat("Link error: data relocation against guard-eliding worker alias ", alCat(sym, alCat(" in ", oid))), lcache
	} else if (owner == nil) {
		return alCat("Link error: guard-eliding worker alias ", alCat(sym, " has no defining object")), lcache
	} else if (owner == oi) {
		return alCat("Link error: object ", alCat(oid, alCat(" references its own worker alias ", sym))), lcache
	} else if alTruthy(isA64) {
		derr := xaXaoAeA64Direct(alAt(obj, 3), trels, oid, sym)
		if alTruthy(derr) {
			return derr, lcache
		} else {
			return xaXaoAeProviderDiagCached(sym, owner, ctx, lcache)
		}
	} else {
		lay, lc1 := xaXaoAeX64LayoutCached(oi, obj, lcache)
		derr := alOr(alAt(lay, 0), func() any { return xaXaoAeX64Direct(alAt(lay, 1), trels, oid, sym) })
		if alTruthy(derr) {
			return derr, lc1
		} else {
			return xaXaoAeProviderDiagCached(sym, owner, ctx, lc1)
		}
	}
}

// Memoized diagnostic (or nil) plus updated layout cache for the provider object `owner` of worker alias `sym`.
func xaXaoAeProviderDiagCached(sym string, owner int64, ctx []any, lcache map[int64][]any) (any, map[int64][]any) {
	prov := xaXaoAeObjAt(alAt(ctx, 0), owner)
	if (prov == nil) {
		return alCat("Link error: provider of guard-eliding worker alias ", alCat(sym, " is not linked")), lcache
	} else if (!(alTruthy(alAt(ctx, 1)))) {
		lay, lc1 := xaXaoAeX64LayoutCached(owner, prov, lcache)
		if stringp(alAt(lay, 0)) {
			return alAt(lay, 0), lc1
		} else if (xaXaoAeProviderDesc(prov, sym) == nil) {
			return alCat("Link error: stale abi-entry for ", alCat(sym, alCat("; rebuild ", alCat(alStr(alAt(prov, 0)), " importers (provider has no abi-desc)")))), lc1
		} else {
			return nil, lc1
		}
	} else if (xaXaoAeProviderDesc(prov, sym) == nil) {
		return alCat("Link error: stale abi-entry for ", alCat(sym, alCat("; rebuild ", alCat(alStr(alAt(prov, 0)), " importers (provider has no abi-desc)")))), lcache
	} else {
		return nil, lcache
	}
}

// Linked object with index `oi` among `iobjs`, else nil.
func xaXaoAeObjAt(iobjs []XalIdxobjpair, oi int64) any {
	if (iobjs == nil) {
		return nil
	} else if (alHead(alHead(iobjs)) == oi) {
		return alTail(alHead(iobjs))
	} else {
		return xaXaoAeObjAt(alTail(iobjs), oi)
	}
}

// True when every `M` line of the XIF1 interface `text` from position `pos` that holds an `abi-entry` form (head in
// any case, any spacing) is exactly one well-formed current record (xa-xao-abi-entry-form-ok-p); other lines are left
// to the interface parser.
func xaXaoAbiEntryCheckAt(text string, pos int64) bool {
	if (pos >= alLen(text)) {
		return true
	} else {
		le0 := stringFind(text, "\n", pos)
		le := func() any { if (le0 < 0) { return alLen(text) }; return le0 }()
		return (alTruthy(xaXaoAeLineOkP(text, pos, le)) &&
			alTruthy(xaXaoAbiEntryCheckAt(text, alWrap((le + 1)))))
	}
}

// True unless line `[s, e)` of an interface is an `M` line naming an `abi-entry` that is not one valid record.
func xaXaoAeLineOkP(text string, s int64, e int64) bool {
	mP := alAnd((alWrap((e - s)) > 2), func() any { return stringEqAt(text, s, "M ") })
	body := func() any { if alTruthy(mP) { return xalXifUnescLine(text, alWrap((s + 2)), e) }; return nil }()
	r := func() any { if stringp(body) { return tryParseLisp(body) }; return nil }()
	fs := func() any { if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) { return alAt(r, 1) }; return nil }()
	if (!alTruthy(xaXaoAeAnyEntryP(fs))) {
		return true
	} else if pairp(alTail(fs)) {
		return nil
	} else {
		return xaXaoAbiEntryFormOkP(alHead(fs))
	}
}

// True when a form of `fs` is a list whose head symbol is `abi-entry` in any case.
func xaXaoAeAnyEntryP(fs any) bool {
	if (!pairp(fs)) {
		return nil
	} else if (pairp(alHead(fs)) &&
		symbolp(alHead(alHead(fs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(fs)))), "abi-entry")) {
		return true
	} else {
		return xaXaoAeAnyEntryP(alTail(fs))
	}
}

// Field `(k ...)` (head compared in lower case) of the record field list `fs`, else nil.
func xaXaoAeField(fs any, k string) any {
	if (!pairp(fs)) {
		return nil
	} else if (pairp(alHead(fs)) &&
		symbolp(alHead(alHead(fs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(fs)))), k)) {
		return alHead(fs)
	} else {
		return xaXaoAeField(alTail(fs), k)
	}
}

// True when every field of `fs` is a proper list with one of the nine record heads and no head repeats.
func xaXaoAeFieldsOkP(fs any, seen any) bool {
	if (fs == nil) {
		return (alLen(seen) == 9)
	} else if (!(pairp(fs) &&
		pairp(alHead(fs)) &&
		alTruthy(xalXifProperListP(alHead(fs))) &&
		symbolp(alHead(alHead(fs))))) {
		return nil
	} else {
		h := stringDowncase(alStr(alHead(alHead(fs))))
		return ((!(alHas(seen, h))) &&
			(alEqual(h, "abi") ||
				alEqual(h, "provider") ||
				alEqual(h, "target") ||
				alEqual(h, "opts") ||
				alEqual(h, "obj") ||
				alEqual(h, "worker-kind") ||
				alEqual(h, "params") ||
				alEqual(h, "rets") ||
				alEqual(h, "dropped-guards")) &&
			alTruthy(xaXaoAeFieldsOkP(alTail(fs), alPut(seen, h, true))))
	}
}

// True when field `f` is `(k "<non-empty string>")`.
func xaXaoAeStr1P(f any) bool {
	return (pairp(f) &&
		pairp(alTail(f)) &&
		(alTail(alTail(f)) == nil) &&
		stringp(nth(1, f)) &&
		(alLen(nth(1, f)) > 0))
}

// True when every element of `xs` is a rep symbol `val`, `i64` or `f64`.
func xaXaoAeRepsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!(pairp(xs) && symbolp(alHead(xs)))) {
		return nil
	} else if alTruthy(func() any {
		r := alStr(alHead(xs))
		return (alEqual(r, "val") || alEqual(r, "i64") || alEqual(r, "f64"))
	}()) {
		return xaXaoAeRepsP(alTail(xs))
	} else {
		return nil
	}
}

// True when every element of `xs` is a dropped guard `(I FACT)` with a fixnum `I >= 0`.
func xaXaoAeGuardsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!(pairp(xs) &&
		pairp(alHead(xs)) &&
		pairp(alTail(alHead(xs))) &&
		(alTail(alTail(alHead(xs))) == nil))) {
		return nil
	} else if (numberp(alHead(alHead(xs))) && (!f64p(alHead(alHead(xs)))) && (alHead(alHead(xs)) >= 0)) {
		return xaXaoAeGuardsP(alTail(xs))
	} else {
		return nil
	}
}

// True when `s` is 64 lowercase hex digits.
func xaXaoAeHex64P(s any) bool {
	return (stringp(s) && (alLen(s) == 64) && alTruthy(xaXaoAeHexFromP(s, 0)))
}

// True when bytes `i..` of `s` are lowercase hex digits.
func xaXaoAeHexFromP(s string, i int64) bool {
	if (i >= alLen(s)) {
		return true
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102)))
	}()) {
		return xaXaoAeHexFromP(s, alWrap((i + 1)))
	} else {
		return nil
	}
}

// Lowercase hex text of bytes `[i, n)` of the byte string `b`.
func xaXaoAeHex(b string, i int64, n int64, acc []any) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		return xaXaoAeHex(
			b,
			alWrap((i + 1)),
			n,
			alCons(alSub("0123456789abcdef", (alAt(b, i) & 15), alWrap(((alAt(b, i) & 15) + 1))), alCons(alSub("0123456789abcdef", alShr(alAt(b, i), 4), alWrap((alShr(alAt(b, i), 4) + 1))), acc)),
		)
	}
}

// Record fields `fs` without the `obj` field, in order.
func xaXaoAeNoObj(fs any, acc []any) []any {
	if (fs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(fs)) && alEqual(stringDowncase(alStr(alHead(alHead(fs)))), "obj")) {
		return xaXaoAeNoObj(alTail(fs), acc)
	} else {
		return xaXaoAeNoObj(alTail(fs), alCons(alHead(fs), acc))
	}
}

// Alias `__air_w_<h16>_<name>` recomputed from record `f` with the builtin `sha256` over the same canonical text the
// compiler hashes (xa-xif-abi-entry-h16: the record without its worker symbol and `obj`, provider identity included).
func xaXaoAeAlias(f any) string {
	d := sha256(formatSexp(alCons(alSym("abi-entry"), alCons(nth(1, f), xaXaoAeNoObj(alTail(alTail(alTail(f))), nil)))))
	return alCat("__air_w_", alCat(xaXaoAeHex(d, 0, 8, nil), alCat("_", nth(1, f))))
}

// Count `(ngpr . nfp)` representations in rep list `rs`.
// local
func xaXaoAeCntReps(rs any, ng int64, nf int64) XalIntpair {
	if (rs == nil) {
		return alCons(ng, nf)
	} else if alEqual(alStr(alHead(rs)), "f64") {
		return xaXaoAeCntReps(alTail(rs), ng, alWrap((nf + 1)))
	} else {
		return xaXaoAeCntReps(alTail(rs), alWrap((ng + 1)), nf)
	}
}

// True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
// local
func xaXaoAeWorkerKindOkP(k string, tgt string, ps any, rs any) bool {
	nrs := alLen(rs)
	nps := alLen(ps)
	rc := xaXaoAeCntReps(rs, 0, 0)
	ng := alHead(rc)
	nf := alTail(rc)
	win64 := ((stringFind(tgt, "windows", 0) >= 0) || alEqual(tgt, "win64"))
	x64 := alOr(
		win64,
		func() any {
			return ((stringFind(tgt, "x86_64", 0) >= 0) || (stringFind(tgt, "x86-64", 0) >= 0))
		},
	)
	mvOk := ((nrs >= 2) &&
		(nrs <= 8) &&
		((!alTruthy(x64)) || (ng <= 4)) &&
		((!alTruthy(win64)) || (nf <= 6)))
	v2Ok := ((!alTruthy(win64)) && (nps <= 32) && (alTail(xaXaoAeCntReps(ps, 0, 0)) > 0))
	if (alEqual(k, "raw-f64") || alEqual(k, "raw-f64+unchecked")) {
		return ((nrs == 1) && ((alTail(xaXaoAeCntReps(ps, 0, 0)) > 0) || (nf > 0)))
	} else if alEqual(k, "unchecked") {
		return (nrs == 1)
	} else if (alEqual(k, "raw-f64-v2") || alEqual(k, "raw-f64-v2+unchecked")) {
		return ((nrs == 1) && alTruthy(v2Ok))
	} else if (alEqual(k, "raw-mv") || alEqual(k, "raw-mv+unchecked")) {
		return mvOk
	} else if (alEqual(k, "raw-f64-v2+raw-mv") || alEqual(k, "raw-f64-v2+raw-mv+unchecked")) {
		return (alTruthy(mvOk) && alTruthy(v2Ok))
	} else {
		return nil
	}
}

// True for a well-formed current `(abi-entry "<name>" "<worker-sym>" FIELD ...)` record: the full schema (each of the
// nine fields exactly once, ABI 1, non-empty provider, target and opts, a 64-hex `obj`, a known worker kind matching
// its target and rep lists, dropped guards) and a worker symbol equal to the recomputed alias.
func xaXaoAbiEntryFormOkP(f any) bool {
	return (pairp(f) &&
		alTruthy(xalXifProperListP(f)) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		stringp(nth(1, f)) &&
		stringp(nth(2, f)) &&
		(alLen(nth(1, f)) > 0) &&
		alTruthy(func() any {
			fs := alTail(alTail(alTail(f)))
			ab := xaXaoAeField(fs, "abi")
			ob := xaXaoAeField(fs, "obj")
			tg := xaXaoAeField(fs, "target")
			wk := xaXaoAeField(fs, "worker-kind")
			pf := xaXaoAeField(fs, "params")
			rf := xaXaoAeField(fs, "rets")
			ps := func() any { if pairp(pf) { return alTail(pf) }; return nil }()
			rs := func() any { if pairp(rf) { return alTail(rf) }; return nil }()
			k := func() any { if (pairp(wk) && pairp(alTail(wk)) && symbolp(nth(1, wk))) { return alStr(nth(1, wk)) }; return "" }()
			return alAnd(
				xaXaoAeFieldsOkP(fs, map[any]any{}),
				func() any {
					return alAnd(
						pairp(ab),
						func() any {
							return alAnd(
								pairp(alTail(ab)),
								func() any {
									return alAnd(
										alEqual(nth(1, ab), 1),
										func() any {
											return alAnd(
												(alTail(alTail(ab)) == nil),
												func() any {
													return alAnd(
														xaXaoAeStr1P(xaXaoAeField(fs, "provider")),
														func() any {
															return alAnd(
																xaXaoAeStr1P(tg),
																func() any {
																	return alAnd(
																		xaXaoAeStr1P(xaXaoAeField(fs, "opts")),
																		func() any {
																			return alAnd(
																				xaXaoAeStr1P(ob),
																				func() any {
																					return alAnd(
																						xaXaoAeHex64P(nth(1, ob)),
																						func() any {
																							return alAnd(
																								xaXaoAeRepsP(ps),
																								func() any {
																									return alAnd(
																										xaXaoAeRepsP(rs),
																										func() any {
																											return alAnd(
																												(alTail(alTail(wk)) == nil),
																												func() any {
																													return alAnd(
																														xaXaoAeWorkerKindOkP(k, nth(1, tg), ps, rs),
																														func() any {
																															return alAnd(
																																xaXaoAeGuardsP(alTail(xaXaoAeField(fs, "dropped-guards"))),
																																func() any {
																																	return alEqual(nth(2, f), xaXaoAeAlias(f))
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
		}()))
}

// Vet the `abi-entry` records of one XIF1 interface text before it is parsed.
func xaXaoAbiEntryCheck(text string) bool {
	return xaXaoAbiEntryCheckAt(text, 0)
}

// `(vec owners err)` after recording every `__air_w_*` definition of the packed `[u32 off, u32 slen, sym]*` table
// `bin` of object `oi` in `owners`; `err` names any duplicate definition (same or foreign object), else nil.
func xaXaoAbiEntryOwnersBin(bin string, pos int64, n int64, oi int64, owners XalIntmap) []any {
	if (pos >= n) {
		return []any{owners, nil}
	} else {
		slen := xalReadU32At(bin, alWrap((pos + 4)))
		s0 := alWrap((pos + 8))
		sym := xalReadSliceAt(bin, s0, slen, "def sym")
		wP := stringEqAt(sym, 0, "__air_w_")
		prev := func() any { if alTruthy(wP) { return alGet(owners, sym) }; return nil }()
		if (!alTruthy(wP)) {
			return xaXaoAbiEntryOwnersBin(bin, alWrap((s0 + slen)), n, oi, owners)
		} else if (!(prev == nil)) {
			return []any{
				owners,
				alCat("Link error: guard-eliding worker alias ", sym, " is defined twice or by a foreign object"),
			}
		} else {
			return xaXaoAbiEntryOwnersBin(bin, alWrap((s0 + slen)), n, oi, alPut(owners, sym, oi))
		}
	}
}

// `(vec owners err)` over the global text and deferred closure definition tables of every non-runtime object of
// `iobjs`, pinning each worker alias to its one defining object (including objects lacking a local prefix).
func xaXaoAbiEntryOwners(iobjs []XalIdxobjpair, owners XalIntmap) []any {
	if (iobjs == nil) {
		return []any{owners, nil}
	} else {
		oi := alHead(alHead(iobjs))
		obj := alTail(alHead(iobjs))
		if alTruthy(alAt(obj, 2)) {
			return xaXaoAbiEntryOwners(alTail(iobjs), owners)
		} else {
			r1 := xaXaoAbiEntryOwnersBin(alAt(obj, 7), 0, alLen(alAt(obj, 7)), oi, owners)
			r2 := func() any { if alTruthy(alAt(r1, 1)) { return r1 }; return xaXaoAbiEntryOwnersBin(alAt(obj, 15), 0, alLen(alAt(obj, 15)), oi, alAt(r1, 0)) }()
			if alTruthy(alAt(r2, 1)) {
				return r2
			} else {
				return xaXaoAbiEntryOwners(alTail(iobjs), alAt(r2, 0))
			}
		}
	}
}

// First diagnostic (plus updated layout cache) for a relocation of object `obj` (`oi`) against a worker alias.
func xaXaoAbiEntryObjRels(rbin string, pos int64, n int64, oi int64, obj []any, ctx []any, lcache map[int64][]any) (any, map[int64][]any) {
	if (pos >= n) {
		return nil, lcache
	} else {
		sym, npos := xalReadStrAt(rbin, pos)
		if alTruthy(stringEqAt(sym, 0, "__air_w_")) {
			err, lc1 := xaXaoAeRelDiagCached(sym, oi, obj, ctx, lcache)
			if alTruthy(err) {
				return err, lc1
			} else {
				return xaXaoAbiEntryObjRels(rbin, npos, n, oi, obj, ctx, lc1)
			}
		} else {
			return xaXaoAbiEntryObjRels(rbin, npos, n, oi, obj, ctx, lcache)
		}
	}
}

// First relocation diagnostic over the final packed relocation tables of the objects `xs` (fresh or decoded), or nil.
func xaXaoAbiEntryRelsLoop(xs []XalIdxobjpair, ctx []any, lcache map[int64][]any) any {
	if (xs == nil) {
		return nil
	} else {
		oi := alHead(alHead(xs))
		obj := alTail(alHead(xs))
		err, lc1 := xaXaoAbiEntryObjRels(alAt(obj, 13), 0, alLen(alAt(obj, 13)), oi, obj, ctx, lcache)
		if alTruthy(err) {
			return err
		} else {
			return xaXaoAbiEntryRelsLoop(alTail(xs), ctx, lc1)
		}
	}
}

// Full `abi-entry` link check over every linked object `iobjs` for the target `is-a64`: pin each worker alias to one
// defining object, then check every relocation against one; returns the first diagnostic or nil.
func xaXaoAbiEntryVerifyLinks(iobjs []XalIdxobjpair, isA64 bool) any {
	ow := xaXaoAbiEntryOwners(iobjs, map[any]any{})
	if alTruthy(alAt(ow, 1)) {
		return alAt(ow, 1)
	} else {
		return xaXaoAbiEntryRelsLoop(iobjs, []any{iobjs, isA64, alAt(ow, 0)}, map[any]any{})
	}
}

