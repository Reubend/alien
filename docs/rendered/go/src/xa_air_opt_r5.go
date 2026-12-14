// [Alien pure view (go) | 229 fns, 0 structs | 0 effectful]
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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
}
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
func xaAirR5caI32OpP(o any, i32vM any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("var")) {
		return alHas(i32vM, xaAirVOpArg1(o))
	} else if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(o)
		return alAnd(xaAirS3FixnumP(k), func() any { return ((k >= -2147483648) && (k <= 2147483647)) })
	} else {
		return nil
	}
}

// local
func xaAirR5caI32fixP(fs any) any {
	rg := xaAirOptBwRangeFact(fs)
	return alAnd(
		xaAirR5sbHasFixP(fs),
		func() any {
			return alAnd(
				(!(rg == nil)),
				func() any {
					return alAnd(
						xaAirS3FixnumP(alHead(rg)),
						func() any {
							return alAnd(
								xaAirS3FixnumP(alTail(rg)),
								func() any {
									return ((alHead(rg) >= -2147483648) && (alTail(rg) <= 2147483647))
								},
							)
						},
					)
				},
			)
		},
	)
}

// local
func xaAirR5caScanIv(vt any, iv []any, i int64, n int64, sxM any, trM any, acM any, i32vM any, vb32M any) any {
	if (i >= n) {
		return []any{sxM, trM, acM, i32vM, vb32M}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (d == nil) {
			return xaAirR5caScanIv(vt, iv, alWrap((i + 1)), n, sxM, trM, acM, i32vM, vb32M)
		} else {
			isSx := (alEqual(op, "l.sext") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32"))
			sx1 := func() any { if alTruthy(isSx) { return alPut(sxM, d, xaAirVOpArg1(nth(1, as))) }; return sxM }()
			vb1 := func() any {
				if (alEqual(op, "l.val.bits") &&
					(xaListLen(as) == 1) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
					alTruthy(xaAirR5caI32fixP(xaAirVValFacts(xaAirVOpArg1(alHead(as)), vt)))) {
					return alPut(vb32M, d, true)
				} else {
					return vb32M
				}
			}()
			isI32v := alOr(
				isSx,
				func() any {
					return alOr(
						alAnd(
							alEqual(op, "l.select"),
							func() any {
								return alAnd(
									(xaListLen(as) == 3),
									func() any {
										return alAnd(
											xaAirR5caI32OpP(nth(1, as), i32vM),
											func() any {
												return xaAirR5caI32OpP(nth(2, as), i32vM)
											},
										)
									},
								)
							},
						),
						func() any {
							return alAnd(
								alEqual(op, "l.sar"),
								func() any {
									return alAnd(
										(xaListLen(as) == 2),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(0, as)), alSym("var")),
												func() any {
													return alAnd(
														alOr(
															alHas(vb32M, xaAirVOpArg1(nth(0, as))),
															func() any {
																return xaAirR5caI32fixP(xaAirVValFacts(xaAirVOpArg1(nth(0, as)), vt))
															},
														),
														func() any {
															return (alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(1, as)), 3))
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
			iv1 := func() any { if alTruthy(isI32v) { return alPut(i32vM, d, true) }; return i32vM }()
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
			return xaAirR5caScanIv(vt, iv, alWrap((i + 1)), n, sx1, tr1, ac1, iv1, vb1)
		}
	}
}

// local
func xaAirR5caScanRpo(rpo any, blocks []any, vt any, sxM any, trM any, acM any, i32vM any, vb32M any) any {
	if (rpo == nil) {
		return []any{sxM, trM, acM, i32vM, vb32M}
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, alHead(rpo)))
		r := xaAirR5caScanIv(vt, iv, 0, alLen(iv), sxM, trM, acM, i32vM, vb32M)
		return xaAirR5caScanRpo(alTail(rpo), blocks, vt, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r))
	}
}

// Count uses of every SSA var across `blocks`.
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
func xaAirR5caDbPs(ps any, b int64, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR5caDbPs(alTail(ps), b, alPut(m, xaAirVParamName(alHead(ps)), b))
	}
}

func xaAirR5caDefBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		m1 := xaAirR5caDbPs(xaAirBlkParams(blk), b, m)
		return xaAirR5caDefBlks(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR5caDbIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), b, m1),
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
func xaAirR5caRwIv(iv []any, i int64, n int64, b int64, idom any, nb int64, sxM any, i32vM any, trM any, acM any, abM any, dbM any, ucM any, subM any, acc any, chg any) any {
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
				i32vM,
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
			alHas(i32vM, alGet(trM, xaAirVOpArg1(nth(1, as))))) {
			rep := xaAirR5ResolveSub([]any{alSym("var"), alGet(trM, xaAirVOpArg1(nth(1, as)))}, subM, 16)
			return xaAirR5caRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				idom,
				nb,
				sxM,
				i32vM,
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
				i32vM,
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
					i32vM,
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
					i32vM,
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
				i32vM,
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
func xaAirR5caRpoLoop(rpo any, blocks []any, idom any, nb int64, sxM any, i32vM any, trM any, acM any, abM any, dbM any, ucM any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{edits, subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR5caRwIv(
			iv,
			0,
			alLen(iv),
			b,
			idom,
			nb,
			sxM,
			i32vM,
			trM,
			acM,
			abM,
			dbM,
			ucM,
			subM,
			nil,
			nil,
		)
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
			i32vM,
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
				sc := xaAirR5caScanRpo(
					rpo,
					blks,
					vt,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				abM := xaAirR5caScanAddb(rpo, blks, map[any]any{})
				dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
				ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
				rw := xaAirR5caRpoLoop(
					rpo,
					blks,
					idom,
					nb,
					nth(0, sc),
					nth(3, sc),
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
		} else if (alEqual(op, "l.sext") &&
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
			vn := xaAirVOpArg1(alHead(as))
			ep := alGet(invRf, vn)
			w := func() any { if alHas(i32fM, vn) { return 35 }; return 49 }()
			return xaAirR5uaScanIv(
				vt,
				iv,
				alWrap((i + 1)),
				n,
				invRf,
				i32fM,
				alPut(swM, d, w),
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

// Depth-1 or depth-2 non-recursive untagged expression emitter (handles `base + (x<<k)` AND `(base + (x<<k)) + K8`!).
// local
func xaAirR5uaEmitD1(node any, vt any, taken any, hoistM any) any {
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

// local
func xaAirR5uaEmitSub(node any, vt any, taken any, hoistM any) any {
	if (!(alEq(alHead(node), alSym("bin")))) {
		return xaAirR5uaEmitLeaf(node, vt, taken, hoistM)
	} else {
		r0 := xaAirR5uaEmitD1(nth(2, node), vt, taken, hoistM)
		if (r0 == nil) {
			return nil
		} else {
			r1 := xaAirR5uaEmitD1(nth(3, node), vt, nth(2, r0), nth(3, r0))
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
			alTruthy(func() any {
				a0 := xaAirVOpArg1(nth(0, as))
				bd := func() any { if alHas(add1, a0) { return alGet(add1, a0) }; return a0 }()
				return xaAirR5uaDomNonnegP(b, blocks, idom, pc, it, ultD, bd, 24)
			}())) {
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
func xaAirR8uaDistIv(iv []any, i int64, n int64, b int64, nb int64, idom any, sdM any, offM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		ent := func() any {
			if ((!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				alEqual(op, "l.sar") &&
				(xaListLen(as) == 2) &&
				alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
				return alGet(offM, xaAirVOpArg1(nth(0, as)))
			} else {
				return nil
			}
		}()
		sd := func() any { if (ent == nil) { return nil }; return alGet(sdM, nth(1, ent)) }()
		domOk := alAnd(
			(!(sd == nil)),
			func() any {
				return func() any {
					bs := nth(1, sd)
					is := nth(2, sd)
					if (bs == b) {
						return (is < i)
					} else {
						return xaAirR1DomP(bs, b, idom, nb)
					}
				}()
			},
		)
		if (!alTruthy(domOk)) {
			return xaAirR8uaDistIv(iv, alWrap((i + 1)), n, b, nb, idom, sdM, offM, alCons(ins, acc), chg)
		} else {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				nth(0, ent),
				[]any{[]any{alSym("var"), nth(0, sd)}, []any{alSym("imm-i"), nth(2, ent)}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR8uaDistIv(iv, alWrap((i + 1)), n, b, nb, idom, sdM, offM, alCons(ni, acc), true)
		}
	}
}

// local
func xaAirR8uaDistBlks(blks []any, b int64, nb int64, idom any, sdM any, offM any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR8uaDistIv(iv, 0, alLen(iv), b, nb, idom, sdM, offM, nil, nil)
		if alTruthy(alTail(r)) {
			return xaAirR8uaDistBlks(
				blks,
				alWrap((b + 1)),
				nb,
				idom,
				sdM,
				offM,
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
			return xaAirR8uaDistBlks(blks, alWrap((b + 1)), nb, idom, sdM, offM, alCons(blk, acc), chg)
		}
	}
}

// local
func xaAirR8uaDistPass(rpo any, blks []any, nb int64, idom any, vt any, utM any) any {
	offM := xaAirR8uaScanOffBlks(blks, 0, nb, utM, map[any]any{})
	if (alLen(offM) == 0) {
		return alCons(blks, nil)
	} else {
		sd0 := xaAirR8uaScanSarsRpo(rpo, blks, utM, map[any]any{})
		cm := xaAirR8uaCntUsesBlks(blks, 0, nb, idom, sd0, offM, map[any]any{})
		synM := xaAirR8uaMkSyn(mapKeys(cm), cm, sd0, vt, map[any]any{}, map[any]any{})
		b1 := func() any { if (alLen(synM) == 0) { return blks }; return xaAirR8uaInsSynBlks(blks, 0, nb, synM, nil) }()
		sd1 := func() any { if (alLen(synM) == 0) { return sd0 }; return xaAirR8uaScanSarsRpo(rpo, b1, utM, map[any]any{}) }()
		if (alLen(sd1) == 0) {
			return alCons(blks, nil)
		} else {
			r := xaAirR8uaDistBlks(b1, 0, nb, idom, sd1, offM, nil, nil)
			if alTruthy(alTail(r)) {
				return r
			} else {
				return alCons(blks, nil)
			}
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
				blks1 := func() any { if alTruthy(alTail(gr)) { return xaAirFnBlocks(fMid) }; return blks }()
				nb1 := alLen(blks1)
				bi1 := func() any { if alTruthy(alTail(gr)) { return xaAirFnBlkidx(fMid) }; return bi }()
				vt1 := func() any { if alTruthy(alTail(gr)) { return xaAirFnValtbl(fMid) }; return vt }()
				pri1 := func() any { if alTruthy(alTail(gr)) { return xaAirOptBlksPri(blks1, bi1) }; return pri }()
				preds1 := nth(0, pri1)
				rpo1 := nth(1, pri1)
				idom1 := nth(2, pri1)
				if (!(xaListLen(rpo1) == nb1)) {
					return fMid
				} else {
					sc3 := func() any {
						if (!alTruthy(alTail(gr))) {
							return sc1
						} else {
							it1 := xaAirDbpInstTgtsBlks(blks1, 0, nb1, map[any]any{})
							inv1 := xaAirR5uaCollectInv(blks1, nb1, preds1, it1)
							i32f1 := xaAirR5uaCollectI32f(blks1, 0, nb1, map[any]any{})
							sc2 := xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, map[any]any{}, map[any]any{})
							sw2 := xaAirR5uaI32Bparams(blks1, nb1, it1, nth(0, sc2))
							return xaAirR5uaScanRpo(rpo1, blks1, vt1, inv1, i32f1, sw2, map[any]any{})
						}
					}()
					if (alLen(nth(1, sc3)) == 0) {
						return fMid
					} else {
						dr := xaAirR8uaDistPass(rpo1, blks1, nb1, idom1, vt1, nth(1, sc3))
						if alTruthy(alTail(dr)) {
							return xaAirR5uaRound(
								xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fMid, alHead(dr)))),
								alWrap((rem - 1)),
							)
						} else {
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
								fNext := xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fMid, b2)))
								return xaAirR5uaRound(fNext, alWrap((rem - 1)))
							}
						}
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
		return xaAirR5uaRound(fn, 4)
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
		} else if (alEqual(op, "l.val.bits") &&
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
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) > 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 1048576)) {
			v0 := xaAirVOpArg1(nth(0, as))
			lv := xaAirVOpArg1(nth(1, as))
			pr := alGet(acM, v0)
			if ((!(pr == nil)) && (alTail(pr) < lv)) {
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
			} else if (pr == nil) {
				return xaAirR5sbScanIv(iv, alWrap((i + 1)), n, fixM, shM, acM, alPut(ulM, d, []any{v0, 0, lv}), eqM)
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
																								return alAnd(
																									(!(u == nil)),
																									func() any {
																										return alAnd(
																											alEqual(nth(0, u), s),
																											func() any {
																												return func() any {
																													c1 := nth(1, u)
																													l1 := nth(2, u)
																													return ((c1 >= 0) &&
																														(c2 >= 0) &&
																														(c1 < l1) &&
																														(c2 < lv) &&
																														(((c1 == 0) && (alWrap((l1 + c2)) <= lv)) ||
																															((c1 == c2) && (l1 <= lv)) ||
																															((m > 0) &&
																																(l1 <= lv) &&
																																(c1 <= c2) &&
																																(alDiv(alWrap((alWrap((l1 - 1)) - c1)), m) <= alDiv(alWrap((alWrap((lv - 1)) - c2)), m))) ||
																															((m > 0) && (l1 <= lv) && (c2 <= c1) && (alDiv(c2, m) == alDiv(c1, m)))))
																												}()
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
			m0 := alGet(shM, s)
			m := func() any { if (m0 == nil) { return 0 }; return m0 }()
			if alTruthy(xaAirR5sbDomCoveredP(b, blocks, idom, pc, it, ulM, s, c, lv, m, 48)) {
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
			} else if ((m > 0) &&
				(c > 0) &&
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
	} else if alTruthy(xaAirR5ubOpsHasVar(xaAirInstArgs(alVecRef(iv, i)), pnm)) {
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
			if alTruthy(xaAirR5ubOpsHasVar(xaAirVOpArg2(a), pnm)) {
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
		vb := func() any { if alTruthy(isFix) { return xaAirR5ubFindVb(iv, 0, alLen(iv), pnm) }; return nil }()
		if ((!(vb == nil)) && alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, pnm, true)))) {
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
		return xaAirOptLCfgDce(
			xaAirOptRebuildFn(
				fn,
				xaAirR5ubHoistInvBlks(blks, 0, nb, hbid, hnm, k, vbI, alHead(ip), preIns, nil),
			),
		)
	} else if (hbid > 0) {
		return xaAirOptLCfgDce(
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
			return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, all))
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
		if ((nb < 2) ||
			(!(alTruthy(xaAirR5HasLhP(blks, 0, nb)))) ||
			(!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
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
		f1 := xaAirR5ubRounds(fn, 4)
		if alEq(f1, fn) {
			return fn
		} else {
			return xaAirOptLFnCore(f1)
		}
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
// Also collects `be-incs` (the exact subset of `inc-m` consumed by backedges) so callers verify EVERY `(l.add iv 8)`
// in `inc-m` is exclusively a backedge increment and never escapes to an early exit or side computation!
// local
func xaAirR5aiCheckEdges(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, idom any, incM any, ucM any, preAcc any, beIncs any) any {
	if (b >= nb) {
		return alCons(preAcc, beIncs)
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR5aiCheckEdges(blks, alWrap((b + 1)), nb, hbid, hnm, k, idom, incM, ucM, preAcc, beIncs)
		} else {
			r := xaAirR5aiCeOps(xaAirTermArgs(tm), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc, beIncs)
			if alEq(r, alSym("bad")) {
				return alSym("bad")
			} else {
				return xaAirR5aiCheckEdges(
					blks,
					alWrap((b + 1)),
					nb,
					hbid,
					hnm,
					k,
					idom,
					incM,
					ucM,
					alHead(r),
					alTail(r),
				)
			}
		}
	}
}

// local
func xaAirR5aiCeOps(ops any, b int64, hbid int64, hnm any, k int64, idom any, nb int64, incM any, ucM any, preAcc any, beIncs any) any {
	if (ops == nil) {
		return alCons(preAcc, beIncs)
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
						return xaAirR5aiCeOps(
							alTail(ops),
							b,
							hbid,
							hnm,
							k,
							idom,
							nb,
							incM,
							ucM,
							preAcc,
							alPut(beIncs, xaAirVOpArg1(op), true),
						)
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
					return xaAirR5aiCeOps(alTail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, alCons(b, op), beIncs)
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return alSym("bad")
		} else {
			return xaAirR5aiCeOps(alTail(ops), b, hbid, hnm, k, idom, nb, incM, ucM, preAcc, beIncs)
		}
	}
}

// Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
// Collect `i64` vars proven to be multiples of 8 (`low3 == 0`) strictly within `[-2^48, 2^48]` (so `base + lim`
// and `iv + 8` NEVER wrap signed 64-bit!):
//  (1) `(l.val.bits p)` for `ranged-fix` `p` in `[-2^45, 2^45]` (`[-2^48, 2^48]`),
//  (2) `(l.shl x 3)` for `x` proven `sext/zext(i32)` (`[-2^31, 2^32-1]` -> `[-2^34, 2^35-8]`),
//  (3) `(l.add/sub a b)` of two `s32x8` vars or `s32x8` + small mult-of-8 imm `|K8| <= 1048576` (`[-2^36, 2^36]`),
//  (4) `(l.val.bits fw)` where `fw = (l.fix.word w) (attr tag0 t)` and `w` is already in `rfv-m`!
// local
func xaAirR5aiRfixRpo(rpo any, blks []any, vt any, i32fM any, s32M any, sx8M any, fwM any, m any) any {
	if (rpo == nil) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, alHead(rpo)))
		r := xaAirR5aiRfvIv(iv, 0, alLen(iv), vt, i32fM, s32M, sx8M, fwM, m)
		return xaAirR5aiRfixRpo(alTail(rpo), blks, vt, i32fM, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
	}
}

// local
func xaAirR5aiRfvIv(iv []any, i int64, n int64, vt any, i32fM any, s32M any, sx8M any, fwM any, m any) any {
	if (i >= n) {
		return []any{s32M, sx8M, fwM, m}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if (d == nil) {
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, vt, i32fM, s32M, sx8M, fwM, m)
		} else if ((alEqual(op, "l.sext") || alEqual(op, "l.zext")) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, vt, i32fM, alPut(s32M, d, true), sx8M, fwM, m)
		} else if (alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(s32M, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR5aiRfvIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				i32fM,
				s32M,
				alPut(sx8M, d, true),
				fwM,
				alPut(m, d, true),
			)
		} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			(xaListLen(as) == 2) &&
			alTruthy(func() any {
				a0 := nth(0, as)
				a1 := nth(1, as)
				return alOr(
					(alEq(xaAirVOpTag(a0), alSym("var")) &&
						alHas(sx8M, xaAirVOpArg1(a0)) &&
						alEq(xaAirVOpTag(a1), alSym("var")) &&
						alHas(sx8M, xaAirVOpArg1(a1))),
					func() any {
						return alOr(
							alAnd(
								alEq(xaAirVOpTag(a0), alSym("var")),
								func() any {
									return alAnd(
										alHas(sx8M, xaAirVOpArg1(a0)),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(a1), alSym("imm-i")),
												func() any {
													return alAnd(
														xaAirS3FixnumP(xaAirVOpArg1(a1)),
														func() any {
															return ((xaAirVOpArg1(a1) >= -1048576) &&
																(xaAirVOpArg1(a1) <= 1048576) &&
																((xaAirVOpArg1(a1) & 7) == 0))
														},
													)
												},
											)
										},
									)
								},
							),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(a1), alSym("var")),
									func() any {
										return alAnd(
											alHas(sx8M, xaAirVOpArg1(a1)),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(a0), alSym("imm-i")),
													func() any {
														return alAnd(
															xaAirS3FixnumP(xaAirVOpArg1(a0)),
															func() any {
																return ((xaAirVOpArg1(a0) >= -1048576) &&
																	(xaAirVOpArg1(a0) <= 1048576) &&
																	((xaAirVOpArg1(a0) & 7) == 0))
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
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, vt, i32fM, s32M, sx8M, fwM, alPut(m, d, true))
		} else if (alEqual(op, "l.fix.word") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(m, xaAirVOpArg1(alHead(as))) &&
			alTruthy(xaAirR5ubTag0TrueP(xaAirInstAttrs(ins)))) {
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, vt, i32fM, s32M, sx8M, alPut(fwM, d, true), m)
		} else if (alEqual(op, "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			(alHas(i32fM, xaAirVOpArg1(alHead(as))) || alHas(fwM, xaAirVOpArg1(alHead(as))))) {
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, vt, i32fM, s32M, sx8M, fwM, alPut(m, d, true))
		} else {
			return xaAirR5aiRfvIv(iv, alWrap((i + 1)), n, vt, i32fM, s32M, sx8M, fwM, m)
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

// Verify an `lv-bce-fh` preheader `pblk` (branching on `lv_ok -> hnm`) explicitly checks at runtime:
//  (1) `lim_vb + 8 > lim_vb` (so `lim_vb <= INT64_MAX - 8`, `iv + 8` can NEVER wrap while `iv < lim_vb`),
//  (2) `(base_vb >> 3) >= 0` (so `0 <= base_vb >> 3 <= 2^60 - 1`, and `(base_vb >> 3) + (lim_vb >> 3) in [-2^60, 2^61-2]`),
//  (3) `l.add.ovf (lim_vb - 1 - ((lim_vb - 1) & 7)) base_vb` has `ovf == 0` (so `base_vb + iv` NEVER overflows for any `0 <= iv < lim_vb`)!
// When `init == 0` and both `base_vb, lim_vb` are `(l.val.bits fix)` (`low3 == 0`), this proves 100% wrap-free scaling!
// local
func xaAirR5aiPreOvfOk(pblk any, hnm any, baseVb any, limVb any, iop any) any {
	tm := xaAirBlkTerm(pblk)
	if ((tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(alEq(xaAirVOpTag(iop), alSym("imm-i")))) ||
		(!(alEqual(xaAirVOpArg1(iop), 0)))) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		okT := ((xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEqual(alStr(xaAirVOpArg1(nth(1, tas))), hnm) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(!(alEqual(alStr(xaAirVOpArg1(nth(2, tas))), hnm))))
		if (!alTruthy(okT)) {
			return nil
		} else {
			iv := xaAirBlkInsts(pblk)
			st := xaAirR5aiPreScan(
				iv,
				0,
				alLen(iv),
				baseVb,
				limVb,
				map[any]any{},
				nil,
				nil,
				nil,
				nil,
				nil,
				nil,
				nil,
				nil,
			)
			return xaAirR5aiPreConjOk(xaAirVOpArg1(nth(0, tas)), st)
		}
	}
}

// local
func xaAirR5aiPreScan(iv []any, i int64, n int64, bvb any, lvb any, dm any, lc any, lm1 any, rm any, xh any, ovfZ any, cGt any, cGe any, cNov any) any {
	if (i >= n) {
		return []any{dm, cGt, cGe, cNov}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		d := xaAirR4OneDst(ins)
		dm1 := func() any { if (d == nil) { return dm }; return alPut(dm, d, ins) }()
		if ((!(d == nil)) &&
			alEqual(op, "l.add") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), lvb) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 8)) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, d, lm1, rm, xh, ovfZ, cGt, cGe, cNov)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.gt") &&
			(xaListLen(as) == 2) &&
			(!(lc == nil)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), lc) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), lvb)) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, d, cGe, cNov)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.sub") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), lvb) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 1)) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, d, rm, xh, ovfZ, cGt, cGe, cNov)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.and") &&
			(xaListLen(as) == 2) &&
			(!(lm1 == nil)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), lm1) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 7)) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, d, xh, ovfZ, cGt, cGe, cNov)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.sub") &&
			(xaListLen(as) == 2) &&
			(!(lm1 == nil)) &&
			(!(rm == nil)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), lm1) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), rm)) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, d, ovfZ, cGt, cGe, cNov)
		} else if (alEqual(op, "l.add.ovf") &&
			(xaListLen(ds) == 2) &&
			(xaListLen(as) == 2) &&
			(!(xh == nil)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			((alEqual(xaAirVOpArg1(nth(0, as)), xh) && alEqual(xaAirVOpArg1(nth(1, as)), bvb)) ||
				(alEqual(xaAirVOpArg1(nth(0, as)), bvb) && alEqual(xaAirVOpArg1(nth(1, as)), xh)))) {
			return xaAirR5aiPreScan(
				iv,
				alWrap((i + 1)),
				n,
				bvb,
				lvb,
				dm1,
				lc,
				lm1,
				rm,
				xh,
				xaAirVParamName(nth(1, ds)),
				cGt,
				cGe,
				cNov,
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.zext") &&
			(xaListLen(as) == 2) &&
			(!(ovfZ == nil)) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), ovfZ)) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, d, cGt, cGe, cNov)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.eq") &&
			(xaListLen(as) == 2) &&
			(!(ovfZ == nil)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), ovfZ) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0)) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, cGt, cGe, d)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.ge") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0) &&
			alTruthy(func() any {
				si := alGet(dm, xaAirVOpArg1(nth(0, as)))
				return ((!(si == nil)) &&
					alEqual(alStr(xaAirInstOp(si)), "l.sar") &&
					(xaListLen(xaAirInstArgs(si)) == 2) &&
					alEq(xaAirVOpTag(nth(0, xaAirInstArgs(si))), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(si))), bvb) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(si))), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(si))), 3))
			}())) {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, cGt, d, cNov)
		} else {
			return xaAirR5aiPreScan(iv, alWrap((i + 1)), n, bvb, lvb, dm1, lc, lm1, rm, xh, ovfZ, cGt, cGe, cNov)
		}
	}
}

// Collect all boolean atoms conjoined via `l.ne _ 0` / `l.and` / `l.zext` into `cond-v` (tail-recursive worklist).
// local
func xaAirR5aiConjWl(wl any, dm any, seen any, fuel int64) any {
	if ((wl == nil) || (fuel <= 0)) {
		return seen
	} else {
		v := alHead(wl)
		rest := alTail(wl)
		if alHas(seen, v) {
			return xaAirR5aiConjWl(rest, dm, seen, alWrap((fuel - 1)))
		} else {
			s1 := alPut(seen, v, true)
			ins := alGet(dm, v)
			if (ins == nil) {
				return xaAirR5aiConjWl(rest, dm, s1, alWrap((fuel - 1)))
			} else {
				op := alStr(xaAirInstOp(ins))
				as := xaAirInstArgs(ins)
				if (alEqual(op, "l.ne") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 0)) {
					return xaAirR5aiConjWl(alCons(xaAirVOpArg1(nth(0, as)), rest), dm, s1, alWrap((fuel - 1)))
				} else if (alEqual(op, "l.zext") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
					return xaAirR5aiConjWl(alCons(xaAirVOpArg1(nth(1, as)), rest), dm, s1, alWrap((fuel - 1)))
				} else if (alEqual(op, "l.and") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
					return xaAirR5aiConjWl(
						alCons(xaAirVOpArg1(nth(0, as)), alCons(xaAirVOpArg1(nth(1, as)), rest)),
						dm,
						s1,
						alWrap((fuel - 1)),
					)
				} else {
					return xaAirR5aiConjWl(rest, dm, s1, alWrap((fuel - 1)))
				}
			}
		}
	}
}

// local
func xaAirR5aiPreConjOk(condV any, st any) any {
	dm := nth(0, st)
	cGt := nth(1, st)
	cGe := nth(2, st)
	cNov := nth(3, st)
	if ((cGt == nil) || (cGe == nil) || (cNov == nil)) {
		return nil
	} else {
		atoms := xaAirR5aiConjWl([]any{condV}, dm, map[any]any{}, 24)
		return (alHas(atoms, cGt) && alHas(atoms, cGe) && alHas(atoms, cNov))
	}
}

// Require EITHER strict `ranged-fix` (`[-2^48, 2^48]`) for `base-vb`, `lim-vb`, `init-vb`, OR an explicit
// `lv-bce-fh` preheader checking `lim+8 > lim && base>>3 >= 0 && ovf(base + last_iv) == 0` with `init == 0`
// and both `base-vb, lim-vb` proven `(l.val.bits fix)` (`low3 == 0`)!
// local
func xaAirR5aiFind(fn any, blks []any, b int64, nb int64, bi any, pc any, idom any, it any, ucM any, dbM any, rfvM any, fixvM any) any {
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
			return xaAirR5aiFind(fn, blks, alWrap((b + 1)), nb, bi, pc, idom, it, ucM, dbM, rfvM, fixvM)
		} else {
			hit := xaAirR5aiTryPs(
				fn,
				blks,
				b,
				nb,
				bnm,
				xaAirBlkParams(blk),
				0,
				bi,
				pc,
				idom,
				it,
				ucM,
				dbM,
				rfvM,
				fixvM,
			)
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR5aiFind(fn, blks, alWrap((b + 1)), nb, bi, pc, idom, it, ucM, dbM, rfvM, fixvM)
			}
		}
	}
}

// local
func xaAirR5aiTryPs(fn any, blks []any, b int64, nb int64, bnm any, ps any, k int64, bi any, pc any, idom any, it any, ucM any, dbM any, rfvM any, fixvM any) any {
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
				fixvM,
			)
		} else {
			us := xaAirR5aiFindUses(blks, 0, nb, pnm, map[any]any{}, map[any]any{}, map[any]any{}, nil)
			addM := nth(1, us)
			cmpM := nth(2, us)
			incM := nth(3, us)
			baseVb := func() any { if (alTruthy(nth(0, us)) && (alLen(addM) > 0) && (alLen(cmpM) > 0) && (alLen(incM) > 0)) { return xaAirR5aiSameVal(mapKeys(addM), addM, nil) }; return nil }()
			limVb := func() any { if (baseVb == nil) { return nil }; return xaAirR5aiSameVal(mapKeys(cmpM), cmpM, nil) }()
			sars := func() any { if (limVb == nil) { return map[any]any{} }; return xaAirR5aiScanSars(blks, 0, nb, addM, ucM, map[any]any{}) }()
			rOk := ((!(limVb == nil)) && alHas(rfvM, baseVb) && alHas(rfvM, limVb))
			fOk := ((!(limVb == nil)) && alHas(fixvM, baseVb) && alHas(fixvM, limVb))
			cer := func() any { if ((!(limVb == nil)) && (alLen(sars) == alLen(addM)) && (alTruthy(rOk) || alTruthy(fOk))) { return xaAirR5aiCheckEdges(blks, 0, nb, b, bnm, k, idom, incM, ucM, nil, map[any]any{}) }; return alSym("bad") }()
			pre := func() any { if (alEq(cer, alSym("bad")) || (!(alLen(alTail(cer)) == alLen(incM)))) { return alSym("bad") }; return alHead(cer) }()
			if ((!(pre == nil)) &&
				(!(alEq(pre, alSym("bad")))) &&
				alTruthy(func() any {
					iop := alTail(pre)
					return alOr(
						alAnd(
							rOk,
							func() any {
								return (alEq(xaAirVOpTag(iop), alSym("imm-i")) || alHas(rfvM, xaAirVOpArg1(iop)))
							},
						),
						func() any {
							return alAnd(
								fOk,
								func() any {
									return xaAirR5aiPreOvfOk(alVecRef(blks, alHead(pre)), bnm, baseVb, limVb, iop)
								},
							)
						},
					)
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
					fixvM,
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
		if ((nb < 3) ||
			(!(alTruthy(xaAirR5HasLhP(blks, 0, nb)))) ||
			(!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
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
				rfvM := xaAirR5aiRfixRpo(
					rpo,
					blks,
					xaAirFnValtbl(fn),
					rfixM,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				fixM := xaAirR5sbFixParams(blks, 0, nb, map[any]any{})
				fixvM := xaAirR5aiRfixRpo(
					rpo,
					blks,
					xaAirFnValtbl(fn),
					fixM,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				hit := xaAirR5aiFind(fn, blks, 0, nb, bi, pc, idom, it, ucM, dbM, rfvM, fixvM)
				if (hit == nil) {
					return fn
				} else {
					return xaAirR5aiRounds(xaAirR5aiApply(fn, blks, nb, hit), alWrap((rem - 1)))
				}
			}
		}
	}
}

// Hoist loop-invariant `i64` (factless) or `val` (non-owning, facts covered by `init`!) loop-header params:
// requires `init != pnm`, `idb != b` (strictly defined outside `H`), `dom(idb, pre-id)`, `dom(pre-id, b)`, and `r2u-facts-clean-p`.
// local
func xaAirR5aiInvValSafeP(p any, init any, vt any) any {
	pfs := xaAirVParamFacts(p)
	ifs := xaAirVValFacts(init, vt)
	return alAnd(
		xaAirOptLlParamsOkP([]any{p}),
		func() any {
			return alAnd(
				xaAirOptLlParamsOkP([]any{[]any{init, "val", ifs}}),
				func() any {
					return xaAirOptLlFactsCoverP(pfs, ifs)
				},
			)
		},
	)
}

// local
func xaAirR5aiInvFindPs(fn any, blks []any, b int64, nb int64, bnm any, ps any, k int64, idom any, dbM any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		vt := xaAirFnValtbl(fn)
		tyOk := ((alEqual(ty, "i64") && (xaListLen(p) < 3)) || alEqual(ty, "val"))
		if (alTruthy(tyOk) && alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, pnm, true)))) {
			ip := xaAirR5ubInvPre(blks, 0, nb, b, bnm, k, pnm, idom, nil)
			if ((!(ip == nil)) &&
				(!(alEq(ip, alSym("bad")))) &&
				(!(alEqual(alTail(ip), pnm))) &&
				alEqual(alStr(xaAirVOpType([]any{alSym("var"), alTail(ip)}, vt)), ty) &&
				(alEqual(ty, "i64") || alTruthy(xaAirR5aiInvValSafeP(p, alTail(ip), vt))) &&
				alTruthy(xaAirR1DomP(alHead(ip), b, idom, nb)) &&
				alTruthy(func() any {
					idb := alGet(dbM, alTail(ip))
					return alAnd(
						(!(idb == nil)),
						func() any {
							return alAnd((!(idb == b)), func() any { return xaAirR1DomP(idb, alHead(ip), idom, nb) })
						},
					)
				}())) {
				return []any{b, k, pnm, alTail(ip)}
			} else {
				return xaAirR5aiInvFindPs(fn, blks, b, nb, bnm, alTail(ps), alWrap((k + 1)), idom, dbM)
			}
		} else {
			return xaAirR5aiInvFindPs(fn, blks, b, nb, bnm, alTail(ps), alWrap((k + 1)), idom, dbM)
		}
	}
}

// local
func xaAirR5aiInvFind(fn any, blks []any, b int64, nb int64, idom any, it any, dbM any) any {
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
			return xaAirR5aiInvFind(fn, blks, alWrap((b + 1)), nb, idom, it, dbM)
		} else {
			hit := xaAirR5aiInvFindPs(fn, blks, b, nb, bnm, xaAirBlkParams(blk), 0, idom, dbM)
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR5aiInvFind(fn, blks, alWrap((b + 1)), nb, idom, it, dbM)
			}
		}
	}
}

// local
func xaAirR5aiInvDropBlks(blks []any, b int64, nb int64, hbid int64, hnm any, k int64, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		nps := func() any { if (b == hbid) { return xaAirR4d2DropNth(xaAirBlkParams(blk), k, 0, nil) }; return xaAirBlkParams(blk) }()
		ntm := func() any {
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
		return xaAirR5aiInvDropBlks(
			blks,
			alWrap((b + 1)),
			nb,
			hbid,
			hnm,
			k,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nps, xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR5aiInvRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 2) ||
			(!(alTruthy(xaAirR5HasLhP(blks, 1, nb)))) ||
			(!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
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
				dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
				hit := xaAirR5aiInvFind(fn, blks, 0, nb, idom, it, dbM)
				if (hit == nil) {
					return fn
				} else {
					hbid := nth(0, hit)
					hnm := alStr(xaAirBlkName(alVecRef(blks, hbid)))
					b1 := xaAirR5aiInvDropBlks(blks, 0, nb, hbid, hnm, nth(1, hit), nil)
					b2 := xaAirR5SubBlks(
						b1,
						0,
						nb,
						alPut(map[any]any{}, nth(2, hit), []any{alSym("var"), nth(3, hit)}),
						nil,
					)
					return xaAirR5aiInvRounds(xaAirOptRebuildFn(fn, b2), alWrap((rem - 1)))
				}
			}
		}
	}
}

// Hoist & CSE `(l.val.bits p)` for `(fix)` entry params `p` (`b0` params with 0 backedges to `b0`!) into `b0`
// (100% GC-safe because `(fix)` is a non-heap immediate!), guaranteeing identical SSA `base-vb`/`lim-vb` across preheader & loop!
// local
func xaAirR5aiEbFixPs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		ok := alAnd(
			alEqual(ty, "val"),
			func() any {
				return alAnd((xaListLen(p) >= 3), func() any { return xaAirR5sbHasFixP(nth(2, p)) })
			},
		)
		return xaAirR5aiEbFixPs(
			alTail(ps),
			func() any { if alTruthy(ok) { return alPut(m, pnm, true) }; return m }(),
		)
	}
}

// local
func xaAirR5aiEbScanIv(iv []any, i int64, n int64, b int64, fpM any, fn any, blks []any, b0M any, subM any, dropM any, needM any) any {
	if (i >= n) {
		return []any{b0M, subM, dropM, needM}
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
			alHas(fpM, xaAirVOpArg1(alHead(as)))) {
			pnm := xaAirVOpArg1(alHead(as))
			b0d := alGet(b0M, pnm)
			if ((b == 0) && (b0d == nil)) {
				return xaAirR5aiEbScanIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					fpM,
					fn,
					blks,
					alPut(b0M, pnm, d),
					subM,
					dropM,
					needM,
				)
			} else if ((!(b0d == nil)) && alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
				return xaAirR5aiEbScanIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					fpM,
					fn,
					blks,
					b0M,
					alPut(subM, d, []any{alSym("var"), b0d}),
					alPut(dropM, d, true),
					needM,
				)
			} else if ((b0d == nil) &&
				(b > 0) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
				return xaAirR5aiEbScanIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					fpM,
					fn,
					blks,
					b0M,
					subM,
					dropM,
					alPut(needM, pnm, alCons(d, alGet(needM, pnm))),
				)
			} else {
				return xaAirR5aiEbScanIv(iv, alWrap((i + 1)), n, b, fpM, fn, blks, b0M, subM, dropM, needM)
			}
		} else {
			return xaAirR5aiEbScanIv(iv, alWrap((i + 1)), n, b, fpM, fn, blks, b0M, subM, dropM, needM)
		}
	}
}

// local
func xaAirR5aiEbScanBlks(blks []any, b int64, nb int64, fpM any, fn any, b0M any, subM any, dropM any, needM any) any {
	if (b >= nb) {
		return []any{subM, dropM, needM}
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR5aiEbScanIv(iv, 0, alLen(iv), b, fpM, fn, blks, b0M, subM, dropM, needM)
		return xaAirR5aiEbScanBlks(
			blks,
			alWrap((b + 1)),
			nb,
			fpM,
			fn,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
		)
	}
}

// local
func xaAirR5aiEbBindDs(ds any, nv any, subM any, dropM any) any {
	if (ds == nil) {
		return alCons(subM, dropM)
	} else {
		return xaAirR5aiEbBindDs(
			alTail(ds),
			nv,
			alPut(subM, alHead(ds), []any{alSym("var"), nv}),
			alPut(dropM, alHead(ds), true),
		)
	}
}

// local
func xaAirR5aiEbAddNeed(ks any, needM any, vt any, tk any, subM any, dropM any, hIs any) any {
	if (ks == nil) {
		return []any{subM, dropM, reverse(hIs)}
	} else {
		pnm := alHead(ks)
		ds := alGet(needM, pnm)
		if ((ds == nil) || (alTail(ds) == nil)) {
			return xaAirR5aiEbAddNeed(alTail(ks), needM, vt, tk, subM, dropM, hIs)
		} else {
			nv := xaAirOptLoopFreshBlk("_r6ev_", "", 0, vt, tk)
			ni := xaAirMkInst(
				[]any{[]any{nv, "i64"}},
				"l.val.bits",
				[]any{[]any{alSym("var"), pnm}},
				nil,
				nil,
				nil,
			)
			r := xaAirR5aiEbBindDs(ds, nv, subM, dropM)
			return xaAirR5aiEbAddNeed(
				alTail(ks),
				needM,
				vt,
				alPut(tk, nv, true),
				alHead(r),
				alTail(r),
				alCons(ni, hIs),
			)
		}
	}
}

// local
func xaAirR5aiHoistEbFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((nb < 2) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
		return fn
	} else {
		b0 := alVecRef(blks, 0)
		b0nm := alStr(xaAirBlkName(b0))
		pc := xaAirOptLDpPredCounts(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{})
		fpM := func() any {
			if (func() any {
				c := alGet(pc, 0)
				if (c == nil) {
					return 0
				} else {
					return c
				}
			}() > 2) {
				return map[any]any{}
			} else {
				return xaAirR5aiEbFixPs(xaAirBlkParams(b0), map[any]any{})
			}
		}()
		if (alLen(fpM) == 0) {
			return fn
		} else {
			sc := xaAirR5aiEbScanBlks(
				blks,
				0,
				nb,
				fpM,
				fn,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
			)
			ad := xaAirR5aiEbAddNeed(
				mapKeys(nth(2, sc)),
				nth(2, sc),
				xaAirFnValtbl(fn),
				map[any]any{},
				nth(0, sc),
				nth(1, sc),
				nil,
			)
			subM := nth(0, ad)
			dropM := nth(1, ad)
			hIs := nth(2, ad)
			if (alLen(dropM) == 0) {
				return fn
			} else {
				b1 := xaAirR6vlRwBlks(blks, 0, nb, subM, dropM, nil)
				nb0 := alVecRef(b1, 0)
				iv0 := xaAirBlkInsts(nb0)
				pe := xaAirR5uaPrefixEnd(iv0, 0, alLen(iv0))
				niv0 := func() any {
					if (hIs == nil) {
						return iv0
					} else {
						return xaAirListToVec(
							xaAppendFast(
								reverse(xaAirOptGvnPrefix(iv0, 0, pe, nil)),
								xaAppendFast(hIs, reverse(xaAirOptGvnPrefix(iv0, pe, alLen(iv0), nil))),
							),
						)
					}
				}()
				b2 := func() any {
					if (hIs == nil) {
						return b1
					} else {
						return xaAirR2ApplyEdits(
							b1,
							0,
							nb,
							alPut(map[any]any{}, 0, xaAirMkBlk(0, b0nm, xaAirBlkParams(nb0), niv0, xaAirBlkTerm(nb0), xaAirBlkAttrs(nb0))),
							nil,
						)
					}
				}()
				return xaAirOptRebuildFn(fn, b2)
			}
		}
	}
}

func xaAirOptR5UnboxAffineIvFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR5aiRounds(xaAirR5aiHoistEbFn(xaAirR5aiInvRounds(fn, 6)), 2)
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

// local
func xaAirR6vlFixedVecP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		alTruthy(func() any {
			k := alStr(nth(1, alHead(fs)))
			return (alEqual(k, "i64-vec") ||
				alEqual(k, "i32-vec") ||
				alEqual(k, "f64-vec") ||
				alEqual(k, "f32-vec"))
		}())) {
		return true
	} else {
		return xaAirR6vlFixedVecP(alTail(fs))
	}
}

// local
func xaAirR6vlLenK(fs any) any {
	lf := xaAirR3lpLenFact(fs)
	if (pairp(lf) &&
		pairp(alTail(lf)) &&
		alTruthy(xaAirS3FixnumP(alHead(alTail(lf)))) &&
		(alHead(alTail(lf)) >= 0)) {
		return alHead(alTail(lf))
	} else {
		return nil
	}
}

// local
func xaAirR6vlScanIv(iv []any, i int64, n int64, b int64, vt any, fn any, blks []any, nb int64, idom any, lenM any, subM any, dropM any) any {
	if (i >= n) {
		return []any{lenM, subM, dropM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEqual(op, "l.load") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 3)) {
			v := xaAirVOpArg1(nth(1, as))
			fs := xaAirVValFacts(v, vt)
			lk := func() any { if alTruthy(xaAirDpPackedVecKindP(fs)) { return xaAirR6vlLenK(fs) }; return nil }()
			prev := func() any { if alTruthy(xaAirR6vlFixedVecP(fs)) { return alGet(lenM, v) }; return nil }()
			if ((!(lk == nil)) && alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
				return xaAirR6vlScanIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					vt,
					fn,
					blks,
					nb,
					idom,
					lenM,
					alPut(subM, d, []any{alSym("imm-i"), lk}),
					alPut(dropM, d, true),
				)
			} else if ((!(prev == nil)) &&
				alTruthy(xaAirR1DomP(alHead(prev), b, idom, nb)) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
				return xaAirR6vlScanIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					vt,
					fn,
					blks,
					nb,
					idom,
					lenM,
					alPut(subM, d, []any{alSym("var"), alTail(prev)}),
					alPut(dropM, d, true),
				)
			} else if ((prev == nil) && alTruthy(xaAirR6vlFixedVecP(fs))) {
				return xaAirR6vlScanIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					vt,
					fn,
					blks,
					nb,
					idom,
					alPut(lenM, v, alCons(b, d)),
					subM,
					dropM,
				)
			} else {
				return xaAirR6vlScanIv(iv, alWrap((i + 1)), n, b, vt, fn, blks, nb, idom, lenM, subM, dropM)
			}
		} else {
			return xaAirR6vlScanIv(iv, alWrap((i + 1)), n, b, vt, fn, blks, nb, idom, lenM, subM, dropM)
		}
	}
}

// local
func xaAirR6vlScanRpo(rpo any, blks []any, nb int64, vt any, fn any, idom any, lenM any, subM any, dropM any) any {
	if (rpo == nil) {
		return alCons(subM, dropM)
	} else {
		b := alHead(rpo)
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR6vlScanIv(iv, 0, alLen(iv), b, vt, fn, blks, nb, idom, lenM, subM, dropM)
		return xaAirR6vlScanRpo(alTail(rpo), blks, nb, vt, fn, idom, nth(0, r), nth(1, r), nth(2, r))
	}
}

// local
func xaAirR6vlSubOp(o any, subM any) any {
	tg := xaAirVOpTag(o)
	if (alEq(tg, alSym("var")) && alHas(subM, xaAirVOpArg1(o))) {
		return alGet(subM, xaAirVOpArg1(o))
	} else if alEq(tg, alSym("blk-ref")) {
		return []any{alSym("blk-ref"), xaAirVOpArg1(o), xaAirR6vlSubOps(xaAirVOpArg2(o), subM, nil)}
	} else if alEq(tg, alSym("sw-arm")) {
		a2 := xaAirVOpArg2(o)
		return []any{
			alSym("sw-arm"),
			xaAirVOpArg1(o),
			func() any { if alEq(xaAirVOpTag(a2), alSym("blk-ref")) { return []any{alSym("blk-ref"), xaAirVOpArg1(a2), xaAirR6vlSubOps(xaAirVOpArg2(a2), subM, nil)} }; return a2 }(),
		}
	} else {
		return o
	}
}

// local
func xaAirR6vlSubOps(ops any, subM any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirR6vlSubOps(alTail(ops), subM, alCons(xaAirR6vlSubOp(alHead(ops), subM), acc))
	}
}

// local
func xaAirR6vlFoldIns(ins any) any {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	d := xaAirR4OneDst(ins)
	if ((d == nil) ||
		(!(xaAirInstFacts(ins) == nil)) ||
		(!(xaListLen(as) == 2)) ||
		(!(alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")))) ||
		(!(alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")))) ||
		(!(alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, as)))))) ||
		(!(alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))))) {
		return ins
	} else if (alEqual(op, "l.ult") && (xaAirVOpArg1(nth(0, as)) >= 0) && (xaAirVOpArg1(nth(1, as)) >= 0)) {
		ok := (xaAirVOpArg1(nth(0, as)) < xaAirVOpArg1(nth(1, as)))
		return xaAirMkInst(
			ds,
			"l.eq",
			[]any{
				[]any{alSym("imm-i"), func() any { if alTruthy(ok) { return 0 }; return 1 }()},
				[]any{alSym("imm-i"), 0},
			},
			nil,
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
	} else if (alEqual(op, "l.uge") && (xaAirVOpArg1(nth(0, as)) >= 0) && (xaAirVOpArg1(nth(1, as)) >= 0)) {
		ok := (xaAirVOpArg1(nth(0, as)) >= xaAirVOpArg1(nth(1, as)))
		return xaAirMkInst(
			ds,
			"l.eq",
			[]any{
				[]any{alSym("imm-i"), func() any { if alTruthy(ok) { return 0 }; return 1 }()},
				[]any{alSym("imm-i"), 0},
			},
			nil,
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
	} else {
		return ins
	}
}

// local
func xaAirR6vlRwIv(iv []any, i int64, n int64, subM any, dropM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) && alHas(dropM, d)) {
			return xaAirR6vlRwIv(iv, alWrap((i + 1)), n, subM, dropM, acc)
		} else {
			ni := xaAirR6vlFoldIns(
				xaAirMkInst(
					xaAirInstDsts(ins),
					xaAirInstOp(ins),
					xaAirR6vlSubOps(xaAirInstArgs(ins), subM, nil),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				),
			)
			return xaAirR6vlRwIv(iv, alWrap((i + 1)), n, subM, dropM, alCons(ni, acc))
		}
	}
}

// local
func xaAirR6vlRwBlks(blks []any, b int64, nb int64, subM any, dropM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		niv := xaAirR6vlRwIv(iv, 0, alLen(iv), subM, dropM, nil)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR6vlSubOps(xaAirTermArgs(tm), subM, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR6vlRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			subM,
			dropM,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

func xaAirOptR6VecLenOptFnEx(fn any, lpM any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) ||
			(!(alTruthy(xaAirR5HasLenloadP(blks, 0, nb)))) ||
			(!(alTruthy(xaAirR4NoRegP(blks, 0, nb)))) ||
			(!(alTruthy(xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM))))) {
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
				r := xaAirR6vlScanRpo(rpo, blks, nb, vt, fn, idom, map[any]any{}, map[any]any{}, map[any]any{})
				if (alLen(alTail(r)) == 0) {
					return fn
				} else {
					return xaAirR2jLoop(
						xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR6vlRwBlks(blks, 0, nb, alHead(r), alTail(r), nil))),
						16,
					)
				}
			}
		}
	}
}

func xaAirOptR6VecLenOptFn(fn any) any {
	return xaAirOptR6VecLenOptFnEx(fn, map[any]any{})
}

// local
func xaAirR6usScanIv(iv []any, i int64, n int64, vt any, s32M any, sh3M any, sh6M any, add6M any, sub3M any, sub3kM any) any {
	if (i >= n) {
		return []any{s32M, sh3M, sh6M, add6M, sub3M, sub3kM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (d == nil) {
			return xaAirR6usScanIv(iv, alWrap((i + 1)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM)
		} else if ((alEqual(op, "l.sext") || alEqual(op, "l.zext")) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
			return xaAirR6usScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(s32M, d, true),
				sh3M,
				sh6M,
				add6M,
				sub3M,
				sub3kM,
			)
		} else if (alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(s32M, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
			x := xaAirVOpArg1(nth(0, as))
			k := xaAirVOpArg1(nth(1, as))
			if alEqual(k, 3) {
				return xaAirR6usScanIv(iv, alWrap((i + 1)), n, vt, s32M, alPut(sh3M, d, x), sh6M, add6M, sub3M, sub3kM)
			} else if alEqual(k, 6) {
				return xaAirR6usScanIv(iv, alWrap((i + 1)), n, vt, s32M, sh3M, alPut(sh6M, d, x), add6M, sub3M, sub3kM)
			} else {
				return xaAirR6usScanIv(iv, alWrap((i + 1)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM)
			}
		} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			if (alEqual(op, "l.add") &&
				alEq(xaAirVOpTag(a0), alSym("var")) &&
				alHas(sh6M, xaAirVOpArg1(a0)) &&
				alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
				(xaAirVOpArg1(a1) >= -8388608) &&
				(xaAirVOpArg1(a1) <= 8388608) &&
				((xaAirVOpArg1(a1) & 7) == 0)) {
				return xaAirR6usScanIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					s32M,
					sh3M,
					sh6M,
					alPut(add6M, d, alCons(alGet(sh6M, xaAirVOpArg1(a0)), alDiv(xaAirVOpArg1(a1), 8))),
					sub3M,
					sub3kM,
				)
			} else if (alEqual(op, "l.add") &&
				alEq(xaAirVOpTag(a1), alSym("var")) &&
				alHas(sh6M, xaAirVOpArg1(a1)) &&
				alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
				(xaAirVOpArg1(a0) >= -8388608) &&
				(xaAirVOpArg1(a0) <= 8388608) &&
				((xaAirVOpArg1(a0) & 7) == 0)) {
				return xaAirR6usScanIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					s32M,
					sh3M,
					sh6M,
					alPut(add6M, d, alCons(alGet(sh6M, xaAirVOpArg1(a1)), alDiv(xaAirVOpArg1(a0), 8))),
					sub3M,
					sub3kM,
				)
			} else if (alEq(xaAirVOpTag(a0), alSym("var")) &&
				alHas(sh3M, xaAirVOpArg1(a0)) &&
				alEq(xaAirVOpTag(a1), alSym("var")) &&
				alHas(sh3M, xaAirVOpArg1(a1))) {
				return xaAirR6usScanIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					s32M,
					sh3M,
					sh6M,
					add6M,
					alPut(sub3M, d, []any{op, alGet(sh3M, xaAirVOpArg1(a0)), alGet(sh3M, xaAirVOpArg1(a1))}),
					sub3kM,
				)
			} else if (alEq(xaAirVOpTag(a0), alSym("var")) &&
				alHas(sh3M, xaAirVOpArg1(a0)) &&
				alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
				(xaAirVOpArg1(a1) >= -8388608) &&
				(xaAirVOpArg1(a1) <= 8388608) &&
				((xaAirVOpArg1(a1) & 7) == 0)) {
				k := alDiv(xaAirVOpArg1(a1), 8)
				return xaAirR6usScanIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					s32M,
					sh3M,
					sh6M,
					add6M,
					sub3M,
					alPut(sub3kM, d, alCons(alGet(sh3M, xaAirVOpArg1(a0)), func() any { if alEqual(op, "l.sub") { return k }; return alWrap((0 - k)) }())),
				)
			} else if (alEqual(op, "l.add") &&
				alEq(xaAirVOpTag(a1), alSym("var")) &&
				alHas(sh3M, xaAirVOpArg1(a1)) &&
				alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
				(xaAirVOpArg1(a0) >= -8388608) &&
				(xaAirVOpArg1(a0) <= 8388608) &&
				((xaAirVOpArg1(a0) & 7) == 0)) {
				return xaAirR6usScanIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					s32M,
					sh3M,
					sh6M,
					add6M,
					sub3M,
					alPut(sub3kM, d, alCons(alGet(sh3M, xaAirVOpArg1(a1)), alWrap((0 - alDiv(xaAirVOpArg1(a0), 8))))),
				)
			} else {
				return xaAirR6usScanIv(iv, alWrap((i + 1)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM)
			}
		} else {
			return xaAirR6usScanIv(iv, alWrap((i + 1)), n, vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM)
		}
	}
}

// local
func xaAirR6usScanRpo(rpo any, blks []any, vt any, s32M any, sh3M any, sh6M any, add6M any, sub3M any, sub3kM any) any {
	if (rpo == nil) {
		return []any{add6M, sub3M, sub3kM}
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, alHead(rpo)))
		r := xaAirR6usScanIv(iv, 0, alLen(iv), vt, s32M, sh3M, sh6M, add6M, sub3M, sub3kM)
		return xaAirR6usScanRpo(
			alTail(rpo),
			blks,
			vt,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
			nth(4, r),
			nth(5, r),
		)
	}
}

// local
func xaAirR6usRwIv(iv []any, i int64, n int64, b int64, nb int64, idom any, dbM any, vt any, add6M any, sub3M any, sub3kM any, tk any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			tk,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((d == nil) || (!(xaAirInstFacts(ins) == nil)) || (!(xaListLen(as) == 2))) {
			return xaAirR6usRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				nb,
				idom,
				dbM,
				vt,
				add6M,
				sub3M,
				sub3kM,
				tk,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.sar") &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
			alHas(add6M, xaAirVOpArg1(nth(0, as))) &&
			alTruthy(func() any {
				pr := alGet(add6M, xaAirVOpArg1(nth(0, as)))
				xdb := alGet(dbM, alHead(pr))
				return alAnd((!(xdb == nil)), func() any { return xaAirR1DomP(xdb, b, idom, nb) })
			}())) {
			pr := alGet(add6M, xaAirVOpArg1(nth(0, as)))
			snm := xaAirOptLoopFreshBlk("_r6s3_", "", 0, vt, tk)
			si := xaAirMkInst(
				[]any{[]any{snm, "i64"}},
				"l.shl",
				[]any{[]any{alSym("var"), alHead(pr)}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			ai := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.add",
				[]any{[]any{alSym("var"), snm}, []any{alSym("imm-i"), alTail(pr)}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR6usRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				nb,
				idom,
				dbM,
				vt,
				add6M,
				sub3M,
				sub3kM,
				alPut(tk, snm, true),
				alCons(ai, alCons(si, acc)),
				true,
			)
		} else if (alEqual(op, "l.sar") &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
			alHas(sub3M, xaAirVOpArg1(nth(0, as))) &&
			alTruthy(func() any {
				tr := alGet(sub3M, xaAirVOpArg1(nth(0, as)))
				da := alGet(dbM, nth(1, tr))
				db := alGet(dbM, nth(2, tr))
				return alAnd(
					(!(da == nil)),
					func() any {
						return alAnd(
							(!(db == nil)),
							func() any {
								return alAnd(xaAirR1DomP(da, b, idom, nb), func() any { return xaAirR1DomP(db, b, idom, nb) })
							},
						)
					},
				)
			}())) {
			tr := alGet(sub3M, xaAirVOpArg1(nth(0, as)))
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				nth(0, tr),
				[]any{[]any{alSym("var"), nth(1, tr)}, []any{alSym("var"), nth(2, tr)}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR6usRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				nb,
				idom,
				dbM,
				vt,
				add6M,
				sub3M,
				sub3kM,
				tk,
				alCons(ni, acc),
				true,
			)
		} else if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0) &&
			alHas(sub3kM, xaAirVOpArg1(nth(0, as))) &&
			alTruthy(func() any {
				pr := alGet(sub3kM, xaAirVOpArg1(nth(0, as)))
				xdb := alGet(dbM, alHead(pr))
				return alAnd((!(xdb == nil)), func() any { return xaAirR1DomP(xdb, b, idom, nb) })
			}())) {
			pr := alGet(sub3kM, xaAirVOpArg1(nth(0, as)))
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				op,
				[]any{[]any{alSym("var"), alHead(pr)}, []any{alSym("imm-i"), alTail(pr)}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR6usRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				nb,
				idom,
				dbM,
				vt,
				add6M,
				sub3M,
				sub3kM,
				tk,
				alCons(ni, acc),
				true,
			)
		} else {
			return xaAirR6usRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				nb,
				idom,
				dbM,
				vt,
				add6M,
				sub3M,
				sub3kM,
				tk,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR6usRwBlks(blks []any, b int64, nb int64, idom any, dbM any, vt any, add6M any, sub3M any, sub3kM any, tk any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR6usRwIv(iv, 0, alLen(iv), b, nb, idom, dbM, vt, add6M, sub3M, sub3kM, tk, nil, nil)
		nb1 := func() any {
			if alTruthy(nth(2, r)) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirR6usRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			idom,
			dbM,
			vt,
			add6M,
			sub3M,
			sub3kM,
			nth(1, r),
			alCons(nb1, acc),
			alOr(chg, func() any { return nth(2, r) }),
		)
	}
}

func xaAirOptR6UntagShlFn(fn any) any {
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
				dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
				sc := xaAirR6usScanRpo(
					rpo,
					blks,
					vt,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				r := xaAirR6usRwBlks(
					blks,
					0,
					nb,
					idom,
					dbM,
					vt,
					nth(0, sc),
					nth(1, sc),
					nth(2, sc),
					map[any]any{},
					nil,
					nil,
				)
				if (!alTruthy(alTail(r))) {
					return fn
				} else {
					return xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r)))
				}
			}
		}
	}
}

func xaAirOptR5PostFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		fn0 := xaAirR5aiInvRounds(xaAirOptLCfgDce(fn), 6)
		blks := xaAirFnBlocks(fn0)
		nb := alLen(blks)
		fl := xaAirR5ScanFlags(blks, 0, nb, 0)
		f0 := func() any { if (!((fl & 2) == 0)) { return xaAirOptR6VecLenOptFn(fn0) }; return fn0 }()
		f1 := func() any { if ((!(alEq(f0, fn0))) || (!((fl & 4) == 0))) { return xaAirOptR5UntagAffineFn(f0) }; return f0 }()
		f1b := func() any { if alEq(f1, f0) { return f1 }; return xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(f1, 16)))) }()
		f1c := func() any { if ((!(alEq(f1b, fn0))) || (!((fl & 8) == 0))) { return xaAirOptR6UntagShlFn(f1b) }; return f1b }()
		f2 := func() any { if ((!(alEq(f1c, fn0))) || (!((fl & 16) == 0))) { return xaAirOptLCfgDce(xaAirOptR5StrideBceFn(f1c)) }; return f1c }()
		f3 := func() any { if ((!(alEq(f2, fn0))) || (!((fl & 1) == 0))) { return xaAirOptR5UnboxBitsLhFn(f2) }; return f2 }()
		f4 := xaAirOptR5UnboxAffineIvFn(f3)
		f4b := func() any {
			if (alEq(f4, f3) && alEq(f3, f2)) {
				return f4
			} else {
				u := xaAirOptR5UntagAffineFn(f4)
				if alEq(u, f4) {
					return f4
				} else {
					return xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(u, 16))))
				}
			}
		}()
		f5 := func() any { if ((!(alEq(f4b, fn0))) || (!((fl & 32) == 0))) { return xaAirOptR5I32RangeFuseFn(f4b) }; return f4b }()
		f6 := func() any { if ((!(alEq(f5, fn0))) || (!((fl & 64) == 0))) { return xaAirOptR5CastAddrFn(f5) }; return f5 }()
		f7 := func() any { if ((!(alEq(f6, fn0))) || (!((fl & 128) == 0))) { return xaAirOptR5SinkColdUseFn(f6) }; return f6 }()
		f8 := xaAirOptR7FuseBitmaskOrFn(f7)
		f9 := xaAirOptR6PostFn(f8)
		return f9
	}
}

// R6-4M: Post-inline module-wide fixed-typed-vector `(kind K)` & `(len-is N)` return-0 propagation!
// Propagates `(kind i32-vec/i64-vec/f64-vec/f32-vec)` + `(len-is N)` across direct calls to proven
// header-safe `ret0` module-local functions (`lp-m` from `xa-air-r3lp-collect`) AND across join-block phis
// (fixing tailcall-inlined call dsts like `_tc_r44` and join phis like `mr_82` that lost `(kind i32-vec)` + `(len-is 128)`!),
// then re-runs `vec-len-opt` + `stride-bce` on any updated function!
func xaAirR6mKindFact(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		alTruthy(func() any {
			k := alStr(nth(1, alHead(fs)))
			return (alEqual(k, "i64-vec") ||
				alEqual(k, "i32-vec") ||
				alEqual(k, "f64-vec") ||
				alEqual(k, "f32-vec"))
		}())) {
		return alHead(fs)
	} else {
		return xaAirR6mKindFact(alTail(fs))
	}
}

// local
func xaAirR6mInitPs(ps any, km any) any {
	if (ps == nil) {
		return km
	} else {
		p := alHead(ps)
		kf := xaAirR6mKindFact(xaAirVParamFacts(p))
		return xaAirR6mInitPs(
			alTail(ps),
			func() any { if (kf == nil) { return km }; return alPut(km, xaAirVParamName(p), kf) }(),
		)
	}
}

// local
func xaAirR6mInitIs(iv []any, i int64, n int64, km any) any {
	if (i >= n) {
		return km
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		kf := xaAirR6mKindFact(xaAirInstFacts(ins))
		return xaAirR6mInitIs(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(ds) && (alTail(ds) == nil) && (!(kf == nil))) { return alPut(km, xaAirVParamName(alHead(ds)), kf) }; return km }(),
		)
	}
}

// local
func xaAirR6mInitBlks(blks []any, b int64, nb int64, km any) any {
	if (b >= nb) {
		return km
	} else {
		blk := alVecRef(blks, b)
		k1 := xaAirR6mInitPs(xaAirBlkParams(blk), km)
		return xaAirR6mInitBlks(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR6mInitIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), k1),
		)
	}
}

// local
func xaAirR6mRwPs(ps any, km any, acc any, chg any) any {
	if (ps == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		kf := alGet(km, pn)
		if ((kf == nil) || (!(xaAirR6mKindFact(xaAirVParamFacts(p)) == nil))) {
			return xaAirR6mRwPs(alTail(ps), km, alCons(p, acc), chg)
		} else {
			return xaAirR6mRwPs(
				alTail(ps),
				km,
				alCons([]any{pn, xaAirVParamType(p), alCons(kf, xaAirVParamFacts(p))}, acc),
				true,
			)
		}
	}
}

// local
func xaAirR6mRwIs(iv []any, i int64, n int64, km any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil) && (xaAirR6mKindFact(xaAirInstFacts(ins)) == nil)) { return xaAirVParamName(alHead(ds)) }; return nil }()
		kf := func() any { if (dnm == nil) { return nil }; return alGet(km, dnm) }()
		if (kf == nil) {
			return xaAirR6mRwIs(iv, alWrap((i + 1)), n, km, alCons(ins, acc), chg)
		} else {
			return xaAirR6mRwIs(
				iv,
				alWrap((i + 1)),
				n,
				km,
				alCons(xaAirMkInst(
					ds,
					xaAirInstOp(ins),
					xaAirInstArgs(ins),
					alCons(kf, xaAirInstFacts(ins)),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				), acc),
				true,
			)
		}
	}
}

// local
func xaAirR6mRwBlks(blks []any, b int64, nb int64, km any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		rp := func() any { if (b == 0) { return alCons(xaAirBlkParams(blk), nil) }; return xaAirR6mRwPs(xaAirBlkParams(blk), km, nil, nil) }()
		ri := xaAirR6mRwIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), km, nil, nil)
		c1 := alOr(alTail(rp), func() any { return alTail(ri) })
		nbk := func() any {
			if alTruthy(c1) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					func() any { if alTruthy(alTail(rp)) { return alHead(rp) }; return xaAirBlkParams(blk) }(),
					alHead(ri),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirR6mRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			km,
			alCons(nbk, acc),
			alOr(chg, func() any { return c1 }),
		)
	}
}

// local
func xaAirR6mSyncFn(fn any, nblks []any) any {
	ps0 := xaAirBlkParams(alVecRef(nblks, 0))
	fn1 := xaAirMkFn(
		xaAirFnName(fn),
		ps0,
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		nblks,
		xaAirFnValtbl(fn),
		xaAirFnValord(fn),
		xaAirFnBlkidx(fn),
		xaAirFnAttrs(fn),
	)
	return xaAirOptRebuildFn(fn1, nblks)
}

// local
func xaAirR6mPropKindFn(fn any, lpM any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		k0 := xaAirR6mInitBlks(blks, 0, nb, map[any]any{})
		if (alLen(k0) == 0) {
			return fn
		} else {
			pm := xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{})
			k1 := xaAirR3lpFix(blks, nb, lpM, pm, mapKeys(pm), k0, 8)
			r := xaAirR6mRwBlks(blks, 0, nb, k1, nil, nil)
			if alTruthy(alTail(r)) {
				return xaAirR6mSyncFn(fn, alHead(r))
			} else {
				return fn
			}
		}
	}
}

// local
func xaAirR6mPropLenFn(fn any, lpM any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		fn0 := xaAirOptLCfgDce(fn)
		blks := xaAirFnBlocks(fn0)
		nb := alLen(blks)
		l0 := xaAirR3lpInitBlks(blks, 0, nb, map[any]any{})
		if (alLen(l0) == 0) {
			return fn
		} else {
			pm := xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn0), map[any]any{})
			l1 := xaAirR3lpFix(blks, nb, lpM, pm, mapKeys(pm), l0, 8)
			if (!(alTruthy(xaAirR3lpFnHdrSafePEx(fn0, blks, nb, lpM, l1)))) {
				return fn
			} else {
				r := xaAirR3lpRwBlks(blks, 0, nb, l1, nil, nil)
				if alTruthy(alTail(r)) {
					sf := xaAirR6mSyncFn(fn0, alHead(r))
					if alTruthy(xaAirPtwColdWrapP(sf)) {
						return sf
					} else {
						return xaAirOptLCfgDce(xaAirOptLFnPostRo(xaAirR2jLoop(xaAirOptLFnCore(sf), 16), nil))
					}
				} else {
					return fn
				}
			}
		}
	}
}

// local
func xaAirR6mMapOne(f0 any, lpM any) any {
	f1 := xaAirR6mPropKindFn(f0, lpM)
	f2 := xaAirR6mPropLenFn(f1, lpM)
	if ((alEq(f1, f0) && alEq(f2, f1)) || alTruthy(xaAirPtwColdWrapP(f2))) {
		return alCons(f2, (!(alEq(f2, f0))))
	} else {
		f3 := xaAirR2jLoop(
			xaAirOptR5CastAddrFn(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFnEx(xaAirOptR3WinGuardFn(f2), lpM))),
			16,
		)
		return alCons(f3, (!(alEq(f3, f0))))
	}
}

// local
func xaAirR6mParTask(t0 any) any {
	return xaAirR6mMapOne(alHead(t0), alTail(t0))
}

// local
func xaAirR6mParMk(fns any, lpM any, acc any) any {
	if (fns == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR6mParMk(alTail(fns), lpM, alCons(alCons(alHead(fns), lpM), acc))
	}
}

// local
func xaAirR6mParUnp(v []any, i int64, n int64, acc any, chg any) any {
	if (i >= n) {
		return alCons(reverse(acc), chg)
	} else {
		p := alVecRef(v, i)
		return xaAirR6mParUnp(
			v,
			alWrap((i + 1)),
			n,
			alCons(alHead(p), acc),
			alOr(chg, func() any { return alTail(p) }),
		)
	}
}

// local
func xaAirR6mMapFns(fns any, lpM any, acc any, chg any) any {
	if ((acc == nil) && (xaListLen(fns) >= 8)) {
		rv := pmapVec(xaAirR6mParTask, xaAirR6mParMk(fns, lpM, nil))
		return xaAirR6mParUnp(rv, 0, alLen(rv), nil, nil)
	} else if (fns == nil) {
		return alCons(reverse(acc), chg)
	} else {
		r := xaAirR6mMapOne(alHead(fns), lpM)
		return xaAirR6mMapFns(
			alTail(fns),
			lpM,
			alCons(alHead(r), acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// Extract `(cons base-var c0)` from `a0 = (var v)` where `v = (l.add base-var (i c0))` (`c0 > 0`) or `(cons v 0)`!
// local
func xaAirR6R3lpAddBaseC(v any, defM any) any {
	di := alGet(defM, v)
	if ((di == nil) ||
		(!(alEqual(alStr(xaAirInstOp(di)), "l.add"))) ||
		(!(xaListLen(xaAirInstArgs(di)) == 2))) {
		return alCons(v, 0)
	} else {
		p0 := nth(0, xaAirInstArgs(di))
		p1 := nth(1, xaAirInstArgs(di))
		if (alEq(xaAirVOpTag(p0), alSym("var")) &&
			alEq(xaAirVOpTag(p1), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
			(xaAirVOpArg1(p1) > 0) &&
			(xaAirVOpArg1(p1) <= 1048576)) {
			return alCons(xaAirVOpArg1(p0), xaAirVOpArg1(p1))
		} else if (alEq(xaAirVOpTag(p1), alSym("var")) &&
			alEq(xaAirVOpTag(p0), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
			(xaAirVOpArg1(p0) > 0) &&
			(xaAirVOpArg1(p0) <= 1048576)) {
			return alCons(xaAirVOpArg1(p1), xaAirVOpArg1(p0))
		} else {
			return alCons(v, 0)
		}
	}
}

// Record downward mod-8 bucket max `d:<len>:<vn>:<c1/8> -> c1` when `v = (l.add vn c1)` (`c1 >= 0`) and `vn` is
// provably a multiple of 8 (`l.shl _ k` with `k >= 3` or `l.val.bits (fix)`): since `vn % 8 == 0`, `(u64)(vn + c1) < len`
// proves `0 <= vn + c <= vn + c1 < len` for EVERY `0 <= c <= c1` with `floor(c/8) == floor(c1/8)`!
func xaAirR6R3lpAddMod8Hi(base any, v any, defM any, vt any, nnM any) any {
	bc := xaAirR6R3lpAddBaseC(v, defM)
	vn := alHead(bc)
	c1 := alTail(bc)
	if (c1 <= 0) {
		return nnM
	} else {
		si := alGet(defM, vn)
		m8 := alAnd(
			(!(si == nil)),
			func() any {
				return alOr(
					alAnd(
						alEqual(alStr(xaAirInstOp(si)), "l.shl"),
						func() any {
							return alAnd(
								(xaListLen(xaAirInstArgs(si)) == 2),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(nth(1, xaAirInstArgs(si))), alSym("imm-i")),
										func() any {
											return alAnd(
												xaAirS3FixnumP(xaAirVOpArg1(nth(1, xaAirInstArgs(si)))),
												func() any {
													return ((xaAirVOpArg1(nth(1, xaAirInstArgs(si))) >= 3) &&
														(xaAirVOpArg1(nth(1, xaAirInstArgs(si))) <= 6))
												},
											)
										},
									)
								},
							)
						},
					),
					func() any {
						return alAnd(
							alEqual(alStr(xaAirInstOp(si)), "l.val.bits"),
							func() any {
								return alAnd(
									(xaListLen(xaAirInstArgs(si)) == 1),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(alHead(xaAirInstArgs(si))), alSym("var")),
											func() any {
												return xaAirR5sbHasFixP(xaAirVValFacts(xaAirVOpArg1(alHead(xaAirInstArgs(si))), vt))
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
		if (!alTruthy(m8)) {
			return nnM
		} else {
			dk := xaAirR3lpPairKey(base, alCat("d:", alStr(alLen(vn)), ":", vn, ":", alStr(alDiv(c1, 8))))
			od := alGet(nnM, dk)
			if ((od == nil) || (c1 > od)) {
				return alPut(nnM, dk, c1)
			} else {
				return nnM
			}
		}
	}
}

// Relocated verbatim from `src/xa_air_opt_r3.aln` to keep `r3.aln` <= 3,000 LOC.
func xaAirR3lpPvkOf(vt any, l1 any) any {
	return alCons(alSym("pvk"), alMapFold(func(acc any, base any, ent any) any {
		fs := nth(2, ent)
		if (alTruthy(xaAirDpPackedVecKindP(fs)) && (!(xaAirR6R3lpLenKEx(base, fs, l1) == nil))) {
			return alCons(base, acc)
		} else {
			return acc
		}
	}, nil, vt))
}

// local
func xaAirR3lpNnConstUlt(a0 any, kv int64, defM any, vt any, nnM any, l1 any) any {
	pv := alGet(nnM, "x00pvk")
	ks := func() any { if pairp(pv) { return alTail(pv) }; return alTail(xaAirR3lpPvkOf(vt, l1)) }()
	if (ks == nil) {
		return nnM
	} else {
		return xaAirR6R3lpAddConstUlt(
			ks,
			a0,
			func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaAirR6R3lpAddKey(xaAirVOpArg1(a0), defM) }; return nil }(),
			kv,
			xaAirR6R3lpUltMinLen(a0, defM, vt),
			defM,
			vt,
			nnM,
			l1,
		)
	}
}

func xaAirR3lpNnEdge(p int64, k int64, blks []any, pc any, defM any, vt any, nnM any, l1 any) any {
	pblk := alVecRef(blks, p)
	tm := xaAirBlkTerm(pblk)
	knm := alStr(xaAirBlkName(alVecRef(blks, k)))
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br"))) || (!(alEqual(alGet(pc, k), 1)))) {
		return nnM
	} else {
		tas := xaAirTermArgs(tm)
		isT := ((xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEqual(alStr(xaAirVOpArg1(nth(1, tas))), knm) &&
			((!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) ||
				(!(alEqual(alStr(xaAirVOpArg1(nth(2, tas))), knm)))))
		pr := func() any { if alTruthy(isT) { return xaAirR3lpBrUltPair(nth(0, tas), defM, vt) }; return nil }()
		if (!(pr == nil)) {
			base := alHead(pr)
			nn1 := alPut(nnM, xaAirR3lpPairKey(base, alTail(pr)), true)
			ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			a0 := func() any { if (!(ci == nil)) { return nth(0, xaAirInstArgs(ci)) }; return nil }()
			ak := func() any { if ((!(a0 == nil)) && alEq(xaAirVOpTag(a0), alSym("var"))) { return xaAirR6R3lpAddKey(xaAirVOpArg1(a0), defM) }; return nil }()
			nn2 := func() any { if (ak == nil) { return nn1 }; return alPut(nn1, xaAirR3lpPairKey(base, ak), true) }()
			nn2b := func() any { if ((!(a0 == nil)) && alEq(xaAirVOpTag(a0), alSym("var"))) { return xaAirR6R3lpAddMod8Hi(base, xaAirVOpArg1(a0), defM, vt, nn2) }; return nn2 }()
			ml := func() any { if (a0 == nil) { return 0 }; return xaAirR6R3lpUltMinLen(a0, defM, vt) }()
			oml := alGet(nn2b, alCat("ml:", base))
			if ((ml > 0) && ((oml == nil) || (ml > oml))) {
				return alPut(nn2b, alCat("ml:", base), ml)
			} else {
				return nn2b
			}
		} else if (alTruthy(isT) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) {
			ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
			if ((xaListLen(cas) == 2) &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
				(xaAirVOpArg1(nth(1, cas)) > 0)) {
				return xaAirR3lpNnConstUlt(nth(0, cas), xaAirVOpArg1(nth(1, cas)), defM, vt, nnM, l1)
			} else if (xaListLen(cas) == 2) {
				return xaAirR6R3lpAddWgUlt(nth(0, cas), nth(1, cas), defM, vt, nnM)
			} else {
				return nnM
			}
		} else {
			return nnM
		}
	}
}

// local
func xaAirR3lpNnParamBase(preds any, blks []any, knm any, pi int64, idom any, pc any, defM any, vt any, nnM any, candB any) any {
	if (preds == nil) {
		return candB
	} else {
		b := alHead(preds)
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR3lpNnParamBase(alTail(preds), blks, knm, pi, idom, pc, defM, vt, nnM, candB)
		} else {
			top := alStr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			bpr := func() any { if (alEqual(top, "br") && (xaListLen(tas) >= 3)) { return xaAirR3lpBrUltPair(nth(0, tas), defM, vt) }; return nil }()
			ppr := xaAirR6R3lpSolePredUlt(b, blks, idom, pc, defM, vt)
			nb1 := xaAirR3lpNnTargs(tas, knm, pi, bpr, ppr, true, vt, nnM, candB)
			if alEq(nb1, alSym("bad")) {
				return alSym("bad")
			} else {
				return xaAirR3lpNnParamBase(alTail(preds), blks, knm, pi, idom, pc, defM, vt, nnM, nb1)
			}
		}
	}
}

// local
func xaAirR3lpNnTargs(tas any, knm any, pi int64, bpr any, ppr any, firstBrP any, vt any, nnM any, candB any) any {
	if (tas == nil) {
		return candB
	} else {
		o := alHead(tas)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), knm)) {
			as := nth(2, o)
			a := func() any { if (pi < xaListLen(as)) { return nth(pi, as) }; return nil }()
			eb := func() any {
				if (a == nil) {
					return alSym("bad")
				} else if (alTruthy(firstBrP) &&
					(!(bpr == nil)) &&
					alEq(xaAirVOpTag(a), alSym("var")) &&
					alEqual(alCat("v:", xaAirVOpArg1(a)), alTail(bpr))) {
					return alHead(bpr)
				} else if ((!(ppr == nil)) &&
					alEq(xaAirVOpTag(a), alSym("var")) &&
					alEqual(alCat("v:", xaAirVOpArg1(a)), alTail(ppr))) {
					return alHead(ppr)
				} else if ((!(candB == nil)) && alTruthy(xaAirR3lpIdxSafeP(candB, a, vt, nnM))) {
					return candB
				} else {
					return alSym("bad")
				}
			}()
			if alEq(eb, alSym("bad")) {
				return alSym("bad")
			} else if ((!(candB == nil)) && (!(alEqual(candB, eb)))) {
				return alSym("bad")
			} else {
				return xaAirR3lpNnTargs(alTail(tas), knm, pi, bpr, ppr, nil, vt, nnM, eb)
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR3lpNnTargs(alCons(nth(2, o), alTail(tas)), knm, pi, nil, ppr, nil, vt, nnM, candB)
		} else {
			return xaAirR3lpNnTargs(
				alTail(tas),
				knm,
				pi,
				bpr,
				ppr,
				func() any { if alEq(tg, alSym("blk-ref")) { return nil }; return firstBrP }(),
				vt,
				nnM,
				candB,
			)
		}
	}
}

func xaAirR3lpNnAddPs(ps any, pi int64, blks []any, preds any, knm any, idom any, pc any, defM any, vt any, nnM any, l1 any) any {
	if ((ps == nil) || (preds == nil)) {
		return nnM
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		isI64 := alEqual(alStr(xaAirVParamType(p)), "i64")
		base := func() any { if alTruthy(isI64) { return xaAirR3lpNnParamBase(preds, blks, knm, pi, idom, pc, defM, vt, nnM, nil) }; return alSym("bad") }()
		nn1 := func() any {
			if (stringp(base) && (alLen(base) > 0)) {
				return alPut(nnM, xaAirR3lpPairKey(base, alCat("v:", pn)), true)
			} else if alTruthy(isI64) {
				return xaAirR6R3lpAddConstParam(pn, pi, preds, blks, knm, idom, pc, defM, vt, nnM, l1)
			} else {
				return nnM
			}
		}()
		return xaAirR3lpNnAddPs(alTail(ps), alWrap((pi + 1)), blks, preds, knm, idom, pc, defM, vt, nn1, l1)
	}
}

// local
func xaAirR6R3lpLenKEx(base any, fs any, l1 any) any {
	k0 := xaAirR6vlLenK(fs)
	if (!(k0 == nil)) {
		return k0
	} else if (l1 == nil) {
		return nil
	} else {
		lf := alGet(l1, base)
		if (pairp(lf) &&
			pairp(alTail(lf)) &&
			alTruthy(xaAirS3FixnumP(alHead(alTail(lf)))) &&
			(alHead(alTail(lf)) >= 0)) {
			return alHead(alTail(lf))
		} else {
			return nil
		}
	}
}

func xaAirR6R3lpL1InBaseP(base any, k int64, l1 any) any {
	if ((l1 == nil) || (k < 0)) {
		return nil
	} else {
		lf := alGet(l1, base)
		return alAnd(
			pairp(lf),
			func() any {
				return alAnd(
					pairp(alTail(lf)),
					func() any {
						return alAnd(xaAirS3FixnumP(alHead(alTail(lf))), func() any { return (k < alHead(alTail(lf))) })
					},
				)
			},
		)
	}
}

// Collect `i64` vars provably multiples of 8 (`vn % 8 == 0`):
//  (1) `(l.shl _ k)` (`3 <= k <= 6`), `(l.val.bits (fix))`, `(l.add/sub a b)` of two mult-of-8 ops,
//  (2) block params whose EVERY incoming edge passes a var already in `m8` (or a mult-of-8 `imm-i` or self)!
// local
func xaAirR6R3lpM8OpP(o any, m8 any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("var")) {
		return alHas(m8, xaAirVOpArg1(o))
	} else if alEq(tg, alSym("imm-i")) {
		return alAnd(xaAirS3FixnumP(xaAirVOpArg1(o)), func() any { return ((xaAirVOpArg1(o) & 7) == 0) })
	} else {
		return nil
	}
}

// local
func xaAirR6R3lpM8Iv(iv []any, i int64, n int64, vt any, m8 any, chg any) any {
	if (i >= n) {
		return alCons(m8, chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((d == nil) || alHas(m8, d)) {
			return xaAirR6R3lpM8Iv(iv, alWrap((i + 1)), n, vt, m8, chg)
		} else {
			ok := alOr(
				alAnd(
					alEqual(op, "l.shl"),
					func() any {
						return alAnd(
							(xaListLen(as) == 2),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")),
									func() any {
										return alAnd(
											xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))),
											func() any {
												return ((xaAirVOpArg1(nth(1, as)) >= 3) && (xaAirVOpArg1(nth(1, as)) <= 6))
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
						alAnd(
							alEqual(op, "l.val.bits"),
							func() any {
								return alAnd(
									(xaListLen(as) == 1),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(alHead(as)), alSym("var")),
											func() any {
												return xaAirR5sbHasFixP(xaAirVValFacts(xaAirVOpArg1(alHead(as)), vt))
											},
										)
									},
								)
							},
						),
						func() any {
							return alAnd(
								(alEqual(op, "l.add") || alEqual(op, "l.sub")),
								func() any {
									return alAnd(
										(xaListLen(as) == 2),
										func() any {
											return alAnd(xaAirR6R3lpM8OpP(nth(0, as), m8), func() any { return xaAirR6R3lpM8OpP(nth(1, as), m8) })
										},
									)
								},
							)
						},
					)
				},
			)
			return xaAirR6R3lpM8Iv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				func() any { if alTruthy(ok) { return alPut(m8, d, true) }; return m8 }(),
				alOr(chg, func() any { return ok }),
			)
		}
	}
}

// local
func xaAirR6R3lpM8Blks(blks []any, b int64, nb int64, vt any, m8 any, chg any) any {
	if (b >= nb) {
		return alCons(m8, chg)
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR6R3lpM8Iv(iv, 0, alLen(iv), vt, m8, chg)
		return xaAirR6R3lpM8Blks(blks, alWrap((b + 1)), nb, vt, alHead(r), alTail(r))
	}
}

// local
func xaAirR6R3lpM8ArgsOk(argss any, pi int64, pn any, m8 any, seen any) any {
	if (argss == nil) {
		return seen
	} else {
		as := alHead(argss)
		a := func() any { if (pi < xaListLen(as)) { return nth(pi, as) }; return nil }()
		if (a == nil) {
			return nil
		} else if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pn)) {
			return xaAirR6R3lpM8ArgsOk(alTail(argss), pi, pn, m8, seen)
		} else if alTruthy(xaAirR6R3lpM8OpP(a, m8)) {
			return xaAirR6R3lpM8ArgsOk(alTail(argss), pi, pn, m8, true)
		} else {
			return nil
		}
	}
}

// local
func xaAirR6R3lpM8Ps(ps any, pi int64, argss any, m8 any, chg any) any {
	if ((ps == nil) || (argss == nil)) {
		return alCons(m8, chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		if (alHas(m8, pn) || (!(alEqual(alStr(xaAirVParamType(p)), "i64")))) {
			return xaAirR6R3lpM8Ps(alTail(ps), alWrap((pi + 1)), argss, m8, chg)
		} else {
			ok := xaAirR6R3lpM8ArgsOk(argss, pi, pn, m8, nil)
			return xaAirR6R3lpM8Ps(
				alTail(ps),
				alWrap((pi + 1)),
				argss,
				func() any { if alTruthy(ok) { return alPut(m8, pn, true) }; return m8 }(),
				alOr(chg, func() any { return ok }),
			)
		}
	}
}

// local
func xaAirR6R3lpM8Pblks(blks []any, b int64, nb int64, it any, incM any, m8 any, chg any) any {
	if (b >= nb) {
		return alCons(m8, chg)
	} else {
		blk := alVecRef(blks, b)
		knm := alStr(xaAirBlkName(blk))
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(it, knm)) {
			return xaAirR6R3lpM8Pblks(blks, alWrap((b + 1)), nb, it, incM, m8, chg)
		} else {
			r := xaAirR6R3lpM8Ps(xaAirBlkParams(blk), 0, alGet(incM, knm), m8, chg)
			return xaAirR6R3lpM8Pblks(blks, alWrap((b + 1)), nb, it, incM, alHead(r), alTail(r))
		}
	}
}

// local
func xaAirR6R3lpM8Fix(blks []any, nb int64, it any, incM any, vt any, m8 any, rem int64) any {
	if (rem <= 0) {
		return m8
	} else {
		r1 := xaAirR6R3lpM8Blks(blks, 0, nb, vt, m8, nil)
		r2 := xaAirR6R3lpM8Pblks(blks, 1, nb, it, incM, alHead(r1), alTail(r1))
		if alTruthy(alTail(r2)) {
			return xaAirR6R3lpM8Fix(blks, nb, it, incM, vt, alHead(r2), alWrap((rem - 1)))
		} else {
			return alHead(r2)
		}
	}
}

func xaAirR6R3lpCollectM8(blks []any, nb int64, defM any, vt any) any {
	return xaAirR6R3lpM8Fix(
		blks,
		nb,
		xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{}),
		xaAirR5CollectIncArgs(blks, 0, nb, map[any]any{}),
		vt,
		map[any]any{},
		4,
	)
}

// Relocated from `xa_air_opt_r3.aln`: verify offset-folded `(l.storex ... base idx esz (11 + c*esz))` (`c > 0`)
// is strictly in-bounds of `base` via exact `a:`, downward mod-8 `d:`, window-guard `w:`, or `(len-is L)` `b:`
// (including exact upward mod-8 bucket `vn % 8 == 0 && floor((kv-1-c0)/8) <= floor((L-1-c)/8)`!).
func xaAirR6R3lpStorexOffOk(base any, idxOp any, c int64, fs any, nnM any, l1 any, m8 any) any {
	return alAnd(
		alEq(xaAirVOpTag(idxOp), alSym("var")),
		func() any {
			return func() any {
				vn := xaAirVOpArg1(idxOp)
				return alOr(
					alHas(nnM, xaAirR3lpPairKey(base, alCat("a:", alStr(alLen(vn)), ":", vn, ":", alStr(c)))),
					func() any {
						return alOr(
							func() any {
								dc := alGet(nnM, xaAirR3lpPairKey(base, alCat("d:", alStr(alLen(vn)), ":", vn, ":", alStr(alDiv(c, 8)))))
								return ((!(dc == nil)) && (c <= dc))
							}(),
							func() any {
								return alOr(
									func() any {
										wk := alGet(nnM, xaAirR3lpPairKey(base, alCat("w:", alStr(alLen(vn)), ":", vn)))
										return (pairp(wk) &&
											(alHead(wk) >= 0) &&
											(alTail(wk) >= 0) &&
											(c >= alHead(wk)) &&
											(alWrap((c - alHead(wk))) <= alTail(wk)))
									}(),
									func() any {
										return func() any {
											bk := alGet(nnM, xaAirR3lpPairKey(base, alCat("b:", alStr(alLen(vn)), ":", vn)))
											lk := xaAirR6R3lpLenKEx(base, fs, l1)
											return (pairp(bk) &&
												(!(lk == nil)) &&
												(alHead(bk) >= 0) &&
												(alTail(bk) > 0) &&
												(alHead(bk) < alTail(bk)) &&
												(c < lk) &&
												(((c >= alHead(bk)) &&
														(alTail(bk) <= lk) &&
														(alWrap((c - alHead(bk))) <= alWrap((lk - alTail(bk))))) ||
													((!(m8 == nil)) &&
														alHas(m8, vn) &&
														(alTail(bk) <= lk) &&
														(c >= alHead(bk)) &&
														(alDiv(alWrap((alWrap((alTail(bk) - 1)) - alHead(bk))), 8) <= alDiv(alWrap((alWrap((lk - 1)) - c)), 8))) ||
													((!(m8 == nil)) &&
														alHas(m8, vn) &&
														(alTail(bk) <= lk) &&
														(c <= alHead(bk)) &&
														(alDiv(c, 8) == alDiv(alHead(bk), 8)))))
										}()
									},
								)
							},
						)
					},
				)
			}()
		},
	)
}

// Extract dominating `(base . "v:x")` from `b`'s sole predecessor `p = idom[b]` when `pc[b] == 1` and `p` ends in
// `(br (l.ult x len(base)) b other)` (`other != b`), proving `0 <= x < len(base)` on every exit of `b`!
func xaAirR6R3lpSolePredUlt(b int64, blks []any, idom any, pc any, defM any, vt any) any {
	if ((b <= 0) || (!(alEqual(alGet(pc, b), 1)))) {
		return nil
	} else {
		p := func() any { if vecp(idom) { return alVecRef(idom, b) }; return alGet(idom, b) }()
		if ((p == nil) || (p < 0) || (p == b)) {
			return nil
		} else {
			ptm := xaAirBlkTerm(alVecRef(blks, p))
			bnm := alStr(xaAirBlkName(alVecRef(blks, b)))
			if ((ptm == nil) || (!(alEqual(alStr(xaAirTermOp(ptm)), "br")))) {
				return nil
			} else {
				tas := xaAirTermArgs(ptm)
				if ((xaListLen(tas) >= 3) &&
					alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
					alEqual(alStr(xaAirVOpArg1(nth(1, tas))), bnm) &&
					((!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) ||
						(!(alEqual(alStr(xaAirVOpArg1(nth(2, tas))), bnm))))) {
					return xaAirR3lpBrUltPair(nth(0, tas), defM, vt)
				} else {
					return nil
				}
			}
		}
	}
}

// Constant-limit analog of `xa-air-r3lp-br-ult-pair`: matches `(l.ult (var x) (imm-i K))` (`K > 0`) -> `(cons x K)`.
// local
func xaAirR6R3lpConstUltPair(cOp any, defM any) any {
	if (!(alEq(xaAirVOpTag(cOp), alSym("var")))) {
		return nil
	} else {
		ci := alGet(defM, xaAirVOpArg1(cOp))
		cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
		if ((xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
			(xaAirVOpArg1(nth(1, cas)) > 0)) {
			return alCons(xaAirVOpArg1(nth(0, cas)), xaAirVOpArg1(nth(1, cas)))
		} else {
			return nil
		}
	}
}

// local
func xaAirR6R3lpSolePredCult(b int64, blks []any, idom any, pc any, defM any) any {
	if ((b <= 0) || (!(alEqual(alGet(pc, b), 1)))) {
		return nil
	} else {
		p := func() any { if vecp(idom) { return alVecRef(idom, b) }; return alGet(idom, b) }()
		if ((p == nil) || (p < 0) || (p == b)) {
			return nil
		} else {
			ptm := xaAirBlkTerm(alVecRef(blks, p))
			bnm := alStr(xaAirBlkName(alVecRef(blks, b)))
			if ((ptm == nil) || (!(alEqual(alStr(xaAirTermOp(ptm)), "br")))) {
				return nil
			} else {
				tas := xaAirTermArgs(ptm)
				if ((xaListLen(tas) >= 3) &&
					alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
					alEqual(alStr(xaAirVOpArg1(nth(1, tas))), bnm) &&
					((!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) ||
						(!(alEqual(alStr(xaAirVOpArg1(nth(2, tas))), bnm))))) {
					return xaAirR6R3lpConstUltPair(nth(0, tas), defM)
				} else {
					return nil
				}
			}
		}
	}
}

// Compute tight constant upper bound `kmax` (> 0, or -1 if any incoming edge is unproven) across EVERY incoming
// edge to block `knm` for param index `pi` (handling `(l.ult a (i K))` on true edges or sole-pred true edges!).
// local
func xaAirR6R3lpCubTargs(tas any, knm any, pi int64, bpr any, ppr any, firstBrP any, kmax int64) int64 {
	if (tas == nil) {
		return kmax
	} else {
		o := alHead(tas)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), knm)) {
			as := nth(2, o)
			a := func() any { if (pi < xaListLen(as)) { return nth(pi, as) }; return nil }()
			ek := func() any {
				if (a == nil) {
					return -1
				} else if (alTruthy(firstBrP) &&
					(!(bpr == nil)) &&
					alEq(xaAirVOpTag(a), alSym("var")) &&
					alEqual(xaAirVOpArg1(a), alHead(bpr))) {
					return alTail(bpr)
				} else if ((!(ppr == nil)) && alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), alHead(ppr))) {
					return alTail(ppr)
				} else if (alEq(xaAirVOpTag(a), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a))) &&
					(xaAirVOpArg1(a) >= 0)) {
					return alWrap((xaAirVOpArg1(a) + 1))
				} else {
					return -1
				}
			}()
			if (ek <= 0) {
				return -1
			} else {
				return xaAirR6R3lpCubTargs(
					alTail(tas),
					knm,
					pi,
					bpr,
					ppr,
					nil,
					func() any { if (ek > kmax) { return ek }; return kmax }(),
				)
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR6R3lpCubTargs(alCons(nth(2, o), alTail(tas)), knm, pi, nil, ppr, nil, kmax)
		} else {
			return xaAirR6R3lpCubTargs(
				alTail(tas),
				knm,
				pi,
				bpr,
				ppr,
				func() any { if alEq(tg, alSym("blk-ref")) { return nil }; return firstBrP }(),
				kmax,
			)
		}
	}
}

// local
func xaAirR6R3lpCubBlks(preds any, blks []any, knm any, pi int64, idom any, pc any, defM any, kmax int64) int64 {
	if (preds == nil) {
		return kmax
	} else {
		b := alHead(preds)
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR6R3lpCubBlks(alTail(preds), blks, knm, pi, idom, pc, defM, kmax)
		} else {
			top := alStr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			bpr := func() any { if (alEqual(top, "br") && (xaListLen(tas) >= 3)) { return xaAirR6R3lpConstUltPair(nth(0, tas), defM) }; return nil }()
			ppr := xaAirR6R3lpSolePredCult(b, blks, idom, pc, defM)
			k1 := xaAirR6R3lpCubTargs(tas, knm, pi, bpr, ppr, true, kmax)
			if (k1 < 0) {
				return -1
			} else {
				return xaAirR6R3lpCubBlks(alTail(preds), blks, knm, pi, idom, pc, defM, k1)
			}
		}
	}
}

// local
func xaAirR6R3lpMarkConstP(ks any, pn any, kmax int64, vt any, nnM any, l1 any) any {
	if (ks == nil) {
		return nnM
	} else {
		base := alHead(ks)
		fs := xaAirVValFacts(base, vt)
		lk := func() any { if alTruthy(xaAirDpPackedVecKindP(fs)) { return xaAirR6R3lpLenKEx(base, fs, l1) }; return nil }()
		return xaAirR6R3lpMarkConstP(
			alTail(ks),
			pn,
			kmax,
			vt,
			func() any { if ((!(lk == nil)) && (kmax <= lk)) { return alPut(nnM, xaAirR3lpPairKey(base, alCat("v:", pn)), true) }; return nnM }(),
			l1,
		)
	}
}

func xaAirR6R3lpAddConstParam(pn any, pi int64, preds any, blks []any, knm any, idom any, pc any, defM any, vt any, nnM any, l1 any) any {
	pv := alGet(nnM, "x00pvk")
	ks := func() any { if pairp(pv) { return alTail(pv) }; return alTail(xaAirR3lpPvkOf(vt, l1)) }()
	kmax := func() any { if (ks == nil) { return 0 }; return xaAirR6R3lpCubBlks(preds, blks, knm, pi, idom, pc, defM, 0) }()
	if (kmax <= 0) {
		return nnM
	} else {
		return xaAirR6R3lpMarkConstP(ks, pn, kmax, vt, nnM, l1)
	}
}

// Match window-guard limit `wg = (l.select (l.uge len W) (l.sub len W) 0)` (`0 < W <= 1048576`) where
// `len = (l.load i64 base 3)` (`base` packed-vec): on true branch of `(l.ult a0 wg)`, `len >= W` and
// `0 <= a0 < len - W`, proving `0 <= v + c < len` for EVERY `c0 <= c <= c0 + W`!
func xaAirR6R3lpAddWgUlt(a0 any, lenOp any, defM any, vt any, nnM any) any {
	if (!(alEq(xaAirVOpTag(lenOp), alSym("var")))) {
		return nnM
	} else {
		si := alGet(defM, xaAirVOpArg1(lenOp))
		if ((si == nil) ||
			(!(alEqual(alStr(xaAirInstOp(si)), "l.select"))) ||
			(!(xaListLen(xaAirInstArgs(si)) == 3))) {
			return nnM
		} else {
			sas := xaAirInstArgs(si)
			ci := func() any { if alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) { return alGet(defM, xaAirVOpArg1(nth(0, sas))) }; return nil }()
			di := func() any { if alEq(xaAirVOpTag(nth(1, sas)), alSym("var")) { return alGet(defM, xaAirVOpArg1(nth(1, sas))) }; return nil }()
			ok := alAnd(
				(!(ci == nil)),
				func() any {
					return alAnd(
						(!(di == nil)),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirInstOp(ci)), "l.uge"),
								func() any {
									return alAnd(
										(xaListLen(xaAirInstArgs(ci)) == 2),
										func() any {
											return alAnd(
												alEqual(alStr(xaAirInstOp(di)), "l.sub"),
												func() any {
													return alAnd(
														(xaListLen(xaAirInstArgs(di)) == 2),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(2, sas)), alSym("imm-i")),
																func() any {
																	return alAnd(
																		alEqual(xaAirVOpArg1(nth(2, sas)), 0),
																		func() any {
																			return alAnd(
																				alEqual(nth(0, xaAirInstArgs(ci)), nth(0, xaAirInstArgs(di))),
																				func() any {
																					return alAnd(
																						alEqual(nth(1, xaAirInstArgs(ci)), nth(1, xaAirInstArgs(di))),
																						func() any {
																							return alAnd(
																								alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ci))), alSym("imm-i")),
																								func() any {
																									return alAnd(
																										xaAirS3FixnumP(xaAirVOpArg1(nth(1, xaAirInstArgs(ci)))),
																										func() any {
																											return ((xaAirVOpArg1(nth(1, xaAirInstArgs(ci))) > 0) &&
																												(xaAirVOpArg1(nth(1, xaAirInstArgs(ci))) <= 1048576))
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
			base := func() any { if alTruthy(ok) { return xaAirR3lpLenBase(nth(0, xaAirInstArgs(ci)), defM, vt) }; return nil }()
			if (base == nil) {
				return nnM
			} else {
				w := xaAirVOpArg1(nth(1, xaAirInstArgs(ci)))
				ml := func() any {
					m0 := xaAirR6R3lpUltMinLen(a0, defM, vt)
					if (w > m0) {
						return w
					} else {
						return m0
					}
				}()
				oml := alGet(nnM, alCat("ml:", base))
				n1 := func() any { if ((oml == nil) || (ml > oml)) { return alPut(nnM, alCat("ml:", base), ml) }; return nnM }()
				if (!(alEq(xaAirVOpTag(a0), alSym("var")))) {
					return n1
				} else {
					v := xaAirVOpArg1(a0)
					n2 := alPut(n1, xaAirR3lpPairKey(base, alCat("v:", v)), true)
					ak := xaAirR6R3lpAddKey(v, defM)
					n3 := func() any { if (ak == nil) { return n2 }; return alPut(n2, xaAirR3lpPairKey(base, ak), true) }()
					n4 := xaAirR6R3lpAddMod8Hi(base, v, defM, vt, n3)
					bc := xaAirR6R3lpAddBaseC(v, defM)
					vn := alHead(bc)
					c0 := alTail(bc)
					return alPut(n4, xaAirR3lpPairKey(base, alCat("w:", alStr(alLen(vn)), ":", vn)), alCons(c0, w))
				}
			}
		}
	}
}

// Relocated helper for `xa-air-r3lp-nn-const-ult`: for every packed-vec var `base` in `vt` carrying `(len-is L)` with
// `0 < kv <= L`, record `(l.ult a0 kv)` in `nn-m` (`v:<v>`, `a:<base>:<c>`, `i:<k>`, `ml:<base>`, and `b:<v> -> (c0 . kv)`
// proving `0 <= v + c0 < kv <= L`, so any `c >= c0` with `kv + (c - c0) <= L` satisfies `0 <= v + c < L`!).
func xaAirR6R3lpAddConstUlt(ks any, a0 any, ak any, kv int64, ml int64, defM any, vt any, nnM any, l1 any) any {
	if (ks == nil) {
		return nnM
	} else {
		base := alHead(ks)
		fs := xaAirVValFacts(base, vt)
		lk := func() any { if alTruthy(xaAirDpPackedVecKindP(fs)) { return xaAirR6R3lpLenKEx(base, fs, l1) }; return nil }()
		if ((lk == nil) || (kv > lk)) {
			return xaAirR6R3lpAddConstUlt(alTail(ks), a0, ak, kv, ml, defM, vt, nnM, l1)
		} else {
			k1 := func() any {
				if alEq(xaAirVOpTag(a0), alSym("var")) {
					return alCat("v:", xaAirVOpArg1(a0))
				} else if (alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
					(xaAirVOpArg1(a0) >= 0)) {
					return alCat("i:", alStr(xaAirVOpArg1(a0)))
				} else {
					return nil
				}
			}()
			n1 := func() any { if (k1 == nil) { return nnM }; return alPut(nnM, xaAirR3lpPairKey(base, k1), true) }()
			n2 := func() any { if (ak == nil) { return n1 }; return alPut(n1, xaAirR3lpPairKey(base, ak), true) }()
			oml := alGet(n2, alCat("ml:", base))
			n3 := func() any { if ((ml > 0) && ((oml == nil) || (ml > oml))) { return alPut(n2, alCat("ml:", base), ml) }; return n2 }()
			n3b := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaAirR6R3lpAddMod8Hi(base, xaAirVOpArg1(a0), defM, vt, n3) }; return n3 }()
			n4 := func() any {
				if alEq(xaAirVOpTag(a0), alSym("var")) {
					bc := xaAirR6R3lpAddBaseC(xaAirVOpArg1(a0), defM)
					vn := alHead(bc)
					c0 := alTail(bc)
					bk := xaAirR3lpPairKey(base, alCat("b:", alStr(alLen(vn)), ":", vn))
					ob := alGet(n3b, bk)
					if ((ob == nil) ||
						((c0 <= alHead(ob)) && (alWrap((kv - c0)) <= alWrap((alTail(ob) - alHead(ob)))))) {
						return alPut(n3b, bk, alCons(c0, kv))
					} else {
						return n3b
					}
				} else {
					return n3b
				}
			}()
			return xaAirR6R3lpAddConstUlt(alTail(ks), a0, ak, kv, ml, defM, vt, n4, l1)
		}
	}
}

// Helpers relocated from `xa_air_opt_r3.aln` to keep it <= 3,000 LOC:
// `xa-air-r6-r3lp-add-key`: extract injective offset-folded store key `"a:<len>:<base>:<c>"` from `v = (l.add base (i c))`.
// `xa-air-r6-r3lp-ult-min-len`: extract proven minimum vector length `min-len > k` from `(l.ult a0 len(base))`.
func xaAirR6R3lpAddKey(v any, defM any) any {
	di := alGet(defM, v)
	if ((di == nil) || (!(alEqual(alStr(xaAirInstOp(di)), "l.add")))) {
		return nil
	} else {
		das := xaAirInstArgs(di)
		if (!(xaListLen(das) == 2)) {
			return nil
		} else {
			p0 := nth(0, das)
			p1 := nth(1, das)
			if (alEq(xaAirVOpTag(p0), alSym("var")) &&
				alEq(xaAirVOpTag(p1), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p1))) &&
				(xaAirVOpArg1(p1) > 0)) {
				bn := xaAirVOpArg1(p0)
				return alCat("a:", alStr(alLen(bn)), ":", bn, ":", alStr(xaAirVOpArg1(p1)))
			} else if (alEq(xaAirVOpTag(p1), alSym("var")) &&
				alEq(xaAirVOpTag(p0), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(p0))) &&
				(xaAirVOpArg1(p0) > 0)) {
				bn := xaAirVOpArg1(p1)
				return alCat("a:", alStr(alLen(bn)), ":", bn, ":", alStr(xaAirVOpArg1(p0)))
			} else {
				return nil
			}
		}
	}
}

func xaAirR6R3lpUltMinLen(a0 any, defM any, vt any) int64 {
	if (alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
		(xaAirVOpArg1(a0) >= 0)) {
		return alWrap((xaAirVOpArg1(a0) + 1))
	} else if alEq(xaAirVOpTag(a0), alSym("var")) {
		di := alGet(defM, xaAirVOpArg1(a0))
		if ((di == nil) ||
			(!(alEqual(alStr(xaAirInstOp(di)), "l.add"))) ||
			(!(xaListLen(xaAirInstArgs(di)) == 2))) {
			return 0
		} else {
			p0 := nth(0, xaAirInstArgs(di))
			p1 := nth(1, xaAirInstArgs(di))
			vp := func() any {
				if (alEq(xaAirVOpTag(p0), alSym("var")) && alEq(xaAirVOpTag(p1), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(p0), xaAirVOpArg1(p1))
				} else if (alEq(xaAirVOpTag(p1), alSym("var")) && alEq(xaAirVOpTag(p0), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(p1), xaAirVOpArg1(p0))
				} else {
					return nil
				}
			}()
			si := func() any { if ((!(vp == nil)) && alTruthy(xaAirS3FixnumP(alTail(vp))) && (alTail(vp) >= 0)) { return alGet(defM, alHead(vp)) }; return nil }()
			sh := func() any {
				if ((!(si == nil)) &&
					alEqual(alStr(xaAirInstOp(si)), "l.shl") &&
					(xaListLen(xaAirInstArgs(si)) == 2) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(si))), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, xaAirInstArgs(si))))) &&
					(xaAirVOpArg1(nth(1, xaAirInstArgs(si))) >= 1) &&
					(xaAirVOpArg1(nth(1, xaAirInstArgs(si))) <= 6)) {
					return xaAirVOpArg1(nth(1, xaAirInstArgs(si)))
				} else if ((!(vp == nil)) &&
					(!(si == nil)) &&
					alEqual(alStr(xaAirInstOp(si)), "l.val.bits") &&
					(xaListLen(xaAirInstArgs(si)) == 1) &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(si))), alSym("var")) &&
					alTruthy(xaAirR5sbHasFixP(xaAirVValFacts(xaAirVOpArg1(alHead(xaAirInstArgs(si))), vt)))) {
					return 3
				} else if ((!(vp == nil)) && alTruthy(xaAirR5sbHasFixP(xaAirVValFacts(alHead(vp), vt)))) {
					return 3
				} else {
					return 0
				}
			}()
			if (sh > 0) {
				return alWrap(((alTail(vp) & alWrap((alWrap(alShl(1, sh)) - 1))) + 1))
			} else {
				return 0
			}
		}
	} else {
		return 0
	}
}

// Collect set of dead uncalled module-local PTW wrapper names (`w = ptw-m[twin]` with 0 references in `fns`
// and no `entry`/`ffi-export`/`wproof-body` attr) so unreachable wrappers never poison `(len-is K)` on live `__pwf` twins!
// local
func xaAirR7mRefOps(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("imm-sym")) {
			return xaAirR7mRefOps(alTail(ops), alPut(m, alStr(xaAirVOpArg1(o)), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR7mRefOps(xaAppendFast(nth(2, o), alTail(ops)), m)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR7mRefOps(alCons(nth(2, o), alTail(ops)), m)
		} else {
			return xaAirR7mRefOps(alTail(ops), m)
		}
	}
}

// local
func xaAirR7mRefIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirR7mRefIv(iv, alWrap((i + 1)), n, xaAirR7mRefOps(xaAirInstArgs(alVecRef(iv, i)), m))
	}
}

// local
func xaAirR7mRefBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		m1 := xaAirR7mRefIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), m)
		return xaAirR7mRefBlks(
			blks,
			alWrap((b + 1)),
			nb,
			func() any { if (tm == nil) { return m1 }; return xaAirR7mRefOps(xaAirTermArgs(tm), m1) }(),
		)
	}
}

func xaAirR7mRefFns(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaAirR7mRefFns(alTail(fns), xaAirR7mRefBlks(blks, 0, alLen(blks), m))
	}
}

func xaAirR7mPtwWrappers(ks any, ptwM any, m any) any {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		v := alGet(ptwM, k)
		wn := func() any {
			if stringp(v) {
				return v
			} else if (stringp(k) && (alLen(k) > 5) && alTruthy(stringEqAt(k, alWrap((alLen(k) - 5)), "__pwf"))) {
				return alSub(k, 0, alWrap((alLen(k) - 5)))
			} else {
				return nil
			}
		}()
		return xaAirR7mPtwWrappers(
			alTail(ks),
			ptwM,
			func() any { if (wn == nil) { return m }; return alPut(m, wn, true) }(),
		)
	}
}

func xaAirR7mDeadWrappers(fns any, wrM any, refM any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		isDead := alAnd(
			alHas(wrM, nm),
			func() any {
				return alAnd(
					(!(alHas(refM, nm))),
					func() any {
						return alAnd(
							(!(alEqual(nm, "main"))),
							func() any {
								return alAnd(
									alOr(xaAirVHasAttrP(at, "mod-local"), func() any { return xaAirVHasAttrP(at, "closed-world") }),
									func() any {
										return ((!(alTruthy(xaAirVHasAttrP(at, "entry")))) &&
											(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
											(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))) &&
											(!(alTruthy(xaAirVHasAttrP(at, "isr")))) &&
											(!(alTruthy(xaAirVHasAttrP(at, "no-tc")))) &&
											(!(alTruthy(xaAirVHasAttrP(at, "noguard")))))
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirR7mDeadWrappers(
			alTail(fns),
			wrM,
			refM,
			func() any { if alTruthy(isDead) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// local
func xaAirR7mScanLiveFns(fns any, deadM any, csM any, badM any) any {
	if (fns == nil) {
		return alCons(csM, badM)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		if alHas(deadM, nm) {
			return xaAirR7mScanLiveFns(alTail(fns), deadM, csM, badM)
		} else {
			blks := xaAirFnBlocks(fn)
			nb := alLen(blks)
			ps0 := func() any { if (nb >= 1) { return xaAirBlkParams(alVecRef(blks, 0)) }; return nil }()
			p0nm := func() any { if pairp(ps0) { return xaAirVParamName(alHead(ps0)) }; return "" }()
			r := xaAirR3lpScanCBlks(blks, 0, nb, nm, p0nm, xaAirFnValtbl(fn), csM, badM)
			return xaAirR7mScanLiveFns(alTail(fns), deadM, alHead(r), alTail(r))
		}
	}
}

func xaAirR6mRoundsData(fns any, ptwM any, lpM any, deadM any, dref any, rem int64) any {
	if (rem <= 0) {
		return fns
	} else {
		sc := xaAirR7mScanLiveFns(fns, deadM, map[any]any{}, dref)
		r1 := xaAirR3lpAddP0Fns(fns, ptwM, alHead(sc), alTail(sc), lpM, nil, nil)
		f1 := func() any { if alTruthy(alTail(r1)) { return alHead(r1) }; return fns }()
		r2 := xaAirR6mMapFns(f1, lpM, nil, nil)
		if ((!alTruthy(alTail(r1))) && (!alTruthy(alTail(r2)))) {
			return f1
		} else {
			return xaAirR6mRoundsData(
				func() any { if alTruthy(alTail(r2)) { return alHead(r2) }; return f1 }(),
				ptwM,
				lpM,
				deadM,
				dref,
				alWrap((rem - 1)),
			)
		}
	}
}

func xaAirR6mRounds(fns any, ptwM any, lpM any, deadM any, rem int64) any {
	return xaAirR6mRoundsData(fns, ptwM, lpM, deadM, map[any]any{}, rem)
}

// True when terminator `(top tas)` is a non-user trap (runtime guard, not an explicit `(error ...)` backtrace site).
func xaAirOptNonuserTrapP(top any, tas any) any {
	return (alEqual(top, "trap") && (!(pairp(tas) && alEqual(alStr(xaAirVOpArg1(alHead(tas))), "user"))))
}

// local
func xaAirOptLvImmSelAidx(hps any, k int64, ivIdx int64, largs any, found int64) int64 {
	if ((hps == nil) || (largs == nil)) {
		return found
	} else if ((k == ivIdx) || alEqual(alHead(largs), []any{alSym("var"), nth(0, alHead(hps))})) {
		return xaAirOptLvImmSelAidx(alTail(hps), alWrap((k + 1)), ivIdx, alTail(largs), found)
	} else if (found >= 0) {
		return -1
	} else {
		return xaAirOptLvImmSelAidx(alTail(hps), alWrap((k + 1)), ivIdx, alTail(largs), k)
	}
}

// Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from an if-converted latch `l.select` in `cblk`.
func xaAirOptLvIntMmSel(cblk any, lp any, iv any, fx_2 any) any {
	blocks := alVecRef(fx_2, 0)
	lblk := alVecRef(blocks, alVecRef(lp, 3))
	cterm := xaAirBlkTerm(cblk)
	hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
	aidx := func() any {
		if ((!(cterm == nil)) &&
			alEqual(xaAirBlkName(cblk), xaAirBlkName(lblk)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(cterm)), "jump")) {
			return xaAirOptLvImmSelAidx(hps, 0, alVecRef(iv, 0), alVecRef(lp, 6), -1)
		} else {
			return -1
		}
	}()
	if (aidx < 0) {
		return nil
	} else {
		p := nth(aidx, hps)
		pn := nth(0, p)
		pty := nth(1, p)
		aval := alEqual(pty, "val")
		la := nth(aidx, alVecRef(lp, 6))
		sa := func() any { if alEqual(xaAirOptLoopDefOp(la, fx_2), "l.select") { return xaAirOptLoopDefArgs(la, fx_2) }; return nil }()
		cop := func() any { if (pairp(sa) && (xaListLen(sa) == 3)) { return xaAirOptLoopDefOp(nth(0, sa), fx_2) }; return "" }()
		ca := func() any { if (alLen(cop) > 0) { return xaAirOptLoopDefArgs(nth(0, sa), fx_2) }; return nil }()
		ta := func() any { if pairp(sa) { return nth(1, sa) }; return nil }()
		fa := func() any { if (pairp(sa) && (xaListLen(sa) == 3)) { return nth(2, sa) }; return nil }()
		tIsA := alEqual(ta, []any{alSym("var"), pn})
		fIsA := alEqual(fa, []any{alSym("var"), pn})
		if (!((xaListLen(ca) == 2) &&
			(alEqual(pty, "i64") || (alTruthy(aval) && alTruthy(xaAirOptLoopFixParamP(pn, lp, fx_2)))) &&
			((alTruthy(tIsA) && (!alTruthy(fIsA))) || (alTruthy(fIsA) && (!alTruthy(tIsA)))))) {
			return nil
		} else {
			return []any{
				cop,
				nth(0, ca),
				nth(1, ca),
				func() any { if alTruthy(fIsA) { return ta }; return fa }(),
				fIsA,
				aidx,
				aval,
				pn,
			}
		}
	}
}

