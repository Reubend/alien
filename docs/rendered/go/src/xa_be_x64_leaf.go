// [Alien pure view (go) | 225 fns, 0 structs | 0 effectful]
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

// Report whether an FFI scalar type is one the leaf entry tags in place: i64/int and u64/c-ptr after a 61-bit range
// check, i32/u32 always.
func xaBeX64LeafIntFtyP(fty any) any {
	return (alEqual(fty, "i64") ||
		alEqual(fty, "int") ||
		alEqual(fty, "u64") ||
		alEqual(fty, "c-ptr") ||
		alEqual(fty, "i32") ||
		alEqual(fty, "u32"))
}

// Check an export-c signature against the leaf entry: at most 6 integer/pointer/bool params (all in rdi..r9) and an
// i64/int/bool/void return; f64/f32/c-str params or returns keep the general trampoline.
func xaBeX64LeafSigOkP(params any, retTy any, n any) any {
	if (params == nil) {
		return (alEqual(retTy, "i64") ||
			alEqual(retTy, "int") ||
			alEqual(retTy, "bool") ||
			alEqual(retTy, "void"))
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if ((n < 6) && (alTruthy(xaBeX64LeafIntFtyP(fty)) || alEqual(fty, "bool"))) {
			return xaBeX64LeafSigOkP(alTail(params), retTy, alWrap((n + 1)))
		} else {
			return nil
		}
	}
}

// Return the SysV argument registers holding tagged fixnums once the leaf entry tagged the integer/pointer params
// (bool params hold nil/t and are left out).
func xaBeX64LeafFixRegs(params any, gi any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		return xaBeX64LeafFixRegs(
			alTail(params),
			alWrap((gi + 1)),
			func() any { if alTruthy(xaBeX64LeafIntFtyP(xaBeX64ParamFty(alHead(params)))) { return alCons(nth(gi, []any{7, 6, 2, 1, 8, 9}), acc) }; return acc }(),
		)
	}
}

// Tail-recursively test whether x is equal to an element of xs.
func xaBeX64LeafInP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaBeX64LeafInP(x, alTail(xs))
	}
}

// Report whether an AIR-L opcode may appear in a leaf body: constants, pinned refinements, tag/untag, select,
// integer ALU, bit counts and compares (no memory, TC, allocation, call, division, overflow branch or check).
func xaBeX64LeafAirOpOkP(op any) any {
	return xaBeX64LeafInP(
		op,
		[]any{
			"h.const",
			"h.refine",
			"l.val.bits",
			"l.fix.word",
			"l.select",
			"l.add",
			"l.sub",
			"l.mul",
			"l.and",
			"l.or",
			"l.xor",
			"l.shl",
			"l.shr",
			"l.sar",
			"l.neg",
			"l.not",
			"l.clz",
			"l.ctz",
			"l.popcnt",
			"l.bswap",
			"l.rotr32",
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
			"l.zext",
			"l.sext",
			"l.trunc",
		},
	)
}

// Add every SSA name defined by dsts (instruction destinations or block parameters) to defs, returning 'fail when a
// name is missing or already defined.
func xaBeX64LeafAddDefs(dsts any, defs any) any {
	if (dsts == nil) {
		return defs
	} else {
		nm := xaAirVDstName(alHead(dsts))
		if ((nm == nil) || alHas(defs, nm)) {
			return alSym("fail")
		} else {
			return xaBeX64LeafAddDefs(alTail(dsts), alPut(defs, nm, true))
		}
	}
}

// Return the SSA names of a parameter list in order.
func xaBeX64LeafNames(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeX64LeafNames(alTail(ps), alCons(xaAirVParamName(alHead(ps)), acc))
	}
}

// Prepend the fixnum rule (dst . source operands) of one leaf instruction onto rules: l.fix.word and an in-range
// integer h.const always yield a tagged fixnum, h.refine and l.select do when every source does.
func xaBeX64LeafInstRule(op any, args any, d0 any, rules any) any {
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	if (d0 == nil) {
		return rules
	} else if alEqual(op, "l.fix.word") {
		return alCons(alCons(d0, nil), rules)
	} else if alEqual(op, "h.const") {
		if (pairp(a0) &&
			alEq(alHead(a0), alSym("imm-i")) &&
			numberp(nth(1, a0)) &&
			alTruthy(xaBeX64FixnumFits(nth(1, a0)))) {
			return alCons(alCons(d0, nil), rules)
		} else {
			return rules
		}
	} else if (alEqual(op, "h.refine") && pairp(a0)) {
		return alCons(alCons(d0, []any{a0}), rules)
	} else if (alEqual(op, "l.select") && (xaListLen(args) == 3)) {
		return alCons(alCons(d0, alTail(args)), rules)
	} else {
		return rules
	}
}

// Scan instructions i..n-1 of one leaf candidate block into (defs rules), or 'fail when an instruction is not a
// whitelisted pure scalar op, an h.const is not an integer/nil/t immediate, or an SSA name is redefined.
func xaBeX64LeafAirInsts(insts any, i any, n any, defs any, rules any) any {
	if (i >= n) {
		return []any{defs, rules}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirInstOp(ins)
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
		ndefs := xaBeX64LeafAddDefs(dsts, defs)
		if (!alTruthy(xaBeX64LeafAirOpOkP(op))) {
			return alSym("fail")
		} else if (alEqual(op, "h.const") &&
			(!(pairp(a0) &&
				(alEq(alHead(a0), alSym("imm-i")) ||
					alEq(alHead(a0), alSym("imm-nil")) ||
					alEq(alHead(a0), alSym("imm-t")))))) {
			return alSym("fail")
		} else if alEq(ndefs, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeX64LeafAirInsts(
				insts,
				alWrap((i + 1)),
				n,
				ndefs,
				xaBeX64LeafInstRule(
					op,
					args,
					func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }(),
					rules,
				),
			)
		}
	}
}

// Report whether an AIR-L terminator operand is a block reference (blk-ref name args).
func xaBeX64LeafBrefP(o any) any {
	return (pairp(o) && alEq(alHead(o), alSym("blk-ref")) && pairp(alTail(o)))
}

// Scan blocks b..nb-1 of a leaf candidate, threading st = (defs rules edges rets bparams pnames): instructions, non-entry
// block parameters as SSA definitions, jump/br edges as (target . args), ret operands, each non-entry block's
// parameter names, and all of them. Returns 'fail on any other terminator, a multi-value ret, an edge into entry or a
// block name defined twice (which would bind edges to the wrong parameters).
func xaBeX64LeafAirBlks(blks any, b any, nb any, entry any, st any) any {
	if (b >= nb) {
		return st
	} else {
		blk := xaAirVBlkAt(blks, b)
		dup := ((b > 0) && (alHas(nth(4, st), xaAirBlkName(blk)) || alEqual(xaAirBlkName(blk), entry)))
		bps := func() any { if (b == 0) { return nil }; return xaAirBlkParams(blk) }()
		bnames := xaBeX64LeafNames(bps, nil)
		defs1 := xaBeX64LeafAddDefs(bps, nth(0, st))
		insts := xaAirBlkInsts(blk)
		ir := func() any { if alEq(defs1, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafAirInsts(insts, 0, xaAirVNinsts(insts), defs1, nth(1, st)) }()
		tm := xaAirBlkTerm(blk)
		top := xaAirTermOp(tm)
		targs := xaAirTermArgs(tm)
		bpm := func() any { if (b == 0) { return nth(4, st) }; return alPut(nth(4, st), xaAirBlkName(blk), bnames) }()
		pns := xaRevPrepend(bnames, nth(5, st))
		edges := nth(2, st)
		rets := nth(3, st)
		rt := func() any { if (alEqual(top, "br") && (xaListLen(targs) == 3)) { return nth(1, targs) }; return nil }()
		rf := func() any { if (alEqual(top, "br") && (xaListLen(targs) == 3)) { return nth(2, targs) }; return nil }()
		rj := func() any { if (alEqual(top, "jump") && (xaListLen(targs) == 1)) { return alHead(targs) }; return nil }()
		if (alTruthy(dup) || alEq(ir, alSym("fail"))) {
			return alSym("fail")
		} else if (alEqual(top, "ret") && (xaListLen(targs) == 1)) {
			return xaBeX64LeafAirBlks(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				[]any{nth(0, ir), nth(1, ir), edges, alCons(alHead(targs), rets), bpm, pns},
			)
		} else if alEqual(top, "trap") {
			return xaBeX64LeafAirBlks(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				[]any{nth(0, ir), nth(1, ir), edges, rets, bpm, pns},
			)
		} else if (alTruthy(xaBeX64LeafBrefP(rj)) && (!(alEqual(nth(1, rj), entry)))) {
			return xaBeX64LeafAirBlks(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				[]any{nth(0, ir), nth(1, ir), alCons(alCons(nth(1, rj), nth(2, rj)), edges), rets, bpm, pns},
			)
		} else if (alTruthy(xaBeX64LeafBrefP(rt)) &&
			alTruthy(xaBeX64LeafBrefP(rf)) &&
			(!(alEqual(nth(1, rt), entry))) &&
			(!(alEqual(nth(1, rf), entry)))) {
			return xaBeX64LeafAirBlks(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				[]any{
					nth(0, ir),
					nth(1, ir),
					alCons(alCons(nth(1, rt), nth(2, rt)), alCons(alCons(nth(1, rf), nth(2, rf)), edges)),
					rets,
					bpm,
					pns,
				},
			)
		} else {
			return alSym("fail")
		}
	}
}

// Prepend each argument operand of one edge onto the source list of the target parameter at the same position.
func xaBeX64LeafZipSrcs(pnames any, args any, srcs any) any {
	if ((pnames == nil) || (args == nil)) {
		return srcs
	} else {
		return xaBeX64LeafZipSrcs(
			alTail(pnames),
			alTail(args),
			alPut(srcs, alHead(pnames), alCons(alHead(args), alGet(srcs, alHead(pnames)))),
		)
	}
}

// Collect the incoming operands of every non-entry block parameter from edges (target . args) into srcs
// (param -> operands); 'fail on an unknown target block or an argument-count mismatch.
func xaBeX64LeafEdgeSrcs(edges any, bpm any, srcs any) any {
	if (edges == nil) {
		return srcs
	} else {
		e := alHead(edges)
		pnames := alGet(bpm, alHead(e))
		if (alHas(bpm, alHead(e)) && (xaListLen(pnames) == xaListLen(alTail(e)))) {
			return xaBeX64LeafEdgeSrcs(alTail(edges), bpm, xaBeX64LeafZipSrcs(pnames, alTail(e), srcs))
		} else {
			return alSym("fail")
		}
	}
}

// Prepend the rule (param . incoming operands) of every non-entry block parameter some edge reaches onto rules
// (a parameter with no incoming edge is never assumed to hold a fixnum).
func xaBeX64LeafBparamRules(pnames any, srcs any, rules any) any {
	if (pnames == nil) {
		return rules
	} else {
		ss := alGet(srcs, alHead(pnames))
		return xaBeX64LeafBparamRules(
			alTail(pnames),
			srcs,
			func() any { if (ss == nil) { return rules }; return alCons(alCons(alHead(pnames), ss), rules) }(),
		)
	}
}

// Seed the rules with (param) for every Alien parameter whose FFI type the leaf entry tags as a fixnum.
func xaBeX64LeafParamRules(fps any, params any, rules any) any {
	if ((fps == nil) || (params == nil)) {
		return rules
	} else {
		return xaBeX64LeafParamRules(
			alTail(fps),
			alTail(params),
			func() any { if alTruthy(xaBeX64LeafIntFtyP(xaBeX64ParamFty(alHead(params)))) { return alCons(alCons(xaAirVParamName(alHead(fps)), nil), rules) }; return rules }(),
		)
	}
}

// Report whether AIR-L operand o is a tagged fixnum val under the candidate map fm (SSA name -> t). An (i n) immediate
// is a raw i64 word, never a tagged val, so only SSA names count.
func xaBeX64LeafFixOpndP(o any, fm any) any {
	return (pairp(o) && alEq(alHead(o), alSym("var")) && (!(alGet(fm, nth(1, o)) == nil)))
}

// Report whether every operand of os is a tagged fixnum under fm.
func xaBeX64LeafAllFixP(os any, fm any) any {
	if (os == nil) {
		return true
	} else if alTruthy(xaBeX64LeafFixOpndP(alHead(os), fm)) {
		return xaBeX64LeafAllFixP(alTail(os), fm)
	} else {
		return nil
	}
}

// Seed the candidate map with every rule head.
func xaBeX64LeafFmInit(rules any, fm any) any {
	if (rules == nil) {
		return fm
	} else {
		return xaBeX64LeafFmInit(alTail(rules), alPut(fm, alHead(alHead(rules)), true))
	}
}

// One refinement sweep: drop every candidate that has a source operand which is not a fixnum under fm, returning
// (fm . changed-p).
func xaBeX64LeafFmSweep(rules any, fm any, changed any) any {
	if (rules == nil) {
		return alCons(fm, changed)
	} else {
		r := alHead(rules)
		if (alTruthy(alGet(fm, alHead(r))) && (!(alTruthy(xaBeX64LeafAllFixP(alTail(r), fm))))) {
			return xaBeX64LeafFmSweep(alTail(rules), alPut(fm, alHead(r), nil), true)
		} else {
			return xaBeX64LeafFmSweep(alTail(rules), fm, changed)
		}
	}
}

// Sweep to the greatest fixpoint: each surviving name is a tagged argument, an l.fix.word or in-range integer h.const
// result, or defined only from surviving names, so by induction over SSA execution it holds a tagged fixnum on every
// run. 'fail if fuel runs out.
func xaBeX64LeafFmFix(rules any, fm any, fuel any) any {
	r := xaBeX64LeafFmSweep(rules, fm, nil)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (fuel <= 0) {
		return alSym("fail")
	} else {
		return xaBeX64LeafFmFix(rules, alHead(r), alWrap((fuel - 1)))
	}
}

// Report whether every parameter of ps has AIR type val.
func xaBeX64LeafAllValP(ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaAirVTypeIsP(xaAirVParamType(alHead(ps)), "val")) {
		return xaBeX64LeafAllValP(alTail(ps))
	} else {
		return nil
	}
}

// AIR-L half of the leaf proof for export target fn: val parameters and one val result (what the trampoline passes
// and untags), SSA, whitelisted pure scalar instructions, jump/br/ret/trap terminators, no edge back into the entry
// block, one value per ret and, for an i64/int return, a tagged fixnum at every ret. Traps stay to
// xa-be-x64-leaf-clone-ir, which must prove each one unreachable.
func xaBeX64LeafAirOkP(fn any, params any, retTy any) any {
	fps := xaAirFnParams(fn)
	rets := xaAirFnRets(fn)
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	b0 := func() any { if (nb > 0) { return xaAirVBlkAt(blks, 0) }; return nil }()
	defs0 := xaBeX64LeafAddDefs(fps, map[any]any{})
	st := func() any {
		if ((b0 == nil) ||
			alEq(defs0, alSym("fail")) ||
			(!alTruthy(xaBeX64LeafAllValP(fps))) ||
			(!(pairp(rets) && (alTail(rets) == nil) && alTruthy(xaAirVTypeIsP(alHead(rets), "val")))) ||
			(!(xaListLen(fps) == xaListLen(params))) ||
			(!(alEqual(xaBeX64LeafNames(xaAirBlkParams(b0), nil), xaBeX64LeafNames(fps, nil))))) {
			return alSym("fail")
		} else {
			return xaBeX64LeafAirBlks(
				blks,
				0,
				nb,
				xaAirBlkName(b0),
				[]any{defs0, xaBeX64LeafParamRules(fps, params, nil), nil, nil, map[any]any{}, nil},
			)
		}
	}()
	srcs := func() any { if alEq(st, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafEdgeSrcs(nth(2, st), nth(4, st), map[any]any{}) }()
	rules := func() any { if alEq(srcs, alSym("fail")) { return nil }; return xaBeX64LeafBparamRules(nth(5, st), srcs, nth(1, st)) }()
	fm := func() any { if alEq(srcs, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafFmFix(rules, xaBeX64LeafFmInit(rules, map[any]any{}), alWrap((xaListLen(rules) + 1))) }()
	if alEq(fm, alSym("fail")) {
		return nil
	} else if (alEqual(retTy, "i64") || alEqual(retTy, "int")) {
		return xaBeX64LeafAllFixP(nth(3, st), fm)
	} else {
		return true
	}
}

// Report whether r is a caller-saved GPR a leaf clone may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, or Win64
// rax/rcx/rdx/r8..r11 (rdi and rsi are callee-saved on Win64 and strictly forbidden there).
func xaBeX64LeafRegOkPWin(r any, win64P any) any {
	return (numberp(r) &&
		(((r >= 0) && (r <= 2)) ||
			((!alTruthy(win64P)) && ((r == 6) || (r == 7))) ||
			((r >= 8) && (r <= 11))))
}

// Report whether r is a SysV caller-saved scratch GPR.
func xaBeX64LeafRegOkP(r any) any {
	return xaBeX64LeafRegOkPWin(r, nil)
}

// Report whether x is a caller-saved XMM register: xmm0..xmm15 on SysV, xmm0..xmm5 only on Win64 (xmm6..15 nonvol).
func xaBeX64LeafXmmOkP(x any, win64P any) any {
	return (numberp(x) && (x >= 0) && (x <= func() any { if alTruthy(win64P) { return 5 }; return 15 }()))
}

// Check one clone instruction: register-only integer or scalar SSE2 ops over ABI-volatile GPRs/XMMs, the RIP-relative
// load of rt_val_t, align16 padding, ret, and branches to clone labels (keys of lm). Any store, memory load, push/pop,
// rsp/rbp/callee-saved use, call, gs:/TC access, syscall, division, AVX or external branch fails.
func xaBeX64LeafMinsOkPOpts(ins any, lm any, win64P any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!numberp(op)) {
		return nil
	} else if ((op == 0) || (op == 21) || (op == 51) || (op == 191)) {
		return true
	} else if ((op == 5) || (op == 6)) {
		return (stringp(nth(1, ins)) && alHas(lm, nth(2, ins)))
	} else if ((op == 7) || (op == 8)) {
		return alHas(lm, nth(1, ins))
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{1, 14, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163, 263},
	)) {
		return alAnd(
			xaBeX64LeafRegOkPWin(nth(1, ins), win64P),
			func() any {
				return xaBeX64LeafRegOkPWin(nth(2, ins), win64P)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 183, 138, 207, 141},
	)) {
		return xaBeX64LeafRegOkPWin(nth(1, ins), win64P)
	} else if (op == 148) {
		return alAnd(
			xaBeX64LeafRegOkPWin(nth(1, ins), win64P),
			func() any {
				return alAnd(
					xaBeX64LeafRegOkPWin(nth(2, ins), win64P),
					func() any {
						return xaBeX64LeafRegOkPWin(nth(3, ins), win64P)
					},
				)
			},
		)
	} else if (op == 76) {
		return alAnd(
			xaBeX64LeafRegOkPWin(nth(2, ins), win64P),
			func() any {
				return xaBeX64LeafRegOkPWin(nth(3, ins), win64P)
			},
		)
	} else if (op == 140) {
		return xaBeX64LeafRegOkPWin(nth(2, ins), win64P)
	} else if (op == 145) {
		return alAnd(
			xaBeX64LeafInP(nth(1, ins), []any{8, 16, 32}),
			func() any {
				return alAnd(
					xaBeX64LeafRegOkPWin(nth(2, ins), win64P),
					func() any {
						return xaBeX64LeafRegOkPWin(nth(3, ins), win64P)
					},
				)
			},
		)
	} else if (op == 16) {
		return alAnd(
			xaBeX64LeafRegOkPWin(nth(1, ins), win64P),
			func() any {
				return alEqual(nth(2, ins), "rt_val_t")
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{79, 92})) {
		return alAnd(
			xaBeX64LeafXmmOkP(nth(1, ins), win64P),
			func() any {
				return xaBeX64LeafRegOkPWin(nth(2, ins), win64P)
			},
		)
	} else if (op == 80) {
		return alAnd(
			xaBeX64LeafRegOkPWin(nth(1, ins), win64P),
			func() any {
				return xaBeX64LeafXmmOkP(nth(2, ins), win64P)
			},
		)
	} else if alTruthy(xaBeX64LeafInP(op, []any{83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195})) {
		return alAnd(
			xaBeX64LeafXmmOkP(nth(1, ins), win64P),
			func() any {
				return xaBeX64LeafXmmOkP(nth(2, ins), win64P)
			},
		)
	} else {
		return nil
	}
}

// Check one SysV clone instruction against the register-only allowlist.
func xaBeX64LeafMinsOkP(ins any, lm any) any {
	return xaBeX64LeafMinsOkPOpts(ins, lm, nil)
}

// Report whether IR instruction ins reads the flags (jcc, cmovcc, setcc, adc, sbb).
func xaBeX64LeafFlagsUseP(ins any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return xaBeX64LeafInP(alHead(ins), []any{5, 6, 29, 30, 76, 140})
		},
	)
}

// Return the reader-visible flags (CF PF ZF SF OF; AF is read only by LAHF/PUSHF, which no clone holds).
func xaBeX64LeafAllFlags() any {
	return []any{"cf", "pf", "zf", "sf", "of"}
}

// Return the flags clone instruction ins is architecturally guaranteed to define (SDM). A flag the op leaves
// undefined (OF after a multi-bit shift, SF/ZF/PF after imul, all but ZF after bsf/bsr) or unaffected (shift by a
// masked count of 0, any shift by cl, rotates' SF/ZF/PF) is not defined and may still hold its earlier value.
func xaBeX64LeafFlagsDef(ins any) any {
	op := alHead(ins)
	if alTruthy(xaBeX64LeafInP(
		op,
		[]any{10, 11, 12, 13, 22, 23, 24, 25, 26, 27, 28, 31, 32, 33, 61, 69, 91, 163},
	)) {
		return xaBeX64LeafAllFlags()
	} else if (op == 263) {
		return []any{"cf", "of", "sf", "af", "pf"}
	} else if (alTruthy(xaBeX64LeafInP(op, []any{34, 35, 36})) && numberp(nth(2, ins))) {
		c := (nth(2, ins) & 63)
		if (c == 0) {
			return nil
		} else if (c == 1) {
			return xaBeX64LeafAllFlags()
		} else {
			return []any{"cf", "pf", "zf", "sf"}
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{37, 77})) {
		return []any{"cf", "of"}
	} else if alTruthy(xaBeX64LeafInP(op, []any{78, 139})) {
		return []any{"zf"}
	} else if ((alEqual(op, 137) || alEqual(op, 183)) && numberp(nth(2, ins))) {
		c := (nth(2, ins) & func() any { if alEqual(op, 137) { return 31 }; return 63 }())
		if (c == 0) {
			return nil
		} else if (c == 1) {
			return []any{"cf", "of"}
		} else {
			return []any{"cf"}
		}
	} else {
		return nil
	}
}

// Return the elements of xs that are not in ys.
func xaBeX64LeafMinus(xs any, ys any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeX64LeafInP(alHead(xs), ys)) {
		return xaBeX64LeafMinus(alTail(xs), ys, acc)
	} else {
		return xaBeX64LeafMinus(alTail(xs), ys, alCons(alHead(xs), acc))
	}
}

// Map each label of a body to the instructions that follow it, where a jump to it continues.
func xaBeX64LeafLabelTails(xs any, m any) any {
	if (xs == nil) {
		return m
	} else if (pairp(alHead(xs)) && alEqual(alHead(alHead(xs)), 0)) {
		return xaBeX64LeafLabelTails(alTail(xs), alPut(m, nth(1, alHead(xs)), alTail(xs)))
	} else {
		return xaBeX64LeafLabelTails(alTail(xs), m)
	}
}

// Report whether the flags a dropped check left (live) are dead at the head of xs. Walk the one path execution takes
// (fall through labels, follow jmp via tails, never revisit a label in seen), clearing each flag an instruction is
// guaranteed to define; succeed once none is left or at ret. A flags reader first (every jcc is one, so the path
// never forks), a jump outside the body or revisit, an unmodelled op or the end of the body fails.
func xaBeX64LeafFlagsDeadP(xs any, live any, tails any, seen any) any {
	if (live == nil) {
		return true
	} else if ((xs == nil) || (!pairp(alHead(xs)))) {
		return nil
	} else if alEqual(alHead(alHead(xs)), 21) {
		return true
	} else if alEqual(alHead(alHead(xs)), 0) {
		if alHas(seen, nth(1, alHead(xs))) {
			return nil
		} else {
			return xaBeX64LeafFlagsDeadP(alTail(xs), live, tails, alPut(seen, nth(1, alHead(xs)), true))
		}
	} else if alTruthy(xaBeX64LeafInP(alHead(alHead(xs)), []any{7, 8})) {
		if ((!(alHas(tails, nth(1, alHead(xs))))) || alHas(seen, nth(1, alHead(xs)))) {
			return nil
		} else {
			return xaBeX64LeafFlagsDeadP(
				alGet(tails, nth(1, alHead(xs))),
				live,
				tails,
				alPut(seen, nth(1, alHead(xs)), true),
			)
		}
	} else if alTruthy(xaBeX64LeafFlagsUseP(alHead(xs))) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(
		alHead(alHead(xs)),
		[]any{
			1,
			4,
			10,
			11,
			12,
			13,
			14,
			16,
			22,
			23,
			24,
			25,
			26,
			27,
			28,
			263,
			31,
			32,
			33,
			34,
			35,
			36,
			37,
			51,
			191,
			56,
			57,
			58,
			61,
			62,
			67,
			69,
			77,
			78,
			79,
			80,
			83,
			86,
			87,
			88,
			89,
			90,
			91,
			92,
			94,
			152,
			168,
			184,
			185,
			189,
			195,
			137,
			183,
			138,
			207,
			139,
			141,
			145,
			148,
			163,
		},
	)) {
		return xaBeX64LeafFlagsDeadP(
			alTail(xs),
			xaBeX64LeafMinus(live, xaBeX64LeafFlagsDef(alHead(xs)), nil),
			tails,
			seen,
		)
	} else {
		return nil
	}
}

// Report whether clone instruction ins may read register r: sources of moves, loads, stores, lea, movsx, mul/div;
// every register operand of read-modify-write ALU ops, cmov and setcc; rcx for shifts by cl; implicit return regs
// (rax/rcx/rdx/r8) on ret (op 21). Unknown opcodes fail closed (return t).
func xaBeX64LeafReadsRegP(ins any, r any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!numberp(op)) {
		return true
	} else if alEqual(op, 21) {
		return xaBeX64LeafInP(r, []any{0, 1, 2, 8})
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			0,
			4,
			5,
			6,
			7,
			8,
			16,
			51,
			80,
			83,
			86,
			87,
			88,
			89,
			90,
			91,
			94,
			116,
			117,
			152,
			168,
			184,
			185,
			191,
			195,
		},
	)) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(op, []any{1, 2, 14, 38, 56, 77, 79, 92, 95, 114, 135, 143, 245, 261})) {
		return alEqual(nth(2, ins), r)
	} else if alTruthy(xaBeX64LeafInP(op, []any{3, 39, 136, 144})) {
		return (alEqual(nth(1, ins), r) || alEqual(nth(3, ins), r))
	} else if alTruthy(xaBeX64LeafInP(op, []any{96, 115, 142})) {
		return alEqual(nth(1, ins), r)
	} else if alTruthy(xaBeX64LeafInP(op, []any{40, 42, 44, 120, 148, 187, 196, 197, 246, 247})) {
		return (alEqual(nth(2, ins), r) || alEqual(nth(3, ins), r))
	} else if alTruthy(xaBeX64LeafInP(op, []any{41, 43, 45, 188, 248})) {
		return (alEqual(nth(1, ins), r) || alEqual(nth(2, ins), r) || alEqual(nth(3, ins), r))
	} else if alEqual(op, 52) {
		return alEqual(r, 0)
	} else if alTruthy(xaBeX64LeafInP(op, []any{63, 64})) {
		return (alEqual(nth(1, ins), r) || alEqual(r, 0))
	} else if alTruthy(xaBeX64LeafInP(op, []any{65, 66})) {
		return (alEqual(nth(1, ins), r) || alEqual(r, 0) || alEqual(r, 2))
	} else if alEqual(op, 145) {
		return alEqual(nth(3, ins), r)
	} else if alTruthy(xaBeX64LeafInP(op, []any{76, 140})) {
		return xaBeX64LeafInP(r, alTail(alTail(ins)))
	} else if alTruthy(xaBeX64LeafInP(op, []any{57, 58, 67})) {
		return (alEqual(nth(1, ins), r) || alEqual(r, 1))
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 61, 62, 137, 183, 138, 207, 141},
	)) {
		return alEqual(nth(1, ins), r)
	} else if alTruthy(xaBeX64LeafInP(op, []any{22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 69, 78, 139, 163, 189, 263})) {
		return (alEqual(nth(1, ins), r) || alEqual(nth(2, ins), r))
	} else {
		return true
	}
}

// Report whether any instruction of xs may read register r.
func xaBeX64LeafAnyReadsP(xs any, r any) any {
	if (xs == nil) {
		return nil
	} else if (pairp(alHead(xs)) && alTruthy(xaBeX64LeafReadsRegP(alHead(xs), r))) {
		return true
	} else {
		return xaBeX64LeafAnyReadsP(alTail(xs), r)
	}
}

// Report whether xs starts with the entry stack-overflow guard mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err.
func xaBeX64LeafStackChkP(xs any) any {
	return (pairp(xs) &&
		pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(alHead(xs), []any{70, 11, 504}) &&
		alEqual(nth(1, xs), []any{22, 4, 11}) &&
		alEqual(nth(2, xs), []any{5, "be", "rt_sb_stack_err"}))
}

// Report whether xs starts with a fixnum tag check test r, 7; jne L of a register in fixr: its low 3 bits are known
// zero, so the branch is never taken.
func xaBeX64LeafTagChkP(xs any, fixr any) any {
	return alAnd(
		pairp(xs),
		func() any {
			return alAnd(
				pairp(alTail(xs)),
				func() any {
					return alAnd(
						pairp(alHead(xs)),
						func() any {
							return alAnd(
								pairp(nth(1, xs)),
								func() any {
									return alAnd(
										alEqual(alHead(alHead(xs)), 13),
										func() any {
											return alAnd(
												alEqual(nth(2, alHead(xs)), 7),
												func() any {
													return alAnd(
														xaBeX64LeafInP(nth(1, alHead(xs)), fixr),
														func() any {
															return alAnd(
																xaBeX64LeafInP(alHead(nth(1, xs)), []any{5, 6}),
																func() any {
																	return alEqual(nth(1, nth(1, xs)), "ne")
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

// Remove register r from the register list xs.
func xaBeX64LeafDropReg(r any, xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if alEqual(alHead(xs), r) {
		return xaBeX64LeafDropReg(r, alTail(xs), acc)
	} else {
		return xaBeX64LeafDropReg(r, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Drop the provably dead checks from the straight-line head of a clone body (before its first label or any other
// instruction): the stack guard only at function entry, before any kept instruction (the clone never touches the
// stack), and tag checks of registers in fixr. A dropped check needs its flags dead (xa-be-x64-leaf-flags-dead-p over
// the body's label tails). Register copies are kept and update fixr. Returns (stack-guard-dropped-p . body), or 'fail.
func xaBeX64LeafStripHead(xs any, fixr any, acc any, sd any, tails any) any {
	if ((acc == nil) && alTruthy(xaBeX64LeafStackChkP(xs))) {
		rest := alTail(alTail(alTail(xs)))
		if alTruthy(xaBeX64LeafFlagsDeadP(rest, xaBeX64LeafAllFlags(), tails, map[any]any{})) {
			return xaBeX64LeafStripHead(rest, xaBeX64LeafDropReg(11, fixr, nil), acc, true, tails)
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaBeX64LeafTagChkP(xs, fixr)) {
		rest := alTail(alTail(xs))
		if alTruthy(xaBeX64LeafFlagsDeadP(rest, xaBeX64LeafAllFlags(), tails, map[any]any{})) {
			return xaBeX64LeafStripHead(rest, fixr, acc, sd, tails)
		} else {
			return alSym("fail")
		}
	} else if (pairp(xs) && pairp(alHead(xs)) && alEqual(alHead(alHead(xs)), 1)) {
		fx2 := xaBeX64LeafDropReg(nth(1, alHead(xs)), fixr, nil)
		return xaBeX64LeafStripHead(
			alTail(xs),
			func() any { if alTruthy(xaBeX64LeafInP(nth(2, alHead(xs)), fixr)) { return alCons(nth(1, alHead(xs)), fx2) }; return fx2 }(),
			alCons(alHead(xs), acc),
			sd,
			tails,
		)
	} else {
		return alCons(sd, xaRevPrepend(acc, xs))
	}
}

// Remove zero-byte `-g` DWARF statement labels `(0 "xdbg_*")` before cloning so `-g` and non-`-g` produce
// byte-identical `.text`; any branch to a stripped label fails closed in `xa-be-x64-leaf-reach`.
func xaBeX64LeafStripDbg(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) &&
		alEqual(alHead(alHead(xs)), 0) &&
		stringp(nth(1, alHead(xs))) &&
		(alLen(nth(1, alHead(xs))) >= 5) &&
		alTruthy(stringEqAt(nth(1, alHead(xs)), 0, "xdbg_"))) {
		return xaBeX64LeafStripDbg(alTail(xs), acc)
	} else {
		return xaBeX64LeafStripDbg(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Remove every `mov qword gs:[224], 0` multi-value-count reset (TC state the C caller never reads).
func xaBeX64LeafStripGs224(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), []any{150, 224, 0}) {
		return xaBeX64LeafStripGs224(alTail(xs), acc)
	} else {
		return xaBeX64LeafStripGs224(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Map every internal label of a function body to its clone label pfx<label>; 'fail on a nil label, a second
// definition of the entry label flbl, or a duplicate, judged on the emitted label string (used) so an integer label 9
// and a string label "9" can never share one clone label.
func xaBeX64LeafLabelMap(xs any, flbl any, pfx any, lm any, used any) any {
	if (xs == nil) {
		return lm
	} else if (pairp(alHead(xs)) && alEqual(alHead(alHead(xs)), 0)) {
		l := nth(1, alHead(xs))
		nl := func() any { if (l == nil) { return "" }; return alCat(pfx, alStr(l)) }()
		if ((l == nil) || alEqual(l, flbl) || alHas(lm, l) || alHas(used, nl)) {
			return alSym("fail")
		} else {
			return xaBeX64LeafLabelMap(alTail(xs), flbl, pfx, alPut(lm, l, nl), alPut(used, nl, true))
		}
	} else {
		return xaBeX64LeafLabelMap(alTail(xs), flbl, pfx, lm, used)
	}
}

// Report whether a non-label instruction of xs names label l (a branch, call or address of the function entry).
func xaBeX64LeafRefsP(xs any, l any) any {
	if (xs == nil) {
		return nil
	} else if (pairp(alHead(xs)) &&
		(!(alEqual(alHead(alHead(xs)), 0))) &&
		alTruthy(xaBeX64LeafInP(l, alTail(alHead(xs))))) {
		return true
	} else {
		return xaBeX64LeafRefsP(alTail(xs), l)
	}
}

// Split a body into layout-ordered blocks (label . instructions); the first block is labelled cur.
func xaBeX64LeafSplit(xs any, cur any, insts any, blks any) any {
	if (xs == nil) {
		return reverse(alCons(alCons(cur, reverse(insts)), blks))
	} else if (pairp(alHead(xs)) && alEqual(alHead(alHead(xs)), 0)) {
		return xaBeX64LeafSplit(alTail(xs), nth(1, alHead(xs)), nil, alCons(alCons(cur, reverse(insts)), blks))
	} else {
		return xaBeX64LeafSplit(alTail(xs), cur, alCons(alHead(xs), insts), blks)
	}
}

// Index blocks by label: label -> instructions.
func xaBeX64LeafBlkMap(blks any, bm any) any {
	if (blks == nil) {
		return bm
	} else {
		return xaBeX64LeafBlkMap(alTail(blks), alPut(bm, alHead(alHead(blks)), alTail(alHead(blks))))
	}
}

// Map each block label to the label of the next block in layout order (its fallthrough successor).
func xaBeX64LeafNextMap(blks any, nm any) any {
	if ((blks == nil) || (alTail(blks) == nil)) {
		return nm
	} else {
		return xaBeX64LeafNextMap(alTail(blks), alPut(nm, alHead(alHead(blks)), alHead(alHead(alTail(blks)))))
	}
}

// Scan one block up to its first ret/jmp, returning (successor labels . falls-through-p), or 'fail on a branch to a
// label outside the clone (lm).
func xaBeX64LeafBlkSuccs(xs any, lm any, acc any) any {
	if (xs == nil) {
		return alCons(acc, true)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(op, 21) {
			return alCons(acc, nil)
		} else if (alEqual(op, 7) || alEqual(op, 8)) {
			if alHas(lm, nth(1, ins)) {
				return alCons(alCons(nth(1, ins), acc), nil)
			} else {
				return alSym("fail")
			}
		} else if (alEqual(op, 5) || alEqual(op, 6)) {
			if alHas(lm, nth(2, ins)) {
				return xaBeX64LeafBlkSuccs(alTail(xs), lm, alCons(nth(2, ins), acc))
			} else {
				return alSym("fail")
			}
		} else {
			return xaBeX64LeafBlkSuccs(alTail(xs), lm, acc)
		}
	}
}

// Mark every block reachable from the worklist wl in seen, following branches and fallthrough (nxt); 'fail when a
// reachable block falls off the end of the function or branches outside the clone.
func xaBeX64LeafReach(wl any, bm any, nxt any, lm any, seen any) any {
	if (wl == nil) {
		return seen
	} else if alTruthy(alGet(seen, alHead(wl))) {
		return xaBeX64LeafReach(alTail(wl), bm, nxt, lm, seen)
	} else {
		sr := xaBeX64LeafBlkSuccs(alGet(bm, alHead(wl)), lm, nil)
		if alEq(sr, alSym("fail")) {
			return alSym("fail")
		} else if (alTruthy(alTail(sr)) && (!(alHas(nxt, alHead(wl))))) {
			return alSym("fail")
		} else {
			return xaBeX64LeafReach(
				xaRevPrepend(
					alHead(sr),
					func() any { if alTruthy(alTail(sr)) { return alCons(alGet(nxt, alHead(wl)), alTail(wl)) }; return alTail(wl) }(),
				),
				bm,
				nxt,
				lm,
				alPut(seen, alHead(wl), true),
			)
		}
	}
}

// Return the C return conversion placed before each clone ret: untag an i64/int fixnum (sar rax, 3) or map a bool to
// 0/1 (cmp rax, nil; setne al; movzx eax, al) exactly as the general trampoline unmarshals; void needs none.
func xaBeX64LeafRetConv(retTy any) any {
	if (alEqual(retTy, "i64") || alEqual(retTy, "int")) {
		return []any{[]any{36, 0, 3}}
	} else if alEqual(retTy, "bool") {
		return []any{[]any{10, 0, 7}, []any{140, "ne", 0}, []any{141, 0}}
	} else {
		return nil
	}
}

// Copy one reachable block's instructions onto the reversed clone acc up to its first ret or jmp (later ones are dead;
// align16 padding is kept), renaming branch targets through lm with short branches widened to rel32 and conv placed
// before each ret. Returns 'fail when an instruction fails xa-be-x64-leaf-mins-ok-p-opts.
func xaBeX64LeafEmitInsts(xs any, lm any, conv any, dead any, win64P any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alTruthy(dead) {
			return xaBeX64LeafEmitInsts(
				alTail(xs),
				lm,
				conv,
				true,
				win64P,
				func() any { if (alEqual(ins, []any{51}) || alEqual(ins, []any{191})) { return alCons(ins, acc) }; return acc }(),
			)
		} else if (!(alTruthy(xaBeX64LeafMinsOkPOpts(ins, lm, win64P)))) {
			return alSym("fail")
		} else if alEqual(op, 21) {
			acc1 := func() any {
				if (alEqual(conv, []any{[]any{36, 0, 3}}) && pairp(acc)) {
					prev := alHead(acc)
					if (alEqual(prev, []any{27, 0, 0}) || alEqual(prev, []any{163, 0, 0})) {
						return acc
					} else if (pairp(prev) &&
						alEqual(alHead(prev), 4) &&
						alEqual(nth(1, prev), 0) &&
						numberp(nth(2, prev)) &&
						((nth(2, prev) & 7) == 0)) {
						return alCons([]any{4, 0, alDiv(nth(2, prev), 8)}, alTail(acc))
					} else {
						return xaRevPrepend(conv, acc)
					}
				} else {
					return xaRevPrepend(conv, acc)
				}
			}()
			return xaBeX64LeafEmitInsts(alTail(xs), lm, conv, true, win64P, alCons(ins, acc1))
		} else if (alEqual(op, 7) || alEqual(op, 8)) {
			return xaBeX64LeafEmitInsts(
				alTail(xs),
				lm,
				conv,
				true,
				win64P,
				alCons([]any{7, alGet(lm, nth(1, ins))}, acc),
			)
		} else if (alEqual(op, 5) || alEqual(op, 6)) {
			return xaBeX64LeafEmitInsts(
				alTail(xs),
				lm,
				conv,
				nil,
				win64P,
				alCons([]any{5, nth(1, ins), alGet(lm, nth(2, ins))}, acc),
			)
		} else {
			return xaBeX64LeafEmitInsts(alTail(xs), lm, conv, nil, win64P, alCons(ins, acc))
		}
	}
}

// Emit the reachable blocks of blks (layout order) onto the reversed clone acc under their clone labels (lm also maps
// the entry to the clone entry label); 'fail on a whitelist failure.
func xaBeX64LeafEmitBlks(blks any, seen any, lm any, conv any, win64P any, acc any) any {
	if (blks == nil) {
		return acc
	} else if (alGet(seen, alHead(alHead(blks))) == nil) {
		return xaBeX64LeafEmitBlks(alTail(blks), seen, lm, conv, win64P, acc)
	} else {
		r := xaBeX64LeafEmitInsts(
			alTail(alHead(blks)),
			lm,
			conv,
			nil,
			win64P,
			alCons([]any{0, alGet(lm, alHead(alHead(blks)))}, acc),
		)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeX64LeafEmitBlks(alTail(blks), seen, lm, conv, win64P, r)
		}
	}
}

// Report whether the reversed clone racc ends (past trailing align16 padding) in a ret or jmp, so it can never run
// into the general trampoline laid out after it.
func xaBeX64LeafEndsP(racc any) any {
	if (racc == nil) {
		return nil
	} else if (alEqual(alHead(racc), []any{51}) || alEqual(alHead(racc), []any{191})) {
		return xaBeX64LeafEndsP(alTail(racc))
	} else {
		return (pairp(alHead(racc)) && (alEqual(alHead(alHead(racc)), 21) || alEqual(alHead(alHead(racc)), 7)))
	}
}

// Machine-level half of the leaf proof with Win64 volatile-register enforcement when `win64-p` is set.
func xaBeX64LeafCloneIrOpts(uIr any, flbl any, leafLbl any, pfx any, fixr any, retTy any, win64P any) any {
	ir := xaNormInsts(uIr)
	body0 := func() any { if (pairp(ir) && alEqual(alHead(ir), []any{0, flbl})) { return xaBeX64LeafStripGs224(xaBeX64LeafStripDbg(alTail(ir), nil), nil) }; return alSym("fail") }()
	lm := func() any { if alEq(body0, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafLabelMap(body0, flbl, pfx, map[any]any{}, map[any]any{}) }()
	sh := func() any { if (alEq(lm, alSym("fail")) || alTruthy(xaBeX64LeafRefsP(body0, flbl))) { return alSym("fail") }; return xaBeX64LeafStripHead(body0, fixr, nil, nil, xaBeX64LeafLabelTails(body0, map[any]any{})) }()
	body := func() any { if alEq(sh, alSym("fail")) { return alSym("fail") }; return alTail(sh) }()
	blks := func() any { if alEq(body, alSym("fail")) { return nil }; return xaBeX64LeafSplit(body, flbl, nil, nil) }()
	seen := func() any {
		if alEq(body, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeX64LeafReach(
				[]any{flbl},
				xaBeX64LeafBlkMap(blks, map[any]any{}),
				xaBeX64LeafNextMap(blks, map[any]any{}),
				lm,
				map[any]any{},
			)
		}
	}()
	r := func() any {
		if alEq(seen, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeX64LeafEmitBlks(
				blks,
				seen,
				alPut(lm, flbl, leafLbl),
				xaBeX64LeafRetConv(retTy),
				win64P,
				nil,
			)
		}
	}()
	fwd := func() any { if alEq(r, alSym("fail")) { return nil }; return reverse(r) }()
	if ((!(alEq(r, alSym("fail")))) &&
		alTruthy(xaBeX64LeafEndsP(r)) &&
		((!alTruthy(alHead(sh))) ||
			alTruthy(xaBeX64LeafR11DeadP(fwd, 11, xaBeX64LeafLabelTails(fwd, map[any]any{}), map[any]any{})))) {
		return fwd
	} else {
		return nil
	}
}

// SysV wrapper for `xa-be-x64-leaf-clone-ir-opts`.
func xaBeX64LeafCloneIr(uIr any, flbl any, leafLbl any, pfx any, fixr any, retTy any) any {
	return xaBeX64LeafCloneIrOpts(uIr, flbl, leafLbl, pfx, fixr, retTy, nil)
}

// Emit a SysV x86-64 --lib export-c trampoline with explicit `:on-error` sentinel that tries the leaf path first.
func xaBeX64EmitExportCTrampLeafErr(cSym any, alienFn any, params any, retTy any, onErr any, clone any) any {
	return xaBeX64LeafEmitTrampTd(cSym, alienFn, params, retTy, onErr, clone, nil)
}

// Emit a SysV x86-64 --lib export-c leaf-entry trampoline with default zero error sentinel.
func xaBeX64EmitExportCTrampLeaf(cSym any, alienFn any, params any, retTy any, clone any) any {
	return xaBeX64EmitExportCTrampLeafErr(cSym, alienFn, params, retTy, 0, clone)
}

// Report whether target descriptor td takes the leaf entry: all x86-64 --lib targets (Linux SysV, Android tc-r15, Win64).
func xaBeX64LeafTargetP(td any) any {
	return alOr((td == nil), func() any { return xaTgtX64P(td) })
}

// Leading entry label of compiled x86-64 IR list `ir` (skipping any leading alignment directives before `(0 lbl)`).
func xaBeX64LeafFirstLbl(ir any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && alEqual(alHead(alHead(ir)), 0) && stringp(nth(1, alHead(ir)))) {
		return nth(1, alHead(ir))
	} else if (pairp(alHead(ir)) && alTruthy(xaBeX64LeafInP(alHead(alHead(ir)), []any{50, 51, 191}))) {
		return xaBeX64LeafFirstLbl(alTail(ir))
	} else {
		return nil
	}
}

// Index compiled user function IR lists by entry label, pairing each with its AIR-L function: label -> (fn . ir).
func xaBeX64LeafIndex(funcs any, irs any, m any) any {
	if ((funcs == nil) || (irs == nil)) {
		return m
	} else {
		ir := alHead(irs)
		lbl := xaBeX64LeafFirstLbl(ir)
		return xaBeX64LeafIndex(
			alTail(funcs),
			alTail(irs),
			func() any { if stringp(lbl) { return alPut(m, lbl, alCons(alHead(funcs), ir)) }; return m }(),
		)
	}
}

// Tail-recursively emit each export's trampoline, emitting shared cold TC/gs helpers only when at least one declined
// export actually references them (`used-out-p`).
func xaBeX64EmitExportCTrampsLoopOpt(exps any, libPfx any, td any, fnLblMap any, idx any, outP any, acc any) any {
	return xaBeX64EmitExportCTrampsLoopOpt2(exps, libPfx, td, fnLblMap, idx, outP, nil, acc)
}

func xaBeX64EmitExportCTrampsLoopOpt2(exps any, libPfx any, td any, fnLblMap any, idx any, outP any, usedOutP any, acc any) any {
	if (exps == nil) {
		base := xaObjFlattenIrsRev(reverse(acc), nil)
		if (alTruthy(outP) && alTruthy(usedOutP)) {
			return xaAppendFast(
				base,
				xaBeX64TrampSharedHelpers(alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })),
			)
		} else {
			return base
		}
	} else {
		d := alHead(exps)
		flbl := xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap)
		lir := func() any { if (idx == nil) { return nil }; return xaFfiCstrLeafOrScalar(d, flbl, fnLblMap, idx, td) }()
		tir := func() any { if (lir == nil) { return xaBeX64EmitExportCTrampLblTdOpt(d, libPfx, flbl, td, outP) }; return lir }()
		return xaBeX64EmitExportCTrampsLoopOpt2(
			alTail(exps),
			libPfx,
			td,
			fnLblMap,
			idx,
			outP,
			alOr(usedOutP, func() any { return (lir == nil) }),
			alCons(tir, acc),
		)
	}
}

// Legacy wrapper for `xa-be-x64-emit-export-c-tramps-loop-opt`.
func xaBeX64EmitExportCTrampsLoop(exps any, libPfx any, td any, fnLblMap any, idx any, acc any) any {
	return xaBeX64EmitExportCTrampsLoopOpt(exps, libPfx, td, fnLblMap, idx, nil, acc)
}

// Emit the export-c trampolines of an x86-64 relocatable object for target td: on x86-64 Linux --lib objects every
// qualifying export gets the TC-free leaf entry in front of its general trampoline, and non-Win64 objects share
// outlined cold TC save/restore and `gs:` restore helpers across exports.
func xaBeX64EmitExportCTrampsTdData(exps any, libPfx any, td any, fnLblMap any, libP any, funcs any, irs any, modData any) any {
	outP := (pairp(exps) && (!((!(td == nil)) && alTruthy(xaTgtWin64AbiP(td)))))
	idx0 := func() any { if (alTruthy(libP) && alTruthy(xaBeX64LeafTargetP(td))) { return xaBeX64LeafIndex(funcs, irs, map[any]any{}) }; return nil }()
	md := func() any { if (alTruthy(idx0) && pairp(modData)) { return xaBeLeafModDataPack(modData) }; return nil }()
	idx := func() any { if (alTruthy(idx0) && alTruthy(md)) { return alPut(idx0, alSym("xa-leaf-mod-data"), md) }; return idx0 }()
	return xaBeX64EmitExportCTrampsLoopOpt(exps, libPfx, td, fnLblMap, idx, outP, nil)
}

func xaBeX64EmitExportCTrampsTd(exps any, libPfx any, td any, fnLblMap any, libP any, funcs any, irs any) any {
	return xaBeX64EmitExportCTrampsTdData(exps, libPfx, td, fnLblMap, libP, funcs, irs, nil)
}

// Run the machine-level leaf clone of the self-test function "f" (clone label .Lleaf_t) with tagged registers fixr.
func xaBeX64LeafStClone(ir any, fixr any, retTy any) any {
	return xaBeX64LeafCloneIr(ir, "f", ".Lleaf_t", ".Llf_t_", fixr, retTy)
}

// Run the AIR-L leaf proof on the first function of AIR module text src for FFI params and return type ret-ty.
func xaBeX64LeafStAir(src any, params any, retTy any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		panic(alCat("xa-be-x64-leaf-selftest: AIR parse failed: ", alStr(alTail(pr))))
	} else {
		return xaBeX64LeafAirOkP(alHead(xaAirModFuncs(alTail(pr))), params, retTy)
	}
}

// Self-test machine IR: the entry fixnum tag check of rdi, the body mid, then the cold trap block it guards.
func xaBeX64LeafStIr(mid any) any {
	return xaAppendFast(
		[]any{[]any{0, "f"}, []any{13, 7, 7}, []any{5, "ne", 9}},
		xaAppendFast(
			mid,
			[]any{
				[]any{0, 9},
				[]any{1, 6, 7},
				[]any{70, 11, 504},
				[]any{22, 4, 11},
				[]any{5, "be", "rt_sb_stack_err"},
				[]any{18, 5},
				[]any{1, 5, 4},
				[]any{9, "rt_err_i64_val"},
				[]any{75},
			},
		),
	)
}

// Self-test AIR-L text: a two-parameter counted loop whose header parameters come from entry-args and step-tail.
func xaBeX64LeafStLoopSrc(stepTail any, entryArgs any) any {
	return alCat("(air-module m (func f ((n val) (a val)) -> (val) (block entry ((n val) (a val)) (jump hd ", alCat(entryArgs, alCat(")) (block hd ((bn val) (ba val)) (= (w i64) (l.val.bits bn)) (= (c b1) (l.le w (i 0))) (br c done step))", alCat(" (block step () (= (w2 i64) (l.sub w (i 8))) (= (n2 val) (l.fix.word w2)) ", alCat(stepTail, ") (block done () (ret ba))))")))))
}

// Self-test AIR-L function record defining w twice (the AIR parser already rejects that text, so build it directly).
func xaBeX64LeafStRedefFn() any {
	return xaAirMkFn(
		"f",
		[]any{[]any{"x", "val", nil}},
		[]any{"val"},
		0,
		0,
		[]any{
			xaAirMkBlk(
				0,
				"entry",
				[]any{[]any{"x", "val", nil}},
				[]any{
					xaAirMkInst(
						[]any{[]any{"w", "i64"}},
						"l.val.bits",
						[]any{[]any{alSym("var"), "x"}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{"w", "i64"}},
						"l.add",
						[]any{[]any{alSym("var"), "w"}, []any{alSym("imm-i"), 8}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{"v", "val"}},
						"l.fix.word",
						[]any{[]any{alSym("var"), "w"}},
						nil,
						nil,
						nil,
					),
				},
				xaAirMkTerm("ret", []any{[]any{alSym("var"), "v"}}, nil, nil),
				nil,
			),
		},
		nil,
		nil,
		nil,
		nil,
	)
}

// Self-test AIR-L function record with two blocks named b1 (also built directly): entry jumps to b1 with its fixnum
// argument; the first b1 traps, the second takes one parameter and returns it.
func xaBeX64LeafStDupBlkFn() any {
	return xaAirMkFn(
		"f",
		[]any{[]any{"x", "val", nil}},
		[]any{"val"},
		0,
		0,
		[]any{
			xaAirMkBlk(
				0,
				"entry",
				[]any{[]any{"x", "val", nil}},
				nil,
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), "b1", []any{[]any{alSym("var"), "x"}}}},
					nil,
					nil,
				),
				nil,
			),
			xaAirMkBlk(
				1,
				"b1",
				nil,
				nil,
				xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "i64"}, []any{alSym("var"), "x"}}, nil, nil),
				nil,
			),
			xaAirMkBlk(
				2,
				"b1",
				[]any{[]any{"q", "val", nil}},
				nil,
				xaAirMkTerm("ret", []any{[]any{alSym("var"), "q"}}, nil, nil),
				nil,
			),
		},
		nil,
		nil,
		nil,
		nil,
	)
}

// Check each self-test case (name actual expected), raising on the first mismatch; returns the number checked.
func xaBeX64LeafStLoop(cases any, n any) any {
	if (cases == nil) {
		return n
	} else if alEqual(nth(1, alHead(cases)), nth(2, alHead(cases))) {
		return xaBeX64LeafStLoop(alTail(cases), alWrap((n + 1)))
	} else {
		panic(alCat("xa-be-x64-leaf-selftest: case ", alCat(nth(0, alHead(cases)), alCat(" got ", alStr(nth(1, alHead(cases)))))))
	}
}

// Built-in self-test of both leaf proofs on hand-built hostile inputs the backend never emits for real exports
// (stores, calls, gs:, callee-saved or stack registers, external or entry branches, live traps, flags a dropped check
// left that a later reader could see, a dropped stack guard's r11, colliding labels, raw immediates into val
// parameters, non-val signatures, duplicate blocks, non-fixnum returns). Returns "OK <n>" or raises.
func xaBeX64LeafSelftest() any {
	trap := []any{
		[]any{0, 9},
		[]any{1, 6, 7},
		[]any{70, 11, 504},
		[]any{22, 4, 11},
		[]any{5, "be", "rt_sb_stack_err"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{9, "rt_err_i64_val"},
		[]any{75},
	}
	head := []any{[]any{0, "f"}, []any{13, 7, 7}, []any{5, "ne", 9}}
	good := xaBeX64LeafStIr([]any{[]any{14, 0, 7, 8}, []any{150, 224, 0}, []any{21}})
	expGood := []any{[]any{0, ".Lleaf_t"}, []any{14, 0, 7, 8}, []any{36, 0, 3}, []any{21}}
	i64p := []any{alCons("x", "i64")}
	add1 := alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (l_0 i64) (l.val.bits x))", alCat(" (= (l_1 i64) (l.and l_0 (i 7))) (= (l_2 b1) (l.eq l_1 (i 0))) (br l_2 body_0 lb_1))", alCat(" (block lb_1 () (trap (sym i64) x)) (block body_0 () (= (l_4 i64) (l.add l_0 (i 8)))", " (= (v3 val) (l.fix.word l_4)) (ret v3))))")))
	retnil := alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const nil))", " (ret v3))))")
	rett := alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const t))", " (ret v3))))")
	ii := []any{alCons("n", "i64"), alCons("a", "i64")}
	ib := []any{alCons("n", "i64"), alCons("a", "bool")}
	cases := xaAppendFast(
		xaBeX64LeafSelftestCasesM(good, expGood, trap, head),
		xaBeX64LeafSelftestCasesA(add1, retnil, rett, i64p, ii, ib),
	)
	return alCat("OK ", alStr(xaBeX64LeafStLoop(cases, 0)))
}

// Machine-IR leaf-clone test cases for `xa-be-x64-leaf-selftest` (names starting with `M-`).
func xaBeX64LeafSelftestCasesM(good any, expGood any, trap any, head any) any {
	return []any{
		[]any{"M-ok", xaBeX64LeafStClone(good, []any{7}, "i64"), expGood},
		[]any{
			"M-ok-bool-ret",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{1, 0, 7}, []any{21}}), []any{7}, "bool"),
			[]any{
				[]any{0, ".Lleaf_t"},
				[]any{1, 0, 7},
				[]any{10, 0, 7},
				[]any{140, "ne", 0},
				[]any{141, 0},
				[]any{21},
			},
		},
		[]any{
			"M-store",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{3, 4, 0, 7}, []any{14, 0, 7, 8}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-call",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{9, "rt_x"}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-gs-load",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{70, 0, 8}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-gs-store",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{150, 216, 0}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-rbx-write",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{1, 3, 7}, []any{21}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-r12-read",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{1, 0, 12}, []any{21}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-rsp",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{12, 4, 8}, []any{21}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-push",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{18, 7}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-ext-jcc",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{5, "e", "rt_foo"}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-entry-loop",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{7, "f"}}), []any{7}, "i64"),
			nil,
		},
		[]any{"M-live-trap", xaBeX64LeafStClone(good, nil, "i64"), nil},
		[]any{
			"M-flags-after-drop",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{76, "e", 0, 1}, []any{21}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-fall-off",
			xaBeX64LeafStClone(xaAppendFast(head, []any{[]any{14, 0, 7, 8}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-idiv",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{66, 1}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-sse",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{95, 0, 7, 0}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-other-rip",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{16, 0, "rt_other"}, []any{21}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-rt-val-t",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{16, 0, "rt_val_t"}, []any{21}}), []any{7}, "i64"),
			[]any{[]any{0, ".Lleaf_t"}, []any{16, 0, "rt_val_t"}, []any{36, 0, 3}, []any{21}},
		},
		[]any{
			"M-short-jmp",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{10, 7, 0}, []any{8, 20}, []any{0, 20}, []any{14, 0, 7, 8}, []any{21}}),
				[]any{7},
				"i64",
			),
			[]any{
				[]any{0, ".Lleaf_t"},
				[]any{10, 7, 0},
				[]any{7, ".Llf_t_20"},
				[]any{0, ".Llf_t_20"},
				[]any{14, 0, 7, 8},
				[]any{36, 0, 3},
				[]any{21},
			},
		},
		[]any{
			"M-stack-guard",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{70, 11, 504},
						[]any{22, 4, 11},
						[]any{5, "be", "rt_sb_stack_err"},
						[]any{13, 7, 7},
						[]any{5, "ne", 9},
						[]any{14, 0, 7, 8},
						[]any{21},
					},
					trap,
				),
				[]any{7},
				"i64",
			),
			expGood,
		},
		[]any{
			"M-copy-check",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{1, 0, 7},
						[]any{13, 0, 7},
						[]any{5, "ne", 9},
						[]any{14, 0, 0, 8},
						[]any{21},
					},
					trap,
				),
				[]any{7},
				"i64",
			),
			[]any{[]any{0, ".Lleaf_t"}, []any{1, 0, 7}, []any{14, 0, 0, 8}, []any{36, 0, 3}, []any{21}},
		},
		[]any{
			"M-killed-copy",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{1, 7, 6},
						[]any{13, 7, 7},
						[]any{5, "ne", 9},
						[]any{14, 0, 7, 8},
						[]any{21},
					},
					trap,
				),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-r11-guard",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{1, 11, 7},
						[]any{70, 11, 504},
						[]any{22, 4, 11},
						[]any{5, "be", "rt_sb_stack_err"},
						[]any{13, 11, 7},
						[]any{5, "ne", 9},
						[]any{14, 0, 7, 8},
						[]any{21},
					},
					trap,
				),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-dup-label",
			xaBeX64LeafStClone(xaAppendFast(good, []any{[]any{0, 9}, []any{21}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-wrong-entry",
			xaBeX64LeafStClone(alCons([]any{0, "g"}, alTail(good)), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-dead-after-ret",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{14, 0, 7, 8}, []any{21}, []any{9, "rt_x"}, []any{51}, []any{0, 30}, []any{21}}),
				[]any{7},
				"i64",
			),
			[]any{[]any{0, ".Lleaf_t"}, []any{14, 0, 7, 8}, []any{36, 0, 3}, []any{21}, []any{51}},
		},
		[]any{
			"M-flags-after-mov",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{1, 0, 7}, []any{76, "e", 0, 1}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-after-lea",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{14, 0, 7, 8}, []any{140, "e", 0}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-after-lbl",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{0, 20}, []any{76, "e", 0, 1}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-varshift",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{57, 0}, []any{76, "e", 0, 1}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-shift-of-live",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{36, 7, 3}, []any{76, "o", 0, 1}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-shift-count0",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{36, 7, 64}, []any{140, "e", 0}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-ror-partial",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{137, 0, 3}, []any{140, "e", 0}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-killed-ok",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{1, 0, 7}, []any{22, 0, 1}, []any{76, "e", 0, 1}, []any{21}}),
				[]any{7},
				"i64",
			),
			[]any{
				[]any{0, ".Lleaf_t"},
				[]any{1, 0, 7},
				[]any{22, 0, 1},
				[]any{76, "e", 0, 1},
				[]any{36, 0, 3},
				[]any{21},
			},
		},
		[]any{
			"M-flags-sar-imul-ok",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{36, 7, 3}, []any{37, 7, 6}, []any{14, 0, 7, 8}, []any{21}}),
				[]any{7},
				"i64",
			),
			[]any{
				[]any{0, ".Lleaf_t"},
				[]any{36, 7, 3},
				[]any{37, 7, 6},
				[]any{14, 0, 7, 8},
				[]any{36, 0, 3},
				[]any{21},
			},
		},
		[]any{
			"M-flags-jmp-ok",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr(
					[]any{
						[]any{1, 0, 7},
						[]any{7, 20},
						[]any{51},
						[]any{0, 20},
						[]any{28, 7, 7},
						[]any{76, "e", 0, 1},
						[]any{21},
					},
				),
				[]any{7},
				"i64",
			),
			[]any{
				[]any{0, ".Lleaf_t"},
				[]any{1, 0, 7},
				[]any{7, ".Llf_t_20"},
				[]any{51},
				[]any{0, ".Llf_t_20"},
				[]any{28, 7, 7},
				[]any{76, "e", 0, 1},
				[]any{36, 0, 3},
				[]any{21},
			},
		},
		[]any{
			"M-flags-jmp-reader",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{1, 0, 7}, []any{7, 20}, []any{0, 20}, []any{76, "e", 0, 1}, []any{21}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-jmp-cycle",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr([]any{[]any{7, 20}, []any{0, 20}, []any{1, 0, 7}, []any{7, 20}}),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-flags-jmp-out",
			xaBeX64LeafStClone(xaBeX64LeafStIr([]any{[]any{7, "rt_x"}}), []any{7}, "i64"),
			nil,
		},
		[]any{
			"M-stack-after-mov",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{1, 11, 7},
						[]any{70, 11, 504},
						[]any{22, 4, 11},
						[]any{5, "be", "rt_sb_stack_err"},
						[]any{1, 0, 11},
						[]any{21},
					},
					trap,
				),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-stack-r11-read",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{70, 11, 504},
						[]any{22, 4, 11},
						[]any{5, "be", "rt_sb_stack_err"},
						[]any{1, 0, 11},
						[]any{21},
					},
					trap,
				),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-mixed-label",
			xaBeX64LeafStClone(
				xaBeX64LeafStIr(
					[]any{
						[]any{10, 7, 0},
						[]any{5, "e", "9"},
						[]any{14, 0, 7, 8},
						[]any{21},
						[]any{0, "9"},
						[]any{21},
					},
				),
				[]any{7},
				"i64",
			),
			nil,
		},
		[]any{
			"M-sse-reg-ok",
			xaBeX64LeafStClone([]any{[]any{0, "f"}, []any{86, 0, 1}, []any{21}}, nil, "f64"),
			[]any{[]any{0, ".Lleaf_t"}, []any{86, 0, 1}, []any{21}},
		},
		[]any{
			"M-win64-rdi-bad",
			xaBeX64LeafCloneIrOpts(
				[]any{[]any{0, "f"}, []any{1, 0, 7}, []any{21}},
				"f",
				".Lleaf_t",
				".Llf_t_",
				nil,
				"i64",
				true,
			),
			nil,
		},
		[]any{
			"M-win64-xmm6-bad",
			xaBeX64LeafCloneIrOpts(
				[]any{[]any{0, "f"}, []any{86, 0, 6}, []any{21}},
				"f",
				".Lleaf_t",
				".Llf_t_",
				nil,
				"f64",
				true,
			),
			nil,
		},
		[]any{
			"M-win64-ok",
			xaBeX64LeafCloneIrOpts(
				[]any{[]any{0, "f"}, []any{86, 0, 1}, []any{21}},
				"f",
				".Lleaf_t",
				".Llf_t_",
				nil,
				"f64",
				true,
			),
			[]any{[]any{0, ".Lleaf_t"}, []any{86, 0, 1}, []any{21}},
		},
		[]any{
			"M-dbg-transparent",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{0, "xdbg_f_0"},
						[]any{13, 7, 7},
						[]any{5, "ne", 9},
						[]any{0, "xdbg_f_1"},
						[]any{14, 0, 7, 8},
						[]any{21},
					},
					trap,
				),
				[]any{7},
				"i64",
			),
			expGood,
		},
		[]any{
			"M-stack-r11-def-ok",
			xaBeX64LeafStClone(
				xaAppendFast(
					[]any{
						[]any{0, "f"},
						[]any{70, 11, 504},
						[]any{22, 4, 11},
						[]any{5, "be", "rt_sb_stack_err"},
						[]any{4, 11, 0},
						[]any{79, 0, 11},
						[]any{21},
					},
					trap,
				),
				nil,
				"f64",
			),
			[]any{[]any{0, ".Lleaf_t"}, []any{4, 11, 0}, []any{79, 0, 11}, []any{21}},
		},
	}
}

// AIR-source leaf-verifier test cases for `xa-be-x64-leaf-selftest` (names starting with `A-`).
func xaBeX64LeafSelftestCasesA(add1 any, retnil any, rett any, i64p any, ii any, ib any) any {
	return []any{
		[]any{"A-add1", xaBeX64LeafStAir(add1, i64p, "i64"), true},
		[]any{
			"A-param-not-val",
			xaBeX64LeafStAir(
				alCat("(air-module m (func f ((x i64)) -> (val) (block entry ((x i64)) (= (v val) (l.fix.word x))", " (ret v))))"),
				i64p,
				"i64",
			),
			nil,
		},
		[]any{
			"A-ret-not-val",
			xaBeX64LeafStAir(
				alCat("(air-module m (func f ((x val)) -> (i64) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (ret w))))"),
				i64p,
				"bool",
			),
			nil,
		},
		[]any{"A-dup-block", xaBeX64LeafAirOkP(xaBeX64LeafStDupBlkFn(), i64p, "i64"), nil},
		[]any{"A-nil-ret-i64", xaBeX64LeafStAir(retnil, i64p, "i64"), nil},
		[]any{"A-nil-ret-bool", xaBeX64LeafStAir(retnil, i64p, "bool"), true},
		[]any{"A-t-ret-bool", xaBeX64LeafStAir(rett, i64p, "bool"), true},
		[]any{
			"A-loop-fixpoint",
			xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n a"), ii, "i64"),
			true,
		},
		[]any{
			"A-loop-bool-src",
			xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n a"), ib, "i64"),
			nil,
		},
		[]any{
			"A-raw-imm-src",
			xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n (i 5)"), ii, "i64"),
			nil,
		},
		[]any{
			"A-entry-edge",
			xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump entry n2 ba)", "n a"), ii, "i64"),
			nil,
		},
		[]any{"A-arity", xaBeX64LeafStAir(add1, ii, "i64"), nil},
		[]any{
			"A-call",
			xaBeX64LeafStAir(
				alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val))", " (= (r val) (call.rt (sym rt_add2) x x)) (ret r))))"),
				i64p,
				"bool",
			),
			nil,
		},
		[]any{
			"A-div",
			xaBeX64LeafStAir(
				alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (q i64) (l.sdiv w (i 16))) (= (v val) (l.fix.word q)) (ret v))))"),
				i64p,
				"i64",
			),
			nil,
		},
		[]any{"A-ssa-redef", xaBeX64LeafAirOkP(xaBeX64LeafStRedefFn(), i64p, "i64"), nil},
	}
}

// Emit a Win64 C-ABI 0-arg lifecycle wrapper saving all Win64 nonvol GPRs + xmm6..15 around call target and
// preserving the caller's GetLastError value across the runtime call (design 5.2: every C-callable entrypoint).
func xaBeX64Win64LifeWrap0(cSym any, rtSym any) any {
	a0 := xaBeX64Win64SaveXmms(
		6,
		[]any{
			[]any{12, 4, 216},
			[]any{18, 15},
			[]any{18, 14},
			[]any{18, 13},
			[]any{18, 12},
			[]any{18, 6},
			[]any{18, 7},
			[]any{18, 5},
			[]any{18, 3},
			[]any{0, cSym},
		},
	)
	a1 := func() any {
		__th_1 := a0
		__th_2 := alCons([]any{9, "GetLastError"}, __th_1)
		__th_3 := alCons([]any{3, 4, 192, 0}, __th_2)
		__th_4 := alCons([]any{9, rtSym}, __th_3)
		__th_5 := alCons([]any{3, 4, 200, 0}, __th_4)
		__th_6 := alCons([]any{2, 1, 4, 192}, __th_5)
		__th_7 := alCons([]any{9, "SetLastError"}, __th_6)
		return alCons([]any{2, 0, 4, 200}, __th_7)
	}()
	a2 := xaBeX64Win64RestoreXmms(6, a1)
	a3 := func() any {
		__th_1 := a2
		__th_2 := alCons([]any{11, 4, 216}, __th_1)
		__th_3 := alCons([]any{19, 15}, __th_2)
		__th_4 := alCons([]any{19, 14}, __th_3)
		__th_5 := alCons([]any{19, 13}, __th_4)
		__th_6 := alCons([]any{19, 12}, __th_5)
		__th_7 := alCons([]any{19, 6}, __th_6)
		__th_8 := alCons([]any{19, 7}, __th_7)
		__th_9 := alCons([]any{19, 5}, __th_8)
		__th_10 := alCons([]any{19, 3}, __th_9)
		return alCons([]any{21}, __th_10)
	}()
	return reverse(a3)
}

// Emit POSIX tc-r15 internal rt_lib_enter and rt_lib_run_init_on_tc (zero gs:/rdgsbase/wrgsbase/arch_prctl).
func xaBeX64EmitTcR15LibHelpers() any {
	return xaBeX64EmitPosixR15LibHelpers()
}

// Emit x86-64 library lifecycle wrappers for target descriptor td with optional R2 ext-bytes exports (`eb-p`).
func xaBeX64EmitLibLifecycleWrappersTdOpt(libPfx any, td any, ebP any) any {
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	tcR15P := alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })
	if alTruthy(win64P) {
		return xaAppendFast(
			[]any{[]any{0, alCat(pfx, "alien_abi_version")}, []any{4, 0, 1}, []any{21}},
			xaAppendFast(
				xaBeX64Win64LifeWrap0(alCat(pfx, "alien_lib_init"), "rt_lib_init"),
				xaAppendFast(
					xaBeX64Win64LifeWrap0(alCat(pfx, "alien_lib_thread_detach"), "rt_lib_thread_detach"),
					xaAppendFast(
						xaBeX64Win64LifeWrap0(alCat(pfx, "alien_lib_shutdown"), "rt_lib_shutdown"),
						xaAppendFast(
							xaBeX64Win64LifeWrap0(alCat(pfx, "alien_last_error"), "rt_lib_last_error"),
							xaBeX64EmitWin64LibHelpers(),
						),
					),
				),
			),
		)
	} else if alTruthy(tcR15P) {
		return xaAppendFast(
			xaAppendFast(
				func() any { if alTruthy(ebP) { return xaBeX64EmitEbLifecycleWrappers(pfx) }; return nil }(),
				[]any{
					[]any{0, alCat(pfx, "alien_abi_version")},
					[]any{4, 0, 1},
					[]any{21},
					[]any{0, alCat(pfx, "alien_lib_init")},
					[]any{7, "rt_lib_init"},
					[]any{0, alCat(pfx, "alien_lib_thread_detach")},
					[]any{7, "rt_lib_thread_detach"},
					[]any{0, alCat(pfx, "alien_lib_shutdown")},
					[]any{7, "rt_lib_shutdown"},
					[]any{0, alCat(pfx, "alien_last_error")},
					[]any{7, "rt_lib_last_error"},
				},
			),
			xaBeX64EmitPosixR15LibHelpers(),
		)
	} else {
		return xaBeX64EmitLibLifecycleWrappersOpt(libPfx, ebP)
	}
}

// Emit x86-64 library lifecycle wrappers for target descriptor td (SysV, Android-x64 tc-r15, Win64).
func xaBeX64EmitLibLifecycleWrappersTd(libPfx any, td any) any {
	return xaBeX64EmitLibLifecycleWrappersTdOpt(libPfx, td, true)
}

// Emit x86-64 standalone C main wrapper for target descriptor td (SysV, Android-x64 tc-r15, Win64).
func xaBeX64EmitX64CMainTd(entryFnLbl any, td any, nurseryBytes any) any {
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	tcR15P := alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })
	if alTruthy(win64P) {
		pro := xaBeX64Win64SaveXmms(
			6,
			[]any{
				[]any{12, 4, 216},
				[]any{18, 15},
				[]any{18, 14},
				[]any{18, 13},
				[]any{18, 12},
				[]any{18, 6},
				[]any{18, 7},
				[]any{18, 5},
				[]any{18, 3},
				[]any{0, "main"},
			},
		)
		a0 := xaAppendFast(
			reverse(pro),
			[]any{
				[]any{1, 5, 4},
				[]any{3, 4, 192, 1},
				[]any{3, 4, 200, 2},
				[]any{4, 7, 131072},
				[]any{9, "rt_pal_mmap_anon_raw"},
				[]any{10, 0, 0},
				[]any{5, "le", ".Lx64_cmain_fail"},
				[]any{1, 15, 0},
				[]any{3, 15, 0, 15},
				[]any{9, "rt_pal_stack_limit_raw"},
				[]any{71, 504, 0},
				[]any{2, 7, 4, 192},
				[]any{2, 6, 4, 200},
				[]any{4, 2, nurseryBytes},
				[]any{9, "rt_init_main_tc"},
				[]any{70, 12, 70016},
				[]any{70, 13, 70024},
				[]any{4, 3, 7},
				[]any{4, 14, 7},
				[]any{4, 11, 0},
				[]any{3, 4, 0, 11},
				[]any{20, 0},
				[]any{20, 0},
				[]any{9, "xa_init_program"},
			},
		)
		a1 := func() any { if (stringp(entryFnLbl) && (alLen(entryFnLbl) > 0)) { return xaAppendFast(a0, []any{[]any{9, "rt_freeze_const_globals"}, []any{9, entryFnLbl}}) }; return xaAppendFast(a0, []any{[]any{163, 0, 0}}) }()
		epiOk := reverse(xaBeX64Win64RestoreXmms(6, nil))
		epiFl := reverse(xaBeX64Win64RestoreXmms(6, nil))
		a2 := xaAppendFast(
			[]any{
				[]any{1, 11, 0},
				[]any{31, 11, 7},
				[]any{10, 11, 0},
				[]any{5, "ne", ".Lx64_cmain_zret"},
				[]any{36, 0, 3},
				[]any{7, ".Lx64_cmain_ret"},
				[]any{0, ".Lx64_cmain_zret"},
				[]any{163, 0, 0},
				[]any{0, ".Lx64_cmain_ret"},
				[]any{11, 4, 16},
			},
			xaAppendFast(
				epiOk,
				xaAppendFast(
					[]any{
						[]any{11, 4, 216},
						[]any{19, 15},
						[]any{19, 14},
						[]any{19, 13},
						[]any{19, 12},
						[]any{19, 6},
						[]any{19, 7},
						[]any{19, 5},
						[]any{19, 3},
						[]any{21},
						[]any{0, ".Lx64_cmain_fail"},
						[]any{4, 0, 1},
					},
					xaAppendFast(
						epiFl,
						[]any{
							[]any{11, 4, 216},
							[]any{19, 15},
							[]any{19, 14},
							[]any{19, 13},
							[]any{19, 12},
							[]any{19, 6},
							[]any{19, 7},
							[]any{19, 5},
							[]any{19, 3},
							[]any{21},
						},
					),
				),
			),
		)
		return xaAppendFast(a1, a2)
	} else if alTruthy(tcR15P) {
		a0 := []any{
			[]any{0, "main"},
			[]any{18, 3},
			[]any{18, 5},
			[]any{18, 12},
			[]any{18, 13},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 24},
			[]any{3, 4, 0, 7},
			[]any{3, 4, 8, 6},
			[]any{4, 7, 131072},
			[]any{9, "rt_pal_mmap_anon_raw"},
			[]any{10, 0, 0},
			[]any{5, "le", ".Lx64_cmain_fail"},
			[]any{1, 15, 0},
			[]any{3, 15, 0, 15},
			[]any{1, 0, 4},
			[]any{12, 0, 6291456},
			[]any{71, 504, 0},
			[]any{2, 7, 4, 0},
			[]any{2, 6, 4, 8},
			[]any{4, 2, nurseryBytes},
			[]any{9, "rt_init_main_tc"},
			[]any{70, 12, 70016},
			[]any{70, 13, 70024},
			[]any{4, 3, 7},
			[]any{4, 14, 7},
			[]any{20, 0},
			[]any{1, 5, 4},
			[]any{20, 0},
			[]any{9, "xa_init_program"},
		}
		a1 := func() any { if (stringp(entryFnLbl) && (alLen(entryFnLbl) > 0)) { return xaAppendFast(a0, []any{[]any{9, "rt_freeze_const_globals"}, []any{9, entryFnLbl}}) }; return xaAppendFast(a0, []any{[]any{163, 0, 0}}) }()
		a2 := []any{
			[]any{1, 11, 0},
			[]any{31, 11, 7},
			[]any{10, 11, 0},
			[]any{5, "ne", ".Lx64_cmain_zret"},
			[]any{36, 0, 3},
			[]any{7, ".Lx64_cmain_ret"},
			[]any{0, ".Lx64_cmain_zret"},
			[]any{163, 0, 0},
			[]any{0, ".Lx64_cmain_ret"},
			[]any{11, 4, 40},
			[]any{19, 15},
			[]any{19, 14},
			[]any{19, 13},
			[]any{19, 12},
			[]any{19, 5},
			[]any{19, 3},
			[]any{21},
			[]any{0, ".Lx64_cmain_fail"},
			[]any{4, 0, 1},
			[]any{11, 4, 24},
			[]any{19, 15},
			[]any{19, 14},
			[]any{19, 13},
			[]any{19, 12},
			[]any{19, 5},
			[]any{19, 3},
			[]any{21},
		}
		return xaAppendFast(a1, a2)
	} else {
		return xaBeX64EmitX64CMain(entryFnLbl, nurseryBytes)
	}
}

// Resolve an Alien function name to its AIR label string using fn-lbl-map (with xfn_ fallback).
func xaBeX64ResolveCbLbl(fnName any, fnLblMap any) any {
	s := alStr(fnName)
	h1 := func() any { if (fnLblMap == nil) { return nil }; return xaSbGet(s, fnLblMap) }()
	if (!(h1 == nil)) {
		return alHead(alTail(h1))
	} else {
		s2 := alCat("xfn_", s)
		h2 := func() any { if (fnLblMap == nil) { return nil }; return xaSbGet(s2, fnLblMap) }()
		if (!(h2 == nil)) {
			return alHead(alTail(h2))
		} else {
			return s2
		}
	}
}

// Normalize frozen ffi-callback params shaped (name ty) or (name . ty) into (name . ty) pairs for every marshaller.
func xaBeX64CbNormParams(params any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		p := alHead(params)
		return xaBeX64CbNormParams(
			alTail(params),
			alCons(func() any { if pairp(p) { return alCons(alHead(p), alSym(xaBeX64ParamFty(p))) }; return p }(), acc),
		)
	}
}

// Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors ((cb-label alien-fn params ret-ty) ...).
func xaBeX64EmitCallbackTrampsLoop(cbs any, tgtDesc any, fnLblMap any, acc any) any {
	if (cbs == nil) {
		return reverse(acc)
	} else {
		cb := alHead(cbs)
		cbLbl := alStr(nth(0, cb))
		afn := nth(1, cb)
		params := xaBeX64CbNormParams(nth(2, cb), nil)
		retTy := alStr(nth(3, cb))
		flbl := xaBeX64ResolveCbLbl(afn, fnLblMap)
		decl := []any{alSym("export-c"), cbLbl, afn, params, retTy}
		tir := xaBeX64EmitExportCTrampLblTd(decl, "", flbl, tgtDesc)
		return xaBeX64EmitCallbackTrampsLoop(alTail(cbs), tgtDesc, fnLblMap, xaRevPrepend(tir, acc))
	}
}

// Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors.
func xaBeX64EmitCallbackTramps(cbs any, tgtDesc any, fnLblMap any) any {
	if (cbs == nil) {
		return nil
	} else {
		return xaBeX64EmitCallbackTrampsLoop(cbs, tgtDesc, fnLblMap, nil)
	}
}

// Opcode of a 16-byte baseline SSE/SSE2 register-register vector binop, or nil when handled by a multi-op helper.
func xaBeX64VBinopOpc16(opstr any, ety any) any {
	if alEqual(opstr, "v.add") {
		if alEqual(ety, "f64") {
			return 99
		} else if alEqual(ety, "f32") {
			return 169
		} else if alEqual(ety, "i32") {
			return 154
		} else if alEqual(ety, "i64") {
			return 192
		} else if alEqual(ety, "i8") {
			return 179
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.sub") {
		if alEqual(ety, "f64") {
			return 194
		} else if alEqual(ety, "f32") {
			return 198
		} else if alEqual(ety, "i32") {
			return 199
		} else if alEqual(ety, "i64") {
			return 193
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.mul") {
		if alEqual(ety, "f64") {
			return 100
		} else if alEqual(ety, "f32") {
			return 170
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.div") {
		if alEqual(ety, "f64") {
			return 208
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.min") {
		if alEqual(ety, "f32") {
			return 200
		} else if alEqual(ety, "f64") {
			return 201
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.max") {
		if alEqual(ety, "f32") {
			return 202
		} else if alEqual(ety, "f64") {
			return 203
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.cmpeq") {
		if alEqual(ety, "i8") {
			return 82
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.cmpgt") {
		if alEqual(ety, "i8") {
			return 181
		} else if alEqual(ety, "i32") {
			return 204
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.or") {
		return 83
	} else if alEqual(opstr, "v.and") {
		return 195
	} else if alEqual(opstr, "v.xor") {
		return 168
	} else {
		return nil
	}
}

// Register-resident `v.sqrt` of a `(vec f64 2)` or `(vec f64 4)`: one `sqrtpd dst, src` (16 bytes) or AVX `vsqrtpd
// ymm_dst, ymm_src` (32 bytes, MIR 214), whose destination is write-only, so every register pair (aliased or not) is
// exact; nil when either side is spilled.
func xaBeX64VFastSqrt(srcOp any, d0Xloc any, d0Ty any, locMap any, vmap any, fr any, st any) any {
	dx := xaBeX64OpXmmId(d0Xloc)
	sx := xaBeX64VOpXid(srcOp, locMap, vmap, fr)
	tb := xaBeX64VBytes(d0Ty)
	if ((dx < 0) || (sx < 0)) {
		return nil
	} else if (tb == 16) {
		return xaBeX64Emit([]any{209, dx, sx}, st)
	} else if ((tb == 32) && alEqual(nth(0, xaBeX64VecInfo(d0Ty)), "f64")) {
		return xaBeX64Emit([]any{214, dx, sx}, st)
	} else {
		return nil
	}
}

// Memory-staged `v.sqrt` of a `(vec f64 2)` in any location: the source loads all 128 bits into the destination
// register (a spilled destination borrows a saved XMM temporary), `sqrtpd` runs in place and the result is stored.
func xaBeX64EmitVSqrtMem(d0Xloc any, srcOp any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dx := xaBeX64OpXmmId(d0Xloc)
	tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
	tmp0 := xaBeX64FrTmp0(fr)
	s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSaveOp(fr, 98, tmp0, tx, st) }; return st }()
	s1 := func() any {
		__th_1 := s0
		__th_2 := xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{209, tx, tx}, __th_2)
		return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
	}()
	if (dx < 0) {
		return xaBeX64EmitXmmTmpRestOp(fr, 97, tx, tmp0, s1)
	} else {
		return s1
	}
}

// Address form of `base + off + disp` for a register-resident v.load / v.store from the base and offset GPR ids `bg`
// / `og` (-1 outside the general registers), whether the base is a variable (`b-var`), the offset's operand tag
// `otag`, the immediate offset with the tail displacement folded in (`oimm`, nil unless `otag` is 'imm-i) and that
// displacement `d0`: 'imm (GPR base + disp) or 'imm-r11 (spilled base loaded into r11), 'sib or 'sib-swap (GPR base and
// index, swapped for an rsp index), 'b11 or 'b11-swap (spilled base in r11 beside a GPR index), 'o11 (spilled offset in
// r11 as the index), or nil when no form applies. The emitter (xa-be-x64-v-mem-addr) and the AVX2 dual-width check
// (xa-be-x64-wide-unlowered-p) share this decision, so they cannot disagree.
func xaBeX64VMemForm(bg int64, og int64, bVar any, otag any, oimm any, d0 any) any {
	if (!(oimm == nil)) {
		if (!alTruthy(xaBeX64I32Fits(oimm))) {
			return nil
		} else if (bg >= 0) {
			return alSym("imm")
		} else if alTruthy(bVar) {
			return alSym("imm-r11")
		} else {
			return nil
		}
	} else if (!(alEq(otag, alSym("var")) && alTruthy(xaBeX64I32Fits(d0)))) {
		return nil
	} else if ((bg >= 0) && (og >= 0)) {
		if (!(og == 4)) {
			return alSym("sib")
		} else if (!(bg == 4)) {
			return alSym("sib-swap")
		} else {
			return nil
		}
	} else if ((og >= 0) && alTruthy(bVar)) {
		if (og == 4) {
			return alSym("b11-swap")
		} else {
			return alSym("b11")
		}
	} else if (bg >= 0) {
		return alSym("o11")
	} else {
		return nil
	}
}

// Address `base + off + disp` of a register-resident v.load / v.store (`ext`: nil or the `((imm-i disp))` tail
// xa-be-x64-vsib-fold-fn appends) as `(list base idx disp sc st)` in the form xa-be-x64-v-mem-form picks: an immediate
// offset folds into disp (idx -1, a base+disp access), a GPR offset is the SIB index (an rsp index trades places with
// the base), and one spilled base or offset loads into scratch r11 first. nil when neither form applies (the
// memory-staged lowering takes over).
func xaBeX64VMemAddr(opBase any, opOff any, ext any, locMap any, vmap any, fr any, st any) any {
	d0 := xaBeX64VExtDisp(ext)
	bg := xaBeX64SelOpGpr(opBase, locMap, vmap, fr)
	og := xaBeX64SelOpGpr(opOff, locMap, vmap, fr)
	oimm := func() any { if alEq(xaAirVOpTag(opOff), alSym("imm-i")) { return (d0 + xaAirVOpArg1(opOff)) }; return nil }()
	form := xaBeX64VMemForm(bg, og, alEq(xaAirVOpTag(opBase), alSym("var")), xaAirVOpTag(opOff), oimm, d0)
	if (form == nil) {
		return nil
	} else if alEq(form, alSym("imm")) {
		return []any{bg, -1, oimm, 0, st}
	} else if alEq(form, alSym("imm-r11")) {
		return []any{11, -1, oimm, 0, xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, nil, st)}
	} else if alEq(form, alSym("sib")) {
		return []any{bg, og, d0, 0, st}
	} else if alEq(form, alSym("sib-swap")) {
		return []any{og, bg, d0, 0, st}
	} else if alEq(form, alSym("b11")) {
		return []any{11, og, d0, 0, xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, nil, st)}
	} else if alEq(form, alSym("b11-swap")) {
		return []any{og, 11, d0, 0, xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, nil, st)}
	} else {
		return []any{bg, 11, d0, 0, xaBeX64LoadOpGpr(opOff, 11, locMap, vmap, fr, nil, nil, st)}
	}
}

// GPR id of operand `op` under an allocation (`vmap`: AIR name -> vreg id, `loc-map`: vreg id -> location), -1 for a
// constant or a value outside the general registers: xa-be-x64-sel-op-gpr before the frame exists.
func xaBeX64RaOpGpr(op any, vmap any, locMap any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		vid := xaAirRaVmapGet(vmap, xaAirVOpArg1(op))
		loc := func() any { if (vid == nil) { return nil }; return alGet(locMap, vid) }()
		if stringp(loc) {
			return xaBeX64GprId(loc)
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// XMM id of operand `op` under an allocation (as xa-be-x64-ra-op-gpr): -1 for a constant or a value placed outside
// the vector registers, -2 for a variable with no location at all.
func xaBeX64RaOpXmm(op any, vmap any, locMap any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		vid := xaAirRaVmapGet(vmap, xaAirVOpArg1(op))
		loc := func() any { if (vid == nil) { return nil }; return alGet(locMap, vid) }()
		if (loc == nil) {
			return -2
		} else if stringp(loc) {
			return xaBeX64XmmId(loc)
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// True when 256-bit instruction `ins` of AIR-L function data `valtbl` has no register-resident lowering under the
// allocation (`vmap`, `loc-map`), mirroring the fast path's failure tests (xa-be-x64-emit-v-fast): a vector operand or
// result outside the vector registers, a v.load / v.store without an address form (xa-be-x64-v-mem-form: both its
// base and its variable offset outside the general registers, say), an add / sub / mul / div / xor / or without a VEX
// form for its lane type, a broadcast without a register-resident form (xa-be-x64-wide-bcast-bad-p), or any other
// 256-bit op (none occurs in a dual-width arm, so it fails safe). Non-256-bit instructions are never reported.
func xaBeX64WideInstBadP(ins any, valtbl any, vmap any, locMap any) any {
	opstr := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	d0Ty := func() any { if pairp(ds) { return xaAirVDstType(alHead(ds)) }; return nil }()
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	if (!((alLen(opstr) > 2) && (alAt(opstr, 0) == 118) && (alAt(opstr, 1) == 46))) {
		return nil
	} else if (!(alTruthy(xaBeX64VWideInstP(opstr, args, d0Ty, valtbl)))) {
		return nil
	} else if (alEqual(opstr, "v.extract") &&
		pairp(d0Ty) &&
		alEq(alHead(d0Ty), alSym("vec")) &&
		(xaBeX64VBytes(d0Ty) == 16)) {
		k := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpArg1(nth(1, rem)) }; return -1 }()
		return ((!pairp(rem)) ||
			(xaBeX64RaOpXmm(alHead(rem), vmap, locMap) < 0) ||
			(!(alEqual(k, 0) || alEqual(k, 1))))
	} else if alEqual(opstr, "v.movemask") {
		return alOr(
			(!pairp(rem)),
			func() any {
				return alOr(
					(xaBeX64RaOpXmm(alHead(rem), vmap, locMap) < 0),
					func() any {
						return func() any {
							ety := nth(0, xaBeX64VecInfo(xaAirVOpType(alHead(rem), valtbl)))
							return (!(alEqual(ety, "i8") || alEqual(ety, "i32") || alEqual(ety, "f64")))
						}()
					},
				)
			},
		)
	} else if (pairp(ds) &&
		(xaBeX64RaOpXmm([]any{alSym("var"), xaAirVDstName(alHead(ds))}, vmap, locMap) == -1)) {
		return true
	} else if alEqual(opstr, "v.load") {
		return xaBeX64WideMemBadP(rem, alTail(alTail(rem)), vmap, locMap)
	} else if alEqual(opstr, "v.store") {
		return alOr(
			(!pairp(alTail(alTail(rem)))),
			func() any {
				return alOr(
					(xaBeX64RaOpXmm(nth(2, rem), vmap, locMap) < 0),
					func() any {
						return xaBeX64WideMemBadP(rem, alTail(alTail(alTail(rem))), vmap, locMap)
					},
				)
			},
		)
	} else if (alEqual(opstr, "v.add") ||
		alEqual(opstr, "v.sub") ||
		alEqual(opstr, "v.mul") ||
		alEqual(opstr, "v.div") ||
		alEqual(opstr, "v.cmpeq") ||
		alEqual(opstr, "v.cmpgt") ||
		alEqual(opstr, "v.xor") ||
		alEqual(opstr, "v.or")) {
		return ((!pairp(alTail(args))) ||
			(xaBeX64RaOpXmm(nth(0, args), vmap, locMap) < 0) ||
			(xaBeX64RaOpXmm(nth(1, args), vmap, locMap) < 0) ||
			(xaBeX64VBinopOpc(opstr, nth(0, xaBeX64VecInfo(d0Ty)), 32) == nil))
	} else if alEqual(opstr, "v.fma") {
		return ((!pairp(alTail(alTail(args)))) ||
			(xaBeX64RaOpXmm(nth(0, args), vmap, locMap) < 0) ||
			(xaBeX64RaOpXmm(nth(1, args), vmap, locMap) < 0) ||
			(xaBeX64RaOpXmm(nth(2, args), vmap, locMap) < 0) ||
			(!(alEqual(nth(0, xaBeX64VecInfo(d0Ty)), "f64") || alEqual(nth(0, xaBeX64VecInfo(d0Ty)), "f32"))))
	} else if alEqual(opstr, "v.sqrt") {
		return ((!pairp(rem)) || (xaBeX64RaOpXmm(alHead(rem), vmap, locMap) < 0))
	} else if alEqual(opstr, "v.pack") {
		return ((!pairp(alTail(rem))) ||
			(xaBeX64RaOpXmm(nth(0, rem), vmap, locMap) < 0) ||
			(xaBeX64RaOpXmm(nth(1, rem), vmap, locMap) < 0))
	} else if alEqual(opstr, "v.extract") {
		return ((!pairp(rem)) || (xaBeX64RaOpXmm(alHead(rem), vmap, locMap) < 0))
	} else if alEqual(opstr, "v.broadcast") {
		return xaBeX64WideBcastBadP(rem, d0Ty, vmap, locMap)
	} else {
		return true
	}
}

// True when a 256-bit `v.broadcast` of the scalar operand `(car rem)` into `d0-ty` has no register-resident lowering
// under the allocation, mirroring the 32-byte cases of xa-be-x64-v-fast-broadcast: a zero splat always lowers, an
// `f64` lane takes a variable (in a register or a slot) or a literal, an `f32` lane a variable, an `i32` / `i64` lane a
// variable or an integer literal (through r11 when not in a general register), and an `i8` lane only a scalar held in a
// general register.
func xaBeX64WideBcastBadP(rem any, d0Ty any, vmap any, locMap any) any {
	if (!pairp(rem)) {
		return true
	} else {
		src := alHead(rem)
		tag := xaAirVOpTag(src)
		ety := nth(0, xaBeX64VecInfo(d0Ty))
		if ((alEq(tag, alSym("imm-i")) && alEqual(xaAirVOpArg1(src), 0)) ||
			(alEq(tag, alSym("imm-f")) && alEqual(xaAirVOpArg1(src), "0.0"))) {
			return nil
		} else if alEqual(ety, "f64") {
			return (!(alEq(tag, alSym("var")) || alEq(tag, alSym("imm-f"))))
		} else if alEqual(ety, "f32") {
			return (!(alEq(tag, alSym("var"))))
		} else if (alEqual(ety, "i32") || alEqual(ety, "i64")) {
			return (!(alEq(tag, alSym("var")) || alEq(tag, alSym("imm-i"))))
		} else if alEqual(ety, "i8") {
			return (xaBeX64RaOpGpr(src, vmap, locMap) < 0)
		} else {
			return true
		}
	}
}

// True when the base and offset `rem` (then tail `ext`) of a 256-bit v.load / v.store have no address form
// (xa-be-x64-v-mem-form) under the allocation.
func xaBeX64WideMemBadP(rem any, ext any, vmap any, locMap any) any {
	if (!(pairp(rem) && pairp(alTail(rem)))) {
		return true
	} else {
		ob := nth(0, rem)
		oo := nth(1, rem)
		d0 := xaBeX64VExtDisp(ext)
		oimm := func() any { if alEq(xaAirVOpTag(oo), alSym("imm-i")) { return (d0 + xaAirVOpArg1(oo)) }; return nil }()
		return (xaBeX64VMemForm(
			xaBeX64RaOpGpr(ob, vmap, locMap),
			xaBeX64RaOpGpr(oo, vmap, locMap),
			alEq(xaAirVOpTag(ob), alSym("var")),
			xaAirVOpTag(oo),
			oimm,
			d0,
		) == nil)
	}
}

// True when some 256-bit value of AIR-L function `air-fn` (a block parameter included, which moves on edges as a
// "ymmN" register) is placed outside the vector registers, or some 256-bit instruction has no register-resident
// lowering (xa-be-x64-wide-inst-bad-p), under the allocation (`vmap`, `loc-map`): a dual-width AVX2 function must then
// drop its 256-bit arms (xa-be-x64-ra-remat-ipra) instead of failing to compile.
func xaBeX64WideUnloweredP(airFn any, vmap any, locMap any) any {
	blocks := xaAirFnBlocks(airFn)
	valtbl := xaAirFnValtbl(airFn)
	return alOr(
		xaBeX64WideSpillLoop(
			func() any { if (valtbl == nil) { return nil }; return mapKeys(valtbl) }(),
			valtbl,
			vmap,
			locMap,
		),
		func() any {
			return xaBeX64WideUnloweredBlks(blocks, 0, alLen(blocks), valtbl, vmap, locMap)
		},
	)
}

// True when a 256-bit value among the names `ns` has a location outside the vector registers.
func xaBeX64WideSpillLoop(ns any, valtbl any, vmap any, locMap any) any {
	if (ns == nil) {
		return nil
	} else if (alTruthy(xaBeX64WideTyP(xaAirVValType(alHead(ns), valtbl))) &&
		(xaBeX64RaOpXmm([]any{alSym("var"), alHead(ns)}, vmap, locMap) == -1)) {
		return true
	} else {
		return xaBeX64WideSpillLoop(alTail(ns), valtbl, vmap, locMap)
	}
}

// Scan of xa-be-x64-wide-unlowered-p over blocks b..nb-1.
func xaBeX64WideUnloweredBlks(blocks any, b int64, nb int64, valtbl any, vmap any, locMap any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaBeX64WideUnloweredInsts(xaAirBlkInsts(alVecRef(blocks, b)), 0, valtbl, vmap, locMap)) {
		return true
	} else {
		return xaBeX64WideUnloweredBlks(blocks, alWrap((b + 1)), nb, valtbl, vmap, locMap)
	}
}

// Scan of xa-be-x64-wide-unlowered-p over the instructions i.. of one block.
func xaBeX64WideUnloweredInsts(insts any, i int64, valtbl any, vmap any, locMap any) any {
	if (i >= alLen(insts)) {
		return nil
	} else if alTruthy(xaBeX64WideInstBadP(alVecRef(insts, i), valtbl, vmap, locMap)) {
		return true
	} else {
		return xaBeX64WideUnloweredInsts(insts, alWrap((i + 1)), valtbl, vmap, locMap)
	}
}

// SIB vector move kind (xa-enc-vsib-raw) of a `tb`-byte vector with float lanes `fl`: 0 movupd, 1 movdqu, 2 vmovupd,
// 3 vmovdqu.
func xaBeX64VKind(tb any, fl any) any {
	return alWrap((func() any { if (tb == 32) { return 2 }; return 0 }() + func() any { if alTruthy(fl) { return 0 }; return 1 }()))
}

// Displacement of a folded vector address tail (nil or `((imm-i disp))`, see xa-be-x64-vsib-fold-fn), else 0.
func xaBeX64VExtDisp(ext any) any {
	if pairp(ext) {
		return xaAirVOpArg1(alHead(ext))
	} else {
		return 0
	}
}

// Emit a vector move of XMM/YMM register `x` for address `ad` (xa-be-x64-v-mem-addr): the base+disp opcode `opc`, or
// the SIB form of kind `k` (210 load, or 211 store when `st-p`; xa-enc-vsib-raw). nil when there is no address.
func xaBeX64VMemEmit(ad any, opc any, x any, k any, stP any) any {
	if (ad == nil) {
		return nil
	} else if (nth(1, ad) < 0) {
		return xaBeX64Emit(
			func() any { if alTruthy(stP) { return []any{opc, nth(0, ad), nth(2, ad), x} }; return []any{opc, x, nth(0, ad), nth(2, ad)} }(),
			nth(4, ad),
		)
	} else if alTruthy(stP) {
		return xaBeX64Emit([]any{211, nth(0, ad), nth(1, ad), x, nth(2, ad), nth(3, ad), k}, nth(4, ad))
	} else {
		return xaBeX64Emit([]any{210, x, nth(0, ad), nth(1, ad), nth(2, ad), nth(3, ad), k}, nth(4, ad))
	}
}

// Resolve a register-resident SIMD address (xa-be-x64-v-mem-addr) to `(list base-reg disp st)` for an op with only a
// base+disp memory form (the widening loads): a SIB address is first summed into scratch r11 with one lea.
func xaBeX64VAddr(opBase any, opOff any, ext any, locMap any, vmap any, fr any, st any) any {
	ad := xaBeX64VMemAddr(opBase, opOff, ext, locMap, vmap, fr, st)
	if (ad == nil) {
		return nil
	} else if (nth(1, ad) < 0) {
		return []any{nth(0, ad), nth(2, ad), nth(4, ad)}
	} else {
		return []any{
			11,
			0,
			xaBeX64Emit([]any{148, 11, nth(0, ad), nth(1, ad), nth(3, ad), nth(2, ad)}, nth(4, ad)),
		}
	}
}

// Baseline SSE2 4-wide `i32` multiply (pmuludq + pshufd + punpckldq, zero SSE4.1): dx = ax * bx (mod 2^32).
// Uses `dx` as the second working register when `dx` aliases neither input, so only `xmm15` (free scratch) is needed.
func xaBeX64VFastI32Mul(dx any, ax any, bx any, fr any, st any) any {
	reuseDx := ((!(dx == ax)) && (!(dx == bx)))
	t0 := xaBeX64PickXmmTemp(fr, []any{dx, ax, bx})
	t1 := func() any { if alTruthy(reuseDx) { return dx }; return xaBeX64PickXmmTemp(fr, []any{dx, ax, bx, t0}) }()
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	s0 := xaBeX64EmitXmmTmpSave(fr, 5, tmp0, t0, st)
	s1 := func() any { if alTruthy(reuseDx) { return s0 }; return xaBeX64EmitXmmTmpSave(fr, 5, tmp1, t1, s0) }()
	s2 := func() any {
		__th_1 := s1
		__th_2 := xaBeX64Emit([]any{155, t0, ax, 245}, __th_1)
		__th_3 := xaBeX64Emit([]any{155, t1, bx, 245}, __th_2)
		__th_4 := xaBeX64Emit([]any{205, t0, t1}, __th_3)
		__th_5 := xaBeX64Emit([]any{152, t1, ax}, __th_4)
		__th_6 := xaBeX64Emit([]any{205, t1, bx}, __th_5)
		__th_7 := xaBeX64Emit([]any{155, t1, t1, 8}, __th_6)
		__th_8 := xaBeX64Emit([]any{155, t0, t0, 8}, __th_7)
		return xaBeX64Emit([]any{206, t1, t0}, __th_8)
	}()
	s3 := func() any {
		if alTruthy(reuseDx) {
			return s2
		} else {
			__th_1 := s2
			__th_2 := xaBeX64Emit([]any{152, dx, t1}, __th_1)
			return xaBeX64EmitXmmTmpRest(fr, t1, 5, tmp1, __th_2)
		}
	}()
	return xaBeX64EmitXmmTmpRest(fr, t0, 5, tmp0, s3)
}

// Baseline SSE2 4-wide signed `i32` min (`min-p = t`) or max (`min-p = nil`) via pcmpgtd + pxor + pand (zero SSE4.1).
// Commutes operands when `dx == bx` so only a single scratch register (`xmm15`, free) is needed with zero spills.
func xaBeX64VFastI32Minmax(minP any, dx any, ax any, bx any, fr any, st any) any {
	if (ax == bx) {
		if (dx == ax) {
			return st
		} else {
			return xaBeX64Emit([]any{152, dx, ax}, st)
		}
	} else {
		a := func() any { if (dx == bx) { return bx }; return ax }()
		b := func() any { if (dx == bx) { return ax }; return bx }()
		t0 := xaBeX64PickXmmTemp(fr, []any{dx, a, b})
		tmp0 := xaBeX64FrTmp0(fr)
		s0 := xaBeX64EmitXmmTmpSave(fr, 5, tmp0, t0, st)
		s1 := func() any {
			if alTruthy(minP) {
				__th_1 := s0
				__th_2 := xaBeX64Emit([]any{152, t0, b}, __th_1)
				return xaBeX64Emit([]any{204, t0, a}, __th_2)
			} else {
				__th_1 := s0
				__th_2 := xaBeX64Emit([]any{152, t0, a}, __th_1)
				return xaBeX64Emit([]any{204, t0, b}, __th_2)
			}
		}()
		s2 := func() any { if (dx == a) { return s1 }; return xaBeX64Emit([]any{152, dx, a}, s1) }()
		s3 := func() any {
			__th_1 := s2
			__th_2 := xaBeX64Emit([]any{168, dx, b}, __th_1)
			__th_3 := xaBeX64Emit([]any{195, dx, t0}, __th_2)
			return xaBeX64Emit([]any{168, dx, b}, __th_3)
		}()
		return xaBeX64EmitXmmTmpRest(fr, t0, 5, tmp0, s3)
	}
}

// Register-resident 16-byte `v.broadcast` for i8, i32, i64, f32, and f64 using baseline SSE2 instructions.
func xaBeX64VFastBroadcast16(ety any, srcOp any, dx any, locMap any, vmap any, fr any, st any) any {
	tag := xaAirVOpTag(srcOp)
	if alEqual(ety, "i8") {
		sg := xaBeX64SelOpGpr(srcOp, locMap, vmap, fr)
		if (sg < 0) {
			return nil
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{1, 11, sg}, __th_1)
			__th_3 := xaBeX64Emit([]any{31, 11, 255}, __th_2)
			__th_4 := xaBeX64Emit([]any{77, 11, 11, 16843009}, __th_3)
			__th_5 := xaBeX64Emit([]any{79, dx, 11}, __th_4)
			return xaBeX64Emit([]any{155, dx, dx, 0}, __th_5)
		}
	} else if (alEqual(ety, "i32") || alEqual(ety, "i64")) {
		sg := xaBeX64SelOpGpr(srcOp, locMap, vmap, fr)
		shuf := func() any { if alEqual(ety, "i32") { return 0 }; return 68 }()
		if (sg >= 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{79, dx, sg}, __th_1)
			return xaBeX64Emit([]any{155, dx, dx, shuf}, __th_2)
		} else if (alEq(tag, alSym("var")) || alEq(tag, alSym("imm-i"))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(srcOp, 11, locMap, vmap, fr, nil, nil, __th_1)
			__th_3 := xaBeX64Emit([]any{79, dx, 11}, __th_2)
			return xaBeX64Emit([]any{155, dx, dx, shuf}, __th_3)
		} else {
			return nil
		}
	} else if alEqual(ety, "f64") {
		sx := xaBeX64VOpXid(srcOp, locMap, vmap, fr)
		if (sx >= 0) {
			if (sx == dx) {
				return xaBeX64Emit([]any{101, dx, dx}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{152, dx, sx}, __th_1)
				return xaBeX64Emit([]any{101, dx, dx}, __th_2)
			}
		} else if alEq(tag, alSym("var")) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpXmm(srcOp, dx, locMap, vmap, fr, nil, __th_1)
			return xaBeX64Emit([]any{101, dx, dx}, __th_2)
		} else {
			return nil
		}
	} else if alEqual(ety, "f32") {
		sx := xaBeX64VOpXid(srcOp, locMap, vmap, fr)
		if (sx >= 0) {
			return xaBeX64Emit([]any{155, dx, sx, 0}, st)
		} else if alEq(tag, alSym("var")) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpXmmTyped(srcOp, "f32", dx, locMap, vmap, fr, nil, __th_1)
			return xaBeX64Emit([]any{155, dx, dx, 0}, __th_2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Scalar lane emulation step for `v.min`/`v.max` on integer lanes (`rax`, `r11`) when a vector is spilled, 64-bit or
// narrower than 16 bytes: i8 / i16 / i32 lanes arrive zero-extended, so both are sign-extended first and the compare
// is signed like NEON `smin`/`smax`, wasm `min_s`/`max_s` and alien-air-eval.
func xaBeX64SimdIntMinmax(opstr any, ety any, st any) any {
	w := func() any {
		if alEqual(ety, "i8") {
			return 8
		} else if alEqual(ety, "i16") {
			return 16
		} else if alEqual(ety, "i32") {
			return 32
		} else {
			return 0
		}
	}()
	s0 := func() any {
		if (w > 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{145, w, 0, 0}, __th_1)
			return xaBeX64Emit([]any{145, w, 11, 11}, __th_2)
		} else {
			return st
		}
	}()
	cc := func() any { if alEqual(opstr, "v.min") { return "g" }; return "l" }()
	__th_1 := s0
	__th_2 := xaBeX64Emit([]any{22, 0, 11}, __th_1)
	return xaBeX64Emit([]any{76, cc, 0, 11}, __th_2)
}

// SSE opcode of one emulated f32 (`addss`, `mulss`, or packed `subps`/`minps`/`maxps`, exact on a `movss`-loaded lane
// whose upper lanes are zero) or f64 (`addsd`/`subsd`/`mulsd`/`minsd`/`maxsd`) lane of `v.add`/`v.sub`/`v.mul`/
// `v.min`/`v.max`, or nil.
func xaBeX64SimdFltLaneOpc(opstr any, ety any) any {
	k := func() any {
		if alEqual(opstr, "v.add") {
			return 0
		} else if alEqual(opstr, "v.sub") {
			return 1
		} else if alEqual(opstr, "v.mul") {
			return 2
		} else if alEqual(opstr, "v.min") {
			return 3
		} else if alEqual(opstr, "v.max") {
			return 4
		} else {
			return -1
		}
	}()
	if (k < 0) {
		return nil
	} else if alEqual(ety, "f32") {
		return nth(k, []any{118, 198, 119, 200, 202})
	} else if alEqual(ety, "f64") {
		return nth(k, []any{86, 87, 88, 184, 185})
	} else {
		return nil
	}
}

// One emulated f32/f64 lane `a op b` (opcode `opc`, operand order kept so NaN payloads and min/max selection match the
// native packed op): loads lane a at [rbp + d-a] into `tx` and lane b at [rbp + d-b] into `t2`, stores the result to d-a.
func xaBeX64SimdFltLaneBinop(opc any, ety any, dA any, dB any, tx any, t2 any, st any) any {
	f32P := alEqual(ety, "f32")
	__th_1 := st
	__th_2 := xaBeX64Emit(
		[]any{func() any { if alTruthy(f32P) { return 114 }; return 95 }(), tx, 5, dA},
		__th_1,
	)
	__th_3 := xaBeX64Emit(
		[]any{func() any { if alTruthy(f32P) { return 114 }; return 95 }(), t2, 5, dB},
		__th_2,
	)
	__th_4 := xaBeX64Emit([]any{opc, tx, t2}, __th_3)
	return xaBeX64Emit(
		[]any{func() any { if alTruthy(f32P) { return 115 }; return 96 }(), 5, dA, tx},
		__th_4,
	)
}

// Zero-alloc pre-check: true iff `insts[i..n)` contains any `v.load` or `v.store` instruction.
// local
func xaBeX64VsfInstsVmemP(insts []any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		op0 := xaAirInstOp(alVecRef(insts, i))
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		if ((alLen(op) >= 6) && (alAt(op, 0) == 118) && (alEqual(op, "v.load") || alEqual(op, "v.store"))) {
			return true
		} else {
			return xaBeX64VsfInstsVmemP(insts, alWrap((i + 1)), n)
		}
	}
}

// Zero-alloc pre-check across `blocks[b..nb)`: skips use-count map and pick passes on non-SIMD functions.
// local
func xaBeX64VsfHasVmemP(blocks []any, b int64, nb int64) bool {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		is := xaAirBlkInsts(alVecRef(blocks, b))
		return xaBeX64VsfInstsVmemP(is, 0, alLen(is))
	}()) {
		return true
	} else {
		return xaBeX64VsfHasVmemP(blocks, alWrap((b + 1)), nb)
	}
}

// Fold every `o = l.add x (i c)` (either operand order) or `o = l.sub x (i c)`, with o and x i64, into the v.load /
// v.store ops that take o as their byte offset when those are all of o's uses and sit in o's block: each then reads
// `[base + x + c]` (operands `base x (i c)`, a store's value before the tail; xa-be-x64-v-mem-addr) and o's add is
// gone. x is a raw word, never a GC root, and its live range only grows over o's, which disappears, so register
// pressure never rises. Runs right before MIR construction; the rebuilt value table keeps later def positions exact.
func xaBeX64VsibFoldFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	if ((nb == 0) || (!(alTruthy(xaBeX64VsfHasVmemP(blocks, 0, nb))))) {
		return fn
	} else {
		nbs := xaBeX64VsfBlks(
			blocks,
			0,
			nb,
			xaAirFnValtbl(fn),
			xaBeX64CountFnUses(blocks, nb, nil, 0),
			nil,
			nil,
		)
		if (nbs == nil) {
			return fn
		} else {
			return xaAirOptRebuildFnBi(fn, nbs, xaAirFnBlkidx(fn))
		}
	}
}

// Blocks `blocks[b..)` with their vector addresses folded onto `acc`; nil when no block changed.
func xaBeX64VsfBlks(blocks any, b any, nb any, valtbl any, ucm any, acc any, chg any) any {
	if (b >= nb) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := xaAirVNinsts(insts)
		fm := xaBeX64VsfPick(insts, 0, n, valtbl, ucm, map[any]any{}, map[any]any{})
		ni := func() any { if (alLen(fm) == 0) { return nil }; return xaAirListToVec(xaBeX64VsfInsts(insts, 0, n, fm, nil)) }()
		return xaBeX64VsfBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			ucm,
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

// Fold candidate of `ins` as `(o x . c)`: `o = l.add x (i c)` (either order) or `o = l.sub x (i c)` (c negated)
// with o and x i64 and c within i32; nil for anything else.
func xaBeX64VsfCand(ins any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	dsts := xaAirInstDsts(ins)
	a := xaAirInstArgs(ins)
	if (!((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
		pairp(a) &&
		pairp(alTail(a)) &&
		(alTail(alTail(a)) == nil))) {
		return nil
	} else {
		swap := (alEqual(op, "l.add") && alEq(xaAirVOpTag(alHead(a)), alSym("imm-i")))
		xo := func() any { if alTruthy(swap) { return nth(1, a) }; return alHead(a) }()
		co := func() any { if alTruthy(swap) { return alHead(a) }; return nth(1, a) }()
		c := func() any { if alEq(xaAirVOpTag(co), alSym("imm-i")) { return xaAirVOpArg1(co) }; return nil }()
		d := func() any {
			if (!numberp(c)) {
				return nil
			} else if alEqual(op, "l.sub") {
				return (0 - c)
			} else {
				return c
			}
		}()
		if ((!(d == nil)) &&
			alEq(xaAirVOpTag(xo), alSym("var")) &&
			alTruthy(xaBeX64I32Fits(d)) &&
			alEqual(alStr(xaAirVValType(xaAirVOpArg1(xo), valtbl)), "i64")) {
			return alCons(xaAirVDstName(alHead(dsts)), alCons(xaAirVOpArg1(xo), d))
		} else {
			return nil
		}
	}
}

// The offset variable of a v.load `((type T)) base off` or v.store `((type T)) base off val` with no folded
// displacement yet, or nil.
func xaBeX64VsfOffVar(ins any) any {
	op := alStr(xaAirInstOp(ins))
	a := xaAirInstArgs(ins)
	rem := func() any { if (pairp(a) && alEq(xaAirVOpTag(alHead(a)), alSym("imm-type"))) { return alTail(a) }; return a }()
	k := func() any {
		if alEqual(op, "v.load") {
			return 2
		} else if alEqual(op, "v.store") {
			return 3
		} else {
			return 0
		}
	}()
	if ((k > 0) && (xaListLen(rem) == k) && alEq(xaAirVOpTag(nth(1, rem)), alSym("var"))) {
		return xaAirVOpArg1(nth(1, rem))
	} else {
		return nil
	}
}

// Scan insts[i..n) collecting fold candidates `cm` (o -> (x . c)) and their vector-offset use counts `km`, then keep
// the candidates (map o -> (x . c)) whose every use (function-wide count `ucm`) is such an offset in this block.
func xaBeX64VsfPick(insts any, i any, n any, valtbl any, ucm any, cm any, km any) any {
	if (i >= n) {
		return xaBeX64VsfKeep(mapKeys(cm), cm, km, ucm, map[any]any{})
	} else {
		ins := xaAirVInstAt(insts, i)
		cd := xaBeX64VsfCand(ins, valtbl)
		ov := xaBeX64VsfOffVar(ins)
		return xaBeX64VsfPick(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			ucm,
			func() any { if (cd == nil) { return cm }; return alPut(cm, alHead(cd), alTail(cd)) }(),
			func() any { if ((!(ov == nil)) && alHas(cm, ov)) { return alPut(km, ov, alWrap((1 + func() any { if alHas(km, ov) { return alGet(km, ov) }; return 0 }()))) }; return km }(),
		)
	}
}

// The candidates of `ks` whose vector-offset use count in `km` equals their whole use count in `ucm`.
func xaBeX64VsfKeep(ks any, cm any, km any, ucm any, acc any) any {
	if (ks == nil) {
		return acc
	} else if (alHas(km, alHead(ks)) && alEqual(alGet(km, alHead(ks)), xaBeX64UseCnt(ucm, alHead(ks)))) {
		return xaBeX64VsfKeep(alTail(ks), cm, km, ucm, alPut(acc, alHead(ks), alGet(cm, alHead(ks))))
	} else {
		return xaBeX64VsfKeep(alTail(ks), cm, km, ucm, acc)
	}
}

// insts[i..n) as a list with the folded offsets `fm` applied: their defs dropped, each vector use rewritten to
// `base x ... (i c)`.
func xaBeX64VsfInsts(insts any, i any, n any, fm any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		ov := xaBeX64VsfOffVar(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alHas(fm, xaAirVDstName(alHead(ds)))) {
			return xaBeX64VsfInsts(insts, alWrap((i + 1)), n, fm, acc)
		} else if ((!(ov == nil)) && alHas(fm, ov)) {
			xc := alGet(fm, ov)
			a := xaAirInstArgs(ins)
			tyP := alEq(xaAirVOpTag(alHead(a)), alSym("imm-type"))
			rem := func() any { if alTruthy(tyP) { return alTail(a) }; return a }()
			nrem := alCons(alHead(rem), alCons([]any{alSym("var"), alHead(xc)}, append(alTail(alTail(rem)), []any{[]any{alSym("imm-i"), alTail(xc)}})))
			return xaBeX64VsfInsts(
				insts,
				alWrap((i + 1)),
				n,
				fm,
				alCons(xaAirMkInst(
					ds,
					xaAirInstOp(ins),
					func() any { if alTruthy(tyP) { return alCons(alHead(a), nrem) }; return nrem }(),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				), acc),
			)
		} else {
			return xaBeX64VsfInsts(insts, alWrap((i + 1)), n, fm, alCons(ins, acc))
		}
	}
}

// Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
func xaBeX64Tier2MaxInsts(insts any, i any, n any, tgt any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		m := func() any { if (alEqual(op, "call") || alEqual(op, "call.u")) { return xaAirIntTier2Count(xaAirIntCallLayout(ins, tgt)) }; return 0 }()
		return xaBeX64Tier2MaxInsts(
			insts,
			alWrap((i + 1)),
			n,
			tgt,
			func() any { if (m > acc) { return m }; return acc }(),
		)
	}
}

// Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
func xaBeX64Tier2MaxBlks(blks any, b any, nb any, tgt any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		acc1 := xaBeX64Tier2MaxInsts(insts, 0, alLen(insts), tgt, acc)
		return xaBeX64Tier2MaxBlks(blks, alWrap((b + 1)), nb, tgt, acc1)
	}
}

// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x` under `tgt`.
func xaBeX64Tier2OutBytesTgt(x any, tgt any) any {
	if ((!(pairp(x) && alEq(alHead(x), alSym("air-fn")))) || alTruthy(xaAirIntWin64P(tgt))) {
		return 0
	} else {
		blks := xaAirFnBlocks(x)
		return xaAirIntTier2Bytes(xaBeX64Tier2MaxBlks(blks, 0, alLen(blks), tgt, 0))
	}
}

// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
// rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
func xaBeX64Tier2OutBytes(x any) any {
	if (pairp(x) &&
		alEq(alHead(x), alSym("air-fn")) &&
		alTruthy(xaAirW13bEndsWithP(xaAirFnName(x), "_rmv6"))) {
		return 0
	} else {
		return xaBeX64Tier2OutBytesTgt(x, xaAirRaTargetX64())
	}
}

// True when x86-64 MIR list `xs` loads any incoming Tier-2 parameter from `[rbp + disp]` (`disp >= 16`).
func xaBeX64IrHasTier2InP(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if (((op == 2) || (op == 95)) &&
			pairp(alTail(ins)) &&
			pairp(alTail(alTail(ins))) &&
			pairp(alTail(alTail(alTail(ins)))) &&
			(nth(2, ins) == 5) &&
			(nth(3, ins) >= 16)) {
			return true
		} else {
			return xaBeX64IrHasTier2InP(alTail(xs))
		}
	}
}

// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters under `tgt` and must stay framed.
func xaBeX64Tier2InPTgt(x any, tgt any) any {
	if (pairp(x) && alEq(alHead(x), alSym("air-fn"))) {
		return ((!alTruthy(xaAirIntWin64P(tgt))) && (xaAirIntTier2Count(xaAirIntFnLayout(x, tgt)) > 0))
	} else if pairp(x) {
		return xaBeX64IrHasTier2InP(x)
	} else {
		return nil
	}
}

// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
func xaBeX64Tier2InP(x any) any {
	if (pairp(x) &&
		alEq(alHead(x), alSym("air-fn")) &&
		alTruthy(xaAirW13bEndsWithP(xaAirFnName(x), "_rmv6"))) {
		return nil
	} else {
		return xaBeX64Tier2InPTgt(x, xaAirRaTargetX64())
	}
}

// Split entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
func xaBeX64EntrySplitV2(params any, pos any, lay any, locMap any, vmap any, liveM any, target any, regPairs any, extras any, t2Loads any, hasEx any) any {
	if (params == nil) {
		return []any{reverse(regPairs), reverse(extras), hasEx, reverse(t2Loads)}
	} else {
		p := alHead(params)
		pname := xaAirVParamName(p)
		vid0 := xaAirRaVmapGet(vmap, pname)
		vid := func() any { if (vid0 == nil) { return -1 }; return vid0 }()
		liveP := alAnd((vid >= 0), func() any { return xaBeX64LiveVidP(liveM, vid) })
		loc := func() any { if alTruthy(liveP) { return alGet(locMap, vid) }; return nil }()
		slot := xaAirIntArgSlot(lay, pos)
		kind := alHead(slot)
		targs := xaAirRaTgtArgs(target)
		if alEq(kind, alSym("gpr")) {
			return xaBeX64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(nth(1, slot), targs)), regPairs) }(),
				extras,
				t2Loads,
				hasEx,
			)
		} else if alEq(kind, alSym("fp")) {
			return xaBeX64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(1, slot)), regPairs) }(),
				extras,
				t2Loads,
				hasEx,
			)
		} else if alEq(kind, alSym("tier2")) {
			return xaBeX64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				regPairs,
				extras,
				func() any { if (loc == nil) { return t2Loads }; return alCons(alCons(nth(1, slot), loc), t2Loads) }(),
				hasEx,
			)
		} else if alEq(kind, alSym("extra")) {
			return xaBeX64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				regPairs,
				func() any { if (loc == nil) { return extras }; return alCons([]any{nth(1, slot), nth(2, slot), loc}, extras) }(),
				t2Loads,
				true,
			)
		} else {
			return xaBeX64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				regPairs,
				extras,
				t2Loads,
				hasEx,
			)
		}
	}
}

// Emit loads for incoming Tier-2 stack parameters from `[rbp + 16 + 8*j]` into their RA locations.
func xaBeX64LoadTier2Params(t2Loads any, fr any, st any) any {
	if (t2Loads == nil) {
		return st
	} else {
		it := alHead(t2Loads)
		j := alHead(it)
		xloc := xaBeX64ResolveLoc(alTail(it), fr)
		disp := alWrap((16 + alWrap((8 * j))))
		st1 := func() any {
			if alEq(alHead(xloc), alSym("xmm")) {
				return xaBeX64Emit([]any{95, alTail(xloc), 5, disp}, st)
			} else if alEq(alHead(xloc), alSym("gpr")) {
				return xaBeX64Emit([]any{2, alTail(xloc), 5, disp}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{2, 11, 5, disp}, __th_1)
				return xaBeX64StoreGpr(xloc, 11, __th_2)
			}
		}()
		return xaBeX64LoadTier2Params(alTail(t2Loads), fr, st1)
	}
}

// Emit entry parameter copies for a `raw-f64-v2` function (Tier-1 XMM8..14 + Tier-2 `[rbp + 16 + 8*j]`).
func xaBeX64EmitEntryParamsV2(airFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, st any) any {
	params := xaAirFnParams(airFn)
	liveM := xaBeX64FrLiveM(fr)
	lay := xaAirIntFnLayout(airFn, target)
	sp := xaBeX64EntrySplitV2(params, 0, lay, locMap, vmap, liveM, target, nil, nil, nil, nil)
	cloPairs := xaBeX64CloSelfPairs(cloSelfVids, locMap, liveM, nil)
	regPairs := xaAppendFast(nth(0, sp), cloPairs)
	extras := nth(1, sp)
	hasExtraP := nth(2, sp)
	t2Loads := nth(3, sp)
	movs := func() any { if (regPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(regPairs, fr) }()
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("Entry v2 parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st
		__th_2 := xaBeX64EmitParcopyMovs(movs, fr, __th_1)
		__th_3 := xaBeX64LoadExtraParams(hasExtraP, extras, fr, __th_2)
		return xaBeX64LoadTier2Params(t2Loads, fr, __th_3)
	}
}

// Split call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras n-extra-qwords t2-stores)`.
func xaBeX64SplitCallArgsLay(args any, pos any, lay any, vmap any, locMap any, target any, regPairs any, immRegs any, extras any, maxE any, t2Stores any) any {
	if (args == nil) {
		return []any{reverse(regPairs), reverse(immRegs), reverse(extras), maxE, reverse(t2Stores)}
	} else {
		op := alHead(args)
		tag := xaAirVOpTag(op)
		slot := xaAirIntArgSlot(lay, pos)
		kind := alHead(slot)
		targs := xaAirRaTgtArgs(target)
		if (alEq(kind, alSym("gpr")) || alEq(kind, alSym("fp"))) {
			dstReg := func() any { if alEq(kind, alSym("gpr")) { return nth(nth(1, slot), targs) }; return nth(1, slot) }()
			if alEq(tag, alSym("var")) {
				loc := alGet(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
				return xaBeX64SplitCallArgsLay(
					alTail(args),
					alWrap((pos + 1)),
					lay,
					vmap,
					locMap,
					target,
					alCons(alCons(dstReg, loc), regPairs),
					immRegs,
					extras,
					maxE,
					t2Stores,
				)
			} else {
				return xaBeX64SplitCallArgsLay(
					alTail(args),
					alWrap((pos + 1)),
					lay,
					vmap,
					locMap,
					target,
					regPairs,
					alCons(alCons(dstReg, op), immRegs),
					extras,
					maxE,
					t2Stores,
				)
			}
		} else if alEq(kind, alSym("tier2")) {
			return xaBeX64SplitCallArgsLay(
				alTail(args),
				alWrap((pos + 1)),
				lay,
				vmap,
				locMap,
				target,
				regPairs,
				immRegs,
				extras,
				maxE,
				alCons(alCons(nth(1, slot), op), t2Stores),
			)
		} else if alEq(kind, alSym("extra")) {
			ei := nth(1, slot)
			rk := nth(2, slot)
			ne := alWrap((ei + func() any { if alEq(rk, alSym("simd")) { return 2 }; return 1 }()))
			return xaBeX64SplitCallArgsLay(
				alTail(args),
				alWrap((pos + 1)),
				lay,
				vmap,
				locMap,
				target,
				regPairs,
				immRegs,
				alCons([]any{ei, rk, op}, extras),
				func() any { if (ne > maxE) { return ne }; return maxE }(),
				t2Stores,
			)
		} else {
			return xaBeX64SplitCallArgsLay(
				alTail(args),
				alWrap((pos + 1)),
				lay,
				vmap,
				locMap,
				target,
				regPairs,
				immRegs,
				extras,
				maxE,
				t2Stores,
			)
		}
	}
}

// Store Tier-2 call arguments into `[rsp + 8*j]` using only scratch `r11` (before Tier-1/ABI register parcopy).
func xaBeX64StoreTier2Args(t2Stores any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (t2Stores == nil) {
		return st
	} else {
		it := alHead(t2Stores)
		j := alHead(it)
		op := alTail(it)
		disp := alWrap((8 * j))
		varP := alEq(xaAirVOpTag(op), alSym("var"))
		xloc := func() any { if alTruthy(varP) { return xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) }; return nil }()
		st1 := func() any {
			if (alTruthy(varP) && alEq(alHead(xloc), alSym("xmm"))) {
				return xaBeX64Emit([]any{96, 4, disp, alTail(xloc)}, st)
			} else if (alTruthy(varP) && alEq(alHead(xloc), alSym("mem"))) {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{2, 11, 5, alTail(xloc)}, __th_1)
				return xaBeX64Emit([]any{3, 4, disp, 11}, __th_2)
			} else if (alTruthy(varP) && alEq(alHead(xloc), alSym("gpr"))) {
				return xaBeX64Emit([]any{3, 4, disp, alTail(xloc)}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(op, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{3, 4, disp, 11}, __th_2)
			}
		}()
		return xaBeX64StoreTier2Args(alTail(t2Stores), locMap, vmap, fr, dataMap, st1)
	}
}

// Set up arguments for a direct call or tailcall carrying `(attr abi ...)`: extras -> Tier-2 `[rsp+8j]` -> parcopy.
func xaBeX64EmitAbiArgsSetup(ins any, args any, extraPairs any, valtbl any, locMap any, vmap any, fr any, dataMap any, td any, isTailP any, st any) any {
	target := xaAirRaTargetForX64Td(td)
	lay := xaAirIntCallLayout(ins, target)
	if (lay == nil) {
		return xaBeX64EmitFixedArgsSetup(args, extraPairs, valtbl, locMap, vmap, fr, dataMap, st)
	} else {
		_chk := func() any { if (alTruthy(isTailP) && (xaAirIntTier2Count(lay) > 0)) { return func() any { panic("x64 Tier-2 tailcall is forbidden (must demote)") }() }; return nil }()
		sp := xaBeX64SplitCallArgsLay(args, 0, lay, vmap, locMap, target, nil, nil, nil, 0, nil)
		regPairs := xaAppendFast(nth(0, sp), extraPairs)
		immRegs := nth(1, sp)
		extras := nth(2, sp)
		nQwords := nth(3, sp)
		t2Stores := nth(4, sp)
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeX64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, __th_1)
			return xaBeX64StoreTier2Args(t2Stores, locMap, vmap, fr, dataMap, __th_2)
		}()
		movs := func() any { if (regPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(regPairs, fr) }()
		if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
			panic(alCat("ABI call parcopy error: ", nth(1, movs)))
		} else {
			__th_1 := st1
			__th_2 := xaBeX64EmitParcopyMovs(movs, fr, __th_1)
			return xaBeX64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2)
		}
	}
}

// Receive `raw-mv` call results directly from `xmm0..xmm7` and `rax/rdx/rcx/r8` via parallel copies (zero TC access,
// zero `mv-roots`, zero `gs:[224]` clear).
func xaBeX64EmitRecvRawMv(dsts any, locMap any, vmap any, fr any, st any) any {
	sp := xaBeX64SplitRecvDsts(dsts, locMap, vmap, fr, 0, nil, nil, nil, nil)
	gprRa := nth(0, sp)
	gprLive := nth(2, sp)
	fpPairs := nth(3, sp)
	fpMovs := func() any { if (fpPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(fpPairs, fr) }()
	st1 := func() any { if (pairp(fpMovs) && alEq(alHead(fpMovs), alSym("err"))) { return func() any { panic(alCat("raw-mv recv FP parcopy error: ", nth(1, fpMovs))) }() }; return xaBeX64EmitParcopyMovs(fpMovs, fr, st) }()
	pairs := xaBeX64MvBuildParcopy123(gprRa, gprLive, 0, nil)
	movs := func() any { if (pairs == nil) { return nil }; return xaAirRaResolveParcopy(pairs, "r11") }()
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("raw-mv recv GPR parcopy error: ", nth(1, movs)))
	} else {
		return xaBeX64EmitParcopyMovs(movs, fr, st1)
	}
}

// Lower a direct `call` / `call.u` instruction carrying `(attr abi ...)` (`raw-f64-v2` and/or `raw-mv`).
func xaBeX64LowerAbiCall(ins any, ctx any, st any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any) any {
	rdsts := xaBeX64MvLiveDsts(dsts, alVecRef(ctx, 8))
	cname := xaAirVCalleeName(args)
	flbl := xaBeX64FnLbl(cname, alVecRef(ctx, 0))
	td := func() any { if (alLen(ctx) > 13) { return alVecRef(ctx, 13) }; return nil }()
	rmvP := xaAirIntCallRawMvP(ins)
	exactP := ((!alTruthy(rmvP)) &&
		(xaListLen(rdsts) > 1) &&
		(!(xaAirVGetAttr(xaAirInstAttrs(ins), "mv-exact") == nil)))
	st0 := func() any { if ((xaListLen(rdsts) > 1) && (!alTruthy(rmvP)) && (!alTruthy(exactP))) { return xaBeX64Emit([]any{150, 224, 0}, st) }; return st }()
	st1 := func() any {
		__th_1 := st0
		__th_2 := xaBeX64EmitAbiArgsSetup(
			ins,
			alTail(args),
			nil,
			valtbl,
			locMap,
			vmap,
			fr,
			dataMap,
			td,
			nil,
			__th_1,
		)
		return xaBeX64Emit([]any{9, flbl}, __th_2)
	}()
	if alTruthy(rmvP) {
		return xaBeX64EmitRecvRawMv(rdsts, locMap, vmap, fr, st1)
	} else if alTruthy(exactP) {
		return xaBeX64EmitRecvExact(rdsts, locMap, vmap, fr, st1)
	} else {
		return xaBeX64MvPostClear(dsts, rdsts, xaBeX64EmitRecvResults(rdsts, locMap, vmap, fr, st1))
	}
}

// Win64-aware FP return register ceiling for `raw-mv`: 6 on Win64 (`xmm0..xmm5`), 8 on SysV/Android.
func xaBeX64RawMvFpLimit(win64P any) any {
	if alTruthy(win64P) {
		return 6
	} else {
		return 8
	}
}

// Root symbol of x86-64 MIR dumps: versioned `-v2` with mandatory `(ev 1 (air-fn ...) (tier2-v1 ...))` evidence.
func xaBeX64MirDumpRoot() any {
	return "xa-air-mir-dump-v2"
}

// Format a list of strings/symbols separated by spaces.
func xaBeX64T2Join(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeX64T2Join(
			alTail(xs),
			func() any { if alEqual(acc, "") { return alHead(xs) }; return alCat(acc, alCat(" ", alHead(xs))) }(),
		)
	}
}

// Format `(POS REP CLASS LOC)` entries of layout `lay` for parameter reps `preps`.
func xaBeX64T2FmtLayout(preps any, lay any, pos any, acc any) any {
	if (preps == nil) {
		return xaBeX64T2Join(reverse(acc), "")
	} else {
		slot := xaAirIntArgSlot(lay, pos)
		cls := alStr(alHead(slot))
		loc := func() any {
			if alEq(alHead(slot), alSym("extra")) {
				return alCat("(", alCat(alStr(nth(1, slot)), alCat(" ", alCat(alStr(nth(2, slot)), ")"))))
			} else if pairp(alTail(slot)) {
				return alStr(nth(1, slot))
			} else {
				return "nil"
			}
		}()
		item := alCat("(", alCat(alStr(pos), alCat(" ", alCat(alStr(alHead(preps)), alCat(" ", alCat(cls, alCat(" ", alCat(loc, ")"))))))))
		return xaBeX64T2FmtLayout(alTail(preps), lay, alWrap((pos + 1)), alCons(item, acc))
	}
}

// Scan x86-64 MIR `ninsts` before the first call for `[rbp + 16 + 8*j]` Tier-2 entry loads: `(start end (j idx) ...)`.
func xaBeX64T2ScanEntry(xs any, idx any, start any, end any, acc any) any {
	if (xs == nil) {
		return []any{start, end, reverse(acc)}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if ((op == 9) || (op == 59)) {
			return []any{start, end, reverse(acc)}
		} else if (((op == 2) || (op == 95)) &&
			pairp(alTail(alTail(alTail(ins)))) &&
			(nth(2, ins) == 5) &&
			(nth(3, ins) >= 16) &&
			(alMod(alWrap((nth(3, ins) - 16)), 8) == 0)) {
			j := alWrap(alDiv(alWrap((nth(3, ins) - 16)), 8))
			return xaBeX64T2ScanEntry(
				alTail(xs),
				alWrap((idx + 1)),
				func() any { if (start < 0) { return idx }; return start }(),
				alWrap((idx + 1)),
				alCons([]any{j, idx, nth(1, ins)}, acc),
			)
		} else {
			return xaBeX64T2ScanEntry(alTail(xs), alWrap((idx + 1)), start, end, acc)
		}
	}
}

// Scan x86-64 MIR `ninsts` for Tier-2 call sites: `(call-idx callee (j store-idx) ...)`.
func xaBeX64T2ScanCalls(xs any, idx any, curStores any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if (((op == 3) || (op == 96)) &&
			pairp(alTail(alTail(ins))) &&
			(nth(1, ins) == 4) &&
			(nth(2, ins) >= 0) &&
			(alMod(nth(2, ins), 8) == 0)) {
			j := alWrap(alDiv(nth(2, ins), 8))
			return xaBeX64T2ScanCalls(alTail(xs), alWrap((idx + 1)), alCons(alCons(j, idx), curStores), acc)
		} else if ((op == 9) && pairp(alTail(ins))) {
			return xaBeX64T2ScanCalls(
				alTail(xs),
				alWrap((idx + 1)),
				nil,
				func() any { if (curStores == nil) { return acc }; return alCons([]any{idx, alStr(nth(1, ins)), reverse(curStores)}, acc) }(),
			)
		} else if ((op == 0) || (op == 5) || (op == 7) || (op == 21) || (op == 59) || (op == 60)) {
			return xaBeX64T2ScanCalls(alTail(xs), alWrap((idx + 1)), nil, acc)
		} else {
			return xaBeX64T2ScanCalls(alTail(xs), alWrap((idx + 1)), curStores, acc)
		}
	}
}

// Build map `j -> param-name` for incoming Tier-2 slots of `afn` under layout `lay`.
func xaBeT2InVidMap(params any, lay any, pos any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		slot := xaAirIntArgSlot(lay, pos)
		return xaBeT2InVidMap(
			alTail(params),
			lay,
			alWrap((pos + 1)),
			func() any { if (pairp(slot) && alEq(alHead(slot), alSym("tier2"))) { return alPut(acc, nth(1, slot), alStr(xaAirVParamName(alHead(params)))) }; return acc }(),
		)
	}
}

// Printable AIR operand identifier (`var` name or `"_imm"` for immediates) for `tier2-v1` call slot bindings.
func xaBeT2OpVid(op any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return alStr(xaAirVOpArg1(op))
	} else {
		return "_imm"
	}
}

// Build map `j -> air-vid` for outgoing Tier-2 argument slots of call args `args` under layout `lay`.
func xaBeT2CallVidMap(args any, lay any, pos any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		slot := xaAirIntArgSlot(lay, pos)
		return xaBeT2CallVidMap(
			alTail(args),
			lay,
			alWrap((pos + 1)),
			func() any { if (pairp(slot) && alEq(alHead(slot), alSym("tier2"))) { return alPut(acc, nth(1, slot), xaBeT2OpVid(alHead(args))) }; return acc }(),
		)
	}
}

// Collect ordered list of Tier-2 call `j -> air-vid` maps across all blocks of `afn` under `tgt`.
func xaBeT2CollectAirCalls(blks any, b any, nb any, tgt any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		acc1 := xaBeT2CollectAirCallsI(insts, 0, alLen(insts), tgt, acc)
		return xaBeT2CollectAirCalls(blks, alWrap((b + 1)), nb, tgt, acc1)
	}
}

// Helper for xa-be-t2-collect-air-calls over one block's instructions.
func xaBeT2CollectAirCallsI(insts any, i any, n any, tgt any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		lay := func() any { if (alEqual(op, "call") || alEqual(op, "call.u")) { return xaAirIntCallLayout(ins, tgt) }; return nil }()
		return xaBeT2CollectAirCallsI(
			insts,
			alWrap((i + 1)),
			n,
			tgt,
			func() any { if ((!(lay == nil)) && (xaAirIntTier2Count(lay) > 0)) { return alCons(xaBeT2CallVidMap(alTail(xaAirInstArgs(ins)), lay, 0, map[any]any{}), acc) }; return acc }(),
		)
	}
}

// Format `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` rows from entry-scan output and `in-vmap`.
func xaBeX64T2FmtEntryRows(rows any, inVmap any, acc any) any {
	if (rows == nil) {
		return xaBeX64T2Join(reverse(acc), "")
	} else {
		r := alHead(rows)
		j := nth(0, r)
		vid := func() any { if alHas(inVmap, j) { return alGet(inVmap, j) }; return "_" }()
		return xaBeX64T2FmtEntryRows(
			alTail(rows),
			inVmap,
			alCons(alCat("(", alCat(alStr(j), alCat(" ", alCat(xaIrSexpEsc(vid), alCat(" ", alCat(alStr(nth(1, r)), alCat(" ", alCat(alStr(nth(2, r)), ")")))))))), acc),
		)
	}
}

// Format `(J AIR-VID MACH-IDX)` slot entries of one call using `cvmap`.
func xaBeX64T2FmtCallSlots(ss any, cvmap any, acc any) any {
	if (ss == nil) {
		return xaBeX64T2Join(reverse(acc), "")
	} else {
		s := alHead(ss)
		j := alHead(s)
		vid := func() any { if ((!(cvmap == nil)) && alHas(cvmap, j)) { return alGet(cvmap, j) }; return "_" }()
		return xaBeX64T2FmtCallSlots(
			alTail(ss),
			cvmap,
			alCons(alCat("(", alCat(alStr(j), alCat(" ", alCat(xaIrSexpEsc(vid), alCat(" ", alCat(alStr(alTail(s)), ")")))))), acc),
		)
	}
}

// Format call list entries `(BL-INDEX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` for `tier2-v1`.
func xaBeX64T2FmtCalls(cs any, airCs any, acc any) any {
	if (cs == nil) {
		return xaBeX64T2Join(reverse(acc), "")
	} else {
		c := alHead(cs)
		ss := nth(2, c)
		cvmap := func() any { if pairp(airCs) { return alHead(airCs) }; return nil }()
		sstr := xaBeX64T2FmtCallSlots(ss, cvmap, nil)
		item := alCat("(", alCat(alStr(nth(0, c)), alCat(" \"", alCat(nth(1, c), alCat("\" ", alCat(alStr(xaListLen(ss)), func() any { if alEqual(sstr, "") { return ")" }; return alCat(" ", alCat(sstr, ")")) }()))))))
		return xaBeX64T2FmtCalls(
			alTail(cs),
			func() any { if pairp(airCs) { return alTail(airCs) }; return nil }(),
			alCons(item, acc),
		)
	}
}

// Build `(tier2-v1 ...)` text for AIR function `afn`, target `tgt`, out-bytes `ob`, entry-scan `ec` and call-scan `cs`.
func xaBeT2FmtSection(afn any, tgt any, ob any, ec any, cs any) any {
	preps := reverse(xaAirIntParamTypes(xaAirFnParams(afn), nil))
	rreps := xaAirFnRets(afn)
	conv := xaAirIntFnConv(xaAirFnAttrs(afn))
	lay := xaAirIntFnLayout(afn, tgt)
	mIn := xaAirIntTier2Count(lay)
	inVmap := func() any { if (mIn > 0) { return xaBeT2InVidMap(xaAirFnParams(afn), lay, 0, map[any]any{}) }; return map[any]any{} }()
	blks := xaAirFnBlocks(afn)
	airCs := func() any { if (ob > 0) { return xaBeT2CollectAirCalls(blks, 0, alLen(blks), tgt, nil) }; return nil }()
	pstr := xaBeX64T2Join(xaBeT2StrList(preps, nil), "")
	rstr := xaBeX64T2Join(xaBeT2StrList(rreps, nil), "")
	lstr := xaBeX64T2FmtLayout(preps, lay, 0, nil)
	s0 := func() any { if (nth(0, ec) < 0) { return 0 }; return nth(0, ec) }()
	e0 := nth(1, ec)
	erows := xaBeX64T2FmtEntryRows(nth(2, ec), inVmap, nil)
	crows := xaBeX64T2FmtCalls(cs, airCs, nil)
	return alCat("(tier2-v1 (sig (params", alCat(func() any { if alEqual(pstr, "") { return "" }; return alCat(" ", pstr) }(), alCat(") (rets", alCat(func() any { if alEqual(rstr, "") { return "" }; return alCat(" ", rstr) }(), alCat(") ", alCat(xaStdFormatSexp(conv), alCat(") (layout", alCat(func() any { if alEqual(lstr, "") { return "" }; return alCat(" ", lstr) }(), alCat(") ", alCat(alStr(mIn), alCat(" ", alCat(alStr(ob), alCat(" (entry-copy ", alCat(alStr(s0), alCat(" ", alCat(alStr(e0), alCat(func() any { if alEqual(erows, "") { return "" }; return alCat(" ", erows) }(), alCat(") (calls", alCat(func() any { if alEqual(crows, "") { return "" }; return alCat(" ", crows) }(), "))")))))))))))))))))))
}

// Convert rep list `xs` into printable strings.
func xaBeT2StrList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaBeT2StrList(alTail(xs), alCons(xaAirFmtType(alHead(xs)), acc))
	}
}

// Collect all RIP-relative rodata labels referenced by `movdqu xmm, [rip+lbl]` (op 180) in `ninsts`.
func xaBeX64T2CollectRoLbls(insts any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		return xaBeX64T2CollectRoLbls(
			alTail(insts),
			func() any {
				if (pairp(ins) &&
					alEqual(alHead(ins), 180) &&
					pairp(alTail(ins)) &&
					pairp(alTail(alTail(ins))) &&
					stringp(nth(2, ins))) {
					return alPut(acc, nth(2, ins), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Scan reversed `xcmdata` for immutable 16B rodata pool entries `(50) (0 lbl) (46 lo) (46 hi)` whose `lbl` is in `want`.
func xaBeX64T2RodataScan(xs any, want any, seen any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		d0 := alHead(xs)
		r1 := alTail(xs)
		if (pairp(d0) &&
			alEq(alHead(d0), 46) &&
			pairp(r1) &&
			pairp(alHead(r1)) &&
			alEq(alHead(alHead(r1)), 46) &&
			numberp(alHead(alTail(alHead(r1))))) {
			r2 := alTail(r1)
			if (pairp(r2) &&
				pairp(alHead(r2)) &&
				alEq(alHead(alHead(r2)), 0) &&
				stringp(alHead(alTail(alHead(r2)))) &&
				alHas(want, alHead(alTail(alHead(r2)))) &&
				(!(alHas(seen, alHead(alTail(alHead(r2)))))) &&
				pairp(alTail(r2)) &&
				alEqual(alHead(alTail(r2)), []any{50})) {
				lbl := alHead(alTail(alHead(r2)))
				lo := alHead(alTail(alHead(r1)))
				row := alCat(" (", alCat(xaIrSexpEsc(lbl), alCat(" ", alCat(alStr(lo), ")"))))
				return xaBeX64T2RodataScan(alTail(r2), want, alPut(seen, lbl, true), alCat(row, acc))
			} else {
				return xaBeX64T2RodataScan(r1, want, seen, acc)
			}
		} else {
			return xaBeX64T2RodataScan(r1, want, seen, acc)
		}
	}
}

// Format optional ` (rodata (LBL BITS) ...)` evidence section for rodata constants referenced in `ninsts`.
func xaBeX64T2FmtRodata(ninsts any, xcmdata any) any {
	if (xcmdata == nil) {
		return ""
	} else {
		want := xaBeX64T2CollectRoLbls(ninsts, map[any]any{})
		if (alLen(want) == 0) {
			return ""
		} else {
			rows := xaBeX64T2RodataScan(xcmdata, want, map[any]any{}, "")
			if alEqual(rows, "") {
				return ""
			} else {
				return alCat(" (rodata", alCat(rows, ")"))
			}
		}
	}
}

// Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts`, target `tgt`,
// and optional `xcmdata` for exact rodata constant pool resolution.
func xaBeX64Tier2DumpEvTgtData(afn any, ninsts any, tgt any, xcmdata any) any {
	ob := xaBeX64Tier2OutBytesTgt(afn, tgt)
	mIn := xaAirIntTier2Count(xaAirIntFnLayout(afn, tgt))
	ec := func() any { if (mIn > 0) { return xaBeX64T2ScanEntry(ninsts, 0, -1, 0, nil) }; return []any{0, 0, nil} }()
	cs := func() any { if (ob > 0) { return xaBeX64T2ScanCalls(ninsts, 0, nil, nil) }; return nil }()
	afnSec := alCat("(air-fn ", alCat(xaIrSexpEsc(xaAirFnName(afn)), ") "))
	roSec := func() any { if (ob > 0) { return xaBeX64T2FmtRodata(ninsts, xcmdata) }; return "" }()
	return alCat(" (ev 1 ", alCat(afnSec, alCat(xaBeT2FmtSection(afn, tgt, ob, ec, cs), alCat(roSec, ")"))))
}

// Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts` and target `tgt`.
func xaBeX64Tier2DumpEvTgt(afn any, ninsts any, tgt any) any {
	return xaBeX64Tier2DumpEvTgtData(afn, ninsts, tgt, nil)
}

// Text of the evidence element of one x86-64 dump entry for AIR function `afn`, final MIR `ninsts` and `xcmdata`.
func xaBeX64Tier2DumpEvData(afn any, ninsts any, xcmdata any) any {
	return xaBeX64Tier2DumpEvTgtData(afn, ninsts, xaAirRaTargetX64(), xcmdata)
}

// Text of the evidence element of one x86-64 dump entry for AIR function `afn` and its final MIR `ninsts`.
func xaBeX64Tier2DumpEv(afn any, ninsts any) any {
	return xaBeX64Tier2DumpEvTgtData(afn, ninsts, xaAirRaTargetX64(), nil)
}

// Resolves the `i`-th destination `xloc` of a multi-dst `l.isa` instruction.
// local
func xaBeX64IsaDstXloc(dsts any, i any, locMap any, vmap any, fr any) any {
	return xaBeX64VregLoc(xaAirVDstName(nth(i, dsts)), locMap, vmap, fr)
}

// Lowers x86-64 port I/O (`in8/16/32`, `out8/16/32`) and MSR (`rdmsr`, `wrmsr`) `l.isa` ops.
// local
func xaBeX64LowerIsaIo(kind any, dsts any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (alEqual(kind, "x64-in8") || alEqual(kind, "x64-in16") || alEqual(kind, "x64-in32")) {
		d0 := xaBeX64IsaDstXloc(dsts, 0, locMap, vmap, fr)
		op := func() any {
			if alEqual(kind, "x64-in8") {
				return 227
			} else if alEqual(kind, "x64-in16") {
				return 228
			} else {
				return 229
			}
		}()
		s1 := xaBeX64LoadOpGpr(nth(0, args), 2, locMap, vmap, fr, nil, dataMap, st)
		s2 := func() any { if (op == 229) { return s1 }; return xaBeX64Emit([]any{163, 0, 0}, s1) }()
		__th_1 := s2
		__th_2 := xaBeX64Emit([]any{op}, __th_1)
		return xaBeX64StoreGpr(d0, 0, __th_2)
	} else if (alEqual(kind, "x64-out8") || alEqual(kind, "x64-out16") || alEqual(kind, "x64-out32")) {
		op := func() any {
			if alEqual(kind, "x64-out8") {
				return 230
			} else if alEqual(kind, "x64-out16") {
				return 231
			} else {
				return 232
			}
		}()
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(nth(1, args), 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64LoadOpGpr(nth(0, args), 2, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeX64Emit([]any{1, 0, 11}, __th_3)
		return xaBeX64Emit([]any{op}, __th_4)
	} else if alEqual(kind, "x64-rdmsr") {
		d0 := xaBeX64IsaDstXloc(dsts, 0, locMap, vmap, fr)
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(nth(0, args), 1, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{233}, __th_2)
		__th_4 := xaBeX64Emit([]any{34, 2, 32}, __th_3)
		__th_5 := xaBeX64Emit([]any{25, 0, 2}, __th_4)
		return xaBeX64StoreGpr(d0, 0, __th_5)
	} else {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(nth(1, args), 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64LoadOpGpr(nth(0, args), 1, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeX64Emit([]any{1, 0, 11}, __th_3)
		__th_5 := xaBeX64Emit([]any{1, 2, 11}, __th_4)
		__th_6 := xaBeX64Emit([]any{35, 2, 32}, __th_5)
		return xaBeX64Emit([]any{234}, __th_6)
	}
}

// Lowers privileged & ISA x86-64 `l.isa` instructions (`in/out`, `rdmsr/wrmsr`, `cpuid`, `rdtsc`, `rdrand/rdseed`, `hlt`);
// fails closed on any non-x86-64 or unknown ISA kind.
func xaBeX64LowerIsa(ins any, dsts any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	ka := xaAirVGetAttr(xaAirInstAttrs(ins), "isa")
	kind := func() any { if ((!(ka == nil)) && stringp(alTail(ka))) { return alTail(ka) }; return "" }()
	if (alEqual(kind, "x64-in8") ||
		alEqual(kind, "x64-in16") ||
		alEqual(kind, "x64-in32") ||
		alEqual(kind, "x64-out8") ||
		alEqual(kind, "x64-out16") ||
		alEqual(kind, "x64-out32") ||
		alEqual(kind, "x64-rdmsr") ||
		alEqual(kind, "x64-wrmsr")) {
		return xaBeX64LowerIsaIo(kind, dsts, args, locMap, vmap, fr, dataMap, st)
	} else if alEqual(kind, "x64-rdtsc") {
		d0 := xaBeX64IsaDstXloc(dsts, 0, locMap, vmap, fr)
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{68}, __th_1)
		__th_3 := xaBeX64Emit([]any{34, 2, 32}, __th_2)
		__th_4 := xaBeX64Emit([]any{25, 0, 2}, __th_3)
		return xaBeX64StoreGpr(d0, 0, __th_4)
	} else if (alEqual(kind, "x64-rdrand") || alEqual(kind, "x64-rdseed")) {
		d0 := xaBeX64IsaDstXloc(dsts, 0, locMap, vmap, fr)
		d1 := xaBeX64IsaDstXloc(dsts, 1, locMap, vmap, fr)
		op := func() any { if alEqual(kind, "x64-rdrand") { return 235 }; return 236 }()
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{op, 0}, __th_1)
		__th_3 := xaBeX64Emit([]any{140, "b", 2}, __th_2)
		__th_4 := xaBeX64Emit([]any{141, 2}, __th_3)
		__th_5 := xaBeX64Emit([]any{1, 11, 2}, __th_4)
		__th_6 := xaBeX64Emit([]any{61, 11}, __th_5)
		__th_7 := xaBeX64Emit([]any{26, 0, 11}, __th_6)
		__th_8 := xaBeX64Emit([]any{1, 11, 2}, __th_7)
		__th_9 := xaBeX64StoreGpr(d0, 0, __th_8)
		return xaBeX64StoreGpr(d1, 11, __th_9)
	} else if alEqual(kind, "x64-cpuid") {
		d0 := xaBeX64IsaDstXloc(dsts, 0, locMap, vmap, fr)
		d1 := xaBeX64IsaDstXloc(dsts, 1, locMap, vmap, fr)
		d2 := xaBeX64IsaDstXloc(dsts, 2, locMap, vmap, fr)
		d3 := xaBeX64IsaDstXloc(dsts, 3, locMap, vmap, fr)
		t0 := xaBeX64FrTmp0(fr)
		t1 := xaBeX64FrTmp1(fr)
		t2 := xaBeX64FrTmp2(fr)
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(nth(1, args), 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64LoadOpGpr(nth(0, args), 0, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeX64Emit([]any{1, 1, 11}, __th_3)
		__th_5 := xaBeX64Emit([]any{3, 5, t0, 3}, __th_4)
		__th_6 := xaBeX64Emit([]any{103}, __th_5)
		__th_7 := xaBeX64Emit([]any{1, 11, 3}, __th_6)
		__th_8 := xaBeX64Emit([]any{2, 3, 5, t0}, __th_7)
		__th_9 := xaBeX64Emit([]any{3, 5, t2, 11}, __th_8)
		__th_10 := xaBeX64Emit([]any{3, 5, t0, 1}, __th_9)
		__th_11 := xaBeX64Emit([]any{3, 5, t1, 2}, __th_10)
		__th_12 := xaBeX64StoreGpr(d0, 0, __th_11)
		__th_13 := xaBeX64Emit([]any{2, 11, 5, t2}, __th_12)
		__th_14 := xaBeX64StoreGpr(d1, 11, __th_13)
		__th_15 := xaBeX64Emit([]any{2, 11, 5, t0}, __th_14)
		__th_16 := xaBeX64StoreGpr(d2, 11, __th_15)
		__th_17 := xaBeX64Emit([]any{2, 11, 5, t1}, __th_16)
		return xaBeX64StoreGpr(d3, 11, __th_17)
	} else if alEqual(kind, "x64-hlt") {
		return xaBeX64Emit([]any{237}, st)
	} else {
		panic(alCat("xa_be_x64: unsupported or wrong-arch l.isa kind: ", kind))
	}
}

// Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
// local
func xaMdBytesLoop(bs any, acc any) any {
	if (bs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xaMdBytesLoop(alTail(bs), alCons(bytesByte(alHead(bs)), acc))
	}
}

// Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
// local
func xaMdEmitBytes(acc any, bs any) any {
	return xaAsm(acc, ascii(xaMdBytesLoop(bs, nil)))
}

// Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
// local
func xaMdStoreU32s(acc any, tmp any, off any, ws any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaMdStoreU32s(
			xaAsm(acc, movRi(tmp, alHead(ws)), movMr32(4, off, tmp)),
			tmp,
			(off + 4),
			alTail(ws),
		)
	}
}

// Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
// local
func xaMdLoadXmm128(acc any, xmm any, tmp any, off any, ws any) any {
	return xaAsm(xaMdStoreU32s(acc, tmp, off, ws), movdquXm(xmm, 4, off))
}

// Materialize a 256-bit constant via instructions into `[rsp + off]` and load into `ymm` (clobbers `tmp`).
// local
func xaMdLoadYmm256(acc any, ymm any, tmp any, off any, ws any) any {
	return xaAsm(xaMdStoreU32s(acc, tmp, off, ws), vmovdquYm(ymm, 4, off))
}

// Compute optional REX prefix (0 when unnecessary) for two register indices (reg, rm).
// local
func xaMdRex(reg any, rm any) any {
	r := func() any { if (reg >= 8) { return 4 }; return 0 }()
	b := func() any { if (rm >= 8) { return 1 }; return 0 }()
	if ((r == 0) && (b == 0)) {
		return 0
	} else {
		return (64 + r + b)
	}
}

// Compute register-to-register ModRM byte (`11 reg[2:0] rm[2:0]`).
// local
func xaMdModrm(reg any, rm any) any {
	return (192 + (alMod(reg, 8) * 8) + alMod(rm, 8))
}

// Emit `66 [REX] 0F opc2 ModRM` (pand=0xDB, pmaddwd=0xF5, psadbw=0xF6).
// local
func xaMdSse2(acc any, opc2 any, dst any, src any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaMdEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, opc2, m} }; return []any{102, rex, 15, opc2, m} }(),
	)
}

// Emit `66 [REX] 0F 38 opc3 ModRM` (pmaddubsw=0x04).
// local
func xaMdSse38(acc any, opc3 any, dst any, src any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaMdEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, 56, opc3, m} }; return []any{102, rex, 15, 56, opc3, m} }(),
	)
}

// Emit `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`).
// local
func xaMdPclmul(acc any, dst any, src any, imm any) any {
	rex := xaMdRex(dst, src)
	m := xaMdModrm(dst, src)
	return xaMdEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, 58, 68, m, imm} }; return []any{102, rex, 15, 58, 68, m, imm} }(),
	)
}

// Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslld=0x72/6, psrldq=0x73/3).
// local
func xaMdSseShift(acc any, opc any, ext any, dst any, imm any) any {
	rex := xaMdRex(0, dst)
	m := xaMdModrm(ext, dst)
	return xaMdEmitBytes(
		acc,
		func() any { if (rex == 0) { return []any{102, 15, opc, m, imm} }; return []any{102, rex, 15, opc, m, imm} }(),
	)
}

// Emit a 3-byte VEX instruction (pp=66) with explicit W, L, map (1=0F, 2=0F38, 3=0F3A), vvvv, opcode, reg, rm,
// and optional trailing imm8 (`imm < 0` omits imm8).
// local
func xaMdVex(acc any, mmmmm any, w any, l any, vvvv any, opc any, reg any, rm any, imm any) any {
	rInv := func() any { if (reg >= 8) { return 0 }; return 128 }()
	bInv := func() any { if (rm >= 8) { return 0 }; return 32 }()
	b1 := (rInv + 64 + bInv + mmmmm)
	b2 := ((w * 128) + ((15 - vvvv) * 8) + (l * 4) + 1)
	m := xaMdModrm(reg, rm)
	return xaMdEmitBytes(
		acc,
		func() any { if (imm < 0) { return []any{196, b1, b2, opc, m} }; return []any{196, b1, b2, opc, m, imm} }(),
	)
}

// Emit `rt_media_hw_probe(rdi=envp) -> rax`: bit 0 = 1 (probed), bit 1 = PCLMULQDQ, bit 2 = AVX2, bit 3 = SSSE3,
// bit 4 = VPCLMULQDQ (+ AVX2 + OSXSAVE YMM + PCLMULQDQ). `ALIEN_NO_HW_MEDIA=1` forces 1 (portable fallback only);
// `=2` clears AVX2 + VPCLMULQDQ (bits 2, 4) for SSE-only paths; `=3` clears VPCLMULQDQ (bit 4) only.
// local
func xaRtMediaProbeX64Ir() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_media_hw_probe"),
			movRi(6, -1),
			cmpRi(7, 0),
			jcc("e", 5),
			subRi(4, 24),
			movRi(0, 1162431553),
			movMr32(4, 0, 0),
			movRi(0, 1330536270),
			movMr32(4, 4, 0),
			movRi(0, 1599555679),
			movMr32(4, 8, 0),
			movRi(0, 1229210957),
			movMr32(4, 12, 0),
			movRi(0, 65),
			movMr8(4, 16, 0),
			movRi(0, 61),
			movMr8(4, 17, 0),
			movRr(8, 7),
			label(1),
			movRm(9, 8, 0),
			cmpRi(9, 0),
			jcc("e", 4),
			addRi(8, 8),
			movRr(10, 4),
			movRi(11, 18),
			label(2),
			cmpRi(11, 0),
			jcc("e", 3),
			movzxRm8(0, 9, 0),
			movzxRm8(2, 10, 0),
			cmpRr(0, 2),
			jcc("ne", 1),
			addRi(9, 1),
			addRi(10, 1),
			subRi(11, 1),
			jmp(2),
			label(3),
			movzxRm8(0, 9, 0),
			cmpRi(0, 0),
			jcc("e", 1),
			movzxRm8(2, 9, 1),
			cmpRi(2, 0),
			jcc("ne", 1),
			cmpRi(0, 49),
			jcc("e", 9),
			cmpRi(0, 50),
			jcc("e", 10),
			cmpRi(0, 51),
			jcc("ne", 1),
			movRi(6, -17),
			jmp(4),
			label(10),
			movRi(6, -21),
			jmp(4),
			label(9),
			addRi(4, 24),
			movRi(0, 1),
			ret(),
			label(4),
			addRi(4, 24),
			label(5),
			push(3),
			movRi(8, 1),
			xorRr(0, 0),
			cpuid(),
			movRr(11, 0),
			cmpRi(11, 1),
			jcc("b", 8),
			movRi(0, 1),
			xorRr(1, 1),
			cpuid(),
			movRr(9, 1),
			testRi(9, 2),
			jcc("e", 6),
			orRi(8, 2),
			label(6),
			testRi(9, 512),
			jcc("e", 7),
			orRi(8, 8),
			label(7),
			cmpRi(11, 7),
			jcc("b", 8),
			movRr(10, 9),
			andRi(10, 402653184),
			cmpRi(10, 402653184),
			jcc("ne", 8),
			xorRr(1, 1),
			xgetbv(),
			andRi(0, 6),
			cmpRi(0, 6),
			jcc("ne", 8),
			movRi(0, 7),
			xorRr(1, 1),
			cpuid(),
			testRi(3, 32),
			jcc("e", 8),
			orRi(8, 4),
			testRi(1, 1024),
			jcc("e", 8),
			testRi(8, 2),
			jcc("e", 8),
			orRi(8, 16),
			label(8),
			andRr(8, 6),
			pop(3),
			movRr(0, 8),
			ret(),
		),
	)
}

// Horizontally reduce 8x u32 lanes of `ymm` (0 or 1) into zero-extended 32-bit GPR `dst` (8 or 9) via VEX ops.
// local
func xaMdAdlerAvxHsum(acc any, ymm any, dst any) any {
	a0 := xaMdVex(acc, 3, 0, 1, 0, 57, ymm, 7, 1)
	a1 := xaMdVex(a0, 1, 0, 0, ymm, 254, ymm, 7, -1)
	a2 := xaMdVex(a1, 1, 0, 0, 0, 112, 7, ymm, 238)
	a3 := xaMdVex(a2, 1, 0, 0, ymm, 254, ymm, 7, -1)
	a4 := xaMdVex(a3, 1, 0, 0, 0, 112, 7, ymm, 85)
	a5 := xaMdVex(a4, 1, 0, 0, ymm, 254, ymm, 7, -1)
	return xaMdVex(a5, 1, 0, 0, 0, 126, ymm, dst, -1)
}

// Emit the AVX2 32-byte/iter body of `rt_adler32_hw` (r8=a, r9=b, rsi=ptr, rdx=len32 > 0); jumps to label 9 on exit.
// local
func xaMdAdlerAvxOnto(acc any) any {
	a0 := xaMdLoadYmm256(
		acc,
		4,
		0,
		0,
		[]any{488513312, 421141276, 353769240, 286397204, 219025168, 151653132, 84281096, 16909060},
	)
	a1 := xaMdLoadYmm256(a0, 5, 0, 0, []any{65537, 65537, 65537, 65537, 65537, 65537, 65537, 65537})
	a2 := xaAsm(
		a1,
		vpxorYyy(6, 6, 6),
		label(1),
		movRr(10, 2),
		shrRi(10, 5),
		movRi(11, 128),
		cmpRr(10, 11),
		cmovcc("a", 10, 11),
		movRr(11, 10),
		shlRi(11, 5),
		subRr(2, 11),
	)
	a3 := xaAsm(
		xaMdVex(xaMdVex(a2, 1, 1, 0, 0, 110, 0, 8, -1), 1, 1, 0, 0, 110, 1, 9, -1),
		vpxorYyy(2, 2, 2),
		label(2),
		vmovdquYm(3, 6, 0),
		vpadddYyy(2, 2, 0),
	)
	a4 := xaMdVex(a3, 1, 0, 1, 3, 246, 7, 6, -1)
	a5 := xaMdVex(
		xaMdVex(xaAsm(a4, vpadddYyy(0, 0, 7)), 2, 0, 1, 3, 4, 3, 4, -1),
		1,
		0,
		1,
		3,
		245,
		3,
		5,
		-1,
	)
	a6 := xaAsm(a5, vpadddYyy(1, 1, 3), addRi(6, 32), subRi(10, 1), jcc("ne", 2))
	a7 := xaAsm(xaMdVex(a6, 1, 0, 1, 2, 114, 6, 2, 5), vpadddYyy(1, 1, 2))
	a8 := xaMdAdlerAvxHsum(xaMdAdlerAvxHsum(a7, 0, 8), 1, 9)
	return xaAsm(
		a8,
		movRr(1, 2),
		movRi(11, 65521),
		movRr(0, 8),
		xorRr(2, 2),
		divR(11),
		movRr(8, 2),
		movRr(0, 9),
		xorRr(2, 2),
		divR(11),
		movRr(9, 2),
		movRr(2, 1),
		cmpRi(2, 0),
		jcc("ne", 1),
		vzeroupper(),
		jmp(9),
	)
}

// Emit the SSSE3 16-byte/iter body of `rt_adler32_hw` (label 5 entry, r8=a, r9=b, rsi=ptr, rdx=len16 > 0).
// local
func xaMdAdlerSsse3Onto(acc any) any {
	a0 := xaMdLoadXmm128(xaAsm(acc, label(5)), 4, 0, 0, []any{219025168, 151653132, 84281096, 16909060})
	a1 := xaMdLoadXmm128(a0, 5, 0, 0, []any{65537, 65537, 65537, 65537})
	a2 := xaAsm(
		a1,
		pxorXx(6, 6),
		label(6),
		movRr(10, 2),
		shrRi(10, 4),
		movRi(11, 128),
		cmpRr(10, 11),
		cmovcc("a", 10, 11),
		movRr(11, 10),
		shlRi(11, 4),
		subRr(2, 11),
		movqXr(0, 8),
		movqXr(1, 9),
		pxorXx(2, 2),
		label(7),
		movdquXm(3, 6, 0),
		padddXx(2, 0),
		movdqaXx(7, 3),
	)
	a3 := xaMdSse2(xaMdSse38(xaAsm(xaMdSse2(a2, 246, 7, 6), padddXx(0, 7)), 4, 3, 4), 245, 3, 5)
	a4 := xaAsm(
		xaMdSseShift(xaAsm(a3, padddXx(1, 3), addRi(6, 16), subRi(10, 1), jcc("ne", 7)), 114, 6, 2, 4),
		padddXx(1, 2),
		pshufdXxi(7, 0, 238),
		padddXx(0, 7),
		pshufdXxi(7, 0, 85),
		padddXx(0, 7),
	)
	a5 := xaMdEmitBytes(a4, []any{102, 65, 15, 126, 192})
	a6 := xaAsm(a5, pshufdXxi(7, 1, 238), padddXx(1, 7), pshufdXxi(7, 1, 85), padddXx(1, 7))
	a7 := xaMdEmitBytes(a6, []any{102, 65, 15, 126, 201})
	return xaAsm(
		a7,
		movRr(1, 2),
		movRi(11, 65521),
		movRr(0, 8),
		xorRr(2, 2),
		divR(11),
		movRr(8, 2),
		movRr(0, 9),
		xorRr(2, 2),
		divR(11),
		movRr(9, 2),
		movRr(2, 1),
		cmpRi(2, 0),
		jcc("ne", 6),
	)
}

// Emit `rt_adler32_hw(rdi=state_u32, rsi=ptr, rdx=len, rcx=mode) -> rax=state_u32`.
// mode == 2 runs AVX2 32B/iter (len % 32 == 0, len >= 32); mode == 1 runs SSSE3 16B/iter (len % 16 == 0, len >= 16).
// local
func xaRtAdler32X64Ir() any {
	a0 := xaAsm(
		nil,
		label("rt_adler32_hw"),
		subRi(4, 40),
		movRr(8, 7),
		andRi(8, 65535),
		movRr(9, 7),
		shrRi(9, 16),
		andRi(9, 65535),
		cmpRi(1, 2),
		jcc("ne", 5),
	)
	a1 := xaMdAdlerSsse3Onto(xaMdAdlerAvxOnto(a0))
	return reverse(xaAsm(a1, label(9), shlRi(9, 16), orRr(9, 8), movRr(0, 9), addRi(4, 40), ret()))
}

// Dispatch hand-assembled x86-64 SysV `x64-hw-leaf` runtime leaves by routine name.
func xaX64MediaLeafIr(fname any) any {
	r4 := xaX64R4MediaLeafIr(fname)
	if (!(r4 == nil)) {
		return r4
	} else if alEqual(fname, "rt_media_hw_probe") {
		return xaRtMediaProbeX64Ir()
	} else if alEqual(fname, "rt_crc32_ieee_hw") {
		return xaX64Crc32IeeeIr()
	} else if alEqual(fname, "rt_adler32_hw") {
		return xaRtAdler32X64Ir()
	} else {
		panic(alCat("xa-x64-media-leaf-ir: unknown x64-hw-leaf ", fname))
	}
}

// Shift every numeric local label (0=label, 5=jcc, 7=jmp) in a media leaf IR by `base` so labels stay unique across chunks.
// local
func xaMdRebaseLbls(ir any, base any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		ni := func() any {
			if (((op == 0) || (op == 7)) && numberp(nth(1, ins))) {
				return []any{op, alWrap((base + nth(1, ins)))}
			} else if ((op == 5) && numberp(nth(2, ins))) {
				return []any{op, nth(1, ins), alWrap((base + nth(2, ins)))}
			} else {
				return ins
			}
		}()
		return xaMdRebaseLbls(alTail(ir), base, alCons(ni, acc))
	}
}

// Compile one `x64-hw-leaf` media routine, reserving 2048 unique numeric labels in `cmod` so XAO and .o bundles never collide.
func xaX64CompileMediaLeaf(fname any, cmod any) any {
	bl := xaBeX64ReserveBlkLbls(2048, cmod)
	base := alHead(bl)
	cmod2 := alTail(bl)
	cmod3 := func() any { if alEqual(fname, "rt_r5_vp8_lpf_hw") { return xaR5xVp8P4ShufData(cmod2) }; return cmod2 }()
	ir := xaMdRebaseLbls(xaX64MediaLeafIr(fname), base, nil)
	return xaAirOk([]any{ir, cmod3, []any{0, 0, 0, alSym("fast"), []any{nil, 0, true, 0}}})
}

// Emit one 4-round Intel SHA-NI SHA-1 group g (0..19) with interleaved message-schedule expansion onto reversed acc.
// local
func xaBeX64Sha1Group(g any, acc any) any {
	m0 := (3 + (g & 3))
	m1 := (3 + ((g + 1) & 3))
	m2 := (3 + ((g + 2) & 3))
	m3 := (3 + ((g + 3) & 3))
	eCur := func() any { if ((g & 1) == 0) { return 1 }; return 2 }()
	eNxt := func() any { if ((g & 1) == 0) { return 2 }; return 1 }()
	imm := alDiv(g, 5)
	a1 := func() any { if (g < 4) { return alCons([]any{156, m0, 9}, alCons([]any{81, m0, 6, (g * 16)}, acc)) }; return acc }()
	a2 := func() any { if (g == 0) { return alCons([]any{154, 1, 3}, a1) }; return alCons([]any{240, eCur, m0}, a1) }()
	a3 := alCons([]any{152, eNxt, 0}, a2)
	a4 := func() any { if ((g >= 3) && (g <= 18)) { return alCons([]any{242, m1, m0}, a3) }; return a3 }()
	a5 := alCons([]any{239, 0, eCur, imm}, a4)
	a6 := func() any { if ((g >= 1) && (g <= 16)) { return alCons([]any{241, m3, m0}, a5) }; return a5 }()
	if ((g >= 2) && (g <= 17)) {
		return alCons([]any{168, m2, m0}, a6)
	} else {
		return a6
	}
}

// Tail-recursively emit all 20 4-round SHA-NI SHA-1 groups (rounds 0..79).
// local
func xaBeX64Sha1Groups(g any, acc any) any {
	if (g >= 20) {
		return acc
	} else {
		return xaBeX64Sha1Groups((g + 1), xaBeX64Sha1Group(g, acc))
	}
}

// Emit the frameless x86-64 SHA-NI multi-block SHA-1 leaf `rt_sha1_blocks_shani(rdi=st_u32x5, rsi=msg, rdx=nblks)`;
// preserves all callee-saved registers and zeroes rax and xmm0..xmm9 before returning.
func xaBeX64Sha1HwIr(lbl any, lLp any, lRet any) any {
	__th_1 := []any{
		[]any{152, 8, 1},
		[]any{152, 7, 0},
		[]any{0, lLp},
		[]any{155, 9, 9, 27},
		[]any{180, 9, "m4b_shani_shuf"},
		[]any{155, 1, 1, 21},
		[]any{79, 1, 0},
		[]any{135, 0, 7, 16},
		[]any{155, 0, 0, 27},
		[]any{81, 0, 7, 0},
		[]any{5, "le", lRet},
		[]any{10, 2, 0},
		[]any{0, lbl},
	}
	__th_2 := xaBeX64Sha1Groups(0, __th_1)
	__th_3 := xaRevPrepend(
		[]any{
			[]any{240, 1, 8},
			[]any{154, 0, 7},
			[]any{11, 6, 64},
			[]any{12, 2, 1},
			[]any{5, "ne", lLp},
			[]any{155, 0, 0, 27},
			[]any{151, 7, 0, 0},
			[]any{155, 1, 1, 27},
			[]any{80, 0, 1},
			[]any{136, 7, 16, 0},
			[]any{163, 0, 0},
			[]any{168, 0, 0},
			[]any{168, 1, 1},
			[]any{168, 2, 2},
			[]any{168, 3, 3},
			[]any{168, 4, 4},
			[]any{168, 5, 5},
			[]any{168, 6, 6},
			[]any{168, 7, 7},
			[]any{168, 8, 8},
			[]any{168, 9, 9},
			[]any{0, lRet},
			[]any{21},
		},
		__th_2,
	)
	return reverse(__th_3)
}

// Materialize the exact fallback as a normal ABI call, not an instruction-selection side effect.
// local
func xaBeX64FpxCold(ins any, ds any, ptr any, raw any, ret any) any {
	op := xaAirInstOp(ins)
	ty := xaAirVDstType(alHead(ds))
	packed := xaAirVVecTypeP(ty)
	nm := xaAirFpxSoftHelper(
		op,
		func() any { if alTruthy(packed) { return alStr(nth(1, ty)) }; return alStr(ty) }(),
		func() any { if alTruthy(packed) { return nth(2, ty) }; return 1 }(),
	)
	_ok := func() any { if alTruthy(nm) { return true }; return func() any { panic(alCat("no x64 FP software helper for ", op)) }() }()
	if alTruthy(packed) {
		return xaBeX64FpxScratch(ins, ds, ptr, raw, ret, nm)
	} else {
		return []any{
			xaAirMkInst(
				ds,
				"call.rt",
				alCons([]any{alSym("imm-sym"), nm}, xaAirInstArgs(ins)),
				nil,
				xaAirInstSrc(ins),
				[]any{[]any{"nogc", true}},
			),
		}
	}
}

// Pass a dispatch-arm result to the original SSA destination, now a parameter of the join block.
// local
func xaBeX64FpxJump(join any, value any) any {
	return xaAirMkTerm(
		"jump",
		[]any{[]any{alSym("blk-ref"), join, []any{[]any{alSym("var"), value}}}},
		nil,
		nil,
	)
}

// Append the guard and two arms, retaining the original block's entry identity and its handler/cold metadata. The
// guard reads `feature`'s cached flag right before its test, so no call separates them (byte-grounded guard dataflow).
// local
func xaBeX64FpxSplit(ins any, marker any, fn any, n any, blk any, rev any, out any, feature any) any {
	r := xaBeX64FpxFresh("w13f_", n, fn)
	h := xaBeX64FpxFresh("w13h_", alTail(r), fn)
	c := xaBeX64FpxFresh("w13c_", alTail(h), fn)
	j := xaBeX64FpxFresh("w13j_", alTail(c), fn)
	hv := xaBeX64FpxFresh("w13hv_", alTail(j), fn)
	cv := xaBeX64FpxFresh("w13cv_", alTail(hv), fn)
	p := xaBeX64FpxFresh("w13p_", alTail(cv), fn)
	raw := xaBeX64FpxFresh("w13raw_", alTail(p), fn)
	g := xaBeX64FpxFresh("w13g_", alTail(raw), fn)
	q := xaBeX64FpxFresh("w13q_", alTail(g), fn)
	qp := xaBeX64FpxFresh("w13qp_", alTail(q), fn)
	n1 := alTail(qp)
	ds := xaAirInstDsts(ins)
	ty := xaAirVDstType(alHead(ds))
	ha := []any{[]any{alHead(hv), ty}}
	ca := []any{[]any{alHead(cv), ty}}
	src := xaAirInstSrc(ins)
	attrs := xaAirBlkAttrs(blk)
	test := xaAirMkInst(
		[]any{[]any{alHead(r), "b1"}},
		"l.ne",
		[]any{[]any{alSym("var"), alHead(g)}, []any{alSym("imm-i"), 0}},
		nil,
		nil,
		nil,
	)
	tm := xaAirMkTerm(
		"br",
		[]any{
			[]any{alSym("var"), alHead(r)},
			[]any{alSym("blk-ref"), alHead(h), nil},
			[]any{alSym("blk-ref"), alHead(c), nil},
		},
		src,
		nil,
	)
	entry := xaAirMkBlk(
		-1,
		xaAirBlkName(blk),
		xaAirBlkParams(blk),
		xaAirListToVec(reverse(alCons(test, alCons(xaBeX64FpxRead(alHead(g), feature), rev)))),
		tm,
		attrs,
	)
	hot := xaAirMkBlk(
		-1,
		alHead(h),
		nil,
		[]any{xaAirMkInst(ha, xaAirInstOp(ins), xaAirInstArgs(ins), nil, src, []any{[]any{marker}})},
		xaBeX64FpxJump(alHead(j), alHead(hv)),
		nil,
	)
	cold := xaAirMkBlk(
		-1,
		alHead(c),
		nil,
		xaAirListToVec(xaBeX64FpxCold(ins, ca, alHead(p), alHead(raw), alCons(alHead(q), alHead(qp)))),
		xaBeX64FpxJump(alHead(j), alHead(cv)),
		[]any{"cold"},
	)
	join := xaAirMkBlk(
		-1,
		alHead(j),
		ds,
		nil,
		xaAirBlkTerm(blk),
		func() any { if alTruthy(xaAirVHasAttrP(attrs, "cold")) { return []any{"cold"} }; return nil }(),
	)
	return []any{join, n1, alCons(cold, alCons(hot, alCons(entry, out)))}
}

// Scalarize sub-128-bit FP vectors, exposing each fused lane to legalization: `(vec n lane-insts stores)`, reversed.
// local
func xaBeX64FpxLanes(ins any, fn any, lane any, ety any, nb any, p any, n any, rev any, stores any) any {
	if (alWrap((lane * nb)) >= xaBeX64FpxWidth(ins)) {
		return []any{n, rev, stores}
	} else {
		a := xaBeX64FpxFresh("w13a_", n, fn)
		b := xaBeX64FpxFresh("w13b_", alTail(a), fn)
		c := xaBeX64FpxFresh("w13d_", alTail(b), fn)
		r := xaBeX64FpxFresh("w13r_", alTail(c), fn)
		args := xaAirInstArgs(ins)
		ty := []any{alSym("imm-type"), ety}
		idx := []any{alSym("imm-i"), lane}
		ia := xaAirMkInst(
			[]any{[]any{alHead(a), ety}},
			"v.extract",
			[]any{ty, alHead(args), idx},
			nil,
			nil,
			nil,
		)
		ib := xaAirMkInst(
			[]any{[]any{alHead(b), ety}},
			"v.extract",
			[]any{ty, nth(1, args), idx},
			nil,
			nil,
			nil,
		)
		ic := xaAirMkInst(
			[]any{[]any{alHead(c), ety}},
			"v.extract",
			[]any{ty, nth(2, args), idx},
			nil,
			nil,
			nil,
		)
		rv := []any{alSym("var"), alHead(r)}
		f := xaAirMkInst(
			[]any{[]any{alHead(r), ety}},
			"l.fma",
			[]any{
				[]any{alSym("var"), alHead(a)},
				[]any{alSym("var"), alHead(b)},
				[]any{alSym("var"), alHead(c)},
			},
			nil,
			xaAirInstSrc(ins),
			nil,
		)
		s := xaAirMkInst(
			nil,
			"l.store",
			[]any{ty, p, []any{alSym("imm-i"), alWrap((lane * nb))}, rv},
			nil,
			nil,
			nil,
		)
		return xaBeX64FpxLanes(
			ins,
			fn,
			alWrap((lane + 1)),
			ety,
			nb,
			p,
			alTail(r),
			alCons(f, alCons(ic, alCons(ib, alCons(ia, rev)))),
			alCons(s, stores),
		)
	}
}

// Reserve a new stack slot per scalarized vector so the final reload can recover the original vector result. The slot
// is taken after every lane is fused, so its address never lives across a lane's software fallback call.
// local
func xaBeX64FpxScalarize(ins any, fn any, n any) any {
	ds := xaAirInstDsts(ins)
	ty := xaAirVDstType(alHead(ds))
	ety := alStr(nth(1, ty))
	p := xaBeX64FpxFresh("w13p_", n, fn)
	v := []any{alSym("var"), alHead(p)}
	alloc := xaAirMkInst(
		[]any{[]any{alHead(p), "ptr"}},
		"l.alloca",
		[]any{[]any{alSym("imm-i"), 16}},
		nil,
		nil,
		nil,
	)
	r := xaBeX64FpxLanes(
		ins,
		fn,
		0,
		ety,
		func() any { if alEqual(ety, "f32") { return 4 }; return 8 }(),
		v,
		alTail(p),
		nil,
		nil,
	)
	ld := xaAirMkInst(
		ds,
		"v.load",
		[]any{[]any{alSym("imm-type"), ty}, v, []any{alSym("imm-i"), 0}},
		nil,
		nil,
		nil,
	)
	return alCons(alAt(r, 0), xaAppendFast(reverse(alAt(r, 1)), alCons(alloc, xaAppendFast(reverse(alAt(r, 2)), []any{ld}))))
}

// Consume one original block's instructions, splicing in cold calls and SSA joins as necessary.
// local
func xaBeX64FpxRewrite(is any, fn any, blk any, flags any, n any, rev any, out any) any {
	if (is == nil) {
		return []any{
			n,
			alCons(xaAirMkBlk(
				-1,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirListToVec(reverse(rev)),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), out),
		}
	} else {
		ins := alHead(is)
		op := xaAirInstOp(ins)
		w := xaBeX64FpxWidth(ins)
		marker := xaBeX64FpxMarker(op, w)
		if alTruthy(marker) {
			r := xaBeX64FpxSplit(
				ins,
				marker,
				fn,
				n,
				blk,
				rev,
				out,
				alAt(flags, func() any {
					if alEqual(marker, "f16c") {
						return 1
					} else if alEqual(marker, "sse41") {
						return 2
					} else {
						return 0
					}
				}()),
			)
			return xaBeX64FpxRewrite(alTail(is), fn, alAt(r, 0), flags, alAt(r, 1), nil, alAt(r, 2))
		} else if ((w > 0) && (w < 16)) {
			r := xaBeX64FpxScalarize(ins, fn, n)
			return xaBeX64FpxRewrite(xaAppendFast(alTail(r), alTail(is)), fn, blk, flags, alHead(r), rev, out)
		} else if ((w > 0) && (!(w == 32))) {
			panic("x64 FP FMA vector width is not representable")
		} else {
			return xaBeX64FpxRewrite(alTail(is), fn, blk, flags, n, alCons(ins, rev), out)
		}
	}
}

// Cache definitions needed to recognize both direct CPU queries and compares with a folded offset-zero load.
// local
func xaBeX64FpxDefs(bs any, b any, i any, defs any, mask any) any {
	if (b >= xaAirVNblks(bs)) {
		return alCons(defs, mask)
	} else {
		is := xaAirBlkInsts(xaAirVBlkAt(bs, b))
		if (i >= xaAirVNinsts(is)) {
			return xaBeX64FpxDefs(bs, alWrap((b + 1)), 0, defs, mask)
		} else {
			in := xaAirVInstAt(is, i)
			op := xaAirInstOp(in)
			w := xaBeX64FpxWidth(in)
			marker := xaBeX64FpxMarker(op, w)
			d := func() any { if (alEqual(op, "l.ne") || alEqual(op, "l.eq") || alEqual(op, "l.cpu.has")) { return xaSbPut(xaAirVDstName(alHead(xaAirInstDsts(in))), in, defs) }; return defs }()
			bit := func() any {
				if alEqual(marker, "f16c") {
					return 2
				} else if alEqual(marker, "sse41") {
					return 8
				} else if (alTruthy(marker) || ((w > 0) && (w < 16))) {
					return 1
				} else if (alEqual(op, "l.cpu.has") && alTruthy(xaBeX64CpuHasFlagP(xaAirInstArgs(in)))) {
					return 4
				} else {
					return 0
				}
			}()
			return xaBeX64FpxDefs(bs, b, alWrap((i + 1)), d, (mask | (bit & (mask | 15))))
		}
	}
}

// Is this SSA operand the result of the canonical AVX2/FMA flag read?
// local
func xaBeX64FpxAvxReadP(a any, defs any) any {
	v := xaBeX64FpxVar(a)
	if (v == nil) {
		return nil
	} else {
		in := xaSbGetVal(v, defs)
		return alAnd(
			in,
			func() any {
				return alAnd(
					alEqual(xaAirInstOp(in), "l.cpu.has"),
					func() any {
						return func() any {
							f := xaAirVOpArg1(alHead(xaAirInstArgs(in)))
							return (stringp(f) && alEqual(stringDowncase(f), "avx2-fma"))
						}()
					},
				)
			},
		)
	}
}

// Return the proven edge's position in a branch, allowing either operand order in the zero comparison.
// local
func xaBeX64FpxGuardEdge(tm any, defs any) any {
	a := xaAirTermArgs(tm)
	v := xaBeX64FpxVar(alHead(a))
	if ((v == nil) || (!(alEqual(xaAirTermOp(tm), "br")))) {
		return nil
	} else {
		in := xaSbGetVal(v, defs)
		op := func() any { if alTruthy(in) { return xaAirInstOp(in) }; return nil }()
		as := func() any { if alTruthy(in) { return xaAirInstArgs(in) }; return nil }()
		if alTruthy(xaBeX64FpxAvxReadP(alHead(a), defs)) {
			return 1
		} else if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			((alEqual(alHead(as), []any{alSym("imm-i"), 0}) &&
					alTruthy(xaBeX64FpxAvxReadP(nth(1, as), defs))) ||
				(alEqual(nth(1, as), []any{alSym("imm-i"), 0}) &&
					alTruthy(xaBeX64FpxAvxReadP(alHead(as), defs))))) {
			if alEqual(op, "l.ne") {
				return 1
			} else {
				return 2
			}
		} else {
			return nil
		}
	}
}

// Compute reachability after removing feature-true edges. Handler entries are independent conservative roots.
// local
func xaBeX64FpxUnproven(wl any, seen any, bs any, bi any, defs any) any {
	if (wl == nil) {
		return seen
	} else {
		b := alHead(wl)
		if alTruthy(xaSbGetVal(b, seen)) {
			return xaBeX64FpxUnproven(alTail(wl), seen, bs, bi, defs)
		} else {
			blk := xaAirVBlkAt(bs, b)
			tm := xaAirBlkTerm(blk)
			edge := xaBeX64FpxGuardEdge(tm, defs)
			succ := func() any {
				if alTruthy(edge) {
					r := nth(alWrap((3 - edge)), xaAirTermArgs(tm))
					k := xaSbGetVal(xaAirVOpArg1(r), bi)
					is := xaAirBlkInsts(blk)
					old := func() any { if (k == nil) { return nil }; return []any{k} }()
					return xaAirOptBlkSuccsInsts(
						is,
						0,
						xaAirVNinsts(is),
						bi,
						old,
						nil,
						func() any { if alTruthy(old) { return 1 }; return 0 }(),
					)
				} else {
					return xaAirOptBlkSuccs(blk, bi)
				}
			}()
			return xaBeX64FpxUnproven(xaAppendFast(succ, alTail(wl)), xaSbPut(b, true, seen), bs, bi, defs)
		}
	}
}

// Seed all exceptional entries, even if their only normal predecessor holds a proof.
// local
func xaBeX64FpxEntries(bs any, b any, rev any) any {
	if (b >= xaAirVNblks(bs)) {
		return rev
	} else {
		return xaBeX64FpxEntries(
			bs,
			alWrap((b + 1)),
			func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(bs, b)), "handler")) { return alCons(b, rev) }; return rev }(),
		)
	}
}

// Record potential address references, independent of guard dominance.
// local
func xaBeX64FpxSymbolRefs(a any, rev any) any {
	if (a == nil) {
		return rev
	} else {
		o := alHead(a)
		tag := xaAirVOpTag(o)
		if (alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-data"))) {
			return xaBeX64FpxSymbolRefs(alTail(a), alCons(xaAirVOpArg1(o), rev))
		} else if alEq(tag, alSym("blk-ref")) {
			return xaBeX64FpxSymbolRefs(xaAppendFast(xaAirVOpArg2(o), alTail(a)), rev)
		} else if alEq(tag, alSym("sw-arm")) {
			return xaBeX64FpxSymbolRefs(alCons(xaAirVOpArg2(o), alTail(a)), rev)
		} else {
			return xaBeX64FpxSymbolRefs(alTail(a), rev)
		}
	}
}

// Byte width of an AIR `(vec elem n)` type, or 0 for non-vector types.
// local
func xaBeX64FpxVecBytes(ty any) any {
	if (!alTruthy(xaAirVVecTypeP(ty))) {
		return 0
	} else {
		e := alStr(nth(1, ty))
		n := nth(2, ty)
		return alWrap((n * func() any {
			if (alEqual(e, "f64") || alEqual(e, "i64") || alEqual(e, "u64")) {
				return 8
			} else if (alEqual(e, "f32") || alEqual(e, "i32") || alEqual(e, "u32")) {
				return 4
			} else if (alEqual(e, "i16") || alEqual(e, "u16") || alEqual(e, "f16")) {
				return 2
			} else if (alEqual(e, "i8") || alEqual(e, "u8")) {
				return 1
			} else {
				return 0
			}
		}()))
	}
}

// True when a runtime AIR instruction uses a 256-bit (32-byte) vector type (AVX2 YMM), requiring `avx2-fma`.
// local
func xaBeX64FpxAvx2SeedP(ins any) any {
	op := xaAirInstOp(ins)
	return alAnd(
		stringp(op),
		func() any {
			return alAnd(
				(alLen(op) >= 2),
				func() any {
					return alAnd(
						(alAt(op, 0) == 118),
						func() any {
							return alAnd(
								(alAt(op, 1) == 46),
								func() any {
									return func() any {
										ds := xaAirInstDsts(ins)
										as := xaAirInstArgs(ins)
										return ((pairp(ds) && (xaBeX64FpxVecBytes(xaAirVDstType(alHead(ds))) == 32)) ||
											(pairp(as) &&
												alEq(xaAirVOpTag(alHead(as)), alSym("imm-type")) &&
												(xaBeX64FpxVecBytes(xaAirVOpArg1(alHead(as))) == 32)))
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

// Collect seeds, unproven direct calls, and forbidden address references from one program point.
// local
func xaBeX64FpxSummaryOp(op any, a any, ins any, unproven any, runtime any, r any) any {
	rt := (alEqual(op, "call.rt") || alEqual(op, "tailcall.rt"))
	direct := alOr(
		rt,
		func() any {
			return (alEqual(op, "call") ||
				alEqual(op, "call.u") ||
				alEqual(op, "tailcall") ||
				alEqual(op, "tailcall.u"))
		},
	)
	target := func() any { if alTruthy(direct) { return xaAirVCalleeName(a) }; return nil }()
	seed := alAnd(
		unproven,
		func() any {
			return alAnd(
				ins,
				func() any {
					return alOr(
						(xaBeX64FpxWidth(ins) == 32),
						func() any {
							return alAnd(runtime, func() any { return xaBeX64FpxAvx2SeedP(ins) })
						},
					)
				},
			)
		},
	)
	cl := alAnd(
		unproven,
		func() any {
			return alAnd(alOr(rt, func() any { return runtime }), func() any { return target })
		},
	)
	refs := xaBeX64FpxSymbolRefs(
		func() any { if alTruthy(target) { return alTail(a) }; return a }(),
		alAt(r, 2),
	)
	if (alTruthy(seed) || alTruthy(cl) || (!(alEq(refs, alAt(r, 2))))) {
		return []any{
			alOr(alAt(r, 0), func() any { return seed }),
			func() any { if alTruthy(cl) { return alCons(target, alAt(r, 1)) }; return alAt(r, 1) }(),
			refs,
		}
	} else {
		return r
	}
}

// Build the precondition summary without trusting labels, routine suffixes or already attached fpre attributes.
// local
func xaBeX64FpxSummaryWalk(bs any, b any, i any, unproven any, reachable any, runtime any, r any) any {
	if (b >= xaAirVNblks(bs)) {
		return r
	} else {
		blk := xaAirVBlkAt(bs, b)
		is := xaAirBlkInsts(blk)
		u := alOr(
			(reachable == nil),
			func() any {
				return alOr(xaSbGetVal(b, unproven), func() any { return (!(alTruthy(xaSbGetVal(b, reachable)))) })
			},
		)
		if (i >= xaAirVNinsts(is)) {
			tm := xaAirBlkTerm(blk)
			return xaBeX64FpxSummaryWalk(
				bs,
				alWrap((b + 1)),
				0,
				unproven,
				reachable,
				runtime,
				xaBeX64FpxSummaryOp(xaAirTermOp(tm), xaAirTermArgs(tm), nil, u, runtime, r),
			)
		} else {
			in := xaAirVInstAt(is, i)
			return xaBeX64FpxSummaryWalk(
				bs,
				b,
				alWrap((i + 1)),
				unproven,
				reachable,
				runtime,
				xaBeX64FpxSummaryOp(xaAirInstOp(in), xaAirInstArgs(in), in, u, runtime, r),
			)
		}
	}
}

// Derive a conservative feature requirement even for dead code, which is still selected and may be emitted.
// local
func xaBeX64FpxSummary(fn any, info any, runtime any) any {
	bs := xaAirFnBlocks(fn)
	initial := []any{nil, nil, nil}
	if ((alTail(info) & 4) == 0) {
		return xaBeX64FpxSummaryWalk(bs, 0, 0, nil, nil, runtime, initial)
	} else {
		bi := xaAirFnBlkidx(fn)
		entries := xaBeX64FpxEntries(bs, 0, []any{0})
		reachable := xaBeX64FpxUnproven(entries, map[any]any{}, bs, bi, nil)
		u := xaBeX64FpxUnproven(entries, map[any]any{}, bs, bi, alHead(info))
		return xaBeX64FpxSummaryWalk(bs, 0, 0, u, reachable, runtime, initial)
	}
}

// Summarize all internal runtime bodies before computing the backwards closure of unguarded calls.
// local
func xaBeX64FpxSummaries(fns any, rev any) any {
	if (fns == nil) {
		return rev
	} else {
		orig := alHead(fns)
		fn := xaBeX64FpxFold(orig)
		info := xaBeX64FpxDefs(xaAirFnBlocks(fn), 0, 0, nil, 0)
		return xaBeX64FpxSummaries(alTail(fns), alCons(alCons(orig, xaBeX64FpxSummary(fn, info, true)), rev))
	}
}

// Find a referenced member of the current closure, or nil.
// local
func xaBeX64FpxMember(xs any, members any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaSbGetVal(alHead(xs), members)) {
		return alHead(xs)
	} else {
		return xaBeX64FpxMember(alTail(xs), members)
	}
}

// One monotone pass adds direct FMA seeds and callers whose unproven paths already reach a seed.
// local
func xaBeX64FpxGrow(rows any, p any) any {
	if (rows == nil) {
		return p
	} else {
		r := alTail(alHead(rows))
		nm := xaAirFnName(alHead(alHead(rows)))
		return xaBeX64FpxGrow(
			alTail(rows),
			func() any { if (alTruthy(alAt(r, 0)) || alTruthy(xaBeX64FpxMember(alAt(r, 1), p))) { return xaSbPut(nm, true, p) }; return p }(),
		)
	}
}

// Finish the closure; an address use or alternate/external entry invalidates a computed precondition.
// local
func xaBeX64FpxClose(rows any, p any) any {
	next := xaBeX64FpxGrow(rows, p)
	if (alLen(p) == alLen(next)) {
		return next
	} else {
		return xaBeX64FpxClose(rows, next)
	}
}

// Refuse any address reference to a restricted entry, including pointers held in runtime data.
// local
func xaBeX64FpxDataCheck(tree any, p any, stk any) any {
	if pairp(tree) {
		return xaBeX64FpxDataCheck(alHead(tree), p, alCons(alTail(tree), stk))
	} else if ((stringp(tree) || symbolp(tree)) && alTruthy(xaSbGetVal(alStr(tree), p))) {
		panic(alCat("address taken for restricted x64 runtime entry: ", alStr(tree)))
	} else if (stk == nil) {
		return true
	} else {
		return xaBeX64FpxDataCheck(alHead(stk), p, alTail(stk))
	}
}

// Public entry families are ineligible for a caller-only proof, even if not currently referenced by a wrapper.
// local
func xaBeX64FpxPrivateLabelP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alAnd(
				stringEqAt(nm, 0, "rt_"),
				func() any {
					return (!(alTruthy(stringEqAt(nm, 0, "rt_b_")) ||
						alTruthy(stringEqAt(nm, 0, "rt_fbip_")) ||
						alTruthy(stringEqAt(nm, 0, "rt_lib_")) ||
						alTruthy(stringEqAt(nm, 0, "rt_clo_"))))
				},
			)
		},
	)
}

// Delay whole-runtime lookup for user functions that cannot reference any eligible internal label.
// local
func xaBeX64FpxAnyPrivateP(xs any) any {
	return alAnd(
		pairp(xs),
		func() any {
			return alOr(
				xaBeX64FpxPrivateLabelP(alHead(xs)),
				func() any {
					return xaBeX64FpxAnyPrivateP(alTail(xs))
				},
			)
		},
	)
}

// Check alternate entry aliases and all references that could bypass the proven direct-call closure.
// local
func xaBeX64FpxCheckRows(rows any, p any) any {
	if (rows == nil) {
		return true
	} else {
		fn := alHead(alHead(rows))
		r := alTail(alHead(rows))
		attrs := xaAirFnAttrs(fn)
		nm := xaAirFnName(fn)
		bad := xaBeX64FpxMember(alAt(r, 2), p)
		if (alTruthy(bad) ||
			(alTruthy(xaSbGetVal(nm, p)) &&
				(alTruthy(xaAirVHasAttrP(attrs, "entry")) ||
					alTruthy(xaAirVHasAttrP(attrs, "export")) ||
					alTruthy(xaAirVHasAttrP(attrs, "export-c")) ||
					(!alTruthy(xaBeX64FpxPrivateLabelP(nm)))))) {
			panic(alCat("external or address-taken restricted x64 runtime entry: ", func() any { if alTruthy(bad) { return bad }; return nm }()))
		} else {
			return xaBeX64FpxCheckRows(alTail(rows), p)
		}
	}
}

// Compute allowed internal preconditions once over the complete lowered runtime, never one template at a time.
func xaBeX64FpxPreconds(rtMod any) any {
	rows := xaBeX64FpxSummaries(xaAirModFuncs(rtMod), nil)
	p := xaBeX64FpxClose(rows, map[any]any{})
	root := xaBeX64FpxMember(xaAppendFast(xaAirRtShakeCoreRoots(), xaAirRtCompactLibCoreRoots()), p)
	_r := func() any { if alTruthy(root) { return func() any { panic(alCat("unguarded x64 runtime root: ", root)) }() }; return xaBeX64FpxCheckRows(rows, p) }()
	_d := xaBeX64FpxDataCheck(xaAirModData(rtMod), p, nil)
	return p
}

// Re-coalesce newly split block fragments `cur` back to `prev` so no alloc-batch span crosses an FPX split/call.
// local
func xaBeX64FpxFixBatches(cur any, prev any, acc any) any {
	if alEq(cur, prev) {
		return xaRevPrepend(acc, prev)
	} else {
		return xaBeX64FpxFixBatches(alTail(cur), prev, alCons(alHead(xaAirOptLCoalesceBlk(alHead(cur))), acc))
	}
}

// Rebuild split blocks in original order; `flags` names the feature each dispatch kind reads at its own guard.
// local
func xaBeX64FpxRewriteBlocks(bs any, b any, fn any, flags any, n any, rev any) any {
	if (b >= xaAirVNblks(bs)) {
		return xaAirListToVec(reverse(rev))
	} else {
		blk := xaAirVBlkAt(bs, b)
		is := xaAirBlkInsts(blk)
		r := xaBeX64FpxRewrite(xaBeX64VecToList(is), fn, blk, flags, n, nil, rev)
		rev1 := alAt(r, 1)
		rev2 := func() any {
			if (pairp(rev1) &&
				(!(alEq(alTail(rev1), rev))) &&
				alTruthy(xaAirOptLHasBatchAttrP(is, 0, alLen(is)))) {
				return xaBeX64FpxFixBatches(rev1, rev, nil)
			} else {
				return rev1
			}
		}()
		return xaBeX64FpxRewriteBlocks(bs, alWrap((b + 1)), fn, flags, alAt(r, 0), rev2)
	}
}

// Generate a canonical RIP read, in an internal selector shared with the folded runtime reads.
// local
func xaBeX64FpxRead(dst any, feature any) any {
	return xaAirMkInst(
		[]any{[]any{dst, "i64"}},
		"l.cpu.has",
		[]any{[]any{alSym("imm-sym"), feature}},
		nil,
		nil,
		nil,
	)
}

// Reuse the checked whole-runtime result embedded in generated shards; a template-free build derives it live.
func xaBeX64FpxUserTable() any {
	p := xaAirM4bTmplFpreOnly(xaAirM4bTmplTexts(), map[any]any{})
	if (alLen(p) == 0) {
		return xaAirRtFpreTable()
	} else {
		return p
	}
}

// Zero-alloc tail-recursive operand scan: true iff any operand (including blk-ref/sw-arm) names a private `rt_*` symbol.
// local
func xaBeX64FpxArgsPrivP(args any, rem any) bool {
	if (!pairp(args)) {
		if (rem == nil) {
			return nil
		} else {
			return xaBeX64FpxArgsPrivP(alHead(rem), alTail(rem))
		}
	} else {
		o := alHead(args)
		tag := func() any { if pairp(o) { return alHead(o) }; return nil }()
		if (alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-data"))) {
			nm := xaAirVOpArg1(o)
			if alTruthy(xaBeX64FpxPrivateLabelP(func() any { if stringp(nm) { return nm }; return alStr(nm) }())) {
				return true
			} else {
				return xaBeX64FpxArgsPrivP(alTail(args), rem)
			}
		} else if alEq(tag, alSym("blk-ref")) {
			a2 := xaAirVOpArg2(o)
			if pairp(a2) {
				return xaBeX64FpxArgsPrivP(
					a2,
					func() any { if pairp(alTail(args)) { return alCons(alTail(args), rem) }; return rem }(),
				)
			} else {
				return xaBeX64FpxArgsPrivP(alTail(args), rem)
			}
		} else if alEq(tag, alSym("sw-arm")) {
			br := xaAirVOpArg2(o)
			a2 := func() any { if (pairp(br) && alEq(alHead(br), alSym("blk-ref"))) { return xaAirVOpArg2(br) }; return nil }()
			if pairp(a2) {
				return xaBeX64FpxArgsPrivP(
					a2,
					func() any { if pairp(alTail(args)) { return alCons(alTail(args), rem) }; return rem }(),
				)
			} else {
				return xaBeX64FpxArgsPrivP(alTail(args), rem)
			}
		} else {
			return xaBeX64FpxArgsPrivP(alTail(args), rem)
		}
	}
}

// True when `op` can trigger FP feature legalization or cached-flag folding.
// local
func xaBeX64FpxOpInterestingP(op0 any) any {
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	return alAnd(
		(alLen(op) >= 5),
		func() any {
			return func() any {
				c0 := alAt(op, 0)
				c2 := alAt(op, 2)
				return (((c0 == 118) &&
						(c2 == 102) &&
						(alEqual(op, "v.fma") || alEqual(op, "v.f16.widen") || alEqual(op, "v.f16.narrow"))) ||
					((c0 == 108) &&
						(((c2 == 102) &&
								(alEqual(op, "l.fma") ||
									alEqual(op, "l.fmsub") ||
									alEqual(op, "l.f16.widen") ||
									alEqual(op, "l.f16.narrow") ||
									alEqual(op, "l.ffloor") ||
									alEqual(op, "l.fceil") ||
									alEqual(op, "l.ftrunc"))) ||
							((c2 == 99) && alEqual(op, "l.cpu.has")) ||
							((c2 == 115) && alEqual(op, "l.sym.addr")))))
			}()
		},
	)
}

// One-pass zero-alloc gate for non-runtime user functions: returns t only when an FPX op or private `rt_*` symbol exists.
// local
func xaBeX64FpxUserNeedsP(bs any, b int64, nb int64, is any, i int64, ni int64) bool {
	if (i < ni) {
		in := alVecRef(is, i)
		op := xaAirInstOp(in)
		if (alTruthy(xaBeX64FpxOpInterestingP(op)) ||
			alTruthy(xaBeX64FpxArgsPrivP(xaAirInstArgs(in), nil))) {
			return true
		} else {
			return xaBeX64FpxUserNeedsP(bs, b, nb, is, alWrap((i + 1)), ni)
		}
	} else if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(bs, b)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) && alTruthy(xaBeX64FpxArgsPrivP(xaAirTermArgs(tm), nil))) {
			return true
		} else {
			nis := xaAirBlkInsts(blk)
			return xaBeX64FpxUserNeedsP(bs, alWrap((b + 1)), nb, nis, 0, alLen(nis))
		}
	}
}

// Legalize final x86 AIR before MIR. Only trusted runtime compilation can inherit a computed precondition.
func xaBeX64LegalizeFpx(orig any, p any, runtime any) any {
	bs0 := xaAirFnBlocks(orig)
	if ((runtime == nil) &&
		(p == nil) &&
		(!(alTruthy(xaBeX64FpxUserNeedsP(bs0, 0, xaAirVNblks(bs0), nil, 0, 0))))) {
		return orig
	} else {
		fn := xaBeX64FpxFold(orig)
		bs := xaAirFnBlocks(fn)
		d := xaBeX64FpxDefs(bs, 0, 0, nil, 0)
		mask := (alTail(d) & 11)
		r := xaBeX64FpxSummary(fn, d, runtime)
		nm := xaAirFnName(fn)
		fp := func() any {
			if (alTruthy(p) || alTruthy(runtime)) {
				return p
			} else if (alTruthy(xaBeX64FpxAnyPrivateP(alAt(r, 1))) || alTruthy(xaBeX64FpxAnyPrivateP(alAt(r, 2)))) {
				return xaBeX64FpxUserTable()
			} else {
				return nil
			}
		}()
		own := alAnd(runtime, func() any { return alAnd(fp, func() any { return xaSbGetVal(nm, fp) }) })
		bad := alAnd(fp, func() any { return xaBeX64FpxMember(alAt(r, 2), fp) })
		need := alOr(
			alAt(r, 0),
			func() any {
				return alAnd(fp, func() any { return xaBeX64FpxMember(alAt(r, 1), fp) })
			},
		)
		_check := func() any { if (alTruthy(bad) || (alTruthy(need) && (!alTruthy(own)))) { return func() any { panic(alCat("unproven x64 FP feature in ", nm)) }() }; return true }()
		marked := func() any {
			if alTruthy(own) {
				return xaAirMkFn(
					nm,
					xaAirFnParams(fn),
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					bs,
					xaAirFnValtbl(fn),
					xaAirFnValord(fn),
					xaAirFnBlkidx(fn),
					alCons([]any{"fpre", "avx2-fma"}, xaAirFnAttrs(fn)),
				)
			} else {
				return fn
			}
		}()
		if (mask == 0) {
			return marked
		} else {
			return xaAirOptRebuildFn(
				marked,
				xaBeX64FpxRewriteBlocks(bs, 0, fn, []any{"avx2-fma", "f16c", "sse41"}, 1, nil),
			)
		}
	}
}

// Lower a scalar `l.fma` / `l.fmsub` instruction `ins` (the lower-blk-insts fast path), with the block codegen
// context `ctx` (data map, loc map, vmap, frame), onto codegen state `st`.
func xaBeX64LowerFmaOp(ins any, opstr any, ctx any, st any) any {
	args := xaAirInstArgs(ins)
	d0 := alHead(xaAirInstDsts(ins))
	d0Xloc := xaBeX64VregLoc(xaAirVDstName(d0), alAt(ctx, 2), alAt(ctx, 3), alAt(ctx, 4))
	xaBeX64FpxRequire(ins, "fma3")
	return xaBeX64EmitHwFmaEx(
		nil,
		alEqual(opstr, "l.fmsub"),
		alStr(xaAirVDstType(d0)),
		d0Xloc,
		alHead(args),
		nth(1, args),
		nth(2, args),
		alAt(ctx, 2),
		alAt(ctx, 3),
		alAt(ctx, 4),
		alAt(ctx, 1),
		st,
	)
}

// Fail closed if a native op reaches isel without the backend's dispatch marker.
func xaBeX64FpxRequire(ins any, marker any) any {
	if alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), marker)) {
		return true
	} else {
		panic(alCat("unlegalized x64 FP operation: ", xaAirInstOp(ins)))
	}
}

// Widen a half of the signed-byte inputs in SSE2, then sum adjacent pairs as wrapping i32 lanes.
// local
func xaBeX64SdotI8Half(unpack any, a any, b any, st any) any {
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{unpack, a, a}, __th_1)
	__th_3 := xaBeX64Emit([]any{unpack, b, b}, __th_2)
	__th_4 := xaBeX64Emit([]any{220, a, 8}, __th_3)
	__th_5 := xaBeX64Emit([]any{220, b, 8}, __th_4)
	return xaBeX64Emit([]any{217, a, b}, __th_5)
}

// Regroup four signed-byte products per output lane using two cross-register shuffles.
// local
func xaBeX64SdotI8(a any, b any, hiA any, hiB any, st any) any {
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{152, hiA, a}, __th_1)
	__th_3 := xaBeX64Emit([]any{152, hiB, b}, __th_2)
	__th_4 := xaBeX64SdotI8Half(218, a, b, __th_3)
	__th_5 := xaBeX64SdotI8Half(219, hiA, hiB, __th_4)
	__th_6 := xaBeX64Emit([]any{152, b, a}, __th_5)
	__th_7 := xaBeX64Emit([]any{221, b, hiA, 136}, __th_6)
	__th_8 := xaBeX64Emit([]any{221, a, hiA, 221}, __th_7)
	return xaBeX64Emit([]any{154, a, b}, __th_8)
}

// Preserve the low 128 bits of borrowed registers; legacy SSE instructions preserve their high halves.
// local
func xaBeX64SdotSave(xs any, off any, storeP any, st any) any {
	if (xs == nil) {
		return st
	} else {
		return xaBeX64SdotSave(
			alTail(xs),
			alWrap((off + 16)),
			storeP,
			xaBeX64Emit(
				func() any { if alTruthy(storeP) { return []any{98, 4, off, alHead(xs)} }; return []any{97, alHead(xs), 4, off} }(),
				st,
			),
		)
	}
}

// Four dot temporaries may need to avoid four live XMM locations, so use a wider pool than ordinary isel. Public:
// the FP16 narrowing in src/xa_be_x64_isel_b.aln shares it, and a per-module (XAO) build links the two modules.
func xaBeX64SdotTemp(avoid any) any {
	return xaBeX64PickTempLoop([]any{15, 14, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}, avoid)
}

// Bitmask of XMM/YMM registers assigned to any vreg in frame xloc vector `xm`, or 65535 when `xm` is not a vector.
// local
func xaBeX64SdotUsedXmms(xm any, i int64, n int64, mask int64) any {
	if (!vecp(xm)) {
		return 65535
	} else if (i >= n) {
		return mask
	} else {
		xl := alVecRef(xm, i)
		return xaBeX64SdotUsedXmms(
			xm,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(xl) && (alEq(alHead(xl), alSym("xmm")) || alEq(alHead(xl), alSym("ymm")))) { return (mask | alWrap(alShl(1, alTail(xl)))) }; return mask }(),
		)
	}
}

// Pick an unused XMM temp outside `avoid` when `free15` holds, falling back to `xa-be-x64-sdot-temp`.
// local
func xaBeX64SdotPick(pool any, avoid any, used int64) any {
	if (pool == nil) {
		return xaBeX64SdotTemp(avoid)
	} else if ((!(alTruthy(xaBeX64InListP(alHead(pool), avoid)))) &&
		((alHead(pool) == 15) || ((used & alWrap(alShl(1, alHead(pool)))) == 0))) {
		return alHead(pool)
	} else {
		return xaBeX64SdotPick(alTail(pool), avoid, used)
	}
}

// Subset of `temps` that may hold a live or callee-saved XMM value and must be preserved across `v.sdot`.
// local
func xaBeX64SdotSaves(temps any, free15 any, used int64, acc any) any {
	if (temps == nil) {
		return reverse(acc)
	} else {
		r := alHead(temps)
		return xaBeX64SdotSaves(
			alTail(temps),
			free15,
			used,
			func() any { if (alTruthy(free15) && ((r == 15) || ((used & alWrap(alShl(1, r))) == 0))) { return acc }; return alCons(r, acc) }(),
		)
	}
}

// Lower a signed dot without clobbering a live input, even when the destination aliases the accumulator.
// On SysV/Android (`xmm15` free, all XMMs caller-saved), picks unallocated XMM temps first to avoid stack spills.
func xaBeX64EmitVsdot(dst any, args any, valtbl any, lm any, vm any, fr any, dm any, st any) any {
	acc := alHead(args)
	a := nth(1, args)
	b := nth(2, args)
	i8P := alEqual(nth(0, xaBeX64VecInfo(xaAirVOpType(a, valtbl))), "i8")
	avoid := []any{
		xaBeX64OpXmmId(dst),
		xaBeX64VOpXid(acc, lm, vm, fr),
		xaBeX64VOpXid(a, lm, vm, fr),
		xaBeX64VOpXid(b, lm, vm, fr),
	}
	free15 := xaBeX64XmmFreeP(fr, 15)
	xm := alAt(fr, 25)
	used := func() any { if alTruthy(free15) { return xaBeX64SdotUsedXmms(xm, 0, func() any { if vecp(xm) { return alLen(xm) }; return 0 }(), 0) }; return 65535 }()
	pool := []any{15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0}
	ra := xaBeX64SdotPick(pool, avoid, used)
	rb := xaBeX64SdotPick(pool, alCons(ra, avoid), used)
	ha := func() any { if alTruthy(i8P) { return xaBeX64SdotPick(pool, alCons(rb, alCons(ra, avoid)), used) }; return nil }()
	hb := func() any { if alTruthy(i8P) { return xaBeX64SdotPick(pool, alCons(ha, alCons(rb, alCons(ra, avoid))), used) }; return nil }()
	temps := func() any { if alTruthy(i8P) { return []any{ra, rb, ha, hb} }; return []any{ra, rb} }()
	saves := xaBeX64SdotSaves(temps, free15, used, nil)
	nb := alWrap((xaListLen(saves) * 16))
	s00 := func() any {
		if (nb > 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{12, 4, nb}, __th_1)
			return xaBeX64SdotSave(saves, 0, true, __th_2)
		} else {
			return st
		}
	}()
	s0 := func() any {
		__th_1 := s00
		__th_2 := xaBeX64LoadOpXmm(a, ra, lm, vm, fr, dm, __th_1)
		return xaBeX64LoadOpXmm(b, rb, lm, vm, fr, dm, __th_2)
	}()
	s1 := func() any { if alTruthy(i8P) { return xaBeX64SdotI8(ra, rb, ha, hb, s0) }; return xaBeX64Emit([]any{217, ra, rb}, s0) }()
	s2 := func() any {
		__th_1 := s1
		__th_2 := xaBeX64LoadOpXmm(acc, rb, lm, vm, fr, dm, __th_1)
		__th_3 := xaBeX64Emit([]any{154, ra, rb}, __th_2)
		return xaBeX64StoreXmm(dst, ra, fr, __th_3)
	}()
	if (nb > 0) {
		__th_1 := s2
		__th_2 := xaBeX64SdotSave(saves, 0, nil, __th_1)
		return xaBeX64Emit([]any{11, 4, nb}, __th_2)
	} else {
		return s2
	}
}

// Text of `(rt-air-v1 ...)` appended to an x86-64 MIR dump, or "" for dump-only mode without a linked image.
func xaBeX64MirDumpRtAir(lmod any) any {
	if (vecp(lmod) && (alLen(lmod) > 0) && alEq(alAt(lmod, 0), alSym("rt-air-ctx"))) {
		return xaM4bBuildRtAirV1(lmod)
	} else {
		return ""
	}
}

