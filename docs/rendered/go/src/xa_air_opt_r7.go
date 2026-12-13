// [Alien pure view (go) | 83 fns, 0 structs | 0 effectful]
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

// AIR-L verifier helper for `v.pack` / `v.packh` (hosted in `xa_air_opt_r7` to keep `xa_air_verify` under 3000 LOC).
func xaAirVCheckPack(opstr string, ndsts int64, d0ty any, args any, valtbl any, fnName any, blkName any, src any, errs any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
	a0 := func() any { if (alTruthy(hasTy) && (xaListLen(args) == 3)) { return nth(1, args) }; return nil }()
	a1 := func() any { if (alTruthy(hasTy) && (xaListLen(args) == 3)) { return nth(2, args) }; return nil }()
	t0 := func() any { if (a0 == nil) { return nil }; return xaAirVOpType(a0, valtbl) }()
	t1 := func() any { if (a1 == nil) { return nil }; return xaAirVOpType(a1, valtbl) }()
	e1 := func() any {
		if ((ndsts == 1) &&
			alTruthy(hasTy) &&
			alTruthy(xaAirVVecTypeP(d0ty)) &&
			alEqual(alStr(nth(1, d0ty)), "f64") &&
			(alEqual(nth(2, d0ty), 2) || (alEqual(opstr, "v.pack") && alEqual(nth(2, d0ty), 4))) &&
			alTruthy(xaAirTypeEqP(d0ty, mty))) {
			return errs
		} else {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				alCat(opstr, " must produce (vec f64 2|4) matching imm-type"),
			)
		}
	}()
	v2ty := []any{alSym("vec"), "f64", 2}
	okLanes := func() any {
		if alEqual(opstr, "v.packh") {
			return alAnd(
				(!(t0 == nil)),
				func() any {
					return alAnd(
						(!(t1 == nil)),
						func() any {
							return alAnd(xaAirTypeEqP(t0, v2ty), func() any { return xaAirTypeEqP(t1, v2ty) })
						},
					)
				},
			)
		} else if (alTruthy(xaAirVVecTypeP(d0ty)) && alEqual(nth(2, d0ty), 4)) {
			return alAnd(
				(!(t0 == nil)),
				func() any {
					return alAnd(
						(!(t1 == nil)),
						func() any {
							return alAnd(xaAirTypeEqP(t0, v2ty), func() any { return xaAirTypeEqP(t1, v2ty) })
						},
					)
				},
			)
		} else {
			return alAnd(
				(!(t0 == nil)),
				func() any {
					return alAnd(
						(!(t1 == nil)),
						func() any {
							return alOr(
								(alEqual(alStr(t0), "f64") && alEqual(alStr(t1), "f64")),
								func() any {
									return alAnd(xaAirTypeEqP(t0, v2ty), func() any { return xaAirTypeEqP(t1, v2ty) })
								},
							)
						},
					)
				},
			)
		}
	}()
	if alTruthy(okLanes) {
		return e1
	} else {
		return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " operand type mismatch"))
	}
}

// True when `vnm:i64` is directly defined by `(= (vnm i64) (l.sext (type i64) x:i32))` in `blocks`.
// local
func xaAirR16fwSext32P(vnm string, valtbl any, blocks []any) bool {
	se := alGet(valtbl, vnm)
	sb := func() any { if (se == nil) { return -1 }; return nth(3, se) }()
	si := func() any { if (se == nil) { return -1 }; return nth(4, se) }()
	return (numberp(sb) &&
		(sb >= 0) &&
		numberp(si) &&
		(si >= 0) &&
		alTruthy(func() any {
			sins := alVecRef(xaAirBlkInsts(alVecRef(blocks, sb)), si)
			sas := xaAirInstArgs(sins)
			return (alEqual(xaAirOptLicmOpstr(xaAirInstOp(sins)), "l.sext") &&
				(xaListLen(sas) == 2) &&
				alEq(xaAirVOpTag(nth(0, sas)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, sas))), "i64") &&
				alEq(xaAirVOpTag(nth(1, sas)), alSym("var")) &&
				alEqual(alStr(xaAirVOpType(nth(1, sas), valtbl)), "i32"))
		}()))
}

// local
func xaAirR16fwOpI32P(op any, valtbl any, blocks []any) bool {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		return xaAirR16fwSext32P(xaAirVOpArg1(op), valtbl, blocks)
	} else if (alEq(tg, alSym("imm-i")) && alTruthy(xaAirS3FixnumP(xaAirVOpArg1(op)))) {
		return ((xaAirVOpArg1(op) >= -2147483648) && (xaAirVOpArg1(op) <= 2147483647))
	} else {
		return nil
	}
}

// local
func xaAirR16fwPidx(ps any, nm string, i int64) int64 {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), nm) {
		return i
	} else {
		return xaAirR16fwPidx(alTail(ps), nm, alWrap((i + 1)))
	}
}

// local
func xaAirR16fwOpsOk(ops any, bnm string, pidx int64, valtbl any, blocks []any, cnt int64) int64 {
	if (ops == nil) {
		return cnt
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), bnm)) {
			as := xaAirVOpArg2(a)
			if ((pidx < xaListLen(as)) && alTruthy(xaAirR16fwOpI32P(nth(pidx, as), valtbl, blocks))) {
				return xaAirR16fwOpsOk(alTail(ops), bnm, pidx, valtbl, blocks, alWrap((cnt + 1)))
			} else {
				return -1
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR16fwOpsOk(alCons(nth(2, a), alTail(ops)), bnm, pidx, valtbl, blocks, cnt)
		} else {
			return xaAirR16fwOpsOk(alTail(ops), bnm, pidx, valtbl, blocks, cnt)
		}
	}
}

// local
func xaAirR16fwEdgesOk(blocks []any, b int64, nb int64, bnm string, pidx int64, valtbl any, cnt int64) int64 {
	if (b >= nb) {
		return cnt
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		if (tm == nil) {
			return xaAirR16fwEdgesOk(blocks, alWrap((b + 1)), nb, bnm, pidx, valtbl, cnt)
		} else {
			c1 := xaAirR16fwOpsOk(xaAirTermArgs(tm), bnm, pidx, valtbl, blocks, cnt)
			if (c1 < 0) {
				return -1
			} else {
				return xaAirR16fwEdgesOk(blocks, alWrap((b + 1)), nb, bnm, pidx, valtbl, c1)
			}
		}
	}
}

// True when `vnm:i64` is a non-entry, non-handler, non-inst-target block param whose EVERY incoming edge
// passes a direct `sext32` var or `i32`-range immediate (`[-2^31, 2^31-1]`, zero cyclic self-refs).
// local
func xaAirR16fwBpI32P(vnm string, valtbl any, blocks []any) bool {
	se := alGet(valtbl, vnm)
	sb := func() any { if (se == nil) { return -1 }; return nth(3, se) }()
	si := func() any { if (se == nil) { return -1 }; return nth(4, se) }()
	nb := alLen(blocks)
	if (!(numberp(sb) && (sb > 0) && (sb < nb) && ((!numberp(si)) || (si < 0)))) {
		return nil
	} else {
		blk := alVecRef(blocks, sb)
		bnm := alStr(xaAirBlkName(blk))
		ps := xaAirBlkParams(blk)
		pidx := xaAirR16fwPidx(ps, vnm, 0)
		return ((pidx >= 0) &&
			alEqual(alStr(xaAirVParamType(nth(pidx, ps))), "i64") &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			(!(alHas(xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{}), bnm))) &&
			(xaAirR16fwEdgesOk(blocks, 0, nb, bnm, pidx, valtbl, 0) >= 1))
	}
}

// True when `w-nm` (operand of `l.fix.word`) is `(= (w-nm i64) (l.shl sx (i 3)))` where `sx:i64` is provably in `[-2^31, 2^31-1]`.
func xaAirOptR16FixwordI32P(wNm string, valtbl any, blocks []any) bool {
	we := alGet(valtbl, wNm)
	wb := func() any { if (we == nil) { return -1 }; return nth(3, we) }()
	wi := func() any { if (we == nil) { return -1 }; return nth(4, we) }()
	return (numberp(wb) &&
		(wb >= 0) &&
		numberp(wi) &&
		(wi >= 0) &&
		alTruthy(func() any {
			wins := alVecRef(xaAirBlkInsts(alVecRef(blocks, wb)), wi)
			wds := xaAirInstDsts(wins)
			was := xaAirInstArgs(wins)
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(wins)), "l.shl"),
				func() any {
					return alAnd(
						pairp(wds),
						func() any {
							return alAnd(
								(alTail(wds) == nil),
								func() any {
									return alAnd(
										alEqual(alStr(xaAirVDstType(alHead(wds))), "i64"),
										func() any {
											return alAnd(
												(xaListLen(was) == 2),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(0, was)), alSym("var")),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(1, was)), alSym("imm-i")),
																func() any {
																	return alAnd(
																		alEqual(xaAirVOpArg1(nth(1, was)), 3),
																		func() any {
																			return func() any {
																				sx := xaAirVOpArg1(nth(0, was))
																				return alOr(
																					xaAirR16fwSext32P(sx, valtbl, blocks),
																					func() any {
																						return xaAirR16fwBpI32P(sx, valtbl, blocks)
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
		}()))
}

// True when `ins` is `(l.fix.word w)` with explicit `(attr tag0 t)` (proves low 3 bits == 0, i.e., `"fix"`).
func xaAirOptR16FixwordTag0P(ins any) bool {
	return (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word") &&
		alTruthy(xaAirR5ubTag0TrueP(xaAirInstAttrs(ins))))
}

// local
func xaAirR16ilSmallCands(fns any, ptwM any, badM any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		ok0 := alAnd(
			alHas(ptwM, nm),
			func() any {
				return alAnd(
					(!(alHas(badM, nm))),
					func() any {
						return alAnd(
							xaAirOptLicmTagP(at, "loop-opt"),
							func() any {
								return ((!(alTruthy(xaAirVHasAttrP(at, "opt-size")))) &&
									(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))) &&
									(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))) &&
									(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
									(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))) &&
									(xaListLen(xaAirFnRets(fn)) == 1) &&
									(nb >= 1) &&
									(nb <= 24) &&
									(xaListLen(xaAirBlkParams(alVecRef(blocks, 0))) == xaListLen(xaAirFnParams(fn))))
							},
						)
					},
				)
			},
		)
		ni := func() any { if alTruthy(ok0) { return xaAirR3ipBlksOk(blocks, 0, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), 0) }; return -1 }()
		return xaAirR16ilSmallCands(
			alTail(fns),
			ptwM,
			badM,
			func() any { if ((ni >= 0) && (ni <= 80)) { return alPut(acc, nm, alCons(fn, ni)) }; return acc }(),
		)
	}
}

// local
func xaAirR16ilLoop(fn any, cands any, rem int64, budget int64) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	ceff := func() any {
		v := xaAirFnEffects(fn)
		if numberp(v) {
			return v
		} else {
			return 0
		}
	}()
	if ((rem <= 0) || (budget <= 0) || (nb > 2400)) {
		return fn
	} else {
		hit := xaAirOptLlFindSiteEx(
			0,
			nb,
			xaAirFnName(fn),
			xaAirFnRets(fn),
			ceff,
			blocks,
			xaAirFnValtbl(fn),
			cands,
			budget,
			2600,
			nil,
		)
		if (hit == nil) {
			return fn
		} else {
			return xaAirR16ilLoop(
				xaAirOptLlApplyPub(fn, hit),
				cands,
				alWrap((rem - 1)),
				alWrap((budget - nth(4, hit))),
			)
		}
	}
}

// local
func xaAirR16ilMap(fns any, ptwM any, cands any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		ok := alAnd(
			alHas(ptwM, nm),
			func() any {
				return alAnd(
					xaAirOptLicmTagP(at, "loop-opt"),
					func() any {
						return ((!(alTruthy(xaAirVHasAttrP(at, "opt-size")))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "pure")))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "noalloc")))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "total")))) &&
							(!(alTruthy(xaAirOptHasHandlerP(blocks, 0, alLen(blocks))))))
					},
				)
			},
		)
		f1 := func() any { if alTruthy(ok) { return xaAirR16ilLoop(fn, cands, 24, 1600) }; return fn }()
		f2 := func() any { if alEq(f1, fn) { return fn }; return xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(f1))) }()
		return xaAirR16ilMap(alTail(fns), ptwM, cands, alCons(f2, acc))
	}
}

func xaAirOptR16InlLeafPwfFns(fns any, ptwM any) any {
	if (alLen(ptwM) == 0) {
		return fns
	} else {
		bad0 := alTail(xaAirR3lpScanCFns(fns, map[any]any{}, map[any]any{}))
		cands := xaAirR16ilSmallCands(fns, ptwM, bad0, map[any]any{})
		if (alLen(cands) == 0) {
			return fns
		} else {
			return xaAirR16ilMap(fns, ptwM, cands, nil)
		}
	}
}

// local
func xaAirR16dsPureOrLoadP(ins any) bool {
	return ((xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil) &&
		alTruthy(func() any {
			op := alStr(xaAirInstOp(ins))
			return (alEqual(op, "l.fadd") ||
				alEqual(op, "l.fsub") ||
				alEqual(op, "l.fmul") ||
				alEqual(op, "l.fdiv") ||
				alEqual(op, "l.fsqrt") ||
				alEqual(op, "l.fneg") ||
				alEqual(op, "l.fabs") ||
				alEqual(op, "l.bitcast") ||
				alEqual(op, "l.load") ||
				alEqual(op, "v.load") ||
				alEqual(op, "v.add") ||
				alEqual(op, "v.sub") ||
				alEqual(op, "v.mul") ||
				alEqual(op, "v.div") ||
				alEqual(op, "v.sqrt") ||
				alEqual(op, "v.broadcast") ||
				alEqual(op, "v.pack") ||
				alEqual(op, "v.packh") ||
				alEqual(op, "v.extract") ||
				alEqual(op, "l.add") ||
				alEqual(op, "l.sub") ||
				alEqual(op, "l.mul") ||
				alEqual(op, "l.sext") ||
				alEqual(op, "l.zext") ||
				alEqual(op, "l.trunc") ||
				alEqual(op, "h.const"))
		}()))
}

// local
func xaAirR16dsNostoreRangeP(iv []any, lo int64, hi int64) bool {
	if (lo > hi) {
		return true
	} else if (!(alTruthy(xaAirR16dsPureOrLoadP(alVecRef(iv, lo))))) {
		return nil
	} else {
		return xaAirR16dsNostoreRangeP(iv, alWrap((lo + 1)), hi)
	}
}

// Recursively collect all SSA `var` names referenced anywhere in operand list `as`, descending into
// composite CFG edge operands (`blk-ref` argument lists and `sw-arm` target refs) so `ext-m` never misses
// a variable passed to a successor block parameter on `jump`, `br`, or `switch`!
// local
func xaAirR16dsVarArgs(as any, acc any) any {
	if (as == nil) {
		return acc
	} else {
		a := alHead(as)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			return xaAirR16dsVarArgs(alTail(as), alCons(xaAirVOpArg1(a), acc))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR16dsVarArgs(xaAppendFast(xaAirVOpArg2(a), alTail(as)), acc)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR16dsVarArgs(alCons(nth(2, a), alTail(as)), acc)
		} else {
			return xaAirR16dsVarArgs(alTail(as), acc)
		}
	}
}

// local
func xaAirR16dsAddUses(vs any, idx int64, um any) any {
	if (vs == nil) {
		return um
	} else {
		v := alHead(vs)
		cur := alGet(um, v)
		return xaAirR16dsAddUses(alTail(vs), idx, alPut(um, v, alCons(idx, cur)))
	}
}

// local
func xaAirR16dsAddSet(vs any, sm any) any {
	if (vs == nil) {
		return sm
	} else {
		return xaAirR16dsAddSet(alTail(vs), alPut(sm, alHead(vs), true))
	}
}

// local
func xaAirR16dsExtBlk(iv []any, i int64, n int64, sm any) any {
	if (i >= n) {
		return sm
	} else {
		return xaAirR16dsExtBlk(
			iv,
			alWrap((i + 1)),
			n,
			xaAirR16dsAddSet(xaAirR16dsVarArgs(xaAirInstArgs(alVecRef(iv, i)), nil), sm),
		)
	}
}

// local
func xaAirR16dsExtUses(blks []any, k int64, nb int64, skip int64, sm any) any {
	if (k >= nb) {
		return sm
	} else {
		blk := alVecRef(blks, k)
		tm := xaAirBlkTerm(blk)
		s1 := func() any { if (tm == nil) { return sm }; return xaAirR16dsAddSet(xaAirR16dsVarArgs(xaAirTermArgs(tm), nil), sm) }()
		s2 := func() any {
			if (k == skip) {
				return s1
			} else {
				iv := xaAirBlkInsts(blk)
				return xaAirR16dsExtBlk(iv, 0, alLen(iv), s1)
			}
		}()
		return xaAirR16dsExtUses(blks, alWrap((k + 1)), nb, skip, s2)
	}
}

// local
func xaAirR16dsScanBlk(iv []any, i int64, n int64, dm any, um any, nsq int64, ndv int64) any {
	if (i >= n) {
		return []any{dm, um, nsq, ndv}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		dm1 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alPut(dm, xaAirVDstName(alHead(ds)), i) }; return dm }()
		um1 := xaAirR16dsAddUses(xaAirR16dsVarArgs(xaAirInstArgs(ins), nil), i, um)
		return xaAirR16dsScanBlk(
			iv,
			alWrap((i + 1)),
			n,
			dm1,
			um1,
			func() any { if alEqual(op, "l.fsqrt") { return alWrap((nsq + 1)) }; return nsq }(),
			func() any { if alEqual(op, "l.fdiv") { return alWrap((ndv + 1)) }; return ndv }(),
		)
	}
}

// local
func xaAirR16dsF64DstNm(ins any) any {
	ds := xaAirInstDsts(ins)
	if (pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(alStr(xaAirVDstType(alHead(ds))), "f64") &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil)) {
		return xaAirVDstName(alHead(ds))
	} else {
		return nil
	}
}

// local
func xaAirR16dsF64VarNm(opnd any, vt any) any {
	if (alEq(xaAirVOpTag(opnd), alSym("var")) && alEqual(alStr(xaAirVOpType(opnd, vt)), "f64")) {
		return xaAirVOpArg1(opnd)
	} else {
		return nil
	}
}

// Backward intra-block slice `S` in `[lo..j-1]` needed to compute worklist `wl`; returns `nil` if it hits `<= lo`
// (depends on lane 1 at `lo`), exceeds `24` insts, or hits any non-hoistable instruction.
// local
func xaAirR16dsSlice(iv []any, lo int64, dm any, wl any, sl any, cnt int64) any {
	if (cnt > 24) {
		return nil
	} else if (wl == nil) {
		return sl
	} else {
		v := alHead(wl)
		d := alGet(dm, v)
		if (d == nil) {
			return xaAirR16dsSlice(iv, lo, dm, alTail(wl), sl, cnt)
		} else if (d < lo) {
			return xaAirR16dsSlice(iv, lo, dm, alTail(wl), sl, cnt)
		} else if (d == lo) {
			return nil
		} else if alHas(sl, d) {
			return xaAirR16dsSlice(iv, lo, dm, alTail(wl), sl, cnt)
		} else if (!(alTruthy(xaAirR16dsPureOrLoadP(alVecRef(iv, d))))) {
			return nil
		} else {
			return xaAirR16dsSlice(
				iv,
				lo,
				dm,
				xaAirR16dsVarArgs(xaAirInstArgs(alVecRef(iv, d)), alTail(wl)),
				alPut(sl, d, true),
				alWrap((cnt + 1)),
			)
		}
	}
}

// Return `(idx dst-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fmul x v)` or `(l.fmul v x)`.
// local
func xaAirR16dsMatchMul(iv []any, v string, x string, um any, extM any, vt any) any {
	if alHas(extM, v) {
		return nil
	} else {
		us := alGet(um, v)
		if (!(pairp(us) && (alTail(us) == nil))) {
			return nil
		} else {
			k := alHead(us)
			ins := alVecRef(iv, k)
			dnm := xaAirR16dsF64DstNm(ins)
			as := xaAirInstArgs(ins)
			if ((!(dnm == nil)) && alEqual(alStr(xaAirInstOp(ins)), "l.fmul") && (xaListLen(as) == 2)) {
				a0 := xaAirR16dsF64VarNm(nth(0, as), vt)
				a1 := xaAirR16dsF64VarNm(nth(1, as), vt)
				if ((alEqual(a0, x) && alEqual(a1, v)) || (alEqual(a0, v) && alEqual(a1, x))) {
					return []any{k, dnm}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Return `(idx dst-nm num-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fdiv num v)`.
// local
func xaAirR16dsMatchDiv(iv []any, v string, um any, extM any, vt any) any {
	if alHas(extM, v) {
		return nil
	} else {
		us := alGet(um, v)
		if (!(pairp(us) && (alTail(us) == nil))) {
			return nil
		} else {
			k := alHead(us)
			ins := alVecRef(iv, k)
			dnm := xaAirR16dsF64DstNm(ins)
			as := xaAirInstArgs(ins)
			if ((!(dnm == nil)) && alEqual(alStr(xaAirInstOp(ins)), "l.fdiv") && (xaListLen(as) == 2)) {
				a0 := xaAirR16dsF64VarNm(nth(0, as), vt)
				a1 := xaAirR16dsF64VarNm(nth(1, as), vt)
				if ((!(a0 == nil)) && alEqual(a1, v)) {
					return []any{k, dnm, a0}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR16dsAvailP(v string, i int64, dm any, sl any) any {
	d := alGet(dm, v)
	return ((d == nil) || (d < i) || alHas(sl, d))
}

// local
func xaAirR16dsConstMemInfo(ins any) any {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	if ((alEqual(op, "l.store") || alEqual(op, "v.store")) &&
		(xaListLen(as) == 4) &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
		sz := xaAirR2mTySz(xaAirVOpArg1(nth(0, as)))
		if (sz > 0) {
			return []any{alSym("st"), xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)), sz}
		} else {
			return nil
		}
	} else if ((alEqual(op, "l.load") || alEqual(op, "v.load")) &&
		(xaListLen(as) == 3) &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
		sz := xaAirR2mTySz(xaAirVOpArg1(nth(0, as)))
		if (sz > 0) {
			return []any{alSym("ld"), xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)), sz}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// local
func xaAirR16dsScanRangeStores(iv []any, lo int64, hi int64, acc any) any {
	if (lo > hi) {
		return alCons(true, acc)
	} else {
		ins := alVecRef(iv, lo)
		if alTruthy(xaAirR16dsPureOrLoadP(ins)) {
			return xaAirR16dsScanRangeStores(iv, alWrap((lo + 1)), hi, acc)
		} else {
			mi := xaAirR16dsConstMemInfo(ins)
			if (pairp(mi) && alEq(alHead(mi), alSym("st"))) {
				return xaAirR16dsScanRangeStores(iv, alWrap((lo + 1)), hi, alCons(mi, acc))
			} else {
				return alCons(nil, nil)
			}
		}
	}
}

// Overflow-safe byte-interval disjointness: bounds offsets to `[0, 2^59]` (`<= 576460752303423488`)
// and sizes to `(0, 64]` so `(fx+ off sz)` can never overflow Stage-0 fixnums (`[-2^60, 2^60-1]`).
// local
func xaAirR16dsLdDisjointStsP(ldMi any, sts any) any {
	if (sts == nil) {
		return true
	} else {
		st := alHead(sts)
		lb := nth(1, ldMi)
		lo := nth(2, ldMi)
		ls := nth(3, ldMi)
		sb := nth(1, st)
		so := nth(2, st)
		ss := nth(3, st)
		if (alEqual(lb, sb) &&
			(lo >= 0) &&
			(lo <= 576460752303423488) &&
			(ls > 0) &&
			(ls <= 64) &&
			(so >= 0) &&
			(so <= 576460752303423488) &&
			(ss > 0) &&
			(ss <= 64) &&
			((alWrap((lo + ls)) <= so) || (alWrap((so + ss)) <= lo))) {
			return xaAirR16dsLdDisjointStsP(ldMi, alTail(sts))
		} else {
			return nil
		}
	}
}

// local
func xaAirR16dsSliceMemOkP(iv []any, ks any, sts any) any {
	if (ks == nil) {
		return true
	} else {
		ins := alVecRef(iv, alHead(ks))
		op := alStr(xaAirInstOp(ins))
		if (alEqual(op, "l.load") || alEqual(op, "v.load")) {
			mi := xaAirR16dsConstMemInfo(ins)
			if (pairp(mi) && alEq(alHead(mi), alSym("ld")) && alTruthy(xaAirR16dsLdDisjointStsP(mi, sts))) {
				return xaAirR16dsSliceMemOkP(iv, alTail(ks), sts)
			} else {
				return nil
			}
		} else {
			return xaAirR16dsSliceMemOkP(iv, alTail(ks), sts)
		}
	}
}

// local
func xaAirR16dsUsesInSetP(us any, sl any, j int64) bool {
	if (us == nil) {
		return true
	} else {
		u := alHead(us)
		if ((u == j) || alHas(sl, u)) {
			return xaAirR16dsUsesInSetP(alTail(us), sl, j)
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR16dsTrySqrtPair(iv []any, i int64, j int64, dm any, um any, extM any, vt any) any {
	ins1 := alVecRef(iv, i)
	ins2 := alVecRef(iv, j)
	s1 := xaAirR16dsF64DstNm(ins1)
	s2 := xaAirR16dsF64DstNm(ins2)
	as1 := xaAirInstArgs(ins1)
	as2 := xaAirInstArgs(ins2)
	x1 := func() any { if ((!(s1 == nil)) && (xaListLen(as1) == 1)) { return xaAirR16dsF64VarNm(alHead(as1), vt) }; return nil }()
	x2 := func() any { if ((!(s2 == nil)) && (xaListLen(as2) == 1)) { return xaAirR16dsF64VarNm(alHead(as2), vt) }; return nil }()
	sr := func() any { if ((x1 == nil) || (x2 == nil)) { return alCons(nil, nil) }; return xaAirR16dsScanRangeStores(iv, alWrap((i + 1)), alWrap((j - 1)), nil) }()
	if (!alTruthy(alHead(sr))) {
		return nil
	} else {
		sl := xaAirR16dsSlice(iv, i, dm, []any{x2}, map[any]any{}, 0)
		if ((sl == nil) ||
			(pairp(alTail(sr)) && (!(alTruthy(xaAirR16dsSliceMemOkP(iv, mapKeys(sl), alTail(sr))))))) {
			return nil
		} else {
			m1 := xaAirR16dsMatchMul(iv, s1, x1, um, extM, vt)
			m2 := func() any { if (m1 == nil) { return nil }; return xaAirR16dsMatchMul(iv, s2, x2, um, extM, vt) }()
			useMul := alAnd(
				(!(m1 == nil)),
				func() any {
					return alAnd(
						(!(m2 == nil)),
						func() any {
							return alHead(xaAirR16dsScanRangeStores(
								iv,
								alWrap((i + 1)),
								func() any { if (alHead(m1) > alHead(m2)) { return alHead(m1) }; return alHead(m2) }(),
								nil,
							))
						},
					)
				},
			)
			d1 := func() any { if alTruthy(useMul) { return nth(1, m1) }; return s1 }()
			d2 := func() any { if alTruthy(useMul) { return nth(1, m2) }; return s2 }()
			dv1 := xaAirR16dsMatchDiv(iv, d1, um, extM, vt)
			dv2 := func() any { if (dv1 == nil) { return nil }; return xaAirR16dsMatchDiv(iv, d2, um, extM, vt) }()
			useDiv := alAnd(
				(!(dv1 == nil)),
				func() any {
					return alAnd(
						(!(dv2 == nil)),
						func() any {
							return alAnd(
								xaAirR16dsAvailP(nth(2, dv1), i, dm, map[any]any{}),
								func() any {
									return alAnd(
										xaAirR16dsAvailP(nth(2, dv2), i, dm, sl),
										func() any {
											return alHead(xaAirR16dsScanRangeStores(
												iv,
												alWrap((i + 1)),
												func() any { if (alHead(dv1) > alHead(dv2)) { return alHead(dv1) }; return alHead(dv2) }(),
												nil,
											))
										},
									)
								},
							)
						},
					)
				},
			)
			return []any{
				alSym("sqrt"),
				i,
				j,
				sl,
				x1,
				x2,
				s1,
				s2,
				func() any { if alTruthy(useMul) { return m1 }; return nil }(),
				func() any { if alTruthy(useMul) { return m2 }; return nil }(),
				func() any { if alTruthy(useDiv) { return dv1 }; return nil }(),
				func() any { if alTruthy(useDiv) { return dv2 }; return nil }(),
			}
		}
	}
}

// local
func xaAirR16dsFindJ(iv []any, i int64, j int64, n int64, dm any, um any, extM any, vt any) any {
	if (j >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(alVecRef(iv, j))), "l.fsqrt") {
		h := xaAirR16dsTrySqrtPair(iv, i, j, dm, um, extM, vt)
		if (!(h == nil)) {
			return h
		} else {
			return xaAirR16dsFindJ(iv, i, alWrap((j + 1)), n, dm, um, extM, vt)
		}
	} else {
		return xaAirR16dsFindJ(iv, i, alWrap((j + 1)), n, dm, um, extM, vt)
	}
}

// local
func xaAirR16dsFindPair(iv []any, i int64, n int64, dm any, um any, extM any, vt any) any {
	if (i >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(alVecRef(iv, i))), "l.fsqrt") {
		h := xaAirR16dsFindJ(iv, i, alWrap((i + 1)), n, dm, um, extM, vt)
		if (!(h == nil)) {
			return h
		} else {
			return xaAirR16dsFindPair(iv, alWrap((i + 1)), n, dm, um, extM, vt)
		}
	} else {
		return xaAirR16dsFindPair(iv, alWrap((i + 1)), n, dm, um, extM, vt)
	}
}

// Compute exact moved subset `move-m` backwards from `j-1` down to `i+1`: an instruction `k` in `sl`
// can be moved (deleted at its original site) iff it has zero external uses AND every intra-block use
// is either `j` or another instruction ALREADY in `move-m`. Otherwise it is cloned in the hoisted slice
// and kept in place after `i` so its inputs do not stay live across lane-1's body!
// local
func xaAirR16dsCalcMove(iv []any, k int64, i int64, j int64, sl any, um any, extM any, moveM any) any {
	if (k <= i) {
		return moveM
	} else if (!(alHas(sl, k))) {
		return xaAirR16dsCalcMove(iv, alWrap((k - 1)), i, j, sl, um, extM, moveM)
	} else {
		ds := xaAirInstDsts(alVecRef(iv, k))
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return "" }()
		mv := alAnd(
			(!(alEqual(dnm, ""))),
			func() any {
				return alAnd(
					(!(alHas(extM, dnm))),
					func() any {
						return xaAirR16dsUsesInSetP(alGet(um, dnm), moveM, j)
					},
				)
			},
		)
		return xaAirR16dsCalcMove(
			iv,
			alWrap((k - 1)),
			i,
			j,
			sl,
			um,
			extM,
			func() any { if alTruthy(mv) { return alPut(moveM, k, true) }; return moveM }(),
		)
	}
}

// local
func xaAirR16dsEmitSlice(iv []any, k int64, j int64, sl any, moveM any, vt any, taken any, csub any, acc any) any {
	if (k >= j) {
		return []any{acc, csub, taken}
	} else if (!(alHas(sl, k))) {
		return xaAirR16dsEmitSlice(iv, alWrap((k + 1)), j, sl, moveM, vt, taken, csub, acc)
	} else {
		ins0 := alVecRef(iv, k)
		ds := xaAirInstDsts(ins0)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alHead(ds) }; return nil }()
		dnm := func() any { if (d0 == nil) { return "" }; return xaAirVDstName(d0) }()
		dty := func() any { if (d0 == nil) { return nil }; return xaAirVDstType(d0) }()
		as1 := func() any { if (alLen(csub) == 0) { return xaAirInstArgs(ins0) }; return xaAirOptSubstOps(xaAirInstArgs(ins0), csub, nil) }()
		if alHas(moveM, k) {
			ins1 := xaAirMkInst(ds, xaAirInstOp(ins0), as1, nil, nil, nil)
			return xaAirR16dsEmitSlice(iv, alWrap((k + 1)), j, sl, moveM, vt, taken, csub, alCons(ins1, acc))
		} else {
			cnm := xaAirOptLoopFreshBlk("_r16c_", "", k, vt, taken)
			ins1 := xaAirMkInst([]any{[]any{cnm, dty}}, xaAirInstOp(ins0), as1, nil, nil, nil)
			return xaAirR16dsEmitSlice(
				iv,
				alWrap((k + 1)),
				j,
				sl,
				moveM,
				vt,
				alPut(taken, cnm, true),
				alPut(csub, dnm, []any{alSym("var"), cnm}),
				alCons(ins1, acc),
			)
		}
	}
}

// local
func xaAirR16dsCopyRest(iv []any, k int64, n int64, skipM any, acc any) any {
	if (k >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR16dsCopyRest(
			iv,
			alWrap((k + 1)),
			n,
			skipM,
			func() any { if alHas(skipM, k) { return acc }; return alCons(alVecRef(iv, k), acc) }(),
		)
	}
}

// local
func xaAirR16dsCopyPre(iv []any, k int64, hi int64, acc any) any {
	if (k >= hi) {
		return acc
	} else {
		return xaAirR16dsCopyPre(iv, alWrap((k + 1)), hi, alCons(alVecRef(iv, k), acc))
	}
}

// local
func xaAirR16dsSubstNm(nm string, csub any) any {
	v := alGet(csub, nm)
	if (v == nil) {
		return nm
	} else {
		return xaAirVOpArg1(v)
	}
}

// local
func xaAirR16dsApply(iv []any, hit any, um any, extM any, vt any, taken any) any {
	i := nth(1, hit)
	j := nth(2, hit)
	sl := nth(3, hit)
	x1 := nth(4, hit)
	x20 := nth(5, hit)
	s1 := nth(6, hit)
	s2 := nth(7, hit)
	m1 := nth(8, hit)
	m2 := nth(9, hit)
	dv1 := nth(10, hit)
	dv2 := nth(11, hit)
	vty := []any{alSym("vec"), "f64", 2}
	moveM := xaAirR16dsCalcMove(iv, alWrap((j - 1)), i, j, sl, um, extM, map[any]any{})
	sr := xaAirR16dsEmitSlice(
		iv,
		alWrap((i + 1)),
		j,
		sl,
		moveM,
		vt,
		taken,
		map[any]any{},
		xaAirR16dsCopyPre(iv, 0, i, nil),
	)
	pre := nth(0, sr)
	csub := nth(1, sr)
	t0 := nth(2, sr)
	x2 := xaAirR16dsSubstNm(x20, csub)
	vx := xaAirOptLoopFreshBlk("_r16px_", "", i, vt, t0)
	t1 := alPut(t0, vx, true)
	vs := xaAirOptLoopFreshBlk("_r16sq_", "", i, vt, t1)
	t2 := alPut(t1, vs, true)
	iPk := xaAirMkInst(
		[]any{[]any{vx, vty}},
		"v.pack",
		[]any{[]any{alSym("imm-type"), vty}, []any{alSym("var"), x1}, []any{alSym("var"), x2}},
		nil,
		nil,
		nil,
	)
	iSq := xaAirMkInst([]any{[]any{vs, vty}}, "v.sqrt", []any{[]any{alSym("var"), vx}}, nil, nil, nil)
	a0 := alCons(iSq, alCons(iPk, pre))
	sk0 := alPut(alPut(moveM, i, true), j, true)
	mr := func() any {
		if (m1 == nil) {
			return []any{vs, a0, sk0, t2}
		} else {
			vp := xaAirOptLoopFreshBlk("_r16mp_", "", i, vt, t2)
			t3 := alPut(t2, vp, true)
			iMp := xaAirMkInst(
				[]any{[]any{vp, vty}},
				"v.mul",
				[]any{[]any{alSym("var"), vx}, []any{alSym("var"), vs}},
				nil,
				nil,
				nil,
			)
			return []any{vp, alCons(iMp, a0), alPut(alPut(sk0, alHead(m1), true), alHead(m2), true), t3}
		}
	}()
	vcur := nth(0, mr)
	a1 := nth(1, mr)
	sk1 := nth(2, mr)
	t4 := nth(3, mr)
	dr := func() any {
		if (dv1 == nil) {
			o1 := func() any { if (m1 == nil) { return s1 }; return nth(1, m1) }()
			o2 := func() any { if (m1 == nil) { return s2 }; return nth(1, m2) }()
			return []any{vcur, o1, o2, a1, sk1, t4}
		} else {
			n1 := nth(2, dv1)
			n2 := xaAirR16dsSubstNm(nth(2, dv2), csub)
			vn := xaAirOptLoopFreshBlk("_r16dn_", "", i, vt, t4)
			t5 := alPut(t4, vn, true)
			vm := xaAirOptLoopFreshBlk("_r16dv_", "", i, vt, t5)
			t6 := alPut(t5, vm, true)
			iN := func() any {
				if alEqual(n1, n2) {
					return xaAirMkInst(
						[]any{[]any{vn, vty}},
						"v.broadcast",
						[]any{[]any{alSym("imm-type"), vty}, []any{alSym("var"), n1}},
						nil,
						nil,
						nil,
					)
				} else {
					return xaAirMkInst(
						[]any{[]any{vn, vty}},
						"v.pack",
						[]any{[]any{alSym("imm-type"), vty}, []any{alSym("var"), n1}, []any{alSym("var"), n2}},
						nil,
						nil,
						nil,
					)
				}
			}()
			iDv := xaAirMkInst(
				[]any{[]any{vm, vty}},
				"v.div",
				[]any{[]any{alSym("var"), vn}, []any{alSym("var"), vcur}},
				nil,
				nil,
				nil,
			)
			return []any{
				vm,
				nth(1, dv1),
				nth(1, dv2),
				alCons(iDv, alCons(iN, a1)),
				alPut(alPut(sk1, alHead(dv1), true), alHead(dv2), true),
				t6,
			}
		}
	}()
	vf := nth(0, dr)
	o1 := nth(1, dr)
	o2 := nth(2, dr)
	a2 := nth(3, dr)
	sk2 := nth(4, dr)
	t7 := nth(5, dr)
	iE0 := xaAirMkInst(
		[]any{[]any{o1, "f64"}},
		"v.extract",
		[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vf}, []any{alSym("imm-i"), 0}},
		nil,
		nil,
		nil,
	)
	iE1 := xaAirMkInst(
		[]any{[]any{o2, "f64"}},
		"v.extract",
		[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vf}, []any{alSym("imm-i"), 1}},
		nil,
		nil,
		nil,
	)
	return alCons(xaAirR16dsCopyRest(iv, alWrap((i + 1)), alLen(iv), sk2, alCons(iE1, alCons(iE0, a2))), t7)
}

// local
func xaAirR16dsBlkRounds(iv []any, extM any, vt any, taken any, rem int64, chg any) any {
	if (rem <= 0) {
		return []any{iv, taken, chg}
	} else {
		sc := xaAirR16dsScanBlk(iv, 0, alLen(iv), map[any]any{}, map[any]any{}, 0, 0)
		hit := func() any { if (nth(2, sc) >= 2) { return xaAirR16dsFindPair(iv, 0, alLen(iv), nth(0, sc), nth(1, sc), extM, vt) }; return nil }()
		if (hit == nil) {
			return []any{iv, taken, chg}
		} else {
			r := xaAirR16dsApply(iv, hit, nth(1, sc), extM, vt, taken)
			return xaAirR16dsBlkRounds(alHead(r), extM, vt, alTail(r), alWrap((rem - 1)), true)
		}
	}
}

// Phase 2 of R16-3: Critical-Path FP Divider/Sqrt Grouping (`xa-air-r16ds-group-vsqrt`).
//   When a basic block contains multiple independent `(v.sqrt -> [v.mul] -> [v.div])` chains separated by
//   intervening non-aliasing FP work (e.g. velocity updates between unrolled body pairs), hoists each
//   subsequent chain (plus its minimal pure/load dependency slice, cloning any slice value also used
//   after the chain) right after the previous chain's `v.div`/`v.sqrt` while keeping `v.extract`s in place.
//   This packs all independent `sqrtpd`/`divpd` ops inside the CPU's FP register-file window so they
//   overlap back-to-back on the non-pipelined FP divider instead of serializing across 100+ intervening ops!
// local
func xaAirR16dsFindVsqrt(iv []any, i int64, n int64) int64 {
	if (i >= n) {
		return -1
	} else if alEqual(alStr(xaAirInstOp(alVecRef(iv, i))), "v.sqrt") {
		return i
	} else {
		return xaAirR16dsFindVsqrt(iv, alWrap((i + 1)), n)
	}
}

// Match a strictly dataflow-linked `(vec f64 2)` chain starting at `v.sqrt` index `k`:
//   `k`: `sq = (v.sqrt vx)` -> optional `mp`: `p = (v.mul vx sq | sq vx)` -> optional `dn`+`dv`:
//   `n = (v.broadcast|v.pack ...)`, `d = (v.div n dcur)` (or `dv` directly without `dn`).
//   Never includes `dn` unless a matching `dv` consumes `dn`, and validates exact SSA linkage + types!
// local
func xaAirR16dsV2f64Dst(ins any) any {
	ds := xaAirInstDsts(ins)
	if (pairp(ds) &&
		(alTail(ds) == nil) &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil) &&
		alTruthy(xaAirTypeEqP(xaAirVDstType(alHead(ds)), []any{alSym("vec"), "f64", 2}))) {
		return xaAirVDstName(alHead(ds))
	} else {
		return nil
	}
}

// local
func xaAirR16dsVchain(iv []any, k int64, n int64, um any, extM any) any {
	i0 := alVecRef(iv, k)
	sq := xaAirR16dsV2f64Dst(i0)
	a0 := xaAirInstArgs(i0)
	vx := func() any { if ((!(sq == nil)) && (xaListLen(a0) == 1) && alEq(xaAirVOpTag(alHead(a0)), alSym("var"))) { return xaAirVOpArg1(alHead(a0)) }; return nil }()
	if (vx == nil) {
		return nil
	} else {
		k1 := alWrap((k + 1))
		mp := func() any {
			if ((k1 < n) && alTruthy(xaAirR16dsOneUseP(sq, um, extM))) {
				i1 := alVecRef(iv, k1)
				m1 := xaAirR16dsV2f64Dst(i1)
				a1 := xaAirInstArgs(i1)
				if ((!(m1 == nil)) &&
					alEqual(alStr(xaAirInstOp(i1)), "v.mul") &&
					(xaListLen(a1) == 2) &&
					alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
					((alEqual(xaAirVOpArg1(nth(0, a1)), vx) && alEqual(xaAirVOpArg1(nth(1, a1)), sq)) ||
						(alEqual(xaAirVOpArg1(nth(0, a1)), sq) && alEqual(xaAirVOpArg1(nth(1, a1)), vx)))) {
					return k1
				} else {
					return -1
				}
			} else {
				return -1
			}
		}()
		dcur := func() any { if (mp >= 0) { return xaAirR16dsV2f64Dst(alVecRef(iv, mp)) }; return sq }()
		k2 := func() any { if (mp >= 0) { return alWrap((mp + 1)) }; return k1 }()
		candDn := func() any {
			if ((k2 < n) && alTruthy(xaAirR16dsOneUseP(dcur, um, extM))) {
				i2 := alVecRef(iv, k2)
				op2 := alStr(xaAirInstOp(i2))
				dn2 := xaAirR16dsV2f64Dst(i2)
				if ((!(dn2 == nil)) &&
					(alEqual(op2, "v.broadcast") || alEqual(op2, "v.pack")) &&
					alTruthy(xaAirR16dsOneUseP(dn2, um, extM))) {
					return k2
				} else {
					return -1
				}
			} else {
				return -1
			}
		}()
		k3 := func() any { if (candDn >= 0) { return alWrap((candDn + 1)) }; return k2 }()
		dv := func() any {
			if ((k3 < n) && alTruthy(xaAirR16dsOneUseP(dcur, um, extM))) {
				i3 := alVecRef(iv, k3)
				d3 := xaAirR16dsV2f64Dst(i3)
				a3 := xaAirInstArgs(i3)
				if ((!(d3 == nil)) &&
					alEqual(alStr(xaAirInstOp(i3)), "v.div") &&
					(xaListLen(a3) == 2) &&
					alEq(xaAirVOpTag(nth(0, a3)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a3)), dcur) &&
					((candDn < 0) || alEqual(xaAirVOpArg1(nth(0, a3)), xaAirR16dsV2f64Dst(alVecRef(iv, candDn))))) {
					return k3
				} else {
					return -1
				}
			} else {
				return -1
			}
		}()
		dn := func() any { if (dv >= 0) { return candDn }; return -1 }()
		endI := func() any {
			if (dv >= 0) {
				return dv
			} else if (mp >= 0) {
				return mp
			} else {
				return k
			}
		}()
		return []any{k, mp, dn, dv, endI}
	}
}

// local
func xaAirR16dsFilterNotIn(vs any, skipM any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		return xaAirR16dsFilterNotIn(
			alTail(vs),
			skipM,
			func() any { if alHas(skipM, alHead(vs)) { return acc }; return alCons(alHead(vs), acc) }(),
		)
	}
}

// Collect EVERY external (non-chain-defined) var operand of every instruction in `ch` (defense in depth!).
// local
func xaAirR16dsChainRoots(iv []any, ch any) any {
	k := nth(0, ch)
	mp := nth(1, ch)
	dn := nth(2, ch)
	dv := nth(3, ch)
	chDefs := func() any {
		m0 := alPut(map[any]any{}, xaAirVDstName(alHead(xaAirInstDsts(alVecRef(iv, k)))), true)
		m1 := func() any { if (mp >= 0) { return alPut(m0, xaAirVDstName(alHead(xaAirInstDsts(alVecRef(iv, mp)))), true) }; return m0 }()
		if (dn >= 0) {
			return alPut(m1, xaAirVDstName(alHead(xaAirInstDsts(alVecRef(iv, dn)))), true)
		} else {
			return m1
		}
	}()
	r0 := xaAirR16dsVarArgs(xaAirInstArgs(alVecRef(iv, k)), nil)
	r1 := func() any { if (mp >= 0) { return xaAirR16dsVarArgs(xaAirInstArgs(alVecRef(iv, mp)), r0) }; return r0 }()
	r2 := func() any { if (dn >= 0) { return xaAirR16dsVarArgs(xaAirInstArgs(alVecRef(iv, dn)), r1) }; return r1 }()
	r3 := func() any { if (dv >= 0) { return xaAirR16dsVarArgs(xaAirInstArgs(alVecRef(iv, dv)), r2) }; return r2 }()
	return xaAirR16dsFilterNotIn(r3, chDefs, nil)
}

// Slice backward from `wl` within `[ins-pos .. k-1]`; rejects if any dep hits `>= k`, exceeds 32 insts, or is non-hoistable.
// local
func xaAirR16dsGslice(iv []any, insPos int64, k int64, dm any, wl any, sl any, cnt int64) any {
	if (cnt > 32) {
		return nil
	} else if (wl == nil) {
		return sl
	} else {
		v := alHead(wl)
		d := alGet(dm, v)
		if ((d == nil) || (d < insPos)) {
			return xaAirR16dsGslice(iv, insPos, k, dm, alTail(wl), sl, cnt)
		} else if (d >= k) {
			return nil
		} else if alHas(sl, d) {
			return xaAirR16dsGslice(iv, insPos, k, dm, alTail(wl), sl, cnt)
		} else if (!(alTruthy(xaAirR16dsPureOrLoadP(alVecRef(iv, d))))) {
			return nil
		} else {
			return xaAirR16dsGslice(
				iv,
				insPos,
				k,
				dm,
				xaAirR16dsVarArgs(xaAirInstArgs(alVecRef(iv, d)), alTail(wl)),
				alPut(sl, d, true),
				alWrap((cnt + 1)),
			)
		}
	}
}

// local
func xaAirR16dsChMap(ch any, m any) any {
	m0 := alPut(m, nth(0, ch), true)
	m1 := func() any { if (nth(1, ch) >= 0) { return alPut(m0, nth(1, ch), true) }; return m0 }()
	m2 := func() any { if (nth(2, ch) >= 0) { return alPut(m1, nth(2, ch), true) }; return m1 }()
	if (nth(3, ch) >= 0) {
		return alPut(m2, nth(3, ch), true)
	} else {
		return m2
	}
}

// local
func xaAirR16dsUsesInMapP(us any, mp any) bool {
	if (us == nil) {
		return true
	} else if alHas(mp, alHead(us)) {
		return xaAirR16dsUsesInMapP(alTail(us), mp)
	} else {
		panic("non-exhaustive")
	}
}

// local
func xaAirR16dsGcalcMove(iv []any, p int64, insPos int64, sl any, chM any, um any, extM any, moveM any) any {
	if (p < insPos) {
		return moveM
	} else if (!(alHas(sl, p))) {
		return xaAirR16dsGcalcMove(iv, alWrap((p - 1)), insPos, sl, chM, um, extM, moveM)
	} else {
		ds := xaAirInstDsts(alVecRef(iv, p))
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return "" }()
		mv := alAnd(
			(!(alEqual(dnm, ""))),
			func() any {
				return alAnd(
					(!(alHas(extM, dnm))),
					func() any {
						return xaAirR16dsUsesInMapP(alGet(um, dnm), xaAirR16dsUnionM(moveM, chM))
					},
				)
			},
		)
		return xaAirR16dsGcalcMove(
			iv,
			alWrap((p - 1)),
			insPos,
			sl,
			chM,
			um,
			extM,
			func() any { if alTruthy(mv) { return alPut(moveM, p, true) }; return moveM }(),
		)
	}
}

// local
func xaAirR16dsUnionM(a any, b any) any {
	return xaAirR16dsAddSet(mapKeys(a), b)
}

// local
func xaAirR16dsEmitChainIs(iv []any, p int64, hi int64, chM any, csub any, acc any) any {
	if (p > hi) {
		return acc
	} else if (!(alHas(chM, p))) {
		return xaAirR16dsEmitChainIs(iv, alWrap((p + 1)), hi, chM, csub, acc)
	} else {
		ins0 := alVecRef(iv, p)
		as1 := func() any { if (alLen(csub) == 0) { return xaAirInstArgs(ins0) }; return xaAirOptSubstOps(xaAirInstArgs(ins0), csub, nil) }()
		ins1 := xaAirMkInst(
			xaAirInstDsts(ins0),
			xaAirInstOp(ins0),
			as1,
			xaAirInstFacts(ins0),
			xaAirInstSrc(ins0),
			xaAirInstAttrs(ins0),
		)
		return xaAirR16dsEmitChainIs(iv, alWrap((p + 1)), hi, chM, csub, alCons(ins1, acc))
	}
}

// Phase 3 of R16-3: Pack paired 3D Euclidean norm-squared trees feeding `(= (vx (v f64 2)) (v.pack (type (v f64 2)) d2_1 d2_2))`:
//   When each `d2_k` is `l.fadd (v.extract vxy2_k 0) (l.fadd (v.extract vxy2_k 1) (l.fmul dz_k dz_k))` with all
//   five scalar intermediates dead outside `d2_k`, collapses the 11 scalar/extract/pack ops into 6 IEEE-754
//   bit-exact `(vec f64 2)` ops: `v.pack vxy2_1 vxy2_2`, `v.packh vxy2_1 vxy2_2`, `v.pack dz_1 dz_2`,
//   `v.mul vz vz`, `v.add vy2 vz2`, `v.add vx2 vsy`!
// local
func xaAirR16dsOneUseP(nm string, um any, extM any) bool {
	return ((!(alHas(extM, nm))) &&
		alTruthy(func() any {
			us := alGet(um, nm)
			return (pairp(us) && (alTail(us) == nil))
		}()))
}

// Resolve SSA var type from current block `iv`/`dm` first (covers freshly cloned `_r16c_*` vars), then `vt`!
// local
func xaAirR16dsVarTy(iv []any, opnd any, dm any, vt any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		nm := xaAirVOpArg1(opnd)
		k := alGet(dm, nm)
		if (k == nil) {
			return xaAirVOpType(opnd, vt)
		} else {
			ds := xaAirInstDsts(alVecRef(iv, k))
			if (pairp(ds) && (alTail(ds) == nil)) {
				return xaAirVDstType(alHead(ds))
			} else {
				return nil
			}
		}
	}
}

// Strictly typed matchers for Phase 3 (`xa-air-r16ds-pack-d2`): require exact `f64` scalar types and `(vec f64 2)` vector types!
// local
func xaAirR16dsMatchExt(iv []any, nm string, lane int64, dm any, um any, extM any, vt any) any {
	if (!(alTruthy(xaAirR16dsOneUseP(nm, um, extM)))) {
		return nil
	} else {
		k := alGet(dm, nm)
		if (k == nil) {
			return nil
		} else {
			ins := alVecRef(iv, k)
			as := xaAirInstArgs(ins)
			dnm := xaAirR16dsF64DstNm(ins)
			if ((!(dnm == nil)) &&
				alEqual(alStr(xaAirInstOp(ins)), "v.extract") &&
				(xaListLen(as) == 3) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "f64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alTruthy(xaAirTypeEqP(xaAirR16dsVarTy(iv, nth(1, as), dm, vt), []any{alSym("vec"), "f64", 2})) &&
				alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(2, as)), lane)) {
				return alCons(k, xaAirVOpArg1(nth(1, as)))
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR16dsMatchSq(iv []any, nm string, dm any, um any, extM any, vt any) any {
	if (!(alTruthy(xaAirR16dsOneUseP(nm, um, extM)))) {
		return nil
	} else {
		k := alGet(dm, nm)
		if (k == nil) {
			return nil
		} else {
			ins := alVecRef(iv, k)
			as := xaAirInstArgs(ins)
			dnm := xaAirR16dsF64DstNm(ins)
			if ((!(dnm == nil)) &&
				alEqual(alStr(xaAirInstOp(ins)), "l.fmul") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alEqual(alStr(xaAirR16dsVarTy(iv, nth(0, as), dm, vt)), "f64") &&
				alEqual(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))) {
				return alCons(k, xaAirVOpArg1(nth(0, as)))
			} else {
				return nil
			}
		}
	}
}

// Match `d2:f64 = l.fadd(v.extract(vxy2:(vec f64 2), 0), l.fadd(v.extract(vxy2, 1), l.fmul(dz:f64, dz)))`.
// local
func xaAirR16dsMatchD2(iv []any, nm string, dm any, um any, extM any, vt any) any {
	if (!(alTruthy(xaAirR16dsOneUseP(nm, um, extM)))) {
		return nil
	} else {
		kd := alGet(dm, nm)
		if (kd == nil) {
			return nil
		} else {
			ins := alVecRef(iv, kd)
			as := xaAirInstArgs(ins)
			dnm := xaAirR16dsF64DstNm(ins)
			if (!((!(dnm == nil)) &&
				alEqual(alStr(xaAirInstOp(ins)), "l.fadd") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")))) {
				return nil
			} else {
				e0 := xaAirR16dsMatchExt(iv, xaAirVOpArg1(nth(0, as)), 0, dm, um, extM, vt)
				snm := xaAirVOpArg1(nth(1, as))
				ks := func() any { if ((!(e0 == nil)) && alTruthy(xaAirR16dsOneUseP(snm, um, extM))) { return alGet(dm, snm) }; return nil }()
				if (ks == nil) {
					return nil
				} else {
					sins := alVecRef(iv, ks)
					sas := xaAirInstArgs(sins)
					sdnm := xaAirR16dsF64DstNm(sins)
					if (!((!(sdnm == nil)) &&
						alEqual(alStr(xaAirInstOp(sins)), "l.fadd") &&
						(xaListLen(sas) == 2) &&
						alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, sas)), alSym("var")))) {
						return nil
					} else {
						e1 := xaAirR16dsMatchExt(iv, xaAirVOpArg1(nth(0, sas)), 1, dm, um, extM, vt)
						sq := xaAirR16dsMatchSq(iv, xaAirVOpArg1(nth(1, sas)), dm, um, extM, vt)
						if ((!(e1 == nil)) && (!(sq == nil)) && alEqual(alTail(e0), alTail(e1))) {
							return []any{alTail(e0), alTail(sq), []any{kd, ks, alHead(e0), alHead(e1), alHead(sq)}}
						} else {
							return nil
						}
					}
				}
			}
		}
	}
}

// local
func xaAirR16dsPackD2Scan(iv []any, i int64, n int64, dm any, um any, extM any, vt any, taken any, delM any, repM any, chg any) any {
	if (i >= n) {
		return []any{delM, repM, taken, chg}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		v2ty := []any{alSym("vec"), "f64", 2}
		if (alEqual(op, "v.pack") &&
			(xaListLen(as) == 3) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			alTruthy(xaAirTypeEqP(xaAirVDstType(alHead(ds)), v2ty)) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alTruthy(xaAirTypeEqP(xaAirVOpArg1(nth(0, as)), v2ty)) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			(!(alEqual(xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)))))) {
			m1 := xaAirR16dsMatchD2(iv, xaAirVOpArg1(nth(1, as)), dm, um, extM, vt)
			m2 := func() any { if (m1 == nil) { return nil }; return xaAirR16dsMatchD2(iv, xaAirVOpArg1(nth(2, as)), dm, um, extM, vt) }()
			if ((m1 == nil) || (m2 == nil)) {
				return xaAirR16dsPackD2Scan(iv, alWrap((i + 1)), n, dm, um, extM, vt, taken, delM, repM, chg)
			} else {
				vx2 := xaAirOptLoopFreshBlk("_r16x2_", "", i, vt, taken)
				t1 := alPut(taken, vx2, true)
				vy2 := xaAirOptLoopFreshBlk("_r16y2_", "", i, vt, t1)
				t2 := alPut(t1, vy2, true)
				vz := xaAirOptLoopFreshBlk("_r16z_", "", i, vt, t2)
				t3 := alPut(t2, vz, true)
				vz2 := xaAirOptLoopFreshBlk("_r16z2_", "", i, vt, t3)
				t4 := alPut(t3, vz2, true)
				vsy := xaAirOptLoopFreshBlk("_r16sy_", "", i, vt, t4)
				t5 := alPut(t4, vsy, true)
				is6 := []any{
					xaAirMkInst(
						[]any{[]any{vx2, v2ty}},
						"v.pack",
						[]any{
							[]any{alSym("imm-type"), v2ty},
							[]any{alSym("var"), nth(0, m1)},
							[]any{alSym("var"), nth(0, m2)},
						},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vy2, v2ty}},
						"v.packh",
						[]any{
							[]any{alSym("imm-type"), v2ty},
							[]any{alSym("var"), nth(0, m1)},
							[]any{alSym("var"), nth(0, m2)},
						},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vz, v2ty}},
						"v.pack",
						[]any{
							[]any{alSym("imm-type"), v2ty},
							[]any{alSym("var"), nth(1, m1)},
							[]any{alSym("var"), nth(1, m2)},
						},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vz2, v2ty}},
						"v.mul",
						[]any{[]any{alSym("var"), vz}, []any{alSym("var"), vz}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vsy, v2ty}},
						"v.add",
						[]any{[]any{alSym("var"), vy2}, []any{alSym("var"), vz2}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						ds,
						"v.add",
						[]any{[]any{alSym("var"), vx2}, []any{alSym("var"), vsy}},
						nil,
						nil,
						nil,
					),
				}
				dm1 := xaAirR16dsAddSet(nth(2, m1), xaAirR16dsAddSet(nth(2, m2), delM))
				return xaAirR16dsPackD2Scan(
					iv,
					alWrap((i + 1)),
					n,
					dm,
					um,
					extM,
					vt,
					t5,
					dm1,
					alPut(repM, i, is6),
					true,
				)
			}
		} else {
			return xaAirR16dsPackD2Scan(iv, alWrap((i + 1)), n, dm, um, extM, vt, taken, delM, repM, chg)
		}
	}
}

// local
func xaAirR16dsPackD2Emit(iv []any, i int64, n int64, delM any, repM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		if alHas(delM, i) {
			return xaAirR16dsPackD2Emit(iv, alWrap((i + 1)), n, delM, repM, acc)
		} else if alHas(repM, i) {
			return xaAirR16dsPackD2Emit(
				iv,
				alWrap((i + 1)),
				n,
				delM,
				repM,
				xaAppendFast(reverse(alGet(repM, i)), acc),
			)
		} else {
			return xaAirR16dsPackD2Emit(iv, alWrap((i + 1)), n, delM, repM, alCons(alVecRef(iv, i), acc))
		}
	}
}

// local
func xaAirR16dsPackD2(iv []any, extM any, vt any, taken any) any {
	n := alLen(iv)
	sc := xaAirR16dsScanBlk(iv, 0, n, map[any]any{}, map[any]any{}, 0, 0)
	r := xaAirR16dsPackD2Scan(
		iv,
		0,
		n,
		nth(0, sc),
		nth(1, sc),
		extM,
		vt,
		taken,
		map[any]any{},
		map[any]any{},
		nil,
	)
	if (!(alTruthy(nth(3, r)))) {
		return []any{iv, taken, nil}
	} else {
		return []any{xaAirR16dsPackD2Emit(iv, 0, n, nth(0, r), nth(1, r), nil), nth(2, r), true}
	}
}

// local
func xaAirR16dsGroupLoop(iv []any, insPos int64, extM any, vt any, taken any, rem int64, chg any) any {
	n := alLen(iv)
	if ((rem <= 0) || (insPos >= n)) {
		return []any{iv, taken, chg, insPos}
	} else {
		k := xaAirR16dsFindVsqrt(iv, insPos, n)
		if (k < 0) {
			return []any{iv, taken, chg, insPos}
		} else {
			sc := xaAirR16dsScanBlk(iv, 0, n, map[any]any{}, map[any]any{}, 0, 0)
			dm := nth(0, sc)
			um := nth(1, sc)
			ch := xaAirR16dsVchain(iv, k, n, um, extM)
			if (ch == nil) {
				return []any{iv, taken, chg, insPos}
			} else {
				endI := nth(4, ch)
				sr := xaAirR16dsScanRangeStores(iv, insPos, endI, nil)
				if (!alTruthy(alHead(sr))) {
					return []any{iv, taken, chg, insPos}
				} else {
					sl := xaAirR16dsGslice(iv, insPos, k, dm, xaAirR16dsChainRoots(iv, ch), map[any]any{}, 0)
					if ((sl == nil) ||
						(pairp(alTail(sr)) && (!(alTruthy(xaAirR16dsSliceMemOkP(iv, mapKeys(sl), alTail(sr))))))) {
						return []any{iv, taken, chg, insPos}
					} else {
						chM := xaAirR16dsChMap(ch, map[any]any{})
						moveM := xaAirR16dsGcalcMove(iv, alWrap((k - 1)), insPos, sl, chM, um, extM, map[any]any{})
						er := xaAirR16dsEmitSlice(
							iv,
							insPos,
							k,
							sl,
							moveM,
							vt,
							taken,
							map[any]any{},
							xaAirR16dsCopyPre(iv, 0, insPos, nil),
						)
						a1 := xaAirR16dsEmitChainIs(iv, k, endI, chM, nth(1, er), nth(0, er))
						newPos := xaListLen(a1)
						skipM := xaAirR16dsUnionM(moveM, chM)
						niv := xaAirR16dsCopyRest(iv, insPos, n, skipM, a1)
						return xaAirR16dsGroupLoop(niv, newPos, extM, vt, nth(2, er), alWrap((rem - 1)), true)
					}
				}
			}
		}
	}
}

// Phase 4 of R16-3: Sink pure `v.load`/`l.load` instructions in `[0 .. hi)` whose FIRST use is `>= hi` (strictly
// after the grouped `v.sqrt`/`v.div` prefix!) right to `hi` whenever no aliasing store sits in `[0 .. hi)`.
// Frees XMM registers that are only needed for post-divider updates so all grouped `sqrtpd`/`divpd` results stay in registers!
// local
func xaAirR16dsFirstUse(us any, best int64) int64 {
	if (us == nil) {
		return best
	} else {
		u := alHead(us)
		return xaAirR16dsFirstUse(alTail(us), func() any { if (u < best) { return u }; return best }())
	}
}

// local
func xaAirR16dsSinkLoadsScan(iv []any, i int64, hi int64, um any, extM any, sts any, sinkM any) any {
	if (i >= hi) {
		return sinkM
	} else {
		ins := alVecRef(iv, i)
		mi := xaAirR16dsConstMemInfo(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(dnm == nil)) &&
			pairp(mi) &&
			alEq(alHead(mi), alSym("ld")) &&
			((sts == nil) || alTruthy(xaAirR16dsLdDisjointStsP(mi, sts))) &&
			alTruthy(func() any {
				us := alGet(um, dnm)
				return (pairp(us) && (xaAirR16dsFirstUse(us, 999999999) >= hi))
			}())) {
			return xaAirR16dsSinkLoadsScan(iv, alWrap((i + 1)), hi, um, extM, sts, alPut(sinkM, i, true))
		} else {
			return xaAirR16dsSinkLoadsScan(iv, alWrap((i + 1)), hi, um, extM, sts, sinkM)
		}
	}
}

// local
func xaAirR16dsSinkLoadsEmit(iv []any, i int64, hi int64, n int64, sinkM any, sunk any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else if (i == hi) {
		return xaAirR16dsSinkLoadsEmit(
			iv,
			alWrap((i + 1)),
			hi,
			n,
			sinkM,
			nil,
			alCons(alVecRef(iv, i), xaAppendFast(sunk, acc)),
		)
	} else if ((i < hi) && alHas(sinkM, i)) {
		return xaAirR16dsSinkLoadsEmit(iv, alWrap((i + 1)), hi, n, sinkM, alCons(alVecRef(iv, i), sunk), acc)
	} else {
		return xaAirR16dsSinkLoadsEmit(iv, alWrap((i + 1)), hi, n, sinkM, sunk, alCons(alVecRef(iv, i), acc))
	}
}

// local
func xaAirR16dsSinkPrefixLoads(iv []any, hi int64, extM any) any {
	n := alLen(iv)
	sr := xaAirR16dsScanRangeStores(iv, 0, alWrap((hi - 1)), nil)
	if ((hi <= 1) || (hi >= n) || (!alTruthy(alHead(sr)))) {
		return alCons(iv, nil)
	} else {
		sc := xaAirR16dsScanBlk(iv, 0, n, map[any]any{}, map[any]any{}, 0, 0)
		sm := xaAirR16dsSinkLoadsScan(iv, 0, hi, nth(1, sc), extM, alTail(sr), map[any]any{})
		if (alLen(sm) == 0) {
			return alCons(iv, nil)
		} else {
			return alCons(xaAirR16dsSinkLoadsEmit(iv, 0, hi, n, sm, nil, nil), true)
		}
	}
}

// local
func xaAirR16dsBlks(blks []any, b int64, nb int64, vt any, taken any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		ni := alLen(iv)
		sc := func() any { if ((ni >= 4) && (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) { return xaAirR16dsScanBlk(iv, 0, ni, map[any]any{}, map[any]any{}, 0, 0) }; return nil }()
		if ((sc == nil) || (nth(2, sc) < 2)) {
			return xaAirR16dsBlks(blks, alWrap((b + 1)), nb, vt, taken, alCons(blk, acc), chg)
		} else {
			extM := xaAirR16dsExtUses(blks, 0, nb, b, map[any]any{})
			r := xaAirR16dsBlkRounds(iv, extM, vt, taken, 16, nil)
			iv1 := nth(0, r)
			tk1 := nth(1, r)
			ch1 := nth(2, r)
			k0 := func() any { if alTruthy(ch1) { return xaAirR16dsFindVsqrt(iv1, 0, alLen(iv1)) }; return -1 }()
			gr := func() any {
				if (k0 >= 0) {
					sc0 := xaAirR16dsScanBlk(iv1, 0, alLen(iv1), map[any]any{}, map[any]any{}, 0, 0)
					ch0 := xaAirR16dsVchain(iv1, k0, alLen(iv1), nth(1, sc0), extM)
					if (ch0 == nil) {
						return []any{iv1, tk1, nil, 0}
					} else {
						return xaAirR16dsGroupLoop(iv1, alWrap((nth(4, ch0) + 1)), extM, vt, tk1, 4, nil)
					}
				} else {
					return []any{iv1, tk1, nil, 0}
				}
			}()
			sk := func() any { if alTruthy(nth(2, gr)) { return xaAirR16dsSinkPrefixLoads(nth(0, gr), nth(3, gr), extM) }; return alCons(nth(0, gr), nil) }()
			dr := func() any { if (alTruthy(ch1) || alTruthy(nth(2, gr))) { return xaAirR16dsPackD2(alHead(sk), extM, vt, nth(1, gr)) }; return []any{alHead(sk), nth(1, gr), nil} }()
			iv2 := nth(0, dr)
			tk2 := nth(1, dr)
			ch2 := alOr(
				ch1,
				func() any {
					return alOr(nth(2, gr), func() any { return alOr(alTail(sk), func() any { return nth(2, dr) }) })
				},
			)
			nblk := func() any {
				if alTruthy(ch2) {
					return xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						iv2,
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				} else {
					return blk
				}
			}()
			return xaAirR16dsBlks(
				blks,
				alWrap((b + 1)),
				nb,
				vt,
				tk2,
				alCons(nblk, acc),
				alOr(chg, func() any { return ch2 }),
			)
		}
	}
}

// Match a full 4-inst `(vec f64 2)` chain starting at `k`: `v.sqrt`, `v.mul`, `v.broadcast`, `v.div`.
// Returns `(k end-i vx-nm num-nm dv-dst-nm)` or `nil`.
// local
func xaAirR16a4MatchCh(iv []any, k int64, n int64, vt any) any {
	if (alWrap((k + 3)) > alWrap((n - 1))) {
		return nil
	} else {
		i0 := alVecRef(iv, k)
		i1 := alVecRef(iv, alWrap((k + 1)))
		i2 := alVecRef(iv, alWrap((k + 2)))
		i3 := alVecRef(iv, alWrap((k + 3)))
		v2ty := []any{alSym("vec"), "f64", 2}
		sq := xaAirR16dsV2f64Dst(i0)
		mp := xaAirR16dsV2f64Dst(i1)
		dn := xaAirR16dsV2f64Dst(i2)
		dv := xaAirR16dsV2f64Dst(i3)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		a3 := xaAirInstArgs(i3)
		if ((!(sq == nil)) &&
			(!(mp == nil)) &&
			(!(dn == nil)) &&
			(!(dv == nil)) &&
			alEqual(alStr(xaAirInstOp(i0)), "v.sqrt") &&
			alEqual(alStr(xaAirInstOp(i1)), "v.mul") &&
			alEqual(alStr(xaAirInstOp(i2)), "v.broadcast") &&
			alEqual(alStr(xaAirInstOp(i3)), "v.div") &&
			(xaListLen(a0) == 1) &&
			alEq(xaAirVOpTag(alHead(a0)), alSym("var")) &&
			(xaListLen(a1) == 2) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
			(xaListLen(a2) == 2) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("imm-type")) &&
			alTruthy(xaAirTypeEqP(xaAirVOpArg1(nth(0, a2)), v2ty)) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, a2), vt)), "f64") &&
			(xaListLen(a3) == 2) &&
			alEq(xaAirVOpTag(nth(0, a3)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, a3)), alSym("var"))) {
			vx := xaAirVOpArg1(alHead(a0))
			num := xaAirVOpArg1(nth(1, a2))
			if (((alEqual(xaAirVOpArg1(nth(0, a1)), vx) && alEqual(xaAirVOpArg1(nth(1, a1)), sq)) ||
					(alEqual(xaAirVOpArg1(nth(0, a1)), sq) && alEqual(xaAirVOpArg1(nth(1, a1)), vx))) &&
				alEqual(xaAirVOpArg1(nth(0, a3)), dn) &&
				alEqual(xaAirVOpArg1(nth(1, a3)), mp)) {
				return []any{k, alWrap((k + 3)), vx, num, dv, sq, mp, dn}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// local
func xaAirR16a4UsesBeforeP(us any, lim int64) bool {
	if (us == nil) {
		return nil
	} else if (alHead(us) <= lim) {
		return true
	} else {
		return xaAirR16a4UsesBeforeP(alTail(us), lim)
	}
}

// Find next pair of widenable adjacent 128-bit chains `(c1 c2)` in `iv` starting at `i`.
// local
func xaAirR16a4FindPair(iv []any, i int64, n int64, um any, extM any, vt any) any {
	if (i >= n) {
		return nil
	} else {
		c1 := xaAirR16a4MatchCh(iv, i, n, vt)
		if ((c1 == nil) ||
			(!(alTruthy(xaAirR16dsOneUseP(nth(5, c1), um, extM)))) ||
			(!(alTruthy(xaAirR16dsOneUseP(nth(6, c1), um, extM)))) ||
			(!(alTruthy(xaAirR16dsOneUseP(nth(7, c1), um, extM))))) {
			return xaAirR16a4FindPair(iv, alWrap((i + 1)), n, um, extM, vt)
		} else {
			k2 := xaAirR16dsFindVsqrt(iv, alWrap((nth(1, c1) + 1)), n)
			if ((k2 < 0) || (alWrap((k2 - nth(1, c1))) > 32)) {
				return xaAirR16a4FindPair(iv, alWrap((nth(1, c1) + 1)), n, um, extM, vt)
			} else {
				c2 := xaAirR16a4MatchCh(iv, k2, n, vt)
				if ((!(c2 == nil)) &&
					alEqual(nth(3, c1), nth(3, c2)) &&
					(!(alTruthy(xaAirR16a4UsesBeforeP(alGet(um, nth(4, c1)), nth(1, c2))))) &&
					alTruthy(xaAirR16dsOneUseP(nth(5, c2), um, extM)) &&
					alTruthy(xaAirR16dsOneUseP(nth(6, c2), um, extM)) &&
					alTruthy(xaAirR16dsOneUseP(nth(7, c2), um, extM))) {
					return alCons(c1, c2)
				} else {
					return xaAirR16a4FindPair(iv, alWrap((nth(1, c1) + 1)), n, um, extM, vt)
				}
			}
		}
	}
}

// local
func xaAirR16a4WidenOne(iv []any, c1 any, c2 any, vt any, taken any) any {
	k1 := nth(0, c1)
	k2 := nth(0, c2)
	v4ty := []any{alSym("vec"), "f64", 4}
	v2ty := []any{alSym("vec"), "f64", 2}
	ypk := xaAirOptLoopFreshBlk("_a4pk_", "", k2, vt, taken)
	t1 := alPut(taken, ypk, true)
	ysq := xaAirOptLoopFreshBlk("_a4sq_", "", k2, vt, t1)
	t2 := alPut(t1, ysq, true)
	ymp := xaAirOptLoopFreshBlk("_a4mp_", "", k2, vt, t2)
	t3 := alPut(t2, ymp, true)
	ydn := xaAirOptLoopFreshBlk("_a4dn_", "", k2, vt, t3)
	t4 := alPut(t3, ydn, true)
	ydv := xaAirOptLoopFreshBlk("_a4dv_", "", k2, vt, t4)
	t5 := alPut(t4, ydv, true)
	i8 := []any{
		xaAirMkInst(
			[]any{[]any{ypk, v4ty}},
			"v.pack",
			[]any{
				[]any{alSym("imm-type"), v4ty},
				[]any{alSym("var"), nth(2, c1)},
				[]any{alSym("var"), nth(2, c2)},
			},
			nil,
			nil,
			nil,
		),
		xaAirMkInst([]any{[]any{ysq, v4ty}}, "v.sqrt", []any{[]any{alSym("var"), ypk}}, nil, nil, nil),
		xaAirMkInst(
			[]any{[]any{ymp, v4ty}},
			"v.mul",
			[]any{[]any{alSym("var"), ypk}, []any{alSym("var"), ysq}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{ydn, v4ty}},
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), v4ty}, []any{alSym("var"), nth(3, c1)}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{ydv, v4ty}},
			"v.div",
			[]any{[]any{alSym("var"), ydn}, []any{alSym("var"), ymp}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{nth(4, c1), v2ty}},
			"v.extract",
			[]any{[]any{alSym("imm-type"), v2ty}, []any{alSym("var"), ydv}, []any{alSym("imm-i"), 0}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{nth(4, c2), v2ty}},
			"v.extract",
			[]any{[]any{alSym("imm-type"), v2ty}, []any{alSym("var"), ydv}, []any{alSym("imm-i"), 1}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(nil, "v.zeroupper", nil, nil, nil, nil),
	}
	delM := alPut(alPut(alPut(alPut(alPut(alPut(alPut(map[any]any{}, k1, true), alWrap((k1 + 1)), true), alWrap((k1 + 2)), true), alWrap((k1 + 3)), true), alWrap((k2 + 1)), true), alWrap((k2 + 2)), true), alWrap((k2 + 3)), true)
	return alCons(xaAirR16dsPackD2Emit(iv, 0, alLen(iv), delM, alPut(map[any]any{}, k2, i8), nil), t5)
}

// local
func xaAirR16a4WidenIv(iv []any, extM any, vt any, taken any, rem int64, cnt int64) any {
	if (rem <= 0) {
		return []any{iv, taken, cnt}
	} else {
		sc := xaAirR16dsScanBlk(iv, 0, alLen(iv), map[any]any{}, map[any]any{}, 0, 0)
		pr := xaAirR16a4FindPair(iv, 0, alLen(iv), nth(1, sc), extM, vt)
		if (pr == nil) {
			return []any{iv, taken, cnt}
		} else {
			r := xaAirR16a4WidenOne(iv, alHead(pr), alTail(pr), vt, taken)
			return xaAirR16a4WidenIv(alHead(r), extM, vt, alTail(r), alWrap((rem - 1)), alWrap((cnt + 1)))
		}
	}
}

// Collision-free fresh renaming of every SSA var defined in `ps`/`iv` via `xa-air-opt-loop-fresh-blk`!
// local
func xaAirR16a4RenPs(ps any, sfx string, idx int64, vt any, taken any, sm any, acc any) any {
	if (ps == nil) {
		return []any{reverse(acc), sm, taken}
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		nn := xaAirOptLoopFreshBlk(alCat(nm, sfx), "", idx, vt, taken)
		return xaAirR16a4RenPs(
			alTail(ps),
			sfx,
			alWrap((idx + 1)),
			vt,
			alPut(taken, nn, true),
			alPut(sm, nm, []any{alSym("var"), nn}),
			alCons([]any{nn, xaAirVParamType(p), xaAirVParamFacts(p)}, acc),
		)
	}
}

// local
func xaAirR16a4RenDs(ds any, sfx string, idx int64, vt any, taken any, sm any, acc any) any {
	if (ds == nil) {
		return []any{reverse(acc), sm, taken}
	} else {
		d := alHead(ds)
		nm := xaAirVDstName(d)
		nn := xaAirOptLoopFreshBlk(alCat(nm, sfx), "", idx, vt, taken)
		return xaAirR16a4RenDs(
			alTail(ds),
			sfx,
			alWrap((idx + 1)),
			vt,
			alPut(taken, nn, true),
			alPut(sm, nm, []any{alSym("var"), nn}),
			alCons([]any{nn, xaAirVDstType(d)}, acc),
		)
	}
}

// local
func xaAirR16a4RenIv(iv []any, i int64, n int64, sfx string, vt any, taken any, sm any, acc any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), sm, taken}
	} else {
		ins := alVecRef(iv, i)
		as1 := xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil)
		dr := xaAirR16a4RenDs(xaAirInstDsts(ins), sfx, i, vt, taken, sm, nil)
		return xaAirR16a4RenIv(
			iv,
			alWrap((i + 1)),
			n,
			sfx,
			vt,
			nth(2, dr),
			nth(1, dr),
			alCons(xaAirMkInst(
				nth(0, dr),
				xaAirInstOp(ins),
				as1,
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// local
func xaAirR16a4RenRef(ref any, oldNm string, newNm string, sm any) any {
	tnm := xaAirR16RefNm(ref)
	as1 := xaAirOptSubstOps(xaAirR16RefArgs(ref), sm, nil)
	return []any{
		alSym("blk-ref"),
		func() any { if alEqual(tnm, oldNm) { return newNm }; return tnm }(),
		as1,
	}
}

// local
func xaAirR16a4Pvars(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaAirR16a4Pvars(alTail(ps), alCons([]any{alSym("var"), xaAirVParamName(alHead(ps))}, acc))
	}
}

// Dual-dispatch 3-block tail-loop `(entry -> br exit body, body -> jump entry)` behind `lv-avx2`!
func xaAirOptR16Avx2DivsqrtFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(!(nb == 3)) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		alTruthy(xaAirVHasAttrP(at, "ffi-export")) ||
		alTruthy(xaAirOptLvAvx2P(fn))) {
		return fn
	} else {
		b0 := alVecRef(blks, 0)
		b1 := alVecRef(blks, 1)
		b2 := alVecRef(blks, 2)
		t0 := xaAirBlkTerm(b0)
		t1 := xaAirBlkTerm(b1)
		t2 := xaAirBlkTerm(b2)
		if (!((!(t0 == nil)) &&
			alEqual(alStr(xaAirTermOp(t0)), "br") &&
			(xaListLen(xaAirTermArgs(t0)) == 3) &&
			(!(t1 == nil)) &&
			alEqual(alStr(xaAirTermOp(t1)), "ret") &&
			(alLen(xaAirBlkInsts(b1)) == 0) &&
			(!(t2 == nil)) &&
			alEqual(alStr(xaAirTermOp(t2)), "jump") &&
			(xaListLen(xaAirTermArgs(t2)) == 1) &&
			alEqual(xaAirR16RefNm(nth(1, xaAirTermArgs(t0))), alStr(xaAirBlkName(b1))) &&
			alEqual(xaAirR16RefNm(nth(2, xaAirTermArgs(t0))), alStr(xaAirBlkName(b2))) &&
			(xaAirBlkParams(b1) == nil) &&
			(xaAirBlkParams(b2) == nil) &&
			alEqual(xaAirR16RefNm(alHead(xaAirTermArgs(t2))), alStr(xaAirBlkName(b0))))) {
			return fn
		} else {
			vt := xaAirFnValtbl(fn)
			bi := xaAirFnBlkidx(fn)
			extM := xaAirR16dsExtUses(blks, 0, nb, 2, map[any]any{})
			wr := xaAirR16a4WidenIv(xaAirBlkInsts(b2), extM, vt, bi, 8, 0)
			if (nth(2, wr) < 1) {
				return fn
			} else {
				tk0 := nth(1, wr)
				hnm := alStr(xaAirBlkName(b0))
				hs2 := xaAirOptLoopFreshBlk("_a4s2_", "", 0, vt, tk0)
				tk1 := alPut(tk0, hs2, true)
				ha4 := xaAirOptLoopFreshBlk("_a4h_", "", 0, vt, tk1)
				tk2 := alPut(tk1, ha4, true)
				ba4 := xaAirOptLoopFreshBlk("_a4b_", "", 0, vt, tk2)
				tk3 := alPut(tk2, ba4, true)
				ea4 := xaAirOptLoopFreshBlk("_a4e_", "", 0, vt, tk3)
				tk4 := alPut(tk3, ea4, true)
				hx := xaAirOptLoopFreshBlk("_a4hx_", "", 0, vt, tk4)
				tk5 := alPut(tk4, hx, true)
				ps0 := xaAirBlkParams(b0)
				pv0 := xaAirR16a4Pvars(ps0, nil)
				rH0 := xaAirR16a4RenPs(ps0, "_s2_", 0, vt, tk5, map[any]any{}, nil)
				rH0i := xaAirR16a4RenIv(
					xaAirBlkInsts(b0),
					0,
					alLen(xaAirBlkInsts(b0)),
					"_s2_",
					vt,
					nth(2, rH0),
					nth(1, rH0),
					nil,
				)
				smS2 := nth(1, rH0i)
				tk6 := nth(2, rH0i)
				bHs2 := xaAirMkBlk(
					1,
					hs2,
					nth(0, rH0),
					nth(0, rH0i),
					xaAirMkTerm(
						"br",
						[]any{
							alHead(xaAirOptSubstOps([]any{nth(0, xaAirTermArgs(t0))}, smS2, nil)),
							nth(1, xaAirTermArgs(t0)),
							nth(2, xaAirTermArgs(t0)),
						},
						xaAirTermSrc(t0),
						xaAirTermAttrs(t0),
					),
					xaAirBlkAttrs(b0),
				)
				bE1 := xaAirMkBlk(
					2,
					xaAirBlkName(b1),
					nil,
					xaAirBlkInsts(b1),
					xaAirMkTerm(
						"ret",
						xaAirOptSubstOps(xaAirTermArgs(t1), smS2, nil),
						xaAirTermSrc(t1),
						xaAirTermAttrs(t1),
					),
					xaAirBlkAttrs(b1),
				)
				rB2 := xaAirR16a4RenIv(xaAirBlkInsts(b2), 0, alLen(xaAirBlkInsts(b2)), "_s2_", vt, tk6, smS2, nil)
				tk7 := nth(2, rB2)
				bB2 := xaAirMkBlk(
					3,
					xaAirBlkName(b2),
					nil,
					nth(0, rB2),
					xaAirMkTerm(
						"jump",
						[]any{xaAirR16a4RenRef(alHead(xaAirTermArgs(t2)), hnm, hs2, nth(1, rB2))},
						xaAirTermSrc(t2),
						xaAirTermAttrs(t2),
					),
					xaAirBlkAttrs(b2),
				)
				rHa := xaAirR16a4RenPs(ps0, "_a4_", 0, vt, tk7, map[any]any{}, nil)
				rHai := xaAirR16a4RenIv(
					xaAirBlkInsts(b0),
					0,
					alLen(xaAirBlkInsts(b0)),
					"_a4_",
					vt,
					nth(2, rHa),
					nth(1, rHa),
					nil,
				)
				smA4 := nth(1, rHai)
				tk8 := nth(2, rHai)
				bHa4 := xaAirMkBlk(
					4,
					ha4,
					nth(0, rHa),
					nth(0, rHai),
					xaAirMkTerm(
						"br",
						[]any{
							alHead(xaAirOptSubstOps([]any{nth(0, xaAirTermArgs(t0))}, smA4, nil)),
							[]any{alSym("blk-ref"), ea4, nil},
							[]any{alSym("blk-ref"), ba4, nil},
						},
						xaAirTermSrc(t0),
						xaAirTermAttrs(t0),
					),
					xaAirBlkAttrs(b0),
				)
				bEa4 := xaAirMkBlk(
					5,
					ea4,
					nil,
					[]any{xaAirMkInst(nil, "v.zeroupper", nil, nil, nil, nil)},
					xaAirMkTerm(
						"ret",
						xaAirOptSubstOps(xaAirTermArgs(t1), smA4, nil),
						xaAirTermSrc(t1),
						xaAirTermAttrs(t1),
					),
					nil,
				)
				rBa := xaAirR16a4RenIv(nth(0, wr), 0, alLen(nth(0, wr)), "_a4_", vt, tk8, smA4, nil)
				bBa4 := xaAirMkBlk(
					6,
					ba4,
					nil,
					nth(0, rBa),
					xaAirMkTerm(
						"jump",
						[]any{xaAirR16a4RenRef(alHead(xaAirTermArgs(t2)), hnm, ha4, nth(1, rBa))},
						xaAirTermSrc(t2),
						xaAirTermAttrs(t2),
					),
					xaAirBlkAttrs(b2),
				)
				bSel := xaAirMkBlk(
					0,
					hnm,
					ps0,
					[]any{
						xaAirMkInst(
							[]any{[]any{hx, "b1"}},
							"l.cpu.has",
							[]any{[]any{alSym("imm-sym"), "avx2-fma"}},
							nil,
							nil,
							nil,
						),
					},
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), hx},
							[]any{alSym("blk-ref"), ha4, pv0},
							[]any{alSym("blk-ref"), hs2, pv0},
						},
						nil,
						nil,
					),
					[]any{"lv-avx2"},
				)
				return xaAirOptLvAvx2Eff(xaAirOptRebuildFn(fn, []any{bSel, bHs2, bE1, bB2, bHa4, bEa4, bBa4}))
			}
		}
	}
}

func xaAirOptR16F64DivsqrtSlpFn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wproof-body"))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		r := xaAirR16dsBlks(blks, 0, nb, xaAirFnValtbl(fn), map[any]any{}, nil, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirOptR16Avx2DivsqrtFn(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alHead(r))))
		}
	}
}

// local
func xaAirR16RefNm(ref any) any {
	if alEq(xaAirVOpTag(ref), alSym("blk-ref")) {
		return alStr(xaAirVOpArg1(ref))
	} else {
		return ""
	}
}

// local
func xaAirR16RefArgs(ref any) any {
	if alEq(xaAirVOpTag(ref), alSym("blk-ref")) {
		return xaAirVOpArg2(ref)
	} else {
		return nil
	}
}

// Direct AIR-L text wrapper for `xa-air-opt-r16-f64-divsqrt-slp-fn` (used by unit tests).
func xaAirOptR16F64DivsqrtSlpText(txt string) string {
	pr := xaAirParseStr(txt)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		fns := xaAirModFuncs(m)
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), xaAirR16dsMapFns(fns, nil), xaAirModAttrs(m)))
	}
}

// local
func xaAirR16dsMapFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirR16dsMapFns(alTail(fns), alCons(xaAirOptR16F64DivsqrtSlpFn(alHead(fns)), acc))
	}
}

