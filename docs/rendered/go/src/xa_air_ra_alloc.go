// [Alien pure view (go) | 263 fns, 0 structs | 0 effectful]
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Returns true when a parallel-copy location is a stack/memory slot (`gc-slot`, `raw-slot`, `simd-slot`, or `scratch-slot`).
func xaAirRaParcopySlotP(loc any) any {
	return (pairp(loc) &&
		(alEq(alHead(loc), alSym("gc-slot")) ||
			alEq(alHead(loc), alSym("raw-slot")) ||
			alEq(alHead(loc), alSym("simd-slot")) ||
			alEq(alHead(loc), alSym("scratch-slot"))))
}

// Prefix-matching helper used to classify FP and SIMD register names (non-allocating).
func xaAirRaParcopyStartsWithP(s any, pfx any) any {
	return stringEqAt(s, 0, pfx)
}

// Checks whether an ASCII code point is a decimal digit `'0'..'9'`.
func xaAirRaParcopyDigitP(cc any) any {
	return ((cc >= 48) && (cc <= 57))
}

// Identifies 128-bit+ SIMD locations (tagged SIMD slots, `ymm*`/`zmm*`, or AArch64 `q*`/`v*` regs).
func xaAirRaParcopySimdLocP(loc any) any {
	if pairp(loc) {
		return (alEq(alHead(loc), alSym("simd-slot")) ||
			(alEq(alHead(loc), alSym("raw-slot")) &&
				pairp(alTail(alTail(loc))) &&
				alEq(nth(2, loc), alSym("simd"))))
	} else if stringp(loc) {
		return alOr(
			xaAirRaParcopyStartsWithP(loc, "ymm"),
			func() any {
				return alOr(
					xaAirRaParcopyStartsWithP(loc, "zmm"),
					func() any {
						return alAnd(
							(alLen(loc) >= 2),
							func() any {
								return alAnd(
									((alAt(loc, 0) == 113) || (alAt(loc, 0) == 118)),
									func() any {
										return xaAirRaParcopyDigitP(alAt(loc, 1))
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
}

// True when the list `xs` has at most `k` elements; walks at most k+1 cells.
func xaAirRaLenLeP(xs any, k any) any {
	if (xs == nil) {
		return true
	} else if (k <= 0) {
		return nil
	} else {
		return xaAirRaLenLeP(alTail(xs), alWrap((k - 1)))
	}
}

// xa-air-ra-parcopy-validate for a short copy list: the destinations seen so far live in a list compared with `equal`,
// as the map keys compare, so the verdict and its order are unchanged without hashing every location.
func xaAirRaParcopyValidateL(copies any, tmpReg any, seen any) any {
	if (copies == nil) {
		return nil
	} else {
		p := alHead(copies)
		d := alHead(p)
		s := alTail(p)
		if (alEqual(d, tmpReg) || alEqual(s, tmpReg)) {
			return []any{alSym("err"), alCat("parcopy tmp-reg conflict: ", formatSexp(tmpReg))}
		} else if alTruthy(xaAirRaInListP(d, seen)) {
			return []any{alSym("err"), alCat("parcopy duplicate destination: ", formatSexp(d))}
		} else {
			return xaAirRaParcopyValidateL(alTail(copies), tmpReg, alCons(d, seen))
		}
	}
}

// Rejects parallel copies that touch the reserved cycle-break temp register or assign the same destination twice.
func xaAirRaParcopyValidate(copies any, tmpReg any, dsts any) any {
	if (copies == nil) {
		return nil
	} else {
		p := alHead(copies)
		d := alHead(p)
		s := alTail(p)
		if (alEqual(d, tmpReg) || alEqual(s, tmpReg)) {
			return []any{alSym("err"), alCat("parcopy tmp-reg conflict: ", formatSexp(tmpReg))}
		} else if alHas(dsts, d) {
			return []any{alSym("err"), alCat("parcopy duplicate destination: ", formatSexp(d))}
		} else {
			return xaAirRaParcopyValidate(alTail(copies), tmpReg, alPut(dsts, d, true))
		}
	}
}

// Drops trivial `dst == src` identity moves before parallel-copy scheduling.
func xaAirRaParcopyFilterSelf(copies any, acc any) any {
	if (copies == nil) {
		return reverse(acc)
	} else {
		p := alHead(copies)
		return xaAirRaParcopyFilterSelf(
			alTail(copies),
			func() any { if alEqual(alHead(p), alTail(p)) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Classifies any location belonging to the unified FP/SIMD register-and-slot partition: SIMD slots and the register
// names `xmm*`/`ymm*`/`zmm*` and `d`/`q`/`v` followed by a digit (`simd-loc-p` or `fp-reg-p`, dispatched on the
// first character so general-purpose register names cost one test).
func xaAirRaParcopyFpSimdP(loc any) any {
	if pairp(loc) {
		return xaAirRaParcopySimdLocP(loc)
	} else if stringp(loc) {
		n := alLen(loc)
		if (n == 0) {
			return nil
		} else {
			c0 := alAt(loc, 0)
			if (c0 == 120) {
				return xaAirRaParcopyStartsWithP(loc, "xmm")
			} else if (c0 == 121) {
				return xaAirRaParcopyStartsWithP(loc, "ymm")
			} else if (c0 == 122) {
				return xaAirRaParcopyStartsWithP(loc, "zmm")
			} else if ((c0 == 113) || (c0 == 118) || (c0 == 100)) {
				return alAnd((n >= 2), func() any { return xaAirRaParcopyDigitP(alAt(loc, 1)) })
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Checks whether an FP/SIMD copy partition touches any 16-byte SIMD location to select wide scratch temporaries.
func xaAirRaParcopyHasSimdP(copies any) any {
	if (copies == nil) {
		return nil
	} else if (alTruthy(xaAirRaParcopySimdLocP(alHead(alHead(copies)))) ||
		alTruthy(xaAirRaParcopySimdLocP(alTail(alHead(copies))))) {
		return true
	} else {
		return xaAirRaParcopyHasSimdP(alTail(copies))
	}
}

// Checks whether a copy partition names a 256-bit "ymm" register (x86-64 edges carrying AVX vectors), whose cycles
// must break through the 32-byte `ymm-tmp` rather than a 16-byte temp.
func xaAirRaParcopyHasYmmP(copies any) any {
	if (copies == nil) {
		return nil
	} else if ((stringp(alHead(alHead(copies))) &&
			alTruthy(xaAirRaParcopyStartsWithP(alHead(alHead(copies)), "ymm"))) ||
		(stringp(alTail(alHead(copies))) &&
			alTruthy(xaAirRaParcopyStartsWithP(alTail(alHead(copies)), "ymm")))) {
		return true
	} else {
		return xaAirRaParcopyHasYmmP(alTail(copies))
	}
}

// Splits parallel copies into initial FP/SIMD and GPR buckets while seeding the set of FP/SIMD-touched locations.
func xaAirRaParcopySeed(copies any, fpLocs any, fpSimdAcc any, gprAcc any) any {
	if (copies == nil) {
		return []any{fpLocs, fpSimdAcc, reverse(gprAcc)}
	} else {
		p := alHead(copies)
		d := alHead(p)
		s := alTail(p)
		if (alTruthy(xaAirRaParcopyFpSimdP(d)) || alTruthy(xaAirRaParcopyFpSimdP(s))) {
			return xaAirRaParcopySeed(
				alTail(copies),
				alPut(alPut(fpLocs, d, true), s, true),
				alCons(p, fpSimdAcc),
				gprAcc,
			)
		} else {
			return xaAirRaParcopySeed(alTail(copies), fpLocs, fpSimdAcc, alCons(p, gprAcc))
		}
	}
}

// Iterates transitive closure over shared slots so any move touching an FP/SIMD-connected slot stays in the FP/SIMD partition.
func xaAirRaParcopyExpand(rem any, fpLocs any, fpSimdAcc any, gprAcc any, changed any) any {
	if (rem == nil) {
		if alTruthy(changed) {
			return xaAirRaParcopyExpand(reverse(gprAcc), fpLocs, fpSimdAcc, nil, nil)
		} else {
			return []any{reverse(gprAcc), reverse(fpSimdAcc)}
		}
	} else {
		p := alHead(rem)
		d := alHead(p)
		s := alTail(p)
		if (alHas(fpLocs, d) || alHas(fpLocs, s)) {
			return xaAirRaParcopyExpand(
				alTail(rem),
				alPut(alPut(fpLocs, d, true), s, true),
				alCons(p, fpSimdAcc),
				gprAcc,
				true,
			)
		} else {
			return xaAirRaParcopyExpand(alTail(rem), fpLocs, fpSimdAcc, alCons(p, gprAcc), changed)
		}
	}
}

// Partition GPR vs unified FP/SIMD moves (with transitive slot-closure so shared raw-slots stay together); without an
// FP/SIMD move no location can join that partition, so the closure is skipped.
func xaAirRaParcopyPartition(copies any) any {
	seeded := xaAirRaParcopySeed(copies, map[any]any{}, nil, nil)
	if (nth(1, seeded) == nil) {
		return []any{nth(2, seeded), nil}
	} else {
		return xaAirRaParcopyExpand(nth(2, seeded), nth(0, seeded), nth(1, seeded), nil, nil)
	}
}

// Counts how many pending parallel copies still read each source location to find safe overwrite targets.
func xaAirRaParcopySrcCounts(rem any, counts any) any {
	if (rem == nil) {
		return counts
	} else {
		s := alTail(alHead(rem))
		c0 := alGet(counts, s)
		return xaAirRaParcopySrcCounts(
			alTail(rem),
			alPut(counts, s, alWrap((func() any { if (c0 == nil) { return 0 }; return c0 }() + 1))),
		)
	}
}

// Finds a pending copy whose destination has zero remaining readers so it can be emitted without clobbering live inputs.
func xaAirRaParcopyFindReady(rem any, counts any, prevRev any) any {
	if (rem == nil) {
		return nil
	} else {
		p := alHead(rem)
		c0 := alGet(counts, alHead(p))
		if (func() any { if (c0 == nil) { return 0 }; return c0 }() == 0) {
			return alCons(p, xaRevPrepend(prevRev, alTail(rem)))
		} else {
			return xaAirRaParcopyFindReady(alTail(rem), counts, alCons(p, prevRev))
		}
	}
}

// True when some pending copy of `rem` reads location `d`.
func xaAirRaParcopyReadP(rem any, d any) any {
	if (rem == nil) {
		return nil
	} else if alEqual(alTail(alHead(rem)), d) {
		return true
	} else {
		return xaAirRaParcopyReadP(alTail(rem), d)
	}
}

// xa-air-ra-parcopy-find-ready for a short pending list `all`: a copy is ready when no pending copy reads its
// destination (a zero source count), found by scanning instead of building the count map; same pick and order.
func xaAirRaParcopyFindReadyL(rem any, all any, prevRev any) any {
	if (rem == nil) {
		return nil
	} else {
		p := alHead(rem)
		if alTruthy(xaAirRaParcopyReadP(all, alHead(p))) {
			return xaAirRaParcopyFindReadyL(alTail(rem), all, alCons(p, prevRev))
		} else {
			return alCons(p, xaRevPrepend(prevRev, alTail(rem)))
		}
	}
}

// Picks a slot-targeted copy within a cycle so x86-64 can break memory cycles via `scratch-slot` instead of starving `r11`.
func xaAirRaParcopyFindSlotPair(rem any) any {
	if (rem == nil) {
		return nil
	} else if alTruthy(xaAirRaParcopySlotP(alHead(alHead(rem)))) {
		return alHead(rem)
	} else {
		return xaAirRaParcopyFindSlotPair(alTail(rem))
	}
}

// Redirects all pending copies reading `old-src` to read from the cycle-break temporary `new-src`.
func xaAirRaParcopyRewriteSrc(rem any, oldSrc any, newSrc any, acc any) any {
	if (rem == nil) {
		return reverse(acc)
	} else {
		p := alHead(rem)
		return xaAirRaParcopyRewriteSrc(
			alTail(rem),
			oldSrc,
			newSrc,
			alCons(func() any { if alEqual(alTail(p), oldSrc) { return alCons(alHead(p), newSrc) }; return p }(), acc),
		)
	}
}

// Emit move lowering mem-to-mem via `mem-tmp` (never emitting mem-to-mem directly!)
func xaAirRaParcopyEmitMov(dst any, src any, memTmp any, acc any) any {
	if (alTruthy(xaAirRaParcopySlotP(dst)) && alTruthy(xaAirRaParcopySlotP(src))) {
		return alCons([]any{alSym("mov"), dst, memTmp}, alCons([]any{alSym("mov"), memTmp, src}, acc))
	} else {
		return alCons([]any{alSym("mov"), dst, src}, acc)
	}
}

// The pending copy of `rem` reading location `loc`, or nil.
func xaAirRaParcopyReader(rem any, loc any) any {
	if (rem == nil) {
		return nil
	} else if alEqual(alTail(alHead(rem)), loc) {
		return alHead(rem)
	} else {
		return xaAirRaParcopyReader(alTail(rem), loc)
	}
}

// True when the cycle from copy `p` (each destination read by the next pending copy, back to `p0`, at most `k` steps)
// holds a slot-to-slot copy, or is no simple cycle, so the memory temp `r11` cannot hold its broken value.
func xaAirRaParcopyCycleM2mP(rem any, p0 any, p any, k any) any {
	nx := xaAirRaParcopyReader(rem, alHead(p))
	if ((nx == nil) || (k <= 0)) {
		return true
	} else if (alTruthy(xaAirRaParcopySlotP(alHead(p))) && alTruthy(xaAirRaParcopySlotP(alTail(p)))) {
		return true
	} else if alEqual(alHead(nx), alHead(p0)) {
		return nil
	} else {
		return xaAirRaParcopyCycleM2mP(rem, p0, nx, alWrap((k - 1)))
	}
}

// The first register of `rtmps` (`(reg . free-p)`) that may break the cycle through pending copy `p0` (all pending
// copies lie on simple cycles when none is ready): a free register (no memory move uses it) always, the memory temp
// only for a cycle without a slot-to-slot copy, since only that cycle's copies run while it holds the broken value.
// `m2m` is 'unknown until the cycle is walked; nil when no register may.
func xaAirRaParcopyPickRtmp(rem any, p0 any, rtmps any, m2m any) any {
	if (rtmps == nil) {
		return nil
	} else if alTruthy(alTail(alHead(rtmps))) {
		return alHead(alHead(rtmps))
	} else if alEq(m2m, alSym("unknown")) {
		return xaAirRaParcopyPickRtmp(rem, p0, rtmps, xaAirRaParcopyCycleM2mP(rem, p0, p0, xaListLen(rem)))
	} else if (!alTruthy(m2m)) {
		return alHead(alHead(rtmps))
	} else {
		return xaAirRaParcopyPickRtmp(rem, p0, alTail(rtmps), m2m)
	}
}

// True when a copy of `copies` reads or writes location `loc`.
func xaAirRaParcopyTouchesP(copies any, loc any) any {
	if (copies == nil) {
		return nil
	} else if (alEqual(alHead(alHead(copies)), loc) || alEqual(alTail(alHead(copies)), loc)) {
		return true
	} else {
		return xaAirRaParcopyTouchesP(alTail(copies), loc)
	}
}

// Sequentializes a register-class copy partition by emitting ready moves and breaking remaining cycles with bounded
// steps. The cycle to break is the one through a slot destination when `slot-cycle-tmp` (x64 scratch-slot) is set
// and one exists, else the first pending copy's; its temp is a register of `rtmps` (xa-air-ra-parcopy-pick-rtmp) when
// one may, else `slot-cycle-tmp` at that slot or `cycle-tmp` (A64 x16 while x17 moves mem-to-mem, or fp/simd temps).
func xaAirRaParcopyLoop(rem any, cycleTmp any, memTmp any, slotCycleTmp any, rtmps any, steps any, maxSteps any, acc any) any {
	if (rem == nil) {
		return reverse(acc)
	} else if (steps >= maxSteps) {
		return []any{alSym("err"), "parcopy iteration cap exceeded"}
	} else {
		ready := func() any { if alTruthy(xaAirRaLenLeP(rem, 8)) { return xaAirRaParcopyFindReadyL(rem, rem, nil) }; return xaAirRaParcopyFindReady(rem, xaAirRaParcopySrcCounts(rem, map[any]any{}), nil) }()
		if (!(ready == nil)) {
			p := alHead(ready)
			nrem := alTail(ready)
			return xaAirRaParcopyLoop(
				nrem,
				cycleTmp,
				memTmp,
				slotCycleTmp,
				rtmps,
				alWrap((steps + 1)),
				maxSteps,
				xaAirRaParcopyEmitMov(alHead(p), alTail(p), memTmp, acc),
			)
		} else {
			slotP := func() any { if (slotCycleTmp == nil) { return nil }; return xaAirRaParcopyFindSlotPair(rem) }()
			p0 := func() any { if (slotP == nil) { return alHead(rem) }; return slotP }()
			rt := xaAirRaParcopyPickRtmp(rem, p0, rtmps, alSym("unknown"))
			d0 := alHead(p0)
			ctmp := func() any {
				if (!(rt == nil)) {
					return rt
				} else if (!(slotP == nil)) {
					return slotCycleTmp
				} else {
					return cycleTmp
				}
			}()
			nrem := xaAirRaParcopyRewriteSrc(rem, d0, ctmp, nil)
			acc1 := xaAirRaParcopyEmitMov(ctmp, d0, memTmp, acc)
			return xaAirRaParcopyLoop(
				nrem,
				cycleTmp,
				memTmp,
				slotCycleTmp,
				rtmps,
				alWrap((steps + 1)),
				maxSteps,
				acc1,
			)
		}
	}
}

// Runs the parallel-copy scheduler on one non-empty class partition with a `4*(N+1)` step bound.
func xaAirRaParcopyRunPart(part any, cycleTmp any, memTmp any, slotCycleTmp any, rtmps any) any {
	if (part == nil) {
		return nil
	} else {
		return xaAirRaParcopyLoop(
			part,
			cycleTmp,
			memTmp,
			slotCycleTmp,
			rtmps,
			0,
			alWrap((4 * alWrap((1 + xaListLen(part))))),
			nil,
		)
	}
}

// Top-level parallel-copy resolver without frame facts (xa-air-ra-resolve-parcopy-fp).
func xaAirRaResolveParcopy(copies any, tmpReg any) any {
	return xaAirRaResolveParcopyFp(copies, tmpReg, nil)
}

// Validates, partitions GPR vs FP/SIMD copies and emits mem-to-mem-free moves. x86-64 GPR cycles break through `r11`
// unless a slot-to-slot copy needs it (never through an XMM register: a `val` would lose its GC-root provenance).
// `fpo`, a frame fact of a function without SIMD values (nil: none), is `(list fp-reg)`: scalar FP slot-to-slot copies
// then move through `r11` and FP cycles break through `fp-reg` (the free FP scratch `xmm15`) or `r11`, never through a
// frame slot.
func xaAirRaResolveParcopyFp(copies any, tmpReg any, fpo any) any {
	verr := func() any { if alTruthy(xaAirRaLenLeP(copies, 8)) { return xaAirRaParcopyValidateL(copies, tmpReg, nil) }; return xaAirRaParcopyValidate(copies, tmpReg, map[any]any{}) }()
	if (!(verr == nil)) {
		return verr
	} else {
		filtered := xaAirRaParcopyFilterSelf(copies, nil)
		isA64 := alEqual(tmpReg, "x16")
		scalP := (pairp(fpo) && (!alTruthy(isA64)))
		fpr := func() any {
			if (alTruthy(scalP) &&
				(!(alHead(fpo) == nil)) &&
				(!(alTruthy(xaAirRaParcopyTouchesP(filtered, alHead(fpo)))))) {
				return alHead(fpo)
			} else {
				return nil
			}
		}()
		if (filtered == nil) {
			return nil
		} else if (alTail(filtered) == nil) {
			d := alHead(alHead(filtered))
			s := alTail(alHead(filtered))
			return reverse(
				xaAirRaParcopyEmitMov(
					d,
					s,
					func() any {
						if (!(alTruthy(xaAirRaParcopyFpSimdP(d)) || alTruthy(xaAirRaParcopyFpSimdP(s)))) {
							if alTruthy(isA64) {
								return "x17"
							} else {
								return tmpReg
							}
						} else if (alTruthy(xaAirRaParcopySimdLocP(d)) || alTruthy(xaAirRaParcopySimdLocP(s))) {
							return []any{alSym("simd-tmp2")}
						} else if alTruthy(scalP) {
							return tmpReg
						} else {
							return []any{alSym("fp-tmp2")}
						}
					}(),
					nil,
				),
			)
		} else {
			parts := xaAirRaParcopyPartition(filtered)
			gprPart := nth(0, parts)
			fpSimdPart := nth(1, parts)
			gprMemTmp := func() any { if alTruthy(isA64) { return "x17" }; return tmpReg }()
			gprSlotTmp := func() any { if alTruthy(isA64) { return nil }; return []any{alSym("scratch-slot")} }()
			gprRt := func() any { if alTruthy(isA64) { return nil }; return []any{alCons(tmpReg, nil)} }()
			rGpr := xaAirRaParcopyRunPart(gprPart, tmpReg, gprMemTmp, gprSlotTmp, gprRt)
			if (pairp(rGpr) && alEq(alHead(rGpr), alSym("err"))) {
				return rGpr
			} else {
				hasYmm := xaAirRaParcopyHasYmmP(fpSimdPart)
				hasSimd := xaAirRaParcopyHasSimdP(fpSimdPart)
				scal := alAnd(scalP, func() any { return (!alTruthy(hasSimd)) })
				fpCycleTmp := func() any {
					if alTruthy(hasYmm) {
						return []any{alSym("ymm-tmp")}
					} else if alTruthy(hasSimd) {
						return []any{alSym("simd-tmp")}
					} else {
						return []any{alSym("fp-tmp")}
					}
				}()
				fpMemTmp := func() any {
					if alTruthy(hasSimd) {
						return []any{alSym("simd-tmp2")}
					} else if alTruthy(scal) {
						return tmpReg
					} else {
						return []any{alSym("fp-tmp2")}
					}
				}()
				fpRt := func() any {
					if (!alTruthy(scal)) {
						return nil
					} else if (fpr == nil) {
						return []any{alCons(tmpReg, nil)}
					} else {
						return []any{alCons(fpr, true)}
					}
				}()
				rFpSimd := xaAirRaParcopyRunPart(fpSimdPart, fpCycleTmp, fpMemTmp, nil, fpRt)
				if (pairp(rFpSimd) && alEq(alHead(rFpSimd), alSym("err"))) {
					return rFpSimd
				} else {
					return xaAppendFast(rGpr, rFpSimd)
				}
			}
		}
	}
}

// Result record:
// (vec 'ra-result mode target-name loc-map loc-vec counted-p n-gc-slots
//      saved-roots saved-rawsave saved-fpsave raw-bytes total-frame-bytes
//      scrub-plan parcopies moves order ivinfo save-plan)
// Accessor for the allocator mode (`'full` or `'fast`) recorded in an `ra-result`.
func xaAirRaResMode(r any) any {
	return alVecRef(r, 1)
}

// Accessor for the vreg-ID-to-location map (physical register or stack slot) in an `ra-result`.
func xaAirRaResLocMap(r any) any {
	return alVecRef(r, 3)
}

// Accessor for the dense vreg-index-ordered location vector in an `ra-result`.
func xaAirRaResLocVec(r any) any {
	return alVecRef(r, 4)
}

// Accessor for whether the function requires a GC-counted root frame.
func xaAirRaResCountedP(r any) any {
	return alVecRef(r, 5)
}

// Accessor for the total number of GC root slots (saved roots plus GC spills and alignment padding).
func xaAirRaResNGcSlots(r any) any {
	return alVecRef(r, 6)
}

// Accessor for callee-saved root registers (paired with GC slot indices when counted, bare names otherwise).
func xaAirRaResSavedRoots(r any) any {
	return alVecRef(r, 7)
}

// Accessor for callee-saved raw GPRs that must be preserved in the raw frame area.
func xaAirRaResSavedRawsave(r any) any {
	return alVecRef(r, 8)
}

// Accessor for callee-saved FP registers that must be preserved in the raw frame area.
func xaAirRaResSavedFpsave(r any) any {
	return alVecRef(r, 9)
}

// Accessor for the aligned byte size of the non-GC raw spill and callee-save frame area.
func xaAirRaResRawBytes(r any) any {
	return alVecRef(r, 10)
}

// Accessor for the aligned total stack frame size (GC header + GC slots + raw area).
func xaAirRaResTotalFrameBytes(r any) any {
	return alVecRef(r, 11)
}

// Accessor for the per-`h.arena.exit` list of dead root locations to zero before releasing an arena.
func xaAirRaResScrubPlan(r any) any {
	return alVecRef(r, 12)
}

// Accessor for the resolved per-edge sequentialized move lists for all CFG block arguments.
func xaAirRaResParcopies(r any) any {
	return alVecRef(r, 13)
}

// Accessor for pre/post-instruction constraint fixup, reload, spill, and tied-copy move records.
func xaAirRaResMoves(r any) any {
	return alVecRef(r, 14)
}

// Accessor for the RPO block order used to linearize and allocate the function.
func xaAirRaResOrder(r any) any {
	return alVecRef(r, 15)
}

// Accessor for the `ra-ivinfo` interval and instruction metadata bundle.
func xaAirRaResIvinfo(r any) any {
	return alVecRef(r, 16)
}

// Accessor for the cold-safepoint save plan `((pos (reg save-loc rk) ...) ...)` (ascending positions; nil if none).
func xaAirRaResSavePlan(r any) any {
	if (alLen(r) > 17) {
		return alVecRef(r, 17)
	} else {
		return nil
	}
}

// Returns true if a location is a GC-traced stack slot `(gc-slot idx)`.
func xaAirRaGcSlotP(loc any) any {
	return (pairp(loc) && alEq(alHead(loc), alSym("gc-slot")))
}

// Returns true if a location is an untraced raw stack slot `(raw-slot idx)`.
func xaAirRaRawSlotP(loc any) any {
	return (pairp(loc) && alEq(alHead(loc), alSym("raw-slot")))
}

// Returns true if a location is either a GC stack slot or a raw stack slot.
func xaAirRaAnySlotP(loc any) any {
	return alOr(xaAirRaGcSlotP(loc), func() any { return xaAirRaRawSlotP(loc) })
}

// Flag-liveness checks:
// pre-inst moves (reload, fixup-in, tied-copy) at ipos: fstart < ipos <= fend
// post-inst moves (spill, fixup-out) at dpos: fstart < dpos < fend
func xaAirRaInFlagPreP(pos any, flagRanges any) any {
	if (flagRanges == nil) {
		return nil
	} else if alTruthy(func() any {
		fr := alHead(flagRanges)
		return ((alHead(fr) < pos) && (pos <= alTail(fr)))
	}()) {
		return true
	} else {
		return xaAirRaInFlagPreP(pos, alTail(flagRanges))
	}
}

// Checks via linear scan whether a post-instruction move at `pos` lies strictly inside any live condition-flag range.
func xaAirRaInFlagPostP(pos any, flagRanges any) any {
	if (flagRanges == nil) {
		return nil
	} else if alTruthy(func() any {
		fr := alHead(flagRanges)
		return ((alHead(fr) < pos) && (pos < alTail(fr)))
	}()) {
		return true
	} else {
		return xaAirRaInFlagPostP(pos, alTail(flagRanges))
	}
}

// Advances a sorted flag-range cursor past ranges that ended strictly before `pos` for amortized-O(1) queries.
func xaAirRaAdvanceFr(pos any, frs any) any {
	if (pairp(frs) && (alTail(alHead(frs)) < pos)) {
		return xaAirRaAdvanceFr(pos, alTail(frs))
	} else {
		return frs
	}
}

// Fast sorted-cursor flag-liveness test (`fstart < pos <= fend`) for pre-instruction moves.
func xaAirRaInFlagPreSortedP(pos any, frs any) any {
	if (frs == nil) {
		return nil
	} else {
		fr := alHead(frs)
		if (alHead(fr) >= pos) {
			return nil
		} else if (pos <= alTail(fr)) {
			return true
		} else {
			return xaAirRaInFlagPreSortedP(pos, alTail(frs))
		}
	}
}

// Fast sorted-cursor flag-liveness test (`fstart < pos < fend`) for post-instruction moves.
func xaAirRaInFlagPostSortedP(pos any, frs any) any {
	if (frs == nil) {
		return nil
	} else {
		fr := alHead(frs)
		if (alHead(fr) >= pos) {
			return nil
		} else if (pos < alTail(fr)) {
			return true
		} else {
			return xaAirRaInFlagPostSortedP(pos, alTail(frs))
		}
	}
}

// Build compact clobber structure: (vec target call-sp-vec explicit-clob-map)
// Calls and default safepoints (safepoints without explicit clobbers) share one sorted vector
// for all scratch+fp regs instead of duplicating & sorting 24+ times per function.
func xaAirRaClobAddRegs(regs any, pos any, cmap any) any {
	if (regs == nil) {
		return cmap
	} else {
		r := alHead(regs)
		cur := alGet(cmap, r)
		return xaAirRaClobAddRegs(alTail(regs), pos, alPut(cmap, r, alCons(pos, cur)))
	}
}

// Records instruction-specific clobber lists and tracks which positions supplied explicit clobbers.
func xaAirRaClobAddExplicit(clobList any, tgtAll any, allPtr any, allPos any, cmap any, posM any) any {
	if (clobList == nil) {
		return []any{cmap, posM, reverse(allPos)}
	} else {
		it := alHead(clobList)
		pos := alHead(it)
		regs := alTail(it)
		if ((!(allPtr == nil)) && alEq(regs, allPtr)) {
			return xaAirRaClobAddExplicit(
				alTail(clobList),
				tgtAll,
				allPtr,
				alCons(pos, allPos),
				cmap,
				alPut(posM, pos, true),
			)
		} else if alEqual(regs, tgtAll) {
			return xaAirRaClobAddExplicit(
				alTail(clobList),
				tgtAll,
				regs,
				alCons(pos, allPos),
				cmap,
				alPut(posM, pos, true),
			)
		} else {
			return xaAirRaClobAddExplicit(
				alTail(clobList),
				tgtAll,
				allPtr,
				allPos,
				xaAirRaClobAddRegs(regs, pos, cmap),
				alPut(posM, pos, true),
			)
		}
	}
}

// Applies default caller-saved clobbers at safepoints that did not declare an explicit clobber list.
func xaAirRaClobFilterSps(sps any, explicitPosM any, acc any) any {
	if (sps == nil) {
		return reverse(acc)
	} else {
		p := alHead(sps)
		if alHas(explicitPosM, p) {
			return xaAirRaClobFilterSps(alTail(sps), explicitPosM, acc)
		} else {
			return xaAirRaClobFilterSps(alTail(sps), explicitPosM, alCons(p, acc))
		}
	}
}

// Checks whether an integer list is already strictly ascending after `prev`.
func xaAirRaStrictAscLoop(xs any, prev any) any {
	if (xs == nil) {
		return true
	} else if (alHead(xs) <= prev) {
		return nil
	} else {
		return xaAirRaStrictAscLoop(alTail(xs), alHead(xs))
	}
}

// Normalizes an integer list into a strictly ascending sorted set, returning it unchanged when already canonical.
func xaAirRaEnsureIset(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return xs
	} else if alTruthy(xaAirRaStrictAscLoop(alTail(xs), alHead(xs))) {
		return xs
	} else {
		return xaAirRaIsetFromList(xs)
	}
}

// Sorts, deduplicates, and converts each register's clobber positions into a binary-searchable vector.
func xaAirRaClobFinalizeRegs(regs any, cmap any, out any) any {
	if (regs == nil) {
		return out
	} else {
		r := alHead(regs)
		h := alGet(cmap, r)
		if (h == nil) {
			return xaAirRaClobFinalizeRegs(alTail(regs), cmap, out)
		} else {
			sorted := xaAirRaIsetFromList(h)
			return xaAirRaClobFinalizeRegs(alTail(regs), cmap, alPut(out, r, xaAirListToVec(sorted)))
		}
	}
}

// Builds the per-physical-register sorted clobber position table from calls, safepoints, and explicit clobbers.
func xaAirRaBuildClobMap(target any, safepoints any, calls any, clobList any) any {
	hasExp := (!(clobList == nil))
	tgtAll := xaAirRaTgtAllCaller(target)
	er := func() any { if alTruthy(hasExp) { return xaAirRaClobAddExplicit(clobList, tgtAll, nil, nil, map[any]any{}, map[any]any{}) }; return []any{map[any]any{}, map[any]any{}, nil} }()
	expRaw := nth(0, er)
	expPosM := nth(1, er)
	allPos := nth(2, er)
	defSps := func() any { if alTruthy(hasExp) { return xaAirRaClobFilterSps(safepoints, expPosM, nil) }; return safepoints }()
	csp0 := xaAirRaIsetUnion(xaAirRaEnsureIset(calls), xaAirRaEnsureIset(defSps))
	cspList := func() any { if (allPos == nil) { return csp0 }; return xaAirRaIsetUnion(csp0, xaAirRaEnsureIset(allPos)) }()
	cspVec := func() any { if (cspList == nil) { return nil }; return xaAirListToVec(cspList) }()
	expOut := func() any { if (alLen(expRaw) == 0) { return map[any]any{} }; return xaAirRaClobFinalizeRegs(mapKeys(expRaw), expRaw, map[any]any{}) }()
	return []any{target, cspVec, expOut}
}

// Groups soft fixed-operand uses `(reg pos . vid)` (latest first) into `reg -> ((pos . vid) ...)` lists in ascending
// position order.
func xaAirRaSoftGroup(evs any, m any) any {
	if (evs == nil) {
		return m
	} else {
		ev := alHead(evs)
		r := alHead(ev)
		return xaAirRaSoftGroup(alTail(evs), alPut(m, r, alCons(alTail(ev), alGet(m, r))))
	}
}

// Extends a clobber structure with the soft fixed-operand map built from the interval walk's soft uses `soft-l`
// (element 3; unchanged when there is none).
func xaAirRaClobMapWithSoft(clobMap any, softL any) any {
	if (softL == nil) {
		return clobMap
	} else {
		return []any{
			alVecRef(clobMap, 0),
			alVecRef(clobMap, 1),
			alVecRef(clobMap, 2),
			xaAirRaSoftGroup(softL, map[any]any{}),
		}
	}
}

// Tests via binary search whether physical register `preg` is clobbered strictly inside live interval `(s, e)`.
func xaAirRaRegClobberedP(preg any, s any, e any, clobMap any) any {
	if (s < 0) {
		return nil
	} else {
		tgt := alVecRef(clobMap, 0)
		cspV := alVecRef(clobMap, 1)
		expM := alVecRef(clobMap, 2)
		if ((!(cspV == nil)) &&
			(alTruthy(xaAirRaTgtIsScratchP(tgt, preg)) || alTruthy(xaAirRaTgtIsFpP(tgt, preg))) &&
			alTruthy(xaAirRaVecAnyBetweenP(cspV, s, e))) {
			return true
		} else if (alLen(expM) == 0) {
			return nil
		} else {
			v := alGet(expM, preg)
			if (v == nil) {
				return nil
			} else {
				return xaAirRaVecAnyBetweenP(v, s, e)
			}
		}
	}
}

// Walks crossed positions `ps`: a call or default safepoint (in `csp-v`) clobbers every scratch/FP register (`all-p`),
// an explicit clobber list only the registers indexed in `ev`.
func xaAirRaRegClobberedAtLoop(ps any, allP any, cspV any, ev any) any {
	if (ps == nil) {
		return nil
	} else if (alTruthy(allP) && alTruthy(xaAirRaVecHasP(cspV, alHead(ps)))) {
		return true
	} else if ((!(ev == nil)) && alTruthy(xaAirRaVecHasP(ev, alHead(ps)))) {
		return true
	} else {
		return xaAirRaRegClobberedAtLoop(alTail(ps), allP, cspV, ev)
	}
}

// True when physical register `preg` is clobbered at any of the positions in `ps`.
func xaAirRaRegClobberedAtP(preg any, ps any, clobMap any) any {
	if (ps == nil) {
		return nil
	} else {
		tgt := alVecRef(clobMap, 0)
		cspV := alVecRef(clobMap, 1)
		expM := alVecRef(clobMap, 2)
		allP := alAnd(
			(!(cspV == nil)),
			func() any {
				return alOr(xaAirRaTgtIsScratchP(tgt, preg), func() any { return xaAirRaTgtIsFpP(tgt, preg) })
			},
		)
		return xaAirRaRegClobberedAtLoop(
			ps,
			allP,
			cspV,
			func() any { if (alLen(expM) == 0) { return nil }; return alGet(expM, preg) }(),
		)
	}
}

// True when `preg` is clobbered by an instruction interval `iv` is live across: its hole-aware crossed positions when
// known, else any clobber strictly inside its linear span.
func xaAirRaIvClobberedP(preg any, iv any, clobMap any) any {
	xp := xaAirRaIvXp(iv)
	if alEq(xp, alSym("span")) {
		return xaAirRaRegClobberedP(preg, alVecRef(iv, 2), alVecRef(iv, 3), clobMap)
	} else {
		return xaAirRaRegClobberedAtP(preg, xp, clobMap)
	}
}

// True when two ascending closed range lists `((lo . hi) ...)` share a position.
func xaAirRaRangesMeetP(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else if (alTail(alHead(a)) < alHead(alHead(b))) {
		return xaAirRaRangesMeetP(alTail(a), b)
	} else if (alTail(alHead(b)) < alHead(alHead(a))) {
		return xaAirRaRangesMeetP(a, alTail(b))
	} else {
		return true
	}
}

// True when ascending range list `a` intersects single closed range `[lo, hi]`.
func xaAirRaRangesMeet1P(a any, lo any, hi any) any {
	if (a == nil) {
		return nil
	} else if (alTail(alHead(a)) < lo) {
		return xaAirRaRangesMeet1P(alTail(a), lo, hi)
	} else if (alHead(alHead(a)) <= hi) {
		return true
	} else {
		return nil
	}
}

// Fast-path occupancy fit check for a single closed range `[lo, hi]`.
func xaAirRaLxFits1P(occ any, lo any, hi any) any {
	if (occ == nil) {
		return true
	} else {
		e0 := alHead(occ)
		oend := alHead(e0)
		if (oend < lo) {
			return xaAirRaLxFits1P(alTail(occ), lo, hi)
		} else {
			ors := alHead(alTail(e0))
			if (alTail(ors) == nil) {
				if (alHead(alHead(ors)) <= hi) {
					return nil
				} else {
					return xaAirRaLxFits1P(alTail(occ), lo, hi)
				}
			} else if alTruthy(xaAirRaRangesMeet1P(ors, lo, hi)) {
				return nil
			} else {
				return xaAirRaLxFits1P(alTail(occ), lo, hi)
			}
		}
	}
}

// True when no unexpired occupant in `occ` has a live range meeting the ranges `rs` of an interval starting at `s`.
func xaAirRaLxFitsP(occ any, rs any, s any) any {
	if (occ == nil) {
		return true
	} else if (pairp(rs) && (alTail(rs) == nil)) {
		return xaAirRaLxFits1P(occ, alHead(alHead(rs)), alTail(alHead(rs)))
	} else if ((alHead(alHead(occ)) >= s) && alTruthy(xaAirRaRangesMeetP(alHead(alTail(alHead(occ))), rs))) {
		return nil
	} else {
		return xaAirRaLxFitsP(alTail(occ), rs, s)
	}
}

// True when every unexpired occupant of `occ` whose ranges meet `rs` belongs to copy class `cls` (it holds the same bits).
func xaAirRaLxFitsClassP(occ any, rs any, s any, cls any) any {
	if (occ == nil) {
		return true
	} else if ((alHead(alHead(occ)) >= s) &&
		(!(xaAirRaIvClass(alTail(alTail(alHead(occ)))) == cls)) &&
		alTruthy(xaAirRaRangesMeetP(alHead(alTail(alHead(occ))), rs))) {
		return nil
	} else {
		return xaAirRaLxFitsClassP(alTail(occ), rs, s, cls)
	}
}

// True when pure copy `iv` may take its source's register (occupancy `occ`): it crosses no call, safepoint, or cold
// safepoint (explicit arithmetic clobbers are excluded by `cm` at the caller) and conflicts only with its copy class.
func xaAirRaLxCopyFitsP(occ any, iv any, rs any, s any) any {
	r := xaAirRaIvCroot(iv)
	return alAnd(
		(!(r == nil)),
		func() any {
			return alAnd(
				(alVecRef(iv, 4) == nil),
				func() any {
					return alAnd(
						(!(alEq(xaAirRaIvXp(iv), alSym("csp")))),
						func() any {
							return xaAirRaLxFitsClassP(occ, rs, s, r)
						},
					)
				},
			)
		},
	)
}

// Unexpired occupants (span end at or after `s`) of an occupancy list (reversed).
func xaAirRaOccLive(occ any, s any, acc any) any {
	if (occ == nil) {
		return acc
	} else if (alHead(alHead(occ)) < s) {
		return xaAirRaOccLive(alTail(occ), s, acc)
	} else if ((acc == nil) && (alTail(occ) == nil)) {
		return occ
	} else {
		return xaAirRaOccLive(alTail(occ), s, alCons(alHead(occ), acc))
	}
}

// Returns nil for no conflict, the only conflicting occupancy record, or 'many. Eviction can never
// take a second conflicting occupant, so stop there instead of materializing and traversing a list.
// local
func xaAirRaLxConflict(occ any, rs any, s any, first any) any {
	if (occ == nil) {
		return first
	} else if ((alHead(alHead(occ)) >= s) && alTruthy(xaAirRaRangesMeetP(alHead(alTail(alHead(occ))), rs))) {
		if (first == nil) {
			return xaAirRaLxConflict(alTail(occ), rs, s, alHead(occ))
		} else {
			return alSym("many")
		}
	} else {
		return xaAirRaLxConflict(alTail(occ), rs, s, first)
	}
}

// Occupancy list without the entry `ent` (identity), reversed.
func xaAirRaOccDrop(occ any, ent any, acc any) any {
	if (occ == nil) {
		return acc
	} else if alEq(alHead(occ), ent) {
		return xaAirRaOccDrop(alTail(occ), ent, acc)
	} else {
		return xaAirRaOccDrop(alTail(occ), ent, alCons(alHead(occ), acc))
	}
}

// True when an ascending `(pos . vid)` list holds a position strictly inside a range of `rs` that belongs to another vreg.
func xaAirRaSoftHitP(ps any, vid any, rs any) any {
	if ((ps == nil) || (rs == nil)) {
		return nil
	} else if (alTail(alHead(rs)) <= alHead(alHead(ps))) {
		return xaAirRaSoftHitP(ps, vid, alTail(rs))
	} else if (alHead(alHead(rs)) >= alHead(alHead(ps))) {
		return xaAirRaSoftHitP(alTail(ps), vid, rs)
	} else if (alTail(alHead(ps)) == vid) {
		return xaAirRaSoftHitP(alTail(ps), vid, rs)
	} else {
		return true
	}
}

// First register of index list `cands` that interval `vid` (ranges `rs`, start `s`, clobber mask `cm`) fits in and is
// unclobbered at, skipping soft fixed-operand clobbers (a variable shift count in rcx: the backend saves and restores
// that register around the instruction) when `softv` (index -> ascending `(pos . vid)` list) is given; -1 if none.
func xaAirRaLxFreePass(cands any, active any, rs any, s any, cm any, softv any, vid any) any {
	if (cands == nil) {
		return -1
	} else {
		i := alHead(cands)
		if (((cm & alWrap(alShl(1, i))) == 0) &&
			alTruthy(func() any {
				occ := alVecRef(active, i)
				return alOr((occ == nil), func() any { return xaAirRaLxFitsP(occ, rs, s) })
			}()) &&
			((softv == nil) ||
				alTruthy(func() any {
					ps := alVecRef(softv, i)
					return ((ps == nil) || (!(alTruthy(xaAirRaSoftHitP(ps, vid, rs)))))
				}()))) {
			return i
		} else {
			return xaAirRaLxFreePass(alTail(cands), active, rs, s, cm, softv, vid)
		}
	}
}

// Free candidate register index for an interval, preferring one without soft fixed-operand clobbers; -1 if none.
func xaAirRaLxPickFree(cands any, active any, rs any, s any, cm any, softv any, vid any) any {
	if (softv == nil) {
		return xaAirRaLxFreePass(cands, active, rs, s, cm, nil, vid)
	} else {
		i := xaAirRaLxFreePass(cands, active, rs, s, cm, softv, vid)
		if (i < 0) {
			return xaAirRaLxFreePass(cands, active, rs, s, cm, nil, vid)
		} else {
			return i
		}
	}
}

// Lazy-deletion expiration for a hole-aware spill bank `#(act free nx end-m occ-m arid-m)`: moves slots whose
// current `end-m` ended strictly before `s` to `free` (marking `end-m = -2` and clearing `occ-m`/`arid-m`).
// local
func xaAirRaSbExpire(act any, free any, nx int64, endM any, occM any, aridM any, s int64) any {
	if ((act == nil) || (xaAirRaHeapMinKey(act) >= s)) {
		return []any{act, free, nx, endM, occM, aridM}
	} else {
		k := xaAirRaHeapMinKey(act)
		slot := xaAirRaHeapMinVal(act)
		act1 := xaAirRaHeapPop(act)
		cur := alGet(endM, slot)
		if (numberp(cur) && (cur == k)) {
			return xaAirRaSbExpire(
				act1,
				xaAirRaHeapPush(free, slot, slot),
				nx,
				alPut(endM, slot, -2),
				alDel(occM, slot),
				alDel(aridM, slot),
				s,
			)
		} else {
			return xaAirRaSbExpire(act1, free, nx, endM, occM, aridM, s)
		}
	}
}

// Pops the lowest-index still-free (`end-m == -2`) slot from `free`, skipping entries already taken by coalescing.
// local
func xaAirRaSbPopFree(free any, endM any) any {
	if (free == nil) {
		return alCons(-1, nil)
	} else {
		slot := xaAirRaHeapMinVal(free)
		f1 := xaAirRaHeapPop(free)
		if alEqual(alGet(endM, slot), -2) {
			return alCons(slot, f1)
		} else {
			return xaAirRaSbPopFree(f1, endM)
		}
	}
}

// Commits spilled interval `iv` (ranges `rs`, `[s, e]`, arena-born `arid-p`) into `slot` of bank `bk`; returns `(slot . bk1)`.
// local
func xaAirRaSbCommit(bk any, slot int64, iv any, rs any, s int64, e int64, aridP any) any {
	act := alVecRef(bk, 0)
	free := alVecRef(bk, 1)
	nx := alVecRef(bk, 2)
	endM := alVecRef(bk, 3)
	occM := alVecRef(bk, 4)
	aridM := alVecRef(bk, 5)
	oe0 := alGet(endM, slot)
	oe := func() any { if numberp(oe0) { return oe0 }; return -2 }()
	ne := func() any { if ((oe == -2) || (e > oe)) { return e }; return oe }()
	act1 := func() any { if ((oe == -2) || (ne > oe)) { return xaAirRaHeapPush(act, ne, slot) }; return act }()
	occ0 := func() any { if ((oe == -2) || (s < 0)) { return nil }; return xaAirRaOccLive(alGet(occM, slot), s, nil) }()
	occ1 := func() any { if (s < 0) { return occM }; return alPut(occM, slot, alCons(alCons(e, alCons(rs, iv)), occ0)) }()
	return alCons(slot, []any{
		act1,
		free,
		func() any { if (slot >= nx) { return alWrap((slot + 1)) }; return nx }(),
		alPut(endM, slot, ne),
		occ1,
		func() any { if alTruthy(aridP) { return alPut(aridM, slot, true) }; return aridM }(),
	})
}

// Finds an already-assigned same-bank spill slot among edge-copy partners `ps` whose ranges do not meet `rs`, or -1.
// local
func xaAirRaSbPartner(ps any, locs any, gcP any, rs any, s int64, endM any, occM any, aridM any) int64 {
	if (ps == nil) {
		return -1
	} else {
		pl := alGet(locs, alHead(ps))
		same := func() any { if alTruthy(gcP) { return xaAirRaGcSlotP(pl) }; return xaAirRaRawSlotP(pl) }()
		slot := func() any { if alTruthy(same) { return nth(1, pl) }; return -1 }()
		oe := func() any { if (slot >= 0) { return alGet(endM, slot) }; return nil }()
		ok := alAnd(
			(slot >= 0),
			func() any {
				return alOr(
					alEqual(oe, -2),
					func() any {
						return alAnd(
							gcP,
							func() any {
								return alAnd((!(alHas(aridM, slot))), func() any { return xaAirRaLxFitsP(alGet(occM, slot), rs, s) })
							},
						)
					},
				)
			},
		)
		if alTruthy(ok) {
			return slot
		} else {
			return xaAirRaSbPartner(alTail(ps), locs, gcP, rs, s, endM, occM, aridM)
		}
	}
}

// Scans active GC slots `[i, lim)` for a dead-interval lifetime-hole fit (disjoint ranges), or -1.
// local
func xaAirRaSbHole(i int64, lim int64, gcP any, rs any, s int64, occM any, aridM any) int64 {
	if ((!alTruthy(gcP)) || (i >= lim)) {
		return -1
	} else if ((!(alHas(aridM, i))) && alTruthy(xaAirRaLxFitsP(alGet(occM, i), rs, s))) {
		return i
	} else {
		return xaAirRaSbHole(alWrap((i + 1)), lim, gcP, rs, s, occM, aridM)
	}
}

// Allocates a same-bank spill slot: optional partner coalescing, expired-slot reuse, optional bounded hole reuse, or fresh.
// local
func xaAirRaSbAlloc(bk any, iv any, rs any, s int64, e int64, gcP any, locs any, holeOk any) any {
	aridP := alAnd(gcP, func() any { return ((alLen(iv) > 8) && (!(alVecRef(iv, 8) == nil))) })
	bk1 := xaAirRaSbExpire(
		alVecRef(bk, 0),
		alVecRef(bk, 1),
		alVecRef(bk, 2),
		alVecRef(bk, 3),
		alVecRef(bk, 4),
		alVecRef(bk, 5),
		s,
	)
	nx := alVecRef(bk1, 2)
	endM := alVecRef(bk1, 3)
	occM := alVecRef(bk1, 4)
	aridM := alVecRef(bk1, 5)
	p0 := func() any { if ((!alTruthy(holeOk)) || (s < 0) || alTruthy(aridP)) { return -1 }; return xaAirRaSbPartner(xaAirRaIvEin(iv), locs, gcP, rs, s, endM, occM, aridM) }()
	ps := func() any { if ((!alTruthy(holeOk)) || (p0 >= 0) || (s < 0) || alTruthy(aridP)) { return p0 }; return xaAirRaSbPartner(xaAirRaIvEout(iv), locs, gcP, rs, s, endM, occM, aridM) }()
	if (ps >= 0) {
		return xaAirRaSbCommit(bk1, ps, iv, rs, s, e, aridP)
	} else {
		pf := xaAirRaSbPopFree(alVecRef(bk1, 1), endM)
		fs := alHead(pf)
		bk2 := []any{alVecRef(bk1, 0), alTail(pf), nx, endM, occM, aridM}
		if (fs >= 0) {
			return xaAirRaSbCommit(bk2, fs, iv, rs, s, e, aridP)
		} else {
			hs := func() any { if ((!alTruthy(holeOk)) || (s < 0) || alTruthy(aridP) || (nx <= 0)) { return -1 }; return xaAirRaSbHole(0, xaAirRaMin2(nx, 32), gcP, rs, s, occM, aridM) }()
			return xaAirRaSbCommit(
				bk2,
				func() any { if (hs >= 0) { return hs }; return nx }(),
				iv,
				rs,
				s,
				e,
				aridP,
			)
		}
	}
}

// Copy-class spill-bank key `(cls . bank)` for non-SIMD spilled intervals that may safely share one stack slot
// (unconditionally skips intervals crossing any safepoint or `'csp` to satisfy `xa-air-ra-chk-coloc` in both GC
// and `nogc` functions, and separates `'gc`/`'raw` banks when `allow-gc-p` is set).
// local
func xaAirRaSpillCcKey(iv any, allowGcP any) any {
	rk := xaAirRaRepKind(alVecRef(iv, 1))
	if (alEq(rk, alSym("simd")) || (alLen(iv) < 6)) {
		return nil
	} else if (alTruthy(alVecRef(iv, 4)) || alEq(xaAirRaIvXp(iv), alSym("csp"))) {
		return nil
	} else {
		return alCons(xaAirRaIvClass(iv), func() any { if (alTruthy(allowGcP) && alEq(rk, alSym("val"))) { return alSym("gc") }; return alSym("raw") }())
	}
}

// Precompute `(max-end . multi-p)` per `(cls . bank)` so multi-member copy classes reserve their full `[s, e_cls]`
// span while single-member intervals keep their exact hole-aware live ranges for dead-interval slot reuse.
// local
func xaAirRaSpillCcEnds(ivs any, allowGcP any, acc any) any {
	if (ivs == nil) {
		return acc
	} else {
		iv := alHead(ivs)
		k := xaAirRaSpillCcKey(iv, allowGcP)
		e := alVecRef(iv, 3)
		cur := func() any { if (k == nil) { return nil }; return alGet(acc, k) }()
		return xaAirRaSpillCcEnds(
			alTail(ivs),
			allowGcP,
			func() any {
				if (k == nil) {
					return acc
				} else if (cur == nil) {
					return alPut(acc, k, alCons(e, nil))
				} else {
					return alPut(acc, k, alCons(func() any { if (e > alHead(cur)) { return e }; return alHead(cur) }(), true))
				}
			}(),
		)
	}
}

// Pack spill homes by strictly separated GC/raw banks with optional partner/hole reuse, expired reuse, and copy-class sharing.
func xaAirRaPackSpillSlots(ivs any, allowGcP any, locs any, gbk any, rbk any, sizes any, cends any, cslots any, holeOk any) any {
	if (ivs == nil) {
		return []any{locs, alVecRef(gbk, 2), alVecRef(rbk, 2), sizes}
	} else {
		iv := alHead(ivs)
		vid := alVecRef(iv, 0)
		rk := xaAirRaRepKind(alVecRef(iv, 1))
		s := alVecRef(iv, 2)
		ck0 := xaAirRaSpillCcKey(iv, allowGcP)
		ce := func() any { if (ck0 == nil) { return nil }; return alGet(cends, ck0) }()
		ck := func() any { if (pairp(ce) && alTruthy(alTail(ce))) { return ck0 }; return nil }()
		hit := func() any { if (ck == nil) { return nil }; return alGet(cslots, ck) }()
		if (!(hit == nil)) {
			return xaAirRaPackSpillSlots(
				alTail(ivs),
				allowGcP,
				alPut(locs, vid, hit),
				gbk,
				rbk,
				sizes,
				cends,
				cslots,
				holeOk,
			)
		} else {
			e0 := alVecRef(iv, 3)
			e := func() any { if (ck == nil) { return e0 }; return alHead(ce) }()
			rs := func() any { if (ck == nil) { return xaAirRaIvRanges(iv) }; return []any{alCons(s, e)} }()
			if (alTruthy(allowGcP) && alEq(rk, alSym("val"))) {
				a := xaAirRaSbAlloc(gbk, iv, rs, s, e, true, locs, holeOk)
				loc := []any{alSym("gc-slot"), alHead(a)}
				return xaAirRaPackSpillSlots(
					alTail(ivs),
					allowGcP,
					alPut(locs, vid, loc),
					alTail(a),
					rbk,
					sizes,
					cends,
					func() any { if (ck == nil) { return cslots }; return alPut(cslots, ck, loc) }(),
					holeOk,
				)
			} else {
				a := xaAirRaSbAlloc(rbk, iv, rs, s, e, nil, locs, holeOk)
				slot := alHead(a)
				loc := []any{alSym("raw-slot"), slot}
				return xaAirRaPackSpillSlots(
					alTail(ivs),
					allowGcP,
					alPut(locs, vid, loc),
					gbk,
					alTail(a),
					func() any { if alEq(rk, alSym("simd")) { return alPut(sizes, slot, 16) }; return sizes }(),
					cends,
					func() any { if (ck == nil) { return cslots }; return alPut(cslots, ck, loc) }(),
					holeOk,
				)
			}
		}
	}
}

// Build the final spill map with optional hole/partner reuse (`hole-ok = nil` on AArch64 to preserve `[A-CSP]` anchor proofs).
func xaAirRaLxSpillHomesOpt(st any, allowGcP any, holeOk any) any {
	spills := alVecRef(st, 2)
	locs := alVecRef(st, 0)
	if (spills == nil) {
		return []any{locs, 0, 0, map[any]any{}}
	} else {
		sorted := xaAirRaSort(spills, alSym("iv-start"))
		cends := xaAirRaSpillCcEnds(sorted, allowGcP, map[any]any{})
		ebk := []any{nil, nil, 0, map[any]any{}, map[any]any{}, map[any]any{}}
		return xaAirRaPackSpillSlots(
			sorted,
			allowGcP,
			locs,
			ebk,
			ebk,
			map[any]any{},
			cends,
			map[any]any{},
			holeOk,
		)
	}
}

// Build the final spill map with hole/partner reuse enabled (default x86-64/Wasm32 and selftests).
func xaAirRaLxSpillHomes(st any, allowGcP any) any {
	return xaAirRaLxSpillHomesOpt(st, allowGcP, true)
}

// Unit selftest for hole-aware GC spill reuse, GC/raw isolation, copy-class hull guard, cold eviction, and bucket verifier.
func xaAirRaSpillReuseSelftest() any {
	h0 := []any{
		0,
		"val",
		0,
		50,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{alCons(0, 10), alCons(40, 50)},
		nil,
	}
	h1 := []any{
		1,
		"val",
		15,
		30,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{alCons(15, 30)},
		nil,
	}
	h2 := []any{
		2,
		"i64",
		15,
		30,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{alCons(15, 30)},
		nil,
	}
	r1 := xaAirRaLxSpillHomes([]any{map[any]any{}, nil, []any{h0, h1, h2}, nil, 0}, true)
	c1 := []any{
		1,
		"val",
		20,
		30,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{alCons(20, 30)},
		0,
	}
	c2 := []any{
		2,
		"val",
		15,
		35,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{alCons(15, 35)},
		nil,
	}
	r2 := xaAirRaLxSpillHomes([]any{map[any]any{}, nil, []any{h0, c1, c2}, nil, 0}, true)
	wm90 := alPut(map[any]any{}, 0, 90)
	wm100 := alPut(map[any]any{}, 0, 100)
	eSh := alCons(29, alCons([]any{alCons(10, 29)}, []any{0, "i64", 10, 29, nil}))
	eLg := alCons(209, alCons([]any{alCons(10, 209)}, []any{0, "i64", 10, 209, nil}))
	ePtr := alCons(29, alCons([]any{alCons(10, 29)}, []any{0, "ptr", 10, 29, nil}))
	dSh := xaAirRaEvictOneW(eSh, 10, 500, 200, 1000, 200, wm90)
	dLg := xaAirRaEvictOneW(eLg, 10, 500, 200, 1000, 200, wm90)
	dNo := xaAirRaEvictOneW(eSh, 10, 500, 200, 1000, 200, wm100)
	dPt := xaAirRaEvictOneW(ePtr, 10, 500, 200, 1000, 200, wm90)
	ov := []any{
		3,
		"i64",
		35,
		45,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{alCons(35, 45)},
		nil,
	}
	tc := []any{
		4,
		"i64",
		50,
		60,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{alCons(50, 60)},
		nil,
	}
	return []any{
		((alVecRef(r1, 1) == 1) &&
			(alVecRef(r1, 2) == 1) &&
			alEqual(alGet(alVecRef(r1, 0), 0), []any{alSym("gc-slot"), 0}) &&
			alEqual(alGet(alVecRef(r1, 0), 1), []any{alSym("gc-slot"), 0}) &&
			alEqual(alGet(alVecRef(r1, 0), 2), []any{alSym("raw-slot"), 0})),
		((alVecRef(r2, 1) == 2) &&
			(alVecRef(r2, 2) == 0) &&
			alEqual(alGet(alVecRef(r2, 0), 0), []any{alSym("gc-slot"), 0}) &&
			alEqual(alGet(alVecRef(r2, 0), 1), []any{alSym("gc-slot"), 0}) &&
			alEqual(alGet(alVecRef(r2, 0), 2), []any{alSym("gc-slot"), 1})),
		((dLg > 0) &&
			(dSh > dLg) &&
			(dNo == -1) &&
			(dPt == -1) &&
			(xaAirRaChkBucketSorted([]any{h0, h1}, nil, []any{alSym("raw-slot"), 0}, map[any]any{}, nil, nil) == nil) &&
			pairp(xaAirRaChkBucketSorted([]any{h0, ov}, nil, []any{alSym("raw-slot"), 0}, map[any]any{}, nil, nil)) &&
			pairp(xaAirRaChkBucketSorted([]any{h0, tc}, nil, []any{alSym("raw-slot"), 0}, map[any]any{}, nil, nil)) &&
			(xaAirRaChkBucketSorted(
				[]any{h0, tc},
				nil,
				[]any{alSym("raw-slot"), 0},
				alPut(map[any]any{}, alCons(4, 0), true),
				nil,
				nil,
			) == nil)),
	}
}

// Adds `delta` to `vid`'s accumulated spill weight in `wm`.
func xaAirRaWAdd(vid any, delta any, wm any) any {
	cur := alGet(wm, vid)
	return alPut(wm, vid, func() any { if (cur == nil) { return delta }; return alWrap((cur + delta)) }())
}

// Adds `delta` spill weight for every operand vreg in `opnds`.
func xaAirRaWOpnds(opnds any, delta any, wm any) any {
	if (opnds == nil) {
		return wm
	} else {
		return xaAirRaWOpnds(alTail(opnds), delta, xaAirRaWAdd(alVecRef(alHead(opnds), 1), delta, wm))
	}
}

// Adds `delta` spill weight for every vreg ID in `vids`.
func xaAirRaWVids(vids any, delta any, wm any) any {
	if (vids == nil) {
		return wm
	} else {
		return xaAirRaWVids(alTail(vids), delta, xaAirRaWAdd(alHead(vids), delta, wm))
	}
}

// Adds `delta` spill weight for source and destination vregs of edge-copy pairs; a self-copy (a loop-invariant value
// passed back unchanged) emits no move and adds nothing.
func xaAirRaWEcPairs(pairs any, delta any, wm any) any {
	if (pairs == nil) {
		return wm
	} else {
		p := alHead(pairs)
		return xaAirRaWEcPairs(
			alTail(pairs),
			delta,
			func() any { if (alHead(p) == alTail(p)) { return wm }; return xaAirRaWAdd(alHead(p), delta, xaAirRaWAdd(alTail(p), delta, wm)) }(),
		)
	}
}

// Adds `delta` spill weight across all outgoing edge copies of a block.
func xaAirRaWEcs(ecs any, delta any, wm any) any {
	if (ecs == nil) {
		return wm
	} else {
		return xaAirRaWEcs(alTail(ecs), delta, xaAirRaWEcPairs(nth(1, alHead(ecs)), delta, wm))
	}
}

// Accumulates per-vreg spill weights across one block's MIR instructions.
func xaAirRaWInsts(minsts any, i any, n any, bw any, wm any) any {
	if (i >= n) {
		return wm
	} else {
		mi := alVecRef(minsts, i)
		__th_1 := wm
		__th_2 := xaAirRaWOpnds(alVecRef(mi, 1), bw, __th_1)
		__th_3 := xaAirRaWOpnds(alVecRef(mi, 2), bw, __th_2)
		return xaAirRaWInsts(minsts, alWrap((i + 1)), n, bw, __th_3)
	}
}

// Spill weight of one operand of block `bid` (natural-loop depths `dv`, nil without loops): 1 in a cold block, else
// 10^(min(d, 4) + 1) at depth d, so a reload or store inside a loop costs ten times one outside it.
func xaAirRaWBlkBw(blk any, bid any, dv any) any {
	if alTruthy(alVecRef(blk, 2)) {
		return 1
	} else {
		d := func() any { if (dv == nil) { return 0 }; return alVecRef(dv, bid) }()
		if (d <= 0) {
			return 10
		} else if (d == 1) {
			return 100
		} else if (d == 2) {
			return 1000
		} else if (d == 3) {
			return 10000
		} else {
			return 100000
		}
	}
}

// Accumulates loop-depth-weighted spill costs for all vregs across `order`: every operand, block parameter (its
// incoming move) and edge-copy end costs its block's weight.
func xaAirRaWBlks(ord any, blks any, dv any, wm any) any {
	if (ord == nil) {
		return wm
	} else {
		bid := alHead(ord)
		blk := alVecRef(blks, bid)
		bw := xaAirRaWBlkBw(blk, bid, dv)
		minsts := alVecRef(blk, 4)
		__th_1 := wm
		__th_2 := xaAirRaWVids(
			alVecRef(blk, 3),
			func() any { if (bw >= 100) { return alWrap((bw * 4)) }; return bw }(),
			__th_1,
		)
		__th_3 := xaAirRaWInsts(minsts, 0, alLen(minsts), bw, __th_2)
		__th_4 := xaAirRaWEcs(alVecRef(blk, 6), bw, __th_3)
		return xaAirRaWBlks(alTail(ord), blks, dv, __th_4)
	}
}

// Dense twin of xa-air-ra-w-add on a unique vid-indexed weight vector, updated in place.
// local
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvAdd(vid any, delta any, wm []int64) []int64 {
	if (numberp(vid) && (vid >= 0) && (vid < alLen(wm))) {
		return i64VecSet(wm, vid, alWrap((alVecRef(wm, vid) + delta)))
	} else {
		return wm
	}
}

// Dense twin of xa-air-ra-w-opnds (operand vids read in place, each added as xa-air-ra-wv-add does).
// local
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvOpnds(opnds any, delta any, wm []int64) []int64 {
	if (opnds == nil) {
		return wm
	} else {
		vid := alVecRef(alHead(opnds), 1)
		return xaAirRaWvOpnds(
			alTail(opnds),
			delta,
			func() any { if (numberp(vid) && (vid >= 0) && (vid < alLen(wm))) { return i64VecSet(wm, vid, alWrap((alVecRef(wm, vid) + delta))) }; return wm }(),
		)
	}
}

// Dense twin of xa-air-ra-w-vids.
// local
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvVids(vids any, delta any, wm []int64) []int64 {
	if (vids == nil) {
		return wm
	} else {
		return xaAirRaWvVids(alTail(vids), delta, xaAirRaWvAdd(alHead(vids), delta, wm))
	}
}

// Dense twin of xa-air-ra-w-ec-pairs (self-copies add nothing).
// local
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvEcPairs(pairs any, delta any, wm []int64) []int64 {
	if (pairs == nil) {
		return wm
	} else {
		p := alHead(pairs)
		return xaAirRaWvEcPairs(
			alTail(pairs),
			delta,
			func() any { if (alHead(p) == alTail(p)) { return wm }; return xaAirRaWvAdd(alHead(p), delta, xaAirRaWvAdd(alTail(p), delta, wm)) }(),
		)
	}
}

// Dense twin of xa-air-ra-w-ecs.
// local
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvEcs(ecs any, delta any, wm []int64) []int64 {
	if (ecs == nil) {
		return wm
	} else {
		return xaAirRaWvEcs(alTail(ecs), delta, xaAirRaWvEcPairs(nth(1, alHead(ecs)), delta, wm))
	}
}

// Dense twin of xa-air-ra-w-insts (uses and defs of each MIR instruction).
// local
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvInsts(minsts any, i any, n any, bw any, wm []int64) []int64 {
	if (i >= n) {
		return wm
	} else {
		mi := alVecRef(minsts, i)
		return xaAirRaWvInsts(
			minsts,
			alWrap((i + 1)),
			n,
			bw,
			xaAirRaWvOpnds(alVecRef(mi, 2), bw, xaAirRaWvOpnds(alVecRef(mi, 1), bw, wm)),
		)
	}
}

// Dense twin of xa-air-ra-w-blks: the same sums (accumulation order is irrelevant) without a map update per operand.
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvBlks(ord any, blks any, dv any, wm []int64) []int64 {
	if (ord == nil) {
		return wm
	} else {
		bid := alHead(ord)
		blk := alVecRef(blks, bid)
		bw := xaAirRaWBlkBw(blk, bid, dv)
		minsts := alVecRef(blk, 4)
		return xaAirRaWvBlks(
			alTail(ord),
			blks,
			dv,
			xaAirRaWvEcs(
				alVecRef(blk, 6),
				bw,
				xaAirRaWvInsts(
					minsts,
					0,
					alLen(minsts),
					bw,
					xaAirRaWvVids(
						alVecRef(blk, 3),
						func() any { if (bw >= 100) { return alWrap((bw * 4)) }; return bw }(),
						wm,
					),
				),
			),
		)
	}
}

// Dense weight-vector length (one past the largest vreg id), or -1 when an id is not a non-negative fixnum or the ids
// are too sparse to index densely (the map-based weights then apply).
func xaAirRaWDenseLen(vregs any, i any, n any, hi any) any {
	if (i >= n) {
		if (hi > alWrap((alWrap((4 * n)) + 1024))) {
			return -1
		} else {
			return hi
		}
	} else {
		vid := alVecRef(alVecRef(vregs, i), 0)
		if (numberp(vid) && (vid >= 0)) {
			return xaAirRaWDenseLen(
				vregs,
				alWrap((i + 1)),
				n,
				func() any { if (vid >= hi) { return alWrap((vid + 1)) }; return hi }(),
			)
		} else {
			return -1
		}
	}
}

// Computes per-vreg loop-depth-weighted spill costs (dense vector when vid range allows, else map).
func xaAirRaComputeWeights(order any, blks any, vregs any) any {
	return xaAirRaComputeWeightsImpl(order, blks, vregs, nil)
}

// Target-aware spill weights (adds x86-64 cheap pure-immediate `l.add` constant decay on x86-64).
func xaAirRaComputeWeightsTgt(order any, blks any, vregs any, target any) any {
	return xaAirRaComputeWeightsImpl(order, blks, vregs, target)
}

// Downweight 1-bit `pwf_` writability flags (`bw/8`, min 1) so cold-guard flags spill before hot arithmetic / LUTs.
// !unique: wm: !i64-vec, -> !i64-vec
func xaAirRaWvDepriPwf(vregs any, i int64, n int64, wm []int64) []int64 {
	if (i >= n) {
		return wm
	} else {
		vr := alVecRef(vregs, i)
		vid := alVecRef(vr, 0)
		nm := alVecRef(vr, 1)
		return xaAirRaWvDepriPwf(
			vregs,
			alWrap((i + 1)),
			n,
			func() any {
				if (stringp(nm) &&
					(alLen(nm) >= 4) &&
					alTruthy(stringEqAt(nm, 0, "pwf_")) &&
					numberp(vid) &&
					(vid >= 0) &&
					(vid < alLen(wm))) {
					cur := alVecRef(wm, vid)
					return i64VecSet(
						wm,
						vid,
						func() any {
							if (cur > 8) {
								return alShr(cur, 3)
							} else if (cur > 0) {
								return 1
							} else {
								return 0
							}
						}(),
					)
				} else {
					return wm
				}
			}(),
		)
	}
}

// Reads the accumulated spill weight for `vid` from a dense weight vector or map, defaulting to 0 when no weight
// table is active.
func xaAirRaIvWeight(vid any, weightM any) any {
	if (weightM == nil) {
		return 0
	} else if i64Vecp(weightM) {
		if (numberp(vid) && (vid >= 0) && (vid < alLen(weightM))) {
			return alVecRef(weightM, vid)
		} else {
			return 0
		}
	} else {
		w := alGet(weightM, vid)
		if (w == nil) {
			return 0
		} else {
			return w
		}
	}
}

// Latest end below `s` among the occupants of `occ` (the ones xa-air-ra-occ-live drops), at least `m`.
func xaAirRaOccDroppedMax(occ any, s any, m any) any {
	if (occ == nil) {
		return m
	} else if (alHead(alHead(occ)) < s) {
		return xaAirRaOccDroppedMax(alTail(occ), s, xaAirRaMax2(m, alHead(alHead(occ))))
	} else {
		return xaAirRaOccDroppedMax(alTail(occ), s, m)
	}
}

// True when no occupant left in `occ` (expired ones included) has live ranges meeting `rs`.
func xaAirRaLxFitsAllP(occ any, rs any) any {
	if (occ == nil) {
		return true
	} else if alTruthy(xaAirRaRangesMeetP(alHead(alTail(alHead(occ))), rs)) {
		return nil
	} else {
		return xaAirRaLxFitsAllP(alTail(occ), rs)
	}
}

// First register of index list `cands` other than `q` that occupant `v` (ranges `vrs`, clobber mask `vcm`) fits for its
// whole life, restricted to the registers set in `used` when `used-only` (taking no new callee-saved register); -1 if
// none.
func xaAirRaLxRelocPick(cands any, q any, v any, vrs any, vcm any, active any, pm any, used any, usedOnly any) any {
	if (cands == nil) {
		return -1
	} else {
		r := alHead(cands)
		if ((!(r == q)) &&
			((vcm & alWrap(alShl(1, r))) == 0) &&
			((!alTruthy(usedOnly)) || (!((used & alWrap(alShl(1, r))) == 0))) &&
			(alVecRef(pm, r) < alVecRef(v, 2)) &&
			alTruthy(xaAirRaLxFitsAllP(alVecRef(active, r), vrs))) {
			return r
		} else {
			return xaAirRaLxRelocPick(alTail(cands), q, v, vrs, vcm, active, pm, used, usedOnly)
		}
	}
}

// Read-only relocation target search taking `active` and `pm` directly.
// local
func xaAirRaLxRelocTargetU(ent any, q any, cx any, active any, pm any, used int64) int64 {
	v := alTail(alTail(ent))
	code := xaAirRaLxCandCode(v, alVecRef(cx, 3))
	if ((code == nil) || (alVecRef(v, 2) < 0)) {
		return -1
	} else {
		vc := alVecRef(alVecRef(cx, 6), code)
		vrs := alHead(alTail(ent))
		vcm := func() any { if ((code == 1) && alHas(alVecRef(cx, 13), xaAirRaIvClass(v))) { return (xaAirRaLxClobMask(v, cx) | alVecRef(alVecRef(cx, 7), 0)) }; return xaAirRaLxClobMask(v, cx) }()
		r := xaAirRaLxRelocPick(vc, q, v, vrs, vcm, active, pm, used, true)
		if (r >= 0) {
			return r
		} else {
			return xaAirRaLxRelocPick(vc, q, v, vrs, vcm, active, pm, used, nil)
		}
	}
}

// Read-only relocation search returning `(list q ent r)` or nil (no mutation of `active` or `loc-map`).
// local
func xaAirRaLxRelocFind(iv any, rs any, s any, cm any, cands any, cx any, active any, pm any, used int64) any {
	if (cands == nil) {
		return nil
	} else {
		q := alHead(cands)
		ent := func() any { if ((cm & alWrap(alShl(1, q))) == 0) { return xaAirRaLxConflict(alVecRef(active, q), rs, s, nil) }; return nil }()
		r := func() any { if pairp(ent) { return xaAirRaLxRelocTargetU(ent, q, cx, active, pm, used) }; return -1 }()
		if (r >= 0) {
			return []any{q, ent, r}
		} else {
			return xaAirRaLxRelocFind(iv, rs, s, cm, alTail(cands), cx, active, pm, used)
		}
	}
}

// Spill-density eviction heuristic: among unclobbered candidate registers whose conflicting occupants are worth
// evicting, picks the lowest occupant density (farthest end on ties), or -1 when none qualifies. Uses a zero-alloc
// fast path for lone conflicts (xa-air-ra-evict-one-w) and falls back to multi-occupant eviction (xa-air-ra-evict-many)
// when lifetime holes stack multiple cheap occupants in one register.
func xaAirRaLxFindEvict(cands any, active any, rs any, s any, cm any, hotEnd any, ivLen any, ivD any, ivW any, weightM any, best any, bestW any, bestEnd any) any {
	if (cands == nil) {
		return best
	} else {
		i := alHead(cands)
		ent := func() any { if ((cm & alWrap(alShl(1, i))) == 0) { return xaAirRaLxConflict(alVecRef(active, i), rs, s, nil) }; return nil }()
		ow := func() any { if pairp(ent) { return xaAirRaEvictOneW(ent, s, hotEnd, ivLen, ivD, ivW, weightM) }; return -1 }()
		if ((ow >= 0) && ((best < 0) || (ow < bestW) || ((ow == bestW) && (alHead(ent) > bestEnd)))) {
			return xaAirRaLxFindEvict(
				alTail(cands),
				active,
				rs,
				s,
				cm,
				hotEnd,
				ivLen,
				ivD,
				ivW,
				weightM,
				i,
				ow,
				alHead(ent),
			)
		} else {
			return xaAirRaLxFindEvictRest(
				ent,
				i,
				cands,
				active,
				rs,
				s,
				cm,
				hotEnd,
				ivLen,
				ivD,
				ivW,
				weightM,
				best,
				bestW,
				bestEnd,
			)
		}
	}
}

// Representation of vreg vid (vregs are indexed by their dense IDs), or nil when the vector disagrees.
func xaAirRaVidRep(vregs any, vid any) any {
	if (numberp(vid) && (vid >= 0) && (vid < alLen(vregs))) {
		vr := alVecRef(vregs, vid)
		if (alVecRef(vr, 0) == vid) {
			return alVecRef(vr, 2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Maps entry-block parameter vregs to their incoming registers: GPR-class params take the target's integer
// argument registers in order, FP/SIMD params the FP registers the function's layout `lay` assigns (the backends'
// entry ABI split). A parameter whose representation is unknown stops the mapping (no guesses past it).
func xaAirRaParamPrefs(params any, vregs any, target any, lay any, gidx any, fidx any, m any) any {
	if (params == nil) {
		return m
	} else {
		vid := alHead(params)
		rep := xaAirRaVidRep(vregs, vid)
		if (rep == nil) {
			return m
		} else {
			rk := xaAirRaRepKind(rep)
			fpP := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
			args := xaAirRaTgtArgs(target)
			reg := func() any {
				if alTruthy(fpP) {
					if alTruthy(xaAirIntFpArgRegP(lay, fidx)) {
						return nth(fidx, xaAirRaTgtFp(target))
					} else {
						return nil
					}
				} else if (gidx < xaListLen(args)) {
					return nth(gidx, args)
				} else {
					return nil
				}
			}()
			return xaAirRaParamPrefs(
				alTail(params),
				vregs,
				target,
				lay,
				func() any { if alTruthy(fpP) { return gidx }; return alWrap((gidx + 1)) }(),
				func() any { if alTruthy(fpP) { return alWrap((fidx + 1)) }; return fidx }(),
				func() any { if (reg == nil) { return m }; return alPut(m, vid, reg) }(),
			)
		}
	}
}

// Stores a soft register preference in slot 10 of the intervals in pref-m, copying only the list prefix
// up to the last annotated interval (left counts the preferences still to place).
func xaAirRaAddPrefs(ivs any, prefM any, left any, acc any) any {
	if ((ivs == nil) || (left <= 0)) {
		return xaRevPrepend(acc, ivs)
	} else {
		iv := alHead(ivs)
		p := alGet(prefM, alVecRef(iv, 0))
		if (p == nil) {
			return xaAirRaAddPrefs(alTail(ivs), prefM, left, alCons(iv, acc))
		} else {
			return xaAirRaAddPrefs(alTail(ivs), prefM, alWrap((left - 1)), alCons(alPut(iv, 10, p), acc))
		}
	}
}

// Attaches entry-parameter preferences so parameters stay in their incoming registers when those are free.
func xaAirRaPreferEntryParams(ivs any, mfn any, target any) any {
	blks := alVecRef(mfn, 3)
	params := func() any { if (alLen(blks) > 0) { return alVecRef(alVecRef(blks, 0), 3) }; return nil }()
	prefM := func() any {
		if (params == nil) {
			return nil
		} else {
			return xaAirRaParamPrefs(
				params,
				alVecRef(mfn, 2),
				target,
				xaAirIntFnLayout(mfn, target),
				0,
				0,
				map[any]any{},
			)
		}
	}()
	if ((prefM == nil) || (alLen(prefM) == 0)) {
		return ivs
	} else {
		return xaAirRaAddPrefs(ivs, prefM, alLen(prefM), nil)
	}
}

// Linear-scan context `(vec target clob-map allow-gc-p allow-raw-root-p names idx-map pools pool-masks csp-v pos-mask
// caller-mask softv rp raw-copied)`: the register numbering of `target`, the clobber structure's call/default-safepoint
// vector, its explicit clobbers as position -> register mask (nil when none, or when `masks-p`: every record carries its
// clobber mask), its soft fixed-operand uses by register index (nil when none), the scratch-pressure prefix counts
// `rp` (xa-air-ra-raw-pressure, nil when the scratch registers never run short inside a loop) and the copy classes of
// `ivs` with a raw member (xa-air-ra-lx-raw-copied).
func xaAirRaLxContext(target any, clobMap any, allowGcP any, allowRawRootP any, masksP any, rp any, ivs any) any {
	names := xaAirRaTgtRegNames(target)
	idxM := xaAirRaTgtRegIdxMap(target)
	expM := alVecRef(clobMap, 2)
	softM := func() any { if (alLen(clobMap) > 3) { return alVecRef(clobMap, 3) }; return nil }()
	return []any{
		target,
		clobMap,
		allowGcP,
		allowRawRootP,
		names,
		idxM,
		xaAirRaTgtIdxPoolsVec(target),
		xaAirRaTgtPoolMaskVec(target),
		alVecRef(clobMap, 1),
		func() any { if (alTruthy(masksP) || (alLen(expM) == 0)) { return nil }; return xaAirRaLxPosMasks(mapKeys(expM), expM, idxM, map[any]any{}) }(),
		xaAirRaTgtCallerMask(target),
		func() any { if ((softM == nil) || (alLen(softM) == 0)) { return nil }; return xaAirRaLxSoftVec(0, alLen(names), names, softM, nil) }(),
		rp,
		func() any { if alTruthy(allowRawRootP) { return map[any]any{} }; return xaAirRaLxRawCopied(ivs, map[any]any{}) }(),
	}
}

// Copy classes of the intervals `ivs` with a raw-integer member (`l.val.bits` of a `val`), as a set of class roots: such
// a member shares its class's register only while the class stays out of the root registers, which raws never use.
func xaAirRaLxRawCopied(ivs any, m any) any {
	if (ivs == nil) {
		return m
	} else {
		iv := alHead(ivs)
		r := xaAirRaIvCroot(iv)
		return xaAirRaLxRawCopied(
			alTail(ivs),
			func() any { if ((!(r == nil)) && alEq(xaAirRaRepKind(alVecRef(iv, 1)), alSym("raw-int"))) { return alPut(m, r, true) }; return m }(),
		)
	}
}

// Adds the register bit of every numbered register in `regs` at each of its explicit clobber positions (`exp-m`:
// register -> ascending position vector) to the position -> register mask map `m`.
func xaAirRaLxPosMasks(regs any, expM any, idxM any, m any) any {
	if (regs == nil) {
		return m
	} else {
		i := alGet(idxM, alHead(regs))
		return xaAirRaLxPosMasks(
			alTail(regs),
			expM,
			idxM,
			func() any { if (i == nil) { return m }; return xaAirRaLxPosMasksV(alGet(expM, alHead(regs)), 0, alWrap(alShl(1, i)), m) }(),
		)
	}
}

// Adds register bit `bit` at every position of vector `v` from index `k`.
func xaAirRaLxPosMasksV(v any, k any, bit any, m any) any {
	if (k >= alLen(v)) {
		return m
	} else {
		p := alVecRef(v, k)
		c := alGet(m, p)
		return xaAirRaLxPosMasksV(
			v,
			alWrap((k + 1)),
			bit,
			alPut(m, p, func() any { if (c == nil) { return bit }; return (c | bit) }()),
		)
	}
}

// Vector of the soft fixed-operand `(pos . vid)` lists by register index (registers `names[i..n)`).
func xaAirRaLxSoftVec(i any, n any, names any, softM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirRaLxSoftVec(
			alWrap((i + 1)),
			n,
			names,
			softM,
			alCons(alGet(softM, alVecRef(names, i)), acc),
		)
	}
}

// Fixnum mask of the registers clobbered where `iv` is live across an instruction: its hole-aware crossed positions
// against the calls and default safepoints (every caller-saved register) and the explicit per-position clobbers; a
// span-only record (xp = `span`) falls back to the per-register span test.
func xaAirRaLxClobMask(iv any, cx any) any {
	xp := xaAirRaIvXp(iv)
	if (alLen(iv) > 16) {
		return alVecRef(iv, 16)
	} else if (xp == nil) {
		return 0
	} else if alEq(xp, alSym("span")) {
		return xaAirRaLxSpanMask(iv, alVecRef(cx, 1), alVecRef(cx, 4), 0, 0)
	} else {
		return xaAirRaLxXpMask(xp, alVecRef(cx, 8), alVecRef(cx, 9), alVecRef(cx, 10), 0)
	}
}

// Clobber mask over ascending crossed positions `xp` (`csp-v`: call/default-safepoint positions clobbering the caller
// mask `caller`; `pos-mask`: explicit clobbers by position, or nil).
func xaAirRaLxXpMask(xp any, cspV any, posMask any, caller any, acc any) any {
	if (xp == nil) {
		return acc
	} else {
		p := alHead(xp)
		a1 := func() any { if alTruthy(xaAirRaVecHasP(cspV, p)) { return (acc | caller) }; return acc }()
		pm := func() any { if (posMask == nil) { return nil }; return alGet(posMask, p) }()
		return xaAirRaLxXpMask(
			alTail(xp),
			cspV,
			posMask,
			caller,
			func() any { if (pm == nil) { return a1 }; return (a1 | pm) }(),
		)
	}
}

// Span-only clobber mask: bit i is set when xa-air-ra-reg-clobbered-p holds for register `names[i]` over the span.
func xaAirRaLxSpanMask(iv any, clobMap any, names any, i any, acc any) any {
	if (i >= alLen(names)) {
		return acc
	} else {
		return xaAirRaLxSpanMask(
			iv,
			clobMap,
			names,
			alWrap((i + 1)),
			func() any { if alTruthy(xaAirRaRegClobberedP(alVecRef(names, i), alVecRef(iv, 2), alVecRef(iv, 3), clobMap)) { return (acc | alWrap(alShl(1, i))) }; return acc }(),
		)
	}
}

// Candidate pool number of an interval (nil: spill), indexing the target's pool vectors: 0 val crossing, 1 val, 2/3
// raw crossing (without/with the root registers), 4/5 raw (without/with the root registers), 6 fp crossing, 7 fp,
// 8 simd (pool 9, pool 1 with the root registers first, serves a `val` under scratch pressure, xa-air-ra-ls-step);
// must-spill intervals and SIMD values crossing a call or safepoint get none. Raw values crossing a call or
// safepoint never use scratch or fp; `allow-raw-root-p` (no safepoints, no staging) unlocks the root registers.
func xaAirRaLxCandCode(iv any, allowRawRootP any) any {
	if alTruthy(alVecRef(iv, 9)) {
		return nil
	} else {
		rk := xaAirRaRepKind(alVecRef(iv, 1))
		protectedP := alOr(alVecRef(iv, 4), func() any { return alVecRef(iv, 5) })
		if alEq(rk, alSym("val")) {
			if alTruthy(protectedP) {
				return 0
			} else {
				return 1
			}
		} else if alEq(rk, alSym("raw-int")) {
			if alTruthy(protectedP) {
				if alTruthy(allowRawRootP) {
					return 3
				} else {
					return 2
				}
			} else if alTruthy(allowRawRootP) {
				return 5
			} else {
				return 4
			}
		} else if alEq(rk, alSym("fp")) {
			if alTruthy(protectedP) {
				return 6
			} else {
				return 7
			}
		} else if alEq(rk, alSym("simd")) {
			if alTruthy(protectedP) {
				return nil
			} else {
				return 8
			}
		} else {
			return nil
		}
	}
}

// Register index of name `r` when it is a candidate (mask `cmask`), else -1.
func xaAirRaLxCandIdx(r any, idxM any, cmask any) any {
	if (r == nil) {
		return -1
	} else {
		i := alGet(idxM, r)
		if ((!(i == nil)) && (!((cmask & alWrap(alShl(1, i))) == 0))) {
			return i
		} else {
			return -1
		}
	}
}

// Linear-scan allocation step honoring must-spill, fixed hints, tied coalescing, edge-copy partners, entry-parameter
// preferences, free registers and density eviction, in that order. A `val` live where the integer values outnumber the
// registers raws may use inside a loop (xa-air-ra-raw-hot-p) takes pool 9 (root registers first) and accepts only root
// registers from its hints, leaving the caller-saved registers to the raws; any other `val` of a raw-copied class
// (xa-air-ra-lx-raw-copied) accepts only caller-saved hints, so a root register never spreads to it along an edge copy.
// Copies `src[i..n)` into `!vec` `dst`.
// local
// !unique: dst: !vec, -> !vec
func xaAirRaCopyUvec(src any, i int64, n int64, dst []any) []any {
	if (i >= n) {
		return dst
	} else {
		return xaAirRaCopyUvec(src, alWrap((i + 1)), n, vecSet(dst, i, alVecRef(src, i)))
	}
}

// Copies `src[i..n)` (`i64-vec` or `vec`) into `!i64-vec` `dst`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
func xaAirRaCopyUi64v(src any, i int64, n int64, dst []int64) []int64 {
	if (i >= n) {
		return dst
	} else {
		return xaAirRaCopyUi64v(
			src,
			alWrap((i + 1)),
			n,
			i64VecSet(
				dst,
				i,
				func() any { if i64Vecp(src) { return alVecRef(src, i) }; return alVecRef(src, i) }(),
			),
		)
	}
}

func xaAirRaLsStep(iv any, cx any, st any) any {
	p0 := alVecRef(st, 5)
	pn := func() any { if i64Vecp(p0) { return alLen(p0) }; return alLen(p0) }()
	return xaAirRaLsLoopU(
		[]any{iv},
		cx,
		alVecRef(st, 0),
		alVecRef(st, 1),
		alVecRef(st, 2),
		alVecRef(st, 3),
		alVecRef(st, 4),
		func() any { if i64Vecp(p0) { return p0 }; return xaAirRaCopyUi64v(p0, 0, pn, i64VecMake(pn, -1)) }(),
	)
}

// Adds 1 at the start and -1 past the end of each range of `rs` to the difference vector `dv` (ends past it dropped).
// local
// !unique: dv: !i64-vec, -> !i64-vec
func xaAirRaRpDiffRs(rs any, dv []int64) []int64 {
	if (rs == nil) {
		return dv
	} else {
		lo := alHead(alHead(rs))
		hi1 := alWrap((alTail(alHead(rs)) + 1))
		n := alLen(dv)
		var d1 []int64 = func() any { if ((lo >= 0) && (lo < n)) { return i64VecSet(dv, lo, alWrap((alVecRef(dv, lo) + 1))) }; return dv }() // !unique
		return xaAirRaRpDiffRs(
			alTail(rs),
			func() any { if ((hi1 >= 0) && (hi1 < n)) { return i64VecSet(d1, hi1, alWrap((alVecRef(d1, hi1) - 1))) }; return d1 }(),
		)
	}
}

// True when interval `iv` competes for the scratch and rawsave registers: referenced, not must-spill, not a pure copy
// (it shares its class root's register, xa-air-ra-lx-copy-fits-p), and a raw integer or a `val` live across no call or
// safepoint.
func xaAirRaRpScratchIvP(iv any) any {
	return alAnd(
		(alVecRef(iv, 2) >= 0),
		func() any {
			return alAnd(
				(alVecRef(iv, 9) == nil),
				func() any {
					return alAnd(
						(xaAirRaIvCroot(iv) == nil),
						func() any {
							return func() any {
								rk := xaAirRaRepKind(alVecRef(iv, 1))
								return (alEq(rk, alSym("raw-int")) ||
									(alEq(rk, alSym("val")) && (alVecRef(iv, 4) == nil) && (alVecRef(iv, 5) == nil)))
							}()
						},
					)
				},
			)
		},
	)
}

// Difference vector of the live ranges of the intervals of `ivs` competing for the scratch registers.
// local
// !unique: dv: !i64-vec, -> !i64-vec
func xaAirRaRpDiff(ivs any, dv []int64) []int64 {
	if (ivs == nil) {
		return dv
	} else {
		iv := alHead(ivs)
		return xaAirRaRpDiff(
			alTail(ivs),
			func() any { if alTruthy(xaAirRaRpScratchIvP(iv)) { return xaAirRaRpDiffRs(xaAirRaIvRanges(iv), dv) }; return dv }(),
		)
	}
}

// Adds 1 at `lo` and -1 at `hi` of the difference vector `lm` (positions past it dropped).
// local
// !unique: lm: !i64-vec, -> !i64-vec
func xaAirRaRpMark(lo int64, hi int64, lm []int64) []int64 {
	n := alLen(lm)
	var l1 []int64 = func() any { if ((lo >= 0) && (lo < n)) { return i64VecSet(lm, lo, alWrap((alVecRef(lm, lo) + 1))) }; return lm }() // !unique
	if ((hi >= 0) && (hi < n)) {
		return i64VecSet(l1, hi, alWrap((alVecRef(l1, hi) - 1)))
	} else {
		return l1
	}
}

// Difference vector of the positions of the blocks of `ord` (spans `spans`) that lie inside a loop (depths `dv`).
// local
// !unique: lm: !i64-vec, -> !i64-vec
func xaAirRaRpLoopMarks(ord any, dv any, spans any, lm []int64) []int64 {
	if (ord == nil) {
		return lm
	} else {
		b := alHead(ord)
		sp := alGet(spans, b)
		return xaAirRaRpLoopMarks(
			alTail(ord),
			dv,
			spans,
			func() any { if ((sp == nil) || (alVecRef(dv, b) < 1)) { return lm }; return xaAirRaRpMark(alHead(sp), alTail(sp), lm) }(),
		)
	}
}

// Replaces the difference vector `dv` in place by the prefix counts of the positions inside a loop (difference vector
// `lm`) where at least `thr` competing intervals are live.
// local
// !unique: dv: !i64-vec, -> !i64-vec
func xaAirRaRpPrefix(dv []int64, lm any, p int64, n int64, cur int64, lc int64, acc int64, thr int64) []int64 {
	if (p >= n) {
		return dv
	} else {
		c := alWrap((cur + alVecRef(dv, p)))
		l := alWrap((lc + alVecRef(lm, p)))
		a := func() any { if ((c >= thr) && (l > 0)) { return alWrap((acc + 1)) }; return acc }()
		return xaAirRaRpPrefix(i64VecSet(dv, p, a), lm, alWrap((p + 1)), n, c, l, a, thr)
	}
}

// Largest interval end of `ivs` (at least `m`).
func xaAirRaRpMaxEnd(ivs any, m any) any {
	if (ivs == nil) {
		return m
	} else {
		return xaAirRaRpMaxEnd(alTail(ivs), xaAirRaMax2(m, alVecRef(alHead(ivs), 3)))
	}
}

// Scratch-pressure prefix counts of the intervals `ivs` (`pre[p]`: the positions up to p, inside a loop of the blocks
// `ord` with depths `dv` and spans `spans`, where the competing intervals fill the `thr` registers raws may use), or nil
// when no position does, `thr` is not positive or the function is empty.
func xaAirRaRawPressure(ivs any, thr any, ord any, dv any, spans any) any {
	maxp := xaAirRaRpMaxEnd(ivs, -1)
	if ((thr <= 0) || (maxp < 0)) {
		return nil
	} else {
		n := alWrap((maxp + 1))
		lm := xaAirRaRpLoopMarks(ord, dv, spans, i64VecMake(n, 0))
		pre := xaAirRaRpPrefix(xaAirRaRpDiff(ivs, i64VecMake(n, 0)), lm, 0, n, 0, 0, 0, thr)
		if (alVecRef(pre, maxp) == 0) {
			return nil
		} else {
			return pre
		}
	}
}

// True when one of the ascending ranges `rs` holds a scratch-pressure position of the prefix counts `pre`.
func xaAirRaRawHotP(pre any, rs any) any {
	if (rs == nil) {
		return nil
	} else if alTruthy(func() any {
		n := alLen(pre)
		lo := alHead(alHead(rs))
		hi := xaAirRaMin2(alTail(alHead(rs)), alWrap((n - 1)))
		return ((lo >= 0) &&
			(lo <= hi) &&
			(alWrap((alVecRef(pre, hi) - func() any { if (lo > 0) { return alVecRef(pre, alWrap((lo - 1))) }; return 0 }())) > 0))
	}()) {
		return true
	} else {
		return xaAirRaRawHotP(pre, alTail(rs))
	}
}

// Scratch-pressure prefix counts for the linear scan of `ivs` on `target` (blocks `blks` laid out in `order` with spans
// `spans`): only where raws may not use the root registers (`allow-raw-root-p` nil), with the threshold the size of the
// raw candidate pool (scratch and rawsave), and only inside loops: outside one, a root register's save and restore
// cost more than the spill it avoids, and occupant relocation still finds a root register where one pays off.
func xaAirRaLxRawPressure(ivs any, target any, allowRawRootP any, order any, blks any, spans any) any {
	if (alTruthy(allowRawRootP) || (spans == nil)) {
		return nil
	} else {
		dv := xaAirRaLoopDepths(order, blks)
		if (dv == nil) {
			return nil
		} else {
			return xaAirRaRawPressure(ivs, xaListLen(alVecRef(xaAirRaTgtIdxPoolsVec(target), 4)), order, dv, spans)
		}
	}
}

// Binds `iv` to register index `i` (name `nm`) in `loc-map` and updates `active` and `pm`, then resumes `ls-loop-u`.
// local
func xaAirRaLxAssignU(iv any, rs any, i int64, nm any, restIvs any, cx any, locMap any, active any, spills any, wst any, used int64, pm any) any {
	s := alVecRef(iv, 2)
	occ := alVecRef(active, i)
	dm := func() any { if (s < 0) { return -1 }; return xaAirRaOccDroppedMax(occ, s, -1) }()
	return xaAirRaLsLoopU(
		restIvs,
		cx,
		alPut(locMap, alVecRef(iv, 0), nm),
		func() any { if (s < 0) { return active }; return vecSet(active, i, alCons(alCons(alVecRef(iv, 3), alCons(rs, iv)), xaAirRaOccLive(occ, s, nil))) }(),
		spills,
		wst,
		(used | alWrap(alShl(1, i))),
		func() any { if (dm > alVecRef(pm, i)) { return i64VecSet(pm, i, dm) }; return pm }(),
	)
}

// Relocates occupant `ent` from `q` to `r`, then assigns `iv` to `q` and resumes `ls-loop-u`.
// local
func xaAirRaLxMoveU(iv any, rs any, q int64, ent any, r int64, restIvs any, cx any, locMap any, active any, spills any, wst any, used int64, pm any) any {
	v := alTail(alTail(ent))
	names := alVecRef(cx, 4)
	a1 := vecSet(active, q, xaAirRaOccDrop(alVecRef(active, q), ent, nil))
	a2 := vecSet(a1, r, alCons(ent, alVecRef(a1, r)))
	return xaAirRaLxAssignU(
		iv,
		rs,
		q,
		alVecRef(names, q),
		restIvs,
		cx,
		alPut(locMap, alVecRef(v, 0), alVecRef(names, r)),
		a2,
		spills,
		wst,
		(used | alWrap(alShl(1, r))),
		pm,
	)
}

// Evicts all conflicting occupants of `ev` (or spills `iv`), then resumes `ls-loop-u`.
// local
func xaAirRaLxEvictU(iv any, rs any, ev int64, restIvs any, cx any, locMap any, active any, spills any, wst any, used int64, pm any) any {
	if (ev < 0) {
		return xaAirRaLsLoopU(restIvs, cx, locMap, active, alCons(iv, spills), wst, used, pm)
	} else {
		s := alVecRef(iv, 2)
		occ := alVecRef(active, ev)
		confs := xaAirRaLxConflicts(occ, rs, s, nil)
		nm := alVecRef(alVecRef(cx, 4), ev)
		if (confs == nil) {
			return xaAirRaLxAssignU(iv, rs, ev, nm, restIvs, cx, locMap, active, spills, wst, used, pm)
		} else {
			dr := xaAirRaLxEvictDrop(confs, locMap, occ, spills)
			return xaAirRaLxAssignU(
				iv,
				rs,
				ev,
				nm,
				restIvs,
				cx,
				alVecRef(dr, 0),
				vecSet(active, ev, alVecRef(dr, 1)),
				alVecRef(dr, 2),
				wst,
				used,
				pm,
			)
		}
	}
}

// Unboxed linear-scan step: honors fixed hints (with zero-save relocation), ties, edge-copy partners, free regs, relocation, and eviction.
// local
func xaAirRaLxStepLiveU(iv any, s int64, cands any, cmask any, restIvs any, cx any, locMap any, active any, spills any, wst any, used int64, pm any) any {
	rs := xaAirRaIvRanges(iv)
	cm := xaAirRaLxClobMask(iv, cx)
	names := alVecRef(cx, 4)
	fi := xaAirRaLxCandIdx(alVecRef(iv, 6), alVecRef(cx, 5), cmask)
	if (!((fi >= 0) && ((cm & alWrap(alShl(1, fi))) == 0))) {
		return xaAirRaLxStepHintsU(
			iv,
			s,
			rs,
			cm,
			cands,
			cmask,
			restIvs,
			cx,
			locMap,
			active,
			spills,
			wst,
			used,
			pm,
		)
	} else if alTruthy(xaAirRaLxFitsP(alVecRef(active, fi), rs, s)) {
		return xaAirRaLxAssignU(
			iv,
			rs,
			fi,
			alVecRef(names, fi),
			restIvs,
			cx,
			locMap,
			active,
			spills,
			wst,
			used,
			pm,
		)
	} else {
		frl := xaAirRaLxRelocFixed(fi, rs, s, cx, active, pm, used)
		if (!(frl == nil)) {
			return xaAirRaLxMoveU(
				iv,
				rs,
				nth(0, frl),
				nth(1, frl),
				nth(2, frl),
				restIvs,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		} else {
			alt := xaAirRaLxPickFreeCsU(cands, active, rs, s, cm, cx, used, alVecRef(iv, 0))
			rl := func() any { if (alt >= 0) { return nil }; return xaAirRaLxRelocFind(iv, rs, s, cm, cands, cx, active, pm, used) }()
			if (alt >= 0) {
				return xaAirRaLxAssignU(
					iv,
					rs,
					alt,
					alVecRef(names, alt),
					restIvs,
					cx,
					locMap,
					active,
					spills,
					wst,
					used,
					pm,
				)
			} else if (!(rl == nil)) {
				return xaAirRaLxMoveU(
					iv,
					rs,
					nth(0, rl),
					nth(1, rl),
					nth(2, rl),
					restIvs,
					cx,
					locMap,
					active,
					spills,
					wst,
					used,
					pm,
				)
			} else {
				wm := func() any {
					if vecp(wst) {
						return xaAirRaComputeWeightsTgt(
							alVecRef(wst, 1),
							alVecRef(wst, 2),
							func() any { if (alLen(wst) > 3) { return alVecRef(wst, 3) }; return nil }(),
							alVecRef(cx, 0),
						)
					} else {
						return wst
					}
				}()
				ivW := xaAirRaIvWeight(alVecRef(iv, 0), wm)
				he := func() any { if (alLen(cx) > 18) { return alVecRef(cx, 18) }; return -1 }()
				ivLen := xaAirRaRangesLenHot(rs, s, he)
				ivD := xaAirRaDensityLen(ivW, ivLen)
				fconf := xaAirRaLxConflict(alVecRef(active, fi), rs, s, nil)
				fok := func() any {
					if pairp(fconf) {
						return (xaAirRaEvictOneW(fconf, s, he, ivLen, ivD, ivW, wm) >= 0)
					} else if alEq(fconf, alSym("many")) {
						return (!(xaAirRaEvictMany(alVecRef(active, fi), rs, s, he, ivD, ivW, wm) == nil))
					} else {
						return nil
					}
				}()
				ev := func() any { if alTruthy(fok) { return fi }; return xaAirRaLxFindEvict(cands, active, rs, s, cm, he, ivLen, ivD, ivW, wm, -1, 0, -1) }()
				return xaAirRaLxEvictU(iv, rs, ev, restIvs, cx, locMap, active, spills, wm, used, pm)
			}
		}
	}
}

// Unboxed hint tiers: priority partner, primary vs commutative tie (preferring a matching partner), then fallback.
// local
func xaAirRaLxStepHintsU(iv any, s int64, rs any, cm any, cands any, cmask any, restIvs any, cx any, locMap any, active any, spills any, wst any, used int64, pm any) any {
	names := alVecRef(cx, 4)
	idxM := alVecRef(cx, 5)
	pf := xaAirRaLxPartnerPre(iv, cmask, active, rs, s, cm, locMap, idxM, cx)
	if (pf >= 0) {
		return xaAirRaLxAssignU(
			iv,
			rs,
			pf,
			alVecRef(names, pf),
			restIvs,
			cx,
			locMap,
			active,
			spills,
			wst,
			used,
			pm,
		)
	} else {
		tied := alVecRef(iv, 7)
		tloc := func() any { if (tied == nil) { return nil }; return alGet(locMap, tied) }()
		ti := func() any { if stringp(tloc) { return xaAirRaLxCandIdx(tloc, idxM, cmask) }; return -1 }()
		tiOk := alAnd(
			(ti >= 0),
			func() any {
				return alAnd(
					((cm & alWrap(alShl(1, ti))) == 0),
					func() any {
						return func() any {
							tocc := alVecRef(active, ti)
							return alOr(xaAirRaLxFitsP(tocc, rs, s), func() any { return xaAirRaLxCopyFitsP(tocc, iv, rs, s) })
						}()
					},
				)
			},
		)
		t2 := xaAirRaIvTied2(iv)
		t2loc := func() any { if (t2 == nil) { return nil }; return alGet(locMap, t2) }()
		t2i := func() any { if stringp(t2loc) { return xaAirRaLxCandIdx(t2loc, idxM, cmask) }; return -1 }()
		t2Ok := alAnd(
			(t2i >= 0),
			func() any {
				return alAnd(
					(!(t2i == ti)),
					func() any {
						return alAnd(
							((cm & alWrap(alShl(1, t2i))) == 0),
							func() any {
								return func() any {
									t2occ := alVecRef(active, t2i)
									return alOr(xaAirRaLxFitsP(t2occ, rs, s), func() any { return xaAirRaLxCopyFitsP(t2occ, iv, rs, s) })
								}()
							},
						)
					},
				)
			},
		)
		if (alTruthy(tiOk) && alTruthy(t2Ok)) {
			hasLink := ((!(xaAirRaIvEin(iv) == nil)) ||
				(!(xaAirRaIvEout(iv) == nil)) ||
				((alLen(cx) > 16) && (!(alGet(alVecRef(cx, 16), alVecRef(iv, 0)) == nil))))
			pp0 := func() any { if alTruthy(hasLink) { return xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx) }; return -1 }()
			pp := func() any { if ((!alTruthy(hasLink)) || (pp0 >= 0)) { return pp0 }; return xaAirRaLxChainPartner(iv, cmask, active, rs, s, cm, locMap, idxM, cx) }()
			pick := func() any { if (pp == t2i) { return t2i }; return ti }()
			return xaAirRaLxAssignU(
				iv,
				rs,
				pick,
				alVecRef(names, pick),
				restIvs,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		} else if alTruthy(tiOk) {
			return xaAirRaLxAssignU(
				iv,
				rs,
				ti,
				alVecRef(names, ti),
				restIvs,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		} else if alTruthy(t2Ok) {
			return xaAirRaLxAssignU(
				iv,
				rs,
				t2i,
				alVecRef(names, t2i),
				restIvs,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		} else {
			return xaAirRaLxStepRestU(
				iv,
				s,
				rs,
				cm,
				cands,
				cmask,
				restIvs,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		}
	}
}

// Unboxed fallback tiers: edge-copy partner, chain partner, entry preference, free reg, relocation, eviction.
// local
func xaAirRaLxStepRestU(iv any, s int64, rs any, cm any, cands any, cmask any, restIvs any, cx any, locMap any, active any, spills any, wst any, used int64, pm any) any {
	names := alVecRef(cx, 4)
	idxM := alVecRef(cx, 5)
	pp := xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx)
	if (pp >= 0) {
		return xaAirRaLxAssignU(
			iv,
			rs,
			pp,
			alVecRef(names, pp),
			restIvs,
			cx,
			locMap,
			active,
			spills,
			wst,
			used,
			pm,
		)
	} else {
		cp := xaAirRaLxChainPartner(iv, cmask, active, rs, s, cm, locMap, idxM, cx)
		pf := func() any { if (cp >= 0) { return cp }; return xaAirRaLxCandIdx(alVecRef(iv, 10), idxM, cmask) }()
		if ((pf >= 0) &&
			((cm & alWrap(alShl(1, pf))) == 0) &&
			alTruthy(xaAirRaLxFitsP(alVecRef(active, pf), rs, s))) {
			return xaAirRaLxAssignU(
				iv,
				rs,
				pf,
				alVecRef(names, pf),
				restIvs,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		} else {
			r := xaAirRaLxPickFreeCsU(cands, active, rs, s, cm, cx, used, alVecRef(iv, 0))
			rl := func() any { if (r >= 0) { return nil }; return xaAirRaLxRelocFind(iv, rs, s, cm, cands, cx, active, pm, used) }()
			if (r >= 0) {
				return xaAirRaLxAssignU(
					iv,
					rs,
					r,
					alVecRef(names, r),
					restIvs,
					cx,
					locMap,
					active,
					spills,
					wst,
					used,
					pm,
				)
			} else if (!(rl == nil)) {
				return xaAirRaLxMoveU(
					iv,
					rs,
					nth(0, rl),
					nth(1, rl),
					nth(2, rl),
					restIvs,
					cx,
					locMap,
					active,
					spills,
					wst,
					used,
					pm,
				)
			} else {
				wm := func() any {
					if vecp(wst) {
						return xaAirRaComputeWeightsTgt(
							alVecRef(wst, 1),
							alVecRef(wst, 2),
							func() any { if (alLen(wst) > 3) { return alVecRef(wst, 3) }; return nil }(),
							alVecRef(cx, 0),
						)
					} else {
						return wst
					}
				}()
				ivW := xaAirRaIvWeight(alVecRef(iv, 0), wm)
				he := func() any { if (alLen(cx) > 18) { return alVecRef(cx, 18) }; return -1 }()
				ivLen := xaAirRaRangesLenHot(rs, s, he)
				ev := xaAirRaLxFindEvict(
					cands,
					active,
					rs,
					s,
					cm,
					he,
					ivLen,
					xaAirRaDensityLen(ivW, ivLen),
					ivW,
					wm,
					-1,
					0,
					-1,
				)
				return xaAirRaLxEvictU(iv, rs, ev, restIvs, cx, locMap, active, spills, wm, used, pm)
			}
		}
	}
}

// Unboxed linear-scan driver across `sorted-ivs` (zero per-vreg `st` boxing allocations).
// local
func xaAirRaLsLoopU(sortedIvs any, cx any, locMap any, active any, spills any, wst any, used int64, pm any) any {
	if (sortedIvs == nil) {
		return []any{locMap, active, spills, wst, used, pm}
	} else {
		iv := alHead(sortedIvs)
		rest := alTail(sortedIvs)
		s := alVecRef(iv, 2)
		code0 := xaAirRaLxCandCode(iv, alVecRef(cx, 3))
		rp := alVecRef(cx, 12)
		valP := (numberp(code0) && (code0 == 1) && (s >= 0))
		hot := alAnd(
			valP,
			func() any {
				return alAnd((!(rp == nil)), func() any { return xaAirRaRawHotP(rp, xaAirRaIvRanges(iv)) })
			},
		)
		code := func() any { if alTruthy(hot) { return 9 }; return code0 }()
		cands := func() any { if (code == nil) { return nil }; return alVecRef(alVecRef(cx, 6), code) }()
		pmask := alVecRef(cx, 7)
		if (cands == nil) {
			return xaAirRaLsLoopU(rest, cx, locMap, active, alCons(iv, spills), wst, used, pm)
		} else if (s < 0) {
			return xaAirRaLxAssignU(
				iv,
				nil,
				alHead(cands),
				alVecRef(alVecRef(cx, 4), alHead(cands)),
				rest,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		} else if alTruthy(hot) {
			rfree := xaAirRaLxFreePass(
				alVecRef(alVecRef(cx, 6), 0),
				active,
				xaAirRaIvRanges(iv),
				s,
				xaAirRaLxClobMask(iv, cx),
				nil,
				-1,
			)
			hmask := func() any { if (rfree >= 0) { return alVecRef(pmask, 0) }; return alVecRef(pmask, 1) }()
			return xaAirRaLxStepLiveU(iv, s, cands, hmask, rest, cx, locMap, active, spills, wst, used, pm)
		} else if (alTruthy(valP) && alHas(alVecRef(cx, 13), xaAirRaIvClass(iv))) {
			return xaAirRaLxStepLiveU(
				iv,
				s,
				cands,
				xaAirRaBmAndnot(alVecRef(pmask, 1), alVecRef(pmask, 0)),
				rest,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		} else {
			return xaAirRaLxStepLiveU(
				iv,
				s,
				cands,
				alVecRef(pmask, code),
				rest,
				cx,
				locMap,
				active,
				spills,
				wst,
				used,
				pm,
			)
		}
	}
}

// Runs the unboxed linear-scan allocator from fresh containers for `target` and weight slot `wst`, ordering equal-start
// partnered block params first and refilling any earlier-spilled intervals whose blocking occupant was later evicted.
// local
func xaAirRaLsRun(sortedIvs any, cx any, target any, wst any) any {
	n := alLen(xaAirRaTgtRegNames(target))
	ordIvs := xaAirRaPrioSameStart(sortedIvs, nil)
	st := xaAirRaLsLoopU(
		ordIvs,
		cx,
		map[any]any{},
		xaAirListToVec(xaAirRaLxNils(n, nil)),
		nil,
		wst,
		0,
		i64VecMake(n, -1),
	)
	return xaAirRaLxRefillSpills(ordIvs, cx, st)
}

// Drives the linear-scan allocator across all intervals sorted by start position.
func xaAirRaLsLoop(sortedIvs any, cx any, st any) any {
	if (sortedIvs == nil) {
		return st
	} else {
		return xaAirRaLsLoop(alTail(sortedIvs), cx, xaAirRaLsStep(alHead(sortedIvs), cx, st))
	}
}

// Initial linear-scan state for `target` (one empty occupancy list per numbered register) with weight slot `wst`.
func xaAirRaLxInitSt(target any, wst any) any {
	n := alLen(xaAirRaTgtRegNames(target))
	return []any{map[any]any{}, xaAirListToVec(xaAirRaLxNils(n, nil)), nil, wst, 0, i64VecMake(n, -1)}
}

// A list of `n` nils.
func xaAirRaLxNils(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaAirRaLxNils(alWrap((n - 1)), alCons(nil, acc))
	}
}

// Collects the set of all physical registers actually assigned to at least one vreg.
func xaAirRaCollectUsedRegsMap(vregs []any, i int64, n int64, locMap map[any]any, usedM XaAirRaStrSet) XaAirRaStrSet {
	if (i >= n) {
		return usedM
	} else {
		vid := alVecRef(alVecRef(vregs, i), 0)
		loc := alGet(locMap, vid)
		if stringp(loc) {
			return xaAirRaCollectUsedRegsMap(vregs, alWrap((i + 1)), n, locMap, alPut(usedM, loc, true))
		} else {
			return xaAirRaCollectUsedRegsMap(vregs, alWrap((i + 1)), n, locMap, usedM)
		}
	}
}

// Filters a target callee-saved register list down to registers used by the allocation, preserving canonical ABI order.
func xaAirRaFilterOrderedUsed(regs XaAirRaRegList, usedM XaAirRaStrSet, acc XaAirRaRegList) XaAirRaRegList {
	if (regs == nil) {
		return reverse(acc)
	} else {
		r := alHead(regs)
		if alHas(usedM, r) {
			return xaAirRaFilterOrderedUsed(alTail(regs), usedM, alCons(r, acc))
		} else {
			return xaAirRaFilterOrderedUsed(alTail(regs), usedM, acc)
		}
	}
}

// Shifts spilled `(gc-slot i)` indices up by `k` to reserve low GC slots `0..k-1` for callee-saved root registers.
// !unique: accM: !map
func xaAirRaOffsetGcLocMap(vregs any, i any, n any, k any, locMap any, accM map[any]any, accList any) any {
	if (i >= n) {
		return alCons(accM, xaAirListToVec(reverse(accList)))
	} else {
		vid := alVecRef(alVecRef(vregs, i), 0)
		loc := alGet(locMap, vid)
		nloc := func() any { if ((k > 0) && alTruthy(xaAirRaGcSlotP(loc))) { return []any{alSym("gc-slot"), alWrap((k + nth(1, loc)))} }; return loc }()
		return xaAirRaOffsetGcLocMap(
			vregs,
			alWrap((i + 1)),
			n,
			k,
			locMap,
			alPut(accM, vid, nloc),
			alCons(nloc, accList),
		)
	}
}

// Post-allocation constraint-lowering pass over every minst (shared by BOTH allocate and allocate-fast!):
// - Pre-inst: (use vid (fixed preg)) where loc != preg -> (ipos, vid, 'fixup-in, preg, loc, in-fl-pre, 'mov-noflags)
// - Pre-inst: (use vid any/...) where loc is a slot -> (ipos, vid, 'reload, 'scratch-tmp, loc, in-fl-pre, 'mov-noflags)
// - Pre-inst: (def dvid (tied use-idx)) where loc(dvid) != loc(uvid) -> (ipos, dvid, 'tied-copy, loc(dvid), loc(uvid), in-fl-pre, 'mov-noflags)
// - Post-inst: (def dvid (fixed preg)) where loc != preg -> (dpos, dvid, 'fixup-out, loc, preg, in-fl-post, 'mov-noflags)
// - Post-inst: (def dvid non-fixed) where loc is a slot -> (dpos, dvid, 'spill, loc, 'scratch-tmp, in-fl-post, 'mov-noflags)
func xaAirRaLowerUses(uses any, ipos any, locMap any, inFlPre any, acc any) any {
	if (uses == nil) {
		return acc
	} else {
		u := alHead(uses)
		vid := alVecRef(u, 1)
		con := alVecRef(u, 2)
		loc := alGet(locMap, vid)
		if (pairp(con) && alEq(alHead(con), alSym("fixed"))) {
			preg := nth(1, con)
			if alEqual(loc, preg) {
				return xaAirRaLowerUses(alTail(uses), ipos, locMap, inFlPre, acc)
			} else {
				return xaAirRaLowerUses(
					alTail(uses),
					ipos,
					locMap,
					inFlPre,
					alCons([]any{ipos, vid, alSym("fixup-in"), preg, loc, inFlPre, alSym("mov-noflags")}, acc),
				)
			}
		} else if alTruthy(xaAirRaAnySlotP(loc)) {
			return xaAirRaLowerUses(
				alTail(uses),
				ipos,
				locMap,
				inFlPre,
				alCons([]any{ipos, vid, alSym("reload"), alSym("scratch-tmp"), loc, inFlPre, alSym("mov-noflags")}, acc),
			)
		} else {
			return xaAirRaLowerUses(alTail(uses), ipos, locMap, inFlPre, acc)
		}
	}
}

// Emits pre-inst `tied-copy` moves and post-inst `fixup-out`/`spill` moves for each instruction's def operands.
func xaAirRaLowerDefs(defs any, uses any, ipos any, locMap any, frCur any, inFlPre any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		dvid := alVecRef(d, 1)
		con := alVecRef(d, 2)
		dpos := func() any { if alEq(con, alSym("early")) { return ipos }; return alWrap((ipos + 1)) }()
		dloc := alGet(locMap, dvid)
		inFlPost := xaAirRaInFlagPostSortedP(dpos, frCur)
		acc1 := func() any {
			if (pairp(con) && alEq(alHead(con), alSym("tied")) && pairp(alTail(con))) {
				uidx := nth(1, con)
				if (numberp(uidx) && (uidx >= 0) && (uidx < xaListLen(uses))) {
					uvid := alVecRef(nth(uidx, uses), 1)
					uloc := alGet(locMap, uvid)
					if alEqual(dloc, uloc) {
						return acc
					} else {
						return alCons([]any{ipos, dvid, alSym("tied-copy"), dloc, uloc, inFlPre, alSym("mov-noflags")}, acc)
					}
				} else {
					return acc
				}
			} else {
				return acc
			}
		}()
		acc2 := func() any {
			if (pairp(con) && alEq(alHead(con), alSym("fixed"))) {
				preg := nth(1, con)
				if alEqual(dloc, preg) {
					return acc1
				} else {
					return alCons([]any{dpos, dvid, alSym("fixup-out"), dloc, preg, inFlPost, alSym("mov-noflags")}, acc1)
				}
			} else if alTruthy(xaAirRaAnySlotP(dloc)) {
				return alCons([]any{dpos, dvid, alSym("spill"), dloc, alSym("scratch-tmp"), inFlPost, alSym("mov-noflags")}, acc1)
			} else {
				return acc1
			}
		}()
		return xaAirRaLowerDefs(alTail(defs), uses, ipos, locMap, frCur, inFlPre, acc2)
	}
}

// Walks one block's instructions in order to lower use and def operand constraints while tracking flag liveness.
func xaAirRaLowerInsts(minsts any, i any, n any, bstart any, locMap any, frCur any, acc any) any {
	if (i >= n) {
		return alCons(acc, frCur)
	} else {
		ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
		frCur1 := xaAirRaAdvanceFr(ipos, frCur)
		mi := alVecRef(minsts, i)
		uses := alVecRef(mi, 1)
		defs := alVecRef(mi, 2)
		inFlPre := xaAirRaInFlagPreSortedP(ipos, frCur1)
		__th_1 := acc
		__th_2 := xaAirRaLowerUses(uses, ipos, locMap, inFlPre, __th_1)
		__th_3 := xaAirRaLowerDefs(defs, uses, ipos, locMap, frCur1, inFlPre, __th_2)
		return xaAirRaLowerInsts(minsts, alWrap((i + 1)), n, bstart, locMap, frCur1, __th_3)
	}
}

// Runs the post-allocation constraint-lowering pass across all blocks in RPO order.
func xaAirRaLowerConstraintsBlks(blks any, ord any, blkSpans any, locMap any, frCur any, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else {
		bid := alHead(ord)
		blk := alVecRef(blks, bid)
		bstart := alHead(alGet(blkSpans, bid))
		minsts := alVecRef(blk, 4)
		ir := xaAirRaLowerInsts(minsts, 0, alLen(minsts), bstart, locMap, frCur, acc)
		return xaAirRaLowerConstraintsBlks(blks, alTail(ord), blkSpans, locMap, alTail(ir), alHead(ir))
	}
}

// Segregate 16-byte SIMD slots on 16-byte boundaries before 8-byte scalar slots
func xaAirRaRawLayoutStats(i any, rawNext any, rawSizes any, n16 any, n8 any) any {
	if (i >= rawNext) {
		return alCons(n16, n8)
	} else {
		sz0 := alGet(rawSizes, i)
		sz := func() any { if (sz0 == nil) { return 8 }; return sz0 }()
		if (sz > 8) {
			return xaAirRaRawLayoutStats(alWrap((i + 1)), rawNext, rawSizes, alWrap((n16 + 1)), n8)
		} else {
			return xaAirRaRawLayoutStats(alWrap((i + 1)), rawNext, rawSizes, n16, alWrap((n8 + 1)))
		}
	}
}

// Pairs each saved GC root register with its dedicated low GC slot index `0..k-1`.
func xaAirRaMkSavedRootSlots(roots any, idx any, acc any) any {
	if (roots == nil) {
		return reverse(acc)
	} else {
		return xaAirRaMkSavedRootSlots(
			alTail(roots),
			alWrap((idx + 1)),
			alCons(alCons(idx, alHead(roots)), acc),
		)
	}
}

// Region-based arena-exit scrub plan:
// - live-locs: ONLY locations of vregs truly live ACROSS ae-pos (inside one of their live ranges) (NEVER res-vids!)
// - scrub-locs: locations of ALL val vregs born in closing-rid (regardless of linear position!)
//               not live across ae-pos.
func xaAirRaLiveAcrossAeLocs(ivs any, aePos any, locMap any, accM any) any {
	if (ivs == nil) {
		return accM
	} else {
		iv := alHead(ivs)
		vid := alVecRef(iv, 0)
		rk := xaAirRaRepKind(alVecRef(iv, 1))
		s := alVecRef(iv, 2)
		liveP := alAnd(
			(s >= 0),
			func() any {
				return alAnd((s < aePos), func() any { return xaAirRaRangesAcrossP(xaAirRaIvRanges(iv), aePos) })
			},
		)
		if (alTruthy(liveP) && alEq(rk, alSym("val"))) {
			loc := alGet(locMap, vid)
			if (!(loc == nil)) {
				return xaAirRaLiveAcrossAeLocs(alTail(ivs), aePos, locMap, alPut(accM, loc, true))
			} else {
				return xaAirRaLiveAcrossAeLocs(alTail(ivs), aePos, locMap, accM)
			}
		} else {
			return xaAirRaLiveAcrossAeLocs(alTail(ivs), aePos, locMap, accM)
		}
	}
}

// Collects GC slots and root registers holding dead `val` vregs born in `closing-rid` that must be zeroed at arena exit.
func xaAirRaScrubLocsForAe(ivs any, closingRid any, resVids any, liveLocs any, locMap any, target any, seen any, acc any) any {
	if (ivs == nil) {
		return reverse(acc)
	} else {
		iv := alHead(ivs)
		vid := alVecRef(iv, 0)
		rk := xaAirRaRepKind(alVecRef(iv, 1))
		abRid := alVecRef(iv, 8)
		matchesRegion := ((!(abRid == nil)) && ((closingRid == nil) || (abRid == closingRid)))
		if (alTruthy(matchesRegion) &&
			alEq(rk, alSym("val")) &&
			(!(alTruthy(xaAirRaInListP(vid, resVids))))) {
			loc := alGet(locMap, vid)
			if (loc == nil) {
				return xaAirRaScrubLocsForAe(alTail(ivs), closingRid, resVids, liveLocs, locMap, target, seen, acc)
			} else {
				scrubbable := alOr(
					xaAirRaGcSlotP(loc),
					func() any {
						return alAnd(stringp(loc), func() any { return xaAirRaTgtIsRootP(target, loc) })
					},
				)
				if (alTruthy(scrubbable) && (!(alHas(liveLocs, loc))) && (!(alHas(seen, loc)))) {
					return xaAirRaScrubLocsForAe(
						alTail(ivs),
						closingRid,
						resVids,
						liveLocs,
						locMap,
						target,
						alPut(seen, loc, true),
						alCons(loc, acc),
					)
				} else {
					return xaAirRaScrubLocsForAe(alTail(ivs), closingRid, resVids, liveLocs, locMap, target, seen, acc)
				}
			}
		} else {
			return xaAirRaScrubLocsForAe(alTail(ivs), closingRid, resVids, liveLocs, locMap, target, seen, acc)
		}
	}
}

// Builds the `(ae-pos scrub-locs)` scrub plan for every `h.arena.exit` instruction in the function.
func xaAirRaBuildScrubPlan(aeList any, ivs any, locMap any, target any, acc any) any {
	if (aeList == nil) {
		return reverse(acc)
	} else {
		ae := alHead(aeList)
		aePos := nth(0, ae)
		resVids := nth(1, ae)
		closingRid := nth(2, ae)
		liveLocs := xaAirRaLiveAcrossAeLocs(ivs, aePos, locMap, map[any]any{})
		scrubLocs := xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, map[any]any{}, nil)
		return xaAirRaBuildScrubPlan(alTail(aeList), ivs, locMap, target, alCons([]any{aePos, scrubLocs}, acc))
	}
}

// Returns the suffix of `ord` whose first block's linear span `[lo, hi)` contains `pos` (nil when none does).
// Arena exits are visited in ascending position order, so each lookup resumes from the previous suffix (O(B + E)).
func xaAirRaFindPosBlkRest(ord any, blkSpans any, pos any) any {
	if (ord == nil) {
		return nil
	} else {
		sp := alGet(blkSpans, alHead(ord))
		if ((!(sp == nil)) && (pos >= alHead(sp)) && (pos < alTail(sp))) {
			return ord
		} else {
			return xaAirRaFindPosBlkRest(alTail(ord), blkSpans, pos)
		}
	}
}

// Moves the pending arena-exit candidates read by `opnds` from `pend` into `live`; returns `(vec pend live)`.
func xaAirRaAeMarkUses(opnds any, pend any, live any) any {
	if (opnds == nil) {
		return []any{pend, live}
	} else {
		v := alVecRef(alHead(opnds), 1)
		if alHas(pend, v) {
			return xaAirRaAeMarkUses(alTail(opnds), alDel(pend, v), alPut(live, v, true))
		} else {
			return xaAirRaAeMarkUses(alTail(opnds), pend, live)
		}
	}
}

// Drops the pending candidates redefined by `opnds` (block params or defs): they are dead on this path.
func xaAirRaAeKillVids(vids any, pend any) any {
	if (vids == nil) {
		return pend
	} else if alHas(pend, alHead(vids)) {
		return xaAirRaAeKillVids(alTail(vids), alDel(pend, alHead(vids)))
	} else {
		return xaAirRaAeKillVids(alTail(vids), pend)
	}
}

// Scans `minsts[i..n-1]` once for every pending candidate (uses before defs, like the exact checker), stopping early
// when nothing is pending; returns `(vec pend live steps)`.
func xaAirRaAeMscan(minsts any, i any, n any, pend any, live any, steps any) any {
	if ((i >= n) || (alLen(pend) == 0)) {
		return []any{pend, live, steps}
	} else {
		mi := alVecRef(minsts, i)
		ul := xaAirRaAeMarkUses(alVecRef(mi, 1), pend, live)
		p1 := xaAirRaAeKillVids(xaAirRaLivOpndsVids(alVecRef(mi, 2), nil), alVecRef(ul, 0))
		return xaAirRaAeMscan(minsts, alWrap((i + 1)), n, p1, alVecRef(ul, 1), alWrap((steps + 1)))
	}
}

// Moves pending candidates read as sources by the outgoing edge-copy pairs `pairs` into `live`; returns `(vec pend live)`.
func xaAirRaAeMarkEcPairs(pairs any, pend any, live any) any {
	if (pairs == nil) {
		return []any{pend, live}
	} else {
		v := alTail(alHead(pairs))
		if alHas(pend, v) {
			return xaAirRaAeMarkEcPairs(alTail(pairs), alDel(pend, v), alPut(live, v, true))
		} else {
			return xaAirRaAeMarkEcPairs(alTail(pairs), pend, live)
		}
	}
}

// Applies every outgoing edge-copy list of a block (they read at block end) to the pending set; returns `(vec pend live)`.
func xaAirRaAeMarkEcs(ecs any, pend any, live any) any {
	if (ecs == nil) {
		return []any{pend, live}
	} else {
		r := xaAirRaAeMarkEcPairs(nth(1, alHead(ecs)), pend, live)
		return xaAirRaAeMarkEcs(alTail(ecs), alVecRef(r, 0), alVecRef(r, 1))
	}
}

// Pushes `(succ . pend)` worklist entries for every successor of a block that still has pending candidates.
func xaAirRaAePushSuccs(succs any, pend any, wl any) any {
	if (succs == nil) {
		return wl
	} else {
		return xaAirRaAePushSuccs(alTail(succs), pend, alCons(alCons(alHead(succs), pend), wl))
	}
}

// Returns the keys `ks` of a pending set that were not yet propagated through a block entry (`seen-b` may be nil).
func xaAirRaAeUnseen(ks any, seenB any, acc any) any {
	if (ks == nil) {
		return acc
	} else if ((!(seenB == nil)) && alHas(seenB, alHead(ks))) {
		return xaAirRaAeUnseen(alTail(ks), seenB, acc)
	} else {
		return xaAirRaAeUnseen(alTail(ks), seenB, alPut(acc, alHead(ks), true))
	}
}

// Adds the keys `ks` to the per-block seen set `seen-b` (nil when empty).
func xaAirRaAeSeenAdd(ks any, seenB any) any {
	if (ks == nil) {
		return seenB
	} else {
		return xaAirRaAeSeenAdd(
			alTail(ks),
			alPut(func() any { if (seenB == nil) { return map[any]any{} }; return seenB }(), alHead(ks), true),
		)
	}
}

// Forward worklist of one arena exit's liveness pass: each `(bid . pend)` entry only propagates candidates not yet seen
// at that block entry, so every (block, candidate) pair is scanned at most once. Returns `(vec live steps)`, or nil once
// `steps` exceeds `budget` (the caller then falls back to the linear-span check).
func xaAirRaAePassLoop(blks any, wl any, seen any, live any, ncand any, steps any, budget any) any {
	if ((wl == nil) || (alLen(live) >= ncand)) {
		return []any{live, steps}
	} else if (steps > budget) {
		return nil
	} else {
		ent := alHead(wl)
		b := alHead(ent)
		seenB := alGet(seen, b)
		new_2 := xaAirRaAeUnseen(mapKeys(alTail(ent)), seenB, map[any]any{})
		if (alLen(new_2) == 0) {
			return xaAirRaAePassLoop(blks, alTail(wl), seen, live, ncand, alWrap((steps + 1)), budget)
		} else {
			blk := alVecRef(blks, b)
			seen1 := alPut(seen, b, xaAirRaAeSeenAdd(mapKeys(new_2), seenB))
			p0 := xaAirRaAeKillVids(alVecRef(blk, 3), new_2)
			minsts := alVecRef(blk, 4)
			sc := xaAirRaAeMscan(minsts, 0, alLen(minsts), p0, live, alWrap((steps + 1)))
			ec := xaAirRaAeMarkEcs(alVecRef(blk, 6), alVecRef(sc, 0), alVecRef(sc, 1))
			pend := alVecRef(ec, 0)
			return xaAirRaAePassLoop(
				blks,
				func() any { if (alLen(pend) == 0) { return alTail(wl) }; return xaAirRaAePushSuccs(alVecRef(blk, 5), pend, alTail(wl)) }(),
				seen1,
				alVecRef(ec, 1),
				ncand,
				alVecRef(sc, 2),
				budget,
			)
		}
	}
}

// Steps the active catch stack through `minsts[i..lim-1]` (before an arena exit) and returns `(cstk . ce-rem)`.
func xaAirRaAePostCstkPre(minsts any, i any, lim any, cstk any, ceRem any) any {
	if (i >= lim) {
		return alCons(cstk, ceRem)
	} else {
		fl := xaAirRaMinstFlags(alVecRef(minsts, i))
		ceHit := (pairp(ceRem) && (alHead(alHead(ceRem)) == i))
		ceNext := func() any { if alTruthy(ceHit) { return alTail(ceRem) }; return ceRem }()
		cstk1 := func() any {
			if alTruthy(ceHit) {
				return alCons(alTail(alHead(ceRem)), cstk)
			} else if (!((fl & 128) == 0)) {
				if pairp(cstk) {
					return alTail(cstk)
				} else {
					return nil
				}
			} else {
				return cstk
			}
		}()
		return xaAirRaAePostCstkPre(minsts, alWrap((i + 1)), lim, cstk1, ceNext)
	}
}

// Collects abnormal handler targets reachable from `minsts[i..n-1]` (strictly after an arena exit).
func xaAirRaAePostAbnSuf(minsts any, i any, n any, cstk any, ceRem any, abnAcc any) any {
	if (i >= n) {
		return abnAcc
	} else {
		mi := alVecRef(minsts, i)
		fl := xaAirRaMinstFlags(mi)
		ceHit := (pairp(ceRem) && (alHead(alHead(ceRem)) == i))
		ceNext := func() any { if alTruthy(ceHit) { return alTail(ceRem) }; return ceRem }()
		if alTruthy(ceHit) {
			hid := alTail(alHead(ceRem))
			return xaAirRaAePostAbnSuf(minsts, alWrap((i + 1)), n, alCons(hid, cstk), ceNext, alCons(hid, abnAcc))
		} else if (!((fl & 128) == 0)) {
			return xaAirRaAePostAbnSuf(
				minsts,
				alWrap((i + 1)),
				n,
				func() any { if pairp(cstk) { return alTail(cstk) }; return nil }(),
				ceNext,
				abnAcc,
			)
		} else if (pairp(cstk) &&
			((!((fl & 19) == 0)) ||
				alEqual(alVecRef(mi, 0), "h.catch-ret") ||
				alEqual(alVecRef(mi, 0), "trap"))) {
			return xaAirRaAePostAbnSuf(minsts, alWrap((i + 1)), n, cstk, ceNext, xaAppendFast(cstk, abnAcc))
		} else {
			return xaAirRaAePostAbnSuf(minsts, alWrap((i + 1)), n, cstk, ceNext, abnAcc)
		}
	}
}

// Exact successor list reachable strictly after instruction index `i0 - 1` (`h.arena.exit`) in a block carrying
// abnormal catch edges: all normal successors plus handlers active at calls or catches in `minsts[i0..n-1]`.
func xaAirRaAePostSuccs(blk any, inCstk any, i0 any) any {
	minsts := xaAirRaMblkMinsts(blk)
	n := alLen(minsts)
	iLim := func() any {
		if (i0 < 0) {
			return 0
		} else if (i0 > n) {
			return n
		} else {
			return i0
		}
	}()
	pre := xaAirRaAePostCstkPre(minsts, 0, iLim, inCstk, xaAirRaMblkCatchEnters(blk))
	abn := xaAirRaAePostAbnSuf(minsts, iLim, n, alHead(pre), alTail(pre), nil)
	ns := xaAirRaMblkNormSuccs(blk)
	if (abn == nil) {
		return ns
	} else {
		return xaAirRaIsetUnion(ns, xaAirRaIsetFromList(abn))
	}
}

// Adds every vreg in `vids` not in `excl` to live map `m`.
func xaAirRaAeAddLiveVids(vids any, excl any, m any) any {
	if (vids == nil) {
		return m
	} else if alHas(excl, alHead(vids)) {
		return xaAirRaAeAddLiveVids(alTail(vids), excl, m)
	} else {
		return xaAirRaAeAddLiveVids(alTail(vids), excl, alPut(m, alHead(vids), true))
	}
}

// Adds edge-copy source vregs from `pairs` into live map `m`.
func xaAirRaAeAddEcPairs(pairs any, m any) any {
	if (pairs == nil) {
		return m
	} else {
		return xaAirRaAeAddEcPairs(alTail(pairs), alPut(m, alTail(alHead(pairs)), true))
	}
}

// Adds outgoing edge-copy sources for edges targeting any block in `ps-m` into live map `m`.
func xaAirRaAeAddEcs(ecs any, psM any, m any) any {
	if (ecs == nil) {
		return m
	} else {
		e := alHead(ecs)
		return xaAirRaAeAddEcs(
			alTail(ecs),
			psM,
			func() any { if alHas(psM, nth(0, e)) { return xaAirRaAeAddEcPairs(nth(1, e), m) }; return m }(),
		)
	}
}

// Builds the exact live-out map for successors `succs` (excluding each successor's formal block parameters).
func xaAirRaAeSuccsLiveOut(succs any, blks any, nblks any, liveIn any, m any) any {
	if (succs == nil) {
		return m
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < nblks) && (s < alLen(liveIn))) {
			lin := alVecRef(liveIn, s)
			pm := xaAirRaWlSetLoop(alVecRef(alVecRef(blks, s), 3), map[any]any{})
			return xaAirRaAeSuccsLiveOut(alTail(succs), blks, nblks, liveIn, xaAirRaAeAddLiveVids(lin, pm, m))
		} else {
			return xaAirRaAeSuccsLiveOut(alTail(succs), blks, nblks, liveIn, m)
		}
	}
}

// Backward live-set scan over `minsts[i..stop]` (from block end down to `stop = i_ae + 1`).
func xaAirRaAeBwdScan(minsts any, i any, stop any, live any) any {
	if (i < stop) {
		return live
	} else {
		mi := alVecRef(minsts, i)
		__th_1 := live
		__th_2 := xaAirRaChkLiveKill(alVecRef(mi, 2), __th_1)
		__th_3 := xaAirRaChkLiveGen(alVecRef(mi, 1), __th_2)
		return xaAirRaAeBwdScan(minsts, alWrap((i - 1)), stop, __th_3)
	}
}

// Exact locations of `val` vregs truly live across `h.arena.exit` at index `i-ae` in a block carrying abnormal catch
// edges, excluding handlers that are no longer reachable from the block suffix `minsts[i-ae+1..n-1]`.
func xaAirRaAeExactLiveLocs(blks any, bid any, iAe any, liveIn any, cstkIn any, locMap any, vrepM any) any {
	blk := alVecRef(blks, bid)
	minsts := alVecRef(blk, 4)
	n := alLen(minsts)
	i0 := alWrap((iAe + 1))
	ps := xaAirRaAePostSuccs(blk, alGet(cstkIn, bid), i0)
	psM := xaAirRaWlSetLoop(ps, map[any]any{})
	lo0 := xaAirRaAeSuccsLiveOut(ps, blks, alLen(blks), liveIn, map[any]any{})
	lo1 := xaAirRaAeAddEcs(alVecRef(blk, 6), psM, lo0)
	liveAfter := xaAirRaAeBwdScan(minsts, alWrap((n - 1)), i0, lo1)
	dset := func() any { if ((iAe >= 0) && (iAe < n)) { return xaAirRaChkLiveGen(alVecRef(alVecRef(minsts, iAe), 2), map[any]any{}) }; return map[any]any{} }()
	return xaAirRaChkAeLiveLocs(mapKeys(liveAfter), dset, locMap, vrepM, map[any]any{})
}

// True when any `h.arena.exit` in `ae-list` resides in a block carrying abnormal catch edges (slot 9 present).
func xaAirRaAeAnyAbnP(aeList any, blks any, ordRem any, blkSpans any) any {
	if (aeList == nil) {
		return nil
	} else {
		ord1 := xaAirRaFindPosBlkRest(ordRem, blkSpans, nth(0, alHead(aeList)))
		if (ord1 == nil) {
			return xaAirRaAeAnyAbnP(alTail(aeList), blks, ordRem, blkSpans)
		} else if alTruthy(xaAirRaMblkHasNormSuccsP(alVecRef(blks, alHead(ord1)))) {
			return true
		} else {
			return xaAirRaAeAnyAbnP(alTail(aeList), blks, ord1, blkSpans)
		}
	}
}

// Builds the full-allocator scrub plan when at least one `h.arena.exit` shares a block with abnormal catch edges,
// using exact post-exit suffix liveness there so dead arena-born roots are scrubbed after an earlier `h.catch.exit`.
func xaAirRaBuildScrubPlanAbn(aeList any, blks any, ordRem any, blkSpans any, ivs any, locMap any, target any, liveIn any, cstkIn any, vrepM any, acc any) any {
	if (aeList == nil) {
		return reverse(acc)
	} else {
		ae := alHead(aeList)
		aePos := nth(0, ae)
		resVids := nth(1, ae)
		closingRid := nth(2, ae)
		ord1 := xaAirRaFindPosBlkRest(ordRem, blkSpans, aePos)
		aeBid := func() any { if (ord1 == nil) { return nil }; return alHead(ord1) }()
		liveLocs := func() any {
			if ((!(aeBid == nil)) && alTruthy(xaAirRaMblkHasNormSuccsP(alVecRef(blks, aeBid)))) {
				return xaAirRaAeExactLiveLocs(
					blks,
					aeBid,
					alWrap((alWrap(alDiv(alWrap((aePos - alHead(alGet(blkSpans, aeBid)))), 2)) - 1)),
					liveIn,
					cstkIn,
					locMap,
					vrepM,
				)
			} else {
				return xaAirRaLiveAcrossAeLocs(ivs, aePos, locMap, map[any]any{})
			}
		}()
		scrubLocs := xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, map[any]any{}, nil)
		return xaAirRaBuildScrubPlanAbn(
			alTail(aeList),
			blks,
			func() any { if (ord1 == nil) { return ordRem }; return ord1 }(),
			blkSpans,
			ivs,
			locMap,
			target,
			liveIn,
			cstkIn,
			vrepM,
			alCons([]any{aePos, scrubLocs}, acc),
		)
	}
}

// One exact forward liveness pass for ALL candidates `cands` (vid -> t) of the arena exit at `ae-pos` in block `ae-bid`:
// scans the rest of the exit block from the instruction after the exit, then the reachable CFG (filtering abnormal
// catch edges that are no longer reachable from the block suffix). Returns `(vec live steps)`, or nil on budget exhaust.
func xaAirRaAeLivePass(blks any, aeBid any, aeBs any, aePos any, cands any, cstkIn any, steps any, budget any) any {
	blk := alVecRef(blks, aeBid)
	minsts := alVecRef(blk, 4)
	n := alLen(minsts)
	i0 := alWrap(alDiv(alWrap((aePos - aeBs)), 2))
	sc := xaAirRaAeMscan(
		minsts,
		func() any { if (i0 < 0) { return 0 }; return i0 }(),
		n,
		cands,
		map[any]any{},
		alWrap((steps + 1)),
	)
	ec := xaAirRaAeMarkEcs(alVecRef(blk, 6), alVecRef(sc, 0), alVecRef(sc, 1))
	pend := alVecRef(ec, 0)
	if (alLen(pend) == 0) {
		return []any{alVecRef(ec, 1), alVecRef(sc, 2)}
	} else {
		ps := func() any { if alTruthy(xaAirRaMblkHasNormSuccsP(blk)) { return xaAirRaAePostSuccs(blk, alGet(cstkIn, aeBid), i0) }; return alVecRef(blk, 5) }()
		if (ps == nil) {
			return []any{alVecRef(ec, 1), alVecRef(sc, 2)}
		} else {
			return xaAirRaAePassLoop(
				blks,
				xaAirRaAePushSuccs(ps, pend, nil),
				map[any]any{},
				alVecRef(ec, 1),
				alLen(cands),
				alVecRef(sc, 2),
				budget,
			)
		}
	}
}

// Collects the `val` vregs whose linear span crosses `ae-pos` as `(vec cands vid->loc)` liveness candidates.
func xaAirRaAeSpanCands(ivs any, aePos any, locMap any, cands any, locs any) any {
	if (ivs == nil) {
		return []any{cands, locs}
	} else {
		iv := alHead(ivs)
		vid := alVecRef(iv, 0)
		s := alVecRef(iv, 2)
		loc := alGet(locMap, vid)
		if ((s >= 0) &&
			(s < aePos) &&
			alEq(xaAirRaRepKind(alVecRef(iv, 1)), alSym("val")) &&
			(!(loc == nil)) &&
			alTruthy(xaAirRaRangesAcrossP(xaAirRaIvRanges(iv), aePos))) {
			return xaAirRaAeSpanCands(alTail(ivs), aePos, locMap, alPut(cands, vid, true), alPut(locs, vid, loc))
		} else {
			return xaAirRaAeSpanCands(alTail(ivs), aePos, locMap, cands, locs)
		}
	}
}

// Maps the live candidate vids `ks` to the set of their locations.
func xaAirRaAeLiveLocs(ks any, locs any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirRaAeLiveLocs(alTail(ks), locs, alPut(acc, alGet(locs, alHead(ks)), true))
	}
}

// Total MIR instruction count of `blks[i..n-1]`, sizing the fast scrub-plan step budget.
func xaAirRaAeCountInsts(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirRaAeCountInsts(
			blks,
			alWrap((i + 1)),
			n,
			alWrap((acc + alWrap((1 + alLen(alVecRef(alVecRef(blks, i), 4)))))),
		)
	}
}

// Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with exact forward liveness and catch-stack-aware
// abnormal edge filtering (`cstk-in`), sharing one O(N) step budget across all exits.
func xaAirRaBuildScrubPlanFastCs(aeList any, blks any, ordRem any, blkSpans any, ivs any, locMap any, target any, cstkIn any, steps any, budget any, acc any) any {
	if (aeList == nil) {
		return reverse(acc)
	} else {
		ae := alHead(aeList)
		aePos := nth(0, ae)
		resVids := nth(1, ae)
		closingRid := nth(2, ae)
		ord1 := xaAirRaFindPosBlkRest(ordRem, blkSpans, aePos)
		aeBid := func() any { if (ord1 == nil) { return nil }; return alHead(ord1) }()
		cl := xaAirRaAeSpanCands(ivs, aePos, locMap, map[any]any{}, map[any]any{})
		cands := alVecRef(cl, 0)
		pass := func() any {
			if ((aeBid == nil) || (steps > budget) || (alLen(cands) == 0)) {
				return nil
			} else {
				return xaAirRaAeLivePass(
					blks,
					aeBid,
					alHead(alGet(blkSpans, aeBid)),
					aePos,
					cands,
					cstkIn,
					steps,
					budget,
				)
			}
		}()
		liveLocs := func() any {
			if (!(pass == nil)) {
				return xaAirRaAeLiveLocs(mapKeys(alVecRef(pass, 0)), alVecRef(cl, 1), map[any]any{})
			} else if (alLen(cands) == 0) {
				return map[any]any{}
			} else {
				return xaAirRaLiveAcrossAeLocs(ivs, aePos, locMap, map[any]any{})
			}
		}()
		steps1 := func() any {
			if (!(pass == nil)) {
				return alVecRef(pass, 1)
			} else if ((aeBid == nil) || (alLen(cands) == 0)) {
				return steps
			} else {
				return alWrap((budget + 1))
			}
		}()
		scrubLocs := xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, map[any]any{}, nil)
		return xaAirRaBuildScrubPlanFastCs(
			alTail(aeList),
			blks,
			func() any { if (ord1 == nil) { return ordRem }; return ord1 }(),
			blkSpans,
			ivs,
			locMap,
			target,
			cstkIn,
			steps1,
			budget,
			alCons([]any{aePos, scrubLocs}, acc),
		)
	}
}

// Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with one exact forward liveness pass per arena exit,
// so cold/catch siblings laid out after an exit never suppress its scrubs. All passes share one step budget linear in the
// function size (keeping the fallback allocator strictly O(N)); exits left once it runs out use the linear-span check.
func xaAirRaBuildScrubPlanFast(aeList any, blks any, ordRem any, blkSpans any, ivs any, locMap any, target any, steps any, budget any, acc any) any {
	return xaAirRaBuildScrubPlanFastCs(
		aeList,
		blks,
		ordRem,
		blkSpans,
		ivs,
		locMap,
		target,
		map[any]any{},
		steps,
		budget,
		acc,
	)
}

// Resolve edge-copies on all blocks using loc-map, tagging SIMD slots for class-safe cycle breaking
// Re-tags raw stack slots belonging to `simd` vregs as `simd-slot` so parallel-copy resolution uses 16-byte temps.
func xaAirRaParcopyTagLoc(vid any, loc any, vrepM any) any {
	if (alTruthy(xaAirRaRawSlotP(loc)) && (!(vrepM == nil))) {
		rep := xaAirRaVrepGet(vrepM, vid)
		if ((!(rep == nil)) && alEqual(rep, "simd")) {
			return []any{alSym("simd-slot"), nth(1, loc)}
		} else {
			return loc
		}
	} else {
		return loc
	}
}

// Maps `(dst-vid . src-vid)` edge-copy pairs into allocated physical locations with SIMD slot tagging.
func xaAirRaMapEcPairs(pairs any, locMap any, vrepM any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		p := alHead(pairs)
		dvid := alHead(p)
		svid := alTail(p)
		dloc := alGet(locMap, dvid)
		sloc := alGet(locMap, svid)
		if ((!(dloc == nil)) && (!(sloc == nil))) {
			return xaAirRaMapEcPairs(
				alTail(pairs),
				locMap,
				vrepM,
				alCons(alCons(xaAirRaParcopyTagLoc(dvid, dloc, vrepM), xaAirRaParcopyTagLoc(svid, sloc, vrepM)), acc),
			)
		} else {
			return xaAirRaMapEcPairs(alTail(pairs), locMap, vrepM, acc)
		}
	}
}

// Resolves every outgoing SSA edge-copy list of one block into sequentialized move lists.
func xaAirRaResolveBlkEcs(ecs any, bid any, locMap any, vrepM any, tmpReg any, acc any) any {
	if (ecs == nil) {
		return acc
	} else {
		e := alHead(ecs)
		sbid := nth(0, e)
		locPairs := xaAirRaMapEcPairs(nth(1, e), locMap, vrepM, nil)
		movs := xaAirRaResolveParcopy(locPairs, tmpReg)
		return xaAirRaResolveBlkEcs(
			alTail(ecs),
			bid,
			locMap,
			vrepM,
			tmpReg,
			alCons([]any{bid, sbid, movs}, acc),
		)
	}
}

// Resolves all CFG edge-copies across the function in RPO order using the target's reserved temp register.
func xaAirRaResolveAllParcopies(ord any, blks any, locMap any, vrepM any, tmpReg any, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else {
		bid := alHead(ord)
		blk := alVecRef(blks, bid)
		acc1 := xaAirRaResolveBlkEcs(alVecRef(blk, 6), bid, locMap, vrepM, tmpReg, acc)
		return xaAirRaResolveAllParcopies(alTail(ord), blks, locMap, vrepM, tmpReg, acc1)
	}
}

// Shifts every `gc-slot` index in `loc-map` up by `k` to make room for saved-root GC slots.
func xaAirRaOffsetGcLocOnly(vregs any, i any, n any, k any, locMap any) any {
	if (i >= n) {
		return locMap
	} else {
		vid := alVecRef(alVecRef(vregs, i), 0)
		loc := alGet(locMap, vid)
		if alTruthy(xaAirRaGcSlotP(loc)) {
			return xaAirRaOffsetGcLocOnly(
				vregs,
				alWrap((i + 1)),
				n,
				k,
				alPut(locMap, vid, []any{alSym("gc-slot"), alWrap((k + nth(1, loc)))}),
			)
		} else {
			return xaAirRaOffsetGcLocOnly(vregs, alWrap((i + 1)), n, k, locMap)
		}
	}
}

// Builds a sparse vreg-ID map containing only `"simd"` entries for fast edge-copy slot tagging.
func xaAirRaBuildSimdVrepMap(vregs any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		vr := alVecRef(vregs, i)
		rep := alVecRef(vr, 2)
		if alEqual(rep, "simd") {
			return xaAirRaBuildSimdVrepMap(vregs, alWrap((i + 1)), n, alPut(m, alVecRef(vr, 0), rep))
		} else {
			return xaAirRaBuildSimdVrepMap(vregs, alWrap((i + 1)), n, m)
		}
	}
}

// Returns true if any block in `ord` carries parallel edge copies requiring resolution.
func xaAirRaHasAnyEcsP(ord any, blks any) any {
	if (ord == nil) {
		return nil
	} else if (!(alVecRef(alVecRef(blks, alHead(ord)), 6) == nil)) {
		return true
	} else {
		return xaAirRaHasAnyEcsP(alTail(ord), blks)
	}
}

// Indexes each vreg ID to its normalized rep string for SIMD slot tagging during edge-copy resolution.
func xaAirRaBuildVrepMap(vregs any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		vr := alVecRef(vregs, i)
		return xaAirRaBuildVrepMap(vregs, alWrap((i + 1)), n, alPut(m, alVecRef(vr, 0), alVecRef(vr, 2)))
	}
}

// Cold-safepoint positions strictly inside the linear span (s, e), for span-only (fast allocator) intervals.
func xaAirRaSpanCspsLoop(v any, k any, e any, acc any) any {
	if ((k >= alLen(v)) || (alVecRef(v, k) >= e)) {
		return reverse(acc)
	} else {
		return xaAirRaSpanCspsLoop(v, alWrap((k + 1)), e, alCons(alVecRef(v, k), acc))
	}
}

// Cold-safepoint positions an interval with only a linear span (s, e) may be live across.
func xaAirRaSpanCsps(cspV any, s any, e any) any {
	if (s < 0) {
		return nil
	} else {
		return xaAirRaSpanCspsLoop(cspV, xaAirRaVecFirstGt(cspV, s, 0, alLen(cspV)), e, nil)
	}
}

// Adds save entry `ent` under every cold-safepoint position of `ps` (`csp-m`: the cold-safepoint position set, or nil
// when every position of `ps` is known to be one).
func xaAirRaSaveAdd(ps any, cspM any, ent any, m any) any {
	if (ps == nil) {
		return m
	} else if ((cspM == nil) || alHas(cspM, alHead(ps))) {
		return xaAirRaSaveAdd(alTail(ps), cspM, ent, alPut(m, alHead(ps), alCons(ent, alGet(m, alHead(ps)))))
	} else {
		return xaAirRaSaveAdd(alTail(ps), cspM, ent, m)
	}
}

// Groups the intervals held in caller-saved registers (scratch or FP class) by the cold-safepoint positions they are
// live across (hole-aware crossed positions, else the linear span, kept only inside a live range so a register shared
// through lifetime holes is saved for the one vreg it holds there): `pos -> ((vid loc rk) ...)`. Span and compact
// (`csp`) records draw their positions from `csp-v` itself; only an explicit crossed-position list needs the position
// set `csp-m` of `csps`, built on first use (nil until then).
func xaAirRaSaveGroup(ivs any, csps any, cspM any, cspV any, locMap any, target any, m any) any {
	if (ivs == nil) {
		return m
	} else {
		iv := alHead(ivs)
		xp0 := xaAirRaIvXp(iv)
		xp := func() any { if alEq(xp0, alSym("crossed")) { return nil }; return xp0 }()
		vid := alVecRef(iv, 0)
		loc := func() any { if (xp == nil) { return nil }; return alGet(locMap, vid) }()
		if (stringp(loc) &&
			(alTruthy(xaAirRaTgtIsScratchP(target, loc)) || alTruthy(xaAirRaTgtIsFpP(target, loc)))) {
			listP := ((!(alEq(xp, alSym("span")))) && (!(alEq(xp, alSym("csp")))))
			cm := func() any { if (alTruthy(listP) && (cspM == nil)) { return xaAirRaWlSetLoop(csps, map[any]any{}) }; return cspM }()
			return xaAirRaSaveGroup(
				alTail(ivs),
				csps,
				cm,
				cspV,
				locMap,
				target,
				xaAirRaSaveAdd(
					xaAirRaRangesKeepAcross(
						func() any {
							if alEq(xp, alSym("span")) {
								return xaAirRaSpanCsps(cspV, alVecRef(iv, 2), alVecRef(iv, 3))
							} else if alEq(xp, alSym("csp")) {
								return xaAirRaXqCsps(xaAirRaIvRanges(iv), cspV, nil)
							} else {
								return xp
							}
						}(),
						xaAirRaIvRanges(iv),
						nil,
					),
					func() any { if alTruthy(listP) { return cm }; return nil }(),
					[]any{vid, loc, xaAirRaRepKind(alVecRef(iv, 1))},
					m,
				),
			)
		} else {
			return xaAirRaSaveGroup(alTail(ivs), csps, cspM, cspV, locMap, target, m)
		}
	}
}

// The positions of ascending `ps` lying strictly inside some range of `rs`, in order.
func xaAirRaRangesKeepAcross(ps any, rs any, acc any) any {
	if ((ps == nil) || (rs == nil)) {
		return reverse(acc)
	} else if (alTail(alHead(rs)) <= alHead(ps)) {
		return xaAirRaRangesKeepAcross(ps, alTail(rs), acc)
	} else if (alHead(alHead(rs)) >= alHead(ps)) {
		return xaAirRaRangesKeepAcross(alTail(ps), rs, acc)
	} else {
		return xaAirRaRangesKeepAcross(alTail(ps), rs, alCons(alHead(ps), acc))
	}
}

// Assigns one position's save slots: `val` entries take GC save slots gc-base.., other scalars raw save slots
// raw-base..; returns `(pairs kv kr)` with pairs `((loc save-loc rk) ...)`. A SIMD entry fails closed (SIMD values
// never stay in registers across a cold safepoint).
func xaAirRaSaveAssign(ents any, countedP any, gcBase any, rawBase any, kv any, kr any, acc any) any {
	if (ents == nil) {
		return []any{reverse(acc), kv, kr}
	} else {
		ent := alHead(ents)
		loc := nth(1, ent)
		rk := nth(2, ent)
		if (alEq(rk, alSym("val")) && alTruthy(countedP)) {
			return xaAirRaSaveAssign(
				alTail(ents),
				countedP,
				gcBase,
				rawBase,
				alWrap((kv + 1)),
				kr,
				alCons([]any{loc, []any{alSym("gc-slot"), alWrap((gcBase + kv))}, rk}, acc),
			)
		} else if alEq(rk, alSym("simd")) {
			panic(alCat("air-ra: SIMD register live across a cold safepoint: ", loc))
		} else {
			return xaAirRaSaveAssign(
				alTail(ents),
				countedP,
				gcBase,
				rawBase,
				kv,
				alWrap((kr + 1)),
				alCons([]any{loc, []any{alSym("raw-slot"), alWrap((rawBase + kr))}, rk}, acc),
			)
		}
	}
}

// Builds the save plan over ascending cold-safepoint positions: `(plan k-gc k-raw)` with plan
// `((pos (loc save-loc rk) ...) ...)` and the save slot counts (maximum over positions; slots are shared).
func xaAirRaSavePlanLoop(poss any, grp any, countedP any, gcBase any, rawBase any, kg any, kr any, acc any) any {
	if (poss == nil) {
		return []any{reverse(acc), kg, kr}
	} else {
		ents := alGet(grp, alHead(poss))
		if (ents == nil) {
			return xaAirRaSavePlanLoop(alTail(poss), grp, countedP, gcBase, rawBase, kg, kr, acc)
		} else {
			r := xaAirRaSaveAssign(reverse(ents), countedP, gcBase, rawBase, 0, 0, nil)
			return xaAirRaSavePlanLoop(
				alTail(poss),
				grp,
				countedP,
				gcBase,
				rawBase,
				xaAirRaMax2(kg, nth(1, r)),
				xaAirRaMax2(kr, nth(2, r)),
				alCons(alCons(alHead(poss), nth(0, r)), acc),
			)
		}
	}
}

// Save plan of a finished allocation (`(plan k-gc k-raw)`, all empty without cold safepoints); `gc-base` is the
// first free final GC slot index (after saved roots and GC spill slots), `raw-base` the first free raw slot.
func xaAirRaBuildSavePlan(csps any, ivs any, locMap any, target any, countedP any, gcBase any, rawBase any) any {
	if (csps == nil) {
		return []any{nil, 0, 0}
	} else {
		grp := xaAirRaSaveGroup(ivs, csps, nil, xaAirListToVec(csps), locMap, target, map[any]any{})
		if (alLen(grp) == 0) {
			return []any{nil, 0, 0}
		} else {
			return xaAirRaSavePlanLoop(csps, grp, countedP, gcBase, rawBase, 0, 0, nil)
		}
	}
}

// Callee-saved registers of `regs` (canonical order kept) set in the linear scan's used-register mask.
func xaAirRaFilterMaskUsed(regs any, idxM any, mask any, acc any) any {
	if (regs == nil) {
		return reverse(acc)
	} else {
		i := alGet(idxM, alHead(regs))
		return xaAirRaFilterMaskUsed(
			alTail(regs),
			idxM,
			mask,
			func() any { if ((!(i == nil)) && (!((mask & alWrap(alShl(1, i))) == 0))) { return alCons(alHead(regs), acc) }; return acc }(),
		)
	}
}

// Computes final GC/raw frame layout, shifts GC slots past saved roots, lowers constraints, and builds scrub/parcopy plans.
func xaAirRaFinalizeFrameAndResOpts(mode any, mfn any, target any, order any, ivinfo any, ivs any, locMap any, gcNext any, rawNext any, rawSizes any, skipParcopyP any, needMovesP any) any {
	return xaAirRaFinalizeFrameAndResUsed(
		mode,
		mfn,
		target,
		order,
		ivinfo,
		ivs,
		locMap,
		gcNext,
		rawNext,
		rawSizes,
		skipParcopyP,
		needMovesP,
		nil,
	)
}

// xa-air-ra-finalize-frame-and-res-opts with the linear scan's used-register mask `used-mask` (nil: derive the used
// registers from `loc-map`).
func xaAirRaFinalizeFrameAndResUsed(mode any, mfn any, target any, order any, ivinfo any, ivs any, locMap any, gcNext any, rawNext any, rawSizes any, skipParcopyP any, needMovesP any, usedMask any) any {
	return xaAirRaFinalizeFrameAndResLive(
		mode,
		mfn,
		target,
		order,
		ivinfo,
		ivs,
		locMap,
		gcNext,
		rawNext,
		rawSizes,
		skipParcopyP,
		needMovesP,
		usedMask,
		nil,
	)
}

// Frame finalizer with optional `live-in` table for exact post-`h.arena.exit` scrubbing in catch-bearing blocks.
func xaAirRaFinalizeFrameAndResLive(mode any, mfn any, target any, order any, ivinfo any, ivs any, locMap any, gcNext any, rawNext any, rawSizes any, skipParcopyP any, needMovesP any, usedMask any, liveIn any) any {
	vregs := alVecRef(mfn, 2)
	nv := alLen(vregs)
	blks := alVecRef(mfn, 3)
	hasCatch := (!(alVecRef(mfn, 5) == nil))
	hasSp := alOr(
		(!(alVecRef(mfn, 4) == nil)),
		func() any {
			return alOr(
				(!(xaAirRaIvinfoSafepoints(ivinfo) == nil)),
				func() any {
					return alOr(hasCatch, func() any { return (gcNext > 0) })
				},
			)
		},
	)
	usedM := func() any { if (alTruthy(hasCatch) || numberp(usedMask)) { return nil }; return xaAirRaCollectUsedRegsMap(vregs, 0, nv, locMap, map[any]any{}) }()
	idxM := xaAirRaTgtRegIdxMap(target)
	savedRootNames := func() any {
		if alTruthy(hasCatch) {
			return xaAirRaTgtRoot(target)
		} else if numberp(usedMask) {
			return xaAirRaFilterMaskUsed(xaAirRaTgtRoot(target), idxM, usedMask, nil)
		} else {
			return xaAirRaFilterOrderedUsed(xaAirRaTgtRoot(target), usedM, nil)
		}
	}()
	savedRawsave := func() any {
		if alTruthy(hasCatch) {
			return xaAirRaTgtRawsave(target)
		} else if numberp(usedMask) {
			return xaAirRaFilterMaskUsed(xaAirRaTgtRawsave(target), idxM, usedMask, nil)
		} else {
			return xaAirRaFilterOrderedUsed(xaAirRaTgtRawsave(target), usedM, nil)
		}
	}()
	savedFpsave := func() any {
		if alTruthy(hasCatch) {
			return xaAirRaTgtFpsave(target)
		} else if numberp(usedMask) {
			return xaAirRaFilterMaskUsed(xaAirRaTgtFpsave(target), idxM, usedMask, nil)
		} else {
			return xaAirRaFilterOrderedUsed(xaAirRaTgtFpsave(target), usedM, nil)
		}
	}()
	kRoots := xaListLen(savedRootNames)
	countedP := (!(hasSp == nil))
	kShift := func() any { if alTruthy(countedP) { return kRoots }; return 0 }()
	splan := xaAirRaBuildSavePlan(
		xaAirRaIvinfoCsps(ivinfo),
		ivs,
		locMap,
		target,
		countedP,
		alWrap((kShift + gcNext)),
		rawNext,
	)
	_splanOk := func() any { if ((!alTruthy(countedP)) && (nth(1, splan) > 0)) { return func() any { panic("air-ra: cold-safepoint GC save slots need a counted frame") }() }; return nil }()
	gcNextS := alWrap((gcNext + nth(1, splan)))
	rawNextS := alWrap((rawNext + nth(2, splan)))
	locPair := func() any { if alTruthy(needMovesP) { return xaAirRaOffsetGcLocMap(vregs, 0, nv, kShift, locMap, map[any]any{}, nil) }; return alCons(func() any { if ((kShift > 0) && (gcNext > 0)) { return xaAirRaOffsetGcLocOnly(vregs, 0, nv, kShift, locMap) }; return locMap }(), nil) }()
	finalLocMap := alHead(locPair)
	finalLocVec := alTail(locPair)
	align := xaAirRaTgtStackAlign(target)
	nGcRaw := func() any { if alTruthy(countedP) { return alWrap((kRoots + gcNextS)) }; return 0 }()
	nGcSlots := func() any { if (alTruthy(countedP) && (align == 16) && (alMod(alWrap((1 + nGcRaw)), 2) == 1)) { return alWrap((nGcRaw + 1)) }; return nGcRaw }()
	savedRoots := func() any { if alTruthy(countedP) { return xaAirRaMkSavedRootSlots(savedRootNames, 0, nil) }; return savedRootNames }()
	rlay := xaAirRaRawLayoutStats(0, rawNextS, rawSizes, 0, 0)
	n16 := alHead(rlay)
	n8 := alTail(rlay)
	effAlign := func() any { if (n16 > 0) { return xaAirRaMax2(16, align) }; return align }()
	spillRawBytes := alWrap((alWrap((16 * n16)) + alWrap((8 * n8))))
	saveRawBytes := alWrap((8 * alWrap((func() any { if alTruthy(countedP) { return 0 }; return kRoots }() + alWrap((xaListLen(savedRawsave) + xaListLen(savedFpsave)))))))
	rawBytes := xaAirRaAlignUp(alWrap((spillRawBytes + saveRawBytes)), effAlign)
	hdrGcBytes := func() any { if alTruthy(countedP) { return alWrap((8 * alWrap((1 + nGcSlots)))) }; return 0 }()
	totalFrameBytes := xaAirRaAlignUp(alWrap((hdrGcBytes + rawBytes)), effAlign)
	flagRanges := xaAirRaIvinfoFlagRanges(ivinfo)
	blkSpans := xaAirRaIvinfoBlkSpans(ivinfo)
	moves := func() any { if alTruthy(needMovesP) { return xaAirRaLowerConstraintsBlks(blks, order, blkSpans, finalLocMap, flagRanges, nil) }; return nil }()
	aeList := xaAirRaIvinfoArenaExits(ivinfo)
	scrubPlan := func() any {
		if (aeList == nil) {
			return nil
		} else if alEq(mode, alSym("fast")) {
			cstkIn := func() any { if alTruthy(xaAirRaAeAnyAbnP(aeList, blks, order, blkSpans)) { return nth(3, xaAirRaArenaCfgProbe(blks)) }; return map[any]any{} }()
			return xaAirRaBuildScrubPlanFastCs(
				aeList,
				blks,
				order,
				blkSpans,
				ivs,
				finalLocMap,
				target,
				cstkIn,
				0,
				alWrap((4096 + alWrap((64 * xaAirRaAeCountInsts(blks, 0, alLen(blks), 0))))),
				nil,
			)
		} else if ((!(liveIn == nil)) && alTruthy(xaAirRaAeAnyAbnP(aeList, blks, order, blkSpans))) {
			return xaAirRaBuildScrubPlanAbn(
				aeList,
				blks,
				order,
				blkSpans,
				ivs,
				finalLocMap,
				target,
				liveIn,
				nth(3, xaAirRaArenaCfgProbe(blks)),
				xaAirRaBuildVrepMap(vregs, 0, nv, map[any]any{}),
				nil,
			)
		} else {
			return xaAirRaBuildScrubPlan(aeList, ivs, finalLocMap, target, nil)
		}
	}()
	parcopies := func() any {
		if (alTruthy(skipParcopyP) || (!(alTruthy(xaAirRaHasAnyEcsP(order, blks))))) {
			return nil
		} else {
			resv := xaAirRaTgtReserved(target)
			tmpReg := func() any { if (resv == nil) { return "r11" }; return alHead(resv) }()
			vrepM := xaAirRaBuildSimdVrepMap(vregs, 0, nv, map[any]any{})
			return xaAirRaResolveAllParcopies(order, blks, finalLocMap, vrepM, tmpReg, nil)
		}
	}()
	return []any{
		alSym("ra-result"),
		mode,
		xaAirRaTgtName(target),
		finalLocMap,
		finalLocVec,
		countedP,
		nGcSlots,
		savedRoots,
		savedRawsave,
		savedFpsave,
		rawBytes,
		totalFrameBytes,
		scrubPlan,
		parcopies,
		moves,
		order,
		ivinfo,
		nth(0, splan),
	}
}

// Accumulates 16-byte-aligned stack offsets for constant-sized `l.alloca` instructions in one AIR block.
func xaAirRaScanAllocasInsts(insts any, i any, n any, tot any, offsM any) any {
	if (i >= n) {
		return alCons(tot, offsM)
	} else {
		inst := xaAirVInstAt(insts, i)
		opstr := alStr(xaAirInstOp(inst))
		if alEqual(opstr, "l.alloca") {
			dsts := xaAirInstDsts(inst)
			args := xaAirInstArgs(inst)
			d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
			a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
			sz := func() any { if ((!(a0 == nil)) && alEq(xaAirVOpTag(a0), alSym("imm-i"))) { return xaAirVOpArg1(a0) }; return 0 }()
			asz := func() any { if (sz > 0) { return xaAirRaAlignUp(sz, 16) }; return 0 }()
			if ((!(d0 == nil)) && (asz > 0)) {
				return xaAirRaScanAllocasInsts(insts, alWrap((i + 1)), n, alWrap((tot + asz)), alPut(offsM, d0, tot))
			} else {
				return xaAirRaScanAllocasInsts(insts, alWrap((i + 1)), n, tot, offsM)
			}
		} else {
			return xaAirRaScanAllocasInsts(insts, alWrap((i + 1)), n, tot, offsM)
		}
	}
}

// Scans all AIR blocks to compute total static `l.alloca` bytes and per-destination stack offsets.
func xaAirRaScanAllocasBlks(blocks any, b any, nb any, tot any, offsM any) any {
	if (b >= nb) {
		return alCons(tot, offsM)
	} else {
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		res := xaAirRaScanAllocasInsts(insts, 0, xaAirVNinsts(insts), tot, offsM)
		return xaAirRaScanAllocasBlks(blocks, alWrap((b + 1)), nb, alHead(res), alTail(res))
	}
}

// Entry point computing `(total-bytes . dst-offset-map)` for fixed-size `l.alloca` buffers in an AIR function.
func xaAirRaScanAllocas(fn any) any {
	blocks := xaAirFnBlocks(fn)
	return xaAirRaScanAllocasBlks(blocks, 0, xaAirVNblks(blocks), 0, map[any]any{})
}

// Detects trivial single-block functions (no edges, edge copies, or catch) that can bypass RPO and liveness.
func xaAirRaSingleBlkP(mfn any) any {
	blks := alVecRef(mfn, 3)
	if (!(alLen(blks) == 1)) {
		return nil
	} else {
		blk0 := alVecRef(blks, 0)
		return ((alVecRef(blk0, 5) == nil) &&
			(alVecRef(blk0, 6) == nil) &&
			(alVecRef(mfn, 5) == nil) &&
			(!(alTruthy(alVecRef(blk0, 7)))))
	}
}

// Returns true if a call has any overflow/unfixed use operand requiring backend staging slots.
func xaAirRaUsesHasUnfixedP(uses any) any {
	if (uses == nil) {
		return nil
	} else {
		con := alVecRef(alHead(uses), 2)
		if (pairp(con) && alEq(alHead(con), alSym("fixed"))) {
			return xaAirRaUsesHasUnfixedP(alTail(uses))
		} else {
			return true
		}
	}
}

// Checks whether any instruction in a block may need backend staging slots (which prevents unlocking root regs for raw ints).
func xaAirRaInstsMayStageP(minsts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		mi := alVecRef(minsts, i)
		op := alVecRef(mi, 0)
		fl := alVecRef(mi, 4)
		if (alEqual(op, "tailcall.clo") ||
			(alEqual(op, "tailcall.rt") &&
				((!((fl & 1) == 0)) || alTruthy(xaAirRaUsesHasUnfixedP(alVecRef(mi, 1))))) ||
			(alEqual(op, "trap") && (!((fl & 1) == 0))) ||
			alEqual(op, "call.clo") ||
			(alEqual(op, "call.rt") && alTruthy(xaAirRaUsesHasUnfixedP(alVecRef(mi, 1)))) ||
			alEqual(op, "h.mv.call") ||
			alEqual(op, "h.arena.exit") ||
			alEqual(op, "h.clo.new") ||
			alEqual(op, "l.alloc") ||
			alEqual(op, "l.alloc.fill")) {
			return true
		} else {
			return xaAirRaInstsMayStageP(minsts, alWrap((i + 1)), n)
		}
	}
}

// Scans all MIR blocks to detect whether any instruction requires backend argument/call staging.
func xaAirRaBlksMayStageP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		minsts := alVecRef(alVecRef(blks, i), 4)
		if alTruthy(xaAirRaInstsMayStageP(minsts, 0, alLen(minsts))) {
			return true
		} else {
			return xaAirRaBlksMayStageP(blks, alWrap((i + 1)), n)
		}
	}
}

// Returns true if the MIR function contains ops that may stage through root-reserved areas.
func xaAirRaMfnMayStageP(mfn any) any {
	blks := alVecRef(mfn, 3)
	return xaAirRaBlksMayStageP(blks, 0, alLen(blks))
}

// True when no vreg used by minsts[i..n) is live into the block (each use reads a value defined earlier in it).
func xaAirRaMinstsNoLiveInP(minsts any, i any, n any, defs any) any {
	if (i >= n) {
		return true
	} else {
		mi := alVecRef(minsts, i)
		if alTruthy(xaAirRaOpndsDefinedP(alVecRef(mi, 1), defs)) {
			return xaAirRaMinstsNoLiveInP(minsts, alWrap((i + 1)), n, xaAirRaOpndsAddDefs(alVecRef(mi, 2), defs))
		} else {
			return nil
		}
	}
}

// True when every operand's vreg is in the `defs` set.
func xaAirRaOpndsDefinedP(opnds any, defs any) any {
	if (opnds == nil) {
		return true
	} else if alHas(defs, alVecRef(alHead(opnds), 1)) {
		return xaAirRaOpndsDefinedP(alTail(opnds), defs)
	} else {
		return nil
	}
}

// Adds every operand's vreg to the `defs` set.
func xaAirRaOpndsAddDefs(opnds any, defs any) any {
	if (opnds == nil) {
		return defs
	} else {
		return xaAirRaOpndsAddDefs(alTail(opnds), alPut(defs, alVecRef(alHead(opnds), 1), true))
	}
}

// A non-entry, non-handler cold block with no successors, parameters or live-in vregs (an error exit such as a
// never-returning runtime call then `ret nil`, or a bare `trap`): moving it to the end lengthens no live interval.
func xaAirRaSinkableExitP(blk any, bid any, coldV any) any {
	return alAnd(
		(!(bid == 0)),
		func() any {
			return alAnd(
				(alVecRef(blk, 5) == nil),
				func() any {
					return alAnd(
						(alVecRef(blk, 3) == nil),
						func() any {
							return alAnd(
								(!(alTruthy(alVecRef(blk, 7)))),
								func() any {
									return alAnd(
										alVecRef(coldV, bid),
										func() any {
											return func() any {
												minsts := alVecRef(blk, 4)
												return xaAirRaMinstsNoLiveInP(minsts, 0, alLen(minsts), map[any]any{})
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
}

// Stable partition of a block order into the kept blocks followed by the sinkable exit blocks.
func xaAirRaSinkExitsLoop(ord any, blks any, coldV any, keep any, sink any) any {
	if (ord == nil) {
		if (sink == nil) {
			return reverse(keep)
		} else {
			return xaAppendFast(reverse(keep), reverse(sink))
		}
	} else {
		bid := alHead(ord)
		if alTruthy(xaAirRaSinkableExitP(alVecRef(blks, bid), bid, coldV)) {
			return xaAirRaSinkExitsLoop(alTail(ord), blks, coldV, keep, alCons(bid, sink))
		} else {
			return xaAirRaSinkExitsLoop(alTail(ord), blks, coldV, alCons(bid, keep), sink)
		}
	}
}

// RA/emission block order: reverse postorder with use-free cold exits last (their calls leave hot intervals) and cold
// traps reading live values right after their only predecessor (e.g. a failed parameter guard ends its live range).
func xaAirRaLinOrder(mfn any) any {
	blks := alVecRef(mfn, 3)
	coldV := xaAirRaRpoColdVecLoop(blks, 0, alLen(blks), nil)
	ord0 := xaAirRaSinkExitsLoop(xaAirRaRpoOrderCv(mfn, coldV), blks, coldV, nil, nil)
	cands := xaAirRaTrapCands(ord0, blks, coldV, nil)
	if (cands == nil) {
		return ord0
	} else {
		nb := alLen(blks)
		want := xaAirRaLivWlInit(cands, nb)
		preds := xaAirRaUniquePredsLoop(blks, 0, nb, want, map[any]any{})
		e0 := xaAirRaBsetNew(nb)
		hm := xaAirRaTrapHoistMap(ord0, blks, want, preds, coldV, e0, e0, map[any]any{}, 0)
		if (alVecRef(hm, 0) == 0) {
			return ord0
		} else {
			return xaAirRaHoistTrapsLoop(ord0, alVecRef(hm, 1), alVecRef(hm, 2), alVecRef(hm, 3), nil)
		}
	}
}

// Maps each block id of the block set `want` (xa-air-ra-bset-new) to its only predecessor, or -1 when it has several
// (from every block's successor list).
func xaAirRaUniquePredsLoop(blks any, i any, n any, want any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirRaUniquePredsLoop(
			blks,
			alWrap((i + 1)),
			n,
			want,
			xaAirRaUniquePredsSuccs(alVecRef(alVecRef(blks, i), 5), i, n, want, m),
		)
	}
}

// Records predecessor `p` for each successor in `succs` that is a block id below `n` in the block set `want` (a second
// distinct predecessor turns the entry into -1).
func xaAirRaUniquePredsSuccs(succs any, p any, n any, want any, m any) any {
	if (succs == nil) {
		return m
	} else {
		s := alHead(succs)
		if (!((s >= 0) && (s < n) && alTruthy(xaAirRaBsetHas(want, s)))) {
			return xaAirRaUniquePredsSuccs(alTail(succs), p, n, want, m)
		} else {
			cur := alGet(m, s)
			return xaAirRaUniquePredsSuccs(
				alTail(succs),
				p,
				n,
				want,
				func() any {
					if (cur == nil) {
						return alPut(m, s, p)
					} else if (cur == p) {
						return m
					} else {
						return alPut(m, s, -1)
					}
				}(),
			)
		}
	}
}

// The blocks of `ord` passing the predecessor-independent tests of xa-air-ra-hoistable-trap-p (cold `trap` exits
// without successors, parameters or handler role), consed onto `acc`.
func xaAirRaTrapCands(ord any, blks any, coldV any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		bid := alHead(ord)
		blk := alVecRef(blks, bid)
		minsts := alVecRef(blk, 4)
		nm := alLen(minsts)
		return xaAirRaTrapCands(
			alTail(ord),
			blks,
			coldV,
			func() any {
				if ((!(bid == 0)) &&
					(nm > 0) &&
					alTruthy(alVecRef(coldV, bid)) &&
					(alVecRef(blk, 5) == nil) &&
					(alVecRef(blk, 3) == nil) &&
					(!(alTruthy(alVecRef(blk, 7)))) &&
					alEqual(alVecRef(alVecRef(minsts, alWrap((nm - 1))), 0), "trap")) {
					return alCons(bid, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// A cold `trap` exit reading live-in values, with one predecessor, no successors, parameters or handler role, and
// no call/safepoint/arena/catch op (flags 243): moving it after its predecessor makes no interval cross a call.
func xaAirRaHoistableTrapP(blk any, bid any, preds any, coldV any) any {
	minsts := alVecRef(blk, 4)
	nm := alLen(minsts)
	tm := func() any { if (nm > 0) { return alVecRef(minsts, alWrap((nm - 1))) }; return nil }()
	p := alGet(preds, bid)
	return alAnd(
		(!(bid == 0)),
		func() any {
			return alAnd(
				(!(tm == nil)),
				func() any {
					return alAnd(
						alEqual(alVecRef(tm, 0), "trap"),
						func() any {
							return alAnd(
								(alVecRef(blk, 5) == nil),
								func() any {
									return alAnd(
										(alVecRef(blk, 3) == nil),
										func() any {
											return alAnd(
												(!(alTruthy(alVecRef(blk, 7)))),
												func() any {
													return alAnd(
														alVecRef(coldV, bid),
														func() any {
															return (numberp(p) &&
																(p >= 0) &&
																(!(alTruthy(xaAirRaMinstsFlagP(minsts, 0, nm, 243)))) &&
																(!(alTruthy(xaAirRaMinstsNoLiveInP(minsts, 0, nm, map[any]any{})))))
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

// True when some MIR instruction in minsts[i..n) has a bit of `mask` set in its flags.
func xaAirRaMinstsFlagP(minsts any, i any, n any, mask any) any {
	if (i >= n) {
		return nil
	} else if (!((alVecRef(alVecRef(minsts, i), 4) & mask) == 0)) {
		return true
	} else {
		return xaAirRaMinstsFlagP(minsts, alWrap((i + 1)), n, mask)
	}
}

// Hoisted trap blocks of `ord` as `(vec k hs ps pm)`: their count `k`, their block set `hs`, the block set `ps` of the
// predecessors to place traps right after and, per such predecessor, the traps (`pm`); only the candidate blocks of the
// block set `want` (xa-air-ra-trap-cands) can pass xa-air-ra-hoistable-trap-p.
func xaAirRaTrapHoistMap(ord any, blks any, want any, preds any, coldV any, hs any, ps any, pm any, k any) any {
	if (ord == nil) {
		return []any{k, hs, ps, pm}
	} else {
		bid := alHead(ord)
		if (alTruthy(xaAirRaBsetHas(want, bid)) &&
			alTruthy(xaAirRaHoistableTrapP(alVecRef(blks, bid), bid, preds, coldV))) {
			p := alGet(preds, bid)
			return xaAirRaTrapHoistMap(
				alTail(ord),
				blks,
				want,
				preds,
				coldV,
				xaAirRaBsetAdd(hs, bid),
				func() any { if alTruthy(xaAirRaBsetHas(ps, p)) { return ps }; return xaAirRaBsetAdd(ps, p) }(),
				alPut(pm, p, alCons(bid, alGet(pm, p))),
				alWrap((k + 1)),
			)
		} else {
			return xaAirRaTrapHoistMap(alTail(ord), blks, want, preds, coldV, hs, ps, pm, k)
		}
	}
}

// Rebuilds the block order without the hoisted traps (block set `hs`), placing each predecessor's traps (`pm`, keyed
// by the block set `ps`) right after it.
func xaAirRaHoistTrapsLoop(ord any, hs any, ps any, pm any, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else {
		bid := alHead(ord)
		if alTruthy(xaAirRaBsetHas(hs, bid)) {
			return xaAirRaHoistTrapsLoop(alTail(ord), hs, ps, pm, acc)
		} else {
			hl := func() any { if alTruthy(xaAirRaBsetHas(ps, bid)) { return alGet(pm, bid) }; return nil }()
			return xaAirRaHoistTrapsLoop(
				alTail(ord),
				hs,
				ps,
				pm,
				func() any { if (hl == nil) { return alCons(bid, acc) }; return xaAppendFast(hl, alCons(bid, acc)) }(),
			)
		}
	}
}

// Main full linear-scan register allocator: runs RPO, liveness (with fast-mode DoS fallback), intervals, allocation, and frame finalization.
func xaAirRaAllocateOpts(mfn any, target any, needMovesP any) any {
	if alTruthy(xaAirRaSingleBlkP(mfn)) {
		order := []any{0}
		emptyV := xaAirListToVec([]any{nil})
		ivinfo := xaAirRaBuildIntervalsTgt(mfn, order, emptyV, emptyV, true, target)
		ivs := xaAirRaPreferEntryParams(xaAirRaIvinfoIvs(ivinfo), mfn, target)
		sortedIvs := xaAirRaSort(ivs, alSym("iv-start"))
		clobMap := xaAirRaClobMapWithSoft(xaAirRaIvinfoClobMap(ivinfo), xaAirRaIvinfoSoft(ivinfo))
		allowGcP := xaAirRaAllowGcSpillP(mfn, nil, xaAirRaIvinfoSafepoints(ivinfo))
		allowRawRootP := ((!alTruthy(allowGcP)) && (!alTruthy(xaAirRaMfnMayStageP(mfn))))
		st := xaAirRaLsRun(
			sortedIvs,
			xaAirRaLxContext(target, clobMap, allowGcP, allowRawRootP, true, nil, sortedIvs),
			target,
			nil,
		)
		homes := xaAirRaLxSpillHomesOpt(st, allowGcP, (!(alEqual(xaAirRaTgtName(target), "aarch64"))))
		return xaAirRaFinalizeFrameAndResUsed(
			alSym("full"),
			mfn,
			target,
			order,
			ivinfo,
			ivs,
			alVecRef(homes, 0),
			alVecRef(homes, 1),
			alVecRef(homes, 2),
			alVecRef(homes, 3),
			true,
			needMovesP,
			alVecRef(st, 4),
		)
	} else {
		order := xaAirRaLinOrder(mfn)
		liv := xaAirRaLiveness(mfn, order, 0)
		if (!(nth(3, liv) == nil)) {
			return xaAirRaAllocateFastOpts(mfn, target, needMovesP)
		} else {
			liveIn := nth(0, liv)
			liveOut := nth(1, liv)
			hasArenaP := func() any { if (xaListLen(liv) > 4) { return nth(4, liv) }; return true }()
			ivinfo := xaAirRaBuildIntervalsTgtOpt(mfn, order, liveIn, liveOut, nil, target, hasArenaP)
			ivs := xaAirRaPreferEntryParams(xaAirRaIvinfoIvs(ivinfo), mfn, target)
			sortedIvs := xaAirRaSort(ivs, alSym("iv-start"))
			clobMap := xaAirRaClobMapWithSoft(xaAirRaIvinfoClobMap(ivinfo), xaAirRaIvinfoSoft(ivinfo))
			allowGcP := xaAirRaAllowGcSpillP(mfn, true, xaAirRaIvinfoSafepoints(ivinfo))
			allowRawRootP := ((!alTruthy(allowGcP)) && (!alTruthy(xaAirRaMfnMayStageP(mfn))))
			st := xaAirRaLsRun(
				sortedIvs,
				xaAirRaLxLoopCx(
					xaAirRaLxContext(
						target,
						clobMap,
						allowGcP,
						allowRawRootP,
						true,
						xaAirRaLxRawPressure(
							sortedIvs,
							target,
							allowRawRootP,
							order,
							alVecRef(mfn, 3),
							xaAirRaIvinfoBlkSpans(ivinfo),
						),
						sortedIvs,
					),
					target,
					order,
					alVecRef(mfn, 3),
					xaAirRaIvinfoBlkSpans(ivinfo),
					alLen(alVecRef(mfn, 2)),
					sortedIvs,
				),
				target,
				[]any{alSym("lazy"), order, alVecRef(mfn, 3), alVecRef(mfn, 2)},
			)
			homes := xaAirRaLxSpillHomesOpt(st, allowGcP, (!(alEqual(xaAirRaTgtName(target), "aarch64"))))
			return xaAirRaFinalizeFrameAndResLive(
				alSym("full"),
				mfn,
				target,
				order,
				ivinfo,
				ivs,
				alVecRef(homes, 0),
				alVecRef(homes, 1),
				alVecRef(homes, 2),
				alVecRef(homes, 3),
				nil,
				needMovesP,
				alVecRef(st, 4),
				liveIn,
			)
		}
	}
}

// Full linear-scan register allocator entry point with move-list generation enabled.
func xaAirRaAllocate(mfn any, target any) any {
	return xaAirRaAllocateOpts(mfn, target, true)
}

// True when an `h.const` operand is a cheap immutable constant one instruction materializes on `tname`: nil, a small
// fixnum (imm32 on x86-64, movz/movn on AArch64), or on x86-64 a 1-insn RIP-relative global (`imm-t`, `imm-sym`, `""`).
func xaAirRaRematImmP(a any, tname any) any {
	if (!pairp(a)) {
		return nil
	} else if alEq(alHead(a), alSym("imm-nil")) {
		return true
	} else if (alEqual(tname, "x86-64") &&
		(alEq(alHead(a), alSym("imm-t")) ||
			alEq(alHead(a), alSym("imm-sym")) ||
			(alEq(alHead(a), alSym("imm-str")) &&
				pairp(alTail(a)) &&
				stringp(nth(1, a)) &&
				(alLen(nth(1, a)) == 0)))) {
		return true
	} else if (alEq(alHead(a), alSym("imm-i")) && pairp(alTail(a)) && numberp(nth(1, a))) {
		n := nth(1, a)
		if alEqual(tname, "x86-64") {
			return ((n >= -268435456) && (n < 268435456))
		} else {
			return ((n >= -8192) && (n < 8192))
		}
	} else {
		return nil
	}
}

// True when adjacent x86-64 AIR-L instructions `ins` and `ins2` form a fusible `l.mul`+`l.umulh`/`l.mulh` pair.
// local
func xaAirRaRematMulPairP(op any, args any, ins2 any) any {
	op2 := alStr(xaAirInstOp(ins2))
	a2 := xaAirInstArgs(ins2)
	return (((alEqual(op, "l.mul") && (alEqual(op2, "l.umulh") || alEqual(op2, "l.mulh"))) ||
			((alEqual(op, "l.umulh") || alEqual(op, "l.mulh")) && alEqual(op2, "l.mul"))) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		pairp(a2) &&
		pairp(alTail(a2)) &&
		((alEqual(alHead(args), alHead(a2)) && alEqual(nth(1, args), nth(1, a2))) ||
			(alEqual(alHead(args), nth(1, a2)) && alEqual(nth(1, args), alHead(a2)))))
}

// Scans one block for rematerializable constant definitions (`name -> inst`) and for names that must stay
// unsplit (referenced by a fact, pinned `h.refine`, fusible x86-64 `l.mul`+`l.umulh`/`l.mulh` pair, or defined twice).
func xaAirRaRematScanInsts(insts any, i int64, n int64, tname any, defs any, bad any) any {
	if (i >= n) {
		return []any{defs, bad}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		pinned := alOr(
			alEqual(op, "h.refine"),
			func() any {
				return alAnd(
					alEqual(tname, "x86-64"),
					func() any {
						return alAnd(
							(alWrap((i + 1)) < n),
							func() any {
								return xaAirRaRematMulPairP(op, args, alVecRef(insts, alWrap((i + 1))))
							},
						)
					},
				)
			},
		)
		bad1 := xaAirRaRematMarkBad(
			xaAirRaRematFactVars(xaAirInstFacts(ins), nil),
			func() any { if alTruthy(pinned) { return xaAirRaRematArgVars(args, nil) }; return nil }(),
			bad,
		)
		cand := alOr(
			alAnd(
				alEqual(op, "h.const"),
				func() any {
					return alAnd(
						pairp(dsts),
						func() any {
							return alAnd(
								(alTail(dsts) == nil),
								func() any {
									return alAnd(
										alEqual(alStr(nth(1, alHead(dsts))), "val"),
										func() any {
											return alAnd(
												pairp(args),
												func() any {
													return alAnd((alTail(args) == nil), func() any { return xaAirRaRematImmP(alHead(args), tname) })
												},
											)
										},
									)
								},
							)
						},
					)
				},
			),
			func() any {
				return alOr(
					xaAirRaRematF64P(op, dsts, args, tname),
					func() any {
						return xaAirRaRematI64P(op, dsts, args, tname)
					},
				)
			},
		)
		dn := func() any { if alTruthy(cand) { return nth(0, alHead(dsts)) }; return nil }()
		return xaAirRaRematScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			tname,
			func() any { if (alTruthy(cand) && (!(alHas(defs, dn)))) { return alPut(defs, dn, ins) }; return defs }(),
			func() any { if (alTruthy(cand) && alHas(defs, dn)) { return alPut(bad1, dn, true) }; return bad1 }(),
		)
	}
}

// Variable names mentioned by `len-of` facts.
func xaAirRaRematFactVars(facts any, acc any) any {
	if (facts == nil) {
		return acc
	} else if (pairp(alHead(facts)) && pairp(alTail(alHead(facts))) && stringp(nth(1, alHead(facts)))) {
		return xaAirRaRematFactVars(alTail(facts), alCons(nth(1, alHead(facts)), acc))
	} else {
		return xaAirRaRematFactVars(alTail(facts), acc)
	}
}

// Variable names referenced directly by an operand list.
func xaAirRaRematArgVars(args any, acc any) any {
	if (args == nil) {
		return acc
	} else if (pairp(alHead(args)) && alEq(alHead(alHead(args)), alSym("var"))) {
		return xaAirRaRematArgVars(alTail(args), alCons(nth(1, alHead(args)), acc))
	} else {
		return xaAirRaRematArgVars(alTail(args), acc)
	}
}

// Adds two name lists to the must-not-split set.
func xaAirRaRematMarkBad(xs any, ys any, bad any) any {
	if (!(xs == nil)) {
		return xaAirRaRematMarkBad(alTail(xs), ys, alPut(bad, alHead(xs), true))
	} else if (!(ys == nil)) {
		return xaAirRaRematMarkBad(nil, alTail(ys), alPut(bad, alHead(ys), true))
	} else {
		return bad
	}
}

// Scans every block, returning `(defs bad)` as in xa-air-ra-remat-scan-insts.
func xaAirRaRematScanBlks(blocks any, b int64, nb int64, tname any, defs any, bad any) any {
	if (b >= nb) {
		return []any{defs, bad}
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirRaRematScanInsts(insts, 0, alLen(insts), tname, defs, bad)
		return xaAirRaRematScanBlks(blocks, alWrap((b + 1)), nb, tname, nth(0, r), nth(1, r))
	}
}

// Names of spilled vregs (stack-slot locations in `loc-map`) that are rematerializable constants.
func xaAirRaRematSpilled(vregs any, i int64, n int64, locMap any, defs any, bad any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		vr := alVecRef(vregs, i)
		nm := alVecRef(vr, 1)
		loc := alGet(locMap, alVecRef(vr, 0))
		return xaAirRaRematSpilled(
			vregs,
			alWrap((i + 1)),
			n,
			locMap,
			defs,
			bad,
			func() any { if (alTruthy(xaAirRaAnySlotP(loc)) && alHas(defs, nm) && (!(alHas(bad, nm)))) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Rewrites the variables of an edge-argument list through the clone map `cm` (name -> clone name).
func xaAirRaRematSubstVars(args any, cm any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		return xaAirRaRematSubstVars(
			alTail(args),
			cm,
			alCons(func() any { if (pairp(a) && alEq(alHead(a), alSym("var")) && alHas(cm, nth(1, a))) { return []any{alSym("var"), alGet(cm, nth(1, a))} }; return a }(), acc),
		)
	}
}

// Rewrites a `blk-ref` operand's edge arguments through the clone map.
func xaAirRaRematSubstBlkref(r any, cm any) any {
	if (pairp(r) && alEq(alHead(r), alSym("blk-ref"))) {
		return []any{alSym("blk-ref"), nth(1, r), xaAirRaRematSubstVars(nth(2, r), cm, nil)}
	} else {
		return r
	}
}

// Rewrites one operand list, replacing references to split names by the clone names in `cm` (name -> clone).
func xaAirRaRematSubstArgs(args any, cm any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		na := func() any {
			if (!pairp(a)) {
				return a
			} else if (alEq(alHead(a), alSym("var")) && alHas(cm, nth(1, a))) {
				return []any{alSym("var"), alGet(cm, nth(1, a))}
			} else if alEq(alHead(a), alSym("blk-ref")) {
				return xaAirRaRematSubstBlkref(a, cm)
			} else if alEq(alHead(a), alSym("sw-arm")) {
				return []any{alSym("sw-arm"), nth(1, a), xaAirRaRematSubstBlkref(nth(2, a), cm)}
			} else {
				return a
			}
		}()
		return xaAirRaRematSubstArgs(alTail(args), cm, alCons(na, acc))
	}
}

// For the split names referenced by `args`, emits one fresh clone of each constant onto `acc` (reversed instruction
// list) and returns `(acc clone-map taken)`.
func xaAirRaRematClones(vns any, split any, defs any, valtbl any, taken any, acc any, cm any) any {
	if (vns == nil) {
		return []any{acc, cm, taken}
	} else if ((!(alHas(split, alHead(vns)))) || alHas(cm, alHead(vns))) {
		return xaAirRaRematClones(alTail(vns), split, defs, valtbl, taken, acc, cm)
	} else {
		vn := alHead(vns)
		ci := alGet(defs, vn)
		nn := xaAirRaRematFresh(vn, 0, valtbl, taken)
		clone := xaAirMkInst(
			[]any{[]any{nn, nth(1, alHead(xaAirInstDsts(ci)))}},
			xaAirInstOp(ci),
			xaAirInstArgs(ci),
			xaAirInstFacts(ci),
			xaAirInstSrc(ci),
			xaAirInstAttrs(ci),
		)
		return xaAirRaRematClones(
			alTail(vns),
			split,
			defs,
			valtbl,
			alPut(taken, nn, true),
			alCons(clone, acc),
			alPut(cm, vn, nn),
		)
	}
}

// Fresh clone name `vn_rmK` absent from the value table and from names already taken.
func xaAirRaRematFresh(vn any, k int64, valtbl any, taken any) any {
	cand := alCat(vn, alCat("_rm", alStr(k)))
	if (alHas(valtbl, cand) || alHas(taken, cand)) {
		return xaAirRaRematFresh(vn, alWrap((k + 1)), valtbl, taken)
	} else {
		return cand
	}
}

// All variable names referenced by an operand list, including edge arguments and switch arms (worklist walk).
func xaAirRaRematAllVars(args any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		a := alHead(args)
		if (!pairp(a)) {
			return xaAirRaRematAllVars(alTail(args), acc)
		} else if alEq(alHead(a), alSym("var")) {
			return xaAirRaRematAllVars(alTail(args), alCons(nth(1, a), acc))
		} else if alEq(alHead(a), alSym("blk-ref")) {
			return xaAirRaRematAllVars(xaAppendFast(nth(2, a), alTail(args)), acc)
		} else if alEq(alHead(a), alSym("sw-arm")) {
			return xaAirRaRematAllVars(alCons(nth(2, a), alTail(args)), acc)
		} else {
			return xaAirRaRematAllVars(alTail(args), acc)
		}
	}
}

// Splits one block: drops the split constants' original definitions and clones them before every use.
// Returns `(new-insts-vec new-term taken)`.
func xaAirRaRematBlkInsts(insts any, i int64, n int64, term any, split any, defs any, valtbl any, taken any, acc any) any {
	if (i >= n) {
		r := xaAirRaRematClones(
			xaAirRaRematAllVars(xaAirTermArgs(term), nil),
			split,
			defs,
			valtbl,
			taken,
			acc,
			map[any]any{},
		)
		return []any{
			xaAirListToVec(reverse(nth(0, r))),
			func() any {
				if (alLen(nth(1, r)) == 0) {
					return term
				} else {
					return xaAirMkTerm(
						xaAirTermOp(term),
						xaAirRaRematSubstArgs(xaAirTermArgs(term), nth(1, r), nil),
						xaAirTermSrc(term),
						xaAirTermAttrs(term),
					)
				}
			}(),
			nth(2, r),
		}
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		self := (pairp(dsts) && (alTail(dsts) == nil) && alHas(split, nth(0, alHead(dsts))))
		if alTruthy(self) {
			return xaAirRaRematBlkInsts(insts, alWrap((i + 1)), n, term, split, defs, valtbl, taken, acc)
		} else {
			args := xaAirInstArgs(ins)
			r := xaAirRaRematClones(
				xaAirRaRematAllVars(args, nil),
				split,
				defs,
				valtbl,
				taken,
				acc,
				map[any]any{},
			)
			nins := func() any {
				if (alLen(nth(1, r)) == 0) {
					return ins
				} else {
					return xaAirMkInst(
						dsts,
						xaAirInstOp(ins),
						xaAirRaRematSubstArgs(args, nth(1, r), nil),
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				}
			}()
			return xaAirRaRematBlkInsts(
				insts,
				alWrap((i + 1)),
				n,
				term,
				split,
				defs,
				valtbl,
				nth(2, r),
				alCons(nins, nth(0, r)),
			)
		}
	}
}

// Splits every block of a function.
func xaAirRaRematBlks(blocks any, b int64, nb int64, split any, defs any, valtbl any, taken any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirRaRematBlkInsts(insts, 0, alLen(insts), xaAirBlkTerm(blk), split, defs, valtbl, taken, nil)
		return xaAirRaRematBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			split,
			defs,
			valtbl,
			nth(2, r),
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				nth(0, r),
				nth(1, r),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Rematerialization rewrite of AIR-L function `air-fn` after allocation `ra-res` of its MIR `mfn` on `target`:
// returns the split function when spilled remat constants (or x86-64 split-reg `(l.val.bits fix)` copies in
// `i64`-spilling arena-free loops) fit the retry cost bound xa-air-ra-remat-vregs-per-slot, else nil.
func xaAirRaRematFn(airFn any, mfn any, raRes any, target any) any {
	vregs := alVecRef(mfn, 2)
	locMap := xaAirRaResLocMap(raRes)
	if (!(alTruthy(xaAirRaRematAnyValSlotP(vregs, 0, alLen(vregs), locMap)))) {
		return nil
	} else {
		blocks := xaAirFnBlocks(airFn)
		nb := alLen(blocks)
		tname := xaAirRaTgtName(target)
		sc := xaAirRaRematScanBlks(blocks, 0, nb, tname, map[any]any{}, map[any]any{})
		split0 := func() any { if (alLen(nth(0, sc)) == 0) { return map[any]any{} }; return xaAirRaRematSpilled(vregs, 0, alLen(vregs), locMap, nth(0, sc), nth(1, sc), map[any]any{}) }()
		bi0 := xaAirFnBlkidx(airFn)
		bmap := func() any { if (mapp(bi0) && (alLen(bi0) == nb)) { return bi0 }; return xaAirRaBridgeBlkMapLoop(blocks, 0, nb, map[any]any{}) }()
		hasLoop := xaAirOptLicmHasRetreatP(blocks, 0, nb, bmap)
		aug := func() any {
			if (alEqual(tname, "x86-64") && alTruthy(hasLoop)) {
				return xaAirRaRematVbX64(
					blocks,
					nb,
					xaAirFnValtbl(airFn),
					vregs,
					locMap,
					nth(0, sc),
					nth(1, sc),
					split0,
				)
			} else {
				return alCons(nth(0, sc), split0)
			}
		}()
		defs := alHead(aug)
		split1 := alTail(aug)
		split := func() any { if (alLen(split1) == 0) { return split1 }; return xaAirRaRematFilterI64(blocks, nb, defs, split1) }()
		ns := alLen(split)
		nv := alLen(vregs)
		capOk := alAnd(
			(ns > 0),
			func() any {
				return alOr(
					(nv <= alWrap((xaAirRaRematVregsPerSlot() * ns))),
					func() any {
						return alAnd(hasLoop, func() any { return ((nv <= 2048) && (nv <= alWrap((1024 * ns)))) })
					},
				)
			},
		)
		if (!alTruthy(capOk)) {
			return nil
		} else {
			return xaAirOptRebuildFn(
				airFn,
				xaAirRaRematBlks(blocks, 0, nb, split, defs, xaAirFnValtbl(airFn), map[any]any{}, nil),
			)
		}
	}
}

// Cost bound of the spill-driven retry (max vregs per remat slot so large single-spill functions skip doubling RA time).
func xaAirRaRematVregsPerSlot() int64 {
	return 48
}

// True when some `val`, `f64`, or `i64` vreg was given a stack slot (the kinds a rematerializable constant can be).
func xaAirRaRematAnyValSlotP(vregs any, i int64, n int64, locMap any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		rep := alVecRef(alVecRef(vregs, i), 2)
		return alAnd(
			(alEqual(rep, "val") || alEqual(rep, "f64") || alEqual(rep, "i64")),
			func() any {
				return xaAirRaAnySlotP(alGet(locMap, alVecRef(alVecRef(vregs, i), 0)))
			},
		)
	}()) {
		return true
	} else {
		return xaAirRaRematAnyValSlotP(vregs, alWrap((i + 1)), n, locMap)
	}
}

// True when the rematerialized allocation `ra1` is no worse than `ra0`: a frame no larger (fewer slots).
func xaAirRaRematBetterP(ra0 any, ra1 any) any {
	return (xaAirRaResTotalFrameBytes(ra1) <= xaAirRaResTotalFrameBytes(ra0))
}

// True for AIR-L calls and the region/safepoint ops that stay `h.*` after lowering, across which a live `val` needs a
// root register or a GC slot. A heuristic only: cloning a constant is correct wherever its uses are. The inline
// `l.alloc` fast path keeps registers (its slow path saves them through the RA save plan).
func xaAirRaRematSpOpP(op any) any {
	if (alLen(op) < 4) {
		return nil
	} else if (alAt(op, 0) == 99) {
		return ((alAt(op, 1) == 97) && (alAt(op, 2) == 108))
	} else if (alAt(op, 0) == 104) {
		return (alEqual(op, "h.arena.exit") || alEqual(op, "h.catch.exit") || alEqual(op, "h.mv.call"))
	} else {
		return nil
	}
}

// Marks a list of variable names into unique `!map` `bad`.
// local
// !unique: bad: !map, -> !map
func xaAirRaRematMarkBadU(xs any, ys any, bad map[any]any) map[any]any {
	if pairp(xs) {
		return xaAirRaRematMarkBadU(alTail(xs), ys, alPut(bad, alHead(xs), true))
	} else if pairp(ys) {
		return xaAirRaRematMarkBadU(nil, alTail(ys), alPut(bad, alHead(ys), true))
	} else {
		return bad
	}
}

// Fused single-pass pre-split scanner: collects remat `defs`, `bad`, `(b . k)` safepoint `defpos`, per-block safepoint
// `totals` (`!i64-vec`), and `any-sp` in one pass over all blocks with zero persistent HAMT churn.
// local
// !unique: defs: !map, bad: !map, defpos: !map, totals: !i64-vec
func xaAirRaRematPreScan(blocks []any, b int64, nb int64, i int64, insts any, ni int64, k int64, tname any, defs map[any]any, bad map[any]any, defpos map[any]any, totals []int64, anySp any) any {
	if (i < ni) {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		pinned := alEqual(op, "h.refine")
		fvars := xaAirRaRematFactVars(xaAirInstFacts(ins), nil)
		pvars := func() any { if alTruthy(pinned) { return xaAirRaRematArgVars(args, nil) }; return nil }()
		cand := alOr(
			alAnd(
				alEqual(op, "h.const"),
				func() any {
					return alAnd(
						pairp(dsts),
						func() any {
							return alAnd(
								(alTail(dsts) == nil),
								func() any {
									return alAnd(
										func() any {
											dt := nth(1, alHead(dsts))
											return alEqual(func() any { if stringp(dt) { return dt }; return alStr(dt) }(), "val")
										}(),
										func() any {
											return alAnd(
												pairp(args),
												func() any {
													return alAnd((alTail(args) == nil), func() any { return xaAirRaRematImmP(alHead(args), tname) })
												},
											)
										},
									)
								},
							)
						},
					)
				},
			),
			func() any {
				return xaAirRaRematF64P(op, dsts, args, tname)
			},
		)
		dn := func() any { if alTruthy(cand) { return nth(0, alHead(dsts)) }; return nil }()
		dup := alAnd(cand, func() any { return alHas(defs, dn) })
		sp := xaAirRaRematSpOpP(op)
		nk := func() any { if alTruthy(sp) { return alWrap((k + 1)) }; return k }()
		return xaAirRaRematPreScan(
			blocks,
			b,
			nb,
			alWrap((i + 1)),
			insts,
			ni,
			nk,
			tname,
			func() any { if (alTruthy(cand) && (!alTruthy(dup))) { return alPut(defs, dn, ins) }; return defs }(),
			func() any {
				var b1 map[any]any = func() any { if ((fvars == nil) && (pvars == nil)) { return bad }; return xaAirRaRematMarkBadU(fvars, pvars, bad) }() // !unique
				if alTruthy(dup) {
					return alPut(b1, dn, true)
				} else {
					return b1
				}
			}(),
			func() any { if (alTruthy(cand) && (!alTruthy(dup))) { return alPut(defpos, dn, alCons(alWrap((b - 1)), k)) }; return defpos }(),
			totals,
			alOr(anySp, func() any { return sp }),
		)
	} else if (b >= nb) {
		return []any{
			defs,
			bad,
			defpos,
			func() any { if (b > 0) { return i64VecSet(totals, alWrap((b - 1)), k) }; return totals }(),
			anySp,
		}
	} else {
		is := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirRaRematPreScan(
			blocks,
			alWrap((b + 1)),
			nb,
			0,
			is,
			alLen(is),
			0,
			tname,
			defs,
			bad,
			defpos,
			func() any { if (b > 0) { return i64VecSet(totals, alWrap((b - 1)), k) }; return totals }(),
			anySp,
		)
	}
}

// Adds to unique `!map` `split` every candidate variable in a flat `blk-ref` edge argument list.
// local
// !unique: split: !map, -> !map
func xaAirRaRematSpBargsU(args any, b int64, k int64, defpos any, totals []int64, bad any, split map[any]any) map[any]any {
	if (args == nil) {
		return split
	} else {
		a := alHead(args)
		if (pairp(a) && alEq(alHead(a), alSym("var"))) {
			vn := nth(1, a)
			dp := alGet(defpos, vn)
			cross := alAnd(
				(!(dp == nil)),
				func() any {
					return alAnd(
						(!(alHas(bad, vn))),
						func() any {
							return func() any { if (alHead(dp) == b) { return (k > alTail(dp)) }; return ((k > 0) || (alVecRef(totals, alHead(dp)) > alTail(dp))) }()
						},
					)
				},
			)
			return xaAirRaRematSpBargsU(
				alTail(args),
				b,
				k,
				defpos,
				totals,
				bad,
				func() any { if alTruthy(cross) { return alPut(split, vn, true) }; return split }(),
			)
		} else {
			return xaAirRaRematSpBargsU(alTail(args), b, k, defpos, totals, bad, split)
		}
	}
}

// Adds to unique `!map` `split` every candidate variable referenced in operand list `args` across a safepoint.
// local
// !unique: split: !map, -> !map
func xaAirRaRematSpArgsU(args any, b int64, k int64, defpos any, totals []int64, bad any, split map[any]any) map[any]any {
	if (args == nil) {
		return split
	} else {
		a := alHead(args)
		tag := func() any { if pairp(a) { return alHead(a) }; return nil }()
		if alEq(tag, alSym("var")) {
			vn := nth(1, a)
			dp := alGet(defpos, vn)
			cross := alAnd(
				(!(dp == nil)),
				func() any {
					return alAnd(
						(!(alHas(bad, vn))),
						func() any {
							return func() any { if (alHead(dp) == b) { return (k > alTail(dp)) }; return ((k > 0) || (alVecRef(totals, alHead(dp)) > alTail(dp))) }()
						},
					)
				},
			)
			return xaAirRaRematSpArgsU(
				alTail(args),
				b,
				k,
				defpos,
				totals,
				bad,
				func() any { if alTruthy(cross) { return alPut(split, vn, true) }; return split }(),
			)
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirRaRematSpArgsU(
				alTail(args),
				b,
				k,
				defpos,
				totals,
				bad,
				xaAirRaRematSpBargsU(nth(2, a), b, k, defpos, totals, bad, split),
			)
		} else if (alEq(tag, alSym("sw-arm")) && pairp(nth(2, a)) && alEq(alHead(nth(2, a)), alSym("blk-ref"))) {
			return xaAirRaRematSpArgsU(
				alTail(args),
				b,
				k,
				defpos,
				totals,
				bad,
				xaAirRaRematSpBargsU(nth(2, nth(2, a)), b, k, defpos, totals, bad, split),
			)
		} else {
			return xaAirRaRematSpArgsU(alTail(args), b, k, defpos, totals, bad, split)
		}
	}
}

// Pass 2 over all blocks using `!map` `split` and O(1) `i64-vec` `totals`.
// local
// !unique: split: !map, -> !map
func xaAirRaRematSpSplitU(blocks []any, b int64, nb int64, i int64, insts any, ni int64, term any, k int64, defpos any, totals []int64, bad any, split map[any]any) map[any]any {
	if (i < ni) {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		return xaAirRaRematSpSplitU(
			blocks,
			b,
			nb,
			alWrap((i + 1)),
			insts,
			ni,
			term,
			func() any { if alTruthy(xaAirRaRematSpOpP(op)) { return alWrap((k + 1)) }; return k }(),
			defpos,
			totals,
			bad,
			xaAirRaRematSpArgsU(xaAirInstArgs(ins), alWrap((b - 1)), k, defpos, totals, bad, split),
		)
	} else if (!(term == nil)) {
		return xaAirRaRematSpSplitU(
			blocks,
			b,
			nb,
			0,
			nil,
			0,
			nil,
			0,
			defpos,
			totals,
			bad,
			xaAirRaRematSpArgsU(xaAirTermArgs(term), alWrap((b - 1)), k, defpos, totals, bad, split),
		)
	} else if (b >= nb) {
		return split
	} else {
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		return xaAirRaRematSpSplitU(
			blocks,
			alWrap((b + 1)),
			nb,
			0,
			is,
			alLen(is),
			xaAirBlkTerm(blk),
			0,
			defpos,
			totals,
			bad,
			split,
		)
	}
}

// Pre-allocation rematerialization: clones every cheap constant whose value is live across a call or safepoint at
// its uses (where it would otherwise occupy a root register or a GC slot; for an `f64` constant only on x86-64, which
// has no callee-saved FP register, xa-air-ra-remat-presplit-keep), so the common case needs no second
// allocation, after marking x86-64 loop-exit call blocks cold (xa-air-ra-xc-mark-exit-calls). Returns the function
// unchanged when neither applies.
func xaAirRaRematPresplit(airFn0 any, target any) any {
	airFn := xaAirRaXcMarkExitCalls(airFn0, target)
	blocks := xaAirFnBlocks(airFn)
	nb := alLen(blocks)
	sc := func() any {
		if (nb == 0) {
			return nil
		} else {
			return xaAirRaRematPreScan(
				blocks,
				0,
				nb,
				0,
				nil,
				0,
				0,
				xaAirRaTgtName(target),
				map[any]any{},
				map[any]any{},
				map[any]any{},
				i64VecMake(nb, 0),
				nil,
			)
		}
	}()
	if ((sc == nil) || (!(alTruthy(nth(4, sc)))) || (alLen(nth(0, sc)) == 0)) {
		return airFn
	} else {
		split := xaAirRaRematPresplitKeepBlks(
			xaAirRaRematSpSplitU(
				blocks,
				0,
				nb,
				0,
				nil,
				0,
				nil,
				0,
				nth(2, sc),
				nth(3, sc),
				nth(1, sc),
				map[any]any{},
			),
			nth(0, sc),
			target,
			airFn,
		)
		if (alLen(split) == 0) {
			return airFn
		} else {
			return xaAirOptRebuildFn(
				airFn,
				xaAirRaRematBlks(blocks, 0, nb, split, nth(0, sc), xaAirFnValtbl(airFn), map[any]any{}, nil),
			)
		}
	}
}

