// [Alien pure view (go) | 235 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// State vector: 6-slot hot (vec vid insts-rev fblks-rev bid blk-hdr cold) + 15-slot cold
// Hot slots:
//  0: next-vid       1: cur-binsts-rev  2: fblks-rev       3: next-bid
//  4: blk-hdr (nil or (vec bname bparams battrs))           5: cold (15 slots)
// Cold slots:
//  0: used-vals      1: used-blks       2: subst           3: cur-src
//  4: kind-map       5: data-kind-map   6: f64-unbox-map   7: elide-box-set
//  8: trap-type (nil or (cons bid src))
//  9: vector shape facts (nil or 9-slot vec, see xa-air-h2l-vs-*)
// 10: block-local `h.f64.unbox` results (used only in their defining block; renamed instead of copied)
// 11: structurally tag-0 fixnum values (xa-air-h2l-note-fxw)
// 12: u64-unbox-map (boxed `val` -> raw unboxed `i64` SSA vreg)
// 13: elide-u64-set (u64-producing destinations whose `val` boxing is elided)
// 14: o2-p (non-nil for `-O2` non-compact functions enabling heavy inline HAMT lowerings)
func xaAirH2lMkSt(usedVals any, usedBlks any, subst any) any {
	return []any{
		0,
		nil,
		nil,
		0,
		nil,
		[]any{
			usedVals,
			usedBlks,
			subst,
			nil,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nil,
			nil,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
		},
	}
}

// Read the next SSA value counter for fresh `l_*` AIR-L virtual registers.
func xaAirH2lStVid(st any) any {
	return alVecRef(st, 0)
}

// Read the reversed instruction list accumulated in the currently open AIR-L block.
func xaAirH2lStInsts(st any) any {
	return alVecRef(st, 1)
}

// Read the reversed list of finalized raw AIR-L basic blocks for the current function.
func xaAirH2lStFblks(st any) any {
	return alVecRef(st, 2)
}

// Read the next basic-block counter for fresh `lb_*` AIR-L block labels.
func xaAirH2lStBid(st any) any {
	return alVecRef(st, 3)
}

// Read the set of pre-existing SSA value names in the function that fresh `l_*` names must skip.
func xaAirH2lStUvals(st any) any {
	return alVecRef(alVecRef(st, 5), 0)
}

// Read the set of pre-existing basic-block labels in the function that fresh `lb_*` names must skip.
func xaAirH2lStUblks(st any) any {
	return alVecRef(alVecRef(st, 5), 1)
}

// Read the variable substitution map collapsing eliminated `h.refine`/`h.check` results to their source
// SSA values.
func xaAirH2lStSubst(st any) any {
	return alVecRef(alVecRef(st, 5), 2)
}

// Read the source-location metadata attached to the AIR-H instruction currently being lowered.
func xaAirH2lStSrc(st any) any {
	return alVecRef(alVecRef(st, 5), 3)
}

// Read the SSA value-to-kind map used to elide redundant tag checks during H->L lowering.
func xaAirH2lStKmap(st any) any {
	return alVecRef(alVecRef(st, 5), 4)
}

// Read the module data-label-to-kind map used to infer constant kinds from `imm-data` operands.
func xaAirH2lStDkmap(st any) any {
	return alVecRef(alVecRef(st, 5), 5)
}

// Read the per-block map from boxed `val` f64 destinations to their live unboxed `f64` SSA counterparts.
func xaAirH2lStF64map(st any) any {
	return alVecRef(alVecRef(st, 5), 6)
}

// Read the set of f64-producing SSA destinations whose heap box allocation can be elided safely.
func xaAirH2lStElidebox(st any) any {
	return alVecRef(alVecRef(st, 5), 7)
}

// Read the shared per-function trap-block alist `(kind bid . src)`, or `'no-share` inside arena/catch regions.
func xaAirH2lStTraptype(st any) any {
	return alVecRef(alVecRef(st, 5), 8)
}

// Rebuild the hot 6-slot H->L state vector with a replacement cold state vector.
func xaAirH2lStWithCold(st any, ncold any) any {
	return []any{
		alVecRef(st, 0),
		alVecRef(st, 1),
		alVecRef(st, 2),
		alVecRef(st, 3),
		alVecRef(st, 4),
		ncold,
	}
}

// Advance the hot `l_*` SSA value counter in the H->L state.
func xaAirH2lStSetVid(st any, vid any) any {
	return []any{vid, alVecRef(st, 1), alVecRef(st, 2), alVecRef(st, 3), alVecRef(st, 4), alVecRef(st, 5)}
}

// Atomically advance the `l_*` SSA value counter and prepend an emitted AIR-L instruction.
func xaAirH2lStSetVidInst(st any, vid any, ins any) any {
	return []any{
		vid,
		alCons(ins, alVecRef(st, 1)),
		alVecRef(st, 2),
		alVecRef(st, 3),
		alVecRef(st, 4),
		alVecRef(st, 5),
	}
}

// Prepend a lowered AIR-L instruction onto the currently open block's reversed instruction list.
func xaAirH2lStPushInst(st any, ins any) any {
	return vecSet(st, 1, alCons(ins, alVecRef(st, 1)))
}

// Update the next `lb_*` basic-block ID counter in the hot H->L state.
func xaAirH2lStSetBid(st any, bid any) any {
	return []any{alVecRef(st, 0), alVecRef(st, 1), alVecRef(st, 2), bid, alVecRef(st, 4), alVecRef(st, 5)}
}

// Replace the currently open AIR-L block header and instruction list.
func xaAirH2lStSetBlk(st any, bname any, bparams any, binsts any, battrs any) any {
	hdr := func() any { if ((bname == nil) && (bparams == nil) && (battrs == nil)) { return nil }; return []any{bname, bparams, battrs} }()
	return []any{alVecRef(st, 0), binsts, alVecRef(st, 2), alVecRef(st, 3), hdr, alVecRef(st, 5)}
}

// Append a closed raw AIR-L block to the finished list and clear the open block header and instructions.
func xaAirH2lStAddFblk(st any, fblk any) any {
	return []any{
		alVecRef(st, 0),
		nil,
		alCons(fblk, alVecRef(st, 2)),
		alVecRef(st, 3),
		nil,
		alVecRef(st, 5),
	}
}

// Set the current source-location tag propagated to all AIR-L instructions emitted for the active H instruction.
func xaAirH2lStSetSrc(st any, src any) any {
	c := alVecRef(st, 5)
	if alEq(alVecRef(c, 3), src) {
		return st
	} else {
		return xaAirH2lStWithCold(st, vecSet(c, 3, src))
	}
}

// Install the precomputed SSA `kind-map` and module `data-kind-map` into the H->L state.
func xaAirH2lStSetKinds(st any, kindMap any, dataMap any) any {
	c := alVecRef(st, 5)
	return xaAirH2lStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			alVecRef(c, 3),
			kindMap,
			dataMap,
			alVecRef(c, 6),
			alVecRef(c, 7),
			alVecRef(c, 8),
			alVecRef(c, 9),
			alVecRef(c, 10),
			alVecRef(c, 11),
			alVecRef(c, 12),
			alVecRef(c, 13),
			alVecRef(c, 14),
		},
	)
}

// Read the function-wide boxed-to-unboxed `u64` raw `i64` tracking map.
func xaAirH2lStU64map(st any) any {
	return alVecRef(alVecRef(st, 5), 12)
}

// Replace the boxed-to-unboxed `u64` raw `i64` tracking map.
func xaAirH2lStSetU64map(st any, u64map any) any {
	c := alVecRef(st, 5)
	if alEq(alVecRef(c, 12), u64map) {
		return st
	} else {
		return xaAirH2lStWithCold(st, vecSet(c, 12, u64map))
	}
}

// Read the precomputed set of u64 destinations whose `val` boxing can be elided.
func xaAirH2lStElideu64(st any) any {
	return alVecRef(alVecRef(st, 5), 13)
}

// Install the precomputed set of u64 destinations whose `val` boxing can be elided.
func xaAirH2lStSetElideu64(st any, m any) any {
	c := alVecRef(st, 5)
	return xaAirH2lStWithCold(st, vecSet(c, 13, m))
}

// Read whether heavy `-O2` inline H->L lowerings (e.g. fixnum/short-string HAMT map-get) are enabled.
func xaAirH2lStO2P(st any) any {
	return alVecRef(alVecRef(st, 5), 14)
}

// Enable or disable heavy `-O2` inline H->L lowerings for the current function.
func xaAirH2lStSetO2(st any, o2P any) any {
	c := alVecRef(st, 5)
	return xaAirH2lStWithCold(st, vecSet(c, 14, o2P))
}

// Replace the function-wide boxed-to-unboxed `f64` tracking map (entries valid wherever `def-blk[dst]` dominates under SSA).
func xaAirH2lStSetF64map(st any, f64map any) any {
	c := alVecRef(st, 5)
	if alEq(alVecRef(c, 6), f64map) {
		return st
	} else {
		return xaAirH2lStWithCold(st, vecSet(c, 6, f64map))
	}
}

// Install the precomputed set of f64 destinations whose heap boxing can be elided.
func xaAirH2lStSetElidebox(st any, elidebox any) any {
	c := alVecRef(st, 5)
	return xaAirH2lStWithCold(st, vecSet(c, 7, elidebox))
}

// Update the shared trap-block registry (or set `'no-share` for functions containing regions).
func xaAirH2lStSetTraptype(st any, tt any) any {
	c := alVecRef(st, 5)
	return xaAirH2lStWithCold(st, vecSet(c, 8, tt))
}

// Read the set of block-local `h.f64.unbox` results.
func xaAirH2lStLocalf(st any) any {
	return alVecRef(alVecRef(st, 5), 10)
}

// Install the set of block-local `h.f64.unbox` results.
func xaAirH2lStSetLocalf(st any, m any) any {
	c := alVecRef(st, 5)
	return xaAirH2lStWithCold(st, vecSet(c, 10, m))
}

// Replace the substitution map (block-local renames are added and dropped around one block).
func xaAirH2lStSetSubst(st any, subst any) any {
	c := alVecRef(st, 5)
	if alEq(alVecRef(c, 2), subst) {
		return st
	} else {
		return xaAirH2lStWithCold(st, vecSet(c, 2, subst))
	}
}

// Read the per-function vector shape facts (`xa-air-h2l-vs-analyze`), or nil when disabled.
func xaAirH2lStVs(st any) any {
	return alVecRef(alVecRef(st, 5), 9)
}

// Replace the vector shape facts.
func xaAirH2lStSetVs(st any, vs any) any {
	c := alVecRef(st, 5)
	return xaAirH2lStWithCold(st, vecSet(c, 9, vs))
}

// Read the set of values whose lowering made them fixnums by construction (xa-air-h2l-note-fxw).
func xaAirH2lStFxw(st any) any {
	return alVecRef(alVecRef(st, 5), 11)
}

// True when instruction `ins` defines `w` with its low 3 bits zero by construction: a left shift by 3 or more, or an
// `l.and` or `l.mul` with an immediate multiple of 8. alien-ir-verify proves the same results fixnums (GC-root rule
// R1) from the machine code alone, without the compiler's facts.
func xaAirH2lTag0DefP(ins any, w any) any {
	ds := xaAirInstDsts(ins)
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	return alAnd(
		pairp(ds),
		func() any {
			return alAnd(
				(alTail(ds) == nil),
				func() any {
					return alAnd(
						alEqual(xaAirVDstName(alHead(ds)), w),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"),
								func() any {
									return alAnd(
										pairp(args),
										func() any {
											return alAnd(
												pairp(alTail(args)),
												func() any {
													return func() any {
														a0 := alHead(args)
														a1 := nth(1, args)
														if alEqual(op, "l.shl") {
															return alAnd(
																alEq(xaAirVOpTag(a1), alSym("imm-i")),
																func() any {
																	return alAnd(xaAirLFixnumFits(xaAirVOpArg1(a1)), func() any { return ((xaAirVOpArg1(a1) & 63) >= 3) })
																},
															)
														} else if (alEqual(op, "l.and") || alEqual(op, "l.mul")) {
															return ((alEq(xaAirVOpTag(a1), alSym("imm-i")) && (alMod(xaAirVOpArg1(a1), 8) == 0)) ||
																(alEq(xaAirVOpTag(a0), alSym("imm-i")) && (alMod(xaAirVOpArg1(a0), 8) == 0)))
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
						},
					)
				},
			)
		},
	)
}

// Before `dname` is defined by `(l.fix.word w)`, record it as a fixnum by construction when the instruction emitted
// just before defines `w` that way (xa-air-h2l-tag0-def-p), as the inline word, byte and shift lowerings do; returns
// the state. A product keeps such a value as its tagged factor (xa-air-h2l-mul-untag-b-p).
func xaAirH2lNoteFxw(dname any, op any, args any, st any) any {
	if (alEqual(op, "l.fix.word") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		pairp(xaAirH2lStInsts(st)) &&
		alTruthy(xaAirH2lTag0DefP(alHead(xaAirH2lStInsts(st)), xaAirVOpArg1(alHead(args))))) {
		c := alVecRef(st, 5)
		return xaAirH2lStWithCold(st, vecSet(c, 11, alPut(alVecRef(c, 11), dname, true)))
	} else {
		return st
	}
}

// True when operand `opnd` of a fixnum product carries a tag witness alien-ir-verify sees in the machine code: this
// lowering tag-checks it (`fix` nil: not statically proven) or it is a fixnum by construction (xa-air-h2l-note-fxw).
func xaAirH2lMulWitnessP(opnd any, fix any, st any) any {
	return ((!alTruthy(fix)) ||
		(alEq(xaAirVOpTag(opnd), alSym("var")) && alHas(xaAirH2lStFxw(st), xaAirVOpArg1(opnd))))
}

// True when a product of two variable fixnums untags its second operand instead of its first. `(w >> 3) * v` is
// tag-correct only when `v` is a fixnum, so the tagged factor must be the operand with a visible witness whenever
// only one has one. Untagging a fixnum by construction (`x << 3`) lets strength reduction fold `(x << 3) >> 3` to
// the raw `x`, leaving a raw times a fact-trusted factor that alien-ir-verify cannot prove a fixnum (R1) when the
// product is live across a GC call, such as the cold call of an inline `bytes-u64-at`.
func xaAirH2lMulUntagBP(aOp any, bOp any, aFix any, bFix any, st any) any {
	return alAnd(
		(!(alTruthy(xaAirH2lMulWitnessP(bOp, bFix, st)))),
		func() any {
			return xaAirH2lMulWitnessP(aOp, aFix, st)
		},
	)
}

// Defining instruction of SSA var `vn` in `fn` (its first destination is `vn`), or nil for a block parameter.
func xaAirLR1wDef(vn any, fn any) any {
	blocks := xaAirFnBlocks(fn)
	ve := xaAirVValEntry(vn, xaAirFnValtbl(fn))
	b := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
	i := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
	if ((!numberp(b)) || (!numberp(i)) || (b < 0) || (i < 0) || (b >= xaAirVNblks(blocks))) {
		return nil
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blocks, b))
		d := func() any { if (i < xaAirVNinsts(insts)) { return xaAirVInstAt(insts, i) }; return nil }()
		ds := func() any { if (d == nil) { return nil }; return xaAirInstDsts(d) }()
		if (pairp(ds) && alEqual(xaAirVDstName(alHead(ds)), vn)) {
			return d
		} else {
			return nil
		}
	}
}

// True when `ins` may reach a safepoint or a call: a call, an allocation, a barrier store (`l.store.wb`, whose
// remembered-set slow path is a call) or any AIR-H op.
func xaAirLR1wCallInsP(ins any) any {
	o := alStr(xaAirInstOp(ins))
	return alOr(
		xaAirVAnyCallOpP(o),
		func() any {
			return alOr(
				stringEqAt(o, 0, "l.alloc"),
				func() any {
					return alOr(alEqual(o, "l.store.wb"), func() any { return stringEqAt(o, 0, "h.") })
				},
			)
		},
	)
}

// True when an instruction of `insts[i..n)` satisfies xa-air-l-r1w-call-ins-p.
func xaAirLR1wCallsP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirLR1wCallInsP(alVecRef(insts, i))) {
		return true
	} else {
		return xaAirLR1wCallsP(insts, alWrap((i + 1)), n)
	}
}

// Block names a terminator's operands `args` target (`blk-ref` operands and the targets of `sw-arm` operands).
func xaAirLR1wTargets(args any, acc any) any {
	if (args == nil) {
		return acc
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref")) {
		return xaAirLR1wTargets(alTail(args), alCons(xaAirVOpArg1(alHead(args)), acc))
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("sw-arm")) {
		return xaAirLR1wTargets(alTail(args), alCons(xaAirVOpArg1(nth(2, alHead(args))), acc))
	} else {
		return xaAirLR1wTargets(alTail(args), acc)
	}
}

// xa-air-l-r1w-preds entries for edges from block `b` to the names `ts` using in-place `!map`.
// !unique: m: !map, -> !map
func xaAirLR1wPredsAdd(ts any, b any, m map[any]any) map[any]any {
	if (ts == nil) {
		return m
	} else {
		e := alGet(m, alHead(ts))
		return xaAirLR1wPredsAdd(
			alTail(ts),
			b,
			alPut(m, alHead(ts), func() any { if (e == nil) { return alCons(1, b) }; return alCons(alWrap((alHead(e) + 1)), b) }()),
		)
	}
}

// Names of the handler blocks `h.catch.enter` instructions of `insts[i..n)` name (implicit unwind edges).
func xaAirLR1wCatchTargets(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		return xaAirLR1wCatchTargets(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if alEqual(alStr(xaAirInstOp(ins)), "h.catch.enter") { return xaAirLR1wTargets(xaAirInstArgs(ins), acc) }; return acc }(),
		)
	}
}

// Map from block name to `(edge-count . last-predecessor-index)` over `blocks[b..nb)`: terminator edges, the implicit
// edges of `h.catch.enter` handlers, and (seeded by xa-air-l-r1w-fn) the function entry into block 0.
// !unique: m: !map, -> !map
func xaAirLR1wPreds(blocks any, b any, nb any, m map[any]any) map[any]any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		insts := xaAirBlkInsts(blk)
		ts := func() any { if (!(tm == nil)) { return xaAirLR1wTargets(xaAirTermArgs(tm), nil) }; return nil }()
		return xaAirLR1wPreds(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirLR1wPredsAdd(xaAirLR1wCatchTargets(insts, 0, alLen(insts), ts), b, m),
		)
	}
}

// True when SSA var `vn` is defined before position `j` of block `b` with no instruction that may call in between
// (xa-air-l-r1w-call-ins-p): in `b` itself, or in one of up to `k` unique predecessors reached through call-free blocks.
func xaAirLR1wLocalP(vn any, b any, j any, fn any, preds any, k any) any {
	blocks := xaAirFnBlocks(fn)
	ve := xaAirVValEntry(vn, xaAirFnValtbl(fn))
	db := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
	di := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
	insts := xaAirBlkInsts(alVecRef(blocks, b))
	here := (numberp(db) && (db == b))
	if (!numberp(di)) {
		return nil
	} else if alTruthy(xaAirLR1wCallsP(
		insts,
		func() any { if alTruthy(here) { return alWrap((di + 1)) }; return 0 }(),
		j,
	)) {
		return nil
	} else if alTruthy(here) {
		return (di < j)
	} else if (k <= 0) {
		return nil
	} else {
		e := alGet(preds, xaAirBlkName(alVecRef(blocks, b)))
		return alAnd(
			(!(e == nil)),
			func() any {
				return alAnd(
					(alHead(e) == 1),
					func() any {
						return alAnd(
							(alTail(e) >= 0),
							func() any {
								return xaAirLR1wLocalP(
									vn,
									alTail(e),
									alLen(xaAirBlkInsts(alVecRef(blocks, alTail(e)))),
									fn,
									preds,
									alWrap((k - 1)),
								)
							},
						)
					},
				)
			},
		)
	}
}

// True when product factor `op` of the multiply at `insts[j]` of block `b` is a fixnum word alien-ir-verify proves
// whatever the register allocation: a constant multiple of 8, or an i64 left shift by 3 or more or `l.and` / `l.mul`
// by a multiple of 8 defined with no call before the multiply (xa-air-l-r1w-local-p; the proof then survives every
// move, spill and reload).
func xaAirLR1wBuiltP(op any, b any, j any, fn any, preds any) any {
	if alEq(xaAirVOpTag(op), alSym("imm-i")) {
		n := xaAirVOpArg1(op)
		return (numberp(n) && (!f64p(n)) && (alMod(n, 8) == 0))
	} else if alEq(xaAirVOpTag(op), alSym("var")) {
		d := xaAirLR1wDef(xaAirVOpArg1(op), fn)
		return alAnd(
			(!(d == nil)),
			func() any {
				return alAnd(
					xaAirH2lTag0DefP(d, xaAirVOpArg1(op)),
					func() any {
						return xaAirLR1wLocalP(xaAirVOpArg1(op), b, j, fn, preds, 4)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// True when `insts[j]` (an `l.mul`) is followed by an `l.mulh` / `l.umulh` of the same operands, which the x86-64
// backend fuses into a one-operand multiply that carries no fixnum proof.
func xaAirLR1wMulhNextP(insts any, j any) any {
	return alAnd(
		(alWrap((j + 1)) < alLen(insts)),
		func() any {
			return func() any {
				nx := alVecRef(insts, alWrap((j + 1)))
				return alAnd(
					xaAirLR1wEq2(alStr(xaAirInstOp(nx)), "l.mulh", "l.umulh"),
					func() any {
						return alEqual(xaAirInstArgs(nx), xaAirInstArgs(alVecRef(insts, j)))
					},
				)
			}()
		},
	)
}

// True when string `s` equals `a` or `b`.
func xaAirLR1wEq2(s any, a any, b any) any {
	return (alEqual(s, a) || alEqual(s, b))
}

// True when the `l.mul` / `l.mul.ovf` at `insts[j]` of block `b` has a register-allocation-proof fixnum factor
// (xa-air-l-r1w-built-p) and no fused high multiply (xa-air-l-r1w-mulh-next-p): its product is a proven fixnum.
func xaAirLR1wMulOkP(insts any, j any, b any, fn any, preds any) any {
	a := xaAirInstArgs(alVecRef(insts, j))
	return alAnd(
		pairp(a),
		func() any {
			return alAnd(
				pairp(alTail(a)),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirLR1wMulhNextP(insts, j)))),
						func() any {
							return alOr(
								xaAirLR1wBuiltP(nth(0, a), b, j, fn, preds),
								func() any {
									return xaAirLR1wBuiltP(nth(1, a), b, j, fn, preds)
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when operand `op` is a var in the tainted set `tm`.
func xaAirLR1wTaintedOpP(op any, tm any) any {
	return (alEq(xaAirVOpTag(op), alSym("var")) && alHas(tm, xaAirVOpArg1(op)))
}

// True when some operand of `args` is tainted (xa-air-l-r1w-tainted-op-p).
func xaAirLR1wAnyTaintedP(args any, tm any) any {
	if (args == nil) {
		return nil
	} else if alTruthy(xaAirLR1wTaintedOpP(alHead(args), tm)) {
		return true
	} else {
		return xaAirLR1wAnyTaintedP(alTail(args), tm)
	}
}

// True when `ins` re-establishes a fixnum proof whatever its inputs: an `l.and` with an immediate multiple of 8 or a
// left shift by an immediate 3 or more.
func xaAirLR1wClearsP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	a := xaAirInstArgs(ins)
	return alAnd(
		pairp(a),
		func() any {
			return alAnd(
				pairp(alTail(a)),
				func() any {
					return func() any {
						c := nth(1, a)
						return alAnd(
							alEq(xaAirVOpTag(c), alSym("imm-i")),
							func() any {
								return alAnd(
									numberp(xaAirVOpArg1(c)),
									func() any {
										return alAnd(
											(!f64p(xaAirVOpArg1(c))),
											func() any {
												return alOr(
													(alEqual(op, "l.and") && (alMod(xaAirVOpArg1(c), 8) == 0)),
													func() any {
														return alAnd(
															alEqual(op, "l.shl"),
															func() any {
																return alAnd(xaAirLFixnumFits(xaAirVOpArg1(c)), func() any { return ((xaAirVOpArg1(c) & 63) >= 3) })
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
					}()
				},
			)
		},
	)
}

// True when the first destination of `ins` is tainted by it, given the tainted set `tm`: an unproven product
// (xa-air-l-r1w-mul-ok-p) or an `i64` op other than a proof-restoring one (xa-air-l-r1w-clears-p) with a tainted
// operand. A tainted value may be a raw word to alien-ir-verify.
func xaAirLR1wTaintsP(insts any, j any, b any, fn any, preds any, tm any) any {
	ins := alVecRef(insts, j)
	ds := xaAirInstDsts(ins)
	op := alStr(xaAirInstOp(ins))
	return alAnd(
		pairp(ds),
		func() any {
			return alAnd(
				alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"),
				func() any {
					return func() any {
						if alTruthy(xaAirLR1wEq2(op, "l.mul", "l.mul.ovf")) {
							return (!(alTruthy(xaAirLR1wMulOkP(insts, j, b, fn, preds))))
						} else if alTruthy(xaAirLR1wClearsP(ins)) {
							return nil
						} else if alTruthy(stringEqAt(op, 0, "l.")) {
							return xaAirLR1wAnyTaintedP(xaAirInstArgs(ins), tm)
						} else {
							return nil
						}
					}()
				},
			)
		},
	)
}

// Tainted set `tm` after the instructions `insts[j..n)` of block `b`.
func xaAirLR1wTaintInsts(insts any, j any, n any, b any, fn any, preds any, tm any) any {
	if (j >= n) {
		return tm
	} else {
		return xaAirLR1wTaintInsts(
			insts,
			alWrap((j + 1)),
			n,
			b,
			fn,
			preds,
			func() any { if alTruthy(xaAirLR1wTaintsP(insts, j, b, fn, preds, tm)) { return alPut(tm, xaAirVDstName(alHead(xaAirInstDsts(alVecRef(insts, j)))), true) }; return tm }(),
		)
	}
}

// Tainted set `tm` after marking each `i64` block parameter of `params` whose incoming argument in `vals` is tainted.
func xaAirLR1wTaintParams(params any, vals any, tm any) any {
	if ((params == nil) || (vals == nil)) {
		return tm
	} else {
		return xaAirLR1wTaintParams(
			alTail(params),
			alTail(vals),
			func() any {
				if (alEqual(alStr(xaAirVParamType(alHead(params))), "i64") &&
					alTruthy(xaAirLR1wTaintedOpP(alHead(vals), tm))) {
					return alPut(tm, xaAirVParamName(alHead(params)), true)
				} else {
					return tm
				}
			}(),
		)
	}
}

// Tainted set `tm` after the edge arguments of terminator operands `args` (`blk-ref` and `sw-arm` targets).
func xaAirLR1wTaintEdges(args any, fn any, tm any) any {
	if (args == nil) {
		return tm
	} else {
		a := alHead(args)
		br := func() any {
			if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
				return a
			} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		bi := func() any { if (br == nil) { return nil }; return alGet(xaAirFnBlkidx(fn), xaAirVOpArg1(br)) }()
		return xaAirLR1wTaintEdges(
			alTail(args),
			fn,
			func() any { if numberp(bi) { return xaAirLR1wTaintParams(xaAirBlkParams(alVecRef(xaAirFnBlocks(fn), bi)), nth(2, br), tm) }; return tm }(),
		)
	}
}

// One pass of the taint analysis over `blocks[b..nb)`.
func xaAirLR1wTaintBlks(blocks any, b any, nb any, fn any, preds any, tm any) any {
	if (b >= nb) {
		return tm
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm1 := xaAirLR1wTaintInsts(insts, 0, alLen(insts), b, fn, preds, tm)
		term := xaAirBlkTerm(blk)
		return xaAirLR1wTaintBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			fn,
			preds,
			func() any { if (!(term == nil)) { return xaAirLR1wTaintEdges(xaAirTermArgs(term), fn, tm1) }; return tm1 }(),
		)
	}
}

// Fixpoint of xa-air-l-r1w-taint-blks from `tm` (the set only grows, so it ends within the number of values).
func xaAirLR1wTaintFix(blocks any, nb any, fn any, preds any, tm any) any {
	tm1 := xaAirLR1wTaintBlks(blocks, 0, nb, fn, preds, tm)
	if (alLen(tm1) == alLen(tm)) {
		return tm1
	} else {
		return xaAirLR1wTaintFix(blocks, nb, fn, preds, tm1)
	}
}

// `attrs` without its `tag0` entries.
func xaAirLR1wDropTag0(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), "tag0")) {
		return xaAirLR1wDropTag0(alTail(attrs), acc)
	} else {
		return xaAirLR1wDropTag0(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// True when `ins` is an `l.fix.word` carrying `tag0` whose operand is tainted in `tm`.
func xaAirLR1wStripP(ins any, tm any) any {
	return alAnd(
		alEqual(alStr(xaAirInstOp(ins)), "l.fix.word"),
		func() any {
			return alAnd(
				xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0"),
				func() any {
					return alAnd(
						pairp(xaAirInstArgs(ins)),
						func() any {
							return xaAirLR1wTaintedOpP(alHead(xaAirInstArgs(ins)), tm)
						},
					)
				},
			)
		},
	)
}

// Instructions of one block with the `tag0` of every tainted `l.fix.word` dropped, or nil when none is.
func xaAirLR1wInsts(insts any, i any, n any, tm any, acc any, chg any) any {
	if (i >= n) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		if alTruthy(xaAirLR1wStripP(ins, tm)) {
			return xaAirLR1wInsts(
				insts,
				alWrap((i + 1)),
				n,
				tm,
				alCons(xaAirMkInst(
					xaAirInstDsts(ins),
					xaAirInstOp(ins),
					xaAirInstArgs(ins),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirLR1wDropTag0(xaAirInstAttrs(ins), nil),
				), acc),
				true,
			)
		} else {
			return xaAirLR1wInsts(insts, alWrap((i + 1)), n, tm, alCons(ins, acc), chg)
		}
	}
}

// Blocks `blocks[b..)` rewritten by xa-air-l-r1w-insts onto `acc`, with `chg` true once any block changed.
func xaAirLR1wBlks(blocks any, b any, nb any, tm any, acc any, chg any) any {
	if (b >= nb) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := xaAirLR1wInsts(insts, 0, alLen(insts), tm, nil, nil)
		return xaAirLR1wBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			tm,
			alCons(func() any {
				if (ni == nil) {
					return blk
				} else {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						ni,
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				}
			}(), acc),
			alOr(chg, func() any { return (!(ni == nil)) }),
		)
	}
}

// Scan `insts[i..n)` for R1W necessity bitmask: bit 1 `l.mul`/`l.mul.ovf` seed, bit 2 `l.fix.word` sink.
// local
func xaAirLR1wNeedInsts(insts any, i int64, n int64, mask int64) int64 {
	if ((i >= n) || (mask == 3)) {
		return mask
	} else {
		ins := alVecRef(insts, i)
		o0 := func() any { if vecp(ins) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
		op := func() any { if stringp(o0) { return o0 }; return alStr(o0) }()
		m1 := func() any {
			if (alEqual(op, "l.mul") || alEqual(op, "l.mul.ovf")) {
				return (mask | 1)
			} else if alEqual(op, "l.fix.word") {
				return (mask | 2)
			} else {
				return mask
			}
		}()
		return xaAirLR1wNeedInsts(insts, alWrap((i + 1)), n, m1)
	}
}

// True when `blocks[b..nb)` contains both an `l.mul`/`l.mul.ovf` taint source and an `l.fix.word` target.
// local
func xaAirLR1wNeedsP(blocks any, b int64, nb int64, mask int64) bool {
	if (mask == 3) {
		return true
	} else if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirLR1wNeedsP(blocks, alWrap((b + 1)), nb, xaAirLR1wNeedInsts(insts, 0, alLen(insts), mask))
	}
}

// GC-root rule R1 legalization of a function's final AIR-L, run by both backends before instruction selection.
// Products whose fixnum proof alien-ir-verify might not see after register allocation (no constant or call-free
// built factor, xa-air-l-r1w-mul-ok-p) taint every `i64` value computed from them up to a proof-restoring mask or
// shift, through block parameters too; each `l.fix.word` of a tainted value loses `tag0`, so the backend masks it.
func xaAirLR1wFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	if ((nb == 0) || (!(alTruthy(xaAirLR1wNeedsP(blocks, 0, nb, 0))))) {
		return fn
	} else {
		var preds0 map[any]any = alPut(map[any]any{}, xaAirBlkName(alVecRef(blocks, 0)), alCons(1, -1)) // !unique
		preds := xaAirLR1wPreds(blocks, 0, nb, preds0)
		tm := xaAirLR1wTaintFix(blocks, nb, fn, preds, map[any]any{})
		nbs := func() any { if (alLen(tm) == 0) { return nil }; return xaAirLR1wBlks(blocks, 0, nb, tm, nil, nil) }()
		if (nbs == nil) {
			return fn
		} else {
			return xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				nbs,
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				xaAirFnAttrs(fn),
			)
		}
	}
}

// Zero-allocation static RO-data `"l_64".."l_127"` lookup via binary dispatch.
// local
func xaAirH2lLNameHi(vid int64) string {
	if (vid < 96) {
		if (vid < 80) {
			if (vid < 72) {
				__xar_case_k := vid
				switch __xar_case_k {
				case 64:
					return "l_64"
				case 65:
					return "l_65"
				case 66:
					return "l_66"
				case 67:
					return "l_67"
				case 68:
					return "l_68"
				case 69:
					return "l_69"
				case 70:
					return "l_70"
				default:
					return "l_71"
				}
			} else {
				__xar_case_k := vid
				switch __xar_case_k {
				case 72:
					return "l_72"
				case 73:
					return "l_73"
				case 74:
					return "l_74"
				case 75:
					return "l_75"
				case 76:
					return "l_76"
				case 77:
					return "l_77"
				case 78:
					return "l_78"
				default:
					return "l_79"
				}
			}
		} else if (vid < 88) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 80:
				return "l_80"
			case 81:
				return "l_81"
			case 82:
				return "l_82"
			case 83:
				return "l_83"
			case 84:
				return "l_84"
			case 85:
				return "l_85"
			case 86:
				return "l_86"
			default:
				return "l_87"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 88:
				return "l_88"
			case 89:
				return "l_89"
			case 90:
				return "l_90"
			case 91:
				return "l_91"
			case 92:
				return "l_92"
			case 93:
				return "l_93"
			case 94:
				return "l_94"
			default:
				return "l_95"
			}
		}
	} else if (vid < 112) {
		if (vid < 104) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 96:
				return "l_96"
			case 97:
				return "l_97"
			case 98:
				return "l_98"
			case 99:
				return "l_99"
			case 100:
				return "l_100"
			case 101:
				return "l_101"
			case 102:
				return "l_102"
			default:
				return "l_103"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 104:
				return "l_104"
			case 105:
				return "l_105"
			case 106:
				return "l_106"
			case 107:
				return "l_107"
			case 108:
				return "l_108"
			case 109:
				return "l_109"
			case 110:
				return "l_110"
			default:
				return "l_111"
			}
		}
	} else if (vid < 120) {
		__xar_case_k := vid
		switch __xar_case_k {
		case 112:
			return "l_112"
		case 113:
			return "l_113"
		case 114:
			return "l_114"
		case 115:
			return "l_115"
		case 116:
			return "l_116"
		case 117:
			return "l_117"
		case 118:
			return "l_118"
		default:
			return "l_119"
		}
	} else {
		__xar_case_k := vid
		switch __xar_case_k {
		case 120:
			return "l_120"
		case 121:
			return "l_121"
		case 122:
			return "l_122"
		case 123:
			return "l_123"
		case 124:
			return "l_124"
		case 125:
			return "l_125"
		case 126:
			return "l_126"
		default:
			return "l_127"
		}
	}
}

// Zero-allocation static RO-data `"l_0".."l_127"` lookup via binary dispatch, else `cat` + `number-to-string`.
// local
func xaAirH2lLName(vid int64) string {
	if ((vid < 0) || (vid >= 128)) {
		return alCat("l_", alStr(vid))
	} else if (vid >= 64) {
		return xaAirH2lLNameHi(vid)
	} else if (vid < 32) {
		if (vid < 16) {
			if (vid < 8) {
				__xar_case_k := vid
				switch __xar_case_k {
				case 0:
					return "l_0"
				case 1:
					return "l_1"
				case 2:
					return "l_2"
				case 3:
					return "l_3"
				case 4:
					return "l_4"
				case 5:
					return "l_5"
				case 6:
					return "l_6"
				default:
					return "l_7"
				}
			} else {
				__xar_case_k := vid
				switch __xar_case_k {
				case 8:
					return "l_8"
				case 9:
					return "l_9"
				case 10:
					return "l_10"
				case 11:
					return "l_11"
				case 12:
					return "l_12"
				case 13:
					return "l_13"
				case 14:
					return "l_14"
				default:
					return "l_15"
				}
			}
		} else if (vid < 24) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 16:
				return "l_16"
			case 17:
				return "l_17"
			case 18:
				return "l_18"
			case 19:
				return "l_19"
			case 20:
				return "l_20"
			case 21:
				return "l_21"
			case 22:
				return "l_22"
			default:
				return "l_23"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 24:
				return "l_24"
			case 25:
				return "l_25"
			case 26:
				return "l_26"
			case 27:
				return "l_27"
			case 28:
				return "l_28"
			case 29:
				return "l_29"
			case 30:
				return "l_30"
			default:
				return "l_31"
			}
		}
	} else if (vid < 48) {
		if (vid < 40) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 32:
				return "l_32"
			case 33:
				return "l_33"
			case 34:
				return "l_34"
			case 35:
				return "l_35"
			case 36:
				return "l_36"
			case 37:
				return "l_37"
			case 38:
				return "l_38"
			default:
				return "l_39"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 40:
				return "l_40"
			case 41:
				return "l_41"
			case 42:
				return "l_42"
			case 43:
				return "l_43"
			case 44:
				return "l_44"
			case 45:
				return "l_45"
			case 46:
				return "l_46"
			default:
				return "l_47"
			}
		}
	} else if (vid < 56) {
		__xar_case_k := vid
		switch __xar_case_k {
		case 48:
			return "l_48"
		case 49:
			return "l_49"
		case 50:
			return "l_50"
		case 51:
			return "l_51"
		case 52:
			return "l_52"
		case 53:
			return "l_53"
		case 54:
			return "l_54"
		default:
			return "l_55"
		}
	} else {
		__xar_case_k := vid
		switch __xar_case_k {
		case 56:
			return "l_56"
		case 57:
			return "l_57"
		case 58:
			return "l_58"
		case 59:
			return "l_59"
		case 60:
			return "l_60"
		case 61:
			return "l_61"
		case 62:
			return "l_62"
		default:
			return "l_63"
		}
	}
}

// Scan forward from `vid` until `"l_<vid>"` is absent from `used`, returning `(name . next-vid)`.
// local
func xaAirH2lFreshLLoop(vid int64, used any) any {
	cand := xaAirH2lLName(vid)
	if (alHas(used, cand) == nil) {
		return alCons(cand, alWrap((vid + 1)))
	} else {
		return xaAirH2lFreshLLoop(alWrap((vid + 1)), used)
	}
}

// Allocate a fresh `l_*` SSA variable name avoiding all pre-existing value names in the function.
func xaAirH2lFreshVal(st any) any {
	vid := xaAirH2lStVid(st)
	uv := xaAirH2lStUvals(st)
	if (uv == nil) {
		return alCons(xaAirH2lLName(vid), xaAirH2lStSetVid(st, alWrap((vid + 1))))
	} else {
		r := xaAirH2lFreshLLoop(vid, uv)
		return alCons(alHead(r), xaAirH2lStSetVid(st, alTail(r)))
	}
}

// Allocate a fresh `lb_*` basic-block label avoiding all pre-existing block labels in the function.
func xaAirH2lFreshBlk(st any) any {
	r := xaAirLFreshValLoop("lb_", xaAirH2lStBid(st), xaAirH2lStUblks(st))
	return alCons(alHead(r), xaAirH2lStSetBid(st, alTail(r)))
}

// Look up an existing shared trap block entry by trap kind in the function's trap alist.
func xaAirH2lTrapFind(kind any, lst any) any {
	if (lst == nil) {
		return nil
	} else if alEqual(alHead(alHead(lst)), kind) {
		return alHead(lst)
	} else {
		return xaAirH2lTrapFind(kind, alTail(lst))
	}
}

// Shared per-function trap blocks, one per trap kind (an alist of (kind bid . src)); 'no-share inside regions.
func xaAirH2lEnsureTypeTrapBlk(kind any, src any, st any) any {
	cur := xaAirH2lStTraptype(st)
	ent := func() any { if pairp(cur) { return xaAirH2lTrapFind(kind, cur) }; return nil }()
	if pairp(ent) {
		return alCons(alHead(alTail(ent)), st)
	} else if alEq(cur, alSym("no-share")) {
		return xaAirH2lFreshBlk(st)
	} else {
		brt := xaAirH2lFreshBlk(st)
		tblk := alHead(brt)
		return alCons(tblk, xaAirH2lStSetTraptype(alTail(brt), alCons(alCons(kind, alCons(tblk, src)), cur)))
	}
}

// Emit a local cold trap block immediately when trap-block sharing is disabled (`'no-share`); no-op when shared.
func xaAirH2lFinishLocalTrapBlk(kind any, tblk any, src any, st any) any {
	if alEq(xaAirH2lStTraptype(st), alSym("no-share")) {
		return xaAirH2lEmitTrapBlk(tblk, kind, src, st)
	} else {
		return st
	}
}

// Trap block carrying the offending value (kind "i64": typed-i64 guard failure needs the value's type for the message).
// Always emitted locally (the value is only in scope here), right after the branch that targets it.
func xaAirH2lEmitTrapBlkVal(bname any, trapKind any, vop any, src any, st any) any {
	__th_1 := st
	__th_2 := xaAirH2lOpenBlk(bname, nil, []any{"cold"}, __th_1)
	return xaAirH2lCloseBlk(
		xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), trapKind}, vop}, src, nil),
		__th_2,
	)
}

// Open an AIR-L basic block with empty instructions, explicit parameters, and attributes.
func xaAirH2lOpenBlk(bname any, bparams any, battrs any, st any) any {
	return xaAirH2lStSetBlk(st, bname, bparams, nil, battrs)
}

// Append a pre-constructed AIR-L instruction to the currently open block.
func xaAirH2lEmitInst(ins any, st any) any {
	return xaAirH2lStPushInst(st, ins)
}

// Specialize 1-arg `tailcall.rt rt_b_print` / `rt_b_print_err` on a proven `"string"` argument to `rt_b_print*_str`.
// local
func xaAirH2lSpecPrintTerm(term any, kmap any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "tailcall.rt")) {
		args := xaAirTermArgs(term)
		if (pairp(args) &&
			(xaListLen(args) == 2) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym")) &&
			alTruthy(func() any {
				cn := alStr(xaAirVOpArg1(nth(0, args)))
				return (alEqual(cn, "rt_b_print") || alEqual(cn, "rt_b_print_err"))
			}()) &&
			alTruthy(xaAirH2lOpIsKindP(nth(1, args), kmap, "string"))) {
			cn := func() any { if alEqual(alStr(xaAirVOpArg1(nth(0, args))), "rt_b_print") { return "rt_b_print_str" }; return "rt_b_print_err_str" }()
			return xaAirMkTerm(
				"tailcall.rt",
				[]any{[]any{alSym("imm-sym"), cn}, nth(1, args)},
				xaAirTermSrc(term),
				xaAirTermAttrs(term),
			)
		} else {
			return term
		}
	} else {
		return term
	}
}

// Record a raw block in lowering order, unpacking the shared header only once; for cold B3 error-sink blocks
// carrying unboxed `f64` values in `f64map`, materializes `rt_f64_box` immediately before each audited sink use.
func xaAirH2lCloseBlk(term any, st any) any {
	term_2 := xaAirH2lSpecPrintTerm(term, xaAirH2lStKmap(st))
	hdr := alVecRef(st, 4)
	insts0 := reverse(xaAirH2lStInsts(st))
	battrs := func() any { if (hdr == nil) { return nil }; return alVecRef(hdr, 2) }()
	f64m := xaAirH2lStF64map(st)
	b3P := alAnd(
		(!(f64m == nil)),
		func() any {
			return alAnd(
				(alLen(f64m) > 0),
				func() any {
					return alAnd(xaAirVHasAttrP(battrs, "cold"), func() any { return xaAirH2lB3SinkTermP(term_2) })
				},
			)
		},
	)
	rw := func() any { if alTruthy(b3P) { return xaAirH2lB3BoxAtSinkL(insts0, term_2, f64m, st) }; return []any{insts0, term_2, st} }()
	fblk := func() any { if (hdr == nil) { return []any{nil, nil, nth(0, rw), nth(1, rw), nil} }; return []any{alVecRef(hdr, 0), alVecRef(hdr, 1), nth(0, rw), nth(1, rw), battrs} }()
	return xaAirH2lStAddFblk(nth(2, rw), fblk)
}

// Emit an AIR-L instruction carrying the current source location and empty fact list.
func xaAirH2lEmit(dsts any, op any, args any, attrs any, st any) any {
	return xaAirH2lEmitInst(xaAirMkInst(dsts, op, args, nil, xaAirH2lStSrc(st), attrs), st)
}

// Emit an AIR-L instruction preserving explicit type/aliasing facts and attributes.
func xaAirH2lEmitFacts(dsts any, op any, args any, facts any, attrs any, st any) any {
	return xaAirH2lEmitInst(xaAirMkInst(dsts, op, args, facts, xaAirH2lStSrc(st), attrs), st)
}

// Emit a single-destination AIR-L instruction writing into an already-named SSA variable (noting a fixnum built by
// construction, xa-air-h2l-note-fxw).
func xaAirH2lEmitDst(dname any, ty any, op any, args any, attrs any, st any) any {
	return xaAirH2lEmit([]any{[]any{dname, ty}}, op, args, attrs, xaAirH2lNoteFxw(dname, op, args, st))
}

// Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with no attributes.
func xaAirH2lEmitFresh(ty any, op any, args any, st any) any {
	vid := xaAirH2lStVid(st)
	uv := xaAirH2lStUvals(st)
	if (uv == nil) {
		vn := xaAirH2lLName(vid)
		ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, nil, xaAirH2lStSrc(st), nil)
		return alCons(vn, xaAirH2lStSetVidInst(st, alWrap((vid + 1)), ins))
	} else {
		vr := xaAirH2lFreshLLoop(vid, uv)
		vn := alHead(vr)
		ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, nil, xaAirH2lStSrc(st), nil)
		return alCons(vn, xaAirH2lStSetVidInst(st, alTail(vr), ins))
	}
}

// Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with explicit attributes.
func xaAirH2lEmitFreshAttrs(ty any, op any, args any, attrs any, st any) any {
	vid := xaAirH2lStVid(st)
	uv := xaAirH2lStUvals(st)
	if (uv == nil) {
		vn := xaAirH2lLName(vid)
		ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, nil, xaAirH2lStSrc(st), attrs)
		return alCons(vn, xaAirH2lStSetVidInst(st, alWrap((vid + 1)), ins))
	} else {
		vr := xaAirH2lFreshLLoop(vid, uv)
		vn := alHead(vr)
		ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, nil, xaAirH2lStSrc(st), attrs)
		return alCons(vn, xaAirH2lStSetVidInst(st, alTail(vr), ins))
	}
}

// Construct an unconditional AIR-L `jump` terminator forwarding SSA variable arguments.
func xaAirH2lJumpTerm(target any, argVars any, src any) any {
	return xaAirMkTerm(
		"jump",
		[]any{[]any{alSym("blk-ref"), target, xaAirLMapVars(argVars, nil)}},
		src,
		nil,
	)
}

// Construct a conditional AIR-L `br` terminator forwarding branch arguments to both target blocks.
func xaAirH2lBrTerm(condV any, tBlk any, tArgs any, fBlk any, fArgs any, src any) any {
	return xaAirMkTerm(
		"br",
		[]any{
			[]any{alSym("var"), condV},
			[]any{alSym("blk-ref"), tBlk, xaAirLMapVars(tArgs, nil)},
			[]any{alSym("blk-ref"), fBlk, xaAirLMapVars(fArgs, nil)},
		},
		src,
		nil,
	)
}

// Emit a standalone cold basic block terminating immediately with `(trap <kind>)`.
func xaAirH2lEmitTrapBlk(bname any, trapKind any, src any, st any) any {
	__th_1 := st
	__th_2 := xaAirH2lOpenBlk(bname, nil, []any{"cold"}, __th_1)
	return xaAirH2lCloseBlk(
		xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), trapKind}}, src, nil),
		__th_2,
	)
}

// True when every element in `[i, n)` of static vector datum `v` is an inline 61-bit fixnum (never BigInt/f64/heap).
func xaAirH2lAllFixVecP(v any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		e := alVecRef(v, i)
		if (numberp(e) && (f64p(e) == nil) && (e >= -1152921504606846976) && (e <= 1152921504606846975)) {
			return xaAirH2lAllFixVecP(v, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Fact / kind helpers for H->L
// Map each module data label to its runtime kind string (`string`, `f64`, `vec`, `pair`, `bigint`); a string
// payload of at most 32 bytes is also kept under "$s:<label>" for `xa-air-h2l-short-str-const`, an `f64`
// payload under "$f:<label>" for `xa-air-h2l-f64-const-raw`, and a plain subtag-104 `vec` literal's exact
// length under "$vl:<label>" (plus "$vf:<label>" = t when every element is a fixnum).
func xaAirH2lBuildDataKinds(data any, acc any) any {
	if (data == nil) {
		return acc
	} else {
		d := alHead(data)
		return xaAirH2lBuildDataKinds(
			alTail(data),
			func() any {
				if (pairp(d) && pairp(alTail(d)) && stringp(nth(0, d))) {
					k := alStr(nth(1, d))
					plP := pairp(alTail(alTail(d)))
					acc1 := xaSbPut(nth(0, d), k, acc)
					if (alEqual(k, "string") && alTruthy(plP) && stringp(nth(2, d)) && (alLen(nth(2, d)) <= 32)) {
						return xaSbPut(alCat("$s:", nth(0, d)), nth(2, d), acc1)
					} else if (alEqual(k, "f64") && alTruthy(plP) && f64p(nth(2, d))) {
						return xaSbPut(alCat("$f:", nth(0, d)), nth(2, d), acc1)
					} else if (alEqual(k, "vec") && alTruthy(plP) && vecp(nth(2, d))) {
						v := nth(2, d)
						vn := alLen(v)
						acc2 := xaSbPut(alCat("$vl:", nth(0, d)), vn, acc1)
						if alTruthy(xaAirH2lAllFixVecP(v, 0, vn)) {
							return xaSbPut(alCat("$vf:", nth(0, d)), true, acc2)
						} else {
							return acc2
						}
					} else if (alEqual(k, "bigint") && alTruthy(plP) && numberp(nth(2, d)) && (f64p(nth(2, d)) == nil)) {
						nv := nth(2, d)
						u64 := alMod(nv, alBigInt("18446744073709551616"))
						i64v := func() any { if (u64 >= alBigInt("9223372036854775808")) { return (u64 - alBigInt("18446744073709551616")) }; return u64 }()
						acc2 := xaSbPut(alCat("$i:", nth(0, d)), i64v, acc1)
						if ((nv >= 0) && (nv < alBigInt("18446744073709551616"))) {
							return xaSbPut(alCat("$u:", nth(0, d)), true, acc2)
						} else {
							return acc2
						}
					} else {
						return acc1
					}
				} else {
					return acc
				}
			}(),
		)
	}
}

// Extract the first recognized runtime kind name from an AIR fact list (`"pair"`, `("kind" "pair")`, or the
// fixnum fact `"fix"`, which maps to kind "fix").
func xaAirH2lExtractFactKind(facts any) any {
	if (facts == nil) {
		return nil
	} else {
		f := alHead(facts)
		if stringp(f) {
			if (alEqual(f, "fix") || (!(xaAirKindInfo(f) == nil))) {
				return f
			} else {
				return xaAirH2lExtractFactKind(alTail(facts))
			}
		} else if (pairp(f) && alEqual(alStr(alHead(f)), "kind") && pairp(alTail(f))) {
			return alStr(nth(1, f))
		} else {
			return xaAirH2lExtractFactKind(alTail(facts))
		}
	}
}

// Check whether a variable operand is recorded as having `target-kind` in the function's kind map.
func xaAirH2lOpIsKindP(origOp any, kindMap any, targetKind any) any {
	return (alEq(xaAirVOpTag(origOp), alSym("var")) &&
		alEqual(xaSbGetVal(xaAirVOpArg1(origOp), kindMap), targetKind))
}

// Normalize short kind aliases (`str`/`sym`/`clo`/`struct`) before kind-disjointness checks.
func xaAirH2lNormKind(k any) any {
	if alEqual(k, "str") {
		return "string"
	} else if alEqual(k, "sym") {
		return "symbol"
	} else if alEqual(k, "clo") {
		return "closure"
	} else if alEqual(k, "struct") {
		return "vec"
	} else {
		return k
	}
}

// Return the known static kind string of a variable operand from `kind-map` or the verifier fact chain, else nil.
func xaAirH2lOpKnownKind(op any, kindMap any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(op)
		km := xaSbGetVal(vn, kindMap)
		if stringp(km) {
			return km
		} else if ((valtbl == nil) || (blocks == nil)) {
			return nil
		} else {
			kf := xaAirVChainGetFactLoop(vn, "kind", valtbl, blocks, map[any]any{}, 0)
			if (kf == nil) {
				return nil
			} else {
				return alStr(alTail(kf))
			}
		}
	}
}

// Test whether a value statically known to have kind `known` (or nil if unknown) can possibly match `target`.
func xaAirH2lKindMayBeP(known any, target any) any {
	if (known == nil) {
		return true
	} else {
		kk := xaAirH2lNormKind(known)
		tk := xaAirH2lNormKind(target)
		if alEqual(kk, tk) {
			return true
		} else if alEqual(tk, "vec") {
			return (alEqual(kk, "raw-f64-struct") || alEqual(kk, "raw-i64-struct"))
		} else if (alEqual(tk, "raw-f64-struct") || alEqual(tk, "raw-i64-struct")) {
			return alEqual(kk, "vec")
		} else if alEqual(tk, "pair") {
			return alEqual(kk, "list")
		} else if alEqual(tk, "nil") {
			return alEqual(kk, "list")
		} else if alEqual(tk, "list") {
			return (alEqual(kk, "pair") || alEqual(kk, "nil"))
		} else if alEqual(tk, "number") {
			return (alEqual(kk, "fix") || alEqual(kk, "bigint") || alEqual(kk, "int") || alEqual(kk, "f64"))
		} else if (alEqual(tk, "fix") || alEqual(tk, "bigint")) {
			return (alEqual(kk, "number") || alEqual(kk, "int"))
		} else if alEqual(tk, "f64") {
			return alEqual(kk, "number")
		} else if alEqual(tk, "int") {
			return (alEqual(kk, "fix") || alEqual(kk, "bigint") || alEqual(kk, "number"))
		} else {
			return nil
		}
	}
}

// Test whether `op` can possibly have runtime kind `target`, avoiding dead tagged loads on conflicting `(kind ...)` facts.
func xaAirH2lOpMayBeKindP(op any, kindMap any, valtbl any, blocks any, target any) any {
	return xaAirH2lKindMayBeP(xaAirH2lOpKnownKind(op, kindMap, valtbl, blocks), target)
}

// True for `at` on a receiver proven to be an i32/u8 vector or a string: every element or byte code it returns is a
// fixnum (any other outcome traps), so arithmetic and index uses of the result need no tag test.
func xaAirH2lAtFixP(rtn any, args any, kindMap any) any {
	return alAnd(
		alEqual(rtn, "rt_b_at"),
		func() any {
			return alAnd(
				(xaListLen(args) == 3),
				func() any {
					return alAnd(
						alEq(xaAirVOpTag(nth(1, args)), alSym("var")),
						func() any {
							return func() any {
								k := xaSbGetVal(xaAirVOpArg1(nth(1, args)), kindMap)
								return (alEqual(k, "i32-vec") || alEqual(k, "u8-vec") || alEqual(k, "string") || alEqual(k, "str"))
							}()
						},
					)
				},
			)
		},
	)
}

// Infer the static runtime kind produced by an AIR-H instruction from its facts, opcode, constant
// payload, or runtime callee.
func xaAirH2lInstKind(op any, args any, facts any, kindMap any, dataMap any) any {
	fk := xaAirH2lExtractFactKind(facts)
	if (!(fk == nil)) {
		return fk
	} else if alEqual(op, "h.const") {
		if (args == nil) {
			return nil
		} else {
			tg := xaAirVOpTag(alHead(args))
			if alEq(tg, alSym("imm-i")) {
				return "fix"
			} else if alEq(tg, alSym("imm-nil")) {
				return "nil"
			} else if alEq(tg, alSym("imm-sym")) {
				return "symbol"
			} else if alEq(tg, alSym("imm-str")) {
				return "string"
			} else if alEq(tg, alSym("imm-data")) {
				return xaSbGetVal(alStr(xaAirVOpArg1(alHead(args))), dataMap)
			} else {
				return nil
			}
		}
	} else if alEqual(op, "l.fix.word") {
		return "fix"
	} else if alTruthy(stringEqAt(op, 0, "l.")) {
		return nil
	} else if alEqual(op, "h.refine") {
		f1 := func() any { if pairp(alTail(args)) { return xaAirVOpArg1(nth(1, args)) }; return nil }()
		rk := func() any { if (f1 == nil) { return nil }; return xaAirH2lExtractFactKind([]any{f1}) }()
		if (!(rk == nil)) {
			return rk
		} else if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
			return xaSbGetVal(xaAirVOpArg1(alHead(args)), kindMap)
		} else {
			return nil
		}
	} else if alEqual(op, "h.check") {
		if pairp(args) {
			return alStr(xaAirVOpArg1(alHead(args)))
		} else {
			return nil
		}
	} else if alEqual(op, "h.cons") {
		return "pair"
	} else if alEqual(op, "h.vec.new") {
		return "vec"
	} else if alEqual(op, "h.f64.box") {
		return "f64"
	} else if (alEqual(op, "h.map.put") || alEqual(op, "h.map.put.reuse")) {
		return "map"
	} else if ((alTruthy(stringEqAt(op, 0, "h.fx.")) &&
			((!(xaAirH2lFxBinLOp(op) == nil)) ||
				alEqual(op, "h.fx.mul") ||
				alEqual(op, "h.fx.shl") ||
				alEqual(op, "h.fx.shr") ||
				alEqual(op, "h.fx.div") ||
				alEqual(op, "h.fx.mod"))) ||
		alEqual(op, "h.vec.len") ||
		alEqual(op, "h.str.len") ||
		alEqual(op, "h.str.byte")) {
		return "fix"
	} else if alEqual(op, "call.rt") {
		rtn := func() any { if (pairp(args) && alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(nth(0, args))) }; return nil }()
		if (alEqual(rtn, "rt_b_f64_add") ||
			alEqual(rtn, "rt_b_f64_sub") ||
			alEqual(rtn, "rt_b_f64_mul") ||
			alEqual(rtn, "rt_b_f64_div") ||
			alEqual(rtn, "rt_b_f64_fma") ||
			alEqual(rtn, "rt_b_f32_fma") ||
			alEqual(rtn, "rt_b_f64_sqrt") ||
			alEqual(rtn, "rt_b_f64_floor") ||
			alEqual(rtn, "rt_b_f64_ceil") ||
			alEqual(rtn, "rt_b_f64_trunc") ||
			alEqual(rtn, "rt_b_f64") ||
			alEqual(rtn, "rt_b_f64_i64")) {
			return "f64"
		} else if (alEqual(rtn, "rt_b_make_map") ||
			alEqual(rtn, "rt_b_map_put") ||
			alEqual(rtn, "rt_fbip_map_put") ||
			alEqual(rtn, "rt_b_map_from_pairs") ||
			alEqual(rtn, "rt_b_map_merge") ||
			alEqual(rtn, "rt_b_map_del")) {
			return "map"
		} else if (alEqual(rtn, "rt_b_sym") ||
			alEqual(rtn, "rt_b_string_to_symbol") ||
			alEqual(rtn, "rt_str_range_to_sym")) {
			return "symbol"
		} else if (alEqual(rtn, "rt_b_f64_to_str") ||
			alEqual(rtn, "rt_b_str") ||
			alEqual(rtn, "rt_str_append2") ||
			alEqual(rtn, "rt_b_string_append") ||
			alEqual(rtn, "rt_b_number_to_string") ||
			alEqual(rtn, "rt_b_symbol_to_string") ||
			alEqual(rtn, "rt_b_mmap_file") ||
			alEqual(rtn, "rt_b_read_file") ||
			alEqual(rtn, "rt_b_bytes_concat") ||
			alEqual(rtn, "rt_b_strbuf_to_str") ||
			alEqual(rtn, "rt_b_print_str") ||
			alEqual(rtn, "rt_b_print_err_str")) {
			return "string"
		} else if (alEqual(rtn, "rt_b_vec") || alEqual(rtn, "rt_b_vec_set") || alEqual(rtn, "rt_fbip_vec_set")) {
			return "vec"
		} else if (alEqual(rtn, "rt_b_f64_vec_ref") ||
			alEqual(rtn, "rt_b_f32_vec_ref") ||
			alEqual(rtn, "rt_ext_bytes_f32_dot_at") ||
			alEqual(rtn, "rt_ext_bytes_f32_l2_at") ||
			alEqual(rtn, "rt_ffi_read_f64") ||
			alEqual(rtn, "rt_ffi_read_f32") ||
			alEqual(rtn, "rt_ffi_f64_dot_ptr") ||
			(alEqual(rtn, "rt_b_at") &&
				(xaListLen(args) == 3) &&
				(alTruthy(xaAirH2lOpIsKindP(nth(1, args), kindMap, "f64-vec")) ||
					alTruthy(xaAirH2lOpIsKindP(nth(1, args), kindMap, "f32-vec"))))) {
			return "f64"
		} else if (alEqual(rtn, "rt_b_i64_vec_make") ||
			alEqual(rtn, "rt_b_i64_vec_from_list") ||
			alEqual(rtn, "rt_b_i64_vec_set") ||
			alEqual(rtn, "rt_fbip_i64_vec_set") ||
			alTruthy(xaWordNttRtP(rtn)) ||
			alEqual(rtn, "rt_b_fd_mmap_read_i64_vec") ||
			alEqual(rtn, "rt_b_bytes_to_i64_vec") ||
			alEqual(rtn, "rt_b_i32_vec_hist")) {
			return "i64-vec"
		} else if (alEqual(rtn, "rt_b_f64_vec_from_list") ||
			alEqual(rtn, "rt_b_f64_vec_set") ||
			alEqual(rtn, "rt_fbip_f64_vec_set") ||
			alEqual(rtn, "rt_b_fd_mmap_read_f64_vec") ||
			alEqual(rtn, "rt_b_bytes_to_f64_vec") ||
			alEqual(rtn, "rt_b_f64_vec_scatter_add") ||
			alEqual(rtn, "rt_b_f64_vec_mul_add1")) {
			return "f64-vec"
		} else if (alEqual(rtn, "rt_b_i32_vec_make") ||
			alEqual(rtn, "rt_b_i32_vec_from_list") ||
			alEqual(rtn, "rt_b_i32_vec_set") ||
			alEqual(rtn, "rt_fbip_i32_vec_set") ||
			alEqual(rtn, "rt_b_fd_mmap_read_i32_vec") ||
			alEqual(rtn, "rt_b_bytes_to_i32_vec") ||
			alEqual(rtn, "rt_b_i32_vec_filter_range") ||
			alEqual(rtn, "rt_b_f64_vec_filter_sel") ||
			alEqual(rtn, "rt_b_i32_vec_pack_cond") ||
			alEqual(rtn, "rt_b_i32_vec_filter_sel")) {
			return "i32-vec"
		} else if (alEqual(rtn, "rt_b_f32_vec_make") ||
			alEqual(rtn, "rt_b_f32_vec_from_list") ||
			alEqual(rtn, "rt_b_f32_vec_set") ||
			alEqual(rtn, "rt_fbip_f32_vec_set") ||
			alEqual(rtn, "rt_b_fd_mmap_read_f32_vec") ||
			alEqual(rtn, "rt_b_bytes_to_f32_vec")) {
			return "f32-vec"
		} else if (alEqual(rtn, "rt_b_u8_vec_make") ||
			alEqual(rtn, "rt_b_u8_vec_from_list") ||
			alEqual(rtn, "rt_b_u8_vec_set") ||
			alEqual(rtn, "rt_fbip_u8_vec_set") ||
			alEqual(rtn, "rt_b_fd_mmap_read_u8") ||
			alEqual(rtn, "rt_b_i32_vec_mask_range") ||
			alEqual(rtn, "rt_b_f64_vec_mask_filter")) {
			return "u8-vec"
		} else if (alEqual(rtn, "rt_ext_bytes_from_str") ||
			alEqual(rtn, "rt_ext_bytes_slice") ||
			alEqual(rtn, "rt_ffi_ext_bytes_wrap")) {
			return "ext-bytes"
		} else if (alEqual(rtn, "rt_mut_bytes_set_u8") ||
			alEqual(rtn, "rt_mut_bytes_set_u16") ||
			alEqual(rtn, "rt_mut_bytes_set_u32") ||
			alEqual(rtn, "rt_mut_bytes_set_i64") ||
			alEqual(rtn, "rt_mut_bytes_fill") ||
			alEqual(rtn, "rt_mut_bytes_copy_from") ||
			alEqual(rtn, "rt_mut_bytes_swizzle4") ||
			alEqual(rtn, "rt_mut_bytes_color_conv") ||
			alEqual(rtn, "rt_mut_bytes_png_unfilter") ||
			alEqual(rtn, "rt_mut_bytes_yuv420_to_rgba")) {
			return "mut-bytes"
		} else if alEqual(rtn, "rt_ext_bytes_to_str") {
			return "string"
		} else if (alEqual(rtn, "rt_ext_bytes_len") ||
			alEqual(rtn, "rt_ext_bytes_u8_at") ||
			alEqual(rtn, "rt_ext_bytes_u16_at") ||
			alEqual(rtn, "rt_ext_bytes_u32_at") ||
			alEqual(rtn, "rt_ext_bytes_crc32c") ||
			alEqual(rtn, "rt_ext_bytes_cmp_str_range") ||
			alEqual(rtn, "rt_mut_bytes_len") ||
			alEqual(rtn, "rt_mut_bytes_u8_at") ||
			alEqual(rtn, "rt_mut_bytes_u16_at") ||
			alEqual(rtn, "rt_mut_bytes_u32_at")) {
			return "fix"
		} else if (alEqual(rtn, "rt_b_i64_vec_ref") ||
			alEqual(rtn, "rt_i64_to_val") ||
			alEqual(rtn, "rt_u64_to_val") ||
			alEqual(rtn, "rt_b_f64_to_int") ||
			alEqual(rtn, "rt_b_int") ||
			alEqual(rtn, "rt_ffi_i64_to_val") ||
			alEqual(rtn, "rt_ffi_u64_to_val") ||
			alEqual(rtn, "rt_ffi_read_i64") ||
			alEqual(rtn, "rt_ffi_read_i32") ||
			alEqual(rtn, "rt_ffi_read_u32") ||
			alEqual(rtn, "rt_ffi_read_u8") ||
			alEqual(rtn, "rt_ffi_read_u32_be") ||
			alEqual(rtn, "rt_ffi_read_u64_be")) {
			return "int"
		} else if (alEqual(rtn, "rt_add2") ||
			alEqual(rtn, "rt_sub2") ||
			alEqual(rtn, "rt_mul2") ||
			alEqual(rtn, "rt_div2") ||
			alEqual(rtn, "rt_mod2") ||
			alEqual(rtn, "rt_neg")) {
			return "number"
		} else if alEqual(rtn, "rt_b_future") {
			return "future"
		} else if (alEqual(rtn, "rt_b_len") ||
			alEqual(rtn, "rt_b_length") ||
			alEqual(rtn, "rt_b_i64_vec_len") ||
			alEqual(rtn, "rt_b_f64_vec_len") ||
			alEqual(rtn, "rt_b_i32_vec_len") ||
			alEqual(rtn, "rt_b_f32_vec_len") ||
			alEqual(rtn, "rt_b_u8_vec_len") ||
			alEqual(rtn, "rt_b_i32_vec_ref") ||
			alEqual(rtn, "rt_b_u8_vec_ref") ||
			alEqual(rtn, "rt_b_vec_len") ||
			alEqual(rtn, "rt_b_string_length") ||
			alEqual(rtn, "rt_b_bytes_skip_ws") ||
			alEqual(rtn, "rt_b_bytes_scan_atom") ||
			alEqual(rtn, "rt_b_bytes_find_byte") ||
			alTruthy(xaWordRtFixP(rtn)) ||
			alEqual(rtn, "rt_b_bytes_crc32c") ||
			alEqual(rtn, "rt_b_i64_vec_count_distinct_sel") ||
			alEqual(rtn, "rt_b_bytes_find_byte_in") ||
			alEqual(rtn, "rt_b_bytes_find_json_special") ||
			alEqual(rtn, "rt_b_bytes_find_html_special") ||
			alEqual(rtn, "rt_b_bytes_skip_json_ws") ||
			alEqual(rtn, "rt_b_strbuf_len") ||
			alTruthy(xaAirH2lAtFixP(rtn, args, kindMap))) {
			return "fix"
		} else {
			return xaWordRtKind(rtn)
		}
	} else {
		return nil
	}
}

// True when an `h.refine` re-proves a heap kind contradicting the static kind its input already carries, so
// collapsing the refinement into that input would strip the justification a guarded header or field read at a
// negative offset needs to pass `xa-air-verify-mod` on the AIR-L module. Such a refinement is lowered as a
// real AIR-L instruction (both backend kits emit it as a move) instead of being substituted away.
func xaAirH2lRefineNarrowsP(args any, kindMap any) any {
	if ((!pairp(args)) || (!pairp(alTail(args))) || (!(alEq(xaAirVOpTag(alHead(args)), alSym("var"))))) {
		return nil
	} else {
		f1 := xaAirVOpArg1(nth(1, args))
		rk := func() any { if (f1 == nil) { return nil }; return xaAirH2lExtractFactKind([]any{f1}) }()
		pk := xaSbGetVal(xaAirVOpArg1(alHead(args)), kindMap)
		return ((!(rk == nil)) && (!(pk == nil)) && (!(alEqual(rk, pk))))
	}
}

// Kind classification for h.is / h.check
// Classify an AIR kind name into its low-level representation test: exact word (`nil`), 3-bit low tag,
// heap header subtag list, `list`, or `number`.
func xaAirH2lKindSpec(k any) any {
	if alEqual(k, "nil") {
		return alCons(alSym("word"), 7)
	} else if alEqual(k, "fix") {
		return alCons(alSym("tag"), 0)
	} else if alEqual(k, "pair") {
		return alCons(alSym("tag"), 1)
	} else if (alEqual(k, "string") || alEqual(k, "str")) {
		return alCons(alSym("tag"), 2)
	} else if (alEqual(k, "symbol") || alEqual(k, "sym")) {
		return alCons(alSym("tag"), 3)
	} else if (alEqual(k, "closure") || alEqual(k, "clo")) {
		return alCons(alSym("tag"), 4)
	} else if alEqual(k, "bigint") {
		return alCons(alSym("tag"), 6)
	} else if alEqual(k, "number") {
		return alCons(alSym("number"), nil)
	} else if alEqual(k, "list") {
		return alCons(alSym("list"), nil)
	} else if alEqual(k, "cell") {
		return alCons(alSym("subtags"), []any{40})
	} else if alEqual(k, "f64-vec") {
		return alCons(alSym("subtags"), []any{56})
	} else if alEqual(k, "ext-bytes") {
		return alCons(alSym("subtags"), []any{64})
	} else if alEqual(k, "mut-bytes") {
		return alCons(alSym("subtags"), []any{96})
	} else if alEqual(k, "pid") {
		return alCons(alSym("subtags"), []any{72})
	} else if alEqual(k, "f32-vec") {
		return alCons(alSym("subtags"), []any{88})
	} else if (alEqual(k, "vec") || alEqual(k, "struct")) {
		return alCons(alSym("subtags"), []any{104, 120, 152})
	} else if alEqual(k, "raw-f64-struct") {
		return alCons(alSym("subtags"), []any{120})
	} else if alEqual(k, "i64-vec") {
		return alCons(alSym("subtags"), []any{136})
	} else if alEqual(k, "raw-i64-struct") {
		return alCons(alSym("subtags"), []any{152})
	} else if alEqual(k, "map") {
		return alCons(alSym("subtags"), []any{168})
	} else if alEqual(k, "future") {
		return alCons(alSym("subtags"), []any{176})
	} else if alEqual(k, "i32-vec") {
		return alCons(alSym("subtags"), []any{184})
	} else if alEqual(k, "slice") {
		return alCons(alSym("subtags"), []any{200})
	} else if alEqual(k, "strbuf") {
		return alCons(alSym("subtags"), []any{208})
	} else if alEqual(k, "f64") {
		return alCons(alSym("subtags"), []any{216})
	} else if alEqual(k, "hnode") {
		return alCons(alSym("subtags"), []any{232})
	} else if alEqual(k, "u8-vec") {
		return alCons(alSym("subtags"), []any{248})
	} else {
		return nil
	}
}

// Refine a value on the edge where its 3-bit pointer tag was just proven to be 5, so the header read at `-5`
// stays inside the window `xa-air-verify-mod` checks even when the value still carries a disjoint static kind
// fact. A union member guard reaches exactly that: `(or f64 str)` tests the `f64` subtag on a value the
// compiler already knows is a string. Non-variable operands carry no facts and pass through unchanged.
func xaAirH2lRefineTag5(xOp any, st any) any {
	if (!(alEq(xaAirVOpTag(xOp), alSym("var")))) {
		return alCons(xOp, st)
	} else {
		rr := xaAirH2lEmitFresh("val", "h.refine", []any{xOp, []any{alSym("imm-fact"), []any{"tag", 5}}}, st)
		return alCons([]any{alSym("var"), alHead(rr)}, alTail(rr))
	}
}

// Emit a short-circuiting chain of `l.eq` branches checking an object's masked header subtag against one
// or more valid subtag codes.
func xaAirH2lEmitSubtagLoop(subv any, subtags any, jblk any, src any, st any) any {
	st1 := alHead(subtags)
	rem := alTail(subtags)
	if (rem == nil) {
		cr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), subv}, []any{alSym("imm-i"), st1}},
			st,
		)
		st2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
		return st2
	} else {
		cr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), subv}, []any{alSym("imm-i"), st1}},
			st,
		)
		brn := xaAirH2lFreshBlk(alTail(cr))
		nblk := alHead(brn)
		__th_1 := xaAirH2lCloseBlk(
			xaAirH2lBrTerm(alHead(cr), jblk, []any{alHead(cr)}, nblk, nil, src),
			alTail(brn),
		)
		__th_2 := xaAirH2lOpenBlk(nblk, nil, nil, __th_1)
		return xaAirH2lEmitSubtagLoop(subv, rem, jblk, src, __th_2)
	}
}

// Choose the destination `b1` SSA variable name for a multi-block `h.is` join block (reusing `dst-opt`
// or allocating fresh).
func xaAirH2lEmitIsJoinRes(dstOpt any, st any) any {
	if (dstOpt == nil) {
		return xaAirH2lFreshVal(st)
	} else {
		return alCons(dstOpt, st)
	}
}

// Lower an `h.is` / `h.check` runtime kind test into AIR-L low-tag, word, or tag-5 header subtag comparisons.
func xaAirH2lEmitIs(kind any, xOp any, dstOpt any, st any) any {
	spec := xaAirH2lKindSpec(kind)
	known := xaAirH2lOpKnownKind(xOp, xaAirH2lStKmap(st), nil, nil)
	src := xaAirH2lStSrc(st)
	if ((spec == nil) || (!(alTruthy(xaAirH2lKindMayBeP(known, kind))))) {
		if (dstOpt == nil) {
			return xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}}, st)
		} else {
			return alCons(dstOpt, xaAirH2lEmitDst(
				dstOpt,
				"b1",
				"l.eq",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}},
				nil,
				st,
			))
		}
	} else if (alEq(alHead(spec), alSym("number")) &&
		(alEqual(known, "fix") ||
			alEqual(known, "bigint") ||
			alEqual(known, "f64") ||
			alEqual(known, "number"))) {
		if (dstOpt == nil) {
			return xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}}, st)
		} else {
			return alCons(dstOpt, xaAirH2lEmitDst(
				dstOpt,
				"b1",
				"l.eq",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
				nil,
				st,
			))
		}
	} else {
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
		wv := alHead(wr)
		st1 := alTail(wr)
		if alEq(alHead(spec), alSym("word")) {
			if (dstOpt == nil) {
				return xaAirH2lEmitFresh(
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), alTail(spec)}},
					st1,
				)
			} else {
				return alCons(dstOpt, xaAirH2lEmitDst(
					dstOpt,
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), alTail(spec)}},
					nil,
					st1,
				))
			}
		} else if alEq(alHead(spec), alSym("tag")) {
			tr := xaAirH2lEmitFresh("i64", "l.and", []any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 7}}, st1)
			tv := alHead(tr)
			st2 := alTail(tr)
			if (dstOpt == nil) {
				return xaAirH2lEmitFresh(
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), tv}, []any{alSym("imm-i"), alTail(spec)}},
					st2,
				)
			} else {
				return alCons(dstOpt, xaAirH2lEmitDst(
					dstOpt,
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), tv}, []any{alSym("imm-i"), alTail(spec)}},
					nil,
					st2,
				))
			}
		} else if alEq(alHead(spec), alSym("list")) {
			nr := xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 7}}, st1)
			isNil := alHead(nr)
			brp := xaAirH2lFreshBlk(alTail(nr))
			pblk := alHead(brp)
			brj := xaAirH2lFreshBlk(alTail(brp))
			jblk := alHead(brj)
			st2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(isNil, jblk, []any{isNil}, pblk, nil, src), alTail(brj))
			st3 := xaAirH2lOpenBlk(pblk, nil, nil, st2)
			tr := xaAirH2lEmitFresh("i64", "l.and", []any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 7}}, st3)
			pr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 1}},
				alTail(tr),
			)
			st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(pr)}, src), alTail(pr))
			rr := xaAirH2lEmitIsJoinRes(dstOpt, st4)
			rv := alHead(rr)
			return alCons(rv, xaAirH2lOpenBlk(jblk, []any{[]any{rv, "b1", nil}}, nil, alTail(rr)))
		} else if alEq(alHead(spec), alSym("subtags")) {
			tr := xaAirH2lEmitFresh("i64", "l.and", []any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 7}}, st1)
			t5r := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 5}},
				alTail(tr),
			)
			isT5 := alHead(t5r)
			brh := xaAirH2lFreshBlk(alTail(t5r))
			hblk := alHead(brh)
			brj := xaAirH2lFreshBlk(alTail(brh))
			jblk := alHead(brj)
			st2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(isT5, hblk, nil, jblk, []any{isT5}, src), alTail(brj))
			st3 := xaAirH2lOpenBlk(hblk, nil, nil, st2)
			rfr := xaAirH2lRefineTag5(xOp, st3)
			hr := xaAirH2lEmitFresh(
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, alHead(rfr), []any{alSym("imm-i"), -5}},
				alTail(rfr),
			)
			sr := xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(hr)}, []any{alSym("imm-i"), 248}},
				alTail(hr),
			)
			st4 := xaAirH2lEmitSubtagLoop(alHead(sr), alTail(spec), jblk, src, alTail(sr))
			rr := xaAirH2lEmitIsJoinRes(dstOpt, st4)
			rv := alHead(rr)
			return alCons(rv, xaAirH2lOpenBlk(jblk, []any{[]any{rv, "b1", nil}}, nil, alTail(rr)))
		} else {
			tr := xaAirH2lEmitFresh("i64", "l.and", []any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 7}}, st1)
			tg := alHead(tr)
			fr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), tg}, []any{alSym("imm-i"), 0}},
				alTail(tr),
			)
			isFix := alHead(fr)
			brb := xaAirH2lFreshBlk(alTail(fr))
			bblk := alHead(brb)
			br5 := xaAirH2lFreshBlk(alTail(brb))
			t5blk := alHead(br5)
			brh := xaAirH2lFreshBlk(alTail(br5))
			hblk := alHead(brh)
			brj := xaAirH2lFreshBlk(alTail(brh))
			jblk := alHead(brj)
			st2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(isFix, jblk, []any{isFix}, bblk, nil, src), alTail(brj))
			st3 := xaAirH2lOpenBlk(bblk, nil, nil, st2)
			bir := xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("var"), tg}, []any{alSym("imm-i"), 6}}, st3)
			st4 := xaAirH2lCloseBlk(
				xaAirH2lBrTerm(alHead(bir), jblk, []any{alHead(bir)}, t5blk, nil, src),
				alTail(bir),
			)
			st5 := xaAirH2lOpenBlk(t5blk, nil, nil, st4)
			t5r := xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("var"), tg}, []any{alSym("imm-i"), 5}}, st5)
			st6 := xaAirH2lCloseBlk(
				xaAirH2lBrTerm(alHead(t5r), hblk, nil, jblk, []any{alHead(t5r)}, src),
				alTail(t5r),
			)
			st7 := xaAirH2lOpenBlk(hblk, nil, nil, st6)
			rfr := xaAirH2lRefineTag5(xOp, st7)
			hr := xaAirH2lEmitFresh(
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, alHead(rfr), []any{alSym("imm-i"), -5}},
				alTail(rfr),
			)
			sr := xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(hr)}, []any{alSym("imm-i"), 248}},
				alTail(hr),
			)
			f64r := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(sr)}, []any{alSym("imm-i"), 216}},
				alTail(sr),
			)
			st8 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(f64r)}, src), alTail(f64r))
			rr := xaAirH2lEmitIsJoinRes(dstOpt, st8)
			rv := alHead(rr)
			return alCons(rv, xaAirH2lOpenBlk(jblk, []any{[]any{rv, "b1", nil}}, nil, alTail(rr)))
		}
	}
}

// Constant fixnum, known-fixnum, and power-of-2 helpers
// Resolve an SSA operand back to its compile-time 61-bit fixnum immediate `(t . n)` if defined by
// `h.const`, else nil.
func xaAirH2lConstFixnum(opnd any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
		if (ve == nil) {
			return nil
		} else {
			defSite := alTail(alTail(alTail(ve)))
			defInst := alTail(defSite)
			op0 := alHead(alTail(defInst))
			if (!(alEqual(func() any { if stringp(op0) { return op0 }; return alStr(op0) }(), "h.const"))) {
				return nil
			} else {
				b := alHead(defSite)
				i := alHead(defInst)
				if ((b >= 0) && (b < alLen(blocks)) && (i >= 0)) {
					insts := xaAirBlkInsts(alVecRef(blocks, b))
					if (i < alLen(insts)) {
						inst := alVecRef(insts, i)
						iargs := func() any { if vecp(inst) { return alVecRef(inst, 3) }; return xaAirInstArgs(inst) }()
						if (pairp(iargs) && alEq(xaAirVOpTag(alHead(iargs)), alSym("imm-i"))) {
							n := xaAirVOpArg1(alHead(iargs))
							if (numberp(n) && (!f64p(n)) && alTruthy(xaAirLFixnumFits(n))) {
								return alCons(true, n)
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
	}
}

// Check whether an operand is statically known to hold a tagged fixnum via immediate, `fix` fact chain,
// or `h.const`.
func xaAirH2lOpKnownFixP(opnd any, valtbl any, blocks any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		return xaAirLFixnumFits(xaAirVOpArg1(opnd))
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(opnd)
		return alOr(
			xaAirVChainHasFactLoop(vn, "fix", valtbl, blocks, map[any]any{}, 0),
			func() any {
				return (!(xaAirH2lConstFixnum(opnd, valtbl, blocks) == nil))
			},
		)
	} else {
		return nil
	}
}

// Check whether an SSA operand is directly produced by `h.vec.new` (guaranteeing standard boxed vector
// layout, subtag 104).
func xaAirH2lKnownVecNewP(opnd any, valtbl any) any {
	return alAnd(
		alEq(xaAirVOpTag(opnd), alSym("var")),
		func() any {
			return func() any {
				ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
				return ((!(ve == nil)) && alEqual(alStr(nth(5, ve)), "h.vec.new"))
			}()
		},
	)
}

// Repeatedly divide by 2 to find the exponent `k` (<= 59) of a power-of-two integer, or return -1.
func xaAirH2lPow2ExpLoop(n any, k int64) int64 {
	if (k > 59) {
		return -1
	} else if (n == 1) {
		return k
	} else if (!(alMod(n, 2) == 0)) {
		return -1
	} else {
		return xaAirH2lPow2ExpLoop(alDiv(n, 2), alWrap((k + 1)))
	}
}

// Return `k >= 1` when `n` is a positive integer power of two (`2^k`), or -1 otherwise.
func xaAirH2lPow2Exp(n any) int64 {
	if ((!numberp(n)) || f64p(n) || (n <= 1)) {
		return -1
	} else {
		return xaAirH2lPow2ExpLoop(n, 0)
	}
}

// Compute `2^k` iteratively for building power-of-two modulo bitmasks.
func xaAirH2lPow2ValLoop(k int64, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaAirH2lPow2ValLoop(alWrap((k - 1)), (acc * 2))
	}
}

// Extract a tagged fixnum operand's 64-bit bit pattern (folded to `n * 8` when constant, or via `l.val.bits`).
func xaAirH2lFxUnbox(opnd any, cnst any, st any) any {
	if (!(cnst == nil)) {
		return alCons([]any{alSym("imm-i"), (alTail(cnst) * 8)}, st)
	} else {
		r := xaAirH2lEmitFresh("i64", "l.val.bits", []any{opnd}, st)
		return alCons([]any{alSym("var"), alHead(r)}, alTail(r))
	}
}

// Emit the minimal low-3-bit tag-zero check covering only operands not statically proven to be fixnums.
func xaAirH2lFxTagCond(waOp any, wbOp any, aFix any, bFix any, st any) any {
	if (alTruthy(aFix) && alTruthy(bFix)) {
		return alCons(nil, st)
	} else if alTruthy(aFix) {
		andr := xaAirH2lEmitFresh("i64", "l.and", []any{wbOp, []any{alSym("imm-i"), 7}}, st)
		okr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(andr)}, []any{alSym("imm-i"), 0}},
			alTail(andr),
		)
		return alCons(alHead(okr), alTail(okr))
	} else if alTruthy(bFix) {
		andr := xaAirH2lEmitFresh("i64", "l.and", []any{waOp, []any{alSym("imm-i"), 7}}, st)
		okr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(andr)}, []any{alSym("imm-i"), 0}},
			alTail(andr),
		)
		return alCons(alHead(okr), alTail(okr))
	} else {
		orr := xaAirH2lEmitFresh("i64", "l.or", []any{waOp, wbOp}, st)
		andr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(orr)}, []any{alSym("imm-i"), 7}},
			alTail(orr),
		)
		okr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(andr)}, []any{alSym("imm-i"), 0}},
			alTail(andr),
		)
		return alCons(alHead(okr), alTail(okr))
	}
}

// Fixnum guard + op lowering for h.fx.*
// Unbox two `h.fx.*` operands and emit a branch to an `int` type-trap block if either operand lacks a
// static fixnum proof.
func xaAirH2lGuardFx2(aOp any, bOp any, aFix any, bFix any, aConst any, bConst any, st any) any {
	src := xaAirH2lStSrc(st)
	ar := xaAirH2lFxUnbox(aOp, aConst, st)
	waOp := alHead(ar)
	br := xaAirH2lFxUnbox(bOp, bConst, alTail(ar))
	wbOp := alHead(br)
	cr := xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, alTail(br))
	okV := alHead(cr)
	st1 := alTail(cr)
	if (okV == nil) {
		return []any{waOp, wbOp, st1}
	} else {
		bro := xaAirH2lFreshBlk(st1)
		oblk := alHead(bro)
		brt := xaAirH2lEnsureTypeTrapBlk("int", src, alTail(bro))
		tblk := alHead(brt)
		__th_1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, oblk, nil, tblk, nil, src), alTail(brt))
		__th_2 := xaAirH2lFinishLocalTrapBlk("int", tblk, src, __th_1)
		__th_3 := xaAirH2lOpenBlk(oblk, nil, nil, __th_2)
		return []any{waOp, wbOp, __th_3}
	}
}

// Map fixnum arithmetic/bitwise AIR-H opcodes whose tagged-word representations operate directly (`add`,
// `sub`, `and`, `or`, `xor`) to AIR-L ops.
func xaAirH2lFxBinLOp(op any) any {
	if alEqual(op, "h.fx.add") {
		return "l.add"
	} else if alEqual(op, "h.fx.sub") {
		return "l.sub"
	} else if alEqual(op, "h.fx.and") {
		return "l.and"
	} else if alEqual(op, "h.fx.or") {
		return "l.or"
	} else if alEqual(op, "h.fx.xor") {
		return "l.xor"
	} else {
		return nil
	}
}

// Map fixnum comparison AIR-H opcodes (`h.fx.eq`/`lt`/`le`/`gt`/`ge`) to signed AIR-L integer comparisons.
func xaAirH2lFxCmpLOp(op any) any {
	if alEqual(op, "h.fx.eq") {
		return "l.eq"
	} else if alEqual(op, "h.fx.lt") {
		return "l.lt"
	} else if alEqual(op, "h.fx.le") {
		return "l.le"
	} else if alEqual(op, "h.fx.gt") {
		return "l.gt"
	} else if alEqual(op, "h.fx.ge") {
		return "l.ge"
	} else {
		return nil
	}
}

// Emit strength-reduced floored division (`sar k` + mask `-8`) or modulo (`and (2^k - 1)*8`) on tagged
// fixnum words for power-of-two divisors.
func xaAirH2lEmitPow2DivmodBody(isDiv any, waOp any, k any, dstOpt any, attrs any, st any) any {
	rr := func() any {
		if alTruthy(isDiv) {
			sr := xaAirH2lEmitFresh("i64", "l.sar", []any{waOp, []any{alSym("imm-i"), k}}, st)
			return xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(sr)}, []any{alSym("imm-i"), -8}},
				alTail(sr),
			)
		} else {
			mask := ((xaAirH2lPow2ValLoop(k, 1) - 1) * 8)
			return xaAirH2lEmitFresh("i64", "l.and", []any{waOp, []any{alSym("imm-i"), mask}}, st)
		}
	}()
	fattrs := func() any { if alTruthy(xaAirVHasAttrP(attrs, "tag0")) { return attrs }; return alCons([]any{"tag0", true}, attrs) }()
	if (dstOpt == nil) {
		return xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(rr)}},
			fattrs,
			alTail(rr),
		)
	} else {
		return xaAirH2lEmitDst(
			dstOpt,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(rr)}},
			fattrs,
			alTail(rr),
		)
	}
}

// Produce -1 when the truncated remainder must be adjusted for a variable divisor, else 0.
// A fixnum remainder cannot be INT64_MIN: xor/sub can select rem or -rem before testing its sign.
func xaAirH2lFloorAdjustMask(rem any, buOp any, st any) any {
	sign := xaAirH2lEmitFresh("i64", "l.sar", []any{buOp, []any{alSym("imm-i"), 63}}, st)
	sop := []any{alSym("var"), alHead(sign)}
	flip := xaAirH2lEmitFresh("i64", "l.xor", []any{[]any{alSym("var"), rem}, sop}, alTail(sign))
	dir := xaAirH2lEmitFresh("i64", "l.sub", []any{[]any{alSym("var"), alHead(flip)}, sop}, alTail(flip))
	return xaAirH2lEmitFresh(
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(dir)}, []any{alSym("imm-i"), 63}},
		alTail(dir),
	)
}

// Branch-free floor fix for a constant divisor d != 0: m = (d > 0 ? rem : -rem) >> 63 is -1 iff rem's sign opposes d
// (|rem| < |d|, no overflow); the floored result is q + m or rem + (m & d). Returns (i64-var . st).
func xaAirH2lFloorAdjustConst(isDiv any, q any, rem any, d any, st any) any {
	tr := func() any { if (d > 0) { return alCons(rem, st) }; return xaAirH2lEmitFresh("i64", "l.sub", []any{[]any{alSym("imm-i"), 0}, []any{alSym("var"), rem}}, st) }()
	mr := xaAirH2lEmitFresh(
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 63}},
		alTail(tr),
	)
	if alTruthy(isDiv) {
		return xaAirH2lEmitFresh(
			"i64",
			"l.add",
			[]any{[]any{alSym("var"), q}, []any{alSym("var"), alHead(mr)}},
			alTail(mr),
		)
	} else {
		ar := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(mr)}, []any{alSym("imm-i"), d}},
			alTail(mr),
		)
		return xaAirH2lEmitFresh(
			"i64",
			"l.add",
			[]any{[]any{alSym("var"), rem}, []any{alSym("var"), alHead(ar)}},
			alTail(ar),
		)
	}
}

// Lower general fixnum floored division or modulo using signed `l.sdiv`/`l.srem` with branchless
// sign-mismatch floor adjustment.
func xaAirH2lEmitFlooredDivmodBody(isDiv any, waOp any, wbOp any, aConst any, bConst any, dstOpt any, attrs any, st any) any {
	aur := func() any {
		if (!(aConst == nil)) {
			return alCons([]any{alSym("imm-i"), alTail(aConst)}, st)
		} else {
			r := xaAirH2lEmitFresh("i64", "l.sar", []any{waOp, []any{alSym("imm-i"), 3}}, st)
			return alCons([]any{alSym("var"), alHead(r)}, alTail(r))
		}
	}()
	auOp := alHead(aur)
	bur := func() any {
		if (!(bConst == nil)) {
			return alCons([]any{alSym("imm-i"), alTail(bConst)}, alTail(aur))
		} else {
			r := xaAirH2lEmitFresh("i64", "l.sar", []any{wbOp, []any{alSym("imm-i"), 3}}, alTail(aur))
			return alCons([]any{alSym("var"), alHead(r)}, alTail(r))
		}
	}()
	buOp := alHead(bur)
	qrr := func() any {
		if alTruthy(isDiv) {
			qr := xaAirH2lEmitFresh("i64", "l.sdiv", []any{auOp, buOp}, alTail(bur))
			qv := alHead(qr)
			pr := xaAirH2lEmitFresh("i64", "l.mul", []any{[]any{alSym("var"), qv}, buOp}, alTail(qr))
			rr := xaAirH2lEmitFresh("i64", "l.sub", []any{auOp, []any{alSym("var"), alHead(pr)}}, alTail(pr))
			return []any{qv, alHead(rr), alTail(rr)}
		} else {
			rr := xaAirH2lEmitFresh("i64", "l.srem", []any{auOp, buOp}, alTail(bur))
			return []any{nil, alHead(rr), alTail(rr)}
		}
	}()
	q := nth(0, qrr)
	rem := nth(1, qrr)
	selr := func() any {
		if ((!(bConst == nil)) && (!(alTail(bConst) == 0))) {
			return xaAirH2lFloorAdjustConst(isDiv, q, rem, alTail(bConst), nth(2, qrr))
		} else {
			mr := xaAirH2lFloorAdjustMask(rem, buOp, nth(2, qrr))
			mask := []any{alSym("var"), alHead(mr)}
			if alTruthy(isDiv) {
				return xaAirH2lEmitFresh("i64", "l.add", []any{[]any{alSym("var"), q}, mask}, alTail(mr))
			} else {
				ar := xaAirH2lEmitFresh("i64", "l.and", []any{mask, buOp}, alTail(mr))
				return xaAirH2lEmitFresh(
					"i64",
					"l.add",
					[]any{[]any{alSym("var"), rem}, []any{alSym("var"), alHead(ar)}},
					alTail(ar),
				)
			}
		}
	}()
	shr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), alHead(selr)}, []any{alSym("imm-i"), 3}},
		alTail(selr),
	)
	fattrs := func() any { if alTruthy(xaAirVHasAttrP(attrs, "tag0")) { return attrs }; return alCons([]any{"tag0", true}, attrs) }()
	if (dstOpt == nil) {
		return xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			fattrs,
			alTail(shr),
		)
	} else {
		return xaAirH2lEmitDst(
			dstOpt,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			fattrs,
			alTail(shr),
		)
	}
}

// Lower `h.fx.div`/`h.fx.mod` with a zero-divisor `div0` trap check (skipped for non-zero constants) and
// power-of-two fast path.
func xaAirH2lEmitFxDivmod(isDiv any, waOp any, wbOp any, aConst any, bConst any, dst any, attrs any, st any) any {
	src := xaAirH2lStSrc(st)
	nb := func() any { if (bConst == nil) { return nil }; return alTail(bConst) }()
	p2k := func() any { if (nb == nil) { return -1 }; return xaAirH2lPow2Exp(nb) }()
	isPow2Fast := alAnd((p2k >= 1), func() any { return alOr(isDiv, func() any { return (p2k <= 28) }) })
	stBody := func() any {
		if ((!(nb == nil)) && (!(nb == 0))) {
			return st
		} else {
			nzr := xaAirH2lEmitFresh("b1", "l.ne", []any{wbOp, []any{alSym("imm-i"), 0}}, st)
			brd := xaAirH2lFreshBlk(alTail(nzr))
			dblk := alHead(brd)
			br0 := xaAirH2lFreshBlk(alTail(brd))
			zblk := alHead(br0)
			__th_1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(nzr), dblk, nil, zblk, nil, src), alTail(br0))
			__th_2 := xaAirH2lEmitTrapBlk(zblk, "div0", src, __th_1)
			return xaAirH2lOpenBlk(dblk, nil, nil, __th_2)
		}
	}()
	if alTruthy(isPow2Fast) {
		return xaAirH2lEmitPow2DivmodBody(isDiv, waOp, p2k, dst, attrs, stBody)
	} else {
		return xaAirH2lEmitFlooredDivmodBody(isDiv, waOp, wbOp, aConst, bConst, dst, attrs, stBody)
	}
}

// Split a positive integer into `(s . q)` with `n = 2^s * q` and `q` odd.
func xaAirH2lOddSplit(n any, s int64) any {
	if (alMod(n, 2) == 0) {
		return xaAirH2lOddSplit(alDiv(n, 2), alWrap((s + 1)))
	} else {
		return alCons(s, n)
	}
}

// One Newton step `x * (2 - q*x) mod 2^64` per call (operands kept non-negative), doubling the correct low
// bits of the inverse of odd `q`; the seed `q` is right to 3 bits, so 5 steps reach 64.
func xaAirH2lU64InvLoop(q any, x any, k int64) any {
	if (k <= 0) {
		return x
	} else {
		w := alBigInt("18446744073709551616")
		qx := alMod((q * x), w)
		f := alMod(((w + 2) - qx), w)
		return xaAirH2lU64InvLoop(q, alMod((x * f), w), alWrap((k - 1)))
	}
}

// The inverse of odd `q` modulo 2^64, in signed i64 form for an `imm-i` operand.
func xaAirH2lU64Inv(q any) any {
	x := xaAirH2lU64InvLoop(q, q, 5)
	if (x >= alBigInt("9223372036854775808")) {
		return (x - alBigInt("18446744073709551616"))
	} else {
		return x
	}
}

// `(x . d)` when operand `m` (unsubstituted, so it still names the dividend's `h.fx.mod`) is the result of
// `(h.fx.mod x C)` for a variable dividend `x` (after substitution) and a constant C whose |C| = d has an odd
// factor of at least 3 (powers of two keep their cheaper mask lowering), else nil.
func xaAirH2lFxmodDef(mOrig any, mOp any, valtbl any, blocks any, subst any) any {
	if ((!(alEq(xaAirVOpTag(mOrig), alSym("var")))) || (!(alEqual(mOrig, mOp)))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(mOrig), valtbl)
		if ((ve == nil) ||
			(!(alEqual(alStr(nth(5, ve)), "h.fx.mod"))) ||
			(nth(3, ve) < 0) ||
			(nth(4, ve) < 0)) {
			return nil
		} else {
			iargs := xaAirInstArgs(xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3, ve))), nth(4, ve)))
			if (!(pairp(iargs) && pairp(alTail(iargs)))) {
				return nil
			} else {
				c := xaAirH2lConstFixnum(alHead(alTail(iargs)), valtbl, blocks)
				cv := func() any { if (c == nil) { return 0 }; return alTail(c) }()
				d := func() any { if (cv < 0) { return (0 - cv) }; return cv }()
				x := alHead(xaAirH2lSubstOps([]any{alHead(iargs)}, subst))
				if ((d > 2) && alEq(xaAirVOpTag(x), alSym("var")) && (alTail(xaAirH2lOddSplit(d, 0)) > 1)) {
					return alCons(x, d)
				} else {
					return nil
				}
			}
		}
	}
}

// `(x . d)` when an `h.fx.eq` compares a qualifying `(h.fx.mod x C)` result (xa-air-h2l-fxmod-def) with the
// constant 0, on either side, else nil.
func xaAirH2lFxEq0Mod(origArgs any, args any, aConst any, bConst any, valtbl any, blocks any, subst any) any {
	if (!(pairp(args) && pairp(alTail(args)) && pairp(origArgs) && pairp(alTail(origArgs)))) {
		return nil
	} else if ((!(bConst == nil)) && (alTail(bConst) == 0) && (aConst == nil)) {
		return xaAirH2lFxmodDef(alHead(origArgs), alHead(args), valtbl, blocks, subst)
	} else if ((!(aConst == nil)) && (alTail(aConst) == 0) && (bConst == nil)) {
		return xaAirH2lFxmodDef(alHead(alTail(origArgs)), alHead(alTail(args)), valtbl, blocks, subst)
	} else {
		return nil
	}
}

// Lower `(fx= (fxmod x C) 0)` to a multiply divisibility test on the dividend (the `h.fx.mod`, which dominates the
// compare, already checked x's fixnum tag; its value goes dead when the compare was its only use). With |C| = d =
// 2^s * q, q odd: x' = x + K*d (K*d = ceil(2^60/d)*d) is a non-negative u64 below 2^62 and d | x iff d | x', and
// d | x' iff rotr64(x' * q^-1 mod 2^64, s) <=u floor((2^64 - 1) / d).
func xaAirH2lEmitFxDivisible(x any, d any, dst any, st any) any {
	sq := xaAirH2lOddSplit(d, 0)
	s := alHead(sq)
	kd := (alDiv((1152921504606846975 + d), d) * d)
	xb := xaAirH2lEmitFresh("i64", "l.val.bits", []any{x}, st)
	xu := xaAirH2lEmitFresh(
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(xb)}, []any{alSym("imm-i"), 3}},
		alTail(xb),
	)
	xp := xaAirH2lEmitFresh(
		"i64",
		"l.add",
		[]any{[]any{alSym("var"), alHead(xu)}, []any{alSym("imm-i"), kd}},
		alTail(xu),
	)
	pr := xaAirH2lEmitFresh(
		"i64",
		"l.mul",
		[]any{[]any{alSym("var"), alHead(xp)}, []any{alSym("imm-i"), xaAirH2lU64Inv(alTail(sq))}},
		alTail(xp),
	)
	rr := func() any {
		if (s == 0) {
			return pr
		} else {
			lo := xaAirH2lEmitFresh(
				"i64",
				"l.shr",
				[]any{[]any{alSym("var"), alHead(pr)}, []any{alSym("imm-i"), s}},
				alTail(pr),
			)
			hi := xaAirH2lEmitFresh(
				"i64",
				"l.shl",
				[]any{[]any{alSym("var"), alHead(pr)}, []any{alSym("imm-i"), alWrap((64 - s))}},
				alTail(lo),
			)
			return xaAirH2lEmitFresh(
				"i64",
				"l.or",
				[]any{[]any{alSym("var"), alHead(lo)}, []any{alSym("var"), alHead(hi)}},
				alTail(hi),
			)
		}
	}()
	return xaAirH2lEmitDst(
		dst,
		"b1",
		"l.ule",
		[]any{
			[]any{alSym("var"), alHead(rr)},
			[]any{alSym("imm-i"), alDiv(alBigInt("18446744073709551615"), d)},
		},
		nil,
		alTail(rr),
	)
}

// Lower any `h.fx.*` arithmetic, bitwise, shift, comparison, or divmod instruction into guarded AIR-L
// integer operations. A product of two variables untags the operand without a visible tag witness
// (xa-air-h2l-mul-untag-b-p), so its tagged factor is the checked or by-construction one.
func xaAirH2lEmitFx(op any, aOp any, bOp any, dst any, attrs any, aFix any, bFix any, aConst any, bConst any, st any) any {
	gr := xaAirH2lGuardFx2(aOp, bOp, aFix, bFix, aConst, bConst, st)
	waOp := nth(0, gr)
	wbOp := nth(1, gr)
	st1 := nth(2, gr)
	binop := xaAirH2lFxBinLOp(op)
	cmpop := xaAirH2lFxCmpLOp(op)
	t0Attrs := func() any { if alTruthy(xaAirVHasAttrP(attrs, "tag0")) { return attrs }; return alCons([]any{"tag0", true}, attrs) }()
	if (!(binop == nil)) {
		rr := xaAirH2lEmitFresh("i64", binop, []any{waOp, wbOp}, st1)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(rr)}},
			t0Attrs,
			alTail(rr),
		)
	} else if (!(cmpop == nil)) {
		return xaAirH2lEmitDst(dst, "b1", cmpop, []any{waOp, wbOp}, attrs, st1)
	} else if alEqual(op, "h.fx.mul") {
		rr := func() any {
			if ((!(aConst == nil)) && alTruthy(xaAirH2lMulUntagP(wbOp, alTail(aConst), bFix))) {
				sr := xaAirH2lEmitFresh("i64", "l.sar", []any{wbOp, []any{alSym("imm-i"), 3}}, st1)
				return xaAirH2lEmitFresh(
					"i64",
					"l.mul",
					[]any{[]any{alSym("imm-i"), (alTail(aConst) * 8)}, []any{alSym("var"), alHead(sr)}},
					alTail(sr),
				)
			} else if (!(aConst == nil)) {
				return xaAirH2lEmitFresh("i64", "l.mul", []any{[]any{alSym("imm-i"), alTail(aConst)}, wbOp}, st1)
			} else if ((!(bConst == nil)) && alTruthy(xaAirH2lMulUntagP(waOp, alTail(bConst), aFix))) {
				sr := xaAirH2lEmitFresh("i64", "l.sar", []any{waOp, []any{alSym("imm-i"), 3}}, st1)
				return xaAirH2lEmitFresh(
					"i64",
					"l.mul",
					[]any{[]any{alSym("var"), alHead(sr)}, []any{alSym("imm-i"), (alTail(bConst) * 8)}},
					alTail(sr),
				)
			} else if (!(bConst == nil)) {
				return xaAirH2lEmitFresh("i64", "l.mul", []any{waOp, []any{alSym("imm-i"), alTail(bConst)}}, st1)
			} else {
				sw := xaAirH2lMulUntagBP(aOp, bOp, aFix, bFix, st1)
				ur := xaAirH2lEmitFresh(
					"i64",
					"l.sar",
					[]any{func() any { if alTruthy(sw) { return wbOp }; return waOp }(), []any{alSym("imm-i"), 3}},
					st1,
				)
				return xaAirH2lEmitFresh(
					"i64",
					"l.mul",
					[]any{
						[]any{alSym("var"), alHead(ur)},
						func() any { if alTruthy(sw) { return waOp }; return wbOp }(),
					},
					alTail(ur),
				)
			}
		}()
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(rr)}},
			t0Attrs,
			alTail(rr),
		)
	} else if alEqual(op, "h.fx.shl") {
		sr := func() any {
			if (!(bConst == nil)) {
				return alCons([]any{alSym("imm-i"), alTail(bConst)}, st1)
			} else {
				r := xaAirH2lEmitFresh("i64", "l.sar", []any{wbOp, []any{alSym("imm-i"), 3}}, st1)
				return alCons([]any{alSym("var"), alHead(r)}, alTail(r))
			}
		}()
		rr := xaAirH2lEmitFresh("i64", "l.shl", []any{waOp, alHead(sr)}, alTail(sr))
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(rr)}},
			t0Attrs,
			alTail(rr),
		)
	} else if alEqual(op, "h.fx.shr") {
		aur := func() any {
			if (!(aConst == nil)) {
				return alCons([]any{alSym("imm-i"), alTail(aConst)}, st1)
			} else {
				r := xaAirH2lEmitFresh("i64", "l.sar", []any{waOp, []any{alSym("imm-i"), 3}}, st1)
				return alCons([]any{alSym("var"), alHead(r)}, alTail(r))
			}
		}()
		sr := func() any {
			if (!(bConst == nil)) {
				return alCons([]any{alSym("imm-i"), alTail(bConst)}, alTail(aur))
			} else {
				r := xaAirH2lEmitFresh("i64", "l.sar", []any{wbOp, []any{alSym("imm-i"), 3}}, alTail(aur))
				return alCons([]any{alSym("var"), alHead(r)}, alTail(r))
			}
		}()
		rur := xaAirH2lEmitFresh("i64", "l.sar", []any{alHead(aur), alHead(sr)}, alTail(sr))
		rr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(rur)}, []any{alSym("imm-i"), 3}},
			alTail(rur),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(rr)}},
			t0Attrs,
			alTail(rr),
		)
	} else {
		return xaAirH2lEmitFxDivmod(alEqual(op, "h.fx.div"), waOp, wbOp, aConst, bConst, dst, attrs, st1)
	}
}

// Generic arithmetic (h.add / h.sub / h.mul) and comparisons (h.lt / h.le / h.gt / h.ge / h.num.eq)
// Map generic `h.add`/`h.sub`/`h.mul` to `(overflow-l-op runtime-fallback is-mul)` descriptors.
func xaAirH2lGenArithInfo(op any) any {
	if alEqual(op, "h.add") {
		return []any{"l.add.ovf", "rt_add2", nil}
	} else if alEqual(op, "h.sub") {
		return []any{"l.sub.ovf", "rt_sub2", nil}
	} else if alEqual(op, "h.mul") {
		return []any{"l.mul.ovf", "rt_mul2", true}
	} else {
		return nil
	}
}

// Like xa-air-h2l-gen-arith-info, but a later step of a direct n-ary fold (`(attr vfold t)`) falls back to the
// rt_*2_fold routine, which raises the f64-fold diagnostic when the accumulator is f64 and the operand is not.
func xaAirH2lGenArithInfoAttrs(op any, attrs any) any {
	if (!(alTruthy(xaAirVHasAttrP(attrs, "vfold")))) {
		return xaAirH2lGenArithInfo(op)
	} else if alEqual(op, "h.add") {
		return []any{"l.add.ovf", "rt_add2_fold", nil}
	} else if alEqual(op, "h.sub") {
		return []any{"l.sub.ovf", "rt_sub2_fold", nil}
	} else if alEqual(op, "h.mul") {
		return []any{"l.mul.ovf", "rt_mul2_fold", true}
	} else {
		return nil
	}
}

// Map generic numeric comparisons (`h.lt`/`le`/`gt`/`ge`/`h.num.eq`) to `(l-cmp-op runtime-fallback)` descriptors.
func xaAirH2lGenCmpInfo(op any) any {
	if alEqual(op, "h.lt") {
		return []any{"l.lt", "rt_b_lt"}
	} else if alEqual(op, "h.le") {
		return []any{"l.le", "rt_b_le"}
	} else if alEqual(op, "h.gt") {
		return []any{"l.gt", "rt_b_gt"}
	} else if alEqual(op, "h.ge") {
		return []any{"l.ge", "rt_b_ge"}
	} else if alEqual(op, "h.num.eq") {
		return []any{"l.eq", "rt_b_num_eq"}
	} else {
		return nil
	}
}

// True when a generic `h.mul` fast path by fixnum constant `c` must untag its variable operand `w-op` first. The
// tagged word times the untagged `c` is tag-correct only for a proven fixnum, and a fact-trusted operand (`trusted`:
// no tag check was emitted, as for a typed call result or a closed-world `def-` parameter) carries no proof that
// alien-ir-verify can see, so its product would be raw (R1) whenever it stays live across a GC call.
func xaAirH2lMulUntagP(wOp any, c any, trusted any) any {
	return alAnd(trusted, func() any { return (alEq(alHead(wOp), alSym("var")) && (!(alMod(c, 8) == 0))) })
}

// Emit the fixnum fast-path overflow-checked arithmetic op (`l.add/sub/mul.ovf`) branching to the slow
// path on signed overflow. A constant multiplier against a fact-trusted operand (xa-air-h2l-mul-untag-p) multiplies
// `(w >> 3)` by the tagged constant `8c` like the variable-multiplier path: the same product and overflow flag for
// every fixnum `w`, with the low 3 bits zero whatever `w` holds, so the result is a fixnum word by construction.
func xaAirH2lEmitGenArithBody(ovfOp any, isMul any, waOp any, wbOp any, aConst any, bConst any, trusted any, oblk any, sblk any, src any, st any) any {
	lr := func() any {
		if (!alTruthy(isMul)) {
			return []any{waOp, wbOp, st}
		} else if ((!(aConst == nil)) && alTruthy(xaAirH2lMulUntagP(wbOp, alTail(aConst), trusted))) {
			sr := xaAirH2lEmitFresh("i64", "l.sar", []any{wbOp, []any{alSym("imm-i"), 3}}, st)
			return []any{[]any{alSym("imm-i"), (alTail(aConst) * 8)}, []any{alSym("var"), alHead(sr)}, alTail(sr)}
		} else if (!(aConst == nil)) {
			return []any{[]any{alSym("imm-i"), alTail(aConst)}, wbOp, st}
		} else if ((!(bConst == nil)) && alTruthy(xaAirH2lMulUntagP(waOp, alTail(bConst), trusted))) {
			sr := xaAirH2lEmitFresh("i64", "l.sar", []any{waOp, []any{alSym("imm-i"), 3}}, st)
			return []any{[]any{alSym("var"), alHead(sr)}, []any{alSym("imm-i"), (alTail(bConst) * 8)}, alTail(sr)}
		} else if (!(bConst == nil)) {
			return []any{waOp, []any{alSym("imm-i"), alTail(bConst)}, st}
		} else {
			sr := xaAirH2lEmitFresh("i64", "l.sar", []any{waOp, []any{alSym("imm-i"), 3}}, st)
			return []any{[]any{alSym("var"), alHead(sr)}, wbOp, alTail(sr)}
		}
	}()
	lhs := nth(0, lr)
	rhs := nth(1, lr)
	st1 := nth(2, lr)
	rwr := xaAirH2lFreshVal(st1)
	rw := alHead(rwr)
	ovfr := xaAirH2lFreshVal(alTail(rwr))
	ovf := alHead(ovfr)
	__th_1 := xaAirH2lEmit(
		[]any{[]any{rw, "i64"}, []any{ovf, "b1"}},
		ovfOp,
		[]any{lhs, rhs},
		nil,
		alTail(ovfr),
	)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(ovf, sblk, nil, oblk, nil, src), __th_1)
	return alCons(rw, __th_2)
}

// Lower generic `h.add`/`h.sub`/`h.mul` into an inline fixnum fast path with overflow check and cold
// runtime fallback (`rt_add2`/`sub2`/`mul2`). A product of two variables passes its operands swapped when only the
// first has a visible tag witness (xa-air-h2l-mul-untag-b-p), so the body untags the other one.
func xaAirH2lEmitGenArith(info any, aOp any, bOp any, dst any, aFix any, bFix any, aConst any, bConst any, st any) any {
	ovfOp := nth(0, info)
	rtLbl := nth(1, info)
	isMul := nth(2, info)
	src := xaAirH2lStSrc(st)
	ar := xaAirH2lFxUnbox(aOp, aConst, st)
	waOp := alHead(ar)
	br := xaAirH2lFxUnbox(bOp, bConst, alTail(ar))
	wbOp := alHead(br)
	cr := xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, alTail(br))
	okV := alHead(cr)
	st1 := alTail(cr)
	bro := xaAirH2lFreshBlk(st1)
	oblk := alHead(bro)
	brs := xaAirH2lFreshBlk(alTail(bro))
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	st2 := func() any {
		if (okV == nil) {
			return alTail(brj)
		} else {
			brf := xaAirH2lFreshBlk(alTail(brj))
			fblk := alHead(brf)
			s0 := xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, fblk, nil, sblk, nil, src), alTail(brf))
			return xaAirH2lOpenBlk(fblk, nil, nil, s0)
		}
	}()
	sw := alAnd(
		isMul,
		func() any {
			return alAnd(
				(aConst == nil),
				func() any {
					return alAnd((bConst == nil), func() any { return xaAirH2lMulUntagBP(aOp, bOp, aFix, bFix, st2) })
				},
			)
		},
	)
	bdr := xaAirH2lEmitGenArithBody(
		ovfOp,
		isMul,
		func() any { if alTruthy(sw) { return wbOp }; return waOp }(),
		func() any { if alTruthy(sw) { return waOp }; return wbOp }(),
		aConst,
		bConst,
		(okV == nil),
		oblk,
		sblk,
		src,
		st2,
	)
	rw := alHead(bdr)
	st5 := alTail(bdr)
	st6 := xaAirH2lOpenBlk(oblk, nil, nil, st5)
	fvr := xaAirH2lEmitFreshAttrs(
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), rw}},
		[]any{[]any{"tag0", true}},
		st6,
	)
	st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fvr)}, src), alTail(fvr))
	st8 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st7)
	svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtLbl}, aOp, bOp}, st8)
	st9 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st9)
}

// Lower generic numeric comparisons into an inline fixnum comparison fast path with cold runtime
// fallback for bignums/f64.
func xaAirH2lEmitGenCmp(info any, aOp any, bOp any, dst any, aFix any, bFix any, aConst any, bConst any, st any) any {
	lcmp := nth(0, info)
	rtLbl := nth(1, info)
	src := xaAirH2lStSrc(st)
	ar := xaAirH2lFxUnbox(aOp, aConst, st)
	waOp := alHead(ar)
	br := xaAirH2lFxUnbox(bOp, bConst, alTail(ar))
	wbOp := alHead(br)
	cr := xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, alTail(br))
	okV := alHead(cr)
	st1 := alTail(cr)
	if (okV == nil) {
		return xaAirH2lEmitDst(dst, "b1", lcmp, []any{waOp, wbOp}, nil, st1)
	} else {
		brf := xaAirH2lFreshBlk(st1)
		fblk := alHead(brf)
		brs := xaAirH2lFreshBlk(alTail(brf))
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		st2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, fblk, nil, sblk, nil, src), alTail(brj))
		st3 := xaAirH2lOpenBlk(fblk, nil, nil, st2)
		fcr := xaAirH2lEmitFresh("b1", lcmp, []any{waOp, wbOp}, st3)
		st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fcr)}, src), alTail(fcr))
		st5 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st4)
		srr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtLbl}, aOp, bOp}, st5)
		swr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(srr)}}, alTail(srr))
		scr := xaAirH2lEmitFresh(
			"b1",
			"l.ne",
			[]any{[]any{alSym("var"), alHead(swr)}, []any{alSym("imm-i"), 7}},
			alTail(swr),
		)
		st6 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(scr)}, src), alTail(scr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "b1", nil}}, nil, st6)
	}
}

// Emit the chained fast-path guards (fixnum tags, non-zero divisor, and `INT_MIN / -1` overflow) routing
// edge cases to the runtime fallback.
func xaAirH2lEmitGenDivmodGuards(waOp any, wbOp any, aFix any, bFix any, aConst any, nb any, needTag any, needNz any, needOvf any, fblk any, sblk any, src any, st any) any {
	st1 := func() any {
		if (!alTruthy(needTag)) {
			return st
		} else {
			cr := xaAirH2lFxTagCond(waOp, wbOp, aFix, bFix, st)
			okV := alHead(cr)
			if (alTruthy(needNz) || alTruthy(needOvf)) {
				br := xaAirH2lFreshBlk(alTail(cr))
				nxblk := alHead(br)
				s0 := xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, nxblk, nil, sblk, nil, src), alTail(br))
				return xaAirH2lOpenBlk(nxblk, nil, nil, s0)
			} else {
				return xaAirH2lCloseBlk(xaAirH2lBrTerm(okV, fblk, nil, sblk, nil, src), alTail(cr))
			}
		}
	}()
	st2 := func() any {
		if (!alTruthy(needNz)) {
			return st1
		} else {
			nzr := xaAirH2lEmitFresh("b1", "l.ne", []any{wbOp, []any{alSym("imm-i"), 0}}, st1)
			if alTruthy(needOvf) {
				br := xaAirH2lFreshBlk(alTail(nzr))
				ovblk := alHead(br)
				s0 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(nzr), ovblk, nil, sblk, nil, src), alTail(br))
				return xaAirH2lOpenBlk(ovblk, nil, nil, s0)
			} else {
				return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(nzr), fblk, nil, sblk, nil, src), alTail(nzr))
			}
		}
	}()
	if (!alTruthy(needOvf)) {
		return st2
	} else if ((!(nb == nil)) && (nb == -1)) {
		nminr := xaAirH2lEmitFresh("b1", "l.ne", []any{waOp, []any{alSym("imm-i"), -9223372036854775808}}, st2)
		return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(nminr), fblk, nil, sblk, nil, src), alTail(nminr))
	} else {
		ism1r := xaAirH2lEmitFresh("b1", "l.eq", []any{wbOp, []any{alSym("imm-i"), -8}}, st2)
		brm := xaAirH2lFreshBlk(alTail(ism1r))
		m1blk := alHead(brm)
		s0 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ism1r), m1blk, nil, fblk, nil, src), alTail(brm))
		s1 := xaAirH2lOpenBlk(m1blk, nil, []any{"cold"}, s0)
		nminr := xaAirH2lEmitFresh("b1", "l.ne", []any{waOp, []any{alSym("imm-i"), -9223372036854775808}}, s1)
		return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(nminr), fblk, nil, sblk, nil, src), alTail(nminr))
	}
}

// Lower generic `h.div`/`h.mod` using power-of-two or floored fixnum fast paths with cold
// `rt_div2`/`rt_mod2` fallback for bignums, zero, or overflow.
func xaAirH2lEmitGenDivmod(isDiv any, aOp any, bOp any, dst any, aFix any, bFix any, aConst any, bConst any, st any) any {
	src := xaAirH2lStSrc(st)
	rtLbl := func() any { if alTruthy(isDiv) { return "rt_div2" }; return "rt_mod2" }()
	nb := func() any { if (bConst == nil) { return nil }; return alTail(bConst) }()
	p2k := func() any { if (nb == nil) { return -1 }; return xaAirH2lPow2Exp(nb) }()
	isPow2Fast := alAnd((p2k >= 1), func() any { return alOr(isDiv, func() any { return (p2k <= 28) }) })
	if ((!(nb == nil)) && (nb == 0)) {
		return xaAirH2lEmitDst(dst, "val", "call.rt", []any{[]any{alSym("imm-sym"), rtLbl}, aOp, bOp}, nil, st)
	} else if alTruthy(isPow2Fast) {
		ar := xaAirH2lFxUnbox(aOp, aConst, st)
		waOp := alHead(ar)
		st1 := alTail(ar)
		if alTruthy(aFix) {
			return xaAirH2lEmitPow2DivmodBody(isDiv, waOp, p2k, dst, nil, st1)
		} else {
			andr := xaAirH2lEmitFresh("i64", "l.and", []any{waOp, []any{alSym("imm-i"), 7}}, st1)
			fxr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(andr)}, []any{alSym("imm-i"), 0}},
				alTail(andr),
			)
			brf := xaAirH2lFreshBlk(alTail(fxr))
			fblk := alHead(brf)
			brs := xaAirH2lFreshBlk(alTail(brf))
			sblk := alHead(brs)
			brj := xaAirH2lFreshBlk(alTail(brs))
			jblk := alHead(brj)
			st2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(fxr), fblk, nil, sblk, nil, src), alTail(brj))
			st3 := xaAirH2lOpenBlk(fblk, nil, nil, st2)
			rr := xaAirH2lEmitPow2DivmodBody(isDiv, waOp, p2k, nil, nil, st3)
			st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(rr)}, src), alTail(rr))
			st5 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st4)
			svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtLbl}, aOp, bOp}, st5)
			st6 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
			return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st6)
		}
	} else {
		ar := xaAirH2lFxUnbox(aOp, aConst, st)
		waOp := alHead(ar)
		br := xaAirH2lFxUnbox(bOp, bConst, alTail(ar))
		wbOp := alHead(br)
		st1 := alTail(br)
		needTag := (!(alTruthy(aFix) && alTruthy(bFix)))
		needNz := (nb == nil)
		needOvf := (((nb == nil) || (nb == -1)) && ((aConst == nil) || (alTail(aConst) == -1152921504606846976)))
		if ((!alTruthy(needTag)) && (!alTruthy(needNz)) && (!alTruthy(needOvf))) {
			return xaAirH2lEmitFlooredDivmodBody(isDiv, waOp, wbOp, aConst, bConst, dst, nil, st1)
		} else {
			brf := xaAirH2lFreshBlk(st1)
			fblk := alHead(brf)
			brs := xaAirH2lFreshBlk(alTail(brf))
			sblk := alHead(brs)
			brj := xaAirH2lFreshBlk(alTail(brs))
			jblk := alHead(brj)
			st2 := xaAirH2lEmitGenDivmodGuards(
				waOp,
				wbOp,
				aFix,
				bFix,
				aConst,
				nb,
				needTag,
				needNz,
				needOvf,
				fblk,
				sblk,
				src,
				alTail(brj),
			)
			st3 := xaAirH2lOpenBlk(fblk, nil, nil, st2)
			rr := xaAirH2lEmitFlooredDivmodBody(isDiv, waOp, wbOp, aConst, bConst, nil, nil, st3)
			st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(rr)}, src), alTail(rr))
			st5 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st4)
			svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtLbl}, aOp, bOp}, st5)
			st6 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
			return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st6)
		}
	}
}

// True when terminator `tm` is a B3 cold-sink terminator (`trap`, `unreachable`, or audited `tailcall.rt`).
func xaAirH2lB3SinkTermP(tm any) any {
	top := alStr(xaAirTermOp(tm))
	targs := xaAirTermArgs(tm)
	if (alEqual(top, "trap") || alEqual(top, "unreachable")) {
		return true
	} else if (alEqual(top, "tailcall.rt") &&
		pairp(targs) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
		return xaAirDualB3SinkP(alStr(xaAirVOpArg1(alHead(targs))))
	} else {
		return nil
	}
}

// Emit AIR-L `call.rt rt_f64_box` immediately before each audited B3 sink operand whose var is mapped in `f64map`.
func xaAirH2lB3BoxArgsL(args any, f64map any, st any, pre any, acc any) any {
	if (args == nil) {
		return []any{pre, reverse(acc), st}
	} else {
		op := alHead(args)
		if (alEq(xaAirVOpTag(op), alSym("var")) && alHas(f64map, xaAirVOpArg1(op))) {
			rawv := alGet(f64map, xaAirVOpArg1(op))
			fr := xaAirH2lFreshVal(st)
			bnm := alHead(fr)
			bins := xaAirMkInst(
				[]any{[]any{bnm, "val"}},
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_f64_box"}, []any{alSym("var"), rawv}},
				nil,
				nil,
				nil,
			)
			return xaAirH2lB3BoxArgsL(
				alTail(args),
				f64map,
				alTail(fr),
				alCons(bins, pre),
				alCons([]any{alSym("var"), bnm}, acc),
			)
		} else {
			return xaAirH2lB3BoxArgsL(alTail(args), f64map, st, pre, alCons(op, acc))
		}
	}
}

// Rewrite an AIR-L instruction list `insts` in a cold B3 sink block, placing `rt_f64_box` directly before audited sinks.
func xaAirH2lB3RwInstsL(insts any, f64map any, st any, acc any) any {
	if (insts == nil) {
		return alCons(reverse(acc), st)
	} else {
		ins := alHead(insts)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		isSink := alAnd(
			alEqual(op, "call.rt"),
			func() any {
				return alAnd(
					pairp(args),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
							func() any {
								return xaAirDualB3SinkP(alStr(xaAirVOpArg1(alHead(args))))
							},
						)
					},
				)
			},
		)
		if (!alTruthy(isSink)) {
			return xaAirH2lB3RwInstsL(alTail(insts), f64map, st, alCons(ins, acc))
		} else {
			br := xaAirH2lB3BoxArgsL(alTail(args), f64map, st, nil, nil)
			nins := xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				alCons(alHead(args), nth(1, br)),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			acc1 := func() any { if (nth(0, br) == nil) { return acc }; return xaAppendFast(nth(0, br), acc) }()
			return xaAirH2lB3RwInstsL(alTail(insts), f64map, nth(2, br), alCons(nins, acc1))
		}
	}
}

// Materialize AIR-L `rt_f64_box` directly before audited B3 sink instructions/terminators in a cold block.
func xaAirH2lB3BoxAtSinkL(insts any, tm any, f64map any, st any) any {
	ir := xaAirH2lB3RwInstsL(insts, f64map, st, nil)
	top := alStr(xaAirTermOp(tm))
	targs := xaAirTermArgs(tm)
	isTsink := alOr(
		alAnd(
			alEqual(top, "tailcall.rt"),
			func() any {
				return alAnd(
					pairp(targs),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")),
							func() any {
								return xaAirDualB3SinkP(alStr(xaAirVOpArg1(alHead(targs))))
							},
						)
					},
				)
			},
		),
		func() any {
			return (alEqual(top, "trap") && pairp(targs) && pairp(alTail(targs)))
		},
	)
	if (!alTruthy(isTsink)) {
		return []any{alHead(ir), tm, alTail(ir)}
	} else {
		br := xaAirH2lB3BoxArgsL(alTail(targs), f64map, alTail(ir), nil, nil)
		ntm := xaAirMkTerm(
			xaAirTermOp(tm),
			alCons(alHead(targs), nth(1, br)),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
		ninsts := func() any { if (nth(0, br) == nil) { return alHead(ir) }; return xaAppendFast(alHead(ir), reverse(nth(0, br))) }()
		return []any{ninsts, ntm, nth(2, br)}
	}
}

// True when block `blk` is a cold block ending in `trap`, `unreachable`, or a `tailcall.rt` to an audited B3 sink.
func xaAirH2lB3SinkBlkP(blk any) any {
	return alAnd(
		xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"),
		func() any {
			return xaAirH2lB3SinkTermP(xaAirBlkTerm(blk))
		},
	)
}

// Emit `h.f64.box` immediately before each audited B3 sink operand in `args` whose var is in `f64-set`.
func xaAirH2lB3BoxArgs(args any, f64Set any, uid any, pre any, acc any) any {
	if (args == nil) {
		return []any{pre, reverse(acc), uid}
	} else {
		op := alHead(args)
		if (alEq(xaAirVOpTag(op), alSym("var")) && alHas(f64Set, xaAirVOpArg1(op))) {
			bnm := alCat("__b3_box_", alStr(uid))
			bins := xaAirMkInst([]any{[]any{bnm, "val"}}, "h.f64.box", []any{op}, nil, nil, nil)
			return xaAirH2lB3BoxArgs(
				alTail(args),
				f64Set,
				alWrap((uid + 1)),
				alCons(bins, pre),
				alCons([]any{alSym("var"), bnm}, acc),
			)
		} else {
			return xaAirH2lB3BoxArgs(alTail(args), f64Set, uid, pre, alCons(op, acc))
		}
	}
}

// Rewrite instructions of cold sink block `insts` to materialize `h.f64.box` directly before audited `call.rt` sinks.
func xaAirH2lB3RwInsts(insts any, i any, n any, f64Set any, uid any, acc any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), uid)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		isSink := alAnd(
			alEqual(op, "call.rt"),
			func() any {
				return alAnd(
					pairp(args),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
							func() any {
								return xaAirDualB3SinkP(alStr(xaAirVOpArg1(alHead(args))))
							},
						)
					},
				)
			},
		)
		if (!alTruthy(isSink)) {
			return xaAirH2lB3RwInsts(insts, alWrap((i + 1)), n, f64Set, uid, alCons(ins, acc))
		} else {
			br := xaAirH2lB3BoxArgs(alTail(args), f64Set, uid, nil, nil)
			nins := xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				alCons(alHead(args), nth(1, br)),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			acc1 := func() any { if (nth(0, br) == nil) { return acc }; return xaAppendFast(nth(0, br), acc) }()
			return xaAirH2lB3RwInsts(insts, alWrap((i + 1)), n, f64Set, nth(2, br), alCons(nins, acc1))
		}
	}
}

// Materialize `h.f64.box` immediately before each audited B3 sink use in cold block `blk` (never lifted to block entry).
func xaAirH2lB3BoxAtSink(blk any, f64Set any) any {
	if (!alTruthy(xaAirH2lB3SinkBlkP(blk))) {
		return blk
	} else {
		insts := xaAirBlkInsts(blk)
		ir := xaAirH2lB3RwInsts(insts, 0, alLen(insts), f64Set, 0, nil)
		tm := xaAirBlkTerm(blk)
		top := alStr(xaAirTermOp(tm))
		targs := xaAirTermArgs(tm)
		isTsink := alAnd(
			alEqual(top, "tailcall.rt"),
			func() any {
				return alAnd(
					pairp(targs),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")),
							func() any {
								return xaAirDualB3SinkP(alStr(xaAirVOpArg1(alHead(targs))))
							},
						)
					},
				)
			},
		)
		if (!alTruthy(isTsink)) {
			return xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				alHead(ir),
				tm,
				xaAirBlkAttrs(blk),
			)
		} else {
			br := xaAirH2lB3BoxArgs(alTail(targs), f64Set, alTail(ir), nil, nil)
			ntm := xaAirMkTerm(
				xaAirTermOp(tm),
				alCons(alHead(targs), nth(1, br)),
				xaAirTermSrc(tm),
				xaAirTermAttrs(tm),
			)
			ninsts := func() any { if (nth(0, br) == nil) { return alHead(ir) }; return xaAirListToVec(xaAppendFast(xaAirW13bVecToList(alHead(ir), 0, alLen(alHead(ir)), nil), reverse(nth(0, br)))) }()
			return xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				ninsts,
				ntm,
				xaAirBlkAttrs(blk),
			)
		}
	}
}

// True when `l.load` instruction `d` reads root `r` at an immediate offset.
func xaAirWproofLoadOfP(fi any, d any, r any) any {
	as := xaAirInstArgs(d)
	return (alEqual(alStr(xaAirInstOp(d)), "l.load") &&
		(xaListLen(as) == 3) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
		alEqual(xaAirH2lVsRoot(nth(1, as), alVecRef(fi, 3)), r))
}

// Atoms on root `r` that dominating guard success edges establish at the site before instruction `i` of block `b`:
// walking `b`'s dominator chain, every block entered only through the true edge of a guard whose witness origins
// reach the site kill-free.
func xaAirWproofGuardAtoms(fi any, lvl any, r any, c any, b any, i any, steps any, acc any) any {
	if ((!numberp(c)) || (c < 0) || (steps <= 0)) {
		return acc
	} else {
		ps := alGet(alVecRef(fi, 5), c)
		p := func() any { if (pairp(ps) && (alTail(ps) == nil)) { return alHead(ps) }; return -1 }()
		term := func() any { if (p < 0) { return nil }; return xaAirBlkTerm(alVecRef(alVecRef(fi, 1), p)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		tr := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) { return xaAirWproofEdgeTruth(targs, xaAirBlkName(alVecRef(alVecRef(fi, 1), c))) }; return nil }()
		as := func() any { if alEq(tr, true) { return xaAirWproofCondAtoms(fi, nth(0, targs), r, true) }; return nil }()
		ok := alAnd(pairp(as), func() any { return xaAirWproofOpsKfP(fi, lvl, []any{nth(0, targs)}, b, i) })
		d := alGet(alVecRef(fi, 7), c)
		return xaAirWproofGuardAtoms(
			fi,
			lvl,
			r,
			func() any { if ((c == 0) || (d == nil) || (d == c)) { return -1 }; return d }(),
			b,
			i,
			alWrap((steps - 1)),
			func() any { if alTruthy(ok) { return xaAirWproofAtomsUnion(acc, as) }; return acc }(),
		)
	}
}

// Facts `acc` plus, for each argument root of `roots` (position `j` on), its raw `shape` atom set: the W1 atoms of a
// constructor that reaches the site kill-free and the W2 guard atoms, kept when they name a struct symbol.
func xaAirWproofShapeRaw(fi any, roots any, lvl any, b any, i any, j any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		r := alHead(roots)
		oa := func() any { if stringp(r) { return xaAirWproofObjAtoms(fi, r) }; return nil }()
		w1 := func() any { if (pairp(oa) && alTruthy(xaAirWproofOpsKfP(fi, lvl, []any{[]any{alSym("var"), r}}, b, i))) { return oa }; return nil }()
		as := func() any { if stringp(r) { return xaAirWproofGuardAtoms(fi, lvl, r, b, b, i, 64, w1) }; return nil }()
		return xaAirWproofShapeRaw(
			fi,
			alTail(roots),
			lvl,
			b,
			i,
			alWrap((j + 1)),
			func() any { if stringp(xaAirWproofAtomTail(as, "w:")) { return alCons(alCons(j, alCons("shape", alCons("*", as))), acc) }; return acc }(),
		)
	}
}

// `shape` facts of `needs` (`(J . ("shape" S ATOM ...))`) whose atoms one `shape` fact of `have` at the same position
// contains, consed onto `acc`.
func xaAirWproofShapeUp(needs any, have any, acc any) any {
	if (needs == nil) {
		return acc
	} else if (alTruthy(xaAirWproofShapeP(alTail(alHead(needs)))) &&
		alTruthy(xaAirWproofHasAtomsP(alHead(needs), have))) {
		return xaAirWproofShapeUp(alTail(needs), have, alCons(alHead(needs), acc))
	} else {
		return xaAirWproofShapeUp(alTail(needs), have, acc)
	}
}

// True when a `shape` fact of `have` at the position of `nd` contains every atom of `nd`.
func xaAirWproofHasAtomsP(nd any, have any) any {
	if (have == nil) {
		return nil
	} else if (pairp(alHead(have)) &&
		alEqual(alHead(alHead(have)), alHead(nd)) &&
		alTruthy(xaAirWproofShapeP(alTail(alHead(have)))) &&
		alTruthy(xaAirWproofAtomsSubP(alTail(alTail(alTail(nd))), alTail(alTail(alTail(alHead(have))))))) {
		return true
	} else {
		return xaAirWproofHasAtomsP(nd, alTail(have))
	}
}

// True when AIR-H function `fn` loads a struct symbol constant (`h.const (sym __struct_...)`), the only functions
// whose guards can need a `shape` fact.
func xaAirWproofStructFnP(fn any) any {
	return xaAirWproofStructBlksP(xaAirFnBlocks(fn), 0)
}

// Scan of blocks `b..` for xa-air-wproof-struct-fn-p.
func xaAirWproofStructBlksP(blocks any, b any) any {
	if (b >= alLen(blocks)) {
		return nil
	} else if alTruthy(xaAirWproofStructInstsP(xaAirBlkInsts(alVecRef(blocks, b)), 0)) {
		return true
	} else {
		return xaAirWproofStructBlksP(blocks, alWrap((b + 1)))
	}
}

// Scan of instructions `i..` for a struct symbol constant.
func xaAirWproofStructInstsP(insts any, i any) any {
	if (i >= alLen(insts)) {
		return nil
	} else if alTruthy(func() any {
		x := alVecRef(insts, i)
		a := alHead(xaAirInstArgs(x))
		return alAnd(
			alEqual(alStr(xaAirInstOp(x)), "h.const"),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(a), alSym("imm-sym")),
					func() any {
						return stringEqAt(alStr(xaAirVOpArg1(a)), 0, "__struct_")
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaAirWproofStructInstsP(insts, alWrap((i + 1)))
	}
}

// Map from each function of `fns` whose struct guards test a parameter to its `shape` needs.
func xaAirWproofNeedsMap(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		ns := func() any { if alTruthy(xaAirWproofStructFnP(alHead(fns))) { return xaAirWproofShapeNeeds(alHead(fns)) }; return nil }()
		return xaAirWproofNeedsMap(
			alTail(fns),
			func() any { if (ns == nil) { return acc }; return alPut(acc, xaAirFnName(alHead(fns)), ns) }(),
		)
	}
}

// `shape` facts `(J . ("shape" S ATOM ...))` the struct guards of AIR-H function `fn` test on its parameters: per
// parameter, the atoms of every guard branch the entry reaches kill-free, when they include a struct symbol word.
func xaAirWproofShapeNeeds(fn any) any {
	return xaAirWproofNeedsPs(xaAirWproofHInfo(fn), xaAirFnParams(fn), 0, nil)
}

// Needs of the parameters `ps` (position `j` on).
func xaAirWproofNeedsPs(fi any, ps any, j any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		as := xaAirWproofTestedAtoms(fi, xaAirVParamName(alHead(ps)), 0, alLen(alVecRef(fi, 1)), nil)
		sy := xaAirWproofAtomSym(as)
		return xaAirWproofNeedsPs(
			fi,
			alTail(ps),
			alWrap((j + 1)),
			func() any { if (sy == nil) { return acc }; return alCons(alCons(j, alCons("shape", alCons(sy, as))), acc) }(),
		)
	}
}

// Struct symbol of the first `w:O:s:S` atom of `as` that names a `__struct_` symbol, else nil.
func xaAirWproofAtomSym(as any) any {
	if (as == nil) {
		return nil
	} else if (alTruthy(stringEqAt(alHead(as), 0, "w:")) && (stringFind(alHead(as), ":s:__struct_", 0) >= 0)) {
		return alSub(alHead(as), alWrap((stringFind(alHead(as), ":s:", 0) + 3)), alLen(alHead(as)))
	} else {
		return xaAirWproofAtomSym(alTail(as))
	}
}

// Atoms on root `r` of the `br` guards of blocks `c..nb-1` that the entry reaches kill-free.
func xaAirWproofTestedAtoms(fi any, r any, c any, nb any, acc any) any {
	if (c >= nb) {
		return acc
	} else {
		term := xaAirBlkTerm(alVecRef(alVecRef(fi, 1), c))
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		as := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) { return xaAirWproofCondAtoms(fi, nth(0, targs), r, nil) }; return nil }()
		return xaAirWproofTestedAtoms(
			fi,
			r,
			alWrap((c + 1)),
			nb,
			func() any { if (pairp(as) && alTruthy(xaAirWproofKfP(fi, map[any]any{}, 0, -1, c, -1))) { return xaAirWproofAtomsUnion(acc, as) }; return acc }(),
		)
	}
}

// Shared guard elision (C3), also called by hook B for `__air_lam_<name>_f64`: in an AIR-H `(wproof-body twin ...)`
// twin, every struct guard whose atoms a kill-free certified `shape` entry fact of the tested parameter contains is
// folded to its success edge; any other function and a scanned (certificate-free) definition come back unchanged.
func xaAirLWorkerDropGuards(fn any) any {
	efs := func() any { if (pairp(fn) && alEq(alHead(fn), alSym("air-fn"))) { return xaAirWproofShapeEfs(xaAirWproofTwinFacts(fn), nil) }; return nil }()
	if (efs == nil) {
		return fn
	} else {
		fi := xaAirWproofHInfo(fn)
		r := xaAirWproofFoldBlks(fi, xaAirFnParams(fn), efs, 0, nil, nil)
		if (alTail(r) == nil) {
			return fn
		} else {
			return xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirListToVec(alHead(r)),
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				xaAirFnAttrs(fn),
			)
		}
	}
}

// `shape` facts of the entry list `efs`.
func xaAirWproofShapeEfs(efs any, acc any) any {
	if (efs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(efs)) && alTruthy(xaAirWproofShapeP(alTail(alHead(efs))))) {
		return xaAirWproofShapeEfs(alTail(efs), alCons(alHead(efs), acc))
	} else {
		return xaAirWproofShapeEfs(alTail(efs), acc)
	}
}

// `(blocks . changed)` of blocks `b..` with the certified guard branches folded.
func xaAirWproofFoldBlks(fi any, ps any, efs any, b any, acc any, ch any) any {
	if (b >= alLen(alVecRef(fi, 1))) {
		return alCons(reverse(acc), ch)
	} else {
		blk := alVecRef(alVecRef(fi, 1), b)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		fold := alAnd(
			(!(term == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(term)), "br"),
					func() any {
						return alAnd(
							(xaListLen(targs) == 3),
							func() any {
								return alAnd(
									xaAirWproofFoldP(fi, ps, efs, nth(0, targs)),
									func() any {
										return xaAirWproofKfP(fi, map[any]any{}, 0, -1, b, -1)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirWproofFoldBlks(
			fi,
			ps,
			efs,
			alWrap((b + 1)),
			alCons(func() any {
				if alTruthy(fold) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirWproofDropIs(xaAirBlkInsts(blk), nth(0, targs), alVecRef(fi, 1)),
						xaAirMkTerm("jump", []any{nth(1, targs)}, xaAirTermSrc(term), xaAirTermAttrs(term)),
						xaAirBlkAttrs(blk),
					)
				} else {
					return blk
				}
			}(), acc),
			alOr(ch, func() any { return fold }),
		)
	}
}

// Instructions `insts` without the `h.is` that defines the folded condition `c-op` when nothing else of `blocks` uses
// it (H2L lowers an `h.is` value to branches that the AIR-L cleanup would otherwise keep alive).
func xaAirWproofDropIs(insts any, cOp any, blocks any) any {
	c := func() any { if alEq(xaAirVOpTag(cOp), alSym("var")) { return xaAirVOpArg1(cOp) }; return nil }()
	k := func() any { if (c == nil) { return -1 }; return xaAirWproofDstIdx(insts, 0, c) }()
	if ((k < 0) ||
		(!(alEqual(alStr(xaAirInstOp(alVecRef(insts, k))), "h.is"))) ||
		(xaAirWproofVarUses(blocks, 0, c, 0) > 1)) {
		return insts
	} else {
		return xaAirListToVec(xaAirWproofVecDrop(insts, k, 0, nil))
	}
}

// Elements of `v` from `i` without index `k`, as a list.
func xaAirWproofVecDrop(v any, k any, i any, acc any) any {
	if (i >= alLen(v)) {
		return reverse(acc)
	} else if (i == k) {
		return xaAirWproofVecDrop(v, k, alWrap((i + 1)), acc)
	} else {
		return xaAirWproofVecDrop(v, k, alWrap((i + 1)), alCons(alVecRef(v, i), acc))
	}
}

// Number of operand occurrences of variable `c` in the instructions and terminators of blocks `b..` (from `n`).
func xaAirWproofVarUses(blocks any, b any, c any, n any) any {
	if (b >= alLen(blocks)) {
		return n
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		ts := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		return xaAirWproofVarUses(
			blocks,
			alWrap((b + 1)),
			c,
			xaAirWproofTreeUses(
				[]any{ts, xaAirWproofTriplesInsts(xaAirBlkInsts(blk), 0, nil)},
				c,
				100000,
				n,
			),
		)
	}
}

// Occurrences of the operand `(var c)` in the tree worklist `stk` (at most `k` nodes), added to `n`.
func xaAirWproofTreeUses(stk any, c any, k any, n any) any {
	if ((stk == nil) || (k <= 0)) {
		return n
	} else if (pairp(alHead(stk)) &&
		alEq(alHead(alHead(stk)), alSym("var")) &&
		pairp(alTail(alHead(stk))) &&
		alEqual(nth(1, alHead(stk)), c)) {
		return xaAirWproofTreeUses(alTail(stk), c, alWrap((k - 1)), alWrap((n + 1)))
	} else if pairp(alHead(stk)) {
		return xaAirWproofTreeUses(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			c,
			alWrap((k - 1)),
			n,
		)
	} else {
		return xaAirWproofTreeUses(alTail(stk), c, alWrap((k - 1)), n)
	}
}

// True when condition `c-op` tests atoms of one entry parameter that its `shape` fact of `efs` contains.
func xaAirWproofFoldP(fi any, ps any, efs any, cOp any) any {
	if (efs == nil) {
		return nil
	} else if alTruthy(func() any {
		j := alHead(alHead(efs))
		as := func() any { if (j < xaListLen(ps)) { return xaAirWproofCondAtoms(fi, cOp, xaAirVParamName(nth(j, ps)), nil) }; return nil }()
		return alAnd(
			pairp(as),
			func() any {
				return xaAirWproofAtomsSubP(as, alTail(alTail(alTail(alHead(efs)))))
			},
		)
	}()) {
		return true
	} else {
		return xaAirWproofFoldP(fi, ps, alTail(efs), cOp)
	}
}

// True when the AST worklist `stk` holds both a length read (`len`, `vec-len`, `*-vec-len`) and a W1/W2 source
// (`=`, `*-vec-make`), the shape of every site the certifier can accept.
func xaAirWproofAstScan(stk any, l any, w any, steps any) any {
	if (alTruthy(l) && alTruthy(w)) {
		return true
	} else if ((stk == nil) || (steps <= 0)) {
		return nil
	} else if pairp(alHead(stk)) {
		return xaAirWproofAstScan(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			l,
			w,
			alWrap((steps - 1)),
		)
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		s := alStr(alHead(stk))
		return xaAirWproofAstScan(
			alTail(stk),
			alOr(
				l,
				func() any {
					return alOr(
						alEqual(s, "len"),
						func() any {
							return alOr(alEqual(s, "vec-len"), func() any { return xaAirWproofEndsP(s, "-vec-len") })
						},
					)
				},
			),
			alOr(
				w,
				func() any {
					return alOr(alEqual(s, "="), func() any { return xaAirWproofEndsP(s, "-vec-make") })
				},
			),
			alWrap((steps - 1)),
		)
	} else {
		return xaAirWproofAstScan(alTail(stk), l, w, alWrap((steps - 1)))
	}
}

// True when the AST worklist `stk` calls a struct constructor (a `make-*` symbol), the W1 source of a `shape` fact.
func xaAirWproofAstMkP(stk any, steps any) any {
	if ((stk == nil) || (steps <= 0)) {
		return nil
	} else if pairp(alHead(stk)) {
		return xaAirWproofAstMkP(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			alWrap((steps - 1)),
		)
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(stringEqAt(alStr(alHead(stk)), 0, "make-"))) {
		return true
	} else {
		return xaAirWproofAstMkP(alTail(stk), alWrap((steps - 1)))
	}
}

// True when string `s` ends with `sfx`.
func xaAirWproofEndsP(s any, sfx any) any {
	return alAnd(
		(alLen(s) >= alLen(sfx)),
		func() any {
			return stringEqAt(s, alWrap((alLen(s) - alLen(sfx))), sfx)
		},
	)
}

// True when some definition named in `names` has a body the scan accepts, or calls a struct constructor (`make-*`,
// a `shape` W1 source).
func xaAirWproofAstDefsP(names any, funs any) any {
	if (names == nil) {
		return nil
	} else {
		h := xaSbGet(alHead(names), funs)
		if (pairp(h) &&
			pairp(alTail(h)) &&
			(alTruthy(xaAirWproofAstScan([]any{nth(3, alTail(h))}, nil, nil, 200000)) ||
				alTruthy(xaAirWproofAstMkP([]any{nth(3, alTail(h))}, 200000)))) {
			return true
		} else {
			return xaAirWproofAstDefsP(alTail(names), funs)
		}
	}
}

// Sound over-approximation of "may carry W13-C proposals" that keeps certificate-blind chunk-local workers off: an
// `-O2` module (twins are `loop-opt` kernels only) with an inter-procedural `bcetbl`, or a definition that both reads
// a length and compares or constructs one. A false answer can only lose the optimization, never fold a guard.
func xaAirWproofModuleProposalsP(cmod any) any {
	return alAnd(
		xaCmodO2P(cmod),
		func() any {
			return alOr(
				(!(xaLintblBce(xaCmodLintbl(cmod)) == nil)),
				func() any {
					return xaAirWproofAstDefsP(xaCmodXcmfunord(cmod), xaCmodXcmfuns(cmod))
				},
			)
		},
	)
}

// In-place `!map` predecessor accumulator matching `xa-air-v-add-preds` semantics with zero HAMT node copies.
// !unique: predsM: !map, -> !map
func xaAirOptAddPredsU(b int64, succs any, predsM map[any]any) map[any]any {
	if (succs == nil) {
		return predsM
	} else {
		s := alHead(succs)
		return xaAirOptAddPredsU(b, alTail(succs), alPut(predsM, s, alCons(b, alGet(predsM, s))))
	}
}

// In-place `!map` incoming-edge accumulator matching `xa-air-v-add-in-edges` semantics with zero HAMT node copies.
// !unique: inEdgesM: !map, -> !map
func xaAirOptAddInEdgesU(b int64, edges any, inEdgesM map[any]any) map[any]any {
	if (edges == nil) {
		return inEdgesM
	} else {
		e := alHead(edges)
		s := alHead(e)
		return xaAirOptAddInEdgesU(
			b,
			alTail(edges),
			alPut(inEdgesM, s, alCons(alCons(b, alTail(e)), alGet(inEdgesM, s))),
		)
	}
}

// True when any candidate in `cand-map` has >= 2 return values (the only case `xa-air-opt-h-inline-post-slot-facts`
// queries `fn-fix-m`).
func xaAirOptHMvCandsP(ks any, candMap any) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(func() any {
		fn := alGet(candMap, alHead(ks))
		return ((!(fn == nil)) && pairp(alTail(xaAirFnRets(fn))))
	}()) {
		return true
	} else {
		return xaAirOptHMvCandsP(alTail(ks), candMap)
	}
}

// Filters `funcs` to multi-return functions (`nrets >= 2`); tailcalls match return arity so 1-return functions never
// affect multi-return slot fixpoint results.
func xaAirOptHFilterMvFns(funcs any, acc any) any {
	if (funcs == nil) {
		return reverse(acc)
	} else {
		fn := alHead(funcs)
		return xaAirOptHFilterMvFns(
			alTail(funcs),
			func() any { if pairp(alTail(xaAirFnRets(fn))) { return alCons(fn, acc) }; return acc }(),
		)
	}
}

// Populates dense predecessor vector `pv` from `preds-m` over `0..nb-1`.
// local
// !unique: pv: !vec, -> !vec
func xaAirOptIdomPvLoop(predsM any, b int64, nb int64, pv []any) []any {
	if (b >= nb) {
		return pv
	} else {
		return xaAirOptIdomPvLoop(predsM, alWrap((b + 1)), nb, vecSet(pv, b, alGet(predsM, b)))
	}
}

// Single-function `!i64-vec` CHK dominator pass (state-machine arms keep `idv` uniquely owned without borrows).
// Modes: `0` intersect, `1` merge remaining preds, `2` find first processed pred, `3` next RPO block (single-pred fast path).
// local
// !unique: idv: !i64-vec, -> !i64-vec
func xaAirOptIdomDStep(mode int64, rpo any, pv []any, nb int64, b int64, ps any, cur int64, f1 int64, f2 int64, idv []int64, rnv []int64) []int64 {
	if (mode == 0) {
		if (f1 == f2) {
			return xaAirOptIdomDStep(1, rpo, pv, nb, b, ps, f1, 0, 0, idv, rnv)
		} else if (alVecRef(rnv, f1) > alVecRef(rnv, f2)) {
			return xaAirOptIdomDStep(0, rpo, pv, nb, b, ps, cur, alVecRef(idv, f1), f2, idv, rnv)
		} else {
			return xaAirOptIdomDStep(0, rpo, pv, nb, b, ps, cur, f1, alVecRef(idv, f2), idv, rnv)
		}
	} else if (mode == 1) {
		if (ps == nil) {
			if (alVecRef(idv, b) == cur) {
				return xaAirOptIdomDStep(3, rpo, pv, nb, 0, nil, 0, 0, 0, idv, rnv)
			} else {
				return xaAirOptIdomDStep(
					3,
					rpo,
					pv,
					nb,
					0,
					nil,
					0,
					0,
					0,
					i64VecSet(i64VecSet(idv, b, cur), nb, 1),
					rnv,
				)
			}
		} else {
			p := alHead(ps)
			if (alVecRef(idv, p) < 0) {
				return xaAirOptIdomDStep(1, rpo, pv, nb, b, alTail(ps), cur, 0, 0, idv, rnv)
			} else {
				return xaAirOptIdomDStep(0, rpo, pv, nb, b, alTail(ps), cur, p, cur, idv, rnv)
			}
		}
	} else if (mode == 2) {
		if (ps == nil) {
			return xaAirOptIdomDStep(3, rpo, pv, nb, 0, nil, 0, 0, 0, idv, rnv)
		} else if (alVecRef(idv, alHead(ps)) >= 0) {
			return xaAirOptIdomDStep(1, rpo, pv, nb, b, alTail(ps), alHead(ps), 0, 0, idv, rnv)
		} else {
			return xaAirOptIdomDStep(2, rpo, pv, nb, b, alTail(ps), 0, 0, 0, idv, rnv)
		}
	} else if (rpo == nil) {
		return idv
	} else {
		nb0 := alHead(rpo)
		ps0 := func() any { if (nb0 == 0) { return nil }; return alVecRef(pv, nb0) }()
		if (ps0 == nil) {
			return xaAirOptIdomDStep(3, alTail(rpo), pv, nb, 0, nil, 0, 0, 0, idv, rnv)
		} else if (alTail(ps0) == nil) {
			p0 := alHead(ps0)
			if ((alVecRef(idv, p0) < 0) || (alVecRef(idv, nb0) == p0)) {
				return xaAirOptIdomDStep(3, alTail(rpo), pv, nb, 0, nil, 0, 0, 0, idv, rnv)
			} else {
				return xaAirOptIdomDStep(
					3,
					alTail(rpo),
					pv,
					nb,
					0,
					nil,
					0,
					0,
					0,
					i64VecSet(i64VecSet(idv, nb0, p0), nb, 1),
					rnv,
				)
			}
		} else {
			return xaAirOptIdomDStep(2, alTail(rpo), pv, nb, nb0, ps0, 0, 0, 0, idv, rnv)
		}
	}
}

// Converges dense CHK dominators in place over `idv[0..nb)` (slot `nb` is the per-sweep changed flag).
// local
// !unique: idv: !i64-vec, -> !i64-vec
func xaAirOptIdomDFix(rpo any, pv []any, nb int64, idv []int64, rnv []int64) []int64 {
	var v1 []int64 = xaAirOptIdomDStep(3, rpo, pv, nb, 0, nil, 0, 0, 0, i64VecSet(idv, nb, 0), rnv) // !unique
	if (alVecRef(v1, nb) == 0) {
		return v1
	} else {
		return xaAirOptIdomDFix(rpo, pv, nb, v1, rnv)
	}
}

// Materializes converged dense `idv` into a `!map` (`b -> idom(b)`) once at the end of dominator computation.
// local
// !unique: m: !map, -> !map
func xaAirOptIdomDTomap(rpo any, idv any, m map[any]any) map[any]any {
	if (rpo == nil) {
		return m
	} else {
		b := alHead(rpo)
		d := alVecRef(idv, b)
		return xaAirOptIdomDTomap(
			alTail(rpo),
			idv,
			func() any { if (d >= 0) { return alPut(m, b, d) }; return m }(),
		)
	}
}

// Computes the exact Cooper-Harvey-Kennedy immediate-dominator map using dense `!i64-vec` tables for `nb <= dense-cap`.
// !unique: -> !map
func xaAirOptIdomDense(rpo any, predsM any, nb int64, rnv any) map[any]any {
	if (rpo == nil) {
		return map[any]any{}
	} else if ((alTail(rpo) == nil) && (alHead(rpo) == 0)) {
		return alNarrow[map[any]any](alPut(map[any]any{}, 0, 0))
	} else {
		pv := xaAirOptIdomPvLoop(predsM, 0, nb, xaAirMkVecFill(nb, nil))
		var idv []int64 = xaAirOptIdomDFix(rpo, pv, nb, i64VecSet(i64VecMake(alWrap((nb + 1)), -1), 0, 0), rnv) // !unique
		return xaAirOptIdomDTomap(rpo, idv, map[any]any{})
	}
}

// True when every successor in `ss` has strictly greater RPO rank than `ru`.
// local
func xaAirWproofDagSuccsP(ss any, ru int64, rnv []int64) bool {
	if (ss == nil) {
		return true
	} else if (alVecRef(rnv, alHead(ss)) <= ru) {
		return nil
	} else {
		return xaAirWproofDagSuccsP(alTail(ss), ru, rnv)
	}
}

// True when the reachable subgraph of `sm` is a DAG under RPO rank vector `rnv`.
func xaAirWproofDagP(sm []any, rnv []int64, b int64, nb int64) bool {
	if (b >= nb) {
		return true
	} else {
		ru := alVecRef(rnv, b)
		if ((ru >= 0) && (!(alTruthy(xaAirWproofDagSuccsP(alVecRef(sm, b), ru, rnv))))) {
			return nil
		} else {
			return xaAirWproofDagP(sm, rnv, alWrap((b + 1)), nb)
		}
	}
}

// Analysis record of an AIR-H function with optional RPO and dominators plus slot 11 DAG RPO rank vector.
func xaAirWproofHInfoOpts(fn any, needRpo any, needIdom any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	valtbl := xaAirFnValtbl(fn)
	subst := xaAirWproofSubstOf(fn)
	lenof := xaAirWproofScanLenofBlks(blocks, 0, nb, valtbl, subst, map[any]any{})
	blkidx := xaAirFnBlkidx(fn)
	if (nb > xaAirOptDenseCap()) {
		cr := xaAirOptBlksCfgRpo(blocks, blkidx)
		preds := nth(2, nth(0, cr))
		return []any{
			fn,
			blocks,
			valtbl,
			subst,
			lenof,
			preds,
			nth(1, cr),
			nth(3, cr),
			-1,
			map[any]any{},
			xaAirWproofSuccsV(preds, 0, nb, xaAirMkVecFill(nb, nil)),
			nil,
		}
	} else {
		hasHnd := xaAirOptHasHandlerP(blocks, 0, nb)
		sp := xaAirOptPriLoop(blocks, alWrap((nb - 1)), blkidx, hasHnd, nil, map[any]any{})
		preds := alTail(sp)
		sm := alHead(sp)
		rpo := xaAirOptRpoDense(blocks, blkidx, hasHnd, sm)
		rnv := xaAirOptRpoRank(rpo, nb)
		idom := func() any { if alTruthy(needIdom) { return xaAirOptIdomDense(rpo, preds, nb, rnv) }; return nil }()
		dagRnv := func() any { if alTruthy(xaAirWproofDagP(sm, rnv, 0, nb)) { return rnv }; return nil }()
		return []any{
			fn,
			blocks,
			valtbl,
			subst,
			lenof,
			preds,
			func() any { if alTruthy(needRpo) { return rpo }; return nil }(),
			idom,
			-1,
			map[any]any{},
			sm,
			dagRnv,
		}
	}
}

// Collect `!map` of function names that load a `__struct_*` constant.
// !unique: acc: !map, -> !map
func xaAirWproofStructSet(fns any, acc map[any]any) map[any]any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		return xaAirWproofStructSet(
			alTail(fns),
			func() any { if alTruthy(xaAirWproofStructFnP(fn)) { return alPut(acc, xaAirFnName(fn), true) }; return acc }(),
		)
	}
}

// Role bitmask over `insts[i..n)`: bit 1 call to `names`, bit 2 len-src, bit 4 shape-src, bit 8 call to `sfs-m`/clo.
// local
func xaAirWproofRoleInsts(insts any, i int64, n int64, names any, sfsM any, hasSt any, mask int64) int64 {
	if ((i >= n) || (mask == func() any { if alTruthy(hasSt) { return 15 }; return 3 }())) {
		return mask
	} else {
		ins := alVecRef(insts, i)
		isv := vecp(ins)
		op0 := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		c0 := func() any { if (alLen(op) > 0) { return alAt(op, 0) }; return 0 }()
		if (c0 == 99) {
			args := func() any { if alTruthy(isv) { return alVecRef(ins, 3) }; return xaAirInstArgs(ins) }()
			isDir := (alEqual(op, "call") || alEqual(op, "call.u"))
			isClo := ((!alTruthy(isDir)) && alEqual(op, "call.clo"))
			cn := func() any { if alTruthy(isDir) { return xaAirVCalleeName(args) }; return nil }()
			m1 := func() any { if ((!((mask & 1) == 0)) || alTruthy(isClo) || (stringp(cn) && alTruthy(xaSbHasP(cn, names)))) { return (mask | 1) }; return mask }()
			m2 := func() any {
				if (((m1 & 2) == 0) &&
					(!alTruthy(isDir)) &&
					(!alTruthy(isClo)) &&
					alEqual(op, "call.rt") &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
					alTruthy(xaAirWproofMakeRtP(alStr(xaAirVOpArg1(alHead(args)))))) {
					return (m1 | 2)
				} else {
					return m1
				}
			}()
			m4 := func() any { if (alTruthy(hasSt) && ((m2 & 8) == 0) && (alTruthy(isClo) || (stringp(cn) && alHas(sfsM, cn)))) { return (m2 | 8) }; return m2 }()
			return xaAirWproofRoleInsts(insts, alWrap((i + 1)), n, names, sfsM, hasSt, m4)
		} else if (c0 == 104) {
			m2 := func() any { if (((mask & 2) == 0) && (alEqual(op, "h.num.eq") || alEqual(op, "h.vec.new"))) { return (mask | 2) }; return mask }()
			m3 := func() any {
				if (alTruthy(hasSt) &&
					((m2 & 4) == 0) &&
					(alEqual(op, "h.is") ||
						alEqual(op, "h.fx.eq") ||
						alEqual(op, "h.eq") ||
						alEqual(op, "h.vec.new"))) {
					return (m2 | 4)
				} else {
					return m2
				}
			}()
			return xaAirWproofRoleInsts(insts, alWrap((i + 1)), n, names, sfsM, hasSt, m3)
		} else if (alTruthy(hasSt) &&
			(c0 == 108) &&
			((mask & 4) == 0) &&
			(alEqual(op, "l.tag") || alEqual(op, "l.eq"))) {
			return xaAirWproofRoleInsts(insts, alWrap((i + 1)), n, names, sfsM, hasSt, (mask | 4))
		} else {
			return xaAirWproofRoleInsts(insts, alWrap((i + 1)), n, names, sfsM, hasSt, mask)
		}
	}
}

// Role bitmask over blocks `b..nb-1` for Stage-A selective finalization.
// local
func xaAirWproofRoleBlks(blocks any, b int64, nb int64, names any, sfsM any, hasSt any, mask int64) int64 {
	if ((b >= nb) || (mask == func() any { if alTruthy(hasSt) { return 15 }; return 3 }())) {
		return mask
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		top := func() any {
			if (term == nil) {
				return ""
			} else {
				o := xaAirTermOp(term)
				if stringp(o) {
					return o
				} else {
					return alStr(o)
				}
			}
		}()
		isDir := (alEqual(top, "tailcall") || alEqual(top, "tailcall.u"))
		cn := func() any { if alTruthy(isDir) { return xaAirVCalleeName(xaAirTermArgs(term)) }; return nil }()
		isClo := alEqual(top, "tailcall.clo")
		m0 := func() any { if ((!((mask & 1) == 0)) || alTruthy(isClo) || (stringp(cn) && alTruthy(xaSbHasP(cn, names)))) { return (mask | 1) }; return mask }()
		m1 := func() any { if (alTruthy(hasSt) && ((m0 & 8) == 0) && (alTruthy(isClo) || (stringp(cn) && alHas(sfsM, cn)))) { return (m0 | 8) }; return m0 }()
		insts := xaAirBlkInsts(blk)
		return xaAirWproofRoleBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			names,
			sfsM,
			hasSt,
			xaAirWproofRoleInsts(insts, 0, alLen(insts), names, sfsM, hasSt, m1),
		)
	}
}

// Partition `fns` into `(list stage-a-fns wcaller-names sfunc-names)` for Stage-A selective wproof finalization.
func xaAirWproofStageASplit(fns any, names any, sfsM any, hasSt any, stg any, wcs any, sfs any) any {
	if (fns == nil) {
		return []any{reverse(stg), reverse(wcs), reverse(sfs)}
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		blks := xaAirFnBlocks(fn)
		role := xaAirWproofRoleBlks(blks, 0, alLen(blks), names, sfsM, hasSt, 0)
		isWc := (((!((role & 1) == 0)) && (!((role & 2) == 0))) ||
			((!((role & 8) == 0)) && (!((role & 4) == 0))))
		isSf := alAnd(hasSt, func() any { return alHas(sfsM, nm) })
		return xaAirWproofStageASplit(
			alTail(fns),
			names,
			sfsM,
			hasSt,
			func() any { if (alTruthy(isWc) || alTruthy(isSf)) { return alCons(fn, stg) }; return stg }(),
			func() any { if alTruthy(isWc) { return alCons(nm, wcs) }; return wcs }(),
			func() any { if alTruthy(isSf) { return alCons(nm, sfs) }; return sfs }(),
		)
	}
}

// True when `insts[i..)` holds a direct `call` or a `call.clo` that AIR-H opt may devirtualize into `call`.
// local
func xaAirWproofHasCallOrCloP(insts any, i int64) bool {
	if (i >= alLen(insts)) {
		return nil
	} else {
		o0 := xaAirInstOp(alVecRef(insts, i))
		o := func() any { if stringp(o0) { return o0 }; return alStr(o0) }()
		if (alEqual(o, "call") || alEqual(o, "call.clo")) {
			return true
		} else {
			return xaAirWproofHasCallOrCloP(insts, alWrap((i + 1)))
		}
	}
}

// True when `blocks[b..)` holds a `loop-header`, a direct `call`, or a devirtualizable `call.clo`.
func xaAirWproofHasLoopOrCloP(blocks any, b int64) bool {
	if (b >= alLen(blocks)) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "loop-header")) {
		return true
	} else if alTruthy(xaAirWproofHasCallOrCloP(xaAirBlkInsts(alVecRef(blocks, b)), 0)) {
		return true
	} else {
		return xaAirWproofHasLoopOrCloP(blocks, alWrap((b + 1)))
	}
}

// Map functions of `fns` by name into `!map` `acc`.
// !unique: acc: !map, -> !map
func xaAirWproofFnMapU(fns any, acc map[any]any) map[any]any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirWproofFnMapU(alTail(fns), alPut(acc, xaAirFnName(alHead(fns)), alHead(fns)))
	}
}

// Add functions of `fns` by name into persistent map `acc`.
func xaAirWproofFnMapAdd(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirWproofFnMapAdd(alTail(fns), alPut(acc, xaAirFnName(alHead(fns)), alHead(fns)))
	}
}

// Collect functions named in `ks` from `fm` that are not yet in `fin-m`, have a free twin name in `fm`, and may satisfy `loop-kernel-p`.
func xaAirWproofPickCands(ks any, fm any, finM any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		fn := func() any { if (alHas(finM, k) || alHas(fm, xaAirWproofTwinName(k))) { return nil }; return alGet(fm, k) }()
		return xaAirWproofPickCands(
			alTail(ks),
			fm,
			finM,
			func() any {
				if ((!(fn == nil)) &&
					alTruthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")) &&
					alTruthy(xaAirWproofHasLoopOrCloP(xaAirFnBlocks(fn), 0))) {
					return alCons(fn, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Drop keys of `ks` whose twin name is already taken in module map `fm0`.
func xaAirWproofFreeKeys(ks any, fm0 any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xaAirWproofFreeKeys(
			alTail(ks),
			fm0,
			func() any { if alHas(fm0, xaAirWproofTwinName(alHead(ks))) { return acc }; return alCons(alHead(ks), acc) }(),
		)
	}
}

// Replace every function in `fns` whose name appears in `fin-m` with its finalized record, preserving order.
func xaAirWproofMergeFinal(fns any, finM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		hit := alGet(finM, xaAirFnName(fn))
		return xaAirWproofMergeFinal(
			alTail(fns),
			finM,
			alCons(func() any { if (hit == nil) { return fn }; return hit }(), acc),
		)
	}
}

// Collect functions in `fns` not yet finalized in `fin-m`, preserving order.
func xaAirWproofUnfinalized(fns any, finM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		return xaAirWproofUnfinalized(
			alTail(fns),
			finM,
			func() any { if alHas(finM, xaAirFnName(fn)) { return acc }; return alCons(fn, acc) }(),
		)
	}
}

// Look up each name in `ks` inside `fin-m`, preserving order.
func xaAirWproofLookupFns(ks any, finM any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		fn := alGet(finM, alHead(ks))
		return xaAirWproofLookupFns(
			alTail(ks),
			finM,
			func() any { if (fn == nil) { return acc }; return alCons(fn, acc) }(),
		)
	}
}

// Extend cached site list `sl-m` (caller -> t) with any twin in `tw` not yet analyzed, returning list `sl`.
func xaAirWproofSlAddTwins(ks any, fm any, nm any, slM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if alHas(slM, k) {
			return xaAirWproofSlAddTwins(alTail(ks), fm, nm, slM, acc)
		} else {
			fn := alGet(fm, k)
			return xaAirWproofSlAddTwins(
				alTail(ks),
				fm,
				nm,
				alPut(slM, k, true),
				func() any { if (fn == nil) { return acc }; return alCons(alCons(k, xaAirWproofFnSites(fn, fm, nm)), acc) }(),
			)
		}
	}
}

// Build `(name -> t)` set of callers already present in site list `sl`.
// !unique: m: !map, -> !map
func xaAirWproofSlKeys(sl any, m map[any]any) map[any]any {
	if (sl == nil) {
		return m
	} else {
		return xaAirWproofSlKeys(alTail(sl), alPut(m, alHead(alHead(sl)), true))
	}
}

// Distribute `fns` across `nw` load-balanced buckets weighted by block count using uniquely owned `!i64-vec` / `!vec`;
// `i < nw` scans for the lightest bucket `bi` with weight `bv`, `i = nw` assigns `(car fns)` to `bi` and advances.
// local
// !unique: loads: !i64-vec, bkts: !vec
func xaAirWproofLptPack(fns any, nw int64, i int64, bi int64, bv int64, dk any, loads []int64, bkts []any) any {
	if (fns == nil) {
		return xaAirWproofLptWrap(bkts, 0, nw, dk, nil)
	} else if (i < nw) {
		v := alVecRef(loads, i)
		if (v < bv) {
			return xaAirWproofLptPack(fns, nw, alWrap((i + 1)), i, v, dk, loads, bkts)
		} else {
			return xaAirWproofLptPack(fns, nw, alWrap((i + 1)), bi, bv, dk, loads, bkts)
		}
	} else {
		fn := alHead(fns)
		w := alWrap((alLen(xaAirFnBlocks(fn)) + 1))
		var loads1 []int64 = i64VecSet(loads, bi, alWrap((alVecRef(loads, bi) + w))) // !unique
		var bkts1 []any = vecSet(bkts, bi, alCons(fn, alVecRef(bkts, bi))) // !unique
		rest := alTail(fns)
		if (rest == nil) {
			return xaAirWproofLptWrap(bkts1, 0, nw, dk, nil)
		} else {
			return xaAirWproofLptPack(rest, nw, 1, 0, alVecRef(loads1, 0), dk, loads1, bkts1)
		}
	}
}

// Wrap non-empty LPT buckets `bkts[i..nw)` into a task vector of `(fns . dk)` pairs.
// local
func xaAirWproofLptWrap(bkts any, i int64, nw int64, dk any, acc any) any {
	if (i >= nw) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := alVecRef(bkts, i)
		return xaAirWproofLptWrap(
			bkts,
			alWrap((i + 1)),
			nw,
			dk,
			func() any { if (b == nil) { return acc }; return alCons(alCons(b, dk), acc) }(),
		)
	}
}

// Insert finalized function lists from worker result vector `res[i..n)` into map `acc`.
// local
func xaAirWproofMergeMapRes(res any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirWproofMergeMapRes(res, alWrap((i + 1)), n, xaAirWproofFnMapAdd(alVecRef(res, i), acc))
	}
}

// Finalize `fns` in parallel using up to 16 load-balanced buckets and merge results into `acc` (unordered map insert).
func xaAirWproofFinalHMap(fns any, dk any, acc any) any {
	n := xaListLen(fns)
	if (n < 24) {
		return xaAirWproofFnMapAdd(xaAirWproofFinalLoop(fns, dk, nil), acc)
	} else {
		nw := func() any { if (n >= 128) { return 16 }; return 8 }()
		tasks := xaAirWproofLptPack(
			fns,
			nw,
			1,
			0,
			0,
			dk,
			i64VecMake(nw, 0),
			func() any { if (nw == 16) { return []any{nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil} }; return []any{nil, nil, nil, nil, nil, nil, nil, nil} }(),
		)
		res := pmapVec(xaAirWproofFinalChunk, tasks)
		return xaAirWproofMergeMapRes(res, 0, alLen(res), acc)
	}
}

// Collect twin names in `ks` absent from `sfs-m` whose entry facts in `tw` carry a `shape` fact (W3-propagated shape twins).
// local
// !unique: acc: !map, -> !map
func xaAirWproofTwExtraShape(ks any, tw any, sfsM any, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaAirWproofTwExtraShape(
			alTail(ks),
			tw,
			sfsM,
			func() any { if ((!(alHas(sfsM, k))) && alTruthy(xaAirWproofAnyShapeP(alGet(tw, k)))) { return alPut(acc, k, true) }; return acc }(),
		)
	}
}

// Append site lists for finalized callers in `fns` not yet in `sl-m` that witness a shape fact for a W3 non-`sfs-m` twin in `tsh`.
// local
func xaAirWproofSlAddShLoop(fns any, fm any, nm any, tsh any, slM any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		k := xaAirFnName(fn)
		if alHas(slM, k) {
			return xaAirWproofSlAddShLoop(alTail(fns), fm, nm, tsh, slM, acc)
		} else {
			blks := xaAirFnBlocks(fn)
			role := xaAirWproofRoleBlks(blks, 0, alLen(blks), fm, tsh, true, 0)
			return xaAirWproofSlAddShLoop(
				alTail(fns),
				fm,
				nm,
				tsh,
				slM,
				func() any { if ((!((role & 4) == 0)) && (!((role & 8) == 0))) { return alCons(alCons(k, xaAirWproofFnSites(fn, fm, nm)), acc) }; return acc }(),
			)
		}
	}
}

// Extend `sl` with any non-`wcs` shape-witness callers of W3 twins that gained a `shape` entry fact without being in `sfs-m`.
func xaAirWproofSlAddExtraShape(fns any, fm any, nm any, tw any, sfsM any, sl any) any {
	tsh := xaAirWproofTwExtraShape(mapKeys(tw), tw, sfsM, map[any]any{})
	if (alLen(tsh) == 0) {
		return sl
	} else {
		return xaAirWproofSlAddShLoop(fns, fm, nm, tsh, xaAirWproofSlKeys(sl, map[any]any{}), sl)
	}
}

// True when SSA name `nm` starts with `"l_"` (may collide with H2L fresh names).
// local
func xaAirH2lLPfxP(nm any) bool {
	return (stringp(nm) && (alLen(nm) >= 2) && (alAt(nm, 0) == 108) && (alAt(nm, 1) == 95))
}

// True when any destination in `dsts` starts with `"l_"`.
// local
func xaAirH2lDstsLPfxP(dsts any) bool {
	if (dsts == nil) {
		return nil
	} else if alTruthy(xaAirH2lLPfxP(alHead(alHead(dsts)))) {
		return true
	} else {
		return xaAirH2lDstsLPfxP(alTail(dsts))
	}
}

// Fused in-place `!map` H2L metadata seeder over `blocks[0..nb)` (plus `fparams`): populates `subst` and `localf`
// via `!map` with zero HAMT spine copies and tracks `has-f64` (bit 1), `has-claim` (bit 2), and `has-l-pfx` (bit 4).
// !unique: subst: !map, localf: !map
func xaAirH2lSeedBlksU(blocks any, b int64, nb int64, bparams any, insts any, i int64, ni int64, subst map[any]any, kindMap any, sites any, localf map[any]any, flags int64, dataMap any) any {
	if pairp(bparams) {
		p := alHead(bparams)
		pn := alHead(p)
		pf := nth(2, p)
		pk := xaAirH2lExtractFactKind(pf)
		f1 := func() any { if (((flags & 1) == 0) && alEqual(pk, "f64")) { return (flags | 1) }; return flags }()
		f2 := func() any { if (((f1 & 2) == 0) && pairp(pf) && alTruthy(xaAirWproofFactsClaimP(pf))) { return (f1 | 2) }; return f1 }()
		f3 := func() any { if (((f2 & 4) == 0) && alTruthy(xaAirH2lLPfxP(pn))) { return (f2 | 4) }; return f2 }()
		return xaAirH2lSeedBlksU(
			blocks,
			b,
			nb,
			alTail(bparams),
			insts,
			i,
			ni,
			subst,
			func() any { if (pk == nil) { return kindMap }; return alPut(kindMap, pn, pk) }(),
			sites,
			localf,
			f3,
			dataMap,
		)
	} else if (i < ni) {
		ins := alVecRef(insts, i)
		isv := vecp(ins)
		dsts := func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }()
		facts := func() any { if alTruthy(isv) { return alVecRef(ins, 4) }; return xaAirInstFacts(ins) }()
		f0 := func() any { if (((flags & 2) == 0) && pairp(facts) && alTruthy(xaAirWproofFactsClaimP(facts))) { return (flags | 2) }; return flags }()
		if ((dsts == nil) || (!(alTail(dsts) == nil))) {
			fl := func() any { if (pairp(dsts) && ((f0 & 4) == 0) && alTruthy(xaAirH2lDstsLPfxP(dsts))) { return (f0 | 4) }; return f0 }()
			return xaAirH2lSeedBlksU(
				blocks,
				b,
				nb,
				nil,
				insts,
				alWrap((i + 1)),
				ni,
				subst,
				kindMap,
				sites,
				localf,
				fl,
				dataMap,
			)
		} else {
			dnm := alHead(alHead(dsts))
			op0 := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			args := func() any { if alTruthy(isv) { return alVecRef(ins, 3) }; return xaAirInstArgs(ins) }()
			var ns map[any]any = func() any {
				if (alEqual(op, "h.refine") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
					if alTruthy(xaAirH2lRefineNarrowsP(args, kindMap)) {
						return subst
					} else {
						return alPut(subst, dnm, xaAirVOpArg1(alHead(args)))
					}
				} else if (alEqual(op, "h.check") && pairp(alTail(args)) && alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
					return alPut(subst, dnm, xaAirVOpArg1(nth(1, args)))
				} else {
					return subst
				}
			}() // !unique
			ik := xaAirH2lInstKind(op, args, facts, kindMap, dataMap)
			nkm := func() any { if (ik == nil) { return kindMap }; return alPut(kindMap, dnm, ik) }()
			isUnb := alEqual(op, "h.f64.unbox")
			var nl map[any]any = func() any { if alTruthy(isUnb) { return alPut(localf, dnm, alWrap((b - 1))) }; return localf }() // !unique
			isFs := xaAirH2lF64SiteP(op, args)
			nsites := func() any { if alTruthy(isFs) { return alCons(alCons(alWrap((b - 1)), ins), sites) }; return sites }()
			f1 := func() any { if (((f0 & 1) == 0) && (alTruthy(isFs) || alTruthy(isUnb) || alEqual(ik, "f64"))) { return (f0 | 1) }; return f0 }()
			f2 := func() any { if (((f1 & 4) == 0) && (alLen(dnm) >= 2) && (alAt(dnm, 0) == 108) && (alAt(dnm, 1) == 95)) { return (f1 | 4) }; return f1 }()
			return xaAirH2lSeedBlksU(
				blocks,
				b,
				nb,
				nil,
				insts,
				alWrap((i + 1)),
				ni,
				ns,
				nkm,
				nsites,
				nl,
				f2,
				dataMap,
			)
		}
	} else if (b >= nb) {
		return []any{
			subst,
			kindMap,
			sites,
			localf,
			(!((flags & 1) == 0)),
			(!((flags & 2) == 0)),
			(!((flags & 4) == 0)),
		}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		return xaAirH2lSeedBlksU(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirBlkParams(blk),
			iv,
			0,
			alLen(iv),
			subst,
			kindMap,
			sites,
			localf,
			flags,
			dataMap,
		)
	}
}

// In-place `!map` terminator edge recorder matching `xa-air-h2l-rec-edge-args`.
// local
// !unique: emap: !map, -> !map
func xaAirH2lRecEdgeU(ops any, b int64, emap map[any]any) map[any]any {
	if (ops == nil) {
		return emap
	} else {
		opnd := alHead(ops)
		if alEq(xaAirVOpTag(opnd), alSym("blk-ref")) {
			tname := nth(1, opnd)
			return xaAirH2lRecEdgeU(
				alTail(ops),
				b,
				alPut(emap, tname, alCons(alCons(b, nth(2, opnd)), alGet(emap, tname))),
			)
		} else if (pairp(opnd) && alEq(alHead(opnd), alSym("sw-arm"))) {
			return xaAirH2lRecEdgeU(alCons(nth(2, opnd), alTail(ops)), b, emap)
		} else {
			return xaAirH2lRecEdgeU(alTail(ops), b, emap)
		}
	}
}

// In-place `!map` instruction block-ref collector matching `xa-air-h2l-mark-inst-blkrefs`.
// local
// !unique: acc: !map, -> !map
func xaAirH2lMarkRefsU(ops any, acc map[any]any) map[any]any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		tag := func() any { if pairp(o) { return alHead(o) }; return nil }()
		if alEq(tag, alSym("blk-ref")) {
			return xaAirH2lMarkRefsU(alTail(ops), alPut(acc, alHead(alTail(o)), true))
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirH2lMarkRefsU(alCons(nth(2, o), alTail(ops)), acc)
		} else {
			return xaAirH2lMarkRefsU(alTail(ops), acc)
		}
	}
}

// Fused in-place `!map` H2L metadata scanner collecting `((emap . irefs) region cls)` with zero HAMT spine copies.
// !unique: emap: !map, irefs: !map
func xaAirH2lScanMetaU(blocks any, b int64, nb int64, insts any, i int64, ni int64, subst any, valtbl any, emap map[any]any, irefs map[any]any, region any, cls any) any {
	if (i < ni) {
		ins := alVecRef(insts, i)
		isv := vecp(ins)
		op0 := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := func() any { if alTruthy(isv) { return alVecRef(ins, 3) }; return xaAirInstArgs(ins) }()
		var nextRefs map[any]any = xaAirH2lMarkRefsU(args, irefs) // !unique
		nextRegion := alOr(
			region,
			func() any {
				return (alEqual(op, "h.arena.enter") ||
					alEqual(op, "h.arena.exit") ||
					alEqual(op, "h.catch.enter") ||
					alEqual(op, "h.catch.exit"))
			},
		)
		nextCls := func() any {
			if (alTruthy(nextRegion) || (alLen(nextRefs) > 0)) {
				return alSym("none")
			} else if alEq(cls, alSym("fbip")) {
				return cls
			} else if alTruthy(xaAirH2lVsFbipP(op, args)) {
				return alSym("fbip")
			} else if (alEq(cls, alSym("none")) &&
				((!(xaAirH2lVsDesc(op, ins, subst, valtbl, blocks) == nil)) ||
					(!(xaAirH2lBceVarRead(op, ins, subst, valtbl, blocks) == nil)))) {
				return alSym("ok")
			} else {
				return cls
			}
		}()
		return xaAirH2lScanMetaU(
			blocks,
			b,
			nb,
			insts,
			alWrap((i + 1)),
			ni,
			subst,
			valtbl,
			emap,
			nextRefs,
			nextRegion,
			nextCls,
		)
	} else if (b >= nb) {
		return []any{alCons(emap, irefs), region, cls}
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		iv := xaAirBlkInsts(blk)
		var nemap map[any]any = func() any { if (term == nil) { return emap }; return xaAirH2lRecEdgeU(xaAirTermArgs(term), b, emap) }() // !unique
		return xaAirH2lScanMetaU(
			blocks,
			alWrap((b + 1)),
			nb,
			iv,
			0,
			alLen(iv),
			subst,
			valtbl,
			nemap,
			irefs,
			alOr(region, func() any { return xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler") }),
			cls,
		)
	}
}

// Clamped fixnum interval constructor `[-10^15, 10^15]` (always safe from 61-bit fixnum overflow).
// local
func xaAirR2MkIv(lo int64, hi int64) any {
	if (numberp(lo) &&
		numberp(hi) &&
		(lo <= hi) &&
		(lo >= -1000000000000000) &&
		(hi <= 1000000000000000)) {
		return alCons(lo, hi)
	} else {
		return nil
	}
}

// Intersect two half-open signed intervals `(lo . hi)` where `nil` means unbounded (`-inf` or `+inf`).
// Returns `nil` when empty (`lo > hi`); never fabricates finite bounds on unbounded endpoints.
// local
func xaAirR2IvInter(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		alo := alHead(a)
		ahi := alTail(a)
		blo := alHead(b)
		bhi := alTail(b)
		lo := func() any {
			if (alo == nil) {
				return blo
			} else if (blo == nil) {
				return alo
			} else if (alo > blo) {
				return alo
			} else {
				return blo
			}
		}()
		hi := func() any {
			if (ahi == nil) {
				return bhi
			} else if (bhi == nil) {
				return ahi
			} else if (ahi < bhi) {
				return ahi
			} else {
				return bhi
			}
		}()
		if ((!(lo == nil)) && (!(hi == nil)) && (lo > hi)) {
			return nil
		} else {
			return alCons(lo, hi)
		}
	}
}

// Interval of operand `opnd` under `rng-m` (or nil).
// local
func xaAirR2OpIv(opnd any, rngM any) any {
	if alEq(xaAirVOpTag(opnd), alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		if alTruthy(xaAirS3FixnumP(k)) {
			return xaAirR2MkIv(k, k)
		} else {
			return nil
		}
	} else if alEq(xaAirVOpTag(opnd), alSym("var")) {
		return alGet(rngM, xaAirVOpArg1(opnd))
	} else {
		return nil
	}
}

// local
func xaAirR2IvBndP(iv any) any {
	return ((!(iv == nil)) && (!(alHead(iv) == nil)) && (!(alTail(iv) == nil)))
}

// Exact interval for a single `i64` instruction under `rng-m` and `vt`.
// local
func xaAirR2InstIv(op any, as any, rngM any, vt any) any {
	na := xaListLen(as)
	if (alEqual(op, "l.sext") && (na == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		ty := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		if alEqual(ty, "i32") {
			return alCons(-2147483648, 2147483647)
		} else if alEqual(ty, "i16") {
			return alCons(-32768, 32767)
		} else if alEqual(ty, "i8") {
			return alCons(-128, 127)
		} else {
			return nil
		}
	} else if (alEqual(op, "l.zext") && (na == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		ty := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		if alEqual(ty, "i32") {
			return alCons(0, 4294967295)
		} else if alEqual(ty, "i16") {
			return alCons(0, 65535)
		} else if alEqual(ty, "i8") {
			return alCons(0, 255)
		} else if alEqual(ty, "b1") {
			return alCons(0, 1)
		} else {
			return nil
		}
	} else if (alEqual(op, "l.val.bits") && (na == 1) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
		vn := xaAirVOpArg1(nth(0, as))
		fs := xaAirVValFacts(vn, vt)
		rg := func() any { if alTruthy(xaAirOptTagsHasP(fs, "fix")) { return xaAirOptBwRangeFact(fs) }; return nil }()
		if ((!(rg == nil)) &&
			alTruthy(xaAirS3FixnumP(alHead(rg))) &&
			alTruthy(xaAirS3FixnumP(alTail(rg))) &&
			(alHead(rg) >= -1000000000000) &&
			(alTail(rg) <= 1000000000000)) {
			return alCons((alHead(rg) * 8), (alTail(rg) * 8))
		} else {
			return nil
		}
	} else if (alEqual(op, "l.and") &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		if ((k >= 0) && (k <= 1000000000000000)) {
			return alCons(0, k)
		} else {
			return nil
		}
	} else if ((alEqual(op, "l.rem") || alEqual(op, "l.urem")) &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		d := xaAirVOpArg1(nth(1, as))
		ia := xaAirR2OpIv(nth(0, as), rngM)
		if ((d >= 1) && (d <= 1073741823)) {
			if (alEqual(op, "l.urem") || ((!(ia == nil)) && (!(alHead(ia) == nil)) && (alHead(ia) >= 0))) {
				return alCons(0, alWrap((d - 1)))
			} else {
				return alCons(alWrap((1 - d)), alWrap((d - 1)))
			}
		} else {
			return nil
		}
	} else if (alEqual(op, "l.shl") &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		ia := xaAirR2OpIv(nth(0, as), rngM)
		if (alTruthy(xaAirR2IvBndP(ia)) &&
			(k >= 1) &&
			(k <= 10) &&
			(alHead(ia) >= -100000000000) &&
			(alTail(ia) <= 100000000000)) {
			return xaAirR2MkIv(alWrap(alShl(alHead(ia), k)), alWrap(alShl(alTail(ia), k)))
		} else {
			return nil
		}
	} else if (alEqual(op, "l.sar") &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		ia := xaAirR2OpIv(nth(0, as), rngM)
		if (alTruthy(xaAirR2IvBndP(ia)) && (k >= 1) && (k <= 30)) {
			return alCons(xaAirDpSarExact(alHead(ia), k), xaAirDpSarExact(alTail(ia), k))
		} else if ((k >= 33) && (k <= 62)) {
			h := alWrap(alShl(1, alWrap((63 - k))))
			return alCons(alWrap((0 - h)), alWrap((h - 1)))
		} else {
			return nil
		}
	} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (na == 2)) {
		ia := xaAirR2OpIv(nth(0, as), rngM)
		ib := xaAirR2OpIv(nth(1, as), rngM)
		if ((!alTruthy(xaAirR2IvBndP(ia))) ||
			(!alTruthy(xaAirR2IvBndP(ib))) ||
			(alHead(ia) < -100000000000000) ||
			(alTail(ia) > 100000000000000) ||
			(alHead(ib) < -100000000000000) ||
			(alTail(ib) > 100000000000000)) {
			return nil
		} else if alEqual(op, "l.add") {
			return xaAirR2MkIv((alHead(ia) + alHead(ib)), (alTail(ia) + alTail(ib)))
		} else {
			return xaAirR2MkIv((alHead(ia) - alTail(ib)), (alTail(ia) - alHead(ib)))
		}
	} else if (alEqual(op, "l.select") && (na == 3)) {
		ia := xaAirR2OpIv(nth(1, as), rngM)
		ib := xaAirR2OpIv(nth(2, as), rngM)
		if ((!alTruthy(xaAirR2IvBndP(ia))) || (!alTruthy(xaAirR2IvBndP(ib)))) {
			return nil
		} else {
			return alCons(func() any { if (alHead(ia) < alHead(ib)) { return alHead(ia) }; return alHead(ib) }(), func() any { if (alTail(ia) > alTail(ib)) { return alTail(ia) }; return alTail(ib) }())
		}
	} else {
		return nil
	}
}

// Build canonical upper-bound key for `(l.ult x L)` when `L < 2^56` is guaranteed (`len-m` var or small const).
// local
func xaAirR2UltKey(lim any, lenM any) any {
	if (alEq(xaAirVOpTag(lim), alSym("var")) && alHas(lenM, xaAirVOpArg1(lim))) {
		return alCat("v:", xaAirVOpArg1(lim))
	} else if (alEq(xaAirVOpTag(lim), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(lim))) &&
		(xaAirVOpArg1(lim) > 0) &&
		(xaAirVOpArg1(lim) < 72057594037927936)) {
		return alCat("i:", alStr(xaAirVOpArg1(lim)))
	} else {
		return nil
	}
}

// Extract `(base . k)` for `v = (l.add base (i k))` with `0 <= k <= 64`, else `(v . 0)`.
// local
func xaAirR2BaseOff(v any, defM any) any {
	ins := alGet(defM, v)
	if ((!(ins == nil)) && alEqual(alStr(xaAirInstOp(ins)), "l.add")) {
		as := xaAirInstArgs(ins)
		if ((xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 64)) {
			return alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))
		} else {
			return alCons(v, 0)
		}
	} else {
		return alCons(v, 0)
	}
}

// Record `(l.ult v L)` into `(rng-m ult-m win-m)`. Uses half-open `(0 . nil)` when `L` is var or `> 10^15`.
// local
func xaAirR2AddUlt(v any, lim any, lenM any, defM any, rngM any, ultM any, winM any) any {
	lk := xaAirR2UltKey(lim, lenM)
	if (lk == nil) {
		return []any{rngM, ultM, winM}
	} else {
		kHi := func() any {
			if alEq(xaAirVOpTag(lim), alSym("imm-i")) {
				kv := xaAirVOpArg1(lim)
				if (kv <= 1000000000000000) {
					return alWrap((kv - 1))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		iv1 := xaAirR2IvInter(alGet(rngM, v), alCons(0, kHi))
		rm1 := func() any { if (iv1 == nil) { return rngM }; return alPut(rngM, v, iv1) }()
		um1 := alPut(ultM, alCat(v, ":", lk), true)
		bo := xaAirR2BaseOff(v, defM)
		wk := alCat(alHead(bo), ":", lk)
		dk := alTail(bo)
		old := alGet(winM, wk)
		wm1 := func() any {
			if (old == nil) {
				return alPut(winM, wk, alCons(dk, dk))
			} else {
				return alPut(winM, wk, alCons(func() any { if (dk < alHead(old)) { return dk }; return alHead(old) }(), func() any { if (dk > alTail(old)) { return dk }; return alTail(old) }()))
			}
		}()
		return []any{rm1, um1, wm1}
	}
}

// Refine `(rng-m ult-m win-m)` across a single-predecessor conditional branch edge `p -> b` using exact half-open intervals.
// local
func xaAirR2RefineEdge(pblk any, bname any, lenM any, defM any, st any) any {
	rm := nth(0, st)
	um := nth(1, st)
	wm := nth(2, st)
	tm := xaAirBlkTerm(pblk)
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return st
	} else {
		tas := xaAirTermArgs(tm)
		if ((xaListLen(tas) < 3) ||
			(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))))) {
			return st
		} else {
			tnm := alStr(xaAirVOpArg1(nth(1, tas)))
			fnm := alStr(xaAirVOpArg1(nth(2, tas)))
			if alEqual(tnm, fnm) {
				return st
			} else {
				isT := alEqual(tnm, bname)
				isF := alEqual(fnm, bname)
				cins := func() any { if (alTruthy(isT) || alTruthy(isF)) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
				cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
				cas := func() any { if (cins == nil) { return nil }; return xaAirInstArgs(cins) }()
				if (!(xaListLen(cas) == 2)) {
					return st
				} else if (alTruthy(isT) && alEqual(cop, "l.ult") && alEq(xaAirVOpTag(nth(0, cas)), alSym("var"))) {
					return xaAirR2AddUlt(xaAirVOpArg1(nth(0, cas)), nth(1, cas), lenM, defM, rm, um, wm)
				} else if (alTruthy(isF) && alEqual(cop, "l.ult") && alEq(xaAirVOpTag(nth(0, cas)), alSym("var"))) {
					vx := xaAirVOpArg1(nth(0, cas))
					lim := nth(1, cas)
					ivx := alGet(rm, vx)
					lk := xaAirR2UltKey(lim, lenM)
					if ((!(lk == nil)) && (!(ivx == nil)) && (!(alHead(ivx) == nil)) && (alHead(ivx) >= 0)) {
						um1 := alPut(um, alCat("ge:", alCat(vx, alCat(":", lk))), true)
						rm1 := func() any {
							if alEq(xaAirVOpTag(lim), alSym("imm-i")) {
								ni := xaAirR2IvInter(ivx, alCons(xaAirVOpArg1(lim), nil))
								if (ni == nil) {
									return rm
								} else {
									return alPut(rm, vx, ni)
								}
							} else {
								return rm
							}
						}()
						return []any{rm1, um1, wm}
					} else {
						return st
					}
				} else if (alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
					(xaAirVOpArg1(nth(1, cas)) >= -100000000000000) &&
					(xaAirVOpArg1(nth(1, cas)) <= 100000000000000)) {
					x := xaAirVOpArg1(nth(0, cas))
					k := xaAirVOpArg1(nth(1, cas))
					eff := func() any {
						if ((alTruthy(isT) && alEqual(cop, "l.ge")) || (alTruthy(isF) && alEqual(cop, "l.lt"))) {
							return alCons(k, nil)
						} else if ((alTruthy(isT) && alEqual(cop, "l.gt")) || (alTruthy(isF) && alEqual(cop, "l.le"))) {
							return alCons((k + 1), nil)
						} else if ((alTruthy(isT) && alEqual(cop, "l.le")) || (alTruthy(isF) && alEqual(cop, "l.gt"))) {
							return alCons(nil, k)
						} else if ((alTruthy(isT) && alEqual(cop, "l.lt")) || (alTruthy(isF) && alEqual(cop, "l.ge"))) {
							return alCons(nil, (k - 1))
						} else {
							return nil
						}
					}()
					ni := func() any { if (eff == nil) { return nil }; return xaAirR2IvInter(alGet(rm, x), eff) }()
					if (ni == nil) {
						return st
					} else {
						return []any{alPut(rm, x, ni), um, wm}
					}
				} else {
					return st
				}
			}
		}
	}
}

// Evaluate a `b1` comparison under `(rm um wm)` with half-open `nil` endpoints; returns `1`, `0`, or `-1` (unknown).
// local
func xaAirR2EvalCmp(op any, as any, rm any, um any, wm any, lenM any, defM any) int64 {
	if (!(xaListLen(as) == 2)) {
		return -1
	} else {
		a := nth(0, as)
		b := nth(1, as)
		if alEqual(op, "l.ult") {
			ia := xaAirR2OpIv(a, rm)
			lk := xaAirR2UltKey(b, lenM)
			if (alTruthy(xaAirR2IvBndP(ia)) &&
				alEq(xaAirVOpTag(b), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(b))) &&
				(xaAirVOpArg1(b) > 0) &&
				(alHead(ia) >= 0) &&
				(alTail(ia) < xaAirVOpArg1(b))) {
				return 1
			} else if ((!(lk == nil)) && alEq(xaAirVOpTag(a), alSym("var"))) {
				vx := xaAirVOpArg1(a)
				if alHas(um, alCat(vx, ":", lk)) {
					return 1
				} else {
					ai := alGet(defM, vx)
					geFalse := alAnd(
						(!(ai == nil)),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirInstOp(ai)), "l.add"),
								func() any {
									return alAnd(
										(xaListLen(xaAirInstArgs(ai)) == 2),
										func() any {
											return func() any {
												x0 := nth(0, xaAirInstArgs(ai))
												x1 := nth(1, xaAirInstArgs(ai))
												return ((alEqual(x1, b) &&
														alEq(xaAirVOpTag(x0), alSym("var")) &&
														alHas(um, alCat("ge:", alCat(xaAirVOpArg1(x0), alCat(":", lk))))) ||
													(alEqual(x0, b) &&
														alEq(xaAirVOpTag(x1), alSym("var")) &&
														alHas(um, alCat("ge:", alCat(xaAirVOpArg1(x1), alCat(":", lk))))))
											}()
										},
									)
								},
							)
						},
					)
					if alTruthy(geFalse) {
						return 0
					} else {
						bo := xaAirR2BaseOff(vx, defM)
						w := alGet(wm, alCat(alHead(bo), ":", lk))
						if ((!(w == nil)) && (alHead(w) == 0) && (alTail(bo) >= 0) && (alTail(bo) <= alTail(w))) {
							return 1
						} else {
							return -1
						}
					}
				}
			} else {
				return -1
			}
		} else if (alEqual(op, "l.lt") || alEqual(op, "l.le") || alEqual(op, "l.gt") || alEqual(op, "l.ge")) {
			ia := xaAirR2OpIv(a, rm)
			ib := xaAirR2OpIv(b, rm)
			if ((ia == nil) || (ib == nil)) {
				return -1
			} else {
				l0 := alHead(ia)
				h0 := alTail(ia)
				l1 := alHead(ib)
				h1 := alTail(ib)
				if alEqual(op, "l.lt") {
					if ((!(h0 == nil)) && (!(l1 == nil)) && (h0 < l1)) {
						return 1
					} else if ((!(l0 == nil)) && (!(h1 == nil)) && (l0 >= h1)) {
						return 0
					} else {
						return -1
					}
				} else if alEqual(op, "l.le") {
					if ((!(h0 == nil)) && (!(l1 == nil)) && (h0 <= l1)) {
						return 1
					} else if ((!(l0 == nil)) && (!(h1 == nil)) && (l0 > h1)) {
						return 0
					} else {
						return -1
					}
				} else if alEqual(op, "l.gt") {
					if ((!(l0 == nil)) && (!(h1 == nil)) && (l0 > h1)) {
						return 1
					} else if ((!(h0 == nil)) && (!(l1 == nil)) && (h0 <= l1)) {
						return 0
					} else {
						return -1
					}
				} else {
					if ((!(l0 == nil)) && (!(h1 == nil)) && (l0 >= h1)) {
						return 1
					} else if ((!(h0 == nil)) && (!(l1 == nil)) && (h0 < l1)) {
						return 0
					} else {
						return -1
					}
				}
			}
		} else {
			return -1
		}
	}
}

// Rewrite instructions of one block under `(rm um wm)`, updating `rm` with freshly defined intervals.
// local
func xaAirR2DomInsts(insts []any, i int64, n int64, rm any, um any, wm any, lenM any, defM any, vt any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			rm,
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		ev := func() any { if (alTruthy(one) && alEqual(dty, "b1")) { return xaAirR2EvalCmp(op, as, rm, um, wm, lenM, defM) }; return -1 }()
		if (ev >= 0) {
			nins := xaAirMkInst(
				ds,
				"l.eq",
				func() any { if (ev == 1) { return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}} }; return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}} }(),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR2DomInsts(insts, alWrap((i + 1)), n, rm, um, wm, lenM, defM, vt, alCons(nins, acc), true)
		} else {
			iv := func() any { if (alTruthy(one) && alEqual(dty, "i64")) { return xaAirR2InstIv(op, as, rm, vt) }; return nil }()
			rm1 := func() any { if (iv == nil) { return rm }; return alPut(rm, xaAirVDstName(alHead(ds)), iv) }()
			return xaAirR2DomInsts(insts, alWrap((i + 1)), n, rm1, um, wm, lenM, defM, vt, alCons(ins, acc), chg)
		}
	}
}

// Multi-predecessor `l.ult` parameter intersection (covers Python-style negative-index wrap joins `els_1 + lb_3 -> lb_2(p0)`):
// if `b` has 1 `i64` param `p0`, is not a loop-header/handler, and EVERY incoming edge `p -> b` comes from the true branch
// of `(br (l.ult a_j L) (blk-ref b (a_j)) _)` with the exact same upper bound `L` (`len-m` or small const), then `p0 <u L`!
// local
func xaAirR2EdgeUltLim(pblk any, bnm any, defM any, lenM any) any {
	tm := xaAirBlkTerm(pblk)
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		if ((xaListLen(tas) < 3) ||
			(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEqual(alStr(xaAirVOpArg1(nth(1, tas))), bnm))) ||
			(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
				alEqual(alStr(xaAirVOpArg1(nth(2, tas))), bnm))) {
			return nil
		} else {
			eargs := nth(2, nth(1, tas))
			ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
			if (pairp(eargs) &&
				(alTail(eargs) == nil) &&
				(xaListLen(cas) == 2) &&
				alEqual(alHead(eargs), nth(0, cas)) &&
				(!(xaAirR2UltKey(nth(1, cas), lenM) == nil))) {
				return nth(1, cas)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR2AllPredsUlt(ps any, blocks any, bnm any, defM any, lenM any, lim any) any {
	if (ps == nil) {
		return lim
	} else {
		l1 := xaAirR2EdgeUltLim(alVecRef(blocks, alHead(ps)), bnm, defM, lenM)
		if (l1 == nil) {
			return nil
		} else if (lim == nil) {
			return xaAirR2AllPredsUlt(alTail(ps), blocks, bnm, defM, lenM, l1)
		} else if alEqual(l1, lim) {
			return xaAirR2AllPredsUlt(alTail(ps), blocks, bnm, defM, lenM, lim)
		} else {
			return nil
		}
	}
}

// local
func xaAirR2RefineMulti(blk any, b int64, blocks any, predsM any, defM any, lenM any, st any) any {
	bps := xaAirBlkParams(blk)
	ps := alGet(predsM, b)
	if ((ps == nil) ||
		(!pairp(bps)) ||
		pairp(alTail(bps)) ||
		(!(alEqual(alStr(xaAirVParamType(alHead(bps))), "i64"))) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"))) {
		return st
	} else {
		lim := xaAirR2AllPredsUlt(ps, blocks, alStr(xaAirBlkName(blk)), defM, lenM, nil)
		if (lim == nil) {
			return st
		} else {
			return xaAirR2AddUlt(xaAirVParamName(alHead(bps)), lim, lenM, defM, nth(0, st), nth(1, st), nth(2, st))
		}
	}
}

// RPO dominator walk for post-PTW bounds-check & interval folding (resets on handlers & instruction-edge targets).
// local
func xaAirR2DomWalk(rpo any, blocks any, idom any, predCnt any, predsM any, instTgts any, lenM any, defM any, vt any, exM any, edits any, chg any) any {
	if (rpo == nil) {
		return alCons(edits, chg)
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		isH := alOr(
			xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"),
			func() any {
				return alHas(instTgts, alStr(xaAirBlkName(blk)))
			},
		)
		pid := func() any { if ((b == 0) || alTruthy(isH)) { return nil }; return alGet(idom, b) }()
		pst := func() any {
			if (pid == nil) {
				return []any{map[any]any{}, map[any]any{}, map[any]any{}}
			} else {
				s := alGet(exM, pid)
				if (s == nil) {
					return []any{map[any]any{}, map[any]any{}, map[any]any{}}
				} else {
					return s
				}
			}
		}()
		st0 := func() any {
			if ((!(pid == nil)) && alEqual(alGet(predCnt, b), 1)) {
				return xaAirR2RefineEdge(alVecRef(blocks, pid), alStr(xaAirBlkName(blk)), lenM, defM, pst)
			} else if ((!(pid == nil)) && (!alTruthy(isH))) {
				return xaAirR2RefineMulti(blk, b, blocks, predsM, defM, lenM, pst)
			} else {
				return pst
			}
		}()
		insts := xaAirBlkInsts(blk)
		ir := xaAirR2DomInsts(
			insts,
			0,
			alLen(insts),
			nth(0, st0),
			nth(1, st0),
			nth(2, st0),
			lenM,
			defM,
			vt,
			nil,
			nil,
		)
		ed1 := func() any {
			if alTruthy(nth(2, ir)) {
				return alPut(edits, b, xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, ir),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return edits
			}
		}()
		ex1 := alPut(exM, b, []any{nth(1, ir), nth(1, st0), nth(2, st0)})
		return xaAirR2DomWalk(
			alTail(rpo),
			blocks,
			idom,
			predCnt,
			predsM,
			instTgts,
			lenM,
			defM,
			vt,
			ex1,
			ed1,
			alOr(chg, func() any { return nth(2, ir) }),
		)
	}
}

// Public entry R2-B1: Post-PTW dominator BCE + multi-pred wrap-join BCE + window-interior BCE + s32/non-neg interval folding.
func xaAirOptR2PostDomFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 2) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blocks, blkidx)
			lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
			sc := xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
			predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
			predsM := xaAirR2uPreds(blocks, 0, nb, blkidx, map[any]any{})
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			wr := xaAirR2DomWalk(
				nth(1, pri),
				blocks,
				nth(2, pri),
				predCnt,
				predsM,
				instTgts,
				lenM,
				nth(0, sc),
				vt,
				map[any]any{},
				map[any]any{},
				nil,
			)
			if (!alTruthy(alTail(wr))) {
				return fn
			} else {
				nblks := xaAirR2ApplyEdits(blocks, 0, nb, alHead(wr), nil)
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, nblks))
			}
		}
	}
}

func xaAirR2ApplyEdits(blocks []any, b int64, nb int64, edits any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR2ApplyEdits(
			blocks,
			alWrap((b + 1)),
			nb,
			edits,
			alCons(func() any { if alHas(edits, b) { return alGet(edits, b) }; return alVecRef(blocks, b) }(), acc),
		)
	}
}

// R2-B2: Hoist metadata-free constant `(l.trunc (type i8|i16|i32) (imm-i K))` from single-preheader loop bodies into preheader.
// local
func xaAirR2ChStrip(insts []any, i int64, n int64, kept any, hoisted any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(kept)), reverse(hoisted))
	} else {
		ins := alVecRef(insts, i)
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dty := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		if (alEqual(alStr(xaAirInstOp(ins)), "l.trunc") &&
			(xaListLen(as) == 2) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(alEqual(dty, "i8") || alEqual(dty, "i16") || alEqual(dty, "i32")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
			return xaAirR2ChStrip(insts, alWrap((i + 1)), n, kept, alCons(ins, hoisted))
		} else {
			return xaAirR2ChStrip(insts, alWrap((i + 1)), n, alCons(ins, kept), hoisted)
		}
	}
}

// local
func xaAirR2ChScan(blocks []any, b int64, nb int64, idom any, preM any, edits any, appM any, chg any) any {
	if (b >= nb) {
		return []any{edits, appM, chg}
	} else {
		pid := alGet(idom, b)
		pre := func() any { if (pid == nil) { return nil }; return alGet(preM, pid) }()
		if (pre == nil) {
			return xaAirR2ChScan(blocks, alWrap((b + 1)), nb, idom, preM, edits, appM, chg)
		} else {
			blk := alVecRef(blocks, b)
			r := xaAirR2ChStrip(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), nil, nil)
			if (alTail(r) == nil) {
				return xaAirR2ChScan(blocks, alWrap((b + 1)), nb, idom, preM, edits, appM, chg)
			} else {
				nbk := xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
				return xaAirR2ChScan(
					blocks,
					alWrap((b + 1)),
					nb,
					idom,
					preM,
					alPut(edits, b, nbk),
					alPut(appM, pre, xaAppendFast(alGet(appM, pre), alTail(r))),
					true,
				)
			}
		}
	}
}

// local
func xaAirR2ChPreMap(blocks []any, b int64, nb int64, idom any, instTgts any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		bn := alStr(xaAirBlkName(blk))
		ok := alAnd(
			(b > 0),
			func() any {
				return alAnd(
					xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"),
					func() any {
						return ((!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) && (!(alHas(instTgts, bn))))
					},
				)
			},
		)
		pb := func() any { if alTruthy(ok) { return alGet(idom, b) }; return nil }()
		ptm := func() any { if (pb == nil) { return nil }; return xaAirBlkTerm(alVecRef(blocks, pb)) }()
		pOk := ((!(ptm == nil)) &&
			alEqual(alStr(xaAirTermOp(ptm)), "jump") &&
			pairp(xaAirTermArgs(ptm)) &&
			alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(ptm)))), bn))
		return xaAirR2ChPreMap(
			blocks,
			alWrap((b + 1)),
			nb,
			idom,
			instTgts,
			func() any { if alTruthy(pOk) { return alPut(m, b, pb) }; return m }(),
		)
	}
}

func xaAirOptR2ConstHoistFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 3) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			idom := nth(2, xaAirOptBlksPri(blocks, blkidx))
			preM := xaAirR2ChPreMap(
				blocks,
				1,
				nb,
				idom,
				xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{}),
				map[any]any{},
			)
			if (alLen(preM) == 0) {
				return fn
			} else {
				r := xaAirR2ChScan(blocks, 1, nb, idom, preM, map[any]any{}, map[any]any{}, nil)
				if (!(alTruthy(nth(2, r)))) {
					return fn
				} else {
					return xaAirOptRebuildFn(fn, xaAirR2ChApply(blocks, 0, nb, nth(0, r), nth(1, r), nil))
				}
			}
		}
	}
}

// local
func xaAirR2ChApply(blocks []any, b int64, nb int64, edits any, appM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b0 := func() any { if alHas(edits, b) { return alGet(edits, b) }; return alVecRef(blocks, b) }()
		ex := alGet(appM, b)
		b1 := func() any {
			if (ex == nil) {
				return b0
			} else {
				return xaAirMkBlk(
					b,
					xaAirBlkName(b0),
					xaAirBlkParams(b0),
					xaAirListToVec(
						xaAppendFast(
							reverse(xaAirOptGvnPrefix(xaAirBlkInsts(b0), 0, alLen(xaAirBlkInsts(b0)), nil)),
							ex,
						),
					),
					xaAirBlkTerm(b0),
					xaAirBlkAttrs(b0),
				)
			}
		}()
		return xaAirR2ChApply(blocks, alWrap((b + 1)), nb, edits, appM, alCons(b1, acc))
	}
}

