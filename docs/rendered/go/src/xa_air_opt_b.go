// [Alien pure view (go) | 202 fns, 0 structs | 0 effectful]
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

// Checks if any fact on a value is provably disjoint from a queried kind to fold h.is to false.
func xaAirOptHFactsDisjointP(flist any, kind any) any {
	if (flist == nil) {
		return nil
	} else if alTruthy(xaAirOptHFactDisjointP(alHead(flist), kind)) {
		return true
	} else {
		return xaAirOptHFactsDisjointP(alTail(flist), kind)
	}
}

// Checks whether a fact list proves tag 7 (nil), allowing h.null? to fold to true.
func xaAirOptHFactsIsNilP(flist any) any {
	return (xaAirOptHFactsKnownTag(flist) == 7)
}

// Checks whether a fact list proves a concrete non-7 tag or internal non-nil fact, allowing h.null? to fold to false.
func xaAirOptHFactsNonNilP(flist any) any {
	return alOr(
		xaAirOptListHasEqP(flist, "non-nil"),
		func() any {
			return func() any {
				tg := xaAirOptHFactsKnownTag(flist)
				return ((tg >= 0) && (!(tg == 7)))
			}()
		},
	)
}

// Records the branch-condition descriptors the AIR-H fact pass reads from `cond-m`, keyed by each result's SSA name:
// `h.eq` as `('eq a b)` (its true edge shares the operands' facts), and the raw low-tag chain of the `case` type
// dispatch, `(l.val.bits x)` as `('bits x-op)` and `(l.and bits 7)` as `('lowtag x-op)`, so a test of that tag folds.
func xaAirOptHNoteCondSrc(condM any, opstr any, d0 any, args any) any {
	if (!(stringp(d0) && pairp(args))) {
		return condM
	} else {
		n := alLen(opstr)
		if ((n == 4) &&
			alEqual(opstr, "h.eq") &&
			pairp(alTail(args)) &&
			(alEq(xaAirVOpTag(nth(0, args)), alSym("var")) || alEq(xaAirVOpTag(nth(1, args)), alSym("var")))) {
			return alPut(condM, d0, []any{alSym("eq"), nth(0, args), nth(1, args)})
		} else if ((n == 10) && alEqual(opstr, "l.val.bits") && (alTail(args) == nil)) {
			return alPut(condM, d0, []any{alSym("bits"), alHead(args)})
		} else if ((n == 5) && alEqual(opstr, "l.and")) {
			vk := xaAirOptLKgfVarImm(args)
			src := func() any { if (pairp(vk) && alEqual(alTail(vk), 7)) { return alGet(condM, alHead(vk)) }; return nil }()
			if (pairp(src) && alEq(alHead(src), alSym("bits"))) {
				return alPut(condM, d0, []any{alSym("lowtag"), nth(1, src)})
			} else {
				return condM
			}
		} else {
			return condM
		}
	}
}

// `(x-op . k)` for an `l.eq` / `l.ne` comparing the low tag recorded for `x-op` with the constant `k`, else nil.
func xaAirOptHLowtagTest(condM any, args any) any {
	vk := xaAirOptLKgfVarImm(args)
	src := func() any { if pairp(vk) { return alGet(condM, alHead(vk)) }; return nil }()
	if (pairp(src) && alEq(alHead(src), alSym("lowtag"))) {
		return alCons(nth(1, src), alTail(vk))
	} else {
		return nil
	}
}

// Classifies the tests the AIR-H fact pass can decide, only when their operand spines support the specialized
// paths: `h.check`, `h.is`, `h.null?`, and a raw low-tag `l.eq` / `l.ne` (xa-air-opt-h-lowtag-test).
func xaAirOptHFactsInstClass(opstr any, dsts any, args any, condM any) any {
	if (!(pairp(dsts) && pairp(args))) {
		return nil
	} else if (alEqual(opstr, "h.check") && pairp(alTail(args))) {
		return alSym("check")
	} else if (alEqual(opstr, "h.is") && pairp(alTail(args))) {
		return alSym("is")
	} else if alEqual(opstr, "h.null?") {
		return alSym("null")
	} else if ((alEqual(opstr, "l.eq") || alEqual(opstr, "l.ne")) && pairp(xaAirOptHLowtagTest(condM, args))) {
		return alSym("lowtag")
	} else {
		return nil
	}
}

// `(x-op . kind)` of a classified test: the tested operand with the queried kind (`h.is`), nil (`h.null?`), or for a
// raw low-tag test the pair `(k . eq-p)` of the constant compared against and whether the test is an `l.eq`.
func xaAirOptHFactsTestSpec(class any, opstr any, args any, condM any) any {
	if alEq(class, alSym("is")) {
		return alCons(nth(1, args), xaAirVOpArg1(nth(0, args)))
	} else if alEq(class, alSym("lowtag")) {
		lt := xaAirOptHLowtagTest(condM, args)
		return alCons(alHead(lt), alCons(alTail(lt), alEqual(opstr, "l.eq")))
	} else {
		return alCons(nth(0, args), nil)
	}
}

// Returns a predicate's proven boolean result, or 'unknown when the facts cannot fold it. A raw low-tag test folds
// either way once the facts name the operand's tag (xa-air-opt-h-facts-known-tag), as a decided `h.is` does.
func xaAirOptHFactsTestTruth(class any, xf any, kind any) any {
	if alEq(class, alSym("is")) {
		if alTruthy(xaAirOptHFactsSatisfyP(xf, kind)) {
			return true
		} else if alTruthy(xaAirOptHFactsDisjointP(xf, kind)) {
			return nil
		} else {
			return alSym("unknown")
		}
	} else if alEq(class, alSym("lowtag")) {
		tg := xaAirOptHFactsKnownTag(xf)
		if (tg < 0) {
			return alSym("unknown")
		} else if alTruthy(alTail(kind)) {
			return alEqual(tg, alHead(kind))
		} else {
			return (!(alEqual(tg, alHead(kind))))
		}
	} else if alTruthy(xaAirOptHFactsIsNilP(xf)) {
		return true
	} else if alTruthy(xaAirOptHFactsNonNilP(xf)) {
		return nil
	} else {
		return alSym("unknown")
	}
}

// Records the variable tested by an unfolded `h.is` or `h.null?` so its outgoing edges can learn different facts; an
// unfolded raw low-tag test records nothing.
func xaAirOptHFactsTestSource(class any, condM any, d0 any, xOp any, kind any) any {
	if (!(alEq(xaAirVOpTag(xOp), alSym("var")))) {
		return condM
	} else if alEq(class, alSym("is")) {
		return alPut(condM, d0, []any{alSym("is"), kind, xaAirVOpArg1(xOp)})
	} else if alEq(class, alSym("null")) {
		return alPut(condM, d0, []any{alSym("null"), xaAirVOpArg1(xOp)})
	} else {
		return condM
	}
}

// Single-pass reverse-RPO use-count DCE (max 2 passes if loop-carried; reuses updated uses-m)
func xaAirOptDceRpoLoopU(blocks any, revRpo any, usesM any, remIters any, anyChanged any) any {
	if (remIters <= 0) {
		return alCons(blocks, anyChanged)
	} else {
		nb := alLen(blocks)
		res := xaAirOptDceRevRpoBlks(revRpo, blocks, usesM, map[any]any{}, nil)
		blksM := nth(0, res)
		uses1 := nth(1, res)
		chg := nth(2, res)
		if (chg == nil) {
			return alCons(blocks, anyChanged)
		} else {
			nblocks := xaAirOptHMergeBlks(blocks, 0, nb, blksM, nil)
			if ((nb <= 1) || (remIters <= 1)) {
				return alCons(nblocks, true)
			} else {
				return xaAirOptDceRpoLoopU(nblocks, revRpo, uses1, alWrap((remIters - 1)), true)
			}
		}
	}
}

// Counts initial uses and runs the bounded reverse-RPO DCE fixpoint loop.
func xaAirOptDceRpoLoop(blocks any, revRpo any, remIters any, anyChanged any) any {
	if (remIters <= 0) {
		return alCons(blocks, anyChanged)
	} else {
		usesM := xaAirOptCountUsesBlks(blocks, 0, alLen(blocks), map[any]any{})
		return xaAirOptDceRpoLoopU(blocks, revRpo, usesM, remIters, anyChanged)
	}
}

// Runs single-pass reverse-RPO effect-safe DCE, using `!map` `xa-air-opt-dce-live-blks` only when all blocks are
// reachable with neither handler blocks nor `h.case` instructions (preserving exact use-count semantics on exceptional CFGs).
func xaAirOptDceWithRpo(blocks any, blkidx any, rpoOpt any) any {
	nb := alLen(blocks)
	if (nb <= 0) {
		return alCons(blocks, nil)
	} else {
		rpo := func() any {
			if (nb == 1) {
				return []any{0}
			} else if (!(rpoOpt == nil)) {
				return rpoOpt
			} else {
				return alHead(xaAirOptBlksRpo(blocks, blkidx))
			}
		}()
		revRpo := func() any { if (nb == 1) { return rpo }; return reverse(rpo) }()
		if ((xaListLen(rpo) == nb) &&
			(!(alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)))) &&
			(!(alTruthy(xaAirOptRpoHasHcaseP(rpo, blocks))))) {
			return xaAirOptDceLiveBlks(revRpo, blocks)
		} else {
			dr := xaAirOptDceRpoLoop(blocks, revRpo, 1, nil)
			if (alTail(dr) == nil) {
				return alCons(blocks, nil)
			} else {
				return alCons(alHead(dr), true)
			}
		}
	}
}

// Mark operands of a retained instruction or terminator in the reverse-SSA sweep. The set is local to this sweep.
// local
// !unique: live: !map, -> !map
func xaAirOptDceLiveOps(wl any, live map[any]any) map[any]any {
	if (wl == nil) {
		return live
	} else {
		op := alHead(wl)
		rem := alTail(wl)
		if (!pairp(op)) {
			return xaAirOptDceLiveOps(rem, live)
		} else {
			tag := alHead(op)
			if alEq(tag, alSym("var")) {
				return xaAirOptDceLiveOps(rem, alPut(live, alHead(alTail(op)), 1))
			} else if alEq(tag, alSym("blk-ref")) {
				args := nth(2, op)
				return xaAirOptDceLiveOps(
					func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
					live,
				)
			} else if alEq(tag, alSym("sw-arm")) {
				bref := nth(2, op)
				if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
					args := nth(2, bref)
					return xaAirOptDceLiveOps(
						func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
						live,
					)
				} else {
					return xaAirOptDceLiveOps(rem, live)
				}
			} else {
				return xaAirOptDceLiveOps(rem, live)
			}
		}
	}
}

// Sweep one block backwards, retaining a unique mark set across both instructions and block boundaries.
// In reverse RPO of reachable SSA, all uses of a result have already been seen at its def, including edge arguments.
// local
// !unique: live: !map
func xaAirOptDceLiveSweep(blocks any, todo any, live map[any]any, edits any, b any, insts any, i any, acc any, changed any, dstTail any) any {
	if (i >= 0) {
		ins := alVecRef(insts, i)
		first := alEq(dstTail, alSym("start"))
		dsts := func() any { if alTruthy(first) { return xaAirInstDsts(ins) }; return dstTail }()
		unused := (pairp(dsts) && (!(alHas(live, alHead(alHead(dsts))))))
		if (alTruthy(unused) && pairp(alTail(dsts))) {
			return xaAirOptDceLiveSweep(blocks, todo, live, edits, b, insts, i, acc, changed, alTail(dsts))
		} else if (alTruthy(unused) && alTruthy(xaAirOptDceDeadEffectsP(ins, first))) {
			return xaAirOptDceLiveSweep(
				blocks,
				todo,
				live,
				edits,
				b,
				insts,
				alWrap((i - 1)),
				func() any { if alTruthy(changed) { return acc }; return xaAirOptDceCopySuffix(insts, alWrap((i + 1)), alWrap((alLen(insts) - 1)), nil) }(),
				true,
				alSym("start"),
			)
		} else {
			return xaAirOptDceLiveSweep(
				blocks,
				todo,
				xaAirOptDceLiveOps(xaAirInstArgs(ins), live),
				edits,
				b,
				insts,
				alWrap((i - 1)),
				func() any { if alTruthy(changed) { return alCons(ins, acc) }; return nil }(),
				changed,
				alSym("start"),
			)
		}
	} else {
		nextEdits := func() any {
			if alTruthy(changed) {
				blk := alVecRef(blocks, b)
				return alPut(edits, b, xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirListToVec(acc),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return edits
			}
		}()
		if (todo == nil) {
			if (alLen(nextEdits) == 0) {
				return alCons(blocks, nil)
			} else {
				return alCons(xaAirOptHMergeBlks(blocks, 0, alLen(blocks), nextEdits, nil), true)
			}
		} else {
			nextB := alHead(todo)
			blk := alVecRef(blocks, nextB)
			nextInsts := xaAirBlkInsts(blk)
			term := xaAirBlkTerm(blk)
			return xaAirOptDceLiveSweep(
				blocks,
				alTail(todo),
				func() any { if (term == nil) { return live }; return xaAirOptDceLiveOps(xaAirTermArgs(term), live) }(),
				nextEdits,
				nextB,
				nextInsts,
				alWrap((alLen(nextInsts) - 1)),
				nil,
				nil,
				alSym("start"),
			)
		}
	}
}

// Start the reverse SSA sweep with no open block and a private mark set.
// local
func xaAirOptDceLiveBlks(revRpo any, blocks any) any {
	return xaAirOptDceLiveSweep(
		blocks,
		revRpo,
		map[any]any{},
		map[any]any{},
		-1,
		nil,
		-1,
		nil,
		nil,
		alSym("start"),
	)
}

// DCE after unreachable pruning. Keep use-count semantics on exceptional CFGs, or if no full RPO is available.
func xaAirOptDceAfterPrune(pr any, exceptional any) any {
	blocks := nth(0, pr)
	nb := alLen(blocks)
	rpo := nth(3, pr)
	if ((!alTruthy(exceptional)) && (nb == 1)) {
		return xaAirOptDceLiveBlks([]any{0}, blocks)
	} else if ((!alTruthy(exceptional)) && pairp(rpo) && (xaListLen(rpo) == nb)) {
		return xaAirOptDceLiveBlks(reverse(rpo), blocks)
	} else {
		return xaAirOptDceWithRpo(blocks, nth(1, pr), rpo)
	}
}

// Runs reverse-RPO effect-safe DCE without a cached RPO, returning `(blocks . changed-p)`.
func xaAirOptDceCore(blocks any, blkidx any) any {
	return xaAirOptDceWithRpo(blocks, blkidx, nil)
}

// Standalone reverse-RPO effect-safe DCE pass on an AIR function, rebuilding metadata if modified.
func xaAirOptDceFn(fn any) any {
	dr := xaAirOptDceCore(xaAirFnBlocks(fn), xaAirFnBlkidx(fn))
	if (alTail(dr) == nil) {
		return fn
	} else {
		return xaAirOptRebuildFn(fn, alHead(dr))
	}
}

// Canonical ordered strict predicate of an `l.fcmp` operand list, "olt" or "ogt" (aliases included), else nil.
func xaAirOptLFmmPred(args any) any {
	p := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
	if (alEqual(p, "olt") || alEqual(p, "lt") || alEqual(p, "<")) {
		return "olt"
	} else if (alEqual(p, "ogt") || alEqual(p, "gt") || alEqual(p, ">")) {
		return "ogt"
	} else {
		return nil
	}
}

// The `l.fcmp` instruction of `insts` that defines `c` (scanning back from index `i`), or nil.
func xaAirOptLFmmDef(insts any, i int64, c any) any {
	if (i < 0) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && alEqual(alStr(alHead(alHead(ds))), alStr(c))) {
			if alEqual(alStr(xaAirInstOp(ins)), "l.fcmp") {
				return ins
			} else {
				return nil
			}
		} else {
			return xaAirOptLFmmDef(insts, alWrap((i - 1)), c)
		}
	}
}

// Index of the only position where operand lists `xs` and `ys` (equal length) differ, else -1.
func xaAirOptLFmmDiff(xs any, ys any, i int64, k int64) int64 {
	if ((xs == nil) && (ys == nil)) {
		return k
	} else if ((xs == nil) || (ys == nil)) {
		return -1
	} else if alEqual(alHead(xs), alHead(ys)) {
		return xaAirOptLFmmDiff(alTail(xs), alTail(ys), alWrap((i + 1)), k)
	} else if (k >= 0) {
		return -1
	} else {
		return xaAirOptLFmmDiff(alTail(xs), alTail(ys), alWrap((i + 1)), i)
	}
}

// `(op p q)` computing what a `br` on `l.fcmp pred x y` passes (`tv` when true, `fv` when false), or nil.
func xaAirOptLFmmSel(pred any, x any, y any, tv any, fv any) any {
	if (alEqual(tv, x) && alEqual(fv, y)) {
		return []any{func() any { if alEqual(pred, "olt") { return "l.fmin" }; return "l.fmax" }(), x, y}
	} else if (alEqual(tv, y) && alEqual(fv, x)) {
		return []any{func() any { if alEqual(pred, "olt") { return "l.fmax" }; return "l.fmin" }(), y, x}
	} else {
		return nil
	}
}

// Copy of operand list `xs` with position `k` replaced by `op`.
func xaAirOptLFmmPut(xs any, k int64, op any, i int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLFmmPut(
			alTail(xs),
			k,
			op,
			alWrap((i + 1)),
			alCons(func() any { if (i == k) { return op }; return alHead(xs) }(), acc),
		)
	}
}

// `(args k1 k2)` locating the one differing operand of two operand lists: top-level position k1 (k2 = -1), or
// position k2 inside the `blk-ref` both lists hold at k1 (same target). Nil unless exactly one operand differs.
func xaAirOptLFmmPath(xs any, ys any) any {
	k1 := xaAirOptLFmmDiff(xs, ys, 0, -1)
	if (k1 < 0) {
		return nil
	} else {
		a := nth(k1, xs)
		b := nth(k1, ys)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(b), alSym("blk-ref")) &&
			alEqual(xaAirVOpArg1(a), xaAirVOpArg1(b))) {
			k2 := xaAirOptLFmmDiff(xaAirVOpArg2(a), xaAirVOpArg2(b), 0, -1)
			if (k2 < 0) {
				return nil
			} else {
				return []any{xs, k1, k2}
			}
		} else {
			return []any{xs, k1, -1}
		}
	}
}

// The operand at path `p` (xa-air-opt-l-fmm-path) of operand list `xs`.
func xaAirOptLFmmAt(xs any, p any) any {
	if (nth(2, p) < 0) {
		return nth(nth(1, p), xs)
	} else {
		return nth(nth(2, p), xaAirVOpArg2(nth(nth(1, p), xs)))
	}
}

// Operand list `xs` with the operand at path `p` replaced by `op`.
func xaAirOptLFmmSet(xs any, p any, op any) any {
	k1 := nth(1, p)
	k2 := nth(2, p)
	if (k2 < 0) {
		return xaAirOptLFmmPut(xs, k1, op, 0, nil)
	} else {
		r := nth(k1, xs)
		return xaAirOptLFmmPut(
			xs,
			k1,
			[]any{alSym("blk-ref"), xaAirVOpArg1(r), xaAirOptLFmmPut(xaAirVOpArg2(r), k2, op, 0, nil)},
			0,
			nil,
		)
	}
}

// The empty, parameterless and attribute-free block the argument-free target `r` names, or nil.
func xaAirOptLFmmArm(r any, blocks any, blkidx any) any {
	bi := func() any { if (xaAirVOpArg2(r) == nil) { return alGet(blkidx, xaAirVOpArg1(r)) }; return nil }()
	if (bi == nil) {
		return nil
	} else {
		b := alVecRef(blocks, bi)
		if ((xaAirBlkParams(b) == nil) &&
			(alLen(xaAirBlkInsts(b)) == 0) &&
			(xaAirBlkAttrs(b) == nil) &&
			(!(xaAirBlkTerm(b) == nil))) {
			return b
		} else {
			return nil
		}
	}
}

// `(term-op attrs src t-args f-args path)` of the select a `br` with targets `r1` / `r2` performs (see the section
// comment), or nil: one block J reached with different arguments, or two empty arms with matching terminators.
func xaAirOptLFmmShape(r1 any, r2 any, term any, blocks any, blkidx any) any {
	if alEqual(xaAirVOpArg1(r1), xaAirVOpArg1(r2)) {
		p := xaAirOptLFmmPath([]any{r1}, []any{r2})
		if (p == nil) {
			return nil
		} else {
			return []any{"jump", nil, xaAirTermSrc(term), []any{r1}, []any{r2}, p}
		}
	} else {
		b1 := xaAirOptLFmmArm(r1, blocks, blkidx)
		b2 := func() any { if (b1 == nil) { return nil }; return xaAirOptLFmmArm(r2, blocks, blkidx) }()
		t1 := func() any { if (b2 == nil) { return nil }; return xaAirBlkTerm(b1) }()
		t2 := func() any { if (b2 == nil) { return nil }; return xaAirBlkTerm(b2) }()
		op := func() any { if (b2 == nil) { return "" }; return alStr(xaAirTermOp(t1)) }()
		if ((!(b2 == nil)) &&
			alEqual(op, alStr(xaAirTermOp(t2))) &&
			(alEqual(op, "ret") ||
				alEqual(op, "jump") ||
				alEqual(op, "tailcall") ||
				alEqual(op, "tailcall.u")) &&
			alEqual(xaAirTermAttrs(t1), xaAirTermAttrs(t2))) {
			p := xaAirOptLFmmPath(xaAirTermArgs(t1), xaAirTermArgs(t2))
			if (p == nil) {
				return nil
			} else {
				return []any{op, xaAirTermAttrs(t1), xaAirTermSrc(t1), xaAirTermArgs(t1), xaAirTermArgs(t2), p}
			}
		} else {
			return nil
		}
	}
}

// Name of the block parameter receiving the selected value at path `p` of operand list `xs` (the parameter of the
// `blk-ref` target at the inner position), or nil when the value leaves through a `ret` / `tailcall` operand.
func xaAirOptLFmmDest(xs any, p any, blocks any, blkidx any) any {
	if (nth(2, p) < 0) {
		return nil
	} else {
		bi := alGet(blkidx, xaAirVOpArg1(nth(nth(1, p), xs)))
		if (bi == nil) {
			return nil
		} else {
			return xaAirVParamName(nth(nth(2, p), xaAirBlkParams(alVecRef(blocks, bi))))
		}
	}
}

// Pushes onto `acc` the names of the parameters of `tparams` that edge arguments `as` pass `(var n)` to.
func xaAirOptLFmmFlowArgs(as any, tparams any, n any, acc any) any {
	if ((!pairp(as)) || (!pairp(tparams))) {
		return acc
	} else {
		return xaAirOptLFmmFlowArgs(
			alTail(as),
			alTail(tparams),
			n,
			func() any { if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(as)), n)) { return alCons(xaAirVParamName(alHead(tparams)), acc) }; return acc }(),
		)
	}
}

// Pushes onto `acc` the parameters that the `blk-ref` operands among `ops` pass `(var n)` to.
func xaAirOptLFmmFlowRefs(ops any, n any, blocks any, blkidx any, acc any) any {
	if (!pairp(ops)) {
		return acc
	} else {
		o := alHead(ops)
		bi := func() any { if alEq(xaAirVOpTag(o), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(o)) }; return nil }()
		return xaAirOptLFmmFlowRefs(
			alTail(ops),
			n,
			blocks,
			blkidx,
			func() any { if (bi == nil) { return acc }; return xaAirOptLFmmFlowArgs(xaAirVOpArg2(o), xaAirBlkParams(alVecRef(blocks, bi)), n, acc) }(),
		)
	}
}

// Pushes onto `acc` every block parameter some terminator of blocks b..nb-1 passes `(var n)` to.
func xaAirOptLFmmFlows(blocks any, b int64, nb int64, n any, blkidx any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirOptLFmmFlows(
			blocks,
			alWrap((b + 1)),
			nb,
			n,
			blkidx,
			func() any { if (tm == nil) { return acc }; return xaAirOptLFmmFlowRefs(xaAirTermArgs(tm), n, blocks, blkidx, acc) }(),
		)
	}
}

// True when a name of worklist `wl` reaches, through block-parameter edges, operand name `xn` or `yn`: the select is
// a loop-carried reduction. A walk past `fuel` names counts as one (keeping the branch is always correct).
func xaAirOptLFmmCarriedP(wl any, seen any, blocks any, blkidx any, xn any, yn any, fuel int64) any {
	if (wl == nil) {
		return nil
	} else if alHas(seen, alHead(wl)) {
		return xaAirOptLFmmCarriedP(alTail(wl), seen, blocks, blkidx, xn, yn, fuel)
	} else if (alEqual(alHead(wl), xn) || alEqual(alHead(wl), yn) || (fuel <= 0)) {
		return true
	} else {
		return xaAirOptLFmmCarriedP(
			xaAirOptLFmmFlows(blocks, 0, alLen(blocks), alHead(wl), blkidx, alTail(wl)),
			alPut(seen, alHead(wl), true),
			blocks,
			blkidx,
			xn,
			yn,
			alWrap((fuel - 1)),
		)
	}
}

// Set of the names worklist `wl` reaches through block-parameter edges (at most `fuel` names): where the selected
// value travels once its `br` becomes a select.
func xaAirOptLFmmReach(wl any, seen any, blocks any, blkidx any, fuel int64) any {
	if ((wl == nil) || (fuel <= 0)) {
		return seen
	} else if alHas(seen, alHead(wl)) {
		return xaAirOptLFmmReach(alTail(wl), seen, blocks, blkidx, fuel)
	} else {
		return xaAirOptLFmmReach(
			xaAirOptLFmmFlows(blocks, 0, alLen(blocks), alHead(wl), blkidx, alTail(wl)),
			alPut(seen, alHead(wl), true),
			blocks,
			blkidx,
			alWrap((fuel - 1)),
		)
	}
}

// The instruction defining SSA name `n` according to `valtbl` (checked against `blocks`), or nil for a block
// parameter, an unknown name or a stale entry.
func xaAirOptLFmmDefInst(n any, blocks any, valtbl any) any {
	ve := alGet(valtbl, n)
	bi := func() any { if pairp(ve) { return nth(3, ve) }; return nil }()
	ii := func() any { if pairp(ve) { return nth(4, ve) }; return nil }()
	insts := func() any { if (numberp(bi) && numberp(ii) && (bi >= 0) && (bi < alLen(blocks)) && (ii >= 0)) { return xaAirBlkInsts(alVecRef(blocks, bi)) }; return nil }()
	ins := func() any { if ((!(insts == nil)) && (ii < alLen(insts))) { return alVecRef(insts, ii) }; return nil }()
	ds := func() any { if (ins == nil) { return nil }; return xaAirInstDsts(ins) }()
	if (pairp(ds) && alEqual(alStr(alHead(alHead(ds))), alStr(n))) {
		return ins
	} else {
		return nil
	}
}

// Base name `n` with `h.refine` / `l.copy` renamings peeled (at most `k` steps), so one vector has one name.
func xaAirOptLFmmBase(n any, blocks any, valtbl any, k int64) any {
	ins := func() any { if (k > 0) { return xaAirOptLFmmDefInst(n, blocks, valtbl) }; return nil }()
	op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	a := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if ((alEqual(op, "h.refine") || alEqual(op, "l.copy")) &&
		pairp(a) &&
		alEq(xaAirVOpTag(alHead(a)), alSym("var"))) {
		return xaAirOptLFmmBase(xaAirVOpArg1(alHead(a)), blocks, valtbl, alWrap((k - 1)))
	} else {
		return n
	}
}

// Integer of immediate operand `op` when its magnitude is below 2^28, or nil: with every affine coefficient and
// constant also kept below 2^28 (xa-air-opt-l-fmm-lin-ok), no product of two of them reaches the 61-bit fixnum range.
func xaAirOptLFmmImm(op any) any {
	v := func() any { if (pairp(op) && alEq(xaAirVOpTag(op), alSym("imm-i"))) { return xaAirVOpArg1(op) }; return nil }()
	if (numberp(v) && (v < 268435456) && (v > -268435456)) {
		return v
	} else {
		return nil
	}
}

// Affine form `(root k c)` of integer operand `op`: its word is `k * U(root) + c`, U(root) the integer of a fixnum val
// root (word `8 * U`) or the word of an i64 root, through `l.val.bits`, `l.fix.word`, `h.refine`, `l.add` / `l.sub`,
// constant `l.mul` / `l.shl`, exact `l.sar`, and join parameters (xa-air-opt-l-fmm-lin-param). `(nil 0 c)` is a
// constant, nil unknown (past `fuel` levels or terms beyond 2^28). One query memoizes every name it reaches
// (xa-air-opt-l-fmm-lin-m), so a shared operand DAG costs time linear in its size.
func xaAirOptLFmmLin(op any, blocks any, blkidx any, valtbl any, fuel int64) any {
	return alHead(xaAirOptLFmmLinM(op, blocks, blkidx, valtbl, fuel, map[any]any{}))
}

// xa-air-opt-l-fmm-lin as `(form . memo)`, where `memo` maps each SSA name already analyzed to its form ('none for
// unknown).
func xaAirOptLFmmLinM(op any, blocks any, blkidx any, valtbl any, fuel int64, memo any) any {
	c := xaAirOptLFmmImm(op)
	if (!(c == nil)) {
		return alCons([]any{nil, 0, c}, memo)
	} else if ((fuel <= 0) || (!pairp(op)) || (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return alCons(nil, memo)
	} else {
		return xaAirOptLFmmLinMemo(xaAirVOpArg1(op), blocks, blkidx, valtbl, fuel, memo)
	}
}

// `(form . memo)` of SSA name `n`: its memo entry, or xa-air-opt-l-fmm-lin-name's result recorded under `n`. The name
// is marked 'none while it is being analyzed, so a cycle through join parameters reads it as unknown.
func xaAirOptLFmmLinMemo(n any, blocks any, blkidx any, valtbl any, fuel int64, memo any) any {
	hit := alGet(memo, n)
	if (!(hit == nil)) {
		return alCons(func() any { if alEq(hit, alSym("none")) { return nil }; return hit }(), memo)
	} else {
		r := xaAirOptLFmmLinName(
			n,
			blocks,
			blkidx,
			valtbl,
			alWrap((fuel - 1)),
			alPut(memo, n, alSym("none")),
		)
		return alCons(alHead(r), alPut(alTail(r), n, func() any { if (alHead(r) == nil) { return alSym("none") }; return alHead(r) }()))
	}
}

// `(form . memo)` of SSA name `n` from its defining instruction, or as a block parameter (xa-air-opt-l-fmm-lin-param).
func xaAirOptLFmmLinName(n any, blocks any, blkidx any, valtbl any, fuel int64, memo any) any {
	ins := xaAirOptLFmmDefInst(n, blocks, valtbl)
	o := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
	a := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if (ins == nil) {
		return xaAirOptLFmmLinParam(n, blocks, blkidx, valtbl, fuel, memo)
	} else if (alEqual(o, "l.val.bits") ||
		alEqual(o, "l.fix.word") ||
		alEqual(o, "h.refine") ||
		alEqual(o, "l.copy")) {
		return xaAirOptLFmmLinM(alHead(a), blocks, blkidx, valtbl, fuel, memo)
	} else if alEqual(o, "h.const") {
		k := xaAirOptLFmmImm(alHead(a))
		return alCons(func() any { if (k == nil) { return nil }; return xaAirOptLFmmLinOk([]any{nil, 0, alWrap((8 * k))}) }(), memo)
	} else if (alEqual(o, "l.add") ||
		alEqual(o, "l.sub") ||
		alEqual(o, "l.mul") ||
		alEqual(o, "l.shl") ||
		alEqual(o, "l.sar")) {
		return xaAirOptLFmmLinBin(o, a, blocks, blkidx, valtbl, fuel, memo)
	} else {
		return alCons(nil, memo)
	}
}

// `(form . memo)` of binary AIR-L integer op `o` on operand list `a` (xa-air-opt-l-fmm-lin-arith of both forms).
func xaAirOptLFmmLinBin(o any, a any, blocks any, blkidx any, valtbl any, fuel int64, memo any) any {
	p := xaAirOptLFmmLinM(alHead(a), blocks, blkidx, valtbl, fuel, memo)
	q := xaAirOptLFmmLinM(nth(1, a), blocks, blkidx, valtbl, fuel, alTail(p))
	return alCons(xaAirOptLFmmLinOk(xaAirOptLFmmLinArith(o, alHead(p), alHead(q))), alTail(q))
}

// Affine form `l` when its coefficient and constant stay below 2^28 (so a product of two terms stays below 2^56),
// else nil.
func xaAirOptLFmmLinOk(l any) any {
	if (pairp(l) &&
		(nth(1, l) < 268435456) &&
		(nth(1, l) > -268435456) &&
		(nth(2, l) < 268435456) &&
		(nth(2, l) > -268435456)) {
		return l
	} else {
		return nil
	}
}

// Affine form of AIR-L integer op `o` (l.add, l.sub, l.mul, l.shl, l.sar) of affine operands `p` and `q`, or nil:
// products and shifts need a constant factor (shifts by at most 28), and a right shift only applies when it divides
// both terms exactly.
func xaAirOptLFmmLinArith(o any, p any, q any) any {
	if ((p == nil) || (q == nil)) {
		return nil
	} else if alEqual(o, "l.add") {
		return xaAirOptLFmmLinSum(p, q, 1)
	} else if alEqual(o, "l.sub") {
		return xaAirOptLFmmLinSum(p, q, -1)
	} else if (alEqual(o, "l.mul") && (alHead(q) == nil)) {
		return []any{alHead(p), alWrap((nth(1, p) * nth(2, q))), alWrap((nth(2, p) * nth(2, q)))}
	} else if (alEqual(o, "l.mul") && (alHead(p) == nil)) {
		return []any{alHead(q), alWrap((nth(1, q) * nth(2, p))), alWrap((nth(2, q) * nth(2, p)))}
	} else if ((!(alHead(q) == nil)) || (nth(2, q) < 0) || (nth(2, q) > 28)) {
		return nil
	} else if alEqual(o, "l.shl") {
		return []any{
			alHead(p),
			alWrap((nth(1, p) * alWrap(alShl(1, nth(2, q))))),
			alWrap((nth(2, p) * alWrap(alShl(1, nth(2, q))))),
		}
	} else if (alEqual(o, "l.sar") &&
		(alMod(nth(1, p), alWrap(alShl(1, nth(2, q)))) == 0) &&
		(alMod(nth(2, p), alWrap(alShl(1, nth(2, q)))) == 0)) {
		return []any{
			alHead(p),
			alWrap(alDiv(nth(1, p), alWrap(alShl(1, nth(2, q))))),
			alWrap(alDiv(nth(2, p), alWrap(alShl(1, nth(2, q))))),
		}
	} else {
		return nil
	}
}

// Affine `p + s * q` (s = 1 or -1) when the operands share their root or one is a constant, else nil.
func xaAirOptLFmmLinSum(p any, q any, s int64) any {
	if (alHead(q) == nil) {
		return []any{alHead(p), nth(1, p), alWrap((nth(2, p) + alWrap((s * nth(2, q)))))}
	} else if (alHead(p) == nil) {
		return []any{alHead(q), alWrap((s * nth(1, q))), alWrap((nth(2, p) + alWrap((s * nth(2, q)))))}
	} else if alEqual(alHead(p), alHead(q)) {
		k := alWrap((nth(1, p) + alWrap((s * nth(1, q)))))
		return []any{
			func() any { if (k == 0) { return nil }; return alHead(p) }(),
			k,
			alWrap((nth(2, p) + alWrap((s * nth(2, q))))),
		}
	} else {
		return nil
	}
}

// `(form . memo)` of block parameter `n`: itself as a root (`k` 8 for a val, 1 for an i64) in a loop header, an entry
// block or when its incoming values disagree, else the common form of the values its non-cold predecessors pass.
func xaAirOptLFmmLinParam(n any, blocks any, blkidx any, valtbl any, fuel int64, memo any) any {
	ve := alGet(valtbl, n)
	bi := func() any { if pairp(ve) { return nth(3, ve) }; return nil }()
	root := []any{
		n,
		func() any { if (pairp(ve) && alTruthy(xaAirVTypeIsP(nth(1, ve), "val"))) { return 8 }; return 1 }(),
		0,
	}
	tb := func() any { if (numberp(bi) && (bi >= 0) && (bi < alLen(blocks))) { return alVecRef(blocks, bi) }; return nil }()
	if ((tb == nil) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "loop-header"))) {
		return alCons(root, memo)
	} else {
		u := xaAirOptLFmmLinIn(
			blocks,
			0,
			alLen(blocks),
			tb,
			n,
			blkidx,
			valtbl,
			fuel,
			alCons(alSym("none"), memo),
		)
		return alCons(func() any { if (alEq(alHead(u), alSym("none")) || alEq(alHead(u), alSym("mixed"))) { return root }; return alHead(u) }(), alTail(u))
	}
}

// Unifies the affine forms of the values the terminators of the non-cold blocks b..nb-1 pass to parameter `n` of
// block `tb`, from state `st` = `(acc . memo)`: `acc` is `'none` before any value, then their common form, or `'mixed`
// once one differs.
func xaAirOptLFmmLinIn(blocks any, b int64, nb int64, tb any, n any, blkidx any, valtbl any, fuel int64, st any) any {
	if ((b >= nb) || alEq(alHead(st), alSym("mixed"))) {
		return st
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		ops := func() any {
			if ((tm == nil) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))) {
				return nil
			} else {
				return xaAirOptLFmmEdgeArgs(
					xaAirTermArgs(tm),
					xaAirBlkName(tb),
					xaAirOptLFmmParamPos(xaAirBlkParams(tb), n, 0),
					nil,
				)
			}
		}()
		return xaAirOptLFmmLinIn(
			blocks,
			alWrap((b + 1)),
			nb,
			tb,
			n,
			blkidx,
			valtbl,
			fuel,
			xaAirOptLFmmLinJoin(ops, blocks, blkidx, valtbl, fuel, st),
		)
	}
}

// Folds the affine forms of operands `ops` into unification state `st` (see xa-air-opt-l-fmm-lin-in).
func xaAirOptLFmmLinJoin(ops any, blocks any, blkidx any, valtbl any, fuel int64, st any) any {
	if ((!pairp(ops)) || alEq(alHead(st), alSym("mixed"))) {
		return st
	} else {
		r := xaAirOptLFmmLinM(alHead(ops), blocks, blkidx, valtbl, fuel, alTail(st))
		l := alHead(r)
		acc := alHead(st)
		return xaAirOptLFmmLinJoin(
			alTail(ops),
			blocks,
			blkidx,
			valtbl,
			fuel,
			alCons(func() any {
				if (l == nil) {
					return alSym("mixed")
				} else if alEq(acc, alSym("none")) {
					return l
				} else if alEqual(acc, l) {
					return acc
				} else {
					return alSym("mixed")
				}
			}(), alTail(r)),
		)
	}
}

// Index of the parameter named `n` in block parameter list `ps` (from `i`), or -1.
func xaAirOptLFmmParamPos(ps any, n any, i int64) int64 {
	if (!pairp(ps)) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), n) {
		return i
	} else {
		return xaAirOptLFmmParamPos(alTail(ps), n, alWrap((i + 1)))
	}
}

// Pushes onto `acc` the operand at position `k` of every `blk-ref` to block `name` among terminator operands `ops`.
func xaAirOptLFmmEdgeArgs(ops any, name any, k int64, acc any) any {
	if ((!pairp(ops)) || (k < 0)) {
		return acc
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) &&
		alEqual(xaAirVOpArg1(alHead(ops)), name) &&
		(k < xaListLen(xaAirVOpArg2(alHead(ops))))) {
		return xaAirOptLFmmEdgeArgs(alTail(ops), name, k, alCons(nth(k, xaAirVOpArg2(alHead(ops))), acc))
	} else {
		return xaAirOptLFmmEdgeArgs(alTail(ops), name, k, acc)
	}
}

// Per-iteration step of induction root `r` in U(r) units: the common `c / k0` of the incoming values of `r` affine in
// `r` itself (`(r k0 c)`, a latch's update), or nil when there is none, they differ or the step is 0.
func xaAirOptLFmmIvStep(r any, k0 int64, blocks any, blkidx any, valtbl any) any {
	ve := alGet(valtbl, r)
	bi := func() any { if pairp(ve) { return nth(3, ve) }; return nil }()
	tb := func() any { if (numberp(bi) && (bi >= 0) && (bi < alLen(blocks))) { return alVecRef(blocks, bi) }; return nil }()
	pos := func() any { if (tb == nil) { return -1 }; return xaAirOptLFmmParamPos(xaAirBlkParams(tb), r, 0) }()
	ins := func() any { if (pos < 0) { return nil }; return xaAirOptLFmmAllIn(blocks, 0, alLen(blocks), xaAirBlkName(tb), pos, nil) }()
	st := xaAirOptLFmmSteps(ins, r, k0, blocks, blkidx, valtbl, alSym("none"))
	if (alEq(st, alSym("none")) || alEq(st, alSym("mixed")) || (st == 0)) {
		return nil
	} else {
		return st
	}
}

// Every operand the terminators of blocks b..nb-1 pass at position `k` to block `name`.
func xaAirOptLFmmAllIn(blocks any, b int64, nb int64, name any, k int64, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirOptLFmmAllIn(
			blocks,
			alWrap((b + 1)),
			nb,
			name,
			k,
			func() any { if (tm == nil) { return acc }; return xaAirOptLFmmEdgeArgs(xaAirTermArgs(tm), name, k, acc) }(),
		)
	}
}

// Folds the steps of the incoming values `ops` of root `r` (xa-air-opt-l-fmm-iv-step) into `acc`.
func xaAirOptLFmmSteps(ops any, r any, k0 int64, blocks any, blkidx any, valtbl any, acc any) any {
	if ((!pairp(ops)) || alEq(acc, alSym("mixed"))) {
		return acc
	} else {
		l := xaAirOptLFmmLin(alHead(ops), blocks, blkidx, valtbl, 24)
		return xaAirOptLFmmSteps(
			alTail(ops),
			r,
			k0,
			blocks,
			blkidx,
			valtbl,
			func() any {
				if ((l == nil) || (!(alEqual(alHead(l), r)))) {
					return acc
				} else if ((!(nth(1, l) == k0)) || (!(alMod(nth(2, l), k0) == 0))) {
					return alSym("mixed")
				} else if (alEq(acc, alSym("none")) || (acc == alWrap(alDiv(nth(2, l), k0)))) {
					return alWrap(alDiv(nth(2, l), k0))
				} else {
					return alSym("mixed")
				}
			}(),
		)
	}
}

// Affine byte offset `(root k c)` of memory instruction `ins` (`disp` for l.load / l.store, `idx * scale + disp` for
// l.loadx / l.storex), or nil.
func xaAirOptLFmmAddr(ins any, blocks any, blkidx any, valtbl any) any {
	o := alStr(xaAirInstOp(ins))
	a := xaAirInstArgs(ins)
	if ((alEqual(o, "l.load") || alEqual(o, "l.store")) && (!(xaAirOptLFmmImm(nth(2, a)) == nil))) {
		return []any{nil, 0, xaAirOptLFmmImm(nth(2, a))}
	} else if (alEqual(o, "l.loadx") || alEqual(o, "l.storex")) {
		l := xaAirOptLFmmLin(nth(2, a), blocks, blkidx, valtbl, 24)
		s := xaAirOptLFmmImm(nth(3, a))
		d := xaAirOptLFmmImm(nth(4, a))
		if ((l == nil) || (s == nil) || (d == nil)) {
			return nil
		} else {
			return xaAirOptLFmmLinOk([]any{alHead(l), alWrap((nth(1, l) * s)), alWrap((alWrap((nth(2, l) * s)) + d))})
		}
	} else {
		return nil
	}
}

// Pushes onto `acc` `(base addr)` (canonical base, xa-air-opt-l-fmm-addr) for every `l.store` / `l.storex` of `insts`
// from index `i` whose stored value (its last operand) is a name of set `vals`.
func xaAirOptLFmmBlkStores(insts []any, i int64, blocks any, blkidx any, vals any, valtbl any, acc any) any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		a := xaAirInstArgs(ins)
		v := func() any { if ((alEqual(op, "l.store") || alEqual(op, "l.storex")) && pairp(a) && pairp(alTail(a))) { return alHead(reverse(a)) }; return nil }()
		return xaAirOptLFmmBlkStores(
			insts,
			alWrap((i + 1)),
			blocks,
			blkidx,
			vals,
			valtbl,
			func() any {
				if ((!(v == nil)) &&
					alEq(xaAirVOpTag(v), alSym("var")) &&
					alHas(vals, xaAirVOpArg1(v)) &&
					alEq(xaAirVOpTag(nth(1, a)), alSym("var"))) {
					return alCons([]any{
						xaAirOptLFmmBase(xaAirVOpArg1(nth(1, a)), blocks, valtbl, 8),
						xaAirOptLFmmAddr(ins, blocks, blkidx, valtbl),
					}, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// xa-air-opt-l-fmm-blk-stores over blocks b..nb-1.
func xaAirOptLFmmMemScan(blocks any, b int64, nb int64, blkidx any, vals any, valtbl any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirOptLFmmMemScan(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			vals,
			valtbl,
			xaAirOptLFmmBlkStores(xaAirBlkInsts(alVecRef(blocks, b)), 0, blocks, blkidx, vals, valtbl, acc),
		)
	}
}

// `(base addr)` of every `l.load` / `l.loadx` that names of worklist `wl` are, or are computed from through
// instruction operands (at most `fuel` names, block parameters ending a path), pushed onto `acc`.
func xaAirOptLFmmLoads(wl any, seen any, blocks any, blkidx any, valtbl any, fuel int64, acc any) any {
	if ((wl == nil) || (fuel <= 0)) {
		return acc
	} else if ((alHead(wl) == nil) || alHas(seen, alHead(wl))) {
		return xaAirOptLFmmLoads(alTail(wl), seen, blocks, blkidx, valtbl, fuel, acc)
	} else {
		ins := xaAirOptLFmmDefInst(alHead(wl), blocks, valtbl)
		op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		a := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		ld := ((alEqual(op, "l.load") || alEqual(op, "l.loadx")) &&
			pairp(alTail(a)) &&
			alEq(xaAirVOpTag(nth(1, a)), alSym("var")))
		return xaAirOptLFmmLoads(
			xaAirOptLFmmVarNames(a, alTail(wl)),
			alPut(seen, alHead(wl), true),
			blocks,
			blkidx,
			valtbl,
			alWrap((fuel - 1)),
			func() any {
				if alTruthy(ld) {
					return alCons([]any{
						xaAirOptLFmmBase(xaAirVOpArg1(nth(1, a)), blocks, valtbl, 8),
						xaAirOptLFmmAddr(ins, blocks, blkidx, valtbl),
					}, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Pushes onto `acc` the names of the `(var n)` operands of operand list `ops`.
func xaAirOptLFmmVarNames(ops any, acc any) any {
	if (!pairp(ops)) {
		return acc
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("var")) {
		return xaAirOptLFmmVarNames(alTail(ops), alCons(xaAirVOpArg1(alHead(ops)), acc))
	} else {
		return xaAirOptLFmmVarNames(alTail(ops), acc)
	}
}

// True when load `ld` reads, a whole positive number of iterations later, the element store `st` writes (both
// `(base addr)`): one base and root, one nonzero coefficient `k`, and `(c_st - c_ld) / (k * step)` an integer >= 1.
func xaAirOptLFmmLagP(st any, ld any, blocks any, blkidx any, valtbl any) any {
	sa := nth(1, st)
	la := nth(1, ld)
	r := func() any { if pairp(sa) { return alHead(sa) }; return nil }()
	k := func() any { if pairp(sa) { return nth(1, sa) }; return 0 }()
	ve := func() any { if (r == nil) { return nil }; return alGet(valtbl, r) }()
	dlt := func() any {
		if ((!(r == nil)) &&
			alEqual(alHead(st), alHead(ld)) &&
			pairp(la) &&
			alEqual(alHead(la), r) &&
			(nth(1, la) == k) &&
			(!(k == 0))) {
			return xaAirOptLFmmIvStep(
				r,
				func() any { if (pairp(ve) && alTruthy(xaAirVTypeIsP(nth(1, ve), "val"))) { return 8 }; return 1 }(),
				blocks,
				blkidx,
				valtbl,
			)
		} else {
			return nil
		}
	}()
	u := func() any { if (dlt == nil) { return 0 }; return alWrap((k * dlt)) }()
	d := func() any { if (dlt == nil) { return 0 }; return alWrap((nth(2, sa) - nth(2, la))) }()
	return ((!(u == 0)) && (alMod(d, u) == 0) && (alWrap(alDiv(d, u)) >= 1))
}

// True when some store of `sts` and load of `lds` satisfy xa-air-opt-l-fmm-lag-p.
func xaAirOptLFmmAnyLagP(sts any, lds any, allLds any, blocks any, blkidx any, valtbl any) any {
	if (!pairp(sts)) {
		return nil
	} else if (!pairp(lds)) {
		return xaAirOptLFmmAnyLagP(alTail(sts), allLds, allLds, blocks, blkidx, valtbl)
	} else if alTruthy(xaAirOptLFmmLagP(alHead(sts), alHead(lds), blocks, blkidx, valtbl)) {
		return true
	} else {
		return xaAirOptLFmmAnyLagP(sts, alTail(lds), allLds, blocks, blkidx, valtbl)
	}
}

// True when the select is carried through memory: a value it reaches (xa-air-opt-l-fmm-reach from `dst`) is stored to
// an element that a load feeding operand `x` or `y` reads on a later iteration of the store's induction variable
// (xa-air-opt-l-fmm-lag-p: a projected Gauss-Seidel sweep reads v[i-1] after writing v[i] = max(...) on the iteration
// before). A select would put its latency on that recurrence every iteration, while a predicted branch whose taken arm
// is a fresh load breaks the chain; an in-place v[i] = min(v[i], d) or a store to other elements keeps its select.
func xaAirOptLFmmMemCarriedP(blocks any, blkidx any, valtbl any, dst any, x any, y any) any {
	vals := xaAirOptLFmmReach([]any{dst}, map[any]any{}, blocks, blkidx, 64)
	sts := xaAirOptLFmmMemScan(blocks, 0, alLen(blocks), blkidx, vals, valtbl, nil)
	lds := func() any {
		if pairp(sts) {
			return xaAirOptLFmmLoads(
				xaAirOptLFmmVarNames([]any{x, y}, nil),
				map[any]any{},
				blocks,
				blkidx,
				valtbl,
				96,
				nil,
			)
		} else {
			return nil
		}
	}()
	return xaAirOptLFmmAnyLagP(sts, lds, lds, blocks, blkidx, valtbl)
}

// `(sel shape fcmp-inst)` when block `blk` ends in a fusable min/max `br` (see the section comment), else nil.
func xaAirOptLFmmMatch(blk any, blocks any, blkidx any, valtbl any) any {
	term := xaAirBlkTerm(blk)
	targs := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) { return xaAirTermArgs(term) }; return nil }()
	shp := func() any {
		if (pairp(targs) &&
			(xaListLen(targs) == 3) &&
			alEq(xaAirVOpTag(nth(0, targs)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref"))) {
			return xaAirOptLFmmShape(nth(1, targs), nth(2, targs), term, blocks, blkidx)
		} else {
			return nil
		}
	}()
	insts := xaAirBlkInsts(blk)
	ci := func() any { if (shp == nil) { return nil }; return xaAirOptLFmmDef(insts, alWrap((alLen(insts) - 1)), xaAirVOpArg1(nth(0, targs))) }()
	cargs := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
	pred := func() any { if ((ci == nil) || (!(xaListLen(cargs) == 3))) { return nil }; return xaAirOptLFmmPred(cargs) }()
	tv := func() any { if (pred == nil) { return nil }; return xaAirOptLFmmAt(nth(3, shp), nth(5, shp)) }()
	fv := func() any { if (pred == nil) { return nil }; return xaAirOptLFmmAt(nth(4, shp), nth(5, shp)) }()
	if ((!(pred == nil)) &&
		alEq(xaAirVOpTag(tv), alSym("var")) &&
		alEq(xaAirVOpTag(fv), alSym("var")) &&
		alTruthy(xaAirVTypeIsP(xaAirVOpType(tv, valtbl), "f64")) &&
		alTruthy(xaAirVTypeIsP(xaAirVOpType(fv, valtbl), "f64"))) {
		sel := xaAirOptLFmmSel(pred, nth(1, cargs), nth(2, cargs), tv, fv)
		dst := func() any { if (sel == nil) { return nil }; return xaAirOptLFmmDest(nth(3, shp), nth(5, shp), blocks, blkidx) }()
		if (sel == nil) {
			return nil
		} else if ((!(dst == nil)) &&
			alTruthy(xaAirOptLFmmCarriedP(
				[]any{dst},
				map[any]any{},
				blocks,
				blkidx,
				xaAirVOpArg1(nth(1, cargs)),
				xaAirVOpArg1(nth(2, cargs)),
				64,
			))) {
			return nil
		} else if ((!(dst == nil)) &&
			alTruthy(xaAirOptLFmmMemCarriedP(blocks, blkidx, valtbl, dst, nth(1, cargs), nth(2, cargs)))) {
			return nil
		} else {
			return []any{sel, shp, ci}
		}
	} else {
		return nil
	}
}

// Block `blk` rewritten for match `m` (xa-air-opt-l-fmm-match): the select appended as `(= (nm f64) (op p q))` and
// the `br` replaced by the arms' common terminator taking `nm` at the differing operand.
func xaAirOptLFmmRewrite(blk any, m any, nm any) any {
	sel := nth(0, m)
	shp := nth(1, m)
	insts := xaAirBlkInsts(blk)
	si := xaAirMkInst(
		[]any{[]any{nm, "f64"}},
		nth(0, sel),
		[]any{nth(1, sel), nth(2, sel)},
		nil,
		xaAirInstSrc(nth(2, m)),
		nil,
	)
	return xaAirMkBlk(
		xaAirBlkId(blk),
		xaAirBlkName(blk),
		xaAirBlkParams(blk),
		xaAirOptLicmVecAppend(insts, 0, alLen(insts), []any{si}, nil),
		xaAirMkTerm(
			nth(0, shp),
			xaAirOptLFmmSet(nth(3, shp), nth(5, shp), []any{alSym("var"), nm}),
			nth(2, shp),
			nth(1, shp),
		),
		xaAirBlkAttrs(blk),
	)
}

// First `(name . n)` with name `fmm_<n>` (n counting up) unused by the value table and the block index.
func xaAirOptLFmmFresh(n int64, valtbl any, blkidx any) any {
	nm := alCat("fmm_", alStr(n))
	if ((!(alGet(valtbl, nm) == nil)) || (!(alGet(blkidx, nm) == nil))) {
		return xaAirOptLFmmFresh(alWrap((n + 1)), valtbl, blkidx)
	} else {
		return alCons(nm, n)
	}
}

// Rewrites every fusable block from index `b` on: `(blocks-in-order . changed)`.
func xaAirOptLFmmScan(blocks any, b int64, nb int64, valtbl any, blkidx any, n int64, acc any, changed any) any {
	if (b >= nb) {
		return alCons(reverse(acc), changed)
	} else {
		blk := alVecRef(blocks, b)
		m := xaAirOptLFmmMatch(blk, blocks, blkidx, valtbl)
		if (m == nil) {
			return xaAirOptLFmmScan(blocks, alWrap((b + 1)), nb, valtbl, blkidx, n, alCons(blk, acc), changed)
		} else {
			nr := xaAirOptLFmmFresh(n, valtbl, blkidx)
			return xaAirOptLFmmScan(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				blkidx,
				alWrap((alTail(nr) + 1)),
				alCons(xaAirOptLFmmRewrite(blk, m, alHead(nr)), acc),
				true,
			)
		}
	}
}

// Fuses every branchy f64 min/max `br` of `fn` into l.fmin / l.fmax. It runs on the cleaned CFG (after
// xa-air-opt-l-fn-core: threaded joins, no dead arm code); a rewrite only drops edges (a duplicate one, or the edges to
// two arms the block replicates), so block ids stay valid. Arms left without a predecessor are pruned, and DCE drops
// each `l.fcmp` the `br` was its only use of.
func xaAirOptLFminmaxFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	if (alLen(blocks) <= 1) {
		return fn
	} else {
		r := xaAirOptLFmmScan(blocks, 0, alLen(blocks), xaAirFnValtbl(fn), xaAirFnBlkidx(fn), 0, nil, nil)
		if (alTail(r) == nil) {
			return fn
		} else {
			return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, xaAirListToVec(alHead(r)), xaAirFnBlkidx(fn))))
		}
	}
}

// Counts incoming edges into `!map` `pm` for every `blk-ref` operand in `args`, including the target each `sw-arm` wraps.
// !unique: pm: !map, -> !map
func xaAirOptLDpCountOps(args any, blkidx any, pm map[any]any) map[any]any {
	if (!pairp(args)) {
		return pm
	} else {
		o := alHead(args)
		tag := xaAirVOpTag(o)
		bref := func() any { if alEq(tag, alSym("sw-arm")) { return xaAirVOpArg2(o) }; return o }()
		tname := func() any { if (pairp(bref) && alEq(xaAirVOpTag(bref), alSym("blk-ref"))) { return xaAirVOpArg1(bref) }; return nil }()
		tid := func() any { if (tname == nil) { return nil }; return alGet(blkidx, tname) }()
		return xaAirOptLDpCountOps(
			alTail(args),
			blkidx,
			func() any {
				if (tid == nil) {
					return pm
				} else {
					c := alGet(pm, tid)
					return alPut(pm, tid, alWrap((func() any { if (c == nil) { return 0 }; return c }() + 1)))
				}
			}(),
		)
	}
}

// Scans instructions i..n-1 of a block to count abnormal edges (`h.case`/`h.catch.enter`) into `!map` `pm`.
// !unique: pm: !map, -> !map
func xaAirOptLDpCountInsts(insts []any, i int64, n int64, blkidx any, pm map[any]any) map[any]any {
	if (i >= n) {
		return pm
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		return xaAirOptLDpCountInsts(
			insts,
			alWrap((i + 1)),
			n,
			blkidx,
			func() any {
				if ((alLen(op) > 1) &&
					(alAt(op, 0) == 104) &&
					(alEqual(op, "h.case") || alEqual(op, "h.catch.enter"))) {
					return xaAirOptLDpCountOps(xaAirInstArgs(ins), blkidx, pm)
				} else {
					return pm
				}
			}(),
		)
	}
}

// Terminator-only incoming edge counter when caller already knows no handler/`h.case` inst targets exist.
// !unique: pm: !map, -> !map
func xaAirOptLDpPredCountsNoh(blocks []any, b int64, nb int64, blkidx any, pm map[any]any) map[any]any {
	if (b >= nb) {
		return pm
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		var pm1 map[any]any = func() any { if (b == 0) { return alPut(pm, 0, 2) }; return pm }() // !unique
		return xaAirOptLDpPredCountsNoh(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return pm1 }; return xaAirOptLDpCountOps(xaAirTermArgs(tm), blkidx, pm1) }(),
		)
	}
}

// Counts all incoming CFG edges for blocks b..nb-1 into `!map` `pm`; entry (0) and handler blocks are pinned to >= 2.
// !unique: pm: !map, -> !map
func xaAirOptLDpPredCounts(blocks []any, b int64, nb int64, blkidx any, pm map[any]any) map[any]any {
	if (b >= nb) {
		return pm
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		var pm1 map[any]any = xaAirOptLDpCountInsts(
			insts,
			0,
			alLen(insts),
			blkidx,
			func() any { if ((b == 0) || alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler"))) { return alPut(pm, b, 2) }; return pm }(),
		) // !unique
		return xaAirOptLDpPredCounts(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return pm1 }; return xaAirOptLDpCountOps(xaAirTermArgs(tm), blkidx, pm1) }(),
		)
	}
}

// True when SSA var `vx` is defined strictly after `vy` in RPO/instruction order (so `vy` dominates `vx`).
func xaAirOptLDpAfterP(vx any, vy any, valtbl any, rpoPos any) any {
	ex := xaAirVValEntry(vx, valtbl)
	ey := xaAirVValEntry(vy, valtbl)
	if ((ex == nil) || (ey == nil)) {
		return nil
	} else {
		rx := xaAirOptRnGet(rpoPos, nth(3, ex))
		ry := xaAirOptRnGet(rpoPos, nth(3, ey))
		return ((!(rx == nil)) && (!(ry == nil)) && ((rx > ry) || ((rx == ry) && (nth(4, ex) > nth(4, ey)))))
	}
}

// True when SSA var `v` has plain `i64` type and no special refinement facts.
func xaAirOptLDpPlainI64P(v any, valtbl any) any {
	e := xaAirVValEntry(v, valtbl)
	return alAnd(
		(!(e == nil)),
		func() any {
			return alAnd(xaAirVTypeIsP(nth(1, e), "i64"), func() any { return (nth(2, e) == nil) })
		},
	)
}

// Chooses `(from-var . rep-opnd)` for an `a == b` branch predicate on plain `i64` operands, else nil.
func xaAirOptLDpEqPair(a any, b any, valtbl any, rpoPos any) any {
	ta := xaAirVOpTag(a)
	tb := xaAirVOpTag(b)
	if (alEq(ta, alSym("var")) &&
		alEq(tb, alSym("imm-i")) &&
		alTruthy(func() any {
			k := xaAirVOpArg1(b)
			return alAnd(
				numberp(k),
				func() any {
					return alAnd((!f64p(k)), func() any { return xaAirLFixnumFits(k) })
				},
			)
		}()) &&
		alTruthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(a), valtbl))) {
		return alCons(xaAirVOpArg1(a), b)
	} else if (alEq(tb, alSym("var")) &&
		alEq(ta, alSym("imm-i")) &&
		alTruthy(func() any {
			k := xaAirVOpArg1(a)
			return alAnd(
				numberp(k),
				func() any {
					return alAnd((!f64p(k)), func() any { return xaAirLFixnumFits(k) })
				},
			)
		}()) &&
		alTruthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(b), valtbl))) {
		return alCons(xaAirVOpArg1(b), a)
	} else if (alEq(ta, alSym("var")) &&
		alEq(tb, alSym("var")) &&
		alTruthy(func() any {
			va := xaAirVOpArg1(a)
			vb := xaAirVOpArg1(b)
			return alAnd(
				(!(alEqual(va, vb))),
				func() any {
					return alAnd(xaAirOptLDpPlainI64P(va, valtbl), func() any { return xaAirOptLDpPlainI64P(vb, valtbl) })
				},
			)
		}())) {
		va := xaAirVOpArg1(a)
		vb := xaAirVOpArg1(b)
		if alTruthy(xaAirOptLDpAfterP(va, vb, valtbl, rpoPos)) {
			return alCons(va, b)
		} else if alTruthy(xaAirOptLDpAfterP(vb, va, valtbl, rpoPos)) {
			return alCons(vb, a)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when instruction `(op attrs)` is an AIR-L/SIMD non-call op that cannot trigger GC (plain ALU, load, store, etc.).
func xaAirOptLDpNoncallNogcP(op any, attrs any) any {
	return alOr(
		alEqual(op, "h.refine"),
		func() any {
			return alAnd(
				(!alTruthy(xaAirOptGvnSpecialAttrsP(attrs))),
				func() any {
					return alAnd(
						(alLen(op) >= 3),
						func() any {
							return alAnd(
								((alAt(op, 0) == 108) || (alAt(op, 0) == 118)),
								func() any {
									return alAnd(
										(alAt(op, 1) == 46),
										func() any {
											return func() any {
												info := xaAirOpInfo(op)
												return ((!(info == nil)) &&
													alEqual(nth(0, info), "l") &&
													((nth(4, info) & 156) == 0) &&
													((nth(5, info) & 193) == 0) &&
													(!(alEqual(op, "l.gc.check"))) &&
													(!(alEqual(op, "l.store.wb"))) &&
													(!(alEqual(op, "l.sys"))))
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

// True when `call.rt` has explicit `("nogc" t)`, zero GC/alloc/io effects, and no safepoint attribute.
func xaAirOptLDpNogcCallP(op any, attrs any) any {
	return alAnd(
		alEqual(op, "call.rt"),
		func() any {
			return alAnd(
				pairp(attrs),
				func() any {
					return alAnd(
						func() any {
							ng := xaAirVGetAttr(attrs, "nogc")
							return ((!(ng == nil)) && (!(alTail(ng) == nil)))
						}(),
						func() any {
							return (((alTail(xaAirVAttrEffMask(attrs, 0, nil)) & 28) == 0) &&
								(!(alTruthy(xaAirVHasAttrP(attrs, "safepoint")))))
						},
					)
				},
			)
		},
	)
}

// Key for pure `l.ptr.add` (base var + offset var/imm) or nil.
func xaAirOptLDpPtrKey(args any) any {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return nil
	} else {
		a := alHead(args)
		b := nth(1, args)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return nil
		} else {
			bn := xaAirVOpArg1(a)
			tb := xaAirVOpTag(b)
			if alEq(tb, alSym("var")) {
				return alCat("v", alStr(alLen(bn)), ":", bn, xaAirVOpArg1(b))
			} else if alEq(tb, alSym("imm-i")) {
				return alCat("i", alStr(xaAirVOpArg1(b)), ":", bn)
			} else {
				return nil
			}
		}
	}
}

// Key for pure `l.add` of an `i64` var and a small integer immediate, else nil.
func xaAirOptLDpAddKey(args any) any {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return nil
	} else {
		a := alHead(args)
		b := nth(1, args)
		if (alEq(xaAirVOpTag(a), alSym("var")) &&
			alEq(xaAirVOpTag(b), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(b)) &&
			(!f64p(xaAirVOpArg1(b)))) {
			return alCat(alStr(xaAirVOpArg1(b)), ":", xaAirVOpArg1(a))
		} else if (alEq(xaAirVOpTag(b), alSym("var")) &&
			alEq(xaAirVOpTag(a), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(a)) &&
			(!f64p(xaAirVOpArg1(a)))) {
			return alCat(alStr(xaAirVOpArg1(a)), ":", xaAirVOpArg1(b))
		} else {
			return nil
		}
	}
}

// Applies both global CSE substitutions (`gsubst`) and local path-conditioned substitutions (`lsubst`) to `ins`.
func xaAirOptLDpSubstInst(ins any, gsubst any, lsubst any) any {
	i1 := func() any { if (alLen(gsubst) == 0) { return ins }; return xaAirOptSubstInst(ins, gsubst) }()
	if (alLen(lsubst) == 0) {
		return i1
	} else {
		return xaAirOptSubstInst(i1, lsubst)
	}
}

// Applies both `gsubst` and `lsubst` to terminator `term`.
func xaAirOptLDpSubstTerm(term any, gsubst any, lsubst any) any {
	t1 := func() any { if (alLen(gsubst) == 0) { return term }; return xaAirOptSubstTerm(term, gsubst) }()
	if (alLen(lsubst) == 0) {
		return t1
	} else {
		return xaAirOptSubstTerm(t1, lsubst)
	}
}

// Records `ubnd` and `add1-of-zext32` metadata for a kept `l.add` instruction on `i64`.
func xaAirOptLDpAddMeta(d0 any, args any, ubnd any, zext32 any, add1 any) any {
	a := alHead(args)
	b := nth(1, args)
	av := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
	bv := func() any { if alEq(xaAirVOpTag(b), alSym("var")) { return xaAirVOpArg1(b) }; return nil }()
	ai := func() any { if alEq(xaAirVOpTag(a), alSym("imm-i")) { return xaAirVOpArg1(a) }; return nil }()
	bi := func() any { if alEq(xaAirVOpTag(b), alSym("imm-i")) { return xaAirVOpArg1(b) }; return nil }()
	baseV := func() any {
		if ((!(av == nil)) && numberp(bi) && (!f64p(bi))) {
			return av
		} else if ((!(bv == nil)) && numberp(ai) && (!f64p(ai))) {
			return bv
		} else {
			return nil
		}
	}()
	cImm := func() any {
		if ((!(av == nil)) && numberp(bi) && (!f64p(bi))) {
			return bi
		} else if ((!(bv == nil)) && numberp(ai) && (!f64p(ai))) {
			return ai
		} else {
			return nil
		}
	}()
	ub0 := func() any { if (baseV == nil) { return nil }; return alGet(ubnd, baseV) }()
	ubnd1 := func() any { if ((!(ub0 == nil)) && (cImm >= 0) && ((ub0 + cImm) <= 4294967295)) { return alPut(ubnd, d0, (ub0 + cImm)) }; return ubnd }()
	add11 := func() any { if ((!(baseV == nil)) && (cImm == 1) && alHas(zext32, baseV)) { return alPut(add1, d0, baseV) }; return add1 }()
	return alCons(ubnd1, add11)
}

// True when `(op args)` produces a value proven in `[0, 4294967295]` (u32-bounded).
func xaAirOptLDpU32OpP(op any, args any, valtbl any) any {
	return alOr(
		alAnd(
			alEqual(op, "l.zext"),
			func() any {
				return alAnd(
					pairp(args),
					func() any {
						return alAnd(
							pairp(alTail(args)),
							func() any {
								return func() any {
									sty := alStr(xaAirVOpType(nth(1, args), valtbl))
									return (alEqual(sty, "i32") || alEqual(sty, "i16") || alEqual(sty, "i8") || alEqual(sty, "b1"))
								}()
							},
						)
					},
				)
			},
		),
		func() any {
			return alAnd(
				alEqual(op, "l.and"),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(
								pairp(alTail(args)),
								func() any {
									return func() any {
										b := nth(1, args)
										return (alEq(xaAirVOpTag(b), alSym("imm-i")) &&
											numberp(xaAirVOpArg1(b)) &&
											(!f64p(xaAirVOpArg1(b))) &&
											(xaAirVOpArg1(b) >= 0) &&
											(xaAirVOpArg1(b) <= 4294967295))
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

// Empty 8-slot dom-prop state `#(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`.
// local
func xaAirOptLDpEmptySt() any {
	return []any{
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	}
}

// True when no instruction in `insts[i..n)` can trigger GC or a safepoint (allows preserving `ptr-m` across `idom`).
// local
func xaAirOptLDpBlkNogcP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		attrs := xaAirInstAttrs(ins)
		if (alTruthy(xaAirOptLDpNoncallNogcP(op, attrs)) || alTruthy(xaAirOptLDpNogcCallP(op, attrs))) {
			return xaAirOptLDpBlkNogcP(insts, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// True when every block in `blocks[b..nb)` is completely GC-free (no safepoints, allocs, or GC calls).
// local
func xaAirOptLDpFnNogcP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return true
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirOptLDpBlkNogcP(insts, 0, alLen(insts))) {
			return xaAirOptLDpFnNogcP(blocks, alWrap((b + 1)), nb)
		} else {
			return nil
		}
	}
}

// Strips mutable CSE maps from `st`; keeps pure `ptr-m`/`add-m` across `idom`/loops in GC-free `no-tc` functions
// and preserves immutable `s104:`/`ref:`/`vl:` facts across all dominator merges.
// local
func xaAirOptLDpPureSt(st any, nogcNotcP any) any {
	pm := alAt(st, 4)
	am := alAt(st, 5)
	pm1 := func() any {
		if alTruthy(nogcNotcP) {
			return pm
		} else if (alLen(pm) == 0) {
			return pm
		} else {
			return xaAirOptDpKeepPtrInv2(pm)
		}
	}()
	am1 := func() any {
		if alTruthy(nogcNotcP) {
			return am
		} else if (alLen(am) == 0) {
			return am
		} else {
			return xaAirOptDpKeepVl(am)
		}
	}()
	return []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3), pm1, am1, alAt(st, 6), alAt(st, 7)}
}

// True when `opnd` is an `i64` SSA variable or signed 64-bit integer immediate.
func xaAirOptLDpI64OpP(opnd any, valtbl any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		return xaAirOptKbWordP(xaAirVOpArg1(opnd))
	} else if alEq(tg, alSym("var")) {
		return xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(opnd), valtbl), "i64")
	} else {
		return nil
	}
}

// Signed interval `(lo . hi)` (nil = unbounded) for an `i64` operand under `srng`, else nil.
func xaAirOptLDpOpSrng(opnd any, srng any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		if alTruthy(xaAirOptKbWordP(k)) {
			return alCons(k, k)
		} else {
			return nil
		}
	} else if alEq(tg, alSym("var")) {
		return alGet(srng, xaAirVOpArg1(opnd))
	} else {
		return nil
	}
}

// Intersects `[nlo, nhi]` into `srng[vn]` (ignoring contradictory intervals where `lo > hi` and skipping no-op puts).
func xaAirOptLDpSrngTighten(srng any, vn any, nlo any, nhi any) any {
	if ((nlo == nil) && (nhi == nil)) {
		return srng
	} else {
		old := alGet(srng, vn)
		olo := func() any { if (old == nil) { return nil }; return alHead(old) }()
		ohi := func() any { if (old == nil) { return nil }; return alTail(old) }()
		lo := func() any {
			if (olo == nil) {
				return nlo
			} else if (nlo == nil) {
				return olo
			} else if (nlo > olo) {
				return nlo
			} else {
				return olo
			}
		}()
		hi := func() any {
			if (ohi == nil) {
				return nhi
			} else if (nhi == nil) {
				return ohi
			} else if (nhi < ohi) {
				return nhi
			} else {
				return ohi
			}
		}()
		if ((!(lo == nil)) && (!(hi == nil)) && (lo > hi)) {
			return srng
		} else if ((!(old == nil)) && alEqual(lo, olo) && alEqual(hi, ohi)) {
			return srng
		} else {
			return alPut(srng, vn, alCons(lo, hi))
		}
	}
}

// Wrapping-safe signed interval shift by constant `delta` (`var + delta` on 64-bit signed i64).
// Pre-checks operand bounds before adding so intermediate sums never exceed signed 64-bit range.
// local
func xaAirOptLDpSrngShift(old any, delta any) any {
	if ((old == nil) || (!alTruthy(xaAirOptKbWordP(delta)))) {
		return nil
	} else {
		olo := alHead(old)
		ohi := alTail(old)
		if (((!(olo == nil)) && (!alTruthy(xaAirOptKbWordP(olo)))) ||
			((!(ohi == nil)) && (!alTruthy(xaAirOptKbWordP(ohi)))) ||
			((!(olo == nil)) && (!(ohi == nil)) && (olo > ohi))) {
			return nil
		} else if (delta == 0) {
			return old
		} else if (delta < 0) {
			if ((!(olo == nil)) && (olo >= (-9223372036854775808 - delta))) {
				lo := (olo + delta)
				hi := func() any { if (ohi == nil) { return (9223372036854775807 + delta) }; return (ohi + delta) }()
				if (lo <= hi) {
					return alCons(lo, hi)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			if ((!(ohi == nil)) && (ohi <= (9223372036854775807 - delta))) {
				lo := func() any { if (olo == nil) { return (-9223372036854775808 + delta) }; return (olo + delta) }()
				hi := (ohi + delta)
				if (lo <= hi) {
					return alCons(lo, hi)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Updates `srng` for one `i64`-producing instruction (`l.add`/`l.sub`/`l.and`/`l.zext`/`l.shl`/`l.shr`/`l.ctz`/`l.clz`/`l.popcnt`).
func xaAirOptLDpSrngInst(d0 any, op any, args any, valtbl any, srng any) any {
	c2 := func() any { if ((alLen(op) >= 5) && (alAt(op, 0) == 108) && (alAt(op, 1) == 46)) { return alAt(op, 2) }; return 0 }()
	if (!((c2 == 97) ||
		(c2 == 115) ||
		(c2 == 122) ||
		(c2 == 99) ||
		(c2 == 112) ||
		(c2 == 110) ||
		(c2 == 118))) {
		return srng
	} else if alEqual(op, "l.val.bits") {
		if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
			vn := xaAirVOpArg1(alHead(args))
			fs := xaAirVValFacts(vn, valtbl)
			rg := func() any { if alTruthy(xaAirVHasFactP(fs, "fix")) { return xaAirOptKbParamRng(fs) }; return nil }()
			if ((!(rg == nil)) &&
				((alHead(rg) * 8) >= -9223372036854775808) &&
				((alTail(rg) * 8) <= 9223372036854775807)) {
				return alPut(srng, d0, alCons((alHead(rg) * 8), (alTail(rg) * 8)))
			} else {
				return srng
			}
		} else {
			return srng
		}
	} else if (alEqual(op, "l.ctz") || alEqual(op, "l.clz") || alEqual(op, "l.popcnt")) {
		return alPut(srng, d0, alCons(0, 64))
	} else if (alEqual(op, "l.neg") && pairp(args)) {
		old := xaAirOptLDpOpSrng(alHead(args), srng)
		if ((!(old == nil)) &&
			(!(alHead(old) == nil)) &&
			(!(alTail(old) == nil)) &&
			(alHead(old) > -9223372036854775808)) {
			return alPut(srng, d0, alCons((0 - alTail(old)), (0 - alHead(old))))
		} else {
			return srng
		}
	} else if (!(pairp(args) && pairp(alTail(args)))) {
		return srng
	} else if (alEqual(op, "l.add") || alEqual(op, "l.sub")) {
		a := alHead(args)
		b := nth(1, args)
		subP := alEqual(op, "l.sub")
		ta := xaAirVOpTag(a)
		tb := xaAirVOpTag(b)
		if (alEq(ta, alSym("imm-i")) &&
			alEq(tb, alSym("imm-i")) &&
			alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a))) &&
			alTruthy(xaAirOptKbWordP(xaAirVOpArg1(b)))) {
			v := xaAirOptKbWrap(func() any { if alTruthy(subP) { return (xaAirVOpArg1(a) - xaAirVOpArg1(b)) }; return (xaAirVOpArg1(a) + xaAirVOpArg1(b)) }())
			return alPut(srng, d0, alCons(v, v))
		} else if (alEq(ta, alSym("var")) &&
			alEq(tb, alSym("imm-i")) &&
			alTruthy(xaAirOptKbWordP(xaAirVOpArg1(b)))) {
			k := xaAirVOpArg1(b)
			r := func() any {
				if (alTruthy(subP) && (k == -9223372036854775808)) {
					return nil
				} else {
					return xaAirOptLDpSrngShift(
						alGet(srng, xaAirVOpArg1(a)),
						func() any { if alTruthy(subP) { return (0 - k) }; return k }(),
					)
				}
			}()
			if (r == nil) {
				return srng
			} else {
				return alPut(srng, d0, r)
			}
		} else if ((!alTruthy(subP)) &&
			alEq(tb, alSym("var")) &&
			alEq(ta, alSym("imm-i")) &&
			alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a)))) {
			r := xaAirOptLDpSrngShift(alGet(srng, xaAirVOpArg1(b)), xaAirVOpArg1(a))
			if (r == nil) {
				return srng
			} else {
				return alPut(srng, d0, r)
			}
		} else if (alEq(ta, alSym("var")) && alEq(tb, alSym("var"))) {
			r := xaAirOptLDpSrngBinop(subP, alGet(srng, xaAirVOpArg1(a)), alGet(srng, xaAirVOpArg1(b)))
			if (r == nil) {
				return srng
			} else {
				return alPut(srng, d0, r)
			}
		} else {
			return srng
		}
	} else if alEqual(op, "l.and") {
		a := alHead(args)
		b := nth(1, args)
		k := func() any {
			if (alEq(xaAirVOpTag(b), alSym("imm-i")) &&
				alTruthy(xaAirOptKbWordP(xaAirVOpArg1(b))) &&
				(xaAirVOpArg1(b) >= 0)) {
				return xaAirVOpArg1(b)
			} else if (alEq(xaAirVOpTag(a), alSym("imm-i")) &&
				alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a))) &&
				(xaAirVOpArg1(a) >= 0)) {
				return xaAirVOpArg1(a)
			} else {
				return nil
			}
		}()
		if (k == nil) {
			return srng
		} else {
			return alPut(srng, d0, alCons(0, k))
		}
	} else if alEqual(op, "l.zext") {
		w := xaAirOptKbWidth(xaAirVOpType(nth(1, args), valtbl))
		if (w > 0) {
			return alPut(srng, d0, alCons(0, (xaAirOptKbPow2(w) - 1)))
		} else {
			return srng
		}
	} else if alEqual(op, "l.sext") {
		w := xaAirOptKbWidth(xaAirVOpType(nth(1, args), valtbl))
		if (w > 0) {
			h := xaAirOptKbPow2(alWrap((w - 1)))
			return alPut(srng, d0, alCons((0 - h), (h - 1)))
		} else {
			return srng
		}
	} else if (alEqual(op, "l.shl") &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		alTruthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1, args))))) {
		k := xaAirOptKbShcount(xaAirVOpArg1(nth(1, args)))
		old := alGet(srng, xaAirVOpArg1(alHead(args)))
		if ((!(old == nil)) && (!(alHead(old) == nil)) && (!(alTail(old) == nil)) && (k <= 62)) {
			p2 := xaAirOptKbPow2(k)
			lo := (alHead(old) * p2)
			hi := (alTail(old) * p2)
			if ((lo >= -9223372036854775808) && (hi <= 9223372036854775807)) {
				return alPut(srng, d0, alCons(lo, hi))
			} else {
				return srng
			}
		} else {
			return srng
		}
	} else if (alEqual(op, "l.sar") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		alTruthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1, args))))) {
		k := xaAirOptKbShcount(xaAirVOpArg1(nth(1, args)))
		old := xaAirOptLDpOpSrng(alHead(args), srng)
		lo0 := func() any { if ((!(old == nil)) && (!(alHead(old) == nil))) { return alHead(old) }; return -9223372036854775808 }()
		hi0 := func() any { if ((!(old == nil)) && (!(alTail(old) == nil))) { return alTail(old) }; return 9223372036854775807 }()
		return alPut(srng, d0, alCons(xaAirDpSarExact(lo0, k), xaAirDpSarExact(hi0, k)))
	} else if (alEqual(op, "l.shr") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		alTruthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1, args))))) {
		k := xaAirOptKbShcount(xaAirVOpArg1(nth(1, args)))
		if (k >= 1) {
			old := xaAirOptLDpOpSrng(alHead(args), srng)
			nn := ((!(old == nil)) && (!(alHead(old) == nil)) && (alHead(old) >= 0))
			nlo := func() any { if alTruthy(nn) { return xaAirOptKbShr(alHead(old), k) }; return 0 }()
			nhi := func() any { if (alTruthy(nn) && (!(alTail(old) == nil))) { return xaAirOptKbShr(alTail(old), k) }; return (xaAirOptKbPow2(alWrap((64 - k))) - 1) }()
			return alPut(srng, d0, alCons(nlo, nhi))
		} else {
			return srng
		}
	} else {
		return srng
	}
}

// Evaluates an `i64` comparison `op` on intervals `ra`/`rb`; returns `'true`, `'false`, or nil.
func xaAirOptLDpEvalSrngCmp(op any, a any, b any, srng any) any {
	ra := xaAirOptLDpOpSrng(a, srng)
	rb := xaAirOptLDpOpSrng(b, srng)
	if ((ra == nil) && (rb == nil)) {
		return nil
	} else {
		alo := func() any { if (ra == nil) { return nil }; return alHead(ra) }()
		ahi := func() any { if (ra == nil) { return nil }; return alTail(ra) }()
		blo := func() any { if (rb == nil) { return nil }; return alHead(rb) }()
		bhi := func() any { if (rb == nil) { return nil }; return alTail(rb) }()
		nn := ((!(alo == nil)) && (alo >= 0) && (!(blo == nil)) && (blo >= 0))
		sop := func() any {
			if (alTruthy(nn) && alEqual(op, "l.ult")) {
				return "l.lt"
			} else if (alTruthy(nn) && alEqual(op, "l.ule")) {
				return "l.le"
			} else if (alTruthy(nn) && alEqual(op, "l.ugt")) {
				return "l.gt"
			} else if (alTruthy(nn) && alEqual(op, "l.uge")) {
				return "l.ge"
			} else {
				return op
			}
		}()
		if alEqual(sop, "l.lt") {
			if ((!(ahi == nil)) && (!(blo == nil)) && (ahi < blo)) {
				return alSym("true")
			} else if ((!(alo == nil)) && (!(bhi == nil)) && (alo >= bhi)) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(sop, "l.le") {
			if ((!(ahi == nil)) && (!(blo == nil)) && (ahi <= blo)) {
				return alSym("true")
			} else if ((!(alo == nil)) && (!(bhi == nil)) && (alo > bhi)) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(sop, "l.gt") {
			if ((!(alo == nil)) && (!(bhi == nil)) && (alo > bhi)) {
				return alSym("true")
			} else if ((!(ahi == nil)) && (!(blo == nil)) && (ahi <= blo)) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(sop, "l.ge") {
			if ((!(alo == nil)) && (!(bhi == nil)) && (alo >= bhi)) {
				return alSym("true")
			} else if ((!(ahi == nil)) && (!(blo == nil)) && (ahi < blo)) {
				return alSym("false")
			} else {
				return nil
			}
		} else if (alEqual(sop, "l.eq") || alEqual(sop, "l.ne")) {
			eqp := alEqual(sop, "l.eq")
			if ((!(alo == nil)) &&
				(!(ahi == nil)) &&
				(!(blo == nil)) &&
				(!(bhi == nil)) &&
				(alo == ahi) &&
				(blo == bhi) &&
				(alo == blo)) {
				if alTruthy(eqp) {
					return alSym("true")
				} else {
					return alSym("false")
				}
			} else if (((!(ahi == nil)) && (!(blo == nil)) && (ahi < blo)) ||
				((!(bhi == nil)) && (!(alo == nil)) && (bhi < alo))) {
				if alTruthy(eqp) {
					return alSym("false")
				} else {
					return alSym("true")
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Logical negation of a comparison opcode string for false-edge refinement.
func xaAirOptLDpNegCmp(op any) any {
	if alEqual(op, "l.lt") {
		return "l.ge"
	} else if alEqual(op, "l.ge") {
		return "l.lt"
	} else if alEqual(op, "l.le") {
		return "l.gt"
	} else if alEqual(op, "l.gt") {
		return "l.le"
	} else if alEqual(op, "l.ult") {
		return "l.uge"
	} else if alEqual(op, "l.uge") {
		return "l.ult"
	} else if alEqual(op, "l.ule") {
		return "l.ugt"
	} else if alEqual(op, "l.ugt") {
		return "l.ule"
	} else if alEqual(op, "l.eq") {
		return "l.ne"
	} else if alEqual(op, "l.ne") {
		return "l.eq"
	} else {
		return ""
	}
}

// Refines `srng` from an `i64` comparison `(op a b)` holding with polarity `pol`.
func xaAirOptLDpSrngEdge(cinfo any, pol any, valtbl any, srng any) any {
	a := nth(1, cinfo)
	b := nth(2, cinfo)
	ra := xaAirOptLDpOpSrng(a, srng)
	rb := xaAirOptLDpOpSrng(b, srng)
	if (((ra == nil) && (rb == nil)) ||
		(!(alTruthy(xaAirOptLDpI64OpP(a, valtbl)) && alTruthy(xaAirOptLDpI64OpP(b, valtbl))))) {
		return srng
	} else {
		op0 := alHead(cinfo)
		op := func() any { if alTruthy(pol) { return op0 }; return xaAirOptLDpNegCmp(op0) }()
		av := func() any { if (alEq(xaAirVOpTag(a), alSym("var")) && alTruthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(a), valtbl))) { return xaAirVOpArg1(a) }; return nil }()
		bv := func() any { if (alEq(xaAirVOpTag(b), alSym("var")) && alTruthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(b), valtbl))) { return xaAirVOpArg1(b) }; return nil }()
		alo := func() any { if (ra == nil) { return nil }; return alHead(ra) }()
		ahi := func() any { if (ra == nil) { return nil }; return alTail(ra) }()
		blo := func() any { if (rb == nil) { return nil }; return alHead(rb) }()
		bhi := func() any { if (rb == nil) { return nil }; return alTail(rb) }()
		if alEqual(op, "l.lt") {
			s1 := func() any { if (alTruthy(av) && (!(bhi == nil)) && (bhi > -9223372036854775808)) { return xaAirOptLDpSrngTighten(srng, av, nil, (bhi - 1)) }; return srng }()
			if (alTruthy(bv) && (!(alo == nil)) && (alo < 9223372036854775807)) {
				return xaAirOptLDpSrngTighten(s1, bv, (alo + 1), nil)
			} else {
				return s1
			}
		} else if alEqual(op, "l.le") {
			s1 := func() any { if (alTruthy(av) && (!(bhi == nil))) { return xaAirOptLDpSrngTighten(srng, av, nil, bhi) }; return srng }()
			if (alTruthy(bv) && (!(alo == nil))) {
				return xaAirOptLDpSrngTighten(s1, bv, alo, nil)
			} else {
				return s1
			}
		} else if alEqual(op, "l.gt") {
			return xaAirOptLDpSrngEdge([]any{"l.lt", b, a}, true, valtbl, srng)
		} else if alEqual(op, "l.ge") {
			return xaAirOptLDpSrngEdge([]any{"l.le", b, a}, true, valtbl, srng)
		} else if alEqual(op, "l.ult") {
			s1 := func() any {
				if (alTruthy(av) &&
					(!(blo == nil)) &&
					(blo >= 0) &&
					(!(bhi == nil)) &&
					(bhi >= 1) &&
					(bhi <= 9223372036854775807)) {
					return xaAirOptLDpSrngTighten(srng, av, 0, (bhi - 1))
				} else {
					return srng
				}
			}()
			if (alTruthy(bv) &&
				(!(alo == nil)) &&
				(alo >= 0) &&
				(!(blo == nil)) &&
				(blo >= 0) &&
				(alo < 9223372036854775807)) {
				return xaAirOptLDpSrngTighten(s1, bv, (alo + 1), nil)
			} else {
				return s1
			}
		} else if alEqual(op, "l.ule") {
			s1 := func() any {
				if (alTruthy(av) &&
					(!(blo == nil)) &&
					(blo >= 0) &&
					(!(bhi == nil)) &&
					(bhi >= 0) &&
					(bhi <= 9223372036854775807)) {
					return xaAirOptLDpSrngTighten(srng, av, 0, bhi)
				} else {
					return srng
				}
			}()
			if (alTruthy(bv) && (!(alo == nil)) && (alo >= 0) && (!(blo == nil)) && (blo >= 0)) {
				return xaAirOptLDpSrngTighten(s1, bv, alo, nil)
			} else {
				return s1
			}
		} else if alEqual(op, "l.ugt") {
			s1 := func() any {
				if (alTruthy(bv) &&
					(!(alo == nil)) &&
					(alo >= 0) &&
					(!(ahi == nil)) &&
					(ahi >= 1) &&
					(ahi <= 9223372036854775807)) {
					return xaAirOptLDpSrngTighten(srng, bv, 0, (ahi - 1))
				} else {
					return srng
				}
			}()
			if (alTruthy(av) &&
				(!(alo == nil)) &&
				(alo >= 0) &&
				(!(blo == nil)) &&
				(blo >= 0) &&
				(blo < 9223372036854775807)) {
				return xaAirOptLDpSrngTighten(s1, av, (blo + 1), nil)
			} else {
				return s1
			}
		} else if alEqual(op, "l.uge") {
			s1 := func() any {
				if (alTruthy(bv) &&
					(!(alo == nil)) &&
					(alo >= 0) &&
					(!(ahi == nil)) &&
					(ahi >= 0) &&
					(ahi <= 9223372036854775807)) {
					return xaAirOptLDpSrngTighten(srng, bv, 0, ahi)
				} else {
					return srng
				}
			}()
			if (alTruthy(av) && (!(alo == nil)) && (alo >= 0) && (!(blo == nil)) && (blo >= 0)) {
				return xaAirOptLDpSrngTighten(s1, av, blo, nil)
			} else {
				return s1
			}
		} else if alEqual(op, "l.eq") {
			s1 := func() any { if (alTruthy(av) && (!(rb == nil))) { return xaAirOptLDpSrngTighten(srng, av, blo, bhi) }; return srng }()
			if (alTruthy(bv) && (!(ra == nil))) {
				return xaAirOptLDpSrngTighten(s1, bv, alo, ahi)
			} else {
				return s1
			}
		} else {
			return srng
		}
	}
}

// Key for pure `l.add`/`l.sub` of an `i64` var and an integer immediate, normalized to `delta:var`.
// local
func xaAirOptLDpSubKey(args any) any {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
		k := xaAirVOpArg1(nth(1, args))
		if (alTruthy(xaAirOptKbWordP(k)) && (k > -9223372036854775808)) {
			return alCat(alStr((0 - k)), ":", xaAirVOpArg1(alHead(args)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when every predecessor of `tid` in `ps` is either `from-b` or dominated by `tid` (backedge).
// local
func xaAirOptLDpAllEntryOrBeP(ps any, fromB any, tid any, idom any) any {
	if (ps == nil) {
		return true
	} else if ((alHead(ps) == fromB) || alTruthy(xaAirVDomP(tid, alHead(ps), idom))) {
		return xaAirOptLDpAllEntryOrBeP(alTail(ps), fromB, tid, idom)
	} else {
		return nil
	}
}

// True when `from-b -> tid` is the unique non-backedge entry into natural loop header `tid`.
func xaAirOptLDpLoopEntryP(fromB any, tid any, predsM any, idom any) any {
	return alAnd(
		alEqual(alGet(idom, tid), fromB),
		func() any {
			return func() any {
				ps := alGet(predsM, tid)
				return alAnd(
					pairp(ps),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVDomP(tid, fromB, idom)))),
							func() any {
								return xaAirOptLDpAllEntryOrBeP(ps, fromB, tid, idom)
							},
						)
					},
				)
			}()
		},
	)
}

// Walks instructions i..n-1 of one block updating local state `st = #(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`
// and global CSE map `gsubst`. Returns `(new-insts st1 gsubst1 chg)`.
func xaAirOptLDpInsts(insts []any, i int64, n int64, st any, gsubst any, valtbl any, noTcP any, blocks any, shl3Bad any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			st,
			gsubst,
			chg,
			shl3Bad,
		}
	} else {
		lsubst := alAt(st, 0)
		ubnd := alAt(st, 1)
		zext32 := alAt(st, 2)
		add1 := alAt(st, 3)
		ptrM := alAt(st, 4)
		addM := alAt(st, 5)
		cmpM := alAt(st, 6)
		srng := alAt(st, 7)
		orig := alVecRef(insts, i)
		ins := xaAirOptLDpSubstInst(orig, gsubst, lsubst)
		subChg := alOr(chg, func() any { return (!(alEq(orig, ins))) })
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty0 := func() any { if alTruthy(one) { return xaAirVParamType(alHead(dsts)) }; return "" }()
		dty := func() any { if stringp(dty0) { return dty0 }; return alStr(dty0) }()
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		facts := xaAirInstFacts(ins)
		hasPtr := (alLen(ptrM) > 0)
		hasAdd := (alLen(addM) > 0)
		keepPtr := func() any { if (alTruthy(hasPtr) || alTruthy(hasAdd)) { return xaAirOptLDpNoncallNogcP(op, attrs) }; return true }()
		keepAdd := alOr(
			keepPtr,
			func() any {
				return alAnd(noTcP, func() any { return xaAirOptLDpNogcCallP(op, attrs) })
			},
		)
		ptrM0a := func() any { if ((!alTruthy(hasPtr)) || alTruthy(keepPtr)) { return ptrM }; return xaAirOptDpKeepPtrInv2(ptrM) }()
		refSrc := func() any {
			if (alTruthy(one) &&
				alEqual(op, "h.refine") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return xaAirVOpArg1(alHead(args))
			} else if (alTruthy(one) &&
				alEqual(dty, "val") &&
				alEqual(op, "call.rt") &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
				alTruthy(func() any {
					rtn := xaAirVCalleeName(args)
					return alOr(
						xaAirOptDpLenPresRtP(rtn),
						func() any {
							return ((alEqual(rtn, "rt_fbip_vec_set") || alEqual(rtn, "rt_b_vec_set")) &&
								alHas(ptrM0a, alCat("s104:", xaAirOptDpRefGet(xaAirVOpArg1(nth(1, args)), ptrM0a))))
						},
					)
				}())) {
				return xaAirVOpArg1(nth(1, args))
			} else {
				return nil
			}
		}()
		ptrM0 := func() any {
			if (refSrc == nil) {
				return ptrM0a
			} else {
				p0 := alPut(ptrM0a, alCat("ref:", d0), xaAirOptDpRefGet(refSrc, ptrM0a))
				lb := func() any { if alEqual(op, "h.refine") { return alGet(ptrM0a, alCat("lbv:", refSrc)) }; return nil }()
				if (lb == nil) {
					return p0
				} else {
					return alPut(p0, alCat("lbv:", d0), lb)
				}
			}
		}()
		addM0 := func() any { if ((!alTruthy(hasAdd)) || alTruthy(keepAdd)) { return addM }; return xaAirOptDpKeepVl(addM) }()
		srng1 := func() any { if (alTruthy(one) && alEqual(dty, "i64")) { return xaAirOptLDpSrngInst(d0, op, args, valtbl, srng) }; return srng }()
		dpEx := func() any { if (alTruthy(one) && alEqual(dty, "i64")) { return xaAirOptDpTrackI64(d0, op, args, valtbl, ptrM0, srng1) }; return nil }()
		ptrM1a := func() any { if (dpEx == nil) { return ptrM0 }; return alHead(dpEx) }()
		ptrM1 := func() any { if alTruthy(one) { return xaAirOptDpTrackRel(d0, dty, op, args, valtbl, ptrM1a) }; return ptrM1a }()
		srng2 := func() any { if (dpEx == nil) { return srng1 }; return alTail(dpEx) }()
		fsub := xaAirOptDpFastSub(one, op, dty, args, facts, attrs, valtbl, ptrM1, addM0)
		keepAcc := func() any {
			if alTruthy(chg) {
				return alCons(ins, acc)
			} else if alTruthy(subChg) {
				return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		if (!(fsub == nil)) {
			ft := alHead(fsub)
			fv := alTail(fsub)
			if alEq(ft, alSym("imm")) {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, alPut(srng2, d0, alCons(fv, fv))},
					alPut(gsubst, d0, []any{alSym("imm-i"), fv}),
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else if alEq(ft, alSym("hit")) {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2},
					alPut(gsubst, d0, []any{alSym("var"), fv}),
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, alPut(addM0, fv, d0), cmpM, srng2},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					keepAcc,
					subChg,
				)
			}
		} else if (alTruthy(one) &&
			alEqual(op, "l.i64.to.ptr") &&
			alEqual(dty, "ptr") &&
			(facts == nil) &&
			(attrs == nil) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
			pk := alCat("pfi:", xaAirVOpArg1(alHead(args)))
			hit := alGet(ptrM1, pk)
			if (!(hit == nil)) {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng},
					alPut(gsubst, d0, []any{alSym("var"), hit}),
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, alPut(ptrM1, pk, d0), addM0, cmpM, srng},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					keepAcc,
					subChg,
				)
			}
		} else if (alTruthy(one) &&
			alEqual(op, "l.ptr.add") &&
			alEqual(dty, "ptr") &&
			(facts == nil) &&
			(attrs == nil)) {
			pk := xaAirOptLDpPtrKey(args)
			hit := func() any { if (pk == nil) { return nil }; return alGet(ptrM1, pk) }()
			if (!(hit == nil)) {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng},
					alPut(gsubst, d0, []any{alSym("var"), hit}),
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{
						lsubst,
						ubnd,
						zext32,
						add1,
						func() any { if (pk == nil) { return ptrM1 }; return alPut(ptrM1, pk, d0) }(),
						addM0,
						cmpM,
						srng,
					},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					keepAcc,
					subChg,
				)
			}
		} else if (alTruthy(one) &&
			(alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			alEqual(dty, "i64") &&
			(facts == nil) &&
			(attrs == nil)) {
			ak := func() any { if alEqual(op, "l.add") { return xaAirOptLDpAddKey(args) }; return xaAirOptLDpSubKey(args) }()
			hit := func() any { if (ak == nil) { return nil }; return alGet(addM0, ak) }()
			if (!(hit == nil)) {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2},
					alPut(gsubst, d0, []any{alSym("var"), hit}),
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else {
				am := func() any { if alEqual(op, "l.add") { return xaAirOptLDpAddMeta(d0, args, ubnd, zext32, add1) }; return alCons(ubnd, add1) }()
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{
						lsubst,
						alHead(am),
						zext32,
						alTail(am),
						ptrM1,
						func() any { if (ak == nil) { return addM0 }; return alPut(addM0, ak, d0) }(),
						cmpM,
						srng2,
					},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad,
					keepAcc,
					subChg,
				)
			}
		} else if (alTruthy(one) && alEqual(dty, "i64") && alTruthy(xaAirOptLDpU32OpP(op, args, valtbl))) {
			return xaAirOptLDpInsts(
				insts,
				alWrap((i + 1)),
				n,
				[]any{lsubst, ubnd, alPut(zext32, d0, true), add1, ptrM1, addM0, cmpM, srng2},
				gsubst,
				valtbl,
				noTcP,
				blocks,
				shl3Bad,
				keepAcc,
				subChg,
			)
		} else if (alTruthy(one) && alEqual(dty, "b1") && pairp(args) && pairp(alTail(args))) {
			a0 := alHead(args)
			a1 := nth(1, args)
			ubHit := alAnd(
				(alLen(ubnd) > 0),
				func() any {
					return alAnd(
						(alEqual(op, "l.ugt") || alEqual(op, "l.ule")),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(a0), alSym("var")),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(a1), alSym("imm-i")),
										func() any {
											return func() any {
												u := alGet(ubnd, xaAirVOpArg1(a0))
												m := xaAirVOpArg1(a1)
												return ((!(u == nil)) && numberp(m) && (!f64p(m)) && (m >= u))
											}()
										},
									)
								},
							)
						},
					)
				},
			)
			i64Cmp := alAnd(
				(!alTruthy(ubHit)),
				func() any {
					return alAnd(
						xaAirOptLSrCmpAttrsOkP(attrs),
						func() any {
							return alAnd(
								xaAirOptLCmpOpP(op),
								func() any {
									return alAnd(xaAirOptLDpI64OpP(a0, valtbl), func() any { return xaAirOptLDpI64OpP(a1, valtbl) })
								},
							)
						},
					)
				},
			)
			sev0 := func() any {
				if (alTruthy(i64Cmp) &&
					((alLen(srng) > 0) ||
						(alEq(xaAirVOpTag(a0), alSym("imm-i")) && alEq(xaAirVOpTag(a1), alSym("imm-i"))))) {
					return xaAirOptLDpEvalSrngCmp(op, a0, a1, srng)
				} else {
					return nil
				}
			}()
			sev := func() any {
				if (!(sev0 == nil)) {
					return sev0
				} else if (alTruthy(i64Cmp) && alEqual(op, "l.ult") && alTruthy(xaAirOptDpEvalRelUlt(a0, a1, ptrM1))) {
					return alSym("true")
				} else if (alTruthy(i64Cmp) &&
					alEqual(op, "l.ult") &&
					(alLen(srng) > 0) &&
					alTruthy(xaAirDpUltNonnegAddP(a0, a1, srng, blocks, valtbl))) {
					return alSym("false")
				} else {
					return nil
				}
			}()
			shl3P := func() any { if (alTruthy(ubHit) || (!(sev == nil))) { return alCons(shl3Bad, nil) }; return xaAirOptDpCmpShl3Lazy(op, a0, a1, attrs, ptrM1, blocks, shl3Bad) }()
			shl3Bad1 := alHead(shl3P)
			shl3Rw := alTail(shl3P)
			if alTruthy(ubHit) {
				truth := alEqual(op, "l.ule")
				nins := xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, truth)
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{
						lsubst,
						ubnd,
						zext32,
						add1,
						ptrM1,
						addM0,
						alPut(cmpM, d0, alCons(alSym("const"), truth)),
						srng,
					},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad1,
					alCons(nins, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else if (!(sev == nil)) {
				truth := alEq(sev, alSym("true"))
				nins := xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), attrs, truth)
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{
						lsubst,
						ubnd,
						zext32,
						add1,
						ptrM1,
						addM0,
						alPut(cmpM, d0, alCons(alSym("const"), truth)),
						srng,
					},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad1,
					alCons(nins, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else if (!(shl3Rw == nil)) {
				nins := xaAirMkInst(
					dsts,
					nth(0, shl3Rw),
					[]any{nth(1, shl3Rw), nth(2, shl3Rw)},
					facts,
					xaAirInstSrc(ins),
					nil,
				)
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, addM0, alPut(cmpM, d0, shl3Rw), srng},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad1,
					alCons(nins, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else if ((alLen(add1) > 0) &&
				(alEqual(op, "l.ge") || alEqual(op, "l.lt")) &&
				(attrs == nil) &&
				alEq(xaAirVOpTag(a1), alSym("var")) &&
				alHas(add1, xaAirVOpArg1(a1))) {
				yv := alGet(add1, xaAirVOpArg1(a1))
				nop := func() any { if alEqual(op, "l.ge") { return "l.gt" }; return "l.le" }()
				nins := xaAirMkInst(dsts, nop, []any{a0, []any{alSym("var"), yv}}, facts, xaAirInstSrc(ins), attrs)
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{
						lsubst,
						ubnd,
						zext32,
						add1,
						ptrM1,
						addM0,
						alPut(cmpM, d0, []any{nop, a0, []any{alSym("var"), yv}}),
						srng,
					},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad1,
					alCons(nins, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else if alTruthy(i64Cmp) {
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					[]any{lsubst, ubnd, zext32, add1, ptrM1, addM0, alPut(cmpM, d0, []any{op, a0, a1}), srng},
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad1,
					keepAcc,
					subChg,
				)
			} else {
				st1 := func() any { if (alEq(ptrM1, ptrM) && alEq(addM0, addM) && alEq(srng2, srng)) { return st }; return []any{lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2} }()
				return xaAirOptLDpInsts(
					insts,
					alWrap((i + 1)),
					n,
					st1,
					gsubst,
					valtbl,
					noTcP,
					blocks,
					shl3Bad1,
					keepAcc,
					subChg,
				)
			}
		} else {
			st1 := func() any { if (alEq(ptrM1, ptrM) && alEq(addM0, addM) && alEq(srng2, srng)) { return st }; return []any{lsubst, ubnd, zext32, add1, ptrM1, addM0, cmpM, srng2} }()
			return xaAirOptLDpInsts(
				insts,
				alWrap((i + 1)),
				n,
				st1,
				gsubst,
				valtbl,
				noTcP,
				blocks,
				shl3Bad,
				keepAcc,
				subChg,
			)
		}
	}
}

// Substitutes `(var from) -> rep` inside one `blk-ref` operand's edge arguments.
func xaAirOptLDpSubstBref(bref any, from any, rep any) any {
	if ((from == nil) || (!(alEq(xaAirVOpTag(bref), alSym("blk-ref")))) || (xaAirVOpArg2(bref) == nil)) {
		return bref
	} else {
		sm := alPut(map[any]any{}, from, rep)
		oargs := xaAirVOpArg2(bref)
		nargs := xaAirOptSubstOps(oargs, sm, nil)
		if alEqual(nargs, oargs) {
			return bref
		} else {
			return []any{alSym("blk-ref"), xaAirVOpArg1(bref), nargs}
		}
	}
}

// Records edge-refined state for target `bref` when its target has 1 pred (binding param intervals from edge args),
// or is a natural loop header whose sole non-backedge pred is `from-b` (seeding proven inductive IV intervals).
func xaAirOptLDpPushEdge(fromB any, bref any, cfg any, st any, inM any) any {
	blocks := alAt(cfg, 0)
	blkidx := alAt(cfg, 1)
	predCnt := alAt(cfg, 2)
	predsM := alAt(cfg, 3)
	idom := alAt(cfg, 4)
	hasHnd := alAt(cfg, 7)
	tname := xaAirVOpArg1(bref)
	tid := alGet(blkidx, tname)
	pc := func() any { if (tid == nil) { return nil }; return alGet(predCnt, tid) }()
	if ((!(pc == nil)) &&
		(pc == 1) &&
		(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(alVecRef(blocks, tid)), "handler"))))) {
		ps := xaAirBlkParams(alVecRef(blocks, tid))
		ea := xaAirVOpArg2(bref)
		st1 := func() any {
			if (pairp(ps) && pairp(ea)) {
				pm1 := xaAirOptDpBindRel(ps, ea, 0, nil, tname, blocks, alAt(st, 4), alAt(st, 4))
				sr1 := xaAirOptLDpBindParams(ps, ea, alAt(st, 7), alAt(st, 7))
				return vecSet(
					func() any { if alEq(pm1, alAt(st, 4)) { return st }; return vecSet(st, 4, pm1) }(),
					7,
					sr1,
				)
			} else {
				return st
			}
		}()
		return alPut(inM, tid, st1)
	} else if ((!alTruthy(hasHnd)) &&
		(!(tid == nil)) &&
		(tid > 0) &&
		(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(alVecRef(blocks, tid)), "handler")))) &&
		alTruthy(xaAirOptLDpLoopEntryP(fromB, tid, predsM, idom))) {
		pst := xaAirOptLDpPureSt(st, alAt(cfg, 9))
		ps := xaAirBlkParams(alVecRef(blocks, tid))
		ea := xaAirVOpArg2(bref)
		bps := xaAirOptLDpBackPreds(alGet(predsM, tid), fromB, nil)
		pm1 := func() any { if (pairp(ps) && pairp(ea) && pairp(bps)) { return xaAirOptDpBindRel(ps, ea, 0, bps, tname, blocks, alAt(pst, 4), alAt(pst, 4)) }; return alAt(pst, 4) }()
		lsrng := xaAirOptLDpLoopSrng(fromB, tid, cfg, alAt(pst, 7), alAt(pst, 6))
		return alPut(inM, tid, vecSet(
			func() any { if alEq(pm1, alAt(pst, 4)) { return pst }; return vecSet(pst, 4, pm1) }(),
			7,
			lsrng,
		))
	} else {
		return inM
	}
}

// O(1) pre-check: true when `xa-air-opt-l-dp-push-edge` will consume refined edge state for `from-b -> bref`.
// local
func xaAirOptLDpEdgeWantsP(fromB any, bref any, cfg any) bool {
	tid := alGet(alAt(cfg, 1), xaAirVOpArg1(bref))
	pc := func() any { if (tid == nil) { return nil }; return alGet(alAt(cfg, 2), tid) }()
	return ((!(tid == nil)) &&
		(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(alVecRef(alAt(cfg, 0), tid)), "handler")))) &&
		(((!(pc == nil)) && (pc == 1)) ||
			((!(alTruthy(alAt(cfg, 7)))) && (tid > 0) && alEqual(alGet(alAt(cfg, 4), tid), fromB))))
}

// Applies branch predicate facts to `term` (folding constant branches, substituting equalities into edge args,
// and pushing refined states to single-entry successors). Returns `(nterm in-m1 term-chg)`.
func xaAirOptLDpTerm(fromB any, term0 any, st any, gsubst any, cfg any, inM any) any {
	if (term0 == nil) {
		return []any{term0, inM, nil}
	} else {
		lsubst := alAt(st, 0)
		srng := alAt(st, 7)
		valtbl := alAt(cfg, 5)
		rpoPos := alAt(cfg, 6)
		term := xaAirOptLDpSubstTerm(term0, gsubst, lsubst)
		op := alStr(xaAirTermOp(term))
		args := xaAirTermArgs(term)
		tchg0 := (!(alEq(term, term0)))
		if (alEqual(op, "jump") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref"))) {
			return []any{term, xaAirOptLDpPushEdge(fromB, alHead(args), cfg, st, inM), tchg0}
		} else if (alEqual(op, "br") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args))) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, args)), alSym("blk-ref"))) {
			cn := xaAirVOpArg1(alHead(args))
			cinfo := alGet(alAt(st, 6), cn)
			tref := nth(1, args)
			fref := nth(2, args)
			tn := xaAirVOpArg1(tref)
			fn := xaAirVOpArg1(fref)
			if (pairp(cinfo) && alEq(alHead(cinfo), alSym("const"))) {
				picked := func() any { if alTruthy(alTail(cinfo)) { return tref }; return fref }()
				nt := xaAirMkTerm("jump", []any{picked}, xaAirTermSrc(term), xaAirTermAttrs(term))
				return []any{nt, xaAirOptLDpPushEdge(fromB, picked, cfg, st, inM), true}
			} else if alEqual(tn, fn) {
				if alEqual(xaAirVOpArg2(tref), xaAirVOpArg2(fref)) {
					nt := xaAirMkTerm("jump", []any{tref}, xaAirTermSrc(term), xaAirTermAttrs(term))
					return []any{nt, xaAirOptLDpPushEdge(fromB, tref, cfg, st, inM), true}
				} else {
					return []any{term, xaAirOptLDpPushEdge(fromB, []any{alSym("blk-ref"), tn, nil}, cfg, st, inM), tchg0}
				}
			} else if (pairp(cinfo) && (alEqual(alHead(cinfo), "l.eq") || alEqual(alHead(cinfo), "l.ne"))) {
				eqOnTrue := alEqual(alHead(cinfo), "l.eq")
				ep := xaAirOptLDpEqPair(nth(1, cinfo), nth(2, cinfo), valtbl, rpoPos)
				ntref := func() any { if (alTruthy(eqOnTrue) && (!(ep == nil))) { return xaAirOptLDpSubstBref(tref, alHead(ep), alTail(ep)) }; return tref }()
				nfref := func() any { if ((!alTruthy(eqOnTrue)) && (!(ep == nil))) { return xaAirOptLDpSubstBref(fref, alHead(ep), alTail(ep)) }; return fref }()
				nt := func() any { if (alEq(ntref, tref) && alEq(nfref, fref)) { return term }; return xaAirMkTerm("br", []any{alHead(args), ntref, nfref}, xaAirTermSrc(term), xaAirTermAttrs(term)) }()
				wt := xaAirOptLDpEdgeWantsP(fromB, ntref, cfg)
				wf := xaAirOptLDpEdgeWantsP(fromB, nfref, cfg)
				pm104 := func() any { if ((alTruthy(wt) && alTruthy(eqOnTrue)) || (alTruthy(wf) && (!alTruthy(eqOnTrue)))) { return xaAirOptDpSub104Edge(cinfo, alAt(st, 4)) }; return alAt(st, 4) }()
				in1 := func() any {
					if (!alTruthy(wt)) {
						return inM
					} else {
						srT := xaAirOptLDpSrngEdgeShl(cinfo, true, valtbl, alAt(st, 4), srng)
						s0 := vecSet(vecSet(st, 6, alPut(alAt(st, 6), cn, alCons(alSym("const"), true))), 7, srT)
						stT0 := func() any { if (alTruthy(eqOnTrue) && (!(alEq(pm104, alAt(st, 4))))) { return vecSet(s0, 4, pm104) }; return s0 }()
						stT := func() any { if (alTruthy(eqOnTrue) && (!(ep == nil))) { return vecSet(stT0, 0, alPut(lsubst, alHead(ep), alTail(ep))) }; return stT0 }()
						return xaAirOptLDpPushEdge(fromB, ntref, cfg, stT, inM)
					}
				}()
				in2 := func() any {
					if (!alTruthy(wf)) {
						return in1
					} else {
						srF := xaAirOptLDpSrngEdgeShl(cinfo, nil, valtbl, alAt(st, 4), srng)
						s0 := vecSet(vecSet(st, 6, alPut(alAt(st, 6), cn, alCons(alSym("const"), nil))), 7, srF)
						stF0 := func() any { if ((!alTruthy(eqOnTrue)) && (!(alEq(pm104, alAt(st, 4))))) { return vecSet(s0, 4, pm104) }; return s0 }()
						stF := func() any { if ((!alTruthy(eqOnTrue)) && (!(ep == nil))) { return vecSet(stF0, 0, alPut(lsubst, alHead(ep), alTail(ep))) }; return stF0 }()
						return xaAirOptLDpPushEdge(fromB, nfref, cfg, stF, in1)
					}
				}()
				return []any{nt, in2, alOr(tchg0, func() any { return (!(alEq(nt, term))) })}
			} else if pairp(cinfo) {
				wt := xaAirOptLDpEdgeWantsP(fromB, tref, cfg)
				wf := xaAirOptLDpEdgeWantsP(fromB, fref, cfg)
				in1 := func() any {
					if (!alTruthy(wt)) {
						return inM
					} else {
						srT := xaAirOptLDpSrngEdgeShl(cinfo, true, valtbl, alAt(st, 4), srng)
						pmT := xaAirOptDpRelEdge(cinfo, true, alAt(st, 4), srT)
						ubT := func() any {
							if ((alEqual(alHead(cinfo), "l.ult") || alEqual(alHead(cinfo), "l.ule")) &&
								alEq(xaAirVOpTag(nth(1, cinfo)), alSym("var")) &&
								alEq(xaAirVOpTag(nth(2, cinfo)), alSym("imm-i")) &&
								alTruthy(xaAirOptLDpPlainI64P(xaAirVOpArg1(nth(1, cinfo)), valtbl))) {
								vn := xaAirVOpArg1(nth(1, cinfo))
								k := xaAirVOpArg1(nth(2, cinfo))
								u := func() any {
									if (alEqual(alHead(cinfo), "l.ult") && numberp(k) && (!f64p(k)) && (k >= 1) && (k <= 4294967295)) {
										return (k - 1)
									} else if (alEqual(alHead(cinfo), "l.ule") && numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 4294967294)) {
										return k
									} else {
										return -1
									}
								}()
								if (u >= 0) {
									return alPut(alAt(st, 1), vn, u)
								} else {
									return alAt(st, 1)
								}
							} else {
								return alAt(st, 1)
							}
						}()
						stT := []any{
							alAt(st, 0),
							ubT,
							alAt(st, 2),
							alAt(st, 3),
							pmT,
							alAt(st, 5),
							alPut(alAt(st, 6), cn, alCons(alSym("const"), true)),
							srT,
						}
						return xaAirOptLDpPushEdge(fromB, tref, cfg, stT, inM)
					}
				}()
				in2 := func() any {
					if (!alTruthy(wf)) {
						return in1
					} else {
						srF := xaAirOptLDpSrngEdgeShl(cinfo, nil, valtbl, alAt(st, 4), srng)
						pmF := xaAirOptDpRelEdge(cinfo, nil, alAt(st, 4), srF)
						stF := []any{
							alAt(st, 0),
							alAt(st, 1),
							alAt(st, 2),
							alAt(st, 3),
							pmF,
							alAt(st, 5),
							alPut(alAt(st, 6), cn, alCons(alSym("const"), nil)),
							srF,
						}
						return xaAirOptLDpPushEdge(fromB, fref, cfg, stF, in1)
					}
				}()
				return []any{term, in2, tchg0}
			} else {
				in1 := func() any {
					if (!(alTruthy(xaAirOptLDpEdgeWantsP(fromB, tref, cfg)))) {
						return inM
					} else {
						return xaAirOptLDpPushEdge(
							fromB,
							tref,
							cfg,
							vecSet(st, 6, alPut(alAt(st, 6), cn, alCons(alSym("const"), true))),
							inM,
						)
					}
				}()
				in2 := func() any {
					if (!(alTruthy(xaAirOptLDpEdgeWantsP(fromB, fref, cfg)))) {
						return in1
					} else {
						return xaAirOptLDpPushEdge(
							fromB,
							fref,
							cfg,
							vecSet(st, 6, alPut(alAt(st, 6), cn, alCons(alSym("const"), nil))),
							in1,
						)
					}
				}()
				return []any{term, in2, tchg0}
			}
		} else {
			return []any{term, inM, tchg0}
		}
	}
}

// RPO block walk for `xa-air-opt-l-dom-prop-fn` with dominator-tree (`idom`) pure-fact inheritance & lazy `shl3-bad`.
func xaAirOptLDpRpo(rpo any, cfg any, inM any, exitM any, pureM any, gsubst any, edits any, cfgChg any, shl3Bad any) any {
	if (rpo == nil) {
		return []any{edits, cfgChg}
	} else {
		b := alHead(rpo)
		blocks := alAt(cfg, 0)
		idom := alAt(cfg, 4)
		valtbl := alAt(cfg, 5)
		noTcP := alAt(cfg, 8)
		blk := alVecRef(blocks, b)
		st00 := alGet(inM, b)
		id0 := func() any {
			if ((st00 == nil) &&
				(b > 0) &&
				(!(alTruthy(alAt(cfg, 7)))) &&
				(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler"))))) {
				return alGet(idom, b)
			} else {
				return nil
			}
		}()
		pst := func() any { if (id0 == nil) { return nil }; return alGet(exitM, id0) }()
		stP0 := func() any { if (pst == nil) { return nil }; return alGet(pureM, id0) }()
		stP := func() any { if ((pst == nil) || (!(stP0 == nil))) { return stP0 }; return xaAirOptLDpPureSt(pst, alAt(cfg, 9)) }()
		pureM1 := func() any { if ((!(pst == nil)) && (stP0 == nil)) { return alPut(pureM, id0, stP) }; return pureM }()
		st0 := func() any {
			if (!(st00 == nil)) {
				return st00
			} else if (!(stP == nil)) {
				bps := xaAirBlkParams(blk)
				ps := func() any { if (bps == nil) { return nil }; return alGet(alAt(cfg, 3), b) }()
				pc := func() any { if (ps == nil) { return nil }; return alGet(alAt(cfg, 2), b) }()
				pm1 := func() any { if (pairp(bps) && pairp(ps) && (!(pc == nil)) && (pc == xaListLen(ps))) { return xaAirOptDpJoinRefs(bps, 0, ps, xaAirBlkName(blk), blocks, exitM, alAt(stP, 4), alAt(stP, 5)) }; return alAt(stP, 4) }()
				if alEq(pm1, alAt(stP, 4)) {
					return stP
				} else {
					return vecSet(stP, 4, pm1)
				}
			} else {
				return xaAirOptLDpEmptySt()
			}
		}()
		insts := xaAirBlkInsts(blk)
		ir := xaAirOptLDpInsts(insts, 0, alLen(insts), st0, gsubst, valtbl, noTcP, blocks, shl3Bad, nil, nil)
		st1 := nth(1, ir)
		gsubst1 := nth(2, ir)
		tr := xaAirOptLDpTerm(b, xaAirBlkTerm(blk), st1, gsubst1, cfg, inM)
		bchg := alOr(nth(3, ir), func() any { return nth(2, tr) })
		nt := nth(0, tr)
		fc := ((!(xaAirBlkTerm(blk) == nil)) &&
			(!(alEqual(alStr(xaAirTermOp(xaAirBlkTerm(blk))), alStr(xaAirTermOp(nt))))))
		nedits := func() any { if alTruthy(bchg) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, ir), nt, xaAirBlkAttrs(blk))) }; return edits }()
		return xaAirOptLDpRpo(
			alTail(rpo),
			cfg,
			nth(1, tr),
			alPut(exitM, b, st1),
			pureM1,
			gsubst1,
			nedits,
			alOr(cfgChg, func() any { return fc }),
			nth(4, ir),
		)
	}
}

// AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE with optional `rel-seed`.
func xaAirOptLDomPropCoreRel(fn any, relSeed any) any {
	attrs := xaAirFnAttrs(fn)
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb == 0) ||
		((nb == 1) && (alLen(xaAirBlkInsts(alVecRef(blocks, 0))) < 2)) ||
		(!(alTruthy(xaAirVHasAttrP(attrs, "loop-opt")) ||
			alTruthy(xaAirVHasAttrP(attrs, "no-tc")) ||
			alTruthy(xaAirVHasAttrP(attrs, "noguard"))))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		hasHnd := func() any { if (nb <= 1) { return nil }; return xaAirOptHasHandlerP(blocks, 0, nb) }()
		pri := func() any { if (nb <= 1) { return []any{map[any]any{}, []any{0}, alPut(map[any]any{}, 0, 0)} }; return xaAirOptBlksPri(blocks, blkidx) }()
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		rpoPos := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
		predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
		noTcP := xaAirVHasAttrP(attrs, "no-tc")
		nogcNotcP := alAnd(noTcP, func() any { return xaAirOptLDpFnNogcP(blocks, 0, nb) })
		cfg := []any{blocks, blkidx, predCnt, predsM, idom, valtbl, rpoPos, hasHnd, noTcP, nogcNotcP}
		in0 := func() any { if (relSeed == nil) { return map[any]any{} }; return alPut(map[any]any{}, 0, vecSet(xaAirOptLDpEmptySt(), 4, relSeed)) }()
		res := xaAirOptLDpRpo(
			rpo,
			cfg,
			in0,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			alSym("unset"),
		)
		edits := nth(0, res)
		if (alLen(edits) == 0) {
			return fn
		} else {
			nfn := xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0, nb, edits, nil), blkidx)
			if alTruthy(nth(1, res)) {
				return xaAirOptLCfgDce(nfn)
			} else {
				return nfn
			}
		}
	}
}

// AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE (`-O2`/`no-tc`/`noguard`).
func xaAirOptLDomPropCore(fn any) any {
	return xaAirOptLDomPropCoreRel(fn, nil)
}

// (Wrapped entry point: runs normalized-index domination right after `xa-air-opt-l-dom-prop-core`.)
func xaAirOptLDomPropFn(fn any) any {
	return xaAirOptLNormIdxFn(xaAirOptLDomPropCore(fn))
}

// True when integer operand `y` has proven 3 trailing zero bits (multiple of 8: `l.val.bits` of a proven `(fix)` val,
// `l.shl` by >= 3, or `l.and` with a mask divisible by 8).
func xaAirOptTag0I64P(y any, fx_2 any) any {
	if (!alTruthy(xaAirOptLicmVarP(y))) {
		return nil
	} else {
		op := xaAirOptLoopDefOp(y, fx_2)
		as := xaAirOptLoopDefArgs(y, fx_2)
		n := xaListLen(as)
		if (alEqual(op, "l.val.bits") && (n == 1) && alTruthy(xaAirOptLicmVarP(nth(0, as)))) {
			return xaAirOptTagsHasP(xaAirOptLicmFactsOf(nth(1, nth(0, as)), alVecRef(fx_2, 2)), "fix")
		} else if (alEqual(op, "l.shl") && (n == 2)) {
			k := xaAirOptLoopImm(nth(1, as))
			return (numberp(k) && (k >= 3) && (k <= 60))
		} else if (alEqual(op, "l.and") && (n == 2)) {
			k1 := xaAirOptLoopImm(nth(1, as))
			k0 := xaAirOptLoopImm(nth(0, as))
			return ((numberp(k1) && (alMod(k1, 8) == 0)) || (numberp(k0) && (alMod(k0, 8) == 0)))
		} else {
			return nil
		}
	}
}

// Exact low 20 bits of integer `m` (fixnum or BigInt) in `[0, 1048576)` for two's-complement bit-disjointness checks.
func xaAirOptLow20(m any) any {
	r := alMod(m, 1048576)
	if (r < 0) {
		return (r + 1048576)
	} else {
		return r
	}
}

// True when integer operand `x` has proven 0 bits wherever non-negative constant `c` (< 2^20) has 1 bits
// (`x = l.shl y s` with `c < 2^(s + (3 if y is multiple of 8))`, or `x = l.and _ m` with `(m & c) == 0`),
// so `(l.or x c) === (l.add x c)` with zero carry or overflow.
func xaAirOptOrDisjointP(x any, c any, fx_2 any) any {
	if ((!numberp(c)) || (c < 0) || (c >= 1048576) || (!alTruthy(xaAirOptLicmVarP(x)))) {
		return nil
	} else {
		op := xaAirOptLoopDefOp(x, fx_2)
		args := xaAirOptLoopDefArgs(x, fx_2)
		n := xaListLen(args)
		k1 := func() any { if (n == 2) { return xaAirOptLoopImm(nth(1, args)) }; return nil }()
		k0 := func() any { if (n == 2) { return xaAirOptLoopImm(nth(0, args)) }; return nil }()
		if (alEqual(op, "l.shl") && numberp(k1) && (k1 >= 1) && (k1 <= 20)) {
			extra := func() any { if alTruthy(xaAirOptTag0I64P(nth(0, args), fx_2)) { return 3 }; return 0 }()
			tz := alWrap((k1 + extra))
			return (c < alWrap(alShl(1, func() any { if (tz > 20) { return 20 }; return tz }())))
		} else if (alEqual(op, "l.and") && numberp(k1)) {
			return ((xaAirOptLow20(k1) & c) == 0)
		} else if (alEqual(op, "l.and") && numberp(k0)) {
			return ((xaAirOptLow20(k0) & c) == 0)
		} else {
			return nil
		}
	}
}

// True when terminator `term` is a direct `tailcall` targeting a candidate in `cands` other than `caller-nm`.
func xaAirIpaFixTermSiteP(term any, cands any, callerNm any) any {
	return alAnd(
		(!(term == nil)),
		func() any {
			return alAnd(
				alEqual(alStr(xaAirTermOp(term)), "tailcall"),
				func() any {
					return func() any {
						targs := xaAirTermArgs(term)
						return alAnd(
							pairp(targs),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")),
									func() any {
										return func() any {
											cn := alStr(xaAirVOpArg1(alHead(targs)))
											return ((!(alEqual(cn, callerNm))) && alHas(cands, cn))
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
}

// Rewrite an eligible direct `tailcall` terminator to target its `"fix"`-specialized clone; returns `(list nterm nst chg)`.
func xaAirIpaFixRwTerm(term any, callerNm any, blks any, vt any, incM any, cands any, st any) any {
	if ((term == nil) || (!(alEqual(alStr(xaAirTermOp(term)), "tailcall")))) {
		return []any{term, st, nil}
	} else {
		args := xaAirTermArgs(term)
		attrs := xaAirTermAttrs(term)
		cn := func() any {
			if (pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "noinline")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "ret-guard")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "unique"))))) {
				return alStr(xaAirVOpArg1(alHead(args)))
			} else {
				return nil
			}
		}()
		ent := func() any { if ((cn == nil) || alEqual(cn, callerNm)) { return nil }; return alGet(cands, cn) }()
		if ((!(ent == nil)) &&
			(xaListLen(alTail(args)) == xaListLen(xaAirFnParams(alHead(ent)))) &&
			alTruthy(xaAirIpaFixArgsOkP(alTail(args), 0, alTail(ent), blks, vt, incM))) {
			clM := nth(0, st)
			fm := nth(1, st)
			clones := nth(2, st)
			cnt := nth(3, st)
			existing := alGet(clM, cn)
			if (!(existing == nil)) {
				return []any{
					xaAirMkTerm(
						"tailcall",
						alCons([]any{alSym("imm-sym"), existing}, alTail(args)),
						xaAirTermSrc(term),
						attrs,
					),
					st,
					true,
				}
			} else if (cnt >= 64) {
				return []any{term, st, nil}
			} else {
				newNm := xaAirIpaFixFreshName(cn, 0, fm)
				cfn := xaAirIpaFixMakeClone(alHead(ent), alTail(ent), newNm)
				nst := []any{alPut(clM, cn, newNm), alPut(fm, newNm, cfn), alCons(cfn, clones), alWrap((cnt + 1))}
				return []any{
					xaAirMkTerm(
						"tailcall",
						alCons([]any{alSym("imm-sym"), newNm}, alTail(args)),
						xaAirTermSrc(term),
						attrs,
					),
					nst,
					true,
				}
			}
		} else {
			return []any{term, st, nil}
		}
	}
}

// Validate blocks `b..nb-1` of a small acyclic mutual-tailcall trampoline `B`, collecting non-self tailcall targets.
// local
func xaAirOptMtcBlksOk(blocks []any, b int64, nb int64, valtbl any, blkidx any, dk any, cname any, ni int64, tcs any) any {
	if (b >= nb) {
		if pairp(tcs) {
			return alCons(ni, tcs)
		} else {
			return nil
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		k := alLen(insts)
		ni1 := alWrap((ni + k))
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tcP := ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
			pairp(tas) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym")) &&
			(!(alEqual(alStr(xaAirVOpArg1(alHead(tas))), cname))))
		tmOk := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					xaAirOptHInlineDataOkP(tas, dk),
					func() any {
						return alAnd(
							xaAirOptHInlineTermRefsValidP(tas, blkidx),
							func() any {
								return alAnd(
									(xaAirTermAttrs(tm) == nil),
									func() any {
										return alOr(
											alEqual(top, "jump"),
											func() any {
												return alOr(
													alEqual(top, "br"),
													func() any {
														return alOr(
															alEqual(top, "switch"),
															func() any {
																return alOr(
																	xaAirOptNonuserTrapP(top, tas),
																	func() any {
																		return alOr(
																			tcP,
																			func() any {
																				return alAnd(
																					alEqual(top, "ret"),
																					func() any {
																						return alAnd((xaListLen(tas) == 1), func() any { return xaAirOptLicmVarP(alHead(tas)) })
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
		if ((ni1 <= 16) &&
			alTruthy(tmOk) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			alTruthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), valtbl)) &&
			alTruthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
			alTruthy(xaAirOptLlInstsOkP(insts, 0, k, valtbl, dk, cname, true))) {
			return xaAirOptMtcBlksOk(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				blkidx,
				dk,
				cname,
				ni1,
				func() any { if alTruthy(tcP) { return alCons(alCons(b, alStr(xaAirVOpArg1(alHead(tas)))), tcs) }; return tcs }(),
			)
		} else {
			return nil
		}
	}
}

// Collect small acyclic pure mutual-tailcall trampoline candidates `B -> (fn . tc-list)` (`<= 4` blocks, `<= 16` insts).
// local
func xaAirOptMtcCands(fns any, dk any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		attrs := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		sizeP := alOr(
			xaAirVHasAttrP(attrs, "opt-size"),
			func() any {
				return xaAirVHasAttrP(attrs, "wasm-compact")
			},
		)
		ok0 := alAnd(
			(!alTruthy(sizeP)),
			func() any {
				return alAnd(
					xaAirOptLicmTagP(attrs, "loop-opt"),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(attrs, "wproof-body")))),
							func() any {
								return alAnd(
									(!(alTruthy(xaAirVHasAttrP(attrs, "entry")))),
									func() any {
										return alAnd(
											(!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export")))),
											func() any {
												return alAnd(
													(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))),
													func() any {
														return alAnd(
															alEqual(xaAirFnCaps(fn), 0),
															func() any {
																return alAnd(
																	(nb >= 2),
																	func() any {
																		return alAnd(
																			(nb <= 4),
																			func() any {
																				return alAnd(
																					(xaListLen(xaAirBlkParams(alVecRef(blocks, 0))) == xaListLen(xaAirFnParams(fn))),
																					func() any {
																						return xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn))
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
		r := func() any { if alTruthy(ok0) { return xaAirOptMtcBlksOk(blocks, 0, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), dk, nm, 0, nil) }; return nil }()
		return xaAirOptMtcCands(
			alTail(fns),
			dk,
			func() any { if (r == nil) { return acc }; return alPut(acc, nm, alCons(fn, alTail(r))) }(),
		)
	}
}

// True when every `tailcall (sym caller-nm)` in `bfn` covers `caller`'s entry param types/facts, and at least one exists.
// local
func xaAirOptMtcBackOkP(tcs any, callerNm any, callerParams any, bblocks any, bvt any, hit any) any {
	if (tcs == nil) {
		return hit
	} else {
		e := alHead(tcs)
		if alEqual(alTail(e), callerNm) {
			tas := xaAirTermArgs(xaAirBlkTerm(alVecRef(bblocks, alHead(e))))
			if alTruthy(xaAirOptLlArgsOkP(alTail(tas), callerParams, bvt, bblocks)) {
				return xaAirOptMtcBackOkP(alTail(tcs), callerNm, callerParams, bblocks, bvt, true)
			} else {
				return nil
			}
		} else {
			return xaAirOptMtcBackOkP(alTail(tcs), callerNm, callerParams, bblocks, bvt, hit)
		}
	}
}

// Clone trampoline `B`'s blocks `b..nb-1`, rewriting `tailcall (sym caller-nm)` into `jump (hdr-nm args...)`.
// local
func xaAirOptMtcCloneBlks(cblocks []any, b int64, nb int64, vren any, bren any, callerNm any, hdrNm any, callerParams any, pfx any, callSrc any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(cblocks, b)
		tm := xaAirBlkTerm(blk)
		top := xaAirOptLicmOpstr(xaAirTermOp(tm))
		tas := xaAirTermArgs(tm)
		tsrc := func() any {
			s := xaAirTermSrc(tm)
			if (s == nil) {
				return callSrc
			} else {
				return s
			}
		}()
		insts0 := xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0, vren, bren, nil)
		backP := ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
			pairp(tas) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(tas))), callerNm))
		if alTruthy(backP) {
			rargs := xaAirOptBwRenOps(alTail(tas), vren, bren, nil)
			pa := xaAirOptLlPrepArgs(rargs, callerParams, alCat(pfx, alCat("b", alStr(b))), 0, tsrc, nil, nil)
			insts1 := func() any { if (alTail(pa) == nil) { return insts0 }; return xaAirOptLicmVecAppend(insts0, 0, alLen(insts0), alTail(pa), nil) }()
			ntm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), hdrNm, alHead(pa)}}, tsrc, nil)
			nblk := xaAirMkBlk(
				-1,
				alGet(bren, xaAirBlkName(blk)),
				xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, nil),
				insts1,
				ntm,
				xaAirBlkAttrs(blk),
			)
			return xaAirOptMtcCloneBlks(
				cblocks,
				alWrap((b + 1)),
				nb,
				vren,
				bren,
				callerNm,
				hdrNm,
				callerParams,
				pfx,
				callSrc,
				alCons(nblk, acc),
			)
		} else {
			ntm := xaAirOptBwRenTerm(tm, vren, bren, "", nil)
			nblk := xaAirMkBlk(
				-1,
				alGet(bren, xaAirBlkName(blk)),
				xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, nil),
				insts0,
				ntm,
				xaAirBlkAttrs(blk),
			)
			return xaAirOptMtcCloneBlks(
				cblocks,
				alWrap((b + 1)),
				nb,
				vren,
				bren,
				callerNm,
				hdrNm,
				callerParams,
				pfx,
				callSrc,
				alCons(nblk, acc),
			)
		}
	}
}

// Find first block in `A` ending in `tailcall (sym B)` whose partner `B` in `cands` tail-calls back to `A`.
// local
func xaAirOptMtcFindSite(b int64, nb int64, anm any, arets any, aparams any, blocks []any, vt any, cands any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		top := func() any { if ((tm == nil) || (!(xaAirTermAttrs(tm) == nil))) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
			pairp(tas) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym"))) {
			bnm := alStr(xaAirVOpArg1(alHead(tas)))
			ent := func() any { if alEqual(bnm, anm) { return nil }; return alGet(cands, bnm) }()
			bfn := func() any { if (ent == nil) { return nil }; return alHead(ent) }()
			if ((!(bfn == nil)) &&
				alEqual(arets, xaAirFnRets(bfn)) &&
				(alWrap((nb + alLen(xaAirFnBlocks(bfn)))) <= 160) &&
				alTruthy(xaAirOptLlArgsOkP(alTail(tas), xaAirFnParams(bfn), vt, blocks)) &&
				alTruthy(xaAirOptMtcBackOkP(alTail(ent), anm, aparams, xaAirFnBlocks(bfn), xaAirFnValtbl(bfn), nil))) {
				return alCons(b, bfn)
			} else {
				return xaAirOptMtcFindSite(alWrap((b + 1)), nb, anm, arets, aparams, blocks, vt, cands)
			}
		} else {
			return xaAirOptMtcFindSite(alWrap((b + 1)), nb, anm, arets, aparams, blocks, vt, cands)
		}
	}
}

// Fuse mutual-tailcall trampoline `bfn` into `fn` at block `b`, prepending a parameter-preserving entry preheader.
// local
func xaAirOptMtcApply(fn any, b int64, bfn any) any {
	blocks0 := xaAirFnBlocks(fn)
	nb0 := alLen(blocks0)
	fnPre := xaAirOptRebuildFn(
		fn,
		xaAirListToVec(
			xaAirOptLicmEntryPre(
				xaAirOptLicmVecToList(blocks0, alWrap((nb0 - 1)), nil),
				nil,
				xaAirFnBlkidx(fn),
				xaAirFnValtbl(fn),
			),
		),
	)
	blocks := xaAirFnBlocks(fnPre)
	nb := alLen(blocks)
	b1 := alWrap((b + 1))
	hdrNm := xaAirBlkName(alVecRef(blocks, 1))
	pfx := xaAirOptLlPickPfx(0, xaAirFnBlkidx(fnPre), xaAirFnValtbl(fnPre))
	blk := alVecRef(blocks, b1)
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	tsrc := xaAirTermSrc(tm)
	cblocks := xaAirFnBlocks(bfn)
	cnb := alLen(cblocks)
	rm := xaAirOptLlRenMaps(cblocks, 0, cnb, pfx, map[any]any{}, map[any]any{})
	vren := alHead(rm)
	bren := alTail(rm)
	centry := alGet(bren, xaAirBlkName(alVecRef(cblocks, 0)))
	pa := xaAirOptLlPrepArgs(alTail(xaAirTermArgs(tm)), xaAirFnParams(bfn), pfx, 0, tsrc, nil, nil)
	ninsts := func() any { if (alTail(pa) == nil) { return insts }; return xaAirOptLicmVecAppend(insts, 0, alLen(insts), alTail(pa), nil) }()
	ntm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), centry, alHead(pa)}}, tsrc, nil)
	nblk := xaAirMkBlk(-1, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk))
	cblks := xaAirOptMtcCloneBlks(
		cblocks,
		0,
		cnb,
		vren,
		bren,
		xaAirFnName(fn),
		hdrNm,
		xaAirFnParams(fn),
		pfx,
		tsrc,
		nil,
	)
	return xaAirOptLlMergeEff(
		xaAirOptRebuildFn(fnPre, xaAirOptLlSpliceBlks(blocks, 0, nb, b1, nblk, cblks, nil)),
		bfn,
	)
}

// Fuse mutual-tailcall trampolines into pure `-O2` callers across `fns`.
// local
func xaAirOptMtcMapFns(fns any, cands any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		attrs := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		sizeP := alOr(
			xaAirVHasAttrP(attrs, "opt-size"),
			func() any {
				return xaAirVHasAttrP(attrs, "wasm-compact")
			},
		)
		hit := func() any {
			if ((!alTruthy(sizeP)) &&
				alTruthy(xaAirOptLicmTagP(attrs, "loop-opt")) &&
				alEqual(xaAirFnCaps(fn), 0) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "wproof-body")))) &&
				(!(alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)))) &&
				(xaListLen(xaAirBlkParams(alVecRef(blocks, 0))) == xaListLen(xaAirFnParams(fn)))) {
				return xaAirOptMtcFindSite(
					0,
					nb,
					xaAirFnName(fn),
					xaAirFnRets(fn),
					xaAirFnParams(fn),
					blocks,
					xaAirFnValtbl(fn),
					cands,
				)
			} else {
				return nil
			}
		}()
		return xaAirOptMtcMapFns(
			alTail(fns),
			cands,
			alCons(func() any { if (hit == nil) { return fn }; return xaAirOptMtcApply(fn, alHead(hit), alTail(hit)) }(), acc),
		)
	}
}

// Fuse small acyclic mutual-tailcall trampolines (`outer <-> inner`) into single nested self-loops.
func xaAirOptHFuseMutualTcFns(fns any, dataKinds any) any {
	dk := alPut(alPut(dataKinds, alSym("trap-ok"), true), alSym("rt-ok"), true)
	cands := xaAirOptMtcCands(fns, dk, map[any]any{})
	if (alLen(cands) == 0) {
		return fns
	} else {
		return xaAirOptMtcMapFns(fns, cands, nil)
	}
}

// True when string `s` contains substring `"_lf"` (marking a BCE-versioned fast loop block).
// local
func xaAirLvFsHasLfP(s any, i int64, n int64) any {
	if (alWrap((i + 3)) > n) {
		return nil
	} else if ((alAt(s, i) == 95) && (alAt(s, alWrap((i + 1))) == 108) && (alAt(s, alWrap((i + 2))) == 102)) {
		return true
	} else {
		return xaAirLvFsHasLfP(s, alWrap((i + 1)), n)
	}
}

// Map scalar `f64` AIR-L op name to its `(vec f64 2)` vector op name, or nil if unsupported.
// local
func xaAirLvFsVop(op any) any {
	if alEqual(op, "l.fadd") {
		return "v.add"
	} else if alEqual(op, "l.fsub") {
		return "v.sub"
	} else if alEqual(op, "l.fmul") {
		return "v.mul"
	} else if alEqual(op, "l.fdiv") {
		return "v.div"
	} else if alEqual(op, "l.fmin") {
		return "v.min"
	} else if alEqual(op, "l.fmax") {
		return "v.max"
	} else if alEqual(op, "l.fsqrt") {
		return "v.sqrt"
	} else {
		return nil
	}
}

// Return `(idx . param-name)` if variable `vnm` is in parameter list `ps[i..]`, else nil.
// local
func xaAirLvFsPidx(ps any, vnm any, i int64) any {
	if (ps == nil) {
		return nil
	} else if alEqual(xaAirVParamName(alHead(ps)), vnm) {
		return i
	} else {
		return xaAirLvFsPidx(alTail(ps), vnm, alWrap((i + 1)))
	}
}

// True when every remaining header param `ps[i..]` matches the exact var in `sargs[i..]` (loop-invariant).
// local
func xaAirLvFsInvsOkP(ps any, sargs any) any {
	if ((ps == nil) && (sargs == nil)) {
		return true
	} else if ((ps == nil) || (sargs == nil)) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(sargs)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(sargs)), xaAirVParamName(alHead(ps)))) {
		return xaAirLvFsInvsOkP(alTail(ps), alTail(sargs))
	} else {
		return nil
	}
}

// Record variable `vnm` in `invs` (if not in `bdefs`/`hset` and typed `f64`), returning updated `(invs . inv-ord)` or nil.
// local
func xaAirLvFsCheckF64(opnd any, bdefs any, hset any, vt any, invs any, invOrd any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		nm := xaAirVOpArg1(opnd)
		if (!(alGet(bdefs, nm) == nil)) {
			return alCons(invs, invOrd)
		} else if (!(alGet(hset, nm) == nil)) {
			return nil
		} else if (!(alEqual(alStr(xaAirVOpType(opnd, vt)), "f64"))) {
			return nil
		} else if (!(alGet(invs, nm) == nil)) {
			return alCons(invs, invOrd)
		} else {
			return alCons(alPut(invs, nm, true), alCons(nm, invOrd))
		}
	}
}

// Validate `body` instructions `i..n-1` as a pure unit-stride `f64` search DAG ending in `l.fcmp` (`olt`/`ogt`/`oeq`).
// Returns `(list inv-ord cmp-dst cmp-pred cmp-a cmp-b)` or nil.
// local
func xaAirLvFsScanBody(insts []any, i int64, n int64, ivBits any, bdefs any, vt any, hset any, invs any, invOrd any, nlds int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if ((ds == nil) || pairp(alTail(ds))) {
			return nil
		} else {
			dn := xaAirVDstName(alHead(ds))
			dt := alStr(xaAirVParamType(alHead(ds)))
			if (i == alWrap((n - 1))) {
				if (alEqual(op, "l.fcmp") &&
					(nlds >= 1) &&
					(xaListLen(as) == 3) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-sym"))) {
					pr := alStr(xaAirVOpArg1(nth(0, as)))
					r1 := func() any { if (alEqual(pr, "olt") || alEqual(pr, "ogt") || alEqual(pr, "oeq")) { return xaAirLvFsCheckF64(nth(1, as), bdefs, hset, vt, invs, invOrd) }; return nil }()
					r2 := func() any { if (r1 == nil) { return nil }; return xaAirLvFsCheckF64(nth(2, as), bdefs, hset, vt, alHead(r1), alTail(r1)) }()
					if (r2 == nil) {
						return nil
					} else {
						return []any{reverse(alTail(r2)), dn, pr, nth(1, as), nth(2, as)}
					}
				} else {
					return nil
				}
			} else if (alEqual(op, "l.loadx") &&
				alEqual(dt, "f64") &&
				(xaListLen(as) == 5) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "f64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				(alGet(hset, xaAirVOpArg1(nth(1, as))) == nil) &&
				(alGet(bdefs, xaAirVOpArg1(nth(1, as))) == nil) &&
				alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(2, as)), ivBits) &&
				alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(3, as)), 1) &&
				alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(4, as)), 11)) {
				return xaAirLvFsScanBody(
					insts,
					alWrap((i + 1)),
					n,
					ivBits,
					alPut(bdefs, dn, true),
					vt,
					hset,
					invs,
					invOrd,
					alWrap((nlds + 1)),
				)
			} else if (alEqual(dt, "f64") && (!(xaAirLvFsVop(op) == nil))) {
				r1 := func() any { if pairp(as) { return xaAirLvFsCheckF64(nth(0, as), bdefs, hset, vt, invs, invOrd) }; return nil }()
				r2 := func() any {
					if (r1 == nil) {
						return nil
					} else if alEqual(op, "l.fsqrt") {
						if (alTail(as) == nil) {
							return r1
						} else {
							return nil
						}
					} else if (pairp(alTail(as)) && (alTail(alTail(as)) == nil)) {
						return xaAirLvFsCheckF64(nth(1, as), bdefs, hset, vt, alHead(r1), alTail(r1))
					} else {
						return nil
					}
				}()
				if (r2 == nil) {
					return nil
				} else {
					return xaAirLvFsScanBody(
						insts,
						alWrap((i + 1)),
						n,
						ivBits,
						alPut(bdefs, dn, true),
						vt,
						hset,
						alHead(r2),
						alTail(r2),
						nlds,
					)
				}
			} else {
				return nil
			}
		}
	}
}

// Count all blocks `b..nb-1` whose terminator references block name `tgt` (excluding `skip-bi`); return `(cnt . last-bi)`.
// local
func xaAirLvFsFindPreds(blocks []any, b int64, nb int64, tgt any, skipBi int64, cnt int64, last int64) any {
	if (b >= nb) {
		return alCons(cnt, last)
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		hit := alAnd(
			(!(b == skipBi)),
			func() any {
				return alAnd((!(tm == nil)), func() any { return xaAirPwfNamesBlkP(xaAirTermArgs(tm), tgt) })
			},
		)
		return xaAirLvFsFindPreds(
			blocks,
			alWrap((b + 1)),
			nb,
			tgt,
			skipBi,
			func() any { if alTruthy(hit) { return alWrap((cnt + 1)) }; return cnt }(),
			func() any { if alTruthy(hit) { return b }; return last }(),
		)
	}
}

// Validate step block `sblk`: `add iv-bits 8; fix.word -> jump (hdr v_next invs...)`.
// local
func xaAirLvFsStepOkP(sblk any, hdrNm any, hps any, ivBits any) any {
	sis := xaAirBlkInsts(sblk)
	stm := xaAirBlkTerm(sblk)
	if (pairp(xaAirBlkParams(sblk)) ||
		(!(alLen(sis) == 2)) ||
		(stm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(stm)), "jump")))) {
		return nil
	} else {
		i0 := alVecRef(sis, 0)
		i1 := alVecRef(sis, 1)
		d0 := func() any { if pairp(xaAirInstDsts(i0)) { return xaAirVDstName(alHead(xaAirInstDsts(i0))) }; return nil }()
		d1 := func() any { if pairp(xaAirInstDsts(i1)) { return xaAirVDstName(alHead(xaAirInstDsts(i1))) }; return nil }()
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		bref := alHead(xaAirTermArgs(stm))
		bargs := xaAirVOpArg2(bref)
		return alAnd(
			alEqual(alStr(xaAirInstOp(i0)), "l.add"),
			func() any {
				return alAnd(
					(xaListLen(a0) == 2),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(nth(0, a0)), alSym("var")),
							func() any {
								return alAnd(
									alEqual(xaAirVOpArg1(nth(0, a0)), ivBits),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i")),
											func() any {
												return alAnd(
													alEqual(xaAirVOpArg1(nth(1, a0)), 8),
													func() any {
														return alAnd(
															alEqual(alStr(xaAirInstOp(i1)), "l.fix.word"),
															func() any {
																return alAnd(
																	(xaListLen(a1) == 1),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")),
																			func() any {
																				return alAnd(
																					alEqual(xaAirVOpArg1(nth(0, a1)), d0),
																					func() any {
																						return alAnd(
																							alEqual(xaAirVOpArg1(bref), hdrNm),
																							func() any {
																								return alAnd(
																									pairp(bargs),
																									func() any {
																										return alAnd(
																											alEq(xaAirVOpTag(alHead(bargs)), alSym("var")),
																											func() any {
																												return alAnd(
																													alEqual(xaAirVOpArg1(alHead(bargs)), d1),
																													func() any {
																														return xaAirLvFsInvsOkP(alTail(hps), alTail(bargs))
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
	}
}

// Match a single versioned fast loop header `hbi`; returns spec list or nil.
// local
func xaAirLvFsMatchHdr(blocks []any, hbi int64, nb int64, blkidx any, vt any) any {
	hblk := alVecRef(blocks, hbi)
	hnm := xaAirBlkName(hblk)
	hps := xaAirBlkParams(hblk)
	his := xaAirBlkInsts(hblk)
	htm := xaAirBlkTerm(hblk)
	if ((!(alTruthy(xaAirLvFsHasLfP(hnm, 0, alLen(hnm))))) ||
		(hps == nil) ||
		(!(alTruthy(xaAirVHasFactP(xaAirVParamFacts(alHead(hps)), "fix")))) ||
		(htm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(htm)), "br"))) ||
		(alLen(his) < 2) ||
		(alLen(his) > 3)) {
		return nil
	} else {
		ivNm := xaAirVParamName(alHead(hps))
		hi0 := alVecRef(his, 0)
		hiLast := alVecRef(his, alWrap((alLen(his) - 1)))
		ivBits := func() any {
			if (alEqual(alStr(xaAirInstOp(hi0)), "l.val.bits") &&
				pairp(xaAirInstDsts(hi0)) &&
				pairp(xaAirInstArgs(hi0)) &&
				alEq(xaAirVOpTag(alHead(xaAirInstArgs(hi0))), alSym("var")) &&
				alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(hi0))), ivNm)) {
				return xaAirVDstName(alHead(xaAirInstDsts(hi0)))
			} else {
				return nil
			}
		}()
		limPair := func() any {
			if (alLen(his) == 3) {
				hi1 := alVecRef(his, 1)
				if (alEqual(alStr(xaAirInstOp(hi1)), "l.val.bits") &&
					pairp(xaAirInstDsts(hi1)) &&
					pairp(xaAirInstArgs(hi1)) &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(hi1))), alSym("var"))) {
					pidx := xaAirLvFsPidx(hps, xaAirVOpArg1(alHead(xaAirInstArgs(hi1))), 0)
					if numberp(pidx) {
						return alCons(xaAirVDstName(alHead(xaAirInstDsts(hi1))), pidx)
					} else {
						return alCons(xaAirVDstName(alHead(xaAirInstDsts(hi1))), alHead(xaAirInstArgs(hi1)))
					}
				} else {
					return nil
				}
			} else {
				return alCons(nil, nil)
			}
		}()
		la := xaAirInstArgs(hiLast)
		cNm := func() any { if pairp(xaAirInstDsts(hiLast)) { return xaAirVDstName(alHead(xaAirInstDsts(hiLast))) }; return nil }()
		hta := xaAirTermArgs(htm)
		ltOk := ((!(ivBits == nil)) &&
			(!(limPair == nil)) &&
			alEqual(alStr(xaAirInstOp(hiLast)), "l.lt") &&
			(xaListLen(la) == 2) &&
			alEq(xaAirVOpTag(nth(0, la)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, la)), ivBits) &&
			alEq(xaAirVOpTag(nth(1, la)), alSym("var")) &&
			((alHead(limPair) == nil) || alEqual(xaAirVOpArg1(nth(1, la)), alHead(limPair))) &&
			alEq(xaAirVOpTag(nth(0, hta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, hta)), cNm) &&
			(xaAirVOpArg2(nth(1, hta)) == nil))
		if (!alTruthy(ltOk)) {
			return nil
		} else {
			bbi := alGet(blkidx, xaAirVOpArg1(nth(1, hta)))
			bblk := func() any { if (bbi == nil) { return nil }; return alVecRef(blocks, bbi) }()
			btm := func() any { if (bblk == nil) { return nil }; return xaAirBlkTerm(bblk) }()
			hset := xaAirOptLlRenPs(hps, "", map[any]any{})
			if ((bblk == nil) ||
				pairp(xaAirBlkParams(bblk)) ||
				(btm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(btm)), "br"))) ||
				(alLen(xaAirBlkInsts(bblk)) > 24)) {
				return nil
			} else {
				bta := xaAirTermArgs(btm)
				tbi := alGet(blkidx, xaAirVOpArg1(nth(1, bta)))
				fbi := alGet(blkidx, xaAirVOpArg1(nth(2, bta)))
				tStep := alAnd(
					(!(tbi == nil)),
					func() any {
						return alAnd(
							(xaAirVOpArg2(nth(1, bta)) == nil),
							func() any {
								return xaAirLvFsStepOkP(alVecRef(blocks, tbi), hnm, hps, ivBits)
							},
						)
					},
				)
				fStep := alAnd(
					(!(fbi == nil)),
					func() any {
						return alAnd(
							(xaAirVOpArg2(nth(2, bta)) == nil),
							func() any {
								return xaAirLvFsStepOkP(alVecRef(blocks, fbi), hnm, hps, ivBits)
							},
						)
					},
				)
				sbi := func() any {
					if (alTruthy(fStep) && (!alTruthy(tStep))) {
						return fbi
					} else if (alTruthy(tStep) && (!alTruthy(fStep))) {
						return tbi
					} else {
						return -1
					}
				}()
				exitOnTrue := alAnd(fStep, func() any { return (!alTruthy(tStep)) })
				if (sbi < 0) {
					return nil
				} else {
					pr := xaAirLvFsFindPreds(blocks, 0, nb, hnm, sbi, 0, -1)
					sc := func() any {
						if (alHead(pr) == 1) {
							return xaAirLvFsScanBody(
								xaAirBlkInsts(bblk),
								0,
								alLen(xaAirBlkInsts(bblk)),
								ivBits,
								map[any]any{},
								vt,
								hset,
								map[any]any{},
								nil,
								0,
							)
						} else {
							return nil
						}
					}()
					if ((!(sc == nil)) &&
						alEq(xaAirVOpTag(nth(0, bta)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, bta)), nth(1, sc))) {
						hitBi := func() any { if alTruthy(exitOnTrue) { return tbi }; return fbi }()
						hitBlk := func() any { if (hitBi == nil) { return nil }; return alVecRef(blocks, hitBi) }()
						hitTm := func() any { if (hitBlk == nil) { return nil }; return xaAirBlkTerm(hitBlk) }()
						dirRet := ((!(hitBlk == nil)) &&
							(xaAirBlkParams(hitBlk) == nil) &&
							(alLen(xaAirBlkInsts(hitBlk)) == 0) &&
							(!(hitTm == nil)) &&
							alEqual(alStr(xaAirTermOp(hitTm)), "ret") &&
							(xaAirTermAttrs(hitTm) == nil) &&
							(xaListLen(xaAirTermArgs(hitTm)) == 1) &&
							alEq(xaAirVOpTag(alHead(xaAirTermArgs(hitTm))), alSym("var")) &&
							alEqual(xaAirVOpArg1(alHead(xaAirTermArgs(hitTm))), ivNm))
						return []any{hbi, bbi, alTail(pr), nth(1, la), alTail(limPair), exitOnTrue, sc, dirRet}
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Emit `v.broadcast` instructions for invariant `f64` list `invs`, returning `(rev-insts . vmap)`.
// local
func xaAirLvFsEmitBcasts(invs any, pfx any, k int64, acc any, vm any) any {
	if (invs == nil) {
		return alCons(acc, vm)
	} else {
		nm := alHead(invs)
		vn := alCat(pfx, alCat("bc", alStr(k)))
		vty := []any{alSym("vec"), "f64", 2}
		ins := xaAirMkInst(
			[]any{[]any{vn, vty}},
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, []any{alSym("var"), nm}},
			nil,
			nil,
			nil,
		)
		return xaAirLvFsEmitBcasts(
			alTail(invs),
			pfx,
			alWrap((k + 1)),
			alCons(ins, acc),
			alPut(vm, nm, []any{alSym("var"), vn}),
		)
	}
}

// Emit vectorized `(vec f64 2)` body instructions for `binsts[i..n-1)`, returning reversed instruction list + mask var.
// local
func xaAirLvFsEmitVbody(binsts []any, i int64, n int64, pfx any, offNm any, vm any, acc any) any {
	ins := alVecRef(binsts, i)
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	vty := []any{alSym("vec"), "f64", 2}
	if (i == alWrap((n - 1))) {
		pr := alStr(xaAirVOpArg1(nth(0, as)))
		va := alGet(vm, xaAirVOpArg1(nth(1, as)))
		vb := alGet(vm, xaAirVOpArg1(nth(2, as)))
		mnm := alCat(pfx, "vm")
		cmp := func() any {
			if alEqual(pr, "olt") {
				return xaAirMkInst([]any{[]any{mnm, vty}}, "v.cmpgt", []any{vb, va}, nil, nil, nil)
			} else if alEqual(pr, "ogt") {
				return xaAirMkInst([]any{[]any{mnm, vty}}, "v.cmpgt", []any{va, vb}, nil, nil, nil)
			} else {
				return xaAirMkInst([]any{[]any{mnm, vty}}, "v.cmpeq", []any{va, vb}, nil, nil, nil)
			}
		}()
		return alCons(alCons(cmp, acc), mnm)
	} else {
		dn := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		vn := alCat(pfx, alCat("v", alStr(i)))
		nins := func() any {
			if alEqual(op, "l.loadx") {
				return xaAirMkInst(
					[]any{[]any{vn, vty}},
					"v.load",
					[]any{[]any{alSym("imm-type"), vty}, nth(1, as), []any{alSym("var"), offNm}},
					nil,
					nil,
					nil,
				)
			} else {
				vop := xaAirLvFsVop(op)
				va := alGet(vm, xaAirVOpArg1(nth(0, as)))
				return xaAirMkInst(
					[]any{[]any{vn, vty}},
					vop,
					func() any { if alEqual(op, "l.fsqrt") { return []any{va} }; return []any{va, alGet(vm, xaAirVOpArg1(nth(1, as)))} }(),
					nil,
					nil,
					nil,
				)
			}
		}()
		return xaAirLvFsEmitVbody(
			binsts,
			alWrap((i + 1)),
			n,
			pfx,
			offNm,
			alPut(vm, dn, []any{alSym("var"), vn}),
			alCons(nins, acc),
		)
	}
}

// Redirect `blk-ref` target `old-nm` -> `new-nm` inside terminator operand list `ops`.
// local
func xaAirLvFsRedirOps(ops any, oldNm any, newNm any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		return xaAirLvFsRedirOps(
			alTail(ops),
			oldNm,
			newNm,
			alCons(func() any { if (alEq(xaAirVOpTag(o), alSym("blk-ref")) && alEqual(xaAirVOpArg1(o), oldNm)) { return []any{alSym("blk-ref"), newNm, xaAirVOpArg2(o)} }; return o }(), acc),
		)
	}
}

// Build fresh renamed parameter definitions and corresponding `(var ...)` operand list from `hps`.
// local
func xaAirLvFsClonePs(hps any, pfx any, i int64, pacc any, vacc any) any {
	if (hps == nil) {
		return alCons(reverse(pacc), reverse(vacc))
	} else {
		p := alHead(hps)
		nm := alCat(pfx, alStr(i))
		fs := xaAirVParamFacts(p)
		pd := func() any { if (fs == nil) { return []any{nm, xaAirVParamType(p)} }; return []any{nm, xaAirVParamType(p), fs} }()
		return xaAirLvFsClonePs(
			alTail(hps),
			pfx,
			alWrap((i + 1)),
			alCons(pd, pacc),
			alCons([]any{alSym("var"), nm}, vacc),
		)
	}
}

// Check whether two AIR block-param lists share exact arity and parameter types.
// local
func xaAirLvFsPtysMatchP(ps1 any, ps2 any) any {
	if ((ps1 == nil) && (ps2 == nil)) {
		return true
	} else if ((ps1 == nil) || (ps2 == nil)) {
		return nil
	} else if alEqual(xaAirVParamType(alHead(ps1)), xaAirVParamType(alHead(ps2))) {
		return xaAirLvFsPtysMatchP(alTail(ps1), alTail(ps2))
	} else {
		return nil
	}
}

// Apply 2-wide `(vec f64 2)` early-exit search vectorization to matched loop `spec` in `fn`.
// local
func xaAirLvFsApply(fn any, spec any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	hbi := nth(0, spec)
	bbi := nth(1, spec)
	pbi := nth(2, spec)
	limOp := nth(3, spec)
	limPidx := nth(4, spec)
	exitOnTrue := nth(5, spec)
	sc := nth(6, spec)
	dirRet := nth(7, spec)
	hblk := alVecRef(blocks, hbi)
	hnm := xaAirBlkName(hblk)
	hps := xaAirBlkParams(hblk)
	binsts := xaAirBlkInsts(alVecRef(blocks, bbi))
	pblk := alVecRef(blocks, pbi)
	ptm := xaAirBlkTerm(pblk)
	tailNm := func() any {
		if (alTruthy(dirRet) &&
			alEqual(alStr(xaAirTermOp(ptm)), "br") &&
			(xaListLen(xaAirTermArgs(ptm)) == 3)) {
			ta1 := nth(1, xaAirTermArgs(ptm))
			ta2 := nth(2, xaAirTermArgs(ptm))
			alt := func() any { if alEqual(xaAirVOpArg1(ta1), hnm) { return ta2 }; return ta1 }()
			anm := func() any { if alEq(xaAirVOpTag(alt), alSym("blk-ref")) { return xaAirVOpArg1(alt) }; return nil }()
			abi := func() any { if (anm == nil) { return nil }; return alGet(xaAirFnBlkidx(fn), anm) }()
			ablk := func() any { if (abi == nil) { return nil }; return alVecRef(blocks, abi) }()
			if ((!(ablk == nil)) &&
				alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(ablk), "loop-header")) &&
				alEqual(xaAirVOpArg2(ta1), xaAirVOpArg2(ta2)) &&
				alTruthy(xaAirLvFsPtysMatchP(xaAirBlkParams(ablk), hps))) {
				return anm
			} else {
				return hnm
			}
		} else {
			return hnm
		}
	}()
	pfx := xaAirOptLlPickPfx(0, xaAirFnBlkidx(fn), xaAirFnValtbl(fn))
	preNm := alCat(pfx, "pre")
	vhNm := alCat(pfx, "vh")
	vbNm := alCat(pfx, "vb")
	vsNm := alCat(pfx, "vs")
	vhitNm := alCat(pfx, "hit")
	pp := xaAirLvFsClonePs(hps, alCat(pfx, "pp"), 0, nil, nil)
	vp := xaAirLvFsClonePs(hps, alCat(pfx, "vp"), 0, nil, nil)
	limBNm := alCat(pfx, "lb")
	lim2Nm := alCat(pfx, "l2")
	preI0 := func() any {
		if numberp(limPidx) {
			return []any{
				xaAirMkInst(
					[]any{[]any{limBNm, "i64"}},
					"l.val.bits",
					[]any{nth(limPidx, alTail(pp))},
					nil,
					nil,
					nil,
				),
			}
		} else if pairp(limPidx) {
			return []any{xaAirMkInst([]any{[]any{limBNm, "i64"}}, "l.val.bits", []any{limPidx}, nil, nil, nil)}
		} else {
			return nil
		}
	}()
	limSrc := func() any { if (!(limPidx == nil)) { return []any{alSym("var"), limBNm} }; return limOp }()
	preI1 := alCons(xaAirMkInst(
		[]any{[]any{lim2Nm, "i64"}},
		"l.sub",
		[]any{limSrc, []any{alSym("imm-i"), 8}},
		nil,
		nil,
		nil,
	), preI0)
	bc := xaAirLvFsEmitBcasts(nth(0, sc), pfx, 0, preI1, map[any]any{})
	preBlk := xaAirMkBlk(
		-1,
		preNm,
		alHead(pp),
		xaAirListToVec(reverse(alHead(bc))),
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), vhNm, alTail(pp)}}, nil, nil),
		nil,
	)
	viNm := alCat(pfx, "vi")
	vcNm := alCat(pfx, "vc")
	vhBlk := xaAirMkBlk(
		-1,
		vhNm,
		alHead(vp),
		xaAirListToVec(
			[]any{
				xaAirMkInst([]any{[]any{viNm, "i64"}}, "l.val.bits", []any{alHead(alTail(vp))}, nil, nil, nil),
				xaAirMkInst(
					[]any{[]any{vcNm, "b1"}},
					"l.lt",
					[]any{[]any{alSym("var"), viNm}, []any{alSym("var"), lim2Nm}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), vcNm},
				[]any{alSym("blk-ref"), vbNm, nil},
				[]any{alSym("blk-ref"), tailNm, alTail(vp)},
			},
			nil,
			nil,
		),
		[]any{"loop-header"},
	)
	offNm := alCat(pfx, "of")
	mskNm := alCat(pfx, "mk")
	hitNm := alCat(pfx, "ht")
	vb0 := []any{
		xaAirMkInst(
			[]any{[]any{offNm, "i64"}},
			"l.add",
			[]any{[]any{alSym("var"), viNm}, []any{alSym("imm-i"), 11}},
			nil,
			nil,
			nil,
		),
	}
	vbr := xaAirLvFsEmitVbody(binsts, 0, alLen(binsts), pfx, offNm, alTail(bc), vb0)
	vbIs := reverse(
		alCons(xaAirMkInst(
			[]any{[]any{hitNm, "b1"}},
			"l.ne",
			[]any{
				[]any{alSym("var"), mskNm},
				[]any{alSym("imm-i"), func() any { if alTruthy(exitOnTrue) { return 0 }; return 3 }()},
			},
			nil,
			nil,
			nil,
		), alCons(xaAirMkInst(
			[]any{[]any{mskNm, "i64"}},
			"v.movemask",
			[]any{[]any{alSym("imm-type"), []any{alSym("vec"), "f64", 2}}, []any{alSym("var"), alTail(vbr)}},
			nil,
			nil,
			nil,
		), alHead(vbr))),
	)
	hitTgt := func() any { if alTruthy(dirRet) { return []any{alSym("blk-ref"), vhitNm, nil} }; return []any{alSym("blk-ref"), hnm, alTail(vp)} }()
	vbBlk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(vbIs),
		xaAirMkTerm(
			"br",
			[]any{[]any{alSym("var"), hitNm}, hitTgt, []any{alSym("blk-ref"), vsNm, nil}},
			nil,
			nil,
		),
		nil,
	)
	vnNm := alCat(pfx, "vn")
	vnvNm := alCat(pfx, "nv")
	vsBlk := xaAirMkBlk(
		-1,
		vsNm,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{vnNm, "i64"}},
					"l.add",
					[]any{[]any{alSym("var"), viNm}, []any{alSym("imm-i"), 16}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{vnvNm, "val"}},
					"l.fix.word",
					[]any{[]any{alSym("var"), vnNm}},
					[]any{"fix"},
					nil,
					[]any{[]any{"tag0", true}},
				),
			},
		),
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), vhNm, alCons([]any{alSym("var"), vnvNm}, alTail(alTail(vp)))}},
			nil,
			nil,
		),
		nil,
	)
	hl0Nm := alCat(pfx, "h0")
	his0Nm := alCat(pfx, "hc")
	hdNm := alCat(pfx, "hd")
	hrNm := alCat(pfx, "hr")
	hrvNm := alCat(pfx, "hv")
	vhitBlk := func() any {
		if (!alTruthy(dirRet)) {
			return nil
		} else {
			return xaAirMkBlk(
				-1,
				vhitNm,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							[]any{[]any{hl0Nm, "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), mskNm}, []any{alSym("imm-i"), 1}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{his0Nm, "b1"}},
							"l.ne",
							[]any{
								[]any{alSym("var"), hl0Nm},
								[]any{alSym("imm-i"), func() any { if alTruthy(exitOnTrue) { return 0 }; return 1 }()},
							},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{hdNm, "i64"}},
							"l.select",
							[]any{[]any{alSym("var"), his0Nm}, []any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 8}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{hrNm, "i64"}},
							"l.add",
							[]any{[]any{alSym("var"), viNm}, []any{alSym("var"), hdNm}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{hrvNm, "val"}},
							"l.fix.word",
							[]any{[]any{alSym("var"), hrNm}},
							[]any{"fix"},
							nil,
							[]any{[]any{"tag0", true}},
						),
					},
				),
				xaAirMkTerm("ret", []any{[]any{alSym("var"), hrvNm}}, nil, nil),
				nil,
			)
		}
	}()
	npblk := xaAirMkBlk(
		-1,
		xaAirBlkName(pblk),
		xaAirBlkParams(pblk),
		xaAirBlkInsts(pblk),
		xaAirMkTerm(
			xaAirTermOp(ptm),
			xaAirLvFsRedirOps(xaAirTermArgs(ptm), hnm, preNm, nil),
			xaAirTermSrc(ptm),
			xaAirTermAttrs(ptm),
		),
		xaAirBlkAttrs(pblk),
	)
	extra := func() any { if alTruthy(dirRet) { return []any{preBlk, vhBlk, vbBlk, vsBlk, vhitBlk} }; return []any{preBlk, vhBlk, vbBlk, vsBlk} }()
	nfn := xaAirOptRebuildFn(fn, xaAirOptLlSpliceBlks(blocks, 0, nb, pbi, npblk, extra, nil))
	if alTruthy(xaAirOptLoopFnOkP(nfn)) {
		if alTruthy(dirRet) {
			return xaAirOptLCfgDce(nfn)
		} else {
			return nfn
		}
	} else {
		return fn
	}
}

// Scan `blocks[i..nb)` for the first eligible `_lf` early-exit `f64` search loop and vectorize it.
// local
func xaAirLvFsScan(blocks []any, i int64, nb int64, blkidx any, vt any) any {
	if (i >= nb) {
		return nil
	} else {
		sp := xaAirLvFsMatchHdr(blocks, i, nb, blkidx, vt)
		if (!(sp == nil)) {
			return sp
		} else {
			return xaAirLvFsScan(blocks, alWrap((i + 1)), nb, blkidx, vt)
		}
	}
}

// Public 2-wide `(vec f64 2)` early-exit search loop vectorization pass for `-O2` AIR-L functions.
func xaAirOptLvF64SearchFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if (nb < 4) {
		return fn
	} else {
		sp := xaAirLvFsScan(blocks, 0, nb, xaAirFnBlkidx(fn), xaAirFnValtbl(fn))
		if (sp == nil) {
			return fn
		} else {
			return xaAirLvFsApply(fn, sp)
		}
	}
}

// Combined SIMD vectorization phase: runs `xa-air-opt-loop-vec-phase` plus 2-wide `f64` early-exit search vectorization.
func xaAirOptLoopVecPhaseAll(fn any, done any, cnt any, lim any) any {
	pv0 := xaAirOptLoopVecPhase(fn, done, cnt, lim)
	if alTruthy(xaAirOptLicmTagP(xaAirFnAttrs(nth(0, pv0)), "acr-preempt")) {
		return pv0
	} else {
		fs := xaAirOptLvF64SearchFn(nth(0, pv0))
		if alEq(fs, nth(0, pv0)) {
			return pv0
		} else {
			return []any{fs, nth(1, pv0), alWrap((nth(2, pv0) + 1))}
		}
	}
}

// True when every instruction in AIR-L block `insts[i..n)` is call-free, allocation/write-free, and scalar
// (keeping call-free SIMD loops outlined preserves full XMM/v128 register availability in JIT callers with cold calls).
// local
func xaAirLInlInstsOkP(insts []any, i int64, n int64, vt any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		info := xaAirOpInfo(op)
		if ((!(info == nil)) &&
			(!alTruthy(xaAirVAnyCallOpP(op))) &&
			(!((alLen(op) >= 2) && (alAt(op, 0) == 118) && (alAt(op, 1) == 46))) &&
			(!(alEqual(op, "l.alloca"))) &&
			(!(alEqual(op, "l.clo.self"))) &&
			((nth(4, info) & 158) == 0) &&
			((nth(5, info) & 193) == 0) &&
			(!(alTruthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))) &&
			(!(alTruthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), vt))))) {
			return xaAirLInlInstsOkP(insts, alWrap((i + 1)), n, vt)
		} else {
			return nil
		}
	}
}

// Validate blocks `b..nb-1` of a post-loop single-caller pure read-only AIR-L leaf loop; return total insts or -1.
// local
func xaAirLInlBlksOk(blocks []any, b int64, nb int64, vt any, blkidx any, ni int64, nret int64) any {
	if (b >= nb) {
		if (nret >= 1) {
			return ni
		} else {
			return -1
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		k := alLen(insts)
		ni1 := alWrap((ni + k))
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tmOk := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					(xaAirTermAttrs(tm) == nil),
					func() any {
						return alAnd(
							xaAirOptHInlineTermRefsValidP(tas, blkidx),
							func() any {
								return alOr(
									alEqual(top, "jump"),
									func() any {
										return alOr(
											alEqual(top, "br"),
											func() any {
												return alOr(
													alEqual(top, "switch"),
													func() any {
														return alOr(
															xaAirOptNonuserTrapP(top, tas),
															func() any {
																return alAnd(
																	alEqual(top, "ret"),
																	func() any {
																		return alAnd((xaListLen(tas) == 1), func() any { return xaAirOptLicmVarP(alHead(tas)) })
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
		if ((ni1 <= 120) &&
			alTruthy(tmOk) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			alTruthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), vt)) &&
			alTruthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
			alTruthy(xaAirLInlInstsOkP(insts, 0, k, vt))) {
			return xaAirLInlBlksOk(
				blocks,
				alWrap((b + 1)),
				nb,
				vt,
				blkidx,
				ni1,
				func() any { if alEqual(top, "ret") { return alWrap((nret + 1)) }; return nret }(),
			)
		} else {
			return -1
		}
	}
}

// Collect eligible post-loop single-caller pure read-only AIR-L leaf-loop candidates `nm -> (fn . ninsts)`.
// Note: relies on per-instruction `xa-air-l-inl-blks-ok` (zero calls/allocs/writes) rather than stale pre-fixpoint `effects`.
// local
func xaAirLInlCands(fns any, cnts any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		attrs := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		sites := func() any {
			c := alGet(cnts, nm)
			if (c == nil) {
				return 0
			} else {
				return c
			}
		}()
		ok0 := alAnd(
			((sites == 1) || ((sites == 2) && (nb <= 8))),
			func() any {
				return alAnd(
					alEqual(xaAirFnCaps(fn), 0),
					func() any {
						return alAnd(
							xaAirOptLicmTagP(attrs, "loop-opt"),
							func() any {
								return ((!(alTruthy(xaAirVHasAttrP(attrs, "opt-size")))) &&
									(!(alTruthy(xaAirVHasAttrP(attrs, "wasm-compact")))) &&
									(!(alTruthy(xaAirVHasAttrP(attrs, "wproof-body")))) &&
									(!(alTruthy(xaAirVHasAttrP(attrs, "entry")))) &&
									(!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export")))) &&
									(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))) &&
									(xaListLen(xaAirFnRets(fn)) == 1) &&
									(nb >= 2) &&
									(nb <= 24) &&
									(xaListLen(xaAirBlkParams(alVecRef(blocks, 0))) == xaListLen(xaAirFnParams(fn))) &&
									(!(alTruthy(xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn))))))
							},
						)
					},
				)
			},
		)
		ni := func() any { if alTruthy(ok0) { return xaAirLInlBlksOk(blocks, 0, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), 0, 0) }; return -1 }()
		return xaAirLInlCands(
			alTail(fns),
			cnts,
			func() any { if ((ni >= 0) && ((sites == 1) || (ni <= 40))) { return alPut(acc, nm, alCons(fn, ni)) }; return acc }(),
		)
	}
}

// Inline single-caller pure read-only AIR-L leaf loops into `-O2` callers right before PWF.
func xaAirOptLInlineRoLoopFns(fns any) any {
	cnts := xaAirOptLlCntFns(fns, map[any]any{})
	cands := xaAirLInlCands(fns, cnts, map[any]any{})
	if (alLen(cands) == 0) {
		return fns
	} else {
		return xaAirOptLlMapFns(fns, cands, nil)
	}
}

// True when block params `ps` (all fact-free) match edge args `args` in exact 1-to-1 `(var p)` order; returns reversed param names or nil.
func xaAirOptLFwdIdNames(ps any, args any, acc any) any {
	if ((ps == nil) && (args == nil)) {
		return acc
	} else if ((ps == nil) || (args == nil)) {
		return nil
	} else if ((xaAirVParamFacts(alHead(ps)) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(args)), xaAirVParamName(alHead(ps)))) {
		return xaAirOptLFwdIdNames(alTail(ps), alTail(args), alCons(xaAirVParamName(alHead(ps)), acc))
	} else {
		return nil
	}
}

// Detects an empty non-entry/non-handler/non-loop-header block forwarding its `k >= 1` fact-free params verbatim to `T`,
// returning `(cons (cons 'fwd-id (cons k T)) param-names)` for single-use checking, else nil.
func xaAirOptLFwdIdCand(blk any) any {
	bparams := xaAirBlkParams(blk)
	binsts := xaAirBlkInsts(blk)
	if ((xaAirBlkId(blk) == 0) || (bparams == nil) || (!(alLen(binsts) == 0))) {
		return nil
	} else {
		term := xaAirBlkTerm(blk)
		battrs := xaAirBlkAttrs(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if ((!(term == nil)) &&
			(xaAirTermAttrs(term) == nil) &&
			alTruthy(func() any {
				top := xaAirTermOp(term)
				return alEqual(func() any { if stringp(top) { return top }; return alStr(top) }(), "jump")
			}()) &&
			pairp(targs) &&
			(alTail(targs) == nil) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "handler")))) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "loop-header"))))) {
			tgt := alHead(targs)
			if (alEq(xaAirVOpTag(tgt), alSym("blk-ref")) && (!(alEqual(xaAirVOpArg1(tgt), xaAirBlkName(blk))))) {
				pns := xaAirOptLFwdIdNames(bparams, xaAirVOpArg2(tgt), nil)
				if (pns == nil) {
					return nil
				} else {
					return alCons(alCons(alSym("fwd-id"), alCons(xaListLen(pns), xaAirVOpArg1(tgt))), pns)
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Finds a branch-join shape and its required single-use names before scanning any uses.
func xaAirOptLCbrCandidate(blk any) any {
	bparams := xaAirBlkParams(blk)
	insts := xaAirBlkInsts(blk)
	if ((xaAirBlkId(blk) == 0) || (!pairp(bparams)) || pairp(alTail(bparams)) || (alLen(insts) > 2)) {
		return nil
	} else {
		bname := xaAirBlkName(blk)
		battrs := xaAirBlkAttrs(blk)
		term := xaAirBlkTerm(blk)
		if ((!(term == nil)) &&
			alTruthy(func() any {
				top := xaAirTermOp(term)
				return alEqual(func() any { if stringp(top) { return top }; return alStr(top) }(), "br")
			}()) &&
			pairp(xaAirTermArgs(term)) &&
			pairp(alTail(xaAirTermArgs(term))) &&
			pairp(alTail(alTail(xaAirTermArgs(term)))) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "handler")))) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "loop-header"))))) {
			targs := xaAirTermArgs(term)
			cOp := nth(0, targs)
			tRef := nth(1, targs)
			fRef := nth(2, targs)
			if (alEq(xaAirVOpTag(cOp), alSym("var")) &&
				alEq(xaAirVOpTag(tRef), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(fRef), alSym("blk-ref")) &&
				(!(alEqual(xaAirVOpArg1(tRef), bname))) &&
				(!(alEqual(xaAirVOpArg1(fRef), bname)))) {
				p := xaAirVParamName(alHead(bparams))
				pty := alStr(xaAirVParamType(alHead(bparams)))
				cname := xaAirVOpArg1(cOp)
				ni := alLen(insts)
				if ((ni == 0) && alEqual(pty, "b1") && alEqual(cname, p)) {
					return alCons([]any{alSym("b1-direct"), tRef, fRef}, []any{p})
				} else if ((ni == 2) && alEqual(pty, "val")) {
					i0 := alVecRef(insts, 0)
					i1 := alVecRef(insts, 1)
					d0s := xaAirInstDsts(i0)
					d1s := xaAirInstDsts(i1)
					if (alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
						pairp(d0s) &&
						(alTail(d0s) == nil) &&
						alEqual(alStr(xaAirVParamType(alHead(d0s))), "i64") &&
						alEqual(xaAirInstArgs(i0), []any{[]any{alSym("var"), p}}) &&
						pairp(d1s) &&
						(alTail(d1s) == nil) &&
						alEqual(xaAirVDstName(alHead(d1s)), cname)) {
						v1 := xaAirVDstName(alHead(d0s))
						op1 := alStr(xaAirInstOp(i1))
						eq7v := xaAirOptMatchEq7Var(op1, xaAirInstArgs(i1))
						if alEqual(eq7v, v1) {
							return alCons([]any{
								func() any { if alEqual(op1, "l.eq") { return alSym("val-is-nil") }; return alSym("val-not-nil") }(),
								tRef,
								fRef,
							}, []any{p, v1, cname})
						} else {
							return nil
						}
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Tests only the SSA names whose single-use status matters for a threading candidate.
func xaAirOptLCbrSingleUsesP(names any, usesM any) any {
	return alOr(
		(names == nil),
		func() any {
			return alAnd(
				alEqual(alGet(usesM, alHead(names)), 1),
				func() any {
					return xaAirOptLCbrSingleUsesP(alTail(names), usesM)
				},
			)
		},
	)
}

// True when an AIR fact list proves a static vector lookup-table kind (`vec` or packed typed vector).
// local
func xaAirOptLicmVecKindP(facts any) any {
	if (facts == nil) {
		return nil
	} else if (pairp(alHead(facts)) &&
		alEqual(alHead(alHead(facts)), "kind") &&
		pairp(alTail(alHead(facts))) &&
		alEqual(nth(1, alHead(facts)), "vec")) {
		return true
	} else {
		return xaAirOptLicmVecKindP(alTail(facts))
	}
}

// True for a static data-section string or vector LUT constant `(h.const (data sym))` (2 insns on x86-64, 3 on AArch64);
// never matches boxed `f64` data constants so branchless `fabs` and cold-path box-sinking patterns stay intact.
func xaAirOptLicmDconstP(ins any) any {
	dsts := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	facts := xaAirInstFacts(ins)
	return alAnd(
		pairp(dsts),
		func() any {
			return alAnd(
				alEqual(nth(1, alHead(dsts)), "val"),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "h.const"),
						func() any {
							return alAnd(
								pairp(args),
								func() any {
									return alAnd(
										(alTail(args) == nil),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")),
												func() any {
													return alOr(
														xaAirOptLicmStrKindP(facts),
														func() any {
															return alOr(xaAirOptLicmVecKindP(facts), func() any { return xaAirOptLicmPvecKindP(facts) })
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

// True when `ins` is a static lookup-table string (`(attr slen N)` with `N >= 128`) worth hoisting past cold safepoints.
// local
func xaAirOptLicmLutStrP(ins any) any {
	sl := xaAirOptKbAttrInt(xaAirInstAttrs(ins), "slen")
	return ((!(sl == nil)) && (sl >= 128))
}

// True when candidate `c` in a non-cold block is worth hoisting on its own under the register-pressure budget.
func xaAirOptLicmWantP(c any, skipP any, cx any) any {
	return alAnd(
		(!(c == nil)),
		func() any {
			return alAnd(
				(!alTruthy(skipP)),
				func() any {
					return alOr(
						alAnd(
							(!(alTruthy(alVecRef(cx, 5)))),
							func() any {
								return alAnd((!(alTruthy(alVecRef(cx, 10)))), func() any { return xaAirOptLicmFconstP(c) })
							},
						),
						func() any {
							return alAnd(
								xaAirOptLicmDconstP(c),
								func() any {
									return alOr(
										((!(alTruthy(alVecRef(cx, 5)))) && (!(alTruthy(alVecRef(cx, 10))))),
										func() any {
											return xaAirOptLicmLutStrP(c)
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

// Counts non-cold blocks/insts and total blocks against LICM's small-loop pressure-measurement bound.
func xaAirOptLicmSmallHotP(bids any, bm any, blocks any, nb int64, ni int64) any {
	return xaAirOptLicmSmallHotLoop(bids, bm, blocks, nb, ni, 0)
}

// Tail-recursive bound check: hot_blks <= 64, hot_insts <= 700, total_blks <= 220 (covers unrolled LUT loops like base64).
// local
func xaAirOptLicmSmallHotLoop(bids any, bm any, blocks any, nb int64, ni int64, tot int64) any {
	if ((nb > 64) || (ni > 700) || (tot > 220)) {
		return nil
	} else if (bids == nil) {
		return true
	} else if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, alHead(bids))), "cold")) {
		return xaAirOptLicmSmallHotLoop(alTail(bids), bm, blocks, nb, ni, alWrap((tot + 1)))
	} else {
		return xaAirOptLicmSmallHotLoop(
			alTail(bids),
			bm,
			blocks,
			alWrap((nb + 1)),
			alWrap((ni + alLen(alGet(bm, alHead(bids))))),
			alWrap((tot + 1)),
		)
	}
}

// Records zero-cost `l.val.bits` and `l.fix.word` copy aliases of one block's staying instructions into `amap`.
// local
func xaAirOptLicmAliasInsts(insts []any, i int64, n int64, hs any, amap any) any {
	if (i >= n) {
		return amap
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ok := alAnd(
			(!(alTruthy(xaAirOptLicmMovedP(ins, hs)))),
			func() any {
				return alAnd(
					pairp(dsts),
					func() any {
						return alAnd(
							(alTail(dsts) == nil),
							func() any {
								return alAnd(
									(alEqual(op, "l.val.bits") || alEqual(op, "l.fix.word")),
									func() any {
										return alAnd(
											pairp(args),
											func() any {
												return alAnd((alTail(args) == nil), func() any { return xaAirOptLicmVarP(alHead(args)) })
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
			return xaAirOptLicmAliasInsts(insts, alWrap((i + 1)), n, hs, amap)
		} else {
			dn := nth(0, alHead(dsts))
			sn := nth(1, alHead(args))
			return xaAirOptLicmAliasInsts(
				insts,
				alWrap((i + 1)),
				n,
				hs,
				func() any { if (alEqual(dn, sn) || alHas(amap, dn)) { return amap }; return alPut(amap, dn, []any{alSym("var"), sn}) }(),
			)
		}
	}
}

// Builds a pressure-estimation alias map layering zero-cost `val.bits`/`fix.word` copies onto `msub`.
func xaAirOptLicmAliasMap(bids any, bm any, blocks any, hs any, msub any) any {
	if (bids == nil) {
		return msub
	} else {
		b := alHead(bids)
		return xaAirOptLicmAliasMap(
			alTail(bids),
			bm,
			blocks,
			hs,
			func() any {
				if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, b)), "cold")) {
					return msub
				} else {
					iv := alGet(bm, b)
					return xaAirOptLicmAliasInsts(iv, 0, alLen(iv), hs, msub)
				}
			}(),
		)
	}
}

// True when any instruction in `insts[i..n)` reads SSA variable `dn` (resolved through `msub`).
// local
func xaAirOptLicmInstsReadP(insts []any, i int64, n int64, dn any, msub any) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirOptLicmVarsHasP(xaAirOptLicmTermVars(xaAirInstArgs(alVecRef(insts, i)), nil), dn, msub)) {
		return true
	} else {
		return xaAirOptLicmInstsReadP(insts, alWrap((i + 1)), n, dn, msub)
	}
}

// True when any name in `vs` resolves through `msub` to `dn`.
// local
func xaAirOptLicmVarsHasP(vs any, dn any, msub any) bool {
	if (vs == nil) {
		return nil
	} else if alEqual(xaAirOptLicmResolve(alHead(vs), msub, 0), dn) {
		return true
	} else {
		return xaAirOptLicmVarsHasP(alTail(vs), dn, msub)
	}
}

// Counts distinct non-cold loop blocks reading `dn` (capped at 3).
// local
func xaAirOptLicmUseBlks(dn any, bids any, bm any, blocks any, msub any, cnt int64) int64 {
	if ((bids == nil) || (cnt >= 3)) {
		return cnt
	} else {
		b := alHead(bids)
		blk := alVecRef(blocks, b)
		if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")) {
			return xaAirOptLicmUseBlks(dn, alTail(bids), bm, blocks, msub, cnt)
		} else {
			iv := alGet(bm, b)
			tm := xaAirBlkTerm(blk)
			hit := alOr(
				xaAirOptLicmInstsReadP(iv, 0, alLen(iv), dn, msub),
				func() any {
					return alAnd(
						(!(tm == nil)),
						func() any {
							return xaAirOptLicmVarsHasP(xaAirOptLicmTermVars(xaAirTermArgs(tm), nil), dn, msub)
						},
					)
				},
			)
			return xaAirOptLicmUseBlks(
				dn,
				alTail(bids),
				bm,
				blocks,
				msub,
				func() any { if alTruthy(hit) { return alWrap((cnt + 1)) }; return cnt }(),
			)
		}
	}
}

// Promotes optional length loads that either merge >= 2 duplicate loads or are already live across >= 3 non-cold blocks.
func xaAirOptLicmTrimOpt(us any, groups any, subst any, opt any, bids any, bm any, cx any) any {
	if (alLen(opt) == 0) {
		return opt
	} else {
		return xaAirOptLicmTrimOptLoop(
			us,
			groups,
			xaAirOptLicmMergeSubst(subst, alVecRef(cx, 8)),
			opt,
			bids,
			bm,
			alVecRef(cx, 4),
		)
	}
}

// Counts total operand references to `dn` (resolved through `msub`) in `insts[i..n)` up to cap `lim`.
// local
func xaAirOptLicmInstsRcnt(insts []any, i int64, n int64, dn any, msub any, cnt int64, lim int64) int64 {
	if ((i >= n) || (cnt >= lim)) {
		return cnt
	} else {
		return xaAirOptLicmInstsRcnt(
			insts,
			alWrap((i + 1)),
			n,
			dn,
			msub,
			xaAirOptLicmVarsCnt(
				xaAirOptLicmTermVars(xaAirInstArgs(alVecRef(insts, i)), nil),
				dn,
				msub,
				cnt,
				lim,
			),
			lim,
		)
	}
}

// Counts names in `vs` resolving through `msub` to `dn`, stopping at `lim`.
// local
func xaAirOptLicmVarsCnt(vs any, dn any, msub any, cnt int64, lim int64) int64 {
	if ((vs == nil) || (cnt >= lim)) {
		return cnt
	} else if alEqual(xaAirOptLicmResolve(alHead(vs), msub, 0), dn) {
		return xaAirOptLicmVarsCnt(alTail(vs), dn, msub, alWrap((cnt + 1)), lim)
	} else {
		return xaAirOptLicmVarsCnt(alTail(vs), dn, msub, cnt, lim)
	}
}

// Counts total non-cold loop reads of `dn` up to cap `lim`.
// local
func xaAirOptLicmUseCnt(dn any, bids any, bm any, blocks any, msub any, cnt int64, lim int64) int64 {
	if ((bids == nil) || (cnt >= lim)) {
		return cnt
	} else {
		b := alHead(bids)
		blk := alVecRef(blocks, b)
		if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")) {
			return xaAirOptLicmUseCnt(dn, alTail(bids), bm, blocks, msub, cnt, lim)
		} else {
			iv := alGet(bm, b)
			return xaAirOptLicmUseCnt(
				dn,
				alTail(bids),
				bm,
				blocks,
				msub,
				xaAirOptLicmInstsRcnt(iv, 0, alLen(iv), dn, msub, cnt, lim),
				lim,
			)
		}
	}
}

// Tail-recursive walk backing `xa-air-opt-licm-trim-opt`.
// local
func xaAirOptLicmTrimOptLoop(us any, groups any, msub any, opt any, bids any, bm any, blocks any) any {
	if ((us == nil) || (alLen(opt) == 0)) {
		return opt
	} else {
		ins := alHead(us)
		dn := nth(0, alHead(xaAirInstDsts(ins)))
		inOpt := alHas(opt, dn)
		ldP := alAnd(
			inOpt,
			func() any {
				return alEq(xaAirOptLicmOpClass(xaAirOptLicmOpstr(xaAirInstOp(ins))), alSym("load"))
			},
		)
		lutP := alAnd(
			inOpt,
			func() any {
				return alAnd(
					(!alTruthy(ldP)),
					func() any {
						return alAnd(xaAirOptLicmDconstP(ins), func() any { return xaAirOptLicmLutStrP(ins) })
					},
				)
			},
		)
		promo := alOr(
			alAnd(
				ldP,
				func() any {
					return (pairp(alGet(groups, dn)) || (xaAirOptLicmUseBlks(dn, bids, bm, blocks, msub, 0) >= 3))
				},
			),
			func() any {
				return alAnd(lutP, func() any { return (xaAirOptLicmUseCnt(dn, bids, bm, blocks, msub, 0, 4) >= 4) })
			},
		)
		return xaAirOptLicmTrimOptLoop(
			alTail(us),
			groups,
			msub,
			func() any { if alTruthy(promo) { return alDel(opt, dn) }; return opt }(),
			bids,
			bm,
			blocks,
		)
	}
}

// True when `xnm` is a provably narrow `i64` (`|x| <= 2^50`) so `(x << 3) + 8*k` (|8*k| <= 2^40) never wraps `i64`.
// local
func xaAirOptLNarrow50P(xnm any, valtbl any, blocks any, depth int64) bool {
	if (depth >= 3) {
		return nil
	} else {
		ent := alGet(valtbl, xnm)
		dty := func() any { if (pairp(ent) && (!(nth(1, ent) == nil))) { return alStr(nth(1, ent)) }; return "" }()
		dop := func() any { if (pairp(ent) && (!(nth(5, ent) == nil))) { return alStr(nth(5, ent)) }; return "" }()
		if (!(alEqual(dty, "i64"))) {
			return nil
		} else if (alEqual(dop, "l.sext") || alEqual(dop, "l.zext")) {
			site := xaAirOptLicmSite(xnm, valtbl, blocks)
			sargs := func() any { if ((!(site == nil)) && (!(nth(1, site) == nil))) { return xaAirInstArgs(nth(1, site)) }; return nil }()
			srcOp := func() any {
				if (pairp(sargs) && alEq(xaAirVOpTag(alHead(sargs)), alSym("imm-type")) && pairp(alTail(sargs))) {
					return nth(1, sargs)
				} else if pairp(sargs) {
					return alHead(sargs)
				} else {
					return nil
				}
			}()
			sw := func() any { if (srcOp == nil) { return 0 }; return xaAirOptKbWidth(xaAirVOpType(srcOp, valtbl)) }()
			return ((sw > 0) && (sw <= 32))
		} else if alEqual(dop, "l.and") {
			site := xaAirOptLicmSite(xnm, valtbl, blocks)
			sargs := func() any { if ((!(site == nil)) && (!(nth(1, site) == nil))) { return xaAirInstArgs(nth(1, site)) }; return nil }()
			return (pairp(sargs) &&
				pairp(alTail(sargs)) &&
				((alEq(xaAirVOpTag(nth(0, sargs)), alSym("imm-i")) &&
						(xaAirVOpArg1(nth(0, sargs)) >= 0) &&
						(xaAirVOpArg1(nth(0, sargs)) <= 1125899906842624)) ||
					(alEq(xaAirVOpTag(nth(1, sargs)), alSym("imm-i")) &&
						(xaAirVOpArg1(nth(1, sargs)) >= 0) &&
						(xaAirVOpArg1(nth(1, sargs)) <= 1125899906842624))))
		} else if alEqual(dop, "l.sar") {
			site := xaAirOptLicmSite(xnm, valtbl, blocks)
			sargs := func() any { if ((!(site == nil)) && (!(nth(1, site) == nil))) { return xaAirInstArgs(nth(1, site)) }; return nil }()
			return (pairp(sargs) &&
				pairp(alTail(sargs)) &&
				((alEq(xaAirVOpTag(nth(1, sargs)), alSym("imm-i")) &&
						alTruthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1, sargs)))) &&
						((xaAirVOpArg1(nth(1, sargs)) & 63) >= 13)) ||
					(alEq(xaAirVOpTag(nth(0, sargs)), alSym("var")) &&
						alTruthy(xaAirOptLNarrow50P(xaAirVOpArg1(nth(0, sargs)), valtbl, blocks, alWrap((depth + 1)))))))
		} else if alEqual(dop, "l.shr") {
			site := xaAirOptLicmSite(xnm, valtbl, blocks)
			sargs := func() any { if ((!(site == nil)) && (!(nth(1, site) == nil))) { return xaAirInstArgs(nth(1, site)) }; return nil }()
			return (pairp(sargs) &&
				pairp(alTail(sargs)) &&
				alEq(xaAirVOpTag(nth(1, sargs)), alSym("imm-i")) &&
				alTruthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1, sargs)))) &&
				((xaAirVOpArg1(nth(1, sargs)) & 63) >= 14))
		} else {
			return nil
		}
	}
}

// Extended `(l.sar (l.add (l.shl x 3) 8*k) 3)` -> `(l.add x k)` matcher for narrow50 `x` (sext/zext, masked, shifted).
func xaAirOptLMatchSar3AddExt(a0 any, defM any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(a0), alSym("var")))) {
		return nil
	} else {
		da := alGet(defM, xaAirVOpArg1(a0))
		if (!(pairp(da) && alEq(alHead(da), alSym("add-imm")) && alEq(xaAirVOpTag(nth(1, da)), alSym("var")))) {
			return nil
		} else {
			k8 := nth(2, da)
			ds := alGet(defM, xaAirVOpArg1(nth(1, da)))
			if (numberp(k8) &&
				(!f64p(k8)) &&
				(alMod(k8, 8) == 0) &&
				(k8 >= -1099511627776) &&
				(k8 <= 1099511627775) &&
				pairp(ds) &&
				alEq(alHead(ds), alSym("shl")) &&
				(nth(2, ds) == 3) &&
				alEq(xaAirVOpTag(nth(1, ds)), alSym("var")) &&
				alTruthy(xaAirOptLNarrow50P(xaAirVOpArg1(nth(1, ds)), valtbl, blocks, 0))) {
				return alCons(nth(1, ds), alDiv(k8, 8))
			} else {
				return nil
			}
		}
	}
}

// True when `op` is a shift-factorable modular `i64` binary op (`l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`).
// local
func xaAirOptSfOpP(op any) bool {
	return (alEqual(op, "l.or") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub"))
}

// Returns true when any block in `blocks[b..nb)` has an `l.shl` instruction (cross-block factoring candidate).
// local
func xaAirOptSfHasCandP(blocks []any, b int64, nb int64) bool {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptSfHasShlIs(iv, 0, alLen(iv))
	}()) {
		return true
	} else {
		return xaAirOptSfHasCandP(blocks, alWrap((b + 1)), nb)
	}
}

// local
func xaAirOptSfHasShlIs(insts []any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i))), "l.shl") {
		return true
	} else {
		return xaAirOptSfHasShlIs(insts, alWrap((i + 1)), n)
	}
}

// Collect SSA vars that feed a `l.sar _ 3` (directly or through pure `sf-op` chains) in reverse-RPO.
// local
func xaAirOptSfSar3Uses(rrpo any, blocks []any, acc any) any {
	if (rrpo == nil) {
		return acc
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, alHead(rrpo)))
		return xaAirOptSfSar3Uses(alTail(rrpo), blocks, xaAirOptSfSar3Is(iv, alWrap((alLen(iv) - 1)), acc))
	}
}

// Counts direct `(l.sar v 3)` uses and propagates transitive shift-factor demand backward over one block.
// local
func xaAirOptSfSar3Is(insts []any, i int64, acc any) any {
	if (i < 0) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		acc1 := func() any {
			if (alEqual(op, "l.sar") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
				vn := xaAirVOpArg1(nth(0, args))
				c := alGet(acc, vn)
				return alPut(acc, vn, func() any { if numberp(c) { return alWrap((c + 1)) }; return 1 }())
			} else if ((!(d0 == nil)) &&
				alHas(acc, d0) &&
				alTruthy(xaAirOptSfOpP(op)) &&
				pairp(args) &&
				pairp(alTail(args))) {
				a0 := nth(0, args)
				a1 := nth(1, args)
				m1 := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return alPut(acc, xaAirVOpArg1(a0), true) }; return acc }()
				if alEq(xaAirVOpTag(a1), alSym("var")) {
					return alPut(m1, xaAirVOpArg1(a1), true)
				} else {
					return m1
				}
			} else {
				return acc
			}
		}()
		return xaAirOptSfSar3Is(insts, alWrap((i - 1)), acc1)
	}
}

// Looks up an SSA variable's whole-function use count, returning 0 when absent.
// local
func xaAirOptSfUses(usesM any, vn any) int64 {
	c := alGet(usesM, vn)
	if (c == nil) {
		return 0
	} else {
		return c
	}
}

// Updates `fit61-m` (and `fit60-m` via 2nd map) for one `i64` instruction whose output provably fits signed 61 bits (or ±2^58).
// local
func xaAirOptSfTrackFit61(d0 any, op any, args any, valtbl any, fit61M any, fit60M any, ltM any, ge0M any) any {
	f61 := func() any {
		if (alEqual(op, "l.ctz") || alEqual(op, "l.clz") || alEqual(op, "l.popcnt")) {
			return alPut(fit61M, d0, true)
		} else if alEqual(op, "l.zext") {
			s := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return nth(1, args) }; return alHead(args) }()
			sty := func() any { if (s == nil) { return "" }; return alStr(xaAirVOpType(s, valtbl)) }()
			if (alEqual(sty, "b1") || alEqual(sty, "i8") || alEqual(sty, "i16") || alEqual(sty, "i32")) {
				return alPut(fit61M, d0, true)
			} else {
				return fit61M
			}
		} else if alEqual(op, "l.sext") {
			s := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return nth(1, args) }; return alHead(args) }()
			sty := func() any { if (s == nil) { return "" }; return alStr(xaAirVOpType(s, valtbl)) }()
			if (alEqual(sty, "i8") || alEqual(sty, "i16") || alEqual(sty, "i32")) {
				return alPut(fit61M, d0, true)
			} else {
				return fit61M
			}
		} else if (alEqual(op, "l.sar") && pairp(args) && pairp(alTail(args))) {
			a0 := nth(0, args)
			a1 := nth(1, args)
			if ((alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirLFixnumFits(xaAirVOpArg1(a1))) &&
					((xaAirVOpArg1(a1) & 63) >= 3)) ||
				alTruthy(xaAirOptLOpFit61P(a0, fit61M, valtbl))) {
				return alPut(fit61M, d0, true)
			} else {
				return fit61M
			}
		} else if (alEqual(op, "l.shr") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			alTruthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1, args)))) &&
			((xaAirVOpArg1(nth(1, args)) & 63) >= 4)) {
			return alPut(fit61M, d0, true)
		} else if (alEqual(op, "l.and") && pairp(args) && pairp(alTail(args))) {
			a0 := nth(0, args)
			a1 := nth(1, args)
			if ((alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					(xaAirVOpArg1(a0) >= 0) &&
					(xaAirVOpArg1(a0) <= 1152921504606846975)) ||
				(alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					(xaAirVOpArg1(a1) >= 0) &&
					(xaAirVOpArg1(a1) <= 1152921504606846975)) ||
				(alTruthy(xaAirOptLOpFit61P(a0, fit61M, valtbl)) &&
					alTruthy(xaAirOptLOpFit61P(a1, fit61M, valtbl)))) {
				return alPut(fit61M, d0, true)
			} else {
				return fit61M
			}
		} else if ((alEqual(op, "l.or") || alEqual(op, "l.xor")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alTruthy(xaAirOptLOpFit61P(nth(0, args), fit61M, valtbl)) &&
			alTruthy(xaAirOptLOpFit61P(nth(1, args), fit61M, valtbl))) {
			return alPut(fit61M, d0, true)
		} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && pairp(args) && pairp(alTail(args))) {
			a0 := nth(0, args)
			a1 := nth(1, args)
			sp := alEqual(op, "l.sub")
			v := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaAirVOpArg1(a0) }; return nil }()
			k := func() any { if (alEq(xaAirVOpTag(a1), alSym("imm-i")) && alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a1)))) { return xaAirVOpArg1(a1) }; return nil }()
			if ((!(v == nil)) && (!(k == nil)) && alHas(fit60M, v) && (k >= -1048576) && (k <= 1048576)) {
				return alPut(fit61M, d0, true)
			} else if ((!alTruthy(sp)) &&
				(!(v == nil)) &&
				(!(k == nil)) &&
				(k >= 1) &&
				alTruthy(func() any {
					lm := alGet(ltM, v)
					return (numberp(lm) && (k <= lm))
				}())) {
				return alPut(fit61M, d0, true)
			} else if (alTruthy(sp) && (!(v == nil)) && (!(k == nil)) && (k >= 1) && (k <= 64) && alHas(ge0M, v)) {
				return alPut(fit61M, d0, true)
			} else {
				return fit61M
			}
		} else {
			return fit61M
		}
	}()
	f60 := func() any {
		if (alEqual(op, "l.ctz") ||
			alEqual(op, "l.clz") ||
			alEqual(op, "l.popcnt") ||
			alEqual(op, "l.sext") ||
			alEqual(op, "l.zext")) {
			if alHas(f61, d0) {
				return alPut(fit60M, d0, true)
			} else {
				return fit60M
			}
		} else if (alEqual(op, "l.and") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			((alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i")) &&
					(xaAirVOpArg1(nth(0, args)) >= 0) &&
					(xaAirVOpArg1(nth(0, args)) <= 288230376151711743)) ||
				(alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
					(xaAirVOpArg1(nth(1, args)) >= 0) &&
					(xaAirVOpArg1(nth(1, args)) <= 288230376151711743)))) {
			return alPut(fit60M, d0, true)
		} else if (alEqual(op, "l.sar") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			alTruthy(xaAirLFixnumFits(xaAirVOpArg1(nth(1, args)))) &&
			((xaAirVOpArg1(nth(1, args)) & 63) >= 6)) {
			return alPut(fit60M, d0, true)
		} else {
			return fit60M
		}
	}()
	return alCons(f61, f60)
}

// True when `d0` (result of factoring an immediate across `l.shl _ k`) reaches a same-block cancellation (`l.sar 3`,
// `l.eq`/`l.ne 0`, `l.loadx` for `k=2,3`, or a shifted binary combine), preventing no-op rewrites like `(x<<3)-8 -> (x-1)<<3`.
// local
func xaAirOptSfImmPaysP(insts []any, i int64, n int64, d0 any, k int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		if (!(alTruthy(xaAirOptLDpNoncallNogcP(op, attrs)))) {
			return nil
		} else if (alEqual(op, "l.sar") &&
			(k == 3) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, args)), d0) &&
			alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
			return true
		} else if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			(k == 3) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			((alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, args)), d0) &&
					alEqual(nth(1, args), []any{alSym("imm-i"), 0})) ||
				(alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, args)), d0) &&
					alEqual(nth(0, args), []any{alSym("imm-i"), 0})))) {
			return true
		} else if (alEqual(op, "l.loadx") &&
			((k == 2) || (k == 3)) &&
			(xaListLen(args) >= 4) &&
			alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(2, args)), d0) &&
			alEqual(nth(3, args), []any{alSym("imm-i"), 1})) {
			return true
		} else if (alTruthy(xaAirOptSfOpP(op)) &&
			(attrs == nil) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			((alEq(xaAirVOpTag(nth(0, args)), alSym("var")) && alEqual(xaAirVOpArg1(nth(0, args)), d0)) ||
				(alEq(xaAirVOpTag(nth(1, args)), alSym("var")) && alEqual(xaAirVOpArg1(nth(1, args)), d0)))) {
			dsts := xaAirInstDsts(ins)
			if (pairp(dsts) && (alTail(dsts) == nil)) {
				a0 := nth(0, args)
				a1 := nth(1, args)
				if (alEq(xaAirVOpTag(a0), alSym("var")) && alEq(xaAirVOpTag(a1), alSym("var"))) {
					return xaAirOptSfDefShlKP(
						insts,
						0,
						n,
						xaAirVOpArg1(func() any { if alEqual(xaAirVOpArg1(a0), d0) { return a1 }; return a0 }()),
						k,
					)
				} else {
					return xaAirOptSfImmPaysP(insts, alWrap((i + 1)), n, xaAirVDstName(alHead(dsts)), k)
				}
			} else {
				panic("non-exhaustive")
			}
		} else {
			return xaAirOptSfImmPaysP(insts, alWrap((i + 1)), n, d0, k)
		}
	}
}

// True when `o` is defined in `insts[i..n)` by `(l.shl _ (i k))`: only a genuinely shifted partner makes a combine pay
// (a combine with a tagged word would reassociate `(x<<k) - c` into a form whose tag0 result no checker can prove).
// local
func xaAirOptSfDefShlKP(insts []any, i int64, n int64, o any, k int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), o)) {
			return (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.shl") &&
				pairp(as) &&
				pairp(alTail(as)) &&
				alEqual(nth(1, as), []any{alSym("imm-i"), k}))
		} else {
			return xaAirOptSfDefShlKP(insts, alWrap((i + 1)), n, o, k)
		}
	}
}

// Matches `(= (d0 i64) (op a0 a1))` for shift factoring: returns `('bin x y k)` or `('imm-r x c2 k)` or `('imm-l c2 y k)` or nil.
// local
func xaAirOptSfMatchBit(d0 any, op any, a0 any, a1 any, usesM any, shlM any, sar3M any, insts any, i int64, n int64) any {
	t0 := xaAirVOpTag(a0)
	t1 := xaAirVOpTag(a1)
	v0 := func() any { if alEq(t0, alSym("var")) { return xaAirVOpArg1(a0) }; return nil }()
	v1 := func() any { if alEq(t1, alSym("var")) { return xaAirVOpArg1(a1) }; return nil }()
	s0 := func() any { if (v0 == nil) { return nil }; return alGet(shlM, v0) }()
	s1 := func() any { if (v1 == nil) { return nil }; return alGet(shlM, v1) }()
	ud := xaAirOptSfUses(usesM, d0)
	sc := alGet(sar3M, d0)
	allSar3 := ((ud >= 1) && numberp(sc) && (sc == ud))
	if ((!(s0 == nil)) && (!(s1 == nil)) && (alTail(s0) == alTail(s1))) {
		u0 := xaAirOptSfUses(usesM, v0)
		u1 := xaAirOptSfUses(usesM, v1)
		if (((u0 <= 1) && (u1 <= 1)) ||
			(((u0 <= 1) || (u1 <= 1)) && (ud <= 1)) ||
			((alTail(s0) == 3) && alTruthy(allSar3))) {
			return []any{alSym("bin"), alHead(s0), alHead(s1), alTail(s0)}
		} else {
			return nil
		}
	} else if ((!(s0 == nil)) &&
		alEq(t1, alSym("imm-i")) &&
		(((alTail(s0) == 3) && (alTruthy(allSar3) || ((ud <= 1) && alHas(sar3M, d0)))) ||
			((ud <= 1) &&
				(xaAirOptSfUses(usesM, v0) <= 1) &&
				alTruthy(xaAirOptSfImmPaysP(insts, alWrap((i + 1)), n, d0, alTail(s0)))))) {
		c := xaAirVOpArg1(a1)
		k := alTail(s0)
		if (alTruthy(xaAirOptKbWordP(c)) && (alMod(c, xaAirOptKbPow2(k)) == 0)) {
			return []any{alSym("imm-r"), alHead(s0), xaAirDpSarExact(c, k), k}
		} else {
			return nil
		}
	} else if ((!(s1 == nil)) &&
		alEq(t0, alSym("imm-i")) &&
		(((alTail(s1) == 3) && (alTruthy(allSar3) || ((ud <= 1) && alHas(sar3M, d0)))) ||
			((ud <= 1) &&
				(xaAirOptSfUses(usesM, v1) <= 1) &&
				alTruthy(xaAirOptSfImmPaysP(insts, alWrap((i + 1)), n, d0, alTail(s1)))))) {
		c := xaAirVOpArg1(a0)
		k := alTail(s1)
		if (alTruthy(xaAirOptKbWordP(c)) && (alMod(c, xaAirOptKbPow2(k)) == 0)) {
			return []any{alSym("imm-l"), xaAirDpSarExact(c, k), alHead(s1), k}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when `l.sext`/`l.zext` extends a strictly sub-64-bit source (`i8`/`i16`/`i32`, plus `b1` for `l.zext`).
// local
func xaAirOptSfNarrowExtP(op any, args any, valtbl any) any {
	s := func() any {
		if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) {
			return nth(1, args)
		} else if pairp(args) {
			return alHead(args)
		} else {
			return nil
		}
	}()
	sty := func() any { if (s == nil) { return "" }; return alStr(xaAirVOpType(s, valtbl)) }()
	if alEqual(op, "l.sext") {
		return (alEqual(sty, "i8") || alEqual(sty, "i16") || alEqual(sty, "i32"))
	} else if alEqual(op, "l.zext") {
		return (alEqual(sty, "b1") || alEqual(sty, "i8") || alEqual(sty, "i16") || alEqual(sty, "i32"))
	} else {
		return nil
	}
}

// True when `i64` word `w` (shifted by 3 for `l.fix.word`) satisfies `w >> 3 in [-2^58, 2^58 - 1]`.
// local
func xaAirOptSfW60P(w any, blocks any, valtbl any) any {
	st := xaAirOptLicmSite(w, valtbl, blocks)
	ins := func() any { if pairp(st) { return nth(1, st) }; return nil }()
	op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
	as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if (alEqual(op, "l.and") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
		m := xaAirVOpArg1(nth(1, as))
		return alAnd(xaAirOptKbWordP(m), func() any { return ((m >= 0) && (m <= 2305843009213693951)) })
	} else if (alEqual(op, "l.shl") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
		st3 := xaAirOptLicmSite(xaAirVOpArg1(nth(0, as)), valtbl, blocks)
		i3 := func() any { if pairp(st3) { return nth(1, st3) }; return nil }()
		op3 := func() any { if (i3 == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(i3)) }()
		a3 := func() any { if (i3 == nil) { return nil }; return xaAirInstArgs(i3) }()
		return alOr(
			xaAirOptSfNarrowExtP(op3, a3, valtbl),
			func() any {
				return alOr(
					alEqual(op3, "l.ctz"),
					func() any {
						return alOr(
							alEqual(op3, "l.clz"),
							func() any {
								return alOr(
									alEqual(op3, "l.popcnt"),
									func() any {
										return alOr(
											alAnd(
												alEqual(op3, "l.and"),
												func() any {
													return alAnd(
														pairp(a3),
														func() any {
															return alAnd(
																pairp(alTail(a3)),
																func() any {
																	return alAnd(
																		alEq(xaAirVOpTag(nth(1, a3)), alSym("imm-i")),
																		func() any {
																			return alAnd(
																				xaAirOptKbWordP(xaAirVOpArg1(nth(1, a3))),
																				func() any {
																					return ((xaAirVOpArg1(nth(1, a3)) >= 0) && (xaAirVOpArg1(nth(1, a3)) <= 288230376151711743))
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
												return alAnd(
													alEqual(op3, "l.sar"),
													func() any {
														return alAnd(
															pairp(a3),
															func() any {
																return alAnd(
																	pairp(alTail(a3)),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(nth(1, a3)), alSym("imm-i")),
																			func() any {
																				return alAnd(
																					xaAirLFixnumFits(xaAirVOpArg1(nth(1, a3))),
																					func() any {
																						return ((xaAirVOpArg1(nth(1, a3)) & 63) >= 6)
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
	} else {
		return nil
	}
}

// True when `val (fix)` var `q` is provably in `[-2^58, 2^58 - 1]` (via `(range)` fact or join of `l.fix.word(w60)` edges).
// local
func xaAirOptSfVfix60P(q any, blocks any, nb any, valtbl any, instTgts any, incM any) any {
	rg := xaAirOptKbParamRng(xaAirVValFacts(q, valtbl))
	if (pairp(rg) && (alHead(rg) >= -288230376151711744) && (alTail(rg) <= 288230376151711743)) {
		return true
	} else {
		st := xaAirOptLicmSite(q, valtbl, blocks)
		if (st == nil) {
			return nil
		} else if (!(nth(1, st) == nil)) {
			ins := nth(1, st)
			as := xaAirInstArgs(ins)
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word"),
				func() any {
					return alAnd(
						pairp(as),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(alHead(as)), alSym("var")),
								func() any {
									return xaAirOptSfW60P(xaAirVOpArg1(alHead(as)), blocks, valtbl)
								},
							)
						},
					)
				},
			)
		} else if (nth(0, st) > 0) {
			blk := alVecRef(blocks, nth(0, st))
			bn := alStr(xaAirBlkName(blk))
			bad := alOr(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), func() any { return alHas(instTgts, bn) })
			pos := func() any { if alTruthy(bad) { return -1 }; return xaAirOptSfParamPos(xaAirBlkParams(blk), q, 0) }()
			eds := func() any { if (pos >= 0) { return xaAirSroaIncPos(alGet(incM, bn), pos, nil) }; return nil }()
			return alAnd(pairp(eds), func() any { return xaAirOptSfVfix60EdsOk(eds, q, blocks, valtbl) })
		} else {
			return nil
		}
	}
}

// Returns the 0-based parameter slot index of `q` in `ps`, or -1 when absent.
func xaAirOptSfParamPos(ps any, q any, j int64) any {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), q) {
		return j
	} else {
		return xaAirOptSfParamPos(alTail(ps), q, alWrap((j + 1)))
	}
}

// Verifies every non-self incoming edge of a `val (fix)` join param satisfies the `[-2^58, 2^58-1]` bound.
// local
func xaAirOptSfVfix60EdsOk(eds any, q any, blocks any, valtbl any) any {
	if (eds == nil) {
		return true
	} else {
		a := alTail(alHead(eds))
		av := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
		if (av == nil) {
			return nil
		} else if alEqual(av, q) {
			return xaAirOptSfVfix60EdsOk(alTail(eds), q, blocks, valtbl)
		} else {
			rg := xaAirOptKbParamRng(xaAirVValFacts(av, valtbl))
			ok := alOr(
				(pairp(rg) && (alHead(rg) >= -288230376151711744) && (alTail(rg) <= 288230376151711743)),
				func() any {
					return func() any {
						st := xaAirOptLicmSite(av, valtbl, blocks)
						ins := func() any { if pairp(st) { return nth(1, st) }; return nil }()
						as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
						return alAnd(
							(!(ins == nil)),
							func() any {
								return alAnd(
									alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word"),
									func() any {
										return alAnd(
											pairp(as),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(alHead(as)), alSym("var")),
													func() any {
														return xaAirOptSfW60P(xaAirVOpArg1(alHead(as)), blocks, valtbl)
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
			return alAnd(ok, func() any { return xaAirOptSfVfix60EdsOk(alTail(eds), q, blocks, valtbl) })
		}
	}
}

// Check whether every incoming edge arg to `(bn, pos)` (ignoring self-id `pn`) is `fit61` (`mode=0`) or `fit60` (`mode=1`).
// local
func xaAirOptSfBpFitP(eds any, pn any, blocks []any, nb int64, valtbl any, instTgts any, incM any, mode int64) any {
	return alAnd(
		pairp(eds),
		func() any {
			return xaAirOptSfBpEdsOk(eds, pn, blocks, nb, valtbl, instTgts, incM, mode)
		},
	)
}

// Verifies every non-self incoming edge of an `i64` block param satisfies `fit61` (`mode=0`) or `fit60` (`mode=1`).
// local
func xaAirOptSfBpEdsOk(eds any, pn any, blocks any, nb int64, valtbl any, instTgts any, incM any, mode int64) any {
	if (eds == nil) {
		return true
	} else {
		a := alTail(alHead(eds))
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(a), pn)) {
			return xaAirOptSfBpEdsOk(alTail(eds), pn, blocks, nb, valtbl, instTgts, incM, mode)
		} else if alEq(tg, alSym("imm-i")) {
			k := xaAirVOpArg1(a)
			return alAnd(
				xaAirOptKbWordP(k),
				func() any {
					return alAnd(
						func() any { if (mode == 0) { return ((k >= -1152921504606846976) && (k <= 1152921504606846975)) }; return ((k >= -288230376151711744) && (k <= 288230376151711743)) }(),
						func() any {
							return xaAirOptSfBpEdsOk(alTail(eds), pn, blocks, nb, valtbl, instTgts, incM, mode)
						},
					)
				},
			)
		} else if alEq(tg, alSym("var")) {
			st := xaAirOptLicmSite(xaAirVOpArg1(a), valtbl, blocks)
			ins := func() any { if pairp(st) { return nth(1, st) }; return nil }()
			op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
			as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
			ok := func() any {
				if (alEqual(op, "l.sar") &&
					pairp(as) &&
					pairp(alTail(as)) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
					k := xaAirVOpArg1(nth(1, as))
					return alAnd(
						xaAirLFixnumFits(k),
						func() any {
							return func() any {
								if (mode == 0) {
									return ((k & 63) >= 3)
								} else {
									return alOr(
										((k & 63) >= 6),
										func() any {
											return alAnd(
												((k & 63) >= 3),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(0, as)), alSym("var")),
														func() any {
															return func() any {
																wn := xaAirVOpArg1(nth(0, as))
																st2 := xaAirOptLicmSite(wn, valtbl, blocks)
																i2 := func() any { if pairp(st2) { return nth(1, st2) }; return nil }()
																op2 := func() any { if (i2 == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(i2)) }()
																a2 := func() any { if (i2 == nil) { return nil }; return xaAirInstArgs(i2) }()
																return alOr(
																	xaAirOptSfW60P(wn, blocks, valtbl),
																	func() any {
																		return alAnd(
																			alEqual(op2, "l.val.bits"),
																			func() any {
																				return alAnd(
																					pairp(a2),
																					func() any {
																						return alAnd(
																							alEq(xaAirVOpTag(alHead(a2)), alSym("var")),
																							func() any {
																								return xaAirOptSfVfix60P(xaAirVOpArg1(alHead(a2)), blocks, nb, valtbl, instTgts, incM)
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
								}
							}()
						},
					)
				} else if alTruthy(xaAirOptSfNarrowExtP(op, as, valtbl)) {
					return true
				} else if (alEqual(op, "l.and") &&
					pairp(as) &&
					pairp(alTail(as)) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
					m := xaAirVOpArg1(nth(1, as))
					return alAnd(
						xaAirOptKbWordP(m),
						func() any {
							return ((m >= 0) &&
								(m <= func() any { if (mode == 0) { return 1152921504606846975 }; return 288230376151711743 }()))
						},
					)
				} else {
					return nil
				}
			}()
			return alAnd(
				ok,
				func() any {
					return xaAirOptSfBpEdsOk(alTail(eds), pn, blocks, nb, valtbl, instTgts, incM, mode)
				},
			)
		} else {
			return nil
		}
	}
}

// Seed `fit61-m` and `fit60-m` for `i64` block params of block `blk`.
// local
func xaAirOptSfSeedBps(bn any, bps any, j int64, blocks any, nb any, valtbl any, instTgts any, incM any, f61 any, f60 any) any {
	if (bps == nil) {
		return alCons(f61, f60)
	} else {
		p := alHead(bps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		eds := func() any { if alEqual(pty, "i64") { return xaAirSroaIncPos(alGet(incM, bn), j, nil) }; return nil }()
		ok61 := alAnd(
			alEqual(pty, "i64"),
			func() any {
				return xaAirOptSfBpFitP(eds, pn, blocks, nb, valtbl, instTgts, incM, 0)
			},
		)
		ok60 := alAnd(
			ok61,
			func() any {
				return xaAirOptSfBpFitP(eds, pn, blocks, nb, valtbl, instTgts, incM, 1)
			},
		)
		return xaAirOptSfSeedBps(
			bn,
			alTail(bps),
			alWrap((j + 1)),
			blocks,
			nb,
			valtbl,
			instTgts,
			incM,
			func() any { if alTruthy(ok61) { return alPut(f61, pn, true) }; return f61 }(),
			func() any { if alTruthy(ok60) { return alPut(f60, pn, true) }; return f60 }(),
		)
	}
}

// Factors `(l.shl _ k)` through `l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`, cancels `(l.sar (l.shl fit61 3) 3)`, and untags `shl3` cmps.
// local
func xaAirOptSfInsts(insts []any, i int64, n int64, valtbl any, usesM any, sar3M any, shlM any, fit61M any, fit60M any, ltM any, ge0M any, cmM any, lenM any, akM any, subst any, tid int64, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			subst,
			tid,
			chg,
			shlM,
			fit61M,
			fit60M,
			ltM,
			ge0M,
			cmM,
			lenM,
			akM,
		}
	} else {
		orig := alVecRef(insts, i)
		ins := func() any { if (alLen(subst) == 0) { return orig }; return xaAirOptSubstInst(orig, subst) }()
		schg := alOr(chg, func() any { return (!(alEq(orig, ins))) })
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		facts := xaAirInstFacts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVParamType(alHead(dsts))) }; return "" }()
		shl0 := shlM
		fp := func() any { if (alTruthy(one) && alEqual(dty, "i64")) { return xaAirOptSfTrackFit61(d0, op, args, valtbl, fit61M, fit60M, ltM, ge0M) }; return alCons(fit61M, fit60M) }()
		fit1 := alHead(fp)
		fit01 := alTail(fp)
		len1 := func() any {
			if (alTruthy(one) &&
				alEqual(dty, "i64") &&
				alEqual(op, "l.load") &&
				alTruthy(xaAirOptLicmVecLenArgsP(args, valtbl))) {
				return alPut(lenM, d0, true)
			} else {
				return lenM
			}
		}()
		ak1 := func() any {
			if (alTruthy(one) &&
				alEqual(dty, "i64") &&
				alEqual(op, "l.add") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				alTruthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1, args)))) &&
				(xaAirVOpArg1(nth(1, args)) >= 1) &&
				(xaAirVOpArg1(nth(1, args)) <= 64)) {
				return alPut(akM, d0, alCons(xaAirVOpArg1(nth(0, args)), xaAirVOpArg1(nth(1, args))))
			} else {
				return akM
			}
		}()
		kacc := func() any {
			if alTruthy(chg) {
				return alCons(ins, acc)
			} else if alTruthy(schg) {
				return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		if (alTruthy(one) &&
			alEqual(dty, "i64") &&
			(attrs == nil) &&
			(facts == nil) &&
			alEqual(op, "l.shl") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			alEqual(alStr(xaAirVOpType(nth(0, args), valtbl)), "i64") &&
			alTruthy(func() any {
				k := xaAirVOpArg1(nth(1, args))
				return (numberp(k) && (!f64p(k)) && (k >= 1) && (k <= 62))
			}())) {
			return xaAirOptSfInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				usesM,
				sar3M,
				alPut(shl0, d0, alCons(nth(0, args), xaAirVOpArg1(nth(1, args)))),
				fit1,
				fit01,
				ltM,
				ge0M,
				cmM,
				len1,
				ak1,
				subst,
				tid,
				kacc,
				schg,
			)
		} else if (alTruthy(one) &&
			alEqual(dty, "i64") &&
			(attrs == nil) &&
			(facts == nil) &&
			(alLen(shl0) > 0) &&
			alTruthy(xaAirOptSfOpP(op)) &&
			pairp(args) &&
			pairp(alTail(args))) {
			m := xaAirOptSfMatchBit(d0, op, nth(0, args), nth(1, args), usesM, shl0, sar3M, insts, i, n)
			if (m == nil) {
				return xaAirOptSfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					usesM,
					sar3M,
					shl0,
					fit1,
					fit01,
					ltM,
					ge0M,
					cmM,
					len1,
					ak1,
					subst,
					tid,
					kacc,
					schg,
				)
			} else {
				fr := xaAirOptFreshVar("_sf_", tid, valtbl)
				tv := alHead(fr)
				mk := alHead(m)
				xOp := func() any { if alEq(mk, alSym("imm-l")) { return []any{alSym("imm-i"), nth(1, m)} }; return nth(1, m) }()
				yOp := func() any { if alEq(mk, alSym("imm-r")) { return []any{alSym("imm-i"), nth(2, m)} }; return nth(2, m) }()
				k := nth(3, m)
				fp2 := xaAirOptSfTrackFit61(tv, op, []any{xOp, yOp}, valtbl, fit1, fit01, ltM, ge0M)
				needF61 := ((k == 3) && (alEqual(op, "l.add") || alEqual(op, "l.sub")))
				if (alTruthy(needF61) && (!(alHas(alHead(fp2), tv)))) {
					return xaAirOptSfInsts(
						insts,
						alWrap((i + 1)),
						n,
						valtbl,
						usesM,
						sar3M,
						shl0,
						fit1,
						fit01,
						ltM,
						ge0M,
						cmM,
						len1,
						ak1,
						subst,
						tid,
						kacc,
						schg,
					)
				} else {
					src := xaAirInstSrc(ins)
					i1 := xaAirMkInst([]any{[]any{tv, "i64"}}, op, []any{xOp, yOp}, nil, src, nil)
					i2 := xaAirMkInst(
						dsts,
						"l.shl",
						[]any{[]any{alSym("var"), tv}, []any{alSym("imm-i"), k}},
						nil,
						src,
						nil,
					)
					ak2 := func() any {
						if (alEqual(op, "l.add") &&
							alEq(xaAirVOpTag(xOp), alSym("var")) &&
							alEq(xaAirVOpTag(yOp), alSym("imm-i")) &&
							(xaAirVOpArg1(yOp) >= 1) &&
							(xaAirVOpArg1(yOp) <= 64)) {
							return alPut(ak1, tv, alCons(xaAirVOpArg1(xOp), xaAirVOpArg1(yOp)))
						} else {
							return ak1
						}
					}()
					acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
					return xaAirOptSfInsts(
						insts,
						alWrap((i + 1)),
						n,
						valtbl,
						usesM,
						sar3M,
						alPut(shl0, d0, alCons([]any{alSym("var"), tv}, k)),
						alHead(fp2),
						alTail(fp2),
						ltM,
						ge0M,
						cmM,
						len1,
						ak2,
						subst,
						alTail(fr),
						alCons(i2, alCons(i1, acc0)),
						true,
					)
				}
			}
		} else if (alTruthy(one) &&
			alEqual(dty, "i64") &&
			(attrs == nil) &&
			(facts == nil) &&
			(alLen(shl0) > 0) &&
			alEqual(op, "l.sar") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
			s0 := alGet(shl0, xaAirVOpArg1(nth(0, args)))
			if ((!(s0 == nil)) && (alTail(s0) == 3) && alTruthy(xaAirOptLOpFit61P(alHead(s0), fit1, valtbl))) {
				return xaAirOptSfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					usesM,
					sar3M,
					shl0,
					fit1,
					fit01,
					ltM,
					ge0M,
					cmM,
					len1,
					ak1,
					alPut(subst, d0, alHead(s0)),
					tid,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
				)
			} else {
				return xaAirOptSfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					usesM,
					sar3M,
					shl0,
					fit1,
					fit01,
					ltM,
					ge0M,
					cmM,
					len1,
					ak1,
					subst,
					tid,
					kacc,
					schg,
				)
			}
		} else if (alTruthy(one) &&
			alEqual(dty, "b1") &&
			alTruthy(xaAirOptLSrCmpAttrsOkP(attrs)) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			(alEqual(op, "l.eq") ||
				alEqual(op, "l.ne") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.le") ||
				alEqual(op, "l.gt") ||
				alEqual(op, "l.ge") ||
				alEqual(op, "l.ult"))) {
			a0 := nth(0, args)
			a1 := nth(1, args)
			s0 := func() any { if ((!(alEqual(op, "l.ult"))) && alEq(xaAirVOpTag(a0), alSym("var"))) { return alGet(shl0, xaAirVOpArg1(a0)) }; return nil }()
			s1 := func() any { if ((!(alEqual(op, "l.ult"))) && alEq(xaAirVOpTag(a1), alSym("var"))) { return alGet(shl0, xaAirVOpArg1(a1)) }; return nil }()
			ok0 := alAnd(
				(!(s0 == nil)),
				func() any {
					return alAnd((alTail(s0) == 3), func() any { return xaAirOptLOpFit61P(alHead(s0), fit1, valtbl) })
				},
			)
			ok1 := alAnd(
				(!(s1 == nil)),
				func() any {
					return alAnd((alTail(s1) == 3), func() any { return xaAirOptLOpFit61P(alHead(s1), fit1, valtbl) })
				},
			)
			nargs := func() any {
				if (alTruthy(ok0) && alTruthy(ok1)) {
					return []any{alHead(s0), alHead(s1)}
				} else if (alTruthy(ok0) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a1))) &&
					(alMod(xaAirVOpArg1(a1), 8) == 0)) {
					return []any{alHead(s0), []any{alSym("imm-i"), xaAirDpSarExact(xaAirVOpArg1(a1), 3)}}
				} else if (alTruthy(ok1) &&
					alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					alTruthy(xaAirOptKbWordP(xaAirVOpArg1(a0))) &&
					(alMod(xaAirVOpArg1(a0), 8) == 0)) {
					return []any{[]any{alSym("imm-i"), xaAirDpSarExact(xaAirVOpArg1(a0), 3)}, alHead(s1)}
				} else {
					return nil
				}
			}()
			cm1 := alPut(cmM, d0, []any{
				op,
				func() any { if (nargs == nil) { return a0 }; return nth(0, nargs) }(),
				func() any { if (nargs == nil) { return a1 }; return nth(1, nargs) }(),
			})
			if (!(nargs == nil)) {
				nins := xaAirMkInst(dsts, op, nargs, facts, xaAirInstSrc(ins), nil)
				return xaAirOptSfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					usesM,
					sar3M,
					shl0,
					fit1,
					fit01,
					ltM,
					ge0M,
					cm1,
					len1,
					ak1,
					subst,
					tid,
					alCons(nins, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
					true,
				)
			} else {
				return xaAirOptSfInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					usesM,
					sar3M,
					shl0,
					fit1,
					fit01,
					ltM,
					ge0M,
					cm1,
					len1,
					ak1,
					subst,
					tid,
					kacc,
					schg,
				)
			}
		} else {
			return xaAirOptSfInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				usesM,
				sar3M,
				shl0,
				fit1,
				fit01,
				ltM,
				ge0M,
				cmM,
				len1,
				ak1,
				subst,
				tid,
				kacc,
				schg,
			)
		}
	}
}

// Derive `(lt-m . ge0-m)` refinements along single-pred edge `from -> tgt` of `br c T F`.
// local
func xaAirOptSfEdgeLt(ci any, pol any, ltM any, ge0M any, f61 any, lenM any, akM any) any {
	if (!pairp(ci)) {
		return alCons(ltM, ge0M)
	} else {
		op0 := nth(0, ci)
		op := func() any { if alTruthy(pol) { return op0 }; return xaAirOptLDpNegCmp(op0) }()
		a := nth(1, ci)
		b := nth(2, ci)
		av := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
		bv := func() any { if alEq(xaAirVOpTag(b), alSym("var")) { return xaAirVOpArg1(b) }; return nil }()
		if (alEqual(op, "l.lt") && (!(av == nil)) && (!(bv == nil)) && alHas(f61, av) && alHas(f61, bv)) {
			lt1 := func() any { if (alHas(ltM, av) && (alGet(ltM, av) >= 1)) { return ltM }; return alPut(ltM, av, 1) }()
			g1 := func() any { if alHas(ge0M, av) { return alPut(ge0M, bv, true) }; return ge0M }()
			return alCons(lt1, g1)
		} else if (alEqual(op, "l.gt") && (!(av == nil)) && (!(bv == nil)) && alHas(f61, av) && alHas(f61, bv)) {
			lt1 := func() any { if (alHas(ltM, bv) && (alGet(ltM, bv) >= 1)) { return ltM }; return alPut(ltM, bv, 1) }()
			g1 := func() any { if alHas(ge0M, bv) { return alPut(ge0M, av, true) }; return ge0M }()
			return alCons(lt1, g1)
		} else if (alEqual(op, "l.ult") && (!(av == nil)) && (!(bv == nil)) && alHas(lenM, bv)) {
			lt1 := func() any { if (alHas(ltM, av) && (alGet(ltM, av) >= 1)) { return ltM }; return alPut(ltM, av, 1) }()
			g1 := alPut(ge0M, av, true)
			ak := alGet(akM, av)
			if (pairp(ak) && alHas(f61, alHead(ak))) {
				mx := alWrap((alTail(ak) + 1))
				return alCons(func() any { if (alHas(lt1, alHead(ak)) && (alGet(lt1, alHead(ak)) >= mx)) { return lt1 }; return alPut(lt1, alHead(ak), mx) }(), g1)
			} else {
				return alCons(lt1, g1)
			}
		} else {
			return alCons(ltM, ge0M)
		}
	}
}

// Dominator-tree RPO walk applying cross-block shift factoring and collecting edits + deferred substitutions.
// local
func xaAirOptSfRpo(rpo any, blocks []any, blkidx any, idom any, predCnt any, valtbl any, usesM any, sar3M any, f60Seed any, nomv any, instTgts any, incM any, stEm any, edgeM any, subst any, tid int64, edits any) any {
	if (rpo == nil) {
		return []any{edits, subst}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		nb := alLen(blocks)
		bn := alStr(xaAirBlkName(blk))
		hnd := alOr(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), func() any { return alHas(instTgts, bn) })
		d := func() any { if ((b > 0) && (!alTruthy(hnd))) { return alGet(idom, b) }; return nil }()
		inh := func() any {
			if alTruthy(hnd) {
				return nil
			} else if alHas(edgeM, b) {
				return alGet(edgeM, b)
			} else if (!(d == nil)) {
				return alGet(stEm, d)
			} else {
				return nil
			}
		}()
		shlOk := alOr(nomv, func() any { return alEqual(alGet(predCnt, b), 1) })
		shl0 := func() any { if (alTruthy(shlOk) && pairp(inh)) { return nth(0, inh) }; return map[any]any{} }()
		f61a := func() any { if pairp(inh) { return nth(1, inh) }; return f60Seed }()
		f60a := func() any { if pairp(inh) { return nth(2, inh) }; return f60Seed }()
		lt0 := func() any { if pairp(inh) { return nth(3, inh) }; return map[any]any{} }()
		ge0 := func() any { if pairp(inh) { return nth(4, inh) }; return map[any]any{} }()
		len0 := func() any { if pairp(inh) { return nth(5, inh) }; return map[any]any{} }()
		ak0 := func() any { if pairp(inh) { return nth(6, inh) }; return map[any]any{} }()
		bf := func() any { if ((b > 0) && (!alTruthy(hnd)) && pairp(xaAirBlkParams(blk))) { return xaAirOptSfSeedBps(bn, xaAirBlkParams(blk), 0, blocks, nb, valtbl, instTgts, incM, f61a, f60a) }; return alCons(f61a, f60a) }()
		r := xaAirOptSfInsts(
			iv,
			0,
			alLen(iv),
			valtbl,
			usesM,
			sar3M,
			shl0,
			alHead(bf),
			alTail(bf),
			lt0,
			ge0,
			map[any]any{},
			len0,
			ak0,
			subst,
			tid,
			nil,
			nil,
		)
		nsubst := nth(1, r)
		tm0 := xaAirBlkTerm(blk)
		ntm := func() any { if (alLen(nsubst) == 0) { return tm0 }; return xaAirOptSubstTerm(tm0, nsubst) }()
		bchg := alOr(nth(3, r), func() any { return (!(alEq(ntm, tm0))) })
		ned := func() any { if alTruthy(bchg) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, r), ntm, xaAirBlkAttrs(blk))) }; return edits }()
		ex := []any{nth(4, r), nth(5, r), nth(6, r), nth(7, r), nth(8, r), nth(10, r), nth(11, r)}
		em1 := func() any {
			if ((!(ntm == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(ntm)), "br") &&
				pairp(xaAirTermArgs(ntm)) &&
				pairp(alTail(xaAirTermArgs(ntm))) &&
				pairp(alTail(alTail(xaAirTermArgs(ntm)))) &&
				alEq(xaAirVOpTag(nth(0, xaAirTermArgs(ntm))), alSym("var"))) {
				tas := xaAirTermArgs(ntm)
				ci := alGet(nth(9, r), xaAirVOpArg1(nth(0, tas)))
				tbn := func() any { if alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) { return alStr(xaAirVOpArg1(nth(1, tas))) }; return nil }()
				fbn := func() any { if alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) { return alStr(xaAirVOpArg1(nth(2, tas))) }; return nil }()
				tbi := func() any { if (tbn == nil) { return nil }; return alGet(blkidx, tbn) }()
				fbi := func() any { if (fbn == nil) { return nil }; return alGet(blkidx, fbn) }()
				pt := xaAirOptSfEdgeLt(ci, true, nth(7, r), nth(8, r), nth(5, r), nth(10, r), nth(11, r))
				pf := xaAirOptSfEdgeLt(ci, nil, nth(7, r), nth(8, r), nth(5, r), nth(10, r), nth(11, r))
				tNegOk := alAnd(
					(!(tbi == nil)),
					func() any {
						return alAnd(
							(!(fbi == nil)),
							func() any {
								return alAnd(
									alEqual(alGet(predCnt, tbi), 2),
									func() any {
										return alAnd(
											alEqual(alGet(predCnt, fbi), 1),
											func() any {
												return alAnd(
													pairp(ci),
													func() any {
														return alAnd(
															alEqual(nth(0, ci), "l.ult"),
															func() any {
																return alAnd(
																	alEq(xaAirVOpTag(nth(1, ci)), alSym("var")),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(nth(2, ci)), alSym("var")),
																			func() any {
																				return xaAirNiNegStepP(
																					alVecRef(blocks, fbi),
																					xaAirVOpArg1(nth(1, ci)),
																					xaAirVOpArg1(nth(2, ci)),
																					tbn,
																					valtbl,
																					blocks,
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
				e1 := func() any {
					if ((!(tbi == nil)) && alEqual(alGet(predCnt, tbi), 1)) {
						return alPut(edgeM, tbi, []any{nth(4, r), nth(5, r), nth(6, r), alHead(pt), alTail(pt), nth(10, r), nth(11, r)})
					} else if alTruthy(tNegOk) {
						return alPut(edgeM, tbi, []any{nth(4, r), nth(5, r), nth(6, r), alHead(pt), nth(8, r), nth(10, r), nth(11, r)})
					} else {
						return edgeM
					}
				}()
				if ((!(fbi == nil)) && alEqual(alGet(predCnt, fbi), 1)) {
					return alPut(e1, fbi, []any{nth(4, r), nth(5, r), nth(6, r), alHead(pf), alTail(pf), nth(10, r), nth(11, r)})
				} else {
					return e1
				}
			} else {
				return edgeM
			}
		}()
		return xaAirOptSfRpo(
			alTail(rpo),
			blocks,
			blkidx,
			idom,
			predCnt,
			valtbl,
			usesM,
			sar3M,
			f60Seed,
			nomv,
			instTgts,
			incM,
			alPut(stEm, b, ex),
			em1,
			nsubst,
			nth(2, r),
			ned,
		)
	}
}

// Core cross-block shift-factoring pass with explicit `f60-seed` map (proven `[-2^58, 2^58 - 1]` unboxed params).
func xaAirOptLShlFactorCoreEx(fn any, f60Seed any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((nb == 0) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(!(alTruthy(xaAirOptSfHasCandP(blocks, 0, nb))))) {
		return fn
	} else {
		valtbl := xaAirFnValtbl(fn)
		blkidx := xaAirFnBlkidx(fn)
		nomv := xaAirVHasAttrP(xaAirFnAttrs(fn), "sv-nomv")
		pri := func() any { if (nb <= 1) { return []any{map[any]any{}, []any{0}, alPut(map[any]any{}, 0, 0)} }; return xaAirOptBlksPri(blocks, blkidx) }()
		rpo := nth(1, pri)
		idom := nth(2, pri)
		predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
		usesM := xaAirOptCountUsesBlks(blocks, 0, nb, map[any]any{})
		sar3M := xaAirOptSfSar3Uses(reverse(rpo), blocks, map[any]any{})
		it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		incM := xaAirSroaIncSrc(blocks, 0, nb, map[any]any{})
		r := xaAirOptSfRpo(
			rpo,
			blocks,
			blkidx,
			idom,
			predCnt,
			valtbl,
			usesM,
			sar3M,
			f60Seed,
			nomv,
			it,
			incM,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			0,
			map[any]any{},
		)
		ed := nth(0, r)
		sub := nth(1, r)
		if (alLen(ed) == 0) {
			return fn
		} else {
			b0 := xaAirOptHMergeBlks(blocks, 0, nb, ed, nil)
			b1 := func() any { if (alLen(sub) == 0) { return b0 }; return xaAirOptApplySubstBlks(b0, 0, nb, sub, nil) }()
			return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, b1, blkidx))
		}
	}
}

func xaAirOptLShlFactorCore(fn any) any {
	return xaAirOptLShlFactorCoreEx(fn, map[any]any{})
}

// Pre-PTW `-O2` post-cleanup (defers shift factoring/`uiv2`/`cold-sink` until post-PTW so IPA, PTW, and twin LSR see unfactored AIR).
func xaAirOptLO2PostPre(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(xaAirOptLNormIdxFn(fn))))
	}
}

// Weighted loop-body cost (`3 * tag/shift ops + total insts` in non-cold blocks with `depth > 0`) for `uiv2` rollback guard.
// local
func xaAirOptSfLoopCost(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if (nb < 3) {
		return 0
	} else {
		blkidx := xaAirFnBlkidx(fn)
		pri := xaAirOptBlksPri(blocks, blkidx)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		beM := xaAirCsBackEdges(rpo, blocks, blkidx, idom, map[any]any{})
		dm := xaAirCsLoopDepths(mapKeys(beM), beM, nth(0, pri), map[any]any{})
		return xaAirOptSfLcostBlks(rpo, blocks, dm, 0)
	}
}

// Accumulates depth-weighted non-cold loop-body cost across reachable blocks for the `uiv2` rollback guard.
// local
func xaAirOptSfLcostBlks(rpo any, blocks []any, dm any, acc int64) any {
	if (rpo == nil) {
		return acc
	} else {
		b := alHead(rpo)
		d := func() any {
			v := alGet(dm, b)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		blk := alVecRef(blocks, b)
		cold := alOr(
			xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"),
			func() any {
				return xaAirVHasAttrP(xaAirBlkAttrs(blk), "pwf-cold")
			},
		)
		mul := func() any {
			if (d <= 0) {
				return 0
			} else if (d == 1) {
				return 1
			} else if (d == 2) {
				return 10
			} else {
				return 50
			}
		}()
		return xaAirOptSfLcostBlks(
			alTail(rpo),
			blocks,
			dm,
			func() any { if ((mul == 0) || alTruthy(cold)) { return acc }; return alWrap((acc + alWrap((mul * xaAirOptSfLcostIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), 0))))) }(),
		)
	}
}

// Scores instructions in one hot loop block: real shifts (`l.shl`/`l.sar`) weight 64, casts (`l.fix.word`/`l.val.bits`) weight 1, others 2.
// local
func xaAirOptSfLcostIs(iv []any, i int64, n int64, acc int64) any {
	if (i >= n) {
		return acc
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(iv, i)))
		w := func() any {
			if (alEqual(op, "l.shl") || alEqual(op, "l.sar")) {
				return 64
			} else if (alEqual(op, "l.fix.word") || alEqual(op, "l.val.bits")) {
				return 1
			} else {
				return 2
			}
		}()
		return xaAirOptSfLcostIs(iv, alWrap((i + 1)), n, alWrap((acc + w)))
	}
}

// Run round-1 `shl-factor-core-ex`, `cold-sink`, then round-2 `shl-factor-core-ex` (cancels any `shl/sar` pairs brought together by sinking).
// local
func xaAirOptSfClean(fn any, f60Seed any) any {
	f1 := xaAirOptLShlFactorCoreEx(xaAirOptDceFn(fn), f60Seed)
	f2 := xaAirOptLColdSinkFn(f1)
	if (alEq(f1, fn) && alEq(f2, f1)) {
		return f2
	} else {
		return xaAirOptLShlFactorCoreEx(f2, f60Seed)
	}
}

// O(nb) pre-check: true when any block has a `"val"` param at slot `p` (avoids wasted `uiv2-rounds` on empty slots).
// local
func xaAirOptSfHasValSlotP(blocks []any, b int64, nb int64, p int64) bool {
	if (b >= nb) {
		return nil
	} else {
		ps := xaAirBlkParams(alVecRef(blocks, b))
		if ((p < xaListLen(ps)) && alEqual(alStr(xaAirVParamType(nth(p, ps))), "val")) {
			return true
		} else {
			return xaAirOptSfHasValSlotP(blocks, alWrap((b + 1)), nb, p)
		}
	}
}

// Try unboxing single param slots `p..np-1` greedily, keeping each slot iff it strictly reduces loop-body cost.
// local
func xaAirOptSfUivGreedy(fn any, f60M any, p int64, np int64, bestC int64) any {
	if (p >= np) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		if (!(alTruthy(xaAirOptSfHasValSlotP(blks, 0, alLen(blks), p)))) {
			return xaAirOptSfUivGreedy(fn, f60M, alWrap((p + 1)), np, bestC)
		} else {
			ur := xaAirOptUiv2OneFnEx(fn, p, f60M)
			fu := alHead(ur)
			f601 := alTail(ur)
			if alEq(fu, fn) {
				return xaAirOptSfUivGreedy(fn, f60M, alWrap((p + 1)), np, bestC)
			} else {
				fc := xaAirOptSfClean(fu, f601)
				nc := xaAirOptSfLoopCost(fc)
				if (nc < bestC) {
					return xaAirOptSfUivGreedy(fc, f601, alWrap((p + 1)), np, nc)
				} else {
					return xaAirOptSfUivGreedy(fn, f60M, alWrap((p + 1)), np, bestC)
				}
			}
		}
	}
}

// `-O2` post-PTW AIR-L cost-guarded `val (fix)` loop-header unboxing + 2-round cross-block shift factoring + pure cold/exit code sinking.
func xaAirOptLShlFactorFn(fn0 any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn0))) {
		return fn0
	} else {
		fBase0 := xaAirOptLShlFactorCore(fn0)
		fBase1 := xaAirOptLColdSinkFn(fBase0)
		fBase := func() any { if (alEq(fBase0, fn0) && alEq(fBase1, fBase0)) { return fBase1 }; return xaAirOptLShlFactorCore(fBase1) }()
		ur := xaAirOptUiv2FnEx(fBase)
		fu := alHead(ur)
		f60All := alTail(ur)
		if alEq(fu, fBase) {
			return fBase
		} else {
			cBase := xaAirOptSfLoopCost(fBase)
			fc := xaAirOptSfClean(fu, f60All)
			cAll := xaAirOptSfLoopCost(fc)
			if (cAll < cBase) {
				return fc
			} else {
				return xaAirOptSfUivGreedy(fBase, map[any]any{}, 0, 6, cBase)
			}
		}
	}
}

// Selects up to 4 invariant LUT groups with >= 2 checks each (requiring >= 3 total checks across groups).
func xaAirOptLLutPickGroups(ks any, grp any, acc any, ng int64, tot int64) any {
	if ((ks == nil) || (ng >= 4)) {
		if (tot >= 3) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		e := alGet(grp, alHead(ks))
		n := xaListLen(nth(3, e))
		if (n >= 2) {
			return xaAirOptLLutPickGroups(alTail(ks), grp, alCons(e, acc), alWrap((ng + 1)), alWrap((tot + n)))
		} else {
			return xaAirOptLLutPickGroups(alTail(ks), grp, acc, ng, tot)
		}
	}
}

// Concatenates all bounds-check block IDs from selected LUT groups `gs`.
func xaAirOptLLutAllBids(gs any, acc any) any {
	if (gs == nil) {
		return acc
	} else {
		return xaAirOptLLutAllBids(alTail(gs), xaAppendFast(nth(3, alHead(gs)), acc))
	}
}

// Emits combined preheader LUT guard `AND_i (umax_i <u len(v_i))`, returning `(ok-op . ms)`.
func xaAirOptLLutEmitConds(gs any, am any, ms any, accOk any, fx_2 any) any {
	if (gs == nil) {
		return alCons(accOk, ms)
	} else {
		g := alHead(gs)
		v := nth(0, g)
		form := nth(1, g)
		umax := nth(2, g)
		vop := func() any { if alHas(am, v) { return alGet(am, v) }; return []any{alSym("var"), v} }()
		l0 := xaAirOptLoopEmit(
			ms,
			"lut_l",
			"i64",
			"l.load",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				vop,
				[]any{alSym("imm-i"), func() any { if alEq(form, alSym("str6")) { return 6 }; return 3 }()},
			},
			fx_2,
		)
		l1 := func() any {
			if alEq(form, alSym("pvec3s")) {
				return xaAirOptLoopEmit(
					alTail(l0),
					"lut_s",
					"i64",
					"l.shl",
					[]any{alHead(l0), []any{alSym("imm-i"), 3}},
					fx_2,
				)
			} else {
				return l0
			}
		}()
		ok := xaAirOptLoopEmit(
			alTail(l1),
			"lut_ok",
			"b1",
			"l.ult",
			[]any{[]any{alSym("imm-i"), umax}, alHead(l1)},
			fx_2,
		)
		if (accOk == nil) {
			return xaAirOptLLutEmitConds(alTail(gs), am, alTail(ok), alHead(ok), fx_2)
		} else {
			z0 := xaAirOptLoopEmit(
				alTail(ok),
				"lut_z",
				"i64",
				"l.zext",
				[]any{[]any{alSym("imm-type"), "i64"}, accOk},
				fx_2,
			)
			z1 := xaAirOptLoopEmit(
				alTail(z0),
				"lut_z",
				"i64",
				"l.zext",
				[]any{[]any{alSym("imm-type"), "i64"}, alHead(ok)},
				fx_2,
			)
			ad := xaAirOptLoopEmit(alTail(z1), "lut_a", "i64", "l.and", []any{alHead(z0), alHead(z1)}, fx_2)
			cb := xaAirOptLoopEmit(
				alTail(ad),
				"lut_c",
				"b1",
				"l.ne",
				[]any{alHead(ad), []any{alSym("imm-i"), 0}},
				fx_2,
			)
			return xaAirOptLLutEmitConds(alTail(gs), am, alTail(cb), alHead(cb), fx_2)
		}
	}
}

// Clears `lb1` across GC/arena barriers in `xa-air-opt-gvn-insts`, otherwise returns `lb1` unchanged.
func xaAirOptGvnLb1Next(op any, attrs any, lb1 any) any {
	if ((alLen(lb1) == 0) ||
		((!(alEqual(op, "h.arena.exit"))) && (!(alTruthy(xaAirOptGvnBarrierP(op, attrs)))))) {
		return lb1
	} else {
		return map[any]any{}
	}
}

// Branch descriptor for GVN edge propagation: delegates to `xa-air-opt-gvn-branch` with block-local `lb1` fallback.
func xaAirOptGvnBranchEx(term any, av any, tests any, lb1 any) any {
	b0 := xaAirOptGvnBranch(term, av, tests)
	if (!(b0 == nil)) {
		return b0
	} else {
		return xaAirOptGvnBranchLb1(term, av, tests, lb1)
	}
}

// Describes a branch on a block-local non-CSE'd AIR-L comparison whose key is still live in `av`.
func xaAirOptGvnBranchLb1(term any, av any, tests any, lb1 any) any {
	if ((!(term == nil)) &&
		alEqual(alStr(xaAirTermOp(term)), "br") &&
		(alLen(lb1) > 0) &&
		(alLen(alVecRef(av, 0)) > 0)) {
		args := xaAirTermArgs(term)
		c := alHead(args)
		name := func() any { if alEq(xaAirVOpTag(c), alSym("var")) { return xaAirVOpArg1(c) }; return nil }()
		key := func() any { if ((!(name == nil)) && alHas(lb1, name)) { return alGet(tests, name) }; return nil }()
		tn := xaAirVOpArg1(nth(1, args))
		fn := xaAirVOpArg1(nth(2, args))
		if (stringp(key) && (!(alEqual(tn, fn))) && pairp(alGet(alVecRef(av, 0), key))) {
			return []any{key, tn, fn}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when every variable link from `op` through single-pred params / `h.check` / `h.refine` to its defining box
// has `use-cnt == 1` and is not `rt_b_f64` (which returns an existing boxed `f64` input unchanged), ensuring no
// sibling return slot, closure, or data structure observes the box's `eq` identity.
// local
func xaAirIpaChainUniqP(op any, vt any, blocks any, inc1 any, uc any, fuel int64) bool {
	if ((uc == nil) || (fuel <= 0) || (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return nil
	} else {
		nm := xaAirVOpArg1(op)
		ve := alGet(vt, nm)
		dop := func() any { if (pairp(ve) && (!(nth(5, ve) == nil))) { return alStr(nth(5, ve)) }; return "" }()
		if (!(xaAirIpaGetCnt(uc, nm) == 1)) {
			return nil
		} else if alEqual(dop, "param") {
			blk := alVecRef(blocks, nth(3, ve))
			args := alGet(inc1, xaAirBlkName(blk))
			j := func() any { if (args == nil) { return -1 }; return xaAirOptSfParamPos(xaAirBlkParams(blk), nm, 0) }()
			if ((j < 0) || (j >= xaListLen(args))) {
				return nil
			} else {
				return xaAirIpaChainUniqP(nth(j, args), vt, blocks, inc1, uc, alWrap((fuel - 1)))
			}
		} else if (alEqual(dop, "h.check") || alEqual(dop, "h.refine")) {
			ins := xaAirIpaDefInst(nm, vt, blocks)
			args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
			src := func() any { if alEqual(dop, "h.check") { return nth(1, args) }; return alHead(args) }()
			if (src == nil) {
				return nil
			} else {
				return xaAirIpaChainUniqP(src, vt, blocks, inc1, uc, alWrap((fuel - 1)))
			}
		} else if alEqual(dop, "call.rt") {
			ins := xaAirIpaDefInst(nm, vt, blocks)
			args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
			return (!(pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				(alEqual(alStr(xaAirVOpArg1(alHead(args))), "rt_b_f64") ||
					alEqual(alStr(xaAirVOpArg1(alHead(args))), "rt_b_f64_i64"))))
		} else {
			return true
		}
	}
}

// Classifies a freshly allocated `f64` box operand as `'fresh` only when its entire use chain is single-use, else `'f64`.
func xaAirIpaFreshCls(op any, ctx any) any {
	uc := nth(4, ctx)
	if ((uc == nil) || alTruthy(xaAirIpaChainUniqP(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), uc, 16))) {
		return alSym("fresh")
	} else {
		return alSym("f64")
	}
}

// True when no subsequent `h.refine` in `insts[i..n)` would remain pinned after folding an earlier `h.refine` to `h.const`.
func xaAirOptHRefinePrefixOkP(insts any, i any, n any, cvalM any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		if (!(alEqual(opstr, "h.refine"))) {
			return true
		} else {
			dsts := xaAirInstDsts(ins)
			d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
			args := xaAirInstArgs(ins)
			cv := func() any { if (stringp(d0) && pairp(args)) { return xaAirOptHResolveCval(alHead(args), cvalM) }; return nil }()
			if (pairp(cv) && alEq(alHead(cv), alSym("fix")) && (xaAirInstAttrs(ins) == nil)) {
				return xaAirOptHRefinePrefixOkP(insts, alWrap((i + 1)), n, alPut(cvalM, d0, cv))
			} else {
				return nil
			}
		}
	}
}

