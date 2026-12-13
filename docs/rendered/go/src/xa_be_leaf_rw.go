// [Alien pure view (go) | 116 fns, 0 structs | 0 effectful]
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

// Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors) and C return type cret.
func xaBeLeafRwOfFn(fn any, cps any, cret any) any {
	blks := xaAirFnBlocks(fn)
	ob := xaBeLeafRwBlksOf(blks, 0, xaAirVNblks(blks), nil, map[any]any{})
	return xaBeLeafIvPuts(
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
			"log",
			nil,
			"an",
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

// Replace (or add) block record b.
func xaBeLeafRwPutBlk(ref any, b any) any {
	return alPut(ref, "blk", alPut(alGet(ref, "blk"), xaBeLeafRbName(b), b))
}

// Mark ref dirty (its cached analysis must be recomputed before the next interval proof).
func xaBeLeafRwDirty(ref any) any {
	return alPut(alPut(ref, "dirty", true), "an", nil)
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

// Number of reads of SSA name nm anywhere in ref (instructions, terminators, edge arguments).
func xaBeLeafRwNuses(ref any, nm any) any {
	return xaBeLeafRwNusesBlks(ref, alGet(ref, "order"), nm, 0)
}

func xaBeLeafRwNusesBlks(ref any, names any, nm any, n any) any {
	if (names == nil) {
		return n
	} else {
		b := xaBeLeafRwBlk(ref, alHead(names))
		return xaBeLeafRwNusesBlks(
			ref,
			alTail(names),
			nm,
			xaBeLeafRwCountOps(
				xaAirTermArgs(xaBeLeafRbTerm(b)),
				nm,
				xaBeLeafRwNusesInsts(xaBeLeafRbInsts(b), nm, n),
			),
		)
	}
}

func xaBeLeafRwNusesInsts(is any, nm any, n any) any {
	if (is == nil) {
		return n
	} else {
		return xaBeLeafRwNusesInsts(alTail(is), nm, xaBeLeafRwCountOps(xaAirInstArgs(alHead(is)), nm, n))
	}
}

// Use sites of nm: list of `(blkname kind inst)` with kind 'inst (inst record) or 'term (terminator).
func xaBeLeafRwSites(ref any, nm any) any {
	return xaBeLeafRwSitesBlks(ref, alGet(ref, "order"), nm, nil)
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

// Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil.
func xaBeLeafRwDef(ref any, nm any) any {
	return xaBeLeafRwDefBlks(ref, alGet(ref, "order"), nm)
}

func xaBeLeafRwDefBlks(ref any, names any, nm any) any {
	if (names == nil) {
		return nil
	} else {
		b := xaBeLeafRwBlk(ref, alHead(names))
		i := xaBeLeafRwDefInsts(xaBeLeafRbInsts(b), nm)
		if (!(i == nil)) {
			return alCons(alHead(names), i)
		} else if alTruthy(xaBeX64LeafInP(nm, xaBeX64LeafNames(xaBeLeafRbParams(b), nil))) {
			return alCons(alHead(names), alSym("param"))
		} else {
			return xaBeLeafRwDefBlks(ref, alTail(names), nm)
		}
	}
}

func xaBeLeafRwDefInsts(is any, nm any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(nm, xaBeX64LeafNames(xaAirInstDsts(alHead(is)), nil))) {
		return alHead(is)
	} else {
		return xaBeLeafRwDefInsts(alTail(is), nm)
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

// Replace every read of nm in ref by operand o.
func xaBeLeafRwSubst(ref any, nm any, o any) any {
	return xaBeLeafRwSubstBlks(ref, alGet(ref, "order"), nm, o)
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

// Delete the instruction defining nm (logged as `(rule blk dst op)`), wherever it is.
func xaBeLeafRwDelDef(ref any, nm any, rule any) any {
	d := xaBeLeafRwDef(ref, nm)
	if ((d == nil) || alEq(alTail(d), alSym("param"))) {
		return ref
	} else {
		b := xaBeLeafRwBlk(ref, alHead(d))
		return xaBeLeafRwLog(
			xaBeLeafRwPutBlk(
				ref,
				xaBeLeafRbMk(
					xaBeLeafRbName(b),
					xaBeLeafRbParams(b),
					xaBeLeafRwRmInst(xaBeLeafRbInsts(b), alTail(d), nil),
					xaBeLeafRbTerm(b),
					xaBeLeafRbAttrs(b),
				),
			),
			[]any{rule, alHead(d), nm, xaBeLeafRwOp(alTail(d))},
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

// Replace instruction old (by identity) with new in ref.
func xaBeLeafRwReplInst(ref any, bn any, old any, new_2 any) any {
	b := xaBeLeafRwBlk(ref, bn)
	return xaBeLeafRwPutBlk(
		ref,
		xaBeLeafRbMk(
			bn,
			xaBeLeafRbParams(b),
			xaBeLeafRwReplIs(xaBeLeafRbInsts(b), old, new_2, nil),
			xaBeLeafRbTerm(b),
			xaBeLeafRbAttrs(b),
		),
	)
}

func xaBeLeafRwReplIs(is any, old any, new_2 any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else if alEq(alHead(is), old) {
		return xaAppendFast(reverse(alCons(new_2, acc)), alTail(is))
	} else {
		return xaBeLeafRwReplIs(alTail(is), old, new_2, alCons(alHead(is), acc))
	}
}

// Replace instruction old (by identity) with a list of instructions news in block bn of ref.
func xaBeLeafRwReplInstMany(ref any, bn any, old any, news any) any {
	b := xaBeLeafRwBlk(ref, bn)
	return xaBeLeafRwPutBlk(
		ref,
		xaBeLeafRbMk(
			bn,
			xaBeLeafRbParams(b),
			xaBeLeafRwReplIsMany(xaBeLeafRbInsts(b), old, news, nil),
			xaBeLeafRbTerm(b),
			xaBeLeafRbAttrs(b),
		),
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

// Every reference `(pblk slot args)` to block nm from the terminators of ref, in block order.
func xaBeLeafRwRefsTo(ref any, nm any) any {
	return xaBeLeafRwRefsToBlks(ref, alGet(ref, "order"), nm, nil)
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
		return xaBeLeafRwRmBlks(
			xaBeLeafRwLog(
				alPut(alPut(ref, "order", xaBeLeafRwListRm(alGet(ref, "order"), alHead(dead))), "blk", xaBeLeafRwMapRm(alGet(ref, "blk"), alHead(dead))),
				[]any{alSym("prune"), alHead(dead)},
			),
			alTail(dead),
		)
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
	return xaBeLeafRwMapRmKs(m, mapKeys(m), k, map[any]any{})
}

func xaBeLeafRwMapRmKs(m any, ks any, k any, acc any) any {
	if (ks == nil) {
		return acc
	} else if alEqual(alHead(ks), k) {
		return xaBeLeafRwMapRmKs(m, alTail(ks), k, acc)
	} else {
		return xaBeLeafRwMapRmKs(m, alTail(ks), k, alPut(acc, alHead(ks), alGet(m, alHead(ks))))
	}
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

// True when block b contains a NON_PRE instruction.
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

// `touched-effect[b]` for every block: OR over ALL incoming edges of `touched-effect-out[pred]`, the entry block
// receiving ONE synthetic `false` edge (the C call); real backedges into entry are ordinary edges. Returns a map
// name -> t for every touched block.
func xaBeLeafRwTouched(ref any) any {
	return xaBeLeafRwTouchedFix(
		ref,
		map[any]any{},
		alWrap((alWrap((2 * xaListLen(alGet(ref, "order")))) + 2)),
	)
}

func xaBeLeafRwTouchedFix(ref any, tm any, fuel any) any {
	r := xaBeLeafRwTouchedPass(ref, alGet(ref, "order"), tm, nil)
	if ((!alTruthy(alTail(r))) || (fuel <= 0)) {
		return alHead(r)
	} else {
		return xaBeLeafRwTouchedFix(ref, alHead(r), alWrap((fuel - 1)))
	}
}

func xaBeLeafRwTouchedPass(ref any, names any, tm any, chg any) any {
	if (names == nil) {
		return alCons(tm, chg)
	} else {
		b := xaBeLeafRwBlk(ref, alHead(names))
		out := alOr(alHas(tm, alHead(names)), func() any { return xaBeLeafRwNonpreBlkP(b) })
		tm1 := func() any { if alTruthy(out) { return xaBeLeafRwMarkSuccs(xaBeLeafIvTermRefs(xaBeLeafRbTerm(b)), tm) }; return tm }()
		return xaBeLeafRwTouchedPass(
			ref,
			alTail(names),
			tm1,
			alOr(chg, func() any { return (!(alLen(tm1) == alLen(tm))) }),
		)
	}
}

func xaBeLeafRwMarkSuccs(rs any, tm any) any {
	if (rs == nil) {
		return tm
	} else {
		return xaBeLeafRwMarkSuccs(alTail(rs), alPut(tm, nth(1, alHead(rs)), true))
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
				alPut(alPut(ref, "order", ord), "blk", xaBeLeafRwMapRm(alGet(ref, "blk"), xaBeLeafRbName(b))),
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
// remove every block unreachable after the fold (prove before prune: the decision is computed before any removal).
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
		return xaBeLeafRwPrune(xaBeLeafRwLog(xaBeLeafRwSetTerm(ref1, bn, tm), []any{alSym("r1"), bn, d}))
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

// (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use.
func xaBeLeafRwR10(ref any, nm any) any {
	ins := xaBeLeafRwDinst(ref, nm)
	if ((ins == nil) ||
		(!alTruthy(xaBeLeafRwPureP(ins))) ||
		(!(alTruthy(xaBeLeafRwAllDeadP(ref, xaBeX64LeafNames(xaAirInstDsts(ins), nil)))))) {
		return alSym("fail")
	} else {
		return xaBeLeafRwDirty(xaBeLeafRwDelDef(ref, nm, alSym("r10")))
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

// (R10) Prune the unused parameter at index j of non-entry block bn together with the matching argument of EVERY
// incoming CFG reference (every jump, both br targets, every switch target).
func xaBeLeafRwR10p(ref any, bn any, j any) any {
	b := xaBeLeafRwBlk(ref, bn)
	ps := func() any { if alTruthy(b) { return xaBeLeafRbParams(b) }; return nil }()
	pn := func() any { if (alTruthy(ps) && (j < xaListLen(ps))) { return xaAirVParamName(nth(j, ps)) }; return nil }()
	if ((pn == nil) || alEqual(bn, alHead(alGet(ref, "order"))) || (!(xaBeLeafRwNuses(ref, pn) == 0))) {
		return alSym("fail")
	} else {
		return xaBeLeafRwDirty(
			xaBeLeafRwLog(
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
					alGet(ref, "order"),
					bn,
					j,
				),
				[]any{alSym("r10p"), bn, pn},
			),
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
// from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing; the bailout re-runs the whole
// call on `xa_lf_slow_<c-sym>` from unchanged inputs (Theorem 2).
func xaBeLeafRwR8(ref any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	tch := xaBeLeafRwTouched(ref)
	if ((b == nil) ||
		alHas(tch, bn) ||
		alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b))) ||
		(!(alTruthy(xaBeLeafRwColdP(b)) || alEqual(xaBeLeafRwTop(b), "trap"))) ||
		(!(alTruthy(xaBeLeafRwR8BodyOkP(ref, b))))) {
		return alSym("fail")
	} else {
		return xaBeLeafRwDirty(
			xaBeLeafRwPrune(
				xaBeLeafRwLog(
					xaBeLeafRwPutBlk(
						ref,
						xaBeLeafRbMk(bn, xaBeLeafRbParams(b), nil, xaBeLeafRwBailTerm(), xaBeLeafRbAttrs(b)),
					),
					[]any{alSym("r8"), bn},
				),
			),
		)
	}
}

