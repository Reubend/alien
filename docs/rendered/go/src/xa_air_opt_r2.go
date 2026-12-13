// [Alien pure view (go) | 203 fns, 0 structs | 0 effectful]
// effects: pmap=1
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

// Same-block `l.select` CSE and pure `i64`/`b1` def-near-use sinking.
// local
func xaAirR2ssCmpP(op any) any {
	return (alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule"))
}

// local
func xaAirR2ssCountSels(insts []any, i int64, n int64, ns int64) int64 {
	if (i >= n) {
		return ns
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		hit := (alEqual(alStr(xaAirInstOp(ins)), "l.select") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"))
		return xaAirR2ssCountSels(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(hit) { return alWrap((ns + 1)) }; return ns }(),
		)
	}
}

// local
func xaAirR2ssOpKey(o any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("var")) {
		return alCat("v:", xaAirVOpArg1(o))
	} else if alEq(tg, alSym("imm-i")) {
		return alCat("i:", alStr(xaAirVOpArg1(o)))
	} else {
		return nil
	}
}

// local
func xaAirR2ssCseSel(insts []any, i int64, n int64, seen any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			subM,
			chg,
		}
	} else {
		ins0 := alVecRef(insts, i)
		ins := func() any {
			if (alLen(subM) == 0) {
				return ins0
			} else {
				return xaAirMkInst(
					xaAirInstDsts(ins0),
					xaAirInstOp(ins0),
					xaAirOptSubstOps(xaAirInstArgs(ins0), subM, nil),
					xaAirInstFacts(ins0),
					xaAirInstSrc(ins0),
					xaAirInstAttrs(ins0),
				)
			}
		}()
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (alEqual(op, "l.select") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 3) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil)) {
			k0 := xaAirR2ssOpKey(nth(0, as))
			k1 := xaAirR2ssOpKey(nth(1, as))
			k2 := xaAirR2ssOpKey(nth(2, as))
			if ((k0 == nil) || (k1 == nil) || (k2 == nil)) {
				return xaAirR2ssCseSel(insts, alWrap((i + 1)), n, seen, subM, alCons(ins, acc), chg)
			} else {
				sk := alCat(alStr(xaAirVDstType(alHead(ds))), alCat("|", alCat(k0, alCat("|", alCat(k1, alCat("|", k2))))))
				hit := alGet(seen, sk)
				if (!(hit == nil)) {
					return xaAirR2ssCseSel(
						insts,
						alWrap((i + 1)),
						n,
						seen,
						alPut(subM, xaAirVDstName(alHead(ds)), []any{alSym("var"), hit}),
						acc,
						true,
					)
				} else {
					return xaAirR2ssCseSel(
						insts,
						alWrap((i + 1)),
						n,
						alPut(seen, sk, xaAirVDstName(alHead(ds))),
						subM,
						alCons(ins, acc),
						chg,
					)
				}
			}
		} else {
			return xaAirR2ssCseSel(insts, alWrap((i + 1)), n, seen, subM, alCons(ins, acc), chg)
		}
	}
}

// Pure non-pointer scalar ops eligible for same-block & NCA def-near-use sinking.
func xaAirR2ssPureSinkP(op any, dty any) any {
	return alAnd(
		(alEqual(dty, "i64") || alEqual(dty, "b1")),
		func() any {
			return alOr(
				xaAirR2ssCmpP(op),
				func() any {
					return (alEqual(op, "l.sub") ||
						alEqual(op, "l.add") ||
						alEqual(op, "l.sar") ||
						alEqual(op, "l.shl") ||
						alEqual(op, "l.select"))
				},
			)
		},
	)
}

// Non-safepoint non-call ops that only need their own operand deps flushed (everything else flushes all pending defs).
// local
func xaAirR2ssNoBarrierP(op any) any {
	return (alEqual(op, "l.storex") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.load") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sar"))
}

// Sink pure `i64`/`b1` defs right before their first use in the same block; flush all pending defs at any call/safepoint.
// Fail-closed: if the worklist fuel ever runs out (unreachable on acyclic SSA), return original `insts` unchanged.
// local
func xaAirR2ssSinkScan(insts []any, i int64, n int64, pendM any, order any, acc any, chg any) any {
	if (i >= n) {
		tail := xaAirR2ssFlushOrd(reverse(order), pendM, acc)
		if (tail == nil) {
			return alCons(insts, nil)
		} else {
			return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(tail)) }; return insts }(), chg)
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		if (alTruthy(one) &&
			alTruthy(xaAirR2ssPureSinkP(op, dty)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil)) {
			return xaAirR2ssSinkScan(insts, alWrap((i + 1)), n, alPut(pendM, dn, ins), alCons(dn, order), acc, chg)
		} else if ((!alTruthy(xaAirR2ssNoBarrierP(op))) ||
			(!(xaAirInstFacts(ins) == nil)) ||
			(!(xaAirInstAttrs(ins) == nil))) {
			acc1 := xaAirR2ssFlushOrd(reverse(order), pendM, acc)
			if (acc1 == nil) {
				return alCons(insts, nil)
			} else {
				return xaAirR2ssSinkScan(insts, alWrap((i + 1)), n, map[any]any{}, nil, alCons(ins, acc1), chg)
			}
		} else {
			fl := xaAirR2ssEmitDeps(as, pendM, acc, nil, alWrap((alWrap((4 * alLen(pendM))) + 64)))
			if (fl == nil) {
				return alCons(insts, nil)
			} else {
				return xaAirR2ssSinkScan(
					insts,
					alWrap((i + 1)),
					n,
					nth(1, fl),
					order,
					alCons(ins, nth(0, fl)),
					alOr(chg, func() any { return nth(2, fl) }),
				)
			}
		}
	}
}

// Emit all pending defs needed by `wl` in dependency order; returns `nil` if fuel is exhausted (fail-closed).
// local
func xaAirR2ssEmitDeps(wl any, pm any, acc any, did any, fuel int64) any {
	if (wl == nil) {
		return []any{acc, pm, did}
	} else if (fuel <= 0) {
		return nil
	} else {
		item := alHead(wl)
		rest := alTail(wl)
		if (pairp(item) && alEq(alHead(item), alSym("emit"))) {
			vn := alTail(item)
			if alHas(pm, vn) {
				return xaAirR2ssEmitDeps(rest, alDel(pm, vn), alCons(alGet(pm, vn), acc), true, alWrap((fuel - 1)))
			} else {
				return xaAirR2ssEmitDeps(rest, pm, acc, did, fuel)
			}
		} else if (pairp(item) && alEq(xaAirVOpTag(item), alSym("var"))) {
			vn := xaAirVOpArg1(item)
			if alHas(pm, vn) {
				pi := alGet(pm, vn)
				return xaAirR2ssEmitDeps(
					xaAppendFast(xaAirInstArgs(pi), alCons(alCons(alSym("emit"), vn), rest)),
					pm,
					acc,
					did,
					alWrap((fuel - 1)),
				)
			} else {
				return xaAirR2ssEmitDeps(rest, pm, acc, did, fuel)
			}
		} else {
			return xaAirR2ssEmitDeps(rest, pm, acc, did, fuel)
		}
	}
}

// local
func xaAirR2ssFlushOrd(ks any, pm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		vn := alHead(ks)
		if alHas(pm, vn) {
			r := xaAirR2ssEmitDeps(
				[]any{[]any{alSym("var"), vn}},
				pm,
				acc,
				nil,
				alWrap((alWrap((4 * alLen(pm))) + 64)),
			)
			if (r == nil) {
				return nil
			} else {
				return xaAirR2ssFlushOrd(alTail(ks), nth(1, r), nth(0, r))
			}
		} else {
			return xaAirR2ssFlushOrd(alTail(ks), pm, acc)
		}
	}
}

// local
func xaAirR2ssBlks(blocks []any, b int64, nb int64, subM any, acc any, chg any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), subM, chg}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		ni := alLen(iv)
		if (xaAirR2ssCountSels(iv, 0, ni, 0) < 3) {
			return xaAirR2ssBlks(blocks, alWrap((b + 1)), nb, subM, alCons(blk, acc), chg)
		} else {
			cr := xaAirR2ssCseSel(iv, 0, ni, map[any]any{}, map[any]any{}, nil, nil)
			sr := xaAirR2ssSinkScan(nth(0, cr), 0, alLen(nth(0, cr)), map[any]any{}, nil, nil, nil)
			bchg := alOr(nth(2, cr), func() any { return alTail(sr) })
			nblk := func() any {
				if alTruthy(bchg) {
					return xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						alHead(sr),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				} else {
					return blk
				}
			}()
			sm1 := func() any { if (alLen(nth(1, cr)) == 0) { return subM }; return xaAirR2mMergeMap(mapKeys(nth(1, cr)), nth(1, cr), subM) }()
			return xaAirR2ssBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				sm1,
				alCons(nblk, acc),
				alOr(chg, func() any { return bchg }),
			)
		}
	}
}

// Runs typed-vector/counted-loop cleanups, R2 raw-i64 vector unboxing, GC-safe GVN, and `l.select` CSE + sinking.
func xaAirOptR2SchedSelFn(fn any) any {
	fnu := xaAirOptR2UnboxI64Fn(xaAirOptR2TvecCleanFn(fn))
	fn0 := xaAirOptR2GvnFn(fnu)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn0))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn0), "ffi-export"))) {
		return fn0
	} else {
		blocks := xaAirFnBlocks(fn0)
		nb := alLen(blocks)
		r := xaAirR2ssBlks(blocks, 0, nb, map[any]any{}, nil, nil)
		if (!(alTruthy(nth(2, r)))) {
			return fn0
		} else {
			blks1 := nth(0, r)
			sm := nth(1, r)
			if ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn0, blocks, sm))))) {
				return fn0
			} else {
				blks2 := func() any { if (alLen(sm) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, nb, sm, nil) }()
				return xaAirOptRebuildFn(fn0, blks2)
			}
		}
	}
}

// Entry-invariant branch unswitching for compact (`nb <= 24`) self-recursive functions.
// local
func xaAirR2usFindPred(blocks []any, b int64, nb int64, b0Defs any, cntM any, best any) any {
	if (b >= nb) {
		return best
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirR2usScanInsts(iv, 0, alLen(iv), b0Defs, cntM, best)
		return xaAirR2usFindPred(blocks, alWrap((b + 1)), nb, b0Defs, alHead(r), alTail(r))
	}
}

// local
func xaAirR2usScanInsts(insts []any, i int64, n int64, b0Defs any, cntM any, best any) any {
	if (i >= n) {
		return alCons(cntM, best)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ok := alAnd(
			(alEqual(op, "l.ge") || alEqual(op, "l.eq")),
			func() any {
				return alAnd(
					(xaListLen(as) == 2),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(nth(0, as)), alSym("var")),
							func() any {
								return alAnd(
									alHas(b0Defs, xaAirVOpArg1(nth(0, as))),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")),
											func() any {
												return xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))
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
		if (!alTruthy(ok)) {
			return xaAirR2usScanInsts(insts, alWrap((i + 1)), n, b0Defs, cntM, best)
		} else {
			k := alCat(op, alCat(":", alCat(xaAirVOpArg1(nth(0, as)), alCat(":", alStr(xaAirVOpArg1(nth(1, as)))))))
			nc := func() any {
				o := alGet(cntM, k)
				if (o == nil) {
					return 1
				} else {
					return alWrap((o + 1))
				}
			}()
			nbest := func() any { if ((nc >= 2) && ((best == nil) || (nc > nth(0, best)))) { return []any{nc, op, xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as))} }; return best }()
			return xaAirR2usScanInsts(insts, alWrap((i + 1)), n, b0Defs, alPut(cntM, k, nc), nbest)
		}
	}
}

// local
func xaAirR2usHasSelfcall(blocks []any, b int64, nb int64, fname any) any {
	if (b >= nb) {
		return nil
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		n := alLen(iv)
		if alTruthy(xaAirR2usScInsts(iv, 0, n, fname)) {
			return true
		} else {
			return xaAirR2usHasSelfcall(blocks, alWrap((b + 1)), nb, fname)
		}
	}
}

// local
func xaAirR2usScInsts(insts []any, i int64, n int64, fname any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname)) {
			return true
		} else {
			return xaAirR2usScInsts(insts, alWrap((i + 1)), n, fname)
		}
	}
}

// local
func xaAirR2usFoldInsts(insts []any, i int64, n int64, pop any, pvar any, pval int64, truth int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		hit := (alEqual(op, pop) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), pvar) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), pval))
		nins := func() any {
			if alTruthy(hit) {
				return xaAirMkInst(
					ds,
					"l.eq",
					func() any { if (truth == 1) { return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}} }; return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}} }(),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		return xaAirR2usFoldInsts(insts, alWrap((i + 1)), n, pop, pvar, pval, truth, alCons(nins, acc))
	}
}

// local
func xaAirR2usCloneRest(blocks []any, b int64, nb int64, vren any, bsetN any, sfx any, pop any, pvar any, pval int64, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		bn := alCat(alStr(xaAirBlkName(blk)), sfx)
		nps := xaAirR2uRenDsts(xaAirBlkParams(blk), vren, nil)
		is0 := xaAirR2usFoldInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), pop, pvar, pval, 1, nil)
		nis := xaAirR2uRenInsts(is0, 0, alLen(is0), vren, bsetN, "", "", sfx, nil)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR2usCloneRest(
			blocks,
			alWrap((b + 1)),
			nb,
			vren,
			bsetN,
			sfx,
			pop,
			pvar,
			pval,
			alCons(xaAirMkBlk(-1, bn, nps, nis, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR2usFoldFalse(blocks []any, b int64, nb int64, pop any, pvar any, pval int64, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		nis := xaAirR2usFoldInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), pop, pvar, pval, 0, nil)
		return xaAirR2usFoldFalse(
			blocks,
			alWrap((b + 1)),
			nb,
			pop,
			pvar,
			pval,
			alCons(xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				nis,
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// local
func xaAirR2usDset(blocks []any, b int64, nb int64, dset any, bsetN any) any {
	if (b >= nb) {
		return alCons(dset, bsetN)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		d1 := xaAirOptLoopDset(xaAirBlkParams(blk), xaAirOptLoopDsetInsts(iv, 0, alLen(iv), dset))
		return xaAirR2usDset(blocks, alWrap((b + 1)), nb, d1, alPut(bsetN, alStr(xaAirBlkName(blk)), true))
	}
}

// Check whether `pvar` is `i64` and (`pop == "l.eq"` or `pop == "l.ge"` with `(range _ hi)` where `pval == hi * 8`),
// proving `pvar == pval` identically on the true arm!
// local
func xaAirR2usExactConstP(pop any, pvar any, pval int64, b0 any, vt any) any {
	return alAnd(
		alEqual(alStr(xaAirVValType(pvar, vt)), "i64"),
		func() any {
			return func() any {
				if alEqual(pop, "l.eq") {
					return true
				} else if alEqual(pop, "l.ge") {
					iv := xaAirBlkInsts(b0)
					n := alLen(iv)
					return xaAirR2usHiMatchP(iv, 0, n, pvar, pval, vt)
				} else {
					return nil
				}
			}()
		},
	)
}

// local
func xaAirR2usHiMatchP(insts []any, i int64, n int64, pvar any, pval int64, vt any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(xaAirVDstName(alHead(ds)), pvar) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
			fs := xaAirVValFacts(xaAirVOpArg1(alHead(as)), vt)
			rg := func() any { if alTruthy(xaAirOptTagsHasP(fs, "fix")) { return xaAirOptBwRangeFact(fs) }; return nil }()
			return alAnd(
				(!(rg == nil)),
				func() any {
					return alAnd(xaAirS3FixnumP(alTail(rg)), func() any { return alEqual((alTail(rg) * 8), pval) })
				},
			)
		} else {
			return xaAirR2usHiMatchP(insts, alWrap((i + 1)), n, pvar, pval, vt)
		}
	}
}

// Also propagate `pvar == pval` through pure `b0` derived defs (`l.sar pvar 3`, `l.add pvar k`, `l.sub pvar k`) on the true arm!
// local
func xaAirR2usB0ConstMap(insts []any, i int64, n int64, sm any) any {
	if (i >= n) {
		return sm
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return "" }()
		a0 := func() any {
			if alTruthy(one) {
				o := nth(0, as)
				if alEq(xaAirVOpTag(o), alSym("imm-i")) {
					return xaAirVOpArg1(o)
				} else if (alEq(xaAirVOpTag(o), alSym("var")) && alHas(sm, xaAirVOpArg1(o))) {
					return xaAirVOpArg1(alGet(sm, xaAirVOpArg1(o)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		a1 := func() any {
			if alTruthy(one) {
				o := nth(1, as)
				if alEq(xaAirVOpTag(o), alSym("imm-i")) {
					return xaAirVOpArg1(o)
				} else if (alEq(xaAirVOpTag(o), alSym("var")) && alHas(sm, xaAirVOpArg1(o))) {
					return xaAirVOpArg1(alGet(sm, xaAirVOpArg1(o)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		kv := func() any {
			if ((a0 == nil) ||
				(a1 == nil) ||
				(!alTruthy(xaAirS3FixnumP(a0))) ||
				(!alTruthy(xaAirS3FixnumP(a1)))) {
				return nil
			} else if (alEqual(op, "l.sar") && (a1 >= 0) && (a1 <= 30)) {
				return xaAirDpSarExact(a0, a1)
			} else if (alEqual(op, "l.add") &&
				(a0 >= -1000000000) &&
				(a0 <= 1000000000) &&
				(a1 >= -1000000000) &&
				(a1 <= 1000000000)) {
				return (a0 + a1)
			} else if (alEqual(op, "l.sub") &&
				(a0 >= -1000000000) &&
				(a0 <= 1000000000) &&
				(a1 >= -1000000000) &&
				(a1 <= 1000000000)) {
				return (a0 - a1)
			} else {
				return nil
			}
		}()
		return xaAirR2usB0ConstMap(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (kv == nil) { return sm }; return alPut(sm, dn, []any{alSym("imm-i"), kv}) }(),
		)
	}
}

// local
func xaAirR2usSubBlks(blks any, sm any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(blks)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		ni := xaAirR2rlSubInsts(iv, sm)
		nt := func() any {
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
		return xaAirR2usSubBlks(
			alTail(blks),
			sm,
			alCons(xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ni, nt, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Allow `nb <= 96` when the folded true arm eliminates self-calls and stays compact (`nb1 <= nb + 32`, e.g. `c == 7` frameless leaf!).
func xaAirOptR2UnswitchLeafFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 4) ||
		(nb > 96) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		(!(alTruthy(xaAirR2usHasSelfcall(blocks, 1, nb, alStr(xaAirFnName(fn))))))) {
		return fn
	} else {
		b0 := alVecRef(blocks, 0)
		tm0 := xaAirBlkTerm(b0)
		top0 := func() any { if (tm0 == nil) { return "" }; return alStr(xaAirTermOp(tm0)) }()
		if ((!(alEqual(top0, "jump") || alEqual(top0, "br"))) ||
			(!(xaAirTermAttrs(tm0) == nil)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b0), "loop-header"))) {
			return fn
		} else {
			b0Defs := xaAirOptLoopDset(
				xaAirBlkParams(b0),
				xaAirOptLoopDsetInsts(xaAirBlkInsts(b0), 0, alLen(xaAirBlkInsts(b0)), map[any]any{}),
			)
			best := xaAirR2usFindPred(blocks, 1, nb, b0Defs, map[any]any{}, nil)
			if (best == nil) {
				return fn
			} else {
				pop := nth(1, best)
				pvar := nth(2, best)
				pval := nth(3, best)
				vt := xaAirFnValtbl(fn)
				bi := xaAirFnBlkidx(fn)
				cnm := xaAirOptLoopFreshBlk("_r2us_c", "", 0, vt, map[any]any{})
				b0fNm := xaAirOptLoopFreshBlk("us_f0_", "", 0, bi, map[any]any{})
				b0tNm := xaAirOptLoopFreshBlk("us_t0_", "", 0, bi, alPut(map[any]any{}, b0fNm, true))
				db := xaAirR2usDset(blocks, 1, nb, map[any]any{}, map[any]any{})
				bsetN := alTail(db)
				tsm := func() any {
					if alTruthy(xaAirR2usExactConstP(pop, pvar, pval, b0, vt)) {
						return xaAirR2usB0ConstMap(
							xaAirBlkInsts(b0),
							0,
							alLen(xaAirBlkInsts(b0)),
							alPut(map[any]any{}, pvar, []any{alSym("imm-i"), pval}),
						)
					} else {
						return map[any]any{}
					}
				}()
				if (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, xaAirR2mMergeMap(mapKeys(tsm), tsm, alHead(db)))))) {
					return fn
				} else {
					vt1 := alPut(vt, cnm, true)
					bi1 := alPut(alPut(bi, b0fNm, true), b0tNm, true)
					sfx := xaAirR2PickSfx("_ust", mapKeys(alHead(db)), mapKeys(bsetN), vt1, bi1, 0)
					vren := xaAirR2uBuildVren(mapKeys(alHead(db)), sfx, map[any]any{})
					b0Is := xaAirListToVec(
						xaAppendFast(
							reverse(xaAirOptGvnPrefix(xaAirBlkInsts(b0), 0, alLen(xaAirBlkInsts(b0)), nil)),
							[]any{
								xaAirMkInst(
									[]any{[]any{cnm, "b1"}},
									pop,
									[]any{[]any{alSym("var"), pvar}, []any{alSym("imm-i"), pval}},
									nil,
									nil,
									nil,
								),
							},
						),
					)
					fBlks := xaAirR2usFoldFalse(blocks, 1, nb, pop, pvar, pval, nil)
					tBlks0 := xaAirR2usCloneRest(blocks, 1, nb, vren, bsetN, sfx, pop, pvar, pval, nil)
					tBlks := func() any { if (alLen(tsm) > 0) { return xaAirR2usSubBlks(tBlks0, tsm, nil) }; return tBlks0 }()
					allBlks := func() any {
						if alEqual(top0, "jump") {
							tRef := alHead(xaAirTermArgs(tm0))
							tRefCl := []any{alSym("blk-ref"), alCat(alStr(xaAirVOpArg1(tRef)), sfx), nth(2, tRef)}
							nb0 := xaAirMkBlk(
								0,
								xaAirBlkName(b0),
								xaAirBlkParams(b0),
								b0Is,
								xaAirMkTerm("br", []any{[]any{alSym("var"), cnm}, tRefCl, tRef}, xaAirTermSrc(tm0), nil),
								xaAirBlkAttrs(b0),
							)
							return alCons(nb0, xaAppendFast(fBlks, tBlks))
						} else {
							nb0 := xaAirMkBlk(
								0,
								xaAirBlkName(b0),
								xaAirBlkParams(b0),
								b0Is,
								xaAirMkTerm(
									"br",
									[]any{
										[]any{alSym("var"), cnm},
										[]any{alSym("blk-ref"), b0tNm, nil},
										[]any{alSym("blk-ref"), b0fNm, nil},
									},
									xaAirTermSrc(tm0),
									nil,
								),
								xaAirBlkAttrs(b0),
							)
							b0f := xaAirMkBlk(-1, b0fNm, nil, xaAirListToVec(nil), tm0, nil)
							b0t := xaAirMkBlk(
								-1,
								b0tNm,
								nil,
								xaAirListToVec(nil),
								xaAirMkTerm(
									"br",
									xaAirR2uRenOps(xaAirTermArgs(tm0), vren, bsetN, "", "", sfx, nil),
									xaAirTermSrc(tm0),
									nil,
								),
								nil,
							)
							return alCons(nb0, alCons(b0f, alCons(b0t, xaAppendFast(fBlks, tBlks))))
						}
					}()
					f1 := xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirListToVec(allBlks)))
					if ((alLen(xaAirFnBlocks(f1)) <= alWrap((nb + 32))) &&
						(xaAirR2usCountCalls(xaAirFnBlocks(f1), 0, alLen(xaAirFnBlocks(f1)), alStr(xaAirFnName(fn)), 0) <= xaAirR2usCountCalls(blocks, 0, nb, alStr(xaAirFnName(fn)), 0))) {
						return f1
					} else {
						return fn
					}
				}
			}
		}
	}
}

// Correlated-branch jump threading across 0/1-param `(l.eq x K)` join blocks (stops at handlers & `inst-tgts`).
// local
func xaAirR2jtFacts(b int64, blocks any, idom any, predCnt any, defM any, instTgts any, eqM any, neM any, fuel int64) any {
	if ((b <= 0) ||
		(fuel <= 0) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "handler")) ||
		alHas(instTgts, alStr(xaAirBlkName(alVecRef(blocks, b))))) {
		return alCons(eqM, neM)
	} else {
		p := alGet(idom, b)
		if ((p == nil) || (p == b)) {
			return alCons(eqM, neM)
		} else {
			pblk := alVecRef(blocks, p)
			bnm := alStr(xaAirBlkName(alVecRef(blocks, b)))
			tm := xaAirBlkTerm(pblk)
			tas := func() any { if (alEqual(alGet(predCnt, b), 1) && (!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
			ok := ((xaListLen(tas) >= 3) &&
				alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
				(!(alEqual(alStr(xaAirVOpArg1(nth(1, tas))), alStr(xaAirVOpArg1(nth(2, tas)))))))
			isT := alAnd(ok, func() any { return alEqual(alStr(xaAirVOpArg1(nth(1, tas))), bnm) })
			isF := alAnd(ok, func() any { return alEqual(alStr(xaAirVOpArg1(nth(2, tas))), bnm) })
			ci := func() any { if (alTruthy(isT) || alTruthy(isF)) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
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
			return xaAirR2jtFacts(p, blocks, idom, predCnt, defM, instTgts, em1, nm1, alWrap((fuel - 1)))
		}
	}
}

// Match a 1-instruction `(l.eq x (i K))` + `br` join block `J` (0/1 param; no `inst-tgts`, no `term-attrs`, no facts/escape).
// local
func xaAirR2jtMatchJoin(fn any, jblk any, jid int64, blocks any, nb int64, instTgts any) any {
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
		(pairp(jps) && pairp(alTail(jps)))) {
		return nil
	} else {
		ci := alVecRef(iv, 0)
		ds := xaAirInstDsts(ci)
		cas := xaAirInstArgs(ci)
		tas := xaAirTermArgs(tm)
		p0 := func() any { if pairp(jps) { return xaAirVParamName(alHead(jps)) }; return nil }()
		cd := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		escD := func() any {
			if (cd == nil) {
				return map[any]any{}
			} else if (p0 == nil) {
				return alPut(map[any]any{}, cd, true)
			} else {
				return alPut(alPut(map[any]any{}, p0, true), cd, true)
			}
		}()
		p0Ok := alAnd(
			(!(cd == nil)),
			func() any {
				return alAnd(
					(xaAirInstFacts(ci) == nil),
					func() any {
						return alAnd(
							xaAirR2jtAttrsOkP(xaAirInstAttrs(ci)),
							func() any {
								return alAnd(
									((p0 == nil) ||
										(!(alEqual(p0, func() any { if (pairp(cas) && alEq(xaAirVOpTag(nth(0, cas)), alSym("var"))) { return xaAirVOpArg1(nth(0, cas)) }; return "" }())))),
									func() any {
										return alAnd(
											xaAirR2uNoEsc(blocks, 0, nb, alPut(map[any]any{}, jid, true), escD),
											func() any {
												return xaAirR2uFactsCleanP(fn, blocks, escD)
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
		if (alTruthy(p0Ok) &&
			alEqual(alStr(xaAirInstOp(ci)), "l.eq") &&
			(xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
			(xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), cd) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			alTruthy(xaAirR2uNoEscOps(nth(2, nth(1, tas)), alPut(map[any]any{}, cd, true))) &&
			alTruthy(xaAirR2uNoEscOps(nth(2, nth(2, tas)), alPut(map[any]any{}, cd, true)))) {
			return []any{xaAirVOpArg1(nth(0, cas)), xaAirVOpArg1(nth(1, cas)), nth(1, tas), nth(2, tas), p0}
		} else {
			return nil
		}
	}
}

// local
func xaAirR2jtTgtOkP(bref any, blkidx any, blocks any, instTgts any) any {
	nm := alStr(xaAirVOpArg1(bref))
	sid := alGet(blkidx, nm)
	return alAnd(
		(!(sid == nil)),
		func() any {
			return alAnd(
				(!(alHas(instTgts, nm))),
				func() any {
					return func() any {
						sat := xaAirBlkAttrs(alVecRef(blocks, sid))
						return ((!(alTruthy(xaAirVHasAttrP(sat, "handler")))) &&
							(!(alTruthy(xaAirVHasAttrP(sat, "loop-header")))))
					}()
				},
			)
		},
	)
}

// local
func xaAirR2jtScan(fn any, blocks []any, b int64, nb int64, blkidx any, idom any, predCnt any, defM any, instTgts any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "jump"))) || (!(xaAirTermAttrs(tm) == nil))) {
			return xaAirR2jtScan(
				fn,
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				idom,
				predCnt,
				defM,
				instTgts,
				alCons(blk, acc),
				chg,
			)
		} else {
			bref := alHead(xaAirTermArgs(tm))
			jid := alGet(blkidx, alStr(xaAirVOpArg1(bref)))
			mj := func() any { if ((!(jid == nil)) && (!(jid == b))) { return xaAirR2jtMatchJoin(fn, alVecRef(blocks, jid), jid, blocks, nb, instTgts) }; return nil }()
			if (mj == nil) {
				return xaAirR2jtScan(
					fn,
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					idom,
					predCnt,
					defM,
					instTgts,
					alCons(blk, acc),
					chg,
				)
			} else {
				fs := xaAirR2jtFacts(b, blocks, idom, predCnt, defM, instTgts, map[any]any{}, map[any]any{}, 24)
				eqV := alGet(alHead(fs), nth(0, mj))
				isT := ((!(eqV == nil)) && alEqual(eqV, nth(1, mj)))
				isF := (((!(eqV == nil)) && (!(alEqual(eqV, nth(1, mj))))) ||
					alHas(alTail(fs), alCat(nth(0, mj), alCat(":", alStr(nth(1, mj))))))
				rawRef := func() any { if alTruthy(isT) { return nth(2, mj) }; return nth(3, mj) }()
				if ((!(alTruthy(isT) || alTruthy(isF))) ||
					(!(alTruthy(xaAirR2jtTgtOkP(rawRef, blkidx, blocks, instTgts))))) {
					return xaAirR2jtScan(
						fn,
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						idom,
						predCnt,
						defM,
						instTgts,
						alCons(blk, acc),
						chg,
					)
				} else {
					p0 := nth(4, mj)
					jargs := nth(2, bref)
					newRef := func() any { if ((!(p0 == nil)) && pairp(jargs)) { return alHead(xaAirOptSubstOps([]any{rawRef}, alPut(map[any]any{}, p0, alHead(jargs)), nil)) }; return rawRef }()
					nbk := xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirBlkInsts(blk),
						xaAirMkTerm("jump", []any{newRef}, xaAirTermSrc(tm), nil),
						xaAirBlkAttrs(blk),
					)
					return xaAirR2jtScan(
						fn,
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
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
func xaAirR2jtRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 4) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			idom := nth(2, xaAirOptBlksPri(blocks, bi))
			predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
			defM := nth(
				0,
				xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
			)
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			r := xaAirR2jtScan(fn, blocks, 0, nb, bi, idom, predCnt, defM, instTgts, nil, nil)
			if (!alTruthy(alTail(r))) {
				return fn
			} else {
				return xaAirR2jtRounds(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alHead(r))), alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR2JthreadFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR2jtRounds(fn, 4)
	}
}

// local
func xaAirR2usCountCalls(blocks []any, b int64, nb int64, fname any, acc int64) int64 {
	if (b >= nb) {
		return acc
	} else {
		return xaAirR2usCountCalls(
			blocks,
			alWrap((b + 1)),
			nb,
			fname,
			xaAirR2usCcInsts(
				xaAirBlkInsts(alVecRef(blocks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blocks, b))),
				fname,
				acc,
			),
		)
	}
}

// local
func xaAirR2usCcInsts(insts []any, i int64, n int64, fname any, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		hit := ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname))
		return xaAirR2usCcInsts(
			insts,
			alWrap((i + 1)),
			n,
			fname,
			func() any { if alTruthy(hit) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// W2B-2: Preheader-guarded 4x unrolling of tight strided single-store `nogc` inner loops
// (`for (k = k0; k <= lim; k += step) buf[k] = val;`) -> 4 stores per branch + 0..3 cleanup tail.
// local
func xaAirR2s2Find(fn any, blocks []any, b int64, nb int64, blkidx any, predsM any, idom any, instTgts any) any {
	if (b >= nb) {
		return nil
	} else {
		hblk := alVecRef(blocks, b)
		hnm := alStr(xaAirBlkName(hblk))
		hat := xaAirBlkAttrs(hblk)
		ps := alGet(predsM, b)
		hps := xaAirBlkParams(hblk)
		if ((!(alTruthy(xaAirVHasAttrP(hat, "loop-header")))) ||
			alTruthy(xaAirVHasAttrP(hat, "handler")) ||
			alHas(instTgts, hnm) ||
			(!(xaListLen(ps) == 2))) {
			return xaAirR2s2Find(fn, blocks, alWrap((b + 1)), nb, blkidx, predsM, idom, instTgts)
		} else {
			p0 := nth(0, ps)
			p1 := nth(1, ps)
			pre := func() any {
				if (alTruthy(xaAirR1DomP(b, p0, idom, nb)) && (!(alTruthy(xaAirR1DomP(b, p1, idom, nb))))) {
					return p1
				} else if (alTruthy(xaAirR1DomP(b, p1, idom, nb)) && (!(alTruthy(xaAirR1DomP(b, p0, idom, nb))))) {
					return p0
				} else {
					return -1
				}
			}()
			lat := func() any { if (pre == p0) { return p1 }; return p0 }()
			pblk := func() any { if (pre >= 0) { return alVecRef(blocks, pre) }; return nil }()
			lblk := func() any { if (pre >= 0) { return alVecRef(blocks, lat) }; return nil }()
			ptm := func() any { if (pblk == nil) { return nil }; return xaAirBlkTerm(pblk) }()
			htm := xaAirBlkTerm(hblk)
			his := xaAirBlkInsts(hblk)
			ltm := func() any { if (lblk == nil) { return nil }; return xaAirBlkTerm(lblk) }()
			lis := func() any { if (lblk == nil) { return nil }; return xaAirBlkInsts(lblk) }()
			if ((pre < 0) ||
				(ptm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(ptm)), "jump"))) ||
				(!(xaAirTermAttrs(ptm) == nil)) ||
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(pblk), "handler")) ||
				alHas(instTgts, alStr(xaAirBlkName(pblk))) ||
				(htm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(htm)), "br"))) ||
				(!(xaAirTermAttrs(htm) == nil)) ||
				(!(alLen(his) == 1)) ||
				(ltm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(ltm)), "jump"))) ||
				(!(xaAirTermAttrs(ltm) == nil)) ||
				(!(alLen(lis) == 2)) ||
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(lblk), "handler")) ||
				alHas(instTgts, alStr(xaAirBlkName(lblk))) ||
				(!(xaListLen(hps) == 2)) ||
				(!(alEqual(alStr(xaAirVParamType(nth(1, hps))), "i64"))) ||
				(!(xaAirBlkParams(lblk) == nil))) {
				return xaAirR2s2Find(fn, blocks, alWrap((b + 1)), nb, blkidx, predsM, idom, instTgts)
			} else {
				ci := alVecRef(his, 0)
				cas := xaAirInstArgs(ci)
				htas := xaAirTermArgs(htm)
				stIns := alVecRef(lis, 0)
				addIns := alVecRef(lis, 1)
				stAs := xaAirInstArgs(stIns)
				addAs := xaAirInstArgs(addIns)
				p0nm := xaAirVParamName(nth(0, hps))
				ivnm := xaAirVParamName(nth(1, hps))
				cds := xaAirInstDsts(ci)
				cdnm := func() any { if (pairp(cds) && (alTail(cds) == nil)) { return xaAirVDstName(alHead(cds)) }; return nil }()
				ltas := nth(2, alHead(xaAirTermArgs(ltm)))
				exAs := func() any { if ((xaListLen(htas) >= 3) && alEq(xaAirVOpTag(nth(1, htas)), alSym("blk-ref"))) { return nth(2, nth(1, htas)) }; return nil }()
				stTy := func() any { if (pairp(stAs) && alEq(xaAirVOpTag(nth(0, stAs)), alSym("imm-type"))) { return alStr(xaAirVOpArg1(nth(0, stAs))) }; return "" }()
				rawSt := (alEqual(stTy, "i8") ||
					alEqual(stTy, "i16") ||
					alEqual(stTy, "i32") ||
					alEqual(stTy, "i64") ||
					alEqual(stTy, "f32") ||
					alEqual(stTy, "f64"))
				ok := alAnd(
					(!(cdnm == nil)),
					func() any {
						return alAnd(
							rawSt,
							func() any {
								return alAnd(
									alEqual(alStr(xaAirInstOp(ci)), "l.gt"),
									func() any {
										return alAnd(
											(xaListLen(cas) == 2),
											func() any {
												return alAnd(
													(xaAirInstFacts(ci) == nil),
													func() any {
														return alAnd(
															xaAirR2jtAttrsOkP(xaAirInstAttrs(ci)),
															func() any {
																return alAnd(
																	(xaAirInstFacts(addIns) == nil),
																	func() any {
																		return alAnd(
																			xaAirR2jtAttrsOkP(xaAirInstAttrs(addIns)),
																			func() any {
																				return alAnd(
																					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")),
																					func() any {
																						return alAnd(
																							alEqual(xaAirVOpArg1(nth(0, cas)), ivnm),
																							func() any {
																								return alAnd(
																									alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")),
																									func() any {
																										return alAnd(
																											xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas))),
																											func() any {
																												return alAnd(
																													(xaAirVOpArg1(nth(1, cas)) > 8),
																													func() any {
																														return alAnd(
																															(xaAirVOpArg1(nth(1, cas)) <= 1000000000),
																															func() any {
																																return alAnd(
																																	alEq(xaAirVOpTag(nth(0, htas)), alSym("var")),
																																	func() any {
																																		return alAnd(
																																			alEqual(xaAirVOpArg1(nth(0, htas)), cdnm),
																																			func() any {
																																				return alAnd(
																																					pairp(exAs),
																																					func() any {
																																						return alAnd(
																																							(alTail(exAs) == nil),
																																							func() any {
																																								return alAnd(
																																									alEq(xaAirVOpTag(alHead(exAs)), alSym("var")),
																																									func() any {
																																										return alAnd(
																																											alEqual(xaAirVOpArg1(alHead(exAs)), p0nm),
																																											func() any {
																																												return alAnd(
																																													alEq(xaAirVOpTag(nth(2, htas)), alSym("blk-ref")),
																																													func() any {
																																														return alAnd(
																																															alEqual(alGet(blkidx, xaAirVOpArg1(nth(2, htas))), lat),
																																															func() any {
																																																return alAnd(
																																																	xaAirR2uNoEsc(
																																																		blocks,
																																																		0,
																																																		nb,
																																																		alPut(alPut(map[any]any{}, b, true), lat, true),
																																																		alPut(alPut(alPut(map[any]any{}, p0nm, true), ivnm, true), cdnm, true),
																																																	),
																																																	func() any {
																																																		return alAnd(
																																																			alEqual(alStr(xaAirInstOp(stIns)), "l.storex"),
																																																			func() any {
																																																				return alAnd(
																																																					(xaListLen(stAs) == 6),
																																																					func() any {
																																																						return alAnd(
																																																							(xaAirInstAttrs(stIns) == nil),
																																																							func() any {
																																																								return alAnd(
																																																									(xaAirInstFacts(stIns) == nil),
																																																									func() any {
																																																										return alAnd(
																																																											alEq(xaAirVOpTag(nth(1, stAs)), alSym("var")),
																																																											func() any {
																																																												return alAnd(
																																																													alEqual(xaAirVOpArg1(nth(1, stAs)), p0nm),
																																																													func() any {
																																																														return alAnd(
																																																															alEq(xaAirVOpTag(nth(2, stAs)), alSym("var")),
																																																															func() any {
																																																																return alAnd(
																																																																	alEqual(xaAirVOpArg1(nth(2, stAs)), ivnm),
																																																																	func() any {
																																																																		return alAnd(
																																																																			alEqual(alStr(xaAirInstOp(addIns)), "l.add"),
																																																																			func() any {
																																																																				return alAnd(
																																																																					(xaListLen(addAs) == 2),
																																																																					func() any {
																																																																						return alAnd(
																																																																							alEq(xaAirVOpTag(nth(0, addAs)), alSym("var")),
																																																																							func() any {
																																																																								return alAnd(
																																																																									alEqual(xaAirVOpArg1(nth(0, addAs)), ivnm),
																																																																									func() any {
																																																																										return alAnd(
																																																																											alEq(xaAirVOpTag(nth(1, addAs)), alSym("var")),
																																																																											func() any {
																																																																												return alAnd(
																																																																													func() any {
																																																																														anm := xaAirVDstName(alHead(xaAirInstDsts(addIns)))
																																																																														locD := alPut(alPut(alPut(alPut(map[any]any{}, p0nm, true), ivnm, true), cdnm, true), anm, true)
																																																																														return alAnd(
																																																																															xaAirR2uNoEscOps([]any{nth(3, stAs), nth(4, stAs), nth(5, stAs), nth(1, addAs)}, locD),
																																																																															func() any {
																																																																																return xaAirR2uFactsCleanP(fn, blocks, locD)
																																																																															},
																																																																														)
																																																																													}(),
																																																																													func() any {
																																																																														return ((xaListLen(ltas) == 2) &&
																																																																															alEq(xaAirVOpTag(nth(0, ltas)), alSym("var")) &&
																																																																															alEqual(xaAirVOpArg1(nth(0, ltas)), p0nm) &&
																																																																															alEq(xaAirVOpTag(nth(1, ltas)), alSym("var")) &&
																																																																															alEqual(xaAirVOpArg1(nth(1, ltas)), xaAirVDstName(alHead(xaAirInstDsts(addIns)))))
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
				if alTruthy(ok) {
					return []any{b, pre, lat, xaAirVOpArg1(nth(1, cas)), xaAirVOpArg1(nth(1, addAs))}
				} else {
					return xaAirR2s2Find(fn, blocks, alWrap((b + 1)), nb, blkidx, predsM, idom, instTgts)
				}
			}
		}
	}
}

func xaAirOptR2Unroll2StridedFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 3) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			idom := nth(2, xaAirOptBlksPri(blocks, bi))
			predsM := xaAirR2uPreds(blocks, 0, nb, bi, map[any]any{})
			hit := xaAirR2s2Find(
				fn,
				blocks,
				1,
				nb,
				bi,
				predsM,
				idom,
				xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{}),
			)
			if (hit == nil) {
				return fn
			} else {
				hbid := nth(0, hit)
				pre := nth(1, hit)
				lat := nth(2, hit)
				lim := nth(3, hit)
				sv := nth(4, hit)
				hblk := alVecRef(blocks, hbid)
				hnm := alStr(xaAirBlkName(hblk))
				pblk := alVecRef(blocks, pre)
				ptm := xaAirBlkTerm(pblk)
				stAs := xaAirInstArgs(alVecRef(xaAirBlkInsts(alVecRef(blocks, lat)), 0))
				p0 := nth(0, xaAirBlkParams(hblk))
				pArgs := nth(2, alHead(xaAirTermArgs(ptm)))
				h4pNm := xaAirOptLoopFreshBlk(alCat(hnm, "_s4p"), "", 0, bi, map[any]any{})
				h4Nm := xaAirOptLoopFreshBlk(alCat(hnm, "_s4h"), "", 0, bi, alPut(map[any]any{}, h4pNm, true))
				b4Nm := xaAirOptLoopFreshBlk(
					alCat(hnm, "_s4b"),
					"",
					0,
					bi,
					alPut(alPut(map[any]any{}, h4pNm, true), h4Nm, true),
				)
				sm1 := xaAirOptLoopFreshBlk("_s4_m1", "", hbid, vt, map[any]any{})
				sg := xaAirOptLoopFreshBlk("_s4_g", "", hbid, vt, alPut(map[any]any{}, sm1, true))
				s2 := xaAirOptLoopFreshBlk("_s4_s2", "", hbid, vt, alPut(alPut(map[any]any{}, sm1, true), sg, true))
				s3 := xaAirOptLoopFreshBlk(
					"_s4_s3",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(map[any]any{}, sm1, true), sg, true), s2, true),
				)
				s4 := xaAirOptLoopFreshBlk(
					"_s4_s4",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(alPut(map[any]any{}, sm1, true), sg, true), s2, true), s3, true),
				)
				lm3 := xaAirOptLoopFreshBlk(
					"_s4_lm",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(alPut(alPut(map[any]any{}, sm1, true), sg, true), s2, true), s3, true), s4, true),
				)
				tk0 := alPut(alPut(alPut(alPut(alPut(alPut(map[any]any{}, sm1, true), sg, true), s2, true), s3, true), s4, true), lm3, true)
				p04 := xaAirOptLoopFreshBlk("_s4_v", "", hbid, vt, tk0)
				k0 := xaAirOptLoopFreshBlk("_s4_k0", "", hbid, vt, alPut(tk0, p04, true))
				c4 := xaAirOptLoopFreshBlk("_s4_c", "", hbid, vt, alPut(alPut(tk0, p04, true), k0, true))
				k1 := xaAirOptLoopFreshBlk(
					"_s4_k1",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(tk0, p04, true), k0, true), c4, true),
				)
				k2 := xaAirOptLoopFreshBlk(
					"_s4_k2",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(alPut(tk0, p04, true), k0, true), c4, true), k1, true),
				)
				k3 := xaAirOptLoopFreshBlk(
					"_s4_k3",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(alPut(alPut(tk0, p04, true), k0, true), c4, true), k1, true), k2, true),
				)
				k4 := xaAirOptLoopFreshBlk(
					"_s4_k4",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(alPut(alPut(alPut(tk0, p04, true), k0, true), c4, true), k1, true), k2, true), k3, true),
				)
				maxs := alShr(lim, 2)
				hEx := nth(1, xaAirTermArgs(xaAirBlkTerm(hblk)))
				ck0 := xaAirOptLoopFreshBlk(
					"_s4_ck",
					"",
					hbid,
					vt,
					alPut(alPut(alPut(alPut(alPut(alPut(alPut(tk0, p04, true), k0, true), c4, true), k1, true), k2, true), k3, true), k4, true),
				)
				chkNm := xaAirOptLoopFreshBlk(
					alCat(hnm, "_s4c"),
					"",
					0,
					bi,
					alPut(alPut(alPut(map[any]any{}, h4pNm, true), h4Nm, true), b4Nm, true),
				)
				pis := xaAirListToVec(
					xaAppendFast(
						reverse(xaAirOptGvnPrefix(xaAirBlkInsts(pblk), 0, alLen(xaAirBlkInsts(pblk)), nil)),
						[]any{
							xaAirMkInst(
								[]any{[]any{ck0, "b1"}},
								"l.gt",
								[]any{nth(1, pArgs), []any{alSym("imm-i"), lim}},
								nil,
								nil,
								nil,
							),
						},
					),
				)
				npblk := xaAirMkBlk(
					pre,
					xaAirBlkName(pblk),
					xaAirBlkParams(pblk),
					pis,
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), ck0},
							[]any{alSym("blk-ref"), xaAirVOpArg1(hEx), []any{nth(0, pArgs)}},
							[]any{alSym("blk-ref"), chkNm, nil},
						},
						xaAirTermSrc(ptm),
						nil,
					),
					xaAirBlkAttrs(pblk),
				)
				chkBlk := xaAirMkBlk(
					-1,
					chkNm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{sm1, "i64"}},
								"l.sub",
								[]any{[]any{alSym("var"), sv}, []any{alSym("imm-i"), 1}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{sg, "b1"}},
								"l.ult",
								[]any{[]any{alSym("var"), sm1}, []any{alSym("imm-i"), maxs}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), sg},
							[]any{alSym("blk-ref"), h4pNm, nil},
							[]any{alSym("blk-ref"), hnm, pArgs},
						},
						nil,
						nil,
					),
					nil,
				)
				h4pBlk := xaAirMkBlk(
					-1,
					h4pNm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{s2, "i64"}},
								"l.shl",
								[]any{[]any{alSym("var"), sv}, []any{alSym("imm-i"), 1}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{s3, "i64"}},
								"l.add",
								[]any{[]any{alSym("var"), s2}, []any{alSym("var"), sv}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{s4, "i64"}},
								"l.shl",
								[]any{[]any{alSym("var"), sv}, []any{alSym("imm-i"), 2}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{lm3, "i64"}},
								"l.sub",
								[]any{[]any{alSym("imm-i"), lim}, []any{alSym("var"), s3}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), h4Nm, pArgs}}, nil, nil),
					nil,
				)
				h4Blk := xaAirMkBlk(
					-1,
					h4Nm,
					[]any{alCons(p04, alTail(p0)), []any{k0, "i64", nil}},
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{c4, "b1"}},
								"l.gt",
								[]any{[]any{alSym("var"), k0}, []any{alSym("var"), lm3}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), c4},
							[]any{alSym("blk-ref"), hnm, []any{[]any{alSym("var"), p04}, []any{alSym("var"), k0}}},
							[]any{alSym("blk-ref"), b4Nm, nil},
						},
						nil,
						nil,
					),
					[]any{"loop-header"},
				)
				b4Blk := xaAirMkBlk(
					-1,
					b4Nm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									nth(0, stAs),
									[]any{alSym("var"), p04},
									[]any{alSym("var"), k0},
									nth(3, stAs),
									nth(4, stAs),
									nth(5, stAs),
								},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{k1, "i64"}},
								"l.add",
								[]any{[]any{alSym("var"), k0}, []any{alSym("var"), sv}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									nth(0, stAs),
									[]any{alSym("var"), p04},
									[]any{alSym("var"), k1},
									nth(3, stAs),
									nth(4, stAs),
									nth(5, stAs),
								},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{k2, "i64"}},
								"l.add",
								[]any{[]any{alSym("var"), k0}, []any{alSym("var"), s2}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									nth(0, stAs),
									[]any{alSym("var"), p04},
									[]any{alSym("var"), k2},
									nth(3, stAs),
									nth(4, stAs),
									nth(5, stAs),
								},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{k3, "i64"}},
								"l.add",
								[]any{[]any{alSym("var"), k0}, []any{alSym("var"), s3}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									nth(0, stAs),
									[]any{alSym("var"), p04},
									[]any{alSym("var"), k3},
									nth(3, stAs),
									nth(4, stAs),
									nth(5, stAs),
								},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{k4, "i64"}},
								"l.add",
								[]any{[]any{alSym("var"), k0}, []any{alSym("var"), s4}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), h4Nm, []any{[]any{alSym("var"), p04}, []any{alSym("var"), k4}}}},
						nil,
						nil,
					),
					nil,
				)
				blks1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, pre, npblk), nil)
				return xaAirOptRebuildFn(
					fn,
					xaAirOptLAppendBlks(blks1, 0, nb, []any{chkBlk, h4pBlk, h4Blk, b4Blk}, nil),
				)
			}
		}
	}
}

// W2B-1: Store-Seeded Bottom-Up 2-Lane `(vec f64 2)` SLP Vectorizer (zero false cross-field pairings).
// Step 1: Collect adjacent `f64` store seeds `(base, d) + (base, d+8)` and walk backwards through isomorphic
// `l.fadd`/`l.fsub`/`l.fmul` trees to exact `(base, o) + (base, o+8)` load pairs (`want-ld`: `p0|p1 -> t`).
// Step 2: Run the O(N) forward emitter ONLY on load pairs in `want-ld` (guaranteeing exact `(x,y)` & `(vx,vy)` pairing!).
// local
func xaAirR2vStoreSeeds(insts []any, i int64, n int64, acc any) any {
	if (alWrap((i + 1)) >= n) {
		return acc
	} else {
		i0 := alVecRef(insts, i)
		i1 := alVecRef(insts, alWrap((i + 1)))
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		ok := alAnd(
			alEqual(alStr(xaAirInstOp(i0)), "l.store"),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirInstOp(i1)), "l.store"),
					func() any {
						return alAnd(
							(xaListLen(a0) == 4),
							func() any {
								return alAnd(
									(xaListLen(a1) == 4),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(nth(0, a0)), alSym("imm-type")),
											func() any {
												return alAnd(
													alEqual(alStr(xaAirVOpArg1(nth(0, a0))), "f64"),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(nth(0, a1)), alSym("imm-type")),
															func() any {
																return alAnd(
																	alEqual(alStr(xaAirVOpArg1(nth(0, a1))), "f64"),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")),
																			func() any {
																				return alAnd(
																					alEq(xaAirVOpTag(nth(1, a1)), alSym("var")),
																					func() any {
																						return alAnd(
																							alEqual(xaAirVOpArg1(nth(1, a0)), xaAirVOpArg1(nth(1, a1))),
																							func() any {
																								return alAnd(
																									alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")),
																									func() any {
																										return alAnd(
																											alEq(xaAirVOpTag(nth(2, a1)), alSym("imm-i")),
																											func() any {
																												return alAnd(
																													xaAirS3FixnumP(xaAirVOpArg1(nth(2, a0))),
																													func() any {
																														return alAnd(
																															xaAirS3FixnumP(xaAirVOpArg1(nth(2, a1))),
																															func() any {
																																return ((alWrap((xaAirVOpArg1(nth(2, a0)) + 8)) == xaAirVOpArg1(nth(2, a1))) &&
																																	(xaAirInstAttrs(i0) == nil) &&
																																	(xaAirInstAttrs(i1) == nil) &&
																																	(xaAirInstFacts(i0) == nil) &&
																																	(xaAirInstFacts(i1) == nil) &&
																																	alEq(xaAirVOpTag(nth(3, a0)), alSym("var")) &&
																																	alEq(xaAirVOpTag(nth(3, a1)), alSym("var")))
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
		if alTruthy(ok) {
			return xaAirR2vStoreSeeds(
				insts,
				alWrap((i + 2)),
				n,
				alCons(alCons(xaAirVOpArg1(nth(3, a0)), xaAirVOpArg1(nth(3, a1))), acc),
			)
		} else {
			return xaAirR2vStoreSeeds(insts, alWrap((i + 1)), n, acc)
		}
	}
}

// local
func xaAirR2vWantWalk(wl any, defM any, posM any, seen any, wantLd any, wantBin any, fuel int64) any {
	if ((wl == nil) || (fuel <= 0)) {
		return alCons(wantLd, wantBin)
	} else {
		pr := alHead(wl)
		a := alHead(pr)
		b := alTail(pr)
		pk := alCat(a, alCat("|", b))
		if (alEqual(a, b) || alHas(seen, pk)) {
			return xaAirR2vWantWalk(alTail(wl), defM, posM, seen, wantLd, wantBin, fuel)
		} else {
			seen1 := alPut(seen, pk, true)
			ia := alGet(defM, a)
			ib := alGet(defM, b)
			if ((ia == nil) || (ib == nil)) {
				return xaAirR2vWantWalk(alTail(wl), defM, posM, seen1, wantLd, wantBin, alWrap((fuel - 1)))
			} else {
				oa := alStr(xaAirInstOp(ia))
				ob := alStr(xaAirInstOp(ib))
				aa := xaAirInstArgs(ia)
				ab := xaAirInstArgs(ib)
				pa := alGet(posM, a)
				pb := alGet(posM, b)
				if (alEqual(oa, "l.load") &&
					alEqual(ob, "l.load") &&
					(xaListLen(aa) == 3) &&
					(xaListLen(ab) == 3) &&
					(xaAirInstAttrs(ia) == nil) &&
					(xaAirInstAttrs(ib) == nil) &&
					(xaAirInstFacts(ia) == nil) &&
					(xaAirInstFacts(ib) == nil) &&
					alEq(xaAirVOpTag(nth(0, aa)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, aa))), "f64") &&
					alEq(xaAirVOpTag(nth(0, ab)), alSym("imm-type")) &&
					alEqual(alStr(xaAirVOpArg1(nth(0, ab))), "f64") &&
					alEq(xaAirVOpTag(nth(1, aa)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, ab)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, aa)), xaAirVOpArg1(nth(1, ab))) &&
					alEq(xaAirVOpTag(nth(2, aa)), alSym("imm-i")) &&
					alEq(xaAirVOpTag(nth(2, ab)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, aa)))) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, ab)))) &&
					(alWrap((xaAirVOpArg1(nth(2, aa)) + 8)) == xaAirVOpArg1(nth(2, ab)))) {
					return xaAirR2vWantWalk(
						alTail(wl),
						defM,
						posM,
						seen1,
						alPut(wantLd, pk, alCons(a, b)),
						wantBin,
						alWrap((fuel - 1)),
					)
				} else if ((!(pa == nil)) &&
					(!(pb == nil)) &&
					(pa < pb) &&
					(xaAirInstAttrs(ia) == nil) &&
					(xaAirInstAttrs(ib) == nil) &&
					(xaAirInstFacts(ia) == nil) &&
					(xaAirInstFacts(ib) == nil) &&
					alEqual(oa, ob) &&
					(!(xaAirR2vFop(oa) == nil)) &&
					(xaListLen(aa) == 2) &&
					(xaListLen(ab) == 2) &&
					alEq(xaAirVOpTag(nth(0, aa)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(0, ab)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, aa)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, ab)), alSym("var"))) {
					wb1 := alPut(wantBin, a, []any{
						b,
						oa,
						xaAirVOpArg1(nth(0, aa)),
						xaAirVOpArg1(nth(1, aa)),
						xaAirVOpArg1(nth(0, ab)),
						xaAirVOpArg1(nth(1, ab)),
					})
					return xaAirR2vWantWalk(
						alCons(alCons(xaAirVOpArg1(nth(0, aa)), xaAirVOpArg1(nth(0, ab))), alCons(alCons(xaAirVOpArg1(nth(1, aa)), xaAirVOpArg1(nth(1, ab))), alTail(wl))),
						defM,
						posM,
						seen1,
						wantLd,
						wb1,
						alWrap((fuel - 1)),
					)
				} else {
					return xaAirR2vWantWalk(alTail(wl), defM, posM, seen1, wantLd, wantBin, alWrap((fuel - 1)))
				}
			}
		}
	}
}

// Resolve paired operand `(a, b)` into `'vec` or `'sca` (broadcast) when BOTH are already ready in `lane-m` / `def-before`.
// local
func xaAirR2vPairReady(a any, b any, laneM any, pairM any) any {
	if alEqual(a, b) {
		return alCons(alSym("sca"), a)
	} else if (!(alGet(pairM, alCat(a, alCat("|", b))) == nil)) {
		return alCons(alSym("vec"), alGet(pairM, alCat(a, alCat("|", b))))
	} else {
		la := alGet(laneM, a)
		lb := alGet(laneM, b)
		if ((!(la == nil)) &&
			(!(lb == nil)) &&
			alEqual(nth(0, la), nth(0, lb)) &&
			(nth(1, la) == 0) &&
			(nth(1, lb) == 1)) {
			return alCons(alSym("vec"), nth(0, la))
		} else {
			return nil
		}
	}
}

// local
func xaAirR2vV2ty() any {
	return []any{alSym("vec"), "f64", 2}
}

// local
func xaAirR2vFop(op any) any {
	if alEqual(op, "l.fadd") {
		return "v.add"
	} else if alEqual(op, "l.fsub") {
		return "v.sub"
	} else if alEqual(op, "l.fmul") {
		return "v.mul"
	} else {
		return nil
	}
}

// local
func xaAirR2vLkey(opnd any, laneM any, wantLane int64) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(opnd)
		le := alGet(laneM, vn)
		if ((!(le == nil)) && (nth(1, le) == wantLane)) {
			return alCons(alSym("vec"), nth(0, le))
		} else {
			return alCons(alSym("sca"), vn)
		}
	}
}

// local
func xaAirR2vEmitVecOp(opndK any, v2ty any, pfx any, vt any, taken any, acc any) any {
	if alEq(alHead(opndK), alSym("vec")) {
		return []any{[]any{alSym("var"), alTail(opndK)}, acc, taken}
	} else {
		bnm := xaAirOptLoopFreshBlk(pfx, "_bc", 0, vt, taken)
		bins := xaAirMkInst(
			[]any{[]any{bnm, v2ty}},
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), v2ty}, []any{alSym("var"), alTail(opndK)}},
			nil,
			nil,
			nil,
		)
		return []any{[]any{alSym("var"), bnm}, alCons(bins, acc), alPut(taken, bnm, true)}
	}
}

// local
func xaAirR2vBlkLoop(insts []any, i int64, n int64, p0M any, p1M any, wantBin any, vt any, taken any, laneM any, pairM any, skipB any, binM any, pendSt any, fwdM any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(func() any { if (pendSt == nil) { return acc }; return alCons(nth(3, pendSt), acc) }())) }; return insts }(),
			taken,
			subM,
			chg,
		}
	} else {
		insRaw := alVecRef(insts, i)
		ins0 := func() any {
			if (alLen(fwdM) == 0) {
				return insRaw
			} else {
				return xaAirMkInst(
					xaAirInstDsts(insRaw),
					xaAirInstOp(insRaw),
					xaAirOptSubstOps(xaAirInstArgs(insRaw), fwdM, nil),
					xaAirInstFacts(insRaw),
					xaAirInstSrc(insRaw),
					xaAirInstAttrs(insRaw),
				)
			}
		}()
		op := alStr(xaAirInstOp(ins0))
		as := xaAirInstArgs(ins0)
		ds := xaAirInstDsts(ins0)
		one := (pairp(ds) && (alTail(ds) == nil))
		dnm := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		v2ty := xaAirR2vV2ty()
		if ((!(pendSt == nil)) &&
			alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins0) == nil) &&
			(xaAirInstFacts(ins0) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "f64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), nth(0, pendSt)) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), alWrap((nth(1, pendSt) + 8))) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("var")) &&
			alTruthy(func() any {
				blim := xaAirR2vF64LimScan(xaAirVValFacts(nth(0, pendSt), vt), -1, nil)
				return ((blim > 0) && (nth(1, pendSt) >= 11) && (alWrap((nth(1, pendSt) + 16)) <= blim))
			}()) &&
			(!(alGet(pairM, alCat(nth(2, pendSt), alCat("|", xaAirVOpArg1(nth(3, as))))) == nil))) {
			vv := alGet(pairM, alCat(nth(2, pendSt), alCat("|", xaAirVOpArg1(nth(3, as)))))
			vst := xaAirMkInst(
				nil,
				"v.store",
				[]any{
					[]any{alSym("imm-type"), v2ty},
					nth(1, as),
					[]any{alSym("imm-i"), nth(1, pendSt)},
					[]any{alSym("var"), vv},
				},
				nil,
				nil,
				nil,
			)
			return xaAirR2vBlkLoop(
				insts,
				alWrap((i + 1)),
				n,
				p0M,
				p1M,
				wantBin,
				vt,
				taken,
				laneM,
				pairM,
				skipB,
				binM,
				nil,
				fwdM,
				subM,
				alCons(vst, acc),
				true,
			)
		} else if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins0) == nil) &&
			(xaAirInstFacts(ins0) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "f64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
			(xaAirVOpArg1(nth(2, as)) >= 0) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("var"))) {
			acc1 := func() any { if (pendSt == nil) { return acc }; return alCons(nth(3, pendSt), acc) }()
			return xaAirR2vBlkLoop(
				insts,
				alWrap((i + 1)),
				n,
				p0M,
				p1M,
				wantBin,
				vt,
				taken,
				laneM,
				pairM,
				skipB,
				binM,
				[]any{xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)), xaAirVOpArg1(nth(3, as)), ins0},
				fwdM,
				subM,
				acc1,
				chg,
			)
		} else if (!(pendSt == nil)) {
			return xaAirR2vBlkLoop(
				insts,
				i,
				n,
				p0M,
				p1M,
				wantBin,
				vt,
				taken,
				laneM,
				pairM,
				skipB,
				binM,
				nil,
				fwdM,
				subM,
				alCons(nth(3, pendSt), acc),
				chg,
			)
		} else if (alTruthy(one) && alEqual(op, "l.load") && alHas(p0M, dnm)) {
			p1 := alGet(p0M, dnm)
			vnm := xaAirOptLoopFreshBlk("_slp_ld", "", i, vt, taken)
			vld := xaAirMkInst(
				[]any{[]any{vnm, v2ty}},
				"v.load",
				[]any{[]any{alSym("imm-type"), v2ty}, nth(1, as), nth(2, as)},
				nil,
				nil,
				nil,
			)
			e0 := xaAirOptLoopFreshBlk("_slp_e0_", "", i, vt, alPut(taken, vnm, true))
			e1 := xaAirOptLoopFreshBlk("_slp_e1_", "", i, vt, alPut(alPut(taken, vnm, true), e0, true))
			ex0 := xaAirMkInst(
				[]any{[]any{e0, "f64"}},
				"v.extract",
				[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vnm}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			)
			ex1 := xaAirMkInst(
				[]any{[]any{e1, "f64"}},
				"v.extract",
				[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vnm}, []any{alSym("imm-i"), 1}},
				nil,
				nil,
				nil,
			)
			lm1 := alPut(alPut(alPut(alPut(laneM, dnm, []any{vnm, 0}), p1, []any{vnm, 1}), e0, []any{vnm, 0}), e1, []any{vnm, 1})
			pm1 := alPut(alPut(pairM, alCat(dnm, alCat("|", p1)), vnm), alCat(e0, alCat("|", e1)), vnm)
			tk1 := alPut(alPut(alPut(taken, vnm, true), e0, true), e1, true)
			fm1 := alPut(alPut(fwdM, dnm, []any{alSym("var"), e0}), p1, []any{alSym("var"), e1})
			sm1 := alPut(alPut(subM, dnm, []any{alSym("var"), e0}), p1, []any{alSym("var"), e1})
			return xaAirR2vBlkLoop(
				insts,
				alWrap((i + 1)),
				n,
				p0M,
				p1M,
				wantBin,
				vt,
				tk1,
				lm1,
				pm1,
				skipB,
				binM,
				nil,
				fm1,
				sm1,
				alCons(ex1, alCons(ex0, alCons(vld, acc))),
				true,
			)
		} else if (alTruthy(one) && ((alEqual(op, "l.load") && alHas(p1M, dnm)) || alHas(skipB, dnm))) {
			return xaAirR2vBlkLoop(
				insts,
				alWrap((i + 1)),
				n,
				p0M,
				p1M,
				wantBin,
				vt,
				taken,
				laneM,
				pairM,
				skipB,
				binM,
				nil,
				fwdM,
				subM,
				acc,
				true,
			)
		} else if (alTruthy(one) &&
			alHas(wantBin, dnm) &&
			alTruthy(func() any {
				wb := alGet(wantBin, dnm)
				ra := xaAirR2vPairReady(nth(2, wb), nth(4, wb), laneM, pairM)
				rb := xaAirR2vPairReady(nth(3, wb), nth(5, wb), laneM, pairM)
				return ((!(ra == nil)) &&
					(!(rb == nil)) &&
					(alEq(alHead(ra), alSym("vec")) || alEq(alHead(rb), alSym("vec"))))
			}())) {
			wb := alGet(wantBin, dnm)
			bnm := nth(0, wb)
			bop := nth(1, wb)
			ra := xaAirR2vPairReady(nth(2, wb), nth(4, wb), laneM, pairM)
			rb := xaAirR2vPairReady(nth(3, wb), nth(5, wb), laneM, pairM)
			ea := xaAirR2vEmitVecOp(ra, v2ty, alCat("_slp_a", alStr(i)), vt, taken, acc)
			eb := xaAirR2vEmitVecOp(rb, v2ty, alCat("_slp_b", alStr(i)), vt, nth(2, ea), nth(1, ea))
			vnm := xaAirOptLoopFreshBlk("_slp_v", "", i, vt, nth(2, eb))
			vins := xaAirMkInst(
				[]any{[]any{vnm, v2ty}},
				xaAirR2vFop(bop),
				[]any{nth(0, ea), nth(0, eb)},
				nil,
				nil,
				nil,
			)
			e0 := xaAirOptLoopFreshBlk("_slp_x0_", "", i, vt, alPut(nth(2, eb), vnm, true))
			e1 := xaAirOptLoopFreshBlk("_slp_x1_", "", i, vt, alPut(alPut(nth(2, eb), vnm, true), e0, true))
			ex0 := xaAirMkInst(
				[]any{[]any{e0, "f64"}},
				"v.extract",
				[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vnm}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			)
			ex1 := xaAirMkInst(
				[]any{[]any{e1, "f64"}},
				"v.extract",
				[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vnm}, []any{alSym("imm-i"), 1}},
				nil,
				nil,
				nil,
			)
			tk1 := alPut(alPut(alPut(nth(2, eb), vnm, true), e0, true), e1, true)
			lm1 := alPut(alPut(alPut(alPut(laneM, dnm, []any{vnm, 0}), bnm, []any{vnm, 1}), e0, []any{vnm, 0}), e1, []any{vnm, 1})
			pm1 := alPut(alPut(pairM, alCat(dnm, alCat("|", bnm)), vnm), alCat(e0, alCat("|", e1)), vnm)
			fm1 := alPut(alPut(fwdM, dnm, []any{alSym("var"), e0}), bnm, []any{alSym("var"), e1})
			sm1 := alPut(alPut(subM, dnm, []any{alSym("var"), e0}), bnm, []any{alSym("var"), e1})
			return xaAirR2vBlkLoop(
				insts,
				alWrap((i + 1)),
				n,
				p0M,
				p1M,
				wantBin,
				vt,
				tk1,
				lm1,
				pm1,
				alPut(skipB, bnm, true),
				binM,
				nil,
				fm1,
				sm1,
				alCons(ex1, alCons(ex0, alCons(vins, nth(1, eb)))),
				true,
			)
		} else if (alTruthy(one) &&
			(!(xaAirR2vFop(op) == nil)) &&
			(xaListLen(as) == 2) &&
			(xaAirInstAttrs(ins0) == nil) &&
			(xaAirInstFacts(ins0) == nil)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			k0a := xaAirR2vLkey(a0, laneM, 0)
			k0b := xaAirR2vLkey(a1, laneM, 0)
			k1a := xaAirR2vLkey(a0, laneM, 1)
			k1b := xaAirR2vLkey(a1, laneM, 1)
			hasV0 := ((!(k0a == nil)) &&
				(!(k0b == nil)) &&
				(alEq(alHead(k0a), alSym("vec")) || alEq(alHead(k0b), alSym("vec"))))
			hasV1 := ((!(k1a == nil)) &&
				(!(k1b == nil)) &&
				(alEq(alHead(k1a), alSym("vec")) || alEq(alHead(k1b), alSym("vec"))))
			bkey1 := func() any { if alTruthy(hasV1) { return alCat(op, alCat(":", alCat(alStr(alHead(k1a)), alCat(":", alCat(alTail(k1a), alCat("|", alCat(alStr(alHead(k1b)), alCat(":", alTail(k1b))))))))) }; return nil }()
			hit0 := func() any { if (bkey1 == nil) { return nil }; return alGet(binM, bkey1) }()
			if (!(hit0 == nil)) {
				ea := xaAirR2vEmitVecOp(k1a, v2ty, alCat("_slp_a", alStr(i)), vt, taken, acc)
				eb := xaAirR2vEmitVecOp(k1b, v2ty, alCat("_slp_b", alStr(i)), vt, nth(2, ea), nth(1, ea))
				vnm := xaAirOptLoopFreshBlk("_slp_v", "", i, vt, nth(2, eb))
				vins := xaAirMkInst(
					[]any{[]any{vnm, v2ty}},
					xaAirR2vFop(op),
					[]any{nth(0, ea), nth(0, eb)},
					nil,
					nil,
					nil,
				)
				e0 := xaAirOptLoopFreshBlk("_slp_x0_", "", i, vt, alPut(nth(2, eb), vnm, true))
				e1 := xaAirOptLoopFreshBlk("_slp_x1_", "", i, vt, alPut(alPut(nth(2, eb), vnm, true), e0, true))
				ex0 := xaAirMkInst(
					[]any{[]any{e0, "f64"}},
					"v.extract",
					[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vnm}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				)
				ex1 := xaAirMkInst(
					[]any{[]any{e1, "f64"}},
					"v.extract",
					[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), vnm}, []any{alSym("imm-i"), 1}},
					nil,
					nil,
					nil,
				)
				tk1 := alPut(alPut(alPut(nth(2, eb), vnm, true), e0, true), e1, true)
				lm1 := alPut(alPut(alPut(alPut(laneM, hit0, []any{vnm, 0}), dnm, []any{vnm, 1}), e0, []any{vnm, 0}), e1, []any{vnm, 1})
				pm1 := alPut(alPut(pairM, alCat(hit0, alCat("|", dnm)), vnm), alCat(e0, alCat("|", e1)), vnm)
				fm1 := alPut(alPut(fwdM, hit0, []any{alSym("var"), e0}), dnm, []any{alSym("var"), e1})
				sm1 := alPut(subM, dnm, []any{alSym("var"), e1})
				return xaAirR2vBlkLoop(
					insts,
					alWrap((i + 1)),
					n,
					p0M,
					p1M,
					wantBin,
					vt,
					tk1,
					lm1,
					pm1,
					skipB,
					alDel(binM, bkey1),
					nil,
					fm1,
					sm1,
					alCons(ex1, alCons(ex0, alCons(vins, nth(1, eb)))),
					true,
				)
			} else if alTruthy(hasV0) {
				bkey0 := alCat(op, alCat(":", alCat(alStr(alHead(k0a)), alCat(":", alCat(alTail(k0a), alCat("|", alCat(alStr(alHead(k0b)), alCat(":", alTail(k0b)))))))))
				return xaAirR2vBlkLoop(
					insts,
					alWrap((i + 1)),
					n,
					p0M,
					p1M,
					wantBin,
					vt,
					taken,
					laneM,
					pairM,
					skipB,
					alPut(binM, bkey0, dnm),
					nil,
					fwdM,
					subM,
					alCons(ins0, acc),
					chg,
				)
			} else {
				return xaAirR2vBlkLoop(
					insts,
					alWrap((i + 1)),
					n,
					p0M,
					p1M,
					wantBin,
					vt,
					taken,
					laneM,
					pairM,
					skipB,
					binM,
					nil,
					fwdM,
					subM,
					alCons(ins0, acc),
					chg,
				)
			}
		} else {
			return xaAirR2vBlkLoop(
				insts,
				alWrap((i + 1)),
				n,
				p0M,
				p1M,
				wantBin,
				vt,
				taken,
				laneM,
				pairM,
				skipB,
				binM,
				nil,
				fwdM,
				subM,
				alCons(ins0, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR2vBlks(blocks []any, b int64, nb int64, vt any, taken any, subM any, acc any, chg any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), subM, chg}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		ni := alLen(iv)
		seeds := func() any { if (ni >= 8) { return xaAirR2vStoreSeeds(iv, 0, ni, nil) }; return nil }()
		dp := func() any { if (seeds == nil) { return nil }; return xaAirR2vDefPos(iv, 0, ni, map[any]any{}, map[any]any{}) }()
		wr := func() any {
			if (dp == nil) {
				return nil
			} else {
				return xaAirR2vWantWalk(
					seeds,
					alHead(dp),
					alTail(dp),
					map[any]any{},
					map[any]any{},
					map[any]any{},
					256,
				)
			}
		}()
		wantLd := func() any { if (wr == nil) { return nil }; return alHead(wr) }()
		wantBin := func() any { if (wr == nil) { return nil }; return alTail(wr) }()
		ldms := func() any { if ((!(wantLd == nil)) && (alLen(wantLd) > 0)) { return xaAirR2vBuildLdMaps(mapKeys(wantLd), wantLd, alTail(dp), iv, vt, map[any]any{}, map[any]any{}) }; return nil }()
		r := func() any {
			if ((!(ldms == nil)) && (alLen(alHead(ldms)) > 0)) {
				return xaAirR2vBlkLoop(
					iv,
					0,
					ni,
					alHead(ldms),
					alTail(ldms),
					wantBin,
					vt,
					taken,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nil,
					map[any]any{},
					map[any]any{},
					nil,
					nil,
				)
			} else {
				return []any{iv, taken, map[any]any{}, nil}
			}
		}()
		nblk := func() any {
			if alTruthy(nth(3, r)) {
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
		sm1 := func() any { if (alLen(nth(2, r)) == 0) { return subM }; return xaAirR2mMergeMap(mapKeys(nth(2, r)), nth(2, r), subM) }()
		return xaAirR2vBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			vt,
			nth(1, r),
			sm1,
			alCons(nblk, acc),
			alOr(chg, func() any { return nth(3, r) }),
		)
	}
}

func xaAirOptR2Slp2Fn(fn any) any {
	as := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(as, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(as, "no-loop-vec"))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		r := xaAirR2vBlks(blocks, 0, nb, xaAirFnValtbl(fn), map[any]any{}, map[any]any{}, nil, nil)
		if (!(alTruthy(nth(2, r)))) {
			return fn
		} else {
			blks1 := nth(0, r)
			sm := nth(1, r)
			if ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, sm))))) {
				return fn
			} else {
				blks2 := func() any { if (alLen(sm) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, nb, sm, nil) }()
				return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, blks2))
			}
		}
	}
}

// Record derived-bound (`ubv:`/`ub8v:`) and dominating `ult` (`ul:`/`um:`) facts along one branch edge in dom-prop `ptr-m`.
func xaAirOptDpRelEdge(cinfo any, pol any, ptrM any, srng any) any {
	if (!pairp(cinfo)) {
		return ptrM
	} else {
		op0 := alHead(cinfo)
		op := func() any { if alTruthy(pol) { return op0 }; return xaAirOptLDpNegCmp(op0) }()
		a := nth(1, cinfo)
		b := nth(2, cinfo)
		if (alEqual(op, "l.ult") &&
			alEq(xaAirVOpTag(a), alSym("var")) &&
			alEq(xaAirVOpTag(b), alSym("var"))) {
			ia := xaAirVOpArg1(a)
			lb := xaAirVOpArg1(b)
			p1 := alPut(ptrM, alCat("ul:", alCat(ia, alCat(":", lb))), true)
			ak := alGet(ptrM, alCat("ak:", ia))
			br := func() any { if (ak == nil) { return nil }; return alGet(srng, alHead(ak)) }()
			if ((!(ak == nil)) &&
				pairp(br) &&
				(!(alHead(br) == nil)) &&
				(alHead(br) >= 0) &&
				(!(alTail(br) == nil)) &&
				(alTail(br) <= 4611686018427387903)) {
				mk := alCat("um:", alCat(alHead(ak), alCat(":", lb)))
				old := alGet(p1, mk)
				p2 := alPut(p1, alCat("ul:", alCat(alHead(ak), alCat(":", lb))), true)
				if (numberp(old) && (old >= alTail(ak))) {
					return p2
				} else {
					return alPut(p2, mk, alTail(ak))
				}
			} else {
				return p1
			}
		} else if (alEqual(op, "l.le") || alEqual(op, "l.lt") || alEqual(op, "l.ge") || alEqual(op, "l.gt")) {
			sw := (alEqual(op, "l.ge") || alEqual(op, "l.gt"))
			loOp := func() any { if alTruthy(sw) { return b }; return a }()
			hiOp := func() any { if alTruthy(sw) { return a }; return b }()
			stP := (alEqual(op, "l.lt") || alEqual(op, "l.gt"))
			if (!(alEq(xaAirVOpTag(loOp), alSym("var")) && alEq(xaAirVOpTag(hiOp), alSym("var")))) {
				return ptrM
			} else {
				an := xaAirVOpArg1(loOp)
				bn := xaAirVOpArg1(hiOp)
				ra := alGet(srng, an)
				if (!(pairp(ra) && (!(alHead(ra) == nil)) && (alHead(ra) >= 0))) {
					return ptrM
				} else {
					b8 := alGet(ptrM, alCat("lb8:", bn))
					bu := alGet(ptrM, alCat("lb:", bn))
					if (pairp(b8) &&
						(alWrap((alTail(b8) + func() any { if alTruthy(stP) { return 1 }; return 0 }())) >= 1)) {
						return alPut(ptrM, alCat("ub8v:", an), alCons(alHead(b8), alWrap((alTail(b8) + func() any { if alTruthy(stP) { return 1 }; return 0 }()))))
					} else if (pairp(bu) &&
						(alWrap((alTail(bu) + func() any { if alTruthy(stP) { return 1 }; return 0 }())) >= 1)) {
						return alPut(ptrM, alCat("ubv:", an), alCons(alHead(bu), alWrap((alTail(bu) + func() any { if alTruthy(stP) { return 1 }; return 0 }()))))
					} else {
						return ptrM
					}
				}
			}
		} else {
			return ptrM
		}
	}
}

// True when `iv[i..end-1]` consists exclusively of strictly pure, non-trapping scalar instructions.
// local
func xaAirR2tcPurePrefixP(iv []any, i int64, end int64) any {
	if (i >= end) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "l.val.bits") ||
			alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.ge") ||
			alEqual(op, "l.add") ||
			alEqual(op, "l.sub") ||
			alEqual(op, "l.bitcast") ||
			alEqual(op, "h.const")) {
			return xaAirR2tcPurePrefixP(iv, alWrap((i + 1)), end)
		} else {
			return nil
		}
	}
}

// True when every operand in `ops` is an immediate or a direct `(var p)` belonging to entry parameter set `pset`.
// local
func xaAirR2tcArgsInParamsP(ops any, pset any) any {
	if (ops == nil) {
		return true
	} else {
		tg := xaAirVOpTag(alHead(ops))
		if (alEq(tg, alSym("imm-i")) ||
			alEq(tg, alSym("imm-f")) ||
			alEq(tg, alSym("imm-nil")) ||
			alEq(tg, alSym("imm-t")) ||
			alEq(tg, alSym("imm-sym")) ||
			(alEq(tg, alSym("var")) && alHas(pset, xaAirVOpArg1(alHead(ops))))) {
			return xaAirR2tcArgsInParamsP(alTail(ops), pset)
		} else {
			return nil
		}
	}
}

// Match a self-recursive function whose entry block has a strictly pure prefix ending in `br (l.eq (l.val.bits p_k) K) base rec`
// where `base` is empty and ends in `tailcall`/`tailcall.u` using ONLY entry parameters or immediates.
// local
func xaAirR2tcMatch(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	bi := xaAirFnBlkidx(fn)
	if ((nb < 3) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wproof-body"))) {
		return nil
	} else {
		b0 := alVecRef(blocks, 0)
		iv0 := xaAirBlkInsts(b0)
		n0 := alLen(iv0)
		tm0 := xaAirBlkTerm(b0)
		if ((tm0 == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm0)), "br"))) ||
			(!(xaAirTermAttrs(tm0) == nil)) ||
			(n0 < 2) ||
			(n0 > 4) ||
			(!(alTruthy(xaAirR2tcPurePrefixP(iv0, 0, alWrap((n0 - 1))))))) {
			return nil
		} else {
			ci := alVecRef(iv0, alWrap((n0 - 1)))
			cop := alStr(xaAirInstOp(ci))
			cas := xaAirInstArgs(ci)
			tas := xaAirTermArgs(tm0)
			ok := alAnd(
				alEqual(cop, "l.eq"),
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
											return alAnd(
												xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas))),
												func() any {
													return ((xaListLen(tas) >= 3) &&
														alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
														alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(xaAirInstDsts(ci)))) &&
														alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
														(nth(2, nth(1, tas)) == nil))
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
			bid := func() any { if alTruthy(ok) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
			bb := func() any { if (bid == nil) { return nil }; return alVecRef(blocks, bid) }()
			tmb := func() any { if (bb == nil) { return nil }; return xaAirBlkTerm(bb) }()
			tcop := func() any { if (tmb == nil) { return "" }; return alStr(xaAirTermOp(tmb)) }()
			pset := xaAirOptLoopDset(xaAirBlkParams(b0), map[any]any{})
			tcOk := alAnd(
				(!(bb == nil)),
				func() any {
					return alAnd(
						(alLen(xaAirBlkInsts(bb)) == 0),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bb), "handler")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bb), "loop-header")))),
										func() any {
											return alAnd(
												(alEqual(tcop, "tailcall") || alEqual(tcop, "tailcall.u")),
												func() any {
													return alAnd(
														pairp(xaAirTermArgs(tmb)),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(alHead(xaAirTermArgs(tmb))), alSym("imm-sym")),
																func() any {
																	return alAnd(
																		(!(alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tmb)))), alStr(xaAirFnName(fn))))),
																		func() any {
																			return xaAirR2tcArgsInParamsP(alTail(xaAirTermArgs(tmb)), pset)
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
			pidx := func() any { if alTruthy(tcOk) { return xaAirR2rlParamOf(xaAirVOpArg1(nth(0, cas)), xaAirBlkParams(b0), iv0, iv0, 0) }; return -1 }()
			if (pidx < 0) {
				return nil
			} else {
				return []any{
					pidx,
					xaAirVOpArg1(nth(1, cas)),
					xaAirTermArgs(tmb),
					xaAirTermAttrs(tmb),
					bid,
					func() any { if alEqual(tcop, "tailcall.u") { return "call.u" }; return "call" }(),
				}
			}
		}
	}
}

// local
func xaAirR2tcFindCall(blocks []any, b int64, nb int64, fname any, np int64, nret int64, skipB int64, instTgts any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		if ((b == skipB) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
			alHas(instTgts, alStr(xaAirBlkName(blk))) ||
			(!(alTruthy(xaAirR2rlNoRegP(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk))))))) {
			return xaAirR2tcFindCall(blocks, alWrap((b + 1)), nb, fname, np, nret, skipB, instTgts)
		} else {
			iv := xaAirBlkInsts(blk)
			hit := xaAirR2tcFindInst(iv, 0, alLen(iv), fname, np, nret)
			if (hit == nil) {
				return xaAirR2tcFindCall(blocks, alWrap((b + 1)), nb, fname, np, nret, skipB, instTgts)
			} else {
				return alCons(b, hit)
			}
		}
	}
}

// local
func xaAirR2tcFindInst(insts []any, i int64, n int64, fname any, np int64, nret int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			(xaListLen(ds) == nret) &&
			(xaAirInstFacts(ins) == nil) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname) &&
			(xaListLen(alTail(as)) == np)) {
			return []any{i, ins}
		} else {
			return xaAirR2tcFindInst(insts, alWrap((i + 1)), n, fname, np, nret)
		}
	}
}

// local
func xaAirR2tcFreshDsts(ds any, pfx any, k int64, vt any, taken any, dacc any, vacc any) any {
	if (ds == nil) {
		return []any{reverse(dacc), reverse(vacc), taken}
	} else {
		d := alHead(ds)
		nm := xaAirOptLoopFreshBlk(pfx, "", k, vt, taken)
		return xaAirR2tcFreshDsts(
			alTail(ds),
			pfx,
			alWrap((k + 1)),
			vt,
			alPut(taken, nm, true),
			alCons([]any{nm, xaAirVDstType(d)}, dacc),
			alCons([]any{alSym("var"), nm}, vacc),
		)
	}
}

func xaAirOptR2RecTcPeelFn(fn any) any {
	sp := xaAirR2tcMatch(fn)
	if (sp == nil) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		vt := xaAirFnValtbl(fn)
		bi := xaAirFnBlkidx(fn)
		instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		site := xaAirR2tcFindCall(
			blocks,
			1,
			nb,
			alStr(xaAirFnName(fn)),
			xaListLen(xaAirFnParams(fn)),
			xaListLen(xaAirFnRets(fn)),
			nth(4, sp),
			instTgts,
		)
		if ((site == nil) || alHas(instTgts, alStr(xaAirBlkName(alVecRef(blocks, nth(4, sp)))))) {
			return fn
		} else {
			pidx := nth(0, sp)
			kval := nth(1, sp)
			tcArgs := nth(2, sp)
			tcAttrs := nth(3, sp)
			bid := nth(0, site)
			idx := nth(1, site)
			cins := nth(2, site)
			cds := xaAirInstDsts(cins)
			cargs := alTail(xaAirInstArgs(cins))
			blk := alVecRef(blocks, bid)
			iv := xaAirBlkInsts(blk)
			ni := alLen(iv)
			ps0 := xaAirBlkParams(alVecRef(blocks, 0))
			pmap := xaAirR2jBindParams(ps0, cargs, map[any]any{})
			if (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, pmap)))) {
				return fn
			} else {
				argk := nth(pidx, cargs)
				isVal := alEqual(alStr(xaAirVParamType(nth(pidx, ps0))), "val")
				vb := xaAirOptLoopFreshBlk("_tcb_", "", 0, vt, map[any]any{})
				cm := xaAirOptLoopFreshBlk("_tcc_", "", 0, vt, alPut(map[any]any{}, vb, true))
				tk0 := alPut(alPut(map[any]any{}, vb, true), cm, true)
				df := xaAirR2tcFreshDsts(cds, "_tcf_", 0, vt, tk0, nil, nil)
				ds := xaAirR2tcFreshDsts(cds, "_tcs_", 0, vt, nth(2, df), nil, nil)
				fnm := xaAirOptLoopFreshBlk("tc_fast_", "", 0, bi, map[any]any{})
				snm := xaAirOptLoopFreshBlk("tc_slow_", "", 0, bi, alPut(map[any]any{}, fnm, true))
				cnm := xaAirOptLoopFreshBlk("tc_cont_", "", 0, bi, alPut(alPut(map[any]any{}, fnm, true), snm, true))
				preIs := reverse(xaAirOptGvnPrefix(iv, 0, idx, nil))
				chkIs := func() any {
					if alTruthy(isVal) {
						return []any{
							xaAirMkInst([]any{[]any{vb, "i64"}}, "l.val.bits", []any{argk}, nil, nil, nil),
							xaAirMkInst(
								[]any{[]any{cm, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), vb}, []any{alSym("imm-i"), kval}},
								nil,
								nil,
								nil,
							),
						}
					} else {
						return []any{
							xaAirMkInst(
								[]any{[]any{cm, "b1"}},
								"l.eq",
								[]any{argk, []any{alSym("imm-i"), kval}},
								nil,
								nil,
								nil,
							),
						}
					}
				}()
				nbHd := xaAirMkBlk(
					bid,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirListToVec(xaAppendFast(preIs, chkIs)),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), cm},
							[]any{alSym("blk-ref"), fnm, nil},
							[]any{alSym("blk-ref"), snm, nil},
						},
						nil,
						nil,
					),
					xaAirBlkAttrs(blk),
				)
				fArgs := alCons(alHead(tcArgs), xaAirOptSubstOps(alTail(tcArgs), pmap, nil))
				fAttrs := func() any {
					mva := xaAirVGetAttr(xaAirInstAttrs(cins), "mv-exact")
					if ((mva == nil) || (!(xaAirVGetAttr(tcAttrs, "mv-exact") == nil))) {
						return tcAttrs
					} else {
						return alCons([]any{"mv-exact", mva}, tcAttrs)
					}
				}()
				nbF := xaAirMkBlk(
					-1,
					fnm,
					nil,
					xaAirListToVec([]any{xaAirMkInst(nth(0, df), nth(5, sp), fArgs, nil, xaAirInstSrc(cins), fAttrs)}),
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), cnm, nth(1, df)}}, nil, nil),
					nil,
				)
				nbS := xaAirMkBlk(
					-1,
					snm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								nth(0, ds),
								xaAirInstOp(cins),
								xaAirInstArgs(cins),
								xaAirInstFacts(cins),
								xaAirInstSrc(cins),
								xaAirInstAttrs(cins),
							),
						},
					),
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), cnm, nth(1, ds)}}, nil, nil),
					nil,
				)
				nbC := xaAirMkBlk(
					-1,
					cnm,
					cds,
					xaAirR1VecSlice(iv, alWrap((idx + 1)), ni, nil),
					xaAirBlkTerm(blk),
					xaAirR2uStripLh(xaAirBlkAttrs(blk), nil),
				)
				blks1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, bid, nbHd), nil)
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(blks1, 0, nb, []any{nbF, nbS, nbC}, nil)))
			}
		}
	}
}

func xaAirR2uRenHeInsts(iv []any, i int64, n int64, vren any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		return xaAirR2uRenHeInsts(
			iv,
			alWrap((i + 1)),
			n,
			vren,
			alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				xaAirR2uRenOps(xaAirInstArgs(ins), vren, map[any]any{}, "", "", "", nil),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// True when any target in `he-blk`'s terminator jumps back into `lset` (must reject in-place `he-clone-p`).
// local
func xaAirR2uHeReentersOps(ops any, lset any, bi any) any {
	if (ops == nil) {
		return nil
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) {
		bid := alGet(bi, alStr(xaAirVOpArg1(alHead(ops))))
		if ((!(bid == nil)) && alHas(lset, bid)) {
			return true
		} else {
			return xaAirR2uHeReentersOps(alTail(ops), lset, bi)
		}
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) {
		return xaAirR2uHeReentersOps(alCons(nth(2, alHead(ops)), alTail(ops)), lset, bi)
	} else {
		return xaAirR2uHeReentersOps(alTail(ops), lset, bi)
	}
}

func xaAirR2uHeReentersP(heBlk any, lset any, bi any) any {
	tm := xaAirBlkTerm(heBlk)
	if (tm == nil) {
		return nil
	} else {
		return xaAirR2uHeReentersOps(xaAirTermArgs(tm), lset, bi)
	}
}

// True when SSA name is a hoisted or CSE'd 64-bit constant (`_lhk_*` or `_c64_*`) that must never be folded back inline.
func xaAirOptR2HoistedVarP(name any) any {
	return alAnd(
		stringp(name),
		func() any {
			return alAnd(
				(alLen(name) >= 5),
				func() any {
					return alOr(stringEqAt(name, 0, "_lhk_"), func() any { return stringEqAt(name, 0, "_c64_") })
				},
			)
		},
	)
}

// True when AIR operand references a hoisted 64-bit constant variable (`_lhk_*` or `_c64_*`).
func xaAirOptR2HoistedOpP(opnd any) any {
	return alAnd(
		alEq(xaAirVOpTag(opnd), alSym("var")),
		func() any {
			return xaAirOptR2HoistedVarP(xaAirVOpArg1(opnd))
		},
	)
}

// Base-2 exponent in 1..63 for exact wrapping 64-bit powers of two (including -2^63 === 2^63 mod 2^64), else -1.
func xaAirOptR2Pow2Exp64(n any) int64 {
	if ((!numberp(n)) || f64p(n)) {
		return -1
	} else if (n == -9223372036854775808) {
		return 63
	} else if (n < 2) {
		return -1
	} else {
		return xaAirOptU64Pow2Exp(n)
	}
}

// Wrapping signed 64-bit constant evaluation for l.add, l.sub, and l.mul using exact arbitrary-precision arithmetic.
func xaAirOptR2EvalBin64Arith(opstr any, a any, b any) any {
	if (!(alTruthy(xaAirOptKbWordP(a)) && alTruthy(xaAirOptKbWordP(b)))) {
		return nil
	} else if alEqual(opstr, "l.mul") {
		return alCons(true, xaAirOptKbWrap((a * b)))
	} else if alEqual(opstr, "l.add") {
		return alCons(true, xaAirOptKbWrap((a + b)))
	} else if alEqual(opstr, "l.sub") {
		return alCons(true, xaAirOptKbWrap((a - b)))
	} else {
		return nil
	}
}

// Records non-hoisted wrapping `l.mul x C` shapes into `def-m` for downstream constant-multiply reassociation.
func xaAirOptR2RecMulDef(defM any, d0 any, opstr any, a0 any, a1 any, ca any, cb any, valtbl any) any {
	if (!(alEqual(opstr, "l.mul"))) {
		return defM
	} else if (alEq(xaAirVOpTag(a0), alSym("var")) &&
		(!(cb == nil)) &&
		alTruthy(xaAirOptKbWordP(alTail(cb))) &&
		(!alTruthy(xaAirOptR2HoistedOpP(a1))) &&
		alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64")) {
		return alPut(defM, d0, []any{alSym("mul-imm"), a0, alTail(cb)})
	} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
		(!(ca == nil)) &&
		alTruthy(xaAirOptKbWordP(alTail(ca))) &&
		(!alTruthy(xaAirOptR2HoistedOpP(a0))) &&
		alEqual(alStr(xaAirVOpType(a1, valtbl)), "i64")) {
		return alPut(defM, d0, []any{alSym("mul-imm"), a1, alTail(ca)})
	} else {
		return defM
	}
}

// Classifies combined wrapping 64-bit multiplier `c` on `x-op` into `'const`, `'copy`, `'neg`, `'shl`, or `'mul`.
// local
func xaAirOptR2MulCombine(xOp any, c any) any {
	if (c == 0) {
		return []any{alSym("const"), nil, 0}
	} else if (c == 1) {
		return []any{alSym("copy"), xOp, 0}
	} else if (c == -1) {
		return []any{alSym("neg"), xOp, 0}
	} else {
		k := xaAirOptR2Pow2Exp64(c)
		if (k >= 1) {
			return []any{alSym("shl"), xOp, k}
		} else {
			return []any{alSym("mul"), xOp, c}
		}
	}
}

// Matches wrapping 64-bit `(l.mul (l.mul x C1) C2)`, `(l.mul (l.shl x k) C2)`, and `(l.mul x -1)`.
// Never touches hoisted `_lhk_*`/`_c64_*` constants or attributed instructions.
func xaAirOptR2MatchMulReassoc(opstr any, a0 any, a1 any, ca any, cb any, defM any, attrs any) any {
	if ((!(alEqual(opstr, "l.mul"))) ||
		(!(attrs == nil)) ||
		alTruthy(xaAirOptR2HoistedOpP(a0)) ||
		alTruthy(xaAirOptR2HoistedOpP(a1))) {
		return nil
	} else {
		vf := alAnd(
			alEq(xaAirVOpTag(a0), alSym("var")),
			func() any {
				return alAnd((!(cb == nil)), func() any { return xaAirOptKbWordP(alTail(cb)) })
			},
		)
		vs := alAnd(
			(!alTruthy(vf)),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(a1), alSym("var")),
					func() any {
						return alAnd((!(ca == nil)), func() any { return xaAirOptKbWordP(alTail(ca)) })
					},
				)
			},
		)
		vop := func() any {
			if alTruthy(vf) {
				return a0
			} else if alTruthy(vs) {
				return a1
			} else {
				return nil
			}
		}()
		k2 := func() any {
			if alTruthy(vf) {
				return alTail(cb)
			} else if alTruthy(vs) {
				return alTail(ca)
			} else {
				return nil
			}
		}()
		dv := func() any { if (vop == nil) { return nil }; return alGet(defM, xaAirVOpArg1(vop)) }()
		if (vop == nil) {
			return nil
		} else if (pairp(dv) && alEq(alHead(dv), alSym("mul-imm"))) {
			return xaAirOptR2MulCombine(nth(1, dv), xaAirOptKbWrap((nth(2, dv) * k2)))
		} else if (pairp(dv) && alEq(alHead(dv), alSym("shl")) && (nth(2, dv) >= 1) && (nth(2, dv) <= 63)) {
			c := xaAirOptKbWrap((xaAirOptKbPow2(nth(2, dv)) * k2))
			pk := xaAirOptR2Pow2Exp64(c)
			if (c == 0) {
				return []any{alSym("const"), nil, 0}
			} else if (pk >= 1) {
				return []any{alSym("shl"), nth(1, dv), pk}
			} else if ((nth(2, dv) < 3) && alTruthy(xaAirOptKbImm32P(c))) {
				return []any{alSym("mul"), nth(1, dv), c}
			} else {
				return nil
			}
		} else if (k2 == -1) {
			return []any{alSym("neg"), vop, 0}
		} else {
			return nil
		}
	}
}

// Emits a matched wrapping constant-mul rewrite (`const`/`copy`/`neg`/`shl`/`mul`) and resumes `xa-air-opt-l-sr-insts`.
func xaAirOptR2EmitMulReassoc(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, d0 any, dsts any, facts any, isrc any, attrs any, ins any, fit61M any, allocM any, fstore1 any, mr any) any {
	mk := alHead(mr)
	mx := nth(1, mr)
	mv := nth(2, mr)
	if alEq(mk, alSym("const")) {
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), mv}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			func() any { if (alMod(mv, 8) == 0) { return alPut(tag0M, d0, true) }; return tag0M }(),
			alPut(ci64M, d0, mv),
			cb1M,
			notB1M,
			defM,
			alPut(subst, d0, []any{alSym("imm-i"), mv}),
			[]any{
				func() any { if alTruthy(xaAirLFixnumFits(mv)) { return alPut(fit61M, d0, true) }; return fit61M }(),
				allocM,
				fstore1,
			},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if alEq(mk, alSym("copy")) {
		cr := xaAirOptLCopyToOp(d0, mx, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			cb1M,
			notB1M,
			nth(3, cr),
			nth(0, cr),
			[]any{nth(4, cr), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else if alEq(mk, alSym("neg")) {
		nins := xaAirMkInst(dsts, "l.sub", []any{[]any{alSym("imm-i"), 0}, mx}, facts, isrc, attrs)
		ndef := func() any { if (alEq(xaAirVOpTag(mx), alSym("var")) && alEqual(alStr(xaAirVOpType(mx, valtbl)), "i64")) { return alPut(defM, d0, []any{alSym("mul-imm"), mx, -1}) }; return defM }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if alEq(mk, alSym("shl")) {
		nins := xaAirMkInst(dsts, "l.shl", []any{mx, []any{alSym("imm-i"), mv}}, facts, isrc, attrs)
		nt0 := func() any { if ((mv >= 3) || alTruthy(xaAirOptLOpTag0P(mx, tag0M))) { return alPut(tag0M, d0, true) }; return tag0M }()
		d1 := alPut(defM, d0, []any{alSym("shl"), mx, mv})
		ndef := func() any { if (mv == 3) { return alPut(d1, "!s3!", true) }; return d1 }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nt0,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else {
		nins := xaAirMkInst(dsts, "l.mul", []any{mx, []any{alSym("imm-i"), mv}}, facts, isrc, attrs)
		nt0 := func() any { if ((alMod(mv, 8) == 0) || alTruthy(xaAirOptLOpTag0P(mx, tag0M))) { return alPut(tag0M, d0, true) }; return tag0M }()
		ndef := alPut(defM, d0, []any{alSym("mul-imm"), mx, mv})
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nt0,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	}
}

// True when operand `op` has a cheap local witness of trailing zero bits for triggering KB analysis on `l.mul`.
// local
func xaAirOptR2KbTzArgP(op any, valtbl any, blocks any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(op)
		return (numberp(k) && (!f64p(k)) && (alMod(k, 2) == 0))
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(op)
		if alTruthy(xaAirOptR2HoistedVarP(vn)) {
			return nil
		} else {
			d := xaAirOptKbDefOf(op, valtbl, blocks)
			return alAnd(
				pairp(d),
				func() any {
					return func() any {
						dop := alHead(d)
						return (alEqual(dop, "l.shl") ||
							alEqual(dop, "l.mul") ||
							alEqual(dop, "l.and") ||
							alEqual(dop, "l.val.bits"))
					}()
				},
			)
		}
	} else {
		return nil
	}
}

// Cheap KB scan trigger: returns t when `l.mul` has BOTH operands with trailing zeros so KB can fold `tz(a)+tz(b) >= 64` to 0.
func xaAirOptR2KbMulTrigP(opstr any, c2 int64, ins any, valtbl any, blocks any) any {
	if (!((c2 == 109) && alEqual(opstr, "l.mul"))) {
		return nil
	} else {
		args := xaAirInstArgs(ins)
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					pairp(alTail(args)),
					func() any {
						return alAnd(
							xaAirOptR2KbTzArgP(alHead(args), valtbl, blocks),
							func() any {
								return xaAirOptR2KbTzArgP(nth(1, args), valtbl, blocks)
							},
						)
					},
				)
			},
		)
	}
}

// Lexicographic `a < b` comparison on strings in pure Stage-0 Lisp for deterministic commutative operand ordering.
// local
func xaAirR2gStrLt(a string, b string, i int64, na int64, nb int64) bool {
	if (i >= na) {
		return (na < nb)
	} else if (i >= nb) {
		return nil
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca < cb) {
			return true
		} else if (ca > cb) {
			return nil
		} else {
			return xaAirR2gStrLt(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// Self-delimiting key fragment for one scalar AIR-L operand (`var` or `imm-i`), else nil.
// local
func xaAirR2gOpndKey(o any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(o)
		if stringp(vn) {
			return alCat("v", alStr(alLen(vn)), ":", vn)
		} else {
			return nil
		}
	} else if alEq(tg, alSym("imm-i")) {
		v := xaAirVOpArg1(o)
		if (numberp(v) && (!f64p(v))) {
			return alCat("i", alStr(v), ";")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when binary scalar op is commutative (`l.mul`, `l.xor`, `l.or`, `l.and`, `l.add`, `l.eq`, `l.ne`).
// local
func xaAirR2gCommP(op any) any {
	return (alEqual(op, "l.mul") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne"))
}

// Canonical GVN key for same-block `b1` comparisons (`l.eq`/`l.ne`/`l.lt`..`l.uge`) feeding `l.select` CSE.
// local
func xaAirR2gCmpKey(op any, args any) any {
	if (!((xaListLen(args) == 2) &&
		(alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.ge") ||
			alEqual(op, "l.ult") ||
			alEqual(op, "l.ule") ||
			alEqual(op, "l.ugt") ||
			alEqual(op, "l.uge")))) {
		return nil
	} else {
		k0 := xaAirR2gOpndKey(nth(0, args))
		k1 := xaAirR2gOpndKey(nth(1, args))
		if ((k0 == nil) || (k1 == nil)) {
			return nil
		} else if (alTruthy(xaAirR2gCommP(op)) && alTruthy(xaAirR2gStrLt(k1, k0, 0, alLen(k1), alLen(k0)))) {
			return alCat("#cmp|", op, "|", k1, "|", k0)
		} else {
			return alCat("#cmp|", op, "|", k0, "|", k1)
		}
	}
}

// Canonical GVN key for `l.mul`, `l.xor`, `l.or`, `l.and`, `l.shl`, `l.shr`, `l.sar`, `l.add`, `l.sub`, or `l.select`.
func xaAirR2gExprKey(op any, args any, allowAddSel any) any {
	if (alTruthy(allowAddSel) && alEqual(op, "l.select") && (xaListLen(args) == 3)) {
		k0 := xaAirR2gOpndKey(nth(0, args))
		k1 := xaAirR2gOpndKey(nth(1, args))
		k2 := xaAirR2gOpndKey(nth(2, args))
		if ((k0 == nil) || (k1 == nil) || (k2 == nil)) {
			return nil
		} else {
			return alCat("#sel|", k0, "|", k1, "|", k2)
		}
	} else if (!(xaListLen(args) == 2)) {
		return nil
	} else if (!(alEqual(op, "l.mul") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		(alTruthy(allowAddSel) && (alEqual(op, "l.add") || alEqual(op, "l.sub"))))) {
		return nil
	} else if (alEqual(op, "l.add") &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i")) &&
		alEqual(nth(1, args), []any{alSym("imm-i"), 0})) {
		return nil
	} else {
		k0 := xaAirR2gOpndKey(nth(0, args))
		k1 := xaAirR2gOpndKey(nth(1, args))
		if ((k0 == nil) || (k1 == nil)) {
			return nil
		} else if (alTruthy(xaAirR2gCommP(op)) && alTruthy(xaAirR2gStrLt(k1, k0, 0, alLen(k1), alLen(k0)))) {
			return alCat("#bw|", op, "|", k1, "|", k0)
		} else {
			return alCat("#bw|", op, "|", k0, "|", k1)
		}
	}
}

// Dom-prop fast-sub hook extending AIR-L GVN to `l.mul`, `l.xor`, `l.or`, `l.shr` (commutative canonicalized).
// Leaves `l.shl`/`l.sar`/`l.and` intact for pre-R2 `uiv2`/`r1-bce-win`/`r2-post-dom` pattern matchers; all 7 ops
// (`l.mul`, `l.xor`, `l.shr`, `l.shl`, `l.or`, `l.and`, `l.sar`) are GVN'd post-`uiv2` by `xa-air-opt-r2-gvn-fn`.
func xaAirOptR2DpBwMulSub(op any, args any, valtbl any, addM0 any) any {
	if (!(alEqual(op, "l.mul") || alEqual(op, "l.xor") || alEqual(op, "l.or") || alEqual(op, "l.shr"))) {
		return nil
	} else {
		k := xaAirR2gExprKey(op, args, nil)
		if (k == nil) {
			return nil
		} else {
			hit := alGet(addM0, k)
			if (hit == nil) {
				return alCons(alSym("rec"), k)
			} else {
				return alCons(alSym("hit"), hit)
			}
		}
	}
}

// Intersects two availability maps, retaining `k -> v` only when both maps bind `k` to the exact same SSA name `v`.
// local
func xaAirR2gInterKs(ks any, m1 any, m2 any, out any) any {
	if (ks == nil) {
		return out
	} else {
		k := alHead(ks)
		v1 := alGet(m1, k)
		v2 := alGet(m2, k)
		return xaAirR2gInterKs(
			alTail(ks),
			m1,
			m2,
			func() any { if ((!(v2 == nil)) && alEqual(v1, v2)) { return alPut(out, k, v1) }; return out }(),
		)
	}
}

// Joins predecessor exit availability maps for a non-loop-header block; returns `(map)` if any predecessor is unvisited.
// local
func xaAirR2gJoinPreds(ps any, exitM any, acc any) any {
	if (ps == nil) {
		if (acc == nil) {
			return map[any]any{}
		} else {
			return acc
		}
	} else {
		em := alGet(exitM, alHead(ps))
		if ((em == nil) || (alLen(em) == 0)) {
			return map[any]any{}
		} else if (acc == nil) {
			return xaAirR2gJoinPreds(alTail(ps), exitM, em)
		} else {
			n1 := alLen(acc)
			n2 := alLen(em)
			nx := func() any { if (n1 <= n2) { return xaAirR2gInterKs(mapKeys(acc), acc, em, map[any]any{}) }; return xaAirR2gInterKs(mapKeys(em), em, acc, map[any]any{}) }()
			if (alLen(nx) == 0) {
				return map[any]any{}
			} else {
				return xaAirR2gJoinPreds(alTail(ps), exitM, nx)
			}
		}
	}
}

// Scans one block for GC-call-free commutative bitwise/mul/shift/select GVN; wipes `av` and `b1-av` at every call/alloc/safepoint.
// local
func xaAirR2gInsts(insts []any, i int64, n int64, av any, b1Av any, subst any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			av,
			subst,
			chg,
		}
	} else {
		ins0 := alVecRef(insts, i)
		ins := func() any { if (alLen(subst) == 0) { return ins0 }; return xaAirOptSubstInst(ins0, subst) }()
		subChg := (!(alEq(ins, ins0)))
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		attrs := xaAirInstAttrs(ins)
		facts := xaAirInstFacts(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(dsts))) }; return "" }()
		keepAcc := func() any {
			if alTruthy(chg) {
				return alCons(ins, acc)
			} else if alTruthy(subChg) {
				return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		if (!(alTruthy(xaAirOptLDpNoncallNogcP(op, attrs)))) {
			return xaAirR2gInsts(
				insts,
				alWrap((i + 1)),
				n,
				map[any]any{},
				map[any]any{},
				subst,
				keepAcc,
				alOr(chg, func() any { return subChg }),
			)
		} else if (alTruthy(one) &&
			alEqual(dty, "i64") &&
			(facts == nil) &&
			(attrs == nil) &&
			(!alTruthy(xaAirOptR2HoistedVarP(d0)))) {
			k := xaAirR2gExprKey(op, xaAirInstArgs(ins), true)
			hit := func() any { if (k == nil) { return nil }; return alGet(av, k) }()
			if (!(hit == nil)) {
				return xaAirR2gInsts(
					insts,
					alWrap((i + 1)),
					n,
					av,
					b1Av,
					alPut(subst, d0, []any{alSym("var"), hit}),
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else if (!(k == nil)) {
				return xaAirR2gInsts(
					insts,
					alWrap((i + 1)),
					n,
					alPut(av, k, d0),
					b1Av,
					subst,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			} else {
				return xaAirR2gInsts(
					insts,
					alWrap((i + 1)),
					n,
					av,
					b1Av,
					subst,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			}
		} else if (alTruthy(one) && alEqual(dty, "b1") && (facts == nil) && (attrs == nil)) {
			k := xaAirR2gCmpKey(op, xaAirInstArgs(ins))
			hit := func() any { if (k == nil) { return nil }; return alGet(b1Av, k) }()
			if (!(hit == nil)) {
				return xaAirR2gInsts(
					insts,
					alWrap((i + 1)),
					n,
					av,
					b1Av,
					alPut(subst, d0, []any{alSym("var"), hit}),
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else if (!(k == nil)) {
				return xaAirR2gInsts(
					insts,
					alWrap((i + 1)),
					n,
					av,
					alPut(b1Av, k, d0),
					subst,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			} else {
				return xaAirR2gInsts(
					insts,
					alWrap((i + 1)),
					n,
					av,
					b1Av,
					subst,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			}
		} else {
			return xaAirR2gInsts(
				insts,
				alWrap((i + 1)),
				n,
				av,
				b1Av,
				subst,
				keepAcc,
				alOr(chg, func() any { return subChg }),
			)
		}
	}
}

// Walks RPO blocks running `xa-air-r2g-insts` on non-cold blocks without ever stretching raw `i64` across calls/GC.
// local
func xaAirR2gRpo(rpo any, blocks []any, predsM any, instTgts any, exitM any, subst any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{edits, subst, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bat := xaAirBlkAttrs(blk)
		bnm := alStr(xaAirBlkName(blk))
		coldP := alOr(xaAirVHasAttrP(bat, "cold"), func() any { return xaAirVHasAttrP(bat, "pwf-cold") })
		resetP := alOr(
			(b == 0),
			func() any {
				return alOr(
					coldP,
					func() any {
						return alOr(
							xaAirVHasAttrP(bat, "handler"),
							func() any {
								return alOr(xaAirVHasAttrP(bat, "loop-header"), func() any { return alHas(instTgts, bnm) })
							},
						)
					},
				)
			},
		)
		av0 := func() any { if alTruthy(resetP) { return map[any]any{} }; return xaAirR2gJoinPreds(alGet(predsM, b), exitM, nil) }()
		iv := xaAirBlkInsts(blk)
		if alTruthy(coldP) {
			return xaAirR2gRpo(
				alTail(rpo),
				blocks,
				predsM,
				instTgts,
				alPut(exitM, b, map[any]any{}),
				subst,
				edits,
				chg,
			)
		} else {
			r := xaAirR2gInsts(iv, 0, alLen(iv), av0, map[any]any{}, subst, nil, nil)
			tm0 := xaAirBlkTerm(blk)
			tm1 := func() any { if ((tm0 == nil) || (alLen(nth(2, r)) == 0)) { return tm0 }; return xaAirOptSubstTerm(tm0, nth(2, r)) }()
			bchg := alOr(nth(3, r), func() any { return (!(alEq(tm1, tm0))) })
			ed1 := func() any { if alTruthy(bchg) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, r), tm1, bat)) }; return edits }()
			return xaAirR2gRpo(
				alTail(rpo),
				blocks,
				predsM,
				instTgts,
				alPut(exitM, b, nth(1, r)),
				nth(2, r),
				ed1,
				alOr(chg, func() any { return bchg }),
			)
		}
	}
}

// Post-`uiv2`/post-`r2u` R2 AIR-L GVN for commutative `l.mul`/`l.xor`/`l.or`/`l.and`/`l.add` + shifts/sub/select.
// Strictly restricts cross-block reuse to GC-call-free dominating paths (R1-safe on x86-64 and AArch64).
func xaAirOptR2GvnFn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "ffi-export"))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb == 0) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			pri := func() any { if (nb == 1) { return []any{map[any]any{}, []any{0}, alPut(map[any]any{}, 0, 0)} }; return xaAirOptBlksPri(blocks, blkidx) }()
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			r := xaAirR2gRpo(
				nth(1, pri),
				blocks,
				nth(0, pri),
				instTgts,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
			)
			if (!(alTruthy(nth(2, r)))) {
				return fn
			} else {
				sm := nth(1, r)
				if ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, sm))))) {
					return fn
				} else {
					b0 := xaAirOptHMergeBlks(blocks, 0, nb, nth(0, r), nil)
					b1 := func() any { if (alLen(sm) == 0) { return b0 }; return xaAirOptApplySubstBlks(b0, 0, nb, sm, nil) }()
					return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, b1, blkidx))
				}
			}
		}
	}
}

// Collects single-dst instruction defs (`def-m`) and packed-vector length loads (`plen-m`) across all blocks.
// local
func xaAirR2tPrescanIs(insts []any, i int64, n int64, valtbl any, defM any, plenM any) any {
	if (i >= n) {
		return alCons(defM, plenM)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		op := func() any { if alTruthy(one) { return xaAirOptLicmOpstr(xaAirInstOp(ins)) }; return "" }()
		args := func() any { if alTruthy(one) { return xaAirInstArgs(ins) }; return nil }()
		dm1 := func() any { if alTruthy(one) { return alPut(defM, d0, ins) }; return defM }()
		isPlen := alAnd(
			one,
			func() any {
				return alAnd(
					alEqual(op, "l.load"),
					func() any {
						return alAnd(
							(xaListLen(args) == 3),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")),
									func() any {
										return alAnd(
											alEqual(alStr(xaAirVOpArg1(nth(0, args))), "i64"),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(nth(1, args)), alSym("var")),
													func() any {
														return alAnd(
															alEqual(nth(2, args), []any{alSym("imm-i"), 3}),
															func() any {
																return xaAirOptLicmPvecKindP(xaAirVValFacts(xaAirVOpArg1(nth(1, args)), valtbl))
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
		return xaAirR2tPrescanIs(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			dm1,
			func() any { if alTruthy(isPlen) { return alPut(plenM, d0, true) }; return plenM }(),
		)
	}
}

// Block loop for `xa-air-r2t-prescan-is`.
// local
func xaAirR2tPrescan(blocks []any, b int64, nb int64, valtbl any, defM any, plenM any) any {
	if (b >= nb) {
		return alCons(defM, plenM)
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirR2tPrescanIs(iv, 0, alLen(iv), valtbl, defM, plenM)
		return xaAirR2tPrescan(blocks, alWrap((b + 1)), nb, valtbl, alHead(r), alTail(r))
	}
}

// True when `vn` is provably bounded `|vn| <= lim` (used for overflow-free `(x + 8*k) >> 3` and narrowing folds).
// local
func xaAirR2tBoundedP(vn any, defM any, valtbl any, bndM any, lim any) any {
	if alHas(bndM, vn) {
		return (lim >= 1125899906842624)
	} else {
		ins := alGet(defM, vn)
		if (ins == nil) {
			return nil
		} else {
			op := xaAirOptLicmOpstr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if ((alEqual(op, "l.zext") || alEqual(op, "l.sext")) && (xaListLen(as) == 2)) {
				w := xaAirOptKbWidth(xaAirVOpType(nth(1, as), valtbl))
				return ((w > 0) && (lim >= 4294967295))
			} else if (alEqual(op, "l.and") && (xaListLen(as) == 2)) {
				k := func() any {
					if alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) {
						return xaAirVOpArg1(nth(1, as))
					} else if alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) {
						return xaAirVOpArg1(nth(0, as))
					} else {
						return nil
					}
				}()
				return (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= lim))
			} else if (alEqual(op, "l.val.bits") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				fs := xaAirVValFacts(xaAirVOpArg1(alHead(as)), valtbl)
				rg := func() any { if alTruthy(xaAirVHasFactP(fs, "fix")) { return xaAirOptKbParamRng(fs) }; return nil }()
				return (pairp(rg) && ((alHead(rg) * 8) >= (0 - lim)) && ((alTail(rg) * 8) <= lim))
			} else if (alEqual(op, "l.shl") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(nth(1, as), []any{alSym("imm-i"), 3})) {
				return xaAirR2tBoundedP(xaAirVOpArg1(nth(0, as)), defM, valtbl, bndM, alDiv(lim, 8))
			} else {
				return nil
			}
		}
	}
}

// True when `vn` is provably in signed `i32` (`[-2^31, 2^31-1]`) or unsigned `[0, hi]` range.
// local
func xaAirR2tInRangeP(vn any, defM any, valtbl any, signedI32 any, hi any) any {
	ins := alGet(defM, vn)
	if (ins == nil) {
		return nil
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.zext") && (xaListLen(as) == 2)) {
			w := xaAirOptKbWidth(xaAirVOpType(nth(1, as), valtbl))
			return ((w > 0) && ((xaAirOptKbPow2(w) - 1) <= hi))
		} else if (alTruthy(signedI32) && alEqual(op, "l.sext") && (xaListLen(as) == 2)) {
			w := xaAirOptKbWidth(xaAirVOpType(nth(1, as), valtbl))
			return ((w > 0) && (w <= 32))
		} else if (alEqual(op, "l.and") && (xaListLen(as) == 2)) {
			k := func() any {
				if alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) {
					return xaAirVOpArg1(nth(1, as))
				} else if alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) {
					return xaAirVOpArg1(nth(0, as))
				} else {
					return nil
				}
			}()
			return (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= hi))
		} else {
			return nil
		}
	}
}

// True when `vn` has low 3 bits provably zero (`l.and _ (8*m)` or `l.val.bits` of `fix`).
// local
func xaAirR2tTag0P(vn any, defM any, valtbl any) any {
	ins := alGet(defM, vn)
	if (ins == nil) {
		return nil
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.val.bits") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
			return xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(alHead(as)), valtbl), "fix")
		} else if (alEqual(op, "l.and") && (xaListLen(as) == 2)) {
			k := func() any {
				if alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) {
					return xaAirVOpArg1(nth(1, as))
				} else if alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) {
					return xaAirVOpArg1(nth(0, as))
				} else {
					return nil
				}
			}()
			return (numberp(k) && (!f64p(k)) && (alMod(k, 8) == 0))
		} else {
			return nil
		}
	}
}

// Matches `(l.add (var x) (i c))` / `(l.add (i c) (var x))` / `(l.sub (var x) (i c))` with `c = 8*k`, `|c| <= 2^56`.
// Returns `(cons xn k)` or nil.
// local
func xaAirR2tMatchAdd8k(ins any) any {
	if (ins == nil) {
		return nil
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (!((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2))) {
			return nil
		} else {
			a0 := nth(0, as)
			a1 := nth(1, as)
			p := func() any {
				if (alEq(xaAirVOpTag(a0), alSym("var")) && alEq(xaAirVOpTag(a1), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(a0), func() any { if alEqual(op, "l.sub") { return (0 - xaAirVOpArg1(a1)) }; return xaAirVOpArg1(a1) }())
				} else if (alEqual(op, "l.add") &&
					alEq(xaAirVOpTag(a1), alSym("var")) &&
					alEq(xaAirVOpTag(a0), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0))
				} else {
					return nil
				}
			}()
			if (pairp(p) &&
				numberp(alTail(p)) &&
				(!f64p(alTail(p))) &&
				(alMod(alTail(p), 8) == 0) &&
				(alTail(p) >= -72057594037927936) &&
				(alTail(p) <= 72057594037927936)) {
				return alCons(alHead(p), alDiv(alTail(p), 8))
			} else {
				return nil
			}
		}
	}
}

// Counts all uses of SSA variable `vn` across instructions and terminators of `blocks[b..nb)`.
// local
func xaAirR2tTotalUses(blocks []any, b int64, nb int64, vn any, acc int64) int64 {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		a1 := xaAirR2tUsesIs(iv, 0, alLen(iv), vn, acc)
		tm := xaAirBlkTerm(blk)
		a2 := func() any { if (tm == nil) { return a1 }; return xaAirUivCountOps(xaAirTermArgs(tm), vn, a1) }()
		return xaAirR2tTotalUses(blocks, alWrap((b + 1)), nb, vn, a2)
	}
}

// Counts uses of `vn` across `insts[i..n)`.
// local
func xaAirR2tUsesIs(insts []any, i int64, n int64, vn any, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		return xaAirR2tUsesIs(
			insts,
			alWrap((i + 1)),
			n,
			vn,
			xaAirUivCountOps(xaAirInstArgs(alVecRef(insts, i)), vn, acc),
		)
	}
}

// True when instruction `ins` is a single-occurrence foldable `l.loadx`/`l.storex` index use of `vn` with `0 <= d + k*sc <= 4095`.
// local
func xaAirR2tFoldableMemxP(ins any, vn any, k any) bool {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	al := xaListLen(args)
	isLd := alEqual(op, "l.loadx")
	isSt := alEqual(op, "l.storex")
	return ((alTruthy(isLd) || alTruthy(isSt)) &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil) &&
		alTruthy(func() any { if alTruthy(isLd) { return ((al == 4) || (al == 5)) }; return ((al == 5) || (al == 6)) }()) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
		alEqual(xaAirVOpArg1(nth(2, args)), vn) &&
		alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i")) &&
		(!(alTruthy(xaAirUivOpsMentionP([]any{nth(1, args)}, vn, "__none__")))) &&
		(alTruthy(isLd) ||
			(!(alTruthy(xaAirUivOpsMentionP(
				[]any{func() any { if (al == 6) { return nth(5, args) }; return nth(4, args) }()},
				vn,
				"__none__",
			))))) &&
		alTruthy(func() any {
			sc := xaAirVOpArg1(nth(3, args))
			hasD := func() any { if alTruthy(isLd) { return (al == 5) }; return (al == 6) }()
			d := func() any {
				if (!alTruthy(hasD)) {
					return 0
				} else if alEq(xaAirVOpTag(nth(4, args)), alSym("imm-i")) {
					return xaAirVOpArg1(nth(4, args))
				} else {
					return -1
				}
			}()
			return (numberp(sc) &&
				(!f64p(sc)) &&
				((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)) &&
				numberp(d) &&
				(!f64p(d)) &&
				((d + (k * sc)) >= 0) &&
				((d + (k * sc)) <= 4095))
		}()))
}

// Scans `insts[i..n)` stopping at the first call/GC barrier; returns `(cons count hit-barrier-p)` (`-1` on non-foldable use).
// local
func xaAirR2tGcfreeIs(insts []any, i int64, n int64, vn any, k any, acc int64) any {
	if (i >= n) {
		return alCons(acc, nil)
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		if (!(alTruthy(xaAirOptLDpNoncallNogcP(op, xaAirInstAttrs(ins))))) {
			return alCons(acc, true)
		} else if (!(alTruthy(xaAirUivOpsMentionP(xaAirInstArgs(ins), vn, "__none__")))) {
			return xaAirR2tGcfreeIs(insts, alWrap((i + 1)), n, vn, k, acc)
		} else if alTruthy(xaAirR2tFoldableMemxP(ins, vn, k)) {
			return xaAirR2tGcfreeIs(insts, alWrap((i + 1)), n, vn, k, alWrap((acc + 1)))
		} else {
			return alCons(-1, true)
		}
	}
}

// Walks single-pred GC-free successor blocks from `(cur-b, cur-i)` counting foldable `l.loadx`/`l.storex` uses of `vn`.
// local
func xaAirR2tGcfreeWl(wl any, blocks []any, blkidx any, predsM any, vn any, k any, acc int64, fuel int64) int64 {
	if ((wl == nil) || (fuel <= 0)) {
		return acc
	} else {
		it := alHead(wl)
		b := alHead(it)
		i0 := alTail(it)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		sr := xaAirR2tGcfreeIs(iv, i0, alLen(iv), vn, k, acc)
		if (alHead(sr) < 0) {
			return -1
		} else if alTruthy(alTail(sr)) {
			return xaAirR2tGcfreeWl(alTail(wl), blocks, blkidx, predsM, vn, k, alHead(sr), alWrap((fuel - 1)))
		} else {
			tm := xaAirBlkTerm(blk)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			nwl := xaAirR2tPushSpSuccs(top, tas, blocks, blkidx, predsM, alTail(wl))
			return xaAirR2tGcfreeWl(nwl, blocks, blkidx, predsM, vn, k, alHead(sr), alWrap((fuel - 1)))
		}
	}
}

// Pushes single-pred non-loop non-cold `jump`/`br` target blocks onto worklist `wl`.
// local
func xaAirR2tPushSpSuccs(top any, tas any, blocks []any, blkidx any, predsM any, wl any) any {
	refs := func() any {
		if (alEqual(top, "jump") && pairp(tas)) {
			return []any{alHead(tas)}
		} else if (alEqual(top, "br") && (xaListLen(tas) >= 3)) {
			return []any{nth(1, tas), nth(2, tas)}
		} else {
			return nil
		}
	}()
	return xaAirR2tPushRefs(refs, blocks, blkidx, predsM, wl)
}

// Appends eligible single-pred target blocks from `refs` onto `wl`.
// local
func xaAirR2tPushRefs(refs any, blocks []any, blkidx any, predsM any, wl any) any {
	if (refs == nil) {
		return wl
	} else {
		r := alHead(refs)
		tid := func() any { if alEq(xaAirVOpTag(r), alSym("blk-ref")) { return alGet(blkidx, alStr(xaAirVOpArg1(r))) }; return nil }()
		ps := func() any { if (tid == nil) { return nil }; return alGet(predsM, tid) }()
		ok := alAnd(
			(!(tid == nil)),
			func() any {
				return alAnd(
					pairp(ps),
					func() any {
						return alAnd(
							(alTail(ps) == nil),
							func() any {
								return func() any {
									at := xaAirBlkAttrs(alVecRef(blocks, tid))
									return ((!(alTruthy(xaAirVHasAttrP(at, "cold")))) &&
										(!(alTruthy(xaAirVHasAttrP(at, "pwf-cold")))) &&
										(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
										(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))))
								}()
							},
						)
					},
				)
			},
		)
		return xaAirR2tPushRefs(
			alTail(refs),
			blocks,
			blkidx,
			predsM,
			func() any { if alTruthy(ok) { return alCons(alCons(tid, 0), wl) }; return wl }(),
		)
	}
}

// True iff every use of `vn` in the whole function is a foldable `l.loadx`/`l.storex` index reachable without crossing a call/GC.
// local
func xaAirR2tAllMemxUsesP(blocks []any, nb int64, curB int64, curI int64, blkidx any, predsM any, vn any, k any) bool {
	tot := xaAirR2tTotalUses(blocks, 0, nb, vn, 0)
	if (tot <= 0) {
		return nil
	} else {
		return (xaAirR2tGcfreeWl([]any{alCons(curB, alWrap((curI + 1)))}, blocks, blkidx, predsM, vn, k, 0, 12) == tot)
	}
}

// Matches `(= (d0 i64) (l.sar (var a) (i 3)))` where `a = x + 8*k` (defined in GC-free `ng-def`) and `x` cannot wrap 64-bit signed.
// Returns `(list new-insts-rev tmp-id sar3-av1 addk-m1)` or nil.
// local
func xaAirR2tTrySar3Add(d0 any, dsts any, isrc any, args any, blocks []any, nb int64, curB int64, curI int64, blkidx any, predsM any, defM any, ngDef any, valtbl any, bndM any, sar3Av any, addkM any, tmp int64) any {
	if (!((xaListLen(args) == 2) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
		alEqual(nth(1, args), []any{alSym("imm-i"), 3}))) {
		return nil
	} else {
		ak := xaAirR2tMatchAdd8k(alGet(ngDef, xaAirVOpArg1(nth(0, args))))
		if ((ak == nil) ||
			(!(alTruthy(xaAirR2tBoundedP(alHead(ak), defM, valtbl, bndM, 1152921504606846975))))) {
			return nil
		} else {
			xn := alHead(ak)
			k := alTail(ak)
			dxNg := alGet(ngDef, xn)
			dx := alGet(defM, xn)
			dxopNg := func() any { if (dxNg == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(dxNg)) }()
			dxasNg := func() any { if (dxNg == nil) { return nil }; return xaAirInstArgs(dxNg) }()
			dxop := func() any { if (dx == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(dx)) }()
			hit := alGet(sar3Av, xn)
			if (alEqual(dxopNg, "l.shl") &&
				(xaListLen(dxasNg) == 2) &&
				alEq(xaAirVOpTag(nth(0, dxasNg)), alSym("var")) &&
				alEqual(nth(1, dxasNg), []any{alSym("imm-i"), 3}) &&
				alTruthy(xaAirR2tBoundedP(xaAirVOpArg1(nth(0, dxasNg)), defM, valtbl, bndM, 144115188075855871))) {
				yn := xaAirVOpArg1(nth(0, dxasNg))
				ni := xaAirMkInst(
					dsts,
					"l.add",
					[]any{[]any{alSym("var"), yn}, []any{alSym("imm-i"), k}},
					nil,
					isrc,
					nil,
				)
				return []any{[]any{ni}, tmp, sar3Av, alPut(addkM, d0, alCons(yn, k))}
			} else if (!(hit == nil)) {
				ni := xaAirMkInst(
					dsts,
					"l.add",
					[]any{[]any{alSym("var"), hit}, []any{alSym("imm-i"), k}},
					nil,
					isrc,
					nil,
				)
				return []any{[]any{ni}, tmp, sar3Av, alPut(addkM, d0, alCons(hit, k))}
			} else if (alEqual(dxopNg, "l.and") &&
				(xaListLen(dxasNg) == 2) &&
				alEq(xaAirVOpTag(nth(0, dxasNg)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, dxasNg)), alSym("imm-i")) &&
				alTruthy(func() any {
					m := xaAirVOpArg1(nth(1, dxasNg))
					return (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 1152921504606846975) && (alMod(m, 8) == 0))
				}()) &&
				alTruthy(xaAirR2tAllMemxUsesP(blocks, nb, curB, curI, blkidx, predsM, d0, k))) {
				zn := xaAirVOpArg1(nth(0, dxasNg))
				m := xaAirVOpArg1(nth(1, dxasNg))
				dz := alGet(ngDef, zn)
				dzop := func() any { if (dz == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(dz)) }()
				dzas := func() any { if (dz == nil) { return nil }; return xaAirInstArgs(dz) }()
				if (alEqual(dzop, "l.sar") &&
					(xaListLen(dzas) == 2) &&
					alEq(xaAirVOpTag(nth(0, dzas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, dzas)), alSym("imm-i")) &&
					alTruthy(func() any {
						s := xaAirVOpArg1(nth(1, dzas))
						return (numberp(s) && (!f64p(s)) && (s >= 1) && (s <= 60))
					}())) {
					s := xaAirVOpArg1(nth(1, dzas))
					fr1 := xaAirOptFreshVar("_r2ts_", tmp, valtbl)
					fr2 := xaAirOptFreshVar("_r2tm_", alTail(fr1), valtbl)
					i1 := xaAirMkInst(
						[]any{[]any{alHead(fr1), "i64"}},
						"l.sar",
						[]any{nth(0, dzas), []any{alSym("imm-i"), alWrap((s + 3))}},
						nil,
						isrc,
						nil,
					)
					i2 := xaAirMkInst(
						[]any{[]any{alHead(fr2), "i64"}},
						"l.and",
						[]any{[]any{alSym("var"), alHead(fr1)}, []any{alSym("imm-i"), alDiv(m, 8)}},
						nil,
						isrc,
						nil,
					)
					i3 := xaAirMkInst(
						dsts,
						"l.add",
						[]any{[]any{alSym("var"), alHead(fr2)}, []any{alSym("imm-i"), k}},
						nil,
						isrc,
						nil,
					)
					return []any{
						[]any{i3, i2, i1},
						alTail(fr2),
						alPut(sar3Av, xn, alHead(fr2)),
						alPut(addkM, d0, alCons(alHead(fr2), k)),
					}
				} else {
					return nil
				}
			} else if (alEqual(dxop, "l.val.bits") &&
				alTruthy(xaAirR2tAllMemxUsesP(blocks, nb, curB, curI, blkidx, predsM, d0, k))) {
				fr := xaAirOptFreshVar("_r2tu_", tmp, valtbl)
				i1 := xaAirMkInst(
					[]any{[]any{alHead(fr), "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), xn}, []any{alSym("imm-i"), 3}},
					nil,
					isrc,
					nil,
				)
				i2 := xaAirMkInst(
					dsts,
					"l.add",
					[]any{[]any{alSym("var"), alHead(fr)}, []any{alSym("imm-i"), k}},
					nil,
					isrc,
					nil,
				)
				return []any{
					[]any{i2, i1},
					alTail(fr),
					alPut(sar3Av, xn, alHead(fr)),
					alPut(addkM, d0, alCons(alHead(fr), k)),
				}
			} else {
				return nil
			}
		}
	}
}

// Folds `(l.loadx/l.storex T base (var idx) sc [d] [val])` when `idx -> (base_idx . k)` in `addk-m` and `0 <= d+k*sc <= 4095`.
// local
func xaAirR2tFoldMemx(ins any, op any, args any, addkM any) any {
	isLd := alEqual(op, "l.loadx")
	n := xaListLen(args)
	okN := func() any { if alTruthy(isLd) { return ((n == 4) || (n == 5)) }; return ((n == 5) || (n == 6)) }()
	if (!(alTruthy(okN) &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i")))) {
		return nil
	} else {
		hit := alGet(addkM, xaAirVOpArg1(nth(2, args)))
		sc := xaAirVOpArg1(nth(3, args))
		hasD := func() any { if alTruthy(isLd) { return (n == 5) }; return (n == 6) }()
		d := func() any {
			if (!alTruthy(hasD)) {
				return 0
			} else if alEq(xaAirVOpTag(nth(4, args)), alSym("imm-i")) {
				return xaAirVOpArg1(nth(4, args))
			} else {
				return nil
			}
		}()
		if ((hit == nil) ||
			(d == nil) ||
			(!numberp(sc)) ||
			f64p(sc) ||
			(!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)))) {
			return nil
		} else {
			nd := (d + (alTail(hit) * sc))
			if ((nd >= 0) && (nd <= 4095)) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					func() any {
						if alTruthy(isLd) {
							return []any{
								nth(0, args),
								nth(1, args),
								[]any{alSym("var"), alHead(hit)},
								nth(3, args),
								[]any{alSym("imm-i"), nd},
							}
						} else {
							return []any{
								nth(0, args),
								nth(1, args),
								[]any{alSym("var"), alHead(hit)},
								nth(3, args),
								[]any{alSym("imm-i"), nd},
								func() any { if alTruthy(hasD) { return nth(5, args) }; return nth(4, args) }(),
							}
						}
					}(),
					nil,
					xaAirInstSrc(ins),
					nil,
				)
			} else {
				return nil
			}
		}
	}
}

// Rewrites signed compare `(cmp (l.shl narrow 3) tag0_var)` -> `(cmp narrow tag0_sar3)` when `tag0_sar3` already exists.
// local
func xaAirR2tTryCmpShl3(ins any, op any, args any, defM any, valtbl any, bndM any, sar3Av any) any {
	if (!((alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.ge")) &&
		(xaListLen(args) == 2) &&
		(xaAirInstFacts(ins) == nil) &&
		alTruthy(xaAirOptLSrCmpAttrsOkP(xaAirInstAttrs(ins))) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")))) {
		return nil
	} else {
		v0 := xaAirVOpArg1(nth(0, args))
		v1 := xaAirVOpArg1(nth(1, args))
		d0 := alGet(defM, v0)
		d1 := alGet(defM, v1)
		s0 := ((!(d0 == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(d0)), "l.shl") &&
			(xaListLen(xaAirInstArgs(d0)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(d0))), alSym("var")) &&
			alEqual(nth(1, xaAirInstArgs(d0)), []any{alSym("imm-i"), 3}))
		s1 := ((!alTruthy(s0)) &&
			(!(d1 == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(d1)), "l.shl") &&
			(xaListLen(xaAirInstArgs(d1)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(d1))), alSym("var")) &&
			alEqual(nth(1, xaAirInstArgs(d1)), []any{alSym("imm-i"), 3}))
		if (alTruthy(s0) && alTruthy(xaAirR2tTag0P(v1, defM, valtbl)) && alHas(sar3Av, v1)) {
			n0 := xaAirVOpArg1(nth(0, xaAirInstArgs(d0)))
			if alTruthy(xaAirR2tBoundedP(n0, defM, valtbl, bndM, 1152921504606846975)) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					[]any{[]any{alSym("var"), n0}, []any{alSym("var"), alGet(sar3Av, v1)}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
			} else {
				return nil
			}
		} else if (alTruthy(s1) && alTruthy(xaAirR2tTag0P(v0, defM, valtbl)) && alHas(sar3Av, v0)) {
			n1 := xaAirVOpArg1(nth(0, xaAirInstArgs(d1)))
			if alTruthy(xaAirR2tBoundedP(n1, defM, valtbl, bndM, 1152921504606846975)) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					[]any{[]any{alSym("var"), alGet(sar3Av, v0)}, []any{alSym("var"), n1}},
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
	}
}

// Redundant width-mask / ext-of-trunc elimination (`l.and (l.zext narrow) full_mask`, `l.trunc (l.and x full_mask)`,
// `l.sext/l.zext (l.trunc x)` when `x` already fits). Returns `('sub . var)`, `('inst . nins)`, or nil.
// local
func xaAirR2tTryNarrow(ins any, op any, args any, dty any, defM any, valtbl any, andM any, trM any) any {
	if ((!(xaAirInstFacts(ins) == nil)) || (!(xaAirInstAttrs(ins) == nil))) {
		return nil
	} else if (alEqual(op, "l.and") && alEqual(dty, "i64") && (xaListLen(args) == 2)) {
		a0 := nth(0, args)
		a1 := nth(1, args)
		pr := func() any {
			if (alEq(xaAirVOpTag(a0), alSym("var")) && alEq(xaAirVOpTag(a1), alSym("imm-i"))) {
				return alCons(xaAirVOpArg1(a0), xaAirVOpArg1(a1))
			} else if (alEq(xaAirVOpTag(a1), alSym("var")) && alEq(xaAirVOpTag(a0), alSym("imm-i"))) {
				return alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0))
			} else {
				return nil
			}
		}()
		di := func() any { if (pr == nil) { return nil }; return alGet(defM, alHead(pr)) }()
		if ((!(di == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(di)), "l.zext") &&
			(xaListLen(xaAirInstArgs(di)) == 2)) {
			w := xaAirOptKbWidth(xaAirVOpType(nth(1, xaAirInstArgs(di)), valtbl))
			full := func() any { if (w > 0) { return (xaAirOptKbPow2(w) - 1) }; return 0 }()
			if ((w > 0) && alTruthy(xaAirOptKbWordP(alTail(pr))) && (xaAirOptKbAnd(alTail(pr), full) == full)) {
				return alCons(alSym("sub"), alHead(pr))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (alEqual(op, "l.trunc") &&
		(xaListLen(args) == 2) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
		w := xaAirOptKbWidth(dty)
		hit := func() any { if (w > 0) { return alGet(andM, xaAirVOpArg1(nth(1, args))) }; return nil }()
		full := func() any { if (w > 0) { return (xaAirOptKbPow2(w) - 1) }; return 0 }()
		if (pairp(hit) && (xaAirOptKbAnd(alTail(hit), full) == full)) {
			return alCons(alSym("inst"), xaAirMkInst(
				xaAirInstDsts(ins),
				"l.trunc",
				[]any{nth(0, args), []any{alSym("var"), alHead(hit)}},
				nil,
				xaAirInstSrc(ins),
				nil,
			))
		} else {
			return nil
		}
	} else if ((alEqual(op, "l.sext") || alEqual(op, "l.zext")) &&
		alEqual(dty, "i64") &&
		(xaListLen(args) == 2) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
		hit := alGet(trM, xaAirVOpArg1(nth(1, args)))
		if (hit == nil) {
			return nil
		} else {
			tw := alHead(hit)
			xv := alTail(hit)
			if (alEqual(op, "l.sext") &&
				(tw == 32) &&
				alTruthy(xaAirR2tInRangeP(xv, defM, valtbl, true, 2147483647))) {
				return alCons(alSym("sub"), xv)
			} else if (alEqual(op, "l.zext") && (tw == 8) && alTruthy(xaAirR2tInRangeP(xv, defM, valtbl, nil, 255))) {
				return alCons(alSym("sub"), xv)
			} else if (alEqual(op, "l.zext") &&
				(tw == 32) &&
				alTruthy(xaAirR2tInRangeP(xv, defM, valtbl, nil, 4294967295))) {
				return alCons(alSym("sub"), xv)
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Single-block instruction pass for `xa-air-opt-r2-tvec-clean-fn` (wipes GC-sensitive state on any call/safepoint).
// local
func xaAirR2tInsts(insts []any, i int64, n int64, blocks []any, nb int64, curB int64, blkidx any, predsM any, defM any, ngDef any, valtbl any, bndM any, sar3Av any, addkM any, andM any, trM any, subst any, tmp int64, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			ngDef,
			sar3Av,
			addkM,
			andM,
			trM,
			subst,
			tmp,
			chg,
		}
	} else {
		ins0 := alVecRef(insts, i)
		ins := func() any { if (alLen(subst) == 0) { return ins0 }; return xaAirOptSubstInst(ins0, subst) }()
		subChg := (!(alEq(ins, ins0)))
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		facts := xaAirInstFacts(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(dsts))) }; return "" }()
		ng1 := func() any { if alTruthy(one) { return alPut(ngDef, d0, ins) }; return ngDef }()
		keepAcc := func() any {
			if alTruthy(chg) {
				return alCons(ins, acc)
			} else if alTruthy(subChg) {
				return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		if (!(alTruthy(xaAirOptLDpNoncallNogcP(op, attrs)))) {
			return xaAirR2tInsts(
				insts,
				alWrap((i + 1)),
				n,
				blocks,
				nb,
				curB,
				blkidx,
				predsM,
				defM,
				map[any]any{},
				valtbl,
				bndM,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				subst,
				tmp,
				keepAcc,
				alOr(chg, func() any { return subChg }),
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.sar") &&
			alEqual(dty, "i64") &&
			(facts == nil) &&
			(attrs == nil)) {
			sr := xaAirR2tTrySar3Add(
				d0,
				dsts,
				xaAirInstSrc(ins),
				args,
				blocks,
				nb,
				curB,
				i,
				blkidx,
				predsM,
				defM,
				ngDef,
				valtbl,
				bndM,
				sar3Av,
				addkM,
				tmp,
			)
			if (!(sr == nil)) {
				pfx := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ngDef,
					valtbl,
					bndM,
					nth(2, sr),
					nth(3, sr),
					andM,
					trM,
					subst,
					nth(1, sr),
					xaAppendFast(nth(0, sr), pfx),
					true,
				)
			} else {
				s1 := func() any {
					if ((xaListLen(args) == 2) &&
						alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
						alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
						return alPut(sar3Av, xaAirVOpArg1(nth(0, args)), d0)
					} else {
						return sar3Av
					}
				}()
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ng1,
					valtbl,
					bndM,
					s1,
					addkM,
					andM,
					trM,
					subst,
					tmp,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			}
		} else if ((alEqual(op, "l.loadx") || alEqual(op, "l.storex")) && (alLen(addkM) > 0)) {
			mf := xaAirR2tFoldMemx(ins, op, args, addkM)
			if (!(mf == nil)) {
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ng1,
					valtbl,
					bndM,
					sar3Av,
					addkM,
					andM,
					trM,
					subst,
					tmp,
					alCons(mf, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else {
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ng1,
					valtbl,
					bndM,
					sar3Av,
					addkM,
					andM,
					trM,
					subst,
					tmp,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			}
		} else if (alTruthy(one) && alEqual(dty, "b1") && (alLen(sar3Av) > 0)) {
			cf := xaAirR2tTryCmpShl3(ins, op, args, ngDef, valtbl, bndM, sar3Av)
			if (!(cf == nil)) {
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ng1,
					valtbl,
					bndM,
					sar3Av,
					addkM,
					andM,
					trM,
					subst,
					tmp,
					alCons(cf, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else {
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ng1,
					valtbl,
					bndM,
					sar3Av,
					addkM,
					andM,
					trM,
					subst,
					tmp,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			}
		} else if (alTruthy(one) &&
			(alEqual(op, "l.and") ||
				alEqual(op, "l.trunc") ||
				alEqual(op, "l.sext") ||
				alEqual(op, "l.zext"))) {
			nr := xaAirR2tTryNarrow(ins, op, args, dty, ngDef, valtbl, andM, trM)
			if (pairp(nr) && alEq(alHead(nr), alSym("sub"))) {
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ngDef,
					valtbl,
					bndM,
					sar3Av,
					addkM,
					andM,
					trM,
					alPut(subst, d0, []any{alSym("var"), alTail(nr)}),
					tmp,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else if (pairp(nr) && alEq(alHead(nr), alSym("inst"))) {
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ng1,
					valtbl,
					bndM,
					sar3Av,
					addkM,
					andM,
					trM,
					subst,
					tmp,
					alCons(alTail(nr), func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else {
				and1 := func() any {
					if (alEqual(op, "l.and") &&
						alEqual(dty, "i64") &&
						(xaListLen(args) == 2) &&
						alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
						alTruthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1, args))))) {
						return alPut(andM, d0, alCons(xaAirVOpArg1(nth(0, args)), xaAirVOpArg1(nth(1, args))))
					} else {
						return andM
					}
				}()
				tr1 := func() any {
					if (alEqual(op, "l.trunc") &&
						(xaListLen(args) == 2) &&
						alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
						alEqual(alStr(xaAirVOpType(nth(1, args), valtbl)), "i64") &&
						(xaAirOptKbWidth(dty) > 0)) {
						return alPut(trM, d0, alCons(xaAirOptKbWidth(dty), xaAirVOpArg1(nth(1, args))))
					} else {
						return trM
					}
				}()
				return xaAirR2tInsts(
					insts,
					alWrap((i + 1)),
					n,
					blocks,
					nb,
					curB,
					blkidx,
					predsM,
					defM,
					ng1,
					valtbl,
					bndM,
					sar3Av,
					addkM,
					and1,
					tr1,
					subst,
					tmp,
					keepAcc,
					alOr(chg, func() any { return subChg }),
				)
			}
		} else {
			ak1 := func() any {
				if (alTruthy(one) &&
					alEqual(dty, "i64") &&
					(facts == nil) &&
					(attrs == nil) &&
					(alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
					(xaListLen(args) == 2)) {
					a0 := nth(0, args)
					a1 := nth(1, args)
					if (alEq(xaAirVOpTag(a0), alSym("var")) &&
						alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1)))) {
						return alPut(addkM, d0, alCons(xaAirVOpArg1(a0), func() any { if alEqual(op, "l.sub") { return (0 - xaAirVOpArg1(a1)) }; return xaAirVOpArg1(a1) }()))
					} else if (alEqual(op, "l.add") &&
						alEq(xaAirVOpTag(a1), alSym("var")) &&
						alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0)))) {
						return alPut(addkM, d0, alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0)))
					} else {
						return addkM
					}
				} else {
					return addkM
				}
			}()
			return xaAirR2tInsts(
				insts,
				alWrap((i + 1)),
				n,
				blocks,
				nb,
				curB,
				blkidx,
				predsM,
				defM,
				ng1,
				valtbl,
				bndM,
				sar3Av,
				ak1,
				andM,
				trM,
				subst,
				tmp,
				keepAcc,
				alOr(chg, func() any { return subChg }),
			)
		}
	}
}

// Propagates `l.ult x pvec_len` bounds along a single-predecessor `br` true edge into `bnd-m`.
// local
func xaAirR2tEdgeBnd(pblk any, bnm any, defM any, plenM any, bndM any) any {
	tm := xaAirBlkTerm(pblk)
	if (!((!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "br") &&
		(xaListLen(xaAirTermArgs(tm)) >= 3) &&
		alEq(xaAirVOpTag(nth(0, xaAirTermArgs(tm))), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, xaAirTermArgs(tm))), alSym("blk-ref")) &&
		alEqual(alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(tm)))), bnm) &&
		(!(alEqual(alStr(xaAirVOpArg1(nth(2, xaAirTermArgs(tm)))), bnm))))) {
		return bndM
	} else {
		ci := alGet(defM, xaAirVOpArg1(nth(0, xaAirTermArgs(tm))))
		if ((!(ci == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(ci)), "l.ult") &&
			(xaListLen(xaAirInstArgs(ci)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ci))), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ci))), alSym("var")) &&
			alHas(plenM, xaAirVOpArg1(nth(1, xaAirInstArgs(ci))))) {
			return alPut(bndM, xaAirVOpArg1(nth(0, xaAirInstArgs(ci))), true)
		} else {
			return bndM
		}
	}
}

// RPO walk for `xa-air-opt-r2-tvec-clean-fn` inheriting GC-free state only across single-pred non-loop non-cold edges.
// local
func xaAirR2tRpo(rpo any, blocks []any, blkidx any, predsM any, instTgts any, defM any, plenM any, valtbl any, exM any, subst any, tmp int64, edits any, chg any) any {
	if (rpo == nil) {
		return []any{edits, subst, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bat := xaAirBlkAttrs(blk)
		bnm := alStr(xaAirBlkName(blk))
		coldP := alOr(xaAirVHasAttrP(bat, "cold"), func() any { return xaAirVHasAttrP(bat, "pwf-cold") })
		ps := alGet(predsM, b)
		sp := func() any {
			if ((b > 0) &&
				(!alTruthy(coldP)) &&
				(!(alTruthy(xaAirVHasAttrP(bat, "handler")))) &&
				(!(alTruthy(xaAirVHasAttrP(bat, "loop-header")))) &&
				(!(alHas(instTgts, bnm))) &&
				pairp(ps) &&
				(alTail(ps) == nil)) {
				return alHead(ps)
			} else {
				return -1
			}
		}()
		pst := func() any { if (sp >= 0) { return alGet(exM, sp) }; return nil }()
		bnd0 := func() any { if (pst == nil) { return map[any]any{} }; return xaAirR2tEdgeBnd(alVecRef(blocks, sp), bnm, defM, plenM, nth(0, pst)) }()
		ng0 := func() any { if (pst == nil) { return map[any]any{} }; return nth(1, pst) }()
		sar0 := func() any { if (pst == nil) { return map[any]any{} }; return nth(2, pst) }()
		ak0 := func() any { if (pst == nil) { return map[any]any{} }; return nth(3, pst) }()
		and0 := func() any { if (pst == nil) { return map[any]any{} }; return nth(4, pst) }()
		tr0 := func() any { if (pst == nil) { return map[any]any{} }; return nth(5, pst) }()
		if alTruthy(coldP) {
			return xaAirR2tRpo(
				alTail(rpo),
				blocks,
				blkidx,
				predsM,
				instTgts,
				defM,
				plenM,
				valtbl,
				exM,
				subst,
				tmp,
				edits,
				chg,
			)
		} else {
			iv := xaAirBlkInsts(blk)
			r := xaAirR2tInsts(
				iv,
				0,
				alLen(iv),
				blocks,
				alLen(blocks),
				b,
				blkidx,
				predsM,
				defM,
				ng0,
				valtbl,
				bnd0,
				sar0,
				ak0,
				and0,
				tr0,
				subst,
				tmp,
				nil,
				nil,
			)
			tm0 := xaAirBlkTerm(blk)
			tm1 := func() any { if ((tm0 == nil) || (alLen(nth(6, r)) == 0)) { return tm0 }; return xaAirOptSubstTerm(tm0, nth(6, r)) }()
			bchg := alOr(nth(8, r), func() any { return (!(alEq(tm1, tm0))) })
			ed1 := func() any { if alTruthy(bchg) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, r), tm1, bat)) }; return edits }()
			ex1 := alPut(exM, b, []any{bnd0, nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r)})
			return xaAirR2tRpo(
				alTail(rpo),
				blocks,
				blkidx,
				predsM,
				instTgts,
				defM,
				plenM,
				valtbl,
				ex1,
				nth(6, r),
				nth(7, r),
				ed1,
				alOr(chg, func() any { return bchg }),
			)
		}
	}
}

// General-purpose typed-vector / counted-loop AIR-L cleanup: `(x + 8*k) >> 3` folding into `l.loadx`/`l.storex`
// displacements, `(l.shl narrow 3)` vs `tag0` compare untagging, and redundant width-mask/ext-of-trunc elimination.
func xaAirOptR2TvecCleanFn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "ffi-export"))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb == 0) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			valtbl := xaAirFnValtbl(fn)
			pri := func() any { if (nb == 1) { return []any{map[any]any{}, []any{0}, alPut(map[any]any{}, 0, 0)} }; return xaAirOptBlksPri(blocks, blkidx) }()
			ps := xaAirR2tPrescan(blocks, 0, nb, valtbl, map[any]any{}, map[any]any{})
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			r := xaAirR2tRpo(
				nth(1, pri),
				blocks,
				blkidx,
				nth(0, pri),
				instTgts,
				alHead(ps),
				alTail(ps),
				valtbl,
				map[any]any{},
				map[any]any{},
				0,
				map[any]any{},
				nil,
			)
			if (!(alTruthy(nth(2, r)))) {
				return fn
			} else {
				sm := nth(1, r)
				if ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, sm))))) {
					return fn
				} else {
					b0 := xaAirOptHMergeBlks(blocks, 0, nb, nth(0, r), nil)
					b1 := func() any { if (alLen(sm) == 0) { return b0 }; return xaAirOptApplySubstBlks(b0, 0, nb, sm, nil) }()
					return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, b1, blkidx))
				}
			}
		}
	}
}

// Build a valid verified AIR-L 2-load window fixture whose `b3` has a backedge from `b4` (`lh-attr` toggles `loop-header`).
// local
func xaAirOptR2StL2Src(lhAttr string) any {
	return alCat("(air-module r2_l2_back\n", "  (func l2_back ((m val ((kind u8-vec))) (x i64) (lim i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((m val ((kind u8-vec))) (x i64) (lim i64))\n", "      (= (ln i64) (l.load (type i64) m (i 3)))\n", "      (= (c1 b1) (l.ult x ln)) (br c1 (b2 x) (trapb)))\n", "    (block b2 ((p1 i64))\n", "      (= (ld1 i8) (l.loadx (type i8) m p1 (i 1) (i 11)))\n", "      (= (ex1 i64) (l.zext (type i64) ld1))\n", "      (= (x2 i64) (l.add x (i 1))) (= (c2 b1) (l.ult x2 ln)) (br c2 (b3 x2) (trapb)))\n", "    (block b3 ((p2 i64)) ", lhAttr, "\n", "      (= (ld2 i8) (l.loadx (type i8) m p2 (i 1) (i 11)))\n", "      (= (ex2 i64) (l.zext (type i64) ld2))\n", "      (= (sum i64) (l.add ex1 ex2)) (= (done b1) (l.ge sum lim)) (br done (exit sum) (b4)))\n", "    (block b4 () (= (nx i64) (l.and ex2 (i 7))) (jump (b3 nx)))\n", "    (block exit ((res i64)) (ret res))\n", "    (block trapb () (attrs cold) (trap (sym bounds)))))\n")
}

// Check that `xa-air-opt-r1-load2-win-fn` rejects a `b3` with a backedge and keeps `xa-air-verify-mod` clean.
// local
func xaAirOptR2StL2OkP(lhAttr string) any {
	p := xaAirParseStr(xaAirOptR2StL2Src(lhAttr))
	m0 := func() any { if alTruthy(xaAirErrP(p)) { return nil }; return alTail(p) }()
	v0 := func() any { if (m0 == nil) { return nil }; return xaAirVerifyMod(m0) }()
	f0 := func() any { if (m0 == nil) { return nil }; return alHead(xaAirModFuncs(m0)) }()
	f1 := func() any { if (f0 == nil) { return nil }; return xaAirOptR1Load2WinFn(f0) }()
	v1 := func() any { if (f1 == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("r2_l2_back", nil, []any{f1}, nil)) }()
	return ((!(v0 == nil)) &&
		(!(alHead(v0) == nil)) &&
		(!(v1 == nil)) &&
		(!(alHead(v1) == nil)) &&
		(alLen(xaAirFnBlocks(f1)) == alLen(xaAirFnBlocks(f0))))
}

// Check that `xa-air-opt-r3-sink-dom-fn` preserves leading `h.refine` pinned-op prefix when sinking into a block.
// local
func xaAirOptR2StR3sdOkP() any {
	s := alCat("(air-module r2_r3sd_pin\n", "  (func sink_pin ((v val) (x i64) (c b1)) -> (i64) (attrs (effects read) loop-opt)\n", "    (block entry ((v val) (x i64) (c b1))\n", "      (= (k i64) (l.add x (i 7))) (br c (hot) (cold)))\n", "    (block hot ()\n", "      (= (vr val) (h.refine v (fact (kind vec))))\n", "      (= (ln i64) (l.load (type i64) vr (i 3)))\n", "      (= (res i64) (l.add ln k)) (ret res))\n", "    (block cold () (ret (i 0)))))\n")
	p := xaAirParseStr(s)
	m0 := func() any { if alTruthy(xaAirErrP(p)) { return nil }; return alTail(p) }()
	v0 := func() any { if (m0 == nil) { return nil }; return xaAirVerifyMod(m0) }()
	f0 := func() any { if (m0 == nil) { return nil }; return alHead(xaAirModFuncs(m0)) }()
	f1 := func() any { if (f0 == nil) { return nil }; return xaAirOptR3SinkDomFn(f0) }()
	v1 := func() any { if (f1 == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("r2_r3sd_pin", nil, []any{f1}, nil)) }()
	return ((!(v0 == nil)) && (!(alHead(v0) == nil)) && (!(v1 == nil)) && (!(alHead(v1) == nil)))
}

// Soundness regressions: SROA `l.shr` 60/61/63, R1-H `load2-win` backedge guard, R3 `sink-dom`,
// cold-sink, `uiv2`, and PWF store-chain pinned `h.refine` leading-prefix preservation.
func xaAirOptR2Selftest() any {
	sroaUOk := ((xaAirSroaPow2(59, 1) == 576460752303423488) &&
		(xaAirSroaPow2(60, 1) == 1152921504606846976) &&
		(xaAirSroaPow2(61, 1) == 2305843009213693952) &&
		alEqual(xaAirSroaFoldI64(
			"l.shr",
			[]any{[]any{alSym("imm-i"), 1152921504606846975}, []any{alSym("imm-i"), 59}},
			map[any]any{},
		), 1) &&
		alEqual(xaAirSroaFoldI64(
			"l.shr",
			[]any{[]any{alSym("imm-i"), 104}, []any{alSym("imm-i"), 60}},
			map[any]any{},
		), 0) &&
		alEqual(xaAirSroaFoldI64(
			"l.shr",
			[]any{[]any{alSym("imm-i"), 1152921504606846975}, []any{alSym("imm-i"), 60}},
			map[any]any{},
		), 0) &&
		alEqual(xaAirSroaFoldI64(
			"l.shr",
			[]any{[]any{alSym("imm-i"), 1152921504606846975}, []any{alSym("imm-i"), 61}},
			map[any]any{},
		), 0) &&
		alEqual(xaAirSroaFoldI64(
			"l.shr",
			[]any{[]any{alSym("imm-i"), 1152921504606846975}, []any{alSym("imm-i"), 63}},
			map[any]any{},
		), 0))
	sSr := alCat("(air-module r2_sroa_shr\n", "  (func sroa_shr61 ((x val)) -> (i64) (attrs (effects read alloc) loop-opt)\n", "    (block entry ((x val))\n", "      (= (v val) (h.vec.new x))\n", "      (= (hdr i64) (l.load (type i64) v (i -5)))\n", "      (= (q60 i64) (l.shr hdr (i 60))) (= (q61 i64) (l.shr hdr (i 61)))\n", "      (= (c0 b1) (l.eq q60 (i 0))) (br c0 (ok) (bad)))\n", "    (block ok () (ret q61))\n", "    (block bad () (ret (i 99)))))\n")
	pSr := xaAirParseStr(sSr)
	mSr := func() any { if alTruthy(xaAirErrP(pSr)) { return nil }; return alTail(pSr) }()
	fSr := func() any { if (mSr == nil) { return nil }; return xaAirOptSroaFn(alHead(xaAirModFuncs(mSr))) }()
	vSr := func() any { if (fSr == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("r2_sroa_shr", nil, []any{fSr}, nil)) }()
	sroaOk := alAnd(sroaUOk, func() any { return ((!(vSr == nil)) && (!(alHead(vSr) == nil))) })
	l2LhOk := xaAirOptR2StL2OkP("(attrs loop-header)")
	l2BeOk := xaAirOptR2StL2OkP("")
	sdPinOk := xaAirOptR2StR3sdOkP()
	csPinOk := xaAirR1StCsPinOkP()
	u2PinOk := xaAirR1StUiv2PinOkP()
	pwfPinOk := xaAirR1StPwfPinOkP()
	return xaAirOptLicmStFails(
		[]any{
			xaAirOptLicmStCheck(sroaOk, "sroa-shr60-shr61-no-wrap-div0"),
			xaAirOptLicmStCheck(l2LhOk, "r1-l2-reject-loop-header-b3"),
			xaAirOptLicmStCheck(l2BeOk, "r1-l2-reject-unmarked-backedge-b3"),
			xaAirOptLicmStCheck(sdPinOk, "r3-sink-dom-after-pinned-refine"),
			xaAirOptLicmStCheck(csPinOk, "cold-sink-after-pinned-refine"),
			xaAirOptLicmStCheck(u2PinOk, "uiv2-after-pinned-refine"),
			xaAirOptLicmStCheck(pwfPinOk, "pwf-chain-reject-pinned-refine"),
		},
		nil,
	)
}

// Self-test guards for R2 typed-vec trunc width check and R3 dom-NCA sinking past pinned `h.refine` prefixes.
func xaAirOptR2StGuardsP() any {
	s1 := "(air-module r2_trm (func f ((x i8)) -> (i64) (attrs loop-opt) (block entry ((x i8)) (= (a i32) (l.zext (type i32) x)) (= (b i8) (l.trunc (type i8) a)) (= (c i64) (l.zext (type i64) b)) (ret c))))"
	p1 := xaAirParseStr(s1)
	f1 := func() any { if alTruthy(xaAirErrP(p1)) { return nil }; return xaAirOptR2TvecCleanFn(alHead(xaAirModFuncs(alTail(p1)))) }()
	v1 := func() any { if (f1 == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("r2_trm", nil, []any{f1}, nil)) }()
	s2 := alCat("(air-module r3_ref (func f ((c b1) (p val) (k i64)) -> (i64) (attrs loop-opt) ", "(block entry ((c b1) (p val) (k i64)) (= (s i64) (l.select c (i 8) (i 0))) (= (g b1) (l.eq k (i 0))) (br g t_blk f_blk)) ", "(block t_blk () (= (pr val) (h.refine p (fact fix))) (= (pb i64) (l.val.bits pr)) (= (r i64) (l.add pb s)) (ret r)) ", "(block f_blk () (ret (i 0)))))")
	p2 := xaAirParseStr(s2)
	f2 := func() any { if alTruthy(xaAirErrP(p2)) { return nil }; return xaAirOptR3SinkDomFn(alHead(xaAirModFuncs(alTail(p2)))) }()
	v2 := func() any { if (f2 == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("r3_ref", nil, []any{f2}, nil)) }()
	return ((!(v1 == nil)) && (!(alHead(v1) == nil)) && (!(v2 == nil)) && (!(alHead(v2) == nil)))
}

// If `av` is defined by `(l.fix.word (var w))` in a block dominating `b`, return `w`, else nil.
func xaAirUiv2FixwordSrc(av any, b int64, valtbl any, blocks any, idom any) any {
	st := xaAirOptLicmSite(av, valtbl, blocks)
	if ((st == nil) || (nth(1, st) == nil) || (!(alTruthy(xaAirVDomP(nth(0, st), b, idom))))) {
		return nil
	} else {
		ins := nth(1, st)
		as := xaAirInstArgs(ins)
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word") &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
			return xaAirVOpArg1(alHead(as))
		} else {
			return nil
		}
	}
}

// Find an existing `(= (dn i64) (l.sar (var bn) (i 3)))` in instruction vector `iv[i..n)`, else nil.
func xaAirUiv2FindSar3(iv []any, i int64, n int64, bn any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.sar") &&
			pairp(ds) &&
			pairp(as) &&
			pairp(alTail(as)) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), bn) &&
			alEq(xaAirVOpTag(alHead(alTail(as))), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(alHead(alTail(as))), 3)) {
			return xaAirVDstName(alHead(ds))
		} else {
			return xaAirUiv2FindSar3(iv, alWrap((i + 1)), n, bn)
		}
	}
}

// True when `blk` is a bare `(trap (sym int))` block with zero params and zero instructions.
// local
func xaAirR2u64TrapIntBlkP(blk any) any {
	tm := xaAirBlkTerm(blk)
	return alAnd(
		(xaAirBlkParams(blk) == nil),
		func() any {
			return alAnd(
				(alLen(xaAirBlkInsts(blk)) == 0),
				func() any {
					return alAnd(
						(!(tm == nil)),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirTermOp(tm)), "trap"),
								func() any {
									return func() any {
										as := xaAirTermArgs(tm)
										return (pairp(as) &&
											(alTail(as) == nil) &&
											alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
											alEqual(alStr(xaAirVOpArg1(alHead(as))), "int"))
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

// Matches `((v_tag i64) (v_ov b1)) = (l.mul.ovf (var x) (i 8))` (either arg order, clean attrs/facts).
// local
func xaAirR2u64MatchMul8(ins any) any {
	ds := xaAirInstDsts(ins)
	as := xaAirInstArgs(ins)
	if (!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.mul.ovf") &&
		(xaAirInstAttrs(ins) == nil) &&
		(xaAirInstFacts(ins) == nil) &&
		pairp(ds) &&
		pairp(alTail(ds)) &&
		(alTail(alTail(ds)) == nil) &&
		alEqual(alStr(xaAirVDstType(nth(0, ds))), "i64") &&
		alEqual(alStr(xaAirVDstType(nth(1, ds))), "b1") &&
		(xaListLen(as) == 2))) {
		return nil
	} else if (alEq(xaAirVOpTag(nth(0, as)), alSym("var")) && alEqual(nth(1, as), []any{alSym("imm-i"), 8})) {
		return []any{xaAirVDstName(nth(0, ds)), xaAirVDstName(nth(1, ds)), xaAirVOpArg1(nth(0, as))}
	} else if (alEq(xaAirVOpTag(nth(1, as)), alSym("var")) && alEqual(nth(0, as), []any{alSym("imm-i"), 8})) {
		return []any{xaAirVDstName(nth(0, ds)), xaAirVDstName(nth(1, ds)), xaAirVOpArg1(nth(1, as))}
	} else {
		return nil
	}
}

// Matches `(d i64) = (l.loadx/l.load (type i64) (var vec) ...)` with clean attrs, returning `(d . vec)`.
// local
func xaAirR2u64MatchI64ld(ins any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	ds := xaAirInstDsts(ins)
	as := xaAirInstArgs(ins)
	if ((alEqual(op, "l.loadx") || alEqual(op, "l.load")) &&
		(xaAirInstAttrs(ins) == nil) &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		return alCons(xaAirVDstName(alHead(ds)), xaAirVOpArg1(nth(1, as)))
	} else {
		return nil
	}
}

// Counts `(var vn)` occurrences in operand list `args`.
// local
func xaAirR2u64Occ(args any, vn any, n int64) int64 {
	if (args == nil) {
		return n
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), vn)) {
		return xaAirR2u64Occ(alTail(args), vn, alWrap((n + 1)))
	} else {
		return xaAirR2u64Occ(alTail(args), vn, n)
	}
}

// Returns the 0-based index of `(var vn)` in operand list `args`, or -1 if absent.
// local
func xaAirR2u64FindSlot(args any, vn any, idx int64) int64 {
	if (args == nil) {
		return -1
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), vn)) {
		return idx
	} else {
		return xaAirR2u64FindSlot(alTail(args), vn, alWrap((idx + 1)))
	}
}

// True for strictly non-trapping, non-writing, non-calling AIR-L ops allowed along trap-int paths.
func xaAirR2u64PureOpP(op any) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.neg") ||
		alEqual(op, "l.not") ||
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
		alEqual(op, "l.copy") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "h.const") ||
		alEqual(op, "l.load") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.mul.ovf"))
}

// True for pure non-load ops allowed inside a cold `rt_b_i64_vec_ref` block before/after the call.
// local
func xaAirR2u64ColdAuxP(op any) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.copy") ||
		alEqual(op, "h.const"))
}

// Matches fast block `((v_fix val) = (l.fix.word v_tag))` + `(jump (join_blk args...))`.
// local
func xaAirR2u64FastFixw(blk any, vTag any) any {
	iv := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if (!((xaAirBlkParams(blk) == nil) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
		(alLen(iv) == 1) &&
		(!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		pairp(xaAirTermArgs(tm)) &&
		alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("blk-ref")))) {
		return nil
	} else {
		ins := alVecRef(iv, 0)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		bref := alHead(xaAirTermArgs(tm))
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "val") &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), vTag)) {
			return []any{xaAirVDstName(alHead(ds)), alStr(xaAirVOpArg1(bref)), xaAirVOpArg2(bref)}
		} else {
			return nil
		}
	}
}

// Scans cold block instructions verifying only aux ops + one `(call.rt rt_b_i64_vec_ref vec-v idx)`.
// local
func xaAirR2u64ColdScan(iv []any, i int64, n int64, vecV any, found any) any {
	if (i >= n) {
		return found
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if ((found == nil) &&
			alEqual(op, "call.rt") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "val") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "rt_b_i64_vec_ref") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), vecV)) {
			return xaAirR2u64ColdScan(iv, alWrap((i + 1)), n, vecV, alCons(xaAirVDstName(alHead(ds)), i))
		} else if alTruthy(xaAirR2u64ColdAuxP(op)) {
			return xaAirR2u64ColdScan(iv, alWrap((i + 1)), n, vecV, found)
		} else {
			return nil
		}
	}
}

// Matches cold block calling `rt_b_i64_vec_ref` on `vec-v` and jumping to `join-nm`.
// local
func xaAirR2u64ColdRef(blk any, vecV any, joinNm any) any {
	bat := xaAirBlkAttrs(blk)
	tm := xaAirBlkTerm(blk)
	if (!((xaAirBlkParams(blk) == nil) &&
		alTruthy(xaAirVHasAttrP(bat, "cold")) &&
		(!(alTruthy(xaAirVHasAttrP(bat, "handler")))) &&
		(!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		pairp(xaAirTermArgs(tm)) &&
		alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("blk-ref")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm)))), joinNm))) {
		return nil
	} else {
		iv := xaAirBlkInsts(blk)
		sc := xaAirR2u64ColdScan(iv, 0, alLen(iv), vecV, nil)
		if (sc == nil) {
			return nil
		} else {
			return []any{alHead(sc), alTail(sc), xaAirVOpArg2(alHead(xaAirTermArgs(tm)))}
		}
	}
}

// Collects all `i64` loads `(d . vec)` in `iv[i..n)` into `ld-m`.
// local
func xaAirR2u64BlkLds(iv []any, i int64, n int64, ldM any) any {
	if (i >= n) {
		return ldM
	} else {
		m := xaAirR2u64MatchI64ld(alVecRef(iv, i))
		return xaAirR2u64BlkLds(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if (m == nil) { return ldM }; return alPut(ldM, alHead(m), alTail(m)) }(),
		)
	}
}

// Finds `(v_tag v_ov v_raw)` for `ov-v` in `iv[i..n)`.
// local
func xaAirR2u64FindMul8(iv []any, i int64, n int64, ovV any) any {
	if (i >= n) {
		return nil
	} else {
		m := xaAirR2u64MatchMul8(alVecRef(iv, i))
		if ((!(m == nil)) && alEqual(nth(1, m), ovV)) {
			return m
		} else {
			return xaAirR2u64FindMul8(iv, alWrap((i + 1)), n, ovV)
		}
	}
}

// Matches an `i64-vec-ref` overflow join diamond rooted at block `b`.
// local
func xaAirR2u64MatchDiamond(blocks []any, b int64, blkidx any, instTgts any, factM any) any {
	blk := alVecRef(blocks, b)
	tm := xaAirBlkTerm(blk)
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!((!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "br") &&
		(xaListLen(tas) == 3) &&
		alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
		(xaAirVOpArg2(nth(1, tas)) == nil) &&
		alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
		(xaAirVOpArg2(nth(2, tas)) == nil))) {
		return nil
	} else {
		iv := xaAirBlkInsts(blk)
		ni := alLen(iv)
		m8 := xaAirR2u64FindMul8(iv, 0, ni, xaAirVOpArg1(nth(0, tas)))
		vecV := func() any { if (m8 == nil) { return nil }; return alGet(xaAirR2u64BlkLds(iv, 0, ni, map[any]any{}), nth(2, m8)) }()
		cb := func() any { if (vecV == nil) { return nil }; return alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas)))) }()
		fb := func() any { if (vecV == nil) { return nil }; return alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas)))) }()
		fw := func() any {
			if (alTruthy(vecV) &&
				alTruthy(cb) &&
				alTruthy(fb) &&
				(!(cb == fb)) &&
				(!(cb == b)) &&
				(!(fb == b))) {
				return xaAirR2u64FastFixw(alVecRef(blocks, fb), nth(0, m8))
			} else {
				return nil
			}
		}()
		jnm := func() any { if (fw == nil) { return nil }; return nth(1, fw) }()
		cr := func() any { if ((jnm == nil) || alHas(instTgts, jnm)) { return nil }; return xaAirR2u64ColdRef(alVecRef(blocks, cb), vecV, jnm) }()
		jb := func() any { if (cr == nil) { return nil }; return alGet(blkidx, jnm) }()
		if (jb == nil) {
			return nil
		} else {
			jblk := alVecRef(blocks, jb)
			jps := xaAirBlkParams(jblk)
			slot := xaAirR2u64FindSlot(nth(2, fw), nth(0, fw), 0)
			cslot := xaAirR2u64FindSlot(nth(2, cr), nth(0, cr), 0)
			if ((slot < 0) ||
				(!(slot == cslot)) ||
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(jblk), "handler")) ||
				(xaAirR2u64Occ(nth(2, fw), nth(0, fw), 0) > 1) ||
				(xaAirR2u64Occ(nth(2, cr), nth(0, cr), 0) > 1) ||
				(xaAirR2u64Occ(nth(2, fw), nth(0, m8), 0) > 0) ||
				(slot >= xaListLen(jps)) ||
				(!(alEqual(alStr(xaAirVParamType(nth(slot, jps))), "val"))) ||
				alHas(factM, xaAirVParamName(nth(slot, jps)))) {
				return nil
			} else {
				return []any{
					b,
					fb,
					cb,
					jb,
					slot,
					nth(2, m8),
					nth(0, m8),
					nth(1, m8),
					nth(0, fw),
					nth(0, cr),
					nth(2, fw),
					nth(2, cr),
					nth(1, cr),
				}
			}
		}
	}
}

// Propagates non-fixnum (`tag != 0`) taint across one block `iv[i..n)` for `xa-air-r2u64-must-trap-int`.
// local
func xaAirR2u64MtiInsts(iv []any, i int64, n int64, nfv any, nfi any, nzt any, fb1 any, tb1 any) any {
	if (i >= n) {
		return []any{nfv, nfi, nzt, fb1, tb1}
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if (!alTruthy(xaAirR2u64PureOpP(op))) {
			return nil
		} else if (alTruthy(one) &&
			alEqual(op, "l.val.bits") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(nfv, xaAirVOpArg1(alHead(as)))) {
			return xaAirR2u64MtiInsts(iv, alWrap((i + 1)), n, nfv, alPut(nfi, d0, true), nzt, fb1, tb1)
		} else if (alTruthy(one) &&
			alEqual(op, "l.or") &&
			(xaListLen(as) == 2) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) && alHas(nfi, xaAirVOpArg1(nth(0, as)))) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) && alHas(nfi, xaAirVOpArg1(nth(1, as)))))) {
			return xaAirR2u64MtiInsts(iv, alWrap((i + 1)), n, nfv, alPut(nfi, d0, true), nzt, fb1, tb1)
		} else if (alTruthy(one) &&
			alEqual(op, "l.and") &&
			(xaListLen(as) == 2) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alHas(nfi, xaAirVOpArg1(nth(0, as))) &&
					alEqual(nth(1, as), []any{alSym("imm-i"), 7})) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alHas(nfi, xaAirVOpArg1(nth(1, as))) &&
					alEqual(nth(0, as), []any{alSym("imm-i"), 7})))) {
			return xaAirR2u64MtiInsts(iv, alWrap((i + 1)), n, nfv, nfi, alPut(nzt, d0, true), fb1, tb1)
		} else if (alTruthy(one) &&
			(alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			(xaListLen(as) == 2) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alHas(nzt, xaAirVOpArg1(nth(0, as))) &&
					alEqual(nth(1, as), []any{alSym("imm-i"), 0})) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alHas(nzt, xaAirVOpArg1(nth(1, as))) &&
					alEqual(nth(0, as), []any{alSym("imm-i"), 0})))) {
			return xaAirR2u64MtiInsts(
				iv,
				alWrap((i + 1)),
				n,
				nfv,
				nfi,
				nzt,
				func() any { if alEqual(op, "l.eq") { return alPut(fb1, d0, true) }; return fb1 }(),
				func() any { if alEqual(op, "l.ne") { return alPut(tb1, d0, true) }; return tb1 }(),
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(nfv, xaAirVOpArg1(nth(1, as))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alHas(nfv, xaAirVOpArg1(nth(2, as)))) {
			return xaAirR2u64MtiInsts(iv, alWrap((i + 1)), n, alPut(nfv, d0, true), nfi, nzt, fb1, tb1)
		} else if (alTruthy(one) &&
			alEqual(op, "l.copy") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
			s := xaAirVOpArg1(alHead(as))
			return xaAirR2u64MtiInsts(
				iv,
				alWrap((i + 1)),
				n,
				func() any { if alHas(nfv, s) { return alPut(nfv, d0, true) }; return nfv }(),
				func() any { if alHas(nfi, s) { return alPut(nfi, d0, true) }; return nfi }(),
				nzt,
				fb1,
				tb1,
			)
		} else {
			return xaAirR2u64MtiInsts(iv, alWrap((i + 1)), n, nfv, nfi, nzt, fb1, tb1)
		}
	}
}

// Propagates `nf-val` across a `blk-ref` edge into target block parameters.
// local
func xaAirR2u64MtiEdgeNf(targs any, bps any, nfv any) any {
	if ((targs == nil) || (bps == nil)) {
		return nfv
	} else {
		add := (alEq(xaAirVOpTag(alHead(targs)), alSym("var")) && alHas(nfv, xaAirVOpArg1(alHead(targs))))
		return xaAirR2u64MtiEdgeNf(
			alTail(targs),
			alTail(bps),
			func() any { if alTruthy(add) { return alPut(nfv, xaAirVParamName(alHead(bps)), true) }; return nfv }(),
		)
	}
}

// Tail-recursive worklist verifier proving every path from `wl` inevitably reaches `(trap (sym int))`.
// local
func xaAirR2u64MustTrapInt(wl any, blocks []any, blkidx any, trapNm any, fuel int64) any {
	if (wl == nil) {
		return trapNm
	} else if (fuel <= 0) {
		return nil
	} else {
		it := alHead(wl)
		rest := alTail(wl)
		bid := nth(0, it)
		path := nth(4, it)
		blk := alVecRef(blocks, bid)
		if alHas(path, bid) {
			return nil
		} else if alTruthy(xaAirR2u64TrapIntBlkP(blk)) {
			return xaAirR2u64MustTrapInt(rest, blocks, blkidx, alStr(xaAirBlkName(blk)), alWrap((fuel - 1)))
		} else {
			st := xaAirR2u64MtiInsts(
				xaAirBlkInsts(blk),
				0,
				alLen(xaAirBlkInsts(blk)),
				nth(1, it),
				nth(2, it),
				nth(3, it),
				map[any]any{},
				map[any]any{},
			)
			if (st == nil) {
				return nil
			} else {
				nfv1 := nth(0, st)
				nfi1 := nth(1, st)
				nzt1 := nth(2, st)
				fb1 := nth(3, st)
				tb1 := nth(4, st)
				path1 := alPut(path, bid, true)
				tm := xaAirBlkTerm(blk)
				top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
				tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
				if (alEqual(top, "jump") && pairp(tas) && alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref"))) {
					tid := alGet(blkidx, alStr(xaAirVOpArg1(alHead(tas))))
					if (tid == nil) {
						return nil
					} else {
						return xaAirR2u64MustTrapInt(
							alCons([]any{
								tid,
								xaAirR2u64MtiEdgeNf(xaAirVOpArg2(alHead(tas)), xaAirBlkParams(alVecRef(blocks, tid)), nfv1),
								nfi1,
								nzt1,
								path1,
							}, rest),
							blocks,
							blkidx,
							trapNm,
							alWrap((fuel - 1)),
						)
					}
				} else if (alEqual(top, "br") &&
					(xaListLen(tas) == 3) &&
					alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
					alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) {
					cv := func() any { if alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) { return xaAirVOpArg1(nth(0, tas)) }; return "" }()
					tid := alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas))))
					fid := alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas))))
					if ((tid == nil) || (fid == nil)) {
						return nil
					} else {
						wl1 := func() any {
							if alHas(tb1, cv) {
								return rest
							} else {
								return alCons([]any{
									fid,
									xaAirR2u64MtiEdgeNf(xaAirVOpArg2(nth(2, tas)), xaAirBlkParams(alVecRef(blocks, fid)), nfv1),
									nfi1,
									nzt1,
									path1,
								}, rest)
							}
						}()
						wl2 := func() any {
							if alHas(fb1, cv) {
								return wl1
							} else {
								return alCons([]any{
									tid,
									xaAirR2u64MtiEdgeNf(xaAirVOpArg2(nth(1, tas)), xaAirBlkParams(alVecRef(blocks, tid)), nfv1),
									nfi1,
									nzt1,
									path1,
								}, wl1)
							}
						}()
						return xaAirR2u64MustTrapInt(wl2, blocks, blkidx, trapNm, alWrap((fuel - 1)))
					}
				} else {
					return nil
				}
			}
		}
	}
}

// Sub-pass 1 reverse-RPO loop redirecting proven-trapping `i64-vec-ref` overflow edges to `(trap int)`.
// local
func xaAirR2u64TfLoop(revRpo any, blocks []any, blkidx any, instTgts any, factM any, chg any) any {
	if (revRpo == nil) {
		return alCons(blocks, chg)
	} else {
		b := alHead(revRpo)
		dm := xaAirR2u64MatchDiamond(blocks, b, blkidx, instTgts, factM)
		tnm := func() any {
			if (dm == nil) {
				return nil
			} else {
				pnm := xaAirVParamName(nth(nth(4, dm), xaAirBlkParams(alVecRef(blocks, nth(3, dm)))))
				return xaAirR2u64MustTrapInt(
					[]any{[]any{nth(3, dm), alPut(map[any]any{}, pnm, true), map[any]any{}, map[any]any{}, map[any]any{}}},
					blocks,
					blkidx,
					nil,
					48,
				)
			}
		}()
		if (tnm == nil) {
			return xaAirR2u64TfLoop(alTail(revRpo), blocks, blkidx, instTgts, factM, chg)
		} else {
			blk := alVecRef(blocks, b)
			tm := xaAirBlkTerm(blk)
			tas := xaAirTermArgs(tm)
			nblk := xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				xaAirMkTerm(
					"br",
					[]any{nth(0, tas), []any{alSym("blk-ref"), tnm, nil}, nth(2, tas)},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				),
				xaAirBlkAttrs(blk),
			)
			return xaAirR2u64TfLoop(
				alTail(revRpo),
				xaAirOptHMergeBlks(blocks, 0, alLen(blocks), alPut(map[any]any{}, b, nblk), nil),
				blkidx,
				instTgts,
				factM,
				true,
			)
		}
	}
}

// Sub-pass 1: redirects `i64-vec-ref` 61-bit overflow edges directly to `(trap (sym int))` when every path inevitably traps `int`.
// local
func xaAirR2u64TrapFoldFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if (nb < 4) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		pri := xaAirOptBlksPri(blocks, blkidx)
		r := xaAirR2u64TfLoop(
			reverse(nth(1, pri)),
			blocks,
			blkidx,
			xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{}),
			xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{})),
			nil,
		)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirOptDropDeadBpFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r))))
		}
	}
}

// Collects syntactic incoming edges `(from-bid . blk-ref-args)` per target block id from terminator ops.
// local
func xaAirR2u64InOps(ops any, b int64, blkidx any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			tid := alGet(blkidx, alStr(xaAirVOpArg1(op)))
			return xaAirR2u64InOps(
				alTail(ops),
				b,
				blkidx,
				func() any { if (tid == nil) { return acc }; return alPut(acc, tid, alCons(alCons(b, xaAirVOpArg2(op)), alGet(acc, tid))) }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR2u64InOps(alCons(nth(2, op), alTail(ops)), b, blkidx, acc)
		} else {
			return xaAirR2u64InOps(alTail(ops), b, blkidx, acc)
		}
	}
}

// Builds syntactic incoming-edge map `bid -> ((pred-bid . edge-args) ...)` across `blocks[b..nb)`.
// local
func xaAirR2u64InEdges(blocks []any, b int64, nb int64, blkidx any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirR2u64InEdges(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return acc }; return xaAirR2u64InOps(xaAirTermArgs(tm), b, blkidx, acc) }(),
		)
	}
}

// True when `fn` already has read/write/alloc/move/hp/trap effects and no nogc/no-tc/wproof-body/ffi-export attrs.
// local
func xaAirR2u64CanRtCallP(fn any) any {
	at := xaAirFnAttrs(fn)
	ef := xaAirFnEffects(fn)
	return (numberp(ef) &&
		((ef & 63) == 63) &&
		(!(alTruthy(xaAirVHasAttrP(at, "nogc")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "no-tc")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))))
}

// Maps generic compare runtime name to AIR-L signed/eq opcode, or nil.
func xaAirR2u64GenCmpOp(rtn any) any {
	if alEqual(rtn, "rt_b_lt") {
		return "l.lt"
	} else if alEqual(rtn, "rt_b_le") {
		return "l.le"
	} else if alEqual(rtn, "rt_b_gt") {
		return "l.gt"
	} else if alEqual(rtn, "rt_b_ge") {
		return "l.ge"
	} else if alEqual(rtn, "rt_b_num_eq") {
		return "l.eq"
	} else {
		return nil
	}
}

// Replaces slot `slot` of operand list `args` with `new-op`.
// local
func xaAirR2u64SetSlot(args any, slot int64, newOp any, i int64, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaAirR2u64SetSlot(
			alTail(args),
			slot,
			newOp,
			alWrap((i + 1)),
			alCons(func() any { if (i == slot) { return newOp }; return alHead(args) }(), acc),
		)
	}
}

// True when `opnd` is a proven `val (fix)` var or `h.const` fixnum.
func xaAirR2u64ValFixP(opnd any, valtbl any, hcM any) any {
	return alAnd(
		alEq(xaAirVOpTag(opnd), alSym("var")),
		func() any {
			return func() any {
				vn := xaAirVOpArg1(opnd)
				return alOr(alHas(hcM, vn), func() any { return xaAirVHasFactP(xaAirVValFacts(vn, valtbl), "fix") })
			}()
		},
	)
}

// Scans all blocks collecting single-dst defs (`def-m`), fixnum `h.const`s (`hc-m`), and `l.val.bits` (`vb-m`).
// local
func xaAirR2u64ScanIs(iv []any, i int64, n int64, b int64, defM any, hcM any, vbM any) any {
	if (i >= n) {
		return []any{defM, hcM, vbM}
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dm1 := func() any { if alTruthy(one) { return alPut(defM, d0, alCons(b, ins)) }; return defM }()
		hc1 := func() any {
			if (alTruthy(one) &&
				alEqual(op, "h.const") &&
				pairp(as) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
				alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(as))))) {
				return alPut(hcM, d0, xaAirVOpArg1(alHead(as)))
			} else {
				return hcM
			}
		}()
		vb1 := func() any {
			if (alTruthy(one) &&
				alEqual(op, "l.val.bits") &&
				pairp(as) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				return alPut(vbM, d0, xaAirVOpArg1(alHead(as)))
			} else {
				return vbM
			}
		}()
		return xaAirR2u64ScanIs(iv, alWrap((i + 1)), n, b, dm1, hc1, vb1)
	}
}

// Block loop for `xa-air-r2u64-scan-is` (also records block-param defining blocks in `def-m`).
// local
func xaAirR2u64ScanBlks(blocks []any, b int64, nb int64, defM any, hcM any, vbM any) any {
	if (b >= nb) {
		return []any{defM, hcM, vbM}
	} else {
		blk := alVecRef(blocks, b)
		dm0 := xaAirR2u64BpDefs(xaAirBlkParams(blk), b, defM)
		iv := xaAirBlkInsts(blk)
		r := xaAirR2u64ScanIs(iv, 0, alLen(iv), b, dm0, hcM, vbM)
		return xaAirR2u64ScanBlks(blocks, alWrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r))
	}
}

// Records block-param defining blocks in `def-m`.
// local
func xaAirR2u64BpDefs(ps any, b int64, defM any) any {
	if (ps == nil) {
		return defM
	} else {
		return xaAirR2u64BpDefs(alTail(ps), b, alPut(defM, xaAirVParamName(alHead(ps)), alCons(b, nil)))
	}
}

// Matches binary instruction `ins` with `want-op` and `imm-want` (or two vars when `imm-want` is nil).
// local
func xaAirR2u64InsBin(ins any, wantOp any, immWant any) any {
	as := xaAirInstArgs(ins)
	if (!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), wantOp) && (xaListLen(as) == 2))) {
		return nil
	} else if (immWant == nil) {
		if (alEq(xaAirVOpTag(nth(0, as)), alSym("var")) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			return alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))
		} else {
			return nil
		}
	} else if (alEq(xaAirVOpTag(nth(0, as)), alSym("var")) && alEqual(nth(1, as), immWant)) {
		return xaAirVOpArg1(nth(0, as))
	} else if (alEq(xaAirVOpTag(nth(1, as)), alSym("var")) && alEqual(nth(0, as), immWant)) {
		return xaAirVOpArg1(nth(1, as))
	} else {
		return nil
	}
}

// Looks up `vn` in `(bid . ins)` map `def-m` and delegates to `xa-air-r2u64-ins-bin`.
func xaAirR2u64DefBin(defM any, vn any, wantOp any, immWant any) any {
	e := alGet(defM, vn)
	if ((e == nil) || (alTail(e) == nil)) {
		return nil
	} else {
		return xaAirR2u64InsBin(alTail(e), wantOp, immWant)
	}
}

// Collects exact-64-bit `i64-vec-ref` join diamonds across `blocks[b..nb)` into `dm-m` (keyed by join `p_val`).
// local
func xaAirR2u64FindDms(blocks []any, b int64, nb int64, blkidx any, instTgts any, factM any, inM any, dmM any) any {
	if (b >= nb) {
		return dmM
	} else {
		dm := xaAirR2u64MatchDiamond(blocks, b, blkidx, instTgts, factM)
		if (dm == nil) {
			return xaAirR2u64FindDms(blocks, alWrap((b + 1)), nb, blkidx, instTgts, factM, inM, dmM)
		} else {
			fb := nth(1, dm)
			cb := nth(2, dm)
			jb := nth(3, dm)
			slot := nth(4, dm)
			pnm := xaAirVParamName(nth(slot, xaAirBlkParams(alVecRef(blocks, jb))))
			fes := alGet(inM, fb)
			ces := alGet(inM, cb)
			ok := (pairp(fes) &&
				(alTail(fes) == nil) &&
				(alHead(alHead(fes)) == b) &&
				pairp(ces) &&
				(!(alHas(dmM, pnm))))
			return xaAirR2u64FindDms(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				instTgts,
				factM,
				inM,
				func() any { if alTruthy(ok) { return alPut(dmM, pnm, dm) }; return dmM }(),
			)
		}
	}
}

// Finds single-pred cold `rt_b_i64_vec_ref` join params `(pnm -> (list cb v-slow slot eargs b))` for Sub-Pass 2.
// local
func xaAirR2u64ExColdRefs(blocks []any, b int64, nb int64, inM any, instTgts any, factM any, dm0 any, crM any) any {
	if (b >= nb) {
		return crM
	} else {
		blk := alVecRef(blocks, b)
		es := alGet(inM, b)
		ps := xaAirBlkParams(blk)
		ok := alAnd(
			(b > 0),
			func() any {
				return alAnd(
					pairp(ps),
					func() any {
						return alAnd(
							pairp(es),
							func() any {
								return alAnd(
									(alTail(es) == nil),
									func() any {
										return alAnd(
											(!(alHas(instTgts, alStr(xaAirBlkName(blk))))),
											func() any {
												return alAnd(
													(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))),
													func() any {
														return alAnd(
															xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, alHead(alHead(es)))), "cold"),
															func() any {
																return func() any {
																	ctm := xaAirBlkTerm(alVecRef(blocks, alHead(alHead(es))))
																	return ((!(ctm == nil)) && alEqual(alStr(xaAirTermOp(ctm)), "jump"))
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
		cr0 := func() any { if (!alTruthy(ok)) { return crM }; return xaAirR2u64ExCrPs(ps, 0, alHead(alHead(es)), alTail(alHead(es)), b, blocks, factM, dm0, crM) }()
		cr1 := func() any { if (alLen(cr0) > alWrap((alLen(crM) + 1))) { return crM }; return cr0 }()
		return xaAirR2u64ExColdRefs(blocks, alWrap((b + 1)), nb, inM, instTgts, factM, dm0, cr1)
	}
}

// Helper checking params of single-cold-pred block `b` against `call.rt rt_b_i64_vec_ref` in `cb`.
// local
func xaAirR2u64ExCrPs(ps any, slot int64, cb int64, eargs any, b int64, blocks []any, factM any, dm0 any, crM any) any {
	if (ps == nil) {
		return crM
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		a := nth(slot, eargs)
		hit := alAnd(
			alEqual(alStr(xaAirVParamType(p)), "val"),
			func() any {
				return alAnd(
					(!(alHas(factM, pn))),
					func() any {
						return alAnd(
							(!(alHas(dm0, pn))),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(a), alSym("var")),
									func() any {
										return xaAirR2u64IsI64refDef(
											xaAirBlkInsts(alVecRef(blocks, cb)),
											0,
											alLen(xaAirBlkInsts(alVecRef(blocks, cb))),
											xaAirVOpArg1(a),
										)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirR2u64ExCrPs(
			alTail(ps),
			alWrap((slot + 1)),
			cb,
			eargs,
			b,
			blocks,
			factM,
			dm0,
			func() any { if alTruthy(hit) { return alPut(crM, pn, []any{cb, xaAirVOpArg1(a), slot, eargs, b}) }; return crM }(),
		)
	}
}

// True when `vn` is defined in `iv[i..n)` by `(call.rt (sym rt_b_i64_vec_ref) ...)`.
// local
func xaAirR2u64IsI64refDef(iv []any, i int64, n int64, vn any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(xaAirVDstName(alHead(ds)), vn) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "call.rt") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), "rt_b_i64_vec_ref")) {
			return true
		} else {
			return xaAirR2u64IsI64refDef(iv, alWrap((i + 1)), n, vn)
		}
	}
}

// True when every incoming edge at `slot` of `jb` is `v-fix`/`v-slow` (for diamond), in `w-m`, or `val (fix)`.
// local
func xaAirR2u64ExEdgesOk(edges any, slot int64, dm any, wM any, valtbl any, hcM any) any {
	if (edges == nil) {
		return true
	} else {
		e := alHead(edges)
		pb := alHead(e)
		a := nth(slot, alTail(e))
		ok := alOr(
			((!(dm == nil)) &&
				(((pb == nth(1, dm)) &&
						alEq(xaAirVOpTag(a), alSym("var")) &&
						alEqual(xaAirVOpArg1(a), nth(8, dm))) ||
					((pb == nth(2, dm)) &&
						alEq(xaAirVOpTag(a), alSym("var")) &&
						alEqual(xaAirVOpArg1(a), nth(9, dm))))),
			func() any {
				return alOr(
					(alEq(xaAirVOpTag(a), alSym("var")) && alHas(wM, xaAirVOpArg1(a))),
					func() any {
						return xaAirR2u64ValFixP(a, valtbl, hcM)
					},
				)
			},
		)
		if alTruthy(ok) {
			return xaAirR2u64ExEdgesOk(alTail(edges), slot, dm, wM, valtbl, hcM)
		} else {
			return nil
		}
	}
}

// Grows candidate Exact-64-bit web `w-m` through `l.select` and `val` block-params (fixed point).
// local
func xaAirR2u64ExGrowIs(iv []any, i int64, n int64, wM any, factM any, valtbl any, hcM any, chg any) any {
	if (i >= n) {
		return alCons(wM, chg)
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if (alTruthy(one) &&
			alEqual(op, "l.select") &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "val") &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(!(alHas(wM, d0))) &&
			(!(alHas(factM, d0))) &&
			(xaListLen(as) == 3) &&
			alTruthy(func() any {
				a := nth(1, as)
				b := nth(2, as)
				return alAnd(
					alOr(
						(alEq(xaAirVOpTag(a), alSym("var")) && alHas(wM, xaAirVOpArg1(a))),
						func() any {
							return xaAirR2u64ValFixP(a, valtbl, hcM)
						},
					),
					func() any {
						return alOr(
							(alEq(xaAirVOpTag(b), alSym("var")) && alHas(wM, xaAirVOpArg1(b))),
							func() any {
								return xaAirR2u64ValFixP(b, valtbl, hcM)
							},
						)
					},
				)
			}())) {
			return xaAirR2u64ExGrowIs(
				iv,
				alWrap((i + 1)),
				n,
				alPut(wM, d0, alSym("sel")),
				factM,
				valtbl,
				hcM,
				true,
			)
		} else {
			return xaAirR2u64ExGrowIs(iv, alWrap((i + 1)), n, wM, factM, valtbl, hcM, chg)
		}
	}
}

// One pass of `w-m` growth over all blocks (selects + `val` join block params).
// local
func xaAirR2u64ExGrowBlks(blocks []any, b int64, nb int64, inM any, instTgts any, factM any, valtbl any, hcM any, wM any, chg any) any {
	if (b >= nb) {
		return alCons(wM, chg)
	} else {
		blk := alVecRef(blocks, b)
		bn := alStr(xaAirBlkName(blk))
		es := alGet(inM, b)
		w1 := func() any {
			if ((b == 0) ||
				(es == nil) ||
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
				alHas(instTgts, bn)) {
				return alCons(wM, chg)
			} else {
				return xaAirR2u64ExGrowPs(xaAirBlkParams(blk), 0, es, factM, valtbl, hcM, wM, chg)
			}
		}()
		iv := xaAirBlkInsts(blk)
		w2 := xaAirR2u64ExGrowIs(iv, 0, alLen(iv), alHead(w1), factM, valtbl, hcM, alTail(w1))
		return xaAirR2u64ExGrowBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			inM,
			instTgts,
			factM,
			valtbl,
			hcM,
			alHead(w2),
			alTail(w2),
		)
	}
}

// Helper adding eligible `val` block-params into `w-m`.
// local
func xaAirR2u64ExGrowPs(ps any, slot int64, es any, factM any, valtbl any, hcM any, wM any, chg any) any {
	if (ps == nil) {
		return alCons(wM, chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		ok := alAnd(
			alEqual(alStr(xaAirVParamType(p)), "val"),
			func() any {
				return alAnd(
					(!(alHas(wM, pn))),
					func() any {
						return alAnd(
							(!(alHas(factM, pn))),
							func() any {
								return xaAirR2u64ExEdgesOk(es, slot, nil, wM, valtbl, hcM)
							},
						)
					},
				)
			},
		)
		return xaAirR2u64ExGrowPs(
			alTail(ps),
			alWrap((slot + 1)),
			es,
			factM,
			valtbl,
			hcM,
			func() any { if alTruthy(ok) { return alPut(wM, pn, alCons(alSym("phi"), slot)) }; return wM }(),
			alOr(chg, func() any { return ok }),
		)
	}
}

// Scans block `iv[i..n)` for `(d i64) = (l.sar (var w) 3)` fed to an `i64` `l.storex`/`l.store`, returning `d`.
// local
func xaAirR2u64FindStSar(iv []any, i int64, n int64, w any, sarv any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		na := xaListLen(as)
		if ((sarv == nil) &&
			alEqual(op, "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(na == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), w) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 3})) {
			return xaAirR2u64FindStSar(iv, alWrap((i + 1)), n, w, xaAirVDstName(alHead(ds)))
		} else if ((!(sarv == nil)) &&
			((alEqual(op, "l.storex") && (na >= 5)) || (alEqual(op, "l.store") && (na == 4))) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alTruthy(func() any {
				vo := nth(alWrap((na - 1)), as)
				return (alEq(xaAirVOpTag(vo), alSym("var")) && alEqual(xaAirVOpArg1(vo), sarv))
			}())) {
			return sarv
		} else {
			return xaAirR2u64FindStSar(iv, alWrap((i + 1)), n, w, sarv)
		}
	}
}

// Scans block `iv[i..n)` for a matching `call.rt` (`iset` or generic compare) consuming `va` (and `vb` if non-nil).
// local
func xaAirR2u64HasRtCall(iv []any, i int64, n int64, cmpOp any, va any, vb any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call.rt") &&
			pairp(as) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-sym")) &&
			alTruthy(func() any {
				rn := alStr(xaAirVOpArg1(nth(0, as)))
				if (cmpOp == nil) {
					return ((xaListLen(as) == 4) &&
						(alEqual(rn, "rt_fbip_i64_vec_set") || alEqual(rn, "rt_b_i64_vec_set")) &&
						alEq(xaAirVOpTag(nth(3, as)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(3, as)), va))
				} else {
					return ((xaListLen(as) == 3) &&
						alEqual(xaAirR2u64GenCmpOp(rn), cmpOp) &&
						alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(1, as)), va) &&
						alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(2, as)), vb))
				}
			}())) {
			return true
		} else {
			return xaAirR2u64HasRtCall(iv, alWrap((i + 1)), n, cmpOp, va, vb)
		}
	}
}

// Finds `(cmp-dst cmp-op swapped-p)` matching `(l.lt/le/gt/ge/eq w0 w1)` in `iv[i..n)`.
// local
func xaAirR2u64FindFcmp(iv []any, i int64, n int64, w0 any, w1 any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			(alEqual(op, "l.lt") ||
				alEqual(op, "l.le") ||
				alEqual(op, "l.gt") ||
				alEqual(op, "l.ge") ||
				alEqual(op, "l.eq")) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			a0 := xaAirVOpArg1(nth(0, as))
			a1 := xaAirVOpArg1(nth(1, as))
			if (alEqual(a0, w0) && alEqual(a1, w1)) {
				return []any{xaAirVDstName(alHead(ds)), op, nil}
			} else if (alEqual(a0, w1) && alEqual(a1, w0)) {
				return []any{xaAirVDstName(alHead(ds)), op, true}
			} else {
				return xaAirR2u64FindFcmp(iv, alWrap((i + 1)), n, w0, w1)
			}
		} else {
			return xaAirR2u64FindFcmp(iv, alWrap((i + 1)), n, w0, w1)
		}
	}
}

// Finds `(cmp-dst cmp-op q swapped-p)` matching `(l.lt/le/gt/ge/eq w (i 8*q))` or `((i 8*q) w)` with `fit61(q)`.
// local
func xaAirR2u64FindFcmpC(iv []any, i int64, n int64, w any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			(alEqual(op, "l.lt") ||
				alEqual(op, "l.le") ||
				alEqual(op, "l.gt") ||
				alEqual(op, "l.ge") ||
				alEqual(op, "l.eq"))) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			if (alEq(xaAirVOpTag(a0), alSym("var")) &&
				alEqual(xaAirVOpArg1(a0), w) &&
				alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				alTruthy(func() any {
					c := xaAirVOpArg1(a1)
					return alAnd(
						numberp(c),
						func() any {
							return alAnd(
								(!f64p(c)),
								func() any {
									return alAnd((alMod(c, 8) == 0), func() any { return xaAirLFixnumFits(alDiv(c, 8)) })
								},
							)
						},
					)
				}())) {
				return []any{xaAirVDstName(alHead(ds)), op, alDiv(xaAirVOpArg1(a1), 8), nil}
			} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
				alEqual(xaAirVOpArg1(a1), w) &&
				alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				alTruthy(func() any {
					c := xaAirVOpArg1(a0)
					return alAnd(
						numberp(c),
						func() any {
							return alAnd(
								(!f64p(c)),
								func() any {
									return alAnd((alMod(c, 8) == 0), func() any { return xaAirLFixnumFits(alDiv(c, 8)) })
								},
							)
						},
					)
				}())) {
				return []any{xaAirVDstName(alHead(ds)), op, alDiv(xaAirVOpArg1(a0), 8), true}
			} else {
				return xaAirR2u64FindFcmpC(iv, alWrap((i + 1)), n, w)
			}
		} else {
			return xaAirR2u64FindFcmpC(iv, alWrap((i + 1)), n, w)
		}
	}
}

// Scans block `iv[i..n)` for single-var generic compare `call.rt` (`va` in slot 1 if not swapped, slot 2 if swapped)
// whose other operand is an `h.const` fixnum equal to `q`.
// local
func xaAirR2u64HasRtCmp1(iv []any, i int64, n int64, cmpOp any, va any, q any, hcM any, swapped any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		s := func() any { if alTruthy(swapped) { return 2 }; return 1 }()
		o := func() any { if alTruthy(swapped) { return 1 }; return 2 }()
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "call.rt") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-sym")) &&
			alEqual(xaAirR2u64GenCmpOp(alStr(xaAirVOpArg1(nth(0, as)))), cmpOp) &&
			alEq(xaAirVOpTag(nth(s, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(s, as)), va) &&
			alEq(xaAirVOpTag(nth(o, as)), alSym("var")) &&
			alHas(hcM, xaAirVOpArg1(nth(o, as))) &&
			(alGet(hcM, xaAirVOpArg1(nth(o, as))) == q)) {
			return true
		} else {
			return xaAirR2u64HasRtCmp1(iv, alWrap((i + 1)), n, cmpOp, va, q, hcM, swapped)
		}
	}
}

// Collects verified `i64-vec-set` and generic-compare uses of `w-m` across `blocks[b..nb)`.
// local
func xaAirR2u64ExUses(blocks []any, b int64, nb int64, blkidx any, inM any, defM any, vbM any, hcM any, wM any, gcM any, isM any, wok any, gs any) any {
	if (b >= nb) {
		return []any{gcM, isM, wok, gs}
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		brOk := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil))
		eqv := func() any { if alTruthy(brOk) { return xaAirVOpArg1(nth(0, tas)) }; return nil }()
		fb := func() any { if alTruthy(brOk) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
		sb := func() any { if alTruthy(brOk) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		andv := func() any { if (eqv == nil) { return nil }; return xaAirR2u64DefBin(defM, eqv, "l.eq", []any{alSym("imm-i"), 0}) }()
		srcv := func() any { if (andv == nil) { return nil }; return xaAirR2u64DefBin(defM, andv, "l.and", []any{alSym("imm-i"), 7}) }()
		f1 := alAnd(
			(!(fb == nil)),
			func() any {
				return alAnd(
					(!(sb == nil)),
					func() any {
						return alAnd(
							(!(fb == sb)),
							func() any {
								return func() any {
									fe := alGet(inM, fb)
									return (pairp(fe) && (alTail(fe) == nil) && (alHead(alHead(fe)) == b))
								}()
							},
						)
					},
				)
			},
		)
		if ((srcv == nil) || (!alTruthy(f1))) {
			return xaAirR2u64ExUses(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				inM,
				defM,
				vbM,
				hcM,
				wM,
				gcM,
				isM,
				wok,
				gs,
			)
		} else {
			vn := alGet(vbM, srcv)
			opair := func() any { if (vn == nil) { return xaAirR2u64DefBin(defM, srcv, "l.or", nil) }; return nil }()
			if ((!(vn == nil)) && alHas(wM, vn)) {
				siv := xaAirBlkInsts(alVecRef(blocks, fb))
				civ := xaAirBlkInsts(alVecRef(blocks, sb))
				sarv := func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, sb)), "cold")) { return xaAirR2u64FindStSar(siv, 0, alLen(siv), srcv, nil) }; return nil }()
				s1 := func() any {
					se := alGet(inM, sb)
					return (pairp(se) && (alTail(se) == nil) && (alHead(alHead(se)) == b))
				}()
				cmc := func() any { if ((sarv == nil) && alTruthy(s1)) { return xaAirR2u64FindFcmpC(siv, 0, alLen(siv), srcv) }; return nil }()
				if ((!(sarv == nil)) && alTruthy(xaAirR2u64HasRtCall(civ, 0, alLen(civ), nil, vn, nil))) {
					return xaAirR2u64ExUses(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						inM,
						defM,
						vbM,
						hcM,
						wM,
						gcM,
						alPut(isM, b, []any{eqv, sarv, b, fb, sb, srcv}),
						alPut(alPut(alPut(wok, srcv, alSym("is")), sarv, true), andv, true),
						gs,
					)
				} else if ((!(cmc == nil)) &&
					alTruthy(xaAirR2u64HasRtCmp1(civ, 0, alLen(civ), nth(1, cmc), vn, nth(2, cmc), hcM, nth(3, cmc)))) {
					return xaAirR2u64ExUses(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						inM,
						defM,
						vbM,
						hcM,
						wM,
						alPut(gcM, b, []any{
							eqv,
							nil,
							srcv,
							nil,
							vn,
							[]any{alSym("imm-i"), nth(2, cmc)},
							nth(0, cmc),
							nth(1, cmc),
							nth(3, cmc),
							b,
							fb,
							sb,
						}),
						isM,
						alPut(alPut(alPut(wok, srcv, alSym("gc")), andv, true), nth(0, cmc), true),
						alPut(gs, sb, true),
					)
				} else {
					return xaAirR2u64ExUses(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						inM,
						defM,
						vbM,
						hcM,
						wM,
						gcM,
						isM,
						wok,
						gs,
					)
				}
			} else if (pairp(opair) &&
				alTruthy(func() any {
					se := alGet(inM, sb)
					return (pairp(se) && (alTail(se) == nil) && (alHead(alHead(se)) == b))
				}())) {
				w0 := alHead(opair)
				w1 := alTail(opair)
				v0 := alGet(vbM, w0)
				v1 := alGet(vbM, w1)
				fiv := xaAirBlkInsts(alVecRef(blocks, fb))
				cm := func() any { if (alTruthy(v0) && alTruthy(v1) && (alHas(wM, v0) || alHas(wM, v1))) { return xaAirR2u64FindFcmp(fiv, 0, alLen(fiv), w0, w1) }; return nil }()
				va := func() any { if (alTruthy(cm) && alTruthy(nth(2, cm))) { return v1 }; return v0 }()
				vb := func() any { if (alTruthy(cm) && alTruthy(nth(2, cm))) { return v0 }; return v1 }()
				wa := func() any { if (alTruthy(cm) && alTruthy(nth(2, cm))) { return w1 }; return w0 }()
				wb := func() any { if (alTruthy(cm) && alTruthy(nth(2, cm))) { return w0 }; return w1 }()
				siv := xaAirBlkInsts(alVecRef(blocks, sb))
				if (alTruthy(cm) && alTruthy(xaAirR2u64HasRtCall(siv, 0, alLen(siv), nth(1, cm), va, vb))) {
					wo1 := alPut(alPut(alPut(wok, srcv, true), andv, true), nth(0, cm), true)
					wo2 := func() any { if alHas(wM, va) { return alPut(wo1, wa, alSym("gc")) }; return wo1 }()
					wo3 := func() any { if alHas(wM, vb) { return alPut(wo2, wb, alSym("gc")) }; return wo2 }()
					return xaAirR2u64ExUses(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						inM,
						defM,
						vbM,
						hcM,
						wM,
						alPut(gcM, b, []any{eqv, srcv, wa, wb, va, vb, nth(0, cm), nth(1, cm), nil, b, fb, sb}),
						isM,
						wo3,
						alPut(gs, sb, true),
					)
				} else {
					return xaAirR2u64ExUses(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						inM,
						defM,
						vbM,
						hcM,
						wM,
						gcM,
						isM,
						wok,
						gs,
					)
				}
			} else {
				return xaAirR2u64ExUses(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					inM,
					defM,
					vbM,
					hcM,
					wM,
					gcM,
					isM,
					wok,
					gs,
				)
			}
		}
	}
}

// Collects all `w-m` vars whose uses (or `l.val.bits` temps) appear in unverified operands.
// local
func xaAirR2u64ExBadOps(ops any, wM any, vbM any, badM any) any {
	if (ops == nil) {
		return badM
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("var")) {
			vn := xaAirVOpArg1(op)
			ov := alGet(vbM, vn)
			if alHas(wM, vn) {
				return xaAirR2u64ExBadOps(alTail(ops), wM, vbM, alPut(badM, vn, true))
			} else if ((!(ov == nil)) && alHas(wM, ov)) {
				return xaAirR2u64ExBadOps(alTail(ops), wM, vbM, alPut(badM, ov, true))
			} else {
				return xaAirR2u64ExBadOps(alTail(ops), wM, vbM, badM)
			}
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR2u64ExBadOps(xaAppendFast(nth(2, op), alTail(ops)), wM, vbM, badM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR2u64ExBadOps(alCons(nth(2, op), alTail(ops)), wM, vbM, badM)
		} else {
			return xaAirR2u64ExBadOps(alTail(ops), wM, vbM, badM)
		}
	}
}

// Validates instruction and terminator uses across all blocks for Sub-Pass 2.
// local
func xaAirR2u64ExChkIs(iv []any, i int64, n int64, coldP any, scmpP any, wM any, vbM any, wok any, badM any) any {
	if (i >= n) {
		return badM
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		ok := alOr(
			alAnd(one, func() any { return (alEqual(op, "l.select") && alHas(wM, d0)) }),
			func() any {
				return alOr(
					alAnd(
						one,
						func() any {
							return (alHas(wok, d0) &&
								(alEqual(op, "l.val.bits") ||
									alEqual(op, "l.or") ||
									alEqual(op, "l.and") ||
									alEqual(op, "l.sar") ||
									alEqual(op, "l.lt") ||
									alEqual(op, "l.le") ||
									alEqual(op, "l.gt") ||
									alEqual(op, "l.ge") ||
									alEqual(op, "l.eq")))
						},
					),
					func() any {
						return alAnd(
							alEqual(op, "call.rt"),
							func() any {
								return alAnd(
									pairp(as),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")),
											func() any {
												return func() any {
													rn := alStr(xaAirVOpArg1(alHead(as)))
													return alOr(
														alAnd(
															coldP,
															func() any {
																return (alEqual(rn, "rt_fbip_i64_vec_set") || alEqual(rn, "rt_b_i64_vec_set"))
															},
														),
														func() any {
															return alAnd(
																alOr(coldP, func() any { return scmpP }),
																func() any {
																	return (!(xaAirR2u64GenCmpOp(rn) == nil))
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
		return xaAirR2u64ExChkIs(
			iv,
			alWrap((i + 1)),
			n,
			coldP,
			scmpP,
			wM,
			vbM,
			wok,
			func() any { if alTruthy(ok) { return badM }; return xaAirR2u64ExBadOps(as, wM, vbM, badM) }(),
		)
	}
}

// Validates terminator `blk-ref` args against `w-m` block params.
// local
func xaAirR2u64ExChkBref(targs any, bps any, wM any, vbM any, badM any) any {
	if (targs == nil) {
		return badM
	} else {
		a := alHead(targs)
		pn := func() any { if pairp(bps) { return xaAirVParamName(alHead(bps)) }; return nil }()
		ok := ((!(pn == nil)) &&
			alHas(wM, pn) &&
			alEq(xaAirVOpTag(a), alSym("var")) &&
			alHas(wM, xaAirVOpArg1(a)))
		return xaAirR2u64ExChkBref(
			alTail(targs),
			func() any { if pairp(bps) { return alTail(bps) }; return nil }(),
			wM,
			vbM,
			func() any { if alTruthy(ok) { return badM }; return xaAirR2u64ExBadOps([]any{a}, wM, vbM, badM) }(),
		)
	}
}

// Validates all terminator operands of one block for Sub-Pass 2.
// local
func xaAirR2u64ExChkTerm(ops any, blkidx any, blocks []any, wM any, vbM any, badM any) any {
	if (ops == nil) {
		return badM
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			tid := alGet(blkidx, alStr(xaAirVOpArg1(op)))
			bps := func() any { if (tid == nil) { return nil }; return xaAirBlkParams(alVecRef(blocks, tid)) }()
			return xaAirR2u64ExChkTerm(
				alTail(ops),
				blkidx,
				blocks,
				wM,
				vbM,
				xaAirR2u64ExChkBref(xaAirVOpArg2(op), bps, wM, vbM, badM),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR2u64ExChkTerm(alCons(nth(2, op), alTail(ops)), blkidx, blocks, wM, vbM, badM)
		} else {
			return xaAirR2u64ExChkTerm(
				alTail(ops),
				blkidx,
				blocks,
				wM,
				vbM,
				xaAirR2u64ExBadOps([]any{op}, wM, vbM, badM),
			)
		}
	}
}

// Scans all blocks checking every use of `w-m` vars and their `l.val.bits` temps.
// local
func xaAirR2u64ExChkBlks(blocks []any, b int64, nb int64, blkidx any, wM any, vbM any, wok any, gs any, badM any) any {
	if (b >= nb) {
		return badM
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		b1 := xaAirR2u64ExChkIs(
			iv,
			0,
			alLen(iv),
			xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"),
			alHas(gs, b),
			wM,
			vbM,
			wok,
			badM,
		)
		tm := xaAirBlkTerm(blk)
		return xaAirR2u64ExChkBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			wM,
			vbM,
			wok,
			gs,
			func() any { if (tm == nil) { return b1 }; return xaAirR2u64ExChkTerm(xaAirTermArgs(tm), blkidx, blocks, wM, vbM, b1) }(),
		)
	}
}

// Prunes `bad-m` and producer-invalidated members from `w-m`.
// local
func xaAirR2u64ExPruneKs(ks any, badM any, dmM any, defM any, inM any, valtbl any, hcM any, wM any, acc any, chg any) any {
	if (ks == nil) {
		return alCons(acc, chg)
	} else {
		k := alHead(ks)
		kind := alGet(wM, k)
		drop := func() any {
			if alHas(badM, k) {
				return true
			} else if alEq(kind, alSym("sel")) {
				as := xaAirInstArgs(alTail(alGet(defM, k)))
				a := nth(1, as)
				b := nth(2, as)
				return (!(((alEq(xaAirVOpTag(a), alSym("var")) &&
							alHas(wM, xaAirVOpArg1(a)) &&
							(!(alHas(badM, xaAirVOpArg1(a))))) ||
						alTruthy(xaAirR2u64ValFixP(a, valtbl, hcM))) &&
					((alEq(xaAirVOpTag(b), alSym("var")) &&
							alHas(wM, xaAirVOpArg1(b)) &&
							(!(alHas(badM, xaAirVOpArg1(b))))) ||
						alTruthy(xaAirR2u64ValFixP(b, valtbl, hcM)))))
			} else if alEq(kind, alSym("dm")) {
				dm := alGet(dmM, k)
				return (!(alTruthy(xaAirR2u64ExEdgesOk(alGet(inM, nth(3, dm)), nth(4, dm), dm, wM, valtbl, hcM))))
			} else if alEq(kind, alSym("cr")) {
				return nil
			} else {
				return (!(alTruthy(xaAirR2u64ExEdgesOk(alGet(inM, alHead(alGet(defM, k))), alTail(kind), nil, wM, valtbl, hcM))))
			}
		}()
		return xaAirR2u64ExPruneKs(
			alTail(ks),
			badM,
			dmM,
			defM,
			inM,
			valtbl,
			hcM,
			wM,
			func() any { if alTruthy(drop) { return acc }; return alPut(acc, k, kind) }(),
			alOr(chg, func() any { return drop }),
		)
	}
}

// Prunes candidate Exact-64-bit web `w-m` to a verified closed fixpoint.
// local
func xaAirR2u64ExFixpoint(blocks []any, nb int64, blkidx any, inM any, dmM any, defM any, vbM any, valtbl any, hcM any, tq any, wM any, rem int64) any {
	if ((alLen(wM) == 0) || (rem <= 0)) {
		return []any{map[any]any{}, map[any]any{}, map[any]any{}}
	} else {
		ur := xaAirR2u64ExUses(
			blocks,
			0,
			nb,
			blkidx,
			inM,
			defM,
			vbM,
			hcM,
			wM,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		bad0 := xaAirR2u64ExChkBlks(blocks, 0, nb, blkidx, wM, vbM, nth(2, ur), nth(3, ur), map[any]any{})
		bad := xaAirR2u64GdBad(
			mapKeys(nth(1, ur)),
			nth(1, ur),
			defM,
			vbM,
			wM,
			tq,
			0,
			xaAirR2u64GdBad(mapKeys(nth(0, ur)), nth(0, ur), defM, vbM, wM, tq, 1, bad0),
		)
		pr := xaAirR2u64ExPruneKs(mapKeys(wM), bad, dmM, defM, inM, valtbl, hcM, wM, map[any]any{}, nil)
		if (!alTruthy(alTail(pr))) {
			return []any{wM, nth(0, ur), nth(1, ur)}
		} else {
			return xaAirR2u64ExFixpoint(
				blocks,
				nb,
				blkidx,
				inM,
				dmM,
				defM,
				vbM,
				valtbl,
				hcM,
				tq,
				alHead(pr),
				alWrap((rem - 1)),
			)
		}
	}
}

// Allocates fresh raw `i64` twin names for every `v` in `ks`.
// local
func xaAirR2u64ExAllocRaw(ks any, valtbl any, tid int64, rmap any) any {
	if (ks == nil) {
		return alCons(rmap, tid)
	} else {
		fr := xaAirOptFreshVar("_ex64_", tid, valtbl)
		return xaAirR2u64ExAllocRaw(alTail(ks), valtbl, alTail(fr), alPut(rmap, alHead(ks), alHead(fr)))
	}
}

// Resolves a `val` operand `opnd` to an exact raw `i64` operand via `rmap`/`hc-m` or `val.bits + sar 3`.
// local
func xaAirR2u64ExRawOp(opnd any, rmap any, hcM any, valtbl any, tid int64, prep any) any {
	vn := func() any { if alEq(xaAirVOpTag(opnd), alSym("var")) { return xaAirVOpArg1(opnd) }; return nil }()
	if ((!(vn == nil)) && alHas(rmap, vn)) {
		return []any{[]any{alSym("var"), alGet(rmap, vn)}, prep, tid}
	} else if ((!(vn == nil)) && alHas(hcM, vn)) {
		return []any{[]any{alSym("imm-i"), alGet(hcM, vn)}, prep, tid}
	} else {
		f1 := xaAirOptFreshVar("_exb_", tid, valtbl)
		f2 := xaAirOptFreshVar("_exr_", alTail(f1), valtbl)
		i1 := xaAirMkInst([]any{[]any{alHead(f1), "i64"}}, "l.val.bits", []any{opnd}, nil, nil, nil)
		i2 := xaAirMkInst(
			[]any{[]any{alHead(f2), "i64"}},
			"l.sar",
			[]any{[]any{alSym("var"), alHead(f1)}, []any{alSym("imm-i"), 3}},
			nil,
			nil,
			nil,
		)
		return []any{[]any{alSym("var"), alHead(f2)}, alCons(i2, alCons(i1, prep)), alTail(f2)}
	}
}

// Rewrites block params and terminator edge args for Sub-Pass 2.
// local
func xaAirR2u64ExRwPs(ps any, rmap any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		return xaAirR2u64ExRwPs(
			alTail(ps),
			rmap,
			alCons(func() any { if alHas(rmap, pn) { return []any{alGet(rmap, pn), "i64", nil} }; return p }(), acc),
		)
	}
}

// Rewrites edge arg list `targs` targeting `rmap` block params.
// local
func xaAirR2u64ExRwEargs(targs any, bps any, rmap any, hcM any, valtbl any, tid int64, prep any, acc any) any {
	if (targs == nil) {
		return []any{reverse(acc), prep, tid}
	} else {
		a := alHead(targs)
		pn := func() any { if pairp(bps) { return xaAirVParamName(alHead(bps)) }; return nil }()
		if ((!(pn == nil)) && alHas(rmap, pn)) {
			rr := xaAirR2u64ExRawOp(a, rmap, hcM, valtbl, tid, prep)
			return xaAirR2u64ExRwEargs(
				alTail(targs),
				alTail(bps),
				rmap,
				hcM,
				valtbl,
				nth(2, rr),
				nth(1, rr),
				alCons(nth(0, rr), acc),
			)
		} else {
			return xaAirR2u64ExRwEargs(
				alTail(targs),
				func() any { if pairp(bps) { return alTail(bps) }; return nil }(),
				rmap,
				hcM,
				valtbl,
				tid,
				prep,
				alCons(a, acc),
			)
		}
	}
}

// Rewrites one `blk-ref` operand targeting `rmap` block params.
// local
func xaAirR2u64ExRwBref(op any, blkidx any, blocks []any, rmap any, hcM any, valtbl any, tid int64, prep any) any {
	tb := alGet(blkidx, alStr(xaAirVOpArg1(op)))
	bps := func() any { if (tb == nil) { return nil }; return xaAirBlkParams(alVecRef(blocks, tb)) }()
	er := xaAirR2u64ExRwEargs(xaAirVOpArg2(op), bps, rmap, hcM, valtbl, tid, prep, nil)
	return []any{[]any{alSym("blk-ref"), xaAirVOpArg1(op), nth(0, er)}, nth(1, er), nth(2, er)}
}

// Rewrites terminator operands targeting `rmap` block params.
// local
func xaAirR2u64ExRwTops(ops any, blkidx any, blocks []any, rmap any, hcM any, valtbl any, tid int64, prep any, acc any) any {
	if (ops == nil) {
		return []any{reverse(acc), prep, tid}
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			er := xaAirR2u64ExRwBref(op, blkidx, blocks, rmap, hcM, valtbl, tid, prep)
			return xaAirR2u64ExRwTops(
				alTail(ops),
				blkidx,
				blocks,
				rmap,
				hcM,
				valtbl,
				nth(2, er),
				nth(1, er),
				alCons(nth(0, er), acc),
			)
		} else if (alEq(tg, alSym("sw-arm")) && alEq(xaAirVOpTag(nth(2, op)), alSym("blk-ref"))) {
			er := xaAirR2u64ExRwBref(nth(2, op), blkidx, blocks, rmap, hcM, valtbl, tid, prep)
			return xaAirR2u64ExRwTops(
				alTail(ops),
				blkidx,
				blocks,
				rmap,
				hcM,
				valtbl,
				nth(2, er),
				nth(1, er),
				alCons([]any{alSym("sw-arm"), nth(1, op), nth(0, er)}, acc),
			)
		} else {
			return xaAirR2u64ExRwTops(alTail(ops), blkidx, blocks, rmap, hcM, valtbl, tid, prep, alCons(op, acc))
		}
	}
}

// Boxes any `rmap` arg in a cold `call.rt` arg list via `(call.rt rt_i64_to_val raw)`.
// local
func xaAirR2u64ExBoxArgs(as any, rmap any, valtbl any, tid int64, prep any, acc any) any {
	if (as == nil) {
		return []any{reverse(acc), prep, tid}
	} else {
		a := alHead(as)
		if (alEq(xaAirVOpTag(a), alSym("var")) && alHas(rmap, xaAirVOpArg1(a))) {
			fr := xaAirOptFreshVar("_exbx_", tid, valtbl)
			bi := xaAirMkInst(
				[]any{[]any{alHead(fr), "val"}},
				"call.rt",
				[]any{
					[]any{alSym("imm-sym"), "rt_i64_to_val"},
					[]any{alSym("var"), alGet(rmap, xaAirVOpArg1(a))},
				},
				nil,
				nil,
				nil,
			)
			return xaAirR2u64ExBoxArgs(
				alTail(as),
				rmap,
				valtbl,
				alTail(fr),
				alCons(bi, prep),
				alCons([]any{alSym("var"), alHead(fr)}, acc),
			)
		} else {
			return xaAirR2u64ExBoxArgs(alTail(as), rmap, valtbl, tid, prep, alCons(a, acc))
		}
	}
}

// Rewrites one block's instructions for Sub-Pass 2.
// local
func xaAirR2u64ExRwIs(iv []any, i int64, n int64, rmap any, hcM any, valtbl any, foldEq any, sarSub any, gcOr any, gcCmp any, coldV any, tid int64, acc any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), tid)
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if (alTruthy(one) && alEqual(op, "l.select") && alHas(rmap, d0)) {
			r1 := xaAirR2u64ExRawOp(nth(1, as), rmap, hcM, valtbl, tid, acc)
			r2 := xaAirR2u64ExRawOp(nth(2, as), rmap, hcM, valtbl, nth(2, r1), nth(1, r1))
			ni := xaAirMkInst(
				[]any{[]any{alGet(rmap, d0), "i64"}},
				"l.select",
				[]any{nth(0, as), nth(0, r1), nth(0, r2)},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				nth(2, r2),
				alCons(ni, nth(1, r2)),
			)
		} else if (alTruthy(one) && alHas(foldEq, d0)) {
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				tid,
				alCons(xaAirMkInst(
					ds,
					"l.eq",
					[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
					nil,
					xaAirInstSrc(ins),
					nil,
				), acc),
			)
		} else if (alTruthy(one) && (alHas(sarSub, d0) || alHas(gcOr, d0))) {
			tvar := func() any { if alHas(sarSub, d0) { return alGet(sarSub, d0) }; return alGet(gcOr, d0) }()
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				tid,
				alCons(xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("var"), tvar}, []any{alSym("imm-i"), 0}},
					nil,
					xaAirInstSrc(ins),
					nil,
				), acc),
			)
		} else if (alTruthy(one) && alHas(gcCmp, d0)) {
			ci := alGet(gcCmp, d0)
			a0 := nth(1, ci)
			a1 := nth(2, ci)
			r1 := func() any {
				if alEq(alHead(a0), alSym("raw")) {
					return []any{alTail(a0), acc, tid}
				} else {
					fr := xaAirOptFreshVar("_excr_", tid, valtbl)
					return []any{
						[]any{alSym("var"), alHead(fr)},
						alCons(xaAirMkInst(
							[]any{[]any{alHead(fr), "i64"}},
							"l.sar",
							[]any{alTail(a0), []any{alSym("imm-i"), 3}},
							nil,
							nil,
							nil,
						), acc),
						alTail(fr),
					}
				}
			}()
			r2 := func() any {
				if alEq(alHead(a1), alSym("raw")) {
					return []any{alTail(a1), nth(1, r1), nth(2, r1)}
				} else {
					fr := xaAirOptFreshVar("_excr_", nth(2, r1), valtbl)
					return []any{
						[]any{alSym("var"), alHead(fr)},
						alCons(xaAirMkInst(
							[]any{[]any{alHead(fr), "i64"}},
							"l.sar",
							[]any{alTail(a1), []any{alSym("imm-i"), 3}},
							nil,
							nil,
							nil,
						), nth(1, r1)),
						alTail(fr),
					}
				}
			}()
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				nth(2, r2),
				alCons(xaAirMkInst(ds, nth(0, ci), []any{nth(0, r1), nth(0, r2)}, nil, xaAirInstSrc(ins), nil), nth(1, r2)),
			)
		} else if (alTruthy(one) && (!(coldV == nil)) && alEqual(d0, alHead(coldV))) {
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				tid,
				alCons(xaAirMkInst(
					[]any{[]any{alTail(coldV), "i64"}},
					"call.rt",
					[]any{[]any{alSym("imm-sym"), "rt_val_to_raw_i64"}, []any{alSym("var"), d0}},
					nil,
					xaAirInstSrc(ins),
					nil,
				), alCons(ins, acc)),
			)
		} else if alEqual(op, "call.rt") {
			br := xaAirR2u64ExBoxArgs(as, rmap, valtbl, tid, acc, nil)
			ni := func() any { if alEq(nth(1, br), acc) { return ins }; return xaAirMkInst(ds, op, nth(0, br), xaAirInstFacts(ins), xaAirInstSrc(ins), xaAirInstAttrs(ins)) }()
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				nth(2, br),
				alCons(ni, nth(1, br)),
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.val.bits") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(rmap, xaAirVOpArg1(alHead(as)))) {
			f1 := xaAirOptFreshVar("_exnf_", tid, valtbl)
			f2 := xaAirOptFreshVar("_exnc_", alTail(f1), valtbl)
			rv := []any{alSym("var"), alGet(rmap, xaAirVOpArg1(alHead(as)))}
			i1 := xaAirMkInst(
				[]any{[]any{alHead(f1), "i64"}},
				"l.add",
				[]any{rv, []any{alSym("imm-i"), 1152921504606846976}},
				nil,
				nil,
				nil,
			)
			i2 := xaAirMkInst(
				[]any{[]any{alHead(f2), "b1"}},
				"l.ugt",
				[]any{[]any{alSym("var"), alHead(f1)}, []any{alSym("imm-i"), 2305843009213693951}},
				nil,
				nil,
				nil,
			)
			i3 := xaAirMkInst(
				ds,
				"l.zext",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(f2)}},
				nil,
				nil,
				nil,
			)
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				alTail(f2),
				alCons(i3, alCons(i2, alCons(i1, acc))),
			)
		} else {
			return xaAirR2u64ExRwIs(
				iv,
				alWrap((i + 1)),
				n,
				rmap,
				hcM,
				valtbl,
				foldEq,
				sarSub,
				gcOr,
				gcCmp,
				coldV,
				tid,
				alCons(ins, acc),
			)
		}
	}
}

// Prepares generic-compare, `iset`, and diamond rewrite maps for Sub-Pass 2.
// local
func xaAirR2u64ExPrepGc(ks any, gcM any, rmap any, valtbl any, hcM any, foldEq any, gcOr any, gcCmp any) any {
	if (ks == nil) {
		return []any{foldEq, gcOr, gcCmp}
	} else {
		gc := alGet(gcM, alHead(ks))
		eqv := nth(0, gc)
		orv := nth(1, gc)
		wa := nth(2, gc)
		wb := nth(3, gc)
		va := nth(4, gc)
		vb := nth(5, gc)
		cdst := nth(6, gc)
		cop := nth(7, gc)
		sw := nth(8, gc)
		if (wb == nil) {
			ra := alCons(alSym("raw"), []any{alSym("var"), alGet(rmap, va)})
			rc := alCons(alSym("raw"), vb)
			return xaAirR2u64ExPrepGc(
				alTail(ks),
				gcM,
				rmap,
				valtbl,
				hcM,
				alPut(foldEq, eqv, true),
				gcOr,
				alPut(gcCmp, cdst, func() any { if alTruthy(sw) { return []any{cop, rc, ra} }; return []any{cop, ra, rc} }()),
			)
		} else {
			in0 := alHas(rmap, va)
			in1 := alHas(rmap, vb)
			f0 := alOr(in0, func() any { return xaAirR2u64ValFixP([]any{alSym("var"), va}, valtbl, hcM) })
			f1 := alOr(in1, func() any { return xaAirR2u64ValFixP([]any{alSym("var"), vb}, valtbl, hcM) })
			op0 := func() any {
				if alTruthy(in0) {
					return alCons(alSym("raw"), []any{alSym("var"), alGet(rmap, va)})
				} else if alHas(hcM, va) {
					return alCons(alSym("raw"), []any{alSym("imm-i"), alGet(hcM, va)})
				} else {
					return alCons(alSym("sar"), []any{alSym("var"), wa})
				}
			}()
			op1 := func() any {
				if alTruthy(in1) {
					return alCons(alSym("raw"), []any{alSym("var"), alGet(rmap, vb)})
				} else if alHas(hcM, vb) {
					return alCons(alSym("raw"), []any{alSym("imm-i"), alGet(hcM, vb)})
				} else {
					return alCons(alSym("sar"), []any{alSym("var"), wb})
				}
			}()
			return xaAirR2u64ExPrepGc(
				alTail(ks),
				gcM,
				rmap,
				valtbl,
				hcM,
				func() any { if (alTruthy(f0) && alTruthy(f1)) { return alPut(foldEq, eqv, true) }; return foldEq }(),
				func() any {
					if (alTruthy(f0) && alTruthy(f1)) {
						return gcOr
					} else if alTruthy(in0) {
						return alPut(gcOr, orv, wb)
					} else if alTruthy(in1) {
						return alPut(gcOr, orv, wa)
					} else {
						return gcOr
					}
				}(),
				alPut(gcCmp, cdst, []any{cop, op0, op1}),
			)
		}
	}
}

// Populates `fold-eq` and `sar-sub` from verified `iset` entries.
// local
func xaAirR2u64ExPrepIset(ks any, isM any, vbM any, rmap any, foldEq any, sarSub any) any {
	if (ks == nil) {
		return alCons(foldEq, sarSub)
	} else {
		im := alGet(isM, alHead(ks))
		w := nth(5, im)
		return xaAirR2u64ExPrepIset(
			alTail(ks),
			isM,
			vbM,
			rmap,
			alPut(foldEq, nth(0, im), true),
			alPut(sarSub, nth(1, im), alGet(rmap, alGet(vbM, w))),
		)
	}
}

// Populates `ld-jmp` and `cold-unbox` maps for diamonds in `rmap`.
// local
func xaAirR2u64ExPrepDms(ks any, dmM any, blocks []any, rmap any, inM any, valtbl any, tid int64, ldJmp any, coldUn any) any {
	if (ks == nil) {
		return []any{ldJmp, coldUn, tid}
	} else {
		pnm := alHead(ks)
		if (!(alHas(rmap, pnm))) {
			return xaAirR2u64ExPrepDms(alTail(ks), dmM, blocks, rmap, inM, valtbl, tid, ldJmp, coldUn)
		} else {
			dm := alGet(dmM, pnm)
			b := nth(0, dm)
			cb := nth(2, dm)
			jb := nth(3, dm)
			slot := nth(4, dm)
			jnm := alStr(xaAirBlkName(alVecRef(blocks, jb)))
			lj1 := alPut(ldJmp, b, []any{
				jnm,
				xaAirR2u64SetSlot(nth(10, dm), slot, []any{alSym("var"), nth(5, dm)}, 0, nil),
				nth(5, dm),
			})
			ces := alGet(inM, cb)
			if (pairp(ces) && pairp(alTail(ces))) {
				fr := xaAirOptFreshVar("_exu_", tid, valtbl)
				return xaAirR2u64ExPrepDms(
					alTail(ks),
					dmM,
					blocks,
					rmap,
					inM,
					valtbl,
					alTail(fr),
					lj1,
					alPut(coldUn, cb, []any{
						nth(9, dm),
						alHead(fr),
						jnm,
						xaAirR2u64SetSlot(nth(11, dm), slot, []any{alSym("var"), alHead(fr)}, 0, nil),
					}),
				)
			} else {
				return xaAirR2u64ExPrepDms(alTail(ks), dmM, blocks, rmap, inM, valtbl, tid, lj1, coldUn)
			}
		}
	}
}

// Populates `cold-un` entries for surviving single-cold-pred `rt_b_i64_vec_ref` join params in `cr-m`.
// local
func xaAirR2u64ExPrepCrs(ks any, crM any, blocks []any, rmap any, valtbl any, tid int64, coldUn any) any {
	if (ks == nil) {
		return alCons(coldUn, tid)
	} else {
		pnm := alHead(ks)
		if (!(alHas(rmap, pnm))) {
			return xaAirR2u64ExPrepCrs(alTail(ks), crM, blocks, rmap, valtbl, tid, coldUn)
		} else {
			cr := alGet(crM, pnm)
			fr := xaAirOptFreshVar("_exu_", tid, valtbl)
			jnm := alStr(xaAirBlkName(alVecRef(blocks, nth(4, cr))))
			return xaAirR2u64ExPrepCrs(
				alTail(ks),
				crM,
				blocks,
				rmap,
				valtbl,
				alTail(fr),
				alPut(coldUn, nth(0, cr), []any{
					nth(1, cr),
					alHead(fr),
					jnm,
					xaAirR2u64SetSlot(nth(3, cr), nth(2, cr), []any{alSym("var"), alHead(fr)}, 0, nil),
				}),
			)
		}
	}
}

// Rewrites all blocks for Sub-Pass 2 (`xa-air-r2u64-exact-unbox-fn`).
// local
func xaAirR2u64ExRwBlks(blocks []any, b int64, nb int64, blkidx any, rmap any, rmx any, hcM any, valtbl any, jf any, sarSub any, gcOr any, gcCmp any, ldJmp any, coldUn any, tid int64, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		nps := xaAirR2u64ExRwPs(xaAirBlkParams(blk), rmap, nil)
		cu := alGet(coldUn, b)
		lj := alGet(ldJmp, b)
		tm := xaAirBlkTerm(blk)
		ir := xaAirR2u64ExRwIs(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			rmap,
			hcM,
			valtbl,
			map[any]any{},
			sarSub,
			gcOr,
			gcCmp,
			func() any { if (cu == nil) { return nil }; return alCons(nth(0, cu), nth(1, cu)) }(),
			tid,
			nil,
		)
		tm0 := func() any {
			if (!(lj == nil)) {
				return xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), nth(0, lj), nth(1, lj)}},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else if (!(cu == nil)) {
				return xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), nth(2, cu), nth(3, cu)}},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else if alHas(jf, b) {
				return xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), alGet(jf, b), nil}},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else {
				return tm
			}
		}()
		tr := func() any { if (tm0 == nil) { return nil }; return xaAirR2u64ExRwTops(xaAirTermArgs(tm0), blkidx, blocks, rmx, hcM, valtbl, alTail(ir), nil, nil) }()
		iv1 := func() any {
			if ((tr == nil) || (nth(1, tr) == nil)) {
				return alHead(ir)
			} else {
				return xaAirListToVec(
					xaAppendFast(
						reverse(xaAirOptGvnPrefix(alHead(ir), 0, alLen(alHead(ir)), nil)),
						reverse(nth(1, tr)),
					),
				)
			}
		}()
		ntm := func() any { if (tm0 == nil) { return nil }; return xaAirMkTerm(xaAirTermOp(tm0), nth(0, tr), xaAirTermSrc(tm0), xaAirTermAttrs(tm0)) }()
		return xaAirR2u64ExRwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			rmap,
			rmx,
			hcM,
			valtbl,
			jf,
			sarSub,
			gcOr,
			gcCmp,
			ldJmp,
			coldUn,
			func() any { if (tr == nil) { return alTail(ir) }; return nth(2, tr) }(),
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nps, iv1, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Adds identity `rmap` entries for the already-raw slot args of `ld-jmp` (field 2) / `cold-un` (field 1) rewrites.
// local
func xaAirR2u64ExRawIds(ks any, m any, fi int64, rmap any) any {
	if (ks == nil) {
		return rmap
	} else {
		rn := nth(fi, alGet(m, alHead(ks)))
		return xaAirR2u64ExRawIds(alTail(ks), m, fi, alPut(rmap, rn, rn))
	}
}

// Seeds `w-m` with keys `ks` mapped to tag `tg`.
// local
func xaAirR2u64ExSeedDms(ks any, tg any, wM any) any {
	if (ks == nil) {
		return wM
	} else {
		return xaAirR2u64ExSeedDms(alTail(ks), tg, alPut(wM, alHead(ks), tg))
	}
}

// Fixed-point growth loop for Exact-64-bit web `w-m`.
// local
func xaAirR2u64ExGrowFp(blocks []any, nb int64, inM any, instTgts any, factM any, valtbl any, hcM any, wM any, rem int64) any {
	if (rem <= 0) {
		return wM
	} else {
		r := xaAirR2u64ExGrowBlks(blocks, 0, nb, inM, instTgts, factM, valtbl, hcM, wM, nil)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaAirR2u64ExGrowFp(blocks, nb, inM, instTgts, factM, valtbl, hcM, alHead(r), alWrap((rem - 1)))
		}
	}
}

// Sub-pass 2: full-64-bit exact raw-i64 unboxing of `i64-vec-ref` -> `l.select`/phi -> `i64-vec-set` & generic `<`/`=`.
// local
func xaAirR2u64ExactUnboxFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 4) || (!alTruthy(xaAirR2u64CanRtCallP(fn)))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		factM := xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
		inM := xaAirR2u64InEdges(blocks, 0, nb, blkidx, map[any]any{})
		dm0 := xaAirR2u64FindDms(blocks, 0, nb, blkidx, instTgts, factM, inM, map[any]any{})
		if (alLen(dm0) == 0) {
			return fn
		} else {
			cr0 := xaAirR2u64ExColdRefs(blocks, 0, nb, inM, instTgts, factM, dm0, map[any]any{})
			sc := xaAirR2u64ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{})
			def0 := nth(0, sc)
			hcM := nth(1, sc)
			vbM := nth(2, sc)
			w0 := xaAirR2u64ExSeedDms(
				mapKeys(cr0),
				alSym("cr"),
				xaAirR2u64ExSeedDms(mapKeys(dm0), alSym("dm"), map[any]any{}),
			)
			wg := xaAirR2u64ExGrowFp(blocks, nb, inM, instTgts, factM, valtbl, hcM, w0, 8)
			fp := xaAirR2u64ExFixpoint(
				blocks,
				nb,
				blkidx,
				inM,
				dm0,
				def0,
				vbM,
				valtbl,
				hcM,
				xaAirR2u64TqBlks(blocks, 0, nb, map[any]any{}, map[any]any{}),
				wg,
				8,
			)
			wf := nth(0, fp)
			if (alLen(wf) == 0) {
				return fn
			} else {
				rmR := xaAirR2u64ExAllocRaw(mapKeys(wf), valtbl, 0, map[any]any{})
				rmap := alHead(rmR)
				tid0 := alTail(rmR)
				ir := xaAirR2u64ExPrepIset(mapKeys(nth(2, fp)), nth(2, fp), vbM, rmap, map[any]any{}, map[any]any{})
				gr := xaAirR2u64ExPrepGc(
					mapKeys(nth(1, fp)),
					nth(1, fp),
					rmap,
					valtbl,
					hcM,
					alHead(ir),
					map[any]any{},
					map[any]any{},
				)
				dr := xaAirR2u64ExPrepDms(
					mapKeys(dm0),
					dm0,
					blocks,
					rmap,
					inM,
					valtbl,
					tid0,
					map[any]any{},
					map[any]any{},
				)
				cu := xaAirR2u64ExPrepCrs(mapKeys(cr0), cr0, blocks, rmap, valtbl, nth(2, dr), nth(1, dr))
				rmx := xaAirR2u64ExRawIds(
					mapKeys(alHead(cu)),
					alHead(cu),
					1,
					xaAirR2u64ExRawIds(mapKeys(nth(0, dr)), nth(0, dr), 2, rmap),
				)
				eqb := xaAirR2u64Eqb(mapKeys(nth(1, fp)), nth(1, fp), 0, blocks, blkidx, def0, vbM, hcM, map[any]any{})
				gp := xaAirR2u64Gplan(
					mapKeys(nth(1, fp)),
					nth(1, fp),
					eqb,
					rmap,
					valtbl,
					hcM,
					def0,
					xaAirR2u64UcntBlks(blocks, 0, nb, 0, map[any]any{}),
					xaAirR2u64Gvc(mapKeys(nth(1, fp)), nth(1, fp), eqb, map[any]any{}),
					xaAirR2u64Eqb(mapKeys(nth(2, fp)), nth(2, fp), 1, blocks, blkidx, def0, vbM, hcM, map[any]any{}),
					map[any]any{},
				)
				nblks := xaAirR2u64ExRwBlks(
					blocks,
					0,
					nb,
					blkidx,
					rmap,
					rmx,
					hcM,
					valtbl,
					alHead(gp),
					alTail(ir),
					alTail(gp),
					nth(2, gr),
					nth(0, dr),
					alHead(cu),
					alTail(cu),
					nil,
				)
				return xaAirOptDropDeadBpFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn, nblks)))
			}
		}
	}
}

// True when edge `p -> b` dominates `b` (`idom[b] == p`, single arm of `p` enters `b`, all other preds are back-edges).
// local
func xaAirR2u64EdgeDomP(p int64, b int64, blocks []any, blkidx any, inM any, idom any, nb int64) any {
	if (!(alEqual(alGet(idom, b), p))) {
		return nil
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, p))
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		b1 := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(!(alEqual(alStr(xaAirVOpArg1(nth(1, tas))), alStr(xaAirVOpArg1(nth(2, tas)))))))
		return alAnd(b1, func() any { return xaAirR2u64OtherPredsDom(alGet(inM, b), p, b, idom, nb) })
	}
}

// True when every incoming edge `(q . _)` with `q != p` is dominated by `b`.
// local
func xaAirR2u64OtherPredsDom(es any, p int64, b int64, idom any, nb int64) any {
	if (es == nil) {
		return true
	} else if (alHead(alHead(es)) == p) {
		return xaAirR2u64OtherPredsDom(alTail(es), p, b, idom, nb)
	} else if alTruthy(xaAirR1DomP(b, alHead(alHead(es)), idom, nb)) {
		return xaAirR2u64OtherPredsDom(alTail(es), p, b, idom, nb)
	} else {
		return nil
	}
}

// True when `op` is one of the six signed/equality AIR-L integer comparisons.
// local
func xaAirR2u64ScmpP(op any) any {
	return (alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne"))
}

// Resolves an operand `opnd` to its proven `fit61` raw `i64` form via `raw-m` or multiple-of-8 `imm-i`.
// local
func xaAirR2u64ResRaw(opnd any, rawM any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("var")) {
		return alGet(rawM, xaAirVOpArg1(opnd))
	} else if alEq(tg, alSym("imm-i")) {
		c := xaAirVOpArg1(opnd)
		if (numberp(c) && (!f64p(c)) && (alMod(c, 8) == 0) && alTruthy(xaAirLFixnumFits(alDiv(c, 8)))) {
			return []any{alSym("imm-i"), alDiv(c, 8)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Builds a canonical key for `(l.select c ra rb)` GVN in `sel-m`.
// local
func xaAirR2u64SelKey(co any, ra any, rb any) any {
	k0 := xaAirR2ssOpKey(co)
	k1 := xaAirR2ssOpKey(ra)
	k2 := xaAirR2ssOpKey(rb)
	if ((k0 == nil) || (k1 == nil) || (k2 == nil)) {
		return nil
	} else {
		return alCat(k0, alCat("|", alCat(k1, alCat("|", k2))))
	}
}

// Prescans one block's instructions for `fit61-m`, `has-cand`, `vb-u`, `def-m`, and hot non-eliminable uses `kt-m`.
// local
func xaAirR2u64F61PreIs(iv []any, i int64, n int64, valtbl any, hotP any, fit61M any, vbM any, s3M any, vbU any, defM any, ktM any, cand any) any {
	if (i >= n) {
		return []any{fit61M, vbM, s3M, vbU, defM, ktM, cand}
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		na := xaListLen(as)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dm1 := func() any { if alTruthy(one) { return alPut(defM, d0, ins) }; return defM }()
		kt1 := func() any {
			if ((!alTruthy(hotP)) ||
				alEqual(op, "l.fix.word") ||
				alEqual(op, "l.select") ||
				alTruthy(xaAirR2u64ScmpP(op)) ||
				(alEqual(op, "l.sar") && (na == 2) && alEqual(nth(1, as), []any{alSym("imm-i"), 3})) ||
				(alEqual(op, "l.and") &&
					(na == 2) &&
					(alEqual(nth(0, as), []any{alSym("imm-i"), 7}) || alEqual(nth(1, as), []any{alSym("imm-i"), 7})))) {
				return ktM
			} else {
				return xaAirR2u64MarkOps(as, ktM)
			}
		}()
		vm1 := func() any {
			if (alTruthy(one) &&
				alEqual(op, "l.val.bits") &&
				pairp(as) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				return alPut(vbM, d0, xaAirVOpArg1(alHead(as)))
			} else {
				return vbM
			}
		}()
		s31 := func() any {
			if (alTruthy(one) &&
				alEqual(op, "l.sar") &&
				(na == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
				alHas(vm1, xaAirVOpArg1(nth(0, as)))) {
				return alPut(s3M, d0, alGet(vm1, xaAirVOpArg1(nth(0, as))))
			} else {
				return s3M
			}
		}()
		vu1 := func() any {
			if (((alEqual(op, "l.storex") && (na >= 5)) || (alEqual(op, "l.store") && (na == 4))) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alTruthy(func() any {
					vo := nth(alWrap((na - 1)), as)
					return (alEq(xaAirVOpTag(vo), alSym("var")) && alHas(s31, xaAirVOpArg1(vo)))
				}())) {
				return alPut(vbU, alGet(s31, xaAirVOpArg1(nth(alWrap((na - 1)), as))), true)
			} else {
				return vbU
			}
		}()
		isExt := alAnd(
			one,
			func() any {
				return alAnd(
					alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"),
					func() any {
						return alAnd(
							(alEqual(op, "l.sext") || alEqual(op, "l.zext")),
							func() any {
								return alAnd(
									(na == 2),
									func() any {
										return func() any {
											w := xaAirOptKbWidth(xaAirVOpType(nth(1, as), valtbl))
											return ((w >= 8) && (w <= 32))
										}()
									},
								)
							},
						)
					},
				)
			},
		)
		isF61 := alOr(
			isExt,
			func() any {
				return alAnd(
					one,
					func() any {
						return alAnd(
							alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"),
							func() any {
								return func() any {
									if (alEqual(op, "l.sar") && (na == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
										k := xaAirVOpArg1(nth(1, as))
										return (numberp(k) && (!f64p(k)) && (k >= 3) && (k <= 63))
									} else if (alEqual(op, "l.shr") && (na == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
										k := xaAirVOpArg1(nth(1, as))
										return (numberp(k) && (!f64p(k)) && (k >= 4) && (k <= 63))
									} else if (alEqual(op, "l.and") && (na == 2)) {
										k := func() any {
											if alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) {
												return xaAirVOpArg1(nth(1, as))
											} else if alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) {
												return xaAirVOpArg1(nth(0, as))
											} else {
												return nil
											}
										}()
										return (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 1152921504606846975))
									} else {
										return nil
									}
								}()
							},
						)
					},
				)
			},
		)
		f1 := func() any { if alTruthy(isF61) { return alPut(fit61M, d0, func() any { if alTruthy(isExt) { return alSym("ext") }; return true }()) }; return fit61M }()
		c1 := alOr(
			cand,
			func() any {
				return alOr(
					(!(xaAirR2u64MatchMul8(ins) == nil)),
					func() any {
						return alAnd(
							one,
							func() any {
								return (alEqual(op, "l.shl") &&
									(na == 2) &&
									alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
									alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
									alEq(alGet(f1, xaAirVOpArg1(nth(0, as))), alSym("ext")))
							},
						)
					},
				)
			},
		)
		return xaAirR2u64F61PreIs(iv, alWrap((i + 1)), n, valtbl, hotP, f1, vm1, s31, vu1, dm1, kt1, c1)
	}
}

// Prescans all blocks for Sub-Pass 3 (`fit61-m`, `vb-u`, `def-m`, `mul8-e`, `fix-e`, `cand`, `has-lh`, `kt-m`).
// local
func xaAirR2u64F61Prescan(blocks []any, b int64, nb int64, blkidx any, valtbl any, fit61M any, vbM any, s3M any, vbU any, defM any, ktM any, m8E any, fxE any, cand any, hasLh any) any {
	if (b >= nb) {
		return []any{fit61M, vbU, defM, m8E, fxE, cand, hasLh, ktM}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		ni := alLen(iv)
		bat := xaAirBlkAttrs(blk)
		hotP := (!(alTruthy(xaAirVHasAttrP(bat, "cold")) || alTruthy(xaAirVHasAttrP(bat, "pwf-cold"))))
		r := xaAirR2u64F61PreIs(iv, 0, ni, valtbl, hotP, fit61M, vbM, s3M, vbU, defM, ktM, cand)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		brOk := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))
		cv := func() any { if alTruthy(brOk) { return xaAirVOpArg1(nth(0, tas)) }; return nil }()
		tb := func() any { if alTruthy(brOk) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
		fb := func() any { if alTruthy(brOk) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		m8 := func() any { if (alTruthy(brOk) && (!(fb == nil)) && (xaAirVOpArg2(nth(2, tas)) == nil)) { return xaAirR2u64FindMul8(iv, 0, ni, cv) }; return nil }()
		m8e1 := func() any { if (!(m8 == nil)) { return alPut(m8E, b, []any{nth(0, m8), nth(2, m8), fb}) }; return m8E }()
		fxe1 := func() any {
			if (alTruthy(brOk) && (!(tb == nil))) {
				vs := xaAirR2u64MatchFixchk(cv, nth(4, r))
				if (vs == nil) {
					return fxE
				} else {
					return alPut(fxE, b, alCons(tb, vs))
				}
			} else {
				return fxE
			}
		}()
		hl1 := alOr(hasLh, func() any { return xaAirVHasAttrP(bat, "loop-header") })
		return xaAirR2u64F61Prescan(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			valtbl,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
			nth(4, r),
			nth(5, r),
			m8e1,
			fxe1,
			nth(6, r),
			hl1,
		)
	}
}

// Matches `cv = (l.eq (l.and x 7) 0)` where `x` is `(l.val.bits v)` or `(l.or (l.val.bits v0) (l.val.bits v1))`.
// Returns list of `(v . bits-var)` pairs proven fixnum when `cv` is true, else nil.
// local
func xaAirR2u64MatchFixchk(cv any, defM any) any {
	di := alGet(defM, cv)
	andv := func() any { if (di == nil) { return nil }; return xaAirR2u64InsBin(di, "l.eq", []any{alSym("imm-i"), 0}) }()
	ai := func() any { if (andv == nil) { return nil }; return alGet(defM, andv) }()
	src := func() any { if (ai == nil) { return nil }; return xaAirR2u64InsBin(ai, "l.and", []any{alSym("imm-i"), 7}) }()
	si := func() any { if (src == nil) { return nil }; return alGet(defM, src) }()
	if (si == nil) {
		return nil
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(si))
		as := xaAirInstArgs(si)
		if (alEqual(op, "l.val.bits") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
			return []any{alCons(xaAirVOpArg1(alHead(as)), src)}
		} else if (alEqual(op, "l.or") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			b0 := xaAirVOpArg1(nth(0, as))
			b1 := xaAirVOpArg1(nth(1, as))
			i0 := alGet(defM, b0)
			i1 := alGet(defM, b1)
			v0 := func() any {
				if (alTruthy(i0) &&
					alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.val.bits") &&
					pairp(xaAirInstArgs(i0)) &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(i0))), alSym("var"))) {
					return xaAirVOpArg1(alHead(xaAirInstArgs(i0)))
				} else {
					return nil
				}
			}()
			v1 := func() any {
				if (alTruthy(i1) &&
					alEqual(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.val.bits") &&
					pairp(xaAirInstArgs(i1)) &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(i1))), alSym("var"))) {
					return xaAirVOpArg1(alHead(xaAirInstArgs(i1)))
				} else {
					return nil
				}
			}()
			if (alTruthy(v0) && alTruthy(v1)) {
				return []any{alCons(v0, b0), alCons(v1, b1)}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Seeds entry `fix-m`, entry `kv_raw` pre-untagging (prepended at blk 0 start), and entry `fix-edge` `kv_raw` (appended at blk 0 end).
// local
func xaAirR2u64F61EntrySeeds(ps any, vbU any, fx0 any, blocks []any, blkidx any, inM any, idom any, nb int64, valtbl any, tid int64, raw0 any, fix0 any, kve any, head0 any) any {
	if pairp(ps) {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		isfix := alAnd(alEqual(pty, "val"), func() any { return xaAirVHasFactP(xaAirVParamFacts(p), "fix") })
		if (alTruthy(isfix) && alHas(vbU, pn)) {
			f1 := xaAirOptFreshVar("_f61b_", tid, valtbl)
			f2 := xaAirOptFreshVar("_f61r_", alTail(f1), valtbl)
			i1 := xaAirMkInst(
				[]any{[]any{alHead(f1), "i64"}},
				"l.val.bits",
				[]any{[]any{alSym("var"), pn}},
				nil,
				nil,
				nil,
			)
			i2 := xaAirMkInst(
				[]any{[]any{alHead(f2), "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), alHead(f1)}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			return xaAirR2u64F61EntrySeeds(
				alTail(ps),
				vbU,
				fx0,
				blocks,
				blkidx,
				inM,
				idom,
				nb,
				valtbl,
				alTail(f2),
				alPut(alPut(raw0, pn, []any{alSym("var"), alHead(f2)}), alHead(f1), []any{alSym("var"), alHead(f2)}),
				alPut(fix0, pn, true),
				kve,
				alCons(i2, alCons(i1, head0)),
			)
		} else {
			return xaAirR2u64F61EntrySeeds(
				alTail(ps),
				vbU,
				fx0,
				blocks,
				blkidx,
				inM,
				idom,
				nb,
				valtbl,
				tid,
				raw0,
				func() any { if alTruthy(isfix) { return alPut(fix0, pn, true) }; return fix0 }(),
				kve,
				head0,
			)
		}
	} else if ((!(fx0 == nil)) && alTruthy(xaAirR2u64EdgeDomP(0, alHead(fx0), blocks, blkidx, inM, idom, nb))) {
		return xaAirR2u64F61EntryFxe(alTail(fx0), alHead(fx0), vbU, valtbl, tid, raw0, fix0, kve, head0, nil)
	} else {
		return []any{raw0, fix0, kve, head0, nil, tid}
	}
}

// Emits `l.sar b 3` at end of entry block for each `(v . b)` checked fixnum on dominating edge `0 -> ok-b` with a `sar 3` use.
// local
func xaAirR2u64F61EntryFxe(vps any, okB int64, vbU any, valtbl any, tid int64, raw0 any, fix0 any, kve any, head0 any, tail0 any) any {
	if (vps == nil) {
		return []any{raw0, fix0, kve, head0, tail0, tid}
	} else {
		vp := alHead(vps)
		v := alHead(vp)
		b := alTail(vp)
		if (alHas(raw0, v) || (!(alHas(vbU, v)))) {
			return xaAirR2u64F61EntryFxe(alTail(vps), okB, vbU, valtbl, tid, raw0, fix0, kve, head0, tail0)
		} else {
			fr := xaAirOptFreshVar("_f61k_", tid, valtbl)
			ins := xaAirMkInst(
				[]any{[]any{alHead(fr), "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), b}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			return xaAirR2u64F61EntryFxe(
				alTail(vps),
				okB,
				vbU,
				valtbl,
				alTail(fr),
				raw0,
				fix0,
				alPut(kve, okB, alCons([]any{v, b, alHead(fr)}, alGet(kve, okB))),
				head0,
				alCons(ins, tail0),
			)
		}
	}
}

// Applies `kv-edge` seeds for block `b` into `(raw0 . fix0)`.
// local
func xaAirR2u64F61ApplyKve(ks any, raw0 any, fix0 any) any {
	if (ks == nil) {
		return alCons(raw0, fix0)
	} else {
		it := alHead(ks)
		return xaAirR2u64F61ApplyKve(
			alTail(ks),
			alPut(alPut(raw0, nth(0, it), []any{alSym("var"), nth(2, it)}), nth(1, it), []any{alSym("var"), nth(2, it)}),
			alPut(fix0, nth(0, it), true),
		)
	}
}

// Adds `(v . b)` fix-edge pairs into `fix0`.
// local
func xaAirR2u64F61AddFix(vps any, fix0 any) any {
	if (vps == nil) {
		return fix0
	} else {
		return xaAirR2u64F61AddFix(alTail(vps), alPut(fix0, alHead(alHead(vps)), true))
	}
}

// True when every syntactic predecessor in `es` is already in `ex-fix` (all preds visited before join `b`).
// local
func xaAirR2u64AllPredsVis(es any, exFix any) any {
	if (es == nil) {
		return true
	} else if (!(alHas(exFix, alHead(alHead(es))))) {
		return nil
	} else {
		return xaAirR2u64AllPredsVis(alTail(es), exFix)
	}
}

// Checks whether join-block param `p` at `slot` can be unboxed across all incoming edges `es`.
// Returns `(list edge-plan any-hot-raw)` where `edge-plan` is list of `(pred-bid . ('raw op) | ('cold-unbox val-op))`, or nil.
// local
func xaAirR2u64F61JoinPlan(es any, slot int64, pty any, blocks []any, exRaw any, exFix any, plan any, hotRaw any) any {
	if (es == nil) {
		if alTruthy(hotRaw) {
			return reverse(plan)
		} else {
			return nil
		}
	} else {
		e := alHead(es)
		pb := alHead(e)
		a := nth(slot, alTail(e))
		coldP := alOr(
			xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, pb)), "cold"),
			func() any {
				return xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, pb)), "pwf-cold")
			},
		)
		ra := xaAirR2u64ResRaw(a, alGet(exRaw, pb))
		if (!(ra == nil)) {
			return xaAirR2u64F61JoinPlan(
				alTail(es),
				slot,
				pty,
				blocks,
				exRaw,
				exFix,
				alCons(alCons(pb, alCons(alSym("raw"), ra)), plan),
				alOr(hotRaw, func() any { return (!alTruthy(coldP)) }),
			)
		} else if (alTruthy(coldP) &&
			alEqual(pty, "val") &&
			alEq(xaAirVOpTag(a), alSym("var")) &&
			alHas(alGet(exFix, pb), xaAirVOpArg1(a))) {
			return xaAirR2u64F61JoinPlan(
				alTail(es),
				slot,
				pty,
				blocks,
				exRaw,
				exFix,
				alCons(alCons(pb, alCons(alSym("unbox"), a)), plan),
				hotRaw,
			)
		} else {
			return nil
		}
	}
}

// Commits a join-block unbox plan: appends `p_raw` to `add-ps`, edge args to `edge-app`, and cold unbox ops to `prep-m`.
// local
func xaAirR2u64F61CommitPlan(plan any, b int64, valtbl any, tid int64, eapp any, prepM any) any {
	if (plan == nil) {
		return []any{eapp, prepM, tid}
	} else {
		it := alHead(plan)
		pb := alHead(it)
		ek := alCat(alStr(pb), alCat(">", alStr(b)))
		spec := alTail(it)
		if alEq(alHead(spec), alSym("raw")) {
			return xaAirR2u64F61CommitPlan(
				alTail(plan),
				b,
				valtbl,
				tid,
				alPut(eapp, ek, alCons(alTail(spec), alGet(eapp, ek))),
				prepM,
			)
		} else {
			f1 := xaAirOptFreshVar("_f61cb_", tid, valtbl)
			f2 := xaAirOptFreshVar("_f61cr_", alTail(f1), valtbl)
			i1 := xaAirMkInst([]any{[]any{alHead(f1), "i64"}}, "l.val.bits", []any{alTail(spec)}, nil, nil, nil)
			i2 := xaAirMkInst(
				[]any{[]any{alHead(f2), "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), alHead(f1)}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			return xaAirR2u64F61CommitPlan(
				alTail(plan),
				b,
				valtbl,
				alTail(f2),
				alPut(eapp, ek, alCons([]any{alSym("var"), alHead(f2)}, alGet(eapp, ek))),
				alPut(prepM, pb, alCons(i2, alCons(i1, alGet(prepM, pb)))),
			)
		}
	}
}

// Unboxes eligible join-block params of block `b`, updating `raw0`, `fix0`, `add-ps`, `eapp`, `prep-m`, `tid`.
// local
func xaAirR2u64F61JoinPs(ps any, slot int64, b int64, es any, blocks []any, factM any, exRaw any, exFix any, valtbl any, raw0 any, fix0 any, aps any, eapp any, prepM any, tid int64, chg any) any {
	if (ps == nil) {
		return []any{raw0, fix0, aps, eapp, prepM, tid, chg}
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		ok0 := ((alEqual(pty, "val") || alEqual(pty, "i64")) && (!(alHas(factM, pn))) && (!(alHas(raw0, pn))))
		plan := func() any { if alTruthy(ok0) { return xaAirR2u64F61JoinPlan(es, slot, pty, blocks, exRaw, exFix, nil, nil) }; return nil }()
		if (plan == nil) {
			return xaAirR2u64F61JoinPs(
				alTail(ps),
				alWrap((slot + 1)),
				b,
				es,
				blocks,
				factM,
				exRaw,
				exFix,
				valtbl,
				raw0,
				fix0,
				aps,
				eapp,
				prepM,
				tid,
				chg,
			)
		} else {
			fr := xaAirOptFreshVar("_f61p_", tid, valtbl)
			pr := alHead(fr)
			cr := xaAirR2u64F61CommitPlan(plan, b, valtbl, alTail(fr), eapp, prepM)
			return xaAirR2u64F61JoinPs(
				alTail(ps),
				alWrap((slot + 1)),
				b,
				es,
				blocks,
				factM,
				exRaw,
				exFix,
				valtbl,
				alPut(raw0, pn, []any{alSym("var"), pr}),
				func() any { if alEqual(pty, "val") { return alPut(fix0, pn, true) }; return fix0 }(),
				alPut(aps, b, alCons([]any{pr, "i64", nil}, alGet(aps, b))),
				nth(0, cr),
				nth(1, cr),
				nth(2, cr),
				true,
			)
		}
	}
}

// Checks whether join param `psel` equals `(l.select pc pa pb)` on every incoming edge `es` (seeds `sel0` for `lb_21`).
// local
func xaAirR2u64F61EdgeSelEq(es any, ssel int64, sc int64, sa int64, sb int64, defM any) any {
	if (es == nil) {
		return true
	} else {
		ea := alTail(alHead(es))
		os := nth(ssel, ea)
		oc := nth(sc, ea)
		oa := nth(sa, ea)
		ob := nth(sb, ea)
		di := func() any { if alEq(xaAirVOpTag(os), alSym("var")) { return alGet(defM, xaAirVOpArg1(os)) }; return nil }()
		if ((!(di == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(di)), "l.select") &&
			(xaListLen(xaAirInstArgs(di)) == 3) &&
			alEqual(nth(0, xaAirInstArgs(di)), oc) &&
			alEqual(nth(1, xaAirInstArgs(di)), oa) &&
			alEqual(nth(2, xaAirInstArgs(di)), ob)) {
			return xaAirR2u64F61EdgeSelEq(alTail(es), ssel, sc, sa, sb, defM)
		} else {
			return nil
		}
	}
}

// Seeds `sel0` at join block `b` when a param `p_sel` is `(l.select p_c p_a p_b)` across every incoming edge.
// local
func xaAirR2u64F61SeedJsel(ps any, i int64, allPs any, es any, defM any, raw0 any, sel0 any) any {
	if (ps == nil) {
		return sel0
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		rs := alGet(raw0, pn)
		if (pairp(rs) && alEq(xaAirVOpTag(rs), alSym("var"))) {
			ea0 := alTail(alHead(es))
			os := nth(i, ea0)
			di := func() any { if alEq(xaAirVOpTag(os), alSym("var")) { return alGet(defM, xaAirVOpArg1(os)) }; return nil }()
			if ((!(di == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(di)), "l.select") &&
				(xaListLen(xaAirInstArgs(di)) == 3) &&
				alEq(xaAirVOpTag(nth(0, xaAirInstArgs(di))), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, xaAirInstArgs(di))), alSym("var")) &&
				alEq(xaAirVOpTag(nth(2, xaAirInstArgs(di))), alSym("var"))) {
				as := xaAirInstArgs(di)
				sc := xaAirR2u64FindSlot(ea0, xaAirVOpArg1(nth(0, as)), 0)
				sa := xaAirR2u64FindSlot(ea0, xaAirVOpArg1(nth(1, as)), 0)
				sb := xaAirR2u64FindSlot(ea0, xaAirVOpArg1(nth(2, as)), 0)
				if ((sc >= 0) &&
					(sa >= 0) &&
					(sb >= 0) &&
					alTruthy(xaAirR2u64F61EdgeSelEq(alTail(es), i, sc, sa, sb, defM))) {
					pc := xaAirVParamName(nth(sc, allPs))
					ra := alGet(raw0, xaAirVParamName(nth(sa, allPs)))
					rb := alGet(raw0, xaAirVParamName(nth(sb, allPs)))
					sk := func() any { if (alTruthy(ra) && alTruthy(rb)) { return xaAirR2u64SelKey([]any{alSym("var"), pc}, ra, rb) }; return nil }()
					return xaAirR2u64F61SeedJsel(
						alTail(ps),
						alWrap((i + 1)),
						allPs,
						es,
						defM,
						raw0,
						func() any { if (sk == nil) { return sel0 }; return alPut(sel0, sk, xaAirVOpArg1(rs)) }(),
					)
				} else {
					return xaAirR2u64F61SeedJsel(alTail(ps), alWrap((i + 1)), allPs, es, defM, raw0, sel0)
				}
			} else {
				return xaAirR2u64F61SeedJsel(alTail(ps), alWrap((i + 1)), allPs, es, defM, raw0, sel0)
			}
		} else {
			return xaAirR2u64F61SeedJsel(alTail(ps), alWrap((i + 1)), allPs, es, defM, raw0, sel0)
		}
	}
}

// Rematerializes `val` operands in cold block `b` from their dominating `fit61` `raw-m` twins.
// local
func xaAirR2u64F61ColdOps(ops any, rawM any, locDef any, factM any, valtbl any, remat any, tid int64, prep any, acc any, chg any) any {
	if (ops == nil) {
		return []any{reverse(acc), remat, tid, prep, chg}
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if (alEq(tg, alSym("var")) &&
			alTruthy(func() any {
				vn := xaAirVOpArg1(op)
				return (alHas(rawM, vn) &&
					(!(alHas(locDef, vn))) &&
					(!(alHas(factM, vn))) &&
					alEqual(alStr(xaAirVOpType(op, valtbl)), "val"))
			}())) {
			vn := xaAirVOpArg1(op)
			hit := alGet(remat, vn)
			if (!(hit == nil)) {
				return xaAirR2u64F61ColdOps(
					alTail(ops),
					rawM,
					locDef,
					factM,
					valtbl,
					remat,
					tid,
					prep,
					alCons([]any{alSym("var"), hit}, acc),
					true,
				)
			} else {
				r := alGet(rawM, vn)
				if alEq(xaAirVOpTag(r), alSym("imm-i")) {
					f1 := xaAirOptFreshVar("_f61c_", tid, valtbl)
					i1 := xaAirMkInst([]any{[]any{alHead(f1), "val"}}, "h.const", []any{r}, []any{"fix"}, nil, nil)
					return xaAirR2u64F61ColdOps(
						alTail(ops),
						rawM,
						locDef,
						factM,
						valtbl,
						alPut(remat, vn, alHead(f1)),
						alTail(f1),
						alCons(i1, prep),
						alCons([]any{alSym("var"), alHead(f1)}, acc),
						true,
					)
				} else {
					f1 := xaAirOptFreshVar("_f61s_", tid, valtbl)
					f2 := xaAirOptFreshVar("_f61v_", alTail(f1), valtbl)
					i1 := xaAirMkInst(
						[]any{[]any{alHead(f1), "i64"}},
						"l.shl",
						[]any{r, []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					)
					i2 := xaAirMkInst(
						[]any{[]any{alHead(f2), "val"}},
						"l.fix.word",
						[]any{[]any{alSym("var"), alHead(f1)}},
						nil,
						nil,
						[]any{[]any{"tag0", true}},
					)
					return xaAirR2u64F61ColdOps(
						alTail(ops),
						rawM,
						locDef,
						factM,
						valtbl,
						alPut(remat, vn, alHead(f2)),
						alTail(f2),
						alCons(i2, alCons(i1, prep)),
						alCons([]any{alSym("var"), alHead(f2)}, acc),
						true,
					)
				}
			}
		} else {
			return xaAirR2u64F61ColdOps(
				alTail(ops),
				rawM,
				locDef,
				factM,
				valtbl,
				remat,
				tid,
				prep,
				alCons(op, acc),
				chg,
			)
		}
	}
}

// Scans a cold block: updates `fix-m`/`raw-m` for downstream joins and rematerializes `val` call args from `raw-m`.
// local
func xaAirR2u64F61ColdIs(iv []any, i int64, n int64, rawM any, fixM any, fit61M any, locDef any, factM any, valtbl any, remat any, tid int64, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			rawM,
			fixM,
			remat,
			tid,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		ld1 := func() any { if alTruthy(one) { return alPut(locDef, d0, true) }; return locDef }()
		isFix := alAnd(
			one,
			func() any {
				return alOr(
					alEqual(op, "l.fix.word"),
					func() any {
						return alOr(
							alAnd(
								alEqual(op, "h.const"),
								func() any {
									return alAnd(
										pairp(as),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")),
												func() any {
													return xaAirLFixnumFits(xaAirVOpArg1(alHead(as)))
												},
											)
										},
									)
								},
							),
							func() any {
								return (alEqual(op, "l.select") &&
									(xaListLen(as) == 3) &&
									alEqual(alStr(xaAirVDstType(alHead(ds))), "val") &&
									alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
									alHas(fixM, xaAirVOpArg1(nth(1, as))) &&
									alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
									alHas(fixM, xaAirVOpArg1(nth(2, as))))
							},
						)
					},
				)
			},
		)
		fx1 := func() any { if alTruthy(isFix) { return alPut(fixM, d0, true) }; return fixM }()
		rm1 := func() any {
			if (alTruthy(one) &&
				alEqual(op, "l.fix.word") &&
				pairp(as) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alHas(rawM, xaAirVOpArg1(alHead(as)))) {
				return alPut(rawM, d0, alGet(rawM, xaAirVOpArg1(alHead(as))))
			} else if (alTruthy(one) &&
				alEqual(op, "l.shl") &&
				(xaListLen(as) == 2) &&
				alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alHas(fit61M, xaAirVOpArg1(nth(0, as)))) {
				return alPut(rawM, d0, nth(0, as))
			} else {
				return rawM
			}
		}()
		doRemat := (alEqual(op, "call.rt") || alEqual(op, "call") || alEqual(op, "call.u"))
		if (!alTruthy(doRemat)) {
			return xaAirR2u64F61ColdIs(
				iv,
				alWrap((i + 1)),
				n,
				rm1,
				fx1,
				fit61M,
				ld1,
				factM,
				valtbl,
				remat,
				tid,
				func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
				chg,
			)
		} else {
			cr := xaAirR2u64F61ColdOps(as, rawM, ld1, factM, valtbl, remat, tid, nil, nil, nil)
			if (!(alTruthy(nth(4, cr)))) {
				return xaAirR2u64F61ColdIs(
					iv,
					alWrap((i + 1)),
					n,
					rm1,
					fx1,
					fit61M,
					ld1,
					factM,
					valtbl,
					remat,
					tid,
					func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
					chg,
				)
			} else {
				pfx := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(iv, 0, i, nil) }()
				ni := xaAirMkInst(
					ds,
					xaAirInstOp(ins),
					nth(0, cr),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaAirR2u64F61ColdIs(
					iv,
					alWrap((i + 1)),
					n,
					rm1,
					fx1,
					fit61M,
					ld1,
					factM,
					valtbl,
					nth(1, cr),
					nth(2, cr),
					alCons(ni, xaAppendFast(nth(3, cr), pfx)),
					true,
				)
			}
		}
	}
}

// Rewrites one non-cold block's instructions for Sub-Pass 3 (`raw-m`, `fix-m`, `sel-m`, `subst`, `tid`).
// local
func xaAirR2u64F61HotIs(iv []any, i int64, n int64, rawM any, fixM any, fit61M any, selM any, subst any, factM any, valtbl any, tid int64, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			rawM,
			fixM,
			selM,
			subst,
			tid,
			chg,
		}
	} else {
		ins0 := alVecRef(iv, i)
		ins := func() any { if (alLen(subst) == 0) { return ins0 }; return xaAirOptSubstInst(ins0, subst) }()
		schg := (!(alEq(ins, ins0)))
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		at := xaAirInstAttrs(ins)
		fs := xaAirInstFacts(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		sm0 := selM
		fx1 := func() any {
			if (alTruthy(one) &&
				(alEqual(op, "l.fix.word") ||
					(alEqual(op, "h.const") &&
						pairp(as) &&
						alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
						alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(as))))) ||
					(alEqual(op, "l.select") &&
						alEqual(dty, "val") &&
						(xaListLen(as) == 3) &&
						alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
						alHas(fixM, xaAirVOpArg1(nth(1, as))) &&
						alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
						alHas(fixM, xaAirVOpArg1(nth(2, as)))))) {
				return alPut(fixM, d0, true)
			} else {
				return fixM
			}
		}()
		pfx := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(iv, 0, i, nil) }()
		keep := func() any {
			if alTruthy(chg) {
				return alCons(ins, acc)
			} else if alTruthy(schg) {
				return alCons(ins, pfx)
			} else {
				return nil
			}
		}()
		if (alTruthy(one) &&
			alEqual(op, "h.const") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
			alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(as))))) {
			return xaAirR2u64F61HotIs(
				iv,
				alWrap((i + 1)),
				n,
				alPut(rawM, d0, alHead(as)),
				fx1,
				fit61M,
				sm0,
				subst,
				factM,
				valtbl,
				tid,
				keep,
				alOr(chg, func() any { return schg }),
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(fit61M, xaAirVOpArg1(nth(0, as)))) {
			return xaAirR2u64F61HotIs(
				iv,
				alWrap((i + 1)),
				n,
				alPut(rawM, d0, nth(0, as)),
				fx1,
				fit61M,
				sm0,
				subst,
				factM,
				valtbl,
				tid,
				keep,
				alOr(chg, func() any { return schg }),
			)
		} else if (alTruthy(one) &&
			(alEqual(op, "l.fix.word") || alEqual(op, "l.val.bits") || alEqual(op, "l.copy")) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
			sn := xaAirVOpArg1(alHead(as))
			sr := alGet(rawM, sn)
			rm1 := func() any { if (sr == nil) { return rawM }; return alPut(rawM, d0, sr) }()
			fx2 := func() any { if (alEqual(op, "l.val.bits") && alHas(fx1, sn)) { return alPut(fx1, d0, true) }; return fx1 }()
			return xaAirR2u64F61HotIs(
				iv,
				alWrap((i + 1)),
				n,
				rm1,
				fx2,
				fit61M,
				sm0,
				subst,
				factM,
				valtbl,
				tid,
				keep,
				alOr(chg, func() any { return schg }),
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.sar") &&
			alEqual(dty, "i64") &&
			(fs == nil) &&
			(at == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			(!(alHas(factM, d0))) &&
			alHas(rawM, xaAirVOpArg1(nth(0, as)))) {
			r := alGet(rawM, xaAirVOpArg1(nth(0, as)))
			k := xaAirVOpArg1(nth(1, as))
			if (numberp(k) && (!f64p(k)) && (k == 3)) {
				return xaAirR2u64F61HotIs(
					iv,
					alWrap((i + 1)),
					n,
					rawM,
					fx1,
					fit61M,
					sm0,
					alPut(subst, d0, r),
					factM,
					valtbl,
					tid,
					pfx,
					true,
				)
			} else if (numberp(k) && (!f64p(k)) && (k > 3) && (k <= 63) && alEq(xaAirVOpTag(r), alSym("var"))) {
				ni := xaAirMkInst(
					ds,
					"l.sar",
					[]any{r, []any{alSym("imm-i"), alWrap((k - 3))}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
				return xaAirR2u64F61HotIs(
					iv,
					alWrap((i + 1)),
					n,
					rawM,
					fx1,
					fit61M,
					sm0,
					subst,
					factM,
					valtbl,
					tid,
					alCons(ni, pfx),
					true,
				)
			} else {
				return xaAirR2u64F61HotIs(
					iv,
					alWrap((i + 1)),
					n,
					rawM,
					fx1,
					fit61M,
					sm0,
					subst,
					factM,
					valtbl,
					tid,
					keep,
					alOr(chg, func() any { return schg }),
				)
			}
		} else if (alTruthy(one) &&
			alEqual(op, "l.and") &&
			alEqual(dty, "i64") &&
			(fs == nil) &&
			(at == nil) &&
			(xaListLen(as) == 2) &&
			(!(alHas(factM, d0))) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEqual(nth(1, as), []any{alSym("imm-i"), 7}) &&
					(alHas(rawM, xaAirVOpArg1(nth(0, as))) || alHas(fx1, xaAirVOpArg1(nth(0, as))))) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(nth(0, as), []any{alSym("imm-i"), 7}) &&
					(alHas(rawM, xaAirVOpArg1(nth(1, as))) || alHas(fx1, xaAirVOpArg1(nth(1, as))))))) {
			return xaAirR2u64F61HotIs(
				iv,
				alWrap((i + 1)),
				n,
				rawM,
				fx1,
				fit61M,
				sm0,
				alPut(subst, d0, []any{alSym("imm-i"), 0}),
				factM,
				valtbl,
				tid,
				pfx,
				true,
			)
		} else if (alTruthy(one) &&
			alEqual(dty, "b1") &&
			(fs == nil) &&
			alTruthy(xaAirR2u64ScmpP(op)) &&
			(xaListLen(as) == 2) &&
			((at == nil) || alTruthy(xaAirOptLSrCmpAttrsOkP(at))) &&
			(!(xaAirR2u64ResRaw(nth(0, as), rawM) == nil)) &&
			(!(xaAirR2u64ResRaw(nth(1, as), rawM) == nil))) {
			ra := xaAirR2u64ResRaw(nth(0, as), rawM)
			rb := xaAirR2u64ResRaw(nth(1, as), rawM)
			ni := xaAirMkInst(ds, op, []any{ra, rb}, nil, xaAirInstSrc(ins), nil)
			return xaAirR2u64F61HotIs(
				iv,
				alWrap((i + 1)),
				n,
				rawM,
				fx1,
				fit61M,
				sm0,
				subst,
				factM,
				valtbl,
				tid,
				alCons(ni, pfx),
				true,
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.select") &&
			alEqual(dty, "i64") &&
			(fs == nil) &&
			(at == nil) &&
			(xaListLen(as) == 3) &&
			(!(alHas(factM, d0))) &&
			alTruthy(func() any {
				sk := xaAirR2u64SelKey(nth(0, as), nth(1, as), nth(2, as))
				return ((!(sk == nil)) && alHas(sm0, sk))
			}())) {
			ex := alGet(sm0, xaAirR2u64SelKey(nth(0, as), nth(1, as), nth(2, as)))
			return xaAirR2u64F61HotIs(
				iv,
				alWrap((i + 1)),
				n,
				rawM,
				fx1,
				fit61M,
				sm0,
				alPut(subst, d0, []any{alSym("var"), ex}),
				factM,
				valtbl,
				tid,
				pfx,
				true,
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.select") &&
			(alEqual(dty, "val") || alEqual(dty, "i64")) &&
			(fs == nil) &&
			(at == nil) &&
			(xaListLen(as) == 3) &&
			(!(xaAirR2u64ResRaw(nth(1, as), rawM) == nil)) &&
			(!(xaAirR2u64ResRaw(nth(2, as), rawM) == nil))) {
			co := nth(0, as)
			ra := xaAirR2u64ResRaw(nth(1, as), rawM)
			rb := xaAirR2u64ResRaw(nth(2, as), rawM)
			sk := xaAirR2u64SelKey(co, ra, rb)
			hit := func() any { if (sk == nil) { return nil }; return alGet(sm0, sk) }()
			if (!(hit == nil)) {
				return xaAirR2u64F61HotIs(
					iv,
					alWrap((i + 1)),
					n,
					alPut(rawM, d0, []any{alSym("var"), hit}),
					fx1,
					fit61M,
					sm0,
					subst,
					factM,
					valtbl,
					tid,
					keep,
					alOr(chg, func() any { return schg }),
				)
			} else {
				fr := xaAirOptFreshVar("_f61s_", tid, valtbl)
				sr := alHead(fr)
				ni := xaAirMkInst([]any{[]any{sr, "i64"}}, "l.select", []any{co, ra, rb}, nil, xaAirInstSrc(ins), nil)
				return xaAirR2u64F61HotIs(
					iv,
					alWrap((i + 1)),
					n,
					alPut(rawM, d0, []any{alSym("var"), sr}),
					fx1,
					alPut(fit61M, sr, true),
					func() any { if (sk == nil) { return sm0 }; return alPut(sm0, sk, sr) }(),
					subst,
					factM,
					valtbl,
					alTail(fr),
					alCons(ins, alCons(ni, pfx)),
					true,
				)
			}
		} else {
			return xaAirR2u64F61HotIs(
				iv,
				alWrap((i + 1)),
				n,
				rawM,
				fx1,
				fit61M,
				sm0,
				subst,
				factM,
				valtbl,
				tid,
				keep,
				alOr(chg, func() any { return schg }),
			)
		}
	}
}

// True when every incoming edge in `es` comes from a distinct predecessor block id.
// local
func xaAirR2u64UniqPredsP(es any, seen any) any {
	if (es == nil) {
		return true
	} else if alHas(seen, alHead(alHead(es))) {
		return nil
	} else {
		return xaAirR2u64UniqPredsP(alTail(es), alPut(seen, alHead(alHead(es)), true))
	}
}

// RPO walk for Sub-Pass 3 (`fit61` raw-`i64` unboxing across dominator tree, joins, selects, and cold remat).
// local
func xaAirR2u64F61Rpo(rpo any, blocks []any, blkidx any, inM any, idom any, instTgts any, factM any, defM any, fit61M any, ktM any, m8E any, fxE any, kve any, rawE0 any, fixE0 any, valtbl any, exRaw any, exFix any, exSel any, aps any, eapp any, prepM any, edits any, subst any, tid int64, chg any) any {
	if (rpo == nil) {
		return []any{edits, aps, eapp, prepM, subst, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bn := alStr(xaAirBlkName(blk))
		bat := xaAirBlkAttrs(blk)
		nb := alLen(blocks)
		coldP := alOr(xaAirVHasAttrP(bat, "cold"), func() any { return xaAirVHasAttrP(bat, "pwf-cold") })
		p := func() any {
			if (b == 0) {
				return -1
			} else {
				ip := alGet(idom, b)
				if (ip == nil) {
					return -1
				} else {
					return ip
				}
			}
		}()
		es := alGet(inM, b)
		r0 := func() any {
			if (b == 0) {
				return rawE0
			} else if ((p >= 0) && alHas(exRaw, p)) {
				return alGet(exRaw, p)
			} else {
				return map[any]any{}
			}
		}()
		f0 := func() any {
			if (b == 0) {
				return fixE0
			} else if ((p >= 0) && alHas(exFix, p)) {
				return alGet(exFix, p)
			} else {
				return map[any]any{}
			}
		}()
		s0 := func() any {
			if ((b > 0) &&
				(!alTruthy(coldP)) &&
				(!(alTruthy(xaAirVHasAttrP(bat, "handler")))) &&
				(!(alTruthy(xaAirVHasAttrP(bat, "loop-header")))) &&
				(p >= 0) &&
				alHas(exSel, p)) {
				return alGet(exSel, p)
			} else {
				return map[any]any{}
			}
		}()
		ed := alAnd((p >= 0), func() any { return xaAirR2u64EdgeDomP(p, b, blocks, blkidx, inM, idom, nb) })
		m8p := func() any { if alTruthy(ed) { return alGet(m8E, p) }; return nil }()
		r1 := func() any { if ((!(m8p == nil)) && (nth(2, m8p) == b) && (!(alHas(ktM, nth(0, m8p))))) { return alPut(r0, nth(0, m8p), []any{alSym("var"), nth(1, m8p)}) }; return r0 }()
		fxp := func() any { if alTruthy(ed) { return alGet(fxE, p) }; return nil }()
		f1 := func() any { if ((!(fxp == nil)) && (alHead(fxp) == b)) { return xaAirR2u64F61AddFix(alTail(fxp), f0) }; return f0 }()
		kvp := func() any { if (alTruthy(ed) && (p == 0)) { return alGet(kve, b) }; return nil }()
		rk := func() any { if (kvp == nil) { return alCons(r1, f1) }; return xaAirR2u64F61ApplyKve(kvp, r1, f1) }()
		r2 := alHead(rk)
		f2 := alTail(rk)
		doJoin := alAnd(
			(b > 0),
			func() any {
				return alAnd(
					(!alTruthy(coldP)),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(bat, "handler")))),
							func() any {
								return alAnd(
									(!(alTruthy(xaAirVHasAttrP(bat, "loop-header")))),
									func() any {
										return alAnd(
											(!(alHas(instTgts, bn))),
											func() any {
												return alAnd(
													pairp(es),
													func() any {
														return alAnd(
															pairp(alTail(es)),
															func() any {
																return alAnd(
																	pairp(xaAirBlkParams(blk)),
																	func() any {
																		return alAnd(
																			xaAirR2u64UniqPredsP(es, map[any]any{}),
																			func() any {
																				return xaAirR2u64AllPredsVis(es, exFix)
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
		jr := func() any {
			if alTruthy(doJoin) {
				return xaAirR2u64F61JoinPs(
					xaAirBlkParams(blk),
					0,
					b,
					es,
					blocks,
					factM,
					exRaw,
					exFix,
					valtbl,
					r2,
					f2,
					aps,
					eapp,
					prepM,
					tid,
					nil,
				)
			} else {
				return []any{r2, f2, aps, eapp, prepM, tid, nil}
			}
		}()
		r3 := nth(0, jr)
		f3 := nth(1, jr)
		aps1 := nth(2, jr)
		eapp1 := nth(3, jr)
		prep1 := nth(4, jr)
		tid1 := nth(5, jr)
		jchg := nth(6, jr)
		s1 := func() any { if (alTruthy(doJoin) && alTruthy(jchg)) { return xaAirR2u64F61SeedJsel(xaAirBlkParams(blk), 0, xaAirBlkParams(blk), es, defM, r3, s0) }; return s0 }()
		iv := xaAirBlkInsts(blk)
		if alTruthy(coldP) {
			cr := xaAirR2u64F61ColdIs(
				iv,
				0,
				alLen(iv),
				r3,
				f3,
				fit61M,
				xaAirR2u64BpDefs(xaAirBlkParams(alVecRef(blocks, 0)), 0, map[any]any{}),
				factM,
				valtbl,
				map[any]any{},
				tid1,
				nil,
				nil,
			)
			ed1 := func() any { if alTruthy(nth(5, cr)) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, cr), xaAirBlkTerm(blk), bat)) }; return edits }()
			return xaAirR2u64F61Rpo(
				alTail(rpo),
				blocks,
				blkidx,
				inM,
				idom,
				instTgts,
				factM,
				defM,
				fit61M,
				ktM,
				m8E,
				fxE,
				kve,
				rawE0,
				fixE0,
				valtbl,
				alPut(exRaw, b, nth(1, cr)),
				alPut(exFix, b, nth(2, cr)),
				alPut(exSel, b, map[any]any{}),
				aps1,
				eapp1,
				prep1,
				ed1,
				subst,
				nth(4, cr),
				alOr(chg, func() any { return nth(5, cr) }),
			)
		} else {
			hr := xaAirR2u64F61HotIs(iv, 0, alLen(iv), r3, f3, fit61M, s1, subst, factM, valtbl, tid1, nil, nil)
			tm0 := xaAirBlkTerm(blk)
			tm1 := func() any { if ((tm0 == nil) || (alLen(nth(4, hr)) == 0)) { return tm0 }; return xaAirOptSubstTerm(tm0, nth(4, hr)) }()
			bchg := alOr(nth(6, hr), func() any { return (!(alEq(tm1, tm0))) })
			ed1 := func() any { if alTruthy(bchg) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, hr), tm1, bat)) }; return edits }()
			return xaAirR2u64F61Rpo(
				alTail(rpo),
				blocks,
				blkidx,
				inM,
				idom,
				instTgts,
				factM,
				defM,
				fit61M,
				ktM,
				m8E,
				fxE,
				kve,
				rawE0,
				fixE0,
				valtbl,
				alPut(exRaw, b, nth(1, hr)),
				alPut(exFix, b, nth(2, hr)),
				alPut(exSel, b, nth(3, hr)),
				aps1,
				eapp1,
				prep1,
				ed1,
				nth(4, hr),
				nth(5, hr),
				alOr(chg, func() any { return alOr(jchg, func() any { return bchg }) }),
			)
		}
	}
}

// Appends extra edge args from `eapp` onto one `blk-ref` operand from block `b`.
// local
func xaAirR2u64AppBref(op any, b int64, blkidx any, eapp any) any {
	tb := alGet(blkidx, alStr(xaAirVOpArg1(op)))
	ex := func() any { if (tb == nil) { return nil }; return alGet(eapp, alCat(alStr(b), alCat(">", alStr(tb)))) }()
	if (ex == nil) {
		return op
	} else {
		return []any{alSym("blk-ref"), xaAirVOpArg1(op), xaAppendFast(xaAirVOpArg2(op), reverse(ex))}
	}
}

// Appends extra edge args from `eapp` onto `blk-ref`/`sw-arm` terminator operands of block `b`.
// local
func xaAirR2u64AppTops(ops any, b int64, blkidx any, eapp any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			return xaAirR2u64AppTops(
				alTail(ops),
				b,
				blkidx,
				eapp,
				alCons(xaAirR2u64AppBref(op, b, blkidx, eapp), acc),
			)
		} else if (alEq(tg, alSym("sw-arm")) && alEq(xaAirVOpTag(nth(2, op)), alSym("blk-ref"))) {
			return xaAirR2u64AppTops(
				alTail(ops),
				b,
				blkidx,
				eapp,
				alCons([]any{alSym("sw-arm"), nth(1, op), xaAirR2u64AppBref(nth(2, op), b, blkidx, eapp)}, acc),
			)
		} else {
			return xaAirR2u64AppTops(alTail(ops), b, blkidx, eapp, alCons(op, acc))
		}
	}
}

// Inserts reversed `h0` immediately after any leading pinned ops (`h.refine`, etc.) of `l0`.
// local
func xaAirR2u64InsAfterPin(l0 any, h0 any, pinAcc any) any {
	if (pairp(l0) && alTruthy(xaAirR1PinnedInstP(alHead(l0)))) {
		return xaAirR2u64InsAfterPin(alTail(l0), h0, alCons(alHead(l0), pinAcc))
	} else {
		return xaAppendFast(reverse(pinAcc), xaAppendFast(reverse(h0), l0))
	}
}

// Applies `edits`, `aps`, `head0` (blk 0 prepend after pinned prefix), `prep-m` (pre-term insts), and `eapp` to `blocks`.
// local
func xaAirR2u64F61Apply(blocks []any, b int64, nb int64, blkidx any, edits any, aps any, head0 any, prepM any, eapp any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b0 := func() any { if alHas(edits, b) { return alGet(edits, b) }; return alVecRef(blocks, b) }()
		ap := alGet(aps, b)
		nps := func() any { if (ap == nil) { return xaAirBlkParams(b0) }; return xaAppendFast(xaAirBlkParams(b0), reverse(ap)) }()
		h0 := func() any { if (b == 0) { return head0 }; return nil }()
		pr := alGet(prepM, b)
		iv0 := xaAirBlkInsts(b0)
		iv1 := func() any {
			if ((h0 == nil) && (pr == nil)) {
				return iv0
			} else {
				l0 := reverse(xaAirOptGvnPrefix(iv0, 0, alLen(iv0), nil))
				l1 := func() any { if (h0 == nil) { return l0 }; return xaAirR2u64InsAfterPin(l0, h0, nil) }()
				return xaAirListToVec(func() any { if (pr == nil) { return l1 }; return xaAppendFast(l1, reverse(pr)) }())
			}
		}()
		tm0 := xaAirBlkTerm(b0)
		tm1 := func() any {
			if ((tm0 == nil) || (alLen(eapp) == 0)) {
				return tm0
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm0),
					xaAirR2u64AppTops(xaAirTermArgs(tm0), b, blkidx, eapp, nil),
					xaAirTermSrc(tm0),
					xaAirTermAttrs(tm0),
				)
			}
		}()
		return xaAirR2u64F61Apply(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			edits,
			aps,
			head0,
			prepM,
			eapp,
			alCons(xaAirMkBlk(b, xaAirBlkName(b0), nps, iv1, tm1, xaAirBlkAttrs(b0)), acc),
		)
	}
}

// Sub-pass 3: dominator-scoped `fit61` raw-i64 unboxing of `l.mul.ovf x 8` & `i32`/`u8` compare, select, phi & store loops.
// local
func xaAirR2u64Fit61UnboxFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if (nb == 0) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		pre := xaAirR2u64F61Prescan(
			blocks,
			0,
			nb,
			blkidx,
			valtbl,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nil,
		)
		if (!(alTruthy(nth(5, pre)))) {
			return fn
		} else {
			pri := func() any { if (nb == 1) { return []any{map[any]any{}, []any{0}, alPut(map[any]any{}, 0, 0)} }; return xaAirOptBlksPri(blocks, blkidx) }()
			rpo := nth(1, pri)
			idom := nth(2, pri)
			inM := xaAirR2u64InEdges(blocks, 0, nb, blkidx, map[any]any{})
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			factM := xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			hasM8 := (alLen(nth(3, pre)) > 0)
			es := func() any {
				if (alTruthy(nth(6, pre)) && alTruthy(hasM8)) {
					return xaAirR2u64F61EntrySeeds(
						xaAirBlkParams(alVecRef(blocks, 0)),
						nth(1, pre),
						alGet(nth(4, pre), 0),
						blocks,
						blkidx,
						inM,
						idom,
						nb,
						valtbl,
						0,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						nil,
					)
				} else {
					return []any{map[any]any{}, map[any]any{}, map[any]any{}, nil, nil, 0}
				}
			}()
			prep0 := func() any { if (nth(4, es) == nil) { return map[any]any{} }; return alPut(map[any]any{}, 0, nth(4, es)) }()
			rr := xaAirR2u64F61Rpo(
				rpo,
				blocks,
				blkidx,
				inM,
				idom,
				instTgts,
				factM,
				nth(2, pre),
				nth(0, pre),
				nth(7, pre),
				nth(3, pre),
				nth(4, pre),
				nth(2, es),
				nth(0, es),
				nth(1, es),
				valtbl,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				prep0,
				map[any]any{},
				map[any]any{},
				nth(5, es),
				nil,
			)
			if (!(alTruthy(nth(5, rr)))) {
				return fn
			} else {
				sm := nth(4, rr)
				if ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, sm))))) {
					return fn
				} else {
					b0 := xaAirR2u64F61Apply(
						blocks,
						0,
						nb,
						blkidx,
						nth(0, rr),
						nth(1, rr),
						nth(3, es),
						nth(3, rr),
						nth(2, rr),
						nil,
					)
					f0 := xaAirOptLCfgDce(
						xaAirOptRebuildFn(
							fn,
							func() any { if (alLen(sm) == 0) { return b0 }; return xaAirOptApplySubstBlks(b0, 0, nb, sm, nil) }(),
						),
					)
					f1 := func() any { if alTruthy(hasM8) { return xaAirOptLCfgDce(xaAirOptLSr(f0)) }; return f0 }()
					return xaAirOptLCfgDce(xaAirOptDropDeadBpFn(f1))
				}
			}
		}
	}
}

// Returns source `i64` var when `vn` is defined by `(l.fix.word (var w))`, else nil.
// local
func xaAirR2u64FixwSrc(defM any, vn any) any {
	e := alGet(defM, vn)
	if (pairp(e) &&
		(!(alTail(e) == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(e))), "l.fix.word") &&
		pairp(xaAirInstArgs(alTail(e))) &&
		alEq(xaAirVOpTag(alHead(xaAirInstArgs(alTail(e)))), alSym("var"))) {
		return xaAirVOpArg1(alHead(xaAirInstArgs(alTail(e))))
	} else {
		return nil
	}
}

// True when `iv[i..n)` holds a store of `stv` targeting the exact same `(vec, idx)` as the slow `i64_vec_set` call.
func xaAirR2u64StoreMatchP(iv []any, i int64, n int64, stv any, vec any, idx any, defM any, vbM any, hcM any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		na := xaListLen(as)
		if (alEqual(op, "l.store") &&
			(na == 4) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), stv) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), vec) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i"))) {
			d := xaAirVOpArg1(nth(2, as))
			return ((d >= 11) &&
				(alMod(alWrap((d - 11)), 8) == 0) &&
				alHas(hcM, idx) &&
				(alGet(hcM, idx) == alDiv(alWrap((d - 11)), 8)))
		} else if (alEqual(op, "l.storex") &&
			(na == 6) &&
			alEq(xaAirVOpTag(nth(5, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(5, as)), stv) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), vec) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i"))) {
			ixv := xaAirVOpArg1(nth(2, as))
			sc := xaAirVOpArg1(nth(3, as))
			d := xaAirVOpArg1(nth(4, as))
			w2 := xaAirR2u64FixwSrc(defM, idx)
			if ((sc == 1) && (d == 11)) {
				return (alEqual(alGet(vbM, ixv), idx) || alEqual(w2, ixv))
			} else if ((sc == 1) && (alMod(alWrap((d - 11)), 8) == 0) && (!(w2 == nil))) {
				off := alWrap((d - 11))
				e := alGet(defM, w2)
				b2 := alOr(
					xaAirR2u64DefBin(defM, w2, "l.add", []any{alSym("imm-i"), off}),
					func() any {
						return func() any {
							if (pairp(e) &&
								(!(alTail(e) == nil)) &&
								alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(e))), "l.sub") &&
								(xaListLen(xaAirInstArgs(alTail(e))) == 2) &&
								alEq(xaAirVOpTag(nth(0, xaAirInstArgs(alTail(e)))), alSym("var")) &&
								alEqual(nth(1, xaAirInstArgs(alTail(e))), []any{alSym("imm-i"), alWrap((0 - off))})) {
								return xaAirVOpArg1(nth(0, xaAirInstArgs(alTail(e))))
							} else {
								return nil
							}
						}()
					},
				)
				return ((!(b2 == nil)) &&
					(alEqual(b2, ixv) ||
						(alHas(vbM, b2) && alHas(vbM, ixv) && alEqual(alGet(vbM, b2), alGet(vbM, ixv)))))
			} else if ((sc == 8) && (d == 11)) {
				return alOr(
					((!(w2 == nil)) && alEqual(xaAirR2u64DefBin(defM, w2, "l.shl", []any{alSym("imm-i"), 3}), ixv)),
					func() any {
						return func() any {
							s1 := xaAirR2u64DefBin(defM, ixv, "l.sar", []any{alSym("imm-i"), 3})
							return ((!(s1 == nil)) && alEqual(alGet(vbM, s1), idx))
						}()
					},
				)
			} else {
				return nil
			}
		} else {
			return xaAirR2u64StoreMatchP(iv, alWrap((i + 1)), n, stv, vec, idx, defM, vbM, hcM)
		}
	}
}

// Public entry: general-purpose raw-i64 unboxing of `i64-vec-ref`/`i32-vec-ref`/`u8-vec-ref` compare, select, phi & store loops.
func xaAirOptR2UnboxI64Fn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "ffi-export"))) {
		return fn
	} else {
		__th_1 := fn
		__th_2 := xaAirR2u64TrapFoldFn(__th_1)
		__th_3 := xaAirR2u64ExactUnboxFn(__th_2)
		return xaAirR2u64Fit61UnboxFn(__th_3)
	}
}

