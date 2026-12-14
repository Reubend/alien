// [Alien pure view (go) | 177 fns, 0 structs | 0 effectful]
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
func alApply(fn any, args any) any { _ = args; return fn }

// `(11 d k)` / `(12 d k)` add-ri/sub-ri arm.
func xaBeX64PeepArm1112(ins any, op any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	d := alHead(alTail(ins))
	dRoot := func() any { if ((copyM == nil) || (d == 4) || (d == 5)) { return d }; return xaBeX64PeepCopyRoot(d, copyM, 4) }()
	disp0 := func() any { if (op == 11) { return nth(2, ins) }; return alWrap((0 - nth(2, ins))) }()
	if ((!(d == 4)) &&
		(!(d == 5)) &&
		pairp(r1) &&
		((alHead(alHead(r1)) == 11) || (alHead(alHead(r1)) == 12)) &&
		(nth(1, alHead(r1)) == d) &&
		alTruthy(func() any {
			op1 := alHead(alHead(r1))
			d2 := func() any { if (op1 == 11) { return nth(2, alHead(r1)) }; return alWrap((0 - nth(2, alHead(r1)))) }()
			delta := alWrap((disp0 + d2))
			return alAnd(
				(delta >= -2147483647),
				func() any {
					return alAnd(
						(delta <= 2147483647),
						func() any {
							return xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 8)
						},
					)
				},
			)
		}())) {
		op1 := alHead(alHead(r1))
		d2 := func() any { if (op1 == 11) { return nth(2, alHead(r1)) }; return alWrap((0 - nth(2, alHead(r1)))) }()
		delta := alWrap((disp0 + d2))
		if (delta == 0) {
			return xaBeX64PeepRunEx(
				alTail(r1),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				nil,
				backM,
				edgeCm,
				acc,
			)
		} else {
			folded := func() any { if (delta > 0) { return []any{11, d, delta} }; return []any{12, d, alWrap((0 - delta))} }()
			return xaBeX64PeepRunEx(
				alCons(folded, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				nil,
				backM,
				edgeCm,
				acc,
			)
		}
	} else if ((!(dRoot == d)) &&
		(!(dRoot == 4)) &&
		(!(dRoot == 5)) &&
		(!(disp0 == 0)) &&
		alTruthy(xaBeX64I32Fits(disp0)) &&
		alTruthy(xaBeX64PeepFlagsDeadNextP(r1, alTail(refM), 8))) {
		cmPost := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		return xaBeX64PeepRunEx(
			alCons([]any{14, d, dRoot, disp0}, r1),
			refM,
			safeSlotMin,
			hasJtblP,
			cmPost,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else {
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// Backwards-compatible 9-argument entry point for direct selftests and callers without an initial `const-m`.
func xaBeX64PeepRun(xs any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, lastFlags any, acc any) any {
	return xaBeX64PeepRunEx(
		xs,
		refM,
		safeSlotMin,
		hasJtblP,
		copyM,
		andM,
		slotM,
		nil,
		lastFlags,
		nil,
		nil,
		acc,
	)
}

// Scan all blocks of an AIR function and return `(has-switch-p . has-fp-get-p)` for peephole safety bounds.
func xaBeX64FnHasJtblOrFpP(blks any, i any, n any, hasSw any, hasFp any) any {
	if (i >= n) {
		return alCons(hasSw, hasFp)
	} else {
		blk := xaAirVBlkAt(blks, i)
		tm := xaAirBlkTerm(blk)
		sw1 := alOr(hasSw, func() any { return ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "switch")) })
		fp1 := alOr(
			hasFp,
			func() any {
				return xaBeX64BlkHasFpGetP(xaAirBlkInsts(blk), 0, xaAirVNinsts(xaAirBlkInsts(blk)))
			},
		)
		return xaBeX64FnHasJtblOrFpP(blks, alWrap((i + 1)), n, sw1, fp1)
	}
}

// Return true if any instruction in a block is `l.fp.get`, which may alias stack slots via raw frame pointers.
func xaBeX64BlkHasFpGetP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		op := xaAirInstOp(xaAirVInstAt(insts, i))
		return (alEq(op, alSym("l.fp.get")) || alEqual(op, "l.fp.get"))
	}()) {
		return true
	} else {
		return xaBeX64BlkHasFpGetP(insts, alWrap((i + 1)), n)
	}
}

// Collect `(47 lbl)` data-table relocation labels appended between `d-old` and `d-new` into `ref-m`.
func xaBeX64PeepCollectDataLbls(dNew any, dOld any, refM any) any {
	if ((dNew == nil) || alEq(dNew, dOld)) {
		return refM
	} else {
		it := alHead(dNew)
		if (pairp(it) && (alHead(it) == 47)) {
			l := nth(1, it)
			return xaBeX64PeepCollectDataLbls(
				alTail(dNew),
				dOld,
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
			)
		} else {
			return xaBeX64PeepCollectDataLbls(alTail(dNew), dOld, refM)
		}
	}
}

// Scan a block's instructions for direct user calls and record `flbl -> declared-arity` (0..5) in `m`.
func xaBeX64CollectBlkArities(insts any, i any, n any, fnLblMap any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any {
			if stringp(op0) {
				return op0
			} else if symbolp(op0) {
				return alStr(op0)
			} else {
				return alStr(op0)
			}
		}()
		if ((alLen(op) > 0) && (alAt(op, 0) == 99) && (alEqual(op, "call") || alEqual(op, "call.u"))) {
			cname := xaAirVCalleeName(xaAirInstArgs(ins))
			h := func() any { if ((cname == nil) || (fnLblMap == nil)) { return nil }; return alGet(fnLblMap, cname) }()
			if ((!(h == nil)) && numberp(nth(2, h)) && (nth(2, h) >= 0) && (nth(2, h) <= 5)) {
				return xaBeX64CollectBlkArities(insts, alWrap((i + 1)), n, fnLblMap, alPut(m, nth(0, h), nth(2, h)))
			} else {
				return xaBeX64CollectBlkArities(insts, alWrap((i + 1)), n, fnLblMap, m)
			}
		} else {
			return xaBeX64CollectBlkArities(insts, alWrap((i + 1)), n, fnLblMap, m)
		}
	}
}

// Collect declared fixed arities (0..5) of direct user callees/tailcallees referenced by one function.
func xaBeX64CollectFnArities(blks any, i any, n any, fnLblMap any, m any) any {
	if ((i >= n) || (fnLblMap == nil)) {
		return m
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		m1 := xaBeX64CollectBlkArities(insts, 0, xaAirVNinsts(insts), fnLblMap, m)
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaBeX64CollectFnArities(blks, alWrap((i + 1)), n, fnLblMap, m1)
		} else {
			top0 := xaAirTermOp(tm)
			top := func() any {
				if stringp(top0) {
					return top0
				} else if symbolp(top0) {
					return alStr(top0)
				} else {
					return alStr(top0)
				}
			}()
			if ((alLen(top) > 0) &&
				(alAt(top, 0) == 116) &&
				(alEqual(top, "tailcall") || alEqual(top, "tailcall.u"))) {
				cname := xaAirVCalleeName(xaAirTermArgs(tm))
				h := func() any { if (cname == nil) { return nil }; return alGet(fnLblMap, cname) }()
				if ((!(h == nil)) && numberp(nth(2, h)) && (nth(2, h) >= 0) && (nth(2, h) <= 5)) {
					return xaBeX64CollectFnArities(blks, alWrap((i + 1)), n, fnLblMap, alPut(m1, nth(0, h), nth(2, h)))
				} else {
					return xaBeX64CollectFnArities(blks, alWrap((i + 1)), n, fnLblMap, m1)
				}
			} else {
				return xaBeX64CollectFnArities(blks, alWrap((i + 1)), n, fnLblMap, m1)
			}
		}
	}
}

// Frame facts `fr` for xa-air-ra-resolve-parcopy-fp: nil when the function has SIMD values (their 16-byte XMM moves
// go through the frame scratch), else `(list "xmm15")` when the RA target reserves the free FP scratch `xmm15` (SysV
// and Android x86-64), or `(list nil)` (Win64, where `xmm15` is callee-saved and only `r11` may break FP cycles).
func xaBeX64ParcopyFpo(fr any) any {
	if alTruthy(xaBeX64FrHasSimd(fr)) {
		return nil
	} else if alTruthy(xaBeX64XmmFreeP(fr, 15)) {
		return []any{"xmm15"}
	} else {
		return []any{nil}
	}
}

// Resolve x86-64 parallel-copy `pairs` using `fr`'s register scratch facts so cycles avoid frame scratch slots.
func xaBeX64ResolveParcopyFr(pairs any, fr any) any {
	return xaAirRaResolveParcopyFp(pairs, "r11", xaBeX64ParcopyFpo(fr))
}

// Count all references (branches, jumps, calls, RIP-relative loads/stores, jump-table `.quad`) to each label.
// local
func xaBeX64ExtLblRefs(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 5) || (op == 6) || (op == 15) || (op == 16) || (op == 180)) {
			l := nth(2, ins)
			return xaBeX64ExtLblRefs(
				alTail(xs),
				alPut(m, l, alWrap((func() any { if alHas(m, l) { return alGet(m, l) }; return 0 }() + 1))),
			)
		} else if ((op == 7) || (op == 8) || (op == 9) || (op == 17) || (op == 47)) {
			l := nth(1, ins)
			return xaBeX64ExtLblRefs(
				alTail(xs),
				alPut(m, l, alWrap((func() any { if alHas(m, l) { return alGet(m, l) }; return 0 }() + 1))),
			)
		} else {
			return xaBeX64ExtLblRefs(alTail(xs), m)
		}
	}
}

// True when `xs` contains an indirect register jump (`op 60` `jmp-r`), so CFG/label passes fail closed.
// local
func xaBeX64ExtHasIndirectP(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 60) {
		return true
	} else {
		return xaBeX64ExtHasIndirectP(alTail(xs))
	}
}

// Convert unsigned 16-bit constant `k` (`0..65535`) to its sign-extended 64-bit value.
// local
func xaBeX64ExtSext16(k any) any {
	if (k >= 32768) {
		return (k - 65536)
	} else {
		return k
	}
}

// True when `ins` is a straight-line op that neither reads nor writes GPR `r` (safe inside a u16-skip prefix).
// local
func xaBeX64ExtIndepInsP(ins any, r any) any {
	op := alHead(ins)
	if ((op == 51) || (op == 191)) {
		return true
	} else if ((op == 1) ||
		(op == 2) ||
		(op == 14) ||
		(op == 22) ||
		(op == 26) ||
		(op == 28) ||
		(op == 38) ||
		(op == 135) ||
		(op == 143) ||
		(op == 245) ||
		(op == 261) ||
		(op == 263)) {
		return ((!(alHead(alTail(ins)) == r)) && (!(nth(2, ins) == r)))
	} else if ((op == 4) || (op == 10) || (op == 31) || (op == 141)) {
		return (!(alHead(alTail(ins)) == r))
	} else if (op == 140) {
		return (!(nth(2, ins) == r))
	} else {
		return nil
	}
}

// Skip an `r`-independent prefix before `(10 r K)` allowing forward join labels `(0 L)` whose every reference in
// `lrc-m` originates inside the skipped prefix (zero external predecessors). Returns `(cons rev-prefix tail)` or nil.
// local
func xaBeX64ExtSkipU16(r any, xs any, ltM any, lrcM any, inM any, pendM any, fuel int64, acc any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 10) && (alHead(alTail(ins)) == r)) {
			if (alLen(pendM) == 0) {
				return alCons(acc, xs)
			} else {
				return nil
			}
		} else if (op == 0) {
			l := nth(1, ins)
			if (alHas(inM, l) &&
				(alGet(inM, l) == func() any { if alHas(lrcM, l) { return alGet(lrcM, l) }; return 0 }())) {
				return xaBeX64ExtSkipU16(
					r,
					alTail(xs),
					ltM,
					lrcM,
					inM,
					func() any { if alHas(pendM, l) { return alDel(pendM, l) }; return pendM }(),
					alWrap((fuel - 1)),
					alCons(ins, acc),
				)
			} else {
				return nil
			}
		} else if ((op == 5) || (op == 6)) {
			l := nth(2, ins)
			in1 := alPut(inM, l, alWrap((func() any { if alHas(inM, l) { return alGet(inM, l) }; return 0 }() + 1)))
			deadP := xaBeX64PpDeadAtTgtP(r, l, ltM, true)
			p1 := func() any { if alTruthy(deadP) { return pendM }; return alPut(pendM, l, true) }()
			return xaBeX64ExtSkipU16(r, alTail(xs), ltM, lrcM, in1, p1, alWrap((fuel - 1)), alCons(ins, acc))
		} else if alTruthy(xaBeX64ExtIndepInsP(ins, r)) {
			return xaBeX64ExtSkipU16(r, alTail(xs), ltM, lrcM, inM, pendM, alWrap((fuel - 1)), alCons(ins, acc))
		} else {
			return nil
		}
	}
}

// Fold `(143 r b d) (31 r 65535)` across an internal-only join prefix into signed 16-bit equality `cmp`s.
// local
func xaBeX64ExtTryU16Join(ins any, r1 any, ltM any, lrcM any) any {
	r := alHead(alTail(ins))
	if ((r == 4) ||
		(r == 5) ||
		(r1 == nil) ||
		(!(alHead(alHead(r1)) == 31)) ||
		(!(alHead(alTail(alHead(r1))) == r)) ||
		(!(alEqual(nth(2, alHead(r1)), 65535))) ||
		(alTail(r1) == nil) ||
		(!(alTruthy(xaBeX64PpFlagsDeadP(alTail(r1), 16))))) {
		return nil
	} else {
		sk := xaBeX64ExtSkipU16(r, alTail(r1), ltM, lrcM, map[any]any{}, map[any]any{}, 28, nil)
		if (sk == nil) {
			return nil
		} else {
			preRev := alHead(sk)
			c2 := alTail(sk)
			ci := alHead(c2)
			if (!((alHead(ci) == 10) &&
				(alHead(alTail(ci)) == r) &&
				numberp(nth(2, ci)) &&
				(nth(2, ci) >= 0) &&
				(nth(2, ci) <= 65535) &&
				pairp(alTail(c2)) &&
				((alHead(alHead(alTail(c2))) == 5) || (alHead(alHead(alTail(c2))) == 6)) &&
				(alEqual(alHead(alTail(alHead(alTail(c2)))), "e") ||
					alEqual(alHead(alTail(alHead(alTail(c2)))), "ne")) &&
				alTruthy(xaBeX64PpDeadAtTgtP(r, nth(2, alHead(alTail(c2))), ltM, true)) &&
				alTruthy(xaBeX64PpFlagsDeadP(alGet(ltM, nth(2, alHead(alTail(c2)))), 16)))) {
				return nil
			} else {
				sk1 := xaBeX64ExtSext16(nth(2, ci))
				j1 := alHead(alTail(c2))
				r3 := alTail(alTail(c2))
				mid := xaAppendFast(preRev, []any{ins})
				if (alTruthy(xaBeX64PpOverwritesSoonP(r, r3, ltM, 12)) && alTruthy(xaBeX64PpFlagsDeadP(r3, 16))) {
					return alCons(alCons(j1, alCons([]any{10, r, sk1}, mid)), r3)
				} else if (pairp(r3) &&
					(alHead(alHead(r3)) == 10) &&
					(alHead(alTail(alHead(r3))) == r) &&
					numberp(nth(2, alHead(r3))) &&
					(nth(2, alHead(r3)) >= 0) &&
					(nth(2, alHead(r3)) <= 65535) &&
					pairp(alTail(r3)) &&
					((alHead(alHead(alTail(r3))) == 5) || (alHead(alHead(alTail(r3))) == 6)) &&
					(alEqual(alHead(alTail(alHead(alTail(r3)))), "e") ||
						alEqual(alHead(alTail(alHead(alTail(r3)))), "ne")) &&
					alTruthy(xaBeX64PpDeadAtTgtP(r, nth(2, alHead(alTail(r3))), ltM, true)) &&
					alTruthy(xaBeX64PpFlagsDeadP(alGet(ltM, nth(2, alHead(alTail(r3)))), 16)) &&
					alTruthy(xaBeX64PpFlagsDeadP(alTail(alTail(r3)), 16)) &&
					alTruthy(xaBeX64PpOverwritesSoonP(r, alTail(alTail(r3)), ltM, 16))) {
					return alCons(alCons(alHead(alTail(r3)), alCons([]any{10, r, xaBeX64ExtSext16(nth(2, alHead(r3)))}, alCons(j1, alCons([]any{10, r, sk1}, mid)))), alTail(alTail(r3)))
				} else {
					return nil
				}
			}
		}
	}
}

// Scan from `(143 r1 b1 d1) (31 r1 65535)` to a matching `(143 r2 b2 d2) (31 r2 65535) (22 r1/r2) (jcc e/ne)`
// rewriting any intermediate `(10 r1 K) (140 e/ne t)` to signed `sext16(K)` and dropping both `and 0xffff` masks.
// local
func xaBeX64ExtScanU16Pair(r1 any, xs any, ltM any, fuel int64, acc any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		if ((op == 143) &&
			(!(alHead(alTail(ins)) == r1)) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			(!(nth(2, ins) == r1)) &&
			pairp(rest) &&
			(alHead(alHead(rest)) == 31) &&
			(alHead(alTail(alHead(rest))) == alHead(alTail(ins))) &&
			alEqual(nth(2, alHead(rest)), 65535) &&
			pairp(alTail(rest)) &&
			(alHead(alHead(alTail(rest))) == 22) &&
			pairp(alTail(alTail(rest))) &&
			((alHead(alHead(alTail(alTail(rest)))) == 5) || (alHead(alHead(alTail(alTail(rest)))) == 6)) &&
			(alEqual(alHead(alTail(alHead(alTail(alTail(rest))))), "e") ||
				alEqual(alHead(alTail(alHead(alTail(alTail(rest))))), "ne"))) {
			r2 := alHead(alTail(ins))
			cmpi := alHead(alTail(rest))
			jcc := alHead(alTail(alTail(rest)))
			tail := alTail(alTail(alTail(rest)))
			ca := alHead(alTail(cmpi))
			cb := nth(2, cmpi)
			if ((((ca == r1) && (cb == r2)) || ((ca == r2) && (cb == r1))) &&
				alTruthy(xaBeX64PpFlagsDeadP(tail, 16)) &&
				alTruthy(xaBeX64PpFlagsDeadP(alGet(ltM, nth(2, jcc)), 16)) &&
				alTruthy(xaBeX64PpDeadAtTgtP(r1, nth(2, jcc), ltM, true)) &&
				alTruthy(xaBeX64PpDeadAtTgtP(r2, nth(2, jcc), ltM, true)) &&
				alTruthy(xaBeX64PpOverwritesSoonP(r1, tail, ltM, 16)) &&
				alTruthy(xaBeX64PpOverwritesSoonP(r2, tail, ltM, 16))) {
				return alCons(alCons(jcc, alCons(cmpi, alCons(ins, acc))), tail)
			} else {
				return nil
			}
		} else if ((op == 10) &&
			(alHead(alTail(ins)) == r1) &&
			numberp(nth(2, ins)) &&
			(nth(2, ins) >= 0) &&
			(nth(2, ins) <= 65535) &&
			pairp(rest) &&
			(alHead(alHead(rest)) == 140) &&
			(alEqual(alHead(alTail(alHead(rest))), "e") || alEqual(alHead(alTail(alHead(rest))), "ne")) &&
			(!(nth(2, alHead(rest)) == r1)) &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(rest), 16))) {
			return xaBeX64ExtScanU16Pair(
				r1,
				alTail(rest),
				ltM,
				alWrap((fuel - 2)),
				alCons(alHead(rest), alCons([]any{10, r1, xaBeX64ExtSext16(nth(2, ins))}, acc)),
			)
		} else if (((op == 5) || (op == 6)) && alTruthy(xaBeX64PpDeadAtTgtP(r1, nth(2, ins), ltM, true))) {
			return xaBeX64ExtScanU16Pair(r1, rest, ltM, alWrap((fuel - 1)), alCons(ins, acc))
		} else if alTruthy(xaBeX64ExtIndepInsP(ins, r1)) {
			return xaBeX64ExtScanU16Pair(r1, rest, ltM, alWrap((fuel - 1)), alCons(ins, acc))
		} else {
			return nil
		}
	}
}

// Try folding paired `movswq + and 65535` equality comparisons (`r1 == r2`) without either 65535 mask.
// local
func xaBeX64ExtTryU16Pair(ins any, r1 any, ltM any) any {
	r := alHead(alTail(ins))
	if ((r == 4) ||
		(r == 5) ||
		(r1 == nil) ||
		(!(alHead(alHead(r1)) == 31)) ||
		(!(alHead(alTail(alHead(r1))) == r)) ||
		(!(alEqual(nth(2, alHead(r1)), 65535))) ||
		(alTail(r1) == nil) ||
		(!(alTruthy(xaBeX64PpFlagsDeadP(alTail(r1), 16))))) {
		return nil
	} else {
		return xaBeX64ExtScanU16Pair(r, alTail(r1), ltM, 24, []any{ins})
	}
}

// Fold `(148 tmp b i 0 d0)` (`lea [b+i+d0]`) into indexed 64-bit/8-bit load/store `(187/188/40/41)` when `tmp` dies.
// local
func xaBeX64ExtTryLeaMem(ins any, r1 any, ltM any) any {
	if ((r1 == nil) || (!(nth(4, ins) == 0))) {
		return nil
	} else {
		tmp := nth(1, ins)
		b := nth(2, ins)
		ix := nth(3, ins)
		d0 := nth(5, ins)
		i1 := alHead(r1)
		op1 := alHead(i1)
		r2 := alTail(r1)
		if ((tmp == 4) || (tmp == 5) || (ix == 4)) {
			return nil
		} else if ((op1 == 38) &&
			(nth(2, i1) == tmp) &&
			(!(tmp == b)) &&
			(!(tmp == ix)) &&
			(!(alHead(alTail(i1)) == tmp)) &&
			(!(alHead(alTail(i1)) == b)) &&
			(!(alHead(alTail(i1)) == ix)) &&
			pairp(r2) &&
			(alHead(alHead(r2)) == 34) &&
			(alHead(alTail(alHead(r2))) == alHead(alTail(i1))) &&
			pairp(alTail(r2)) &&
			(alHead(alHead(alTail(r2))) == 38) &&
			(alHead(alTail(alHead(alTail(r2)))) == tmp) &&
			(nth(2, alHead(alTail(r2))) == tmp) &&
			alTruthy(xaBeX64I32Fits((d0 + nth(3, i1)))) &&
			alTruthy(xaBeX64I32Fits((d0 + nth(3, alHead(alTail(r2)))))) &&
			(!((b == 5) && (((d0 + nth(3, i1)) < 0) || ((d0 + nth(3, alHead(alTail(r2)))) < 0))))) {
			return alCons([]any{
				[]any{40, tmp, b, ix, (d0 + nth(3, alHead(alTail(r2))))},
				alHead(r2),
				[]any{40, alHead(alTail(i1)), b, ix, (d0 + nth(3, i1))},
			}, alTail(alTail(r2)))
		} else if (((op1 == 2) || (op1 == 38)) &&
			(nth(2, i1) == tmp) &&
			alTruthy(xaBeX64I32Fits((d0 + nth(3, i1)))) &&
			(!((b == 5) && ((d0 + nth(3, i1)) < 0))) &&
			((alHead(alTail(i1)) == tmp) || alTruthy(xaBeX64PpOverwritesSoonP(tmp, r2, ltM, 12)))) {
			return alCons([]any{
				[]any{
					func() any { if (op1 == 2) { return 187 }; return 40 }(),
					alHead(alTail(i1)),
					b,
					ix,
					(d0 + nth(3, i1)),
				},
			}, r2)
		} else if (((op1 == 3) || (op1 == 39)) &&
			(nth(1, i1) == tmp) &&
			(!(nth(3, i1) == tmp)) &&
			alTruthy(xaBeX64I32Fits((d0 + nth(2, i1)))) &&
			(!((b == 5) && ((d0 + nth(2, i1)) < 0))) &&
			alTruthy(xaBeX64PpOverwritesSoonP(tmp, r2, ltM, 12))) {
			return alCons([]any{
				[]any{
					func() any { if (op1 == 3) { return 188 }; return 41 }(),
					b,
					ix,
					nth(3, i1),
					(d0 + nth(2, i1)),
				},
			}, r2)
		} else {
			return nil
		}
	}
}

// Linear pass for extended u16-mask elision and `lea` + indexed load/store folding.
// local
func xaBeX64ExtU16LeaLoop(xs any, ltM any, lrcM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 143) && (!(xaBeX64ExtTryU16Join(ins, r1, ltM, lrcM) == nil))) {
			m := xaBeX64ExtTryU16Join(ins, r1, ltM, lrcM)
			return xaBeX64ExtU16LeaLoop(alTail(m), ltM, lrcM, append(alHead(m), acc))
		} else if ((op == 148) && (!(xaBeX64ExtTryLeaMem(ins, r1, ltM) == nil))) {
			m := xaBeX64ExtTryLeaMem(ins, r1, ltM)
			return xaBeX64ExtU16LeaLoop(alTail(m), ltM, lrcM, append(alHead(m), acc))
		} else {
			return xaBeX64ExtU16LeaLoop(r1, ltM, lrcM, alCons(ins, acc))
		}
	}
}

// Second linear pass for paired `movswq + and 65535` equality comparisons (after internal-join u16 folding).
// local
func xaBeX64ExtU16PairLoop(xs any, ltM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 143) && (!(xaBeX64ExtTryU16Pair(ins, r1, ltM) == nil))) {
			m := xaBeX64ExtTryU16Pair(ins, r1, ltM)
			return xaBeX64ExtU16PairLoop(alTail(m), ltM, append(alHead(m), acc))
		} else {
			return xaBeX64ExtU16PairLoop(r1, ltM, alCons(ins, acc))
		}
	}
}

// Bitmask of GPRs overwritten by `ins` (65535 for calls/unknown ops so range facts stay conservative).
// local
func xaBeX64ExtDefMask(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 3, 5, 6, 7, 8, 10, 13, 18, 20, 21, 22, 28, 263, 39, 41, 43, 45, 50, 51, 71, 75, 136, 142, 144, 186, 188, 190, 191, 210, 211, 248:
		return 0
	case 17:
		return 2048
	case 1, 2, 4, 11, 12, 14, 15, 16, 19, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 56, 57, 58, 61, 62, 67, 69, 70, 77, 78, 80, 84, 93, 120, 132, 135, 137, 138, 207, 139, 141, 143, 148, 163, 183, 187, 189, 245, 246, 247, 261:
		return alWrap(alShl(1, nth(1, ins)))
	case 76, 140, 145:
		return alWrap(alShl(1, nth(2, ins)))
	case 52:
		return 4
	case 63, 64, 65, 66, 238:
		return 5
	default:
		return 65535
	}
}

// Clear bit `r` from a 16-bit GPR mask.
// local
func xaBeX64ExtClr(m any, r any) any {
	return (m & (65535 ^ alWrap(alShl(1, r))))
}

// Update straight-line `(u8 . (u16 . lo))` value-range bitmasks across `ins` (reset at labels/calls).
// local
func xaBeX64ExtStepU16m(ins any, u8 any, u16 any, lo any) any {
	op := alHead(ins)
	if ((op == 0) || (op == 9) || (op == 59) || (op == 60)) {
		return []any{0, 0, 0}
	} else if ((op == 38) || (op == 40)) {
		b := alWrap(alShl(1, alHead(alTail(ins))))
		return []any{(u8 | b), (u16 | b), (lo | b)}
	} else if ((op == 31) && numberp(nth(2, ins)) && (nth(2, ins) >= 0) && (nth(2, ins) <= 65535)) {
		d := alHead(alTail(ins))
		b := alWrap(alShl(1, d))
		k := nth(2, ins)
		return []any{
			func() any { if (k <= 255) { return (u8 | b) }; return xaBeX64ExtClr(u8, d) }(),
			(u16 | b),
			func() any { if (k <= 60000) { return (lo | b) }; return xaBeX64ExtClr(lo, d) }(),
		}
	} else if ((op == 34) &&
		alEqual(nth(2, ins), 8) &&
		(!((u8 & alWrap(alShl(1, alHead(alTail(ins))))) == 0))) {
		d := alHead(alTail(ins))
		b := alWrap(alShl(1, d))
		return []any{xaBeX64ExtClr(u8, d), (u16 | b), xaBeX64ExtClr(lo, d)}
	} else if ((op == 25) &&
		(!((u16 & alWrap(alShl(1, alHead(alTail(ins))))) == 0)) &&
		(!((u16 & alWrap(alShl(1, nth(2, ins)))) == 0))) {
		d := alHead(alTail(ins))
		return []any{xaBeX64ExtClr(u8, d), (u16 | alWrap(alShl(1, d))), xaBeX64ExtClr(lo, d)}
	} else if ((op == 33) &&
		alEqual(nth(2, ins), 65535) &&
		(!((u16 & alWrap(alShl(1, alHead(alTail(ins))))) == 0))) {
		d := alHead(alTail(ins))
		return []any{xaBeX64ExtClr(u8, d), (u16 | alWrap(alShl(1, d))), xaBeX64ExtClr(lo, d)}
	} else if ((op == 32) &&
		numberp(nth(2, ins)) &&
		(nth(2, ins) >= 0) &&
		(nth(2, ins) <= 65535) &&
		(!((u16 & alWrap(alShl(1, alHead(alTail(ins))))) == 0))) {
		d := alHead(alTail(ins))
		return []any{xaBeX64ExtClr(u8, d), (u16 | alWrap(alShl(1, d))), xaBeX64ExtClr(lo, d)}
	} else if (op == 1) {
		d := alHead(alTail(ins))
		s := nth(2, ins)
		bd := alWrap(alShl(1, d))
		bs := alWrap(alShl(1, s))
		return []any{
			func() any { if ((u8 & bs) == 0) { return xaBeX64ExtClr(u8, d) }; return (u8 | bd) }(),
			func() any { if ((u16 & bs) == 0) { return xaBeX64ExtClr(u16, d) }; return (u16 | bd) }(),
			func() any { if ((lo & bs) == 0) { return xaBeX64ExtClr(lo, d) }; return (lo | bd) }(),
		}
	} else if ((op == 14) &&
		numberp(nth(3, ins)) &&
		(nth(3, ins) >= 0) &&
		(nth(3, ins) <= 4096) &&
		(!((lo & alWrap(alShl(1, nth(2, ins)))) == 0))) {
		d := alHead(alTail(ins))
		b := alWrap(alShl(1, d))
		return []any{xaBeX64ExtClr(u8, d), (u16 | b), xaBeX64ExtClr(lo, d)}
	} else {
		km := (65535 ^ xaBeX64ExtDefMask(ins))
		return []any{(u8 & km), (u16 & km), (lo & km)}
	}
}

// Fold 16-bit byte-swap `(shr v 8) | ((shl v 8) & 0xff00)` into `(1 a v) (138 a) (35 a 16)` when `v` is proven u16.
// local
func xaBeX64ExtBs16Loop(xs any, ltM any, lrc any, u8 any, u16 any, lo any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 28) &&
			(alHead(alTail(ins)) == nth(2, ins)) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 5) || (alHead(alHead(r1)) == 6)) &&
			alEqual(alHead(alTail(alHead(r1))), "s") &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 10) &&
			(alHead(alTail(alHead(alTail(r1)))) == alHead(alTail(ins))) &&
			numberp(nth(2, alHead(alTail(r1)))) &&
			(nth(2, alHead(alTail(r1))) >= 0) &&
			(nth(2, alHead(alTail(r1))) <= 60000) &&
			pairp(alTail(alTail(r1))) &&
			((alHead(alHead(alTail(alTail(r1)))) == 5) || (alHead(alHead(alTail(alTail(r1)))) == 6)) &&
			alEqual(alHead(alTail(alHead(alTail(alTail(r1))))), "g")) {
			b := alWrap(alShl(1, alHead(alTail(ins))))
			return xaBeX64ExtBs16Loop(
				alTail(alTail(alTail(r1))),
				ltM,
				lrc,
				u8,
				(u16 | b),
				(lo | b),
				alCons(alHead(alTail(alTail(r1))), alCons(alHead(alTail(r1)), alCons(alHead(r1), alCons(ins, acc)))),
			)
		} else if ((op == 10) &&
			numberp(nth(2, ins)) &&
			(nth(2, ins) >= 65535) &&
			(!((u16 & alWrap(alShl(1, alHead(alTail(ins))))) == 0)) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 5) || (alHead(alHead(r1)) == 6)) &&
			alEqual(alHead(alTail(alHead(r1))), "a") &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(r1), 16))) {
			return xaBeX64ExtBs16Loop(alTail(r1), ltM, lrc, u8, u16, lo, acc)
		} else if ((op == 56) &&
			(!(alHead(alTail(ins)) == nth(2, ins))) &&
			(!(xaBeX64ExtMatchCsumFold(ins, r1, lrc) == nil))) {
			mf := xaBeX64ExtMatchCsumFold(ins, r1, lrc)
			res := nth(0, mf)
			oth := nth(1, mf)
			hasCl := nth(4, mf)
			return xaBeX64ExtBs16Loop(
				nth(2, mf),
				ltM,
				lrc,
				func() any { if alTruthy(hasCl) { return 0 }; return xaBeX64ExtClr(xaBeX64ExtClr(u8, res), oth) }(),
				func() any { if alTruthy(hasCl) { return alWrap(alShl(1, res)) }; return (xaBeX64ExtClr(u16, oth) | alWrap(alShl(1, res))) }(),
				func() any { if alTruthy(hasCl) { return 0 }; return xaBeX64ExtClr(xaBeX64ExtClr(lo, res), oth) }(),
				append(nth(3, mf), acc),
			)
		} else if ((op == 1) &&
			(!(alHead(alTail(ins)) == nth(2, ins))) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			(!((u16 & alWrap(alShl(1, nth(2, ins)))) == 0)) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{35, alHead(alTail(ins)), 8}) &&
			pairp(alTail(r1)) &&
			alEqual(alHead(alTail(r1)), []any{34, nth(2, ins), 8}) &&
			pairp(alTail(alTail(r1))) &&
			alEqual(alHead(alTail(alTail(r1))), []any{31, nth(2, ins), 65280}) &&
			pairp(alTail(alTail(alTail(r1)))) &&
			alEqual(alHead(alTail(alTail(alTail(r1)))), []any{25, alHead(alTail(ins)), nth(2, ins)}) &&
			alTruthy(xaBeX64PpOverwritesSoonP(nth(2, ins), alTail(alTail(alTail(alTail(r1)))), ltM, 20)) &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(alTail(alTail(alTail(r1)))), 16))) {
			a := alHead(alTail(ins))
			v := nth(2, ins)
			return xaBeX64ExtBs16Loop(
				alTail(alTail(alTail(alTail(r1)))),
				ltM,
				lrc,
				xaBeX64ExtClr(u8, a),
				(u16 | alWrap(alShl(1, a))),
				xaBeX64ExtClr(lo, a),
				alCons([]any{35, a, 16}, alCons([]any{138, a}, alCons([]any{1, a, v}, acc))),
			)
		} else if ((op == 1) &&
			(!(alHead(alTail(ins)) == nth(2, ins))) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			(!((u16 & alWrap(alShl(1, nth(2, ins)))) == 0)) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{35, alHead(alTail(ins)), 8}) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 1) &&
			(nth(2, alHead(alTail(r1))) == nth(2, ins)) &&
			alTruthy(func() any {
				a := alHead(alTail(ins))
				v := nth(2, ins)
				b := alHead(alTail(alHead(alTail(r1))))
				r3 := alTail(alTail(r1))
				return alAnd(
					(!(b == a)),
					func() any {
						return alAnd(
							(!(b == v)),
							func() any {
								return alAnd(
									(!(b == 4)),
									func() any {
										return alAnd(
											(!(b == 5)),
											func() any {
												return alAnd(
													pairp(r3),
													func() any {
														return alAnd(
															alEqual(alHead(r3), []any{34, b, 8}),
															func() any {
																return alAnd(
																	pairp(alTail(r3)),
																	func() any {
																		return alAnd(
																			alEqual(alHead(alTail(r3)), []any{31, b, 65280}),
																			func() any {
																				return alAnd(
																					pairp(alTail(alTail(r3))),
																					func() any {
																						return alAnd(
																							alEqual(alHead(alTail(alTail(r3))), []any{25, a, b}),
																							func() any {
																								return alAnd(
																									xaBeX64PpOverwritesSoonP(b, alTail(alTail(alTail(r3))), ltM, 20),
																									func() any {
																										return xaBeX64PpFlagsDeadP(alTail(alTail(alTail(r3))), 16)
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
			}())) {
			a := alHead(alTail(ins))
			v := nth(2, ins)
			tail := alTail(alTail(alTail(alTail(alTail(r1)))))
			return xaBeX64ExtBs16Loop(
				tail,
				ltM,
				lrc,
				xaBeX64ExtClr(u8, a),
				(u16 | alWrap(alShl(1, a))),
				xaBeX64ExtClr(lo, a),
				alCons([]any{35, a, 16}, alCons([]any{138, a}, alCons([]any{1, a, v}, acc))),
			)
		} else {
			st := xaBeX64ExtStepU16m(ins, u8, u16, lo)
			return xaBeX64ExtBs16Loop(r1, ltM, lrc, nth(0, st), nth(1, st), nth(2, st), alCons(ins, acc))
		}
	}
}

// Match 4-instruction 16-bit fold step `(1 dst src) (31 dst 65535) (35 src 16) (23 dst src)`; returns `(rev-4 . tail)`.
// local
func xaBeX64ExtMatchF16(xs any, dst any, src any) any {
	if (pairp(xs) &&
		alEqual(alHead(xs), []any{1, dst, src}) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(alTail(xs)), []any{31, dst, 65535}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(alHead(alTail(alTail(xs))), []any{35, src, 16}) &&
		pairp(alTail(alTail(alTail(xs)))) &&
		alEqual(alHead(alTail(alTail(alTail(xs)))), []any{23, dst, src})) {
		return alCons([]any{
			alHead(alTail(alTail(alTail(xs)))),
			alHead(alTail(alTail(xs))),
			alHead(alTail(xs)),
			alHead(xs),
		}, alTail(alTail(alTail(alTail(xs)))))
	} else {
		return nil
	}
}

// Match full 64->16-bit 1's-complement fold `(56 d s) (35 s 32) (23 d s)` + 3x `f16` steps (+ optional `xor 0xffff`
// and single-reference `jne L; mov s, 65535; (0 L)` clamp). Returns `(list res other tail rev has-cl)` or nil.
// local
func xaBeX64ExtMatchCsumFold(ins any, r1 any, lrc any) any {
	d := alHead(alTail(ins))
	s := nth(2, ins)
	if (!(pairp(r1) &&
		alEqual(alHead(r1), []any{35, s, 32}) &&
		pairp(alTail(r1)) &&
		alEqual(alHead(alTail(r1)), []any{23, d, s}))) {
		return nil
	} else {
		p0 := []any{alHead(alTail(r1)), alHead(r1), ins}
		m1 := xaBeX64ExtMatchF16(alTail(alTail(r1)), s, d)
		if (m1 == nil) {
			return nil
		} else {
			m2 := xaBeX64ExtMatchF16(alTail(m1), d, s)
			if (m2 == nil) {
				return nil
			} else {
				m3 := xaBeX64ExtMatchF16(alTail(m2), s, d)
				if (m3 == nil) {
					return nil
				} else {
					acc0 := append(alHead(m3), append(alHead(m2), append(alHead(m1), p0)))
					t0 := alTail(m3)
					hasX := (pairp(t0) && alEqual(alHead(t0), []any{33, s, 65535}))
					acc1 := func() any { if alTruthy(hasX) { return alCons(alHead(t0), acc0) }; return acc0 }()
					t1 := func() any { if alTruthy(hasX) { return alTail(t0) }; return t0 }()
					hasCl := alAnd(
						hasX,
						func() any {
							return (pairp(t1) &&
								((alHead(alHead(t1)) == 5) || (alHead(alHead(t1)) == 6)) &&
								alEqual(alHead(alTail(alHead(t1))), "ne") &&
								pairp(alTail(t1)) &&
								alEqual(alHead(alTail(t1)), []any{4, s, 65535}) &&
								pairp(alTail(alTail(t1))) &&
								alEqual(alHead(alTail(alTail(t1))), []any{0, nth(2, alHead(t1))}) &&
								(func() any { if alHas(lrc, nth(2, alHead(t1))) { return alGet(lrc, nth(2, alHead(t1))) }; return 0 }() == 1))
						},
					)
					if alTruthy(hasCl) {
						return []any{
							s,
							d,
							alTail(alTail(alTail(t1))),
							alCons(alHead(alTail(alTail(t1))), alCons(alHead(alTail(t1)), alCons(alHead(t1), acc1))),
							true,
						}
					} else {
						return []any{s, d, t1, acc1, nil}
					}
				}
			}
		}
	}
}

// Fold `(4 m 4294967295)` (`0xffffffff`) followed by 1..2 32-bit zero-extension masks (`(1 d s) (26 d m)` and/or
// `(26 m s2)`) into zero-extending 32-bit `mov r32, r32` (`56`), dropping `(4 m 0xffffffff)` when `m` dies.
// local
func xaBeX64ExtTryZext32(ins any, r1 any, ltM any) any {
	m := alHead(alTail(ins))
	if ((m == 4) || (m == 5) || (!(alEqual(nth(2, ins), 4294967295))) || (r1 == nil)) {
		return nil
	} else {
		i1 := alHead(r1)
		r2 := alTail(r1)
		if ((alHead(i1) == 1) &&
			(!(alHead(alTail(i1)) == m)) &&
			(!(nth(2, i1) == m)) &&
			(!(alHead(alTail(i1)) == 4)) &&
			(!(alHead(alTail(i1)) == 5)) &&
			pairp(r2) &&
			(alHead(alHead(r2)) == 26) &&
			(alHead(alTail(alHead(r2))) == alHead(alTail(i1))) &&
			(nth(2, alHead(r2)) == m) &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(r2), 16))) {
			d := alHead(alTail(i1))
			s := nth(2, i1)
			tail := alTail(r2)
			p2 := xaBeX64ExtScanZext32Second(m, tail, ltM, 4, nil)
			if (!(p2 == nil)) {
				return alCons(xaAppendFast(alHead(p2), []any{[]any{56, d, s}}), alTail(p2))
			} else if alTruthy(xaBeX64PpOverwritesSoonP(m, tail, ltM, 12)) {
				return alCons([]any{[]any{56, d, s}}, tail)
			} else {
				return nil
			}
		} else if ((alHead(i1) == 26) &&
			(alHead(alTail(i1)) == m) &&
			(!(nth(2, i1) == m)) &&
			alTruthy(xaBeX64PpFlagsDeadP(r2, 16))) {
			return alCons([]any{[]any{56, m, nth(2, i1)}}, r2)
		} else {
			return nil
		}
	}
}

// Scan up to `fuel` `m`-free instructions for `(26 m s2)` (flags dead afterward) to replace with `(56 m s2)`.
// local
func xaBeX64ExtScanZext32Second(m any, xs any, ltM any, fuel int64, acc any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		if ((op == 26) &&
			(alHead(alTail(ins)) == m) &&
			(!(nth(2, ins) == m)) &&
			alTruthy(xaBeX64PpFlagsDeadP(rest, 16))) {
			return alCons(alCons([]any{56, m, nth(2, ins)}, acc), rest)
		} else if (((op == 35) || (op == 34) || (op == 36) || (op == 11) || (op == 12)) &&
			(!(alHead(alTail(ins)) == m))) {
			return xaBeX64ExtScanZext32Second(m, rest, ltM, alWrap((fuel - 1)), alCons(ins, acc))
		} else if (((op == 23) || (op == 24) || (op == 25) || (op == 27) || (op == 1)) &&
			(!(alHead(alTail(ins)) == m)) &&
			(!(nth(2, ins) == m))) {
			return xaBeX64ExtScanZext32Second(m, rest, ltM, alWrap((fuel - 1)), alCons(ins, acc))
		} else {
			return nil
		}
	}
}

// Fold `(4 m 0xffffffff)` + `and` into `(56 d s)` and drop local duplicate `(22 a b) (5/6 cc trap)` bounds checks.
// local
func xaBeX64ExtZextDupLoop(xs any, ltM any, pA any, pB any, pCc any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 4) && (!(xaBeX64ExtTryZext32(ins, r1, ltM) == nil))) {
			m := xaBeX64ExtTryZext32(ins, r1, ltM)
			return xaBeX64ExtZextDupLoop(alTail(m), ltM, -1, -1, "", append(alHead(m), acc))
		} else if ((op == 22) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 5) || (alHead(alHead(r1)) == 6)) &&
			alTruthy(xaBeX64SpTrapLblP(nth(2, alHead(r1)), ltM))) {
			a := alHead(alTail(ins))
			b := nth(2, ins)
			cc := alHead(alTail(alHead(r1)))
			if ((a == pA) && (b == pB) && alEqual(cc, pCc) && alTruthy(xaBeX64PpFlagsDeadP(alTail(r1), 16))) {
				return xaBeX64ExtZextDupLoop(alTail(r1), ltM, pA, pB, pCc, acc)
			} else {
				return xaBeX64ExtZextDupLoop(alTail(r1), ltM, a, b, cc, alCons(alHead(r1), alCons(ins, acc)))
			}
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 21) ||
			(op == 59) ||
			(op == 60)) {
			return xaBeX64ExtZextDupLoop(r1, ltM, -1, -1, "", alCons(ins, acc))
		} else {
			dm := xaBeX64ExtDefMask(ins)
			keep := ((pA >= 0) && ((dm & alWrap(alShl(1, pA))) == 0) && ((dm & alWrap(alShl(1, pB))) == 0))
			return xaBeX64ExtZextDupLoop(
				r1,
				ltM,
				func() any { if alTruthy(keep) { return pA }; return -1 }(),
				func() any { if alTruthy(keep) { return pB }; return -1 }(),
				func() any { if alTruthy(keep) { return pCc }; return "" }(),
				alCons(ins, acc),
			)
		}
	}
}

// Extended post-liveness micro-peepholes for `single-ret-p` functions (u16-join/pair, lea+mem, bs16, zext32, dup-cmp).
// Fails closed if the function contains any indirect register jump (`op 60`).
func xaBeX64PpExtPass(ir any) any {
	if ((ir == nil) || alTruthy(xaBeX64ExtHasIndirectP(ir))) {
		return ir
	} else {
		lt1 := xaBeX64PpLblTails(ir, map[any]any{})
		lrc1 := xaBeX64ExtLblRefs(ir, map[any]any{})
		ir1 := xaBeX64ExtU16LeaLoop(ir, lt1, lrc1, nil)
		lt2 := xaBeX64PpLblTails(ir1, map[any]any{})
		ir2 := xaBeX64ExtU16PairLoop(ir1, lt2, nil)
		lt3 := xaBeX64PpLblTails(ir2, map[any]any{})
		lrc3 := xaBeX64ExtLblRefs(ir2, map[any]any{})
		ir3 := xaBeX64ExtBs16Loop(ir2, lt3, lrc3, 0, 0, 0, nil)
		lt4 := xaBeX64PpLblTails(ir3, map[any]any{})
		return xaBeX64ExtZextDupLoop(ir3, lt4, -1, -1, "", nil)
	}
}

// Mark every `[rbp+off]` slot touched by non-64-bit, address-taking, or overlapping accesses as ineligible.
// Fails closed (`nil`) if any body op writes `rbp`/`rsp` or reads/escapes `rbp` (5) or `rsp` (4) outside epilogue.
// local
func xaBeX64SpScanRbp(xs any, badM any, offsM any) any {
	if (xs == nil) {
		return alCons(badM, offsM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 2) && (nth(2, ins) == 5)) {
			if ((alHead(alTail(ins)) == 5) || (alHead(alTail(ins)) == 4)) {
				return nil
			} else {
				off := nth(3, ins)
				return xaBeX64SpScanRbp(
					alTail(xs),
					func() any { if ((off >= -8) || (!((off & 7) == 0))) { return alPut(badM, off, true) }; return badM }(),
					alPut(offsM, off, alWrap((func() any { if alHas(offsM, off) { return alGet(offsM, off) }; return 0 }() + 1))),
				)
			}
		} else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
			if ((op == 3) && ((nth(3, ins) == 5) || (nth(3, ins) == 4))) {
				return nil
			} else {
				off := nth(2, ins)
				return xaBeX64SpScanRbp(
					alTail(xs),
					func() any { if ((off >= -8) || (!((off & 7) == 0))) { return alPut(badM, off, true) }; return badM }(),
					alPut(offsM, off, alWrap((func() any { if alHas(offsM, off) { return alGet(offsM, off) }; return 0 }() + 1))),
				)
			}
		} else if (alEqual(ins, []any{18, 5}) ||
			alEqual(ins, []any{19, 5}) ||
			alEqual(ins, []any{1, 5, 4}) ||
			alEqual(ins, []any{1, 4, 5})) {
			return xaBeX64SpScanRbp(alTail(xs), badM, offsM)
		} else if (alTruthy(xaBeX64SpMentionsRegP(ins, 5)) || alTruthy(xaBeX64SpMentionsRegP(ins, 4))) {
			return nil
		} else {
			return xaBeX64SpScanRbp(alTail(xs), badM, offsM)
		}
	}
}

// True when `ins` uses GPR `r` in any explicit operand position (conservative `t` on unknown ops).
// local
func xaBeX64SpMentionsRegP(ins any, r any) any {
	op := alHead(ins)
	if ((op == 0) ||
		(op == 5) ||
		(op == 6) ||
		(op == 7) ||
		(op == 8) ||
		(op == 9) ||
		(op == 20) ||
		(op == 21) ||
		(op == 50) ||
		(op == 51) ||
		(op == 52) ||
		(op == 75) ||
		(op == 186) ||
		(op == 191)) {
		return nil
	} else if ((op == 1) ||
		(op == 2) ||
		(op == 14) ||
		(op == 22) ||
		(op == 23) ||
		(op == 24) ||
		(op == 25) ||
		(op == 26) ||
		(op == 27) ||
		(op == 28) ||
		(op == 29) ||
		(op == 30) ||
		(op == 37) ||
		(op == 38) ||
		(op == 56) ||
		(op == 69) ||
		(op == 77) ||
		(op == 78) ||
		(op == 135) ||
		(op == 139) ||
		(op == 143) ||
		(op == 245) ||
		(op == 261) ||
		(op == 163) ||
		(op == 189)) {
		return ((nth(1, ins) == r) || (nth(2, ins) == r))
	} else if ((op == 3) ||
		(op == 39) ||
		(op == 72) ||
		(op == 73) ||
		(op == 74) ||
		(op == 136) ||
		(op == 144)) {
		return ((nth(1, ins) == r) || (nth(3, ins) == r))
	} else if ((op == 4) ||
		(op == 10) ||
		(op == 11) ||
		(op == 12) ||
		(op == 13) ||
		(op == 15) ||
		(op == 16) ||
		(op == 18) ||
		(op == 19) ||
		(op == 31) ||
		(op == 32) ||
		(op == 33) ||
		(op == 34) ||
		(op == 35) ||
		(op == 36) ||
		(op == 57) ||
		(op == 58) ||
		(op == 61) ||
		(op == 62) ||
		(op == 63) ||
		(op == 64) ||
		(op == 65) ||
		(op == 66) ||
		(op == 238) ||
		(op == 67) ||
		(op == 70) ||
		(op == 137) ||
		(op == 138) ||
		(op == 207) ||
		(op == 141) ||
		(op == 142) ||
		(op == 183)) {
		return (nth(1, ins) == r)
	} else if ((op == 40) ||
		(op == 41) ||
		(op == 42) ||
		(op == 43) ||
		(op == 44) ||
		(op == 45) ||
		(op == 120) ||
		(op == 148) ||
		(op == 187) ||
		(op == 188) ||
		(op == 190) ||
		(op == 246) ||
		(op == 247) ||
		(op == 248)) {
		return ((nth(1, ins) == r) || (nth(2, ins) == r) || (nth(3, ins) == r))
	} else if ((op == 76) || (op == 145)) {
		return ((nth(2, ins) == r) || (nth(3, ins) == r))
	} else if ((op == 17) || (op == 140)) {
		return (nth(2, ins) == r)
	} else {
		return true
	}
}

// Index instructions into a vector and map each local label `(0 L)` to its vector index.
// local
func xaBeX64SpIndexIr(xs any, idx any, lblM any, acc any) any {
	if (xs == nil) {
		return alCons(alApply(vec, reverse(acc)), lblM)
	} else {
		ins := alHead(xs)
		lm1 := func() any { if (alHead(ins) == 0) { return alPut(lblM, nth(1, ins), idx) }; return lblM }()
		return xaBeX64SpIndexIr(alTail(xs), alWrap((idx + 1)), lm1, alCons(ins, acc))
	}
}

// Count definitions of each callee-saved GPR (`3, 12, 13, 14, 15`) across `v` (outside prologue/epilogue saves and direct calls).
// local
func xaBeX64SpCsDefs(v any, i any, n any, saveOffM any, cntM any, idxM any) any {
	if (i >= n) {
		return alCons(cntM, idxM)
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if ((op == 9) || ((op == 2) && (nth(2, ins) == 5) && alHas(saveOffM, nth(3, ins)))) {
			return xaBeX64SpCsDefs(v, alWrap((i + 1)), n, saveOffM, cntM, idxM)
		} else {
			dm := (xaBeX64ExtDefMask(ins) & 61448)
			if (dm == 0) {
				return xaBeX64SpCsDefs(v, alWrap((i + 1)), n, saveOffM, cntM, idxM)
			} else {
				c1 := xaBeX64SpAddCsBits(dm, cntM, []any{3, 12, 13, 14, 15})
				ix1 := xaBeX64SpSetCsIdx(dm, i, idxM, []any{3, 12, 13, 14, 15})
				return xaBeX64SpCsDefs(v, alWrap((i + 1)), n, saveOffM, c1, ix1)
			}
		}
	}
}

// Increment def counts for callee-saved regs set in bitmask `dm`.
// local
func xaBeX64SpAddCsBits(dm any, m any, rs any) any {
	if (rs == nil) {
		return m
	} else {
		r := alHead(rs)
		return xaBeX64SpAddCsBits(
			dm,
			func() any { if ((dm & alWrap(alShl(1, r))) == 0) { return m }; return alPut(m, r, alWrap((func() any { if alHas(m, r) { return alGet(m, r) }; return 0 }() + 1))) }(),
			alTail(rs),
		)
	}
}

// Record instruction index `i` for callee-saved regs set in bitmask `dm`.
// local
func xaBeX64SpSetCsIdx(dm any, i any, m any, rs any) any {
	if (rs == nil) {
		return m
	} else {
		r := alHead(rs)
		return xaBeX64SpSetCsIdx(
			dm,
			i,
			func() any { if ((dm & alWrap(alShl(1, r))) == 0) { return m }; return alPut(m, r, i) }(),
			alTail(rs),
		)
	}
}

// Exact 2-state `(idx . dirty)` BFS from `store-idx + 1` proving zero writes to callee-saved reg `xreg` occur on
// any CFG path from `store-idx` to any load `(2 _ 5 off)` (stopping at re-definition `store-idx`, `ret`, or traps).
// local
func xaBeX64SpXCleanP(v any, n any, lblM any, storeIdx any, off any, xreg any, work any, vis any) any {
	if (work == nil) {
		return true
	} else {
		st := alHead(work)
		i := alHead(st)
		dirty := alTail(st)
		key := (alWrap(alShl(i, 1)) | dirty)
		rest := alTail(work)
		if ((i < 0) || (i >= n) || (i == storeIdx) || alHas(vis, key)) {
			return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis)
		} else {
			vis1 := alPut(vis, key, true)
			ins := alVecRef(v, i)
			op := alHead(ins)
			if ((dirty == 1) && (op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
				return nil
			} else if ((op == 60) || (op == 59) || (op == 46) || (op == 47) || (op == 48) || (op == 49)) {
				return nil
			} else if (op == 21) {
				return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis1)
			} else if (((op == 7) || (op == 8)) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
				return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis1)
			} else if ((op == 9) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
				return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, rest, vis1)
			} else if ((op == 7) || (op == 8)) {
				tgt := func() any { if alHas(lblM, nth(1, ins)) { return alGet(lblM, nth(1, ins)) }; return -1 }()
				if (tgt < 0) {
					return nil
				} else {
					return xaBeX64SpXCleanP(v, n, lblM, storeIdx, off, xreg, alCons(alCons(tgt, dirty), rest), vis1)
				}
			} else if ((op == 5) || (op == 6)) {
				tgt := nth(2, ins)
				if alTruthy(xaBeX64NoreturnRtP(tgt)) {
					return xaBeX64SpXCleanP(
						v,
						n,
						lblM,
						storeIdx,
						off,
						xreg,
						alCons(alCons(alWrap((i + 1)), dirty), rest),
						vis1,
					)
				} else if alHas(lblM, tgt) {
					return xaBeX64SpXCleanP(
						v,
						n,
						lblM,
						storeIdx,
						off,
						xreg,
						alCons(alCons(alGet(lblM, tgt), dirty), alCons(alCons(alWrap((i + 1)), dirty), rest)),
						vis1,
					)
				} else {
					return nil
				}
			} else {
				writesX := ((!(op == 9)) && (!((xaBeX64ExtDefMask(ins) & alWrap(alShl(1, xreg))) == 0)))
				d1 := func() any { if alTruthy(writesX) { return 1 }; return dirty }()
				return xaBeX64SpXCleanP(
					v,
					n,
					lblM,
					storeIdx,
					off,
					xreg,
					alCons(alCons(alWrap((i + 1)), d1), rest),
					vis1,
				)
			}
		}
	}
}

// Inspect spill slot `off` in body vector `v`: returns `(list kind store-idx base-r x-r disp)` where `kind` is
// `'remat` (delete store, emit `lea disp(base-r, x-r, 1)`) or `'fold` (fold `base-r` into store), or nil.
// local
func xaBeX64SpCheckAddSlot(v any, n any, lblM any, ltM any, off any, csCnt any, csIdx any) any {
	st := xaBeX64SpScanSlotUses(v, 0, n, ltM, off, -1, 0, -1, 0)
	if ((st == nil) || (!(nth(1, st) == 1)) || (nth(3, st) <= 0) || (nth(2, st) < 0)) {
		return nil
	} else {
		sidx := nth(0, st)
		baseR := nth(2, st)
		if ((sidx <= 0) ||
			(!(func() any { if alHas(csCnt, baseR) { return alGet(csCnt, baseR) }; return 0 }() == 1)) ||
			(alGet(csIdx, baseR) >= sidx)) {
			return nil
		} else {
			sins := alVecRef(v, sidx)
			pins := alVecRef(v, alWrap((sidx - 1)))
			if (!((alHead(sins) == 3) &&
				(nth(1, sins) == 5) &&
				(nth(2, sins) == off) &&
				(alHead(pins) == 14) &&
				(alHead(alTail(pins)) == nth(3, sins)) &&
				(!(nth(2, pins) == 4)) &&
				(!(nth(2, pins) == 5)) &&
				(!(nth(2, pins) == baseR)) &&
				(!(alHead(alTail(pins)) == 4)) &&
				(!(alHead(alTail(pins)) == 5)) &&
				alTruthy(xaBeX64I32Fits(nth(3, pins))) &&
				alTruthy(xaBeX64PpOverwritesSoonP(nth(3, sins), xaBeX64SpVecTail(v, alWrap((sidx + 1)), n, nil), ltM, 32)))) {
				return nil
			} else {
				xr := nth(2, pins)
				disp := nth(3, pins)
				if (((xr == 3) || (xr == 12) || (xr == 13) || (xr == 14) || (xr == 15)) &&
					alTruthy(xaBeX64SpXCleanP(v, n, lblM, sidx, off, xr, []any{alCons(alWrap((sidx + 1)), 0)}, map[any]any{}))) {
					return []any{alSym("remat"), sidx, baseR, xr, disp}
				} else if ((nth(3, st) >= 2) &&
					alTruthy(xaBeX64SpXCleanP(
						v,
						n,
						lblM,
						sidx,
						off,
						baseR,
						[]any{alCons(alWrap((sidx + 1)), 0)},
						map[any]any{},
					))) {
					return []any{alSym("fold"), sidx, baseR, xr, disp}
				} else {
					return nil
				}
			}
		}
	}
}

// Build a short tail list of up to 40 instructions from `v` starting at `i` for dead-register/flag checks.
// local
func xaBeX64SpVecTail(v any, i any, n any, acc any) any {
	if ((i >= n) || (xaListLen(acc) >= 40)) {
		return reverse(acc)
	} else {
		return xaBeX64SpVecTail(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Scan all stores and loads of `[rbp+off]` in `v`, verifying every load is `(2 d 5 off) (23 d B)` with same `B`.
// local
func xaBeX64SpScanSlotUses(v any, i any, n any, ltM any, off any, sidx any, scnt any, baseR any, lcnt any) any {
	if (i >= n) {
		return []any{sidx, scnt, baseR, lcnt}
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
			return xaBeX64SpScanSlotUses(v, alWrap((i + 1)), n, ltM, off, i, alWrap((scnt + 1)), baseR, lcnt)
		} else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
			return nil
		} else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
			if (alWrap((i + 1)) >= n) {
				return nil
			} else {
				nxt := alVecRef(v, alWrap((i + 1)))
				d := alHead(alTail(ins))
				b := nth(2, nxt)
				if ((alHead(nxt) == 23) &&
					(alHead(alTail(nxt)) == d) &&
					(!(b == d)) &&
					((b == 3) || (b == 12) || (b == 13) || (b == 14) || (b == 15)) &&
					((baseR < 0) || (baseR == b)) &&
					alTruthy(xaBeX64PpFlagsDeadP(xaBeX64SpVecTail(v, alWrap((i + 2)), n, nil), 40))) {
					return xaBeX64SpScanSlotUses(v, alWrap((i + 2)), n, ltM, off, sidx, scnt, b, alWrap((lcnt + 1)))
				} else {
					return nil
				}
			}
		} else {
			return xaBeX64SpScanSlotUses(v, alWrap((i + 1)), n, ltM, off, sidx, scnt, baseR, lcnt)
		}
	}
}

// Collect eligible `'remat` / `'fold` plans across candidate spill offsets `ks` (`off -> plan`).
// local
func xaBeX64SpCollectAddPlans(ks any, badM any, csFloor any, v any, n any, lblM any, ltM any, csCnt any, csIdx any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		off := alHead(ks)
		if ((off >= csFloor) || alHas(badM, off)) {
			return xaBeX64SpCollectAddPlans(alTail(ks), badM, csFloor, v, n, lblM, ltM, csCnt, csIdx, acc)
		} else {
			pl := xaBeX64SpCheckAddSlot(v, n, lblM, ltM, off, csCnt, csIdx)
			return xaBeX64SpCollectAddPlans(
				alTail(ks),
				badM,
				csFloor,
				v,
				n,
				lblM,
				ltM,
				csCnt,
				csIdx,
				func() any { if (pl == nil) { return acc }; return alPut(acc, off, pl) }(),
			)
		}
	}
}

// Apply `'remat` and `'fold` plans (`off -> (list kind sidx base-r xr disp)`) to `v`, returning rewritten IR list.
// local
func xaBeX64SpApplyAddPlans(v any, i any, n any, plans any, sidxM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if alHas(sidxM, alWrap((i + 1))) {
			pl := alGet(sidxM, alWrap((i + 1)))
			kind := nth(0, pl)
			sins := alVecRef(v, alWrap((i + 1)))
			if alEq(kind, alSym("remat")) {
				return xaBeX64SpApplyAddPlans(v, alWrap((i + 2)), n, plans, sidxM, acc)
			} else {
				return xaBeX64SpApplyAddPlans(
					v,
					alWrap((i + 2)),
					n,
					plans,
					sidxM,
					alCons(sins, alCons([]any{148, alHead(alTail(ins)), nth(2, pl), nth(3, pl), 0, nth(4, pl)}, acc)),
				)
			}
		} else if ((op == 2) && (nth(2, ins) == 5) && alHas(plans, nth(3, ins))) {
			pl := alGet(plans, nth(3, ins))
			kind := nth(0, pl)
			d := alHead(alTail(ins))
			if alEq(kind, alSym("remat")) {
				return xaBeX64SpApplyAddPlans(
					v,
					alWrap((i + 2)),
					n,
					plans,
					sidxM,
					alCons([]any{148, d, nth(2, pl), nth(3, pl), 0, nth(4, pl)}, acc),
				)
			} else {
				return xaBeX64SpApplyAddPlans(v, alWrap((i + 2)), n, plans, sidxM, alCons(ins, acc))
			}
		} else {
			return xaBeX64SpApplyAddPlans(v, alWrap((i + 1)), n, plans, sidxM, alCons(ins, acc))
		}
	}
}

// Index `plans` by `sidx -> plan` for O(1) lookup at `(sidx - 1)`.
// local
func xaBeX64SpPlansBySidx(ks any, plans any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		pl := alGet(plans, alHead(ks))
		return xaBeX64SpPlansBySidx(alTail(ks), plans, alPut(acc, nth(1, pl), pl))
	}
}

// Rematerialize or base-fold single-def `[rbp+off]` spills whose every load immediately adds an entry-constant GPR.
// local
func xaBeX64RematAddSpills(ir any) any {
	sp := xaBeX64FcsSplitPro(ir, nil)
	if (sp == nil) {
		return ir
	} else {
		saves := nth(1, sp)
		sm := xaBeX64FcsSaveMaps(saves, map[any]any{}, map[any]any{})
		csFloor := xaBeX64SpMinOff(saves, -8)
		scan := xaBeX64SpScanRbp(nth(2, sp), map[any]any{}, map[any]any{})
		if (scan == nil) {
			return ir
		} else {
			ix := xaBeX64SpIndexIr(nth(2, sp), 0, map[any]any{}, nil)
			v := alHead(ix)
			lblM := alTail(ix)
			n := alLen(v)
			ltM := xaBeX64PpLblTails(nth(2, sp), map[any]any{})
			cd := xaBeX64SpCsDefs(v, 0, n, alTail(sm), map[any]any{}, map[any]any{})
			plans := xaBeX64SpCollectAddPlans(
				mapKeys(alTail(scan)),
				alHead(scan),
				csFloor,
				v,
				n,
				lblM,
				ltM,
				alHead(cd),
				alTail(cd),
				map[any]any{},
			)
			if (alLen(plans) == 0) {
				return ir
			} else {
				sidxM := xaBeX64SpPlansBySidx(mapKeys(plans), plans, map[any]any{})
				nb := xaBeX64SpApplyAddPlans(v, 0, n, plans, sidxM, nil)
				return xaRevPrepend(nth(0, sp), nb)
			}
		}
	}
}

// Minimum negative rbp offset among prologue `saves`, or `cur` when empty.
// local
func xaBeX64SpMinOff(saves any, cur any) any {
	if (saves == nil) {
		return cur
	} else {
		o := alHead(alHead(saves))
		return xaBeX64SpMinOff(alTail(saves), func() any { if (o < cur) { return o }; return cur }())
	}
}

// Extract `(hdr . sub-k)` from reversed prologue prefix `pro-rev`, or nil when not an NHR `sub rsp, K` prologue.
// local
func xaBeX64SpProNhrInfo(proRev any, hdr any, subK any) any {
	if (proRev == nil) {
		if (numberp(hdr) && ((hdr & -256) == 1515870720) && numberp(subK) && (subK >= 48)) {
			return alCons(hdr, subK)
		} else {
			return nil
		}
	} else {
		ins := alHead(proRev)
		op := alHead(ins)
		if (op == 20) {
			return xaBeX64SpProNhrInfo(alTail(proRev), nth(1, ins), subK)
		} else if ((op == 12) && (nth(1, ins) == 4) && numberp(nth(2, ins))) {
			return xaBeX64SpProNhrInfo(alTail(proRev), hdr, nth(2, ins))
		} else {
			return xaBeX64SpProNhrInfo(alTail(proRev), hdr, subK)
		}
	}
}

// Verify every `(21)` (`ret`) in framed body `xs` is directly preceded by `(1 4 5) (19 5)`, with zero indirect jumps
// (`op 60`) and zero external non-noreturn `op 7`/`8` tail-jumps.
// local
func xaBeX64SpAllFramedRetsP(xs any, lblM any, prev2 any, prev1 any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 60) {
			return nil
		} else if (((op == 7) || (op == 8)) &&
			(!(alHas(lblM, nth(1, ins)))) &&
			(!(alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))))) {
			return nil
		} else if ((op == 21) && (!(alEqual(prev2, []any{1, 4, 5}) && alEqual(prev1, []any{19, 5})))) {
			return nil
		} else {
			return xaBeX64SpAllFramedRetsP(alTail(xs), lblM, prev1, ins)
		}
	}
}

// BFS from index 0 proving zero load `(2 _ 5 off)` is reachable before a store `(3/142 5 off _)`.
// Fails closed on indirect control flow (`op 59`/`60`) or inline data (`46..49`).
// local
func xaBeX64SpDefBeforeUseP(v any, n any, lblM any, off any, work any, vis any) any {
	if (work == nil) {
		return true
	} else {
		i := alHead(work)
		rest := alTail(work)
		if ((i < 0) || (i >= n) || alHas(vis, i)) {
			return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis)
		} else {
			vis1 := alPut(vis, i, true)
			ins := alVecRef(v, i)
			op := alHead(ins)
			if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
				return nil
			} else if ((op == 60) || (op == 59) || (op == 46) || (op == 47) || (op == 48) || (op == 49)) {
				return nil
			} else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
				return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis1)
			} else if (op == 21) {
				return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis1)
			} else if (((op == 7) || (op == 8) || (op == 9)) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
				return xaBeX64SpDefBeforeUseP(v, n, lblM, off, rest, vis1)
			} else if ((op == 7) || (op == 8)) {
				tgt := func() any { if alHas(lblM, nth(1, ins)) { return alGet(lblM, nth(1, ins)) }; return -1 }()
				if (tgt < 0) {
					return nil
				} else {
					return xaBeX64SpDefBeforeUseP(v, n, lblM, off, alCons(tgt, rest), vis1)
				}
			} else if ((op == 5) || (op == 6)) {
				tgt := nth(2, ins)
				if alTruthy(xaBeX64NoreturnRtP(tgt)) {
					return xaBeX64SpDefBeforeUseP(v, n, lblM, off, alCons(alWrap((i + 1)), rest), vis1)
				} else if alHas(lblM, tgt) {
					return xaBeX64SpDefBeforeUseP(
						v,
						n,
						lblM,
						off,
						alCons(alGet(lblM, tgt), alCons(alWrap((i + 1)), rest)),
						vis1,
					)
				} else {
					return nil
				}
			} else {
				return xaBeX64SpDefBeforeUseP(v, n, lblM, off, alCons(alWrap((i + 1)), rest), vis1)
			}
		}
	}
}

// First unused 8-byte save slot in `(-16 -24 -32 -40 -48)` absent from `used-offs` and within `sub-k`.
// local
func xaBeX64SpFreeSaveSlot(cands any, usedOffs any, minOff any) any {
	if (cands == nil) {
		return nil
	} else if ((alHead(cands) >= minOff) && (!(alHas(usedOffs, alHead(cands))))) {
		return alHead(cands)
	} else {
		return xaBeX64SpFreeSaveSlot(alTail(cands), usedOffs, minOff)
	}
}

// Pick the highest-access clean spill slot `off < -48` with `>= 4` accesses and def-before-use proven.
// local
func xaBeX64SpPickHotSlot(ks any, badM any, offsM any, v any, n any, lblM any, bestOff any, bestCnt any) any {
	if (ks == nil) {
		return bestOff
	} else {
		off := alHead(ks)
		cnt := alGet(offsM, off)
		if ((off < -48) &&
			(!(alHas(badM, off))) &&
			(cnt >= 4) &&
			(cnt > bestCnt) &&
			alTruthy(xaBeX64SpDefBeforeUseP(v, n, lblM, off, []any{0}, map[any]any{}))) {
			return xaBeX64SpPickHotSlot(alTail(ks), badM, offsM, v, n, lblM, off, cnt)
		} else {
			return xaBeX64SpPickHotSlot(alTail(ks), badM, offsM, v, n, lblM, bestOff, bestCnt)
		}
	}
}

// Rewrite body replacing `[rbp+off]` accesses with free callee-saved GPR `reg` and inserting `(2 reg 5 save-off)`
// before every `(1 4 5) (19 5) (21)` epilogue.
// local
func xaBeX64SpRewriteBody(xs any, off any, reg any, saveOff any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alEqual(ins, []any{1, 4, 5}) &&
			pairp(alTail(xs)) &&
			alEqual(alHead(alTail(xs)), []any{19, 5}) &&
			pairp(alTail(alTail(xs))) &&
			alEqual(alHead(alTail(alTail(xs))), []any{21})) {
			return xaBeX64SpRewriteBody(
				alTail(alTail(alTail(xs))),
				off,
				reg,
				saveOff,
				alCons([]any{21}, alCons([]any{19, 5}, alCons([]any{1, 4, 5}, alCons([]any{2, reg, 5, saveOff}, acc)))),
			)
		} else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
			d := alHead(alTail(ins))
			return xaBeX64SpRewriteBody(
				alTail(xs),
				off,
				reg,
				saveOff,
				func() any { if (d == reg) { return acc }; return alCons([]any{1, d, reg}, acc) }(),
			)
		} else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
			s := nth(3, ins)
			return xaBeX64SpRewriteBody(
				alTail(xs),
				off,
				reg,
				saveOff,
				func() any { if (s == reg) { return acc }; return alCons([]any{1, reg, s}, acc) }(),
			)
		} else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
			k := nth(3, ins)
			return xaBeX64SpRewriteBody(
				alTail(xs),
				off,
				reg,
				saveOff,
				alCons(func() any { if (alEqual(k, 0) && alTruthy(xaBeX64PpFlagsDeadP(alTail(xs), 16))) { return []any{163, reg, reg} }; return []any{4, reg, k} }(), acc),
			)
		} else {
			return xaBeX64SpRewriteBody(alTail(xs), off, reg, saveOff, alCons(ins, acc))
		}
	}
}

// Patch reversed prologue prefix updating `(20 hdr)` to `new-hdr` and appending `(3 5 save-off reg)`.
// local
func xaBeX64SpPatchPro(proRev any, newHdr any, saveOff any, reg any, acc any) any {
	if (proRev == nil) {
		return alCons([]any{3, 5, saveOff, reg}, reverse(acc))
	} else {
		ins := alHead(proRev)
		return xaBeX64SpPatchPro(
			alTail(proRev),
			newHdr,
			saveOff,
			reg,
			alCons(func() any { if (alHead(ins) == 20) { return []any{20, newHdr} }; return ins }(), acc),
		)
	}
}

// Map GPR id in `{3, 12, 13, 14, 15}` to its NHR name string.
// local
func xaBeX64SpCsName(r any) any {
	if (r == 3) {
		return "rbx"
	} else if (r == 12) {
		return "r12"
	} else if (r == 13) {
		return "r13"
	} else if (r == 14) {
		return "r14"
	} else if (r == 15) {
		return "r15"
	} else {
		return nil
	}
}

// Convert prologue `(off . r)` saves plus `(save-off . reg)` to `(reg-name . off)` pairs for `xa-be-x64-nhr-hdr-tag`.
// local
func xaBeX64SpSavesToNamed(saves any, acc any) any {
	if (saves == nil) {
		return acc
	} else {
		sv := alHead(saves)
		return xaBeX64SpSavesToNamed(
			alTail(saves),
			alCons(alCons(xaBeX64SpCsName(alTail(sv)), alHead(sv)), acc),
		)
	}
}

// Cleanup immediate register copies introduced by spill promotion into `reg` (e.g. `mov reg, r11; mov [b+d], r11`).
// local
func xaBeX64SpCleanupReg(xs any, reg any, ltM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 2) &&
			(!(alHead(alTail(ins)) == reg)) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{1, reg, alHead(alTail(ins))}) &&
			alTruthy(xaBeX64PpOverwritesSoonP(alHead(alTail(ins)), alTail(r1), ltM, 12))) {
			return xaBeX64SpCleanupReg(alTail(r1), reg, ltM, alCons([]any{2, reg, nth(2, ins), nth(3, ins)}, acc))
		} else if (alEqual(ins, []any{1, 11, reg}) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 3) &&
			(nth(3, alHead(r1)) == 11) &&
			(!(nth(1, alHead(r1)) == 11)) &&
			alTruthy(xaBeX64PpOverwritesSoonP(11, alTail(r1), ltM, 12))) {
			return xaBeX64SpCleanupReg(
				alTail(r1),
				reg,
				ltM,
				alCons([]any{3, nth(1, alHead(r1)), nth(2, alHead(r1)), reg}, acc),
			)
		} else if ((op == 1) &&
			(nth(2, ins) == reg) &&
			(!(alHead(alTail(ins)) == reg)) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 23) || (alHead(alHead(r1)) == 11)) &&
			(alHead(alTail(alHead(r1))) == alHead(alTail(ins))) &&
			((alHead(alHead(r1)) == 11) || (!(nth(2, alHead(r1)) == alHead(alTail(ins))))) &&
			pairp(alTail(r1)) &&
			alEqual(alHead(alTail(r1)), []any{1, reg, alHead(alTail(ins))}) &&
			alTruthy(xaBeX64PpOverwritesSoonP(alHead(alTail(ins)), alTail(alTail(r1)), ltM, 12))) {
			return xaBeX64SpCleanupReg(
				alTail(alTail(r1)),
				reg,
				ltM,
				alCons([]any{alHead(alHead(r1)), reg, nth(2, alHead(r1))}, acc),
			)
		} else {
			return xaBeX64SpCleanupReg(r1, reg, ltM, alCons(ins, acc))
		}
	}
}

// Find the first completely unused callee-saved GPR in `cands` absent from `used-mask`.
// local
func xaBeX64SpFindFreeCs(cands any, usedMask any) any {
	if (cands == nil) {
		return nil
	} else if ((usedMask & alWrap(alShl(1, alHead(cands)))) == 0) {
		return alHead(cands)
	} else {
		return xaBeX64SpFindFreeCs(alTail(cands), usedMask)
	}
}

// Collect bitmask of callee-saved GPRs referenced in framed body `xs` (ignoring frame-pointer push/pop/mov).
// local
func xaBeX64SpUsedCsMask(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		if (alEqual(ins, []any{18, 5}) ||
			alEqual(ins, []any{19, 5}) ||
			alEqual(ins, []any{1, 5, 4}) ||
			alEqual(ins, []any{1, 4, 5}) ||
			(alHead(ins) == 20)) {
			return xaBeX64SpUsedCsMask(alTail(xs), acc)
		} else {
			return xaBeX64SpUsedCsMask(alTail(xs), (acc | xaBeX64CrfInsCsMask(ins)))
		}
	}
}

// Collect bitmask of callee-saved GPRs already saved in prologue `saves` (`(off . reg)` pairs).
// local
func xaBeX64SpSavesMask(saves any, acc any) any {
	if (saves == nil) {
		return acc
	} else {
		return xaBeX64SpSavesMask(alTail(saves), (acc | alWrap(alShl(1, alTail(alHead(saves))))))
	}
}

// Promote the hottest clean def-before-use `[rbp+off]` spill slot into a completely unused NHR callee-saved GPR.
// local
func xaBeX64PromoteOneSpill(ir any) any {
	sp := xaBeX64FcsSplitPro(ir, nil)
	if (sp == nil) {
		return ir
	} else {
		proRev := nth(0, sp)
		saves := nth(1, sp)
		body := nth(2, sp)
		nhrInfo := xaBeX64SpProNhrInfo(proRev, nil, nil)
		ix := xaBeX64SpIndexIr(body, 0, map[any]any{}, nil)
		if ((nhrInfo == nil) || (!(alTruthy(xaBeX64SpAllFramedRetsP(body, alTail(ix), nil, nil))))) {
			return ir
		} else {
			usedCs := xaBeX64SpUsedCsMask(body, xaBeX64SpSavesMask(saves, 0))
			freeR := xaBeX64SpFindFreeCs([]any{13, 12, 3, 14, 15}, usedCs)
			if (freeR == nil) {
				return ir
			} else {
				scan := xaBeX64SpScanRbp(body, map[any]any{}, map[any]any{})
				if (scan == nil) {
					return ir
				} else {
					sm := xaBeX64FcsSaveMaps(saves, map[any]any{}, map[any]any{})
					usedOffs := xaBeX64SpMergeKeys(mapKeys(alTail(scan)), alTail(sm))
					saveOff := xaBeX64SpFreeSaveSlot([]any{-16, -24, -32, -40, -48}, usedOffs, alWrap((-8 - alTail(nhrInfo))))
					if (saveOff == nil) {
						return ir
					} else {
						hotOff := xaBeX64SpPickHotSlot(
							mapKeys(alTail(scan)),
							alHead(scan),
							alTail(scan),
							alHead(ix),
							alLen(alHead(ix)),
							alTail(ix),
							nil,
							0,
						)
						if (hotOff == nil) {
							return ir
						} else {
							nsaves := alCons(alCons(saveOff, freeR), saves)
							newHdr := xaBeX64NhrHdrTag(xaBeX64SpSavesToNamed(nsaves, nil))
							nproRev := xaBeX64SpPatchPro(proRev, newHdr, saveOff, freeR, nil)
							nb0 := xaBeX64SpRewriteBody(body, hotOff, freeR, saveOff, nil)
							nb1 := xaBeX64SpCleanupReg(nb0, freeR, xaBeX64PpLblTails(nb0, map[any]any{}), nil)
							return xaRevPrepend(nproRev, nb1)
						}
					}
				}
			}
		}
	}
}

// Insert every key of list `ks` into map `m` with value `t`.
// local
func xaBeX64SpMergeKeys(ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaBeX64SpMergeKeys(alTail(ks), alPut(m, alHead(ks), true))
	}
}

// Maximum numeric local label in `xs` (used to mint guaranteed-fresh local labels without `cmod`).
// local
func xaBeX64SpMaxLbl(xs any, cur any) any {
	if (xs == nil) {
		return cur
	} else {
		ins := alHead(xs)
		return xaBeX64SpMaxLbl(
			alTail(xs),
			func() any { if ((alHead(ins) == 0) && numberp(nth(1, ins)) && (nth(1, ins) > cur)) { return nth(1, ins) }; return cur }(),
		)
	}
}

// True when `xs` starts with a straight-line noreturn trap jump/call `(5/6 "ne" L_trap)` where `L_trap` jumps
// directly to a noreturn runtime trap (`rt_prim_oob`, etc.).
// local
func xaBeX64SpTrapLblP(lbl any, ltM any) any {
	if alTruthy(xaBeX64NoreturnRtP(lbl)) {
		return true
	} else if (!(alHas(ltM, lbl))) {
		return nil
	} else {
		tail := alGet(ltM, lbl)
		return alAnd(
			pairp(tail),
			func() any {
				return alAnd(
					((alHead(alHead(tail)) == 7) || (alHead(alHead(tail)) == 9)),
					func() any {
						return xaBeX64NoreturnRtP(nth(1, alHead(tail)))
					},
				)
			},
		)
	}
}

// Bitmask of callee-saved GPRs in `rs` whose total non-epilogue def count in `cs-cnt` is exactly 1.
// local
func xaBeX64SpSingleCsMask(csCnt any, rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		r := alHead(rs)
		return xaBeX64SpSingleCsMask(
			csCnt,
			alTail(rs),
			func() any { if (alHas(csCnt, r) && (alGet(csCnt, r) == 1)) { return (acc | alWrap(alShl(1, r))) }; return acc }(),
		)
	}
}

// Collect `(cs . mask)` alignment checks `(13 r K) (5/6 "ne" L_trap)` proven in the straight-line entry block
// ONLY after `cs`'s unique def (`single-m`) has already executed (`seen-def`), or via an unmodified `src -> cs` copy.
// local
func xaBeX64SpEntryTests(xs any, ltM any, singleM any, seenDef any, srcOfCs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 0) {
			return acc
		} else if ((op == 1) &&
			(!(alHead(alTail(ins)) == nth(2, ins))) &&
			(!((singleM & alWrap(alShl(1, alHead(alTail(ins))))) == 0))) {
			cs := alHead(alTail(ins))
			src := nth(2, ins)
			cb := alWrap(alShl(1, cs))
			sm1 := alPut(xaBeX64SpDropSrcMap(mapKeys(srcOfCs), cb, srcOfCs), src, cs)
			return xaBeX64SpEntryTests(r1, ltM, singleM, (seenDef | cb), sm1, acc)
		} else if ((op == 13) &&
			numberp(nth(2, ins)) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 5) || (alHead(alHead(r1)) == 6)) &&
			alEqual(alHead(alTail(alHead(r1))), "ne") &&
			alTruthy(xaBeX64SpTrapLblP(nth(2, alHead(r1)), ltM))) {
			r := alHead(alTail(ins))
			k := nth(2, ins)
			cs := func() any {
				if (!((seenDef & alWrap(alShl(1, r))) == 0)) {
					return r
				} else if alHas(srcOfCs, r) {
					return alGet(srcOfCs, r)
				} else {
					return -1
				}
			}()
			return xaBeX64SpEntryTests(
				alTail(r1),
				ltM,
				singleM,
				seenDef,
				srcOfCs,
				func() any { if (cs >= 0) { return alPut(acc, cs, (func() any { if alHas(acc, cs) { return alGet(acc, cs) }; return 0 }() | k)) }; return acc }(),
			)
		} else if ((op == 7) || (op == 8) || (op == 9) || (op == 21) || (op == 59) || (op == 60)) {
			return acc
		} else if (((op == 5) || (op == 6)) && (!(alTruthy(xaBeX64SpTrapLblP(nth(2, ins), ltM))))) {
			return acc
		} else {
			dm := xaBeX64ExtDefMask(ins)
			return xaBeX64SpEntryTests(
				r1,
				ltM,
				singleM,
				(seenDef | (dm & singleM)),
				xaBeX64SpDropSrcMap(mapKeys(srcOfCs), dm, srcOfCs),
				acc,
			)
		}
	}
}

// Drop any `src -> cs` entry in `m` whose `src` register is overwritten by `dm`.
// local
func xaBeX64SpDropSrcMap(ks any, dm any, m any) any {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		return xaBeX64SpDropSrcMap(
			alTail(ks),
			dm,
			func() any { if ((dm & alWrap(alShl(1, k))) == 0) { return m }; return alDel(m, k) }(),
		)
	}
}

// Drop dominated redundant `(13 cs K) (5/6 "ne" L_trap)` alignment checks after entry when `(proven & K) == K`.
// local
func xaBeX64SpDropDomTests(xs any, ltM any, proven any, seenLbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 0) {
			return xaBeX64SpDropDomTests(r1, ltM, proven, true, alCons(ins, acc))
		} else if (alTruthy(seenLbl) &&
			(op == 13) &&
			alHas(proven, alHead(alTail(ins))) &&
			numberp(nth(2, ins)) &&
			((alGet(proven, alHead(alTail(ins))) & nth(2, ins)) == nth(2, ins)) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 5) || (alHead(alHead(r1)) == 6)) &&
			alEqual(alHead(alTail(alHead(r1))), "ne") &&
			alTruthy(xaBeX64SpTrapLblP(nth(2, alHead(r1)), ltM)) &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(r1), 16))) {
			return xaBeX64SpDropDomTests(alTail(r1), ltM, proven, seenLbl, acc)
		} else {
			return xaBeX64SpDropDomTests(r1, ltM, proven, seenLbl, alCons(ins, acc))
		}
	}
}

// Eliminate redundant post-entry `(test cs, K; jne trap)` checks already proved in the straight-line entry block.
// local
func xaBeX64DropEntryDomTests(ir any) any {
	sp := xaBeX64FcsSplitPro(ir, nil)
	if (sp == nil) {
		return ir
	} else {
		body := nth(2, sp)
		sm := xaBeX64FcsSaveMaps(nth(1, sp), map[any]any{}, map[any]any{})
		ix := xaBeX64SpIndexIr(body, 0, map[any]any{}, nil)
		cd := xaBeX64SpCsDefs(alHead(ix), 0, alLen(alHead(ix)), alTail(sm), map[any]any{}, map[any]any{})
		singleM := xaBeX64SpSingleCsMask(alHead(cd), []any{3, 12, 13, 14, 15}, 0)
		ltM := xaBeX64PpLblTails(body, map[any]any{})
		proven := xaBeX64SpEntryTests(body, ltM, singleM, 0, map[any]any{}, map[any]any{})
		if (alLen(proven) == 0) {
			return ir
		} else {
			return xaRevPrepend(nth(0, sp), xaBeX64SpDropDomTests(body, ltM, proven, nil, nil))
		}
	}
}

// True when `(0 lbl)` appears somewhere ahead in `xs` (ensures forward-only diamond threading).
// local
func xaBeX64SpLblAheadP(lbl any, xs any) any {
	if (xs == nil) {
		return nil
	} else if ((alHead(alHead(xs)) == 0) && alEqual(nth(1, alHead(xs)), lbl)) {
		return true
	} else {
		return xaBeX64SpLblAheadP(lbl, alTail(xs))
	}
}

// Thread a fast-path diamond branch past `L_join`'s identical re-test to a fresh label when `d2`, `tmp`, and flags die.
// local
func xaBeX64SpThreadDiamond(xs any, ltM any, nextLbl any, insM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 0) && alHas(insM, nth(1, ins))) {
			nlbl := alGet(insM, nth(1, ins))
			i1 := alHead(r1)
			i2 := alHead(alTail(r1))
			i3 := alHead(alTail(alTail(r1)))
			i4 := alHead(alTail(alTail(alTail(r1))))
			i5 := alHead(alTail(alTail(alTail(alTail(r1)))))
			i6 := alHead(alTail(alTail(alTail(alTail(alTail(r1))))))
			tail := alTail(alTail(alTail(alTail(alTail(alTail(r1))))))
			return xaBeX64SpThreadDiamond(
				tail,
				ltM,
				nextLbl,
				alDel(insM, nth(1, ins)),
				alCons([]any{0, nlbl}, alCons(i6, alCons(i5, alCons(i4, alCons(i3, alCons(i2, alCons(i1, alCons(ins, acc)))))))),
			)
		} else if ((op == 1) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 24) &&
			(alHead(alTail(alHead(r1))) == alHead(alTail(ins))) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 31) &&
			(alHead(alTail(alHead(alTail(r1)))) == alHead(alTail(ins))) &&
			pairp(alTail(alTail(r1))) &&
			(alHead(alHead(alTail(alTail(r1)))) == 3) &&
			(nth(1, alHead(alTail(alTail(r1)))) == 5) &&
			(nth(3, alHead(alTail(alTail(r1)))) == nth(2, alHead(r1))) &&
			pairp(alTail(alTail(alTail(r1)))) &&
			(alHead(alHead(alTail(alTail(alTail(r1))))) == 10) &&
			(alHead(alTail(alHead(alTail(alTail(alTail(r1)))))) == alHead(alTail(ins))) &&
			pairp(alTail(alTail(alTail(alTail(r1))))) &&
			((alHead(alHead(alTail(alTail(alTail(alTail(r1)))))) == 5) ||
				(alHead(alHead(alTail(alTail(alTail(alTail(r1)))))) == 6)) &&
			alEqual(alHead(alTail(alHead(alTail(alTail(alTail(alTail(r1))))))), "l")) {
			a := nth(2, ins)
			b := nth(2, alHead(r1))
			m := nth(2, alHead(alTail(r1)))
			off := nth(2, alHead(alTail(alTail(r1))))
			k := nth(2, alHead(alTail(alTail(alTail(r1)))))
			jcc := alHead(alTail(alTail(alTail(alTail(r1)))))
			ljoin := nth(2, jcc)
			jt := func() any {
				if ((!(a == b)) &&
					(!(a == alHead(alTail(ins)))) &&
					(!(b == alHead(alTail(ins)))) &&
					(!(a == 5)) &&
					(!(b == 5)) &&
					(!(alHas(insM, ljoin))) &&
					alHas(ltM, ljoin) &&
					alTruthy(xaBeX64SpLblAheadP(ljoin, alTail(alTail(alTail(alTail(alTail(r1)))))))) {
					return alGet(ltM, ljoin)
				} else {
					return nil
				}
			}()
			if (pairp(jt) &&
				pairp(alTail(jt)) &&
				pairp(alTail(alTail(jt))) &&
				pairp(alTail(alTail(alTail(jt)))) &&
				pairp(alTail(alTail(alTail(alTail(jt))))) &&
				pairp(alTail(alTail(alTail(alTail(alTail(jt)))))) &&
				alTruthy(func() any {
					t1 := alHead(jt)
					t2 := alHead(alTail(jt))
					t3 := alHead(alTail(alTail(jt)))
					t4 := alHead(alTail(alTail(alTail(jt))))
					t5 := alHead(alTail(alTail(alTail(alTail(jt)))))
					t6 := alHead(alTail(alTail(alTail(alTail(alTail(jt))))))
					after := alTail(alTail(alTail(alTail(alTail(alTail(jt))))))
					return alAnd(
						(alHead(t1) == 1),
						func() any {
							return alAnd(
								(nth(2, t1) == a),
								func() any {
									return alAnd(
										(alHead(t2) == 2),
										func() any {
											return alAnd(
												(nth(2, t2) == 5),
												func() any {
													return alAnd(
														(nth(3, t2) == off),
														func() any {
															return alAnd(
																(!(alHead(alTail(t2)) == alHead(alTail(t1)))),
																func() any {
																	return alAnd(
																		(alHead(t3) == 24),
																		func() any {
																			return alAnd(
																				(alHead(alTail(t3)) == alHead(alTail(t1))),
																				func() any {
																					return alAnd(
																						(nth(2, t3) == alHead(alTail(t2))),
																						func() any {
																							return alAnd(
																								(alHead(t4) == 31),
																								func() any {
																									return alAnd(
																										(alHead(alTail(t4)) == alHead(alTail(t1))),
																										func() any {
																											return alAnd(
																												alEqual(nth(2, t4), m),
																												func() any {
																													return alAnd(
																														(alHead(t5) == 10),
																														func() any {
																															return alAnd(
																																(alHead(alTail(t5)) == alHead(alTail(t1))),
																																func() any {
																																	return alAnd(
																																		alEqual(nth(2, t5), k),
																																		func() any {
																																			return alAnd(
																																				((alHead(t6) == 5) || (alHead(t6) == 6)),
																																				func() any {
																																					return alAnd(
																																						alEqual(alHead(alTail(t6)), "ge"),
																																						func() any {
																																							return alAnd(
																																								xaBeX64PpOverwritesSoonP(alHead(alTail(t1)), after, ltM, 16),
																																								func() any {
																																									return alAnd(
																																										xaBeX64PpOverwritesSoonP(alHead(alTail(t2)), after, ltM, 16),
																																										func() any {
																																											return xaBeX64PpFlagsDeadP(after, 16)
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
				}())) {
				nlbl := nextLbl
				return xaBeX64SpThreadDiamond(
					alTail(alTail(alTail(alTail(alTail(r1))))),
					ltM,
					alWrap((nextLbl + 1)),
					alPut(insM, ljoin, nlbl),
					alCons([]any{5, "l", nlbl}, alCons(alHead(alTail(alTail(alTail(r1)))), alCons(alHead(alTail(alTail(r1))), alCons(alHead(alTail(r1)), alCons(alHead(r1), alCons(ins, acc)))))),
				)
			} else {
				return xaBeX64SpThreadDiamond(r1, ltM, nextLbl, insM, alCons(ins, acc))
			}
		} else {
			return xaBeX64SpThreadDiamond(r1, ltM, nextLbl, insM, alCons(ins, acc))
		}
	}
}

// Exact CFG BFS proving GPR `r` is never read before being overwritten or returned from index `start` in `v`.
// Fails closed on indirect control flow (`op 59`/`60`), inline data (`46..49`), and non-scratch regs at `ret`.
// local
func xaBeX64SpRegDeadBfs(v any, n any, lblM any, r any, saveOffM any, work any, vis any) any {
	if (work == nil) {
		return true
	} else {
		i := alHead(work)
		rest := alTail(work)
		if ((i < 0) || (i >= n) || alHas(vis, i)) {
			return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis)
		} else {
			vis1 := alPut(vis, i, true)
			ins := alVecRef(v, i)
			op := alHead(ins)
			if ((op == 60) || (op == 59) || (op == 46) || (op == 47) || (op == 48) || (op == 49)) {
				return nil
			} else if (op == 21) {
				if ((r == 10) || (r == 11)) {
					return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1)
				} else {
					return nil
				}
			} else if (((op == 7) || (op == 8) || (op == 9)) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
				return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1)
			} else if ((op == 7) || (op == 8)) {
				tgt := func() any { if alHas(lblM, nth(1, ins)) { return alGet(lblM, nth(1, ins)) }; return -1 }()
				if (tgt < 0) {
					return nil
				} else {
					return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, alCons(tgt, rest), vis1)
				}
			} else if ((op == 5) || (op == 6)) {
				tgt := nth(2, ins)
				if alTruthy(xaBeX64NoreturnRtP(tgt)) {
					return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, alCons(alWrap((i + 1)), rest), vis1)
				} else if alHas(lblM, tgt) {
					return xaBeX64SpRegDeadBfs(
						v,
						n,
						lblM,
						r,
						saveOffM,
						alCons(alGet(lblM, tgt), alCons(alWrap((i + 1)), rest)),
						vis1,
					)
				} else {
					return nil
				}
			} else if (op == 9) {
				if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
					return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, alCons(alWrap((i + 1)), rest), vis1)
				} else {
					return nil
				}
			} else if (((op == 1) ||
					(op == 2) ||
					(op == 14) ||
					(op == 38) ||
					(op == 135) ||
					(op == 143) ||
					(op == 245) ||
					(op == 261)) &&
				(alHead(alTail(ins)) == r) &&
				(!(nth(2, ins) == r))) {
				return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1)
			} else if (((op == 40) ||
					(op == 42) ||
					(op == 44) ||
					(op == 120) ||
					(op == 148) ||
					(op == 187) ||
					(op == 246) ||
					(op == 247)) &&
				(alHead(alTail(ins)) == r) &&
				(!(nth(2, ins) == r)) &&
				(!(nth(3, ins) == r))) {
				return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1)
			} else if ((op == 4) && (alHead(alTail(ins)) == r)) {
				return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1)
			} else if (((op == 27) || (op == 163)) && (alHead(alTail(ins)) == r) && (nth(2, ins) == r)) {
				return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, rest, vis1)
			} else if (alEqual(ins, []any{1, 4, 5}) || alEqual(ins, []any{19, 5})) {
				return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, alCons(alWrap((i + 1)), rest), vis1)
			} else if (!((xaBeX64CrfInsCsMask(ins) & alWrap(alShl(1, r))) == 0)) {
				return nil
			} else {
				return xaBeX64SpRegDeadBfs(v, n, lblM, r, saveOffM, alCons(alWrap((i + 1)), rest), vis1)
			}
		}
	}
}

// Fold dead-`X` LEA+store+add+LEA+store chains into `(136 r (D2-D1) c)`, plus local duplicate `[rbp+off]` reload and `add+lea` folding.
// Clause (b) requires non-nil `bad-m` (proving zero `rbp`/`rsp` escapes) and `off` absent from `bad-m`.
// local
func xaBeX64SpPostPolish(v any, i any, n any, lblM any, ltM any, badM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if ((op == 148) &&
			(nth(4, ins) == 0) &&
			(alWrap((i + 5)) < n) &&
			alTruthy(func() any {
				r := alHead(alTail(ins))
				b := nth(2, ins)
				x := nth(3, ins)
				d1 := nth(5, ins)
				st1 := alVecRef(v, alWrap((i + 1)))
				addi := alVecRef(v, alWrap((i + 2)))
				zro := alVecRef(v, alWrap((i + 3)))
				lea2 := alVecRef(v, alWrap((i + 4)))
				st2 := alVecRef(v, alWrap((i + 5)))
				return alAnd(
					(alHead(st1) == 142),
					func() any {
						return alAnd(
							(nth(1, st1) == r),
							func() any {
								return alAnd(
									alEqual(nth(2, st1), 0),
									func() any {
										return alAnd(
											(alHead(addi) == 11),
											func() any {
												return alAnd(
													(alHead(alTail(addi)) == x),
													func() any {
														return alAnd(
															(alHead(zro) == 163),
															func() any {
																return alAnd(
																	(alHead(alTail(zro)) == nth(2, zro)),
																	func() any {
																		return alAnd(
																			(!(alHead(alTail(zro)) == r)),
																			func() any {
																				return alAnd(
																					(alHead(lea2) == 148),
																					func() any {
																						return alAnd(
																							(alHead(alTail(lea2)) == r),
																							func() any {
																								return alAnd(
																									(nth(4, lea2) == 0),
																									func() any {
																										return alAnd(
																											alEqual(nth(5, lea2), 0),
																											func() any {
																												return alAnd(
																													(((nth(2, lea2) == x) && (nth(3, lea2) == b)) || ((nth(2, lea2) == b) && (nth(3, lea2) == x))),
																													func() any {
																														return alAnd(
																															(alHead(st2) == 136),
																															func() any {
																																return alAnd(
																																	(nth(1, st2) == r),
																																	func() any {
																																		return alAnd(
																																			alEqual(nth(2, st2), 0),
																																			func() any {
																																				return alAnd(
																																					(nth(3, st2) == alHead(alTail(zro))),
																																					func() any {
																																						return alAnd(
																																							(!(r == b)),
																																							func() any {
																																								return alAnd(
																																									(!(r == x)),
																																									func() any {
																																										return alAnd(
																																											((x == 3) || (x == 12) || (x == 13) || (x == 14) || (x == 15)),
																																											func() any {
																																												return alAnd(
																																													xaBeX64I32Fits((nth(2, addi) - d1)),
																																													func() any {
																																														return alAnd(
																																															xaBeX64SpRegDeadBfs(v, n, lblM, x, nil, []any{alWrap((i + 6))}, map[any]any{}),
																																															func() any {
																																																return func() any {
																																																	tl := xaBeX64SpVecTail(v, alWrap((i + 6)), n, nil)
																																																	return alAnd(
																																																		alOr(alEqual(nth(2, addi), d1), func() any { return xaBeX64PpOverwritesSoonP(r, tl, ltM, 32) }),
																																																		func() any {
																																																			return xaBeX64PpFlagsDeadP(tl, 16)
																																																		},
																																																	)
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
			}())) {
			r := alHead(alTail(ins))
			d1 := nth(5, ins)
			st1 := alVecRef(v, alWrap((i + 1)))
			d2 := nth(2, alVecRef(v, alWrap((i + 2))))
			zro := alVecRef(v, alWrap((i + 3)))
			return xaBeX64SpPostPolish(
				v,
				alWrap((i + 6)),
				n,
				lblM,
				ltM,
				badM,
				alCons([]any{136, r, (d2 - d1), alHead(alTail(zro))}, alCons(zro, alCons(st1, alCons(ins, acc)))),
			)
		} else if ((!(badM == nil)) &&
			(op == 2) &&
			(nth(2, ins) == 5) &&
			(alWrap((i + 5)) < n) &&
			alTruthy(func() any {
				d := alHead(alTail(ins))
				off := nth(3, ins)
				i1 := alVecRef(v, alWrap((i + 1)))
				i2 := alVecRef(v, alWrap((i + 2)))
				i3 := alVecRef(v, alWrap((i + 3)))
				i4 := alVecRef(v, alWrap((i + 4)))
				i5 := alVecRef(v, alWrap((i + 5)))
				return alAnd(
					(!(alHas(badM, off))),
					func() any {
						return alAnd(
							(!(d == 11)),
							func() any {
								return alAnd(
									(!(d == 4)),
									func() any {
										return alAnd(
											(!(d == 5)),
											func() any {
												return alAnd(
													(alHead(i1) == 31),
													func() any {
														return alAnd(
															(alHead(alTail(i1)) == d),
															func() any {
																return alAnd(
																	(alHead(i2) == 2),
																	func() any {
																		return alAnd(
																			(nth(2, i2) == 5),
																			func() any {
																				return alAnd(
																					(!(alHead(alTail(i2)) == d)),
																					func() any {
																						return alAnd(
																							(!(alHead(alTail(i2)) == 11)),
																							func() any {
																								return alAnd(
																									(alHead(i3) == 148),
																									func() any {
																										return alAnd(
																											(alHead(alTail(i3)) == 11),
																											func() any {
																												return alAnd(
																													(nth(3, i3) == d),
																													func() any {
																														return alAnd(
																															(!(nth(2, i3) == d)),
																															func() any {
																																return alAnd(
																																	(!(nth(2, i3) == 4)),
																																	func() any {
																																		return alAnd(
																																			(!(nth(2, i3) == 5)),
																																			func() any {
																																				return alAnd(
																																					(!(nth(2, i3) == 11)),
																																					func() any {
																																						return alAnd(
																																							(alHead(i4) == 144),
																																							func() any {
																																								return alAnd(
																																									(nth(1, i4) == 11),
																																									func() any {
																																										return alAnd(
																																											(nth(3, i4) == alHead(alTail(i2))),
																																											func() any {
																																												return alAnd(
																																													alEqual(i5, ins),
																																													func() any {
																																														return xaBeX64PpFlagsDeadP(xaBeX64SpVecTail(v, alWrap((i + 6)), n, nil), 16)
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
			}())) {
			d := alHead(alTail(ins))
			i1 := alVecRef(v, alWrap((i + 1)))
			i2 := alVecRef(v, alWrap((i + 2)))
			i3 := alVecRef(v, alWrap((i + 3)))
			i4 := alVecRef(v, alWrap((i + 4)))
			return xaBeX64SpPostPolish(
				v,
				alWrap((i + 6)),
				n,
				lblM,
				ltM,
				badM,
				alCons(i4, alCons([]any{148, 11, nth(2, i3), 11, nth(4, i3), nth(5, i3)}, alCons(i2, alCons([]any{31, 11, nth(2, i1)}, alCons([]any{1, 11, d}, alCons(ins, acc)))))),
			)
		} else if ((op == 11) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			(!(xaBeX64SpTryAddLeaFold(v, i, n, ltM) == nil))) {
			m := xaBeX64SpTryAddLeaFold(v, i, n, ltM)
			return xaBeX64SpPostPolish(v, alTail(m), n, lblM, ltM, badM, append(alHead(m), acc))
		} else {
			return xaBeX64SpPostPolish(v, alWrap((i + 1)), n, lblM, ltM, badM, alCons(ins, acc))
		}
	}
}

// Scan up to 5 `r`-free ops after `(11 r imm1)` for `(148 r b r 0 imm2)` (folding `imm1` into the `lea` disp).
// local
func xaBeX64SpTryAddLeaFold(v any, i any, n any, ltM any) any {
	ins := alVecRef(v, i)
	r := alHead(alTail(ins))
	imm1 := nth(2, ins)
	if (!(alTruthy(xaBeX64PpFlagsDeadP(xaBeX64SpVecTail(v, alWrap((i + 1)), n, nil), 16)))) {
		return nil
	} else {
		return xaBeX64SpScanAddLea(v, alWrap((i + 1)), n, r, imm1, ltM, 5, nil)
	}
}

// Helper walk for `xa-be-x64-sp-try-add-lea-fold`.
// local
func xaBeX64SpScanAddLea(v any, j any, n any, r any, imm1 any, ltM any, fuel int64, acc any) any {
	if ((j >= n) || (fuel <= 0)) {
		return nil
	} else {
		ins := alVecRef(v, j)
		op := alHead(ins)
		if ((op == 148) &&
			(alHead(alTail(ins)) == r) &&
			(nth(4, ins) == 0) &&
			(((nth(3, ins) == r) && (!(nth(2, ins) == r))) || ((nth(2, ins) == r) && (!(nth(3, ins) == r)))) &&
			alTruthy(func() any {
				b := func() any { if (nth(3, ins) == r) { return nth(2, ins) }; return nth(3, ins) }()
				d2 := (imm1 + nth(5, ins))
				return alAnd(xaBeX64I32Fits(d2), func() any { return (!((b == 5) && (d2 < 0))) })
			}())) {
			b := func() any { if (nth(3, ins) == r) { return nth(2, ins) }; return nth(3, ins) }()
			return alCons(alCons([]any{148, r, b, r, 0, (imm1 + nth(5, ins))}, acc), alWrap((j + 1)))
		} else if (((op == 4) || (op == 10) || (op == 11) || (op == 12)) && (!(alHead(alTail(ins)) == r))) {
			return xaBeX64SpScanAddLea(v, alWrap((j + 1)), n, r, imm1, ltM, alWrap((fuel - 1)), alCons(ins, acc))
		} else if ((op == 22) && (!(alHead(alTail(ins)) == r)) && (!(nth(2, ins) == r))) {
			return xaBeX64SpScanAddLea(v, alWrap((j + 1)), n, r, imm1, ltM, alWrap((fuel - 1)), alCons(ins, acc))
		} else if (((op == 5) || (op == 6)) && alTruthy(xaBeX64SpTrapLblP(nth(2, ins), ltM))) {
			return xaBeX64SpScanAddLea(v, alWrap((j + 1)), n, r, imm1, ltM, alWrap((fuel - 1)), alCons(ins, acc))
		} else {
			return nil
		}
	}
}

// Framed `no-tc`+`noguard` spill optimization: base-add remat/fold, free NHR cs promotion, redundant diamond threading,
// entry-dominated alignment-check elision, and post-polish (dead-cs lea-delta, dup-reload, add+lea).
// Fails closed if `ir` contains any indirect register jump (`op 60`).
func xaBeX64FramedRawOpt(ir any, allowP any) any {
	if ((ir == nil) || (!alTruthy(allowP)) || alTruthy(xaBeX64ExtHasIndirectP(ir))) {
		return ir
	} else {
		ir1 := xaBeX64RematAddSpills(ir)
		ir2 := xaBeX64PromoteOneSpill(ir1)
		ir3 := xaBeX64DropEntryDomTests(ir2)
		lt := xaBeX64PpLblTails(ir3, map[any]any{})
		mx := alWrap((xaBeX64SpMaxLbl(ir3, 100000) + 1))
		ir4 := xaBeX64SpThreadDiamond(ir3, lt, mx, map[any]any{}, nil)
		sp4 := xaBeX64FcsSplitPro(ir4, nil)
		sc4 := func() any { if (sp4 == nil) { return nil }; return xaBeX64SpScanRbp(nth(2, sp4), map[any]any{}, map[any]any{}) }()
		bad4 := func() any { if (sc4 == nil) { return nil }; return alHead(sc4) }()
		ix := xaBeX64SpIndexIr(ir4, 0, map[any]any{}, nil)
		lt4 := xaBeX64PpLblTails(ir4, map[any]any{})
		return xaBeX64SpPostPolish(alHead(ix), 0, alLen(alHead(ix)), alTail(ix), lt4, bad4, nil)
	}
}

// Fold `(23 d s)` (`add d, s`) into a directly following `[d+disp]` load or store as a scale-1 SIB op when `d` and flags die.
func xaBeX64LvFoldAddSib(d any, s any, o0 any, l0 any) any {
	if ((d == 4) || (d == 5) || (s == 4) || (s == 5) || (!((l0 & 65536) == 0))) {
		return nil
	} else {
		op0 := alHead(o0)
		dDead := ((l0 & alWrap(alShl(1, d))) == 0)
		if (((op0 == 11) || (op0 == 12)) &&
			(nth(1, o0) == d) &&
			alTruthy(func() any {
				dp := func() any { if (op0 == 11) { return nth(2, o0) }; return alWrap((0 - nth(2, o0))) }()
				return xaBeX64I32Fits(dp)
			}())) {
			return []any{
				148,
				d,
				d,
				s,
				0,
				func() any { if (op0 == 11) { return nth(2, o0) }; return alWrap((0 - nth(2, o0))) }(),
			}
		} else if ((op0 == 14) &&
			(nth(2, o0) == d) &&
			((nth(1, o0) == d) || alTruthy(dDead)) &&
			(!(nth(1, o0) == 4)) &&
			(!(nth(1, o0) == 5)) &&
			alTruthy(xaBeX64I32Fits(nth(3, o0)))) {
			return []any{148, nth(1, o0), d, s, 0, nth(3, o0)}
		} else if (((op0 == 2) || (op0 == 38)) &&
			(nth(2, o0) == d) &&
			((nth(1, o0) == d) || alTruthy(dDead)) &&
			alTruthy(xaBeX64I32Fits(nth(3, o0)))) {
			nop := func() any { if (op0 == 2) { return 187 }; return 40 }()
			dp := nth(3, o0)
			if (dp == 0) {
				return []any{nop, nth(1, o0), d, s}
			} else {
				return []any{nop, nth(1, o0), d, s, dp}
			}
		} else if (((op0 == 3) || (op0 == 39)) &&
			(nth(1, o0) == d) &&
			alTruthy(dDead) &&
			(!(nth(3, o0) == d)) &&
			alTruthy(xaBeX64I32Fits(nth(2, o0)))) {
			nop := func() any { if (op0 == 3) { return 188 }; return 41 }()
			dp := nth(2, o0)
			if (dp == 0) {
				return []any{nop, d, s, nth(3, o0)}
			} else {
				return []any{nop, d, s, nth(3, o0), dp}
			}
		} else {
			return nil
		}
	}
}

// Fold `(34 a k)` (k in 1..3) into following `(23 d b)`, `(148 d b i 0 disp)`, or (k=3) `(187/188)` scaled SIB op.
func xaBeX64LvFoldShlAdd(a any, k any, o0 any, l0 any) any {
	if ((!numberp(k)) || (k < 1) || (k > 3) || (a == 4) || (a == 5) || (!((l0 & 65536) == 0))) {
		return nil
	} else {
		op0 := alHead(o0)
		ad := ((l0 & alWrap(alShl(1, a))) == 0)
		if (op0 == 23) {
			d := nth(1, o0)
			b := nth(2, o0)
			if ((d == 4) || (d == 5) || (b == 4) || (b == 5) || (d == b)) {
				return nil
			} else if (d == a) {
				return []any{148, a, b, a, k, 0}
			} else if ((b == a) && alTruthy(ad)) {
				return []any{148, d, d, a, k, 0}
			} else {
				return nil
			}
		} else if ((op0 == 148) && (nth(4, o0) == 0) && ((nth(1, o0) == a) || alTruthy(ad))) {
			b := nth(2, o0)
			ix := nth(3, o0)
			other := func() any {
				if ((ix == a) && (!(b == a))) {
					return b
				} else if ((b == a) && (!(ix == a))) {
					return ix
				} else {
					return -1
				}
			}()
			if ((other < 0) || (other == 5)) {
				return nil
			} else {
				return []any{148, nth(1, o0), other, a, k, nth(5, o0)}
			}
		} else if ((k == 3) && (op0 == 187) && ((nth(1, o0) == a) || alTruthy(ad))) {
			b := nth(2, o0)
			ix := nth(3, o0)
			dp := xaIdxDisp(o0)
			other := func() any {
				if ((ix == a) && (!(b == a))) {
					return b
				} else if ((b == a) && (!(ix == a))) {
					return ix
				} else {
					return -1
				}
			}()
			if ((other < 0) || (other == 5)) {
				return nil
			} else if (dp == 0) {
				return []any{44, nth(1, o0), other, a}
			} else {
				return []any{44, nth(1, o0), other, a, dp}
			}
		} else if ((k == 3) && (op0 == 188) && alTruthy(ad) && (!(nth(3, o0) == a))) {
			b := nth(1, o0)
			ix := nth(2, o0)
			dp := xaIdxDisp(o0)
			other := func() any {
				if ((ix == a) && (!(b == a))) {
					return b
				} else if ((b == a) && (!(ix == a))) {
					return ix
				} else {
					return -1
				}
			}()
			if ((other < 0) || (other == 5)) {
				return nil
			} else if (dp == 0) {
				return []any{45, other, a, nth(3, o0)}
			} else {
				return []any{45, other, a, nth(3, o0), dp}
			}
		} else {
			return nil
		}
	}
}

// Fold `(148 d b idx sc disp1)` into a directly following displacement add/lea or matching-scale SIB load/store.
func xaBeX64LvFoldLeasib(ins any, o0 any, l0 any) any {
	d := nth(1, ins)
	b := nth(2, ins)
	ix := nth(3, ins)
	sc := nth(4, ins)
	dp1 := nth(5, ins)
	op0 := alHead(o0)
	dDead := ((l0 & alWrap(alShl(1, d))) == 0)
	if ((b == 5) || (ix == 4) || (ix == 5)) {
		return nil
	} else if (((op0 == 11) || (op0 == 12)) && (nth(1, o0) == d) && ((l0 & 65536) == 0)) {
		sum := (dp1 + func() any { if (op0 == 11) { return nth(2, o0) }; return alWrap((0 - nth(2, o0))) }())
		if alTruthy(xaBeX64I32Fits(sum)) {
			return []any{148, d, b, ix, sc, sum}
		} else {
			return nil
		}
	} else if ((op0 == 14) &&
		(nth(2, o0) == d) &&
		((nth(1, o0) == d) || alTruthy(dDead)) &&
		(!(nth(1, o0) == 4)) &&
		(!(nth(1, o0) == 5)) &&
		alTruthy(xaBeX64I32Fits((dp1 + nth(3, o0))))) {
		return []any{148, nth(1, o0), b, ix, sc, (dp1 + nth(3, o0))}
	} else if (((op0 == 2) || (op0 == 38) || (op0 == 135) || (op0 == 245) || (op0 == 261)) &&
		(nth(2, o0) == d) &&
		((nth(1, o0) == d) || alTruthy(dDead)) &&
		alTruthy(xaBeX64I32Fits((dp1 + nth(3, o0))))) {
		sum := (dp1 + nth(3, o0))
		nop := func() any {
			if ((op0 == 2) && (sc == 3)) {
				return 44
			} else if ((op0 == 2) && (sc == 0)) {
				return 187
			} else if ((op0 == 38) && (sc == 0)) {
				return 40
			} else if ((op0 == 245) && (sc == 0)) {
				return 246
			} else if ((op0 == 135) && (sc == 2)) {
				return 42
			} else if ((op0 == 135) && (sc == 0)) {
				return 247
			} else if ((op0 == 261) && (sc == 2)) {
				return 120
			} else {
				return 0
			}
		}()
		if (nop == 0) {
			return nil
		} else if (sum == 0) {
			return []any{nop, nth(1, o0), b, ix}
		} else {
			return []any{nop, nth(1, o0), b, ix, sum}
		}
	} else if (((op0 == 3) || (op0 == 39) || (op0 == 136)) &&
		(nth(1, o0) == d) &&
		alTruthy(dDead) &&
		(!(nth(3, o0) == d)) &&
		alTruthy(xaBeX64I32Fits((dp1 + nth(2, o0))))) {
		sum := (dp1 + nth(2, o0))
		nop := func() any {
			if ((op0 == 3) && (sc == 3)) {
				return 45
			} else if ((op0 == 3) && (sc == 0)) {
				return 188
			} else if ((op0 == 39) && (sc == 0)) {
				return 41
			} else if ((op0 == 136) && (sc == 2)) {
				return 43
			} else if ((op0 == 136) && (sc == 0)) {
				return 248
			} else {
				return 0
			}
		}()
		if (nop == 0) {
			return nil
		} else if (sum == 0) {
			return []any{nop, b, ix, nth(3, o0)}
		} else {
			return []any{nop, b, ix, nth(3, o0), sum}
		}
	} else {
		return nil
	}
}

// Match 1..2 consecutive integer `jcc` ops whose targets keep `r` dead for `shl`+`cmp` chain elision.
// local
func xaBeX64LvShlCmpJccs(r any, xs any, ls any, lblToBid any, liveInM any, jn any, acc any) any {
	if ((jn > 0) &&
		pairp(xs) &&
		alTruthy(func() any {
			x := alHead(xs)
			return alAnd(
				((alHead(x) == 5) || (alHead(x) == 6)),
				func() any {
					return alAnd(
						xaBeX64InvertibleCcP(nth(1, x)),
						func() any {
							return func() any {
								tin := xaBeX64LvTgtIn(nth(2, x), lblToBid, liveInM)
								return ((tin >= 0) && ((tin & alWrap(alShl(1, r))) == 0))
							}()
						},
					)
				},
			)
		}())) {
		return xaBeX64LvShlCmpJccs(
			r,
			alTail(xs),
			alTail(ls),
			lblToBid,
			liveInM,
			alWrap((jn - 1)),
			alCons(alHead(xs), acc),
		)
	} else {
		return []any{acc, xs, ls}
	}
}

// Match 1..8 `(10 r K_i)` + `jcc` comparisons right after zero-extended load + `shl r, k` (k in 1..3) with `r` dead at
// every exit, returning `(list rev-rewritten live-after tail-out tail-lives)` or nil.
func xaBeX64LvShlCmpChain(r any, k any, mask any, xs any, ls any, lblToBid any, liveInM any, n any, acc any) any {
	if ((n <= 0) || (xs == nil)) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		if ((alHead(x) == 10) &&
			(nth(1, x) == r) &&
			alTruthy(func() any {
				imm := nth(2, x)
				return (numberp(imm) && (imm >= 0) && ((imm & mask) == 0))
			}())) {
			ncmp := []any{10, r, alShr(nth(2, x), k)}
			if ((lx & alWrap(alShl(1, r))) == 0) {
				if ((alTail(xs) == nil) ||
					(!((alHead(alHead(alTail(xs))) == 5) || (alHead(alHead(alTail(xs))) == 6))) ||
					alTruthy(xaBeX64InvertibleCcP(nth(1, alHead(alTail(xs)))))) {
					return []any{alCons(ncmp, acc), lx, alTail(xs), alTail(ls)}
				} else {
					return nil
				}
			} else {
				jr := xaBeX64LvShlCmpJccs(r, alTail(xs), alTail(ls), lblToBid, liveInM, 2, alCons(ncmp, acc))
				if alEq(nth(1, jr), alTail(xs)) {
					return nil
				} else {
					return xaBeX64LvShlCmpChain(
						r,
						k,
						mask,
						nth(1, jr),
						nth(2, jr),
						lblToBid,
						liveInM,
						alWrap((n - 1)),
						nth(0, jr),
					)
				}
			}
		} else {
			return nil
		}
	}
}

// Return written-GPR bitmask for pure store-free/call-free GPR op inside a cold negative-index stub, or -1 if disallowed.
// local
func xaBeX64CcStubW(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 10, 22, 28, 263:
		return 0
	case 1, 4, 11, 12, 14, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 141, 148, 163:
		return alWrap(alShl(1, nth(1, ins)))
	case 140:
		return alWrap(alShl(1, nth(2, ins)))
	default:
		return -1
	}
}

// Walk at most `lim` pure ops after `(5/6 cc L_cold)` to find an immediate local label `(0 L_ret)` and return `(L_ret . wmask)`.
// local
func xaBeX64CcBridge(xs any, lim any, wmask any) any {
	if ((xs == nil) || (lim < 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			if alTruthy(xaBeX64PeepLocalLblP(alHead(alTail(ins)))) {
				return alCons(alHead(alTail(ins)), wmask)
			} else {
				return nil
			}
		} else if (lim == 0) {
			return nil
		} else {
			w := xaBeX64CcStubW(ins)
			if (w < 0) {
				return nil
			} else {
				return xaBeX64CcBridge(alTail(xs), alWrap((lim - 1)), (wmask | w))
			}
		}
	}
}

// Walk at most `lim` pure store-free/call-free ops from `(0 L_cold)` to its return jump `(5/6/7 ... L_ret)`.
// local
func xaBeX64CcStubEnd(xs any, lim any, wmask any) any {
	if ((xs == nil) || (lim <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) && alTruthy(xaBeX64PeepLocalLblP(nth(2, ins)))) {
			return alCons(nth(2, ins), wmask)
		} else if ((op == 7) && alTruthy(xaBeX64PeepLocalLblP(alHead(alTail(ins))))) {
			return alCons(alHead(alTail(ins)), wmask)
		} else {
			w := xaBeX64CcStubW(ins)
			if (w < 0) {
				return nil
			} else {
				return xaBeX64CcStubEnd(alTail(xs), alWrap((lim - 1)), (wmask | w))
			}
		}
	}
}

// Single linear scan collecting label positions, no-fallthrough flags, jump counts, bridges, and pure cold stubs.
// local
func xaBeX64CcScan(xs any, idx any, prevNf any, posM any, nfM any, jcntM any, badM any, brM any, stM any) any {
	if (xs == nil) {
		return []any{posM, nfM, jcntM, badM, brM, stM}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 60) || (op == 46)) {
			return nil
		} else if (op == 0) {
			lbl := alHead(alTail(ins))
			pm1 := alPut(posM, lbl, idx)
			nf1 := func() any { if alTruthy(prevNf) { return alPut(nfM, lbl, true) }; return nfM }()
			st1 := func() any {
				if (alTruthy(prevNf) && alTruthy(xaBeX64PeepLocalLblP(lbl))) {
					se := xaBeX64CcStubEnd(r1, 8, 0)
					if (se == nil) {
						return stM
					} else {
						return alPut(stM, lbl, se)
					}
				} else {
					return stM
				}
			}()
			return xaBeX64CcScan(r1, alWrap((idx + 1)), nil, pm1, nf1, jcntM, badM, brM, st1)
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			jc1 := alPut(jcntM, tgt, alWrap((func() any { if alHas(jcntM, tgt) { return alGet(jcntM, tgt) }; return 0 }() + 1)))
			br1 := func() any {
				if (alTruthy(xaBeX64PeepLocalLblP(tgt)) && (!(alHas(brM, tgt)))) {
					b := xaBeX64CcBridge(r1, 4, 0)
					if (b == nil) {
						return brM
					} else {
						return alPut(brM, tgt, b)
					}
				} else {
					return brM
				}
			}()
			return xaBeX64CcScan(r1, alWrap((idx + 1)), nil, posM, nfM, jc1, badM, br1, stM)
		} else if (op == 7) {
			tgt := alHead(alTail(ins))
			return xaBeX64CcScan(
				r1,
				alWrap((idx + 1)),
				true,
				posM,
				nfM,
				alPut(jcntM, tgt, alWrap((func() any { if alHas(jcntM, tgt) { return alGet(jcntM, tgt) }; return 0 }() + 1))),
				badM,
				brM,
				stM,
			)
		} else if ((op == 8) || (op == 9) || (op == 17) || (op == 47)) {
			return xaBeX64CcScan(
				r1,
				alWrap((idx + 1)),
				(op == 8),
				posM,
				nfM,
				jcntM,
				alPut(badM, alHead(alTail(ins)), true),
				brM,
				stM,
			)
		} else if ((op == 15) || (op == 16)) {
			return xaBeX64CcScan(
				r1,
				alWrap((idx + 1)),
				nil,
				posM,
				nfM,
				jcntM,
				alPut(badM, nth(2, ins), true),
				brM,
				stM,
			)
		} else {
			return xaBeX64CcScan(r1, alWrap((idx + 1)), (op == 21), posM, nfM, jcntM, badM, brM, stM)
		}
	}
}

// Populate `pred-m` with `('cold-clob . mask)` for every cold-return diamond label `L_ret` proved store-free.
// local
func xaBeX64CcFill(ks any, posM any, nfM any, jcntM any, badM any, brM any, stM any, ref0 any, predM any) any {
	if (ks == nil) {
		return predM
	} else {
		lc := alHead(ks)
		se := alGet(stM, lc)
		lr := alHead(se)
		br := alGet(brM, lc)
		if (alHas(nfM, lc) &&
			alEqual(alGet(jcntM, lc), 1) &&
			(!(alHas(badM, lc))) &&
			(!(alHas(ref0, lc))) &&
			(!(br == nil)) &&
			alEqual(alHead(br), lr) &&
			alEqual(alGet(jcntM, lr), 1) &&
			(!(alHas(badM, lr))) &&
			(!(alHas(ref0, lr))) &&
			alHas(posM, lr) &&
			alHas(posM, lc) &&
			(alGet(posM, lr) < alGet(posM, lc))) {
			return xaBeX64CcFill(
				alTail(ks),
				posM,
				nfM,
				jcntM,
				badM,
				brM,
				stM,
				ref0,
				alPut(predM, lr, alCons(alSym("cold-clob"), (alTail(se) | alTail(br)))),
			)
		} else {
			return xaBeX64CcFill(alTail(ks), posM, nfM, jcntM, badM, brM, stM, ref0, predM)
		}
	}
}

// Record `('cold-clob . gpr-mask)` in `pred-m` for every bounds-check cold-return diamond so peep preserves
// `slot-m` and `copy-m` across unmodified registers.
func xaBeX64PeepColdClobs(xs any, ref0 any, predM any) any {
	r0 := func() any { if (ref0 == nil) { return map[any]any{} }; return ref0 }()
	pm := func() any { if (predM == nil) { return map[any]any{} }; return predM }()
	sc := xaBeX64CcScan(
		xs,
		0,
		nil,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
	if ((sc == nil) || (alLen(alVecRef(sc, 5)) == 0)) {
		return pm
	} else {
		return xaBeX64CcFill(
			mapKeys(alVecRef(sc, 5)),
			alVecRef(sc, 0),
			alVecRef(sc, 1),
			alVecRef(sc, 2),
			alVecRef(sc, 3),
			alVecRef(sc, 4),
			alVecRef(sc, 5),
			r0,
			pm,
		)
	}
}

// Filter `copy-m` dropping any entry touching a GPR in `mask` (without relinking).
// local
func xaBeX64PeepCmMask(mask any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		return xaBeX64PeepCmMask(
			mask,
			alTail(al),
			func() any { if (((mask & alWrap(alShl(1, alHead(p)))) == 0) && ((mask & alWrap(alShl(1, alTail(p)))) == 0)) { return alCons(p, acc) }; return acc }(),
		)
	}
}

// Filter `slot-m` dropping any entry cached in a GPR in `mask`.
// local
func xaBeX64PeepSmMask(mask any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		return xaBeX64PeepSmMask(
			mask,
			alTail(al),
			func() any { if ((mask & alWrap(alShl(1, alTail(p)))) == 0) { return alCons(p, acc) }; return acc }(),
		)
	}
}

// Drop every `copy-m` and `slot-m` entry mentioning any GPR bit set in `mask`, returning `(cm . sm)`.
func xaBeX64PeepKillMask(mask any, cm any, sm any) any {
	if (mask == 0) {
		return alCons(cm, sm)
	} else {
		return alCons(func() any { if (cm == nil) { return nil }; return xaBeX64PeepCmMask(mask, cm, nil) }(), func() any { if (sm == nil) { return nil }; return xaBeX64PeepSmMask(mask, sm, nil) }())
	}
}

// True when `xs` has zero direct `jcc`/`jmp` edges targeting `"rt_prim_oob"` and every `(9 "rt_prim_oob")` call is
// immediately followed by `(75)` (`pause` unreachable trap tail).
func xaBeX64TrapCallOnlyP(xs any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (((op == 5) || (op == 6)) && alEqual(nth(2, ins), "rt_prim_oob")) {
			return nil
		} else if (((op == 7) || (op == 8)) && alEqual(nth(1, ins), "rt_prim_oob")) {
			return nil
		} else if ((op == 9) && alEqual(nth(1, ins), "rt_prim_oob")) {
			if (pairp(r1) && alEqual(alHead(r1), []any{75})) {
				return xaBeX64TrapCallOnlyP(alTail(r1))
			} else {
				return nil
			}
		} else {
			return xaBeX64TrapCallOnlyP(r1)
		}
	}
}

// Find maximum numeric local label in `xs` and detect whether `xs` establishes an `rbp` frame (`(18 5) (1 5 4)`).
// local
func xaBeX64TrapScan(xs any, mx any, framed any, prev any) any {
	if (xs == nil) {
		return alCons(mx, framed)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		mx1 := func() any { if ((op == 0) && numberp(nth(1, ins)) && (nth(1, ins) > mx)) { return nth(1, ins) }; return mx }()
		fr1 := alOr(
			framed,
			func() any {
				return (alEqual(ins, []any{1, 5, 4}) && alEqual(prev, []any{18, 5}))
			},
		)
		return xaBeX64TrapScan(alTail(xs), mx1, fr1, ins)
	}
}

// Rewrite any collapsed `jcc`/`jmp "rt_prim_oob"` to target local stub label `stub-lbl`, tracking whether any matched.
// local
func xaBeX64TrapRedir(xs any, stubLbl any, hit any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), hit)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) && alEqual(nth(2, ins), "rt_prim_oob")) {
			return xaBeX64TrapRedir(alTail(xs), stubLbl, true, alCons([]any{op, nth(1, ins), stubLbl}, acc))
		} else if (((op == 7) || (op == 8)) && alEqual(nth(1, ins), "rt_prim_oob")) {
			return xaBeX64TrapRedir(alTail(xs), stubLbl, true, alCons([]any{op, stubLbl}, acc))
		} else {
			return xaBeX64TrapRedir(alTail(xs), stubLbl, hit, alCons(ins, acc))
		}
	}
}

// Opt-in freestanding trap-call preservation (`keep-call-trap-p`, default `nil`): no-op on hosted builds so preassembled
// templates stay byte-identical; when true, redirects any collapsed `jcc`/`jmp "rt_prim_oob"` through a local call stub.
func xaBeX64PeepKeepCallTrap(ir any, keepCallTrapP any) any {
	if ((keepCallTrapP == nil) || alTruthy(xaBeX64TrapCallOnlyP(ir))) {
		return ir
	} else {
		sc := xaBeX64TrapScan(ir, 10000, nil, nil)
		stubLbl := alWrap((alHead(sc) + 1))
		framed := alTail(sc)
		rd := xaBeX64TrapRedir(ir, stubLbl, nil, nil)
		stub := func() any { if alTruthy(framed) { return []any{[]any{0, stubLbl}, []any{9, "rt_prim_oob"}, []any{75}} }; return []any{[]any{0, stubLbl}, []any{18, 5}, []any{1, 5, 4}, []any{9, "rt_prim_oob"}, []any{75}} }()
		out := func() any { if alTruthy(alTail(rd)) { return xaAppendFast(alHead(rd), stub) }; return alHead(rd) }()
		if alTruthy(xaBeX64TrapCallOnlyP(out)) {
			return out
		} else {
			panic("xa-be-x64-peep-keep-call-trap: call rt_prim_oob missing trailing (75) trap tail")
		}
	}
}

// Emit a first-class 256-bit AVX2 packed 64-bit integer binop (`xor`/`add`/`sub`/`or`/`and`) on `(d, s1, s2)`.
func xaBeX64AvxV256Bin(op any, d any, s1 any, s2 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("xor"):
		return []any{113, d, s1, s2}
	case alSym("add"):
		return []any{172, d, s1, s2}
	case alSym("sub"):
		return []any{249, d, s1, s2}
	case alSym("or"):
		return []any{174, d, s1, s2}
	default:
		return []any{250, d, s1, s2}
	}
}

// Emit a first-class 64-bit scalar GPR binop (`xor`/`add`/`sub`/`or`/`and`/`mul`) on `(d, s)`.
func xaBeX64AvxScBin(op any, d any, s any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("xor"):
		return []any{27, d, s}
	case alSym("add"):
		return []any{23, d, s}
	case alSym("sub"):
		return []any{24, d, s}
	case alSym("or"):
		return []any{25, d, s}
	case alSym("and"):
		return []any{26, d, s}
	default:
		return []any{37, d, s}
	}
}

// Broadcast 64-bit GPR `r` into all four 64-bit lanes of `ymm_y` (`vmovq xmm_y, r; vpbroadcastq ymm_y, xmm_y`).
func xaBeX64AvxV256Bcast(y any, r any, acc any) any {
	return alCons([]any{256, y, y}, alCons([]any{259, y, r}, acc))
}

// Broadcast 64-bit immediate `k` into all four 64-bit lanes of `ymm_y` via scratch GPR `tmp`.
func xaBeX64AvxV256BcastImm(y any, k any, tmp any, acc any) any {
	return xaBeX64AvxV256Bcast(y, tmp, alCons([]any{4, tmp, k}, acc))
}

// Insert integer `x` into ascending list `xs` (length <= 12).
// local
func xaBeX64AvxInsInt(x int64, xs any, revPfx any) any {
	if ((xs == nil) || (x <= alHead(xs))) {
		return xaRevPrepend(revPfx, alCons(x, xs))
	} else {
		return xaBeX64AvxInsInt(x, alTail(xs), alCons(alHead(xs), revPfx))
	}
}

// Sort a short integer list `xs` into ascending order.
// local
func xaBeX64AvxSortInts(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeX64AvxSortInts(alTail(xs), xaBeX64AvxInsInt(alHead(xs), acc, nil))
	}
}

// True when two affine tuples `a` and `b` represent the same multiset sum `(base, pos, neg, imm)`.
// local
func xaBeX64AvxAffEqP(a any, b any) any {
	return (alEqual(nth(0, a), nth(0, b)) &&
		alEqual(nth(3, a), nth(3, b)) &&
		alEqual(xaBeX64AvxSortInts(nth(1, a), nil), xaBeX64AvxSortInts(nth(1, b), nil)) &&
		alEqual(xaBeX64AvxSortInts(nth(2, a), nil), xaBeX64AvxSortInts(nth(2, b), nil)))
}

// Halve a sorted register multiset `rs` when every element occurs in adjacent pairs, else `(cons nil nil)`.
// local
func xaBeX64AvxHalfRs(rs any, acc any) any {
	if (rs == nil) {
		return alCons(true, reverse(acc))
	} else if ((alTail(rs) == nil) || (!(alHead(rs) == alHead(alTail(rs))))) {
		return alCons(nil, nil)
	} else {
		return xaBeX64AvxHalfRs(alTail(alTail(rs)), alCons(alHead(rs), acc))
	}
}

// Compute `D / 2` for an invariant affine tuple `d = (nil pos neg imm)`, or nil if not structurally even.
func xaBeX64AvxAffHalf(d any) any {
	if ((d == nil) || (!(nth(0, d) == nil)) || (!((nth(3, d) & 1) == 0))) {
		return nil
	} else {
		hp := xaBeX64AvxHalfRs(xaBeX64AvxSortInts(nth(1, d), nil), nil)
		hn := func() any { if alTruthy(alHead(hp)) { return xaBeX64AvxHalfRs(xaBeX64AvxSortInts(nth(2, d), nil), nil) }; return alCons(nil, nil) }()
		if alTruthy(alHead(hn)) {
			im := nth(3, d)
			him := func() any { if (im < 0) { return alWrap((0 - alShr(alWrap((0 - im)), 1))) }; return alShr(im, 1) }()
			return []any{nil, alTail(hp), alTail(hn), him}
		} else {
			return nil
		}
	}
}

// Return `step2 = D / 2` when `(o0, o1, o2, o3, D)` satisfies `o2 = o0+step2`, `o3 = o1+step2`, `D = 2*step2`, else nil.
func xaBeX64AvxStep2(o0 any, o1 any, o2 any, o3 any, d any) any {
	h := xaBeX64AvxAffHalf(d)
	if (h == nil) {
		return nil
	} else {
		c2 := xaBeX64AvxAffComb(o0, h, 1)
		c3 := xaBeX64AvxAffComb(o1, h, 1)
		if ((!(c2 == nil)) &&
			(!(c3 == nil)) &&
			alTruthy(xaBeX64AvxAffEqP(c2, o2)) &&
			alTruthy(xaBeX64AvxAffEqP(c3, o3))) {
			return h
		} else {
			return nil
		}
	}
}

// Scale 4-lane `ymm_y` (`y >= 2`) by small positive factor `k` (`1`, `2`, `3`, or `4`) using `vpaddq` and scratch `ymm0`.
func xaBeX64AvxScaleY(y any, k int64, acc any) any {
	__xar_case_k := k
	switch __xar_case_k {
	case 2:
		return alCons([]any{172, y, y, y}, acc)
	case 3:
		return alCons([]any{172, y, y, 0}, alCons([]any{172, 0, y, y}, acc))
	case 4:
		return alCons([]any{172, y, y, y}, alCons([]any{172, y, y, y}, acc))
	default:
		return acc
	}
}

// Prescan `xs`: fail closed on any XMM/YMM op, indirect jump (60), or data label (47); require a backward local jcc.
// local
func xaBeX64AvxFnPrescan(xs any, seen any, hasBack any) any {
	if (xs == nil) {
		return hasBack
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 60) || (op == 47)) {
			return nil
		} else if (op == 0) {
			l := nth(1, ins)
			return xaBeX64AvxFnPrescan(
				alTail(xs),
				func() any { if alTruthy(xaBeX64PeepLocalLblP(l)) { return alPut(seen, l, true) }; return seen }(),
				hasBack,
			)
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			return xaBeX64AvxFnPrescan(
				alTail(xs),
				seen,
				alOr(
					hasBack,
					func() any {
						return alAnd(xaBeX64PeepLocalLblP(tgt), func() any { return alHas(seen, tgt) })
					},
				),
			)
		} else if ((!(op == 7)) && (!(op == 8)) && (!(op == 9)) && (!(op == 21)) && (!(xaBeX64XsClass(op) == 0))) {
			return nil
		} else {
			return xaBeX64AvxFnPrescan(alTail(xs), seen, hasBack)
		}
	}
}

// True when normalized rep string `rep` lives in an XMM/YMM register (`'fp` or `'simd`).
// local
func xaBeX64AvxXmmRepP(rep any) any {
	if (rep == nil) {
		return nil
	} else {
		rk := xaAirRaRepKind(rep)
		return (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
	}
}

// True when any entry in rep vector `v[i..n)` lives in an XMM/YMM register.
// local
func xaBeX64AvxVrepVecXmmP(v any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaBeX64AvxXmmRepP(alVecRef(v, i))) {
		return true
	} else {
		return xaBeX64AvxVrepVecXmmP(v, alWrap((i + 1)), n)
	}
}

// True when any key in `ks` maps to an XMM/YMM rep in `m`.
// local
func xaBeX64AvxVrepMapXmmP(m any, ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaBeX64AvxXmmRepP(alGet(m, alHead(ks)))) {
		return true
	} else {
		return xaBeX64AvxVrepMapXmmP(m, alTail(ks))
	}
}

// True when any return type in `rets` lives in an XMM/YMM register.
// local
func xaBeX64AvxRetsXmmP(rets any) any {
	if (rets == nil) {
		return nil
	} else if alTruthy(xaBeX64AvxXmmRepP(xaAirRaNormRep(alHead(rets)))) {
		return true
	} else {
		return xaBeX64AvxRetsXmmP(alTail(rets))
	}
}

// True when `air-fn` or `fr` carries any FP/SIMD parameter, return, or vreg that could stay live in XMM with zero XMM ops.
// local
func xaBeX64AvxFnHasXmmP(airFn any, fr any) any {
	vm := func() any { if (fr == nil) { return nil }; return xaBeX64FrVrepM(fr) }()
	return alOr(
		(alTail(xaBeX64CountParamsKinds(xaAirFnParams(airFn), 0, 0)) > 0),
		func() any {
			return alOr(
				xaBeX64AvxRetsXmmP(xaAirFnRets(airFn)),
				func() any {
					return func() any {
						if (vm == nil) {
							return nil
						} else if vecp(vm) {
							return xaBeX64AvxVrepVecXmmP(vm, 0, alLen(vm))
						} else {
							return xaBeX64AvxVrepMapXmmP(vm, mapKeys(vm))
						}
					}()
				},
			)
		},
	)
}

// True when `ir` is an eligible SysV non-runtime user function safe for Hybrid Scalar + SSE2/SSSE3 loop vectorization.
func xaBeX64AvxFnOkP(ir any, airFn any, fr any, cmod any) any {
	if ((ir == nil) ||
		(airFn == nil) ||
		(cmod == nil) ||
		alTruthy(xaCmodSandboxP(cmod)) ||
		alTruthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod))) ||
		alTruthy(xaBeX64FrHasSimd(fr)) ||
		alTruthy(xaBeX64AvxFnHasXmmP(airFn, fr)) ||
		alTruthy(xaDwsIrMarkedP(ir))) {
		return nil
	} else {
		fname := xaAirFnName(airFn)
		attrs := xaAirFnAttrs(airFn)
		if ((stringp(fname) && (alLen(fname) >= 3) && alTruthy(stringEqAt(fname, 0, "rt_"))) ||
			alTruthy(xaAirVHasAttrP(attrs, "no-tc")) ||
			alTruthy(xaAirVHasAttrP(attrs, "isr")) ||
			alTruthy(xaAirVHasAttrP(attrs, "opt-size")) ||
			alTruthy(xaAirVHasAttrP(attrs, "no-loop-vec"))) {
			return nil
		} else {
			return xaBeX64AvxFnPrescan(ir, map[any]any{}, nil)
		}
	}
}

// True when `ins` mentions GPR `r` (only pure ALU ops appear in candidate loop bodies).
// local
func xaBeX64AvxBodyUsesRP(ins any, r any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 23, 24, 25, 26, 27, 37, 163:
		return ((nth(1, ins) == r) || (nth(2, ins) == r))
	case 4, 11, 12, 31, 32, 33, 34, 35, 61, 62, 183:
		return (nth(1, ins) == r)
	case 14, 77:
		return ((nth(1, ins) == r) || (nth(2, ins) == r))
	case 148:
		return ((nth(1, ins) == r) || (nth(2, ins) == r) || (nth(3, ins) == r))
	default:
		return true
	}
}

// True when any instruction in list `xs` mentions GPR `r` (conservative on unknown ops).
// local
func xaBeX64AvxListUsesRP(xs any, r any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaBeX64AvxBodyUsesRP(alHead(xs), r)) {
		return true
	} else {
		return xaBeX64AvxListUsesRP(alTail(xs), r)
	}
}

// Find a single `(11/14 cnt step)` (when `inc-p`) or `(12 cnt step)` (when not `inc-p`) within `fuel` ops of latch,
// optionally allowing one trailing exit copy `(1 copy-r cnt)` after the increment.
// Returns `(list step cleaned-rev-body copy-r)` or nil (`copy-r` is `-1` when absent).
// local
func xaBeX64AvxFindCntStep(rev any, cnt any, incP any, fuel int64, copyR any, skipped any) any {
	if ((rev == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(rev)
		op := alHead(ins)
		if (alTruthy(incP) &&
			(op == 11) &&
			(nth(1, ins) == cnt) &&
			numberp(nth(2, ins)) &&
			(nth(2, ins) > 0) &&
			(nth(2, ins) <= 131072)) {
			return []any{nth(2, ins), xaRevPrepend(skipped, alTail(rev)), copyR}
		} else if (alTruthy(incP) &&
			(op == 14) &&
			(nth(1, ins) == cnt) &&
			(nth(2, ins) == cnt) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) > 0) &&
			(nth(3, ins) <= 131072)) {
			return []any{nth(3, ins), xaRevPrepend(skipped, alTail(rev)), copyR}
		} else if ((!alTruthy(incP)) &&
			(op == 12) &&
			(nth(1, ins) == cnt) &&
			numberp(nth(2, ins)) &&
			(nth(2, ins) > 0) &&
			(nth(2, ins) <= 131072)) {
			return []any{nth(2, ins), xaRevPrepend(skipped, alTail(rev)), copyR}
		} else if ((!alTruthy(incP)) &&
			(op == 14) &&
			(nth(1, ins) == cnt) &&
			(nth(2, ins) == cnt) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) < 0) &&
			(nth(3, ins) >= -131072)) {
			return []any{alWrap((0 - nth(3, ins))), xaRevPrepend(skipped, alTail(rev)), copyR}
		} else if ((copyR < 0) &&
			(op == 1) &&
			(nth(2, ins) == cnt) &&
			(!(nth(1, ins) == cnt)) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5)) &&
			(!(alTruthy(xaBeX64AvxListUsesRP(skipped, nth(1, ins)))))) {
			return xaBeX64AvxFindCntStep(alTail(rev), cnt, incP, alWrap((fuel - 1)), nth(1, ins), skipped)
		} else if alTruthy(xaBeX64AvxBodyUsesRP(ins, cnt)) {
			return nil
		} else {
			return xaBeX64AvxFindCntStep(alTail(rev), cnt, incP, alWrap((fuel - 1)), copyR, alCons(ins, skipped))
		}
	}
}

// Match a counted-loop latch ending in `jcc = (5/6 cc lbl)` on reversed loop instructions `rev-before-jcc`.
// Returns `(list kind cnt step lim body-fwd copy-r)` where `kind` is `'js`, `'jl-r`, `'jl-m`, `'jl-i`, `'jg`, or `'jne1`,
// and `copy-r` is `-1` or a GPR assigned `cnt` right after the counter step for the exit edge; else nil.
func xaBeX64AvxMatchLatch(revBeforeJcc any, jcc any) any {
	if (revBeforeJcc == nil) {
		return nil
	} else {
		cc := nth(1, jcc)
		i0 := alHead(revBeforeJcc)
		op0 := alHead(i0)
		r0 := alTail(revBeforeJcc)
		if alEqual(cc, "s") {
			if ((op0 == 11) &&
				(!(nth(1, i0) == 4)) &&
				(!(nth(1, i0) == 5)) &&
				numberp(nth(2, i0)) &&
				(nth(2, i0) > 0) &&
				(nth(2, i0) <= 131072)) {
				return []any{alSym("js"), nth(1, i0), nth(2, i0), nil, reverse(r0), -1}
			} else if ((op0 == 28) && (nth(1, i0) == nth(2, i0)) && (!(nth(1, i0) == 4)) && (!(nth(1, i0) == 5))) {
				f := xaBeX64AvxFindCntStep(r0, nth(1, i0), true, 5, -1, nil)
				if (f == nil) {
					return nil
				} else {
					return []any{alSym("js"), nth(1, i0), nth(0, f), nil, reverse(nth(1, f)), nth(2, f)}
				}
			} else {
				return nil
			}
		} else if alEqual(cc, "l") {
			if ((op0 == 22) &&
				(!(nth(1, i0) == nth(2, i0))) &&
				(!(nth(1, i0) == 4)) &&
				(!(nth(1, i0) == 5)) &&
				(!(nth(2, i0) == 4)) &&
				(!(nth(2, i0) == 5))) {
				cnt := nth(1, i0)
				lr := nth(2, i0)
				spLd := (pairp(r0) &&
					(alHead(alHead(r0)) == 2) &&
					(nth(1, alHead(r0)) == lr) &&
					(nth(2, alHead(r0)) == 5) &&
					numberp(nth(3, alHead(r0))) &&
					(nth(3, alHead(r0)) < 0))
				if alTruthy(spLd) {
					f := xaBeX64AvxFindCntStep(alTail(r0), cnt, true, 5, -1, nil)
					if ((f == nil) || (nth(2, f) == lr)) {
						return nil
					} else {
						return []any{
							alSym("jl-m"),
							cnt,
							nth(0, f),
							alCons(nth(3, alHead(r0)), lr),
							reverse(nth(1, f)),
							nth(2, f),
						}
					}
				} else {
					f := xaBeX64AvxFindCntStep(r0, cnt, true, 5, -1, nil)
					if ((f == nil) || (nth(2, f) == lr)) {
						return nil
					} else {
						return []any{alSym("jl-r"), cnt, nth(0, f), lr, reverse(nth(1, f)), nth(2, f)}
					}
				}
			} else if ((op0 == 10) &&
				(!(nth(1, i0) == 4)) &&
				(!(nth(1, i0) == 5)) &&
				numberp(nth(2, i0)) &&
				alTruthy(xaBeX64I32Fits(nth(2, i0)))) {
				f := xaBeX64AvxFindCntStep(r0, nth(1, i0), true, 5, -1, nil)
				if (f == nil) {
					return nil
				} else {
					return []any{alSym("jl-i"), nth(1, i0), nth(0, f), nth(2, i0), reverse(nth(1, f)), nth(2, f)}
				}
			} else {
				return nil
			}
		} else if (alEqual(cc, "g") &&
			(op0 == 12) &&
			(!(nth(1, i0) == 4)) &&
			(!(nth(1, i0) == 5)) &&
			numberp(nth(2, i0)) &&
			(nth(2, i0) > 0) &&
			(nth(2, i0) <= 131072)) {
			return []any{alSym("jg"), nth(1, i0), nth(2, i0), nil, reverse(r0), -1}
		} else if (alEqual(cc, "ne") &&
			(op0 == 12) &&
			(!(nth(1, i0) == 4)) &&
			(!(nth(1, i0) == 5)) &&
			alEqual(nth(2, i0), 1)) {
			return []any{alSym("jne1"), nth(1, i0), 1, nil, reverse(r0), -1}
		} else {
			return nil
		}
	}
}

// Hash-cons a symbolic DAG node `spec` into `(nodes-rev . (next-id . node-m))`, returning `(id . new-st)`.
// local
func xaBeX64AvxIntern(spec any, st any) any {
	nodes := alHead(st)
	nid := alHead(alTail(st))
	nm := alTail(alTail(st))
	hit := alGet(nm, spec)
	if (!(hit == nil)) {
		return alCons(hit, st)
	} else {
		return alCons(nid, alCons(alCons(spec, nodes), alCons(alWrap((nid + 1)), alPut(nm, spec, nid))))
	}
}

// Initialize symbolic environment for GPRs `0..15` with nodes `(init 0)..(init 15)`.
// local
func xaBeX64AvxInitSym(r any, env any, nodes any, nm any) any {
	if (r >= 16) {
		return []any{xaAirListToVec(reverse(env)), alCons(nodes, alCons(16, nm))}
	} else {
		sp := []any{alSym("init"), r}
		return xaBeX64AvxInitSym(alWrap((r + 1)), alCons(r, env), alCons(sp, nodes), alPut(nm, sp, r))
	}
}

// Record upward-exposed read of GPR `r` (only if not yet in `def-m`).
// local
func xaBeX64AvxReadBit(r any, defM any, useM any) any {
	b := alWrap(alShl(1, r))
	if ((defM & b) == 0) {
		return (useM | b)
	} else {
		return useM
	}
}

// Symbolically execute one pure 64-bit integer instruction, returning `(list env st def-m use-m)` or nil.
// local
func xaBeX64AvxSymStep(ins any, env any, st any, defM any, useM any, cnt any, limR any) any {
	op := alHead(ins)
	if ((op == 51) || (op == 191)) {
		return []any{env, st, defM, useM}
	} else {
		d := nth(1, ins)
		badD := ((!numberp(d)) ||
			(d < 0) ||
			(d >= 16) ||
			(d == 4) ||
			(d == 5) ||
			(d == cnt) ||
			(numberp(limR) && (d == limR)))
		if alTruthy(badD) {
			return nil
		} else {
			__xar_case_k := op
			switch __xar_case_k {
			case 1:
				s := nth(2, ins)
				if ((s == 4) || (s == 5) || (s == cnt)) {
					return nil
				} else {
					u1 := xaBeX64AvxReadBit(s, defM, useM)
					return []any{vecSet(env, d, alVecRef(env, s)), st, (defM | alWrap(alShl(1, d))), u1}
				}
			case 4:
				k := nth(2, ins)
				if ((!numberp(k)) || f64p(k)) {
					return nil
				} else {
					n := xaBeX64AvxIntern([]any{alSym("const"), k}, st)
					return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), useM}
				}
			case 163:
				if (!(d == nth(2, ins))) {
					return nil
				} else {
					n := xaBeX64AvxIntern([]any{alSym("const"), 0}, st)
					return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), useM}
				}
			case 11, 12, 31, 32, 33:
				k := nth(2, ins)
				if ((!numberp(k)) || f64p(k)) {
					return nil
				} else {
					u1 := xaBeX64AvxReadBit(d, defM, useM)
					ck := xaBeX64AvxIntern([]any{alSym("const"), k}, st)
					kop := func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case 11:
							return alSym("add")
						case 12:
							return alSym("sub")
						case 31:
							return alSym("and")
						case 32:
							return alSym("or")
						default:
							return alSym("xor")
						}
					}()
					n := xaBeX64AvxIntern([]any{kop, alVecRef(env, d), alHead(ck)}, alTail(ck))
					return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), u1}
				}
			case 34, 35, 183:
				k := nth(2, ins)
				if ((!numberp(k)) || (k < 0) || (k > 63)) {
					return nil
				} else {
					u1 := xaBeX64AvxReadBit(d, defM, useM)
					sop := func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case 34:
							return alSym("shl")
						case 35:
							return alSym("shr")
						default:
							return alSym("ror")
						}
					}()
					if (k == 0) {
						return []any{env, st, (defM | alWrap(alShl(1, d))), u1}
					} else {
						n := xaBeX64AvxIntern([]any{sop, alVecRef(env, d), k}, st)
						return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), u1}
					}
				}
			case 61, 62:
				u1 := xaBeX64AvxReadBit(d, defM, useM)
				n := xaBeX64AvxIntern(
					[]any{
						func() any { if (op == 61) { return alSym("neg") }; return alSym("not") }(),
						alVecRef(env, d),
					},
					st,
				)
				return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), u1}
			case 23, 24, 25, 26, 27, 37:
				s := nth(2, ins)
				if ((s == 4) || (s == 5) || (s == cnt)) {
					return nil
				} else if ((op == 27) && (d == s)) {
					n := xaBeX64AvxIntern([]any{alSym("const"), 0}, st)
					return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), useM}
				} else {
					u1 := xaBeX64AvxReadBit(s, defM, xaBeX64AvxReadBit(d, defM, useM))
					bop := func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case 23:
							return alSym("add")
						case 24:
							return alSym("sub")
						case 25:
							return alSym("or")
						case 26:
							return alSym("and")
						case 27:
							return alSym("xor")
						default:
							return alSym("mul")
						}
					}()
					n := xaBeX64AvxIntern([]any{bop, alVecRef(env, d), alVecRef(env, s)}, st)
					return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), u1}
				}
			case 14:
				b := nth(2, ins)
				dp := nth(3, ins)
				if ((b == 4) || (b == 5) || (b == cnt) || (!numberp(dp)) || f64p(dp)) {
					return nil
				} else {
					u1 := xaBeX64AvxReadBit(b, defM, useM)
					if (dp == 0) {
						return []any{vecSet(env, d, alVecRef(env, b)), st, (defM | alWrap(alShl(1, d))), u1}
					} else {
						ck := xaBeX64AvxIntern([]any{alSym("const"), dp}, st)
						n := xaBeX64AvxIntern([]any{alSym("add"), alVecRef(env, b), alHead(ck)}, alTail(ck))
						return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), u1}
					}
				}
			case 77:
				s := nth(2, ins)
				k := nth(3, ins)
				if ((s == 4) || (s == 5) || (s == cnt) || (!numberp(k)) || f64p(k)) {
					return nil
				} else {
					u1 := xaBeX64AvxReadBit(s, defM, useM)
					ck := xaBeX64AvxIntern([]any{alSym("const"), k}, st)
					n := xaBeX64AvxIntern([]any{alSym("mul"), alVecRef(env, s), alHead(ck)}, alTail(ck))
					return []any{vecSet(env, d, alHead(n)), alTail(n), (defM | alWrap(alShl(1, d))), u1}
				}
			case 148:
				b := nth(2, ins)
				ix := nth(3, ins)
				sc := nth(4, ins)
				dp := nth(5, ins)
				if ((b == 4) ||
					(b == 5) ||
					(b == cnt) ||
					(ix == 4) ||
					(ix == 5) ||
					(ix == cnt) ||
					(!numberp(sc)) ||
					(sc < 0) ||
					(sc > 3) ||
					(!numberp(dp)) ||
					f64p(dp)) {
					return nil
				} else {
					u1 := xaBeX64AvxReadBit(ix, defM, xaBeX64AvxReadBit(b, defM, useM))
					i1 := func() any { if (sc == 0) { return alCons(alVecRef(env, ix), st) }; return xaBeX64AvxIntern([]any{alSym("shl"), alVecRef(env, ix), sc}, st) }()
					s1 := xaBeX64AvxIntern([]any{alSym("add"), alVecRef(env, b), alHead(i1)}, alTail(i1))
					s2 := func() any {
						if (dp == 0) {
							return s1
						} else {
							ck := xaBeX64AvxIntern([]any{alSym("const"), dp}, alTail(s1))
							return xaBeX64AvxIntern([]any{alSym("add"), alHead(s1), alHead(ck)}, alTail(ck))
						}
					}()
					return []any{vecSet(env, d, alHead(s2)), alTail(s2), (defM | alWrap(alShl(1, d))), u1}
				}
			default:
				return nil
			}
		}
	}
}

// Execute all body instructions symbolically; cap node count at 240; return `(list env nodes-vec def-m use-m)` or nil.
// local
func xaBeX64AvxSymLoop(xs any, env any, st any, defM any, useM any, cnt any, limR any) any {
	if (xs == nil) {
		return []any{env, xaAirListToVec(reverse(alHead(st))), defM, useM}
	} else if (alHead(alTail(st)) > 240) {
		return nil
	} else {
		r := xaBeX64AvxSymStep(alHead(xs), env, st, defM, useM, cnt, limR)
		if (r == nil) {
			return nil
		} else {
			return xaBeX64AvxSymLoop(alTail(xs), nth(0, r), nth(1, r), nth(2, r), nth(3, r), cnt, limR)
		}
	}
}

// Compute 16-bit initial-register dependency bitmask bottom-up for every DAG node `0..n-1`.
// local
func xaBeX64AvxRegMasks(nodes any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		sp := alVecRef(nodes, i)
		op := alHead(sp)
		m := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("init"):
				return alWrap(alShl(1, nth(1, sp)))
			case alSym("const"):
				return 0
			case alSym("neg"), alSym("not"), alSym("shl"), alSym("shr"), alSym("ror"):
				return nth(alWrap((alWrap((i - 1)) - nth(1, sp))), acc)
			default:
				return (nth(alWrap((alWrap((i - 1)) - nth(1, sp))), acc) | nth(alWrap((alWrap((i - 1)) - nth(2, sp))), acc))
			}
		}()
		return xaBeX64AvxRegMasks(nodes, alWrap((i + 1)), n, alCons(m, acc))
	}
}

// Combine two affine expressions `a` and `b` (`sign = 1` for add, `-1` for sub) if i32-safe and <= 12 terms.
func xaBeX64AvxAffComb(a any, b any, sign int64) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else {
		ba := nth(0, a)
		bb := nth(0, b)
		if (((sign < 0) && (!(bb == nil))) || ((!(ba == nil)) && (!(bb == nil)))) {
			return nil
		} else {
			pa := nth(1, a)
			na := nth(2, a)
			ia := nth(3, a)
			pb := func() any { if (sign > 0) { return nth(1, b) }; return nth(2, b) }()
			nb := func() any { if (sign > 0) { return nth(2, b) }; return nth(1, b) }()
			ib := func() any { if (sign > 0) { return nth(3, b) }; return (0 - nth(3, b)) }()
			isum := (ia + ib)
			p := xaAppendFast(pa, pb)
			ng := xaAppendFast(na, nb)
			if (alTruthy(xaBeX64I32Fits(isum)) && (alWrap((xaListLen(p) + xaListLen(ng))) <= 12)) {
				return []any{func() any { if (ba == nil) { return bb }; return ba }(), p, ng, isum}
			} else {
				return nil
			}
		}
	}
}

// Compute bottom-up affine expression table `(list base pos neg imm)` (or nil) for every DAG node `0..n-1`.
// local
func xaBeX64AvxAffTbl(nodes any, i any, n any, invM any, tbl any) any {
	if (i >= n) {
		return tbl
	} else {
		sp := alVecRef(nodes, i)
		op := alHead(sp)
		v := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("init"):
				r := nth(1, sp)
				if (!((invM & alWrap(alShl(1, r))) == 0)) {
					return []any{nil, []any{r}, nil, 0}
				} else {
					return []any{r, nil, nil, 0}
				}
			case alSym("const"):
				if alTruthy(xaBeX64I32Fits(nth(1, sp))) {
					return []any{nil, nil, nil, nth(1, sp)}
				} else {
					return nil
				}
			case alSym("add"):
				return xaBeX64AvxAffComb(alVecRef(tbl, nth(1, sp)), alVecRef(tbl, nth(2, sp)), 1)
			case alSym("sub"):
				return xaBeX64AvxAffComb(alVecRef(tbl, nth(1, sp)), alVecRef(tbl, nth(2, sp)), -1)
			default:
				return nil
			}
		}()
		return xaBeX64AvxAffTbl(nodes, alWrap((i + 1)), n, invM, vecSet(tbl, i, v))
	}
}

// Peel an associative-commutative reduction spine of `rop` rooted at `nid` down to `(init r)`; returns terms or nil.
// local
func xaBeX64AvxPeelRed(nid any, r any, rop any, nodes any, rmasks any, terms any) any {
	sp := alVecRef(nodes, nid)
	rbit := alWrap(alShl(1, r))
	if (alEq(alHead(sp), alSym("init")) && (nth(1, sp) == r)) {
		return terms
	} else if (!(alEq(alHead(sp), rop))) {
		return nil
	} else {
		a := nth(1, sp)
		b := nth(2, sp)
		ha := (!((alVecRef(rmasks, a) & rbit) == 0))
		hb := (!((alVecRef(rmasks, b) & rbit) == 0))
		if (alTruthy(ha) && (!alTruthy(hb))) {
			return xaBeX64AvxPeelRed(a, r, rop, nodes, rmasks, alCons(b, terms))
		} else if (alTruthy(hb) && (!alTruthy(ha))) {
			return xaBeX64AvxPeelRed(b, r, rop, nodes, rmasks, alCons(a, terms))
		} else {
			return nil
		}
	}
}

// Verify no bit in `bad-m` appears in any DAG node id of `nids`.
// local
func xaBeX64AvxNoBitsP(nids any, rmasks any, badM any) any {
	if (nids == nil) {
		return true
	} else if (!((alVecRef(rmasks, alHead(nids)) & badM) == 0)) {
		return nil
	} else {
		return xaBeX64AvxNoBitsP(alTail(nids), rmasks, badM)
	}
}

// Partition `state-m` into affine IVs `((r . delta-aff) ...)` and associative reductions `((r rop terms) ...)`.
// local
func xaBeX64AvxClassifyLoop(r any, stateM any, env any, nodes any, rmasks any, affs any, ivs any, accs any, accM any, uWant any) any {
	if (r >= 16) {
		if ((ivs == nil) || (accs == nil) || (uWant < 1)) {
			return nil
		} else {
			return []any{reverse(ivs), reverse(accs), accM, uWant}
		}
	} else if ((stateM & alWrap(alShl(1, r))) == 0) {
		return xaBeX64AvxClassifyLoop(
			alWrap((r + 1)),
			stateM,
			env,
			nodes,
			rmasks,
			affs,
			ivs,
			accs,
			accM,
			uWant,
		)
	} else {
		nid := alVecRef(env, r)
		af := alVecRef(affs, nid)
		if ((!(af == nil)) &&
			alEqual(nth(0, af), r) &&
			(pairp(nth(1, af)) || pairp(nth(2, af)) || (!(nth(3, af) == 0)))) {
			return xaBeX64AvxClassifyLoop(
				alWrap((r + 1)),
				stateM,
				env,
				nodes,
				rmasks,
				affs,
				alCons(alCons(r, []any{nil, nth(1, af), nth(2, af), nth(3, af)}), ivs),
				accs,
				accM,
				uWant,
			)
		} else {
			rop := alHead(alVecRef(nodes, nid))
			if (!(alEq(rop, alSym("xor")) ||
				alEq(rop, alSym("add")) ||
				alEq(rop, alSym("or")) ||
				alEq(rop, alSym("and")))) {
				return nil
			} else {
				ts := xaBeX64AvxPeelRed(nid, r, rop, nodes, rmasks, nil)
				nt := func() any { if (ts == nil) { return 0 }; return xaListLen(ts) }()
				if ((!((nt == 1) || (nt == 2) || (nt == 4))) || ((uWant > 0) && (!(nt == uWant)))) {
					return nil
				} else {
					return xaBeX64AvxClassifyLoop(
						alWrap((r + 1)),
						stateM,
						env,
						nodes,
						rmasks,
						affs,
						ivs,
						alCons([]any{r, rop, ts}, accs),
						(accM | alWrap(alShl(1, r))),
						nt,
					)
				}
			}
		}
	}
}

// Verify no reduction register in `acc-m` appears inside any reduction term across `accs`.
// local
func xaBeX64AvxAccsCleanP(accs any, rmasks any, accM any) any {
	if (accs == nil) {
		return true
	} else if (!(alTruthy(xaBeX64AvxNoBitsP(nth(2, alHead(accs)), rmasks, accM)))) {
		return nil
	} else {
		return xaBeX64AvxAccsCleanP(alTail(accs), rmasks, accM)
	}
}

// Look up affine delta of IV register `r` in alist `ivs`, or nil.
// local
func xaBeX64AvxIvDelta(r any, ivs any) any {
	if (ivs == nil) {
		return nil
	} else if (alHead(alHead(ivs)) == r) {
		return alTail(alHead(ivs))
	} else {
		return xaBeX64AvxIvDelta(r, alTail(ivs))
	}
}

// Build a 4-lane `(iv-vec r o0 o1 o2 o3)` tuple from `u` (`1`, `2`, or `4`) affine nodes of IV `r`, or nil.
// local
func xaBeX64AvxMakeIvKey(ts any, u any, affs any, ivs any) any {
	a0 := alVecRef(affs, nth(0, ts))
	r := func() any { if (a0 == nil) { return nil }; return nth(0, a0) }()
	d := func() any { if (r == nil) { return nil }; return xaBeX64AvxIvDelta(r, ivs) }()
	if (d == nil) {
		return nil
	} else {
		o0 := []any{nil, nth(1, a0), nth(2, a0), nth(3, a0)}
		if (u == 1) {
			o1 := xaBeX64AvxAffComb(o0, d, 1)
			o2 := xaBeX64AvxAffComb(o1, d, 1)
			o3 := xaBeX64AvxAffComb(o2, d, 1)
			if ((o1 == nil) || (o2 == nil) || (o3 == nil)) {
				return nil
			} else {
				return []any{r, o0, o1, o2, o3}
			}
		} else if (u == 2) {
			a1 := alVecRef(affs, nth(1, ts))
			if ((a1 == nil) || (!(alEqual(nth(0, a1), r)))) {
				return nil
			} else {
				o1 := []any{nil, nth(1, a1), nth(2, a1), nth(3, a1)}
				o2 := xaBeX64AvxAffComb(o0, d, 1)
				o3 := xaBeX64AvxAffComb(o1, d, 1)
				if ((o2 == nil) || (o3 == nil)) {
					return nil
				} else {
					return []any{r, o0, o1, o2, o3}
				}
			}
		} else {
			a1 := alVecRef(affs, nth(1, ts))
			a2 := alVecRef(affs, nth(2, ts))
			a3 := alVecRef(affs, nth(3, ts))
			if ((a1 == nil) ||
				(a2 == nil) ||
				(a3 == nil) ||
				(!(alEqual(nth(0, a1), r))) ||
				(!(alEqual(nth(0, a2), r))) ||
				(!(alEqual(nth(0, a3), r)))) {
				return nil
			} else {
				return []any{
					r,
					o0,
					[]any{nil, nth(1, a1), nth(2, a1), nth(3, a1)},
					[]any{nil, nth(1, a2), nth(2, a2), nth(3, a2)},
					[]any{nil, nth(1, a3), nth(2, a3), nth(3, a3)},
				}
			}
		}
	}
}

// True when all `u` nodes in `ts` share the same DAG op (and same shift/rot immediate for shifts).
// local
func xaBeX64AvxSameOpP(ts any, op any, imm any, nodes any) any {
	if (ts == nil) {
		return true
	} else {
		sp := alVecRef(nodes, alHead(ts))
		if (alEq(alHead(sp), op) && ((imm == nil) || alEqual(nth(2, sp), imm))) {
			return xaBeX64AvxSameOpP(alTail(ts), op, imm, nodes)
		} else {
			return nil
		}
	}
}

// Extract aligned `(lhs-tuple . rhs-tuple)` child operand tuples from binary nodes `ts`, swapping commutative pairs
// to match lane 0's operand op tags.
// local
func xaBeX64AvxBinChildren(ts any, commP any, nodes any) any {
	sp0 := alVecRef(nodes, alHead(ts))
	a0 := nth(1, sp0)
	b0 := nth(2, sp0)
	opA0 := alHead(alVecRef(nodes, a0))
	opB0 := alHead(alVecRef(nodes, b0))
	return xaBeX64AvxBinChLoop(alTail(ts), commP, opA0, opB0, nodes, []any{a0}, []any{b0})
}

// Align child operands across `ts`, swapping commutative pairs whose operand op tags match `(op-b0, op-a0)`.
// local
func xaBeX64AvxBinChLoop(ts any, commP any, opA0 any, opB0 any, nodes any, as any, bs any) any {
	if (ts == nil) {
		return alCons(reverse(as), reverse(bs))
	} else {
		sp := alVecRef(nodes, alHead(ts))
		a := nth(1, sp)
		b := nth(2, sp)
		swap := alAnd(
			commP,
			func() any {
				return ((!(alEq(alHead(alVecRef(nodes, a)), opA0))) &&
					alEq(alHead(alVecRef(nodes, b)), opA0) &&
					alEq(alHead(alVecRef(nodes, a)), opB0))
			},
		)
		return xaBeX64AvxBinChLoop(
			alTail(ts),
			commP,
			opA0,
			opB0,
			nodes,
			alCons(func() any { if alTruthy(swap) { return b }; return a }(), as),
			alCons(func() any { if alTruthy(swap) { return a }; return b }(), bs),
		)
	}
}

// True when every node id in `ts` equals `id0`.
// local
func xaBeX64AvxAllEqP(ts any, id0 any) any {
	if (ts == nil) {
		return true
	} else if (alHead(ts) == id0) {
		return xaBeX64AvxAllEqP(alTail(ts), id0)
	} else {
		return nil
	}
}

// Deduplicate `key` in `key-m` / `items-rev`: returns `(idx . (new-m . new-rev))`.
// local
func xaBeX64AvxDedupItem(key any, keyM any, itemsRev any) any {
	hit := alGet(keyM, key)
	if (!(hit == nil)) {
		return alCons(hit, alCons(keyM, itemsRev))
	} else {
		idx := alLen(keyM)
		return alCons(idx, alCons(alPut(keyM, key, idx), alCons(key, itemsRev)))
	}
}

// Iterative tail-recursive worklist unifier turning `u`-lane tuples into a shared 4-lane template DAG.
// Stack items are either `(cons 'visit ts)` or `(cons 'build (list ts kind op imm c1 c2))`.
// local
func xaBeX64AvxUnifyWl(stk any, memo any, tdagRev any, ivM any, ivRev any, icM any, icRev any, u any, nodes any, rmasks any, affs any, ivs any, stateM any) any {
	if (xaListLen(tdagRev) > 96) {
		return nil
	} else if (stk == nil) {
		return []any{xaAirListToVec(reverse(tdagRev)), reverse(ivRev), reverse(icRev), memo}
	} else {
		top := alHead(stk)
		rest := alTail(stk)
		if alEq(alHead(top), alSym("build")) {
			b := alTail(top)
			ts := nth(0, b)
			kind := nth(1, b)
			op := nth(2, b)
			imm := nth(3, b)
			tid := xaListLen(tdagRev)
			tnode := func() any {
				if alEq(kind, alSym("un")) {
					return []any{alSym("un"), op, alGet(memo, nth(4, b))}
				} else if alEq(kind, alSym("sh")) {
					return []any{alSym("sh"), op, alGet(memo, nth(4, b)), imm}
				} else {
					la := alGet(memo, nth(4, b))
					lb := alGet(memo, nth(5, b))
					return []any{alSym("bin"), op, la, lb}
				}
			}()
			if alHas(memo, ts) {
				return xaBeX64AvxUnifyWl(
					rest,
					memo,
					tdagRev,
					ivM,
					ivRev,
					icM,
					icRev,
					u,
					nodes,
					rmasks,
					affs,
					ivs,
					stateM,
				)
			} else {
				return xaBeX64AvxUnifyWl(
					rest,
					alPut(memo, ts, tid),
					alCons(tnode, tdagRev),
					ivM,
					ivRev,
					icM,
					icRev,
					u,
					nodes,
					rmasks,
					affs,
					ivs,
					stateM,
				)
			}
		} else {
			ts := alTail(top)
			if alHas(memo, ts) {
				return xaBeX64AvxUnifyWl(
					rest,
					memo,
					tdagRev,
					ivM,
					ivRev,
					icM,
					icRev,
					u,
					nodes,
					rmasks,
					affs,
					ivs,
					stateM,
				)
			} else {
				id0 := alHead(ts)
				sp0 := alVecRef(nodes, id0)
				op0 := alHead(sp0)
				tid := xaListLen(tdagRev)
				invLeaf := alAnd(
					xaBeX64AvxAllEqP(alTail(ts), id0),
					func() any {
						return (((alVecRef(rmasks, id0) & stateM) == 0) &&
							(alEq(op0, alSym("init")) || alEq(op0, alSym("const"))))
					},
				)
				ik := func() any { if alTruthy(invLeaf) { return nil }; return xaBeX64AvxMakeIvKey(ts, u, affs, ivs) }()
				if alTruthy(invLeaf) {
					ckey := func() any { if alEq(op0, alSym("init")) { return alCons(alSym("reg"), nth(1, sp0)) }; return alCons(alSym("imm"), nth(1, sp0)) }()
					dd := xaBeX64AvxDedupItem(ckey, icM, icRev)
					tnode := []any{alSym("inv"), alHead(dd)}
					return xaBeX64AvxUnifyWl(
						rest,
						alPut(memo, ts, tid),
						alCons(tnode, tdagRev),
						ivM,
						ivRev,
						alHead(alTail(dd)),
						alTail(alTail(dd)),
						u,
						nodes,
						rmasks,
						affs,
						ivs,
						stateM,
					)
				} else if (!(ik == nil)) {
					dd := xaBeX64AvxDedupItem(ik, ivM, ivRev)
					tnode := []any{alSym("iv"), alHead(dd)}
					return xaBeX64AvxUnifyWl(
						rest,
						alPut(memo, ts, tid),
						alCons(tnode, tdagRev),
						alHead(alTail(dd)),
						alTail(alTail(dd)),
						icM,
						icRev,
						u,
						nodes,
						rmasks,
						affs,
						ivs,
						stateM,
					)
				} else if ((alEq(op0, alSym("neg")) || alEq(op0, alSym("not"))) &&
					alTruthy(xaBeX64AvxSameOpP(alTail(ts), op0, nil, nodes))) {
					c1 := xaBeX64AvxNthChild(ts, 1, nodes, nil)
					return xaBeX64AvxUnifyWl(
						alCons(alCons(alSym("visit"), c1), alCons(alCons(alSym("build"), []any{ts, alSym("un"), op0, nil, c1, nil}), rest)),
						memo,
						tdagRev,
						ivM,
						ivRev,
						icM,
						icRev,
						u,
						nodes,
						rmasks,
						affs,
						ivs,
						stateM,
					)
				} else if ((alEq(op0, alSym("shl")) || alEq(op0, alSym("shr")) || alEq(op0, alSym("ror"))) &&
					alTruthy(xaBeX64AvxSameOpP(alTail(ts), op0, nth(2, sp0), nodes))) {
					c1 := xaBeX64AvxNthChild(ts, 1, nodes, nil)
					return xaBeX64AvxUnifyWl(
						alCons(alCons(alSym("visit"), c1), alCons(alCons(alSym("build"), []any{ts, alSym("sh"), op0, nth(2, sp0), c1, nil}), rest)),
						memo,
						tdagRev,
						ivM,
						ivRev,
						icM,
						icRev,
						u,
						nodes,
						rmasks,
						affs,
						ivs,
						stateM,
					)
				} else if ((alEq(op0, alSym("add")) ||
						alEq(op0, alSym("sub")) ||
						alEq(op0, alSym("xor")) ||
						alEq(op0, alSym("or")) ||
						alEq(op0, alSym("and")) ||
						alEq(op0, alSym("mul"))) &&
					alTruthy(xaBeX64AvxSameOpP(alTail(ts), op0, nil, nodes))) {
					comm := (!(alEq(op0, alSym("sub"))))
					ch := xaBeX64AvxBinChildren(ts, comm, nodes)
					return xaBeX64AvxUnifyWl(
						alCons(alCons(alSym("visit"), alHead(ch)), alCons(alCons(alSym("visit"), alTail(ch)), alCons(alCons(alSym("build"), []any{ts, alSym("bin"), op0, nil, alHead(ch), alTail(ch)}), rest))),
						memo,
						tdagRev,
						ivM,
						ivRev,
						icM,
						icRev,
						u,
						nodes,
						rmasks,
						affs,
						ivs,
						stateM,
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Extract operand `idx` from every DAG node in `ts`.
// local
func xaBeX64AvxNthChild(ts any, idx any, nodes any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		return xaBeX64AvxNthChild(alTail(ts), idx, nodes, alCons(nth(idx, alVecRef(nodes, alHead(ts))), acc))
	}
}

// True when every IV register in `ivs` appears as the base of at least one `iv-vec` in `iv-vecs`.
// local
func xaBeX64AvxAllIvsUsedP(ivs any, ivVecs any) any {
	if (ivs == nil) {
		return true
	} else if alTruthy(xaBeX64AvxIvInVecsP(alHead(alHead(ivs)), ivVecs)) {
		return xaBeX64AvxAllIvsUsedP(alTail(ivs), ivVecs)
	} else {
		return nil
	}
}

// True when GPR `r` appears as the base of any entry in `iv-vecs`.
// local
func xaBeX64AvxIvInVecsP(r any, ivVecs any) any {
	if (ivVecs == nil) {
		return nil
	} else if (nth(0, alHead(ivVecs)) == r) {
		return true
	} else {
		return xaBeX64AvxIvInVecsP(r, alTail(ivVecs))
	}
}

// Collect initial worklist `(visit ts)` for all reduction accumulators.
// local
func xaBeX64AvxInitWl(accs any, acc any) any {
	if (accs == nil) {
		return reverse(acc)
	} else {
		return xaBeX64AvxInitWl(alTail(accs), alCons(alCons(alSym("visit"), nth(2, alHead(accs))), acc))
	}
}

// Map each accumulator `(r rop ts)` to `(list r rop (get memo ts))`.
// local
func xaBeX64AvxAccRoots(accs any, memo any, acc any) any {
	if (accs == nil) {
		return reverse(acc)
	} else {
		a := alHead(accs)
		return xaBeX64AvxAccRoots(
			alTail(accs),
			memo,
			alCons([]any{nth(0, a), nth(1, a), alGet(memo, nth(2, a))}, acc),
		)
	}
}

// Allocate a `vec` of length `n` filled with `v` (Stage-0 safe).
// local
func xaBeX64AvxMkvec(n int64, v any, acc any) any {
	if (n <= 0) {
		return xaAirListToVec(acc)
	} else {
		return xaBeX64AvxMkvec(alWrap((n - 1)), v, alCons(v, acc))
	}
}

// Analyze candidate counted loop `(latch, exit-live)` into a SIMD vectorization plan, or nil if ineligible.
// Returns `(list tdag iv-vecs inv-consts acc-roots ivs u def-m use-m)`.
func xaBeX64AvxAnalyze(latch any, exitLive any) any {
	kind := nth(0, latch)
	cnt := nth(1, latch)
	limR := func() any { if alEq(kind, alSym("jl-r")) { return nth(3, latch) }; return nil }()
	copyR := nth(5, latch)
	body := nth(4, latch)
	init := xaBeX64AvxInitSym(0, nil, nil, map[any]any{})
	sym := xaBeX64AvxSymLoop(body, nth(0, init), nth(1, init), 0, 0, cnt, limR)
	if (sym == nil) {
		return nil
	} else {
		env := nth(0, sym)
		nodes := nth(1, sym)
		defM := nth(2, sym)
		useM := nth(3, sym)
		cBit := func() any { if (copyR >= 0) { return alWrap(alShl(1, copyR)) }; return 0 }()
		cBad := ((copyR >= 0) && (!((useM & cBit) == 0)))
		lmR := func() any { if alEq(kind, alSym("jl-m")) { return alTail(nth(3, latch)) }; return -1 }()
		lmBad := ((lmR >= 0) && (!((((defM | useM) | (exitLive & 65535)) & alWrap(alShl(1, lmR))) == 0)))
		effExit := ((exitLive & 65535) & (65535 ^ cBit))
		stateM := (defM & (useM | effExit))
		invM := (useM & (65535 ^ defM))
		nn := alLen(nodes)
		if (alTruthy(cBad) || alTruthy(lmBad) || (stateM == 0) || (nn < 17)) {
			return nil
		} else {
			rmasks := xaBeX64AvxRegMasks(nodes, 0, nn, nil)
			affs := xaBeX64AvxAffTbl(nodes, 0, nn, invM, xaBeX64AvxMkvec(nn, nil, nil))
			cls := xaBeX64AvxClassifyLoop(0, stateM, env, nodes, rmasks, affs, nil, nil, 0, 0)
			if ((cls == nil) || (!(alTruthy(xaBeX64AvxAccsCleanP(nth(1, cls), rmasks, nth(2, cls)))))) {
				return nil
			} else {
				ivs := nth(0, cls)
				accs := nth(1, cls)
				u := nth(3, cls)
				uni := xaBeX64AvxUnifyWl(
					xaBeX64AvxInitWl(accs, nil),
					map[any]any{},
					nil,
					map[any]any{},
					nil,
					map[any]any{},
					nil,
					u,
					nodes,
					rmasks,
					affs,
					ivs,
					stateM,
				)
				if ((uni == nil) || (!(alTruthy(xaBeX64AvxAllIvsUsedP(ivs, nth(1, uni)))))) {
					return nil
				} else {
					tdag := nth(0, uni)
					ivVecs := nth(1, uni)
					invConsts := nth(2, uni)
					accRoots := xaBeX64AvxAccRoots(accs, nth(3, uni), nil)
					if (alLen(tdag) < 2) {
						return nil
					} else {
						return []any{tdag, ivVecs, invConsts, accRoots, ivs, u, defM, useM}
					}
				}
			}
		}
	}
}

// Count how many branches or label references (`5/6/7/8/9/15/16/47`) in `ir` target label `lh`.
func xaBeX64LfCountRefs(ir any, lh any, n int64) int64 {
	if (ir == nil) {
		return n
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		hit := func() any {
			if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) {
				return alEqual(nth(2, ins), lh)
			} else if ((op == 7) || (op == 8) || (op == 9) || (op == 47)) {
				return alEqual(nth(1, ins), lh)
			} else {
				return nil
			}
		}()
		return xaBeX64LfCountRefs(
			alTail(ir),
			lh,
			func() any { if alTruthy(hit) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// True when reversed prefix `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` via `(1 idx-r cnt) (36 idx-r 3)`.
// local
func xaBeX64LfPreIdxOkP(acc any, cnt any, idxR any) any {
	if (acc == nil) {
		return nil
	} else {
		ins := alHead(acc)
		op := alHead(ins)
		if ((op == 51) ||
			(op == 191) ||
			(op == 5) ||
			(op == 6) ||
			(op == 10) ||
			(op == 22) ||
			(op == 28) ||
			(op == 263) ||
			(((op == 1) || (op == 4)) && (!(nth(1, ins) == idxR)) && (!(nth(1, ins) == cnt)))) {
			return xaBeX64LfPreIdxOkP(alTail(acc), cnt, idxR)
		} else if ((op == 36) && (nth(1, ins) == idxR) && (nth(2, ins) == 3) && pairp(alTail(acc))) {
			p := alHead(alTail(acc))
			return ((alHead(p) == 1) && (nth(1, p) == idxR) && (nth(2, p) == cnt))
		} else {
			return nil
		}
	}
}

// Return `(cons read-mask write-mask)` for pure 64-bit register ALU instructions (forbidding rsp/rbp writes), else nil.
// local
func xaBeX64LfAluRw(ins any) any {
	op := alHead(ins)
	if (op == 1) {
		d := nth(1, ins)
		s := nth(2, ins)
		if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
			return nil
		} else {
			return alCons(alWrap(alShl(1, s)), alWrap(alShl(1, d)))
		}
	} else if (op == 4) {
		d := nth(1, ins)
		if ((d == 4) || (d == 5)) {
			return nil
		} else {
			return alCons(0, alWrap(alShl(1, d)))
		}
	} else if ((op == 11) || (op == 12) || (op == 34) || (op == 35) || (op == 36) || (op == 183)) {
		d := nth(1, ins)
		if ((d == 4) || (d == 5)) {
			return nil
		} else {
			return alCons(alWrap(alShl(1, d)), alWrap(alShl(1, d)))
		}
	} else if (op == 14) {
		d := nth(1, ins)
		s := nth(2, ins)
		if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
			return nil
		} else {
			return alCons(alWrap(alShl(1, s)), alWrap(alShl(1, d)))
		}
	} else if ((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27) || (op == 37)) {
		d := nth(1, ins)
		s := nth(2, ins)
		if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
			return nil
		} else {
			return alCons((alWrap(alShl(1, d)) | alWrap(alShl(1, s))), alWrap(alShl(1, d)))
		}
	} else if (op == 148) {
		d := nth(1, ins)
		b := nth(2, ins)
		x := nth(3, ins)
		if ((d == 4) || (d == 5) || (b == 4) || (b == 5) || (x == 4) || (x == 5)) {
			return nil
		} else {
			return alCons((alWrap(alShl(1, b)) | alWrap(alShl(1, x))), alWrap(alShl(1, d)))
		}
	} else if (op == 163) {
		d := nth(1, ins)
		s := nth(2, ins)
		if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) {
			return nil
		} else {
			return alCons(func() any { if (d == s) { return 0 }; return (alWrap(alShl(1, d)) | alWrap(alShl(1, s))) }(), alWrap(alShl(1, d)))
		}
	} else {
		return nil
	}
}

// Compute `(list live-in-mask read-mask write-mask)` for a pure-ALU sequence `xs`, or nil if any op is non-ALU.
// local
func xaBeX64LfSeqRw(xs any, lin any, rm any, wm any) any {
	if (xs == nil) {
		return []any{lin, rm, wm}
	} else {
		rw := xaBeX64LfAluRw(alHead(xs))
		if (rw == nil) {
			return nil
		} else {
			r := alHead(rw)
			w := alTail(rw)
			return xaBeX64LfSeqRw(alTail(xs), (lin | (r & (wm ^ -1))), (rm | r), (wm | w))
		}
	}
}

// Sink flag-free `lea d, [cnt + k]` past non-`lea` pure-ALU ops that neither read/write `d` nor write `cnt`.
// local
func xaBeX64LfSink1(ins any, xs any, cnt any, moved any, acc any) any {
	d := nth(1, ins)
	dm := alWrap(alShl(1, d))
	dwm := (dm | alWrap(alShl(1, cnt)))
	if (xs == nil) {
		return alCons(moved, reverse(alCons(ins, acc)))
	} else {
		nxt := alHead(xs)
		rw := func() any { if (alHead(nxt) == 14) { return nil }; return xaBeX64LfAluRw(nxt) }()
		if ((!(rw == nil)) && ((alHead(rw) & dm) == 0) && ((alTail(rw) & dwm) == 0)) {
			return xaBeX64LfSink1(ins, alTail(xs), cnt, true, alCons(nxt, acc))
		} else {
			return alCons(moved, xaRevPrepend(alCons(ins, acc), xs))
		}
	}
}

// Re-pair scheduler-hoisted `lea d, [cnt + 64/128/192/256]` or `add cnt, 32/256` with adjacent `sar`/`187`/latch ops.
// local
func xaBeX64LfNormLeas(xs any, cnt any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		hoistP := alOr(
			alAnd(
				(op == 14),
				func() any {
					return alAnd(
						(nth(2, ins) == cnt),
						func() any {
							return func() any {
								d := nth(1, ins)
								k := nth(3, ins)
								return (((d == cnt) && ((k == 256) || (k == 32))) ||
									((!(d == cnt)) && ((k == 64) || (k == 128) || (k == 192))))
							}()
						},
					)
				},
			),
			func() any {
				return ((op == 11) &&
					(nth(1, ins) == cnt) &&
					numberp(nth(2, ins)) &&
					((nth(2, ins) == 256) || (nth(2, ins) == 32)))
			},
		)
		if alTruthy(hoistP) {
			sr := xaBeX64LfSink1(ins, r1, cnt, nil, nil)
			if alTruthy(alHead(sr)) {
				return xaBeX64LfNormLeas(alTail(sr), cnt, acc)
			} else {
				return xaBeX64LfNormLeas(r1, cnt, alCons(ins, acc))
			}
		} else {
			return xaBeX64LfNormLeas(r1, cnt, alCons(ins, acc))
		}
	}
}

// Match a 4-lane load-fold latch at the tail of `orig-rev`: `(step) [untag] (cmp cnt lim) (5/6 "l" lh)`.
// local
func xaBeX64LfMatchLatch(origRev any, acc any) any {
	jcc := alHead(origRev)
	r0 := alTail(origRev)
	if ((r0 == nil) || (!(((alHead(jcc) == 5) || (alHead(jcc) == 6)) && alEqual(nth(1, jcc), "l")))) {
		return nil
	} else {
		cmp := alHead(r0)
		cop := alHead(cmp)
		r1Raw := alTail(r0)
		cm := func() any {
			if ((cop == 22) &&
				(!(nth(1, cmp) == nth(2, cmp))) &&
				(!(nth(1, cmp) == 4)) &&
				(!(nth(1, cmp) == 5)) &&
				(!(nth(2, cmp) == 4)) &&
				(!(nth(2, cmp) == 5))) {
				return []any{alSym("jl-r"), nth(1, cmp), nth(2, cmp)}
			} else if ((cop == 10) && (!(nth(1, cmp) == 4)) && (!(nth(1, cmp) == 5))) {
				return []any{alSym("jl-i"), nth(1, cmp), nth(2, cmp)}
			} else {
				return nil
			}
		}()
		if ((cm == nil) || (r1Raw == nil)) {
			return nil
		} else {
			kind := nth(0, cm)
			cnt := nth(1, cm)
			lim := nth(2, cm)
			r1 := reverse(xaBeX64LfNormLeas(reverse(r1Raw), cnt, nil))
			i0 := alHead(r1)
			hasU := alAnd(
				(alHead(i0) == 36),
				func() any {
					return alAnd(
						(nth(2, i0) == 3),
						func() any {
							return alAnd(
								pairp(alTail(r1)),
								func() any {
									return func() any {
										p := alHead(alTail(r1))
										return ((alHead(p) == 1) &&
											(nth(1, p) == nth(1, i0)) &&
											(nth(2, p) == cnt) &&
											(!(nth(1, i0) == cnt)) &&
											(!(nth(1, i0) == 4)) &&
											(!(nth(1, i0) == 5)))
									}()
								},
							)
						},
					)
				},
			)
			idxR := func() any { if alTruthy(hasU) { return nth(1, i0) }; return -1 }()
			r2 := func() any { if alTruthy(hasU) { return alTail(alTail(r1)) }; return r1 }()
			if ((r2 == nil) || (alTruthy(hasU) && (!(alTruthy(xaBeX64LfPreIdxOkP(acc, cnt, idxR)))))) {
				return nil
			} else {
				st := alHead(r2)
				sop := alHead(st)
				step := func() any {
					if ((sop == 14) && (nth(1, st) == cnt) && (nth(2, st) == cnt)) {
						return nth(3, st)
					} else if ((sop == 11) && (nth(1, st) == cnt)) {
						return nth(2, st)
					} else {
						return 0
					}
				}()
				if ((step == 256) || ((!alTruthy(hasU)) && (step == 32))) {
					return []any{kind, cnt, lim, idxR, step, reverse(alTail(r2))}
				} else {
					return nil
				}
			}
		}
	}
}

// Match the header load of lane `j` (`0..3`) at the front of `xs`, returning `(list dst base disp ix rest)` or nil.
// local
func xaBeX64LfLaneHdr(xs any, j int64, step int64, cnt any, idxR any) any {
	if (pairp(xs) && ((alHead(alHead(xs)) == 51) || (alHead(alHead(xs)) == 191))) {
		return xaBeX64LfLaneHdr(alTail(xs), j, step, cnt, idxR)
	} else if (step == 32) {
		if (xs == nil) {
			return nil
		} else {
			i0 := alHead(xs)
			if ((alHead(i0) == 187) && (nth(3, i0) == cnt)) {
				return []any{nth(1, i0), nth(2, i0), alWrap((xaBeX64AvxImm4(i0) - alWrap((8 * j)))), -1, alTail(xs)}
			} else {
				return nil
			}
		}
	} else if ((j == 0) && (idxR >= 0)) {
		if (xs == nil) {
			return nil
		} else {
			i0 := alHead(xs)
			if ((alHead(i0) == 187) && (nth(3, i0) == idxR)) {
				return []any{nth(1, i0), nth(2, i0), xaBeX64AvxImm4(i0), idxR, alTail(xs)}
			} else {
				return nil
			}
		}
	} else if ((xs == nil) || (alTail(xs) == nil) || (alTail(alTail(xs)) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		i2 := nth(2, xs)
		o0 := alHead(i0)
		ix := func() any {
			if (j == 0) {
				if ((o0 == 1) && (nth(2, i0) == cnt)) {
					return nth(1, i0)
				} else {
					return -1
				}
			} else if ((o0 == 14) && (nth(2, i0) == cnt) && (nth(3, i0) == alWrap((64 * j)))) {
				return nth(1, i0)
			} else {
				return -1
			}
		}()
		if ((ix >= 0) &&
			(!(ix == 4)) &&
			(!(ix == 5)) &&
			(!(ix == cnt)) &&
			(alHead(i1) == 36) &&
			(nth(1, i1) == ix) &&
			(nth(2, i1) == 3) &&
			(alHead(i2) == 187) &&
			(nth(3, i2) == ix)) {
			return []any{nth(1, i2), nth(2, i2), xaBeX64AvxImm4(i2), ix, alTail(alTail(alTail(xs)))}
		} else {
			return nil
		}
	}
}

// Return explicit 5th-operand displacement of `(187 dst base idx [disp])` (0 when omitted).
// local
func xaBeX64AvxImm4(ins any) any {
	if pairp(alTail(alTail(alTail(alTail(ins))))) {
		return nth(4, ins)
	} else {
		return 0
	}
}

// Scan forward in `xs` collecting one lane's instructions until the next lane header `j+1` (or end when `j=3`).
// local
func xaBeX64LfTakeLane(xs any, j int64, step int64, cnt any, idxR any, acc any) any {
	if (xs == nil) {
		if (j == 3) {
			return alCons(reverse(acc), nil)
		} else {
			return nil
		}
	} else if ((j < 3) && (!(xaBeX64LfLaneHdr(xs, alWrap((j + 1)), step, cnt, idxR) == nil))) {
		return alCons(reverse(acc), xs)
	} else if (xaBeX64LfAluRw(alHead(xs)) == nil) {
		return nil
	} else {
		return xaBeX64LfTakeLane(alTail(xs), j, step, cnt, idxR, alCons(alHead(xs), acc))
	}
}

// Split a 4-lane contiguous u64 load loop body into `(list dst base disp idx-mask lane0)` when all 4 lanes match.
// local
func xaBeX64LfSplitLanes(body any, step int64, cnt any, idxR any) any {
	h0 := xaBeX64LfLaneHdr(body, 0, step, cnt, idxR)
	if (h0 == nil) {
		return nil
	} else {
		dst := nth(0, h0)
		base := nth(1, h0)
		disp := nth(2, h0)
		ix0 := nth(3, h0)
		t0 := xaBeX64LfTakeLane(nth(4, h0), 0, step, cnt, idxR, nil)
		if ((t0 == nil) ||
			(base == 4) ||
			(base == 5) ||
			(base == cnt) ||
			(dst == 4) ||
			(dst == 5) ||
			(dst == base) ||
			(dst == cnt) ||
			(!alTruthy(xaBeX64I32Fits(disp)))) {
			return nil
		} else {
			l0 := alHead(t0)
			h1 := xaBeX64LfLaneHdr(alTail(t0), 1, step, cnt, idxR)
			t1 := func() any { if (h1 == nil) { return nil }; return xaBeX64LfTakeLane(nth(4, h1), 1, step, cnt, idxR, nil) }()
			h2 := func() any { if (t1 == nil) { return nil }; return xaBeX64LfLaneHdr(alTail(t1), 2, step, cnt, idxR) }()
			t2 := func() any { if (h2 == nil) { return nil }; return xaBeX64LfTakeLane(nth(4, h2), 2, step, cnt, idxR, nil) }()
			h3 := func() any { if (t2 == nil) { return nil }; return xaBeX64LfLaneHdr(alTail(t2), 3, step, cnt, idxR) }()
			t3 := func() any { if (h3 == nil) { return nil }; return xaBeX64LfTakeLane(nth(4, h3), 3, step, cnt, idxR, nil) }()
			if ((t3 == nil) ||
				(!(alTail(t3) == nil)) ||
				(!((nth(0, h1) == dst) && (nth(1, h1) == base) && (nth(2, h1) == disp))) ||
				(!((nth(0, h2) == dst) && (nth(1, h2) == base) && (nth(2, h2) == disp))) ||
				(!((nth(0, h3) == dst) && (nth(1, h3) == base) && (nth(2, h3) == disp))) ||
				(!(alEqual(l0, alHead(t1)) && alEqual(l0, alHead(t2)) && alEqual(l0, alHead(t3))))) {
				return nil
			} else {
				ixm := (func() any { if (ix0 >= 0) { return alWrap(alShl(1, ix0)) }; return 0 }() | (func() any { if (nth(3, h1) >= 0) { return alWrap(alShl(1, nth(3, h1))) }; return 0 }() | (func() any { if (nth(3, h2) >= 0) { return alWrap(alShl(1, nth(3, h2))) }; return 0 }() | func() any { if (nth(3, h3) >= 0) { return alWrap(alShl(1, nth(3, h3))) }; return 0 }())))
				return []any{dst, base, disp, ixm, l0}
			}
		}
	}
}

// Intern invariant `(tag . val)` into `inv-m`/`inv-rev` and append `('inv idx)` to reversed `nodes`.
// local
func xaBeX64LfInv(ck any, nodes any, nn any, invM any, invRev any) any {
	hit := alGet(invM, ck)
	if (!(hit == nil)) {
		return []any{alTail(hit), nodes, nn, invM, invRev}
	} else {
		idx := alLen(invM)
		return []any{
			nn,
			alCons([]any{alSym("inv"), idx}, nodes),
			alWrap((nn + 1)),
			alPut(invM, ck, alCons(idx, nn)),
			alCons(ck, invRev),
		}
	}
}

// Resolve source register `r` in `prep` DAG: either already computed in `env` or strictly loop-invariant (`not in lane-wmask`).
// local
func xaBeX64LfSrc(r any, env any, laneWmask any, nodes any, nn any, invM any, invRev any) any {
	if alHas(env, r) {
		return []any{alGet(env, r), nodes, nn, invM, invRev}
	} else if ((!(r == 4)) && (!(r == 5)) && ((laneWmask & alWrap(alShl(1, r))) == 0)) {
		return xaBeX64LfInv(alCons(alSym("reg"), r), nodes, nn, invM, invRev)
	} else {
		return nil
	}
}

// Build the longest pure-ALU `prep` DAG prefix of `lane`, stopping at the first loop-carried `fold` instruction.
// local
func xaBeX64LfBuildPrep(xs any, laneWmask any, env any, nodes any, nn any, invM any, invRev any, pwm any, hasMul any) any {
	if (xs == nil) {
		return []any{nil, env, nodes, invRev, pwm, hasMul}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 1) {
			sr := xaBeX64LfSrc(nth(2, ins), env, laneWmask, nodes, nn, invM, invRev)
			if (sr == nil) {
				return []any{xs, env, nodes, invRev, pwm, hasMul}
			} else {
				return xaBeX64LfBuildPrep(
					r1,
					laneWmask,
					alPut(env, nth(1, ins), nth(0, sr)),
					nth(1, sr),
					nth(2, sr),
					nth(3, sr),
					nth(4, sr),
					(pwm | alWrap(alShl(1, nth(1, ins)))),
					hasMul,
				)
			}
		} else if (op == 4) {
			k := nth(2, ins)
			if (!(numberp(k) && (!f64p(k)))) {
				return []any{xs, env, nodes, invRev, pwm, hasMul}
			} else {
				ir := xaBeX64LfInv(alCons(alSym("imm"), k), nodes, nn, invM, invRev)
				return xaBeX64LfBuildPrep(
					r1,
					laneWmask,
					alPut(env, nth(1, ins), nth(0, ir)),
					nth(1, ir),
					nth(2, ir),
					nth(3, ir),
					nth(4, ir),
					(pwm | alWrap(alShl(1, nth(1, ins)))),
					hasMul,
				)
			}
		} else if ((op == 163) && (nth(1, ins) == nth(2, ins))) {
			ir := xaBeX64LfInv(alCons(alSym("imm"), 0), nodes, nn, invM, invRev)
			return xaBeX64LfBuildPrep(
				r1,
				laneWmask,
				alPut(env, nth(1, ins), nth(0, ir)),
				nth(1, ir),
				nth(2, ir),
				nth(3, ir),
				nth(4, ir),
				(pwm | alWrap(alShl(1, nth(1, ins)))),
				hasMul,
			)
		} else if ((op == 11) || (op == 12) || (op == 14)) {
			d := nth(1, ins)
			s := func() any { if (op == 14) { return nth(2, ins) }; return d }()
			k := func() any { if (op == 14) { return nth(3, ins) }; return nth(2, ins) }()
			sr := func() any { if (numberp(k) && (!f64p(k))) { return xaBeX64LfSrc(s, env, laneWmask, nodes, nn, invM, invRev) }; return nil }()
			if (sr == nil) {
				return []any{xs, env, nodes, invRev, pwm, hasMul}
			} else if (k == 0) {
				return xaBeX64LfBuildPrep(
					r1,
					laneWmask,
					alPut(env, d, nth(0, sr)),
					nth(1, sr),
					nth(2, sr),
					nth(3, sr),
					nth(4, sr),
					(pwm | alWrap(alShl(1, d))),
					hasMul,
				)
			} else {
				ir := xaBeX64LfInv(alCons(alSym("imm"), k), nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr))
				bop := func() any { if (op == 12) { return alSym("sub") }; return alSym("add") }()
				nd := []any{alSym("bin"), bop, nth(0, sr), nth(0, ir)}
				return xaBeX64LfBuildPrep(
					r1,
					laneWmask,
					alPut(env, d, nth(2, ir)),
					alCons(nd, nth(1, ir)),
					alWrap((nth(2, ir) + 1)),
					nth(3, ir),
					nth(4, ir),
					(pwm | alWrap(alShl(1, d))),
					hasMul,
				)
			}
		} else if ((op == 34) || (op == 35) || (op == 183)) {
			d := nth(1, ins)
			k := nth(2, ins)
			sr := func() any { if ((k >= 1) && (k <= 63)) { return xaBeX64LfSrc(d, env, laneWmask, nodes, nn, invM, invRev) }; return nil }()
			if (sr == nil) {
				return []any{xs, env, nodes, invRev, pwm, hasMul}
			} else {
				nd := []any{
					alSym("sh"),
					func() any {
						__xar_case_k := op
						switch __xar_case_k {
						case 34:
							return alSym("shl")
						case 35:
							return alSym("shr")
						default:
							return alSym("ror")
						}
					}(),
					nth(0, sr),
					k,
				}
				return xaBeX64LfBuildPrep(
					r1,
					laneWmask,
					alPut(env, d, nth(2, sr)),
					alCons(nd, nth(1, sr)),
					alWrap((nth(2, sr) + 1)),
					nth(3, sr),
					nth(4, sr),
					(pwm | alWrap(alShl(1, d))),
					hasMul,
				)
			}
		} else if ((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27) || (op == 37)) {
			d := nth(1, ins)
			s := nth(2, ins)
			sa := xaBeX64LfSrc(d, env, laneWmask, nodes, nn, invM, invRev)
			sb := func() any { if (sa == nil) { return nil }; return xaBeX64LfSrc(s, env, laneWmask, nth(1, sa), nth(2, sa), nth(3, sa), nth(4, sa)) }()
			if (sb == nil) {
				return []any{xs, env, nodes, invRev, pwm, hasMul}
			} else {
				nd := []any{
					alSym("bin"),
					func() any {
						__xar_case_k := op
						switch __xar_case_k {
						case 23:
							return alSym("add")
						case 24:
							return alSym("sub")
						case 25:
							return alSym("or")
						case 26:
							return alSym("and")
						case 27:
							return alSym("xor")
						default:
							return alSym("mul")
						}
					}(),
					nth(0, sa),
					nth(0, sb),
				}
				return xaBeX64LfBuildPrep(
					r1,
					laneWmask,
					alPut(env, d, nth(2, sb)),
					alCons(nd, nth(1, sb)),
					alWrap((nth(2, sb) + 1)),
					nth(3, sb),
					nth(4, sb),
					(pwm | alWrap(alShl(1, d))),
					alOr(hasMul, func() any { return (op == 37) }),
				)
			}
		} else {
			return []any{xs, env, nodes, invRev, pwm, hasMul}
		}
	}
}

// Return the sole bit index (`0..15`) when 16-bit mask `m` is a power of two, else `-1`.
// local
func xaBeX64LfSingleBit(m int64, i int64) int64 {
	if ((m <= 0) || (!((m & alWrap((m - 1))) == 0))) {
		return -1
	} else if (!((m & alWrap(alShl(1, i))) == 0)) {
		return i
	} else {
		return xaBeX64LfSingleBit(m, alWrap((i + 1)))
	}
}

// Analyze a single-block counted loop for 4-lane AVX2 u64 load-prep + serial scalar fold; returns plan list or nil.
func xaBeX64LfAnalyze(origRev any, acc any, entryLive any, exitLive any, refCnt int64) any {
	if ((!(refCnt == 1)) || (!((entryLive & 65536) == 0)) || (!((exitLive & 65536) == 0))) {
		return nil
	} else {
		lm := xaBeX64LfMatchLatch(origRev, acc)
		if (lm == nil) {
			return nil
		} else {
			kind := nth(0, lm)
			cnt := nth(1, lm)
			lim := nth(2, lm)
			idxR := nth(3, lm)
			step := nth(4, lm)
			sp := xaBeX64LfSplitLanes(nth(5, lm), step, cnt, idxR)
			if (sp == nil) {
				return nil
			} else {
				dst := nth(0, sp)
				base := nth(1, sp)
				disp := nth(2, sp)
				ixm := nth(3, sp)
				lane0 := nth(4, sp)
				lrw := xaBeX64LfSeqRw(lane0, 0, 0, 0)
				if (lrw == nil) {
					return nil
				} else {
					laneWm := (nth(2, lrw) | (ixm | alWrap(alShl(1, dst))))
					limM := func() any { if alEq(kind, alSym("jl-r")) { return alWrap(alShl(1, lim)) }; return 0 }()
					fixM := (alWrap(alShl(1, base)) | (alWrap(alShl(1, cnt)) | limM))
					if (!((laneWm & fixM) == 0)) {
						return nil
					} else {
						nonInvWm := (laneWm | (alWrap(alShl(1, cnt)) | func() any { if (idxR >= 0) { return alWrap(alShl(1, idxR)) }; return 0 }()))
						pr := xaBeX64LfBuildPrep(
							lane0,
							nonInvWm,
							alPut(map[any]any{}, dst, 0),
							[]any{[]any{alSym("ld")}},
							1,
							map[any]any{},
							nil,
							(ixm | alWrap(alShl(1, dst))),
							nil,
						)
						fold := nth(0, pr)
						env := nth(1, pr)
						nodesRev := nth(2, pr)
						invRev := nth(3, pr)
						pwm := nth(4, pr)
						hasMul := nth(5, pr)
						frw := func() any { if ((!alTruthy(hasMul)) || (fold == nil)) { return nil }; return xaBeX64LfSeqRw(fold, 0, 0, 0) }()
						if (frw == nil) {
							return nil
						} else {
							flin := nth(0, frw)
							fwm := nth(2, frw)
							kOut := xaBeX64LfSingleBit((pwm & flin), 0)
							deadPm := (pwm & ((func() any { if (kOut >= 0) { return alWrap(alShl(1, kOut)) }; return 0 }() | func() any { if (idxR >= 0) { return alWrap(alShl(1, idxR)) }; return 0 }()) ^ -1))
							invConsts := reverse(invRev)
							invRm := xaBeX64AvxInvRegMask(invConsts, 0)
							if ((kOut < 0) ||
								(!(alHas(env, kOut))) ||
								(!((deadPm & exitLive) == 0)) ||
								(!((fwm & invRm) == 0))) {
								return nil
							} else {
								return []any{
									kind,
									cnt,
									lim,
									idxR,
									step,
									base,
									disp,
									xaAirListToVec(reverse(nodesRev)),
									invConsts,
									kOut,
									alGet(env, kOut),
									fold,
									laneWm,
									nth(1, lrw),
									invRm,
									dst,
									lane0,
								}
							}
						}
					}
				}
			}
		}
	}
}

// Validate arity, register bounds, and imm8/lane bounds for 256-bit AVX2 integer & VEX.128 vmovq MIR opcodes 249..260.
func xaBeX64ChkAvx2IntOk(op any, ins any) any {
	return alAnd(
		xaProperListP(ins),
		func() any {
			return alAnd(
				(xaListLen(ins) == func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case 256, 259, 260:
						return 3
					case 257:
						return 5
					default:
						return 4
					}
				}()),
				func() any {
					return alAnd(
						xaBeX64ChkRegP(nth(1, ins)),
						func() any {
							return alAnd(
								xaBeX64ChkRegP(nth(2, ins)),
								func() any {
									return func() any {
										__xar_case_k := op
										switch __xar_case_k {
										case 249, 250, 251, 252, 264:
											return xaBeX64ChkRegP(nth(3, ins))
										case 253, 254, 255, 265:
											return (numberp(nth(3, ins)) && (!(f64p(nth(3, ins)))) && (nth(3, ins) >= 0) && (nth(3, ins) <= 255))
										case 257:
											return alAnd(
												xaBeX64ChkRegP(nth(3, ins)),
												func() any {
													return (numberp(nth(4, ins)) && (!(f64p(nth(4, ins)))) && ((nth(4, ins) == 0) || (nth(4, ins) == 1)))
												},
											)
										case 258:
											return (numberp(nth(3, ins)) && (!(f64p(nth(3, ins)))) && ((nth(3, ins) == 0) || (nth(3, ins) == 1)))
										default:
											return true
										}
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Peel up to 2 trailing `cnt`-copy / `cnt>>3` setup ops from reversed latch tail `r`; returns `(list idx-r copy-r rem)`.
// local
func xaBeX64StPeelTail(r any, cnt any, idxR any, copyR any, n int64) any {
	if ((r == nil) || (n <= 0)) {
		return []any{idxR, copyR, r}
	} else {
		i0 := alHead(r)
		op0 := alHead(i0)
		if ((idxR < 0) &&
			(op0 == 36) &&
			(nth(2, i0) == 3) &&
			pairp(alTail(r)) &&
			alTruthy(func() any {
				p := alHead(alTail(r))
				ir := nth(1, i0)
				return ((alHead(p) == 1) &&
					(nth(1, p) == ir) &&
					(!(ir == cnt)) &&
					(!(ir == 4)) &&
					(!(ir == 5)) &&
					(!(ir == copyR)) &&
					((nth(2, p) == cnt) || ((copyR >= 0) && (nth(2, p) == copyR))))
			}())) {
			return xaBeX64StPeelTail(alTail(alTail(r)), cnt, nth(1, i0), copyR, alWrap((n - 1)))
		} else if ((copyR < 0) &&
			(op0 == 1) &&
			(nth(2, i0) == cnt) &&
			alTruthy(func() any {
				cr := nth(1, i0)
				return ((!(cr == cnt)) && (!(cr == 4)) && (!(cr == 5)) && (!(cr == idxR)))
			}())) {
			return xaBeX64StPeelTail(alTail(r), cnt, idxR, nth(1, i0), alWrap((n - 1)))
		} else {
			return []any{idxR, copyR, r}
		}
	}
}

// Verify reversed preheader `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` and/or `copy-r = cnt`.
// local
func xaBeX64StPreOkP(acc any, cnt any, idxR any, copyR any, limR any) any {
	if ((idxR < 0) && (copyR < 0)) {
		return true
	} else if (acc == nil) {
		return nil
	} else {
		i0 := alHead(acc)
		op0 := alHead(i0)
		if (alTruthy(func() any {
				__xar_case_k := op0
				switch __xar_case_k {
				case 5, 6, 10, 22, 28, 263, 51, 191:
					return true
				default:
					return nil
				}
			}()) ||
			((limR >= 0) && (op0 == 2) && (nth(1, i0) == limR) && (nth(2, i0) == 5))) {
			return xaBeX64StPreOkP(alTail(acc), cnt, idxR, copyR, limR)
		} else if ((idxR >= 0) &&
			(op0 == 36) &&
			(nth(1, i0) == idxR) &&
			(nth(2, i0) == 3) &&
			pairp(alTail(acc)) &&
			alTruthy(func() any {
				p := alHead(alTail(acc))
				return ((alHead(p) == 1) &&
					(nth(1, p) == idxR) &&
					((nth(2, p) == cnt) || ((copyR >= 0) && (nth(2, p) == copyR))))
			}())) {
			return xaBeX64StPreOkP(alTail(alTail(acc)), cnt, -1, copyR, limR)
		} else if ((copyR >= 0) && (op0 == 1) && (nth(1, i0) == copyR) && (nth(2, i0) == cnt)) {
			return xaBeX64StPreOkP(alTail(acc), cnt, idxR, -1, limR)
		} else {
			return nil
		}
	}
}

// Match a bottom-tested `jl-r`/`jl-m`/`jl-i` latch for Mode 5; returns `(list kind cnt lim idx-r copy-r body-fwd)` or nil.
// local
func xaBeX64StMatchLatch(origRev any, acc any) any {
	jcc := alHead(origRev)
	r0 := alTail(origRev)
	if ((r0 == nil) || (!(((alHead(jcc) == 5) || (alHead(jcc) == 6)) && alEqual(nth(1, jcc), "l")))) {
		return nil
	} else {
		cmp := alHead(r0)
		cop := alHead(cmp)
		r1 := alTail(r0)
		cm := func() any {
			if ((cop == 22) &&
				(!(nth(1, cmp) == nth(2, cmp))) &&
				(!(nth(1, cmp) == 4)) &&
				(!(nth(1, cmp) == 5)) &&
				(!(nth(2, cmp) == 4)) &&
				(!(nth(2, cmp) == 5))) {
				cnt := nth(1, cmp)
				lr := nth(2, cmp)
				if (pairp(r1) &&
					(alHead(alHead(r1)) == 2) &&
					(nth(1, alHead(r1)) == lr) &&
					(nth(2, alHead(r1)) == 5) &&
					numberp(nth(3, alHead(r1))) &&
					(nth(3, alHead(r1)) < 0) &&
					(!(nth(3, alHead(r1)) == -8))) {
					return []any{alSym("jl-m"), cnt, alCons(nth(3, alHead(r1)), lr), alTail(r1)}
				} else {
					return []any{alSym("jl-r"), cnt, lr, r1}
				}
			} else if ((cop == 10) &&
				(!(nth(1, cmp) == 4)) &&
				(!(nth(1, cmp) == 5)) &&
				numberp(nth(2, cmp)) &&
				alTruthy(xaBeX64I32Fits(nth(2, cmp)))) {
				return []any{alSym("jl-i"), nth(1, cmp), nth(2, cmp), r1}
			} else {
				return nil
			}
		}()
		if (cm == nil) {
			return nil
		} else {
			kind := nth(0, cm)
			cnt := nth(1, cm)
			lim := nth(2, cm)
			limR := func() any { if alEq(kind, alSym("jl-m")) { return alTail(lim) }; return -1 }()
			pt := xaBeX64StPeelTail(nth(3, cm), cnt, -1, -1, 2)
			idxR := nth(0, pt)
			copyR := nth(1, pt)
			if (((limR < 0) || ((!(limR == idxR)) && (!(limR == copyR)))) &&
				alTruthy(xaBeX64StPreOkP(acc, cnt, idxR, copyR, limR))) {
				return []any{kind, cnt, lim, idxR, copyR, reverse(nth(2, pt))}
			} else {
				return nil
			}
		}
	}
}

// Fail-closed check proving raw scratch slot `off` is unconditionally overwritten in `xs` before any read/branch/call.
// local
func xaBeX64StSlotDeadP(xs any, off any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) || (op == 51) || (op == 191)) {
			return xaBeX64StSlotDeadP(alTail(xs), off, alWrap((fuel - 1)))
		} else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
			return true
		} else if ((op == 2) &&
			(nth(2, ins) == 5) &&
			((nth(3, ins) >= alWrap((off + 8))) || (alWrap((nth(3, ins) + 8)) <= off))) {
			return xaBeX64StSlotDeadP(alTail(xs), off, alWrap((fuel - 1)))
		} else if (alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case 1, 3, 4, 11, 12, 14, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37, 61, 62, 77, 142, 148, 163, 183:
					return true
				default:
					return nil
				}
			}()) &&
			(!(((op == 1) || (op == 14)) && (nth(2, ins) == 5))) &&
			(!((op == 148) && ((nth(2, ins) == 5) || (nth(3, ins) == 5))))) {
			return xaBeX64StSlotDeadP(alTail(xs), off, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Verify all scratch slots in `ws` are overwritten in `after` or strictly dead raw spills outside loop `lh`.
// local
func xaBeX64StSlotsDeadP(ws any, after any, irAll any, lh any, rawHi int64) any {
	if (ws == nil) {
		return true
	} else if (alTruthy(xaBeX64StSlotDeadP(after, alHead(ws), 12)) ||
		((rawHi < 0) && (alHead(ws) < rawHi) && alTruthy(xaBeX64StSlotOutOk(irAll, lh, alHead(ws), 0)))) {
		return xaBeX64StSlotsDeadP(alTail(ws), after, irAll, lh, rawHi)
	} else {
		return nil
	}
}

// Copy length-`n` vector `v` into a fresh `vec`.
// local
func xaBeX64AvxCopyVec(v any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaBeX64AvxCopyVec(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Symbolically execute one body instruction for Mode 5; state `s` = `(vec env st def-m use-m base tagged loads mid-env senv wslots)`.
// local
func xaBeX64StSymStep(ins any, s any, cnt any) any {
	op := alHead(ins)
	env := alVecRef(s, 0)
	st := alVecRef(s, 1)
	dm := alVecRef(s, 2)
	um := alVecRef(s, 3)
	base := alVecRef(s, 4)
	tgd := alVecRef(s, 5)
	lds := alVecRef(s, 6)
	menv := alVecRef(s, 7)
	senv := alVecRef(s, 8)
	wsl := alVecRef(s, 9)
	nodes := alHead(st)
	nn := alHead(alTail(st))
	if ((op == 51) || (op == 191)) {
		return s
	} else if (op == 1) {
		d := nth(1, ins)
		sr := nth(2, ins)
		if ((d == 4) || (d == 5) || (sr == 4) || (sr == 5)) {
			return nil
		} else {
			return []any{
				vecSet(env, d, alVecRef(env, sr)),
				st,
				(dm | alWrap(alShl(1, d))),
				xaBeX64AvxReadBit(sr, dm, um),
				base,
				tgd,
				lds,
				menv,
				senv,
				wsl,
			}
		}
	} else if (op == 3) {
		off := nth(2, ins)
		src := nth(3, ins)
		if ((!(nth(1, ins) == 5)) ||
			(off >= 0) ||
			(off == -8) ||
			(!((off & 7) == 0)) ||
			(src == 4) ||
			(src == 5)) {
			return nil
		} else {
			return []any{
				env,
				st,
				dm,
				xaBeX64AvxReadBit(src, dm, um),
				base,
				tgd,
				lds,
				menv,
				alPut(senv, off, alVecRef(env, src)),
				func() any { if alHas(senv, off) { return wsl }; return alCons(off, wsl) }(),
			}
		}
	} else if (op == 2) {
		d := nth(1, ins)
		off := nth(3, ins)
		if ((!(nth(2, ins) == 5)) || (d == 4) || (d == 5) || (!(alHas(senv, off)))) {
			return nil
		} else {
			return []any{
				vecSet(env, d, alGet(senv, off)),
				st,
				(dm | alWrap(alShl(1, d))),
				um,
				base,
				tgd,
				lds,
				menv,
				senv,
				wsl,
			}
		}
	} else if (op == 187) {
		d := nth(1, ins)
		b := nth(2, ins)
		ix := nth(3, ins)
		nl := xaListLen(lds)
		bsp := nth(alWrap((alWrap((nn - 1)) - alVecRef(env, b))), nodes)
		isp := nth(alWrap((alWrap((nn - 1)) - alVecRef(env, ix))), nodes)
		if ((nl >= 8) ||
			(d == 4) ||
			(d == 5) ||
			(b == 4) ||
			(b == 5) ||
			(b == cnt) ||
			(ix == 4) ||
			(ix == 5) ||
			(!(alEq(alHead(bsp), alSym("init")))) ||
			((base >= 0) && (!(base == nth(1, bsp)))) ||
			(!(alEq(alHead(isp), alSym("bidx")) || alEq(alHead(isp), alSym("cnt"))))) {
			return nil
		} else {
			isT := alEq(alHead(isp), alSym("bidx"))
			if ((nl > 0) && (!(alEq(isT, tgd)))) {
				return nil
			} else {
				n := xaBeX64AvxIntern([]any{alSym("ld"), nl}, st)
				u1 := xaBeX64AvxReadBit(b, dm, xaBeX64AvxReadBit(ix, dm, um))
				return []any{
					vecSet(env, d, alHead(n)),
					alTail(n),
					(dm | alWrap(alShl(1, d))),
					u1,
					nth(1, bsp),
					isT,
					alCons(alCons((nth(1, isp) + xaBeX64AvxImm4(ins)), alHead(n)), lds),
					func() any { if (nl == 4) { return xaBeX64AvxCopyVec(env, 0, 16, nil) }; return menv }(),
					senv,
					wsl,
				}
			}
		}
	} else if ((op == 11) || (op == 12) || (op == 14)) {
		d := nth(1, ins)
		sr := func() any { if (op == 14) { return nth(2, ins) }; return d }()
		k := func() any { if (op == 14) { return nth(3, ins) }; return nth(2, ins) }()
		ssp := func() any { if ((d == 4) || (d == 5) || (sr == 4) || (sr == 5) || (!numberp(k)) || f64p(k)) { return nil }; return nth(alWrap((alWrap((nn - 1)) - alVecRef(env, sr))), nodes) }()
		if (ssp == nil) {
			return nil
		} else if (alEq(alHead(ssp), alSym("cnt")) || alEq(alHead(ssp), alSym("bidx"))) {
			nc := (nth(1, ssp) + func() any { if (op == 12) { return (0 - k) }; return k }())
			if (!alTruthy(xaBeX64I32Fits(nc))) {
				return nil
			} else {
				n := xaBeX64AvxIntern([]any{alHead(ssp), nc}, st)
				return []any{
					vecSet(env, d, alHead(n)),
					alTail(n),
					(dm | alWrap(alShl(1, d))),
					xaBeX64AvxReadBit(sr, dm, um),
					base,
					tgd,
					lds,
					menv,
					senv,
					wsl,
				}
			}
		} else if (d == cnt) {
			return nil
		} else {
			r := xaBeX64AvxSymStep(ins, env, st, dm, um, -1, nil)
			if (r == nil) {
				return nil
			} else {
				return []any{nth(0, r), nth(1, r), nth(2, r), nth(3, r), base, tgd, lds, menv, senv, wsl}
			}
		}
	} else if ((op == 36) &&
		alEqual(nth(2, ins), 3) &&
		(!(nth(1, ins) == 4)) &&
		(!(nth(1, ins) == 5)) &&
		(!(nth(1, ins) == cnt))) {
		d := nth(1, ins)
		dsp := nth(alWrap((alWrap((nn - 1)) - alVecRef(env, d))), nodes)
		if (alEq(alHead(dsp), alSym("cnt")) && ((nth(1, dsp) & 7) == 0)) {
			n := xaBeX64AvxIntern([]any{alSym("bidx"), alShr(nth(1, dsp), 3)}, st)
			return []any{
				vecSet(env, d, alHead(n)),
				alTail(n),
				(dm | alWrap(alShl(1, d))),
				xaBeX64AvxReadBit(d, dm, um),
				base,
				tgd,
				lds,
				menv,
				senv,
				wsl,
			}
		} else {
			return nil
		}
	} else {
		r := xaBeX64AvxSymStep(ins, env, st, dm, um, cnt, nil)
		if (r == nil) {
			return nil
		} else {
			return []any{nth(0, r), nth(1, r), nth(2, r), nth(3, r), base, tgd, lds, menv, senv, wsl}
		}
	}
}

// Run symbolic execution over all Mode 5 body instructions `xs`.
// local
func xaBeX64StSymLoop(xs any, s any, cnt any) any {
	if (xs == nil) {
		return s
	} else if (alHead(alTail(alVecRef(s, 1))) > 240) {
		return nil
	} else {
		s1 := xaBeX64StSymStep(alHead(xs), s, cnt)
		if (s1 == nil) {
			return nil
		} else {
			return xaBeX64StSymLoop(alTail(xs), s1, cnt)
		}
	}
}

// Verify load offsets equal `d0 + 8*k` for `k = 0..n-1` and split load node IDs into `(cons ld0 ld1)`.
// local
func xaBeX64StCheckLds(lds any, d0 any, k any, ld0 any, ld1 any) any {
	if (lds == nil) {
		return alCons(reverse(ld0), reverse(ld1))
	} else {
		p := alHead(lds)
		if (!(alEqual(alHead(p), (d0 + alWrap((8 * k)))))) {
			return nil
		} else {
			return xaBeX64StCheckLds(
				alTail(lds),
				d0,
				alWrap((k + 1)),
				func() any { if (k < 4) { return alCons(alTail(p), ld0) }; return ld0 }(),
				func() any { if (k >= 4) { return alCons(alTail(p), ld1) }; return ld1 }(),
			)
		}
	}
}

// Compute bottom-up `(reg-mask . ld-mask)` per node `0..n-1` (bit 16 of `reg-mask` marks `cnt`/`bidx` dependency).
// local
func xaBeX64StMasks(nodes any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		sp := alVecRef(nodes, i)
		op := alHead(sp)
		m := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("init"):
				return alCons(alWrap(alShl(1, nth(1, sp))), 0)
			case alSym("cnt"), alSym("bidx"):
				return alCons(65536, 0)
			case alSym("const"):
				return alCons(0, 0)
			case alSym("ld"):
				return alCons(0, alWrap(alShl(1, nth(1, sp))))
			case alSym("neg"), alSym("not"), alSym("shl"), alSym("shr"), alSym("ror"):
				return nth(alWrap((alWrap((i - 1)) - nth(1, sp))), acc)
			default:
				a := nth(alWrap((alWrap((i - 1)) - nth(1, sp))), acc)
				b := nth(alWrap((alWrap((i - 1)) - nth(2, sp))), acc)
				return alCons((alHead(a) | alHead(b)), (alTail(a) | alTail(b)))
			}
		}()
		return xaBeX64StMasks(nodes, alWrap((i + 1)), n, alCons(m, acc))
	}
}

// Order 4 independent accumulators in `state-m` by lane load index `0..3`, or nil.
// local
func xaBeX64StOrderAccs(r any, stateM any, env0 any, masks any, vvec any) any {
	if (r >= 16) {
		if ((alVecRef(vvec, 0) >= 0) &&
			(alVecRef(vvec, 1) >= 0) &&
			(alVecRef(vvec, 2) >= 0) &&
			(alVecRef(vvec, 3) >= 0)) {
			return []any{alVecRef(vvec, 0), alVecRef(vvec, 1), alVecRef(vvec, 2), alVecRef(vvec, 3)}
		} else {
			return nil
		}
	} else if ((stateM & alWrap(alShl(1, r))) == 0) {
		return xaBeX64StOrderAccs(alWrap((r + 1)), stateM, env0, masks, vvec)
	} else {
		m := alVecRef(masks, alVecRef(env0, r))
		k := xaBeX64LfSingleBit(alTail(m), 0)
		if ((k >= 0) &&
			(k < 4) &&
			(alVecRef(vvec, k) < 0) &&
			((alHead(m) & 65536) == 0) &&
			((alHead(m) & stateM) == alWrap(alShl(1, r)))) {
			return xaBeX64StOrderAccs(alWrap((r + 1)), stateM, env0, masks, vecSet(vvec, k, r))
		} else {
			return nil
		}
	}
}

// Iterative worklist unifier for 4 parallel stripe lanes into `(list tdag inv-consts root-tid)` (node 0 = `'ld`, 1 = `'acc`).
// local
func xaBeX64StUnifyWl(stk any, memo any, tdagRev any, icM any, icRev any, nodes any, badRm any, rts any) any {
	if (xaListLen(tdagRev) > 64) {
		return nil
	} else if (stk == nil) {
		return []any{xaAirListToVec(reverse(tdagRev)), reverse(icRev), alGet(memo, rts)}
	} else {
		top := alHead(stk)
		rest := alTail(stk)
		if alEq(alHead(top), alSym("build")) {
			b := alTail(top)
			ts := nth(0, b)
			kind := nth(1, b)
			op := nth(2, b)
			tid := xaListLen(tdagRev)
			tn := func() any {
				if alEq(kind, alSym("un")) {
					return []any{alSym("un"), op, alGet(memo, nth(4, b))}
				} else if alEq(kind, alSym("sh")) {
					return []any{alSym("sh"), op, alGet(memo, nth(4, b)), nth(3, b)}
				} else {
					return []any{alSym("bin"), op, alGet(memo, nth(4, b)), alGet(memo, nth(5, b))}
				}
			}()
			return xaBeX64StUnifyWl(
				rest,
				func() any { if alHas(memo, ts) { return memo }; return alPut(memo, ts, tid) }(),
				func() any { if alHas(memo, ts) { return tdagRev }; return alCons(tn, tdagRev) }(),
				icM,
				icRev,
				nodes,
				badRm,
				rts,
			)
		} else {
			ts := alTail(top)
			if alHas(memo, ts) {
				return xaBeX64StUnifyWl(rest, memo, tdagRev, icM, icRev, nodes, badRm, rts)
			} else {
				id0 := alHead(ts)
				sp0 := alVecRef(nodes, id0)
				op0 := alHead(sp0)
				tid := xaListLen(tdagRev)
				if (alTruthy(xaBeX64AvxAllEqP(alTail(ts), id0)) &&
					(alEq(op0, alSym("const")) ||
						(alEq(op0, alSym("init")) && ((badRm & alWrap(alShl(1, nth(1, sp0)))) == 0)))) {
					dd := xaBeX64AvxDedupItem(
						alCons(func() any { if alEq(op0, alSym("init")) { return alSym("reg") }; return alSym("imm") }(), nth(1, sp0)),
						icM,
						icRev,
					)
					return xaBeX64StUnifyWl(
						rest,
						alPut(memo, ts, tid),
						alCons([]any{alSym("inv"), alHead(dd)}, tdagRev),
						alHead(alTail(dd)),
						alTail(alTail(dd)),
						nodes,
						badRm,
						rts,
					)
				} else if alTruthy(func() any {
					isSh := (alEq(op0, alSym("shl")) || alEq(op0, alSym("shr")) || alEq(op0, alSym("ror")))
					return alAnd(
						alOr(isSh, func() any { return (alEq(op0, alSym("neg")) || alEq(op0, alSym("not"))) }),
						func() any {
							return xaBeX64AvxSameOpP(
								alTail(ts),
								op0,
								func() any { if alTruthy(isSh) { return nth(2, sp0) }; return nil }(),
								nodes,
							)
						},
					)
				}()) {
					isSh := (alEq(op0, alSym("shl")) || alEq(op0, alSym("shr")) || alEq(op0, alSym("ror")))
					c1 := xaBeX64AvxNthChild(ts, 1, nodes, nil)
					return xaBeX64StUnifyWl(
						alCons(alCons(alSym("visit"), c1), alCons(alCons(alSym("build"), []any{
							ts,
							func() any { if alTruthy(isSh) { return alSym("sh") }; return alSym("un") }(),
							op0,
							func() any { if alTruthy(isSh) { return nth(2, sp0) }; return nil }(),
							c1,
							nil,
						}), rest)),
						memo,
						tdagRev,
						icM,
						icRev,
						nodes,
						badRm,
						rts,
					)
				} else if ((alEq(op0, alSym("add")) ||
						alEq(op0, alSym("sub")) ||
						alEq(op0, alSym("xor")) ||
						alEq(op0, alSym("or")) ||
						alEq(op0, alSym("and")) ||
						alEq(op0, alSym("mul"))) &&
					alTruthy(xaBeX64AvxSameOpP(alTail(ts), op0, nil, nodes))) {
					ch := xaBeX64AvxBinChildren(ts, (!(alEq(op0, alSym("sub")))), nodes)
					return xaBeX64StUnifyWl(
						alCons(alCons(alSym("visit"), alHead(ch)), alCons(alCons(alSym("visit"), alTail(ch)), alCons(alCons(alSym("build"), []any{ts, alSym("bin"), op0, nil, alHead(ch), alTail(ch)}), rest))),
						memo,
						tdagRev,
						icM,
						icRev,
						nodes,
						badRm,
						rts,
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Compute per-node `(has-acc . has-ld)` and `(acc-mul . ld-mul)` over unified `tdag`.
// local
func xaBeX64StDagFlags(tdag any, i any, n any, ha any, hl any, am any, lm any) any {
	if (i >= n) {
		return []any{ha, hl, am, lm}
	} else {
		nd := alVecRef(tdag, i)
		tag := alHead(nd)
		if (alEq(tag, alSym("ld")) || alEq(tag, alSym("acc")) || alEq(tag, alSym("inv"))) {
			return xaBeX64StDagFlags(tdag, alWrap((i + 1)), n, ha, hl, am, lm)
		} else if (alEq(tag, alSym("un")) || alEq(tag, alSym("sh"))) {
			a := nth(2, nd)
			return xaBeX64StDagFlags(
				tdag,
				alWrap((i + 1)),
				n,
				vecSet(ha, i, alVecRef(ha, a)),
				vecSet(hl, i, alVecRef(hl, a)),
				am,
				lm,
			)
		} else {
			a := nth(2, nd)
			b := nth(3, nd)
			a1 := alOr(alVecRef(ha, a), func() any { return alVecRef(ha, b) })
			l1 := alOr(alVecRef(hl, a), func() any { return alVecRef(hl, b) })
			mp := alEq(nth(1, nd), alSym("mul"))
			return xaBeX64StDagFlags(
				tdag,
				alWrap((i + 1)),
				n,
				vecSet(ha, i, a1),
				vecSet(hl, i, l1),
				alOr(am, func() any { return alAnd(mp, func() any { return a1 }) }),
				alOr(
					lm,
					func() any {
						return alAnd(mp, func() any { return alAnd((!alTruthy(a1)), func() any { return l1 }) })
					},
				),
			)
		}
	}
}

// Extract linear scalar fold ops from `acc` (node 1) to `root`, returning `(list k-tid fold-ops)` or nil.
// local
func xaBeX64StExtractFold(tdag any, invs any, ha any, hl any, i any, n any, cur any, kTid any, fops any) any {
	if (i >= n) {
		if ((kTid >= 0) && pairp(fops) && (cur == alWrap((n - 1)))) {
			return []any{kTid, reverse(fops)}
		} else {
			return nil
		}
	} else if (!(alTruthy(alVecRef(ha, i)))) {
		return xaBeX64StExtractFold(tdag, invs, ha, hl, alWrap((i + 1)), n, cur, kTid, fops)
	} else {
		nd := alVecRef(tdag, i)
		tag := alHead(nd)
		if ((alEq(tag, alSym("un")) || alEq(tag, alSym("sh"))) && (nth(2, nd) == cur)) {
			return xaBeX64StExtractFold(
				tdag,
				invs,
				ha,
				hl,
				alWrap((i + 1)),
				n,
				i,
				kTid,
				alCons([]any{nth(1, nd), func() any { if alEq(tag, alSym("sh")) { return nth(3, nd) }; return nil }()}, fops),
			)
		} else if alEq(tag, alSym("bin")) {
			op := nth(1, nd)
			a := nth(2, nd)
			b := nth(3, nd)
			other := func() any {
				if (a == cur) {
					return b
				} else if ((b == cur) && (!(alEq(op, alSym("sub"))))) {
					return a
				} else {
					return -1
				}
			}()
			if (other < 0) {
				return nil
			} else {
				ond := alVecRef(tdag, other)
				if (alEq(alHead(ond), alSym("inv")) &&
					alTruthy(func() any {
						ck := nth(nth(1, ond), invs)
						return alOr(
							alEq(alHead(ck), alSym("reg")),
							func() any {
								return alOr(xaBeX64I32Fits(alTail(ck)), func() any { return (kTid >= 0) })
							},
						)
					}())) {
					return xaBeX64StExtractFold(
						tdag,
						invs,
						ha,
						hl,
						alWrap((i + 1)),
						n,
						i,
						kTid,
						alCons([]any{op, nth(nth(1, ond), invs)}, fops),
					)
				} else if (alTruthy(alVecRef(hl, other)) && (kTid < 0)) {
					return xaBeX64StExtractFold(
						tdag,
						invs,
						ha,
						hl,
						alWrap((i + 1)),
						n,
						i,
						other,
						alCons([]any{op, alSym("k")}, fops),
					)
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Rebuild a compact `prep` sub-DAG from nodes `0..k-tid` containing only `(ld)`, prep ops, and prep-only invariants.
// local
func xaBeX64StPrunePrep(tdag any, invs any, i any, kTid any, idM any, pRev any, icM any, icRev any) any {
	if (i > kTid) {
		return []any{xaAirListToVec(reverse(pRev)), reverse(icRev), alGet(idM, kTid)}
	} else {
		nd := alVecRef(tdag, i)
		tag := alHead(nd)
		nid := xaListLen(pRev)
		if alEq(tag, alSym("ld")) {
			return xaBeX64StPrunePrep(
				tdag,
				invs,
				alWrap((i + 1)),
				kTid,
				alPut(idM, i, 0),
				alCons(nd, pRev),
				icM,
				icRev,
			)
		} else if alEq(tag, alSym("inv")) {
			dd := xaBeX64AvxDedupItem(nth(nth(1, nd), invs), icM, icRev)
			return xaBeX64StPrunePrep(
				tdag,
				invs,
				alWrap((i + 1)),
				kTid,
				alPut(idM, i, nid),
				alCons([]any{alSym("inv"), alHead(dd)}, pRev),
				alHead(alTail(dd)),
				alTail(alTail(dd)),
			)
		} else if ((alEq(tag, alSym("un")) || alEq(tag, alSym("sh"))) && alHas(idM, nth(2, nd))) {
			return xaBeX64StPrunePrep(
				tdag,
				invs,
				alWrap((i + 1)),
				kTid,
				alPut(idM, i, nid),
				alCons(func() any { if alEq(tag, alSym("un")) { return []any{alSym("un"), nth(1, nd), alGet(idM, nth(2, nd))} }; return []any{alSym("sh"), nth(1, nd), alGet(idM, nth(2, nd)), nth(3, nd)} }(), pRev),
				icM,
				icRev,
			)
		} else if (alEq(tag, alSym("bin")) && alHas(idM, nth(2, nd)) && alHas(idM, nth(3, nd))) {
			return xaBeX64StPrunePrep(
				tdag,
				invs,
				alWrap((i + 1)),
				kTid,
				alPut(idM, i, nid),
				alCons([]any{alSym("bin"), nth(1, nd), alGet(idM, nth(2, nd)), alGet(idM, nth(3, nd))}, pRev),
				icM,
				icRev,
			)
		} else {
			return xaBeX64StPrunePrep(tdag, invs, alWrap((i + 1)), kTid, idM, pRev, icM, icRev)
		}
	}
}

// Run Mode 5 symbolic execution over `body`, returning state vector `s` or nil.
// local
func xaBeX64StRunSym(body any, cnt any, idxR any, copyR any) any {
	init := xaBeX64AvxInitSym(0, nil, nil, map[any]any{})
	n16 := xaBeX64AvxIntern([]any{alSym("cnt"), 0}, nth(1, init))
	n17 := xaBeX64AvxIntern([]any{alSym("bidx"), 0}, alTail(n16))
	e0 := vecSet(nth(0, init), cnt, alHead(n16))
	e1 := func() any { if (copyR >= 0) { return vecSet(e0, copyR, alHead(n16)) }; return e0 }()
	return xaBeX64StSymLoop(
		body,
		[]any{
			func() any { if (idxR >= 0) { return vecSet(e1, idxR, alHead(n17)) }; return e1 }(),
			alTail(n17),
			0,
			0,
			-1,
			nil,
			nil,
			nil,
			map[any]any{},
			nil,
		},
		cnt,
	)
}

// Build final Mode 5 plan (`pure` 5P or `hyb` 5H) from unified `(tdag invs rtid)`, or nil.
// local
func xaBeX64StPickMode(u0 any) any {
	tdag := nth(0, u0)
	invs := nth(1, u0)
	rtid := nth(2, u0)
	nt := alLen(tdag)
	fl := xaBeX64StDagFlags(
		tdag,
		2,
		nt,
		vecSet(xaBeX64AvxMkvec(nt, nil, nil), 1, true),
		vecSet(xaBeX64AvxMkvec(nt, nil, nil), 0, true),
		nil,
		nil,
	)
	if ((!(alTruthy(nth(2, fl)))) && (nt >= 4)) {
		return []any{alSym("pure"), tdag, invs, rtid}
	} else if alTruthy(nth(3, fl)) {
		ex := xaBeX64StExtractFold(tdag, invs, nth(0, fl), nth(1, fl), 2, nt, 1, -1, nil)
		if (ex == nil) {
			return nil
		} else {
			pr := xaBeX64StPrunePrep(tdag, invs, 0, nth(0, ex), map[any]any{}, nil, map[any]any{}, nil)
			return []any{alSym("hyb"), nth(0, pr), nth(1, pr), nth(2, pr), nth(1, ex)}
		}
	} else {
		return nil
	}
}

// Analyze a single-block counted loop for Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or Hybrid 5H),
// optionally proving raw intra-loop scratch slots (`< raw-hi`) dead across `ir-all`; returns plan or nil.
func xaBeX64StAnalyzeX(origRev any, afterJcc any, acc any, entryLive any, exitLive any, refCnt int64, irAll any, lh any, rawHi int64) any {
	lm := func() any { if ((refCnt == 1) && ((entryLive & 65536) == 0) && ((exitLive & 65536) == 0)) { return xaBeX64StMatchLatch(origRev, acc) }; return nil }()
	if (lm == nil) {
		return nil
	} else {
		kind := nth(0, lm)
		cnt := nth(1, lm)
		lim := nth(2, lm)
		idxR := nth(3, lm)
		copyR := nth(4, lm)
		s := xaBeX64StRunSym(nth(5, lm), cnt, idxR, copyR)
		if (s == nil) {
			return nil
		} else {
			env := alVecRef(s, 0)
			nodes := xaAirListToVec(reverse(alHead(alVecRef(s, 1))))
			nn := alLen(nodes)
			dm := alVecRef(s, 2)
			um := alVecRef(s, 3)
			base := alVecRef(s, 4)
			tgd := alVecRef(s, 5)
			lds := reverse(alVecRef(s, 6))
			nl := xaListLen(lds)
			menv := alVecRef(s, 7)
			csp := alVecRef(nodes, alVecRef(env, cnt))
			wantSt := alWrap((func() any { if alTruthy(tgd) { return 64 }; return 8 }() * nl))
			limR := func() any {
				if alEq(kind, alSym("jl-r")) {
					return lim
				} else if alEq(kind, alSym("jl-m")) {
					return alTail(lim)
				} else {
					return -1
				}
			}()
			skipM := (48 | (alWrap(alShl(1, cnt)) | (func() any { if (copyR >= 0) { return alWrap(alShl(1, copyR)) }; return 0 }() | (func() any { if (idxR >= 0) { return alWrap(alShl(1, idxR)) }; return 0 }() | func() any { if (limR >= 0) { return alWrap(alShl(1, limR)) }; return 0 }()))))
			stM := ((dm & (65535 ^ skipM)) & (um | (exitLive & 65535)))
			ldp := func() any { if ((nl == 4) || (nl == 8)) { return xaBeX64StCheckLds(lds, alHead(alHead(lds)), 0, nil, nil) }; return nil }()
			if ((ldp == nil) ||
				(!(alEq(alHead(csp), alSym("cnt")))) ||
				(!(nth(1, csp) == wantSt)) ||
				(base < 0) ||
				(!((dm & alWrap(alShl(1, base))) == 0)) ||
				(alEq(kind, alSym("jl-r")) && (!((dm & alWrap(alShl(1, lim))) == 0))) ||
				(alEq(kind, alSym("jl-m")) && (!((um & alWrap(alShl(1, limR))) == 0))) ||
				(!alTruthy(xaBeX64I32Fits(alHead(alHead(lds))))) ||
				((nl == 8) && (!(alTruthy(xaBeX64I32Fits((alHead(alHead(lds)) + 32)))))) ||
				(!(alTruthy(xaBeX64StSlotsDeadP(alVecRef(s, 9), afterJcc, irAll, lh, rawHi)))) ||
				(alEq(kind, alSym("jl-m")) && alHas(alVecRef(s, 8), alHead(lim)))) {
				return nil
			} else {
				vs := xaBeX64StOrderAccs(
					0,
					stM,
					func() any { if (nl == 8) { return menv }; return env }(),
					xaBeX64StMasks(nodes, 0, nn, nil),
					[]any{-1, -1, -1, -1},
				)
				if (vs == nil) {
					return nil
				} else {
					ef := func() any { if (nl == 8) { return menv }; return env }()
					badRm := (dm | skipM)
					r0 := []any{
						alVecRef(ef, nth(0, vs)),
						alVecRef(ef, nth(1, vs)),
						alVecRef(ef, nth(2, vs)),
						alVecRef(ef, nth(3, vs)),
					}
					u0 := xaBeX64StUnifyWl(
						[]any{alCons(alSym("visit"), r0)},
						alPut(alPut(map[any]any{}, alHead(ldp), 0), vs, 1),
						[]any{[]any{alSym("acc")}, []any{alSym("ld")}},
						map[any]any{},
						nil,
						nodes,
						badRm,
						r0,
					)
					r1 := []any{
						alVecRef(env, nth(0, vs)),
						alVecRef(env, nth(1, vs)),
						alVecRef(env, nth(2, vs)),
						alVecRef(env, nth(3, vs)),
					}
					u1 := func() any {
						if ((u0 == nil) || (nl == 4)) {
							return u0
						} else {
							return xaBeX64StUnifyWl(
								[]any{alCons(alSym("visit"), r1)},
								alPut(alPut(map[any]any{}, alTail(ldp), 0), r0, 1),
								[]any{[]any{alSym("acc")}, []any{alSym("ld")}},
								map[any]any{},
								nil,
								nodes,
								badRm,
								r1,
							)
						}
					}()
					mode := func() any { if ((!(u1 == nil)) && alEqual(u0, u1)) { return xaBeX64StPickMode(u0) }; return nil }()
					if (mode == nil) {
						return nil
					} else {
						return []any{
							kind,
							cnt,
							lim,
							idxR,
							copyR,
							wantSt,
							tgd,
							func() any { if (nl == 8) { return 2 }; return 1 }(),
							base,
							alHead(alHead(lds)),
							vs,
							mode,
							xaBeX64AvxInvRegMask(nth(1, u0), 0),
						}
					}
				}
			}
		}
	}
}

// 6-argument Mode 5 analyzer entrypoint (straight-line dead-slot check only).
func xaBeX64StAnalyze(origRev any, afterJcc any, acc any, entryLive any, exitLive any, refCnt int64) any {
	return xaBeX64StAnalyzeX(origRev, afterJcc, acc, entryLive, exitLive, refCnt, nil, nil, 0)
}

