// [Alien pure view (go) | 135 fns, 0 structs | 0 effectful]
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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

// Transitive operand lookup in `sub-m` (prevents multi-hop chains to deleted SSA defs).
// local
func xaAirR5ResolveSub(op any, subM any, fuel int64) any {
	if ((fuel <= 0) || (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return op
	} else {
		v := xaAirVOpArg1(op)
		if alHas(subM, v) {
			return xaAirR5ResolveSub(alGet(subM, v), subM, alWrap((fuel - 1)))
		} else {
			return op
		}
	}
}

// Apply `sub-m` across all instructions and terminators of `blocks`.
// local
func xaAirR5SubBlks(blocks []any, b int64, nb int64, subM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		iv1 := xaAirR2rlSubInsts(xaAirBlkInsts(blk), subM)
		tm1 := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirOptSubstOps(xaAirTermArgs(tm), subM, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR5SubBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			subM,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR5caScanIv(vt any, iv []any, i int64, n int64, sxM any, trM any, acM any) any {
	if (i >= n) {
		return []any{sxM, trM, acM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (d == nil) {
			return xaAirR5caScanIv(vt, iv, alWrap((i + 1)), n, sxM, trM, acM)
		} else {
			sx1 := func() any {
				if (alEqual(op, "l.sext") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
					return alPut(sxM, d, xaAirVOpArg1(nth(1, as)))
				} else {
					return sxM
				}
			}()
			tr1 := func() any {
				if (alEqual(op, "l.trunc") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i64")) {
					return alPut(trM, d, xaAirVOpArg1(nth(1, as)))
				} else {
					return trM
				}
			}()
			ac1 := func() any {
				if (alEqual(op, "l.add") &&
					(xaListLen(as) == 2) &&
					alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64")) {
					p0 := nth(0, as)
					p1 := nth(1, as)
					if (alEq(xaAirVOpTag(p0), alSym("var")) &&
						alEq(xaAirVOpTag(p1), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
						(xaAirVOpArg1(p1) >= -262144) &&
						(xaAirVOpArg1(p1) <= 262144)) {
						return alPut(acM, d, alCons(xaAirVOpArg1(p0), xaAirVOpArg1(p1)))
					} else if (alEq(xaAirVOpTag(p1), alSym("var")) &&
						alEq(xaAirVOpTag(p0), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
						(xaAirVOpArg1(p0) >= -262144) &&
						(xaAirVOpArg1(p0) <= 262144)) {
						return alPut(acM, d, alCons(xaAirVOpArg1(p1), xaAirVOpArg1(p0)))
					} else {
						return acM
					}
				} else {
					return acM
				}
			}()
			return xaAirR5caScanIv(vt, iv, alWrap((i + 1)), n, sx1, tr1, ac1)
		}
	}
}

// local
func xaAirR5caScanRpo(rpo any, blocks []any, vt any, sxM any, trM any, acM any) any {
	if (rpo == nil) {
		return []any{sxM, trM, acM}
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, alHead(rpo)))
		r := xaAirR5caScanIv(vt, iv, 0, alLen(iv), sxM, trM, acM)
		return xaAirR5caScanRpo(alTail(rpo), blocks, vt, nth(0, r), nth(1, r), nth(2, r))
	}
}

// Count uses of every SSA var across `blocks`.
// local
func xaAirR5UcBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		m1 := xaAirR5UcIv(iv, 0, alLen(iv), m)
		m2 := func() any { if (tm == nil) { return m1 }; return xaAirR4scCountOps(xaAirTermArgs(tm), m1) }()
		return xaAirR5UcBlks(blks, alWrap((b + 1)), nb, m2)
	}
}

// local
func xaAirR5UcIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirR5UcIv(iv, alWrap((i + 1)), n, xaAirR4scCountOps(xaAirInstArgs(alVecRef(iv, i)), m))
	}
}

// Reverse-unfold `(l.storex ty b s 4 (11+4*C) v)` -> `(l.storex ty b a 4 11 v)` when `a = (l.add s (i C))`
// dominates and `s` has ONLY 2 uses (`a` and this `l.storex`), killing `s` at `a` so `add $C` runs in-place!
// local
func xaAirR5caAddcByBase(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) && alEqual(op, "l.add") && (xaListLen(as) == 2)) {
			p0 := nth(0, as)
			p1 := nth(1, as)
			if (alEq(xaAirVOpTag(p0), alSym("var")) &&
				alEq(xaAirVOpTag(p1), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
				(xaAirVOpArg1(p1) > 0) &&
				(xaAirVOpArg1(p1) <= 1024)) {
				return xaAirR5caAddcByBase(
					iv,
					alWrap((i + 1)),
					n,
					alPut(m, alCat(xaAirVOpArg1(p0), ":", alStr(xaAirVOpArg1(p1))), alCons(d, xaAirVOpArg1(p0))),
				)
			} else if (alEq(xaAirVOpTag(p1), alSym("var")) &&
				alEq(xaAirVOpTag(p0), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
				(xaAirVOpArg1(p0) > 0) &&
				(xaAirVOpArg1(p0) <= 1024)) {
				return xaAirR5caAddcByBase(
					iv,
					alWrap((i + 1)),
					n,
					alPut(m, alCat(xaAirVOpArg1(p1), ":", alStr(xaAirVOpArg1(p0))), alCons(d, xaAirVOpArg1(p1))),
				)
			} else {
				return xaAirR5caAddcByBase(iv, alWrap((i + 1)), n, m)
			}
		} else {
			return xaAirR5caAddcByBase(iv, alWrap((i + 1)), n, m)
		}
	}
}

// local
func xaAirR5caDefBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5caDefBlks(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR5caDbIv(
				xaAirBlkInsts(alVecRef(blks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blks, b))),
				b,
				m,
			),
		)
	}
}

// local
func xaAirR5caDbIv(iv []any, i int64, n int64, b int64, m any) any {
	if (i >= n) {
		return m
	} else {
		d := xaAirR4OneDst(alVecRef(iv, i))
		return xaAirR5caDbIv(
			iv,
			alWrap((i + 1)),
			n,
			b,
			func() any { if (d == nil) { return m }; return alPut(m, d, b) }(),
		)
	}
}

// local
func xaAirR5caScanAddb(rpo any, blks []any, m any) any {
	if (rpo == nil) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, alHead(rpo)))
		return xaAirR5caScanAddb(alTail(rpo), blks, xaAirR5caAddcByBase(iv, 0, alLen(iv), m))
	}
}

// Rewrite block `iv` in RPO:
//  (1) `d = l.trunc i32 (l.sext i64 x32)` -> sub `d -> x32`
//  (2) `d = l.sext i64 (l.trunc i32 (l.sext i64 x32))` -> sub `d -> sext`
//  (3) `l.loadx / l.storex ty b (l.add base c) scale off` -> `base, off + scale*c` ONLY when `uc[idx] == 1`
//  (4) `l.storex i32 b s 4 (11 + 4*c) v` -> `l.storex i32 b a 4 11 v` when dominating `a = (l.add s c)` exists and `uc[s] == 2`!
// local
func xaAirR5caRwIv(iv []any, i int64, n int64, b int64, idom any, nb int64, sxM any, trM any, acM any, abM any, dbM any, ucM any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (alEqual(op, "l.trunc") &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(sxM, xaAirVOpArg1(nth(1, as)))) {
			rep := xaAirR5ResolveSub([]any{alSym("var"), alGet(sxM, xaAirVOpArg1(nth(1, as)))}, subM, 16)
			return xaAirR5caRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				idom,
				nb,
				sxM,
				trM,
				acM,
				abM,
				dbM,
				ucM,
				alPut(subM, d, rep),
				acc,
				true,
			)
		} else if (alEqual(op, "l.sext") &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(trM, xaAirVOpArg1(nth(1, as))) &&
			alHas(sxM, alGet(trM, xaAirVOpArg1(nth(1, as))))) {
			rep := xaAirR5ResolveSub([]any{alSym("var"), alGet(trM, xaAirVOpArg1(nth(1, as)))}, subM, 16)
			return xaAirR5caRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				idom,
				nb,
				sxM,
				trM,
				acM,
				abM,
				dbM,
				ucM,
				alPut(subM, d, rep),
				acc,
				true,
			)
		} else if (alEqual(op, "l.storex") &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 6) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEqual(alGet(ucM, xaAirVOpArg1(nth(2, as))), 2) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as)))) &&
			(xaAirVOpArg1(nth(4, as)) > 11) &&
			((alWrap((xaAirVOpArg1(nth(4, as)) - 11)) & 3) == 0) &&
			alTruthy(func() any {
				sv := xaAirVOpArg1(nth(2, as))
				c := alDiv(alWrap((xaAirVOpArg1(nth(4, as)) - 11)), 4)
				hit := alGet(abM, alCat(sv, ":", alStr(c)))
				return alAnd(
					(!(hit == nil)),
					func() any {
						return func() any {
							adb := alGet(dbM, alHead(hit))
							return alAnd(
								(!(adb == nil)),
								func() any {
									return alAnd((!(adb == b)), func() any { return xaAirR1DomP(adb, b, idom, nb) })
								},
							)
						}()
					},
				)
			}())) {
			sv := xaAirVOpArg1(nth(2, as))
			c := alDiv(alWrap((xaAirVOpArg1(nth(4, as)) - 11)), 4)
			anm := alHead(alGet(abM, alCat(sv, ":", alStr(c))))
			ni := xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					nth(0, as),
					nth(1, as),
					[]any{alSym("var"), anm},
					nth(3, as),
					[]any{alSym("imm-i"), 11},
					nth(5, as),
				},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR5caRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				idom,
				nb,
				sxM,
				trM,
				acM,
				abM,
				dbM,
				ucM,
				subM,
				alCons(ni, acc),
				true,
			)
		} else if ((alEqual(op, "l.loadx") || alEqual(op, "l.storex")) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) >= 5) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alHas(acM, xaAirVOpArg1(nth(2, as))) &&
			alEqual(alGet(ucM, xaAirVOpArg1(nth(2, as))), 1) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(3, as)))) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as))))) {
			sc := xaAirVOpArg1(nth(3, as))
			off := xaAirVOpArg1(nth(4, as))
			pr := alGet(acM, xaAirVOpArg1(nth(2, as)))
			c := alTail(pr)
			scOk := ((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8))
			off2 := func() any { if (alTruthy(scOk) && (off >= -1048576) && (off <= 1048576)) { return alWrap((off + alWrap((sc * c)))) }; return -1 }()
			if (alTruthy(scOk) && (off2 >= 11) && (off2 <= 1048576)) {
				as1 := func() any {
					if alEqual(op, "l.loadx") {
						return []any{
							nth(0, as),
							nth(1, as),
							[]any{alSym("var"), alHead(pr)},
							nth(3, as),
							[]any{alSym("imm-i"), off2},
						}
					} else {
						return []any{
							nth(0, as),
							nth(1, as),
							[]any{alSym("var"), alHead(pr)},
							nth(3, as),
							[]any{alSym("imm-i"), off2},
							nth(5, as),
						}
					}
				}()
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					as1,
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaAirR5caRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					idom,
					nb,
					sxM,
					trM,
					acM,
					abM,
					dbM,
					ucM,
					subM,
					alCons(ni, acc),
					true,
				)
			} else {
				return xaAirR5caRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					idom,
					nb,
					sxM,
					trM,
					acM,
					abM,
					dbM,
					ucM,
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else {
			return xaAirR5caRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				idom,
				nb,
				sxM,
				trM,
				acM,
				abM,
				dbM,
				ucM,
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR5caRpoLoop(rpo any, blocks []any, idom any, nb int64, sxM any, trM any, acM any, abM any, dbM any, ucM any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{edits, subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR5caRwIv(iv, 0, alLen(iv), b, idom, nb, sxM, trM, acM, abM, dbM, ucM, subM, nil, nil)
		ed1 := func() any {
			if alTruthy(nth(2, r)) {
				return alPut(edits, b, xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return edits
			}
		}()
		return xaAirR5caRpoLoop(
			alTail(rpo),
			blocks,
			idom,
			nb,
			sxM,
			trM,
			acM,
			abM,
			dbM,
			ucM,
			nth(1, r),
			ed1,
			alOr(chg, func() any { return nth(2, r) }),
		)
	}
}

func xaAirOptR5CastAddrFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				sc := xaAirR5caScanRpo(rpo, blks, vt, map[any]any{}, map[any]any{}, map[any]any{})
				abM := xaAirR5caScanAddb(rpo, blks, map[any]any{})
				dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
				ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
				rw := xaAirR5caRpoLoop(
					rpo,
					blks,
					idom,
					nb,
					nth(0, sc),
					nth(1, sc),
					nth(2, sc),
					abM,
					dbM,
					ucM,
					map[any]any{},
					map[any]any{},
					nil,
				)
				if (!(alTruthy(nth(2, rw)))) {
					return fn
				} else {
					subM := nth(1, rw)
					if ((alLen(subM) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, subM))))) {
						return fn
					} else {
						b1 := xaAirR2ApplyEdits(blks, 0, nb, nth(0, rw), nil)
						b2 := func() any { if (alLen(subM) == 0) { return b1 }; return xaAirR5SubBlks(b1, 0, nb, subM, nil) }()
						return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2))
					}
				}
			}
		}
	}
}

// True when param `p` carries `(fix)` and `(range lo hi)` with `|lo|, |hi| <= 2^45`.
// local
func xaAirR5uaRangedFixP(p any) any {
	if ((!(alEqual(alStr(xaAirVParamType(p)), "val"))) || (xaListLen(p) < 3)) {
		return nil
	} else {
		return xaAirR5uaRfFacts(nth(2, p), nil, nil)
	}
}

// local
func xaAirR5uaRfFacts(fs any, hf any, hr any) any {
	if (fs == nil) {
		return alAnd(hf, func() any { return hr })
	} else if alEqual(alStr(alHead(fs)), "fix") {
		return xaAirR5uaRfFacts(alTail(fs), true, hr)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		(xaListLen(alHead(fs)) == 3) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		alTruthy(xaAirS3FixnumP(nth(2, alHead(fs)))) &&
		(nth(1, alHead(fs)) >= -35184372088832) &&
		(nth(2, alHead(fs)) <= 35184372088832)) {
		return xaAirR5uaRfFacts(alTail(fs), hf, true)
	} else {
		return xaAirR5uaRfFacts(alTail(fs), hf, hr)
	}
}

// True when block `tbid`'s param `pnm` at index `pidx` is passed ONLY `init-var` or `pnm` itself on every edge into `tbid`!
// local
func xaAirR5uaParamAliasOf(blks []any, b int64, nb int64, tnm any, pidx int64, pnm any, initVar any) any {
	if (b >= nb) {
		return true
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if ((tm == nil) || alTruthy(xaAirR5uaOpsAliasP(xaAirTermArgs(tm), tnm, pidx, pnm, initVar))) {
			return xaAirR5uaParamAliasOf(blks, alWrap((b + 1)), nb, tnm, pidx, pnm, initVar)
		} else {
			return nil
		}
	}
}

// local
func xaAirR5uaOpsAliasP(ops any, tnm any, pidx int64, pnm any, initVar any) any {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), tnm)) {
			as := xaAirVOpArg2(a)
			if ((pidx < xaListLen(as)) &&
				alEq(xaAirVOpTag(nth(pidx, as)), alSym("var")) &&
				(alEqual(xaAirVOpArg1(nth(pidx, as)), pnm) || alEqual(xaAirVOpArg1(nth(pidx, as)), initVar))) {
				return xaAirR5uaOpsAliasP(alTail(ops), tnm, pidx, pnm, initVar)
			} else {
				return nil
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR5uaOpsAliasP(alCons(nth(2, a), alTail(ops)), tnm, pidx, pnm, initVar)
		} else {
			return xaAirR5uaOpsAliasP(alTail(ops), tnm, pidx, pnm, initVar)
		}
	}
}

// Collect map `inv-rf`: `vnm -> entry-param-name` for every loop-invariant ranged-fix entry param AND every
// loop-header block param proven identical to a loop-invariant ranged-fix entry param!
// local
func xaAirR5uaCollectInv(blks []any, nb int64, predsM any, it any) any {
	b0 := alVecRef(blks, 0)
	b0nm := alStr(xaAirBlkName(b0))
	b0Np := (alGet(predsM, 0) == nil)
	m0 := xaAirR5uaB0Inv(xaAirBlkParams(b0), 0, blks, nb, b0nm, b0Np, map[any]any{})
	return xaAirR5uaLhInv(blks, 1, nb, it, m0)
}

// local
func xaAirR5uaB0Inv(ps any, idx int64, blks []any, nb int64, b0nm any, b0Np any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		m1 := func() any {
			if (alTruthy(xaAirR5uaRangedFixP(p)) &&
				(alTruthy(b0Np) || alTruthy(xaAirR5uaParamAliasOf(blks, 0, nb, b0nm, idx, pnm, pnm)))) {
				return alPut(m, pnm, pnm)
			} else {
				return m
			}
		}()
		return xaAirR5uaB0Inv(alTail(ps), alWrap((idx + 1)), blks, nb, b0nm, b0Np, m1)
	}
}

// local
func xaAirR5uaLhInv(blks []any, b int64, nb int64, it any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(it, bnm)) {
			return xaAirR5uaLhInv(blks, alWrap((b + 1)), nb, it, m)
		} else {
			return xaAirR5uaLhInv(
				blks,
				alWrap((b + 1)),
				nb,
				it,
				xaAirR5uaLhPs(xaAirBlkParams(blk), 0, blks, nb, bnm, m),
			)
		}
	}
}

// Check whether block param `pnm` at `pidx` of `bnm` has all incoming args either `pnm` or one `ep` in `m`.
// local
func xaAirR5uaFindEp(blks []any, b int64, nb int64, bnm any, pidx int64, pnm any, m any, found any) any {
	if (b >= nb) {
		return found
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR5uaFindEp(blks, alWrap((b + 1)), nb, bnm, pidx, pnm, m, found)
		} else {
			r := xaAirR5uaFepOps(xaAirTermArgs(tm), bnm, pidx, pnm, m, found)
			if alEq(r, alSym("bad")) {
				return alSym("bad")
			} else {
				return xaAirR5uaFindEp(blks, alWrap((b + 1)), nb, bnm, pidx, pnm, m, r)
			}
		}
	}
}

// local
func xaAirR5uaFepOps(ops any, bnm any, pidx int64, pnm any, m any, found any) any {
	if (ops == nil) {
		return found
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), bnm)) {
			as := xaAirVOpArg2(a)
			if ((pidx >= xaListLen(as)) || (!(alEq(xaAirVOpTag(nth(pidx, as)), alSym("var"))))) {
				return alSym("bad")
			} else {
				vn := xaAirVOpArg1(nth(pidx, as))
				if alEqual(vn, pnm) {
					return xaAirR5uaFepOps(alTail(ops), bnm, pidx, pnm, m, found)
				} else if alHas(m, vn) {
					ep := alGet(m, vn)
					if ((found == nil) || alEqual(found, ep)) {
						return xaAirR5uaFepOps(alTail(ops), bnm, pidx, pnm, m, ep)
					} else {
						return alSym("bad")
					}
				} else {
					return alSym("bad")
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR5uaFepOps(alCons(nth(2, a), alTail(ops)), bnm, pidx, pnm, m, found)
		} else {
			return xaAirR5uaFepOps(alTail(ops), bnm, pidx, pnm, m, found)
		}
	}
}

// local
func xaAirR5uaLhPs(ps any, idx int64, blks []any, nb int64, bnm any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		ep := func() any { if alEqual(alStr(xaAirVParamType(p)), "val") { return xaAirR5uaFindEp(blks, 0, nb, bnm, idx, pnm, m, nil) }; return nil }()
		m1 := func() any { if ((!(ep == nil)) && (!(alEq(ep, alSym("bad"))))) { return alPut(m, pnm, ep) }; return m }()
		return xaAirR5uaLhPs(alTail(ps), alWrap((idx + 1)), blks, nb, bnm, m1)
	}
}

// Collect unboxed `i64` block params whose EVERY incoming arg is either `pnm`, `sext(i32)`, `sar (l.val.bits ranged-fix) 3`,
// or an `i32`-range immediate -> proven signed width `<= 49` (or `<= 32` if `[-2^31, 2^31-1]`)!
// local
func xaAirR5uaI32Bparams(blks []any, nb int64, it any, swM any) any {
	return xaAirR5uaIbpLoop(blks, 1, nb, it, swM)
}

// local
func xaAirR5uaIbpLoop(blks []any, b int64, nb int64, it any, swM any) any {
	if (b >= nb) {
		return swM
	} else {
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(it, bnm)) {
			return xaAirR5uaIbpLoop(blks, alWrap((b + 1)), nb, it, swM)
		} else {
			return xaAirR5uaIbpLoop(
				blks,
				alWrap((b + 1)),
				nb,
				it,
				xaAirR5uaIbpPs(xaAirBlkParams(blk), 0, blks, nb, bnm, swM),
			)
		}
	}
}

// local
func xaAirR5uaIbpPs(ps any, idx int64, blks []any, nb int64, bnm any, swM any) any {
	if (ps == nil) {
		return swM
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		w := func() any { if alEqual(alStr(xaAirVParamType(p)), "i64") { return xaAirR5uaIbpWidth(blks, 0, nb, bnm, idx, pnm, swM, 0) }; return -1 }()
		sw1 := func() any { if ((w > 0) && (w <= 36)) { return alPut(swM, pnm, w) }; return swM }()
		return xaAirR5uaIbpPs(alTail(ps), alWrap((idx + 1)), blks, nb, bnm, sw1)
	}
}

// local
func xaAirR5uaIbpWidth(blks []any, b int64, nb int64, bnm any, pidx int64, pnm any, swM any, mx int64) any {
	if ((mx < 0) || (b >= nb)) {
		return mx
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR5uaIbpWidth(blks, alWrap((b + 1)), nb, bnm, pidx, pnm, swM, mx)
		} else {
			r := xaAirR5uaIbpOps(xaAirTermArgs(tm), bnm, pidx, pnm, swM, mx)
			return xaAirR5uaIbpWidth(blks, alWrap((b + 1)), nb, bnm, pidx, pnm, swM, r)
		}
	}
}

// local
func xaAirR5uaIbpOps(ops any, bnm any, pidx int64, pnm any, swM any, mx int64) any {
	if ((mx < 0) || (ops == nil)) {
		return mx
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), bnm)) {
			as := xaAirVOpArg2(a)
			if (pidx >= xaListLen(as)) {
				return -1
			} else {
				op := nth(pidx, as)
				otg := xaAirVOpTag(op)
				w := func() any {
					if (alEq(otg, alSym("var")) && alEqual(xaAirVOpArg1(op), pnm)) {
						return 1
					} else if alEq(otg, alSym("var")) {
						vw := alGet(swM, xaAirVOpArg1(op))
						if (vw == nil) {
							return -1
						} else {
							return vw
						}
					} else if alEq(otg, alSym("imm-i")) {
						v := xaAirVOpArg1(op)
						if (alTruthy(xaAirS3FixnumP(v)) && (v >= -2147483648) && (v <= 2147483647)) {
							return 32
						} else {
							return -1
						}
					} else {
						return -1
					}
				}()
				if (w < 0) {
					return -1
				} else {
					return xaAirR5uaIbpOps(
						alTail(ops),
						bnm,
						pidx,
						pnm,
						swM,
						func() any { if (w > mx) { return w }; return mx }(),
					)
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR5uaIbpOps(alCons(nth(2, a), alTail(ops)), bnm, pidx, pnm, swM, mx)
		} else {
			return xaAirR5uaIbpOps(alTail(ops), bnm, pidx, pnm, swM, mx)
		}
	}
}

// Check whether an operand `op` has a ZERO-COST / HOISTED untagged representation in `ut-m` (`'imm`, `'shl`, `'vb-inv`, `'bin`)!
// local
func xaAirR5uaOpUt(op any, swM any, utM any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		v := xaAirVOpArg1(op)
		if alHas(utM, v) {
			return alCons(alGet(swM, v), alGet(utM, v))
		} else {
			return nil
		}
	} else if alEq(tg, alSym("imm-i")) {
		c := xaAirVOpArg1(op)
		if (alTruthy(xaAirS3FixnumP(c)) && (c >= -1073741824) && (c <= 1073741824) && ((c & 7) == 0)) {
			return alCons(32, []any{alSym("imm"), alDiv(c, 8)})
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when param `p` carries `(fix)` and `(range lo hi)` with `-2^31 <= lo <= hi <= 2^31-1`.
// local
func xaAirR5uaI32FixP(p any) any {
	if ((!(alEqual(alStr(xaAirVParamType(p)), "val"))) || (xaListLen(p) < 3)) {
		return nil
	} else {
		return xaAirR5uaI32fFacts(nth(2, p), nil, nil)
	}
}

// local
func xaAirR5uaI32fFacts(fs any, hf any, hr any) any {
	if (fs == nil) {
		return alAnd(hf, func() any { return hr })
	} else if alEqual(alStr(alHead(fs)), "fix") {
		return xaAirR5uaI32fFacts(alTail(fs), true, hr)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		(xaListLen(alHead(fs)) == 3) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		alTruthy(xaAirS3FixnumP(nth(2, alHead(fs)))) &&
		(nth(1, alHead(fs)) >= -2147483648) &&
		(nth(2, alHead(fs)) <= 2147483647)) {
		return xaAirR5uaI32fFacts(alTail(fs), hf, true)
	} else {
		return xaAirR5uaI32fFacts(alTail(fs), hf, hr)
	}
}

// local
func xaAirR5uaCollectI32f(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5uaCollectI32f(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR5uaCi32Ps(xaAirBlkParams(alVecRef(blks, b)), m),
		)
	}
}

// local
func xaAirR5uaCi32Ps(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		m1 := func() any { if alTruthy(xaAirR5uaI32FixP(p)) { return alPut(m, xaAirVParamName(p), true) }; return m }()
		return xaAirR5uaCi32Ps(alTail(ps), m1)
	}
}

// local
func xaAirR5uaScanIv(vt any, iv []any, i int64, n int64, invRf any, i32fM any, swM any, utM any) any {
	if (i >= n) {
		return []any{swM, utM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		isI64 := ((!(d == nil)) && alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64"))
		if (!alTruthy(isI64)) {
			return xaAirR5uaScanIv(vt, iv, alWrap((i + 1)), n, invRf, i32fM, swM, utM)
		} else {
			if (alEqual(op, "l.sext") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alTruthy(func() any {
					sty := alStr(xaAirVOpType(nth(1, as), vt))
					return (alEqual(sty, "i32") || alEqual(sty, "i16") || alEqual(sty, "i8") || alEqual(sty, "b1"))
				}())) {
				return xaAirR5uaScanIv(vt, iv, alWrap((i + 1)), n, invRf, i32fM, alPut(swM, d, 32), utM)
			} else if (alEqual(op, "l.sar") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
				alTruthy(func() any {
					w0 := alGet(swM, xaAirVOpArg1(nth(0, as)))
					return ((!(w0 == nil)) && (w0 > 3) && (w0 <= 39))
				}())) {
				return xaAirR5uaScanIv(
					vt,
					iv,
					alWrap((i + 1)),
					n,
					invRf,
					i32fM,
					alPut(swM, d, alWrap((alGet(swM, xaAirVOpArg1(nth(0, as))) - 3))),
					utM,
				)
			} else if (alEqual(op, "l.val.bits") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alHas(invRf, xaAirVOpArg1(alHead(as)))) {
				ep := alGet(invRf, xaAirVOpArg1(alHead(as)))
				return xaAirR5uaScanIv(
					vt,
					iv,
					alWrap((i + 1)),
					n,
					invRf,
					i32fM,
					alPut(swM, d, 49),
					alPut(utM, d, []any{alSym("vb"), ep}),
				)
			} else if (alEqual(op, "l.val.bits") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alHas(i32fM, xaAirVOpArg1(alHead(as)))) {
				return xaAirR5uaScanIv(vt, iv, alWrap((i + 1)), n, invRf, i32fM, alPut(swM, d, 35), utM)
			} else if (alEqual(op, "l.shl") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
				x := xaAirVOpArg1(nth(0, as))
				k := xaAirVOpArg1(nth(1, as))
				wx := alGet(swM, x)
				if ((!(wx == nil)) && (wx > 0) && (wx <= 36) && (k >= 3) && (k <= 16)) {
					return xaAirR5uaScanIv(
						vt,
						iv,
						alWrap((i + 1)),
						n,
						invRf,
						i32fM,
						alPut(swM, d, alWrap((wx + k))),
						alPut(utM, d, []any{alSym("shl"), x, k}),
					)
				} else {
					return xaAirR5uaScanIv(vt, iv, alWrap((i + 1)), n, invRf, i32fM, swM, utM)
				}
			} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
				u0 := xaAirR5uaOpUt(nth(0, as), swM, utM)
				u1 := xaAirR5uaOpUt(nth(1, as), swM, utM)
				if ((!(u0 == nil)) && (!(u1 == nil)) && (alHead(u0) <= 56) && (alHead(u1) <= 56)) {
					mx := func() any { if (alHead(u0) > alHead(u1)) { return alHead(u0) }; return alHead(u1) }()
					return xaAirR5uaScanIv(
						vt,
						iv,
						alWrap((i + 1)),
						n,
						invRf,
						i32fM,
						alPut(swM, d, alWrap((mx + 1))),
						alPut(utM, d, []any{alSym("bin"), op, alTail(u0), alTail(u1)}),
					)
				} else {
					return xaAirR5uaScanIv(vt, iv, alWrap((i + 1)), n, invRf, i32fM, swM, utM)
				}
			} else {
				return xaAirR5uaScanIv(vt, iv, alWrap((i + 1)), n, invRf, i32fM, swM, utM)
			}
		}
	}
}

// local
func xaAirR5uaScanRpo(rpo any, blocks []any, vt any, invRf any, i32fM any, swM any, utM any) any {
	if (rpo == nil) {
		return []any{swM, utM}
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, alHead(rpo)))
		r := xaAirR5uaScanIv(vt, iv, 0, alLen(iv), invRf, i32fM, swM, utM)
		return xaAirR5uaScanRpo(alTail(rpo), blocks, vt, invRf, i32fM, nth(0, r), nth(1, r))
	}
}

// local
func xaAirR5uaEmitLeaf(node any, vt any, taken any, hoistM any) any {
	tg := alHead(node)
	if alEq(tg, alSym("imm")) {
		return []any{[]any{alSym("imm-i"), nth(1, node)}, nil, taken, hoistM}
	} else if alEq(tg, alSym("shl")) {
		x := nth(1, node)
		k := nth(2, node)
		if (k == 3) {
			return []any{[]any{alSym("var"), x}, nil, taken, hoistM}
		} else {
			tn := xaAirOptLoopFreshBlk("_r5us_", "", alLen(taken), vt, taken)
			ins := xaAirMkInst(
				[]any{[]any{tn, "i64"}},
				"l.shl",
				[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), alWrap((k - 3))}},
				nil,
				nil,
				nil,
			)
			return []any{[]any{alSym("var"), tn}, []any{ins}, alPut(taken, tn, true), hoistM}
		}
	} else if alEq(tg, alSym("vb")) {
		ep := nth(1, node)
		if alHas(hoistM, ep) {
			return []any{[]any{alSym("var"), nth(1, alGet(hoistM, ep))}, nil, taken, hoistM}
		} else {
			hv := xaAirOptLoopFreshBlk("_r5hb_", "", alLen(taken), vt, taken)
			tk1 := alPut(taken, hv, true)
			hs := xaAirOptLoopFreshBlk("_r5hs_", "", alLen(tk1), vt, tk1)
			tk2 := alPut(tk1, hs, true)
			return []any{[]any{alSym("var"), hs}, nil, tk2, alPut(hoistM, ep, []any{hv, hs})}
		}
	} else {
		return nil
	}
}

// local
func xaAirR5uaEmitSub(node any, vt any, taken any, hoistM any) any {
	if (!(alEq(alHead(node), alSym("bin")))) {
		return xaAirR5uaEmitLeaf(node, vt, taken, hoistM)
	} else {
		r0 := xaAirR5uaEmitLeaf(nth(2, node), vt, taken, hoistM)
		if (r0 == nil) {
			return nil
		} else {
			r1 := xaAirR5uaEmitLeaf(nth(3, node), vt, nth(2, r0), nth(3, r0))
			if (r1 == nil) {
				return nil
			} else {
				tn := xaAirOptLoopFreshBlk("_r5ua_", "", alLen(nth(2, r1)), vt, nth(2, r1))
				ins := xaAirMkInst([]any{[]any{tn, "i64"}}, nth(1, node), []any{nth(0, r0), nth(0, r1)}, nil, nil, nil)
				return []any{
					[]any{alSym("var"), tn},
					alCons(ins, xaAppendFast(nth(1, r1), nth(1, r0))),
					alPut(nth(2, r1), tn, true),
					nth(3, r1),
				}
			}
		}
	}
}

// First pass on `blks`: fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) to TRUE when `d` is proven `sw <= 58`
// and a dominating single-pred true-edge checked `(l.ult s L)` where `s = (l.sar d 3)` (`0 <= s < L <= 2^58 => d >= 0`)!
// local
func xaAirR5uaCollectSar3(blks []any, b int64, nb int64, swM any, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5uaCollectSar3(
			blks,
			alWrap((b + 1)),
			nb,
			swM,
			xaAirR5uaCs3Iv(
				xaAirBlkInsts(alVecRef(blks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blks, b))),
				swM,
				m,
			),
		)
	}
}

// local
func xaAirR5uaCs3Iv(iv []any, i int64, n int64, swM any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
			alTruthy(func() any {
				w := alGet(swM, xaAirVOpArg1(nth(0, as)))
				return ((!(w == nil)) && (w <= 58))
			}())) {
			return xaAirR5uaCs3Iv(iv, alWrap((i + 1)), n, swM, alPut(m, d, xaAirVOpArg1(nth(0, as))))
		} else {
			return xaAirR5uaCs3Iv(iv, alWrap((i + 1)), n, swM, m)
		}
	}
}

// Collect set of `i64` vars proven to be `0 <= L <= 2^60`: vector lengths `(l.load i64 i32vec 3)` and
// `(l.select cond (l.sub len K) 0)` ONLY when `cond` is literally `(l.uge len (i K))` for the exact same `(len, K)`!
// local
func xaAirR5uaCollectPosLim(fn any, rpo any, blks []any, ivSet any, lset any) any {
	if (rpo == nil) {
		return lset
	} else {
		return xaAirR5uaCollectPosLim(
			fn,
			alTail(rpo),
			blks,
			ivSet,
			xaAirR5uaCplIv(
				xaAirBlkInsts(alVecRef(blks, alHead(rpo))),
				0,
				alLen(xaAirBlkInsts(alVecRef(blks, alHead(rpo)))),
				ivSet,
				lset,
				map[any]any{},
				map[any]any{},
			),
		)
	}
}

// local
func xaAirR5uaI32vecParams(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		ok := alAnd((xaListLen(p) >= 3), func() any { return alHead(xaAirR4PvecFacts(nth(2, p), nil, -1)) })
		return xaAirR5uaI32vecParams(
			alTail(ps),
			func() any { if alTruthy(ok) { return alPut(m, pnm, true) }; return m }(),
		)
	}
}

// local
func xaAirR5uaCplIv(iv []any, i int64, n int64, ivSet any, lset any, subM any, ugeM any) any {
	if (i >= n) {
		return lset
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.load") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(ivSet, xaAirVOpArg1(nth(1, as))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 3)) {
			return xaAirR5uaCplIv(iv, alWrap((i + 1)), n, ivSet, alPut(lset, d, true), subM, ugeM)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.uge") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(lset, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 1048576)) {
			return xaAirR5uaCplIv(
				iv,
				alWrap((i + 1)),
				n,
				ivSet,
				lset,
				subM,
				alPut(ugeM, d, alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))),
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.sub") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(lset, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 1048576)) {
			return xaAirR5uaCplIv(
				iv,
				alWrap((i + 1)),
				n,
				ivSet,
				lset,
				alPut(subM, d, alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))),
				ugeM,
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(ugeM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(subM, xaAirVOpArg1(nth(1, as))) &&
			alEqual(alGet(ugeM, xaAirVOpArg1(nth(0, as))), alGet(subM, xaAirVOpArg1(nth(1, as)))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 0)) {
			return xaAirR5uaCplIv(iv, alWrap((i + 1)), n, ivSet, alPut(lset, d, true), subM, ugeM)
		} else {
			return xaAirR5uaCplIv(iv, alWrap((i + 1)), n, ivSet, lset, subM, ugeM)
		}
	}
}

// Collect `c -> d` for `(c = l.ult s L)` where `s = (l.sar d 3)`, `d` has `sw <= 58`, and `0 <= L < 2^63`!
// local
func xaAirR5uaCollectUltD(blks []any, b int64, nb int64, sar3M any, posLim any, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5uaCollectUltD(
			blks,
			alWrap((b + 1)),
			nb,
			sar3M,
			posLim,
			xaAirR5uaCudIv(
				xaAirBlkInsts(alVecRef(blks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blks, b))),
				sar3M,
				posLim,
				m,
			),
		)
	}
}

// local
func xaAirR5uaCudIv(iv []any, i int64, n int64, sar3M any, posLim any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.ult") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(sar3M, xaAirVOpArg1(nth(0, as))) &&
			alTruthy(func() any {
				op1 := nth(1, as)
				return alOr(
					(alEq(xaAirVOpTag(op1), alSym("var")) && alHas(posLim, xaAirVOpArg1(op1))),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(op1), alSym("imm-i")),
							func() any {
								return alAnd(xaAirS3FixnumP(xaAirVOpArg1(op1)), func() any { return (xaAirVOpArg1(op1) >= 0) })
							},
						)
					},
				)
			}())) {
			return xaAirR5uaCudIv(
				iv,
				alWrap((i + 1)),
				n,
				sar3M,
				posLim,
				alPut(m, d, alGet(sar3M, xaAirVOpArg1(nth(0, as)))),
			)
		} else {
			return xaAirR5uaCudIv(iv, alWrap((i + 1)), n, sar3M, posLim, m)
		}
	}
}

// local
func xaAirR5uaDomNonnegP(b int64, blocks []any, idom any, pc any, it any, ultD any, dnm any, fuel int64) any {
	if ((b <= 0) || (fuel <= 0)) {
		return nil
	} else {
		p := func() any { if vecp(idom) { return alVecRef(idom, b) }; return alGet(idom, b) }()
		if ((p == nil) || (p < 0) || (p == b)) {
			return nil
		} else {
			pblk := alVecRef(blocks, p)
			ptm := xaAirBlkTerm(pblk)
			bnm := alStr(xaAirBlkName(alVecRef(blocks, b)))
			hit := (alEqual(alGet(pc, b), 1) &&
				(!(alHas(it, bnm))) &&
				(!(ptm == nil)) &&
				alEqual(alStr(xaAirTermOp(ptm)), "br") &&
				(xaListLen(xaAirTermArgs(ptm)) >= 3) &&
				alEq(xaAirVOpTag(nth(0, xaAirTermArgs(ptm))), alSym("var")) &&
				alEqual(alGet(ultD, xaAirVOpArg1(nth(0, xaAirTermArgs(ptm)))), dnm) &&
				alEq(xaAirVOpTag(nth(1, xaAirTermArgs(ptm))), alSym("blk-ref")) &&
				alEqual(alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(ptm)))), bnm) &&
				alEq(xaAirVOpTag(nth(2, xaAirTermArgs(ptm))), alSym("blk-ref")) &&
				(!(alEqual(alStr(xaAirVOpArg1(nth(2, xaAirTermArgs(ptm)))), bnm))))
			if alTruthy(hit) {
				return true
			} else {
				return xaAirR5uaDomNonnegP(p, blocks, idom, pc, it, ultD, dnm, alWrap((fuel - 1)))
			}
		}
	}
}

// Fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) when `d` is proven `0 <= d <= 2^58` by dominating `l.ult (d>>3) L`!
// local
func xaAirR5uaFoldGe0Iv(iv []any, i int64, n int64, b int64, blocks []any, idom any, pc any, it any, ultD any, addM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		add1 := func() any {
			if ((!(d == nil)) &&
				alEqual(op, "l.add") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) >= 0) &&
				(xaAirVOpArg1(nth(1, as)) <= 1048576)) {
				return alPut(addM, d, xaAirVOpArg1(nth(0, as)))
			} else {
				return addM
			}
		}()
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alEqual(op, "l.ge") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0) &&
			alHas(add1, xaAirVOpArg1(nth(0, as))) &&
			alTruthy(xaAirR5uaDomNonnegP(b, blocks, idom, pc, it, ultD, alGet(add1, xaAirVOpArg1(nth(0, as))), 24))) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.eq",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR5uaFoldGe0Iv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				blocks,
				idom,
				pc,
				it,
				ultD,
				add1,
				alCons(ni, acc),
				true,
			)
		} else {
			return xaAirR5uaFoldGe0Iv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				blocks,
				idom,
				pc,
				it,
				ultD,
				add1,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR5uaFoldGe0Blks(blks []any, b int64, nb int64, idom any, pc any, it any, ultD any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR5uaFoldGe0Iv(iv, 0, alLen(iv), b, blks, idom, pc, it, ultD, map[any]any{}, nil, nil)
		if alTruthy(alTail(r)) {
			return xaAirR5uaFoldGe0Blks(
				blks,
				alWrap((b + 1)),
				nb,
				idom,
				pc,
				it,
				ultD,
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				), acc),
				true,
			)
		} else {
			return xaAirR5uaFoldGe0Blks(blks, alWrap((b + 1)), nb, idom, pc, it, ultD, alCons(blk, acc), chg)
		}
	}
}

// Count non-cold uses of every SSA var (and map `d -> s` for `s = l.sar d 3` so cold-block uses of `d` can be
// rematerialized as `(l.shl s 3)` right inside the cold block, completely killing `d` on the hot path!).
// local
func xaAirR5uaHotUc(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) {
			return xaAirR5uaHotUc(blks, alWrap((b + 1)), nb, m)
		} else {
			iv := xaAirBlkInsts(blk)
			tm := xaAirBlkTerm(blk)
			m1 := xaAirR5UcIv(iv, 0, alLen(iv), m)
			m2 := func() any { if (tm == nil) { return m1 }; return xaAirR4scCountOps(xaAirTermArgs(tm), m1) }()
			return xaAirR5uaHotUc(blks, alWrap((b + 1)), nb, m2)
		}
	}
}

// Verify every cold use of `d` lies in a block dominated by `s-blk` (so `(l.shl s 3)` is 100% SSA-valid!).
// local
func xaAirR5uaColdDomOk(blks []any, b int64, nb int64, sBlk int64, idom any, d any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
			alTruthy(xaAirR4jpUsesInP([]any{b}, blks, d)) &&
			(!(alTruthy(xaAirR1DomP(sBlk, b, idom, nb))))) {
			return nil
		} else {
			return xaAirR5uaColdDomOk(blks, alWrap((b + 1)), nb, sBlk, idom, d)
		}
	}
}

// Rematerialize `d` as `(l.shl s 3)` at top of each cold block that uses `d` (for every `(d -> s)` in `remat-m`)!
// local
func xaAirR5uaRematCold(blks []any, b int64, nb int64, rematM any, vt any, taken any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		if (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")))) {
			return xaAirR5uaRematCold(blks, alWrap((b + 1)), nb, rematM, vt, taken, alCons(blk, acc))
		} else {
			rr := xaAirR5uaRematOneBlk(mapKeys(rematM), blk, b, rematM, vt, taken, map[any]any{}, nil)
			if (nth(2, rr) == nil) {
				return xaAirR5uaRematCold(blks, alWrap((b + 1)), nb, rematM, vt, nth(0, rr), alCons(blk, acc))
			} else {
				sm := nth(1, rr)
				iv0 := xaAirBlkInsts(blk)
				tm0 := xaAirBlkTerm(blk)
				iv1 := xaAirR2rlSubInsts(iv0, sm)
				tm1 := func() any {
					if (tm0 == nil) {
						return nil
					} else {
						return xaAirMkTerm(
							xaAirTermOp(tm0),
							xaAirOptSubstOps(xaAirTermArgs(tm0), sm, nil),
							xaAirTermSrc(tm0),
							xaAirTermAttrs(tm0),
						)
					}
				}()
				iv2 := xaAirListToVec(xaAppendFast(reverse(nth(2, rr)), reverse(xaAirOptGvnPrefix(iv1, 0, alLen(iv1), nil))))
				nbk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv2, tm1, xaAirBlkAttrs(blk))
				return xaAirR5uaRematCold(blks, alWrap((b + 1)), nb, rematM, vt, nth(0, rr), alCons(nbk, acc))
			}
		}
	}
}

// local
func xaAirR5uaRematOneBlk(ks any, blk any, b int64, rematM any, vt any, taken any, sm any, insAcc any) any {
	if (ks == nil) {
		return []any{taken, sm, insAcc}
	} else {
		d := alHead(ks)
		s := alGet(rematM, d)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		used := alOr(
			xaAirR4jpIvUses(iv, 0, alLen(iv), d),
			func() any {
				return ((!(tm == nil)) && alHas(xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{}), d))
			},
		)
		if (!alTruthy(used)) {
			return xaAirR5uaRematOneBlk(alTail(ks), blk, b, rematM, vt, taken, sm, insAcc)
		} else {
			tn := xaAirOptLoopFreshBlk("_r5rm_", "", alWrap((b + alLen(taken))), vt, taken)
			sh := xaAirMkInst(
				[]any{[]any{tn, "i64"}},
				"l.shl",
				[]any{[]any{alSym("var"), s}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			return xaAirR5uaRematOneBlk(
				alTail(ks),
				blk,
				b,
				rematM,
				vt,
				alPut(taken, tn, true),
				alPut(sm, d, []any{alSym("var"), tn}),
				alCons(sh, insAcc),
			)
		}
	}
}

// Rewrite `(l.sar x 3)` when `x` is a `'bin` node in `ut-m` AND either `uc[x] == 1` OR `hot-uc[x] == 1` with all cold
// uses dominated by `b` (rematerializing `x = s << 3` inside cold blocks so `x` dies 100% on the hot path!).
// local
func xaAirR5uaRwIv(iv []any, i int64, n int64, b int64, blks []any, nb int64, idom any, utM any, ucM any, hucM any, vt any, taken any, hoistM any, rematM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			taken,
			hoistM,
			rematM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		x := func() any {
			if (alEqual(op, "l.sar") &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
				alHas(utM, xaAirVOpArg1(nth(0, as))) &&
				alEq(alHead(alGet(utM, xaAirVOpArg1(nth(0, as)))), alSym("bin"))) {
				return xaAirVOpArg1(nth(0, as))
			} else {
				return nil
			}
		}()
		allOne := ((!(x == nil)) && alEqual(alGet(ucM, x), 1))
		coldOk := alAnd(
			(!(x == nil)),
			func() any {
				return alAnd(
					(!alTruthy(allOne)),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, b)), "cold")))),
							func() any {
								return alAnd(
									alEqual(alGet(hucM, x), 1),
									func() any {
										return alAnd((!(alHas(rematM, x))), func() any { return xaAirR5uaColdDomOk(blks, 0, nb, b, idom, x) })
									},
								)
							},
						)
					},
				)
			},
		)
		if (!(alTruthy(allOne) || alTruthy(coldOk))) {
			return xaAirR5uaRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				blks,
				nb,
				idom,
				utM,
				ucM,
				hucM,
				vt,
				taken,
				hoistM,
				rematM,
				alCons(ins, acc),
				chg,
			)
		} else {
			node := alGet(utM, x)
			r0 := xaAirR5uaEmitSub(nth(2, node), vt, taken, hoistM)
			r1 := func() any { if (r0 == nil) { return nil }; return xaAirR5uaEmitSub(nth(3, node), vt, nth(2, r0), nth(3, r0)) }()
			if (r1 == nil) {
				return xaAirR5uaRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blks,
					nb,
					idom,
					utM,
					ucM,
					hucM,
					vt,
					taken,
					hoistM,
					rematM,
					alCons(ins, acc),
					chg,
				)
			} else {
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					nth(1, node),
					[]any{nth(0, r0), nth(0, r1)},
					nil,
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				a1 := xaAppendFast(nth(1, r0), acc)
				a2 := xaAppendFast(nth(1, r1), a1)
				rm1 := func() any { if alTruthy(coldOk) { return alPut(rematM, x, d) }; return rematM }()
				return xaAirR5uaRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blks,
					nb,
					idom,
					utM,
					ucM,
					hucM,
					vt,
					nth(2, r1),
					nth(3, r1),
					rm1,
					alCons(ni, a2),
					true,
				)
			}
		}
	}
}

// local
func xaAirR5uaRwBlks(blks []any, b int64, nb int64, idom any, utM any, ucM any, hucM any, vt any, taken any, hoistM any, rematM any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(),
			hoistM,
			rematM,
			chg,
		}
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR5uaRwIv(
			iv,
			0,
			alLen(iv),
			b,
			blks,
			nb,
			idom,
			utM,
			ucM,
			hucM,
			vt,
			taken,
			hoistM,
			rematM,
			nil,
			nil,
		)
		if alTruthy(nth(4, r)) {
			return xaAirR5uaRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				idom,
				utM,
				ucM,
				hucM,
				vt,
				nth(1, r),
				nth(2, r),
				nth(3, r),
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				), acc),
				true,
			)
		} else {
			return xaAirR5uaRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				idom,
				utM,
				ucM,
				hucM,
				vt,
				nth(1, r),
				nth(2, r),
				nth(3, r),
				alCons(blk, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR5uaHoistInsts(ks any, hoistM any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		pnm := alHead(ks)
		pr := alGet(hoistM, pnm)
		hv := nth(0, pr)
		hs := nth(1, pr)
		i1 := xaAirMkInst(
			[]any{[]any{hv, "i64"}},
			"l.val.bits",
			[]any{[]any{alSym("var"), pnm}},
			nil,
			nil,
			nil,
		)
		i2 := xaAirMkInst(
			[]any{[]any{hs, "i64"}},
			"l.sar",
			[]any{[]any{alSym("var"), hv}, []any{alSym("imm-i"), 3}},
			nil,
			nil,
			nil,
		)
		return xaAirR5uaHoistInsts(alTail(ks), hoistM, alCons(i2, alCons(i1, acc)))
	}
}

// local
func xaAirR5uaPrefixEnd(iv []any, i int64, n int64) any {
	if (i >= n) {
		return i
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "h.refine") || alEqual(op, "h.arena.enter") || alEqual(op, "h.arena.exit")) {
			return xaAirR5uaPrefixEnd(iv, alWrap((i + 1)), n)
		} else {
			return i
		}
	}
}

// local
func xaAirR5uaRound(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
				invRf := xaAirR5uaCollectInv(blks, nb, predsM, it)
				i32fM := xaAirR5uaCollectI32f(blks, 0, nb, map[any]any{})
				sc0 := xaAirR5uaScanRpo(rpo, blks, vt, invRf, i32fM, map[any]any{}, map[any]any{})
				sw1 := xaAirR5uaI32Bparams(blks, nb, it, nth(0, sc0))
				sc1 := xaAirR5uaScanRpo(rpo, blks, vt, invRf, i32fM, sw1, map[any]any{})
				ivSet := xaAirR5uaI32vecParams(xaAirFnParams(fn), map[any]any{})
				posLim := xaAirR5uaCollectPosLim(fn, rpo, blks, ivSet, map[any]any{})
				sar3M := xaAirR5uaCollectSar3(blks, 0, nb, nth(0, sc1), map[any]any{})
				ultD := xaAirR5uaCollectUltD(blks, 0, nb, sar3M, posLim, map[any]any{})
				gr := xaAirR5uaFoldGe0Blks(blks, 0, nb, idom, pc, it, ultD, nil, nil)
				fMid := func() any { if alTruthy(alTail(gr)) { return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alHead(gr)))) }; return fn }()
				blks1 := xaAirFnBlocks(fMid)
				nb1 := alLen(blks1)
				bi1 := xaAirFnBlkidx(fMid)
				vt1 := xaAirFnValtbl(fMid)
				pri1 := xaAirOptBlksPri(blks1, bi1)
				preds1 := nth(0, pri1)
				rpo1 := nth(1, pri1)
				idom1 := nth(2, pri1)
				if (!(xaListLen(rpo1) == nb1)) {
					return fMid
				} else {
					it1 := xaAirDbpInstTgtsBlks(blks1, 0, nb1, map[any]any{})
					inv1 := xaAirR5uaCollectInv(blks1, nb1, preds1, it1)
					i32f1 := xaAirR5uaCollectI32f(blks1, 0, nb1, map[any]any{})
					sc2 := xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, map[any]any{}, map[any]any{})
					sw2 := xaAirR5uaI32Bparams(blks1, nb1, it1, nth(0, sc2))
					sc3 := xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, sw2, map[any]any{})
					ucM := xaAirR5UcBlks(blks1, 0, nb1, map[any]any{})
					hucM := xaAirR5uaHotUc(blks1, 0, nb1, map[any]any{})
					rw := xaAirR5uaRwBlks(
						blks1,
						0,
						nb1,
						idom1,
						nth(1, sc3),
						ucM,
						hucM,
						vt1,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						nil,
						nil,
					)
					if (!(alTruthy(nth(3, rw)))) {
						return fMid
					} else {
						b1 := nth(0, rw)
						hm := nth(1, rw)
						rm := nth(2, rw)
						b1b := func() any { if (alLen(rm) == 0) { return b1 }; return xaAirR5uaRematCold(b1, 0, nb1, rm, vt1, map[any]any{}, nil) }()
						b2 := func() any {
							if (alLen(hm) == 0) {
								return b1b
							} else {
								e0 := alVecRef(b1b, 0)
								iv0 := xaAirBlkInsts(e0)
								n0 := alLen(iv0)
								pe := xaAirR5uaPrefixEnd(iv0, 0, n0)
								pre := reverse(xaAirOptGvnPrefix(iv0, 0, pe, nil))
								his := xaAirR5uaHoistInsts(mapKeys(hm), hm, nil)
								tail := reverse(xaAirOptGvnPrefix(iv0, pe, n0, nil))
								iv1 := xaAirListToVec(xaAppendFast(pre, xaAppendFast(his, tail)))
								ne0 := xaAirMkBlk(0, xaAirBlkName(e0), xaAirBlkParams(e0), iv1, xaAirBlkTerm(e0), xaAirBlkAttrs(e0))
								return xaAirR2ApplyEdits(b1b, 0, nb1, alPut(map[any]any{}, 0, ne0), nil)
							}
						}()
						fNext := xaAirOptLFnCore(xaAirOptRebuildFn(fMid, b2))
						return xaAirR5uaRound(fNext, alWrap((rem - 1)))
					}
				}
			}
		}
	}
}

func xaAirOptR5UntagAffineFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR5uaRound(fn, 2)
	}
}

// local
func xaAirR5rfMatch(blks []any, b int64, nb int64, bi any, pc any, it any, fn any, vt any) any {
	blk := alVecRef(blks, b)
	iv := xaAirBlkInsts(blk)
	n := alLen(iv)
	tm := xaAirBlkTerm(blk)
	if ((n < 1) ||
		(tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(xaAirTermAttrs(tm) == nil))) {
		return nil
	} else {
		ci := alVecRef(iv, alWrap((n - 1)))
		cd := xaAirR4OneDst(ci)
		cas := xaAirInstArgs(ci)
		tas := xaAirTermArgs(tm)
		if (!((!(cd == nil)) &&
			(xaAirInstFacts(ci) == nil) &&
			alEqual(alStr(xaAirInstOp(ci)), "l.ge") &&
			(xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, cas), vt)), "i64") &&
			alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, cas)), -2147483648) &&
			(xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), cd) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) {
			return nil
		} else {
			x := xaAirVOpArg1(nth(0, cas))
			b2id := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			failRef := nth(2, tas)
			if ((b2id == nil) ||
				(b2id == b) ||
				(b2id == 0) ||
				(!(alEqual(alGet(pc, b2id), 1))) ||
				alHas(it, alStr(xaAirBlkName(alVecRef(blks, b2id))))) {
				return nil
			} else {
				b2 := alVecRef(blks, b2id)
				iv2 := xaAirBlkInsts(b2)
				tm2 := xaAirBlkTerm(b2)
				if (pairp(xaAirBlkParams(b2)) ||
					(!(alLen(iv2) == 1)) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b2), "handler")) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b2), "loop-header")) ||
					(tm2 == nil) ||
					(!(alEqual(alStr(xaAirTermOp(tm2)), "br"))) ||
					(!(xaAirTermAttrs(tm2) == nil))) {
					return nil
				} else {
					ci2 := alVecRef(iv2, 0)
					cd2 := xaAirR4OneDst(ci2)
					cas2 := xaAirInstArgs(ci2)
					tas2 := xaAirTermArgs(tm2)
					if ((!(cd2 == nil)) &&
						(xaAirInstFacts(ci2) == nil) &&
						alEqual(alStr(xaAirInstOp(ci2)), "l.le") &&
						(xaListLen(cas2) == 2) &&
						alEq(xaAirVOpTag(nth(0, cas2)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, cas2)), x) &&
						alEq(xaAirVOpTag(nth(1, cas2)), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(1, cas2)), 2147483647) &&
						(xaListLen(tas2) >= 3) &&
						alEq(xaAirVOpTag(nth(0, tas2)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, tas2)), cd2) &&
						alEq(xaAirVOpTag(nth(1, tas2)), alSym("blk-ref")) &&
						alEqual(nth(2, tas2), failRef) &&
						(!(alHas(xaAirR4CollectVarsOps(xaAirVOpArg2(nth(1, tas2)), map[any]any{}), cd2))) &&
						(!(alHas(xaAirR4CollectVarsOps(xaAirVOpArg2(nth(2, tas2)), map[any]any{}), cd2))) &&
						(!(alHas(xaAirR4CollectVarsOps(xaAirVOpArg2(failRef), map[any]any{}), cd))) &&
						alTruthy(xaAirR4jtNoEsc(blks, 0, nb, b, alPut(map[any]any{}, cd, true))) &&
						alTruthy(xaAirR4jtNoEsc(blks, 0, nb, b2id, alPut(map[any]any{}, cd2, true))) &&
						alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(alPut(map[any]any{}, cd, true), cd2, true)))) {
						return []any{x, nth(1, tas2), failRef}
					} else {
						return nil
					}
				}
			}
		}
	}
}

// local
func xaAirR5rfScan(fn any, blks []any, b int64, nb int64, bi any, pc any, it any, vt any, taken any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		hit := xaAirR5rfMatch(blks, b, nb, bi, pc, it, fn, vt)
		if (hit == nil) {
			return xaAirR5rfScan(
				fn,
				blks,
				alWrap((b + 1)),
				nb,
				bi,
				pc,
				it,
				vt,
				taken,
				alCons(alVecRef(blks, b), acc),
				chg,
			)
		} else {
			blk := alVecRef(blks, b)
			iv := xaAirBlkInsts(blk)
			n := alLen(iv)
			x := nth(0, hit)
			okRef := nth(1, hit)
			failRef := nth(2, hit)
			tn := xaAirOptLoopFreshBlk("_r5rt_", "", b, vt, taken)
			tk1 := alPut(taken, tn, true)
			sn := xaAirOptLoopFreshBlk("_r5rs_", "", b, vt, tk1)
			tk2 := alPut(tk1, sn, true)
			cn := xaAirOptLoopFreshBlk("_r5rc_", "", b, vt, tk2)
			tk3 := alPut(tk2, cn, true)
			pre := reverse(xaAirOptGvnPrefix(iv, 0, alWrap((n - 1)), nil))
			iTr := xaAirMkInst(
				[]any{[]any{tn, "i32"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), x}},
				nil,
				nil,
				nil,
			)
			iSx := xaAirMkInst(
				[]any{[]any{sn, "i64"}},
				"l.sext",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), tn}},
				nil,
				nil,
				nil,
			)
			iEq := xaAirMkInst(
				[]any{[]any{cn, "b1"}},
				"l.eq",
				[]any{[]any{alSym("var"), sn}, []any{alSym("var"), x}},
				nil,
				nil,
				nil,
			)
			iv1 := xaAirListToVec(xaAppendFast(pre, []any{iTr, iSx, iEq}))
			tm1 := xaAirMkTerm(
				"br",
				[]any{[]any{alSym("var"), cn}, okRef, failRef},
				xaAirTermSrc(xaAirBlkTerm(blk)),
				nil,
			)
			nbk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk))
			return xaAirR5rfScan(fn, blks, alWrap((b + 1)), nb, bi, pc, it, vt, tk3, alCons(nbk, acc), true)
		}
	}
}

func xaAirOptR5I32RangeFuseFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			r := xaAirR5rfScan(fn, blks, 0, nb, bi, pc, it, vt, map[any]any{}, nil, nil)
			if alTruthy(alTail(r)) {
				return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alHead(r)))
			} else {
				return fn
			}
		}
	}
}

// Scan `blocks` for:
//  - `sh-m`: `s -> M` (`M = 2^k`) for `s = (l.shl x k)` (`1 <= k <= 6`) OR `s = (l.val.bits p)` where `p` has `(fix)` (`M = 8`)!
//  - `ac-m`: `a -> (cons s c)` for `a = (l.add s (i c))` (`s in sh-m`, `0 <= c <= 1048576`)
//  - `ul-m`: `cd -> (list s c L)` for `cd = (l.ult (l.add s c) (i L))`
//  - `ne-m`: `cd -> (cons s K)` for `cd = (l.eq s (i K))` / `(l.ne s (i K))` (`('eq s K)` / `('ne s K)`)
// local
func xaAirR5sbFixParams(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5sbFixParams(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR5sbFpPs(xaAirBlkParams(alVecRef(blks, b)), m),
		)
	}
}

// local
func xaAirR5sbFpPs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		isFix := alAnd(
			alEqual(alStr(xaAirVParamType(p)), "val"),
			func() any {
				return alAnd((xaListLen(p) >= 3), func() any { return xaAirR5sbHasFixP(nth(2, p)) })
			},
		)
		return xaAirR5sbFpPs(
			alTail(ps),
			func() any { if alTruthy(isFix) { return alPut(m, pnm, true) }; return m }(),
		)
	}
}

// local
func xaAirR5sbHasFixP(fs any) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alStr(alHead(fs)), "fix") {
		return true
	} else {
		return xaAirR5sbHasFixP(alTail(fs))
	}
}

// local
func xaAirR5sbScanIv(iv []any, i int64, n int64, fixM any, shM any, acM any, ulM any, eqM any) any {
	if (i >= n) {
		return []any{shM, acM, ulM, eqM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (d == nil) {
			return xaAirR5sbScanIv(iv, alWrap((i + 1)), n, fixM, shM, acM, ulM, eqM)
		} else {
			if (alEqual(op, "l.val.bits") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alHas(fixM, xaAirVOpArg1(alHead(as)))) {
				return xaAirR5sbScanIv(iv, alWrap((i + 1)), n, fixM, alPut(shM, d, 8), acM, ulM, eqM)
			} else if (alEqual(op, "l.shl") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) >= 1) &&
				(xaAirVOpArg1(nth(1, as)) <= 6)) {
				return xaAirR5sbScanIv(
					iv,
					alWrap((i + 1)),
					n,
					fixM,
					alPut(shM, d, alWrap(alShl(1, xaAirVOpArg1(nth(1, as))))),
					acM,
					ulM,
					eqM,
				)
			} else if (alEqual(op, "l.add") && (xaListLen(as) == 2)) {
				p0 := nth(0, as)
				p1 := nth(1, as)
				if (alEq(xaAirVOpTag(p0), alSym("var")) &&
					alHas(shM, xaAirVOpArg1(p0)) &&
					alEq(xaAirVOpTag(p1), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
					(xaAirVOpArg1(p1) >= 0) &&
					(xaAirVOpArg1(p1) <= 1048576)) {
					return xaAirR5sbScanIv(
						iv,
						alWrap((i + 1)),
						n,
						fixM,
						shM,
						alPut(acM, d, alCons(xaAirVOpArg1(p0), xaAirVOpArg1(p1))),
						ulM,
						eqM,
					)
				} else if (alEq(xaAirVOpTag(p1), alSym("var")) &&
					alHas(shM, xaAirVOpArg1(p1)) &&
					alEq(xaAirVOpTag(p0), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
					(xaAirVOpArg1(p0) >= 0) &&
					(xaAirVOpArg1(p0) <= 1048576)) {
					return xaAirR5sbScanIv(
						iv,
						alWrap((i + 1)),
						n,
						fixM,
						shM,
						alPut(acM, d, alCons(xaAirVOpArg1(p1), xaAirVOpArg1(p0))),
						ulM,
						eqM,
					)
				} else {
					return xaAirR5sbScanIv(iv, alWrap((i + 1)), n, fixM, shM, acM, ulM, eqM)
				}
			} else if (alEqual(op, "l.ult") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alHas(acM, xaAirVOpArg1(nth(0, as))) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) > 0) &&
				(xaAirVOpArg1(nth(1, as)) <= 1048576)) {
				pr := alGet(acM, xaAirVOpArg1(nth(0, as)))
				lv := xaAirVOpArg1(nth(1, as))
				if (alTail(pr) < lv) {
					return xaAirR5sbScanIv(
						iv,
						alWrap((i + 1)),
						n,
						fixM,
						shM,
						acM,
						alPut(ulM, d, []any{alHead(pr), alTail(pr), lv}),
						eqM,
					)
				} else {
					return xaAirR5sbScanIv(iv, alWrap((i + 1)), n, fixM, shM, acM, ulM, eqM)
				}
			} else if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
				return xaAirR5sbScanIv(
					iv,
					alWrap((i + 1)),
					n,
					fixM,
					shM,
					acM,
					ulM,
					alPut(eqM, d, []any{alEqual(op, "l.eq"), xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as))}),
				)
			} else {
				return xaAirR5sbScanIv(iv, alWrap((i + 1)), n, fixM, shM, acM, ulM, eqM)
			}
		}
	}
}

// local
func xaAirR5sbScanRpo(rpo any, blocks []any, fixM any, shM any, acM any, ulM any, eqM any) any {
	if (rpo == nil) {
		return []any{shM, acM, ulM, eqM}
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, alHead(rpo)))
		r := xaAirR5sbScanIv(iv, 0, alLen(iv), fixM, shM, acM, ulM, eqM)
		return xaAirR5sbScanRpo(alTail(rpo), blocks, fixM, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
	}
}

// local
func xaAirR5sbDomCoveredP(b int64, blocks []any, idom any, pc any, it any, ulM any, s any, c2 int64, lv int64, m int64, fuel int64) any {
	if ((b <= 0) || (fuel <= 0)) {
		return nil
	} else {
		p := func() any { if vecp(idom) { return alVecRef(idom, b) }; return alGet(idom, b) }()
		if ((p == nil) || (p < 0) || (p == b)) {
			return nil
		} else {
			pblk := alVecRef(blocks, p)
			ptm := xaAirBlkTerm(pblk)
			bnm := alStr(xaAirBlkName(alVecRef(blocks, b)))
			hit := alAnd(
				alEqual(alGet(pc, b), 1),
				func() any {
					return alAnd(
						(!(alHas(it, bnm))),
						func() any {
							return alAnd(
								(!(ptm == nil)),
								func() any {
									return alAnd(
										alEqual(alStr(xaAirTermOp(ptm)), "br"),
										func() any {
											return alAnd(
												(xaListLen(xaAirTermArgs(ptm)) >= 3),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(0, xaAirTermArgs(ptm))), alSym("var")),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(1, xaAirTermArgs(ptm))), alSym("blk-ref")),
																func() any {
																	return alAnd(
																		alEqual(alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(ptm)))), bnm),
																		func() any {
																			return alAnd(
																				alEq(xaAirVOpTag(nth(2, xaAirTermArgs(ptm))), alSym("blk-ref")),
																				func() any {
																					return alAnd(
																						(!(alEqual(alStr(xaAirVOpArg1(nth(2, xaAirTermArgs(ptm)))), bnm))),
																						func() any {
																							return func() any {
																								u := alGet(ulM, xaAirVOpArg1(nth(0, xaAirTermArgs(ptm))))
																								return ((!(u == nil)) &&
																									alEqual(nth(0, u), s) &&
																									(nth(2, u) == lv) &&
																									(nth(1, u) <= c2) &&
																									(alDiv(alWrap((alWrap((lv - 1)) - nth(1, u))), m) == alDiv(alWrap((alWrap((lv - 1)) - c2)), m)))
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
			if alTruthy(hit) {
				return true
			} else {
				return xaAirR5sbDomCoveredP(p, blocks, idom, pc, it, ulM, s, c2, lv, m, alWrap((fuel - 1)))
			}
		}
	}
}

// True when a dominating single-pred branch proves `s != kval`!
// local
func xaAirR5sbDomNeP(b int64, blocks []any, idom any, pc any, it any, eqM any, s any, kval int64, fuel int64) any {
	if ((b <= 0) || (fuel <= 0)) {
		return nil
	} else {
		p := func() any { if vecp(idom) { return alVecRef(idom, b) }; return alGet(idom, b) }()
		if ((p == nil) || (p < 0) || (p == b)) {
			return nil
		} else {
			pblk := alVecRef(blocks, p)
			ptm := xaAirBlkTerm(pblk)
			bnm := alStr(xaAirBlkName(alVecRef(blocks, b)))
			hit := alAnd(
				alEqual(alGet(pc, b), 1),
				func() any {
					return alAnd(
						(!(alHas(it, bnm))),
						func() any {
							return alAnd(
								(!(ptm == nil)),
								func() any {
									return alAnd(
										alEqual(alStr(xaAirTermOp(ptm)), "br"),
										func() any {
											return alAnd(
												(xaListLen(xaAirTermArgs(ptm)) >= 3),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(0, xaAirTermArgs(ptm))), alSym("var")),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(1, xaAirTermArgs(ptm))), alSym("blk-ref")),
																func() any {
																	return alAnd(
																		alEq(xaAirVOpTag(nth(2, xaAirTermArgs(ptm))), alSym("blk-ref")),
																		func() any {
																			return func() any {
																				tNm := alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(ptm))))
																				fNm := alStr(xaAirVOpArg1(nth(2, xaAirTermArgs(ptm))))
																				isT := (alEqual(tNm, bnm) && (!(alEqual(fNm, bnm))))
																				isF := (alEqual(fNm, bnm) && (!(alEqual(tNm, bnm))))
																				eqi := alGet(eqM, xaAirVOpArg1(nth(0, xaAirTermArgs(ptm))))
																				return alAnd(
																					(!(eqi == nil)),
																					func() any {
																						return alAnd(
																							alEqual(nth(1, eqi), s),
																							func() any {
																								return alAnd(
																									alEqual(nth(2, eqi), kval),
																									func() any {
																										return alOr(
																											alAnd(nth(0, eqi), func() any { return isF }),
																											func() any {
																												return alAnd((!(alTruthy(nth(0, eqi)))), func() any { return isT })
																											},
																										)
																									},
																								)
																							},
																						)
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
			if alTruthy(hit) {
				return true
			} else {
				return xaAirR5sbDomNeP(p, blocks, idom, pc, it, eqM, s, kval, alWrap((fuel - 1)))
			}
		}
	}
}

// Rewrite `(l.ult (l.add s c) (i L))`:
//   (R5-5) dominated same-bucket stride BCE -> `(l.eq (i 0) (i 0))` (TRUE)
//   (R5-6) `0 < c <= M` and (`c < M` or `s != -M` dominates) -> `(l.ult s (i (L - c)))` (drops `lea c(s)`!)
// local
func xaAirR5sbRwIv(iv []any, i int64, n int64, b int64, blocks []any, idom any, pc any, it any, shM any, ulM any, eqM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		u := func() any { if (d == nil) { return nil }; return alGet(ulM, d) }()
		if ((u == nil) || (!(xaAirInstFacts(ins) == nil))) {
			return xaAirR5sbRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				blocks,
				idom,
				pc,
				it,
				shM,
				ulM,
				eqM,
				alCons(ins, acc),
				chg,
			)
		} else {
			s := nth(0, u)
			c := nth(1, u)
			lv := nth(2, u)
			m := alGet(shM, s)
			if alTruthy(xaAirR5sbDomCoveredP(b, blocks, idom, pc, it, ulM, s, c, lv, m, 28)) {
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					"l.eq",
					[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
					nil,
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaAirR5sbRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					idom,
					pc,
					it,
					shM,
					ulM,
					eqM,
					alCons(ni, acc),
					true,
				)
			} else if ((c > 0) &&
				(c <= m) &&
				(c < lv) &&
				((c < m) || alTruthy(xaAirR5sbDomNeP(b, blocks, idom, pc, it, eqM, s, alWrap((0 - m)), 24)))) {
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					"l.ult",
					[]any{[]any{alSym("var"), s}, []any{alSym("imm-i"), alWrap((lv - c))}},
					nil,
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaAirR5sbRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					idom,
					pc,
					it,
					shM,
					ulM,
					eqM,
					alCons(ni, acc),
					true,
				)
			} else {
				return xaAirR5sbRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					idom,
					pc,
					it,
					shM,
					ulM,
					eqM,
					alCons(ins, acc),
					chg,
				)
			}
		}
	}
}

// local
func xaAirR5sbRwBlks(blks []any, b int64, nb int64, idom any, pc any, it any, shM any, ulM any, eqM any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR5sbRwIv(iv, 0, alLen(iv), b, blks, idom, pc, it, shM, ulM, eqM, nil, nil)
		if alTruthy(alTail(r)) {
			return xaAirR5sbRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				idom,
				pc,
				it,
				shM,
				ulM,
				eqM,
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				), acc),
				true,
			)
		} else {
			return xaAirR5sbRwBlks(blks, alWrap((b + 1)), nb, idom, pc, it, shM, ulM, eqM, alCons(blk, acc), chg)
		}
	}
}

func xaAirOptR5StrideBceFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				fixM := xaAirR5sbFixParams(blks, 0, nb, map[any]any{})
				sc := xaAirR5sbScanRpo(rpo, blks, fixM, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
				r := xaAirR5sbRwBlks(blks, 0, nb, idom, pc, it, nth(0, sc), nth(2, sc), nth(3, sc), nil, nil)
				if alTruthy(alTail(r)) {
					return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alHead(r))))
				} else {
					return fn
				}
			}
		}
	}
}

// Collect `v -> w` for every `v = (l.fix.word w)` carrying `(attr tag0 t)` (where `l.val.bits(v) == w` identically!).
// local
func xaAirR5ubTag0Fws(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5ubTag0Fws(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR5ubT0Iv(xaAirBlkInsts(alVecRef(blks, b)), 0, alLen(xaAirBlkInsts(alVecRef(blks, b))), m),
		)
	}
}

// Verify `(attr tag0 t)` explicitly (reject `(attr tag0 nil)`!).
// local
func xaAirR5ubTag0TrueP(attrs any) any {
	if (attrs == nil) {
		return nil
	} else if (pairp(alHead(attrs)) &&
		alEqual(alStr(alHead(alHead(attrs))), "tag0") &&
		pairp(alTail(alHead(attrs))) &&
		alEq(alHead(alTail(alHead(attrs))), true)) {
		return true
	} else {
		return xaAirR5ubTag0TrueP(alTail(attrs))
	}
}

// local
func xaAirR5ubT0Iv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.fix.word") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alTruthy(xaAirR5ubTag0TrueP(xaAirInstAttrs(ins)))) {
			return xaAirR5ubT0Iv(iv, alWrap((i + 1)), n, alPut(m, d, xaAirVOpArg1(alHead(as))))
		} else {
			return xaAirR5ubT0Iv(iv, alWrap((i + 1)), n, m)
		}
	}
}

// Check every edge targeting `hnm` at param index `k`: every arg must be a `var`; backedges (dominated by `hbid`)
// MUST pass a `tag0` `l.fix.word` var (so zero `l.val.bits` is ever inserted inside the loop!).
// local
func xaAirR5ubEdgesOk(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, idom any, t0M any) any {
	if (b >= nb) {
		return true
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if ((tm == nil) || alTruthy(xaAirR5ubOpsOk(xaAirTermArgs(tm), b, hbid, hnm, k, idom, nb, t0M))) {
			return xaAirR5ubEdgesOk(blks, alWrap((b + 1)), nb, hbid, hnm, k, idom, t0M)
		} else {
			return nil
		}
	}
}

// local
func xaAirR5ubOpsOk(ops any, b int64, hbid int64, hnm any, k int64, idom any, nb int64, t0M any) any {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			as := xaAirVOpArg2(a)
			if ((k >= xaListLen(as)) || (!(alEq(xaAirVOpTag(nth(k, as)), alSym("var"))))) {
				return nil
			} else {
				vn := xaAirVOpArg1(nth(k, as))
				if (alTruthy(xaAirR1DomP(hbid, b, idom, nb)) && (!(alHas(t0M, vn)))) {
					return nil
				} else {
					return xaAirR5ubOpsOk(alTail(ops), b, hbid, hnm, k, idom, nb, t0M)
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return nil
		} else {
			return xaAirR5ubOpsOk(alTail(ops), b, hbid, hnm, k, idom, nb, t0M)
		}
	}
}

// Find `(list vb-idx vb-nm)` if `iv` of `H` contains `vb = (l.val.bits pnm)` with `null facts/attrs`, else nil.
// local
func xaAirR5ubFindVb(iv []any, i int64, n int64, pnm any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), pnm)) {
			return []any{i, d}
		} else {
			return xaAirR5ubFindVb(iv, alWrap((i + 1)), n, pnm)
		}
	}
}

// Check if `hbid`'s `k`-th param `pnm` is loop-invariant: every backedge passes `pnm` itself, and a single non-backedge
// preheader `pre-id` passes a `var` `init-var` (so `pnm` can be dropped from `H` and `vbnm = (l.val.bits init-var)`
// hoisted directly into `pre-id`, eliminating loop-header parallel copies and exposing `vbnm` to `R5-8B`!).
// local
func xaAirR5ubInvPre(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, pnm any, idom any, found any) any {
	if (b >= nb) {
		return found
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR5ubInvPre(blks, alWrap((b + 1)), nb, hbid, hnm, k, pnm, idom, found)
		} else {
			r := xaAirR5ubIpOps(xaAirTermArgs(tm), b, hbid, hnm, k, pnm, idom, nb, found)
			if alEq(r, alSym("bad")) {
				return alSym("bad")
			} else {
				return xaAirR5ubInvPre(blks, alWrap((b + 1)), nb, hbid, hnm, k, pnm, idom, r)
			}
		}
	}
}

// local
func xaAirR5ubIpOps(ops any, b int64, hbid int64, hnm any, k int64, pnm any, idom any, nb int64, found any) any {
	if (ops == nil) {
		return found
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			as := xaAirVOpArg2(a)
			if ((k >= xaListLen(as)) || (!(alEq(xaAirVOpTag(nth(k, as)), alSym("var"))))) {
				return alSym("bad")
			} else {
				vn := xaAirVOpArg1(nth(k, as))
				if alTruthy(xaAirR1DomP(hbid, b, idom, nb)) {
					if alEqual(vn, pnm) {
						return xaAirR5ubIpOps(alTail(ops), b, hbid, hnm, k, pnm, idom, nb, found)
					} else {
						return alSym("bad")
					}
				} else if (!(found == nil)) {
					return alSym("bad")
				} else {
					return xaAirR5ubIpOps(alTail(ops), b, hbid, hnm, k, pnm, idom, nb, alCons(b, vn))
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return alSym("bad")
		} else {
			return xaAirR5ubIpOps(alTail(ops), b, hbid, hnm, k, pnm, idom, nb, found)
		}
	}
}

// Drop `k`-th arg on every `blk-ref` targeting `hnm`.
// local
func xaAirR5ubDropKOps(ops any, hnm any, k int64, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			return xaAirR5ubDropKOps(
				alTail(ops),
				hnm,
				k,
				alCons([]any{alSym("blk-ref"), hnm, xaAirR4d2DropNth(xaAirVOpArg2(a), k, 0, nil)}, acc),
			)
		} else {
			return xaAirR5ubDropKOps(alTail(ops), hnm, k, alCons(a, acc))
		}
	}
}

// local
func xaAirR5ubHoistInvBlks(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, vbI int64, preId int64, preIns any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		iv0 := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		iv1 := func() any {
			if (b == hbid) {
				return xaAirR5ubDropIdx(iv0, 0, alLen(iv0), vbI, nil)
			} else if (b == preId) {
				return xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv0, 0, alLen(iv0), nil)), []any{preIns}))
			} else {
				return iv0
			}
		}()
		ps1 := func() any { if (b == hbid) { return xaAirR4d2DropNth(xaAirBlkParams(blk), k, 0, nil) }; return xaAirBlkParams(blk) }()
		tm1 := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR5ubDropKOps(xaAirTermArgs(tm), hnm, k, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR5ubHoistInvBlks(
			blks,
			alWrap((b + 1)),
			nb,
			hbid,
			hnm,
			k,
			vbI,
			preId,
			preIns,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Find a qualifying `(list hbid k pnm vb-idx vb-nm inv-pre-or-nil)` on a loop-header block!
// Matches BOTH:
//  (a) loop-invariant `val` param (`hbid > 0`, `pre-id` dominates `hbid`, `pnm` passed unchanged on all backedges -> hoisted!), AND
//  (b) `tag0` `l.fix.word` loop-varying `val` param (unboxed in-place to `i64`!).
// local
func xaAirR5ubFind(fn any, blks []any, b int64, nb int64, idom any, it any, ucM any, t0M any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		bnm := alStr(xaAirBlkName(blk))
		if (((b == 0) && alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "raw-mv"))) ||
			(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alHas(it, bnm)) {
			return xaAirR5ubFind(fn, blks, alWrap((b + 1)), nb, idom, it, ucM, t0M)
		} else {
			hit := xaAirR5ubFindPs(
				fn,
				blks,
				b,
				nb,
				bnm,
				xaAirBlkParams(blk),
				0,
				xaAirBlkInsts(blk),
				idom,
				ucM,
				t0M,
			)
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR5ubFind(fn, blks, alWrap((b + 1)), nb, idom, it, ucM, t0M)
			}
		}
	}
}

// True when any backedge to `hnm` at param `k` passes a `l.fix.word` wrapping `(l.add ...)` (counting IV at `b0`
// belongs to x86-64's AVX2 u64 loop vectorizer, so `R5-8A` leaves `b0` counting IVs intact while unboxing pointer/list IVs!).
// local
func xaAirR5ubIsAddVarP(blks []any, b int64, nb int64, vnm any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirR5ubIvIsAdd(
		xaAirBlkInsts(alVecRef(blks, b)),
		0,
		alLen(xaAirBlkInsts(alVecRef(blks, b))),
		vnm,
	)) {
		return true
	} else {
		return xaAirR5ubIsAddVarP(blks, alWrap((b + 1)), nb, vnm)
	}
}

// local
func xaAirR5ubIvIsAdd(iv []any, i int64, n int64, vnm any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		if (alEqual(d, vnm) &&
			(alEqual(alStr(xaAirInstOp(ins)), "l.add") || alEqual(alStr(xaAirInstOp(ins)), "l.sub"))) {
			return true
		} else {
			return xaAirR5ubIvIsAdd(iv, alWrap((i + 1)), n, vnm)
		}
	}
}

// local
func xaAirR5ubB0CountingP(blks []any, b int64, nb int64, hnm any, k int64, t0M any) any {
	if (b >= nb) {
		return nil
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if ((!(tm == nil)) && alTruthy(xaAirR5ubOpsCntP(xaAirTermArgs(tm), blks, nb, hnm, k, t0M))) {
			return true
		} else {
			return xaAirR5ubB0CountingP(blks, alWrap((b + 1)), nb, hnm, k, t0M)
		}
	}
}

// local
func xaAirR5ubOpsCntP(ops any, blks []any, nb int64, hnm any, k int64, t0M any) any {
	if (ops == nil) {
		return nil
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			as := xaAirVOpArg2(a)
			vn := xaAirVOpArg1(nth(k, as))
			if (alHas(t0M, vn) && alTruthy(xaAirR5ubIsAddVarP(blks, 0, nb, alGet(t0M, vn)))) {
				return true
			} else {
				return xaAirR5ubOpsCntP(alTail(ops), blks, nb, hnm, k, t0M)
			}
		} else {
			return xaAirR5ubOpsCntP(alTail(ops), blks, nb, hnm, k, t0M)
		}
	}
}

// True when `fn` contains `l.shr` (unsigned 64-bit shift used by x86-64 AVX2 u64 loop vectorizer Mode 1/2,
// which expects its counting `val (fix)` IV at `+8` to stay intact for `add $0xc0, jo` lowering).
// local
func xaAirR5ubHasUshrP(blks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		if alTruthy(xaAirR5ubIvHasUshr(iv, 0, alLen(iv))) {
			return true
		} else {
			return xaAirR5ubHasUshrP(blks, alWrap((b + 1)), nb)
		}
	}
}

// local
func xaAirR5ubIvHasUshr(iv []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(alVecRef(iv, i))), "l.shr") {
		return true
	} else {
		return xaAirR5ubIvHasUshr(iv, alWrap((i + 1)), n)
	}
}

// Verify EVERY use of `pnm` across ALL instructions & terminators in `blks` is ONLY:
//  (1) instruction `vb-i` in `hbid` (`vb = (l.val.bits pnm)`), OR
//  (2) arg index `k` of a `(blk-ref hnm ...)` targeting `hnm` (never any other inst, arg index, or non-`hnm` target!).
// local
func xaAirR5ubInvUsesOk(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, vbI int64, pnm any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirR5ubIuIv(iv, 0, alLen(iv), (b == hbid), vbI, pnm)) &&
			((tm == nil) || alTruthy(xaAirR5ubIuOps(xaAirTermArgs(tm), hnm, k, pnm)))) {
			return xaAirR5ubInvUsesOk(blks, alWrap((b + 1)), nb, hbid, hnm, k, vbI, pnm)
		} else {
			return nil
		}
	}
}

// local
func xaAirR5ubIuIv(iv []any, i int64, n int64, isH any, vbI int64, pnm any) any {
	if (i >= n) {
		return true
	} else if (alTruthy(isH) && (i == vbI)) {
		return xaAirR5ubIuIv(iv, alWrap((i + 1)), n, isH, vbI, pnm)
	} else if alHas(xaAirR4InstVars(alVecRef(iv, i), map[any]any{}), pnm) {
		return nil
	} else {
		return xaAirR5ubIuIv(iv, alWrap((i + 1)), n, isH, vbI, pnm)
	}
}

// local
func xaAirR5ubIuOps(ops any, hnm any, k int64, pnm any) any {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) {
			return nil
		} else if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			if alTruthy(xaAirR5ubIuBargs(xaAirVOpArg2(a), 0, k, pnm)) {
				return xaAirR5ubIuOps(alTail(ops), hnm, k, pnm)
			} else {
				return nil
			}
		} else if alEq(tg, alSym("blk-ref")) {
			if alHas(xaAirR4CollectVarsOps(xaAirVOpArg2(a), map[any]any{}), pnm) {
				return nil
			} else {
				return xaAirR5ubIuOps(alTail(ops), hnm, k, pnm)
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return nil
		} else {
			return xaAirR5ubIuOps(alTail(ops), hnm, k, pnm)
		}
	}
}

// local
func xaAirR5ubIuBargs(as any, i int64, k int64, pnm any) any {
	if (as == nil) {
		return true
	} else if ((!(i == k)) &&
		alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(as)), pnm)) {
		return nil
	} else {
		return xaAirR5ubIuBargs(alTail(as), alWrap((i + 1)), k, pnm)
	}
}

// local
func xaAirR5ubFindPs(fn any, blks []any, b int64, nb int64, bnm any, ps any, k int64, iv []any, idom any, ucM any, t0M any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		isFix := alAnd(
			alEqual(ty, "val"),
			func() any {
				return alAnd((xaListLen(p) >= 3), func() any { return xaAirR5sbHasFixP(nth(2, p)) })
			},
		)
		if (alTruthy(isFix) && alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, pnm, true)))) {
			vb := xaAirR5ubFindVb(iv, 0, alLen(iv), pnm)
			if (vb == nil) {
				return xaAirR5ubFindPs(fn, blks, b, nb, bnm, alTail(ps), alWrap((k + 1)), iv, idom, ucM, t0M)
			} else {
				ip := func() any { if ((b > 0) && alTruthy(xaAirR5ubInvUsesOk(blks, 0, nb, b, bnm, k, nth(0, vb), pnm))) { return xaAirR5ubInvPre(blks, 0, nb, b, bnm, k, pnm, idom, nil) }; return alSym("bad") }()
				if ((!(ip == nil)) &&
					(!(alEq(ip, alSym("bad")))) &&
					alTruthy(xaAirR1DomP(alHead(ip), b, idom, nb))) {
					return []any{b, k, pnm, nth(0, vb), nth(1, vb), ip}
				} else if (alEqual(alGet(ucM, pnm), 1) &&
					alTruthy(xaAirR5ubEdgesOk(blks, 0, nb, b, bnm, k, idom, t0M)) &&
					((!(alTruthy(xaAirR5ubB0CountingP(blks, 0, nb, bnm, k, t0M)))) ||
						((b > 0) && (!(alTruthy(xaAirR5ubHasUshrP(blks, 0, nb))))))) {
					return []any{b, k, pnm, nth(0, vb), nth(1, vb), nil}
				} else {
					return xaAirR5ubFindPs(fn, blks, b, nb, bnm, alTail(ps), alWrap((k + 1)), iv, idom, ucM, t0M)
				}
			}
		} else {
			return xaAirR5ubFindPs(fn, blks, b, nb, bnm, alTail(ps), alWrap((k + 1)), iv, idom, ucM, t0M)
		}
	}
}

// Rewrite edges targeting `hnm` at param `k`: `tag0` `l.fix.word` passes `w` directly; preheader `val` inserts `l.val.bits`!
// local
func xaAirR5ubRwOps(ops any, hnm any, k int64, t0M any, vt any, taken any, insAcc any, acc any) any {
	if (ops == nil) {
		return []any{reverse(acc), reverse(insAcc), taken}
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			as := xaAirVOpArg2(a)
			vn := xaAirVOpArg1(nth(k, as))
			if alHas(t0M, vn) {
				return xaAirR5ubRwOps(
					alTail(ops),
					hnm,
					k,
					t0M,
					vt,
					taken,
					insAcc,
					alCons([]any{
						alSym("blk-ref"),
						hnm,
						xaAirR4ufSetNth(as, k, []any{alSym("var"), alGet(t0M, vn)}, 0, nil),
					}, acc),
				)
			} else {
				bn := xaAirOptLoopFreshBlk("_r5ub_", "", alLen(taken), vt, taken)
				bi := xaAirMkInst(
					[]any{[]any{bn, "i64"}},
					"l.val.bits",
					[]any{[]any{alSym("var"), vn}},
					nil,
					nil,
					nil,
				)
				return xaAirR5ubRwOps(
					alTail(ops),
					hnm,
					k,
					t0M,
					vt,
					alPut(taken, bn, true),
					alCons(bi, insAcc),
					alCons([]any{alSym("blk-ref"), hnm, xaAirR4ufSetNth(as, k, []any{alSym("var"), bn}, 0, nil)}, acc),
				)
			}
		} else {
			return xaAirR5ubRwOps(alTail(ops), hnm, k, t0M, vt, taken, insAcc, alCons(a, acc))
		}
	}
}

// local
func xaAirR5ubDropIdx(iv []any, i int64, n int64, dropI int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR5ubDropIdx(
			iv,
			alWrap((i + 1)),
			n,
			dropI,
			func() any { if (i == dropI) { return acc }; return alCons(alVecRef(iv, i), acc) }(),
		)
	}
}

// local
func xaAirR5ubRwBlks(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, vbI int64, vbnm any, t0M any, vt any, taken any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		iv0 := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		iv1 := func() any { if (b == hbid) { return xaAirR5ubDropIdx(iv0, 0, alLen(iv0), vbI, nil) }; return iv0 }()
		ps1 := func() any { if (b == hbid) { return xaAirR4ufSetNth(xaAirBlkParams(blk), k, []any{vbnm, "i64"}, 0, nil) }; return xaAirBlkParams(blk) }()
		rr := func() any { if (tm == nil) { return []any{nil, nil, taken} }; return xaAirR5ubRwOps(xaAirTermArgs(tm), hnm, k, t0M, vt, taken, nil, nil) }()
		iv2 := func() any { if (nth(1, rr) == nil) { return iv1 }; return xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0, alLen(iv1), nil)), nth(1, rr))) }()
		tm1 := func() any { if (tm == nil) { return nil }; return xaAirMkTerm(xaAirTermOp(tm), nth(0, rr), xaAirTermSrc(tm), xaAirTermAttrs(tm)) }()
		nbk := xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv2, tm1, xaAirBlkAttrs(blk))
		return xaAirR5ubRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			hbid,
			hnm,
			k,
			vbI,
			vbnm,
			t0M,
			vt,
			nth(2, rr),
			alCons(nbk, acc),
		)
	}
}

// local
func xaAirR5ubParamVars(ps any, k int64, i int64, repOp any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaAirR5ubParamVars(
			alTail(ps),
			k,
			alWrap((i + 1)),
			repOp,
			alCons(func() any { if (i == k) { return repOp }; return []any{alSym("var"), xaAirVParamName(alHead(ps))} }(), acc),
		)
	}
}

// local
func xaAirR5ubFreshPs(ps any, k int64, i int64, vbnm any, vt any, taken any, psAcc any, subM any) any {
	if (ps == nil) {
		return []any{reverse(psAcc), subM, taken}
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		if (i == k) {
			return xaAirR5ubFreshPs(
				alTail(ps),
				k,
				alWrap((i + 1)),
				vbnm,
				vt,
				taken,
				alCons([]any{vbnm, "i64"}, psAcc),
				subM,
			)
		} else {
			nn := xaAirOptLoopFreshBlk("_r5lp_", "", i, vt, taken)
			np := func() any { if (xaListLen(p) >= 3) { return []any{nn, nth(1, p), nth(2, p)} }; return []any{nn, nth(1, p)} }()
			return xaAirR5ubFreshPs(
				alTail(ps),
				k,
				alWrap((i + 1)),
				vbnm,
				vt,
				alPut(taken, nn, true),
				alCons(np, psAcc),
				alPut(subM, nm, []any{alSym("var"), nn}),
			)
		}
	}
}

// If `hbid == 0`, split a tiny entry preheader `pre0(fn-params) -> jump loop0(..., l.val.bits(p_k), ...)` and give
// `loop0` fresh block-param names (updating all uses in `loop0..end` via `sub-m`, zero duplicate SSA defs!).
// local
func xaAirR5ubApply(fn any, blks []any, nb int64, hit any, t0M any) any {
	hbid := nth(0, hit)
	k := nth(1, hit)
	pnm := nth(2, hit)
	vbI := nth(3, hit)
	vbnm := nth(4, hit)
	ip := nth(5, hit)
	vt := xaAirFnValtbl(fn)
	bi := xaAirFnBlkidx(fn)
	hnm := alStr(xaAirBlkName(alVecRef(blks, hbid)))
	if (!(ip == nil)) {
		preIns := xaAirMkInst(
			[]any{[]any{vbnm, "i64"}},
			"l.val.bits",
			[]any{[]any{alSym("var"), alTail(ip)}},
			nil,
			nil,
			nil,
		)
		return xaAirOptLFnCore(
			xaAirOptRebuildFn(
				fn,
				xaAirR5ubHoistInvBlks(blks, 0, nb, hbid, hnm, k, vbI, alHead(ip), preIns, nil),
			),
		)
	} else if (hbid > 0) {
		return xaAirOptLFnCore(
			xaAirOptRebuildFn(
				fn,
				xaAirR5ubRwBlks(blks, 0, nb, hbid, hnm, k, vbI, vbnm, t0M, vt, map[any]any{}, nil),
			),
		)
	} else {
		b0 := alVecRef(blks, 0)
		ps0 := xaAirBlkParams(b0)
		fp := xaAirR5ubFreshPs(ps0, k, 0, vbnm, vt, map[any]any{}, nil, map[any]any{})
		lpPs := nth(0, fp)
		subM := nth(1, fp)
		tk0 := nth(2, fp)
		if ((alLen(subM) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, subM))))) {
			return fn
		} else {
			preNm := xaAirOptLoopFreshBlk("_r5pre_", "", 0, bi, map[any]any{})
			pbNm := xaAirOptLoopFreshBlk("_r5pb_", "", 0, vt, tk0)
			preI := xaAirMkInst(
				[]any{[]any{pbNm, "i64"}},
				"l.val.bits",
				[]any{[]any{alSym("var"), pnm}},
				nil,
				nil,
				nil,
			)
			preArgs := xaAirR5ubParamVars(ps0, k, 0, []any{alSym("var"), pbNm}, nil)
			preBlk := xaAirMkBlk(
				0,
				preNm,
				ps0,
				xaAirListToVec([]any{preI}),
				xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), hnm, preArgs}}, nil, nil),
				nil,
			)
			b1 := xaAirR5ubRwBlks(blks, 0, nb, 0, hnm, k, vbI, vbnm, t0M, vt, alPut(tk0, pbNm, true), nil)
			b1s := func() any { if (alLen(subM) == 0) { return b1 }; return xaAirR5SubBlks(b1, 0, nb, subM, nil) }()
			h0 := alVecRef(b1s, 0)
			nh0 := xaAirMkBlk(0, xaAirBlkName(h0), lpPs, xaAirBlkInsts(h0), xaAirBlkTerm(h0), xaAirBlkAttrs(h0))
			b2 := xaAirR2ApplyEdits(b1s, 0, nb, alPut(map[any]any{}, 0, nh0), nil)
			all := xaAirListToVec(alCons(preBlk, reverse(xaAirOptGvnPrefix(b2, 0, nb, nil))))
			return xaAirOptLFnCore(xaAirOptRebuildFn(fn, all))
		}
	}
}

// local
func xaAirR5ubRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 2) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
				t0M := xaAirR5ubTag0Fws(blks, 0, nb, map[any]any{})
				hit := xaAirR5ubFind(fn, blks, 0, nb, idom, it, ucM, t0M)
				if (hit == nil) {
					return fn
				} else {
					f1 := xaAirR5ubApply(fn, blks, nb, hit, t0M)
					if alEq(f1, fn) {
						return fn
					} else {
						return xaAirR5ubRounds(f1, alWrap((rem - 1)))
					}
				}
			}
		}
	}
}

func xaAirOptR5UnboxBitsLhFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR5ubRounds(fn, 4)
	}
}

// local
func xaAirR5aiFindUses(blks []any, b int64, nb int64, ivnm any, addM any, cmpM any, incM any, bad any) any {
	if (alTruthy(bad) || (b >= nb)) {
		return []any{(!alTruthy(bad)), addM, cmpM, incM}
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		tbad := ((!(tm == nil)) && alHas(xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{}), ivnm))
		if alTruthy(tbad) {
			return []any{nil, addM, cmpM, incM}
		} else {
			r := xaAirR5aiIvUses(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), ivnm, addM, cmpM, incM)
			return xaAirR5aiFindUses(
				blks,
				alWrap((b + 1)),
				nb,
				ivnm,
				nth(1, r),
				nth(2, r),
				nth(3, r),
				(!(alTruthy(nth(0, r)))),
			)
		}
	}
}

// local
func xaAirR5aiIvUses(iv []any, i int64, n int64, ivnm any, addM any, cmpM any, incM any) any {
	if (i >= n) {
		return []any{true, addM, cmpM, incM}
	} else {
		ins := alVecRef(iv, i)
		vs := xaAirR4InstVars(ins, map[any]any{})
		if (!(alHas(vs, ivnm))) {
			return xaAirR5aiIvUses(iv, alWrap((i + 1)), n, ivnm, addM, cmpM, incM)
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			d := xaAirR4OneDst(ins)
			if (alEqual(op, "l.ge") &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), ivnm) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				return xaAirR5aiIvUses(
					iv,
					alWrap((i + 1)),
					n,
					ivnm,
					addM,
					alPut(cmpM, d, xaAirVOpArg1(nth(1, as))),
					incM,
				)
			} else if (alEqual(op, "l.add") &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), ivnm) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 8)) {
				return xaAirR5aiIvUses(iv, alWrap((i + 1)), n, ivnm, addM, cmpM, alPut(incM, d, true))
			} else if (alEqual(op, "l.add") &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				(alEqual(xaAirVOpArg1(nth(0, as)), ivnm) || alEqual(xaAirVOpArg1(nth(1, as)), ivnm))) {
				other := func() any { if alEqual(xaAirVOpArg1(nth(0, as)), ivnm) { return xaAirVOpArg1(nth(1, as)) }; return xaAirVOpArg1(nth(0, as)) }()
				return xaAirR5aiIvUses(iv, alWrap((i + 1)), n, ivnm, alPut(addM, d, other), cmpM, incM)
			} else {
				return []any{nil, addM, cmpM, incM}
			}
		}
	}
}

// Verify every var `a` in `add-m` has `uc[a] == 1` and its sole use is `(l.sar a 3)` (collecting `sar-m: sar-dst -> a`),
// AND every var in `inc-m` is ONLY passed as backedge arg `k` to `H`, AND all `add-m` share one `base-vb`, all `cmp-m` share one `lim-vb`!
// local
func xaAirR5aiSameVal(ks any, m any, val any) any {
	if (ks == nil) {
		return val
	} else if (val == nil) {
		return xaAirR5aiSameVal(alTail(ks), m, alGet(m, alHead(ks)))
	} else if alEqual(alGet(m, alHead(ks)), val) {
		return xaAirR5aiSameVal(alTail(ks), m, val)
	} else {
		return nil
	}
}

// local
func xaAirR5aiScanSars(blks []any, b int64, nb int64, addM any, ucM any, sars any) any {
	if (b >= nb) {
		return sars
	} else {
		return xaAirR5aiScanSars(
			blks,
			alWrap((b + 1)),
			nb,
			addM,
			ucM,
			xaAirR5aiSsIv(
				xaAirBlkInsts(alVecRef(blks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blks, b))),
				addM,
				ucM,
				sars,
			),
		)
	}
}

// local
func xaAirR5aiSsIv(iv []any, i int64, n int64, addM any, ucM any, sars any) any {
	if (i >= n) {
		return sars
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(addM, xaAirVOpArg1(nth(0, as))) &&
			alEqual(alGet(ucM, xaAirVOpArg1(nth(0, as))), 1) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR5aiSsIv(iv, alWrap((i + 1)), n, addM, ucM, alPut(sars, d, xaAirVOpArg1(nth(0, as))))
		} else {
			return xaAirR5aiSsIv(iv, alWrap((i + 1)), n, addM, ucM, sars)
		}
	}
}

// Verify EVERY edge into `H` is either: (a) a backedge (dominated by `H`) passing a var in `inc-m` (with `uc == 1`),
// OR (b) the single non-backedge preheader `pre` passing a `var` `init-vb` (proven ranged-fix `l.val.bits`)!
// local
func xaAirR5aiCheckEdges(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, idom any, incM any, ucM any, preAcc any) any {
	if (b >= nb) {
		return preAcc
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR5aiCheckEdges(blks, alWrap((b + 1)), nb, hbid, hnm, k, idom, incM, ucM, preAcc)
		} else {
			r := xaAirR5aiCeOps(xaAirTermArgs(tm), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc)
			if alEq(r, alSym("bad")) {
				return alSym("bad")
			} else {
				return xaAirR5aiCheckEdges(blks, alWrap((b + 1)), nb, hbid, hnm, k, idom, incM, ucM, r)
			}
		}
	}
}

// local
func xaAirR5aiCeOps(ops any, b int64, hbid int64, hnm any, k int64, idom any, nb int64, incM any, ucM any, preAcc any) any {
	if (ops == nil) {
		return preAcc
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			as := xaAirVOpArg2(a)
			if (k >= xaListLen(as)) {
				return alSym("bad")
			} else {
				op := nth(k, as)
				otg := xaAirVOpTag(op)
				if alTruthy(xaAirR1DomP(hbid, b, idom, nb)) {
					if (alEq(otg, alSym("var")) &&
						alHas(incM, xaAirVOpArg1(op)) &&
						alEqual(alGet(ucM, xaAirVOpArg1(op)), 1)) {
						return xaAirR5aiCeOps(alTail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc)
					} else {
						return alSym("bad")
					}
				} else if ((!(preAcc == nil)) ||
					(!(alEq(otg, alSym("var")) ||
						(alEq(otg, alSym("imm-i")) &&
							alTruthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
							(xaAirVOpArg1(op) >= -17179869184) &&
							(xaAirVOpArg1(op) <= 17179869184) &&
							((xaAirVOpArg1(op) & 7) == 0))))) {
					return alSym("bad")
				} else {
					return xaAirR5aiCeOps(alTail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, alCons(b, op))
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return alSym("bad")
		} else {
			return xaAirR5aiCeOps(alTail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc)
		}
	}
}

// Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
// local
func xaAirR5aiRfixVbs(blks []any, b int64, nb int64, i32fM any, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5aiRfixVbs(
			blks,
			alWrap((b + 1)),
			nb,
			i32fM,
			xaAirR5aiRfvIv(
				xaAirBlkInsts(alVecRef(blks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blks, b))),
				i32fM,
				m,
			),
		)
	}
}

// local
func xaAirR5aiRfvIv(iv []any, i int64, n int64, i32fM any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(i32fM, xaAirVOpArg1(alHead(as)))) {
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, i32fM, alPut(m, d, true))
		} else {
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, i32fM, m)
		}
	}
}

// Verify `hblk` exits on `(l.ge ivnm lim-vb)` and its false successor `body-id` (sole pred `hbid`, `body != exit`)
// dominates EVERY block defining an increment in `inc-m` (proves `ivnm < lim-vb <= 2^48` before EVERY `ivnm + 8`,
// so `ivnm + 8` can NEVER wrap signed 64-bit on any reachable backedge!).
// local
func xaAirR5aiIncsDomBy(ks any, dbM any, bodyId int64, idom any, nb int64) any {
	if (ks == nil) {
		return true
	} else {
		db := alGet(dbM, alHead(ks))
		if ((!(db == nil)) && alTruthy(xaAirR1DomP(bodyId, db, idom, nb))) {
			return xaAirR5aiIncsDomBy(alTail(ks), dbM, bodyId, idom, nb)
		} else {
			return nil
		}
	}
}

// local
func xaAirR5aiGuardOk(hblk any, hbid int64, cmpM any, incM any, bi any, pc any, it any, dbM any, idom any, nb int64) any {
	tm := xaAirBlkTerm(hblk)
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br"))) || (!(xaAirTermAttrs(tm) == nil))) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		cOk := ((xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alHas(cmpM, xaAirVOpArg1(nth(0, tas))) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))
		eid := func() any { if alTruthy(cOk) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
		bid := func() any { if alTruthy(cOk) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		return alAnd(
			(!(eid == nil)),
			func() any {
				return alAnd(
					(!(bid == nil)),
					func() any {
						return alAnd(
							(!(bid == eid)),
							func() any {
								return alAnd(
									(!(bid == hbid)),
									func() any {
										return alAnd(
											alEqual(alGet(pc, bid), 1),
											func() any {
												return alAnd(
													(!(alHas(it, alStr(xaAirVOpArg1(nth(2, tas)))))),
													func() any {
														return xaAirR5aiIncsDomBy(mapKeys(incM), dbM, bid, idom, nb)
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

// Require strict `ranged-fix` (`[-2^45, 2^45]`) for `base-vb`, `lim-vb`, and `init-vb` (never relaxes to full 61-bit fix!),
// plus guard domination proving `ivnm < lim-vb <= 2^48` before every `ivnm + 8` (zero 64-bit wrap ever!).
// local
func xaAirR5aiFind(fn any, blks []any, b int64, nb int64, bi any, pc any, idom any, it any, ucM any, dbM any, rfvM any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		bnm := alStr(xaAirBlkName(blk))
		if ((b == 0) ||
			(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alHas(it, bnm)) {
			return xaAirR5aiFind(fn, blks, alWrap((b + 1)), nb, bi, pc, idom, it, ucM, dbM, rfvM)
		} else {
			hit := xaAirR5aiTryPs(fn, blks, b, nb, bnm, xaAirBlkParams(blk), 0, bi, pc, idom, it, ucM, dbM, rfvM)
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR5aiFind(fn, blks, alWrap((b + 1)), nb, bi, pc, idom, it, ucM, dbM, rfvM)
			}
		}
	}
}

// local
func xaAirR5aiTryPs(fn any, blks []any, b int64, nb int64, bnm any, ps any, k int64, bi any, pc any, idom any, it any, ucM any, dbM any, rfvM any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		if ((!(alEqual(ty, "i64"))) || (xaListLen(p) >= 3)) {
			return xaAirR5aiTryPs(
				fn,
				blks,
				b,
				nb,
				bnm,
				alTail(ps),
				alWrap((k + 1)),
				bi,
				pc,
				idom,
				it,
				ucM,
				dbM,
				rfvM,
			)
		} else {
			us := xaAirR5aiFindUses(blks, 0, nb, pnm, map[any]any{}, map[any]any{}, map[any]any{}, nil)
			addM := nth(1, us)
			cmpM := nth(2, us)
			incM := nth(3, us)
			baseVb := func() any { if (alTruthy(nth(0, us)) && (alLen(addM) > 0) && (alLen(cmpM) > 0) && (alLen(incM) > 0)) { return xaAirR5aiSameVal(mapKeys(addM), addM, nil) }; return nil }()
			limVb := func() any { if (baseVb == nil) { return nil }; return xaAirR5aiSameVal(mapKeys(cmpM), cmpM, nil) }()
			sars := func() any { if (limVb == nil) { return map[any]any{} }; return xaAirR5aiScanSars(blks, 0, nb, addM, ucM, map[any]any{}) }()
			pre := func() any { if ((!(limVb == nil)) && (alLen(sars) == alLen(addM)) && alHas(rfvM, baseVb) && alHas(rfvM, limVb)) { return xaAirR5aiCheckEdges(blks, 0, nb, b, bnm, k, idom, incM, ucM, nil) }; return alSym("bad") }()
			if ((!(pre == nil)) &&
				(!(alEq(pre, alSym("bad")))) &&
				alTruthy(func() any {
					iop := alTail(pre)
					return (alEq(xaAirVOpTag(iop), alSym("imm-i")) || alHas(rfvM, xaAirVOpArg1(iop)))
				}()) &&
				alTruthy(func() any {
					bdb := alGet(dbM, baseVb)
					ldb := alGet(dbM, limVb)
					return alAnd(
						(!(bdb == nil)),
						func() any {
							return alAnd(
								(!(ldb == nil)),
								func() any {
									return alAnd(
										xaAirR1DomP(bdb, alHead(pre), idom, nb),
										func() any {
											return xaAirR1DomP(ldb, alHead(pre), idom, nb)
										},
									)
								},
							)
						},
					)
				}()) &&
				alTruthy(xaAirR5aiGuardOk(alVecRef(blks, b), b, cmpM, incM, bi, pc, it, dbM, idom, nb)) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, pnm, true))) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, incM)) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, sars)) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, addM))) {
				return []any{b, k, pnm, alHead(pre), alTail(pre), baseVb, limVb, addM, cmpM, incM, sars}
			} else {
				return xaAirR5aiTryPs(
					fn,
					blks,
					b,
					nb,
					bnm,
					alTail(ps),
					alWrap((k + 1)),
					bi,
					pc,
					idom,
					it,
					ucM,
					dbM,
					rfvM,
				)
			}
		}
	}
}

// local
func xaAirR5aiRwIv(iv []any, i int64, n int64, ivnm any, limNew any, addM any, cmpM any, incM any, sars any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) && (alHas(addM, d) || alHas(sars, d))) {
			return xaAirR5aiRwIv(iv, alWrap((i + 1)), n, ivnm, limNew, addM, cmpM, incM, sars, acc)
		} else if ((!(d == nil)) && alHas(incM, d)) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.add",
				[]any{[]any{alSym("var"), ivnm}, []any{alSym("imm-i"), 1}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR5aiRwIv(iv, alWrap((i + 1)), n, ivnm, limNew, addM, cmpM, incM, sars, alCons(ni, acc))
		} else if ((!(d == nil)) && alHas(cmpM, d)) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				[]any{[]any{alSym("var"), ivnm}, []any{alSym("var"), limNew}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR5aiRwIv(iv, alWrap((i + 1)), n, ivnm, limNew, addM, cmpM, incM, sars, alCons(ni, acc))
		} else {
			return xaAirR5aiRwIv(iv, alWrap((i + 1)), n, ivnm, limNew, addM, cmpM, incM, sars, alCons(ins, acc))
		}
	}
}

// local
func xaAirR5aiRwPreOps(ops any, hnm any, k int64, initNew any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			return xaAirR5aiRwPreOps(
				alTail(ops),
				hnm,
				k,
				initNew,
				alCons([]any{
					alSym("blk-ref"),
					hnm,
					xaAirR4ufSetNth(xaAirVOpArg2(a), k, []any{alSym("var"), initNew}, 0, nil),
				}, acc),
			)
		} else {
			return xaAirR5aiRwPreOps(alTail(ops), hnm, k, initNew, alCons(a, acc))
		}
	}
}

// local
func xaAirR5aiBuildSub(ks any, ivnm any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirR5aiBuildSub(alTail(ks), ivnm, alPut(m, alHead(ks), []any{alSym("var"), ivnm}))
	}
}

// local
func xaAirR5aiApply(fn any, blks []any, nb int64, hit any) any {
	hbid := nth(0, hit)
	k := nth(1, hit)
	ivnm := nth(2, hit)
	preId := nth(3, hit)
	initVb := nth(4, hit)
	baseVb := nth(5, hit)
	limVb := nth(6, hit)
	addM := nth(7, hit)
	cmpM := nth(8, hit)
	incM := nth(9, hit)
	sars := nth(10, hit)
	vt := xaAirFnValtbl(fn)
	hnm := alStr(xaAirBlkName(alVecRef(blks, hbid)))
	bs := xaAirOptLoopFreshBlk("_r5ab_", "", 0, vt, map[any]any{})
	tk1 := alPut(map[any]any{}, bs, true)
	is := xaAirOptLoopFreshBlk("_r5ai_", "", 0, vt, tk1)
	tk2 := alPut(tk1, is, true)
	ls := xaAirOptLoopFreshBlk("_r5al_", "", 0, vt, tk2)
	tk3 := alPut(tk2, ls, true)
	in := xaAirOptLoopFreshBlk("_r5a0_", "", 0, vt, tk3)
	tk4 := alPut(tk3, in, true)
	ln := xaAirOptLoopFreshBlk("_r5an_", "", 0, vt, tk4)
	preIs := func() any {
		if alEq(xaAirVOpTag(initVb), alSym("imm-i")) {
			return []any{
				xaAirMkInst(
					[]any{[]any{bs, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), baseVb}, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{ls, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), limVb}, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{in, "i64"}},
					"l.add",
					[]any{[]any{alSym("var"), bs}, []any{alSym("imm-i"), alDiv(xaAirVOpArg1(initVb), 8)}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{ln, "i64"}},
					"l.add",
					[]any{[]any{alSym("var"), bs}, []any{alSym("var"), ls}},
					nil,
					nil,
					nil,
				),
			}
		} else {
			return []any{
				xaAirMkInst(
					[]any{[]any{bs, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), baseVb}, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{is, "i64"}},
					"l.sar",
					[]any{initVb, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{ls, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), limVb}, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{in, "i64"}},
					"l.add",
					[]any{[]any{alSym("var"), bs}, []any{alSym("var"), is}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{ln, "i64"}},
					"l.add",
					[]any{[]any{alSym("var"), bs}, []any{alSym("var"), ls}},
					nil,
					nil,
					nil,
				),
			}
		}
	}()
	b1 := xaAirR5aiRwBlks(blks, 0, nb, preId, hnm, k, ivnm, in, ln, preIs, addM, cmpM, incM, sars, nil)
	subM := xaAirR5aiBuildSub(mapKeys(sars), ivnm, map[any]any{})
	b2 := xaAirR5SubBlks(b1, 0, nb, subM, nil)
	return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2))
}

// local
func xaAirR5aiRwBlks(blks []any, b int64, nb int64, preId int64, hnm any, k int64, ivnm any, in any, ln any, preIs any, addM any, cmpM any, incM any, sars any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		iv1 := xaAirR5aiRwIv(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			ivnm,
			ln,
			addM,
			cmpM,
			incM,
			sars,
			nil,
		)
		iv2 := func() any { if (b == preId) { return xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0, alLen(iv1), nil)), preIs)) }; return iv1 }()
		tm1 := func() any {
			if ((b == preId) && (!(tm == nil))) {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR5aiRwPreOps(xaAirTermArgs(tm), hnm, k, in, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else {
				return tm
			}
		}()
		return xaAirR5aiRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			preId,
			hnm,
			k,
			ivnm,
			in,
			ln,
			preIs,
			addM,
			cmpM,
			incM,
			sars,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv2, tm1, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Collect all entry & block params carrying `(fix)` + `(range lo hi)` within `[-2^45, 2^45]` (safe under `8*(base+lim)`!).
// local
func xaAirR5aiCollectRfix(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR5aiCollectRfix(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR5aiCrfPs(xaAirBlkParams(alVecRef(blks, b)), m),
		)
	}
}

// local
func xaAirR5aiCrfPs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		m1 := func() any { if alTruthy(xaAirR5uaRangedFixP(p)) { return alPut(m, xaAirVParamName(p), true) }; return m }()
		return xaAirR5aiCrfPs(alTail(ps), m1)
	}
}

// local
func xaAirR5aiRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
				ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
				dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
				rfixM := xaAirR5aiCollectRfix(blks, 0, nb, map[any]any{})
				rfvM := xaAirR5aiRfixVbs(blks, 0, nb, rfixM, map[any]any{})
				hit := xaAirR5aiFind(fn, blks, 0, nb, bi, pc, idom, it, ucM, dbM, rfvM)
				if (hit == nil) {
					return fn
				} else {
					return xaAirR5aiRounds(xaAirR5aiApply(fn, blks, nb, hit), alWrap((rem - 1)))
				}
			}
		}
	}
}

func xaAirOptR5UnboxAffineIvFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR5aiRounds(fn, 2)
	}
}

// local
func xaAirR5scuPureOpP(op string) any {
	return (alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.select") ||
		alEqual(op, "h.const"))
}

// Collect `v -> blk-id` (or `'multi` if used in > 1 block) across all blocks & terminators.
// local
func xaAirR5scuUseBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		vs := xaAirR4jtBlkVars(
			iv,
			0,
			alLen(iv),
			func() any { if (tm == nil) { return map[any]any{} }; return xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{}) }(),
		)
		return xaAirR5scuUseBlks(blks, alWrap((b + 1)), nb, xaAirR5scuMarkVs(mapKeys(vs), b, m))
	}
}

// Collect `v -> list of blk-ids` (up to 4) where `v` is used across all blocks & terminators (or `'many`).
// local
func xaAirR5scuMarkVs(ks any, b int64, m any) any {
	if (ks == nil) {
		return m
	} else {
		v := alHead(ks)
		old := alGet(m, v)
		nw := func() any {
			if alEq(old, alSym("many")) {
				return alSym("many")
			} else if (old == nil) {
				return []any{b}
			} else if (xaListLen(old) >= 4) {
				return alSym("many")
			} else {
				return alCons(b, old)
			}
		}()
		return xaAirR5scuMarkVs(alTail(ks), b, alPut(m, v, nw))
	}
}

// local
func xaAirR5scuAllColdDom(tbs any, b int64, blks []any, nb int64, idom any) any {
	if (tbs == nil) {
		return true
	} else {
		tb := alHead(tbs)
		tblk := alVecRef(blks, tb)
		tiv := xaAirBlkInsts(tblk)
		if ((!(tb == b)) &&
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(tblk), "cold")) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(tblk), "handler")))) &&
			(xaAirR5uaPrefixEnd(tiv, 0, alLen(tiv)) == 0) &&
			alTruthy(xaAirR1DomP(b, tb, idom, nb))) {
			return xaAirR5scuAllColdDom(alTail(tbs), b, blks, nb, idom)
		} else {
			return nil
		}
	}
}

// Add `(cons orig-dst ins)` into `sink-m[tb]` for every cold block `tb` in `tbs`.
// local
func xaAirR5scuAddSinks(tbs any, ins any, d any, sinkM any) any {
	if (tbs == nil) {
		return sinkM
	} else {
		tb := alHead(tbs)
		prev := alGet(sinkM, tb)
		return xaAirR5scuAddSinks(
			alTail(tbs),
			ins,
			d,
			alPut(sinkM, tb, alCons(alCons(d, ins), func() any { if (prev == nil) { return nil }; return prev }())),
		)
	}
}

// local
func xaAirR5scuScanIv(iv []any, i int64, n int64, b int64, blks []any, nb int64, idom any, ubM any, fn any, sinkM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			sinkM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		tbs := func() any {
			if ((!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaAirInstAttrs(ins) == nil) &&
				alTruthy(xaAirR5scuPureOpP(alStr(xaAirInstOp(ins))))) {
				return alGet(ubM, d)
			} else {
				return nil
			}
		}()
		ok := alAnd(
			pairp(tbs),
			func() any {
				return alAnd(
					(!(alEq(tbs, alSym("many")))),
					func() any {
						return alAnd(
							xaAirR5scuAllColdDom(tbs, b, blks, nb, idom),
							func() any {
								return xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true))
							},
						)
					},
				)
			},
		)
		if (!alTruthy(ok)) {
			return xaAirR5scuScanIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				blks,
				nb,
				idom,
				ubM,
				fn,
				sinkM,
				alCons(ins, acc),
				chg,
			)
		} else {
			return xaAirR5scuScanIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				blks,
				nb,
				idom,
				ubM,
				fn,
				xaAirR5scuAddSinks(tbs, ins, d, sinkM),
				acc,
				true,
			)
		}
	}
}

// local
func xaAirR5scuRpo(rpo any, blks []any, nb int64, idom any, ubM any, fn any, edits any, sinkM any, chg any) any {
	if (rpo == nil) {
		return []any{edits, sinkM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) {
			return xaAirR5scuRpo(alTail(rpo), blks, nb, idom, ubM, fn, edits, sinkM, chg)
		} else {
			iv := xaAirBlkInsts(blk)
			r := xaAirR5scuScanIv(iv, 0, alLen(iv), b, blks, nb, idom, ubM, fn, sinkM, nil, nil)
			ed1 := func() any {
				if alTruthy(nth(2, r)) {
					return alPut(edits, b, xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						nth(0, r),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					))
				} else {
					return edits
				}
			}()
			return xaAirR5scuRpo(
				alTail(rpo),
				blks,
				nb,
				idom,
				ubM,
				fn,
				ed1,
				nth(1, r),
				alOr(chg, func() any { return nth(2, r) }),
			)
		}
	}
}

// Instantiate sunk instructions into cold block `b` with fresh SSA destination names (zero duplicate SSA defs across blocks!).
// local
func xaAirR5scuInstSinks(sk any, b int64, vt any, taken any, sm any, acc any) any {
	if (sk == nil) {
		return []any{reverse(acc), sm, taken}
	} else {
		pr := alHead(sk)
		od := alHead(pr)
		ins := alTail(pr)
		dty := xaAirVDstType(alHead(xaAirInstDsts(ins)))
		nd := xaAirOptLoopFreshBlk("_r5sc_", "", alWrap((alWrap((b * 64)) + alLen(taken))), vt, taken)
		as1 := xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil)
		ni := xaAirMkInst([]any{[]any{nd, dty}}, xaAirInstOp(ins), as1, nil, xaAirInstSrc(ins), nil)
		return xaAirR5scuInstSinks(
			alTail(sk),
			b,
			vt,
			alPut(taken, nd, true),
			alPut(sm, od, []any{alSym("var"), nd}),
			alCons(ni, acc),
		)
	}
}

// local
func xaAirR5scuApplySinks(blks []any, b int64, nb int64, sinkM any, vt any, taken any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		sk := alGet(sinkM, b)
		if (sk == nil) {
			return xaAirR5scuApplySinks(blks, alWrap((b + 1)), nb, sinkM, vt, taken, alCons(blk, acc))
		} else {
			ir := xaAirR5scuInstSinks(reverse(sk), b, vt, taken, map[any]any{}, nil)
			sis := nth(0, ir)
			sm := nth(1, ir)
			tk1 := nth(2, ir)
			iv0 := xaAirR2rlSubInsts(xaAirBlkInsts(blk), sm)
			n0 := alLen(iv0)
			tm0 := xaAirBlkTerm(blk)
			tm1 := func() any {
				if (tm0 == nil) {
					return nil
				} else {
					return xaAirMkTerm(
						xaAirTermOp(tm0),
						xaAirOptSubstOps(xaAirTermArgs(tm0), sm, nil),
						xaAirTermSrc(tm0),
						xaAirTermAttrs(tm0),
					)
				}
			}()
			pe := xaAirR5uaPrefixEnd(iv0, 0, n0)
			pre := reverse(xaAirOptGvnPrefix(iv0, 0, pe, nil))
			tail := reverse(xaAirOptGvnPrefix(iv0, pe, n0, nil))
			iv1 := xaAirListToVec(xaAppendFast(pre, xaAppendFast(sis, tail)))
			nbk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk))
			return xaAirR5scuApplySinks(blks, alWrap((b + 1)), nb, sinkM, vt, tk1, alCons(nbk, acc))
		}
	}
}

// local
func xaAirR5scuRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 2) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				ubM := xaAirR5scuUseBlks(blks, 0, nb, map[any]any{})
				r := xaAirR5scuRpo(rpo, blks, nb, idom, ubM, fn, map[any]any{}, map[any]any{}, nil)
				if (!(alTruthy(nth(2, r)))) {
					return fn
				} else {
					b1 := xaAirR2ApplyEdits(blks, 0, nb, nth(0, r), nil)
					b2 := xaAirR5scuApplySinks(b1, 0, nb, nth(1, r), vt, map[any]any{}, nil)
					return xaAirR5scuRounds(xaAirOptRebuildFn(fn, b2), alWrap((rem - 1)))
				}
			}
		}
	}
}

func xaAirOptR5SinkColdUseFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR5scuRounds(fn, 3)
	}
}

func xaAirOptR5PostFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f1 := xaAirOptR5UntagAffineFn(fn)
		f1b := func() any { if alEq(f1, fn) { return f1 }; return xaAirOptR4I32Sar3Fn(xaAirR2jLoop(f1, 16)) }()
		f2 := xaAirOptR5StrideBceFn(f1b)
		f3 := xaAirOptR5UnboxBitsLhFn(f2)
		f4 := xaAirOptR5UnboxAffineIvFn(f3)
		f5 := xaAirOptR5I32RangeFuseFn(f4)
		f6 := xaAirOptR5CastAddrFn(f5)
		f7 := xaAirOptR5SinkColdUseFn(f6)
		return f7
	}
}

func xaAirOptR5PostMod(fns any) any {
	return fns
}

