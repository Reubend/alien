// [Alien pure view (go) | 61 fns, 0 structs | 3 effectful]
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

// Re-run the post-emission IR checker across every compiled function in a selftest module.
func xaBeX64CheckAllFnsIr(fnIrs any, fns any) any {
	if (fnIrs == nil) {
		return true
	} else {
		f := alHead(fns)
		counted := alAnd((!(xaAirFnAttrs(f) == nil)), func() any { return nil })
		noguardP := xaAirVHasAttrP(xaAirFnAttrs(f), "noguard")
		ir := alHead(fnIrs)
		hasPushI := xaBeX64IrHasPushiP(ir)
		c := xaBeX64CheckIrOpts(ir, hasPushI, 0, noguardP)
		if alTruthy(alHead(c)) {
			return xaBeX64CheckAllFnsIr(alTail(fnIrs), alTail(fns))
		} else {
			return nil
		}
	}
}

// Selftest helper: check whether an IR list emits a counted-frame `push imm` (opcode 20).
func xaBeX64IrHasPushiP(ir any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == 20)) {
		return true
	} else {
		return xaBeX64IrHasPushiP(alTail(ir))
	}
}

// Selftest helper: check whether an IR list contains any instruction with the given opcode number.
func xaBeX64IrHasOpP(ir any, op any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == op)) {
		return true
	} else {
		return xaBeX64IrHasOpP(alTail(ir), op)
	}
}

// Selftest helper: check whether an IR list contains an instruction matching an exact tuple.
func xaBeX64IrHasExactOpP(ir any, pat any) any {
	if (ir == nil) {
		return nil
	} else if alEqual(alHead(ir), pat) {
		return true
	} else {
		return xaBeX64IrHasExactOpP(alTail(ir), pat)
	}
}

// Selftest helper: return the 0-based index of the first IR instruction matching `pat`, or -1 if absent.
func xaBeX64IrIndexExact(ir any, pat any, idx any) any {
	if (ir == nil) {
		return -1
	} else if alEqual(alHead(ir), pat) {
		return idx
	} else {
		return xaBeX64IrIndexExact(alTail(ir), pat, alWrap((idx + 1)))
	}
}

// Selftest helper: verify that an IR list copies closure-self out of entry register r10 (id 10).
func xaBeX64IrHasR10CopyP(ir any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		alTruthy(func() any {
			ins := alHead(ir)
			return (((alHead(ins) == 1) && (nth(2, ins) == 10)) || ((alHead(ins) == 3) && (nth(3, ins) == 10)))
		}())) {
		return true
	} else {
		return xaBeX64IrHasR10CopyP(alTail(ir))
	}
}

// Selftest helper: check whether an IR list references a given RIP-relative symbol label.
func xaBeX64IrHasLblRefP(ir any, lbl any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		alTruthy(func() any {
			ins := alHead(ir)
			return ((((alHead(ins) == 16) || (alHead(ins) == 15)) && alEqual(nth(2, ins), lbl)) ||
				((alHead(ins) == 17) && alEqual(nth(1, ins), lbl)))
		}())) {
		return true
	} else {
		return xaBeX64IrHasLblRefP(alTail(ir), lbl)
	}
}

// Selftest helper: check whether an IR list defines a given assembly label (opcode 0).
func xaBeX64IrHasLblDefP(ir any, lbl any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == 0) && alEqual(nth(1, alHead(ir)), lbl)) {
		return true
	} else {
		return xaBeX64IrHasLblDefP(alTail(ir), lbl)
	}
}

// Selftest helper: check whether an IR list moves from or into a specific GPR id (e.g. hp=r12, hl=r13).
// Selftest helper: check whether an IR list references a specific GPR id in a mov/load/store/lea/alu op.
func xaBeX64IrHasMovRegP(ir any, reg any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		alTruthy(func() any {
			ins := alHead(ir)
			op := alHead(ins)
			return (((op == 1) && ((nth(1, ins) == reg) || (nth(2, ins) == reg))) ||
				((op == 2) && ((nth(1, ins) == reg) || (nth(2, ins) == reg))) ||
				((op == 3) && (nth(3, ins) == reg)) ||
				((op == 14) && (nth(2, ins) == reg)) ||
				((op == 148) && ((nth(2, ins) == reg) || (nth(3, ins) == reg))) ||
				(((op == 23) || (op == 24)) && ((nth(1, ins) == reg) || (nth(2, ins) == reg))))
		}())) {
		return true
	} else {
		return xaBeX64IrHasMovRegP(alTail(ir), reg)
	}
}

// Selftest helper: check whether an IR list reads a specific GPR id as a move/store source.
func xaBeX64IrHasSrcRegP(ir any, reg any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		alTruthy(func() any {
			ins := alHead(ir)
			op := alHead(ins)
			return (((op == 1) && (nth(2, ins) == reg)) || ((op == 3) && (nth(3, ins) == reg)))
		}())) {
		return true
	} else {
		return xaBeX64IrHasSrcRegP(alTail(ir), reg)
	}
}

// Selftest helper: count occurrences of a specific numeric opcode in an IR list.
func xaBeX64IrCountOp(ir any, op any, acc any) any {
	if (ir == nil) {
		return acc
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == op)) {
		return xaBeX64IrCountOp(alTail(ir), op, alWrap((acc + 1)))
	} else {
		return xaBeX64IrCountOp(alTail(ir), op, acc)
	}
}

// Verify tailcall frame-retention and safepoint invariants across fixture functions for x64 or a64.
func xaBeX64TailFrameTestLoop(fns any, target any, a64P any, fastP any) any {
	if (fns == nil) {
		return true
	} else {
		f := alHead(fns)
		name := xaAirFnName(f)
		retains := (alEqual(name, "closure_zero") ||
			alEqual(name, "variadic_zero") ||
			alEqual(name, "variadic_one"))
		counted := alOr(retains, func() any { return alEqual(name, "normal_call") })
		pr := func() any { if alTruthy(a64P) { return xaBeA64BuildMir(f, target) }; return xaBeX64BuildMir(f, target) }()
		mfn := nth(0, pr)
		minsts := xaAirRaMblkMinsts(alVecRef(xaAirRaMfnBlks(mfn), 0))
		flags := xaAirRaMinstFlags(alVecRef(minsts, alWrap((alLen(minsts) - 1))))
		ra := func() any { if alTruthy(fastP) { return xaAirRaAllocateFast(mfn, target) }; return xaAirRaAllocate(mfn, target) }()
		fr := func() any { if alTruthy(a64P) { return xaBeA64BuildFrame(f, mfn, ra, nth(2, pr)) }; return xaBeX64BuildFrame(f, mfn, ra, nth(2, pr)) }()
		frCounted := func() any { if alTruthy(a64P) { return xaBeA64FrCountedP(fr) }; return xaBeX64FrCountedP(fr) }()
		stage := func() any { if alTruthy(a64P) { return xaBeA64FrMaxStage(fr) }; return xaBeX64FrMaxStage(fr) }()
		rawRoots := func() any { if alTruthy(a64P) { return xaBeA64FrSavedRawOffs(fr) }; return xaBeX64FrSavedRawOffs(fr) }()
		if (alEqual((!(xaAirRaMfnHasSafepoint(mfn) == nil)), counted) &&
			alEqual((!(xaAirRaResCountedP(ra) == nil)), counted) &&
			alEqual((!(frCounted == nil)), counted) &&
			alTruthy(func() any { if alTruthy(retains) { return ((flags & 3) == 3) }; return ((flags & 1) == 0) }()) &&
			(stage == func() any { if alEqual(name, "variadic_one") { return 1 }; return 0 }()) &&
			((!alTruthy(counted)) || (rawRoots == nil)) &&
			alTruthy(alHead(xaAirRaCheckResult(mfn, target, ra)))) {
			return xaBeX64TailFrameTestLoop(alTail(fns), target, a64P, fastP)
		} else {
			panic(alCat("tail frame layout mismatch in ", xaAirRaTgtName(target), " ", name))
		}
	}
}

// Selftest helper: dense switch arm text `(k (blk))` for keys lo..hi-1.
func xaBeX64JtblArmsText(k any, hi any, blk any, acc any) any {
	if (k >= hi) {
		return stringJoin(reverse(acc), " ")
	} else {
		return xaBeX64JtblArmsText(
			alWrap((k + 1)),
			hi,
			blk,
			alCons(alCat("(", alCat(alStr(k), alCat(" (", alCat(blk, "))")))), acc),
		)
	}
}

// Selftest helper: true when an IR list compares some register against immediate `imm` (op 10).
func xaBeX64IrHasCmpImmP(ir any, imm any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == 10) && alEqual(nth(2, alHead(ir)), imm)) {
		return true
	} else {
		return xaBeX64IrHasCmpImmP(alTail(ir), imm)
	}
}

// Edge-copy adjacency regression: a block param holding its source's register from their shared boundary must not be
// evicted by another interval starting there (it would touch that source in the same register). Compiles the
// triggering program through the checked AIR dump pipeline (post-RA checker on), which raises on an overlap.
// !caps: (!jit !io !try)
func xaBeX64AdjEvictSelftest() any {
	src := "(def opaque (x n) (if (<= n 0) x (opaque x (- n 1))))\n              (def trigger (c a b)\n                (mv-let (p1 p2)\n                  (if c\n                    (let* ((x1 (opaque a 0)) (y1 (opaque b 0))) (values x1 y1))\n                    (let* ((x2 (opaque a 0)) (y2 (opaque b 0))) (values x2 y2)))\n                  (opaque p2 1) (opaque p2 2) (opaque p2 3) (opaque p2 4) (opaque p2 5)\n                  (opaque a 1) (opaque a 2) (opaque a 3) (opaque a 4) (opaque a 5)\n                  (opaque b 1) (opaque b 2) (opaque b 3) (opaque b 4) (opaque b 5)\n                  (opaque a 6) (opaque b 6)\n                  (if (null p1) 1 2)))\n              (print (list (trigger t 10 20) (trigger nil 30 40)))"
	return stringp(xaDumpAirMirSexpCore(xaStdParseLisp(src), nil, nil))
}

// Jump-table bounds regression: a masked switch index elides its bounds check only when the mask also clears the
// result type's sign bit (an i8 `l.and` with mask 128 is sign-extended negative and must keep `cmp idx, span`); an
// i64 index masked below the span drops it. Raises on failure.
func xaBeX64JtblMaskSelftest() any {
	src := stringJoin(
		[]any{
			"(air-module jtbl_mask (func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
			"(= (x i8) (l.and a (i 128))) (switch x",
			xaBeX64JtblArmsText(0, 64, "b0", nil),
			"(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
			"(block bd () (ret (i 42)))) (func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
			"(= (x i64) (l.and a (i 7))) (switch x",
			xaBeX64JtblArmsText(0, 8, "b0", nil),
			"(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))",
		},
		" ",
	)
	pr := xaAirParseStr(src)
	res := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileMod(alTail(pr), map[any]any{}, xaCmodNew(), nil) }; return xaAirErr("jtbl fixture parse") }()
	irs := func() any { if alTruthy(xaAirErrP(res)) { return nil }; return nth(0, alTail(res)) }()
	if (pairp(irs) &&
		pairp(alTail(irs)) &&
		alTruthy(xaBeX64IrHasOpP(alHead(irs), 60)) &&
		alTruthy(xaBeX64IrHasCmpImmP(alHead(irs), 129)) &&
		alTruthy(xaBeX64IrHasOpP(nth(1, irs), 60)) &&
		(!(alTruthy(xaBeX64IrHasCmpImmP(nth(1, irs), 8))))) {
		return true
	} else {
		panic("x64 selftest: jump-table mask bounds check regression")
	}
}

// Run tailcall frame-layout regression checks under both full and fast RA on x64 or a64.
func xaBeX64TailFrameSelftest(a64P any) any {
	src := "(air-module tail_frame\n             (func closure_zero ((c val)) -> (val)\n               (block entry ((c val)) (tailcall.clo c)))\n             (func variadic_zero () -> (val)\n               (block entry () (tailcall.rt (sym rt_b_vec))))\n             (func variadic_one ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_vec) v)))\n             (func normal_call () -> (val)\n               (block entry ()\n                 (= (v val) (call.rt (sym rt_b_vec)))\n                 (ret v)))\n             (func fixed_jump ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_car) v)))\n             (func user_jump () -> (val)\n               (block entry () (tailcall variadic_zero))))"
	parsed := xaAirParseStr(src)
	fns := func() any { if alTruthy(alHead(parsed)) { return xaAirModFuncs(alTail(parsed)) }; return func() any { panic(alCat("tail frame fixture: ", alTail(parsed))) }() }()
	target := func() any { if alTruthy(a64P) { return xaAirRaTargetA64() }; return xaAirRaTargetX64() }()
	return alAnd(
		xaBeX64TailFrameTestLoop(fns, target, a64P, nil),
		func() any {
			return xaBeX64TailFrameTestLoop(fns, target, a64P, true)
		},
	)
}

// Normal successor lists (xa-air-ra-mblk-norm-succs) of MIR blocks `blks` from index `i` down to 0, in block order.
func xaBeX64NormSuccsLoop(blks any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaBeX64NormSuccsLoop(
			blks,
			alWrap((i - 1)),
			alCons(xaAirRaMblkNormSuccs(alVecRef(blks, i)), acc),
		)
	}
}

// Arena-edge shape `m1` .. `m5` of xa-air-ra-arena-edge-air built by the x86-64 (`x64-`) or AArch64 (`a64-`) backend's
// own MIR builder, then allocated by linear scan or, under a leading `fast-`, the fast allocator. Each block must get
// the normal successors the AIR-to-MIR bridge derives (a lost normal edge would escape the arena region checks), so
// the allocator refuses m3 .. m5 naming the handler and the post-RA checker's `(ok errs)` accepts m1/m2.
func xaBeX64ArenaEdgeRefusal(which any) any {
	fastP := alAnd((alLen(which) > 5), func() any { return stringEqAt(which, 0, "fast-") })
	n0 := func() any { if alTruthy(fastP) { return alSub(which, 5, alLen(which)) }; return which }()
	a64P := alAnd((alLen(n0) > 4), func() any { return stringEqAt(n0, 0, "a64-") })
	x64P := alAnd((alLen(n0) > 4), func() any { return stringEqAt(n0, 0, "x64-") })
	_pok := func() any { if (alTruthy(a64P) || alTruthy(x64P)) { return true }; return func() any { panic(alCat("be-arena-edge: expected an x64- or a64- shape, got ", which)) }() }()
	tgt := func() any { if alTruthy(a64P) { return xaAirRaTargetA64() }; return xaAirRaTargetX64() }()
	f := alTail(xaAirParseFunc(alHead(xaStdParseLisp(xaAirRaArenaEdgeAir(alSub(n0, 4, alLen(n0)))))))
	mfn := alHead(func() any { if alTruthy(a64P) { return xaBeA64BuildMir(f, tgt) }; return xaBeX64BuildMir(f, tgt) }())
	blks := xaAirRaMfnBlks(mfn)
	bblks := xaAirRaMfnBlks(xaAirRaFromAirFn(f, tgt))
	if alEqual(xaBeX64NormSuccsLoop(blks, alWrap((alLen(blks) - 1)), nil), xaBeX64NormSuccsLoop(bblks, alWrap((alLen(bblks) - 1)), nil)) {
		return xaAirRaCheckResult(
			mfn,
			tgt,
			func() any { if alTruthy(fastP) { return xaAirRaAllocateFast(mfn, tgt) }; return xaAirRaAllocate(mfn, tgt) }(),
		)
	} else {
		panic(alCat("be-arena-edge: backend MIR normal successors differ from the AIR-to-MIR bridge for ", which))
	}
}

// Selftest helper: collect the `jl` targets of every contiguous sandbox fuel tick (gs:[328] load, `sub 1`, store, `jl`).
func xaBeX64IrFuelTickTgts(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(ir), []any{70, 11, 328}) &&
		alEqual(nth(1, ir), []any{12, 11, 1}) &&
		alEqual(nth(2, ir), []any{71, 328, 11}) &&
		pairp(nth(3, ir)) &&
		(alHead(nth(3, ir)) == 5) &&
		alEqual(nth(1, nth(3, ir)), "l")) {
		return xaBeX64IrFuelTickTgts(alTail(ir), alCons(nth(2, nth(3, ir)), acc))
	} else {
		return xaBeX64IrFuelTickTgts(alTail(ir), acc)
	}
}

// Selftest helper: true iff `ir` defines label `lbl` immediately followed by `call rt_sandbox_fuel_err; pause`.
func xaBeX64IrHasFuelStubP(ir any, lbl any) any {
	if (ir == nil) {
		return nil
	} else if (alEqual(alHead(ir), []any{0, lbl}) &&
		alEqual(nth(1, ir), []any{9, "rt_sandbox_fuel_err"}) &&
		alEqual(nth(2, ir), []any{75})) {
		return true
	} else {
		return xaBeX64IrHasFuelStubP(alTail(ir), lbl)
	}
}

// Selftest helper: every loop-header tick target is a direct `rt_sandbox_fuel_err` (`cold-p` nil) or a local label
// whose cold stub CALLs it (`cold-p` t).
func xaBeX64FuelLoopTgtsOkP(ir any, tgts any, coldP any) any {
	if (tgts == nil) {
		return true
	} else if alTruthy(func() any { if alTruthy(coldP) { return alAnd(numberp(alHead(tgts)), func() any { return xaBeX64IrHasFuelStubP(ir, alHead(tgts)) }) }; return alEqual(alHead(tgts), "rt_sandbox_fuel_err") }()) {
		return xaBeX64FuelLoopTgtsOkP(ir, alTail(tgts), coldP)
	} else {
		return nil
	}
}

// Selftest helper: true iff `ir` carries exactly one direct prologue fuel tick followed by `n-loop` loop-header ticks
// of the expected kind (direct `jl` when frameless, cold CALL stub when framed).
func xaBeX64FuelTicksOkP(ir any, nLoop any, coldP any) any {
	tgts := xaBeX64IrFuelTickTgts(ir, nil)
	return alAnd(
		(xaListLen(tgts) == alWrap((1 + nLoop))),
		func() any {
			return alAnd(
				alEqual(alHead(tgts), "rt_sandbox_fuel_err"),
				func() any {
					return xaBeX64FuelLoopTgtsOkP(ir, alTail(tgts), coldP)
				},
			)
		},
	)
}

// Selftest helper: true iff `ir` references the sandbox fuel trap anywhere (it must not in non-sandbox code).
func xaBeX64IrRefsFuelP(ir any) any {
	return alOr(
		xaBeX64IrHasExactOpP(ir, []any{5, "l", "rt_sandbox_fuel_err"}),
		func() any {
			return alOr(
				xaBeX64IrHasExactOpP(ir, []any{9, "rt_sandbox_fuel_err"}),
				func() any {
					return (!(xaBeX64IrFuelTickTgts(ir, nil) == nil))
				},
			)
		},
	)
}

// Selftest for the M6 x86-64 AIR JIT: sandbox prologue/loop-header fuel ticks (direct `jl` in frameless bodies,
// cold CALL stub in framed ones) that survive both peepholes and stay out of non-sandbox code, plus near/far
// external-reference rewriting, data relocation, and shadow-safe seeding. Returns t or a diagnostic list.
func xaBeX64JitSelftest(cmod0 any) any {
	pr := xaAirParseStr("(air-module jit_sb_x64\n                  (func jsb_framed ((n i64) (f f64)) -> (i64)\n                    (attrs (effects read write alloc move hp trap div) (caps))\n                    (block entry ((n i64) (f f64))\n                      (jump (lh n)))\n                    (block lh ((k i64)) (attrs loop-header)\n                      (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex k1) (lh k1)))\n                    (block ex ((res i64))\n                      (ret res)))\n                  (func jsb_leaf ((x i64)) -> (i64)\n                    (attrs (effects div) (caps))\n                    (block entry ((x i64))\n                      (jump (lh2 x)))\n                    (block lh2 ((k i64)) (attrs loop-header)\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex2 k1) (lh2 k1)))\n                    (block ex2 ((res i64))\n                      (ret res))))")
	amod := func() any { if alTruthy(alHead(pr)) { return alTail(pr) }; return nil }()
	sbCmod := xaBeX64CmodSetPureO2(cmod0, []any{nil, nil, nil, []any{nil, nil, true}})
	faRes := func() any { if (amod == nil) { return xaAirErr("jit parse") }; return xaBeX64CompileMod(amod, map[any]any{}, sbCmod, true) }()
	fuRes := func() any { if (amod == nil) { return xaAirErr("jit parse") }; return xaBeX64CompileMod(amod, map[any]any{}, sbCmod, nil) }()
	plRes := func() any { if (amod == nil) { return xaAirErr("jit parse") }; return xaBeX64CompileMod(amod, map[any]any{}, cmod0, nil) }()
	faIrs := func() any { if alTruthy(xaAirErrP(faRes)) { return nil }; return nth(0, alTail(faRes)) }()
	fuIrs := func() any { if alTruthy(xaAirErrP(fuRes)) { return nil }; return nth(0, alTail(fuRes)) }()
	plIrs := func() any { if alTruthy(xaAirErrP(plRes)) { return nil }; return nth(0, alTail(plRes)) }()
	frIr := nth(0, faIrs)
	lfIr := nth(1, fuIrs)
	fuelOk := alAnd(
		(!alTruthy(xaAirErrP(faRes))),
		func() any {
			return alAnd(
				(!alTruthy(xaAirErrP(fuRes))),
				func() any {
					return alAnd(
						(!alTruthy(xaAirErrP(plRes))),
						func() any {
							return alAnd(
								xaBeX64IrHasExactOpP(frIr, []any{18, 5}),
								func() any {
									return alAnd(
										xaBeX64FuelTicksOkP(frIr, 1, true),
										func() any {
											return alAnd(
												xaBeX64FuelTicksOkP(xaPeepholeForMod(frIr, sbCmod), 1, true),
												func() any {
													return alAnd(
														xaBeX64FuelTicksOkP(xaPeepholeO2(frIr), 1, true),
														func() any {
															return alAnd(
																(!(alTruthy(xaBeX64IrHasExactOpP(lfIr, []any{18, 5})))),
																func() any {
																	return alAnd(
																		xaBeX64FuelTicksOkP(lfIr, 1, nil),
																		func() any {
																			return alAnd(
																				xaBeX64FuelTicksOkP(xaPeepholeForMod(lfIr, sbCmod), 1, nil),
																				func() any {
																					return alAnd(
																						xaBeX64FuelTicksOkP(xaPeepholeO2(lfIr), 1, nil),
																						func() any {
																							return ((!(alTruthy(xaBeX64IrHasExactOpP(lfIr, []any{9, "rt_sandbox_fuel_err"})))) &&
																								(!(alTruthy(xaBeX64IrRefsFuelP(nth(0, plIrs))))) &&
																								(!(alTruthy(xaBeX64IrRefsFuelP(nth(1, plIrs))))))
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
	ext := xaBeX64JitExtTbl(
		[]any{alCons("rt_alloc", 4200000), alCons("rt_val_t", 4204096), alCons("rt_clo_x", 4208192)},
		map[any]any{},
	)
	lcl := alPut(map[any]any{}, "xfn_f", true)
	src := []any{
		[]any{0, "xfn_f"},
		[]any{9, "rt_alloc"},
		[]any{6, "e", "rt_alloc"},
		[]any{8, "rt_alloc"},
		[]any{16, 0, "rt_val_t"},
		[]any{15, 1, "rt_clo_x"},
		[]any{17, "rt_val_t", 2},
		[]any{9, "xfn_f"},
		[]any{21},
	}
	far := xaBeX64JitRwLoop(src, []any{lcl, ext, 139637976727552}, 0, map[any]any{}, nil, nil)
	near := xaBeX64JitRwLoop(src, []any{lcl, ext, 134217728}, 0, map[any]any{}, nil, nil)
	rwOk := alAnd(
		alEqual(nth(0, far), []any{
			[]any{0, "xfn_f"},
			[]any{9, ".Ljit_ven_0"},
			[]any{5, "e", ".Ljit_ven_0"},
			[]any{7, ".Ljit_ven_0"},
			[]any{4, 0, 4204096},
			[]any{2, 0, 0, 0},
			[]any{4, 1, 4208192},
			[]any{4, 11, 4204096},
			[]any{3, 11, 0, 2},
			[]any{9, "xfn_f"},
			[]any{21},
		}),
		func() any {
			return alAnd(
				(nth(1, far) == 1),
				func() any {
					return alAnd(
						alEqual(reverse(nth(3, far)), []any{[]any{0, ".Ljit_ven_0"}, []any{46, 796855659068007935}, []any{46, 4200000}}),
						func() any {
							return alAnd(
								alEqual(nth(0, near), []any{
									[]any{0, "xfn_f"},
									[]any{9, "rt_alloc"},
									[]any{5, "e", "rt_alloc"},
									[]any{7, "rt_alloc"},
									[]any{16, 0, "rt_val_t"},
									[]any{15, 1, "rt_clo_x"},
									[]any{17, "rt_val_t", 2},
									[]any{9, "xfn_f"},
									[]any{21},
								}),
								func() any {
									return alAnd(
										(nth(3, near) == nil),
										func() any {
											return alAnd(
												alEqual(xaBeX64JitRewriteData(
													[]any{[]any{47, "rt_clo_x"}, []any{47, "xfn_f"}, []any{46, 5}},
													lcl,
													ext,
													nil,
												), []any{[]any{46, 4208192}, []any{47, "xfn_f"}, []any{46, 5}}),
												func() any {
													return alAnd(
														func() any {
															seed := xaBeX64JitSeedTbl([]any{alCons("xfn_f", 1), alCons("rt_alloc", 4200000)}, lcl, nil)
															return (alEqual(alGet(seed, "rt_alloc"), 4200000) && (!(alHas(seed, "xfn_f"))))
														}(),
														func() any {
															return alAnd(
																func() any {
																	cv := xaBeX64JitRwLoop(
																		[]any{[]any{9, "rt_alloc"}, []any{9, ".Ljit_ven_0"}},
																		[]any{alPut(lcl, ".Ljit_ven_0", true), ext, 139637976727552},
																		0,
																		map[any]any{},
																		nil,
																		nil,
																	)
																	return (alEqual(nth(0, cv), []any{[]any{9, ".Ljit_ven_1"}, []any{9, ".Ljit_ven_0"}}) &&
																		(nth(1, cv) == 2) &&
																		alEqual(reverse(nth(3, cv)), []any{[]any{0, ".Ljit_ven_1"}, []any{46, 796855659068007935}, []any{46, 4200000}}))
																}(),
																func() any {
																	return alAnd(
																		xaBeX64JitRel32SafeP((134217728 + 2147483647), 134217728),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaBeX64JitRel32SafeP((134217728 + 2147483648), 134217728)))),
																				func() any {
																					return alAnd(
																						xaBeX64JitRel32SafeP(((134217728 + 33619968) - 2147483648), 134217728),
																						func() any {
																							return (!(alTruthy(xaBeX64JitRel32SafeP(((134217728 + 33619968) - 2147483649), 134217728))))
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
	if (alTruthy(fuelOk) && alTruthy(rwOk)) {
		return true
	} else {
		return []any{
			alSym("fuel"),
			fuelOk,
			alSym("errs"),
			[]any{
				func() any { if alTruthy(xaAirErrP(faRes)) { return alTail(faRes) }; return true }(),
				func() any { if alTruthy(xaAirErrP(fuRes)) { return alTail(fuRes) }; return true }(),
				func() any { if alTruthy(xaAirErrP(plRes)) { return alTail(plRes) }; return true }(),
			},
			alSym("framed"),
			xaBeX64IrFuelTickTgts(frIr, nil),
			alSym("leaf"),
			[]any{xaBeX64IrHasExactOpP(lfIr, []any{18, 5}), xaBeX64IrFuelTickTgts(lfIr, nil)},
			alSym("rw"),
			rwOk,
			alSym("far"),
			nth(0, far),
		}
	}
}

// Regression checks for the AIR SIMD backend fixes: memory-staged v.or/v.widen/v.extract, vfmadd213 aliasing,
// the post-emission opcode range, fail-closed 256-bit function boundaries and operands, and the AVX2 dual-width loop
// lowering (xa-be-x64-avx2-dual-selftest). Returns t or failures.
func xaBeX64SimdSelftest() any {
	posSrc := "(air-module simd_pos (attrs privileged)\n              (func t_vz ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (z (vec f32 4)) (v.broadcast (type (vec f32 4)) (f 0.0)))\n                  (v.store (type (vec f32 4)) p (i 0) z)\n                  (ret)))\n              (func t_or ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (v0 (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n                  (= (v1 (vec i8 16)) (v.load (type (vec i8 16)) p (i 16)))\n                  (= (v2 (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n                  (= (v3 (vec i8 16)) (v.load (type (vec i8 16)) p (i 48)))\n                  (= (v4 (vec i8 16)) (v.load (type (vec i8 16)) p (i 64)))\n                  (= (v5 (vec i8 16)) (v.load (type (vec i8 16)) p (i 80)))\n                  (= (v6 (vec i8 16)) (v.load (type (vec i8 16)) p (i 96)))\n                  (= (v7 (vec i8 16)) (v.load (type (vec i8 16)) p (i 112)))\n                  (= (v8 (vec i8 16)) (v.load (type (vec i8 16)) p (i 128)))\n                  (= (v9 (vec i8 16)) (v.load (type (vec i8 16)) p (i 144)))\n                  (= (v10 (vec i8 16)) (v.load (type (vec i8 16)) p (i 160)))\n                  (= (v11 (vec i8 16)) (v.load (type (vec i8 16)) p (i 176)))\n                  (= (v12 (vec i8 16)) (v.load (type (vec i8 16)) p (i 192)))\n                  (= (v13 (vec i8 16)) (v.load (type (vec i8 16)) p (i 208)))\n                  (= (v14 (vec i8 16)) (v.load (type (vec i8 16)) p (i 224)))\n                  (= (v15 (vec i8 16)) (v.load (type (vec i8 16)) p (i 240)))\n                  (= (v16 (vec i8 16)) (v.load (type (vec i8 16)) p (i 256)))\n                  (= (v17 (vec i8 16)) (v.load (type (vec i8 16)) p (i 272)))\n                  (= (o1 (vec i8 16)) (v.or v17 v16))\n                  (= (o2 (vec i8 16)) (v.or o1 v15))\n                  (= (o3 (vec i8 16)) (v.or o2 v14))\n                  (= (o4 (vec i8 16)) (v.or o3 v13))\n                  (= (o5 (vec i8 16)) (v.or o4 v12))\n                  (= (o6 (vec i8 16)) (v.or o5 v11))\n                  (= (o7 (vec i8 16)) (v.or o6 v10))\n                  (= (o8 (vec i8 16)) (v.or o7 v9))\n                  (= (o9 (vec i8 16)) (v.or o8 v8))\n                  (= (o10 (vec i8 16)) (v.or o9 v7))\n                  (= (o11 (vec i8 16)) (v.or o10 v6))\n                  (= (o12 (vec i8 16)) (v.or o11 v5))\n                  (= (o13 (vec i8 16)) (v.or o12 v4))\n                  (= (o14 (vec i8 16)) (v.or o13 v3))\n                  (= (o15 (vec i8 16)) (v.or o14 v2))\n                  (= (o16 (vec i8 16)) (v.or o15 v1))\n                  (= (o17 (vec i8 16)) (v.or o16 v0))\n                  (v.store (type (vec i8 16)) p (i 0) o17)\n                  (ret)))\n              (func t_we ((p ptr)) -> (i64)\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n                  (= (w (vec f64 2)) (v.widen (type (vec f64 2)) a))\n                  (v.store (type (vec f64 2)) p (i 16) w)\n                  (= (b (vec i32 4)) (v.load (type (vec i32 4)) p (i 32)))\n                  (= (wi (vec i64 2)) (v.widen (type (vec i64 2)) b))\n                  (v.store (type (vec i64 2)) p (i 48) wi)\n                  (= (h (vec f64 2)) (v.extract (type (vec f64 2)) w (i 0)))\n                  (v.store (type (vec f64 2)) p (i 64) h)\n                  (= (e i32) (v.extract (type i32) b (i 2)))\n                  (= (r i64) (l.sext (type i64) e))\n                  (ret r)))\n              (func t_fma ((p ptr)) -> ()\n                (attrs (effects read write sync) noguard)\n                (block b0 ((p ptr))\n                  (= (has b1) (l.cpu.has (sym avx2-fma)))\n                  (br has (b1 p) (b2)))\n                (block b1 ((p1 ptr))\n                  (= (a (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 0)))\n                  (= (b (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 32)))\n                  (= (c (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 64)))\n                  (= (d (vec f64 4)) (v.fma a b c))\n                  (= (e (vec f64 4)) (v.add d c))\n                  (v.store (type (vec f64 4)) p1 (i 96) e)\n                  (v.zeroupper)\n                  (ret))\n                (block b2 ()\n                  (ret))))"
	negSrc := "(air-module simd_neg (attrs privileged)\n              (func t_p256 ((v (vec f64 4))) -> ()\n                (attrs noguard)\n                (block b0 ((v (vec f64 4)))\n                  (ret))))"
	posPr := xaAirParseStr(posSrc)
	negPr := xaAirParseStr(negSrc)
	posRes := func() any { if alTruthy(alHead(posPr)) { return xaBeX64CompileModFullOpts(alTail(posPr), map[any]any{}, xaCmodNew(), nil, true, true, true) }; return xaAirErr(alCat("parse: ", alStr(alTail(posPr)))) }()
	negRes := func() any { if alTruthy(alHead(negPr)) { return xaBeX64CompileModFullOpts(alTail(negPr), map[any]any{}, xaCmodNew(), nil, true, true, true) }; return xaAirErr(alCat("parse: ", alStr(alTail(negPr)))) }()
	negMsg := func() any { if alTruthy(xaAirErrP(negRes)) { return alStr(alTail(negRes)) }; return "" }()
	v4 := []any{alSym("vec"), "f64", 4}
	v2 := []any{alSym("vec"), "f64", 2}
	vt := alPut(alPut(map[any]any{}, "n", []any{"n", v2}), "w", []any{"w", v4})
	redWide := xaBeX64VWideInstP(
		"v.reduce",
		[]any{[]any{alSym("imm-sym"), "add"}, []any{alSym("var"), "w"}},
		"f64",
		vt,
	)
	redNarrow := xaBeX64VWideInstP(
		"v.reduce",
		[]any{[]any{alSym("imm-sym"), "add"}, []any{alSym("var"), "n"}},
		"f64",
		vt,
	)
	lgIr := reverse(nth(0, xaBeX64LoadGpr(alCons(alSym("mem-ymm"), -64), 0, []any{nil, nil, xaCmodNew()})))
	sgIr := reverse(nth(0, xaBeX64StoreGpr(alCons(alSym("mem-simd"), -48), 2, []any{nil, nil, xaCmodNew()})))
	fails := func() any {
		__th_1 := nil
		__th_2 := alCons(func() any { if alTruthy(xaAirErrP(posRes)) { return []any{alSym("pos"), alTail(posRes)} }; return nil }(), __th_1)
		__th_3 := alCons(func() any { if (alTruthy(xaAirErrP(negRes)) && alTruthy(stringFind(negMsg, "crosses a function boundary", 0))) { return nil }; return []any{alSym("neg-abi"), negMsg} }(), __th_2)
		__th_4 := alCons(func() any { if (alTruthy(redWide) && (!alTruthy(redNarrow))) { return nil }; return []any{alSym("wide-reduce"), redWide, redNarrow} }(), __th_3)
		__th_5 := alCons(func() any { if (alTruthy(xaBeA64VWideTyP(v4)) && (!alTruthy(xaBeA64VWideTyP(v2)))) { return nil }; return []any{alSym("a64-wide")} }(), __th_4)
		return alCons(func() any { if (alEqual(lgIr, []any{[]any{2, 0, 5, -64}}) && alEqual(sgIr, []any{[]any{3, 5, -48, 2}})) { return nil }; return []any{alSym("gpr-slot-moves"), lgIr, sgIr} }(), __th_5)
	}()
	bad := xaBeX64SimdStNonnil(append(fails, xaBeX64Avx2DualSelftest()), nil)
	if (bad == nil) {
		return true
	} else {
		return bad
	}
}

// Collects the non-nil entries of a failure list.
func xaBeX64SimdStNonnil(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alHead(xs) == nil) {
		return xaBeX64SimdStNonnil(alTail(xs), acc)
	} else {
		return xaBeX64SimdStNonnil(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Regression tests for Round 2 peepholes, Rev-NeonPerf3 fixes (stale copy-m on `add d, d` and `jmp-s` edge
// recording), `imul->lea-sib`, dead-dst `and->test`, `setcc+cmovcc` collapse, and callee-saved frameless recovery.
func xaBeX64R2Selftest() any {
	fr0 := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		nil,
		nil,
		map[any]any{},
		-32,
		-48,
		-64,
		-80,
		96,
		96,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	frCs := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		nil,
		[]any{alCons("rbx", -16)},
		map[any]any{},
		-32,
		-48,
		-64,
		-80,
		32,
		32,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	rev1Mov := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_rev1m"},
			[]any{1, 1, 7},
			[]any{1, 1, 0},
			[]any{23, 1, 1},
			[]any{1, 0, 1},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	rev1Lea := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_rev1l"},
			[]any{1, 1, 7},
			[]any{14, 1, 0, 8},
			[]any{23, 1, 1},
			[]any{1, 0, 1},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	rev2Jmps := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_rev2"},
			[]any{1, 1, 7},
			[]any{8, 10},
			[]any{0, 11},
			[]any{4, 0, 0},
			[]any{21},
			[]any{0, 10},
			[]any{10, 1, 7},
			[]any{5, "e", 11},
			[]any{1, 0, 7},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	w2Ir := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_w2"},
			[]any{77, 0, 7, 5},
			[]any{1, 2, 6},
			[]any{34, 2, 1},
			[]any{1, 1, 0},
			[]any{31, 1, 7},
			[]any{5, "e", 30},
			[]any{22, 0, 2},
			[]any{140, "l", 8},
			[]any{141, 8},
			[]any{28, 8, 8},
			[]any{76, "ne", 0, 2},
			[]any{0, 30},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	w3Ir := xaBeX64RemapCalleeSaved(
		[]any{
			[]any{0, "xfn_w3"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 0},
			[]any{12, 4, 8},
			[]any{3, 5, -16, 3},
			[]any{1, 3, 7},
			[]any{11, 3, 1},
			[]any{1, 0, 3},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
		frCs,
		nil,
		nil,
		nil,
	)
	checks := []any{
		alCons(alSym("rev1m-1"), (!(alTruthy(xaBeX64IrHasExactOpP(rev1Mov, []any{148, 1, 0, 7, 0, 0}))))),
		alCons(alSym("rev1m-2"), (!(alTruthy(xaBeX64IrHasExactOpP(rev1Mov, []any{148, 0, 0, 7, 0, 0}))))),
		alCons(alSym("rev1l-1"), (!(alTruthy(xaBeX64IrHasExactOpP(rev1Lea, []any{148, 1, 0, 7, 0, 8}))))),
		alCons(alSym("rev1l-2"), (!(alTruthy(xaBeX64IrHasExactOpP(rev1Lea, []any{148, 0, 0, 7, 0, 8}))))),
		alCons(alSym("rev2-jmps"), xaBeX64IrHasExactOpP(rev2Jmps, []any{10, 7, 7})),
		alCons(alSym("w2-mul5"), xaBeX64IrHasExactOpP(w2Ir, []any{148, 0, 7, 7, 2, 0})),
		alCons(alSym("w2-shl1"), xaBeX64IrHasExactOpP(w2Ir, []any{148, 2, 6, 6, 0, 0})),
		alCons(alSym("w2-test"), xaBeX64IrHasExactOpP(w2Ir, []any{13, 0, 7})),
		alCons(alSym("w2-no-setcc"), (!(alTruthy(xaBeX64IrHasOpP(w2Ir, 140))))),
		alCons(alSym("w2-cmov"), xaBeX64IrHasExactOpP(w2Ir, []any{76, "l", 0, 2})),
		alCons(alSym("w3-no-push"), (!(alTruthy(xaBeX64IrHasOpP(w3Ir, 18))))),
		alCons(alSym("w3-no-pop"), (!(alTruthy(xaBeX64IrHasOpP(w3Ir, 19))))),
	}
	if alTruthy(xaBeX64AllPairsT(checks)) {
		return true
	} else {
		return checks
	}
}

// Selftest helper: true when some instruction of `ir` has opcode `op` and operand `val` at index `idx`.
func xaBeX64IrHasOpAtP(ir any, op any, idx any, val any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == op) && alEqual(nth(idx, alHead(ir)), val)) {
		return true
	} else {
		return xaBeX64IrHasOpAtP(alTail(ir), op, idx, val)
	}
}

// Round-3 codegen regressions: fused `lea`+`test` tag checks (and the multi-use mutant that must keep `and`),
// loop rotation of an aligned loop, back-edge test duplication of an unaligned loop, alignment dropped for a loop
// that calls, small return-block duplication, redundant-lea elimination and branch-free ctz/clz.
func xaBeX64Cg3Selftest() any {
	fr0 := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		nil,
		nil,
		map[any]any{},
		-32,
		-48,
		-64,
		-80,
		96,
		96,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	cmod0 := xaCmodNew()
	src := "(air-module cg3_mod\n                 (func cg3_tag ((x val)) -> (val)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret x))\n                   (block no () (= (v val) (h.const nil)) (ret v)))\n                 (func cg3_tag2 ((x val)) -> (i64)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret l1))\n                   (block no () (ret l1)))\n                 (func cg3_ctz ((x i64)) -> (i64)\n                   (attrs (effects) (caps))\n                   (block entry ((x i64))\n                     (= (tz i64) (l.ctz x))\n                     (= (lz i64) (l.clz x))\n                     (= (sm i64) (l.add tz lz))\n                     (ret sm))))"
	pr := xaAirParseStr(src)
	md := func() any { if alTruthy(alHead(pr)) { return alTail(pr) }; return nil }()
	res := func() any { if (md == nil) { return xaAirErr("cg3 parse") }; return xaBeX64CompileMod(md, map[any]any{}, cmod0, nil) }()
	irs := func() any { if alTruthy(xaAirErrP(res)) { return nil }; return nth(0, alTail(res)) }()
	tagIr := func() any { if (irs == nil) { return nil }; return nth(0, irs) }()
	tag2Ir := func() any { if (irs == nil) { return nil }; return nth(1, irs) }()
	ctzIr := func() any { if (irs == nil) { return nil }; return nth(2, irs) }()
	rotIr := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_cg3r"},
			[]any{4, 0, 0},
			[]any{4, 1, 10},
			[]any{51},
			[]any{0, 20},
			[]any{22, 0, 1},
			[]any{5, "ge", 30},
			[]any{0, 21},
			[]any{11, 0, 1},
			[]any{7, 20},
			[]any{0, 30},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	invIr := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_cg3i"},
			[]any{4, 0, 0},
			[]any{0, 20},
			[]any{10, 0, 100},
			[]any{5, "ge", 30},
			[]any{0, 21},
			[]any{11, 0, 1},
			[]any{7, 20},
			[]any{0, 30},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	callIr := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_cg3c"},
			[]any{4, 3, 0},
			[]any{51},
			[]any{0, 20},
			[]any{10, 3, 100},
			[]any{5, "ge", 30},
			[]any{0, 21},
			[]any{9, "rt_cg3_probe"},
			[]any{11, 3, 1},
			[]any{7, 20},
			[]any{0, 30},
			[]any{1, 0, 3},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	leaIr := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_cg3l"},
			[]any{14, 0, 7, -1},
			[]any{13, 0, 7},
			[]any{5, "ne", 30},
			[]any{0, 21},
			[]any{14, 0, 7, -1},
			[]any{2, 1, 0, 16},
			[]any{23, 1, 0},
			[]any{1, 0, 1},
			[]any{21},
			[]any{0, 30},
			[]any{4, 0, 7},
			[]any{21},
		},
		fr0,
		nil,
		nil,
	)
	checks := []any{
		alCons(alSym("parse"), (!(md == nil))),
		alCons(alSym("compile"), (!alTruthy(xaAirErrP(res)))),
		alCons(alSym("ir-check"), alAnd((!(irs == nil)), func() any { return xaBeX64CheckAllFnsIr(irs, xaAirModFuncs(md)) })),
		alCons(alSym("tag-test"), xaBeX64IrHasOpAtP(tagIr, 13, 2, 7)),
		alCons(alSym("tag-lea"), xaBeX64IrHasOpAtP(tagIr, 14, 3, -1)),
		alCons(alSym("tag-no-and"), (!(alTruthy(xaBeX64IrHasOpP(tagIr, 31))))),
		alCons(alSym("tag-no-cmp1"), (!(alTruthy(xaBeX64IrHasCmpImmP(tagIr, 1))))),
		alCons(alSym("tag2-keeps-and"), xaBeX64IrHasOpP(tag2Ir, 31)),
		alCons(alSym("ctz-bsf"), xaBeX64IrHasOpP(ctzIr, 78)),
		alCons(alSym("clz-bsr"), xaBeX64IrHasOpP(ctzIr, 139)),
		alCons(alSym("ctz-cmov"), (xaBeX64IrCountOp(ctzIr, 76, 0) >= 2)),
		alCons(alSym("rot-inv"), xaBeX64IrHasExactOpP(rotIr, []any{5, "l", 21})),
		alCons(alSym("rot-no-exit"), (!(alTruthy(xaBeX64IrHasExactOpP(rotIr, []any{5, "ge", 30}))))),
		alCons(alSym("rot-entry"), xaBeX64IrHasExactOpP(rotIr, []any{7, 20})),
		alCons(alSym("rot-align"), xaBeX64IrHasOpP(rotIr, 51)),
		alCons(alSym("rot-order"), (xaBeX64IrIndexExact(rotIr, []any{0, 21}, 0) < xaBeX64IrIndexExact(rotIr, []any{0, 20}, 0))),
		alCons(alSym("inv-copy"), xaBeX64IrHasExactOpP(invIr, []any{5, "l", 21})),
		alCons(alSym("inv-ret-dup"), (xaBeX64IrCountOp(invIr, 21, 0) == 2)),
		alCons(alSym("call-no-align"), (!(alTruthy(xaBeX64IrHasOpP(callIr, 51))))),
		alCons(alSym("lea-cse"), (xaBeX64IrCountOp(leaIr, 14, 0) == 1)),
	}
	if alTruthy(xaBeX64AllPairsT(checks)) {
		return true
	} else {
		return checks
	}
}

// Return true if every `(name . ok)` pair in `xs` has a truthy `cdr`.
func xaBeX64AllPairsT(xs any) any {
	if (xs == nil) {
		return true
	} else if (!alTruthy(alTail(alHead(xs)))) {
		return nil
	} else {
		return xaBeX64AllPairsT(alTail(xs))
	}
}

// Self-test the steady-state -O2 machine passes on hand-built IR: branch-site stub hoisting (and its refusal when the
// destination stays live around a `pause` spin loop), join-reload forwarding, runtime tail-call conversion, and
// stack-guard sinking onto trap frames (refused when a call is reachable before any frame push). Returns t or the
// name of the failing check.
func xaBeX64SteadySelftest(cmod0 any) any {
	pro := []any{[]any{0, "xfn_sst"}, []any{18, 5}, []any{1, 5, 4}, []any{20, 0}, []any{12, 4, 16}}
	hoistIn := xaAppendFast(
		pro,
		[]any{
			[]any{0, ".L1"},
			[]any{10, 0, 7},
			[]any{5, "ne", ".Ls"},
			[]any{4, 1, 5},
			[]any{7, ".Lt"},
			[]any{0, ".Ls"},
			[]any{1, 1, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{1, 0, 1},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	hoistOut := xaBeX64StubHoist(hoistIn, nil, nil, -1000000000)
	hoistOk := alAnd(
		(xaBeX64IrIndexExact(hoistOut, []any{1, 1, 0}, 0) == 6),
		func() any {
			return xaBeX64IrHasExactOpP(hoistOut, []any{5, "ne", ".Lt"})
		},
	)
	spinIn := xaAppendFast(
		pro,
		[]any{
			[]any{4, 0, 0},
			[]any{4, 1, 0},
			[]any{0, ".Lloop"},
			[]any{16, 2, "xd_spin_flag"},
			[]any{28, 2, 2},
			[]any{5, "ne", ".Ls"},
			[]any{75},
			[]any{11, 1, 1},
			[]any{10, 1, 256},
			[]any{5, "l", ".Lloop"},
			[]any{7, ".Lexit"},
			[]any{0, ".Ls"},
			[]any{4, 0, 1},
			[]any{7, ".Lexit"},
			[]any{0, ".Lexit"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	spinOut := xaBeX64StubHoist(spinIn, nil, nil, -1000000000)
	spinOk := alEqual(spinOut, spinIn)
	jrfOut := xaBeX64JoinReloadFwd(
		xaAppendFast(
			pro,
			[]any{
				[]any{0, ".L1"},
				[]any{3, 5, -24, 6},
				[]any{10, 2, 32},
				[]any{5, "g", ".Lj"},
				[]any{11, 6, 8},
				[]any{3, 5, -24, 6},
				[]any{0, ".Lj"},
				[]any{2, 0, 5, -24},
				[]any{1, 4, 5},
				[]any{19, 5},
				[]any{21},
			},
		),
	)
	jrfOk := alAnd(
		xaBeX64IrHasExactOpP(jrfOut, []any{1, 0, 6}),
		func() any {
			return (!(alTruthy(xaBeX64IrHasExactOpP(jrfOut, []any{2, 0, 5, -24}))))
		},
	)
	rtcIn := []any{
		[]any{0, "xfn_rtc"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{18, 3},
		[]any{9, "rt_b_cons"},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	rtcOut := xaBeX64RtTailcall(rtcIn, nil)
	rtcOk := (alEqual(alHead(reverse(rtcOut)), []any{7, "rt_b_cons"}) &&
		(!(alTruthy(xaBeX64IrHasOpP(rtcOut, 9)))) &&
		alEqual(xaBeX64RtTailcall([]any{[]any{9, "rt_b_vec_ref"}, []any{1, 4, 5}, []any{19, 5}, []any{21}}, nil), []any{[]any{9, "rt_b_vec_ref"}, []any{1, 4, 5}, []any{19, 5}, []any{21}}) &&
		alEqual(xaBeX64RtTailcall(
			[]any{[]any{9, "rt_b_custom_unknown"}, []any{1, 4, 5}, []any{19, 5}, []any{21}},
			nil,
		), []any{[]any{9, "rt_b_custom_unknown"}, []any{1, 4, 5}, []any{19, 5}, []any{21}}) &&
		((xaBeX64SteadyPrescan(rtcIn, nil, nil, nil, 0) & 10) == 2) &&
		((xaBeX64SteadyPrescan(alCons([]any{14, 7, 5, -40}, rtcIn), nil, nil, nil, 0) & 8) == 8))
	gsIn := []any{
		[]any{0, "xfn_gs"},
		[]any{70, 11, 504},
		[]any{22, 4, 11},
		[]any{5, "be", "rt_sb_stack_err"},
		[]any{28, 7, 7},
		[]any{5, "e", ".Ltrap"},
		[]any{1, 0, 7},
		[]any{21},
		[]any{0, ".Ltrap"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{9, "rt_err_type"},
		[]any{75},
	}
	gsOut := xaBeX64GuardSink(gsIn, cmod0)
	gsOk := ((xaBeX64IrIndexExact(gsOut, []any{70, 11, 504}, 0) == 6) &&
		alEqual(nth(9, gsOut), []any{18, 5}))
	gsCallIn := []any{
		[]any{0, "xfn_gs2"},
		[]any{70, 11, 504},
		[]any{22, 4, 11},
		[]any{5, "be", "rt_sb_stack_err"},
		[]any{28, 7, 7},
		[]any{5, "e", ".Ltrap"},
		[]any{9, "rt_b_cons"},
		[]any{21},
		[]any{0, ".Ltrap"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{9, "rt_err_type"},
		[]any{75},
	}
	gsCallOk := alEqual(xaBeX64GuardSink(gsCallIn, cmod0), gsCallIn)
	gcPro := []any{[]any{0, "xfn_gc_hoist2"}, []any{18, 5}, []any{1, 5, 4}, []any{20, 2}, []any{12, 4, 32}}
	gcIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{10, 0, 7},
			[]any{5, "ne", ".Ls"},
			[]any{9, "rt_alloc"},
			[]any{3, 5, -16, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Ls"},
			[]any{3, 5, -16, 1},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	gcOk := alEqual(xaBeX64StubHoist(gcIn, nil, nil, -1000000000), gcIn)
	rawIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{10, 0, 7},
			[]any{5, "ne", ".Ls"},
			[]any{9, "rt_alloc"},
			[]any{3, 5, -40, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Ls"},
			[]any{3, 5, -40, 1},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	rawOk := xaBeX64IrHasExactOpP(xaBeX64StubHoist(rawIn, nil, nil, -1000000000), []any{5, "ne", ".Lt"})
	sibOk := (alEq(xaBeX64ShSlotTouch([]any{44, 0, 7, 5}, -16, nil), alSym("use")) &&
		alEq(xaBeX64ShSlotTouch([]any{45, 7, 5, 0}, -16, nil), alSym("use")) &&
		alEq(xaBeX64ShSlotTouch([]any{1, 4, 5}, -16, nil), alSym("kill")) &&
		alEq(xaBeX64ShSlotTouch([]any{9, "rt_alloc"}, -16, true), alSym("use")) &&
		(xaBeX64ShSlotTouch([]any{9, "rt_alloc"}, -40, nil) == nil))
	growOk := alAnd(
		xaBeX64GsGrowP([]any{11, 4, -8}),
		func() any {
			return alAnd(
				xaBeX64GsGrowP([]any{24, 4, 0}),
				func() any {
					return alAnd(
						xaBeX64GsGrowP([]any{14, 4, 4, -64}),
						func() any {
							return alAnd(
								xaBeX64GsGrowP([]any{72, 5, -16, 4}),
								func() any {
									return alAnd(
										xaBeX64GsGrowP([]any{73, 5, -16, 4}),
										func() any {
											return alAnd(
												xaBeX64GsGrowP([]any{177, 4}),
												func() any {
													return alAnd(
														xaBeX64ShRbpEscapeP([]any{71, 70056, 5}),
														func() any {
															return (!(alTruthy(xaBeX64GsGrowP([]any{11, 4, 8}))))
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
	nlSlotIn := []any{
		[]any{0, "xfn_nl_slot"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 48},
		[]any{3, 5, -40, 7},
		[]any{0, ".L1"},
		[]any{10, 6, 0},
		[]any{5, "ne", ".Ls"},
		[]any{10, 2, 10},
		[]any{5, "ae", "xjtd_0"},
		[]any{3, 5, -40, 1},
		[]any{15, 11, "xjtbl_0"},
		[]any{44, 11, 11, 2},
		[]any{60, 11},
		[]any{0, ".Ls"},
		[]any{3, 5, -40, 8},
		[]any{7, ".Lt"},
		[]any{0, "xjtd_0"},
		[]any{2, 0, 5, -40},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
		[]any{0, ".Lt"},
		[]any{2, 0, 5, -40},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nlSlotOk := alEqual(xaBeX64StubHoist(nlSlotIn, nil, nil, -1000000000), nlSlotIn)
	nlR11In := []any{
		[]any{0, "xfn_nl_r11"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 16},
		[]any{0, ".L1"},
		[]any{10, 6, 0},
		[]any{5, "ne", ".Ls"},
		[]any{7, "xjtd_0"},
		[]any{0, ".Ls"},
		[]any{4, 11, 999},
		[]any{7, ".Lt"},
		[]any{0, "xjtd_0"},
		[]any{1, 0, 11},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
		[]any{0, ".Lt"},
		[]any{1, 0, 11},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nlR11Ok := alEqual(xaBeX64StubHoist(nlR11In, nil, nil, -1000000000), nlR11In)
	nlGsCallIn := []any{
		[]any{0, "xfn_nl_gsc"},
		[]any{70, 11, 504},
		[]any{22, 4, 11},
		[]any{5, "be", "rt_sb_stack_err"},
		[]any{10, 2, 10},
		[]any{5, "ae", "xjtd_0"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 16},
		[]any{9, "rt_b_cons"},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
		[]any{0, "xjtd_0"},
		[]any{9, "rt_b_cons"},
		[]any{21},
	}
	nlGsCallOk := alEqual(xaBeX64GuardSink(nlGsCallIn, cmod0), nlGsCallIn)
	nlGsFlIn := []any{
		[]any{0, "xfn_nl_gsf"},
		[]any{70, 11, 504},
		[]any{22, 4, 11},
		[]any{5, "be", "rt_sb_stack_err"},
		[]any{10, 7, 0},
		[]any{5, "e", ".Lret"},
		[]any{10, 6, 5},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{7, "xjtd_0"},
		[]any{0, "xjtd_0"},
		[]any{76, "g", 0, 7},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
		[]any{0, ".Lret"},
		[]any{4, 0, 0},
		[]any{21},
	}
	nlGsFlOk := alEqual(xaBeX64GuardSink(nlGsFlIn, cmod0), nlGsFlIn)
	fxOks := xaBeX64SteadySelftestFx(cmod0, gcPro)
	fxGuardOk := nth(0, fxOks)
	fxSeteOk := nth(1, fxOks)
	xtOk := nth(2, fxOks)
	fxGrootIn := nil
	if (!alTruthy(hoistOk)) {
		return alSym("stub-hoist")
	} else if (!alTruthy(spinOk)) {
		return alSym("stub-hoist-spin-pause")
	} else if (!alTruthy(jrfOk)) {
		return alSym("join-reload-fwd")
	} else if (!alTruthy(rtcOk)) {
		return alSym("rt-tailcall")
	} else if (!alTruthy(gsOk)) {
		return alSym("guard-sink")
	} else if (!alTruthy(gsCallOk)) {
		return alSym("guard-sink-call-reach")
	} else if (!alTruthy(gcOk)) {
		return alSym("stub-hoist-gc-root-slot")
	} else if (!alTruthy(rawOk)) {
		return alSym("stub-hoist-raw-slot")
	} else if (!alTruthy(sibOk)) {
		return alSym("slot-touch-sib-rbp")
	} else if (!alTruthy(growOk)) {
		return alSym("guard-sink-rsp-write")
	} else if (!alTruthy(nlSlotOk)) {
		return alSym("stub-hoist-nonlocal-slot")
	} else if (!alTruthy(nlR11Ok)) {
		return alSym("stub-hoist-nonlocal-r11")
	} else if (!alTruthy(nlGsCallOk)) {
		return alSym("guard-sink-nonlocal-call")
	} else if (!alTruthy(nlGsFlOk)) {
		return alSym("guard-sink-nonlocal-flags")
	} else if (!alTruthy(fxGuardOk)) {
		return alSym("stub-hoist-fx-guard-r1")
	} else if (!alTruthy(fxSeteOk)) {
		return alSym("stub-hoist-sete-narrow")
	} else if (!alTruthy(xtOk)) {
		return alSym("fix-ext-jcc-stripped-frame")
	} else if (!alTruthy(xaBeX64SteadyOvfR11OkP())) {
		return alSym("tc-ovf-r11-dead-cfg")
	} else {
		return true
	}
}

// Verify `xa-be-x64-tc-ovf-leaf-fwd` drops trailing dead `(70 11 600)` across `test`/`jcc`, keeps live `r11`,
// and never treats `bsr`/`bsf` (ops 78/139, destination unchanged on zero source on AMD) as killing `r11`.
// local
func xaBeX64SteadyOvfR11OkP() any {
	irDead := []any{
		[]any{0, "xfn_d"},
		[]any{70, 11, 600},
		[]any{3, 5, -96, 11},
		[]any{150, 200, 0},
		[]any{29, 7, 7},
		[]any{5, "ne", ".Lt"},
		[]any{2, 0, 5, -96},
		[]any{21},
		[]any{0, ".Lt"},
		[]any{1, 6, 7},
		[]any{9, "rt_err_i64_val"},
	}
	outDead := xaBeX64TcOvfLeafFwd(irDead)
	irLive := []any{
		[]any{0, "xfn_l"},
		[]any{70, 11, 600},
		[]any{3, 5, -96, 11},
		[]any{150, 200, 0},
		[]any{29, 7, 7},
		[]any{5, "ne", ".Lt"},
		[]any{2, 0, 5, -96},
		[]any{21},
		[]any{0, ".Lt"},
		[]any{1, 0, 11},
		[]any{21},
	}
	outLive := xaBeX64TcOvfLeafFwd(irLive)
	irBsr := []any{
		[]any{0, "xfn_b"},
		[]any{70, 11, 600},
		[]any{3, 5, -96, 11},
		[]any{78, 11, 7},
		[]any{1, 0, 11},
		[]any{21},
	}
	outBsr := xaBeX64TcOvfLeafFwd(irBsr)
	return alAnd(
		(!(alTruthy(xaBeX64IrHasExactOpP(outDead, []any{70, 11, 600})))),
		func() any {
			return alAnd(
				xaBeX64IrHasExactOpP(outDead, []any{70, 0, 600}),
				func() any {
					return alAnd(
						xaBeX64IrHasExactOpP(outLive, []any{70, 11, 600}),
						func() any {
							return alAnd(
								xaBeX64IrHasExactOpP(outLive, []any{70, 0, 600}),
								func() any {
									return alAnd(
										xaBeX64IrHasExactOpP(outBsr, []any{70, 11, 600}),
										func() any {
											return (!(alTruthy(xaBeX64R11DeadCfgP([]any{[]any{1, 0, 7}}, map[any]any{}, nil))))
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

// Fixnum-guard R1 preservation, sete-narrow refusal, and `xa-be-x64-fix-ext-jcc` stripped-frame xt tests; returns
// `(fx-guard-ok fx-sete-ok xt-ok)` for `xa-be-x64-steady-selftest`.
func xaBeX64SteadySelftestFx(cmod0 any, gcPro any) any {
	fxGrootIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{4, 11, 3},
			[]any{37, 0, 11},
			[]any{13, 0, 7},
			[]any{5, "e", ".Ls"},
			[]any{142, 5, -24, 7},
			[]any{9, "rt_b_cons"},
			[]any{7, ".Lt"},
			[]any{0, ".Ls"},
			[]any{3, 5, -24, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{9, "rt_b_cons"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxOrIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{25, 0, 6},
			[]any{13, 0, 7},
			[]any{5, "e", ".Ls"},
			[]any{4, 8, 7},
			[]any{9, "rt_b_cons"},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{4, 8, 16},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{3, 5, -24, 6},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxAndIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{31, 0, 7},
			[]any{28, 0, 0},
			[]any{5, "ne", ".Ls"},
			[]any{4, 8, 7},
			[]any{9, "rt_b_cons"},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{4, 8, 16},
			[]any{7, ".Lend"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxRldIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{3, 5, -56, 7},
			[]any{2, 1, 5, -56},
			[]any{13, 1, 7},
			[]any{5, "e", ".Ls"},
			[]any{4, 8, 7},
			[]any{9, "rt_b_cons"},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{4, 8, 16},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{2, 0, 5, -56},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxImplIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{1, 1, 0},
			[]any{31, 1, 7},
			[]any{140, "e", 2},
			[]any{141, 2},
			[]any{28, 2, 2},
			[]any{5, "ne", ".Ls"},
			[]any{4, 3, 7},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{1, 3, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxImpl2In := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 6, 7},
			[]any{4, 11, 3},
			[]any{37, 6, 11},
			[]any{1, 1, 6},
			[]any{31, 1, 7},
			[]any{140, "e", 2},
			[]any{141, 2},
			[]any{7, ".L2"},
			[]any{0, ".L2"},
			[]any{28, 2, 2},
			[]any{5, "ne", ".Ls"},
			[]any{4, 8, 7},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{1, 8, 6},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{3, 5, -24, 8},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxRawslotIn := []any{
		[]any{0, "xfn_p"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 4},
		[]any{20, 7},
		[]any{20, 7},
		[]any{20, 7},
		[]any{20, 7},
		[]any{12, 4, 16},
		[]any{0, ".L1"},
		[]any{1, 0, 7},
		[]any{4, 11, 3},
		[]any{37, 0, 11},
		[]any{13, 0, 7},
		[]any{5, "e", ".Ls"},
		[]any{3, 5, -56, 6},
		[]any{9, "rt_b_cons"},
		[]any{7, ".Lend"},
		[]any{0, ".Ls"},
		[]any{3, 5, -56, 0},
		[]any{7, ".Lt"},
		[]any{0, ".Lt"},
		[]any{4, 2, 8},
		[]any{2, 1, 5, -56},
		[]any{3, 5, -40, 1},
		[]any{9, "rt_b_cons"},
		[]any{0, ".Lend"},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	fxGuardOk := (alEqual(xaBeX64StubHoist(fxGrootIn, nil, nil, -1000000000), fxGrootIn) &&
		alEqual(xaBeX64StubHoist(fxOrIn, nil, nil, -1000000000), fxOrIn) &&
		alEqual(xaBeX64StubHoist(fxAndIn, nil, nil, -1000000000), fxAndIn) &&
		alEqual(xaBeX64StubHoist(fxRldIn, nil, nil, -1000000000), fxRldIn) &&
		alEqual(xaBeX64StubHoist(fxImplIn, nil, nil, -1000000000), fxImplIn) &&
		alEqual(xaBeX64StubHoist(fxImpl2In, nil, nil, -1000000000), fxImpl2In) &&
		alEqual(xaBeX64StubHoist(fxRawslotIn, nil, nil, -1000000000), fxRawslotIn))
	fxSeteGIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{1, 1, 0},
			[]any{31, 1, 7},
			[]any{140, "e", 2},
			[]any{141, 2},
			[]any{28, 2, 2},
			[]any{5, "g", ".Ls"},
			[]any{4, 3, 7},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{1, 3, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxSeteLdIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{1, 1, 0},
			[]any{31, 1, 7},
			[]any{140, "e", 2},
			[]any{141, 2},
			[]any{28, 2, 2},
			[]any{5, "ne", ".Ls"},
			[]any{4, 3, 7},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{2, 3, 5, -24},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxSeteCmovIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{1, 1, 0},
			[]any{31, 1, 7},
			[]any{140, "e", 2},
			[]any{141, 2},
			[]any{7, ".L2"},
			[]any{0, ".L2"},
			[]any{76, "ne", 2, 6},
			[]any{28, 2, 2},
			[]any{5, "ne", ".Ls"},
			[]any{4, 3, 7},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{1, 3, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxSeteWkIn := xaAppendFast(
		gcPro,
		[]any{
			[]any{0, ".L1"},
			[]any{1, 0, 7},
			[]any{1, 1, 0},
			[]any{31, 1, 7},
			[]any{140, "e", 2},
			[]any{141, 2},
			[]any{7, ".L2"},
			[]any{0, ".L2"},
			[]any{2, 0, 5, -24},
			[]any{28, 2, 2},
			[]any{5, "ne", ".Ls"},
			[]any{4, 3, 7},
			[]any{7, ".Lend"},
			[]any{0, ".Ls"},
			[]any{1, 3, 0},
			[]any{7, ".Lt"},
			[]any{0, ".Lt"},
			[]any{9, "rt_b_cons"},
			[]any{0, ".Lend"},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		},
	)
	fxSeteOk := alAnd(
		xaBeX64IrHasExactOpP(xaBeX64StubHoist(fxSeteGIn, nil, nil, -1000000000), []any{5, "g", ".Lt"}),
		func() any {
			return alAnd(
				xaBeX64IrHasExactOpP(xaBeX64StubHoist(fxSeteLdIn, nil, nil, -1000000000), []any{5, "ne", ".Lt"}),
				func() any {
					return alAnd(
						xaBeX64IrHasExactOpP(
							xaBeX64StubHoist(fxSeteCmovIn, nil, nil, -1000000000),
							[]any{5, "ne", ".Lt"},
						),
						func() any {
							return xaBeX64IrHasExactOpP(xaBeX64StubHoist(fxSeteWkIn, nil, nil, -1000000000), []any{5, "ne", ".Lt"})
						},
					)
				},
			)
		},
	)
	xtIn := []any{
		[]any{0, "xfn_xt"},
		[]any{28, 7, 7},
		[]any{5, "e", ".Ltail"},
		[]any{4, 0, 7},
		[]any{21},
		[]any{0, ".Ltail"},
		[]any{7, "rt_b_map_get"},
	}
	xtFr := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		nil,
		nil,
		map[any]any{},
		-32,
		-48,
		-64,
		-80,
		96,
		96,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	xtOk := (alEqual(alHead(xaBeX64FixExtJcc(xtIn, xtFr, cmod0, nil)), xtIn) &&
		(!(alTruthy(xaBeX64IrHasExactOpP(alHead(xaBeX64FixExtJcc(xtIn, xtFr, cmod0, true)), []any{5, "e", ".Ltail"})))))
	return []any{fxGuardOk, fxSeteOk, xtOk}
}

// Self-test the x86-64 >4 KiB frame-sized stack guard emission (plus <=4 KiB 3-inst fast guard preservation)
// and strict guard-checker enforcement of minimum frame size and skip-target matching.
func xaBeX64GuardSelftest(cmod0 any) any {
	pr := xaAirParseStr("(air-module x64_sg_mod (attrs privileged)\n                  (func bigf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 8192)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v)))\n                  (func smallf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 64)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v))))")
	m := func() any { if alTruthy(alHead(pr)) { return alTail(pr) }; return nil }()
	fmap := alPut(alPut(map[any]any{}, "bigf_alloca", []any{"xfn_bigf_alloca", "xclo_bigf_alloca", 1}), "smallf_alloca", []any{"xfn_smallf_alloca", "xclo_smallf_alloca", 1})
	cr := func() any { if (m == nil) { return xaAirErr("parse") }; return xaBeX64CompileModOpts(m, fmap, cmod0, nil, true) }()
	irs := func() any { if alTruthy(xaAirErrP(cr)) { return nil }; return nth(0, alTail(cr)) }()
	bigIr := func() any { if pairp(irs) { return nth(0, irs) }; return nil }()
	smlIr := func() any { if (pairp(irs) && pairp(alTail(irs))) { return nth(1, irs) }; return nil }()
	badFast := xaBeX64CheckIrFull(
		[]any{
			[]any{0, "xfn_bf"},
			[]any{70, 11, 504},
			[]any{22, 4, 11},
			[]any{5, "be", "rt_sb_stack_err"},
			[]any{21},
		},
		nil,
		0,
		nil,
		8208,
	)
	badSmall := xaBeX64CheckIrFull(
		[]any{
			[]any{0, "xfn_bs"},
			[]any{70, 11, 504},
			[]any{28, 11, 11},
			[]any{5, "e", ".Lsg_0"},
			[]any{11, 11, 4112},
			[]any{5, "b", "rt_sb_stack_err"},
			[]any{22, 4, 11},
			[]any{5, "be", "rt_sb_stack_err"},
			[]any{0, ".Lsg_0"},
			[]any{21},
		},
		nil,
		0,
		nil,
		8208,
	)
	badSkip := xaBeX64CheckIrFull(
		[]any{
			[]any{0, "xfn_bk"},
			[]any{70, 11, 504},
			[]any{28, 11, 11},
			[]any{5, "e", ".Lwrong"},
			[]any{11, 11, 8208},
			[]any{5, "b", "rt_sb_stack_err"},
			[]any{22, 4, 11},
			[]any{5, "be", "rt_sb_stack_err"},
			[]any{0, ".Lsg_0"},
			[]any{21},
		},
		nil,
		0,
		nil,
		8208,
	)
	okBig := xaBeX64CheckIrFull(
		[]any{
			[]any{0, "xfn_ok"},
			[]any{70, 11, 504},
			[]any{28, 11, 11},
			[]any{5, "e", ".Lsg_0"},
			[]any{11, 11, 8208},
			[]any{5, "b", "rt_sb_stack_err"},
			[]any{22, 4, 11},
			[]any{5, "be", "rt_sb_stack_err"},
			[]any{0, ".Lsg_0"},
			[]any{21},
		},
		nil,
		0,
		nil,
		8208,
	)
	okAl16 := xaBeX64CheckIrFull([]any{[]any{51}, []any{0, "rt_al16"}, []any{21}}, nil, 0, true, 0)
	okAl32 := xaBeX64CheckIrFull([]any{[]any{191}, []any{0, "rt_al32"}, []any{21}}, nil, 0, true, 0)
	badAl := xaBeX64CheckIrFull([]any{[]any{51}, []any{21}}, nil, 0, true, 0)
	ok := alAnd(
		(!alTruthy(xaAirErrP(cr))),
		func() any {
			return alAnd(
				pairp(bigIr),
				func() any {
					return alAnd(
						xaBeX64ChkGuardAtP(alTail(bigIr), 8208),
						func() any {
							return alAnd(
								xaBeX64IrHasExactOpP(bigIr, []any{28, 11, 11}),
								func() any {
									return alAnd(
										xaBeX64IrHasExactOpP(bigIr, []any{5, "b", "rt_sb_stack_err"}),
										func() any {
											return alAnd(
												pairp(smlIr),
												func() any {
													return alAnd(
														xaBeX64ChkGuardAtP(alTail(smlIr), 0),
														func() any {
															return alAnd(
																(!(alTruthy(xaBeX64IrHasExactOpP(smlIr, []any{28, 11, 11})))),
																func() any {
																	return alAnd(
																		(!(alTruthy(xaBeX64IrHasExactOpP(smlIr, []any{5, "b", "rt_sb_stack_err"})))),
																		func() any {
																			return alAnd(
																				(alHead(badFast) == nil),
																				func() any {
																					return alAnd(
																						(alHead(badSmall) == nil),
																						func() any {
																							return alAnd(
																								(alHead(badSkip) == nil),
																								func() any {
																									return alAnd(
																										alHead(okBig),
																										func() any {
																											return alAnd(
																												alHead(okAl16),
																												func() any {
																													return alAnd(alHead(okAl32), func() any { return (alHead(badAl) == nil) })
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
		return true
	} else {
		return []any{
			alSym("cr"),
			(!alTruthy(xaAirErrP(cr))),
			alSym("big"),
			alAnd(pairp(bigIr), func() any { return xaBeX64ChkGuardAtP(alTail(bigIr), 8208) }),
			alSym("sml"),
			alAnd(pairp(smlIr), func() any { return xaBeX64ChkGuardAtP(alTail(smlIr), 0) }),
			alSym("bf"),
			alHead(badFast),
			alSym("bs"),
			alHead(badSmall),
			alSym("bk"),
			alHead(badSkip),
			alSym("ok"),
			alHead(okBig),
		}
	}
}

// Count post-prologue nil-scrub stores `(142 5 off 7)` (`off < -8`) appearing after the first local label.
// local
func xaBeX64CountBodyNilScrubs(xs any, seenLbl any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		sl := alOr(
			seenLbl,
			func() any {
				return alAnd((op == 0), func() any { return xaBeX64PeepLocalLblP(nth(1, ins)) })
			},
		)
		hit := alAnd(
			sl,
			func() any {
				return ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < -8) && alEqual(nth(3, ins), 7))
			},
		)
		return xaBeX64CountBodyNilScrubs(
			alTail(xs),
			sl,
			func() any { if alTruthy(hit) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Verify loop-header dead GC-slot scrubbing declines fast RA (no backward liveness) and safepoint-free loops,
// while still scrubbing dead assigned GC slots on allocating loops. Raises on failure.
func xaBeX64BackedgeScrubSelftest() any {
	src := "(air-module bs_scrub\n              (func f_pure_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (a val) (call.rt (sym rt_b_cons) x x))\n                  (= (b val) (call.rt (sym rt_b_cons) a x))\n                  (= (c val) (call.rt (sym rt_b_cons) b a))\n                  (= (d val) (call.rt (sym rt_b_cons) c b))\n                  (= (e val) (call.rt (sym rt_b_cons) d c))\n                  (= (f1 val) (call.rt (sym rt_b_cons) e a))\n                  (= (f2 val) (call.rt (sym rt_b_cons) f1 b))\n                  (= (f3 val) (call.rt (sym rt_b_cons) f2 c))\n                  (= (f4 val) (call.rt (sym rt_b_cons) f3 d))\n                  (jump (lh (i 0) (i 0))))\n                (block lh ((i i64) (acc i64)) (attrs loop-header)\n                  (= (c0 b1) (l.ge i n))\n                  (br c0 exit body))\n                (block body ()\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (na i64) (l.xor acc ni))\n                  (jump (lh ni na)))\n                (block exit ()\n                  (= (r val) (call.rt (sym rt_b_cons) x x))\n                  (ret r)))\n              (func f_fast_edge ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (k val) (call.rt (sym rt_b_cons) x x))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (u val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (eq2 b1) (l.eq i (i 2)))\n                  (br eq2 (lh ni k) (lh ni u)))\n                (block exit ()\n                  (ret acc)))\n              (func f_alloc_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (t1 val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (t2 val) (call.rt (sym rt_b_cons) t1 acc))\n                  (= (t3 val) (call.rt (sym rt_b_cons) t2 acc))\n                  (= (t4 val) (call.rt (sym rt_b_cons) t3 acc))\n                  (= (t5 val) (call.rt (sym rt_b_cons) t4 acc))\n                  (= (t6 val) (call.rt (sym rt_b_cons) t5 t1))\n                  (= (t7 val) (call.rt (sym rt_b_cons) t6 t2))\n                  (= (t8 val) (call.rt (sym rt_b_cons) t7 t3))\n                  (= (t9 val) (call.rt (sym rt_b_cons) t8 t4))\n                  (= (ni i64) (l.add i (i 1)))\n                  (jump (lh ni t9)))\n                (block exit ()\n                  (ret acc))))"
	pr := xaAirParseStr(src)
	rFull := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileMod(alTail(pr), map[any]any{}, xaCmodNew(), nil) }; return xaAirErr("bs parse") }()
	rFast := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileMod(alTail(pr), map[any]any{}, xaCmodNew(), true) }; return xaAirErr("bs parse") }()
	irsFull := func() any { if alTruthy(xaAirErrP(rFull)) { return nil }; return nth(0, alTail(rFull)) }()
	irsFast := func() any { if alTruthy(xaAirErrP(rFast)) { return nil }; return nth(0, alTail(rFast)) }()
	if (pairp(irsFull) &&
		pairp(irsFast) &&
		(xaBeX64CountBodyNilScrubs(nth(0, irsFull), nil, 0) == 0) &&
		(xaBeX64CountBodyNilScrubs(nth(1, irsFast), nil, 0) == 0) &&
		(xaBeX64CountBodyNilScrubs(nth(2, irsFull), nil, 0) > 0)) {
		return true
	} else {
		panic(alCat("x64 selftest: backedge scrub: ", alStr([]any{
	func() any { if alTruthy(xaAirErrP(rFull)) { return rFull }; return alSym("ok") }(),
	func() any { if alTruthy(xaAirErrP(rFast)) { return rFast }; return alSym("ok") }(),
	func() any { if pairp(irsFull) { return xaBeX64CountBodyNilScrubs(nth(0, irsFull), nil, 0) }; return -1 }(),
	func() any { if pairp(irsFast) { return xaBeX64CountBodyNilScrubs(nth(1, irsFast), nil, 0) }; return -1 }(),
	func() any { if pairp(irsFull) { return xaBeX64CountBodyNilScrubs(nth(2, irsFull), nil, 0) }; return -1 }(),
})))
	}
}

// Comprehensive built-in self-test covering runtime ABIs, full/fast RA codegen, SIMD/FP/atomics,
// arenas/catches, privileged ops, SIB addressing, branch fusion, jump tables, and frameless retry.
// Main entry point of x86-64 backend selftest: parses an AIR-L test module and cascades check batches.
func xaBeX64Selftest() any {
	_jtblMaskCheck := xaBeX64JtblMaskSelftest()
	_bsScrubCheck := xaBeX64BackedgeScrubSelftest()
	_peepSextCheck := xaBeX64PeepSextSelftest()
	_peepCtzCheck := xaBeX64PeepCtzSelftest()
	_rotateCheck := xaBeX64RotateSelftest()
	_mmioCheck := xaBeX64MmioSelftest()
	_crfDemoteCheck := xaBeX64CrfDemoteSelftest()
	_nhrHardenCheck := xaBeX64NhrHardenSelftest()
	_dssNhrCheck := xaBeX64DssNhrSelftest()
	_vsibCheck := xaBeX64VsibSelftest()
	_rawMvPeepCheck := xaBeX64RawMvPeepSelftest()
	_noopTmpsaveCheck := xaBeX64NoopTmpsaveSelftest()
	_wordAbiCheck := xaWordAbiSelftest()
	abiVec := xaBeX64RtAbi("rt_b_vec")
	abiCons := xaBeX64RtAbi("rt_b_cons")
	abiFxadd := xaBeX64RtAbi("rt_b_fx_add")
	abiVsum := xaBeX64RtAbi("rt_b_i64_vec_sum")
	abiAuw := xaBeX64RtAbi("rt_arena_unwind_to")
	abiSelf := xaBeX64RtAbi("rt_b_self")
	abiUnk := xaBeX64RtAbi("rt_b_custom_unknown")
	abiSchk := xaBeX64RtAbi("rt_slice_chk")
	abiSrstr := xaBeX64RtAbi("rt_str_range_to_str")
	abiSrsym := xaBeX64RtAbi("rt_str_range_to_sym")
	abiMgsr := xaBeX64RtAbi("rt_map_get_str_range")
	abiSreq := xaBeX64RtAbi("rt_str_range_eq")
	abiNump := xaBeX64RtAbi("rt_b_numberp")
	abiV2i := xaBeX64RtAbi("rt_val_to_i64")
	abiI2v := xaBeX64RtAbi("rt_i64_to_val")
	abiFbox := xaBeX64RtAbi("rt_f64_box_slow")
	abiRst := xaBeX64RtAbi("rt_b_recv_stash_take")
	abiRsp := xaBeX64RtAbi("rt_b_recv_stash_put")
	abiRdl := xaBeX64RtAbi("rt_b_recv_deadline")
	abiRmb := xaBeX64RtAbi("rt_b_recv_mbox_raw")
	abiPar := xaBeX64RtAbi("rt_b_par_run")
	abiFut := xaBeX64RtAbi("rt_b_future")
	abiFrc := xaBeX64RtAbi("rt_b_force")
	abiSpw := xaBeX64RtAbi("rt_b_spawn")
	abiSnd := xaBeX64RtAbi("rt_b_send")
	abiRcv := xaBeX64RtAbi("rt_b_recv")
	abiRtm := xaBeX64RtAbi("rt_b_recv_timeout")
	abiMon := xaBeX64RtAbi("rt_b_monitor")
	abiPmp := xaBeX64RtAbi("rt_b_pmap")
	abiPmv := xaBeX64RtAbi("rt_b_pmap_vec")
	abiPfd := xaBeX64RtAbi("rt_b_pfold")
	abiHmc := xaBeX64RtAbi("rt_b_hmac_sha256")
	hijackFm := alPut(alPut(map[any]any{}, "__xa_b_bogus", []any{"xfn_evil2", "xclo_evil2", 1}), "__xa_b_car", []any{"xfn_evil", "xclo_evil", 1})
	return xaBeX64SelftestC2(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
		},
	)
}

// Continuation #1 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC2(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := (alEqual(nth(2, abiVec), true) &&
		alEq(nth(5, abiVec), alSym("variadic")) &&
		alEqual(nth(3, abiVec), true) &&
		(nth(2, abiCons) == nil) &&
		alEq(nth(5, abiCons), alSym("fixed")) &&
		alEqual(nth(1, abiCons), 2) &&
		(nth(2, abiFxadd) == nil) &&
		(nth(3, abiFxadd) == nil) &&
		alEqual(nth(3, abiVsum), true) &&
		alEqual(nth(3, abiSelf), true) &&
		(nth(3, abiAuw) == nil) &&
		(nth(2, abiUnk) == nil) &&
		alEqual(nth(3, abiUnk), true) &&
		(xaListLen(nth(4, abiUnk)) == 25) &&
		alEqual(nth(1, abiSchk), 3) &&
		(nth(2, abiSchk) == nil) &&
		(nth(3, abiSchk) == nil) &&
		alEqual(nth(1, abiSrstr), 3) &&
		(nth(2, abiSrstr) == nil) &&
		alEqual(nth(3, abiSrstr), true) &&
		alEqual(nth(1, abiSrsym), 3) &&
		(nth(2, abiSrsym) == nil) &&
		alEqual(nth(3, abiSrsym), true) &&
		alEqual(nth(1, abiMgsr), 4) &&
		(nth(2, abiMgsr) == nil) &&
		(nth(3, abiMgsr) == nil) &&
		alEqual(nth(1, abiSreq), 4) &&
		(nth(2, abiSreq) == nil) &&
		(nth(3, abiSreq) == nil) &&
		alEqual(nth(1, abiNump), 1) &&
		(nth(2, abiNump) == nil) &&
		(nth(3, abiNump) == nil) &&
		alEqual(nth(1, abiV2i), 1) &&
		(nth(2, abiV2i) == nil) &&
		(nth(3, abiV2i) == nil) &&
		alEqual(nth(1, abiI2v), 1) &&
		(nth(2, abiI2v) == nil) &&
		alEqual(nth(3, abiI2v), true) &&
		alEqual(nth(1, abiFbox), 1) &&
		(nth(2, abiFbox) == nil) &&
		alEqual(nth(3, abiFbox), true) &&
		alEqual(nth(1, abiRst), 0) &&
		(nth(2, abiRst) == nil) &&
		(nth(3, abiRst) == nil) &&
		alEqual(nth(1, abiRsp), 1) &&
		(nth(2, abiRsp) == nil) &&
		(nth(3, abiRsp) == nil) &&
		alEqual(nth(1, abiRdl), 1) &&
		(nth(2, abiRdl) == nil) &&
		(nth(3, abiRdl) == nil) &&
		alEqual(nth(1, abiRmb), 1) &&
		(nth(2, abiRmb) == nil) &&
		alEqual(nth(3, abiRmb), true) &&
		alEqual(nth(1, abiPar), 1) &&
		(nth(2, abiPar) == nil) &&
		alEqual(nth(3, abiPar), true) &&
		alEqual(nth(1, abiFut), 1) &&
		(nth(2, abiFut) == nil) &&
		alEqual(nth(3, abiFut), true) &&
		alEqual(nth(1, abiFrc), 1) &&
		(nth(2, abiFrc) == nil) &&
		alEqual(nth(3, abiFrc), true) &&
		alEqual(nth(1, abiSpw), 2) &&
		(nth(2, abiSpw) == nil) &&
		alEqual(nth(3, abiSpw), true) &&
		alEqual(nth(1, abiSnd), 2) &&
		(nth(2, abiSnd) == nil) &&
		alEqual(nth(3, abiSnd), true) &&
		alEqual(nth(1, abiRcv), 0) &&
		(nth(2, abiRcv) == nil) &&
		alEqual(nth(3, abiRcv), true) &&
		alEqual(nth(1, abiRtm), 1) &&
		(nth(2, abiRtm) == nil) &&
		alEqual(nth(3, abiRtm), true) &&
		alEqual(nth(1, abiMon), 1) &&
		(nth(2, abiMon) == nil) &&
		alEqual(nth(3, abiMon), true) &&
		alEqual(nth(1, abiPmp), 2) &&
		(nth(2, abiPmp) == nil) &&
		alEqual(nth(3, abiPmp), true) &&
		alEqual(nth(1, abiPmv), 2) &&
		(nth(2, abiPmv) == nil) &&
		alEqual(nth(3, abiPmv), true) &&
		alEqual(nth(1, abiPfd), 4) &&
		(nth(2, abiPfd) == nil) &&
		alEqual(nth(3, abiPfd), true) &&
		alEqual(nth(1, abiHmc), 2) &&
		(nth(2, abiHmc) == nil) &&
		alEqual(nth(3, abiHmc), true) &&
		alEqual(xaBeX64CloLbl("__xa_b_car", hijackFm), "rt_clo_car") &&
		(xaBeX64CloLbl("__xa_b_bogus", hijackFm) == nil))
	airSrc := xaBeX64SelftestAirSrc()
	pr := xaAirParseStr(airSrc)
	parsedOk := alHead(pr)
	modIr := func() any { if alTruthy(parsedOk) { return alTail(pr) }; return nil }()
	fnLblMap := func() any {
		m := map[any]any{}
		m_2 := alPut(m, "helper", []any{"xfn_helper", "xclo_helper", 7})
		m_3 := alPut(m_2, "arith_ops", []any{"xfn_arith_ops", "xclo_arith_ops", 4})
		m_4 := alPut(m_3, "fp10_mix", []any{"xfn_fp10_mix", "xclo_fp10_mix", 11})
		m_5 := alPut(m_4, "simd_mem", []any{"xfn_simd_mem", "xclo_simd_mem", 2})
		m_6 := alPut(m_5, "arena_catch_mv", []any{"xfn_arena_catch_mv", "xclo_arena_catch_mv", 2})
		m_7 := alPut(m_6, "tc_catch", []any{"xfn_tc_catch", "xclo_tc_catch", 3})
		m_8 := alPut(m_7, "tail_fp_target", []any{"xfn_tail_fp_target", "xclo_tail_fp_target", 2})
		m_9 := alPut(m_8, "tail_fp_swap", []any{"xfn_tail_fp_swap", "xclo_tail_fp_swap", 2})
		m_10 := alPut(m_9, "tail_leaf", []any{"xfn_tail_leaf", "xclo_tail_leaf", 2})
		m_11 := alPut(m_10, "self_gc", []any{"xfn_self_gc", "xclo_self_gc", 1})
		m_12 := alPut(m_11, "m3_features", []any{"xfn_m3_features", "xclo_m3_features", 4})
		return m_12
	}()
	cmod0 := xaCmodNew()
	resFull := func() any { if alTruthy(parsedOk) { return xaBeX64CompileMod(modIr, fnLblMap, cmod0, nil) }; return xaAirErr("parse failed") }()
	resFast := func() any { if alTruthy(parsedOk) { return xaBeX64CompileMod(modIr, fnLblMap, cmod0, true) }; return xaAirErr("parse failed") }()
	fullOk := alAnd(
		(!alTruthy(xaAirErrP(resFull))),
		func() any {
			return xaBeX64CheckAllFnsIr(nth(0, alTail(resFull)), xaAirModFuncs(modIr))
		},
	)
	fastOk := alAnd(
		(!alTruthy(xaAirErrP(resFast))),
		func() any {
			return xaBeX64CheckAllFnsIr(nth(0, alTail(resFast)), xaAirModFuncs(modIr))
		},
	)
	m3Ir := func() any { if alTruthy(fullOk) { return alHead(reverse(nth(0, alTail(resFull)))) }; return nil }()
	arithIr := func() any { if alTruthy(fullOk) { return nth(1, nth(0, alTail(resFull))) }; return nil }()
	simdIr := func() any { if alTruthy(fullOk) { return nth(3, nth(0, alTail(resFull))) }; return nil }()
	leafIr := func() any { if alTruthy(fullOk) { return nth(8, nth(0, alTail(resFull))) }; return nil }()
	selfGcIr := func() any { if alTruthy(fullOk) { return nth(9, nth(0, alTail(resFull))) }; return nil }()
	return xaBeX64SelftestC3(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
		},
	)
}

// Continuation #2 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC3(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alAnd(
		fullOk,
		func() any {
			return alAnd(
				xaBeX64IrHasOpP(arithIr, 161),
				func() any {
					return alAnd(
						xaBeX64IrHasOpP(arithIr, 162),
						func() any {
							return alAnd(
								(!(alTruthy(xaBeX64IrHasOpP(arithIr, 105)))),
								func() any {
									return alAnd(
										xaBeX64IrHasOpP(simdIr, 110),
										func() any {
											return alAnd(
												(!(alTruthy(xaBeX64IrHasOpP(simdIr, 105)))),
												func() any {
													return alAnd(
														(!(alTruthy(xaBeX64IrHasOpP(leafIr, 76)))),
														func() any {
															return alAnd(
																(!(alTruthy(xaBeX64IrHasOpP(leafIr, 28)))),
																func() any {
																	return alAnd(
																		xaBeX64IrHasOpP(m3Ir, 44),
																		func() any {
																			return alAnd(
																				xaBeX64IrHasOpP(m3Ir, 60),
																				func() any {
																					return alAnd(
																						xaBeX64IrHasOpP(m3Ir, 68),
																						func() any {
																							return alAnd(
																								xaBeX64IrHasLblRefP(m3Ir, "xpc_42_c"),
																								func() any {
																									return xaBeX64IrHasLblRefP(m3Ir, "xpc_42_t")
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
	peepOk := func() any {
		if alTruthy(fullOk) {
			p0 := xaPeepholeForMod(alHead(nth(0, alTail(resFull))), nth(1, alTail(resFull)))
			return (pairp(p0) && alEqual(alHead(p0), []any{0, "xfn_helper"}))
		} else {
			return nil
		}
	}()
	vbSrc := "(air-module vb_mod\n              (func vb_test ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (w i64) (l.val.bits x))\n                  (= (y val) (l.fix.word w) (attr tag0 t))\n                  (ret y))))"
	vbPr := xaAirParseStr(vbSrc)
	vbRes := func() any { if alTruthy(alHead(vbPr)) { return xaBeX64CompileFn(alHead(xaAirModFuncs(alTail(vbPr))), fnLblMap, map[any]any{}, cmod0, nil) }; return xaAirErr("vb parse failed") }()
	vbOk := alAnd(
		(!alTruthy(xaAirErrP(vbRes))),
		func() any {
			return alAnd(
				alHead(xaBeX64CheckIr(nth(0, alTail(vbRes)), nil, 0)),
				func() any {
					return (!(alTruthy(xaBeX64IrHasOpP(nth(0, alTail(vbRes)), 31))))
				},
			)
		},
	)
	csSrc := "(air-module cs_mod\n              (func cs_fn ((x val)) -> (val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((x val))\n                  (= (me val) (h.const nil))\n                  (= (p val) (call.rt (sym rt_b_cons) me x))\n                  (= (r val) (call.rt (sym rt_b_cons) p me))\n                  (ret r))))"
	csPr := xaAirParseStr(csSrc)
	csFn0 := func() any { if alTruthy(alHead(csPr)) { return alHead(xaAirModFuncs(alTail(csPr))) }; return nil }()
	csBlk0 := func() any { if (csFn0 == nil) { return nil }; return xaAirVBlkAt(xaAirFnBlocks(csFn0), 0) }()
	csInsts := func() any {
		if (csBlk0 == nil) {
			return nil
		} else {
			return xaAirListToVec(
				[]any{
					xaAirMkInst([]any{[]any{"me", "val"}}, "l.clo.self", nil, nil, nil, nil),
					xaAirVInstAt(xaAirBlkInsts(csBlk0), 1),
					xaAirVInstAt(xaAirBlkInsts(csBlk0), 2),
				},
			)
		}
	}()
	csFn1 := func() any {
		if (csFn0 == nil) {
			return nil
		} else {
			return xaAirMkFn(
				xaAirFnName(csFn0),
				xaAirFnParams(csFn0),
				xaAirFnRets(csFn0),
				xaAirFnEffects(csFn0),
				xaAirFnCaps(csFn0),
				xaAirListToVec(
					[]any{
						xaAirMkBlk(
							0,
							"entry",
							xaAirBlkParams(csBlk0),
							csInsts,
							xaAirBlkTerm(csBlk0),
							xaAirBlkAttrs(csBlk0),
						),
					},
				),
				xaAirFnValtbl(csFn0),
				xaAirFnValord(csFn0),
				xaAirFnBlkidx(csFn0),
				xaAirFnAttrs(csFn0),
			)
		}
	}()
	csResFull := func() any { if (csFn1 == nil) { return xaAirErr("cs parse") }; return xaBeX64CompileFn(csFn1, fnLblMap, map[any]any{}, cmod0, nil) }()
	csResFast := func() any { if (csFn1 == nil) { return xaAirErr("cs parse") }; return xaBeX64CompileFn(csFn1, fnLblMap, map[any]any{}, cmod0, true) }()
	return xaBeX64SelftestC4(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
		},
	)
}

// Continuation #3 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC4(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alAnd(
		(!alTruthy(xaAirErrP(csResFull))),
		func() any {
			return alAnd(
				(!alTruthy(xaAirErrP(csResFast))),
				func() any {
					return alAnd(
						xaBeX64IrHasPushiP(nth(0, alTail(csResFull))),
						func() any {
							return alAnd(
								xaBeX64IrHasPushiP(nth(0, alTail(csResFast))),
								func() any {
									return alAnd(
										xaBeX64IrHasR10CopyP(nth(0, alTail(csResFull))),
										func() any {
											return xaBeX64IrHasR10CopyP(nth(0, alTail(csResFast)))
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
	parCmod := makeXaCmod(
		xaCmodXcmcode(cmod0),
		xaCmodXcmcold(cmod0),
		xaCmodXcmid(cmod0),
		xaCmodXcmfuns(cmod0),
		xaCmodXcmfunord(cmod0),
		xaCmodXcmglobs(cmod0),
		xaCmodXcmglobord(cmod0),
		xaCmodXcmtops(cmod0),
		xaCmodXcmlams(cmod0),
		xaCmodXcmsyms(cmod0),
		xaCmodXcmsymord(cmod0),
		xaCmodXcmstrs(cmod0),
		xaCmodXcmstrord(cmod0),
		xaCmodXcmbigs(cmod0),
		xaCmodXcmbigord(cmod0),
		xaCmodXcmquos(cmod0),
		xaCmodXcmdata(cmod0),
		xaCmodXcminline(cmod0),
		xaCmodXcmlocals(cmod0),
		xaCmodXcmexports(cmod0),
		xaCmodXcmfixparams(cmod0),
		xaCmodXcmprof(cmod0),
		"_p2_",
		xaCmodXcmpure(cmod0),
		xaCmodXcmo2(cmod0),
		xaCmodXcmqlbls(cmod0),
		nil,
	)
	parLblOk := alEqual(alHead(xaBeX64NewDataLbl("xjtbl_", []any{nil, nil, parCmod})), "_p2_xjtbl_1")
	negChk := xaBeX64CheckIr([]any{[]any{0, "xfn_bad"}, []any{21}}, true, 2)
	negOk := (alHead(negChk) == nil)
	h2Src := "(air-module h2_mod\n              (func h2_fn ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (c val) (h.const 576460752303423488))\n                  (= (w i64) (l.val.bits c))\n                  (= (s i64) (l.shl (i 1) w))\n                  (= (r i64) (l.rotr32 (i 305419896) w))\n                  (= (sm i64) (l.add s r))\n                  (= (sh i64) (l.shl sm (i 3)))\n                  (= (out val) (l.fix.word sh) (attr tag0 t))\n                  (ret out))))"
	h2Pr := xaAirParseStr(h2Src)
	h2Opt := func() any { if alTruthy(alHead(h2Pr)) { return xaAirOptLFn(alHead(xaAirModFuncs(alTail(h2Pr)))) }; return nil }()
	h2Res := func() any { if (h2Opt == nil) { return xaAirErr("h2 parse failed") }; return xaBeX64CompileFn(h2Opt, fnLblMap, map[any]any{}, cmod0, nil) }()
	h2Ok := alAnd(
		(!alTruthy(xaAirErrP(h2Res))),
		func() any {
			return alHead(xaBeX64CheckIr(nth(0, alTail(h2Res)), nil, 0))
		},
	)
	selfCountedOk := alAnd(fullOk, func() any { return xaBeX64IrHasPushiP(selfGcIr) })
	privSrc := "(air-module priv_mod\n              (attrs privileged)\n              (func rt_priv_test ((x i64)) -> (val)\n                (attrs (effects read hp) noguard (entry \"rt_alias_test\"))\n                (block entry ((x i64))\n                  (= (hp i64) (l.hp.get))\n                  (= (hl i64) (l.hl.get))\n                  (= (fp i64) (l.fp.get))\n                  (= (p0 ptr) (l.i64.to.ptr hp))\n                  (= (p1 ptr) (l.ptr.add p0 (i 16)))\n                  (= (p2 ptr) (l.ptr.add p1 x))\n                  (= (a0 i64) (l.ptr.to.i64 p2))\n                  (= (sa i64) (l.sym.addr (sym rt_val_t)))\n                  (= (sum0 i64) (l.add a0 hl))\n                  (= (sum1 i64) (l.add sum0 fp))\n                  (= (sum2 i64) (l.add sum1 sa))\n                  (l.hp.set hp)\n                  (l.hl.set hl)\n                  (= (out val) (l.val.from.i64 sum2))\n                  (ret out))))"
	privPr := xaAirParseStr(privSrc)
	privMod := func() any { if alTruthy(alHead(privPr)) { return alTail(privPr) }; return nil }()
	privNoprivErr := func() any { if (privMod == nil) { return nil }; return xaAirErrP(xaBeX64CompileMod(privMod, fnLblMap, cmod0, nil)) }()
	privResFull := func() any { if (privMod == nil) { return xaAirErr("priv parse") }; return xaBeX64CompileModOpts(privMod, fnLblMap, cmod0, nil, true) }()
	return xaBeX64SelftestC5(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
		},
	)
}

// Continuation #4 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC5(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := func() any { if (privMod == nil) { return xaAirErr("priv parse") }; return xaBeX64CompileModOpts(privMod, fnLblMap, cmod0, true, true) }()
	privIrFull := func() any { if alTruthy(xaAirErrP(privResFull)) { return nil }; return alHead(nth(0, alTail(privResFull))) }()
	privIrFast := func() any { if alTruthy(xaAirErrP(privResFast)) { return nil }; return alHead(nth(0, alTail(privResFast))) }()
	privOk := alAnd(
		(!(privMod == nil)),
		func() any {
			return alAnd(
				privNoprivErr,
				func() any {
					return alAnd(
						(!alTruthy(xaAirErrP(privResFull))),
						func() any {
							return alAnd(
								(!alTruthy(xaAirErrP(privResFast))),
								func() any {
									return alAnd(
										xaBeX64IrHasLblDefP(privIrFull, "xfn_rt_priv_test"),
										func() any {
											return alAnd(
												xaBeX64IrHasLblDefP(privIrFull, "rt_alias_test"),
												func() any {
													return alAnd(
														xaBeX64IrHasLblDefP(privIrFast, "xfn_rt_priv_test"),
														func() any {
															return alAnd(
																xaBeX64IrHasLblDefP(privIrFast, "rt_alias_test"),
																func() any {
																	return alAnd(
																		(!(alTruthy(xaBeX64IrHasOpP(privIrFull, 70)))),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaBeX64IrHasOpP(privIrFast, 70)))),
																				func() any {
																					return alAnd(
																						xaBeX64IrHasLblRefP(privIrFull, "rt_val_t"),
																						func() any {
																							return alAnd(
																								xaBeX64IrHasLblRefP(privIrFast, "rt_val_t"),
																								func() any {
																									return alAnd(
																										alOr(
																											xaBeX64IrHasOpP(privIrFull, 11),
																											func() any {
																												return alOr(xaBeX64IrHasOpP(privIrFull, 14), func() any { return xaBeX64IrHasOpP(privIrFull, 148) })
																											},
																										),
																										func() any {
																											return alAnd(
																												alOr(
																													xaBeX64IrHasOpP(privIrFast, 11),
																													func() any {
																														return alOr(xaBeX64IrHasOpP(privIrFast, 14), func() any { return xaBeX64IrHasOpP(privIrFast, 148) })
																													},
																												),
																												func() any {
																													return alAnd(
																														alOr(xaBeX64IrHasOpP(privIrFull, 23), func() any { return xaBeX64IrHasOpP(privIrFull, 148) }),
																														func() any {
																															return alAnd(
																																alOr(xaBeX64IrHasOpP(privIrFast, 23), func() any { return xaBeX64IrHasOpP(privIrFast, 148) }),
																																func() any {
																																	return alAnd(
																																		xaBeX64IrHasMovRegP(privIrFull, 12),
																																		func() any {
																																			return alAnd(
																																				xaBeX64IrHasMovRegP(privIrFast, 12),
																																				func() any {
																																					return alAnd(
																																						xaBeX64IrHasMovRegP(privIrFull, 13),
																																						func() any {
																																							return alAnd(
																																								xaBeX64IrHasMovRegP(privIrFast, 13),
																																								func() any {
																																									return alAnd(
																																										xaBeX64IrHasSrcRegP(privIrFull, 5),
																																										func() any {
																																											return alAnd(
																																												xaBeX64IrHasSrcRegP(privIrFast, 5),
																																												func() any {
																																													return alAnd(
																																														alHead(xaBeX64CheckIrOpts(privIrFull, nil, 0, true)),
																																														func() any {
																																															return alHead(xaBeX64CheckIrOpts(privIrFast, nil, 0, true))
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
	m4bSysOk := (alEqual(xaBeX64SysNum("fchmod"), 91) &&
		alEqual(xaBeX64SysNum("prctl"), 157) &&
		alEqual(xaBeX64SysNum("accept4"), 288) &&
		alEqual(xaBeX64SysNum("prlimit64"), 302) &&
		alEqual(xaBeX64SysNum("seccomp"), 317) &&
		alEqual(xaBeX64SysNum("statx"), 332) &&
		alEqual(xaBeX64SysNum("close_range"), 436))
	m4bSrc := "(air-module m4b_x64_mod (attrs privileged)\n              (func m4b_alloca_only ((n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((n i64))\n                  (= (buf0 ptr) (l.alloca (i 24)))\n                  (= (buf1 ptr) (l.alloca (i 16)))\n                  (l.store (type i64) buf0 (i 0) n)\n                  (l.store (type i64) buf1 (i 0) (i 7))\n                  (= (v0 i64) (l.load (type i64) buf0 (i 0)))\n                  (= (v1 i64) (l.load (type i64) buf1 (i 0)))\n                  (= (a0 i64) (l.ptr.to.i64 buf0))\n                  (= (a1 i64) (l.ptr.to.i64 buf1))\n                  (= (s0 i64) (l.add v0 v1))\n                  (= (s1 i64) (l.xor a0 a1))\n                  (= (out i64) (l.add s0 s1))\n                  (ret out)))\n              (func m4b_flush_only ((p i64) (n i64)) -> (i64)\n                (attrs (effects sync) (caps))\n                (block entry ((p i64) (n i64))\n                  (l.icache.flush p n)\n                  (ret n)))\n              (func m4b_sys ((p i64)) -> (i64)\n                (attrs (effects read write trap div sync) (caps io))\n                (block entry ((p i64))\n                  (= (buf ptr) (l.alloca (i 256)))\n                  (= (bi i64) (l.ptr.to.i64 buf))\n                  (= (s0 i64) (l.sys (sym prctl) (i 0) (i 0) (i 0) (i 0) (i 0)))\n                  (= (s1 i64) (l.sys (sym statx) (i -100) p (i 0) (i 0) bi))\n                  (= (s2 i64) (l.sys (sym seccomp) (i 0) (i 0) (i 0)))\n                  (= (r0 i64) (l.add s0 s1))\n                  (= (out i64) (l.add r0 s2))\n                  (ret out))))"
	return xaBeX64SelftestC6(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
		},
	)
}

// Continuation #5 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC6(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := xaAirParseStr(m4bSrc)
	m4bMod := func() any { if alTruthy(alHead(m4bPr)) { return alTail(m4bPr) }; return nil }()
	m4bRes := func() any { if (m4bMod == nil) { return xaAirErr("m4b parse") }; return xaBeX64CompileModOpts(m4bMod, fnLblMap, cmod0, nil, true) }()
	m4bIrs := func() any { if alTruthy(xaAirErrP(m4bRes)) { return nil }; return nth(0, alTail(m4bRes)) }()
	m4bAlIr := func() any { if (m4bIrs == nil) { return nil }; return nth(0, m4bIrs) }()
	m4bFlIr := func() any { if (m4bIrs == nil) { return nil }; return nth(1, m4bIrs) }()
	m4bSyIr := func() any { if (m4bIrs == nil) { return nil }; return nth(2, m4bIrs) }()
	m4bOk := alAnd(
		m4bSysOk,
		func() any {
			return alAnd(
				(!(m4bMod == nil)),
				func() any {
					return alAnd(
						(!alTruthy(xaAirErrP(m4bRes))),
						func() any {
							return alAnd(
								xaBeX64IrHasOpP(m4bAlIr, 18),
								func() any {
									return alAnd(
										xaBeX64IrHasOpP(m4bAlIr, 14),
										func() any {
											return alAnd(
												alHead(xaBeX64CheckIrOpts(m4bAlIr, nil, 0, true)),
												func() any {
													return alAnd(
														(!(alTruthy(xaBeX64IrHasOpP(m4bFlIr, 18)))),
														func() any {
															return alAnd(
																alHead(xaBeX64CheckIrOpts(m4bFlIr, nil, 0, true)),
																func() any {
																	return alAnd(
																		xaBeX64IrHasOpP(m4bSyIr, 53),
																		func() any {
																			return alHead(xaBeX64CheckIrOpts(m4bSyIr, nil, 0, true))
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
	shFr := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		nil,
		nil,
		map[any]any{},
		-16,
		-24,
		-32,
		-40,
		48,
		48,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	shVm := alPut(alPut(map[any]any{}, "b", 1), "a", 0)
	shLm := alPut(alPut(map[any]any{}, 1, "rax"), 0, "rcx")
	shIr := reverse(
		nth(
			0,
			xaBeX64EmitShift(
				57,
				57,
				"shl",
				"i64",
				alCons(alSym("gpr"), 0),
				[]any{alSym("var"), "a"},
				[]any{alSym("var"), "b"},
				shLm,
				shVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	shOk := alAnd(
		xaBeX64IrHasExactOpP(shIr, []any{1, 11, 0}),
		func() any {
			return alAnd(
				xaBeX64IrHasExactOpP(shIr, []any{1, 0, 1}),
				func() any {
					return xaBeX64IrHasExactOpP(shIr, []any{1, 1, 11})
				},
			)
		},
	)
	limOk := alAnd(
		xaBeX64MvOffOkP(7),
		func() any {
			return alAnd(
				(!alTruthy(xaBeX64MvOffOkP(8))),
				func() any {
					return alAnd(
						xaBeX64FpRetCountOkP(8),
						func() any {
							return alAnd(
								(!alTruthy(xaBeX64FpRetCountOkP(9))),
								func() any {
									return alAnd(
										xaBeX64ExtraArgSlotOkP(1023, alSym("gpr")),
										func() any {
											return alAnd(
												(!(alTruthy(xaBeX64ExtraArgSlotOkP(1024, alSym("gpr"))))),
												func() any {
													return alAnd(
														xaBeX64ExtraArgSlotOkP(1022, alSym("simd")),
														func() any {
															return (!(alTruthy(xaBeX64ExtraArgSlotOkP(1023, alSym("simd")))))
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
	sxVm := alPut(alPut(alPut(alPut(alPut(alPut(alPut(map[any]any{}, "r12", 6), "sp", 5), "r13", 4), "bp", 3), "v", 2), "i", 1), "b", 0)
	sxLm := alPut(alPut(alPut(alPut(alPut(alPut(alPut(map[any]any{}, 6, "r12"), 5, "rsp"), 4, "r13"), 3, "rbp"), 2, "rdx"), 1, "rcx"), 0, "rax")
	sxL64 := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 0},
				},
				"i64",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxL32 := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i32"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 4},
					[]any{alSym("imm-i"), 0},
				},
				"i32",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxL8 := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i8"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 0},
				},
				"i8",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxS64 := reverse(
		nth(
			0,
			xaBeX64EmitStorex(
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 0},
					[]any{alSym("var"), "v"},
				},
				map[any]any{},
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxS32 := reverse(
		nth(
			0,
			xaBeX64EmitStorex(
				[]any{
					[]any{alSym("imm-type"), "i32"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 4},
					[]any{alSym("imm-i"), 0},
					[]any{alSym("var"), "v"},
				},
				map[any]any{},
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxS8 := reverse(
		nth(
			0,
			xaBeX64EmitStorex(
				[]any{
					[]any{alSym("imm-type"), "i8"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 0},
					[]any{alSym("var"), "v"},
				},
				map[any]any{},
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxRbp := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "bp"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 0},
				},
				"i64",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxR13 := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "r13"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 0},
				},
				"i64",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxRsp := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "sp"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 0},
				},
				"i64",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxR12 := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "r12"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 0},
				},
				"i64",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxD16 := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 16},
				},
				"i64",
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxSd16 := reverse(
		nth(
			0,
			xaBeX64EmitStorex(
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 16},
					[]any{alSym("var"), "v"},
				},
				map[any]any{},
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	return xaBeX64SelftestC7(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
		},
	)
}

// Continuation #6 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC7(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alAnd(
		xaBeX64IrHasExactOpP(sxL64, []any{44, 2, 0, 1}),
		func() any {
			return alAnd(
				(xaListLen(sxL64) == 1),
				func() any {
					return alAnd(
						xaBeX64IrHasExactOpP(sxL32, []any{120, 2, 0, 1}),
						func() any {
							return alAnd(
								(xaBeX64IrCountOp(sxL32, 34, 0) == 0),
								func() any {
									return alAnd(
										(xaBeX64IrCountOp(sxL32, 36, 0) == 0),
										func() any {
											return alAnd(
												xaBeX64IrHasExactOpP(sxL8, []any{40, 2, 0, 1}),
												func() any {
													return alAnd(
														xaBeX64IrHasExactOpP(sxS64, []any{45, 0, 1, 2}),
														func() any {
															return alAnd(
																(xaListLen(sxS64) == 1),
																func() any {
																	return alAnd(
																		xaBeX64IrHasExactOpP(sxS32, []any{43, 0, 1, 2}),
																		func() any {
																			return alAnd(
																				(xaListLen(sxS32) == 1),
																				func() any {
																					return alAnd(
																						xaBeX64IrHasExactOpP(sxS8, []any{41, 0, 1, 2}),
																						func() any {
																							return alAnd(
																								(xaListLen(sxS8) == 1),
																								func() any {
																									return alAnd(
																										xaBeX64IrHasExactOpP(sxRbp, []any{44, 2, 5, 1}),
																										func() any {
																											return alAnd(
																												xaBeX64IrHasExactOpP(sxR13, []any{44, 2, 13, 1}),
																												func() any {
																													return alAnd(
																														(!(alTruthy(xaBeX64IrHasOpP(sxRsp, 44)))),
																														func() any {
																															return alAnd(
																																xaBeX64IrHasExactOpP(sxRsp, []any{148, 11, 0, 11, 3, 0}),
																																func() any {
																																	return alAnd(
																																		alHead(xaBeX64CheckIrOpts(
																																			alCons([]any{0, "xfn_sx"}, xaAppendFast(sxRsp, []any{[]any{21}})),
																																			nil,
																																			0,
																																			true,
																																		)),
																																		func() any {
																																			return alAnd(
																																				xaBeX64IrHasExactOpP(sxR12, []any{44, 2, 0, 12}),
																																				func() any {
																																					return alAnd(
																																						(xaListLen(sxR12) == 1),
																																						func() any {
																																							return alAnd(
																																								xaBeX64IrHasExactOpP(sxD16, []any{44, 2, 0, 1, 16}),
																																								func() any {
																																									return alAnd(
																																										xaBeX64IrHasExactOpP(sxSd16, []any{45, 0, 1, 2, 16}),
																																										func() any {
																																											return alAnd(
																																												alHead(xaBeX64CheckIrOpts(
																																													alCons([]any{0, "xfn_sx"}, xaAppendFast(sxRbp, []any{[]any{21}})),
																																													nil,
																																													0,
																																													true,
																																												)),
																																												func() any {
																																													return alHead(xaBeX64CheckIrOpts(
																																														alCons([]any{0, "xfn_sx"}, xaAppendFast(sxR13, []any{[]any{21}})),
																																														nil,
																																														0,
																																														true,
																																													))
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
	r3NogcOk := ((nth(3, xaBeX64RtAbi("rt_b_lt")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_b_gt")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_b_le")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_b_ge")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_b_num_eq")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_b_nth")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_f64_both")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_big_cmp_abs")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_el_core")) == nil) &&
		(nth(3, xaBeX64RtAbi("rt_ryu_ent_mv")) == nil) &&
		alEqual(nth(3, xaBeX64RtAbi("rt_b_int")), true) &&
		alEqual(nth(3, xaBeX64RtAbi("rt_b_f64_to_int")), true) &&
		alEqual(nth(3, xaBeX64RtAbi("rt_b_string_to_number")), true) &&
		alEqual(nth(3, xaBeX64RtAbi("rt_b_string_ref")), true) &&
		alEqual(nth(3, xaBeX64RtAbi("rt_b_elt")), true))
	r3Src := "(air-module r3_mod\n              (func r3_clz_leaf ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (z i64) (l.clz x))\n                  (ret z)))\n              (func r3_sel_leaf ((c b1) (a i64) (b i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((c b1) (a i64) (b i64))\n                  (= (s i64) (l.select c a b))\n                  (ret s)))\n              (func r3_load_leaf ((p ptr)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((p ptr))\n                  (= (v i64) (l.load (type i64) p (i 8)))\n                  (= (w i64) (l.shl v (i 2)))\n                  (ret w)))\n              (func r3_bswap_fallback ((x i64)) -> (i64)\n                (attrs (effects trap) (caps))\n                (block entry ((x i64))\n                  (= (y i64) (l.bswap x))\n                  (= (z i64) (call r3_clz_leaf y))\n                  (ret z)))\n              (func r3_mem_ops ((d ptr) (s ptr) (n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr) (n i64))\n                  (l.memset d (i 65) n)\n                  (l.memcpy d s n)\n                  (ret n))))"
	r3Pr := xaAirParseStr(r3Src)
	return xaBeX64SelftestC8(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
		},
	)
}

// Continuation #7 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC8(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := func() any { if alTruthy(alHead(r3Pr)) { return alTail(r3Pr) }; return nil }()
	r3FnMap := func() any {
		m := map[any]any{}
		m_2 := alPut(m, "r3_clz_leaf", []any{"xfn_r3_clz", "xclo_r3_clz", 1})
		m_3 := alPut(m_2, "r3_sel_leaf", []any{"xfn_r3_sel", "xclo_r3_sel", 3})
		m_4 := alPut(m_3, "r3_load_leaf", []any{"xfn_r3_load", "xclo_r3_load", 1})
		m_5 := alPut(m_4, "r3_bswap_fallback", []any{"xfn_r3_bswap", "xclo_r3_bswap", 1})
		m_6 := alPut(m_5, "r3_mem_ops", []any{"xfn_r3_mem", "xclo_r3_mem", 3})
		return m_6
	}()
	r3Res := func() any { if (r3Mod == nil) { return xaAirErr("r3 parse") }; return xaBeX64CompileMod(r3Mod, r3FnMap, cmod0, nil) }()
	r3Irs := func() any { if alTruthy(xaAirErrP(r3Res)) { return nil }; return nth(0, alTail(r3Res)) }()
	r3ClzIr := func() any { if (r3Irs == nil) { return nil }; return nth(0, r3Irs) }()
	r3SelIr := func() any { if (r3Irs == nil) { return nil }; return nth(1, r3Irs) }()
	r3LoadIr := func() any { if (r3Irs == nil) { return nil }; return nth(2, r3Irs) }()
	r3BswIr := func() any { if (r3Irs == nil) { return nil }; return nth(3, r3Irs) }()
	r3MemIr := func() any { if (r3Irs == nil) { return nil }; return nth(4, r3Irs) }()
	selVm := alPut(alPut(alPut(map[any]any{}, "f", 2), "t", 1), "c", 0)
	selLmC := alPut(alPut(alPut(map[any]any{}, 2, "rdx"), 1, "rcx"), 0, "rax")
	selCAlias := reverse(
		nth(
			0,
			xaBeX64EmitSelect(
				alCons(alSym("gpr"), 0),
				[]any{alSym("var"), "c"},
				[]any{alSym("var"), "t"},
				[]any{alSym("imm-i"), 9},
				selLmC,
				selVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	selTAlias := reverse(
		nth(
			0,
			xaBeX64EmitSelect(
				alCons(alSym("gpr"), 1),
				[]any{alSym("var"), "c"},
				[]any{alSym("var"), "t"},
				[]any{alSym("imm-i"), 9},
				selLmC,
				selVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	selFAlias := reverse(
		nth(
			0,
			xaBeX64EmitSelect(
				alCons(alSym("gpr"), 2),
				[]any{alSym("var"), "c"},
				[]any{alSym("imm-i"), 4},
				[]any{alSym("var"), "f"},
				selLmC,
				selVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	selStrC := reverse(
		nth(
			0,
			xaBeX64EmitSelect(
				alCons(alSym("gpr"), 0),
				[]any{alSym("var"), "c"},
				[]any{alSym("imm-str"), "hi"},
				[]any{alSym("imm-nil")},
				selLmC,
				selVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	clzAlias := reverse(
		nth(
			0,
			xaBeX64EmitClzClean(
				alCons(alSym("gpr"), 0),
				[]any{alSym("var"), "c"},
				selLmC,
				selVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	r3Ok := alAnd(
		r3NogcOk,
		func() any {
			return alAnd(
				(!(r3Mod == nil)),
				func() any {
					return alAnd(
						(!alTruthy(xaAirErrP(r3Res))),
						func() any {
							return alAnd(
								xaBeX64CheckAllFnsIr(r3Irs, xaAirModFuncs(r3Mod)),
								func() any {
									return alAnd(
										xaBeX64IrHasOpP(r3ClzIr, 139),
										func() any {
											return alAnd(
												xaBeX64IrHasOpP(r3ClzIr, 33),
												func() any {
													return alAnd(
														(!(alTruthy(xaBeX64IrHasOpP(r3ClzIr, 18)))),
														func() any {
															return alAnd(
																xaBeX64IrHasExactOpP(clzAlias, []any{1, 11, 0}),
																func() any {
																	return alAnd(
																		xaBeX64IrHasExactOpP(clzAlias, []any{4, 0, 127}),
																		func() any {
																			return alAnd(
																				xaBeX64IrHasExactOpP(clzAlias, []any{139, 11, 11}),
																				func() any {
																					return alAnd(
																						xaBeX64IrHasExactOpP(clzAlias, []any{76, "ne", 0, 11}),
																						func() any {
																							return alAnd(
																								xaBeX64IrHasExactOpP(r3MemIr, []any{4, 0, 72340172838076673}),
																								func() any {
																									return alAnd(
																										xaBeX64IrHasOpP(r3MemIr, 37),
																										func() any {
																											return alAnd(
																												xaBeX64IrHasExactOpP(r3MemIr, []any{3, 7, 0, 0}),
																												func() any {
																													return alAnd(
																														xaBeX64IrHasOpP(r3MemIr, 39),
																														func() any {
																															return alAnd(
																																xaBeX64IrHasOpP(r3MemIr, 55),
																																func() any {
																																	return alAnd(
																																		xaBeX64IrHasOpP(r3MemIr, 54),
																																		func() any {
																																			return alAnd(
																																				xaBeX64IrHasOpP(r3SelIr, 76),
																																				func() any {
																																					return alAnd(
																																						(xaBeX64IrCountOp(r3SelIr, 5, 0) == 1),
																																						func() any {
																																							return alAnd(
																																								(!(alTruthy(xaBeX64IrHasOpP(r3SelIr, 7)))),
																																								func() any {
																																									return alAnd(
																																										(!(alTruthy(xaBeX64IrHasOpP(r3SelIr, 18)))),
																																										func() any {
																																											return alAnd(
																																												xaBeX64IrHasExactOpP(selCAlias, []any{28, 0, 0}),
																																												func() any {
																																													return alAnd(
																																														xaBeX64IrHasExactOpP(selCAlias, []any{76, "ne", 0, 1}),
																																														func() any {
																																															return alAnd(
																																																xaBeX64IrHasExactOpP(selTAlias, []any{76, "e", 1, 11}),
																																																func() any {
																																																	return alAnd(
																																																		xaBeX64IrHasExactOpP(selFAlias, []any{76, "ne", 2, 11}),
																																																		func() any {
																																																			return alAnd(
																																																				xaBeX64IrHasOpP(selStrC, 5),
																																																				func() any {
																																																					return alAnd(
																																																						(!(alTruthy(xaBeX64IrHasOpP(r3LoadIr, 18)))),
																																																						func() any {
																																																							return xaBeX64IrHasOpP(r3BswIr, 18)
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
	r4eSrc := "(air-module r4e_mod\n              (func r4e_mcp_imm ((d ptr) (s ptr)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr))\n                  (l.memcpy d s (i 15))\n                  (ret (i 15))))\n              (func r4e_call_clo_fast ((c val) (a val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync) (caps dyn))\n                (block entry ((c val) (a val))\n                  (= (r val) (call.clo c c a))\n                  (ret r))))"
	return xaBeX64SelftestC9(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
		},
	)
}

// Continuation #8 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC9(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := xaAirParseStr(r4eSrc)
	r4eMod := func() any { if alTruthy(alHead(r4ePr)) { return alTail(r4ePr) }; return nil }()
	r4eRes := func() any { if (r4eMod == nil) { return xaAirErr("r4e parse") }; return xaBeX64CompileMod(r4eMod, map[any]any{}, cmod0, nil) }()
	r4eIrs := func() any { if alTruthy(xaAirErrP(r4eRes)) { return nil }; return nth(0, alTail(r4eRes)) }()
	r4eMcpIr := func() any { if (r4eIrs == nil) { return nil }; return nth(0, r4eIrs) }()
	r4eCloIr := func() any { if (r4eIrs == nil) { return nil }; return nth(1, r4eIrs) }()
	r4eOk := alAnd(
		(!(r4eMod == nil)),
		func() any {
			return alAnd(
				(!alTruthy(xaAirErrP(r4eRes))),
				func() any {
					return alAnd(
						xaBeX64CheckAllFnsIr(r4eIrs, xaAirModFuncs(r4eMod)),
						func() any {
							return alAnd(
								(!(alTruthy(xaBeX64IrHasOpP(r4eMcpIr, 55)))),
								func() any {
									return alAnd(
										(!(alTruthy(xaBeX64IrHasOpP(r4eMcpIr, 54)))),
										func() any {
											return alAnd(
												xaBeX64IrHasExactOpP(r4eMcpIr, []any{2, 11, 6, 0}),
												func() any {
													return alAnd(
														xaBeX64IrHasExactOpP(r4eMcpIr, []any{2, 1, 6, 7}),
														func() any {
															return alAnd(
																xaBeX64IrHasExactOpP(r4eMcpIr, []any{3, 7, 0, 11}),
																func() any {
																	return alAnd(
																		xaBeX64IrHasExactOpP(r4eMcpIr, []any{3, 7, 7, 1}),
																		func() any {
																			return alAnd(
																				xaBeX64IrHasCmpImmP(r3MemIr, 64),
																				func() any {
																					return alAnd(
																						xaBeX64IrHasOpP(r3MemIr, 38),
																						func() any {
																							return alAnd(
																								xaBeX64IrHasExactOpP(r4eCloIr, []any{59, 11}),
																								func() any {
																									return xaBeX64IrHasExactOpP(r4eCloIr, []any{9, "rt_call_clo"})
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
	abiF64str := xaBeX64RtAbi("rt_f64_to_str_raw")
	r5Src := "(air-module r5_mod\n              (func r5_ops ((p ptr) (x i64) (y i64)) -> (i64)\n                (attrs (effects read write div) (caps))\n                (block entry ((p ptr) (x i64) (y i64))\n                  (l.store (type i64) p (i 8) (i 0))\n                  (= (w16 i16) (l.load (type i16) p (i 16)))\n                  (l.store (type i16) p (i 16) w16)\n                  (= (w32 i32) (l.trunc x))\n                  (= (w32e i64) (l.sext w32))\n                  (= (m5 i64) (l.mul x (i 5)))\n                  (= (a3 i64) (l.add y w32e))\n                  (= (negp b1) (l.lt x (i 0)))\n                  (= (neg64 i64) (l.zext negp))\n                  (= (s0 i64) (l.add m5 a3))\n                  (= (s1 i64) (l.add s0 neg64))\n                  (jump (loop_hdr s1)))\n                (block loop_hdr ((k i64)) (attrs loop-header)\n                  (= (k1 i64) (l.sub k (i 1)))\n                  (= (done b1) (l.eq k1 (i 0)))\n                  (br done (exit_b k1) (loop_hdr k1)))\n                (block exit_b ((res i64))\n                  (ret res)))\n              (func r5_f64_str ((f f64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((f f64))\n                  (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                  (ret s)))\n              (func r5_cret ((a0 val) (a1 val)) -> (val)\n                (attrs (effects read write move hp trap noreturn) (caps))\n                (block entry ((a0 val) (a1 val))\n                  (h.catch-ret a0 a1))))"
	r5Pr := xaAirParseStr(r5Src)
	r5Mod := func() any { if alTruthy(alHead(r5Pr)) { return alTail(r5Pr) }; return nil }()
	r5Res := func() any { if (r5Mod == nil) { return xaAirErr("r5 parse") }; return xaBeX64CompileMod(r5Mod, map[any]any{}, cmod0, nil) }()
	r5Irs := func() any { if alTruthy(xaAirErrP(r5Res)) { return nil }; return nth(0, alTail(r5Res)) }()
	r5OpsIr := func() any { if (r5Irs == nil) { return nil }; return nth(0, r5Irs) }()
	r5F64Ir := func() any { if (r5Irs == nil) { return nil }; return nth(1, r5Irs) }()
	r5CrIr := func() any { if (r5Irs == nil) { return nil }; return nth(2, r5Irs) }()
	tcAuwIdx := xaBeX64IrIndexExact(r5CrIr, []any{9, "rt_arena_unwind_to"}, 0)
	tcMvcIdx := xaBeX64IrIndexExact(r5CrIr, []any{71, 216, 11}, 0)
	tcMvmIdx := xaBeX64IrIndexExact(r5CrIr, []any{71, 224, 10}, 0)
	return xaBeX64SelftestC10(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
		},
	)
}

// Continuation #9 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC10(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := xaAirParseStr("(air-module wb_only_x64\n                (func wb ((p val) (v val)) -> (val)\n                  (attrs (effects write) (caps))\n                  (block entry ((p val) (v val))\n                    (l.store.wb (type val) p (i 7) v)\n                    (ret p))))")
	wbOnlyRefs := func() any { if alTruthy(alHead(wbOnlyPr)) { return xaAirRtShakeScanModFns(xaAirModFuncs(alTail(wbOnlyPr)), nil) }; return nil }()
	r5Cmp0 := reverse(
		nth(
			0,
			xaBeX64EmitCmpB1(
				"l",
				alCons(alSym("gpr"), 0),
				[]any{alSym("var"), "b"},
				[]any{alSym("imm-i"), 0},
				sxLm,
				sxVm,
				shFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	r5Ok := alAnd(
		alEqual(nth(1, abiF64str), 1),
		func() any {
			return alAnd(
				(nth(2, abiF64str) == nil),
				func() any {
					return alAnd(
						alEqual(nth(3, abiF64str), true),
						func() any {
							return alAnd(
								(!(r5Mod == nil)),
								func() any {
									return alAnd(
										(!alTruthy(xaAirErrP(r5Res))),
										func() any {
											return alAnd(
												xaBeX64CheckAllFnsIr(r5Irs, xaAirModFuncs(r5Mod)),
												func() any {
													return alAnd(
														(tcAuwIdx >= 0),
														func() any {
															return alAnd(
																(tcAuwIdx < tcMvcIdx),
																func() any {
																	return alAnd(
																		(tcAuwIdx < tcMvmIdx),
																		func() any {
																			return alAnd(
																				xaAirRtInListP("rt_rem_slot", wbOnlyRefs),
																				func() any {
																					return alAnd(
																						xaBeX64IrHasExactOpP(r5Cmp0, []any{28, 0, 0}),
																						func() any {
																							return alAnd(
																								xaBeX64IrHasExactOpP(r5Cmp0, []any{140, "s", 0}),
																								func() any {
																									return alAnd(
																										xaBeX64IrHasExactOpP(r5Cmp0, []any{141, 0}),
																										func() any {
																											return alAnd(
																												xaBeX64IrHasOpP(r5OpsIr, 140),
																												func() any {
																													return alAnd(
																														xaBeX64IrHasOpP(r5OpsIr, 141),
																														func() any {
																															return alAnd(
																																(!(alTruthy(xaBeX64IrHasOpP(r5OpsIr, 31)))),
																																func() any {
																																	return alAnd(
																																		xaBeX64IrHasOpP(r5OpsIr, 142),
																																		func() any {
																																			return alAnd(
																																				xaBeX64IrHasOpP(r5OpsIr, 143),
																																				func() any {
																																					return alAnd(
																																						xaBeX64IrHasOpP(r5OpsIr, 144),
																																						func() any {
																																							return alAnd(
																																								xaBeX64IrHasOpP(r5OpsIr, 145),
																																								func() any {
																																									return alAnd(
																																										xaBeX64IrHasOpP(r5OpsIr, 148),
																																										func() any {
																																											return alAnd(
																																												xaBeX64IrHasExactOpP(r5OpsIr, []any{150, 224, 0}),
																																												func() any {
																																													return alAnd(
																																														xaBeX64IrHasOpP(r5OpsIr, 51),
																																														func() any {
																																															return alAnd(
																																																xaBeX64IrHasExactOpP(r5F64Ir, []any{9, "rt_f64_to_str_raw"}),
																																																func() any {
																																																	return alAnd(
																																																		(!(alTruthy(xaBeX64IrHasOpP(r5F64Ir, 80)))),
																																																		func() any {
																																																			return xaBeX64IrHasExactOpP(r5F64Ir, []any{150, 224, 0})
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
	bjPr := xaAirParseStr("(air-module bj_mod (attrs privileged)\n                     (func bj_bug ((a i64) (b i64)) -> (i64)\n                       (attrs (effects div) (caps))\n                       (block entry ((a i64) (b i64))\n                         (= (c b1) (l.lt a b))\n                         (jump (j c)))\n                       (block j ((p b1))\n                         (br p (exit c) (retry)))\n                       (block retry ()\n                         (= (t1 b1) (l.eq a a))\n                         (jump (j t1)))\n                       (block exit ((res b1))\n                         (= (z i64) (l.zext res))\n                         (ret z))))")
	bjMod := func() any { if alTruthy(alHead(bjPr)) { return alTail(bjPr) }; return func() any { panic(alCat("bj parse: ", alTail(bjPr))) }() }()
	bjFmap := alPut(map[any]any{}, "bj_bug", []any{"xfn_bj_bug", "xclo_bj_bug", 2})
	bjRes := xaBeX64CompileModOpts(bjMod, bjFmap, cmod0, nil, true)
	bjIr := func() any { if alTruthy(xaAirErrP(bjRes)) { return nil }; return nth(0, nth(0, alTail(bjRes))) }()
	biAndOk := (xaBeX64AndTestInfo(
		xaAirMkInst(
			[]any{[]any{"t", "i64"}},
			"l.and",
			[]any{[]any{alSym("var"), "x"}, []any{alSym("imm-i"), 7}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{"c", "b1"}},
			"l.eq",
			[]any{[]any{alSym("var"), "t"}, []any{alSym("imm-i"), -9223372036854775808}},
			nil,
			nil,
			nil,
		),
		alPut(map[any]any{}, "t", 1),
		map[any]any{},
		map[any]any{},
		nil,
	) == nil)
	return xaBeX64SelftestC11(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
		},
	)
}

// Continuation #10 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC11(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := (xaBeX64BoolJoinInfo(
		[]any{
			alSym("air-blk"),
			1,
			"j",
			[]any{[]any{"p", "i64", nil}},
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{"q", "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), "p"}, []any{alSym("imm-i"), -9223372036854775808}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				alSym("br"),
				[]any{
					[]any{alSym("var"), "q"},
					[]any{alSym("blk-ref"), "t", nil},
					[]any{alSym("blk-ref"), "f", nil},
				},
				nil,
				nil,
			),
			nil,
		},
		1,
		alPut(alPut(map[any]any{}, "q", 1), "p", 1),
	) == nil)
	flPeep := xaBeX64PeepRun(
		[]any{
			[]any{23, 0, 1},
			[]any{28, 0, 0},
			[]any{5, "e", 10},
			[]any{10, 3, 0},
			[]any{0, 10},
			[]any{76, "o", 2, 1},
		},
		alCons(alPut(map[any]any{}, 10, true), map[any]any{}),
		-1000000000,
		true,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	liveFlags := []any{
		[]any{22, 2, 3},
		[]any{4, 8, 0},
		[]any{7, 10},
		[]any{0, 9},
		[]any{21},
		[]any{0, 10},
		[]any{76, "b", 8, 9},
	}
	zeroLive := xaBeX64PeepRun(
		liveFlags,
		xaBeX64PeepLabelInfo(liveFlags, map[any]any{}, map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	jumpDead := []any{
		[]any{4, 8, 0},
		[]any{7, 10},
		[]any{0, 9},
		[]any{21},
		[]any{0, 10},
		[]any{22, 2, 3},
		[]any{21},
	}
	zeroJump := xaBeX64PeepRun(
		jumpDead,
		xaBeX64PeepLabelInfo(jumpDead, map[any]any{}, map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	zeroDead := xaBeX64PeepRun(
		[]any{[]any{4, 8, 0}, []any{1, 3, 2}, []any{28, 8, 8}, []any{21}},
		alCons(map[any]any{}, map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	removedSink := []any{
		[]any{10, 7, 0},
		[]any{4, 11, 0},
		[]any{1, 8, 9},
		[]any{1, 10, 12},
		[]any{32, 6, 0},
		[]any{5, "e", 9},
		[]any{4, 0, 7},
		[]any{0, 9},
		[]any{21},
	}
	zeroThroughO2 := xaPeepholeO2(
		xaBeX64PeepRun(
			removedSink,
			xaBeX64PeepLabelInfo(removedSink, map[any]any{}, map[any]any{}),
			-1000000000,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
		),
	)
	testAfterNop := []any{
		[]any{32, 6, 0},
		[]any{28, 6, 6},
		[]any{5, "e", 9},
		[]any{4, 0, 1},
		[]any{0, 9},
		[]any{21},
	}
	testThroughO2 := xaPeepholeO2(
		xaBeX64PeepRun(
			testAfterNop,
			alCons(map[any]any{}, map[any]any{}),
			-1000000000,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
		),
	)
	testO2Tail := []any{[]any{5, "e", 9}, []any{4, 0, 1}, []any{0, 9}, []any{21}}
	leaCopy := xaBeX64PeepRun(
		[]any{[]any{14, 11, 2, 8}, []any{1, 2, 11}, []any{14, 11, 2, 8}, []any{21}},
		alCons(map[any]any{}, map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	leaLive := []any{[]any{14, 11, 2, 8}, []any{1, 2, 11}, []any{14, 11, 11, 8}, []any{21}}
	pInv := xaBeX64PeepRun(
		[]any{
			[]any{5, "e", 10},
			[]any{7, 20},
			[]any{51},
			[]any{0, 9},
			[]any{0, 10},
			[]any{7, 11},
			[]any{0, 11},
			[]any{0, 20},
		},
		alCons(alPut(alPut(alPut(map[any]any{}, 20, true), 11, true), 10, true), map[any]any{}),
		-1000000000,
		true,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	pDmv := xaBeX64PeepRun(
		[]any{
			[]any{1, 3, 11},
			[]any{1, 3, 10},
			[]any{4, 1, 0},
			[]any{51},
			[]any{0, 10},
			[]any{14, 2, 3, 8},
			[]any{22, 2, 1},
		},
		alCons(alPut(map[any]any{}, 10, true), map[any]any{}),
		-1000000000,
		true,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	pAdd := xaBeX64PeepRun(
		[]any{
			[]any{11, 0, 16},
			[]any{11, 0, 7},
			[]any{1, 1, 3},
			[]any{12, 1, 5},
			[]any{2, 1, 1, 16},
			[]any{21},
		},
		alCons(map[any]any{}, map[any]any{}),
		-1000000000,
		true,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	sxSpVm := alPut(alPut(alPut(map[any]any{}, "v", 2), "i", 1), "b", 0)
	sxSpLm := alPut(alPut(alPut(map[any]any{}, 2, "rdx"), 1, []any{alSym("raw-slot"), 0}), 0, "rax")
	sxSpFr := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		nil,
		nil,
		alPut(map[any]any{}, 0, -16),
		-32,
		-48,
		-64,
		-80,
		96,
		96,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	sxSpSt := reverse(
		nth(
			0,
			xaBeX64EmitStorex(
				[]any{
					[]any{alSym("imm-type"), "i32"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 4},
					[]any{alSym("imm-i"), 16},
					[]any{alSym("var"), "v"},
				},
				map[any]any{},
				sxSpLm,
				sxSpVm,
				sxSpFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	sxSpLd := reverse(
		nth(
			0,
			xaBeX64EmitLoadx(
				alCons(alSym("gpr"), 2),
				[]any{
					[]any{alSym("imm-type"), "i64"},
					[]any{alSym("var"), "b"},
					[]any{alSym("var"), "i"},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 16},
				},
				"i64",
				sxSpLm,
				sxSpVm,
				sxSpFr,
				map[any]any{},
				[]any{nil, nil, cmod0},
			),
		),
	)
	return xaBeX64SelftestC12(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
		},
	)
}

// Continuation #11 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC12(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alAnd(
		(!alTruthy(xaAirErrP(bjRes))),
		func() any {
			return alAnd(
				xaBeX64IrHasOpP(bjIr, 140),
				func() any {
					return alAnd(
						biAndOk,
						func() any {
							return alAnd(
								biBjOk,
								func() any {
									return alAnd(
										alEqual(zeroLive, liveFlags),
										func() any {
											return alAnd(
												alEqual(zeroJump, alCons([]any{163, 8, 8}, alTail(jumpDead))),
												func() any {
													return alAnd(
														alEqual(zeroDead, []any{[]any{163, 8, 8}, []any{1, 3, 2}, []any{28, 8, 8}, []any{21}}),
														func() any {
															return alAnd(
																xaBeX64IrHasExactOpP(zeroThroughO2, []any{32, 6, 0}),
																func() any {
																	return alAnd(
																		alOr(
																			xaBeX64IrHasExactOpP(zeroThroughO2, []any{4, 11, 0}),
																			func() any {
																				return xaBeX64IrHasExactOpP(zeroThroughO2, []any{163, 11, 11})
																			},
																		),
																		func() any {
																			return alAnd(
																				(alEqual(testThroughO2, alCons([]any{32, 6, 0}, testO2Tail)) ||
																					alEqual(testThroughO2, alCons([]any{28, 6, 6}, testO2Tail)) ||
																					alEqual(testThroughO2, alCons([]any{32, 6, 0}, alCons([]any{28, 6, 6}, testO2Tail)))),
																				func() any {
																					return alAnd(
																						alEqual(leaCopy, []any{[]any{14, 2, 2, 8}, []any{14, 11, 2, 8}, []any{21}}),
																						func() any {
																							return alAnd(
																								alEqual(leaLive, xaBeX64PeepRun(
																									leaLive,
																									alCons(map[any]any{}, map[any]any{}),
																									-1000000000,
																									nil,
																									nil,
																									nil,
																									nil,
																									nil,
																									nil,
																								)),
																								func() any {
																									return alAnd(
																										xaBeX64IrHasExactOpP(flPeep, []any{28, 0, 0}),
																										func() any {
																											return alAnd(
																												xaBeX64IrHasExactOpP(pInv, []any{5, "ne", 20}),
																												func() any {
																													return alAnd(
																														(!(alTruthy(xaBeX64IrHasOpP(pInv, 7)))),
																														func() any {
																															return alAnd(
																																(!(alTruthy(xaBeX64IrHasExactOpP(pDmv, []any{1, 3, 11})))),
																																func() any {
																																	return alAnd(
																																		xaBeX64IrHasExactOpP(pDmv, []any{163, 1, 1}),
																																		func() any {
																																			return alAnd(
																																				xaBeX64IrHasExactOpP(pAdd, []any{11, 0, 23}),
																																				func() any {
																																					return alAnd(
																																						xaBeX64IrHasExactOpP(pAdd, []any{2, 1, 3, 11}),
																																						func() any {
																																							return alAnd(
																																								xaBeX64IrHasExactOpP(sxSpSt, []any{2, 11, 5, -16}),
																																								func() any {
																																									return alAnd(
																																										xaBeX64IrHasExactOpP(sxSpSt, []any{43, 0, 11, 2, 16}),
																																										func() any {
																																											return alAnd(
																																												(xaListLen(sxSpSt) == 2),
																																												func() any {
																																													return alAnd(
																																														xaBeX64IrHasExactOpP(sxSpLd, []any{2, 11, 5, -16}),
																																														func() any {
																																															return alAnd(
																																																xaBeX64IrHasExactOpP(sxSpLd, []any{44, 2, 0, 11, 16}),
																																																func() any {
																																																	return (xaListLen(sxSpLd) == 2)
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
	p2Src := "(air-module p2_opt_mod (attrs privileged)\n              (func p2_cmp_sel ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (c b1) (l.ult x (i 4)))\n                  (= (r i64) (l.select c x (i 4)))\n                  (ret r)))\n              (func p2_sib_ld ((b ptr) (i i64)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((b ptr) (i i64))\n                  (= (s i64) (l.shl i (i 3)))\n                  (= (p ptr) (l.ptr.add b s))\n                  (= (v i64) (l.load (type i64) p (i 0)))\n                  (ret v)))\n              (func p2_neg ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (r i64) (l.sub (i 0) x))\n                  (ret r))))"
	p2Pr := xaAirParseStr(p2Src)
	p2Mod := func() any { if alTruthy(alHead(p2Pr)) { return alTail(p2Pr) }; return nil }()
	p2Res := func() any { if (p2Mod == nil) { return xaAirErr("p2 parse") }; return xaBeX64CompileModOpts(p2Mod, map[any]any{}, cmod0, nil, true) }()
	p2Irs := func() any { if alTruthy(xaAirErrP(p2Res)) { return nil }; return nth(0, alTail(p2Res)) }()
	p2Cs := func() any { if (p2Irs == nil) { return nil }; return nth(0, p2Irs) }()
	p2Sl := func() any { if (p2Irs == nil) { return nil }; return nth(1, p2Irs) }()
	p2Ng := func() any { if (p2Irs == nil) { return nil }; return nth(2, p2Irs) }()
	p2DupCmp := xaBeX64PeepRun(
		[]any{
			[]any{10, 0, 10},
			[]any{5, "g", 1},
			[]any{10, 0, 10},
			[]any{5, "e", 2},
			[]any{21},
			[]any{0, 1},
			[]any{21},
			[]any{0, 2},
			[]any{21},
		},
		alCons(alPut(alPut(map[any]any{}, 1, true), 2, true), map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	p2Lr := xaBeX64PeepRun(
		[]any{
			[]any{15, 0, "g_sym"},
			[]any{2, 0, 0, 0},
			[]any{148, 1, 2, 3, 3, 0},
			[]any{2, 1, 1, 8},
			[]any{21},
		},
		alCons(map[any]any{}, map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	return xaBeX64SelftestC13(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
			advOk,
			p2Src,
			p2Pr,
			p2Mod,
			p2Res,
			p2Irs,
			p2Cs,
			p2Sl,
			p2Ng,
			p2DupCmp,
			p2Lr,
		},
	)
}

// Continuation #12 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC13(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alVecRef(s, 187)
	p2Src := alVecRef(s, 188)
	p2Pr := alVecRef(s, 189)
	p2Mod := alVecRef(s, 190)
	p2Res := alVecRef(s, 191)
	p2Irs := alVecRef(s, 192)
	p2Cs := alVecRef(s, 193)
	p2Sl := alVecRef(s, 194)
	p2Ng := alVecRef(s, 195)
	p2DupCmp := alVecRef(s, 196)
	p2Lr := alVecRef(s, 197)
	p2Lv := xaBeX64LivenessOpt(
		[]any{
			[]any{0, "xfn_lv"},
			[]any{1, 8, 7},
			[]any{10, 7, 4},
			[]any{140, "b", 9},
			[]any{141, 9},
			[]any{28, 9, 9},
			[]any{5, "ne", 1},
			[]any{14, 10, 7, 8},
			[]any{1, 0, 10},
			[]any{21},
			[]any{0, 1},
			[]any{4, 0, 0},
			[]any{21},
		},
	)
	p2FwdIr := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_fwd"},
			[]any{1, 1, 7},
			[]any{10, 6, 0},
			[]any{5, "e", 10},
			[]any{10, 6, 1},
			[]any{5, "e", 10},
			[]any{4, 0, 1},
			[]any{21},
			[]any{0, 10},
			[]any{10, 1, 7},
			[]any{1, 0, 1},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2LoopIr := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_lp"},
			[]any{1, 1, 7},
			[]any{0, 20},
			[]any{10, 1, 0},
			[]any{5, "e", 21},
			[]any{12, 1, 1},
			[]any{7, 20},
			[]any{0, 21},
			[]any{1, 0, 1},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2DblMov := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_dm"},
			[]any{1, 8, 9},
			[]any{3, 6, 0, 8},
			[]any{1, 8, 7},
			[]any{23, 8, 8},
			[]any{1, 0, 8},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2DblLea := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_dl"},
			[]any{1, 8, 9},
			[]any{3, 6, 0, 8},
			[]any{14, 8, 7, 5},
			[]any{23, 8, 8},
			[]any{1, 0, 8},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2Boom5 := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_b5"},
			[]any{1, 8, 7},
			[]any{3, 6, 0, 8},
			[]any{11, 8, 5},
			[]any{23, 8, 8},
			[]any{1, 0, 8},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2Jmps := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_js"},
			[]any{1, 1, 7},
			[]any{10, 6, 0},
			[]any{5, "e", 30},
			[]any{1, 1, 2},
			[]any{8, 30},
			[]any{0, 30},
			[]any{1, 0, 1},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	return xaBeX64SelftestC14(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
			advOk,
			p2Src,
			p2Pr,
			p2Mod,
			p2Res,
			p2Irs,
			p2Cs,
			p2Sl,
			p2Ng,
			p2DupCmp,
			p2Lr,
			p2Lv,
			p2FwdIr,
			p2LoopIr,
			p2DblMov,
			p2DblLea,
			p2Boom5,
			p2Jmps,
		},
	)
}

// Continuation #13 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC14(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alVecRef(s, 187)
	p2Src := alVecRef(s, 188)
	p2Pr := alVecRef(s, 189)
	p2Mod := alVecRef(s, 190)
	p2Res := alVecRef(s, 191)
	p2Irs := alVecRef(s, 192)
	p2Cs := alVecRef(s, 193)
	p2Sl := alVecRef(s, 194)
	p2Ng := alVecRef(s, 195)
	p2DupCmp := alVecRef(s, 196)
	p2Lr := alVecRef(s, 197)
	p2Lv := alVecRef(s, 198)
	p2FwdIr := alVecRef(s, 199)
	p2LoopIr := alVecRef(s, 200)
	p2DblMov := alVecRef(s, 201)
	p2DblLea := alVecRef(s, 202)
	p2Boom5 := alVecRef(s, 203)
	p2Jmps := alVecRef(s, 204)
	p2RiprR11 := xaBeX64LivenessOpt(
		[]any{
			[]any{0, "xfn_ripr_r11"},
			[]any{4, 11, 99},
			[]any{15, 8, "ext_g"},
			[]any{3, 8, 0, 7},
			[]any{1, 0, 11},
			[]any{21},
		},
	)
	p2RiprMv11 := xaBeX64LivenessOpt(
		[]any{
			[]any{0, "xfn_ripr_mv11"},
			[]any{4, 11, 42},
			[]any{1, 8, 11},
			[]any{17, "ext_g", 8},
			[]any{21},
		},
	)
	p2RiprChain11 := xaBeX64LivenessOpt(
		[]any{
			[]any{0, "xfn_ripr_chain11"},
			[]any{4, 11, 42},
			[]any{1, 9, 11},
			[]any{15, 10, "ext_g"},
			[]any{3, 10, 0, 9},
			[]any{21},
		},
	)
	p2RiprJc := []any{
		alPut(alPut(map[any]any{}, "xfn_ripr_mv11", true), "xfn_ripr_chain11", true),
		alPut(map[any]any{}, "ext_g", 140737488355328),
		4194304,
	}
	p2RiprJitMv := xaBeX64JitRwLoop(p2RiprMv11, p2RiprJc, 0, map[any]any{}, nil, nil)
	p2RiprJitCh := xaBeX64JitRwLoop(p2RiprChain11, p2RiprJc, 0, map[any]any{}, nil, nil)
	p2SetccLive := xaBeX64LivenessOpt(
		[]any{
			[]any{0, "xfn_setcc_live"},
			[]any{22, 7, 6},
			[]any{140, "l", 8},
			[]any{141, 8},
			[]any{10, 8, 0},
			[]any{6, "e", 10},
			[]any{1, 0, 8},
			[]any{21},
			[]any{0, 10},
			[]any{14, 0, 8, 5},
			[]any{21},
		},
	)
	p2SibSt := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_sib_st"},
			[]any{3, 5, -16, 7},
			[]any{45, 5, 8, 6, -16},
			[]any{2, 0, 5, -16},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2OvlSt := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_ovl_st"},
			[]any{3, 5, -16, 7},
			[]any{3, 5, -20, 6},
			[]any{2, 0, 5, -16},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	return xaBeX64SelftestC15(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
			advOk,
			p2Src,
			p2Pr,
			p2Mod,
			p2Res,
			p2Irs,
			p2Cs,
			p2Sl,
			p2Ng,
			p2DupCmp,
			p2Lr,
			p2Lv,
			p2FwdIr,
			p2LoopIr,
			p2DblMov,
			p2DblLea,
			p2Boom5,
			p2Jmps,
			p2RiprR11,
			p2RiprMv11,
			p2RiprChain11,
			p2RiprJc,
			p2RiprJitMv,
			p2RiprJitCh,
			p2SetccLive,
			p2SibSt,
			p2OvlSt,
		},
	)
}

// Continuation #14 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC15(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alVecRef(s, 187)
	p2Src := alVecRef(s, 188)
	p2Pr := alVecRef(s, 189)
	p2Mod := alVecRef(s, 190)
	p2Res := alVecRef(s, 191)
	p2Irs := alVecRef(s, 192)
	p2Cs := alVecRef(s, 193)
	p2Sl := alVecRef(s, 194)
	p2Ng := alVecRef(s, 195)
	p2DupCmp := alVecRef(s, 196)
	p2Lr := alVecRef(s, 197)
	p2Lv := alVecRef(s, 198)
	p2FwdIr := alVecRef(s, 199)
	p2LoopIr := alVecRef(s, 200)
	p2DblMov := alVecRef(s, 201)
	p2DblLea := alVecRef(s, 202)
	p2Boom5 := alVecRef(s, 203)
	p2Jmps := alVecRef(s, 204)
	p2RiprR11 := alVecRef(s, 205)
	p2RiprMv11 := alVecRef(s, 206)
	p2RiprChain11 := alVecRef(s, 207)
	p2RiprJc := alVecRef(s, 208)
	p2RiprJitMv := alVecRef(s, 209)
	p2RiprJitCh := alVecRef(s, 210)
	p2SetccLive := alVecRef(s, 211)
	p2SibSt := alVecRef(s, 212)
	p2OvlSt := alVecRef(s, 213)
	p2SibEsc := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_sib_esc"},
			[]any{3, 5, -16, 7},
			[]any{148, 8, 5, 9, 0, -16},
			[]any{3, 8, 0, 6},
			[]any{2, 0, 5, -16},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2MvTcst := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_mv_tcst"},
			[]any{9, "rt_add2"},
			[]any{70, 10, 0},
			[]any{3, 10, 224, 7},
			[]any{150, 224, 0},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2SwDropEt := xaBeX64SwBuildStub(
		alCons(alSym("direct"), alCons([]any{[]any{1, 7, 3}}, []any{7, "fn_other"})),
		alPut(map[any]any{}, 3, 7),
		61496,
		nil,
		nil,
	)
	p2RiprPeep11 := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_ripr_peep11"},
			[]any{1, 11, 7},
			[]any{17, "ext_g", 6},
			[]any{1, 0, 11},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2DropInv := xaBeX64Peephole(
		[]any{
			[]any{0, "xfn_drop_inv"},
			[]any{10, 7, 0},
			[]any{5, "e", 10},
			[]any{7, 10},
			[]any{0, 10},
			[]any{1, 0, 7},
			[]any{21},
		},
		sxSpFr,
		nil,
		nil,
	)
	p2SvOnlyM := alPut(map[any]any{}, "xfn_sv", true)
	p2DdbRes := xaBeX64DropDeadBlks(
		[]any{[]any{0, "xfn_ddb"}, []any{4, 0, 1}, []any{21}, []any{0, 99}, []any{7, "xfn_98"}},
		nil,
	)
	p2DdbAddr := []any{
		[]any{0, "xfn_ddb_addr"},
		[]any{5, "e", 99},
		[]any{21},
		[]any{0, 99},
		[]any{7, 100},
		[]any{0, 100},
		[]any{15, 0, 99},
		[]any{21},
	}
	p2DdbRip17 := []any{
		[]any{0, "xfn_ddb_r17"},
		[]any{5, "e", 99},
		[]any{21},
		[]any{0, 99},
		[]any{7, 100},
		[]any{0, 100},
		[]any{17, 99, 0},
		[]any{21},
	}
	p2DdbQuad47 := []any{
		[]any{0, "xfn_ddb_q47"},
		[]any{5, "e", 99},
		[]any{21},
		[]any{0, 99},
		[]any{7, 100},
		[]any{0, 100},
		[]any{47, 99},
		[]any{21},
	}
	p2DdbCyc3 := xaBeX64DropDeadBlks(
		[]any{
			[]any{0, "xfn_ddb_c3"},
			[]any{5, "e", 10},
			[]any{21},
			[]any{0, 10},
			[]any{7, 20},
			[]any{0, 20},
			[]any{7, 30},
			[]any{0, 30},
			[]any{7, 10},
		},
		nil,
	)
	p2DdbAlign := xaBeX64DropDeadBlks(
		[]any{
			[]any{0, "xfn_ddb_al"},
			[]any{7, 10},
			[]any{0, 99},
			[]any{4, 0, 1},
			[]any{21},
			[]any{51},
			[]any{0, 10},
			[]any{4, 0, 2},
			[]any{21},
		},
		nil,
	)
	return xaBeX64SelftestC16(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
			advOk,
			p2Src,
			p2Pr,
			p2Mod,
			p2Res,
			p2Irs,
			p2Cs,
			p2Sl,
			p2Ng,
			p2DupCmp,
			p2Lr,
			p2Lv,
			p2FwdIr,
			p2LoopIr,
			p2DblMov,
			p2DblLea,
			p2Boom5,
			p2Jmps,
			p2RiprR11,
			p2RiprMv11,
			p2RiprChain11,
			p2RiprJc,
			p2RiprJitMv,
			p2RiprJitCh,
			p2SetccLive,
			p2SibSt,
			p2OvlSt,
			p2SibEsc,
			p2MvTcst,
			p2SwDropEt,
			p2RiprPeep11,
			p2DropInv,
			p2SvOnlyM,
			p2DdbRes,
			p2DdbAddr,
			p2DdbRip17,
			p2DdbQuad47,
			p2DdbCyc3,
			p2DdbAlign,
		},
	)
}

// Continuation #15 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC16(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alVecRef(s, 187)
	p2Src := alVecRef(s, 188)
	p2Pr := alVecRef(s, 189)
	p2Mod := alVecRef(s, 190)
	p2Res := alVecRef(s, 191)
	p2Irs := alVecRef(s, 192)
	p2Cs := alVecRef(s, 193)
	p2Sl := alVecRef(s, 194)
	p2Ng := alVecRef(s, 195)
	p2DupCmp := alVecRef(s, 196)
	p2Lr := alVecRef(s, 197)
	p2Lv := alVecRef(s, 198)
	p2FwdIr := alVecRef(s, 199)
	p2LoopIr := alVecRef(s, 200)
	p2DblMov := alVecRef(s, 201)
	p2DblLea := alVecRef(s, 202)
	p2Boom5 := alVecRef(s, 203)
	p2Jmps := alVecRef(s, 204)
	p2RiprR11 := alVecRef(s, 205)
	p2RiprMv11 := alVecRef(s, 206)
	p2RiprChain11 := alVecRef(s, 207)
	p2RiprJc := alVecRef(s, 208)
	p2RiprJitMv := alVecRef(s, 209)
	p2RiprJitCh := alVecRef(s, 210)
	p2SetccLive := alVecRef(s, 211)
	p2SibSt := alVecRef(s, 212)
	p2OvlSt := alVecRef(s, 213)
	p2SibEsc := alVecRef(s, 214)
	p2MvTcst := alVecRef(s, 215)
	p2SwDropEt := alVecRef(s, 216)
	p2RiprPeep11 := alVecRef(s, 217)
	p2DropInv := alVecRef(s, 218)
	p2SvOnlyM := alVecRef(s, 219)
	p2DdbRes := alVecRef(s, 220)
	p2DdbAddr := alVecRef(s, 221)
	p2DdbRip17 := alVecRef(s, 222)
	p2DdbQuad47 := alVecRef(s, 223)
	p2DdbCyc3 := alVecRef(s, 224)
	p2DdbAlign := alVecRef(s, 225)
	p2JtblNostatic := xaBeX64PeepRunEx(
		[]any{
			[]any{0, "xfn_jtbl_ns"},
			[]any{4, 7, 0},
			[]any{10, 7, 1},
			[]any{5, "e", 10},
			[]any{4, 0, 42},
			[]any{21},
			[]any{0, 10},
			[]any{4, 0, 99},
			[]any{21},
		},
		alCons(alPut(map[any]any{}, 10, true), map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{map[any]any{}, map[any]any{}, alPut(map[any]any{}, "xjta_0", true), nil, true},
		map[any]any{},
		nil,
	)
	p2CcwRax := xaBeX64CcwScanHot(
		[]any{[]any{2, 3, 5, -16}, []any{1, 4, 5}, []any{19, 5}, []any{21}},
		[]any{alCons(3, -16)},
		-16,
		map[any]any{},
		map[any]any{},
		0,
		map[any]any{},
		map[any]any{},
	)
	p2ExtTg := xaBeX64ExtTailLbls(
		[]any{[]any{0, 10}, []any{7, "rt_tail_guard"}, []any{0, 20}, []any{7, "xfn_other"}},
		map[any]any{},
	)
	p2FxguardConst := xaBeX64PeepRunEx(
		[]any{
			[]any{0, "xfn_fxg_c"},
			[]any{10, 2, 7},
			[]any{5, "ne", 10},
			[]any{1, 1, 2},
			[]any{25, 1, 0},
			[]any{13, 1, 7},
			[]any{5, "ne", 20},
			[]any{148, 6, 2, 0, 0, 0},
			[]any{0, 10},
			[]any{21},
			[]any{0, 20},
			[]any{75},
		},
		alCons(alPut(alPut(map[any]any{}, 10, true), 20, true), map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		map[any]any{},
		nil,
	)
	p2PredCopyConst := xaBeX64PeepRunEx(
		[]any{
			[]any{0, "xfn_pcc"},
			[]any{10, 0, 7},
			[]any{5, "ne", 30},
			[]any{4, 0, 7},
			[]any{1, 15, 0},
			[]any{7, 20},
			[]any{0, 11},
			[]any{10, 0, 7},
			[]any{5, "ne", 30},
			[]any{1, 14, 0},
			[]any{8, 21},
			[]any{0, 12},
			[]any{1, 0, 3},
			[]any{10, 3, 7},
			[]any{5, "ne", 30},
			[]any{1, 15, 0},
			[]any{51},
			[]any{0, 20},
			[]any{1, 0, 15},
			[]any{13, 0, 7},
			[]any{5, "ne", 30},
			[]any{21},
			[]any{0, 21},
			[]any{21},
			[]any{0, 30},
			[]any{75},
		},
		alCons(alPut(alPut(alPut(alPut(alPut(map[any]any{}, 11, true), 12, true), 20, true), 21, true), 30, true), map[any]any{}),
		-1000000000,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		[]any{
			alPut(alPut(map[any]any{}, 20, true), 21, true),
			alPut(alPut(map[any]any{}, 20, alCons(alSym("copy"), alCons(15, 0))), 21, alCons(alSym("copy"), alCons(14, 0))),
			map[any]any{},
			nil,
			nil,
		},
		map[any]any{},
		nil,
	)
	return xaBeX64SelftestC17(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
			advOk,
			p2Src,
			p2Pr,
			p2Mod,
			p2Res,
			p2Irs,
			p2Cs,
			p2Sl,
			p2Ng,
			p2DupCmp,
			p2Lr,
			p2Lv,
			p2FwdIr,
			p2LoopIr,
			p2DblMov,
			p2DblLea,
			p2Boom5,
			p2Jmps,
			p2RiprR11,
			p2RiprMv11,
			p2RiprChain11,
			p2RiprJc,
			p2RiprJitMv,
			p2RiprJitCh,
			p2SetccLive,
			p2SibSt,
			p2OvlSt,
			p2SibEsc,
			p2MvTcst,
			p2SwDropEt,
			p2RiprPeep11,
			p2DropInv,
			p2SvOnlyM,
			p2DdbRes,
			p2DdbAddr,
			p2DdbRip17,
			p2DdbQuad47,
			p2DdbCyc3,
			p2DdbAlign,
			p2JtblNostatic,
			p2CcwRax,
			p2ExtTg,
			p2FxguardConst,
			p2PredCopyConst,
		},
	)
}

// Continuation #16 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC17(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alVecRef(s, 187)
	p2Src := alVecRef(s, 188)
	p2Pr := alVecRef(s, 189)
	p2Mod := alVecRef(s, 190)
	p2Res := alVecRef(s, 191)
	p2Irs := alVecRef(s, 192)
	p2Cs := alVecRef(s, 193)
	p2Sl := alVecRef(s, 194)
	p2Ng := alVecRef(s, 195)
	p2DupCmp := alVecRef(s, 196)
	p2Lr := alVecRef(s, 197)
	p2Lv := alVecRef(s, 198)
	p2FwdIr := alVecRef(s, 199)
	p2LoopIr := alVecRef(s, 200)
	p2DblMov := alVecRef(s, 201)
	p2DblLea := alVecRef(s, 202)
	p2Boom5 := alVecRef(s, 203)
	p2Jmps := alVecRef(s, 204)
	p2RiprR11 := alVecRef(s, 205)
	p2RiprMv11 := alVecRef(s, 206)
	p2RiprChain11 := alVecRef(s, 207)
	p2RiprJc := alVecRef(s, 208)
	p2RiprJitMv := alVecRef(s, 209)
	p2RiprJitCh := alVecRef(s, 210)
	p2SetccLive := alVecRef(s, 211)
	p2SibSt := alVecRef(s, 212)
	p2OvlSt := alVecRef(s, 213)
	p2SibEsc := alVecRef(s, 214)
	p2MvTcst := alVecRef(s, 215)
	p2SwDropEt := alVecRef(s, 216)
	p2RiprPeep11 := alVecRef(s, 217)
	p2DropInv := alVecRef(s, 218)
	p2SvOnlyM := alVecRef(s, 219)
	p2DdbRes := alVecRef(s, 220)
	p2DdbAddr := alVecRef(s, 221)
	p2DdbRip17 := alVecRef(s, 222)
	p2DdbQuad47 := alVecRef(s, 223)
	p2DdbCyc3 := alVecRef(s, 224)
	p2DdbAlign := alVecRef(s, 225)
	p2JtblNostatic := alVecRef(s, 226)
	p2CcwRax := alVecRef(s, 227)
	p2ExtTg := alVecRef(s, 228)
	p2FxguardConst := alVecRef(s, 229)
	p2PredCopyConst := alVecRef(s, 230)
	peep2Ok := alAnd(
		(!(p2Mod == nil)),
		func() any {
			return alAnd(
				(!alTruthy(xaAirErrP(p2Res))),
				func() any {
					return alAnd(
						xaBeX64IrHasExactOpP(p2FxguardConst, []any{1, 1, 2}),
						func() any {
							return alAnd(
								(!(alTruthy(xaBeX64IrHasExactOpP(p2FxguardConst, []any{4, 1, 7})))),
								func() any {
									return alAnd(
										xaBeX64IrHasExactOpP(p2PredCopyConst, []any{1, 15, 0}),
										func() any {
											return alAnd(
												xaBeX64IrHasExactOpP(p2PredCopyConst, []any{1, 14, 0}),
												func() any {
													return alAnd(
														xaBeX64IrHasExactOpP(p2PredCopyConst, []any{1, 15, 3}),
														func() any {
															return alAnd(
																(!(alTruthy(xaBeX64IrHasExactOpP(p2PredCopyConst, []any{4, 15, 7})))),
																func() any {
																	return alAnd(
																		(!(alTruthy(xaBeX64IrHasExactOpP(p2PredCopyConst, []any{4, 14, 7})))),
																		func() any {
																			return alAnd(
																				xaBeX64IrHasExactOpP(p2MvTcst, []any{150, 224, 0}),
																				func() any {
																					return alAnd(
																						(p2SwDropEt == nil),
																						func() any {
																							return alAnd(
																								xaBeX64IrHasExactOpP(p2RiprPeep11, []any{1, 0, 11}),
																								func() any {
																									return alAnd(
																										xaBeX64IrHasExactOpP(p2DropInv, []any{1, 0, 7}),
																										func() any {
																											return alAnd(
																												(!(alTruthy(xaBeX64IrHasExactOpP(p2DropInv, []any{4, 0, 0})))),
																												func() any {
																													return alAnd(
																														(!(alTruthy(xaBeX64IrHasExactOpP(p2DropInv, []any{163, 0, 0})))),
																														func() any {
																															return alAnd(
																																xaBeX64SwFcCalleeOkP("xfn_sv", p2SvOnlyM, nil),
																																func() any {
																																	return alAnd(
																																		(!(alTruthy(xaBeX64SwFcCalleeOkP("xfn_mv", p2SvOnlyM, nil)))),
																																		func() any {
																																			return alAnd(
																																				xaBeX64SwFcCalleeOkP("xfn_mv", p2SvOnlyM, true),
																																				func() any {
																																					return alAnd(
																																						(!(alTruthy(xaBeX64SwFcCalleeOkP("rt_cmp", p2SvOnlyM, true)))),
																																						func() any {
																																							return alAnd(
																																								xaBeX64SwFcCalleeOkP("rt_b_vec_ref", p2SvOnlyM, nil),
																																								func() any {
																																									return alAnd(
																																										(!(alTruthy(xaBeX64IrHasExactOpP(p2DdbRes, []any{0, 99})))),
																																										func() any {
																																											return alAnd(
																																												alEqual(xaBeX64DropDeadBlks(p2DdbAddr, nil), p2DdbAddr),
																																												func() any {
																																													return alAnd(
																																														alEqual(xaBeX64DropDeadBlks(p2DdbRip17, nil), p2DdbRip17),
																																														func() any {
																																															return alAnd(
																																																alEqual(xaBeX64DropDeadBlks(p2DdbQuad47, nil), p2DdbQuad47),
																																																func() any {
																																																	return alAnd(
																																																		(!(alTruthy(xaBeX64IrHasExactOpP(p2DdbCyc3, []any{0, 10})))),
																																																		func() any {
																																																			return alAnd(
																																																				(!(alTruthy(xaBeX64IrHasExactOpP(p2DdbCyc3, []any{0, 20})))),
																																																				func() any {
																																																					return alAnd(
																																																						xaBeX64IrHasExactOpP(p2DdbCyc3, []any{0, 30}),
																																																						func() any {
																																																							return alAnd(
																																																								xaBeX64IrHasExactOpP(p2DdbCyc3, []any{7, 30}),
																																																								func() any {
																																																									return alAnd(
																																																										(!(alTruthy(xaBeX64IrHasExactOpP(p2DdbAlign, []any{0, 99})))),
																																																										func() any {
																																																											return alAnd(
																																																												xaBeX64IrHasExactOpP(p2DdbAlign, []any{51}),
																																																												func() any {
																																																													return alAnd(
																																																														xaBeX64IrHasExactOpP(p2DdbAlign, []any{0, 10}),
																																																														func() any {
																																																															return alAnd(
																																																																xaBeX64IrHasExactOpP(p2JtblNostatic, []any{5, "e", 10}),
																																																																func() any {
																																																																	return alAnd(
																																																																		(!(p2CcwRax == nil)),
																																																																		func() any {
																																																																			return alAnd(
																																																																				(!((nth(0, p2CcwRax) & 1) == 0)),
																																																																				func() any {
																																																																					return alAnd(
																																																																						(!(alHas(p2ExtTg, 10))),
																																																																						func() any {
																																																																							return alAnd(
																																																																								alHas(p2ExtTg, 20),
																																																																								func() any {
																																																																									return alAnd(
																																																																										xaBeX64IrHasOpP(p2Cs, 76),
																																																																										func() any {
																																																																											return alAnd(
																																																																												(!(alTruthy(xaBeX64IrHasOpP(p2Cs, 140)))),
																																																																												func() any {
																																																																													return alAnd(
																																																																														(!(alTruthy(xaBeX64IrHasOpP(p2Cs, 141)))),
																																																																														func() any {
																																																																															return alAnd(
																																																																																xaBeX64IrHasOpP(p2Sl, 44),
																																																																																func() any {
																																																																																	return alAnd(
																																																																																		(!(alTruthy(xaBeX64IrHasOpP(p2Sl, 34)))),
																																																																																		func() any {
																																																																																			return alAnd(
																																																																																				xaBeX64IrHasOpP(p2Ng, 61),
																																																																																				func() any {
																																																																																					return alAnd(
																																																																																						(xaBeX64IrCountOp(p2DupCmp, 10, 0) == 1),
																																																																																						func() any {
																																																																																							return alAnd(
																																																																																								xaBeX64IrHasExactOpP(p2Lr, []any{16, 0, "g_sym"}),
																																																																																								func() any {
																																																																																									return alAnd(
																																																																																										xaBeX64IrHasExactOpP(p2Lr, []any{44, 1, 2, 3, 8}),
																																																																																										func() any {
																																																																																											return alAnd(
																																																																																												(!(alTruthy(xaBeX64IrHasExactOpP(p2Lv, []any{1, 8, 7})))),
																																																																																												func() any {
																																																																																													return alAnd(
																																																																																														(!(alTruthy(xaBeX64IrHasOpP(p2Lv, 140)))),
																																																																																														func() any {
																																																																																															return alAnd(
																																																																																																xaBeX64IrHasExactOpP(p2Lv, []any{5, "b", 1}),
																																																																																																func() any {
																																																																																																	return alAnd(
																																																																																																		xaBeX64IrHasExactOpP(p2Lv, []any{14, 0, 7, 8}),
																																																																																																		func() any {
																																																																																																			return alAnd(
																																																																																																				xaBeX64IrHasExactOpP(p2Lv, []any{163, 0, 0}),
																																																																																																				func() any {
																																																																																																					return alAnd(
																																																																																																						xaBeX64IrHasExactOpP(p2FwdIr, []any{10, 7, 7}),
																																																																																																						func() any {
																																																																																																							return alAnd(
																																																																																																								(!(alTruthy(xaBeX64IrHasExactOpP(p2FwdIr, []any{1, 1, 7})))),
																																																																																																								func() any {
																																																																																																									return alAnd(
																																																																																																										xaBeX64IrHasExactOpP(p2LoopIr, []any{10, 1, 0}),
																																																																																																										func() any {
																																																																																																											return alAnd(
																																																																																																												xaBeX64IrHasExactOpP(p2LoopIr, []any{1, 1, 7}),
																																																																																																												func() any {
																																																																																																													return alAnd(
																																																																																																														xaBeX64IrHasExactOpP(p2DblMov, []any{148, 0, 7, 7, 0, 0}),
																																																																																																														func() any {
																																																																																																															return alAnd(
																																																																																																																xaBeX64IrHasExactOpP(p2DblLea, []any{148, 0, 8, 8, 0, 0}),
																																																																																																																func() any {
																																																																																																																	return alAnd(
																																																																																																																		xaBeX64IrHasExactOpP(p2Boom5, []any{148, 0, 8, 8, 0, 0}),
																																																																																																																		func() any {
																																																																																																																			return alAnd(
																																																																																																																				xaBeX64IrHasExactOpP(p2Jmps, []any{1, 0, 1}),
																																																																																																																				func() any {
																																																																																																																					return alAnd(
																																																																																																																						(!(alTruthy(xaBeX64IrHasOpP(p2RiprR11, 17)))),
																																																																																																																						func() any {
																																																																																																																							return alAnd(
																																																																																																																								(!(alTruthy(xaBeX64IrHasExactOpP(p2RiprMv11, []any{17, "ext_g", 11})))),
																																																																																																																								func() any {
																																																																																																																									return alAnd(
																																																																																																																										(!(alTruthy(xaBeX64IrHasExactOpP(p2RiprChain11, []any{17, "ext_g", 11})))),
																																																																																																																										func() any {
																																																																																																																											return alAnd(
																																																																																																																												pairp(nth(0, p2RiprJitMv)),
																																																																																																																												func() any {
																																																																																																																													return alAnd(
																																																																																																																														pairp(nth(0, p2RiprJitCh)),
																																																																																																																														func() any {
																																																																																																																															return alAnd(
																																																																																																																																(!(alTruthy(xaBeX64IrHasOpP(p2SetccLive, 140)))),
																																																																																																																																func() any {
																																																																																																																																	return alAnd(
																																																																																																																																		(!(alTruthy(xaBeX64IrHasOpP(p2SetccLive, 141)))),
																																																																																																																																		func() any {
																																																																																																																																			return alAnd(
																																																																																																																																				xaBeX64IrHasExactOpP(p2SetccLive, []any{5, "ge", 10}),
																																																																																																																																				func() any {
																																																																																																																																					return alAnd(
																																																																																																																																						xaBeX64IrHasExactOpP(p2SetccLive, []any{4, 8, 1}),
																																																																																																																																						func() any {
																																																																																																																																							return alAnd(
																																																																																																																																								xaBeX64IrHasExactOpP(p2SetccLive, []any{4, 8, 0}),
																																																																																																																																								func() any {
																																																																																																																																									return alAnd(
																																																																																																																																										(!(alTruthy(xaBeX64IrHasOpP(p2SetccLive, 10)))),
																																																																																																																																										func() any {
																																																																																																																																											return alAnd(
																																																																																																																																												func() any {
																																																																																																																																													mp := xaBeX64LivenessOpt(
																																																																																																																																														[]any{
																																																																																																																																															[]any{0, "xfn_setcc_mp"},
																																																																																																																																															[]any{22, 7, 6},
																																																																																																																																															[]any{140, "l", 8},
																																																																																																																																															[]any{141, 8},
																																																																																																																																															[]any{10, 8, 0},
																																																																																																																																															[]any{6, "e", 10},
																																																																																																																																															[]any{1, 0, 8},
																																																																																																																																															[]any{21},
																																																																																																																																															[]any{0, 11},
																																																																																																																																															[]any{4, 8, 3},
																																																																																																																																															[]any{7, 10},
																																																																																																																																															[]any{0, 10},
																																																																																																																																															[]any{14, 0, 8, 5},
																																																																																																																																															[]any{21},
																																																																																																																																														},
																																																																																																																																													)
																																																																																																																																													return alAnd(
																																																																																																																																														xaBeX64IrHasExactOpP(mp, []any{140, "l", 8}),
																																																																																																																																														func() any {
																																																																																																																																															return alAnd(
																																																																																																																																																xaBeX64IrHasExactOpP(mp, []any{141, 8}),
																																																																																																																																																func() any {
																																																																																																																																																	return alAnd(
																																																																																																																																																		xaBeX64IrHasExactOpP(mp, []any{6, "ge", 10}),
																																																																																																																																																		func() any {
																																																																																																																																																			return (!(alTruthy(xaBeX64IrHasOpP(mp, 10))))
																																																																																																																																																		},
																																																																																																																																																	)
																																																																																																																																																},
																																																																																																																																															)
																																																																																																																																														},
																																																																																																																																													)
																																																																																																																																												}(),
																																																																																																																																												func() any {
																																																																																																																																													return alAnd(
																																																																																																																																														func() any {
																																																																																																																																															p2SetccMp := xaBeX64LivenessOpt(
																																																																																																																																																[]any{
																																																																																																																																																	[]any{0, "xfn_setcc_mp2"},
																																																																																																																																																	[]any{10, 9, 0},
																																																																																																																																																	[]any{5, "e", 10},
																																																																																																																																																	[]any{22, 7, 6},
																																																																																																																																																	[]any{140, "l", 8},
																																																																																																																																																	[]any{141, 8},
																																																																																																																																																	[]any{10, 8, 0},
																																																																																																																																																	[]any{6, "e", 10},
																																																																																																																																																	[]any{1, 0, 8},
																																																																																																																																																	[]any{21},
																																																																																																																																																	[]any{0, 10},
																																																																																																																																																	[]any{14, 0, 8, 5},
																																																																																																																																																	[]any{21},
																																																																																																																																																},
																																																																																																																																															)
																																																																																																																																															return alAnd(
																																																																																																																																																xaBeX64IrHasExactOpP(p2SetccMp, []any{140, "l", 8}),
																																																																																																																																																func() any {
																																																																																																																																																	return alAnd(
																																																																																																																																																		xaBeX64IrHasExactOpP(p2SetccMp, []any{141, 8}),
																																																																																																																																																		func() any {
																																																																																																																																																			return xaBeX64IrHasExactOpP(p2SetccMp, []any{6, "ge", 10})
																																																																																																																																																		},
																																																																																																																																																	)
																																																																																																																																																},
																																																																																																																																															)
																																																																																																																																														}(),
																																																																																																																																														func() any {
																																																																																																																																															return alAnd(
																																																																																																																																																xaBeX64IrHasExactOpP(p2SibSt, []any{2, 0, 5, -16}),
																																																																																																																																																func() any {
																																																																																																																																																	return alAnd(
																																																																																																																																																		xaBeX64IrHasExactOpP(p2OvlSt, []any{2, 0, 5, -16}),
																																																																																																																																																		func() any {
																																																																																																																																																			return alAnd(
																																																																																																																																																				xaBeX64IrHasExactOpP(p2SibEsc, []any{2, 0, 5, -16}),
																																																																																																																																																				func() any {
																																																																																																																																																					return alAnd(
																																																																																																																																																						(xaBeX64PeepFoldLeaLoad([]any{14, 8, 5, -16}, []any{148, 8, 7, 8, 0, 0}) == nil),
																																																																																																																																																						func() any {
																																																																																																																																																							return xaBeX64InsRbpBelowP([]any{148, 8, 7, 5, 0, -16}, -8)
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
		},
	)
	return xaBeX64SelftestC18(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
			advOk,
			p2Src,
			p2Pr,
			p2Mod,
			p2Res,
			p2Irs,
			p2Cs,
			p2Sl,
			p2Ng,
			p2DupCmp,
			p2Lr,
			p2Lv,
			p2FwdIr,
			p2LoopIr,
			p2DblMov,
			p2DblLea,
			p2Boom5,
			p2Jmps,
			p2RiprR11,
			p2RiprMv11,
			p2RiprChain11,
			p2RiprJc,
			p2RiprJitMv,
			p2RiprJitCh,
			p2SetccLive,
			p2SibSt,
			p2OvlSt,
			p2SibEsc,
			p2MvTcst,
			p2SwDropEt,
			p2RiprPeep11,
			p2DropInv,
			p2SvOnlyM,
			p2DdbRes,
			p2DdbAddr,
			p2DdbRip17,
			p2DdbQuad47,
			p2DdbCyc3,
			p2DdbAlign,
			p2JtblNostatic,
			p2CcwRax,
			p2ExtTg,
			p2FxguardConst,
			peep2Ok,
		},
	)
}

// Continuation #17 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
func xaBeX64SelftestC18(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alVecRef(s, 187)
	p2Src := alVecRef(s, 188)
	p2Pr := alVecRef(s, 189)
	p2Mod := alVecRef(s, 190)
	p2Res := alVecRef(s, 191)
	p2Irs := alVecRef(s, 192)
	p2Cs := alVecRef(s, 193)
	p2Sl := alVecRef(s, 194)
	p2Ng := alVecRef(s, 195)
	p2DupCmp := alVecRef(s, 196)
	p2Lr := alVecRef(s, 197)
	p2Lv := alVecRef(s, 198)
	p2FwdIr := alVecRef(s, 199)
	p2LoopIr := alVecRef(s, 200)
	p2DblMov := alVecRef(s, 201)
	p2DblLea := alVecRef(s, 202)
	p2Boom5 := alVecRef(s, 203)
	p2Jmps := alVecRef(s, 204)
	p2RiprR11 := alVecRef(s, 205)
	p2RiprMv11 := alVecRef(s, 206)
	p2RiprChain11 := alVecRef(s, 207)
	p2RiprJc := alVecRef(s, 208)
	p2RiprJitMv := alVecRef(s, 209)
	p2RiprJitCh := alVecRef(s, 210)
	p2SetccLive := alVecRef(s, 211)
	p2SibSt := alVecRef(s, 212)
	p2OvlSt := alVecRef(s, 213)
	p2SibEsc := alVecRef(s, 214)
	p2MvTcst := alVecRef(s, 215)
	p2SwDropEt := alVecRef(s, 216)
	p2RiprPeep11 := alVecRef(s, 217)
	p2DropInv := alVecRef(s, 218)
	p2SvOnlyM := alVecRef(s, 219)
	p2DdbRes := alVecRef(s, 220)
	p2DdbAddr := alVecRef(s, 221)
	p2DdbRip17 := alVecRef(s, 222)
	p2DdbQuad47 := alVecRef(s, 223)
	p2DdbCyc3 := alVecRef(s, 224)
	p2DdbAlign := alVecRef(s, 225)
	p2JtblNostatic := alVecRef(s, 226)
	p2CcwRax := alVecRef(s, 227)
	p2ExtTg := alVecRef(s, 228)
	p2FxguardConst := alVecRef(s, 229)
	peep2Ok := alVecRef(s, 230)
	r2St := xaBeX64R2Selftest()
	r2Ok := alEq(r2St, true)
	cg3St := xaBeX64Cg3Selftest()
	cg3Ok := alEq(cg3St, true)
	lepSt := xaBeX64LoadExtraParams(true, nil, sxSpFr, []any{nil, nil, cmod0})
	lepOk := xaBeX64IrHasExactOpP(nth(0, lepSt), []any{150, 200, 0})
	rawOk := alAnd(
		lepOk,
		func() any {
			return alAnd(xaBeX64RawStrAlignOkP(24), func() any { return xaBeX64BcloAlignOkP() })
		},
	)
	jitRes := xaBeX64JitSelftest(cmod0)
	jitOk := alEq(jitRes, true)
	simdSt := xaBeX64SimdSelftest()
	simdOk := alEq(simdSt, true)
	sgSt := xaBeX64GuardSelftest(cmod0)
	sgOk := alEq(sgSt, true)
	ssSt := xaBeX64SteadySelftest(cmod0)
	ssOk := alEq(ssSt, true)
	allOk := alAnd(
		abiOk,
		func() any {
			return alAnd(
				parsedOk,
				func() any {
					return alAnd(
						fullOk,
						func() any {
							return alAnd(
								fastOk,
								func() any {
									return alAnd(
										m3Checks,
										func() any {
											return alAnd(
												peepOk,
												func() any {
													return alAnd(
														vbOk,
														func() any {
															return alAnd(
																csOk,
																func() any {
																	return alAnd(
																		parLblOk,
																		func() any {
																			return alAnd(
																				negOk,
																				func() any {
																					return alAnd(
																						h2Ok,
																						func() any {
																							return alAnd(
																								selfCountedOk,
																								func() any {
																									return alAnd(
																										privOk,
																										func() any {
																											return alAnd(
																												m4bOk,
																												func() any {
																													return alAnd(
																														shOk,
																														func() any {
																															return alAnd(
																																limOk,
																																func() any {
																																	return alAnd(
																																		sxOk,
																																		func() any {
																																			return alAnd(
																																				r3Ok,
																																				func() any {
																																					return alAnd(
																																						r4eOk,
																																						func() any {
																																							return alAnd(
																																								r5Ok,
																																								func() any {
																																									return alAnd(
																																										advOk,
																																										func() any {
																																											return alAnd(
																																												peep2Ok,
																																												func() any {
																																													return alAnd(
																																														r2Ok,
																																														func() any {
																																															return alAnd(
																																																cg3Ok,
																																																func() any {
																																																	return alAnd(
																																																		rawOk,
																																																		func() any {
																																																			return alAnd(
																																																				jitOk,
																																																				func() any {
																																																					return alAnd(simdOk, func() any { return alAnd(sgOk, func() any { return ssOk }) })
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
	return xaBeX64SelftestC19(
		[]any{
			_jtblMaskCheck,
			abiVec,
			abiCons,
			abiFxadd,
			abiVsum,
			abiAuw,
			abiSelf,
			abiUnk,
			abiSchk,
			abiSrstr,
			abiSrsym,
			abiMgsr,
			abiSreq,
			abiNump,
			abiV2i,
			abiI2v,
			abiFbox,
			abiRst,
			abiRsp,
			abiRdl,
			abiRmb,
			abiPar,
			abiFut,
			abiFrc,
			abiSpw,
			abiSnd,
			abiRcv,
			abiRtm,
			abiMon,
			abiPmp,
			abiPmv,
			abiPfd,
			abiHmc,
			hijackFm,
			abiOk,
			airSrc,
			pr,
			parsedOk,
			modIr,
			fnLblMap,
			cmod0,
			resFull,
			resFast,
			fullOk,
			fastOk,
			m3Ir,
			arithIr,
			simdIr,
			leafIr,
			selfGcIr,
			m3Checks,
			peepOk,
			vbSrc,
			vbPr,
			vbRes,
			vbOk,
			csSrc,
			csPr,
			csFn0,
			csBlk0,
			csInsts,
			csFn1,
			csResFull,
			csResFast,
			csOk,
			parCmod,
			parLblOk,
			negChk,
			negOk,
			h2Src,
			h2Pr,
			h2Opt,
			h2Res,
			h2Ok,
			selfCountedOk,
			privSrc,
			privPr,
			privMod,
			privNoprivErr,
			privResFull,
			privResFast,
			privIrFull,
			privIrFast,
			privOk,
			m4bSysOk,
			m4bSrc,
			m4bPr,
			m4bMod,
			m4bRes,
			m4bIrs,
			m4bAlIr,
			m4bFlIr,
			m4bSyIr,
			m4bOk,
			shFr,
			shVm,
			shLm,
			shIr,
			shOk,
			limOk,
			sxVm,
			sxLm,
			sxL64,
			sxL32,
			sxL8,
			sxS64,
			sxS32,
			sxS8,
			sxRbp,
			sxR13,
			sxRsp,
			sxR12,
			sxD16,
			sxSd16,
			sxOk,
			r3NogcOk,
			r3Src,
			r3Pr,
			r3Mod,
			r3FnMap,
			r3Res,
			r3Irs,
			r3ClzIr,
			r3SelIr,
			r3LoadIr,
			r3BswIr,
			r3MemIr,
			selVm,
			selLmC,
			selCAlias,
			selTAlias,
			selFAlias,
			selStrC,
			clzAlias,
			r3Ok,
			r4eSrc,
			r4ePr,
			r4eMod,
			r4eRes,
			r4eIrs,
			r4eMcpIr,
			r4eCloIr,
			r4eOk,
			abiF64str,
			r5Src,
			r5Pr,
			r5Mod,
			r5Res,
			r5Irs,
			r5OpsIr,
			r5F64Ir,
			r5CrIr,
			tcAuwIdx,
			tcMvcIdx,
			tcMvmIdx,
			wbOnlyPr,
			wbOnlyRefs,
			r5Cmp0,
			r5Ok,
			bjPr,
			bjMod,
			bjFmap,
			bjRes,
			bjIr,
			biAndOk,
			biBjOk,
			flPeep,
			liveFlags,
			zeroLive,
			jumpDead,
			zeroJump,
			zeroDead,
			removedSink,
			zeroThroughO2,
			testAfterNop,
			testThroughO2,
			testO2Tail,
			leaCopy,
			leaLive,
			pInv,
			pDmv,
			pAdd,
			sxSpVm,
			sxSpLm,
			sxSpFr,
			sxSpSt,
			sxSpLd,
			advOk,
			p2Src,
			p2Pr,
			p2Mod,
			p2Res,
			p2Irs,
			p2Cs,
			p2Sl,
			p2Ng,
			p2DupCmp,
			p2Lr,
			p2Lv,
			p2FwdIr,
			p2LoopIr,
			p2DblMov,
			p2DblLea,
			p2Boom5,
			p2Jmps,
			p2RiprR11,
			p2RiprMv11,
			p2RiprChain11,
			p2RiprJc,
			p2RiprJitMv,
			p2RiprJitCh,
			p2SetccLive,
			p2SibSt,
			p2OvlSt,
			p2SibEsc,
			p2MvTcst,
			p2SwDropEt,
			p2RiprPeep11,
			p2DropInv,
			p2SvOnlyM,
			p2DdbRes,
			p2DdbAddr,
			p2DdbRip17,
			p2DdbQuad47,
			p2DdbCyc3,
			p2DdbAlign,
			p2JtblNostatic,
			p2CcwRax,
			p2ExtTg,
			p2FxguardConst,
			peep2Ok,
			r2St,
			r2Ok,
			cg3St,
			cg3Ok,
			lepSt,
			lepOk,
			rawOk,
			jitRes,
			jitOk,
			simdSt,
			simdOk,
			sgSt,
			sgOk,
			ssSt,
			ssOk,
			allOk,
		},
	)
}

// Final continuation of `xa-be-x64-selftest`: unpacks the full state vec and returns the combined check report.
func xaBeX64SelftestC19(s any) any {
	_jtblMaskCheck := alVecRef(s, 0)
	abiVec := alVecRef(s, 1)
	abiCons := alVecRef(s, 2)
	abiFxadd := alVecRef(s, 3)
	abiVsum := alVecRef(s, 4)
	abiAuw := alVecRef(s, 5)
	abiSelf := alVecRef(s, 6)
	abiUnk := alVecRef(s, 7)
	abiSchk := alVecRef(s, 8)
	abiSrstr := alVecRef(s, 9)
	abiSrsym := alVecRef(s, 10)
	abiMgsr := alVecRef(s, 11)
	abiSreq := alVecRef(s, 12)
	abiNump := alVecRef(s, 13)
	abiV2i := alVecRef(s, 14)
	abiI2v := alVecRef(s, 15)
	abiFbox := alVecRef(s, 16)
	abiRst := alVecRef(s, 17)
	abiRsp := alVecRef(s, 18)
	abiRdl := alVecRef(s, 19)
	abiRmb := alVecRef(s, 20)
	abiPar := alVecRef(s, 21)
	abiFut := alVecRef(s, 22)
	abiFrc := alVecRef(s, 23)
	abiSpw := alVecRef(s, 24)
	abiSnd := alVecRef(s, 25)
	abiRcv := alVecRef(s, 26)
	abiRtm := alVecRef(s, 27)
	abiMon := alVecRef(s, 28)
	abiPmp := alVecRef(s, 29)
	abiPmv := alVecRef(s, 30)
	abiPfd := alVecRef(s, 31)
	abiHmc := alVecRef(s, 32)
	hijackFm := alVecRef(s, 33)
	abiOk := alVecRef(s, 34)
	airSrc := alVecRef(s, 35)
	pr := alVecRef(s, 36)
	parsedOk := alVecRef(s, 37)
	modIr := alVecRef(s, 38)
	fnLblMap := alVecRef(s, 39)
	cmod0 := alVecRef(s, 40)
	resFull := alVecRef(s, 41)
	resFast := alVecRef(s, 42)
	fullOk := alVecRef(s, 43)
	fastOk := alVecRef(s, 44)
	m3Ir := alVecRef(s, 45)
	arithIr := alVecRef(s, 46)
	simdIr := alVecRef(s, 47)
	leafIr := alVecRef(s, 48)
	selfGcIr := alVecRef(s, 49)
	m3Checks := alVecRef(s, 50)
	peepOk := alVecRef(s, 51)
	vbSrc := alVecRef(s, 52)
	vbPr := alVecRef(s, 53)
	vbRes := alVecRef(s, 54)
	vbOk := alVecRef(s, 55)
	csSrc := alVecRef(s, 56)
	csPr := alVecRef(s, 57)
	csFn0 := alVecRef(s, 58)
	csBlk0 := alVecRef(s, 59)
	csInsts := alVecRef(s, 60)
	csFn1 := alVecRef(s, 61)
	csResFull := alVecRef(s, 62)
	csResFast := alVecRef(s, 63)
	csOk := alVecRef(s, 64)
	parCmod := alVecRef(s, 65)
	parLblOk := alVecRef(s, 66)
	negChk := alVecRef(s, 67)
	negOk := alVecRef(s, 68)
	h2Src := alVecRef(s, 69)
	h2Pr := alVecRef(s, 70)
	h2Opt := alVecRef(s, 71)
	h2Res := alVecRef(s, 72)
	h2Ok := alVecRef(s, 73)
	selfCountedOk := alVecRef(s, 74)
	privSrc := alVecRef(s, 75)
	privPr := alVecRef(s, 76)
	privMod := alVecRef(s, 77)
	privNoprivErr := alVecRef(s, 78)
	privResFull := alVecRef(s, 79)
	privResFast := alVecRef(s, 80)
	privIrFull := alVecRef(s, 81)
	privIrFast := alVecRef(s, 82)
	privOk := alVecRef(s, 83)
	m4bSysOk := alVecRef(s, 84)
	m4bSrc := alVecRef(s, 85)
	m4bPr := alVecRef(s, 86)
	m4bMod := alVecRef(s, 87)
	m4bRes := alVecRef(s, 88)
	m4bIrs := alVecRef(s, 89)
	m4bAlIr := alVecRef(s, 90)
	m4bFlIr := alVecRef(s, 91)
	m4bSyIr := alVecRef(s, 92)
	m4bOk := alVecRef(s, 93)
	shFr := alVecRef(s, 94)
	shVm := alVecRef(s, 95)
	shLm := alVecRef(s, 96)
	shIr := alVecRef(s, 97)
	shOk := alVecRef(s, 98)
	limOk := alVecRef(s, 99)
	sxVm := alVecRef(s, 100)
	sxLm := alVecRef(s, 101)
	sxL64 := alVecRef(s, 102)
	sxL32 := alVecRef(s, 103)
	sxL8 := alVecRef(s, 104)
	sxS64 := alVecRef(s, 105)
	sxS32 := alVecRef(s, 106)
	sxS8 := alVecRef(s, 107)
	sxRbp := alVecRef(s, 108)
	sxR13 := alVecRef(s, 109)
	sxRsp := alVecRef(s, 110)
	sxR12 := alVecRef(s, 111)
	sxD16 := alVecRef(s, 112)
	sxSd16 := alVecRef(s, 113)
	sxOk := alVecRef(s, 114)
	r3NogcOk := alVecRef(s, 115)
	r3Src := alVecRef(s, 116)
	r3Pr := alVecRef(s, 117)
	r3Mod := alVecRef(s, 118)
	r3FnMap := alVecRef(s, 119)
	r3Res := alVecRef(s, 120)
	r3Irs := alVecRef(s, 121)
	r3ClzIr := alVecRef(s, 122)
	r3SelIr := alVecRef(s, 123)
	r3LoadIr := alVecRef(s, 124)
	r3BswIr := alVecRef(s, 125)
	r3MemIr := alVecRef(s, 126)
	selVm := alVecRef(s, 127)
	selLmC := alVecRef(s, 128)
	selCAlias := alVecRef(s, 129)
	selTAlias := alVecRef(s, 130)
	selFAlias := alVecRef(s, 131)
	selStrC := alVecRef(s, 132)
	clzAlias := alVecRef(s, 133)
	r3Ok := alVecRef(s, 134)
	r4eSrc := alVecRef(s, 135)
	r4ePr := alVecRef(s, 136)
	r4eMod := alVecRef(s, 137)
	r4eRes := alVecRef(s, 138)
	r4eIrs := alVecRef(s, 139)
	r4eMcpIr := alVecRef(s, 140)
	r4eCloIr := alVecRef(s, 141)
	r4eOk := alVecRef(s, 142)
	abiF64str := alVecRef(s, 143)
	r5Src := alVecRef(s, 144)
	r5Pr := alVecRef(s, 145)
	r5Mod := alVecRef(s, 146)
	r5Res := alVecRef(s, 147)
	r5Irs := alVecRef(s, 148)
	r5OpsIr := alVecRef(s, 149)
	r5F64Ir := alVecRef(s, 150)
	r5CrIr := alVecRef(s, 151)
	tcAuwIdx := alVecRef(s, 152)
	tcMvcIdx := alVecRef(s, 153)
	tcMvmIdx := alVecRef(s, 154)
	wbOnlyPr := alVecRef(s, 155)
	wbOnlyRefs := alVecRef(s, 156)
	r5Cmp0 := alVecRef(s, 157)
	r5Ok := alVecRef(s, 158)
	bjPr := alVecRef(s, 159)
	bjMod := alVecRef(s, 160)
	bjFmap := alVecRef(s, 161)
	bjRes := alVecRef(s, 162)
	bjIr := alVecRef(s, 163)
	biAndOk := alVecRef(s, 164)
	biBjOk := alVecRef(s, 165)
	flPeep := alVecRef(s, 166)
	liveFlags := alVecRef(s, 167)
	zeroLive := alVecRef(s, 168)
	jumpDead := alVecRef(s, 169)
	zeroJump := alVecRef(s, 170)
	zeroDead := alVecRef(s, 171)
	removedSink := alVecRef(s, 172)
	zeroThroughO2 := alVecRef(s, 173)
	testAfterNop := alVecRef(s, 174)
	testThroughO2 := alVecRef(s, 175)
	testO2Tail := alVecRef(s, 176)
	leaCopy := alVecRef(s, 177)
	leaLive := alVecRef(s, 178)
	pInv := alVecRef(s, 179)
	pDmv := alVecRef(s, 180)
	pAdd := alVecRef(s, 181)
	sxSpVm := alVecRef(s, 182)
	sxSpLm := alVecRef(s, 183)
	sxSpFr := alVecRef(s, 184)
	sxSpSt := alVecRef(s, 185)
	sxSpLd := alVecRef(s, 186)
	advOk := alVecRef(s, 187)
	p2Src := alVecRef(s, 188)
	p2Pr := alVecRef(s, 189)
	p2Mod := alVecRef(s, 190)
	p2Res := alVecRef(s, 191)
	p2Irs := alVecRef(s, 192)
	p2Cs := alVecRef(s, 193)
	p2Sl := alVecRef(s, 194)
	p2Ng := alVecRef(s, 195)
	p2DupCmp := alVecRef(s, 196)
	p2Lr := alVecRef(s, 197)
	p2Lv := alVecRef(s, 198)
	p2FwdIr := alVecRef(s, 199)
	p2LoopIr := alVecRef(s, 200)
	p2DblMov := alVecRef(s, 201)
	p2DblLea := alVecRef(s, 202)
	p2Boom5 := alVecRef(s, 203)
	p2Jmps := alVecRef(s, 204)
	p2RiprR11 := alVecRef(s, 205)
	p2RiprMv11 := alVecRef(s, 206)
	p2RiprChain11 := alVecRef(s, 207)
	p2RiprJc := alVecRef(s, 208)
	p2RiprJitMv := alVecRef(s, 209)
	p2RiprJitCh := alVecRef(s, 210)
	p2SetccLive := alVecRef(s, 211)
	p2SibSt := alVecRef(s, 212)
	p2OvlSt := alVecRef(s, 213)
	p2SibEsc := alVecRef(s, 214)
	p2MvTcst := alVecRef(s, 215)
	p2SwDropEt := alVecRef(s, 216)
	p2RiprPeep11 := alVecRef(s, 217)
	p2DropInv := alVecRef(s, 218)
	p2SvOnlyM := alVecRef(s, 219)
	p2DdbRes := alVecRef(s, 220)
	p2DdbAddr := alVecRef(s, 221)
	p2DdbRip17 := alVecRef(s, 222)
	p2DdbQuad47 := alVecRef(s, 223)
	p2DdbCyc3 := alVecRef(s, 224)
	p2DdbAlign := alVecRef(s, 225)
	p2JtblNostatic := alVecRef(s, 226)
	p2CcwRax := alVecRef(s, 227)
	p2ExtTg := alVecRef(s, 228)
	p2FxguardConst := alVecRef(s, 229)
	peep2Ok := alVecRef(s, 230)
	r2St := alVecRef(s, 231)
	r2Ok := alVecRef(s, 232)
	cg3St := alVecRef(s, 233)
	cg3Ok := alVecRef(s, 234)
	lepSt := alVecRef(s, 235)
	lepOk := alVecRef(s, 236)
	rawOk := alVecRef(s, 237)
	jitRes := alVecRef(s, 238)
	jitOk := alVecRef(s, 239)
	simdSt := alVecRef(s, 240)
	simdOk := alVecRef(s, 241)
	sgSt := alVecRef(s, 242)
	sgOk := alVecRef(s, 243)
	ssSt := alVecRef(s, 244)
	ssOk := alVecRef(s, 245)
	allOk := alVecRef(s, 246)
	if alTruthy(allOk) {
		return xaAirOk(
			[]any{
				alSym("abi"),
				abiOk,
				alSym("full"),
				fullOk,
				alSym("fast"),
				fastOk,
				alSym("m3"),
				m3Checks,
				alSym("peephole"),
				peepOk,
				alSym("val-bits"),
				vbOk,
				alSym("clo-self"),
				csOk,
				alSym("par-lbl"),
				parLblOk,
				alSym("neg-caught"),
				negOk,
				alSym("h2-big-shift"),
				h2Ok,
				alSym("priv"),
				privOk,
				alSym("m4b"),
				m4bOk,
				alSym("shift-clobber"),
				shOk,
				alSym("limits"),
				limOk,
				alSym("sib-loadx-storex"),
				sxOk,
				alSym("r3"),
				r3Ok,
				alSym("r4e"),
				r4eOk,
				alSym("r5"),
				r5Ok,
				alSym("peep2"),
				peep2Ok,
				alSym("r2"),
				r2Ok,
				alSym("cg3"),
				cg3Ok,
				alSym("raw-data"),
				rawOk,
				alSym("jit"),
				jitOk,
				alSym("simd"),
				simdOk,
				alSym("stack-guard"),
				sgOk,
				alSym("steady"),
				ssOk,
				alSym("n-funcs"),
				func() any { if alTruthy(fullOk) { return xaListLen(nth(0, alTail(resFull))) }; return 0 }(),
			},
		)
	} else {
		return xaAirErr(
			[]any{
				alSym("abi"),
				abiOk,
				alSym("parsed"),
				func() any { if alTruthy(parsedOk) { return true }; return alTail(pr) }(),
				alSym("full"),
				func() any { if alTruthy(xaAirErrP(resFull)) { return alTail(resFull) }; return fullOk }(),
				alSym("fast"),
				func() any { if alTruthy(xaAirErrP(resFast)) { return alTail(resFast) }; return fastOk }(),
				alSym("m3"),
				m3Checks,
				alSym("peephole"),
				peepOk,
				alSym("val-bits"),
				func() any { if alTruthy(xaAirErrP(vbRes)) { return alTail(vbRes) }; return vbOk }(),
				alSym("clo-self"),
				func() any { if alTruthy(xaAirErrP(csResFull)) { return alTail(csResFull) }; return csOk }(),
				alSym("par-lbl"),
				parLblOk,
				alSym("neg-caught"),
				negOk,
				alSym("h2-big-shift"),
				func() any { if alTruthy(xaAirErrP(h2Res)) { return alTail(h2Res) }; return h2Ok }(),
				alSym("priv"),
				func() any { if alTruthy(xaAirErrP(privResFull)) { return alTail(privResFull) }; return privOk }(),
				alSym("m4b"),
				func() any {
					if alTruthy(xaAirErrP(m4bRes)) {
						return alTail(m4bRes)
					} else if alTruthy(m4bOk) {
						return true
					} else {
						return []any{
							alSym("sys"),
							m4bSysOk,
							alSym("al18"),
							xaBeX64IrHasOpP(m4bAlIr, 18),
							alSym("al14"),
							xaBeX64IrHasOpP(m4bAlIr, 14),
							alSym("alchk"),
							xaBeX64CheckIrOpts(m4bAlIr, nil, 0, true),
							alSym("fl18"),
							xaBeX64IrHasOpP(m4bFlIr, 18),
							alSym("flchk"),
							xaBeX64CheckIrOpts(m4bFlIr, nil, 0, true),
							alSym("sy53"),
							xaBeX64IrHasOpP(m4bSyIr, 53),
							alSym("sychk"),
							xaBeX64CheckIrOpts(m4bSyIr, nil, 0, true),
						}
					}
				}(),
				alSym("shift-clobber"),
				shOk,
				alSym("limits"),
				limOk,
				alSym("sib-loadx-storex"),
				[]any{
					alSym("l64"),
					xaBeX64IrHasExactOpP(sxL64, []any{44, 2, 0, 1}),
					alSym("l64len"),
					xaListLen(sxL64),
					alSym("l32"),
					xaBeX64IrHasExactOpP(sxL32, []any{120, 2, 0, 1}),
					alSym("l32sh"),
					xaBeX64IrCountOp(sxL32, 34, 0),
					alSym("l32sa"),
					xaBeX64IrCountOp(sxL32, 36, 0),
					alSym("l8"),
					xaBeX64IrHasExactOpP(sxL8, []any{40, 2, 0, 1}),
					alSym("s64"),
					xaBeX64IrHasExactOpP(sxS64, []any{45, 0, 1, 2}),
					alSym("s32"),
					xaBeX64IrHasExactOpP(sxS32, []any{43, 0, 1, 2}),
					alSym("s8"),
					xaBeX64IrHasExactOpP(sxS8, []any{41, 0, 1, 2}),
					alSym("rbp"),
					xaBeX64IrHasExactOpP(sxRbp, []any{44, 2, 5, 1}),
					alSym("r13"),
					xaBeX64IrHasExactOpP(sxR13, []any{44, 2, 13, 1}),
					alSym("rsp"),
					[]any{
						(!(alTruthy(xaBeX64IrHasOpP(sxRsp, 44)))),
						xaBeX64IrHasExactOpP(sxRsp, []any{148, 11, 0, 11, 3, 0}),
					},
					alSym("r12"),
					[]any{xaBeX64IrHasExactOpP(sxR12, []any{44, 2, 0, 12}), xaListLen(sxR12)},
					alSym("d16"),
					xaBeX64IrHasExactOpP(sxD16, []any{44, 2, 0, 1, 16}),
					alSym("sd16"),
					xaBeX64IrHasExactOpP(sxSd16, []any{45, 0, 1, 2, 16}),
					alSym("chk1"),
					xaBeX64CheckIrOpts(
						alCons([]any{0, "xfn_sx"}, xaAppendFast(sxRbp, []any{[]any{21}})),
						nil,
						0,
						true,
					),
					alSym("chk2"),
					xaBeX64CheckIrOpts(
						alCons([]any{0, "xfn_sx"}, xaAppendFast(sxR13, []any{[]any{21}})),
						nil,
						0,
						true,
					),
				},
				alSym("r3"),
				func() any {
					if alTruthy(xaAirErrP(r3Res)) {
						return alTail(r3Res)
					} else if alTruthy(r3Ok) {
						return true
					} else {
						return []any{
							alSym("nogc"),
							r3NogcOk,
							alSym("chk"),
							xaBeX64CheckAllFnsIr(r3Irs, xaAirModFuncs(r3Mod)),
							alSym("clz"),
							[]any{xaBeX64IrHasOpP(r3ClzIr, 139), (!(alTruthy(xaBeX64IrHasOpP(r3ClzIr, 18))))},
							alSym("mem"),
							[]any{
								xaBeX64IrHasExactOpP(r3MemIr, []any{4, 0, 72340172838076673}),
								xaBeX64IrHasOpP(r3MemIr, 37),
								xaBeX64IrHasExactOpP(r3MemIr, []any{3, 7, 0, 0}),
								xaBeX64IrHasOpP(r3MemIr, 39),
								xaBeX64IrHasOpP(r3MemIr, 55),
								xaBeX64IrHasOpP(r3MemIr, 54),
							},
							alSym("sel"),
							[]any{
								xaBeX64IrHasOpP(r3SelIr, 76),
								xaBeX64IrCountOp(r3SelIr, 5, 0),
								(!(alTruthy(xaBeX64IrHasOpP(r3SelIr, 7)))),
								(!(alTruthy(xaBeX64IrHasOpP(r3SelIr, 18)))),
								xaBeX64IrHasExactOpP(selCAlias, []any{28, 0, 0}),
								xaBeX64IrHasExactOpP(selCAlias, []any{76, "ne", 0, 1}),
								xaBeX64IrHasExactOpP(selTAlias, []any{76, "e", 1, 11}),
								xaBeX64IrHasExactOpP(selFAlias, []any{76, "ne", 2, 11}),
								xaBeX64IrHasOpP(selStrC, 5),
							},
							alSym("frameless"),
							[]any{(!(alTruthy(xaBeX64IrHasOpP(r3LoadIr, 18)))), xaBeX64IrHasOpP(r3BswIr, 18)},
						}
					}
				}(),
				alSym("r4e"),
				func() any { if alTruthy(xaAirErrP(r4eRes)) { return alTail(r4eRes) }; return r4eOk }(),
				alSym("r5"),
				func() any { if alTruthy(xaAirErrP(r5Res)) { return alTail(r5Res) }; return r5Ok }(),
				alSym("adv"),
				advOk,
				alSym("self-counted"),
				selfCountedOk,
				alSym("peep2"),
				func() any { if alTruthy(xaAirErrP(p2Res)) { return alTail(p2Res) }; return peep2Ok }(),
				alSym("r2"),
				r2St,
				alSym("cg3"),
				cg3St,
				alSym("raw-data"),
				rawOk,
				alSym("jit"),
				jitRes,
				alSym("simd"),
				simdSt,
				alSym("stack-guard"),
				sgSt,
				alSym("steady"),
				ssSt,
			},
		)
	}
}

// Alien-S AIR-L test module source (part a) consumed by `xa-be-x64-selftest`.
func xaBeX64SelftestAirSrcA() any {
	return "(air-module be_x64_test\n              (data d_str string \"hello\")\n              (data d_big bigint 123456789012345678901234567890)\n              (data d_f64 f64 3.5)\n              (data d_pair pair (1 . 2))\n              (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) a)\n                  (l.store (type val) p (i 16) g)\n                  (= (pv val) (l.tag p (i 1)))\n                  (l.store.wb (type val) pv (i 7) b)\n                  (ret pv g)))\n              (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n                (attrs (effects div trap) (caps))\n                (block entry ((x i64) (y i64) (fx f64) (fy f64))\n                  (= ((s i64) (ovf b1)) (l.add.ovf x y))\n                  (= (q i64) (l.sdiv s y))\n                  (= (r i64) (l.srem x y))\n                  (= (sh i64) (l.shl q r))\n                  (= (rt i32) (l.trunc q))\n                  (= (r32 i32) (l.trunc r))\n                  (= (rr i32) (l.rotr32 rt r32))\n                  (= (pc i64) (l.popcnt sh))\n                  (= (lz i64) (l.clz pc))\n                  (= (tz i64) (l.ctz lz))\n                  (= (has_sse2 b1) (l.cpu.has (sym sse2)))\n                  (= (fz f64) (l.fadd fx fy))\n                  (= (fm f64) (l.fma fx fy fz))\n                  (= (fs f64) (l.fsqrt fm))\n                  (= (fc b1) (l.fcmp (sym ult) fx fs))\n                  (= (f32a f32) (l.cvt.f32.f64 fx))\n                  (= (f32b f32) (l.cvt.f32.f64 fy))\n                  (= (f32m f32) (l.fma f32a f32b f32a))\n                  (= (f32s f32) (l.fsqrt f32m))\n                  (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n                  (= (fc64 i64) (l.zext fc))\n                  (= (f32c64 i64) (l.zext f32c))\n                  (= (cboth i64) (l.or fc64 f32c64))\n                  (= (tzc i64) (l.add tz cboth))\n                  (= (rri i64) (l.zext rr))\n                  (= (tzi i64) (l.add tzc rri))\n                  (= (fi i64) (l.cvt.i64.f64 fm))\n                  (= (sel i64) (l.select ovf fi tzi))\n                  (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n                (block b0 ((v0 i64))\n                  (= (b0v i64) (l.add v0 (i 10)))\n                  (ret b0v))\n                (block b1 ((v1 i64))\n                  (= (b1v i64) (l.sub v1 (i 1)))\n                  (ret b1v))\n                (block bdef ((vd i64))\n                  (ret vd)))\n              (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n                (attrs (effects) (caps))\n                (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n                  (= (s89 f64) (l.fadd a8 a9))\n                  (= (s f64) (l.fadd a0 s89))\n                  (= (cinf val) (h.const (f inf)))\n                  (ret cinf s)))\n              (func simd_mem ((p ptr) (n i64)) -> (i64)\n                (attrs (effects read write alloc move hp sync) (caps))\n                (block entry ((p ptr) (n i64))\n                  (l.storex (type i64) p n (i 8) (i 0) (i 42))\n                  (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n                  (= (c1 i32) (l.trunc (i 1)))\n                  (= (c2 i32) (l.trunc (i 2)))\n                  (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n                  (= (cnil val) (h.const nil))\n                  (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n                  (= (dynt val) (l.tag dynp (i 1)))\n                  (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n                  (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n                  (= (vc (vec f64 2)) (v.fma va vb va))\n                  (v.store (type (vec f64 2)) dynp (i 0) vc)\n                  (= (rsum f64) (v.reduce vc))\n                  (= (c7 i32) (l.trunc (i 7)))\n                  (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n                  (= (vj (vec i32 4)) (v.add vi vi))\n                  (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n                  (= (vcgt (vec i32 4)) (v.cmpgt vj vi))\n                  (= (msk i64) (v.movemask vceq))\n                  (= (mskg i64) (v.movemask vcgt))\n                  (= (vb32 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 32)))\n                  (= (vb0 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 0)))\n                  (= (vbg (vec i8 16)) (v.cmpgt vb32 vb0))\n                  (= (mskb i64) (v.movemask vbg))\n                  (= (ri i64) (l.cvt.i64.f64 rsum))\n                  (= (s0 i64) (l.add msk mskg))\n                  (= (s0b i64) (l.add s0 mskb))\n                  (= (s1 i64) (l.add s0b ri))\n                  (= (s2 i64) (l.add lv s1))\n                  (ret s2)))\n              (func arena_catch_mv ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps dyn))\n                (block entry ((x val) (n i64))\n                  (= cnil (h.const nil))\n                  (= ct (h.const t))\n"
}

// Alien-S AIR-L test module source (part b) consumed by `xa-be-x64-selftest`.
func xaBeX64SelftestAirSrcB() any {
	return "                  (= csym (h.const (sym foo)))\n                  (= cstr (h.const \"hi\"))\n                  (= cs (h.const (data d_str)))\n                  (= cb (h.const (data d_big)))\n                  (= cf (h.const (data d_f64)))\n                  (= cp (h.const (data d_pair)))\n                  (= clo0 (h.clo.new (sym helper)))\n                  (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n                  (h.arena.enter)\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) r0)\n                  (l.store (type val) p (i 16) r1)\n                  (= (av val) (l.tag p (i 1)))\n                  (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n                  (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n                  (h.catch.enter (blk hblk))\n                  (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n                  (h.catch.exit)\n                  (ret cv))\n                (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n                  (ret hv0)))\n              (func tc_catch ((c val) (a0 val) (a1 val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync noreturn) (caps dyn))\n                (block entry ((c val) (a0 val) (a1 val))\n                  (= (x0 i64) (l.tc.load (type i64) (sym extra-argc)))\n                  (l.tc.store (sym mv-roots) (i 1) a0)\n                  (l.tc.store (type i64) (sym mv-count) x0)\n                  (h.catch.enter (blk hblk))\n                  (h.catch-ret a0 a1))\n                (block hblk ((hv0 val) (hv1 val)) (attrs handler)\n                  (tailcall.clo c hv0 hv1 c c c c c)))\n              (func tail_fp_target ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (= (s f64) (l.fadd a b))\n                  (ret s)))\n              (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (tailcall tail_fp_target b a)))\n              (func tail_leaf ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x y))\n                  (br c tblk fblk))\n                (block tblk ()\n                  (ret x))\n                (block fblk ()\n                  (ret y)))\n              (func self_gc ((x val)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val))\n                  (= (me val) (call.rt (sym rt_b_self)))\n                  (l.store.wb (type val) x (i 7) me)\n                  (ret x)))\n              (func m3_features ((x val) (y i64) (fx f64) (fy f64)) -> (val)\n                (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n                (block entry ((x val) (y i64) (fx f64) (fy f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n                  (l.store (type val) p1 (i 8) x)\n                  (l.store (type val) p1 (i 16) x)\n                  (= (t1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n                  (l.store (type val) p2 (i 8) t1)\n                  (l.store (type val) p2 (i 16) t1)\n                  (= (t2 val) (l.tag p2 (i 1)))\n                  (= (clo1 val) (h.clo.new (sym tail_leaf) t1 t2))\n                  (= (w1 i64) (l.shl y (i 3)))\n                  (= (v1 val) (l.fix.word w1) (attr tag0 t))\n                  (= ((s i64) (ovf b1)) (l.add.ovf y (i 1)))\n                  (br ovf (bovf s) (bfcmp s)))\n                (block bovf ((sv i64))\n                  (= (fv val) (l.fix.word sv))\n                  (ret fv))\n                (block bfcmp ((sv2 i64))\n                  (= (fc2 b1) (l.fcmp (sym oeq) fx fy))\n                  (br fc2 (bsw x) (bdef x)))\n                (block bsw ((k val))\n                  (switch k\n                    ((i 10) (barm0 k))\n                    ((i 11) (barm1 k))\n                    ((i 12) (barm0 k))\n                    ((i 13) (barm1 k))\n                    ((i 14) (barm0 k))\n                    (default (bdef k))))\n                (block barm0 ((a0 val))\n                  (ret a0))\n                (block barm1 ((a1 val))\n                  (ret a1))\n                (block bdef ((ad val))\n                  (ret ad))))"
}

// Concatenated AIR-L test source used by `xa-be-x64-selftest`.
func xaBeX64SelftestAirSrc() any {
	return alCat(xaBeX64SelftestAirSrcA(), xaBeX64SelftestAirSrcB())
}

// Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux x86-64 ELF64 executable
// whose `_start` calls `xfn_main` and exits with its return code (for multi-target regression tests).
// !caps: (!io !fs-rw)
func xaBeX64AirElfCli() any {
	args := xaObjCliAfterDd(sysArgv())
	inPath := nth(0, args)
	outPath := nth(1, args)
	pr := xaAirParseStr(readFile(inPath))
	m := func() any { if alTruthy(alHead(pr)) { return alTail(pr) }; return func() any { panic(alCat("x64 AIR-L parse failed: ", alStr(alTail(pr)))) }() }()
	res := xaBeX64CompileModOpts(m, map[any]any{}, xaCmodNew(), nil, true)
	irs := func() any { if alTruthy(xaAirErrP(res)) { return func() any { panic(alStr(alTail(res))) }() }; return nth(1, res) }()
	fnIr := xaObjFlattenIrsRev(irs, nil)
	cmodOut := nth(2, res)
	startIr := []any{
		[]any{0, "_start"},
		[]any{4, 0, 158},
		[]any{4, 7, 4097},
		[]any{15, 6, "tc_stub"},
		[]any{53},
		[]any{9, "xfn_main"},
		[]any{1, 7, 0},
		[]any{4, 0, 231},
		[]any{53},
	}
	sst := xaStreamAddIr(xaAppendFast(startIr, fnIr), 4194304, xaStreamNew(xaElfCodeOff(), nil))
	udata := xaAppendFast(
		reverse(xaCmodXcmdata(cmodOut)),
		[]any{[]any{50}, []any{0, "tc_stub"}, []any{49, 4096}},
	)
	elf := xaStreamFinishElfOpts(sst, nil, udata, 0, nil)
	xaObjWriteFile(outPath, xaChunksToBytes(alTail(elf)))
	return 0
}

// Lower a standalone verified AIR-L module to `(xa-air-mir-dump-v2 "air" nil <air-l> <mir-fns>)`
// for standalone `alien-ir-verify --air-file` regression checks.
// !caps: (!io !fs-rw)
func xaBeX64AirlMirDumpCli() any {
	args := xaObjCliAfterDd(sysArgv())
	inPath := nth(0, args)
	outPath := nth(1, args)
	pr := xaAirParseStr(readFile(inPath))
	m := func() any { if alTruthy(alHead(pr)) { return alTail(pr) }; return func() any { panic(alCat("x64 AIR-L parse failed: ", alStr(alTail(pr)))) }() }()
	vr := xaAirVerifyModOpts(m, true)
	_ = func() any { if alTruthy(alHead(vr)) { return true }; return func() any { panic(xaAirDrvJoinErrs(nth(1, vr), "")) }() }()
	funcs := xaAirModFuncs(m)
	dm := xaAirBuildDataMapLoop(xaAirModData(m), map[any]any{})
	sl := xaAirPrintMod(m)
	smir := xaDumpAirMirFnsLoop(funcs, map[any]any{}, dm, xaCmodNew(), nil, nil, alCons("(\n", nil))
	xaDumpAirA64Write(
		outPath,
		[]any{xaCat3("(", xaBeX64MirDumpRoot(), " \"air\"\nnil\n"), sl, "\n", smir, ")\n"},
	)
	return 0
}

