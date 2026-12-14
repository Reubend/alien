// [Alien pure view (go) | 26 fns, 0 structs | 0 effectful]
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

// True when `k` is in integer list `ks`.
// local
func xaAirR22MemI(ks any, k int64) bool {
	if (ks == nil) {
		return nil
	} else if (alHead(ks) == k) {
		return true
	} else {
		return xaAirR22MemI(alTail(ks), k)
	}
}

// Seed `s61-m` with every `i64` param whose `(range lo hi)` fact lies inside signed 61-bit `[-2^60, 2^60-1]`.
// local
func xaAirR22SeedS61Ps(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		rg := xaAirR18rfRangeFact(xaAirVParamFacts(p))
		return xaAirR22SeedS61Ps(
			alTail(ps),
			func() any {
				if (alEqual(ty, "i64") &&
					pairp(rg) &&
					(alHead(rg) >= -1152921504606846976) &&
					(alTail(rg) <= 1152921504606846975)) {
					return alPut(m, nm, true)
				} else {
					return m
				}
			}(),
		)
	}
}

// Scan instructions of one block to mark every `i64` value guaranteed in `[-2^60, 2^60-1]` (`l.sar >= 3`, `l.sext`/`l.zext i32`).
// local
func xaAirR22S61Iv(iv []any, i int64, n int64, vt any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		ok := alAnd(
			pairp(ds),
			func() any {
				return alAnd(
					(alTail(ds) == nil),
					func() any {
						return alAnd(
							alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"),
							func() any {
								return alAnd(
									(xaListLen(as) == 2),
									func() any {
										return alOr(
											alAnd(
												alEqual(op, "l.sar"),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")),
														func() any {
															return alAnd(
																xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))),
																func() any {
																	return ((xaAirVOpArg1(nth(1, as)) >= 3) && (xaAirVOpArg1(nth(1, as)) <= 63))
																},
															)
														},
													)
												},
											),
											func() any {
												return ((alEqual(op, "l.sext") || alEqual(op, "l.zext")) &&
													alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
													alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
													alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
													alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32"))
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
		return xaAirR22S61Iv(
			iv,
			alWrap((i + 1)),
			n,
			vt,
			func() any { if alTruthy(ok) { return alPut(m, xaAirVDstName(alHead(ds)), true) }; return m }(),
		)
	}
}

// Scan all blocks to collect initial `s61-m` and all block names targeted by any instruction-level `blk-ref`.
// local
func xaAirR22S61Blks(blks []any, b int64, nb int64, vt any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		m1 := xaAirR22SeedS61Ps(xaAirBlkParams(blk), m)
		return xaAirR22S61Blks(blks, alWrap((b + 1)), nb, vt, xaAirR22S61Iv(iv, 0, alLen(iv), vt, m1))
	}
}

// Collect instruction-level `blk-ref` targets across `ops`.
// local
func xaAirR22IrefOps(ops any, m any) any {
	if (ops == nil) {
		return m
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) {
		return xaAirR22IrefOps(alTail(ops), alPut(m, alStr(xaAirVOpArg1(alHead(ops))), true))
	} else {
		return xaAirR22IrefOps(alTail(ops), m)
	}
}

// Collect instruction-level `blk-ref` targets across one block's instructions.
// local
func xaAirR22IrefIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirR22IrefIv(iv, alWrap((i + 1)), n, xaAirR22IrefOps(xaAirInstArgs(alVecRef(iv, i)), m))
	}
}

// Collect instruction-level `blk-ref` targets across all blocks.
// local
func xaAirR22IrefBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR22IrefBlks(blks, alWrap((b + 1)), nb, xaAirR22IrefIv(iv, 0, alLen(iv), m))
	}
}

// Check whether every incoming terminator edge to `(bnm, pidx)` passes a value in `s61-m` (or fixnum imm or self `pnm`).
// Returns `(cons ok-p non-self-p)`.
// local
func xaAirR22InOps(ops any, bnm string, pidx int64, pnm string, s61M any, ok any, nself any) any {
	if ((!alTruthy(ok)) || (ops == nil)) {
		return alCons(ok, nself)
	} else {
		a := alHead(ops)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), bnm)) {
			ea := xaAirVOpArg2(a)
			if (xaListLen(ea) <= pidx) {
				return alCons(nil, nil)
			} else {
				v := nth(pidx, ea)
				tg := xaAirVOpTag(v)
				if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(v), pnm)) {
					return xaAirR22InOps(alTail(ops), bnm, pidx, pnm, s61M, ok, nself)
				} else if (alEq(tg, alSym("var")) && alHas(s61M, xaAirVOpArg1(v))) {
					return xaAirR22InOps(alTail(ops), bnm, pidx, pnm, s61M, ok, true)
				} else if (alEq(tg, alSym("imm-i")) && alTruthy(xaAirS3FixnumP(xaAirVOpArg1(v)))) {
					return xaAirR22InOps(alTail(ops), bnm, pidx, pnm, s61M, ok, true)
				} else {
					return alCons(nil, nil)
				}
			}
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR22InOps(alCons(nth(2, a), alTail(ops)), bnm, pidx, pnm, s61M, ok, nself)
		} else {
			return xaAirR22InOps(alTail(ops), bnm, pidx, pnm, s61M, ok, nself)
		}
	}
}

// Walk all blocks' terminators checking incoming args for param `(bnm, pidx, pnm)`.
// local
func xaAirR22ParamS61P(blks []any, b int64, nb int64, bnm string, pidx int64, pnm string, s61M any, nself any) bool {
	if (b >= nb) {
		return nself
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		r := func() any { if (tm == nil) { return alCons(true, nself) }; return xaAirR22InOps(xaAirTermArgs(tm), bnm, pidx, pnm, s61M, true, nself) }()
		if (!alTruthy(alHead(r))) {
			return nil
		} else {
			return xaAirR22ParamS61P(blks, alWrap((b + 1)), nb, bnm, pidx, pnm, s61M, alTail(r))
		}
	}
}

// Promote block params of `blk` whose every incoming edge is already in `s61-m`.
// local
func xaAirR22S61BlkPs(ps any, pidx int64, bnm string, blks []any, nb int64, s61M any) any {
	if (ps == nil) {
		return s61M
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		return xaAirR22S61BlkPs(
			alTail(ps),
			alWrap((pidx + 1)),
			bnm,
			blks,
			nb,
			func() any {
				if (alEqual(ty, "i64") &&
					(!(alHas(s61M, nm))) &&
					alTruthy(xaAirR22ParamS61P(blks, 0, nb, bnm, pidx, nm, s61M, nil))) {
					return alPut(s61M, nm, true)
				} else {
					return s61M
				}
			}(),
		)
	}
}

// Promote `s61-m` across all non-handler blocks without instruction-level `blk-ref`s.
// local
func xaAirR22S61Params(blks []any, b int64, nb int64, irefM any, s61M any) any {
	if (b >= nb) {
		return s61M
	} else {
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		s1 := func() any { if ((b == 0) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(irefM, bnm)) { return s61M }; return xaAirR22S61BlkPs(xaAirBlkParams(blk), 0, bnm, blks, nb, s61M) }()
		return xaAirR22S61Params(blks, alWrap((b + 1)), nb, irefM, s1)
	}
}

// True when `T` is a scalar memory type supported by alias-free `l.store -> l.load` forwarding / self-store DSE.
// local
func xaAirR22MtyP(ty string) bool {
	return (alEqual(ty, "i8") ||
		alEqual(ty, "i16") ||
		alEqual(ty, "i32") ||
		alEqual(ty, "i64") ||
		alEqual(ty, "f64") ||
		alEqual(ty, "val"))
}

// Derive sole-predecessor edge state `(list eq-m ne-m nn-m ld-m st-m)` for block `b` from `out-m`.
// Inherits `eq-m`/`ne-m`/`nn-m` from `idom[b]`; inherits `ld-m`/`st-m` ONLY along a sole non-handler pred edge.
// local
func xaAirR22EdgeSt(b int64, blks []any, bi any, predsM any, defM any, vt any, irefM any, outM any, idom any) any {
	idb := alGet(idom, b)
	idSt := func() any { if ((b > 0) && (!(idb == nil)) && alHas(outM, idb)) { return alGet(outM, idb) }; return nil }()
	eq0 := func() any { if (idSt == nil) { return map[any]any{} }; return nth(0, idSt) }()
	ne0 := func() any { if (idSt == nil) { return map[any]any{} }; return nth(1, idSt) }()
	nn0 := func() any { if (idSt == nil) { return map[any]any{} }; return nth(2, idSt) }()
	ps := alGet(predsM, b)
	bblk := func() any { if (b > 0) { return alVecRef(blks, b) }; return nil }()
	bnm := func() any { if (bblk == nil) { return "" }; return alStr(xaAirBlkName(bblk)) }()
	soleP := ((b > 0) &&
		pairp(ps) &&
		(alTail(ps) == nil) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bblk), "handler")))) &&
		(!(alHas(irefM, bnm))))
	pSt := func() any { if (alTruthy(soleP) && alHas(outM, alHead(ps))) { return alGet(outM, alHead(ps)) }; return nil }()
	ld0 := func() any { if (pSt == nil) { return map[any]any{} }; return nth(3, pSt) }()
	st0 := func() any { if (pSt == nil) { return map[any]any{} }; return nth(4, pSt) }()
	if (!alTruthy(soleP)) {
		return []any{eq0, ne0, nn0, ld0, st0}
	} else {
		p := alHead(ps)
		pblk := alVecRef(blks, p)
		tm := xaAirBlkTerm(pblk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (!((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) {
			return []any{eq0, ne0, nn0, ld0, st0}
		} else {
			tb := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			fb := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			if ((tb == nil) || (fb == nil) || (tb == fb) || ((!(b == tb)) && (!(b == fb)))) {
				return []any{eq0, ne0, nn0, ld0, st0}
			} else {
				isT := (b == tb)
				ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
				cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
				cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
				if (!((xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(0, cas), vt)), "i64") &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))))) {
					return []any{eq0, ne0, nn0, ld0, st0}
				} else {
					x := xaAirVOpArg1(nth(0, cas))
					k := xaAirVOpArg1(nth(1, cas))
					eq1 := func() any { if ((alEqual(cop, "l.eq") && alTruthy(isT)) || (alEqual(cop, "l.ne") && (!alTruthy(isT)))) { return alPut(eq0, x, k) }; return eq0 }()
					neOld := alGet(ne0, x)
					ne1 := func() any {
						if (((alEqual(cop, "l.eq") && (!alTruthy(isT))) || (alEqual(cop, "l.ne") && alTruthy(isT))) &&
							(!(alTruthy(xaAirR22MemI(neOld, k)))) &&
							(xaListLen(neOld) < 8)) {
							return alPut(ne0, x, alCons(k, neOld))
						} else {
							return ne0
						}
					}()
					nn1 := func() any {
						if ((alEqual(cop, "l.lt") && (!alTruthy(isT)) && (k >= 0)) ||
							(alEqual(cop, "l.ge") && alTruthy(isT) && (k >= 0)) ||
							(alEqual(cop, "l.le") && (!alTruthy(isT)) && (k >= -1)) ||
							(alEqual(cop, "l.gt") && alTruthy(isT) && (k >= -1)) ||
							(alEqual(cop, "l.ult") && alTruthy(isT) && (k > 0)) ||
							(alEqual(cop, "l.ule") && alTruthy(isT) && (k >= 0))) {
							return alPut(nn0, x, true)
						} else {
							return nn0
						}
					}()
					return []any{eq1, ne1, nn1, ld0, st0}
				}
			}
		}
	}
}

// Rewrite one block's instructions for R22-A (eq/ne folding, sub-zero fold, 61-bit sar-shl unbox, self-store DSE & fwd).
// local
func xaAirR22FoldIv(iv []any, i int64, n int64, vt any, defM any, hrefM any, s61M any, eqM any, neM any, nnM any, ldM any, stM any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			defM,
			ldM,
			stM,
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		plain := ((xaAirInstAttrs(ins) == nil) && (xaAirInstFacts(ins) == nil))
		oneD := alAnd(plain, func() any { return (pairp(ds) && (alTail(ds) == nil)) })
		dnm := func() any { if alTruthy(oneD) { return xaAirVDstName(alHead(ds)) }; return "" }()
		dty := func() any { if alTruthy(oneD) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		if (alTruthy(plain) &&
			alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alTruthy(xaAirR22MtyP(alStr(xaAirVOpArg1(nth(0, as))))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
			(xaAirVOpArg1(nth(2, as)) >= 0)) {
			ty := alStr(xaAirVOpArg1(nth(0, as)))
			b := xaAirVOpArg1(nth(1, as))
			off := xaAirVOpArg1(nth(2, as))
			vop := xaAirOptSubstResolve(nth(3, as), subM, 0)
			key := alCat(ty, "|", b, "|", alStr(off))
			vnm := func() any { if alEq(xaAirVOpTag(vop), alSym("var")) { return xaAirVOpArg1(vop) }; return "" }()
			vOk := ((!(alEqual(vnm, ""))) && alEqual(alStr(xaAirVOpType(vop, vt)), ty))
			if (alTruthy(vOk) && alEqual(alGet(ldM, vnm), key)) {
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					defM,
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					ldM,
					stM,
					subM,
					acc,
					true,
				)
			} else {
				st1 := func() any { if alTruthy(vOk) { return alPut(map[any]any{}, key, alCons(vop, ty)) }; return map[any]any{} }()
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					defM,
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					map[any]any{},
					st1,
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alTruthy(oneD) &&
			alEqual(op, "l.load") &&
			(xaListLen(as) == 3) &&
			alTruthy(xaAirR22MtyP(dty)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), dty) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
			(xaAirVOpArg1(nth(2, as)) >= 0)) {
			key := alCat(dty, "|", xaAirVOpArg1(nth(1, as)), "|", alStr(xaAirVOpArg1(nth(2, as))))
			hit := alGet(stM, key)
			if (pairp(hit) && alEqual(alTail(hit), dty) && (!(alHas(hrefM, dnm)))) {
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					defM,
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					ldM,
					stM,
					alPut(subM, dnm, alHead(hit)),
					acc,
					true,
				)
			} else {
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					defM,
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					alPut(ldM, dnm, key),
					alPut(stM, key, alCons([]any{alSym("var"), dnm}, dty)),
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alTruthy(oneD) &&
			(alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			alEqual(dty, "b1") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
			x0 := xaAirVOpArg1(nth(0, as))
			k0 := xaAirVOpArg1(nth(1, as))
			xi := func() any { if (k0 == 0) { return alGet(defM, x0) }; return nil }()
			xop := func() any { if (xi == nil) { return "" }; return alStr(xaAirInstOp(xi)) }()
			xas := func() any { if (xi == nil) { return nil }; return xaAirInstArgs(xi) }()
			subOk := alAnd(
				alEqual(xop, "l.sub"),
				func() any {
					return alAnd(
						(xaAirInstAttrs(xi) == nil),
						func() any {
							return alAnd(
								(xaAirInstFacts(xi) == nil),
								func() any {
									return alAnd(
										(xaListLen(xas) == 2),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(0, xas)), alSym("var")),
												func() any {
													return alAnd(
														alEqual(alStr(xaAirVOpType(nth(0, xas), vt)), "i64"),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(1, xas)), alSym("imm-i")),
																func() any {
																	return xaAirS3FixnumP(xaAirVOpArg1(nth(1, xas)))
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
			x := func() any { if alTruthy(subOk) { return xaAirVOpArg1(nth(0, xas)) }; return x0 }()
			k := func() any { if alTruthy(subOk) { return xaAirVOpArg1(nth(1, xas)) }; return k0 }()
			isEq := alEqual(op, "l.eq")
			foldV := func() any {
				if ((alHas(eqM, x) && (alGet(eqM, x) == k)) ||
					(alTruthy(subOk) && alHas(eqM, x0) && (alGet(eqM, x0) == 0))) {
					if alTruthy(isEq) {
						return alSym("b1-t")
					} else {
						return alSym("b1-f")
					}
				} else if (alHas(eqM, x) ||
					alTruthy(xaAirR22MemI(alGet(neM, x), k)) ||
					(alTruthy(subOk) && (alHas(eqM, x0) || alTruthy(xaAirR22MemI(alGet(neM, x0), 0))))) {
					if alTruthy(isEq) {
						return alSym("b1-f")
					} else {
						return alSym("b1-t")
					}
				} else {
					return nil
				}
			}()
			if (!(foldV == nil)) {
				ni := xaAirMkInst(
					ds,
					"l.eq",
					func() any { if alEq(foldV, alSym("b1-t")) { return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}} }; return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}} }(),
					nil,
					xaAirInstSrc(ins),
					nil,
				)
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					alPut(defM, dnm, ni),
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					ldM,
					stM,
					subM,
					alCons(ni, acc),
					true,
				)
			} else if alTruthy(subOk) {
				ni := xaAirMkInst(ds, op, []any{nth(0, xas), nth(1, xas)}, nil, xaAirInstSrc(ins), nil)
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					alPut(defM, dnm, ni),
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					ldM,
					stM,
					subM,
					alCons(ni, acc),
					true,
				)
			} else {
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					defM,
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					ldM,
					stM,
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alTruthy(oneD) &&
			alEqual(op, "l.sar") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			xi := alGet(defM, xaAirVOpArg1(nth(0, as)))
			xop := func() any { if (xi == nil) { return "" }; return alStr(xaAirInstOp(xi)) }()
			xas := func() any { if (xi == nil) { return nil }; return xaAirInstArgs(xi) }()
			ni := func() any {
				if ((alEqual(xop, "l.sub") || alEqual(xop, "l.add")) &&
					(xaListLen(xas) == 2) &&
					alEq(xaAirVOpTag(nth(0, xas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, xas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, xas))))) {
					k2 := xaAirVOpArg1(nth(1, xas))
					shi := alGet(defM, xaAirVOpArg1(nth(0, xas)))
					if (((k2 & 7) == 0) &&
						(k2 >= -8192) &&
						(k2 <= 8192) &&
						(!(shi == nil)) &&
						alEqual(alStr(xaAirInstOp(shi)), "l.shl") &&
						(xaListLen(xaAirInstArgs(shi)) == 2) &&
						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(shi))), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(shi))), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(shi))), 3)) {
						wnm := xaAirVOpArg1(nth(0, xaAirInstArgs(shi)))
						dk := alShr(k2, 3)
						delta := func() any { if alEqual(xop, "l.sub") { return alWrap((0 - dk)) }; return dk }()
						if (alHas(s61M, wnm) && ((delta == 0) || ((delta < 0) && (delta >= -1024) && alHas(nnM, wnm)))) {
							return xaAirMkInst(
								ds,
								xop,
								[]any{[]any{alSym("var"), wnm}, []any{alSym("imm-i"), dk}},
								nil,
								xaAirInstSrc(ins),
								nil,
							)
						} else {
							return nil
						}
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			if (!(ni == nil)) {
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					alPut(defM, dnm, ni),
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					ldM,
					stM,
					subM,
					alCons(ni, acc),
					true,
				)
			} else {
				return xaAirR22FoldIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					defM,
					hrefM,
					s61M,
					eqM,
					neM,
					nnM,
					ldM,
					stM,
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alTruthy(xaAirR17spPureOpP(op)) || alEqual(op, "l.load") || alEqual(op, "l.loadx")) {
			return xaAirR22FoldIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				defM,
				hrefM,
				s61M,
				eqM,
				neM,
				nnM,
				ldM,
				stM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else {
			return xaAirR22FoldIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				defM,
				hrefM,
				s61M,
				eqM,
				neM,
				nnM,
				map[any]any{},
				map[any]any{},
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// RPO walk for R22-A across all blocks of a function.
// local
func xaAirR22Rpo(rpo any, blks []any, bi any, predsM any, idom any, vt any, defM any, hrefM any, irefM any, s61M any, nb int64, outM any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{xaAirR2ApplyEdits(blks, 0, nb, edits, nil), subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		es := xaAirR22EdgeSt(b, blks, bi, predsM, defM, vt, irefM, outM, idom)
		r := xaAirR22FoldIv(
			iv,
			0,
			alLen(iv),
			vt,
			defM,
			hrefM,
			s61M,
			nth(0, es),
			nth(1, es),
			nth(2, es),
			nth(3, es),
			nth(4, es),
			subM,
			nil,
			nil,
		)
		bchg := nth(5, r)
		edits1 := func() any {
			if alTruthy(bchg) {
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
		ost := []any{nth(0, es), nth(1, es), nth(2, es), nth(2, r), nth(3, r)}
		return xaAirR22Rpo(
			alTail(rpo),
			blks,
			bi,
			predsM,
			idom,
			vt,
			nth(1, r),
			hrefM,
			irefM,
			s61M,
			nb,
			alPut(outM, b, ost),
			nth(4, r),
			edits1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Extract `(len-is N)` when facts list `fs` carries both `(kind i32-vec)` and `(len-is N)` (`N > 0`), else -1.
// local
func xaAirR22FactsI32len(fs any, hasK any, n int64) int64 {
	if (fs == nil) {
		if (alTruthy(hasK) && (n > 0)) {
			return n
		} else {
			return -1
		}
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		alEqual(alStr(alHead(alTail(alHead(fs)))), "i32-vec")) {
		return xaAirR22FactsI32len(alTail(fs), true, n)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "len-is") &&
		pairp(alTail(alHead(fs))) &&
		alTruthy(xaAirS3FixnumP(alHead(alTail(alHead(fs))))) &&
		(alHead(alTail(alHead(fs))) > 0)) {
		return xaAirR22FactsI32len(alTail(fs), hasK, alHead(alTail(alHead(fs))))
	} else {
		return xaAirR22FactsI32len(alTail(fs), hasK, n)
	}
}

// Find `(kind i32-vec) (len-is N)` in parameter list `ps` for `base`, else -1.
// local
func xaAirR22ParamI32len(ps any, base string) int64 {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), base) {
		return xaAirR22FactsI32len(xaAirVParamFacts(alHead(ps)), nil, -1)
	} else {
		return xaAirR22ParamI32len(alTail(ps), base)
	}
}

// Proven `i32-vec` length of `base` dominating block `b1`, or -1.
// local
func xaAirR22I32vLen(fn any, blks []any, base string, b1 int64, vt any, defM any, idom any, nb int64) int64 {
	pl := xaAirR22ParamI32len(xaAirFnParams(fn), base)
	if (pl > 0) {
		return pl
	} else {
		ve := alGet(vt, base)
		db := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
		if ((!numberp(db)) || (db < 0) || (!((db == b1) || alTruthy(xaAirR1DomP(db, b1, idom, nb))))) {
			return -1
		} else {
			bpl := xaAirR22ParamI32len(xaAirBlkParams(alVecRef(blks, db)), base)
			if (bpl > 0) {
				return bpl
			} else {
				ins := alGet(defM, base)
				if (ins == nil) {
					return -1
				} else {
					return xaAirR22FactsI32len(xaAirInstFacts(ins), nil, -1)
				}
			}
		}
	}
}

// True when instruction `ins` in `B2` is safe to speculate into `B1` (pure non-trapping ALU/cast or proven-in-bounds `i32-vec` load).
// local
func xaAirR22ZaInstOkP(ins any, fn any, blks []any, b1 int64, vt any, defM any, idom any, nb int64, rm any) bool {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	if ((!(xaAirInstAttrs(ins) == nil)) || (!(xaAirInstFacts(ins) == nil))) {
		return nil
	} else if (alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne")) {
		return true
	} else if (alEqual(op, "l.load") &&
		(xaListLen(as) == 3) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
		disp := xaAirVOpArg1(nth(2, as))
		blen := xaAirR22I32vLen(fn, blks, xaAirVOpArg1(nth(1, as)), b1, vt, defM, idom, nb)
		return ((blen > 0) &&
			(blen <= 268435455) &&
			(disp >= 11) &&
			((alWrap((disp - 11)) & 3) == 0) &&
			(alShr(alWrap((disp - 11)), 2) < blen))
	} else if (alEqual(op, "l.loadx") &&
		(xaListLen(as) == 5) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
		alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as))))) {
		disp := xaAirVOpArg1(nth(4, as))
		blen := xaAirR22I32vLen(fn, blks, xaAirVOpArg1(nth(1, as)), b1, vt, defM, idom, nb)
		irg := alGet(rm, xaAirVOpArg1(nth(2, as)))
		return ((blen > 0) &&
			(blen <= 268435455) &&
			(disp >= 11) &&
			((alWrap((disp - 11)) & 3) == 0) &&
			pairp(irg) &&
			(alHead(irg) >= 0) &&
			(alTail(irg) <= 268435455) &&
			(alWrap((alShr(alWrap((disp - 11)), 2) + alTail(irg))) < blen))
	} else {
		return nil
	}
}

// Check all instructions `i..lim-1` in `iv` are safe to speculate into `b1`.
// local
func xaAirR22ZaIvOkP(iv []any, i int64, lim int64, fn any, blks []any, b1 int64, vt any, defM any, idom any, nb int64, rm any) bool {
	if (i >= lim) {
		return true
	} else if (!(alTruthy(xaAirR22ZaInstOkP(alVecRef(iv, i), fn, blks, b1, vt, defM, idom, nb, rm)))) {
		return nil
	} else {
		return xaAirR22ZaIvOkP(iv, alWrap((i + 1)), lim, fn, blks, b1, vt, defM, idom, nb, rm)
	}
}

// Extract `v` when `ins` is plain `(= (cnm b1) (l.eq v (i 0)))` with `v` an `i64` var, else `""`.
// local
func xaAirR22ZaEq0Var(ins any, cnm string, vt any) string {
	ds := xaAirInstDsts(ins)
	as := xaAirInstArgs(ins)
	if ((xaAirInstAttrs(ins) == nil) &&
		(xaAirInstFacts(ins) == nil) &&
		alEqual(alStr(xaAirInstOp(ins)), "l.eq") &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(xaAirVDstName(alHead(ds)), cnm) &&
		alEqual(alStr(xaAirVDstType(alHead(ds))), "b1") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(nth(1, as)), 0)) {
		return xaAirVOpArg1(nth(0, as))
	} else {
		return ""
	}
}

// Collect elements `i..lim-1` of `iv` onto `acc`, replacing `(l.sext (type i64) x_i32)` with `(l.zext (type i64) x_i32)`
// in-place when its dest equals `ztarget` (and `ztarget` has single use, so x86-64 fuses directly into `op 42`/`135`!).
// local
func xaAirR22ZaTakeZ(iv []any, i int64, lim int64, ztarget string, vt any, acc any) any {
	if (i >= lim) {
		return acc
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		ni := func() any {
			if ((!(alEqual(ztarget, ""))) &&
				(xaAirInstAttrs(ins) == nil) &&
				(xaAirInstFacts(ins) == nil) &&
				alEqual(alStr(xaAirInstOp(ins)), "l.sext") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				alEqual(xaAirVDstName(alHead(ds)), ztarget) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
				return xaAirMkInst(ds, "l.zext", as, nil, xaAirInstSrc(ins), nil)
			} else {
				return ins
			}
		}()
		return xaAirR22ZaTakeZ(iv, alWrap((i + 1)), lim, ztarget, vt, alCons(ni, acc))
	}
}

// True when `b1` is itself a non-entry continuation of a short-circuit chain targeting `f-op`
// (sole pred `p0` ends in `(br _ (blk b1) f-op)`), preserving the primary fast filter on `p0`.
// local
func xaAirR22ZaChainedP(b1 int64, blks []any, predsM any, fOp any) bool {
	ps1 := alGet(predsM, b1)
	if (!(pairp(ps1) && (alTail(ps1) == nil))) {
		return nil
	} else {
		p0 := alHead(ps1)
		tm0 := xaAirBlkTerm(alVecRef(blks, p0))
		tas0 := func() any { if (tm0 == nil) { return nil }; return xaAirTermArgs(tm0) }()
		return ((!(tm0 == nil)) &&
			alEqual(alStr(xaAirTermOp(tm0)), "br") &&
			(xaListLen(tas0) == 3) &&
			alEqual(nth(2, tas0), fOp))
	}
}

// RPO pass collapsing `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` across sole-pred pure/in-bounds `B1 -> B2`
// when `B1` is already a chained arm (`A && B && C` -> `A && ((B | C) == 0)`), rewriting single-use `l.sext(i32)`
// in-place to zero-extending `l.zext(i32)` so x86-64 emits 1-cycle zero-STLF `op 42`/`op 135`.
// local
func xaAirR22ZaRpo(rpo any, fn any, blks []any, bi any, predsM any, idom any, vt any, defM any, ucM any, irefM any, nb int64, rmEntry any, outRmM any, edits any, merged any, fid int64, chg any) any {
	if (rpo == nil) {
		return alCons(func() any { if alTruthy(chg) { return xaAirR2ApplyEdits(blks, 0, nb, edits, nil) }; return blks }(), chg)
	} else {
		b1 := alHead(rpo)
		blk1 := alVecRef(blks, b1)
		iv1 := xaAirBlkInsts(blk1)
		n1 := alLen(iv1)
		rmIn := func() any { if (b1 == 0) { return rmEntry }; return xaAirR20RfEdgeRm(b1, blks, bi, predsM, defM, vt, outRmM, idom) }()
		rm0 := xaAirR18rfSeedParams(xaAirBlkParams(blk1), rmIn)
		tm1 := xaAirBlkTerm(blk1)
		tas1 := func() any { if (tm1 == nil) { return nil }; return xaAirTermArgs(tm1) }()
		ok1 := alAnd(
			(!(alHas(merged, b1))),
			func() any {
				return alAnd(
					(n1 >= 1),
					func() any {
						return alAnd(
							(!(tm1 == nil)),
							func() any {
								return alAnd(
									alEqual(alStr(xaAirTermOp(tm1)), "br"),
									func() any {
										return alAnd(
											(xaListLen(tas1) == 3),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(nth(0, tas1)), alSym("var")),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(nth(1, tas1)), alSym("blk-ref")),
															func() any {
																return alAnd(
																	(xaAirVOpArg2(nth(1, tas1)) == nil),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(nth(2, tas1)), alSym("blk-ref")),
																			func() any {
																				return xaAirR22ZaChainedP(b1, blks, predsM, nth(2, tas1))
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
		c1nm := func() any { if alTruthy(ok1) { return xaAirVOpArg1(nth(0, tas1)) }; return "" }()
		v1nm := func() any { if (alTruthy(ok1) && alEqual(alGet(ucM, c1nm), 1)) { return xaAirR22ZaEq0Var(alVecRef(iv1, alWrap((n1 - 1))), c1nm, vt) }; return "" }()
		b2 := func() any { if (!(alEqual(v1nm, ""))) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas1)))) }; return nil }()
		ps2 := func() any { if (b2 == nil) { return nil }; return alGet(predsM, b2) }()
		blk2 := func() any {
			if ((!(b2 == nil)) &&
				(!(b2 == b1)) &&
				(!(alHas(merged, b2))) &&
				pairp(ps2) &&
				(alTail(ps2) == nil) &&
				(alHead(ps2) == b1)) {
				return alVecRef(blks, b2)
			} else {
				return nil
			}
		}()
		b2nm := func() any { if (blk2 == nil) { return "" }; return alStr(xaAirBlkName(blk2)) }()
		iv2 := func() any { if (blk2 == nil) { return nil }; return xaAirBlkInsts(blk2) }()
		n2 := func() any { if (iv2 == nil) { return 0 }; return alLen(iv2) }()
		tm2 := func() any { if (blk2 == nil) { return nil }; return xaAirBlkTerm(blk2) }()
		tas2 := func() any { if (tm2 == nil) { return nil }; return xaAirTermArgs(tm2) }()
		ok2 := ((!(blk2 == nil)) &&
			(xaAirBlkParams(blk2) == nil) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk2), "handler")))) &&
			(!(alHas(irefM, b2nm))) &&
			(n2 >= 1) &&
			(n2 <= 4) &&
			(!(tm2 == nil)) &&
			alEqual(alStr(xaAirTermOp(tm2)), "br") &&
			(xaListLen(tas2) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas2)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas2)), alSym("blk-ref")) &&
			alEqual(nth(2, tas2), nth(2, tas1)) &&
			(!(alEqual(alStr(xaAirVOpArg1(nth(1, tas2))), b2nm))))
		c2nm := func() any { if alTruthy(ok2) { return xaAirVOpArg1(nth(0, tas2)) }; return "" }()
		v2nm := func() any { if (alTruthy(ok2) && alEqual(alGet(ucM, c2nm), 1)) { return xaAirR22ZaEq0Var(alVecRef(iv2, alWrap((n2 - 1))), c2nm, vt) }; return "" }()
		fire := alAnd(
			(!(alEqual(v2nm, ""))),
			func() any {
				return xaAirR22ZaIvOkP(iv2, 0, alWrap((n2 - 1)), fn, blks, b1, vt, defM, idom, nb, rm0)
			},
		)
		if (!alTruthy(fire)) {
			return xaAirR22ZaRpo(
				alTail(rpo),
				fn,
				blks,
				bi,
				predsM,
				idom,
				vt,
				defM,
				ucM,
				irefM,
				nb,
				rmEntry,
				alPut(outRmM, b1, rm0),
				edits,
				merged,
				fid,
				chg,
			)
		} else {
			src2 := xaAirInstSrc(alVecRef(iv2, alWrap((n2 - 1))))
			z1 := func() any { if alEqual(alGet(ucM, v1nm), 1) { return v1nm }; return "" }()
			z2 := func() any { if alEqual(alGet(ucM, v2nm), 1) { return v2nm }; return "" }()
			p1 := xaAirR22ZaTakeZ(iv1, 0, alWrap((n1 - 1)), z1, vt, nil)
			p2 := xaAirR22ZaTakeZ(iv2, 0, alWrap((n2 - 1)), z2, vt, p1)
			fr := xaAirOptFreshVar("_r22zo_", fid, vt)
			ornm := alHead(fr)
			fid1 := alTail(fr)
			iOr := xaAirMkInst(
				[]any{[]any{ornm, "i64"}},
				"l.or",
				[]any{[]any{alSym("var"), v1nm}, []any{alSym("var"), v2nm}},
				nil,
				src2,
				nil,
			)
			iEq := xaAirMkInst(
				[]any{[]any{c2nm, "b1"}},
				"l.eq",
				[]any{[]any{alSym("var"), ornm}, []any{alSym("imm-i"), 0}},
				nil,
				src2,
				nil,
			)
			niv1 := xaAirListToVec(reverse(alCons(iEq, alCons(iOr, p2))))
			nb1 := xaAirMkBlk(b1, xaAirBlkName(blk1), xaAirBlkParams(blk1), niv1, tm2, xaAirBlkAttrs(blk1))
			return xaAirR22ZaRpo(
				alTail(rpo),
				fn,
				blks,
				bi,
				predsM,
				idom,
				vt,
				defM,
				ucM,
				irefM,
				nb,
				rmEntry,
				alPut(outRmM, b1, rm0),
				alPut(edits, b1, nb1),
				alPut(alPut(merged, b1, true), b2, true),
				fid1,
				true,
			)
		}
	}
}

// General-purpose AIR-L branchless zero-and pass: collapses `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` when
// `B2` contains only pure ALU/cast or proven-in-bounds `i32-vec` loads (up to `rem` rounds).
// local
func xaAirR22ZaRounds(fn any, rem int64) any {
	if ((rem <= 0) || (!alTruthy(xaAirOptLoopEnabledP(fn)))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		vt := xaAirFnValtbl(fn)
		bi := xaAirFnBlkidx(fn)
		pri := xaAirOptBlksPri(blks, bi)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if (!(xaListLen(rpo) == nb)) {
			return fn
		} else {
			defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
			ucM := xaAirOptCountUsesBlks(blks, 0, nb, map[any]any{})
			irefM := xaAirR22IrefBlks(blks, 0, nb, map[any]any{})
			rm0 := xaAirR18rfSeedParams(xaAirFnParams(fn), map[any]any{})
			r := xaAirR22ZaRpo(
				rpo,
				fn,
				blks,
				bi,
				predsM,
				idom,
				vt,
				defM,
				ucM,
				irefM,
				nb,
				rm0,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				0,
				nil,
			)
			if (!alTruthy(alTail(r))) {
				return fn
			} else {
				return xaAirR22ZaRounds(
					xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r)))),
					alWrap((rem - 1)),
				)
			}
		}
	}
}

// General-purpose AIR-L R22 pass: dominated `l.eq`/`l.ne` folding, `(l.sub x C) == 0 -> x == C`,
// 61-bit all-`sar-3` loop-param unbox, alias-free self-store DSE / forwarding, and branchless zero-and collapse.
func xaAirOptR22Fn(fn any) any {
	f1 := func() any {
		if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
			return fn
		} else {
			blks := xaAirFnBlocks(fn)
			nb := alLen(blks)
			vt := xaAirFnValtbl(fn)
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
				hrefM := xaAirR18HrefBlks(blks, 0, nb, map[any]any{})
				irefM := xaAirR22IrefBlks(blks, 0, nb, map[any]any{})
				s610 := xaAirR22S61Blks(blks, 0, nb, vt, xaAirR22SeedS61Ps(xaAirFnParams(fn), map[any]any{}))
				s61M := xaAirR22S61Params(blks, 0, nb, irefM, s610)
				r := xaAirR22Rpo(
					rpo,
					blks,
					bi,
					predsM,
					idom,
					vt,
					defM,
					hrefM,
					irefM,
					s61M,
					nb,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nil,
				)
				if (!(alTruthy(nth(2, r)))) {
					return fn
				} else {
					b1 := func() any { if (alLen(nth(1, r)) == 0) { return nth(0, r) }; return xaAirOptApplySubstBlks(nth(0, r), 0, nb, nth(1, r), nil) }()
					nf := xaAirOptRebuildFn(fn, b1)
					return xaAirOptLCfgDce(xaAirOptLFnCore(nf))
				}
			}
		}
	}()
	return xaAirR22ZaRounds(f1, 2)
}

