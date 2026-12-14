// [Alien pure view (go) | 33 fns, 0 structs | 1 effectful]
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// The 32-bit word at offset `i` of `s`.
func xaDwaWord(s any, i any) any {
	return (alAt(s, i) | (alWrap(alShl(alAt(s, alWrap((i + 1))), 8)) | (alWrap(alShl(alAt(s, alWrap((i + 2))), 16)) | alWrap(alShl(alAt(s, alWrap((i + 3))), 24)))))
}

// Sign-extend the low `n` bits of `v`.
func xaDwaSext(v any, n any) any {
	m := alWrap(alShl(1, alWrap((n - 1))))
	if ((v & m) == 0) {
		return v
	} else {
		return alWrap((v - alWrap(alShl(m, 1))))
	}
}

// Branch record of kind `k` whose `n`-bit word offset field starts at bit `lo` of `w`.
func xaDwaBranch(w any, k any, lo any, n any) any {
	return xaDwcPk(
		4,
		k,
		alWrap((alWrap((4 * xaDwaSext((alShr(w, lo) & alWrap((alWrap(alShl(1, n)) - 1))), n))) - 4)),
	)
}

// Amount of an `add`/`sub` (immediate) word: imm12, shifted left 12 when bit 22 is set.
func xaDwaAddsubImm(w any) any {
	imm := (alShr(w, 10) & 4095)
	if ((w & 4194304) == 0) {
		return imm
	} else {
		return alWrap(alShl(imm, 12))
	}
}

// Classify a branch, exception or system word, or nil when it is none of them.
func xaDwaClsBranch(w any) any {
	if ((w & 4227858432) == 335544320) {
		return xaDwaBranch(w, 9, 0, 26)
	} else if ((w & 4227858432) == 2483027968) {
		return xaDwaBranch(w, 18, 0, 26)
	} else if ((w & 4278190096) == 1409286144) {
		return xaDwaBranch(w, 10, 5, 19)
	} else if ((w & 2113929216) == 872415232) {
		return xaDwaBranch(w, 10, 5, 19)
	} else if ((w & 2113929216) == 905969664) {
		return xaDwaBranch(w, 10, 5, 14)
	} else if ((w & 4294966303) == 3592355840) {
		return xaDwcPk(4, 11, 0)
	} else if ((w & 4294966303) == 3594452992) {
		return xaDwcPk(4, 18, xaDwcNoTarget())
	} else if ((w & 4294966303) == 3596550144) {
		return xaDwcPk(4, 8, 0)
	} else if ((w & 4292870175) == 3558866944) {
		return xaDwcPk(4, 12, 0)
	} else if (alShr(w, 16) == 0) {
		return xaDwcPk(4, 12, 0)
	} else {
		return nil
	}
}

// Classify an `add`/`sub` (immediate) or logical (immediate) word that may name sp: the tracked frame forms, any
// other write to sp (kind 13) or to x29 (kind 14), or nil.
func xaDwaClsImm(w any) any {
	rd := (w & 31)
	if (w == 2432697341) {
		return xaDwcPk(4, 5, 0)
	} else if (w == 2432697279) {
		return xaDwcPk(4, 6, 0)
	} else if ((w & 4286579711) == 3506439167) {
		return xaDwcPk(4, 3, xaDwaAddsubImm(w))
	} else if ((w & 4286579711) == 2432697343) {
		return xaDwcPk(4, 4, xaDwaAddsubImm(w))
	} else if (((w & 520093696) == 285212672) && ((w & 536870912) == 0) && (rd == 31)) {
		return xaDwcPk(4, 13, 0)
	} else if (((w & 528482304) == 301989888) && (!((w & 1610612736) == 1610612736)) && (rd == 31)) {
		return xaDwcPk(4, 13, 0)
	} else if (((w & 469762048) == 268435456) && (rd == 29)) {
		return xaDwcPk(4, 14, 0)
	} else {
		return nil
	}
}

// True when load/store word `w` (paired when `pair`) writes back to its base register `Rn` (GPR, FP, or `ldraa!`).
func xaDwaLdstWbP(w any, pair any) any {
	if alTruthy(pair) {
		return ((!((w & 25165824) == 16777216)) && (!((w & 25165824) == 0)))
	} else {
		return ((((w & 989855744) == 939524096) && ((w & 2097152) == 0) && ((w & 1024) == 1024)) ||
			((w & 991955968) == 941624320))
	}
}

// True when AArch64 load/store word `w` (`pair` for paired forms) writes GPR `x29` (excludes FP/SIMD `V=1`
// accesses, covers unsigned/signed single-reg loads, PC-relative literals, `ldraa`/`ldrab`, and exclusive/atomic ops).
func xaDwaLdstWritesX29P(w any, pair any) any {
	rt := (w & 31)
	rt2 := (alShr(w, 10) & 31)
	rs := (alShr(w, 16) & 31)
	v := (!((w & 67108864) == 0))
	load := (!((w & 4194304) == 0))
	if alTruthy(v) {
		return nil
	} else if alTruthy(pair) {
		return alAnd(load, func() any { return ((rt == 29) || (rt2 == 29)) })
	} else if ((w & 1056964608) == 134217728) {
		if ((w & 10485760) == 10485760) {
			return (rs == 29)
		} else if ((w & 2157969408) == 2097152) {
			return ((rs & 30) == 28)
		} else if alTruthy(load) {
			return ((rt == 29) || ((!((w & 2097152) == 0)) && (rt2 == 29)))
		} else {
			return (rs == 29)
		}
	} else if (!(rt == 29)) {
		return nil
	} else if ((w & 1006632960) == 939524096) {
		return ((!((w & 12582912) == 0)) || ((w & 991955968) == 941621248) || ((w & 991953920) == 941622272))
	} else if ((w & 1056964608) == 419430400) {
		return (!((w & 12582912) == 0))
	} else if ((w & 1006632960) == 402653184) {
		return (!(alShr(w, 30) == 3))
	} else {
		return nil
	}
}

// True when FP/SIMD data-processing word `w` writes a general register: FP-to-integer and FP-to-fixed-point
// conversions, `fmov` to a general register, `fjcvtzs`, and Advanced SIMD `smov`/`umov` (all other forms write V regs).
func xaDwaFpWritesGprP(w any) any {
	opc := (alShr(w, 16) & 7)
	if ((w & 1595997184) == 505413632) {
		return ((opc < 2) || (opc == 4) || (opc == 5) || (opc == 6))
	} else if ((w & 1595932672) == 503316480) {
		return (opc < 2)
	} else {
		return (((w & 3219192832) == 234892288) || ((w & 3219192832) == 234896384))
	}
}

// Classify a load/store word: the frame-record pair forms, simultaneous x29 + sp writes (kind 15), any load or
// write-back into x29 (kind 14), any write-back to sp (kind 13), or nil (plain).
func xaDwaClsLdst(w any) any {
	rt := (w & 31)
	rn := (alShr(w, 5) & 31)
	rt2 := (alShr(w, 10) & 31)
	rs := (alShr(w, 16) & 31)
	if ((!(rn == 31)) && (!(rn == 29)) && (!(rt == 29)) && (!(rt2 == 29)) && (!((rs & 30) == 28))) {
		return nil
	} else {
		pair := ((w & 973078528) == 671088640)
		wb := func() any { if ((rn == 29) || (rn == 31)) { return xaDwaLdstWbP(w, pair) }; return nil }()
		wFp := alOr(
			alAnd((rn == 29), func() any { return wb }),
			func() any {
				return alAnd(
					((rt == 29) || (rt2 == 29) || ((rs & 30) == 28)),
					func() any {
						return xaDwaLdstWritesX29P(w, pair)
					},
				)
			},
		)
		wSp := alAnd((rn == 31), func() any { return wb })
		if ((w & 4290805759) == 2843769853) {
			return xaDwcPk(4, 19, alWrap((-8 * xaDwaSext((alShr(w, 15) & 127), 7))))
		} else if ((w & 4290805759) == 2831186941) {
			return xaDwcPk(4, 20, alWrap((8 * xaDwaSext((alShr(w, 15) & 127), 7))))
		} else if (alTruthy(wFp) && alTruthy(wSp)) {
			return xaDwcPk(4, 15, 0)
		} else if alTruthy(wFp) {
			return xaDwcPk(4, 14, 0)
		} else if alTruthy(wSp) {
			return xaDwcPk(4, 13, 0)
		} else {
			return nil
		}
	}
}

// Decode the AArch64 instruction at offset `i` of `s` into a packed record (0 when it runs past `end`).
func xaDwaDecode(s any, i any, end any) any {
	if (alWrap((i + 4)) > end) {
		return 0
	} else {
		w := xaDwaWord(s, i)
		op0 := (alShr(w, 25) & 15)
		if ((op0 & 14) == 10) {
			b := xaDwaClsBranch(w)
			if (b == nil) {
				return xaDwcPk(4, 0, 0)
			} else {
				return b
			}
		} else if ((op0 & 14) == 8) {
			b := xaDwaClsImm(w)
			if (b == nil) {
				return xaDwcPk(4, 0, 0)
			} else {
				return b
			}
		} else if ((op0 & 5) == 4) {
			b := xaDwaClsLdst(w)
			if (b == nil) {
				return xaDwcPk(4, 0, 0)
			} else {
				return b
			}
		} else if (((op0 & 7) == 5) && ((w & 31) == 29)) {
			return xaDwcPk(4, 14, 0)
		} else if (((op0 & 7) == 7) && ((w & 31) == 29) && alTruthy(xaDwaFpWritesGprP(w))) {
			return xaDwcPk(4, 14, 0)
		} else {
			if (alShr(w, 16) == 0) {
				return xaDwcPk(4, 12, 0)
			} else {
				return xaDwcPk(4, 0, 0)
			}
		}
	}
}

// Rewrite `ldp x29, x30, [sp], #16` (kind 20) to kind 22 when it immediately closes a straight-line
// `stp x29, x30, [sp, #-16]!; bl <ext>; ldp x29, x30, [sp], #16` call bracket (such as `qs-chk`) with no internal
// branch landing on the `bl` or `ldp`.
func xaDwaMarkCallBrackets(evs any, fnlen any, tgts any, acc any) any {
	if (evs == nil) {
		return reverse(acc)
	} else {
		e0 := alHead(evs)
		r1 := alTail(evs)
		e1 := func() any { if pairp(r1) { return alHead(r1) }; return nil }()
		r2 := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
		e2 := func() any { if pairp(r2) { return alHead(r2) }; return nil }()
		p0 := alHead(e0)
		pk0 := alTail(e0)
		if (pairp(e1) &&
			pairp(e2) &&
			(xaDwcPkKind(pk0) == 19) &&
			(xaDwcPkArg(pk0) == 16) &&
			(alHead(e1) == alWrap((p0 + 4))) &&
			(xaDwcPkKind(alTail(e1)) == 18) &&
			(xaDwcEvTarget(e1, fnlen, true) < 0) &&
			(!(alTruthy(xaDwcCsTargetInP(tgts, alWrap((p0 + 4)))))) &&
			(alHead(e2) == alWrap((p0 + 8))) &&
			(xaDwcPkKind(alTail(e2)) == 20) &&
			(xaDwcPkArg(alTail(e2)) == 16) &&
			(!(alTruthy(xaDwcCsTargetInP(tgts, alWrap((p0 + 8))))))) {
			return xaDwaMarkCallBrackets(
				alTail(r2),
				fnlen,
				tgts,
				alCons(alCons(alHead(e2), xaDwcPk(4, 22, 16)), alCons(e1, alCons(e0, acc))),
			)
		} else {
			return xaDwaMarkCallBrackets(r1, fnlen, tgts, alCons(e0, acc))
		}
	}
}

// True for an AArch64 callee-saved GPR tracked in `.debug_frame` (x19..x28).
func xaDwaCsRegP(r any) any {
	return ((r >= 19) && (r <= 28))
}

// True when every instruction in `[off, off + end)` leaves x19..x28 untouched and makes no calls (safe for
// shrink-wrapped fast paths before `stp x29, x30, [sp, #-N]!`).
func xaDwaPreCleanP(s any, off any, i any, end any) any {
	if (i >= end) {
		return true
	} else {
		eff := xaDwlEffectA64(xaDwaWord(s, alWrap((off + i))))
		k := alHead(eff)
		if ((k == 3) || (k == 4)) {
			return nil
		} else if ((k == 1) && (!((alHead(alTail(eff)) & 536346624) == 0))) {
			return nil
		} else if ((k == 2) && alTruthy(xaDwaCsRegP(alHead(alTail(eff))))) {
			return nil
		} else {
			return xaDwaPreCleanP(s, off, alWrap((i + 4)), end)
		}
	}
}

// First prologue `stp x29, x30, [sp, #-N]!` event in `evs` with positive 8-byte-aligned frame push `N`
// (skipping closed `stp; bl; ldp` call brackets marked with kind 22), or nil.
func xaDwaFindStp(evs any) any {
	if (evs == nil) {
		return nil
	} else if alTruthy(func() any {
		pk := alTail(alHead(evs))
		return ((xaDwcPkKind(pk) == 19) && (xaDwcPkArg(pk) > 0) && ((xaDwcPkArg(pk) & 7) == 0))
	}()) {
		r1 := alTail(evs)
		r2 := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
		if (pairp(r2) &&
			(xaDwcPkKind(alTail(alHead(r2))) == 22) &&
			(alHead(alHead(r2)) == alWrap((alHead(alHead(evs)) + 8)))) {
			return xaDwaFindStp(alTail(r2))
		} else {
			return alHead(evs)
		}
	} else {
		return xaDwaFindStp(alTail(evs))
	}
}

// True when CFA slot `slot` already holds a recorded callee-saved register in `acc`.
func xaDwaCsSlotUsedP(acc any, slot any) any {
	if (acc == nil) {
		return nil
	} else if (alTail(alHead(acc)) == slot) {
		return true
	} else {
		return xaDwaCsSlotUsedP(alTail(acc), slot)
	}
}

// Record `(r . slot)` into `#(seen acc last-p)` when `r` is an unseen, unmodified x19..x28 register at a positive
// 8-aligned slot; returns `'clobber` if the store overwrites an already-recorded save slot.
func xaDwaCsRec(r any, slot any, p any, dirty any, st any) any {
	if alEq(st, alSym("clobber")) {
		return alSym("clobber")
	} else {
		seen := alAt(st, 0)
		acc := alAt(st, 1)
		if alTruthy(xaDwaCsSlotUsedP(acc, slot)) {
			return alSym("clobber")
		} else if (alTruthy(xaDwaCsRegP(r)) &&
			(slot > 0) &&
			((slot & 7) == 0) &&
			((seen & alWrap(alShl(1, r))) == 0) &&
			((dirty & alWrap(alShl(1, r))) == 0)) {
			return []any{(seen | alWrap(alShl(1, r))), alCons(alCons(r, slot), acc), p}
		} else {
			return st
		}
	}
}

// Try to record callee-saved GPR stores from one non-writeback `[x29]` or `[sp]` GPR store `w` at offset `p`
// (including mixed pairs such as `stp x1, x25, [x29, #-48]`), returning updated state, `'clobber`, or nil.
func xaDwaCsStore(w any, p any, fpD any, spD any, dirty any, st any) any {
	rt := (w & 31)
	rt2 := (alShr(w, 10) & 31)
	if ((fpD > 0) && ((w & 4290773984) == 2835350432)) {
		doff := alWrap((8 * xaDwaSext((alShr(w, 15) & 127), 7)))
		return xaDwaCsRec(
			rt2,
			alWrap((fpD - alWrap((doff + 8)))),
			p,
			dirty,
			xaDwaCsRec(rt, alWrap((fpD - doff)), p, dirty, st),
		)
	} else if ((fpD > 0) && ((w & 4292874208) == 4160750496)) {
		return xaDwaCsRec(rt, alWrap((fpD - xaDwaSext((alShr(w, 12) & 511), 9))), p, dirty, st)
	} else if ((fpD > 0) && ((w & 4290773984) == 4177527712)) {
		return xaDwaCsRec(rt, alWrap((fpD - alWrap((8 * (alShr(w, 10) & 4095))))), p, dirty, st)
	} else if ((spD > 0) && ((w & 4290773984) == 2835350496)) {
		doff := alWrap((8 * xaDwaSext((alShr(w, 15) & 127), 7)))
		return xaDwaCsRec(
			rt2,
			alWrap((spD - alWrap((doff + 8)))),
			p,
			dirty,
			xaDwaCsRec(rt, alWrap((spD - doff)), p, dirty, st),
		)
	} else if ((spD > 0) && ((w & 4290773984) == 4177527776)) {
		return xaDwaCsRec(rt, alWrap((spD - alWrap((8 * (alShr(w, 10) & 4095))))), p, dirty, st)
	} else if ((spD > 0) && ((w & 4292874208) == 4160750560)) {
		return xaDwaCsRec(rt, alWrap((spD - xaDwaSext((alShr(w, 12) & 511), 9))), p, dirty, st)
	} else {
		return nil
	}
}

// Walk up to `left` straight-line prologue instructions from offset `p` collecting callee-saved x19..x28 slot saves,
// tracking `dirty` (x19..x28 bits overwritten so far) and stopping at any branch, call, unknown op, or frame change.
func xaDwaCsWalk(s any, off any, fnlen any, p any, fpD any, spD any, tgts any, left any, dirty any, st any) any {
	if ((p >= fnlen) || (left <= 0) || alTruthy(xaDwcCsTargetInP(tgts, p))) {
		if (alAt(st, 1) == nil) {
			return nil
		} else {
			return alCons(reverse(alAt(st, 1)), alAt(st, 2))
		}
	} else {
		w := xaDwaWord(s, alWrap((off + p)))
		st1 := xaDwaCsStore(w, p, fpD, spD, dirty, st)
		if alEq(st1, alSym("clobber")) {
			return nil
		} else if (!(st1 == nil)) {
			return xaDwaCsWalk(s, off, fnlen, alWrap((p + 4)), fpD, spD, tgts, alWrap((left - 1)), dirty, st1)
		} else if ((w & 4286579711) == 3506439167) {
			return xaDwaCsWalk(
				s,
				off,
				fnlen,
				alWrap((p + 4)),
				fpD,
				func() any { if (spD < 0) { return -1 }; return alWrap((spD + xaDwaAddsubImm(w))) }(),
				tgts,
				alWrap((left - 1)),
				dirty,
				st,
			)
		} else if ((w & 4286579711) == 2432697343) {
			imm := xaDwaAddsubImm(w)
			return xaDwaCsWalk(
				s,
				off,
				fnlen,
				alWrap((p + 4)),
				fpD,
				func() any { if (spD < imm) { return -1 }; return alWrap((spD - imm)) }(),
				tgts,
				alWrap((left - 1)),
				dirty,
				st,
			)
		} else if ((w & 4292871167) == 3407873023) {
			return xaDwaCsWalk(s, off, fnlen, alWrap((p + 4)), fpD, -1, tgts, alWrap((left - 1)), dirty, st)
		} else {
			pk := xaDwaDecode(s, alWrap((off + p)), alWrap((off + fnlen)))
			eff := func() any { if (xaDwcPkKind(pk) == 0) { return xaDwlEffectA64(w) }; return []any{4} }()
			ek := alHead(eff)
			if ((ek == 0) || (ek == 3) || (ek == 4)) {
				if (alAt(st, 1) == nil) {
					return nil
				} else {
					return alCons(reverse(alAt(st, 1)), alAt(st, 2))
				}
			} else {
				wmask := func() any { if (ek == 1) { return alHead(alTail(eff)) }; return xaDwlA64Bit(alHead(alTail(eff))) }()
				if (!((wmask & 536870912) == 0)) {
					if (alAt(st, 1) == nil) {
						return nil
					} else {
						return alCons(reverse(alAt(st, 1)), alAt(st, 2))
					}
				} else {
					return xaDwaCsWalk(
						s,
						off,
						fnlen,
						alWrap((p + 4)),
						fpD,
						spD,
						tgts,
						alWrap((left - 1)),
						(dirty | (wmask & 536346624)),
						st,
					)
				}
			}
		}
	}
}

// Scan an AArch64 function `[off, off+fnlen)` for prologue callee-saved x19..x28 saves: `(saves . completing-offset)`
// or nil when none exist or the prologue is unsafe.
func xaDwaCsScan(s any, off any, fnlen any, evs any, tgts any) any {
	stp := xaDwaFindStp(evs)
	if (stp == nil) {
		return nil
	} else {
		p0 := alHead(stp)
		n := xaDwcPkArg(alTail(stp))
		if (!(alTruthy(xaDwaPreCleanP(s, off, 0, p0)))) {
			return nil
		} else {
			p1 := alWrap((p0 + 4))
			hasFp := ((p1 < fnlen) &&
				(!(alTruthy(xaDwcCsTargetInP(tgts, p1)))) &&
				(xaDwaWord(s, alWrap((off + p1))) == 2432697341))
			return xaDwaCsWalk(
				s,
				off,
				fnlen,
				func() any { if alTruthy(hasFp) { return alWrap((p0 + 8)) }; return p1 }(),
				func() any { if alTruthy(hasFp) { return n }; return -1 }(),
				n,
				tgts,
				48,
				0,
				[]any{0, nil, -1},
			)
		}
	}
}

// Insert the synthetic kind-21 event at offset `p` (completing the AArch64 callee-saved set) in ascending offset order.
func xaDwaCsMark(evs any, p any, acc any) any {
	if (evs == nil) {
		return reverse(alCons(alCons(p, xaDwcPk(4, 21, 0)), acc))
	} else if (alHead(alHead(evs)) == p) {
		return xaObjWasmBs(alCons(alCons(p, xaDwcPk(4, 21, 0)), acc), alTail(evs))
	} else if (alHead(alHead(evs)) > p) {
		return xaObjWasmBs(alCons(alCons(p, xaDwcPk(4, 21, 0)), acc), evs)
	} else {
		return xaDwaCsMark(alTail(evs), p, alCons(alHead(evs), acc))
	}
}

// Scan AArch64 `[off + p, off + fnlen)` for the C-ABI trampoline prologue `sub sp, sp, #frame_sz` (`frame_sz >= 416`)
// followed by sequential `stp`/`str` saves of x29, x30, x19..x28 and d8..d15. Returns `#(p frame-sz saves)` or nil.
func xaDwaFfiFindPro(s any, off any, fnlen any, p any) any {
	if (alWrap((p + 44)) > fnlen) {
		return nil
	} else {
		w := xaDwaWord(s, alWrap((off + p)))
		if ((w & 4286579711) == 3506439167) {
			fsz := xaDwaAddsubImm(w)
			if ((fsz >= 416) && ((fsz & 15) == 0)) {
				sv := xaDwaFfiScanSaves(s, off, fnlen, alWrap((p + 4)), fsz, 0, 0, nil)
				if (!(sv == nil)) {
					return []any{p, fsz, sv}
				} else {
					return xaDwaFfiFindPro(s, off, fnlen, alWrap((p + 4)))
				}
			} else {
				return xaDwaFfiFindPro(s, off, fnlen, alWrap((p + 4)))
			}
		} else {
			return xaDwaFfiFindPro(s, off, fnlen, alWrap((p + 4)))
		}
	}
}

// True when `r` is a C callee-saved AArch64 GPR (`x19..x28`, `x29`, `x30`).
func xaDwaFfiGprP(r any) any {
	return ((r >= 19) && (r <= 30))
}

// True when `r` is a C callee-saved AArch64 FPR (`d8..d15`).
func xaDwaFfiFprP(r any) any {
	return ((r >= 8) && (r <= 15))
}

// Collect sequential 64-bit `stp`/`str` saves of C callee-saved regs (`x19..x30`, `d8..d15`) into `[sp, #off]`.
// Returns ascending `(after-off . (dwreg . cfa-slot))` list once all 12 GPRs and 8 FPRs are seen, else nil.
func xaDwaFfiScanSaves(s any, off any, fnlen any, p any, fsz any, gmask any, fmask any, acc any) any {
	if ((gmask == 4095) && (fmask == 255)) {
		return reverse(acc)
	} else if (alWrap((p + 4)) >= fnlen) {
		return nil
	} else {
		w := xaDwaWord(s, alWrap((off + p)))
		hi := (w & 4290773984)
		rt := (w & 31)
		rt2 := (alShr(w, 10) & 31)
		p1 := alWrap((p + 4))
		if ((hi == 2835350496) && alTruthy(xaDwaFfiGprP(rt)) && alTruthy(xaDwaFfiGprP(rt2))) {
			so := alWrap((8 * xaDwaSext((alShr(w, 15) & 127), 7)))
			s1 := alWrap((fsz - so))
			s2 := alWrap((fsz - alWrap((so + 8))))
			if ((so >= 0) && (s2 > 0) && ((s1 & 7) == 0)) {
				return xaDwaFfiScanSaves(
					s,
					off,
					fnlen,
					p1,
					fsz,
					(gmask | (alWrap(alShl(1, alWrap((rt - 19)))) | alWrap(alShl(1, alWrap((rt2 - 19)))))),
					fmask,
					alCons(alCons(p1, alCons(rt2, s2)), alCons(alCons(p1, alCons(rt, s1)), acc)),
				)
			} else {
				return nil
			}
		} else if ((hi == 1828717536) && alTruthy(xaDwaFfiFprP(rt)) && alTruthy(xaDwaFfiFprP(rt2))) {
			so := alWrap((8 * xaDwaSext((alShr(w, 15) & 127), 7)))
			s1 := alWrap((fsz - so))
			s2 := alWrap((fsz - alWrap((so + 8))))
			if ((so >= 0) && (s2 > 0) && ((s1 & 7) == 0)) {
				return xaDwaFfiScanSaves(
					s,
					off,
					fnlen,
					p1,
					fsz,
					gmask,
					(fmask | (alWrap(alShl(1, alWrap((rt - 8)))) | alWrap(alShl(1, alWrap((rt2 - 8)))))),
					alCons(alCons(p1, alCons(alWrap((64 + rt2)), s2)), alCons(alCons(p1, alCons(alWrap((64 + rt)), s1)), acc)),
				)
			} else {
				return nil
			}
		} else if ((hi == 4177527776) && alTruthy(xaDwaFfiGprP(rt))) {
			slot := alWrap((fsz - alWrap((8 * (alShr(w, 10) & 4095)))))
			if ((slot > 0) && ((slot & 7) == 0)) {
				return xaDwaFfiScanSaves(
					s,
					off,
					fnlen,
					p1,
					fsz,
					(gmask | alWrap(alShl(1, alWrap((rt - 19))))),
					fmask,
					alCons(alCons(p1, alCons(rt, slot)), acc),
				)
			} else {
				return nil
			}
		} else if ((hi == 4244636640) && alTruthy(xaDwaFfiFprP(rt))) {
			slot := alWrap((fsz - alWrap((8 * (alShr(w, 10) & 4095)))))
			if ((slot > 0) && ((slot & 7) == 0)) {
				return xaDwaFfiScanSaves(
					s,
					off,
					fnlen,
					p1,
					fsz,
					gmask,
					(fmask | alWrap(alShl(1, alWrap((rt - 8))))),
					alCons(alCons(p1, alCons(alWrap((64 + rt)), slot)), acc),
				)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Scan backward from `p` (just before `add sp, sp, #fsz; ret`) for sequential `ldp`/`ldr` restores from `[sp, #off]`.
// Returns ascending `(after-off . dwreg)` list or nil.
func xaDwaFfiScanLoads(s any, off any, p any, acc any) any {
	if (p < 0) {
		return acc
	} else {
		w := xaDwaWord(s, alWrap((off + p)))
		hi := (w & 4290773984)
		rt := (w & 31)
		rt2 := (alShr(w, 10) & 31)
		p1 := alWrap((p + 4))
		if ((hi == 2839544800) && alTruthy(xaDwaFfiGprP(rt)) && alTruthy(xaDwaFfiGprP(rt2))) {
			return xaDwaFfiScanLoads(s, off, alWrap((p - 4)), alCons(alCons(p1, rt), alCons(alCons(p1, rt2), acc)))
		} else if ((hi == 1832911840) && alTruthy(xaDwaFfiFprP(rt)) && alTruthy(xaDwaFfiFprP(rt2))) {
			return xaDwaFfiScanLoads(
				s,
				off,
				alWrap((p - 4)),
				alCons(alCons(p1, alWrap((64 + rt))), alCons(alCons(p1, alWrap((64 + rt2))), acc)),
			)
		} else if ((hi == 4181722080) && alTruthy(xaDwaFfiGprP(rt))) {
			return xaDwaFfiScanLoads(s, off, alWrap((p - 4)), alCons(alCons(p1, rt), acc))
		} else if ((hi == 4248830944) && alTruthy(xaDwaFfiFprP(rt))) {
			return xaDwaFfiScanLoads(s, off, alWrap((p - 4)), alCons(alCons(p1, alWrap((64 + rt))), acc))
		} else {
			return acc
		}
	}
}

// Emit `DW_CFA_offset` (reg < 64) or `DW_CFA_offset_extended` (reg >= 64) onto reversed `ops`.
func xaDwaFfiEmitOff(r any, slot any, ops any) any {
	f := alWrap(alDiv(slot, 8))
	if (r < 64) {
		return xaDwcUleb(f, alCons((128 | r), ops))
	} else {
		return xaDwcUleb(f, xaDwcUleb(r, alCons(5, ops)))
	}
}

// Emit `DW_CFA_restore` (reg < 64) or `DW_CFA_restore_extended` (reg >= 64) onto reversed `ops`.
func xaDwaFfiEmitRes(r any, ops any) any {
	if (r < 64) {
		return alCons((192 | r), ops)
	} else {
		return xaDwcUleb(r, alCons(6, ops))
	}
}

// Emit save rows `(off . (dwreg . slot))` onto `(loc . ops)`.
func xaDwaFfiEmitSaves(saves any, loc any, ops any) any {
	if (saves == nil) {
		return alCons(loc, ops)
	} else {
		sv := alHead(saves)
		p := alHead(sv)
		ops1 := xaDwaFfiEmitOff(
			alHead(alTail(sv)),
			alTail(alTail(sv)),
			xaDwcEmitAdvance(alShr(alWrap((p - loc)), 2), ops),
		)
		return xaDwaFfiEmitSaves(alTail(saves), p, ops1)
	}
}

// Emit restore rows `(off . dwreg)` onto `(loc . ops)`.
func xaDwaFfiEmitLoads(loads any, loc any, ops any) any {
	if (loads == nil) {
		return alCons(loc, ops)
	} else {
		ld := alHead(loads)
		p := alHead(ld)
		ops1 := xaDwaFfiEmitRes(alTail(ld), xaDwcEmitAdvance(alShr(alWrap((p - loc)), 2), ops))
		return xaDwaFfiEmitLoads(alTail(loads), p, ops1)
	}
}

// Reversed CFI instructions for an AArch64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
func xaDwaFfiFnOps(s any, off any, fnlen any) any {
	if ((fnlen < 96) || (!((fnlen & 3) == 0))) {
		return nil
	} else {
		pro := xaDwaFfiFindPro(s, off, fnlen, 0)
		if (pro == nil) {
			return nil
		} else {
			p0 := alAt(pro, 0)
			fsz := alAt(pro, 1)
			saves := alAt(pro, 2)
			addP := alWrap((fnlen - 8))
			wAdd := xaDwaWord(s, alWrap((off + addP)))
			wRet := xaDwaWord(s, alWrap((off + alWrap((fnlen - 4)))))
			epiOk := ((wRet == 3596551104) && ((wAdd & 4286579711) == 2432697343) && (xaDwaAddsubImm(wAdd) == fsz))
			loads := func() any { if alTruthy(epiOk) { return xaDwaFfiScanLoads(s, off, alWrap((addP - 4)), nil) }; return nil }()
			if (loads == nil) {
				return nil
			} else {
				p1 := alWrap((p0 + 4))
				o0 := xaDwcUleb(fsz, alCons(14, xaDwcEmitAdvance(alShr(p1, 2), nil)))
				r1 := xaDwaFfiEmitSaves(saves, p1, o0)
				pEnd := alWrap((addP + 4))
				if (alHead(alHead(loads)) < alHead(r1)) {
					return nil
				} else {
					r2 := xaDwaFfiEmitLoads(loads, alHead(r1), alTail(r1))
					if (pEnd < alHead(r2)) {
						return nil
					} else {
						return xaDwcUleb(0, alCons(14, xaDwcEmitAdvance(alShr(alWrap((pEnd - alHead(r2))), 2), alTail(r2))))
					}
				}
			}
		}
	}
}

// Final link of every AArch64 static ELF: an ordinary build gets `xa-be-a64-link-runtime-packed` unchanged; a module
// flagged `:dbg` gets `#(xa-dwarf-capture parts funs ftypes dbg-ctx)` instead, matching the x86-64 finisher's shape.
func xaDwarfA64Link(cmod any, codeChunks any, rtData any, udata any, jitNoteP any) any {
	if (xaCmodXcmdbg(cmod) == nil) {
		return xaBeA64LinkRuntimePacked(codeChunks, rtData, udata, jitNoteP)
	} else {
		return []any{
			alSym("xa-dwarf-capture"),
			xaBeA64LinkRuntimeParts(codeChunks, rtData, udata, jitNoteP),
			xaCmodXcmfuns(cmod),
			func() any {
				tt := xaCmodTyptbl(cmod)
				if pairp(tt) {
					return alHead(tt)
				} else {
					return nil
				}
			}(),
			xaCmodXcmdbg(cmod),
		}
	}
}

// `-g` twin of `xa-compile-air-a64-to-elf-full-prof`: compiles exactly as it does with the module flagged `:dbg`, then
// appends DWARF 4 debug info, statement lines, formal parameters, AArch64 CFI (including callee-saved x19..x28) and a
// symbol table to the unchanged image (`dbg` as for `xa-compile-air-m4b-elf-dbg`). Returns the finished ELF bytes.
// !caps: (!jit !io !fs-ro !try)
func xaCompileAirA64ElfDbg(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any, dbg any) any {
	cmod0 := xaBeA64CmodWithDotprod(
		xaBeA64CmodWithLse(
			xaAirPrepCmodOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, true),
			xaBeA64CliLseP(),
		),
		xaBeA64CliDotprodP(),
	)
	cap_2 := xaBeA64BuildElfFromCmod(xaCmodUpd(cmod0, _dbg, xaDwsCtx(nth(1, dbg))), prof)
	if (vecp(cap_2) && alEq(alAt(cap_2, 0), alSym("xa-dwarf-capture"))) {
		return xaDwarfElfFromCapture(cap_2, dbg, true)
	} else {
		panic("-g: internal error: the AArch64 pipeline dropped the debug-info request")
	}
}

