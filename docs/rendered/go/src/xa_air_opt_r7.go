// [Alien pure view (go) | 226 fns, 0 structs | 0 effectful]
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
	if ((rem <= 0) || (budget <= 0) || (nb > 4800)) {
		return fn
	} else {
		h1 := xaAirOptLlFindSiteEx(
			0,
			nb,
			xaAirFnName(fn),
			xaAirFnRets(fn),
			ceff,
			blocks,
			xaAirFnValtbl(fn),
			cands,
			budget,
			5200,
			true,
		)
		hit := func() any {
			if (!(h1 == nil)) {
				return h1
			} else {
				return xaAirOptLlFindSiteEx(
					0,
					nb,
					xaAirFnName(fn),
					xaAirFnRets(fn),
					ceff,
					blocks,
					xaAirFnValtbl(fn),
					cands,
					budget,
					5200,
					nil,
				)
			}
		}()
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

// Per-function R16 leaf-pwf inline task (order-preserving `pmap-vec` worker for >= 8 fns).
// local
func xaAirR16ilOne(fn any, ptwM any, cands any) any {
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
	f1 := func() any { if alTruthy(ok) { return xaAirR16ilLoop(fn, cands, 64, 4800) }; return fn }()
	if alEq(f1, fn) {
		return fn
	} else {
		return xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(f1)))
	}
}

// local
func xaAirR16ilParTask(t0 any) any {
	return xaAirR16ilOne(nth(0, t0), nth(1, t0), nth(2, t0))
}

// local
func xaAirR16ilMkTasks(fns any, ptwM any, cands any, acc any) any {
	if (fns == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR16ilMkTasks(alTail(fns), ptwM, cands, alCons([]any{alHead(fns), ptwM, cands}, acc))
	}
}

// local
func xaAirR16ilMap(fns any, ptwM any, cands any, acc any) any {
	if ((acc == nil) && (xaListLen(fns) >= 8)) {
		return xaBeX64VecToList(pmapVec(xaAirR16ilParTask, xaAirR16ilMkTasks(fns, ptwM, cands, nil)))
	} else if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirR16ilMap(alTail(fns), ptwM, cands, alCons(xaAirR16ilOne(alHead(fns), ptwM, cands), acc))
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
		return nil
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
	} else if alHas(delM, i) {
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

// Rewrite one `len-lin` peer term list `(c v) ...` through SSA renaming map `sm`.
// local
func xaAirR16a4RenLlTerms(terms any, sm any, acc any) any {
	if (terms == nil) {
		return reverse(acc)
	} else {
		tm := alHead(terms)
		v := nth(1, tm)
		r := alGet(sm, v)
		v1 := func() any { if (pairp(r) && alEq(alHead(r), alSym("var"))) { return alHead(alTail(r)) }; return v }()
		return xaAirR16a4RenLlTerms(alTail(terms), sm, alCons([]any{nth(0, tm), v1}, acc))
	}
}

// Rewrite peer-referencing facts (`len-of` and `len-lin`) through SSA renaming map `sm`.
// local
func xaAirR16a4RenFact(f any, sm any) any {
	if (!pairp(f)) {
		return f
	} else if (alEqual(alHead(f), "len-of") && pairp(alTail(f))) {
		r := alGet(sm, nth(1, f))
		if (pairp(r) && alEq(alHead(r), alSym("var"))) {
			return []any{"len-of", alHead(alTail(r))}
		} else {
			return f
		}
	} else if (alEqual(alHead(f), "len-lin") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
		return alCons("len-lin", alCons(nth(1, f), xaAirR16a4RenLlTerms(alTail(alTail(f)), sm, nil)))
	} else {
		return f
	}
}

// Rewrite every fact in `fs` through SSA renaming map `sm`.
// local
func xaAirR16a4RenFacts(fs any, sm any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xaAirR16a4RenFacts(alTail(fs), sm, alCons(xaAirR16a4RenFact(alHead(fs), sm), acc))
	}
}

// Rewrite operands in `ops` through `sm`, including `imm-fact` payloads (`h.refine`).
// local
func xaAirR16a4RenOps(ops any, sm any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		op1 := func() any { if alEq(xaAirVOpTag(op), alSym("imm-fact")) { return []any{alSym("imm-fact"), xaAirR16a4RenFact(xaAirVOpArg1(op), sm)} }; return xaAirOptSubstOp(op, sm) }()
		return xaAirR16a4RenOps(alTail(ops), sm, alCons(op1, acc))
	}
}

// Pass 1 of parameter renaming: allocate fresh names and populate `sm` for all parameters first.
// local
func xaAirR16a4RenPsNames(ps any, sfx string, idx int64, vt any, taken any, sm any, acc any) any {
	if (ps == nil) {
		return []any{reverse(acc), sm, taken}
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		nn := xaAirOptLoopFreshBlk(alCat(nm, sfx), "", idx, vt, taken)
		return xaAirR16a4RenPsNames(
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

// Pass 2 of parameter renaming: rewrite every parameter's relational facts through the complete `sm`.
// local
func xaAirR16a4RenPsFacts(ps any, sm any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		fs := nth(2, p)
		return xaAirR16a4RenPsFacts(
			alTail(ps),
			sm,
			alCons([]any{
				nth(0, p),
				nth(1, p),
				func() any { if (fs == nil) { return nil }; return xaAirR16a4RenFacts(fs, sm, nil) }(),
			}, acc),
		)
	}
}

// Collision-free fresh renaming of every SSA var defined in `ps`/`iv` (including `len-of`/`len-lin` facts).
// local
func xaAirR16a4RenPs(ps any, sfx string, idx int64, vt any, taken any, sm any, acc any) any {
	r1 := xaAirR16a4RenPsNames(ps, sfx, idx, vt, taken, sm, acc)
	return []any{xaAirR16a4RenPsFacts(nth(0, r1), nth(1, r1), nil), nth(1, r1), nth(2, r1)}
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
		as1 := xaAirR16a4RenOps(xaAirInstArgs(ins), sm, nil)
		fs0 := xaAirInstFacts(ins)
		fs1 := func() any { if (fs0 == nil) { return nil }; return xaAirR16a4RenFacts(fs0, sm, nil) }()
		dr := xaAirR16a4RenDs(xaAirInstDsts(ins), sfx, i, vt, taken, sm, nil)
		return xaAirR16a4RenIv(
			iv,
			alWrap((i + 1)),
			n,
			sfx,
			vt,
			nth(2, dr),
			nth(1, dr),
			alCons(xaAirMkInst(nth(0, dr), xaAirInstOp(ins), as1, fs1, xaAirInstSrc(ins), xaAirInstAttrs(ins)), acc),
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
		alTruthy(xaAirVHasAttrP(at, "no-loop-vec")) ||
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
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "no-loop-vec")) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body"))) {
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

// True when `blk` has zero calls and is neither `handler` nor already `cold` nor a `loop-header`.
// local
func xaAirR17hlPlainBlkP(blk any) bool {
	at := xaAirBlkAttrs(blk)
	return ((!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "cold")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))))
}

// local
func xaAirR17hlNoCallP(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirVAnyCallOpP(alStr(xaAirInstOp(alVecRef(iv, i))))) {
		return nil
	} else {
		return xaAirR17hlNoCallP(iv, alWrap((i + 1)), n)
	}
}

// Tail-recursive 1..3-hop hot-continuation cost check: returns total insts to `hbid` (`<= 10`) or -1.
// local
func xaAirR17hlHotCostWl(wl any, hbid int64, blks []any, bi any, lset any) int64 {
	if (wl == nil) {
		return -1
	} else {
		it := alHead(wl)
		bid := nth(0, it)
		hops := nth(1, it)
		acc := nth(2, it)
		rest := alTail(wl)
		if (bid == hbid) {
			return acc
		} else if ((hops <= 0) || (acc > 10) || (!(alHas(lset, bid)))) {
			return xaAirR17hlHotCostWl(rest, hbid, blks, bi, lset)
		} else {
			blk := alVecRef(blks, bid)
			iv := xaAirBlkInsts(blk)
			ni := alLen(iv)
			tm := xaAirBlkTerm(blk)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			if ((ni > 6) ||
				(!alTruthy(xaAirR17hlPlainBlkP(blk))) ||
				(!(alTruthy(xaAirR17hlNoCallP(iv, 0, ni))))) {
				return xaAirR17hlHotCostWl(rest, hbid, blks, bi, lset)
			} else if (alEqual(top, "jump") &&
				(xaListLen(tas) == 1) &&
				alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref"))) {
				ti := alGet(bi, alStr(xaAirVOpArg1(alHead(tas))))
				return xaAirR17hlHotCostWl(
					func() any { if (ti == nil) { return rest }; return alCons([]any{ti, alWrap((hops - 1)), alWrap((acc + ni))}, rest) }(),
					hbid,
					blks,
					bi,
					lset,
				)
			} else if (alEqual(top, "br") &&
				(xaListLen(tas) == 3) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) {
				t1 := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
				t2 := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
				w1 := func() any { if (t2 == nil) { return rest }; return alCons([]any{t2, alWrap((hops - 1)), alWrap((acc + ni))}, rest) }()
				w2 := func() any { if (t1 == nil) { return w1 }; return alCons([]any{t1, alWrap((hops - 1)), alWrap((acc + ni))}, w1) }()
				return xaAirR17hlHotCostWl(w2, hbid, blks, bi, lset)
			} else {
				return xaAirR17hlHotCostWl(rest, hbid, blks, bi, lset)
			}
		}
	}
}

// local
func xaAirR17hlHotCost(bid int64, hbid int64, blks []any, bi any, lset any, hops int64, acc int64) int64 {
	return xaAirR17hlHotCostWl([]any{[]any{bid, hops, acc}}, hbid, blks, bi, lset)
}

// Collect total instructions reachable from `wl` inside `lset` (stopping at `hbid` and `hot-bid`), up to `fuel` blocks.
// local
func xaAirR17hlColdSub(wl any, hbid int64, hotBid int64, blks []any, bi any, lset any, seen any, tot int64, fuel int64) any {
	if ((wl == nil) || (fuel <= 0)) {
		return alCons(tot, seen)
	} else {
		b := alHead(wl)
		if ((b == hbid) || (b == hotBid) || (!(alHas(lset, b))) || alHas(seen, b)) {
			return xaAirR17hlColdSub(alTail(wl), hbid, hotBid, blks, bi, lset, seen, tot, fuel)
		} else {
			blk := alVecRef(blks, b)
			iv := xaAirBlkInsts(blk)
			tm := xaAirBlkTerm(blk)
			tgs := func() any { if (tm == nil) { return nil }; return xaAirR3dbTargs(xaAirTermArgs(tm), bi, nil) }()
			return xaAirR17hlColdSub(
				xaRevPrepend(tgs, alTail(wl)),
				hbid,
				hotBid,
				blks,
				bi,
				lset,
				alPut(seen, b, true),
				alWrap((tot + alLen(iv))),
				alWrap((fuel - 1)),
			)
		}
	}
}

// True when every predecessor of `b` is inside `sub-m` (so marking `b` cold affects no hot path outside `cold-root`).
// local
func xaAirR17hlAllIn(ps any, subM any) any {
	if (ps == nil) {
		return true
	} else if alHas(subM, alHead(ps)) {
		return xaAirR17hlAllIn(alTail(ps), subM)
	} else {
		return nil
	}
}

// Fixed-point filter of `sub-m`: keep `cold-root` plus every block in `sub-m` whose predecessors all lie in `owned-m`.
// local
func xaAirR17hlGrowOwned(ks any, predsM any, ownedM any, chg any) any {
	if (ks == nil) {
		return alCons(ownedM, chg)
	} else {
		b := alHead(ks)
		if ((!(alHas(ownedM, b))) && alTruthy(xaAirR17hlAllIn(alGet(predsM, b), ownedM))) {
			return xaAirR17hlGrowOwned(alTail(ks), predsM, alPut(ownedM, b, true), true)
		} else {
			return xaAirR17hlGrowOwned(alTail(ks), predsM, ownedM, chg)
		}
	}
}

// local
func xaAirR17hlOwnedFix(ks any, predsM any, ownedM any, rem int64) any {
	if (rem <= 0) {
		return ownedM
	} else {
		r := xaAirR17hlGrowOwned(ks, predsM, ownedM, nil)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaAirR17hlOwnedFix(ks, predsM, alHead(r), alWrap((rem - 1)))
		}
	}
}

// local
func xaAirR17hlMarkM(ks any, blks []any, coldM any) any {
	if (ks == nil) {
		return coldM
	} else {
		b := alHead(ks)
		blk := alVecRef(blks, b)
		return xaAirR17hlMarkM(
			alTail(ks),
			blks,
			func() any { if ((b > 0) && alTruthy(xaAirR17hlPlainBlkP(blk))) { return alPut(coldM, b, true) }; return coldM }(),
		)
	}
}

// local
func xaAirR17hlTryArm(b int64, hotBid int64, coldBid int64, hbid int64, blks []any, bi any, predsM any, lset any, hm any, coldM any) any {
	ps := alGet(predsM, coldBid)
	hc := func() any {
		if ((!(b == hbid)) &&
			(!(alHas(hm, b))) &&
			(!(alHas(hm, coldBid))) &&
			(!(alHas(hm, hotBid))) &&
			alHas(lset, hotBid) &&
			alHas(lset, coldBid) &&
			pairp(ps) &&
			(alTail(ps) == nil) &&
			(alHead(ps) == b) &&
			(!(coldBid == hbid)) &&
			(!(coldBid == b)) &&
			alTruthy(xaAirR17hlPlainBlkP(alVecRef(blks, coldBid)))) {
			return xaAirR17hlHotCost(hotBid, hbid, blks, bi, lset, 3, 0)
		} else {
			return -1
		}
	}()
	if ((hc < 0) || (hc > 10)) {
		return coldM
	} else {
		sr := xaAirR17hlColdSub([]any{coldBid}, hbid, hotBid, blks, bi, lset, map[any]any{}, 0, 32)
		ctot := alHead(sr)
		subM := alTail(sr)
		if ((ctot < 18) || (ctot < alWrap((alWrap((hc + 1)) * 2)))) {
			return coldM
		} else {
			owned := xaAirR17hlOwnedFix(mapKeys(subM), predsM, alPut(map[any]any{}, coldBid, true), 12)
			return xaAirR17hlMarkM(mapKeys(owned), blks, coldM)
		}
	}
}

// local
func xaAirR17hlScanLoop(bids any, hbid int64, blks []any, bi any, predsM any, lset any, hm any, coldM any) any {
	if (bids == nil) {
		return coldM
	} else {
		b := alHead(bids)
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(tas) == 3)) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) ||
			alHas(coldM, b)) {
			return xaAirR17hlScanLoop(alTail(bids), hbid, blks, bi, predsM, lset, hm, coldM)
		} else {
			t1 := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			t2 := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			m1 := func() any { if ((t1 == nil) || (t2 == nil) || (t1 == t2)) { return coldM }; return xaAirR17hlTryArm(b, t1, t2, hbid, blks, bi, predsM, lset, hm, coldM) }()
			m2 := func() any { if ((t1 == nil) || (t2 == nil) || (t1 == t2) || (!(alEq(m1, coldM)))) { return m1 }; return xaAirR17hlTryArm(b, t2, t1, hbid, blks, bi, predsM, lset, hm, m1) }()
			return xaAirR17hlScanLoop(alTail(bids), hbid, blks, bi, predsM, lset, hm, m2)
		}
	}
}

// local
func xaAirR17hlLoops(hs any, hm any, blks []any, bi any, predsM any, rn any, coldM any) any {
	if (hs == nil) {
		return coldM
	} else {
		h := alHead(hs)
		backs := alGet(hm, h)
		lset := xaAirOptLicmBodyWl(backs, alPut(map[any]any{}, h, true), predsM, rn)
		cm1 := func() any { if (alLen(lset) > 80) { return coldM }; return xaAirR17hlScanLoop(mapKeys(lset), h, blks, bi, predsM, lset, hm, coldM) }()
		return xaAirR17hlLoops(alTail(hs), hm, blks, bi, predsM, rn, cm1)
	}
}

// local
func xaAirR17hlApply(blks []any, b int64, nb int64, coldM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		nblk := func() any {
			if (!(alHas(coldM, b))) {
				return blk
			} else {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirBlkTerm(blk),
					alCons("cold", xaAirBlkAttrs(blk)),
				)
			}
		}()
		return xaAirR17hlApply(blks, alWrap((b + 1)), nb, coldM, alCons(nblk, acc))
	}
}

func xaAirOptR17HotLayoutFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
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
				hm := xaAirOptLicmBackedges(rpo, blks, bi, idom, map[any]any{})
				rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
				coldM := xaAirR17hlLoops(mapKeys(hm), hm, blks, bi, predsM, rn, map[any]any{})
				if (alLen(coldM) == 0) {
					return fn
				} else {
					return xaAirOptRebuildFn(fn, xaAirR17hlApply(blks, 0, nb, coldM, nil))
				}
			}
		}
	}
}

// Build map of SSA names proven `>= 0` (either `(range lo hi)` param fact with `lo >= 0`, `l.ult v C` guard
// true-edge, or `(l.shl nonneg k)` with `0 <= k <= 3` where `nonneg` has bounded range/ult).
// local
func xaAirR17sfParamNn(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		fs := func() any { if (xaListLen(p) >= 3) { return nth(2, p) }; return nil }()
		ok := xaAirR17sfFactsNnP(fs)
		return xaAirR17sfParamNn(
			alTail(ps),
			func() any { if alTruthy(ok) { return alPut(m, nm, true) }; return m }(),
		)
	}
}

// True when `(range lo hi)` proves `0 <= x <= 2^26` (`67108864`), guaranteeing `((x << 3) + 1024) * 4 < 2^31`
// with ZERO possibility of 64-bit scaled-index address wraparound!
// local
func xaAirR17sfFactsNnP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		(xaListLen(alHead(fs)) == 3) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		alTruthy(xaAirS3FixnumP(nth(2, alHead(fs)))) &&
		(nth(1, alHead(fs)) >= 0) &&
		(nth(2, alHead(fs)) <= 67108864)) {
		return true
	} else {
		return xaAirR17sfFactsNnP(alTail(fs))
	}
}

// True when `tgt` is strictly edge-dominated by `b -> tgt` (single predecessor `b`, `tgt != b`, `tgt != other`).
// local
func xaAirR17sfSoleEdgeP(b int64, tgt any, other any, predsM any) bool {
	return ((!(tgt == nil)) &&
		(!(tgt == b)) &&
		((other == nil) || (!(tgt == other))) &&
		alTruthy(func() any {
			ps := alGet(predsM, tgt)
			return (pairp(ps) && (alTail(ps) == nil) && (alHead(ps) == b))
		}()))
}

// Collect vars proven in `[0, C)` (`0 <= C <= 2^26`) -- CONVENTION: every `(cons blk C)` in `nn-m` stores an
// EXCLUSIVE upper bound `C` (`0 <= v < C`, inclusive `[0, C-1]`). `dom-ub` returns inclusive `C-1`; `edge-ult-lim` converts back to `du+1`.
func xaAirR17sfEdgeUltLim(p int64, tb int64, xnm string, blks []any, bi any, defM any, m any, idom any, nb int64) int64 {
	pblk := alVecRef(blks, p)
	tm := xaAirBlkTerm(pblk)
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	direct := func() any {
		if ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			alEqual(alGet(bi, alStr(xaAirVOpArg1(nth(1, tas)))), tb) &&
			(!(alEqual(alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))), tb)))) {
			ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
			if ((xaListLen(cas) == 2) &&
				alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, cas)), xnm) &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
				(xaAirVOpArg1(nth(1, cas)) >= 0) &&
				(xaAirVOpArg1(nth(1, cas)) <= 67108864)) {
				return xaAirVOpArg1(nth(1, cas))
			} else {
				return -1
			}
		} else {
			return -1
		}
	}()
	if (direct >= 0) {
		return direct
	} else if alHas(m, xnm) {
		du := xaAirR17sfDomUb(alGet(m, xnm), p, idom, nb, -1)
		if ((du >= 0) && (du < 67108864)) {
			return alWrap((du + 1))
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// local
func xaAirR17sfAllPredsLim(ps any, tb int64, xnm string, blks []any, bi any, defM any, m any, idom any, nb int64, hi int64) int64 {
	if (ps == nil) {
		return hi
	} else {
		pl := xaAirR17sfEdgeUltLim(alHead(ps), tb, xnm, blks, bi, defM, m, idom, nb)
		if (pl < 0) {
			return -1
		} else {
			return xaAirR17sfAllPredsLim(
				alTail(ps),
				tb,
				xnm,
				blks,
				bi,
				defM,
				m,
				idom,
				nb,
				func() any { if (pl > hi) { return pl }; return hi }(),
			)
		}
	}
}

// local
func xaAirR17sfScanAndIv(iv []any, i int64, n int64, b int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		m1 := func() any {
			if (alEqual(op, "l.and") &&
				(xaListLen(as) == 2) &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) >= 0) &&
				(xaAirVOpArg1(nth(1, as)) < 67108864)) {
				dn := xaAirVDstName(alHead(ds))
				return alPut(m, dn, alCons(alCons(b, alWrap((xaAirVOpArg1(nth(1, as)) + 1))), alGet(m, dn)))
			} else {
				return m
			}
		}()
		return xaAirR17sfScanAndIv(iv, alWrap((i + 1)), n, b, m1)
	}
}

// local
func xaAirR17sfScanNn(blks []any, b int64, nb int64, bi any, predsM any, defM any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		m0 := xaAirR17sfParamNn(xaAirBlkParams(blk), m)
		m1 := xaAirR17sfScanAndIv(iv, 0, alLen(iv), b, m0)
		if ((tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(tas) == 3)) ||
			(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))))) {
			return xaAirR17sfScanNn(blks, alWrap((b + 1)), nb, bi, predsM, defM, m1)
		} else {
			cins := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
			cas := func() any { if (cins == nil) { return nil }; return xaAirInstArgs(cins) }()
			tb := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			fb := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			m2 := func() any {
				if (alEqual(cop, "l.ult") &&
					(xaListLen(cas) == 2) &&
					alTruthy(xaAirR17sfSoleEdgeP(b, tb, fb, predsM)) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
					(xaAirVOpArg1(nth(1, cas)) >= 0) &&
					(xaAirVOpArg1(nth(1, cas)) <= 67108864)) {
					return alPut(m1, xaAirVOpArg1(nth(0, cas)), alCons(alCons(tb, xaAirVOpArg1(nth(1, cas))), alGet(m1, xaAirVOpArg1(nth(0, cas)))))
				} else {
					return m1
				}
			}()
			return xaAirR17sfScanNn(blks, alWrap((b + 1)), nb, bi, predsM, defM, m2)
		}
	}
}

// Second pass over multi-predecessor join blocks `b`: if EVERY predecessor of `b` proves `x in [0, C_p)` for some
// `l.ult x C` targeting `b`, add `(cons b max(C_p))` to `nn-m`!
// local
func xaAirR17sfScanNnJoins(blks []any, b int64, nb int64, bi any, predsM any, defM any, idom any, m any) any {
	if (b >= nb) {
		return xaAirR19NnBparams(blks, nb, bi, predsM, defM, idom, m, 3)
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		m1 := func() any {
			if ((!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "br") &&
				(xaListLen(tas) == 3) &&
				alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) {
				cins := alGet(defM, xaAirVOpArg1(nth(0, tas)))
				cas := func() any { if ((!(cins == nil)) && alEqual(alStr(xaAirInstOp(cins)), "l.ult")) { return xaAirInstArgs(cins) }; return nil }()
				tb := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
				ps := func() any { if ((!(tb == nil)) && (tb > 0)) { return alGet(predsM, tb) }; return nil }()
				if ((xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					pairp(ps) &&
					pairp(alTail(ps))) {
					xnm := xaAirVOpArg1(nth(0, cas))
					hl := xaAirR17sfAllPredsLim(ps, tb, xnm, blks, bi, defM, m, idom, nb, 0)
					if (hl > 0) {
						return alPut(m, xnm, alCons(alCons(tb, hl), alGet(m, xnm)))
					} else {
						return m
					}
				} else {
					return m
				}
			} else {
				return m
			}
		}()
		return xaAirR17sfScanNnJoins(blks, alWrap((b + 1)), nb, bi, predsM, defM, idom, m1)
	}
}

// Return tight proven upper bound `hi <= 67108864` (with `0 <= v <= hi`) at block `cur`, or `-1` if unproven!
func xaAirR17sfDomUb(bs any, cur int64, idom any, nb int64, best int64) int64 {
	if (bs == nil) {
		return best
	} else if alEq(bs, true) {
		return 67108864
	} else {
		pr := alHead(bs)
		tb := alHead(pr)
		lim := alWrap((alTail(pr) - 1))
		nbest := func() any { if ((lim >= 0) && alTruthy(xaAirR1DomP(tb, cur, idom, nb)) && ((best < 0) || (lim < best))) { return lim }; return best }()
		return xaAirR17sfDomUb(alTail(bs), cur, idom, nb, nbest)
	}
}

// Return proven upper bound `ub >= 0` (`0 <= v <= ub < 2^30`) at block `cur`, or `-1` if unproven.
// Tail-recursive upper bound for `i64` `v` at `cur` via `(u << sh) + add-c`: requires `i64` width on every link and
// enforces `<= 2^30` (`1073741824`) so `4 * idx + d` can never wrap 32-bit or 64-bit address arithmetic.
// Strict tail-recursive worklist computing proven inclusive upper bound `0 <= v <= ub` at block `cur`,
// walking through `l.shl`, `l.sar`/`l.shr`/`l.lshr`, `l.add` by non-negative imm, `l.select`, and non-negative imms.
// Each work item is `(list op sh-l sh-r add-c depth)` evaluating `(((ub(op) >> sh-r) << sh-l) + add-c)`.
// local
func xaAirR17sfUbWl(wl any, cur int64, vt any, nnM any, defM any, idom any, nb int64, acc int64) int64 {
	if (wl == nil) {
		return acc
	} else {
		it := alHead(wl)
		op := nth(0, it)
		shl := nth(1, it)
		shr := nth(2, it)
		addc := nth(3, it)
		dp := nth(4, it)
		tg := xaAirVOpTag(op)
		if ((dp <= 0) || (shl > 8) || (shr > 16) || (addc > 1048576)) {
			return -1
		} else if (alEq(tg, alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
			(xaAirVOpArg1(op) >= 0) &&
			(xaAirVOpArg1(op) <= 67108864)) {
			u0 := alShr(xaAirVOpArg1(op), shr)
			res := alWrap((alWrap(alShl(u0, shl)) + addc))
			if (res > 1073741824) {
				return -1
			} else {
				return xaAirR17sfUbWl(
					alTail(wl),
					cur,
					vt,
					nnM,
					defM,
					idom,
					nb,
					func() any { if (res > acc) { return res }; return acc }(),
				)
			}
		} else if (!(alEq(tg, alSym("var")))) {
			return -1
		} else {
			v := xaAirVOpArg1(op)
			if (!(alEqual(alStr(xaAirVOpType(op, vt)), "i64"))) {
				return -1
			} else if alHas(nnM, v) {
				ub := xaAirR17sfDomUb(alGet(nnM, v), cur, idom, nb, -1)
				if ((ub < 0) || (ub > 67108864)) {
					return -1
				} else {
					res := alWrap((alWrap(alShl(alShr(ub, shr), shl)) + addc))
					if (res > 1073741824) {
						return -1
					} else {
						return xaAirR17sfUbWl(
							alTail(wl),
							cur,
							vt,
							nnM,
							defM,
							idom,
							nb,
							func() any { if (res > acc) { return res }; return acc }(),
						)
					}
				}
			} else {
				ins := alGet(defM, v)
				iop := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
				as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
				if (alEqual(iop, "l.shl") &&
					(shr == 0) &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
					(xaAirVOpArg1(nth(1, as)) >= 0) &&
					(xaAirVOpArg1(nth(1, as)) <= 3)) {
					return xaAirR17sfUbWl(
						alCons([]any{nth(0, as), alWrap((shl + xaAirVOpArg1(nth(1, as)))), 0, addc, alWrap((dp - 1))}, alTail(wl)),
						cur,
						vt,
						nnM,
						defM,
						idom,
						nb,
						acc,
					)
				} else if ((alEqual(iop, "l.sar") || alEqual(iop, "l.shr") || alEqual(iop, "l.lshr")) &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
					(xaAirVOpArg1(nth(1, as)) >= 0) &&
					(xaAirVOpArg1(nth(1, as)) <= 16)) {
					return xaAirR17sfUbWl(
						alCons([]any{nth(0, as), shl, alWrap((shr + xaAirVOpArg1(nth(1, as)))), addc, alWrap((dp - 1))}, alTail(wl)),
						cur,
						vt,
						nnM,
						defM,
						idom,
						nb,
						acc,
					)
				} else if (alEqual(iop, "l.select") && (xaListLen(as) == 3)) {
					return xaAirR17sfUbWl(
						alCons([]any{nth(1, as), shl, shr, addc, alWrap((dp - 1))}, alCons([]any{nth(2, as), shl, shr, addc, alWrap((dp - 1))}, alTail(wl))),
						cur,
						vt,
						nnM,
						defM,
						idom,
						nb,
						acc,
					)
				} else if (alEqual(iop, "l.add") &&
					(shr == 0) &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
					(xaAirVOpArg1(nth(1, as)) >= 0) &&
					(xaAirVOpArg1(nth(1, as)) <= 1024)) {
					return xaAirR17sfUbWl(
						alCons([]any{
							nth(0, as),
							shl,
							0,
							alWrap((addc + alWrap(alShl(xaAirVOpArg1(nth(1, as)), shl)))),
							alWrap((dp - 1)),
						}, alTail(wl)),
						cur,
						vt,
						nnM,
						defM,
						idom,
						nb,
						acc,
					)
				} else {
					return -1
				}
			}
		}
	}
}

// local
func xaAirR17sfUbAt(v string, cur int64, vt any, nnM any, defM any, idom any, nb int64, depth int64, sh int64, addC int64) int64 {
	return xaAirR17sfUbWl(
		[]any{[]any{[]any{alSym("var"), v}, sh, 0, addC, depth}},
		cur,
		vt,
		nnM,
		defM,
		idom,
		nb,
		-1,
	)
}

// local
func xaAirR17sfNnAtP(v string, cur int64, vt any, nnM any, defM any, idom any, nb int64, depth int64) bool {
	return (xaAirR17sfUbAt(v, cur, vt, nnM, defM, idom, nb, depth, 0, 0) >= 0)
}

// Kill `ents` (`(list base idx d val)`) on a constant-offset `(l.store T base o _)` ONLY if it may overlap!
// Contract (matches `xa_air_lower_tvec.aln:383`, `xa_air_verify.aln:943`, `xa_air_opt_r3.aln:1406`): in Alien AIR-L,
// `l.store`/`l.storex` are non-volatile, non-trapping raw stores onto already-verified RW GC-heap objects (frozen/readonly
// checks run via header bit tests or `call.rt` BEFORE lowering to `l.store`/`l.storex`, and `imm-data` is statically rejected).
// local
func xaAirR17sfKillSt(ents any, bstr string, o int64, sz int64, cur int64, vt any, nnM any, defM any, idom any, blks []any, nb int64, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else {
		e := alHead(ents)
		eb := nth(0, e)
		ei := nth(1, e)
		ed := nth(2, e)
		disj := alAnd(
			alEqual(eb, bstr),
			func() any {
				return func() any {
					if (ei == nil) {
						return alAnd(
							(o >= 0),
							func() any {
								return alAnd(
									(ed >= 0),
									func() any {
										return func() any { if (o <= ed) { return (alWrap((ed - o)) >= sz) }; return (alWrap((o - ed)) >= 4) }()
									},
								)
							},
						)
					} else {
						return alOr(
							alAnd(
								(o >= 0),
								func() any {
									return alAnd(
										(o <= ed),
										func() any {
											return alAnd(
												(alWrap((ed - o)) >= sz),
												func() any {
													return xaAirR17sfNnAtP(ei, cur, vt, nnM, defM, idom, nb, 4)
												},
											)
										},
									)
								},
							),
							func() any {
								return alAnd((sz == 4), func() any { return xaAirR17spStrideDisjP(ei, ed, o, defM, blks, nb) })
							},
						)
					}
				}()
			},
		)
		return xaAirR17sfKillSt(
			alTail(ents),
			bstr,
			o,
			sz,
			cur,
			vt,
			nnM,
			defM,
			idom,
			blks,
			nb,
			func() any { if alTruthy(disj) { return alCons(e, acc) }; return acc }(),
		)
	}
}

// local
func xaAirR17sfFind(ents any, base string, idx any, d int64) any {
	if (ents == nil) {
		return nil
	} else if (alEqual(nth(0, alHead(ents)), base) &&
		alEqual(nth(1, alHead(ents)), idx) &&
		(nth(2, alHead(ents)) == d)) {
		return alHead(ents)
	} else {
		return xaAirR17sfFind(alTail(ents), base, idx, d)
	}
}

// Keep `(base, idx, d)` entries disjoint from `(l.storex i32 base2 idx2 4 d2 _)`:
// identical `base` & `idx` with `|d2 - d| >= 4` (overflow-safe ordered subtraction on non-negative fixnums!) cannot overlap.
// local
func xaAirR17sfKillStx(ents any, bstr string, istr string, d2 int64, cur int64, vt any, nnM any, defM any, idom any, blks []any, nb int64, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else {
		e := alHead(ents)
		eb := nth(0, e)
		ei := nth(1, e)
		ed := nth(2, e)
		disj := alAnd(
			alEqual(eb, bstr),
			func() any {
				return func() any {
					if (ei == nil) {
						return alOr(
							alAnd(
								(ed >= 0),
								func() any {
									return alAnd(
										(ed <= d2),
										func() any {
											return alAnd(
												(alWrap((d2 - ed)) >= 4),
												func() any {
													return xaAirR17sfNnAtP(istr, cur, vt, nnM, defM, idom, nb, 4)
												},
											)
										},
									)
								},
							),
							func() any {
								return xaAirR17spStrideDisjP(istr, d2, ed, defM, blks, nb)
							},
						)
					} else {
						return alAnd(
							alEqual(ei, istr),
							func() any {
								return alAnd(
									(d2 >= 0),
									func() any {
										return alAnd(
											(ed >= 0),
											func() any {
												return func() any { if (d2 <= ed) { return (alWrap((ed - d2)) >= 4) }; return (alWrap((d2 - ed)) >= 4) }()
											},
										)
									},
								)
							},
						)
					}
				}()
			},
		)
		return xaAirR17sfKillStx(
			alTail(ents),
			bstr,
			istr,
			d2,
			cur,
			vt,
			nnM,
			defM,
			idom,
			blks,
			nb,
			func() any { if alTruthy(disj) { return alCons(e, acc) }; return acc }(),
		)
	}
}

// local
func xaAirR17sfFwdIv(iv []any, i int64, n int64, cur int64, vt any, nnM any, defM any, idom any, blks []any, nb int64, ents any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			subM,
			chg,
			ents,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.loadx") &&
			(xaListLen(as) == 5) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			(alEq(xaAirVOpTag(nth(2, as)), alSym("var")) ||
				(alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
					(xaAirVOpArg1(nth(2, as)) >= 0) &&
					(xaAirVOpArg1(nth(2, as)) <= 16777216))) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as)))) &&
			(xaAirVOpArg1(nth(4, as)) >= 0) &&
			pairp(xaAirInstDsts(ins)) &&
			(alTail(xaAirInstDsts(ins)) == nil)) {
			base := xaAirVOpArg1(nth(1, as))
			isC := alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i"))
			idx := func() any { if alTruthy(isC) { return nil }; return xaAirVOpArg1(nth(2, as)) }()
			d := func() any { if alTruthy(isC) { return alWrap((xaAirVOpArg1(nth(4, as)) + alWrap((4 * xaAirVOpArg1(nth(2, as)))))) }; return xaAirVOpArg1(nth(4, as)) }()
			dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
			hit := xaAirR17sfFind(ents, base, idx, d)
			if (!(hit == nil)) {
				return xaAirR17sfFwdIv(
					iv,
					alWrap((i + 1)),
					n,
					cur,
					vt,
					nnM,
					defM,
					idom,
					blks,
					nb,
					ents,
					alPut(subM, dnm, nth(3, hit)),
					acc,
					true,
				)
			} else {
				nins := func() any {
					if alTruthy(isC) {
						return xaAirMkInst(
							xaAirInstDsts(ins),
							"l.load",
							[]any{[]any{alSym("imm-type"), "i32"}, nth(1, as), []any{alSym("imm-i"), d}},
							nil,
							xaAirInstSrc(ins),
							nil,
						)
					} else {
						return ins
					}
				}()
				return xaAirR17sfFwdIv(
					iv,
					alWrap((i + 1)),
					n,
					cur,
					vt,
					nnM,
					defM,
					idom,
					blks,
					nb,
					alCons([]any{base, idx, d, []any{alSym("var"), dnm}}, ents),
					subM,
					alCons(nins, acc),
					alOr(chg, func() any { return isC }),
				)
			}
		} else if (alEqual(op, "l.storex") &&
			(xaListLen(as) == 6) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as)))) &&
			(xaAirVOpArg1(nth(4, as)) >= 0) &&
			alEq(xaAirVOpTag(nth(5, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(5, as), vt)), "i32")) {
			base := xaAirVOpArg1(nth(1, as))
			idx := xaAirVOpArg1(nth(2, as))
			d := xaAirVOpArg1(nth(4, as))
			vop := nth(5, as)
			hit := xaAirR17sfFind(ents, base, idx, d)
			if ((!(hit == nil)) && alEqual(nth(3, hit), vop)) {
				return xaAirR17sfFwdIv(
					iv,
					alWrap((i + 1)),
					n,
					cur,
					vt,
					nnM,
					defM,
					idom,
					blks,
					nb,
					ents,
					subM,
					acc,
					true,
				)
			} else {
				return xaAirR17sfFwdIv(
					iv,
					alWrap((i + 1)),
					n,
					cur,
					vt,
					nnM,
					defM,
					idom,
					blks,
					nb,
					alCons([]any{base, idx, d, vop}, xaAirR17sfKillStx(ents, base, idx, d, cur, vt, nnM, defM, idom, blks, nb, nil)),
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
			sz := xaAirR2mTySz(xaAirVOpArg1(nth(0, as)))
			bstr := xaAirVOpArg1(nth(1, as))
			off := xaAirVOpArg1(nth(2, as))
			e1 := func() any { if (sz > 0) { return xaAirR17sfKillSt(ents, bstr, off, sz, cur, vt, nnM, defM, idom, blks, nb, nil) }; return nil }()
			e2 := func() any {
				if (alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
					(off >= 0) &&
					alEq(xaAirVOpTag(nth(3, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(3, as), vt)), "i32")) {
					return alCons([]any{bstr, nil, off, nth(3, as)}, e1)
				} else {
					return e1
				}
			}()
			return xaAirR17sfFwdIv(
				iv,
				alWrap((i + 1)),
				n,
				cur,
				vt,
				nnM,
				defM,
				idom,
				blks,
				nb,
				e2,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.load") ||
			alEqual(op, "l.val.bits") ||
			alEqual(op, "l.fix.word") ||
			alEqual(op, "l.bitcast") ||
			alEqual(op, "l.add") ||
			alEqual(op, "l.sub") ||
			alEqual(op, "l.mul") ||
			alEqual(op, "l.sar") ||
			alEqual(op, "l.shl") ||
			alEqual(op, "l.sext") ||
			alEqual(op, "l.zext") ||
			alEqual(op, "l.trunc") ||
			alEqual(op, "l.and") ||
			alEqual(op, "l.or") ||
			alEqual(op, "l.xor") ||
			alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.ge") ||
			alEqual(op, "l.ult") ||
			alEqual(op, "l.ule") ||
			alEqual(op, "l.select") ||
			alEqual(op, "h.const")) {
			return xaAirR17sfFwdIv(
				iv,
				alWrap((i + 1)),
				n,
				cur,
				vt,
				nnM,
				defM,
				idom,
				blks,
				nb,
				ents,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else {
			return xaAirR17sfFwdIv(
				iv,
				alWrap((i + 1)),
				n,
				cur,
				vt,
				nnM,
				defM,
				idom,
				blks,
				nb,
				nil,
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// Intersect `ents` lists across all predecessors of `b`: keep `(base, idx, d, val)` iff every pred is in `out-m`
// and carries that exact `(base, idx, d, val)` tuple!
// local
func xaAirR17sfInEnts(e any, ents any) bool {
	if (ents == nil) {
		return nil
	} else if alEqual(alHead(ents), e) {
		return true
	} else {
		return xaAirR17sfInEnts(e, alTail(ents))
	}
}

// local
func xaAirR17sfInter2(e1 any, e2 any, acc any) any {
	if (e1 == nil) {
		return reverse(acc)
	} else {
		return xaAirR17sfInter2(
			alTail(e1),
			e2,
			func() any { if alTruthy(xaAirR17sfInEnts(alHead(e1), e2)) { return alCons(alHead(e1), acc) }; return acc }(),
		)
	}
}

// local
func xaAirR17sfMergePreds(ps any, blks []any, bnm string, bps any, outM any, cur any) any {
	if (ps == nil) {
		return cur
	} else if (!(alHas(outM, alHead(ps)))) {
		return nil
	} else {
		pe := xaAirR17sfPredEnts(alHead(ps), blks, bnm, bps, outM)
		if (pe == nil) {
			return nil
		} else {
			return xaAirR17sfMergePreds(alTail(ps), blks, bnm, bps, outM, xaAirR17sfInter2(cur, pe, nil))
		}
	}
}

// Extend R17-2 `l.storex`/`l.loadx` forwarding across RPO dominator/join paths (exact phi-translated pred intersection).
// local
func xaAirR17sfBlksRpo(rpo any, blks []any, predsM any, vt any, nnM any, defM any, idom any, nb int64, outM any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{xaAirR2ApplyEdits(blks, 0, nb, edits, nil), subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		bnm := alStr(xaAirBlkName(blk))
		bps := xaAirBlkParams(blk)
		ps := alGet(predsM, b)
		inEnts := func() any {
			if ((b > 0) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
				pairp(ps) &&
				alHas(outM, alHead(ps))) {
				e0 := xaAirR17sfPredEnts(alHead(ps), blks, bnm, bps, outM)
				if (alTail(ps) == nil) {
					return e0
				} else {
					return xaAirR17sfMergePreds(alTail(ps), blks, bnm, bps, outM, e0)
				}
			} else {
				return nil
			}
		}()
		r := xaAirR17sfFwdIv(
			iv,
			0,
			alLen(iv),
			b,
			vt,
			nnM,
			defM,
			idom,
			blks,
			nb,
			inEnts,
			map[any]any{},
			nil,
			nil,
		)
		bchg := nth(2, r)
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
		sm1 := func() any { if (alLen(nth(1, r)) == 0) { return subM }; return xaAirR2mMergeMap(mapKeys(nth(1, r)), nth(1, r), subM) }()
		return xaAirR17sfBlksRpo(
			alTail(rpo),
			blks,
			predsM,
			vt,
			nnM,
			defM,
			idom,
			nb,
			alPut(outM, b, nth(3, r)),
			sm1,
			edits1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

func xaAirOptR17StorexFwdFn(fn any) any {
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
			nn0 := xaAirR17sfScanNn(
				blks,
				0,
				nb,
				bi,
				predsM,
				defM,
				xaAirR17sfParamNn(xaAirFnParams(fn), map[any]any{}),
			)
			nnM := xaAirR17sfScanNnJoins(blks, 0, nb, bi, predsM, defM, idom, nn0)
			r := xaAirR17sfBlksRpo(
				rpo,
				blks,
				predsM,
				vt,
				nnM,
				defM,
				idom,
				nb,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
			)
			if (!(alTruthy(nth(2, r)))) {
				return fn
			} else {
				sm0 := nth(1, r)
				n0 := alLen(sm0)
				sm := func() any { if (n0 == 0) { return sm0 }; return xaAirR2mFlatten(mapKeys(sm0), sm0, alWrap((n0 + 2)), map[any]any{}) }()
				if ((sm == nil) || ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, sm)))))) {
					return fn
				} else {
					b2 := func() any { if (alLen(sm) == 0) { return nth(0, r) }; return xaAirOptApplySubstBlks(nth(0, r), 0, nb, sm, nil) }()
					return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2))
				}
			}
		}
	}
}

// True when `fn` param `nm` is an `i32-vec` with `(len-is L)` proving `[off, off + 4)` strictly inside `[11, 11+4*L)`.
// local
func xaAirR17spParamLen(ps any, nm string) int64 {
	if (ps == nil) {
		return -1
	} else {
		p := alHead(ps)
		if (!(alEqual(xaAirVParamName(p), nm))) {
			return xaAirR17spParamLen(alTail(ps), nm)
		} else if (xaListLen(p) < 3) {
			return -1
		} else {
			return xaAirR17spFactsI32len(nth(2, p), nil, -1)
		}
	}
}

// local
func xaAirR17spFactsI32len(fs any, kindOk any, ln int64) int64 {
	if (fs == nil) {
		if alTruthy(kindOk) {
			return ln
		} else {
			return -1
		}
	} else {
		f := alHead(fs)
		if (pairp(f) &&
			alEqual(alStr(alHead(f)), "kind") &&
			(xaListLen(f) == 2) &&
			alEqual(alStr(nth(1, f)), "i32-vec")) {
			return xaAirR17spFactsI32len(alTail(fs), true, ln)
		} else if (pairp(f) &&
			alEqual(alStr(alHead(f)), "len-is") &&
			(xaListLen(f) == 2) &&
			alTruthy(xaAirS3FixnumP(nth(1, f))) &&
			(nth(1, f) > 0)) {
			return xaAirR17spFactsI32len(alTail(fs), kindOk, nth(1, f))
		} else {
			return xaAirR17spFactsI32len(alTail(fs), kindOk, ln)
		}
	}
}

// Return proven `i32-vec` length of `base` if `base` is an `i32-vec` fn-param, block-param (at a block dominating
// `hbid`), or inst with `(len-is L)` / `call.rt rt_b_i32_vec_make` strictly dominating `hbid` (`db != hbid`)!
// local
func xaAirR17spVarLen(fn any, blks []any, base string, hbid int64, vt any, defM any, idom any, nb int64) int64 {
	pl := xaAirR17spParamLen(xaAirFnParams(fn), base)
	if (pl > 0) {
		return pl
	} else {
		ve := alGet(vt, base)
		db := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
		if ((!numberp(db)) || (db < 0) || (!(alTruthy(xaAirR1DomP(db, hbid, idom, nb))))) {
			return -1
		} else {
			bpl := xaAirR17spParamLen(xaAirBlkParams(alVecRef(blks, db)), base)
			if (bpl > 0) {
				return bpl
			} else if (db == hbid) {
				return -1
			} else {
				ins := alGet(defM, base)
				if (ins == nil) {
					return -1
				} else {
					fl := xaAirR17spFactsI32len(xaAirInstFacts(ins), nil, -1)
					if (fl > 0) {
						return fl
					} else {
						op := alStr(xaAirInstOp(ins))
						as := xaAirInstArgs(ins)
						if (alEqual(op, "call.rt") &&
							(xaListLen(as) >= 2) &&
							alEq(xaAirVOpTag(nth(0, as)), alSym("imm-sym")) &&
							alEqual(alStr(xaAirVOpArg1(nth(0, as))), "rt_b_i32_vec_make") &&
							alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
							ci := alGet(defM, xaAirVOpArg1(nth(1, as)))
							cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
							cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
							if (alEqual(cop, "h.const") &&
								(xaListLen(cas) == 1) &&
								alEq(xaAirVOpTag(alHead(cas)), alSym("imm-i")) &&
								alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(cas)))) &&
								(xaAirVOpArg1(alHead(cas)) > 0) &&
								((xaAirVOpArg1(alHead(cas)) & 7) == 0)) {
								return alShr(xaAirVOpArg1(alHead(cas)), 3)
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
	}
}

// Overflow-safe byte-end (`11 + 4 * ln`) for `0 < ln <= 2^28` (`268435456`, so `end-b <= 2^30 + 11 << FIXNUM_MAX`).
// local
func xaAirR17spEndB(ln int64) int64 {
	if ((ln > 0) && (ln <= 268435456)) {
		return alWrap((11 + alWrap((4 * ln))))
	} else {
		return -1
	}
}

// Overflow-safe ordered-subtraction range check: `[o, o + sz) subset [11, end-b)`.
// local
func xaAirR17spRangeOkP(o int64, sz int64, endB int64) bool {
	return ((endB >= 15) && (sz >= 1) && (o >= 11) && (o <= endB) && (alWrap((endB - o)) >= sz))
}

// local
func xaAirR17spInboundsAtP(fn any, blks []any, base string, off int64, hbid int64, vt any, defM any, idom any, nb int64) bool {
	return xaAirR17spRangeOkP(
		off,
		4,
		xaAirR17spEndB(xaAirR17spVarLen(fn, blks, base, hbid, vt, defM, idom, nb)),
	)
}

// Pure non-memory allowlist for `F` blocks (forbids calls, allocs, barriers, unknown side effects).
func xaAirR17spPureOpP(op string) bool {
	return (alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.bitcast") ||
		alEqual(op, "h.const") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.lshr") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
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
		alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.feq") ||
		alEqual(op, "l.flt") ||
		alEqual(op, "l.fle") ||
		alEqual(op, "l.fgt") ||
		alEqual(op, "l.fge") ||
		alEqual(op, "l.i2f") ||
		alEqual(op, "l.f2i") ||
		alEqual(op, "l.fneg") ||
		alEqual(op, "l.fabs"))
}

// True when SSA var `v` is proven a multiple of `1 << k` (`1 <= k <= 4`): either directly `(l.shl _ (i k))`,
// or a block param whose every incoming edge passes `(l.shl _ (i k))` or itself!
// local
func xaAirR17spShlK(v string, defM any, blks []any, nb int64) int64 {
	ins := alGet(defM, v)
	op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if (alEqual(op, "l.shl") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
		(xaAirVOpArg1(nth(1, as)) >= 1) &&
		(xaAirVOpArg1(nth(1, as)) <= 4)) {
		return xaAirVOpArg1(nth(1, as))
	} else {
		return xaAirR17spParamShlK(blks, 0, nb, v, defM)
	}
}

func xaAirR17spFindPidx(ps any, v string, k int64) int64 {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), v) {
		return k
	} else {
		return xaAirR17spFindPidx(alTail(ps), v, alWrap((k + 1)))
	}
}

// local
func xaAirR17spEdgeShl(ops any, bnm string, pidx int64, v string, defM any, k int64) int64 {
	if (ops == nil) {
		return k
	} else {
		a := alHead(ops)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), bnm)) {
			ea := xaAirVOpArg2(a)
			if (pidx >= xaListLen(ea)) {
				return -1
			} else {
				ev := nth(pidx, ea)
				if (!(alEq(xaAirVOpTag(ev), alSym("var")))) {
					return -1
				} else if alEqual(xaAirVOpArg1(ev), v) {
					return xaAirR17spEdgeShl(alTail(ops), bnm, pidx, v, defM, k)
				} else {
					ins := alGet(defM, xaAirVOpArg1(ev))
					op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
					as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
					if (alEqual(op, "l.shl") &&
						(xaListLen(as) == 2) &&
						alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
						(xaAirVOpArg1(nth(1, as)) >= 1) &&
						(xaAirVOpArg1(nth(1, as)) <= 4) &&
						((k == 0) || (k == xaAirVOpArg1(nth(1, as))))) {
						return xaAirR17spEdgeShl(alTail(ops), bnm, pidx, v, defM, xaAirVOpArg1(nth(1, as)))
					} else {
						return -1
					}
				}
			}
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17spEdgeShl(alCons(nth(2, a), alTail(ops)), bnm, pidx, v, defM, k)
		} else {
			return xaAirR17spEdgeShl(alTail(ops), bnm, pidx, v, defM, k)
		}
	}
}

// local
func xaAirR17spAllEdgesShl(blks []any, b int64, nb int64, bnm string, pidx int64, v string, defM any, k int64) int64 {
	if (b >= nb) {
		return k
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		k1 := func() any { if (tm == nil) { return k }; return xaAirR17spEdgeShl(xaAirTermArgs(tm), bnm, pidx, v, defM, k) }()
		if (k1 < 0) {
			return -1
		} else {
			return xaAirR17spAllEdgesShl(blks, alWrap((b + 1)), nb, bnm, pidx, v, defM, k1)
		}
	}
}

// local
func xaAirR17spParamShlK(blks []any, b int64, nb int64, v string, defM any) int64 {
	if (b >= nb) {
		return 0
	} else {
		blk := alVecRef(blks, b)
		pidx := xaAirR17spFindPidx(xaAirBlkParams(blk), v, 0)
		if (pidx < 0) {
			return xaAirR17spParamShlK(blks, alWrap((b + 1)), nb, v, defM)
		} else if (b == 0) {
			return 0
		} else {
			k := xaAirR17spAllEdgesShl(blks, 0, nb, alStr(xaAirBlkName(blk)), pidx, v, defM, 0)
			if (k > 0) {
				return k
			} else {
				return 0
			}
		}
	}
}

// Check if `idx` has a power-of-2 byte stride `4 << k` (`1 <= k <= 4`) proving `[xoff+4*idx, +4)` cannot overlap `[off, +4)`.
func xaAirR17spStrideDisjP(idx string, xoff int64, off int64, defM any, blks []any, nb int64) bool {
	k := xaAirR17spShlK(idx, defM, blks, nb)
	return ((k >= 1) &&
		(k <= 4) &&
		alTruthy(func() any {
			s := alWrap(alShl(4, k))
			r := (alWrap((xoff - off)) & alWrap((s - 1)))
			return ((r >= 4) && (r <= alWrap((s - 4))))
		}()))
}

// Check if `idx` is a counted inner-loop IV (`b > 0`, sole-edge guarded `gb`, `>= 1` `(i 0)` init edge, and every
// `(l.add pnm st)` backedge dominated by `gb`) proving `0 <= idx <= max_iv < lim` with zero wraparound!
// local
func xaAirR17spIvHiMap(blks []any, b int64, nb int64, bi any, predsM any, defM any, idom any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		ps := xaAirBlkParams(blk)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((b == 0) ||
			(ps == nil) ||
			(tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(tas) == 3)) ||
			(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))))) {
			return xaAirR17spIvHiMap(blks, alWrap((b + 1)), nb, bi, predsM, defM, idom, m)
		} else {
			p0 := alHead(ps)
			pnm := xaAirVParamName(p0)
			cins := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
			cas := func() any { if (cins == nil) { return nil }; return xaAirInstArgs(cins) }()
			tb := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			fb := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			isGe := alAnd(alEqual(cop, "l.ge"), func() any { return xaAirR17sfSoleEdgeP(b, fb, tb, predsM) })
			isLt := alAnd(alEqual(cop, "l.lt"), func() any { return xaAirR17sfSoleEdgeP(b, tb, fb, predsM) })
			gb := func() any {
				if alTruthy(isGe) {
					return fb
				} else if alTruthy(isLt) {
					return tb
				} else {
					return -1
				}
			}()
			m1 := func() any {
				if ((alTruthy(isGe) || alTruthy(isLt)) &&
					(xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, cas)), pnm) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
					(xaAirVOpArg1(nth(1, cas)) > 0) &&
					(xaAirVOpArg1(nth(1, cas)) <= 1048576)) {
					sr := xaAirR17spParamStep(blks, 0, nb, alStr(xaAirBlkName(blk)), pnm, gb, defM, idom, 0, nil)
					if ((alHead(sr) > 0) && alTruthy(alTail(sr))) {
						mx := alWrap((alHead(sr) * alDiv(alWrap((xaAirVOpArg1(nth(1, cas)) - 1)), alHead(sr))))
						return alPut(m, pnm, alCons(gb, mx))
					} else {
						return m
					}
				} else {
					return m
				}
			}()
			return xaAirR17spIvHiMap(blks, alWrap((b + 1)), nb, bi, predsM, defM, idom, m1)
		}
	}
}

// Verify every incoming edge to param 0 of `hnm` passes either `(i 0)` or `(l.add pnm (i st))` from a block `src`
// dominated by the `< lim` target `gb` (preventing unguarded increment wraparound!), returning `(cons st has-init0)`.
// local
func xaAirR17spEdgeStep(ops any, src int64, hnm string, pnm string, gb int64, defM any, idom any, nb int64, st int64, hi0 any) any {
	if (ops == nil) {
		return alCons(st, hi0)
	} else {
		a := alHead(ops)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			ea := xaAirVOpArg2(a)
			if (ea == nil) {
				return alCons(-1, nil)
			} else {
				v0 := alHead(ea)
				tg := xaAirVOpTag(v0)
				if (alEq(tg, alSym("imm-i")) && alEqual(xaAirVOpArg1(v0), 0)) {
					return xaAirR17spEdgeStep(alTail(ops), src, hnm, pnm, gb, defM, idom, nb, st, true)
				} else if (alEq(tg, alSym("var")) && alTruthy(xaAirR1DomP(gb, src, idom, nb))) {
					ins := alGet(defM, xaAirVOpArg1(v0))
					op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
					as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
					if (alEqual(op, "l.add") &&
						(xaListLen(as) == 2) &&
						alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, as)), pnm) &&
						alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
						(xaAirVOpArg1(nth(1, as)) > 0) &&
						(xaAirVOpArg1(nth(1, as)) <= 64) &&
						((st == 0) || (st == xaAirVOpArg1(nth(1, as))))) {
						return xaAirR17spEdgeStep(
							alTail(ops),
							src,
							hnm,
							pnm,
							gb,
							defM,
							idom,
							nb,
							xaAirVOpArg1(nth(1, as)),
							hi0,
						)
					} else {
						return alCons(-1, nil)
					}
				} else {
					return alCons(-1, nil)
				}
			}
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17spEdgeStep(alCons(nth(2, a), alTail(ops)), src, hnm, pnm, gb, defM, idom, nb, st, hi0)
		} else {
			return xaAirR17spEdgeStep(alTail(ops), src, hnm, pnm, gb, defM, idom, nb, st, hi0)
		}
	}
}

// local
func xaAirR17spParamStep(blks []any, b int64, nb int64, hnm string, pnm string, gb int64, defM any, idom any, st int64, hi0 any) any {
	if (b >= nb) {
		return alCons(st, hi0)
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		r1 := func() any { if (tm == nil) { return alCons(st, hi0) }; return xaAirR17spEdgeStep(xaAirTermArgs(tm), b, hnm, pnm, gb, defM, idom, nb, st, hi0) }()
		if (alHead(r1) < 0) {
			return r1
		} else {
			return xaAirR17spParamStep(blks, alWrap((b + 1)), nb, hnm, pnm, gb, defM, idom, alHead(r1), alTail(r1))
		}
	}
}

// Unwrap affine constant offset `idx = (l.add idx0 (i c))` (or `(l.add (i c) idx0)`, `0 <= c <= 65536`)
// into `(cons idx0 (+ xo (* 4 c)))` when `idx0` is non-negative or strided, so `(l.loadx i32 b (l.add p*8 56) 4 11)`
// exposes its exact effective byte offset `11 + 4*56 = 235`!
// local
func xaAirR17spUnwrapIdx(idx string, xo int64, defM any, depth int64) any {
	if (depth <= 0) {
		return alCons(idx, xo)
	} else {
		ins := alGet(defM, idx)
		op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		if (alEqual(op, "l.add") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 65536)) {
			return xaAirR17spUnwrapIdx(
				xaAirVOpArg1(nth(0, as)),
				alWrap((xo + alWrap((4 * xaAirVOpArg1(nth(1, as)))))),
				defM,
				alWrap((depth - 1)),
			)
		} else if (alEqual(op, "l.add") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, as)))) &&
			(xaAirVOpArg1(nth(0, as)) >= 0) &&
			(xaAirVOpArg1(nth(0, as)) <= 65536)) {
			return xaAirR17spUnwrapIdx(
				xaAirVOpArg1(nth(1, as)),
				alWrap((xo + alWrap((4 * xaAirVOpArg1(nth(0, as)))))),
				defM,
				alWrap((depth - 1)),
			)
		} else {
			return alCons(idx, xo)
		}
	}
}

// True when block `b` is eligible for hot region `F` of slot `(base, off)` with proven `base` length `blen`:
// EVERY memory op inside `F` must be BOTH provably non-trapping (strictly within `[11, 11+4*blen)` or header
// length `l.load i64 base 3`) AND provably disjoint from `[off, off+4)` (or exact `i32` access to `(base, off)`).
// local
func xaAirR17spBlkOkIv(iv []any, i int64, n int64, b int64, base string, blen int64, off int64, vt any, nnM any, addNnM any, hiM any, defM any, idom any, blks []any, nb int64, stCnt int64) int64 {
	if (i >= n) {
		return stCnt
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		endB := xaAirR17spEndB(blen)
		if (!(alTruthy(xaAirR17spRangeOkP(off, 4, endB)))) {
			return -1
		} else if alTruthy(xaAirR17spPureOpP(op)) {
			return xaAirR17spBlkOkIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				base,
				blen,
				off,
				vt,
				nnM,
				addNnM,
				hiM,
				defM,
				idom,
				blks,
				nb,
				stCnt,
			)
		} else if ((alEqual(op, "l.load") || alEqual(op, "l.store")) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) >= 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
			ty := alStr(xaAirVOpArg1(nth(0, as)))
			o2 := xaAirVOpArg1(nth(2, as))
			sz := xaAirR2mTySz(xaAirVOpArg1(nth(0, as)))
			ib := alOr(
				(alEqual(op, "l.load") && (o2 == 3) && (sz == 8)),
				func() any {
					return xaAirR17spRangeOkP(o2, sz, endB)
				},
			)
			if (!alTruthy(ib)) {
				return -1
			} else if (alEqual(ty, "i32") && (o2 == off)) {
				if alEqual(op, "l.load") {
					if ((xaAirInstFacts(ins) == nil) &&
						pairp(xaAirInstDsts(ins)) &&
						(alTail(xaAirInstDsts(ins)) == nil)) {
						return xaAirR17spBlkOkIv(
							iv,
							alWrap((i + 1)),
							n,
							b,
							base,
							blen,
							off,
							vt,
							nnM,
							addNnM,
							hiM,
							defM,
							idom,
							blks,
							nb,
							stCnt,
						)
					} else {
						return -1
					}
				} else if ((xaListLen(as) == 4) &&
					alEq(xaAirVOpTag(nth(3, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(3, as), vt)), "i32")) {
					return xaAirR17spBlkOkIv(
						iv,
						alWrap((i + 1)),
						n,
						b,
						base,
						blen,
						off,
						vt,
						nnM,
						addNnM,
						hiM,
						defM,
						idom,
						blks,
						nb,
						alWrap((stCnt + 1)),
					)
				} else {
					return -1
				}
			} else if alTruthy(func() any { if (o2 <= off) { return (alWrap((off - o2)) >= sz) }; return (alWrap((o2 - off)) >= 4) }()) {
				return xaAirR17spBlkOkIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					base,
					blen,
					off,
					vt,
					nnM,
					addNnM,
					hiM,
					defM,
					idom,
					blks,
					nb,
					stCnt,
				)
			} else {
				return -1
			}
		} else if ((alEqual(op, "l.loadx") || alEqual(op, "l.storex")) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) >= 5) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as)))) &&
			(xaAirVOpArg1(nth(4, as)) >= 11) &&
			(xaAirVOpArg1(nth(4, as)) <= 1048576)) {
			idx0 := xaAirVOpArg1(nth(2, as))
			xo0 := xaAirVOpArg1(nth(4, as))
			uw := xaAirR17spUnwrapIdx(idx0, xo0, defM, 2)
			idx := alHead(uw)
			xo := alTail(uw)
			ub := xaAirR17sfUbAt(idx, b, vt, nnM, defM, idom, nb, 5, 0, 0)
			spanA := func() any { if ((ub >= 0) && (ub <= 268435456)) { return alWrap((alWrap((4 * ub)) + 4)) }; return -1 }()
			okA := alAnd(
				(spanA > 0),
				func() any {
					return alAnd(
						xaAirR17spRangeOkP(xo, spanA, endB),
						func() any {
							return alOr(
								((xo >= off) && (alWrap((xo - off)) >= 4)),
								func() any {
									return alOr(
										((xo <= off) && (alWrap((off - xo)) >= spanA)),
										func() any {
											return xaAirR17spStrideDisjP(idx, xo, off, defM, blks, nb)
										},
									)
								},
							)
						},
					)
				},
			)
			okB := alAnd(
				(!alTruthy(okA)),
				func() any {
					return alAnd(
						xaAirR20AddNnInboundsP(idx0, xo0, b, endB, nnM, addNnM, idom, nb),
						func() any {
							return xaAirR17spStrideDisjP(idx0, xo0, off, defM, blks, nb)
						},
					)
				},
			)
			okC := alAnd(
				alHas(hiM, idx0),
				func() any {
					return func() any {
						hp := alGet(hiM, idx0)
						hlim := alTail(hp)
						spanC := func() any { if ((hlim >= 0) && (hlim <= 268435456)) { return alWrap((alWrap((4 * hlim)) + 4)) }; return -1 }()
						return alAnd(
							xaAirR1DomP(alHead(hp), b, idom, nb),
							func() any {
								return alAnd(
									(spanC > 0),
									func() any {
										return alAnd(
											xaAirR17spRangeOkP(xo0, spanC, endB),
											func() any {
												return (((xo0 <= off) && (alWrap((off - xo0)) >= spanC)) ||
													((xo0 >= off) && (alWrap((xo0 - off)) >= 4)))
											},
										)
									},
								)
							},
						)
					}()
				},
			)
			if (alTruthy(okA) || alTruthy(okB) || alTruthy(okC)) {
				return xaAirR17spBlkOkIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					base,
					blen,
					off,
					vt,
					nnM,
					addNnM,
					hiM,
					defM,
					idom,
					blks,
					nb,
					stCnt,
				)
			} else {
				return -1
			}
		} else {
			return -1
		}
	}
}

// local
func xaAirR17spBlkTermOkP(blk any) bool {
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	return ((!(tm == nil)) &&
		(xaAirTermAttrs(tm) == nil) &&
		(alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "ret")))
}

// local
func xaAirR17spGrowF(wl any, blks []any, bi any, base string, blen int64, off int64, vt any, nnM any, addNnM any, hiM any, defM any, idom any, nb int64, it any, fset any, stTot int64) any {
	if (wl == nil) {
		return alCons(fset, stTot)
	} else {
		b := alHead(wl)
		if alHas(fset, b) {
			return xaAirR17spGrowF(
				alTail(wl),
				blks,
				bi,
				base,
				blen,
				off,
				vt,
				nnM,
				addNnM,
				hiM,
				defM,
				idom,
				nb,
				it,
				fset,
				stTot,
			)
		} else {
			blk := alVecRef(blks, b)
			at := xaAirBlkAttrs(blk)
			iv := xaAirBlkInsts(blk)
			okH := alAnd(
				(!(alTruthy(xaAirVHasAttrP(at, "handler")))),
				func() any {
					return alAnd((!(alHas(it, alStr(xaAirBlkName(blk))))), func() any { return xaAirR17spBlkTermOkP(blk) })
				},
			)
			sc := func() any {
				if alTruthy(okH) {
					return xaAirR17spBlkOkIv(
						iv,
						0,
						alLen(iv),
						b,
						base,
						blen,
						off,
						vt,
						nnM,
						addNnM,
						hiM,
						defM,
						idom,
						blks,
						nb,
						0,
					)
				} else {
					return -1
				}
			}()
			if (sc < 0) {
				return xaAirR17spGrowF(
					alTail(wl),
					blks,
					bi,
					base,
					blen,
					off,
					vt,
					nnM,
					addNnM,
					hiM,
					defM,
					idom,
					nb,
					it,
					fset,
					stTot,
				)
			} else {
				tgs := xaAirR3dbTargs(xaAirTermArgs(xaAirBlkTerm(blk)), bi, nil)
				return xaAirR17spGrowF(
					xaRevPrepend(tgs, alTail(wl)),
					blks,
					bi,
					base,
					blen,
					off,
					vt,
					nnM,
					addNnM,
					hiM,
					defM,
					idom,
					nb,
					it,
					alPut(fset, b, true),
					alWrap((stTot + sc)),
				)
			}
		}
	}
}

// Unordered `map-fold` predecessor pruning (zero `map-keys` sort across up to 256 rounds!).
// local
func xaAirR17spPruneHFix(hbid int64, predsM any, fset any, rem int64) any {
	if (rem <= 0) {
		return map[any]any{}
	} else {
		nf := alMapFold(func(acc any, b any, _v any) any {
			if ((b == hbid) || alTruthy(xaAirR17hlAllIn(alGet(predsM, b), fset))) {
				return alPut(acc, b, true)
			} else {
				return acc
			}
		}, map[any]any{}, fset)
		if (alLen(nf) == alLen(fset)) {
			return fset
		} else {
			return xaAirR17spPruneHFix(hbid, predsM, nf, alWrap((rem - 1)))
		}
	}
}

// Verify `base` is loop-invariant on EVERY internal backedge to `hnm` inside `fset` when `bpidx >= 0`.
// local
func xaAirR17spBeBaseOps(ops any, hnm string, base string, bpidx int64) bool {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), hnm)) {
			ea := xaAirVOpArg2(a)
			if ((bpidx < xaListLen(ea)) && alEqual(nth(bpidx, ea), []any{alSym("var"), base})) {
				return xaAirR17spBeBaseOps(alTail(ops), hnm, base, bpidx)
			} else {
				panic("non-exhaustive")
			}
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17spBeBaseOps(alCons(nth(2, a), alTail(ops)), hnm, base, bpidx)
		} else {
			return xaAirR17spBeBaseOps(alTail(ops), hnm, base, bpidx)
		}
	}
}

// local
func xaAirR17spBaseInvP(ks any, blks []any, hnm string, base string, bpidx int64) bool {
	if ((ks == nil) || (bpidx < 0)) {
		return true
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, alHead(ks)))
		if ((tm == nil) || alTruthy(xaAirR17spBeBaseOps(xaAirTermArgs(tm), hnm, base, bpidx))) {
			return xaAirR17spBaseInvP(alTail(ks), blks, hnm, base, bpidx)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Count stores to `(base, off)` remaining inside pruned `fset` (excluding `ret` blocks) and verify a backedge to `hbid`!
// local
func xaAirR17spFsetStats(ks any, hbid int64, blks []any, bi any, base string, off int64, stC int64, hasBe any) any {
	if (ks == nil) {
		return alCons(stC, hasBe)
	} else {
		b := alHead(ks)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tgs := func() any { if (tm == nil) { return nil }; return xaAirR3dbTargs(xaAirTermArgs(tm), bi, nil) }()
		be1 := alOr(hasBe, func() any { return xaAirR17spMemI(tgs, hbid) })
		sc1 := func() any { if alEqual(top, "ret") { return stC }; return xaAirR17spCountSt(iv, 0, alLen(iv), base, off, stC) }()
		return xaAirR17spFsetStats(alTail(ks), hbid, blks, bi, base, off, sc1, be1)
	}
}

// local
func xaAirR17spMemI(xs any, v int64) bool {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == v) {
		return true
	} else {
		return xaAirR17spMemI(alTail(xs), v)
	}
}

// local
func xaAirR17spCountSt(iv []any, i int64, n int64, base string, off int64, c int64) int64 {
	if (i >= n) {
		return c
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		hit := (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), off))
		return xaAirR17spCountSt(
			iv,
			alWrap((i + 1)),
			n,
			base,
			off,
			func() any { if alTruthy(hit) { return alWrap((c + 1)) }; return c }(),
		)
	}
}

// Collect candidate `(base . off)` pairs from all `(l.store i32 base (i off) v)` in non-ret blocks for header `hbid`.
// local
func xaAirR17spCandsIv(fn any, blks []any, iv []any, i int64, n int64, hbid int64, vt any, defM any, idom any, nb int64, doneM any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
			bstr := xaAirVOpArg1(nth(1, as))
			off := xaAirVOpArg1(nth(2, as))
			k := alCat(bstr, alCat(":", alStr(off)))
			if ((!(alHas(doneM, k))) &&
				alTruthy(xaAirR17spInboundsAtP(fn, blks, bstr, off, hbid, vt, defM, idom, nb))) {
				return xaAirR17spCandsIv(
					fn,
					blks,
					iv,
					alWrap((i + 1)),
					n,
					hbid,
					vt,
					defM,
					idom,
					nb,
					doneM,
					alPut(m, k, alCons(bstr, off)),
				)
			} else {
				return xaAirR17spCandsIv(fn, blks, iv, alWrap((i + 1)), n, hbid, vt, defM, idom, nb, doneM, m)
			}
		} else {
			return xaAirR17spCandsIv(fn, blks, iv, alWrap((i + 1)), n, hbid, vt, defM, idom, nb, doneM, m)
		}
	}
}

// local
func xaAirR17spCands(fn any, blks []any, b int64, nb int64, hbid int64, vt any, defM any, idom any, doneM any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		isRet := ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "ret"))
		return xaAirR17spCands(
			fn,
			blks,
			alWrap((b + 1)),
			nb,
			hbid,
			vt,
			defM,
			idom,
			doneM,
			func() any {
				if alTruthy(isRet) {
					return m
				} else {
					return xaAirR17spCandsIv(
						fn,
						blks,
						xaAirBlkInsts(blk),
						0,
						alLen(xaAirBlkInsts(blk)),
						hbid,
						vt,
						defM,
						idom,
						nb,
						doneM,
						m,
					)
				}
			}(),
		)
	}
}

// local
func xaAirR17spFsetOkP(fset any, hbid int64, blks []any, bi any, hnm string, base string, bpidx int64, off int64) bool {
	if ((!(alHas(fset, hbid))) || (alLen(fset) > 2400)) {
		return nil
	} else {
		ks := mapKeys(fset)
		invOk := xaAirR17spBaseInvP(ks, blks, hnm, base, bpidx)
		st := func() any { if alTruthy(invOk) { return xaAirR17spFsetStats(ks, hbid, blks, bi, base, off, 0, nil) }; return alCons(0, nil) }()
		return (alTruthy(invOk) && alTruthy(alTail(st)) && (alHead(st) >= 1))
	}
}

// Pick first candidate `(base . off)` for loop header `hbid` whose pruned hot region `F` contains `hbid`,
// keeps `base` loop-invariant across every backedge, has a backedge to `hbid`, and `>= 1` non-ret store!
// local
func xaAirR17spPickH(fn any, ks any, cm any, hbid int64, blks []any, bi any, predsM any, vt any, nnM any, addNnM any, hiM any, defM any, idom any, nb int64, it any) any {
	if (ks == nil) {
		return nil
	} else {
		pr := alGet(cm, alHead(ks))
		base := alHead(pr)
		off := alTail(pr)
		blen := xaAirR17spVarLen(fn, blks, base, hbid, vt, defM, idom, nb)
		gr := func() any {
			if (blen > 0) {
				return xaAirR17spGrowF(
					[]any{hbid},
					blks,
					bi,
					base,
					blen,
					off,
					vt,
					nnM,
					addNnM,
					hiM,
					defM,
					idom,
					nb,
					it,
					map[any]any{},
					0,
				)
			} else {
				return alCons(map[any]any{}, 0)
			}
		}()
		f0 := alHead(gr)
		if ((!(alHas(f0, hbid))) || (alTail(gr) <= 0)) {
			return xaAirR17spPickH(
				fn,
				alTail(ks),
				cm,
				hbid,
				blks,
				bi,
				predsM,
				vt,
				nnM,
				addNnM,
				hiM,
				defM,
				idom,
				nb,
				it,
			)
		} else {
			f1 := xaAirR17spPruneHFix(hbid, predsM, f0, 256)
			hblk := alVecRef(blks, hbid)
			hnm := alStr(xaAirBlkName(hblk))
			bpidx := xaAirR17spFindPidx(xaAirBlkParams(hblk), base, 0)
			if alTruthy(xaAirR17spFsetOkP(f1, hbid, blks, bi, hnm, base, bpidx, off)) {
				return []any{hbid, base, off, f1, alHead(ks)}
			} else {
				return xaAirR17spPickH(
					fn,
					alTail(ks),
					cm,
					hbid,
					blks,
					bi,
					predsM,
					vt,
					nnM,
					addNnM,
					hiM,
					defM,
					idom,
					nb,
					it,
				)
			}
		}
	}
}

// Scan candidate loop headers (`hbid = 0` or any block with `"loop-header"` attr having `>= 1` predecessor).
// local
func xaAirR17spFindHdr(fn any, blks []any, h int64, nb int64, bi any, predsM any, vt any, nnM any, addNnM any, hiM any, defM any, idom any, it any, doneM any) any {
	if (h >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, h)
		isHdr := alAnd(
			pairp(alGet(predsM, h)),
			func() any {
				return alOr((h == 0), func() any { return xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header") })
			},
		)
		if (!alTruthy(isHdr)) {
			return xaAirR17spFindHdr(
				fn,
				blks,
				alWrap((h + 1)),
				nb,
				bi,
				predsM,
				vt,
				nnM,
				addNnM,
				hiM,
				defM,
				idom,
				it,
				doneM,
			)
		} else {
			cm := xaAirR17spCands(fn, blks, 0, nb, h, vt, defM, idom, doneM, map[any]any{})
			hit := func() any {
				if (alLen(cm) == 0) {
					return nil
				} else {
					return xaAirR17spPickH(
						fn,
						mapKeys(cm),
						cm,
						h,
						blks,
						bi,
						predsM,
						vt,
						nnM,
						addNnM,
						hiM,
						defM,
						idom,
						nb,
						it,
					)
				}
			}()
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR17spFindHdr(
					fn,
					blks,
					alWrap((h + 1)),
					nb,
					bi,
					predsM,
					vt,
					nnM,
					addNnM,
					hiM,
					defM,
					idom,
					it,
					doneM,
				)
			}
		}
	}
}

// Build fresh SSA param name for each block `b in F`.
// local
func xaAirR17spPnames(ks any, vt any, pnmM any, taken any) any {
	if (ks == nil) {
		return alCons(pnmM, taken)
	} else {
		b := alHead(ks)
		nm := xaAirOptLoopFreshBlk("_r17sp_", "", b, vt, taken)
		return xaAirR17spPnames(alTail(ks), vt, alPut(pnmM, b, nm), alPut(taken, nm, true))
	}
}

// Rewrite instructions of one block `b in F`: replace `(l.load i32 base off)` with `cur`, drop `(l.store i32 base off v)`
// updating `cur` to `v` (resolving transitively through `sub-m`).
// local
func xaAirR17spRwIv(iv []any, i int64, n int64, base string, off int64, cur any, subM any, acc any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), cur, subM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.load") &&
			(xaListLen(as) == 3) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), off) &&
			pairp(xaAirInstDsts(ins)) &&
			(alTail(xaAirInstDsts(ins)) == nil)) {
			dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
			return xaAirR17spRwIv(iv, alWrap((i + 1)), n, base, off, cur, alPut(subM, dnm, cur), acc)
		} else if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), off)) {
			nv := xaAirR17spRes(nth(3, as), subM, 16)
			return xaAirR17spRwIv(iv, alWrap((i + 1)), n, base, off, nv, subM, acc)
		} else {
			return xaAirR17spRwIv(iv, alWrap((i + 1)), n, base, off, cur, subM, alCons(ins, acc))
		}
	}
}

// local
func xaAirR17spRes(op any, subM any, fuel int64) any {
	if ((fuel <= 0) || (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return op
	} else {
		v := xaAirVOpArg1(op)
		if alHas(subM, v) {
			return xaAirR17spRes(alGet(subM, v), subM, alWrap((fuel - 1)))
		} else {
			return op
		}
	}
}

// Emit guarded writeback stub `(old = l.load i32 base off; br (l.ne cur old) wb_do orig)` so zero memory writes
// ever occur on 0-trip / frozen / read-only paths where memory already holds `cur` (and `cur != old` implies
// a store occurred in the loop, proving `base` writable; zero extra live register across the loop!).
// local
func xaAirR17spRwRef(ref any, b int64, bi any, fset any, base string, off int64, cur any, vt any, taken any, stubs any) any {
	tnm := alStr(xaAirVOpArg1(ref))
	targs := xaAirVOpArg2(ref)
	ti := alGet(bi, tnm)
	if ((!(ti == nil)) && alHas(fset, ti)) {
		return []any{[]any{alSym("blk-ref"), tnm, xaAppendFast(targs, []any{cur})}, taken, stubs}
	} else {
		cnm := xaAirOptLoopFreshBlk("_r17wc_", "", b, vt, taken)
		tk1 := alPut(taken, cnm, true)
		snm := xaAirOptLoopFreshBlk("_r17wb_", "", b, vt, tk1)
		tk2 := alPut(tk1, snm, true)
		onm := xaAirOptLoopFreshBlk("_r17wo_", "", b, vt, tk2)
		tk3 := alPut(tk2, onm, true)
		dnm := xaAirOptLoopFreshBlk("_r17wd_", "", b, vt, tk3)
		tk4 := alPut(tk3, dnm, true)
		ldOld := xaAirMkInst(
			[]any{[]any{onm, "i32"}},
			"l.load",
			[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), base}, []any{alSym("imm-i"), off}},
			nil,
			nil,
			nil,
		)
		cmpIns := xaAirMkInst(
			[]any{[]any{dnm, "b1"}},
			"l.ne",
			[]any{cur, []any{alSym("var"), onm}},
			nil,
			nil,
			nil,
		)
		stIns := xaAirMkInst(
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
		cblk := xaAirMkBlk(
			-1,
			cnm,
			nil,
			xaAirListToVec([]any{ldOld, cmpIns}),
			xaAirMkTerm(
				"br",
				[]any{[]any{alSym("var"), dnm}, []any{alSym("blk-ref"), snm, nil}, ref},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		sblk := xaAirMkBlk(
			-1,
			snm,
			nil,
			xaAirListToVec([]any{stIns}),
			xaAirMkTerm("jump", []any{ref}, nil, nil),
			[]any{"cold"},
		)
		return []any{[]any{alSym("blk-ref"), cnm, nil}, tk4, alCons(sblk, alCons(cblk, stubs))}
	}
}

// Rewrite one `blk-ref` inside an external (outside-`F`) block `b`: if target is `hnm`, split edge with reload stub!
// When `base-pidx >= 0` (`base` is param `base-pidx` of `hbid`), reload from `(nth base-pidx targs)` (valid in `b`!).
// local
func xaAirR17spRwExtRef(ref any, b int64, hnm string, base string, basePidx int64, off int64, vt any, taken any, stubs any) any {
	if (!(alEq(xaAirVOpTag(ref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(ref)), hnm))) {
		return []any{ref, taken, stubs}
	} else {
		targs := xaAirVOpArg2(ref)
		bop := func() any { if ((basePidx >= 0) && (basePidx < xaListLen(targs))) { return nth(basePidx, targs) }; return []any{alSym("var"), base} }()
		snm := xaAirOptLoopFreshBlk("_r17rl_", "", b, vt, taken)
		vnm := xaAirOptLoopFreshBlk("_r17rv_", "", b, vt, alPut(taken, snm, true))
		ldIns := xaAirMkInst(
			[]any{[]any{vnm, "i32"}},
			"l.load",
			[]any{[]any{alSym("imm-type"), "i32"}, bop, []any{alSym("imm-i"), off}},
			nil,
			nil,
			nil,
		)
		sblk := xaAirMkBlk(
			-1,
			snm,
			nil,
			xaAirListToVec([]any{ldIns}),
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), hnm, xaAppendFast(targs, []any{[]any{alSym("var"), vnm}})}},
				nil,
				nil,
			),
			func() any { if (b == 0) { return nil }; return []any{"cold"} }(),
		)
		return []any{
			[]any{alSym("blk-ref"), snm, nil},
			alPut(alPut(taken, snm, true), vnm, true),
			alCons(sblk, stubs),
		}
	}
}

// local
func xaAirR17spRwExtOps(ops any, b int64, hnm string, base string, basePidx int64, off int64, vt any, taken any, stubs any, acc any) any {
	if (ops == nil) {
		return []any{reverse(acc), taken, stubs}
	} else {
		a := alHead(ops)
		if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
			r := xaAirR17spRwExtRef(a, b, hnm, base, basePidx, off, vt, taken, stubs)
			return xaAirR17spRwExtOps(
				alTail(ops),
				b,
				hnm,
				base,
				basePidx,
				off,
				vt,
				nth(1, r),
				nth(2, r),
				alCons(nth(0, r), acc),
			)
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			r := xaAirR17spRwExtRef(nth(2, a), b, hnm, base, basePidx, off, vt, taken, stubs)
			return xaAirR17spRwExtOps(
				alTail(ops),
				b,
				hnm,
				base,
				basePidx,
				off,
				vt,
				nth(1, r),
				nth(2, r),
				alCons([]any{alSym("sw-arm"), nth(1, a), nth(0, r)}, acc),
			)
		} else {
			return xaAirR17spRwExtOps(alTail(ops), b, hnm, base, basePidx, off, vt, taken, stubs, alCons(a, acc))
		}
	}
}

// Rewrite all blocks `0..nb-1` for promoted slot `(base, off)` across hot region `fset`.
// Guarded exit writeback compares `cur` against current memory `(l.load i32 base off)` so zero stores occur on frozen/0-trip paths!
// local
func xaAirR17spRwBlks(blks []any, b int64, nb int64, bi any, fset any, hnm string, base string, basePidx int64, off int64, pnmM any, vt any, taken any, subM any, stubs any, acc any) any {
	if (b >= nb) {
		return []any{reverse(acc), subM, reverse(stubs), taken}
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (!(alHas(fset, b))) {
			if (tm == nil) {
				return xaAirR17spRwBlks(
					blks,
					alWrap((b + 1)),
					nb,
					bi,
					fset,
					hnm,
					base,
					basePidx,
					off,
					pnmM,
					vt,
					taken,
					subM,
					stubs,
					alCons(blk, acc),
				)
			} else {
				er := xaAirR17spRwExtOps(tas, b, hnm, base, basePidx, off, vt, taken, stubs, nil)
				ntm := xaAirMkTerm(top, nth(0, er), xaAirTermSrc(tm), xaAirTermAttrs(tm))
				nblk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv, ntm, xaAirBlkAttrs(blk))
				return xaAirR17spRwBlks(
					blks,
					alWrap((b + 1)),
					nb,
					bi,
					fset,
					hnm,
					base,
					basePidx,
					off,
					pnmM,
					vt,
					nth(1, er),
					subM,
					nth(2, er),
					alCons(nblk, acc),
				)
			}
		} else {
			pnm := alGet(pnmM, b)
			nps := xaAppendFast(xaAirBlkParams(blk), []any{[]any{pnm, "i32"}})
			ir := xaAirR17spRwIv(iv, 0, alLen(iv), base, off, []any{alSym("var"), pnm}, subM, nil)
			niv0 := nth(0, ir)
			cur := nth(1, ir)
			sm1 := nth(2, ir)
			if alEqual(top, "ret") {
				wbnm := xaAirOptLoopFreshBlk("_r17rw_", "", b, vt, taken)
				tk1 := alPut(taken, wbnm, true)
				rtnm := xaAirOptLoopFreshBlk("_r17rt_", "", b, vt, tk1)
				tk2 := alPut(tk1, rtnm, true)
				onm := xaAirOptLoopFreshBlk("_r17ro_", "", b, vt, tk2)
				tk3 := alPut(tk2, onm, true)
				dnm := xaAirOptLoopFreshBlk("_r17rd_", "", b, vt, tk3)
				tk4 := alPut(tk3, dnm, true)
				ldOld := xaAirMkInst(
					[]any{[]any{onm, "i32"}},
					"l.load",
					[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), base}, []any{alSym("imm-i"), off}},
					nil,
					nil,
					nil,
				)
				cmpIns := xaAirMkInst(
					[]any{[]any{dnm, "b1"}},
					"l.ne",
					[]any{cur, []any{alSym("var"), onm}},
					nil,
					nil,
					nil,
				)
				stIns := xaAirMkInst(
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
				niv := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(niv0, 0, alLen(niv0), nil)), []any{ldOld, cmpIns}))
				ntm := xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), dnm},
						[]any{alSym("blk-ref"), wbnm, nil},
						[]any{alSym("blk-ref"), rtnm, nil},
					},
					nil,
					nil,
				)
				nblk := xaAirMkBlk(b, xaAirBlkName(blk), nps, niv, ntm, xaAirBlkAttrs(blk))
				wbBlk := xaAirMkBlk(
					-1,
					wbnm,
					nil,
					xaAirListToVec([]any{stIns}),
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), rtnm, nil}}, nil, nil),
					nil,
				)
				rtBlk := xaAirMkBlk(-1, rtnm, nil, xaAirListToVec(nil), tm, nil)
				return xaAirR17spRwBlks(
					blks,
					alWrap((b + 1)),
					nb,
					bi,
					fset,
					hnm,
					base,
					basePidx,
					off,
					pnmM,
					vt,
					tk4,
					sm1,
					alCons(rtBlk, alCons(wbBlk, stubs)),
					alCons(nblk, acc),
				)
			} else if alEqual(top, "jump") {
				rr := xaAirR17spRwRef(nth(0, tas), b, bi, fset, base, off, cur, vt, taken, stubs)
				ntm := xaAirMkTerm("jump", []any{nth(0, rr)}, xaAirTermSrc(tm), xaAirTermAttrs(tm))
				nblk := xaAirMkBlk(b, xaAirBlkName(blk), nps, niv0, ntm, xaAirBlkAttrs(blk))
				return xaAirR17spRwBlks(
					blks,
					alWrap((b + 1)),
					nb,
					bi,
					fset,
					hnm,
					base,
					basePidx,
					off,
					pnmM,
					vt,
					nth(1, rr),
					sm1,
					nth(2, rr),
					alCons(nblk, acc),
				)
			} else {
				r1 := xaAirR17spRwRef(nth(1, tas), b, bi, fset, base, off, cur, vt, taken, stubs)
				r2 := xaAirR17spRwRef(nth(2, tas), b, bi, fset, base, off, cur, vt, nth(1, r1), nth(2, r1))
				ntm := xaAirMkTerm(
					"br",
					[]any{nth(0, tas), nth(0, r1), nth(0, r2)},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
				nblk := xaAirMkBlk(b, xaAirBlkName(blk), nps, niv0, ntm, xaAirBlkAttrs(blk))
				return xaAirR17spRwBlks(
					blks,
					alWrap((b + 1)),
					nb,
					bi,
					fset,
					hnm,
					base,
					basePidx,
					off,
					pnmM,
					vt,
					nth(1, r2),
					sm1,
					nth(2, r2),
					alCons(nblk, acc),
				)
			}
		}
	}
}

// local
func xaAirR17spParamVars(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaAirR17spParamVars(alTail(ps), alCons([]any{alSym("var"), xaAirVParamName(alHead(ps))}, acc))
	}
}

// Rewrite `len-of`/`len-lin` peer facts on renamed preheader params, keeping 2-element shape when facts are absent.
// local
func xaAirR17spPreFacts(ps any, sm any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		np := func() any { if ((xaListLen(p) >= 3) && pairp(nth(2, p))) { return []any{nth(0, p), nth(1, p), xaAirR16a4RenFacts(nth(2, p), sm, nil)} }; return p }()
		return xaAirR17spPreFacts(alTail(ps), sm, alCons(np, acc))
	}
}

// Pass 1 of entry preheader param renaming: allocate fresh names and build old -> new `sm` map.
// local
func xaAirR17spPreParamsGo(ps any, vt any, taken any, sm any, pacc any, aacc any) any {
	if (ps == nil) {
		return []any{xaAirR17spPreFacts(reverse(pacc), sm, nil), reverse(aacc), taken}
	} else {
		p := alHead(ps)
		old := xaAirVParamName(p)
		nm := xaAirOptLoopFreshBlk("_r17ep_", "", xaListLen(pacc), vt, taken)
		np := func() any { if (xaListLen(p) >= 3) { return []any{nm, nth(1, p), nth(2, p)} }; return []any{nm, nth(1, p)} }()
		return xaAirR17spPreParamsGo(
			alTail(ps),
			vt,
			alPut(taken, nm, true),
			alPut(sm, old, []any{alSym("var"), nm}),
			alCons(np, pacc),
			alCons([]any{alSym("var"), nm}, aacc),
		)
	}
}

// Freshly rename block 0 params and their `len-of`/`len-lin` facts for the new entry preheader `_r17pre_`.
// local
func xaAirR17spPreParams(ps any, vt any, taken any, pacc any, aacc any) any {
	return xaAirR17spPreParamsGo(ps, vt, taken, map[any]any{}, pacc, aacc)
}

// local
func xaAirR17spFindPreBase(origPs any, prePs any, base string) string {
	if (origPs == nil) {
		return base
	} else if alEqual(xaAirVParamName(alHead(origPs)), base) {
		return xaAirVParamName(alHead(prePs))
	} else {
		return xaAirR17spFindPreBase(alTail(origPs), alTail(prePs), base)
	}
}

// Single round of R17-1 generalized loop-header (`hbid == 0` OR interior `hbid > 0`) region scalar promotion.
// local
func xaAirR17spPromOne(fn any, doneM any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return alCons(fn, doneM)
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if (nb < 3) {
			return alCons(fn, doneM)
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return alCons(fn, doneM)
			} else {
				defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
				nn0 := xaAirR17sfScanNn(
					blks,
					0,
					nb,
					bi,
					predsM,
					defM,
					xaAirR17sfParamNn(xaAirFnParams(fn), map[any]any{}),
				)
				nnM := xaAirR17sfScanNnJoins(blks, 0, nb, bi, predsM, defM, idom, nn0)
				addNnM := xaAirR20AddNnMap(nnM, defM)
				hiM := xaAirR17spIvHiMap(blks, 0, nb, bi, predsM, defM, idom, map[any]any{})
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				hit := xaAirR17spFindHdr(fn, blks, 0, nb, bi, predsM, vt, nnM, addNnM, hiM, defM, idom, it, doneM)
				if (hit == nil) {
					return alCons(fn, doneM)
				} else {
					hbid := nth(0, hit)
					base := nth(1, hit)
					off := nth(2, hit)
					fset := nth(3, hit)
					dkey := nth(4, hit)
					hblk := alVecRef(blks, hbid)
					hnm := alStr(xaAirBlkName(hblk))
					bpidx := xaAirR17spFindPidx(xaAirBlkParams(hblk), base, 0)
					pnr := xaAirR17spPnames(mapKeys(fset), vt, map[any]any{}, bi)
					pnmM := alHead(pnr)
					tk0 := alTail(pnr)
					rr := xaAirR17spRwBlks(
						blks,
						0,
						nb,
						bi,
						fset,
						hnm,
						base,
						bpidx,
						off,
						pnmM,
						vt,
						tk0,
						map[any]any{},
						nil,
						nil,
					)
					sm0 := nth(1, rr)
					n0 := alLen(sm0)
					sm := func() any { if (n0 == 0) { return sm0 }; return xaAirR2mFlatten(mapKeys(sm0), sm0, alWrap((n0 + 2)), map[any]any{}) }()
					if ((sm == nil) || ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, sm)))))) {
						return alCons(fn, doneM)
					} else if (hbid > 0) {
						allBlks := xaAirListToVec(xaAppendFast(nth(0, rr), nth(2, rr)))
						b2 := func() any { if (alLen(sm) == 0) { return allBlks }; return xaAirOptApplySubstBlks(allBlks, 0, alLen(allBlks), sm, nil) }()
						return alCons(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2)), alPut(doneM, dkey, true))
					} else {
						tk1 := nth(3, rr)
						preNm := xaAirOptLoopFreshBlk("_r17pre_", "", 0, vt, tk1)
						vinit := xaAirOptLoopFreshBlk("_r17iv_", "", 0, vt, alPut(tk1, preNm, true))
						pp := xaAirR17spPreParams(
							xaAirFnParams(fn),
							vt,
							alPut(alPut(tk1, preNm, true), vinit, true),
							nil,
							nil,
						)
						prePs := nth(0, pp)
						preArgs := nth(1, pp)
						preBase := xaAirR17spFindPreBase(xaAirFnParams(fn), prePs, base)
						ldInit := xaAirMkInst(
							[]any{[]any{vinit, "i32"}},
							"l.load",
							[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), preBase}, []any{alSym("imm-i"), off}},
							nil,
							nil,
							nil,
						)
						preBlk := xaAirMkBlk(
							0,
							preNm,
							prePs,
							xaAirListToVec([]any{ldInit}),
							xaAirMkTerm(
								"jump",
								[]any{[]any{alSym("blk-ref"), hnm, xaAppendFast(preArgs, []any{[]any{alSym("var"), vinit}})}},
								nil,
								nil,
							),
							nil,
						)
						allBlks := xaAirListToVec(alCons(preBlk, xaAppendFast(nth(0, rr), nth(2, rr))))
						b2 := func() any { if (alLen(sm) == 0) { return allBlks }; return xaAirOptApplySubstBlks(allBlks, 0, alLen(allBlks), sm, nil) }()
						return alCons(xaAirOptLCfgDce(
							xaAirOptRebuildFn(
								xaAirMkFn(
									xaAirFnName(fn),
									prePs,
									xaAirFnRets(fn),
									xaAirFnEffects(fn),
									xaAirFnCaps(fn),
									b2,
									xaAirFnValtbl(fn),
									xaAirFnValord(fn),
									xaAirFnBlkidx(fn),
									xaAirFnAttrs(fn),
								),
								b2,
							),
						), alPut(doneM, dkey, true))
					}
				}
			}
		}
	}
}

// local
func xaAirR17spRounds(fn any, doneM any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		r := xaAirR17spPromOne(fn, doneM)
		if alEq(alHead(r), fn) {
			return fn
		} else {
			return xaAirR17spRounds(alHead(r), alTail(r), alWrap((rem - 1)))
		}
	}
}

func xaAirOptR17PromEntryLoopFn(fn any) any {
	return xaAirR17spRounds(fn, map[any]any{}, 6)
}

// Edge-specific `nn-m` enrichment along `p -> k` (sound for any `pc[k] >= 1` because callers intersect ALL preds!).
// local
func xaAirR18lpEdgeNn(p int64, k int64, blks []any, defM any, vt any, nnM any, l1 any) any {
	pblk := alVecRef(blks, p)
	tm := xaAirBlkTerm(pblk)
	knm := alStr(xaAirBlkName(alVecRef(blks, k)))
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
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

// Intersect two `nn-m` maps soundly via unordered `map-fold` over the smaller map (zero `map-keys` sort):
// pointer-eq / exact equality for `t`/pair values, `min` for numeric `ml:`/`d:` bounds!
// local
func xaAirR18lpInterMaps(m1 any, m2 any) any {
	sw := (alLen(m1) > alLen(m2))
	sm := func() any { if alTruthy(sw) { return m2 }; return m1 }()
	bg := func() any { if alTruthy(sw) { return m1 }; return m2 }()
	if (alLen(sm) == 0) {
		return map[any]any{}
	} else {
		return alMapFold(func(acc any, k any, v1 any) any {
			v2 := alGet(bg, k)
			if (v2 == nil) {
				return acc
			} else if (alEq(v1, v2) || alEqual(v1, v2)) {
				return alPut(acc, k, v1)
			} else if (alTruthy(xaAirS3FixnumP(v1)) && alTruthy(xaAirS3FixnumP(v2))) {
				return alPut(acc, k, func() any { if (v1 < v2) { return v1 }; return v2 }())
			} else {
				return acc
			}
		}, map[any]any{}, sm)
	}
}

// local
func xaAirR18lpMergePreds(ps any, b int64, blks []any, defM any, vt any, outM any, l1 any, cur any) any {
	if (ps == nil) {
		return cur
	} else {
		p := alHead(ps)
		po := alGet(outM, p)
		if (po == nil) {
			return nil
		} else {
			em := xaAirR18lpEdgeNn(p, b, blks, defM, vt, po, l1)
			return xaAirR18lpMergePreds(
				alTail(ps),
				b,
				blks,
				defM,
				vt,
				outM,
				l1,
				func() any { if (cur == nil) { return em }; return xaAirR18lpInterMaps(cur, em) }(),
			)
		}
	}
}

// Extended header-safety check: when `allow-fbip-p` is true (ONLY for `lpres-m` length-preservation), also permits
// fixed-length `rt_fbip_*_vec_set`, read-only `rt_w1d_vec_writable`, and `l.tc.load` -- strictly rejecting resizing ops!
// local
func xaAirR18lpInstsSafeP(iv []any, i int64, n int64, lpM any, vt any, nnM any, l1 any, m8 any, allowFbipP any) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call") || alEqual(op, "call.u")) {
			if ((xaListLen(as) >= 2) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alHas(lpM, alStr(xaAirVOpArg1(alHead(as))))) {
				return xaAirR18lpInstsSafeP(iv, alWrap((i + 1)), n, lpM, vt, nnM, l1, m8, allowFbipP)
			} else {
				panic("non-exhaustive")
			}
		} else if (alEqual(op, "call.rt") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alTruthy(func() any {
				sn := alStr(xaAirVOpArg1(alHead(as)))
				return alOr(
					xaBeX64NoreturnRtP(sn),
					func() any {
						return alAnd(
							allowFbipP,
							func() any {
								return alOr(xaAirR18alFbipSetRtP(sn), func() any { return alEqual(sn, "rt_w1d_vec_writable") })
							},
						)
					},
				)
			}())) {
			return xaAirR18lpInstsSafeP(iv, alWrap((i + 1)), n, lpM, vt, nnM, l1, m8, allowFbipP)
		} else if (alTruthy(allowFbipP) && alEqual(op, "l.tc.load")) {
			return xaAirR18lpInstsSafeP(iv, alWrap((i + 1)), n, lpM, vt, nnM, l1, m8, allowFbipP)
		} else if alTruthy(xaAirR3lpHdrSafeOpP(op, as, vt, nnM, l1, m8)) {
			return xaAirR18lpInstsSafeP(iv, alWrap((i + 1)), n, lpM, vt, nnM, l1, m8, allowFbipP)
		} else {
			return nil
		}
	}
}

// local
func xaAirR18lpRpoSafeP(rpo any, blks []any, nb int64, predsM any, idom any, pc any, defM any, lpM any, vt any, l1 any, m8 any, allowFbipP any, pvkM0 any, outM any) bool {
	if (rpo == nil) {
		return true
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		ps := alGet(predsM, b)
		nn0 := func() any {
			if (b == 0) {
				return pvkM0
			} else if pairp(ps) {
				mg := xaAirR18lpMergePreds(ps, b, blks, defM, vt, outM, l1, nil)
				if (!(mg == nil)) {
					return mg
				} else {
					id := func() any { if vecp(idom) { return alVecRef(idom, b) }; return alGet(idom, b) }()
					io := func() any { if ((!(id == nil)) && (id >= 0)) { return alGet(outM, id) }; return nil }()
					if (io == nil) {
						return pvkM0
					} else {
						return io
					}
				}
			} else {
				return pvkM0
			}
		}()
		nn1 := func() any {
			if (b > 0) {
				return xaAirR3lpNnAddPs(
					xaAirBlkParams(blk),
					0,
					blks,
					ps,
					alStr(xaAirBlkName(blk)),
					idom,
					pc,
					defM,
					vt,
					nn0,
					l1,
				)
			} else {
				return nn0
			}
		}()
		iv := xaAirBlkInsts(blk)
		if (!(alTruthy(xaAirR18lpInstsSafeP(iv, 0, alLen(iv), lpM, vt, nn1, l1, m8, allowFbipP)))) {
			return nil
		} else {
			return xaAirR18lpRpoSafeP(
				alTail(rpo),
				blks,
				nb,
				predsM,
				idom,
				pc,
				defM,
				lpM,
				vt,
				l1,
				m8,
				allowFbipP,
				pvkM0,
				alPut(outM, b, nn1),
			)
		}
	}
}

func xaAirR18lpHdrSafePEx(fn any, blks []any, nb int64, lpM any, allowFbipP any) bool {
	bi := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	pri := xaAirOptBlksPri(blks, bi)
	predsM := nth(0, pri)
	rpo := nth(1, pri)
	idom := nth(2, pri)
	if (!(xaListLen(rpo) == nb)) {
		return nil
	} else {
		pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
		defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
		m8M := xaAirR6R3lpCollectM8(blks, nb, defM, vt)
		pvkM0 := alPut(map[any]any{}, "x00pvk", xaAirR3lpPvkOf(vt, nil))
		return xaAirR18lpRpoSafeP(
			rpo,
			blks,
			nb,
			predsM,
			idom,
			pc,
			defM,
			lpM,
			vt,
			nil,
			m8M,
			allowFbipP,
			pvkM0,
			map[any]any{},
		)
	}
}

func xaAirR18lpHdrSafeP(fn any, blks []any, nb int64, lpM any) bool {
	return xaAirR18lpHdrSafePEx(fn, blks, nb, lpM, nil)
}

// Parallel Jacobi step for `xa-air-r18lp-collect` (monotone least fixed point; exact when `rem >= |fns|`).
// local
func xaAirR18lpCheckOne(t0 any) any {
	fn := nth(0, t0)
	ptwM := nth(1, t0)
	badM := nth(2, t0)
	lpM := nth(3, t0)
	nm := xaAirFnName(fn)
	at := xaAirFnAttrs(fn)
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	ps0 := func() any { if (nb >= 1) { return xaAirBlkParams(alVecRef(blks, 0)) }; return nil }()
	p0nm := func() any { if pairp(ps0) { return xaAirVParamName(alHead(ps0)) }; return nil }()
	visOk := alAnd(
		(!(alHas(badM, nm))),
		func() any {
			return alAnd(
				(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
				func() any {
					return alOr(
						alHas(ptwM, nm),
						func() any {
							return alOr(xaAirVHasAttrP(at, "mod-local"), func() any { return xaAirVHasAttrP(at, "closed-world") })
						},
					)
				},
			)
		},
	)
	ok0 := alAnd(
		visOk,
		func() any {
			return alAnd(
				(!(alHas(lpM, nm))),
				func() any {
					return alAnd(
						(xaListLen(xaAirFnRets(fn)) == 1),
						func() any {
							return alAnd((!(p0nm == nil)), func() any { return xaAirR18lpHdrSafeP(fn, blks, nb, lpM) })
						},
					)
				},
			)
		},
	)
	pm := func() any { if alTruthy(ok0) { return xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{}) }; return nil }()
	eqm := func() any { if alTruthy(ok0) { return xaAirR3lpEqFix(blks, nb, lpM, mapKeys(pm), pm, alPut(map[any]any{}, p0nm, true), 8) }; return nil }()
	p0Eds := func() any { if alTruthy(ok0) { return xaAirUivInEdges(blks, 0, nb, alStr(xaAirBlkName(alVecRef(blks, 0))), 0, nil) }; return nil }()
	b0Ok := alOr((p0Eds == nil), func() any { return xaAirR3lpEdsInEqmP(p0Eds, eqm) })
	if (alTruthy(ok0) && alTruthy(b0Ok) && alTruthy(xaAirR3lpBlksRet0P(blks, 0, nb, nm, lpM, eqm))) {
		return nm
	} else {
		return nil
	}
}

// local
func xaAirR18lpCollectMk(fns any, ptwM any, badM any, lpM any, acc any) any {
	if (fns == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR18lpCollectMk(
			alTail(fns),
			ptwM,
			badM,
			lpM,
			alCons([]any{alHead(fns), ptwM, badM, lpM}, acc),
		)
	}
}

// local
func xaAirR18lpCollectUnp(v []any, i int64, n int64, lpM any, chg any) any {
	if (i >= n) {
		return alCons(lpM, chg)
	} else {
		nm := alVecRef(v, i)
		return xaAirR18lpCollectUnp(
			v,
			alWrap((i + 1)),
			n,
			func() any { if (nm == nil) { return lpM }; return alPut(lpM, nm, true) }(),
			alOr(chg, func() any { return (!(nm == nil)) }),
		)
	}
}

// local
func xaAirR18lpCollectStep(fns any, ptwM any, badM any, lpM any, chg any) any {
	if ((chg == nil) && (xaListLen(fns) >= 8)) {
		rv := pmapVec(xaAirR18lpCheckOne, xaAirR18lpCollectMk(fns, ptwM, badM, lpM, nil))
		return xaAirR18lpCollectUnp(rv, 0, alLen(rv), lpM, nil)
	} else if (fns == nil) {
		return alCons(lpM, chg)
	} else {
		nm := xaAirR18lpCheckOne([]any{alHead(fns), ptwM, badM, lpM})
		return xaAirR18lpCollectStep(
			alTail(fns),
			ptwM,
			badM,
			func() any { if (nm == nil) { return lpM }; return alPut(lpM, nm, true) }(),
			alOr(chg, func() any { return (!(nm == nil)) }),
		)
	}
}

func xaAirR18lpCollect(fns any, ptwM any, badM any, lpM any, rem int64) any {
	if (rem <= 0) {
		return lpM
	} else {
		r := xaAirR18lpCollectStep(fns, ptwM, badM, lpM, nil)
		if alTruthy(alTail(r)) {
			return xaAirR18lpCollect(fns, ptwM, badM, alHead(r), alWrap((rem - 1)))
		} else {
			return alHead(r)
		}
	}
}

// local
func xaAirR18alEqm(fn any, blks []any, nb int64, lpM any) any {
	ps := xaAirFnParams(fn)
	if ((nb < 1) || (ps == nil) || (!(alTruthy(xaAirR18lpHdrSafeP(fn, blks, nb, lpM))))) {
		return map[any]any{}
	} else {
		p0nm := xaAirVParamName(alHead(ps))
		pm := xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{})
		return xaAirR3lpEqFix(blks, nb, lpM, mapKeys(pm), pm, alPut(map[any]any{}, p0nm, true), 8)
	}
}

// local
func xaAirR18alScanCall(caller string, eqm any, p0lv int64, hdrOk any, as any, vt any, accM any) any {
	if ((as == nil) || (!(alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")))) || (alTail(as) == nil)) {
		return accM
	} else {
		cnm := alStr(xaAirVOpArg1(alHead(as)))
		a0 := nth(1, as)
		if (alTruthy(hdrOk) &&
			alEqual(cnm, caller) &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			alHas(eqm, xaAirVOpArg1(a0))) {
			return accM
		} else {
			anm := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaAirVOpArg1(a0) }; return "" }()
			lv0 := func() any { if (alTruthy(hdrOk) && (alLen(anm) > 0)) { return xaAirR9alLenVal(xaAirVValFacts(anm, vt)) }; return -1 }()
			lv := func() any { if (lv0 >= 0) { return lv0 }; return func() any { if (alTruthy(hdrOk) && (p0lv >= 0) && alHas(eqm, anm)) { return p0lv }; return -1 }() }()
			return xaAirR9alMerge(accM, cnm, lv)
		}
	}
}

// local
func xaAirR18alScanIv(iv []any, i int64, n int64, caller string, eqm any, p0lv int64, hdrOk any, vt any, accM any) any {
	if (i >= n) {
		return accM
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		return xaAirR18alScanIv(
			iv,
			alWrap((i + 1)),
			n,
			caller,
			eqm,
			p0lv,
			hdrOk,
			vt,
			func() any { if (alEqual(op, "call") || alEqual(op, "call.u")) { return xaAirR18alScanCall(caller, eqm, p0lv, hdrOk, xaAirInstArgs(ins), vt, accM) }; return accM }(),
		)
	}
}

// local
func xaAirR18alScanBlks(blks []any, b int64, nb int64, caller string, eqm any, p0lv int64, hdrOk any, vt any, accM any) any {
	if (b >= nb) {
		return accM
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		m1 := xaAirR18alScanIv(iv, 0, alLen(iv), caller, eqm, p0lv, hdrOk, vt, accM)
		m2 := func() any { if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) { return xaAirR18alScanCall(caller, eqm, p0lv, hdrOk, xaAirTermArgs(tm), vt, m1) }; return m1 }()
		return xaAirR18alScanBlks(blks, alWrap((b + 1)), nb, caller, eqm, p0lv, hdrOk, vt, m2)
	}
}

// True when runtime helper `sn` is a fixed-length typed-vector element mutator (`rt_fbip_*_vec_set`):
// always returns a typed vector of the EXACT same runtime length and kind as its arg 0 (never resizes!).
// local
func xaAirR18alFbipSetRtP(sn string) bool {
	return (alEqual(sn, "rt_fbip_i32_vec_set") ||
		alEqual(sn, "rt_fbip_i64_vec_set") ||
		alEqual(sn, "rt_fbip_f64_vec_set") ||
		alEqual(sn, "rt_fbip_f32_vec_set") ||
		alEqual(sn, "rt_fbip_u8_vec_set"))
}

// Extend `eqm` (vars proven same runtime length as `p0nm`) through `lp-m` calls, `rt_fbip_*_vec_set` calls,
// `l.select`, and non-entry merge block params (used ONLY for `(len-is N)` call-argument propagation, never
// to relax header-safety `xa-air-r18lp-hdr-safe-p`!).
// local
func xaAirR18alLeqIv(iv []any, i int64, n int64, lpresM any, eqm any, chg any) any {
	if (i >= n) {
		return alCons(eqm, chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		hit := alAnd(
			(!(dnm == nil)),
			func() any {
				return alAnd(
					(!(alHas(eqm, dnm))),
					func() any {
						return func() any {
							if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
								(xaListLen(as) >= 2) &&
								alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
								alHas(lpresM, alStr(xaAirVOpArg1(alHead(as)))) &&
								alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
								alHas(eqm, xaAirVOpArg1(nth(1, as)))) {
								return true
							} else if (alEqual(op, "call.rt") &&
								(xaListLen(as) >= 2) &&
								alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
								alTruthy(xaAirR18alFbipSetRtP(alStr(xaAirVOpArg1(alHead(as))))) &&
								alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
								alHas(eqm, xaAirVOpArg1(nth(1, as)))) {
								return true
							} else if (alEqual(op, "l.select") &&
								(xaListLen(as) == 3) &&
								alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
								alHas(eqm, xaAirVOpArg1(nth(1, as))) &&
								alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
								alHas(eqm, xaAirVOpArg1(nth(2, as)))) {
								return true
							} else {
								return nil
							}
						}()
					},
				)
			},
		)
		return xaAirR18alLeqIv(
			iv,
			alWrap((i + 1)),
			n,
			lpresM,
			func() any { if alTruthy(hit) { return alPut(eqm, dnm, true) }; return eqm }(),
			alOr(chg, func() any { return hit }),
		)
	}
}

// local
func xaAirR18alLeqBlks(blks []any, b int64, nb int64, lpresM any, eqm any, chg any) any {
	if (b >= nb) {
		return alCons(eqm, chg)
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR18alLeqIv(iv, 0, alLen(iv), lpresM, eqm, chg)
		return xaAirR18alLeqBlks(blks, alWrap((b + 1)), nb, lpresM, alHead(r), alTail(r))
	}
}

// local
func xaAirR18alPnames(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR18alPnames(alTail(ps), alPut(m, xaAirVParamName(alHead(ps)), true))
	}
}

// Propagate `eqm` ONLY across NON-ENTRY merge block params (`(not (has b0-ps k))`): entry-block params receive
// external caller arguments not represented in `pm` and must NEVER be equated to `p0nm` via backedges alone!
// local
func xaAirR18alLeqPhis(pks any, pm any, b0Ps any, eqm any, chg any) any {
	if (pks == nil) {
		return alCons(eqm, chg)
	} else {
		k := alHead(pks)
		eds := alGet(pm, k)
		ok := alAnd(
			(!(alHas(b0Ps, k))),
			func() any {
				return alAnd(
					(!(alHas(eqm, k))),
					func() any {
						return alAnd(pairp(eds), func() any { return xaAirR18alEdsOkP(eds, k, eqm) })
					},
				)
			},
		)
		return xaAirR18alLeqPhis(
			alTail(pks),
			pm,
			b0Ps,
			func() any { if alTruthy(ok) { return alPut(eqm, k, true) }; return eqm }(),
			alOr(chg, func() any { return ok }),
		)
	}
}

// local
func xaAirR18alEdsOkP(eds any, self string, eqm any) bool {
	if (eds == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(eds)), alSym("var")) &&
		alTruthy(func() any {
			vn := xaAirVOpArg1(alHead(eds))
			return (alEqual(vn, self) || alHas(eqm, vn))
		}())) {
		return xaAirR18alEdsOkP(alTail(eds), self, eqm)
	} else {
		return nil
	}
}

// local
func xaAirR18alLeqFix(blks []any, nb int64, lpresM any, pks any, pm any, b0Ps any, eqm any, rem int64) any {
	if (rem <= 0) {
		return eqm
	} else {
		r1 := xaAirR18alLeqBlks(blks, 0, nb, lpresM, eqm, nil)
		r2 := xaAirR18alLeqPhis(pks, pm, b0Ps, alHead(r1), alTail(r1))
		if alTruthy(alTail(r2)) {
			return xaAirR18alLeqFix(blks, nb, lpresM, pks, pm, b0Ps, alHead(r2), alWrap((rem - 1)))
		} else {
			return alHead(r2)
		}
	}
}

// Parallel Jacobi step for `xa-air-r18al-lpres-collect` (monotone least fixed point; exact when `rem >= |fns|`).
// local
func xaAirR18alLpresOne(t0 any) any {
	fn := nth(0, t0)
	ptwM := nth(1, t0)
	badM := nth(2, t0)
	lpresM := nth(3, t0)
	nm := alStr(xaAirFnName(fn))
	at := xaAirFnAttrs(fn)
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	ps0 := func() any { if (nb >= 1) { return xaAirBlkParams(alVecRef(blks, 0)) }; return nil }()
	p0nm := func() any { if pairp(ps0) { return xaAirVParamName(alHead(ps0)) }; return nil }()
	visOk := alAnd(
		(!(alHas(badM, nm))),
		func() any {
			return alAnd(
				(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
				func() any {
					return alOr(
						alHas(ptwM, nm),
						func() any {
							return alOr(xaAirVHasAttrP(at, "mod-local"), func() any { return xaAirVHasAttrP(at, "closed-world") })
						},
					)
				},
			)
		},
	)
	ok0 := alAnd(
		visOk,
		func() any {
			return alAnd(
				(!(alHas(lpresM, nm))),
				func() any {
					return alAnd(
						(xaListLen(xaAirFnRets(fn)) == 1),
						func() any {
							return alAnd((!(p0nm == nil)), func() any { return xaAirR18lpHdrSafePEx(fn, blks, nb, lpresM, true) })
						},
					)
				},
			)
		},
	)
	pm := func() any { if alTruthy(ok0) { return xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{}) }; return nil }()
	eqm := func() any {
		if alTruthy(ok0) {
			return xaAirR18alLeqFix(
				blks,
				nb,
				lpresM,
				mapKeys(pm),
				pm,
				xaAirR18alPnames(ps0, map[any]any{}),
				alPut(map[any]any{}, p0nm, true),
				8,
			)
		} else {
			return nil
		}
	}()
	p0Eds := func() any { if alTruthy(ok0) { return xaAirUivInEdges(blks, 0, nb, alStr(xaAirBlkName(alVecRef(blks, 0))), 0, nil) }; return nil }()
	b0Ok := alOr((p0Eds == nil), func() any { return xaAirR3lpEdsInEqmP(p0Eds, eqm) })
	if (alTruthy(ok0) && alTruthy(b0Ok) && alTruthy(xaAirR3lpBlksRet0P(blks, 0, nb, nm, lpresM, eqm))) {
		return nm
	} else {
		return nil
	}
}

// local
func xaAirR18alLpresStep(fns any, ptwM any, badM any, lpresM any, chg any) any {
	if ((chg == nil) && (xaListLen(fns) >= 8)) {
		rv := pmapVec(xaAirR18alLpresOne, xaAirR18lpCollectMk(fns, ptwM, badM, lpresM, nil))
		return xaAirR18lpCollectUnp(rv, 0, alLen(rv), lpresM, nil)
	} else if (fns == nil) {
		return alCons(lpresM, chg)
	} else {
		nm := xaAirR18alLpresOne([]any{alHead(fns), ptwM, badM, lpresM})
		return xaAirR18alLpresStep(
			alTail(fns),
			ptwM,
			badM,
			func() any { if (nm == nil) { return lpresM }; return alPut(lpresM, nm, true) }(),
			alOr(chg, func() any { return (!(nm == nil)) }),
		)
	}
}

// local
func xaAirR18alLpresCollect(fns any, ptwM any, badM any, lpresM any, rem int64) any {
	if (rem <= 0) {
		return lpresM
	} else {
		r := xaAirR18alLpresStep(fns, ptwM, badM, lpresM, nil)
		if alTruthy(alTail(r)) {
			return xaAirR18alLpresCollect(fns, ptwM, badM, alHead(r), alWrap((rem - 1)))
		} else {
			return alHead(r)
		}
	}
}

// local
func xaAirR18alScanFns(fns any, lpresM any, deadM any, accM any) any {
	if (fns == nil) {
		return accM
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		if alHas(deadM, nm) {
			return xaAirR18alScanFns(alTail(fns), lpresM, deadM, accM)
		} else {
			ps := xaAirFnParams(fn)
			blks := xaAirFnBlocks(fn)
			nb := alLen(blks)
			p0lv := func() any { if pairp(ps) { return xaAirR9alLenVal(xaAirVParamFacts(alHead(ps))) }; return -1 }()
			hdrOk := alAnd(
				pairp(ps),
				func() any {
					return alAnd((nb >= 1), func() any { return xaAirR18lpHdrSafePEx(fn, blks, nb, lpresM, true) })
				},
			)
			eqm := func() any {
				if alTruthy(hdrOk) {
					p0nm := xaAirVParamName(alHead(ps))
					b0Ps := xaAirR18alPnames(xaAirBlkParams(alVecRef(blks, 0)), map[any]any{})
					pm := xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{})
					return xaAirR18alLeqFix(blks, nb, lpresM, mapKeys(pm), pm, b0Ps, alPut(map[any]any{}, p0nm, true), 8)
				} else {
					return map[any]any{}
				}
			}()
			return xaAirR18alScanFns(
				alTail(fns),
				lpresM,
				deadM,
				xaAirR18alScanBlks(
					blks,
					0,
					nb,
					nm,
					eqm,
					func() any { if alTruthy(hdrOk) { return p0lv }; return -1 }(),
					hdrOk,
					xaAirFnValtbl(fn),
					accM,
				),
			)
		}
	}
}

// Collect SSA variable names referenced as operand 0 of `h.refine` in `iv` (cannot be deleted via imm substitution).
// local
func xaAirR18HrefIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		m1 := func() any {
			if (alEqual(alStr(xaAirInstOp(ins)), "h.refine") &&
				pairp(as) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				return alPut(m, xaAirVOpArg1(alHead(as)), true)
			} else {
				return m
			}
		}()
		return xaAirR18HrefIv(iv, alWrap((i + 1)), n, m1)
	}
}

// Collect SSA variable names referenced as operand 0 of `h.refine` across `blks`.
// local
func xaAirR18HrefBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR18HrefBlks(blks, alWrap((b + 1)), nb, xaAirR18HrefIv(iv, 0, alLen(iv), m))
	}
}

// Fold `(l.load (type i64) v (i 3))` -> `(i lv)` across all `v` in `eqm` (safe under `xa-air-r18lp-hdr-safe-p`).
// local
func xaAirR18alFoldIv(iv []any, i int64, n int64, eqm any, hrefM any, lv int64, subM any, acc any, chg any) any {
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
		ds := xaAirInstDsts(ins)
		if (alEqual(op, "l.load") &&
			(xaListLen(as) == 3) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(!(alHas(hrefM, xaAirVDstName(alHead(ds))))) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(eqm, xaAirVOpArg1(nth(1, as))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 3)) {
			return xaAirR18alFoldIv(
				iv,
				alWrap((i + 1)),
				n,
				eqm,
				hrefM,
				lv,
				alPut(subM, xaAirVDstName(alHead(ds)), []any{alSym("imm-i"), lv}),
				acc,
				true,
			)
		} else {
			return xaAirR18alFoldIv(iv, alWrap((i + 1)), n, eqm, hrefM, lv, subM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR18alFoldBlks(blks []any, b int64, nb int64, eqm any, hrefM any, lv int64, subM any, acc any, chg any) any {
	if (b >= nb) {
		if (!alTruthy(chg)) {
			return blks
		} else {
			bv := xaAirListToVec(reverse(acc))
			return xaAirOptApplySubstBlks(bv, 0, nb, subM, nil)
		}
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR18alFoldIv(iv, 0, alLen(iv), eqm, hrefM, lv, subM, nil, nil)
		nbk := func() any {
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
		return xaAirR18alFoldBlks(
			blks,
			alWrap((b + 1)),
			nb,
			eqm,
			hrefM,
			lv,
			nth(1, r),
			alCons(nbk, acc),
			alOr(chg, func() any { return nth(2, r) }),
		)
	}
}

// local
func xaAirR18alApplyFn(fn any, lv int64, lpM any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	ps := xaAirFnParams(fn)
	if ((nb < 1) || (ps == nil)) {
		return fn
	} else {
		p0 := alHead(ps)
		p0fs := xaAirVParamFacts(p0)
		b0 := alVecRef(blks, 0)
		b0ps := xaAirBlkParams(b0)
		if ((b0ps == nil) || (!(alEqual(xaAirVParamName(alHead(b0ps)), xaAirVParamName(p0))))) {
			return fn
		} else {
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			b0nm := alStr(xaAirBlkName(b0))
			p0nm := xaAirVParamName(p0)
			p0Eds := xaAirUivInEdges(blks, 0, nb, b0nm, 0, nil)
			hasBe := pairp(p0Eds)
			eqm := xaAirR18alEqm(fn, blks, nb, lpM)
			beOk := alOr(
				(!alTruthy(hasBe)),
				func() any {
					return alOr(
						xaAirR5uaParamAliasOf(blks, 0, nb, b0nm, 0, p0nm, p0nm),
						func() any {
							return alAnd((alLen(eqm) > 0), func() any { return xaAirR3lpEdsInEqmP(p0Eds, eqm) })
						},
					)
				},
			)
			if (alHas(it, b0nm) || (!alTruthy(beOk))) {
				return fn
			} else {
				lf := []any{"len-is", lv}
				np0 := []any{p0nm, xaAirVParamType(p0), alCons(lf, p0fs)}
				nps := alCons(np0, alTail(ps))
				nb0p0 := []any{p0nm, xaAirVParamType(alHead(b0ps)), alCons(lf, xaAirVParamFacts(alHead(b0ps)))}
				nb0 := xaAirMkBlk(
					0,
					b0nm,
					alCons(nb0p0, alTail(b0ps)),
					xaAirBlkInsts(b0),
					xaAirBlkTerm(b0),
					xaAirBlkAttrs(b0),
				)
				nblks0 := xaAirR2ApplyEdits(blks, 0, nb, alPut(map[any]any{}, 0, nb0), nil)
				nblks := func() any {
					if (alLen(eqm) > 0) {
						return xaAirR18alFoldBlks(
							nblks0,
							0,
							nb,
							eqm,
							xaAirR18HrefBlks(nblks0, 0, nb, map[any]any{}),
							lv,
							map[any]any{},
							nil,
							nil,
						)
					} else {
						return nblks0
					}
				}()
				nf0 := xaAirMkFn(
					xaAirFnName(fn),
					nps,
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					nblks,
					map[any]any{},
					nil,
					map[any]any{},
					xaAirFnAttrs(fn),
				)
				nf1 := xaAirOptRebuildFn(nf0, nblks)
				if alTruthy(xaAirPtwColdWrapP(nf1)) {
					return nf1
				} else {
					return xaAirOptR17PostModFn(xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptLFnCore(xaAirOptR6VecLenOptFnEx(nf1, lpM)))))
				}
			}
		}
	}
}

// local
func xaAirR18alMapFns(fns any, pwfM any, lpM any, escM any, lenM any, acc any, chg any) any {
	if (fns == nil) {
		return alCons(func() any { if alTruthy(chg) { return reverse(acc) }; return fns }(), chg)
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		lv := alGet(lenM, nm)
		ps := xaAirFnParams(fn)
		ok := alAnd(
			(!(lv == nil)),
			func() any {
				return alAnd(
					(lv >= 0),
					func() any {
						return alAnd(
							(!(alHas(escM, nm))),
							func() any {
								return alAnd(
									(!(alEqual(nm, "main"))),
									func() any {
										return alAnd(
											xaAirOptLoopEnabledP(fn),
											func() any {
												return alAnd(
													xaAirR9alVisOkP(xaAirFnAttrs(fn), pwfM, nm),
													func() any {
														return alAnd(
															pairp(ps),
															func() any {
																return alAnd(
																	alEqual(alStr(xaAirVParamType(alHead(ps))), "val"),
																	func() any {
																		return func() any {
																			pfs := xaAirVParamFacts(alHead(ps))
																			return ((xaAirR9alLenVal(pfs) < 0) && (!(xaAirR6mKindFact(pfs) == nil)))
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
		nfn := func() any { if alTruthy(ok) { return xaAirR18alApplyFn(fn, lv, lpM) }; return fn }()
		return xaAirR18alMapFns(
			alTail(fns),
			pwfM,
			lpM,
			escM,
			lenM,
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// local
func xaAirR18alRounds(fns any, pwfM any, lpM any, lpresM any, escM any, deadM any, rem int64) any {
	if (rem <= 0) {
		return fns
	} else {
		lenM := xaAirR18alScanFns(fns, lpresM, deadM, map[any]any{})
		if (alLen(lenM) == 0) {
			return fns
		} else {
			r := xaAirR18alMapFns(fns, pwfM, lpM, escM, lenM, nil, nil)
			if (!alTruthy(alTail(r))) {
				return fns
			} else {
				return xaAirR18alRounds(alHead(r), pwfM, lpM, lpresM, escM, deadM, alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR18PropArgLenFnsData(fns any, ptwM any, lpM any, deadM any, modData any) any {
	dref := func() any { if (modData == nil) { return map[any]any{} }; return xaAirIpa2ScanData(modData, map[any]any{}) }()
	escM := xaAirR9alEscFns(fns, dref)
	badM := alTail(xaAirR3lpScanCFns(fns, map[any]any{}, dref))
	lpresM := xaAirR18alLpresCollect(fns, ptwM, badM, lpM, xaListLen(fns))
	dead2 := xaAirR9alDeadPriv(fns, ptwM, xaAirR7mRefFns(fns, dref), deadM)
	return xaAirR18alRounds(fns, ptwM, lpM, lpresM, escM, dead2, 6)
}

// Post-R10 interprocedural `(len-is N)` pass: re-runs `xa-air-r18lp-collect` + `xa-air-opt-r18-prop-arg-len-fns-data`
// after `r10-thread-hot-ult` & `r13-scale-guard` simplify bounds guards, unlocking `(len-is N)` across mutually calling
// header-safe `__pwf` functions and their PTW wrappers!
func xaAirOptR18PostR10LenData(fns any, modData any) any {
	dref := func() any { if (modData == nil) { return map[any]any{} }; return xaAirIpa2ScanData(modData, map[any]any{}) }()
	ptwM := xaAirR3PtwTwinsMap(fns)
	bad0 := alTail(xaAirR3lpScanCFns(fns, map[any]any{}, dref))
	lpM := xaAirR18lpCollect(fns, ptwM, bad0, map[any]any{}, xaListLen(fns))
	deadM := xaAirR7mDeadPtwMapData(fns, ptwM, modData)
	return xaAirOptR18PropArgLenFnsData(fns, ptwM, lpM, deadM, modData)
}

// local
func xaAirR18rfOpRng(op any, rm any) any {
	if alEq(xaAirVOpTag(op), alSym("imm-i")) {
		k := xaAirVOpArg1(op)
		if alTruthy(xaAirS3FixnumP(k)) {
			return alCons(k, k)
		} else {
			return nil
		}
	} else if alEq(xaAirVOpTag(op), alSym("var")) {
		return alGet(rm, xaAirVOpArg1(op))
	} else {
		return nil
	}
}

// local
func xaAirR18rfRangeFact(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		(xaListLen(alHead(fs)) == 3) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		alTruthy(xaAirS3FixnumP(nth(2, alHead(fs)))) &&
		(nth(1, alHead(fs)) <= nth(2, alHead(fs)))) {
		return alCons(nth(1, alHead(fs)), nth(2, alHead(fs)))
	} else {
		return xaAirR18rfRangeFact(alTail(fs))
	}
}

// local
func xaAirR18rfSeedParams(ps any, rm any) any {
	if (ps == nil) {
		return rm
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		r := func() any { if alEqual(pty, "i64") { return xaAirR18rfRangeFact(xaAirVParamFacts(p)) }; return nil }()
		return xaAirR18rfSeedParams(
			alTail(ps),
			func() any { if pairp(r) { return alPut(rm, pnm, r) }; return rm }(),
		)
	}
}

// Recognize exact non-negative Granlund-Montgomery signed remainder `x - q * d` (`2 <= d <= 65536`, non-pow2):
// verifies `(M, s) == (xa-air-opt-sdiv-magic d)` and `0 <= lo(x) <= hi(x) <= 2^50` -> exact range `[0, d - 1]`.
// local
func xaAirR18rfSremD(xnm string, qdnm string, defM any, rm any) int64 {
	xr := alGet(rm, xnm)
	qdi := alGet(defM, qdnm)
	if ((xr == nil) ||
		(alHead(xr) < 0) ||
		(alTail(xr) > 1125899906842624) ||
		(qdi == nil) ||
		(!(alEqual(alStr(xaAirInstOp(qdi)), "l.mul")))) {
		return -1
	} else {
		qas := xaAirInstArgs(qdi)
		if (!((xaListLen(qas) == 2) &&
			alEq(xaAirVOpTag(nth(0, qas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, qas)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, qas)))))) {
			return -1
		} else {
			d := xaAirVOpArg1(nth(1, qas))
			qnm := xaAirVOpArg1(nth(0, qas))
			if ((d < 2) || (d > 65536) || (xaAirOptU64Pow2Exp(d) >= 1)) {
				return -1
			} else {
				mg := xaAirOptSdivMagic(d)
				s := alHead(mg)
				ms := xaAirOptI64Wrap(alTail(mg))
				qi := alGet(defM, qnm)
				v1nm := func() any {
					if (s == 0) {
						return qnm
					} else if ((!(qi == nil)) &&
						alEqual(alStr(xaAirInstOp(qi)), "l.sar") &&
						(xaListLen(xaAirInstArgs(qi)) == 2) &&
						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(qi))), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(qi))), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(qi))), s)) {
						return xaAirVOpArg1(nth(0, xaAirInstArgs(qi)))
					} else {
						return nil
					}
				}()
				v1i := func() any { if (v1nm == nil) { return nil }; return alGet(defM, v1nm) }()
				v0nm := func() any {
					if (v1nm == nil) {
						return nil
					} else if (ms >= 0) {
						return v1nm
					} else if ((!(v1i == nil)) &&
						alEqual(alStr(xaAirInstOp(v1i)), "l.add") &&
						(xaListLen(xaAirInstArgs(v1i)) == 2) &&
						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(v1i))), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(v1i))), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(v1i))), xnm)) {
						return xaAirVOpArg1(nth(0, xaAirInstArgs(v1i)))
					} else {
						return nil
					}
				}()
				v0i := func() any { if (v0nm == nil) { return nil }; return alGet(defM, v0nm) }()
				if ((!(v0i == nil)) &&
					alEqual(alStr(xaAirInstOp(v0i)), "l.mulh") &&
					(xaListLen(xaAirInstArgs(v0i)) == 2) &&
					alEq(xaAirVOpTag(nth(0, xaAirInstArgs(v0i))), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(v0i))), xnm) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(v0i))), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(v0i))), ms)) {
					return d
				} else {
					return -1
				}
			}
		}
	}
}

// local
func xaAirR18rfInstRng(op string, as any, vt any, defM any, rm any) any {
	if (alEqual(op, "l.and") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
		(xaAirVOpArg1(nth(1, as)) >= 0)) {
		return alCons(0, xaAirVOpArg1(nth(1, as)))
	} else if (alEqual(op, "l.sar") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		r0 := xaAirR18rfOpRng(nth(0, as), rm)
		s := xaAirVOpArg1(nth(1, as))
		if (pairp(r0) && (s >= 0) && (s <= 63)) {
			return alCons(alShr(alHead(r0), s), alShr(alTail(r0), s))
		} else {
			return nil
		}
	} else if (alEqual(op, "l.shl") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		r0 := xaAirR18rfOpRng(nth(0, as), rm)
		s := xaAirVOpArg1(nth(1, as))
		if (pairp(r0) &&
			(s >= 0) &&
			(s <= 3) &&
			(alHead(r0) >= -144115188075855872) &&
			(alTail(r0) <= 144115188075855871)) {
			return alCons(alWrap(alShl(alHead(r0), s)), alWrap(alShl(alTail(r0), s)))
		} else {
			return nil
		}
	} else if (alEqual(op, "l.add") && (xaListLen(as) == 2)) {
		r0 := xaAirR18rfOpRng(nth(0, as), rm)
		r1 := xaAirR18rfOpRng(nth(1, as), rm)
		if (pairp(r0) &&
			pairp(r1) &&
			(alHead(r0) >= -288230376151711744) &&
			(alTail(r0) <= 288230376151711743) &&
			(alHead(r1) >= -288230376151711744) &&
			(alTail(r1) <= 288230376151711743)) {
			return alCons(alWrap((alHead(r0) + alHead(r1))), alWrap((alTail(r0) + alTail(r1))))
		} else {
			return nil
		}
	} else if (alEqual(op, "l.sub") && (xaListLen(as) == 2)) {
		d := func() any { if (alEq(xaAirVOpTag(nth(0, as)), alSym("var")) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) { return xaAirR18rfSremD(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)), defM, rm) }; return -1 }()
		if (d > 0) {
			return alCons(0, alWrap((d - 1)))
		} else {
			r0 := xaAirR18rfOpRng(nth(0, as), rm)
			r1 := xaAirR18rfOpRng(nth(1, as), rm)
			if (pairp(r0) &&
				pairp(r1) &&
				(alHead(r0) >= -288230376151711744) &&
				(alTail(r0) <= 288230376151711743) &&
				(alHead(r1) >= -288230376151711744) &&
				(alTail(r1) <= 288230376151711743)) {
				return alCons(alWrap((alHead(r0) - alTail(r1))), alWrap((alTail(r0) - alHead(r1))))
			} else {
				return nil
			}
		}
	} else if (alEqual(op, "l.sext") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
		return alCons(-2147483648, 2147483647)
	} else if (alEqual(op, "l.zext") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
		return alCons(0, 4294967295)
	} else {
		return nil
	}
}

// local
func xaAirR18rfFoldIv(iv []any, i int64, n int64, vt any, defM any, hrefM any, rm any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			rm,
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		oneD := (pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil))
		dnm := func() any { if alTruthy(oneD) { return xaAirVDstName(alHead(ds)) }; return "" }()
		dty := func() any { if alTruthy(oneD) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		repl := func() any {
			if (!alTruthy(oneD)) {
				return nil
			} else if (alEqual(op, "l.sar") &&
				alEqual(dty, "i64") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
				xnm := xaAirVOpArg1(nth(0, as))
				s := xaAirVOpArg1(nth(1, as))
				xr := alGet(rm, xnm)
				xi := alGet(defM, xnm)
				if (alEqual(s, 63) && pairp(xr) && (alHead(xr) >= 0)) {
					return []any{alSym("imm-i"), 0}
				} else if (alTruthy(xaAirS3FixnumP(s)) &&
					(s >= 1) &&
					(s <= 3) &&
					(!(xi == nil)) &&
					alEqual(alStr(xaAirInstOp(xi)), "l.shl") &&
					(xaListLen(xaAirInstArgs(xi)) == 2) &&
					alEq(xaAirVOpTag(nth(0, xaAirInstArgs(xi))), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(xi))), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(xi))), s)) {
					wnm := xaAirVOpArg1(nth(0, xaAirInstArgs(xi)))
					wr := alGet(rm, wnm)
					if (pairp(wr) && (alHead(wr) >= -144115188075855872) && (alTail(wr) <= 144115188075855871)) {
						return []any{alSym("var"), wnm}
					} else {
						return nil
					}
				} else if (alTruthy(xaAirS3FixnumP(s)) &&
					(s >= 1) &&
					(s <= 3) &&
					(!(xi == nil)) &&
					(alEqual(alStr(xaAirInstOp(xi)), "l.add") || alEqual(alStr(xaAirInstOp(xi)), "l.sub")) &&
					(xaListLen(xaAirInstArgs(xi)) == 2) &&
					alEq(xaAirVOpTag(nth(0, xaAirInstArgs(xi))), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(xi))), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, xaAirInstArgs(xi)))))) {
					aop := alStr(xaAirInstOp(xi))
					shnm := xaAirVOpArg1(nth(0, xaAirInstArgs(xi)))
					k2 := xaAirVOpArg1(nth(1, xaAirInstArgs(xi)))
					msk := alWrap((alWrap(alShl(1, s)) - 1))
					shi := alGet(defM, shnm)
					if (((k2 & msk) == 0) &&
						(k2 >= -1152921504606846976) &&
						(k2 <= 1152921504606846975) &&
						(!(shi == nil)) &&
						alEqual(alStr(xaAirInstOp(shi)), "l.shl") &&
						(xaListLen(xaAirInstArgs(shi)) == 2) &&
						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(shi))), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(shi))), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(shi))), s)) {
						wnm := xaAirVOpArg1(nth(0, xaAirInstArgs(shi)))
						wr := alGet(rm, wnm)
						k := alShr(k2, s)
						if (pairp(wr) &&
							(alHead(wr) >= -72057594037927936) &&
							(alTail(wr) <= 72057594037927935) &&
							(k >= -72057594037927936) &&
							(k <= 72057594037927935)) {
							return []any{alSym("inst"), aop, []any{[]any{alSym("var"), wnm}, []any{alSym("imm-i"), k}}}
						} else {
							return nil
						}
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else if (alEqual(op, "l.sext") &&
				alEqual(dty, "i64") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				ti := alGet(defM, xaAirVOpArg1(nth(1, as)))
				if ((!(ti == nil)) &&
					alEqual(alStr(xaAirInstOp(ti)), "l.trunc") &&
					(xaListLen(xaAirInstArgs(ti)) == 2) &&
					alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ti))), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(ti)))), "i32") &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ti))), alSym("var"))) {
					xnm := xaAirVOpArg1(nth(1, xaAirInstArgs(ti)))
					xr := alGet(rm, xnm)
					if (pairp(xr) && (alHead(xr) >= -2147483648) && (alTail(xr) <= 2147483647)) {
						return []any{alSym("var"), xnm}
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else if (alEqual(op, "l.eq") &&
				alEqual(dty, "b1") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				a0 := xaAirVOpArg1(nth(0, as))
				a1 := xaAirVOpArg1(nth(1, as))
				i0 := alGet(defM, a0)
				r1 := alGet(rm, a1)
				if (pairp(r1) &&
					(alHead(r1) >= -2147483648) &&
					(alTail(r1) <= 2147483647) &&
					(!(i0 == nil)) &&
					alEqual(alStr(xaAirInstOp(i0)), "l.sext") &&
					(xaListLen(xaAirInstArgs(i0)) == 2) &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(i0))), alSym("var"))) {
					ti := alGet(defM, xaAirVOpArg1(nth(1, xaAirInstArgs(i0))))
					if ((!(ti == nil)) &&
						alEqual(alStr(xaAirInstOp(ti)), "l.trunc") &&
						(xaListLen(xaAirInstArgs(ti)) == 2) &&
						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ti))), alSym("imm-type")) &&
						alEqual(alStr(xaAirVOpArg1(nth(0, xaAirInstArgs(ti)))), "i32") &&
						alEqual(nth(1, xaAirInstArgs(ti)), []any{alSym("var"), a1})) {
						return alSym("b1-true")
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else if ((alEqual(op, "l.le") || alEqual(op, "l.ge") || alEqual(op, "l.lt") || alEqual(op, "l.ult")) &&
				alEqual(dty, "b1") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
				r0 := alGet(rm, xaAirVOpArg1(nth(0, as)))
				k := xaAirVOpArg1(nth(1, as))
				if (r0 == nil) {
					return nil
				} else if (alEqual(op, "l.le") && (alTail(r0) <= k)) {
					return alSym("b1-true")
				} else if (alEqual(op, "l.ge") && (alHead(r0) >= k)) {
					return alSym("b1-true")
				} else if (alEqual(op, "l.lt") && (alHead(r0) >= k)) {
					return alSym("b1-false")
				} else if (alEqual(op, "l.ult") && (k >= 0) && (alHead(r0) >= 0) && (alTail(r0) < k)) {
					return alSym("b1-true")
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if (alEq(repl, alSym("b1-true")) || alEq(repl, alSym("b1-false"))) {
			ni := xaAirMkInst(
				ds,
				"l.eq",
				func() any { if alEq(repl, alSym("b1-true")) { return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}} }; return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}} }(),
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR18rfFoldIv(iv, alWrap((i + 1)), n, vt, defM, hrefM, rm, subM, alCons(ni, acc), true)
		} else if (pairp(repl) && alEq(alHead(repl), alSym("inst"))) {
			ni := xaAirMkInst(ds, nth(1, repl), nth(2, repl), nil, xaAirInstSrc(ins), nil)
			nr := xaAirR18rfInstRng(nth(1, repl), nth(2, repl), vt, defM, rm)
			return xaAirR18rfFoldIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				defM,
				hrefM,
				func() any { if pairp(nr) { return alPut(rm, dnm, nr) }; return rm }(),
				subM,
				alCons(ni, acc),
				true,
			)
		} else if ((!(repl == nil)) &&
			((!(alHas(hrefM, dnm))) || alEq(xaAirVOpTag(xaAirOptSubstResolve(repl, subM, 0)), alSym("var")))) {
			nr := xaAirR18rfOpRng(repl, rm)
			return xaAirR18rfFoldIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				defM,
				hrefM,
				func() any { if pairp(nr) { return alPut(rm, dnm, nr) }; return rm }(),
				alPut(subM, dnm, repl),
				acc,
				true,
			)
		} else {
			nr := func() any { if (alTruthy(oneD) && alEqual(dty, "i64")) { return xaAirR18rfInstRng(op, as, vt, defM, rm) }; return nil }()
			return xaAirR18rfFoldIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				defM,
				hrefM,
				func() any { if pairp(nr) { return alPut(rm, dnm, nr) }; return rm }(),
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR18rfRpo(rpo any, blks []any, bi any, predsM any, idom any, vt any, defM any, hrefM any, nb int64, rmEntry any, outRmM any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{xaAirR2ApplyEdits(blks, 0, nb, edits, nil), subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		rmIn := func() any { if (b == 0) { return rmEntry }; return xaAirR20RfEdgeRm(b, blks, bi, predsM, defM, vt, outRmM, idom) }()
		rm0 := xaAirR18rfSeedParams(xaAirBlkParams(blk), rmIn)
		r := xaAirR18rfFoldIv(iv, 0, alLen(iv), vt, defM, hrefM, rm0, subM, nil, nil)
		bchg := nth(3, r)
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
		return xaAirR18rfRpo(
			alTail(rpo),
			blks,
			bi,
			predsM,
			idom,
			vt,
			defM,
			hrefM,
			nb,
			rmEntry,
			alPut(outRmM, b, nth(1, r)),
			nth(2, r),
			edits1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

func xaAirOptR18RangeFoldFn(fn any) any {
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
			rm0 := xaAirR18rfSeedParams(xaAirFnParams(fn), map[any]any{})
			r := xaAirR18rfRpo(
				rpo,
				blks,
				bi,
				predsM,
				idom,
				vt,
				defM,
				hrefM,
				nb,
				rm0,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
			)
			if (!(alTruthy(nth(2, r)))) {
				return fn
			} else {
				b1 := xaAirOptApplySubstBlks(nth(0, r), 0, nb, nth(1, r), nil)
				nf := xaAirOptRebuildFn(fn, b1)
				return xaAirOptLCfgDce(xaAirOptLFnCore(nf))
			}
		}
	}
}

// Match `abs_v = (l.select (l.lt v 0) (l.sub 0 v) v)` (or flipped `(l.ge v 0)`); returns `(cons v neg_v)` or nil.
// local
func xaAirR18asMatchAbs(anm string, defM any) any {
	ai := alGet(defM, anm)
	if ((ai == nil) ||
		(!(alEqual(alStr(xaAirInstOp(ai)), "l.select"))) ||
		(!(xaListLen(xaAirInstArgs(ai)) == 3))) {
		return nil
	} else {
		as := xaAirInstArgs(ai)
		co := nth(0, as)
		to_2 := nth(1, as)
		fo := nth(2, as)
		if (!(alEq(xaAirVOpTag(co), alSym("var")) &&
			alEq(xaAirVOpTag(to_2), alSym("var")) &&
			alEq(xaAirVOpTag(fo), alSym("var")))) {
			return nil
		} else {
			ci := alGet(defM, xaAirVOpArg1(co))
			cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
			cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
			tnm := xaAirVOpArg1(to_2)
			fnm := xaAirVOpArg1(fo)
			if (!((xaListLen(cas) == 2) &&
				alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, cas)), 0))) {
				return nil
			} else {
				vnm := xaAirVOpArg1(nth(0, cas))
				negnm := func() any {
					if (alEqual(cop, "l.lt") && alEqual(fnm, vnm)) {
						return tnm
					} else if (alEqual(cop, "l.ge") && alEqual(tnm, vnm)) {
						return fnm
					} else {
						return nil
					}
				}()
				ni := func() any { if (negnm == nil) { return nil }; return alGet(defM, negnm) }()
				if ((!(ni == nil)) &&
					alEqual(alStr(xaAirInstOp(ni)), "l.sub") &&
					(xaListLen(xaAirInstArgs(ni)) == 2) &&
					alEqual(nth(0, xaAirInstArgs(ni)), []any{alSym("imm-i"), 0}) &&
					alEqual(nth(1, xaAirInstArgs(ni)), []any{alSym("var"), vnm})) {
					return alCons(vnm, negnm)
				} else {
					return nil
				}
			}
		}
	}
}

// local
func xaAirR18asIsNegOf(nnm string, xnm string, defM any) bool {
	ni := alGet(defM, nnm)
	return ((!(ni == nil)) &&
		alEqual(alStr(xaAirInstOp(ni)), "l.sub") &&
		(xaListLen(xaAirInstArgs(ni)) == 2) &&
		alEqual(nth(0, xaAirInstArgs(ni)), []any{alSym("imm-i"), 0}) &&
		alEqual(nth(1, xaAirInstArgs(ni)), []any{alSym("var"), xnm}))
}

// local
func xaAirR18asRwIv(iv []any, i int64, n int64, defM any, vt any, fid int64, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			fid,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (!(alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")))) {
			return xaAirR18asRwIv(iv, alWrap((i + 1)), n, defM, vt, fid, alCons(ins, acc), chg)
		} else {
			cnm := xaAirVOpArg1(nth(0, as))
			tnm := xaAirVOpArg1(nth(1, as))
			fnm := xaAirVOpArg1(nth(2, as))
			ci := alGet(defM, cnm)
			cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
			cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
			cOk := ((alEqual(cop, "l.ge") || alEqual(cop, "l.lt")) &&
				(xaListLen(cas) == 2) &&
				alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
				alEqual(alStr(xaAirVOpType(nth(0, cas), vt)), "i64") &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, cas)), 0))
			m1 := func() any { if (alTruthy(cOk) && alTruthy(xaAirR18asIsNegOf(tnm, fnm, defM))) { return xaAirR18asMatchAbs(fnm, defM) }; return nil }()
			m2 := func() any { if (alTruthy(cOk) && (m1 == nil) && alTruthy(xaAirR18asIsNegOf(fnm, tnm, defM))) { return xaAirR18asMatchAbs(tnm, defM) }; return nil }()
			mp := func() any { if (!(m1 == nil)) { return m1 }; return m2 }()
			if (mp == nil) {
				return xaAirR18asRwIv(iv, alWrap((i + 1)), n, defM, vt, fid, alCons(ins, acc), chg)
			} else {
				ynm := xaAirVOpArg1(nth(0, cas))
				vnm := alHead(mp)
				negnm := alTail(mp)
				negOnGe := func() any { if (!(m1 == nil)) { return alEqual(cop, "l.ge") }; return alEqual(cop, "l.lt") }()
				src := xaAirInstSrc(ins)
				r1 := xaAirOptFreshVar("_r18sx_", fid, vt)
				xv := alHead(r1)
				r2 := xaAirOptFreshVar("_r18sc_", alTail(r1), vt)
				cv := alHead(r2)
				ix := xaAirMkInst(
					[]any{[]any{xv, "i64"}},
					"l.xor",
					[]any{[]any{alSym("var"), ynm}, []any{alSym("var"), vnm}},
					nil,
					src,
					nil,
				)
				ic := xaAirMkInst(
					[]any{[]any{cv, "b1"}},
					func() any { if alTruthy(negOnGe) { return "l.ge" }; return "l.lt" }(),
					[]any{[]any{alSym("var"), xv}, []any{alSym("imm-i"), 0}},
					nil,
					src,
					nil,
				)
				is := xaAirMkInst(
					ds,
					"l.select",
					[]any{[]any{alSym("var"), cv}, []any{alSym("var"), negnm}, []any{alSym("var"), vnm}},
					nil,
					src,
					nil,
				)
				return xaAirR18asRwIv(
					iv,
					alWrap((i + 1)),
					n,
					defM,
					vt,
					alTail(r2),
					alCons(is, alCons(ic, alCons(ix, acc))),
					true,
				)
			}
		}
	}
}

// local
func xaAirR18asBlks(blks []any, b int64, nb int64, defM any, vt any, fid int64, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR18asRwIv(iv, 0, alLen(iv), defM, vt, fid, nil, nil)
		nbk := func() any {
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
		return xaAirR18asBlks(
			blks,
			alWrap((b + 1)),
			nb,
			defM,
			vt,
			nth(1, r),
			alCons(nbk, acc),
			alOr(chg, func() any { return nth(2, r) }),
		)
	}
}

func xaAirOptR18AlgSelFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		vt := xaAirFnValtbl(fn)
		defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
		r := xaAirR18asBlks(blks, 0, nb, defM, vt, 0, nil, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r)))
		}
	}
}

// Direct AIR-L text wrapper for `xa-air-opt-r18-post-r10-len-data` (tags functions `mod-local` like `xa-air-r7m-dead-ptw-text`).
func xaAirOptR18PropLenText(txt string) string {
	pr := xaAirParseStr(txt)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		fns := xaAirR7mTagMl(xaAirModFuncs(m), nil)
		out := xaAirOptR18PostR10LenData(fns, xaAirModData(m))
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), out, xaAirModAttrs(m)))
	}
}

// Direct AIR-L text wrapper for `xa-air-opt-r17-post-mod-fn` (used by R17/R18 unit tests).
func xaAirOptR17PostModText(txt string) string {
	pr := xaAirParseStr(txt)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		fns := xaAirModFuncs(m)
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), xaAirR17MapFns(fns, nil), xaAirModAttrs(m)))
	}
}

// local
func xaAirR17MapFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirR17MapFns(alTail(fns), alCons(xaAirOptR17PostModFn(alHead(fns)), acc))
	}
}

func xaAirOptR17PostModFn(fn any) any {
	if alTruthy(xaAirPtwColdWrapP(fn)) {
		return fn
	} else {
		u0 := xaAirOptR17UnrollConstFn(fn)
		u1 := func() any { if alEq(u0, fn) { return fn }; return xaAirR2jLoop(u0, 16) }()
		u2 := xaAirOptR17UntagSelectFn(u1)
		u3 := func() any { if alEq(u2, fn) { return fn }; return xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(u2))) }()
		rf1 := xaAirOptR18RangeFoldFn(u3)
		mid := xaAirOptR17StorexFwdFn(xaAirOptR22Fn(xaAirOptR20DupDispFn(xaAirOptR18AlgSelFn(xaAirOptR17PromEntryLoopFn(xaAirOptR17InvBparamFn(rf1))))))
		rf2 := func() any { if alEq(mid, rf1) { return mid }; return xaAirOptR18RangeFoldFn(mid) }()
		return xaAirOptR19SimdEarlyExitFn(xaAirOptR19SentinelBceFn(xaAirOptR17HotLayoutFn(xaAirOptR17StlfSinkFn(rf2))))
	}
}

