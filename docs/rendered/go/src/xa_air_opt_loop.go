// [Alien pure view (go) | 270 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// True when the function carries the `loop-opt` attribute that enables this pass.
func xaAirOptLoopEnabledP(fn any) any {
	return xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")
}

// True when an operand is a block reference.
func xaAirOptLoopRefP(a any) any {
	return (pairp(a) && alEq(alHead(a), alSym("blk-ref")))
}

// Integer value of an `imm-i` operand that is a 61-bit fixnum, or nil (a wider BigInt immediate, such as a 64-bit
// magic multiplier of a divisibility test, is not a usable step or factor).
func xaAirOptLoopImm(a any) any {
	v := func() any { if (pairp(a) && alEq(alHead(a), alSym("imm-i")) && pairp(alTail(a))) { return nth(1, a) }; return nil }()
	if (numberp(v) && (!f64p(v)) && (v >= -1152921504606846976) && (v <= 1152921504606846975)) {
		return v
	} else {
		return nil
	}
}

// Instruction defining SSA value `vn` (validated against the blocks), or nil for parameters and unknown names.
func xaAirOptLoopDef(vn any, fx any) any {
	site := xaAirOptLicmSite(vn, alVecRef(fx, 2), alVecRef(fx, 0))
	if (site == nil) {
		return nil
	} else {
		return nth(1, site)
	}
}

// Defining block id of SSA value `vn`, or nil.
func xaAirOptLoopDblk(vn any, fx any) any {
	site := xaAirOptLicmSite(vn, alVecRef(fx, 2), alVecRef(fx, 0))
	if (site == nil) {
		return nil
	} else {
		return nth(0, site)
	}
}

// Opcode string of the instruction defining operand `a`, or nil.
func xaAirOptLoopDefOp(a any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(a)) { return xaAirOptLoopDef(nth(1, a), fx) }; return nil }()
	if (ins == nil) {
		return nil
	} else {
		return xaAirOptLicmOpstr(xaAirInstOp(ins))
	}
}

// Operand list of the instruction defining operand `a`, or nil.
func xaAirOptLoopDefArgs(a any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(a)) { return xaAirOptLoopDef(nth(1, a), fx) }; return nil }()
	if (ins == nil) {
		return nil
	} else {
		return xaAirInstArgs(ins)
	}
}

// True when a fact list carries `(kind k)` for the kind string `k`.
func xaAirOptLoopKindP(facts any, k any) any {
	if (facts == nil) {
		return nil
	} else if (pairp(alHead(facts)) &&
		alEqual(alStr(alHead(alHead(facts))), "kind") &&
		pairp(alTail(alHead(facts))) &&
		alEqual(alStr(nth(1, alHead(facts))), k)) {
		return true
	} else {
		return xaAirOptLoopKindP(alTail(facts), k)
	}
}

// Index of the parameter named `vn` in a parameter list, or -1.
func xaAirOptLoopParamIdx(params any, vn any, k int64) any {
	if (params == nil) {
		return -1
	} else if alEqual(nth(0, alHead(params)), vn) {
		return k
	} else {
		return xaAirOptLoopParamIdx(alTail(params), vn, alWrap((k + 1)))
	}
}

// Fresh block name `base` + `sfx` + n not present in the block index or the `taken` map.
func xaAirOptLoopFreshBlk(base any, sfx any, n int64, blkidx any, taken any) any {
	cand := alCat(base, alCat(sfx, alStr(n)))
	if (alHas(blkidx, cand) || alHas(taken, cand)) {
		return xaAirOptLoopFreshBlk(base, sfx, alWrap((n + 1)), blkidx, taken)
	} else {
		return cand
	}
}

// Variable operands naming each parameter of a parameter list, in order.
func xaAirOptLoopParamVars(params any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopParamVars(alTail(params), alCons([]any{alSym("var"), nth(0, alHead(params))}, acc))
	}
}

// Number of code-emitting instructions (free re-tags and constants excluded) of the blocks `bids`.
func xaAirOptLoopNinsts(bids any, blocks any, acc int64) any {
	if (bids == nil) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, alHead(bids)))
		return xaAirOptLoopNinsts(alTail(bids), blocks, xaAirOptLoopNcost(insts, 0, alLen(insts), acc))
	}
}

// Adds the code-emitting instructions of insts[i..n) to a count.
func xaAirOptLoopNcost(insts any, i int64, n int64, acc int64) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptLoopNcost(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(xaAirOptLicmFreeOpP(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i))))) { return acc }; return alWrap((acc + 1)) }(),
		)
	}
}

// Facts of a fact list without `len-of` entries (which would name values of another scope).
func xaAirOptLoopLocalFacts(facts any, acc any) any {
	if (facts == nil) {
		return reverse(acc)
	} else if (pairp(alHead(facts)) && alEqual(alStr(alHead(alHead(facts))), "len-of")) {
		return xaAirOptLoopLocalFacts(alTail(facts), acc)
	} else {
		return xaAirOptLoopLocalFacts(alTail(facts), alCons(alHead(facts), acc))
	}
}

// Block references of a terminator operand list (`blk-ref` operands and `sw-arm` targets), in order.
func xaAirOptLoopRefs(args any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		r := func() any {
			if alTruthy(xaAirOptLoopRefP(a)) {
				return a
			} else if (pairp(a) && alEq(alHead(a), alSym("sw-arm"))) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		return xaAirOptLoopRefs(
			alTail(args),
			func() any { if alTruthy(xaAirOptLoopRefP(r)) { return alCons(r, acc) }; return acc }(),
		)
	}
}

// Block references of a block's terminator.
func xaAirOptLoopBlkRefs(blk any) any {
	term := xaAirBlkTerm(blk)
	if (term == nil) {
		return nil
	} else {
		return xaAirOptLoopRefs(xaAirTermArgs(term), nil)
	}
}

// Block references among `refs` that target block `name`.
func xaAirOptLoopRefsTo(refs any, name any, acc any) any {
	if (refs == nil) {
		return reverse(acc)
	} else if alEqual(nth(1, alHead(refs)), name) {
		return xaAirOptLoopRefsTo(alTail(refs), name, alCons(alHead(refs), acc))
	} else {
		return xaAirOptLoopRefsTo(alTail(refs), name, acc)
	}
}

// Edge arguments of the single edge from block `blk` to block `name`, or 'no when there is not exactly one.
func xaAirOptLoopEdgeArgs(blk any, name any) any {
	rs := xaAirOptLoopRefsTo(xaAirOptLoopBlkRefs(blk), name, nil)
	if (pairp(rs) && (alTail(rs) == nil)) {
		return nth(2, alHead(rs))
	} else {
		return alSym("no")
	}
}

// Rewrites one block reference: its target renamed through `bmap`, and `extra` appended to its arguments when it
// targets `ext-name`.
func xaAirOptLoopRtRef(r any, bmap any, extName any, extra any) any {
	args := func() any { if alEqual(nth(1, r), extName) { return append(nth(2, r), extra) }; return nth(2, r) }()
	return []any{
		alSym("blk-ref"),
		func() any { if alHas(bmap, nth(1, r)) { return alGet(bmap, nth(1, r)) }; return nth(1, r) }(),
		args,
	}
}

// Rewrites the block references of a terminator operand list (see xa-air-opt-loop-rt-ref).
func xaAirOptLoopRtArgs(args any, bmap any, extName any, extra any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		na := func() any {
			if alTruthy(xaAirOptLoopRefP(a)) {
				return xaAirOptLoopRtRef(a, bmap, extName, extra)
			} else if (pairp(a) && alEq(alHead(a), alSym("sw-arm")) && alTruthy(xaAirOptLoopRefP(nth(2, a)))) {
				return []any{alSym("sw-arm"), nth(1, a), xaAirOptLoopRtRef(nth(2, a), bmap, extName, extra)}
			} else {
				return a
			}
		}()
		return xaAirOptLoopRtArgs(alTail(args), bmap, extName, extra, alCons(na, acc))
	}
}

// Terminator with its targets renamed through `bmap` and `extra` arguments appended on the edge to `ext-name`.
func xaAirOptLoopRtTerm(term any, bmap any, extName any, extra any) any {
	if (term == nil) {
		return term
	} else {
		return xaAirMkTerm(
			xaAirTermOp(term),
			xaAirOptLoopRtArgs(xaAirTermArgs(term), bmap, extName, extra, nil),
			xaAirTermSrc(term),
			xaAirTermAttrs(term),
		)
	}
}

// Block with a replaced instruction vector and terminator.
func xaAirOptLoopWith(blk any, insts any, term any) any {
	return xaAirMkBlk(
		xaAirBlkId(blk),
		xaAirBlkName(blk),
		xaAirBlkParams(blk),
		insts,
		term,
		xaAirBlkAttrs(blk),
	)
}

// Block whose terminator is renamed through `bmap` (see xa-air-opt-loop-rt-term).
func xaAirOptLoopRetarget(blk any, bmap any, extName any, extra any) any {
	return xaAirOptLoopWith(
		blk,
		xaAirBlkInsts(blk),
		xaAirOptLoopRtTerm(xaAirBlkTerm(blk), bmap, extName, extra),
	)
}

// `jump` terminator along block reference `r`.
func xaAirOptLoopJump(r any) any {
	return xaAirMkTerm("jump", []any{r}, nil, nil)
}

// True when every successor of the blocks `bids` other than the header lies in the loop body.
func xaAirOptLoopClosedP(bids any, h any, body any, blocks any, blkidx any) any {
	if (bids == nil) {
		return true
	} else if (alHead(bids) == h) {
		return xaAirOptLoopClosedP(alTail(bids), h, body, blocks, blkidx)
	} else if alTruthy(xaAirOptLoopRefsInP(xaAirOptLoopBlkRefs(alVecRef(blocks, alHead(bids))), body, blkidx)) {
		return xaAirOptLoopClosedP(alTail(bids), h, body, blocks, blkidx)
	} else {
		return nil
	}
}

// True when every block reference targets a body block.
func xaAirOptLoopRefsInP(refs any, body any, blkidx any) any {
	if (refs == nil) {
		return true
	} else if alHas(body, alGet(blkidx, nth(1, alHead(refs)))) {
		return xaAirOptLoopRefsInP(alTail(refs), body, blkidx)
	} else {
		return nil
	}
}

// Function context #(blocks blkidx valtbl preds-m rpo idom hm rn), or nil when the function has no natural loop.
func xaAirOptLoopFcx(fn any) any {
	blocks := xaAirFnBlocks(fn)
	blkidx := xaAirFnBlkidx(fn)
	pri := xaAirOptBlksPri(blocks, blkidx)
	rpo := nth(1, pri)
	idom := nth(2, pri)
	hm := xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, map[any]any{})
	if (alLen(hm) == 0) {
		return nil
	} else {
		return []any{
			blocks,
			blkidx,
			xaAirFnValtbl(fn),
			nth(0, pri),
			rpo,
			idom,
			hm,
			xaAirOptBuildRpoNum(rpo, 0, map[any]any{}),
		}
	}
}

// True when a non-header block of `bids` is itself a loop header (the loop is not innermost).
func xaAirOptLoopNestedP(bids any, h any, hm any) any {
	if (bids == nil) {
		return nil
	} else if ((!(alHead(bids) == h)) && alHas(hm, alHead(bids))) {
		return true
	} else {
		return xaAirOptLoopNestedP(alTail(bids), h, hm)
	}
}

// Canonical innermost loop of at most 24 body blocks (the strength-reduction, unrolling and vectorizer limit).
func xaAirOptLoopRec(h any, fx any) any {
	return xaAirOptLoopRecN(h, fx, 24)
}

// Canonical innermost loop #(h body bids latch pre hname latch-args pre-args) of at most `lim` body blocks for header
// `h`, or nil. `pre` is the unique outside predecessor, or 'entry for an entry-block header (which needs a preheader
// before any rewrite).
func xaAirOptLoopRecN(h any, fx any, lim int64) any {
	blocks := alVecRef(fx, 0)
	predsM := alVecRef(fx, 3)
	latches := alGet(alVecRef(fx, 6), h)
	body := xaAirOptLicmBodyWl(latches, alPut(map[any]any{}, h, true), predsM, alVecRef(fx, 7))
	bids := xaAirOptLicmBodyOrder(alVecRef(fx, 4), body, nil)
	outs := xaAirOptLicmOutsidePreds(alGet(predsM, h), body, nil)
	hname := xaAirBlkName(alVecRef(blocks, h))
	pre := func() any {
		if (h == 0) {
			if (outs == nil) {
				return alSym("entry")
			} else {
				return nil
			}
		} else if (pairp(outs) && (alTail(outs) == nil)) {
			return alHead(outs)
		} else {
			return nil
		}
	}()
	la := func() any { if (pairp(latches) && (alTail(latches) == nil)) { return xaAirOptLoopEdgeArgs(alVecRef(blocks, alHead(latches)), hname) }; return alSym("no") }()
	pa := func() any { if numberp(pre) { return xaAirOptLoopEdgeArgs(alVecRef(blocks, pre), hname) }; return nil }()
	if ((pre == nil) ||
		alEq(la, alSym("no")) ||
		alEq(pa, alSym("no")) ||
		(xaListLen(bids) > lim) ||
		alTruthy(xaAirOptLoopNestedP(bids, h, alVecRef(fx, 6)))) {
		return nil
	} else {
		return []any{h, body, bids, alHead(latches), pre, hname, la, pa}
	}
}

// Incoming edge arguments for a parameter `u` of a non-header body block of `lp`, or nil.
func xaAirOptLoopJoinInArgs(u any, lp any, fx any) any {
	site := func() any { if alTruthy(xaAirOptLicmVarP(u)) { return xaAirOptLicmSite(nth(1, u), alVecRef(fx, 2), alVecRef(fx, 0)) }; return nil }()
	m := func() any { if (pairp(site) && (nth(1, site) == nil)) { return nth(0, site) }; return nil }()
	mb := func() any { if numberp(m) { return alVecRef(alVecRef(fx, 0), m) }; return nil }()
	as := func() any {
		if ((mb == nil) || (m == alVecRef(lp, 0)) || (!(alHas(alVecRef(lp, 1), m)))) {
			return alSym("no")
		} else {
			return xaAirOptLoopInArgs(
				xaAirOptLoopParamIdx(xaAirBlkParams(mb), nth(1, u), 0),
				alGet(alVecRef(fx, 3), m),
				alVecRef(fx, 0),
				xaAirBlkName(mb),
				nil,
			)
		}
	}()
	if (alEq(as, alSym("no")) || (as == nil)) {
		return nil
	} else {
		return as
	}
}

// True when every operand of worklist `ws` equals `want`, directly or through non-header body joins of `lp`.
func xaAirOptLoopInvWl(ws any, want any, lp any, fx any, seen any, n int64) any {
	if (ws == nil) {
		return true
	} else if alEqual(alHead(ws), want) {
		return xaAirOptLoopInvWl(alTail(ws), want, lp, fx, seen, n)
	} else if ((n > 16) || (!alTruthy(xaAirOptLicmVarP(alHead(ws))))) {
		return nil
	} else if alHas(seen, nth(1, alHead(ws))) {
		return xaAirOptLoopInvWl(alTail(ws), want, lp, fx, seen, n)
	} else {
		as := xaAirOptLoopJoinInArgs(alHead(ws), lp, fx)
		if (as == nil) {
			return nil
		} else {
			return xaAirOptLoopInvWl(
				append(as, alTail(ws)),
				want,
				lp,
				fx,
				alPut(seen, nth(1, alHead(ws)), true),
				alWrap((n + 1)),
			)
		}
	}
}

// True when header parameter `vn` (at index k) is passed back unchanged by the latch (directly or through
// non-header body joins, as xa-air-opt-loop-fwd's merged latch).
func xaAirOptLoopInvParamP(vn any, lp any, fx any) any {
	k := xaAirOptLoopParamIdx(xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))), vn, 0)
	la := func() any { if (k < 0) { return nil }; return nth(k, alVecRef(lp, 6)) }()
	want := []any{alSym("var"), vn}
	return alAnd(
		(k >= 0),
		func() any {
			return alOr(
				alEqual(la, want),
				func() any {
					return xaAirOptLoopInvWl([]any{la}, want, lp, fx, map[any]any{}, 0)
				},
			)
		},
	)
}

// Fresh materialization state over the `taken` name map.
func xaAirOptLoopMs(taken any) any {
	return []any{nil, taken, map[any]any{}}
}

// Appends `(= (fresh dty) (op args...))` to the state: returns (operand . state).
func xaAirOptLoopEmit(ms any, base any, dty any, op any, args any, fx any) any {
	nn := xaAirOptLicmFresh(base, "_lv", 0, alVecRef(fx, 2), alVecRef(ms, 1))
	return alCons([]any{alSym("var"), nn}, []any{
		alCons(xaAirMkInst([]any{[]any{nn, dty}}, op, args, nil, nil, nil), alVecRef(ms, 0)),
		alPut(alVecRef(ms, 1), nn, true),
		alVecRef(ms, 2),
	})
}

// Appends a two-destination instruction `(= (fresh1 dty1) (fresh2 dty2) (op args...))` to the state: returns
// (list op1 op2 state).
func xaAirOptLoopEmit2(ms any, b1 any, t1 any, b2 any, t2 any, op any, args any, fx any) any {
	n1 := xaAirOptLicmFresh(b1, "_lv", 0, alVecRef(fx, 2), alVecRef(ms, 1))
	tk1 := alPut(alVecRef(ms, 1), n1, true)
	n2 := xaAirOptLicmFresh(b2, "_lv", 0, alVecRef(fx, 2), tk1)
	return []any{
		[]any{alSym("var"), n1},
		[]any{alSym("var"), n2},
		[]any{
			alCons(xaAirMkInst([]any{[]any{n1, t1}, []any{n2, t2}}, op, args, nil, nil, nil), alVecRef(ms, 0)),
			alPut(tk1, n2, true),
			alVecRef(ms, 2),
		},
	}
}

// True when `(l.load (type i64) V (i off))` reads the immutable length word of a packed vector (off 3) or string
// (off 6) whose kind V's facts prove.
func xaAirOptLoopLenLoadP(op any, args any, fx any) any {
	return alAnd(
		alEqual(op, "l.load"),
		func() any {
			return alAnd(
				(xaListLen(args) == 3),
				func() any {
					return alAnd(
						pairp(nth(0, args)),
						func() any {
							return alAnd(
								alEq(alHead(nth(0, args)), alSym("imm-type")),
								func() any {
									return alAnd(
										alEqual(alStr(nth(1, nth(0, args))), "i64"),
										func() any {
											return alAnd(
												xaAirOptLicmVarP(nth(1, args)),
												func() any {
													return func() any {
														f := xaAirOptLicmFactsOf(nth(1, nth(1, args)), alVecRef(fx, 2))
														off := xaAirOptLoopImm(nth(2, args))
														return alOr(
															alAnd(alEqual(off, 3), func() any { return xaAirOptLicmPvecKindP(f) }),
															func() any {
																return alAnd(alEqual(off, 6), func() any { return xaAirOptLoopKindP(f, "string") })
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
}

// True when a fact list carries `(len-of V)` where V is a proven packed vector or string that is loop invariant.
func xaAirOptLoopLenFactP(facts any, lp any, fx any) any {
	if (facts == nil) {
		return nil
	} else if (pairp(alHead(facts)) &&
		alEqual(alStr(alHead(alHead(facts))), "len-of") &&
		pairp(alTail(alHead(facts)))) {
		vn := nth(1, alHead(facts))
		vf := xaAirOptLicmFactsOf(vn, alVecRef(fx, 2))
		if ((alTruthy(xaAirOptLicmPvecKindP(vf)) || alTruthy(xaAirOptLoopKindP(vf, "string"))) &&
			alTruthy(xaAirOptLoopInvP([]any{alSym("var"), vn}, lp, fx))) {
			return true
		} else {
			return xaAirOptLoopLenFactP(alTail(facts), lp, fx)
		}
	} else {
		return xaAirOptLoopLenFactP(alTail(facts), lp, fx)
	}
}

// True when variable operand `n` of loop `lp` is the length word of a loop-invariant or length-stable
// (xa-air-opt-loop-lenstable-p) packed vector or string (loaded or carrying a propagated `(len-of V)` fact), or that
// word shifted left by 3 (the limit a raw tagged index is checked against).
func xaAirOptLoopLenOpndP(n any, lp any, fx any, d int64) any {
	ni := xaAirOptLoopDef(nth(1, n), fx)
	nop := func() any { if (ni == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ni)) }()
	nargs := func() any { if (ni == nil) { return nil }; return xaAirInstArgs(ni) }()
	if alTruthy(xaAirOptLoopLenFactP(xaAirOptLicmFactsOf(nth(1, n), alVecRef(fx, 2)), lp, fx)) {
		return true
	} else if (ni == nil) {
		return nil
	} else if (alTruthy(xaAirOptLoopLenLoadP(nop, nargs, fx)) ||
		alTruthy(xaAirOptLoopHoistedLenP(nth(1, n), nop, nargs, lp, fx)) ||
		(!(xaAirOptLoopStableLenHp(nop, nargs, lp, fx, xaAirOptLoopIdentityAm(lp, fx)) == nil))) {
		return true
	} else {
		return alAnd(
			(d == 0),
			func() any {
				return alAnd(
					(xaListLen(nargs) == 2),
					func() any {
						return alAnd(
							xaAirOptLicmVarP(nth(0, nargs)),
							func() any {
								return alAnd(
									alOr(
										(alEqual(nop, "l.shl") && alEqual(xaAirOptLoopImm(nth(1, nargs)), 3)),
										func() any {
											return alAnd(
												alEqual(nop, "l.sub"),
												func() any {
													return func() any {
														k := xaAirOptLoopImm(nth(1, nargs))
														return (numberp(k) && (k >= 1) && (k <= 15))
													}()
												},
											)
										},
									),
									func() any {
										return xaAirOptLoopLenOpndP(nth(0, nargs), lp, fx, 1)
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

// Materializes operand `a` at the loop entry: (operand . state), or nil when `a` varies in the loop.
func xaAirOptLoopMat(a any, lp any, fx any, am any, ms any, d int64) any {
	if (!alTruthy(xaAirOptLicmVarP(a))) {
		return alCons(a, ms)
	} else if (d > 6) {
		return nil
	} else if alHas(alVecRef(ms, 2), nth(1, a)) {
		return alCons(alGet(alVecRef(ms, 2), nth(1, a)), ms)
	} else {
		return xaAirOptLoopMatVar(nth(1, a), lp, fx, am, ms, d)
	}
}

// Variable case of xa-air-opt-loop-mat: outside values stay, invariant header parameters map through `am`, and pure
// or length-word instructions of the body are re-emitted over materialized operands.
func xaAirOptLoopMatVar(vn any, lp any, fx any, am any, ms any, d any) any {
	site := xaAirOptLicmSite(vn, alVecRef(fx, 2), alVecRef(fx, 0))
	if (site == nil) {
		return nil
	} else if (!(alHas(alVecRef(lp, 1), nth(0, site)))) {
		return alCons([]any{alSym("var"), vn}, ms)
	} else if (!(nth(1, site) == nil)) {
		return xaAirOptLoopMatIns(nth(1, site), lp, fx, am, ms, d)
	} else if ((nth(0, site) == alVecRef(lp, 0)) &&
		alHas(am, vn) &&
		alTruthy(xaAirOptLoopInvParamP(vn, lp, fx))) {
		return alCons(alGet(am, vn), ms)
	} else {
		return nil
	}
}

// True unless `(l.val.bits A)` reads a `val` not proven a non-pointer (by a fact or a dominating tag test) in a loop
// with a safepoint (or an unknown or region op): the raw bits of a heap pointer taken at the loop entry go stale once
// the loop moves the object, the rule LICM follows (xa-air-opt-licm-stable-p).
func xaAirOptLoopBitsOkP(op any, args any, lp any, fx any) any {
	return alOr(
		(!(alEqual(op, "l.val.bits"))),
		func() any {
			return alOr(
				alAnd(
					pairp(args),
					func() any {
						return alAnd(
							xaAirOptLicmVarP(alHead(args)),
							func() any {
								return alOr(
									xaAirOptLicmNonptrFactsP(xaAirOptLicmFactsOf(nth(1, alHead(args)), alVecRef(fx, 2))),
									func() any {
										return xaAirOptLoopImmDomP(nth(1, alHead(args)), lp, fx, alVecRef(lp, 0), 0)
									},
								)
							},
						)
					},
				),
				func() any {
					return func() any {
						blocks := alVecRef(fx, 0)
						sum := xaAirOptLicmSummary(
							alVecRef(lp, 2),
							xaAirOptLicmBmInit(blocks, 0, alLen(blocks), map[any]any{}),
							blocks,
							[]any{nil, nil, nil},
						)
						return (!(alTruthy(nth(0, sum)) || alTruthy(nth(2, sum))))
					}()
				},
			)
		},
	)
}

// True when a branch on a dominator of block `b` (at most 32 up) tests the low tag bits of the `val` named `an` against
// 0 or 7 (an immediate, as the entry checks of an `i64` parameter do) and the loop header is reached only through its
// true arm: the true block is the header entered from outside only from the branch, or a block other than the entry
// (whose implicit function-entry edge no predecessor list shows) that the branch alone enters and that dominates the
// header. A then never moves, so its raw bits are stable across safepoints.
func xaAirOptLoopImmDomP(an any, lp any, fx any, b int64, n int64) any {
	d := xaSbGetVal(b, alVecRef(fx, 5))
	term := func() any { if (numberp(d) && (!(d == b))) { return xaAirBlkTerm(alVecRef(alVecRef(fx, 0), d)) }; return nil }()
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	br := alAnd(
		(!(term == nil)),
		func() any {
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"),
				func() any {
					return alAnd(
						(xaListLen(args) == 3),
						func() any {
							return alAnd(xaAirOptLoopRefP(nth(1, args)), func() any { return xaAirOptLoopRefP(nth(2, args)) })
						},
					)
				},
			)
		},
	)
	x := func() any { if alTruthy(br) { return alGet(alVecRef(fx, 1), nth(1, nth(1, args))) }; return nil }()
	h := alVecRef(lp, 0)
	if (numberp(x) &&
		(!(alEqual(x, alGet(alVecRef(fx, 1), nth(1, nth(2, args)))))) &&
		alTruthy(xaAirOptLoopTagTestP(nth(0, args), an, fx)) &&
		alTruthy(func() any {
			if (x == h) {
				return alEqual(alVecRef(lp, 4), d)
			} else {
				return alAnd(
					(!(x == 0)),
					func() any {
						return alAnd(
							alEqual(alGet(alVecRef(fx, 3), x), []any{d}),
							func() any {
								return xaAirVDomP(x, h, alVecRef(fx, 5))
							},
						)
					},
				)
			}
		}())) {
		return true
	} else if ((!numberp(d)) || (d == b) || (n >= 32)) {
		return nil
	} else {
		return xaAirOptLoopImmDomP(an, lp, fx, d, alWrap((n + 1)))
	}
}

// True when operand `c` is `(l.eq (l.and (l.val.bits A) 7) k)` with k 0 or 7 and A the `val` named `an`.
func xaAirOptLoopTagTestP(c any, an any, fx any) any {
	ca := func() any { if alEqual(xaAirOptLoopDefOp(c, fx), "l.eq") { return xaAirOptLoopDefArgs(c, fx) }; return nil }()
	k := xaAirOptLoopImm(nth(1, ca))
	m := func() any { if alEqual(xaAirOptLoopDefOp(nth(0, ca), fx), "l.and") { return xaAirOptLoopDefArgs(nth(0, ca), fx) }; return nil }()
	w := func() any { if alEqual(xaAirOptLoopImm(nth(1, m)), 7) { return nth(0, m) }; return nil }()
	va := func() any { if alEqual(xaAirOptLoopDefOp(w, fx), "l.val.bits") { return nth(0, xaAirOptLoopDefArgs(w, fx)) }; return nil }()
	return alAnd(
		(alEqual(k, 0) || alEqual(k, 7)),
		func() any {
			return alAnd(xaAirOptLicmVarP(va), func() any { return alEqual(nth(1, va), an) })
		},
	)
}

// Instruction case of xa-air-opt-loop-mat (single non-`b1`, non-`ptr` result; total pure op or length word; raw
// bits only of a proven non-pointer). The length word of a vector length-equal to a length-stable header parameter
// reads that parameter's entry operand (xa-air-opt-loop-stable-len-hp). Equal re-emitted instructions are shared.
func xaAirOptLoopMatIns(ins any, lp any, fx any, am any, ms any, d any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	dsts := xaAirInstDsts(ins)
	dty := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return nth(1, alHead(dsts)) }; return nil }()
	args := xaAirInstArgs(ins)
	if (!(stringp(dty) &&
		(!(alEqual(dty, "b1"))) &&
		(!(alEqual(dty, "ptr"))) &&
		alTruthy(xaAirOptLoopBitsOkP(op, args, lp, fx)) &&
		(alEq(xaAirOptLicmOpClass(op), alSym("pure")) ||
			alTruthy(xaAirOptLoopLenLoadP(op, args, fx)) ||
			(!(xaAirOptLoopStableLenHp(op, args, lp, fx, am) == nil))))) {
		return nil
	} else {
		hp := xaAirOptLoopStableLenHp(op, args, lp, fx, am)
		r := func() any { if (hp == nil) { return xaAirOptLoopMatArgs(args, lp, fx, am, ms, alWrap((d + 1)), nil) }; return alCons([]any{nth(0, args), alGet(am, hp), nth(2, args)}, ms) }()
		if (r == nil) {
			return nil
		} else {
			sig := alCat("#", alStr([]any{op, dty, alHead(r)}))
			hit := alGet(alVecRef(alTail(r), 2), sig)
			e := func() any { if (hit == nil) { return xaAirOptLoopEmit(alTail(r), nth(0, alHead(dsts)), dty, xaAirInstOp(ins), alHead(r), fx) }; return alCons(hit, alTail(r)) }()
			ms2 := alTail(e)
			return alCons(alHead(e), []any{
				alVecRef(ms2, 0),
				alVecRef(ms2, 1),
				alPut(alPut(alVecRef(ms2, 2), nth(0, alHead(dsts)), alHead(e)), sig, alHead(e)),
			})
		}
	}
}

// Materializes an operand list: (operands . state), or nil when any operand varies.
func xaAirOptLoopMatArgs(args any, lp any, fx any, am any, ms any, d any, acc any) any {
	if (args == nil) {
		return alCons(reverse(acc), ms)
	} else {
		r := xaAirOptLoopMat(alHead(args), lp, fx, am, ms, d)
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLoopMatArgs(alTail(args), lp, fx, am, alTail(r), d, alCons(alHead(r), acc))
		}
	}
}

// True when operand `a` is loop invariant (a dry materialization succeeds).
func xaAirOptLoopInvP(a any, lp any, fx any) any {
	return (!(xaAirOptLoopMat(a, lp, fx, xaAirOptLoopIdentityAm(lp, fx), xaAirOptLoopMs(map[any]any{}), 0) == nil))
}

// Parameter map sending each header parameter to itself (for invariance probes).
func xaAirOptLoopIdentityAm(lp any, fx any) any {
	return xaAirOptLoopAmFrom(
		xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))),
		xaAirOptLoopParamVars(xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))), nil),
		map[any]any{},
	)
}

// Map from each parameter name to the operand at the same position of `ops`.
func xaAirOptLoopAmFrom(params any, ops any, m any) any {
	if ((params == nil) || (ops == nil)) {
		return m
	} else {
		return xaAirOptLoopAmFrom(alTail(params), alTail(ops), alPut(m, nth(0, alHead(params)), alHead(ops)))
	}
}

// Continue relation ("lt" "le" "gt" "ge" "ne") of a loop that stays on the true arm of a compare `op` (on its false arm
// when `inv`), or nil.
func xaAirOptLoopRel(op any, inv any) any {
	if alEqual(op, "l.lt") {
		if alTruthy(inv) {
			return "ge"
		} else {
			return "lt"
		}
	} else if alEqual(op, "l.le") {
		if alTruthy(inv) {
			return "gt"
		} else {
			return "le"
		}
	} else if alEqual(op, "l.gt") {
		if alTruthy(inv) {
			return "le"
		} else {
			return "gt"
		}
	} else if alEqual(op, "l.ge") {
		if alTruthy(inv) {
			return "lt"
		} else {
			return "ge"
		}
	} else if alEqual(op, "l.ne") {
		if alTruthy(inv) {
			return nil
		} else {
			return "ne"
		}
	} else if alEqual(op, "l.eq") {
		if alTruthy(inv) {
			return "ne"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// (Y . k) when operand `a` is `(l.add Y (i k))` (either order) with k in 1..2^20, else nil.
func xaAirOptLoopGoff(a any, fx any) any {
	args := func() any { if alEqual(xaAirOptLoopDefOp(a, fx), "l.add") { return xaAirOptLoopDefArgs(a, fx) }; return nil }()
	k0 := xaAirOptLoopImm(nth(1, args))
	k1 := xaAirOptLoopImm(nth(0, args))
	k := func() any { if numberp(k0) { return k0 }; return k1 }()
	if ((xaListLen(args) == 2) && numberp(k) && (k > 0) && (k <= 1048576)) {
		return alCons(func() any { if numberp(k0) { return nth(0, args) }; return nth(1, args) }(), k)
	} else {
		return nil
	}
}

// (x l incl k eq) of continue relation `rel` over the compare operands (P Q): the loop runs while X + k < L (incl nil)
// or X + k <= L (incl t), or while X != L (eq t), L invariant. Mode 0 accepts only the strict k = 0 forms.
func xaAirOptLoopGform(rel any, ca any, lp any, fx any, gm int64) any {
	pq := (alEqual(rel, "lt") || alEqual(rel, "le"))
	ne := alEqual(rel, "ne")
	qi := xaAirOptLoopInvP(nth(1, ca), lp, fx)
	a := func() any { if (alTruthy(pq) || (alTruthy(ne) && alTruthy(qi))) { return nth(0, ca) }; return nth(1, ca) }()
	l := func() any { if (alTruthy(pq) || (alTruthy(ne) && alTruthy(qi))) { return nth(1, ca) }; return nth(0, ca) }()
	incl := (alEqual(rel, "le") || alEqual(rel, "ge"))
	ao := func() any { if (alTruthy(ne) || (gm == 0)) { return nil }; return xaAirOptLoopGoff(a, fx) }()
	if (((gm == 0) && (alTruthy(incl) || alTruthy(ne))) || alTruthy(xaAirOptLoopInvP(a, lp, fx))) {
		return nil
	} else if (!(alTruthy(xaAirOptLoopInvP(l, lp, fx)))) {
		return nil
	} else if (ao == nil) {
		return []any{a, l, incl, 0, ne}
	} else {
		return []any{alHead(ao), l, incl, alTail(ao), nil}
	}
}

// Guard (cname x-opnd l-opnd t-ref e-ref inv-p gblk incl k eq) ending block `b` of loop `lp`: `br c A B` with c defined
// in b, one arm T in the body entered only from b, the other E outside, and the loop continuing on T while X and L
// satisfy the relation of xa-air-opt-loop-gform. inv-p marks continuing on the false arm: mode 0 accepts `l.lt X L`
// or `l.gt L X`, or the inverted `l.ge X L` or `l.le L X` that `(if (>= i n) done ...)` lowers to; mode 1 adds
// inclusive, offset (`(fx<= (fx+ i 4) n)`) and `l.eq`/`l.ne` guards. Else nil.
func xaAirOptLoopGuardAt(b any, lp any, fx any, gm int64) any {
	term := xaAirBlkTerm(alVecRef(alVecRef(fx, 0), b))
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (!((!(term == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
		(xaListLen(args) == 3) &&
		alTruthy(xaAirOptLicmVarP(nth(0, args))) &&
		alTruthy(xaAirOptLoopRefP(nth(1, args))) &&
		alTruthy(xaAirOptLoopRefP(nth(2, args))) &&
		alEqual(xaAirOptLoopDblk(nth(1, nth(0, args)), fx), b))) {
		return nil
	} else {
		a1 := alGet(alVecRef(fx, 1), nth(1, nth(1, args)))
		inv := (!(alHas(alVecRef(lp, 1), a1)))
		ti := alGet(alVecRef(fx, 1), nth(1, nth(func() any { if alTruthy(inv) { return 2 }; return 1 }(), args)))
		ei := alGet(alVecRef(fx, 1), nth(1, nth(func() any { if alTruthy(inv) { return 1 }; return 2 }(), args)))
		tps := func() any { if numberp(ti) { return alGet(alVecRef(fx, 3), ti) }; return nil }()
		rel := xaAirOptLoopRel(xaAirOptLoopDefOp(nth(0, args), fx), inv)
		ca := xaAirOptLoopDefArgs(nth(0, args), fx)
		f := func() any { if (stringp(rel) && (xaListLen(ca) == 2)) { return xaAirOptLoopGform(rel, ca, lp, fx, gm) }; return nil }()
		if ((!(f == nil)) &&
			numberp(ti) &&
			numberp(ei) &&
			alHas(alVecRef(lp, 1), ti) &&
			(!(alHas(alVecRef(lp, 1), ei))) &&
			pairp(tps) &&
			(alTail(tps) == nil) &&
			(alHead(tps) == b)) {
			return []any{
				nth(1, nth(0, args)),
				nth(0, f),
				nth(1, f),
				nth(func() any { if alTruthy(inv) { return 2 }; return 1 }(), args),
				nth(func() any { if alTruthy(inv) { return 1 }; return 2 }(), args),
				inv,
				b,
				nth(2, f),
				nth(3, f),
				nth(4, f),
			}
		} else {
			return nil
		}
	}
}

// Next block of the header's spine after body block `b` of loop `lp`: b ends in a branch with one arm outside the
// body and the other entering a non-header block that b alone enters, which is returned; else nil.
func xaAirOptLoopSpineNext(b any, lp any, fx any) any {
	rs := xaAirOptLoopBlkRefs(alVecRef(alVecRef(fx, 0), b))
	r1 := func() any { if (xaListLen(rs) == 2) { return alGet(alVecRef(fx, 1), nth(1, nth(0, rs))) }; return nil }()
	r2 := func() any { if (xaListLen(rs) == 2) { return alGet(alVecRef(fx, 1), nth(1, nth(1, rs))) }; return nil }()
	i1 := (numberp(r1) && alHas(alVecRef(lp, 1), r1))
	i2 := (numberp(r2) && alHas(alVecRef(lp, 1), r2))
	nx := func() any {
		if (alTruthy(i1) && (!alTruthy(i2))) {
			return r1
		} else if (alTruthy(i2) && (!alTruthy(i1))) {
			return r2
		} else {
			return nil
		}
	}()
	ps := func() any { if numberp(nx) { return alGet(alVecRef(fx, 3), nx) }; return nil }()
	if (pairp(ps) && (alTail(ps) == nil) && (alHead(ps) == b) && (!(nx == alVecRef(lp, 0)))) {
		return nx
	} else {
		return nil
	}
}

// Guard of loop `lp` at block `b` (xa-air-opt-loop-guard-at) or, in mode 2, at a block of the header's spine
// (xa-air-opt-loop-spine-next, at most 4 deep), a deeper ordered guard beating the first `l.ne` one (`best`): the body
// past the guard is entered only through its continuing arm, and earlier spine exits just leave the loop sooner.
func xaAirOptLoopGuardSp(b any, lp any, fx any, gm int64, n int64, best any) any {
	g := xaAirOptLoopGuardAt(b, lp, fx, func() any { if (gm > 1) { return 1 }; return gm }())
	nx := func() any { if ((gm < 2) || (n >= 4)) { return nil }; return xaAirOptLoopSpineNext(b, lp, fx) }()
	if (pairp(g) && (!(alTruthy(nth(9, g))))) {
		return g
	} else if (nx == nil) {
		if (best == nil) {
			return g
		} else {
			return best
		}
	} else {
		return xaAirOptLoopGuardSp(
			nx,
			lp,
			fx,
			gm,
			alWrap((n + 1)),
			func() any { if (best == nil) { return g }; return best }(),
		)
	}
}

// True when operand `a` is the IV value X of parameter `p`: `(l.val.bits p)` for a tagged p, p itself otherwise.
func xaAirOptLoopXP(a any, p any, pval any, fx any) any {
	if alTruthy(pval) {
		return (alEqual(xaAirOptLoopDefOp(a, fx), "l.val.bits") &&
			alEqual(alHead(xaAirOptLoopDefArgs(a, fx)), []any{alSym("var"), p}))
	} else {
		return alEqual(a, []any{alSym("var"), p})
	}
}

// Step c of `(l.add X (i c))` or `(l.add (i c) X)` over the IV value of `p`, or nil (c > 0, below 2^20, a
// multiple of 8 when p is tagged).
func xaAirOptLoopAddStep(op any, args any, p any, pval any, fx any) any {
	c0 := func() any { if (xaListLen(args) == 2) { return xaAirOptLoopImm(nth(1, args)) }; return nil }()
	c1 := func() any { if (xaListLen(args) == 2) { return xaAirOptLoopImm(nth(0, args)) }; return nil }()
	c := func() any {
		if (numberp(c0) && alTruthy(xaAirOptLoopXP(nth(0, args), p, pval, fx))) {
			return c0
		} else if (numberp(c1) && alTruthy(xaAirOptLoopXP(nth(1, args), p, pval, fx))) {
			return c1
		} else {
			return nil
		}
	}()
	if ((alEqual(op, "l.add") || alEqual(op, "l.add.ovf")) &&
		numberp(c) &&
		(c > 0) &&
		(c < 1048576) &&
		((!alTruthy(pval)) || ((c & 7) == 0))) {
		return c
	} else {
		return nil
	}
}

// Step of a plain-add latch value `u` of the IV `p`: `(l.add X (i c))`, or `(l.fix.word w)` of one for tagged p.
func xaAirOptLoopPlainStep(u any, p any, pval any, fx any) any {
	if (!alTruthy(xaAirOptLicmVarP(u))) {
		return nil
	} else if (!alTruthy(pval)) {
		if alEqual(xaAirOptLoopDefOp(u, fx), "l.add") {
			return xaAirOptLoopAddStep("l.add", xaAirOptLoopDefArgs(u, fx), p, nil, fx)
		} else {
			return nil
		}
	} else if alEqual(xaAirOptLoopDefOp(u, fx), "l.fix.word") {
		w := alHead(xaAirOptLoopDefArgs(u, fx))
		if alEqual(xaAirOptLoopDefOp(w, fx), "l.add") {
			return xaAirOptLoopAddStep("l.add", xaAirOptLoopDefArgs(w, fx), p, true, fx)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Step `(c ovf-p slow-rs)` shared by every operand of worklist `ws` (walking non-header body joins of `lp`), each
// operand a plain step (or, when `pval`, an overflow-merge step) with the same step `c`, or nil.
func xaAirOptLoopJoinIv(ws any, p any, pval any, lp any, fx any, c any, ovf any, rs any, seen any, n int64) any {
	if (ws == nil) {
		if numberp(c) {
			return []any{c, ovf, rs}
		} else {
			return nil
		}
	} else if ((n > 16) || (!alTruthy(xaAirOptLicmVarP(alHead(ws))))) {
		return nil
	} else {
		a := alHead(ws)
		c1 := xaAirOptLoopPlainStep(a, p, pval, fx)
		ov := func() any { if (numberp(c1) || (!alTruthy(pval))) { return nil }; return xaAirOptLoopOvfStep(a, lp, p, fx) }()
		if (numberp(c1) && ((c == nil) || alEqual(c, c1))) {
			return xaAirOptLoopJoinIv(alTail(ws), p, pval, lp, fx, c1, ovf, rs, seen, n)
		} else if (pairp(ov) && ((c == nil) || alEqual(c, nth(0, ov)))) {
			return xaAirOptLoopJoinIv(
				alTail(ws),
				p,
				pval,
				lp,
				fx,
				nth(0, ov),
				true,
				append(nth(1, ov), rs),
				seen,
				n,
			)
		} else if alHas(seen, nth(1, a)) {
			return xaAirOptLoopJoinIv(alTail(ws), p, pval, lp, fx, c, ovf, rs, seen, n)
		} else {
			nx := xaAirOptLoopJoinInArgs(a, lp, fx)
			if (nx == nil) {
				return nil
			} else {
				return xaAirOptLoopJoinIv(
					append(nx, alTail(ws)),
					p,
					pval,
					lp,
					fx,
					c,
					ovf,
					rs,
					alPut(seen, nth(1, a), true),
					alWrap((n + 1)),
				)
			}
		}
	}
}

// Classifies one incoming edge `q -> M` of an overflow-merge latch value: ('fast c flag) for `(l.fix.word w)` of a
// `l.add.ovf` result, ('slow r flag) when q is reached only from the true arm of `br flag` in block r, else nil.
func xaAirOptLoopOvfEdge(q any, mname any, j any, lp any, p any, fx any) any {
	blocks := alVecRef(fx, 0)
	al := xaAirOptLoopEdgeArgs(alVecRef(blocks, q), mname)
	a := func() any { if (alEq(al, alSym("no")) || (j >= xaListLen(al))) { return nil }; return nth(j, al) }()
	w := func() any { if alEqual(xaAirOptLoopDefOp(a, fx), "l.fix.word") { return alHead(xaAirOptLoopDefArgs(a, fx)) }; return nil }()
	wi := func() any { if alTruthy(xaAirOptLicmVarP(w)) { return xaAirOptLoopDef(nth(1, w), fx) }; return nil }()
	wds := func() any { if (wi == nil) { return nil }; return xaAirInstDsts(wi) }()
	qps := alGet(alVecRef(fx, 3), q)
	if ((!(wi == nil)) &&
		(xaListLen(wds) == 2) &&
		alEqual(nth(0, alHead(wds)), nth(1, w)) &&
		numberp(xaAirOptLoopAddStep(xaAirOptLicmOpstr(xaAirInstOp(wi)), xaAirInstArgs(wi), p, true, fx)) &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(wi)), "l.add.ovf")) {
		return []any{
			alSym("fast"),
			xaAirOptLoopAddStep("l.add.ovf", xaAirInstArgs(wi), p, true, fx),
			nth(0, nth(1, wds)),
		}
	} else if (pairp(qps) &&
		(alTail(qps) == nil) &&
		alHas(alVecRef(lp, 1), alHead(qps)) &&
		(!(alHead(qps) == alVecRef(lp, 0)))) {
		return xaAirOptLoopSlowEdge(q, alHead(qps), blocks)
	} else {
		return nil
	}
}

// ('slow r flag) when block r ends in `br flag Q X` whose true arm is block q and false arm another block.
func xaAirOptLoopSlowEdge(q any, r any, blocks any) any {
	term := xaAirBlkTerm(alVecRef(blocks, r))
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	qn := xaAirBlkName(alVecRef(blocks, q))
	if ((!(term == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
		(xaListLen(args) == 3) &&
		alTruthy(xaAirOptLicmVarP(nth(0, args))) &&
		alTruthy(xaAirOptLoopRefP(nth(1, args))) &&
		alTruthy(xaAirOptLoopRefP(nth(2, args))) &&
		alEqual(nth(1, nth(1, args)), qn) &&
		(!(alEqual(nth(1, nth(2, args)), qn)))) {
		return []any{alSym("slow"), r, nth(1, nth(0, args))}
	} else {
		return nil
	}
}

// Folds the edge classes of an overflow-merge latch value into (c flag slow-rs), or nil when inconsistent.
func xaAirOptLoopOvfFold(qs any, mname any, j any, lp any, p any, fx any, c any, flag any, rs any) any {
	if (qs == nil) {
		if (numberp(c) && (!(flag == nil))) {
			return []any{c, flag, rs}
		} else {
			return nil
		}
	} else {
		e := func() any { if alHas(alVecRef(lp, 1), alHead(qs)) { return xaAirOptLoopOvfEdge(alHead(qs), mname, j, lp, p, fx) }; return nil }()
		if (e == nil) {
			return nil
		} else if alEq(nth(0, e), alSym("fast")) {
			if (((c == nil) || alEqual(c, nth(1, e))) && ((flag == nil) || alEqual(flag, nth(2, e)))) {
				return xaAirOptLoopOvfFold(alTail(qs), mname, j, lp, p, fx, nth(1, e), nth(2, e), rs)
			} else {
				return nil
			}
		} else if ((flag == nil) || alEqual(flag, nth(2, e))) {
			return xaAirOptLoopOvfFold(alTail(qs), mname, j, lp, p, fx, c, nth(2, e), alCons(nth(1, e), rs))
		} else {
			return nil
		}
	}
}

// Overflow-merge step (c slow-rs) of a tagged latch value `u` that is a body block parameter, or nil.
func xaAirOptLoopOvfStep(u any, lp any, p any, fx any) any {
	site := func() any { if alTruthy(xaAirOptLicmVarP(u)) { return xaAirOptLicmSite(nth(1, u), alVecRef(fx, 2), alVecRef(fx, 0)) }; return nil }()
	m := func() any { if (pairp(site) && (nth(1, site) == nil)) { return nth(0, site) }; return nil }()
	if ((m == nil) || (m == alVecRef(lp, 0)) || (!(alHas(alVecRef(lp, 1), m)))) {
		return nil
	} else {
		mblk := alVecRef(alVecRef(fx, 0), m)
		j := xaAirOptLoopParamIdx(xaAirBlkParams(mblk), nth(1, u), 0)
		r := xaAirOptLoopOvfFold(alGet(alVecRef(fx, 3), m), xaAirBlkName(mblk), j, lp, p, fx, nil, nil, nil)
		if (r == nil) {
			return nil
		} else {
			return []any{nth(0, r), nth(2, r)}
		}
	}
}

// Induction record #(pidx pname pval x l c t-ref e-ref form slow-rs cname inv-p gblk incl k eq) of a canonical loop with
// a mode-0 header guard (xa-air-opt-loop-iv-x), or nil.
func xaAirOptLoopIv(lp any, fx any) any {
	return xaAirOptLoopIvX(lp, fx, 0)
}

// Induction record of loop `lp` under guard mode `gm` (xa-air-opt-loop-guard-sp), or nil. A tagged IV must carry the
// `fix` fact: its raw bits then never move under a GC, so every `(l.val.bits p)` agrees. inv-p marks an inverted
// guard (exit on the true arm), gblk is the guard block; an `l.ne`/`l.eq` guard needs a power-of-two step.
func xaAirOptLoopIvX(lp any, fx any, gm int64) any {
	g := xaAirOptLoopGuardSp(alVecRef(lp, 0), lp, fx, gm, 0, nil)
	h := alVecRef(lp, 0)
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), h))
	x := func() any { if (g == nil) { return nil }; return nth(1, g) }()
	xop := xaAirOptLoopDefOp(x, fx)
	pv := func() any {
		if (!alTruthy(xaAirOptLicmVarP(x))) {
			return nil
		} else if alEqual(xop, "l.val.bits") {
			return alHead(xaAirOptLoopDefArgs(x, fx))
		} else {
			return x
		}
	}()
	pn := func() any { if alTruthy(xaAirOptLicmVarP(pv)) { return nth(1, pv) }; return nil }()
	k := func() any { if (pn == nil) { return -1 }; return xaAirOptLoopParamIdx(hps, pn, 0) }()
	pty := func() any { if (k < 0) { return nil }; return nth(1, nth(k, hps)) }()
	pval := alEqual(pty, "val")
	if ((k < 0) ||
		(!(alTruthy(pval) || alEqual(pty, "i64"))) ||
		(alTruthy(pval) &&
			(!(alEqual(xop, "l.val.bits") && alTruthy(xaAirOptLicmTagP(nth(2, nth(k, hps)), "fix")))))) {
		return nil
	} else {
		u := nth(k, alVecRef(lp, 6))
		c1 := xaAirOptLoopPlainStep(u, pn, pval, fx)
		ov0 := func() any { if (numberp(c1) || (!alTruthy(pval))) { return nil }; return xaAirOptLoopOvfStep(u, lp, pn, fx) }()
		jv := func() any {
			if (numberp(c1) || pairp(ov0) || (gm == 0)) {
				return nil
			} else {
				as := xaAirOptLoopJoinInArgs(u, lp, fx)
				if (as == nil) {
					return nil
				} else {
					return xaAirOptLoopJoinIv(as, pn, pval, lp, fx, nil, nil, nil, map[any]any{}, 0)
				}
			}
		}()
		c := func() any {
			if numberp(c1) {
				return c1
			} else if pairp(ov0) {
				return nth(0, ov0)
			} else if pairp(jv) {
				return nth(0, jv)
			} else {
				return nil
			}
		}()
		ovp := alOr(pairp(ov0), func() any { return alAnd(pairp(jv), func() any { return nth(1, jv) }) })
		rs := func() any {
			if pairp(ov0) {
				return nth(1, ov0)
			} else if pairp(jv) {
				return nth(2, jv)
			} else {
				return nil
			}
		}()
		if (alTruthy(nth(9, g)) && numberp(c) && (!((c & alWrap((c - 1))) == 0))) {
			return nil
		} else if numberp(c) {
			return []any{
				k,
				pn,
				pval,
				x,
				nth(2, g),
				c,
				nth(3, g),
				nth(4, g),
				func() any { if alTruthy(ovp) { return alSym("ovf") }; return alSym("add") }(),
				rs,
				nth(0, g),
				nth(5, g),
				nth(6, g),
				nth(7, g),
				nth(8, g),
				nth(9, g),
			}
		} else {
			return nil
		}
	}
}

// Adds fresh names for the parameters or instruction destinations `ds` to the value map: returns (vmap . taken).
func xaAirOptLoopNameVals(ds any, fx any, vmap any, taken any) any {
	if (ds == nil) {
		return alCons(vmap, taken)
	} else {
		nn := xaAirOptLicmFresh(nth(0, alHead(ds)), "_lc", 0, alVecRef(fx, 2), taken)
		return xaAirOptLoopNameVals(
			alTail(ds),
			fx,
			alPut(vmap, nth(0, alHead(ds)), []any{alSym("var"), nn}),
			alPut(taken, nn, true),
		)
	}
}

// Adds fresh names for the destinations of insts[i..n) to the value map: returns (vmap . taken).
func xaAirOptLoopNameInsts(insts any, i int64, n int64, fx any, vmap any, taken any) any {
	if (i >= n) {
		return alCons(vmap, taken)
	} else {
		r := xaAirOptLoopNameVals(xaAirInstDsts(alVecRef(insts, i)), fx, vmap, taken)
		return xaAirOptLoopNameInsts(insts, alWrap((i + 1)), n, fx, alHead(r), alTail(r))
	}
}

// Fresh block and value names for a clone of `blks` (block records): returns #(bmap vmap taken).
func xaAirOptLoopNameBlks(blks any, fx any, sfx any, bmap any, vmap any, taken any) any {
	if (blks == nil) {
		return []any{bmap, vmap, taken}
	} else {
		blk := alHead(blks)
		bn := xaAirOptLoopFreshBlk(xaAirBlkName(blk), sfx, 0, alVecRef(fx, 1), taken)
		r1 := xaAirOptLoopNameVals(xaAirBlkParams(blk), fx, vmap, alPut(taken, bn, true))
		insts := xaAirBlkInsts(blk)
		r2 := xaAirOptLoopNameInsts(insts, 0, alLen(insts), fx, alHead(r1), alTail(r1))
		return xaAirOptLoopNameBlks(
			alTail(blks),
			fx,
			sfx,
			alPut(bmap, xaAirBlkName(blk), bn),
			alHead(r2),
			alTail(r2),
		)
	}
}

// Destinations or parameters renamed through the value map.
func xaAirOptLoopRenDs(ds any, vmap any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		return xaAirOptLoopRenDs(
			alTail(ds),
			vmap,
			alCons(func() any { if alHas(vmap, nth(0, d)) { return alCons(nth(1, alGet(vmap, nth(0, d))), alTail(d)) }; return d }(), acc),
		)
	}
}

// Block parameters renamed through the value map, their `len-of` facts rewritten too.
func xaAirOptLoopRenParams(ps any, vmap any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		nn := func() any { if alHas(vmap, nth(0, p)) { return nth(1, alGet(vmap, nth(0, p))) }; return nth(0, p) }()
		return xaAirOptLoopRenParams(
			alTail(ps),
			vmap,
			alCons(func() any { if pairp(alTail(alTail(p))) { return []any{nn, nth(1, p), xaAirOptSubstFacts(nth(2, p), vmap, nil)} }; return alCons(nn, alTail(p)) }(), acc),
		)
	}
}

// Instructions of a cloned block: operands substituted and destinations renamed.
func xaAirOptLoopRenInsts(insts any, i int64, n int64, vmap any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := xaAirOptSubstInst(alVecRef(insts, i), vmap)
		return xaAirOptLoopRenInsts(
			insts,
			alWrap((i + 1)),
			n,
			vmap,
			alCons(xaAirMkInst(
				xaAirOptLoopRenDs(xaAirInstDsts(ins), vmap, nil),
				xaAirInstOp(ins),
				xaAirInstArgs(ins),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// Clone of one block under (bmap vmap): renamed parameters, instructions, edge arguments and in-loop targets.
func xaAirOptLoopCloneBlk(blk any, bmap any, vmap any) any {
	insts := xaAirBlkInsts(blk)
	return xaAirMkBlk(
		-1,
		alGet(bmap, xaAirBlkName(blk)),
		xaAirOptLoopRenParams(xaAirBlkParams(blk), vmap, nil),
		xaAirOptLoopRenInsts(insts, 0, alLen(insts), vmap, nil),
		xaAirOptLoopRtTerm(xaAirOptSubstTerm(xaAirBlkTerm(blk), vmap), bmap, nil, nil),
		xaAirBlkAttrs(blk),
	)
}

// Clones the blocks `blks`: returns #(new-blocks bmap vmap taken), new blocks in the order of `blks`.
func xaAirOptLoopClone(blks any, fx any, sfx any, taken any) any {
	nm := xaAirOptLoopNameBlks(blks, fx, sfx, map[any]any{}, map[any]any{}, taken)
	return []any{
		xaAirOptLoopCloneList(blks, alVecRef(nm, 0), alVecRef(nm, 1), nil),
		alVecRef(nm, 0),
		alVecRef(nm, 1),
		alVecRef(nm, 2),
	}
}

// Tail-recursive list loop of xa-air-opt-loop-clone.
func xaAirOptLoopCloneList(blks any, bmap any, vmap any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopCloneList(
			alTail(blks),
			bmap,
			vmap,
			alCons(xaAirOptLoopCloneBlk(alHead(blks), bmap, vmap), acc),
		)
	}
}

// Current block records of `bids` from the working replacement map `rm` (falling back to the original blocks).
func xaAirOptLoopCurBlks(bids any, rm any, blocks any, acc any) any {
	if (bids == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopCurBlks(
			alTail(bids),
			rm,
			blocks,
			alCons(func() any { if alHas(rm, alHead(bids)) { return alGet(rm, alHead(bids)) }; return alVecRef(blocks, alHead(bids)) }(), acc),
		)
	}
}

// Replaces, in a block list, the block named `name` by the block record `nblk`.
func xaAirOptLoopReplaceNamed(blks any, name any, nblk any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else if alEqual(xaAirBlkName(alHead(blks)), name) {
		return xaAirOptLoopReplaceNamed(alTail(blks), name, nblk, alCons(nblk, acc))
	} else {
		return xaAirOptLoopReplaceNamed(alTail(blks), name, nblk, alCons(alHead(blks), acc))
	}
}

// Block named `name` in a block list, or nil.
func xaAirOptLoopFindNamed(blks any, name any) any {
	if (blks == nil) {
		return nil
	} else if alEqual(xaAirBlkName(alHead(blks)), name) {
		return alHead(blks)
	} else {
		return xaAirOptLoopFindNamed(alTail(blks), name)
	}
}

// Dispatch skeleton #(dname dparams am taken): fresh copies of the header parameters (facts kept) mapping each header
// parameter name to its copy.
func xaAirOptLoopDisp(lp any, fx any, taken any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	dn := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_lvd", 0, alVecRef(fx, 1), taken)
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, alPut(taken, dn, true))
	dps := xaAirOptLoopRenParams(hps, alHead(r), nil)
	return []any{
		dn,
		dps,
		xaAirOptLoopAmFrom(hps, xaAirOptLoopParamVars(dps, nil), map[any]any{}),
		alTail(r),
	}
}

// New function from the original blocks with replacements `rm` (id -> block) and appended blocks `extra`; the
// preheader's edge to the header is redirected to the block named `dname`.
func xaAirOptLoopAssemble(fn any, fx any, lp any, rm any, extra any, dname any) any {
	pre := alVecRef(lp, 4)
	pblk := func() any { if alHas(rm, pre) { return alGet(rm, pre) }; return alVecRef(alVecRef(fx, 0), pre) }()
	rm2 := alPut(rm, pre, xaAirOptLoopRetarget(pblk, alPut(map[any]any{}, alVecRef(lp, 5), dname), nil, nil))
	return xaAirOptRebuildFn(
		fn,
		xaAirListToVec(xaAirOptLoopBlkList(alVecRef(fx, 0), 0, alLen(alVecRef(fx, 0)), rm2, extra, nil)),
	)
}

// Tail-recursive block list builder of xa-air-opt-loop-assemble.
func xaAirOptLoopBlkList(blocks any, i int64, n int64, rm any, extra any, acc any) any {
	if (i >= n) {
		return xaRevPrepend(acc, extra)
	} else {
		return xaAirOptLoopBlkList(
			blocks,
			alWrap((i + 1)),
			n,
			rm,
			extra,
			alCons(func() any { if alHas(rm, i) { return alGet(rm, i) }; return alVecRef(blocks, i) }(), acc),
		)
	}
}

// Dispatch block from a skeleton, the materialization state's instructions and a terminator.
func xaAirOptLoopDispBlk(dk any, ms any, term any) any {
	return xaAirMkBlk(
		-1,
		alVecRef(dk, 0),
		alVecRef(dk, 1),
		xaAirListToVec(reverse(alVecRef(ms, 0))),
		term,
		nil,
	)
}

// Entry IV value B0 at the dispatch block: the raw bits of the entry operand of a tagged IV, the operand otherwise.
func xaAirOptLoopB0(iv any, dk any, ms any, fx any) any {
	a0 := alGet(alVecRef(dk, 2), alVecRef(iv, 1))
	if alTruthy(alVecRef(iv, 2)) {
		return xaAirOptLoopEmit(ms, "lv_b0", "i64", "l.val.bits", []any{a0}, fx)
	} else {
		return alCons(a0, ms)
	}
}

// Conjunction of `b1` operands as one `b1` value: zero-extended, and-ed (xa-air-opt-loop-fold), compared with 0.
// Returns (operand . state).
func xaAirOptLoopAll(cs any, ms any, fx any) any {
	if (alTail(cs) == nil) {
		return alCons(alHead(cs), ms)
	} else {
		a := xaAirOptLoopFold("l.and", cs, ms, fx)
		return xaAirOptLoopEmit(
			alTail(a),
			"lv_ok",
			"b1",
			"l.ne",
			[]any{alHead(a), []any{alSym("imm-i"), 0}},
			fx,
		)
	}
}

// Bitwise `op` (`l.and` or `l.or`) of the zero-extended `b1` operands `cs` (duplicates once) as one `i64` operand, each
// extension and fold step placed right after the instruction of state `ms` that defines its operand (operands defined
// outside `ms` fold first). Every flag of a dispatch then dies where it is made instead of all of them staying live,
// and spilled, until one chain at the end; the value is the same (`and` / `or` are associative, commutative and
// idempotent). Returns (operand . state).
func xaAirOptLoopFold(op any, cs any, ms any, fx any) any {
	defs := xaAirOptLoopFoldDefs(alVecRef(ms, 0), map[any]any{})
	s0 := xaAirOptLoopFoldOuts(
		op,
		cs,
		defs,
		map[any]any{},
		alCons(nil, []any{nil, alVecRef(ms, 1), alVecRef(ms, 2)}),
		fx,
	)
	return xaAirOptLoopFoldWalk(
		op,
		reverse(alVecRef(ms, 0)),
		xaAirOptLoopFoldPend(cs, defs, map[any]any{}),
		alHead(s0),
		alTail(s0),
		fx,
	)
}

// Map of every destination name of the instructions `insts`.
func xaAirOptLoopFoldDefs(insts any, m any) any {
	if (insts == nil) {
		return m
	} else {
		return xaAirOptLoopFoldDefs(alTail(insts), xaAirOptLoopFoldDs(xaAirInstDsts(alHead(insts)), m))
	}
}

// The map `m` with the names of destinations `ds` added.
func xaAirOptLoopFoldDs(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaAirOptLoopFoldDs(alTail(ds), alPut(m, nth(0, alHead(ds)), true))
	}
}

// Map of the variable operands of `cs` that `defs` defines (folded during the walk).
func xaAirOptLoopFoldPend(cs any, defs any, m any) any {
	if (cs == nil) {
		return m
	} else if (alTruthy(xaAirOptLicmVarP(alHead(cs))) && alHas(defs, nth(1, alHead(cs)))) {
		return xaAirOptLoopFoldPend(alTail(cs), defs, alPut(m, nth(1, alHead(cs)), true))
	} else {
		return xaAirOptLoopFoldPend(alTail(cs), defs, m)
	}
}

// Folds the operands of `cs` that `defs` does not define (each distinct one once, `seen` by text) into the pair
// (acc . state), acc nil before the first. Returns the pair.
func xaAirOptLoopFoldOuts(op any, cs any, defs any, seen any, s any, fx any) any {
	if (cs == nil) {
		return s
	} else if (alHas(seen, alStr(alHead(cs))) ||
		(alTruthy(xaAirOptLicmVarP(alHead(cs))) && alHas(defs, nth(1, alHead(cs))))) {
		return xaAirOptLoopFoldOuts(op, alTail(cs), defs, seen, s, fx)
	} else {
		return xaAirOptLoopFoldOuts(
			op,
			alTail(cs),
			defs,
			alPut(seen, alStr(alHead(cs)), true),
			xaAirOptLoopFoldOne(op, alHead(cs), alHead(s), alTail(s), fx),
			fx,
		)
	}
}

// Zero-extension of `c` folded into `acc` (nil: the extension itself becomes the accumulator). Returns (acc . state).
func xaAirOptLoopFoldOne(op any, c any, acc any, ms any, fx any) any {
	z := xaAirOptLoopEmit(ms, "lv_z", "i64", "l.zext", []any{[]any{alSym("imm-type"), "i64"}, c}, fx)
	if (acc == nil) {
		return z
	} else {
		return xaAirOptLoopEmit(
			alTail(z),
			func() any { if alEqual(op, "l.and") { return "lv_a" }; return "lv_or" }(),
			"i64",
			op,
			[]any{acc, alHead(z)},
			fx,
		)
	}
}

// Forward walk of xa-air-opt-loop-fold over the instructions `insts` in order: each is re-emitted, then every pending
// flag among its destinations is folded once. Returns (acc . state).
func xaAirOptLoopFoldWalk(op any, insts any, pend any, acc any, ms any, fx any) any {
	if (insts == nil) {
		return alCons(acc, ms)
	} else {
		r := xaAirOptLoopFoldDsts(
			op,
			xaAirInstDsts(alHead(insts)),
			pend,
			acc,
			[]any{alCons(alHead(insts), alVecRef(ms, 0)), alVecRef(ms, 1), alVecRef(ms, 2)},
			fx,
		)
		return xaAirOptLoopFoldWalk(op, alTail(insts), alVecRef(r, 0), alVecRef(r, 1), alVecRef(r, 2), fx)
	}
}

// Folds the pending flags among destinations `ds` (removing them from `pend`): returns #(pend acc state).
func xaAirOptLoopFoldDsts(op any, ds any, pend any, acc any, ms any, fx any) any {
	if (ds == nil) {
		return []any{pend, acc, ms}
	} else if alHas(pend, nth(0, alHead(ds))) {
		f := xaAirOptLoopFoldOne(op, []any{alSym("var"), nth(0, alHead(ds))}, acc, ms, fx)
		return xaAirOptLoopFoldDsts(op, alTail(ds), alDel(pend, nth(0, alHead(ds))), alHead(f), alTail(f), fx)
	} else {
		return xaAirOptLoopFoldDsts(op, alTail(ds), pend, acc, ms, fx)
	}
}

// True when every latch block in `latches` passes `(var pname)` unchanged at parameter index `k` of header `hname`.
func xaAirOptLoopAllLatchesInvP(latches any, hname any, pname any, k int64, blocks any) any {
	if (latches == nil) {
		return true
	} else {
		al := xaAirOptLoopEdgeArgs(alVecRef(blocks, alHead(latches)), hname)
		if ((!(alEq(al, alSym("no")))) &&
			(k < xaListLen(al)) &&
			alEqual(nth(k, al), []any{alSym("var"), pname})) {
			return xaAirOptLoopAllLatchesInvP(alTail(latches), hname, pname, k, blocks)
		} else {
			return nil
		}
	}
}

// Common variable name passed at parameter index `k` by all outside predecessors `outs` into `hname`, or nil.
func xaAirOptLoopOutsSameVar(outs any, hname any, k int64, blocks any, cur any) any {
	if (outs == nil) {
		return cur
	} else {
		al := xaAirOptLoopEdgeArgs(alVecRef(blocks, alHead(outs)), hname)
		a := func() any { if ((!(alEq(al, alSym("no")))) && (k < xaListLen(al))) { return nth(k, al) }; return nil }()
		if (alTruthy(xaAirOptLicmVarP(a)) && ((cur == nil) || alEqual(cur, nth(1, a)))) {
			return xaAirOptLoopOutsSameVar(alTail(outs), hname, k, blocks, nth(1, a))
		} else {
			return nil
		}
	}
}

// True when fact `f` is already present in `facts`.
func xaAirOptLoopFactMemP(f any, facts any) any {
	if (facts == nil) {
		return nil
	} else if alEqual(alHead(facts), f) {
		return true
	} else {
		return xaAirOptLoopFactMemP(f, alTail(facts))
	}
}

// Merges propagatable facts (`fix`, `kind`, and dominating `len-of`) from `src-facts` into `dst-facts`.
func xaAirOptLoopMergeFacts(srcFacts any, dstFacts any, pty any, h any, fx any, changed any) any {
	if (srcFacts == nil) {
		return alCons(dstFacts, changed)
	} else {
		f := alHead(srcFacts)
		ok := func() any {
			if alTruthy(xaAirOptLoopFactMemP(f, dstFacts)) {
				return nil
			} else if (alEqual(pty, "val") && alEqual(alStr(f), "fix")) {
				return true
			} else if (alEqual(pty, "val") && pairp(f) && alEqual(alStr(alHead(f)), "kind")) {
				return true
			} else if (alEqual(pty, "i64") && pairp(f) && alEqual(alStr(alHead(f)), "len-of") && pairp(alTail(f))) {
				vb := xaAirOptLoopDblk(nth(1, f), fx)
				return alAnd(numberp(vb), func() any { return xaAirVDomP(vb, h, alVecRef(fx, 5)) })
			} else {
				return nil
			}
		}()
		return xaAirOptLoopMergeFacts(
			alTail(srcFacts),
			func() any { if alTruthy(ok) { return alCons(f, dstFacts) }; return dstFacts }(),
			pty,
			h,
			fx,
			alOr(changed, func() any { return ok }),
		)
	}
}

// Propagates invariant facts into the parameters of one loop header `h`: returns (new-params extra-fm changed-p).
func xaAirOptLoopPropParams(ps any, k int64, h any, hname any, latches any, outs any, fx any, fm any, acc any, changed any) any {
	if (ps == nil) {
		return []any{reverse(acc), fm, changed}
	} else {
		p := alHead(ps)
		pn := nth(0, p)
		pty := nth(1, p)
		pfs := func() any { if pairp(alTail(alTail(p))) { return nth(2, p) }; return nil }()
		src := func() any {
			if ((alEqual(pty, "val") || alEqual(pty, "i64")) &&
				alTruthy(xaAirOptLoopAllLatchesInvP(latches, hname, pn, k, alVecRef(fx, 0)))) {
				return xaAirOptLoopOutsSameVar(outs, hname, k, alVecRef(fx, 0), nil)
			} else {
				return nil
			}
		}()
		sfs := func() any {
			if (src == nil) {
				return nil
			} else if alHas(fm, src) {
				return alGet(fm, src)
			} else {
				return xaAirOptLicmFactsOf(src, alVecRef(fx, 2))
			}
		}()
		mg := func() any { if (sfs == nil) { return alCons(pfs, nil) }; return xaAirOptLoopMergeFacts(sfs, pfs, pty, h, fx, nil) }()
		np := func() any { if alTruthy(alTail(mg)) { return []any{pn, pty, alHead(mg)} }; return p }()
		fm2 := func() any { if alTruthy(alTail(mg)) { return alPut(fm, pn, alHead(mg)) }; return fm }()
		return xaAirOptLoopPropParams(
			alTail(ps),
			alWrap((k + 1)),
			h,
			hname,
			latches,
			outs,
			fx,
			fm2,
			alCons(np, acc),
			alOr(changed, func() any { return alTail(mg) }),
		)
	}
}

// Walks RPO headers (outer before inner) propagating invariant `kind`, `fix` and `len-of` facts across nested loops.
func xaAirOptLoopPropHdrs(rpo any, fx any, rm any, fm any, changed any) any {
	if (rpo == nil) {
		return alCons(rm, changed)
	} else {
		h := alHead(rpo)
		if (!(alHas(alVecRef(fx, 6), h))) {
			return xaAirOptLoopPropHdrs(alTail(rpo), fx, rm, fm, changed)
		} else {
			blocks := alVecRef(fx, 0)
			latches := alGet(alVecRef(fx, 6), h)
			body := xaAirOptLicmBodyWl(latches, alPut(map[any]any{}, h, true), alVecRef(fx, 3), alVecRef(fx, 7))
			outs := xaAirOptLicmOutsidePreds(alGet(alVecRef(fx, 3), h), body, nil)
			hblk := alVecRef(blocks, h)
			res := func() any {
				if (outs == nil) {
					return nil
				} else {
					return xaAirOptLoopPropParams(
						xaAirBlkParams(hblk),
						0,
						h,
						xaAirBlkName(hblk),
						latches,
						outs,
						fx,
						fm,
						nil,
						nil,
					)
				}
			}()
			if ((!(res == nil)) && alTruthy(nth(2, res))) {
				h2 := xaAirMkBlk(
					h,
					xaAirBlkName(hblk),
					nth(0, res),
					xaAirBlkInsts(hblk),
					xaAirBlkTerm(hblk),
					xaAirBlkAttrs(hblk),
				)
				return xaAirOptLoopPropHdrs(alTail(rpo), fx, alPut(rm, h, h2), nth(1, res), true)
			} else {
				return xaAirOptLoopPropHdrs(
					alTail(rpo),
					fx,
					rm,
					func() any { if (res == nil) { return fm }; return nth(1, res) }(),
					changed,
				)
			}
		}
	}
}

// Propagates invariant vector/string `kind`, `fix`, and dominating `len-of` facts across the nested loop headers of
// `fn`, given its already built (non-nil) function context `fx`.
func xaAirOptLoopPropFactsFx(fn any, fx any) any {
	r := xaAirOptLoopPropHdrs(alVecRef(fx, 4), fx, map[any]any{}, map[any]any{}, nil)
	if (!alTruthy(alTail(r))) {
		return fn
	} else {
		return xaAirOptOptRebuildOrNoop(fn, fx, alHead(r))
	}
}

// Rebuilds `fn` from `fx` with replaced blocks `rm`.
func xaAirOptOptRebuildOrNoop(fn any, fx any, rm any) any {
	return xaAirOptRebuildFn(
		fn,
		xaAirListToVec(xaAirOptLoopBlkList(alVecRef(fx, 0), 0, alLen(alVecRef(fx, 0)), rm, nil, nil)),
	)
}

// True when operand `a` is the untagged IV `u`: `(l.sar X 3)` for a tagged IV, `(var pn)` otherwise.
func xaAirOptLoopUP(a any, pn any, pval any, fx any) any {
	if alTruthy(pval) {
		return alAnd(
			alEqual(xaAirOptLoopDefOp(a, fx), "l.sar"),
			func() any {
				return alAnd(
					alEqual(nth(1, xaAirOptLoopDefArgs(a, fx)), []any{alSym("imm-i"), 3}),
					func() any {
						return xaAirOptLoopXP(nth(0, xaAirOptLoopDefArgs(a, fx)), pn, true, fx)
					},
				)
			},
		)
	} else {
		return alEqual(a, []any{alSym("var"), pn})
	}
}

// True when operand `k` is a loop-invariant `i64` constant or variable.
func xaAirOptLoopInvI64P(k any, lp any, fx any) any {
	return alOr(
		numberp(xaAirOptLoopImm(k)),
		func() any {
			return alAnd(
				xaAirOptLicmVarP(k),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmTypeOf(nth(1, k), alVecRef(fx, 2)), "i64"),
						func() any {
							return xaAirOptLoopInvP(k, lp, fx)
						},
					)
				},
			)
		},
	)
}

// Linear form (s S ts c), S dropped when s = 0, or nil past the small ranges the dispatch assumes (|s|, |k| <= 2^20,
// |c| <= 2^32, at most 4 terms).
func xaAirOptLoopLinMk(s int64, sv any, ts any, c int64) any {
	if ((s > 1048576) ||
		(s < -1048576) ||
		(c > 4294967296) ||
		(c < -4294967296) ||
		(xaListLen(ts) > 4) ||
		(!alTruthy(xaAirOptLoopLinSmallP(ts)))) {
		return nil
	} else {
		return []any{s, func() any { if (s == 0) { return nil }; return sv }(), ts, c}
	}
}

// True when every term coefficient of `ts` lies in -2^20..2^20.
func xaAirOptLoopLinSmallP(ts any) any {
	if (ts == nil) {
		return true
	} else if ((alHead(alHead(ts)) > 1048576) || (alHead(alHead(ts)) < -1048576)) {
		return nil
	} else {
		return xaAirOptLoopLinSmallP(alTail(ts))
	}
}

// Term list `ts` with `(k . a)` added: k joins the coefficient of an equal operand (a zero sum drops the term).
func xaAirOptLoopLinT1(ts any, k int64, a any, acc any) any {
	if (ts == nil) {
		if (k == 0) {
			return reverse(acc)
		} else {
			return reverse(alCons(alCons(k, a), acc))
		}
	} else if alEqual(alTail(alHead(ts)), a) {
		return xaRevPrepend(
			acc,
			func() any { if (alWrap((k + alHead(alHead(ts)))) == 0) { return alTail(ts) }; return alCons(alCons(alWrap((k + alHead(alHead(ts)))), a), alTail(ts)) }(),
		)
	} else {
		return xaAirOptLoopLinT1(alTail(ts), k, a, alCons(alHead(ts), acc))
	}
}

// Term list `ts` plus every term of `us` scaled by `k`.
func xaAirOptLoopLinTs(ts any, us any, k int64) any {
	if (us == nil) {
		return ts
	} else {
		return xaAirOptLoopLinTs(
			xaAirOptLoopLinT1(ts, alWrap((k * alHead(alHead(us)))), alTail(alHead(us)), nil),
			alTail(us),
			k,
		)
	}
}

// Linear form l1 + k*l2 (|k| at most 2^20), or nil when either is nil or both scale the base by different strides.
func xaAirOptLoopLinAdd(l1 any, l2 any, k int64) any {
	if ((l1 == nil) ||
		(l2 == nil) ||
		((!(nth(0, l1) == 0)) && (!(nth(0, l2) == 0)) && (!(alEqual(nth(1, l1), nth(1, l2)))))) {
		return nil
	} else {
		return xaAirOptLoopLinMk(
			alWrap((nth(0, l1) + alWrap((k * nth(0, l2))))),
			func() any { if (nth(0, l1) == 0) { return nth(1, l2) }; return nth(1, l1) }(),
			xaAirOptLoopLinTs(nth(2, l1), nth(2, l2), k),
			alWrap((nth(3, l1) + alWrap((k * nth(3, l2))))),
		)
	}
}

// Form (s y nil 0) when `l` is a pure multiple (s nil nil 0) of the base and `y` an invariant `i64` operand, else nil.
func xaAirOptLoopLinStr(l any, y any, lp any, fx any) any {
	if (pairp(l) &&
		(!(nth(0, l) == 0)) &&
		(nth(1, l) == nil) &&
		(nth(2, l) == nil) &&
		(nth(3, l) == 0) &&
		alTruthy(xaAirOptLoopInvI64P(y, lp, fx))) {
		return []any{nth(0, l), y, nil, 0}
	} else {
		return nil
	}
}

// Linear form (s S ts c) of `i64` operand `a` over IV base B (`b` 'u: untagged, 'x: raw tagged bits): s*B (times the
// invariant stride S) + sum of k*t over the invariant terms (k . t) of ts + c, through sums, differences, shifts,
// disjoint-bit `l.or`, and constant multiples, and a pure multiple of B times one invariant operand; else nil.
func xaAirOptLoopLin(a any, b any, lp any, iv any, fx any, d int64) any {
	op := xaAirOptLoopDefOp(a, fx)
	args := xaAirOptLoopDefArgs(a, fx)
	x := nth(0, args)
	y := nth(1, args)
	ky := xaAirOptLoopImm(y)
	kx := xaAirOptLoopImm(x)
	ka := xaAirOptLoopImm(a)
	if numberp(ka) {
		return xaAirOptLoopLinMk(0, nil, nil, ka)
	} else if alTruthy(func() any { if alEq(b, alSym("u")) { return xaAirOptLoopUP(a, alVecRef(iv, 1), alVecRef(iv, 2), fx) }; return xaAirOptLoopXP(a, alVecRef(iv, 1), true, fx) }()) {
		return []any{1, nil, nil, 0}
	} else if alTruthy(xaAirOptLoopInvI64P(a, lp, fx)) {
		return []any{0, nil, []any{alCons(1, a)}, 0}
	} else if ((d > 8) || (!(xaListLen(args) == 2))) {
		return nil
	} else if (alEqual(op, "l.add") || alEqual(op, "l.sub")) {
		return xaAirOptLoopLinAdd(
			xaAirOptLoopLin1(x, b, lp, iv, fx, d),
			xaAirOptLoopLin1(y, b, lp, iv, fx, d),
			func() any { if alEqual(op, "l.add") { return 1 }; return -1 }(),
		)
	} else if (alEqual(op, "l.or") && numberp(ky) && alTruthy(xaAirOptOrDisjointP(x, ky, fx))) {
		return xaAirOptLoopLinAdd(xaAirOptLoopLin1(x, b, lp, iv, fx, d), xaAirOptLoopLinMk(0, nil, nil, ky), 1)
	} else if (alEqual(op, "l.or") && numberp(kx) && alTruthy(xaAirOptOrDisjointP(y, kx, fx))) {
		return xaAirOptLoopLinAdd(xaAirOptLoopLin1(y, b, lp, iv, fx, d), xaAirOptLoopLinMk(0, nil, nil, kx), 1)
	} else if (alEqual(op, "l.shl") && numberp(ky) && (ky >= 0) && (ky <= 20)) {
		return xaAirOptLoopLinAdd(
			[]any{0, nil, nil, 0},
			xaAirOptLoopLin1(x, b, lp, iv, fx, d),
			alWrap(alShl(1, ky)),
		)
	} else if (!(alEqual(op, "l.mul"))) {
		return nil
	} else if (numberp(ky) && (ky <= 1048576) && (ky >= -1048576)) {
		return xaAirOptLoopLinAdd([]any{0, nil, nil, 0}, xaAirOptLoopLin1(x, b, lp, iv, fx, d), ky)
	} else if (numberp(kx) && (kx <= 1048576) && (kx >= -1048576)) {
		return xaAirOptLoopLinAdd([]any{0, nil, nil, 0}, xaAirOptLoopLin1(y, b, lp, iv, fx, d), kx)
	} else {
		s1 := xaAirOptLoopLinStr(xaAirOptLoopLin1(x, b, lp, iv, fx, d), y, lp, fx)
		if (s1 == nil) {
			return xaAirOptLoopLinStr(xaAirOptLoopLin1(y, b, lp, iv, fx, d), x, lp, fx)
		} else {
			return s1
		}
	}
}

// Linear form (xa-air-opt-loop-lin) of the subexpression `a` one level deeper.
func xaAirOptLoopLin1(a any, b any, lp any, iv any, fx any, d int64) any {
	return xaAirOptLoopLin(a, b, lp, iv, fx, alWrap((d + 1)))
}

// Index spec (l base sar) of bounds-check index `i`: its linear form (xa-air-opt-loop-lin) over the untagged IV
// ('u), or for a tagged IV over its raw bits ('x), inside `(l.sar W 3)` (sar t) or raw (checked against the length
// shifted left by 3); else nil.
func xaAirOptLoopIdx(i any, lp any, iv any, fx any) any {
	l := xaAirOptLoopLin(i, alSym("u"), lp, iv, fx, 0)
	su := func() any { if alTruthy(alVecRef(iv, 2)) { return xaAirOptLoopIdxSarU(i, iv, fx) }; return nil }()
	sa := xaAirOptLoopDefArgs(i, fx)
	if (!(l == nil)) {
		return []any{l, alSym("u"), nil}
	} else if (!(su == nil)) {
		return []any{su, alSym("u"), nil}
	} else if (!(alTruthy(alVecRef(iv, 2)))) {
		return nil
	} else if (alEqual(xaAirOptLoopDefOp(i, fx), "l.sar") && alEqual(nth(1, sa), []any{alSym("imm-i"), 3})) {
		w := xaAirOptLoopLin(alHead(sa), alSym("x"), lp, iv, fx, 0)
		if (w == nil) {
			return nil
		} else {
			return []any{w, alSym("x"), true}
		}
	} else {
		w := xaAirOptLoopLin(i, alSym("x"), lp, iv, fx, 0)
		if (w == nil) {
			return nil
		} else {
			return []any{w, alSym("x"), nil}
		}
	}
}

// Bounds check `(bid cname n-opnd spec)` of body block `b`: it ends in `br (l.ult I N) ...` defined in b, with I an
// index of spec xa-air-opt-loop-idx (not a negative constant, which always wraps from the end) and N an invariant
// length operand; else nil.
func xaAirOptLoopCheck(b any, lp any, iv any, fx any) any {
	term := xaAirBlkTerm(alVecRef(alVecRef(fx, 0), b))
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	c := func() any {
		if ((!(term == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
			(xaListLen(args) == 3) &&
			alTruthy(xaAirOptLicmVarP(nth(0, args)))) {
			return nth(0, args)
		} else {
			return nil
		}
	}()
	cop := func() any { if ((!(c == nil)) && alEqual(xaAirOptLoopDblk(nth(1, c), fx), b)) { return xaAirOptLoopDefOp(c, fx) }; return "" }()
	ca := func() any { if (alEqual(cop, "l.ult") || alEqual(cop, "l.ule")) { return xaAirOptLoopDefArgs(c, fx) }; return nil }()
	n := func() any { if pairp(ca) { return nth(1, ca) }; return nil }()
	k0 := func() any { if (alEqual(cop, "l.ule") && pairp(ca)) { return xaAirOptLoopImm(nth(0, ca)) }; return nil }()
	sp := func() any {
		if (!pairp(ca)) {
			return nil
		} else if alEqual(cop, "l.ult") {
			return xaAirOptLoopIdx(nth(0, ca), lp, iv, fx)
		} else if (numberp(k0) && (k0 >= 1) && (k0 <= 15)) {
			return []any{[]any{0, nil, nil, alWrap((k0 - 1))}, alSym("u"), nil}
		} else {
			return nil
		}
	}()
	nOk := alOr(
		alAnd(
			xaAirOptLicmVarP(n),
			func() any {
				return alAnd(
					xaAirOptLoopLenOpndP(
						n,
						lp,
						fx,
						func() any { if alEqual(cop, "l.ule") { return 1 }; return 0 }(),
					),
					func() any {
						return xaAirOptLoopInvP(n, lp, fx)
					},
				)
			},
		),
		func() any {
			return alAnd(
				alEqual(cop, "l.ult"),
				func() any {
					return func() any {
						kn := xaAirOptLoopImm(n)
						return (numberp(kn) && (kn > 0))
					}()
				},
			)
		},
	)
	if ((!(sp == nil)) &&
		alTruthy(nOk) &&
		((!(nth(0, alHead(sp)) == 0)) || pairp(nth(2, alHead(sp))) || (nth(3, alHead(sp)) >= 0))) {
		return []any{b, nth(1, c), n, sp}
	} else {
		return nil
	}
}

// Bounds checks of the non-cold body blocks `bids` past the guard (dominated by its continuing arm, so the IV stays
// below its limit there), at most 64. Cold negative-index wraparound blocks (e.g. `i + len <u len`) are skipped so
// they never pollute the fast-path dispatch conjunction.
func xaAirOptLoopChecks(bids any, lp any, iv any, fx any, acc any) any {
	if ((bids == nil) || (xaListLen(acc) >= 64)) {
		return reverse(acc)
	} else if ((alHead(bids) == alVecRef(lp, 0)) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(alVecRef(fx, 0), alHead(bids))), "cold")) ||
		(!(alTruthy(xaAirVDomP(alGet(alVecRef(fx, 1), nth(1, alVecRef(iv, 6))), alHead(bids), alVecRef(fx, 5)))))) {
		return xaAirOptLoopChecks(alTail(bids), lp, iv, fx, acc)
	} else {
		ck := xaAirOptLoopCheck(alHead(bids), lp, iv, fx)
		return xaAirOptLoopChecks(
			alTail(bids),
			lp,
			iv,
			fx,
			func() any { if (ck == nil) { return acc }; return alCons(ck, acc) }(),
		)
	}
}

// Appends `(= (fresh dty) (op args...))` to the dispatch state #(good bad ms): returns (operand . state).
func xaAirOptLoopSemit(st any, base any, dty any, op any, args any, fx any) any {
	e := xaAirOptLoopEmit(alVecRef(st, 2), base, dty, op, args, fx)
	return alCons(alHead(e), []any{alVecRef(st, 0), alVecRef(st, 1), alTail(e)})
}

// Emits the test `(op a b)` into the dispatch state, its result joining the terms that must hold: returns the state.
func xaAirOptLoopGood(op any, a any, b any, st any, fx any) any {
	e := xaAirOptLoopSemit(st, "lv_c", "b1", op, []any{a, b}, fx)
	return []any{alCons(alHead(e), alVecRef(alTail(e), 0)), alVecRef(alTail(e), 1), alVecRef(alTail(e), 2)}
}

// Emits `(op a b)` with its signed-overflow flag (op `l.add.ovf`, `l.sub.ovf` or `l.mul.ovf`), the flag joining the
// terms that must not hold: returns (result . state). Adding a zero constant emits nothing.
func xaAirOptLoopOvf(op any, a any, b any, st any, fx any) any {
	if (alEqual(op, "l.add.ovf") && alEqual(b, []any{alSym("imm-i"), 0})) {
		return alCons(a, st)
	} else {
		e := xaAirOptLoopEmit2(alVecRef(st, 2), "lv_r", "i64", "lv_o", "b1", op, []any{a, b}, fx)
		return alCons(nth(0, e), []any{alVecRef(st, 0), alCons(nth(1, e), alVecRef(st, 1)), nth(2, e)})
	}
}

// Adds one term holding when no overflow flag of the state's `bad` list is set: returns the state (nil stays nil).
func xaAirOptLoopNobad(st any, fx any) any {
	if ((st == nil) || (alVecRef(st, 1) == nil)) {
		return st
	} else {
		o := xaAirOptLoopFold("l.or", alVecRef(st, 1), alVecRef(st, 2), fx)
		e := xaAirOptLoopEmit(
			alTail(o),
			"lv_nov",
			"b1",
			"l.eq",
			[]any{alHead(o), []any{alSym("imm-i"), 0}},
			fx,
		)
		return []any{alCons(alHead(e), alVecRef(st, 0)), nil, alTail(e)}
	}
}

// Effective exclusive IV limit L': L, else L - k (+ 1 when inclusive), wrapping for the short-trip test; with `ck` it
// and L + c are redone overflow-checked, so `X + k` never wraps below L' + c. A constant L' is folded only inside the
// fixnum range the compiler computes in. Returns (limit . state), or nil for a BigInt L or an out-of-range constant.
func xaAirOptLoopLeff(iv any, l any, st any, fx any, ck any) any {
	k := alVecRef(iv, 14)
	incl := alVecRef(iv, 13)
	lv := xaAirOptLoopImm(l)
	if ((k == 0) && (!alTruthy(incl))) {
		return alCons(l, st)
	} else if numberp(lv) {
		if ((lv < alWrap((-1152921504606846976 + k))) ||
			(alTruthy(incl) && (k == 0) && (lv == 1152921504606846975))) {
			return nil
		} else {
			return alCons([]any{
				alSym("imm-i"),
				alWrap((alWrap((lv - k)) + func() any { if alTruthy(incl) { return 1 }; return 0 }())),
			}, st)
		}
	} else if (!alTruthy(xaAirOptLicmVarP(l))) {
		return nil
	} else {
		lk := func() any { if (k == 0) { return alCons(l, st) }; return xaAirOptLoopOp2(ck, "l.sub", l, []any{alSym("imm-i"), k}, st, fx) }()
		li := func() any { if alTruthy(incl) { return xaAirOptLoopOp2(ck, "l.add", alHead(lk), []any{alSym("imm-i"), 1}, alTail(lk), fx) }; return lk }()
		if alTruthy(ck) {
			return alCons(alHead(li), alTail(xaAirOptLoopOvf("l.add.ovf", l, []any{alSym("imm-i"), alVecRef(iv, 5)}, alTail(li), fx)))
		} else {
			return li
		}
	}
}

// `(op a b)` into the dispatch state: overflow-checked (xa-air-opt-loop-ovf) when `ck`, else wrapping.
func xaAirOptLoopOp2(ck any, op any, a any, b any, st any, fx any) any {
	if alTruthy(ck) {
		return xaAirOptLoopOvf(alCat(op, ".ovf"), a, b, st, fx)
	} else {
		return xaAirOptLoopSemit(st, "lv_le", "i64", op, []any{a, b}, fx)
	}
}

// Materialized terms ((k . operand) ...) of the term list `ts` at the dispatch: (terms . state), or nil.
func xaAirOptLoopMatTs(ts any, lp any, fx any, am any, ms any, acc any) any {
	if (ts == nil) {
		return alCons(reverse(acc), ms)
	} else {
		r := xaAirOptLoopMat(alTail(alHead(ts)), lp, fx, am, ms, 0)
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLoopMatTs(
				alTail(ts),
				lp,
				fx,
				am,
				alTail(r),
				alCons(alCons(alHead(alHead(ts)), alHead(r)), acc),
			)
		}
	}
}

// Group list `gs` of (key cmin cmax) with the constant `c` joined to the group of `key` (a new one when absent).
func xaAirOptLoopGput(gs any, key any, c int64, acc any) any {
	if (gs == nil) {
		return reverse(alCons([]any{key, c, c}, acc))
	} else if alEqual(alHead(alHead(gs)), key) {
		g := alHead(gs)
		return xaRevPrepend(
			acc,
			alCons([]any{
				key,
				func() any { if (c < nth(1, g)) { return c }; return nth(1, g) }(),
				func() any { if (c > nth(2, g)) { return c }; return nth(2, g) }(),
			}, alTail(gs)),
		)
	} else {
		return xaAirOptLoopGput(alTail(gs), key, c, alCons(alHead(gs), acc))
	}
}

// Dispatch groups (key cmin cmax) of the checks `cks`: checks of one length N whose indices differ only in c share
// the key (N base sar s S terms) of materialized operands. Returns (groups . ms), or nil.
func xaAirOptLoopGroups(cks any, lp any, fx any, am any, ms any, acc any) any {
	if (cks == nil) {
		return alCons(acc, ms)
	} else {
		sp := nth(3, alHead(cks))
		l := nth(0, sp)
		rn := xaAirOptLoopMat(nth(2, alHead(cks)), lp, fx, am, ms, 0)
		rs := func() any { if ((rn == nil) || (nth(1, l) == nil)) { return rn }; return xaAirOptLoopMat(nth(1, l), lp, fx, am, alTail(rn), 0) }()
		rt := func() any { if (rs == nil) { return nil }; return xaAirOptLoopMatTs(nth(2, l), lp, fx, am, alTail(rs), nil) }()
		if (rt == nil) {
			return nil
		} else {
			return xaAirOptLoopGroups(
				alTail(cks),
				lp,
				fx,
				am,
				alTail(rt),
				xaAirOptLoopGput(
					acc,
					[]any{
						alHead(rn),
						nth(1, sp),
						nth(2, sp),
						nth(0, l),
						func() any { if (nth(1, l) == nil) { return nil }; return alHead(rs) }(),
						alHead(rt),
					},
					nth(3, l),
					nil,
				),
			)
		}
	}
}

// Sum of the materialized terms `ts` ((k . operand) ...) added to operand `acc` (nil when none yet), overflow-checked:
// returns (operand-or-nil . state).
func xaAirOptLoopTsum(ts any, acc any, st any, fx any) any {
	if (ts == nil) {
		return alCons(acc, st)
	} else {
		p := func() any {
			if (alHead(alHead(ts)) == 1) {
				return alCons(alTail(alHead(ts)), st)
			} else {
				return xaAirOptLoopOvf(
					"l.mul.ovf",
					alTail(alHead(ts)),
					[]any{alSym("imm-i"), alHead(alHead(ts))},
					st,
					fx,
				)
			}
		}()
		s := func() any { if (acc == nil) { return p }; return xaAirOptLoopOvf("l.add.ovf", acc, alHead(p), alTail(p), fx) }()
		return xaAirOptLoopTsum(alTail(ts), alHead(s), alTail(s), fx)
	}
}

// Group endpoint s*W + T + c (W the IV endpoint already times the stride, T the term sum or nil), shifted right by 3
// under `sar`, overflow-checked: returns (operand . state), an immediate when s = 0 and T is nil.
func xaAirOptLoopGend(w any, s int64, tt any, c int64, sar any, st any, fx any) any {
	p := func() any { if ((s == 0) || (s == 1)) { return alCons(func() any { if (s == 0) { return nil }; return w }(), st) }; return xaAirOptLoopOvf("l.mul.ovf", w, []any{alSym("imm-i"), s}, st, fx) }()
	q := func() any { if ((alHead(p) == nil) || (tt == nil)) { return alCons(func() any { if (alHead(p) == nil) { return tt }; return alHead(p) }(), alTail(p)) }; return xaAirOptLoopOvf("l.add.ovf", alHead(p), tt, alTail(p), fx) }()
	e := func() any {
		if (alHead(q) == nil) {
			return alCons([]any{
				alSym("imm-i"),
				func() any {
					if (!alTruthy(sar)) {
						return c
					} else if (c < 0) {
						return -1
					} else {
						return alWrap(alDiv(c, 8))
					}
				}(),
			}, alTail(q))
		} else {
			return xaAirOptLoopOvf("l.add.ovf", alHead(q), []any{alSym("imm-i"), c}, alTail(q), fx)
		}
	}()
	if (alTruthy(sar) && (!(alHead(q) == nil))) {
		return xaAirOptLoopSemit(
			alTail(e),
			"lv_ix",
			"i64",
			"l.sar",
			[]any{alHead(e), []any{alSym("imm-i"), 3}},
			fx,
		)
	} else {
		return e
	}
}

// Dispatch terms of group `g` over the IV endpoints `ep` #(b0 xhi ulo uhi): S >= 0 for a stride S, lo = s*Wlo + T +
// cmin >= 0 and hi = s*Whi + T + cmax < N (W the endpoints times S, swapped for s < 0; shifted right by 3 under sar),
// exactly the conjunction of its checks. Returns the state, or nil for a negative constant endpoint.
func xaAirOptLoopGcond(g any, ep any, st any, fx any) any {
	key := nth(0, g)
	s := nth(3, key)
	sv := nth(4, key)
	bx := alEq(nth(1, key), alSym("x"))
	st1 := func() any { if (sv == nil) { return st }; return xaAirOptLoopGood("l.ge", sv, []any{alSym("imm-i"), 0}, st, fx) }()
	w0 := func() any {
		if (sv == nil) {
			return alCons(alVecRef(ep, func() any { if alTruthy(bx) { return 0 }; return 2 }()), st1)
		} else {
			return xaAirOptLoopOvf(
				"l.mul.ovf",
				alVecRef(ep, func() any { if alTruthy(bx) { return 0 }; return 2 }()),
				sv,
				st1,
				fx,
			)
		}
	}()
	w1 := func() any {
		if (sv == nil) {
			return alCons(alVecRef(ep, func() any { if alTruthy(bx) { return 1 }; return 3 }()), alTail(w0))
		} else {
			return xaAirOptLoopOvf(
				"l.mul.ovf",
				alVecRef(ep, func() any { if alTruthy(bx) { return 1 }; return 3 }()),
				sv,
				alTail(w0),
				fx,
			)
		}
	}()
	tt := xaAirOptLoopTsum(nth(5, key), nil, alTail(w1), fx)
	lo := xaAirOptLoopGend(
		alHead(func() any { if (s < 0) { return w1 }; return w0 }()),
		s,
		alHead(tt),
		nth(1, g),
		nth(2, key),
		alTail(tt),
		fx,
	)
	hi := xaAirOptLoopGend(
		alHead(func() any { if (s < 0) { return w0 }; return w1 }()),
		s,
		alHead(tt),
		nth(2, g),
		nth(2, key),
		alTail(lo),
		fx,
	)
	lv := xaAirOptLoopImm(alHead(lo))
	hv := xaAirOptLoopImm(alHead(hi))
	nv := xaAirOptLoopImm(nth(0, key))
	st2 := func() any { if numberp(lv) { return alTail(hi) }; return xaAirOptLoopGood("l.ge", alHead(lo), []any{alSym("imm-i"), 0}, alTail(hi), fx) }()
	if (numberp(lv) && (lv < 0)) {
		return nil
	} else if (numberp(hv) && numberp(nv)) {
		if (hv < nv) {
			return st2
		} else {
			return nil
		}
	} else if numberp(hv) {
		return xaAirOptLoopGood("l.gt", nth(0, key), alHead(hi), st2, fx)
	} else {
		return xaAirOptLoopGood("l.lt", alHead(hi), nth(0, key), st2, fx)
	}
}

// Dispatch terms of every group: returns the state or nil.
func xaAirOptLoopGconds(gs any, ep any, st any, fx any) any {
	if ((gs == nil) || (st == nil)) {
		return st
	} else {
		return xaAirOptLoopGconds(alTail(gs), ep, xaAirOptLoopGcond(alHead(gs), ep, st, fx), fx)
	}
}

// BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < 8c`, L' of xa-air-opt-loop-leff) by the first
// True when any check in `cks` has a constant positive length immediate `(i K)`.
// local
func xaAirOptLoopHasClenP(cks any) any {
	if (cks == nil) {
		return nil
	} else if numberp(xaAirOptLoopImm(nth(2, alHead(cks)))) {
		return true
	} else {
		return xaAirOptLoopHasClenP(alTail(cks))
	}
}

// True when a read-only loop (`wf` nil) merits a low short-trip cutoff (`mt = 2`): constant-length LUT checks
// where eliminating invariant string checks also unlocks LICM hoisting of the LUT decode chain.
// local
func xaAirOptLoopLowMtP(cks any, wf any, lp any, iv any, fx any) any {
	return alAnd((wf == nil), func() any { return xaAirOptLoopHasClenP(cks) })
}

// Emit pure unsigned remainder `rd mod c` (`c > 1`, non-power-of-two) via Granlund-Montgomery `l.umulh`+shifts so
// exact strided BCE works on every function regardless of whether its effect set carries `div`.
// local
func xaAirOptLoopSemitUrem(st any, rd any, c int64, fx any) any {
	lp := xaAirOptCeilLog2Pair(c, 2, 1)
	l := alHead(lp)
	pL := alTail(lp)
	s := alWrap((l - 1))
	pS := alDiv(pL, 2)
	w64 := alBigInt("18446744073709551616")
	p64s := (w64 * pS)
	r2 := (c - alMod(p64s, c))
	nworst := ((w64 - 1) - alMod(w64, c))
	q := func() any {
		if ((nworst * r2) < p64s) {
			t1 := xaAirOptLoopSemit(
				st,
				"lv_um",
				"i64",
				"l.umulh",
				[]any{rd, []any{alSym("imm-i"), (alDiv(p64s, c) + 1)}},
				fx,
			)
			return xaAirOptLoopSemit(
				alTail(t1),
				"lv_uq",
				"i64",
				"l.shr",
				[]any{alHead(t1), []any{alSym("imm-i"), s}},
				fx,
			)
		} else {
			m1 := (alDiv((w64 * (pL - c)), c) + 1)
			t1 := xaAirOptLoopSemit(st, "lv_um", "i64", "l.umulh", []any{rd, []any{alSym("imm-i"), m1}}, fx)
			t2 := xaAirOptLoopSemit(alTail(t1), "lv_ud", "i64", "l.sub", []any{rd, alHead(t1)}, fx)
			t3 := xaAirOptLoopSemit(
				alTail(t2),
				"lv_uh",
				"i64",
				"l.shr",
				[]any{alHead(t2), []any{alSym("imm-i"), 1}},
				fx,
			)
			t4 := xaAirOptLoopSemit(alTail(t3), "lv_ua", "i64", "l.add", []any{alHead(t1), alHead(t3)}, fx)
			return xaAirOptLoopSemit(
				alTail(t4),
				"lv_uq",
				"i64",
				"l.shr",
				[]any{alHead(t4), []any{alSym("imm-i"), s}},
				fx,
			)
		}
	}()
	qd := xaAirOptLoopSemit(
		alTail(q),
		"lv_qd",
		"i64",
		"l.mul",
		[]any{alHead(q), []any{alSym("imm-i"), c}},
		fx,
	)
	return xaAirOptLoopSemit(alTail(qd), "lv_rm", "i64", "l.sub", []any{rd, alHead(qd)}, fx)
}

// BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < mt*c`, L' of xa-air-opt-loop-leff) by the first
// `k` instructions; the IV spans B0 to its last value below L', exactly `L' - 1 - ((L' - 1 - B0) mod c)` for any
// constant positive stride c (power-of-two via bitmask, non-power-of-two via pure Granlund-Montgomery `l.umulh`),
// else `L' - 1` (tagged: & -8). `ok` conjoins `B0 < L'`, `L' + c > L'`, `B0 >= 0` and `(L' - B0) & (c - 1) = 0` under
// an `l.ne`/`l.eq` guard (`k = 0`, `incl = nil`), every group test (xa-air-opt-loop-gcond) free of signed overflow,
// and the writable plan's probes (`wf`). Returns nil when a term cannot be materialized.
func xaAirOptLoopBceCond(cks any, fcks any, wf any, lp any, iv any, fx any, dk any) any {
	return xaAirOptLoopBceCondEx(cks, fcks, wf, lp, iv, fx, dk, true)
}

func xaAirOptLoopBceCondEx(cks any, fcks any, wf any, lp any, iv any, fx any, dk any, trapOk any) any {
	am := alVecRef(dk, 2)
	pval := alVecRef(iv, 2)
	c := alVecRef(iv, 5)
	b0 := xaAirOptLoopB0Lp(lp, iv, dk, xaAirOptLoopMs(alVecRef(dk, 3)), fx)
	ml := xaAirOptLoopMat(alVecRef(iv, 4), lp, fx, am, alTail(b0), 0)
	mt := func() any {
		if (xaListLen(cks) >= 4) {
			return 3
		} else if alTruthy(xaAirOptLoopLowMtP(cks, wf, lp, iv, fx)) {
			return 2
		} else {
			return 8
		}
	}()
	le := func() any { if (ml == nil) { return nil }; return xaAirOptLoopLeff(iv, alHead(ml), []any{nil, nil, alTail(ml)}, fx, nil) }()
	if ((le == nil) || alTruthy(xaAirOptLoopShortTripP(alHead(le), iv, fx, c, mt))) {
		return nil
	} else {
		lim := alHead(le)
		tc := xaAirOptLoopSemit(alTail(le), "lv_tc", "i64", "l.sub", []any{lim, alHead(b0)}, fx)
		sm := xaAirOptLoopSemit(
			alTail(tc),
			"lv_sm",
			"b1",
			"l.lt",
			[]any{alHead(tc), []any{alSym("imm-i"), alWrap((mt * c))}},
			fx,
		)
		k := xaListLen(alVecRef(alVecRef(alTail(sm), 2), 0))
		lc := xaAirOptLoopSemit(
			xaAirOptLoopGood(
				"l.lt",
				alHead(b0),
				lim,
				alTail(xaAirOptLoopLeff(iv, alHead(ml), alTail(sm), fx, true)),
				fx,
			),
			"lv_lc",
			"i64",
			"l.add",
			[]any{lim, []any{alSym("imm-i"), c}},
			fx,
		)
		s2 := xaAirOptLoopGood("l.gt", alHead(lc), lim, alTail(lc), fx)
		dv := func() any {
			if ((!(alTruthy(alVecRef(iv, 15)))) || (c == 1)) {
				return alCons(nil, s2)
			} else {
				return xaAirOptLoopSemit(
					s2,
					"lv_dv",
					"i64",
					"l.and",
					[]any{alHead(tc), []any{alSym("imm-i"), alWrap((c - 1))}},
					fx,
				)
			}
		}()
		s3b := func() any { if (alHead(dv) == nil) { return alTail(dv) }; return xaAirOptLoopGood("l.eq", alHead(dv), []any{alSym("imm-i"), 0}, alTail(dv), fx) }()
		s3 := func() any { if (alTruthy(alVecRef(iv, 15)) && (alVecRef(iv, 13) == nil) && (alVecRef(iv, 14) == 0)) { return xaAirOptLoopGood("l.ge", alHead(b0), []any{alSym("imm-i"), 0}, s3b, fx) }; return s3b }()
		limT0 := func() any {
			lv := xaAirOptLoopImm(lim)
			if numberp(lv) {
				return (alMod(lv, 8) == 0)
			} else {
				return xaAirOptTag0I64P(alVecRef(iv, 4), fx)
			}
		}()
		t0S8 := alAnd(
			pval,
			func() any {
				return alAnd(
					(c == 8),
					func() any {
						return alAnd(
							(!(alTruthy(alVecRef(iv, 13)))),
							func() any {
								return alAnd(
									(alVecRef(iv, 14) == 0),
									func() any {
										return alAnd(alEqual(alHead(b0), []any{alSym("imm-i"), 0}), func() any { return limT0 })
									},
								)
							},
						)
					},
				)
			},
		)
		lm1 := func() any { if alTruthy(t0S8) { return nil }; return xaAirOptLoopSemit(s3, "lv_lm1", "i64", "l.sub", []any{lim, []any{alSym("imm-i"), 1}}, fx) }()
		p2 := ((!alTruthy(t0S8)) && (c > 1) && ((c & alWrap((c - 1))) == 0))
		np2 := ((!alTruthy(t0S8)) &&
			(!alTruthy(p2)) &&
			(c > func() any { if alTruthy(pval) { return 8 }; return 1 }()))
		rd := func() any { if (alTruthy(p2) || alTruthy(np2)) { return xaAirOptLoopSemit(alTail(lm1), "lv_rd", "i64", "l.sub", []any{alHead(lm1), alHead(b0)}, fx) }; return lm1 }()
		rm := func() any {
			if alTruthy(p2) {
				return xaAirOptLoopSemit(
					alTail(rd),
					"lv_rm",
					"i64",
					"l.and",
					[]any{alHead(rd), []any{alSym("imm-i"), alWrap((c - 1))}},
					fx,
				)
			} else if alTruthy(np2) {
				return xaAirOptLoopSemitUrem(alTail(rd), alHead(rd), c, fx)
			} else {
				return rd
			}
		}()
		xhi := func() any {
			if alTruthy(t0S8) {
				return xaAirOptLoopSemit(s3, "lv_xh", "i64", "l.sub", []any{lim, []any{alSym("imm-i"), 8}}, fx)
			} else if (alTruthy(p2) || alTruthy(np2)) {
				return xaAirOptLoopSemit(alTail(rm), "lv_xh", "i64", "l.sub", []any{alHead(lm1), alHead(rm)}, fx)
			} else if alTruthy(pval) {
				return xaAirOptLoopSemit(
					alTail(lm1),
					"lv_xh",
					"i64",
					"l.and",
					[]any{alHead(lm1), []any{alSym("imm-i"), -8}},
					fx,
				)
			} else {
				return lm1
			}
		}()
		ulo := func() any {
			if alTruthy(pval) {
				return xaAirOptLoopSemit(
					alTail(xhi),
					"lv_ul",
					"i64",
					"l.sar",
					[]any{alHead(b0), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return alCons(alHead(b0), alTail(xhi))
			}
		}()
		uhi := func() any {
			if alTruthy(pval) {
				return xaAirOptLoopSemit(
					alTail(ulo),
					"lv_uh",
					"i64",
					"l.sar",
					[]any{alHead(xhi), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return alCons(alHead(xhi), alTail(ulo))
			}
		}()
		ep := []any{alHead(b0), alHead(xhi), alHead(ulo), alHead(uhi)}
		gs := xaAirOptLoopGroups(cks, lp, fx, am, alVecRef(alTail(uhi), 2), nil)
		st0 := func() any {
			if (gs == nil) {
				return nil
			} else {
				return xaAirOptLoopGconds(
					alHead(gs),
					ep,
					[]any{alVecRef(alTail(uhi), 0), alVecRef(alTail(uhi), 1), alTail(gs)},
					fx,
				)
			}
		}()
		st1 := func() any { if (st0 == nil) { return nil }; return xaAirOptLoopFfiConds(fcks, lp, iv, fx, am, ep, st0, map[any]any{}) }()
		st := func() any { if (st1 == nil) { return nil }; return xaAirOptLoopNobad(st1, fx) }()
		wc := func() any {
			if (st == nil) {
				return nil
			} else if (wf == nil) {
				return alCons(alVecRef(st, 0), alVecRef(st, 2))
			} else {
				return xaAirOptLoopWfConds(wf, am, alVecRef(st, 2), alVecRef(st, 0), fx)
			}
		}()
		ok := func() any { if (wc == nil) { return nil }; return xaAirOptLoopAll(alHead(wc), alTail(wc), fx) }()
		if (ok == nil) {
			return nil
		} else {
			return []any{alHead(ok), alHead(sm), k, alTail(ok)}
		}
	}
}

// The first `k` elements of `xs` and the rest: (head . tail).
func xaAirOptLoopSplit(xs any, k int64, acc any) any {
	if ((xs == nil) || (k <= 0)) {
		return alCons(reverse(acc), xs)
	} else {
		return xaAirOptLoopSplit(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// Names of the values defined in the blocks `bids` (parameters and instruction destinations) as a set.
func xaAirOptLoopDefs(bids any, blocks any, m any) any {
	if (bids == nil) {
		return m
	} else {
		blk := alVecRef(blocks, alHead(bids))
		return xaAirOptLoopDefs(
			alTail(bids),
			blocks,
			xaAirOptLoopDsetInsts(
				xaAirBlkInsts(blk),
				0,
				alLen(xaAirBlkInsts(blk)),
				xaAirOptLoopDset(xaAirBlkParams(blk), m),
			),
		)
	}
}

// Adds the destination names of insts[i..n) to a set.
func xaAirOptLoopDsetInsts(insts any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirOptLoopDsetInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaAirOptLoopDset(xaAirInstDsts(alVecRef(insts, i)), m),
		)
	}
}

// Adds the names of parameters or destinations to a set.
func xaAirOptLoopDset(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaAirOptLoopDset(alTail(ds), alPut(m, nth(0, alHead(ds)), true))
	}
}

// Adds to `acc` (a set) the names of `defs` read by the operands, edge arguments or `len-of` facts in `ops`.
func xaAirOptLoopUsesOps(ops any, defs any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		a := alHead(ops)
		if alTruthy(xaAirOptLoopRefP(a)) {
			return xaAirOptLoopUsesOps(append(nth(2, a), alTail(ops)), defs, acc)
		} else if (pairp(a) && alEq(alHead(a), alSym("sw-arm"))) {
			return xaAirOptLoopUsesOps(alCons(nth(2, a), alTail(ops)), defs, acc)
		} else if (alTruthy(xaAirOptLicmVarP(a)) && alHas(defs, nth(1, a))) {
			return xaAirOptLoopUsesOps(alTail(ops), defs, alPut(acc, nth(1, a), true))
		} else if (pairp(a) && alEqual(alStr(alHead(a)), "len-of") && pairp(alTail(a)) && alHas(defs, nth(1, a))) {
			return xaAirOptLoopUsesOps(alTail(ops), defs, alPut(acc, nth(1, a), true))
		} else {
			return xaAirOptLoopUsesOps(alTail(ops), defs, acc)
		}
	}
}

// Adds the uses of `defs` by insts[i..n) to a set.
func xaAirOptLoopUsesInsts(insts any, i int64, n int64, defs any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		return xaAirOptLoopUsesInsts(
			insts,
			alWrap((i + 1)),
			n,
			defs,
			xaAirOptLoopUsesOps(
				xaAirInstFacts(ins),
				defs,
				xaAirOptLoopUsesOps(xaAirInstArgs(ins), defs, acc),
			),
		)
	}
}

// Set of loop-defined names used by blocks outside the loop body (blocks b..nb-1).
func xaAirOptLoopOutUses(blocks any, b int64, nb int64, body any, defs any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		acc1 := func() any {
			if alHas(body, b) {
				return acc
			} else {
				return xaAirOptLoopUsesOps(
					func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }(),
					defs,
					xaAirOptLoopUsesInsts(
						xaAirBlkInsts(blk),
						0,
						alLen(xaAirBlkInsts(blk)),
						defs,
						xaAirOptLoopUsesParams(xaAirBlkParams(blk), defs, acc),
					),
				)
			}
		}()
		return xaAirOptLoopOutUses(blocks, alWrap((b + 1)), nb, body, defs, acc1)
	}
}

// Adds the uses of `defs` by the `len-of` facts of block parameters to a set.
func xaAirOptLoopUsesParams(ps any, defs any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaAirOptLoopUsesParams(
			alTail(ps),
			defs,
			func() any { if pairp(alTail(alTail(alHead(ps)))) { return xaAirOptLoopUsesOps(nth(2, alHead(ps)), defs, acc) }; return acc }(),
		)
	}
}

// Exit parameters for the loop values `us` used after the loop: returns (params subst taken) with fresh names, the
// values' types and their facts minus `len-of`.
func xaAirOptLoopExitParams(us any, fx any, taken any, ps any, subst any) any {
	if (us == nil) {
		return []any{reverse(ps), subst, taken}
	} else {
		u := alHead(us)
		nn := xaAirOptLicmFresh(u, "_lx", 0, alVecRef(fx, 2), taken)
		fs := xaAirOptLoopLocalFacts(xaAirOptLicmFactsOf(u, alVecRef(fx, 2)), nil)
		return xaAirOptLoopExitParams(
			alTail(us),
			fx,
			alPut(taken, nn, true),
			alCons([]any{nn, xaAirOptLicmTypeOf(u, alVecRef(fx, 2)), fs}, ps),
			alPut(subst, u, []any{alSym("var"), nn}),
		)
	}
}

// Rewrites every block outside the loop body through `subst`, into the replacement map.
func xaAirOptLoopSubstOut(blocks any, b int64, nb int64, body any, subst any, rm any) any {
	if (b >= nb) {
		return rm
	} else {
		blk := func() any { if alHas(rm, b) { return alGet(rm, b) }; return alVecRef(blocks, b) }()
		one := xaAirOptApplySubstBlks([]any{blk}, 0, 1, subst, nil)
		return xaAirOptLoopSubstOut(
			blocks,
			alWrap((b + 1)),
			nb,
			body,
			subst,
			func() any { if alHas(body, b) { return rm }; return alPut(rm, b, alVecRef(one, 0)) }(),
		)
	}
}

// Exit SSA repair for versioning region `rg` = (set . ids): loop values used outside it become new parameters of
// dedicated exit blocks entered only from `rg` (single guard-only exit fast path, or disjoint multi-exit LCSSA).
// Returns (replacements . taken), or 'no when exits share outside blocks or have outside predecessors.
func xaAirOptLoopLcssa(lp any, iv any, fx any, rg any, taken any, multiOk any) any {
	blocks := alVecRef(fx, 0)
	h := alVecRef(iv, 12)
	defs := xaAirOptLoopDefs(alTail(rg), blocks, map[any]any{})
	us := mapKeys(xaAirOptLoopOutUses(blocks, 0, alLen(blocks), alHead(rg), defs, map[any]any{}))
	en := nth(1, alVecRef(iv, 7))
	ei := alGet(alVecRef(fx, 1), en)
	eps := alGet(alVecRef(fx, 3), ei)
	if (us == nil) {
		return alCons(map[any]any{}, taken)
	} else if (pairp(eps) &&
		(alTail(eps) == nil) &&
		(alHead(eps) == h) &&
		alTruthy(xaAirOptLoopShutP(alTail(rg), h, alHead(rg), blocks, alVecRef(fx, 1), defs)) &&
		alTruthy(xaAirOptLoopAllInP(us, h, lp, fx))) {
		ep := xaAirOptLoopExitParams(us, fx, taken, nil, map[any]any{})
		eblk := alVecRef(blocks, ei)
		rm0 := xaAirOptLoopSubstOut(blocks, 0, alLen(blocks), alHead(rg), nth(1, ep), map[any]any{})
		e2 := alGet(rm0, ei)
		hblk := alVecRef(blocks, h)
		return alCons(alPut(alPut(rm0, ei, xaAirMkBlk(
			xaAirBlkId(eblk),
			en,
			append(xaAirBlkParams(eblk), nth(0, ep)),
			xaAirBlkInsts(e2),
			xaAirBlkTerm(e2),
			xaAirBlkAttrs(eblk),
		)), h, xaAirOptLoopRetarget(hblk, map[any]any{}, en, xaAirOptLoopNameVars(us, nil))), nth(2, ep))
	} else if alTruthy(multiOk) {
		return xaAirOptLoopLcssaMulti(lp, fx, rg, defs, taken)
	} else {
		return alSym("no")
	}
}

// True when block `s` outside `rg-set` is a pure zero-use trap sink (no successors and uses no def of `defs`).
// local
func xaAirOptLoopZtrapP(s int64, rgSet any, blocks any, defs any) any {
	return ((xaAirOptLoopBlkRefs(alVecRef(blocks, s)) == nil) &&
		(alLen(xaAirOptLoopOutUses(blocks, s, alWrap((s + 1)), rgSet, defs, map[any]any{})) == 0))
}

// Collect non-ztrap exit targets `(exit-id . pred-id)` from refs `refs` of region block `b`.
// local
func xaAirOptLoopExitsRefs(refs any, b int64, rgSet any, blocks any, blkidx any, defs any, seen any, acc any) any {
	if (refs == nil) {
		return alCons(seen, acc)
	} else {
		s := alGet(blkidx, nth(1, alHead(refs)))
		if ((!numberp(s)) ||
			alHas(rgSet, s) ||
			alHas(seen, s) ||
			alTruthy(xaAirOptLoopZtrapP(s, rgSet, blocks, defs))) {
			return xaAirOptLoopExitsRefs(alTail(refs), b, rgSet, blocks, blkidx, defs, seen, acc)
		} else {
			return xaAirOptLoopExitsRefs(
				alTail(refs),
				b,
				rgSet,
				blocks,
				blkidx,
				defs,
				alPut(seen, s, true),
				alCons(alCons(s, b), acc),
			)
		}
	}
}

// Collect all unique non-ztrap outside exit blocks `(exit-id . pred-id)` leaving region `bids`.
// local
func xaAirOptLoopExitsBlks(bids any, rgSet any, blocks any, blkidx any, defs any, seen any, acc any) any {
	if (bids == nil) {
		return reverse(acc)
	} else {
		b := alHead(bids)
		r := xaAirOptLoopExitsRefs(
			xaAirOptLoopBlkRefs(alVecRef(blocks, b)),
			b,
			rgSet,
			blocks,
			blkidx,
			defs,
			seen,
			acc,
		)
		return xaAirOptLoopExitsBlks(alTail(bids), rgSet, blocks, blkidx, defs, alHead(r), alTail(r))
	}
}

// BFS outside `rg-set` starting from `wl` (skipping ztraps), returning reachable block set or `'fail` if any block is in `used`.
// local
func xaAirOptLoopExitReach(wl any, rgSet any, blocks any, blkidx any, defs any, used any, acc any) any {
	if (wl == nil) {
		return acc
	} else {
		b := alHead(wl)
		if ((!numberp(b)) ||
			alHas(rgSet, b) ||
			alHas(acc, b) ||
			alTruthy(xaAirOptLoopZtrapP(b, rgSet, blocks, defs))) {
			return xaAirOptLoopExitReach(alTail(wl), rgSet, blocks, blkidx, defs, used, acc)
		} else if alHas(used, b) {
			return alSym("fail")
		} else {
			nw := xaAirOptLoopRefIds(xaAirOptLoopBlkRefs(alVecRef(blocks, b)), blkidx, alTail(wl))
			return xaAirOptLoopExitReach(nw, rgSet, blocks, blkidx, defs, used, alPut(acc, b, true))
		}
	}
}

// Collect region `defs` used in blocks listed in `bids`.
// local
func xaAirOptLoopUsesInBids(bids any, blocks any, rgSet any, defs any, acc any) any {
	if (bids == nil) {
		return acc
	} else {
		b := alHead(bids)
		return xaAirOptLoopUsesInBids(
			alTail(bids),
			blocks,
			rgSet,
			defs,
			xaAirOptLoopOutUses(blocks, b, alWrap((b + 1)), rgSet, defs, acc),
		)
	}
}

// Substitute `subst` into every block in `bids` (starting from current replacement in `rm` or `blocks`).
// local
func xaAirOptLoopSubstBids(bids any, blocks any, subst any, rm any) any {
	if (bids == nil) {
		return rm
	} else {
		b := alHead(bids)
		blk := func() any { if alHas(rm, b) { return alGet(rm, b) }; return alVecRef(blocks, b) }()
		one := xaAirOptApplySubstBlks([]any{blk}, 0, 1, subst, nil)
		return xaAirOptLoopSubstBids(alTail(bids), blocks, subst, alPut(rm, b, alVecRef(one, 0)))
	}
}

// Verify no block outside `rg-set` and outside `covered` reads any value in `defs`.
// local
func xaAirOptLoopUncoveredCleanP(blocks any, b int64, nb int64, rgSet any, covered any, defs any) any {
	if (b >= nb) {
		return true
	} else if (alHas(rgSet, b) || alHas(covered, b)) {
		return xaAirOptLoopUncoveredCleanP(blocks, alWrap((b + 1)), nb, rgSet, covered, defs)
	} else if (alLen(xaAirOptLoopOutUses(blocks, b, alWrap((b + 1)), rgSet, defs, map[any]any{})) > 0) {
		return nil
	} else {
		return xaAirOptLoopUncoveredCleanP(blocks, alWrap((b + 1)), nb, rgSet, covered, defs)
	}
}

// Repair all dedicated exits in `exits` (`((ei . pi) ...)`), accumulating `(rm . taken)` or returning `'no`.
// local
func xaAirOptLoopLcssaMultiStep(exits any, lp any, fx any, rgSet any, defs any, covered any, rm any, taken any) any {
	if (exits == nil) {
		if alTruthy(xaAirOptLoopUncoveredCleanP(alVecRef(fx, 0), 0, alLen(alVecRef(fx, 0)), rgSet, covered, defs)) {
			return alCons(rm, taken)
		} else {
			return alSym("no")
		}
	} else {
		blocks := alVecRef(fx, 0)
		ei := alHead(alHead(exits))
		pi := alTail(alHead(exits))
		eps := alGet(alVecRef(fx, 3), ei)
		if (!(pairp(eps) && (alTail(eps) == nil) && (alHead(eps) == pi) && alHas(rgSet, pi))) {
			return alSym("no")
		} else {
			reach := xaAirOptLoopExitReach([]any{ei}, rgSet, blocks, alVecRef(fx, 1), defs, covered, map[any]any{})
			if alEq(reach, alSym("fail")) {
				return alSym("no")
			} else {
				rbids := mapKeys(reach)
				cov2 := xaAirOptLoopPutAll(rbids, covered)
				us := mapKeys(xaAirOptLoopUsesInBids(rbids, blocks, rgSet, defs, map[any]any{}))
				if (us == nil) {
					return xaAirOptLoopLcssaMultiStep(alTail(exits), lp, fx, rgSet, defs, cov2, rm, taken)
				} else if (!(alTruthy(xaAirOptLoopAllInP(us, pi, lp, fx)))) {
					return alSym("no")
				} else {
					ep := xaAirOptLoopExitParams(us, fx, taken, nil, map[any]any{})
					rm1 := xaAirOptLoopSubstBids(rbids, blocks, nth(1, ep), rm)
					e2 := alGet(rm1, ei)
					en := xaAirBlkName(e2)
					pblk := func() any { if alHas(rm1, pi) { return alGet(rm1, pi) }; return alVecRef(blocks, pi) }()
					rm2 := alPut(alPut(rm1, ei, xaAirMkBlk(
						xaAirBlkId(e2),
						en,
						append(xaAirBlkParams(e2), nth(0, ep)),
						xaAirBlkInsts(e2),
						xaAirBlkTerm(e2),
						xaAirBlkAttrs(e2),
					)), pi, xaAirOptLoopRetarget(pblk, map[any]any{}, en, xaAirOptLoopNameVars(us, nil)))
					return xaAirOptLoopLcssaMultiStep(alTail(exits), lp, fx, rgSet, defs, cov2, rm2, nth(2, ep))
				}
			}
		}
	}
}

// Add all keys in `ks` to set `m`.
// local
func xaAirOptLoopPutAll(ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirOptLoopPutAll(alTail(ks), alPut(m, alHead(ks), true))
	}
}

// Multi-exit LCSSA driver for loops with multiple dedicated single-pred exits (e.g. early-exit search loops).
// local
func xaAirOptLoopLcssaMulti(lp any, fx any, rg any, defs any, taken any) any {
	exits := xaAirOptLoopExitsBlks(
		alTail(rg),
		alHead(rg),
		alVecRef(fx, 0),
		alVecRef(fx, 1),
		defs,
		map[any]any{},
		nil,
	)
	if (exits == nil) {
		return alSym("no")
	} else {
		return xaAirOptLoopLcssaMultiStep(exits, lp, fx, alHead(rg), defs, map[any]any{}, map[any]any{}, taken)
	}
}

// True when every successor of the region blocks `bids` but the guard block `g` lies in the region `set` or is a
// terminal block reading no region value `defs` (a shared trap, which both copies may then enter).
func xaAirOptLoopShutP(bids any, g int64, set any, blocks any, blkidx any, defs any) any {
	if (bids == nil) {
		return true
	} else if ((alHead(bids) == g) ||
		alTruthy(xaAirOptLoopShutRefsP(
			xaAirOptLoopBlkRefs(alVecRef(blocks, alHead(bids))),
			set,
			blocks,
			blkidx,
			defs,
		))) {
		return xaAirOptLoopShutP(alTail(bids), g, set, blocks, blkidx, defs)
	} else {
		return nil
	}
}

// Successor test of xa-air-opt-loop-shut-p over the block references `refs`.
func xaAirOptLoopShutRefsP(refs any, set any, blocks any, blkidx any, defs any) any {
	s := func() any { if (refs == nil) { return nil }; return alGet(blkidx, nth(1, alHead(refs))) }()
	if (refs == nil) {
		return true
	} else if (alHas(set, s) ||
		(numberp(s) &&
			(xaAirOptLoopBlkRefs(alVecRef(blocks, s)) == nil) &&
			(alLen(xaAirOptLoopOutUses(blocks, s, alWrap((s + 1)), set, defs, map[any]any{})) == 0))) {
		return xaAirOptLoopShutRefsP(alTail(refs), set, blocks, blkidx, defs)
	} else {
		return nil
	}
}

// Variable operands of a name list.
func xaAirOptLoopNameVars(ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopNameVars(alTail(ns), alCons([]any{alSym("var"), alHead(ns)}, acc))
	}
}

// True when every name is defined in a body block of loop `lp` that dominates block `g`.
func xaAirOptLoopAllInP(ns any, g any, lp any, fx any) any {
	d := func() any { if (ns == nil) { return nil }; return xaAirOptLoopDblk(alHead(ns), fx) }()
	if (ns == nil) {
		return true
	} else if (numberp(d) && alHas(alVecRef(lp, 1), d) && alTruthy(xaAirVDomP(d, g, alVecRef(fx, 5)))) {
		return xaAirOptLoopAllInP(alTail(ns), g, lp, fx)
	} else {
		return nil
	}
}

// Turns, in the cloned blocks, the terminator of the clone of each block id in `bids` from `br c A B` into a jump
// along arm `arm` (1 = true arm, 2 = false arm).
func xaAirOptLoopForce(cblks any, bids any, blocks any, bmap any, arm any) any {
	if (bids == nil) {
		return cblks
	} else {
		cn := alGet(bmap, xaAirBlkName(alVecRef(blocks, alHead(bids))))
		cb := xaAirOptLoopFindNamed(cblks, cn)
		term := xaAirBlkTerm(cb)
		brP := ((!(term == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"))
		return xaAirOptLoopForce(
			func() any {
				if alTruthy(brP) {
					return xaAirOptLoopReplaceNamed(
						cblks,
						cn,
						xaAirOptLoopWith(cb, xaAirBlkInsts(cb), xaAirOptLoopJump(nth(arm, xaAirTermArgs(term)))),
						nil,
					)
				} else {
					return cblks
				}
			}(),
			alTail(bids),
			blocks,
			bmap,
			arm,
		)
	}
}

// Block ids of a check list.
func xaAirOptLoopCkBids(cks any, acc any) any {
	if (cks == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopCkBids(alTail(cks), alCons(nth(0, alHead(cks)), acc))
	}
}

// Loop BCE versioning of one canonical loop with at least one bounds check.
func xaAirOptLoopBce(fn any, fx any, lp any, iv any) any {
	return xaAirOptLoopBceN(fn, fx, lp, iv, 1)
}

// Loop BCE/FFI versioning of one canonical loop with at least `mn` bounds or FFI guards: returns (new-fn . header-names)
// or nil. When every inline setter of the loop qualifies (xa-air-opt-loop-wf-plan), the dispatch also proves their
// containers writable and the clone drops their sandbox and ownership checks with the bounds and FFI checks.
func xaAirOptLoopBceN(fn any, fx any, lp any, iv any, mn int64) any {
	cks := xaAirOptLoopChecks(alVecRef(lp, 2), lp, iv, fx, nil)
	fcks := xaAirOptLoopFfiChecks(alVecRef(lp, 2), lp, iv, fx, nil)
	if (alWrap((xaListLen(cks) + xaListLen(fcks))) < mn) {
		return nil
	} else {
		rg := xaAirOptLoopRegion(lp, fx)
		multiOk := alOr(
			(xaListLen(cks) >= 2),
			func() any {
				return alOr((xaListLen(fcks) >= 2), func() any { return xaAirOptLoopHasClenP(cks) })
			},
		)
		lc := xaAirOptLoopLcssa(lp, iv, fx, rg, map[any]any{}, multiOk)
		if alEq(lc, alSym("no")) {
			return nil
		} else {
			wf := xaAirOptLoopWfPlan(fx, lp, iv, cks, fcks)
			dk := xaAirOptLoopDisp(lp, fx, alTail(lc))
			cr := xaAirOptLoopBceCondEx(cks, fcks, wf, lp, iv, fx, dk, true)
			if (cr == nil) {
				return nil
			} else {
				return xaAirOptLoopBceApply(fn, fx, lp, iv, cks, fcks, alHead(lc), dk, cr, alTail(rg), wf)
			}
		}
	}
}

// Versioned region (set . ids): every block the header dominates when that subtree is small (its values are used
// nowhere else, so cloning it needs no SSA repair), else the loop body plus the terminal exits entered only from it.
func xaAirOptLoopRegion(lp any, fx any) any {
	dt := xaAirOptLoopDomtree(alVecRef(fx, 4), alVecRef(lp, 0), fx, map[any]any{}, nil, 0)
	if pairp(dt) {
		return dt
	} else {
		return xaAirOptLoopSinks(alVecRef(lp, 2), lp, fx, alVecRef(lp, 1), reverse(alVecRef(lp, 2)))
	}
}

// Blocks of `rpo` dominated by `h` as (set . ids), or nil above 40 blocks or 400 instructions.
func xaAirOptLoopDomtree(rpo any, h any, fx any, set any, rev any, ni int64) any {
	if ((xaListLen(rev) > 40) || (ni > 400)) {
		return nil
	} else if (rpo == nil) {
		return alCons(set, reverse(rev))
	} else if alTruthy(xaAirVDomP(h, alHead(rpo), alVecRef(fx, 5))) {
		return xaAirOptLoopDomtree(
			alTail(rpo),
			h,
			fx,
			alPut(set, alHead(rpo), true),
			alCons(alHead(rpo), rev),
			alWrap((ni + alLen(xaAirBlkInsts(alVecRef(alVecRef(fx, 0), alHead(rpo)))))),
		)
	} else {
		return xaAirOptLoopDomtree(alTail(rpo), h, fx, set, rev, ni)
	}
}

// Tail-recursive scan of xa-air-opt-loop-region over the body ids.
func xaAirOptLoopSinks(bids any, lp any, fx any, set any, rev any) any {
	if (bids == nil) {
		return alCons(set, reverse(rev))
	} else {
		r := xaAirOptLoopSinksRefs(
			xaAirOptLoopBlkRefs(alVecRef(alVecRef(fx, 0), alHead(bids))),
			lp,
			fx,
			set,
			rev,
		)
		return xaAirOptLoopSinks(alTail(bids), lp, fx, alHead(r), alTail(r))
	}
}

// Adds the terminal targets among `refs` whose predecessors all lie in the body to the region: returns (set . ids-rev).
// A sink also reached from outside the body would stay reachable from the clone through that path.
func xaAirOptLoopSinksRefs(refs any, lp any, fx any, set any, rev any) any {
	if (refs == nil) {
		return alCons(set, rev)
	} else {
		s := alGet(alVecRef(fx, 1), nth(1, alHead(refs)))
		if (numberp(s) &&
			(!(alHas(set, s))) &&
			(xaListLen(rev) < 160) &&
			(xaAirOptLoopBlkRefs(alVecRef(alVecRef(fx, 0), s)) == nil) &&
			alTruthy(xaAirOptLoopAllInSetP(alGet(alVecRef(fx, 3), s), alVecRef(lp, 1)))) {
			return xaAirOptLoopSinksRefs(alTail(refs), lp, fx, alPut(set, s, true), alCons(s, rev))
		} else {
			return xaAirOptLoopSinksRefs(alTail(refs), lp, fx, set, rev)
		}
	}
}

// True when every id of a list is in the set.
func xaAirOptLoopAllInSetP(ids any, set any) any {
	if (ids == nil) {
		return true
	} else if alHas(set, alHead(ids)) {
		return xaAirOptLoopAllInSetP(alTail(ids), set)
	} else {
		return nil
	}
}

// Rewriting half of xa-air-opt-loop-bce: clones the loop (after the exit repair `rm`), forces the checks, the IV
// overflow branches and the planned setter sites (`wf`) of the clone, and routes the preheader through the dispatch:
// its first block sends short trips to the original loop, its second block (marked `lv-wdisp` under a writable plan,
// for the ACR revocation xa-air-opt-loop-unforce-fn) picks the clone when every term `cr` holds.
// Inside a BCE fast clone whose tagged fixnum IV `ivp` has proven no-overflow `iv + c` (`lim + c > lim` in dispatch),
// emit `(= (iv_sar0 i64) (l.sar iv_x 3))` in cloned header `fh` and rewrite every `(l.sar (l.add y (i 8*K)) 3)`
// (where `y` is `iv_x` or `(l.val.bits ivp)` and `0 < 8*K <= c`) to `(l.add iv_sar0 (i K))`, unlocking `l.loadx`/`l.storex`
// immediate displacement folding in `xa-air-opt-l-idx-disp-fn`.
// local
func xaAirOptLoopIvSarCollect(blks any, ivp any, ivx any, c int64, bitsM any, addM any) any {
	if (blks == nil) {
		return alCons(bitsM, addM)
	} else {
		insts := xaAirBlkInsts(alHead(blks))
		r := xaAirOptLoopIvSarCinsts(insts, 0, alLen(insts), ivp, ivx, c, bitsM, addM)
		return xaAirOptLoopIvSarCollect(alTail(blks), ivp, ivx, c, alHead(r), alTail(r))
	}
}

// local
func xaAirOptLoopIvSarCinsts(insts []any, i int64, n int64, ivp any, ivx any, c int64, bitsM any, addM any) any {
	if (i >= n) {
		return alCons(bitsM, addM)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(d0 == nil)) &&
			alEqual(op, "l.val.bits") &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), ivp)) {
			return xaAirOptLoopIvSarCinsts(insts, alWrap((i + 1)), n, ivp, ivx, c, alPut(bitsM, d0, true), addM)
		} else if ((!(d0 == nil)) &&
			alEqual(op, "l.add") &&
			pairp(as) &&
			pairp(alTail(as)) &&
			(alTail(alTail(as)) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(func() any {
				vn := xaAirVOpArg1(nth(0, as))
				m := xaAirVOpArg1(nth(1, as))
				return alAnd(
					(alEqual(vn, ivx) || alHas(bitsM, vn)),
					func() any {
						return alAnd(
							numberp(m),
							func() any {
								return alAnd(
									(!f64p(m)),
									func() any {
										return alAnd(xaAirLFixnumFits(m), func() any { return ((m > 0) && (m <= c) && ((m & 7) == 0)) })
									},
								)
							},
						)
					},
				)
			}())) {
			return xaAirOptLoopIvSarCinsts(
				insts,
				alWrap((i + 1)),
				n,
				ivp,
				ivx,
				c,
				bitsM,
				alPut(addM, d0, alShr(xaAirVOpArg1(nth(1, as)), 3)),
			)
		} else {
			return xaAirOptLoopIvSarCinsts(insts, alWrap((i + 1)), n, ivp, ivx, c, bitsM, addM)
		}
	}
}

// local
func xaAirOptLoopIvSarRwInsts(insts []any, i int64, n int64, ivx any, sar0 any, bitsM any, addM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		ok := (alEqual(op, "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
			pairp(as) &&
			pairp(alTail(as)) &&
			(alTail(alTail(as)) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3))
		sn := func() any { if alTruthy(ok) { return xaAirVOpArg1(nth(0, as)) }; return nil }()
		k := func() any {
			if (!alTruthy(ok)) {
				return nil
			} else if alHas(addM, sn) {
				return alGet(addM, sn)
			} else if (alEqual(sn, ivx) || alHas(bitsM, sn)) {
				return 0
			} else {
				return nil
			}
		}()
		nins := func() any {
			if (k == nil) {
				return ins
			} else {
				return xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("var"), sar0}, []any{alSym("imm-i"), k}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			}
		}()
		chg1 := alOr(chg, func() any { return (!(k == nil)) })
		return xaAirOptLoopIvSarRwInsts(
			insts,
			alWrap((i + 1)),
			n,
			ivx,
			sar0,
			bitsM,
			addM,
			func() any {
				if alTruthy(chg) {
					return alCons(nins, acc)
				} else if (!(k == nil)) {
					return alCons(nins, xaAirOptGvnPrefix(insts, 0, i, nil))
				} else {
					return nil
				}
			}(),
			chg1,
		)
	}
}

// Rewrite `(l.sar ... 3)` only in cloned blocks strictly dominated by the loop guard's continuing arm (`ok-blks`),
// never in `fh`, pre-guard spine blocks, or loop-termination exit blocks where `iv >= lim` can wrap `iv + 8*K`.
// local
func xaAirOptLoopIvSarRwBlks(blks any, fh any, okBlks any, ivx any, sar0 any, bitsM any, addM any, acc any, chg any) any {
	if (blks == nil) {
		return alCons(reverse(acc), chg)
	} else {
		blk := alHead(blks)
		bn := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		if (alEqual(bn, fh) || (!(alHas(okBlks, bn)))) {
			return xaAirOptLoopIvSarRwBlks(alTail(blks), fh, okBlks, ivx, sar0, bitsM, addM, alCons(blk, acc), chg)
		} else {
			r := xaAirOptLoopIvSarRwInsts(insts, 0, alLen(insts), ivx, sar0, bitsM, addM, nil, nil)
			nblk := func() any {
				if alTruthy(alTail(r)) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						bn,
						xaAirBlkParams(blk),
						alHead(r),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				} else {
					return blk
				}
			}()
			return xaAirOptLoopIvSarRwBlks(
				alTail(blks),
				fh,
				okBlks,
				ivx,
				sar0,
				bitsM,
				addM,
				alCons(nblk, acc),
				alOr(chg, func() any { return alTail(r) }),
			)
		}
	}
}

// Cloned block names whose original block in `rids` is dominated by the loop guard's continuing arm `ti`.
// local
func xaAirOptLoopIvSarOkBlks(rids any, ti any, blocks any, idom any, bmap any, acc any) any {
	if (rids == nil) {
		return acc
	} else {
		b := alHead(rids)
		cn := func() any { if alTruthy(xaAirVDomP(ti, b, idom)) { return alGet(bmap, xaAirBlkName(alVecRef(blocks, b))) }; return nil }()
		return xaAirOptLoopIvSarOkBlks(
			alTail(rids),
			ti,
			blocks,
			idom,
			bmap,
			func() any { if (cn == nil) { return acc }; return alPut(acc, cn, true) }(),
		)
	}
}

// local
func xaAirOptLoopIvSarInsHdr(blks any, fh any, ivx any, sar0 any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(blks)
		if (!(alEqual(xaAirBlkName(blk), fh))) {
			return xaAirOptLoopIvSarInsHdr(alTail(blks), fh, ivx, sar0, alCons(blk, acc))
		} else {
			insts := xaAirBlkInsts(blk)
			sins := xaAirMkInst(
				[]any{[]any{sar0, "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), ivx}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			ninsts := xaAirListToVec(reverse(alCons(sins, xaAirOptGvnPrefix(insts, 0, alLen(insts), nil))))
			nblk := xaAirMkBlk(
				xaAirBlkId(blk),
				fh,
				xaAirBlkParams(blk),
				ninsts,
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			)
			return xaAirOptLoopIvSarInsHdr(alTail(blks), fh, ivx, sar0, alCons(nblk, acc))
		}
	}
}

// Locate block named `nm` in list `blks`, else nil.
// local
func xaAirOptLoopFindBlk(blks any, nm any) any {
	if (blks == nil) {
		return nil
	} else if alEqual(xaAirBlkName(alHead(blks)), nm) {
		return alHead(blks)
	} else {
		return xaAirOptLoopFindBlk(alTail(blks), nm)
	}
}

// Locate the first `(= (dst i64) (l.val.bits ivp))` destination name in `insts[i..n)`, else nil.
func xaAirOptLoopFindIvx(insts []any, i int64, n int64, ivp any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), ivp)) {
			return xaAirVDstName(alHead(ds))
		} else {
			return xaAirOptLoopFindIvx(insts, alWrap((i + 1)), n, ivp)
		}
	}
}

// local
func xaAirOptLoopFoldIvSar(cblks any, fh any, iv any, fn any, fx any, rids any, bmap any, taken any) any {
	pval := alVecRef(iv, 2)
	c := alVecRef(iv, 5)
	pidx := alVecRef(iv, 0)
	ti := alGet(alVecRef(fx, 1), nth(1, alVecRef(iv, 6)))
	fblk := func() any { if (alTruthy(pval) && (c > 8) && numberp(ti)) { return xaAirOptLoopFindBlk(cblks, fh) }; return nil }()
	fps := func() any { if (fblk == nil) { return nil }; return xaAirBlkParams(fblk) }()
	ivp := func() any { if (pairp(fps) && (pidx >= 0) && (pidx < xaListLen(fps))) { return xaAirVDstName(nth(pidx, fps)) }; return nil }()
	ivx := func() any {
		if (ivp == nil) {
			return nil
		} else {
			fi := xaAirBlkInsts(fblk)
			return xaAirOptLoopFindIvx(fi, 0, alLen(fi), ivp)
		}
	}()
	if ((ivp == nil) || (ivx == nil)) {
		return cblks
	} else {
		okBlks := xaAirOptLoopIvSarOkBlks(rids, ti, alVecRef(fx, 0), alVecRef(fx, 5), bmap, map[any]any{})
		col := func() any { if (alLen(okBlks) == 0) { return nil }; return xaAirOptLoopIvSarCollect(cblks, ivp, ivx, c, alPut(map[any]any{}, ivx, true), map[any]any{}) }()
		bitsM := func() any { if (col == nil) { return nil }; return alHead(col) }()
		addM := func() any { if (col == nil) { return nil }; return alTail(col) }()
		if ((addM == nil) || (alLen(addM) == 0)) {
			return cblks
		} else {
			sar0 := xaAirOptLoopFreshBlk("lv_s", "", 0, xaAirFnValtbl(fn), taken)
			rw := xaAirOptLoopIvSarRwBlks(cblks, fh, okBlks, ivx, sar0, bitsM, addM, nil, nil)
			if alTruthy(alTail(rw)) {
				return xaAirOptLoopIvSarInsHdr(alHead(rw), fh, ivx, sar0, nil)
			} else {
				return cblks
			}
		}
	}
}

// Stamp `"lv-bce-fh"` on BCE fast-clone header `fh` (whose dispatch proved `lim + c > lim` and `B0 < lim`).
// local
func xaAirOptLoopTagBceFh(blks any, fh any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		b1 := func() any {
			if alEqual(xaAirBlkName(b), fh) {
				return xaAirMkBlk(
					xaAirBlkId(b),
					xaAirBlkName(b),
					xaAirBlkParams(b),
					xaAirBlkInsts(b),
					xaAirBlkTerm(b),
					alCons("lv-bce-fh", xaAirBlkAttrs(b)),
				)
			} else {
				return b
			}
		}()
		return xaAirOptLoopTagBceFh(alTail(blks), fh, alCons(b1, acc))
	}
}

// Emit dispatch blocks + fast clone for one BCE'd loop.
func xaAirOptLoopBceApply(fn any, fx any, lp any, iv any, cks any, fcks any, rm any, dk any, cr any, rids any, wf any) any {
	blocks := alVecRef(fx, 0)
	ms := alVecRef(cr, 3)
	cl := xaAirOptLoopClone(xaAirOptLoopCurBlks(rids, rm, blocks, nil), fx, "_lf", alVecRef(ms, 1))
	bmap := alVecRef(cl, 1)
	cb1 := xaAirOptLoopFfiForce(
		fcks,
		xaAirOptLoopForce(alVecRef(cl, 0), xaAirOptLoopCkBids(cks, nil), blocks, bmap, 1),
		blocks,
		bmap,
	)
	cb2 := xaAirOptLoopForce(cb1, alVecRef(iv, 9), blocks, bmap, 2)
	hn := alVecRef(lp, 5)
	fh := alGet(bmap, hn)
	cb3a := func() any { if (wf == nil) { return cb2 }; return xaAirOptLoopMarkFh(xaAirOptLoopWfForce(nth(0, wf), cb2, blocks, bmap, nth(3, wf)), fh) }()
	cb3b := xaAirOptLoopEqToU(cb3a, lp, iv, dk, fx, blocks, bmap, alVecRef(cl, 2))
	cb3c := xaAirOptLoopFoldIvSar(cb3b, fh, iv, fn, fx, rids, bmap, alVecRef(cl, 3))
	cb3d := xaAirOptLoopFoldCksSar(cb3c, fh, alGet(bmap, nth(1, alVecRef(iv, 6))), cks, alVecRef(cl, 2), fx)
	cb3 := xaAirOptLoopTagBceFh(cb3d, fh, nil)
	dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
	sp := xaAirOptLoopSplit(reverse(alVecRef(ms, 0)), alVecRef(cr, 2), nil)
	tn := xaAirOptLoopFreshBlk(alVecRef(dk, 0), "_t", 0, alVecRef(fx, 1), alVecRef(cl, 3))
	d0 := xaAirMkBlk(
		-1,
		alVecRef(dk, 0),
		alVecRef(dk, 1),
		xaAirListToVec(alHead(sp)),
		xaAirMkTerm(
			"br",
			[]any{alVecRef(cr, 1), []any{alSym("blk-ref"), hn, dps}, []any{alSym("blk-ref"), tn, nil}},
			nil,
			nil,
		),
		nil,
	)
	d1 := xaAirMkBlk(
		-1,
		tn,
		nil,
		xaAirListToVec(alTail(sp)),
		xaAirMkTerm(
			"br",
			[]any{alVecRef(cr, 0), []any{alSym("blk-ref"), fh, dps}, []any{alSym("blk-ref"), hn, dps}},
			nil,
			nil,
		),
		func() any { if (wf == nil) { return nil }; return []any{"lv-wdisp"} }(),
	)
	return alCons(xaAirOptLoopAssemble(fn, fx, lp, rm, alCons(d0, alCons(d1, cb3)), alVecRef(dk, 0)), []any{hn, fh})
}

// True when `rtn` names a packed setter routine (`rt_fbip_*_vec_set`, `rt_b_*_vec_set` of the five packed kinds): it
// stores in place and returns its vector, returns a copy of the same length, or raises.
func xaAirOptLoopSetRtP(rtn any) any {
	return (stringp(rtn) &&
		(alEqual(rtn, "rt_fbip_i64_vec_set") ||
			alEqual(rtn, "rt_fbip_f64_vec_set") ||
			alEqual(rtn, "rt_fbip_i32_vec_set") ||
			alEqual(rtn, "rt_fbip_f32_vec_set") ||
			alEqual(rtn, "rt_fbip_u8_vec_set") ||
			alEqual(rtn, "rt_fbip_u8_vec_set_u16") ||
			alEqual(rtn, "rt_fbip_u8_vec_set_u32") ||
			alEqual(rtn, "rt_fbip_u8_vec_set_u56") ||
			alEqual(rtn, "rt_b_i64_vec_set") ||
			alEqual(rtn, "rt_b_f64_vec_set") ||
			alEqual(rtn, "rt_b_i32_vec_set") ||
			alEqual(rtn, "rt_b_f32_vec_set") ||
			alEqual(rtn, "rt_b_u8_vec_set") ||
			alEqual(rtn, "rt_b_u8_vec_set_u16") ||
			alEqual(rtn, "rt_b_u8_vec_set_u32") ||
			alEqual(rtn, "rt_b_u8_vec_set_u56")))
}

// Arguments at parameter index `j` of the edges from the blocks `preds` into the block named `bname`, consed onto
// `acc`, or 'no when an index is out of range or a predecessor has no single edge there.
func xaAirOptLoopInArgs(j int64, preds any, blocks any, bname any, acc any) any {
	if (preds == nil) {
		return acc
	} else {
		al := xaAirOptLoopEdgeArgs(alVecRef(blocks, alHead(preds)), bname)
		if ((j < 0) || alEq(al, alSym("no")) || (j >= xaListLen(al))) {
			return alSym("no")
		} else {
			return xaAirOptLoopInArgs(j, alTail(preds), blocks, bname, alCons(nth(j, al), acc))
		}
	}
}

// Operands whose length the value `vn` of loop `lp` has (see xa-air-opt-loop-leneq-p), or 'no.
func xaAirOptLoopLeneqSrcs(vn any, lp any, fx any) any {
	site := xaAirOptLicmSite(vn, alVecRef(fx, 2), alVecRef(fx, 0))
	b := func() any { if pairp(site) { return nth(0, site) }; return nil }()
	ins := func() any { if pairp(site) { return nth(1, site) }; return nil }()
	op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if ((b == nil) || (!(alHas(alVecRef(lp, 1), b)))) {
		return alSym("no")
	} else if (ins == nil) {
		if (b == alVecRef(lp, 0)) {
			return alSym("no")
		} else {
			blk := alVecRef(alVecRef(fx, 0), b)
			return xaAirOptLoopInArgs(
				xaAirOptLoopParamIdx(xaAirBlkParams(blk), vn, 0),
				alGet(alVecRef(fx, 3), b),
				alVecRef(fx, 0),
				xaAirBlkName(blk),
				nil,
			)
		}
	} else if ((alEqual(op, "h.refine") || alEqual(op, "l.copy")) && pairp(args)) {
		return []any{alHead(args)}
	} else if (alEqual(op, "call.rt") &&
		(xaListLen(args) >= 2) &&
		alTruthy(xaAirOptLoopSetRtP(xaAirVCalleeName(args)))) {
		return []any{nth(1, args)}
	} else {
		return alSym("no")
	}
}

// True when every operand of the worklist `ws` has the length of header parameter `pn` on every path of one
// iteration: `pn` itself, or a value all of whose sources (xa-air-opt-loop-leneq-srcs) do. `seen` skips values already
// expanded; at most 48 values are examined.
func xaAirOptLoopLeneqP(ws any, pn any, lp any, fx any, seen any, n int64) any {
	if (ws == nil) {
		return true
	} else if ((n > 48) || (!alTruthy(xaAirOptLicmVarP(alHead(ws))))) {
		return nil
	} else if (alEqual(nth(1, alHead(ws)), pn) || alHas(seen, nth(1, alHead(ws)))) {
		return xaAirOptLoopLeneqP(alTail(ws), pn, lp, fx, seen, n)
	} else {
		nx := xaAirOptLoopLeneqSrcs(nth(1, alHead(ws)), lp, fx)
		if alEq(nx, alSym("no")) {
			return nil
		} else {
			return xaAirOptLoopLeneqP(
				append(nx, alTail(ws)),
				pn,
				lp,
				fx,
				alPut(seen, nth(1, alHead(ws)), true),
				alWrap((n + 1)),
			)
		}
	}
}

// True when header parameter `pn` of loop `lp` holds a packed vector of one length on every iteration: it carries a
// packed kind fact and its latch argument is length-equal to it (xa-air-opt-loop-leneq-p).
func xaAirOptLoopLenstableP(pn any, lp any, fx any) any {
	k := xaAirOptLoopParamIdx(xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))), pn, 0)
	return alAnd(
		(k >= 0),
		func() any {
			return alAnd(
				xaAirOptLicmPvecKindP(xaAirOptLicmFactsOf(pn, alVecRef(fx, 2))),
				func() any {
					return xaAirOptLoopLeneqP([]any{nth(k, alVecRef(lp, 6))}, pn, lp, fx, map[any]any{}, 0)
				},
			)
		},
	)
}

// Length-stable header parameter P of loop `lp` (xa-air-opt-loop-lenstable-p), covered by the parameter map `am`,
// whose length the vector V of the load `(l.load (type i64) V (i 3))` (`op`, `args`) has on every path, else nil:
// the word then materializes from P's entry. V is P or length-equal to it (xa-air-opt-loop-leneq-p), as a setter
// chain's later updates are; every such value is a vector of P's packed kind (a setter returns its vector or a copy
// of it, or raises), so offset 3 is its length word even when V itself carries no kind fact.
func xaAirOptLoopStableLenHp(op any, args any, lp any, fx any, am any) any {
	if (alEqual(op, "l.load") &&
		(xaListLen(args) == 3) &&
		pairp(nth(0, args)) &&
		alEq(alHead(nth(0, args)), alSym("imm-type")) &&
		alEqual(alStr(nth(1, nth(0, args))), "i64") &&
		alTruthy(xaAirOptLicmVarP(nth(1, args))) &&
		alEqual(xaAirOptLoopImm(nth(2, args)), 3)) {
		return xaAirOptLoopLenHp(
			xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))),
			nth(1, args),
			lp,
			fx,
			am,
		)
	} else {
		return nil
	}
}

// First header parameter of `ps` that `am` covers, that is length-stable, and that operand `v` is length-equal to.
func xaAirOptLoopLenHp(ps any, v any, lp any, fx any, am any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(func() any {
		pn := nth(0, alHead(ps))
		return alAnd(
			alHas(am, pn),
			func() any {
				return alAnd(
					xaAirOptLoopLenstableP(pn, lp, fx),
					func() any {
						return xaAirOptLoopLeneqP([]any{v}, pn, lp, fx, map[any]any{}, 0)
					},
				)
			},
		)
	}()) {
		return nth(0, alHead(ps))
	} else {
		return xaAirOptLoopLenHp(alTail(ps), v, lp, fx, am)
	}
}

// Forcing map `m` with arm `arm` (1 true, 2 false) set for every block id of `ids`.
func xaAirOptLoopFmapArm(ids any, arm any, m any) any {
	if (ids == nil) {
		return m
	} else {
		return xaAirOptLoopFmapArm(alTail(ids), arm, alPut(m, alHead(ids), arm))
	}
}

// Forcing map `m` with the check block H and the probe block W of every site forced to their pass arm (1).
func xaAirOptLoopFmapSites(sites any, m any) any {
	if (sites == nil) {
		return m
	} else {
		return xaAirOptLoopFmapSites(
			alTail(sites),
			alPut(alPut(m, nth(0, alHead(sites)), 1), nth(1, alHead(sites)), 1),
		)
	}
}

// Block ids of the block references `refs` pushed onto the worklist `wl`.
func xaAirOptLoopRefIds(refs any, blkidx any, wl any) any {
	if (refs == nil) {
		return wl
	} else {
		return xaAirOptLoopRefIds(alTail(refs), blkidx, alCons(alGet(blkidx, nth(1, alHead(refs))), wl))
	}
}

// Blocks of the body set `body` reachable from the worklist `wl` when each block of the forcing map `fm` follows only
// the forced arm of its `br`: a set.
func xaAirOptLoopReach(wl any, fm any, blocks any, blkidx any, body any, seen any) any {
	if (wl == nil) {
		return seen
	} else if ((!numberp(alHead(wl))) || alHas(seen, alHead(wl)) || (!(alHas(body, alHead(wl))))) {
		return xaAirOptLoopReach(alTail(wl), fm, blocks, blkidx, body, seen)
	} else {
		b := alHead(wl)
		term := xaAirBlkTerm(alVecRef(blocks, b))
		arm := alGet(fm, b)
		refs := func() any {
			if (numberp(arm) &&
				(!(term == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
				(xaListLen(xaAirTermArgs(term)) == 3)) {
				return []any{nth(arm, xaAirTermArgs(term))}
			} else {
				return xaAirOptLoopBlkRefs(alVecRef(blocks, b))
			}
		}()
		return xaAirOptLoopReach(
			xaAirOptLoopRefIds(refs, blkidx, alTail(wl)),
			fm,
			blocks,
			blkidx,
			body,
			alPut(seen, b, true),
		)
	}
}

// True when every instruction of insts[i..n) keeps a pwf proof (xa-air-pwf-safe-inst-p).
func xaAirOptLoopSafeInstsP(insts any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirPwfSafeInstP(alVecRef(insts, i))) {
		return xaAirOptLoopSafeInstsP(insts, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True when every instruction of the blocks `ids` keeps a pwf proof.
func xaAirOptLoopSafeBlksP(ids any, blocks any) any {
	if (ids == nil) {
		return true
	} else if alTruthy(func() any {
		insts := xaAirBlkInsts(alVecRef(blocks, alHead(ids)))
		return xaAirOptLoopSafeInstsP(insts, 0, alLen(insts))
	}()) {
		return xaAirOptLoopSafeBlksP(alTail(ids), blocks)
	} else {
		return nil
	}
}

// The ids of `ids` in the set `rs`.
func xaAirOptLoopInSet(ids any, rs any, acc any) any {
	if (ids == nil) {
		return reverse(acc)
	} else if alHas(rs, alHead(ids)) {
		return xaAirOptLoopInSet(alTail(ids), rs, alCons(alHead(ids), acc))
	} else {
		return xaAirOptLoopInSet(alTail(ids), rs, acc)
	}
}

// Header parameter that the value `v` is on every path reachable under the forcing (the set `rs`), or nil: `v` itself
// when it is a length-stable header parameter, else, for a parameter of a non-header body block, the one such
// parameter that every reachable in-edge passes (at most 8 joins deep).
func xaAirOptLoopIdent(v any, lp any, fx any, rs any, n int64) any {
	site := xaAirOptLicmSite(v, alVecRef(fx, 2), alVecRef(fx, 0))
	b := func() any { if pairp(site) { return nth(0, site) }; return nil }()
	if ((b == nil) || (!(nth(1, site) == nil)) || (n > 8)) {
		return nil
	} else if (b == alVecRef(lp, 0)) {
		if alTruthy(xaAirOptLoopLenstableP(v, lp, fx)) {
			return v
		} else {
			return nil
		}
	} else if (!(alHas(alVecRef(lp, 1), b))) {
		return nil
	} else {
		blk := alVecRef(alVecRef(fx, 0), b)
		as := xaAirOptLoopInArgs(
			xaAirOptLoopParamIdx(xaAirBlkParams(blk), v, 0),
			xaAirOptLoopInSet(alGet(alVecRef(fx, 3), b), rs, nil),
			alVecRef(fx, 0),
			xaAirBlkName(blk),
			nil,
		)
		if (alEq(as, alSym("no")) || (as == nil)) {
			return nil
		} else {
			return xaAirOptLoopIdentAll(as, lp, fx, rs, alWrap((n + 1)), nil)
		}
	}
}

// Common header parameter (xa-air-opt-loop-ident) of the operands `as` (seeded by `hp`), or nil.
func xaAirOptLoopIdentAll(as any, lp any, fx any, rs any, n int64, hp any) any {
	if (as == nil) {
		return hp
	} else {
		h1 := func() any { if alTruthy(xaAirOptLicmVarP(alHead(as))) { return xaAirOptLoopIdent(nth(1, alHead(as)), lp, fx, rs, n) }; return nil }()
		if ((h1 == nil) || ((!(hp == nil)) && (!(alEqual(h1, hp))))) {
			return nil
		} else {
			return xaAirOptLoopIdentAll(alTail(as), lp, fx, rs, n, h1)
		}
	}
}

// True when the string `s` is an element of the list `xs`.
func xaAirOptLoopStrMemP(s any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xaAirOptLoopStrMemP(s, alTail(xs))
	}
}

// Distinct container header parameters of `sites` (xa-air-opt-loop-ident under the reachable set `rs`) consed onto
// `acc`, or 'no when some container is not one or its latch argument is not that very parameter.
func xaAirOptLoopWfHps(sites any, lp any, fx any, rs any, acc any) any {
	if (sites == nil) {
		return acc
	} else {
		hp := xaAirOptLoopIdent(nth(4, alHead(sites)), lp, fx, rs, 0)
		k := func() any { if (hp == nil) { return -1 }; return xaAirOptLoopParamIdx(xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))), hp, 0) }()
		la := func() any { if (k < 0) { return nil }; return nth(k, alVecRef(lp, 6)) }()
		if ((hp == nil) ||
			(!alTruthy(xaAirOptLicmVarP(la))) ||
			(!(alEqual(func() any { if alEqual(nth(1, la), hp) { return hp }; return xaAirOptLoopIdent(nth(1, la), lp, fx, rs, 0) }(), hp)))) {
			return alSym("no")
		} else if alTruthy(xaAirOptLoopStrMemP(hp, acc)) {
			return xaAirOptLoopWfHps(alTail(sites), lp, fx, rs, acc)
		} else {
			return xaAirOptLoopWfHps(alTail(sites), lp, fx, rs, alCons(hp, acc))
		}
	}
}

// Setter sites (pwf records `(h w p f v kind guards)`) of the body blocks `bids` consed onto `acc`, or 'no when one has
// subtag guards (an unproven container kind) or a block outside the body set `body`.
func xaAirOptLoopWfSites(bids any, blocks any, preds any, defs any, uses any, blkidx any, body any, acc any) any {
	if (bids == nil) {
		return acc
	} else {
		s := xaAirPwfSite(blocks, alHead(bids), preds, defs, uses, blkidx)
		if (s == nil) {
			return xaAirOptLoopWfSites(alTail(bids), blocks, preds, defs, uses, blkidx, body, acc)
		} else if ((!(nth(6, s) == nil)) ||
			(!(alHas(body, nth(0, s)))) ||
			(!(alHas(body, nth(2, s)))) ||
			(!(alHas(body, nth(3, s))))) {
			return alSym("no")
		} else {
			return xaAirOptLoopWfSites(alTail(bids), blocks, preds, defs, uses, blkidx, body, alCons(s, acc))
		}
	}
}

// Map from each site's check block H to the length of its trailing single-use sandbox test (xa-air-pwf-sb-tail),
// which the forced clone drops.
func xaAirOptLoopHdrop(sites any, blocks any, uses any, m any) any {
	if (sites == nil) {
		return m
	} else {
		h := nth(0, alHead(sites))
		hb := alVecRef(blocks, h)
		return xaAirOptLoopHdrop(
			alTail(sites),
			blocks,
			uses,
			alPut(m, h, xaAirPwfSbTail(xaAirBlkInsts(hb), xaAirPwfVar(alHead(xaAirTermArgs(xaAirBlkTerm(hb)))), uses)),
		)
	}
}

// Writable-versioning plan (sites hps fmap hdrop) of a loop with bounds checks `cks`, or nil (see the section
// header): the body's setter sites, their distinct container parameters, the forcing map and the check-block test
// lengths (xa-air-opt-loop-hdrop).
func xaAirOptLoopWfPlan(fx any, lp any, iv any, cks any, fcks any) any {
	blocks := alVecRef(fx, 0)
	nb := alLen(blocks)
	blkidx := alVecRef(fx, 1)
	any_2 := xaAirPwfAnyProbeP(blocks, 0, nb)
	preds := func() any { if alTruthy(any_2) { return alHead(xaAirPwfCfg(blocks, 0, nb, blkidx, map[any]any{}, map[any]any{})) }; return nil }()
	uses := func() any { if alTruthy(any_2) { return xaAirPwfUses(blocks, 0, nb, map[any]any{}) }; return nil }()
	sites := func() any {
		if alTruthy(any_2) {
			return xaAirOptLoopWfSites(
				alVecRef(lp, 2),
				blocks,
				preds,
				xaAirPwfDefs(blocks, 0, nb, nil, 0, map[any]any{}),
				uses,
				blkidx,
				alVecRef(lp, 1),
				nil,
			)
		} else {
			return nil
		}
	}()
	if ((sites == nil) || alEq(sites, alSym("no"))) {
		return nil
	} else {
		fm := xaAirOptLoopFmapSites(
			sites,
			xaAirOptLoopFfiFmap(
				fcks,
				xaAirOptLoopFmapArm(
					xaAirOptLoopCkBids(cks, nil),
					1,
					xaAirOptLoopFmapArm(alVecRef(iv, 9), 2, map[any]any{}),
				),
			),
		)
		rs := xaAirOptLoopReach([]any{alVecRef(lp, 0)}, fm, blocks, blkidx, alVecRef(lp, 1), map[any]any{})
		hps := func() any { if alTruthy(xaAirOptLoopSafeBlksP(mapKeys(rs), blocks)) { return xaAirOptLoopWfHps(sites, lp, fx, rs, nil) }; return alSym("no") }()
		if (alEq(hps, alSym("no")) || (hps == nil)) {
			return nil
		} else {
			return []any{sites, hps, fm, xaAirOptLoopHdrop(sites, blocks, uses, map[any]any{})}
		}
	}
}

// Appends to the dispatch terms `terms` the writable plan's container terms: `sandbox != 2`, then per container
// parameter `rt_w1d_vec_writable(obj) != 0` on its entry value (the setters' own probe). Returns (terms . state).
func xaAirOptLoopWfConds(wf any, am any, ms any, terms any, fx any) any {
	sb := xaAirOptLoopEmit(
		ms,
		"lv_sb",
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		fx,
	)
	cs := xaAirOptLoopEmit(
		alTail(sb),
		"lv_sbok",
		"b1",
		"l.ne",
		[]any{alHead(sb), []any{alSym("imm-i"), 2}},
		fx,
	)
	return xaAirOptLoopWrConds(nth(1, wf), am, alTail(cs), append(terms, []any{alHead(cs)}), fx)
}

// Per-parameter ownership probes of xa-air-opt-loop-wf-conds over the container parameter names `hps`.
func xaAirOptLoopWrConds(hps any, am any, ms any, terms any, fx any) any {
	if (hps == nil) {
		return alCons(terms, ms)
	} else {
		vw := xaAirOptLoopEmit(ms, "lv_vw", "i64", "l.val.bits", []any{alGet(am, alHead(hps))}, fx)
		ob := xaAirOptLoopEmit(
			alTail(vw),
			"lv_ob",
			"i64",
			"l.sub",
			[]any{alHead(vw), []any{alSym("imm-i"), 5}},
			fx,
		)
		ow := xaAirOptLoopEmit(
			alTail(ob),
			"lv_ow",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_w1d_vec_writable"}, alHead(ob)},
			fx,
		)
		cw := xaAirOptLoopEmit(
			alTail(ow),
			"lv_wok",
			"b1",
			"l.ne",
			[]any{alHead(ow), []any{alSym("imm-i"), 0}},
			fx,
		)
		return xaAirOptLoopWrConds(alTail(hps), am, alTail(cw), append(terms, []any{alHead(cw)}), fx)
	}
}

// Cloned blocks `cblks` with every site of `sites` forced: its check block H jumps to its pass arm without its
// trailing sandbox test (`hdrop`), and its probe block W, whose values are local guard computations only (pwf site
// rule), becomes an empty jump to the in-place block P. The forced clone header is marked `lv-wfh`.
func xaAirOptLoopWfForce(sites any, cblks any, blocks any, bmap any, hdrop any) any {
	if (sites == nil) {
		return cblks
	} else {
		s := alHead(sites)
		hn := alGet(bmap, xaAirBlkName(alVecRef(blocks, nth(0, s))))
		wn := alGet(bmap, xaAirBlkName(alVecRef(blocks, nth(1, s))))
		hb := xaAirOptLoopFindNamed(cblks, hn)
		wb := xaAirOptLoopFindNamed(cblks, wn)
		hi := xaAirBlkInsts(hb)
		h2 := xaAirOptLoopWith(
			hb,
			xaAirPwfTake(hi, 0, alWrap((alLen(hi) - alGet(hdrop, nth(0, s)))), nil, nil),
			xaAirOptLoopJump(nth(1, xaAirTermArgs(xaAirBlkTerm(hb)))),
		)
		w2 := xaAirOptLoopWith(
			wb,
			xaAirListToVec(nil),
			xaAirOptLoopJump(nth(1, xaAirTermArgs(xaAirBlkTerm(wb)))),
		)
		return xaAirOptLoopWfForce(
			alTail(sites),
			xaAirOptLoopReplaceNamed(xaAirOptLoopReplaceNamed(cblks, hn, h2, nil), wn, w2, nil),
			blocks,
			bmap,
			hdrop,
		)
	}
}

// Cloned blocks with the fast header named `fh` carrying the `lv-wfh` mark (xa-air-opt-loop-unforce-fn).
func xaAirOptLoopMarkFh(cblks any, fh any) any {
	b := xaAirOptLoopFindNamed(cblks, fh)
	return xaAirOptLoopReplaceNamed(
		cblks,
		fh,
		xaAirMkBlk(
			xaAirBlkId(b),
			fh,
			xaAirBlkParams(b),
			xaAirBlkInsts(b),
			xaAirBlkTerm(b),
			alCons("lv-wfh", xaAirBlkAttrs(b)),
		),
		nil,
	)
}

// True when some block of `b..nb-1` carries the attribute `key`.
func xaAirOptLoopAttrAnyP(blocks any, b int64, nb int64, key any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, b)), key)) {
		return true
	} else {
		return xaAirOptLoopAttrAnyP(blocks, alWrap((b + 1)), nb, key)
	}
}

// The blocks `b..nb-1` with every `lv-wdisp` dispatch `br c F S` replaced by an unmarked `jump S` that keeps its
// parameters and instructions, as a list: LICM or GVN may have placed values there that the original loop uses.
func xaAirOptLoopUnforceBlks(blocks any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		return xaAirOptLoopUnforceBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			alCons(func() any {
				if (alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "lv-wdisp")) &&
					(!(term == nil)) &&
					alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
					(xaListLen(targs) == 3)) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirBlkInsts(blk),
						xaAirOptLoopJump(nth(2, targs)),
						nil,
					)
				} else {
					return blk
				}
			}(), acc),
		)
	}
}

// Names of the `lv-wdisp` blocks of `b..nb-1` as a set.
func xaAirOptLoopWdispNames(blocks any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, b)), "lv-wdisp")) {
		return xaAirOptLoopWdispNames(
			blocks,
			alWrap((b + 1)),
			nb,
			alPut(m, xaAirBlkName(alVecRef(blocks, b)), true),
		)
	} else {
		return xaAirOptLoopWdispNames(blocks, alWrap((b + 1)), nb, m)
	}
}

// True when instruction `ins` only computes its result (a pure op, a comparison, a load, a thread-context read, the
// ownership probe or a CPU-feature query), so it can go once nothing uses that result.
func xaAirOptLoopDeadOpP(ins any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	k := xaAirOptLicmOpClass(op)
	return (alEq(k, alSym("pure")) ||
		alEq(k, alSym("load")) ||
		alEq(k, alSym("tc-load")) ||
		alEqual(op, "l.cpu.has") ||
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
		(alEqual(op, "call.rt") && alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_vec_writable")))
}

// Use counts `uses` with one use of every variable operand of `args` taken back.
func xaAirOptLoopUnuse(args any, uses any) any {
	if (args == nil) {
		return uses
	} else if alTruthy(xaAirOptLicmVarP(alHead(args))) {
		c := alGet(uses, nth(1, alHead(args)))
		return xaAirOptLoopUnuse(
			alTail(args),
			func() any { if (c == nil) { return uses }; return alPut(uses, nth(1, alHead(args)), alWrap((c - 1))) }(),
		)
	} else {
		return xaAirOptLoopUnuse(alTail(args), uses)
	}
}

// Instructions insts[0..i] of a revoked dispatch, scanned last to first, minus those whose single result has no use
// left and whose op only computes it (xa-air-opt-loop-dead-op-p): the dispatch tests die with its branch, a value
// the loop uses stays. Returns (kept instructions in order . uses).
func xaAirOptLoopDceInsts(insts any, i int64, uses any, acc any) any {
	if (i < 0) {
		return alCons(acc, uses)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return nth(0, alHead(ds)) }; return nil }()
		c := func() any { if (dn == nil) { return nil }; return alGet(uses, dn) }()
		if ((!(dn == nil)) && ((c == nil) || (c <= 0)) && alTruthy(xaAirOptLoopDeadOpP(ins))) {
			return xaAirOptLoopDceInsts(insts, alWrap((i - 1)), xaAirOptLoopUnuse(xaAirInstArgs(ins), uses), acc)
		} else {
			return xaAirOptLoopDceInsts(insts, alWrap((i - 1)), uses, alCons(ins, acc))
		}
	}
}

// The blocks `b..nb-1` with the dead dispatch instructions of the blocks named in `rw` removed, as a list.
func xaAirOptLoopDceBlks(blocks any, b int64, nb int64, rw any, uses any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		if (!(alHas(rw, xaAirBlkName(blk)))) {
			return xaAirOptLoopDceBlks(blocks, alWrap((b + 1)), nb, rw, uses, alCons(blk, acc))
		} else {
			insts := xaAirBlkInsts(blk)
			r := xaAirOptLoopDceInsts(insts, alWrap((alLen(insts) - 1)), uses, nil)
			return xaAirOptLoopDceBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				rw,
				alTail(r),
				alCons(xaAirOptLoopWith(blk, xaAirListToVec(alHead(r)), xaAirBlkTerm(blk)), acc),
			)
		}
	}
}

// ACR revocation of the writable-versioned loops of AIR-L function `fn`: every `lv-wdisp` dispatch jumps straight to
// its original, fully checked loop, the unreachable fast clones are removed, and so are the dispatch tests nothing
// uses any more. The ACR pass calls this before it puts a preemption poll, a GC safepoint, at every cycle header, so
// no forced store runs after a safepoint that follows its dispatch probe. A forced clone that is still reachable
// afterwards is a compiler error (fail closed).
func xaAirOptLoopUnforceFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if (!(alTruthy(xaAirOptLoopAttrAnyP(blocks, 0, nb, "lv-wfh")))) {
		return fn
	} else {
		rw := xaAirOptLoopWdispNames(blocks, 0, nb, map[any]any{})
		f1 := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirListToVec(xaAirOptLoopUnforceBlks(blocks, 0, nb, nil))))
		b1 := xaAirFnBlocks(f1)
		n1 := alLen(b1)
		f2 := xaAirOptRebuildFn(
			f1,
			xaAirListToVec(xaAirOptLoopDceBlks(b1, 0, n1, rw, xaAirPwfUses(b1, 0, n1, map[any]any{}), nil)),
		)
		if alTruthy(xaAirOptLoopAttrAnyP(b1, 0, n1, "lv-wfh")) {
			panic(alCat("loop-opt: writable-versioned loop not revocable for ACR in ", alStr(xaAirFnName(fn))))
		} else {
			return f2
		}
	}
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

// Caller-saved GPR clobber width (0..8); `csp-here` applies only in `cold` blocks of CSP-eligible fns.
func xaAirOptLoopLsrInstClob(ins any, cspHere any) int64 {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	c0 := func() any { if (alLen(op) > 0) { return alAt(op, 0) }; return 0 }()
	if (c0 == 108) {
		if (alEqual(op, "l.store.wb") ||
			alEqual(op, "l.alloc.fill") ||
			alEqual(op, "l.memset") ||
			alEqual(op, "l.sys")) {
			return 8
		} else if alEqual(op, "l.memcpy") {
			return 4
		} else if alEqual(op, "l.cpu.has") {
			return 3
		} else if alEqual(op, "l.isa") {
			ka := xaAirVGetAttr(xaAirInstAttrs(ins), "isa")
			if (pairp(ka) && (alEqual(alTail(ka), "a64-hvc0") || alEqual(alTail(ka), "a64-smc0"))) {
				return 8
			} else {
				return 3
			}
		} else if (alEqual(op, "l.alloc") ||
			alEqual(op, "l.sdiv") ||
			alEqual(op, "l.udiv") ||
			alEqual(op, "l.srem") ||
			alEqual(op, "l.urem") ||
			alEqual(op, "l.mulh") ||
			alEqual(op, "l.umulh") ||
			alEqual(op, "l.cycles")) {
			return 2
		} else if (alEqual(op, "l.cas") ||
			((alEqual(op, "l.shl") || alEqual(op, "l.shr") || alEqual(op, "l.sar")) &&
				alTruthy(func() any {
					as := xaAirInstArgs(ins)
					return (pairp(as) && pairp(alTail(as)) && (!(alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")))))
				}()))) {
			return 1
		} else {
			return 0
		}
	} else if (c0 == 118) {
		return 0
	} else if (c0 == 104) {
		info := xaAirOpInfo(op)
		if ((info == nil) || (!((nth(5, info) & 497) == 0))) {
			return 8
		} else {
			return 0
		}
	} else if (c0 == 99) {
		if (alEqual(op, "call.ext") || alEqual(op, "call.ext.raw") || alEqual(op, "call.clo")) {
			return 8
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
				return 1
			} else if (alTruthy(cspHere) && (!(alTruthy(xaAirOptLDpNogcCallP(op, xaAirInstAttrs(ins)))))) {
				return 0
			} else {
				return 8
			}
		} else if (alTruthy(cspHere) && (alEqual(op, "call") || alEqual(op, "call.u"))) {
			return 0
		} else {
			return 8
		}
	} else {
		return 8
	}
}

// Maximum caller-saved GPR clobber width (0..8) across `bids`; computes function CSP eligibility lazily on cold blocks.
func xaAirOptLoopLsrClob(bids any, fn any, blocks any, csp any, mx int64, i int64, insts any, ni int64, cspHere any) int64 {
	if (mx >= 8) {
		return 8
	} else if (i < ni) {
		k := xaAirOptLoopLsrInstClob(alVecRef(insts, i), cspHere)
		return xaAirOptLoopLsrClob(
			bids,
			fn,
			blocks,
			csp,
			func() any { if (k > mx) { return k }; return mx }(),
			alWrap((i + 1)),
			insts,
			ni,
			cspHere,
		)
	} else if (bids == nil) {
		return mx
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
			mx,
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
func xaAirOptLoopLsrCanonVar(vn any, fx any, d int64) any {
	ins := func() any { if (d >= 8) { return nil }; return xaAirOptLoopDef(vn, fx) }()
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
			return xaAirOptLoopLsrCanonVar(nth(1, alHead(as)), fx, alWrap((d + 1)))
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

// Counts distinct meaningful live-through invariant `'gp` values read in non-cold-dominated blocks of `bids`.
func xaAirOptLoopLsrInvGp(bids any, lp any, fx any, ops any, i int64, insts any, ni int64, inv any) int64 {
	if pairp(ops) {
		a := alHead(ops)
		if alTruthy(xaAirOptLicmVarP(a)) {
			u := xaAirOptLoopLsrCanonVar(nth(1, a), fx, 0)
			vt := alVecRef(fx, 2)
			st := func() any { if ((!(alHas(inv, u))) && alEq(xaAirOptLicmRclass(xaAirOptLicmTypeOf(u, vt)), alSym("gp"))) { return xaAirOptLicmSite(u, vt, alVecRef(fx, 0)) }; return nil }()
			add := (pairp(st) &&
				(!(alHas(alVecRef(lp, 1), nth(0, st)))) &&
				(!(alTruthy(xaAirOptLoopLsrRematP(nth(1, st))))))
			return xaAirOptLoopLsrInvGp(
				bids,
				lp,
				fx,
				alTail(ops),
				i,
				insts,
				ni,
				func() any { if alTruthy(add) { return alPut(inv, u, true) }; return inv }(),
			)
		} else if (pairp(a) && alEq(alHead(a), alSym("blk-ref"))) {
			tid := alGet(alVecRef(fx, 1), nth(1, a))
			return xaAirOptLoopLsrInvGp(
				bids,
				lp,
				fx,
				func() any { if (numberp(tid) && alHas(alVecRef(lp, 1), tid)) { return xaAppendFast(nth(2, a), alTail(ops)) }; return alTail(ops) }(),
				i,
				insts,
				ni,
				inv,
			)
		} else if (pairp(a) && alEq(alHead(a), alSym("sw-arm"))) {
			return xaAirOptLoopLsrInvGp(bids, lp, fx, alCons(nth(2, a), alTail(ops)), i, insts, ni, inv)
		} else {
			return xaAirOptLoopLsrInvGp(bids, lp, fx, alTail(ops), i, insts, ni, inv)
		}
	} else if (i < ni) {
		return xaAirOptLoopLsrInvGp(
			bids,
			lp,
			fx,
			xaAirInstArgs(alVecRef(insts, i)),
			alWrap((i + 1)),
			insts,
			ni,
			inv,
		)
	} else if (bids == nil) {
		return alLen(inv)
	} else {
		b := alHead(bids)
		blocks := alVecRef(fx, 0)
		if alTruthy(xaAirOptLoopLsrColdDomP(b, alVecRef(lp, 0), blocks, alVecRef(fx, 5), 32)) {
			return xaAirOptLoopLsrInvGp(alTail(bids), lp, fx, nil, 0, nil, 0, inv)
		} else {
			blk := alVecRef(blocks, b)
			is := xaAirBlkInsts(blk)
			tm := xaAirBlkTerm(blk)
			return xaAirOptLoopLsrInvGp(
				alTail(bids),
				lp,
				fx,
				func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }(),
				0,
				is,
				alLen(is),
				inv,
			)
		}
	}
}

// Strength-reduction spec of `ins` for `mode` ('mul or 'shl), or nil: ('b K) for X*K / X<<s, ('s K) for (l.sar X 3)*K.
func xaAirOptLoopSrSpec(ins any, lp any, iv any, fx any, mode any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if (!(pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(nth(1, alHead(ds)), "i64") &&
		(xaListLen(args) == 2))) {
		return nil
	} else if (alEq(mode, alSym("mul")) && alEqual(op, "l.mul")) {
		r := xaAirOptLoopSrMul(nth(0, args), nth(1, args), lp, iv, fx)
		if (r == nil) {
			return xaAirOptLoopSrMul(nth(1, args), nth(0, args), lp, iv, fx)
		} else {
			return r
		}
	} else if (alEq(mode, alSym("shl")) && alEqual(op, "l.shl")) {
		s := xaAirOptLoopImm(nth(1, args))
		if (numberp(s) && (s >= 1) && (s <= 30)) {
			return xaAirOptLoopSrMul(nth(0, args), []any{alSym("imm-i"), xaAirOptPow2Val(s, 1)}, lp, iv, fx)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Multiplier spec of `x * k` (see xa-air-opt-loop-sr-spec), or nil.
func xaAirOptLoopSrMul(x any, k any, lp any, iv any, fx any) any {
	pn := alVecRef(iv, 1)
	pval := alVecRef(iv, 2)
	kc := xaAirOptLoopImm(k)
	xa := xaAirOptLoopDefArgs(x, fx)
	kok := (numberp(kc) && (kc < 2147483648) && (kc > -2147483648) && (!(kc == 0)) && (!(kc == 1)))
	if alTruthy(xaAirOptLoopXP(x, pn, pval, fx)) {
		if alTruthy(kok) {
			return []any{alSym("b"), kc}
		} else if (alTruthy(xaAirOptLicmVarP(k)) &&
			alEqual(xaAirOptLicmTypeOf(nth(1, k), alVecRef(fx, 2)), "i64") &&
			alTruthy(xaAirOptLoopInvP(k, lp, fx))) {
			return []any{alSym("b"), k}
		} else {
			return nil
		}
	} else if (alTruthy(pval) &&
		alTruthy(kok) &&
		((kc & 7) == 0) &&
		alEqual(xaAirOptLoopDefOp(x, fx), "l.sar") &&
		alEqual(nth(1, xa), []any{alSym("imm-i"), 3}) &&
		alTruthy(xaAirOptLoopXP(nth(0, xa), pn, true, fx)) &&
		alTruthy(xaAirOptLoopFixParamP(pn, lp, fx))) {
		return []any{alSym("s"), kc}
	} else {
		return nil
	}
}

// True when header parameter `pn` carries the `fix` fact (tagged fixnum, raw bits a multiple of 8).
func xaAirOptLoopFixParamP(pn any, lp any, fx any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	k := xaAirOptLoopParamIdx(hps, pn, 0)
	return alAnd((k >= 0), func() any { return xaAirOptLicmTagP(nth(2, nth(k, hps)), "fix") })
}

// Fused scan of strength-reduction candidates (dst-name spec) over non-cold-dominated blocks of `bids`, up to `lim`.
func xaAirOptLoopSrCands(bids any, lp any, iv any, fx any, lim int64, mode any, i int64, insts any, ni int64, acc any) any {
	if (lim <= xaListLen(acc)) {
		return acc
	} else if (i < ni) {
		ins := alVecRef(insts, i)
		sp := xaAirOptLoopSrSpec(ins, lp, iv, fx, mode)
		return xaAirOptLoopSrCands(
			bids,
			lp,
			iv,
			fx,
			lim,
			mode,
			alWrap((i + 1)),
			insts,
			ni,
			func() any { if (sp == nil) { return acc }; return alCons([]any{nth(0, alHead(xaAirInstDsts(ins))), sp}, acc) }(),
		)
	} else if (bids == nil) {
		return acc
	} else {
		b := alHead(bids)
		blocks := alVecRef(fx, 0)
		if alTruthy(xaAirOptLoopLsrColdDomP(b, alVecRef(lp, 0), blocks, alVecRef(fx, 5), 32)) {
			return xaAirOptLoopSrCands(alTail(bids), lp, iv, fx, lim, mode, 0, nil, 0, acc)
		} else {
			is := xaAirBlkInsts(alVecRef(blocks, b))
			return xaAirOptLoopSrCands(alTail(bids), lp, iv, fx, lim, mode, 0, is, alLen(is), acc)
		}
	}
}

// Emits entry value Q0 and step S of one candidate at the dispatch block: returns ((q0 s) . state).
func xaAirOptLoopSrInit(cand any, b0 any, lp any, iv any, fx any, am any, ms any) any {
	sp := nth(1, cand)
	k := nth(1, sp)
	c := alVecRef(iv, 5)
	cs := func() any { if alEq(nth(0, sp), alSym("s")) { return alWrap(alDiv(c, 8)) }; return c }()
	x0 := func() any { if alEq(nth(0, sp), alSym("s")) { return xaAirOptLoopEmit(ms, "lv_x0", "i64", "l.sar", []any{b0, []any{alSym("imm-i"), 3}}, fx) }; return alCons(b0, ms) }()
	km := func() any { if numberp(k) { return alCons([]any{alSym("imm-i"), k}, alTail(x0)) }; return xaAirOptLoopMat(k, lp, fx, am, alTail(x0), 0) }()
	q0 := xaAirOptLoopEmit(alTail(km), "lv_q0", "i64", "l.mul", []any{alHead(x0), alHead(km)}, fx)
	st := func() any {
		if numberp(k) {
			return alCons([]any{alSym("imm-i"), alWrap((cs * k))}, alTail(q0))
		} else {
			return xaAirOptLoopEmit(
				alTail(q0),
				"lv_qs",
				"i64",
				"l.mul",
				[]any{alHead(km), []any{alSym("imm-i"), cs}},
				fx,
			)
		}
	}()
	return alCons([]any{alHead(q0), alHead(st)}, alTail(st))
}

// Emits Q0 and S for every candidate: returns (((q0 s) ...) . state).
func xaAirOptLoopSrInits(cands any, b0 any, lp any, iv any, fx any, am any, ms any, acc any) any {
	if (cands == nil) {
		return alCons(reverse(acc), ms)
	} else {
		r := xaAirOptLoopSrInit(alHead(cands), b0, lp, iv, fx, am, ms)
		return xaAirOptLoopSrInits(alTail(cands), b0, lp, iv, fx, am, alTail(r), alCons(alHead(r), acc))
	}
}

// New header params (q i64), latch increments `(= (qn i64) (l.add q s))`, latch extra args, subst, and taken.
func xaAirOptLoopSrNames(cands any, qs any, fx any, taken any, ps any, incs any, las any, subst any) any {
	if (cands == nil) {
		return []any{reverse(ps), reverse(incs), reverse(las), subst, taken}
	} else {
		q := xaAirOptLicmFresh("lv_q", "_", 0, alVecRef(fx, 2), taken)
		qn := xaAirOptLicmFresh("lv_qn", "_", 0, alVecRef(fx, 2), alPut(taken, q, true))
		return xaAirOptLoopSrNames(
			alTail(cands),
			alTail(qs),
			fx,
			alPut(alPut(taken, q, true), qn, true),
			alCons([]any{q, "i64"}, ps),
			alCons(xaAirMkInst(
				[]any{[]any{qn, "i64"}},
				"l.add",
				[]any{[]any{alSym("var"), q}, nth(1, alHead(qs))},
				nil,
				nil,
				nil,
			), incs),
			alCons([]any{alSym("var"), qn}, las),
			alPut(subst, nth(0, alHead(cands)), []any{alSym("var"), q}),
		)
	}
}

// Removes instructions whose single destination is in `dead` from insts[i..n).
func xaAirOptLoopDrop(insts any, i int64, n int64, dead any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		return xaAirOptLoopDrop(
			insts,
			alWrap((i + 1)),
			n,
			dead,
			func() any { if (pairp(ds) && (alTail(ds) == nil) && alHas(dead, nth(0, alHead(ds)))) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Strength reduction of one plain-add loop: admits `l.mul` up to `room`, then `l.shl` within x86-64 caller-saved GPR
// headroom `7 - clob - gp_live` (keeps 1-cycle shifts when `gp_live >= 7` instead of assuming root sharing or 16 GPRs).
func xaAirOptLoopLsr(fn any, fx any, lp any, iv any) any {
	blocks := alVecRef(fx, 0)
	bids := alVecRef(lp, 2)
	gpHps := xaAirOptLoopLsrHdrGp(xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0))), 0)
	room := func() any { if alEq(alVecRef(iv, 8), alSym("add")) { return func() any { if (gpHps < 8) { return 2 }; return alWrap((10 - gpHps)) }() }; return 0 }()
	clob := func() any { if (room > 0) { return xaAirOptLoopLsrClob(bids, fn, blocks, alSym("unk"), 0, 0, nil, 0, nil) }; return 8 }()
	gpLive := func() any { if (alWrap((clob + gpHps)) < 7) { return alWrap((gpHps + xaAirOptLoopLsrInvGp(bids, lp, fx, nil, 0, nil, 0, map[any]any{}))) }; return 8 }()
	avail := alWrap((alWrap((7 - clob)) - gpLive))
	shlRoom := func() any {
		if (avail <= 0) {
			return 0
		} else if (avail < room) {
			return avail
		} else {
			return room
		}
	}()
	c1 := func() any { if (room > 0) { return xaAirOptLoopSrCands(bids, lp, iv, fx, room, alSym("mul"), 0, nil, 0, nil) }; return nil }()
	cands := reverse(func() any { if (xaListLen(c1) < shlRoom) { return xaAirOptLoopSrCands(bids, lp, iv, fx, shlRoom, alSym("shl"), 0, nil, 0, c1) }; return c1 }())
	if (cands == nil) {
		return nil
	} else {
		dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
		b0 := xaAirOptLoopB0Lp(lp, iv, dk, xaAirOptLoopMs(alVecRef(dk, 3)), fx)
		ir := xaAirOptLoopSrInits(cands, alHead(b0), lp, iv, fx, alVecRef(dk, 2), alTail(b0), nil)
		return xaAirOptLoopLsrApply(fn, fx, lp, cands, dk, ir)
	}
}

// Rewriting half of xa-air-opt-loop-lsr: adds Q header params and latch increments, drops candidates, substitutes uses.
func xaAirOptLoopLsrApply(fn any, fx any, lp any, cands any, dk any, ir any) any {
	blocks := alVecRef(fx, 0)
	h := alVecRef(lp, 0)
	la := alVecRef(lp, 3)
	ms := alTail(ir)
	dead := xaAirOptLoopCandSet(cands, map[any]any{})
	nm := xaAirOptLoopSrNames(cands, alHead(ir), fx, alVecRef(ms, 1), nil, nil, nil, map[any]any{})
	hblk := alVecRef(blocks, h)
	lblk := alVecRef(blocks, la)
	lins := xaAirBlkInsts(lblk)
	h2 := xaAirMkBlk(
		h,
		xaAirBlkName(hblk),
		append(xaAirBlkParams(hblk), nth(0, nm)),
		xaAirBlkInsts(hblk),
		xaAirBlkTerm(hblk),
		xaAirBlkAttrs(hblk),
	)
	l2 := xaAirOptLoopWith(
		lblk,
		xaAirListToVec(append(xaAirOptLoopDrop(lins, 0, alLen(lins), dead, nil), nth(1, nm))),
		xaAirOptLoopRtTerm(xaAirBlkTerm(lblk), map[any]any{}, alVecRef(lp, 5), nth(2, nm)),
	)
	rm := xaAirOptLoopDropBlks(alVecRef(lp, 2), blocks, dead, alPut(alPut(map[any]any{}, la, l2), h, h2))
	dterm := xaAirOptLoopJump(
		[]any{
			alSym("blk-ref"),
			alVecRef(lp, 5),
			append(xaAirOptLoopParamVars(alVecRef(dk, 1), nil), xaAirOptLoopQ0s(alHead(ir), nil)),
		},
	)
	dblk := xaAirOptLoopDispBlk(dk, []any{alVecRef(ms, 0), nth(4, nm), alVecRef(ms, 2)}, dterm)
	f1 := xaAirOptLoopAssemble(fn, fx, lp, rm, []any{dblk}, alVecRef(dk, 0))
	bs := xaAirFnBlocks(f1)
	return alCons(xaAirOptRebuildFn(f1, xaAirOptApplySubstBlks(bs, 0, alLen(bs), nth(3, nm), nil)), []any{alVecRef(lp, 5)})
}

// Entry values Q0 of the candidate inits.
func xaAirOptLoopQ0s(inits any, acc any) any {
	if (inits == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopQ0s(alTail(inits), alCons(nth(0, alHead(inits)), acc))
	}
}

// Set of candidate destination names.
func xaAirOptLoopCandSet(cands any, m any) any {
	if (cands == nil) {
		return m
	} else {
		return xaAirOptLoopCandSet(alTail(cands), alPut(m, nth(0, alHead(cands)), true))
	}
}

// Drops the candidate instructions from every loop block into the replacement map (keeping prior replacements).
func xaAirOptLoopDropBlks(bids any, blocks any, dead any, rm any) any {
	if (bids == nil) {
		return rm
	} else {
		blk := func() any { if alHas(rm, alHead(bids)) { return alGet(rm, alHead(bids)) }; return alVecRef(blocks, alHead(bids)) }()
		is := xaAirBlkInsts(blk)
		return xaAirOptLoopDropBlks(
			alTail(bids),
			blocks,
			dead,
			alPut(rm, alHead(bids), xaAirOptLoopWith(
				blk,
				xaAirListToVec(xaAirOptLoopDrop(is, 0, alLen(is), dead, nil)),
				xaAirBlkTerm(blk),
			)),
		)
	}
}

// True when no loop block is `cold` (tiny hot loops only).
func xaAirOptLoopNoColdP(bids any, blocks any) any {
	if (bids == nil) {
		return true
	} else if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, alHead(bids))), "cold")) {
		return nil
	} else {
		return xaAirOptLoopNoColdP(alTail(bids), blocks)
	}
}

// Unroll factor of a canonical loop with induction record `iv`: 4, 2, or 0 when the loop is not a tiny pure loop.
func xaAirOptLoopFactor(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	bids := alVecRef(lp, 2)
	n := xaAirOptLoopNinsts(bids, blocks, 0)
	sum := xaAirOptLicmSummary(
		bids,
		xaAirOptLicmBmInit(blocks, 0, alLen(blocks), map[any]any{}),
		blocks,
		[]any{nil, nil, nil},
	)
	return xaWordLoopUnrollFactor(bids, blocks, n, sum, lp, fx)
}

// Clones the loop `f` times: returns (copies . taken) with copies a list of #(blocks bmap vmap).
func xaAirOptLoopCopies(blks any, fx any, f int64, taken any, acc any) any {
	if (f <= 0) {
		return alCons(reverse(acc), taken)
	} else {
		cl := xaAirOptLoopClone(blks, fx, "_lu", taken)
		return xaAirOptLoopCopies(blks, fx, alWrap((f - 1)), alVecRef(cl, 3), alCons(cl, acc))
	}
}

// Rewrites copy j of the unrolled body: its header ends in `br (l.lt X_j Lm) T_j H` for j = 0 and in a jump to T_j
// otherwise, and its latch edge enters the header of the next copy (copy 0 after the last).
func xaAirOptLoopUnrollCopy(cl any, nextHn any, lp any, iv any, fx any, lm any, cu any) any {
	bmap := alVecRef(cl, 1)
	vmap := alVecRef(cl, 2)
	hn := alGet(bmap, alVecRef(lp, 5))
	ln := alGet(bmap, xaAirBlkName(alVecRef(alVecRef(fx, 0), alVecRef(lp, 3))))
	hb := xaAirOptLoopFindNamed(alVecRef(cl, 0), hn)
	tref := nth(
		func() any { if alTruthy(alVecRef(iv, 11)) { return 2 }; return 1 }(),
		xaAirTermArgs(xaAirBlkTerm(hb)),
	)
	hb2 := func() any {
		if (cu == nil) {
			return xaAirMkBlk(
				-1,
				xaAirBlkName(hb),
				xaWordLoopStripRangeParams(xaAirBlkParams(hb), nil),
				xaAirBlkInsts(hb),
				xaAirOptLoopJump(tref),
				xaAirBlkAttrs(hb),
			)
		} else {
			return xaAirOptLoopUnrollHead(hb, tref, lp, iv, vmap, lm, cu)
		}
	}()
	b0 := xaAirOptLoopReplaceNamed(alVecRef(cl, 0), hn, hb2, nil)
	b1 := func() any { if (cu == nil) { return b0 }; return xaAirOptLoopMoveTick(b0, hn, nth(1, tref)) }()
	lb := xaAirOptLoopFindNamed(b1, ln)
	return xaAirOptLoopReplaceNamed(
		b1,
		ln,
		xaAirOptLoopRetarget(lb, alPut(map[any]any{}, hn, nextHn), nil, nil),
		nil,
	)
}

// Attribute list without `loop-header` items.
func xaAirOptLoopNoLh(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if alEqual(alStr(alHead(attrs)), "loop-header") {
		return xaAirOptLoopNoLh(alTail(attrs), acc)
	} else {
		return xaAirOptLoopNoLh(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Moves the `loop-header` mark of copy 0 from its header `hn` to its guard's true block `tn`: the sandbox fuel tick then runs
// once per iteration, and a failing guard reaches the original header (which ticks) without a second tick. A header
// without the mark leaves `blks` unchanged.
func xaAirOptLoopMoveTick(blks any, hn any, tn any) any {
	hb := xaAirOptLoopFindNamed(blks, hn)
	tb := xaAirOptLoopFindNamed(blks, tn)
	if (!(alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(hb), "loop-header")))) {
		return blks
	} else {
		h2 := xaAirMkBlk(
			-1,
			xaAirBlkName(hb),
			xaAirBlkParams(hb),
			xaAirBlkInsts(hb),
			xaAirBlkTerm(hb),
			xaAirOptLoopNoLh(xaAirBlkAttrs(hb), nil),
		)
		t2 := xaAirMkBlk(
			-1,
			tn,
			xaAirBlkParams(tb),
			xaAirBlkInsts(tb),
			xaAirBlkTerm(tb),
			alCons("loop-header", xaAirOptLoopNoLh(xaAirBlkAttrs(tb), nil)),
		)
		return xaAirOptLoopReplaceNamed(xaAirOptLoopReplaceNamed(blks, hn, h2, nil), tn, t2, nil)
	}
}

// Header of copy 0: appends `(= (cu b1) (l.lt X_0 Lm))` and branches to T_0 or to the original header.
func xaAirOptLoopUnrollHead(hb any, tref any, lp any, iv any, vmap any, lm any, cu any) any {
	x := alVecRef(iv, 3)
	x0 := func() any { if alHas(vmap, nth(1, x)) { return alGet(vmap, nth(1, x)) }; return x }()
	ci := xaAirMkInst([]any{[]any{cu, "b1"}}, "l.lt", []any{x0, lm}, nil, nil, nil)
	insts := xaAirBlkInsts(hb)
	return xaAirOptLoopWith(
		hb,
		xaAirOptLicmVecAppend(insts, 0, alLen(insts), []any{ci}, nil),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), cu},
				tref,
				[]any{alSym("blk-ref"), alVecRef(lp, 5), xaAirOptLoopParamVars(xaAirBlkParams(hb), nil)},
			},
			nil,
			nil,
		),
	)
}

// Rewrites every copy (j = 0..f-1, `hs` the headers from copy j on, `h0` the header of copy 0) and concatenates
// their blocks.
func xaAirOptLoopUnrollAll(cls any, hs any, h0 any, lp any, iv any, fx any, lm any, cu any, j int64, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		next := func() any { if (alTail(hs) == nil) { return h0 }; return nth(1, hs) }()
		return xaAirOptLoopUnrollAll(
			alTail(cls),
			alTail(hs),
			h0,
			lp,
			iv,
			fx,
			lm,
			cu,
			alWrap((j + 1)),
			append(
				acc,
				xaAirOptLoopUnrollCopy(
					alHead(cls),
					next,
					lp,
					iv,
					fx,
					lm,
					func() any { if (j == 0) { return cu }; return nil }(),
				),
			),
		)
	}
}

// Copy header names of the clone list.
func xaAirOptLoopCopyHns(cls any, hn any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopCopyHns(alTail(cls), hn, alCons(alGet(alVecRef(alHead(cls), 1), hn), acc))
	}
}

// Unrolling of one tiny canonical loop: returns (new-fn . header-names) or nil.
func xaAirOptLoopUnroll(fn any, fx any, lp any, iv any) any {
	f := xaAirOptLoopFactor(lp, iv, fx)
	k := alWrap((alWrap((f - 1)) * alVecRef(iv, 5)))
	if ((f == 0) || (k >= 1048576)) {
		return nil
	} else {
		dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
		ml := xaAirOptLoopMat(alVecRef(iv, 4), lp, fx, alVecRef(dk, 2), xaAirOptLoopMs(alVecRef(dk, 3)), 0)
		if (ml == nil) {
			return nil
		} else {
			lm := xaAirOptLoopEmit(
				alTail(ml),
				"lv_lm",
				"i64",
				"l.sub",
				[]any{alHead(ml), []any{alSym("imm-i"), k}},
				fx,
			)
			ok := xaAirOptLoopEmit(alTail(lm), "lv_uk", "b1", "l.lt", []any{alHead(lm), alHead(ml)}, fx)
			return xaAirOptLoopUnrollApply(fn, fx, lp, iv, f, dk, alHead(lm), ok)
		}
	}
}

// Rewriting half of xa-air-opt-loop-unroll: builds the copies, chains them, and dispatches on the wrap test.
func xaAirOptLoopUnrollApply(fn any, fx any, lp any, iv any, f any, dk any, lm any, ok any) any {
	blocks := alVecRef(fx, 0)
	ms := alTail(ok)
	cp := xaAirOptLoopCopies(
		xaAirOptLoopCurBlks(alVecRef(lp, 2), map[any]any{}, blocks, nil),
		fx,
		f,
		alVecRef(ms, 1),
		nil,
	)
	cu := xaAirOptLicmFresh("lv_cu", "_", 0, alVecRef(fx, 2), alTail(cp))
	hns := xaAirOptLoopCopyHns(alHead(cp), alVecRef(lp, 5), nil)
	cblks := xaAirOptLoopUnrollAll(alHead(cp), hns, alHead(hns), lp, iv, fx, lm, cu, 0, nil)
	dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
	dterm := xaAirMkTerm(
		"br",
		[]any{
			alHead(ok),
			[]any{alSym("blk-ref"), alHead(hns), dps},
			[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
		},
		nil,
		nil,
	)
	dblk := xaAirOptLoopDispBlk(dk, ms, dterm)
	return alCons(xaAirOptLoopAssemble(fn, fx, lp, map[any]any{}, alCons(dblk, cblks), alVecRef(dk, 0)), alCons(alVecRef(lp, 5), hns))
}

// True when operand `a` (a variable, edge reference or switch arm, recursively) only reads values that dominate
// position `i` of reachable block `b` (block parameters sit at position -1) and every edge matches its target's arity.
func xaAirOptLoopDomOpsP(ops any, b any, i int64, fx any) any {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		if alTruthy(xaAirOptLoopRefP(a)) {
			return alAnd(
				xaAirOptLoopArityP(a, fx),
				func() any {
					return xaAirOptLoopDomOpsP(append(nth(2, a), alTail(ops)), b, i, fx)
				},
			)
		} else if (pairp(a) && alEq(alHead(a), alSym("sw-arm"))) {
			return xaAirOptLoopDomOpsP(alCons(nth(2, a), alTail(ops)), b, i, fx)
		} else if (!alTruthy(xaAirOptLicmVarP(a))) {
			return xaAirOptLoopDomOpsP(alTail(ops), b, i, fx)
		} else if alTruthy(xaAirOptLoopDomUseP(alGet(alVecRef(fx, 2), nth(1, a)), b, i, fx)) {
			return xaAirOptLoopDomOpsP(alTail(ops), b, i, fx)
		} else {
			return nil
		}
	}
}

// True when block reference `r` names an existing block and passes one argument of the right type per parameter.
func xaAirOptLoopArityP(r any, fx any) any {
	t0 := alGet(alVecRef(fx, 1), nth(1, r))
	return alAnd(
		numberp(t0),
		func() any {
			return alAnd(
				(xaListLen(nth(2, r)) == xaListLen(xaAirBlkParams(alVecRef(alVecRef(fx, 0), t0)))),
				func() any {
					return xaAirOptLoopArgTypesP(nth(2, r), xaAirBlkParams(alVecRef(alVecRef(fx, 0), t0)), fx)
				},
			)
		},
	)
}

// True when every variable edge argument has its target parameter's type (immediates are not checked).
func xaAirOptLoopArgTypesP(args any, ps any, fx any) any {
	if ((args == nil) || (ps == nil)) {
		return true
	} else if (alTruthy(xaAirOptLicmVarP(alHead(args))) &&
		(!(alEqual(xaAirOptLicmTypeOf(nth(1, alHead(args)), alVecRef(fx, 2)), nth(1, alHead(ps)))))) {
		return nil
	} else {
		return xaAirOptLoopArgTypesP(alTail(args), alTail(ps), fx)
	}
}

// True when the value-table entry `e` of a used value defines it before position `i` of block `b` or in a dominator.
func xaAirOptLoopDomUseP(e any, b any, i int64, fx any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				numberp(nth(3, e)),
				func() any {
					return alAnd(
						numberp(nth(4, e)),
						func() any {
							return func() any { if (nth(3, e) == b) { return (nth(4, e) < i) }; return xaAirVDomP(nth(3, e), b, alVecRef(fx, 5)) }()
						},
					)
				},
			)
		},
	)
}

// True when every instruction and the terminator of reachable block `b` read only dominating values.
func xaAirOptLoopDomInstsP(insts any, i int64, n int64, b any, fx any) any {
	if (i >= n) {
		return true
	} else {
		return alAnd(
			xaAirOptLoopDomOpsP(xaAirInstArgs(alVecRef(insts, i)), b, i, fx),
			func() any {
				return xaAirOptLoopDomInstsP(insts, alWrap((i + 1)), n, b, fx)
			},
		)
	}
}

// SSA safety net over the reachable blocks `rpo` of a rewritten function: every use is dominated by its definition.
func xaAirOptLoopSsaOkP(rpo any, fx any) any {
	if (rpo == nil) {
		return true
	} else {
		blk := alVecRef(alVecRef(fx, 0), alHead(rpo))
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		term := xaAirBlkTerm(blk)
		return alAnd(
			xaAirOptLoopDomInstsP(insts, 0, n, alHead(rpo), fx),
			func() any {
				return alAnd(
					xaAirOptLoopDomOpsP(
						func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }(),
						alHead(rpo),
						n,
						fx,
					),
					func() any {
						return xaAirOptLoopSsaOkP(alTail(rpo), fx)
					},
				)
			},
		)
	}
}

// True when a rewritten function keeps SSA dominance on its reachable blocks (checked before it is accepted).
func xaAirOptLoopFnOkP(fn any) any {
	blocks := xaAirFnBlocks(fn)
	blkidx := xaAirFnBlkidx(fn)
	pri := xaAirOptBlksPri(blocks, blkidx)
	fx := []any{blocks, blkidx, xaAirFnValtbl(fn), nth(0, pri), nth(1, pri), nth(2, pri), nil, nil}
	return xaAirOptLoopSsaOkP(nth(1, pri), fx)
}

// Applies transformation `kind` ('bce, 'lsr or 'unroll) to a canonical loop: (new-fn . header-names) or nil.
func xaAirOptLoopApply(kind any, fn any, fx any, lp any, iv any) any {
	if alEq(kind, alSym("bce")) {
		return xaAirOptLoopBce(fn, fx, lp, iv)
	} else if alEq(kind, alSym("lsr")) {
		return xaAirOptLoopLsr(fn, fx, lp, iv)
	} else {
		return xaAirOptLoopUnroll(fn, fx, lp, iv)
	}
}

// Marks `kind` done for every header name.
func xaAirOptLoopMark(kind any, names any, done any) any {
	if (names == nil) {
		return done
	} else {
		return xaAirOptLoopMark(
			kind,
			alTail(names),
			alPut(done, alCat(alStr(kind), alCat(":", alHead(names))), true),
		)
	}
}

// Gives an entry-block loop header a fresh empty preheader so the header has a unique outside predecessor.
func xaAirOptLoopCanonEntry(fn any, fx any) any {
	blks := xaAirOptLicmVecToList(alVecRef(fx, 0), alWrap((alLen(alVecRef(fx, 0)) - 1)), nil)
	return xaAirOptRebuildFn(
		fn,
		xaAirListToVec(xaAirOptLicmEntryPre(blks, nil, alVecRef(fx, 1), alVecRef(fx, 2))),
	)
}

// Function `fn` with a fresh block O passing its parameters (copies of header h's, facts kept) on to h, entered instead
// of h by the predecessors `ps`: the outside ones and all latches but one (that latch alone then closes an inner loop
// nested in O's, as LLVM's loop-simplify separates nested loops), or every latch (O then is the only latch).
func xaAirOptLoopFwd(fn any, fx any, h int64, ps any) any {
	blocks := alVecRef(fx, 0)
	hb := alVecRef(blocks, h)
	on := xaAirOptLoopFreshBlk(xaAirBlkName(hb), "_lo", 0, alVecRef(fx, 1), map[any]any{})
	r := xaAirOptLoopNameVals(xaAirBlkParams(hb), fx, map[any]any{}, alPut(map[any]any{}, on, true))
	ops := xaAirOptLoopRenParams(xaAirBlkParams(hb), alHead(r), nil)
	ob := xaAirMkBlk(
		-1,
		on,
		ops,
		xaAirListToVec(nil),
		xaAirOptLoopJump([]any{alSym("blk-ref"), xaAirBlkName(hb), xaAirOptLoopParamVars(ops, nil)}),
		nil,
	)
	return xaAirOptRebuildFn(
		fn,
		xaAirListToVec(
			xaAirOptLoopBlkList(
				blocks,
				0,
				alLen(blocks),
				xaAirOptLoopFwdRm(ps, blocks, alPut(map[any]any{}, xaAirBlkName(hb), on), map[any]any{}),
				[]any{ob},
				nil,
			),
		),
	)
}

// Replacement map retargeting, through `bm`, the edges of every block of `ps`.
func xaAirOptLoopFwdRm(ps any, blocks any, bm any, rm any) any {
	if (ps == nil) {
		return rm
	} else {
		return xaAirOptLoopFwdRm(
			alTail(ps),
			blocks,
			bm,
			alPut(rm, alHead(ps), xaAirOptLoopRetarget(alVecRef(blocks, alHead(ps)), bm, nil, nil)),
		)
	}
}

// True when block `tgt` is reachable from worklist `wl` without passing through blocks `s1` or `s2`.
func xaAirOptLoopReachesP(wl any, tgt int64, s1 int64, s2 int64, fx any, seen any) any {
	if (wl == nil) {
		return nil
	} else {
		b := alHead(wl)
		if (!numberp(b)) {
			return xaAirOptLoopReachesP(alTail(wl), tgt, s1, s2, fx, seen)
		} else if (b == tgt) {
			return true
		} else if ((b == s1) || (b == s2) || alHas(seen, b)) {
			return xaAirOptLoopReachesP(alTail(wl), tgt, s1, s2, fx, seen)
		} else {
			return xaAirOptLoopReachesP(
				xaAirOptLoopRefIds(
					xaAirOptLoopBlkRefs(alVecRef(alVecRef(fx, 0), b)),
					alVecRef(fx, 1),
					alTail(wl),
				),
				tgt,
				s1,
				s2,
				fx,
				alPut(seen, b, true),
			)
		}
	}
}

// BCE of a loop of header `h` with the latches `ls`, rebuilt by xa-air-opt-loop-fwd: first with every latch merged
// (the paths of one loop body), then (two latches) with each latch in turn, largest natural loop first, closing an
// inner loop whose guard exit reaches the separated outer latch: (new-fn . header-names) or nil. `cs` lists
// `(preds . outer-latch)` candidates; an inner loop needs at least `mn` (4) checks to pay for its per-outer-trip guard.
func xaAirOptLoopSepBce(cs any, fn any, fx any, h int64, mn int64) any {
	if (cs == nil) {
		return nil
	} else {
		cand := alHead(cs)
		f1 := xaAirOptLoopFwd(fn, fx, h, alHead(cand))
		fx1 := xaAirOptLoopFcx(f1)
		lp := func() any { if (fx1 == nil) { return nil }; return xaAirOptLoopRecN(h, fx1, 128) }()
		iv := func() any { if ((!(lp == nil)) && numberp(alVecRef(lp, 4))) { return xaAirOptLoopIvX(lp, fx1, 2) }; return nil }()
		ok := alAnd(
			(!(iv == nil)),
			func() any {
				return alOr(
					(alTail(cand) == nil),
					func() any {
						return xaAirOptLoopReachesP(
							[]any{alGet(alVecRef(fx1, 1), nth(1, alVecRef(iv, 7)))},
							alTail(cand),
							h,
							alVecRef(lp, 4),
							fx1,
							map[any]any{},
						)
					},
				)
			},
		)
		r := func() any { if (!alTruthy(ok)) { return nil }; return xaAirOptLoopBceN(f1, fx1, lp, iv, mn) }()
		if (r == nil) {
			return xaAirOptLoopSepBce(alTail(cs), fn, fx, h, 4)
		} else {
			return r
		}
	}
}

// Candidate `(preds . outer-latch)` entries of xa-air-opt-loop-sep-bce for header `h` with latches `ls`: all latches
// merged (`outer-latch` nil), then, for two latches only, each by decreasing natural-loop size with every other pred.
func xaAirOptLoopSepSets(ls any, fx any, h int64) any {
	return alCons(alCons(ls, nil), func() any {
		if pairp(alTail(alTail(ls))) {
			return nil
		} else {
			ord := xaAirOptLoopBySize(ls, fx, h, nil)
			ps := alGet(alVecRef(fx, 3), h)
			return []any{
				alCons(xaAirOptLicmOutsidePreds(ps, alPut(map[any]any{}, nth(0, ord), true), nil), nth(1, ord)),
				alCons(xaAirOptLicmOutsidePreds(ps, alPut(map[any]any{}, nth(1, ord), true), nil), nth(0, ord)),
			}
		}
	}())
}

// Latches `ls` of header `h` by decreasing natural-loop size, inserted as (latch size) into `acc`.
func xaAirOptLoopBySize(ls any, fx any, h int64, acc any) any {
	if (ls == nil) {
		return xaAirOptLoopCkBids(acc, nil)
	} else {
		sz := xaAirOptLoopNinsts(
			mapKeys(
				xaAirOptLicmBodyWl(
					[]any{alHead(ls)},
					alPut(map[any]any{}, h, true),
					alVecRef(fx, 3),
					alVecRef(fx, 7),
				),
			),
			alVecRef(fx, 0),
			0,
		)
		return xaAirOptLoopBySize(alTail(ls), fx, h, xaAirOptLoopInsDesc([]any{alHead(ls), sz}, acc, nil))
	}
}

// List `ps` of (latch size) with `x` inserted before the first entry of a smaller size.
func xaAirOptLoopInsDesc(x any, ps any, acc any) any {
	if ((ps == nil) || (nth(1, x) > nth(1, alHead(ps)))) {
		return xaRevPrepend(acc, alCons(x, ps))
	} else {
		return xaAirOptLoopInsDesc(x, alTail(ps), alCons(alHead(ps), acc))
	}
}

// Tries `kind` on the headers `hdrs` (inner loops first): returns (fn done real-p), or nil when no header is left.
// BCE takes loops of up to 128 blocks and guards down the header's spine, and 'mbce only multi-latch loops (2 to 4
// latches, xa-air-opt-loop-sep-bce); strength reduction takes the mode-1 guards, unrolling only the mode-0 ones.
func xaAirOptLoopTry(kind any, hdrs any, fn any, fx any, done any) any {
	if (hdrs == nil) {
		return nil
	} else {
		h := alHead(hdrs)
		hn := xaAirBlkName(alVecRef(alVecRef(fx, 0), h))
		bi := alVecRef(fx, 1)
		key := alCat(alStr(kind), alCat(":", hn))
		bce := (alEq(kind, alSym("bce")) || alEq(kind, alSym("mbce")))
		skip := alOr(
			alHas(done, key),
			func() any {
				return alOr(
					alAnd(
						bce,
						func() any {
							return (alHas(bi, alCat(hn, "_lf0")) || alHas(bi, alCat(hn, "_lve0")))
						},
					),
					func() any {
						return (alEq(kind, alSym("unroll")) && alHas(bi, alCat(hn, "_lu0")))
					},
				)
			},
		)
		ls := alGet(alVecRef(fx, 6), h)
		lp := func() any { if alTruthy(skip) { return nil }; return xaAirOptLoopRecN(h, fx, func() any { if alTruthy(bce) { return 128 }; return 24 }()) }()
		iv := func() any {
			if (lp == nil) {
				return nil
			} else {
				return xaAirOptLoopIvX(
					lp,
					fx,
					func() any {
						if alTruthy(bce) {
							return 2
						} else if alEq(kind, alSym("lsr")) {
							return 1
						} else {
							return 0
						}
					}(),
				)
			}
		}()
		if alTruthy(skip) {
			return xaAirOptLoopTry(kind, alTail(hdrs), fn, fx, alPut(done, key, true))
		} else if (alEq(kind, alSym("mbce")) && (lp == nil) && pairp(alTail(ls)) && (xaListLen(ls) <= 4)) {
			if (h == 0) {
				return []any{xaAirOptLoopCanonEntry(fn, fx), done, nil}
			} else {
				return xaAirOptLoopTook(
					kind,
					xaAirOptLoopSepBce(xaAirOptLoopSepSets(ls, fx, h), fn, fx, h, 1),
					hdrs,
					fn,
					fx,
					done,
					key,
				)
			}
		} else if ((iv == nil) || alEq(kind, alSym("mbce"))) {
			return xaAirOptLoopTry(kind, alTail(hdrs), fn, fx, alPut(done, key, true))
		} else if alEq(alVecRef(lp, 4), alSym("entry")) {
			return []any{xaAirOptLoopCanonEntry(fn, fx), done, nil}
		} else {
			return xaAirOptLoopTook(kind, xaAirOptLoopApply(kind, fn, fx, lp, iv), hdrs, fn, fx, done, key)
		}
	}
}

// Outcome of xa-air-opt-loop-try for the rewrite `r` (or nil) of loop `key`: (fn done t) when it keeps SSA dominance
// (xa-air-opt-loop-fn-ok-p), else the search goes on past the loop.
func xaAirOptLoopTook(kind any, r any, hdrs any, fn any, fx any, done any, key any) any {
	if ((r == nil) || (!alTruthy(xaAirOptLoopFnOkP(alHead(r))))) {
		return xaAirOptLoopTry(kind, alTail(hdrs), fn, fx, alPut(done, key, true))
	} else {
		return []any{alHead(r), xaAirOptLoopMark(kind, alTail(r), alPut(done, key, true)), true}
	}
}

// Runs `kind` until no loop is left, the budget is spent or the function has grown past 600 blocks: (fn done count).
func xaAirOptLoopPhase(kind any, fn any, done any, cnt int64, left int64) any {
	r := xaAirOptLoopPhaseC(kind, fn, done, cnt, left, nil)
	return []any{nth(0, r), nth(1, r), nth(2, r)}
}

// Function context of `fn` (xa-air-opt-loop-fcx), reusing `cache` `(fn0 . fx0)` when `fn` is still the very function
// `fx0` was built for: a phase that rewrites nothing hands its context on, so a loop-carrying function whose loops no
// phase transforms builds its CFG, RPO and dominator tables once instead of once per phase.
func xaAirOptLoopFcxC(fn any, cache any) any {
	if (pairp(cache) && alEq(alHead(cache), fn)) {
		return alTail(cache)
	} else {
		return xaAirOptLoopFcx(fn)
	}
}

// xa-air-opt-loop-phase threading the context cache `cache` (or nil): (fn done count cache), the returned cache
// holding the context of the returned function when one was built for it.
func xaAirOptLoopPhaseC(kind any, fn any, done any, cnt int64, left int64, cache any) any {
	fx := func() any { if ((left <= 0) || (alLen(xaAirFnBlocks(fn)) > 600)) { return nil }; return xaAirOptLoopFcxC(fn, cache) }()
	if (fx == nil) {
		return []any{
			fn,
			done,
			cnt,
			func() any { if (pairp(cache) && alEq(alHead(cache), fn)) { return cache }; return nil }(),
		}
	} else {
		r := xaAirOptLoopTry(kind, xaAirOptLicmHeaders(alVecRef(fx, 4), alVecRef(fx, 6), nil), fn, fx, done)
		if (r == nil) {
			return []any{fn, done, cnt, alCons(fn, fx)}
		} else {
			return xaAirOptLoopPhaseC(
				kind,
				nth(0, r),
				nth(1, r),
				func() any { if alTruthy(nth(2, r)) { return alWrap((cnt + 1)) }; return cnt }(),
				alWrap((left - 1)),
				nil,
			)
		}
	}
}

// Runs nested fact propagation, BCE, 128-bit SIMD vectorization (skipped for functions marked `no-loop-vec`; every
// target, wasm32 SIMD128 included, lowers the vector ops), multi-latch BCE (only when vectorization, whose two-latch trace and SLP forms
// serve those loops better, rewrote nothing), strength-reduction and unrolling phases: returns (fn count). Phases share
// one function context while none of them rewrites the function (xa-air-opt-loop-fcx-c).
func xaAirOptLoopPhases(fn any) any {
	fx0 := xaAirOptLoopFcx(fn)
	f0 := func() any { if (fx0 == nil) { return fn }; return xaAirOptLoopPropFactsFx(fn, fx0) }()
	p1 := xaAirOptLoopPhaseC(
		alSym("bce"),
		f0,
		map[any]any{},
		0,
		6,
		func() any { if alEq(f0, fn) { return alCons(fn, fx0) }; return nil }(),
	)
	f1a := func() any { if (nth(2, p1) > 0) { return xaAirOptLFnCore(nth(0, p1)) }; return nth(0, p1) }()
	f1b := func() any { if (nth(2, p1) > 0) { return xaWordLBceSarFn(f1a) }; return f1a }()
	f1 := func() any { if alEq(f1b, f1a) { return f1a }; return xaAirOptLFnCore(f1b) }()
	noVec := alOr(
		xaAirOptLicmTagP(xaAirFnAttrs(f1), "no-loop-vec"),
		func() any {
			return xaAirOptLicmTagP(xaAirFnAttrs(f1), "opt-size")
		},
	)
	pv := func() any { if alTruthy(noVec) { return []any{f1, nth(1, p1), nth(2, p1)} }; return xaAirOptLoopVecPhaseAll(f1, nth(1, p1), nth(2, p1), 4) }()
	vd := (nth(2, pv) > nth(2, p1))
	f2 := func() any { if alTruthy(vd) { return xaAirOptLFnCore(nth(0, pv)) }; return nth(0, pv) }()
	pm := func() any { if alTruthy(vd) { return []any{f2, nth(1, pv), nth(2, pv), nil} }; return xaAirOptLoopPhaseC(alSym("mbce"), f2, nth(1, pv), nth(2, pv), 6, nth(3, p1)) }()
	f3 := func() any { if (nth(2, pm) > nth(2, pv)) { return xaAirOptLFnCore(nth(0, pm)) }; return nth(0, pm) }()
	p2 := xaAirOptLoopPhaseC(alSym("lsr"), f3, nth(1, pm), nth(2, pm), 6, nth(3, pm))
	p3 := xaAirOptLoopPhaseC(alSym("unroll"), nth(0, p2), nth(1, p2), nth(2, p2), 6, nth(3, p2))
	return []any{nth(0, p3), nth(2, p3)}
}

// Public AIR-L loop pass: loop BCE versioning, IV strength reduction and selective unrolling on `loop-opt`
// functions, followed by the AIR-L core cleanup and LICM. Returns the input function unchanged when nothing applies.
func xaAirOptLoopFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	blkidx := xaAirFnBlkidx(fn)
	if ((nb <= 1) || (nb > 800) || (blkidx == nil)) {
		return fn
	} else if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else if (!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, blkidx)))) {
		return fn
	} else if alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) {
		return fn
	} else if alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks)) {
		return fn
	} else {
		r := func() any { if (nb > 400) { return []any{fn, 0} }; return xaAirOptLoopPhases(fn) }()
		f1 := func() any { if (nth(1, r) == 0) { return fn }; return xaWordLoopPostOpt(nth(0, r)) }()
		f2 := xaAirOptR3MlLoopFn(f1)
		if alEq(f2, f1) {
			return f1
		} else {
			return xaWordLoopPostOpt(f2)
		}
	}
}

// Applies xa-air-opt-loop-fn to every function of an AIR-L module record.
func xaAirOptLoopMod(lmod any) any {
	return xaAirMkMod(
		xaAirModName(lmod),
		xaAirModData(lmod),
		xaAirOptLoopFns(xaAirModFuncs(lmod), nil),
		xaAirModAttrs(lmod),
	)
}

// Tail-recursive function-list loop backing xa-air-opt-loop-mod.
func xaAirOptLoopFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLoopFns(alTail(fns), alCons(xaAirOptLoopFn(alHead(fns)), acc))
	}
}

// Unwrap loop-invariant header params and single-predecessor block params to their canonical incoming operand (depth <= 8).
func xaAirOptLvMmtUnwrapInv(op any, lp any, fx any, d int64) any {
	if ((d >= 8) || (!alTruthy(xaAirOptLicmVarP(op)))) {
		return op
	} else {
		vn := nth(1, op)
		blocks := alVecRef(fx, 0)
		site := xaAirOptLicmSite(vn, alVecRef(fx, 2), blocks)
		bid := func() any { if (pairp(site) && (nth(1, site) == nil)) { return nth(0, site) }; return -1 }()
		blk := func() any { if (bid >= 0) { return alVecRef(blocks, bid) }; return nil }()
		k := func() any { if (blk == nil) { return -1 }; return xaAirOptLoopParamIdx(xaAirBlkParams(blk), vn, 0) }()
		preds := func() any { if (k < 0) { return nil }; return alGet(alVecRef(fx, 3), bid) }()
		pid := func() any {
			if ((bid == alVecRef(lp, 0)) &&
				alTruthy(xaAirOptLoopInvParamP(vn, lp, fx)) &&
				numberp(alVecRef(lp, 4))) {
				return alVecRef(lp, 4)
			} else if ((bid > 0) && pairp(preds) && (alTail(preds) == nil)) {
				return alHead(preds)
			} else {
				return -1
			}
		}()
		arg := func() any { if (pid < 0) { return nil }; return xaAirOptLvUniqRefsArg(xaAirOptLoopBlkRefs(alVecRef(blocks, pid)), xaAirBlkName(blk), k, nil) }()
		if ((arg == nil) || alEq(arg, alSym("many")) || alEqual(arg, op)) {
			return op
		} else {
			return xaAirOptLvMmtUnwrapInv(arg, lp, fx, alWrap((d + 1)))
		}
	}
}

// Whether untagged `i64` select operand `arg` matches compare operand `c` (untagged `i64` or tagged `8*x`).
func xaAirOptLvMmtSelSameP(arg any, c any, lp any, fx any) any {
	if alEqual(arg, c) {
		return true
	} else if (pairp(arg) &&
		alEq(alHead(arg), alSym("imm-i")) &&
		numberp(nth(1, arg)) &&
		alEqual(c, []any{alSym("imm-i"), (8 * nth(1, arg))})) {
		return true
	} else if (alEqual(xaAirOptLoopDefOp(c, fx), "l.shl") &&
		alEqual(xaAirOptLoopDefArgs(c, fx), []any{arg, []any{alSym("imm-i"), 3}})) {
		return true
	} else if (alEqual(xaAirOptLoopDefOp(arg, fx), "l.sar") &&
		alEqual(nth(1, xaAirOptLoopDefArgs(arg, fx)), []any{alSym("imm-i"), 3})) {
		sa := nth(0, xaAirOptLoopDefArgs(arg, fx))
		return (alEqual(sa, c) ||
			(alEqual(xaAirOptLoopDefOp(sa, fx), "l.val.bits") &&
				alEqual(xaAirOptLoopDefOp(c, fx), "l.val.bits") &&
				alEqual(xaAirOptLvMmtUnwrapInv(alHead(xaAirOptLoopDefArgs(sa, fx)), lp, fx, 0), xaAirOptLvMmtUnwrapInv(alHead(xaAirOptLoopDefArgs(c, fx)), lp, fx, 0))))
	} else if (alEqual(xaAirOptLoopDefOp(arg, fx), "l.select") &&
		alEqual(xaAirOptLoopDefOp(c, fx), "l.val.bits")) {
		sa := xaAirOptLoopDefArgs(arg, fx)
		cv := alHead(xaAirOptLoopDefArgs(c, fx))
		ca := func() any { if alEqual(xaAirOptLoopDefOp(cv, fx), "l.select") { return xaAirOptLoopDefArgs(cv, fx) }; return nil }()
		return alAnd(
			(xaListLen(sa) == 3),
			func() any {
				return alAnd(
					(xaListLen(ca) == 3),
					func() any {
						return alAnd(
							alEqual(nth(0, sa), nth(0, ca)),
							func() any {
								return alAnd(
									xaAirOptLvMmtValPairP(nth(1, sa), nth(1, ca), lp, fx),
									func() any {
										return xaAirOptLvMmtValPairP(nth(2, sa), nth(2, ca), lp, fx)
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

// Whether untagged `i64` operand `u` represents the same value as tagged `val` operand `v`.
func xaAirOptLvMmtValPairP(u any, v any, lp any, fx any) any {
	if (alEqual(xaAirOptLoopDefOp(v, fx), "l.fix.word") &&
		alTruthy(xaAirOptLvMmtSelSameP(u, alHead(xaAirOptLoopDefArgs(v, fx)), lp, fx))) {
		return true
	} else if (alEqual(xaAirOptLoopDefOp(u, fx), "l.sar") &&
		alEqual(nth(1, xaAirOptLoopDefArgs(u, fx)), []any{alSym("imm-i"), 3}) &&
		alEqual(xaAirOptLoopDefOp(nth(0, xaAirOptLoopDefArgs(u, fx)), fx), "l.val.bits") &&
		alEqual(xaAirOptLvMmtUnwrapInv(
			alHead(xaAirOptLoopDefArgs(nth(0, xaAirOptLoopDefArgs(u, fx)), fx)),
			lp,
			fx,
			0,
		), xaAirOptLvMmtUnwrapInv(v, lp, fx, 0))) {
		return true
	} else if (pairp(u) &&
		alEq(alHead(u), alSym("imm-i")) &&
		numberp(nth(1, u)) &&
		((alEqual(xaAirOptLoopDefOp(v, fx), "h.const") && alEqual(alHead(xaAirOptLoopDefArgs(v, fx)), u)) ||
			(alTruthy(xaAirOptLicmVarP(v)) &&
				alTruthy(func() any {
					ve := alGet(alVecRef(fx, 2), nth(1, v))
					rg := func() any { if pairp(ve) { return xaAirOptBwRangeFact(nth(2, ve)) }; return nil }()
					return (pairp(rg) && alEqual(alHead(rg), nth(1, u)) && alEqual(alTail(rg), nth(1, u)))
				}())))) {
		return true
	} else {
		return nil
	}
}

// Resolves `i32` operand `b` (tagged `tag-p = t` or untagged `tag-p = nil`): diamond join parameter or `l.select`
// becomes `('mm vop A B)` (depth `d` left; integer min/max is exact in either operand order), else an i32 map leaf.
func xaAirOptLvMmtI32(b any, d int64, tagP any, lp any, iv any, fx any) any {
	if (!alTruthy(tagP)) {
		sl := xaAirOptLvMmtI32Sel(b, d, lp, iv, fx)
		if (!(sl == nil)) {
			return sl
		} else {
			return xaAirOptLvMapLeaf(b, "i32", "i32-vec", 4, nil, lp, iv, fx)
		}
	} else {
		pa := func() any { if alEqual(xaAirOptLoopDefOp(b, fx), "l.val.bits") { return alHead(xaAirOptLoopDefArgs(b, fx)) }; return nil }()
		hit := func() any { if ((d > 0) && alTruthy(xaAirOptLicmVarP(pa))) { return xaAirOptLvFindBparam(alVecRef(lp, 2), alVecRef(lp, 0), alVecRef(fx, 0), nth(1, pa)) }; return nil }()
		dm := func() any {
			if (!(hit == nil)) {
				return xaAirOptLvMmtDmd(alHead(hit), lp, fx)
			} else if ((d > 0) && (!(pa == nil)) && alEqual(xaAirOptLoopDefOp(pa, fx), "l.select")) {
				sa := xaAirOptLoopDefArgs(pa, fx)
				cm := func() any { if (xaListLen(sa) == 3) { return xaAirOptLvMmtCmp(nth(0, sa), fx) }; return nil }()
				if (cm == nil) {
					return nil
				} else {
					return []any{nth(0, cm), nth(1, cm), nth(2, cm), nth(1, sa), nth(2, sa)}
				}
			} else {
				return nil
			}
		}()
		if (!(dm == nil)) {
			return xaAirOptLvMmtI32Dm(dm, d, lp, iv, fx)
		} else if (!(hit == nil)) {
			return nil
		} else {
			return xaAirOptLvMapLeaf(b, "i32", "i32-vec", 4, true, lp, iv, fx)
		}
	}
}

