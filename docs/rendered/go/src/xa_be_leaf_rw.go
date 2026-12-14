// [Alien pure view (go) | 160 fns, 0 structs | 0 effectful]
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

// Block record of the replay state: `(name params insts term attrs)` with insts a list.
func xaBeLeafRbMk(name any, params any, insts any, term any, attrs any) any {
	return []any{name, params, insts, term, attrs}
}

func xaBeLeafRbName(b any) any {
	return nth(0, b)
}

func xaBeLeafRbParams(b any) any {
	return nth(1, b)
}

func xaBeLeafRbInsts(b any) any {
	return nth(2, b)
}

func xaBeLeafRbTerm(b any) any {
	return nth(3, b)
}

func xaBeLeafRbAttrs(b any) any {
	return nth(3, alTail(b))
}

// Convert an instruction vector or list to a list.
func xaBeLeafRwInstsList(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeLeafRwInstsList(insts, alWrap((i + 1)), n, alCons(xaAirVInstAt(insts, i), acc))
	}
}

// Collect the blocks of AIR function blocks into `(order . blkmap)`.
func xaBeLeafRwBlksOf(blks any, b any, nb any, order any, m any) any {
	if (b >= nb) {
		return alCons(reverse(order), m)
	} else {
		blk := xaAirVBlkAt(blks, b)
		nm := xaAirBlkName(blk)
		is := xaAirBlkInsts(blk)
		return xaBeLeafRwBlksOf(
			blks,
			alWrap((b + 1)),
			nb,
			alCons(nm, order),
			alPut(m, nm, xaBeLeafRbMk(
				nm,
				xaAirBlkParams(blk),
				xaBeLeafRwInstsList(is, 0, xaAirVNinsts(is), nil),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			)),
		)
	}
}

// Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors), C return type cret, and optional
// immutable module BigInt map `bigs` (`sym -> exact-int` outside 61-bit fixnum range). Maintains exact incremental
// indexes (`defm`, `uc`, `useb`, `pc`, `preds`) across all block mutations so def/use/pred lookups stay O(1).
func xaBeLeafRwOfFnEx(fn any, cps any, cret any, bigs any) any {
	blks := xaAirFnBlocks(fn)
	ob := xaBeLeafRwBlksOf(blks, 0, xaAirVNblks(blks), nil, map[any]any{})
	r0 := xaBeLeafIvPuts(
		map[any]any{},
		[]any{
			"name",
			xaAirFnName(fn),
			"params",
			xaAirFnParams(fn),
			"rets",
			xaAirFnRets(fn),
			"eff",
			xaAirFnEffects(fn),
			"caps",
			xaAirFnCaps(fn),
			"attrs",
			xaAirFnAttrs(fn),
			"order",
			alHead(ob),
			"blk",
			alTail(ob),
			"tags",
			xaBeLeafRwInitTags(xaAirFnParams(fn), cps, map[any]any{}),
			"rp",
			map[any]any{},
			"nz",
			map[any]any{},
			"bigs",
			func() any { if mapp(bigs) { return bigs }; return map[any]any{} }(),
			"defm",
			map[any]any{},
			"uc",
			map[any]any{},
			"useb",
			map[any]any{},
			"pc",
			map[any]any{},
			"preds",
			map[any]any{},
			"tch",
			nil,
			"tch-stale",
			nil,
			"log",
			nil,
			"an",
			nil,
			"r6-an",
			nil,
			"r6-tch",
			nil,
			"dirty",
			true,
			"cps",
			cps,
			"cret",
			cret,
			"round",
			0,
			"fresh",
			0,
		},
	)
	return xaBeLeafRwIdxInit(r0, alHead(ob))
}

// Populate incremental def/use/pred indexes across initial block list ns in O(N).
func xaBeLeafRwIdxInit(ref any, ns any) any {
	if (ns == nil) {
		return ref
	} else {
		return xaBeLeafRwIdxInit(xaBeLeafRwIdxBlkDelta(ref, xaBeLeafRwBlk(ref, alHead(ns)), 1), alTail(ns))
	}
}

// Incremental index helpers: update `uc`/`useb` for one var use, operand lists, instructions, `defm`, and `pc`/`preds`.
func xaBeLeafRwIdxUop(st any, bn any, nm any, d any) any {
	uc := alHead(st)
	ub := alTail(st)
	c := alWrap((func() any { if alHas(uc, nm) { return alGet(uc, nm) }; return 0 }() + d))
	uc1 := func() any { if (c > 0) { return alPut(uc, nm, c) }; return alDel(uc, nm) }()
	bm := func() any { if alHas(ub, nm) { return alGet(ub, nm) }; return map[any]any{} }()
	bc := alWrap((func() any { if alHas(bm, bn) { return alGet(bm, bn) }; return 0 }() + d))
	bm1 := func() any { if (bc > 0) { return alPut(bm, bn, bc) }; return alDel(bm, bn) }()
	ub1 := func() any { if (alLen(bm1) > 0) { return alPut(ub, nm, bm1) }; return alDel(ub, nm) }()
	return alCons(uc1, ub1)
}

func xaBeLeafRwIdxOps(st any, bn any, os any, d any) any {
	if (os == nil) {
		return st
	} else if (!pairp(alHead(os))) {
		return xaBeLeafRwIdxOps(st, bn, alTail(os), d)
	} else if (alEq(alHead(alHead(os)), alSym("var")) && stringp(nth(1, alHead(os)))) {
		return xaBeLeafRwIdxOps(xaBeLeafRwIdxUop(st, bn, nth(1, alHead(os)), d), bn, alTail(os), d)
	} else if alEq(alHead(alHead(os)), alSym("blk-ref")) {
		return xaBeLeafRwIdxOps(st, bn, xaAppendFast(nth(2, alHead(os)), alTail(os)), d)
	} else if alEq(alHead(alHead(os)), alSym("sw-arm")) {
		return xaBeLeafRwIdxOps(st, bn, xaAppendFast(alTail(alTail(alHead(os))), alTail(os)), d)
	} else {
		return xaBeLeafRwIdxOps(st, bn, alTail(os), d)
	}
}

func xaBeLeafRwIdxInstsU(st any, bn any, is any, d any) any {
	if (is == nil) {
		return st
	} else {
		return xaBeLeafRwIdxInstsU(xaBeLeafRwIdxOps(st, bn, xaAirInstArgs(alHead(is)), d), bn, alTail(is), d)
	}
}

func xaBeLeafRwIdxDefsPs(dm any, bn any, ps any, addP any) any {
	if (ps == nil) {
		return dm
	} else {
		nm := alHead(alHead(ps))
		return xaBeLeafRwIdxDefsPs(
			func() any { if alTruthy(addP) { return alPut(dm, nm, alCons(bn, alSym("param"))) }; return alDel(dm, nm) }(),
			bn,
			alTail(ps),
			addP,
		)
	}
}

func xaBeLeafRwIdxDefsDs(dm any, bn any, ins any, ds any, addP any) any {
	if (ds == nil) {
		return dm
	} else {
		nm := xaAirVDstName(alHead(ds))
		return xaBeLeafRwIdxDefsDs(
			func() any { if alTruthy(addP) { return alPut(dm, nm, alCons(bn, ins)) }; return alDel(dm, nm) }(),
			bn,
			ins,
			alTail(ds),
			addP,
		)
	}
}

func xaBeLeafRwIdxDefsIs(dm any, bn any, is any, addP any) any {
	if (is == nil) {
		return dm
	} else {
		return xaBeLeafRwIdxDefsIs(
			xaBeLeafRwIdxDefsDs(dm, bn, alHead(is), xaAirInstDsts(alHead(is)), addP),
			bn,
			alTail(is),
			addP,
		)
	}
}

func xaBeLeafRwIdxEdges(st any, bn any, rs any, d any) any {
	if (rs == nil) {
		return st
	} else {
		pc := alHead(st)
		pr := alTail(st)
		tgt := nth(1, alHead(rs))
		c := alWrap((func() any { if alHas(pc, tgt) { return alGet(pc, tgt) }; return 0 }() + d))
		pc1 := func() any { if (c > 0) { return alPut(pc, tgt, c) }; return alDel(pc, tgt) }()
		pm := func() any { if alHas(pr, tgt) { return alGet(pr, tgt) }; return map[any]any{} }()
		ec := alWrap((func() any { if alHas(pm, bn) { return alGet(pm, bn) }; return 0 }() + d))
		pm1 := func() any { if (ec > 0) { return alPut(pm, bn, ec) }; return alDel(pm, bn) }()
		pr1 := func() any { if (alLen(pm1) > 0) { return alPut(pr, tgt, pm1) }; return alDel(pr, tgt) }()
		return xaBeLeafRwIdxEdges(alCons(pc1, pr1), bn, alTail(rs), d)
	}
}

func xaBeLeafRwIdxBlkDelta(ref any, b any, d any) any {
	bn := xaBeLeafRbName(b)
	addP := (d > 0)
	dm1 := xaBeLeafRwIdxDefsIs(
		xaBeLeafRwIdxDefsPs(alGet(ref, "defm"), bn, xaBeLeafRbParams(b), addP),
		bn,
		xaBeLeafRbInsts(b),
		addP,
	)
	u0 := alCons(alGet(ref, "uc"), alGet(ref, "useb"))
	u1 := xaBeLeafRwIdxOps(
		xaBeLeafRwIdxInstsU(u0, bn, xaBeLeafRbInsts(b), d),
		bn,
		xaAirTermArgs(xaBeLeafRbTerm(b)),
		d,
	)
	e1 := xaBeLeafRwIdxEdges(
		alCons(alGet(ref, "pc"), alGet(ref, "preds")),
		bn,
		xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)),
		d,
	)
	return xaBeLeafIvPuts(
		ref,
		[]any{"defm", dm1, "uc", alHead(u1), "useb", alTail(u1), "pc", alHead(e1), "preds", alTail(e1)},
	)
}

// Legacy 3-arg wrapper without module BigInt map.
func xaBeLeafRwOfFn(fn any, cps any, cret any) any {
	return xaBeLeafRwOfFnEx(fn, cps, cret, nil)
}

// Initial representation tag of every parameter from its C type (Section 3.4); `raw-u64-mod`, `raw-bool`, and
// `raw-f64` are only reached through an R11 transaction, so `u64`/`i64`/`int` start tagged and bool/f64 untagged.
func xaBeLeafRwInitTags(fps any, cps any, m any) any {
	if ((fps == nil) || (cps == nil)) {
		return m
	} else {
		fty := xaBeX64ParamFty(alHead(cps))
		return xaBeLeafRwInitTags(
			alTail(fps),
			alTail(cps),
			alPut(m, xaAirVParamName(alHead(fps)), func() any {
				if (alEqual(fty, "i64") || alEqual(fty, "int")) {
					return "tagged-61-signed"
				} else if alEqual(fty, "u64") {
					return "tagged-60-unsigned"
				} else if alEqual(fty, "c-ptr") {
					return "tagged-56-ptr"
				} else if alEqual(fty, "i32") {
					return "raw-i32"
				} else if alEqual(fty, "u32") {
					return "raw-u32"
				} else if alEqual(fty, "bool") {
					return "val-bool-pending"
				} else if alEqual(fty, "f64") {
					return "f64-pending"
				} else {
					return "unsupported"
				}
			}()),
		)
	}
}

// Rebuild an AIR-L function from replay state ref (blocks numbered by position).
func xaBeLeafRwToFn(ref any) any {
	bl := xaBeLeafRwMkBlks(ref, alGet(ref, "order"), 0, nil)
	bv := xaAirListToVec(bl)
	f0 := xaAirMkFn(
		alGet(ref, "name"),
		alGet(ref, "params"),
		alGet(ref, "rets"),
		alGet(ref, "eff"),
		alGet(ref, "caps"),
		bv,
		nil,
		nil,
		nil,
		alGet(ref, "attrs"),
	)
	return xaAirOptRebuildFn(f0, bv)
}

func xaBeLeafRwMkBlks(ref any, names any, i any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		b := xaBeLeafRwBlk(ref, alHead(names))
		return xaBeLeafRwMkBlks(
			ref,
			alTail(names),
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

// Block record of name nm, or nil.
func xaBeLeafRwBlk(ref any, nm any) any {
	m := alGet(ref, "blk")
	if alHas(m, nm) {
		return alGet(m, nm)
	} else {
		return nil
	}
}

// Replace (or add) block record b, incrementally updating `defm`/`uc`/`useb`/`pc`/`preds` on changed parts only.
func xaBeLeafRwPutBlk(ref any, b any) any {
	bn := xaBeLeafRbName(b)
	old := xaBeLeafRwBlk(ref, bn)
	if (old == nil) {
		return alPut(xaBeLeafRwIdxBlkDelta(ref, b, 1), "blk", alPut(alGet(ref, "blk"), bn, b))
	} else {
		pChg := (!(alEq(xaBeLeafRbParams(old), xaBeLeafRbParams(b))))
		iChg := (!(alEq(xaBeLeafRbInsts(old), xaBeLeafRbInsts(b))))
		tChg := (!(alEq(xaBeLeafRbTerm(old), xaBeLeafRbTerm(b))))
		dm0 := alGet(ref, "defm")
		dm1 := func() any { if alTruthy(pChg) { return xaBeLeafRwIdxDefsPs(dm0, bn, xaBeLeafRbParams(old), nil) }; return dm0 }()
		dm2 := func() any { if alTruthy(iChg) { return xaBeLeafRwIdxDefsIs(dm1, bn, xaBeLeafRbInsts(old), nil) }; return dm1 }()
		dm3 := func() any { if alTruthy(pChg) { return xaBeLeafRwIdxDefsPs(dm2, bn, xaBeLeafRbParams(b), true) }; return dm2 }()
		dm4 := func() any { if alTruthy(iChg) { return xaBeLeafRwIdxDefsIs(dm3, bn, xaBeLeafRbInsts(b), true) }; return dm3 }()
		u0 := alCons(alGet(ref, "uc"), alGet(ref, "useb"))
		u1 := func() any {
			if alTruthy(iChg) {
				return xaBeLeafRwIdxInstsU(
					xaBeLeafRwIdxInstsU(u0, bn, xaBeLeafRbInsts(old), -1),
					bn,
					xaBeLeafRbInsts(b),
					1,
				)
			} else {
				return u0
			}
		}()
		u2 := func() any {
			if alTruthy(tChg) {
				return xaBeLeafRwIdxOps(
					xaBeLeafRwIdxOps(u1, bn, xaAirTermArgs(xaBeLeafRbTerm(old)), -1),
					bn,
					xaAirTermArgs(xaBeLeafRbTerm(b)),
					1,
				)
			} else {
				return u1
			}
		}()
		e0 := alCons(alGet(ref, "pc"), alGet(ref, "preds"))
		e1 := func() any {
			if alTruthy(tChg) {
				return xaBeLeafRwIdxEdges(
					xaBeLeafRwIdxEdges(e0, bn, xaBeLeafIvTermRefs(xaBeLeafRbTerm(old)), -1),
					bn,
					xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)),
					1,
				)
			} else {
				return e0
			}
		}()
		return xaBeLeafIvPuts(
			ref,
			[]any{
				"blk",
				alPut(alGet(ref, "blk"), bn, b),
				"defm",
				dm4,
				"uc",
				alHead(u2),
				"useb",
				alTail(u2),
				"pc",
				alHead(e1),
				"preds",
				alTail(e1),
			},
		)
	}
}

// Remove block record named bn and subtract its defs/uses/edges from incremental indexes.
func xaBeLeafRwDelBlk(ref any, bn any) any {
	old := xaBeLeafRwBlk(ref, bn)
	if (old == nil) {
		return ref
	} else {
		return alPut(xaBeLeafRwIdxBlkDelta(ref, old, -1), "blk", alDel(alGet(ref, "blk"), bn))
	}
}

// Mark ref dirty (its cached analysis and `touched` map must be recomputed before the next interval/PRE proof).
func xaBeLeafRwDirty(ref any) any {
	return xaBeLeafIvPuts(
		ref,
		[]any{"dirty", true, "an", nil, "r6-an", nil, "r6-tch", nil, "tch", nil, "tch-stale", nil},
	)
}

// Append a deletion/rewrite record to the accounting log.
func xaBeLeafRwLog(ref any, e any) any {
	return alPut(ref, "log", alCons(e, alGet(ref, "log")))
}

// The analysis of the current ref (recomputed when dirty), or 'fail. Seeds come from the current tags.
func xaBeLeafRwAn(ref any) any {
	if ((!(alTruthy(alGet(ref, "dirty")))) && (!(alGet(ref, "an") == nil))) {
		return alCons(ref, alGet(ref, "an"))
	} else {
		an := xaBeLeafIvAnalyze(
			xaBeLeafRwToFn(ref),
			xaBeLeafRwSeeds(ref, alGet(ref, "params"), map[any]any{}),
		)
		return alCons(alPut(alPut(ref, "an", an), "dirty", nil), an)
	}
}

// Analysis seeds of the function parameters from their current representation tags.
func xaBeLeafRwSeeds(ref any, ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		pn := xaAirVParamName(alHead(ps))
		tg := alGet(alGet(ref, "tags"), pn)
		return xaBeLeafRwSeeds(ref, alTail(ps), alPut(m, pn, xaBeLeafIvSeed(tg)))
	}
}

// True when operand o is `(var nm)`.
func xaBeLeafRwVarP(o any, nm any) any {
	return (pairp(o) && alEq(alHead(o), alSym("var")) && alEqual(nth(1, o), nm))
}

// SSA name of `(var x)` operand o, else nil.
func xaBeLeafRwVname(o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("var")) && stringp(nth(1, o))) {
		return nth(1, o)
	} else {
		return nil
	}
}

// Count reads of nm inside operand list os (block-ref and switch-arm arguments included).
func xaBeLeafRwCountOps(os any, nm any, n any) any {
	if (os == nil) {
		return n
	} else if (!pairp(alHead(os))) {
		return xaBeLeafRwCountOps(alTail(os), nm, n)
	} else if alTruthy(xaBeLeafRwVarP(alHead(os), nm)) {
		return xaBeLeafRwCountOps(alTail(os), nm, alWrap((n + 1)))
	} else if alEq(alHead(alHead(os)), alSym("blk-ref")) {
		return xaBeLeafRwCountOps(xaAppendFast(nth(2, alHead(os)), alTail(os)), nm, n)
	} else if alEq(alHead(alHead(os)), alSym("sw-arm")) {
		return xaBeLeafRwCountOps(xaAppendFast(alTail(alTail(alHead(os))), alTail(os)), nm, n)
	} else {
		return xaBeLeafRwCountOps(alTail(os), nm, n)
	}
}

// Number of reads of SSA name nm anywhere in ref (O(1) via incremental `uc` index).
func xaBeLeafRwNuses(ref any, nm any) any {
	uc := alGet(ref, "uc")
	if alHas(uc, nm) {
		return alGet(uc, nm)
	} else {
		return 0
	}
}

// Use sites of nm: list of `(blkname kind inst)` with kind 'inst or 'term, scanning only blocks in `useb[nm]`.
func xaBeLeafRwSites(ref any, nm any) any {
	ub := alGet(ref, "useb")
	bm := func() any { if alHas(ub, nm) { return alGet(ub, nm) }; return nil }()
	if (bm == nil) {
		return nil
	} else {
		return xaBeLeafRwSitesBlks(ref, mapKeys(bm), nm, nil)
	}
}

func xaBeLeafRwSitesBlks(ref any, names any, nm any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		b := xaBeLeafRwBlk(ref, alHead(names))
		a1 := xaBeLeafRwSitesInsts(alHead(names), xaBeLeafRbInsts(b), nm, acc)
		a2 := func() any { if (xaBeLeafRwCountOps(xaAirTermArgs(xaBeLeafRbTerm(b)), nm, 0) > 0) { return alCons([]any{alHead(names), alSym("term"), xaBeLeafRbTerm(b)}, a1) }; return a1 }()
		return xaBeLeafRwSitesBlks(ref, alTail(names), nm, a2)
	}
}

func xaBeLeafRwSitesInsts(bn any, is any, nm any, acc any) any {
	if (is == nil) {
		return acc
	} else if (xaBeLeafRwCountOps(xaAirInstArgs(alHead(is)), nm, 0) > 0) {
		return xaBeLeafRwSitesInsts(bn, alTail(is), nm, alCons([]any{bn, alSym("inst"), alHead(is)}, acc))
	} else {
		return xaBeLeafRwSitesInsts(bn, alTail(is), nm, acc)
	}
}

// Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil (O(1) via `defm`).
func xaBeLeafRwDef(ref any, nm any) any {
	dm := alGet(ref, "defm")
	if (alTruthy(nm) && alHas(dm, nm)) {
		return alGet(dm, nm)
	} else {
		return nil
	}
}

// Defining instruction of nm or nil.
func xaBeLeafRwDinst(ref any, nm any) any {
	d := xaBeLeafRwDef(ref, nm)
	if (pairp(d) && (!(alEq(alTail(d), alSym("param"))))) {
		return alTail(d)
	} else {
		return nil
	}
}

// Opcode string of instruction ins.
func xaBeLeafRwOp(ins any) any {
	return alStr(xaAirInstOp(ins))
}

// First destination name of ins, or nil.
func xaBeLeafRwD0(ins any) any {
	ds := xaAirInstDsts(ins)
	if pairp(ds) {
		return xaAirVDstName(alHead(ds))
	} else {
		return nil
	}
}

// First destination type string of ins, or "".
func xaBeLeafRwDty(ins any) any {
	ds := xaAirInstDsts(ins)
	if pairp(ds) {
		return alStr(xaAirVDstType(alHead(ds)))
	} else {
		return ""
	}
}

// Substitute operand o for every read of nm inside operand list os.
func xaBeLeafRwSubstOps(os any, nm any, o any) any {
	return xaBeLeafRwSubstOpsAcc(os, nm, o, nil)
}

func xaBeLeafRwSubstOpsAcc(os any, nm any, o any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if (!pairp(alHead(os))) {
		return xaBeLeafRwSubstOpsAcc(alTail(os), nm, o, alCons(alHead(os), acc))
	} else if alTruthy(xaBeLeafRwVarP(alHead(os), nm)) {
		return xaBeLeafRwSubstOpsAcc(alTail(os), nm, o, alCons(o, acc))
	} else if alEq(alHead(alHead(os)), alSym("blk-ref")) {
		return xaBeLeafRwSubstOpsAcc(
			alTail(os),
			nm,
			o,
			alCons([]any{alSym("blk-ref"), nth(1, alHead(os)), xaBeLeafRwSubstFlat(nth(2, alHead(os)), nm, o, nil)}, acc),
		)
	} else if alEq(alHead(alHead(os)), alSym("sw-arm")) {
		return xaBeLeafRwSubstOpsAcc(
			alTail(os),
			nm,
			o,
			alCons(alCons(alSym("sw-arm"), alCons(nth(1, alHead(os)), xaBeLeafRwSubstOps(alTail(alTail(alHead(os))), nm, o))), acc),
		)
	} else {
		return xaBeLeafRwSubstOpsAcc(alTail(os), nm, o, alCons(alHead(os), acc))
	}
}

// Substitute o for `(var nm)` in a flat operand list (block-reference arguments).
func xaBeLeafRwSubstFlat(os any, nm any, o any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeLeafRwVarP(alHead(os), nm)) {
		return xaBeLeafRwSubstFlat(alTail(os), nm, o, alCons(o, acc))
	} else {
		return xaBeLeafRwSubstFlat(alTail(os), nm, o, alCons(alHead(os), acc))
	}
}

// Instruction ins with its operands rewritten by `(xa-be-leaf-rw-subst-ops args nm o)` (the identical record when
// it does not read nm, so instruction identity survives unrelated substitutions).
func xaBeLeafRwSubstInst(ins any, nm any, o any) any {
	if (xaBeLeafRwCountOps(xaAirInstArgs(ins), nm, 0) == 0) {
		return ins
	} else {
		return xaBeLeafRwSubstInst1(ins, nm, o)
	}
}

func xaBeLeafRwSubstInst1(ins any, nm any, o any) any {
	return xaAirMkInst(
		xaAirInstDsts(ins),
		xaAirInstOp(ins),
		xaBeLeafRwSubstOps(xaAirInstArgs(ins), nm, o),
		xaAirInstFacts(ins),
		xaAirInstSrc(ins),
		xaAirInstAttrs(ins),
	)
}

// Terminator tm with operands rewritten (identical when it does not read nm).
func xaBeLeafRwSubstTerm(tm any, nm any, o any) any {
	if (xaBeLeafRwCountOps(xaAirTermArgs(tm), nm, 0) == 0) {
		return tm
	} else {
		return xaBeLeafRwSubstTerm1(tm, nm, o)
	}
}

func xaBeLeafRwSubstTerm1(tm any, nm any, o any) any {
	return xaAirMkTerm(
		xaAirTermOp(tm),
		xaBeLeafRwSubstOps(xaAirTermArgs(tm), nm, o),
		xaAirTermSrc(tm),
		xaAirTermAttrs(tm),
	)
}

// Replace every read of nm in ref by operand o, visiting only blocks in `useb[nm]`.
func xaBeLeafRwSubst(ref any, nm any, o any) any {
	ub := alGet(ref, "useb")
	bm := func() any { if alHas(ub, nm) { return alGet(ub, nm) }; return nil }()
	if (bm == nil) {
		return ref
	} else {
		return xaBeLeafRwSubstBlks(ref, mapKeys(bm), nm, o)
	}
}

func xaBeLeafRwSubstBlks(ref any, names any, nm any, o any) any {
	if (names == nil) {
		return ref
	} else {
		b := xaBeLeafRwBlk(ref, alHead(names))
		return xaBeLeafRwSubstBlks(
			xaBeLeafRwPutBlk(
				ref,
				xaBeLeafRbMk(
					xaBeLeafRbName(b),
					xaBeLeafRbParams(b),
					xaBeLeafRwSubstIs(xaBeLeafRbInsts(b), nm, o, nil),
					xaBeLeafRwSubstTerm(xaBeLeafRbTerm(b), nm, o),
					xaBeLeafRbAttrs(b),
				),
			),
			alTail(names),
			nm,
			o,
		)
	}
}

func xaBeLeafRwSubstIs(is any, nm any, o any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafRwSubstIs(alTail(is), nm, o, alCons(xaBeLeafRwSubstInst(alHead(is), nm, o), acc))
	}
}

// Delete the instruction defining nm (logged as `(rule blk dst op)`): O(1) index lookup/delta on `defm`/`uc`/`useb`,
// plus O(I) instruction-list prefix scan and rebuild via `xa-be-leaf-rw-rm-inst` (up to O(I^2) for I dead defs in one block).
func xaBeLeafRwDelDef(ref any, nm any, rule any) any {
	d := xaBeLeafRwDef(ref, nm)
	if ((d == nil) || alEq(alTail(d), alSym("param"))) {
		return ref
	} else {
		bn := alHead(d)
		ins := alTail(d)
		b := xaBeLeafRwBlk(ref, bn)
		nb := xaBeLeafRbMk(
			bn,
			xaBeLeafRbParams(b),
			xaBeLeafRwRmInst(xaBeLeafRbInsts(b), ins, nil),
			xaBeLeafRbTerm(b),
			xaBeLeafRbAttrs(b),
		)
		dm1 := xaBeLeafRwIdxDefsDs(alGet(ref, "defm"), bn, ins, xaAirInstDsts(ins), nil)
		u1 := xaBeLeafRwIdxOps(alCons(alGet(ref, "uc"), alGet(ref, "useb")), bn, xaAirInstArgs(ins), -1)
		return xaBeLeafRwLog(
			xaBeLeafIvPuts(
				ref,
				[]any{
					"blk",
					alPut(alGet(ref, "blk"), bn, nb),
					"defm",
					dm1,
					"uc",
					alHead(u1),
					"useb",
					alTail(u1),
				},
			),
			[]any{rule, bn, nm, xaBeLeafRwOp(ins)},
		)
	}
}

func xaBeLeafRwRmInst(is any, ins any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else if alEq(alHead(is), ins) {
		return xaAppendFast(reverse(acc), alTail(is))
	} else {
		return xaBeLeafRwRmInst(alTail(is), ins, alCons(alHead(is), acc))
	}
}

// Replace instruction old (by identity) with new in ref, applying the index delta only when old was found in block bn.
func xaBeLeafRwReplInst(ref any, bn any, old any, new_2 any) any {
	b := xaBeLeafRwBlk(ref, bn)
	nis := func() any { if alTruthy(b) { return xaBeLeafRwReplIs(xaBeLeafRbInsts(b), old, new_2, nil) }; return nil }()
	if (nis == nil) {
		return ref
	} else {
		nb := xaBeLeafRbMk(bn, xaBeLeafRbParams(b), nis, xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b))
		dm1 := xaBeLeafRwIdxDefsDs(
			xaBeLeafRwIdxDefsDs(alGet(ref, "defm"), bn, old, xaAirInstDsts(old), nil),
			bn,
			new_2,
			xaAirInstDsts(new_2),
			true,
		)
		u1 := xaBeLeafRwIdxOps(
			xaBeLeafRwIdxOps(alCons(alGet(ref, "uc"), alGet(ref, "useb")), bn, xaAirInstArgs(old), -1),
			bn,
			xaAirInstArgs(new_2),
			1,
		)
		return xaBeLeafIvPuts(
			ref,
			[]any{
				"blk",
				alPut(alGet(ref, "blk"), bn, nb),
				"defm",
				dm1,
				"uc",
				alHead(u1),
				"useb",
				alTail(u1),
			},
		)
	}
}

func xaBeLeafRwReplIs(is any, old any, new_2 any, acc any) any {
	if (is == nil) {
		return nil
	} else if alEq(alHead(is), old) {
		return xaAppendFast(reverse(alCons(new_2, acc)), alTail(is))
	} else {
		return xaBeLeafRwReplIs(alTail(is), old, new_2, alCons(alHead(is), acc))
	}
}

// Replace instruction old (by identity) with a list of instructions news in block bn of ref.
func xaBeLeafRwReplInstMany(ref any, bn any, old any, news any) any {
	b := xaBeLeafRwBlk(ref, bn)
	nb := xaBeLeafRbMk(
		bn,
		xaBeLeafRbParams(b),
		xaBeLeafRwReplIsMany(xaBeLeafRbInsts(b), old, news, nil),
		xaBeLeafRbTerm(b),
		xaBeLeafRbAttrs(b),
	)
	dm1 := xaBeLeafRwIdxDefsIs(
		xaBeLeafRwIdxDefsDs(alGet(ref, "defm"), bn, old, xaAirInstDsts(old), nil),
		bn,
		news,
		true,
	)
	u1 := xaBeLeafRwIdxInstsU(
		xaBeLeafRwIdxOps(alCons(alGet(ref, "uc"), alGet(ref, "useb")), bn, xaAirInstArgs(old), -1),
		bn,
		news,
		1,
	)
	return xaBeLeafIvPuts(
		ref,
		[]any{
			"blk",
			alPut(alGet(ref, "blk"), bn, nb),
			"defm",
			dm1,
			"uc",
			alHead(u1),
			"useb",
			alTail(u1),
		},
	)
}

func xaBeLeafRwReplIsMany(is any, old any, news any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else if alEq(alHead(is), old) {
		return xaRevPrepend(acc, xaAppendFast(news, alTail(is)))
	} else {
		return xaBeLeafRwReplIsMany(alTail(is), old, news, alCons(alHead(is), acc))
	}
}

// Replace the terminator of block bn.
func xaBeLeafRwSetTerm(ref any, bn any, tm any) any {
	b := xaBeLeafRwBlk(ref, bn)
	return xaBeLeafRwPutBlk(
		ref,
		xaBeLeafRbMk(bn, xaBeLeafRbParams(b), xaBeLeafRbInsts(b), tm, xaBeLeafRbAttrs(b)),
	)
}

// Every reference `(pblk slot args)` to block nm from terminators of ref, in block order: avoids an `order` scan when
// nm has 0 or 1 distinct predecessor via `preds[nm]` (scanned predecessor terminators and returned edges still cost
// work), and scans `order` (O(V)) when nm has >= 2 distinct predecessor blocks to preserve block order.
func xaBeLeafRwRefsTo(ref any, nm any) any {
	pr := alGet(ref, "preds")
	pm := func() any { if alHas(pr, nm) { return alGet(pr, nm) }; return nil }()
	if (pm == nil) {
		return nil
	} else if (alLen(pm) == 1) {
		return xaBeLeafRwRefsToBlks(ref, mapKeys(pm), nm, nil)
	} else {
		return xaBeLeafRwRefsToIn(ref, alGet(ref, "order"), pm, nm, nil)
	}
}

func xaBeLeafRwRefsToBlks(ref any, names any, nm any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafRwRefsToBlks(
			ref,
			alTail(names),
			nm,
			xaBeLeafRwRefsMatch(
				alHead(names),
				xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(names)))),
				nm,
				acc,
			),
		)
	}
}

func xaBeLeafRwRefsToIn(ref any, names any, pm any, nm any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else if alHas(pm, alHead(names)) {
		return xaBeLeafRwRefsToIn(
			ref,
			alTail(names),
			pm,
			nm,
			xaBeLeafRwRefsMatch(
				alHead(names),
				xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(names)))),
				nm,
				acc,
			),
		)
	} else {
		return xaBeLeafRwRefsToIn(ref, alTail(names), pm, nm, acc)
	}
}

func xaBeLeafRwRefsMatch(pb any, rs any, nm any, acc any) any {
	if (rs == nil) {
		return acc
	} else if alEqual(nth(1, alHead(rs)), nm) {
		return xaBeLeafRwRefsMatch(
			pb,
			alTail(rs),
			nm,
			alCons([]any{pb, nth(0, alHead(rs)), nth(2, alHead(rs))}, acc),
		)
	} else {
		return xaBeLeafRwRefsMatch(pb, alTail(rs), nm, acc)
	}
}

// True when block attrs carry `cold`.
func xaBeLeafRwColdP(b any) any {
	return xaAirVHasAttrP(xaBeLeafRbAttrs(b), "cold")
}

// Terminator opcode string of block b.
func xaBeLeafRwTop(b any) any {
	return alStr(xaAirTermOp(xaBeLeafRbTerm(b)))
}

// Fresh SSA/block name derived from base that is unused in ref; returns `(name . ref)`.
func xaBeLeafRwFresh(ref any, base any) any {
	k := alGet(ref, "fresh")
	nm := alCat(base, "__lf", alStr(k))
	if (alTruthy(xaBeLeafRwBlk(ref, nm)) ||
		alTruthy(xaBeLeafRwDef(ref, nm)) ||
		(xaBeLeafRwNuses(ref, nm) > 0)) {
		return xaBeLeafRwFresh(alPut(ref, "fresh", alWrap((k + 1))), base)
	} else {
		return alCons(nm, alPut(ref, "fresh", alWrap((k + 1))))
	}
}

// Retarget slot `slot` of the terminator of block pb to block name tgt (keeping its arguments).
func xaBeLeafRwRetarget(ref any, pb any, slot any, tgt any) any {
	tm := xaBeLeafRbTerm(xaBeLeafRwBlk(ref, pb))
	op := alStr(xaAirTermOp(tm))
	ta := xaAirTermArgs(tm)
	return xaBeLeafRwSetTerm(
		ref,
		pb,
		xaAirMkTerm(
			xaAirTermOp(tm),
			func() any {
				if alEqual(op, "jump") {
					return []any{xaBeLeafRwRenameBref(alHead(ta), tgt)}
				} else if alEqual(op, "br") {
					return []any{
						alHead(ta),
						func() any { if (slot == 1) { return xaBeLeafRwRenameBref(nth(1, ta), tgt) }; return nth(1, ta) }(),
						func() any { if (slot == 2) { return xaBeLeafRwRenameBref(nth(2, ta), tgt) }; return nth(2, ta) }(),
					}
				} else {
					return alCons(alHead(ta), xaBeLeafRwRetargetSw(alTail(ta), 3, slot, tgt))
				}
			}(),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		),
	)
}

func xaBeLeafRwRenameBref(r any, tgt any) any {
	return []any{alSym("blk-ref"), tgt, nth(2, r)}
}

func xaBeLeafRwRetargetSw(os any, k any, slot any, tgt any) any {
	return xaBeLeafRwRetargetSwAcc(os, k, slot, tgt, nil)
}

func xaBeLeafRwRetargetSwAcc(os any, k any, slot any, tgt any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if (pairp(alHead(os)) && alEq(alHead(alHead(os)), alSym("blk-ref"))) {
		return xaBeLeafRwRetargetSwAcc(
			alTail(os),
			alWrap((k + 1)),
			slot,
			tgt,
			alCons(func() any { if (k == slot) { return xaBeLeafRwRenameBref(alHead(os), tgt) }; return alHead(os) }(), acc),
		)
	} else if (pairp(alHead(os)) && alEq(alHead(alHead(os)), alSym("sw-arm"))) {
		return xaBeLeafRwRetargetSwAcc(
			alTail(os),
			alWrap((k + 1)),
			slot,
			tgt,
			alCons(func() any { if (k == slot) { return []any{alSym("sw-arm"), nth(1, alHead(os)), xaBeLeafRwRenameBref(nth(2, alHead(os)), tgt)} }; return alHead(os) }(), acc),
		)
	} else {
		return xaBeLeafRwRetargetSwAcc(alTail(os), k, slot, tgt, alCons(alHead(os), acc))
	}
}

// Remove every block not reachable from entry in the current ref structurally (logged as `('prune blk)`).
func xaBeLeafRwPrune(ref any) any {
	seen := xaBeLeafRwReach(ref, []any{alHead(alGet(ref, "order"))}, map[any]any{})
	dead := xaBeLeafRwUnseen(alGet(ref, "order"), seen, nil)
	return xaBeLeafRwRmBlks(ref, dead)
}

func xaBeLeafRwReach(ref any, wl any, seen any) any {
	if (wl == nil) {
		return seen
	} else if alHas(seen, alHead(wl)) {
		return xaBeLeafRwReach(ref, alTail(wl), seen)
	} else {
		return xaBeLeafRwReach(
			ref,
			xaBeLeafRwRefNames(
				xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(wl)))),
				alTail(wl),
			),
			alPut(seen, alHead(wl), true),
		)
	}
}

func xaBeLeafRwRefNames(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafRwRefNames(alTail(rs), alCons(nth(1, alHead(rs)), acc))
	}
}

func xaBeLeafRwUnseen(names any, seen any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else if alHas(seen, alHead(names)) {
		return xaBeLeafRwUnseen(alTail(names), seen, acc)
	} else {
		return xaBeLeafRwUnseen(alTail(names), seen, alCons(alHead(names), acc))
	}
}

func xaBeLeafRwRmBlks(ref any, dead any) any {
	if (dead == nil) {
		return ref
	} else {
		dm := xaBeLeafRwSetAdd(map[any]any{}, dead)
		return xaBeLeafRwRmBlksLog(
			alPut(xaBeLeafRwDelBlks(ref, dead), "order", xaBeLeafRwOrderKeep(alGet(ref, "order"), dm, nil)),
			dead,
		)
	}
}

func xaBeLeafRwDelBlks(ref any, dead any) any {
	if (dead == nil) {
		return ref
	} else {
		return xaBeLeafRwDelBlks(xaBeLeafRwDelBlk(ref, alHead(dead)), alTail(dead))
	}
}

func xaBeLeafRwOrderKeep(ord any, dm any, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else if alHas(dm, alHead(ord)) {
		return xaBeLeafRwOrderKeep(alTail(ord), dm, acc)
	} else {
		return xaBeLeafRwOrderKeep(alTail(ord), dm, alCons(alHead(ord), acc))
	}
}

func xaBeLeafRwRmBlksLog(ref any, dead any) any {
	if (dead == nil) {
		return ref
	} else {
		return xaBeLeafRwRmBlksLog(xaBeLeafRwLog(ref, []any{alSym("prune"), alHead(dead)}), alTail(dead))
	}
}

func xaBeLeafRwListRm(xs any, x any) any {
	return xaBeLeafRwListRmAcc(xs, x, nil)
}

func xaBeLeafRwListRmAcc(xs any, x any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), x) {
		return xaRevPrepend(acc, alTail(xs))
	} else {
		return xaBeLeafRwListRmAcc(alTail(xs), x, alCons(alHead(xs), acc))
	}
}

func xaBeLeafRwMapRm(m any, k any) any {
	return alDel(m, k)
}

// Positive whitelist PRE_OPS (Section 3.5); every other opcode is NON_PRE.
func xaBeLeafRwPreOpP(op any) any {
	return xaBeX64LeafInP(
		op,
		[]any{
			"h.refine",
			"l.val.bits",
			"l.fix.word",
			"l.add",
			"l.sub",
			"l.mul",
			"l.and",
			"l.or",
			"l.xor",
			"l.not",
			"l.neg",
			"l.shl",
			"l.shr",
			"l.sar",
			"l.rotr32",
			"l.bswap",
			"l.clz",
			"l.ctz",
			"l.umulh",
			"l.mulh",
			"l.add.c",
			"l.sub.c",
			"l.add.ovf",
			"l.sub.ovf",
			"l.mul.ovf",
			"l.eq",
			"l.ne",
			"l.lt",
			"l.le",
			"l.gt",
			"l.ge",
			"l.ult",
			"l.ule",
			"l.ugt",
			"l.uge",
			"l.sext",
			"l.zext",
			"l.trunc",
			"l.select",
			"l.i64.to.ptr",
		},
	)
}

// True when instruction ins is in PRE_OPS: `h.const` only for an in-range `imm-i` (signed 61-bit) or `imm-nil`
// (NEVER `imm-data`, an out-of-range BigInt, or an uncanonicalized `imm-t`).
func xaBeLeafRwPreInstP(ins any) any {
	op := xaBeLeafRwOp(ins)
	a := xaAirInstArgs(ins)
	if alEqual(op, "h.const") {
		return alAnd(
			pairp(a),
			func() any {
				return alAnd(
					pairp(alHead(a)),
					func() any {
						return alOr(
							alAnd(
								alEq(alHead(alHead(a)), alSym("imm-i")),
								func() any {
									return xaBeLeafIvFixP(nth(1, alHead(a)))
								},
							),
							func() any {
								return alEq(alHead(alHead(a)), alSym("imm-nil"))
							},
						)
					},
				)
			},
		)
	} else {
		return xaBeLeafRwPreOpP(op)
	}
}

// True when ins is a pure immutable module BigInt constant `(h.const (data sym))` with `sym` in `bigs`.
func xaBeLeafRwPreBigP(ref any, ins any) any {
	bigs := alGet(ref, "bigs")
	a := xaAirInstArgs(ins)
	return (mapp(bigs) &&
		(alLen(bigs) > 0) &&
		alEqual(xaBeLeafRwOp(ins), "h.const") &&
		pairp(a) &&
		pairp(alHead(a)) &&
		alEq(alHead(alHead(a)), alSym("imm-data")) &&
		alHas(bigs, alStr(nth(1, alHead(a)))))
}

// True when block b contains a NON_PRE instruction under `ref` (divisions are NON_PRE here; read-only module
// BigInt constants in `bigs` are side-effect-free in PRE, while `lfn-unpriv` still enforces empty `data-map`).
func xaBeLeafRwNonpreBlkRefP(ref any, b any) any {
	return xaBeLeafRwAnyNonpreRefP(ref, xaBeLeafRbInsts(b))
}

func xaBeLeafRwAnyNonpreRefP(ref any, is any) any {
	if (is == nil) {
		return nil
	} else if (alTruthy(xaBeLeafRwPreInstP(alHead(is))) || alTruthy(xaBeLeafRwPreBigP(ref, alHead(is)))) {
		return xaBeLeafRwAnyNonpreRefP(ref, alTail(is))
	} else {
		return true
	}
}

// True when block b contains a NON_PRE instruction (context-free opcode check; divisions are NON_PRE here).
func xaBeLeafRwNonpreBlkP(b any) any {
	return xaBeLeafRwAnyNonpreP(xaBeLeafRbInsts(b))
}

func xaBeLeafRwAnyNonpreP(is any) any {
	if (is == nil) {
		return nil
	} else if (!alTruthy(xaBeLeafRwPreInstP(alHead(is)))) {
		return true
	} else {
		return xaBeLeafRwAnyNonpreP(alTail(is))
	}
}

// True when block bn contains a NON_PRE instruction under analysis an: a 64-bit integer division (`l.sdiv`/`l.srem`/
// `l.udiv`/`l.urem`) is replayable in PRE ONLY when it already has a re-derived W1/W2 nonzero divisor witness
// (every idiv is either guarded or has a proven non-INT64_MIN dividend, and the MIR re-verifies every division `#DE`-free).
func xaBeLeafRwNonpreBlkAtP(ref any, an any, bn any, b any) any {
	return xaBeLeafRwAnyNonpreAtP(ref, an, bn, xaBeLeafRbInsts(b))
}

func xaBeLeafRwAnyNonpreAtP(ref any, an any, bn any, is any) any {
	if (is == nil) {
		return nil
	} else if (alTruthy(xaBeLeafRwPreInstP(alHead(is))) || alTruthy(xaBeLeafRwPreBigP(ref, alHead(is)))) {
		return xaBeLeafRwAnyNonpreAtP(ref, an, bn, alTail(is))
	} else if ((!(alEq(an, alSym("fail")))) && (!(xaBeLeafRwDivWit(ref, an, bn, alHead(is)) == nil))) {
		return xaBeLeafRwAnyNonpreAtP(ref, an, bn, alTail(is))
	} else {
		return true
	}
}

// Indexed variant of `nonpre-blk-at-p` using precomputed W2 witness index `wm` (alias resolution + `idom` walks per div).
func xaBeLeafRwNonpreBlkWmP(ref any, an any, wm any, bn any, b any) any {
	return xaBeLeafRwAnyNonpreWmP(ref, an, wm, bn, xaBeLeafRbInsts(b))
}

func xaBeLeafRwAnyNonpreWmP(ref any, an any, wm any, bn any, is any) any {
	if (is == nil) {
		return nil
	} else if (alTruthy(xaBeLeafRwPreInstP(alHead(is))) || alTruthy(xaBeLeafRwPreBigP(ref, alHead(is)))) {
		return xaBeLeafRwAnyNonpreWmP(ref, an, wm, bn, alTail(is))
	} else if ((!(alEq(an, alSym("fail")))) && (!(xaBeLeafRwDivWitWm(ref, an, wm, bn, alHead(is)) == nil))) {
		return xaBeLeafRwAnyNonpreWmP(ref, an, wm, bn, alTail(is))
	} else {
		return true
	}
}

// True when any instruction of ref is a 64-bit integer division (`l.sdiv`/`l.srem`/`l.udiv`/`l.urem`).
func xaBeLeafRwHasDivP(ref any) any {
	return xaBeLeafRwHasDivNs(ref, alGet(ref, "order"))
}

func xaBeLeafRwHasDivNs(ref any, ns any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwHasDivIs(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return true
	} else {
		return xaBeLeafRwHasDivNs(ref, alTail(ns))
	}
}

func xaBeLeafRwHasDivIs(is any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(xaBeLeafRwOp(alHead(is)), []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) {
		return true
	} else {
		return xaBeLeafRwHasDivIs(alTail(is))
	}
}

// Incremental use-count map `ssa-name -> count` across all instructions and terminators of ref (O(1) lookup).
func xaBeLeafRwUseCounts(ref any) any {
	return alGet(ref, "uc")
}

// Incremental incoming CFG reference count map `blk-name -> count` across all terminators of ref (O(1) lookup).
func xaBeLeafRwPredCounts(ref any) any {
	return alGet(ref, "pc")
}

// Conservative cached `touched-effect` map `(ref1 . tm)`: OR over all incoming edges of `touched-effect-out[pred]`,
// entry receiving one synthetic `false` edge. Cost separates into optional `iv-analyze`, W2 witness index construction
// (`single-entry-p`/`refs-to` can scan `order` on multi-pred joins), NON_PRE seed classification (`alias-src` + `idom`
// chain walks per division), and O(V + E) BFS worklist reachability propagation. Cached `tch` is a conservative
// over-approximation: R10 deleting a dead pure non-PRE `h.const` can leave a stale positive bit that only declines a
// subsequent R8 (never falsely authorizes a bailout) and is cleared on round reset or invalidation.
func xaBeLeafRwTouchedRes(ref any) any {
	if (!(alGet(ref, "tch") == nil)) {
		return alCons(ref, alGet(ref, "tch"))
	} else {
		divP := xaBeLeafRwHasDivP(ref)
		ra := func() any { if alTruthy(divP) { return xaBeLeafRwAn(ref) }; return alCons(ref, nil) }()
		ref1 := alHead(ra)
		an := alTail(ra)
		wm := func() any { if (alTruthy(divP) && (!(alEq(an, alSym("fail"))))) { return xaBeLeafRwW2Index(ref1, an) }; return nil }()
		tm := xaBeLeafRwTouchedWl(ref1, an, wm)
		return alCons(alPut(alPut(ref1, "tch", tm), "tch-stale", nil), tm)
	}
}

func xaBeLeafRwTouched(ref any) any {
	return alTail(xaBeLeafRwTouchedRes(ref))
}

func xaBeLeafRwTouchedWl(ref any, an any, wm any) any {
	seed := xaBeLeafRwTouchedSeed(ref, an, wm, alGet(ref, "order"), map[any]any{}, nil)
	return xaBeLeafRwTouchedBfs(ref, alTail(seed), alHead(seed))
}

func xaBeLeafRwTouchedSeed(ref any, an any, wm any, ns any, tm any, wl any) any {
	if (ns == nil) {
		return alCons(tm, wl)
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		np := func() any { if (an == nil) { return xaBeLeafRwNonpreBlkRefP(ref, b) }; return xaBeLeafRwNonpreBlkWmP(ref, an, wm, bn, b) }()
		if alTruthy(np) {
			st := xaBeLeafRwPushSuccs(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), tm, wl)
			return xaBeLeafRwTouchedSeed(ref, an, wm, alTail(ns), alHead(st), alTail(st))
		} else {
			return xaBeLeafRwTouchedSeed(ref, an, wm, alTail(ns), tm, wl)
		}
	}
}

func xaBeLeafRwTouchedBfs(ref any, wl any, tm any) any {
	if (wl == nil) {
		return tm
	} else {
		b := xaBeLeafRwBlk(ref, alHead(wl))
		st := func() any { if alTruthy(b) { return xaBeLeafRwPushSuccs(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), tm, alTail(wl)) }; return alCons(tm, alTail(wl)) }()
		return xaBeLeafRwTouchedBfs(ref, alTail(st), alHead(st))
	}
}

func xaBeLeafRwPushSuccs(rs any, tm any, wl any) any {
	if (rs == nil) {
		return alCons(tm, wl)
	} else {
		t0 := nth(1, alHead(rs))
		if alHas(tm, t0) {
			return xaBeLeafRwPushSuccs(alTail(rs), tm, wl)
		} else {
			return xaBeLeafRwPushSuccs(alTail(rs), alPut(tm, t0, true), alCons(t0, wl))
		}
	}
}

// True when a `(trap "leaf_bail")` terminator tm is in its canonical form (kind operand only, no extra operands).
func xaBeLeafRwBailTermP(tm any) any {
	return (alEqual(alStr(xaAirTermOp(tm)), "trap") &&
		alEqual(xaAirVTrapKindNorm(alHead(xaAirTermArgs(tm))), "leaf_bail") &&
		(alTail(xaAirTermArgs(tm)) == nil))
}

// The canonical bailout terminator.
func xaBeLeafRwBailTerm() any {
	return xaAirMkTerm("trap", []any{[]any{alSym("imm-str"), "leaf_bail"}}, nil, nil)
}

// Rename every destination and block parameter of block b with suffix sfx, returning the renamed block.
func xaBeLeafRwRenameBlk(b any, sfx any) any {
	names := xaAppendFast(
		xaBeX64LeafNames(xaBeLeafRbParams(b), nil),
		xaBeLeafRwBlkDsts(xaBeLeafRbInsts(b), nil),
	)
	b1 := xaBeLeafRbMk(
		alCat(xaBeLeafRbName(b), sfx),
		xaBeLeafRwRenamePs(xaBeLeafRbParams(b), sfx),
		xaBeLeafRwRenameIs(xaBeLeafRbInsts(b), sfx),
		xaBeLeafRbTerm(b),
		xaBeLeafRbAttrs(b),
	)
	return xaBeLeafRwRenameUses(b1, names, sfx)
}

func xaBeLeafRwBlkDsts(is any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafRwBlkDsts(
			alTail(is),
			xaRevPrepend(xaBeX64LeafNames(xaAirInstDsts(alHead(is)), nil), acc),
		)
	}
}

func xaBeLeafRwRenamePs(ps any, sfx any) any {
	return xaBeLeafRwRenamePsAcc(ps, sfx, nil)
}

func xaBeLeafRwRenamePsAcc(ps any, sfx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafRwRenamePsAcc(
			alTail(ps),
			sfx,
			alCons(alCons(alCat(alHead(alHead(ps)), sfx), alTail(alHead(ps))), acc),
		)
	}
}

func xaBeLeafRwRenameIs(is any, sfx any) any {
	return xaBeLeafRwRenameIsAcc(is, sfx, nil)
}

func xaBeLeafRwRenameIsAcc(is any, sfx any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafRwRenameIsAcc(
			alTail(is),
			sfx,
			alCons(xaAirMkInst(
				xaBeLeafRwRenamePs(xaAirInstDsts(alHead(is)), sfx),
				xaAirInstOp(alHead(is)),
				xaAirInstArgs(alHead(is)),
				xaAirInstFacts(alHead(is)),
				xaAirInstSrc(alHead(is)),
				xaAirInstAttrs(alHead(is)),
			), acc),
		)
	}
}

func xaBeLeafRwRenameUses(b any, names any, sfx any) any {
	if (names == nil) {
		return b
	} else {
		o := []any{alSym("var"), alCat(alHead(names), sfx)}
		return xaBeLeafRwRenameUses(
			xaBeLeafRbMk(
				xaBeLeafRbName(b),
				xaBeLeafRbParams(b),
				xaBeLeafRwSubstIs(xaBeLeafRbInsts(b), alHead(names), o, nil),
				xaBeLeafRwSubstTerm(xaBeLeafRbTerm(b), alHead(names), o),
				xaBeLeafRbAttrs(b),
			),
			alTail(names),
			sfx,
		)
	}
}

// True when no value defined in block b (parameter or destination) is read outside b.
func xaBeLeafRwLocalDefsP(ref any, b any) any {
	return xaBeLeafRwLocalNamesP(
		ref,
		xaBeLeafRbName(b),
		xaAppendFast(
			xaBeX64LeafNames(xaBeLeafRbParams(b), nil),
			xaBeLeafRwBlkDsts(xaBeLeafRbInsts(b), nil),
		),
	)
}

func xaBeLeafRwLocalNamesP(ref any, bn any, names any) any {
	if (names == nil) {
		return true
	} else if alTruthy(xaBeLeafRwSitesAllInP(xaBeLeafRwSites(ref, alHead(names)), bn)) {
		return xaBeLeafRwLocalNamesP(ref, bn, alTail(names))
	} else {
		return nil
	}
}

func xaBeLeafRwSitesAllInP(ss any, bn any) any {
	if (ss == nil) {
		return true
	} else if alEqual(nth(0, alHead(ss)), bn) {
		return xaBeLeafRwSitesAllInP(alTail(ss), bn)
	} else {
		return nil
	}
}

// (R0) Split a shared `("cold")` block bn with multiple incoming references into one private copy per reference,
// each repeating the original body exactly (SSA names suffixed `__e<k>`), placed at bn's position.
func xaBeLeafRwR0(ref any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	rs := func() any { if alTruthy(b) { return xaBeLeafRwRefsTo(ref, bn) }; return nil }()
	if ((b == nil) ||
		(!alTruthy(xaBeLeafRwColdP(b))) ||
		(xaListLen(rs) < 2) ||
		alEqual(bn, alHead(alGet(ref, "order"))) ||
		(!(alTruthy(xaBeLeafRwLocalDefsP(ref, b))))) {
		return alSym("fail")
	} else {
		return xaBeLeafRwR0Copies(ref, b, rs, 0, nil)
	}
}

func xaBeLeafRwR0Copies(ref any, b any, rs any, k any, names any) any {
	if (rs == nil) {
		ord := xaBeLeafRwSplice(alGet(ref, "order"), xaBeLeafRbName(b), reverse(names))
		return xaBeLeafRwDirty(
			xaBeLeafRwLog(
				alPut(xaBeLeafRwDelBlk(ref, xaBeLeafRbName(b)), "order", ord),
				[]any{alSym("r0"), xaBeLeafRbName(b), reverse(names)},
			),
		)
	} else {
		sfx := alCat("__e", alStr(k))
		c := xaBeLeafRwRenameBlk(b, sfx)
		if alTruthy(xaBeLeafRwBlk(ref, xaBeLeafRbName(c))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwR0Copies(
				xaBeLeafRwRetarget(
					xaBeLeafRwPutBlk(ref, c),
					nth(0, alHead(rs)),
					nth(1, alHead(rs)),
					xaBeLeafRbName(c),
				),
				b,
				alTail(rs),
				alWrap((k + 1)),
				alCons(xaBeLeafRbName(c), names),
			)
		}
	}
}

func xaBeLeafRwSplice(order any, bn any, names any) any {
	return xaBeLeafRwSpliceAcc(order, bn, names, nil)
}

func xaBeLeafRwSpliceAcc(order any, bn any, names any, acc any) any {
	if (order == nil) {
		return reverse(acc)
	} else if alEqual(alHead(order), bn) {
		return xaRevPrepend(acc, xaAppendFast(names, alTail(order)))
	} else {
		return xaBeLeafRwSpliceAcc(alTail(order), bn, names, alCons(alHead(order), acc))
	}
}

// (R1) Fold the `br` of block bn to a `jump` on a b1 proved constant in the post-fixpoint of the CURRENT ref, then
// prune unreachable blocks via a CFG walk (prove before prune: the decision is computed before any removal).
// Keeps cached `an` valid within the current round (dead edges pruned) and clears cached `tch` so subsequent R8 sees
// newly-untouched blocks immediately.
func xaBeLeafRwR1(ref any, bn any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	b := xaBeLeafRwBlk(ref1, bn)
	bi := func() any { if (alEq(an, alSym("fail")) || (b == nil)) { return nil }; return xaBeLeafIvBidx(an, bn) }()
	d := func() any { if (alTruthy(bi) && alEqual(xaBeLeafRwTop(b), "br")) { return xaBeLeafIvDecision(an, bi) }; return nil }()
	if (d == nil) {
		return alSym("fail")
	} else {
		ta := xaAirTermArgs(xaBeLeafRbTerm(b))
		keep := func() any { if alEq(d, alSym("true")) { return nth(1, ta) }; return nth(2, ta) }()
		tm := xaAirMkTerm(
			"jump",
			[]any{keep},
			xaAirTermSrc(xaBeLeafRbTerm(b)),
			xaAirTermAttrs(xaBeLeafRbTerm(b)),
		)
		return xaBeLeafIvPuts(
			xaBeLeafRwPrune(xaBeLeafRwLog(xaBeLeafRwSetTerm(ref1, bn, tm), []any{alSym("r1"), bn, d})),
			[]any{"tch", nil, "tch-stale", nil},
		)
	}
}

// (R1b) Constant-BigInt comparison collapse at block hn: checks structural `H -> (F, C)` + `bigs` match FIRST
// before computing/reading the post-fixpoint `an` to prove `Z(x) == true`.
func xaBeLeafRwR1b(ref any, hn any) any {
	bigs := alGet(ref, "bigs")
	m := func() any { if (mapp(bigs) && (alLen(bigs) > 0)) { return xaBeLeafRwR1bMatch(ref, bigs, hn) }; return nil }()
	if (m == nil) {
		return alSym("fail")
	} else {
		ra := xaBeLeafRwAn(ref)
		ref1 := alHead(ra)
		an := alTail(ra)
		xn := nth(3, m)
		if (alEq(an, alSym("fail")) ||
			(!(alTruthy(xaBeLeafIvZ(xaBeLeafRwAv(an, hn, []any{alSym("var"), xn})))))) {
			return alSym("fail")
		} else {
			keep := nth(0, m)
			sw := nth(1, m)
			sym := nth(2, m)
			r1 := xaBeLeafRwSetTerm(ref1, hn, xaAirMkTerm("jump", []any{keep}, nil, nil))
			r2 := xaBeLeafRwPrune(r1)
			r3 := xaBeLeafRwSweep(r2, sw)
			return xaBeLeafRwDirty(xaBeLeafRwLog(r3, []any{alSym("r1b"), hn, sym}))
		}
	}
}

// True when every instruction in list is is pure.
func xaBeLeafRwAllPureP(is any) any {
	if (is == nil) {
		return true
	} else if alTruthy(xaBeLeafRwPureP(alHead(is))) {
		return xaBeLeafRwAllPureP(alTail(is))
	} else {
		return nil
	}
}

// Exact boolean result of comparing any 61-bit fixnum `x in [-2^60, 2^60 - 1]` against exact BigInt B outside that range.
func xaBeLeafRwBigCmpEval(rtsym any, bval any, swapped any) any {
	bpos := (bval > 1152921504606846975)
	if alEqual(rtsym, "rt_b_num_eq") {
		return nil
	} else if (alEqual(rtsym, "rt_b_lt") || alEqual(rtsym, "rt_b_le")) {
		if alTruthy(swapped) {
			return (!alTruthy(bpos))
		} else {
			return bpos
		}
	} else if (alEqual(rtsym, "rt_b_gt") || alEqual(rtsym, "rt_b_ge")) {
		if alTruthy(swapped) {
			return bpos
		} else {
			return (!alTruthy(bpos))
		}
	} else {
		return nil
	}
}

// Structural match of the R1b constant-BigInt comparison diamond headed by hn: `(keep-bref sweep-names sym xname)` or nil.
func xaBeLeafRwR1bMatch(ref any, bigs any, hn any) any {
	hb := xaBeLeafRwBlk(ref, hn)
	ta := func() any { if (alTruthy(hb) && alEqual(xaBeLeafRwTop(hb), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(hb)) }; return nil }()
	c := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	fn := func() any { if alTruthy(ta) { return nth(1, nth(1, ta)) }; return nil }()
	cn := func() any { if alTruthy(ta) { return nth(1, nth(2, ta)) }; return nil }()
	fb := func() any { if alTruthy(fn) { return xaBeLeafRwBlk(ref, fn) }; return nil }()
	cb := func() any { if alTruthy(cn) { return xaBeLeafRwBlk(ref, cn) }; return nil }()
	if (!(alTruthy(c) &&
		alTruthy(fb) &&
		alTruthy(cb) &&
		(!(alEqual(fn, cn))) &&
		(nth(2, nth(1, ta)) == nil) &&
		(nth(2, nth(2, ta)) == nil) &&
		alTruthy(xaBeLeafRwColdP(cb)) &&
		(xaListLen(xaBeLeafRbInsts(cb)) == 3) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1)) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2)) &&
		alTruthy(xaBeLeafRwAllPureP(xaBeLeafRbInsts(fb))) &&
		alTruthy(xaBeLeafRwLocalDefsP(ref, fb)) &&
		alTruthy(xaBeLeafRwLocalDefsP(ref, cb)))) {
		return nil
	} else {
		cis := xaBeLeafRbInsts(cb)
		ctm := xaBeLeafRbTerm(cb)
		cta := func() any { if alEqual(xaBeLeafRwTop(cb), "br") { return xaAirTermArgs(ctm) }; return nil }()
		i0 := func() any { if alTruthy(cta) { return nth(0, cis) }; return nil }()
		i1 := func() any { if alTruthy(i0) { return nth(1, cis) }; return nil }()
		i2 := func() any { if alTruthy(i0) { return nth(2, cis) }; return nil }()
		rts := func() any { if alTruthy(i0) { return xaBeLeafRwRtSym(i0) }; return "" }()
		cOk := alAnd(
			i0,
			func() any {
				return alAnd(
					xaBeX64LeafInP(rts, []any{"rt_b_lt", "rt_b_le", "rt_b_gt", "rt_b_ge", "rt_b_num_eq"}),
					func() any {
						return alAnd(
							(xaListLen(xaAirInstArgs(i0)) == 3),
							func() any {
								return alAnd(
									alEqual(xaBeLeafRwOp(i1), "l.val.bits"),
									func() any {
										return alAnd(
											xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0), xaBeLeafRwD0(i0)),
											func() any {
												return alAnd(
													alEqual(xaBeLeafRwOp(i2), "l.ne"),
													func() any {
														return alAnd(
															alOr(
																alAnd(
																	xaBeLeafRwVarP(xaBeLeafRwArg(i2, 0), xaBeLeafRwD0(i1)),
																	func() any {
																		return xaBeLeafRwImmP(xaBeLeafRwArg(i2, 1), 7)
																	},
																),
																func() any {
																	return alAnd(
																		xaBeLeafRwVarP(xaBeLeafRwArg(i2, 1), xaBeLeafRwD0(i1)),
																		func() any {
																			return xaBeLeafRwImmP(xaBeLeafRwArg(i2, 0), 7)
																		},
																	)
																},
															),
															func() any {
																return xaBeLeafRwVarP(alHead(cta), xaBeLeafRwD0(i2))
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
		a1 := func() any { if alTruthy(cOk) { return xaBeLeafRwVname(xaBeLeafRwArg(i0, 1)) }; return nil }()
		a2 := func() any { if alTruthy(cOk) { return xaBeLeafRwVname(xaBeLeafRwArg(i0, 2)) }; return nil }()
		k1 := func() any { if alTruthy(a1) { return xaBeLeafRwR1bBigSym(ref, bigs, a1) }; return nil }()
		k2 := func() any { if alTruthy(a2) { return xaBeLeafRwR1bBigSym(ref, bigs, a2) }; return nil }()
		sw := alAnd(k1, func() any { return (k2 == nil) })
		kn := func() any {
			if (alTruthy(k2) && (k1 == nil)) {
				return a2
			} else if alTruthy(sw) {
				return a1
			} else {
				return nil
			}
		}()
		sym := func() any {
			if (alTruthy(k2) && (k1 == nil)) {
				return k2
			} else if alTruthy(sw) {
				return k1
			} else {
				return nil
			}
		}()
		xn := func() any {
			if (alTruthy(k2) && (k1 == nil)) {
				return a1
			} else if alTruthy(sw) {
				return a2
			} else {
				return nil
			}
		}()
		swp := func() any { if (alTruthy(kn) && alTruthy(xn) && alEqual(xaBeLeafRwTy(ref, xn), "val")) { return xaBeLeafRwR1bTagChain(ref, c, kn) }; return nil }()
		if (swp == nil) {
			return nil
		} else {
			return []any{
				func() any { if alTruthy(xaBeLeafRwBigCmpEval(rts, alGet(bigs, sym), sw)) { return nth(1, cta) }; return nth(2, cta) }(),
				xaAppendFast(swp, []any{kn}),
				sym,
				xn,
			}
		}
	}
}

// Immutable module BigInt symbol of `(h.const (data sym))` value vn when `bigs[sym]` is outside 61-bit fixnum range.
func xaBeLeafRwR1bBigSym(ref any, bigs any, vn any) any {
	hi := xaBeLeafRwDop(ref, vn, "h.const")
	a0 := func() any { if (alTruthy(hi) && alEqual(xaBeLeafRwDty(hi), "val")) { return xaBeLeafRwArg(hi, 0) }; return nil }()
	sym := func() any { if (pairp(a0) && alEq(alHead(a0), alSym("imm-data"))) { return alStr(nth(1, a0)) }; return nil }()
	bv := func() any { if (alTruthy(sym) && alHas(bigs, sym)) { return alGet(bigs, sym) }; return nil }()
	if (numberp(bv) && (!f64p(bv)) && (!alTruthy(xaBeLeafIvFixP(bv)))) {
		return sym
	} else {
		return nil
	}
}

// Verify `c = (l.eq (l.and (l.or _ wk | wk) 7) 0)` where `wk = (l.val.bits kn)`: returns dead chain names or nil.
func xaBeLeafRwR1bTagChain(ref any, c any, kn any) any {
	ci := xaBeLeafRwDop(ref, c, "l.eq")
	tv := func() any {
		if (ci == nil) {
			return nil
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1), 0)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ci, 0))
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 0), 0)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ci, 1))
		} else {
			return nil
		}
	}()
	ti := xaBeLeafRwDop(ref, tv, "l.and")
	mv := func() any {
		if (ti == nil) {
			return nil
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1), 7)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ti, 0))
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 0), 7)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ti, 1))
		} else {
			return nil
		}
	}()
	oi := xaBeLeafRwDop(ref, mv, "l.or")
	wk := func() any {
		if (alTruthy(mv) && alTruthy(xaBeLeafRwWordOfP(ref, mv, kn))) {
			return mv
		} else if (alTruthy(oi) && alTruthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0)), kn))) {
			return xaBeLeafRwVname(xaBeLeafRwArg(oi, 0))
		} else if (alTruthy(oi) && alTruthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(oi, 1)), kn))) {
			return xaBeLeafRwVname(xaBeLeafRwArg(oi, 1))
		} else {
			return nil
		}
	}()
	if alTruthy(wk) {
		return []any{c, tv, mv, wk}
	} else {
		return nil
	}
}

// (R1bt) Constant-BigInt tag-6 non-fixnum branch fold at block hn: any `(br c T F)` where `c` is
// `(l.eq (l.and (l.or _ wk | wk) 7) 0)` and `wk = (l.val.bits kn)` for an immutable out-of-fixnum module BigInt
// constant `kn` (`bigs[sym]`) is unconditionally false (tag 6 sets bits 1..2), so `hn` folds to `(jump F)`.
func xaBeLeafRwR1bt(ref any, hn any) any {
	bigs := alGet(ref, "bigs")
	hb := func() any { if (mapp(bigs) && (alLen(bigs) > 0)) { return xaBeLeafRwBlk(ref, hn) }; return nil }()
	ta := func() any { if (alTruthy(hb) && alEqual(xaBeLeafRwTop(hb), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(hb)) }; return nil }()
	c := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	m := func() any { if alTruthy(c) { return xaBeLeafRwR1btMatch(ref, bigs, c) }; return nil }()
	if (m == nil) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwSetTerm(ref, hn, xaAirMkTerm("jump", []any{nth(2, ta)}, nil, nil))
		r2 := xaBeLeafRwPrune(r1)
		r3 := xaBeLeafRwSweep(r2, alTail(m))
		return xaBeLeafRwDirty(xaBeLeafRwLog(r3, []any{alSym("r1bt"), hn, alHead(m)}))
	}
}

func xaBeLeafRwR1btMatch(ref any, bigs any, c any) any {
	ci := xaBeLeafRwDop(ref, c, "l.eq")
	tv := func() any {
		if (ci == nil) {
			return nil
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1), 0)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ci, 0))
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 0), 0)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ci, 1))
		} else {
			return nil
		}
	}()
	ti := xaBeLeafRwDop(ref, tv, "l.and")
	mv := func() any {
		if (ti == nil) {
			return nil
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1), 7)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ti, 0))
		} else if alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 0), 7)) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ti, 1))
		} else {
			return nil
		}
	}()
	oi := xaBeLeafRwDop(ref, mv, "l.or")
	hit := func() any {
		if (mv == nil) {
			return nil
		} else if alTruthy(xaBeLeafRwR1btWord(ref, bigs, mv)) {
			return alCons(mv, xaBeLeafRwR1btWord(ref, bigs, mv))
		} else if (alTruthy(oi) && alTruthy(xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0))))) {
			return alCons(xaBeLeafRwVname(xaBeLeafRwArg(oi, 0)), xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0))))
		} else if (alTruthy(oi) && alTruthy(xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 1))))) {
			return alCons(xaBeLeafRwVname(xaBeLeafRwArg(oi, 1)), xaBeLeafRwR1btWord(ref, bigs, xaBeLeafRwVname(xaBeLeafRwArg(oi, 1))))
		} else {
			return nil
		}
	}()
	if alTruthy(hit) {
		return alCons(alTail(alTail(hit)), []any{c, tv, mv, alHead(hit), alHead(alTail(hit))})
	} else {
		return nil
	}
}

func xaBeLeafRwR1btWord(ref any, bigs any, w any) any {
	wi := xaBeLeafRwDop(ref, w, "l.val.bits")
	kn := func() any { if alTruthy(wi) { return xaBeLeafRwVname(xaBeLeafRwArg(wi, 0)) }; return nil }()
	sym := func() any { if alTruthy(kn) { return xaBeLeafRwR1bBigSym(ref, bigs, kn) }; return nil }()
	if alTruthy(sym) {
		return alCons(kn, sym)
	} else {
		return nil
	}
}

// (R2) Invariant I1 sandbox fold at the `br` of block bn: ONLY `(l.tc.load i64 sandbox) == 2 -> false` and
// `!= 2 -> true` (never `== 0`, `== 3`, or a bare value use), deleting the compare and, when its only use was that
// compare, the then-dead `l.tc.load`.
func xaBeLeafRwR2(ref any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	ta := func() any { if (alTruthy(b) && alEqual(xaBeLeafRwTop(b), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
	cn := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	ci := func() any { if alTruthy(cn) { return xaBeLeafRwDinst(ref, cn) }; return nil }()
	cop := func() any { if alTruthy(ci) { return xaBeLeafRwOp(ci) }; return "" }()
	tn := func() any { if alTruthy(ci) { return xaBeLeafRwSbOperand(ref, ci) }; return nil }()
	if ((tn == nil) ||
		(!(alEqual(cop, "l.eq") || alEqual(cop, "l.ne"))) ||
		(!(xaBeLeafRwNuses(ref, cn) == 1))) {
		return alSym("fail")
	} else {
		keep := func() any { if alEqual(cop, "l.eq") { return nth(2, ta) }; return nth(1, ta) }()
		r1 := xaBeLeafRwSetTerm(
			ref,
			bn,
			xaAirMkTerm("jump", []any{keep}, xaAirTermSrc(xaBeLeafRbTerm(b)), nil),
		)
		r2 := xaBeLeafRwDelDef(r1, cn, alSym("r2"))
		r3 := func() any { if (xaBeLeafRwNuses(r2, tn) == 0) { return xaBeLeafRwDelDef(r2, tn, alSym("r2")) }; return r2 }()
		return xaBeLeafRwDirty(xaBeLeafRwPrune(xaBeLeafRwLog(r3, []any{alSym("r2"), bn})))
	}
}

// (R2z) Invariant I1 sandbox fold on a zext'd compare `z = (l.zext i64 (l.eq|l.ne (l.tc.load i64 sandbox) 2))`
// (emitted by `-O2` loop versioning): `== 2 -> 0`, `!= 2 -> 1`, deleting z, the compare, and the then-dead `l.tc.load`.
func xaBeLeafRwR2z(ref any, zn any) any {
	zi := xaBeLeafRwDop(ref, zn, "l.zext")
	zas := func() any { if alTruthy(zi) { return xaAirInstArgs(zi) }; return nil }()
	cn := func() any {
		if (alTruthy(zi) &&
			alEqual(xaBeLeafRwDty(zi), "i64") &&
			(xaListLen(zas) == 2) &&
			pairp(alHead(zas)) &&
			alEq(alHead(alHead(zas)), alSym("imm-type")) &&
			alEqual(alStr(nth(1, alHead(zas))), "i64")) {
			return xaBeLeafRwVname(nth(1, zas))
		} else {
			return nil
		}
	}()
	ci := func() any { if alTruthy(cn) { return xaBeLeafRwDinst(ref, cn) }; return nil }()
	cop := func() any { if alTruthy(ci) { return xaBeLeafRwOp(ci) }; return "" }()
	tn := func() any { if alTruthy(ci) { return xaBeLeafRwSbOperand(ref, ci) }; return nil }()
	if ((tn == nil) ||
		(!(alEqual(cop, "l.eq") || alEqual(cop, "l.ne"))) ||
		(!(xaBeLeafRwNuses(ref, cn) == 1))) {
		return alSym("fail")
	} else {
		imm := []any{alSym("imm-i"), func() any { if alEqual(cop, "l.eq") { return 0 }; return 1 }()}
		r1 := xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, zn, imm), zn, alSym("r2"))
		r2 := xaBeLeafRwDelDef(r1, cn, alSym("r2"))
		r3 := func() any { if (xaBeLeafRwNuses(r2, tn) == 0) { return xaBeLeafRwDelDef(r2, tn, alSym("r2")) }; return r2 }()
		return xaBeLeafRwDirty(xaBeLeafRwLog(r3, []any{alSym("r2z"), zn}))
	}
}

// Name of the `(l.tc.load (type i64) (sym sandbox))` operand of compare ci against the immediate 2, else nil.
func xaBeLeafRwSbOperand(ref any, ci any) any {
	as := xaAirInstArgs(ci)
	a := func() any { if pairp(as) { return alHead(as) }; return nil }()
	b := func() any { if (pairp(as) && pairp(alTail(as))) { return nth(1, as) }; return nil }()
	vn := func() any {
		if (alTruthy(xaBeLeafRwVname(a)) && alEqual(b, []any{alSym("imm-i"), 2})) {
			return xaBeLeafRwVname(a)
		} else if (alTruthy(xaBeLeafRwVname(b)) && alEqual(a, []any{alSym("imm-i"), 2})) {
			return xaBeLeafRwVname(b)
		} else {
			return nil
		}
	}()
	ti := func() any { if alTruthy(vn) { return xaBeLeafRwDinst(ref, vn) }; return nil }()
	if (alTruthy(ti) && alEqual(xaBeLeafRwOp(ti), "l.tc.load") && alTruthy(xaBeLeafRwSbLoadP(ti))) {
		return vn
	} else {
		return nil
	}
}

func xaBeLeafRwSbLoadP(ti any) any {
	as := xaAirInstArgs(ti)
	return (alEqual(xaBeLeafRwDty(ti), "i64") &&
		(xaListLen(as) == 2) &&
		pairp(alHead(as)) &&
		alEq(alHead(alHead(as)), alSym("imm-type")) &&
		alEqual(alStr(nth(1, alHead(as))), "i64") &&
		pairp(nth(1, as)) &&
		alEq(alHead(nth(1, as)), alSym("imm-sym")) &&
		alEqual(alStr(nth(1, nth(1, as))), "sandbox"))
}

// Positive purity whitelist (Sol R1 A2): the ONLY opcodes R10 and the transaction sweeps may delete once dead, and the
// only ones the Section 3.4 (b) effect trace omits. An opcode is pure only when it is listed here AND the AIR operation
// table (`xa-air-op-info`) gives it a zero effect mask, so an opcode whose AIR semantics allocate, read, write, trap,
// divide or synchronize (`l.xadd`, `l.cas`, `l.alloc.fill`, `l.sys`, `l.fence`, ...) and every unknown or future opcode
// is effectful. FP ops (status flags), `l.cvt.*` and `l.bitcast` stay effectful by design although their mask is 0.
func xaBeLeafRwPureOpP(op any) any {
	return alAnd(
		xaBeX64LeafInP(
			op,
			[]any{
				"h.const",
				"h.refine",
				"l.val.bits",
				"l.fix.word",
				"l.tag",
				"l.add",
				"l.sub",
				"l.mul",
				"l.and",
				"l.or",
				"l.xor",
				"l.not",
				"l.neg",
				"l.shl",
				"l.shr",
				"l.sar",
				"l.rotr32",
				"l.bswap",
				"l.clz",
				"l.ctz",
				"l.popcnt",
				"l.umulh",
				"l.mulh",
				"l.add.c",
				"l.sub.c",
				"l.add.ovf",
				"l.sub.ovf",
				"l.mul.ovf",
				"l.eq",
				"l.ne",
				"l.lt",
				"l.le",
				"l.gt",
				"l.ge",
				"l.ult",
				"l.ule",
				"l.ugt",
				"l.uge",
				"l.sext",
				"l.zext",
				"l.trunc",
				"l.select",
				"l.i64.to.ptr",
			},
		),
		func() any {
			return func() any {
				oi := xaAirOpInfo(op)
				return (pairp(oi) && alEqual(nth(4, oi), 0))
			}()
		},
	)
}

// Conservative effect classifier of the independent replay effect accounting (Section 3.4 (b)): every opcode outside
// the purity whitelist is traced (allocation, memory, TC, calls, divisions, FP, atomics, syscalls, unknown ops).
func xaBeLeafRwEffectOpP(op any) any {
	return (!alTruthy(xaBeLeafRwPureOpP(op)))
}

// True when ins is a pure instruction R10 may delete once dead (never an effect-traced op or a trap).
func xaBeLeafRwPureP(ins any) any {
	return xaBeLeafRwPureOpP(xaBeLeafRwOp(ins))
}

// (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use (O(1) `defm`/`uc`
// lookup plus O(I) instruction-list prefix rebuild via `del-def`). Preserves live values, CFG edges, and dominance
// (`an` stays valid); cached `tch` stays a conservative over-approximation (deleting a dead pure non-PRE `h.const` can
// leave a stale positive bit that only declines a subsequent R8 until round reset/invalidation, never falsely allows one).
func xaBeLeafRwR10(ref any, nm any) any {
	ins := xaBeLeafRwDinst(ref, nm)
	if ((ins == nil) ||
		(!alTruthy(xaBeLeafRwPureP(ins))) ||
		(!(alTruthy(xaBeLeafRwAllDeadP(ref, xaBeX64LeafNames(xaAirInstDsts(ins), nil)))))) {
		return alSym("fail")
	} else {
		return xaBeLeafRwDelDef(ref, nm, alSym("r10"))
	}
}

func xaBeLeafRwAllDeadP(ref any, ns any) any {
	if (ns == nil) {
		return true
	} else if (xaBeLeafRwNuses(ref, alHead(ns)) == 0) {
		return xaBeLeafRwAllDeadP(ref, alTail(ns))
	} else {
		return nil
	}
}

// (R10p) Prune unused parameter j of non-entry block bn together with the matching argument of EVERY incoming CFG
// reference, touching only predecessor blocks in `preds[bn]` (work scales with target parameter width plus the total
// inspected predecessor terminator and operand size, including multi-arm switches, not the whole CFG). Preserves
// live values, CFG edges, dominance, and conservative `an`/`tch`.
// (R10s) Substitute and remove all block parameters of non-entry block `bn` when it has exactly one incoming edge
// `(pbn slot args)` with `pbn != bn` (so `pbn` strictly dominates `bn` and every `args[j]` dominates all uses of `ps[j]`).
func xaBeLeafRwR10s(ref any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	ps := func() any { if alTruthy(b) { return xaBeLeafRbParams(b) }; return nil }()
	rs := func() any { if (alTruthy(ps) && (!(alEqual(bn, alHead(alGet(ref, "order")))))) { return xaBeLeafRwRefsTo(ref, bn) }; return nil }()
	if (!(pairp(rs) &&
		(alTail(rs) == nil) &&
		(!(alEqual(nth(0, alHead(rs)), bn))) &&
		(xaListLen(nth(2, alHead(rs))) == xaListLen(ps)))) {
		return alSym("fail")
	} else {
		pbn := nth(0, alHead(rs))
		as := nth(2, alHead(rs))
		r1 := xaBeLeafRwR10sSubst(ref, ps, as)
		r2 := xaBeLeafRwR10sDrop(r1, pbn, bn, alWrap((xaListLen(ps) - 1)))
		return xaBeLeafRwDirty(xaBeLeafRwLog(r2, []any{alSym("r10s"), bn}))
	}
}

func xaBeLeafRwR10sSubst(ref any, ps any, as any) any {
	if ((ps == nil) || (as == nil)) {
		return ref
	} else {
		return xaBeLeafRwR10sSubst(
			xaBeLeafRwSubst(ref, xaAirVParamName(alHead(ps)), alHead(as)),
			alTail(ps),
			alTail(as),
		)
	}
}

func xaBeLeafRwR10sDrop(ref any, pbn any, bn any, j any) any {
	if (j < 0) {
		return ref
	} else {
		b := xaBeLeafRwBlk(ref, bn)
		return xaBeLeafRwR10sDrop(
			xaBeLeafRwDropArgRefs(
				xaBeLeafRwPutBlk(
					ref,
					xaBeLeafRbMk(
						bn,
						xaBeLeafRwDropNth(xaBeLeafRbParams(b), j),
						xaBeLeafRbInsts(b),
						xaBeLeafRbTerm(b),
						xaBeLeafRbAttrs(b),
					),
				),
				[]any{pbn},
				bn,
				j,
			),
			pbn,
			bn,
			alWrap((j - 1)),
		)
	}
}

func xaBeLeafRwR10p(ref any, bn any, j any) any {
	b := xaBeLeafRwBlk(ref, bn)
	ps := func() any { if alTruthy(b) { return xaBeLeafRbParams(b) }; return nil }()
	pn := func() any { if (alTruthy(ps) && (j < xaListLen(ps))) { return xaAirVParamName(nth(j, ps)) }; return nil }()
	if ((pn == nil) || alEqual(bn, alHead(alGet(ref, "order"))) || (!(xaBeLeafRwNuses(ref, pn) == 0))) {
		return alSym("fail")
	} else {
		pr := alGet(ref, "preds")
		pns := func() any { if alHas(pr, bn) { return mapKeys(alGet(pr, bn)) }; return nil }()
		return xaBeLeafRwLog(
			xaBeLeafRwDropArgRefs(
				xaBeLeafRwPutBlk(
					ref,
					xaBeLeafRbMk(
						bn,
						xaBeLeafRwDropNth(ps, j),
						xaBeLeafRbInsts(b),
						xaBeLeafRbTerm(b),
						xaBeLeafRbAttrs(b),
					),
				),
				pns,
				bn,
				j,
			),
			[]any{alSym("r10p"), bn, pn},
		)
	}
}

func xaBeLeafRwDropNth(xs any, j any) any {
	return xaBeLeafRwDropNthAcc(xs, j, nil)
}

func xaBeLeafRwDropNthAcc(xs any, j any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (j == 0) {
		return xaRevPrepend(acc, alTail(xs))
	} else {
		return xaBeLeafRwDropNthAcc(alTail(xs), alWrap((j - 1)), alCons(alHead(xs), acc))
	}
}

func xaBeLeafRwDropArgRefs(ref any, names any, bn any, j any) any {
	if (names == nil) {
		return ref
	} else {
		tm := xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(names)))
		return xaBeLeafRwDropArgRefs(
			xaBeLeafRwSetTerm(
				ref,
				alHead(names),
				xaAirMkTerm(
					xaAirTermOp(tm),
					xaBeLeafRwDropArgOps(xaAirTermArgs(tm), bn, j),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				),
			),
			alTail(names),
			bn,
			j,
		)
	}
}

func xaBeLeafRwDropArgOps(os any, bn any, j any) any {
	return xaBeLeafRwDropArgAcc(os, bn, j, nil)
}

func xaBeLeafRwDropArgAcc(os any, bn any, j any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if (pairp(alHead(os)) &&
		alEq(alHead(alHead(os)), alSym("blk-ref")) &&
		alEqual(nth(1, alHead(os)), bn)) {
		return xaBeLeafRwDropArgAcc(
			alTail(os),
			bn,
			j,
			alCons([]any{alSym("blk-ref"), bn, xaBeLeafRwDropNth(nth(2, alHead(os)), j)}, acc),
		)
	} else if (pairp(alHead(os)) &&
		alEq(alHead(alHead(os)), alSym("sw-arm")) &&
		pairp(nth(2, alHead(os))) &&
		alEqual(nth(1, nth(2, alHead(os))), bn)) {
		return xaBeLeafRwDropArgAcc(
			alTail(os),
			bn,
			j,
			alCons([]any{
				alSym("sw-arm"),
				nth(1, alHead(os)),
				[]any{alSym("blk-ref"), bn, xaBeLeafRwDropNth(nth(2, nth(2, alHead(os))), j)},
			}, acc),
		)
	} else {
		return xaBeLeafRwDropArgAcc(alTail(os), bn, j, alCons(alHead(os), acc))
	}
}

// (R10m) Merge non-cold single-predecessor jump successor `tgt` into non-cold block `pn` when `pn` ends in
// `(jump tgt args)` (all block-arg values are `var`s so R6/R9 operand forms stay intact, `tgt != pn`, `tgt != entry`,
// `tgt` is non-cold and not a `trap` block, and `tgt`'s sole incoming CFG reference is `pn` slot 0). Eliminates
// trivial straight-line jump chains left behind by folded fixnum/FFI/sandbox guards before the post-unbox block cap.
func xaBeLeafRwR10m(ref any, pn any) any {
	pb := xaBeLeafRwBlk(ref, pn)
	ta := func() any { if (alTruthy(pb) && (!alTruthy(xaBeLeafRwColdP(pb))) && alEqual(xaBeLeafRwTop(pb), "jump")) { return xaAirTermArgs(xaBeLeafRbTerm(pb)) }; return nil }()
	bref := func() any { if (pairp(ta) && pairp(alHead(ta)) && alEq(alHead(alHead(ta)), alSym("blk-ref"))) { return alHead(ta) }; return nil }()
	tgt := func() any { if alTruthy(bref) { return nth(1, bref) }; return nil }()
	jargs := func() any { if alTruthy(bref) { return nth(2, bref) }; return nil }()
	tb := func() any { if (alTruthy(tgt) && (!(alEqual(tgt, pn))) && (!(alEqual(tgt, alHead(alGet(ref, "order")))))) { return xaBeLeafRwBlk(ref, tgt) }; return nil }()
	rs := func() any { if alTruthy(tb) { return xaBeLeafRwRefsTo(ref, tgt) }; return nil }()
	tps := func() any { if alTruthy(tb) { return xaBeLeafRbParams(tb) }; return nil }()
	cv := alGet(ref, "conv")
	if (!(alTruthy(tb) &&
		(!alTruthy(xaBeLeafRwColdP(tb))) &&
		(!(alEqual(xaBeLeafRwTop(tb), "trap"))) &&
		(!(mapp(cv) && (alHas(cv, pn) || alHas(cv, tgt)))) &&
		pairp(rs) &&
		(alTail(rs) == nil) &&
		alEqual(nth(0, alHead(rs)), pn) &&
		(nth(1, alHead(rs)) == 0) &&
		(xaListLen(tps) == xaListLen(jargs)) &&
		alTruthy(xaBeLeafRwAllVarsP(jargs)) &&
		(!(alTruthy(xaBeLeafRwNamesAnyP(jargs, xaBeX64LeafNames(tps, nil))))))) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwR10mSubst(ref, tps, jargs)
		if alEq(r1, alSym("fail")) {
			return alSym("fail")
		} else {
			pb1 := xaBeLeafRwBlk(r1, pn)
			tb1 := xaBeLeafRwBlk(r1, tgt)
			mb := xaBeLeafRbMk(
				pn,
				xaBeLeafRbParams(pb1),
				xaAppendFast(xaBeLeafRbInsts(pb1), xaBeLeafRbInsts(tb1)),
				xaBeLeafRbTerm(tb1),
				xaBeLeafRbAttrs(pb1),
			)
			r2 := alPut(xaBeLeafRwPutBlk(xaBeLeafRwDelBlk(r1, tgt), mb), "order", xaBeLeafRwListRm(alGet(r1, "order"), tgt))
			return xaBeLeafRwDirty(xaBeLeafRwLog(r2, []any{alSym("r10m"), pn, tgt}))
		}
	}
}

// True when every operand in os is a `(var nm)`.
func xaBeLeafRwAllVarsP(os any) any {
	if (os == nil) {
		return true
	} else if alTruthy(xaBeLeafRwVname(alHead(os))) {
		return xaBeLeafRwAllVarsP(alTail(os))
	} else {
		return nil
	}
}

// Substitute merged block parameters `tps` with their single-edge `var` arguments `jargs`, propagating `vb`/`rp`.
func xaBeLeafRwR10mSubst(ref any, tps any, jargs any) any {
	if (tps == nil) {
		return ref
	} else {
		pnm := alHead(alHead(tps))
		anm := xaBeLeafRwVname(alHead(jargs))
		rp := alGet(ref, "rp")
		vb := func() any { if (alGet(ref, "vb") == nil) { return map[any]any{} }; return alGet(ref, "vb") }()
		prp := func() any { if (alTruthy(rp) && alHas(rp, pnm)) { return alGet(rp, pnm) }; return nil }()
		arp := func() any { if (alTruthy(rp) && alHas(rp, anm)) { return alGet(rp, anm) }; return nil }()
		if (alTruthy(prp) && alTruthy(arp) && (!(alEq(prp, arp)))) {
			return alSym("fail")
		} else {
			r1 := xaBeLeafRwSubst(ref, pnm, alHead(jargs))
			r2 := func() any { if (alTruthy(prp) && (arp == nil)) { return alPut(r1, "rp", alPut(alGet(r1, "rp"), anm, prp)) }; return r1 }()
			r3 := func() any { if alHas(vb, pnm) { return alPut(r2, "vb", alPut(vb, anm, true)) }; return r2 }()
			return xaBeLeafRwR10mSubst(r3, alTail(tps), alTail(jargs))
		}
	}
}

// R8 footprint (Theorem 2 dead cold-boxing, Sol R1 A3, Sol R2-M1; Sections 3.4-3.5), checked over the WHOLE block:
// only PRE_OPS instructions and dead boxing (a fresh `l.alloc`, an `l.store` whose DESTINATION operand is such a box and
// whose type, offset and value operands name no box, an `l.tag` of a box) precede the single slow `call.rt`, which MUST
// be the block's LAST instruction, immediately before its `ret` / `jump` / `br` / `trap` terminator: no instruction,
// not even a pure one, follows the call. A block without a call must end in `trap`. Every box and tagged box stays
// private: read only by instructions of the block (its stores as their destination, its tag, the terminal call), never
// by a terminator or another block. Returns t or nil.
func xaBeLeafRwR8BodyOkP(ref any, b any) any {
	r := xaBeLeafRwR8Scan(xaBeLeafRbInsts(b), nil, nil, nil)
	return alAnd(
		(!(alEq(r, alSym("fail")))),
		func() any {
			return alAnd(
				func() any { if alTruthy(nth(0, r)) { return xaBeX64LeafInP(xaBeLeafRwTop(b), []any{"ret", "jump", "br", "trap"}) }; return alEqual(xaBeLeafRwTop(b), "trap") }(),
				func() any {
					return xaBeLeafRwR8PrivateP(ref, xaBeLeafRbName(b), xaAppendFast(nth(1, r), nth(2, r)))
				},
			)
		},
	)
}

// Scan state `(call-p boxes tags)` after instructions is, or 'fail (a second call, or any instruction after the call).
func xaBeLeafRwR8Scan(is any, callP any, boxes any, tags any) any {
	if (is == nil) {
		return []any{callP, boxes, tags}
	} else {
		i := alHead(is)
		op := xaBeLeafRwOp(i)
		as := xaAirInstArgs(i)
		bt := xaAppendFast(boxes, tags)
		if alTruthy(callP) {
			return alSym("fail")
		} else if alEqual(op, "call.rt") {
			return xaBeLeafRwR8Scan(alTail(is), true, boxes, tags)
		} else if alTruthy(xaBeLeafRwPreInstP(i)) {
			if alTruthy(xaBeLeafRwNamesAnyP(as, bt)) {
				return alSym("fail")
			} else {
				return xaBeLeafRwR8Scan(alTail(is), nil, boxes, tags)
			}
		} else if (alEqual(op, "l.alloc") &&
			(!(alTruthy(xaBeLeafRwNamesAnyP(as, bt)))) &&
			alTruthy(xaBeLeafRwD0(i))) {
			return xaBeLeafRwR8Scan(alTail(is), nil, alCons(xaBeLeafRwD0(i), boxes), tags)
		} else if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			alTruthy(xaBeLeafRwVname(nth(1, as))) &&
			alTruthy(member(xaBeLeafRwVname(nth(1, as)), boxes)) &&
			(!(alTruthy(xaBeLeafRwNamesAnyP([]any{nth(0, as), nth(2, as), nth(3, as)}, bt))))) {
			return xaBeLeafRwR8Scan(alTail(is), nil, boxes, tags)
		} else if (alEqual(op, "l.tag") &&
			(xaListLen(as) == 2) &&
			alTruthy(xaBeLeafRwVname(alHead(as))) &&
			alTruthy(member(xaBeLeafRwVname(alHead(as)), boxes)) &&
			(!(alTruthy(xaBeLeafRwNamesAnyP(alTail(as), bt)))) &&
			alTruthy(xaBeLeafRwD0(i))) {
			return xaBeLeafRwR8Scan(alTail(is), nil, boxes, alCons(xaBeLeafRwD0(i), tags))
		} else {
			return alSym("fail")
		}
	}
}

// True when some operand of os reads a name of ns.
func xaBeLeafRwNamesAnyP(os any, ns any) any {
	if (ns == nil) {
		return nil
	} else if (xaBeLeafRwCountOps(os, alHead(ns), 0) > 0) {
		return true
	} else {
		return xaBeLeafRwNamesAnyP(os, alTail(ns))
	}
}

// True when every read of every name of ns is an instruction of block bn (no terminator, no other block).
func xaBeLeafRwR8PrivateP(ref any, bn any, ns any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaBeLeafRwR8SitesInP(xaBeLeafRwSites(ref, alHead(ns)), bn)) {
		return xaBeLeafRwR8PrivateP(ref, bn, alTail(ns))
	} else {
		return nil
	}
}

func xaBeLeafRwR8SitesInP(ss any, bn any) any {
	if (ss == nil) {
		return true
	} else if (alEqual(nth(0, alHead(ss)), bn) && alEq(nth(1, alHead(ss)), alSym("inst"))) {
		return xaBeLeafRwR8SitesInP(alTail(ss), bn)
	} else {
		return nil
	}
}

// (R8) Rewrite the reachable `("cold")` or trap block bn with `touched-effect[bn] == false` (strictly inside PRE)
// from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing (pruning unreachable blocks via
// a CFG walk on success). Checks body shape FIRST before computing/reading conservative cached `tch`. Within a round,
// keeps `an` and over-approximating `tch`, marking `"tch-stale"` when `bn` had outgoing edges so any later `R8` in the
// same round hitting a positive `tch` entry refreshes `tch` once (reusing cached `an`, zero extra `iv-analyze`).
func xaBeLeafRwR8(ref any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	if ((b == nil) ||
		alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))) ||
		(!(alTruthy(xaBeLeafRwColdP(b)) || alEqual(xaBeLeafRwTop(b), "trap"))) ||
		(!(alTruthy(xaBeLeafRwR8BodyOkP(ref, b))))) {
		return alSym("fail")
	} else {
		rt0 := xaBeLeafRwTouchedRes(ref)
		rt := func() any { if (alHas(alTail(rt0), bn) && alTruthy(alGet(alHead(rt0), "tch-stale"))) { return xaBeLeafRwTouchedRes(alPut(alPut(alHead(rt0), "tch", nil), "tch-stale", nil)) }; return rt0 }()
		ref1 := alHead(rt)
		tch := alTail(rt)
		if alHas(tch, bn) {
			return alSym("fail")
		} else {
			hadOut := pairp(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)))
			r2 := xaBeLeafRwPrune(
				xaBeLeafRwLog(
					xaBeLeafRwPutBlk(
						ref1,
						xaBeLeafRbMk(bn, xaBeLeafRbParams(b), nil, xaBeLeafRwBailTerm(), xaBeLeafRbAttrs(b)),
					),
					[]any{alSym("r8"), bn},
				),
			)
			if alTruthy(hadOut) {
				return alPut(r2, "tch-stale", true)
			} else {
				return r2
			}
		}
	}
}

// True when ref has at least one reachable block ending in `ret`.
func xaBeLeafRwHasRetP(ref any) any {
	return xaBeLeafRwHasRetNs(ref, alGet(ref, "order"))
}

func xaBeLeafRwHasRetNs(ref any, ns any) any {
	if (ns == nil) {
		return nil
	} else if alEqual(xaBeLeafRwTop(xaBeLeafRwBlk(ref, alHead(ns))), "ret") {
		return true
	} else {
		return xaBeLeafRwHasRetNs(ref, alTail(ns))
	}
}

// True when block b contains at least one instruction not admitted by `xa-be-leaf-ub-inst-ok-p` or ends in a non-bail trap.
func xaBeLeafRwHasIrredP(ref any, b any) any {
	return alOr(
		(alEqual(xaBeLeafRwTop(b), "trap") && (!alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))))),
		func() any {
			return xaBeLeafRwAnyIrredIs(ref, xaBeLeafRbInsts(b))
		},
	)
}

func xaBeLeafRwAnyIrredIs(ref any, is any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(func() any {
		i := alHead(is)
		a0 := func() any { if alEqual(xaBeLeafRwOp(i), "h.const") { return xaBeLeafRwArg(i, 0) }; return nil }()
		return ((!(alTruthy(xaBeLeafUbInstOkP(ref, i)))) &&
			(!(pairp(a0) && (alEq(alHead(a0), alSym("imm-nil")) || alEq(alHead(a0), alSym("imm-t"))))))
	}()) {
		return true
	} else {
		return xaBeLeafRwAnyIrredIs(ref, alTail(is))
	}
}

// (R8nc) Late Theorem-2 bailout of a non-entry (possibly non-cold) block bn strictly inside PRE (`touched-effect[bn] == false`):
// replaces the whole block from its entry by `(trap "leaf_bail")` (zero instructions of bn execute before bailout), prunes
// unreachable blocks, and requires at least one `ret` block to remain reachable so no degenerate all-bailout leaf is ever emitted.
func xaBeLeafRwR8nc(ref any, bn any) any {
	ord := alGet(ref, "order")
	b := func() any { if (pairp(ord) && (!(alEqual(bn, alHead(ord))))) { return xaBeLeafRwBlk(ref, bn) }; return nil }()
	if ((b == nil) || alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)))) {
		return alSym("fail")
	} else {
		rt0 := xaBeLeafRwTouchedRes(ref)
		rt := func() any { if (alHas(alTail(rt0), bn) && alTruthy(alGet(alHead(rt0), "tch-stale"))) { return xaBeLeafRwTouchedRes(alPut(alPut(alHead(rt0), "tch", nil), "tch-stale", nil)) }; return rt0 }()
		ref1 := alHead(rt)
		tch := alTail(rt)
		if alHas(tch, bn) {
			return alSym("fail")
		} else {
			hadOut := pairp(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)))
			r2 := xaBeLeafRwPrune(
				xaBeLeafRwLog(
					xaBeLeafRwPutBlk(
						ref1,
						xaBeLeafRbMk(bn, xaBeLeafRbParams(b), nil, xaBeLeafRwBailTerm(), xaBeLeafRbAttrs(b)),
					),
					[]any{alSym("r8"), bn},
				),
			)
			if (!alTruthy(xaBeLeafRwHasRetP(r2))) {
				return alSym("fail")
			} else if alTruthy(hadOut) {
				return alPut(r2, "tch-stale", true)
			} else {
				return r2
			}
		}
	}
}

