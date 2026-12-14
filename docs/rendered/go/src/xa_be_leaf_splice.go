// [Alien pure view (go) | 70 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Build `air-fn-name -> air-fn` map from a backend leaf index `idx` (`flbl -> (air-fn . mir-ir)`).
func xaBeLeafIdxFnMap(idx any) any {
	if (idx == nil) {
		return map[any]any{}
	} else {
		return xaBeLeafIdxFnMapKs(idx, mapKeys(idx), map[any]any{})
	}
}

func xaBeLeafIdxFnMapKs(idx any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		hit := alGet(idx, alHead(ks))
		return xaBeLeafIdxFnMapKs(
			idx,
			alTail(ks),
			func() any { if (pairp(hit) && (!(alHead(hit) == nil))) { return alPut(acc, alStr(xaAirFnName(alHead(hit))), alHead(hit)) }; return acc }(),
		)
	}
}

// True when opcode string op is a direct module-local call (`call` / `call.u`) or tailcall (`tailcall` / `tailcall.u`).
func xaBeLeafSpCallOpP(op any) any {
	return (alEqual(op, "call") || alEqual(op, "call.u"))
}

func xaBeLeafSpTcallOpP(op any) any {
	return (alEqual(op, "tailcall") || alEqual(op, "tailcall.u"))
}

// Callee name of a direct call/tailcall operand list `((imm-sym name) args...)`, or nil.
func xaBeLeafSpCalleeName(args any) any {
	if (pairp(args) && pairp(alHead(args)) && alEq(alHead(alHead(args)), alSym("imm-sym"))) {
		return alStr(nth(1, alHead(args)))
	} else {
		return nil
	}
}

// Fast O(n) predicate: true when AIR function fn contains any direct `call`, `call.u`, `tailcall`, or `tailcall.u`.
func xaBeLeafFnHasCallsP(fn any) any {
	blks := xaAirFnBlocks(fn)
	return xaBeLeafSpHasCallsBlks(blks, 0, xaAirVNblks(blks))
}

func xaBeLeafSpHasCallsBlks(blks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		blk := xaAirVBlkAt(blks, b)
		tm := xaAirBlkTerm(blk)
		return alOr(
			xaBeLeafSpTcallOpP(alStr(xaAirTermOp(tm))),
			func() any {
				return xaBeLeafSpHasCallsIs(xaAirBlkInsts(blk), 0, xaAirVNinsts(xaAirBlkInsts(blk)))
			},
		)
	}()) {
		return true
	} else {
		return xaBeLeafSpHasCallsBlks(blks, alWrap((b + 1)), nb)
	}
}

func xaBeLeafSpHasCallsIs(is any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaBeLeafSpCallOpP(alStr(xaAirInstOp(xaAirVInstAt(is, i))))) {
		return true
	} else {
		return xaBeLeafSpHasCallsIs(is, alWrap((i + 1)), n)
	}
}

// True when AIR function fn contains at least one `ret` terminator.
func xaBeLeafSpHasRetP(fn any) any {
	blks := xaAirFnBlocks(fn)
	return xaBeLeafSpHasRetBlks(blks, 0, xaAirVNblks(blks))
}

func xaBeLeafSpHasRetBlks(blks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else if alEqual(alStr(xaAirTermOp(xaAirBlkTerm(xaAirVBlkAt(blks, b)))), "ret") {
		return true
	} else {
		return xaBeLeafSpHasRetBlks(blks, alWrap((b + 1)), nb)
	}
}

// Normalized numeric bitmask (0 when nil).
func xaBeLeafSpMask(x any) any {
	if numberp(x) {
		return x
	} else {
		return 0
	}
}

// Build `ssa-name -> air-type-string` map for AIR function fn (params, block params, and instruction dsts).
func xaBeLeafSpValTys(fn any) any {
	m0 := xaBeLeafSpParamTys(xaAirFnParams(fn), map[any]any{})
	blks := xaAirFnBlocks(fn)
	return xaBeLeafSpBlkTys(blks, 0, xaAirVNblks(blks), m0)
}

func xaBeLeafSpParamTys(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeLeafSpParamTys(
			alTail(ps),
			alPut(m, xaAirVParamName(alHead(ps)), alStr(xaAirVParamType(alHead(ps)))),
		)
	}
}

func xaBeLeafSpBlkTys(blks any, b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := xaAirVBlkAt(blks, b)
		m1 := xaBeLeafSpParamTys(xaAirBlkParams(blk), m)
		is := xaAirBlkInsts(blk)
		return xaBeLeafSpBlkTys(blks, alWrap((b + 1)), nb, xaBeLeafSpInstTys(is, 0, xaAirVNinsts(is), m1))
	}
}

func xaBeLeafSpInstTys(is any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaBeLeafSpInstTys(
			is,
			alWrap((i + 1)),
			n,
			xaBeLeafSpDstTys(xaAirInstDsts(xaAirVInstAt(is, i)), m),
		)
	}
}

func xaBeLeafSpDstTys(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaBeLeafSpDstTys(
			alTail(ds),
			alPut(m, xaAirVDstName(alHead(ds)), alStr(xaAirVDstType(alHead(ds)))),
		)
	}
}

// AIR type string of operand o under val-type map vt, or "" when untyped/unsupported.
func xaBeLeafSpOpTy(o any, vt any) any {
	if (!pairp(o)) {
		return ""
	} else if alEq(alHead(o), alSym("var")) {
		if alHas(vt, nth(1, o)) {
			return alGet(vt, nth(1, o))
		} else {
			return ""
		}
	} else if alEq(alHead(o), alSym("imm-i")) {
		return "i64"
	} else if alEq(alHead(o), alSym("imm-f")) {
		return "f64"
	} else if (alEq(alHead(o), alSym("imm-nil")) || alEq(alHead(o), alSym("imm-t"))) {
		return "val"
	} else {
		return ""
	}
}

// True when call argument operands `aops` match callee parameter list `cparams` in exact arity and AIR type.
func xaBeLeafSpArgsMatchP(aops any, cparams any, vt any) any {
	if ((aops == nil) && (cparams == nil)) {
		return true
	} else if ((aops == nil) || (cparams == nil)) {
		return nil
	} else if alEqual(xaBeLeafSpOpTy(alHead(aops), vt), alStr(xaAirVParamType(alHead(cparams)))) {
		return xaBeLeafSpArgsMatchP(alTail(aops), alTail(cparams), vt)
	} else {
		return nil
	}
}

// True when callee fn is structurally eligible to be spliced into root-fn (zero cap/effect widening, exact-arity
// single or multi-value return, non-privileged, non-variadic, non-entry, non-empty blocks whose entry params match).
func xaBeLeafSpTyList(rs any, acc any) any {
	if (rs == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafSpTyList(alTail(rs), alCons(alStr(alHead(rs)), acc))
	}
}

func xaBeLeafSpDstsMatchRetsP(ds any, rs any) any {
	if ((ds == nil) && (rs == nil)) {
		return true
	} else if ((ds == nil) || (rs == nil)) {
		return nil
	} else if alEqual(alStr(xaAirVDstType(alHead(ds))), alStr(alHead(rs))) {
		return xaBeLeafSpDstsMatchRetsP(alTail(ds), alTail(rs))
	} else {
		return nil
	}
}

func xaBeLeafSpDstsParams(ds any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafSpDstsParams(
			alTail(ds),
			alCons([]any{xaAirVDstName(alHead(ds)), xaAirVDstType(alHead(ds)), nil}, acc),
		)
	}
}

func xaBeLeafSpCalleeOkP(callee any, rootCaps any, rootEff any) any {
	at := xaAirFnAttrs(callee)
	cc := xaBeLeafSpMask(xaAirFnCaps(callee))
	ce := xaBeLeafSpMask(xaAirFnEffects(callee))
	rs := xaAirFnRets(callee)
	blks := xaAirFnBlocks(callee)
	return (pairp(rs) &&
		(xaAirVNblks(blks) > 0) &&
		alEqual(xaBeX64LeafNames(xaAirFnParams(callee), nil), xaBeX64LeafNames(xaAirBlkParams(xaAirVBlkAt(blks, 0)), nil)) &&
		(!(alTruthy(xaAirVHasAttrP(at, "privileged")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "no-tc")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "noguard")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "var-results")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "entry")))) &&
		((cc & rootCaps) == cc) &&
		((ce & rootEff) == ce))
}

// Validate a direct `call` / `call.u` instruction against fn-map and caller caps/effects; return callee name or nil.
func xaBeLeafSpCallCallee(ins any, fm any, vt any, rc any, re any) any {
	as := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	cn := xaBeLeafSpCalleeName(as)
	cfn := func() any { if (alTruthy(cn) && alHas(fm, cn)) { return alGet(fm, cn) }; return nil }()
	if (alTruthy(cfn) &&
		pairp(ds) &&
		alTruthy(xaBeLeafSpCalleeOkP(cfn, rc, re)) &&
		alTruthy(xaBeLeafSpDstsMatchRetsP(ds, xaAirFnRets(cfn))) &&
		alTruthy(xaBeLeafSpArgsMatchP(alTail(as), xaAirFnParams(cfn), vt))) {
		return cn
	} else {
		return nil
	}
}

// Validate a direct `tailcall` / `tailcall.u` terminator; return callee name or nil.
func xaBeLeafSpTcallCallee(tm any, fm any, vt any, rtys any, rc any, re any) any {
	as := xaAirTermArgs(tm)
	cn := xaBeLeafSpCalleeName(as)
	cfn := func() any { if (alTruthy(cn) && alHas(fm, cn)) { return alGet(fm, cn) }; return nil }()
	if (alTruthy(cfn) &&
		(xaAirVGetAttr(xaAirTermAttrs(tm), "ret-guard") == nil) &&
		alTruthy(xaBeLeafSpCalleeOkP(cfn, rc, re)) &&
		alEqual(xaBeLeafSpTyList(xaAirFnRets(cfn), nil), rtys) &&
		alTruthy(xaBeLeafSpArgsMatchP(alTail(as), xaAirFnParams(cfn), vt))) {
		return cn
	} else {
		return nil
	}
}

// Build an iterative reachability-DFS frame `#(nm fn blks bidx vt rtys work seen rblks sites may-ret cur-b cur-i)`
// for function nm, or 'fail when its signature or block table is malformed.
func xaBeLeafSpMkFrame(nm any, fn any) any {
	frets := xaAirFnRets(fn)
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	bidx := func() any { if (pairp(frets) && (nb > 0)) { return xaBeLeafIvCfgNames(blks, 0, nb, map[any]any{}) }; return alSym("fail") }()
	if alEq(bidx, alSym("fail")) {
		return alSym("fail")
	} else {
		return []any{
			nm,
			fn,
			blks,
			bidx,
			xaBeLeafSpValTys(fn),
			xaBeLeafSpTyList(frets, nil),
			[]any{0},
			alPut(map[any]any{}, 0, true),
			map[any]any{},
			nil,
			nil,
			nil,
			0,
		}
	}
}

// Clone frame fr with updated mutable scan fields.
func xaBeLeafSpFrSet(fr any, work any, seen any, rblks any, sites any, mr any, cb any, ci any) any {
	return []any{
		alVecRef(fr, 0),
		alVecRef(fr, 1),
		alVecRef(fr, 2),
		alVecRef(fr, 3),
		alVecRef(fr, 4),
		alVecRef(fr, 5),
		work,
		seen,
		rblks,
		sites,
		mr,
		cb,
		ci,
	}
}

// Enqueue unseen successor block indices of terminator refs rs into `(work . seen)`, or 'fail on an unknown target.
func xaBeLeafSpEnqRefs(rs any, bidx any, work any, seen any) any {
	if (rs == nil) {
		return alCons(work, seen)
	} else if (!(alHas(bidx, nth(1, alHead(rs))))) {
		return alSym("fail")
	} else {
		idx := alGet(bidx, nth(1, alHead(rs)))
		if alHas(seen, idx) {
			return xaBeLeafSpEnqRefs(alTail(rs), bidx, work, seen)
		} else {
			return xaBeLeafSpEnqRefs(alTail(rs), bidx, alCons(idx, work), alPut(seen, idx, true))
		}
	}
}

// Demand-driven entry-reachability DFS over the acyclic helper DAG from root-fn (O(V+E), zero upfront expansion):
// returns `(topo sites-map may-ret-map rblks-map)` (topo bottom-up, callees strictly before callers, root-fn last;
// `rblks-map` maps each reachable block index to `'full` or `('cut . call-inst-idx)` when a non-returning call cuts
// off the remainder of that block) or 'fail on any reachable cycle or ineligible call site.
func xaBeLeafSpDag(rootFn any, fnMap any) any {
	rnm := alStr(xaAirFnName(rootFn))
	rrets := xaAirFnRets(rootFn)
	rc := xaBeLeafSpMask(xaAirFnCaps(rootFn))
	re := xaBeLeafSpMask(xaAirFnEffects(rootFn))
	fm1 := alPut(fnMap, rnm, rootFn)
	fr0 := func() any { if (pairp(rrets) && (alTail(rrets) == nil)) { return xaBeLeafSpMkFrame(rnm, rootFn) }; return alSym("fail") }()
	if alEq(fr0, alSym("fail")) {
		return alSym("fail")
	} else {
		return xaBeLeafSpDfs(
			[]any{fr0},
			fm1,
			rc,
			re,
			alPut(map[any]any{}, rnm, true),
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
		)
	}
}

func xaBeLeafSpDfs(stk any, fm any, rc any, re any, grey any, black any, sm any, rm any, bmR any, topo any) any {
	if (stk == nil) {
		return []any{reverse(topo), sm, rm, bmR}
	} else {
		fr := alHead(stk)
		rest := alTail(stk)
		nm := alVecRef(fr, 0)
		blks := alVecRef(fr, 2)
		work := alVecRef(fr, 6)
		seen := alVecRef(fr, 7)
		rblks := alVecRef(fr, 8)
		sites := alVecRef(fr, 9)
		mr := alVecRef(fr, 10)
		cb := alVecRef(fr, 11)
		ci := alVecRef(fr, 12)
		if (cb == nil) {
			if (work == nil) {
				return xaBeLeafSpDfs(
					rest,
					fm,
					rc,
					re,
					alDel(grey, nm),
					alPut(black, nm, true),
					alPut(sm, nm, reverse(sites)),
					alPut(rm, nm, mr),
					alPut(bmR, nm, rblks),
					alCons(nm, topo),
				)
			} else {
				return xaBeLeafSpDfs(
					alCons(xaBeLeafSpFrSet(fr, alTail(work), seen, rblks, sites, mr, alHead(work), 0), rest),
					fm,
					rc,
					re,
					grey,
					black,
					sm,
					rm,
					bmR,
					topo,
				)
			}
		} else if (ci >= 0) {
			return xaBeLeafSpDfsInst(
				stk,
				fr,
				rest,
				blks,
				work,
				seen,
				rblks,
				sites,
				mr,
				cb,
				ci,
				fm,
				rc,
				re,
				grey,
				black,
				sm,
				rm,
				bmR,
				topo,
			)
		} else {
			return xaBeLeafSpDfsTerm(
				stk,
				fr,
				rest,
				blks,
				work,
				seen,
				rblks,
				sites,
				mr,
				cb,
				fm,
				rc,
				re,
				grey,
				black,
				sm,
				rm,
				bmR,
				topo,
			)
		}
	}
}

func xaBeLeafSpDfsInst(stk any, fr any, rest any, blks any, work any, seen any, rblks any, sites any, mr any, cb any, ci any, fm any, rc any, re any, grey any, black any, sm any, rm any, bmR any, topo any) any {
	is := xaAirBlkInsts(xaAirVBlkAt(blks, cb))
	n := xaAirVNinsts(is)
	if (ci >= n) {
		return xaBeLeafSpDfs(
			alCons(xaBeLeafSpFrSet(fr, work, seen, rblks, sites, mr, cb, -1), rest),
			fm,
			rc,
			re,
			grey,
			black,
			sm,
			rm,
			bmR,
			topo,
		)
	} else {
		ins := xaAirVInstAt(is, ci)
		op := alStr(xaAirInstOp(ins))
		if (!alTruthy(xaBeLeafSpCallOpP(op))) {
			return xaBeLeafSpDfs(
				alCons(xaBeLeafSpFrSet(fr, work, seen, rblks, sites, mr, cb, alWrap((ci + 1))), rest),
				fm,
				rc,
				re,
				grey,
				black,
				sm,
				rm,
				bmR,
				topo,
			)
		} else {
			cn := xaBeLeafSpCallCallee(ins, fm, alVecRef(fr, 4), rc, re)
			if ((cn == nil) || alHas(grey, cn)) {
				return alSym("fail")
			} else if (!(alHas(black, cn))) {
				nfr := xaBeLeafSpMkFrame(cn, alGet(fm, cn))
				if alEq(nfr, alSym("fail")) {
					return alSym("fail")
				} else {
					return xaBeLeafSpDfs(alCons(nfr, stk), fm, rc, re, alPut(grey, cn, true), black, sm, rm, bmR, topo)
				}
			} else if alTruthy(alGet(rm, cn)) {
				return xaBeLeafSpDfs(
					alCons(xaBeLeafSpFrSet(
						fr,
						work,
						seen,
						rblks,
						alCons(alCons(alSym("call"), cn), sites),
						mr,
						cb,
						alWrap((ci + 1)),
					), rest),
					fm,
					rc,
					re,
					grey,
					black,
					sm,
					rm,
					bmR,
					topo,
				)
			} else {
				return xaBeLeafSpDfs(
					alCons(xaBeLeafSpFrSet(
						fr,
						work,
						seen,
						alPut(rblks, cb, alCons(alSym("cut"), ci)),
						alCons(alCons(alSym("call"), cn), sites),
						mr,
						nil,
						0,
					), rest),
					fm,
					rc,
					re,
					grey,
					black,
					sm,
					rm,
					bmR,
					topo,
				)
			}
		}
	}
}

func xaBeLeafSpDfsTerm(stk any, fr any, rest any, blks any, work any, seen any, rblks any, sites any, mr any, cb any, fm any, rc any, re any, grey any, black any, sm any, rm any, bmR any, topo any) any {
	tm := xaAirBlkTerm(xaAirVBlkAt(blks, cb))
	op := alStr(xaAirTermOp(tm))
	if alTruthy(xaBeLeafSpTcallOpP(op)) {
		cn := xaBeLeafSpTcallCallee(tm, fm, alVecRef(fr, 4), alVecRef(fr, 5), rc, re)
		if ((cn == nil) || alHas(grey, cn)) {
			return alSym("fail")
		} else if (!(alHas(black, cn))) {
			nfr := xaBeLeafSpMkFrame(cn, alGet(fm, cn))
			if alEq(nfr, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafSpDfs(alCons(nfr, stk), fm, rc, re, alPut(grey, cn, true), black, sm, rm, bmR, topo)
			}
		} else {
			return xaBeLeafSpDfs(
				alCons(xaBeLeafSpFrSet(
					fr,
					work,
					seen,
					alPut(rblks, cb, alSym("full")),
					alCons(alCons(alSym("tail"), cn), sites),
					alOr(mr, func() any { return alGet(rm, cn) }),
					nil,
					0,
				), rest),
				fm,
				rc,
				re,
				grey,
				black,
				sm,
				rm,
				bmR,
				topo,
			)
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{"tailcall.clo", "tailcall.rt", "h.catch-ret"})) {
		return alSym("fail")
	} else if alEqual(op, "ret") {
		return xaBeLeafSpDfs(
			alCons(xaBeLeafSpFrSet(fr, work, seen, alPut(rblks, cb, alSym("full")), sites, true, nil, 0), rest),
			fm,
			rc,
			re,
			grey,
			black,
			sm,
			rm,
			bmR,
			topo,
		)
	} else {
		enq := xaBeLeafSpEnqRefs(xaBeLeafIvTermRefs(tm), alVecRef(fr, 3), work, seen)
		if alEq(enq, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafSpDfs(
				alCons(xaBeLeafSpFrSet(
					fr,
					alHead(enq),
					alTail(enq),
					alPut(rblks, cb, alSym("full")),
					sites,
					mr,
					nil,
					0,
				), rest),
				fm,
				rc,
				re,
				grey,
				black,
				sm,
				rm,
				bmR,
				topo,
			)
		}
	}
}

// Reachable `(blocks . insts)` counts of AIR function fn under reachability map rblks (cut blocks count only `0..cut`).
func xaBeLeafSpReachCounts(blks any, b any, nb any, rblks any, nb0 any, ni0 any) any {
	if (b >= nb) {
		return alCons(nb0, ni0)
	} else if (!(alHas(rblks, b))) {
		return xaBeLeafSpReachCounts(blks, alWrap((b + 1)), nb, rblks, nb0, ni0)
	} else {
		st := alGet(rblks, b)
		cnt := func() any { if alEq(st, alSym("full")) { return xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blks, b))) }; return alWrap((alTail(st) + 1)) }()
		return xaBeLeafSpReachCounts(blks, alWrap((b + 1)), nb, rblks, alWrap((nb0 + 1)), alWrap((ni0 + cnt)))
	}
}

// Exact O(V+E) reachability-aware transitive spliced block and instruction count DP over bottom-up topo (prevents
// exponential blowup on diamond helper DAGs and ignores unreachable blocks/suffixes): true iff every reachable splice
// stays within the pre-unbox admission caps (`<= 512` blocks, `<= 2560` insts); the tight emitted-clone cap
// (`<= 96` blocks, `<= 640` insts) is enforced post-unbox after dead cold-block pruning and jump-chain merging.
func xaBeLeafSpSizeOkP(topo any, sm any, rm any, bmR any, fm any) any {
	return xaBeLeafSpSizeDp(topo, sm, rm, bmR, fm, map[any]any{}, map[any]any{})
}

func xaBeLeafSpSizeDp(topo any, sm any, rm any, bmR any, fm any, bm any, im any) any {
	if (topo == nil) {
		return true
	} else {
		nm := alHead(topo)
		fn := alGet(fm, nm)
		blks := xaAirFnBlocks(fn)
		rc := xaBeLeafSpReachCounts(blks, 0, xaAirVNblks(blks), alGet(bmR, nm), 0, 0)
		tot := xaBeLeafSpSumSites(alGet(sm, nm), bm, im, rm, alHead(rc), alTail(rc))
		if ((alHead(tot) > xaBeLeafUbPreMaxBlks()) || (alTail(tot) > xaBeLeafUbPreMaxInsts())) {
			return nil
		} else {
			return xaBeLeafSpSizeDp(
				alTail(topo),
				sm,
				rm,
				bmR,
				fm,
				alPut(bm, nm, alHead(tot)),
				alPut(im, nm, alTail(tot)),
			)
		}
	}
}

func xaBeLeafSpSumSites(ss any, bm any, im any, rm any, nb any, ni any) any {
	if (ss == nil) {
		return alCons(nb, ni)
	} else {
		k := alHead(alHead(ss))
		cn := alTail(alHead(ss))
		cb := alGet(bm, cn)
		ci := alGet(im, cn)
		chr := alGet(rm, cn)
		if alEq(k, alSym("call")) {
			return xaBeLeafSpSumSites(
				alTail(ss),
				bm,
				im,
				rm,
				alWrap((nb + alWrap((cb + func() any { if alTruthy(chr) { return 1 }; return 0 }())))),
				alWrap((alWrap((ni - 1)) + ci)),
			)
		} else {
			return xaBeLeafSpSumSites(alTail(ss), bm, im, rm, alWrap((nb + cb)), alWrap((ni + ci)))
		}
	}
}

// Collect all existing block names and SSA names across every function in topo.
func xaBeLeafSpAllNames(topo any, fm any, acc any) any {
	if (topo == nil) {
		return acc
	} else {
		return xaBeLeafSpAllNames(alTail(topo), fm, xaBeLeafSpFnNames(alGet(fm, alHead(topo)), acc))
	}
}

func xaBeLeafSpFnNames(fn any, acc any) any {
	a1 := xaRevPrepend(xaBeX64LeafNames(xaAirFnParams(fn), nil), acc)
	blks := xaAirFnBlocks(fn)
	return xaBeLeafSpBlkNames(blks, 0, xaAirVNblks(blks), a1)
}

func xaBeLeafSpBlkNames(blks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := xaAirVBlkAt(blks, b)
		a1 := alCons(xaAirBlkName(blk), xaRevPrepend(xaBeX64LeafNames(xaAirBlkParams(blk), nil), acc))
		is := xaAirBlkInsts(blk)
		return xaBeLeafSpBlkNames(blks, alWrap((b + 1)), nb, xaBeLeafSpInstNames(is, 0, xaAirVNinsts(is), a1))
	}
}

func xaBeLeafSpInstNames(is any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeLeafSpInstNames(
			is,
			alWrap((i + 1)),
			n,
			xaRevPrepend(xaBeX64LeafNames(xaAirInstDsts(xaAirVInstAt(is, i)), nil), acc),
		)
	}
}

// True when no name of names starts with prefix pfx.
func xaBeLeafSpPfxFreeP(pfx any, names any) any {
	if (names == nil) {
		return true
	} else if (stringp(alHead(names)) &&
		(alLen(alHead(names)) >= alLen(pfx)) &&
		alTruthy(stringEqAt(alHead(names), 0, pfx))) {
		return nil
	} else {
		return xaBeLeafSpPfxFreeP(pfx, alTail(names))
	}
}

// Allocate the next globally disjoint prefix pair `(pfx join-name next-k)` (`_li<k>_` and `_lj<k>_join`) from
// counter k; neither prefix matches any original name, and `_lj` can never collide with any `_li`-prefixed callee block.
func xaBeLeafSpNextPfx(k any, used any) any {
	pfx := alCat("_li", alStr(k), "_")
	jpfx := alCat("_lj", alStr(k), "_")
	if (alTruthy(xaBeLeafSpPfxFreeP(pfx, used)) && alTruthy(xaBeLeafSpPfxFreeP(jpfx, used))) {
		return []any{pfx, alCat(jpfx, "join"), alWrap((k + 1))}
	} else {
		return xaBeLeafSpNextPfx(alWrap((k + 1)), used)
	}
}

// Rename a `blk-ref` operand with prefix pfx.
func xaBeLeafSpRenBref(o any, pfx any) any {
	if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
		return []any{alSym("blk-ref"), alCat(pfx, nth(1, o)), xaBeLeafSpRenOps(nth(2, o), pfx, nil)}
	} else {
		return o
	}
}

// Rename one operand with prefix pfx (renames `var`, `blk-ref` target + args, `sw-arm` target + args; keeps all
// immediates, symbols, types, facts, and data labels verbatim).
func xaBeLeafSpRenOp(o any, pfx any) any {
	if (!pairp(o)) {
		return o
	} else if alEq(alHead(o), alSym("var")) {
		return []any{alSym("var"), alCat(pfx, nth(1, o))}
	} else if alEq(alHead(o), alSym("blk-ref")) {
		return xaBeLeafSpRenBref(o, pfx)
	} else if alEq(alHead(o), alSym("sw-arm")) {
		return []any{alSym("sw-arm"), nth(1, o), xaBeLeafSpRenBref(nth(2, o), pfx)}
	} else {
		return o
	}
}

func xaBeLeafSpRenOps(os any, pfx any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafSpRenOps(alTail(os), pfx, alCons(xaBeLeafSpRenOp(alHead(os), pfx), acc))
	}
}

// Rename block/function parameters with prefix pfx, stripping AIR facts to nil (interval domain never trusts facts).
func xaBeLeafSpRenParams(ps any, pfx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafSpRenParams(
			alTail(ps),
			pfx,
			alCons([]any{alCat(pfx, xaAirVParamName(alHead(ps))), xaAirVParamType(alHead(ps)), nil}, acc),
		)
	}
}

// Rename instruction destinations with prefix pfx.
func xaBeLeafSpRenDsts(ds any, pfx any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafSpRenDsts(
			alTail(ds),
			pfx,
			alCons([]any{alCat(pfx, xaAirVDstName(alHead(ds))), xaAirVDstType(alHead(ds))}, acc),
		)
	}
}

// Rename instructions of a callee block with prefix pfx, stripping instruction facts to nil (preserving attrs).
func xaBeLeafSpRenInsts(is any, i any, n any, pfx any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := xaAirVInstAt(is, i)
		return xaBeLeafSpRenInsts(
			is,
			alWrap((i + 1)),
			n,
			pfx,
			alCons(xaAirMkInst(
				xaBeLeafSpRenDsts(xaAirInstDsts(ins), pfx, nil),
				xaAirInstOp(ins),
				xaBeLeafSpRenOps(xaAirInstArgs(ins), pfx, nil),
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// Rename a callee terminator with prefix pfx; when join-blk is non-nil (non-tail splice), rewrite `(ret v)` to
// `(jump join-blk (rename v))`.
func xaBeLeafSpRenTerm(tm any, pfx any, joinBlk any) any {
	op := alStr(xaAirTermOp(tm))
	ta := xaAirTermArgs(tm)
	if (stringp(joinBlk) && alEqual(op, "ret")) {
		return xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), joinBlk, xaBeLeafSpRenOps(ta, pfx, nil)}},
			xaAirTermSrc(tm),
			nil,
		)
	} else {
		return xaAirMkTerm(
			xaAirTermOp(tm),
			xaBeLeafSpRenOps(ta, pfx, nil),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
	}
}

// Clone every block of callee into block-record list `(rb ...)` prefixed by pfx under continuation join-blk (nil for
// tail splice, string for non-tail splice).
func xaBeLeafSpCloneCallee(callee any, pfx any, joinBlk any) any {
	blks := xaAirFnBlocks(callee)
	return xaBeLeafSpCloneBlks(blks, 0, xaAirVNblks(blks), pfx, joinBlk, nil)
}

func xaBeLeafSpCloneBlks(blks any, b any, nb any, pfx any, joinBlk any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := xaAirVBlkAt(blks, b)
		is := xaAirBlkInsts(blk)
		return xaBeLeafSpCloneBlks(
			blks,
			alWrap((b + 1)),
			nb,
			pfx,
			joinBlk,
			alCons(xaBeLeafRbMk(
				alCat(pfx, xaAirBlkName(blk)),
				xaBeLeafSpRenParams(xaAirBlkParams(blk), pfx, nil),
				xaBeLeafSpRenInsts(is, 0, xaAirVNinsts(is), pfx, nil),
				xaBeLeafSpRenTerm(xaAirBlkTerm(blk), pfx, joinBlk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Split instruction list `is` at the first `call` / `call.u`: `(pre call-inst post)` or nil.
func xaBeLeafSpSplitCall(is any, pre any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(xaBeLeafSpCallOpP(alStr(xaAirInstOp(alHead(is))))) {
		return []any{reverse(pre), alHead(is), alTail(is)}
	} else {
		return xaBeLeafSpSplitCall(alTail(is), alCons(alHead(is), pre))
	}
}

// Convert reachable blocks of AIR function fn (under reachability map rblks) to replay block records `(rb ...)`,
// truncating any block cut by a non-returning call right after that call instruction.
func xaBeLeafSpReachRbsOf(fn any, rblks any) any {
	blks := xaAirFnBlocks(fn)
	return xaBeLeafSpReachRbsLoop(blks, 0, xaAirVNblks(blks), rblks, nil)
}

func xaBeLeafSpReachRbsLoop(blks any, b any, nb any, rblks any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else if (!(alHas(rblks, b))) {
		return xaBeLeafSpReachRbsLoop(blks, alWrap((b + 1)), nb, rblks, acc)
	} else {
		blk := xaAirVBlkAt(blks, b)
		is := xaAirBlkInsts(blk)
		st := alGet(rblks, b)
		lim := func() any { if alEq(st, alSym("full")) { return xaAirVNinsts(is) }; return alWrap((alTail(st) + 1)) }()
		return xaBeLeafSpReachRbsLoop(
			blks,
			alWrap((b + 1)),
			nb,
			rblks,
			alCons(xaBeLeafRbMk(
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaBeLeafRwInstsList(is, 0, lim, nil),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Splice all reachable direct calls/tailcalls in caller using already-spliced reachable callees `smap`: returns
// `(spliced-fn next-k recs)` or 'fail. Non-returning callees omit dead joins and cut suffixes before scanning.
func xaBeLeafSpInlineFn(caller any, rblks any, smap any, used any, k any) any {
	res := xaBeLeafSpScanBlks(xaBeLeafSpReachRbsOf(caller, rblks), smap, used, k, nil, nil)
	f1 := xaBeLeafSpBuildFn(caller, nth(0, res))
	if alTruthy(xaBeLeafSpVerify(caller, f1, nth(2, res))) {
		return []any{f1, nth(1, res), nth(2, res)}
	} else {
		return alSym("fail")
	}
}

// Process pending block queue `wl`: split non-tail `call`/`call.u` (re-queuing the join block so multiple calls in
// one block splice sequentially) and rewrite `tailcall`/`tailcall.u`.
func xaBeLeafSpScanBlks(wl any, smap any, used any, k any, out any, recs any) any {
	if (wl == nil) {
		return []any{reverse(out), k, reverse(recs)}
	} else {
		b := alHead(wl)
		rest := alTail(wl)
		sp := xaBeLeafSpSplitCall(xaBeLeafRbInsts(b), nil)
		if (!(sp == nil)) {
			ci := nth(1, sp)
			as := xaAirInstArgs(ci)
			ds := xaAirInstDsts(ci)
			cn := xaBeLeafSpCalleeName(as)
			cfn := alGet(smap, cn)
			e0 := xaAirBlkName(xaAirVBlkAt(xaAirFnBlocks(cfn), 0))
			pk := xaBeLeafSpNextPfx(k, used)
			pfx := nth(0, pk)
			k1 := nth(2, pk)
			hr := xaBeLeafSpHasRetP(cfn)
			jn := func() any { if alTruthy(hr) { return nth(1, pk) }; return nil }()
			top := xaBeLeafRbMk(
				xaBeLeafRbName(b),
				xaBeLeafRbParams(b),
				nth(0, sp),
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), alCat(pfx, e0), alTail(as)}},
					xaAirInstSrc(ci),
					nil,
				),
				xaBeLeafRbAttrs(b),
			)
			cln := xaBeLeafSpCloneCallee(cfn, pfx, jn)
			jb := func() any {
				if alTruthy(hr) {
					return xaBeLeafRbMk(
						jn,
						xaBeLeafSpDstsParams(ds, nil),
						nth(2, sp),
						xaBeLeafRbTerm(b),
						func() any { if alTruthy(xaBeLeafRwColdP(b)) { return []any{"cold"} }; return nil }(),
					)
				} else {
					return nil
				}
			}()
			rec := []any{
				pfx,
				cfn,
				xaBeLeafRbName(b),
				alTail(as),
				func() any { if alTruthy(hr) { return jn }; return alSym("no-ret") }(),
			}
			return xaBeLeafSpScanBlks(
				func() any { if alTruthy(hr) { return alCons(jb, rest) }; return rest }(),
				smap,
				used,
				k1,
				xaRevPrepend(cln, alCons(top, out)),
				alCons(rec, recs),
			)
		} else if alTruthy(xaBeLeafSpTcallOpP(xaBeLeafRwTop(b))) {
			tm := xaBeLeafRbTerm(b)
			as := xaAirTermArgs(tm)
			cn := xaBeLeafSpCalleeName(as)
			cfn := alGet(smap, cn)
			e0 := xaAirBlkName(xaAirVBlkAt(xaAirFnBlocks(cfn), 0))
			pk := xaBeLeafSpNextPfx(k, used)
			pfx := nth(0, pk)
			k1 := nth(2, pk)
			top := xaBeLeafRbMk(
				xaBeLeafRbName(b),
				xaBeLeafRbParams(b),
				xaBeLeafRbInsts(b),
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), alCat(pfx, e0), alTail(as)}},
					xaAirTermSrc(tm),
					nil,
				),
				xaBeLeafRbAttrs(b),
			)
			cln := xaBeLeafSpCloneCallee(cfn, pfx, nil)
			rec := []any{pfx, cfn, xaBeLeafRbName(b), alTail(as), nil}
			return xaBeLeafSpScanBlks(rest, smap, used, k1, xaRevPrepend(cln, alCons(top, out)), alCons(rec, recs))
		} else {
			return xaBeLeafSpScanBlks(rest, smap, used, k, alCons(b, out), recs)
		}
	}
}

// Rebuild AIR-L function from caller header and block-record list rbs (keeping caller effects/caps/attrs verbatim).
func xaBeLeafSpBuildFn(caller any, rbs any) any {
	bv := xaAirListToVec(xaBeLeafSpMkBlks(rbs, 0, nil))
	f0 := xaAirMkFn(
		xaAirFnName(caller),
		xaAirFnParams(caller),
		xaAirFnRets(caller),
		xaAirFnEffects(caller),
		xaAirFnCaps(caller),
		bv,
		nil,
		nil,
		nil,
		xaAirFnAttrs(caller),
	)
	return xaAirOptRebuildFn(f0, bv)
}

func xaBeLeafSpMkBlks(rbs any, i any, acc any) any {
	if (rbs == nil) {
		return reverse(acc)
	} else {
		b := alHead(rbs)
		return xaBeLeafSpMkBlks(
			alTail(rbs),
			alWrap((i + 1)),
			alCons(xaAirMkBlk(
				i,
				xaBeLeafRbName(b),
				xaBeLeafRbParams(b),
				xaAirListToVec(xaBeLeafRbInsts(b)),
				xaBeLeafRbTerm(b),
				xaBeLeafRbAttrs(b),
			), acc),
		)
	}
}

// Exact equality of a block's instruction vector `iv` and an expected instruction list `es` (dsts, op, args, attrs).
func xaBeLeafSpInstsEqP(iv any, es any) any {
	return xaBeLeafSpInstsEqLoop(iv, 0, xaAirVNinsts(iv), es)
}

func xaBeLeafSpInstsEqLoop(iv any, i any, n any, es any) any {
	if (i >= n) {
		return (es == nil)
	} else if (es == nil) {
		return nil
	} else if alEqual(xaBeLeafUbInstKey(xaAirVInstAt(iv, i)), xaBeLeafUbInstKey(alHead(es))) {
		return xaBeLeafSpInstsEqLoop(iv, alWrap((i + 1)), n, alTail(es))
	} else {
		return nil
	}
}

// Exact equality of two raw AIR terminators (op, args, attrs).
func xaBeLeafSpRawTermEqP(a any, b any) any {
	return (alEqual(alStr(xaAirTermOp(a)), alStr(xaAirTermOp(b))) &&
		alEqual(xaAirTermArgs(a), xaAirTermArgs(b)) &&
		alEqual(xaAirTermAttrs(a), xaAirTermAttrs(b)))
}

// Independent post-splice correspondence verifier (Section 3.7): checks exact caller header preservation, size caps,
// zero remaining calls/tailcalls, well-formed all-reachable reducible CFG, exact presence and instruction/edge
// correspondence of EVERY splice record and cloned callee block (zero silently skipped missing blocks!), and an
// independent entry-reachability walk of `caller` establishing an exact bijection between reachable caller/join/clone
// blocks (pruning ONLY blocks provably unreachable from caller entry or after verified zero-ret calls) and `f`.
func xaBeLeafSpVerify(caller any, f any, recs any) any {
	hdrOk := alAnd(
		alEqual(alStr(xaAirFnName(f)), alStr(xaAirFnName(caller))),
		func() any {
			return alAnd(
				alEqual(xaAirFnParams(f), xaAirFnParams(caller)),
				func() any {
					return alAnd(
						alEqual(xaAirFnRets(f), xaAirFnRets(caller)),
						func() any {
							return alAnd(
								alEqual(xaAirFnEffects(f), xaAirFnEffects(caller)),
								func() any {
									return alAnd(
										alEqual(xaAirFnCaps(f), xaAirFnCaps(caller)),
										func() any {
											return alAnd(
												alEqual(xaAirFnAttrs(f), xaAirFnAttrs(caller)),
												func() any {
													return alAnd(xaBeLeafUbPreSizeOkP(f), func() any { return (!alTruthy(xaBeLeafFnHasCallsP(f))) })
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
	cfg := func() any { if alTruthy(hdrOk) { return xaBeLeafIvCfg(f) }; return alSym("fail") }()
	if alEq(cfg, alSym("fail")) {
		return nil
	} else {
		fblks := xaAirFnBlocks(f)
		nf := xaAirVNblks(fblks)
		cblks := xaAirFnBlocks(caller)
		rpo := xaBeLeafIvRpo(cfg)
		pos := xaBeLeafIvRpoPos(rpo, 0, map[any]any{})
		idom := xaBeLeafIvIdom(cfg, rpo, pos)
		bm := xaBeLeafUbBlkIndex(fblks, 0, map[any]any{})
		rv := func() any {
			if ((nf > 0) &&
				(xaAirVNblks(cblks) > 0) &&
				(xaListLen(rpo) == nf) &&
				alEqual(xaAirBlkName(xaAirVBlkAt(fblks, 0)), xaAirBlkName(xaAirVBlkAt(cblks, 0))) &&
				alTruthy(xaBeLeafIvReducibleP(cfg, rpo, pos, idom))) {
				return xaBeLeafSpVerifyRecs(recs, bm, map[any]any{}, map[any]any{}, map[any]any{})
			} else {
				return alSym("fail")
			}
		}()
		if alEq(rv, alSym("fail")) {
			return nil
		} else {
			return xaBeLeafSpVerifyCaller(caller, f, bm, nth(0, rv), nth(1, rv), nf)
		}
	}
}

// Verify every splice record in `recs`: unique `cblk` and `pfx`, call-site entry jump MUST exist in `bm`, callee is
// call-free with all blocks reachable, `cont` matches callee's reachable `ret` summary, and EVERY cloned callee block
// MUST exist in `bm` with exact renamed params, instructions, and terminator. Returns `(rmap cseen)` or 'fail.
func xaBeLeafSpVerifyRecs(recs any, bm any, rmap any, pfxs any, cseen any) any {
	if (recs == nil) {
		return []any{rmap, cseen}
	} else {
		rec := alHead(recs)
		pfx := nth(0, rec)
		callee := nth(1, rec)
		cblk := nth(2, rec)
		cargs := nth(3, rec)
		cont := nth(4, rec)
		if ((!stringp(pfx)) ||
			(!stringp(cblk)) ||
			alHas(pfxs, pfx) ||
			alHas(rmap, cblk) ||
			(!(alHas(bm, cblk))) ||
			alTruthy(xaBeLeafFnHasCallsP(callee))) {
			return alSym("fail")
		} else {
			ccfg := xaBeLeafIvCfg(callee)
			cblks := xaAirFnBlocks(callee)
			nc := xaAirVNblks(cblks)
			hr := func() any { if alEq(ccfg, alSym("fail")) { return nil }; return xaBeLeafSpHasRetP(callee) }()
			contOk := func() any {
				if (cont == nil) {
					return true
				} else if alEq(cont, alSym("no-ret")) {
					return (!alTruthy(hr))
				} else if stringp(cont) {
					return alAnd(hr, func() any { return alHas(bm, cont) })
				} else {
					return nil
				}
			}()
			e0 := func() any { if (nc > 0) { return xaAirBlkName(xaAirVBlkAt(cblks, 0)) }; return nil }()
			ctm := xaAirBlkTerm(alGet(bm, cblk))
			entryOk := alAnd(
				(!(alEq(ccfg, alSym("fail")))),
				func() any {
					return alAnd(
						(nc > 0),
						func() any {
							return alAnd(
								(xaListLen(xaBeLeafIvRpo(ccfg)) == nc),
								func() any {
									return alAnd(
										contOk,
										func() any {
											return (alEqual(alStr(xaAirTermOp(ctm)), "jump") &&
												alEqual(xaAirTermArgs(ctm), []any{[]any{alSym("blk-ref"), alCat(pfx, e0), cargs}}) &&
												(xaAirTermAttrs(ctm) == nil))
										},
									)
								},
							)
						},
					)
				},
			)
			cseen1 := func() any { if alTruthy(entryOk) { return xaBeLeafSpVerifyCblks(cblks, 0, nc, pfx, cont, bm, cseen) }; return alSym("fail") }()
			if alEq(cseen1, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafSpVerifyRecs(alTail(recs), bm, alPut(rmap, cblk, rec), alPut(pfxs, pfx, true), cseen1)
			}
		}
	}
}

func xaBeLeafSpVerifyCblks(cblks any, b any, nb any, pfx any, cont any, bm any, cseen any) any {
	if (b >= nb) {
		return cseen
	} else {
		ob := xaAirVBlkAt(cblks, b)
		sn := alCat(pfx, xaAirBlkName(ob))
		ois := xaAirBlkInsts(ob)
		sb := func() any { if (alHas(bm, sn) && (!(alHas(cseen, sn)))) { return alGet(bm, sn) }; return nil }()
		if (alTruthy(sb) &&
			alEqual(xaAirBlkParams(sb), xaBeLeafSpRenParams(xaAirBlkParams(ob), pfx, nil)) &&
			alTruthy(xaBeLeafSpInstsEqP(xaAirBlkInsts(sb), xaBeLeafSpRenInsts(ois, 0, xaAirVNinsts(ois), pfx, nil))) &&
			alTruthy(xaBeLeafSpTermEqP(xaAirBlkTerm(ob), xaAirBlkTerm(sb), pfx, cont))) {
			return xaBeLeafSpVerifyCblks(cblks, alWrap((b + 1)), nb, pfx, cont, bm, alPut(cseen, sn, true))
		} else {
			return alSym("fail")
		}
	}
}

func xaBeLeafSpTermEqP(ot any, st any, pfx any, cont any) any {
	oop := alStr(xaAirTermOp(ot))
	sop := alStr(xaAirTermOp(st))
	if alEqual(oop, "ret") {
		if (cont == nil) {
			return (alEqual(sop, "ret") &&
				alEqual(xaAirTermArgs(st), xaBeLeafSpRenOps(xaAirTermArgs(ot), pfx, nil)) &&
				alEqual(xaAirTermAttrs(st), xaAirTermAttrs(ot)))
		} else if stringp(cont) {
			return (alEqual(sop, "jump") &&
				alEqual(xaAirTermArgs(st), []any{[]any{alSym("blk-ref"), cont, xaBeLeafSpRenOps(xaAirTermArgs(ot), pfx, nil)}}) &&
				(xaAirTermAttrs(st) == nil))
		} else {
			return nil
		}
	} else {
		return (alEqual(oop, sop) &&
			alEqual(xaBeLeafSpRenOps(xaAirTermArgs(ot), pfx, nil), xaAirTermArgs(st)) &&
			alEqual(xaAirTermAttrs(ot), xaAirTermAttrs(st)))
	}
}

// Independent reachability walk of `caller` from entry block 0: every reachable caller block, call-site split, join
// block, post-call instruction sequence, and terminator must exist verbatim in `f`, every splice record in `rmap`
// must be matched, and the accounted-for blocks (`exp`) must equal the exact block set of `f`.
func xaBeLeafSpVerifyCaller(caller any, f any, bm any, rmap any, cseen any, nf any) any {
	cblks := xaAirFnBlocks(caller)
	obm := xaBeLeafUbBlkIndex(cblks, 0, map[any]any{})
	e0 := xaAirBlkName(xaAirVBlkAt(cblks, 0))
	return xaBeLeafSpVerifyCwalk(
		[]any{e0},
		alPut(map[any]any{}, e0, true),
		obm,
		bm,
		rmap,
		cseen,
		cseen,
		map[any]any{},
		nf,
	)
}

func xaBeLeafSpVerifyCwalk(wl any, vis any, obm any, bm any, rmap any, cseen any, exp any, urecs any, nf any) any {
	if (wl == nil) {
		return ((alLen(urecs) == alLen(rmap)) && (alLen(exp) == nf))
	} else {
		bn := alHead(wl)
		rest := alTail(wl)
		if ((!(alHas(obm, bn))) || (!(alHas(bm, bn))) || alHas(cseen, bn) || alHas(exp, bn)) {
			return nil
		} else {
			ob := alGet(obm, bn)
			sb := alGet(bm, bn)
			ois := xaAirBlkInsts(ob)
			if (!(alEqual(xaAirBlkParams(sb), xaAirBlkParams(ob)))) {
				return nil
			} else {
				r := xaBeLeafSpVerifyBlkChain(
					bn,
					sb,
					xaBeLeafRwInstsList(ois, 0, xaAirVNinsts(ois), nil),
					xaAirBlkTerm(ob),
					bm,
					rmap,
					alPut(exp, bn, true),
					urecs,
				)
				if alEq(r, alSym("fail")) {
					return nil
				} else {
					enq := xaBeLeafSpEnqNames(nth(2, r), rest, vis)
					return xaBeLeafSpVerifyCwalk(alHead(enq), alTail(enq), obm, bm, rmap, cseen, nth(0, r), nth(1, r), nf)
				}
			}
		}
	}
}

func xaBeLeafSpVerifyBlkChain(cn any, cb any, ois any, otm any, bm any, rmap any, exp any, urecs any) any {
	sp := xaBeLeafSpSplitCall(ois, nil)
	if (!(sp == nil)) {
		pre := nth(0, sp)
		ci := nth(1, sp)
		post := nth(2, sp)
		as := xaAirInstArgs(ci)
		ds := xaAirInstDsts(ci)
		rec := func() any { if (alHas(rmap, cn) && (!(alHas(urecs, cn)))) { return alGet(rmap, cn) }; return nil }()
		if ((rec == nil) ||
			(!(alTruthy(xaBeLeafSpInstsEqP(xaAirBlkInsts(cb), pre)))) ||
			(!pairp(ds)) ||
			(!(alTruthy(xaBeLeafSpDstsMatchRetsP(ds, xaAirFnRets(nth(1, rec)))))) ||
			(!(alEqual(xaBeLeafSpCalleeName(as), alStr(xaAirFnName(nth(1, rec)))))) ||
			(!(alEqual(alTail(as), nth(3, rec)))) ||
			(nth(4, rec) == nil)) {
			return alSym("fail")
		} else {
			cont := nth(4, rec)
			urecs1 := alPut(urecs, cn, true)
			if alEq(cont, alSym("no-ret")) {
				return []any{exp, urecs1, nil}
			} else if ((!stringp(cont)) || (!(alHas(bm, cont))) || alHas(exp, cont)) {
				return alSym("fail")
			} else {
				jb := alGet(bm, cont)
				if (!(alEqual(xaAirBlkParams(jb), xaBeLeafSpDstsParams(ds, nil)))) {
					return alSym("fail")
				} else {
					return xaBeLeafSpVerifyBlkChain(cont, jb, post, otm, bm, rmap, alPut(exp, cont, true), urecs1)
				}
			}
		}
	} else {
		oop := alStr(xaAirTermOp(otm))
		if (!(alTruthy(xaBeLeafSpInstsEqP(xaAirBlkInsts(cb), ois)))) {
			return alSym("fail")
		} else if alTruthy(xaBeLeafSpTcallOpP(oop)) {
			rec := func() any { if (alHas(rmap, cn) && (!(alHas(urecs, cn)))) { return alGet(rmap, cn) }; return nil }()
			as := xaAirTermArgs(otm)
			if (alTruthy(rec) &&
				(nth(4, rec) == nil) &&
				alEqual(xaBeLeafSpCalleeName(as), alStr(xaAirFnName(nth(1, rec)))) &&
				alEqual(alTail(as), nth(3, rec))) {
				return []any{exp, alPut(urecs, cn, true), nil}
			} else {
				return alSym("fail")
			}
		} else if (alHas(rmap, cn) || (!(alTruthy(xaBeLeafSpRawTermEqP(otm, xaAirBlkTerm(cb)))))) {
			return alSym("fail")
		} else {
			return []any{exp, urecs, xaBeLeafRwRefNames(xaBeLeafIvTermRefs(otm), nil)}
		}
	}
}

func xaBeLeafSpEnqNames(ns any, wl any, vis any) any {
	if (ns == nil) {
		return alCons(wl, vis)
	} else if alHas(vis, alHead(ns)) {
		return xaBeLeafSpEnqNames(alTail(ns), wl, vis)
	} else {
		return xaBeLeafSpEnqNames(alTail(ns), alCons(alHead(ns), wl), alPut(vis, alHead(ns), true))
	}
}

// Splice all reachable module-local helpers from `fn-map` into `fn` bottom-up in reverse topological order (Section
// 3.7): returns `fn` unchanged when `fn` makes no direct calls, the verified spliced `fn-pre` on success, or nil to
// decline cleanly on any reachable cycle, cap/effect mismatch, multi-value / `ret-guard`, type mismatch, or oversize DAG.
func xaBeLeafSpliceHelpers(fn any, fnMap any) any {
	if (!alTruthy(xaBeLeafFnHasCallsP(fn))) {
		return fn
	} else if (fnMap == nil) {
		return nil
	} else {
		dag := xaBeLeafSpDag(fn, fnMap)
		if alEq(dag, alSym("fail")) {
			return nil
		} else {
			topo := nth(0, dag)
			sm := nth(1, dag)
			rm := nth(2, dag)
			bmR := nth(3, dag)
			fm := alPut(fnMap, alStr(xaAirFnName(fn)), fn)
			if (!(alTruthy(xaBeLeafSpSizeOkP(topo, sm, rm, bmR, fm)))) {
				return nil
			} else {
				smap := xaBeLeafSpTopoLoop(topo, sm, bmR, fm, xaBeLeafSpAllNames(topo, fm, nil), 0, map[any]any{})
				if alEq(smap, alSym("fail")) {
					return nil
				} else {
					return alGet(smap, alStr(xaAirFnName(fn)))
				}
			}
		}
	}
}

// Walk `topo` bottom-up, pruning unreachable blocks of leaf helpers, splicing each caller's reachable callees
// (already call-free and reachable-pruned in `smap`), and verifying every step.
func xaBeLeafSpTopoLoop(topo any, sm any, bmR any, fm any, used any, k any, smap any) any {
	if (topo == nil) {
		return smap
	} else {
		nm := alHead(topo)
		f := alGet(fm, nm)
		ss := alGet(sm, nm)
		rblks := alGet(bmR, nm)
		if (ss == nil) {
			if (alLen(rblks) < xaAirVNblks(xaAirFnBlocks(f))) {
				f1 := xaBeLeafSpBuildFn(f, xaBeLeafSpReachRbsOf(f, rblks))
				if alTruthy(xaBeLeafSpVerify(f, f1, nil)) {
					return xaBeLeafSpTopoLoop(alTail(topo), sm, bmR, fm, used, k, alPut(smap, nm, f1))
				} else {
					return alSym("fail")
				}
			} else {
				return xaBeLeafSpTopoLoop(alTail(topo), sm, bmR, fm, used, k, alPut(smap, nm, f))
			}
		} else {
			r := xaBeLeafSpInlineFn(f, rblks, smap, used, k)
			if alEq(r, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafSpTopoLoop(alTail(topo), sm, bmR, fm, used, nth(1, r), alPut(smap, nm, nth(0, r)))
			}
		}
	}
}

