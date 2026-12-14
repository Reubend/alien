// [Alien pure view (go) | 155 fns, 0 structs | 0 effectful]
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

// Normalizes an Alien-S v2 keyword (symbol, string, or nil) to a lowercase string for dispatch.
func xaAirRtKwStr(x any) any {
	if (x == nil) {
		return "nil"
	} else if symbolp(x) {
		return alStr(x)
	} else if stringp(x) {
		return stringDowncase(x)
	} else {
		return nil
	}
}

// Extracts a routine, data, or symbol label name verbatim from a string or symbol.
func xaAirRtLblStr(x any) any {
	if stringp(x) {
		return x
	} else if symbolp(x) {
		return alStr(x)
	} else {
		return nil
	}
}

// Parses and validates an Alien-S v2 type designator against the AIR type system: a scalar type name, or a
// `(vec ELEM LANES)` SIMD vector type (canonicalized by the AIR type parser).
func xaAirRtParseTy(x any) any {
	if symbolp(x) {
		s := alStr(x)
		if alTruthy(xaAirTypeValidP(s)) {
			return s
		} else {
			panic(alCat("xa-air-rt: invalid type ", s))
		}
	} else if stringp(x) {
		if alTruthy(xaAirTypeValidP(x)) {
			return x
		} else {
			panic(alCat("xa-air-rt: invalid type ", x))
		}
	} else if pairp(x) {
		r := xaAirParseType(x)
		if alTruthy(xaAirErrP(r)) {
			panic(alTail(r))
		} else {
			return alTail(r)
		}
	} else {
		panic("xa-air-rt: type must be symbol, string or (vec ELEM LANES)")
	}
}

// Wraps a list of SSA variable names into (var name) AIR operands in original order.
func xaAirRtRevMapVars(vnames any, acc any) any {
	if (vnames == nil) {
		return reverse(acc)
	} else {
		return xaAirRtRevMapVars(alTail(vnames), alCons([]any{alSym("var"), alHead(vnames)}, acc))
	}
}

// Tail-recursive equality membership check for small Stage-0 slot-ID and symbol lists.
func xaAirRtInListP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaAirRtInListP(x, alTail(xs))
	}
}

// Removes all occurrences of a symbol from a list while preserving relative order.
func xaAirRtDelSymLoop(xs any, nm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), nm) {
		return xaAirRtDelSymLoop(alTail(xs), nm, acc)
	} else {
		return xaAirRtDelSymLoop(alTail(xs), nm, alCons(alHead(xs), acc))
	}
}

// Allocates a fresh 7-slot hot / 9-slot cold SSA lowering state for one Alien-S v2 routine.
func xaAirRtMkSt(target any, fnSigs any, fnRets any) any {
	return []any{
		0,
		nil,
		nil,
		[]any{0, map[any]any{}, map[any]any{}, map[any]any{}, nil, target, fnSigs, fnRets, nil},
		0,
		map[any]any{},
		nil,
	}
}

// Reports whether the lowerer currently has an open basic block accepting instructions.
func xaAirRtStOpenP(st any) any {
	return (!(alVecRef(st, 6) == nil))
}

// Returns the label name of the currently open basic block, or nil when closed.
func xaAirRtStBname(st any) any {
	b := alVecRef(st, 6)
	if (b == nil) {
		return nil
	} else {
		return alVecRef(b, 0)
	}
}

// Returns the SSA block-parameter list of the currently open basic block, or nil when closed.
func xaAirRtStBparams(st any) any {
	b := alVecRef(st, 6)
	if (b == nil) {
		return nil
	} else {
		return alVecRef(b, 1)
	}
}

// Returns the attribute list (e.g. loop-header) of the currently open basic block.
func xaAirRtStBattrs(st any) any {
	b := alVecRef(st, 6)
	if (b == nil) {
		return nil
	} else {
		return alVecRef(b, 2)
	}
}

// Returns the reversed instruction accumulator for the currently open basic block.
func xaAirRtStInsts(st any) any {
	return alVecRef(st, 1)
}

// Returns the reversed list of already-closed raw basic blocks for the current routine.
func xaAirRtStFblks(st any) any {
	return alVecRef(st, 2)
}

// Returns the next monotonically increasing SSA value-ID counter from the hot state.
func xaAirRtStVid(st any) any {
	return alVecRef(st, 0)
}

// Returns the next basic-block-ID counter from the hot state.
func xaAirRtStBid(st any) any {
	return alVecRef(st, 4)
}

// Returns the map of already-allocated SSA value and block names to prevent collisions.
func xaAirRtStUsed(st any) any {
	return alVecRef(st, 5)
}

// Returns the next lexical variable slot-ID counter from the cold state.
func xaAirRtStSid(st any) any {
	return alVecRef(alVecRef(st, 3), 0)
}

// Returns the lexical variable-name to slot-ID map active at the current program point.
func xaAirRtStEnv(st any) any {
	return alVecRef(alVecRef(st, 3), 1)
}

// Returns the slot-ID to AIR type map for all lexical variables in the current routine.
func xaAirRtStStys(st any) any {
	return alVecRef(alVecRef(st, 3), 2)
}

// Returns the current SSA operand map (slot-ID -> AIR operand) tracking mutable variable versions.
func xaAirRtStSvals(st any) any {
	return alVecRef(alVecRef(st, 3), 3)
}

// Returns the stack of enclosing while-loop descriptors used to lower break and continue.
func xaAirRtStLoops(st any) any {
	return alVecRef(alVecRef(st, 3), 4)
}

// Returns the compilation target string ("x86-64", "aarch64", or "portable") for impl selection.
func xaAirRtStTarget(st any) any {
	return alVecRef(alVecRef(st, 3), 5)
}

// Returns the module-wide routine-name to return-type-list map for call lowering.
func xaAirRtStSigs(st any) any {
	return alVecRef(alVecRef(st, 3), 6)
}

// Returns the declared return-type list of the routine currently being lowered.
func xaAirRtStRets(st any) any {
	return alVecRef(alVecRef(st, 3), 7)
}

// Returns the ordered list of in-scope lexical slot IDs eligible for join-point block parameters.
func xaAirRtStAsids(st any) any {
	return alVecRef(alVecRef(st, 3), 8)
}

// Returns the open block's typed Alien-S address cache (alist of `"ptr idx"` keys to `l.ptr.add` results), or nil.
// Each entry was computed in this block or in a block that dominates it (see xa-air-rt-s-guarded).
func xaAirRtStPcache(st any) any {
	b := alVecRef(st, 6)
	if ((b == nil) || (alLen(b) < 4)) {
		return nil
	} else {
		return alVecRef(b, 3)
	}
}

// Replaces the open block's address cache; a closed block keeps no cache.
func xaAirRtStSetPcache(st any, c any) any {
	b := alVecRef(st, 6)
	if (b == nil) {
		return st
	} else {
		return []any{
			alVecRef(st, 0),
			alVecRef(st, 1),
			alVecRef(st, 2),
			alVecRef(st, 3),
			alVecRef(st, 4),
			alVecRef(st, 5),
			[]any{alVecRef(b, 0), alVecRef(b, 1), alVecRef(b, 2), c},
		}
	}
}

// Functionally replaces the 9-slot cold state vector while keeping all hot slots.
func xaAirRtStWithCold(st any, ncold any) any {
	return []any{
		alVecRef(st, 0),
		alVecRef(st, 1),
		alVecRef(st, 2),
		ncold,
		alVecRef(st, 4),
		alVecRef(st, 5),
		alVecRef(st, 6),
	}
}

// Updates the open basic block descriptor, current instruction list, and closed block list.
func xaAirRtStSetBlk(st any, cbid any, bname any, bparams any, battrs any, instsRev any, fblksRev any) any {
	return []any{
		alVecRef(st, 0),
		instsRev,
		fblksRev,
		alVecRef(st, 3),
		alVecRef(st, 4),
		alVecRef(st, 5),
		func() any { if (cbid == nil) { return nil }; return []any{bname, bparams, battrs} }(),
	}
}

// Updates the SSA value/block ID counters and reserved-name set after allocating a fresh name.
func xaAirRtStSetIds(st any, vid any, bid any, used any) any {
	return []any{vid, alVecRef(st, 1), alVecRef(st, 2), alVecRef(st, 3), bid, used, alVecRef(st, 6)}
}

// Replaces lexical environment, slot-type/value maps, and active slot-ID list on scope changes.
func xaAirRtStSetVars(st any, sidCnt any, env any, stys any, svals any, asids any) any {
	c := alVecRef(st, 3)
	return xaAirRtStWithCold(
		st,
		[]any{
			sidCnt,
			env,
			stys,
			svals,
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			alVecRef(c, 7),
			asids,
		},
	)
}

// Replaces only the current slot-ID to SSA-operand map (used on set! and CFG joins).
func xaAirRtStSetSvals(st any, svals any) any {
	c := alVecRef(st, 3)
	return xaAirRtStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			svals,
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			alVecRef(c, 7),
			alVecRef(c, 8),
		},
	)
}

// Replaces the active while-loop stack when entering or leaving a loop body.
func xaAirRtStSetLoops(st any, loops any) any {
	c := alVecRef(st, 3)
	return xaAirRtStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			alVecRef(c, 3),
			loops,
			alVecRef(c, 5),
			alVecRef(c, 6),
			alVecRef(c, 7),
			alVecRef(c, 8),
		},
	)
}

// Probes prefixed numeric candidates until finding an unused SSA value or block name.
func xaAirRtFreshNameLoop(pfx any, id any, used any) any {
	cand := alCat(pfx, alStr(id))
	if alTruthy(xaSbHasP(cand, used)) {
		return xaAirRtFreshNameLoop(pfx, alWrap((id + 1)), used)
	} else {
		return []any{cand, alWrap((id + 1)), xaSbPut(cand, true, used)}
	}
}

// Allocates a collision-free SSA value name with the given prefix and advances the value counter.
func xaAirRtFreshVal(pfx any, st any) any {
	r := xaAirRtFreshNameLoop(pfx, xaAirRtStVid(st), xaAirRtStUsed(st))
	return alCons(nth(0, r), xaAirRtStSetIds(st, nth(1, r), xaAirRtStBid(st), nth(2, r)))
}

// Allocates a collision-free basic block label with the given prefix and advances the block counter.
func xaAirRtFreshBlk(pfx any, st any) any {
	r := xaAirRtFreshNameLoop(pfx, xaAirRtStBid(st), xaAirRtStUsed(st))
	return alCons(nth(0, r), xaAirRtStSetIds(st, xaAirRtStVid(st), nth(1, r), nth(2, r)))
}

// Opens a new basic block with empty instruction list, ready to receive lowered AIR instructions.
func xaAirRtOpenBlk(bname any, bparams any, battrs any, st any) any {
	return xaAirRtStSetBlk(st, 1, bname, bparams, battrs, nil, xaAirRtStFblks(st))
}

// Appends an AIR instruction to the currently open block, dropping instructions in unreachable code.
func xaAirRtPushInst(ins any, st any) any {
	if (!alTruthy(xaAirRtStOpenP(st))) {
		return st
	} else {
		return []any{
			alVecRef(st, 0),
			alCons(ins, alVecRef(st, 1)),
			alVecRef(st, 2),
			alVecRef(st, 3),
			alVecRef(st, 4),
			alVecRef(st, 5),
			alVecRef(st, 6),
		}
	}
}

// Finalizes the open basic block with its terminator and pushes it onto the closed-blocks list.
func xaAirRtCloseBlk(term any, st any) any {
	if (!alTruthy(xaAirRtStOpenP(st))) {
		return st
	} else {
		fb := []any{
			xaAirRtStBname(st),
			xaAirRtStBparams(st),
			reverse(xaAirRtStInsts(st)),
			term,
			xaAirRtStBattrs(st),
		}
		return xaAirRtStSetBlk(st, nil, nil, nil, nil, nil, alCons(fb, xaAirRtStFblks(st)))
	}
}

// Emits a single-result AIR instruction with attributes, returning ((var . ty) . next-state); the fresh
// name and the instruction push share one hot-state rebuild (the push is dropped in unreachable code).
func xaAirRtEmit1Attrs(pfx any, ty any, op any, args any, attrs any, st any) any {
	r := xaAirRtFreshNameLoop(pfx, alVecRef(st, 0), alVecRef(st, 5))
	vn := alHead(r)
	ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, nil, nil, attrs)
	insts := func() any { if (alVecRef(st, 6) == nil) { return alVecRef(st, 1) }; return alCons(ins, alVecRef(st, 1)) }()
	return alCons(alCons([]any{alSym("var"), vn}, ty), []any{
		nth(1, r),
		insts,
		alVecRef(st, 2),
		alVecRef(st, 3),
		alVecRef(st, 4),
		nth(2, r),
		alVecRef(st, 6),
	})
}

// Emits a single-result AIR instruction without extra attributes, returning ((var . ty) . next-state).
func xaAirRtEmit1(pfx any, ty any, op any, args any, st any) any {
	return xaAirRtEmit1Attrs(pfx, ty, op, args, nil, st)
}

// Emits a zero-result side-effecting AIR instruction carrying explicit attributes (e.g. memory ordering).
func xaAirRtEmit0Attrs(op any, args any, attrs any, st any) any {
	return xaAirRtPushInst(xaAirMkInst(nil, op, args, nil, nil, attrs), st)
}

// Emits a zero-result side-effecting AIR instruction (stores, fences, memcpy, void calls).
func xaAirRtEmit0(op any, args any, st any) any {
	return xaAirRtEmit0Attrs(op, args, nil, st)
}

// Allocates a new lexical slot ID, binding a source variable name to its AIR type and initial operand.
func xaAirRtBindSlot(nm any, ty any, op any, st any) any {
	sid := xaAirRtStSid(st)
	env := xaSbPut(nm, sid, xaAirRtStEnv(st))
	stys := xaSbPut(sid, ty, xaAirRtStStys(st))
	svals := xaSbPut(sid, op, xaAirRtStSvals(st))
	asids := alCons(sid, xaAirRtStAsids(st))
	return xaAirRtStSetVars(st, alWrap((sid + 1)), env, stys, svals, asids)
}

// Collects identifier names introduced by a let/let*/let-mv binding list for shadowing analysis.
func xaAirRtExtractBindingsNames(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		b := alHead(bs)
		if (pairp(b) && pairp(alTail(b))) {
			nm := xaAirIdentStr(alHead(b))
			return xaAirRtExtractBindingsNames(
				alTail(bs),
				func() any { if stringp(nm) { return alCons(nm, acc) }; return acc }(),
			)
		} else {
			return xaAirRtExtractBindingsNames(alTail(bs), acc)
		}
	}
}

// Masks shadowed local variable names to nil in a scan environment so inner set! forms are ignored.
func xaAirRtShadowEnv(names any, env any) any {
	if (names == nil) {
		return env
	} else {
		return xaAirRtShadowEnv(alTail(names), xaSbPut(alHead(names), nil, env))
	}
}

// Worklist-scans a while-loop body for outer slot IDs mutated by set! to determine loop-header SSA params.
func xaAirRtScanMutLoop(wl any, sidsRev any, seen any) any {
	if (wl == nil) {
		return reverse(sidsRev)
	} else {
		item := alHead(wl)
		rem := alTail(wl)
		form := alHead(item)
		env := alTail(item)
		if (!(pairp(form) && alTruthy(xaAirProperListP(form)))) {
			return xaAirRtScanMutLoop(rem, sidsRev, seen)
		} else {
			hd := xaAirRtKwStr(alHead(form))
			if alEqual(hd, "set!") {
				nm := xaAirIdentStr(nth(1, form))
				h := func() any { if stringp(nm) { return xaSbGet(nm, env) }; return nil }()
				sid := func() any { if (h == nil) { return nil }; return alTail(h) }()
				if ((!(sid == nil)) && (xaAirRtInListP(sid, seen) == nil)) {
					return xaAirRtScanMutLoop(rem, alCons(sid, sidsRev), alCons(sid, seen))
				} else {
					return xaAirRtScanMutLoop(rem, sidsRev, seen)
				}
			} else if (alEqual(hd, "let") || alEqual(hd, "let*")) {
				bnames := xaAirRtExtractBindingsNames(nth(1, form), nil)
				nenv := xaAirRtShadowEnv(bnames, env)
				body := alTail(alTail(form))
				wl1 := xaAirRtPushForms(body, nenv, rem)
				return xaAirRtScanMutLoop(wl1, sidsRev, seen)
			} else if alEqual(hd, "let-mv") {
				bnames := xaAirRtExtractBindingsNames(nth(1, form), nil)
				nenv := xaAirRtShadowEnv(bnames, env)
				body := alTail(alTail(alTail(form)))
				wl1 := xaAirRtPushForms(body, nenv, rem)
				return xaAirRtScanMutLoop(wl1, sidsRev, seen)
			} else if alEqual(hd, "if") {
				w0 := func() any { if (xaListLen(form) >= 4) { return alCons(alCons(nth(3, form), env), rem) }; return rem }()
				w1 := func() any { if (xaListLen(form) >= 3) { return alCons(alCons(nth(2, form), env), w0) }; return w0 }()
				return xaAirRtScanMutLoop(w1, sidsRev, seen)
			} else if (alEqual(hd, "progn") || alEqual(hd, "when") || alEqual(hd, "unless") || alEqual(hd, "while")) {
				sub := func() any { if alEqual(hd, "progn") { return alTail(form) }; return alTail(alTail(form)) }()
				return xaAirRtScanMutLoop(xaAirRtPushForms(sub, env, rem), sidsRev, seen)
			} else if alEqual(hd, "impl") {
				wl1 := xaAirRtPushImplBodies(alTail(form), env, rem)
				return xaAirRtScanMutLoop(wl1, sidsRev, seen)
			} else {
				return xaAirRtScanMutLoop(rem, sidsRev, seen)
			}
		}
	}
}

// Pairs each form with its lexical scan environment and prepends them onto the mutation-scan worklist.
func xaAirRtPushFormsAcc(xs any, env any, acc any, wl any) any {
	if (xs == nil) {
		return xaRevPrepend(acc, wl)
	} else {
		return xaAirRtPushFormsAcc(alTail(xs), env, alCons(alCons(alHead(xs), env), acc), wl)
	}
}

// Enqueues a sequence of AST forms under one scan environment onto the mutation-scan worklist.
func xaAirRtPushForms(xs any, env any, wl any) any {
	return xaAirRtPushFormsAcc(xs, env, nil, wl)
}

// Enqueues all target-conditional (impl ...) arm bodies for conservative loop-mutation analysis.
func xaAirRtPushImplBodies(arms any, env any, wl any) any {
	if (arms == nil) {
		return wl
	} else {
		arm := alHead(arms)
		return xaAirRtPushImplBodies(
			alTail(arms),
			env,
			func() any { if pairp(arm) { return xaAirRtPushForms(alTail(arm), env, wl) }; return wl }(),
		)
	}
}

// Parses an Alien-S v2 routine parameter list ((name ty) ...) into AIR parameter descriptors.
func xaAirRtParseParamList(pforms any, acc any) any {
	if (pforms == nil) {
		return reverse(acc)
	} else {
		p := alHead(pforms)
		if (!(pairp(p) && alEqual(xaListLen(p), 2))) {
			panic("xa-air-rt: routine param must be (name ty)")
		} else {
			nm := xaAirIdentStr(nth(0, p))
			ty := xaAirRtParseTy(nth(1, p))
			return xaAirRtParseParamList(alTail(pforms), alCons([]any{nm, ty, nil}, acc))
		}
	}
}

// Parses and validates a routine's (-> (ty ...)) return-type list.
func xaAirRtParseRetList(rforms any, acc any) any {
	if (rforms == nil) {
		return reverse(acc)
	} else {
		return xaAirRtParseRetList(alTail(rforms), alCons(xaAirRtParseTy(alHead(rforms)), acc))
	}
}

// Extracts string label aliases from an (entry ...) routine attribute.
func xaAirRtParseEntryNames(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		s := xaAirRtLblStr(alHead(xs))
		if stringp(s) {
			return xaAirRtParseEntryNames(alTail(xs), alCons(s, acc))
		} else {
			panic("xa-air-rt: invalid entry alias name")
		}
	}
}

// Parses a routine's (attrs ...) clause into normalized AIR attribute strings and (entry ...) pairs.
func xaAirRtParseAttrs(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		a := alHead(xs)
		if (symbolp(a) || stringp(a)) {
			return xaAirRtParseAttrs(alTail(xs), alCons(xaAirRtKwStr(a), acc))
		} else if (pairp(a) && alTruthy(xaAirProperListP(a))) {
			hd := xaAirRtKwStr(alHead(a))
			if alEqual(hd, "entry") {
				return xaAirRtParseAttrs(
					alTail(xs),
					alCons(alCons("entry", xaAirRtParseEntryNames(alTail(a), nil)), acc),
				)
			} else {
				return xaAirRtParseAttrs(alTail(xs), alCons(alCons(hd, alTail(a)), acc))
			}
		} else {
			panic("xa-air-rt: invalid routine attr")
		}
	}
}

// Parses a top-level (routine name params [-> rets] [(attrs ...)] body...) header.
func xaAirRtParseRoutineHdr(form any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)) && (xaListLen(form) >= 3))) {
		panic("xa-air-rt: malformed routine form")
	} else {
		hd := xaAirRtKwStr(nth(0, form))
		fname := xaAirRtLblStr(nth(1, form))
		params := xaAirRtParseParamList(nth(2, form), nil)
		tail0 := alTail(alTail(alTail(form)))
		hasArrow := (pairp(tail0) && alEqual(xaAirRtKwStr(alHead(tail0)), "->"))
		rets := func() any {
			if alTruthy(hasArrow) {
				rf := nth(1, tail0)
				if (rf == nil) {
					return nil
				} else {
					return xaAirRtParseRetList(rf, nil)
				}
			} else {
				return nil
			}
		}()
		tail1 := func() any { if alTruthy(hasArrow) { return alTail(alTail(tail0)) }; return tail0 }()
		hasAttrs := (pairp(tail1) && pairp(alHead(tail1)) && alEqual(xaAirRtKwStr(alHead(alHead(tail1))), "attrs"))
		attrs := func() any { if alTruthy(hasAttrs) { return xaAirRtParseAttrs(alTail(alHead(tail1)), nil) }; return nil }()
		body := func() any { if alTruthy(hasAttrs) { return alTail(tail1) }; return tail1 }()
		if ((!(alEqual(hd, "routine"))) || (!stringp(fname))) {
			panic("xa-air-rt: expected (routine name ...)")
		} else {
			return []any{fname, params, rets, attrs, body}
		}
	}
}

// Reports whether an external hand-assembled trampoline symbol is a non-GC leaf (read/write only).
func xaAirRtNogcExtP(fnm any) any {
	return (alEqual(fnm, "rt_sha256_blocks_shani") ||
		alEqual(fnm, "rt_sha1_blocks_shani") ||
		alEqual(fnm, "rt_crc32c_hw") ||
		alEqual(fnm, "rt_x64_detect_avx2_fma") ||
		alEqual(fnm, "rt_x64_detect_avx512vl_dq") ||
		alEqual(fnm, "rt_x64_detect_sse41") ||
		alEqual(fnm, "rt_x64_detect_sha_ni") ||
		alEqual(fnm, "rt_aead_hw_probe") ||
		alEqual(fnm, "rt_aead_aes128_ecb_hw") ||
		alEqual(fnm, "rt_aead_aes_ecb_hw") ||
		alEqual(fnm, "rt_aead_aes128_cbcmac_hw") ||
		alEqual(fnm, "rt_aead_aes128_ctr_hw") ||
		alEqual(fnm, "rt_aead_aes128_gcm_hw") ||
		alEqual(fnm, "rt_aead_aes256_gcm_hw") ||
		alEqual(fnm, "rt_aead_chacha20_avx2") ||
		alEqual(fnm, "rt_aead_chacha20_avx512") ||
		alEqual(fnm, "rt_aead_aes256_gcm_siv_hw") ||
		alEqual(fnm, "rt_argon2_fill_block_avx512") ||
		alEqual(fnm, "rt_argon2_fill_block_avx2") ||
		alEqual(fnm, "rt_sha512_hw_probe") ||
		alEqual(fnm, "rt_sha512_blocks_hw") ||
		alEqual(fnm, "rt_sha512_blocks_avx512") ||
		alEqual(fnm, "rt_pqc_hw_probe") ||
		alEqual(fnm, "rt_keccak4x_hw") ||
		alEqual(fnm, "rt_keccak1x_hw") ||
		alEqual(fnm, "rt_keccak1x_avx512") ||
		alEqual(fnm, "rt_keccak1x_absorb_avx512") ||
		alEqual(fnm, "rt_pqmul_avx2") ||
		alEqual(fnm, "rt_ntt_avx2") ||
		alEqual(fnm, "rt_ecc_hw_probe") ||
		alEqual(fnm, "rt_fe25519_mul_hw") ||
		alEqual(fnm, "rt_fe25519_sq_hw") ||
		alEqual(fnm, "rt_p256_mont_mul_hw") ||
		alEqual(fnm, "rt_p256_mont_sq_hw") ||
		alEqual(fnm, "rt_fe25519_add_hw") ||
		alEqual(fnm, "rt_fe25519_sub_hw") ||
		alEqual(fnm, "rt_p256_add_hw") ||
		alEqual(fnm, "rt_p256_sub_hw") ||
		alEqual(fnm, "rt_p256_dbl_hw") ||
		alEqual(fnm, "rt_p256_madd_hw") ||
		alEqual(fnm, "rt_fe25519_ed_dbl_hw") ||
		alEqual(fnm, "rt_fe25519_ed_add_hw") ||
		alEqual(fnm, "rt_ecc_lookup_hw") ||
		alEqual(fnm, "rt_p384_mont_mul_hw") ||
		alEqual(fnm, "rt_p384_mont_sq_hw") ||
		alEqual(fnm, "rt_p384_add_hw") ||
		alEqual(fnm, "rt_p384_sub_hw") ||
		alEqual(fnm, "rt_p384_lookup_hw") ||
		alEqual(fnm, "rt_modexp_hw_probe") ||
		alEqual(fnm, "rt_mont_mul_hw") ||
		alEqual(fnm, "rt_mont_sqr_hw") ||
		alEqual(fnm, "rt_mont_gather_hw") ||
		alEqual(fnm, "rt_mont_rmodn_hw") ||
		alEqual(fnm, "rt_ffi_bmi2_probe") ||
		alEqual(fnm, "rt_ffi_leb128_dec_bmi2") ||
		alEqual(fnm, "rt_ffi_leb128_enc_bmi2"))
}

// Seeds the routine signature map with return types for hand-assembled trampolines and GC/allocator entries.
func xaAirRtDefaultSigs() any {
	m := map[any]any{}
	m_2 := xaSbPut("rt_gc_entry", nil, m)
	m_3 := xaSbPut("rt_alloc", []any{"i64"}, m_2)
	m_4 := xaSbPut("rt_alloc_slow", []any{"i64"}, m_3)
	m_5 := xaSbPut("rt_call_clo", []any{"val"}, m_4)
	m_6 := xaSbPut("rt_call_clo_vec", []any{"val"}, m_5)
	m_7 := xaSbPut("rt_clone_thread", []any{"i64"}, m_6)
	m_8 := xaSbPut("rt_jit_invoke_tramp", []any{"val"}, m_7)
	m_9 := xaSbPut("rt_sb_longjmp", nil, m_8)
	m_10 := xaSbPut("rt_sha256_blocks_shani", nil, m_9)
	m_11 := xaSbPut("rt_sha1_blocks_shani", nil, m_10)
	m_12 := xaSbPut("rt_crc32c_hw", []any{"i64"}, m_11)
	m_13 := xaSbPut("rt_x64_detect_avx2_fma", nil, m_12)
	m_14 := xaSbPut("rt_x64_detect_avx512vl_dq", nil, m_13)
	m_15 := xaSbPut("rt_x64_detect_sse41", nil, m_14)
	m_16 := xaSbPut("rt_x64_detect_sha_ni", nil, m_15)
	m_17 := xaSbPut("rt_aead_hw_probe", []any{"i64"}, m_16)
	m_18 := xaSbPut("rt_aead_aes128_ecb_hw", []any{"i64"}, m_17)
	m_19 := xaSbPut("rt_aead_aes_ecb_hw", []any{"i64"}, m_18)
	m_20 := xaSbPut("rt_aead_aes128_cbcmac_hw", []any{"i64"}, m_19)
	m_21 := xaSbPut("rt_aead_aes128_ctr_hw", []any{"i64"}, m_20)
	m_22 := xaSbPut("rt_aead_aes128_gcm_hw", []any{"i64"}, m_21)
	m_23 := xaSbPut("rt_aead_aes256_gcm_hw", []any{"i64"}, m_22)
	m_24 := xaSbPut("rt_aead_chacha20_avx2", []any{"i64"}, m_23)
	m_25 := xaSbPut("rt_aead_chacha20_avx512", []any{"i64"}, m_24)
	m_26 := xaSbPut("rt_aead_aes256_gcm_siv_hw", []any{"i64"}, m_25)
	m_27 := xaSbPut("rt_argon2_fill_block_avx512", []any{"i64"}, m_26)
	m_28 := xaSbPut("rt_argon2_fill_block_avx2", []any{"i64"}, m_27)
	m_29 := xaSbPut("rt_sha512_hw_probe", []any{"i64"}, m_28)
	m_30 := xaSbPut("rt_wasm_memory_size", []any{"i64"}, m_29)
	m_31 := xaSbPut("rt_sha512_blocks_hw", []any{"i64"}, m_30)
	m_32 := xaSbPut("rt_sha512_blocks_avx512", []any{"i64"}, m_31)
	m_33 := xaSbPut("rt_pqc_hw_probe", []any{"i64"}, m_32)
	m_34 := xaSbPut("rt_keccak4x_hw", []any{"i64"}, m_33)
	m_35 := xaSbPut("rt_keccak1x_hw", []any{"i64"}, m_34)
	m_36 := xaSbPut("rt_keccak1x_avx512", []any{"i64"}, m_35)
	m_37 := xaSbPut("rt_keccak1x_absorb_avx512", []any{"i64"}, m_36)
	m_38 := xaSbPut("rt_pqmul_avx2", []any{"i64"}, m_37)
	m_39 := xaSbPut("rt_ntt_avx2", []any{"i64"}, m_38)
	m_40 := xaSbPut("rt_ecc_hw_probe", []any{"i64"}, m_39)
	m_41 := xaSbPut("rt_fe25519_mul_hw", []any{"i64"}, m_40)
	m_42 := xaSbPut("rt_fe25519_sq_hw", []any{"i64"}, m_41)
	m_43 := xaSbPut("rt_p256_mont_mul_hw", []any{"i64"}, m_42)
	m_44 := xaSbPut("rt_p256_mont_sq_hw", []any{"i64"}, m_43)
	m_45 := xaSbPut("rt_fe25519_add_hw", []any{"i64"}, m_44)
	m_46 := xaSbPut("rt_fe25519_sub_hw", []any{"i64"}, m_45)
	m_47 := xaSbPut("rt_p256_add_hw", []any{"i64"}, m_46)
	m_48 := xaSbPut("rt_p256_sub_hw", []any{"i64"}, m_47)
	m_49 := xaSbPut("rt_p256_dbl_hw", []any{"i64"}, m_48)
	m_50 := xaSbPut("rt_p256_madd_hw", []any{"i64"}, m_49)
	m_51 := xaSbPut("rt_fe25519_ed_dbl_hw", []any{"i64"}, m_50)
	m_52 := xaSbPut("rt_fe25519_ed_add_hw", []any{"i64"}, m_51)
	m_53 := xaSbPut("rt_ecc_lookup_hw", []any{"i64"}, m_52)
	m_54 := xaSbPut("rt_p384_mont_mul_hw", []any{"i64"}, m_53)
	m_55 := xaSbPut("rt_p384_mont_sq_hw", []any{"i64"}, m_54)
	m_56 := xaSbPut("rt_p384_add_hw", []any{"i64"}, m_55)
	m_57 := xaSbPut("rt_p384_sub_hw", []any{"i64"}, m_56)
	m_58 := xaSbPut("rt_p384_lookup_hw", []any{"i64"}, m_57)
	m_59 := xaSbPut("rt_modexp_hw_probe", []any{"i64"}, m_58)
	m_60 := xaSbPut("rt_mont_mul_hw", []any{"i64"}, m_59)
	m_61 := xaSbPut("rt_mont_sqr_hw", []any{"i64"}, m_60)
	m_62 := xaSbPut("rt_mont_gather_hw", []any{"i64"}, m_61)
	m_63 := xaSbPut("rt_mont_rmodn_hw", []any{"i64"}, m_62)
	m_64 := xaSbPut("rt_ffi_bmi2_probe", []any{"i64"}, m_63)
	m_65 := xaSbPut("rt_ffi_leb128_dec_bmi2", []any{"val"}, m_64)
	m_66 := xaSbPut("rt_ffi_leb128_enc_bmi2", []any{"val"}, m_65)
	m_67 := xaSbPut("rt_b_xa_try", []any{"val"}, m_66)
	m_68 := xaSbPut("rt_unwind_return", nil, m_67)
	m_69 := xaSbPut("rt_lib_run_init_on_tc", []any{"i64"}, m_68)
	m_70 := xaSbPut("rt_restore_heap_regs", nil, m_69)
	m_71 := xaSbPut("xa_init_program", nil, m_70)
	return m_71
}

// Pre-scans module forms to collect every routine's declared return-type list before lowering calls.
func xaAirRtScanModSigs(forms any, sigs any) any {
	if (forms == nil) {
		return sigs
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			hdr := xaAirRtParseRoutineHdr(f)
			return xaAirRtScanModSigs(alTail(forms), xaSbPut(nth(0, hdr), nth(2, hdr), sigs))
		} else {
			return xaAirRtScanModSigs(alTail(forms), sigs)
		}
	}
}

// Maps an Alien-S v2 integer/bitwise binary operator keyword to its AIR-L opcode.
func xaAirRtBinAluOp(hd any) any {
	if alEqual(hd, "+") {
		return "l.add"
	} else if alEqual(hd, "-") {
		return "l.sub"
	} else if alEqual(hd, "*") {
		return "l.mul"
	} else if alEqual(hd, "sdiv") {
		return "l.sdiv"
	} else if alEqual(hd, "srem") {
		return "l.srem"
	} else if alEqual(hd, "udiv") {
		return "l.udiv"
	} else if alEqual(hd, "urem") {
		return "l.urem"
	} else if alEqual(hd, "and") {
		return "l.and"
	} else if alEqual(hd, "or") {
		return "l.or"
	} else if alEqual(hd, "xor") {
		return "l.xor"
	} else if alEqual(hd, "shl") {
		return "l.shl"
	} else if alEqual(hd, "shr") {
		return "l.shr"
	} else if alEqual(hd, "sar") {
		return "l.sar"
	} else {
		return nil
	}
}

// Maps an Alien-S v2 signed or unsigned integer comparison keyword to its AIR-L opcode.
func xaAirRtCmpOp(hd any) any {
	if alEqual(hd, "==") {
		return "l.eq"
	} else if alEqual(hd, "!=") {
		return "l.ne"
	} else if alEqual(hd, "<") {
		return "l.lt"
	} else if alEqual(hd, "<=") {
		return "l.le"
	} else if alEqual(hd, ">") {
		return "l.gt"
	} else if alEqual(hd, ">=") {
		return "l.ge"
	} else if alEqual(hd, "u<") {
		return "l.ult"
	} else if alEqual(hd, "u<=") {
		return "l.ule"
	} else if alEqual(hd, "u>") {
		return "l.ugt"
	} else if alEqual(hd, "u>=") {
		return "l.uge"
	} else {
		return nil
	}
}

// Maps an Alien-S v2 f64 or f32 binary arithmetic keyword to its (AIR-L-opcode result-type) pair.
func xaAirRtFbinOp(hd any) any {
	if alEqual(hd, "fadd") {
		return []any{"l.fadd", "f64"}
	} else if alEqual(hd, "fsub") {
		return []any{"l.fsub", "f64"}
	} else if alEqual(hd, "fmul") {
		return []any{"l.fmul", "f64"}
	} else if alEqual(hd, "fdiv") {
		return []any{"l.fdiv", "f64"}
	} else if alEqual(hd, "f32-add") {
		return []any{"l.fadd", "f32"}
	} else if alEqual(hd, "f32-sub") {
		return []any{"l.fsub", "f32"}
	} else if alEqual(hd, "f32-mul") {
		return []any{"l.fmul", "f32"}
	} else if alEqual(hd, "f32-div") {
		return []any{"l.fdiv", "f32"}
	} else {
		return nil
	}
}

// Maps an Alien-S v2 floating-point comparison keyword to its AIR l.fcmp predicate symbol.
func xaAirRtFcmpOp(hd any) any {
	if alEqual(hd, "f==") {
		return "oeq"
	} else if alEqual(hd, "f!=") {
		return "une"
	} else if alEqual(hd, "f<") {
		return "olt"
	} else if alEqual(hd, "f<=") {
		return "ole"
	} else if alEqual(hd, "f>") {
		return "ogt"
	} else if alEqual(hd, "f>=") {
		return "oge"
	} else if alEqual(hd, "f-ord") {
		return "ord"
	} else {
		return nil
	}
}

// Resolves an ISA string, canonical target triple, or target descriptor to its ordered (impl ...) fallback chain.
// Legacy ISA strings ("x86-64", "aarch64") prepend "static" so zero-libc --out-elf builds emit zero external C calls.
func xaAirRtTargetChain(target any) any {
	if (pairp(target) && (xaListLen(target) >= 8)) {
		return xaTgtImplChain(target)
	} else if alEqual(target, "x86-64") {
		return []any{"static", "x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"}
	} else if alEqual(target, "aarch64") {
		return []any{"static", "aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"}
	} else if stringp(target) {
		td := xaTgtLookup(target)
		if (!(td == nil)) {
			return xaTgtImplChain(td)
		} else {
			return []any{target, "portable"}
		}
	} else {
		return []any{"portable"}
	}
}

// Reports whether a target string or descriptor belongs to the Apple (Darwin/iOS) target family.
func xaAirRtTargetAppleP(target any) any {
	return (!(xaAirRtInListP("apple", xaAirRtTargetChain(target)) == nil))
}

// Reports whether a target string or descriptor belongs to the Windows target family.
func xaAirRtTargetWindowsP(target any) any {
	return (!(xaAirRtInListP("windows", xaAirRtTargetChain(target)) == nil))
}

// Reports whether a target lowers Linux (sys ...) forms through PAL bridge routines (Apple or Windows).
func xaAirRtTargetPalSysP(target any) any {
	return alOr(xaAirRtTargetAppleP(target), func() any { return xaAirRtTargetWindowsP(target) })
}

// Maps a Linux syscall name to its PAL compatibility bridge routine when lowering for Apple or Windows.
func xaAirRtSysPalName(sname any) any {
	if alEqual(sname, "mmap") {
		return "rt_pal_sys_mmap"
	} else if alEqual(sname, "munmap") {
		return "rt_pal_munmap"
	} else if alEqual(sname, "mprotect") {
		return "rt_pal_mprotect"
	} else if alEqual(sname, "madvise") {
		return "rt_pal_madvise"
	} else if alEqual(sname, "close") {
		return "rt_pal_close"
	} else if alEqual(sname, "read") {
		return "rt_pal_read"
	} else if alEqual(sname, "write") {
		return "rt_pal_write"
	} else if alEqual(sname, "openat") {
		return "rt_pal_sys_openat"
	} else if alEqual(sname, "exit_group") {
		return "rt_pal_exit"
	} else if alEqual(sname, "sched_yield") {
		return "rt_pal_sched_yield"
	} else if alEqual(sname, "gettid") {
		return "rt_pal_tid"
	} else if alEqual(sname, "getrandom") {
		return "rt_pal_sys_getrandom"
	} else if alEqual(sname, "clock_gettime") {
		return "rt_pal_sys_clock_gettime"
	} else if alEqual(sname, "nanosleep") {
		return "rt_pal_sys_nanosleep"
	} else if alEqual(sname, "futex") {
		return "rt_pal_sys_futex"
	} else if alEqual(sname, "fcntl") {
		return "rt_pal_sys_fcntl"
	} else if alEqual(sname, "socket") {
		return "rt_pal_socket"
	} else if alEqual(sname, "bind") {
		return "rt_pal_bind"
	} else if alEqual(sname, "listen") {
		return "rt_pal_listen"
	} else if alEqual(sname, "accept4") {
		return "rt_pal_sys_accept4"
	} else if alEqual(sname, "connect") {
		return "rt_pal_connect"
	} else if alEqual(sname, "sendto") {
		return "rt_pal_sendto"
	} else if alEqual(sname, "recvfrom") {
		return "rt_pal_recvfrom"
	} else if alEqual(sname, "setsockopt") {
		return "rt_pal_setsockopt"
	} else if alEqual(sname, "shutdown") {
		return "rt_pal_shutdown"
	} else if alEqual(sname, "ppoll") {
		return "rt_pal_sys_ppoll"
	} else if alEqual(sname, "pipe2") {
		return "rt_pal_sys_pipe2"
	} else if alEqual(sname, "mkdirat") {
		return "rt_pal_sys_mkdirat"
	} else if alEqual(sname, "unlinkat") {
		return "rt_pal_sys_unlinkat"
	} else if alEqual(sname, "renameat") {
		return "rt_pal_sys_renameat"
	} else if alEqual(sname, "readlinkat") {
		return "rt_pal_sys_readlinkat"
	} else if alEqual(sname, "getcwd") {
		return "rt_pal_getcwd"
	} else if alEqual(sname, "fchmod") {
		return "rt_pal_sys_fchmod"
	} else if alEqual(sname, "fchmodat") {
		return "rt_pal_sys_fchmodat"
	} else if alEqual(sname, "wait4") {
		return "rt_pal_sys_wait4"
	} else if alEqual(sname, "kill") {
		return "rt_pal_sys_kill"
	} else if alEqual(sname, "dup3") {
		return "rt_pal_sys_dup3"
	} else if alEqual(sname, "ioctl") {
		return "rt_pal_sys_ioctl"
	} else if alEqual(sname, "rt_sigaction") {
		return "rt_pal_sys_sigaction"
	} else if alEqual(sname, "prlimit64") {
		return "rt_pal_sys_prlimit64"
	} else if alEqual(sname, "getrlimit") {
		return "rt_pal_sys_getrlimit"
	} else if alEqual(sname, "prctl") {
		return "rt_pal_sys_enosys5"
	} else if alEqual(sname, "seccomp") {
		return "rt_pal_sys_enosys3"
	} else if alEqual(sname, "close_range") {
		return "rt_pal_sys_enosys3"
	} else if alEqual(sname, "clone") {
		return "rt_pal_sys_enosys5"
	} else if alEqual(sname, "execve") {
		return "rt_pal_sys_enosys3"
	} else if alEqual(sname, "statx") {
		return "rt_pal_sys_statx"
	} else if alEqual(sname, "newfstatat") {
		return "rt_pal_sys_fstatat"
	} else if alEqual(sname, "getdents64") {
		return "rt_pal_sys_enosys3"
	} else if alEqual(sname, "pread64") {
		return "rt_pal_sys_enosys4"
	} else if alEqual(sname, "pwrite64") {
		return "rt_pal_sys_enosys4"
	} else if alEqual(sname, "fdatasync") {
		return "rt_pal_sys_enosys1"
	} else if alEqual(sname, "ftruncate") {
		return "rt_pal_sys_enosys2"
	} else if alEqual(sname, "fallocate") {
		return "rt_pal_sys_enosys4"
	} else if alEqual(sname, "fsync") {
		return "rt_pal_sys_enosys1"
	} else if alEqual(sname, "flock") {
		return "rt_pal_sys_enosys2"
	} else if alEqual(sname, "io_uring_setup") {
		return "rt_pal_sys_enosys2"
	} else if alEqual(sname, "io_uring_enter") {
		return "rt_pal_sys_enosys6"
	} else {
		return "rt_pal_sys_enosys0"
	}
}

// Compatibility alias mapping a Linux syscall name to its PAL bridge routine on Apple or Windows targets.
func xaAirRtAppleSysPalName(sname any) any {
	return xaAirRtSysPalName(sname)
}

// Searches (impl ...) arms for the exact key string and returns its body list or nil.
func xaAirRtFindImplArm(arms any, key any) any {
	if (arms == nil) {
		return nil
	} else {
		a := alHead(arms)
		k := func() any { if pairp(a) { return xaAirRtKwStr(alHead(a)) }; return nil }()
		if alEqual(k, key) {
			return alTail(a)
		} else {
			return xaAirRtFindImplArm(alTail(arms), key)
		}
	}
}

// Walks an ordered target-chain list, returning the first matching (impl ...) arm body or nil.
func xaAirRtPickImplChain(arms any, chain any) any {
	if (chain == nil) {
		return nil
	} else {
		hit := xaAirRtFindImplArm(arms, alHead(chain))
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirRtPickImplChain(arms, alTail(chain))
		}
	}
}

// Selects the highest-priority matching target arm from an (impl ...) form using the target's impl-chain.
func xaAirRtPickImpl(arms any, target any) any {
	return xaAirRtPickImplChain(arms, xaAirRtTargetChain(target))
}

// Snapshots the current SSA operand for each listed slot ID to form branch/jump block arguments.
func xaAirRtSidsOps(sids any, svals any, acc any) any {
	if (sids == nil) {
		return reverse(acc)
	} else {
		sid := alHead(sids)
		h := xaSbGet(sid, svals)
		return xaAirRtSidsOps(
			alTail(sids),
			svals,
			alCons(func() any { if (h == nil) { return []any{alSym("imm-i"), 0} }; return alTail(h) }(), acc),
		)
	}
}

// Finds active slot IDs whose SSA operands differ between two branches and therefore need join parameters.
func xaAirRtDiffSidsLoop(sids any, v1 any, v2 any, acc any) any {
	if (sids == nil) {
		return reverse(acc)
	} else {
		sid := alHead(sids)
		h1 := xaSbGet(sid, v1)
		h2 := xaSbGet(sid, v2)
		o1 := func() any { if (h1 == nil) { return nil }; return alTail(h1) }()
		o2 := func() any { if (h2 == nil) { return nil }; return alTail(h2) }()
		return xaAirRtDiffSidsLoop(
			alTail(sids),
			v1,
			v2,
			func() any { if alEqual(o1, o2) { return acc }; return alCons(sid, acc) }(),
		)
	}
}

// Creates fresh SSA block parameters for mutated slots and returns the updated slot-to-operand map.
func xaAirRtMkBlkParams(sids any, pfx any, stys any, st any, paramsAcc any, valsMap any) any {
	if (sids == nil) {
		return []any{reverse(paramsAcc), valsMap, st}
	} else {
		sid := alHead(sids)
		ty := alTail(xaSbGet(sid, stys))
		vr := xaAirRtFreshVal(pfx, st)
		vn := alHead(vr)
		st1 := alTail(vr)
		return xaAirRtMkBlkParams(
			alTail(sids),
			pfx,
			stys,
			st1,
			alCons([]any{vn, ty, nil}, paramsAcc),
			xaSbPut(sid, []any{alSym("var"), vn}, valsMap),
		)
	}
}

// Backpatches a branch's placeholder "__pending__" jump terminator once the join block and phi args are known.
func xaAirRtPatchLastJump(fblks any, targetBid any, jblkName any, args any) any {
	return xaAirRtPatchFblksLoop(fblks, targetBid, jblkName, args, nil)
}

// Searches closed blocks for a specific predecessor block and replaces its terminator with a finalized jump.
func xaAirRtPatchFblksLoop(fblks any, targetBname any, jblkName any, args any, acc any) any {
	if (fblks == nil) {
		return reverse(acc)
	} else {
		fb := alHead(fblks)
		if alEqual(nth(0, fb), targetBname) {
			nfb := []any{
				nth(0, fb),
				nth(1, fb),
				nth(2, fb),
				xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jblkName, args}}, nil, nil),
				nth(4, fb),
			}
			return xaRevPrepend(acc, alCons(nfb, alTail(fblks)))
		} else {
			return xaAirRtPatchFblksLoop(alTail(fblks), targetBname, jblkName, args, alCons(fb, acc))
		}
	}
}

// Closes the current open block with an unconditional jump carrying block arguments.
func xaAirRtCloseWithJump(bname any, args any, st any) any {
	return xaAirRtCloseBlk(xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), bname, args}}, nil, nil), st)
}

// Distinguishes integer literals from f64 constants during condition and memory-address folding.
func xaAirRtIntLitP(x any) any {
	return (numberp(x) && (!f64p(x)))
}

// Detects statically true integer `==`/`!=` literal comparisons so `while` and `step-cond` can elide dead tests.
func xaAirRtConstTrueP(form any) any {
	if (pairp(form) &&
		alTruthy(xaAirProperListP(form)) &&
		alEqual(xaListLen(form), 3) &&
		alTruthy(xaAirRtIntLitP(nth(1, form))) &&
		alTruthy(xaAirRtIntLitP(nth(2, form)))) {
		hd := xaAirRtKwStr(alHead(form))
		return ((alEqual(hd, "==") && (nth(1, form) == nth(2, form))) ||
			(alEqual(hd, "!=") && (!(nth(1, form) == nth(2, form)))))
	} else {
		return nil
	}
}

// Recognizes expressions guaranteed to yield an AIR `b1` value for direct short-circuit branching and `select`-to-`zext` lowering.
func xaAirRtB1ExprP(form any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)))) {
		return nil
	} else {
		hd := xaAirRtKwStr(alHead(form))
		if (!(xaAirRtCmpOp(hd) == nil)) {
			return true
		} else if (!(xaAirRtFcmpOp(hd) == nil)) {
			return true
		} else if alEqual(hd, "not") {
			return true
		} else if (alEqual(hd, "and") || alEqual(hd, "or")) {
			if (alTail(form) == nil) {
				return true
			} else {
				return xaAirRtB1ExprP(nth(1, form))
			}
		} else {
			return nil
		}
	}
}

// Scans a loop body worklist (skipping nested `while`s and picking the active `impl` branch) to detect
// whether any `break` exits the enclosing loop.
func xaAirRtScanBreakLoop(wl any, target any) any {
	if (wl == nil) {
		return nil
	} else {
		f := alHead(wl)
		rest := alTail(wl)
		if (!(pairp(f) && alTruthy(xaAirProperListP(f)))) {
			return xaAirRtScanBreakLoop(rest, target)
		} else {
			hd := xaAirRtKwStr(alHead(f))
			if alEqual(hd, "break") {
				return true
			} else if alEqual(hd, "while") {
				return xaAirRtScanBreakLoop(rest, target)
			} else if alEqual(hd, "progn") {
				return xaAirRtScanBreakLoop(xaAppendFast(alTail(f), rest), target)
			} else if (alEqual(hd, "let") || alEqual(hd, "let*")) {
				return xaAirRtScanBreakLoop(xaAppendFast(alTail(alTail(f)), rest), target)
			} else if alEqual(hd, "let-mv") {
				return xaAirRtScanBreakLoop(xaAppendFast(alTail(alTail(alTail(f))), rest), target)
			} else if alEqual(hd, "if") {
				wl1 := func() any { if (xaListLen(f) >= 4) { return alCons(nth(3, f), rest) }; return rest }()
				return xaAirRtScanBreakLoop(alCons(nth(2, f), wl1), target)
			} else if (alEqual(hd, "when") || alEqual(hd, "unless")) {
				return xaAirRtScanBreakLoop(xaAppendFast(alTail(alTail(f)), rest), target)
			} else if alEqual(hd, "impl") {
				br := xaAirRtPickImpl(alTail(f), target)
				if (br == nil) {
					return xaAirRtScanBreakLoop(rest, target)
				} else {
					return xaAirRtScanBreakLoop(xaAppendFast(br, rest), target)
				}
			} else {
				return xaAirRtScanBreakLoop(rest, target)
			}
		}
	}
}

// Guards folded memory displacements within +/-1 MiB so combined offsets stay safely within native addressing-mode limits.
func xaAirRtDispOkP(d any) any {
	return ((d >= -1048576) && (d <= 1048576))
}

// Peels constant integer offsets out of nested `+`/`-` chains into a `(residual . disp)` pair whenever
// the accumulated displacement stays in range.
func xaAirRtPeelI64Const(expr any, acc any) any {
	if (pairp(expr) && alTruthy(xaAirProperListP(expr)) && alEqual(xaListLen(expr), 3)) {
		hd := xaAirRtKwStr(alHead(expr))
		a := nth(1, expr)
		b := nth(2, expr)
		if (alEqual(hd, "+") && alTruthy(xaAirRtIntLitP(b)) && alTruthy(xaAirRtDispOkP((acc + b)))) {
			return xaAirRtPeelI64Const(a, (acc + b))
		} else if (alEqual(hd, "+") && alTruthy(xaAirRtIntLitP(a)) && alTruthy(xaAirRtDispOkP((acc + a)))) {
			return xaAirRtPeelI64Const(b, (acc + a))
		} else if (alEqual(hd, "-") && alTruthy(xaAirRtIntLitP(b)) && alTruthy(xaAirRtDispOkP((acc - b)))) {
			return xaAirRtPeelI64Const(a, (acc - b))
		} else {
			return alCons(expr, acc)
		}
	} else {
		return alCons(expr, acc)
	}
}

// Extracts a constant byte displacement from `i64->ptr` (canceling `val->i64` round-trips) or constant `ptr+`
// bases, returning `(base . disp)`.
func xaAirRtPeelBase(baseForm any) any {
	if (pairp(baseForm) && alTruthy(xaAirProperListP(baseForm))) {
		hd := xaAirRtKwStr(alHead(baseForm))
		n := xaListLen(baseForm)
		if (alEqual(hd, "i64->ptr") && alEqual(n, 2)) {
			pr := xaAirRtPeelI64Const(nth(1, baseForm), 0)
			e0 := alHead(pr)
			k0 := alTail(pr)
			if (pairp(e0) &&
				alTruthy(xaAirProperListP(e0)) &&
				alEqual(xaListLen(e0), 2) &&
				alEqual(xaAirRtKwStr(alHead(e0)), "val->i64")) {
				return alCons(nth(1, e0), k0)
			} else if (k0 == 0) {
				return alCons(baseForm, 0)
			} else {
				return alCons([]any{alSym("i64->ptr"), e0}, k0)
			}
		} else if (alEqual(hd, "ptr+") &&
			alEqual(n, 3) &&
			alTruthy(xaAirRtIntLitP(nth(2, baseForm))) &&
			alTruthy(xaAirRtDispOkP(nth(2, baseForm)))) {
			return alCons(nth(1, baseForm), nth(2, baseForm))
		} else {
			return alCons(baseForm, 0)
		}
	} else {
		return alCons(baseForm, 0)
	}
}

// Matches scaled-index expressions (`*` by scale, or `shl` by 2/3 for scale 4/8) and returns the unscaled
// index expression or `nil` for SIB folding.
func xaAirRtMatchScaled(expr any, scale any) any {
	if (pairp(expr) && alTruthy(xaAirProperListP(expr)) && alEqual(xaListLen(expr), 3)) {
		hd := xaAirRtKwStr(alHead(expr))
		a := nth(1, expr)
		b := nth(2, expr)
		if (alEqual(hd, "*") && alTruthy(xaAirRtIntLitP(b)) && (b == scale)) {
			return a
		} else if (alEqual(hd, "*") && alTruthy(xaAirRtIntLitP(a)) && (a == scale)) {
			return b
		} else if (alEqual(hd, "shl") && (scale == 8) && alTruthy(xaAirRtIntLitP(b)) && (b == 3)) {
			return a
		} else if (alEqual(hd, "shl") && (scale == 4) && alTruthy(xaAirRtIntLitP(b)) && (b == 2)) {
			return a
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Maps an AIR memory element type to its native SIB index scale (8, 4, 1) or 0 when indexed addressing is unsupported.
func xaAirRtNativeSibScale(mty any) any {
	if (alEqual(mty, "i64") || alEqual(mty, "val") || alEqual(mty, "ptr")) {
		return 8
	} else if alEqual(mty, "i32") {
		return 4
	} else if alEqual(mty, "i8") {
		return 1
	} else {
		return 0
	}
}

// Returns either (list 'load base-form off-form) or (list 'loadx base-form idx-form scale disp)
func xaAirRtFoldMem(mty any, baseForm any, offForm any) any {
	bp := xaAirRtPeelBase(baseForm)
	b0 := alHead(bp)
	k0 := alTail(bp)
	op := xaAirRtPeelI64Const(offForm, 0)
	o0 := alHead(op)
	k1 := alTail(op)
	tot := (k0 + k1)
	sc := xaAirRtNativeSibScale(mty)
	if (alTruthy(xaAirRtIntLitP(o0)) && alTruthy(xaAirRtDispOkP((o0 + tot)))) {
		cdisp := (o0 + tot)
		if ((sc > 0) &&
			pairp(b0) &&
			alTruthy(xaAirProperListP(b0)) &&
			alEqual(xaListLen(b0), 2) &&
			alEqual(xaAirRtKwStr(alHead(b0)), "i64->ptr") &&
			pairp(nth(1, b0)) &&
			alTruthy(xaAirProperListP(nth(1, b0))) &&
			alEqual(xaListLen(nth(1, b0)), 3) &&
			alEqual(xaAirRtKwStr(alHead(nth(1, b0))), "+")) {
			a1 := nth(1, nth(1, b0))
			a2 := nth(2, nth(1, b0))
			idx2 := func() any { if (sc == 1) { return a2 }; return xaAirRtMatchScaled(a2, sc) }()
			idx1 := func() any {
				if (!(idx2 == nil)) {
					return nil
				} else if (sc == 1) {
					return nil
				} else {
					return xaAirRtMatchScaled(a1, sc)
				}
			}()
			if (!(idx2 == nil)) {
				bp2 := xaAirRtPeelBase([]any{alSym("i64->ptr"), a1})
				if alTruthy(xaAirRtDispOkP((cdisp + alTail(bp2)))) {
					return []any{alSym("loadx"), alHead(bp2), idx2, sc, (cdisp + alTail(bp2))}
				} else {
					return []any{alSym("load"), b0, cdisp}
				}
			} else if ((!(idx1 == nil)) && symbolp(a2)) {
				bp2 := xaAirRtPeelBase([]any{alSym("i64->ptr"), a2})
				if alTruthy(xaAirRtDispOkP((cdisp + alTail(bp2)))) {
					return []any{alSym("loadx"), alHead(bp2), idx1, sc, (cdisp + alTail(bp2))}
				} else {
					return []any{alSym("load"), b0, cdisp}
				}
			} else {
				return []any{alSym("load"), b0, cdisp}
			}
		} else {
			return []any{alSym("load"), b0, cdisp}
		}
	} else if ((sc > 1) && alTruthy(xaAirRtDispOkP(tot))) {
		idx := xaAirRtMatchScaled(o0, sc)
		if (!(idx == nil)) {
			return []any{alSym("loadx"), b0, idx, sc, tot}
		} else if (k0 == 0) {
			return []any{alSym("load"), b0, offForm}
		} else {
			return []any{alSym("load"), b0, []any{alSym("+"), offForm, k0}}
		}
	} else if ((sc == 1) && alTruthy(xaAirRtDispOkP(tot))) {
		return []any{alSym("loadx"), b0, o0, 1, tot}
	} else {
		if (k0 == 0) {
			return []any{alSym("load"), b0, offForm}
		} else {
			return []any{alSym("load"), baseForm, offForm}
		}
	}
}

// Lowers boolean conditions directly into CFG branches (inverting `not`, short-circuiting `b1` `and`/`or`,
// and eliding constant-true tests) before falling back to value evaluation.
func xaAirRtStepCond(condE any, tb any, targs any, fb any, fargs any, kstk any, st any) any {
	if alTruthy(xaAirRtConstTrueP(condE)) {
		return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(tb, targs, st))
	} else if (pairp(condE) && alTruthy(xaAirProperListP(condE))) {
		hd := xaAirRtKwStr(alHead(condE))
		n := xaListLen(condE)
		if (alEqual(hd, "not") && alEqual(n, 2)) {
			return xaAirRtStepCond(nth(1, condE), fb, fargs, tb, targs, kstk, st)
		} else if (alEqual(hd, "and") && alEqual(n, 1)) {
			return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(tb, targs, st))
		} else if (alEqual(hd, "and") && alEqual(n, 2)) {
			return xaAirRtStepCond(nth(1, condE), tb, targs, fb, fargs, kstk, st)
		} else if (alEqual(hd, "and") && (n >= 3) && alTruthy(xaAirRtB1ExprP(nth(1, condE)))) {
			brm := xaAirRtFreshBlk("ca_", st)
			mid := alHead(brm)
			restE := func() any { if alEqual(n, 3) { return nth(2, condE) }; return alCons(alSym("and"), alTail(alTail(condE))) }()
			return xaAirRtStepCond(
				nth(1, condE),
				mid,
				nil,
				fb,
				fargs,
				alCons([]any{alSym("k-cond-next"), mid, restE, tb, targs, fb, fargs}, kstk),
				alTail(brm),
			)
		} else if (alEqual(hd, "or") && alEqual(n, 1)) {
			return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(fb, fargs, st))
		} else if (alEqual(hd, "or") && alEqual(n, 2)) {
			return xaAirRtStepCond(nth(1, condE), tb, targs, fb, fargs, kstk, st)
		} else if (alEqual(hd, "or") && (n >= 3) && alTruthy(xaAirRtB1ExprP(nth(1, condE)))) {
			brm := xaAirRtFreshBlk("co_", st)
			mid := alHead(brm)
			restE := func() any { if alEqual(n, 3) { return nth(2, condE) }; return alCons(alSym("or"), alTail(alTail(condE))) }()
			return xaAirRtStepCond(
				nth(1, condE),
				tb,
				targs,
				mid,
				nil,
				alCons([]any{alSym("k-cond-next"), mid, restE, tb, targs, fb, fargs}, kstk),
				alTail(brm),
			)
		} else {
			return xaAirRtStep(
				[]any{alSym("expr"), condE},
				alCons([]any{alSym("k-br-cond"), tb, targs, fb, fargs}, kstk),
				st,
			)
		}
	} else {
		return xaAirRtStep(
			[]any{alSym("expr"), condE},
			alCons([]any{alSym("k-br-cond"), tb, targs, fb, fargs}, kstk),
			st,
		)
	}
}

// Resolves a thread-context (TC) slot's AIR type ("val" for GC-traced slots, "i64" for raw slots).
func xaAirRtTcSlotTy(sname any) any {
	info := xaAirTcSlotInfo(sname)
	if (info == nil) {
		panic(alCat("xa-air-rt: unknown TC slot ", sname))
	} else if alTruthy(nth(1, info)) {
		return "val"
	} else {
		return "i64"
	}
}

// Looks up a lexical variable's current SSA operand and AIR type, erroring if unbound.
func xaAirRtEvalVar(nm any, st any) any {
	key := func() any { if stringp(nm) { return nm }; return formatSexp(nm) }()
	h := xaSbGet(key, xaAirRtStEnv(st))
	sid := func() any { if (h == nil) { return nil }; return alTail(h) }()
	if (sid == nil) {
		panic(alCat("xa-air-rt: unbound variable ", key))
	} else {
		vop := alTail(xaSbGet(sid, xaAirRtStSvals(st)))
		ty := alTail(xaSbGet(sid, xaAirRtStStys(st)))
		return alCons(vop, ty)
	}
}

// Parses (let-mv ((name ty) ...) ...) multi-value result bindings into (name . ty) pairs.
func xaAirRtParseMvBindings(bs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		if (!(pairp(b) && alEqual(xaListLen(b), 2))) {
			panic("xa-air-rt: let-mv binding must be (name ty)")
		} else {
			nm := xaAirIdentStr(nth(0, b))
			ty := xaAirRtParseTy(nth(1, b))
			if (!stringp(nm)) {
				panic("xa-air-rt: let-mv binding name must be identifier")
			} else {
				return xaAirRtParseMvBindings(alTail(bs), alCons(alCons(nm, ty), acc))
			}
		}
	}
}

// Allocates fresh SSA destination names for a multi-value instruction (ovf arithmetic, CAS, multi-ret call).
func xaAirRtFreshMvDsts(bs any, pfx any, st any, dstsRev any, varsRev any) any {
	if (bs == nil) {
		return []any{reverse(dstsRev), reverse(varsRev), st}
	} else {
		b := alHead(bs)
		nm := alHead(b)
		ty := alTail(b)
		vr := xaAirRtFreshVal(pfx, st)
		vn := alHead(vr)
		return xaAirRtFreshMvDsts(
			alTail(bs),
			pfx,
			alTail(vr),
			alCons([]any{vn, ty}, dstsRev),
			alCons([]any{nm, ty, []any{alSym("var"), vn}}, varsRev),
		)
	}
}

// Emits branchless 64-bit SWAR Hamming weight using pure integer ALU ops (ISR-safe, zero CPUID/FP/SIMD).
func xaAirRtEmitPopcntSwar(op any, st any) any {
	s1 := xaAirRtEmit1("ps_", "i64", "l.shr", []any{op, []any{alSym("imm-i"), 1}}, st)
	m1 := xaAirRtEmit1(
		"ps_",
		"i64",
		"l.and",
		[]any{alHead(alHead(s1)), []any{alSym("imm-i"), 6148914691236517205}},
		alTail(s1),
	)
	x1 := xaAirRtEmit1("ps_", "i64", "l.sub", []any{op, alHead(alHead(m1))}, alTail(m1))
	a2 := xaAirRtEmit1(
		"ps_",
		"i64",
		"l.and",
		[]any{alHead(alHead(x1)), []any{alSym("imm-i"), 3689348814741910323}},
		alTail(x1),
	)
	s2 := xaAirRtEmit1(
		"ps_",
		"i64",
		"l.shr",
		[]any{alHead(alHead(x1)), []any{alSym("imm-i"), 2}},
		alTail(a2),
	)
	b2 := xaAirRtEmit1(
		"ps_",
		"i64",
		"l.and",
		[]any{alHead(alHead(s2)), []any{alSym("imm-i"), 3689348814741910323}},
		alTail(s2),
	)
	x2 := xaAirRtEmit1("ps_", "i64", "l.add", []any{alHead(alHead(a2)), alHead(alHead(b2))}, alTail(b2))
	s3 := xaAirRtEmit1(
		"ps_",
		"i64",
		"l.shr",
		[]any{alHead(alHead(x2)), []any{alSym("imm-i"), 4}},
		alTail(x2),
	)
	a3 := xaAirRtEmit1("ps_", "i64", "l.add", []any{alHead(alHead(x2)), alHead(alHead(s3))}, alTail(s3))
	x3 := xaAirRtEmit1(
		"ps_",
		"i64",
		"l.and",
		[]any{alHead(alHead(a3)), []any{alSym("imm-i"), 1085102592571150095}},
		alTail(a3),
	)
	p4 := xaAirRtEmit1(
		"ps_",
		"i64",
		"l.mul",
		[]any{alHead(alHead(x3)), []any{alSym("imm-i"), 72340172838076673}},
		alTail(x3),
	)
	return xaAirRtEmit1(
		"ps_",
		"i64",
		"l.shr",
		[]any{alHead(alHead(p4)), []any{alSym("imm-i"), 56}},
		alTail(p4),
	)
}

// Emits the AIR-L instruction for a unary Alien-S v2 operator (casts, bitops, float converts, boolean not).
func xaAirRtApplyUnop(hd any, pairOp any, st any) any {
	op := alHead(pairOp)
	if alEqual(hd, "val->i64") {
		return xaAirRtEmit1("vb_", "i64", "l.val.bits", []any{op}, st)
	} else if alEqual(hd, "i64->val") {
		return xaAirRtEmit1("iv_", "val", "l.val.from.i64", []any{op}, st)
	} else if alEqual(hd, "ptr->i64") {
		return xaAirRtEmit1("pi_", "i64", "l.ptr.to.i64", []any{op}, st)
	} else if alEqual(hd, "i64->ptr") {
		return xaAirRtEmit1("ip_", "ptr", "l.i64.to.ptr", []any{op}, st)
	} else if alEqual(hd, "fix-word") {
		return xaAirRtEmit1("fx_", "val", "l.fix.word", []any{op}, st)
	} else if alEqual(hd, "neg") {
		return xaAirRtEmit1("ng_", "i64", "l.neg", []any{op}, st)
	} else if alEqual(hd, "fsqrt") {
		return xaAirRtEmit1("sq_", "f64", "l.fsqrt", []any{op}, st)
	} else if alEqual(hd, "ffloor") {
		return xaAirRtEmit1("fl_", "f64", "l.ffloor", []any{op}, st)
	} else if alEqual(hd, "fceil") {
		return xaAirRtEmit1("cl_", "f64", "l.fceil", []any{op}, st)
	} else if alEqual(hd, "ftrunc") {
		return xaAirRtEmit1("tr_", "f64", "l.ftrunc", []any{op}, st)
	} else if alEqual(hd, "i64->f64") {
		return xaAirRtEmit1("cf_", "f64", "l.cvt.f64.i64", []any{op}, st)
	} else if alEqual(hd, "f64->i64") {
		return xaAirRtEmit1("ci_", "i64", "l.cvt.i64.f64", []any{op}, st)
	} else if alEqual(hd, "f32->f64") {
		return xaAirRtEmit1("cf_", "f64", "l.cvt.f64.f32", []any{op}, st)
	} else if alEqual(hd, "f64->f32") {
		return xaAirRtEmit1("cf_", "f32", "l.cvt.f32.f64", []any{op}, st)
	} else if alEqual(hd, "popcnt") {
		return xaAirRtEmit1("pc_", "i64", "l.popcnt", []any{op}, st)
	} else if alEqual(hd, "popcnt-swar") {
		return xaAirRtEmitPopcntSwar(op, st)
	} else if alEqual(hd, "clz") {
		return xaAirRtEmit1("lz_", "i64", "l.clz", []any{op}, st)
	} else if alEqual(hd, "ctz") {
		return xaAirRtEmit1("tz_", "i64", "l.ctz", []any{op}, st)
	} else if alEqual(hd, "bswap32") {
		return xaAirRtEmit1("bs_", "i32", "l.bswap", []any{op}, st)
	} else if alEqual(hd, "bswap64") {
		return xaAirRtEmit1("bs_", "i64", "l.bswap", []any{op}, st)
	} else if alEqual(hd, "not") {
		r1 := xaAirRtEmit1("nz_", "i64", "l.zext", []any{[]any{alSym("imm-type"), "i64"}, op}, st)
		return xaAirRtEmit1(
			"nt_",
			"b1",
			"l.eq",
			[]any{alHead(alHead(r1)), []any{alSym("imm-i"), 0}},
			alTail(r1),
		)
	} else {
		panic(alCat("xa-air-rt: unknown unary op ", hd))
	}
}

// Emits `opc a b` (true means out of bounds) in the open block and closes it with a branch to err-ref
// or a fresh continuation block; returns (continuation-block . st) with the continuation still unopened.
func xaAirRtSGuard(opc any, a any, b any, errRef any, st any) any {
	c := xaAirRtEmit1("ck_", "b1", opc, []any{a, b}, st)
	nx := xaAirRtFreshBlk("sck_", alTail(c))
	br := xaAirMkTerm(
		"br",
		[]any{alHead(alHead(c)), errRef, []any{alSym("blk-ref"), alHead(nx), nil}},
		nil,
		nil,
	)
	return alCons(alHead(nx), xaAirRtCloseBlk(br, alTail(nx)))
}

// Emits guard specs in order: `(opc a b)` traps when true (b may be 'tmp), `("subk" x k)` sets tmp = x - k and
// `("addk" x k)` sets tmp = x + k.
// Returns (pending-block . st): pending, when non-nil, is the closed predecessor's unopened continuation.
func xaAirRtSGuardsLoop(specs any, tmp any, errRef any, nxt any, st any) any {
	if (specs == nil) {
		return alCons(nxt, st)
	} else {
		st1 := func() any { if (nxt == nil) { return st }; return xaAirRtOpenBlk(nxt, nil, nil, st) }()
		sp := alHead(specs)
		if (alEqual(alHead(sp), "subk") || alEqual(alHead(sp), "addk")) {
			r := xaAirRtEmit1(
				"lm_",
				"i64",
				func() any { if alEqual(alHead(sp), "subk") { return "l.sub" }; return "l.add" }(),
				[]any{nth(1, sp), []any{alSym("imm-i"), nth(2, sp)}},
				st1,
			)
			return xaAirRtSGuardsLoop(alTail(specs), alHead(alHead(r)), errRef, nil, alTail(r))
		} else {
			g := xaAirRtSGuard(
				alHead(sp),
				nth(1, sp),
				func() any { if alEq(nth(2, sp), alSym("tmp")) { return tmp }; return nth(2, sp) }(),
				errRef,
				st1,
			)
			return xaAirRtSGuardsLoop(alTail(specs), tmp, errRef, alHead(g), alTail(g))
		}
	}
}

// Emits typed Alien-S bounds guards (ending in a guard), one shared cold `trap bounds` block, and
// opens the in-bounds continuation block.
func xaAirRtSGuarded(specs any, st any) any {
	chk := func() any { if (specs == nil) { return func() any { panic("xa-air-rt: checked access without guards") }() }; return true }()
	err := xaAirRtFreshBlk("soob_", st)
	pc := xaAirRtStPcache(st)
	r := xaAirRtSGuardsLoop(specs, nil, []any{alSym("blk-ref"), alHead(err), nil}, nil, alTail(err))
	__th_1 := xaAirRtOpenBlk(alHead(err), nil, []any{"cold"}, alTail(r))
	__th_2 := xaAirRtCloseBlk(xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "bounds"}}, nil, nil), __th_1)
	__th_3 := xaAirRtOpenBlk(alHead(r), nil, nil, __th_2)
	return xaAirRtStSetPcacheTo(pc, __th_3)
}

// Argument-order adapter of xa-air-rt-st-set-pcache for `->>` pipelines.
func xaAirRtStSetPcacheTo(c any, st any) any {
	return xaAirRtStSetPcache(st, c)
}

// Guard specs for a checked access. For span > 1, guard len before computing len - span, unless "range" proves
// len >= span. The unsigned comparison rejects both negative and too-large indices. "none" keeps no index checks.
// "bounded" (index proven in a small nonnegative range) needs only `len < idx + span`, which cannot wrap.
func xaAirRtSIdxSpecs(mode any, len_2 any, idx any, span any) any {
	neg := []any{"l.lt", idx, []any{alSym("imm-i"), 0}}
	hasEnd := (alEqual(mode, "both") || alEqual(mode, "end"))
	if ((span > 1) && alEqual(mode, "range")) {
		return []any{[]any{"subk", len_2, span}, []any{"l.ugt", idx, alSym("tmp")}}
	} else if ((span > 1) && alEqual(mode, "bounded") && alEq(xaAirVOpTag(idx), alSym("imm-i"))) {
		return []any{[]any{"l.lt", len_2, []any{alSym("imm-i"), (xaAirVOpArg1(idx) + span)}}}
	} else if ((span > 1) && alEqual(mode, "bounded")) {
		return []any{[]any{"addk", idx, span}, []any{"l.lt", len_2, alSym("tmp")}}
	} else if (!(alTruthy(hasEnd) || alEqual(mode, "neg") || alEqual(mode, "none"))) {
		panic(alCat("xa-air-rt: unknown typed Alien-S check mode ", alStr(mode)))
	} else if ((span > 1) && alTruthy(hasEnd)) {
		return []any{
			[]any{"l.lt", len_2, []any{alSym("imm-i"), span}},
			[]any{"subk", len_2, span},
			[]any{"l.ugt", idx, alSym("tmp")},
		}
	} else if alEqual(mode, "none") {
		return nil
	} else if (span > 1) {
		return []any{neg}
	} else if alEqual(mode, "both") {
		return []any{neg, []any{"l.ge", idx, len_2}}
	} else if alEqual(mode, "end") {
		return []any{[]any{"l.ge", idx, len_2}}
	} else {
		return []any{neg}
	}
}

// Checked byte read for typed Alien-S `at`: emits the index guards mode requires, then zero-extends the byte.
func xaAirRtSByteAt(mode any, ptr any, len_2 any, idx any, st any) any {
	st1 := xaAirRtSGuarded(xaAirRtSIdxSpecs(mode, len_2, idx, 1), st)
	byte_2 := xaAirRtEmit1("ld_", "i8", "l.load", []any{[]any{alSym("imm-type"), "i8"}, ptr, idx}, st1)
	return xaAirRtEmit1(
		"cv_",
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, alHead(alHead(byte_2))},
		alTail(byte_2),
	)
}

// Checked little-endian 8-byte read for typed Alien-S `load-u64` (unaligned; both targets are little-endian).
func xaAirRtSLoadU64(mode any, ptr any, len_2 any, idx any, st any) any {
	st1 := xaAirRtSGuarded(xaAirRtSIdxSpecs(mode, len_2, idx, 8), st)
	return xaAirRtEmit1("ld_", "i64", "l.load", []any{[]any{alSym("imm-type"), "i64"}, ptr, idx}, st1)
}

// Checked byte store for typed Alien-S `put!`: the index guards mode requires, then a value guard
// (unsigned val > 255) before truncating and storing i8.
func xaAirRtSBytePut(mode any, ptr any, len_2 any, idx any, val any, st any) any {
	specs := xaAppendFast(
		xaAirRtSIdxSpecs(mode, len_2, idx, 1),
		[]any{[]any{"l.ugt", val, []any{alSym("imm-i"), 255}}},
	)
	st1 := xaAirRtSGuarded(specs, st)
	bval := xaAirRtEmit1("cv_", "i8", "l.trunc", []any{[]any{alSym("imm-type"), "i8"}, val}, st1)
	return xaAirRtEmit0(
		"l.store",
		[]any{[]any{alSym("imm-type"), "i8"}, ptr, idx, alHead(alHead(bval))},
		alTail(bval),
	)
}

// Maps typed Alien-S access byte width (1, 2, 4, or 8) to its AIR-L integer memory type string.
func xaAirRtSWidthTy(w any) any {
	if (w == 1) {
		return "i8"
	} else if (w == 2) {
		return "i16"
	} else if (w == 4) {
		return "i32"
	} else if (w == 8) {
		return "i64"
	} else {
		panic(alCat("xa-air-rt: unsupported Alien-S width ", alStr(w)))
	}
}

// Forms the `(base . offset)` address of a checked access once the base index is validated. A literal base index
// stays a single displacement; a variable one with a field offset becomes `ptr + idx` plus an immediate offset, so
// the backend folds the field offset into the memory operand instead of materializing `idx + off` and `ptr + that`.
func xaAirRtSAddr(ptr any, idx any, off any, st any) any {
	if (off == 0) {
		return alCons(alCons(ptr, idx), st)
	} else if alEq(xaAirVOpTag(idx), alSym("imm-i")) {
		return alCons(alCons(ptr, []any{alSym("imm-i"), xaAirOptI64Wrap((xaAirVOpArg1(idx) + off))}), st)
	} else {
		key := alCat(alStr(ptr), alCat(" ", alStr(idx)))
		pc := xaAirRtStPcache(st)
		hit := func() any { if (alEq(xaAirVOpTag(ptr), alSym("var")) && alEq(xaAirVOpTag(idx), alSym("var"))) { return assoc(key, pc) }; return nil }()
		if (!(hit == nil)) {
			return alCons(alCons(alTail(hit), []any{alSym("imm-i"), off}), st)
		} else {
			r := xaAirRtEmit1("pa_", "ptr", "l.ptr.add", []any{ptr, idx}, st)
			return alCons(alCons(alHead(alHead(r)), []any{alSym("imm-i"), off}), xaAirRtStSetPcache(alTail(r), alCons(alCons(key, alHead(alHead(r))), pc)))
		}
	}
}

// Checked multi-width little-endian load for typed Alien-S `load-u16`/`load-u32`/`field-get`.
// Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` before adding `off`,
// and zero-extends sub-64-bit loads.
func xaAirRtSLoadW(w any, off any, mode any, ptr any, len_2 any, idx any, st any) any {
	okOff := func() any { if (numberp(off) && (off >= 0) && ((off + w) <= 65544)) { return true }; return func() any { panic(alCat("xa-air-rt: invalid Alien-S field offset ", alStr(off))) }() }()
	specs := xaAirRtSIdxSpecs(mode, len_2, idx, (off + w))
	st1 := func() any { if (specs == nil) { return st }; return xaAirRtSGuarded(specs, st) }()
	ad := xaAirRtSAddr(ptr, idx, off, st1)
	mty := xaAirRtSWidthTy(w)
	ld := xaAirRtEmit1(
		"ld_",
		mty,
		"l.load",
		[]any{[]any{alSym("imm-type"), mty}, alHead(alHead(ad)), alTail(alHead(ad))},
		alTail(ad),
	)
	if (w == 8) {
		return ld
	} else {
		return xaAirRtEmit1(
			"cv_",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, alHead(alHead(ld))},
			alTail(ld),
		)
	}
}

// True when a stored operand is an integer literal already inside the unsigned width range `0..vmax`.
func xaAirRtSImmFitsP(val any, vmax any) any {
	return alAnd(
		alEq(xaAirVOpTag(val), alSym("imm-i")),
		func() any {
			return func() any {
				k := xaAirVOpArg1(val)
				return (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= vmax))
			}()
		},
	)
}

// Checked multi-width little-endian store for typed Alien-S `put-u16!`/`put-u32!`/`put-u64!`/`field-put!`.
// Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` and unsigned value range before
// storing; an in-range literal needs no value guard.
func xaAirRtSPutW(w any, off any, mode any, ptr any, len_2 any, idx any, val any, st any) any {
	okOff := func() any { if (numberp(off) && (off >= 0) && ((off + w) <= 65544)) { return true }; return func() any { panic(alCat("xa-air-rt: invalid Alien-S field offset ", alStr(off))) }() }()
	ispecs := xaAirRtSIdxSpecs(mode, len_2, idx, (off + w))
	vmax := func() any {
		if (w == 1) {
			return 255
		} else if (w == 2) {
			return 65535
		} else if (w == 4) {
			return 4294967295
		} else {
			return -1
		}
	}()
	litP := alAnd((vmax >= 0), func() any { return xaAirRtSImmFitsP(val, vmax) })
	specs := func() any { if ((vmax >= 0) && (!alTruthy(litP))) { return xaAppendFast(ispecs, []any{[]any{"l.ugt", val, []any{alSym("imm-i"), vmax}}}) }; return ispecs }()
	st1 := func() any { if (specs == nil) { return st }; return xaAirRtSGuarded(specs, st) }()
	ad := xaAirRtSAddr(ptr, idx, off, st1)
	mty := xaAirRtSWidthTy(w)
	if (w == 8) {
		return xaAirRtEmit0(
			"l.store",
			[]any{[]any{alSym("imm-type"), mty}, alHead(alHead(ad)), alTail(alHead(ad)), val},
			alTail(ad),
		)
	} else {
		tval := xaAirRtEmit1("cv_", mty, "l.trunc", []any{[]any{alSym("imm-type"), mty}, val}, alTail(ad))
		return xaAirRtEmit0(
			"l.store",
			[]any{
				[]any{alSym("imm-type"), mty},
				alHead(alHead(ad)),
				alTail(alHead(ad)),
				alHead(alHead(tval)),
			},
			alTail(tval),
		)
	}
}

// Checks both the mapping base and the byte offset for natural alignment, then bounds under `mode`.
// Combining the low bits with OR prevents a misaligned base and offset cancelling each other; an aligned immediate
// offset only needs to test `base & mask`. 1-byte MMIO needs no alignment check.
func xaAirRtSMmioChecked(w any, mode any, len_2 any, base any, idx any, val any, st any) any {
	mask := func() any {
		if (w == 1) {
			return 0
		} else if (w == 2) {
			return 1
		} else if (w == 4) {
			return 3
		} else if (w == 8) {
			return 7
		} else {
			panic("xa-air-rt: invalid MMIO width")
		}
	}()
	nativeP := func() any { if alTruthy(xaAirRtInListP("wasm32", xaAirRtTargetChain(xaAirRtStTarget(st)))) { return func() any { panic("Alien-S: MMIO is not supported on wasm32") }() }; return true }()
	vmax := func() any {
		if (w == 1) {
			return 255
		} else if (w == 2) {
			return 65535
		} else if (w == 4) {
			return 4294967295
		} else {
			return -1
		}
	}()
	bchecks := xaAirRtSIdxSpecs(mode, len_2, idx, w)
	vchecks := func() any { if (alTruthy(val) && (vmax >= 0) && (!(alTruthy(xaAirRtSImmFitsP(val, vmax))))) { return xaAppendFast(bchecks, []any{[]any{"l.ugt", val, []any{alSym("imm-i"), vmax}}}) }; return bchecks }()
	if (mask == 0) {
		if (vchecks == nil) {
			return st
		} else {
			return xaAirRtSGuarded(vchecks, st)
		}
	} else {
		idxAl := (alEq(xaAirVOpTag(idx), alSym("imm-i")) && (alMod(xaAirVOpArg1(idx), w) == 0))
		low := func() any {
			if alTruthy(idxAl) {
				return xaAirRtEmit1("ma_", "i64", "l.and", []any{base, []any{alSym("imm-i"), mask}}, st)
			} else {
				bits := xaAirRtEmit1("mo_", "i64", "l.or", []any{base, idx}, st)
				return xaAirRtEmit1(
					"ma_",
					"i64",
					"l.and",
					[]any{alHead(alHead(bits)), []any{alSym("imm-i"), mask}},
					alTail(bits),
				)
			}
		}()
		return xaAirRtSGuarded(
			alCons([]any{"l.ne", alHead(alHead(low)), []any{alSym("imm-i"), 0}}, vchecks),
			alTail(low),
		)
	}
}

// Verifies target architecture compatibility for an `l.isa` intrinsic and returns its attribute list.
// local
func xaAirRtIsaAttrs(kind any, sysreg any, st any) any {
	info := xaAirIsaInfo(kind)
	_ok := func() any { if (info == nil) { return func() any { panic(alCat("xa-air-rt: unknown ISA intrinsic ", kind)) }() }; return true }()
	arch := nth(0, info)
	chain := xaAirRtTargetChain(xaAirRtStTarget(st))
	_tgt := func() any {
		if alEqual(arch, "x64") {
			if alTruthy(xaAirRtInListP("x86-64", chain)) {
				return true
			} else {
				panic(alCat("Alien-S: x86-64 ISA intrinsic ", kind, " is not supported on this target"))
			}
		} else if alEqual(arch, "a64") {
			if alTruthy(xaAirRtInListP("aarch64", chain)) {
				return true
			} else {
				panic(alCat("Alien-S: AArch64 ISA intrinsic ", kind, " is not supported on this target"))
			}
		} else {
			panic(alCat("Alien-S: unsupported ISA arch for ", kind))
		}
	}()
	if (sysreg == nil) {
		return []any{[]any{"isa", kind}}
	} else {
		return []any{[]any{"isa", kind}, []any{"sysreg", sysreg}}
	}
}

// Issues a single volatile register read after validation; u32 is zero-extended to the leaf ABI.
func xaAirRtSMmioLoad(extra any, vals any, st any) any {
	w := func() any { if pairp(extra) { return alHead(extra) }; return extra }()
	mode := func() any { if pairp(extra) { return xaAirRtKwStr(alTail(extra)) }; return "both" }()
	ptr := alHead(nth(0, vals))
	idx := alHead(nth(3, vals))
	st1 := xaAirRtSMmioChecked(w, mode, alHead(nth(1, vals)), alHead(nth(2, vals)), idx, nil, st)
	ty := xaAirRtSWidthTy(w)
	ld := xaAirRtEmit1("mv_", ty, "l.load.vol", []any{[]any{alSym("imm-type"), ty}, ptr, idx}, st1)
	if (w == 8) {
		return ld
	} else {
		return xaAirRtEmit1(
			"cv_",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, alHead(alHead(ld))},
			alTail(ld),
		)
	}
}

// Issues a single volatile register write (never a read/modify/write) after validation.
func xaAirRtSMmioPut(extra any, vals any, st any) any {
	w := func() any { if pairp(extra) { return alHead(extra) }; return extra }()
	mode := func() any { if pairp(extra) { return xaAirRtKwStr(alTail(extra)) }; return "both" }()
	ptr := alHead(nth(0, vals))
	idx := alHead(nth(3, vals))
	val := alHead(nth(4, vals))
	st1 := xaAirRtSMmioChecked(w, mode, alHead(nth(1, vals)), alHead(nth(2, vals)), idx, val, st)
	ty := xaAirRtSWidthTy(w)
	v := func() any {
		if (w == 8) {
			return alCons(val, st1)
		} else {
			tr := xaAirRtEmit1("cv_", ty, "l.trunc", []any{[]any{alSym("imm-type"), ty}, val}, st1)
			return alCons(alHead(alHead(tr)), alTail(tr))
		}
	}()
	return xaAirRtEmit0("l.store.vol", []any{[]any{alSym("imm-type"), ty}, ptr, idx, alHead(v)}, alTail(v))
}

// Checks 8-byte alignment (unless already proven) and bounds for a 64-bit atomic slice operation.
func xaAirRtSAtomicChecked(extra any, len_2 any, base any, idx any, st any) any {
	alP := alHead(extra)
	mode := xaAirRtKwStr(alTail(extra))
	_chk := func() any { if alTruthy(xaAirRtInListP("wasm32", xaAirRtTargetChain(xaAirRtStTarget(st)))) { return func() any { panic("Alien-S: atomic slice ops are not supported on wasm32") }() }; return true }()
	bchecks := xaAirRtSIdxSpecs(mode, len_2, idx, 8)
	if alTruthy(alP) {
		if (bchecks == nil) {
			return st
		} else {
			return xaAirRtSGuarded(bchecks, st)
		}
	} else {
		idxAl := (alEq(xaAirVOpTag(idx), alSym("imm-i")) && (alMod(xaAirVOpArg1(idx), 8) == 0))
		low := func() any {
			if alTruthy(idxAl) {
				return xaAirRtEmit1("aa_", "i64", "l.and", []any{base, []any{alSym("imm-i"), 7}}, st)
			} else {
				bits := xaAirRtEmit1("ao_", "i64", "l.or", []any{base, idx}, st)
				return xaAirRtEmit1(
					"aa_",
					"i64",
					"l.and",
					[]any{alHead(alHead(bits)), []any{alSym("imm-i"), 7}},
					alTail(bits),
				)
			}
		}()
		return xaAirRtSGuarded(
			alCons([]any{"l.ne", alHead(alHead(low)), []any{alSym("imm-i"), 0}}, bchecks),
			alTail(low),
		)
	}
}

// `((base . off) . st)` for a checked atomic: a literal 8-aligned index stays a `[ptr + imm]` operand, any other
// index becomes `ptr + idx` with offset 0, so the AIR verifier's atomic alignment rule never sees a misaligned
// immediate (a literal one the guard always traps, or a local the AIR-L optimizer later folds to a constant).
func xaAirRtSAtomicAddr(ptr any, idx any, st any) any {
	if (alEq(xaAirVOpTag(idx), alSym("imm-i")) && (alMod(xaAirVOpArg1(idx), 8) == 0)) {
		return alCons(alCons(ptr, idx), st)
	} else {
		r := xaAirRtEmit1("pa_", "ptr", "l.ptr.add", []any{ptr, idx}, st)
		return alCons(alCons(alHead(alHead(r)), []any{alSym("imm-i"), 0}), alTail(r))
	}
}

// Issues a checked 64-bit acquire atomic load from a byte slice.
func xaAirRtSAtomicLoad(extra any, vals any, st any) any {
	idx := alHead(nth(3, vals))
	st1 := xaAirRtSAtomicChecked(extra, alHead(nth(1, vals)), alHead(nth(2, vals)), idx, st)
	ad := xaAirRtSAtomicAddr(alHead(nth(0, vals)), idx, st1)
	return xaAirRtEmit1Attrs(
		"la_",
		"i64",
		"l.load.acq",
		[]any{[]any{alSym("imm-type"), "i64"}, alHead(alHead(ad)), alTail(alHead(ad))},
		[]any{[]any{"ord", "acq"}},
		alTail(ad),
	)
}

// Issues a checked 64-bit release atomic store to a mutable byte slice.
func xaAirRtSAtomicStore(extra any, vals any, st any) any {
	idx := alHead(nth(3, vals))
	val := alHead(nth(4, vals))
	st1 := xaAirRtSAtomicChecked(extra, alHead(nth(1, vals)), alHead(nth(2, vals)), idx, st)
	ad := xaAirRtSAtomicAddr(alHead(nth(0, vals)), idx, st1)
	return xaAirRtEmit0Attrs(
		"l.store.rel",
		[]any{[]any{alSym("imm-type"), "i64"}, alHead(alHead(ad)), alTail(alHead(ad)), val},
		[]any{[]any{"ord", "rel"}},
		alTail(ad),
	)
}

// Issues a checked 64-bit seq-cst compare-and-swap returning the previous 64-bit word.
func xaAirRtSAtomicCas(extra any, vals any, st any) any {
	idx := alHead(nth(3, vals))
	exp := alHead(nth(4, vals))
	des := alHead(nth(5, vals))
	st1 := xaAirRtSAtomicChecked(extra, alHead(nth(1, vals)), alHead(nth(2, vals)), idx, st)
	ad := xaAirRtSAtomicAddr(alHead(nth(0, vals)), idx, st1)
	return xaAirRtEmit1Attrs(
		"ac_",
		"i64",
		"l.cas",
		[]any{[]any{alSym("imm-type"), "i64"}, alHead(alHead(ad)), alTail(alHead(ad)), exp, des},
		[]any{[]any{"ord", "sc"}},
		alTail(ad),
	)
}

// Issues a checked 64-bit seq-cst atomic fetch-add returning the previous 64-bit word.
func xaAirRtSAtomicXadd(extra any, vals any, st any) any {
	idx := alHead(nth(3, vals))
	delta := alHead(nth(4, vals))
	st1 := xaAirRtSAtomicChecked(extra, alHead(nth(1, vals)), alHead(nth(2, vals)), idx, st)
	ad := xaAirRtSAtomicAddr(alHead(nth(0, vals)), idx, st1)
	return xaAirRtEmit1Attrs(
		"ax_",
		"i64",
		"l.xadd",
		[]any{[]any{alSym("imm-type"), "i64"}, alHead(alHead(ad)), alTail(alHead(ad)), delta},
		[]any{[]any{"ord", "sc"}},
		alTail(ad),
	)
}

// Emits a non-GC leaf call with read/write/trap/div effects, plus sync only for I/O-bearing callees.
func xaAirRtSCallLeaf(callee any, vals any, st any) any {
	ops := xaAirRtCollectOps(vals, nil)
	return xaAirRtEmit1Attrs(
		"sl_",
		"i64",
		"call.rt",
		alCons([]any{alSym("imm-sym"), alHead(callee)}, ops),
		[]any{
			[]any{"nogc", true},
			[]any{"eff", func() any { if alTruthy(alTail(callee)) { return 227 }; return 99 }()},
		},
		st,
	)
}

// Emits a volatile load after rejecting wasm32 targets.
// local
func xaAirRtEmitLoadVol(mty any, vals any, st any) any {
	_chk := func() any { if alTruthy(xaAirRtInListP("wasm32", xaAirRtTargetChain(xaAirRtStTarget(st)))) { return func() any { panic("Alien-S: MMIO is not supported on wasm32") }() }; return true }()
	return xaAirRtEmit1(
		"lv_",
		mty,
		"l.load.vol",
		[]any{[]any{alSym("imm-type"), mty}, alHead(nth(0, vals)), alHead(nth(1, vals))},
		st,
	)
}

// Emits the AIR instruction for a value-producing Alien-S v2 form once all argument expressions are lowered.
func xaAirRtFinishExprCall(kind any, extra any, vals any, st any) any {
	if alEqual(kind, alSym("unop")) {
		return xaAirRtApplyUnop(extra, nth(0, vals), st)
	} else if alEqual(kind, alSym("ty-unop")) {
		op := alHead(nth(0, vals))
		dty := extra
		airOp := alHead(extra)
		mty := alTail(extra)
		return xaAirRtEmit1("cv_", mty, airOp, []any{[]any{alSym("imm-type"), mty}, op}, st)
	} else if alEqual(kind, alSym("binop")) {
		a := alHead(nth(0, vals))
		b := alHead(nth(1, vals))
		return xaAirRtEmit1("op_", nth(1, extra), nth(0, extra), []any{a, b}, st)
	} else if alEqual(kind, alSym("fcmp")) {
		return xaAirRtEmit1(
			"fc_",
			"b1",
			"l.fcmp",
			[]any{[]any{alSym("imm-sym"), extra}, alHead(nth(0, vals)), alHead(nth(1, vals))},
			st,
		)
	} else if alEqual(kind, alSym("rotr32")) {
		rty := func() any { if alEqual(alTail(nth(0, vals)), "i32") { return "i32" }; return "i64" }()
		return xaAirRtEmit1("rr_", rty, "l.rotr32", []any{alHead(nth(0, vals)), alHead(nth(1, vals))}, st)
	} else if alEqual(kind, alSym("alloca")) {
		return xaAirRtEmit1("al_", "ptr", "l.alloca", []any{alHead(nth(0, vals))}, st)
	} else if alEqual(kind, alSym("ptr+")) {
		return xaAirRtEmit1("pa_", "ptr", "l.ptr.add", []any{alHead(nth(0, vals)), alHead(nth(1, vals))}, st)
	} else if alEqual(kind, alSym("select")) {
		return xaAirRtEmit1(
			"sl_",
			alTail(nth(1, vals)),
			"l.select",
			[]any{alHead(nth(0, vals)), alHead(nth(1, vals)), alHead(nth(2, vals))},
			st,
		)
	} else if alEqual(kind, alSym("fma")) {
		return xaAirRtEmit1(
			"fm_",
			extra,
			"l.fma",
			[]any{alHead(nth(0, vals)), alHead(nth(1, vals)), alHead(nth(2, vals))},
			st,
		)
	} else if alEqual(kind, alSym("fmsub")) {
		return xaAirRtEmit1(
			"fms_",
			extra,
			"l.fmsub",
			[]any{alHead(nth(0, vals)), alHead(nth(1, vals)), alHead(nth(2, vals))},
			st,
		)
	} else if alEqual(kind, alSym("f16")) {
		return xaAirRtEmit1("hf_", alTail(extra), alHead(extra), []any{alHead(nth(0, vals))}, st)
	} else if alEqual(kind, alSym("s-byte-at")) {
		return xaAirRtSByteAt(extra, alHead(nth(0, vals)), alHead(nth(1, vals)), alHead(nth(2, vals)), st)
	} else if alEqual(kind, alSym("s-load-u64")) {
		return xaAirRtSLoadU64(extra, alHead(nth(0, vals)), alHead(nth(1, vals)), alHead(nth(2, vals)), st)
	} else if alEqual(kind, alSym("s-load-w")) {
		return xaAirRtSLoadW(
			nth(0, extra),
			nth(1, extra),
			nth(2, extra),
			alHead(nth(0, vals)),
			alHead(nth(1, vals)),
			alHead(nth(2, vals)),
			st,
		)
	} else if alEqual(kind, alSym("s-mmio-load")) {
		return xaAirRtSMmioLoad(extra, vals, st)
	} else if alEqual(kind, alSym("s-atomic-load")) {
		return xaAirRtSAtomicLoad(extra, vals, st)
	} else if alEqual(kind, alSym("s-atomic-cas")) {
		return xaAirRtSAtomicCas(extra, vals, st)
	} else if alEqual(kind, alSym("s-atomic-xadd")) {
		return xaAirRtSAtomicXadd(extra, vals, st)
	} else if alEqual(kind, alSym("s-call-leaf")) {
		return xaAirRtSCallLeaf(extra, vals, st)
	} else if alEqual(kind, alSym("load")) {
		return xaAirRtEmit1(
			"ld_",
			extra,
			"l.load",
			[]any{[]any{alSym("imm-type"), extra}, alHead(nth(0, vals)), alHead(nth(1, vals))},
			st,
		)
	} else if alEqual(kind, alSym("load-acq")) {
		return xaAirRtEmit1Attrs(
			"la_",
			extra,
			"l.load.acq",
			[]any{[]any{alSym("imm-type"), extra}, alHead(nth(0, vals)), alHead(nth(1, vals))},
			[]any{[]any{"ord", "acq"}},
			st,
		)
	} else if alEqual(kind, alSym("load-vol")) {
		return xaAirRtEmitLoadVol(extra, vals, st)
	} else if alEqual(kind, alSym("isa-expr")) {
		return xaAirRtEmit1Attrs("is_", "i64", "l.isa", xaAirRtCollectOps(vals, nil), extra, st)
	} else if alEqual(kind, alSym("xadd")) {
		return xaAirRtEmit1Attrs(
			"xa_",
			extra,
			"l.xadd",
			[]any{
				[]any{alSym("imm-type"), extra},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				alHead(nth(2, vals)),
			},
			[]any{[]any{"ord", "sc"}},
			st,
		)
	} else if alEqual(kind, alSym("xchg")) {
		return xaAirRtEmit1Attrs(
			"xx_",
			extra,
			"l.xchg",
			[]any{
				[]any{alSym("imm-type"), extra},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				alHead(nth(2, vals)),
			},
			[]any{[]any{"ord", "sc"}},
			st,
		)
	} else if alEqual(kind, alSym("loadx")) {
		mty := nth(0, extra)
		sc := nth(1, extra)
		disp := nth(2, extra)
		return xaAirRtEmit1(
			"lx_",
			mty,
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), mty},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				[]any{alSym("imm-i"), sc},
				[]any{alSym("imm-i"), disp},
			},
			st,
		)
	} else if alEqual(kind, alSym("call-expr")) {
		fnm := extra
		h := xaSbGet(fnm, xaAirRtStSigs(st))
		rets := func() any { if (h == nil) { return nil }; return alTail(h) }()
		rty := func() any { if pairp(rets) { return alHead(rets) }; return func() any { panic(alCat("xa-air-rt: void/unknown call in expr: ", fnm)) }() }()
		ops := xaAirRtCollectOps(vals, nil)
		if alTruthy(xaAirRtNogcExtP(fnm)) {
			return xaAirRtEmit1Attrs(
				"cr_",
				rty,
				"call.rt",
				alCons([]any{alSym("imm-sym"), fnm}, ops),
				[]any{[]any{"nogc", true}, []any{"eff", 3}},
				st,
			)
		} else {
			return xaAirRtEmit1("cr_", rty, "call", alCons([]any{alSym("imm-sym"), fnm}, ops), st)
		}
	} else if alEqual(kind, alSym("call-clo-expr")) {
		ops := xaAirRtCollectOps(vals, nil)
		return xaAirRtEmit1("cc_", "val", "call.clo", ops, st)
	} else if alEqual(kind, alSym("call-rt-expr")) {
		fnm := extra
		h := xaSbGet(fnm, xaAirRtStSigs(st))
		rets := func() any { if (h == nil) { return []any{"val"} }; return alTail(h) }()
		rty := func() any { if pairp(rets) { return alHead(rets) }; return "val" }()
		ops := xaAirRtCollectOps(vals, nil)
		return xaAirRtEmit1("rt_", rty, "call.rt", alCons([]any{alSym("imm-sym"), fnm}, ops), st)
	} else if alEqual(kind, alSym("call-ext-expr")) {
		csym := nth(0, extra)
		nfixed := nth(1, extra)
		rty := nth(2, extra)
		ops := xaAirRtCollectOps(vals, nil)
		return xaAirRtEmit1(
			"cx_",
			rty,
			"call.ext",
			alCons([]any{alSym("imm-sym"), csym}, alCons([]any{alSym("imm-i"), nfixed}, ops)),
			st,
		)
	} else if alEqual(kind, alSym("call-ext-raw-expr")) {
		csym := nth(0, extra)
		nfixed := nth(1, extra)
		rty := nth(2, extra)
		ops := xaAirRtCollectOps(vals, nil)
		return xaAirRtEmit1(
			"cr_",
			rty,
			"call.ext.raw",
			alCons([]any{alSym("imm-sym"), csym}, alCons([]any{alSym("imm-i"), nfixed}, ops)),
			st,
		)
	} else if alEqual(kind, alSym("sys-expr")) {
		ops := xaAirRtCollectOps(vals, nil)
		if alTruthy(xaAirRtTargetPalSysP(xaAirRtStTarget(st))) {
			return xaAirRtEmit1(
				"sy_",
				"i64",
				"call",
				alCons([]any{alSym("imm-sym"), xaAirRtSysPalName(extra)}, ops),
				st,
			)
		} else {
			return xaAirRtEmit1("sy_", "i64", "l.sys", alCons([]any{alSym("imm-sym"), extra}, ops), st)
		}
	} else if alEqual(kind, alSym("vload")) {
		return xaAirRtEmit1(
			"vl_",
			extra,
			"v.load",
			[]any{[]any{alSym("imm-type"), extra}, alHead(nth(0, vals)), alHead(nth(1, vals))},
			st,
		)
	} else if alEqual(kind, alSym("vbin")) {
		return xaAirRtEmit1(
			"vb_",
			alTail(nth(0, vals)),
			extra,
			[]any{alHead(nth(0, vals)), alHead(nth(1, vals))},
			st,
		)
	} else if alEqual(kind, alSym("vfma")) {
		return xaAirRtEmit1(
			"vf_",
			alTail(nth(2, vals)),
			"v.fma",
			[]any{alHead(nth(0, vals)), alHead(nth(1, vals)), alHead(nth(2, vals))},
			st,
		)
	} else if alEqual(kind, alSym("vbcast")) {
		return xaAirRtEmit1(
			"vc_",
			extra,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), extra}, alHead(nth(0, vals))},
			st,
		)
	} else if alEqual(kind, alSym("vmask")) {
		return xaAirRtEmit1(
			"vm_",
			"i64",
			"v.movemask",
			[]any{[]any{alSym("imm-type"), alTail(nth(0, vals))}, alHead(nth(0, vals))},
			st,
		)
	} else if alEqual(kind, alSym("vred")) {
		vty := alTail(nth(0, vals))
		if (!alTruthy(xaAirVVecTypeP(vty))) {
			panic("xa-air-rt: vred expects a (vec ELEM LANES) operand")
		} else if (alTruthy(xaAirVFloatTypeP(nth(1, vty))) &&
			(alEqual(extra, "and") || alEqual(extra, "or") || alEqual(extra, "xor"))) {
			panic("xa-air-rt: vred and/or/xor needs integer lanes")
		} else {
			return xaAirRtEmit1(
				"vr_",
				nth(1, vty),
				"v.reduce",
				[]any{[]any{alSym("imm-sym"), extra}, []any{alSym("imm-type"), vty}, alHead(nth(0, vals))},
				st,
			)
		}
	} else if alEqual(kind, alSym("vwiden")) {
		return xaAirRtEmit1(
			"vw_",
			extra,
			"v.widen",
			[]any{[]any{alSym("imm-type"), extra}, alHead(nth(0, vals))},
			st,
		)
	} else if alEqual(kind, alSym("vget")) {
		return xaAirRtEmit1(
			"vg_",
			alHead(extra),
			"v.extract",
			[]any{
				[]any{alSym("imm-type"), alHead(extra)},
				alHead(nth(0, vals)),
				[]any{alSym("imm-i"), alTail(extra)},
			},
			st,
		)
	} else {
		panic("xa-air-rt: unknown expr call kind")
	}
}

// Strips type tags from evaluated (operand . type) pairs to produce a flat AIR argument operand list.
func xaAirRtCollectOps(vals any, acc any) any {
	if (vals == nil) {
		return reverse(acc)
	} else {
		return xaAirRtCollectOps(alTail(vals), alCons(alHead(alHead(vals)), acc))
	}
}

// Emits the AIR instruction or block terminator for a statement form once all argument expressions are lowered.
func xaAirRtFinishStmtCall(kind any, extra any, vals any, st any) any {
	if alEqual(kind, alSym("s-byte-put")) {
		return xaAirRtSBytePut(
			extra,
			alHead(nth(0, vals)),
			alHead(nth(1, vals)),
			alHead(nth(2, vals)),
			alHead(nth(3, vals)),
			st,
		)
	} else if alEqual(kind, alSym("s-put-w")) {
		return xaAirRtSPutW(
			nth(0, extra),
			nth(1, extra),
			nth(2, extra),
			alHead(nth(0, vals)),
			alHead(nth(1, vals)),
			alHead(nth(2, vals)),
			alHead(nth(3, vals)),
			st,
		)
	} else if alEqual(kind, alSym("s-mmio-put")) {
		return xaAirRtSMmioPut(extra, vals, st)
	} else if alEqual(kind, alSym("s-atomic-store")) {
		return xaAirRtSAtomicStore(extra, vals, st)
	} else if alEqual(kind, alSym("s-atomic-cas-void")) {
		return alTail(xaAirRtSAtomicCas(extra, vals, st))
	} else if alEqual(kind, alSym("s-atomic-xadd-void")) {
		return alTail(xaAirRtSAtomicXadd(extra, vals, st))
	} else if alEqual(kind, alSym("store")) {
		return xaAirRtEmit0(
			"l.store",
			[]any{
				[]any{alSym("imm-type"), extra},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				alHead(nth(2, vals)),
			},
			st,
		)
	} else if alEqual(kind, alSym("store-rel")) {
		return xaAirRtEmit0Attrs(
			"l.store.rel",
			[]any{
				[]any{alSym("imm-type"), extra},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				alHead(nth(2, vals)),
			},
			[]any{[]any{"ord", "rel"}},
			st,
		)
	} else if alEqual(kind, alSym("xadd-void")) {
		return alTail(xaAirRtEmit1Attrs(
			"xa_",
			extra,
			"l.xadd",
			[]any{
				[]any{alSym("imm-type"), extra},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				alHead(nth(2, vals)),
			},
			[]any{[]any{"ord", "sc"}},
			st,
		))
	} else if alEqual(kind, alSym("xchg-void")) {
		return alTail(xaAirRtEmit1Attrs(
			"xx_",
			extra,
			"l.xchg",
			[]any{
				[]any{alSym("imm-type"), extra},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				alHead(nth(2, vals)),
			},
			[]any{[]any{"ord", "sc"}},
			st,
		))
	} else if alEqual(kind, alSym("storex")) {
		mty := nth(0, extra)
		sc := nth(1, extra)
		disp := nth(2, extra)
		return xaAirRtEmit0(
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), mty},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				[]any{alSym("imm-i"), sc},
				[]any{alSym("imm-i"), disp},
				alHead(nth(2, vals)),
			},
			st,
		)
	} else if alEqual(kind, alSym("tc-store")) {
		sname := extra
		sty := xaAirRtTcSlotTy(sname)
		ops := xaAirRtCollectOps(vals, nil)
		return xaAirRtEmit0(
			"l.tc.store",
			alCons([]any{alSym("imm-type"), sty}, alCons([]any{alSym("imm-sym"), sname}, ops)),
			st,
		)
	} else if alEqual(kind, alSym("hp-set")) {
		return xaAirRtEmit0("l.hp.set", []any{alHead(nth(0, vals))}, st)
	} else if alEqual(kind, alSym("hl-set")) {
		return xaAirRtEmit0("l.hl.set", []any{alHead(nth(0, vals))}, st)
	} else if alEqual(kind, alSym("memcpy")) {
		return xaAirRtEmit0("l.memcpy", xaAirRtCollectOps(vals, nil), st)
	} else if alEqual(kind, alSym("memset")) {
		return xaAirRtEmit0("l.memset", xaAirRtCollectOps(vals, nil), st)
	} else if alEqual(kind, alSym("icache-flush")) {
		return xaAirRtEmit0("l.icache.flush", xaAirRtCollectOps(vals, nil), st)
	} else if alEqual(kind, alSym("isa-void")) {
		return xaAirRtEmit0Attrs("l.isa", xaAirRtCollectOps(vals, nil), extra, st)
	} else if alEqual(kind, alSym("let-mv")) {
		bs := nth(0, extra)
		aop := nth(1, extra)
		mty := nth(2, extra)
		attrs := nth(3, extra)
		ops0 := xaAirRtCollectOps(vals, nil)
		ops := func() any { if (mty == nil) { return ops0 }; return alCons([]any{alSym("imm-type"), mty}, ops0) }()
		mr := xaAirRtFreshMvDsts(bs, "mv_", st, nil, nil)
		dsts := nth(0, mr)
		vars := nth(1, mr)
		st1 := xaAirRtPushInst(xaAirMkInst(dsts, aop, ops, nil, nil, attrs), nth(2, mr))
		return xaAirRtBindListSlots(vars, st1)
	} else if alEqual(kind, alSym("let-mv-call")) {
		bs := nth(0, extra)
		fnm := nth(1, extra)
		ops := alCons([]any{alSym("imm-sym"), fnm}, xaAirRtCollectOps(vals, nil))
		mr := xaAirRtFreshMvDsts(bs, "mv_", st, nil, nil)
		dsts := nth(0, mr)
		vars := nth(1, mr)
		st1 := xaAirRtPushInst(xaAirMkInst(dsts, "call", ops, nil, nil, nil), nth(2, mr))
		return xaAirRtBindListSlots(vars, st1)
	} else if alEqual(kind, alSym("let-mv-clo")) {
		bs := nth(0, extra)
		ops := xaAirRtCollectOps(vals, nil)
		mr := xaAirRtFreshMvDsts(bs, "mv_", st, nil, nil)
		dsts := nth(0, mr)
		vars := nth(1, mr)
		st1 := xaAirRtPushInst(xaAirMkInst(dsts, "call.clo", ops, nil, nil, nil), nth(2, mr))
		return xaAirRtBindListSlots(vars, st1)
	} else if alEqual(kind, alSym("sys-void")) {
		ops := xaAirRtCollectOps(vals, nil)
		if alTruthy(xaAirRtTargetPalSysP(xaAirRtStTarget(st))) {
			pnm := xaAirRtSysPalName(extra)
			h := xaSbGet(pnm, xaAirRtStSigs(st))
			rets := func() any { if (h == nil) { return nil }; return alTail(h) }()
			if pairp(rets) {
				return alTail(xaAirRtEmit1("sv_", alHead(rets), "call", alCons([]any{alSym("imm-sym"), pnm}, ops), st))
			} else {
				return xaAirRtEmit0("call", alCons([]any{alSym("imm-sym"), pnm}, ops), st)
			}
		} else {
			return alTail(xaAirRtEmit1("sv_", "i64", "l.sys", alCons([]any{alSym("imm-sym"), extra}, ops), st))
		}
	} else if alEqual(kind, alSym("call-ext-void")) {
		csym := nth(0, extra)
		nfixed := nth(1, extra)
		ops := xaAirRtCollectOps(vals, nil)
		return xaAirRtEmit0(
			"call.ext",
			alCons([]any{alSym("imm-sym"), csym}, alCons([]any{alSym("imm-i"), nfixed}, ops)),
			st,
		)
	} else if alEqual(kind, alSym("call-ext-raw-void")) {
		csym := nth(0, extra)
		nfixed := nth(1, extra)
		ops := xaAirRtCollectOps(vals, nil)
		return xaAirRtEmit0(
			"call.ext.raw",
			alCons([]any{alSym("imm-sym"), csym}, alCons([]any{alSym("imm-i"), nfixed}, ops)),
			st,
		)
	} else if alEqual(kind, alSym("call-void")) {
		fnm := extra
		h := xaSbGet(fnm, xaAirRtStSigs(st))
		rets := func() any { if (h == nil) { return nil }; return alTail(h) }()
		ops := xaAirRtCollectOps(vals, nil)
		if alTruthy(xaAirRtNogcExtP(fnm)) {
			return xaAirRtEmit0Attrs(
				"call.rt",
				alCons([]any{alSym("imm-sym"), fnm}, ops),
				[]any{[]any{"nogc", true}, []any{"eff", 3}},
				st,
			)
		} else if pairp(rets) {
			return alTail(xaAirRtEmit1("cv_", alHead(rets), "call", alCons([]any{alSym("imm-sym"), fnm}, ops), st))
		} else {
			return xaAirRtEmit0("call", alCons([]any{alSym("imm-sym"), fnm}, ops), st)
		}
	} else if alEqual(kind, alSym("call-clo-void")) {
		ops := xaAirRtCollectOps(vals, nil)
		return alTail(xaAirRtEmit1("cv_", "val", "call.clo", ops, st))
	} else if alEqual(kind, alSym("ret")) {
		return xaAirRtCloseBlk(xaAirMkTerm("ret", xaAirRtCollectOps(vals, nil), nil, nil), st)
	} else if alEqual(kind, alSym("tailcall")) {
		ops := xaAirRtCollectOps(vals, nil)
		if alTruthy(xaAirRtNogcExtP(extra)) {
			return xaAirRtCloseBlk(
				xaAirMkTerm(
					"tailcall.rt",
					alCons([]any{alSym("imm-sym"), extra}, ops),
					nil,
					[]any{[]any{"nogc", true}, []any{"eff", 3}},
				),
				st,
			)
		} else {
			return xaAirRtCloseBlk(
				xaAirMkTerm("tailcall", alCons([]any{alSym("imm-sym"), extra}, ops), nil, nil),
				st,
			)
		}
	} else if alEqual(kind, alSym("tailcall-clo")) {
		return xaAirRtCloseBlk(xaAirMkTerm("tailcall.clo", xaAirRtCollectOps(vals, nil), nil, nil), st)
	} else if alEqual(kind, alSym("vstore")) {
		return xaAirRtEmit0(
			"v.store",
			[]any{
				[]any{alSym("imm-type"), extra},
				alHead(nth(0, vals)),
				alHead(nth(1, vals)),
				alHead(nth(2, vals)),
			},
			st,
		)
	} else {
		panic("xa-air-rt: unknown stmt call kind")
	}
}

// Tail-recursive CPS trampoline dispatching statement, expression, value-continuation, and unit-continuation steps.
func xaAirRtStep(task any, kstk any, st any) any {
	tag := alHead(task)
	if alEq(tag, alSym("unit")) {
		return xaAirRtApplyKUnit(kstk, st)
	} else if alEq(tag, alSym("val")) {
		return xaAirRtApplyKVal(nth(1, task), kstk, st)
	} else if alEq(tag, alSym("expr")) {
		return xaAirRtStepExpr(nth(1, task), kstk, st)
	} else if alEq(tag, alSym("stmt")) {
		if (!alTruthy(xaAirRtStOpenP(st))) {
			return xaAirRtApplyKUnit(kstk, st)
		} else {
			return xaAirRtStepStmt(nth(1, task), kstk, st)
		}
	} else {
		panic("xa-air-rt: invalid CPS task")
	}
}

// Resumes unit-returning continuations for sequencing, lexical scope exit, statement if-joins, and while exits.
func xaAirRtApplyKUnit(kstk any, st any) any {
	if (kstk == nil) {
		return st
	} else {
		k := alHead(kstk)
		krem := alTail(kstk)
		kt := alHead(k)
		if alEq(kt, alSym("k-seq")) {
			stmts := nth(1, k)
			if ((stmts == nil) || (!alTruthy(xaAirRtStOpenP(st)))) {
				return xaAirRtApplyKUnit(krem, st)
			} else {
				return xaAirRtStep(
					[]any{alSym("stmt"), alHead(stmts)},
					alCons([]any{alSym("k-seq"), alTail(stmts)}, krem),
					st,
				)
			}
		} else if alEq(kt, alSym("k-let-end")) {
			savedEnv := nth(1, k)
			savedAsids := nth(2, k)
			return xaAirRtApplyKUnit(
				krem,
				xaAirRtStSetVars(
					st,
					xaAirRtStSid(st),
					savedEnv,
					xaAirRtStStys(st),
					xaAirRtStSvals(st),
					savedAsids,
				),
			)
		} else if alEq(kt, alSym("k-if-then")) {
			elseS := nth(1, k)
			hasElse := nth(2, k)
			preSids := nth(3, k)
			preVals := nth(4, k)
			elseB := nth(6, k)
			thenOpen := xaAirRtStOpenP(st)
			thenEndB := xaAirRtStBname(st)
			thenEndVals := xaAirRtStSvals(st)
			if (!alTruthy(hasElse)) {
				if (!alTruthy(thenOpen)) {
					st1 := xaAirRtStSetSvals(st, preVals)
					return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(elseB, nil, nil, st1))
				} else {
					jr := xaAirRtFreshBlk("ifj_", st)
					joinB := alHead(jr)
					st1 := alTail(jr)
					diffSids := xaAirRtDiffSidsLoop(preSids, preVals, thenEndVals, nil)
					thenArgs := xaAirRtSidsOps(diffSids, thenEndVals, nil)
					falseArgs := xaAirRtSidsOps(diffSids, preVals, nil)
					st2 := xaAirRtCloseWithJump(joinB, thenArgs, st1)
					st3 := xaAirRtOpenBlk(elseB, nil, nil, st2)
					st4 := xaAirRtCloseWithJump(joinB, falseArgs, st3)
					jpr := xaAirRtMkBlkParams(diffSids, "jp_", xaAirRtStStys(st4), st4, nil, preVals)
					return xaAirRtApplyKUnit(
						krem,
						xaAirRtOpenBlk(joinB, nth(0, jpr), nil, xaAirRtStSetSvals(nth(2, jpr), nth(1, jpr))),
					)
				}
			} else {
				st0 := func() any { if alTruthy(thenOpen) { return xaAirRtCloseWithJump("__pending__", nil, st) }; return st }()
				st1 := xaAirRtOpenBlk(elseB, nil, nil, xaAirRtStSetSvals(st0, preVals))
				return xaAirRtStep(
					[]any{alSym("stmt"), elseS},
					alCons([]any{alSym("k-if-else"), preSids, preVals, thenOpen, thenEndB, thenEndVals}, krem),
					st1,
				)
			}
		} else {
			return xaAirRtApplyKUnitJoin(kt, k, krem, st)
		}
	}
}

// Resumes the if-join unit continuations of xa-air-rt-apply-k-unit: else-branch joins, cond-chain steps and if entries.
// local
func xaAirRtApplyKUnitJoin(kt any, k any, krem any, st any) any {
	if alEq(kt, alSym("k-if-else")) {
		preSids := nth(1, k)
		preVals := nth(2, k)
		thenOpen := nth(3, k)
		thenEndB := nth(4, k)
		thenEndVals := nth(5, k)
		elseOpen := xaAirRtStOpenP(st)
		elseEndB := xaAirRtStBname(st)
		elseEndVals := xaAirRtStSvals(st)
		if ((!alTruthy(thenOpen)) && (!alTruthy(elseOpen))) {
			return xaAirRtApplyKUnit(krem, st)
		} else if (alTruthy(thenOpen) && (!alTruthy(elseOpen))) {
			jr := xaAirRtFreshBlk("ifj_", st)
			joinB := alHead(jr)
			st1 := alTail(jr)
			nfblks := xaAirRtPatchLastJump(xaAirRtStFblks(st1), thenEndB, joinB, nil)
			st2 := xaAirRtStSetBlk(st1, nil, nil, nil, nil, nil, nfblks)
			st3 := xaAirRtStSetSvals(st2, thenEndVals)
			return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(joinB, nil, nil, st3))
		} else if ((!alTruthy(thenOpen)) && alTruthy(elseOpen)) {
			jr := xaAirRtFreshBlk("ifj_", st)
			joinB := alHead(jr)
			st1 := alTail(jr)
			st2 := xaAirRtCloseWithJump(joinB, nil, st1)
			st3 := xaAirRtStSetSvals(st2, elseEndVals)
			return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(joinB, nil, nil, st3))
		} else {
			jr := xaAirRtFreshBlk("ifj_", st)
			joinB := alHead(jr)
			st1 := alTail(jr)
			diffSids := xaAirRtDiffSidsLoop(preSids, thenEndVals, elseEndVals, nil)
			thenArgs := xaAirRtSidsOps(diffSids, thenEndVals, nil)
			elseArgs := xaAirRtSidsOps(diffSids, elseEndVals, nil)
			st2 := xaAirRtCloseWithJump(joinB, elseArgs, st1)
			nfblks := xaAirRtPatchLastJump(xaAirRtStFblks(st2), thenEndB, joinB, thenArgs)
			st3 := xaAirRtStSetBlk(st2, nil, nil, nil, nil, nil, nfblks)
			jpr := xaAirRtMkBlkParams(diffSids, "jp_", xaAirRtStStys(st3), st3, nil, thenEndVals)
			return xaAirRtApplyKUnit(
				krem,
				xaAirRtOpenBlk(joinB, nth(0, jpr), nil, xaAirRtStSetSvals(nth(2, jpr), nth(1, jpr))),
			)
		}
	} else if alEq(kt, alSym("k-cond-next")) {
		midB := nth(1, k)
		restE := nth(2, k)
		tb := nth(3, k)
		targs := nth(4, k)
		fb := nth(5, k)
		fargs := nth(6, k)
		return xaAirRtStepCond(restE, tb, targs, fb, fargs, krem, xaAirRtOpenBlk(midB, nil, nil, st))
	} else if alEq(kt, alSym("k-if-enter")) {
		thenS := nth(1, k)
		elseS := nth(2, k)
		hasElse := nth(3, k)
		preSids := nth(4, k)
		preVals := nth(5, k)
		thenB := nth(6, k)
		elseB := nth(7, k)
		return xaAirRtStep(
			[]any{alSym("stmt"), thenS},
			alCons([]any{alSym("k-if-then"), elseS, hasElse, preSids, preVals, thenB, elseB}, krem),
			xaAirRtOpenBlk(thenB, nil, nil, st),
		)
	} else if alEq(kt, alSym("k-if-expr-enter")) {
		thenE := nth(1, k)
		elseE := nth(2, k)
		preSids := nth(3, k)
		preVals := nth(4, k)
		thenB := nth(5, k)
		elseB := nth(6, k)
		return xaAirRtStep(
			[]any{alSym("expr"), thenE},
			alCons([]any{alSym("k-if-expr-then"), elseE, elseB, preSids, preVals}, krem),
			xaAirRtOpenBlk(thenB, nil, nil, st),
		)
	} else {
		return xaAirRtApplyKUnitLoop(kt, k, krem, st)
	}
}

// Resumes the while-loop unit continuations of xa-air-rt-apply-k-unit (body entry and back-edge/exit); errors on any other kont.
// local
func xaAirRtApplyKUnitLoop(kt any, k any, krem any, st any) any {
	if alEq(kt, alSym("k-while-enter")) {
		hdrB := nth(1, k)
		bodyB := nth(2, k)
		afterB := nth(3, k)
		mutSids := nth(4, k)
		afterParams := nth(5, k)
		afterSvals := nth(6, k)
		savedLoops := nth(7, k)
		body := nth(8, k)
		hasBrk := nth(9, k)
		loopRec := []any{hdrB, afterB, mutSids}
		st2 := xaAirRtOpenBlk(bodyB, nil, nil, xaAirRtStSetLoops(st, alCons(loopRec, savedLoops)))
		return xaAirRtStep(
			[]any{alSym("stmt"), alCons(alSym("progn"), body)},
			alCons([]any{
				alSym("k-while-body-end"),
				hdrB,
				afterB,
				mutSids,
				afterParams,
				afterSvals,
				savedLoops,
				hasBrk,
			}, krem),
			st2,
		)
	} else if alEq(kt, alSym("k-while-body-end")) {
		hdrB := nth(1, k)
		afterB := nth(2, k)
		mutSids := nth(3, k)
		afterParams := nth(4, k)
		afterSvals := nth(5, k)
		savedLoops := nth(6, k)
		hasBrk := nth(7, k)
		st0 := xaAirRtStSetLoops(st, savedLoops)
		st1 := func() any { if alTruthy(xaAirRtStOpenP(st0)) { return xaAirRtCloseWithJump(hdrB, xaAirRtSidsOps(mutSids, xaAirRtStSvals(st0), nil), st0) }; return st0 }()
		if alTruthy(hasBrk) {
			return xaAirRtApplyKUnit(
				krem,
				xaAirRtOpenBlk(afterB, afterParams, nil, xaAirRtStSetSvals(st1, afterSvals)),
			)
		} else {
			return xaAirRtApplyKUnit(krem, st1)
		}
	} else {
		panic("xa-air-rt: unexpected unit kont")
	}
}

// Resumes value-receiving continuations for argument evaluation, n-ary folds, short-circuit logic, set!, let, if, and while.
func xaAirRtApplyKVal(valPair any, kstk any, st any) any {
	k := alHead(kstk)
	krem := alTail(kstk)
	kt := alHead(k)
	op := alHead(valPair)
	ty := alTail(valPair)
	if alEq(kt, alSym("k-args")) {
		fnKind := nth(1, k)
		extra := nth(2, k)
		remExprs := nth(3, k)
		accPairs := alCons(valPair, nth(4, k))
		isStmt := nth(5, k)
		if pairp(remExprs) {
			return xaAirRtStep(
				[]any{alSym("expr"), alHead(remExprs)},
				alCons([]any{alSym("k-args"), fnKind, extra, alTail(remExprs), accPairs, isStmt}, krem),
				st,
			)
		} else {
			vals := reverse(accPairs)
			if alTruthy(isStmt) {
				return xaAirRtApplyKUnit(krem, xaAirRtFinishStmtCall(fnKind, extra, vals, st))
			} else {
				res := xaAirRtFinishExprCall(fnKind, extra, vals, st)
				return xaAirRtApplyKVal(alHead(res), krem, alTail(res))
			}
		}
	} else if alEq(kt, alSym("k-fold")) {
		airOp := nth(1, k)
		outTy := nth(2, k)
		remExprs := nth(3, k)
		prevPair := nth(4, k)
		res := func() any { if (prevPair == nil) { return alCons(valPair, st) }; return xaAirRtEmit1("fl_", outTy, airOp, []any{alHead(prevPair), op}, st) }()
		if pairp(remExprs) {
			return xaAirRtStep(
				[]any{alSym("expr"), alHead(remExprs)},
				alCons([]any{alSym("k-fold"), airOp, outTy, alTail(remExprs), alHead(res)}, krem),
				alTail(res),
			)
		} else {
			return xaAirRtApplyKVal(alHead(res), krem, alTail(res))
		}
	} else if alEq(kt, alSym("k-and-first")) {
		remExprs := nth(1, k)
		if (remExprs == nil) {
			return xaAirRtApplyKVal(valPair, krem, st)
		} else if alEqual(ty, "b1") {
			brt := xaAirRtFreshBlk("andt_", st)
			tb := alHead(brt)
			brj := xaAirRtFreshBlk("andj_", alTail(brt))
			jb := alHead(brj)
			__th_1 := brj
			__th_2 := alTail(__th_1)
			__th_3 := xaAirRtCloseBlk(
				xaAirMkTerm(
					"br",
					[]any{op, []any{alSym("blk-ref"), tb, nil}, []any{alSym("blk-ref"), jb, []any{op}}},
					nil,
					nil,
				),
				__th_2,
			)
			__th_4 := xaAirRtOpenBlk(tb, nil, nil, __th_3)
			return xaAirRtStep(
				[]any{alSym("expr"), alHead(remExprs)},
				alCons([]any{alSym("k-logic-rest"), alSym("and"), alTail(remExprs), jb}, krem),
				__th_4,
			)
		} else {
			return xaAirRtStep(
				[]any{alSym("expr"), alHead(remExprs)},
				alCons([]any{alSym("k-fold"), "l.and", ty, alTail(remExprs), valPair}, krem),
				st,
			)
		}
	} else {
		return xaAirRtApplyKValLogic(kt, k, krem, op, ty, valPair, st)
	}
}

// Resumes the short-circuit or and logic-chain value continuations of xa-air-rt-apply-k-val, plus set! stores.
// local
func xaAirRtApplyKValLogic(kt any, k any, krem any, op any, ty any, valPair any, st any) any {
	if alEq(kt, alSym("k-or-first")) {
		remExprs := nth(1, k)
		if (remExprs == nil) {
			return xaAirRtApplyKVal(valPair, krem, st)
		} else if alEqual(ty, "b1") {
			brf := xaAirRtFreshBlk("orf_", st)
			fb := alHead(brf)
			brj := xaAirRtFreshBlk("orj_", alTail(brf))
			jb := alHead(brj)
			__th_1 := brj
			__th_2 := alTail(__th_1)
			__th_3 := xaAirRtCloseBlk(
				xaAirMkTerm(
					"br",
					[]any{op, []any{alSym("blk-ref"), jb, []any{op}}, []any{alSym("blk-ref"), fb, nil}},
					nil,
					nil,
				),
				__th_2,
			)
			__th_4 := xaAirRtOpenBlk(fb, nil, nil, __th_3)
			return xaAirRtStep(
				[]any{alSym("expr"), alHead(remExprs)},
				alCons([]any{alSym("k-logic-rest"), alSym("or"), alTail(remExprs), jb}, krem),
				__th_4,
			)
		} else {
			return xaAirRtStep(
				[]any{alSym("expr"), alHead(remExprs)},
				alCons([]any{alSym("k-fold"), "l.or", ty, alTail(remExprs), valPair}, krem),
				st,
			)
		}
	} else if alEq(kt, alSym("k-logic-rest")) {
		lkind := nth(1, k)
		remExprs := nth(2, k)
		jb := nth(3, k)
		if (remExprs == nil) {
			vr := xaAirRtFreshVal("lg_", st)
			vn := alHead(vr)
			__th_1 := xaAirRtCloseWithJump(jb, []any{op}, alTail(vr))
			__th_2 := xaAirRtOpenBlk(jb, []any{[]any{vn, "b1", nil}}, nil, __th_1)
			return xaAirRtApplyKVal(alCons([]any{alSym("var"), vn}, "b1"), krem, __th_2)
		} else {
			brn := xaAirRtFreshBlk("lgn_", st)
			nb := alHead(brn)
			st1 := alTail(brn)
			tref := func() any { if alEq(lkind, alSym("and")) { return []any{alSym("blk-ref"), nb, nil} }; return []any{alSym("blk-ref"), jb, []any{op}} }()
			fref := func() any { if alEq(lkind, alSym("and")) { return []any{alSym("blk-ref"), jb, []any{op}} }; return []any{alSym("blk-ref"), nb, nil} }()
			__th_1 := st1
			__th_2 := xaAirRtCloseBlk(xaAirMkTerm("br", []any{op, tref, fref}, nil, nil), __th_1)
			__th_3 := xaAirRtOpenBlk(nb, nil, nil, __th_2)
			return xaAirRtStep(
				[]any{alSym("expr"), alHead(remExprs)},
				alCons([]any{alSym("k-logic-rest"), lkind, alTail(remExprs), jb}, krem),
				__th_3,
			)
		}
	} else if alEq(kt, alSym("k-set")) {
		nm := nth(1, k)
		h := xaSbGet(nm, xaAirRtStEnv(st))
		sid := func() any { if (h == nil) { return func() any { panic(alCat("xa-air-rt: set! unbound ", nm)) }() }; return alTail(h) }()
		st1 := xaAirRtStSetSvals(st, xaSbPut(sid, op, xaAirRtStSvals(st)))
		return xaAirRtApplyKUnit(krem, st1)
	} else {
		return xaAirRtApplyKValBind(kt, k, krem, op, ty, valPair, st)
	}
}

// Resumes the let-binding, branch-condition and if-expression value continuations of xa-air-rt-apply-k-val;
// errors on any other kont.
// local
func xaAirRtApplyKValBind(kt any, k any, krem any, op any, ty any, valPair any, st any) any {
	if alEq(kt, alSym("k-let-step")) {
		isSeq := nth(1, k)
		remBs := nth(2, k)
		doneBs := alCons([]any{nth(7, k), nth(8, k), op}, nth(3, k))
		body := nth(4, k)
		savedEnv := nth(5, k)
		savedAsids := nth(6, k)
		st1 := func() any { if alTruthy(isSeq) { return xaAirRtBindSlot(nth(7, k), nth(8, k), op, st) }; return st }()
		if pairp(remBs) {
			nb := alHead(remBs)
			nnm := xaAirIdentStr(nth(0, nb))
			nty := xaAirRtParseTy(nth(1, nb))
			return xaAirRtStep(
				[]any{alSym("expr"), nth(2, nb)},
				alCons([]any{alSym("k-let-step"), isSeq, alTail(remBs), doneBs, body, savedEnv, savedAsids, nnm, nty}, krem),
				st1,
			)
		} else {
			st2 := func() any { if alTruthy(isSeq) { return st1 }; return xaAirRtBindListSlots(reverse(doneBs), st1) }()
			return xaAirRtStep(
				[]any{alSym("stmt"), alCons(alSym("progn"), body)},
				alCons([]any{alSym("k-let-end"), savedEnv, savedAsids}, krem),
				st2,
			)
		}
	} else if alEq(kt, alSym("k-br-cond")) {
		tb := nth(1, k)
		targs := nth(2, k)
		fb := nth(3, k)
		fargs := nth(4, k)
		return xaAirRtApplyKUnit(
			krem,
			xaAirRtCloseBlk(
				xaAirMkTerm(
					"br",
					[]any{op, []any{alSym("blk-ref"), tb, targs}, []any{alSym("blk-ref"), fb, fargs}},
					nil,
					nil,
				),
				st,
			),
		)
	} else if alEq(kt, alSym("k-if-expr-then")) {
		elseE := nth(1, k)
		elseB := nth(2, k)
		preSids := nth(3, k)
		preVals := nth(4, k)
		thenEndB := xaAirRtStBname(st)
		thenEndVals := xaAirRtStSvals(st)
		st0 := xaAirRtCloseWithJump("__pending__", nil, st)
		st1 := xaAirRtOpenBlk(elseB, nil, nil, xaAirRtStSetSvals(st0, preVals))
		return xaAirRtStep(
			[]any{alSym("expr"), elseE},
			alCons([]any{alSym("k-if-expr-else"), preSids, preVals, thenEndB, thenEndVals, valPair}, krem),
			st1,
		)
	} else if alEq(kt, alSym("k-if-expr-else")) {
		preSids := nth(1, k)
		preVals := nth(2, k)
		thenEndB := nth(3, k)
		thenEndVals := nth(4, k)
		thenPair := nth(5, k)
		thenOp := alHead(thenPair)
		rty := alTail(thenPair)
		jr := xaAirRtFreshBlk("iej_", st)
		joinB := alHead(jr)
		st1 := alTail(jr)
		diffSids := xaAirRtDiffSidsLoop(preSids, thenEndVals, xaAirRtStSvals(st1), nil)
		thenArgs := alCons(thenOp, xaAirRtSidsOps(diffSids, thenEndVals, nil))
		elseArgs := alCons(op, xaAirRtSidsOps(diffSids, xaAirRtStSvals(st1), nil))
		st2 := xaAirRtCloseWithJump(joinB, elseArgs, st1)
		nfblks := xaAirRtPatchLastJump(xaAirRtStFblks(st2), thenEndB, joinB, thenArgs)
		st3 := xaAirRtStSetBlk(st2, nil, nil, nil, nil, nil, nfblks)
		vr := xaAirRtFreshVal("ie_", st3)
		rvn := alHead(vr)
		jpr := xaAirRtMkBlkParams(diffSids, "jep_", xaAirRtStStys(alTail(vr)), alTail(vr), nil, thenEndVals)
		jparams := alCons([]any{rvn, rty, nil}, nth(0, jpr))
		st4 := xaAirRtOpenBlk(joinB, jparams, nil, xaAirRtStSetSvals(nth(2, jpr), nth(1, jpr)))
		return xaAirRtApplyKVal(alCons([]any{alSym("var"), rvn}, rty), krem, st4)
	} else {
		panic("xa-air-rt: unexpected val kont")
	}
}

// Commits a batch of evaluated (name ty operand) bindings into the lexical environment (parallel let / let-mv).
func xaAirRtBindListSlots(items any, st any) any {
	if (items == nil) {
		return st
	} else {
		it := alHead(items)
		return xaAirRtBindListSlots(alTail(items), xaAirRtBindSlot(nth(0, it), nth(1, it), nth(2, it), st))
	}
}

// Evaluates an argument expression list left-to-right in CPS before finalizing a statement or expression call.
func xaAirRtEvalArgs(kind any, extra any, exprs any, isStmt any, kstk any, st any) any {
	if (exprs == nil) {
		if alTruthy(isStmt) {
			return xaAirRtApplyKUnit(kstk, xaAirRtFinishStmtCall(kind, extra, nil, st))
		} else {
			res := xaAirRtFinishExprCall(kind, extra, nil, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		}
	} else {
		return xaAirRtStep(
			[]any{alSym("expr"), alHead(exprs)},
			alCons([]any{alSym("k-args"), kind, extra, alTail(exprs), nil, isStmt}, kstk),
			st,
		)
	}
}

// Lowers one value-producing Alien-S v2 expression (literals, vars, TC/heap regs, ALU, loads, calls, if-expr) via CPS.
func xaAirRtStepExpr(form any, kstk any, st any) any {
	if f64p(form) {
		return xaAirRtApplyKVal(alCons([]any{alSym("imm-f"), alStr(form)}, "f64"), kstk, st)
	} else if numberp(form) {
		return xaAirRtApplyKVal(alCons([]any{alSym("imm-i"), form}, "i64"), kstk, st)
	} else if symbolp(form) {
		nm := alStr(form)
		res := xaAirRtEvalVar(nm, st)
		return xaAirRtApplyKVal(res, kstk, st)
	} else if stringp(form) {
		res := xaAirRtEmit1("cs_", "val", "h.const", []any{[]any{alSym("imm-str"), form}}, st)
		return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
	} else if (!(pairp(form) && alTruthy(xaAirProperListP(form)))) {
		panic("xa-air-rt: invalid expr")
	} else {
		hd := xaAirRtKwStr(alHead(form))
		if alEqual(hd, "nil") {
			res := xaAirRtEmit1("cn_", "val", "h.const", []any{[]any{alSym("imm-nil")}}, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "true") {
			res := xaAirRtEmit1("ct_", "val", "h.const", []any{[]any{alSym("imm-t")}}, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "f") {
			fr := xaAirParseOperandF(nth(1, form))
			if alTruthy(xaAirErrP(fr)) {
				panic(alTail(fr))
			} else {
				return xaAirRtApplyKVal(alCons(alTail(fr), "f64"), kstk, st)
			}
		} else if alEqual(hd, "arch-id") {
			aid := func() any { if alTruthy(xaAirRtInListP("aarch64", xaAirRtTargetChain(xaAirRtStTarget(st)))) { return 1 }; return 0 }()
			return xaAirRtApplyKVal(alCons([]any{alSym("imm-i"), aid}, "i64"), kstk, st)
		} else if alEqual(hd, "alloca") {
			sz := nth(1, form)
			if (numberp(sz) && (!f64p(sz))) {
				return xaAirRtEvalArgs(alSym("alloca"), nil, []any{sz}, nil, kstk, st)
			} else {
				panic("xa-air-rt: alloca size must be integer constant")
			}
		} else if alEqual(hd, "sym") {
			sn := xaAirRtLblStr(nth(1, form))
			res := xaAirRtEmit1("cs_", "val", "h.const", []any{[]any{alSym("imm-sym"), sn}}, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "data") {
			dn := xaAirRtLblStr(nth(1, form))
			res := xaAirRtEmit1("cd_", "val", "h.const", []any{[]any{alSym("imm-data"), dn}}, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "hp-get") {
			res := xaAirRtEmit1("hp_", "i64", "l.hp.get", nil, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "hl-get") {
			res := xaAirRtEmit1("hl_", "i64", "l.hl.get", nil, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "fp-get") {
			res := xaAirRtEmit1("fp_", "i64", "l.fp.get", nil, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "cycles") {
			res := xaAirRtEmit1("cy_", "i64", "l.cycles", nil, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "clo-self") {
			res := xaAirRtEmit1("cs_", "val", "l.clo.self", nil, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "sym-addr") {
			lbl := xaAirRtLblStr(nth(1, form))
			res := xaAirRtEmit1("sa_", "i64", "l.sym.addr", []any{[]any{alSym("imm-sym"), lbl}}, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else if alEqual(hd, "tc-load") {
			sname := xaAirRtKwStr(nth(1, form))
			sty := xaAirRtTcSlotTy(sname)
			res := xaAirRtEmit1(
				"tc_",
				sty,
				"l.tc.load",
				[]any{[]any{alSym("imm-type"), sty}, []any{alSym("imm-sym"), sname}},
				st,
			)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else {
			return xaAirRtStepExprAlu(hd, form, kstk, st)
		}
	}
}

// Lowers the conversion, unary, ALU, comparison, select and fma expression ops of xa-air-rt-step-expr.
// local
func xaAirRtStepExprAlu(hd any, form any, kstk any, st any) any {
	if (alEqual(hd, "val->i64") ||
		alEqual(hd, "i64->val") ||
		alEqual(hd, "ptr->i64") ||
		alEqual(hd, "i64->ptr") ||
		alEqual(hd, "fix-word") ||
		alEqual(hd, "neg") ||
		alEqual(hd, "not") ||
		alEqual(hd, "fsqrt") ||
		alEqual(hd, "ffloor") ||
		alEqual(hd, "fceil") ||
		alEqual(hd, "ftrunc") ||
		alEqual(hd, "i64->f64") ||
		alEqual(hd, "f64->i64") ||
		alEqual(hd, "f32->f64") ||
		alEqual(hd, "f64->f32") ||
		alEqual(hd, "popcnt") ||
		alEqual(hd, "popcnt-swar") ||
		alEqual(hd, "clz") ||
		alEqual(hd, "ctz") ||
		alEqual(hd, "bswap32") ||
		alEqual(hd, "bswap64")) {
		return xaAirRtEvalArgs(alSym("unop"), hd, []any{nth(1, form)}, nil, kstk, st)
	} else if alEqual(hd, "f64->bits") {
		return xaAirRtEvalArgs(
			alSym("ty-unop"),
			alCons("l.bitcast", "i64"),
			[]any{nth(1, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "bits->f64") {
		return xaAirRtEvalArgs(
			alSym("ty-unop"),
			alCons("l.bitcast", "f64"),
			[]any{nth(1, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "f32->bits") {
		return xaAirRtEvalArgs(
			alSym("ty-unop"),
			alCons("l.bitcast", "i32"),
			[]any{nth(1, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "bits->f32") {
		return xaAirRtEvalArgs(
			alSym("ty-unop"),
			alCons("l.bitcast", "f32"),
			[]any{nth(1, form)},
			nil,
			kstk,
			st,
		)
	} else if (alEqual(hd, "zext") || alEqual(hd, "sext") || alEqual(hd, "trunc")) {
		mty := xaAirRtParseTy(nth(1, form))
		aop := alCat("l.", hd)
		return xaAirRtEvalArgs(alSym("ty-unop"), alCons(aop, mty), []any{nth(2, form)}, nil, kstk, st)
	} else if (alEqual(hd, "-") && alEqual(xaListLen(form), 2)) {
		return xaAirRtEvalArgs(alSym("unop"), "neg", []any{nth(1, form)}, nil, kstk, st)
	} else if alEqual(hd, "and") {
		if (alTail(form) == nil) {
			res := xaAirRtEmit1("tr_", "b1", "l.eq", []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}}, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else {
			return xaAirRtStep(
				[]any{alSym("expr"), nth(1, form)},
				alCons([]any{alSym("k-and-first"), alTail(alTail(form))}, kstk),
				st,
			)
		}
	} else if alEqual(hd, "or") {
		if (alTail(form) == nil) {
			res := xaAirRtEmit1("fl_", "b1", "l.eq", []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}}, st)
			return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
		} else {
			return xaAirRtStep(
				[]any{alSym("expr"), nth(1, form)},
				alCons([]any{alSym("k-or-first"), alTail(alTail(form))}, kstk),
				st,
			)
		}
	} else if (!(xaAirRtBinAluOp(hd) == nil)) {
		aop := xaAirRtBinAluOp(hd)
		if (xaListLen(form) > 3) {
			return xaAirRtStep(
				[]any{alSym("expr"), nth(1, form)},
				alCons([]any{alSym("k-fold"), aop, "i64", alTail(alTail(form)), nil}, kstk),
				st,
			)
		} else {
			return xaAirRtEvalArgs(
				alSym("binop"),
				[]any{aop, "i64"},
				[]any{nth(1, form), nth(2, form)},
				nil,
				kstk,
				st,
			)
		}
	} else if (!(xaAirRtFbinOp(hd) == nil)) {
		fpair := xaAirRtFbinOp(hd)
		if (xaListLen(form) > 3) {
			return xaAirRtStep(
				[]any{alSym("expr"), nth(1, form)},
				alCons([]any{alSym("k-fold"), nth(0, fpair), nth(1, fpair), alTail(alTail(form)), nil}, kstk),
				st,
			)
		} else {
			return xaAirRtEvalArgs(alSym("binop"), fpair, []any{nth(1, form), nth(2, form)}, nil, kstk, st)
		}
	} else if (!(xaAirRtCmpOp(hd) == nil)) {
		return xaAirRtEvalArgs(
			alSym("binop"),
			[]any{xaAirRtCmpOp(hd), "b1"},
			[]any{nth(1, form), nth(2, form)},
			nil,
			kstk,
			st,
		)
	} else if (!(xaAirRtFcmpOp(hd) == nil)) {
		return xaAirRtEvalArgs(
			alSym("fcmp"),
			xaAirRtFcmpOp(hd),
			[]any{nth(1, form), nth(2, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "rotr32") {
		return xaAirRtEvalArgs(alSym("rotr32"), nil, []any{nth(1, form), nth(2, form)}, nil, kstk, st)
	} else if alEqual(hd, "mulh") {
		return xaAirRtEvalArgs(
			alSym("binop"),
			[]any{"l.mulh", "i64"},
			[]any{nth(1, form), nth(2, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "umulh") {
		return xaAirRtEvalArgs(
			alSym("binop"),
			[]any{"l.umulh", "i64"},
			[]any{nth(1, form), nth(2, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "ptr+") {
		return xaAirRtEvalArgs(alSym("ptr+"), nil, []any{nth(1, form), nth(2, form)}, nil, kstk, st)
	} else if alEqual(hd, "select") {
		if (alEqual(xaListLen(form), 4) &&
			alTruthy(xaAirRtB1ExprP(nth(1, form))) &&
			alTruthy(xaAirRtIntLitP(nth(2, form))) &&
			alTruthy(xaAirRtIntLitP(nth(3, form))) &&
			(nth(2, form) == 1) &&
			(nth(3, form) == 0)) {
			return xaAirRtEvalArgs(alSym("ty-unop"), alCons("l.zext", "i64"), []any{nth(1, form)}, nil, kstk, st)
		} else {
			return xaAirRtEvalArgs(
				alSym("select"),
				nil,
				[]any{nth(1, form), nth(2, form), nth(3, form)},
				nil,
				kstk,
				st,
			)
		}
	} else if alEqual(hd, "fma") {
		return xaAirRtEvalArgs(
			alSym("fma"),
			"f64",
			[]any{nth(1, form), nth(2, form), nth(3, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "f32-fma") {
		return xaAirRtEvalArgs(
			alSym("fma"),
			"f32",
			[]any{nth(1, form), nth(2, form), nth(3, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "fmsub") {
		return xaAirRtEvalArgs(
			alSym("fmsub"),
			"f64",
			[]any{nth(1, form), nth(2, form), nth(3, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "f32-fmsub") {
		return xaAirRtEvalArgs(
			alSym("fmsub"),
			"f32",
			[]any{nth(1, form), nth(2, form), nth(3, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "f16-widen") {
		return xaAirRtEvalArgs(alSym("f16"), alCons("l.f16.widen", "f32"), []any{nth(1, form)}, nil, kstk, st)
	} else if alEqual(hd, "f16-narrow") {
		return xaAirRtEvalArgs(alSym("f16"), alCons("l.f16.narrow", "i64"), []any{nth(1, form)}, nil, kstk, st)
	} else {
		return xaAirRtStepExprMem(hd, form, kstk, st)
	}
}

// Lowers the if-expression, slice, load, atomic, call and syscall expression ops of xa-air-rt-step-expr.
// local
func xaAirRtStepExprMem(hd any, form any, kstk any, st any) any {
	if alEqual(hd, "if") {
		ce := nth(1, form)
		te := nth(2, form)
		ee := nth(3, form)
		if (alTruthy(xaAirRtIntLitP(te)) &&
			alTruthy(xaAirRtIntLitP(ee)) &&
			(te == 1) &&
			(ee == 0) &&
			pairp(ce) &&
			alTruthy(xaAirProperListP(ce)) &&
			((!(xaAirRtCmpOp(xaAirRtKwStr(alHead(ce))) == nil)) ||
				(!(xaAirRtFcmpOp(xaAirRtKwStr(alHead(ce))) == nil)))) {
			return xaAirRtEvalArgs(alSym("ty-unop"), alCons("l.zext", "i64"), []any{ce}, nil, kstk, st)
		} else {
			preSids := xaAirRtStAsids(st)
			preVals := xaAirRtStSvals(st)
			brt := xaAirRtFreshBlk("iet_", st)
			thenB := alHead(brt)
			bre := xaAirRtFreshBlk("iee_", alTail(brt))
			elseB := alHead(bre)
			return xaAirRtStepCond(
				ce,
				thenB,
				nil,
				elseB,
				nil,
				alCons([]any{alSym("k-if-expr-enter"), te, ee, preSids, preVals, thenB, elseB}, kstk),
				alTail(bre),
			)
		}
	} else if alEqual(hd, "xa-s-byte-at") {
		return xaAirRtEvalArgs(
			alSym("s-byte-at"),
			xaAirRtKwStr(nth(1, form)),
			alTail(alTail(form)),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "xa-s-load-u64") {
		return xaAirRtEvalArgs(
			alSym("s-load-u64"),
			xaAirRtKwStr(nth(1, form)),
			alTail(alTail(form)),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "xa-s-load-w") {
		return xaAirRtEvalArgs(
			alSym("s-load-w"),
			[]any{nth(1, form), nth(2, form), xaAirRtKwStr(nth(3, form))},
			alTail(alTail(alTail(alTail(form)))),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "xa-s-mmio-load") {
		return xaAirRtEvalArgs(alSym("s-mmio-load"), nth(1, form), alTail(alTail(form)), nil, kstk, st)
	} else if alEqual(hd, "xa-s-atomic-load") {
		return xaAirRtEvalArgs(alSym("s-atomic-load"), nth(1, form), alTail(alTail(form)), nil, kstk, st)
	} else if alEqual(hd, "xa-s-atomic-cas") {
		return xaAirRtEvalArgs(alSym("s-atomic-cas"), nth(1, form), alTail(alTail(form)), nil, kstk, st)
	} else if alEqual(hd, "xa-s-atomic-xadd") {
		return xaAirRtEvalArgs(alSym("s-atomic-xadd"), nth(1, form), alTail(alTail(form)), nil, kstk, st)
	} else if (alEqual(hd, "xa-s-call-leaf") || alEqual(hd, "xa-s-call-leaf-sync")) {
		return xaAirRtEvalArgs(
			alSym("s-call-leaf"),
			alCons(xaAirRtLblStr(nth(1, form)), alEqual(hd, "xa-s-call-leaf-sync")),
			alTail(alTail(form)),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "load") {
		mty := xaAirRtParseTy(nth(1, form))
		fm := xaAirRtFoldMem(mty, nth(2, form), nth(3, form))
		if alEq(alHead(fm), alSym("loadx")) {
			return xaAirRtEvalArgs(
				alSym("loadx"),
				[]any{mty, nth(3, fm), nth(4, fm)},
				[]any{nth(1, fm), nth(2, fm)},
				nil,
				kstk,
				st,
			)
		} else {
			return xaAirRtEvalArgs(alSym("load"), mty, []any{nth(1, fm), nth(2, fm)}, nil, kstk, st)
		}
	} else if alEqual(hd, "load-acq") {
		mty := xaAirRtParseTy(nth(1, form))
		return xaAirRtEvalArgs(alSym("load-acq"), mty, []any{nth(2, form), nth(3, form)}, nil, kstk, st)
	} else if alEqual(hd, "load-vol") {
		mty := xaAirRtParseTy(nth(1, form))
		return xaAirRtEvalArgs(alSym("load-vol"), mty, []any{nth(2, form), nth(3, form)}, nil, kstk, st)
	} else if alEqual(hd, "isa") {
		kind := nth(1, form)
		hasSr := alEqual(kind, "a64-mrs")
		sr := func() any { if alTruthy(hasSr) { return nth(2, form) }; return nil }()
		aforms := func() any { if alTruthy(hasSr) { return alTail(alTail(alTail(form))) }; return alTail(alTail(form)) }()
		attrs := xaAirRtIsaAttrs(kind, sr, st)
		return xaAirRtEvalArgs(alSym("isa-expr"), attrs, aforms, nil, kstk, st)
	} else if alEqual(hd, "xadd") {
		mty := xaAirRtParseTy(nth(1, form))
		return xaAirRtEvalArgs(
			alSym("xadd"),
			mty,
			[]any{nth(2, form), nth(3, form), nth(4, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "xchg") {
		mty := xaAirRtParseTy(nth(1, form))
		return xaAirRtEvalArgs(
			alSym("xchg"),
			mty,
			[]any{nth(2, form), nth(3, form), nth(4, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "loadx") {
		mty := xaAirRtParseTy(nth(1, form))
		sc := nth(4, form)
		disp := nth(5, form)
		return xaAirRtEvalArgs(
			alSym("loadx"),
			[]any{mty, sc, disp},
			[]any{nth(2, form), nth(3, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "call") {
		return xaAirRtEvalArgs(
			alSym("call-expr"),
			xaAirRtLblStr(nth(1, form)),
			alTail(alTail(form)),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "call-clo") {
		return xaAirRtEvalArgs(alSym("call-clo-expr"), nil, alTail(form), nil, kstk, st)
	} else if alEqual(hd, "call-rt") {
		return xaAirRtEvalArgs(
			alSym("call-rt-expr"),
			xaAirRtLblStr(nth(1, form)),
			alTail(alTail(form)),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "call-ext") {
		return xaAirRtEvalArgs(
			alSym("call-ext-expr"),
			[]any{xaAirRtLblStr(nth(1, form)), nth(2, form), "i64"},
			alTail(alTail(alTail(form))),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "call-ext-raw") {
		return xaAirRtEvalArgs(
			alSym("call-ext-raw-expr"),
			[]any{xaAirRtLblStr(nth(1, form)), nth(2, form), "i64"},
			alTail(alTail(alTail(form))),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "call-ext-ty") {
		return xaAirRtEvalArgs(
			alSym("call-ext-expr"),
			[]any{xaAirRtLblStr(nth(2, form)), nth(3, form), xaAirRtParseTy(nth(1, form))},
			alTail(alTail(alTail(alTail(form)))),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "call-ext-raw-ty") {
		return xaAirRtEvalArgs(
			alSym("call-ext-raw-expr"),
			[]any{xaAirRtLblStr(nth(2, form)), nth(3, form), xaAirRtParseTy(nth(1, form))},
			alTail(alTail(alTail(alTail(form)))),
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "sys") {
		return xaAirRtEvalArgs(
			alSym("sys-expr"),
			xaAirRtLblStr(nth(1, form)),
			alTail(alTail(form)),
			nil,
			kstk,
			st,
		)
	} else {
		return xaAirRtStepExprSimd(hd, form, kstk, st)
	}
}

// Lowers the SIMD vector expression ops of xa-air-rt-step-expr; errors on any unsupported op.
// local
func xaAirRtStepExprSimd(hd any, form any, kstk any, st any) any {
	if alEqual(hd, "vload") {
		return xaAirRtEvalArgs(
			alSym("vload"),
			xaAirRtParseTy(nth(1, form)),
			[]any{nth(2, form), nth(3, form)},
			nil,
			kstk,
			st,
		)
	} else if (alEqual(hd, "vadd") ||
		alEqual(hd, "vmul") ||
		alEqual(hd, "veq") ||
		alEqual(hd, "vgt") ||
		alEqual(hd, "vor") ||
		alEqual(hd, "vxor")) {
		return xaAirRtEvalArgs(
			alSym("vbin"),
			func() any {
				if alEqual(hd, "vadd") {
					return "v.add"
				} else if alEqual(hd, "vmul") {
					return "v.mul"
				} else if alEqual(hd, "vor") {
					return "v.or"
				} else if alEqual(hd, "vxor") {
					return "v.xor"
				} else if alEqual(hd, "vgt") {
					return "v.cmpgt"
				} else {
					return "v.cmpeq"
				}
			}(),
			[]any{nth(1, form), nth(2, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "vfma") {
		return xaAirRtEvalArgs(
			alSym("vfma"),
			nil,
			[]any{nth(1, form), nth(2, form), nth(3, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "vbcast") {
		return xaAirRtEvalArgs(
			alSym("vbcast"),
			xaAirRtParseTy(nth(1, form)),
			[]any{nth(2, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "vzero") {
		vty := xaAirRtParseTy(nth(1, form))
		chk := func() any { if alTruthy(xaAirVVecTypeP(vty)) { return true }; return func() any { panic("xa-air-rt: vzero expects (vec ELEM LANES)") }() }()
		z := func() any { if alTruthy(xaAirVFloatTypeP(nth(1, vty))) { return []any{alSym("imm-f"), "0.0"} }; return []any{alSym("imm-i"), 0} }()
		res := xaAirRtEmit1("vz_", vty, "v.broadcast", []any{[]any{alSym("imm-type"), vty}, z}, st)
		return xaAirRtApplyKVal(alHead(res), kstk, alTail(res))
	} else if alEqual(hd, "vmask") {
		return xaAirRtEvalArgs(alSym("vmask"), nil, []any{nth(1, form)}, nil, kstk, st)
	} else if alEqual(hd, "vred") {
		rop := func() any { if symbolp(nth(1, form)) { return alStr(nth(1, form)) }; return "" }()
		if (!(xaListLen(form) == 3)) {
			panic("xa-air-rt: vred expects (vred OP v)")
		} else if (!(alEqual(rop, "add") ||
			alEqual(rop, "mul") ||
			alEqual(rop, "min") ||
			alEqual(rop, "max") ||
			alEqual(rop, "and") ||
			alEqual(rop, "or") ||
			alEqual(rop, "xor"))) {
			panic("xa-air-rt: vred op must be add, mul, min, max, and, or or xor")
		} else {
			return xaAirRtEvalArgs(alSym("vred"), rop, []any{nth(2, form)}, nil, kstk, st)
		}
	} else if alEqual(hd, "vwiden") {
		return xaAirRtEvalArgs(
			alSym("vwiden"),
			xaAirRtParseTy(nth(1, form)),
			[]any{nth(2, form)},
			nil,
			kstk,
			st,
		)
	} else if alEqual(hd, "vget") {
		k := nth(3, form)
		if (!(numberp(k) && (k >= 0) && (k < 64))) {
			panic("xa-air-rt: vget lane/half index must be a literal 0..63")
		} else {
			return xaAirRtEvalArgs(
				alSym("vget"),
				alCons(xaAirRtParseTy(nth(1, form)), k),
				[]any{nth(2, form)},
				nil,
				kstk,
				st,
			)
		}
	} else {
		panic(alCat("xa-air-rt: unsupported expr op ", func() any { if stringp(hd) { return hd }; return formatSexp(form) }()))
	}
}

// Lowers one Alien-S v2 statement (progn, let/let*/let-mv, set!, if/when/unless, while/break/continue, stores, ret/tailcall, impl).
func xaAirRtStepStmt(form any, kstk any, st any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)))) {
		panic("xa-air-rt: invalid stmt")
	} else {
		hd := xaAirRtKwStr(alHead(form))
		if alEqual(hd, "progn") {
			return xaAirRtApplyKUnit(alCons([]any{alSym("k-seq"), alTail(form)}, kstk), st)
		} else if (alEqual(hd, "let") || alEqual(hd, "let*")) {
			isSeq := alEqual(hd, "let*")
			bs := nth(1, form)
			body := alTail(alTail(form))
			savedEnv := xaAirRtStEnv(st)
			savedAsids := xaAirRtStAsids(st)
			if (bs == nil) {
				return xaAirRtStep([]any{alSym("stmt"), alCons(alSym("progn"), body)}, kstk, st)
			} else {
				b0 := alHead(bs)
				nm0 := xaAirIdentStr(nth(0, b0))
				ty0 := xaAirRtParseTy(nth(1, b0))
				return xaAirRtStep(
					[]any{alSym("expr"), nth(2, b0)},
					alCons([]any{alSym("k-let-step"), isSeq, alTail(bs), nil, body, savedEnv, savedAsids, nm0, ty0}, kstk),
					st,
				)
			}
		} else if alEqual(hd, "let-mv") {
			bs := xaAirRtParseMvBindings(nth(1, form), nil)
			expr := nth(2, form)
			body := alTail(alTail(alTail(form)))
			savedEnv := xaAirRtStEnv(st)
			savedAsids := xaAirRtStAsids(st)
			kstk1 := alCons([]any{alSym("k-seq"), body}, alCons([]any{alSym("k-let-end"), savedEnv, savedAsids}, kstk))
			ehd := func() any { if (pairp(expr) && alTruthy(xaAirProperListP(expr))) { return xaAirRtKwStr(alHead(expr)) }; return func() any { panic("xa-air-rt: let-mv expr must be a form") }() }()
			if alEqual(ehd, "add-ovf") {
				return xaAirRtEvalArgs(
					alSym("let-mv"),
					[]any{bs, "l.add.ovf", nil, nil},
					[]any{nth(1, expr), nth(2, expr)},
					true,
					kstk1,
					st,
				)
			} else if alEqual(ehd, "sub-ovf") {
				return xaAirRtEvalArgs(
					alSym("let-mv"),
					[]any{bs, "l.sub.ovf", nil, nil},
					[]any{nth(1, expr), nth(2, expr)},
					true,
					kstk1,
					st,
				)
			} else if alEqual(ehd, "mul-ovf") {
				return xaAirRtEvalArgs(
					alSym("let-mv"),
					[]any{bs, "l.mul.ovf", nil, nil},
					[]any{nth(1, expr), nth(2, expr)},
					true,
					kstk1,
					st,
				)
			} else if alEqual(ehd, "cas") {
				mty := xaAirRtParseTy(nth(1, expr))
				return xaAirRtEvalArgs(
					alSym("let-mv"),
					[]any{bs, "l.cas", mty, []any{[]any{"ord", "sc"}}},
					[]any{nth(2, expr), nth(3, expr), nth(4, expr), nth(5, expr)},
					true,
					kstk1,
					st,
				)
			} else if alEqual(ehd, "call") {
				return xaAirRtEvalArgs(
					alSym("let-mv-call"),
					[]any{bs, xaAirRtLblStr(nth(1, expr))},
					alTail(alTail(expr)),
					true,
					kstk1,
					st,
				)
			} else if alEqual(ehd, "call-clo") {
				return xaAirRtEvalArgs(alSym("let-mv-clo"), []any{bs}, alTail(expr), true, kstk1, st)
			} else if alEqual(ehd, "isa") {
				kind := nth(1, expr)
				attrs := xaAirRtIsaAttrs(kind, nil, st)
				return xaAirRtEvalArgs(
					alSym("let-mv"),
					[]any{bs, "l.isa", nil, attrs},
					alTail(alTail(expr)),
					true,
					kstk1,
					st,
				)
			} else {
				panic(alCat("xa-air-rt: unsupported let-mv expr ", func() any { if stringp(ehd) { return ehd }; return formatSexp(expr) }()))
			}
		} else if alEqual(hd, "set!") {
			nm := xaAirIdentStr(nth(1, form))
			return xaAirRtStep([]any{alSym("expr"), nth(2, form)}, alCons([]any{alSym("k-set"), nm}, kstk), st)
		} else if alEqual(hd, "if") {
			n := xaListLen(form)
			condE := nth(1, form)
			thenS := nth(2, form)
			hasElse := (n >= 4)
			elseS := func() any { if alTruthy(hasElse) { return nth(3, form) }; return nil }()
			preSids := xaAirRtStAsids(st)
			preVals := xaAirRtStSvals(st)
			brt := xaAirRtFreshBlk("ift_", st)
			thenB := alHead(brt)
			bre := xaAirRtFreshBlk("ife_", alTail(brt))
			elseB := alHead(bre)
			return xaAirRtStepCond(
				condE,
				thenB,
				nil,
				elseB,
				nil,
				alCons([]any{alSym("k-if-enter"), thenS, elseS, hasElse, preSids, preVals, thenB, elseB}, kstk),
				alTail(bre),
			)
		} else if alEqual(hd, "when") {
			return xaAirRtStepStmt(
				[]any{alSym("if"), nth(1, form), alCons(alSym("progn"), alTail(alTail(form)))},
				kstk,
				st,
			)
		} else if alEqual(hd, "unless") {
			return xaAirRtStepStmt(
				[]any{
					alSym("if"),
					[]any{alSym("not"), nth(1, form)},
					alCons(alSym("progn"), alTail(alTail(form))),
				},
				kstk,
				st,
			)
		} else {
			return xaAirRtStepStmtCtl(hd, form, kstk, st)
		}
	}
}

// Lowers the while/break/continue, ret, call and tailcall statements of xa-air-rt-step-stmt.
// local
func xaAirRtStepStmtCtl(hd any, form any, kstk any, st any) any {
	if alEqual(hd, "while") {
		condE := nth(1, form)
		body := alTail(alTail(form))
		env := xaAirRtStEnv(st)
		mutSids := xaAirRtScanMutLoop(xaAirRtPushForms(body, env, nil), nil, nil)
		preVals := xaAirRtStSvals(st)
		stys := xaAirRtStStys(st)
		initArgs := xaAirRtSidsOps(mutSids, preVals, nil)
		isInf := xaAirRtConstTrueP(condE)
		hasBrk := func() any { if alTruthy(isInf) { return xaAirRtScanBreakLoop(body, xaAirRtStTarget(st)) }; return true }()
		brh := xaAirRtFreshBlk("wh_", st)
		hdrB := alHead(brh)
		brb := func() any { if alTruthy(isInf) { return alCons(hdrB, alTail(brh)) }; return xaAirRtFreshBlk("wb_", alTail(brh)) }()
		bodyB := alHead(brb)
		bra := xaAirRtFreshBlk("wa_", alTail(brb))
		afterB := alHead(bra)
		st1 := xaAirRtCloseWithJump(hdrB, initArgs, alTail(bra))
		hpr := xaAirRtMkBlkParams(mutSids, "whp_", stys, st1, nil, preVals)
		hdrParams := nth(0, hpr)
		hdrSvals := nth(1, hpr)
		hdrOps := xaAirRtSidsOps(mutSids, hdrSvals, nil)
		apr := xaAirRtMkBlkParams(mutSids, "wap_", stys, nth(2, hpr), nil, preVals)
		afterParams := nth(0, apr)
		afterSvals := nth(1, apr)
		st2 := xaAirRtOpenBlk(hdrB, hdrParams, []any{"loop-header"}, xaAirRtStSetSvals(nth(2, apr), hdrSvals))
		savedLoops := xaAirRtStLoops(st2)
		if alTruthy(isInf) {
			loopRec := []any{hdrB, afterB, mutSids}
			st3 := xaAirRtStSetLoops(st2, alCons(loopRec, savedLoops))
			return xaAirRtStep(
				[]any{alSym("stmt"), alCons(alSym("progn"), body)},
				alCons([]any{
					alSym("k-while-body-end"),
					hdrB,
					afterB,
					mutSids,
					afterParams,
					afterSvals,
					savedLoops,
					hasBrk,
				}, kstk),
				st3,
			)
		} else {
			return xaAirRtStepCond(
				condE,
				bodyB,
				nil,
				afterB,
				hdrOps,
				alCons([]any{
					alSym("k-while-enter"),
					hdrB,
					bodyB,
					afterB,
					mutSids,
					afterParams,
					afterSvals,
					savedLoops,
					body,
					true,
				}, kstk),
				st2,
			)
		}
	} else if alEqual(hd, "break") {
		loops := xaAirRtStLoops(st)
		if (loops == nil) {
			panic("xa-air-rt: break outside while")
		} else {
			lp := alHead(loops)
			afterB := nth(1, lp)
			mutSids := nth(2, lp)
			args := xaAirRtSidsOps(mutSids, xaAirRtStSvals(st), nil)
			return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(afterB, args, st))
		}
	} else if alEqual(hd, "continue") {
		loops := xaAirRtStLoops(st)
		if (loops == nil) {
			panic("xa-air-rt: continue outside while")
		} else {
			lp := alHead(loops)
			hdrB := nth(0, lp)
			mutSids := nth(2, lp)
			args := xaAirRtSidsOps(mutSids, xaAirRtStSvals(st), nil)
			return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(hdrB, args, st))
		}
	} else if alEqual(hd, "ret") {
		return xaAirRtEvalArgs(alSym("ret"), nil, alTail(form), true, kstk, st)
	} else if (alEqual(hd, "call") || alEqual(hd, "call-void")) {
		return xaAirRtEvalArgs(
			alSym("call-void"),
			xaAirRtLblStr(nth(1, form)),
			alTail(alTail(form)),
			true,
			kstk,
			st,
		)
	} else if (alEqual(hd, "call-ext") || alEqual(hd, "call-ext-void")) {
		return xaAirRtEvalArgs(
			alSym("call-ext-void"),
			[]any{xaAirRtLblStr(nth(1, form)), nth(2, form)},
			alTail(alTail(alTail(form))),
			true,
			kstk,
			st,
		)
	} else if (alEqual(hd, "call-ext-raw") || alEqual(hd, "call-ext-raw-void")) {
		return xaAirRtEvalArgs(
			alSym("call-ext-raw-void"),
			[]any{xaAirRtLblStr(nth(1, form)), nth(2, form)},
			alTail(alTail(alTail(form))),
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "call-clo") {
		return xaAirRtEvalArgs(alSym("call-clo-void"), nil, alTail(form), true, kstk, st)
	} else if alEqual(hd, "tailcall") {
		return xaAirRtEvalArgs(
			alSym("tailcall"),
			xaAirRtLblStr(nth(1, form)),
			alTail(alTail(form)),
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "tailcall-clo") {
		return xaAirRtEvalArgs(alSym("tailcall-clo"), nil, alTail(form), true, kstk, st)
	} else if alEqual(hd, "xa-s-byte-put") {
		return xaAirRtEvalArgs(
			alSym("s-byte-put"),
			xaAirRtKwStr(nth(1, form)),
			alTail(alTail(form)),
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "xa-s-put-w") {
		return xaAirRtEvalArgs(
			alSym("s-put-w"),
			[]any{nth(1, form), nth(2, form), xaAirRtKwStr(nth(3, form))},
			alTail(alTail(alTail(alTail(form)))),
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "xa-s-mmio-put") {
		return xaAirRtEvalArgs(alSym("s-mmio-put"), nth(1, form), alTail(alTail(form)), true, kstk, st)
	} else if alEqual(hd, "xa-s-atomic-store") {
		return xaAirRtEvalArgs(alSym("s-atomic-store"), nth(1, form), alTail(alTail(form)), true, kstk, st)
	} else if alEqual(hd, "xa-s-atomic-cas") {
		return xaAirRtEvalArgs(alSym("s-atomic-cas-void"), nth(1, form), alTail(alTail(form)), true, kstk, st)
	} else if alEqual(hd, "xa-s-atomic-xadd") {
		return xaAirRtEvalArgs(alSym("s-atomic-xadd-void"), nth(1, form), alTail(alTail(form)), true, kstk, st)
	} else {
		return xaAirRtStepStmtMem(hd, form, kstk, st)
	}
}

// Lowers the store, atomic, fence, memory, syscall, trap, impl and SIMD statements of xa-air-rt-step-stmt;
// errors on any unsupported op.
// local
func xaAirRtStepStmtMem(hd any, form any, kstk any, st any) any {
	if alEqual(hd, "store") {
		mty := xaAirRtParseTy(nth(1, form))
		fm := xaAirRtFoldMem(mty, nth(2, form), nth(3, form))
		if alEq(alHead(fm), alSym("loadx")) {
			return xaAirRtEvalArgs(
				alSym("storex"),
				[]any{mty, nth(3, fm), nth(4, fm)},
				[]any{nth(1, fm), nth(2, fm), nth(4, form)},
				true,
				kstk,
				st,
			)
		} else {
			return xaAirRtEvalArgs(
				alSym("store"),
				mty,
				[]any{nth(1, fm), nth(2, fm), nth(4, form)},
				true,
				kstk,
				st,
			)
		}
	} else if alEqual(hd, "store-rel") {
		mty := xaAirRtParseTy(nth(1, form))
		return xaAirRtEvalArgs(
			alSym("store-rel"),
			mty,
			[]any{nth(2, form), nth(3, form), nth(4, form)},
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "xadd") {
		mty := xaAirRtParseTy(nth(1, form))
		return xaAirRtEvalArgs(
			alSym("xadd-void"),
			mty,
			[]any{nth(2, form), nth(3, form), nth(4, form)},
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "xchg") {
		mty := xaAirRtParseTy(nth(1, form))
		return xaAirRtEvalArgs(
			alSym("xchg-void"),
			mty,
			[]any{nth(2, form), nth(3, form), nth(4, form)},
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "fence") {
		ord := func() any { if pairp(alTail(form)) { return xaAirRtKwStr(nth(1, form)) }; return "sc" }()
		return xaAirRtApplyKUnit(kstk, xaAirRtEmit0Attrs("l.fence", nil, []any{[]any{"ord", ord}}, st))
	} else if alEqual(hd, "spin-hint") {
		return xaAirRtApplyKUnit(kstk, xaAirRtEmit0("l.spin-hint", nil, st))
	} else if alEqual(hd, "isa-void") {
		kind := nth(1, form)
		hasSr := alEqual(kind, "a64-msr")
		sr := func() any { if alTruthy(hasSr) { return nth(2, form) }; return nil }()
		aforms := func() any { if alTruthy(hasSr) { return alTail(alTail(alTail(form))) }; return alTail(alTail(form)) }()
		attrs := xaAirRtIsaAttrs(kind, sr, st)
		return xaAirRtEvalArgs(alSym("isa-void"), attrs, aforms, true, kstk, st)
	} else if alEqual(hd, "storex") {
		mty := xaAirRtParseTy(nth(1, form))
		sc := nth(4, form)
		disp := nth(5, form)
		return xaAirRtEvalArgs(
			alSym("storex"),
			[]any{mty, sc, disp},
			[]any{nth(2, form), nth(3, form), nth(6, form)},
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "tc-store") {
		return xaAirRtEvalArgs(
			alSym("tc-store"),
			xaAirRtKwStr(nth(1, form)),
			alTail(alTail(form)),
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "hp-set") {
		return xaAirRtEvalArgs(alSym("hp-set"), nil, []any{nth(1, form)}, true, kstk, st)
	} else if alEqual(hd, "hl-set") {
		return xaAirRtEvalArgs(alSym("hl-set"), nil, []any{nth(1, form)}, true, kstk, st)
	} else if alEqual(hd, "memcpy") {
		return xaAirRtEvalArgs(
			alSym("memcpy"),
			nil,
			[]any{nth(1, form), nth(2, form), nth(3, form)},
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "memset") {
		return xaAirRtEvalArgs(
			alSym("memset"),
			nil,
			[]any{nth(1, form), nth(2, form), nth(3, form)},
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "icache-flush") {
		return xaAirRtEvalArgs(alSym("icache-flush"), nil, []any{nth(1, form), nth(2, form)}, true, kstk, st)
	} else if alEqual(hd, "sys-void") {
		return xaAirRtEvalArgs(
			alSym("sys-void"),
			xaAirRtLblStr(nth(1, form)),
			alTail(alTail(form)),
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "trap") {
		tk := xaAirRtKwStr(nth(1, form))
		return xaAirRtApplyKUnit(
			kstk,
			xaAirRtCloseBlk(xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), tk}}, nil, nil), st),
		)
	} else if alEqual(hd, "impl") {
		branch := xaAirRtPickImpl(alTail(form), xaAirRtStTarget(st))
		if (branch == nil) {
			return xaAirRtApplyKUnit(kstk, st)
		} else {
			return xaAirRtStep([]any{alSym("stmt"), alCons(alSym("progn"), branch)}, kstk, st)
		}
	} else if alEqual(hd, "vstore") {
		return xaAirRtEvalArgs(
			alSym("vstore"),
			xaAirRtParseTy(nth(1, form)),
			[]any{nth(2, form), nth(3, form), nth(4, form)},
			true,
			kstk,
			st,
		)
	} else if alEqual(hd, "vzeroupper") {
		return xaAirRtApplyKUnit(kstk, xaAirRtEmit0("v.zeroupper", nil, st))
	} else {
		panic(alCat("xa-air-rt: unsupported stmt op ", hd))
	}
}

// Reserves routine parameter names in the used-name map and binds their initial SSA slots before lowering the body.
func xaAirRtSeedParams(params any, st any) any {
	if (params == nil) {
		return st
	} else {
		p := alHead(params)
		nm := nth(0, p)
		ty := nth(1, p)
		__th_1 := st
		__th_2 := xaAirRtStUsed(__th_1)
		__th_3 := xaSbPut(nm, true, __th_2)
		__th_4 := xaAirRtStSetIds(st, xaAirRtStVid(st), xaAirRtStBid(st), __th_3)
		__th_5 := xaAirRtBindSlot(nm, ty, []any{alSym("var"), nm}, __th_4)
		return xaAirRtSeedParams(alTail(params), __th_5)
	}
}

// Lowers one Alien-S v2 (routine ...) form into a verified AIR-L function record using the module signature map.
func xaAirRtLowerRoutineSigs(form any, target any, sigMap any) any {
	hdr := xaAirRtParseRoutineHdr(form)
	fname := nth(0, hdr)
	params := nth(1, hdr)
	rets := nth(2, hdr)
	attrs := nth(3, hdr)
	body := nth(4, hdr)
	st0 := xaAirRtSeedParams(params, xaAirRtMkSt(target, sigMap, rets))
	st1 := xaAirRtOpenBlk("entry", params, nil, st0)
	st2 := xaAirRtStep([]any{alSym("stmt"), alCons(alSym("progn"), body)}, nil, st1)
	st3 := func() any { if alTruthy(xaAirRtStOpenP(st2)) { return func() any { if (rets == nil) { return xaAirRtCloseBlk(xaAirMkTerm("ret", nil, nil, nil), st2) }; return func() any { panic(alCat("xa-air-rt: missing ret in non-void routine ", fname)) }() }() }; return st2 }()
	rawBlks := reverse(xaAirRtStFblks(st3))
	bi := xaAirLBuildBlksLoop(rawBlks, 0, nil, nil, nil, map[any]any{}, nil, 0, map[any]any{})
	return xaAirMkFn(
		fname,
		params,
		rets,
		0,
		0,
		xaAirListToVec(nth(0, bi)),
		nth(1, bi),
		nth(2, bi),
		nth(3, bi),
		attrs,
	)
}

// Standalone entry point lowering a single Alien-S v2 routine with default trampoline signatures.
func xaAirRtLowerRoutine(form any, target any) any {
	hdr := xaAirRtParseRoutineHdr(form)
	sigs := xaSbPut(nth(0, hdr), nth(2, hdr), xaAirRtDefaultSigs())
	return xaAirRtLowerRoutineSigs(form, target, sigs)
}

// Partitions module forms into parsed static (data ...) records and raw (routine ...) forms.
func xaAirRtSplitModItems(forms any, dataRev any, rformsRev any) any {
	if (forms == nil) {
		return alCons(reverse(dataRev), reverse(rformsRev))
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "data")) {
			dr := xaAirParseData(f)
			if alTruthy(xaAirErrP(dr)) {
				panic(alTail(dr))
			} else {
				return xaAirRtSplitModItems(alTail(forms), alCons(alTail(dr), dataRev), rformsRev)
			}
		} else if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			return xaAirRtSplitModItems(alTail(forms), dataRev, alCons(f, rformsRev))
		} else {
			panic("xa-air-rt: unknown module form")
		}
	}
}

// Tail-recursively lowers a list of Alien-S v2 routine forms into AIR-L functions.
func xaAirRtLowerRoutinesSeq(rforms any, target any, sigs any, acc any) any {
	if (rforms == nil) {
		return reverse(acc)
	} else {
		fn := xaAirRtLowerRoutineSigs(alHead(rforms), target, sigs)
		return xaAirRtLowerRoutinesSeq(alTail(rforms), target, sigs, alCons(fn, acc))
	}
}

// Lowers a list of Alien-S v2 routines under shared module signatures.
func xaAirRtLowerRoutines(rforms any, target any, sigs any) any {
	return xaAirRtLowerRoutinesSeq(rforms, target, sigs, nil)
}

// Splits and lowers a module's static data and routines into a (data . funcs) pair.
func xaAirRtLowerModItems(forms any, target any, sigs any, dataRev any, fnsRev any) any {
	dr := xaAirRtSplitModItems(forms, dataRev, nil)
	data := alHead(dr)
	fns := xaAirRtLowerRoutines(alTail(dr), target, sigs)
	return alCons(data, func() any { if (fnsRev == nil) { return fns }; return xaAppendFast(reverse(fnsRev), fns) }())
}

// Lowers an Alien-S v2 module into a privileged AIR-L module, optionally running fixed-point effect inference.
func xaAirRtLowerModOpts(name any, forms any, target any, fixEffP any) any {
	mn := xaAirRtLblStr(name)
	sigs := xaAirRtScanModSigs(forms, xaAirRtDefaultSigs())
	df := xaAirRtLowerModItems(forms, target, sigs, nil, nil)
	fns := func() any { if alTruthy(fixEffP) { return xaAirLFixEffectsOpts(alTail(df), true) }; return alTail(df) }()
	return xaAirMkMod(mn, alHead(df), fns, []any{"privileged"})
}

// Public entry lowering an Alien-S v2 module with full effect inference enabled.
func xaAirRtLowerMod(name any, forms any, target any) any {
	return xaAirRtLowerModOpts(name, forms, target, true)
}

// Extracts the string name of a raw (routine ...) form, or nil for non-routine forms.
func xaAirRtRoutineName(f any) any {
	if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine") && pairp(alTail(f))) {
		return xaAirRtLblStr(nth(1, f))
	} else {
		return nil
	}
}

// Indexes an override routine list by routine name so later waves replace M4a core stubs in place.
func xaAirRtBuildOvMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		f := alHead(xs)
		nm := xaAirRtRoutineName(f)
		if stringp(nm) {
			return xaAirRtBuildOvMap(alTail(xs), xaSbPut(nm, f, m))
		} else {
			return xaAirRtBuildOvMap(alTail(xs), m)
		}
	}
}

// Replaces matching base routines with their override definitions while preserving base declaration order.
func xaAirRtMergeBaseLoop(base any, ovMap any, seen any, acc any) any {
	if (base == nil) {
		return alCons(seen, acc)
	} else {
		f := alHead(base)
		nm := xaAirRtRoutineName(f)
		h := func() any { if stringp(nm) { return xaSbGet(nm, ovMap) }; return nil }()
		if (!(h == nil)) {
			return xaAirRtMergeBaseLoop(alTail(base), ovMap, xaSbPut(nm, true, seen), alCons(alTail(h), acc))
		} else {
			return xaAirRtMergeBaseLoop(alTail(base), ovMap, seen, alCons(f, acc))
		}
	}
}

// Appends newly introduced override routines that did not replace an existing base routine.
func xaAirRtMergeOvLoop(ovs any, ovMap any, seen any, acc any) any {
	if (ovs == nil) {
		return reverse(acc)
	} else {
		f := alHead(ovs)
		nm := xaAirRtRoutineName(f)
		if (!stringp(nm)) {
			return xaAirRtMergeOvLoop(alTail(ovs), ovMap, seen, alCons(f, acc))
		} else if (!(xaSbGet(nm, seen) == nil)) {
			return xaAirRtMergeOvLoop(alTail(ovs), ovMap, seen, acc)
		} else {
			h := xaSbGet(nm, ovMap)
			return xaAirRtMergeOvLoop(
				alTail(ovs),
				ovMap,
				xaSbPut(nm, true, seen),
				alCons(func() any { if (h == nil) { return f }; return alTail(h) }(), acc),
			)
		}
	}
}

// Merges two routine lists by name so later runtime waves cleanly override earlier core stubs.
func xaAirRtMergeRoutines(baseRoutines any, overrideRoutines any) any {
	if (overrideRoutines == nil) {
		return baseRoutines
	} else {
		ovMap := xaAirRtBuildOvMap(overrideRoutines, map[any]any{})
		r0 := xaAirRtMergeBaseLoop(baseRoutines, ovMap, map[any]any{}, nil)
		return xaAirRtMergeOvLoop(overrideRoutines, ovMap, alHead(r0), alTail(r0))
	}
}

// Merges raw routine layers, keeping the pairwise semantics for an explicitly supplied base list.
func xaAirRtMergeRoutineGroups(routineLists any, acc any) any {
	if (routineLists == nil) {
		return acc
	} else if (acc == nil) {
		return xaAirRtMergeRoutineGroupsIndexed(routineLists)
	} else {
		return xaAirRtMergeRoutineGroups(alTail(routineLists), xaAirRtMergeRoutines(acc, alHead(routineLists)))
	}
}

// Flattens nested lists of static (data ...) forms from all runtime waves into a single list.
func xaAirRtFlattenData(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if (x == nil) {
			return xaAirRtFlattenData(alTail(xs), acc)
		} else if (pairp(x) && alEqual(xaAirRtKwStr(alHead(x)), "data")) {
			return xaAirRtFlattenData(alTail(xs), alCons(x, acc))
		} else if pairp(x) {
			return xaAirRtFlattenData(alTail(xs), xaRevPrepend(x, acc))
		} else {
			panic("xa-air-rt: invalid data-list item")
		}
	}
}

// Flattens wave data, merges layered routine groups by name, and lowers them as one privileged AIR-L module.
func xaAirRtLowerModGroups(modName any, target any, dataList any, routineLists any) any {
	dlist := xaAirRtFlattenData(dataList, nil)
	routines := xaAirRtMergeRoutineGroups(routineLists, nil)
	forms := xaAppendFast(dlist, routines)
	return xaAirRtLowerMod(modName, forms, target)
}

