// [Alien pure view (go) | 206 fns, 0 structs | 0 effectful]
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// src/xa_air_opt_airl_a2.aln -- AIR-L Allocation Coalescing and Jump Threading (companion shard of src/xa_air_opt_airl_a.aln)
// Allocation Coalescing (straight-line barrier-free runs, total <= YOUNG_MAX=32768)
// Extracts the constant 8-byte-aligned size (8..YOUNG_MAX) of an l.alloc eligible for coalescing, or -1.
func xaAirOptLConstAllocSize(ins any) any {
	op := xaAirInstOp(ins)
	if alEqual(func() any { if stringp(op) { return op }; return alStr(op) }(), "l.alloc") {
		args := xaAirInstArgs(ins)
		if (pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
			sz := xaAirVOpArg1(nth(0, args))
			if ((sz >= 8) && (sz <= xaAirYoungMax()) && (alMod(sz, 8) == 0)) {
				return sz
			} else {
				return -1
			}
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Identifies instructions that may GC, trap, call, or write-barrier, terminating an allocation-coalescing run.
func xaAirOptLCoalesceBarrierP(ins any) any {
	op := xaAirInstOp(ins)
	opstr := alStr(op)
	info := xaAirOpInfo(op)
	if (info == nil) {
		return true
	} else {
		flags := xaAirVOpFlags(info)
		eff := xaAirOptInstEffWithInfo(ins, info)
		return alOr(
			(!((eff & 508) == 0)),
			func() any {
				return alOr(
					(!((flags & 1001) == 0)),
					func() any {
						return alOr(
							xaAirVAnyCallOpP(opstr),
							func() any {
								return (alEqual(opstr, "h.mv.call") ||
									alEqual(opstr, "l.alloc") ||
									alEqual(opstr, "l.alloc.fill") ||
									alEqual(opstr, "l.store.wb") ||
									alEqual(opstr, "l.memcpy") ||
									alEqual(opstr, "l.memset") ||
									alEqual(opstr, "l.tc.store") ||
									alEqual(opstr, "l.sys") ||
									alEqual(opstr, "h.arena.enter") ||
									alEqual(opstr, "h.arena.exit") ||
									alEqual(opstr, "h.catch.enter") ||
									alEqual(opstr, "h.catch.exit") ||
									alEqual(opstr, "h.fuel"))
							},
						)
					},
				)
			},
		)
	}
}

// Strips prior alloc-batch-total and alloc-batch-member attributes so coalescing annotation stays idempotent.
func xaAirOptLStripBatchAttrs(attrs any) any {
	return xaAirOptAttrsDel(xaAirOptAttrsDel(attrs, "alloc-batch-total"), "alloc-batch-member")
}

// Clears stale allocation-coalescing attributes from an l.alloc instruction before re-marking.
func xaAirOptLClearBatchInst(ins any) any {
	if alEqual(alStr(xaAirInstOp(ins)), "l.alloc") {
		return xaAirMkInst(
			xaAirInstDsts(ins),
			xaAirInstOp(ins),
			xaAirInstArgs(ins),
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirOptLStripBatchAttrs(xaAirInstAttrs(ins)),
		)
	} else {
		return ins
	}
}

// Rewrites a block's instructions to stamp coalesced l.alloc leaders with alloc-batch-total and followers with alloc-batch-member.
func xaAirOptLMarkBatchInsts(insts any, i any, n any, batchMap any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := xaAirOptLClearBatchInst(alVecRef(insts, i))
		bval := func() any { if (batchMap == nil) { return nil }; return alGet(batchMap, i) }()
		nins := func() any {
			if (bval == nil) {
				return ins
			} else {
				nattrs := func() any { if alEq(bval, alSym("member")) { return xaAirOptAttrsSet(xaAirInstAttrs(ins), "alloc-batch-member", true) }; return xaAirOptAttrsSet(xaAirInstAttrs(ins), "alloc-batch-total", bval) }()
				return xaAirMkInst(
					xaAirInstDsts(ins),
					xaAirInstOp(ins),
					xaAirInstArgs(ins),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nattrs,
				)
			}
		}()
		return xaAirOptLMarkBatchInsts(insts, alWrap((i + 1)), n, batchMap, alCons(nins, acc))
	}
}

// Records a completed run of 2+ barrier-free l.alloc instructions into the batch-annotation map.
func xaAirOptLFlushBatch(leaderIdx any, members any, total any, batchMap any) any {
	if ((leaderIdx < 0) || (members == nil)) {
		return batchMap
	} else {
		return xaAirOptLFlushMembers(
			members,
			alPut(func() any { if (batchMap == nil) { return map[any]any{} }; return batchMap }(), leaderIdx, total),
		)
	}
}

// Marks every follower instruction index of a coalesced allocation batch as 'member.
func xaAirOptLFlushMembers(members any, batchMap any) any {
	if (members == nil) {
		return batchMap
	} else {
		return xaAirOptLFlushMembers(alTail(members), alPut(batchMap, alHead(members), alSym("member")))
	}
}

// Scans a block linearly to partition barrier-free constant l.alloc runs whose total size fits in YOUNG_MAX.
func xaAirOptLScanCoalesce(insts any, i any, n any, leaderIdx any, members any, total any, batchMap any) any {
	if (i >= n) {
		return xaAirOptLFlushBatch(leaderIdx, members, total, batchMap)
	} else {
		ins := alVecRef(insts, i)
		sz := xaAirOptLConstAllocSize(ins)
		if (sz > 0) {
			if ((leaderIdx >= 0) && ((total + sz) <= xaAirYoungMax())) {
				return xaAirOptLScanCoalesce(
					insts,
					alWrap((i + 1)),
					n,
					leaderIdx,
					alCons(i, members),
					(total + sz),
					batchMap,
				)
			} else {
				bm1 := xaAirOptLFlushBatch(leaderIdx, members, total, batchMap)
				return xaAirOptLScanCoalesce(insts, alWrap((i + 1)), n, i, nil, sz, bm1)
			}
		} else if ((leaderIdx >= 0) && alTruthy(xaAirOptLCoalesceBarrierP(ins))) {
			bm1 := xaAirOptLFlushBatch(leaderIdx, members, total, batchMap)
			return xaAirOptLScanCoalesce(insts, alWrap((i + 1)), n, -1, nil, 0, bm1)
		} else {
			return xaAirOptLScanCoalesce(insts, alWrap((i + 1)), n, leaderIdx, members, total, batchMap)
		}
	}
}

// True when any l.alloc in insts[i..n) carries a prior alloc-batch-total or alloc-batch-member attribute.
func xaAirOptLHasBatchAttrP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.alloc") &&
			alTruthy(func() any {
				at := xaAirInstAttrs(ins)
				return alAnd(
					pairp(at),
					func() any {
						return alOr(
							xaAirVHasAttrP(at, "alloc-batch-total"),
							func() any {
								return xaAirVHasAttrP(at, "alloc-batch-member")
							},
						)
					},
				)
			}())) {
			return true
		} else {
			return xaAirOptLHasBatchAttrP(insts, alWrap((i + 1)), n)
		}
	}
}

// Annotates coalesced allocation batches within a single basic block, stripping any stale batch attributes.
func xaAirOptLCoalesceBlk(blk any) any {
	insts := xaAirBlkInsts(blk)
	n := alLen(insts)
	bm := func() any { if (n < 2) { return nil }; return xaAirOptLScanCoalesce(insts, 0, n, -1, nil, 0, nil) }()
	if ((bm == nil) && (!(alTruthy(xaAirOptLHasBatchAttrP(insts, 0, n))))) {
		return alCons(blk, nil)
	} else {
		ninsts := xaAirOptLMarkBatchInsts(insts, 0, n, bm, nil)
		return alCons(xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			ninsts,
			xaAirBlkTerm(blk),
			xaAirBlkAttrs(blk),
		), true)
	}
}

// Runs allocation-coalescing batch annotation across every block in a block vector.
func xaAirOptLCoalesceBlks(blocks any, b any, nb any, acc any, changed any) any {
	if (b >= nb) {
		if (changed == nil) {
			return alCons(blocks, nil)
		} else {
			return alCons(xaAirListToVec(reverse(acc)), true)
		}
	} else {
		br := xaAirOptLCoalesceBlk(alVecRef(blocks, b))
		return xaAirOptLCoalesceBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			alCons(alHead(br), acc),
			alOr(changed, func() any { return alTail(br) }),
		)
	}
}

// L-level Jump Threading, Unreachable Block Pruning & Effect-Safe DCE
// Detects an empty, parameterless, non-entry/non-handler/non-loop-header jump-only block and returns its target 'blk-ref.
func xaAirOptLPassthruTarget(blk any) any {
	bparams := xaAirBlkParams(blk)
	binsts := xaAirBlkInsts(blk)
	if ((xaAirBlkId(blk) == 0) || pairp(bparams) || (!(alLen(binsts) == 0))) {
		return nil
	} else {
		term := xaAirBlkTerm(blk)
		battrs := xaAirBlkAttrs(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if ((!(term == nil)) &&
			alTruthy(func() any {
				top := xaAirTermOp(term)
				return alEqual(func() any { if stringp(top) { return top }; return alStr(top) }(), "jump")
			}()) &&
			pairp(targs) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "handler")))) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "loop-header"))))) {
			tgt := alHead(targs)
			if (alEq(xaAirVOpTag(tgt), alSym("blk-ref")) && (!(alEqual(xaAirVOpArg1(tgt), xaAirBlkName(blk))))) {
				return tgt
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Shares a whole-function use count lazily across the structurally eligible branch joins and identity forwarders.
func xaAirOptLBuildPtCbrMaps(blocks any, b any, nb any, usesM any, ptM any, cbrM any) any {
	if (b >= nb) {
		return alCons(ptM, cbrM)
	} else {
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		pt := xaAirOptLPassthruTarget(blk)
		fwd := func() any { if (pt == nil) { return xaAirOptLFwdIdCand(blk) }; return nil }()
		cand := func() any { if ((pt == nil) && (fwd == nil)) { return xaAirOptLCbrCandidate(blk) }; return nil }()
		nu := func() any { if (((!(fwd == nil)) || (!(cand == nil))) && (usesM == nil)) { return xaAirOptCountUsesBlks(blocks, 0, nb, map[any]any{}) }; return usesM }()
		npt := func() any {
			if (!(pt == nil)) {
				return alPut(ptM, bname, pt)
			} else if ((!(fwd == nil)) && alTruthy(xaAirOptLCbrSingleUsesP(alTail(fwd), nu))) {
				return alPut(ptM, bname, alHead(fwd))
			} else {
				return ptM
			}
		}()
		ncbr := func() any { if ((!(cand == nil)) && alTruthy(xaAirOptLCbrSingleUsesP(alTail(cand), nu))) { return alPut(cbrM, bname, alHead(cand)) }; return cbrM }()
		return xaAirOptLBuildPtCbrMaps(blocks, alWrap((b + 1)), nb, nu, npt, ncbr)
	}
}

// First pass of xa-air-opt-l-pt-cbr-maps: the passthrough map plus the threading/forwarder candidates in block order.
// Returns `(pt-m cands-rev want nw)`.
func xaAirOptLPtCbrScan(blocks any, b any, nb any, ptM any, cands any, want any, nw int64) any {
	if (b >= nb) {
		return []any{ptM, cands, want, nw}
	} else {
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		pt := xaAirOptLPassthruTarget(blk)
		fwd := func() any { if (pt == nil) { return xaAirOptLFwdIdCand(blk) }; return nil }()
		cand := func() any { if ((pt == nil) && (fwd == nil)) { return xaAirOptLCbrCandidate(blk) }; return nil }()
		if (!(pt == nil)) {
			return xaAirOptLPtCbrScan(blocks, alWrap((b + 1)), nb, alPut(ptM, bname, pt), cands, want, nw)
		} else if (!(fwd == nil)) {
			wr := xaAirOptLCbrWantNames(alTail(fwd), want, nw)
			return xaAirOptLPtCbrScan(
				blocks,
				alWrap((b + 1)),
				nb,
				ptM,
				alCons(alCons(bname, alCons(alSym("fwd-cand"), fwd)), cands),
				alHead(wr),
				alTail(wr),
			)
		} else if (cand == nil) {
			return xaAirOptLPtCbrScan(blocks, alWrap((b + 1)), nb, ptM, cands, want, nw)
		} else {
			wr := xaAirOptLCbrWantNames(alTail(cand), want, nw)
			return xaAirOptLPtCbrScan(
				blocks,
				alWrap((b + 1)),
				nb,
				ptM,
				alCons(alCons(bname, cand), cands),
				alHead(wr),
				alTail(wr),
			)
		}
	}
}

// Gives each not yet wanted name a fresh counter slot; returns `(want . nw)`.
func xaAirOptLCbrWantNames(names any, want any, nw int64) any {
	if (names == nil) {
		return alCons(want, nw)
	} else if alHas(want, alHead(names)) {
		return xaAirOptLCbrWantNames(alTail(names), want, nw)
	} else {
		return xaAirOptLCbrWantNames(alTail(names), alPut(want, alHead(names), nw), alWrap((nw + 1)))
	}
}

// Counts the uses of wanted names into their slots of `cnt` in place, walking operands exactly like
// xa-air-opt-count-uses-ops (edge arguments of `blk-ref` and `sw-arm` operands included).
// local
// !unique: cnt: !i64-vec, -> !i64-vec
func xaAirOptLCbrCountOps(wl any, want any, cnt []int64) []int64 {
	if (wl == nil) {
		return cnt
	} else {
		op := alHead(wl)
		rem := alTail(wl)
		if (!pairp(op)) {
			return xaAirOptLCbrCountOps(rem, want, cnt)
		} else {
			tag := alHead(op)
			if alEq(tag, alSym("var")) {
				k := alGet(want, alHead(alTail(op)))
				if (k == nil) {
					return xaAirOptLCbrCountOps(rem, want, cnt)
				} else {
					return xaAirOptLCbrCountOps(rem, want, i64VecSet(cnt, k, alWrap((alVecRef(cnt, k) + 1))))
				}
			} else if alEq(tag, alSym("blk-ref")) {
				args := nth(2, op)
				return xaAirOptLCbrCountOps(
					func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
					want,
					cnt,
				)
			} else if alEq(tag, alSym("sw-arm")) {
				bref := nth(2, op)
				if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
					args := nth(2, bref)
					return xaAirOptLCbrCountOps(
						func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
						want,
						cnt,
					)
				} else {
					return xaAirOptLCbrCountOps(rem, want, cnt)
				}
			} else {
				return xaAirOptLCbrCountOps(rem, want, cnt)
			}
		}
	}
}

// Counts wanted-name uses over one block's instruction arguments.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
func xaAirOptLCbrCountInsts(insts any, i int64, n int64, want any, cnt []int64) []int64 {
	if (i >= n) {
		return cnt
	} else {
		return xaAirOptLCbrCountInsts(
			insts,
			alWrap((i + 1)),
			n,
			want,
			xaAirOptLCbrCountOps(xaAirInstArgs(alVecRef(insts, i)), want, cnt),
		)
	}
}

// Counts wanted-name uses over every block's instructions and terminator, like xa-air-opt-count-uses-blks.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
func xaAirOptLCbrCountBlks(blocks any, b int64, nb int64, want any, cnt []int64) []int64 {
	if (b >= nb) {
		return cnt
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		return xaAirOptLCbrCountBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			want,
			xaAirOptLCbrCountOps(
				func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }(),
				want,
				xaAirOptLCbrCountInsts(insts, 0, alLen(insts), want, cnt),
			),
		)
	}
}

// True when every name of a candidate has exactly one use in the counter slots.
func xaAirOptLCbrSingleSlotsP(names any, want any, cnt any) any {
	return alOr(
		(names == nil),
		func() any {
			return alAnd(
				(alVecRef(cnt, alGet(want, alHead(names))) == 1),
				func() any {
					return xaAirOptLCbrSingleSlotsP(alTail(names), want, cnt)
				},
			)
		},
	)
}

// Records each candidate whose names are all single-use into `(pt-m . cbr-m)`.
func xaAirOptLCbrCollectEx(candsRev any, want any, cnt any, ptM any, cbrM any) any {
	if (candsRev == nil) {
		return alCons(ptM, cbrM)
	} else {
		c := alHead(candsRev)
		if alEq(alHead(alTail(c)), alSym("fwd-cand")) {
			fc := alTail(alTail(c))
			return xaAirOptLCbrCollectEx(
				alTail(candsRev),
				want,
				cnt,
				func() any { if alTruthy(xaAirOptLCbrSingleSlotsP(alTail(fc), want, cnt)) { return alPut(ptM, alHead(c), alHead(fc)) }; return ptM }(),
				cbrM,
			)
		} else {
			return xaAirOptLCbrCollectEx(
				alTail(candsRev),
				want,
				cnt,
				ptM,
				func() any { if alTruthy(xaAirOptLCbrSingleSlotsP(alTail(alTail(c)), want, cnt)) { return alPut(cbrM, alHead(c), alHead(alTail(c))) }; return cbrM }(),
			)
		}
	}
}

// Passthrough and boolean-select threading maps `(pt-m . cbr-m)`, equal to xa-air-opt-l-build-pt-cbr-maps' but counting
// only the uses of the candidates' single-use names (in a dense counter vector) instead of every SSA name.
func xaAirOptLPtCbrMaps(blocks any, nb int64) any {
	sc := xaAirOptLPtCbrScan(blocks, 0, nb, map[any]any{}, nil, map[any]any{}, 0)
	cands := nth(1, sc)
	nw := nth(3, sc)
	if (cands == nil) {
		return alCons(nth(0, sc), map[any]any{})
	} else if (nw > xaAirOptDenseCap()) {
		return xaAirOptLBuildPtCbrMaps(blocks, 0, nb, nil, map[any]any{}, map[any]any{})
	} else {
		cnt := xaAirOptLCbrCountBlks(
			blocks,
			0,
			nb,
			nth(2, sc),
			i64VecMake(func() any { if (nw == 0) { return 1 }; return nw }(), 0),
		)
		return xaAirOptLCbrCollectEx(cands, nth(2, sc), cnt, nth(0, sc), map[any]any{})
	}
}

// Scans a predecessor for selected booleans and local constants; resolves the truth of the given edge argument.
func xaAirOptLScanPredSelects(insts any, i any, n any, defM any, selM any, argOp any) any {
	if (i >= n) {
		kind := xaAirOptValKind(argOp, defM)
		if alEq(kind, alSym("k-nil")) {
			return alSym("nil-val")
		} else if alEq(kind, alSym("k-non-nil")) {
			return alSym("non-nil-val")
		} else {
			return alGet(selM, xaAirVOpArg1(argOp))
		}
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (!stringp(d0)) {
			return xaAirOptLScanPredSelects(insts, alWrap((i + 1)), n, defM, selM, argOp)
		} else if (alEqual(opstr, "h.const") && pairp(args)) {
			atag := xaAirVOpTag(nth(0, args))
			if alEq(atag, alSym("imm-nil")) {
				return xaAirOptLScanPredSelects(
					insts,
					alWrap((i + 1)),
					n,
					alPut(defM, d0, []any{alSym("const-nil")}),
					selM,
					argOp,
				)
			} else if (alEq(atag, alSym("imm-t")) ||
				alEq(atag, alSym("imm-sym")) ||
				alEq(atag, alSym("imm-i")) ||
				alEq(atag, alSym("imm-f")) ||
				alEq(atag, alSym("imm-str")) ||
				alEq(atag, alSym("imm-data"))) {
				return xaAirOptLScanPredSelects(
					insts,
					alWrap((i + 1)),
					n,
					alPut(defM, d0, []any{alSym("const-non-nil")}),
					selM,
					argOp,
				)
			} else {
				return xaAirOptLScanPredSelects(insts, alWrap((i + 1)), n, defM, selM, argOp)
			}
		} else if alEqual(opstr, "l.tag") {
			return xaAirOptLScanPredSelects(
				insts,
				alWrap((i + 1)),
				n,
				alPut(defM, d0, []any{alSym("const-non-nil")}),
				selM,
				argOp,
			)
		} else if (alEqual(opstr, "l.select") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args)))) {
			cOp := nth(0, args)
			tk := xaAirOptValKind(nth(1, args), defM)
			fk := xaAirOptValKind(nth(2, args), defM)
			nsel := func() any { if (alEq(xaAirVOpTag(cOp), alSym("var")) && (!(tk == nil)) && (!(fk == nil)) && (!(alEq(tk, fk)))) { return alPut(selM, d0, []any{cOp, alEq(tk, alSym("k-non-nil"))}) }; return selM }()
			return xaAirOptLScanPredSelects(insts, alWrap((i + 1)), n, defM, nsel, argOp)
		} else {
			return xaAirOptLScanPredSelects(insts, alWrap((i + 1)), n, defM, selM, argOp)
		}
	}
}

// Follows chains of parameterless and identity-forwarding passthrough-jump blocks (up to 32 hops, cycle-guarded).
func xaAirOptLResolveBlkref(bref any, ptM any, visited any, steps any) any {
	if ((steps >= 32) || (!(pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))))) {
		return bref
	} else {
		bname := nth(1, bref)
		bargs := nth(2, bref)
		if alHas(visited, bname) {
			return bref
		} else {
			tgt := alGet(ptM, bname)
			if (tgt == nil) {
				return bref
			} else if ((bargs == nil) && pairp(tgt) && alEq(alHead(tgt), alSym("blk-ref"))) {
				return xaAirOptLResolveBlkref(tgt, ptM, alPut(visited, bname, true), alWrap((steps + 1)))
			} else if (pairp(bargs) &&
				pairp(tgt) &&
				alEq(alHead(tgt), alSym("fwd-id")) &&
				(xaListLen(bargs) == alHead(alTail(tgt)))) {
				return xaAirOptLResolveBlkref(
					[]any{alSym("blk-ref"), alTail(alTail(tgt)), bargs},
					ptM,
					alPut(visited, bname, true),
					alWrap((steps + 1)),
				)
			} else {
				return bref
			}
		}
	}
}

// Threads passthrough targets inside a single 'blk-ref or 'sw-arm operand.
func xaAirOptLThreadOp(opnd any, ptM any) any {
	if (!pairp(opnd)) {
		return alCons(opnd, nil)
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("blk-ref")) {
			res := xaAirOptLResolveBlkref(opnd, ptM, map[any]any{}, 0)
			return alCons(res, (!(alEq(res, opnd))))
		} else if alEq(tag, alSym("sw-arm")) {
			bref := nth(2, opnd)
			res := xaAirOptLResolveBlkref(bref, ptM, map[any]any{}, 0)
			if alEq(res, bref) {
				return alCons(opnd, nil)
			} else {
				return alCons([]any{alSym("sw-arm"), nth(1, opnd), res}, true)
			}
		} else {
			return alCons(opnd, nil)
		}
	}
}

// Threads passthrough targets across an operand list for terminators or h.case instructions.
func xaAirOptLThreadOps(ops any, ptM any, acc any, chg any) any {
	if (ops == nil) {
		return alCons(reverse(acc), chg)
	} else {
		r := xaAirOptLThreadOp(alHead(ops), ptM)
		return xaAirOptLThreadOps(
			alTail(ops),
			ptM,
			alCons(alHead(r), acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// Threads one `br` arm passing branch condition `cname` (known `truth-p` on this arm) into a `b1-direct` cbr block.
func xaAirOptLThreadBrArm(bref any, cname any, truthP any, ptM any, cbrM any) any {
	if (!(alEq(xaAirVOpTag(bref), alSym("blk-ref")))) {
		return alCons(bref, nil)
	} else {
		bname := xaAirVOpArg1(bref)
		bargs := xaAirVOpArg2(bref)
		if (pairp(bargs) &&
			(alTail(bargs) == nil) &&
			alEq(xaAirVOpTag(alHead(bargs)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(bargs)), cname)) {
			cbr := alGet(cbrM, bname)
			if ((!(cbr == nil)) && alEq(nth(0, cbr), alSym("b1-direct"))) {
				raw := func() any { if alTruthy(truthP) { return nth(1, cbr) }; return nth(2, cbr) }()
				res := func() any { if (alLen(ptM) == 0) { return raw }; return xaAirOptLResolveBlkref(raw, ptM, map[any]any{}, 0) }()
				return alCons(res, true)
			} else {
				return alCons(bref, nil)
			}
		} else {
			return alCons(bref, nil)
		}
	}
}

// Rewrites a jump passing a b1 or boolean-selected val, or a br arm passing its own condition, into a cbr-m join block.
func xaAirOptLThreadCbrTerm(term any, insts any, ptM any, cbrM any) any {
	if ((term == nil) || (alLen(cbrM) == 0)) {
		return alCons(term, nil)
	} else {
		top := alStr(xaAirTermOp(term))
		targs := xaAirTermArgs(term)
		if (alEqual(top, "br") &&
			pairp(targs) &&
			pairp(alTail(targs)) &&
			pairp(alTail(alTail(targs))) &&
			alEq(xaAirVOpTag(nth(0, targs)), alSym("var"))) {
			cname := xaAirVOpArg1(nth(0, targs))
			tr := xaAirOptLThreadBrArm(nth(1, targs), cname, true, ptM, cbrM)
			fr := xaAirOptLThreadBrArm(nth(2, targs), cname, nil, ptM, cbrM)
			if (alTruthy(alTail(tr)) || alTruthy(alTail(fr))) {
				return alCons(xaAirMkTerm(
					"br",
					[]any{nth(0, targs), alHead(tr), alHead(fr)},
					xaAirTermSrc(term),
					xaAirTermAttrs(term),
				), true)
			} else {
				return alCons(term, nil)
			}
		} else if (!(alEqual(top, "jump") &&
			pairp(targs) &&
			(alTail(targs) == nil) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")))) {
			return alCons(term, nil)
		} else {
			bref0 := alHead(targs)
			bref := func() any { if (alLen(ptM) == 0) { return bref0 }; return xaAirOptLResolveBlkref(bref0, ptM, map[any]any{}, 0) }()
			bname := xaAirVOpArg1(bref)
			bargs := xaAirVOpArg2(bref)
			cbr := func() any { if (pairp(bargs) && (alTail(bargs) == nil)) { return alGet(cbrM, bname) }; return nil }()
			if (cbr == nil) {
				return alCons(term, nil)
			} else {
				argOp := alHead(bargs)
				ckind := nth(0, cbr)
				tRef0 := nth(1, cbr)
				fRef0 := nth(2, cbr)
				tRef := func() any { if (alLen(ptM) == 0) { return tRef0 }; return xaAirOptLResolveBlkref(tRef0, ptM, map[any]any{}, 0) }()
				fRef := func() any { if (alLen(ptM) == 0) { return fRef0 }; return xaAirOptLResolveBlkref(fRef0, ptM, map[any]any{}, 0) }()
				if (!(alEq(xaAirVOpTag(argOp), alSym("var")))) {
					return alCons(term, nil)
				} else if alEq(ckind, alSym("b1-direct")) {
					return alCons(xaAirMkTerm("br", []any{argOp, tRef, fRef}, xaAirTermSrc(term), xaAirTermAttrs(term)), true)
				} else {
					si := xaAirOptLScanPredSelects(insts, 0, alLen(insts), map[any]any{}, map[any]any{}, argOp)
					wantNonNilForT := alEq(ckind, alSym("val-not-nil"))
					if (si == nil) {
						return alCons(term, nil)
					} else if (alEq(si, alSym("nil-val")) || alEq(si, alSym("non-nil-val"))) {
						target := func() any { if alEq(alEq(si, alSym("non-nil-val")), wantNonNilForT) { return tRef }; return fRef }()
						return alCons(xaAirMkTerm("jump", []any{target}, xaAirTermSrc(term), xaAirTermAttrs(term)), true)
					} else {
						flagOp := nth(0, si)
						flagToT := alEq(nth(1, si), wantNonNilForT)
						return alCons(xaAirMkTerm(
							"br",
							[]any{
								flagOp,
								func() any { if alTruthy(flagToT) { return tRef }; return fRef }(),
								func() any { if alTruthy(flagToT) { return fRef }; return tRef }(),
							},
							xaAirTermSrc(term),
							xaAirTermAttrs(term),
						), true)
					}
				}
			}
		}
	}
}

// Applies conditional-branch threading first and falls back to passthrough threading on jump/br/switch terminators.
func xaAirOptLThreadTerm(term any, insts any, ptM any, cbrM any) any {
	if (term == nil) {
		return alCons(nil, nil)
	} else {
		cr := xaAirOptLThreadCbrTerm(term, insts, ptM, cbrM)
		t1 := alHead(cr)
		cchg := alTail(cr)
		if (!(cchg == nil)) {
			return alCons(xaAirOptCollapseSameBr(t1), true)
		} else {
			opstr := alStr(xaAirTermOp(t1))
			if ((alLen(ptM) > 0) &&
				(alEqual(opstr, "jump") || alEqual(opstr, "br") || alEqual(opstr, "switch"))) {
				r := xaAirOptLThreadOps(xaAirTermArgs(t1), ptM, nil, nil)
				if (alTail(r) == nil) {
					return alCons(t1, nil)
				} else {
					nt := xaAirMkTerm(xaAirTermOp(t1), alHead(r), xaAirTermSrc(t1), xaAirTermAttrs(t1))
					return alCons(func() any { if alEqual(opstr, "br") { return xaAirOptCollapseSameBr(nt) }; return nt }(), true)
				}
			} else {
				return alCons(t1, nil)
			}
		}
	}
}

// Threads passthrough block references embedded inside h.case instructions within a block.
func xaAirOptLThreadInsts(insts any, i any, n any, ptM any, acc any, chg any) any {
	if ((i >= n) || (alLen(ptM) == 0)) {
		if ((chg == nil) || (alLen(ptM) == 0)) {
			return alCons(insts, nil)
		} else {
			return alCons(xaAirListToVec(reverse(acc)), chg)
		}
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		ir := func() any {
			if (alEqual(op, "h.case") || alEq(op, alSym("h.case"))) {
				r := xaAirOptLThreadOps(xaAirInstArgs(ins), ptM, nil, nil)
				if (alTail(r) == nil) {
					return alCons(ins, nil)
				} else {
					return alCons(xaAirMkInst(
						xaAirInstDsts(ins),
						op,
						alHead(r),
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					), true)
				}
			} else {
				return alCons(ins, nil)
			}
		}()
		return xaAirOptLThreadInsts(
			insts,
			alWrap((i + 1)),
			n,
			ptM,
			alCons(alHead(ir), acc),
			alOr(chg, func() any { return alTail(ir) }),
		)
	}
}

// Applies instruction (optional h.case scan) and terminator jump threading across every block in a function.
func xaAirOptLThreadBlksOpt(blocks any, b any, nb any, ptM any, cbrM any, scanInstsP any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ir := func() any { if alTruthy(scanInstsP) { return xaAirOptLThreadInsts(insts, 0, alLen(insts), ptM, nil, nil) }; return alCons(insts, nil) }()
		tr := xaAirOptLThreadTerm(xaAirBlkTerm(blk), insts, ptM, cbrM)
		bchg := alOr(alTail(ir), func() any { return alTail(tr) })
		nblk := func() any {
			if (bchg == nil) {
				return blk
			} else {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(ir),
					alHead(tr),
					xaAirBlkAttrs(blk),
				)
			}
		}()
		return xaAirOptLThreadBlksOpt(
			blocks,
			alWrap((b + 1)),
			nb,
			ptM,
			cbrM,
			scanInstsP,
			alCons(nblk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Orchestrates AIR-L passthrough and boolean-select conditional jump threading, optionally skipping h.case scans.
func xaAirOptLJumpThreadCoreOpt(blocks any, scanInstsP any) any {
	nb := alLen(blocks)
	maps := xaAirOptLPtCbrMaps(blocks, nb)
	ptM := alHead(maps)
	cbrM := alTail(maps)
	if ((alLen(ptM) == 0) && (alLen(cbrM) == 0)) {
		return alCons(blocks, nil)
	} else {
		return xaAirOptLThreadBlksOpt(blocks, 0, nb, ptM, cbrM, scanInstsP, nil, nil)
	}
}

// Orchestrates AIR-L passthrough and boolean-select conditional jump threading over a block vector.
func xaAirOptLJumpThreadCore(blocks any) any {
	return xaAirOptLJumpThreadCoreOpt(blocks, true)
}

// Combined AIR-L CFG cleanup pass: jump threading -> unreachable block pruning -> `!map` reverse-RPO DCE (reusing RPO & `blkidx`,
// falling back to use-count DCE whenever handler blocks or `h.case` instructions exist).
func xaAirOptLCfgDce(fn any) any {
	blocks0 := xaAirFnBlocks(fn)
	blkidx0 := xaAirFnBlkidx(fn)
	tr := xaAirOptLJumpThreadCore(blocks0)
	pr := xaAirOptPruneUnreachableWithRpo(alHead(tr), blkidx0, nil)
	pblks := nth(0, pr)
	exc := alOr(
		xaAirOptHasHandlerP(pblks, 0, alLen(pblks)),
		func() any {
			return xaAirOptRpoHasHcaseP(nth(3, pr), pblks)
		},
	)
	dr := xaAirOptDceAfterPrune(pr, exc)
	if (alTruthy(alTail(tr)) || alTruthy(nth(2, pr)) || alTruthy(alTail(dr))) {
		return xaAirOptRebuildFnBi(fn, alHead(dr), nth(1, pr))
	} else {
		return fn
	}
}

// Zero-live-range boolean constant folding for dominated `sandbox != 2` and `wp > 0` guards in AIR-L.
// Every folded predicate becomes a compile-time b1 constant without extending any SSA live range (MIR Rule R1).
// True for FFI runtime calls that enforce the Tier-1 `sandbox == 2` trap on entry and never mutate TC[sandbox].
func xaAirOptLSbposRtGatedP(rtn any) any {
	return (alEqual(rtn, "rt_ffi_find_json_special") ||
		alEqual(rtn, "rt_ffi_skip_json_ws") ||
		alEqual(rtn, "rt_ffi_span_eq") ||
		alEqual(rtn, "rt_ffi_memeq") ||
		alEqual(rtn, "rt_ffi_copy_at") ||
		alEqual(rtn, "rt_ffi_memcpy") ||
		alEqual(rtn, "rt_ffi_memset") ||
		alEqual(rtn, "rt_ffi_read_u8") ||
		alEqual(rtn, "rt_ffi_write_u8") ||
		alEqual(rtn, "rt_ffi_read_i64") ||
		alEqual(rtn, "rt_ffi_read_i64_fx") ||
		alEqual(rtn, "rt_ffi_write_i64") ||
		alEqual(rtn, "rt_ffi_read_i32") ||
		alEqual(rtn, "rt_ffi_read_u32") ||
		alEqual(rtn, "rt_ffi_write_i32") ||
		alEqual(rtn, "rt_ffi_read_u32_be") ||
		alEqual(rtn, "rt_ffi_write_u32_be") ||
		alEqual(rtn, "rt_ffi_read_u64_be") ||
		alEqual(rtn, "rt_ffi_write_u64_be") ||
		alEqual(rtn, "rt_ffi_read_f64") ||
		alEqual(rtn, "rt_ffi_write_f64") ||
		alEqual(rtn, "rt_ffi_read_f32") ||
		alEqual(rtn, "rt_ffi_write_f32") ||
		alEqual(rtn, "rt_ffi_f64_dot_ptr_u") ||
		alEqual(rtn, "rt_ffi_parse_f64_to") ||
		alEqual(rtn, "rt_ffi_scan_copy_json_str") ||
		alEqual(rtn, "rt_ffi_parse_i64_to") ||
		alEqual(rtn, "rt_ffi_read_leb128_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_array") ||
		alEqual(rtn, "rt_ffi_write_leb128") ||
		alEqual(rtn, "rt_ffi_write_zigzag") ||
		alEqual(rtn, "rt_ffi_write_zigzag_from") ||
		alEqual(rtn, "rt_ffi_write_zigzag_array") ||
		alEqual(rtn, "rt_ffi_write_bytes") ||
		alEqual(rtn, "rt_ffi_write_i64_dec"))
}

// True for verified call.rt targets that cannot mutate TC[sandbox] (Tier-1 FFI, read-only scan/string, pure numeric).
func xaAirOptLSbposRtPureP(rtn any) any {
	return alOr(
		xaAirOptLSbposRtGatedP(rtn),
		func() any {
			return (alEqual(rtn, "rt_b_bytes_find_json_special") ||
				alEqual(rtn, "rt_b_bytes_skip_json_ws") ||
				alEqual(rtn, "rt_b_bytes_find_byte") ||
				alEqual(rtn, "rt_b_bytes_find_byte_in") ||
				alEqual(rtn, "rt_b_bytes_find_html_special") ||
				alEqual(rtn, "rt_b_bytes_u32_at") ||
				alEqual(rtn, "rt_b_string_eq_at") ||
				alEqual(rtn, "rt_b_char_code_at") ||
				alEqual(rtn, "rt_add2") ||
				alEqual(rtn, "rt_sub2") ||
				alEqual(rtn, "rt_mul2") ||
				alEqual(rtn, "rt_add2_fold") ||
				alEqual(rtn, "rt_sub2_fold") ||
				alEqual(rtn, "rt_mul2_fold") ||
				alEqual(rtn, "rt_b_lt") ||
				alEqual(rtn, "rt_b_le") ||
				alEqual(rtn, "rt_b_gt") ||
				alEqual(rtn, "rt_b_ge") ||
				alEqual(rtn, "rt_b_eq") ||
				alEqual(rtn, "rt_f64_unbox"))
		},
	)
}

// Allowlist of non-call AIR-L/AIR-H instructions that cannot mutate TC[sandbox] (all stores/calls clear by default).
func xaAirOptLSbposSafeOpP(op any) any {
	if (alLen(op) < 3) {
		return nil
	} else {
		c0 := alAt(op, 0)
		c2 := alAt(op, 2)
		if (c0 == 104) {
			return (alEqual(op, "h.const") ||
				alEqual(op, "h.refine") ||
				alEqual(op, "h.check") ||
				alEqual(op, "h.is") ||
				alEqual(op, "h.copy"))
		} else if (!(c0 == 108)) {
			return nil
		} else if (c2 == 97) {
			return (alEqual(op, "l.add") || alEqual(op, "l.add.ovf") || alEqual(op, "l.and"))
		} else if (c2 == 98) {
			return (alEqual(op, "l.bits.f64") || alEqual(op, "l.bitcast") || alEqual(op, "l.bswap"))
		} else if (c2 == 99) {
			return (alEqual(op, "l.copy") ||
				alEqual(op, "l.clz") ||
				alEqual(op, "l.ctz") ||
				alEqual(op, "l.cvt.f64.f32") ||
				alEqual(op, "l.cvt.f32.f64") ||
				alEqual(op, "l.cvt.f64.i64") ||
				alEqual(op, "l.cvt.i64.f64"))
		} else if (c2 == 101) {
			return alEqual(op, "l.eq")
		} else if (c2 == 102) {
			return (alEqual(op, "l.fix.word") ||
				alEqual(op, "l.fadd") ||
				alEqual(op, "l.fsub") ||
				alEqual(op, "l.fmul") ||
				alEqual(op, "l.fdiv") ||
				alEqual(op, "l.feq") ||
				alEqual(op, "l.flt") ||
				alEqual(op, "l.fle") ||
				alEqual(op, "l.fgt") ||
				alEqual(op, "l.fge") ||
				alEqual(op, "l.fne") ||
				alEqual(op, "l.f64.to.i64") ||
				alEqual(op, "l.f64.bits") ||
				alEqual(op, "l.fmin") ||
				alEqual(op, "l.fmax") ||
				alEqual(op, "l.fcmp") ||
				alEqual(op, "l.fsqrt") ||
				alEqual(op, "l.ffloor") ||
				alEqual(op, "l.fceil") ||
				alEqual(op, "l.ftrunc") ||
				alEqual(op, "l.fma") ||
				alEqual(op, "l.fmsub"))
		} else if (c2 == 103) {
			return (alEqual(op, "l.gt") || alEqual(op, "l.ge"))
		} else if (c2 == 105) {
			return (alEqual(op, "l.i64.to.ptr") || alEqual(op, "l.i64.to.f64"))
		} else if (c2 == 108) {
			return (alEqual(op, "l.load") ||
				alEqual(op, "l.loadx") ||
				alEqual(op, "l.load.imm") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.le"))
		} else if (c2 == 109) {
			return (alEqual(op, "l.mul") || alEqual(op, "l.mul.ovf") || alEqual(op, "l.memcpy"))
		} else if (c2 == 110) {
			return (alEqual(op, "l.ne") || alEqual(op, "l.neg") || alEqual(op, "l.not") || alEqual(op, "l.nop"))
		} else if (c2 == 111) {
			return alEqual(op, "l.or")
		} else if (c2 == 112) {
			return (alEqual(op, "l.ptr.to.i64") || alEqual(op, "l.popcnt"))
		} else if (c2 == 115) {
			return (alEqual(op, "l.sub") ||
				alEqual(op, "l.sub.ovf") ||
				alEqual(op, "l.shl") ||
				alEqual(op, "l.shr") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.select") ||
				alEqual(op, "l.sext") ||
				alEqual(op, "l.store") ||
				alEqual(op, "l.storex"))
		} else if (c2 == 116) {
			return (alEqual(op, "l.tag") || alEqual(op, "l.tc.load") || alEqual(op, "l.trunc"))
		} else if (c2 == 117) {
			return (alEqual(op, "l.untag") ||
				alEqual(op, "l.ult") ||
				alEqual(op, "l.ule") ||
				alEqual(op, "l.ugt") ||
				alEqual(op, "l.uge"))
		} else if (c2 == 118) {
			return alEqual(op, "l.val.bits")
		} else if (c2 == 120) {
			return alEqual(op, "l.xor")
		} else if (c2 == 122) {
			return alEqual(op, "l.zext")
		} else {
			return nil
		}
	}
}

// True when an instruction is a canonical unindexed `(l.tc.load (type i64) (sym sandbox))` with no special attrs.
func xaAirOptLSbposTcSbP(op any, args any, attrs any) any {
	return (alEqual(op, "l.tc.load") &&
		(attrs == nil) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(args))), "i64") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-sym")) &&
		alEqual(alStr(xaAirVOpArg1(nth(1, args))), "sandbox"))
}

// Returns the SSA var name when `args` holds one `'var` and one `(imm-i want)` in either order, else nil.
func xaAirOptLSbposVarImm(args any, want any) any {
	if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		a := alHead(args)
		b := nth(1, args)
		if (alEq(xaAirVOpTag(a), alSym("var")) &&
			alEq(xaAirVOpTag(b), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(b), want)) {
			return xaAirVOpArg1(a)
		} else if (alEq(xaAirVOpTag(b), alSym("var")) &&
			alEq(xaAirVOpTag(a), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(a), want)) {
			return xaAirVOpArg1(b)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Returns the SSA var name `v` for `(l.gt v (i 0))` or `(l.lt (i 0) v)`, else nil.
func xaAirOptLSbposGt0Var(op any, args any) any {
	if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		a := alHead(args)
		b := nth(1, args)
		if (alEqual(op, "l.gt") &&
			alEq(xaAirVOpTag(a), alSym("var")) &&
			alEq(xaAirVOpTag(b), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(b), 0)) {
			return xaAirVOpArg1(a)
		} else if (alEqual(op, "l.lt") &&
			alEq(xaAirVOpTag(a), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(a), 0) &&
			alEq(xaAirVOpTag(b), alSym("var"))) {
			return xaAirVOpArg1(b)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extracts an SSA var name from `(nth k args)` when the operand is `'var`, else nil. Used to record proven
// non-null pointer slots on return from verified FFI runtime calls.
func xaAirOptLSbposNthVarName(args any, k any) any {
	n := xaListLen(args)
	if (k < n) {
		a := nth(k, args)
		if ((!(a == nil)) && alEq(xaAirVOpTag(a), alSym("var"))) {
			return xaAirVOpArg1(a)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Puts `v` into `m` when `v` is non-nil; returns `m` unchanged otherwise.
func xaAirOptLSbposMaybePut(m any, v any) any {
	if (v == nil) {
		return m
	} else {
		return alPut(m, v, true)
	}
}

// Records proven (val.bits p) > 0 on canonical user-space platforms (< 2^63); never populate with weaker !=0 facts pointer arguments guaranteed on normal return from verified FFI runtime calls.
func xaAirOptLSbposRtNzArgs(rtn any, args any, zeroM any, nzM any) any {
	a1 := func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }()
	p1 := func() any { if ((!(a1 == nil)) && alEq(xaAirVOpTag(a1), alSym("var"))) { return xaAirVOpArg1(a1) }; return nil }()
	if (p1 == nil) {
		return nzM
	} else if (alEqual(rtn, "rt_ffi_find_json_special") ||
		alEqual(rtn, "rt_ffi_skip_json_ws") ||
		alEqual(rtn, "rt_ffi_span_eq") ||
		alEqual(rtn, "rt_ffi_memset")) {
		return alPut(nzM, p1, true)
	} else if alEqual(rtn, "rt_ffi_memcpy") {
		m1 := alPut(nzM, p1, true)
		a2 := func() any { if pairp(alTail(alTail(args))) { return nth(2, args) }; return nil }()
		if ((!(a2 == nil)) && alEq(xaAirVOpTag(a2), alSym("var"))) {
			return alPut(m1, xaAirVOpArg1(a2), true)
		} else {
			return m1
		}
	} else if (alEqual(rtn, "rt_ffi_copy_at") ||
		alEqual(rtn, "rt_ffi_memeq") ||
		alEqual(rtn, "rt_ffi_write_zigzag_from") ||
		alEqual(rtn, "rt_ffi_write_zigzag_array")) {
		m1 := alPut(nzM, p1, true)
		a3 := func() any { if (pairp(alTail(alTail(args))) && pairp(alTail(alTail(alTail(args))))) { return nth(3, args) }; return nil }()
		if ((!(a3 == nil)) && alEq(xaAirVOpTag(a3), alSym("var"))) {
			return alPut(m1, xaAirVOpArg1(a3), true)
		} else {
			return m1
		}
	} else if (alEqual(rtn, "rt_ffi_scan_copy_json_str") ||
		alEqual(rtn, "rt_ffi_parse_i64_to") ||
		alEqual(rtn, "rt_ffi_parse_f64_to") ||
		alEqual(rtn, "rt_ffi_read_leb128_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_array")) {
		m1 := alPut(nzM, p1, true)
		return xaAirOptLSbposMaybePut(m1, xaAirOptLSbposNthVarName(args, 4))
	} else if (alEqual(rtn, "rt_ffi_read_u8") ||
		alEqual(rtn, "rt_ffi_write_u8") ||
		alEqual(rtn, "rt_ffi_read_i64") ||
		alEqual(rtn, "rt_ffi_read_i64_fx") ||
		alEqual(rtn, "rt_ffi_write_i64") ||
		alEqual(rtn, "rt_ffi_read_i32") ||
		alEqual(rtn, "rt_ffi_read_u32") ||
		alEqual(rtn, "rt_ffi_write_i32") ||
		alEqual(rtn, "rt_ffi_read_u32_be") ||
		alEqual(rtn, "rt_ffi_write_u32_be") ||
		alEqual(rtn, "rt_ffi_read_u64_be") ||
		alEqual(rtn, "rt_ffi_write_u64_be") ||
		alEqual(rtn, "rt_ffi_read_f64") ||
		alEqual(rtn, "rt_ffi_write_f64") ||
		alEqual(rtn, "rt_ffi_read_f32") ||
		alEqual(rtn, "rt_ffi_write_f32") ||
		alEqual(rtn, "rt_ffi_write_leb128") ||
		alEqual(rtn, "rt_ffi_write_zigzag") ||
		alEqual(rtn, "rt_ffi_write_bytes") ||
		alEqual(rtn, "rt_ffi_write_i64_dec") ||
		alEqual(rtn, "rt_ffi_ptr_add")) {
		return alPut(nzM, p1, true)
	} else {
		return nzM
	}
}

// True when a `call.rt` target is verified to return a tagged fixnum on every normal-return path.
func xaAirOptLSbposRtFixRetP(rtn any) any {
	return (alEqual(rtn, "rt_ffi_read_u8") ||
		alEqual(rtn, "rt_ffi_read_i64_fx") ||
		alEqual(rtn, "rt_ffi_read_i32") ||
		alEqual(rtn, "rt_ffi_read_u32") ||
		alEqual(rtn, "rt_ffi_read_u32_be") ||
		alEqual(rtn, "rt_ffi_scan_copy_json_str") ||
		alEqual(rtn, "rt_ffi_parse_i64_to") ||
		alEqual(rtn, "rt_ffi_parse_f64_to") ||
		alEqual(rtn, "rt_ffi_read_leb128_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_array") ||
		alEqual(rtn, "rt_ffi_write_leb128") ||
		alEqual(rtn, "rt_ffi_write_zigzag") ||
		alEqual(rtn, "rt_ffi_write_zigzag_from") ||
		alEqual(rtn, "rt_ffi_write_zigzag_array") ||
		alEqual(rtn, "rt_ffi_write_bytes") ||
		alEqual(rtn, "rt_ffi_write_i64_dec") ||
		alEqual(rtn, "rt_ffi_find_json_special") ||
		alEqual(rtn, "rt_ffi_skip_json_ws"))
}

// True when operand `opnd` is a proven fixnum SSA variable under `fix-v` (raw `'imm-i` immediates are never
// treated as tagged `val` fixnums, preventing any unboxed-immediate confusion on `l.select` or block edges).
func xaAirOptLSbposOpIsFixP(opnd any, ptype any, fixV any) any {
	return (alEq(xaAirVOpTag(opnd), alSym("var")) && alHas(fixV, xaAirVOpArg1(opnd)))
}

// True for instruction forms that introduce a fresh provably-fix-tagged value: `l.fix.word`, any
// instruction whose refinement facts already carry the "fix" bit, fixnum `h.const` / copy / refine / select,
// or single-dst `call.rt` to a runtime routine proven to always return a tagged fixnum on normal return.
func xaAirOptLSbposDefAddsFixP(op any, ins any, fixV any) any {
	if alEqual(op, "l.fix.word") {
		return true
	} else if alTruthy(xaAirVHasFactP(xaAirInstFacts(ins), "fix")) {
		return true
	} else if alEqual(op, "h.const") {
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		return alAnd(
			pairp(dsts),
			func() any {
				return alAnd(
					(alTail(dsts) == nil),
					func() any {
						return alAnd(
							pairp(args),
							func() any {
								return alAnd(
									(alTail(args) == nil),
									func() any {
										return alAnd(
											alEqual(alStr(xaAirVParamType(alHead(dsts))), "val"),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")),
													func() any {
														return xaAirLFixnumFits(xaAirVOpArg1(alHead(args)))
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
	} else if (alEqual(op, "h.refine") || alEqual(op, "h.copy") || alEqual(op, "l.copy")) {
		args := xaAirInstArgs(ins)
		return (pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alHas(fixV, xaAirVOpArg1(alHead(args))))
	} else if alEqual(op, "l.select") {
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		return alAnd(
			pairp(dsts),
			func() any {
				return alAnd(
					(alTail(dsts) == nil),
					func() any {
						return alAnd(
							pairp(args),
							func() any {
								return alAnd(
									pairp(alTail(args)),
									func() any {
										return alAnd(
											pairp(alTail(alTail(args))),
											func() any {
												return func() any {
													dty := xaAirVParamType(alHead(dsts))
													return alAnd(
														alEqual(alStr(dty), "val"),
														func() any {
															return alAnd(
																xaAirOptLSbposOpIsFixP(nth(1, args), dty, fixV),
																func() any {
																	return xaAirOptLSbposOpIsFixP(nth(2, args), dty, fixV)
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
	} else if alEqual(op, "call.rt") {
		args := xaAirInstArgs(ins)
		a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
		return alAnd(
			(!(a0 == nil)),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(a0), alSym("imm-sym")),
					func() any {
						return xaAirOptLSbposRtFixRetP(alStr(xaAirVOpArg1(a0)))
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Seeds the entry fix-v set from function parameters (block 0's params) that carry the "fix" refinement fact,
// so closed-world guard-elided `i64`/fixnum params participate in the `(l.gt (l.val.bits p) 0)` fold.
func xaAirOptLSbposInitFixVParams(params any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		p := alHead(params)
		return xaAirOptLSbposInitFixVParams(
			alTail(params),
			func() any { if alTruthy(xaAirVHasFactP(xaAirVParamFacts(p), "fix")) { return alPut(acc, xaAirVParamName(p), true) }; return acc }(),
		)
	}
}

// Unified in-place `!map` prescan over reachable blocks in RPO order, tracking `has-cand` and `has-sb` (`l.tc.load sandbox`).
// local
// !unique: zeroM: !map, vbM: !map, a7M: !map, fixM: !map, nfixM: !map, gt0M: !map
func xaAirOptLSbposPrescanU(rpo any, blocks []any, insts any, i int64, ni int64, hasCand any, hasSb any, zeroM map[any]any, vbM map[any]any, a7M map[any]any, fixM map[any]any, nfixM map[any]any, gt0M map[any]any) any {
	if (i < ni) {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		c0 := func() any { if (alLen(op) > 2) { return alAt(op, 0) }; return 0 }()
		c2 := func() any { if (alLen(op) > 2) { return alAt(op, 2) }; return 0 }()
		if (!(((c0 == 104) && (c2 == 99)) ||
			((c0 == 108) &&
				((c2 == 118) ||
					(c2 == 97) ||
					(c2 == 101) ||
					(c2 == 110) ||
					(c2 == 103) ||
					(c2 == 108) ||
					(c2 == 116))))) {
			return xaAirOptLSbposPrescanU(
				rpo,
				blocks,
				insts,
				alWrap((i + 1)),
				ni,
				hasCand,
				hasSb,
				zeroM,
				vbM,
				a7M,
				fixM,
				nfixM,
				gt0M,
			)
		} else {
			dsts := xaAirInstDsts(ins)
			d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
			args := xaAirInstArgs(ins)
			zHit := ((!(d0 == nil)) &&
				(c0 == 104) &&
				alEqual(op, "h.const") &&
				pairp(args) &&
				(alTail(args) == nil) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(alHead(args)), 0))
			vbHit := ((!(d0 == nil)) &&
				(c2 == 118) &&
				alEqual(op, "l.val.bits") &&
				pairp(args) &&
				(alTail(args) == nil) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")))
			var vb1 map[any]any = func() any { if alTruthy(vbHit) { return alPut(vbM, d0, xaAirVOpArg1(alHead(args))) }; return vbM }() // !unique
			a7v := func() any { if ((!(d0 == nil)) && (c2 == 97) && alEqual(op, "l.and")) { return xaAirOptLSbposVarImm(args, 7) }; return nil }()
			var a71 map[any]any = func() any { if ((!(a7v == nil)) && alHas(vb1, a7v)) { return alPut(a7M, d0, alGet(vb1, a7v)) }; return a7M }() // !unique
			eq0v := func() any { if ((!(d0 == nil)) && (c2 == 101) && alEqual(op, "l.eq")) { return xaAirOptLSbposVarImm(args, 0) }; return nil }()
			fixVal := func() any { if (!(eq0v == nil)) { return alGet(a71, eq0v) }; return nil }()
			fixHit := (!(fixVal == nil))
			ne0v := func() any { if ((!(d0 == nil)) && (c2 == 110) && alEqual(op, "l.ne")) { return xaAirOptLSbposVarImm(args, 0) }; return nil }()
			nfixVal := func() any { if (!(ne0v == nil)) { return alGet(a71, ne0v) }; return nil }()
			nfixHit := (!(nfixVal == nil))
			gtv := func() any { if (((c2 == 103) || (c2 == 108)) && (!(d0 == nil))) { return xaAirOptLSbposGt0Var(op, args) }; return nil }()
			sbHit := alAnd((c2 == 116), func() any { return xaAirOptLSbposTcSbP(op, args, xaAirInstAttrs(ins)) })
			return xaAirOptLSbposPrescanU(
				rpo,
				blocks,
				insts,
				alWrap((i + 1)),
				ni,
				alOr(
					hasCand,
					func() any {
						return alOr(
							sbHit,
							func() any {
								return alOr((!(gtv == nil)), func() any { return alOr(fixHit, func() any { return nfixHit }) })
							},
						)
					},
				),
				alOr(hasSb, func() any { return sbHit }),
				func() any { if alTruthy(zHit) { return alPut(zeroM, d0, true) }; return zeroM }(),
				vb1,
				a71,
				func() any { if alTruthy(fixHit) { return alPut(fixM, d0, fixVal) }; return fixM }(),
				func() any { if alTruthy(nfixHit) { return alPut(nfixM, d0, nfixVal) }; return nfixM }(),
				func() any { if (!(gtv == nil)) { return alPut(gt0M, d0, gtv) }; return gt0M }(),
			)
		}
	} else if (rpo == nil) {
		return []any{hasCand, zeroM, vbM, fixM, nfixM, gt0M, hasSb}
	} else {
		nis := xaAirBlkInsts(alVecRef(blocks, alHead(rpo)))
		return xaAirOptLSbposPrescanU(
			alTail(rpo),
			blocks,
			nis,
			0,
			alLen(nis),
			hasCand,
			hasSb,
			zeroM,
			vbM,
			a7M,
			fixM,
			nfixM,
			gt0M,
		)
	}
}

// Prescans all reachable blocks in RPO order using in-place `!map`s so every SSA def is seen before its uses.
func xaAirOptLSbposPrescanRpo(rpo any, blocks any, hasCand any, zeroM any, vbM any, a7M any, fixM any, nfixM any, gt0M any) any {
	return xaAirOptLSbposPrescanU(
		rpo,
		blocks,
		nil,
		0,
		0,
		hasCand,
		nil,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
}

// Intersects keys of `ks` against `other`, accumulating matching entries into `acc`.
// Unordered `map-fold` intersection of two boolean fact maps (order-independent, zero `map-keys` sort).
// local
func xaAirOptLSbposMapInterFold(m1 any, other any) any {
	return alMapFold(func(acc any, k any, _v any) any {
		if alHas(other, k) {
			return alPut(acc, k, true)
		} else {
			return acc
		}
	}, map[any]any{}, m1)
}

// Computes the key intersection of two boolean fact maps (every value is `t`): an operand contained in the other is
// the result as is; otherwise the smaller map's keys are folded.
func xaAirOptLSbposMapInter(m1 any, m2 any) any {
	n1 := alLen(m1)
	n2 := alLen(m2)
	if alEq(m1, m2) {
		return m1
	} else if ((n1 == 0) || (n2 == 0)) {
		return map[any]any{}
	} else if (n1 <= n2) {
		if alTruthy(xaAirVSetKeysSubP(m1, m2)) {
			return m1
		} else {
			return xaAirOptLSbposMapInterFold(m1, m2)
		}
	} else if alTruthy(xaAirVSetKeysSubP(m2, m1)) {
		return m2
	} else {
		return xaAirOptLSbposMapInterFold(m2, m1)
	}
}

// True when two boolean fact maps contain the exact same key set.
func xaAirOptLSbposMapEqP(m1 any, m2 any) any {
	return alAnd((alLen(m1) == alLen(m2)), func() any { return xaAirVSetKeysSubP(m1, m2) })
}

// Lattice meet of two dataflow states (`'top` is the identity element).
func xaAirOptLSbposMeet(s1 any, s2 any) any {
	if (alEq(s1, alSym("top")) || alEq(s1, s2)) {
		return s2
	} else if alEq(s2, alSym("top")) {
		return s1
	} else {
		return []any{
			alAnd(nth(0, s1), func() any { return nth(0, s2) }),
			xaAirOptLSbposMapInter(nth(1, s1), nth(1, s2)),
			xaAirOptLSbposMapInter(nth(2, s1), nth(2, s2)),
			xaAirOptLSbposMapInter(nth(3, s1), nth(3, s2)),
			xaAirOptLSbposMapInter(nth(4, s1), nth(4, s2)),
		}
	}
}

// Exact structural equality on two concrete dataflow states (for fixpoint convergence).
func xaAirOptLSbposStateEqP(s1 any, s2 any) any {
	if alEq(s1, s2) {
		return true
	} else if (alEq(s1, alSym("top")) || alEq(s2, alSym("top"))) {
		return nil
	} else {
		return alAnd(
			alEq(nth(0, s1), nth(0, s2)),
			func() any {
				return alAnd(
					xaAirOptLSbposMapEqP(nth(1, s1), nth(1, s2)),
					func() any {
						return alAnd(
							xaAirOptLSbposMapEqP(nth(2, s1), nth(2, s2)),
							func() any {
								return alAnd(
									xaAirOptLSbposMapEqP(nth(3, s1), nth(3, s2)),
									func() any {
										return xaAirOptLSbposMapEqP(nth(4, s1), nth(4, s2))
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

// Transfers `(sb-not2 pos-m pos-v nz-v fix-v)` plus intra-block `sb-loads`/`sb-eq2s` across one block's instructions.
func xaAirOptLSbposXferInsts(insts any, i any, n any, sb any, posM any, posV any, nzV any, fixV any, sbLoads any, sbEq2s any, zeroM any) any {
	if (i >= n) {
		return alCons([]any{sb, posM, posV, nzV, fixV}, sbEq2s)
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		fixV_2 := func() any { if ((!(d0 == nil)) && alTruthy(xaAirOptLSbposDefAddsFixP(op, ins, fixV))) { return alPut(fixV, d0, true) }; return fixV }()
		if ((!(d0 == nil)) &&
			alEqual(op, "call.rt") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			rtn := alStr(xaAirVOpArg1(alHead(args)))
			nz1 := xaAirOptLSbposRtNzArgs(rtn, args, zeroM, nzV)
			if alTruthy(xaAirOptLSbposRtGatedP(rtn)) {
				return xaAirOptLSbposXferInsts(
					insts,
					alWrap((i + 1)),
					n,
					true,
					posM,
					posV,
					nz1,
					fixV_2,
					sbLoads,
					sbEq2s,
					zeroM,
				)
			} else if alTruthy(xaAirOptLSbposRtPureP(rtn)) {
				return xaAirOptLSbposXferInsts(
					insts,
					alWrap((i + 1)),
					n,
					sb,
					posM,
					posV,
					nz1,
					fixV_2,
					sbLoads,
					sbEq2s,
					zeroM,
				)
			} else {
				return xaAirOptLSbposXferInsts(
					insts,
					alWrap((i + 1)),
					n,
					nil,
					posM,
					posV,
					nz1,
					fixV_2,
					map[any]any{},
					map[any]any{},
					zeroM,
				)
			}
		} else if ((!(d0 == nil)) && alTruthy(xaAirOptLSbposTcSbP(op, args, attrs))) {
			return xaAirOptLSbposXferInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				alPut(sbLoads, d0, true),
				sbEq2s,
				zeroM,
			)
		} else if ((!(d0 == nil)) && alEqual(op, "l.eq")) {
			sbm := xaAirOptLSbposVarImm(args, 2)
			eq1 := func() any { if ((!(sbm == nil)) && alHas(sbLoads, sbm)) { return alPut(sbEq2s, d0, true) }; return sbEq2s }()
			return xaAirOptLSbposXferInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				sbLoads,
				eq1,
				zeroM,
			)
		} else if alTruthy(xaAirOptLSbposSafeOpP(op)) {
			return xaAirOptLSbposXferInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				sbLoads,
				sbEq2s,
				zeroM,
			)
		} else {
			return xaAirOptLSbposXferInsts(
				insts,
				alWrap((i + 1)),
				n,
				nil,
				posM,
				posV,
				nzV,
				fixV_2,
				map[any]any{},
				map[any]any{},
				zeroM,
			)
		}
	}
}

// Removes all block-parameter names in `params` from `fix-v` (conservative fallback for unmatched/mismatched edges).
func xaAirOptLSbposDelParams(params any, fixV any) any {
	if (params == nil) {
		return fixV
	} else {
		pn := xaAirVParamName(alHead(params))
		return xaAirOptLSbposDelParams(
			alTail(params),
			func() any { if alHas(fixV, pn) { return alDel(fixV, pn) }; return fixV }(),
		)
	}
}

// Simultaneously binds `params` from incoming `eargs` against snapshot `old-fix`, setting proven-fix params and
// clearing non-fix params so backedges cannot retain stale loop-header facts from prior fixpoint iterations.
func xaAirOptLSbposBindParamsLoop(params any, eargs any, oldFix any, curFix any) any {
	if (params == nil) {
		return curFix
	} else {
		p := alHead(params)
		pn := xaAirVParamName(p)
		pt := xaAirVParamType(p)
		ok := alOr(
			xaAirVHasFactP(xaAirVParamFacts(p), "fix"),
			func() any {
				return xaAirOptLSbposOpIsFixP(alHead(eargs), pt, oldFix)
			},
		)
		nf := func() any {
			if alTruthy(ok) {
				return alPut(curFix, pn, true)
			} else if alHas(curFix, pn) {
				return alDel(curFix, pn)
			} else {
				return curFix
			}
		}()
		return xaAirOptLSbposBindParamsLoop(alTail(params), alTail(eargs), oldFix, nf)
	}
}

// Applies incoming edge argument list `eargs` to target block parameters `bparams` on state `st`.
func xaAirOptLSbposWithEdgeParams(st any, bparams any, eargs any) any {
	if (bparams == nil) {
		return st
	} else {
		oldFx := nth(4, st)
		newFx := func() any { if (xaListLen(bparams) == xaListLen(eargs)) { return xaAirOptLSbposBindParamsLoop(bparams, eargs, oldFx, oldFx) }; return xaAirOptLSbposDelParams(bparams, oldFx) }()
		return []any{nth(0, st), nth(1, st), nth(2, st), nth(3, st), newFx}
	}
}

// Conservatively clears all `bparams` from `st`'s `fix-v` when no matching edge-argument list is available.
func xaAirOptLSbposClearEdgeParams(st any, bparams any) any {
	if (bparams == nil) {
		return st
	} else {
		return []any{
			nth(0, st),
			nth(1, st),
			nth(2, st),
			nth(3, st),
			xaAirOptLSbposDelParams(bparams, nth(4, st)),
		}
	}
}

// Refines a `br` predecessor's exit state for its true (`is-true-p=t`) or false arm when `bt != bf`.
func xaAirOptLSbposBrArmState(outPair any, cOp any, isTrueP any, bt any, bf any, info any) any {
	st := alHead(outPair)
	sbEq2s := alTail(outPair)
	if ((!(alEq(xaAirVOpTag(cOp), alSym("var")))) || (bt == nil) || (bf == nil) || (bt == bf)) {
		return st
	} else {
		cn := xaAirVOpArg1(cOp)
		sb := nth(0, st)
		posM := nth(1, st)
		posV := nth(2, st)
		nzV := nth(3, st)
		fixV := nth(4, st)
		vbM := nth(2, info)
		fixM := nth(3, info)
		gt0M := nth(5, info)
		if (!alTruthy(isTrueP)) {
			if alHas(sbEq2s, cn) {
				return []any{true, posM, posV, nzV, fixV}
			} else {
				return st
			}
		} else {
			gv := alGet(gt0M, cn)
			gp := func() any { if (gv == nil) { return nil }; return alGet(vbM, gv) }()
			pos1 := func() any { if (gv == nil) { return posM }; return alPut(posM, gv, true) }()
			pv1 := func() any { if (gp == nil) { return posV }; return alPut(posV, gp, true) }()
			nz1 := func() any { if (gp == nil) { return nzV }; return alPut(nzV, gp, true) }()
			fp := alGet(fixM, cn)
			fx1 := func() any { if (fp == nil) { return fixV }; return alPut(fixV, fp, true) }()
			return []any{sb, pos1, pv1, nz1, fx1}
		}
	}
}

// Meets all `switch` outgoing arms targeting `dst-b` (with their edge argument lists) into `acc`, returning `(cons acc hit-p)`.
func xaAirOptLSbposMeetSwEdges(sargs any, st any, blkidx any, dstB any, bparams any, acc any, hitP any) any {
	if (sargs == nil) {
		return alCons(acc, hitP)
	} else {
		a := alHead(sargs)
		tag := xaAirVOpTag(a)
		bref := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if alEq(tag, alSym("sw-arm")) {
				return xaAirVOpArg2(a)
			} else {
				return nil
			}
		}()
		if ((!(bref == nil)) &&
			alEq(xaAirVOpTag(bref), alSym("blk-ref")) &&
			alEqual(alGet(blkidx, xaAirVOpArg1(bref)), dstB)) {
			return xaAirOptLSbposMeetSwEdges(
				alTail(sargs),
				st,
				blkidx,
				dstB,
				bparams,
				xaAirOptLSbposMeet(acc, xaAirOptLSbposWithEdgeParams(st, bparams, xaAirVOpArg2(bref))),
				true,
			)
		} else {
			return xaAirOptLSbposMeetSwEdges(alTail(sargs), st, blkidx, dstB, bparams, acc, hitP)
		}
	}
}

// Meets every outgoing CFG edge from one predecessor `term` targeting `dst-b`, refining branch guards before
// binding `bparams` from each edge's argument list (handling multi-edge `br`/`switch` joins soundly).
func xaAirOptLSbposMeetPredEdges(outPair any, term any, blkidx any, info any, dstB any, bparams any, acc any) any {
	st := alHead(outPair)
	top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (alEqual(top, "jump") &&
		pairp(targs) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
		alEqual(alGet(blkidx, xaAirVOpArg1(alHead(targs))), dstB)) {
		return xaAirOptLSbposMeet(acc, xaAirOptLSbposWithEdgeParams(st, bparams, xaAirVOpArg2(alHead(targs))))
	} else if (alEqual(top, "br") && pairp(targs) && pairp(alTail(targs)) && pairp(alTail(alTail(targs)))) {
		cOp := nth(0, targs)
		btOp := nth(1, targs)
		bfOp := nth(2, targs)
		bt := func() any { if alEq(xaAirVOpTag(btOp), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(btOp)) }; return nil }()
		bf := func() any { if alEq(xaAirVOpTag(bfOp), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(bfOp)) }; return nil }()
		hitT := alEqual(bt, dstB)
		hitF := alEqual(bf, dstB)
		acc1 := func() any {
			if alTruthy(hitT) {
				return xaAirOptLSbposMeet(
					acc,
					xaAirOptLSbposWithEdgeParams(
						xaAirOptLSbposBrArmState(outPair, cOp, true, bt, bf, info),
						bparams,
						xaAirVOpArg2(btOp),
					),
				)
			} else {
				return acc
			}
		}()
		acc2 := func() any {
			if alTruthy(hitF) {
				return xaAirOptLSbposMeet(
					acc1,
					xaAirOptLSbposWithEdgeParams(
						xaAirOptLSbposBrArmState(outPair, cOp, nil, bt, bf, info),
						bparams,
						xaAirVOpArg2(bfOp),
					),
				)
			} else {
				return acc1
			}
		}()
		if (alTruthy(hitT) || alTruthy(hitF)) {
			return acc2
		} else {
			return xaAirOptLSbposMeet(acc, xaAirOptLSbposClearEdgeParams(st, bparams))
		}
	} else if (alEqual(top, "switch") && pairp(targs)) {
		r := xaAirOptLSbposMeetSwEdges(alTail(targs), st, blkidx, dstB, bparams, acc, nil)
		if alTruthy(alTail(r)) {
			return alHead(r)
		} else {
			return xaAirOptLSbposMeet(acc, xaAirOptLSbposClearEdgeParams(st, bparams))
		}
	} else {
		return xaAirOptLSbposMeet(acc, xaAirOptLSbposClearEdgeParams(st, bparams))
	}
}

// Meets incoming edge states from predecessor list `ps` into accumulator `acc` (`'top` until a visited pred is seen).
func xaAirOptLSbposMeetPreds(ps any, dstB any, bparams any, blocks any, outM any, blkidx any, info any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		p := alHead(ps)
		op := alGet(outM, p)
		if (op == nil) {
			return xaAirOptLSbposMeetPreds(alTail(ps), dstB, bparams, blocks, outM, blkidx, info, acc)
		} else {
			return xaAirOptLSbposMeetPreds(
				alTail(ps),
				dstB,
				bparams,
				blocks,
				outM,
				blkidx,
				info,
				xaAirOptLSbposMeetPredEdges(
					op,
					xaAirBlkTerm(alVecRef(blocks, p)),
					blkidx,
					info,
					dstB,
					bparams,
					acc,
				),
			)
		}
	}
}

// Entry/handler/unreachable fallback: carries the per-fn `init-fix-v` seeded from (facts fix) params so
// immutable parameter facts hold on every reachable block including handlers.
func xaAirOptLSbposBotInit(initFixV any) any {
	return []any{nil, map[any]any{}, map[any]any{}, map[any]any{}, initFixV}
}

// Fast transfer over one block when `has-sb == nil` and `gt0-m` is empty: only tracks `fix-v` additions (zero map allocs).
// local
func xaAirOptLSbposXferFixOnly(insts any, i int64, n int64, fixV any) any {
	if (i >= n) {
		return fixV
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (d0 == nil) {
			return xaAirOptLSbposXferFixOnly(insts, alWrap((i + 1)), n, fixV)
		} else {
			op0 := xaAirInstOp(ins)
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			return xaAirOptLSbposXferFixOnly(
				insts,
				alWrap((i + 1)),
				n,
				func() any { if alTruthy(xaAirOptLSbposDefAddsFixP(op, ins, fixV)) { return alPut(fixV, d0, true) }; return fixV }(),
			)
		}
	}
}

// Fused `!map` (`in-m`) bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps).
// local
// !unique: inM: !map
func xaAirOptLSbposFixU(iter any, maxIter any, fullRpo any, rpo any, blocks any, preds any, blkidx any, info any, initBot any, inM map[any]any, outM any, chg any) any {
	if (rpo == nil) {
		if (!alTruthy(chg)) {
			return alCons(inM, outM)
		} else if (alWrap((iter + 1)) >= maxIter) {
			return nil
		} else {
			return xaAirOptLSbposFixU(
				alWrap((iter + 1)),
				maxIter,
				fullRpo,
				fullRpo,
				blocks,
				preds,
				blkidx,
				info,
				initBot,
				inM,
				outM,
				nil,
			)
		}
	} else {
		b := alHead(rpo)
		ps := alGet(preds, b)
		bparams := func() any { if (b == 0) { return nil }; return xaAirBlkParams(alVecRef(blocks, b)) }()
		stIn0 := func() any {
			if ((b == 0) || alEq(ps, alSym("handler")) || (ps == nil)) {
				return initBot
			} else {
				m := xaAirOptLSbposMeetPreds(ps, b, bparams, blocks, outM, blkidx, info, alSym("top"))
				if alEq(m, alSym("top")) {
					return initBot
				} else {
					return m
				}
			}
		}()
		stIn := func() any {
			if (bparams == nil) {
				return stIn0
			} else {
				return []any{
					nth(0, stIn0),
					nth(1, stIn0),
					nth(2, stIn0),
					nth(3, stIn0),
					xaAirOptLSbposInitFixVParams(bparams, nth(4, stIn0)),
				}
			}
		}()
		prevIn := alGet(inM, b)
		bchg := ((prevIn == nil) || (!(alTruthy(xaAirOptLSbposStateEqP(prevIn, stIn)))))
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		fixOnly := ((!(alTruthy(nth(6, info)))) && (alLen(nth(5, info)) == 0))
		outPair := func() any {
			if (alTruthy(bchg) || (alGet(outM, b) == nil)) {
				if alTruthy(fixOnly) {
					fx1 := xaAirOptLSbposXferFixOnly(insts, 0, alLen(insts), nth(4, stIn))
					return alCons(func() any { if alEq(fx1, nth(4, stIn)) { return stIn }; return []any{nil, nth(1, stIn), nth(2, stIn), nth(3, stIn), fx1} }(), map[any]any{})
				} else {
					return xaAirOptLSbposXferInsts(
						insts,
						0,
						alLen(insts),
						nth(0, stIn),
						nth(1, stIn),
						nth(2, stIn),
						nth(3, stIn),
						nth(4, stIn),
						map[any]any{},
						map[any]any{},
						nth(1, info),
					)
				}
			} else {
				return alGet(outM, b)
			}
		}()
		return xaAirOptLSbposFixU(
			iter,
			maxIter,
			fullRpo,
			alTail(rpo),
			blocks,
			preds,
			blkidx,
			info,
			initBot,
			func() any { if alTruthy(bchg) { return alPut(inM, b, stIn) }; return inM }(),
			func() any { if alTruthy(bchg) { return alPut(outM, b, outPair) }; return outM }(),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps); returns `(cons in-m out-m)` or nil.
func xaAirOptLSbposFixpoint(iter any, maxIter any, rpo any, blocks any, preds any, blkidx any, info any, initBot any, inM any, outM any) any {
	if (iter >= maxIter) {
		return nil
	} else {
		return xaAirOptLSbposFixU(
			iter,
			maxIter,
			rpo,
			rpo,
			blocks,
			preds,
			blkidx,
			info,
			initBot,
			func() any { if (alLen(inM) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(inM), inM, map[any]any{}) }(),
			outM,
			nil,
		)
	}
}

// True when `(signed-i64 v) > 0` is guaranteed by `pos-m`, `pos-v`, or `nz-v` + `fix-v`.
func xaAirOptLSbposPosProvenP(v any, posM any, posV any, nzV any, fixV any, vbM any) any {
	if alHas(posM, v) {
		return true
	} else {
		p := alGet(vbM, v)
		if (p == nil) {
			return nil
		} else {
			return (alHas(posV, p) || (alHas(nzV, p) && alHas(fixV, p)))
		}
	}
}

// Rewrites one block's instructions using the converged entry state, folding proven `sandbox == 2` and `v > 0` tests.
func xaAirOptLSbposRwInsts(insts any, i any, n any, sb any, posM any, posV any, nzV any, fixV any, sbLoads any, info any, foldedB1 any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			foldedB1,
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		zeroM := nth(1, info)
		vbM := nth(2, info)
		fixV_2 := func() any { if ((!(d0 == nil)) && alTruthy(xaAirOptLSbposDefAddsFixP(op, ins, fixV))) { return alPut(fixV, d0, true) }; return fixV }()
		if ((!(d0 == nil)) &&
			alTruthy(sb) &&
			alEqual(op, "l.eq") &&
			alTruthy(func() any {
				sbm := xaAirOptLSbposVarImm(args, 2)
				return ((!(sbm == nil)) && alHas(sbLoads, sbm))
			}())) {
			acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
			nins := xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, nil)
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				sbLoads,
				info,
				alPut(foldedB1, d0, alSym("false")),
				alCons(nins, acc0),
				true,
			)
		} else if ((!(d0 == nil)) &&
			alTruthy(func() any {
				gv := xaAirOptLSbposGt0Var(op, args)
				return alAnd(
					(!(gv == nil)),
					func() any {
						return xaAirOptLSbposPosProvenP(gv, posM, posV, nzV, fixV_2, vbM)
					},
				)
			}())) {
			acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
			nins := xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, true)
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				sbLoads,
				info,
				alPut(foldedB1, d0, alSym("true")),
				alCons(nins, acc0),
				true,
			)
		} else if ((!(d0 == nil)) &&
			alTruthy(func() any {
				fixM := nth(3, info)
				fv := alGet(fixM, d0)
				return ((!(fv == nil)) && alHas(fixV_2, fv))
			}())) {
			acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
			nins := xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, true)
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				sbLoads,
				info,
				alPut(foldedB1, d0, alSym("true")),
				alCons(nins, acc0),
				true,
			)
		} else if ((!(d0 == nil)) &&
			alTruthy(func() any {
				nfixM := nth(4, info)
				nfv := alGet(nfixM, d0)
				return ((!(nfv == nil)) && alHas(fixV_2, nfv))
			}())) {
			acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
			nins := xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, nil)
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				sbLoads,
				info,
				alPut(foldedB1, d0, alSym("false")),
				alCons(nins, acc0),
				true,
			)
		} else if ((!(d0 == nil)) &&
			alEqual(op, "call.rt") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			rtn := alStr(xaAirVOpArg1(alHead(args)))
			nz1 := xaAirOptLSbposRtNzArgs(rtn, args, zeroM, nzV)
			sb1 := func() any {
				if alTruthy(xaAirOptLSbposRtGatedP(rtn)) {
					return true
				} else if alTruthy(xaAirOptLSbposRtPureP(rtn)) {
					return sb
				} else {
					return nil
				}
			}()
			sl1 := func() any { if alTruthy(xaAirOptLSbposRtPureP(rtn)) { return sbLoads }; return map[any]any{} }()
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb1,
				posM,
				posV,
				nz1,
				fixV_2,
				sl1,
				info,
				foldedB1,
				func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
				chg,
			)
		} else if ((!(d0 == nil)) && alTruthy(xaAirOptLSbposTcSbP(op, args, attrs))) {
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				alPut(sbLoads, d0, true),
				info,
				foldedB1,
				func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
				chg,
			)
		} else if alTruthy(xaAirOptLSbposSafeOpP(op)) {
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sb,
				posM,
				posV,
				nzV,
				fixV_2,
				sbLoads,
				info,
				foldedB1,
				func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
				chg,
			)
		} else {
			return xaAirOptLSbposRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				nil,
				posM,
				posV,
				nzV,
				fixV_2,
				map[any]any{},
				info,
				foldedB1,
				func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
				chg,
			)
		}
	}
}

// Rewrites all reachable blocks in RPO order using the converged dataflow states and folds `br` on folded b1s.
func xaAirOptLSbposRwRpo(rpo any, blocks any, inM any, info any, foldedB1 any, blksM any) any {
	if (rpo == nil) {
		return blksM
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		st := alGet(inM, b)
		insts := xaAirBlkInsts(blk)
		rr := xaAirOptLSbposRwInsts(
			insts,
			0,
			alLen(insts),
			nth(0, st),
			nth(1, st),
			nth(2, st),
			nth(3, st),
			nth(4, st),
			map[any]any{},
			info,
			foldedB1,
			nil,
			nil,
		)
		ninsts := nth(0, rr)
		fb1 := nth(1, rr)
		ichg := nth(2, rr)
		term := xaAirBlkTerm(blk)
		nterm := func() any { if (alLen(fb1) == 0) { return term }; return xaAirOptCfoldTerm(term, fb1) }()
		tchg := (!(alEq(nterm, term)))
		bm1 := func() any {
			if (alTruthy(ichg) || alTruthy(tchg)) {
				return alPut(blksM, b, xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					ninsts,
					nterm,
					xaAirBlkAttrs(blk),
				))
			} else {
				return blksM
			}
		}()
		return xaAirOptLSbposRwRpo(alTail(rpo), blocks, inM, info, fb1, bm1)
	}
}

// Copies `blocks[0..nb)` into a list with `extra` appended.
func xaAirOptLAppendBlks(blocks any, i any, nb any, extra any, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(xaAppendFast(reverse(acc), extra))
	} else {
		return xaAirOptLAppendBlks(blocks, alWrap((i + 1)), nb, extra, alCons(alVecRef(blocks, i), acc))
	}
}

// True when operand list `ops` references SSA name `v1` or `v2` (strictly tail-recursive worklist).
func xaAirOptLSbposOpsUse2P(ops any, v1 any, v2 any) any {
	if (ops == nil) {
		return nil
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("var")) &&
			alTruthy(func() any {
				nm := xaAirVOpArg1(o)
				return (alEqual(nm, v1) || alEqual(nm, v2))
			}())) {
			return true
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirOptLSbposOpsUse2P(xaAppendFast(xaAirVOpArg2(o), alTail(ops)), v1, v2)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirOptLSbposOpsUse2P(alCons(xaAirVOpArg2(o), alTail(ops)), v1, v2)
		} else {
			return xaAirOptLSbposOpsUse2P(alTail(ops), v1, v2)
		}
	}
}

// True when any instruction in `insts[i..n)` references SSA name `v1` or `v2`.
// local
func xaAirOptLSbposInstsUse2P(insts any, i any, n any, v1 any, v2 any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirOptLSbposOpsUse2P(xaAirInstArgs(alVecRef(insts, i)), v1, v2)) {
		return true
	} else {
		return xaAirOptLSbposInstsUse2P(insts, alWrap((i + 1)), n, v1, v2)
	}
}

// True when any name in `(name ...)` entry list `es` starts with `pfx` or equals `v1` or `v2` (allocation-free prefix
// test: this scan runs over every SSA definition once per sandbox-peeling candidate header).
// local
func xaAirOptLSbposEntriesHitP(es any, pfx any, pn any, v1 any, v2 any) any {
	if (es == nil) {
		return nil
	} else {
		nm := alHead(alHead(es))
		if (alEqual(nm, v1) ||
			alEqual(nm, v2) ||
			(stringp(nm) && (alLen(nm) >= pn) && alTruthy(stringEqAt(nm, 0, pfx)))) {
			return true
		} else {
			return xaAirOptLSbposEntriesHitP(alTail(es), pfx, pn, v1, v2)
		}
	}
}

// True when any instruction in `insts[i..n)` defines a name hitting `pfx`/`v1`/`v2`.
// local
func xaAirOptLSbposInstsDefHitP(insts any, i any, n any, pfx any, pn any, v1 any, v2 any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirOptLSbposEntriesHitP(xaAirInstDsts(alVecRef(insts, i)), pfx, pn, v1, v2)) {
		return true
	} else {
		return xaAirOptLSbposInstsDefHitP(insts, alWrap((i + 1)), n, pfx, pn, v1, v2)
	}
}

// True when any block in `blocks[i..nb)` defines an SSA param/dst colliding with `pfx`/`v1`/`v2`.
func xaAirOptLSbposSsaClashP(blocks any, i any, nb any, pfx any, pn any, v1 any, v2 any) any {
	if (i >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, i)
		insts := xaAirBlkInsts(blk)
		if (alTruthy(xaAirOptLSbposEntriesHitP(xaAirBlkParams(blk), pfx, pn, v1, v2)) ||
			alTruthy(xaAirOptLSbposInstsDefHitP(insts, 0, alLen(insts), pfx, pn, v1, v2))) {
			return true
		} else {
			return xaAirOptLSbposSsaClashP(blocks, alWrap((i + 1)), nb, pfx, pn, v1, v2)
		}
	}
}

// True when any block other than `skip-b` references `v1` or `v2`.
func xaAirOptLSbposUsedOtherP(blocks any, i any, nb any, skipB any, v1 any, v2 any) any {
	if (i >= nb) {
		return nil
	} else if (i == skipB) {
		return xaAirOptLSbposUsedOtherP(blocks, alWrap((i + 1)), nb, skipB, v1, v2)
	} else {
		blk := alVecRef(blocks, i)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		if (alTruthy(xaAirOptLSbposInstsUse2P(insts, 0, alLen(insts), v1, v2)) ||
			((!(term == nil)) && alTruthy(xaAirOptLSbposOpsUse2P(xaAirTermArgs(term), v1, v2)))) {
			return true
		} else {
			return xaAirOptLSbposUsedOtherP(blocks, alWrap((i + 1)), nb, skipB, v1, v2)
		}
	}
}

// Scans `insts[i..n)` skipping pure ops (`xa-air-opt-l-sbpos-safe-op-p`) for a leading sandbox-gated `call.rt`.
// local
func xaAirOptLSbposLeadGatedCallP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if ((alEqual(op, "call.rt") || alEqual(op, "tailcall.rt")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			return xaAirOptLSbposRtGatedP(alStr(xaAirVOpArg1(alHead(args))))
		} else if alTruthy(xaAirOptLSbposSafeOpP(op)) {
			return xaAirOptLSbposLeadGatedCallP(insts, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// True when block `lt-idx` unconditionally raises a Tier-1 sandbox capability trap when `sandbox == 2`.
func xaAirOptLSbposIsSbtrapBlkP(blocks any, ltIdx any) any {
	if (ltIdx == nil) {
		return nil
	} else {
		blk := alVecRef(blocks, ltIdx)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		term := xaAirBlkTerm(blk)
		if ((n == 0) &&
			(!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "trap") &&
			pairp(xaAirTermArgs(term)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(term))), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(term)))), "cap")) {
			return true
		} else if (n >= 1) {
			return xaAirOptLSbposLeadGatedCallP(insts, 0, n)
		} else {
			return nil
		}
	}
}

// Inspects all incoming edges from `ps` into `dst-b`: returns `(cons has-t has-nil)` if every edge is `jump`/`br`
// with computed exit state, else `nil`.
func xaAirOptLSbposPredSbMix(ps any, dstB any, blocks any, outM any, blkidx any, info any, hasT any, hasNil any) any {
	if (ps == nil) {
		if (alTruthy(hasT) && alTruthy(hasNil)) {
			return alCons(hasT, hasNil)
		} else {
			return nil
		}
	} else {
		p := alHead(ps)
		op := alGet(outM, p)
		term := xaAirBlkTerm(alVecRef(blocks, p))
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if (op == nil) {
			return nil
		} else if (alEqual(top, "jump") &&
			pairp(targs) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
			alEqual(alGet(blkidx, xaAirVOpArg1(alHead(targs))), dstB)) {
			sb := nth(0, alHead(op))
			return xaAirOptLSbposPredSbMix(
				alTail(ps),
				dstB,
				blocks,
				outM,
				blkidx,
				info,
				alOr(hasT, func() any { return sb }),
				alOr(hasNil, func() any { return (!alTruthy(sb)) }),
			)
		} else if (alEqual(top, "br") && pairp(targs) && pairp(alTail(targs)) && pairp(alTail(alTail(targs)))) {
			cOp := nth(0, targs)
			bt := func() any { if alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(nth(1, targs))) }; return nil }()
			bf := func() any { if alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(nth(2, targs))) }; return nil }()
			ht := alEqual(bt, dstB)
			hf := alEqual(bf, dstB)
			sbt := func() any { if alTruthy(ht) { return nth(0, xaAirOptLSbposBrArmState(op, cOp, true, bt, bf, info)) }; return nil }()
			sbf := func() any { if alTruthy(hf) { return nth(0, xaAirOptLSbposBrArmState(op, cOp, nil, bt, bf, info)) }; return nil }()
			if (!(alTruthy(ht) || alTruthy(hf))) {
				return nil
			} else {
				return xaAirOptLSbposPredSbMix(
					alTail(ps),
					dstB,
					blocks,
					outM,
					blkidx,
					info,
					alOr(
						hasT,
						func() any {
							return alOr(
								alAnd(ht, func() any { return sbt }),
								func() any {
									return alAnd(hf, func() any { return sbf })
								},
							)
						},
					),
					alOr(
						hasNil,
						func() any {
							return alOr(
								alAnd(ht, func() any { return (!alTruthy(sbt)) }),
								func() any {
									return alAnd(hf, func() any { return (!alTruthy(sbf)) })
								},
							)
						},
					),
				)
			}
		} else {
			return nil
		}
	}
}

// Builds fresh pre-check block params and forwarding var args mirroring `bparams`.
func xaAirOptLSbposMkPreParams(bparams any, pfx any, k any, pacc any, aacc any) any {
	if (bparams == nil) {
		return alCons(reverse(pacc), reverse(aacc))
	} else {
		p := alHead(bparams)
		qnm := alCat(pfx, alStr(k))
		pt := xaAirVParamType(p)
		pf := xaAirVParamFacts(p)
		qp := func() any { if (pf == nil) { return []any{qnm, pt} }; return []any{qnm, pt, pf} }()
		return xaAirOptLSbposMkPreParams(
			alTail(bparams),
			pfx,
			alWrap((k + 1)),
			alCons(qp, pacc),
			alCons([]any{alSym("var"), qnm}, aacc),
		)
	}
}

// Redirects `sb == nil` edges targeting `dst-b` inside predecessor `p` to `pre-name`.
func xaAirOptLSbposRedirPreds(ps any, dstB any, preName any, blocks any, outM any, blkidx any, info any, blksM any) any {
	if (ps == nil) {
		return blksM
	} else {
		p := alHead(ps)
		blk := func() any {
			m := alGet(blksM, p)
			if (m == nil) {
				return alVecRef(blocks, p)
			} else {
				return m
			}
		}()
		op := alGet(outM, p)
		term := xaAirBlkTerm(blk)
		top := alStr(xaAirTermOp(term))
		targs := xaAirTermArgs(term)
		nterm := func() any {
			if alEqual(top, "jump") {
				if (alTruthy(nth(0, alHead(op))) ||
					(!(pairp(targs) &&
						alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
						alEqual(alGet(blkidx, xaAirVOpArg1(alHead(targs))), dstB)))) {
					return term
				} else {
					return xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), preName, xaAirVOpArg2(alHead(targs))}},
						xaAirTermSrc(term),
						xaAirTermAttrs(term),
					)
				}
			} else if alEqual(top, "br") {
				cOp := nth(0, targs)
				btOp := nth(1, targs)
				bfOp := nth(2, targs)
				bt := alGet(blkidx, xaAirVOpArg1(btOp))
				bf := alGet(blkidx, xaAirVOpArg1(bfOp))
				rt := (alEqual(bt, dstB) &&
					(!(alTruthy(nth(0, xaAirOptLSbposBrArmState(op, cOp, true, bt, bf, info))))))
				rf := (alEqual(bf, dstB) &&
					(!(alTruthy(nth(0, xaAirOptLSbposBrArmState(op, cOp, nil, bt, bf, info))))))
				if (alTruthy(rt) || alTruthy(rf)) {
					return xaAirMkTerm(
						"br",
						[]any{
							cOp,
							func() any { if alTruthy(rt) { return []any{alSym("blk-ref"), preName, xaAirVOpArg2(btOp)} }; return btOp }(),
							func() any { if alTruthy(rf) { return []any{alSym("blk-ref"), preName, xaAirVOpArg2(bfOp)} }; return bfOp }(),
						},
						xaAirTermSrc(term),
						xaAirTermAttrs(term),
					)
				} else {
					return term
				}
			} else {
				return term
			}
		}()
		return xaAirOptLSbposRedirPreds(
			alTail(ps),
			dstB,
			preName,
			blocks,
			outM,
			blkidx,
			info,
			func() any {
				if alEq(nterm, term) {
					return blksM
				} else {
					return alPut(blksM, p, xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirBlkInsts(blk),
						nterm,
						xaAirBlkAttrs(blk),
					))
				}
			}(),
		)
	}
}

// Finds the first loop-header sandbox-check block with mixed `sb == nil` (entry) and `sb == t` (back-edge)
// predecessors and peels a pre-check block on entry edges so back-edges skip `tc.load sandbox` (W12C).
// local
func xaAirOptLSbposTrySplitLoop(rpo any, blocks any, preds any, inM any, outM any, blkidx any, info any, nb any) any {
	if (rpo == nil) {
		return nil
	} else {
		b := alHead(rpo)
		st := alGet(inM, b)
		ps := alGet(preds, b)
		if ((b == 0) ||
			(st == nil) ||
			alTruthy(nth(0, st)) ||
			alEq(ps, alSym("handler")) ||
			(!pairp(ps)) ||
			(!pairp(alTail(ps)))) {
			return xaAirOptLSbposTrySplitLoop(alTail(rpo), blocks, preds, inM, outM, blkidx, info, nb)
		} else {
			blk := alVecRef(blocks, b)
			bn := xaAirBlkName(blk)
			insts := xaAirBlkInsts(blk)
			term := xaAirBlkTerm(blk)
			preName := alCat("__sbpre_", alStr(nb))
			trpName := alCat("__sbtrp_", alStr(nb))
			ppfx := alCat("__sbp_", alStr(nb), "_")
			vSb2 := alCat("__sbv_", alStr(nb))
			vEq2 := alCat("__sbe_", alStr(nb))
			if ((!(alLen(insts) == 2)) ||
				(term == nil) ||
				(!(alEqual(alStr(xaAirTermOp(term)), "br"))) ||
				alHas(blkidx, preName) ||
				alHas(blkidx, trpName)) {
				return xaAirOptLSbposTrySplitLoop(alTail(rpo), blocks, preds, inM, outM, blkidx, info, nb)
			} else {
				i0 := alVecRef(insts, 0)
				i1 := alVecRef(insts, 1)
				d0s := xaAirInstDsts(i0)
				d1s := xaAirInstDsts(i1)
				vsb := func() any { if (pairp(d0s) && (alTail(d0s) == nil)) { return xaAirVDstName(alHead(d0s)) }; return nil }()
				veq := func() any { if (pairp(d1s) && (alTail(d1s) == nil)) { return xaAirVDstName(alHead(d1s)) }; return nil }()
				targs := xaAirTermArgs(term)
				cOp := nth(0, targs)
				btOp := nth(1, targs)
				bfOp := nth(2, targs)
				if ((!(vsb == nil)) &&
					(!(veq == nil)) &&
					alTruthy(xaAirOptLSbposTcSbP(alStr(xaAirInstOp(i0)), xaAirInstArgs(i0), xaAirInstAttrs(i0))) &&
					alEqual(alStr(xaAirInstOp(i1)), "l.eq") &&
					alEqual(xaAirOptLSbposVarImm(xaAirInstArgs(i1), 2), vsb) &&
					alEq(xaAirVOpTag(cOp), alSym("var")) &&
					alEqual(xaAirVOpArg1(cOp), veq) &&
					alEq(xaAirVOpTag(btOp), alSym("blk-ref")) &&
					alEq(xaAirVOpTag(bfOp), alSym("blk-ref")) &&
					(!(alEqual(xaAirVOpArg1(btOp), bn))) &&
					(!(alEqual(xaAirVOpArg1(bfOp), bn))) &&
					(!(alEqual(xaAirVOpArg1(btOp), xaAirVOpArg1(bfOp)))) &&
					alTruthy(xaAirOptLSbposIsSbtrapBlkP(blocks, alGet(blkidx, xaAirVOpArg1(btOp)))) &&
					(!(alTruthy(xaAirOptLSbposOpsUse2P(xaAirVOpArg2(btOp), vsb, veq)))) &&
					(!(alTruthy(xaAirOptLSbposOpsUse2P(xaAirVOpArg2(bfOp), vsb, veq)))) &&
					(!(alTruthy(xaAirOptLSbposUsedOtherP(blocks, 0, nb, b, vsb, veq)))) &&
					(!(xaAirOptLSbposPredSbMix(ps, b, blocks, outM, blkidx, info, nil, nil) == nil)) &&
					(!(alTruthy(xaAirOptLSbposSsaClashP(blocks, 0, nb, ppfx, alLen(ppfx), vSb2, vEq2))))) {
					pp := xaAirOptLSbposMkPreParams(xaAirBlkParams(blk), ppfx, 0, nil, nil)
					pi0 := xaAirMkInst(
						[]any{[]any{vSb2, "i64"}},
						"l.tc.load",
						[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
						nil,
						nil,
						nil,
					)
					pi1 := xaAirMkInst(
						[]any{[]any{vEq2, "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), vSb2}, []any{alSym("imm-i"), 2}},
						nil,
						nil,
						nil,
					)
					pterm := xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), vEq2},
							[]any{alSym("blk-ref"), trpName, nil},
							[]any{alSym("blk-ref"), bn, alTail(pp)},
						},
						nil,
						nil,
					)
					bPre := xaAirMkBlk(nb, preName, alHead(pp), xaAirListToVec([]any{pi0, pi1}), pterm, nil)
					bTrp := xaAirMkBlk(
						alWrap((nb + 1)),
						trpName,
						nil,
						xaAirListToVec(nil),
						xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "cap"}}, nil, nil),
						[]any{"cold"},
					)
					bNew := xaAirMkBlk(
						xaAirBlkId(blk),
						bn,
						xaAirBlkParams(blk),
						xaAirListToVec(nil),
						xaAirMkTerm("jump", []any{bfOp}, xaAirTermSrc(term), xaAirTermAttrs(term)),
						xaAirBlkAttrs(blk),
					)
					bm0 := xaAirOptLSbposRedirPreds(
						ps,
						b,
						preName,
						blocks,
						outM,
						blkidx,
						info,
						alPut(map[any]any{}, b, bNew),
					)
					merged := xaAirOptHMergeBlks(blocks, 0, nb, bm0, nil)
					return xaAirOptLAppendBlks(merged, 0, nb, []any{bPre, bTrp}, nil)
				} else {
					return xaAirOptLSbposTrySplitLoop(alTail(rpo), blocks, preds, inM, outM, blkidx, info, nb)
				}
			}
		}
	}
}

// Forward dataflow pass folding dominated `sandbox == 2` and `wp > 0` guards to compile-time b1 constants,
// plus W12C loop-header sandbox pre-check peeling when entry has `sb=nil` and back-edges prove `sb=t`.
func xaAirOptLSbPosCore(blocks any, blkidx any, rrOpt any, hasHnd any, hasHcase any) any {
	nb := alLen(blocks)
	if ((nb <= 1) || alTruthy(hasHcase)) {
		return alCons(blocks, nil)
	} else {
		rr := func() any { if (rrOpt == nil) { return xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd) }; return rrOpt }()
		rpo := alHead(rr)
		info := xaAirOptLSbposPrescanRpo(
			rpo,
			blocks,
			nil,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		if (!(alTruthy(nth(0, info)))) {
			return alCons(blocks, nil)
		} else {
			preds := xaAirOptGvnPredsOpt(
				rpo,
				blocks,
				blkidx,
				map[any]any{},
				alOr(hasHnd, func() any { return hasHcase }),
			)
			if (preds == nil) {
				return alCons(blocks, nil)
			} else {
				initFixV := xaAirOptLSbposInitFixVParams(xaAirBlkParams(alVecRef(blocks, 0)), map[any]any{})
				initBot := xaAirOptLSbposBotInit(initFixV)
				fxp := xaAirOptLSbposFixpoint(
					0,
					12,
					rpo,
					blocks,
					preds,
					blkidx,
					info,
					initBot,
					map[any]any{},
					map[any]any{},
				)
				if (fxp == nil) {
					return alCons(blocks, nil)
				} else {
					inM := alHead(fxp)
					outM := alTail(fxp)
					blksM := xaAirOptLSbposRwRpo(rpo, blocks, inM, info, map[any]any{}, map[any]any{})
					if (alLen(blksM) > 0) {
						return alCons(xaAirOptHMergeBlks(blocks, 0, nb, blksM, nil), true)
					} else if (!(alTruthy(nth(6, info)))) {
						return alCons(blocks, nil)
					} else {
						cands := xaAirOptLSbposSplitCands(rpo, blocks, preds, inM, outM, blkidx, info, nil)
						s1 := func() any { if (cands == nil) { return nil }; return xaAirOptLSbposTrySplitLoop(cands, blocks, preds, inM, outM, blkidx, info, nb) }()
						sblks := func() any { if (alTruthy(s1) || (cands == nil)) { return s1 }; return xaAirOptLSbposTrySplitHdr(cands, blocks, preds, inM, outM, blkidx, info, nb) }()
						if (sblks == nil) {
							return alCons(blocks, nil)
						} else {
							return alCons(sblks, true)
						}
					}
				}
			}
		}
	}
}

// Push every incoming `'var` argument at slot `j` across `edges` onto `(wl . m)` when not yet visited.
// local
func xaAirOptLScPushEdges(edges any, j any, wl any, m any) any {
	if (edges == nil) {
		return alCons(wl, m)
	} else {
		ea := alHead(edges)
		arg := func() any { if (j < xaListLen(ea)) { return nth(j, ea) }; return nil }()
		if ((!(arg == nil)) && alEq(xaAirVOpTag(arg), alSym("var"))) {
			an := xaAirVOpArg1(arg)
			if alHas(m, an) {
				return xaAirOptLScPushEdges(alTail(edges), j, wl, m)
			} else {
				return xaAirOptLScPushEdges(alTail(edges), j, alCons(an, wl), alPut(m, an, true))
			}
		} else {
			return xaAirOptLScPushEdges(alTail(edges), j, wl, m)
		}
	}
}

// Full O(V+E) backward worklist closure from mutating base vars across both `h.refine` origins and CFG block-param
// edges (`in-edges-m`), guaranteeing no single or composed substitution can feed an immutable value to `l.store.wb`,
// `l.memcpy`, or `l.memset`.
// local
func xaAirOptLScMutWl(wl any, m any, valtbl any, origBlocks any, inEdgesM any) any {
	if (wl == nil) {
		return m
	} else {
		vn := alHead(wl)
		rest := alTail(wl)
		ri := xaAirVRefineInfo(vn, valtbl, origBlocks)
		p1 := func() any { if ((!(ri == nil)) && (!(alHead(ri) == nil)) && (!(alHas(m, alHead(ri))))) { return alCons(alCons(alHead(ri), rest), alPut(m, alHead(ri), true)) }; return alCons(rest, m) }()
		ve := alGet(valtbl, vn)
		if ((!(ve == nil)) && alEqual(alStr(nth(5, ve)), "param")) {
			b := nth(3, ve)
			edges := alGet(inEdgesM, b)
			j := func() any { if (edges == nil) { return -1 }; return xaAirH2lBparamPos(xaAirBlkParams(alVecRef(origBlocks, b)), vn, 0) }()
			p2 := func() any { if (j >= 0) { return xaAirOptLScPushEdges(edges, j, alHead(p1), alTail(p1)) }; return p1 }()
			return xaAirOptLScMutWl(alHead(p2), alTail(p2), valtbl, origBlocks, inEdgesM)
		} else {
			return xaAirOptLScMutWl(alHead(p1), alTail(p1), valtbl, origBlocks, inEdgesM)
		}
	}
}

// Collect direct `'var` base operands of `l.store.wb`/`l.memcpy`/`l.memset` in instructions `[i, ni)` onto `(wl . m)`.
// local
func xaAirOptLScSeedInsts(insts any, i any, ni any, wl any, m any) any {
	if (i >= ni) {
		return alCons(wl, m)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		base := func() any {
			if alEqual(op, "l.store.wb") {
				return nth(1, xaAirVMemOperands(args))
			} else if (alEqual(op, "l.memcpy") || alEqual(op, "l.memset")) {
				if pairp(args) {
					return alHead(args)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if ((!(base == nil)) && alEq(xaAirVOpTag(base), alSym("var"))) {
			bn := xaAirVOpArg1(base)
			if alHas(m, bn) {
				return xaAirOptLScSeedInsts(insts, alWrap((i + 1)), ni, wl, m)
			} else {
				return xaAirOptLScSeedInsts(insts, alWrap((i + 1)), ni, alCons(bn, wl), alPut(m, bn, true))
			}
		} else {
			return xaAirOptLScSeedInsts(insts, alWrap((i + 1)), ni, wl, m)
		}
	}
}

// Scan all blocks `[b, nb)` once to collect initial mutating base seeds.
// local
func xaAirOptLScSeedBlks(blocks any, b any, nb any, wl any, m any) any {
	if (b >= nb) {
		return alCons(wl, m)
	} else {
		is := xaAirBlkInsts(alVecRef(blocks, b))
		p := xaAirOptLScSeedInsts(is, 0, alLen(is), wl, m)
		return xaAirOptLScSeedBlks(blocks, alWrap((b + 1)), nb, alHead(p), alTail(p))
	}
}

// Compute once per function the backward closure of all SSA vars that can reach `l.store.wb`/`l.memcpy`/`l.memset`.
func xaAirOptLScBuildMutSet(origBlocks any, inEdgesM any, valtbl any) any {
	seeds := xaAirOptLScSeedBlks(origBlocks, 0, alLen(origBlocks), nil, map[any]any{})
	if (alHead(seeds) == nil) {
		return alTail(seeds)
	} else {
		return xaAirOptLScMutWl(alHead(seeds), alTail(seeds), valtbl, origBlocks, inEdgesM)
	}
}

// True when substituting `pname` with `root-nm` preserves AIR verifier immutability rules: always true for non-immutable
// values, and also true for immediate scalar constants (`fix`, `nil` tag 7, or `symbol` such as `t`) provided `pname`
// is not in `mut-m`.
func xaAirOptLScImmOkP(pname any, rootNm any, ve any, valtbl any, origBlocks any, mutM any) any {
	if (!(alTruthy(xaAirVValImmutableP(rootNm, valtbl, origBlocks)))) {
		return true
	} else {
		return alAnd(
			(!(alHas(mutM, pname))),
			func() any {
				return func() any {
					vf := nth(2, ve)
					return alOr(
						xaAirOptTagsHasP(vf, "fix"),
						func() any {
							return alOr(
								func() any {
									tf := xaAirVGetFact(vf, "tag")
									return (pairp(tf) && alEqual(alTail(tf), 7))
								}(),
								func() any {
									return func() any {
										kf := xaAirVGetFact(vf, "kind")
										return (pairp(kf) && alEqual(alStr(alTail(kf)), "symbol"))
									}()
								},
							)
						},
					)
				}()
			},
		)
	}
}

// Fold `(l.storex (type T) base (l.add idx (i k)) (i sc) [(i d)] val)` to `(l.storex (type T) base idx (i sc) (i k*sc+d) val)`.
// Requires null `facts`/`attrs` so no index-dependent attribute can become stale.
func xaWordLFoldStorexAdd(args any, facts any, isrc any, attrs any, defM any) any {
	n := xaListLen(args)
	if ((!(facts == nil)) ||
		(!(attrs == nil)) ||
		(n < 5) ||
		(n > 6) ||
		(!(alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")))) ||
		(!(alEq(xaAirVOpTag(nth(2, args)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i"))))) {
		return nil
	} else {
		di := alGet(defM, xaAirVOpArg1(nth(2, args)))
		if ((di == nil) ||
			(!(alEq(alHead(di), alSym("add-imm")))) ||
			(!(alEq(xaAirVOpTag(nth(1, di)), alSym("var"))))) {
			return nil
		} else {
			k := nth(2, di)
			sc := xaAirVOpArg1(nth(3, args))
			d := func() any { if (n == 6) { return func() any { if alEq(xaAirVOpTag(nth(4, args)), alSym("imm-i")) { return xaAirVOpArg1(nth(4, args)) }; return nil }() }; return 0 }()
			valOp := func() any { if (n == 6) { return nth(5, args) }; return nth(4, args) }()
			if ((d == nil) ||
				(!numberp(k)) ||
				f64p(k) ||
				(!alTruthy(xaAirS3FixnumP(sc))) ||
				(sc < 1) ||
				(sc > 8) ||
				(k < -268435456) ||
				(k > 268435456)) {
				return nil
			} else {
				comb := ((k * sc) + d)
				if ((comb >= 0) && (comb <= 2147483647)) {
					return xaAirMkInst(
						nil,
						"l.storex",
						[]any{nth(0, args), nth(1, args), nth(1, di), nth(3, args), []any{alSym("imm-i"), comb}, valOp},
						facts,
						isrc,
						attrs,
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Extract exact non-negative `(len-is K)` constant from a fact list, or nil.
// local
func xaAirDpLenIsFact(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "len-is") &&
		pairp(alTail(alHead(fs))) &&
		numberp(nth(1, alHead(fs))) &&
		(!(f64p(nth(1, alHead(fs))))) &&
		(nth(1, alHead(fs)) >= 0) &&
		(nth(1, alHead(fs)) <= 1125899906842623)) {
		return nth(1, alHead(fs))
	} else {
		return xaAirDpLenIsFact(alTail(fs))
	}
}

// True when `fs` proves a vector kind whose element count lives at tagged offset `+3`.
// local
func xaAirDpVecKindP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		alTruthy(func() any {
			k := alStr(nth(1, alHead(fs)))
			return (alEqual(k, "vec") ||
				alEqual(k, "i64-vec") ||
				alEqual(k, "i32-vec") ||
				alEqual(k, "f64-vec") ||
				alEqual(k, "f32-vec") ||
				alEqual(k, "u8-vec"))
		}())) {
		return true
	} else {
		return xaAirDpVecKindP(alTail(fs))
	}
}

// True when `fs` proves a packed vector kind (excluding plain `vec` which admits raw structs 120/152) whose element count always lives at `+3`.
// local
func xaAirDpPackedVecKindP(fs any) any {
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
				alEqual(k, "f32-vec") ||
				alEqual(k, "u8-vec"))
		}())) {
		return true
	} else {
		return xaAirDpPackedVecKindP(alTail(fs))
	}
}

// Largest power-of-two factor <= 2^16 dividing nonzero mask `m` (so every value matching `m` is a multiple of it).
func xaAirOptKbLowStep(m any, step int64) any {
	if ((step >= 65536) || (!(alMod(m, alWrap((step * 2))) == 0))) {
		return step
	} else {
		return xaAirOptKbLowStep(m, alWrap((step * 2)))
	}
}

// Align non-negative `lo` up to the next multiple of `step` (`2^k >= 2`, dividing mask `m`).
func xaAirOptKbAlignLo(lo any, step any) any {
	if ((lo == nil) || (lo < 0) || (step <= 1)) {
		return lo
	} else {
		r := alMod(lo, step)
		if (r == 0) {
			return lo
		} else {
			return (lo + (step - r))
		}
	}
}

// Align non-negative `hi` down to the previous multiple of `step` (`2^k >= 2`, dividing mask `m`).
func xaAirOptKbAlignHi(hi any, step any) any {
	if ((hi == nil) || (hi < 0) || (step <= 1)) {
		return hi
	} else {
		return (hi - alMod(hi, step))
	}
}

// Fast-path dom-prop hook: folds fact-free `(l.load (type i64) vec 3)` -> `(imm . K)` for `(len-is K)` vectors,
// CSEs immutable fixed-length vector length loads via `"vl:"`, scaled length shifts `(l.shl lv 3)` via `"s3:"`, and
// pure `(l.val.bits fix_v)` within call-free regions via `"vb:"` (`(hit . prev)` / `(rec . key)`).
func xaAirOptDpFastSub(one any, op any, dty any, args any, facts any, attrs any, valtbl any, ptrM any, addM0 any) any {
	if (!(alTruthy(one) && alEqual(dty, "i64") && (facts == nil) && (attrs == nil))) {
		return nil
	} else if (alEqual(op, "l.load") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, args))), "i64") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i")) &&
		(xaAirVOpArg1(nth(2, args)) == 3)) {
		vn := xaAirVOpArg1(nth(1, args))
		rv := func() any {
			r := func() any { if (alLen(ptrM) > 0) { return alGet(ptrM, alCat("ref:", vn)) }; return nil }()
			if (r == nil) {
				return vn
			} else {
				return r
			}
		}()
		fs := xaAirVValFacts(vn, valtbl)
		rfs := func() any { if alEqual(rv, vn) { return fs }; return xaAirVValFacts(rv, valtbl) }()
		k0 := func() any { if alTruthy(xaAirDpVecKindP(fs)) { return xaAirDpLenIsFact(fs) }; return nil }()
		k := func() any {
			if (!(k0 == nil)) {
				return k0
			} else if alTruthy(xaAirDpVecKindP(rfs)) {
				return xaAirDpLenIsFact(rfs)
			} else {
				return nil
			}
		}()
		if (!(k == nil)) {
			return alCons(alSym("imm"), k)
		} else if (alTruthy(xaAirDpPackedVecKindP(fs)) ||
			alTruthy(xaAirDpPackedVecKindP(rfs)) ||
			((alLen(ptrM) > 0) &&
				(alHas(ptrM, alCat("pv:", vn)) ||
					alHas(ptrM, alCat("pv:", rv)) ||
					alHas(ptrM, alCat("s104:", vn)) ||
					alHas(ptrM, alCat("s104:", rv))))) {
			ck := alCat("vl:", rv)
			hit := alGet(addM0, ck)
			if (hit == nil) {
				return alCons(alSym("rec"), ck)
			} else {
				return alCons(alSym("hit"), hit)
			}
		} else {
			return nil
		}
	} else if (alEqual(op, "l.shl") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEqual(nth(1, args), []any{alSym("imm-i"), 3}) &&
		(alLen(ptrM) > 0) &&
		alHas(ptrM, alCat("lv:", xaAirVOpArg1(alHead(args))))) {
		k := alCat("s3:", xaAirVOpArg1(alHead(args)))
		hit := alGet(addM0, k)
		if (hit == nil) {
			return alCons(alSym("rec"), k)
		} else {
			return alCons(alSym("hit"), hit)
		}
	} else if (alEqual(op, "l.val.bits") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
		vn := xaAirVOpArg1(alHead(args))
		fs := xaAirVValFacts(vn, valtbl)
		if (!(alTruthy(xaAirVHasFactP(fs, "fix")))) {
			return nil
		} else {
			k := alCat("vb:", vn)
			hit := alGet(addM0, k)
			if (hit == nil) {
				return alCons(alSym("rec"), k)
			} else {
				return alCons(alSym("hit"), hit)
			}
		}
	} else {
		return xaAirOptR2DpBwMulSub(op, args, valtbl, addM0)
	}
}

// ---- Shared Closed-World Candidate & Escape Scanner (AIR-H and AIR-L) ----
// Mark any `(sym name)` / `(imm-sym name)` / `(sym-addr name)` or closure/raw data payload name in `stk` as escaped.
func xaAirIpa2ScanData(stk any, escM any) any {
	if (stk == nil) {
		return escM
	} else {
		x := alHead(stk)
		r := alTail(stk)
		if (!pairp(x)) {
			return xaAirIpa2ScanData(r, escM)
		} else if ((alEq(alHead(x), alSym("sym")) ||
				alEq(alHead(x), alSym("imm-sym")) ||
				alEq(alHead(x), alSym("sym-addr"))) &&
			pairp(alTail(x))) {
			return xaAirIpa2ScanData(r, alPut(escM, alStr(alHead(alTail(x))), true))
		} else if (pairp(alTail(x)) &&
			pairp(alTail(alTail(x))) &&
			alTruthy(func() any {
				k := alStr(nth(1, x))
				return (alEqual(k, "closure") || alEqual(k, "raw"))
			}())) {
			return xaAirIpa2ScanData(r, xaAirDbpMarkFacts([]any{nth(2, x)}, escM))
		} else {
			return xaAirIpa2ScanData(alCons(alHead(x), alCons(alTail(x), r)), escM)
		}
	}
}

// Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) inside operand list `ops` as escaped.
// local
func xaAirIpa2EscOps(ops any, escM any) any {
	if (ops == nil) {
		return escM
	} else {
		op := alHead(ops)
		tg := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tg, alSym("imm-sym")) {
			s := alStr(nth(1, op))
			pt := xaAirWproofPartner(s)
			e1 := alPut(escM, s, true)
			return xaAirIpa2EscOps(
				alTail(ops),
				func() any { if (pt == nil) { return e1 }; return alPut(e1, pt, true) }(),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirIpa2EscOps(xaAppendFast(nth(2, op), alTail(ops)), escM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirIpa2EscOps(alCons(nth(2, op), alTail(ops)), escM)
		} else {
			return xaAirIpa2EscOps(alTail(ops), escM)
		}
	}
}

// Scan instructions of one block for symbol escapes and direct call targets.
// local
func xaAirIpa2ScanInsts(insts any, i int64, n int64, escM any, calledM any) any {
	if (i >= n) {
		return alCons(escM, calledM)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			tgt := alStr(xaAirVOpArg1(alHead(args)))
			return xaAirIpa2ScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				xaAirIpa2EscOps(alTail(args), escM),
				alPut(calledM, tgt, true),
			)
		} else {
			return xaAirIpa2ScanInsts(insts, alWrap((i + 1)), n, xaAirIpa2EscOps(args, escM), calledM)
		}
	}
}

// Scan all blocks of one function for symbol escapes and direct call/tailcall targets.
// local
func xaAirIpa2ScanBlks(blks any, b int64, nb int64, escM any, calledM any) any {
	if (b >= nb) {
		return alCons(escM, calledM)
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		ir := xaAirIpa2ScanInsts(insts, 0, alLen(insts), escM, calledM)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
			pairp(targs) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
			tgt := alStr(xaAirVOpArg1(alHead(targs)))
			return xaAirIpa2ScanBlks(
				blks,
				alWrap((b + 1)),
				nb,
				xaAirIpa2EscOps(alTail(targs), alHead(ir)),
				alPut(alTail(ir), tgt, true),
			)
		} else {
			return xaAirIpa2ScanBlks(blks, alWrap((b + 1)), nb, xaAirIpa2EscOps(targs, alHead(ir)), alTail(ir))
		}
	}
}

// Scan all functions for escapes and direct call targets.
// local
func xaAirIpa2ScanFns(fns any, escM any, calledM any) any {
	if (fns == nil) {
		return alCons(escM, calledM)
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		r := xaAirIpa2ScanBlks(blks, 0, alLen(blks), escM, calledM)
		return xaAirIpa2ScanFns(alTail(fns), alHead(r), alTail(r))
	}
}

// True when `fn` is a non-escaping `mod-local` (or `ipa-owner` / PTW twin) candidate called directly.
// local
func xaAirIpa2CandP(fn any, escM any, calledM any) any {
	nm := alStr(xaAirFnName(fn))
	attrs := xaAirFnAttrs(fn)
	blks := xaAirFnBlocks(fn)
	return alAnd(
		(alLen(blks) > 0),
		func() any {
			return alAnd(
				alOr(
					xaAirVHasAttrP(attrs, "mod-local"),
					func() any {
						return (!(xaAirVGetAttr(attrs, "ipa-owner") == nil))
					},
				),
				func() any {
					return ((!(alTruthy(xaAirVHasAttrP(attrs, "entry")))) &&
						(!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export")))) &&
						(!(alTruthy(xaAirVHasAttrP(attrs, "isr")))) &&
						(!(alTruthy(xaAirVHasAttrP(attrs, "no-tc")))) &&
						(!(alTruthy(xaAirVHasAttrP(attrs, "noguard")))) &&
						(!(alHas(escM, nm))) &&
						alHas(calledM, nm))
				},
			)
		},
	)
}

// Build map of eligible candidate function names -> fn.
// local
func xaAirIpa2BuildCands(fns any, escM any, calledM any, cands any) any {
	if (fns == nil) {
		return cands
	} else {
		fn := alHead(fns)
		return xaAirIpa2BuildCands(
			alTail(fns),
			escM,
			calledM,
			func() any { if alTruthy(xaAirIpa2CandP(fn, escM, calledM)) { return alPut(cands, alStr(xaAirFnName(fn)), fn) }; return cands }(),
		)
	}
}

// ---- 1. Closed-World AIR-H Proper-List (`plist`) GFP ----
// Seed optimistic `t` for candidate val params, candidate returns, and non-handler val block params.
// local
func xaAirIpaPlSeedParams(ps any, keyPfx any, idx int64, pm any) any {
	if (ps == nil) {
		return pm
	} else {
		p := alHead(ps)
		return xaAirIpaPlSeedParams(
			alTail(ps),
			keyPfx,
			alWrap((idx + 1)),
			func() any { if alEqual(alStr(xaAirVParamType(p)), "val") { return alPut(pm, alCat(keyPfx, alStr(idx)), true) }; return pm }(),
		)
	}
}

// Seed optimistic `bpl` entries for blocks `b..nb-1` of function `nm` (never handler or `h.case`/`inst-tgts` blocks).
// local
func xaAirIpaPlSeedBlks(nm any, blks any, b int64, nb int64, instTgts any, bpl any) any {
	if (b >= nb) {
		return bpl
	} else {
		blk := alVecRef(blks, b)
		bn := alStr(xaAirBlkName(blk))
		nbpl := func() any { if ((b == 0) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(instTgts, bn)) { return bpl }; return xaAirIpaPlSeedParams(xaAirBlkParams(blk), alCat(nm, ":", alCat(bn, ":")), 0, bpl) }()
		return xaAirIpaPlSeedBlks(nm, blks, alWrap((b + 1)), nb, instTgts, nbpl)
	}
}

// Seed initial optimistic `(param-pl ret-pl bpl)` across all functions, honoring `rpos` `(rpo . inst-tgts)` maps.
// local
func xaAirIpaPlSeedFns(fns any, rpos any, cands any, ppl any, rpl any, bpl any) any {
	if (fns == nil) {
		return []any{ppl, rpl, bpl}
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		ri := alGet(rpos, nm)
		it := func() any { if pairp(ri) { return alTail(ri) }; return map[any]any{} }()
		b0It := ((nb > 0) && alHas(it, alStr(xaAirBlkName(alVecRef(blks, 0)))))
		isC := (alHas(cands, nm) && (!alTruthy(b0It)))
		ppl1 := func() any { if alTruthy(isC) { return xaAirIpaPlSeedParams(xaAirFnParams(fn), alCat(nm, ":"), 0, ppl) }; return ppl }()
		rpl1 := func() any {
			if (alTruthy(isC) &&
				(xaListLen(xaAirFnRets(fn)) == 1) &&
				alEqual(alStr(alHead(xaAirFnRets(fn))), "val")) {
				return alPut(rpl, nm, true)
			} else {
				return rpl
			}
		}()
		bpl1 := xaAirIpaPlSeedBlks(nm, blks, 0, nb, it, bpl)
		return xaAirIpaPlSeedFns(alTail(fns), rpos, cands, ppl1, rpl1, bpl1)
	}
}

// True when operand `op` is proven proper-list under local `lm`.
// local
func xaAirIpaPlOpP(op any, lm any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("imm-nil")) {
		return true
	} else if alEq(tg, alSym("var")) {
		return (!(alGet(lm, xaAirVOpArg1(op)) == nil))
	} else {
		return nil
	}
}

// Load block `b`'s entry params into local `lm` from frozen `ppl`/`bpl`.
// local
func xaAirIpaPlLoadBp(ps any, keyPfx any, idx int64, srcM any, lm any) any {
	if (ps == nil) {
		return lm
	} else {
		p := alHead(ps)
		return xaAirIpaPlLoadBp(
			alTail(ps),
			keyPfx,
			alWrap((idx + 1)),
			srcM,
			func() any { if (!(alGet(srcM, alCat(keyPfx, alStr(idx))) == nil)) { return alPut(lm, xaAirVParamName(p), true) }; return lm }(),
		)
	}
}

// Prune target key-prefix entries for any arg in `args` not proven `plist` in `lm`.
// local
func xaAirIpaPlCheckArgs(args any, keyPfx any, idx int64, arity int64, lm any, m any, chg any) any {
	if (idx >= arity) {
		return alCons(m, chg)
	} else {
		k := alCat(keyPfx, alStr(idx))
		ok := alAnd(pairp(args), func() any { return xaAirIpaPlOpP(alHead(args), lm) })
		was := (!(alGet(m, k) == nil))
		return xaAirIpaPlCheckArgs(
			func() any { if pairp(args) { return alTail(args) }; return nil }(),
			keyPfx,
			alWrap((idx + 1)),
			arity,
			lm,
			func() any { if (alTruthy(was) && (!alTruthy(ok))) { return alDel(m, k) }; return m }(),
			alOr(chg, func() any { return alAnd(was, func() any { return (!alTruthy(ok)) }) }),
		)
	}
}

// Prune `plist` param facts on candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner.
// local
func xaAirIpaPlCheckSite(tgt any, args any, cands any, lm any, nppl any, chg any) any {
	cfn := alGet(cands, tgt)
	pr1 := func() any { if (cfn == nil) { return alCons(nppl, chg) }; return xaAirIpaPlCheckArgs(args, alCat(tgt, ":"), 0, xaListLen(xaAirFnParams(cfn)), lm, nppl, chg) }()
	pt := xaAirWproofPartner(tgt)
	pfn := func() any { if (pt == nil) { return nil }; return alGet(cands, pt) }()
	if (pfn == nil) {
		return pr1
	} else {
		return xaAirIpaPlCheckArgs(
			args,
			alCat(pt, ":"),
			0,
			xaListLen(xaAirFnParams(pfn)),
			lm,
			alHead(pr1),
			alTail(pr1),
		)
	}
}

// Transfer one block's instructions for `plist` GFP, pruning callee params in `nppl`.
// local
func xaAirIpaPlInsts(insts any, i int64, n int64, cands any, rpl any, lm any, nppl any, chg any) any {
	if (i >= n) {
		return []any{lm, nppl, chg}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		isCall := ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
		tgt := func() any { if alTruthy(isCall) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		cfn := func() any { if (tgt == nil) { return nil }; return alGet(cands, tgt) }()
		pr := func() any { if (tgt == nil) { return alCons(nppl, chg) }; return xaAirIpaPlCheckSite(tgt, alTail(args), cands, lm, nppl, chg) }()
		isPl := func() any {
			if (!alTruthy(one)) {
				return nil
			} else if (alEqual(op, "h.const") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-nil"))) {
				return true
			} else if (alEqual(op, "h.cons") && pairp(args) && pairp(alTail(args))) {
				return xaAirIpaPlOpP(nth(1, args), lm)
			} else if ((alEqual(op, "h.cdr") || alEqual(op, "h.refine")) && pairp(args)) {
				return xaAirIpaPlOpP(alHead(args), lm)
			} else if (!(cfn == nil)) {
				return (!(alGet(rpl, tgt) == nil))
			} else {
				return nil
			}
		}()
		return xaAirIpaPlInsts(
			insts,
			alWrap((i + 1)),
			n,
			cands,
			rpl,
			func() any { if alTruthy(isPl) { return alPut(lm, d0, true) }; return lm }(),
			alHead(pr),
			alTail(pr),
		)
	}
}

// Prune `nppl` (for block-0 back-edges!) and `nbpl` across all `blk-ref`/`sw-arm` outgoing edges in `ops`.
// local
func xaAirIpaPlTermEdges(nm any, ops any, blkidx any, blks any, lm any, nppl any, nbpl any, chg any) any {
	if (ops == nil) {
		return []any{nppl, nbpl, chg}
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			tbn := alStr(xaAirVOpArg1(op))
			tbi := alGet(blkidx, tbn)
			targs := nth(2, op)
			if (tbi == nil) {
				return xaAirIpaPlTermEdges(nm, alTail(ops), blkidx, blks, lm, nppl, nbpl, chg)
			} else if (tbi == 0) {
				pr := xaAirIpaPlCheckArgs(
					targs,
					alCat(nm, ":"),
					0,
					xaListLen(xaAirBlkParams(alVecRef(blks, 0))),
					lm,
					nppl,
					chg,
				)
				return xaAirIpaPlTermEdges(nm, alTail(ops), blkidx, blks, lm, alHead(pr), nbpl, alTail(pr))
			} else {
				pr := xaAirIpaPlCheckArgs(
					targs,
					alCat(nm, ":", alCat(tbn, ":")),
					0,
					xaListLen(xaAirBlkParams(alVecRef(blks, tbi))),
					lm,
					nbpl,
					chg,
				)
				return xaAirIpaPlTermEdges(nm, alTail(ops), blkidx, blks, lm, nppl, alHead(pr), alTail(pr))
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirIpaPlTermEdges(nm, alCons(nth(2, op), alTail(ops)), blkidx, blks, lm, nppl, nbpl, chg)
		} else {
			return xaAirIpaPlTermEdges(nm, alTail(ops), blkidx, blks, lm, nppl, nbpl, chg)
		}
	}
}

// Transfer one block (and its terminator) during one `plist` GFP round.
// local
func xaAirIpaPlBlk(fn any, b any, cands any, ppl any, rpl any, bpl any, nppl any, nrpl any, nbpl any, chg any, lm any) any {
	nm := alStr(xaAirFnName(fn))
	blks := xaAirFnBlocks(fn)
	blk := alVecRef(blks, b)
	bp := xaAirBlkParams(blk)
	pfx := func() any { if (b == 0) { return alCat(nm, ":") }; return alCat(nm, ":", alCat(alStr(xaAirBlkName(blk)), ":")) }()
	lm0 := xaAirIpaPlLoadBp(bp, pfx, 0, func() any { if (b == 0) { return ppl }; return bpl }(), lm)
	insts := xaAirBlkInsts(blk)
	ir := xaAirIpaPlInsts(insts, 0, alLen(insts), cands, rpl, lm0, nppl, chg)
	lm1 := nth(0, ir)
	np1 := nth(1, ir)
	ch1 := nth(2, ir)
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	er := xaAirIpaPlTermEdges(nm, targs, xaAirFnBlkidx(fn), blks, lm1, np1, nbpl, ch1)
	np2 := nth(0, er)
	nb1 := nth(1, er)
	ch2 := nth(2, er)
	isTc := ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
		pairp(targs) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")))
	tgt := func() any { if alTruthy(isTc) { return alStr(xaAirVOpArg1(alHead(targs))) }; return nil }()
	cfn := func() any { if (tgt == nil) { return nil }; return alGet(cands, tgt) }()
	tcPr := func() any { if (tgt == nil) { return alCons(np2, ch2) }; return xaAirIpaPlCheckSite(tgt, alTail(targs), cands, lm1, np2, ch2) }()
	wasR := (!(alGet(nrpl, nm) == nil))
	badR := alAnd(
		wasR,
		func() any {
			return func() any {
				if alEqual(top, "ret") {
					return (!(pairp(targs) && (alTail(targs) == nil) && alTruthy(xaAirIpaPlOpP(alHead(targs), lm1))))
				} else if alTruthy(isTc) {
					return ((cfn == nil) || (alGet(rpl, tgt) == nil))
				} else if (alEqual(top, "jump") ||
					alEqual(top, "br") ||
					alEqual(top, "switch") ||
					alEqual(top, "trap") ||
					alEqual(top, "unreachable") ||
					alEqual(top, "")) {
					return nil
				} else {
					return true
				}
			}()
		},
	)
	return []any{
		lm1,
		alHead(tcPr),
		func() any { if alTruthy(badR) { return alDel(nrpl, nm) }; return nrpl }(),
		nb1,
		alOr(alTail(tcPr), func() any { return badR }),
	}
}

// Transfer all blocks of one function in RPO order for one `plist` GFP round.
// local
func xaAirIpaPlFnRpo(fn any, rpo any, cands any, ppl any, rpl any, bpl any, nppl any, nrpl any, nbpl any, chg any, lm any) any {
	if (rpo == nil) {
		return []any{nppl, nrpl, nbpl, chg}
	} else {
		r := xaAirIpaPlBlk(fn, alHead(rpo), cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, lm)
		return xaAirIpaPlFnRpo(
			fn,
			alTail(rpo),
			cands,
			ppl,
			rpl,
			bpl,
			nth(1, r),
			nth(2, r),
			nth(3, r),
			nth(4, r),
			nth(0, r),
		)
	}
}

// One synchronous GFP round over all module functions.
// local
func xaAirIpaPlRound(fns any, rpos any, cands any, ppl any, rpl any, bpl any, nppl any, nrpl any, nbpl any, chg any) any {
	if (fns == nil) {
		return []any{nppl, nrpl, nbpl, chg}
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		ri := alGet(rpos, nm)
		rpo := func() any { if pairp(ri) { return alHead(ri) }; return nil }()
		r := func() any { if (rpo == nil) { return []any{nppl, nrpl, nbpl, chg} }; return xaAirIpaPlFnRpo(fn, rpo, cands, ppl, rpl, bpl, nppl, nrpl, nbpl, chg, map[any]any{}) }()
		return xaAirIpaPlRound(
			alTail(fns),
			rpos,
			cands,
			ppl,
			rpl,
			bpl,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
		)
	}
}

// Build map `fn-name -> (rpo . inst-tgts)` (including handler AND `h.case`-reachable blocks!) once before the GFP loop.
// local
func xaAirIpaPlRpos(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		return xaAirIpaPlRpos(
			alTail(fns),
			func() any {
				if (nb == 0) {
					return acc
				} else {
					it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
					scanI := alOr(xaAirOptHasHandlerP(blks, 0, nb), func() any { return (alLen(it) > 0) })
					return alPut(acc, alStr(xaAirFnName(fn)), alCons(alHead(xaAirOptBlksRpoOpt(blks, xaAirFnBlkidx(fn), scanI)), it))
				}
			}(),
		)
	}
}

// Run synchronous `plist` GFP up to 12 rounds; fail-closed returning nil if unconverged.
// local
func xaAirIpaPlGfp(fns any, rpos any, cands any, ppl any, rpl any, bpl any, rem int64) any {
	if (rem <= 0) {
		return nil
	} else {
		r := xaAirIpaPlRound(fns, rpos, cands, ppl, rpl, bpl, ppl, rpl, bpl, nil)
		if alTruthy(nth(3, r)) {
			return xaAirIpaPlGfp(fns, rpos, cands, nth(0, r), nth(1, r), nth(2, r), alWrap((rem - 1)))
		} else {
			return []any{nth(0, r), nth(1, r), nth(2, r)}
		}
	}
}

// Add `(kind list)` fact to param list `ps` for indices marked in `src-m` under `key-pfx`.
// local
func xaAirIpaPlStampPs(ps any, keyPfx any, idx int64, srcM any, acc any, chg any) any {
	if (ps == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(ps)
		k := alCat(keyPfx, alStr(idx))
		fs := xaAirVParamFacts(p)
		addP := ((!(alGet(srcM, k) == nil)) &&
			(!(alTruthy(xaAirSbbHasKindP(fs, "list")))) &&
			(!(alTruthy(xaAirSbbHasKindP(fs, "pair")))))
		return xaAirIpaPlStampPs(
			alTail(ps),
			keyPfx,
			alWrap((idx + 1)),
			srcM,
			alCons(func() any { if alTruthy(addP) { return []any{xaAirVParamName(p), xaAirVParamType(p), alCons([]any{"kind", "list"}, fs)} }; return p }(), acc),
			alOr(chg, func() any { return addP }),
		)
	}
}

// Stamp `(kind list)` on proven-`plist` `h.cdr` instructions in one block.
// local
func xaAirIpaPlRwInsts(insts any, i int64, n int64, cands any, rpl any, lm any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			lm,
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		isCall := ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
		tgt := func() any { if alTruthy(isCall) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		isPl := func() any {
			if (!alTruthy(one)) {
				return nil
			} else if (alEqual(op, "h.const") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-nil"))) {
				return true
			} else if (alEqual(op, "h.cons") && pairp(args) && pairp(alTail(args))) {
				return xaAirIpaPlOpP(nth(1, args), lm)
			} else if ((alEqual(op, "h.cdr") || alEqual(op, "h.refine")) && pairp(args)) {
				return xaAirIpaPlOpP(alHead(args), lm)
			} else if ((!(tgt == nil)) && alHas(cands, tgt)) {
				return (!(alGet(rpl, tgt) == nil))
			} else {
				return nil
			}
		}()
		fs := xaAirInstFacts(ins)
		stampP := alAnd(
			isPl,
			func() any {
				return (alEqual(op, "h.cdr") &&
					(!(alTruthy(xaAirSbbHasKindP(fs, "list")))) &&
					(!(alTruthy(xaAirSbbHasKindP(fs, "pair")))))
			},
		)
		nins := func() any {
			if alTruthy(stampP) {
				return xaAirMkInst(
					dsts,
					xaAirInstOp(ins),
					args,
					alCons([]any{"kind", "list"}, fs),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		nacc := func() any {
			if alTruthy(chg) {
				return alCons(nins, acc)
			} else if alTruthy(stampP) {
				return alCons(nins, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		return xaAirIpaPlRwInsts(
			insts,
			alWrap((i + 1)),
			n,
			cands,
			rpl,
			func() any { if alTruthy(isPl) { return alPut(lm, d0, true) }; return lm }(),
			nacc,
			alOr(chg, func() any { return stampP }),
		)
	}
}

// Rewrite all blocks of one function with converged `plist` facts.
// local
func xaAirIpaPlRwFn(fn any, rpo any, cands any, ppl any, rpl any, bpl any) any {
	nm := alStr(xaAirFnName(fn))
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	fpR := func() any { if alHas(cands, nm) { return xaAirIpaPlStampPs(xaAirFnParams(fn), alCat(nm, ":"), 0, ppl, nil, nil) }; return alCons(xaAirFnParams(fn), nil) }()
	edits := xaAirIpaPlRwBlks(nm, blks, rpo, cands, ppl, rpl, bpl, map[any]any{}, map[any]any{}, nil)
	if ((!alTruthy(alTail(fpR))) && (alLen(alHead(edits)) == 0)) {
		return fn
	} else {
		nblks := func() any { if (alLen(alHead(edits)) == 0) { return blks }; return xaAirOptHMergeBlks(blks, 0, nb, alHead(edits), nil) }()
		fn1 := xaAirMkFn(
			xaAirFnName(fn),
			alHead(fpR),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			nblks,
			map[any]any{},
			nil,
			map[any]any{},
			xaAirFnAttrs(fn),
		)
		return xaAirOptRebuildFn(fn1, nblks)
	}
}

// RPO rewrite loop over blocks of `nm`.
// local
func xaAirIpaPlRwBlks(nm any, blks any, rpo any, cands any, ppl any, rpl any, bpl any, lm any, edits any, chg any) any {
	if (rpo == nil) {
		return alCons(edits, chg)
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		pfx := func() any { if (b == 0) { return alCat(nm, ":") }; return alCat(nm, ":", alCat(alStr(xaAirBlkName(blk)), ":")) }()
		srcM := func() any { if (b == 0) { return ppl }; return bpl }()
		bpR := xaAirIpaPlStampPs(xaAirBlkParams(blk), pfx, 0, srcM, nil, nil)
		lm0 := xaAirIpaPlLoadBp(xaAirBlkParams(blk), pfx, 0, srcM, lm)
		insts := xaAirBlkInsts(blk)
		ir := xaAirIpaPlRwInsts(insts, 0, alLen(insts), cands, rpl, lm0, nil, nil)
		bchg := alOr(alTail(bpR), func() any { return nth(2, ir) })
		ned := func() any { if alTruthy(bchg) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), alHead(bpR), nth(1, ir), xaAirBlkTerm(blk), xaAirBlkAttrs(blk))) }; return edits }()
		return xaAirIpaPlRwBlks(
			nm,
			blks,
			alTail(rpo),
			cands,
			ppl,
			rpl,
			bpl,
			nth(0, ir),
			ned,
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Apply `xa-air-ipa-pl-rw-fn` over all module functions.
// local
func xaAirIpaPlApplyFns(fns any, rpos any, cands any, ppl any, rpl any, bpl any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		ri := alGet(rpos, alStr(xaAirFnName(fn)))
		rpo := func() any { if pairp(ri) { return alHead(ri) }; return nil }()
		return xaAirIpaPlApplyFns(
			alTail(fns),
			rpos,
			cands,
			ppl,
			rpl,
			bpl,
			alCons(func() any { if (rpo == nil) { return fn }; return xaAirIpaPlRwFn(fn, rpo, cands, ppl, rpl, bpl) }(), acc),
		)
	}
}

// Whole-module AIR-H proper-list GFP pass: stamps `(kind list)` onto proven proper-list params and `h.cdr` results,
// honoring module-data symbol escapes from `data-kinds` and abnormal `h.case`/handler control flow.
func xaAirIpaPlistMod(funcs any, dataKinds any) any {
	if (funcs == nil) {
		return funcs
	} else {
		esc0 := func() any {
			if (dataKinds == nil) {
				return map[any]any{}
			} else {
				de := alGet(dataKinds, alSym("data-esc"))
				if (de == nil) {
					return map[any]any{}
				} else {
					return de
				}
			}
		}()
		sc := xaAirIpa2ScanFns(funcs, esc0, map[any]any{})
		cands := xaAirIpa2BuildCands(funcs, alHead(sc), alTail(sc), map[any]any{})
		if (alLen(cands) == 0) {
			return funcs
		} else {
			rpos := xaAirIpaPlRpos(funcs, map[any]any{})
			sd := xaAirIpaPlSeedFns(funcs, rpos, cands, map[any]any{}, map[any]any{}, map[any]any{})
			fxp := xaAirIpaPlGfp(funcs, rpos, cands, nth(0, sd), nth(1, sd), nth(2, sd), 12)
			if (fxp == nil) {
				return funcs
			} else {
				return xaAirIpaPlApplyFns(funcs, rpos, cands, nth(0, fxp), nth(1, fxp), nth(2, fxp), nil)
			}
		}
	}
}

// ---- 2. Closed-World AIR-L Exact Vector Length `(len-is K)` + Interval `(range lo hi)` IPA ----
// True when `rtn` is a runtime vector constructor taking length `n` as arg1.
// local
func xaAirIpaLrMakeRtP(rtn any) any {
	return (alEqual(rtn, "rt_b_vec_make") ||
		alEqual(rtn, "rt_b_i64_vec_make") ||
		alEqual(rtn, "rt_b_i32_vec_make") ||
		alEqual(rtn, "rt_b_f64_vec_make") ||
		alEqual(rtn, "rt_b_f32_vec_make") ||
		alEqual(rtn, "rt_b_u8_vec_make"))
}

// True when `rtn` is a runtime vector element setter/mutator preserving arg0's exact length.
// local
func xaAirIpaLrSetRtP(rtn any) any {
	return alOr(
		alEqual(rtn, "rt_b_vec_set"),
		func() any {
			return alOr(alEqual(rtn, "rt_fbip_vec_set"), func() any { return xaAirOptDpLenPresRtP(rtn) })
		},
	)
}

// Meet two exact-length lattice values (`'top`, `(len . K)`, `'bot`).
// local
func xaAirIpaLrLenMeet(a any, b any) any {
	if ((a == nil) || alEq(a, alSym("top"))) {
		return b
	} else if ((b == nil) || alEq(b, alSym("top"))) {
		return a
	} else if (alEq(a, alSym("bot")) || alEq(b, alSym("bot"))) {
		return alSym("bot")
	} else if (pairp(a) && pairp(b) && (alTail(a) == alTail(b))) {
		return a
	} else {
		return alSym("bot")
	}
}

// Join two half-bounded signed intervals (`'bot` = unseen, `(lo . hi)` where `nil` = `±∞`, `'top` = `(-∞, +∞)`).
// Sound directional widening sends any moving bound directly to `nil` (`±∞`), never a fake finite cap.
func xaAirIpaLrRngJoin(a any, b any, widenP bool) any {
	if ((a == nil) || alEq(a, alSym("bot"))) {
		return b
	} else if ((b == nil) || alEq(b, alSym("bot"))) {
		return a
	} else if (alEq(a, alSym("top")) || alEq(b, alSym("top"))) {
		return alSym("top")
	} else {
		lo1 := alHead(a)
		hi1 := alTail(a)
		lo2 := alHead(b)
		hi2 := alTail(b)
		loMoved := func() any {
			if (lo1 == nil) {
				return nil
			} else if (lo2 == nil) {
				return true
			} else {
				return (lo2 < lo1)
			}
		}()
		hiMoved := func() any {
			if (hi1 == nil) {
				return nil
			} else if (hi2 == nil) {
				return true
			} else {
				return (hi2 > hi1)
			}
		}()
		if ((!alTruthy(loMoved)) && (!alTruthy(hiMoved))) {
			return a
		} else {
			nlo := func() any {
				if ((lo1 == nil) || (lo2 == nil)) {
					return nil
				} else if alTruthy(loMoved) {
					if alTruthy(widenP) {
						if (lo2 >= -1048576) {
							return -1048576
						} else if (lo2 >= -2147483648) {
							return -2147483648
						} else if (lo2 >= -1152921504606846976) {
							return -1152921504606846976
						} else {
							return nil
						}
					} else {
						return lo2
					}
				} else {
					return lo1
				}
			}()
			nhi := func() any {
				if ((hi1 == nil) || (hi2 == nil)) {
					return nil
				} else if alTruthy(hiMoved) {
					if alTruthy(widenP) {
						if (hi2 <= 1048576) {
							return 1048576
						} else if (hi2 <= 2147483647) {
							return 2147483647
						} else if (hi2 <= 1152921504606846975) {
							return 1152921504606846975
						} else {
							return nil
						}
					} else {
						return hi2
					}
				} else {
					return hi1
				}
			}()
			if ((nlo == nil) && (nhi == nil)) {
				return alSym("top")
			} else {
				return alCons(nlo, nhi)
			}
		}
	}
}

// True when half-bounded interval `v` has finite `lo <= hi` (or at least one side unbounded).
func xaAirIpaLrRngOkP(lo any, hi any) any {
	return ((!((lo == nil) && (hi == nil))) && ((lo == nil) || (hi == nil) || (lo <= hi)))
}

// Shift a bounded interval `(lo . hi)` by constant `k`; returns nil (`'top`) if either input bound is `nil`
// (unbounded) or either shifted bound leaves `±2^62`, preventing 64-bit wraparound from leaving a false half-bound.
// local
func xaAirIpaLrShiftRng(r any, k any) any {
	if ((alHead(r) == nil) || (alTail(r) == nil)) {
		return nil
	} else {
		lo0 := (alHead(r) + k)
		hi0 := (alTail(r) + k)
		if ((lo0 >= -4611686018427387904) && (hi0 <= 4611686018427387903)) {
			return alCons(lo0, hi0)
		} else {
			return nil
		}
	}
}

// Intersect two half-bounded intervals `(lo0 . hi0)` and `(lo1 . hi1)`.
// local
func xaAirIpaLrInterRng(v0 any, v1 any) any {
	lo := func() any {
		if (alHead(v0) == nil) {
			return alHead(v1)
		} else if (alHead(v1) == nil) {
			return alHead(v0)
		} else if (alHead(v0) > alHead(v1)) {
			return alHead(v0)
		} else {
			return alHead(v1)
		}
	}()
	hi := func() any {
		if (alTail(v0) == nil) {
			return alTail(v1)
		} else if (alTail(v1) == nil) {
			return alTail(v0)
		} else if (alTail(v0) < alTail(v1)) {
			return alTail(v0)
		} else {
			return alTail(v1)
		}
	}()
	if alTruthy(xaAirIpaLrRngOkP(lo, hi)) {
		return alCons(lo, hi)
	} else {
		return v0
	}
}

// Evaluate an `i64` operand's half-bounded signed interval under `rm` and `addk-m` (`'bot`, `(lo . hi)`, or `'top`).
// local
func xaAirIpaLrI64Rng(op any, rm any, addkM any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(op)
		if (numberp(k) && (!f64p(k))) {
			return alCons(k, k)
		} else {
			return alSym("top")
		}
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(op)
		v0 := alGet(rm, vn)
		ak := func() any { if (addkM == nil) { return nil }; return alGet(addkM, vn) }()
		v1 := func() any {
			if (ak == nil) {
				return nil
			} else {
				br := alGet(rm, alHead(ak))
				if alEq(br, alSym("bot")) {
					return alSym("bot")
				} else if pairp(br) {
					return xaAirIpaLrShiftRng(br, alTail(ak))
				} else {
					return nil
				}
			}
		}()
		if (alEq(v0, alSym("bot")) || alEq(v1, alSym("bot"))) {
			return alSym("bot")
		} else if (pairp(v0) && pairp(v1)) {
			return xaAirIpaLrInterRng(v0, v1)
		} else if pairp(v1) {
			return v1
		} else if pairp(v0) {
			return v0
		} else {
			return alSym("top")
		}
	} else {
		return alSym("top")
	}
}

// Evaluate a `val` fixnum operand's half-bounded untagged integer interval (`'bot`, `(lo . hi)`, or `'top`) under `vrm`.
func xaAirIpaLrValRng(op any, vrm any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		v := alGet(vrm, xaAirVOpArg1(op))
		if alEq(v, alSym("bot")) {
			return alSym("bot")
		} else if pairp(v) {
			return v
		} else {
			return alSym("top")
		}
	} else {
		return alSym("top")
	}
}

// Evaluate a `val` vector operand's exact length lattice value under `lm`.
// local
func xaAirIpaLrValLen(op any, lm any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		v := alGet(lm, xaAirVOpArg1(op))
		if (v == nil) {
			return alSym("bot")
		} else {
			return v
		}
	} else {
		return alSym("bot")
	}
}

// Refine half-bounded interval `rm` along true (`pol=t`) or false (`pol=nil`) branch edge of `(op a b)`.
// Never fabricates a finite bound on an unbounded (`nil`) side except from an explicit comparison bound.
func xaAirIpaLrEdgeRm(ci any, pol any, rm any, addkM any) any {
	if (!pairp(ci)) {
		return rm
	} else {
		op0 := nth(0, ci)
		op := func() any {
			if alTruthy(pol) {
				return op0
			} else if alEqual(op0, "l.lt") {
				return "l.ge"
			} else if alEqual(op0, "l.ge") {
				return "l.lt"
			} else if alEqual(op0, "l.le") {
				return "l.gt"
			} else if alEqual(op0, "l.gt") {
				return "l.le"
			} else if alEqual(op0, "l.eq") {
				return "l.ne"
			} else if alEqual(op0, "l.ne") {
				return "l.eq"
			} else {
				return ""
			}
		}()
		a := nth(1, ci)
		b := nth(2, ci)
		ra := xaAirIpaLrI64Rng(a, rm, addkM)
		rb := xaAirIpaLrI64Rng(b, rm, addkM)
		av := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
		bv := func() any { if alEq(xaAirVOpTag(b), alSym("var")) { return xaAirVOpArg1(b) }; return nil }()
		if (alEqual(op, "") ||
			alEq(ra, alSym("bot")) ||
			alEq(rb, alSym("bot")) ||
			((av == nil) && (bv == nil))) {
			return rm
		} else if ((!(av == nil)) && pairp(rb)) {
			lo0 := func() any { if pairp(ra) { return alHead(ra) }; return nil }()
			hi0 := func() any { if pairp(ra) { return alTail(ra) }; return nil }()
			blo := alHead(rb)
			bhi := alTail(rb)
			nlo := func() any {
				if ((alEqual(op, "l.ge") || alEqual(op, "l.eq")) && (!(blo == nil))) {
					if ((lo0 == nil) || (blo > lo0)) {
						return blo
					} else {
						return lo0
					}
				} else if (alEqual(op, "l.gt") && (!(blo == nil)) && (blo < 4611686018427387903)) {
					tlo := (blo + 1)
					if ((lo0 == nil) || (tlo > lo0)) {
						return tlo
					} else {
						return lo0
					}
				} else if (alEqual(op, "l.ne") &&
					(!(blo == nil)) &&
					(!(bhi == nil)) &&
					(blo == bhi) &&
					(!(lo0 == nil)) &&
					(lo0 == blo)) {
					return (lo0 + 1)
				} else {
					return lo0
				}
			}()
			nhi := func() any {
				if ((alEqual(op, "l.le") || alEqual(op, "l.eq")) && (!(bhi == nil))) {
					if ((hi0 == nil) || (bhi < hi0)) {
						return bhi
					} else {
						return hi0
					}
				} else if (alEqual(op, "l.lt") && (!(bhi == nil)) && (bhi > -4611686018427387904)) {
					thi := (bhi - 1)
					if ((hi0 == nil) || (thi < hi0)) {
						return thi
					} else {
						return hi0
					}
				} else if (alEqual(op, "l.ne") &&
					(!(blo == nil)) &&
					(!(bhi == nil)) &&
					(blo == bhi) &&
					(!(hi0 == nil)) &&
					(hi0 == bhi)) {
					return (hi0 - 1)
				} else {
					return hi0
				}
			}()
			if alTruthy(xaAirIpaLrRngOkP(nlo, nhi)) {
				return alPut(rm, av, alCons(nlo, nhi))
			} else {
				return rm
			}
		} else if ((!(bv == nil)) && pairp(ra)) {
			return xaAirIpaLrEdgeRm(
				[]any{
					func() any {
						if alEqual(op, "l.lt") {
							return "l.gt"
						} else if alEqual(op, "l.le") {
							return "l.ge"
						} else if alEqual(op, "l.gt") {
							return "l.lt"
						} else if alEqual(op, "l.ge") {
							return "l.le"
						} else {
							return op
						}
					}(),
					b,
					a,
				},
				true,
				rm,
				addkM,
			)
		} else {
			return rm
		}
	}
}

// Align finite endpoints of `l.val.bits(fix)` bounds in `rm` to multiples of 8 and propagate back to `vrm`.
// local
func xaAirIpaLrSyncOne(an any, rm any, vbitsM any, vrm any) any {
	v1 := func() any { if (an == nil) { return nil }; return alGet(vbitsM, an) }()
	r1 := func() any { if (v1 == nil) { return nil }; return alGet(rm, an) }()
	if (!((!(v1 == nil)) && pairp(r1))) {
		return alCons(rm, vrm)
	} else {
		lo := func() any { if (alHead(r1) == nil) { return nil }; return xaAirDpSarExact((alHead(r1) + 7), 3) }()
		hi := func() any { if (alTail(r1) == nil) { return nil }; return xaAirDpSarExact(alTail(r1), 3) }()
		if alTruthy(xaAirIpaLrRngOkP(lo, hi)) {
			return alCons(alPut(rm, an, alCons(func() any { if (lo == nil) { return nil }; return (lo * 8) }(), func() any { if (hi == nil) { return nil }; return (hi * 8) }())), alPut(vrm, v1, alCons(lo, hi)))
		} else {
			return alCons(rm, vrm)
		}
	}
}

// Sync both operands of comparison `ci` between `rm` and `vrm`, returning `(rm . vrm)`.
// local
func xaAirIpaLrSyncVrm(ci any, rm any, vbitsM any, vrm any) any {
	if (!pairp(ci)) {
		return alCons(rm, vrm)
	} else {
		a := nth(1, ci)
		b := nth(2, ci)
		an := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
		bn := func() any { if alEq(xaAirVOpTag(b), alSym("var")) { return xaAirVOpArg1(b) }; return nil }()
		p1 := xaAirIpaLrSyncOne(an, rm, vbitsM, vrm)
		return xaAirIpaLrSyncOne(bn, alHead(p1), vbitsM, alTail(p1))
	}
}

// Load block 0 entry params from frozen `(plen-m prng-m)` into `(lm vrm)`; unseen candidate params stay `'top`/`'bot`.
func xaAirIpaLrLoadEntry(nm any, isCand any, ps any, idx int64, plenM any, prngM any, lm any, vrm any) any {
	if (ps == nil) {
		return alCons(lm, vrm)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pfs := xaAirVParamFacts(p)
		k := alCat(nm, ":", alStr(idx))
		lv := func() any { if alTruthy(isCand) { return alGet(plenM, k) }; return nil }()
		rv := func() any { if alTruthy(isCand) { return alGet(prngM, k) }; return nil }()
		lm1 := func() any {
			if (pairp(lv) && alEq(alHead(lv), alSym("len"))) {
				return alPut(lm, pn, lv)
			} else if (alTruthy(isCand) && ((lv == nil) || alEq(lv, alSym("top"))) && alTruthy(xaAirDpVecKindP(pfs))) {
				return alPut(lm, pn, alSym("top"))
			} else if (!(xaAirDpLenIsFact(pfs) == nil)) {
				return alPut(lm, pn, alCons(alSym("len"), xaAirDpLenIsFact(pfs)))
			} else {
				return lm
			}
		}()
		vrm1 := func() any {
			if pairp(rv) {
				return alPut(vrm, pn, rv)
			} else if (alTruthy(isCand) &&
				((rv == nil) || alEq(rv, alSym("bot"))) &&
				alTruthy(xaAirVHasFactP(pfs, "fix"))) {
				return alPut(vrm, pn, alSym("bot"))
			} else if ((!alTruthy(isCand)) && alTruthy(xaAirVHasFactP(pfs, "fix")) && pairp(xaAirOptKbParamRng(pfs))) {
				return alPut(vrm, pn, xaAirOptKbParamRng(pfs))
			} else {
				return vrm
			}
		}()
		return xaAirIpaLrLoadEntry(nm, isCand, alTail(ps), alWrap((idx + 1)), plenM, prngM, lm1, vrm1)
	}
}

// Load non-entry block params from `(blen-m brng-m)`; handler blocks ALWAYS load conservative `'bot`-len / `'top`-range!
func xaAirIpaLrLoadBp(pfx any, isHandler any, ps any, idx int64, blenM any, brngM any, lm any, vrm any) any {
	if (alTruthy(isHandler) || (ps == nil)) {
		return alCons(lm, vrm)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		pfs := xaAirVParamFacts(p)
		k := alCat(pfx, alStr(idx))
		lv := alGet(blenM, k)
		rv := alGet(brngM, k)
		lm1 := func() any {
			if (pairp(lv) && alEq(alHead(lv), alSym("len"))) {
				return alPut(lm, pn, lv)
			} else if (((lv == nil) || alEq(lv, alSym("top"))) && alEqual(pty, "val")) {
				return alPut(lm, pn, alSym("top"))
			} else {
				return lm
			}
		}()
		vrm1 := func() any {
			if pairp(rv) {
				return alPut(vrm, pn, rv)
			} else if (((rv == nil) || alEq(rv, alSym("bot"))) && alEqual(pty, "val")) {
				return alPut(vrm, pn, alSym("bot"))
			} else {
				return vrm
			}
		}()
		return xaAirIpaLrLoadBp(pfx, nil, alTail(ps), alWrap((idx + 1)), blenM, brngM, lm1, vrm1)
	}
}

// Merge one call (`blk-edge-p = nil`) or intra-function block edge (`blk-edge-p = t`) into `(nplen nprng chg)`.
// `self-id` (`x := x`) is ONLY permitted on intra-function block edges (never across distinct functions!).
func xaAirIpaLrMergeCall(tgt any, blkEdgeP any, args any, ps any, idx int64, lm any, vrm any, nplen any, nprng any, widenP any, chg any) any {
	if (ps == nil) {
		return []any{nplen, nprng, chg}
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		pfs := xaAirVParamFacts(p)
		k := alCat(tgt, ":", alStr(idx))
		hasA := pairp(args)
		a := func() any { if alTruthy(hasA) { return alHead(args) }; return nil }()
		selfId := alAnd(
			blkEdgeP,
			func() any {
				return alAnd(
					hasA,
					func() any {
						return (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pn))
					},
				)
			},
		)
		oldL := alGet(nplen, k)
		newL := func() any {
			if alTruthy(selfId) {
				return oldL
			} else if alEqual(pty, "val") {
				return xaAirIpaLrLenMeet(
					oldL,
					func() any { if alTruthy(hasA) { return xaAirIpaLrValLen(a, lm) }; return alSym("bot") }(),
				)
			} else {
				return alSym("bot")
			}
		}()
		lChg := (!(alEqual(oldL, newL)))
		oldR := alGet(nprng, k)
		newR := func() any {
			if alTruthy(selfId) {
				return oldR
			} else if (alEqual(pty, "val") && (alTruthy(blkEdgeP) || alTruthy(xaAirVHasFactP(pfs, "fix")))) {
				return xaAirIpaLrRngJoin(
					oldR,
					func() any { if alTruthy(hasA) { return xaAirIpaLrValRng(a, vrm) }; return alSym("top") }(),
					widenP,
				)
			} else {
				return alSym("top")
			}
		}()
		rChg := (!(alEqual(oldR, newR)))
		return xaAirIpaLrMergeCall(
			tgt,
			blkEdgeP,
			func() any { if alTruthy(hasA) { return alTail(args) }; return nil }(),
			alTail(ps),
			alWrap((idx + 1)),
			lm,
			vrm,
			func() any { if alTruthy(lChg) { return alPut(nplen, k, newL) }; return nplen }(),
			func() any { if alTruthy(rChg) { return alPut(nprng, k, newR) }; return nprng }(),
			widenP,
			alOr(chg, func() any { return alOr(lChg, func() any { return rChg }) }),
		)
	}
}

// Merge call arguments into candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner so any
// later `xa-air-wproof-l-check` demotion cannot invalidate inferred `(len-is K)` or `(range lo hi)` facts.
func xaAirIpaLrMergeSite(tgt any, args any, cands any, lm any, vrm any, nplen any, nprng any, widenP any, chg any) any {
	cfn := alGet(cands, tgt)
	mr1 := func() any { if (cfn == nil) { return []any{nplen, nprng, chg} }; return xaAirIpaLrMergeCall(tgt, nil, args, xaAirFnParams(cfn), 0, lm, vrm, nplen, nprng, widenP, chg) }()
	pt := xaAirWproofPartner(tgt)
	pfn := func() any { if (pt == nil) { return nil }; return alGet(cands, pt) }()
	if (pfn == nil) {
		return mr1
	} else {
		return xaAirIpaLrMergeCall(
			pt,
			nil,
			args,
			xaAirFnParams(pfn),
			0,
			lm,
			vrm,
			nth(0, mr1),
			nth(1, mr1),
			widenP,
			nth(2, mr1),
		)
	}
}

// Transfer instructions in one AIR-L block for `(len-is K)` + `(range lo hi)` IPA.
// local
func xaAirIpaLrInsts(insts any, i int64, n int64, valtbl any, cands any, lpres any, rlenM any, rrngM any, lm any, rm any, vrm any, vbitsM any, addkM any, cmpM any, nplen any, nprng any, widenP any, chg any) any {
	if (i >= n) {
		return []any{lm, rm, vrm, vbitsM, addkM, cmpM, nplen, nprng, chg}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		isCall := ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
		tgt := func() any { if alTruthy(isCall) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		cfn := func() any { if (tgt == nil) { return nil }; return alGet(cands, tgt) }()
		mr := func() any { if (tgt == nil) { return []any{nplen, nprng, chg} }; return xaAirIpaLrMergeSite(tgt, alTail(args), cands, lm, vrm, nplen, nprng, widenP, chg) }()
		lm1 := func() any {
			if (!alTruthy(one)) {
				return lm
			} else if (alEqual(op, "call.rt") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				rtn := alStr(xaAirVOpArg1(alHead(args)))
				if (alTruthy(xaAirIpaLrMakeRtP(rtn)) && pairp(alTail(args))) {
					nr := xaAirIpaLrValRng(nth(1, args), vrm)
					if (pairp(nr) &&
						(!(alHead(nr) == nil)) &&
						(!(alTail(nr) == nil)) &&
						(alHead(nr) == alTail(nr)) &&
						(alHead(nr) >= 0) &&
						(alHead(nr) <= 1048576)) {
						return alPut(lm, d0, alCons(alSym("len"), alHead(nr)))
					} else {
						return lm
					}
				} else if (alTruthy(xaAirIpaLrSetRtP(rtn)) && pairp(alTail(args))) {
					lv := xaAirIpaLrValLen(nth(1, args), lm)
					if (alEq(lv, alSym("top")) || (pairp(lv) && alEq(alHead(lv), alSym("len")))) {
						return alPut(lm, d0, lv)
					} else {
						return lm
					}
				} else {
					return lm
				}
			} else if (alEqual(op, "h.refine") && pairp(args)) {
				lv := xaAirIpaLrValLen(alHead(args), lm)
				if (alEq(lv, alSym("top")) || (pairp(lv) && alEq(alHead(lv), alSym("len")))) {
					return alPut(lm, d0, lv)
				} else {
					return lm
				}
			} else if ((!(tgt == nil)) && alHas(lpres, tgt) && pairp(alTail(args))) {
				lv := xaAirIpaLrValLen(nth(1, args), lm)
				if (alEq(lv, alSym("top")) || (pairp(lv) && alEq(alHead(lv), alSym("len")))) {
					return alPut(lm, d0, lv)
				} else {
					return lm
				}
			} else if (!(cfn == nil)) {
				rl := alGet(rlenM, tgt)
				if ((rl == nil) || alEq(rl, alSym("top"))) {
					return alPut(lm, d0, alSym("top"))
				} else if (pairp(rl) && alEq(alHead(rl), alSym("len"))) {
					return alPut(lm, d0, rl)
				} else {
					return lm
				}
			} else {
				return lm
			}
		}()
		vrm1 := func() any {
			if (!alTruthy(one)) {
				return vrm
			} else if (alEqual(op, "h.const") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-i"))) {
				k := xaAirVOpArg1(alHead(args))
				if (numberp(k) && (!f64p(k)) && (k >= -1152921504606846976) && (k <= 1152921504606846975)) {
					return alPut(vrm, d0, alCons(k, k))
				} else {
					return vrm
				}
			} else if (alEqual(op, "l.fix.word") && pairp(args)) {
				ir := xaAirIpaLrI64Rng(alHead(args), rm, addkM)
				if alEq(ir, alSym("bot")) {
					return alPut(vrm, d0, alSym("bot"))
				} else if pairp(ir) {
					lo := func() any { if (alHead(ir) == nil) { return nil }; return xaAirDpSarExact(alHead(ir), 3) }()
					hi := func() any { if (alTail(ir) == nil) { return nil }; return xaAirDpSarExact(alTail(ir), 3) }()
					lo1 := func() any { if ((!(lo == nil)) && (lo >= -1152921504606846976) && (lo <= 1152921504606846975)) { return lo }; return nil }()
					hi1 := func() any { if ((!(hi == nil)) && (hi >= -1152921504606846976) && (hi <= 1152921504606846975)) { return hi }; return nil }()
					if alTruthy(xaAirIpaLrRngOkP(lo1, hi1)) {
						return alPut(vrm, d0, alCons(lo1, hi1))
					} else {
						return vrm
					}
				} else {
					return vrm
				}
			} else if (alEqual(op, "h.refine") && pairp(args)) {
				vr := xaAirIpaLrValRng(alHead(args), vrm)
				if (alEq(vr, alSym("bot")) || pairp(vr)) {
					return alPut(vrm, d0, vr)
				} else {
					return vrm
				}
			} else if (alEqual(op, "l.select") && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
				vr := xaAirIpaLrRngJoin(xaAirIpaLrValRng(nth(1, args), vrm), xaAirIpaLrValRng(nth(2, args), vrm), nil)
				if (alEq(vr, alSym("bot")) || pairp(vr)) {
					return alPut(vrm, d0, vr)
				} else {
					return vrm
				}
			} else if (!(cfn == nil)) {
				rr := alGet(rrngM, tgt)
				if ((rr == nil) || alEq(rr, alSym("bot"))) {
					return alPut(vrm, d0, alSym("bot"))
				} else if pairp(rr) {
					return alPut(vrm, d0, rr)
				} else {
					return vrm
				}
			} else {
				return vrm
			}
		}()
		vbits1 := func() any {
			if (alTruthy(one) &&
				alEqual(op, "l.val.bits") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alTruthy(xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(alHead(args)), valtbl), "fix"))) {
				return alPut(vbitsM, d0, xaAirVOpArg1(alHead(args)))
			} else {
				return vbitsM
			}
		}()
		addk1 := func() any {
			if (alTruthy(one) &&
				(alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
				pairp(args) &&
				pairp(alTail(args))) {
				a0 := nth(0, args)
				a1 := nth(1, args)
				if (alEq(xaAirVOpTag(a0), alSym("var")) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					numberp(xaAirVOpArg1(a1)) &&
					(!f64p(xaAirVOpArg1(a1)))) {
					k := xaAirVOpArg1(a1)
					return alPut(addkM, d0, alCons(xaAirVOpArg1(a0), func() any { if alEqual(op, "l.add") { return k }; return (0 - k) }()))
				} else if (alEqual(op, "l.add") &&
					alEq(xaAirVOpTag(a1), alSym("var")) &&
					alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					numberp(xaAirVOpArg1(a0)) &&
					(!f64p(xaAirVOpArg1(a0)))) {
					return alPut(addkM, d0, alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0)))
				} else {
					return addkM
				}
			} else {
				return addkM
			}
		}()
		rm1 := func() any {
			if (!alTruthy(one)) {
				return rm
			} else if (alEqual(op, "l.val.bits") && pairp(args)) {
				vr := xaAirIpaLrValRng(alHead(args), vrm1)
				if alEq(vr, alSym("bot")) {
					return alPut(rm, d0, alSym("bot"))
				} else if pairp(vr) {
					lo := func() any { if (alHead(vr) == nil) { return nil }; return (alHead(vr) * 8) }()
					hi := func() any { if (alTail(vr) == nil) { return nil }; return (alTail(vr) * 8) }()
					if alTruthy(xaAirIpaLrRngOkP(lo, hi)) {
						return alPut(rm, d0, alCons(lo, hi))
					} else {
						return rm
					}
				} else {
					return rm
				}
			} else {
				return xaAirIpaLrI64Op(d0, op, args, valtbl, lm1, rm, addkM)
			}
		}()
		cmp1 := func() any {
			if (alTruthy(one) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				(alEqual(op, "l.lt") ||
					alEqual(op, "l.le") ||
					alEqual(op, "l.gt") ||
					alEqual(op, "l.ge") ||
					alEqual(op, "l.eq") ||
					alEqual(op, "l.ne"))) {
				return alPut(cmpM, d0, []any{op, nth(0, args), nth(1, args)})
			} else {
				return cmpM
			}
		}()
		return xaAirIpaLrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			cands,
			lpres,
			rlenM,
			rrngM,
			lm1,
			rm1,
			vrm1,
			vbits1,
			addk1,
			cmp1,
			nth(0, mr),
			nth(1, mr),
			widenP,
			nth(2, mr),
		)
	}
}

// Interval transfer for one `i64`-producing AIR-L instruction (load len, bitops, shifts, add/sub, sext/zext, select).
// local
func xaAirIpaLrI64Op(d0 any, op any, args any, valtbl any, lm1 any, rm any, addkM any) any {
	if (alEqual(op, "l.load") &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, args))), "i64") &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i"))) {
		off := xaAirVOpArg1(nth(2, args))
		if (off == 3) {
			lv := xaAirIpaLrValLen(nth(1, args), lm1)
			if alEq(lv, alSym("top")) {
				return alPut(rm, d0, alSym("bot"))
			} else if (pairp(lv) && alEq(alHead(lv), alSym("len"))) {
				return alPut(rm, d0, alCons(alTail(lv), alTail(lv)))
			} else if alTruthy(xaAirOptLicmVecLenArgsP(args, valtbl)) {
				return alPut(rm, d0, alCons(0, 1152921504606846975))
			} else {
				return rm
			}
		} else if ((off == 6) && alTruthy(xaAirOptLicmVecLenArgsP(args, valtbl))) {
			return alPut(rm, d0, alCons(0, 1152921504606846975))
		} else {
			return rm
		}
	} else if (alEqual(op, "l.ctz") || alEqual(op, "l.clz") || alEqual(op, "l.popcnt")) {
		return alPut(rm, d0, alCons(0, 64))
	} else if (alEqual(op, "l.sext") || alEqual(op, "l.zext")) {
		s := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return nth(1, args) }; return alHead(args) }()
		sty := func() any { if (s == nil) { return "" }; return alStr(xaAirVOpType(s, valtbl)) }()
		sp := alEqual(op, "l.sext")
		if ((!alTruthy(sp)) && alEqual(sty, "b1")) {
			return alPut(rm, d0, alCons(0, 1))
		} else if alEqual(sty, "i8") {
			return alPut(rm, d0, func() any { if alTruthy(sp) { return alCons(-128, 127) }; return alCons(0, 255) }())
		} else if alEqual(sty, "i16") {
			return alPut(rm, d0, func() any { if alTruthy(sp) { return alCons(-32768, 32767) }; return alCons(0, 65535) }())
		} else if alEqual(sty, "i32") {
			return alPut(rm, d0, func() any { if alTruthy(sp) { return alCons(-2147483648, 2147483647) }; return alCons(0, 4294967295) }())
		} else {
			return rm
		}
	} else if (alEqual(op, "l.and") && pairp(args) && pairp(alTail(args))) {
		a0 := nth(0, args)
		a1 := nth(1, args)
		r0 := xaAirIpaLrI64Rng(a0, rm, addkM)
		r1 := xaAirIpaLrI64Rng(a1, rm, addkM)
		k := func() any {
			if (alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a1))) &&
				(xaAirVOpArg1(a1) >= 0)) {
				return xaAirVOpArg1(a1)
			} else if (alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a0))) &&
				(xaAirVOpArg1(a0) >= 0)) {
				return xaAirVOpArg1(a0)
			} else {
				return nil
			}
		}()
		nn0 := (pairp(r0) && (!(alHead(r0) == nil)) && (alHead(r0) >= 0))
		nn1 := (pairp(r1) && (!(alHead(r1) == nil)) && (alHead(r1) >= 0))
		nhi := func() any {
			if ((!(k == nil)) && alTruthy(nn0) && (!(alTail(r0) == nil))) {
				if (alTail(r0) < k) {
					return alTail(r0)
				} else {
					return k
				}
			} else if ((!(k == nil)) && alTruthy(nn1) && (!(alTail(r1) == nil))) {
				if (alTail(r1) < k) {
					return alTail(r1)
				} else {
					return k
				}
			} else if (!(k == nil)) {
				return k
			} else if (alTruthy(nn0) && (!(alTail(r0) == nil))) {
				return alTail(r0)
			} else if (alTruthy(nn1) && (!(alTail(r1) == nil))) {
				return alTail(r1)
			} else {
				return nil
			}
		}()
		if ((!(nhi == nil)) || alTruthy(nn0) || alTruthy(nn1)) {
			return alPut(rm, d0, alCons(0, nhi))
		} else {
			return rm
		}
	} else if (alEqual(op, "l.sar") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		alTruthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1, args))))) {
		ra := xaAirIpaLrI64Rng(nth(0, args), rm, addkM)
		k := xaAirOptKbShcount(xaAirVOpArg1(nth(1, args)))
		if alEq(ra, alSym("bot")) {
			return alPut(rm, d0, alSym("bot"))
		} else if pairp(ra) {
			lo0 := func() any { if (alHead(ra) == nil) { return nil }; return xaAirDpSarExact(alHead(ra), k) }()
			hi0 := func() any { if (alTail(ra) == nil) { return nil }; return xaAirDpSarExact(alTail(ra), k) }()
			if alTruthy(xaAirIpaLrRngOkP(lo0, hi0)) {
				return alPut(rm, d0, alCons(lo0, hi0))
			} else {
				return rm
			}
		} else {
			return rm
		}
	} else if (alEqual(op, "l.shl") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		(xaAirVOpArg1(nth(1, args)) == 3)) {
		ra := xaAirIpaLrI64Rng(nth(0, args), rm, addkM)
		if alEq(ra, alSym("bot")) {
			return alPut(rm, d0, alSym("bot"))
		} else if (pairp(ra) && (!(alHead(ra) == nil)) && (!(alTail(ra) == nil))) {
			lo0 := (alHead(ra) * 8)
			hi0 := (alTail(ra) * 8)
			if ((lo0 >= -9223372036854775808) && (hi0 <= 9223372036854775807)) {
				return alPut(rm, d0, alCons(lo0, hi0))
			} else {
				return rm
			}
		} else {
			return rm
		}
	} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && pairp(args) && pairp(alTail(args))) {
		ra := xaAirIpaLrI64Rng(nth(0, args), rm, addkM)
		rb := xaAirIpaLrI64Rng(nth(1, args), rm, addkM)
		if (alEq(ra, alSym("bot")) || alEq(rb, alSym("bot"))) {
			return alPut(rm, d0, alSym("bot"))
		} else if (pairp(ra) &&
			pairp(rb) &&
			(!(alHead(ra) == nil)) &&
			(!(alTail(ra) == nil)) &&
			(!(alHead(rb) == nil)) &&
			(!(alTail(rb) == nil))) {
			subP := alEqual(op, "l.sub")
			lo0 := func() any { if alTruthy(subP) { return (alHead(ra) - alTail(rb)) }; return (alHead(ra) + alHead(rb)) }()
			hi0 := func() any { if alTruthy(subP) { return (alTail(ra) - alHead(rb)) }; return (alTail(ra) + alTail(rb)) }()
			if ((lo0 >= -9223372036854775808) && (hi0 <= 9223372036854775807)) {
				return alPut(rm, d0, alCons(lo0, hi0))
			} else {
				return rm
			}
		} else {
			return rm
		}
	} else if (alEqual(op, "l.select") && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
		r := xaAirIpaLrRngJoin(
			xaAirIpaLrI64Rng(nth(1, args), rm, addkM),
			xaAirIpaLrI64Rng(nth(2, args), rm, addkM),
			nil,
		)
		if (alEq(r, alSym("bot")) || pairp(r)) {
			return alPut(rm, d0, r)
		} else {
			return rm
		}
	} else {
		return rm
	}
}

// Merge outgoing edge args into block-entry maps `(nplen nprng blen brng)` and per-block predecessor state `pred-st`.
// Back-edges to block 0 (entry-block loop headers!) merge into `nplen`/`nprng` so entry params soundly include loop values.
// local
func xaAirIpaLrPushEdge(nm any, tref any, blkidx any, blks any, lm any, rm any, vrm any, vbitsM any, addkM any, nplen any, nprng any, blen any, brng any, predSt any, widenP any, chg any) any {
	tbn := alStr(xaAirVOpArg1(tref))
	tbi := alGet(blkidx, tbn)
	targs := nth(2, tref)
	if (tbi == nil) {
		return []any{nplen, nprng, blen, brng, predSt, chg}
	} else if (tbi == 0) {
		bps := xaAirBlkParams(alVecRef(blks, 0))
		mr := xaAirIpaLrMergeCall(nm, true, targs, bps, 0, lm, vrm, nplen, nprng, widenP, chg)
		return []any{nth(0, mr), nth(1, mr), blen, brng, alPut(predSt, 0, alSym("multi")), nth(2, mr)}
	} else {
		tblk := alVecRef(blks, tbi)
		bps := xaAirBlkParams(tblk)
		mr := func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(tblk), "handler")) { return []any{blen, brng, chg} }; return xaAirIpaLrMergeCall(alCat(nm, ":", tbn), true, targs, bps, 0, lm, vrm, blen, brng, widenP, chg) }()
		ps1 := func() any {
			old := alGet(predSt, tbi)
			if (old == nil) {
				return alPut(predSt, tbi, []any{lm, rm, vrm, vbitsM, addkM})
			} else {
				return alPut(predSt, tbi, alSym("multi"))
			}
		}()
		return []any{nplen, nprng, nth(0, mr), nth(1, mr), ps1, nth(2, mr)}
	}
}

// Push all switch target edges in `ops` into `(nplen nprng blen brng pred-st chg)`.
// local
func xaAirIpaLrPushSw(nm any, ops any, blkidx any, blks any, lm any, rm any, vrm any, vbitsM any, addkM any, nplen any, nprng any, blen any, brng any, predSt any, widenP any, chg any) any {
	if (ops == nil) {
		return []any{nplen, nprng, blen, brng, predSt, chg}
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			e := xaAirIpaLrPushEdge(
				nm,
				op,
				blkidx,
				blks,
				lm,
				rm,
				vrm,
				vbitsM,
				addkM,
				nplen,
				nprng,
				blen,
				brng,
				predSt,
				widenP,
				chg,
			)
			return xaAirIpaLrPushSw(
				nm,
				alTail(ops),
				blkidx,
				blks,
				lm,
				rm,
				vrm,
				vbitsM,
				addkM,
				nth(0, e),
				nth(1, e),
				nth(2, e),
				nth(3, e),
				nth(4, e),
				widenP,
				nth(5, e),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirIpaLrPushSw(
				nm,
				alCons(nth(2, op), alTail(ops)),
				blkidx,
				blks,
				lm,
				rm,
				vrm,
				vbitsM,
				addkM,
				nplen,
				nprng,
				blen,
				brng,
				predSt,
				widenP,
				chg,
			)
		} else {
			return xaAirIpaLrPushSw(
				nm,
				alTail(ops),
				blkidx,
				blks,
				lm,
				rm,
				vrm,
				vbitsM,
				addkM,
				nplen,
				nprng,
				blen,
				brng,
				predSt,
				widenP,
				chg,
			)
		}
	}
}

// Mark any target block `tbi` with `rpo-pos(b) >= rpo-pos(tbi)` as a back-edge target in `be-m`.
// local
func xaAirIpaLrBeOps(ops any, bPos int64, blkidx any, rpoPos any, beM any) any {
	if (ops == nil) {
		return beM
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			tbi := alGet(blkidx, alStr(xaAirVOpArg1(op)))
			tpos := func() any { if (tbi == nil) { return nil }; return alGet(rpoPos, tbi) }()
			return xaAirIpaLrBeOps(
				alTail(ops),
				bPos,
				blkidx,
				rpoPos,
				func() any { if ((!(tpos == nil)) && (bPos >= tpos)) { return alPut(beM, tbi, true) }; return beM }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirIpaLrBeOps(alCons(nth(2, op), alTail(ops)), bPos, blkidx, rpoPos, beM)
		} else {
			return xaAirIpaLrBeOps(alTail(ops), bPos, blkidx, rpoPos, beM)
		}
	}
}

// Collect exact set of back-edge target block IDs in `blks` from RPO numbering (never trusting `loop-header` attrs).
// local
func xaAirIpaLrBeScan(rpo any, blks any, blkidx any, rpoPos any, beM any) any {
	if (rpo == nil) {
		return beM
	} else {
		b := alHead(rpo)
		tm := xaAirBlkTerm(alVecRef(blks, b))
		bpos := alGet(rpoPos, b)
		return xaAirIpaLrBeScan(
			alTail(rpo),
			blks,
			blkidx,
			rpoPos,
			func() any { if ((tm == nil) || (bpos == nil)) { return beM }; return xaAirIpaLrBeOps(xaAirTermArgs(tm), bpos, blkidx, rpoPos, beM) }(),
		)
	}
}

// Transfer one AIR-L function in RPO during one IPA round (inheriting strict-dominator exit state at joins).
// `pi = (rpo idom be-m inst-tgts)`; back-edge targets load frozen `blen`/`brng`, and handler/`inst-tgts` blocks stay top/bot.
// local
func xaAirIpaLrFnRpo(fn any, rpo any, pi any, cands any, lpres any, plen any, rlen any, blen any, prng any, brng any, rrng any, predSt any, exitSt any, nplen any, nrlen any, nblen any, nprng any, nbrng any, nrrng any, widenP any, chg any) any {
	if (rpo == nil) {
		return []any{nplen, nrlen, nblen, nprng, nbrng, nrrng, chg}
	} else {
		b := alHead(rpo)
		nm := alStr(xaAirFnName(fn))
		blks := xaAirFnBlocks(fn)
		blk := alVecRef(blks, b)
		blkidx := xaAirFnBlkidx(fn)
		idom := nth(1, pi)
		beM := nth(2, pi)
		instTgts := nth(3, pi)
		bn := alStr(xaAirBlkName(blk))
		pst0 := alGet(predSt, b)
		isBe := alHas(beM, b)
		isHnd := alOr(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), func() any { return alHas(instTgts, bn) })
		pst := func() any {
			if alTruthy(isHnd) {
				return nil
			} else if ((!alTruthy(isBe)) && pairp(pst0)) {
				return pst0
			} else if (b > 0) {
				d := alGet(idom, b)
				if (d == nil) {
					return nil
				} else {
					return alGet(exitSt, d)
				}
			} else {
				return nil
			}
		}()
		lm0 := func() any { if pairp(pst) { return nth(0, pst) }; return map[any]any{} }()
		rm0 := func() any { if pairp(pst) { return nth(1, pst) }; return map[any]any{} }()
		vrm0 := func() any { if pairp(pst) { return nth(2, pst) }; return map[any]any{} }()
		vb0 := func() any { if pairp(pst) { return nth(3, pst) }; return map[any]any{} }()
		ak0 := func() any { if pairp(pst) { return nth(4, pst) }; return map[any]any{} }()
		bpr := func() any {
			if (b == 0) {
				return xaAirIpaLrLoadEntry(
					nm,
					(alHas(cands, nm) && (!alTruthy(isHnd))),
					xaAirBlkParams(blk),
					0,
					plen,
					prng,
					lm0,
					vrm0,
				)
			} else if alTruthy(isBe) {
				return xaAirIpaLrLoadBp(
					alCat(nm, ":", alCat(bn, ":")),
					isHnd,
					xaAirBlkParams(blk),
					0,
					blen,
					brng,
					lm0,
					vrm0,
				)
			} else {
				return xaAirIpaLrLoadBp(
					alCat(nm, ":", alCat(bn, ":")),
					isHnd,
					xaAirBlkParams(blk),
					0,
					nblen,
					nbrng,
					lm0,
					vrm0,
				)
			}
		}()
		insts := xaAirBlkInsts(blk)
		ir := xaAirIpaLrInsts(
			insts,
			0,
			alLen(insts),
			xaAirFnValtbl(fn),
			cands,
			lpres,
			rlen,
			rrng,
			alHead(bpr),
			rm0,
			alTail(bpr),
			vb0,
			ak0,
			map[any]any{},
			nplen,
			nprng,
			widenP,
			chg,
		)
		lm1 := nth(0, ir)
		rm1 := nth(1, ir)
		vrm1 := nth(2, ir)
		vb1 := nth(3, ir)
		ak1 := nth(4, ir)
		cm1 := nth(5, ir)
		np1 := nth(6, ir)
		npr1 := nth(7, ir)
		ch1 := nth(8, ir)
		ex1 := alPut(exitSt, b, []any{lm1, rm1, vrm1, vb1, ak1})
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (alEqual(top, "br") && pairp(targs) && pairp(alTail(targs)) && pairp(alTail(alTail(targs)))) {
			cop := nth(0, targs)
			ci := func() any { if alEq(xaAirVOpTag(cop), alSym("var")) { return alGet(cm1, xaAirVOpArg1(cop)) }; return nil }()
			pt := xaAirIpaLrSyncVrm(ci, xaAirIpaLrEdgeRm(ci, true, rm1, ak1), vb1, vrm1)
			pf := xaAirIpaLrSyncVrm(ci, xaAirIpaLrEdgeRm(ci, nil, rm1, ak1), vb1, vrm1)
			e1 := xaAirIpaLrPushEdge(
				nm,
				nth(1, targs),
				blkidx,
				blks,
				lm1,
				alHead(pt),
				alTail(pt),
				vb1,
				ak1,
				np1,
				npr1,
				nblen,
				nbrng,
				predSt,
				widenP,
				ch1,
			)
			e2 := xaAirIpaLrPushEdge(
				nm,
				nth(2, targs),
				blkidx,
				blks,
				lm1,
				alHead(pf),
				alTail(pf),
				vb1,
				ak1,
				nth(0, e1),
				nth(1, e1),
				nth(2, e1),
				nth(3, e1),
				nth(4, e1),
				widenP,
				nth(5, e1),
			)
			return xaAirIpaLrFnRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				lpres,
				plen,
				rlen,
				blen,
				prng,
				brng,
				rrng,
				nth(4, e2),
				ex1,
				nth(0, e2),
				nrlen,
				nth(2, e2),
				nth(1, e2),
				nth(3, e2),
				nrrng,
				widenP,
				nth(5, e2),
			)
		} else if (alEqual(top, "jump") && pairp(targs)) {
			e1 := xaAirIpaLrPushEdge(
				nm,
				alHead(targs),
				blkidx,
				blks,
				lm1,
				rm1,
				vrm1,
				vb1,
				ak1,
				np1,
				npr1,
				nblen,
				nbrng,
				predSt,
				widenP,
				ch1,
			)
			return xaAirIpaLrFnRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				lpres,
				plen,
				rlen,
				blen,
				prng,
				brng,
				rrng,
				nth(4, e1),
				ex1,
				nth(0, e1),
				nrlen,
				nth(2, e1),
				nth(1, e1),
				nth(3, e1),
				nrrng,
				widenP,
				nth(5, e1),
			)
		} else if alEqual(top, "switch") {
			e1 := xaAirIpaLrPushSw(
				nm,
				targs,
				blkidx,
				blks,
				lm1,
				rm1,
				vrm1,
				vb1,
				ak1,
				np1,
				npr1,
				nblen,
				nbrng,
				predSt,
				widenP,
				ch1,
			)
			return xaAirIpaLrFnRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				lpres,
				plen,
				rlen,
				blen,
				prng,
				brng,
				rrng,
				nth(4, e1),
				ex1,
				nth(0, e1),
				nrlen,
				nth(2, e1),
				nth(1, e1),
				nth(3, e1),
				nrrng,
				widenP,
				nth(5, e1),
			)
		} else if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
			pairp(targs) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
			tgt := alStr(xaAirVOpArg1(alHead(targs)))
			cfn := alGet(cands, tgt)
			mr := xaAirIpaLrMergeSite(tgt, alTail(targs), cands, lm1, vrm1, np1, npr1, widenP, ch1)
			oldRl := alGet(nrlen, nm)
			newRl := func() any {
				if alHas(cands, nm) {
					return xaAirIpaLrLenMeet(
						oldRl,
						func() any { if (cfn == nil) { return alSym("bot") }; return alGet(rlen, tgt) }(),
					)
				} else {
					return alSym("bot")
				}
			}()
			rlChg := (alHas(cands, nm) && (!(alEqual(oldRl, newRl))))
			oldRr := alGet(nrrng, nm)
			trr := func() any {
				if (cfn == nil) {
					return alSym("top")
				} else {
					v := alGet(rrng, tgt)
					if (v == nil) {
						return alSym("bot")
					} else {
						return v
					}
				}
			}()
			newRr := func() any { if alHas(cands, nm) { return xaAirIpaLrRngJoin(oldRr, trr, widenP) }; return alSym("top") }()
			rrChg := (alHas(cands, nm) && (!(alEqual(oldRr, newRr))))
			return xaAirIpaLrFnRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				lpres,
				plen,
				rlen,
				blen,
				prng,
				brng,
				rrng,
				predSt,
				ex1,
				nth(0, mr),
				func() any { if alTruthy(rlChg) { return alPut(nrlen, nm, newRl) }; return nrlen }(),
				nblen,
				nth(1, mr),
				nbrng,
				func() any { if alTruthy(rrChg) { return alPut(nrrng, nm, newRr) }; return nrrng }(),
				widenP,
				alOr(nth(2, mr), func() any { return alOr(rlChg, func() any { return rrChg }) }),
			)
		} else if alEqual(top, "ret") {
			oldRl := alGet(nrlen, nm)
			retL := func() any { if (pairp(targs) && (alTail(targs) == nil)) { return xaAirIpaLrValLen(alHead(targs), lm1) }; return alSym("bot") }()
			newRl := func() any { if alHas(cands, nm) { return xaAirIpaLrLenMeet(oldRl, retL) }; return alSym("bot") }()
			rlChg := (alHas(cands, nm) && (!(alEqual(oldRl, newRl))))
			oldRr := alGet(nrrng, nm)
			retR := func() any { if (pairp(targs) && (alTail(targs) == nil)) { return xaAirIpaLrValRng(alHead(targs), vrm1) }; return alSym("top") }()
			newRr := func() any { if alHas(cands, nm) { return xaAirIpaLrRngJoin(oldRr, retR, widenP) }; return alSym("top") }()
			rrChg := (alHas(cands, nm) && (!(alEqual(oldRr, newRr))))
			return xaAirIpaLrFnRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				lpres,
				plen,
				rlen,
				blen,
				prng,
				brng,
				rrng,
				predSt,
				ex1,
				np1,
				func() any { if alTruthy(rlChg) { return alPut(nrlen, nm, newRl) }; return nrlen }(),
				nblen,
				npr1,
				nbrng,
				func() any { if alTruthy(rrChg) { return alPut(nrrng, nm, newRr) }; return nrrng }(),
				widenP,
				alOr(ch1, func() any { return alOr(rlChg, func() any { return rrChg }) }),
			)
		} else {
			oldRl := alGet(nrlen, nm)
			badR := (alHas(cands, nm) &&
				(!(alEqual(top, "trap") || alEqual(top, "unreachable") || alEqual(top, ""))))
			rlChg := alAnd(badR, func() any { return (!(alEq(oldRl, alSym("bot")))) })
			oldRr := alGet(nrrng, nm)
			rrChg := alAnd(badR, func() any { return (!(alEq(oldRr, alSym("top")))) })
			return xaAirIpaLrFnRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				lpres,
				plen,
				rlen,
				blen,
				prng,
				brng,
				rrng,
				predSt,
				ex1,
				np1,
				func() any { if alTruthy(rlChg) { return alPut(nrlen, nm, alSym("bot")) }; return nrlen }(),
				nblen,
				npr1,
				nbrng,
				func() any { if alTruthy(rrChg) { return alPut(nrrng, nm, alSym("top")) }; return nrrng }(),
				widenP,
				alOr(ch1, func() any { return alOr(rlChg, func() any { return rrChg }) }),
			)
		}
	}
}

// Build map `fn-name -> (list rpo idom be-m inst-tgts)` once before the AIR-L IPA fixpoint loop.
// Functions with non-handler `h.case` targets include all body-referenced blocks in `rpo` with empty conservative `idom`.
// Compute `(fn-name . (list rpo idom be-m inst-tgts))` for one function (pure, order-independent).
// local
func xaAirIpaLrPriOne(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	blkidx := xaAirFnBlkidx(fn)
	if (nb == 0) {
		return nil
	} else {
		it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
		hasIt := (alLen(it) > 0)
		nm := alStr(xaAirFnName(fn))
		if (nb == 1) {
			rpo := []any{0}
			rpos := alPut(map[any]any{}, 0, 0)
			return alCons(nm, []any{
				rpo,
				alPut(map[any]any{}, 0, 0),
				xaAirIpaLrBeScan(rpo, blks, blkidx, rpos, map[any]any{}),
				it,
			})
		} else if (alTruthy(hasIt) && (!(alTruthy(xaAirOptHasHandlerP(blks, 0, nb))))) {
			rpo := alHead(xaAirOptBlksRpoOpt(blks, blkidx, true))
			rpos := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			return alCons(nm, []any{rpo, map[any]any{}, xaAirIpaLrBeScan(rpo, blks, blkidx, rpos, map[any]any{}), it})
		} else {
			pri := xaAirOptBlksPri(blks, blkidx)
			rpo := nth(1, pri)
			rpos := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			return alCons(nm, []any{rpo, nth(2, pri), xaAirIpaLrBeScan(rpo, blks, blkidx, rpos, map[any]any{}), it})
		}
	}
}

// local
func xaAirIpaLrPrisPut(v []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		p := alVecRef(v, i)
		return xaAirIpaLrPrisPut(
			v,
			alWrap((i + 1)),
			n,
			func() any { if (p == nil) { return acc }; return alPut(acc, alHead(p), alTail(p)) }(),
		)
	}
}

func xaAirIpaLrPris(fns any, acc any) any {
	if ((alLen(acc) == 0) && (xaListLen(fns) >= 8)) {
		rv := pmapVec(xaAirIpaLrPriOne, xaAirListToVec(fns))
		return xaAirIpaLrPrisPut(rv, 0, alLen(rv), map[any]any{})
	} else if (fns == nil) {
		return acc
	} else {
		p := xaAirIpaLrPriOne(alHead(fns))
		return xaAirIpaLrPris(
			alTail(fns),
			func() any { if (p == nil) { return acc }; return alPut(acc, alHead(p), alTail(p)) }(),
		)
	}
}

// True when no function name in `fns` contains `:` (guarantees first-`:` prefix slicing in `xa-air-ipa-lr-slice-by-fn` is injective).
// local
func xaAirIpaLrNoColonFnsP(fns any) bool {
	if (fns == nil) {
		return true
	} else if (stringFind(alStr(xaAirFnName(alHead(fns))), ":", 0) >= 0) {
		return nil
	} else {
		return xaAirIpaLrNoColonFnsP(alTail(fns))
	}
}

// Group `nm:bn:idx -> v` entries of `bm` by function-name prefix `nm` (before first `:`) in O(|bm|) once per round,
// so each parallel `xa-air-ipa-lr-round-one` worker receives its exact seeded `nblen`/`nbrng` slice (100% sequential parity).
// local
func xaAirIpaLrSliceByFn(bm any) any {
	if (alLen(bm) == 0) {
		return map[any]any{}
	} else {
		return alMapFold(func(acc any, k any, v any) any {
			s := func() any { if stringp(k) { return k }; return alStr(k) }()
			p := stringFind(s, ":", 0)
			if (p < 0) {
				return acc
			} else {
				fnm := alSub(s, 0, p)
				old := alGet(acc, fnm)
				return alPut(acc, fnm, alPut(func() any { if (old == nil) { return map[any]any{} }; return old }(), k, v))
			}
		}, map[any]any{}, bm)
	}
}

// Merge one worker's delta length/range maps into `(nplen nrlen nblen nprng nbrng nrrng chg)` deterministically.
// local
func xaAirIpaLrMergeLenM(dm any, acc any, chg any) any {
	return alMapFold(func(st any, k any, v any) any {
		m := alHead(st)
		old := alGet(m, k)
		nv := xaAirIpaLrLenMeet(old, v)
		if alEqual(old, nv) {
			return st
		} else {
			return alCons(alPut(m, k, nv), true)
		}
	}, alCons(acc, chg), dm)
}

// local
func xaAirIpaLrMergeRngM(dm any, acc any, widenP any, chg any) any {
	return alMapFold(func(st any, k any, v any) any {
		m := alHead(st)
		old := alGet(m, k)
		nv := xaAirIpaLrRngJoin(old, v, widenP)
		if alEqual(old, nv) {
			return st
		} else {
			return alCons(alPut(m, k, nv), true)
		}
	}, alCons(acc, chg), dm)
}

// local
func xaAirIpaLrRoundOne(t0 any) any {
	fn := nth(0, t0)
	sh := nth(1, t0)
	nm := alStr(xaAirFnName(fn))
	pi := alGet(nth(0, sh), nm)
	if (pi == nil) {
		return nil
	} else {
		bl0 := func() any {
			m := alGet(nth(10, sh), nm)
			if (m == nil) {
				return map[any]any{}
			} else {
				return m
			}
		}()
		br0 := func() any {
			m := alGet(nth(11, sh), nm)
			if (m == nil) {
				return map[any]any{}
			} else {
				return m
			}
		}()
		return xaAirIpaLrFnRpo(
			fn,
			nth(0, pi),
			pi,
			nth(1, sh),
			nth(2, sh),
			nth(3, sh),
			nth(4, sh),
			nth(5, sh),
			nth(6, sh),
			nth(7, sh),
			nth(8, sh),
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			bl0,
			map[any]any{},
			br0,
			map[any]any{},
			nth(9, sh),
			nil,
		)
	}
}

// local
func xaAirIpaLrRoundMk(fns any, sh any, acc any) any {
	if (fns == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirIpaLrRoundMk(alTail(fns), sh, alCons([]any{alHead(fns), sh}, acc))
	}
}

// local
func xaAirIpaLrRoundMerge(rv []any, i int64, n int64, nplen any, nrlen any, nblen any, nprng any, nbrng any, nrrng any, widenP any, chg any) any {
	if (i >= n) {
		return []any{nplen, nrlen, nblen, nprng, nbrng, nrrng, chg}
	} else {
		r := alVecRef(rv, i)
		if (r == nil) {
			return xaAirIpaLrRoundMerge(
				rv,
				alWrap((i + 1)),
				n,
				nplen,
				nrlen,
				nblen,
				nprng,
				nbrng,
				nrrng,
				widenP,
				chg,
			)
		} else {
			p1 := xaAirIpaLrMergeLenM(nth(0, r), nplen, chg)
			p2 := xaAirIpaLrMergeLenM(nth(1, r), nrlen, alTail(p1))
			p3 := xaAirIpaLrMergeLenM(nth(2, r), nblen, alTail(p2))
			p4 := xaAirIpaLrMergeRngM(nth(3, r), nprng, widenP, alTail(p3))
			p5 := xaAirIpaLrMergeRngM(nth(4, r), nbrng, widenP, alTail(p4))
			p6 := xaAirIpaLrMergeRngM(nth(5, r), nrrng, widenP, alTail(p5))
			return xaAirIpaLrRoundMerge(
				rv,
				alWrap((i + 1)),
				n,
				alHead(p1),
				alHead(p2),
				alHead(p3),
				alHead(p4),
				alHead(p5),
				alHead(p6),
				widenP,
				alTail(p6),
			)
		}
	}
}

// Sequential fallback loop for `xa-air-ipa-lr-round` (used on widening rounds, < 8 fns, or colon-bearing fn names).
// local
func xaAirIpaLrRoundSeq(fns any, pris any, cands any, lpres any, plen any, rlen any, blen any, prng any, brng any, rrng any, nplen any, nrlen any, nblen any, nprng any, nbrng any, nrrng any, widenP any, chg any) any {
	if (fns == nil) {
		return []any{nplen, nrlen, nblen, nprng, nbrng, nrrng, chg}
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		pi := alGet(pris, nm)
		r := func() any {
			if (pi == nil) {
				return []any{nplen, nrlen, nblen, nprng, nbrng, nrrng, chg}
			} else {
				return xaAirIpaLrFnRpo(
					fn,
					nth(0, pi),
					pi,
					cands,
					lpres,
					plen,
					rlen,
					blen,
					prng,
					brng,
					rrng,
					map[any]any{},
					map[any]any{},
					nplen,
					nrlen,
					nblen,
					nprng,
					nbrng,
					nrrng,
					widenP,
					chg,
				)
			}
		}()
		return xaAirIpaLrRoundSeq(
			alTail(fns),
			pris,
			cands,
			lpres,
			plen,
			rlen,
			blen,
			prng,
			brng,
			rrng,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
			nth(4, r),
			nth(5, r),
			widenP,
			nth(6, r),
		)
	}
}

// One synchronous IPA round over all module functions (exact parallel `pmap-vec` for `not widen-p` rounds >= 8 fns
// with colon-free function names, pre-slicing `nblen`/`nbrng` per function for 100% sequential parity).
func xaAirIpaLrRound(fns any, pris any, cands any, lpres any, plen any, rlen any, blen any, prng any, brng any, rrng any, nplen any, nrlen any, nblen any, nprng any, nbrng any, nrrng any, widenP any, chg any) any {
	if ((!alTruthy(widenP)) && (xaListLen(fns) >= 8) && alTruthy(xaAirIpaLrNoColonFnsP(fns))) {
		blBy := xaAirIpaLrSliceByFn(nblen)
		brBy := xaAirIpaLrSliceByFn(nbrng)
		sh := []any{pris, cands, lpres, plen, rlen, blen, prng, brng, rrng, nil, blBy, brBy}
		rv := pmapVec(xaAirIpaLrRoundOne, xaAirIpaLrRoundMk(fns, sh, nil))
		return xaAirIpaLrRoundMerge(rv, 0, alLen(rv), nplen, nrlen, nblen, nprng, nbrng, nrrng, nil, chg)
	} else {
		return xaAirIpaLrRoundSeq(
			fns,
			pris,
			cands,
			lpres,
			plen,
			rlen,
			blen,
			prng,
			brng,
			rrng,
			nplen,
			nrlen,
			nblen,
			nprng,
			nbrng,
			nrrng,
			widenP,
			chg,
		)
	}
}

// Unordered `map-fold` Cousot narrowing intersection (exact equivalent of `xa-air-ipa-lr-narrow-inter`, zero `map-keys`).
// local
func xaAirIpaLrNarrowInterFold(mOld any, mNew any) any {
	return alMapFold(func(out any, k any, ov any) any {
		if (out == nil) {
			return nil
		} else {
			nv := alGet(mNew, k)
			if ((ov == nil) || alEq(ov, alSym("bot"))) {
				return out
			} else if ((nv == nil) || alEq(nv, alSym("bot")) || alEq(nv, alSym("top"))) {
				return alPut(out, k, ov)
			} else if alEq(ov, alSym("top")) {
				return alPut(out, k, nv)
			} else if (pairp(ov) && pairp(nv)) {
				lo := func() any {
					if (alHead(ov) == nil) {
						return alHead(nv)
					} else if (alHead(nv) == nil) {
						return alHead(ov)
					} else if (alHead(nv) > alHead(ov)) {
						return alHead(nv)
					} else {
						return alHead(ov)
					}
				}()
				hi := func() any {
					if (alTail(ov) == nil) {
						return alTail(nv)
					} else if (alTail(nv) == nil) {
						return alTail(ov)
					} else if (alTail(nv) < alTail(ov)) {
						return alTail(nv)
					} else {
						return alTail(ov)
					}
				}()
				if alTruthy(xaAirIpaLrRngOkP(lo, hi)) {
					return alPut(out, k, alCons(lo, hi))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}, map[any]any{}, mOld)
}

// Sound Cousot narrowing loop (`rem` steps) `X_{k+1} = X_k ∩ F(X_k)` from verified post-fixpoint `X_0`.
func xaAirIpaLrNarrow(fns any, pris any, cands any, lpres any, plen any, rlen any, blen any, prng any, brng any, rrng any, rem int64) any {
	if (rem <= 0) {
		return []any{plen, rlen, blen, prng, brng, rrng}
	} else {
		nr := xaAirIpaLrRound(
			fns,
			pris,
			cands,
			lpres,
			plen,
			rlen,
			blen,
			prng,
			brng,
			rrng,
			plen,
			rlen,
			blen,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nil,
		)
		pr1 := xaAirIpaLrNarrowInterFold(prng, nth(3, nr))
		br1 := func() any { if (pr1 == nil) { return nil }; return xaAirIpaLrNarrowInterFold(brng, nth(4, nr)) }()
		rr1 := func() any { if (br1 == nil) { return nil }; return xaAirIpaLrNarrowInterFold(rrng, nth(5, nr)) }()
		if ((pr1 == nil) || (br1 == nil) || (rr1 == nil)) {
			return []any{plen, rlen, blen, map[any]any{}, map[any]any{}, map[any]any{}}
		} else if (alEqual(pr1, prng) && alEqual(br1, brng) && alEqual(rr1, rrng)) {
			return []any{plen, rlen, blen, pr1, br1, rr1}
		} else {
			return xaAirIpaLrNarrow(fns, pris, cands, lpres, plen, rlen, blen, pr1, br1, rr1, alWrap((rem - 1)))
		}
	}
}

// Iterate AIR-L IPA fixpoint (exact rounds 0..11, directional widening 12..35, then 8 Cousot narrowing steps).
// local
func xaAirIpaLrFixpoint(fns any, pris any, cands any, lpres any, plen any, rlen any, blen any, prng any, brng any, rrng any, rnd int64) any {
	if (rnd >= 36) {
		return nil
	} else {
		widenP := (rnd >= 12)
		r := xaAirIpaLrRound(
			fns,
			pris,
			cands,
			lpres,
			plen,
			rlen,
			blen,
			prng,
			brng,
			rrng,
			plen,
			rlen,
			blen,
			prng,
			brng,
			rrng,
			widenP,
			nil,
		)
		if alTruthy(nth(6, r)) {
			return xaAirIpaLrFixpoint(
				fns,
				pris,
				cands,
				lpres,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
				nth(4, r),
				nth(5, r),
				alWrap((rnd + 1)),
			)
		} else {
			return xaAirIpaLrNarrow(
				fns,
				pris,
				cands,
				lpres,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
				nth(4, r),
				nth(5, r),
				8,
			)
		}
	}
}

// Check whether length maps `(plen rlen blen)` stabilized between two rounds.
// local
func xaAirIpaLrLenOnlyFp(fns any, pris any, cands any, lpres any, plen any, rlen any, blen any, rnd int64) any {
	if (rnd >= 18) {
		return nil
	} else {
		r := xaAirIpaLrRound(
			fns,
			pris,
			cands,
			lpres,
			plen,
			rlen,
			blen,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			plen,
			rlen,
			blen,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			true,
			nil,
		)
		if (alEqual(plen, nth(0, r)) && alEqual(rlen, nth(1, r)) && alEqual(blen, nth(2, r))) {
			return []any{nth(0, r), nth(1, r), nth(2, r), map[any]any{}, map[any]any{}, map[any]any{}}
		} else {
			return xaAirIpaLrLenOnlyFp(fns, pris, cands, lpres, nth(0, r), nth(1, r), nth(2, r), alWrap((rnd + 1)))
		}
	}
}

// Replace or insert `(range lo hi)` in fact list `fs`, returning `(fs1 . chg)` only if strictly tighter.
// local
func xaAirIpaLrAddRng(fs any, lo any, hi any) any {
	old := xaAirOptKbParamRng(fs)
	if (pairp(old) && (alHead(old) >= lo) && (alTail(old) <= hi)) {
		return alCons(fs, nil)
	} else {
		nlo := func() any { if pairp(old) { return func() any { if (lo > alHead(old)) { return lo }; return alHead(old) }() }; return lo }()
		nhi := func() any { if pairp(old) { return func() any { if (hi < alTail(old)) { return hi }; return alTail(old) }() }; return hi }()
		if (nlo > nhi) {
			return alCons(fs, nil)
		} else {
			return alCons(alCons([]any{"range", nlo, nhi}, xaAirIpaLrDropRng(fs, nil)), true)
		}
	}
}

// Remove existing `(range ...)` facts from `fs`.
func xaAirIpaLrDropRng(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(fs)) && alEqual(alStr(alHead(alHead(fs))), "range")) {
		return xaAirIpaLrDropRng(alTail(fs), acc)
	} else {
		return xaAirIpaLrDropRng(alTail(fs), alCons(alHead(fs), acc))
	}
}

// Stamp converged `(len-is K)` and `(range lo hi)` onto param list `ps` under `key-pfx`.
func xaAirIpaLrStampPs(ps any, keyPfx any, idx int64, lenM any, rngM any, acc any, chg any) any {
	if (ps == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(ps)
		k := alCat(keyPfx, ":", alStr(idx))
		fs0 := xaAirVParamFacts(p)
		lv := alGet(lenM, k)
		addL := alAnd(
			pairp(lv),
			func() any {
				return alAnd(
					alEq(alHead(lv), alSym("len")),
					func() any {
						return alAnd(xaAirDpVecKindP(fs0), func() any { return (xaAirDpLenIsFact(fs0) == nil) })
					},
				)
			},
		)
		fs1 := func() any { if alTruthy(addL) { return alCons([]any{"len-is", alTail(lv)}, fs0) }; return fs0 }()
		rv := alGet(rngM, k)
		rr := func() any {
			if (pairp(rv) && alTruthy(xaAirVHasFactP(fs1, "fix"))) {
				rlo := func() any { if (alHead(rv) == nil) { return -1152921504606846976 }; return alHead(rv) }()
				rhi := func() any { if (alTail(rv) == nil) { return 1152921504606846975 }; return alTail(rv) }()
				if ((rlo <= rhi) && ((rlo > -1152921504606846976) || (rhi < 1152921504606846975))) {
					return xaAirIpaLrAddRng(fs1, rlo, rhi)
				} else {
					return alCons(fs1, nil)
				}
			} else {
				return alCons(fs1, nil)
			}
		}()
		pchg := alOr(addL, func() any { return alTail(rr) })
		return xaAirIpaLrStampPs(
			alTail(ps),
			keyPfx,
			alWrap((idx + 1)),
			lenM,
			rngM,
			alCons(func() any { if alTruthy(pchg) { return []any{xaAirVParamName(p), xaAirVParamType(p), alHead(rr)} }; return p }(), acc),
			alOr(chg, func() any { return pchg }),
		)
	}
}

// Stamp converged facts onto non-entry, non-handler, non-`inst-tgts` blocks (params + call-result lengths/ranges) of `fn`.
func xaAirIpaLrStampBlks(nm any, blks any, b int64, nb int64, isCand any, instTgts any, rlen any, rrng any, blen any, brng any, edits any) any {
	if (b >= nb) {
		return edits
	} else {
		blk := alVecRef(blks, b)
		bn := alStr(xaAirBlkName(blk))
		bps := xaAirBlkParams(blk)
		bpR := func() any {
			if ((!alTruthy(isCand)) ||
				(bps == nil) ||
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
				alHas(instTgts, bn)) {
				return alCons(bps, nil)
			} else {
				return xaAirIpaLrStampPs(bps, alCat(nm, ":", bn), 0, blen, brng, nil, nil)
			}
		}()
		insts := xaAirBlkInsts(blk)
		ir := xaAirIpaLrStampInsts(insts, 0, alLen(insts), rlen, rrng, nil, nil)
		return xaAirIpaLrStampBlks(
			nm,
			blks,
			alWrap((b + 1)),
			nb,
			isCand,
			instTgts,
			rlen,
			rrng,
			blen,
			brng,
			func() any { if (alTruthy(alTail(bpR)) || alTruthy(alTail(ir))) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), alHead(bpR), alHead(ir), xaAirBlkTerm(blk), xaAirBlkAttrs(blk))) }; return edits }(),
		)
	}
}

// Stamp converged facts onto entry/loop params and call-result lengths/ranges, applying `rel-m` `len-sub` seeds via `dom-prop`.
// Apply inferred IPA facts to one function (pure, order-preserving `pmap-vec` worker for >= 8 fns).
// local
func xaAirIpaLrApplyOne(t0 any) any {
	fn := alHead(t0)
	sh := alTail(t0)
	pris := nth(0, sh)
	cands := nth(1, sh)
	plen := nth(2, sh)
	rlen := nth(3, sh)
	blen := nth(4, sh)
	prng := nth(5, sh)
	brng := nth(6, sh)
	rrng := nth(7, sh)
	relM := nth(8, sh)
	nm := alStr(xaAirFnName(fn))
	isCand := alHas(cands, nm)
	pi := alGet(pris, nm)
	instTgts := func() any { if pairp(pi) { return nth(3, pi) }; return map[any]any{} }()
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if (nb == 0) {
		return fn
	} else {
		b0 := alVecRef(blks, 0)
		b0Ok := alAnd(isCand, func() any { return (!(alHas(instTgts, alStr(xaAirBlkName(b0))))) })
		rseed := func() any { if alTruthy(b0Ok) { return xaAirIpaLsubSeedPs(nm, xaAirBlkParams(b0), 0, xaAirBlkParams(b0), relM, nil, map[any]any{}) }; return map[any]any{} }()
		hasRel := (alLen(rseed) > 0)
		fpR := func() any { if alTruthy(b0Ok) { return xaAirIpaLrStampPs(xaAirFnParams(fn), nm, 0, plen, prng, nil, nil) }; return alCons(xaAirFnParams(fn), nil) }()
		bpR := func() any { if alTruthy(b0Ok) { return xaAirIpaLrStampPs(xaAirBlkParams(b0), nm, 0, plen, prng, nil, nil) }; return alCons(xaAirBlkParams(b0), nil) }()
		i0 := xaAirBlkInsts(b0)
		ir0 := xaAirIpaLrStampInsts(i0, 0, alLen(i0), rlen, rrng, nil, nil)
		ed0 := func() any { if (alTruthy(alTail(bpR)) || alTruthy(alTail(ir0))) { return alPut(map[any]any{}, 0, xaAirMkBlk(0, xaAirBlkName(b0), alHead(bpR), alHead(ir0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0))) }; return map[any]any{} }()
		edits := xaAirIpaLrStampBlks(nm, blks, 1, nb, isCand, instTgts, rlen, rrng, blen, brng, ed0)
		if ((!alTruthy(alTail(fpR))) && (alLen(edits) == 0) && (!alTruthy(hasRel))) {
			return fn
		} else {
			nblks := func() any { if (alLen(edits) == 0) { return blks }; return xaAirOptHMergeBlks(blks, 0, nb, edits, nil) }()
			fn1 := func() any {
				if ((!alTruthy(alTail(fpR))) && (alLen(edits) == 0)) {
					return fn
				} else {
					return xaAirOptRebuildFn(
						xaAirMkFn(
							xaAirFnName(fn),
							alHead(fpR),
							xaAirFnRets(fn),
							xaAirFnEffects(fn),
							xaAirFnCaps(fn),
							nblks,
							map[any]any{},
							nil,
							map[any]any{},
							xaAirFnAttrs(fn),
						),
						nblks,
					)
				}
			}()
			fn1r := func() any { if alTruthy(hasRel) { return xaAirOptLDomPropCoreRel(fn1, rseed) }; return fn1 }()
			if (alEq(fn1r, fn) && (!alTruthy(alTail(fpR))) && (alLen(edits) == 0)) {
				return fn
			} else {
				return xaAirOptUnboxTagIvFn(xaAirOptDropDeadBpFn(xaAirOptLicmFn(xaAirOptLFnPre(fn1r))))
			}
		}
	}
}

// local
func xaAirIpaLrApplyFns(fns any, pris any, cands any, plen any, rlen any, blen any, prng any, brng any, rrng any, relM any, acc any) any {
	sh := []any{pris, cands, plen, rlen, blen, prng, brng, rrng, relM}
	if ((acc == nil) && (xaListLen(fns) >= 8)) {
		return xaBeX64VecToList(pmapVec(xaAirIpaLrApplyOne, xaAirOptParMkTasks(fns, sh, nil)))
	} else if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirIpaLrApplyFns(
			alTail(fns),
			pris,
			cands,
			plen,
			rlen,
			blen,
			prng,
			brng,
			rrng,
			relM,
			alCons(xaAirIpaLrApplyOne(alCons(alHead(fns), sh)), acc),
		)
	}
}

// Whole-module AIR-L IPA pass inferring exact `(len-is K)`, `(range lo hi)`, and relational `len(s) - K` bounds.
func xaAirIpaLenRangeLMod(fns any, modData any) any {
	if (fns == nil) {
		return fns
	} else {
		sc := xaAirIpa2ScanFns(fns, xaAirIpa2ScanData(modData, map[any]any{}), map[any]any{})
		cands := xaAirIpa2BuildCands(fns, alHead(sc), alTail(sc), map[any]any{})
		if (alLen(cands) == 0) {
			return fns
		} else {
			pris := xaAirIpaLrPris(fns, map[any]any{})
			lpres := xaAirIpaLrLpres(fns, pris, map[any]any{})
			fxp0 := xaAirIpaLrFixpoint(
				fns,
				pris,
				cands,
				lpres,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				0,
			)
			fxp := func() any { if (fxp0 == nil) { return xaAirIpaLrLenOnlyFp(fns, pris, cands, lpres, map[any]any{}, map[any]any{}, map[any]any{}, 0) }; return fxp0 }()
			relM := xaAirIpaLsubMod(fns, pris, cands)
			if ((fxp == nil) && (alLen(relM) == 0)) {
				return fns
			} else {
				return xaAirIpaLrApplyFns(
					fns,
					pris,
					cands,
					func() any { if (fxp == nil) { return map[any]any{} }; return nth(0, fxp) }(),
					func() any { if (fxp == nil) { return map[any]any{} }; return nth(1, fxp) }(),
					func() any { if (fxp == nil) { return map[any]any{} }; return nth(2, fxp) }(),
					func() any { if (fxp == nil) { return map[any]any{} }; return nth(3, fxp) }(),
					func() any { if (fxp == nil) { return map[any]any{} }; return nth(4, fxp) }(),
					func() any { if (fxp == nil) { return map[any]any{} }; return nth(5, fxp) }(),
					relM,
					nil,
				)
			}
		}
	}
}

// ---- 5. Callee-Clean x86-64 `"sv-nomv"` Promotion ----
// Audited single-value, non-closure runtime entries guaranteed never to write a non-zero `gs:[224]` MV marker.
// Excludes all closure/HOF/JIT/try/parallel/unwind/MV entries (`rt_call_clo*`, `rt_apply*`, `rt_b_apply`,
// `rt_b_funcall`, `rt_b_xa_*`, `rt_b_map_fold`, `rt_b_pvec_fold`, `rt_b_pmap*`, `rt_b_pfold*`, `rt_ffi_f64_dot_norm_ptr`,
// `rt_unwind_return`, `rt_tail_guard`, `rt_w2s_*`, `rt_w2p_*`, `rt_pool_*`, `rt_acr_*`).
// local
func xaAirIpaSvnmRtSet(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaAirIpaSvnmRtSet(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// O(1) membership map of audited single-value non-closure runtime entries (built once per module pass).
func xaAirIpaSvnmX64RtMap() any {
	return xaAirIpaSvnmRtSet(
		[]any{
			"rt_prim_oob",
			"rt_prim_oob_val",
			"rt_err_i32_rng",
			"rt_err_u8_rng",
			"rt_err_type",
			"rt_err_type_val",
			"rt_err_pair",
			"rt_err_pair_val",
			"rt_err_not_num",
			"rt_err_not_num_val",
			"rt_err_not_str",
			"rt_err_not_str_val",
			"rt_err_not_vec",
			"rt_err_arity",
			"rt_err_notfn",
			"rt_err_i64_val",
			"rt_err_len_type",
			"rt_err_str_big",
			"rt_div_zero",
			"rt_sb_stack_err",
			"rt_sb_cap_err",
			"rt_b_error",
			"rt_fatal_str",
			"rt_rem_slot",
			"rt_alloc",
			"rt_alloc_slow",
			"rt_alloc_clo",
			"rt_cons_slow",
			"rt_str_alloc",
			"rt_str_alloc_slow",
			"rt_vec_slow",
			"rt_f64_box",
			"rt_i64_to_val",
			"rt_val_to_i64",
			"rt_val_to_raw_i64",
			"rt_try_unbox_i64",
			"rt_w1d_vec_writable",
			"rt_w1d_in_nursery",
			"rt_arena_enter",
			"rt_arena_exit",
			"rt_b_car",
			"rt_b_cdr",
			"rt_b_list",
			"rt_b_length",
			"rt_b_len",
			"rt_b_nth",
			"rt_b_elt",
			"rt_b_append",
			"rt_b_member",
			"rt_b_assoc",
			"rt_b_vec",
			"rt_b_vec_len",
			"rt_b_vec_set",
			"rt_fbip_vec_set",
			"rt_b_list_to_vec",
			"rt_b_put",
			"rt_b_make_map",
			"rt_b_map_has",
			"rt_b_map_del",
			"rt_b_map_keys",
			"rt_b_map_len",
			"rt_fbip_map_put",
			"rt_b_string_length",
			"rt_b_string_append",
			"rt_b_string_join",
			"rt_b_string_ref",
			"rt_b_char_code",
			"rt_b_char_code_at",
			"rt_b_string_downcase",
			"rt_b_string_eq_at",
			"rt_b_string_find",
			"rt_b_symbol_to_string",
			"rt_b_string_to_symbol",
			"rt_b_number_to_string",
			"rt_b_string_to_number",
			"rt_b_int",
			"rt_b_str",
			"rt_b_sym",
			"rt_b_f64",
			"rt_b_format_sexp",
			"rt_b_format_program",
			"rt_b_parse_lisp",
			"rt_b_print",
			"rt_b_print_str",
			"rt_b_print_err",
			"rt_b_print_err_str",
			"rt_b_write_stdout",
			"rt_b_read_file",
			"rt_b_write_file",
			"rt_b_read_line",
			"rt_b_bytes_write_file",
			"rt_b_write_elf_raw",
			"rt_b_sys_time_ns",
			"rt_b_sys_wall_seconds",
			"rt_b_sys_argv",
			"rt_b_cli_args",
			"rt_b_sys_stat",
			"rt_b_sys_exec",
			"rt_b_add",
			"rt_b_sub",
			"rt_b_mul",
			"rt_b_lt",
			"rt_b_gt",
			"rt_b_le",
			"rt_b_ge",
			"rt_b_num_eq",
			"rt_b_numberp",
			"rt_b_null",
			"rt_b_not",
			"rt_b_pairp",
			"rt_b_symbolp",
			"rt_b_stringp",
			"rt_b_functionp",
			"rt_b_vecp",
			"rt_b_eq",
			"rt_b_fx_add",
			"rt_b_fx_sub",
			"rt_b_fx_mul",
			"rt_b_fx_div",
			"rt_b_fx_mod",
			"rt_b_fx_lt",
			"rt_b_fx_gt",
			"rt_b_fx_le",
			"rt_b_fx_ge",
			"rt_b_fx_eq",
			"rt_b_fxand",
			"rt_b_fxor",
			"rt_b_fxxor",
			"rt_b_fxshl",
			"rt_b_fxshr",
			"rt_b_fxmulhi",
			"rt_b_i64_vec_make",
			"rt_b_i64_vec_len",
			"rt_b_i64_vec_ref",
			"rt_b_i64_vec_set",
			"rt_fbip_i64_vec_set",
			"rt_b_i32_vec_make",
			"rt_b_i32_vec_len",
			"rt_b_i32_vec_ref",
			"rt_b_i32_vec_set",
			"rt_fbip_i32_vec_set",
			"rt_b_u8_vec_make",
			"rt_b_u8_vec_len",
			"rt_b_u8_vec_ref",
			"rt_b_u8_vec_set",
			"rt_fbip_u8_vec_set",
			"rt_b_u8_vec_copy",
			"rt_fbip_u8_vec_copy",
			"rt_b_f64_vec_make",
			"rt_b_f64_vec_len",
			"rt_b_f64_vec_ref",
			"rt_b_f64_vec_set",
			"rt_fbip_f64_vec_set",
			"rt_b_f32_vec_make",
			"rt_b_f32_vec_len",
			"rt_b_f32_vec_ref",
			"rt_b_f32_vec_set",
			"rt_fbip_f32_vec_set",
			"rt_b_strbuf_make",
			"rt_b_strbuf_push",
			"rt_b_strbuf_push_byte",
			"rt_b_strbuf_finish",
			"rt_fbip_strbuf_push",
			"rt_fbip_strbuf_push_byte",
			"rt_b_bytes_len",
			"rt_b_bytes_byte",
			"rt_b_bytes_concat",
			"rt_b_bytes_u32",
			"rt_b_bytes_u64",
			"rt_b_bytes_from_str",
			"rt_b_bytes_to_str",
			"rt_b_bytes_sub",
			"rt_b_pvec_make",
			"rt_b_pvec_len",
			"rt_b_pvec_get",
			"rt_b_pvec_set",
			"rt_b_pvec_push",
			"rt_b_slice_len",
			"rt_b_slice_ref",
			"rt_b_slice_to_string",
		},
		map[any]any{},
	)
}

// Strict O(1) allowlist check for runtime entries proven single-value and `gs:[224]`-neutral.
// local
func xaAirIpaSvnmX64RtOkP(rtn any, rtM any) any {
	return alOr(xaBeX64PeepRtSvP(rtn), func() any { return alHas(rtM, rtn) })
}

// Record callee `tgt` and, for a W13-C worker symbol, its checked fallback partner in `deps`.
// local
func xaAirIpaSvnmAddDep(tgt any, deps any) any {
	pt := xaAirWproofPartner(tgt)
	if (pt == nil) {
		return alCons(tgt, deps)
	} else {
		return alCons(pt, alCons(tgt, deps))
	}
}

// Strict positive allowlist for instructions guaranteed never to dirty `gs:[224]`:
// non-TLS/non-syscall `l.*`, SIMD `v.*`, `h.const`, `h.refine`, direct `call`/`call.u`, and audited `call.rt`.
// local
func xaAirIpaSvnmX64Insts(insts any, i int64, n int64, rtM any, deps any) any {
	if (alEq(deps, alSym("bad")) || (i >= n)) {
		return deps
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call") || alEqual(op, "call.u")) {
			if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				return xaAirIpaSvnmX64Insts(
					insts,
					alWrap((i + 1)),
					n,
					rtM,
					xaAirIpaSvnmAddDep(alStr(xaAirVOpArg1(alHead(args))), deps),
				)
			} else {
				return alSym("bad")
			}
		} else if alEqual(op, "call.rt") {
			rtn := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
			if ((!(rtn == nil)) && alTruthy(xaAirIpaSvnmX64RtOkP(rtn, rtM))) {
				return xaAirIpaSvnmX64Insts(insts, alWrap((i + 1)), n, rtM, deps)
			} else {
				return alSym("bad")
			}
		} else if (alEqual(op, "h.const") ||
			alEqual(op, "h.refine") ||
			alTruthy(stringEqAt(op, 0, "v.")) ||
			alTruthy(func() any {
				info := xaAirOpInfo(op)
				return ((!(info == nil)) &&
					alEqual(nth(0, info), "l") &&
					(!(alEqual(op, "l.tc.store"))) &&
					(!(alEqual(op, "l.sys"))) &&
					(!(alEqual(op, "l.arena.exit"))))
			}())) {
			return xaAirIpaSvnmX64Insts(insts, alWrap((i + 1)), n, rtM, deps)
		} else {
			return alSym("bad")
		}
	}
}

// Strict positive allowlist for blocks/terminators guaranteed never to dirty `gs:[224]`.
// local
func xaAirIpaSvnmX64Blks(blks any, b int64, nb int64, rawMvP any, rtM any, deps any) any {
	if (alEq(deps, alSym("bad")) || (b >= nb)) {
		return deps
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		d1 := func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) { return alSym("bad") }; return xaAirIpaSvnmX64Insts(insts, 0, alLen(insts), rtM, deps) }()
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		d2 := func() any {
			if alEq(d1, alSym("bad")) {
				return alSym("bad")
			} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) {
				if (pairp(targs) && alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
					return xaAirIpaSvnmAddDep(alStr(xaAirVOpArg1(alHead(targs))), d1)
				} else {
					return alSym("bad")
				}
			} else if (alEqual(top, "ret") &&
				(xaListLen(targs) <= func() any { if alTruthy(rawMvP) { return 4 }; return 1 }())) {
				return d1
			} else if (alEqual(top, "jump") ||
				alEqual(top, "br") ||
				alEqual(top, "switch") ||
				alEqual(top, "trap") ||
				alEqual(top, "unreachable")) {
				return d1
			} else {
				return alSym("bad")
			}
		}()
		return xaAirIpaSvnmX64Blks(blks, alWrap((b + 1)), nb, rawMvP, rtM, d2)
	}
}

// Seed `(clean-m deps-al)` for all non-empty single-value (or `raw-mv` `<= 4` ret) functions whose direct body cannot dirty `gs:[224]`.
// local
func xaAirIpaSvnmX64Seed(fns any, rtM any, cleanM any, depsAl any) any {
	if (fns == nil) {
		return alCons(cleanM, depsAl)
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		attrs := xaAirFnAttrs(fn)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		rawMvP := xaAirVHasAttrP(attrs, "raw-mv")
		svP := alAnd(
			(nb > 0),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasAttrP(attrs, "var-results")))),
					func() any {
						return func() any { if alTruthy(rawMvP) { return (xaListLen(xaAirFnRets(fn)) <= 4) }; return (xaListLen(xaAirFnRets(fn)) <= 1) }()
					},
				)
			},
		)
		ds := func() any { if alTruthy(svP) { return xaAirIpaSvnmX64Blks(blks, 0, nb, rawMvP, rtM, nil) }; return alSym("bad") }()
		if alEq(ds, alSym("bad")) {
			return xaAirIpaSvnmX64Seed(alTail(fns), rtM, cleanM, depsAl)
		} else {
			return xaAirIpaSvnmX64Seed(
				alTail(fns),
				rtM,
				alPut(cleanM, nm, true),
				func() any { if (ds == nil) { return depsAl }; return alCons(alCons(nm, ds), depsAl) }(),
			)
		}
	}
}

// GFP prune of callee-clean functions that cannot leave a non-zero `gs:[224]` MV marker.
// local
func xaAirIpaSvnmX64Prune(al any, cleanM any, keep any, chg any) any {
	if (al == nil) {
		if alTruthy(chg) {
			return xaAirIpaSvnmX64Prune(keep, cleanM, nil, nil)
		} else {
			return cleanM
		}
	} else {
		nm := alHead(alHead(al))
		ds := alTail(alHead(al))
		if (!(alHas(cleanM, nm))) {
			return xaAirIpaSvnmX64Prune(alTail(al), cleanM, keep, chg)
		} else if alTruthy(xaAirPwfRoCsInP(ds, cleanM)) {
			return xaAirIpaSvnmX64Prune(alTail(al), cleanM, alCons(alHead(al), keep), chg)
		} else {
			return xaAirIpaSvnmX64Prune(alTail(al), alDel(cleanM, nm), keep, true)
		}
	}
}

// Promote `"sv-nomv-a64"` functions into x86-64 `"sv-nomv"` `ok-m` when every transitive callee is single-value
// clean (so the function can never leave a non-zero `gs:[224]` marker and has zero MV callers).
func xaAirIpaSvnmX64Clean(fns any, a64M any, okM any) any {
	return xaAirIpaSvnmX64Merge(mapKeys(a64M), xaAirIpaSvnmX64CleanMap(fns), okM)
}

// Add every key of `a64-m` present in `clean-m` into `ok-m`.
// local
func xaAirIpaSvnmX64Merge(ks any, cleanM any, okM any) any {
	if (ks == nil) {
		return okM
	} else {
		k := alHead(ks)
		return xaAirIpaSvnmX64Merge(
			alTail(ks),
			cleanM,
			func() any { if alHas(cleanM, k) { return alPut(okM, k, true) }; return okM }(),
		)
	}
}

// Replace `"sv-nomv-a64"` with `"sv-nomv"` in `attrs`.
// local
func xaAirIpaSvnmUpgradeAttrs(attrs any, acc any) any {
	if (attrs == nil) {
		return alCons("sv-nomv", reverse(acc))
	} else if alEqual(alHead(attrs), "sv-nomv-a64") {
		return xaAirIpaSvnmUpgradeAttrs(alTail(attrs), acc)
	} else {
		return xaAirIpaSvnmUpgradeAttrs(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Compute the greatest-fixpoint map of functions whose transitive call graph never writes a non-zero `gs:[224]`.
func xaAirIpaSvnmX64CleanMap(fns any) any {
	sd := xaAirIpaSvnmX64Seed(fns, xaAirIpaSvnmX64RtMap(), map[any]any{}, nil)
	return xaAirIpaSvnmX64Prune(alTail(sd), alHead(sd), nil, nil)
}

// Post-PTW pass upgrading `"sv-nomv-a64"` functions (incl. freshly expanded `nogc` `__pwf` twins) to `"sv-nomv"`
// once their transitive call graph is proven single-value clean.
func xaAirIpaSvnmPromoteX64(fns any) any {
	return xaAirIpaSvnmPromoteLoop(fns, xaAirIpaSvnmX64CleanMap(fns), nil)
}

// Upgrade each `"sv-nomv-a64"` function proven single-value clean in `clean-m` to `"sv-nomv"`.
// local
func xaAirIpaSvnmPromoteLoop(fns any, cleanM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		attrs := xaAirFnAttrs(fn)
		upP := alAnd(
			alHas(cleanM, nm),
			func() any {
				return alAnd(
					xaAirVHasAttrP(attrs, "sv-nomv-a64"),
					func() any {
						return (!(alTruthy(xaAirVHasAttrP(attrs, "sv-nomv"))))
					},
				)
			},
		)
		return xaAirIpaSvnmPromoteLoop(
			alTail(fns),
			cleanM,
			alCons(func() any {
				if alTruthy(upP) {
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						xaAirFnBlocks(fn),
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						xaAirIpaSvnmUpgradeAttrs(attrs, nil),
					)
				} else {
					return fn
				}
			}(), acc),
		)
	}
}

// Re-runs strength reduction, jump threading, and CFG/param simplification up to `rem` rounds on `-O2` functions
// after `sc` merges single-pred blocks and exposes new local constant folds (such as `l.val.bits (h.const ...)`).
func xaAirOptLScSrCascade(blks any, blkidx any, valtbl any, rr any, hasHnd any, hasHcase any, chg any, rem any) any {
	if ((rem <= 0) || (alLen(blks) <= 1)) {
		return []any{blks, blkidx, chg, rr}
	} else {
		vr0 := xaAirOptRebuildVtLoop(blks, 0, alLen(blks), map[any]any{}, nil, 0)
		vt0 := func() any { if (vr0 == nil) { return valtbl }; return nth(0, vr0) }()
		sr := xaAirOptLSrWithRpoOpt(blks, vt0, blkidx, hasHnd)
		srBlks := nth(0, sr)
		srChg := nth(1, sr)
		if (!alTruthy(srChg)) {
			return []any{blks, blkidx, chg, rr}
		} else {
			tr := xaAirOptLJumpThreadCoreOpt(srBlks, hasHcase)
			sc := xaAirOptLSimpCfgCore(
				alHead(tr),
				blks,
				blkidx,
				vt0,
				nil,
				alOr(hasHnd, func() any { return hasHcase }),
				hasHcase,
			)
			scBlks := nth(0, sc)
			scBi := nth(1, sc)
			scChg := nth(2, sc)
			scRr := nth(3, sc)
			if (alTruthy(alTail(tr)) || alTruthy(scChg)) {
				return xaAirOptLScSrCascade(scBlks, scBi, vt0, scRr, hasHnd, hasHcase, true, alWrap((rem - 1)))
			} else {
				return []any{scBlks, scBi, true, scRr}
			}
		}
	}
}

// Collects vars consumed outside `(l.eq|l.ne X 0)` (car) and outside `(l.and X 7)` (cdr) across all blocks.
func xaAirR2u64TqBlks(blocks []any, b int64, nb int64, zq any, aq any) any {
	if (b >= nb) {
		return alCons(zq, aq)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r := xaAirR2u64TqIs(iv, 0, alLen(iv), zq, aq)
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		return xaAirR2u64TqBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirDbpMarkOps(ta, alHead(r)),
			xaAirDbpMarkOps(ta, alTail(r)),
		)
	}
}

// Instruction loop for `xa-air-r2u64-tq-blks`.
// local
func xaAirR2u64TqIs(iv []any, i int64, n int64, zq any, aq any) any {
	if (i >= n) {
		return alCons(zq, aq)
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		two := (xaListLen(as) == 2)
		zt := alAnd(
			two,
			func() any {
				return ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
					(alEqual(nth(0, as), []any{alSym("imm-i"), 0}) || alEqual(nth(1, as), []any{alSym("imm-i"), 0})))
			},
		)
		at := alAnd(
			two,
			func() any {
				return (alEqual(op, "l.and") &&
					(alEqual(nth(0, as), []any{alSym("imm-i"), 7}) || alEqual(nth(1, as), []any{alSym("imm-i"), 7})))
			},
		)
		return xaAirR2u64TqIs(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(zt) { return zq }; return xaAirDbpMarkOps(as, zq) }(),
			func() any { if alTruthy(at) { return aq }; return xaAirDbpMarkOps(as, aq) }(),
		)
	}
}

// Marks web operands bad when a guard's tag word (or two-var `l.or`) feeds anything but a fixnum test.
func xaAirR2u64GdBad(ks any, m any, defM any, vbM any, wM any, tq any, two int64, badM any) any {
	if (ks == nil) {
		return badM
	} else {
		g := alGet(m, alHead(ks))
		andv := xaAirR2u64DefBin(defM, nth(0, g), "l.eq", []any{alSym("imm-i"), 0})
		orv := func() any { if (two == 1) { return nth(1, g) }; return nil }()
		ok := ((!(andv == nil)) &&
			(!(alHas(alHead(tq), andv))) &&
			((orv == nil) || (!(alHas(alTail(tq), orv)))))
		vs := func() any { if (two == 1) { return []any{nth(4, g), nth(5, g)} }; return []any{alGet(vbM, nth(5, g))} }()
		return xaAirR2u64GdBad(
			alTail(ks),
			m,
			defM,
			vbM,
			wM,
			tq,
			two,
			func() any { if alTruthy(ok) { return badM }; return xaAirR2u64GdMark(vs, wM, badM) }(),
		)
	}
}

// Puts every web member name of `vs` into `bad-m`.
// local
func xaAirR2u64GdMark(vs any, wM any, badM any) any {
	if (vs == nil) {
		return badM
	} else if ((!pairp(alHead(vs))) && (!(alHead(vs) == nil)) && alHas(wM, alHead(vs))) {
		return xaAirR2u64GdMark(alTail(vs), wM, alPut(badM, alHead(vs), true))
	} else {
		return xaAirR2u64GdMark(alTail(vs), wM, badM)
	}
}

// Canonical operand for arm equivalence: an `h.const` fixnum var becomes its immediate.
// local
func xaAirR2u64Cq(op any, hcM any) any {
	if (alEq(xaAirVOpTag(op), alSym("var")) && alHas(hcM, xaAirVOpArg1(op))) {
		return []any{alSym("imm-i"), alGet(hcM, xaAirVOpArg1(op))}
	} else {
		return op
	}
}

// True when operand `op` is `(var vn)`.
// local
func xaAirR2u64Isv(op any, vn any) any {
	return ((!(vn == nil)) && alEq(xaAirVOpTag(op), alSym("var")) && alEqual(xaAirVOpArg1(op), vn))
}

// Reversed `(dst a b)` selects of arm `iv` on condition `cv`, or 'bad when the arm holds unexpected ops or >1 store/call
// (`mode`: 0=fast cmp, 1=slow cmp, 2=fast vec-set, 3=slow vec-set).
// local
func xaAirR2u64ArmSels(iv []any, i int64, n int64, cv any, stv any, mode int64, seen any, hcM any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		na := xaListLen(as)
		rn := func() any { if (pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(as))) }; return "" }()
		if ((mode < 2) &&
			(!(d0 == nil)) &&
			alEqual(op, "l.select") &&
			(na == 3) &&
			alTruthy(xaAirR2u64Isv(nth(0, as), cv))) {
			return xaAirR2u64ArmSels(
				iv,
				alWrap((i + 1)),
				n,
				cv,
				stv,
				mode,
				seen,
				hcM,
				alCons([]any{d0, xaAirR2u64Cq(nth(1, as), hcM), xaAirR2u64Cq(nth(2, as), hcM)}, acc),
			)
		} else if ((!(d0 == nil)) && alTruthy(xaAirR2u64PureOpP(op))) {
			return xaAirR2u64ArmSels(iv, alWrap((i + 1)), n, cv, stv, mode, seen, hcM, acc)
		} else if ((mode == 2) &&
			(!alTruthy(seen)) &&
			(alEqual(op, "l.storex") || alEqual(op, "l.store")) &&
			(na > 0) &&
			alTruthy(xaAirR2u64Isv(nth(alWrap((na - 1)), as), stv))) {
			return xaAirR2u64ArmSels(iv, alWrap((i + 1)), n, cv, stv, mode, true, hcM, acc)
		} else if ((!alTruthy(seen)) &&
			(!(d0 == nil)) &&
			alEqual(op, "call.rt") &&
			(((mode == 1) && (!(xaAirR2u64GenCmpOp(rn) == nil))) ||
				((mode == 3) && (alEqual(rn, "rt_fbip_i64_vec_set") || alEqual(rn, "rt_b_i64_vec_set"))))) {
			return xaAirR2u64ArmSels(iv, alWrap((i + 1)), n, cv, stv, mode, true, hcM, acc)
		} else {
			return alSym("bad")
		}
	}
}

// Slow-arm boolean: dst of `(l.ne (l.val.bits r) (i 7))` over a generic-compare result `r`, else nil.
// local
func xaAirR2u64SlowBool(iv []any, i int64, n int64, r any, b any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(d0 == nil)) &&
			(r == nil) &&
			alEqual(op, "call.rt") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			(!(xaAirR2u64GenCmpOp(alStr(xaAirVOpArg1(alHead(as)))) == nil))) {
			return xaAirR2u64SlowBool(iv, alWrap((i + 1)), n, d0, b)
		} else if ((!(d0 == nil)) &&
			(b == nil) &&
			alEqual(op, "l.val.bits") &&
			pairp(as) &&
			alTruthy(xaAirR2u64Isv(alHead(as), r))) {
			return xaAirR2u64SlowBool(iv, alWrap((i + 1)), n, r, d0)
		} else if ((!(d0 == nil)) &&
			alEqual(op, "l.ne") &&
			(xaListLen(as) == 2) &&
			alTruthy(xaAirR2u64Isv(nth(0, as), b)) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 7})) {
			return d0
		} else {
			return xaAirR2u64SlowBool(iv, alWrap((i + 1)), n, r, b)
		}
	}
}

// `(list dst vec idx)` of the first `rt_fbip_i64_vec_set` / `rt_b_i64_vec_set` call in `iv`, else nil.
// local
func xaAirR2u64VsetCall(iv []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "call.rt") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alTruthy(func() any {
				rn := alStr(xaAirVOpArg1(alHead(as)))
				return (alEqual(rn, "rt_fbip_i64_vec_set") || alEqual(rn, "rt_b_i64_vec_set"))
			}())) {
			return []any{xaAirVDstName(alHead(ds)), xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as))}
		} else {
			return xaAirR2u64VsetCall(iv, alWrap((i + 1)), n)
		}
	}
}

// Pairs fast/slow selects position-wise (equal canonical arms) into `sp` (fast dst -> slow dst), or nil.
// local
func xaAirR2u64PairSels(fs any, ss any, sp any) any {
	if ((fs == nil) && (ss == nil)) {
		return sp
	} else if ((fs == nil) || (ss == nil)) {
		return nil
	} else if (alEqual(nth(1, alHead(fs)), nth(1, alHead(ss))) &&
		alEqual(nth(2, alHead(fs)), nth(2, alHead(ss)))) {
		return xaAirR2u64PairSels(alTail(fs), alTail(ss), alPut(sp, nth(0, alHead(fs)), nth(0, alHead(ss))))
	} else {
		return nil
	}
}

// Operand equality across arms: canonical equality, the arm conditions, paired selects, or vec-set result vs vector.
// local
func xaAirR2u64OpEq(f any, s any, fc any, sc any, sp any, vs any) any {
	fv := func() any { if alEq(xaAirVOpTag(f), alSym("var")) { return xaAirVOpArg1(f) }; return nil }()
	sv := func() any { if alEq(xaAirVOpTag(s), alSym("var")) { return xaAirVOpArg1(s) }; return nil }()
	return (alEqual(f, s) ||
		((!(fv == nil)) &&
			(!(sv == nil)) &&
			(((!(fc == nil)) && alEqual(fv, fc) && alEqual(sv, sc)) ||
				(alHas(sp, fv) && alEqual(alGet(sp, fv), sv)) ||
				((!(vs == nil)) && alEqual(sv, alHead(vs)) && alEqual(fv, nth(1, vs))))))
}

// Edge args equal across arms; a slow `(i 0)` may feed a `pwf_` writable-flag param (a conservative flag).
// local
func xaAirR2u64EargsEq(fa any, sa any, ps any, fc any, sc any, sp any, vs any, hcM any) any {
	if ((fa == nil) && (sa == nil)) {
		return true
	} else if ((fa == nil) || (sa == nil)) {
		return nil
	} else if (alTruthy(xaAirR2u64OpEq(xaAirR2u64Cq(alHead(fa), hcM), xaAirR2u64Cq(alHead(sa), hcM), fc, sc, sp, vs)) ||
		(alEqual(alHead(sa), []any{alSym("imm-i"), 0}) &&
			pairp(ps) &&
			alTruthy(func() any {
				pn := alStr(xaAirVParamName(alHead(ps)))
				return ((alLen(pn) > 4) && alEqual(alSub(pn, 0, 4), "pwf_"))
			}()))) {
		return xaAirR2u64EargsEq(
			alTail(fa),
			alTail(sa),
			func() any { if pairp(ps) { return alTail(ps) }; return nil }(),
			fc,
			sc,
			sp,
			vs,
			hcM,
		)
	} else {
		return nil
	}
}

// Terminator operands equal across arms (same targets; see `xa-air-r2u64-eargs-eq` / `xa-air-r2u64-op-eq`).
// local
func xaAirR2u64TmEq(fo any, so any, fc any, sc any, sp any, vs any, hcM any, blkidx any, blocks []any) any {
	if ((fo == nil) && (so == nil)) {
		return true
	} else if ((fo == nil) || (so == nil)) {
		return nil
	} else if alEq(xaAirVOpTag(alHead(fo)), alSym("blk-ref")) {
		tb := alGet(blkidx, alStr(xaAirVOpArg1(alHead(fo))))
		return alAnd(
			(!(tb == nil)),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(alHead(so)), alSym("blk-ref")),
					func() any {
						return alAnd(
							alEqual(alStr(xaAirVOpArg1(alHead(fo))), alStr(xaAirVOpArg1(alHead(so)))),
							func() any {
								return alAnd(
									xaAirR2u64EargsEq(
										xaAirVOpArg2(alHead(fo)),
										xaAirVOpArg2(alHead(so)),
										xaAirBlkParams(alVecRef(blocks, tb)),
										fc,
										sc,
										sp,
										vs,
										hcM,
									),
									func() any {
										return xaAirR2u64TmEq(alTail(fo), alTail(so), fc, sc, sp, vs, hcM, blkidx, blocks)
									},
								)
							},
						)
					},
				)
			},
		)
	} else if alTruthy(xaAirR2u64OpEq(xaAirR2u64Cq(alHead(fo), hcM), xaAirR2u64Cq(alHead(so), hcM), fc, sc, sp, vs)) {
		return xaAirR2u64TmEq(alTail(fo), alTail(so), fc, sc, sp, vs, hcM, blkidx, blocks)
	} else {
		return nil
	}
}

// True when guard arms `fb` (fast compare `fc` / store of `stv`) and `sb` (runtime slow path) reach the same
// continuation once the compare/store is exact, so the guard may fold to `jump fb` (path-specialized arms keep guard).
// local
func xaAirR2u64ArmsEqP(blocks []any, blkidx any, fb int64, sb int64, fc any, stv any, defM any, vbM any, hcM any) any {
	fbk := alVecRef(blocks, fb)
	sbk := alVecRef(blocks, sb)
	fiv := xaAirBlkInsts(fbk)
	siv := xaAirBlkInsts(sbk)
	sc := xaAirR2u64SlowBool(siv, 0, alLen(siv), nil, nil)
	vs := func() any { if (stv == nil) { return nil }; return xaAirR2u64VsetCall(siv, 0, alLen(siv)) }()
	fm := func() any { if (stv == nil) { return 0 }; return 2 }()
	sm := func() any { if (stv == nil) { return 1 }; return 3 }()
	fs := xaAirR2u64ArmSels(fiv, 0, alLen(fiv), fc, stv, fm, nil, hcM, nil)
	ss := xaAirR2u64ArmSels(siv, 0, alLen(siv), sc, nil, sm, nil, hcM, nil)
	ft := xaAirBlkTerm(fbk)
	st := xaAirBlkTerm(sbk)
	sp := func() any { if (alEq(fs, alSym("bad")) || alEq(ss, alSym("bad"))) { return nil }; return xaAirR2u64PairSels(fs, ss, map[any]any{}) }()
	return alAnd(
		(!(sp == nil)),
		func() any {
			return alAnd(
				(!(ft == nil)),
				func() any {
					return alAnd(
						(!(st == nil)),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirTermOp(ft)), alStr(xaAirTermOp(st))),
								func() any {
									return alAnd(
										((fc == nil) || (!(sc == nil))),
										func() any {
											return alAnd(
												alOr(
													(stv == nil),
													func() any {
														return alAnd(
															(!(vs == nil)),
															func() any {
																return xaAirR2u64StoreMatchP(fiv, 0, alLen(fiv), stv, nth(1, vs), nth(2, vs), defM, vbM, hcM)
															},
														)
													},
												),
												func() any {
													return xaAirR2u64TmEq(xaAirTermArgs(ft), xaAirTermArgs(st), fc, sc, sp, vs, hcM, blkidx, blocks)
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

// Guard blocks whose arms are equivalent: `b -> fb name` over `m` entries (`iset` 1 = vec-set entries).
func xaAirR2u64Eqb(ks any, m any, iset int64, blocks []any, blkidx any, defM any, vbM any, hcM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		e := alGet(m, alHead(ks))
		bo := func() any { if (iset == 1) { return 2 }; return 9 }()
		b := nth(bo, e)
		fb := nth(alWrap((bo + 1)), e)
		sb := nth(alWrap((bo + 2)), e)
		ok := xaAirR2u64ArmsEqP(
			blocks,
			blkidx,
			fb,
			sb,
			func() any { if (iset == 1) { return nil }; return nth(6, e) }(),
			func() any { if (iset == 1) { return nth(1, e) }; return nil }(),
			defM,
			vbM,
			hcM,
		)
		return xaAirR2u64Eqb(
			alTail(ks),
			m,
			iset,
			blocks,
			blkidx,
			defM,
			vbM,
			hcM,
			func() any { if alTruthy(ok) { return alPut(acc, b, alStr(xaAirBlkName(alVecRef(blocks, fb)))) }; return acc }(),
		)
	}
}

// True when generic-compare operand `v` is a raw web member or a proven fixnum.
// local
func xaAirR2u64FxopP(v any, rmap any, valtbl any, hcM any) any {
	return alAnd(
		(!(v == nil)),
		func() any {
			return alAnd(
				(!pairp(v)),
				func() any {
					return alOr(
						alHas(rmap, v),
						func() any {
							return xaAirR2u64ValFixP([]any{alSym("var"), v}, valtbl, hcM)
						},
					)
				},
			)
		},
	)
}

// Counts `(var x)` operand uses in `ops` (edge args and switch arms included) into `m`.
func xaAirR2u64UcntOps(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("var")) {
			vn := xaAirVOpArg1(op)
			c := alGet(m, vn)
			return xaAirR2u64UcntOps(
				alTail(ops),
				alPut(m, vn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR2u64UcntOps(xaAppendFast(nth(2, op), alTail(ops)), m)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR2u64UcntOps(alCons(nth(2, op), alTail(ops)), m)
		} else {
			return xaAirR2u64UcntOps(alTail(ops), m)
		}
	}
}

// Operand use counts over all instructions and terminators of `blocks[b..nb)`.
func xaAirR2u64UcntBlks(blocks []any, b int64, nb int64, i int64, m any) any {
	if (b >= nb) {
		return m
	} else if (i >= alLen(xaAirBlkInsts(alVecRef(blocks, b)))) {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirR2u64UcntBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			0,
			func() any { if (tm == nil) { return m }; return xaAirR2u64UcntOps(xaAirTermArgs(tm), m) }(),
		)
	} else {
		return xaAirR2u64UcntBlks(
			blocks,
			b,
			nb,
			alWrap((i + 1)),
			xaAirR2u64UcntOps(xaAirInstArgs(alVecRef(xaAirBlkInsts(alVecRef(blocks, b)), i)), m),
		)
	}
}

// Equivalent-arm generic-compare sites per guard `eqv`.
func xaAirR2u64Gvc(ks any, gcM any, eqb any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		e := nth(0, alGet(gcM, alHead(ks)))
		c := alGet(acc, e)
		return xaAirR2u64Gvc(
			alTail(ks),
			gcM,
			eqb,
			func() any { if alHas(eqb, alHead(ks)) { return alPut(acc, e, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()) }; return acc }(),
		)
	}
}

// Guard plan over equivalent-arm compare guards: fold (`jf`: `b -> fb name`) when both operands are exact; else drop
// the exact operand's tag from a two-var guard (`go`: orv -> kept bits var) when its chain feeds only such branches.
func xaAirR2u64Gplan(ks any, gcM any, eqb any, rmap any, valtbl any, hcM any, defM any, ucnt any, vc any, jf any, go_ any) any {
	if (ks == nil) {
		return alCons(jf, go_)
	} else {
		b := alHead(ks)
		e := alGet(gcM, b)
		eqv := nth(0, e)
		orv := nth(1, e)
		f0 := xaAirR2u64FxopP(nth(4, e), rmap, valtbl, hcM)
		f1 := alOr((nth(3, e) == nil), func() any { return xaAirR2u64FxopP(nth(5, e), rmap, valtbl, hcM) })
		andv := xaAirR2u64DefBin(defM, eqv, "l.eq", []any{alSym("imm-i"), 0})
		solo := ((!(andv == nil)) &&
			(!(orv == nil)) &&
			alEqual(alGet(ucnt, eqv), alGet(vc, eqv)) &&
			alEqual(alGet(ucnt, andv), 1) &&
			alEqual(alGet(ucnt, orv), 1))
		return xaAirR2u64Gplan(
			alTail(ks),
			gcM,
			eqb,
			rmap,
			valtbl,
			hcM,
			defM,
			ucnt,
			vc,
			func() any { if (alHas(eqb, b) && alTruthy(f0) && alTruthy(f1)) { return alPut(jf, b, alGet(eqb, b)) }; return jf }(),
			func() any {
				if ((!(alHas(eqb, b))) || (alTruthy(f0) && alTruthy(f1)) || (!alTruthy(solo))) {
					return go_
				} else if alHas(rmap, nth(4, e)) {
					return alPut(go_, orv, nth(3, e))
				} else if alHas(rmap, nth(5, e)) {
					return alPut(go_, orv, nth(2, e))
				} else {
					return go_
				}
			}(),
		)
	}
}

