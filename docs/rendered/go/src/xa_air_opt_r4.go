// [Alien pure view (go) | 222 fns, 0 structs | 0 effectful]
// effects: pmap=3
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

// local
func xaAirR4NoRegP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		if (alTruthy(xaAirVHasAttrP(at, "handler")) || (!(alTruthy(xaAirR2rlNoRegP(iv, 0, alLen(iv)))))) {
			return nil
		} else {
			return xaAirR4NoRegP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// local
func xaAirR4CollectVarsWl(ops any, wl any, acc any) any {
	if (ops == nil) {
		if (wl == nil) {
			return acc
		} else {
			return xaAirR4CollectVarsWl(alHead(wl), alTail(wl), acc)
		}
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			return xaAirR4CollectVarsWl(alTail(ops), wl, alPut(acc, xaAirVOpArg1(a), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR4CollectVarsWl(xaAirVOpArg2(a), alCons(alTail(ops), wl), acc)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR4CollectVarsWl([]any{nth(2, a)}, alCons(alTail(ops), wl), acc)
		} else {
			return xaAirR4CollectVarsWl(alTail(ops), wl, acc)
		}
	}
}

// local
func xaAirR4CollectVarsOps(ops any, acc any) any {
	return xaAirR4CollectVarsWl(ops, nil, acc)
}

// local
func xaAirR4InstVars(ins any, acc any) any {
	return xaAirR4CollectVarsOps(xaAirInstArgs(ins), acc)
}

// local
func xaAirR4OneDst(ins any) any {
	ds := xaAirInstDsts(ins)
	if (pairp(ds) && (alTail(ds) == nil)) {
		return xaAirVDstName(alHead(ds))
	} else {
		return nil
	}
}

// Return `(cons has-i32vec len-or--1)` from parameter `p`'s facts (fail-closed if no `(kind i32-vec)`).
// local
func xaAirR4ParamI32vecInfo(ps any, vnm any) any {
	if (ps == nil) {
		return alCons(nil, -1)
	} else if alEqual(xaAirVParamName(alHead(ps)), vnm) {
		if (xaListLen(alHead(ps)) < 3) {
			return alCons(nil, -1)
		} else {
			return xaAirR4PvecFacts(nth(2, alHead(ps)), nil, -1)
		}
	} else {
		return xaAirR4ParamI32vecInfo(alTail(ps), vnm)
	}
}

// local
func xaAirR4PvecFacts(fs any, isIv any, lv int64) any {
	if (fs == nil) {
		return alCons(isIv, lv)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		(xaListLen(alHead(fs)) == 2) &&
		alEqual(alStr(nth(1, alHead(fs))), "i32-vec")) {
		return xaAirR4PvecFacts(alTail(fs), true, lv)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "len-is") &&
		(xaListLen(alHead(fs)) == 2) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		(nth(1, alHead(fs)) >= 0) &&
		(nth(1, alHead(fs)) <= 1048576)) {
		return xaAirR4PvecFacts(alTail(fs), isIv, nth(1, alHead(fs)))
	} else {
		return xaAirR4PvecFacts(alTail(fs), isIv, lv)
	}
}

// True when `base` is an entry parameter with `((len-is L) (kind i32-vec))` and `[off, off+4)` lies strictly in bounds.
// local
func xaAirR4I32vecInboundsP(fn any, base any, off int64) any {
	inf := xaAirR4ParamI32vecInfo(xaAirFnParams(fn), base)
	return alAnd(
		alHead(inf),
		func() any {
			return ((alTail(inf) > 0) &&
				(off >= 11) &&
				(off <= 1048576) &&
				(alWrap((off + 4)) <= alWrap((11 + alWrap((4 * alTail(inf)))))))
		},
	)
}

// True when `ins` is a provably non-trapping, non-volatile `(l.load (type i32) base (i off))` on an in-bounds `i32-vec` param.
// local
func xaAirR4sb0SafeLoadP(fn any, ins any) any {
	as := xaAirInstArgs(ins)
	return alAnd(
		alEqual(alStr(xaAirInstOp(ins)), "l.load"),
		func() any {
			return alAnd(
				(xaAirInstAttrs(ins) == nil),
				func() any {
					return alAnd(
						(xaAirInstFacts(ins) == nil),
						func() any {
							return alAnd(
								(xaListLen(as) == 3),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")),
										func() any {
											return alAnd(
												alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32"),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(1, as)), alSym("var")),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")),
																func() any {
																	return alAnd(
																		xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))),
																		func() any {
																			return xaAirR4I32vecInboundsP(fn, xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)))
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

// local
func xaAirR4sb0PureOpP(op string) any {
	return (alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge"))
}

// local
func xaAirR4sb0NontrapAluP(op string) any {
	return (alEqual(op, "l.sar") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc"))
}

// local
func xaAirR4sb0SplitInsts(fn any, iv []any, i int64, n int64, keepVars any, keepAcc any, sinkAcc any) any {
	if (i >= n) {
		return []any{true, reverse(keepAcc), reverse(sinkAcc)}
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		op := alStr(xaAirInstOp(ins))
		if alTruthy(xaAirR4sdStoreP(ins)) {
			return []any{nil, nil, nil}
		} else if ((!(d == nil)) && alHas(keepVars, d)) {
			return xaAirR4sb0SplitInsts(fn, iv, alWrap((i + 1)), n, keepVars, alCons(ins, keepAcc), sinkAcc)
		} else if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(alTruthy(xaAirR4sb0PureOpP(op)) || alTruthy(xaAirR4sb0SafeLoadP(fn, ins)))) {
			return xaAirR4sb0SplitInsts(fn, iv, alWrap((i + 1)), n, keepVars, keepAcc, alCons(ins, sinkAcc))
		} else {
			return []any{nil, nil, nil}
		}
	}
}

// Backward closure of `need` inside `iv[0 .. n - 1]`.
// local
func xaAirR4sb0KeepSet(iv []any, i int64, need any) any {
	if (i < 0) {
		return need
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) && alHas(need, d)) {
			return xaAirR4sb0KeepSet(iv, alWrap((i - 1)), xaAirR4InstVars(ins, need))
		} else {
			return xaAirR4sb0KeepSet(iv, alWrap((i - 1)), need)
		}
	}
}

// local
func xaAirR4sb0HasB1P(is any) any {
	if (is == nil) {
		return nil
	} else if alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(alHead(is))))), "b1") {
		return true
	} else {
		return xaAirR4sb0HasB1P(alTail(is))
	}
}

// Append only across strictly non-trapping ALU/cast instructions that do not reference `dset` (preserves trap order!).
// local
func xaAirR4sb0CanAppendP(iv []any, i int64, n int64, dset any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		if ((!alTruthy(xaAirR4sb0NontrapAluP(alStr(xaAirInstOp(ins))))) ||
			alTruthy(xaAirR4jtOverlapP(mapKeys(dset), xaAirR4InstVars(ins, map[any]any{})))) {
			return nil
		} else {
			return xaAirR4sb0CanAppendP(iv, alWrap((i + 1)), n, dset)
		}
	}
}

// local
func xaAirR4sb0DstsMap(is any, m any) any {
	if (is == nil) {
		return m
	} else {
		d := xaAirR4OneDst(alHead(is))
		return xaAirR4sb0DstsMap(
			alTail(is),
			func() any { if (d == nil) { return m }; return alPut(m, d, true) }(),
		)
	}
}

// local
func xaAirR4sb0CloneInsts(is any, dren any, vren any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else {
		ins := alHead(is)
		d := xaAirR4OneDst(ins)
		dty := xaAirVDstType(alHead(xaAirInstDsts(ins)))
		nd := alGet(dren, d)
		nargs := xaAirOptSubstOps(xaAirInstArgs(ins), vren, nil)
		return xaAirR4sb0CloneInsts(
			alTail(is),
			dren,
			vren,
			alCons(xaAirMkInst(
				[]any{[]any{nd, dty}},
				xaAirInstOp(ins),
				nargs,
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// local
func xaAirR4sb0MkVren(ks any, sfx any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirR4sb0MkVren(
			alTail(ks),
			sfx,
			alPut(m, alHead(ks), []any{alSym("var"), alCat(alHead(ks), sfx)}),
		)
	}
}

// local
func xaAirR4sb0MkDren(ks any, sfx any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirR4sb0MkDren(alTail(ks), sfx, alPut(m, alHead(ks), alCat(alHead(ks), sfx)))
	}
}

// local
func xaAirR4sb0Reach(wl any, blocks []any, bi any, seen any) any {
	if (wl == nil) {
		return seen
	} else {
		b := alHead(wl)
		if alHas(seen, b) {
			return xaAirR4sb0Reach(alTail(wl), blocks, bi, seen)
		} else {
			tm := xaAirBlkTerm(alVecRef(blocks, b))
			tgs := func() any { if (tm == nil) { return nil }; return xaAirR2eqTargs(xaAirTermArgs(tm), bi, nil) }()
			return xaAirR4sb0Reach(xaRevPrepend(tgs, alTail(wl)), blocks, bi, alPut(seen, b, true))
		}
	}
}

// local
func xaAirR4sb0DisjP(ks any, m any) any {
	if (ks == nil) {
		return true
	} else if alHas(m, alHead(ks)) {
		return nil
	} else {
		return xaAirR4sb0DisjP(alTail(ks), m)
	}
}

// local
func xaAirR4sb0SubSubset(blocks []any, b int64, nb int64, tset any, subM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else if (!(alHas(tset, b))) {
		return xaAirR4sb0SubSubset(blocks, alWrap((b + 1)), nb, tset, subM, alCons(alVecRef(blocks, b), acc))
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
		return xaAirR4sb0SubSubset(
			blocks,
			alWrap((b + 1)),
			nb,
			tset,
			subM,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc),
		)
	}
}

func xaAirOptR4SinkB0CmpFn(fn any) any {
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
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				b0 := alVecRef(blks, 0)
				iv0 := xaAirBlkInsts(b0)
				n0 := alLen(iv0)
				tm0 := xaAirBlkTerm(b0)
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				if ((n0 < 4) ||
					(n0 > 8) ||
					(tm0 == nil) ||
					(!(alEqual(alStr(xaAirTermOp(tm0)), "br"))) ||
					(!(xaAirTermAttrs(tm0) == nil)) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b0), "loop-header"))) {
					return fn
				} else {
					tas := xaAirTermArgs(tm0)
					if (!((xaListLen(tas) >= 3) &&
						alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
						(xaAirVOpArg2(nth(1, tas)) == nil) &&
						alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
						(xaAirVOpArg2(nth(2, tas)) == nil))) {
						return fn
					} else {
						tid := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
						fid := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
						keepVs := xaAirR4sb0KeepSet(iv0, alWrap((n0 - 1)), alPut(map[any]any{}, xaAirVOpArg1(nth(0, tas)), true))
						sp := xaAirR4sb0SplitInsts(fn, iv0, 0, n0, keepVs, nil, nil)
						sinkIs := nth(2, sp)
						if ((!(alTruthy(nth(0, sp)))) ||
							(sinkIs == nil) ||
							(!alTruthy(xaAirR4sb0HasB1P(sinkIs))) ||
							(tid == nil) ||
							(fid == nil) ||
							(tid == fid) ||
							(!(xaListLen(alGet(predsM, tid)) == 1)) ||
							(!(xaListLen(alGet(predsM, fid)) == 1)) ||
							pairp(xaAirBlkParams(alVecRef(blks, tid))) ||
							pairp(xaAirBlkParams(alVecRef(blks, fid))) ||
							alHas(it, alStr(xaAirBlkName(alVecRef(blks, tid)))) ||
							alHas(it, alStr(xaAirBlkName(alVecRef(blks, fid))))) {
							return fn
						} else {
							tset := xaAirR4sb0Reach([]any{tid}, blks, bi, map[any]any{})
							fset := xaAirR4sb0Reach([]any{fid}, blks, bi, map[any]any{})
							dset := xaAirR4sb0DstsMap(sinkIs, map[any]any{})
							if (alHas(tset, 0) ||
								alHas(fset, 0) ||
								(!(alTruthy(xaAirR4sb0DisjP(mapKeys(tset), fset)))) ||
								(!(alTruthy(xaAirR2uFactsCleanP(fn, blks, dset))))) {
								return fn
							} else {
								dks := mapKeys(dset)
								sfx := xaAirR2PickSfx("_r4sk", dks, nil, vt, bi, 0)
								vren := xaAirR4sb0MkVren(dks, sfx, map[any]any{})
								dren := xaAirR4sb0MkDren(dks, sfx, map[any]any{})
								clSink := xaAirR4sb0CloneInsts(sinkIs, dren, vren, nil)
								nb0 := xaAirMkBlk(
									0,
									xaAirBlkName(b0),
									xaAirBlkParams(b0),
									xaAirListToVec(nth(1, sp)),
									tm0,
									xaAirBlkAttrs(b0),
								)
								tblk := alVecRef(blks, tid)
								tiv := xaAirBlkInsts(tblk)
								ntblk := xaAirMkBlk(
									tid,
									xaAirBlkName(tblk),
									nil,
									xaAirListToVec(xaAppendFast(clSink, reverse(xaAirOptGvnPrefix(tiv, 0, alLen(tiv), nil)))),
									xaAirBlkTerm(tblk),
									xaAirBlkAttrs(tblk),
								)
								fblk := alVecRef(blks, fid)
								fiv := xaAirBlkInsts(fblk)
								fivL := reverse(xaAirOptGvnPrefix(fiv, 0, alLen(fiv), nil))
								appF := xaAirR4sb0CanAppendP(fiv, 0, alLen(fiv), dset)
								nfblk := xaAirMkBlk(
									fid,
									xaAirBlkName(fblk),
									nil,
									xaAirListToVec(func() any { if alTruthy(appF) { return xaAppendFast(fivL, sinkIs) }; return xaAppendFast(sinkIs, fivL) }()),
									xaAirBlkTerm(fblk),
									xaAirBlkAttrs(fblk),
								)
								b1 := xaAirR2ApplyEdits(
									blks,
									0,
									nb,
									alPut(alPut(alPut(map[any]any{}, 0, nb0), tid, ntblk), fid, nfblk),
									nil,
								)
								b2 := xaAirR4sb0SubSubset(b1, 0, nb, tset, vren, nil)
								return xaAirOptRebuildFn(fn, b2)
							}
						}
					}
				}
			}
		}
	}
}

// local
func xaAirR4d2DropNth(xs any, k int64, i int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (i == k) {
		return xaAirR4d2DropNth(alTail(xs), k, alWrap((i + 1)), acc)
	} else {
		return xaAirR4d2DropNth(alTail(xs), k, alWrap((i + 1)), alCons(alHead(xs), acc))
	}
}

// local
func xaAirR4d2FindSubK(iv []any, i int64, n int64, l0Nm any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.sub") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), l0Nm) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) > 0)) {
			return alCons(d, xaAirVOpArg1(nth(1, as)))
		} else {
			return xaAirR4d2FindSubK(iv, alWrap((i + 1)), n, l0Nm)
		}
	}
}

// Find single backedge block jumping to `hnm` passing `(l.fix.word (l.sub l0-nm step))` at `pidx`.
// local
func xaAirR4d2FindBackedge(blocks []any, b int64, nb int64, hnm any, pidx int64, l0Nm any, step int64, found any) any {
	if (b >= nb) {
		return found
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "jump")) {
			bref := alHead(xaAirTermArgs(tm))
			if (!(alEqual(alStr(xaAirVOpArg1(bref)), hnm))) {
				return xaAirR4d2FindBackedge(blocks, alWrap((b + 1)), nb, hnm, pidx, l0Nm, step, found)
			} else if (!(found == nil)) {
				return alSym("multi")
			} else {
				bargs := xaAirVOpArg2(bref)
				iv := xaAirBlkInsts(blk)
				ak := func() any { if (pidx < xaListLen(bargs)) { return nth(pidx, bargs) }; return nil }()
				ok := alAnd(
					(!(ak == nil)),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(ak), alSym("var")),
							func() any {
								return xaAirR4d2IsFixSubP(iv, xaAirVOpArg1(ak), l0Nm, step)
							},
						)
					},
				)
				if alTruthy(ok) {
					return xaAirR4d2FindBackedge(blocks, alWrap((b + 1)), nb, hnm, pidx, l0Nm, step, alCons(b, bargs))
				} else {
					return alSym("multi")
				}
			}
		} else {
			return xaAirR4d2FindBackedge(blocks, alWrap((b + 1)), nb, hnm, pidx, l0Nm, step, found)
		}
	}
}

// local
func xaAirR4d2IsFixSubP(iv []any, vnm any, l0Nm any, step int64) any {
	defM := xaAirR4d2IvDefs(iv, 0, alLen(iv), map[any]any{})
	fi := alGet(defM, vnm)
	if ((!(fi == nil)) &&
		alEqual(alStr(xaAirInstOp(fi)), "l.fix.word") &&
		(xaListLen(xaAirInstArgs(fi)) == 1) &&
		alEq(xaAirVOpTag(alHead(xaAirInstArgs(fi))), alSym("var"))) {
		si := alGet(defM, xaAirVOpArg1(alHead(xaAirInstArgs(fi))))
		return ((!(si == nil)) &&
			alEqual(alStr(xaAirInstOp(si)), "l.sub") &&
			(xaListLen(xaAirInstArgs(si)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(si))), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(si))), l0Nm) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(si))), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(si))), step))
	} else {
		return nil
	}
}

// local
func xaAirR4d2IvDefs(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		return xaAirR4d2IvDefs(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if (d == nil) { return m }; return alPut(m, d, ins) }(),
		)
	}
}

// Verify `jargs` matches `dsts` in exact 1-to-1 order (`(var d0) ... (var d_{k-1})`).
// local
func xaAirR4d2ArgsMatchDsts(dsts any, jargs any) any {
	if ((dsts == nil) && (jargs == nil)) {
		return true
	} else if ((dsts == nil) || (jargs == nil)) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(jargs)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(jargs)), xaAirVDstName(alHead(dsts)))) {
		return xaAirR4d2ArgsMatchDsts(alTail(dsts), alTail(jargs))
	} else {
		return nil
	}
}

// Verify none of `dsts` escape `sid` (only used inside `sid`'s `(jump cont d0 ...)` so cloning `cins` keeps SSA dominance).
// local
func xaAirR4d2DstsLocalP(dsts any, blocks []any, nb int64, sid int64) any {
	if (dsts == nil) {
		return true
	} else if alTruthy(xaAirR4jpUsesOutsideP(blocks, 0, nb, sid, map[any]any{}, xaAirVDstName(alHead(dsts)))) {
		return nil
	} else {
		return xaAirR4d2DstsLocalP(alTail(dsts), blocks, nb, sid)
	}
}

// Strictly validate `rec_blk` -> `(br (l.eq lsub K) peeled slow)` where `slow` has sole pred `rec_blk`, 0 params,
// 1 inst `cins = (call fname ... (l.fix.word lsub) ...)` and `(jump cont d0 ... d_{nrets-1})` with all `d_i` local to `slow`.
// local
func xaAirR4d2MatchSlow(rblk any, recId int64, blocks []any, nb int64, bi any, predsM any, fname any, np int64, nrets int64, pidx int64, lsubNm any, kval int64) any {
	riv := xaAirBlkInsts(rblk)
	rtm := xaAirBlkTerm(rblk)
	rdefs := xaAirR4d2IvDefs(riv, 0, alLen(riv), map[any]any{})
	if ((rtm == nil) || (!(alEqual(alStr(xaAirTermOp(rtm)), "br"))) || (!(xaAirTermAttrs(rtm) == nil))) {
		return nil
	} else {
		tas := xaAirTermArgs(rtm)
		ci := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) { return alGet(rdefs, xaAirVOpArg1(nth(0, tas))) }; return nil }()
		cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.eq")) { return xaAirInstArgs(ci) }; return nil }()
		cOk := ((xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, cas)), lsubNm) &&
			alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, cas)), kval) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil))
		sid := func() any { if alTruthy(cOk) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		if ((sid == nil) || (!(alEqual(alGet(predsM, sid), []any{recId})))) {
			return nil
		} else {
			sblk := alVecRef(blocks, sid)
			siv := xaAirBlkInsts(sblk)
			stm := xaAirBlkTerm(sblk)
			if (pairp(xaAirBlkParams(sblk)) ||
				(!(alLen(siv) == 1)) ||
				(stm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(stm)), "jump"))) ||
				(!(xaAirTermAttrs(stm) == nil))) {
				return nil
			} else {
				cins := alVecRef(siv, 0)
				as := xaAirInstArgs(cins)
				jref := alHead(xaAirTermArgs(stm))
				cargs := func() any { if pairp(as) { return alTail(as) }; return nil }()
				ak := func() any { if (pidx < xaListLen(cargs)) { return nth(pidx, cargs) }; return nil }()
				fwi := func() any { if ((!(ak == nil)) && alEq(xaAirVOpTag(ak), alSym("var"))) { return alGet(rdefs, xaAirVOpArg1(ak)) }; return nil }()
				akOk := ((!(fwi == nil)) &&
					alEqual(alStr(xaAirInstOp(fwi)), "l.fix.word") &&
					(xaListLen(xaAirInstArgs(fwi)) == 1) &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(fwi))), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(fwi))), lsubNm))
				if (alTruthy(akOk) &&
					alEqual(alStr(xaAirInstOp(cins)), "call") &&
					(xaListLen(xaAirInstDsts(cins)) == nrets) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
					alEqual(alStr(xaAirVOpArg1(alHead(as))), fname) &&
					(xaListLen(cargs) == np) &&
					(xaAirInstFacts(cins) == nil) &&
					alTruthy(xaAirR4d2ArgsMatchDsts(xaAirInstDsts(cins), xaAirVOpArg2(jref))) &&
					alTruthy(xaAirR4d2DstsLocalP(xaAirInstDsts(cins), blocks, nb, sid))) {
					return []any{sid, cins, jref}
				} else {
					return nil
				}
			}
		}
	}
}

// Rebuild raw-mv `abi` attr with parameter `pidx` dropped (7 -> 6 params so 100% fits in SysV registers!).
// local
func xaAirR4d2DropAbiParam(attrs any, pidx int64, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		a := alHead(attrs)
		if (pairp(a) && alEqual(alStr(alHead(a)), "abi") && pairp(alTail(a)) && pairp(alHead(alTail(a)))) {
			spec := alHead(alTail(a))
			tag := nth(0, spec)
			ps := nth(1, spec)
			rs := nth(2, spec)
			ps1 := func() any { if (pairp(ps) && alEqual(alStr(alHead(ps)), "params")) { return alCons(alHead(ps), xaAirR4d2DropNth(alTail(ps), pidx, 0, nil)) }; return ps }()
			return xaAirR4d2DropAbiParam(alTail(attrs), pidx, alCons([]any{"abi", []any{tag, ps1, rs}}, acc))
		} else {
			return xaAirR4d2DropAbiParam(alTail(attrs), pidx, alCons(a, acc))
		}
	}
}

// Check whether `fn` qualifies for 6-arg constant-step specialization (`F__r4d2` & `F__r4d3`).
// local
func xaAirR4d2Match(fn any, fnNames any) any {
	at := xaAirFnAttrs(fn)
	fname := alStr(xaAirFnName(fn))
	ps := xaAirFnParams(fn)
	np := xaListLen(ps)
	nrets := xaListLen(xaAirFnRets(fn))
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(!(alTruthy(xaAirVHasAttrP(at, "raw-mv")))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		alTruthy(xaAirVHasAttrP(at, "ffi-export")) ||
		(!(alTruthy(xaAirVHasAttrP(at, "closed-world")) || alTruthy(xaAirVHasAttrP(at, "mod-local")))) ||
		(!(np == 7)) ||
		(nrets < 2) ||
		alHas(fnNames, alCat(fname, "__r4d2")) ||
		alHas(fnNames, alCat(fname, "__r4d3"))) {
		return nil
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		bi := xaAirFnBlkidx(fn)
		if ((nb < 6) || (!(alTruthy(xaAirR4NoRegP(blocks, 0, nb))))) {
			return nil
		} else {
			pri := xaAirOptBlksPri(blocks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			if (!(xaListLen(rpo) == nb)) {
				return nil
			} else {
				it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
				spec := xaAirR4mlMatchEntry(fn, blocks, bi, it)
				if (spec == nil) {
					return nil
				} else {
					pidx := nth(0, spec)
					kval := nth(1, spec)
					baseId := nth(2, spec)
					recId := nth(3, spec)
					bset := nth(4, spec)
					l0Nm := nth(5, spec)
					b0 := alVecRef(blocks, 0)
					iv0 := xaAirBlkInsts(b0)
					pknm := xaAirVParamName(nth(pidx, ps))
					rblk := alVecRef(blocks, recId)
					riv := xaAirBlkInsts(rblk)
					sub := xaAirR4d2FindSubK(riv, 0, alLen(riv), l0Nm)
					if ((sub == nil) ||
						(!(alLen(iv0) == 2)) ||
						alTruthy(xaAirR4jpIvUses(iv0, 1, 2, pknm)) ||
						alTruthy(xaAirR4jpUsesOutsideP(blocks, 0, nb, 0, map[any]any{}, pknm))) {
						return nil
					} else {
						lsubNm := alHead(sub)
						step := alTail(sub)
						k2 := (kval + step)
						s2 := (step * 2)
						k3 := (kval + s2)
						kOk := alAnd(
							xaAirS3FixnumP(kval),
							func() any {
								return alAnd(
									xaAirS3FixnumP(step),
									func() any {
										return alAnd(
											xaAirS3FixnumP(k2),
											func() any {
												return alAnd(
													xaAirS3FixnumP(s2),
													func() any {
														return alAnd(xaAirS3FixnumP(k3), func() any { return (((kval & 7) == 0) && ((step & 7) == 0)) })
													},
												)
											},
										)
									},
								)
							},
						)
						be := func() any { if alTruthy(kOk) { return xaAirR4d2FindBackedge(blocks, 1, nb, alStr(xaAirBlkName(b0)), pidx, l0Nm, step, nil) }; return nil }()
						beOk := alAnd(
							(!(be == nil)),
							func() any {
								return alAnd(
									(!(alEq(be, alSym("multi")))),
									func() any {
										return alAnd(
											alEqual(alGet(predsM, 0), []any{alHead(be)}),
											func() any {
												return alAnd(
													(!(alHas(it, alStr(xaAirBlkName(b0))))),
													func() any {
														return xaAirR2uFactsCleanP(
															fn,
															blocks,
															xaAirR4jtPnames(xaAirBlkParams(b0), alPut(map[any]any{}, l0Nm, true)),
														)
													},
												)
											},
										)
									},
								)
							},
						)
						sl := func() any { if alTruthy(beOk) { return xaAirR4d2MatchSlow(rblk, recId, blocks, nb, bi, predsM, fname, np, nrets, pidx, lsubNm, kval) }; return nil }()
						if ((sl == nil) || alHas(it, alStr(xaAirBlkName(alVecRef(blocks, nth(0, sl)))))) {
							return nil
						} else {
							return []any{pidx, kval, step, baseId, recId, bset, l0Nm, lsubNm, be, sl}
						}
					}
				}
			}
		}
	}
}

// Build `F__r4d2` (`p_k = K + step`, 6 params, 0 calls, 0 loops) or `F__r4d3` (`K + 2*step`, 6 params, calls `F__r4d2`).
// local
func xaAirR4d2BuildSpec(fn any, spec any, sname any, kconst int64, nextCallNm any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vt := xaAirFnValtbl(fn)
	bi := xaAirFnBlkidx(fn)
	pidx := nth(0, spec)
	kval := nth(1, spec)
	baseId := nth(3, spec)
	bset := nth(5, spec)
	l0Nm := nth(6, spec)
	be := nth(8, spec)
	beId := alHead(be)
	beArgs := alTail(be)
	sl := nth(9, spec)
	slId := nth(0, sl)
	slIns := nth(1, sl)
	b0 := alVecRef(blocks, 0)
	ps0 := xaAirBlkParams(b0)
	ps6 := xaAirR4d2DropNth(ps0, pidx, 0, nil)
	fnAt6 := xaAirR4d2DropAbiParam(xaAirFnAttrs(fn), pidx, nil)
	kIns := xaAirMkInst(
		[]any{[]any{l0Nm, "i64"}},
		"l.add",
		[]any{[]any{alSym("imm-i"), kconst}, []any{alSym("imm-i"), 0}},
		nil,
		nil,
		nil,
	)
	i1B0 := alVecRef(xaAirBlkInsts(b0), 1)
	nb0 := xaAirMkBlk(
		0,
		xaAirBlkName(b0),
		ps6,
		xaAirListToVec([]any{kIns, i1B0}),
		xaAirBlkTerm(b0),
		xaAirR2uStripLh(xaAirBlkAttrs(b0), nil),
	)
	beBlk := alVecRef(blocks, beId)
	be6 := xaAirR4d2DropNth(beArgs, pidx, 0, nil)
	if (!(nextCallNm == nil)) {
		slArgs6 := xaAirR4d2DropNth(alTail(xaAirInstArgs(slIns)), pidx, 0, nil)
		slAt6 := xaAirR4d2DropAbiParam(xaAirInstAttrs(slIns), pidx, nil)
		slIns6 := xaAirMkInst(
			xaAirInstDsts(slIns),
			"call",
			alCons([]any{alSym("imm-sym"), nextCallNm}, slArgs6),
			nil,
			xaAirInstSrc(slIns),
			slAt6,
		)
		nsl := xaAirMkBlk(
			slId,
			xaAirBlkName(alVecRef(blocks, slId)),
			nil,
			xaAirListToVec([]any{slIns6}),
			xaAirBlkTerm(alVecRef(blocks, slId)),
			nil,
		)
		beTc := xaAirMkTerm("tailcall", alCons([]any{alSym("imm-sym"), nextCallNm}, be6), nil, slAt6)
		nbe := xaAirMkBlk(
			beId,
			xaAirBlkName(beBlk),
			xaAirBlkParams(beBlk),
			xaAirBlkInsts(beBlk),
			beTc,
			xaAirBlkAttrs(beBlk),
		)
		b1 := xaAirR2ApplyEdits(
			blocks,
			0,
			nb,
			alPut(alPut(alPut(map[any]any{}, 0, nb0), slId, nsl), beId, nbe),
			nil,
		)
		sfn := xaAirMkFn(
			sname,
			ps6,
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			b1,
			map[any]any{},
			nil,
			map[any]any{},
			fnAt6,
		)
		return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(sfn, b1)))
	} else {
		bbids := mapKeys(bset)
		ds := xaAirR2eqDset(bbids, blocks, map[any]any{}, map[any]any{})
		dset := alHead(ds)
		bsetN := alTail(ds)
		sfx := xaAirR2PickSfx("_r4d2", mapKeys(dset), mapKeys(bsetN), vt, bi, 0)
		vren := xaAirR2uBuildVren(mapKeys(dset), sfx, map[any]any{})
		pmap0 := xaAirR2jBindParams(ps6, be6, map[any]any{})
		pmap := alPut(pmap0, l0Nm, []any{alSym("imm-i"), kval})
		clones := xaAirR4d2CloneBase(bbids, blocks, vren, bsetN, sfx, pmap, nil)
		nbe := xaAirMkBlk(
			beId,
			xaAirBlkName(beBlk),
			xaAirBlkParams(beBlk),
			xaAirBlkInsts(beBlk),
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), alCat(alStr(xaAirBlkName(alVecRef(blocks, baseId))), sfx), nil}},
				nil,
				nil,
			),
			xaAirBlkAttrs(beBlk),
		)
		b1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(alPut(map[any]any{}, 0, nb0), beId, nbe), nil)
		b2 := xaAirOptLAppendBlks(b1, 0, nb, clones, nil)
		sfn := xaAirMkFn(
			sname,
			ps6,
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			b2,
			map[any]any{},
			nil,
			map[any]any{},
			fnAt6,
		)
		return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(sfn, b2)))
	}
}

// local
func xaAirR4d2CloneBase(bbids any, blocks []any, vren any, bsetN any, sfx any, pmap any, acc any) any {
	if (bbids == nil) {
		return reverse(acc)
	} else {
		b := alHead(bbids)
		blk := alVecRef(blocks, b)
		bnm := alCat(alStr(xaAirBlkName(blk)), sfx)
		ps1 := xaAirR4mlRenParams(xaAirBlkParams(blk), vren, nil)
		iv0 := xaAirR2uRenInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			vren,
			bsetN,
			"",
			"",
			sfx,
			nil,
		)
		iv1 := xaAirR2rlSubInsts(iv0, pmap)
		tm := xaAirBlkTerm(blk)
		targs1 := xaAirOptSubstOps(xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil), pmap, nil)
		tm1 := xaAirMkTerm(xaAirTermOp(tm), targs1, xaAirTermSrc(tm), xaAirTermAttrs(tm))
		return xaAirR4d2CloneBase(
			alTail(bbids),
			blocks,
			vren,
			bsetN,
			sfx,
			pmap,
			alCons(xaAirMkBlk(-1, bnm, ps1, iv1, tm1, xaAirR2uStripLh(xaAirBlkAttrs(blk), nil)), acc),
		)
	}
}

// Dispatch `sl_blk` in original `F`: `lsub == K+step -> F__r4d2`, `lsub == K+2*step -> F__r4d3`, else `F`!
// local
func xaAirR4d2PatchOrig(fn any, spec any, d2nm any, d3nm any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vt := xaAirFnValtbl(fn)
	bi := xaAirFnBlkidx(fn)
	pidx := nth(0, spec)
	kval := nth(1, spec)
	step := nth(2, spec)
	lsubNm := nth(7, spec)
	sl := nth(9, spec)
	slId := nth(0, sl)
	slIns := nth(1, sl)
	slJref := nth(2, sl)
	slBlk := alVecRef(blocks, slId)
	args6 := xaAirR4d2DropNth(alTail(xaAirInstArgs(slIns)), pidx, 0, nil)
	at6 := xaAirR4d2DropAbiParam(xaAirInstAttrs(slIns), pidx, nil)
	c2nm := xaAirOptLoopFreshBlk("_r4d2c_", "", 0, vt, map[any]any{})
	c3nm := xaAirOptLoopFreshBlk("_r4d3c_", "", 0, vt, alPut(map[any]any{}, c2nm, true))
	fd2 := xaAirR4mlMkFreshDsts(
		xaAirInstDsts(slIns),
		vt,
		alPut(alPut(map[any]any{}, c2nm, true), c3nm, true),
		10,
		nil,
		nil,
	)
	fd3 := xaAirR4mlMkFreshDsts(xaAirInstDsts(slIns), vt, nth(2, fd2), 20, nil, nil)
	b2nm := xaAirOptLoopFreshBlk("r4d2_c_", "", 0, bi, map[any]any{})
	b3chk := xaAirOptLoopFreshBlk("r4d3_k_", "", 0, bi, alPut(map[any]any{}, b2nm, true))
	b3nm := xaAirOptLoopFreshBlk("r4d3_c_", "", 0, bi, alPut(alPut(map[any]any{}, b2nm, true), b3chk, true))
	brnm := xaAirOptLoopFreshBlk(
		"r4d2_r_",
		"",
		0,
		bi,
		alPut(alPut(alPut(map[any]any{}, b2nm, true), b3chk, true), b3nm, true),
	)
	cnm := alStr(xaAirVOpArg1(slJref))
	nsl := xaAirMkBlk(
		slId,
		xaAirBlkName(slBlk),
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{c2nm, "b1"}},
					"l.eq",
					[]any{[]any{alSym("var"), lsubNm}, []any{alSym("imm-i"), alWrap((kval + step))}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), c2nm},
				[]any{alSym("blk-ref"), b2nm, nil},
				[]any{alSym("blk-ref"), b3chk, nil},
			},
			nil,
			nil,
		),
		nil,
	)
	bd2 := xaAirMkBlk(
		-1,
		b2nm,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					nth(0, fd2),
					"call",
					alCons([]any{alSym("imm-sym"), d2nm}, args6),
					nil,
					xaAirInstSrc(slIns),
					at6,
				),
			},
		),
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), cnm, nth(1, fd2)}}, nil, nil),
		nil,
	)
	bk3 := xaAirMkBlk(
		-1,
		b3chk,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{c3nm, "b1"}},
					"l.eq",
					[]any{[]any{alSym("var"), lsubNm}, []any{alSym("imm-i"), alWrap((kval + alWrap((step * 2))))}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), c3nm},
				[]any{alSym("blk-ref"), b3nm, nil},
				[]any{alSym("blk-ref"), brnm, nil},
			},
			nil,
			nil,
		),
		nil,
	)
	bd3 := xaAirMkBlk(
		-1,
		b3nm,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					nth(0, fd3),
					"call",
					alCons([]any{alSym("imm-sym"), d3nm}, args6),
					nil,
					xaAirInstSrc(slIns),
					at6,
				),
			},
		),
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), cnm, nth(1, fd3)}}, nil, nil),
		nil,
	)
	brec := xaAirMkBlk(-1, brnm, nil, xaAirBlkInsts(slBlk), xaAirBlkTerm(slBlk), nil)
	b1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, slId, nsl), nil)
	b2 := xaAirOptLAppendBlks(b1, 0, nb, []any{bd2, bk3, bd3, brec}, nil)
	return xaAirOptRebuildFn(fn, b2)
}

// local
func xaAirR4d2FnNames(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		return xaAirR4d2FnNames(alTail(fns), alPut(m, alStr(xaAirFnName(alHead(fns))), true))
	}
}

// local
func xaAirR4d2ModLoop(fns any, fnNames any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		spec := xaAirR4d2Match(fn, fnNames)
		if (spec == nil) {
			return xaAirR4d2ModLoop(alTail(fns), fnNames, alCons(fn, acc))
		} else {
			blks := xaAirFnBlocks(fn)
			pknm := xaAirVParamName(nth(nth(0, spec), xaAirFnParams(fn)))
			if alTruthy(xaAirR4jpUsesOutsideP(blks, 0, alLen(blks), 0, map[any]any{}, pknm)) {
				return xaAirR4d2ModLoop(alTail(fns), fnNames, alCons(fn, acc))
			} else {
				fname := alStr(xaAirFnName(fn))
				d2nm := alCat(fname, "__r4d2")
				d3nm := alCat(fname, "__r4d3")
				kval := nth(1, spec)
				step := nth(2, spec)
				fD2 := xaAirOptR4SplitEnumFn(xaAirR4d2BuildSpec(fn, spec, d2nm, alWrap((kval + step)), nil))
				fD3 := xaAirR4d2BuildSpec(fn, spec, d3nm, alWrap((kval + alWrap((step * 2)))), d2nm)
				fn1 := xaAirR4d2PatchOrig(fn, spec, d2nm, d3nm)
				return xaAirR4d2ModLoop(
					alTail(fns),
					alPut(alPut(fnNames, d2nm, true), d3nm, true),
					alCons(fD3, alCons(fD2, alCons(fn1, acc))),
				)
			}
		}
	}
}

func xaAirOptR4SpecRecD2Fns(fns any) any {
	return xaAirR4d2ModLoop(fns, xaAirR4d2FnNames(fns, map[any]any{}), nil)
}

// local
func xaAirR4sdStoreP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	return (alEqual(op, "l.store") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "v.store") ||
		alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.ind") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "l.alloc") ||
		alEqual(op, "l.gc.wb") ||
		alEqual(op, "l.atomic.cas") ||
		alEqual(op, "l.atomic.rmw"))
}

// local
func xaAirR4ssNegCmpOp(op string) any {
	if alEqual(op, "l.ge") {
		return "l.lt"
	} else if alEqual(op, "l.lt") {
		return "l.ge"
	} else if alEqual(op, "l.gt") {
		return "l.le"
	} else if alEqual(op, "l.le") {
		return "l.gt"
	} else if alEqual(op, "l.eq") {
		return "l.ne"
	} else if alEqual(op, "l.ne") {
		return "l.eq"
	} else if alEqual(op, "l.uge") {
		return "l.ult"
	} else if alEqual(op, "l.ult") {
		return "l.uge"
	} else if alEqual(op, "l.ugt") {
		return "l.ule"
	} else if alEqual(op, "l.ule") {
		return "l.ugt"
	} else {
		return ""
	}
}

// local
func xaAirR4ssOpKey(op any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		s := alStr(xaAirVOpArg1(op))
		return alCat("v", alCat(alStr(alLen(s)), alCat(":", s)))
	} else if alEq(tg, alSym("imm-i")) {
		return alCat("i:", alStr(xaAirVOpArg1(op)))
	} else {
		return ""
	}
}

// local
func xaAirR4ssCmpKey(op string, a any, b any) any {
	ka := xaAirR4ssOpKey(a)
	kb := xaAirR4ssOpKey(b)
	if (alEqual(ka, "") || alEqual(kb, "")) {
		return ""
	} else {
		return alCat(op, alCat("|", alCat(ka, alCat("|", kb))))
	}
}

// local
func xaAirR4ssSelKey(dty string, c any, a any, b any) any {
	kc := xaAirR4ssOpKey(c)
	ka := xaAirR4ssOpKey(a)
	kb := xaAirR4ssOpKey(b)
	if (alEqual(kc, "") || alEqual(ka, "") || alEqual(kb, "")) {
		return ""
	} else {
		return alCat(dty, alCat("|", alCat(kc, alCat("|", alCat(ka, alCat("|", kb))))))
	}
}

// Collect block-level `def-blk`, `cmp-m` (integer compares only!), `sel-m`, `ldx-m` (unattributed `i32` loads on
// writable `i32-vec` params), and `tm` (ONLY exact width-preserving `l.sext i64 (i32)` and `l.trunc i32 (i64)`!).
// local
func xaAirR4ssIntOpP(op any, vt any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("imm-i")) {
		return true
	} else if alEq(tg, alSym("var")) {
		ty := alStr(xaAirVOpType(op, vt))
		return (alEqual(ty, "i64") || alEqual(ty, "i32") || alEqual(ty, "i16") || alEqual(ty, "i8"))
	} else {
		return nil
	}
}

// local
func xaAirR4ssScanInst(fn any, vt any, iv []any, i int64, n int64, b int64, db any, cm any, sm any, lm any, tm any) any {
	if (i >= n) {
		return []any{db, cm, sm, lm, tm}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (d == nil) {
			return xaAirR4ssScanInst(fn, vt, iv, alWrap((i + 1)), n, b, db, cm, sm, lm, tm)
		} else {
			db1 := alPut(db, d, b)
			cm1 := func() any {
				if ((!(alEqual(xaAirR4ssNegCmpOp(op), ""))) &&
					(xaListLen(as) == 2) &&
					alTruthy(xaAirR4ssIntOpP(nth(0, as), vt)) &&
					alTruthy(xaAirR4ssIntOpP(nth(1, as), vt))) {
					return alPut(cm, d, []any{op, nth(0, as), nth(1, as)})
				} else {
					return cm
				}
			}()
			sm1 := func() any { if (alEqual(op, "l.select") && (xaListLen(as) == 3) && (xaAirInstFacts(ins) == nil)) { return alPut(sm, d, []any{nth(0, as), nth(1, as), nth(2, as)}) }; return sm }()
			lm1 := func() any {
				if (alEqual(op, "l.loadx") &&
					(xaAirInstAttrs(ins) == nil) &&
					(xaListLen(as) == 5) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
					alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
					alTruthy(alHead(xaAirR4ParamI32vecInfo(xaAirFnParams(fn), xaAirVOpArg1(nth(1, as)))))) {
					kb := xaAirR4ssOpKey(nth(1, as))
					ki := xaAirR4ssOpKey(nth(2, as))
					return alPut(lm, d, []any{
						b,
						xaAirVOpArg1(nth(1, as)),
						alCat(kb, alCat("|", alCat(ki, alCat("|", alCat(alStr(xaAirVOpArg1(nth(3, as))), alCat("|", alStr(xaAirVOpArg1(nth(4, as))))))))),
					})
				} else {
					return lm
				}
			}()
			tm1 := func() any {
				if (alEqual(op, "l.sext") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
					return alPut(tm, d, alCons(alSym("sx64"), xaAirVOpArg1(nth(1, as))))
				} else if (alEqual(op, "l.trunc") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i64")) {
					return alPut(tm, d, alCons(alSym("tr32"), xaAirVOpArg1(nth(1, as))))
				} else {
					return tm
				}
			}()
			return xaAirR4ssScanInst(fn, vt, iv, alWrap((i + 1)), n, b, db1, cm1, sm1, lm1, tm1)
		}
	}
}

// local
func xaAirR4ssScanBlks(fn any, vt any, blocks []any, b int64, nb int64, db any, cm any, sm any, lm any, tm any) any {
	if (b >= nb) {
		return []any{db, cm, sm, lm, tm}
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirR4ssScanInst(fn, vt, iv, 0, alLen(iv), b, db, cm, sm, lm, tm)
		return xaAirR4ssScanBlks(
			fn,
			vt,
			blocks,
			alWrap((b + 1)),
			nb,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
			nth(4, r),
		)
	}
}

// local
func xaAirR4ssBlkWritesP(iv []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirR4sdStoreP(alVecRef(iv, i))) {
		return true
	} else {
		return xaAirR4ssBlkWritesP(iv, alWrap((i + 1)), n)
	}
}

// True when no instruction in `iv[lo .. hi - 1]` writes memory or calls.
// local
func xaAirR4ssRangeCleanP(iv []any, lo int64, hi int64) any {
	if (lo >= hi) {
		return true
	} else if alTruthy(xaAirR4sdStoreP(alVecRef(iv, lo))) {
		return nil
	} else {
		return xaAirR4ssRangeCleanP(iv, alWrap((lo + 1)), hi)
	}
}

// Reverse-BFS from `preds[cur]` back to `ld-b`, ensuring zero writes/calls occur on any path `(ld-b -> ... -> cur)`.
// local
func xaAirR4ssPathsCleanP(wl any, ldB int64, blocks []any, predsM any, seen any, fuel int64) any {
	if (wl == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		b := alHead(wl)
		if ((b == ldB) || alHas(seen, b)) {
			return xaAirR4ssPathsCleanP(alTail(wl), ldB, blocks, predsM, seen, fuel)
		} else if alTruthy(xaAirR4ssBlkWritesP(
			xaAirBlkInsts(alVecRef(blocks, b)),
			0,
			alLen(xaAirBlkInsts(alVecRef(blocks, b))),
		)) {
			return nil
		} else {
			ps := alGet(predsM, b)
			if (ps == nil) {
				return nil
			} else {
				return xaAirR4ssPathsCleanP(
					xaRevPrepend(ps, alTail(wl)),
					ldB,
					blocks,
					predsM,
					alPut(seen, b, true),
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Resolve ONLY direct `ld` or exact identity `(l.trunc i32 (l.sext i64 ld))` back to `lm` entry.
// local
func xaAirR4ssLdOf(v any, lm any, tm any) any {
	if alHas(lm, v) {
		return alGet(lm, v)
	} else if (alHas(tm, v) && alEq(alHead(alGet(tm, v)), alSym("tr32"))) {
		s := alGet(tm, alTail(alGet(tm, v)))
		if ((!(s == nil)) && alEq(alHead(s), alSym("sx64")) && alHas(lm, alTail(s))) {
			return alGet(lm, alTail(s))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Walk block `b` in RPO order: fold negated-cond nested selects, CSE dominating selects, drop redundant same-val `l.storex`.
// local
func xaAirR4ssRwInsts(iv []any, i int64, n int64, b int64, blocks []any, predsM any, idom any, nb int64, cm any, sm any, lm any, tm any, selDom any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			selDom,
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (alEqual(op, "l.storex") &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 6) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(5, as)), alSym("var"))) {
			kb := xaAirR4ssOpKey(nth(1, as))
			ki := xaAirR4ssOpKey(nth(2, as))
			skey := alCat(kb, alCat("|", alCat(ki, alCat("|", alCat(alStr(xaAirVOpArg1(nth(3, as))), alCat("|", alStr(xaAirVOpArg1(nth(4, as)))))))))
			ld := xaAirR4ssLdOf(xaAirVOpArg1(nth(5, as)), lm, tm)
			sameP := alAnd(
				(!(ld == nil)),
				func() any {
					return alAnd(
						alEqual(nth(2, ld), skey),
						func() any {
							return alAnd(
								xaAirR1DomP(nth(0, ld), b, idom, nb),
								func() any {
									return func() any {
										if (nth(0, ld) == b) {
											return xaAirR4ssRangeCleanP(iv, 0, i)
										} else {
											return alAnd(
												xaAirR4ssRangeCleanP(iv, 0, i),
												func() any {
													return alAnd(
														func() any {
															liv := xaAirBlkInsts(alVecRef(blocks, nth(0, ld)))
															return (!(alTruthy(xaAirR4ssBlkWritesP(liv, 0, alLen(liv)))))
														}(),
														func() any {
															return xaAirR4ssPathsCleanP(alGet(predsM, b), nth(0, ld), blocks, predsM, map[any]any{}, 48)
														},
													)
												},
											)
										}
									}()
								},
							)
						},
					)
				},
			)
			if alTruthy(sameP) {
				return xaAirR4ssRwInsts(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					predsM,
					idom,
					nb,
					cm,
					sm,
					lm,
					tm,
					selDom,
					subM,
					acc,
					true,
				)
			} else {
				return xaAirR4ssRwInsts(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					predsM,
					idom,
					nb,
					cm,
					sm,
					lm,
					tm,
					selDom,
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil)) {
			c1 := nth(0, as)
			a1 := nth(1, as)
			b1 := nth(2, as)
			bSel := func() any { if alEq(xaAirVOpTag(b1), alSym("var")) { return alGet(sm, xaAirVOpArg1(b1)) }; return nil }()
			c1Inf := func() any { if alEq(xaAirVOpTag(c1), alSym("var")) { return alGet(cm, xaAirVOpArg1(c1)) }; return nil }()
			c2Inf := func() any { if ((!(bSel == nil)) && alEq(xaAirVOpTag(nth(0, bSel)), alSym("var"))) { return alGet(cm, xaAirVOpArg1(nth(0, bSel))) }; return nil }()
			k1 := func() any { if (!(c1Inf == nil)) { return xaAirR4ssCmpKey("x", nth(1, c1Inf), nth(2, c1Inf)) }; return "" }()
			k2 := func() any { if (!(c2Inf == nil)) { return xaAirR4ssCmpKey("x", nth(1, c2Inf), nth(2, c2Inf)) }; return "" }()
			negHit := ((!(c1Inf == nil)) &&
				(!(c2Inf == nil)) &&
				(!(alEqual(k1, ""))) &&
				alEqual(k1, k2) &&
				alEqual(xaAirR4ssNegCmpOp(nth(0, c1Inf)), nth(0, c2Inf)))
			nb1 := func() any { if alTruthy(negHit) { return nth(1, bSel) }; return b1 }()
			ins1 := func() any {
				if alTruthy(negHit) {
					return xaAirMkInst(
						xaAirInstDsts(ins),
						"l.select",
						[]any{c1, a1, nb1},
						nil,
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				} else {
					return ins
				}
			}()
			skey := xaAirR4ssSelKey(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), c1, a1, nb1)
			prev := func() any { if alEqual(skey, "") { return nil }; return alGet(selDom, skey) }()
			cseHit := alAnd((!(prev == nil)), func() any { return xaAirR1DomP(alTail(prev), b, idom, nb) })
			if alTruthy(cseHit) {
				return xaAirR4ssRwInsts(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					predsM,
					idom,
					nb,
					cm,
					sm,
					lm,
					tm,
					selDom,
					alPut(subM, d, []any{alSym("var"), alHead(prev)}),
					acc,
					true,
				)
			} else {
				sd1 := func() any { if (alEqual(skey, "") || alHas(selDom, skey)) { return selDom }; return alPut(selDom, skey, alCons(d, b)) }()
				return xaAirR4ssRwInsts(
					iv,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					predsM,
					idom,
					nb,
					cm,
					sm,
					lm,
					tm,
					sd1,
					subM,
					alCons(ins1, acc),
					alOr(chg, func() any { return negHit }),
				)
			}
		} else {
			return xaAirR4ssRwInsts(
				iv,
				alWrap((i + 1)),
				n,
				b,
				blocks,
				predsM,
				idom,
				nb,
				cm,
				sm,
				lm,
				tm,
				selDom,
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR4ssRpoLoop(rpo any, blocks []any, predsM any, idom any, nb int64, cm any, sm any, lm any, tm any, selDom any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{edits, subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR4ssRwInsts(
			iv,
			0,
			alLen(iv),
			b,
			blocks,
			predsM,
			idom,
			nb,
			cm,
			sm,
			lm,
			tm,
			selDom,
			subM,
			nil,
			nil,
		)
		ed1 := func() any {
			if alTruthy(nth(3, r)) {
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
		return xaAirR4ssRpoLoop(
			alTail(rpo),
			blocks,
			predsM,
			idom,
			nb,
			cm,
			sm,
			lm,
			tm,
			nth(1, r),
			nth(2, r),
			ed1,
			alOr(chg, func() any { return nth(3, r) }),
		)
	}
}

// local
func xaAirR4ssSubBlks(blocks []any, b int64, nb int64, subM any, acc any) any {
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
		return xaAirR4ssSubBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			subM,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc),
		)
	}
}

func xaAirOptR4SimpSelectStoreFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				sc := xaAirR4ssScanBlks(
					fn,
					xaAirFnValtbl(fn),
					blks,
					0,
					nb,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				rw := xaAirR4ssRpoLoop(
					rpo,
					blks,
					predsM,
					idom,
					nb,
					nth(1, sc),
					nth(2, sc),
					nth(3, sc),
					nth(4, sc),
					map[any]any{},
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
						b2 := func() any { if (alLen(subM) == 0) { return b1 }; return xaAirR4ssSubBlks(b1, 0, nb, subM, nil) }()
						return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2))
					}
				}
			}
		}
	}
}

// Collect all blocks in natural loop headed by `hbid` via reverse-walk from backedge preds.
// local
func xaAirR4spLoopBlks(wl any, hbid int64, predsM any, lset any) any {
	if (wl == nil) {
		return lset
	} else {
		b := alHead(wl)
		if (alHas(lset, b) || (b == hbid)) {
			return xaAirR4spLoopBlks(alTail(wl), hbid, predsM, alPut(lset, b, true))
		} else {
			return xaAirR4spLoopBlks(
				xaRevPrepend(alGet(predsM, b), alTail(wl)),
				hbid,
				predsM,
				alPut(lset, b, true),
			)
		}
	}
}

// local
func xaAirR4spBackedges(ps any, hbid int64, idom any, nb int64, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		p := alHead(ps)
		return xaAirR4spBackedges(
			alTail(ps),
			hbid,
			idom,
			nb,
			func() any { if alTruthy(xaAirR1DomP(hbid, p, idom, nb)) { return alCons(p, acc) }; return acc }(),
		)
	}
}

// local
func xaAirR4spPreheaders(ps any, hbid int64, idom any, nb int64, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		p := alHead(ps)
		return xaAirR4spPreheaders(
			alTail(ps),
			hbid,
			idom,
			nb,
			func() any { if alTruthy(xaAirR1DomP(hbid, p, idom, nb)) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Verify `hbid` dominates every block in `bids`, and every pred of every `b != hbid` in `bids` stays inside `lset`.
// local
func xaAirR4spReducibleP(bids any, hbid int64, lset any, predsM any, idom any, nb int64) any {
	if (bids == nil) {
		return true
	} else {
		b := alHead(bids)
		if (alTruthy(xaAirR1DomP(hbid, b, idom, nb)) &&
			((b == hbid) || alTruthy(xaAirR4spAllInLset(alGet(predsM, b), lset)))) {
			return xaAirR4spReducibleP(alTail(bids), hbid, lset, predsM, idom, nb)
		} else {
			return nil
		}
	}
}

// local
func xaAirR4spAllInLset(ps any, lset any) any {
	if (ps == nil) {
		return true
	} else if alHas(lset, alHead(ps)) {
		return xaAirR4spAllInLset(alTail(ps), lset)
	} else {
		return nil
	}
}

// Strict allowlist of pure non-memory ops allowed inside a scalar-promoted natural loop.
// local
func xaAirR4spPureOpP(op string) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.select") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "h.const"))
}

// Extract `(list iv-name start step lim)` from a simple single-IV natural loop header `hblk` + preheader `pblk`, else nil.
// Matches preheader `(jump H ... (i start) ...)` and header `(l.ge iv (i lim))` + `br exit body` (or `l.lt` inverted),
// where every backedge passes `(l.add iv (i step))` for `iv` with `start >= 0, step > 0, lim > start`.
// local
func xaAirR4spFindIvPos(hps any, iv any, k int64) any {
	if (hps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(hps)), iv) {
		return k
	} else {
		return xaAirR4spFindIvPos(alTail(hps), iv, alWrap((k + 1)))
	}
}

// local
func xaAirR4spBackedgeStep(bes any, hbid int64, hnm any, pos int64, iv any, blocks []any, defM any, step any) any {
	if (bes == nil) {
		return step
	} else {
		blk := alVecRef(blocks, alHead(bes))
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "jump")))) {
			return -1
		} else {
			bref := alHead(xaAirTermArgs(tm))
			bargs := xaAirVOpArg2(bref)
			if ((!(alEqual(alStr(xaAirVOpArg1(bref)), hnm))) || (pos >= xaListLen(bargs))) {
				return -1
			} else {
				aop := nth(pos, bargs)
				ins := func() any { if alEq(xaAirVOpTag(aop), alSym("var")) { return alGet(defM, xaAirVOpArg1(aop)) }; return nil }()
				if ((!(ins == nil)) &&
					alEqual(alStr(xaAirInstOp(ins)), "l.add") &&
					(xaListLen(xaAirInstArgs(ins)) == 2) &&
					alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ins))), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(ins))), iv) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ins))), alSym("imm-i"))) {
					st := xaAirVOpArg1(nth(1, xaAirInstArgs(ins)))
					if (alTruthy(xaAirS3FixnumP(st)) && (st > 0) && ((step == 0) || (step == st))) {
						return xaAirR4spBackedgeStep(alTail(bes), hbid, hnm, pos, iv, blocks, defM, st)
					} else {
						return -1
					}
				} else {
					return -1
				}
			}
		}
	}
}

// local
func xaAirR4spMatchIv(hblk any, pblk any, hbid int64, bes any, lset any, bi any, blocks []any, defM any) any {
	hiv := xaAirBlkInsts(hblk)
	htm := xaAirBlkTerm(hblk)
	ptm := xaAirBlkTerm(pblk)
	hps := xaAirBlkParams(hblk)
	if ((!(alLen(hiv) == 1)) ||
		(htm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(htm)), "br"))) ||
		(ptm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(ptm)), "jump")))) {
		return nil
	} else {
		ci := alVecRef(hiv, 0)
		cd := xaAirR4OneDst(ci)
		cop := alStr(xaAirInstOp(ci))
		cas := xaAirInstArgs(ci)
		tas := xaAirTermArgs(htm)
		tid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref"))) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
		fid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		polOk := ((!(cd == nil)) &&
			(!(tid == nil)) &&
			(!(fid == nil)) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), cd) &&
			((alEqual(cop, "l.ge") && (!(alHas(lset, tid))) && alHas(lset, fid)) ||
				(alEqual(cop, "l.lt") && alHas(lset, tid) && (!(alHas(lset, fid))))))
		if (alTruthy(polOk) &&
			(xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas))))) {
			iv := xaAirVOpArg1(nth(0, cas))
			lim := xaAirVOpArg1(nth(1, cas))
			pos := xaAirR4spFindIvPos(hps, iv, 0)
			pargs := xaAirVOpArg2(alHead(xaAirTermArgs(ptm)))
			if ((pos < 0) ||
				(!(alEqual(alStr(xaAirVParamType(nth(pos, hps))), "i64"))) ||
				(pos >= xaListLen(pargs)) ||
				(!(alEq(xaAirVOpTag(nth(pos, pargs)), alSym("imm-i")))) ||
				(!(alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(pos, pargs))))))) {
				return nil
			} else {
				start := xaAirVOpArg1(nth(pos, pargs))
				stp := xaAirR4spBackedgeStep(bes, hbid, alStr(xaAirBlkName(hblk)), pos, iv, blocks, defM, 0)
				if ((start >= 0) && (stp > 0) && (stp <= 1048576) && (lim > start) && (lim <= 1048576)) {
					maxIv := alWrap((start + alWrap((alDiv(alWrap((alWrap((lim - 1)) - start)), stp) * stp))))
					return []any{iv, start, stp, lim, maxIv}
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Scan all instructions in `lset` using a fail-closed pure allowlist + exact `i32` load/store collection.
// Marks any `(base, off)` slot in `bad-m` if any load has facts/attrs or any store stores a non-`i32` var/has attrs!
// local
func xaAirR4spScanLsetInsts(iv []any, i int64, n int64, vt any, lds any, sts any, badM any) any {
	if (i >= n) {
		return []any{true, lds, sts, badM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if alTruthy(xaAirR4spPureOpP(op)) {
			return xaAirR4spScanLsetInsts(iv, alWrap((i + 1)), n, vt, lds, sts, badM)
		} else if (alEqual(op, "l.loadx") || alEqual(op, "l.storex")) {
			return xaAirR4spScanLsetInsts(iv, alWrap((i + 1)), n, vt, lds, sts, badM)
		} else if (alEqual(op, "l.load") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
			k := alCat(xaAirVOpArg1(nth(1, as)), alCat(":", alStr(xaAirVOpArg1(nth(2, as)))))
			okLd := ((xaAirInstFacts(ins) == nil) && (xaAirInstAttrs(ins) == nil) && (!(xaAirR4OneDst(ins) == nil)))
			return xaAirR4spScanLsetInsts(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(lds, k, alCons(xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)))),
				sts,
				func() any { if alTruthy(okLd) { return badM }; return alPut(badM, k, true) }(),
			)
		} else if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
			k := alCat(xaAirVOpArg1(nth(1, as)), alCat(":", alStr(xaAirVOpArg1(nth(2, as)))))
			vop := nth(3, as)
			okSt := ((xaAirInstAttrs(ins) == nil) &&
				alEq(xaAirVOpTag(vop), alSym("var")) &&
				alEqual(alStr(xaAirVOpType(vop, vt)), "i32"))
			return xaAirR4spScanLsetInsts(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				lds,
				alPut(sts, k, alCons(xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)))),
				func() any { if alTruthy(okSt) { return badM }; return alPut(badM, k, true) }(),
			)
		} else if (alEqual(op, "l.load") || alEqual(op, "l.store")) {
			return xaAirR4spScanLsetInsts(iv, alWrap((i + 1)), n, vt, lds, sts, badM)
		} else {
			return []any{nil, lds, sts, badM}
		}
	}
}

// local
func xaAirR4spHasSwarmP(ops any) any {
	if (ops == nil) {
		return nil
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) {
		return true
	} else {
		return xaAirR4spHasSwarmP(alTail(ops))
	}
}

// local
func xaAirR4spScanLset(bids any, blocks []any, vt any, lds any, sts any, badM any) any {
	if (bids == nil) {
		return []any{true, lds, sts, badM}
	} else {
		blk := alVecRef(blocks, alHead(bids))
		tm := xaAirBlkTerm(blk)
		iv := xaAirBlkInsts(blk)
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
			((!(tm == nil)) && alTruthy(xaAirR4spHasSwarmP(xaAirTermArgs(tm))))) {
			return []any{nil, lds, sts, badM}
		} else {
			r := xaAirR4spScanLsetInsts(iv, 0, alLen(iv), vt, lds, sts, badM)
			if (!(alTruthy(nth(0, r)))) {
				return r
			} else {
				return xaAirR4spScanLset(alTail(bids), blocks, vt, nth(1, r), nth(2, r), nth(3, r))
			}
		}
	}
}

// Resolve operand `op` transitively through `sub-m` so `sub-m` never holds multi-hop chains to deleted SSA defs.
// local
func xaAirR4ResolveSub(op any, subM any, fuel int64) any {
	if ((fuel <= 0) || (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return op
	} else {
		v := xaAirVOpArg1(op)
		if alHas(subM, v) {
			return xaAirR4ResolveSub(alGet(subM, v), subM, alWrap((fuel - 1)))
		} else {
			return op
		}
	}
}

// Filter `rpo` to members of `lset` so loop blocks are always visited in strict RPO (dominator) order.
// local
func xaAirR4spRpoInLset(rpo any, lset any, acc any) any {
	if (rpo == nil) {
		return reverse(acc)
	} else if alHas(lset, alHead(rpo)) {
		return xaAirR4spRpoInLset(alTail(rpo), lset, alCons(alHead(rpo), acc))
	} else {
		return xaAirR4spRpoInLset(alTail(rpo), lset, acc)
	}
}

// True when `[lo, hi)` lies strictly inside `i32-vec` param `base`'s proven `(len-is L)` payload `[11, 11 + 4*L)`.
// local
func xaAirR4I32vecRangeInboundsP(fn any, base any, lo int64, hi int64) any {
	inf := xaAirR4ParamI32vecInfo(xaAirFnParams(fn), base)
	return alAnd(
		alHead(inf),
		func() any {
			return ((alTail(inf) > 0) &&
				(lo >= 11) &&
				(lo <= hi) &&
				(hi <= alWrap((11 + alWrap((4 * alTail(inf)))))))
		},
	)
}

// Verify `(base, K)` is provably disjoint from EVERY other memory instruction in `lset`, AND every memory instruction
// in `lset` has zero attributes (non-volatile) and lies strictly within proven `(len-is L)` bounds (non-trapping!).
// local
func xaAirR4spSlotDisjInsts(fn any, iv []any, i int64, n int64, base any, k int64, ivInfo any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.load") || alEqual(op, "l.store")) {
			if ((xaAirInstAttrs(ins) == nil) &&
				(xaListLen(as) >= 3) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
				alEqual(xaAirVOpArg1(nth(1, as)), base)) {
				ty := alStr(xaAirVOpArg1(nth(0, as)))
				o2 := xaAirVOpArg1(nth(2, as))
				sz2 := func() any {
					if alEqual(ty, "i32") {
						return 4
					} else if alEqual(ty, "i64") {
						return 8
					} else if alEqual(ty, "f64") {
						return 8
					} else if alEqual(ty, "val") {
						return 8
					} else {
						return 0
					}
				}()
				ib := alOr(
					(alEqual(op, "l.load") && (o2 == 3) && (sz2 == 8)),
					func() any {
						return xaAirR4I32vecRangeInboundsP(fn, base, o2, alWrap((o2 + sz2)))
					},
				)
				if ((sz2 > 0) &&
					(o2 >= 0) &&
					(o2 <= 1048576) &&
					alTruthy(ib) &&
					((alEqual(ty, "i32") && (o2 == k)) || (alWrap((o2 + sz2)) <= k) || (alWrap((k + 4)) <= o2))) {
					return xaAirR4spSlotDisjInsts(fn, iv, alWrap((i + 1)), n, base, k, ivInfo)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (alEqual(op, "l.loadx") || alEqual(op, "l.storex")) {
			if ((xaAirInstAttrs(ins) == nil) &&
				(!(ivInfo == nil)) &&
				(xaListLen(as) >= 5) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), base) &&
				alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(2, as)), nth(0, ivInfo)) &&
				alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
				alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as))))) {
				off := xaAirVOpArg1(nth(4, as))
				if ((off < 0) || (off > 1048576)) {
					return nil
				} else {
					loB := alWrap((off + alWrap((4 * nth(1, ivInfo)))))
					hiB := alWrap((off + alWrap((alWrap((4 * nth(4, ivInfo))) + 4))))
					if (alTruthy(xaAirR4I32vecRangeInboundsP(fn, base, loB, hiB)) &&
						((alWrap((k + 4)) <= loB) || (hiB <= k))) {
						return xaAirR4spSlotDisjInsts(fn, iv, alWrap((i + 1)), n, base, k, ivInfo)
					} else {
						return nil
					}
				}
			} else {
				return nil
			}
		} else {
			return xaAirR4spSlotDisjInsts(fn, iv, alWrap((i + 1)), n, base, k, ivInfo)
		}
	}
}

// local
func xaAirR4spSlotDisjBlks(fn any, bids any, blocks []any, base any, k int64, ivInfo any) any {
	if (bids == nil) {
		return true
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, alHead(bids)))
		if alTruthy(xaAirR4spSlotDisjInsts(fn, iv, 0, alLen(iv), base, k, ivInfo)) {
			return xaAirR4spSlotDisjBlks(fn, alTail(bids), blocks, base, k, ivInfo)
		} else {
			return nil
		}
	}
}

// local
func xaAirR4spPickSlot(fn any, ks any, sts any, badM any, bids any, blocks []any, ivInfo any, hbid int64, hpsM any, idom any, nb int64, defBlkM any) any {
	if (ks == nil) {
		return nil
	} else {
		k := alHead(ks)
		if ((!(alHas(sts, k))) || alHas(badM, k)) {
			return xaAirR4spPickSlot(
				fn,
				alTail(ks),
				sts,
				badM,
				bids,
				blocks,
				ivInfo,
				hbid,
				hpsM,
				idom,
				nb,
				defBlkM,
			)
		} else {
			pr := alGet(sts, k)
			base := alHead(pr)
			off := alTail(pr)
			db := alGet(defBlkM, base)
			if (alTruthy(xaAirR4I32vecInboundsP(fn, base, off)) &&
				(!(alHas(hpsM, base))) &&
				((db == nil) || ((!(db == hbid)) && alTruthy(xaAirR1DomP(db, hbid, idom, nb)))) &&
				alTruthy(xaAirR4spSlotDisjBlks(fn, bids, blocks, base, off, ivInfo))) {
				return pr
			} else {
				return xaAirR4spPickSlot(
					fn,
					alTail(ks),
					sts,
					badM,
					bids,
					blocks,
					ivInfo,
					hbid,
					hpsM,
					idom,
					nb,
					defBlkM,
				)
			}
		}
	}
}

// Rewrite instructions of one loop block `b` promoting `(base, off)` from SSA var `cur` (transitively resolving `sub-m`!).
// local
func xaAirR4spRwLoopInsts(iv []any, i int64, n int64, base any, off int64, cur any, subM any, acc any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), cur, subM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (alEqual(op, "l.load") &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), off)) {
			return xaAirR4spRwLoopInsts(
				iv,
				alWrap((i + 1)),
				n,
				base,
				off,
				cur,
				alPut(subM, d, xaAirR4ResolveSub(cur, subM, 16)),
				acc,
			)
		} else if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), off)) {
			v1 := xaAirR4ResolveSub(nth(3, as), subM, 16)
			return xaAirR4spRwLoopInsts(iv, alWrap((i + 1)), n, base, off, v1, subM, acc)
		} else {
			return xaAirR4spRwLoopInsts(iv, alWrap((i + 1)), n, base, off, cur, subM, alCons(ins, acc))
		}
	}
}

// Rewrite outgoing `blk-ref` args of a block in `lset`: append `cur` for targets inside `lset`; for EVERY exit target
// outside `lset`, route through a guarded trampoline `(br (l.ne cur v-init) wb-do orig-exit)` so non-storing runs
// perform ZERO memory writes while storing runs ALWAYS flush `cur` before exit (including trap/unreachable exits!).
// local
func xaAirR4spRwTargs(ops any, lset any, blocks []any, bi any, vt any, base any, off int64, cur any, vInit any, taken any, vtaken any, extra any, acc any) any {
	if (ops == nil) {
		return []any{reverse(acc), taken, vtaken, extra}
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (!(alEq(tg, alSym("blk-ref")))) {
			return xaAirR4spRwTargs(
				alTail(ops),
				lset,
				blocks,
				bi,
				vt,
				base,
				off,
				cur,
				vInit,
				taken,
				vtaken,
				extra,
				alCons(a, acc),
			)
		} else {
			tnm := alStr(xaAirVOpArg1(a))
			tid := alGet(bi, tnm)
			if ((!(tid == nil)) && alHas(lset, tid)) {
				return xaAirR4spRwTargs(
					alTail(ops),
					lset,
					blocks,
					bi,
					vt,
					base,
					off,
					cur,
					vInit,
					taken,
					vtaken,
					extra,
					alCons([]any{alSym("blk-ref"), tnm, xaAppendFast(xaAirVOpArg2(a), []any{cur})}, acc),
				)
			} else {
				k := xaListLen(extra)
				gnm := xaAirOptLoopFreshBlk("_r4wg_", "", k, bi, taken)
				tk1 := alPut(taken, gnm, true)
				wnm := xaAirOptLoopFreshBlk("_r4wb_", "", k, bi, tk1)
				tk2 := alPut(tk1, wnm, true)
				cnm := xaAirOptLoopFreshBlk("_r4wc_", "", k, vt, vtaken)
				vt1 := alPut(vtaken, cnm, true)
				cmpIns := xaAirMkInst(
					[]any{[]any{cnm, "b1"}},
					"l.ne",
					[]any{cur, []any{alSym("var"), vInit}},
					nil,
					nil,
					nil,
				)
				gBlk := xaAirMkBlk(
					-1,
					gnm,
					nil,
					xaAirListToVec([]any{cmpIns}),
					xaAirMkTerm(
						"br",
						[]any{[]any{alSym("var"), cnm}, []any{alSym("blk-ref"), wnm, nil}, a},
						nil,
						nil,
					),
					nil,
				)
				wbIns := xaAirMkInst(
					nil,
					"l.store",
					[]any{
						[]any{alSym("imm-type"), "i32"},
						[]any{alSym("var"), base},
						[]any{alSym("imm-i"), off},
						cur,
					},
					nil,
					nil,
					nil,
				)
				wbBlk := xaAirMkBlk(
					-1,
					wnm,
					nil,
					xaAirListToVec([]any{wbIns}),
					xaAirMkTerm("jump", []any{a}, nil, nil),
					nil,
				)
				return xaAirR4spRwTargs(
					alTail(ops),
					lset,
					blocks,
					bi,
					vt,
					base,
					off,
					cur,
					vInit,
					tk2,
					vt1,
					alCons(wbBlk, alCons(gBlk, extra)),
					alCons([]any{alSym("blk-ref"), gnm, nil}, acc),
				)
			}
		}
	}
}

// local
func xaAirR4spBuildPnames(bids any, vt any, taken any, acc any) any {
	if (bids == nil) {
		return alCons(acc, taken)
	} else {
		b := alHead(bids)
		vnm := xaAirOptLoopFreshBlk("_r4sp_", "", b, vt, taken)
		return xaAirR4spBuildPnames(alTail(bids), vt, alPut(taken, vnm, true), alPut(acc, b, vnm))
	}
}

// local
func xaAirR4spRwAllLoop(bids any, blocks []any, bi any, vt any, lset any, base any, off int64, pnmM any, vInit any, edits any, subM any, taken any, vtaken any, extra any) any {
	if (bids == nil) {
		return []any{edits, subM, extra}
	} else {
		b := alHead(bids)
		blk := alVecRef(blocks, b)
		vnm := alGet(pnmM, b)
		r1 := xaAirR4spRwLoopInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			base,
			off,
			[]any{alSym("var"), vnm},
			subM,
			nil,
		)
		tm := xaAirBlkTerm(blk)
		r2 := func() any {
			if (tm == nil) {
				return []any{nil, taken, vtaken, extra}
			} else {
				return xaAirR4spRwTargs(
					xaAirTermArgs(tm),
					lset,
					blocks,
					bi,
					vt,
					base,
					off,
					nth(1, r1),
					vInit,
					taken,
					vtaken,
					extra,
					nil,
				)
			}
		}()
		tm1 := func() any { if (tm == nil) { return nil }; return xaAirMkTerm(xaAirTermOp(tm), nth(0, r2), xaAirTermSrc(tm), xaAirTermAttrs(tm)) }()
		nbk := xaAirMkBlk(
			b,
			xaAirBlkName(blk),
			xaAppendFast(xaAirBlkParams(blk), []any{[]any{vnm, "i32"}}),
			nth(0, r1),
			tm1,
			xaAirBlkAttrs(blk),
		)
		return xaAirR4spRwAllLoop(
			alTail(bids),
			blocks,
			bi,
			vt,
			lset,
			base,
			off,
			pnmM,
			vInit,
			alPut(edits, b, nbk),
			nth(2, r1),
			nth(1, r2),
			nth(2, r2),
			nth(3, r2),
		)
	}
}

// local
func xaAirR4spTryHdr(fn any, blocks []any, hbid int64, nb int64, bi any, rpo any, predsM any, idom any, defM any, defBlkM any, instTgts any) any {
	hblk := alVecRef(blocks, hbid)
	hat := xaAirBlkAttrs(hblk)
	ps := alGet(predsM, hbid)
	if ((!(alTruthy(xaAirVHasAttrP(hat, "loop-header")))) ||
		alTruthy(xaAirVHasAttrP(hat, "handler")) ||
		alHas(instTgts, alStr(xaAirBlkName(hblk))) ||
		(xaListLen(ps) < 2)) {
		return nil
	} else {
		pres := xaAirR4spPreheaders(ps, hbid, idom, nb, nil)
		bes := xaAirR4spBackedges(ps, hbid, idom, nb, nil)
		if ((!(xaListLen(pres) == 1)) || (bes == nil)) {
			return nil
		} else {
			pre := alHead(pres)
			pblk := alVecRef(blocks, pre)
			ptm := xaAirBlkTerm(pblk)
			lset := xaAirR4spLoopBlks(bes, hbid, predsM, alPut(map[any]any{}, hbid, true))
			bids := xaAirR4spRpoInLset(rpo, lset, nil)
			if ((ptm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(ptm)), "jump"))) ||
				alHas(lset, pre) ||
				alHas(lset, 0) ||
				(xaListLen(bids) > 48) ||
				(!(alTruthy(xaAirR4spReducibleP(bids, hbid, lset, predsM, idom, nb))))) {
				return nil
			} else {
				ivInfo := xaAirR4spMatchIv(hblk, pblk, hbid, bes, lset, bi, blocks, defM)
				sc := func() any { if (ivInfo == nil) { return nil }; return xaAirR4spScanLset(bids, blocks, xaAirFnValtbl(fn), map[any]any{}, map[any]any{}, map[any]any{}) }()
				if ((sc == nil) || (!(alTruthy(nth(0, sc))))) {
					return nil
				} else {
					hpsM := xaAirOptLoopDset(xaAirBlkParams(hblk), map[any]any{})
					slot := xaAirR4spPickSlot(
						fn,
						mapKeys(nth(1, sc)),
						nth(2, sc),
						nth(3, sc),
						bids,
						blocks,
						ivInfo,
						hbid,
						hpsM,
						idom,
						nb,
						defBlkM,
					)
					if (slot == nil) {
						return nil
					} else {
						return []any{hbid, pre, lset, bids, alHead(slot), alTail(slot)}
					}
				}
			}
		}
	}
}

// local
func xaAirR4spFind(fn any, blocks []any, b int64, nb int64, bi any, rpo any, predsM any, idom any, defM any, defBlkM any, instTgts any) any {
	if (b >= nb) {
		return nil
	} else {
		hit := xaAirR4spTryHdr(fn, blocks, b, nb, bi, rpo, predsM, idom, defM, defBlkM, instTgts)
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirR4spFind(fn, blocks, alWrap((b + 1)), nb, bi, rpo, predsM, idom, defM, defBlkM, instTgts)
		}
	}
}

// local
func xaAirR4spDefBlks(blocks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		m1 := xaAirR4spDbParams(xaAirBlkParams(blk), b, m)
		return xaAirR4spDefBlks(blocks, alWrap((b + 1)), nb, xaAirR4spDbInsts(iv, 0, alLen(iv), b, m1))
	}
}

// local
func xaAirR4spDbParams(ps any, b int64, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR4spDbParams(alTail(ps), b, alPut(m, xaAirVParamName(alHead(ps)), b))
	}
}

// local
func xaAirR4spDbInsts(iv []any, i int64, n int64, b int64, m any) any {
	if (i >= n) {
		return m
	} else {
		d := xaAirR4OneDst(alVecRef(iv, i))
		return xaAirR4spDbInsts(
			iv,
			alWrap((i + 1)),
			n,
			b,
			func() any { if (d == nil) { return m }; return alPut(m, d, b) }(),
		)
	}
}

func xaAirOptR4PromoteLoopSlotFn(fn any) any {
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
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
				dbM := xaAirR4spDefBlks(blks, 0, nb, map[any]any{})
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				hit := xaAirR4spFind(fn, blks, 0, nb, bi, rpo, predsM, idom, defM, dbM, it)
				if (hit == nil) {
					return fn
				} else {
					hbid := nth(0, hit)
					pre := nth(1, hit)
					lset := nth(2, hit)
					bids := nth(3, hit)
					base := nth(4, hit)
					off := nth(5, hit)
					pnr := xaAirR4spBuildPnames(bids, vt, map[any]any{}, map[any]any{})
					pnmM := alHead(pnr)
					vInit := xaAirOptLoopFreshBlk("_r4si_", "", hbid, vt, alTail(pnr))
					vt0 := alPut(alTail(pnr), vInit, true)
					r := xaAirR4spRwAllLoop(
						bids,
						blks,
						bi,
						vt,
						lset,
						base,
						off,
						pnmM,
						vInit,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						vt0,
						nil,
					)
					subM := nth(1, r)
					if ((alLen(subM) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, subM))))) {
						return fn
					} else {
						pblk := alVecRef(blks, pre)
						piv := xaAirBlkInsts(pblk)
						ptm := xaAirBlkTerm(pblk)
						pbref := alHead(xaAirTermArgs(ptm))
						ldInit := xaAirMkInst(
							[]any{[]any{vInit, "i32"}},
							"l.load",
							[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), base}, []any{alSym("imm-i"), off}},
							nil,
							nil,
							nil,
						)
						piv1 := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(piv, 0, alLen(piv), nil)), []any{ldInit}))
						ptm1 := xaAirMkTerm(
							"jump",
							[]any{
								[]any{
									alSym("blk-ref"),
									alStr(xaAirVOpArg1(pbref)),
									xaAppendFast(xaAirVOpArg2(pbref), []any{[]any{alSym("var"), vInit}}),
								},
							},
							xaAirTermSrc(ptm),
							xaAirTermAttrs(ptm),
						)
						npblk := xaAirMkBlk(pre, xaAirBlkName(pblk), xaAirBlkParams(pblk), piv1, ptm1, xaAirBlkAttrs(pblk))
						ed1 := alPut(nth(0, r), pre, npblk)
						b1 := xaAirR2ApplyEdits(blks, 0, nb, ed1, nil)
						b2 := xaAirOptLAppendBlks(b1, 0, nb, reverse(nth(2, r)), nil)
						b3 := func() any { if (alLen(subM) == 0) { return b2 }; return xaAirR4ssSubBlks(b2, 0, alLen(b2), subM, nil) }()
						return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b3))
					}
				}
			}
		}
	}
}

// Walk single-entry subgraph rooted at `tid`, stopping at `mid` and shared trap/unreachable blocks (rejecting any
// `handler` or `inst-tgts` block inside `tset` so `tid` strictly dominates every exit into `mid`!).
// local
func xaAirR4jpSub(wl any, mid int64, jid int64, blocks []any, bi any, instTgts any, tset any, exits any, traps any, fuel int64) any {
	if (wl == nil) {
		return []any{true, tset, exits, traps}
	} else if (fuel <= 0) {
		return []any{nil, tset, exits, traps}
	} else {
		b := alHead(wl)
		if (b == mid) {
			return xaAirR4jpSub(alTail(wl), mid, jid, blocks, bi, instTgts, tset, exits, traps, fuel)
		} else if (b == jid) {
			return []any{nil, tset, exits, traps}
		} else if (alHas(tset, b) || alHas(traps, b)) {
			return xaAirR4jpSub(alTail(wl), mid, jid, blocks, bi, instTgts, tset, exits, traps, fuel)
		} else {
			blk := alVecRef(blocks, b)
			tm := xaAirBlkTerm(blk)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
				alHas(instTgts, alStr(xaAirBlkName(blk)))) {
				return []any{nil, tset, exits, traps}
			} else if (alEqual(top, "trap") || alEqual(top, "unreachable")) {
				return xaAirR4jpSub(
					alTail(wl),
					mid,
					jid,
					blocks,
					bi,
					instTgts,
					tset,
					exits,
					alPut(traps, b, true),
					alWrap((fuel - 1)),
				)
			} else if (alEqual(top, "ret") ||
				alEqual(top, "tailcall") ||
				alEqual(top, "tailcall.ind") ||
				(tm == nil) ||
				alTruthy(xaAirR4spHasSwarmP(xaAirTermArgs(tm)))) {
				return []any{nil, tset, exits, traps}
			} else {
				tgs := xaAirR2eqTargs(xaAirTermArgs(tm), bi, nil)
				hitsM := xaAirR4jpMemI(tgs, mid)
				return xaAirR4jpSub(
					xaRevPrepend(tgs, alTail(wl)),
					mid,
					jid,
					blocks,
					bi,
					instTgts,
					alPut(tset, b, true),
					func() any { if alTruthy(hitsM) { return alPut(exits, b, true) }; return exits }(),
					traps,
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// local
func xaAirR4jpMemI(xs any, v int64) any {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == v) {
		return true
	} else {
		return xaAirR4jpMemI(alTail(xs), v)
	}
}

// local
func xaAirR4jpPredsOk(bids any, jid int64, tset any, predsM any) any {
	if (bids == nil) {
		return true
	} else if alTruthy(xaAirR4jpPsIn(alGet(predsM, alHead(bids)), jid, tset)) {
		return xaAirR4jpPredsOk(alTail(bids), jid, tset, predsM)
	} else {
		return nil
	}
}

// local
func xaAirR4jpPsIn(ps any, jid int64, tset any) any {
	if (ps == nil) {
		return true
	} else if ((alHead(ps) == jid) || alHas(tset, alHead(ps))) {
		return xaAirR4jpPsIn(alTail(ps), jid, tset)
	} else {
		return nil
	}
}

// local
func xaAirR4jpUsesInP(bids any, blocks []any, v any) any {
	if (bids == nil) {
		return nil
	} else {
		blk := alVecRef(blocks, alHead(bids))
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		u0 := xaAirR4jpIvUses(iv, 0, alLen(iv), v)
		u1 := func() any { if alTruthy(u0) { return true }; return func() any { if (tm == nil) { return nil }; return alHas(xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{}), v) }() }()
		if alTruthy(u1) {
			return true
		} else {
			return xaAirR4jpUsesInP(alTail(bids), blocks, v)
		}
	}
}

// local
func xaAirR4jpIvUses(iv []any, i int64, n int64, v any) any {
	if (i >= n) {
		return nil
	} else if alHas(xaAirR4InstVars(alVecRef(iv, i), map[any]any{}), v) {
		return true
	} else {
		return xaAirR4jpIvUses(iv, alWrap((i + 1)), n, v)
	}
}

// local
func xaAirR4jpUsesDomByM(blocks []any, b int64, nb int64, jid int64, mid int64, tset any, idom any, v any) any {
	if (b >= nb) {
		return true
	} else if ((b == jid) || alHas(tset, b) || (!(alTruthy(xaAirR4jpUsesInP([]any{b}, blocks, v))))) {
		return xaAirR4jpUsesDomByM(blocks, alWrap((b + 1)), nb, jid, mid, tset, idom, v)
	} else if alTruthy(xaAirR1DomP(mid, b, idom, nb)) {
		return xaAirR4jpUsesDomByM(blocks, alWrap((b + 1)), nb, jid, mid, tset, idom, v)
	} else {
		return nil
	}
}

// local
func xaAirR4jpPickParam(fn any, jps any, blocks []any, nb int64, jid int64, mid int64, tset any, tbids any, trapBids any, idom any, iv any) any {
	if (jps == nil) {
		return nil
	} else {
		p0 := alHead(jps)
		p0nm := xaAirVParamName(p0)
		if (alTruthy(xaAirR2uFactsCleanP(fn, blocks, alPut(map[any]any{}, p0nm, true))) &&
			(!(alTruthy(xaAirR4jpIvUses(iv, 0, 1, p0nm)))) &&
			(!(alTruthy(xaAirR4jpUsesInP(tbids, blocks, p0nm)))) &&
			(!(alTruthy(xaAirR4jpUsesInP(trapBids, blocks, p0nm)))) &&
			alTruthy(xaAirR4jpUsesOutsideP(blocks, 0, nb, jid, tset, p0nm)) &&
			alTruthy(xaAirR4jpUsesDomByM(blocks, 0, nb, jid, mid, tset, idom, p0nm))) {
			return p0
		} else {
			return xaAirR4jpPickParam(fn, alTail(jps), blocks, nb, jid, mid, tset, tbids, trapBids, idom, iv)
		}
	}
}

// local
func xaAirR4jpNoParamInTset(jps any, tbids any, blocks []any) any {
	if (jps == nil) {
		return true
	} else if alTruthy(xaAirR4jpUsesInP(tbids, blocks, xaAirVParamName(alHead(jps)))) {
		return nil
	} else {
		return xaAirR4jpNoParamInTset(alTail(jps), tbids, blocks)
	}
}

// local
func xaAirR4jpFind(fn any, blocks []any, jid int64, nb int64, bi any, predsM any, idom any, instTgts any) any {
	if (jid >= nb) {
		return nil
	} else {
		jblk := alVecRef(blocks, jid)
		iv := xaAirBlkInsts(jblk)
		tm := xaAirBlkTerm(jblk)
		jps := xaAirBlkParams(jblk)
		jat := xaAirBlkAttrs(jblk)
		if ((!(alLen(iv) == 1)) ||
			(tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaAirTermAttrs(tm) == nil)) ||
			(jps == nil) ||
			(xaListLen(jps) > 6) ||
			alTruthy(xaAirVHasAttrP(jat, "handler")) ||
			alTruthy(xaAirVHasAttrP(jat, "loop-header")) ||
			alHas(instTgts, alStr(xaAirBlkName(jblk)))) {
			return xaAirR4jpFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, idom, instTgts)
		} else {
			ci := alVecRef(iv, 0)
			tas := xaAirTermArgs(tm)
			if (!(alEqual(alStr(xaAirInstOp(ci)), "l.eq") &&
				(xaListLen(tas) >= 3) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) {
				return xaAirR4jpFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, idom, instTgts)
			} else {
				tid := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
				mid := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
				if ((tid == nil) ||
					(mid == nil) ||
					(tid == 0) ||
					(mid == 0) ||
					(tid == jid) ||
					(mid == jid) ||
					(tid == mid) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, tid)), "loop-header")) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, tid)), "handler")) ||
					alHas(instTgts, alStr(xaAirBlkName(alVecRef(blocks, tid)))) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, mid)), "loop-header")) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, mid)), "handler")) ||
					alHas(instTgts, alStr(xaAirBlkName(alVecRef(blocks, mid))))) {
					return xaAirR4jpFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, idom, instTgts)
				} else {
					sr := xaAirR4jpSub(
						[]any{tid},
						mid,
						jid,
						blocks,
						bi,
						instTgts,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						14,
					)
					tset := nth(1, sr)
					tbids := mapKeys(tset)
					trapBids := mapKeys(nth(3, sr))
					p0 := func() any {
						if (alTruthy(nth(0, sr)) &&
							(xaListLen(tbids) > 0) &&
							(xaListLen(tbids) <= 8) &&
							alEqual(alGet(predsM, tid), []any{jid}) &&
							alTruthy(xaAirR4jpPredsOk(tbids, jid, tset, predsM)) &&
							alTruthy(xaAirR4jpPredsOk([]any{mid}, jid, tset, predsM)) &&
							alTruthy(xaAirR4jpNoParamInTset(jps, tbids, blocks))) {
							return xaAirR4jpPickParam(fn, jps, blocks, nb, jid, mid, tset, tbids, trapBids, idom, iv)
						} else {
							return nil
						}
					}()
					if (!(p0 == nil)) {
						return []any{jid, tid, mid, p0, tset, nth(2, sr)}
					} else {
						return xaAirR4jpFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, idom, instTgts)
					}
				}
			}
		}
	}
}

// local
func xaAirR4jpUsesOutsideP(blocks []any, b int64, nb int64, jid int64, tset any, v any) any {
	if (b >= nb) {
		return nil
	} else if ((b == jid) || alHas(tset, b)) {
		return xaAirR4jpUsesOutsideP(blocks, alWrap((b + 1)), nb, jid, tset, v)
	} else if alTruthy(xaAirR4jpUsesInP([]any{b}, blocks, v)) {
		return true
	} else {
		return xaAirR4jpUsesOutsideP(blocks, alWrap((b + 1)), nb, jid, tset, v)
	}
}

// local
func xaAirR4jpAppendEdgeArg(ops any, tnm any, arg any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), tnm)) {
			return xaAirR4jpAppendEdgeArg(
				alTail(ops),
				tnm,
				arg,
				alCons([]any{alSym("blk-ref"), tnm, xaAppendFast(xaAirVOpArg2(a), []any{arg})}, acc),
			)
		} else if (alEq(tg, alSym("sw-arm")) &&
			alEq(xaAirVOpTag(nth(2, a)), alSym("blk-ref")) &&
			alEqual(alStr(xaAirVOpArg1(nth(2, a))), tnm)) {
			return xaAirR4jpAppendEdgeArg(
				alTail(ops),
				tnm,
				arg,
				alCons([]any{
					alSym("sw-arm"),
					nth(1, a),
					[]any{alSym("blk-ref"), tnm, xaAppendFast(xaAirVOpArg2(nth(2, a)), []any{arg})},
				}, acc),
			)
		} else {
			return xaAirR4jpAppendEdgeArg(alTail(ops), tnm, arg, alCons(a, acc))
		}
	}
}

// Push `p0` from `J` into BOTH `T` (`pt`) and `M` (`pm`), so `p0` has ZERO uses outside `J`!
// local
func xaAirR4jpApply(fn any, blocks []any, nb int64, hit any, seq int64) any {
	jid := nth(0, hit)
	tid := nth(1, hit)
	mid := nth(2, hit)
	p0 := nth(3, hit)
	tset := nth(4, hit)
	exits := nth(5, hit)
	p0nm := xaAirVParamName(p0)
	p0ty := xaAirVParamType(p0)
	tnm := alStr(xaAirBlkName(alVecRef(blocks, tid)))
	mnm := alStr(xaAirBlkName(alVecRef(blocks, mid)))
	vt := xaAirFnValtbl(fn)
	pm := xaAirOptLoopFreshBlk("_r4jpm_", "", seq, vt, map[any]any{})
	pt := xaAirOptLoopFreshBlk("_r4jpt_", "", seq, vt, alPut(map[any]any{}, pm, true))
	subM := alPut(map[any]any{}, p0nm, []any{alSym("var"), pm})
	return xaAirOptRebuildFn(
		fn,
		xaAirR4jpRwBlks(
			blocks,
			0,
			nb,
			jid,
			tid,
			mid,
			tnm,
			mnm,
			tset,
			exits,
			p0nm,
			pt,
			pm,
			p0ty,
			subM,
			nil,
		),
	)
}

// local
func xaAirR4jpRwBlks(blocks []any, b int64, nb int64, jid int64, tid int64, mid int64, tnm any, mnm any, tset any, exits any, p0nm any, pt any, pm any, p0ty any, subM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if (b == jid) {
			as1 := xaAirR4jpAppendEdgeArg(xaAirTermArgs(tm), tnm, []any{alSym("var"), p0nm}, nil)
			as2 := xaAirR4jpAppendEdgeArg(as1, mnm, []any{alSym("var"), p0nm}, nil)
			tm1 := xaAirMkTerm(xaAirTermOp(tm), as2, xaAirTermSrc(tm), xaAirTermAttrs(tm))
			return xaAirR4jpRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				jid,
				tid,
				mid,
				tnm,
				mnm,
				tset,
				exits,
				p0nm,
				pt,
				pm,
				p0ty,
				subM,
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					tm1,
					xaAirBlkAttrs(blk),
				), acc),
			)
		} else if ((b == tid) && alHas(exits, b)) {
			ps1 := xaAppendFast(xaAirBlkParams(blk), []any{[]any{pt, p0ty}})
			tm1 := xaAirMkTerm(
				xaAirTermOp(tm),
				xaAirR4jpAppendEdgeArg(xaAirTermArgs(tm), mnm, []any{alSym("var"), pt}, nil),
				xaAirTermSrc(tm),
				xaAirTermAttrs(tm),
			)
			return xaAirR4jpRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				jid,
				tid,
				mid,
				tnm,
				mnm,
				tset,
				exits,
				p0nm,
				pt,
				pm,
				p0ty,
				subM,
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, xaAirBlkInsts(blk), tm1, xaAirBlkAttrs(blk)), acc),
			)
		} else if (b == tid) {
			ps1 := xaAppendFast(xaAirBlkParams(blk), []any{[]any{pt, p0ty}})
			return xaAirR4jpRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				jid,
				tid,
				mid,
				tnm,
				mnm,
				tset,
				exits,
				p0nm,
				pt,
				pm,
				p0ty,
				subM,
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, xaAirBlkInsts(blk), tm, xaAirBlkAttrs(blk)), acc),
			)
		} else if alHas(exits, b) {
			tm1 := xaAirMkTerm(
				xaAirTermOp(tm),
				xaAirR4jpAppendEdgeArg(xaAirTermArgs(tm), mnm, []any{alSym("var"), pt}, nil),
				xaAirTermSrc(tm),
				xaAirTermAttrs(tm),
			)
			return xaAirR4jpRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				jid,
				tid,
				mid,
				tnm,
				mnm,
				tset,
				exits,
				p0nm,
				pt,
				pm,
				p0ty,
				subM,
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					tm1,
					xaAirBlkAttrs(blk),
				), acc),
			)
		} else if alHas(tset, b) {
			return xaAirR4jpRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				jid,
				tid,
				mid,
				tnm,
				mnm,
				tset,
				exits,
				p0nm,
				pt,
				pm,
				p0ty,
				subM,
				alCons(blk, acc),
			)
		} else if (b == mid) {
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
			ps1 := xaAppendFast(xaAirBlkParams(blk), []any{[]any{pm, p0ty}})
			return xaAirR4jpRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				jid,
				tid,
				mid,
				tnm,
				mnm,
				tset,
				exits,
				p0nm,
				pt,
				pm,
				p0ty,
				subM,
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc),
			)
		} else {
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
			return xaAirR4jpRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				jid,
				tid,
				mid,
				tnm,
				mnm,
				tset,
				exits,
				p0nm,
				pt,
				pm,
				p0ty,
				subM,
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc),
			)
		}
	}
}

// Multi-param correlated `l.eq` jump-threading: supports 0..6 params on `J` (generalizing `xa-air-opt-r2-jthread-fn`).
// local
func xaAirR4jtFacts(b int64, blocks []any, idom any, predCnt any, defM any, instTgts any, eqM any, neM any, fuel int64) any {
	if ((b <= 0) || (fuel <= 0)) {
		return alCons(eqM, neM)
	} else {
		p := func() any { if vecp(idom) { return alVecRef(idom, b) }; return alGet(idom, b) }()
		if ((p == nil) || (p < 0) || (p == b)) {
			return alCons(eqM, neM)
		} else {
			pblk := alVecRef(blocks, p)
			ptm := xaAirBlkTerm(pblk)
			bnm := alStr(xaAirBlkName(alVecRef(blocks, b)))
			pc := alGet(predCnt, b)
			singleP := ((!(pc == nil)) &&
				(pc == 1) &&
				(!(alHas(instTgts, bnm))) &&
				(!(ptm == nil)) &&
				alEqual(alStr(xaAirTermOp(ptm)), "br"))
			tas := func() any { if alTruthy(singleP) { return xaAirTermArgs(ptm) }; return nil }()
			tNm := func() any { if (alTruthy(singleP) && (xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref"))) { return alStr(xaAirVOpArg1(nth(1, tas))) }; return "" }()
			fNm := func() any { if (alTruthy(singleP) && (xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) { return alStr(xaAirVOpArg1(nth(2, tas))) }; return "" }()
			isT := alAnd(singleP, func() any { return (alEqual(tNm, bnm) && (!(alEqual(fNm, bnm)))) })
			isF := alAnd(singleP, func() any { return (alEqual(fNm, bnm) && (!(alEqual(tNm, bnm)))) })
			ci := func() any { if ((alTruthy(isT) || alTruthy(isF)) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
			cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
			cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
			ceq := alAnd(
				(alEqual(cop, "l.eq") || alEqual(cop, "l.ne")),
				func() any {
					return alAnd(
						(xaListLen(cas) == 2),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(nth(0, cas)), alSym("var")),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")),
										func() any {
											return xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))
										},
									)
								},
							)
						},
					)
				},
			)
			vn := func() any { if alTruthy(ceq) { return xaAirVOpArg1(nth(0, cas)) }; return nil }()
			kv := func() any { if alTruthy(ceq) { return xaAirVOpArg1(nth(1, cas)) }; return 0 }()
			holdsEq := alAnd(
				ceq,
				func() any {
					return alOr(
						alAnd(isT, func() any { return alEqual(cop, "l.eq") }),
						func() any {
							return alAnd(isF, func() any { return alEqual(cop, "l.ne") })
						},
					)
				},
			)
			holdsNe := alAnd(
				ceq,
				func() any {
					return alOr(
						alAnd(isF, func() any { return alEqual(cop, "l.eq") }),
						func() any {
							return alAnd(isT, func() any { return alEqual(cop, "l.ne") })
						},
					)
				},
			)
			em1 := func() any { if (alTruthy(holdsEq) && (!(alHas(eqM, vn)))) { return alPut(eqM, vn, kv) }; return eqM }()
			nm1 := func() any { if alTruthy(holdsNe) { return alPut(neM, alCat(vn, alCat(":", alStr(kv))), true) }; return neM }()
			return xaAirR4jtFacts(p, blocks, idom, predCnt, defM, instTgts, em1, nm1, alWrap((fuel - 1)))
		}
	}
}

// local
func xaAirR4jtPnames(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaAirR4jtPnames(alTail(ps), alPut(acc, xaAirVParamName(alHead(ps)), true))
	}
}

// local
func xaAirR4jtNoEsc(blocks []any, b int64, nb int64, jid int64, dset any) any {
	if (b >= nb) {
		return true
	} else if (b == jid) {
		return xaAirR4jtNoEsc(blocks, alWrap((b + 1)), nb, jid, dset)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		us := xaAirR4jtBlkVars(
			iv,
			0,
			alLen(iv),
			func() any { if (tm == nil) { return map[any]any{} }; return xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{}) }(),
		)
		if alTruthy(xaAirR4jtOverlapP(mapKeys(dset), us)) {
			return nil
		} else {
			return xaAirR4jtNoEsc(blocks, alWrap((b + 1)), nb, jid, dset)
		}
	}
}

// local
func xaAirR4jtBlkVars(iv []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirR4jtBlkVars(iv, alWrap((i + 1)), n, xaAirR4InstVars(alVecRef(iv, i), acc))
	}
}

// local
func xaAirR4jtOverlapP(ks any, m any) any {
	if (ks == nil) {
		return nil
	} else if alHas(m, alHead(ks)) {
		return true
	} else {
		return xaAirR4jtOverlapP(alTail(ks), m)
	}
}

// local
func xaAirR4jtMatchJoin(fn any, jblk any, jid int64, blocks []any, nb int64, instTgts any) any {
	iv := xaAirBlkInsts(jblk)
	tm := xaAirBlkTerm(jblk)
	jat := xaAirBlkAttrs(jblk)
	jps := xaAirBlkParams(jblk)
	if ((!(alLen(iv) == 1)) ||
		(tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(xaAirTermAttrs(tm) == nil)) ||
		alHas(instTgts, alStr(xaAirBlkName(jblk))) ||
		alTruthy(xaAirVHasAttrP(jat, "handler")) ||
		alTruthy(xaAirVHasAttrP(jat, "loop-header")) ||
		(xaListLen(jps) > 6)) {
		return nil
	} else {
		ci := alVecRef(iv, 0)
		cd := xaAirR4OneDst(ci)
		cas := xaAirInstArgs(ci)
		tas := xaAirTermArgs(tm)
		escD := func() any { if (cd == nil) { return map[any]any{} }; return alPut(xaAirR4jtPnames(jps, map[any]any{}), cd, true) }()
		if ((!(cd == nil)) &&
			(xaAirInstFacts(ci) == nil) &&
			alEqual(alStr(xaAirInstOp(ci)), "l.eq") &&
			(xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			(!(alHas(escD, xaAirVOpArg1(nth(0, cas))))) &&
			alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
			(xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), cd) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(!(alHas(xaAirR4CollectVarsOps(xaAirVOpArg2(nth(1, tas)), map[any]any{}), cd))) &&
			(!(alHas(xaAirR4CollectVarsOps(xaAirVOpArg2(nth(2, tas)), map[any]any{}), cd))) &&
			alTruthy(xaAirR4jtNoEsc(blocks, 0, nb, jid, escD)) &&
			alTruthy(xaAirR2uFactsCleanP(fn, blocks, escD))) {
			return []any{xaAirVOpArg1(nth(0, cas)), xaAirVOpArg1(nth(1, cas)), nth(1, tas), nth(2, tas), jps}
		} else {
			return nil
		}
	}
}

// local
func xaAirR4jtScan(fn any, blocks []any, b int64, nb int64, bi any, idom any, predCnt any, defM any, instTgts any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "jump"))) || (!(xaAirTermAttrs(tm) == nil))) {
			return xaAirR4jtScan(
				fn,
				blocks,
				alWrap((b + 1)),
				nb,
				bi,
				idom,
				predCnt,
				defM,
				instTgts,
				alCons(blk, acc),
				chg,
			)
		} else {
			bref := alHead(xaAirTermArgs(tm))
			jid := alGet(bi, alStr(xaAirVOpArg1(bref)))
			mj := func() any { if ((!(jid == nil)) && (!(jid == b))) { return xaAirR4jtMatchJoin(fn, alVecRef(blocks, jid), jid, blocks, nb, instTgts) }; return nil }()
			if (mj == nil) {
				return xaAirR4jtScan(
					fn,
					blocks,
					alWrap((b + 1)),
					nb,
					bi,
					idom,
					predCnt,
					defM,
					instTgts,
					alCons(blk, acc),
					chg,
				)
			} else {
				fs := xaAirR4jtFacts(b, blocks, idom, predCnt, defM, instTgts, map[any]any{}, map[any]any{}, 28)
				eqV := alGet(alHead(fs), nth(0, mj))
				isT := ((!(eqV == nil)) && alEqual(eqV, nth(1, mj)))
				isF := (((!(eqV == nil)) && (!(alEqual(eqV, nth(1, mj))))) ||
					alHas(alTail(fs), alCat(nth(0, mj), alCat(":", alStr(nth(1, mj))))))
				rawRef := func() any { if alTruthy(isT) { return nth(2, mj) }; return nth(3, mj) }()
				tid := alGet(bi, alStr(xaAirVOpArg1(rawRef)))
				tOk := ((!(tid == nil)) &&
					(!(alHas(instTgts, alStr(xaAirVOpArg1(rawRef))))) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, tid)), "handler")))) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, tid)), "loop-header")))))
				if ((!(alTruthy(isT) || alTruthy(isF))) || (!alTruthy(tOk))) {
					return xaAirR4jtScan(
						fn,
						blocks,
						alWrap((b + 1)),
						nb,
						bi,
						idom,
						predCnt,
						defM,
						instTgts,
						alCons(blk, acc),
						chg,
					)
				} else {
					pmap := xaAirR2jBindParams(nth(4, mj), xaAirVOpArg2(bref), map[any]any{})
					newRef := alHead(xaAirOptSubstOps([]any{rawRef}, pmap, nil))
					nbk := xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirBlkInsts(blk),
						xaAirMkTerm("jump", []any{newRef}, xaAirTermSrc(tm), nil),
						xaAirBlkAttrs(blk),
					)
					return xaAirR4jtScan(
						fn,
						blocks,
						alWrap((b + 1)),
						nb,
						bi,
						idom,
						predCnt,
						defM,
						instTgts,
						alCons(nbk, acc),
						true,
					)
				}
			}
		}
	}
}

// local
func xaAirR4jtRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if (nb < 4) {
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
				defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				r := xaAirR4jtScan(fn, blks, 0, nb, bi, idom, pc, defM, it, nil, nil)
				if (!alTruthy(alTail(r))) {
					return fn
				} else {
					return xaAirR4jtRounds(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alHead(r))), alWrap((rem - 1)))
				}
			}
		}
	}
}

// local
func xaAirR4jpRounds(fn any, seq int64, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if (nb < 4) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				hit := xaAirR4jpFind(fn, blks, 0, nb, bi, predsM, idom, it)
				if (hit == nil) {
					return fn
				} else {
					f1 := xaAirR4jpApply(fn, blks, nb, hit, seq)
					return xaAirR4jpRounds(xaAirR4jtRounds(f1, 8), alWrap((seq + 1)), alWrap((rem - 1)))
				}
			}
		}
	}
}

// Split a 1-inst `(l.eq x K)` + `br c T F` block `J(p0)` when EVERY predecessor `P` of `J` is `(jump (J arg))`
// with dominating `r4jt-facts` resolving `x == K` or `x != K`, `T` & `F` each have sole pred `J` with 0 params, and
// every use of `p0` lies in a block strictly dominated by `T` or `F` (eliminates duplicate `cons`/nil tag checks!).
// local
func xaAirR4sbPredsResolved(ps any, v any, k int64, jnm any, blocks []any, idom any, pc any, defM any, it any, acc any) any {
	if (ps == nil) {
		return alCons(true, acc)
	} else {
		p := alHead(ps)
		pblk := alVecRef(blocks, p)
		ptm := xaAirBlkTerm(pblk)
		if ((ptm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(ptm)), "jump"))) ||
			(!(xaAirTermAttrs(ptm) == nil))) {
			return alCons(nil, acc)
		} else {
			bref := alHead(xaAirTermArgs(ptm))
			fs := func() any { if alEqual(alStr(xaAirVOpArg1(bref)), jnm) { return xaAirR4jtFacts(p, blocks, idom, pc, defM, it, map[any]any{}, map[any]any{}, 24) }; return nil }()
			eqV := func() any { if (fs == nil) { return nil }; return alGet(alHead(fs), v) }()
			isT := ((!(eqV == nil)) && alEqual(eqV, k))
			isF := ((!(fs == nil)) &&
				(((!(eqV == nil)) && (!(alEqual(eqV, k)))) || alHas(alTail(fs), alCat(v, alCat(":", alStr(k))))))
			if (alTruthy(isT) || alTruthy(isF)) {
				return xaAirR4sbPredsResolved(
					alTail(ps),
					v,
					k,
					jnm,
					blocks,
					idom,
					pc,
					defM,
					it,
					alPut(acc, p, alCons(isT, xaAirVOpArg2(bref))),
				)
			} else {
				return alCons(nil, acc)
			}
		}
	}
}

// local
func xaAirR4sbUsesSplitOk(blocks []any, b int64, nb int64, jid int64, tid int64, fid int64, idom any, p0nm any) any {
	if (b >= nb) {
		return true
	} else if ((b == jid) || (!(alTruthy(xaAirR4jpUsesInP([]any{b}, blocks, p0nm))))) {
		return xaAirR4sbUsesSplitOk(blocks, alWrap((b + 1)), nb, jid, tid, fid, idom, p0nm)
	} else if (alTruthy(xaAirR1DomP(tid, b, idom, nb)) || alTruthy(xaAirR1DomP(fid, b, idom, nb))) {
		return xaAirR4sbUsesSplitOk(blocks, alWrap((b + 1)), nb, jid, tid, fid, idom, p0nm)
	} else {
		return nil
	}
}

// local
func xaAirR4sbPredsOk(ps any, jid int64, tid int64, fid int64, idom any, nb int64) any {
	if (ps == nil) {
		return true
	} else if ((alHead(ps) == jid) ||
		alTruthy(xaAirR1DomP(tid, alHead(ps), idom, nb)) ||
		alTruthy(xaAirR1DomP(fid, alHead(ps), idom, nb))) {
		return nil
	} else {
		return xaAirR4sbPredsOk(alTail(ps), jid, tid, fid, idom, nb)
	}
}

// local
func xaAirR4sbFind(fn any, blocks []any, jid int64, nb int64, bi any, predsM any, pc any, idom any, defM any, it any) any {
	if (jid >= nb) {
		return nil
	} else {
		jblk := alVecRef(blocks, jid)
		iv := xaAirBlkInsts(jblk)
		tm := xaAirBlkTerm(jblk)
		jps := xaAirBlkParams(jblk)
		jat := xaAirBlkAttrs(jblk)
		jnm := alStr(xaAirBlkName(jblk))
		ps := alGet(predsM, jid)
		if ((!(alLen(iv) == 1)) ||
			(tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaAirTermAttrs(tm) == nil)) ||
			(!(xaListLen(jps) == 1)) ||
			(ps == nil) ||
			alTruthy(xaAirVHasAttrP(jat, "handler")) ||
			alTruthy(xaAirVHasAttrP(jat, "loop-header")) ||
			alHas(it, jnm)) {
			return xaAirR4sbFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, pc, idom, defM, it)
		} else {
			ci := alVecRef(iv, 0)
			cd := xaAirR4OneDst(ci)
			cas := xaAirInstArgs(ci)
			tas := xaAirTermArgs(tm)
			p0 := alHead(jps)
			p0nm := xaAirVParamName(p0)
			if (!((!(cd == nil)) &&
				(xaAirInstFacts(ci) == nil) &&
				alEqual(alStr(xaAirInstOp(ci)), "l.eq") &&
				(xaListLen(cas) == 2) &&
				alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
				(!(alEqual(xaAirVOpArg1(nth(0, cas)), p0nm))) &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
				(xaListLen(tas) >= 3) &&
				alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, tas)), cd) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(1, tas)) == nil) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(2, tas)) == nil))) {
				return xaAirR4sbFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, pc, idom, defM, it)
			} else {
				tid := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
				fid := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
				if ((tid == nil) ||
					(fid == nil) ||
					(tid == fid) ||
					(tid == jid) ||
					(fid == jid) ||
					(!(alEqual(alGet(pc, tid), 1))) ||
					(!(alEqual(alGet(pc, fid), 1))) ||
					alHas(it, alStr(xaAirBlkName(alVecRef(blocks, tid)))) ||
					alHas(it, alStr(xaAirBlkName(alVecRef(blocks, fid)))) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, tid)), "handler")) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, fid)), "handler")) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, tid)), "loop-header")) ||
					alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, fid)), "loop-header")) ||
					pairp(xaAirBlkParams(alVecRef(blocks, tid))) ||
					pairp(xaAirBlkParams(alVecRef(blocks, fid))) ||
					(!(alTruthy(xaAirR4sbPredsOk(ps, jid, tid, fid, idom, nb)))) ||
					(!(alTruthy(xaAirR4jtNoEsc(blocks, 0, nb, jid, alPut(map[any]any{}, cd, true))))) ||
					(!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, alPut(alPut(map[any]any{}, p0nm, true), cd, true))))) ||
					(!(alTruthy(xaAirR4sbUsesSplitOk(blocks, 0, nb, jid, tid, fid, idom, p0nm))))) {
					return xaAirR4sbFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, pc, idom, defM, it)
				} else {
					pr := xaAirR4sbPredsResolved(
						ps,
						xaAirVOpArg1(nth(0, cas)),
						xaAirVOpArg1(nth(1, cas)),
						jnm,
						blocks,
						idom,
						pc,
						defM,
						it,
						map[any]any{},
					)
					if alTruthy(alHead(pr)) {
						return []any{jid, tid, fid, p0, alTail(pr)}
					} else {
						return xaAirR4sbFind(fn, blocks, alWrap((jid + 1)), nb, bi, predsM, pc, idom, defM, it)
					}
				}
			}
		}
	}
}

// local
func xaAirR4sbRwBlks(blocks []any, b int64, nb int64, tid int64, fid int64, tnm any, fnm any, idom any, p0nm any, pt any, pf any, p0ty any, pmap any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if alHas(pmap, b) {
			ent := alGet(pmap, b)
			tn := func() any { if alTruthy(alHead(ent)) { return tnm }; return fnm }()
			tm1 := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), tn, alTail(ent)}}, xaAirTermSrc(tm), nil)
			return xaAirR4sbRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				tid,
				fid,
				tnm,
				fnm,
				idom,
				p0nm,
				pt,
				pf,
				p0ty,
				pmap,
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					tm1,
					xaAirBlkAttrs(blk),
				), acc),
			)
		} else if (alTruthy(xaAirR1DomP(tid, b, idom, nb)) || alTruthy(xaAirR1DomP(fid, b, idom, nb))) {
			isT := xaAirR1DomP(tid, b, idom, nb)
			sm := alPut(map[any]any{}, p0nm, []any{alSym("var"), func() any { if alTruthy(isT) { return pt }; return pf }()})
			ps1 := func() any {
				if (b == tid) {
					return []any{[]any{pt, p0ty}}
				} else if (b == fid) {
					return []any{[]any{pf, p0ty}}
				} else {
					return xaAirBlkParams(blk)
				}
			}()
			iv1 := xaAirR2rlSubInsts(xaAirBlkInsts(blk), sm)
			tm1 := func() any {
				if (tm == nil) {
					return nil
				} else {
					return xaAirMkTerm(
						xaAirTermOp(tm),
						xaAirOptSubstOps(xaAirTermArgs(tm), sm, nil),
						xaAirTermSrc(tm),
						xaAirTermAttrs(tm),
					)
				}
			}()
			return xaAirR4sbRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				tid,
				fid,
				tnm,
				fnm,
				idom,
				p0nm,
				pt,
				pf,
				p0ty,
				pmap,
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc),
			)
		} else {
			return xaAirR4sbRwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				tid,
				fid,
				tnm,
				fnm,
				idom,
				p0nm,
				pt,
				pf,
				p0ty,
				pmap,
				alCons(blk, acc),
			)
		}
	}
}

// local
func xaAirR4sbRounds(fn any, seq int64, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if (nb < 4) {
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
				pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
				defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				hit := xaAirR4sbFind(fn, blks, 0, nb, bi, predsM, pc, idom, defM, it)
				if (hit == nil) {
					return fn
				} else {
					tid := nth(1, hit)
					fid := nth(2, hit)
					p0 := nth(3, hit)
					p0nm := xaAirVParamName(p0)
					p0ty := xaAirVParamType(p0)
					tnm := alStr(xaAirBlkName(alVecRef(blks, tid)))
					fnm := alStr(xaAirBlkName(alVecRef(blks, fid)))
					pt := xaAirOptLoopFreshBlk("_r4sbt_", "", seq, vt, map[any]any{})
					pf := xaAirOptLoopFreshBlk("_r4sbf_", "", seq, vt, alPut(map[any]any{}, pt, true))
					b1 := xaAirR4sbRwBlks(blks, 0, nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, nth(4, hit), nil)
					return xaAirR4sbRounds(
						xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1)),
						alWrap((seq + 1)),
						alWrap((rem - 1)),
					)
				}
			}
		}
	}
}

func xaAirOptR4PushJparamFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f1 := xaAirR4jpRounds(fn, 0, 32)
		f1b := func() any { if alEq(f1, fn) { return fn }; return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirR4jtRounds(f1, 8))) }()
		f2 := func() any { if alEq(f1b, fn) { return fn }; return xaAirR4sbRounds(f1b, 0, 12) }()
		if alEq(f2, fn) {
			return fn
		} else {
			return xaAirOptLFnCore(xaAirOptLCfgDce(f2))
		}
	}
}

// Collect reachable subgraph from `base-id`, verifying <= 36 blocks, <= 110 insts, zero user calls,
// no reach back to `0` or `rec-id`, no handlers, no `inst-tgts`, and matching `nrets` on every `ret`.
// local
func xaAirR4mlScanBase(wl any, recId int64, nrets int64, blocks []any, bi any, instTgts any, bset any, icnt int64) any {
	if (wl == nil) {
		return []any{true, bset}
	} else {
		b := alHead(wl)
		if ((b == 0) || (b == recId)) {
			return []any{nil, bset}
		} else if alHas(bset, b) {
			return xaAirR4mlScanBase(alTail(wl), recId, nrets, blocks, bi, instTgts, bset, icnt)
		} else if (alLen(bset) >= 36) {
			return []any{nil, bset}
		} else {
			blk := alVecRef(blocks, b)
			iv := xaAirBlkInsts(blk)
			tm := xaAirBlkTerm(blk)
			ic1 := alWrap((icnt + alLen(iv)))
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			if ((ic1 > 110) ||
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
				alHas(instTgts, alStr(xaAirBlkName(blk))) ||
				(!(alTruthy(xaAirR4mlInstsOk(iv, 0, alLen(iv))))) ||
				(tm == nil) ||
				alEqual(top, "tailcall") ||
				alEqual(top, "tailcall.ind") ||
				alTruthy(xaAirR4spHasSwarmP(xaAirTermArgs(tm))) ||
				(alEqual(top, "ret") && (!(xaListLen(xaAirTermArgs(tm)) == nrets)))) {
				return []any{nil, bset}
			} else {
				tgs := xaAirR2eqTargs(xaAirTermArgs(tm), bi, nil)
				return xaAirR4mlScanBase(
					xaRevPrepend(tgs, alTail(wl)),
					recId,
					nrets,
					blocks,
					bi,
					instTgts,
					alPut(bset, b, true),
					ic1,
				)
			}
		}
	}
}

// local
func xaAirR4mlInstsOk(iv []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.ind")) {
			return nil
		} else {
			return xaAirR4mlInstsOk(iv, alWrap((i + 1)), n)
		}
	}
}

// Match entry block `b0`: `(= (vb i64) (l.val.bits p_k))` + `(= (c b1) (l.eq vb (i K)))` + `(br c base rec)` (or vice versa).
// local
func xaAirR4mlMatchEntry(fn any, blocks []any, bi any, instTgts any) any {
	b0 := alVecRef(blocks, 0)
	iv := xaAirBlkInsts(b0)
	tm := xaAirBlkTerm(b0)
	ps := xaAirBlkParams(b0)
	nrets := xaListLen(xaAirFnRets(fn))
	if ((!(alLen(iv) == 2)) ||
		(tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(xaAirTermAttrs(tm) == nil)) ||
		(nrets < 2)) {
		return nil
	} else {
		i0 := alVecRef(iv, 0)
		i1 := alVecRef(iv, 1)
		tas := xaAirTermArgs(tm)
		d0 := xaAirR4OneDst(i0)
		d1 := xaAirR4OneDst(i1)
		if ((!(d0 == nil)) &&
			(!(d1 == nil)) &&
			(xaAirInstFacts(i0) == nil) &&
			(xaAirInstFacts(i1) == nil) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
			alEqual(alStr(xaAirInstOp(i1)), "l.eq") &&
			(xaListLen(xaAirInstArgs(i0)) == 1) &&
			alEq(xaAirVOpTag(alHead(xaAirInstArgs(i0))), alSym("var")) &&
			(xaListLen(xaAirInstArgs(i1)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(i1))), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(i1))), d0) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(i1))), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, xaAirInstArgs(i1))))) &&
			(xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), d1) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil)) {
			pnm := xaAirVOpArg1(alHead(xaAirInstArgs(i0)))
			pidx := xaAirR4spFindIvPos(ps, pnm, 0)
			kval := xaAirVOpArg1(nth(1, xaAirInstArgs(i1)))
			tid := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			fid := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			if ((pidx < 0) || (tid == nil) || (fid == nil) || (tid == fid) || (tid == 0) || (fid == 0)) {
				return nil
			} else {
				sb := xaAirR4mlScanBase([]any{tid}, fid, nrets, blocks, bi, instTgts, map[any]any{}, 0)
				if (alTruthy(nth(0, sb)) &&
					(alLen(nth(1, sb)) > 0) &&
					(!(alTruthy(xaAirR4jpUsesInP(mapKeys(nth(1, sb)), blocks, d1))))) {
					return []any{pidx, kval, tid, fid, nth(1, sb), d0}
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Accept ONLY `nil`, `("abi" ...)`, or `("mv-exact" ...)` calling-convention attrs on self-recursive `call`
// (fail-closed on any unwind/EH/handler/unknown call-site attribute!).
// local
func xaAirR4mlCallAttrsOk(attrs any) any {
	if (attrs == nil) {
		return true
	} else if (pairp(alHead(attrs)) &&
		(alEqual(alStr(alHead(alHead(attrs))), "abi") ||
			alEqual(alStr(alHead(alHead(attrs))), "mv-exact"))) {
		return xaAirR4mlCallAttrsOk(alTail(attrs))
	} else {
		return nil
	}
}

// Find a self-recursive `call` instruction in `rec-id` matching `fname` with exact arity `np`, `nrets` dsts, and no EH attrs.
// local
func xaAirR4mlFindCall(iv []any, i int64, n int64, fname any, np int64, nrets int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call") &&
			(xaListLen(xaAirInstDsts(ins)) == nrets) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname) &&
			(xaListLen(alTail(as)) == np) &&
			(xaAirInstFacts(ins) == nil) &&
			alTruthy(xaAirR4mlCallAttrsOk(xaAirInstAttrs(ins)))) {
			return alCons(i, ins)
		} else {
			return xaAirR4mlFindCall(iv, alWrap((i + 1)), n, fname, np, nrets)
		}
	}
}

// Clone all blocks in `bbids` with renamed defs/blocks, substituting entry params -> `cargs` and `d0 -> vb-nm`,
// and rewriting every `(ret vs...)` to `(jump cont-nm vs...)`.
// local
func xaAirR4mlCloneBlks(bbids any, blocks []any, vren any, bsetN any, sfx any, pmap any, contNm any, acc any) any {
	if (bbids == nil) {
		return reverse(acc)
	} else {
		b := alHead(bbids)
		blk := alVecRef(blocks, b)
		bnm := alCat(alStr(xaAirBlkName(blk)), sfx)
		ps1 := xaAirR4mlRenParams(xaAirBlkParams(blk), vren, nil)
		iv0 := xaAirR2uRenInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			vren,
			bsetN,
			"",
			"",
			sfx,
			nil,
		)
		iv1 := xaAirR2rlSubInsts(iv0, pmap)
		tm := xaAirBlkTerm(blk)
		top := alStr(xaAirTermOp(tm))
		targs1 := xaAirOptSubstOps(xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil), pmap, nil)
		tm1 := func() any { if alEqual(top, "ret") { return xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), contNm, targs1}}, nil, nil) }; return xaAirMkTerm(top, targs1, xaAirTermSrc(tm), xaAirTermAttrs(tm)) }()
		return xaAirR4mlCloneBlks(
			alTail(bbids),
			blocks,
			vren,
			bsetN,
			sfx,
			pmap,
			contNm,
			alCons(xaAirMkBlk(-1, bnm, ps1, iv1, tm1, xaAirR2uStripLh(xaAirBlkAttrs(blk), nil)), acc),
		)
	}
}

// local
func xaAirR4mlRenParams(ps any, vren any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		nnm := func() any { if alHas(vren, nm) { return alGet(vren, nm) }; return nm }()
		return xaAirR4mlRenParams(
			alTail(ps),
			vren,
			alCons(func() any { if (xaListLen(p) >= 3) { return []any{nnm, nth(1, p), nth(2, p)} }; return []any{nnm, nth(1, p)} }(), acc),
		)
	}
}

// local
func xaAirR4mlMkFreshDsts(dsts any, vt any, taken any, k int64, dsAcc any, vsAcc any) any {
	if (dsts == nil) {
		return []any{reverse(dsAcc), reverse(vsAcc), taken}
	} else {
		d := alHead(dsts)
		ty := xaAirVDstType(d)
		nm := xaAirOptLoopFreshBlk("_r4mr_", "", k, vt, taken)
		return xaAirR4mlMkFreshDsts(
			alTail(dsts),
			vt,
			alPut(taken, nm, true),
			alWrap((k + 1)),
			alCons([]any{nm, ty}, dsAcc),
			alCons([]any{alSym("var"), nm}, vsAcc),
		)
	}
}

func xaAirOptR4RecMvLeafFn(fn any) any {
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		alTruthy(xaAirVHasAttrP(at, "ffi-export")) ||
		(!(alTruthy(xaAirVHasAttrP(at, "closed-world")) || alTruthy(xaAirVHasAttrP(at, "mod-local"))))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blocks, 0, nb))))) {
			return fn
		} else {
			it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			spec := xaAirR4mlMatchEntry(fn, blocks, bi, it)
			if (spec == nil) {
				return fn
			} else {
				pidx := nth(0, spec)
				kval := nth(1, spec)
				baseId := nth(2, spec)
				recId := nth(3, spec)
				bset := nth(4, spec)
				d0Nm := nth(5, spec)
				bbids := mapKeys(bset)
				rblk := alVecRef(blocks, recId)
				riv := xaAirBlkInsts(rblk)
				hit := xaAirR4mlFindCall(
					riv,
					0,
					alLen(riv),
					alStr(xaAirFnName(fn)),
					xaListLen(xaAirFnParams(fn)),
					xaListLen(xaAirFnRets(fn)),
				)
				if (hit == nil) {
					return fn
				} else {
					idx := alHead(hit)
					cins := alTail(hit)
					cargs := alTail(xaAirInstArgs(cins))
					ds := xaAirR2eqDset(bbids, blocks, map[any]any{}, map[any]any{})
					dset := alHead(ds)
					bsetN := alTail(ds)
					pmap0 := xaAirR2jBindParams(xaAirBlkParams(alVecRef(blocks, 0)), cargs, map[any]any{})
					if ((!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, dset)))) ||
						(!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, pmap0))))) {
						return fn
					} else {
						sfx := xaAirR2PickSfx("_r4ml", mapKeys(dset), mapKeys(bsetN), vt, bi, 0)
						vren := xaAirR2uBuildVren(mapKeys(dset), sfx, map[any]any{})
						vbNm := xaAirOptLoopFreshBlk("_r4mb_", "", 0, vt, map[any]any{})
						cmpNm := xaAirOptLoopFreshBlk("_r4mc_", "", 0, vt, alPut(map[any]any{}, vbNm, true))
						slowNm := xaAirOptLoopFreshBlk("r4ml_sl_", "", 0, bi, map[any]any{})
						contNm := xaAirOptLoopFreshBlk("r4ml_ct_", "", 0, bi, alPut(map[any]any{}, slowNm, true))
						pmap := alPut(pmap0, d0Nm, []any{alSym("var"), vbNm})
						preIs := reverse(xaAirOptGvnPrefix(riv, 0, idx, nil))
						chkIs := []any{
							xaAirMkInst([]any{[]any{vbNm, "i64"}}, "l.val.bits", []any{nth(pidx, cargs)}, nil, nil, nil),
							xaAirMkInst(
								[]any{[]any{cmpNm, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), vbNm}, []any{alSym("imm-i"), kval}},
								nil,
								nil,
								nil,
							),
						}
						nbHead := xaAirMkBlk(
							recId,
							xaAirBlkName(rblk),
							xaAirBlkParams(rblk),
							xaAirListToVec(xaAppendFast(preIs, chkIs)),
							xaAirMkTerm(
								"br",
								[]any{
									[]any{alSym("var"), cmpNm},
									[]any{alSym("blk-ref"), alCat(alStr(xaAirBlkName(alVecRef(blocks, baseId))), sfx), nil},
									[]any{alSym("blk-ref"), slowNm, nil},
								},
								nil,
								nil,
							),
							xaAirBlkAttrs(rblk),
						)
						postIs := xaAirR1VecSlice(riv, alWrap((idx + 1)), alLen(riv), nil)
						nbCont := xaAirMkBlk(
							-1,
							contNm,
							xaAirInstDsts(cins),
							postIs,
							xaAirBlkTerm(rblk),
							xaAirR2uStripLh(xaAirBlkAttrs(rblk), nil),
						)
						fd := xaAirR4mlMkFreshDsts(
							xaAirInstDsts(cins),
							vt,
							alPut(alPut(map[any]any{}, vbNm, true), cmpNm, true),
							0,
							nil,
							nil,
						)
						cins2 := xaAirMkInst(
							nth(0, fd),
							xaAirInstOp(cins),
							xaAirInstArgs(cins),
							nil,
							xaAirInstSrc(cins),
							xaAirInstAttrs(cins),
						)
						nbSlow := xaAirMkBlk(
							-1,
							slowNm,
							nil,
							xaAirListToVec([]any{cins2}),
							xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), contNm, nth(1, fd)}}, nil, nil),
							nil,
						)
						clones := xaAirR4mlCloneBlks(bbids, blocks, vren, bsetN, sfx, pmap, contNm, nil)
						b1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, recId, nbHead), nil)
						b2 := xaAirOptLAppendBlks(b1, 0, nb, xaAppendFast(clones, []any{nbSlow, nbCont}), nil)
						return xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2))
					}
				}
			}
		}
	}
}

// Classify signed range width (in bits of magnitude) ONLY for `i64` values:
//   `sext` of `i32`/`i16`/`i8` -> 32; `add`/`sub` -> max+1; `sdiv` -> w0+1 (sound even for `INT_MIN / -1`!).
// Any `i64` value with width `<= 58` guarantees `(x << 3) >> 3 == x` with ZERO overflow!
// local
func xaAirR4s3ScanInst(vt any, iv []any, i int64, n int64, bw any, shM any, asM any) any {
	if (i >= n) {
		return []any{bw, shM, asM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		isI64 := ((!(d == nil)) && alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64"))
		if (!alTruthy(isI64)) {
			return xaAirR4s3ScanInst(vt, iv, alWrap((i + 1)), n, bw, shM, asM)
		} else {
			w := func() any {
				if (alEqual(op, "l.sext") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
					alTruthy(func() any {
						sty := alStr(xaAirVOpType(nth(1, as), vt))
						return (alEqual(sty, "i32") || alEqual(sty, "i16") || alEqual(sty, "i8") || alEqual(sty, "b1"))
					}())) {
					return 32
				} else if (alEqual(op, "l.sar") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
					k := xaAirVOpArg1(nth(1, as))
					w0 := xaAirR4s3OpW(nth(0, as), bw)
					if ((k < 0) || (k >= 64)) {
						return 0
					} else if (k >= 32) {
						return 32
					} else if ((w0 > 0) && (k > 0)) {
						if (w0 > k) {
							return alWrap((w0 - k))
						} else {
							return 1
						}
					} else if (k >= 6) {
						return alWrap((64 - k))
					} else {
						return 0
					}
				} else if (alEqual(op, "l.shl") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
					k := xaAirVOpArg1(nth(1, as))
					w0 := xaAirR4s3OpW(nth(0, as), bw)
					if ((w0 > 0) && (k >= 0) && (k < 64) && (alWrap((w0 + k)) <= 58)) {
						return alWrap((w0 + k))
					} else {
						return 0
					}
				} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
					w0 := xaAirR4s3OpW(nth(0, as), bw)
					w1 := xaAirR4s3OpW(nth(1, as), bw)
					mx := func() any { if (w0 > w1) { return w0 }; return w1 }()
					if ((w0 > 0) && (w1 > 0) && (mx < 56)) {
						return alWrap((mx + 1))
					} else {
						return 0
					}
				} else if (alEqual(op, "l.sdiv") && (xaListLen(as) == 2)) {
					w0 := xaAirR4s3OpW(nth(0, as), bw)
					if ((w0 > 0) && (w0 <= 55)) {
						return alWrap((w0 + 1))
					} else {
						return 0
					}
				} else {
					return 0
				}
			}()
			bw1 := func() any { if (w > 0) { return alPut(bw, d, w) }; return bw }()
			sh1 := func() any {
				if (alEqual(op, "l.shl") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
					return alPut(shM, d, alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as))))
				} else {
					return shM
				}
			}()
			as1 := func() any { if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) { return alPut(asM, d, []any{op, nth(0, as), nth(1, as)}) }; return asM }()
			return xaAirR4s3ScanInst(vt, iv, alWrap((i + 1)), n, bw1, sh1, as1)
		}
	}
}

// local
func xaAirR4s3OpW(op any, bw any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		w := alGet(bw, xaAirVOpArg1(op))
		if (w == nil) {
			return 0
		} else {
			return w
		}
	} else if alEq(tg, alSym("imm-i")) {
		v := xaAirVOpArg1(op)
		if (alTruthy(xaAirS3FixnumP(v)) && (v >= -2147483648) && (v <= 2147483647)) {
			return 32
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// local
func xaAirR4s3PropEdge(ps any, args any, bw any, pm any) any {
	if ((ps == nil) || (args == nil)) {
		return pm
	} else {
		nm := xaAirVParamName(alHead(ps))
		w := xaAirR4s3OpW(alHead(args), bw)
		old := alGet(pm, nm)
		nw := func() any {
			if (w <= 0) {
				return -1
			} else if (old == nil) {
				return w
			} else if (old < 0) {
				return -1
			} else if (w > old) {
				return w
			} else {
				return old
			}
		}()
		return xaAirR4s3PropEdge(alTail(ps), alTail(args), bw, alPut(pm, nm, nw))
	}
}

// local
func xaAirR4s3PropOps(ops any, blocks []any, bi any, bw any, pm any) any {
	if (ops == nil) {
		return pm
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("blk-ref")) {
			tid := alGet(bi, alStr(xaAirVOpArg1(a)))
			return xaAirR4s3PropOps(
				alTail(ops),
				blocks,
				bi,
				bw,
				func() any { if (tid == nil) { return pm }; return xaAirR4s3PropEdge(xaAirBlkParams(alVecRef(blocks, tid)), xaAirVOpArg2(a), bw, pm) }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR4s3PropOps(alCons(nth(2, a), alTail(ops)), blocks, bi, bw, pm)
		} else {
			return xaAirR4s3PropOps(alTail(ops), blocks, bi, bw, pm)
		}
	}
}

// local
func xaAirR4s3AllPredsSeen(ps any, seen any) any {
	if (ps == nil) {
		return true
	} else if alHas(seen, alHead(ps)) {
		return xaAirR4s3AllPredsSeen(alTail(ps), seen)
	} else {
		return nil
	}
}

// local
func xaAirR4s3MergeBlkPs(ps any, pm any, bw any) any {
	if (ps == nil) {
		return bw
	} else {
		k := xaAirVParamName(alHead(ps))
		ty := alStr(xaAirVParamType(alHead(ps)))
		w := alGet(pm, k)
		return xaAirR4s3MergeBlkPs(
			alTail(ps),
			pm,
			func() any { if (alEqual(ty, "i64") && (!(w == nil)) && (w > 0)) { return alPut(bw, k, w) }; return bw }(),
		)
	}
}

// local
func xaAirR4s3ScanRpo(rpo any, blocks []any, vt any, bi any, predsM any, it any, seen any, bw any, shM any, asM any, pm any) any {
	if (rpo == nil) {
		return []any{bw, shM, asM}
	} else {
		bid := alHead(rpo)
		blk := alVecRef(blocks, bid)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		ps := xaAirBlkParams(blk)
		bw0 := func() any {
			if (pairp(ps) &&
				(bid > 0) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
				(!(alHas(it, alStr(xaAirBlkName(blk))))) &&
				alTruthy(xaAirR4s3AllPredsSeen(alGet(predsM, bid), seen))) {
				return xaAirR4s3MergeBlkPs(ps, pm, bw)
			} else {
				return bw
			}
		}()
		r := xaAirR4s3ScanInst(vt, iv, 0, alLen(iv), bw0, shM, asM)
		pm1 := func() any { if (tm == nil) { return pm }; return xaAirR4s3PropOps(xaAirTermArgs(tm), blocks, bi, nth(0, r), pm) }()
		return xaAirR4s3ScanRpo(
			alTail(rpo),
			blocks,
			vt,
			bi,
			predsM,
			it,
			alPut(seen, bid, true),
			nth(0, r),
			nth(1, r),
			nth(2, r),
			pm1,
		)
	}
}

// Rewrite exact `i64` `(l.sar x (i 3))` in one block using proven range widths `bw`, `sh-m`, `as-m`.
// local
func xaAirR4s3RwInsts(iv []any, i int64, n int64, bw any, shM any, asM any, vt any, taken any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			taken,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (!(alEqual(op, "l.sar") &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3))) {
			return xaAirR4s3RwInsts(iv, alWrap((i + 1)), n, bw, shM, asM, vt, taken, alCons(ins, acc), chg)
		} else {
			x := xaAirVOpArg1(nth(0, as))
			sh := alGet(shM, x)
			a3 := alGet(asM, x)
			if ((!(sh == nil)) &&
				(alTail(sh) == 3) &&
				alTruthy(func() any {
					wy := alGet(bw, alHead(sh))
					return ((!(wy == nil)) && (wy <= 58))
				}())) {
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					"l.add",
					[]any{[]any{alSym("var"), alHead(sh)}, []any{alSym("imm-i"), 0}},
					nil,
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaAirR4s3RwInsts(iv, alWrap((i + 1)), n, bw, shM, asM, vt, taken, alCons(ni, acc), true)
			} else if ((!(a3 == nil)) &&
				alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(2, a3)), alSym("var")) &&
				alTruthy(func() any {
					s0 := alGet(shM, xaAirVOpArg1(nth(1, a3)))
					s1 := alGet(shM, xaAirVOpArg1(nth(2, a3)))
					return alAnd(
						(!(s0 == nil)),
						func() any {
							return alAnd(
								(!(s1 == nil)),
								func() any {
									return alAnd(
										(alTail(s0) == 3),
										func() any {
											return alAnd(
												(alTail(s1) == 3),
												func() any {
													return func() any {
														w0 := alGet(bw, alHead(s0))
														w1 := alGet(bw, alHead(s1))
														return ((!(w0 == nil)) && (!(w1 == nil)) && (w0 <= 57) && (w1 <= 57))
													}()
												},
											)
										},
									)
								},
							)
						},
					)
				}())) {
				s0 := alGet(shM, xaAirVOpArg1(nth(1, a3)))
				s1 := alGet(shM, xaAirVOpArg1(nth(2, a3)))
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					nth(0, a3),
					[]any{[]any{alSym("var"), alHead(s0)}, []any{alSym("var"), alHead(s1)}},
					nil,
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaAirR4s3RwInsts(iv, alWrap((i + 1)), n, bw, shM, asM, vt, taken, alCons(ni, acc), true)
			} else if ((!(a3 == nil)) &&
				alEqual(nth(0, a3), "l.add") &&
				alTruthy(func() any {
					p0 := nth(1, a3)
					p1 := nth(2, a3)
					vop := func() any {
						if (alEq(xaAirVOpTag(p0), alSym("var")) && alEq(xaAirVOpTag(p1), alSym("imm-i"))) {
							return p0
						} else if (alEq(xaAirVOpTag(p1), alSym("var")) && alEq(xaAirVOpTag(p0), alSym("imm-i"))) {
							return p1
						} else {
							return nil
						}
					}()
					iop := func() any { if (vop == nil) { return nil }; return func() any { if alEq(vop, p0) { return p1 }; return p0 }() }()
					sv := func() any { if (vop == nil) { return nil }; return alGet(shM, xaAirVOpArg1(vop)) }()
					cv := func() any { if (iop == nil) { return 1 }; return xaAirVOpArg1(iop) }()
					return alAnd(
						(!(sv == nil)),
						func() any {
							return alAnd(
								(alTail(sv) >= 4),
								func() any {
									return alAnd(
										(alTail(sv) <= 28),
										func() any {
											return alAnd(
												func() any {
													wy := alGet(bw, alHead(sv))
													return ((!(wy == nil)) && (wy <= 32))
												}(),
												func() any {
													return alAnd(
														xaAirS3FixnumP(cv),
														func() any {
															return ((cv >= -1073741824) && (cv <= 1073741824) && ((cv & 7) == 0))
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
				p0 := nth(1, a3)
				p1 := nth(2, a3)
				vop := func() any { if alEq(xaAirVOpTag(p0), alSym("var")) { return p0 }; return p1 }()
				iop := func() any { if alEq(vop, p0) { return p1 }; return p0 }()
				sv := alGet(shM, xaAirVOpArg1(vop))
				cv := alDiv(xaAirVOpArg1(iop), 8)
				tnm := xaAirOptLoopFreshBlk("_r4s3_", "", i, vt, taken)
				ish := xaAirMkInst(
					[]any{[]any{tnm, "i64"}},
					"l.shl",
					[]any{[]any{alSym("var"), alHead(sv)}, []any{alSym("imm-i"), alWrap((alTail(sv) - 3))}},
					nil,
					nil,
					nil,
				)
				iad := xaAirMkInst(
					xaAirInstDsts(ins),
					"l.add",
					[]any{[]any{alSym("var"), tnm}, []any{alSym("imm-i"), cv}},
					nil,
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaAirR4s3RwInsts(
					iv,
					alWrap((i + 1)),
					n,
					bw,
					shM,
					asM,
					vt,
					alPut(taken, tnm, true),
					alCons(iad, alCons(ish, acc)),
					true,
				)
			} else {
				return xaAirR4s3RwInsts(iv, alWrap((i + 1)), n, bw, shM, asM, vt, taken, alCons(ins, acc), chg)
			}
		}
	}
}

// local
func xaAirR4s3RwBlks(blocks []any, b int64, nb int64, bw any, shM any, asM any, vt any, taken any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR4s3RwInsts(iv, 0, alLen(iv), bw, shM, asM, vt, taken, nil, nil)
		if alTruthy(nth(2, r)) {
			return xaAirR4s3RwBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				bw,
				shM,
				asM,
				vt,
				nth(1, r),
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
			return xaAirR4s3RwBlks(blocks, alWrap((b + 1)), nb, bw, shM, asM, vt, nth(1, r), alCons(blk, acc), chg)
		}
	}
}

func xaAirOptR4I32Sar3Fn(fn any) any {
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
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				sc := xaAirR4s3ScanRpo(
					rpo,
					blks,
					vt,
					bi,
					predsM,
					it,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				r := xaAirR4s3RwBlks(blks, 0, nb, nth(0, sc), nth(1, sc), nth(2, sc), vt, map[any]any{}, nil, nil)
				if alTruthy(alTail(r)) {
					return xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r)))
				} else {
					return fn
				}
			}
		}
	}
}

// Scan all blocks for `p=(l.alloc 24 6152)`, `(l.store val p 8 a)`, `(l.store val p 16 b)`, `v=(l.tag p 1)`
// plus collect use counts (`uc-m`) and store-bases (`sb-m`) to verify `p` never escapes and `v` is never mutated.
// local
func xaAirR4scCountOps(ops any, m any) any {
	return xaAirR4scCountWl(ops, nil, m)
}

// local
func xaAirR4scCountWl(ops any, wl any, m any) any {
	if (ops == nil) {
		if (wl == nil) {
			return m
		} else {
			return xaAirR4scCountWl(alHead(wl), alTail(wl), m)
		}
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			v := xaAirVOpArg1(a)
			c := alGet(m, v)
			return xaAirR4scCountWl(
				alTail(ops),
				wl,
				alPut(m, v, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR4scCountWl(xaAirVOpArg2(a), alCons(alTail(ops), wl), m)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR4scCountWl([]any{nth(2, a)}, alCons(alTail(ops), wl), m)
		} else {
			return xaAirR4scCountWl(alTail(ops), wl, m)
		}
	}
}

// Collect `uc-m`, `cm`, `st-bases` (all store base vars), `has-impure` (any call/storex/atomic/wb/v.store),
// `esc-v` (any var used outside `l.load val v 7/15`, `l.val.bits v`, or `ret`), and `vb-of` (`l.val.bits` dst -> src).
// local
func xaAirR4scMarkAllOps(ops any, wl any, m any) any {
	if (ops == nil) {
		if (wl == nil) {
			return m
		} else {
			return xaAirR4scMarkAllOps(alHead(wl), alTail(wl), m)
		}
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			return xaAirR4scMarkAllOps(alTail(ops), wl, alPut(m, xaAirVOpArg1(a), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR4scMarkAllOps(xaAirVOpArg2(a), alCons(alTail(ops), wl), m)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR4scMarkAllOps([]any{nth(2, a)}, alCons(alTail(ops), wl), m)
		} else {
			return xaAirR4scMarkAllOps(alTail(ops), wl, m)
		}
	}
}

// local
func xaAirR4scSafeVUseP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	return ((alEqual(op, "l.load") &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "val") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			(alEqual(xaAirVOpArg1(nth(2, as)), 7) || alEqual(xaAirVOpArg1(nth(2, as)), 15))) ||
		(alEqual(op, "l.val.bits") &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var"))))
}

// local
func xaAirR4scSafeVbUseP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	return ((alEqual(op, "l.and") || alEqual(op, "l.eq")) &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(nth(1, as)), 7))
}

// Strict fail-closed allowlist of pure non-writing AIR-L ops for R4-8 Rule 2 (`l.store` is separately constrained
// by `all-init-stores-p` to fresh `uc[p]==3` cons initialization stores only!).
// local
func xaAirR4scPureOpP(op string) any {
	return (alEqual(op, "l.alloc") ||
		alEqual(op, "l.load") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.tag") ||
		alEqual(op, "l.untag") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "h.const") ||
		alEqual(op, "l.select") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge"))
}

// local
func xaAirR4scScanIv(iv []any, i int64, n int64, b int64, ucM any, stM any, impure any, cm any, escV any, vbOf any, escVb any) any {
	if (i >= n) {
		return []any{ucM, stM, impure, cm, escV, vbOf, escVb}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		uc1 := xaAirR4scCountOps(as, ucM)
		okInitSt := (alEqual(op, "l.store") &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")))
		imp1 := alOr(impure, func() any { return (!(alTruthy(okInitSt) || alTruthy(xaAirR4scPureOpP(op)))) })
		st1 := func() any { if alTruthy(okInitSt) { return alPut(stM, xaAirVOpArg1(nth(1, as)), true) }; return stM }()
		esc1 := func() any { if alTruthy(xaAirR4scSafeVUseP(ins)) { return escV }; return xaAirR4scMarkAllOps(as, nil, escV) }()
		vb1 := func() any {
			if (alEqual(op, "l.val.bits") &&
				(!(d == nil)) &&
				(xaAirInstAttrs(ins) == nil) &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				return alPut(vbOf, d, xaAirVOpArg1(alHead(as)))
			} else {
				return vbOf
			}
		}()
		evb1 := func() any { if alTruthy(xaAirR4scSafeVbUseP(ins)) { return escVb }; return xaAirR4scMarkAllOps(as, nil, escVb) }()
		cm1 := func() any {
			if ((alWrap((i + 4)) <= n) &&
				alEqual(op, "l.alloc") &&
				(xaAirInstAttrs(ins) == nil) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), 24) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 6152)) {
				p := d
				s1 := alVecRef(iv, alWrap((i + 1)))
				s2 := alVecRef(iv, alWrap((i + 2)))
				tg := alVecRef(iv, alWrap((i + 3)))
				a1 := xaAirInstArgs(s1)
				a2 := xaAirInstArgs(s2)
				at := xaAirInstArgs(tg)
				v := xaAirR4OneDst(tg)
				if ((!(p == nil)) &&
					(!(v == nil)) &&
					(xaAirInstFacts(tg) == nil) &&
					(xaAirInstAttrs(s1) == nil) &&
					(xaAirInstAttrs(s2) == nil) &&
					(xaAirInstAttrs(tg) == nil) &&
					alEqual(alStr(xaAirInstOp(s1)), "l.store") &&
					(xaListLen(a1) == 4) &&
					alEq(xaAirVOpTag(nth(0, a1)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, a1))), "val") &&
					alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a1)), p) &&
					alEq(xaAirVOpTag(nth(2, a1)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, a1)), 8) &&
					alEqual(alStr(xaAirInstOp(s2)), "l.store") &&
					(xaListLen(a2) == 4) &&
					alEq(xaAirVOpTag(nth(0, a2)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, a2))), "val") &&
					alEq(xaAirVOpTag(nth(1, a2)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a2)), p) &&
					alEq(xaAirVOpTag(nth(2, a2)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, a2)), 16) &&
					alEqual(alStr(xaAirInstOp(tg)), "l.tag") &&
					(xaListLen(at) == 2) &&
					alEq(xaAirVOpTag(nth(0, at)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, at)), p) &&
					alEq(xaAirVOpTag(nth(1, at)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, at)), 1)) {
					return alPut(cm, v, []any{b, p, nth(3, a1), nth(3, a2)})
				} else {
					return cm
				}
			} else {
				return cm
			}
		}()
		return xaAirR4scScanIv(iv, alWrap((i + 1)), n, b, uc1, st1, imp1, cm1, esc1, vb1, evb1)
	}
}

// local
func xaAirR4scScanBlks(blocks []any, b int64, nb int64, ucM any, stM any, impure any, cm any, escV any, vbOf any, escVb any) any {
	if (b >= nb) {
		return []any{ucM, stM, impure, cm, escV, vbOf, escVb}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r := xaAirR4scScanIv(iv, 0, alLen(iv), b, ucM, stM, impure, cm, escV, vbOf, escVb)
		uc2 := func() any { if (tm == nil) { return nth(0, r) }; return xaAirR4scCountOps(xaAirTermArgs(tm), nth(0, r)) }()
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		imp2 := alOr(
			nth(2, r),
			func() any {
				return (alEqual(top, "tailcall") || alEqual(top, "tailcall.ind"))
			},
		)
		esc2 := func() any { if ((tm == nil) || alEqual(top, "ret")) { return nth(4, r) }; return xaAirR4scMarkAllOps(xaAirTermArgs(tm), nil, nth(4, r)) }()
		evb2 := func() any { if (tm == nil) { return nth(6, r) }; return xaAirR4scMarkAllOps(xaAirTermArgs(tm), nil, nth(6, r)) }()
		return xaAirR4scScanBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			uc2,
			nth(1, r),
			imp2,
			nth(3, r),
			esc2,
			nth(5, r),
			evb2,
		)
	}
}

// Propagate any escaping `l.val.bits` dst back to its source var in `esc-v`.
// local
func xaAirR4scPropVb(ks any, vbOf any, escVb any, escV any) any {
	if (ks == nil) {
		return escV
	} else {
		d := alHead(ks)
		return xaAirR4scPropVb(
			alTail(ks),
			vbOf,
			escVb,
			func() any { if alHas(escVb, d) { return alPut(escV, alGet(vbOf, d), true) }; return escV }(),
		)
	}
}

// local
func xaAirR4scCmPSet(ks any, cm any, ucM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		e := alGet(cm, alHead(ks))
		p := nth(1, e)
		return xaAirR4scCmPSet(
			alTail(ks),
			cm,
			ucM,
			func() any { if alEqual(alGet(ucM, p), 3) { return alPut(acc, p, true) }; return acc }(),
		)
	}
}

// local
func xaAirR4scAllInitStoresP(ks any, cmPSet any) any {
	if (ks == nil) {
		return true
	} else if alHas(cmPSet, alHead(ks)) {
		return xaAirR4scAllInitStoresP(alTail(ks), cmPSet)
	} else {
		return nil
	}
}

// Keep only provably immutable `cons` entries: `uc[p] == 3` AND either:
//   (Rule 1) `v` never escapes (`not (has esc-v v)`), OR
//   (Rule 2) the entire function is call-free and EVERY store initializes a fresh `uc[p]==3` cons cell!
// local
func xaAirR4scFilter(ks any, cm any, ucM any, escV any, pureConsFn any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		v := alHead(ks)
		e := alGet(cm, v)
		p := nth(1, e)
		if (alEqual(alGet(ucM, p), 3) && (alTruthy(pureConsFn) || (!(alHas(escV, v))))) {
			return xaAirR4scFilter(alTail(ks), cm, ucM, escV, pureConsFn, alPut(acc, v, e))
		} else {
			return xaAirR4scFilter(alTail(ks), cm, ucM, escV, pureConsFn, acc)
		}
	}
}

// Forward `l.load val v 7 -> a`, `l.load val v 15 -> b`, `l.and (l.val.bits v) 7 -> 1`, `l.eq (l.val.bits v) 7 -> false`.
// local
func xaAirR4scFwdIv(iv []any, i int64, n int64, b int64, cm any, idom any, nb int64, bm any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			bm,
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (alEqual(op, "l.val.bits") &&
			(!(d == nil)) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(cm, xaAirVOpArg1(alHead(as))) &&
			alTruthy(xaAirR1DomP(nth(0, alGet(cm, xaAirVOpArg1(alHead(as)))), b, idom, nb))) {
			return xaAirR4scFwdIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				cm,
				idom,
				nb,
				alPut(bm, d, xaAirVOpArg1(alHead(as))),
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.load") &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "val") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(cm, xaAirVOpArg1(nth(1, as))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			(alEqual(xaAirVOpArg1(nth(2, as)), 7) || alEqual(xaAirVOpArg1(nth(2, as)), 15)) &&
			alTruthy(xaAirR1DomP(nth(0, alGet(cm, xaAirVOpArg1(nth(1, as)))), b, idom, nb))) {
			e := alGet(cm, xaAirVOpArg1(nth(1, as)))
			rep0 := func() any { if alEqual(xaAirVOpArg1(nth(2, as)), 7) { return nth(2, e) }; return nth(3, e) }()
			rep := xaAirR4ResolveSub(rep0, subM, 16)
			return xaAirR4scFwdIv(iv, alWrap((i + 1)), n, b, cm, idom, nb, bm, alPut(subM, d, rep), acc, true)
		} else if (alEqual(op, "l.and") &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(bm, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 7)) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.add",
				[]any{[]any{alSym("imm-i"), 1}, []any{alSym("imm-i"), 0}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR4scFwdIv(iv, alWrap((i + 1)), n, b, cm, idom, nb, bm, subM, alCons(ni, acc), true)
		} else if (alEqual(op, "l.eq") &&
			(!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(bm, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 7)) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.eq",
				[]any{[]any{alSym("imm-i"), 1}, []any{alSym("imm-i"), 0}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR4scFwdIv(iv, alWrap((i + 1)), n, b, cm, idom, nb, bm, subM, alCons(ni, acc), true)
		} else {
			return xaAirR4scFwdIv(iv, alWrap((i + 1)), n, b, cm, idom, nb, bm, subM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR4scFwdRpo(rpo any, blocks []any, cm any, idom any, nb int64, bm any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{edits, subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR4scFwdIv(iv, 0, alLen(iv), b, cm, idom, nb, bm, subM, nil, nil)
		ed1 := func() any {
			if alTruthy(nth(3, r)) {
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
		return xaAirR4scFwdRpo(
			alTail(rpo),
			blocks,
			cm,
			idom,
			nb,
			nth(1, r),
			nth(2, r),
			ed1,
			alOr(chg, func() any { return nth(3, r) }),
		)
	}
}

// Delete dead non-escaping `cons` allocation 4-tuples (`uc[v] == 0` and `uc[p] == 3`).
// In Alien AIR-L (matching `xa_air_opt_licm.aln` & `xa_air_opt_ipa.aln`), `l.alloc` is a pure GC heap allocation whose
// OOM aborts the process rather than raising a catchable exception, so dead non-escaping `l.alloc` tuples are pure DCE.
// local
func xaAirR4scDceIv(iv []any, i int64, n int64, deadP any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirR4OneDst(ins)
		if ((alWrap((i + 4)) <= n) && alEqual(op, "l.alloc") && (!(d == nil)) && alHas(deadP, d)) {
			return xaAirR4scDceIv(iv, alWrap((i + 4)), n, deadP, acc, true)
		} else {
			return xaAirR4scDceIv(iv, alWrap((i + 1)), n, deadP, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR4scDceBlks(blocks []any, b int64, nb int64, deadP any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR4scDceIv(iv, 0, alLen(iv), deadP, nil, nil)
		if alTruthy(alTail(r)) {
			return xaAirR4scDceBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				deadP,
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
			return xaAirR4scDceBlks(blocks, alWrap((b + 1)), nb, deadP, alCons(blk, acc), chg)
		}
	}
}

// local
func xaAirR4scDeadPs(ks any, cm any, ucM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		v := alHead(ks)
		e := alGet(cm, v)
		vc := alGet(ucM, v)
		return xaAirR4scDeadPs(
			alTail(ks),
			cm,
			ucM,
			func() any { if ((vc == nil) || (vc == 0)) { return alPut(acc, nth(1, e), true) }; return acc }(),
		)
	}
}

// local
func xaAirR4scRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				sc := xaAirR4scScanBlks(
					blks,
					0,
					nb,
					map[any]any{},
					map[any]any{},
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				ucM := nth(0, sc)
				stM := nth(1, sc)
				impure := nth(2, sc)
				rawCm := nth(3, sc)
				escV := xaAirR4scPropVb(mapKeys(nth(5, sc)), nth(5, sc), nth(6, sc), nth(4, sc))
				cmPs := xaAirR4scCmPSet(mapKeys(rawCm), rawCm, ucM, map[any]any{})
				pureFn := alAnd((!alTruthy(impure)), func() any { return xaAirR4scAllInitStoresP(mapKeys(stM), cmPs) })
				cm := xaAirR4scFilter(mapKeys(rawCm), rawCm, ucM, escV, pureFn, map[any]any{})
				if (alLen(cm) == 0) {
					return fn
				} else {
					fw := xaAirR4scFwdRpo(rpo, blks, cm, idom, nb, map[any]any{}, map[any]any{}, map[any]any{}, nil)
					subM := nth(1, fw)
					f1 := func() any {
						if (!(alTruthy(nth(2, fw)))) {
							return fn
						} else if ((alLen(subM) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, subM))))) {
							return fn
						} else {
							b1 := xaAirR2ApplyEdits(blks, 0, nb, nth(0, fw), nil)
							b2 := func() any { if (alLen(subM) == 0) { return b1 }; return xaAirR4ssSubBlks(b1, 0, nb, subM, nil) }()
							return xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2)))
						}
					}()
					blks1 := xaAirFnBlocks(f1)
					nb1 := alLen(blks1)
					sc1 := xaAirR4scScanBlks(
						blks1,
						0,
						nb1,
						map[any]any{},
						map[any]any{},
						nil,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
					uc1 := nth(0, sc1)
					raw1 := nth(3, sc1)
					esc1 := xaAirR4scPropVb(mapKeys(nth(5, sc1)), nth(5, sc1), nth(6, sc1), nth(4, sc1))
					cm1Ps := xaAirR4scCmPSet(mapKeys(raw1), raw1, uc1, map[any]any{})
					pure1 := alAnd(
						(!(alTruthy(nth(2, sc1)))),
						func() any {
							return xaAirR4scAllInitStoresP(mapKeys(nth(1, sc1)), cm1Ps)
						},
					)
					cm1 := xaAirR4scFilter(mapKeys(raw1), raw1, uc1, esc1, pure1, map[any]any{})
					deadP := xaAirR4scDeadPs(mapKeys(cm1), cm1, uc1, map[any]any{})
					dr := func() any { if (alLen(deadP) == 0) { return alCons(blks1, nil) }; return xaAirR4scDceBlks(blks1, 0, nb1, deadP, nil, nil) }()
					f2 := func() any { if alTruthy(alTail(dr)) { return xaAirOptLFnCore(xaAirOptRebuildFn(f1, alHead(dr))) }; return f1 }()
					if alEq(f2, fn) {
						return fn
					} else {
						return xaAirR4scRounds(f2, alWrap((rem - 1)))
					}
				}
			}
		}
	}
}

func xaAirOptR4SroaConsFn(fn any) any {
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "ffi-export")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body"))) {
		return fn
	} else {
		return xaAirR4scRounds(fn, 4)
	}
}

// Clone `fn` specialized to constant `(l1 = ka, l2 = kb)` and simplify with `fn-core + cfg-dce + sroa-cons`!
// Returns the simplified specialized `air-fn` (with all blocks renamed by `sfx`), or nil if too large.
// local
func xaAirR4enDelParams(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR4enDelParams(alTail(ps), alDel(m, xaAirVParamName(alHead(ps))))
	}
}

// local
func xaAirR4enSpecCase(fn any, l1Nm any, l2Nm any, ka int64, kb int64, baseSfx any, vt any, bi any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	b0 := alVecRef(blocks, 0)
	iv0 := xaAirBlkInsts(b0)
	iv0b := xaAirR4enSubB0(iv0, 0, alLen(iv0), l1Nm, l2Nm, ka, kb, nil)
	nb0 := xaAirMkBlk(0, xaAirBlkName(b0), xaAirBlkParams(b0), iv0b, xaAirBlkTerm(b0), xaAirBlkAttrs(b0))
	b1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, 0, nb0), nil)
	f0 := xaAirOptLFnCore(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1)))
	f1 := xaAirOptLFnCore(xaAirOptR4SroaConsFn(xaAirR2jLoop(f0, 48)))
	blks2 := xaAirFnBlocks(f1)
	nb2 := alLen(blks2)
	if (nb2 > 28) {
		return nil
	} else {
		bids := xaAirR4enRange(0, nb2, nil)
		ds := xaAirR2eqDset(bids, blks2, map[any]any{}, map[any]any{})
		dset := xaAirR4enDelParams(xaAirBlkParams(alVecRef(blks2, 0)), alHead(ds))
		bsetN := alTail(ds)
		sfx := xaAirR2PickSfx(baseSfx, mapKeys(dset), mapKeys(bsetN), vt, bi, 0)
		vren := xaAirR2uBuildVren(mapKeys(dset), sfx, map[any]any{})
		return xaAirR4enRenBlks(blks2, 0, nb2, vren, bsetN, sfx, nil)
	}
}

// local
func xaAirR4enRange(i int64, n int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirR4enRange(alWrap((i + 1)), n, alCons(i, acc))
	}
}

// local
func xaAirR4enSubB0(iv []any, i int64, n int64, l1 any, l2 any, ka int64, kb int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		if alEqual(d, l1) {
			return xaAirR4enSubB0(
				iv,
				alWrap((i + 1)),
				n,
				l1,
				l2,
				ka,
				kb,
				alCons(xaAirMkInst(
					[]any{[]any{l1, "i64"}},
					"l.add",
					[]any{[]any{alSym("imm-i"), ka}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				), acc),
			)
		} else if alEqual(d, l2) {
			return xaAirR4enSubB0(
				iv,
				alWrap((i + 1)),
				n,
				l1,
				l2,
				ka,
				kb,
				alCons(xaAirMkInst(
					[]any{[]any{l2, "i64"}},
					"l.add",
					[]any{[]any{alSym("imm-i"), kb}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				), acc),
			)
		} else {
			return xaAirR4enSubB0(iv, alWrap((i + 1)), n, l1, l2, ka, kb, alCons(ins, acc))
		}
	}
}

// local
func xaAirR4enRenBlks(blks []any, b int64, nb int64, vren any, bsetN any, sfx any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blks, b)
		bnm := alCat(alStr(xaAirBlkName(blk)), sfx)
		ps1 := func() any { if (b == 0) { return nil }; return xaAirR4mlRenParams(xaAirBlkParams(blk), vren, nil) }()
		iv1 := xaAirR2uRenInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			vren,
			bsetN,
			"",
			"",
			sfx,
			nil,
		)
		tm := xaAirBlkTerm(blk)
		tm1 := xaAirMkTerm(
			xaAirTermOp(tm),
			xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
		return xaAirR4enRenBlks(
			blks,
			alWrap((b + 1)),
			nb,
			vren,
			bsetN,
			sfx,
			alCons(xaAirMkBlk(-1, bnm, ps1, iv1, tm1, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR4enCallFreeP(blks []any, b int64, nb int64) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (alTruthy(xaAirVHasAttrP(at, "loop-header")) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alEqual(top, "tailcall") ||
			alEqual(top, "tailcall.ind") ||
			(!(alTruthy(xaAirR4mlInstsOk(iv, 0, alLen(iv)))))) {
			return nil
		} else {
			return xaAirR4enCallFreeP(blks, alWrap((b + 1)), nb)
		}
	}
}

// Specialize a call-free, loop-free function whose `b0` (with 0 preds) begins with `l1=(l.val.bits p0),
// l2=(l.val.bits p1), l3=(l.add l1 l2), l5=(l.sub (i 24) l3)` onto the 6 permutation pairs with exact fallback.
func xaAirOptR4SplitEnumFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	b0 := alVecRef(blks, 0)
	iv0 := xaAirBlkInsts(b0)
	bi := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	pri := xaAirOptBlksPri(blks, bi)
	predsM := nth(0, pri)
	it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(nb < 12) ||
		(nb > 96) ||
		(alLen(iv0) < 4) ||
		pairp(alGet(predsM, 0)) ||
		alHas(it, alStr(xaAirBlkName(b0))) ||
		(!(alTruthy(xaAirR4NoRegP(blks, 0, nb)))) ||
		(!(alTruthy(xaAirR4enCallFreeP(blks, 0, nb))))) {
		return fn
	} else {
		i0 := alVecRef(iv0, 0)
		i1 := alVecRef(iv0, 1)
		i2 := alVecRef(iv0, 2)
		i3 := alVecRef(iv0, 3)
		l1 := xaAirR4OneDst(i0)
		l2 := xaAirR4OneDst(i1)
		l3 := xaAirR4OneDst(i2)
		l5 := xaAirR4OneDst(i3)
		if (!((!(l1 == nil)) &&
			(!(l2 == nil)) &&
			(!(l3 == nil)) &&
			(!(l5 == nil)) &&
			(xaAirInstFacts(i0) == nil) &&
			(xaAirInstFacts(i1) == nil) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
			alEqual(alStr(xaAirInstOp(i1)), "l.val.bits") &&
			alEqual(alStr(xaAirInstOp(i2)), "l.add") &&
			alEqual(alStr(xaAirInstOp(i3)), "l.sub") &&
			(xaListLen(xaAirInstArgs(i2)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(i2))), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(i2))), l1) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(i2))), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(i2))), l2) &&
			(xaListLen(xaAirInstArgs(i3)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(i3))), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(i3))), 24) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(i3))), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(i3))), l3))) {
			return fn
		} else {
			c01 := xaAirR4enSpecCase(fn, l1, l2, 0, 8, "_e01_", vt, bi)
			c02 := func() any { if (c01 == nil) { return nil }; return xaAirR4enSpecCase(fn, l1, l2, 0, 16, "_e02_", vt, bi) }()
			c10 := func() any { if (c02 == nil) { return nil }; return xaAirR4enSpecCase(fn, l1, l2, 8, 0, "_e10_", vt, bi) }()
			c12 := func() any { if (c10 == nil) { return nil }; return xaAirR4enSpecCase(fn, l1, l2, 8, 16, "_e12_", vt, bi) }()
			c20 := func() any { if (c12 == nil) { return nil }; return xaAirR4enSpecCase(fn, l1, l2, 16, 0, "_e20_", vt, bi) }()
			c21 := func() any { if (c20 == nil) { return nil }; return xaAirR4enSpecCase(fn, l1, l2, 16, 8, "_e21_", vt, bi) }()
			if (c21 == nil) {
				return fn
			} else {
				fbNm := xaAirOptLoopFreshBlk("_r4efb_", "", 0, bi, map[any]any{})
				tk0 := alPut(map[any]any{}, fbNm, true)
				d0Nm := xaAirOptLoopFreshBlk("_r4ed0_", "", 0, bi, tk0)
				tk1 := alPut(tk0, d0Nm, true)
				d1Nm := xaAirOptLoopFreshBlk("_r4ed1_", "", 0, bi, tk1)
				tk2 := alPut(tk1, d1Nm, true)
				d2Nm := xaAirOptLoopFreshBlk("_r4ed2_", "", 0, bi, tk2)
				tk3 := alPut(tk2, d2Nm, true)
				d1bNm := xaAirOptLoopFreshBlk("_r4ed1b_", "", 0, bi, tk3)
				tk4 := alPut(tk3, d1bNm, true)
				d2bNm := xaAirOptLoopFreshBlk("_r4ed2b_", "", 0, bi, tk4)
				tk5 := alPut(tk4, d2bNm, true)
				d2cNm := xaAirOptLoopFreshBlk("_r4ed2c_", "", 0, bi, tk5)
				tk6 := alPut(tk5, d2cNm, true)
				d3cNm := xaAirOptLoopFreshBlk("_r4ed3c_", "", 0, bi, tk6)
				tk7 := alPut(tk6, d3cNm, true)
				d4cNm := xaAirOptLoopFreshBlk("_r4ed4c_", "", 0, bi, tk7)
				k0 := xaAirOptLoopFreshBlk("_r4ek_", "", 0, vt, map[any]any{})
				vk0 := alPut(map[any]any{}, k0, true)
				k1 := xaAirOptLoopFreshBlk("_r4ek_", "", 1, vt, vk0)
				vk1 := alPut(vk0, k1, true)
				k2 := xaAirOptLoopFreshBlk("_r4ek_", "", 2, vt, vk1)
				vk2 := alPut(vk1, k2, true)
				k3 := xaAirOptLoopFreshBlk("_r4ek_", "", 3, vt, vk2)
				vk3 := alPut(vk2, k3, true)
				k4 := xaAirOptLoopFreshBlk("_r4ek_", "", 4, vt, vk3)
				vk4 := alPut(vk3, k4, true)
				k5 := xaAirOptLoopFreshBlk("_r4ek_", "", 5, vt, vk4)
				vk5 := alPut(vk4, k5, true)
				k6 := xaAirOptLoopFreshBlk("_r4ek_", "", 6, vt, vk5)
				vk6 := alPut(vk5, k6, true)
				k7 := xaAirOptLoopFreshBlk("_r4ek_", "", 7, vt, vk6)
				vk7 := alPut(vk6, k7, true)
				k8 := xaAirOptLoopFreshBlk("_r4ek_", "", 8, vt, vk7)
				fbIv := xaAirR1VecSlice(iv0, 2, alLen(iv0), nil)
				fbBlk := xaAirMkBlk(-1, fbNm, nil, fbIv, xaAirBlkTerm(b0), []any{"cold"})
				b0New := xaAirMkBlk(
					0,
					xaAirBlkName(b0),
					xaAirBlkParams(b0),
					xaAirListToVec(
						[]any{
							i0,
							i1,
							xaAirMkInst(
								[]any{[]any{k0, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l1}, []any{alSym("imm-i"), 0}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k0},
							[]any{alSym("blk-ref"), d0Nm, nil},
							[]any{alSym("blk-ref"), d1Nm, nil},
						},
						nil,
						nil,
					),
					xaAirBlkAttrs(b0),
				)
				e01 := alStr(xaAirBlkName(alHead(c01)))
				e02 := alStr(xaAirBlkName(alHead(c02)))
				e10 := alStr(xaAirBlkName(alHead(c10)))
				e12 := alStr(xaAirBlkName(alHead(c12)))
				e20 := alStr(xaAirBlkName(alHead(c20)))
				e21 := alStr(xaAirBlkName(alHead(c21)))
				bd0 := xaAirMkBlk(
					-1,
					d0Nm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k1, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l2}, []any{alSym("imm-i"), 8}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k1},
							[]any{alSym("blk-ref"), e01, nil},
							[]any{alSym("blk-ref"), d1bNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bd1b := xaAirMkBlk(
					-1,
					d1bNm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k2, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l2}, []any{alSym("imm-i"), 16}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k2},
							[]any{alSym("blk-ref"), e02, nil},
							[]any{alSym("blk-ref"), fbNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bd1 := xaAirMkBlk(
					-1,
					d1Nm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k3, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l1}, []any{alSym("imm-i"), 8}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k3},
							[]any{alSym("blk-ref"), d2Nm, nil},
							[]any{alSym("blk-ref"), d2bNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bd2 := xaAirMkBlk(
					-1,
					d2Nm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k4, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l2}, []any{alSym("imm-i"), 0}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k4},
							[]any{alSym("blk-ref"), e10, nil},
							[]any{alSym("blk-ref"), d2cNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bd2c := xaAirMkBlk(
					-1,
					d2cNm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k5, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l2}, []any{alSym("imm-i"), 16}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k5},
							[]any{alSym("blk-ref"), e12, nil},
							[]any{alSym("blk-ref"), fbNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bd2b := xaAirMkBlk(
					-1,
					d2bNm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k6, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l1}, []any{alSym("imm-i"), 16}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k6},
							[]any{alSym("blk-ref"), d3cNm, nil},
							[]any{alSym("blk-ref"), fbNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bd3c := xaAirMkBlk(
					-1,
					d3cNm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k7, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l2}, []any{alSym("imm-i"), 0}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k7},
							[]any{alSym("blk-ref"), e20, nil},
							[]any{alSym("blk-ref"), d4cNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bd4c := xaAirMkBlk(
					-1,
					d4cNm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{k8, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), l2}, []any{alSym("imm-i"), 8}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), k8},
							[]any{alSym("blk-ref"), e21, nil},
							[]any{alSym("blk-ref"), fbNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				origTail := xaAirR1VecSlice(blks, 1, nb, nil)
				allExtra := xaAppendFast(
					[]any{bd0, bd1b, bd1, bd2, bd2c, bd2b, bd3c, bd4c},
					xaAppendFast(
						c01,
						xaAppendFast(
							c02,
							xaAppendFast(c10, xaAppendFast(c12, xaAppendFast(c20, xaAppendFast(c21, []any{fbBlk})))),
						),
					),
				)
				bAll := xaAirListToVec(alCons(b0New, xaAppendFast(allExtra, reverse(xaAirOptGvnPrefix(origTail, 0, alLen(origTail), nil)))))
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, bAll))
			}
		}
	}
}

// local
func xaAirR4dpHasAbiP(attrs any) any {
	if (attrs == nil) {
		return nil
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), "abi")) {
		return true
	} else {
		return xaAirR4dpHasAbiP(alTail(attrs))
	}
}

// local
func xaAirR4dpFindDeadParam(fn any, ps any, blks []any, nb int64, idx int64) any {
	if (ps == nil) {
		return -1
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		if ((idx > 0) &&
			(!(alTruthy(xaAirR4jpUsesInP(xaAirR4enRange(0, nb, nil), blks, pnm)))) &&
			alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, pnm, true)))) {
			return idx
		} else {
			return xaAirR4dpFindDeadParam(fn, alTail(ps), blks, nb, alWrap((idx + 1)))
		}
	}
}

// Verify EVERY `call` and `tailcall` across `fns` to `nm` has exact arity `np` (and optionally var arg at `req-var-idx`).
// local
func xaAirR4dpCallersArityOk(fns any, nm any, np int64, reqVarIdx int64, skipNm any) any {
	if (fns == nil) {
		return true
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		if ((!(skipNm == nil)) && alEqual(alStr(xaAirFnName(fn)), skipNm)) {
			return xaAirR4dpCallersArityOk(alTail(fns), nm, np, reqVarIdx, skipNm)
		} else if alTruthy(xaAirR4dpBlksArityOk(blks, 0, alLen(blks), nm, np, reqVarIdx)) {
			return xaAirR4dpCallersArityOk(alTail(fns), nm, np, reqVarIdx, skipNm)
		} else {
			return nil
		}
	}
}

// local
func xaAirR4dpBlksArityOk(blks []any, b int64, nb int64, nm any, np int64, reqVarIdx int64) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		tmOk := func() any {
			if ((!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "tailcall") &&
				pairp(xaAirTermArgs(tm)) &&
				alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("imm-sym")) &&
				alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm)))), nm)) {
				as := alTail(xaAirTermArgs(tm))
				return ((xaListLen(as) == np) &&
					((reqVarIdx < 0) || alEq(xaAirVOpTag(nth(reqVarIdx, as)), alSym("var"))))
			} else {
				return true
			}
		}()
		if (alTruthy(tmOk) && alTruthy(xaAirR4dpIvArityOk(iv, 0, alLen(iv), nm, np, reqVarIdx))) {
			return xaAirR4dpBlksArityOk(blks, alWrap((b + 1)), nb, nm, np, reqVarIdx)
		} else {
			return nil
		}
	}
}

// local
func xaAirR4dpIvArityOk(iv []any, i int64, n int64, nm any, np int64, reqVarIdx int64) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), nm)) {
			cargs := alTail(as)
			if ((xaListLen(cargs) == np) &&
				((reqVarIdx < 0) || alEq(xaAirVOpTag(nth(reqVarIdx, cargs)), alSym("var")))) {
				return xaAirR4dpIvArityOk(iv, alWrap((i + 1)), n, nm, np, reqVarIdx)
			} else {
				return nil
			}
		} else {
			return xaAirR4dpIvArityOk(iv, alWrap((i + 1)), n, nm, np, reqVarIdx)
		}
	}
}

// local
func xaAirR4dpCollect(allFns any, fns any, ptwM any, badM any, dpM any) any {
	if (fns == nil) {
		return dpM
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		at := xaAirFnAttrs(fn)
		ps := xaAirFnParams(fn)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((!(alHas(ptwM, nm))) ||
			alHas(badM, nm) ||
			(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
			alTruthy(xaAirVHasAttrP(at, "raw-mv")) ||
			alTruthy(xaAirVHasAttrP(at, "ffi-export")) ||
			alTruthy(xaAirR4dpHasAbiP(at)) ||
			(!(xaListLen(xaAirFnRets(fn)) == 1)) ||
			(xaListLen(ps) < 2)) {
			return xaAirR4dpCollect(allFns, alTail(fns), ptwM, badM, dpM)
		} else {
			bi := xaAirFnBlkidx(fn)
			predsM := nth(0, xaAirOptBlksPri(blks, bi))
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			b0Ok := ((alGet(predsM, 0) == nil) && (!(alHas(it, alStr(xaAirBlkName(alVecRef(blks, 0)))))))
			di := func() any { if alTruthy(b0Ok) { return xaAirR4dpFindDeadParam(fn, ps, blks, nb, 0) }; return -1 }()
			dp1 := func() any { if ((di > 0) && alTruthy(xaAirR4dpCallersArityOk(allFns, nm, xaListLen(ps), -1, nil))) { return alPut(dpM, nm, alCons(di, xaListLen(ps))) }; return dpM }()
			return xaAirR4dpCollect(allFns, alTail(fns), ptwM, badM, dp1)
		}
	}
}

// local
func xaAirR4dpRwIv(iv []any, i int64, n int64, dpM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym"))) {
			cnm := alStr(xaAirVOpArg1(alHead(as)))
			dp := alGet(dpM, cnm)
			cargs := alTail(as)
			hitDp := ((!(dp == nil)) && (xaListLen(cargs) == alTail(dp)))
			ins1 := func() any {
				if alTruthy(hitDp) {
					return xaAirMkInst(
						xaAirInstDsts(ins),
						op,
						alCons(alHead(as), xaAirR4d2DropNth(cargs, alHead(dp), 0, nil)),
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				} else {
					return ins
				}
			}()
			return xaAirR4dpRwIv(
				iv,
				alWrap((i + 1)),
				n,
				dpM,
				alCons(ins1, acc),
				alOr(chg, func() any { return hitDp }),
			)
		} else {
			return xaAirR4dpRwIv(iv, alWrap((i + 1)), n, dpM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR4dpRwBlks(blks []any, b int64, nb int64, dpM any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		r := xaAirR4dpRwIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), dpM, nil, nil)
		tHit := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(tm)), "tailcall"),
					func() any {
						return alAnd(
							pairp(xaAirTermArgs(tm)),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("imm-sym")),
									func() any {
										return func() any {
											cnm := alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm))))
											dp := alGet(dpM, cnm)
											return ((!(dp == nil)) && (xaListLen(alTail(xaAirTermArgs(tm))) == alTail(dp)))
										}()
									},
								)
							},
						)
					},
				)
			},
		)
		tm1 := func() any {
			if alTruthy(tHit) {
				tas := xaAirTermArgs(tm)
				dp := alGet(dpM, alStr(xaAirVOpArg1(alHead(tas))))
				return xaAirMkTerm(
					"tailcall",
					alCons(alHead(tas), xaAirR4d2DropNth(alTail(tas), alHead(dp), 0, nil)),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else {
				return tm
			}
		}()
		bchg := alOr(alTail(r), func() any { return tHit })
		nbk := func() any { if alTruthy(bchg) { return xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), alHead(r), tm1, xaAirBlkAttrs(blk)) }; return blk }()
		return xaAirR4dpRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			dpM,
			alCons(nbk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// local
func xaAirR4dpRwFn(fn any, dpM any) any {
	nm := alStr(xaAirFnName(fn))
	dp := alGet(dpM, nm)
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	r := xaAirR4dpRwBlks(blks, 0, nb, dpM, nil, nil)
	b1 := alHead(r)
	ps1 := func() any { if (!(dp == nil)) { return xaAirR4d2DropNth(xaAirFnParams(fn), alHead(dp), 0, nil) }; return xaAirFnParams(fn) }()
	b2 := func() any {
		if (!(dp == nil)) {
			e0 := alVecRef(b1, 0)
			ne0 := xaAirMkBlk(0, xaAirBlkName(e0), ps1, xaAirBlkInsts(e0), xaAirBlkTerm(e0), xaAirBlkAttrs(e0))
			return xaAirR2ApplyEdits(b1, 0, nb, alPut(map[any]any{}, 0, ne0), nil)
		} else {
			return b1
		}
	}()
	if ((dp == nil) && (!alTruthy(alTail(r)))) {
		return fn
	} else {
		f1 := xaAirMkFn(
			xaAirFnName(fn),
			ps1,
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			b2,
			map[any]any{},
			nil,
			map[any]any{},
			xaAirFnAttrs(fn),
		)
		return xaAirOptLFnCore(xaAirOptRebuildFn(f1, b2))
	}
}

// local
func xaAirR4dpMapFns(fns any, dpM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirR4dpMapFns(alTail(fns), dpM, alCons(xaAirR4dpRwFn(alHead(fns), dpM), acc))
	}
}

// Collect every function symbol appearing anywhere other than as the direct callee of a `call`/`tailcall` (fail-closed!).
// local
func xaAirR4dpBadOps(ops any, wl any, m any) any {
	if (ops == nil) {
		if (wl == nil) {
			return m
		} else {
			return xaAirR4dpBadOps(alHead(wl), alTail(wl), m)
		}
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("imm-sym")) {
			return xaAirR4dpBadOps(alTail(ops), wl, alPut(m, alStr(xaAirVOpArg1(a)), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR4dpBadOps(xaAirVOpArg2(a), alCons(alTail(ops), wl), m)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR4dpBadOps([]any{nth(2, a)}, alCons(alTail(ops), wl), m)
		} else {
			return xaAirR4dpBadOps(alTail(ops), wl, m)
		}
	}
}

// local
func xaAirR4dpBadIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ops := func() any { if (alEqual(op, "call") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym"))) { return alTail(as) }; return as }()
		return xaAirR4dpBadIv(iv, alWrap((i + 1)), n, xaAirR4dpBadOps(ops, nil, m))
	}
}

// local
func xaAirR4dpBadBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		m1 := xaAirR4dpBadIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), m)
		tops := func() any {
			if (tm == nil) {
				return nil
			} else {
				as := xaAirTermArgs(tm)
				if (alEqual(alStr(xaAirTermOp(tm)), "tailcall") &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym"))) {
					return alTail(as)
				} else {
					return as
				}
			}
		}()
		return xaAirR4dpBadBlks(blks, alWrap((b + 1)), nb, xaAirR4dpBadOps(tops, nil, m1))
	}
}

// local
func xaAirR4dpCollectBad(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaAirR4dpCollectBad(alTail(fns), xaAirR4dpBadBlks(blks, 0, alLen(blks), m))
	}
}

func xaAirOptR4PtwDeadRetFns(fns any) any {
	ptwM := xaAirR3PtwTwinsMap(fns)
	badM := xaAirR4dpCollectBad(fns, map[any]any{})
	dpM := xaAirR4dpCollect(fns, fns, ptwM, badM, map[any]any{})
	if (alLen(dpM) == 0) {
		return fns
	} else {
		return xaAirR4dpMapFns(fns, dpM, nil)
	}
}

func xaAirOptR4PostFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f0 := xaAirOptR4SinkB0CmpFn(fn)
		f1 := xaAirOptR4PushJparamFn(f0)
		f2 := xaAirOptR4RecMvLeafFn(f1)
		f3 := xaAirOptR4SimpSelectStoreFn(f2)
		f4 := xaAirOptR4PromoteLoopSlotFn(f3)
		f5 := xaAirOptR4I32Sar3Fn(f4)
		f6 := xaAirOptR4SroaConsFn(f5)
		return xaAirOptR5PostFn(f6)
	}
}

// local
func xaAirR4ufParamSafeFixP(p any) any {
	if ((!(alEqual(alStr(xaAirVParamType(p)), "val"))) || (xaListLen(p) < 3)) {
		return nil
	} else {
		return xaAirR4ufFactsOk(nth(2, p), nil, nil)
	}
}

// local
func xaAirR4ufFactsOk(fs any, hasFix any, hasRng any) any {
	if (fs == nil) {
		return alAnd(hasFix, func() any { return hasRng })
	} else if alEqual(alStr(alHead(fs)), "fix") {
		return xaAirR4ufFactsOk(alTail(fs), true, hasRng)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		(xaListLen(alHead(fs)) == 3) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		alTruthy(xaAirS3FixnumP(nth(2, alHead(fs)))) &&
		(nth(1, alHead(fs)) >= -1000000000000000) &&
		(nth(2, alHead(fs)) <= 1000000000000000)) {
		return xaAirR4ufFactsOk(alTail(fs), hasFix, true)
	} else {
		return xaAirR4ufFactsOk(alTail(fs), hasFix, hasRng)
	}
}

// local
func xaAirR4ufCmpOpP(op string) any {
	return (alEqual(op, "l.ge") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne"))
}

// Check every instruction & terminator in `fn`: verify `vb` is used ONLY in `l.sar vb 3`, `cmp vb 8*m`, or `l.add vb 8*m`,
// `add` result ONLY in `l.fix.word`, `fix.word` ONLY as arg `pidx` of self-call to `fname`, AND EVERY self-call in `fn`
// has exact arity `np` with arg `pidx` in `fw-m` and ZERO self-`tailcall`s!
// local
func xaAirR4ufAllSelfCallsOk(blks []any, b int64, nb int64, fname any, pidx int64, np int64, fwM any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		selfTc := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "tailcall") &&
			pairp(xaAirTermArgs(tm)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm)))), fname))
		if (alTruthy(selfTc) ||
			(!(alTruthy(xaAirR4ufIvSelfCallsOk(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), fname, pidx, np, fwM))))) {
			return nil
		} else {
			return xaAirR4ufAllSelfCallsOk(blks, alWrap((b + 1)), nb, fname, pidx, np, fwM)
		}
	}
}

// local
func xaAirR4ufIvSelfCallsOk(iv []any, i int64, n int64, fname any, pidx int64, np int64, fwM any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname)) {
			cargs := alTail(as)
			if ((xaListLen(cargs) == np) &&
				alEq(xaAirVOpTag(nth(pidx, cargs)), alSym("var")) &&
				alHas(fwM, xaAirVOpArg1(nth(pidx, cargs)))) {
				return xaAirR4ufIvSelfCallsOk(iv, alWrap((i + 1)), n, fname, pidx, np, fwM)
			} else {
				return nil
			}
		} else {
			return xaAirR4ufIvSelfCallsOk(iv, alWrap((i + 1)), n, fname, pidx, np, fwM)
		}
	}
}

// local
func xaAirR4ufCheckVb(fn any, blks []any, nb int64, fname any, pidx int64, np int64, vb any) any {
	aRes := xaAirR4ufScanVb(blks, 0, nb, vb, map[any]any{}, map[any]any{}, true)
	if ((!(alTruthy(nth(0, aRes)))) || (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, nth(2, aRes)))))) {
		return nil
	} else {
		addM := nth(1, aRes)
		fRes := xaAirR4ufScanAdds(blks, 0, nb, addM, map[any]any{}, true)
		if (!alTruthy(alHead(fRes))) {
			return nil
		} else {
			fwM := alTail(fRes)
			if (alTruthy(xaAirR4ufScanFws(blks, 0, nb, fname, pidx, fwM)) &&
				alTruthy(xaAirR4ufAllSelfCallsOk(blks, 0, nb, fname, pidx, np, fwM)) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, fwM))) {
				return []any{addM, fwM}
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR4ufScanVb(blks []any, b int64, nb int64, vb any, addM any, sarM any, ok any) any {
	if ((!alTruthy(ok)) || (b >= nb)) {
		return []any{ok, addM, sarM}
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) && alHas(xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{}), vb)) {
			return []any{nil, addM, sarM}
		} else {
			r := xaAirR4ufScanVbIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), vb, addM, sarM)
			return xaAirR4ufScanVb(blks, alWrap((b + 1)), nb, vb, nth(1, r), nth(2, r), nth(0, r))
		}
	}
}

// local
func xaAirR4ufScanVbIv(iv []any, i int64, n int64, vb any, addM any, sarM any) any {
	if (i >= n) {
		return []any{true, addM, sarM}
	} else {
		ins := alVecRef(iv, i)
		vs := xaAirR4InstVars(ins, map[any]any{})
		if (!(alHas(vs, vb))) {
			return xaAirR4ufScanVbIv(iv, alWrap((i + 1)), n, vb, addM, sarM)
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			d := xaAirR4OneDst(ins)
			if (alEqual(op, "l.sar") &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), vb) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
				return xaAirR4ufScanVbIv(iv, alWrap((i + 1)), n, vb, addM, alPut(sarM, d, true))
			} else if (alTruthy(xaAirR4ufCmpOpP(op)) &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), vb) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				alTruthy(func() any {
					m := xaAirVOpArg1(nth(1, as))
					return ((m >= -1000000000000000) && (m <= 1000000000000000) && ((m & 7) == 0))
				}())) {
				return xaAirR4ufScanVbIv(iv, alWrap((i + 1)), n, vb, addM, sarM)
			} else if (alEqual(op, "l.add") &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), vb) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				alTruthy(func() any {
					m := xaAirVOpArg1(nth(1, as))
					return ((m >= -8192) && (m <= 8192) && ((m & 7) == 0))
				}())) {
				return xaAirR4ufScanVbIv(
					iv,
					alWrap((i + 1)),
					n,
					vb,
					alPut(addM, d, alDiv(xaAirVOpArg1(nth(1, as)), 8)),
					sarM,
				)
			} else {
				return []any{nil, addM, sarM}
			}
		}
	}
}

// local
func xaAirR4ufScanAdds(blks []any, b int64, nb int64, addM any, fwM any, ok any) any {
	if ((!alTruthy(ok)) || (b >= nb)) {
		return alCons(ok, fwM)
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) &&
			alTruthy(xaAirR4jtOverlapP(mapKeys(addM), xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{})))) {
			return alCons(nil, fwM)
		} else {
			r := xaAirR4ufScanAddsIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), addM, fwM)
			return xaAirR4ufScanAdds(blks, alWrap((b + 1)), nb, addM, alTail(r), alHead(r))
		}
	}
}

// local
func xaAirR4ufScanAddsIv(iv []any, i int64, n int64, addM any, fwM any) any {
	if (i >= n) {
		return alCons(true, fwM)
	} else {
		ins := alVecRef(iv, i)
		vs := xaAirR4InstVars(ins, map[any]any{})
		if (!(alTruthy(xaAirR4jtOverlapP(mapKeys(addM), vs)))) {
			return xaAirR4ufScanAddsIv(iv, alWrap((i + 1)), n, addM, fwM)
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			d := xaAirR4OneDst(ins)
			if (alEqual(op, "l.fix.word") &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alHas(addM, xaAirVOpArg1(alHead(as)))) {
				return xaAirR4ufScanAddsIv(iv, alWrap((i + 1)), n, addM, alPut(fwM, d, xaAirVOpArg1(alHead(as))))
			} else {
				return alCons(nil, fwM)
			}
		}
	}
}

// local
func xaAirR4ufScanFws(blks []any, b int64, nb int64, fname any, pidx int64, fwM any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) &&
			alTruthy(xaAirR4jtOverlapP(mapKeys(fwM), xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{})))) {
			return nil
		} else if alTruthy(xaAirR4ufScanFwsIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), fname, pidx, fwM)) {
			return xaAirR4ufScanFws(blks, alWrap((b + 1)), nb, fname, pidx, fwM)
		} else {
			return nil
		}
	}
}

// local
func xaAirR4ufScanFwsIv(iv []any, i int64, n int64, fname any, pidx int64, fwM any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		vs := xaAirR4InstVars(ins, map[any]any{})
		if (!(alTruthy(xaAirR4jtOverlapP(mapKeys(fwM), vs)))) {
			return xaAirR4ufScanFwsIv(iv, alWrap((i + 1)), n, fname, pidx, fwM)
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (alEqual(op, "call") &&
				pairp(as) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alEqual(alStr(xaAirVOpArg1(alHead(as))), fname) &&
				(xaListLen(alTail(as)) > pidx) &&
				alEq(xaAirVOpTag(nth(pidx, alTail(as))), alSym("var")) &&
				alHas(fwM, xaAirVOpArg1(nth(pidx, alTail(as)))) &&
				(!(alTruthy(xaAirR4jtOverlapP(
					mapKeys(fwM),
					xaAirR4CollectVarsOps(xaAirR4d2DropNth(alTail(as), pidx, 0, nil), map[any]any{}),
				))))) {
				return xaAirR4ufScanFwsIv(iv, alWrap((i + 1)), n, fname, pidx, fwM)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR4ufMatchFn(allFns any, fn any, ptwM any, badM any) any {
	nm := alStr(xaAirFnName(fn))
	at := xaAirFnAttrs(fn)
	ps := xaAirFnParams(fn)
	np := xaListLen(ps)
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((!(alHas(ptwM, nm))) ||
		alHas(badM, nm) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "raw-mv")) ||
		alTruthy(xaAirVHasAttrP(at, "ffi-export")) ||
		alTruthy(xaAirR4dpHasAbiP(at)) ||
		(np < 2) ||
		(!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
		return nil
	} else {
		b0 := alVecRef(blks, 0)
		iv0 := xaAirBlkInsts(b0)
		tm0 := xaAirBlkTerm(b0)
		bi := xaAirFnBlkidx(fn)
		predsM := nth(0, xaAirOptBlksPri(blks, bi))
		it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
		i0 := func() any { if (alLen(iv0) > 0) { return alVecRef(iv0, 0) }; return nil }()
		if ((i0 == nil) ||
			pairp(alGet(predsM, 0)) ||
			alHas(it, alStr(xaAirBlkName(b0))) ||
			(!(alEqual(alStr(xaAirInstOp(i0)), "l.val.bits"))) ||
			(!(xaAirInstFacts(i0) == nil)) ||
			(!(xaListLen(xaAirInstArgs(i0)) == 1)) ||
			(!(alEq(xaAirVOpTag(alHead(xaAirInstArgs(i0))), alSym("var"))))) {
			return nil
		} else {
			pnm := xaAirVOpArg1(alHead(xaAirInstArgs(i0)))
			vb := xaAirR4OneDst(i0)
			pidx := xaAirR4spFindIvPos(ps, pnm, 0)
			if ((pidx <= 0) ||
				(vb == nil) ||
				(!(alTruthy(xaAirR4ufParamSafeFixP(nth(pidx, ps))))) ||
				alTruthy(xaAirR4jpUsesOutsideP(blks, 0, nb, 0, map[any]any{}, pnm)) ||
				alTruthy(xaAirR4jpIvUses(iv0, 1, alLen(iv0), pnm)) ||
				((!(tm0 == nil)) && alHas(xaAirR4CollectVarsOps(xaAirTermArgs(tm0), map[any]any{}), pnm)) ||
				(!(alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(alPut(map[any]any{}, pnm, true), vb, true))))) ||
				(!(alTruthy(xaAirR4dpCallersArityOk(allFns, nm, np, pidx, nm))))) {
				return nil
			} else {
				chk := xaAirR4ufCheckVb(fn, blks, nb, nm, pidx, np, vb)
				if ((chk == nil) || (alLen(nth(1, chk)) == 0)) {
					return nil
				} else {
					return []any{pidx, pnm, vb, nth(0, chk), nth(1, chk), np}
				}
			}
		}
	}
}

// Rewrite `F` itself: change param `pidx` to `(pnm i64)`, drop `l.val.bits pnm`, replace `l.sar vb 3 -> pnm`,
// `cmp vb 8*m -> cmp pnm m`, `l.add vb 8*m -> l.add pnm m`, drop `l.fix.word`, pass `add` dst directly in self-call!
// local
func xaAirR4ufRwSelfIv(iv []any, i int64, n int64, fname any, pidx int64, pnm any, vb any, addM any, fwM any, subM any, acc any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), subM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (alEqual(op, "l.val.bits") && alEqual(d, vb)) {
			return xaAirR4ufRwSelfIv(iv, alWrap((i + 1)), n, fname, pidx, pnm, vb, addM, fwM, subM, acc)
		} else if (alEqual(op, "l.sar") &&
			(!(d == nil)) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), vb)) {
			return xaAirR4ufRwSelfIv(
				iv,
				alWrap((i + 1)),
				n,
				fname,
				pidx,
				pnm,
				vb,
				addM,
				fwM,
				alPut(subM, d, []any{alSym("var"), pnm}),
				acc,
			)
		} else if (alTruthy(xaAirR4ufCmpOpP(op)) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), vb)) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				op,
				[]any{[]any{alSym("var"), pnm}, []any{alSym("imm-i"), alDiv(xaAirVOpArg1(nth(1, as)), 8)}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR4ufRwSelfIv(
				iv,
				alWrap((i + 1)),
				n,
				fname,
				pidx,
				pnm,
				vb,
				addM,
				fwM,
				subM,
				alCons(ni, acc),
			)
		} else if (alEqual(op, "l.add") && (!(d == nil)) && alHas(addM, d)) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.add",
				[]any{[]any{alSym("var"), pnm}, []any{alSym("imm-i"), alGet(addM, d)}},
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR4ufRwSelfIv(
				iv,
				alWrap((i + 1)),
				n,
				fname,
				pidx,
				pnm,
				vb,
				addM,
				fwM,
				subM,
				alCons(ni, acc),
			)
		} else if (alEqual(op, "l.fix.word") && (!(d == nil)) && alHas(fwM, d)) {
			return xaAirR4ufRwSelfIv(iv, alWrap((i + 1)), n, fname, pidx, pnm, vb, addM, fwM, subM, acc)
		} else if (alEqual(op, "call") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname) &&
			(xaListLen(alTail(as)) > pidx) &&
			alEq(xaAirVOpTag(nth(pidx, alTail(as))), alSym("var")) &&
			alHas(fwM, xaAirVOpArg1(nth(pidx, alTail(as))))) {
			aNm := alGet(fwM, xaAirVOpArg1(nth(pidx, alTail(as))))
			cargs1 := xaAirR4ufSetNth(alTail(as), pidx, []any{alSym("var"), aNm}, 0, nil)
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				op,
				alCons(alHead(as), cargs1),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR4ufRwSelfIv(
				iv,
				alWrap((i + 1)),
				n,
				fname,
				pidx,
				pnm,
				vb,
				addM,
				fwM,
				subM,
				alCons(ni, acc),
			)
		} else {
			return xaAirR4ufRwSelfIv(
				iv,
				alWrap((i + 1)),
				n,
				fname,
				pidx,
				pnm,
				vb,
				addM,
				fwM,
				subM,
				alCons(ins, acc),
			)
		}
	}
}

// local
func xaAirR4ufSetNth(xs any, k int64, nv any, i int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (i == k) {
		return xaAirR4ufSetNth(alTail(xs), k, nv, alWrap((i + 1)), alCons(nv, acc))
	} else {
		return xaAirR4ufSetNth(alTail(xs), k, nv, alWrap((i + 1)), alCons(alHead(xs), acc))
	}
}

// local
func xaAirR4ufRwSelfBlks(blks []any, b int64, nb int64, fname any, pidx int64, pnm any, vb any, addM any, fwM any, ps1 any, subM any, acc any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), subM)
	} else {
		blk := alVecRef(blks, b)
		r := xaAirR4ufRwSelfIv(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			fname,
			pidx,
			pnm,
			vb,
			addM,
			fwM,
			subM,
			nil,
		)
		ps := func() any { if (b == 0) { return ps1 }; return xaAirBlkParams(blk) }()
		return xaAirR4ufRwSelfBlks(
			blks,
			alWrap((b + 1)),
			nb,
			fname,
			pidx,
			pnm,
			vb,
			addM,
			fwM,
			ps1,
			alTail(r),
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), ps, alHead(r), xaAirBlkTerm(blk), xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Rewrite external callers of `uf-m`: unbox arg `pidx` via `l.val.bits + l.sar 3` right before `call`/`tailcall`!
// local
func xaAirR4ufRwCallerIv(iv []any, i int64, n int64, ufM any, selfNm any, vt any, taken any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			taken,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alTruthy(func() any {
				cnm := alStr(xaAirVOpArg1(alHead(as)))
				sp := alGet(ufM, cnm)
				return ((!(sp == nil)) && (!(alEqual(cnm, selfNm))) && (xaListLen(alTail(as)) == nth(5, sp)))
			}())) {
			sp := alGet(ufM, alStr(xaAirVOpArg1(alHead(as))))
			pidx := nth(0, sp)
			ak := nth(pidx, alTail(as))
			vb := xaAirOptLoopFreshBlk("_r4ufb_", "", i, vt, taken)
			us := xaAirOptLoopFreshBlk("_r4ufs_", "", i, vt, alPut(taken, vb, true))
			iVb := xaAirMkInst([]any{[]any{vb, "i64"}}, "l.val.bits", []any{ak}, nil, nil, nil)
			iUs := xaAirMkInst(
				[]any{[]any{us, "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), vb}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				op,
				alCons(alHead(as), xaAirR4ufSetNth(alTail(as), pidx, []any{alSym("var"), us}, 0, nil)),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR4ufRwCallerIv(
				iv,
				alWrap((i + 1)),
				n,
				ufM,
				selfNm,
				vt,
				alPut(alPut(taken, vb, true), us, true),
				alCons(ni, alCons(iUs, alCons(iVb, acc))),
				true,
			)
		} else {
			return xaAirR4ufRwCallerIv(iv, alWrap((i + 1)), n, ufM, selfNm, vt, taken, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR4ufRwCallerBlks(blks []any, b int64, nb int64, ufM any, selfNm any, vt any, taken any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		r := xaAirR4ufRwCallerIv(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			ufM,
			selfNm,
			vt,
			taken,
			nil,
			nil,
		)
		tHit := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(tm)), "tailcall"),
					func() any {
						return alAnd(
							pairp(xaAirTermArgs(tm)),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("imm-sym")),
									func() any {
										return func() any {
											cnm := alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm))))
											sp := alGet(ufM, cnm)
											return ((!(sp == nil)) &&
												(!(alEqual(cnm, selfNm))) &&
												(xaListLen(alTail(xaAirTermArgs(tm))) == nth(5, sp)))
										}()
									},
								)
							},
						)
					},
				)
			},
		)
		if (!alTruthy(tHit)) {
			return xaAirR4ufRwCallerBlks(
				blks,
				alWrap((b + 1)),
				nb,
				ufM,
				selfNm,
				vt,
				nth(1, r),
				alCons(func() any { if alTruthy(nth(2, r)) { return xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, r), tm, xaAirBlkAttrs(blk)) }; return blk }(), acc),
				alOr(chg, func() any { return nth(2, r) }),
			)
		} else {
			tas := xaAirTermArgs(tm)
			sp := alGet(ufM, alStr(xaAirVOpArg1(alHead(tas))))
			pidx := nth(0, sp)
			ak := nth(pidx, alTail(tas))
			tk1 := nth(1, r)
			vb := xaAirOptLoopFreshBlk("_r4ufb_", "", alWrap((b + 1000)), vt, tk1)
			us := xaAirOptLoopFreshBlk("_r4ufs_", "", alWrap((b + 1000)), vt, alPut(tk1, vb, true))
			iVb := xaAirMkInst([]any{[]any{vb, "i64"}}, "l.val.bits", []any{ak}, nil, nil, nil)
			iUs := xaAirMkInst(
				[]any{[]any{us, "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), vb}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			iv1 := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(nth(0, r), 0, alLen(nth(0, r)), nil)), []any{iVb, iUs}))
			tm1 := xaAirMkTerm(
				"tailcall",
				alCons(alHead(tas), xaAirR4ufSetNth(alTail(tas), pidx, []any{alSym("var"), us}, 0, nil)),
				xaAirTermSrc(tm),
				xaAirTermAttrs(tm),
			)
			return xaAirR4ufRwCallerBlks(
				blks,
				alWrap((b + 1)),
				nb,
				ufM,
				selfNm,
				vt,
				alPut(alPut(tk1, vb, true), us, true),
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv1, tm1, xaAirBlkAttrs(blk)), acc),
				true,
			)
		}
	}
}

// local
func xaAirR4ufCollect(allFns any, fns any, ptwM any, badM any, m any) any {
	if (fns == nil) {
		return m
	} else {
		fn := alHead(fns)
		sp := xaAirR4ufMatchFn(allFns, fn, ptwM, badM)
		return xaAirR4ufCollect(
			allFns,
			alTail(fns),
			ptwM,
			badM,
			func() any { if (sp == nil) { return m }; return alPut(m, alStr(xaAirFnName(fn)), sp) }(),
		)
	}
}

// local
func xaAirR4ufMapFns(fns any, ufM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		sp := alGet(ufM, nm)
		f1 := func() any {
			if (sp == nil) {
				return fn
			} else {
				pidx := nth(0, sp)
				pnm := nth(1, sp)
				vb := nth(2, sp)
				addM := nth(3, sp)
				fwM := nth(4, sp)
				ps1 := xaAirR4ufSetNth(xaAirFnParams(fn), pidx, []any{pnm, "i64"}, 0, nil)
				blks := xaAirFnBlocks(fn)
				nb := alLen(blks)
				r := xaAirR4ufRwSelfBlks(blks, 0, nb, nm, pidx, pnm, vb, addM, fwM, ps1, map[any]any{}, nil)
				b1 := alHead(r)
				subM := alTail(r)
				b2 := func() any { if (alLen(subM) == 0) { return b1 }; return xaAirR4ssSubBlks(b1, 0, nb, subM, nil) }()
				nf := xaAirMkFn(
					xaAirFnName(fn),
					ps1,
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					b2,
					map[any]any{},
					nil,
					map[any]any{},
					xaAirFnAttrs(fn),
				)
				return xaAirOptLFnCore(xaAirOptRebuildFn(nf, b2))
			}
		}()
		blks2 := xaAirFnBlocks(f1)
		cr := xaAirR4ufRwCallerBlks(
			blks2,
			0,
			alLen(blks2),
			ufM,
			nm,
			xaAirFnValtbl(f1),
			map[any]any{},
			nil,
			nil,
		)
		f2 := func() any { if alTruthy(alTail(cr)) { return xaAirOptLFnCore(xaAirOptRebuildFn(f1, alHead(cr))) }; return f1 }()
		return xaAirR4ufMapFns(alTail(fns), ufM, alCons(f2, acc))
	}
}

func xaAirOptR4UnboxFixParamFns(fns any) any {
	ptwM := xaAirR3PtwTwinsMap(fns)
	badM := xaAirR4dpCollectBad(fns, map[any]any{})
	ufM := xaAirR4ufCollect(fns, fns, ptwM, badM, map[any]any{})
	if (alLen(ufM) == 0) {
		return fns
	} else {
		return xaAirR4ufMapFns(fns, ufM, nil)
	}
}

func xaAirOptR4PostMod(fns any) any {
	return xaAirOptR5PostMod(xaAirOptR4UnboxFixParamFns(xaAirOptR4PtwDeadRetFns(xaAirOptR4SpecRecD2Fns(fns))))
}

// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
func xaAirOptLoopLsrColdDomP(b int64, h int64, blocks any, idom any, fuel int64) any {
	at := xaAirBlkAttrs(alVecRef(blocks, b))
	p := alGet(idom, b)
	if (alTruthy(xaAirOptLicmTagP(at, "cold")) || alTruthy(xaAirOptLicmTagP(at, "pwf-cold"))) {
		return true
	} else if ((b == h) || (fuel <= 0) || (p == nil) || (p == b)) {
		return nil
	} else {
		return xaAirOptLoopLsrColdDomP(p, h, blocks, idom, alWrap((fuel - 1)))
	}
}

// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
func xaAirOptLoopLsrCspScan(blocks any, b int64, nb int64, i int64, insts any, ni int64) any {
	if (i < ni) {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i)))
		return alAnd(
			(!(alEqual(op, "h.catch.enter") || alEqual(op, "h.arena.enter") || alEqual(op, "h.arena.exit"))),
			func() any {
				return xaAirOptLoopLsrCspScan(blocks, b, nb, alWrap((i + 1)), insts, ni)
			},
		)
	} else if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		return alAnd(
			(!(alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "handler")))),
			func() any {
				return xaAirOptLoopLsrCspScan(blocks, alWrap((b + 1)), nb, 0, is, alLen(is))
			},
		)
	}
}

// Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
// local
func xaAirOptLoopLsrRegBit(r any) int64 {
	if alEqual(r, "rax") {
		return 1
	} else if alEqual(r, "rcx") {
		return 2
	} else if alEqual(r, "rdx") {
		return 4
	} else if alEqual(r, "rsi") {
		return 8
	} else if alEqual(r, "rdi") {
		return 16
	} else if alEqual(r, "r8") {
		return 32
	} else if alEqual(r, "r9") {
		return 64
	} else if alEqual(r, "r10") {
		return 128
	} else {
		return 0
	}
}

// Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
// local
func xaAirOptLoopLsrRegsMask(rs any, m int64) int64 {
	if alEq(rs, alSym("all")) {
		return 255
	} else if ((rs == nil) || (m == 255)) {
		return m
	} else {
		return xaAirOptLoopLsrRegsMask(alTail(rs), (m | xaAirOptLoopLsrRegBit(alHead(rs))))
	}
}

// Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
// local
func xaAirOptLoopLsrPop8(m int64, acc int64) int64 {
	if (m == 0) {
		return acc
	} else {
		return xaAirOptLoopLsrPop8((m & alWrap((m - 1))), alWrap((acc + 1)))
	}
}

// Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
// only in `cold` blocks of CSP-eligible functions.
func xaAirOptLoopLsrInstClobMask(ins any, cspHere any) int64 {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	ln := alLen(op)
	c0 := func() any { if (ln > 0) { return alAt(op, 0) }; return 0 }()
	if (c0 == 108) {
		c2 := func() any { if (ln > 2) { return alAt(op, 2) }; return 0 }()
		if ((c2 == 105) &&
			alEqual(op, "l.isa") &&
			alTruthy(func() any {
				ka := xaAirVGetAttr(xaAirInstAttrs(ins), "isa")
				return (pairp(ka) && (alEqual(alTail(ka), "a64-hvc0") || alEqual(alTail(ka), "a64-smc0")))
			}())) {
			return 255
		} else {
			return xaAirOptLoopLsrRegsMask(xaBeX64MirLClobbers(op, c2, xaAirInstArgs(ins), alSym("all")), 0)
		}
	} else if (c0 == 118) {
		return 0
	} else if (c0 == 104) {
		info := xaAirOpInfo(op)
		if ((info == nil) || (!((nth(5, info) & 497) == 0))) {
			return 255
		} else {
			return 0
		}
	} else if (c0 == 99) {
		if (alEqual(op, "call.ext") || alEqual(op, "call.ext.raw") || alEqual(op, "call.clo")) {
			return 255
		} else if alEqual(op, "call.rt") {
			as := xaAirInstArgs(ins)
			nm := xaAirVCalleeName(as)
			na := xaListLen(as)
			nd := xaListLen(xaAirInstDsts(ins))
			if (alEqual(nm, "rt_w1d_hash_seed") && (na == 1) && (nd == 1)) {
				return 0
			} else if ((alEqual(nm, "rt_w1d_in_nursery") || alEqual(nm, "rt_w1d_vec_writable")) &&
				(na == 2) &&
				(nd == 1)) {
				return 128
			} else if (alTruthy(cspHere) &&
				(!(stringp(nm) && alTruthy(xaBeX64RtNogcP(nm)))) &&
				(!(alTruthy(xaAirOptLDpNogcCallP(op, xaAirInstAttrs(ins)))))) {
				return 0
			} else {
				return 255
			}
		} else if (alTruthy(cspHere) && (alEqual(op, "call") || alEqual(op, "call.u"))) {
			return 0
		} else {
			return 255
		}
	} else {
		return 255
	}
}

// Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
func xaAirOptLoopLsrClob(bids any, fn any, blocks any, csp any, mask int64, i int64, insts any, ni int64, cspHere any) int64 {
	if (mask == 255) {
		return 8
	} else if (i < ni) {
		return xaAirOptLoopLsrClob(
			bids,
			fn,
			blocks,
			csp,
			(mask | xaAirOptLoopLsrInstClobMask(alVecRef(insts, i), cspHere)),
			alWrap((i + 1)),
			insts,
			ni,
			cspHere,
		)
	} else if (bids == nil) {
		return xaAirOptLoopLsrPop8(mask, 0)
	} else {
		blk := alVecRef(blocks, alHead(bids))
		dc := xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")
		fa := xaAirFnAttrs(fn)
		is := xaAirBlkInsts(blk)
		csp1 := func() any {
			if (alTruthy(dc) && alEq(csp, alSym("unk"))) {
				return alAnd(
					(!(alTruthy(xaAirOptLicmTagP(fa, "isr")))),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirOptLicmTagP(fa, "acr-preempt")))),
							func() any {
								return xaAirOptLoopLsrCspScan(blocks, 0, alLen(blocks), 0, nil, 0)
							},
						)
					},
				)
			} else {
				return csp
			}
		}()
		return xaAirOptLoopLsrClob(
			alTail(bids),
			fn,
			blocks,
			csp1,
			mask,
			0,
			is,
			alLen(is),
			alAnd(dc, func() any { return csp1 }),
		)
	}
}

// Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
func xaAirOptLoopLsrHdrGp(ps any, n int64) int64 {
	if (ps == nil) {
		return n
	} else {
		return xaAirOptLoopLsrHdrGp(
			alTail(ps),
			func() any { if alEq(xaAirOptLicmRclass(nth(1, alHead(ps))), alSym("gp")) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
func xaAirOptLoopLsrCanonVar(vn any, fx_2 any, d int64) any {
	ins := func() any { if (d >= 8) { return nil }; return xaAirOptLoopDef(vn, fx_2) }()
	if (ins == nil) {
		return vn
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (pairp(as) &&
			alTruthy(xaAirOptLicmVarP(alHead(as))) &&
			(alEqual(op, "l.val.bits") ||
				alEqual(op, "l.fix.word") ||
				alEqual(op, "l.copy") ||
				alEqual(op, "h.refine"))) {
			return xaAirOptLoopLsrCanonVar(nth(1, alHead(as)), fx_2, alWrap((d + 1)))
		} else {
			return vn
		}
	}
}

// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
func xaAirOptLoopLsrRematP(ins any) any {
	return alAnd(
		(!(ins == nil)),
		func() any {
			return func() any {
				op := xaAirOptLicmOpstr(xaAirInstOp(ins))
				as := xaAirInstArgs(ins)
				return alOr(
					alAnd(
						alEqual(op, "h.const"),
						func() any {
							return alAnd(
								pairp(as),
								func() any {
									return alAnd(
										pairp(alHead(as)),
										func() any {
											return func() any {
												tg := alHead(alHead(as))
												return (alEq(tg, alSym("imm-nil")) ||
													alEq(tg, alSym("imm-t")) ||
													(alEq(tg, alSym("imm-i")) &&
														numberp(nth(1, alHead(as))) &&
														(nth(1, alHead(as)) >= -268435456) &&
														(nth(1, alHead(as)) < 268435456)))
											}()
										},
									)
								},
							)
						},
					),
					func() any {
						return alAnd(alEqual(op, "l.add"), func() any { return xaAirOptLicmNoVarsP(as) })
					},
				)
			}()
		},
	)
}

// Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
// local
func xaAirOptLoopLsrSuccsOps(ops any, blkidx any, seen any, acc any) any {
	if (ops == nil) {
		return alCons(seen, acc)
	} else {
		a := alHead(ops)
		bn := func() any {
			if (pairp(a) && alEq(alHead(a), alSym("blk-ref"))) {
				return nth(1, a)
			} else if (pairp(a) &&
				alEq(alHead(a), alSym("sw-arm")) &&
				pairp(nth(2, a)) &&
				alEq(alHead(nth(2, a)), alSym("blk-ref"))) {
				return nth(1, nth(2, a))
			} else {
				return nil
			}
		}()
		tid := func() any { if (bn == nil) { return nil }; return alGet(blkidx, bn) }()
		if (numberp(tid) && (!(alHas(seen, tid)))) {
			return xaAirOptLoopLsrSuccsOps(alTail(ops), blkidx, alPut(seen, tid, true), alCons(tid, acc))
		} else {
			return xaAirOptLoopLsrSuccsOps(alTail(ops), blkidx, seen, acc)
		}
	}
}

// Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
// local
func xaAirOptLoopLsrBlkSuccs(blk any, blkidx any, i int64, insts []any, ni int64, seen any, acc any) any {
	if (i < ni) {
		r := xaAirOptLoopLsrSuccsOps(xaAirInstArgs(alVecRef(insts, i)), blkidx, seen, acc)
		return xaAirOptLoopLsrBlkSuccs(blk, blkidx, alWrap((i + 1)), insts, ni, alHead(r), alTail(r))
	} else {
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return acc
		} else {
			return alTail(xaAirOptLoopLsrSuccsOps(xaAirTermArgs(tm), blkidx, seen, acc))
		}
	}
}

// Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
// local
func xaAirOptLoopLsrAddUnseen(ss any, wl any, reach any) any {
	if (ss == nil) {
		return alCons(wl, reach)
	} else if alHas(reach, alHead(ss)) {
		return xaAirOptLoopLsrAddUnseen(alTail(ss), wl, reach)
	} else {
		return xaAirOptLoopLsrAddUnseen(alTail(ss), alCons(alHead(ss), wl), alPut(reach, alHead(ss), true))
	}
}

// Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
// local
func xaAirOptLoopLsrReach(wl any, blocks any, blkidx any, reach any, succM any, cap_2 int64) any {
	if (alLen(reach) > cap_2) {
		return nil
	} else if (wl == nil) {
		return alCons(reach, succM)
	} else {
		b := alHead(wl)
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		ss := xaAirOptLoopLsrBlkSuccs(blk, blkidx, 0, is, alLen(is), map[any]any{}, nil)
		pr := xaAirOptLoopLsrAddUnseen(ss, alTail(wl), reach)
		return xaAirOptLoopLsrReach(alHead(pr), blocks, blkidx, alTail(pr), alPut(succM, b, ss), cap_2)
	}
}

// Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
// local
func xaAirOptLoopLsrRevReach(rpo any, reach any, acc any) any {
	if (rpo == nil) {
		return acc
	} else if alHas(reach, alHead(rpo)) {
		return xaAirOptLoopLsrRevReach(alTail(rpo), reach, alCons(alHead(rpo), acc))
	} else {
		return xaAirOptLoopLsrRevReach(alTail(rpo), reach, acc)
	}
}

// Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
// local
func xaAirOptLoopLsrOpsUses(ops any, defs any, uses any) any {
	if (ops == nil) {
		return uses
	} else {
		a := alHead(ops)
		if alTruthy(xaAirOptLicmVarP(a)) {
			vn := nth(1, a)
			return xaAirOptLoopLsrOpsUses(
				alTail(ops),
				defs,
				func() any { if (alHas(defs, vn) || alHas(uses, vn)) { return uses }; return alPut(uses, vn, true) }(),
			)
		} else if (pairp(a) && alEq(alHead(a), alSym("blk-ref"))) {
			return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2, a), alTail(ops)), defs, uses)
		} else if (pairp(a) &&
			alEq(alHead(a), alSym("sw-arm")) &&
			pairp(nth(2, a)) &&
			alEq(alHead(nth(2, a)), alSym("blk-ref"))) {
			return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2, nth(2, a)), alTail(ops)), defs, uses)
		} else {
			return xaAirOptLoopLsrOpsUses(alTail(ops), defs, uses)
		}
	}
}

// Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
// local
func xaAirOptLoopLsrBlkUd(insts []any, i int64, ni int64, uses any, defs any) any {
	if (i >= ni) {
		return alCons(uses, defs)
	} else {
		ins := alVecRef(insts, i)
		u1 := xaAirOptLoopLsrOpsUses(xaAirInstArgs(ins), defs, uses)
		d1 := xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirInstDsts(ins), nil), defs)
		return xaAirOptLoopLsrBlkUd(insts, alWrap((i + 1)), ni, u1, d1)
	}
}

// Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
// local
func xaAirOptLoopLsrUdMap(rbids any, blocks any, acc any) any {
	if (rbids == nil) {
		return acc
	} else {
		b := alHead(rbids)
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		pd := xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirBlkParams(blk), nil), map[any]any{})
		ud := xaAirOptLoopLsrBlkUd(is, 0, alLen(is), map[any]any{}, pd)
		u2 := func() any { if (tm == nil) { return alHead(ud) }; return xaAirOptLoopLsrOpsUses(xaAirTermArgs(tm), alTail(ud), alHead(ud)) }()
		return xaAirOptLoopLsrUdMap(alTail(rbids), blocks, alPut(acc, b, alCons(u2, alTail(ud))))
	}
}

// Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
// local
func xaAirOptLoopLsrSuccsIn(ss any, lin any, defs any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		li := alGet(lin, alHead(ss))
		return xaAirOptLoopLsrSuccsIn(
			alTail(ss),
			lin,
			defs,
			func() any { if (li == nil) { return acc }; return xaAirOptLicmLvUnion(mapKeys(li), li, defs, acc) }(),
		)
	}
}

// One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
// local
func xaAirOptLoopLsrLivePass(rbids any, udM any, succM any, lin any, chg any) any {
	if (rbids == nil) {
		return alCons(lin, chg)
	} else {
		b := alHead(rbids)
		ud := alGet(udM, b)
		old := alGet(lin, b)
		in1 := xaAirOptLoopLsrSuccsIn(alGet(succM, b), lin, alTail(ud), alHead(ud))
		grew := ((old == nil) || (!(alLen(in1) == alLen(old))))
		return xaAirOptLoopLsrLivePass(
			alTail(rbids),
			udM,
			succM,
			alPut(lin, b, in1),
			alOr(chg, func() any { return grew }),
		)
	}
}

// Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
// local
func xaAirOptLoopLsrLiveFix(rbids any, udM any, succM any, lin any, k int64, lim int64) any {
	r := xaAirOptLoopLsrLivePass(rbids, udM, succM, lin, nil)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (k >= lim) {
		return nil
	} else {
		return xaAirOptLoopLsrLiveFix(rbids, udM, succM, alHead(r), alWrap((k + 1)), lim)
	}
}

// Counts distinct canonicalized non-rematerializable `'gp` values in `ks` defined outside loop `lp`.
// local
func xaAirOptLoopLsrCountGp(ks any, lp any, fx_2 any, inv any) int64 {
	if (ks == nil) {
		return alLen(inv)
	} else {
		u := xaAirOptLoopLsrCanonVar(alHead(ks), fx_2, 0)
		vt := alVecRef(fx_2, 2)
		st := func() any { if ((!(alHas(inv, u))) && alEq(xaAirOptLicmRclass(xaAirOptLicmTypeOf(u, vt)), alSym("gp"))) { return xaAirOptLicmSite(u, vt, alVecRef(fx_2, 0)) }; return nil }()
		add := (pairp(st) &&
			(!(alHas(alVecRef(lp, 1), nth(0, st)))) &&
			(!(alTruthy(xaAirOptLoopLsrRematP(nth(1, st))))))
		return xaAirOptLoopLsrCountGp(
			alTail(ks),
			lp,
			fx_2,
			func() any { if alTruthy(add) { return alPut(inv, u, true) }; return inv }(),
		)
	}
}

// Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
// Fails closed to 8 if the reachable CFG exceeds the liveness budget.
func xaAirOptLoopLsrInvGp(lp any, fx_2 any) int64 {
	h := alVecRef(lp, 0)
	blocks := alVecRef(fx_2, 0)
	blkidx := alVecRef(fx_2, 1)
	rr := xaAirOptLoopLsrReach(
		[]any{h},
		blocks,
		blkidx,
		alPut(map[any]any{}, h, true),
		map[any]any{},
		512,
	)
	if (rr == nil) {
		return 8
	} else {
		rb0 := xaAirOptLoopLsrRevReach(alVecRef(fx_2, 4), alHead(rr), nil)
		rbids := func() any { if (xaListLen(rb0) == alLen(alHead(rr))) { return rb0 }; return mapKeys(alHead(rr)) }()
		udM := xaAirOptLoopLsrUdMap(rbids, blocks, map[any]any{})
		lin := xaAirOptLoopLsrLiveFix(rbids, udM, alTail(rr), map[any]any{}, 0, 32)
		if (lin == nil) {
			return 8
		} else {
			lh := alGet(lin, h)
			if (lh == nil) {
				return 0
			} else {
				return xaAirOptLoopLsrCountGp(mapKeys(lh), lp, fx_2, map[any]any{})
			}
		}
	}
}

// Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
func xaAirOptR4M4bPreLoop(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptR4M4bPreLoop(alTail(fns), alCons(xaAirM4bOptLFnPre(alHead(fns)), acc))
	}
}

// Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
func xaAirOptR4M4bPostLoop(fns any, roFns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptR4M4bPostLoop(alTail(fns), roFns, alCons(xaAirM4bOptLFnPostRo(alHead(fns), roFns), acc))
	}
}

// Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
// printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
func xaAirOptPtwOrderDump(src any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alTail(pr)
	} else {
		m := alTail(pr)
		nm := xaAirModName(m)
		md := xaAirModData(m)
		at := xaAirModAttrs(m)
		fns0 := xaAirOptKdModPass(xaAirModFuncs(m), md)
		sp := xaAirOptLFnsPreLoop(fns0, nil)
		mp := xaAirOptR4M4bPreLoop(fns0, nil)
		so := xaAirPtwPostFnsData(xaAirPtwModPassSafe(sp, md), md)
		m0 := xaAirIpaSvnmPromoteX64(xaAirOptLInlineRoLoopFns(xaAirIpaLenRangeLMod(xaAirPtwModPassSafe(mp, md), md)))
		mo := xaAirOptR2PostMod(xaAirOptLInlineStraightMod(xaAirOptR4M4bPostLoop(m0, xaAirPwfRoFns(m0, map[any]any{}), nil)))
		return []any{
			xaAirPrintMod(xaAirMkMod(nm, md, sp, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, mp, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, so, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, mo, at)),
		}
	}
}

