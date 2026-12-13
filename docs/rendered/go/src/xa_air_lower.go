// [Alien pure view (go) | 244 fns, 0 structs | 0 effectful]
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

// List of SSA variable names, diagnostic messages, or reserved identifier strings.
type XaAirLStrList = []string

// List of generated or parameter symbol names in AST lowering.
type XaAirLSymList = []AlSym

// Pair of AIR-H opcode strings for compound accessor expansions (`cadr`/`cddr`/etc.).
type XaAirLStrPair = struct{ Head string; Tail string }

// String-to-string lookup map used by lowering environments and kind maps.
type XaAirLStrMap = map[string]string

// String membership set used by Tarjan SCC and f64 box-elision analyses.
type XaAirLStrSet = map[string]bool

// Function-name to effect-bitmask map used by interprocedural effect summarization.
type XaAirLEffMap = map[string]int64

// Check whether an integer fits in the signed 61-bit tagged fixnum range ([-2^60, 2^60-1]).
func xaAirLFixnumFits(n any) bool {
	return ((n >= -1152921504606846976) && (n <= 1152921504606846975))
}

// Test whether a value is a symbol whose print name equals the target string.
func xaAirLSymEq(s any, target string) bool {
	return (symbolp(s) && alEqual(alStr(s), target))
}

// Extract the leading symbol name of a list form as a string, or nil for non-symbol heads.
func xaAirLHeadName(expr any) any {
	if (pairp(expr) && symbolp(alHead(expr))) {
		return alStr(alHead(expr))
	} else {
		return nil
	}
}

// Concatenate verifier error entries into a single `; `-delimited diagnostic string.
func xaAirLJoinErrs(errs any, acc string) string {
	if (errs == nil) {
		return acc
	} else if pairp(errs) {
		hd := alHead(errs)
		s := func() any { if stringp(hd) { return hd }; return alStr(hd) }()
		nxt := func() any { if alEqual(acc, "") { return s }; return xaCat3(acc, "; ", s) }()
		return xaAirLJoinErrs(alTail(errs), nxt)
	} else {
		s := func() any { if stringp(errs) { return errs }; return alStr(errs) }()
		if alEqual(acc, "") {
			return s
		} else {
			return xaCat3(acc, "; ", s)
		}
	}
}

// Build an AIR return-type list containing the requested count of `val` entries.
func xaAirLNVals(n int64, acc XaAirLStrList) XaAirLStrList {
	if (n <= 0) {
		return acc
	} else {
		return xaAirLNVals(alWrap((n - 1)), alCons("val", acc))
	}
}

// Take the first N elements of a list, padding missing tail slots with nil.
func xaAirLTakeN(xs []any, n int64, acc []any) []any {
	if (n <= 0) {
		return reverse(acc)
	} else if (xs == nil) {
		return xaAirLTakeN(nil, alWrap((n - 1)), alCons(nil, acc))
	} else {
		return xaAirLTakeN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Wrap SSA variable names into `(var <name>)` AIR instruction operands.
func xaAirLMapVars(vnames XaAirLStrList, acc []any) []any {
	if (vnames == nil) {
		return reverse(acc)
	} else {
		return xaAirLMapVars(alTail(vnames), alCons([]any{alSym("var"), alHead(vnames)}, acc))
	}
}

// Recognize `!`-prefixed capability or annotation symbols (length > 1, leading `!`).
func xaAirLBangSymP(x any) bool {
	return (symbolp(x) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 1) && (alAt(s, 0) == 33))
		}()))
}

// Check that a syntactic keyword is not shadowed by a lexical binding or user function.
func xaAirLKwFreeP(nm string, env any, fnSigs any) bool {
	return ((xaSbHasP(nm, env) == nil) && (xaSbHasP(nm, fnSigs) == nil))
}

// State vector: 5-slot hot (vec vid insts-rev blk-hdr fblks cold) + 27-slot cold
// Hot slots:
//  0: next-vid          1: cur-binsts-rev    2: blk-hdr (nil or (vec bname bparams battrs))
//  3: finished-blks-rev 4: cold (25 slots)
// Cold slots:
//  0: cur-fn            1: cur-arity         2: cur-ret-count     3: fn-sigs
//  4: data-tbl          5: data-rev          6: next-data-id      7: next-bid
//  8: used-names        9: loop-hdr-p       10: arena-depth      11: catch-stack
//  12: req-caps         13: fn-caps          14: ret-guards       15: (self-target . pguards)
//  16: pure-clo-p       17: is-main-p        18: next-lam-id      19: lifted-fns-rev
//  20: setq-names       21: mut-keys         22: mut-vals         23: next-mut-id
//  24: root-fn          25: fbip-vars        26: dbg (`-g` only: `#(current-src keymap)`, see xa_dwarf_stmt.aln)
func xaAirLMkSt(fnSigs any, dataTbl any, dataRev any, nextDataId any) any {
	return []any{
		0,
		nil,
		nil,
		nil,
		[]any{
			nil,
			0,
			1,
			fnSigs,
			dataTbl,
			dataRev,
			nextDataId,
			0,
			map[any]any{},
			nil,
			0,
			nil,
			0,
			0,
			nil,
			alCons("entry", nil),
			nil,
			nil,
			0,
			nil,
			nil,
			nil,
			nil,
			0,
			nil,
			nil,
			nil,
		},
	}
}

// Read the name of the function currently being lowered from cold state.
func xaAirLStFn(st any) any {
	return alVecRef(alVecRef(st, 4), 0)
}

// Read the parameter count of the function currently being lowered.
func xaAirLStArity(st any) any {
	return alVecRef(alVecRef(st, 4), 1)
}

// Read the declared or inferred return arity of the current function (negative means callee-forwarded).
func xaAirLStRetcnt(st any) any {
	return alVecRef(alVecRef(st, 4), 2)
}

// Read the module function signature map (`name -> (arity retcnt caps ret-guards)`).
func xaAirLStFnsigs(st any) any {
	return alVecRef(alVecRef(st, 4), 3)
}

// Read the deduplication map from interned constant keys to module data labels.
func xaAirLStDatatbl(st any) any {
	return alVecRef(alVecRef(st, 4), 4)
}

// Read the reversed list of interned module data entries emitted so far.
func xaAirLStDatarev(st any) any {
	return alVecRef(alVecRef(st, 4), 5)
}

// Read the next sequential counter for interned module data labels.
func xaAirLStDataid(st any) any {
	return alVecRef(alVecRef(st, 4), 6)
}

// Read the next SSA value counter used to mint fresh virtual register names.
func xaAirLStVid(st any) any {
	return alVecRef(st, 0)
}

// Read the next basic-block counter used to mint fresh block labels.
func xaAirLStBid(st any) any {
	return alVecRef(alVecRef(st, 4), 7)
}

// Read the set of reserved SSA names (such as parameters) that fresh value IDs must avoid.
func xaAirLStUsed(st any) any {
	return alVecRef(alVecRef(st, 4), 8)
}

// Read the label of the currently open basic block, or nil when no block is open.
func xaAirLStBname(st any) any {
	h := alVecRef(st, 2)
	if (h == nil) {
		return nil
	} else {
		return alVecRef(h, 0)
	}
}

// Read the SSA block-parameter list of the currently open basic block.
func xaAirLStBparams(st any) any {
	h := alVecRef(st, 2)
	if (h == nil) {
		return nil
	} else {
		return alVecRef(h, 1)
	}
}

// Read the reversed instruction list accumulated in the currently open basic block.
func xaAirLStBinsts(st any) any {
	return alVecRef(st, 1)
}

// Read the attribute list (e.g. `cold`, `handler`) of the currently open basic block.
func xaAirLStBattrs(st any) any {
	h := alVecRef(st, 2)
	if (h == nil) {
		return nil
	} else {
		return alVecRef(h, 2)
	}
}

// Read the reversed list of finalized raw basic blocks for the current function.
func xaAirLStFblks(st any) any {
	return alVecRef(st, 3)
}

// Read whether a self-tail-call back-edge was emitted, requiring a `loop-header` block attribute.
func xaAirLStLoophdr(st any) any {
	return alVecRef(alVecRef(st, 4), 9)
}

// Read the current lexical nesting depth of enclosing `with-arena` regions.
func xaAirLStAdepth(st any) any {
	return alVecRef(alVecRef(st, 4), 10)
}

// Read the stack of lexically enclosing `catch-return` frames for local early-return lowering.
func xaAirLStCstack(st any) any {
	return alVecRef(alVecRef(st, 4), 11)
}

// Read the bitmask of capabilities dynamically required by instructions lowered in the current function.
func xaAirLStRcaps(st any) any {
	return alVecRef(alVecRef(st, 4), 12)
}

// Read the declared capability bitmask of the function currently being lowered.
func xaAirLStFncaps(st any) any {
	return alVecRef(alVecRef(st, 4), 13)
}

// Read the per-slot return type guard kinds enforced before returning from the current function.
func xaAirLStRetguards(st any) any {
	return alVecRef(alVecRef(st, 4), 14)
}

// Read the target block label for self-tail-call jumps (`entry` or `body_0` after parameter guards); slot 15's head is
// `(label . self1-plan)` while a guard-bypass plan is installed (see `xa-air-l-s1-plan`).
func xaAirLStSelftgt(st any) any {
	x := alHead(alVecRef(alVecRef(st, 4), 15))
	if pairp(x) {
		return alHead(x)
	} else {
		return x
	}
}

// Read the current function's self-tail guard-bypass plan (`xa-air-l-s1-plan`), or nil.
func xaAirLStSelf1(st any) any {
	x := alHead(alVecRef(alVecRef(st, 4), 15))
	if pairp(x) {
		return alTail(x)
	} else {
		return nil
	}
}

// Install or replace the current function's self-tail guard-bypass plan.
func xaAirLStSetSelf1(st any, plan any) any {
	return xaAirLStWithCold(
		st,
		vecSet(alVecRef(st, 4), 15, alCons(alCons(xaAirLStSelftgt(st), plan), xaAirLStPguards(st))),
	)
}

// Read the per-parameter scalar guard kinds re-enforced on self-tail-call back-edges, or nil when none exist.
func xaAirLStPguards(st any) any {
	return alTail(alVecRef(alVecRef(st, 4), 15))
}

// Read whether closures in this module are statically verified pure (omitting `dyn` caps on calls).
func xaAirLStPureclop(st any) any {
	return alVecRef(alVecRef(st, 4), 16)
}

// Read whether the function currently being lowered is the synthetic top-level entry function.
func xaAirLStIsmainp(st any) any {
	return alVecRef(alVecRef(st, 4), 17)
}

// Read the next sequential counter for naming lifted `lambda` functions.
func xaAirLStLamid(st any) any {
	return alVecRef(alVecRef(st, 4), 18)
}

// Read the reversed list of lifted `lambda` AIR functions accumulated across the module.
func xaAirLStLifted(st any) any {
	return alVecRef(alVecRef(st, 4), 19)
}

// Read the set of variable names assigned via `__xa_setq` anywhere in the current function.
func xaAirLStSetqnames(st any) any {
	return alVecRef(alVecRef(st, 4), 20)
}

// Read the ordered list of active mutable-variable keys threaded as implicit SSA block parameters.
func xaAirLStMutkeys(st any) any {
	return alVecRef(alVecRef(st, 4), 21)
}

// Read the map from active mutable-variable keys to their current SSA value names.
func xaAirLStMutvals(st any) any {
	return alVecRef(alVecRef(st, 4), 22)
}

// Read the next disambiguating ID counter for unique mutable-variable keys (`name@id`).
func xaAirLStMutid(st any) any {
	return alVecRef(alVecRef(st, 4), 23)
}

// Read the enclosing top-level function name used to namespace lifted lambda symbols.
func xaAirLStRootfn(st any) any {
	return alVecRef(alVecRef(st, 4), 24)
}

// Read the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`, or nil.
func xaAirLStFbip(st any) any {
	return alVecRef(alVecRef(st, 4), 25)
}

// Rebuild the hot 5-slot lowering state vector with a replacement cold state vector.
func xaAirLStWithCold(st any, ncold any) any {
	return []any{alVecRef(st, 0), alVecRef(st, 1), alVecRef(st, 2), alVecRef(st, 3), ncold}
}

// Reset per-function lowering state (blocks, counters, caps, mutables) while preserving module-wide data
// and lifted lambdas.
func xaAirLStResetFn(st any, fname any, arity any, retcnt any, used any, fnCaps any, retGuards any, selfTgt any, pguards any) any {
	c := alVecRef(st, 4)
	return []any{
		0,
		nil,
		nil,
		nil,
		[]any{
			fname,
			arity,
			retcnt,
			alVecRef(c, 3),
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			0,
			used,
			nil,
			0,
			nil,
			0,
			fnCaps,
			retGuards,
			alCons(selfTgt, pguards),
			alVecRef(c, 16),
			alVecRef(c, 17),
			alVecRef(c, 18),
			alVecRef(c, 19),
			alVecRef(c, 20),
			nil,
			map[any]any{},
			0,
			alVecRef(c, 24),
			nil,
			nil,
		},
	}
}

// Replace the currently open basic block header and instruction list in the lowering state.
func xaAirLStSetBlk(st any, bname any, bparams any, binsts any, battrs any) any {
	hdr := func() any { if ((bname == nil) && (bparams == nil) && (battrs == nil)) { return nil }; return []any{bname, bparams, battrs} }()
	return []any{alVecRef(st, 0), binsts, hdr, alVecRef(st, 3), alVecRef(st, 4)}
}

// Prepend a closed raw block to the function's finished block list and clear the open block.
func xaAirLStAddFblk(st any, fblk any) any {
	return []any{alVecRef(st, 0), nil, nil, alCons(fblk, alVecRef(st, 3)), alVecRef(st, 4)}
}

// Update both the next SSA value counter and the reserved-names map.
func xaAirLStSetVid(st any, vid any, used any) any {
	c := alVecRef(st, 4)
	return []any{
		vid,
		alVecRef(st, 1),
		alVecRef(st, 2),
		alVecRef(st, 3),
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			alVecRef(c, 3),
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			alVecRef(c, 7),
			used,
			alVecRef(c, 9),
			alVecRef(c, 10),
			alVecRef(c, 11),
			alVecRef(c, 12),
			alVecRef(c, 13),
			alVecRef(c, 14),
			alVecRef(c, 15),
			alVecRef(c, 16),
			alVecRef(c, 17),
			alVecRef(c, 18),
			alVecRef(c, 19),
			alVecRef(c, 20),
			alVecRef(c, 21),
			alVecRef(c, 22),
			alVecRef(c, 23),
			alVecRef(c, 24),
			alVecRef(c, 25),
			alVecRef(c, 26),
		},
	}
}

// Advance the hot SSA value counter without reallocating the cold state vector.
func xaAirLStSetVidOnly(st any, vid any) any {
	return []any{vid, alVecRef(st, 1), alVecRef(st, 2), alVecRef(st, 3), alVecRef(st, 4)}
}

// Atomically advance the SSA value counter and prepend an emitted instruction to the open block.
func xaAirLStSetVidInst(st any, vid any, ins any) any {
	return []any{
		vid,
		alCons(xaAirLDbgIns(st, ins), alVecRef(st, 1)),
		alVecRef(st, 2),
		alVecRef(st, 3),
		alVecRef(st, 4),
	}
}

// Prepend an instruction onto the currently open basic block's reversed instruction list.
func xaAirLStPushInst(st any, ins any) any {
	return []any{
		alVecRef(st, 0),
		alCons(xaAirLDbgIns(st, ins), alVecRef(st, 1)),
		alVecRef(st, 2),
		alVecRef(st, 3),
		alVecRef(st, 4),
	}
}

// The `-g` debug slot (`#(current-src keymap)`), nil in an ordinary build.
func xaAirLStDbg(st any) any {
	return alVecRef(alVecRef(st, 4), 26)
}

// Replace the `-g` debug slot.
func xaAirLStSetDbg(st any, d any) any {
	return xaAirLStWithCold(st, vecSet(alVecRef(st, 4), 26, d))
}

// Instruction `ins` stamped with the current `-g` source position (`ins` itself in an ordinary build).
func xaAirLDbgIns(st any, ins any) any {
	d := alVecRef(alVecRef(st, 4), 26)
	if (d == nil) {
		return ins
	} else {
		return xaDwsLStamp(ins, d)
	}
}

// Update the next basic-block ID counter in the cold lowering state.
func xaAirLStSetBid(st any, bid any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(st, vecSet(c, 7, bid))
}

// Update the module interned-data lookup table, reversed entry list, and next data ID counter.
func xaAirLStSetData(st any, dataTbl any, dataRev any, dataId any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			alVecRef(c, 3),
			dataTbl,
			dataRev,
			dataId,
			alVecRef(c, 7),
			alVecRef(c, 8),
			alVecRef(c, 9),
			alVecRef(c, 10),
			alVecRef(c, 11),
			alVecRef(c, 12),
			alVecRef(c, 13),
			alVecRef(c, 14),
			alVecRef(c, 15),
			alVecRef(c, 16),
			alVecRef(c, 17),
			alVecRef(c, 18),
			alVecRef(c, 19),
			alVecRef(c, 20),
			alVecRef(c, 21),
			alVecRef(c, 22),
			alVecRef(c, 23),
			alVecRef(c, 24),
			alVecRef(c, 25),
			alVecRef(c, 26),
		},
	)
}

// Mark the current function as having a self-tail-call back-edge so its target block gets `loop-header`.
func xaAirLStSetLoophdr(st any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(st, vecSet(c, 9, true))
}

// Update the active `with-arena` nesting depth in the lowering state.
func xaAirLStSetAdepth(st any, ad any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(st, vecSet(c, 10, ad))
}

// Replace the active lexical `catch-return` handler stack in the lowering state.
func xaAirLStSetCstack(st any, cs any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(st, vecSet(c, 11, cs))
}

// Bitwise-OR a required capability bitmask into the current function's observed capability set.
func xaAirLStAddCap(st any, capBit any) any {
	c := alVecRef(st, 4)
	if ((alVecRef(c, 12) & capBit) == capBit) {
		return st
	} else {
		return xaAirLStWithCold(st, vecSet(c, 12, (alVecRef(c, 12) | capBit)))
	}
}

// Configure per-function lowering options: immutable module-wide pure-closure mode, entry-function flag, `setq` set,
// and root function name.
func xaAirLStSetOpts(st any, pureCloP any, isMainP any, setqNames any, rootFn any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			alVecRef(c, 3),
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			alVecRef(c, 7),
			alVecRef(c, 8),
			alVecRef(c, 9),
			alVecRef(c, 10),
			alVecRef(c, 11),
			alVecRef(c, 12),
			alVecRef(c, 13),
			alVecRef(c, 14),
			alVecRef(c, 15),
			pureCloP,
			isMainP,
			alVecRef(c, 18),
			alVecRef(c, 19),
			setqNames,
			alVecRef(c, 21),
			alVecRef(c, 22),
			alVecRef(c, 23),
			rootFn,
			alVecRef(c, 25),
			alVecRef(c, 26),
		},
	)
}

// Set the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`.
func xaAirLStSetFbip(st any, fbipVars any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(st, vecSet(c, 25, fbipVars))
}

// Update the SSA mutable-variable threading state (key order, key-to-SSA map, and key counter).
func xaAirLStSetMut(st any, mutKeys any, mutVals any, mutId any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			alVecRef(c, 3),
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			alVecRef(c, 7),
			alVecRef(c, 8),
			alVecRef(c, 9),
			alVecRef(c, 10),
			alVecRef(c, 11),
			alVecRef(c, 12),
			alVecRef(c, 13),
			alVecRef(c, 14),
			alVecRef(c, 15),
			alVecRef(c, 16),
			alVecRef(c, 17),
			alVecRef(c, 18),
			alVecRef(c, 19),
			alVecRef(c, 20),
			mutKeys,
			mutVals,
			mutId,
			alVecRef(c, 24),
			alVecRef(c, 25),
			alVecRef(c, 26),
		},
	)
}

// Update module-wide function signatures, lambda counter, and lifted lambda list.
func xaAirLStSetLam(st any, fnSigs any, lamId any, liftedFns any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			fnSigs,
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			alVecRef(c, 7),
			alVecRef(c, 8),
			alVecRef(c, 9),
			alVecRef(c, 10),
			alVecRef(c, 11),
			alVecRef(c, 12),
			alVecRef(c, 13),
			alVecRef(c, 14),
			alVecRef(c, 15),
			alVecRef(c, 16),
			alVecRef(c, 17),
			lamId,
			liftedFns,
			alVecRef(c, 20),
			alVecRef(c, 21),
			alVecRef(c, 22),
			alVecRef(c, 23),
			alVecRef(c, 24),
			alVecRef(c, 25),
			alVecRef(c, 26),
		},
	)
}

// Construct a fresh per-function lowering state for a lifted `lambda` while sharing module data and
// lambda counters.
func xaAirLStMkLam(st any, lamName any, arity any, retcnt any, fnSigs0 any, rguards any, selfTgt any, pguards any, nlamId any, sq any, root0 any, used0 any) any {
	c := alVecRef(st, 4)
	return []any{
		0,
		nil,
		nil,
		nil,
		[]any{
			lamName,
			arity,
			retcnt,
			fnSigs0,
			alVecRef(c, 4),
			alVecRef(c, 5),
			alVecRef(c, 6),
			0,
			used0,
			nil,
			0,
			nil,
			0,
			alVecRef(c, 13),
			rguards,
			alCons(selfTgt, pguards),
			alVecRef(c, 16),
			nil,
			nlamId,
			alVecRef(c, 19),
			sq,
			nil,
			map[any]any{},
			0,
			root0,
			nil,
			alVecRef(c, 26),
		},
	}
}

// Restore the enclosing function's lowering state after compiling a lambda, merging back data,
// signatures, and lifted lambdas.
func xaAirLStRestoreLam(st any, stEnd any, fnSigs1 any, nlifted any) any {
	c := alVecRef(st, 4)
	return xaAirLStWithCold(
		st,
		[]any{
			alVecRef(c, 0),
			alVecRef(c, 1),
			alVecRef(c, 2),
			fnSigs1,
			xaAirLStDatatbl(stEnd),
			xaAirLStDatarev(stEnd),
			xaAirLStDataid(stEnd),
			alVecRef(c, 7),
			alVecRef(c, 8),
			alVecRef(c, 9),
			alVecRef(c, 10),
			alVecRef(c, 11),
			alVecRef(c, 12),
			alVecRef(c, 13),
			alVecRef(c, 14),
			alVecRef(c, 15),
			alVecRef(c, 16),
			alVecRef(c, 17),
			xaAirLStLamid(stEnd),
			nlifted,
			alVecRef(c, 20),
			alVecRef(c, 21),
			alVecRef(c, 22),
			alVecRef(c, 23),
			alVecRef(c, 24),
			alVecRef(c, 25),
			alVecRef(c, 26),
		},
	)
}

// Zero-allocation decimal string for SSA indices 64..127 (binary dispatch into static RO-data).
// local
func xaAirLNumStrHi(vid int64) string {
	if (vid < 96) {
		if (vid < 80) {
			if (vid < 72) {
				__xar_case_k := vid
				switch __xar_case_k {
				case 64:
					return "64"
				case 65:
					return "65"
				case 66:
					return "66"
				case 67:
					return "67"
				case 68:
					return "68"
				case 69:
					return "69"
				case 70:
					return "70"
				default:
					return "71"
				}
			} else {
				__xar_case_k := vid
				switch __xar_case_k {
				case 72:
					return "72"
				case 73:
					return "73"
				case 74:
					return "74"
				case 75:
					return "75"
				case 76:
					return "76"
				case 77:
					return "77"
				case 78:
					return "78"
				default:
					return "79"
				}
			}
		} else if (vid < 88) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 80:
				return "80"
			case 81:
				return "81"
			case 82:
				return "82"
			case 83:
				return "83"
			case 84:
				return "84"
			case 85:
				return "85"
			case 86:
				return "86"
			default:
				return "87"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 88:
				return "88"
			case 89:
				return "89"
			case 90:
				return "90"
			case 91:
				return "91"
			case 92:
				return "92"
			case 93:
				return "93"
			case 94:
				return "94"
			default:
				return "95"
			}
		}
	} else if (vid < 112) {
		if (vid < 104) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 96:
				return "96"
			case 97:
				return "97"
			case 98:
				return "98"
			case 99:
				return "99"
			case 100:
				return "100"
			case 101:
				return "101"
			case 102:
				return "102"
			default:
				return "103"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 104:
				return "104"
			case 105:
				return "105"
			case 106:
				return "106"
			case 107:
				return "107"
			case 108:
				return "108"
			case 109:
				return "109"
			case 110:
				return "110"
			default:
				return "111"
			}
		}
	} else if (vid < 120) {
		__xar_case_k := vid
		switch __xar_case_k {
		case 112:
			return "112"
		case 113:
			return "113"
		case 114:
			return "114"
		case 115:
			return "115"
		case 116:
			return "116"
		case 117:
			return "117"
		case 118:
			return "118"
		default:
			return "119"
		}
	} else {
		__xar_case_k := vid
		switch __xar_case_k {
		case 120:
			return "120"
		case 121:
			return "121"
		case 122:
			return "122"
		case 123:
			return "123"
		case 124:
			return "124"
		case 125:
			return "125"
		case 126:
			return "126"
		default:
			return "127"
		}
	}
}

// Zero-allocation decimal string for small SSA indices 0..127 (binary dispatch into static RO-data), else `number-to-string`.
// local
func xaAirLNumStr(vid int64) string {
	if ((vid < 0) || (vid >= 128)) {
		return alStr(vid)
	} else if (vid >= 64) {
		return xaAirLNumStrHi(vid)
	} else if (vid < 32) {
		if (vid < 16) {
			if (vid < 8) {
				__xar_case_k := vid
				switch __xar_case_k {
				case 0:
					return "0"
				case 1:
					return "1"
				case 2:
					return "2"
				case 3:
					return "3"
				case 4:
					return "4"
				case 5:
					return "5"
				case 6:
					return "6"
				default:
					return "7"
				}
			} else {
				__xar_case_k := vid
				switch __xar_case_k {
				case 8:
					return "8"
				case 9:
					return "9"
				case 10:
					return "10"
				case 11:
					return "11"
				case 12:
					return "12"
				case 13:
					return "13"
				case 14:
					return "14"
				default:
					return "15"
				}
			}
		} else if (vid < 24) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 16:
				return "16"
			case 17:
				return "17"
			case 18:
				return "18"
			case 19:
				return "19"
			case 20:
				return "20"
			case 21:
				return "21"
			case 22:
				return "22"
			default:
				return "23"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 24:
				return "24"
			case 25:
				return "25"
			case 26:
				return "26"
			case 27:
				return "27"
			case 28:
				return "28"
			case 29:
				return "29"
			case 30:
				return "30"
			default:
				return "31"
			}
		}
	} else if (vid < 48) {
		if (vid < 40) {
			__xar_case_k := vid
			switch __xar_case_k {
			case 32:
				return "32"
			case 33:
				return "33"
			case 34:
				return "34"
			case 35:
				return "35"
			case 36:
				return "36"
			case 37:
				return "37"
			case 38:
				return "38"
			default:
				return "39"
			}
		} else {
			__xar_case_k := vid
			switch __xar_case_k {
			case 40:
				return "40"
			case 41:
				return "41"
			case 42:
				return "42"
			case 43:
				return "43"
			case 44:
				return "44"
			case 45:
				return "45"
			case 46:
				return "46"
			default:
				return "47"
			}
		}
	} else if (vid < 56) {
		__xar_case_k := vid
		switch __xar_case_k {
		case 48:
			return "48"
		case 49:
			return "49"
		case 50:
			return "50"
		case 51:
			return "51"
		case 52:
			return "52"
		case 53:
			return "53"
		case 54:
			return "54"
		default:
			return "55"
		}
	} else {
		__xar_case_k := vid
		switch __xar_case_k {
		case 56:
			return "56"
		case 57:
			return "57"
		case 58:
			return "58"
		case 59:
			return "59"
		case 60:
			return "60"
		case 61:
			return "61"
		case 62:
			return "62"
		default:
			return "63"
		}
	}
}

// Scan forward from the value counter until finding a prefixed SSA name absent from the reserved set.
func xaAirLFreshValLoop(pfx any, vid any, used any) any {
	cand := alCat(pfx, xaAirLNumStr(vid))
	if ((used == nil) || (alHas(used, cand) == nil)) {
		return alCons(cand, alWrap((vid + 1)))
	} else {
		return xaAirLFreshValLoop(pfx, alWrap((vid + 1)), used)
	}
}

// Allocate a single fresh SSA variable name and advance the lowering state's value counter.
func xaAirLFreshVal(pfx any, st any) any {
	r := xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st))
	return alCons(alHead(r), xaAirLStSetVidOnly(st, alTail(r)))
}

// Allocate a sequence of fresh SSA variable names for multi-value destinations or block parameters.
func xaAirLFreshValsLoop(pfx any, n any, st any, acc any) any {
	if (n <= 0) {
		return alCons(reverse(acc), st)
	} else {
		vr := xaAirLFreshVal(pfx, st)
		return xaAirLFreshValsLoop(pfx, alWrap((n - 1)), alTail(vr), alCons(alHead(vr), acc))
	}
}

// Allocate a fresh basic-block label and advance the lowering state's block counter.
func xaAirLFreshBlk(pfx any, st any) any {
	bid := xaAirLStBid(st)
	nm := alCat(pfx, alStr(bid))
	st1 := xaAirLStSetBid(st, alWrap((bid + 1)))
	return alCons(nm, st1)
}

// Deduplicate a constant payload into module data, returning an existing label on hit or allocating a new entry.
func xaAirLInternData(pfx any, kind any, key any, payload any, st any) any {
	tbl := xaAirLStDatatbl(st)
	lbl0 := alGet(tbl, key)
	if (!(lbl0 == nil)) {
		return alCons(lbl0, st)
	} else {
		did := xaAirLStDataid(st)
		lbl := alCat(pfx, alStr(did))
		ntbl := alPut(tbl, key, lbl)
		ndata := alCons([]any{lbl, kind, payload}, xaAirLStDatarev(st))
		st1 := xaAirLStSetData(st, ntbl, ndata, alWrap((did + 1)))
		return alCons(lbl, st1)
	}
}

// Push vector elements `i..n-1` onto the bounded-size traversal stack `stk` tail-recursively.
func xaAirLSmallVecPush(v any, i any, n any, stk any) any {
	if (i >= n) {
		return stk
	} else {
		return xaAirLSmallVecPush(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), stk))
	}
}

// Tail-recursively check whether an S-expression datum (pairs and vectors) contains at most `rem` nodes.
func xaAirLSmallSexpP(cur any, stk any, rem any) any {
	if (rem <= 0) {
		return nil
	} else if pairp(cur) {
		return xaAirLSmallSexpP(alHead(cur), alCons(alTail(cur), stk), alWrap((rem - 1)))
	} else if vecp(cur) {
		n := alLen(cur)
		if (n >= rem) {
			return nil
		} else if (n == 0) {
			if (stk == nil) {
				return true
			} else {
				return xaAirLSmallSexpP(alHead(stk), alTail(stk), alWrap((rem - 1)))
			}
		} else {
			return xaAirLSmallSexpP(alVecRef(cur, 0), xaAirLSmallVecPush(cur, 1, n, stk), alWrap((rem - 1)))
		}
	} else if (stk == nil) {
		return true
	} else {
		return xaAirLSmallSexpP(alHead(stk), alTail(stk), alWrap((rem - 1)))
	}
}

// Encode a capability bitmask into AIR `cap` or `caps` instruction attributes (collapsing mask 6 to `fs`).
func xaAirLCapsAttrs(mask any) any {
	if (mask == 0) {
		return nil
	} else if (mask == 6) {
		return []any{[]any{"cap", "fs"}}
	} else {
		names := xaAirCapNames(mask)
		if (pairp(names) && (alTail(names) == nil)) {
			return []any{[]any{"cap", alHead(names)}}
		} else {
			return []any{[]any{"caps", mask}}
		}
	}
}

// Open a new basic block with empty instructions, explicit parameters, and attributes.
func xaAirLOpenBlk(bname any, bparams any, battrs any, st any) any {
	return xaAirLStSetBlk(st, bname, bparams, nil, battrs)
}

// Append a constructed AIR instruction to the currently open basic block.
func xaAirLEmitInst(ins any, st any) any {
	return xaAirLStPushInst(st, ins)
}

// Finalize the open basic block with a terminator, reversing its instructions into program order.
func xaAirLCloseBlk(term any, st any) any {
	d := xaAirLStDbg(st)
	fblk := []any{
		xaAirLStBname(st),
		xaAirLStBparams(st),
		reverse(xaAirLStBinsts(st)),
		func() any { if (d == nil) { return term }; return xaDwsLStampTerm(term, d) }(),
		xaAirLStBattrs(st),
	}
	return xaAirLStAddFblk(st, fblk)
}

// Emit a single-result AIR instruction with a fresh SSA destination and no attributes.
func xaAirLEmit1(pfx any, ty any, op any, args any, st any) any {
	vr := xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st))
	vn := alHead(vr)
	ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, nil, nil, nil)
	return alCons(vn, xaAirLStSetVidInst(st, alTail(vr), ins))
}

// Emit a single-result AIR instruction with a fresh SSA destination and explicit attributes.
func xaAirLEmit1Attrs(pfx any, ty any, op any, args any, attrs any, st any) any {
	vr := xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st))
	vn := alHead(vr)
	ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, nil, nil, attrs)
	return alCons(vn, xaAirLStSetVidInst(st, alTail(vr), ins))
}

// Like xa-air-l-emit1, attaching `facts` to the single destination (e.g. a callee's enforced return kind).
func xaAirLEmit1Facts(pfx any, ty any, op any, args any, facts any, st any) any {
	vr := xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st))
	vn := alHead(vr)
	ins := xaAirMkInst([]any{[]any{vn, ty}}, op, args, facts, nil, nil)
	return alCons(vn, xaAirLStSetVidInst(st, alTail(vr), ins))
}

// Convert SSA variable names into `(name "val")` instruction destination descriptors.
func xaAirLMkDstSpecs(vns any, acc any) any {
	if (vns == nil) {
		return reverse(acc)
	} else {
		return xaAirLMkDstSpecs(alTail(vns), alCons([]any{alHead(vns), "val"}, acc))
	}
}

// Emit a multi-value AIR instruction producing multiple fresh `val` SSA destinations.
func xaAirLEmitMv(pfx any, n any, op any, args any, attrs any, st any) any {
	vr := xaAirLFreshValsLoop(pfx, n, st, nil)
	vns := alHead(vr)
	st1 := alTail(vr)
	dsts := xaAirLMkDstSpecs(vns, nil)
	ins := xaAirMkInst(dsts, op, args, nil, nil, attrs)
	return alCons(vns, xaAirLEmitInst(ins, st1))
}

// Emit a zero-result side-effecting AIR instruction (e.g. region enter/exit or store).
func xaAirLEmit0(op any, args any, st any) any {
	return xaAirLEmitInst(xaAirMkInst(nil, op, args, nil, nil, nil), st)
}

// Intern a string literal in module data and emit an `h.const` referencing its label with `(kind string)` fact and
// `(attr slen N)`, its byte length, which constant-table bounds-check folding (xa-air-opt-kb-fn) reads.
func xaAirLEmitStrConst(s any, st any) any {
	dr := xaAirLInternData("str_", "string", alCat("S:", s), s, st)
	vr := xaAirLFreshValLoop("v", xaAirLStVid(alTail(dr)), xaAirLStUsed(alTail(dr)))
	ins := xaAirMkInst(
		[]any{[]any{alHead(vr), "val"}},
		"h.const",
		[]any{[]any{alSym("imm-data"), alHead(dr)}},
		[]any{[]any{"kind", "string"}},
		nil,
		[]any{[]any{"slen", alLen(s)}},
	)
	return alCons(alHead(vr), xaAirLStSetVidInst(alTail(dr), alTail(vr), ins))
}

// Emit an `h.const` producing the immediate `nil` value.
func xaAirLEmitNil(st any) any {
	return xaAirLEmit1("v", "val", "h.const", []any{[]any{alSym("imm-nil")}}, st)
}

// Emit an `h.const` producing the immediate `t` value.
func xaAirLEmitT(st any) any {
	return xaAirLEmit1("v", "val", "h.const", []any{[]any{alSym("imm-t")}}, st)
}

// Emit an immediate `h.const` for 61-bit fixnums, or intern wider integers as `bigint` module data.
func xaAirLEmitInt(n any, st any) any {
	if alTruthy(xaAirLFixnumFits(n)) {
		r := xaAirLEmit1("v", "val", "h.const", []any{[]any{alSym("imm-i"), n}}, st)
		return alCons(alHead(r), xaVlinSvPutCi(alHead(r), n, alTail(r)))
	} else {
		dr := xaAirLInternData("bi_", "bigint", alCat("B:", alStr(n)), n, st)
		return xaAirLEmit1Facts(
			"v",
			"val",
			"h.const",
			[]any{[]any{alSym("imm-data"), alHead(dr)}},
			[]any{[]any{"kind", "bigint"}},
			alTail(dr),
		)
	}
}

// Intern an `f64` constant in module data and emit an `h.const` referencing its label. No `(kind f64)` fact is
// attached: a speculative fixed-offset load inside a branch the optimizer has not yet proven dead would then be
// bounds-checked against the `f64` header window and rejected by `xa-air-verify-mod`.
func xaAirLEmitF64(f any, st any) any {
	dr := xaAirLInternData("f64_", "f64", alCat("F:", alStr(f)), f, st)
	return xaAirLEmit1("v", "val", "h.const", []any{[]any{alSym("imm-data"), alHead(dr)}}, alTail(dr))
}

// True when element x is a list headed by the reader's `__xa_vec_lit` vector-literal marker.
func xaAirLVecLitHeadP(x any) bool {
	return (pairp(x) && symbolp(alHead(x)) && alTruthy(xaAirLSymEq(alHead(x), "__xa_vec_lit")))
}

// Push every car of list spine x, then a non-nil improper tail (or embedded `__xa_vec_lit` tail), onto the element worklist.
func xaAirLMlSpinePush(x any, work any) any {
	if alTruthy(xaAirLVecLitHeadP(x)) {
		return alCons(x, work)
	} else if pairp(x) {
		return xaAirLMlSpinePush(alTail(x), alCons(alHead(x), work))
	} else if (x == nil) {
		return work
	} else {
		return alCons(x, work)
	}
}

// Push the elements of vector v from index i onto acc (the result is the element list reversed).
func xaAirLMlVecRev(v any, i int64, acc any) any {
	if (i >= alLen(v)) {
		return acc
	} else {
		return xaAirLMlVecRev(v, alWrap((i + 1)), alCons(alVecRef(v, i), acc))
	}
}

// Scan a worklist of element-position values for a `(__xa_vec_lit ...)` form inside pairs or vectors.
func xaAirLHasVecLitLoop(work any) bool {
	if (work == nil) {
		return nil
	} else {
		x := alHead(work)
		if alTruthy(xaAirLVecLitHeadP(x)) {
			return true
		} else if pairp(x) {
			return xaAirLHasVecLitLoop(xaAirLMlSpinePush(x, alTail(work)))
		} else if vecp(x) {
			return xaAirLHasVecLitLoop(xaAirLMlVecRev(x, 0, alTail(work)))
		} else {
			return xaAirLHasVecLitLoop(alTail(work))
		}
	}
}

// Turn reversed elements into `(v e)` conversion items in source order ahead of work.
func xaAirLMlPushRev(rev any, work any) any {
	if (rev == nil) {
		return work
	} else {
		return xaAirLMlPushRev(alTail(rev), alCons([]any{alSym("v"), alHead(rev)}, work))
	}
}

// Pop n converted values from vals onto acc (restoring source order); returns (acc . remaining-vals).
func xaAirLMlPop(n int64, vals any, acc any) any {
	if (n <= 0) {
		return alCons(acc, vals)
	} else {
		return xaAirLMlPop(alWrap((n - 1)), alTail(vals), alCons(alHead(vals), acc))
	}
}

// Walk list spine x collecting its cars reversed and their count (stopping before embedded proper `__xa_vec_lit` tails); returns (rev-cars n tail).
func xaAirLMlSpine(x any, rev any, n int64) any {
	if (pairp(x) && (!((n > 0) && alTruthy(xaAirLVecLitHeadP(x)) && alTruthy(xaAirProperListP(x))))) {
		return xaAirLMlSpine(alTail(x), alCons(alHead(x), rev), alWrap((n + 1)))
	} else {
		return []any{rev, n, x}
	}
}

// Iterative post-order rebuild: `(v x)` converts an element, `(w n)` pops n values into a vector and
// `(l n tail?)` pops n cars (after the converted improper tail when tail? is set) into a list.
func xaAirLMlLoop(work any, vals any) any {
	if (work == nil) {
		return alHead(vals)
	} else {
		it := alHead(work)
		rest := alTail(work)
		tag := alHead(it)
		if alEq(tag, alSym("v")) {
			x := nth(1, it)
			if (alTruthy(xaAirLVecLitHeadP(x)) && alTruthy(xaAirProperListP(x))) {
				return xaAirLMlLoop(
					xaAirLMlPushRev(reverse(alTail(x)), alCons([]any{alSym("w"), xaListLen(alTail(x))}, rest)),
					vals,
				)
			} else if pairp(x) {
				sp := xaAirLMlSpine(x, nil, 0)
				tl := nth(2, sp)
				hasTl := (!(tl == nil))
				rev := func() any { if alTruthy(hasTl) { return alCons(tl, alHead(sp)) }; return alHead(sp) }()
				return xaAirLMlLoop(xaAirLMlPushRev(rev, alCons([]any{alSym("l"), nth(1, sp), hasTl}, rest)), vals)
			} else if vecp(x) {
				return xaAirLMlLoop(
					xaAirLMlPushRev(xaAirLMlVecRev(x, 0, nil), alCons([]any{alSym("w"), alLen(x)}, rest)),
					vals,
				)
			} else {
				return xaAirLMlLoop(rest, alCons(x, vals))
			}
		} else if alEq(tag, alSym("w")) {
			pr := xaAirLMlPop(nth(1, it), vals, nil)
			return xaAirLMlLoop(rest, alCons(xaAirListToVec(alHead(pr)), alTail(pr)))
		} else {
			hasTl := nth(2, it)
			tl := func() any { if alTruthy(hasTl) { return alHead(vals) }; return nil }()
			vals1 := func() any { if alTruthy(hasTl) { return alTail(vals) }; return vals }()
			pr := xaAirLMlPop(nth(1, it), vals1, tl)
			return xaAirLMlLoop(rest, alCons(alHead(pr), alTail(pr)))
		}
	}
}

// Materialize every nested `(__xa_vec_lit ...)` form of quoted or vector literal data into a real vector (improper
// pairs preserved) so module data, `--emit-air` text and alien-air-eval agree with native code; marker-free data is
// returned unchanged.
func xaAirLMaterializeVecLits(x any) any {
	if alTruthy(xaAirLHasVecLitLoop([]any{x})) {
		return xaAirLMlLoop([]any{[]any{alSym("v"), x}}, nil)
	} else {
		return x
	}
}

// Emit a quoted cons-list constant keyed by source datum identity `src` (distinct source literals never alias under
// `eq`, while copies sharing one source datum share its label). No `(kind pair)` fact is attached: speculative tag-5
// header reads (`rt_b_at`, `vecp`) inside a branch the optimizer has not yet proven dead would then be bounds-checked
// against the pair window `[-1..15]` and rejected by `xa-air-verify-mod`.
func xaAirLEmitPairDataSrc(src any, p0 any, st any) any {
	p := xaAirLMaterializeVecLits(p0)
	dr := xaAirLIdentData("pair_", "pair", src, p, st)
	return xaAirLEmit1("v", "val", "h.const", []any{[]any{alSym("imm-data"), alHead(dr)}}, alTail(dr))
}

// Emit a constant vector literal keyed by source datum identity `src` (distinct source literals never alias under
// `eq`, while copies sharing one source datum share its label) with `(kind vec)` fact.
func xaAirLEmitVecDataSrc(src any, v0 any, st any) any {
	v := xaAirLMaterializeVecLits(v0)
	dr := xaAirLIdentData("vec_", "vec", src, v, st)
	r := xaAirLEmit1Facts(
		"v",
		"val",
		"h.const",
		[]any{[]any{alSym("imm-data"), alHead(dr)}},
		[]any{[]any{"kind", "vec"}},
		alTail(dr),
	)
	return alCons(alHead(r), xaVlinSvPutVs(alHead(r), 104, alLen(v), alTail(r)))
}

// Emit a constant vector literal keyed by `v0`'s own object identity.
func xaAirLEmitVecData(v0 any, st any) any {
	return xaAirLEmitVecDataSrc(v0, v0, st)
}

// Emit an `h.const` producing an immediate symbol value.
func xaAirLEmitSym(s any, st any) any {
	return xaAirLEmit1("v", "val", "h.const", []any{[]any{alSym("imm-sym"), s}}, st)
}

// Materialize a `b1` condition into a boxed Lisp boolean (`t` or `nil`) using a branch diamond and join block.
func xaAirLB1ToVal(cvar any, st any) any {
	brt := xaAirLFreshBlk("bt_", st)
	bt := alHead(brt)
	brf := xaAirLFreshBlk("bf_", alTail(brt))
	bf := alHead(brf)
	brj := xaAirLFreshBlk("bj_", alTail(brf))
	bj := alHead(brj)
	vr := xaAirLFreshVal("b_", alTail(brj))
	rnm := alHead(vr)
	st1 := alTail(vr)
	term := xaAirMkTerm(
		"br",
		[]any{
			[]any{alSym("var"), cvar},
			[]any{alSym("blk-ref"), bt, nil},
			[]any{alSym("blk-ref"), bf, nil},
		},
		nil,
		nil,
	)
	st2 := xaAirLCloseBlk(term, st1)
	st3 := xaAirLOpenBlk(bt, nil, nil, st2)
	rt := xaAirLEmitT(st3)
	st4 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), bj, []any{[]any{alSym("var"), alHead(rt)}}}},
			nil,
			nil,
		),
		alTail(rt),
	)
	st5 := xaAirLOpenBlk(bf, nil, nil, st4)
	rf := xaAirLEmitNil(st5)
	__th_1 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), bj, []any{[]any{alSym("var"), alHead(rf)}}}},
			nil,
			nil,
		),
		alTail(rf),
	)
	__th_2 := xaAirLOpenBlk(bj, []any{[]any{rnm, "val", nil}}, nil, __th_1)
	return alCons(rnm, __th_2)
}

// Normalize a list of SSA values to a target arity by truncating or padding trailing slots with `nil`.
func xaAirLPadValsLoop(vns any, targetN any, st any, acc any) any {
	if (targetN <= 0) {
		return alCons(reverse(acc), st)
	} else if pairp(vns) {
		return xaAirLPadValsLoop(alTail(vns), alWrap((targetN - 1)), st, alCons(alHead(vns), acc))
	} else {
		nr := xaAirLEmitNil(st)
		return xaAirLPadValsLoop(nil, alWrap((targetN - 1)), alTail(nr), alCons(alHead(nr), acc))
	}
}

// Map a canonical lowercase type annotation name (e.g. `i64`, `str`, `fn`) to its AIR runtime guard kind.
func xaAirLGuardKindSym(s any) any {
	low := stringDowncase(s)
	if (alEqual(low, "i64") || alEqual(low, "fixnum") || alEqual(low, "fix")) {
		return "fix"
	} else if (alEqual(low, "int") || alEqual(low, "integer")) {
		return "int"
	} else if (alEqual(low, "num") || alEqual(low, "number")) {
		return "number"
	} else if (alEqual(low, "str") || alEqual(low, "string")) {
		return "string"
	} else if (alEqual(low, "sym") || alEqual(low, "symbol")) {
		return "symbol"
	} else if (alEqual(low, "vec") || alEqual(low, "vector")) {
		return "vec"
	} else if alEqual(low, "map") {
		return "map"
	} else if alEqual(low, "pair") {
		return "pair"
	} else if alEqual(low, "list") {
		return "list"
	} else if (alEqual(low, "f64") || alEqual(low, "float")) {
		return "f64"
	} else if alEqual(low, "pid") {
		return "pid"
	} else if alEqual(low, "slice") {
		return "slice"
	} else if alEqual(low, "strbuf") {
		return "strbuf"
	} else if (alEqual(low, "ext-bytes") || alEqual(low, "mut-bytes")) {
		return low
	} else if (alEqual(low, "closure") || alEqual(low, "fn") || alEqual(low, "function")) {
		return "closure"
	} else if (alEqual(low, "f64-vec") ||
		alEqual(low, "i64-vec") ||
		alEqual(low, "f32-vec") ||
		alEqual(low, "i32-vec") ||
		alEqual(low, "u8-vec") ||
		alEqual(low, "bigint") ||
		alEqual(low, "future") ||
		alEqual(low, "cell") ||
		alEqual(low, "hnode") ||
		alEqual(low, "raw-f64-struct") ||
		alEqual(low, "raw-i64-struct")) {
		return low
	} else {
		return nil
	}
}

// Extract an AIR guard kind from a parameter or return type annotation (stripping leading `!` and
// handling compound heads).
func xaAirLGuardKind(typ any) any {
	if symbolp(typ) {
		s := alStr(typ)
		if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
			return xaAirLGuardKindSym(alSub(s, 1, alLen(s)))
		} else {
			return xaAirLGuardKindSym(s)
		}
	} else if stringp(typ) {
		return xaAirLGuardKindSym(typ)
	} else if (pairp(typ) && alTruthy(xaAirProperListP(typ)) && symbolp(alHead(typ))) {
		hs := stringDowncase(alStr(alHead(typ)))
		if alEqual(hs, "pair") {
			return "pair"
		} else if alEqual(hs, "list") {
			return "list"
		} else if (alEqual(hs, "vec") || alEqual(hs, "vector") || alEqual(hs, "!vec")) {
			return "vec"
		} else if (alEqual(hs, "map") || alEqual(hs, "!map")) {
			return "map"
		} else if alEqual(hs, "future") {
			return "future"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether a parameter name can serve directly as an AIR SSA identifier without alpha-renaming.
func xaAirLValidSsaNmP(nm any) any {
	return (stringp(nm) &&
		(alLen(nm) > 0) &&
		(!(alEqual(nm, "t"))) &&
		(!(alEqual(nm, "nil"))) &&
		(!(xaAirValIdentStr(alSym(nm)) == nil)))
}

// Synthesize a collision-free `p_<raw>_<idx>` SSA identifier for a parameter whose source name is not
// valid in AIR.
func xaAirLFreshParamName(rawNm any, idx any, seen any) any {
	cand := xaCat4("p_", rawNm, "_", alStr(idx))
	if (alTruthy(xaAirLValidSsaNmP(cand)) && (xaSbHasP(cand, seen) == nil)) {
		return alCons(cand, alWrap((idx + 1)))
	} else {
		return xaAirLFreshParamName(rawNm, alWrap((idx + 1)), seen)
	}
}

// Extract an Alien source variable name from a symbol (allowing the empty symbol `||`).
func xaAirLVarSymStr(x any) any {
	if symbolp(x) {
		return alStr(x)
	} else {
		return nil
	}
}

// Parse a single untyped `x` or typed `(x Type)` parameter form into `(name . guard-kind)`.
func xaAirLParseParam(p any) any {
	if symbolp(p) {
		nm := xaAirLVarSymStr(p)
		if (nm == nil) {
			return xaAirErr("air-lower: invalid parameter name")
		} else {
			return xaAirOk(alCons(nm, nil))
		}
	} else if (pairp(p) && alTruthy(xaAirProperListP(p)) && (xaListLen(p) >= 2)) {
		nm := xaAirLVarSymStr(alHead(p))
		if (nm == nil) {
			return xaAirErr("air-lower: invalid typed parameter name")
		} else {
			return xaAirOk(alCons(nm, xaAirLGuardKind(nth(1, p))))
		}
	} else {
		return xaAirErr("air-lower: malformed parameter")
	}
}

// Validate parameter forms in order, rejecting malformed entries and duplicate names.
func xaAirLParseParamsCollect(ps any, seen any, rawsRev any) any {
	if (ps == nil) {
		return xaAirOk(alCons(reverse(rawsRev), seen))
	} else {
		pr := xaAirLParseParam(alHead(ps))
		if alTruthy(xaAirErrP(pr)) {
			return pr
		} else {
			nm := alHead(alTail(pr))
			gk := alTail(alTail(pr))
			if alTruthy(xaSbHasP(nm, seen)) {
				return xaAirErr(alCat("air-lower: duplicate parameter ", nm))
			} else {
				return xaAirLParseParamsCollect(alTail(ps), xaSbPut(nm, true, seen), alCons(alCons(nm, gk), rawsRev))
			}
		}
	}
}

// Assign valid AIR SSA identifiers to parsed parameters while preserving their guard kinds and raw source names.
func xaAirLFinalizeParamsLoop(raws any, seen any, idx any, pacc any, gacc any, rnacc any) any {
	if (raws == nil) {
		return []any{reverse(pacc), reverse(gacc), reverse(rnacc)}
	} else {
		it := alHead(raws)
		rawNm := alHead(it)
		gk := alTail(it)
		if alTruthy(xaAirLValidSsaNmP(rawNm)) {
			return xaAirLFinalizeParamsLoop(
				alTail(raws),
				seen,
				idx,
				alCons([]any{rawNm, "val", nil}, pacc),
				alCons(gk, gacc),
				alCons(rawNm, rnacc),
			)
		} else {
			fr := xaAirLFreshParamName(rawNm, idx, seen)
			ssaNm := alHead(fr)
			return xaAirLFinalizeParamsLoop(
				alTail(raws),
				xaSbPut(ssaNm, true, seen),
				alTail(fr),
				alCons([]any{ssaNm, "val", nil}, pacc),
				alCons(gk, gacc),
				alCons(rawNm, rnacc),
			)
		}
	}
}

// Parse a parameter list into `(ssa-params guard-kinds raw-names)` ready for entry block construction.
func xaAirLParseParamsFull(ps any) any {
	cr := xaAirLParseParamsCollect(ps, map[any]any{}, nil)
	if alTruthy(xaAirErrP(cr)) {
		return cr
	} else {
		raws := alHead(alTail(cr))
		seen := alTail(alTail(cr))
		return xaAirOk(xaAirLFinalizeParamsLoop(raws, seen, 0, nil, nil, nil))
	}
}

// Parse a parameter list and return only the `(ssa-params . guard-kinds)` projection.
func xaAirLParseParamsLoop(ps any, seen any, acc any, gacc any) any {
	fr := xaAirLParseParamsFull(ps)
	if alTruthy(xaAirErrP(fr)) {
		return fr
	} else {
		return xaAirOk(alCons(nth(0, alTail(fr)), nth(1, alTail(fr))))
	}
}

// Parse a single `!cap` symbol into its capability bitmask, rejecting removed `!pure` and unknown caps.
func xaAirLParseOneCap(sym any) any {
	if (!alTruthy(xaAirLBangSymP(sym))) {
		return xaAirErr(alCat("air-lower: invalid capability annotation ", alStr(sym)))
	} else {
		raw := alStr(sym)
		low := stringDowncase(alSub(raw, 1, alLen(raw)))
		bit := xaAirCapBit(low)
		if alEqual(low, "pure") {
			return xaAirErr("air-lower: !pure is removed; functions are pure by default")
		} else if (bit == 0) {
			return xaAirErr(alCat("air-lower: unknown capability ", raw))
		} else {
			return xaAirOk(bit)
		}
	}
}

// Combine a list of `!cap` capability symbols into a bitwise-OR capability mask.
func xaAirLParseCapList(xs any, mask any) any {
	if (xs == nil) {
		return xaAirOk(mask)
	} else {
		cr := xaAirLParseOneCap(alHead(xs))
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			return xaAirLParseCapList(alTail(xs), (mask | alTail(cr)))
		}
	}
}

// Parse either a single `!cap` annotation or a non-empty list of capability annotations into a bitmask.
func xaAirLParseCaps(c0 any) any {
	if symbolp(c0) {
		return xaAirLParseOneCap(c0)
	} else if (pairp(c0) && alTruthy(xaAirProperListP(c0))) {
		if (c0 == nil) {
			return xaAirErr("air-lower: empty capability list")
		} else {
			return xaAirLParseCapList(c0, 0)
		}
	} else {
		return xaAirErr("air-lower: malformed capability spec")
	}
}

// Drop leading `requires`, `ensures`, and `decreases` contract clauses before lowering a function body.
func xaAirLStripContracts(body any) any {
	if (pairp(body) && pairp(alTail(body))) {
		hn := xaAirLHeadName(alHead(body))
		if (alEqual(hn, "requires") || alEqual(hn, "ensures") || alEqual(hn, "decreases")) {
			return xaAirLStripContracts(alTail(body))
		} else {
			return body
		}
	} else {
		return body
	}
}

// Determine the declared return-value count from a return type (`(values ...)` arity or 1).
func xaAirLRetCountFromType(rawret any) any {
	if (pairp(rawret) &&
		alTruthy(xaAirProperListP(rawret)) &&
		alTruthy(xaAirLSymEq(alHead(rawret), "values"))) {
		return xaListLen(alTail(rawret))
	} else {
		return 1
	}
}

// Map a list of `(values ...)` return types to guard kinds, returning nil when none require runtime checks.
func xaAirLRetGuardsList(ts any, hasAny any, acc any) any {
	if (ts == nil) {
		if alTruthy(hasAny) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		gk := xaAirLGuardKind(alHead(ts))
		return xaAirLRetGuardsList(
			alTail(ts),
			alOr(hasAny, func() any { return (!(gk == nil)) }),
			alCons(gk, acc),
		)
	}
}

// Extract per-slot return guard kinds from a scalar or `(values ...)` return type annotation.
func xaAirLRetGuardsFromType(rawret any) any {
	if (pairp(rawret) &&
		alTruthy(xaAirProperListP(rawret)) &&
		alTruthy(xaAirLSymEq(alHead(rawret), "values"))) {
		return xaAirLRetGuardsList(alTail(rawret), nil, nil)
	} else {
		gk := xaAirLGuardKind(rawret)
		if (gk == nil) {
			return nil
		} else {
			return []any{gk}
		}
	}
}

// Parse a `let`/`let*` binding (`(x e)`, `((x T) e)`, or `(x !T e)`) into `(name rhs-expr)`.
func xaAirLLetBindName(b any) any {
	if (!pairp(b)) {
		return nil
	} else {
		b1 := alTail(b)
		if (!pairp(b1)) {
			return nil
		} else {
			b2 := alTail(b1)
			hd := alHead(b)
			if (b2 == nil) {
				if symbolp(hd) {
					return []any{alStr(hd), alHead(b1)}
				} else if (pairp(hd) && symbolp(alHead(hd)) && alTruthy(xaAirProperListP(alTail(hd)))) {
					return []any{alStr(alHead(hd)), alHead(b1)}
				} else {
					return nil
				}
			} else if (pairp(b2) && (alTail(b2) == nil) && symbolp(hd) && alTruthy(xaAirLBangSymP(alHead(b1)))) {
				return []any{alStr(hd), alHead(b2)}
			} else {
				return nil
			}
		}
	}
}

// Recognize special forms that are lowered structurally rather than called as ordinary functions or `->>` steps.
func xaAirLSpecialFormP(hn any) any {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "__xa_uniq") ||
		alEqual(hn, "__xa_while") ||
		alEqual(hn, "__xa_setq") ||
		alEqual(hn, "__xa_raw_f64_struct") ||
		alEqual(hn, "__xa_raw_f64_ref") ||
		alEqual(hn, "__xa_raw_i64_struct") ||
		alEqual(hn, "__xa_raw_i64_ref") ||
		alEqual(hn, "__xa_plain_vec_p") ||
		alEqual(hn, "__xa_raw_f64_struct_p") ||
		alEqual(hn, "__xa_raw_i64_struct_p") ||
		alEqual(hn, "__xa_lam_ret") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "values") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "def") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "export"))
}

// Push every expression in a list onto the return-count analysis worklist with the same mode and environment.
func xaAirLPushAllMode(exprs any, mode any, env any, inCatch any, stk any) any {
	if (exprs == nil) {
		return stk
	} else {
		return xaAirLPushAllMode(
			alTail(exprs),
			mode,
			env,
			inCatch,
			alCons([]any{mode, alHead(exprs), env, inCatch}, stk),
		)
	}
}

// Push a sequential body onto the return-count worklist, analyzing only the tail form in `mode` (and
// non-tail forms when inside `catch-return`).
func xaAirLPushSeqMode(exprs any, mode any, env any, inCatch any, stk any) any {
	if (exprs == nil) {
		return stk
	} else if (alTail(exprs) == nil) {
		return alCons([]any{mode, alHead(exprs), env, inCatch}, stk)
	} else if alTruthy(inCatch) {
		return xaAirLPushSeqMode(
			alTail(exprs),
			mode,
			env,
			inCatch,
			alCons([]any{alSym("scan-ret"), alHead(exprs), env, true}, stk),
		)
	} else {
		return xaAirLPushSeqMode(alTail(exprs), mode, env, inCatch, stk)
	}
}

// Add all names bound by a `let` binding list into a lexical shadowing set.
func xaAirLBindLetNames(bs any, env any) any {
	if (bs == nil) {
		return env
	} else {
		bn := xaAirLLetBindName(alHead(bs))
		if (bn == nil) {
			return xaAirLBindLetNames(alTail(bs), env)
		} else {
			return xaAirLBindLetNames(alTail(bs), xaSbPut(alHead(bn), true, env))
		}
	}
}

// Add a list of symbol names (e.g. `mv-let`/`bind` targets) into a lexical shadowing set.
func xaAirLBindSymNames(vs any, env any) any {
	if (vs == nil) {
		return env
	} else {
		nm := xaAirLVarSymStr(alHead(vs))
		if (nm == nil) {
			return xaAirLBindSymNames(alTail(vs), env)
		} else {
			return xaAirLBindSymNames(alTail(vs), xaSbPut(nm, true, env))
		}
	}
}

// Walk `let`/`let*` bindings for return-count inference, scanning RHS forms inside `catch-return` and
// updating sequential shadowing.
func xaAirLPushLetBinds(bs any, seqP any, modeRhs any, env any, inCatch any, stk any) any {
	if (bs == nil) {
		return alCons(env, stk)
	} else {
		bn := xaAirLLetBindName(alHead(bs))
		s1 := func() any { if (alTruthy(inCatch) && (!(bn == nil))) { return alCons([]any{alSym("scan-ret"), nth(1, bn), env, true}, stk) }; return stk }()
		nenv := func() any { if (alTruthy(seqP) && (!(bn == nil))) { return xaSbPut(alHead(bn), true, env) }; return env }()
		return xaAirLPushLetBinds(alTail(bs), seqP, modeRhs, nenv, inCatch, s1)
	}
}

// Push `cond` test and body expressions onto the return-count inference worklist.
func xaAirLPushCondClauses(cls any, mode any, env any, inCatch any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return xaAirLPushCondClauses(alTail(cls), mode, env, inCatch, stk)
		} else {
			tst := alHead(cl)
			cbdy := alTail(cl)
			if (cbdy == nil) {
				return xaAirLPushCondClauses(
					alTail(cls),
					mode,
					env,
					inCatch,
					alCons([]any{mode, tst, env, inCatch}, stk),
				)
			} else {
				__th_1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), tst, env, true}, stk) }; return stk }()
				__th_2 := xaAirLPushSeqMode(cbdy, mode, env, inCatch, __th_1)
				return xaAirLPushCondClauses(alTail(cls), mode, env, inCatch, __th_2)
			}
		}
	}
}

// Push `case` clause bodies onto the return-count worklist and track whether any clause has an empty body.
func xaAirLPushCaseClauses(cls any, mode any, env any, inCatch any, stk any, hasEmpty any) any {
	if (cls == nil) {
		return alCons(hasEmpty, stk)
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return xaAirLPushCaseClauses(alTail(cls), mode, env, inCatch, stk, hasEmpty)
		} else {
			cbdy := alTail(cl)
			if (cbdy == nil) {
				return xaAirLPushCaseClauses(alTail(cls), mode, env, inCatch, stk, true)
			} else {
				return xaAirLPushCaseClauses(
					alTail(cls),
					mode,
					env,
					inCatch,
					xaAirLPushSeqMode(cbdy, mode, env, inCatch, stk),
					hasEmpty,
				)
			}
		}
	}
}

// Inside `catch-return`, queue non-final `->>` step arguments for `return-val` scanning.
func xaAirLPushThreadNonlast(steps any, env any, stk any) any {
	if ((steps == nil) || (alTail(steps) == nil)) {
		return stk
	} else {
		s := alHead(steps)
		s1 := func() any { if (pairp(s) && alTruthy(xaAirProperListP(s))) { return xaAirLPushAllMode(alTail(s), alSym("scan-ret"), env, true, stk) }; return stk }()
		return xaAirLPushThreadNonlast(alTail(steps), env, s1)
	}
}

// A negative inferred count describes a function whose actual result arity
// follows its tail callee. Its AIR signature reserves up to eight value lanes.
func xaAirLRetcntCapacity(rc any) any {
	if (rc < 0) {
		return 8
	} else {
		return rc
	}
}

// Query either the scalar arities used during the module fixpoint or a read-only signature table view.
// The latter avoids projecting the whole module before inferring each lambda or return-val expression.
// local
func xaAirLRetcntGet(name any, arities any) any {
	if pairp(arities) {
		return nth(1, xaSbGetVal(name, alHead(arities)))
	} else {
		return xaSbGetVal(name, arities)
	}
}

// Test membership independently of the result count, preserving catch-return's unknown-callee rules.
// local
func xaAirLRetcntHasP(name any, arities any) any {
	return xaSbHasP(name, func() any { if pairp(arities) { return alHead(arities) }; return arities }())
}

// Look up the inferred return-value count of a call target, returning -1 for dynamic/higher-order callees.
func xaAirLInferCallRetcnt(hn any, env any, fnRetMap any) any {
	aliasP := alAnd((!(hn == nil)), func() any { return xaBiAliasP(hn) })
	name := func() any { if alTruthy(aliasP) { return xaBiName(hn) }; return hn }()
	lexicalP := alAnd(
		(!alTruthy(aliasP)),
		func() any {
			return alAnd((!(name == nil)), func() any { return xaSbHasP(name, env) })
		},
	)
	rc := func() any { if (alTruthy(aliasP) || alTruthy(lexicalP) || (name == nil)) { return nil }; return xaAirLRetcntGet(name, fnRetMap) }()
	if (!(rc == nil)) {
		return rc
	} else if ((!alTruthy(lexicalP)) && alEqual(name, "ffi-f64-dot-norm-ptr")) {
		return 2
	} else if ((name == nil) || alTruthy(lexicalP) || alEqual(name, "funcall") || alEqual(name, "apply")) {
		return -1
	} else {
		return 1
	}
}

// Infer the return-value count of a call with arguments, resolving unshadowed known-fn/builtin `funcall`/`apply` targets.
func xaAirLInferCallRetcntArgs(hn any, args any, env any, fnRetMap any) any {
	aliasP := alAnd((!(hn == nil)), func() any { return xaBiAliasP(hn) })
	name := func() any { if alTruthy(aliasP) { return xaBiName(hn) }; return hn }()
	lexicalP := alAnd(
		(!alTruthy(aliasP)),
		func() any {
			return alAnd((!(name == nil)), func() any { return xaSbHasP(name, env) })
		},
	)
	rc := func() any { if (alTruthy(aliasP) || alTruthy(lexicalP) || (name == nil)) { return nil }; return xaAirLRetcntGet(name, fnRetMap) }()
	if (!(rc == nil)) {
		return rc
	} else if ((!alTruthy(lexicalP)) && alEqual(name, "ffi-f64-dot-norm-ptr")) {
		return 2
	} else if ((!alTruthy(lexicalP)) && (alEqual(name, "funcall") || alEqual(name, "apply"))) {
		if (pairp(args) &&
			symbolp(alHead(args)) &&
			(!(alHead(args) == nil)) &&
			(!(alEq(alHead(args), true)))) {
			tnm := alStr(alHead(args))
			tAlias := xaBiAliasP(tnm)
			tBase := func() any { if alTruthy(tAlias) { return xaBiName(tnm) }; return tnm }()
			if (alEqual(tBase, "funcall") || alEqual(tBase, "apply")) {
				return -1
			} else if ((!alTruthy(tAlias)) && alTruthy(xaSbHasP(tBase, env))) {
				return -1
			} else if ((!alTruthy(tAlias)) && alTruthy(xaAirLRetcntHasP(tBase, fnRetMap))) {
				return xaAirLRetcntGet(tBase, fnRetMap)
			} else if alEqual(tBase, "ffi-f64-dot-norm-ptr") {
				return 2
			} else if alTruthy(xaAirLBuiltinSymP(tBase)) {
				return 1
			} else {
				return -1
			}
		} else {
			return -1
		}
	} else if ((name == nil) || alTruthy(lexicalP)) {
		return -1
	} else {
		return 1
	}
}

// Threaded pipeline arity handling for the return count worklist, resolving the final step call in tail position.
// local
func xaAirLInferRetcntThread(mode any, args any, env any, inCatch any, rem any, fnRetMap any, hasMv any, maxCnt any) any {
	if (args == nil) {
		return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
	} else {
		init := alHead(args)
		steps := alTail(args)
		if (steps == nil) {
			return xaAirLInferRetcntLoop(alCons([]any{mode, init, env, inCatch}, rem), fnRetMap, hasMv, maxCnt)
		} else {
			s1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), init, env, true}, rem) }; return rem }()
			s2 := func() any { if alTruthy(inCatch) { return xaAirLPushThreadNonlast(steps, env, s1) }; return s1 }()
			ls := alHead(reverse(steps))
			s3 := func() any { if (alTruthy(inCatch) && pairp(ls) && alTruthy(xaAirProperListP(ls))) { return xaAirLPushAllMode(alTail(ls), alSym("scan-ret"), env, true, s2) }; return s2 }()
			lhn := func() any {
				if symbolp(ls) {
					return alStr(ls)
				} else if (pairp(ls) && alTruthy(xaAirProperListP(ls)) && symbolp(alHead(ls))) {
					return alStr(alHead(ls))
				} else {
					return nil
				}
			}()
			if (!(alEq(mode, alSym("tail")))) {
				return xaAirLInferRetcntLoop(s3, fnRetMap, hasMv, maxCnt)
			} else {
				rc := xaAirLInferCallRetcnt(lhn, env, fnRetMap)
				if (rc < 0) {
					return -1
				} else if (rc == 1) {
					return xaAirLInferRetcntLoop(
						s3,
						fnRetMap,
						hasMv,
						func() any { if (maxCnt < 1) { return 1 }; return maxCnt }(),
					)
				} else {
					return xaAirLInferRetcntLoop(
						s3,
						fnRetMap,
						true,
						func() any { if (rc > maxCnt) { return rc }; return maxCnt }(),
					)
				}
			}
		}
	}
}

// Default call arity handling for the return count worklist, applying catch and tail rules to the resolved call.
// local
func xaAirLInferRetcntCall(mode any, args any, env any, inCatch any, hn any, rem any, fnRetMap any, hasMv any, maxCnt any) any {
	s1 := func() any { if alTruthy(inCatch) { return xaAirLPushAllMode(args, alSym("scan-ret"), env, true, rem) }; return rem }()
	rc := xaAirLInferCallRetcntArgs(hn, args, env, fnRetMap)
	bn := func() any { if alTruthy(xaBiAliasP(hn)) { return xaBiName(hn) }; return hn }()
	if (alTruthy(inCatch) &&
		((rc < 0) ||
			alTruthy(xaAirLRetcntHasP(hn, fnRetMap)) ||
			alEqual(bn, "funcall") ||
			alEqual(bn, "apply"))) {
		return -1
	} else if (!(alEq(mode, alSym("tail")))) {
		return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, maxCnt)
	} else if (rc < 0) {
		return -1
	} else if (rc == 1) {
		return xaAirLInferRetcntLoop(
			s1,
			fnRetMap,
			hasMv,
			func() any { if (maxCnt < 1) { return 1 }; return maxCnt }(),
		)
	} else {
		return xaAirLInferRetcntLoop(
			s1,
			fnRetMap,
			true,
			func() any { if (rc > maxCnt) { return rc }; return maxCnt }(),
		)
	}
}

// Worklist-driven analyzer inferring a function body's return arity (1, N, or -1 for callee-forwarded
// dynamic arity).
func xaAirLInferRetcntLoop(stk any, fnRetMap any, hasMv any, maxCnt any) any {
	if (stk == nil) {
		if alTruthy(hasMv) {
			return maxCnt
		} else {
			return 1
		}
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		mode := nth(0, it)
		e := nth(1, it)
		env := nth(2, it)
		inCatch := nth(3, it)
		if (!pairp(e)) {
			nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
			return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc)
		} else if (!alTruthy(xaAirProperListP(e))) {
			return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
		} else if (!symbolp(alHead(e))) {
			if (alEq(mode, alSym("tail")) || alTruthy(inCatch)) {
				return -1
			} else {
				return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
			}
		} else {
			hn := alStr(alHead(e))
			args := alTail(e)
			if (alEqual(hn, "quote") || alEqual(hn, "lambda") || alEqual(hn, "__xa_vec_lit")) {
				nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
				return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc)
			} else if (alEqual(hn, "__xa_while") ||
				alEqual(hn, "__xa_raw_f64_struct") ||
				alEqual(hn, "__xa_raw_f64_ref") ||
				alEqual(hn, "__xa_raw_i64_struct") ||
				alEqual(hn, "__xa_raw_i64_ref") ||
				alEqual(hn, "__xa_plain_vec_p") ||
				alEqual(hn, "__xa_raw_f64_struct_p") ||
				alEqual(hn, "__xa_raw_i64_struct_p") ||
				alEqual(hn, "__xa_lam_ret")) {
				s1 := func() any { if alTruthy(inCatch) { return xaAirLPushAllMode(args, alSym("scan-ret"), env, true, rem) }; return rem }()
				nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
				return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc)
			} else if alEqual(hn, "__xa_setq") {
				s1 := func() any { if (alTruthy(inCatch) && pairp(alTail(args))) { return alCons([]any{alSym("scan-ret"), nth(1, args), env, true}, rem) }; return rem }()
				nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
				return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc)
			} else if alEqual(hn, "__xa_uniq") {
				if pairp(alTail(args)) {
					return xaAirLInferRetcntLoop(
						alCons([]any{mode, nth(1, args), env, inCatch}, rem),
						fnRetMap,
						hasMv,
						maxCnt,
					)
				} else {
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
				}
			} else if alEqual(hn, "values") {
				s1 := func() any { if alTruthy(inCatch) { return xaAirLPushAllMode(args, alSym("scan-ret"), env, true, rem) }; return rem }()
				if alEq(mode, alSym("tail")) {
					nv := xaListLen(args)
					return xaAirLInferRetcntLoop(
						s1,
						fnRetMap,
						true,
						func() any { if (nv > maxCnt) { return nv }; return maxCnt }(),
					)
				} else {
					return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, maxCnt)
				}
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
				if (args == nil) {
					nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc)
				} else {
					return xaAirLInferRetcntLoop(xaAirLPushSeqMode(args, mode, env, inCatch, rem), fnRetMap, hasMv, maxCnt)
				}
			} else if alEqual(hn, "catch-return") {
				if alEq(mode, alSym("scan-ret")) {
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
				} else if (args == nil) {
					return xaAirLInferRetcntLoop(
						rem,
						fnRetMap,
						hasMv,
						func() any { if (maxCnt < 1) { return 1 }; return maxCnt }(),
					)
				} else {
					return xaAirLInferRetcntLoop(
						xaAirLPushSeqMode(args, alSym("tail"), env, true, rem),
						fnRetMap,
						hasMv,
						maxCnt,
					)
				}
			} else if alEqual(hn, "return-val") {
				if alTruthy(inCatch) {
					if pairp(args) {
						return xaAirLInferRetcntLoop(
							alCons([]any{alSym("tail"), alHead(args), env, true}, rem),
							fnRetMap,
							hasMv,
							maxCnt,
						)
					} else {
						return xaAirLInferRetcntLoop(
							rem,
							fnRetMap,
							hasMv,
							func() any { if (maxCnt < 1) { return 1 }; return maxCnt }(),
						)
					}
				} else {
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
				} else {
					seqP := alEqual(hn, "let*")
					pr := xaAirLPushLetBinds(alHead(args), seqP, alSym("scan-ret"), env, inCatch, rem)
					nenv := func() any { if alTruthy(seqP) { return alHead(pr) }; return xaAirLBindLetNames(alHead(args), env) }()
					s1 := alTail(pr)
					bdy := alTail(args)
					if (bdy == nil) {
						nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
						return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc)
					} else {
						return xaAirLInferRetcntLoop(xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1), fnRetMap, hasMv, maxCnt)
					}
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((args == nil) || (alTail(args) == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
				} else {
					vars := alHead(args)
					prod := nth(1, args)
					bdy := alTail(alTail(args))
					nenv := xaAirLBindSymNames(vars, env)
					s1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), prod, env, true}, rem) }; return rem }()
					if (bdy == nil) {
						nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
						return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc)
					} else {
						return xaAirLInferRetcntLoop(xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1), fnRetMap, hasMv, maxCnt)
					}
				}
			} else if alEqual(hn, "if") {
				if (alTail(args) == nil) {
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
				} else {
					s1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), nth(0, args), env, true}, rem) }; return rem }()
					s2 := alCons([]any{mode, nth(1, args), env, inCatch}, s1)
					hasEls := pairp(alTail(alTail(args)))
					s3 := func() any { if alTruthy(hasEls) { return alCons([]any{mode, nth(2, args), env, inCatch}, s2) }; return s2 }()
					nc := func() any { if ((!alTruthy(hasEls)) && alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
					return xaAirLInferRetcntLoop(s3, fnRetMap, hasMv, nc)
				}
			} else if alEqual(hn, "cond") {
				if (args == nil) {
					nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc)
				} else {
					return xaAirLInferRetcntLoop(
						xaAirLPushCondClauses(args, mode, env, inCatch, rem),
						fnRetMap,
						hasMv,
						maxCnt,
					)
				}
			} else if alEqual(hn, "case") {
				if (args == nil) {
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt)
				} else {
					s1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), alHead(args), env, true}, rem) }; return rem }()
					cr := xaAirLPushCaseClauses(alTail(args), mode, env, inCatch, s1, nil)
					nc := func() any { if (((alTail(args) == nil) || alTruthy(alHead(cr))) && alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
					return xaAirLInferRetcntLoop(alTail(cr), fnRetMap, hasMv, nc)
				}
			} else if (alEqual(hn, "and") || alEqual(hn, "or")) {
				if (args == nil) {
					nc := func() any { if (alEq(mode, alSym("tail")) && (maxCnt < 1)) { return 1 }; return maxCnt }()
					return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc)
				} else {
					return xaAirLInferRetcntLoop(xaAirLPushSeqMode(args, mode, env, inCatch, rem), fnRetMap, hasMv, maxCnt)
				}
			} else if (alEqual(hn, "->>") && alTruthy(inCatch) && pairp(alTail(args))) {
				return -1
			} else if alEqual(hn, "->>") {
				return xaAirLInferRetcntThread(mode, args, env, inCatch, rem, fnRetMap, hasMv, maxCnt)
			} else {
				return xaAirLInferRetcntCall(mode, args, env, inCatch, hn, rem, fnRetMap, hasMv, maxCnt)
			}
		}
	}
}

// Seed a lexical shadowing set with parameter names from either string names or `(name ...)` descriptors.
func xaAirLSeedParamNamesSet(params any, m any) any {
	if (params == nil) {
		return m
	} else {
		it := alHead(params)
		return xaAirLSeedParamNamesSet(
			alTail(params),
			xaSbPut(func() any { if stringp(it) { return it }; return nth(0, it) }(), true, m),
		)
	}
}

// Infer the return-value arity of a single expression in tail position.
func xaAirLInferExprRetcnt(expr any, env any, fnRetMap any) any {
	return xaAirLInferRetcntLoop([]any{[]any{alSym("tail"), expr, env, nil}}, fnRetMap, nil, 0)
}

// Infer the return-value arity of a function or lambda from its tail body expression and parameter shadowing set.
func xaAirLInferFnRetcnt(body any, params any, fnRetMap any) any {
	lastB := alHead(reverse(body))
	env0 := xaAirLSeedParamNamesSet(params, map[any]any{})
	return xaAirLInferExprRetcnt(lastB, env0, fnRetMap)
}

// Initialize the function return-count map from parsed top-level definition records.
func xaAirLFnsigsToRetmapDefs(defs any, m any) any {
	if (defs == nil) {
		return m
	} else {
		d := alHead(defs)
		return xaAirLFnsigsToRetmapDefs(alTail(defs), xaSbPut(nth(0, d), nth(2, d), m))
	}
}

// The prefilter must admit every call the fixed-point pass could widen.
func xaAirLCallCanMvP(hn any, env any, mvSet any, fnRetMap any) any {
	return alOr(
		(!(xaAirLInferCallRetcnt(hn, env, fnRetMap) == 1)),
		func() any {
			return alAnd(
				(!(hn == nil)),
				func() any {
					return alAnd((!alTruthy(xaBiAliasP(hn))), func() any { return xaSbHasP(hn, mvSet) })
				},
			)
		},
	)
}

// Prefilter helper checking whether a call (including `funcall`/`apply` of a candidate callee) may yield multiple values.
func xaAirLCallCanMvPArgs(hn any, args any, env any, mvSet any, fnRetMap any) any {
	return alOr(
		(!(xaAirLInferCallRetcntArgs(hn, args, env, fnRetMap) == 1)),
		func() any {
			return alOr(
				alAnd(
					(!(hn == nil)),
					func() any {
						return alAnd((!alTruthy(xaBiAliasP(hn))), func() any { return xaSbHasP(hn, mvSet) })
					},
				),
				func() any {
					return func() any {
						bn := func() any { if ((!(hn == nil)) && alTruthy(xaBiAliasP(hn))) { return xaBiName(hn) }; return hn }()
						return alAnd(
							(alEqual(bn, "funcall") || alEqual(bn, "apply")),
							func() any {
								return alAnd(
									pairp(args),
									func() any {
										return alAnd(
											symbolp(alHead(args)),
											func() any {
												return func() any {
													tnm := alStr(alHead(args))
													return alAnd((!alTruthy(xaBiAliasP(tnm))), func() any { return xaSbHasP(tnm, mvSet) })
												}()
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

// Fast prefilter worklist checking whether an expression can return multiple values or forward a dynamic
// multi-value tail call.
func xaAirLExprCanMvLoop(stk any, mvSet any, fnRetMap any) any {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		mode := nth(0, it)
		e := nth(1, it)
		env := nth(2, it)
		inCatch := nth(3, it)
		if ((!pairp(e)) || (!alTruthy(xaAirProperListP(e)))) {
			return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
		} else if (!symbolp(alHead(e))) {
			return alOr(
				alEq(mode, alSym("tail")),
				func() any {
					return alOr(inCatch, func() any { return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap) })
				},
			)
		} else {
			hn := alStr(alHead(e))
			args := alTail(e)
			if (alEqual(hn, "quote") || alEqual(hn, "lambda") || alEqual(hn, "__xa_vec_lit")) {
				return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
			} else if (alEqual(hn, "__xa_while") ||
				alEqual(hn, "__xa_raw_f64_struct") ||
				alEqual(hn, "__xa_raw_f64_ref") ||
				alEqual(hn, "__xa_raw_i64_struct") ||
				alEqual(hn, "__xa_raw_i64_ref") ||
				alEqual(hn, "__xa_plain_vec_p") ||
				alEqual(hn, "__xa_raw_f64_struct_p") ||
				alEqual(hn, "__xa_raw_i64_struct_p") ||
				alEqual(hn, "__xa_lam_ret")) {
				return xaAirLExprCanMvLoop(
					func() any { if alTruthy(inCatch) { return xaAirLPushAllMode(args, alSym("scan-ret"), env, true, rem) }; return rem }(),
					mvSet,
					fnRetMap,
				)
			} else if alEqual(hn, "__xa_setq") {
				return xaAirLExprCanMvLoop(
					func() any { if (alTruthy(inCatch) && pairp(alTail(args))) { return alCons([]any{alSym("scan-ret"), nth(1, args), env, true}, rem) }; return rem }(),
					mvSet,
					fnRetMap,
				)
			} else if alEqual(hn, "__xa_uniq") {
				return xaAirLExprCanMvLoop(
					func() any { if pairp(alTail(args)) { return alCons([]any{mode, nth(1, args), env, inCatch}, rem) }; return rem }(),
					mvSet,
					fnRetMap,
				)
			} else if alEqual(hn, "values") {
				if (alEq(mode, alSym("tail")) && (!(xaListLen(args) == 1))) {
					return true
				} else {
					return xaAirLExprCanMvLoop(
						func() any { if alTruthy(inCatch) { return xaAirLPushAllMode(args, alSym("scan-ret"), env, true, rem) }; return rem }(),
						mvSet,
						fnRetMap,
					)
				}
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "and") || alEqual(hn, "or")) {
				return xaAirLExprCanMvLoop(
					func() any { if (args == nil) { return rem }; return xaAirLPushSeqMode(args, mode, env, inCatch, rem) }(),
					mvSet,
					fnRetMap,
				)
			} else if alEqual(hn, "catch-return") {
				if (alEq(mode, alSym("scan-ret")) || (args == nil)) {
					return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
				} else {
					return xaAirLExprCanMvLoop(xaAirLPushSeqMode(args, alSym("tail"), env, true, rem), mvSet, fnRetMap)
				}
			} else if alEqual(hn, "return-val") {
				return xaAirLExprCanMvLoop(
					func() any { if (alTruthy(inCatch) && pairp(args)) { return alCons([]any{alSym("tail"), alHead(args), env, true}, rem) }; return rem }(),
					mvSet,
					fnRetMap,
				)
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
				} else {
					seqP := alEqual(hn, "let*")
					pr := xaAirLPushLetBinds(alHead(args), seqP, alSym("scan-ret"), env, inCatch, rem)
					nenv := func() any { if alTruthy(seqP) { return alHead(pr) }; return xaAirLBindLetNames(alHead(args), env) }()
					s1 := alTail(pr)
					bdy := alTail(args)
					return xaAirLExprCanMvLoop(
						func() any { if (bdy == nil) { return s1 }; return xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1) }(),
						mvSet,
						fnRetMap,
					)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((args == nil) || (alTail(args) == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
				} else {
					nenv := xaAirLBindSymNames(alHead(args), env)
					s1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), nth(1, args), env, true}, rem) }; return rem }()
					bdy := alTail(alTail(args))
					return xaAirLExprCanMvLoop(
						func() any { if (bdy == nil) { return s1 }; return xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1) }(),
						mvSet,
						fnRetMap,
					)
				}
			} else if alEqual(hn, "if") {
				if (alTail(args) == nil) {
					return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
				} else {
					s1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), nth(0, args), env, true}, rem) }; return rem }()
					s2 := alCons([]any{mode, nth(1, args), env, inCatch}, s1)
					s3 := func() any { if pairp(alTail(alTail(args))) { return alCons([]any{mode, nth(2, args), env, inCatch}, s2) }; return s2 }()
					return xaAirLExprCanMvLoop(s3, mvSet, fnRetMap)
				}
			} else if alEqual(hn, "cond") {
				return xaAirLExprCanMvLoop(
					func() any { if (args == nil) { return rem }; return xaAirLPushCondClauses(args, mode, env, inCatch, rem) }(),
					mvSet,
					fnRetMap,
				)
			} else if alEqual(hn, "case") {
				if (args == nil) {
					return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
				} else {
					s1 := func() any { if alTruthy(inCatch) { return alCons([]any{alSym("scan-ret"), alHead(args), env, true}, rem) }; return rem }()
					cr := xaAirLPushCaseClauses(alTail(args), mode, env, inCatch, s1, nil)
					return xaAirLExprCanMvLoop(alTail(cr), mvSet, fnRetMap)
				}
			} else if alEqual(hn, "->>") {
				if (args == nil) {
					return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
				} else if (alTail(args) == nil) {
					return xaAirLExprCanMvLoop(alCons([]any{mode, alHead(args), env, inCatch}, rem), mvSet, fnRetMap)
				} else if alTruthy(inCatch) {
					return true
				} else if alEq(mode, alSym("tail")) {
					step := alHead(reverse(alTail(args)))
					head := func() any { if pairp(step) { return alHead(step) }; return step }()
					lhn := func() any { if symbolp(head) { return alStr(head) }; return nil }()
					return alOr(
						xaAirLCallCanMvP(lhn, env, mvSet, fnRetMap),
						func() any {
							return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
						},
					)
				} else {
					return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
				}
			} else {
				bn := func() any { if alTruthy(xaBiAliasP(hn)) { return xaBiName(hn) }; return hn }()
				return alOr(
					alAnd(
						alOr(inCatch, func() any { return alEq(mode, alSym("tail")) }),
						func() any {
							return xaAirLCallCanMvPArgs(hn, args, env, mvSet, fnRetMap)
						},
					),
					func() any {
						return alOr(
							alAnd(
								inCatch,
								func() any {
									return alOr(
										xaSbHasP(hn, fnRetMap),
										func() any {
											return (alEqual(bn, "funcall") || alEqual(bn, "apply"))
										},
									)
								},
							),
							func() any {
								return xaAirLExprCanMvLoop(
									func() any { if alTruthy(inCatch) { return xaAirLPushAllMode(args, alSym("scan-ret"), env, true, rem) }; return rem }(),
									mvSet,
									fnRetMap,
								)
							},
						)
					},
				)
			}
		}
	}
}

// Collect top-level functions lacking explicit return annotations as candidates for multi-value arity widening.
func xaAirLBuildMvCandSet(defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		return xaAirLBuildMvCandSet(
			alTail(defs),
			func() any { if (alTruthy(nth(5, d)) || alTruthy(nth(8, d))) { return acc }; return xaSbPut(nth(0, d), true, acc) }(),
		)
	}
}

// Last proper element of non-empty list `xs` without reversing.
// local
func xaAirLLastCar(xs any) any {
	if pairp(alTail(xs)) {
		return xaAirLLastCar(alTail(xs))
	} else {
		return alHead(xs)
	}
}

// Filter unannotated definitions down to those whose bodies can potentially return multiple values.
func xaAirLFilterMvDefs(defs any, mvSet any, fnRetMap any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		isMain := nth(5, d)
		hasRet := nth(8, d)
		if (alTruthy(isMain) || alTruthy(hasRet)) {
			return xaAirLFilterMvDefs(alTail(defs), mvSet, fnRetMap, acc)
		} else {
			b := nth(4, d)
			lastB := func() any { if pairp(b) { return xaAirLLastCar(b) }; return nil }()
			env0 := xaAirLSeedParamNamesSet(nth(9, d), map[any]any{})
			keep := xaAirLExprCanMvLoop([]any{[]any{alSym("tail"), lastB, env0, nil}}, mvSet, fnRetMap)
			return xaAirLFilterMvDefs(
				alTail(defs),
				mvSet,
				fnRetMap,
				func() any { if alTruthy(keep) { return alCons(d, acc) }; return acc }(),
			)
		}
	}
}

// Run one fixpoint pass updating inferred return counts across candidate multi-value definitions.
func xaAirLRetcntFpPass(defs any, fnRetMap any, changed any) any {
	if (defs == nil) {
		return alCons(fnRetMap, changed)
	} else {
		d := alHead(defs)
		fname := nth(0, d)
		params := nth(9, d)
		body := nth(4, d)
		isMain := nth(5, d)
		hasRet := nth(8, d)
		if (alTruthy(isMain) || alTruthy(hasRet)) {
			return xaAirLRetcntFpPass(alTail(defs), fnRetMap, changed)
		} else {
			oldRc := xaSbGetVal(fname, fnRetMap)
			newRc := xaAirLInferFnRetcnt(body, params, fnRetMap)
			if (oldRc == newRc) {
				return xaAirLRetcntFpPass(alTail(defs), fnRetMap, changed)
			} else {
				return xaAirLRetcntFpPass(alTail(defs), xaSbPut(fname, newRc, fnRetMap), true)
			}
		}
	}
}

// Iterate return-count inference until fixpoint or the iteration bound is reached.
func xaAirLRetcntFpLoop(defs any, fnRetMap any, iters any) any {
	if (iters <= 0) {
		return fnRetMap
	} else {
		res := xaAirLRetcntFpPass(defs, fnRetMap, nil)
		if (alTail(res) == nil) {
			return alHead(res)
		} else {
			return xaAirLRetcntFpLoop(defs, alHead(res), alWrap((iters - 1)))
		}
	}
}

// Write converged return counts back into parsed definition records and the module signature table; a sig's fifth
// element marks callees that return exactly `rc` values on every path (see `xa-air-l-exact-mv-loop`).
func xaAirLApplyRetcntDefs(defs any, fnRetMap any, exactM any, fnSigs any, acc any) any {
	if (defs == nil) {
		return []any{fnSigs, reverse(acc)}
	} else {
		d := alHead(defs)
		fname := nth(0, d)
		rc := xaSbGetVal(fname, fnRetMap)
		ex := xaSbGetVal(fname, exactM)
		oldSig := xaSbGetVal(fname, fnSigs)
		same := ((rc == nth(2, d)) &&
			(ex == nil) &&
			pairp(oldSig) &&
			(xaListLen(oldSig) >= 5) &&
			(nth(4, oldSig) == nil))
		if alTruthy(same) {
			return xaAirLApplyRetcntDefs(alTail(defs), fnRetMap, exactM, fnSigs, alCons(d, acc))
		} else {
			return xaAirLApplyRetcntUpd(d, fname, rc, ex, alTail(defs), fnRetMap, exactM, fnSigs, acc)
		}
	}
}

// Optional trailing fields of a def record from index `k` on (`kst` at 11, struct guard info at 12), or nil.
func xaAirLDefTail(d any, k any) any {
	if (d == nil) {
		return nil
	} else if (k <= 0) {
		return d
	} else {
		return xaAirLDefTail(alTail(d), alWrap((k - 1)))
	}
}

// Parse a top-level `def`/`defun` form into a normalized definition record with params, return guards,
// caps, and stripped body.
func xaAirLParseDef(form any) any {
	if ((!alTruthy(xaAirProperListP(form))) || (xaListLen(form) < 4)) {
		return xaAirErr("air-lower: malformed def form")
	} else {
		fname := xaAirIdentStr(nth(1, form))
		pforms := nth(2, form)
		rest := alTail(alTail(alTail(form)))
		if (fname == nil) {
			return xaAirErr("air-lower: def name must be non-empty symbol")
		} else if (!alTruthy(xaAirProperListP(pforms))) {
			return xaAirErr("air-lower: def params must be proper list")
		} else {
			pr := xaAirLParseParamsFull(pforms)
			if alTruthy(xaAirErrP(pr)) {
				return pr
			} else {
				pinfo := alTail(pr)
				params := nth(0, pinfo)
				pguards := nth(1, pinfo)
				rawPnames := nth(2, pinfo)
				hasRet := alAnd(
					pairp(rest),
					func() any {
						return alAnd(xaAirLSymEq(alHead(rest), "->"), func() any { return pairp(alTail(rest)) })
					},
				)
				rawret := func() any { if alTruthy(hasRet) { return nth(1, rest) }; return nil }()
				afterRet := func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
				hasCap := alAnd(
					pairp(afterRet),
					func() any {
						return alAnd(
							pairp(alTail(afterRet)),
							func() any {
								return alOr(
									xaAirLBangSymP(alHead(afterRet)),
									func() any {
										return alAnd(pairp(alHead(afterRet)), func() any { return xaAirLBangSymP(alHead(alHead(afterRet))) })
									},
								)
							},
						)
					},
				)
				cr := func() any { if alTruthy(hasCap) { return xaAirLParseCaps(alHead(afterRet)) }; return xaAirOk(0) }()
				body0 := func() any { if alTruthy(hasCap) { return alTail(afterRet) }; return afterRet }()
				body := xaAirLStripContracts(body0)
				if alTruthy(xaAirErrP(cr)) {
					return cr
				} else if (xaListLen(params) > 1030) {
					return xaAirErr(alCat("air-lower: Too many function parameters (max 1030) in ", fname))
				} else if (body == nil) {
					return xaAirErr(alCat("air-lower: empty body in ", fname))
				} else {
					retcnt := func() any { if alTruthy(hasRet) { return xaAirLRetCountFromType(rawret) }; return 1 }()
					rguards := func() any { if alTruthy(hasRet) { return xaAirLRetGuardsFromType(rawret) }; return nil }()
					if (retcnt > 8) {
						return xaAirErr("values: more than 8 return values not supported")
					} else {
						return xaAirOk([]any{fname, params, retcnt, alTail(cr), body, nil, pguards, rguards, hasRet, rawPnames})
					}
				}
			}
		}
	}
}

// Run the multi-value prefilter and fixpoint return-arity inference across all module definitions, then find the
// exact multi-value functions. Imported signatures (`sigs0` entries no local def overrides, e.g. XAO externs whose
// dynamic -1 count is unknown) seed the map so a local tail call to them widens the caller exactly as a funcall does.
func xaAirLResolveRetcnts(defs0 any, sigs0 any) any {
	rm0 := xaAirLFnsigsToRetmapDefs(defs0, xaAirLFnsigsToRetmap(sigs0))
	mvSet := xaAirLBuildMvCandSet(defs0, map[any]any{})
	mvDefs := xaAirLFilterMvDefs(defs0, mvSet, rm0, nil)
	rm1 := func() any { if (mvDefs == nil) { return rm0 }; return xaAirLRetcntFpLoop(mvDefs, rm0, alWrap((xaListLen(mvDefs) + 2))) }()
	ex0 := xaAirLExactCands(mvDefs, rm1, map[any]any{})
	ex1 := func() any { if (alLen(ex0) == 0) { return ex0 }; return xaAirLExactFpLoop(mvDefs, rm1, sigs0, ex0, alWrap((xaListLen(mvDefs) + 2))) }()
	return xaAirLApplyRetcntDefs(defs0, rm1, ex1, sigs0, nil)
}

// Add the stdlib `get-or`/`map-get-or` markers (`xa-air-l-std-getor-mark`) to the `(fn-sigs defs)` scan result;
// unchanged in instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
func xaAirLStdGetorApply(sd any, cmod any) any {
	if ((!(xaCmodTraceFn(cmod) == nil)) ||
		(!(xaCmodXcmprof(cmod) == nil)) ||
		alTruthy(xaCmodContractsP(cmod))) {
		return sd
	} else {
		return []any{xaAirLStdGetorMark(nth(1, sd), nth(0, sd), nth(0, sd)), nth(1, sd)}
	}
}

// True when `body` is the embedded stdlib `get-or`/`map-get-or` body (`src/xa_stdlib_embed.aln`), as written or with
// the front end's `(if (null c) a b)` -> `(if c b a)` normalization applied.
func xaAirLStdGetorBodyP(body any) any {
	return (alEqual(body, []any{
			[]any{
				alSym("if"),
				[]any{alSym("mapp"), alSym("m")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), []any{alSym("map-get"), alSym("m"), alSym("k")}}},
					[]any{
						alSym("if"),
						alSym("v"),
						alSym("v"),
						[]any{alSym("if"), []any{alSym("map-has"), alSym("m"), alSym("k")}, nil, alSym("default")},
					},
				},
				[]any{alSym("error"), "map-get-or: expected map"},
			},
		}) ||
		alEqual(body, []any{
			[]any{
				alSym("if"),
				[]any{alSym("null"), []any{alSym("mapp"), alSym("m")}},
				[]any{alSym("error"), "map-get-or: expected map"},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), []any{alSym("map-get"), alSym("m"), alSym("k")}}},
					[]any{
						alSym("if"),
						[]any{alSym("null"), alSym("v")},
						[]any{alSym("if"), []any{alSym("map-has"), alSym("m"), alSym("k")}, nil, alSym("default")},
						alSym("v"),
					},
				},
			},
		}))
}

// True when def record `d` is the unmodified stdlib `get-or`/`map-get-or` and no module function shadows a name its
// body depends on, so a call to it may take the inline HAMT lookup (`xa-air-h2l-emit-get-or`).
func xaAirLStdGetorP(d any, fnSigs any) any {
	nm := nth(0, d)
	return alAnd(
		(alEqual(nm, "get-or") || alEqual(nm, "map-get-or")),
		func() any {
			return alAnd(
				alEqual(nth(9, d), []any{"m", "k", "default"}),
				func() any {
					return alAnd(
						alEqual(nth(6, d), []any{nil, nil, nil}),
						func() any {
							return alAnd(
								(nth(7, d) == nil),
								func() any {
									return alAnd(
										(nth(8, d) == nil),
										func() any {
											return alAnd(
												alEqual(nth(3, d), 0),
												func() any {
													return alAnd(
														xaAirLStdGetorBodyP(nth(4, d)),
														func() any {
															return (!(alTruthy(xaSbHasP("if", fnSigs)) ||
																alTruthy(xaSbHasP("let", fnSigs)) ||
																alTruthy(xaSbHasP("null", fnSigs)) ||
																alTruthy(xaSbHasP("mapp", fnSigs)) ||
																alTruthy(xaSbHasP("map-get", fnSigs)) ||
																alTruthy(xaSbHasP("map-has", fnSigs)) ||
																alTruthy(xaSbHasP("error", fnSigs))))
														},
													)
												},
											)
										},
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

// Signature-table key of the stdlib marker for function `nm` (see `xa-air-l-std-getor-mark`).
func xaAirLStdGetorKey(nm any) any {
	return alCat("(std ", alCat(nm, ")"))
}

// True when `fn-sigs` carries the stdlib `get-or` marker for callee `fname`.
func xaAirLStdGetorCallP(fname any, fnSigs any) any {
	sig := xaSbGetVal(xaAirLStdGetorKey(fname), fnSigs)
	return (pairp(sig) && (xaListLen(sig) == 7) && alEq(nth(6, sig), alSym("std-getor")))
}

// Record a marker entry `"(std <name>)"` in `fn-sigs` for each stdlib `get-or`/`map-get-or` def
// `xa-air-l-std-getor-p` accepts. The entry is shaped like a signature (arity -1, one result, tag `std-getor` at
// index 6) so whole-table scans stay valid; an existing entry of that name (a function literally named so) is kept.
func xaAirLStdGetorMark(defs any, sigs0 any, acc any) any {
	if (defs == nil) {
		return acc
	} else if (alTruthy(xaAirLStdGetorP(alHead(defs), sigs0)) &&
		(!(alTruthy(xaSbHasP(xaAirLStdGetorKey(nth(0, alHead(defs))), acc))))) {
		return xaAirLStdGetorMark(
			alTail(defs),
			sigs0,
			xaSbPut(
				xaAirLStdGetorKey(nth(0, alHead(defs))),
				[]any{-1, 1, 0, nil, nil, nil, alSym("std-getor")},
				acc,
			),
		)
	} else {
		return xaAirLStdGetorMark(alTail(defs), sigs0, acc)
	}
}

// Tail-position worklist: t when every path returns exactly `n` values (non-call tails pad to `n`; tail calls must hit an
// exact local function of count `n`); nil for other user/imported, closure, funcall/apply, `->>` or catch tails.
func xaAirLExactMvLoop(stk any, n any, fnRetMap any, sigs any, exactM any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := nth(1, it)
		env := nth(2, it)
		if (!pairp(e)) {
			return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM)
		} else if ((!alTruthy(xaAirProperListP(e))) || (!symbolp(alHead(e)))) {
			return nil
		} else {
			hn := alStr(alHead(e))
			args := alTail(e)
			if (alEqual(hn, "quote") ||
				alEqual(hn, "lambda") ||
				alEqual(hn, "values") ||
				alEqual(hn, "__xa_vec_lit") ||
				alEqual(hn, "__xa_while") ||
				alEqual(hn, "__xa_setq") ||
				alEqual(hn, "__xa_raw_f64_struct") ||
				alEqual(hn, "__xa_raw_f64_ref") ||
				alEqual(hn, "__xa_raw_i64_struct") ||
				alEqual(hn, "__xa_raw_i64_ref") ||
				alEqual(hn, "__xa_plain_vec_p") ||
				alEqual(hn, "__xa_raw_f64_struct_p") ||
				alEqual(hn, "__xa_raw_i64_struct_p") ||
				alEqual(hn, "__xa_lam_ret")) {
				return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM)
			} else if alEqual(hn, "__xa_uniq") {
				return xaAirLExactMvLoop(
					func() any { if pairp(alTail(args)) { return alCons([]any{alSym("tail"), nth(1, args), env, nil}, rem) }; return rem }(),
					n,
					fnRetMap,
					sigs,
					exactM,
				)
			} else if (alEqual(hn, "catch-return") || alEqual(hn, "return-val") || alEqual(hn, "->>")) {
				return nil
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "and") || alEqual(hn, "or")) {
				return xaAirLExactMvLoop(
					xaAirLPushSeqMode(args, alSym("tail"), env, nil, rem),
					n,
					fnRetMap,
					sigs,
					exactM,
				)
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return nil
				} else {
					return xaAirLExactMvLoop(
						xaAirLPushSeqMode(alTail(args), alSym("tail"), xaAirLBindLetNames(alHead(args), env), nil, rem),
						n,
						fnRetMap,
						sigs,
						exactM,
					)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((args == nil) || (alTail(args) == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return nil
				} else {
					return xaAirLExactMvLoop(
						xaAirLPushSeqMode(
							alTail(alTail(args)),
							alSym("tail"),
							xaAirLBindSymNames(alHead(args), env),
							nil,
							rem,
						),
						n,
						fnRetMap,
						sigs,
						exactM,
					)
				}
			} else if alEqual(hn, "if") {
				s1 := func() any { if pairp(alTail(args)) { return alCons([]any{alSym("tail"), nth(1, args), env, nil}, rem) }; return rem }()
				s2 := func() any { if (pairp(alTail(args)) && pairp(alTail(alTail(args)))) { return alCons([]any{alSym("tail"), nth(2, args), env, nil}, s1) }; return s1 }()
				return xaAirLExactMvLoop(s2, n, fnRetMap, sigs, exactM)
			} else if alEqual(hn, "cond") {
				return xaAirLExactMvLoop(
					xaAirLPushCondClauses(args, alSym("tail"), env, nil, rem),
					n,
					fnRetMap,
					sigs,
					exactM,
				)
			} else if alEqual(hn, "case") {
				if (args == nil) {
					return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM)
				} else {
					return xaAirLExactMvLoop(
						alTail(xaAirLPushCaseClauses(alTail(args), alSym("tail"), env, nil, rem, nil)),
						n,
						fnRetMap,
						sigs,
						exactM,
					)
				}
			} else {
				aliasP := xaBiAliasP(hn)
				bn := func() any { if alTruthy(aliasP) { return xaBiName(hn) }; return hn }()
				if ((!alTruthy(aliasP)) && alTruthy(xaSbHasP(hn, env))) {
					return nil
				} else if ((!alTruthy(aliasP)) && (alTruthy(xaSbHasP(hn, fnRetMap)) || alTruthy(xaSbHasP(hn, sigs)))) {
					if (alTruthy(xaSbGetVal(hn, exactM)) && alEqual(xaSbGetVal(hn, fnRetMap), n)) {
						return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM)
					} else {
						return nil
					}
				} else if (alEqual(bn, "funcall") || alEqual(bn, "apply")) {
					return nil
				} else {
					return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM)
				}
			}
		}
	}
}

// Optimistic exact-MV candidates: unannotated non-entry definitions whose inferred return count is >= 2.
func xaAirLExactCands(defs any, fnRetMap any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		rc := xaSbGetVal(nth(0, d), fnRetMap)
		return xaAirLExactCands(
			alTail(defs),
			fnRetMap,
			func() any { if (numberp(rc) && (rc >= 2) && (!(alTruthy(nth(5, d)))) && (!(alTruthy(nth(8, d))))) { return xaSbPut(nth(0, d), true, acc) }; return acc }(),
		)
	}
}

// One pass dropping candidates that have an inexact tail position under the current exact set.
func xaAirLExactFpPass(defs any, fnRetMap any, sigs any, exactM any, changed any) any {
	if (defs == nil) {
		return alCons(exactM, changed)
	} else {
		d := alHead(defs)
		fname := nth(0, d)
		if (!(alTruthy(xaSbGetVal(fname, exactM)))) {
			return xaAirLExactFpPass(alTail(defs), fnRetMap, sigs, exactM, changed)
		} else {
			n := xaSbGetVal(fname, fnRetMap)
			env0 := xaAirLSeedParamNamesSet(nth(9, d), map[any]any{})
			ok := xaAirLExactMvLoop(
				[]any{[]any{alSym("tail"), alHead(reverse(nth(4, d))), env0, nil}},
				n,
				fnRetMap,
				sigs,
				exactM,
			)
			if alTruthy(ok) {
				return xaAirLExactFpPass(alTail(defs), fnRetMap, sigs, exactM, changed)
			} else {
				return xaAirLExactFpPass(alTail(defs), fnRetMap, sigs, xaSbPut(fname, nil, exactM), true)
			}
		}
	}
}

// Iterate the exact-MV pass to its greatest fixpoint (a non-converged bound falls back to no exact functions).
func xaAirLExactFpLoop(defs any, fnRetMap any, sigs any, exactM any, iters any) any {
	if (iters <= 0) {
		return map[any]any{}
	} else {
		res := xaAirLExactFpPass(defs, fnRetMap, sigs, exactM, nil)
		if (alTail(res) == nil) {
			return alHead(res)
		} else {
			return xaAirLExactFpLoop(defs, fnRetMap, sigs, alHead(res), alWrap((iters - 1)))
		}
	}
}

// Partition top-level forms into function definitions and top-level statements, synthesizing the entry
// function and resolving return arities.
func xaAirLScanTopLoop(forms any, fnSigs any, defsRev any, topsRev any, topFnName any) any {
	if (forms == nil) {
		tfn := func() any { if (stringp(topFnName) && (alLen(topFnName) > 0)) { return topFnName }; return "xa_main" }()
		baseRes := func() any {
			if (topsRev == nil) {
				return xaAirOk([]any{fnSigs, reverse(defsRev)})
			} else if alTruthy(xaSbHasP(tfn, fnSigs)) {
				return xaAirErr(alCat("air-lower: top-level expressions conflict with existing ", alCat(tfn, " definition")))
			} else {
				mainDef := []any{tfn, nil, 1, 0, reverse(topsRev), true, nil, nil, true, nil}
				nsigs := xaSbPut(tfn, []any{0, 1, 0}, fnSigs)
				return xaAirOk([]any{nsigs, reverse(alCons(mainDef, defsRev))})
			}
		}()
		if alTruthy(xaAirErrP(baseRes)) {
			return baseRes
		} else {
			return xaAirOk(xaAirLResolveRetcnts(nth(1, alTail(baseRes)), nth(0, alTail(baseRes))))
		}
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if pairp(f) {
			hn := xaAirLHeadName(f)
			if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				dr := xaAirLParseDef(f)
				if alTruthy(xaAirErrP(dr)) {
					return dr
				} else {
					d := alTail(dr)
					fnm := nth(0, d)
					if alTruthy(xaSbHasP(fnm, fnSigs)) {
						return xaAirErr(alCat("air-lower: duplicate function ", fnm))
					} else {
						nsigs := xaSbPut(fnm, []any{xaListLen(nth(1, d)), nth(2, d), nth(3, d), nth(7, d)}, fnSigs)
						return xaAirLScanTopLoop(rem, nsigs, alCons(d, defsRev), topsRev, topFnName)
					}
				}
			} else if alEqual(hn, "extern-c") {
				d := xaFfiParseExtern(f)
				anm := xaFfiExtAlienName(d)
				csym := xaFfiExtCSym(d)
				ps := xaFfiExtParams(d)
				rty := xaFfiExtRet(d)
				if alTruthy(xaSbHasP(anm, fnSigs)) {
					return xaAirErr(alCat("air-lower: duplicate function ", anm))
				} else {
					nsigs := xaSbPut(
						anm,
						[]any{xaFfiListLen(ps), 1, 512, nil, nil, nil, alSym("extern-c"), csym, ps, rty},
						fnSigs,
					)
					return xaAirLScanTopLoop(rem, nsigs, defsRev, topsRev, topFnName)
				}
			} else if (alEqual(hn, "export") ||
				alEqual(hn, "export-c") ||
				alEqual(hn, "module") ||
				alEqual(hn, "import") ||
				alEqual(hn, "declare")) {
				return xaAirLScanTopLoop(rem, fnSigs, defsRev, topsRev, topFnName)
			} else {
				return xaAirLScanTopLoop(rem, fnSigs, defsRev, alCons(f, topsRev), topFnName)
			}
		} else {
			return xaAirLScanTopLoop(rem, fnSigs, defsRev, alCons(f, topsRev), topFnName)
		}
	}
}

// Verify that every `->>` pipeline step is a callable symbol or proper list and not a special form.
func xaAirLValidateThreadSteps(steps any) any {
	if (steps == nil) {
		return xaAirOk(true)
	} else {
		s := alHead(steps)
		if (symbolp(s) && (!(s == nil)) && (!(alEq(s, true)))) {
			if alTruthy(xaAirLSpecialFormP(alStr(s))) {
				return xaAirErr(alCat("air-lower: special form not allowed as ->> step: ", alStr(s)))
			} else {
				return xaAirLValidateThreadSteps(alTail(steps))
			}
		} else if (pairp(s) && alTruthy(xaAirProperListP(s))) {
			if (symbolp(alHead(s)) && alTruthy(xaAirLSpecialFormP(alStr(alHead(s))))) {
				return xaAirErr(alCat("air-lower: special form not allowed as ->> step: ", alStr(alHead(s))))
			} else {
				return xaAirLValidateThreadSteps(alTail(steps))
			}
		} else {
			return xaAirErr("air-lower: invalid ->> step")
		}
	}
}

// Lower a `quote` datum into an `h.const` immediate or interned module data reference.
func xaAirLQuoteEval(qval any, st any) any {
	if (qval == nil) {
		return xaAirLEmitNil(st)
	} else if alEq(qval, true) {
		return xaAirLEmitT(st)
	} else if numberp(qval) {
		return xaAirLEmitInt(qval, st)
	} else if f64p(qval) {
		return xaAirLEmitF64(qval, st)
	} else if stringp(qval) {
		return xaAirLEmitStrConst(qval, st)
	} else if symbolp(qval) {
		return xaAirLEmitSym(alStr(qval), st)
	} else if vecp(qval) {
		return xaAirLEmitVecDataSrc(qval, qval, st)
	} else if pairp(qval) {
		if (alTruthy(xaAirProperListP(qval)) &&
			symbolp(alHead(qval)) &&
			alTruthy(xaAirLSymEq(alHead(qval), "__xa_vec_lit"))) {
			return xaAirLEmitVecDataSrc(qval, xaAirListToVec(alTail(qval)), st)
		} else {
			return xaAirLEmitPairDataSrc(qval, qval, st)
		}
	} else {
		return xaAirLEmitNil(st)
	}
}

// Builtins the lowerer expands inline rather than via a runtime `rt_clo_*` symbol. `fixnump` is the whole list:
// direct calls lower to one `h.is fix` tag test on x86-64 and AArch64, and value-position references synthesize
// a zero-capture pure lambda `(lambda (__xa_fp_x) (__xa_b_fixnump __xa_fp_x))` so `(map fixnump xs)` and
// Phase 19 builtin parity work without adding a runtime template entry.
func xaAirLInlineOnlyBuiltinP(bnm any) any {
	return alEqual(bnm, "fixnump")
}

// Map a single-argument type predicate builtin (e.g. `pairp`, `f64p`) to its AIR `h.is` kind name. `fixnump`
// and the compiler-synthesized `__xa_fixp` (user code cannot name `__xa_` operators) share the one-op `fix`
// tag test, so `fixnump` needs no runtime routine and no x86-64 template entry of its own.
func xaAirLPredKind(hn any) any {
	if alEqual(hn, "pairp") {
		return "pair"
	} else if alEqual(hn, "stringp") {
		return "string"
	} else if alEqual(hn, "symbolp") {
		return "symbol"
	} else if alEqual(hn, "vecp") {
		return "vec"
	} else if alEqual(hn, "f64p") {
		return "f64"
	} else if alEqual(hn, "mapp") {
		return "map"
	} else if alEqual(hn, "pidp") {
		return "pid"
	} else if alEqual(hn, "slicep") {
		return "slice"
	} else if alEqual(hn, "strbufp") {
		return "strbuf"
	} else if alEqual(hn, "ext-bytes-p") {
		return "ext-bytes"
	} else if alEqual(hn, "mut-bytes-p") {
		return "mut-bytes"
	} else if alEqual(hn, "functionp") {
		return "closure"
	} else if alEqual(hn, "i64-vecp") {
		return "i64-vec"
	} else if alEqual(hn, "f64-vecp") {
		return "f64-vec"
	} else if alEqual(hn, "f32-vecp") {
		return "f32-vec"
	} else if alEqual(hn, "i32-vecp") {
		return "i32-vec"
	} else if alEqual(hn, "u8-vecp") {
		return "u8-vec"
	} else if alEqual(hn, "futurep") {
		return "future"
	} else if (alEqual(hn, "fixnump") || alEqual(hn, "__xa_fixp")) {
		return "fix"
	} else {
		return nil
	}
}

// Map a binary comparison builtin (generic, fixnum, `eq`, `equal`) to its AIR-H `b1`-producing opcode.
func xaAirLCmpOp(hn string) any {
	if alEqual(hn, "<") {
		return "h.lt"
	} else if alEqual(hn, "<=") {
		return "h.le"
	} else if alEqual(hn, ">") {
		return "h.gt"
	} else if (alEqual(hn, ">=") || alEqual(hn, "__xa_contract_nonnegative")) {
		return "h.ge"
	} else if alEqual(hn, "=") {
		return "h.num.eq"
	} else if alEqual(hn, "fx<") {
		return "h.fx.lt"
	} else if alEqual(hn, "fx<=") {
		return "h.fx.le"
	} else if alEqual(hn, "fx>") {
		return "h.fx.gt"
	} else if alEqual(hn, "fx>=") {
		return "h.fx.ge"
	} else if alEqual(hn, "fx=") {
		return "h.fx.eq"
	} else if alEqual(hn, "eq") {
		return "h.eq"
	} else if alEqual(hn, "equal") {
		return "h.equal"
	} else {
		return nil
	}
}

// Map a unary structural builtin (`car`, `cdr`, `vec-len`, `string-length`) to its AIR-H opcode.
func xaAirLUnaryHOp(hn string) any {
	if alEqual(hn, "car") {
		return "h.car"
	} else if alEqual(hn, "cdr") {
		return "h.cdr"
	} else if alEqual(hn, "vec-len") {
		return "h.vec.len"
	} else if alEqual(hn, "string-length") {
		return "h.str.len"
	} else {
		return nil
	}
}

// Expand 2-deep cons accessors (`cadr`, `cddr`, `caar`, `cdar`) into ordered pairs of `h.car`/`h.cdr` opcodes.
func xaAirLCompoundPairOps(hn string) any {
	if alEqual(hn, "cadr") {
		return alCons("h.cdr", "h.car")
	} else if alEqual(hn, "cddr") {
		return alCons("h.cdr", "h.cdr")
	} else if alEqual(hn, "caar") {
		return alCons("h.car", "h.car")
	} else if alEqual(hn, "cdar") {
		return alCons("h.car", "h.cdr")
	} else {
		return nil
	}
}

// Map a binary fixnum, pair, vector, string-byte, or map builtin to its AIR-H opcode.
func xaAirLBinaryHOp(hn string) any {
	if alEqual(hn, "fx+") {
		return "h.fx.add"
	} else if alEqual(hn, "fx*") {
		return "h.fx.mul"
	} else if alEqual(hn, "fx/") {
		return "h.fx.div"
	} else if alEqual(hn, "fxmod") {
		return "h.fx.mod"
	} else if alEqual(hn, "fxand") {
		return "h.fx.and"
	} else if alEqual(hn, "fxor") {
		return "h.fx.or"
	} else if alEqual(hn, "fxxor") {
		return "h.fx.xor"
	} else if alEqual(hn, "fxshl") {
		return "h.fx.shl"
	} else if alEqual(hn, "fxshr") {
		return "h.fx.shr"
	} else if alEqual(hn, "cons") {
		return "h.cons"
	} else if alEqual(hn, "mod") {
		return "h.mod"
	} else if alEqual(hn, "vec-ref") {
		return "h.vec.ref"
	} else if (alEqual(hn, "char-code-at") || alEqual(hn, "byte")) {
		return "h.str.byte"
	} else if (alEqual(hn, "get") || alEqual(hn, "map-get")) {
		return "h.map.get"
	} else {
		return nil
	}
}

// Map a ternary container update builtin (`vec-set`, `map-put`) to its AIR-H opcode.
func xaAirLTernaryHOp(hn any) any {
	if alEqual(hn, "vec-set") {
		return "h.vec.set"
	} else if alEqual(hn, "map-put") {
		return "h.map.put"
	} else {
		return nil
	}
}

// Map explicit fused arithmetic and binary16 conversions to their pure boxed entry points.
func xaAirLW13FpBuiltin(hn any) any {
	if alEqual(hn, "f64-fma") {
		return []any{3, 3, "rt_b_f64_fma", nil}
	} else if alEqual(hn, "f32-fma") {
		return []any{3, 3, "rt_b_f32_fma", nil}
	} else if alEqual(hn, "f16-bits->f32") {
		return []any{1, 1, "rt_b_f16_bits_to_f32", nil}
	} else if alEqual(hn, "f32->f16-bits") {
		return []any{1, 1, "rt_b_f32_to_f16_bits", nil}
	} else {
		return nil
	}
}

// Returns `(list min-args max-args rt-name cap-or-nil)` for `ext-bytes-*` and `ffi-ext-bytes-wrap` builtins, else nil.
// local
func xaAirLRtBuiltinEb(hn any) any {
	if alEqual(hn, "ffi-ext-bytes-wrap") {
		return []any{1, 1, "rt_ffi_ext_bytes_wrap", "ffi"}
	} else if alEqual(hn, "ext-bytes-from-str") {
		return []any{1, 1, "rt_ext_bytes_from_str", nil}
	} else if alEqual(hn, "ext-bytes-len") {
		return []any{1, 1, "rt_ext_bytes_len", nil}
	} else if alEqual(hn, "ext-bytes-u8-at") {
		return []any{2, 2, "rt_ext_bytes_u8_at", nil}
	} else if alEqual(hn, "ext-bytes-u16-at") {
		return []any{2, 2, "rt_ext_bytes_u16_at", nil}
	} else if alEqual(hn, "ext-bytes-u32-at") {
		return []any{2, 2, "rt_ext_bytes_u32_at", nil}
	} else if alEqual(hn, "ext-bytes-i64-at") {
		return []any{2, 2, "rt_ext_bytes_i64_at", nil}
	} else if alEqual(hn, "ext-bytes-u64-at") {
		return []any{2, 2, "rt_ext_bytes_u64_at", nil}
	} else if alEqual(hn, "ext-bytes-slice") {
		return []any{3, 3, "rt_ext_bytes_slice", nil}
	} else if alEqual(hn, "ext-bytes-to-str") {
		return []any{3, 3, "rt_ext_bytes_to_str", nil}
	} else if alEqual(hn, "ext-bytes-crc32c") {
		return []any{4, 4, "rt_ext_bytes_crc32c", nil}
	} else if alEqual(hn, "ext-bytes-eq") {
		return []any{2, 2, "rt_ext_bytes_eq", nil}
	} else if alEqual(hn, "ext-bytes-eq-str-at") {
		return []any{3, 3, "rt_ext_bytes_eq_str_at", nil}
	} else if alEqual(hn, "ext-bytes-cmp-str-range") {
		return []any{4, 4, "rt_ext_bytes_cmp_str_range", nil}
	} else if alEqual(hn, "ext-bytes-f32-dot-at") {
		return []any{4, 4, "rt_ext_bytes_f32_dot_at", nil}
	} else if alEqual(hn, "ext-bytes-f32-l2-at") {
		return []any{4, 4, "rt_ext_bytes_f32_l2_at", nil}
	} else if alEqual(hn, "ext-bytes-f32-dot-batch") {
		return []any{9, 9, "rt_b_ext_bytes_f32_dot_batch", nil}
	} else if alEqual(hn, "ext-bytes-f32-certify-slab") {
		return []any{5, 5, "rt_b_ext_bytes_f32_certify_slab", nil}
	} else if alEqual(hn, "ext-bytes-f32-beam-search") {
		return []any{4, 4, "rt_b_ext_bytes_f32_beam_search", nil}
	} else {
		return nil
	}
}

// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `< 109` (`_`..`l`), else nil.
func xaAirLRtBuiltinLo(hn any) any {
	if alEqual(hn, "len") {
		return []any{1, 1, "rt_b_len", nil}
	} else if alEqual(hn, "length") {
		return []any{1, 1, "rt_b_length", nil}
	} else if alEqual(hn, "at") {
		return []any{2, 2, "rt_b_at", nil}
	} else if alEqual(hn, "elt") {
		return []any{2, 2, "rt_b_elt", nil}
	} else if alEqual(hn, "append") {
		return []any{0, -1, "rt_b_append", nil}
	} else if alEqual(hn, "assoc") {
		return []any{2, 2, "rt_b_assoc", nil}
	} else if alEqual(hn, "del") {
		return []any{2, 2, "rt_b_map_del", nil}
	} else if alEqual(hn, "has") {
		return []any{2, 2, "rt_b_map_has", nil}
	} else if alEqual(hn, "apply") {
		return []any{2, -1, "rt_b_apply", "dyn"}
	} else if alEqual(hn, "funcall") {
		return []any{1, -1, "rt_b_funcall", "dyn"}
	} else if alEqual(hn, "char-code") {
		return []any{1, 1, "rt_b_char_code", nil}
	} else if alEqual(hn, "int") {
		return []any{1, 1, "rt_b_int", nil}
	} else if alEqual(hn, "f64") {
		return []any{1, 1, "rt_b_f64", nil}
	} else if alEqual(hn, "f64->int") {
		return []any{1, 1, "rt_b_f64_to_int", nil}
	} else if alEqual(hn, "f64->str") {
		return []any{1, 1, "rt_b_f64_to_str", nil}
	} else if alEqual(hn, "f64+") {
		return []any{2, 2, "rt_b_f64_add", nil}
	} else if alEqual(hn, "f64-") {
		return []any{2, 2, "rt_b_f64_sub", nil}
	} else if alEqual(hn, "f64*") {
		return []any{2, 2, "rt_b_f64_mul", nil}
	} else if alEqual(hn, "f64/") {
		return []any{2, 2, "rt_b_f64_div", nil}
	} else if alEqual(hn, "f64sqrt") {
		return []any{1, 1, "rt_b_f64_sqrt", nil}
	} else if alEqual(hn, "f64-floor") {
		return []any{1, 1, "rt_b_f64_floor", nil}
	} else if alEqual(hn, "f64-ceil") {
		return []any{1, 1, "rt_b_f64_ceil", nil}
	} else if alEqual(hn, "f64-trunc") {
		return []any{1, 1, "rt_b_f64_trunc", nil}
	} else if alEqual(hn, "f64<") {
		return []any{2, 2, "rt_b_f64_lt", nil}
	} else if alEqual(hn, "f64>") {
		return []any{2, 2, "rt_b_f64_gt", nil}
	} else if alEqual(hn, "f64=") {
		return []any{2, 2, "rt_b_f64_eq", nil}
	} else if alEqual(hn, "format-sexp") {
		return []any{1, 1, "rt_b_format_sexp", nil}
	} else if alEqual(hn, "ffi-ptr-add") {
		return []any{2, 2, "rt_ffi_ptr_add", "ffi"}
	} else if alEqual(hn, "ffi-read-bytes") {
		return []any{2, 2, "rt_ffi_read_bytes", "ffi"}
	} else if alEqual(hn, "ffi-write-bytes") {
		return []any{3, 3, "rt_ffi_write_bytes", "ffi"}
	} else if alEqual(hn, "ffi-read-str") {
		return []any{2, 2, "rt_ffi_read_str", "ffi"}
	} else if alEqual(hn, "ffi-read-cstr") {
		return []any{2, 2, "rt_ffi_read_cstr", "ffi"}
	} else if alEqual(hn, "ffi-read-i64") {
		return []any{2, 2, "rt_ffi_read_i64", "ffi"}
	} else if alEqual(hn, "ffi-read-i64-fx") {
		return []any{2, 2, "rt_ffi_read_i64_fx", "ffi"}
	} else if alEqual(hn, "ffi-write-i64") {
		return []any{3, 3, "rt_ffi_write_i64", "ffi"}
	} else if alEqual(hn, "ffi-read-i32") {
		return []any{2, 2, "rt_ffi_read_i32", "ffi"}
	} else if alEqual(hn, "ffi-read-u32") {
		return []any{2, 2, "rt_ffi_read_u32", "ffi"}
	} else if alEqual(hn, "ffi-write-i32") {
		return []any{3, 3, "rt_ffi_write_i32", "ffi"}
	} else if alEqual(hn, "ffi-read-f64") {
		return []any{2, 2, "rt_ffi_read_f64", "ffi"}
	} else if alEqual(hn, "ffi-write-f64") {
		return []any{3, 3, "rt_ffi_write_f64", "ffi"}
	} else if alEqual(hn, "ffi-read-f32") {
		return []any{2, 2, "rt_ffi_read_f32", "ffi"}
	} else if alEqual(hn, "ffi-write-f32") {
		return []any{3, 3, "rt_ffi_write_f32", "ffi"}
	} else if alEqual(hn, "ffi-read-u32-be") {
		return []any{2, 2, "rt_ffi_read_u32_be", "ffi"}
	} else if alEqual(hn, "ffi-write-u32-be") {
		return []any{3, 3, "rt_ffi_write_u32_be", "ffi"}
	} else if alEqual(hn, "ffi-read-u64-be") {
		return []any{2, 2, "rt_ffi_read_u64_be", "ffi"}
	} else if alEqual(hn, "ffi-write-u64-be") {
		return []any{3, 3, "rt_ffi_write_u64_be", "ffi"}
	} else if alEqual(hn, "ffi-alloc-buf") {
		return []any{1, 1, "rt_ffi_alloc_buf", "ffi"}
	} else if alEqual(hn, "ffi-free-buf") {
		return []any{2, 2, "rt_ffi_free_buf", "ffi"}
	} else if alEqual(hn, "ffi-state-get") {
		return []any{0, 0, "rt_ffi_state_get", "ffi"}
	} else if alEqual(hn, "ffi-state-set") {
		return []any{1, 1, "rt_ffi_state_set", "ffi"}
	} else if alEqual(hn, "ffi-handle-new") {
		return []any{1, 1, "rt_ffi_handle_new", "ffi"}
	} else if alEqual(hn, "ffi-handle-get") {
		return []any{1, 1, "rt_ffi_handle_get", "ffi"}
	} else if alEqual(hn, "ffi-handle-set") {
		return []any{2, 2, "rt_ffi_handle_set", "ffi"}
	} else if alEqual(hn, "ffi-handle-take") {
		return []any{1, 1, "rt_ffi_handle_take", "ffi"}
	} else if alEqual(hn, "ffi-handle-put") {
		return []any{2, 2, "rt_ffi_handle_put", "ffi"}
	} else if alEqual(hn, "ffi-handle-poison") {
		return []any{1, 1, "rt_ffi_handle_poison", "ffi"}
	} else if alEqual(hn, "ffi-handle-free") {
		return []any{1, 1, "rt_ffi_handle_free", "ffi"}
	} else if alEqual(hn, "ffi-handle-valid-p") {
		return []any{1, 1, "rt_ffi_handle_valid_p", "ffi"}
	} else if alEqual(hn, "ffi-secret-alloc") {
		return []any{1, 1, "rt_ffi_secret_alloc", "ffi"}
	} else if alEqual(hn, "ffi-zeroize!") {
		return []any{2, 2, "rt_ffi_zeroize", "ffi"}
	} else if alEqual(hn, "ffi-read-u8") {
		return []any{2, 2, "rt_ffi_read_u8", "ffi"}
	} else if alEqual(hn, "ffi-write-u8") {
		return []any{3, 3, "rt_ffi_write_u8", "ffi"}
	} else if alEqual(hn, "ffi-memcpy") {
		return []any{3, 3, "rt_ffi_memcpy", "ffi"}
	} else if alEqual(hn, "ffi-memset") {
		return []any{3, 3, "rt_ffi_memset", "ffi"}
	} else if alEqual(hn, "ffi-find-json-special") {
		return []any{3, 3, "rt_ffi_find_json_special", "ffi"}
	} else if alEqual(hn, "ffi-skip-json-ws") {
		return []any{3, 3, "rt_ffi_skip_json_ws", "ffi"}
	} else if alEqual(hn, "ffi-span-eq") {
		return []any{3, 3, "rt_ffi_span_eq", "ffi"}
	} else if alEqual(hn, "ffi-copy-at") {
		return []any{5, 5, "rt_ffi_copy_at", "ffi"}
	} else if alEqual(hn, "ffi-scan-copy-json-str") {
		return []any{6, 6, "rt_ffi_scan_copy_json_str", "ffi"}
	} else if alEqual(hn, "ffi-parse-i64-to") {
		return []any{5, 5, "rt_ffi_parse_i64_to", "ffi"}
	} else if alEqual(hn, "ffi-parse-f64-to") {
		return []any{5, 5, "rt_ffi_parse_f64_to", "ffi"}
	} else if alEqual(hn, "ffi-memeq") {
		return []any{5, 5, "rt_ffi_memeq", "ffi"}
	} else if alEqual(hn, "ffi-read-leb128-to") {
		return []any{5, 5, "rt_ffi_read_leb128_to", "ffi"}
	} else if alEqual(hn, "ffi-read-zigzag-to") {
		return []any{5, 5, "rt_ffi_read_zigzag_to", "ffi"}
	} else if alEqual(hn, "ffi-read-zigzag-array") {
		return []any{5, 5, "rt_ffi_read_zigzag_array", "ffi"}
	} else if alEqual(hn, "ffi-write-leb128") {
		return []any{4, 4, "rt_ffi_write_leb128", "ffi"}
	} else if alEqual(hn, "ffi-write-zigzag") {
		return []any{4, 4, "rt_ffi_write_zigzag", "ffi"}
	} else if alEqual(hn, "ffi-write-i64-dec") {
		return []any{4, 4, "rt_ffi_write_i64_dec", "ffi"}
	} else if alEqual(hn, "ffi-write-zigzag-from") {
		return []any{5, 5, "rt_ffi_write_zigzag_from", "ffi"}
	} else if alEqual(hn, "ffi-write-zigzag-array") {
		return []any{5, 5, "rt_ffi_write_zigzag_array", "ffi"}
	} else if alEqual(hn, "ffi-read-f64-vec") {
		return []any{2, 2, "rt_ffi_read_f64_vec", "ffi"}
	} else if alEqual(hn, "ffi-read-f64-vec-into!") {
		return []any{3, 3, "rt_ffi_read_f64_vec_into", "ffi"}
	} else if alEqual(hn, "ffi-write-f64-vec") {
		return []any{3, 3, "rt_ffi_write_f64_vec", "ffi"}
	} else if alEqual(hn, "ffi-read-i64-vec") {
		return []any{2, 2, "rt_ffi_read_i64_vec", "ffi"}
	} else if alEqual(hn, "ffi-write-i64-vec") {
		return []any{3, 3, "rt_ffi_write_i64_vec", "ffi"}
	} else if alEqual(hn, "ffi-f64-dot-ptr") {
		return []any{3, 3, "rt_ffi_f64_dot_ptr", "ffi"}
	} else if alEqual(hn, "ffi-f64-dot-norm-ptr") {
		return []any{3, 3, "rt_ffi_f64_dot_norm_ptr", "ffi"}
	} else if alEqual(hn, "cli-args") {
		return []any{0, 0, "rt_b_cli_args", "io"}
	} else if alEqual(hn, "append-file") {
		return []any{2, 2, "rt_b_append_file", "fs-rw"}
	} else if alEqual(hn, "fd-open") {
		return []any{3, 3, "rt_b_fd_open", "fs-rw"}
	} else if alEqual(hn, "fd-close") {
		return []any{1, 1, "rt_b_fd_close", "fs-rw"}
	} else if alEqual(hn, "fd-size") {
		return []any{1, 1, "rt_b_fd_size", "fs-ro"}
	} else if alEqual(hn, "fd-pread") {
		return []any{3, 3, "rt_b_fd_pread", "fs-ro"}
	} else if alEqual(hn, "fd-pwrite") {
		return []any{3, 3, "rt_b_fd_pwrite", "fs-rw"}
	} else if alEqual(hn, "fd-write-append") {
		return []any{2, 2, "rt_b_fd_write_append", "fs-rw"}
	} else if alEqual(hn, "fd-pread-u8") {
		return []any{3, 3, "rt_b_fd_pread_u8", "fs-ro"}
	} else if alEqual(hn, "fd-pwrite-u8") {
		return []any{5, 5, "rt_b_fd_pwrite_u8", "fs-rw"}
	} else if alEqual(hn, "fd-pwrite-u8-slice") {
		return []any{5, 5, "rt_b_fd_pwrite_u8", "fs-rw"}
	} else if alEqual(hn, "crc32c-u8-vec") {
		return []any{4, 4, "rt_b_crc32c_u8_vec", nil}
	} else if alEqual(hn, "crc32c-str") {
		return []any{4, 4, "rt_b_crc32c_str", nil}
	} else if alEqual(hn, "crc32-ieee-u8-vec") {
		return []any{4, 4, "rt_b_crc32_ieee_u8_vec", nil}
	} else if alEqual(hn, "crc32-ieee-str") {
		return []any{4, 4, "rt_b_crc32_ieee_str", nil}
	} else if alEqual(hn, "adler32-update") {
		return []any{4, 4, "rt_b_adler32_update", nil}
	} else if alEqual(hn, "adler32-combine") {
		return []any{3, 3, "rt_b_adler32_combine", nil}
	} else if alEqual(hn, "fd-fdatasync") {
		return []any{1, 1, "rt_b_fd_fdatasync", "fs-rw"}
	} else if alEqual(hn, "fd-ftruncate") {
		return []any{2, 2, "rt_b_fd_ftruncate", "fs-rw"}
	} else if alEqual(hn, "fd-fallocate") {
		return []any{3, 3, "rt_b_fd_fallocate", "fs-rw"}
	} else if alEqual(hn, "fd-fallocate-keep-size") {
		return []any{3, 3, "rt_b_fd_fallocate_keep_size", "fs-rw"}
	} else if alEqual(hn, "fd-fsync-dir") {
		return []any{1, 1, "rt_b_fd_fsync_dir", "fs-rw"}
	} else if alEqual(hn, "fd-flock") {
		return []any{2, 2, "rt_b_fd_flock", "fs-rw"}
	} else if alEqual(hn, "fd-mmap-ro") {
		return []any{3, 3, "rt_b_fd_mmap_ro", "fs-ro"}
	} else if alEqual(hn, "fd-munmap") {
		return []any{1, 1, "rt_b_fd_munmap", "fs-ro"}
	} else if alEqual(hn, "fd-mmap-len") {
		return []any{1, 1, "rt_b_fd_mmap_len", "fs-ro"}
	} else if alEqual(hn, "fd-mmap-read-u8") {
		return []any{3, 3, "rt_b_fd_mmap_read_u8", "fs-ro"}
	} else if alEqual(hn, "fd-mmap-read-i64") {
		return []any{2, 2, "rt_b_fd_mmap_read_i64", "fs-ro"}
	} else if alEqual(hn, "fd-mmap-read-i64-vec") {
		return []any{3, 3, "rt_b_fd_mmap_read_i64_vec", "fs-ro"}
	} else if alEqual(hn, "fd-mmap-read-f64-vec") {
		return []any{3, 3, "rt_b_fd_mmap_read_f64_vec", "fs-ro"}
	} else if alEqual(hn, "fd-mmap-read-i32-vec") {
		return []any{3, 3, "rt_b_fd_mmap_read_i32_vec", "fs-ro"}
	} else if alEqual(hn, "fd-mmap-read-f32-vec") {
		return []any{3, 3, "rt_b_fd_mmap_read_f32_vec", "fs-ro"}
	} else if alEqual(hn, "bytes-crc32c") {
		return []any{3, 3, "rt_b_bytes_crc32c", nil}
	} else if alEqual(hn, "bytes-to-i64-vec") {
		return []any{3, 3, "rt_b_bytes_to_i64_vec", nil}
	} else if alEqual(hn, "bytes-to-f64-vec") {
		return []any{3, 3, "rt_b_bytes_to_f64_vec", nil}
	} else if alEqual(hn, "bytes-to-i32-vec") {
		return []any{3, 3, "rt_b_bytes_to_i32_vec", nil}
	} else if alEqual(hn, "bytes-to-f32-vec") {
		return []any{3, 3, "rt_b_bytes_to_f32_vec", nil}
	} else if alEqual(hn, "bytes-from-tvec") {
		return []any{3, 3, "rt_b_bytes_from_tvec", nil}
	} else if alEqual(hn, "i32-vec-filter-range") {
		return []any{5, 5, "rt_b_i32_vec_filter_range", nil}
	} else if alEqual(hn, "f64-vec-filter-sel") {
		return []any{5, 5, "rt_b_f64_vec_filter_sel", nil}
	} else if alEqual(hn, "i32-vec-hist") {
		return []any{4, 4, "rt_b_i32_vec_hist", nil}
	} else if alEqual(hn, "f64-vec-scatter-add") {
		return []any{5, 5, "rt_b_f64_vec_scatter_add", nil}
	} else if alEqual(hn, "i64-vec-radix-part8") {
		return []any{4, 4, "rt_b_i64_vec_radix_part8", nil}
	} else if alEqual(hn, "i32-vec-pack-cond") {
		return []any{7, 7, "rt_b_i32_vec_pack_cond", nil}
	} else if alEqual(hn, "i64-vec-count-distinct-sel") {
		return []any{2, 2, "rt_b_i64_vec_count_distinct_sel", nil}
	} else if alEqual(hn, "i64-vec-hash-sum") {
		return []any{4, 4, "rt_b_i64_vec_hash_sum", nil}
	} else if alEqual(hn, "f64-vec-mul-add1") {
		return []any{3, 3, "rt_b_f64_vec_mul_add1", nil}
	} else if alEqual(hn, "f64-vec-scatter-add2") {
		return []any{6, 6, "rt_b_f64_vec_scatter_add2", nil}
	} else if alEqual(hn, "i32-vec-filter-sel") {
		return []any{4, 4, "rt_b_i32_vec_filter_sel", nil}
	} else if alEqual(hn, "f64-vec-dot-sel") {
		return []any{3, 3, "rt_b_f64_vec_dot_sel", nil}
	} else if alEqual(hn, "i32-vec-mask-range") {
		return []any{5, 5, "rt_b_i32_vec_mask_range", nil}
	} else if alEqual(hn, "f64-vec-mask-filter") {
		return []any{6, 6, "rt_b_f64_vec_mask_filter", nil}
	} else if alEqual(hn, "f64-vec-mask-dot") {
		return []any{4, 4, "rt_b_f64_vec_mask_dot", nil}
	} else if alEqual(hn, "__xa_b_f64") {
		return []any{1, 1, "rt_b_f64", nil}
	} else if alEqual(hn, "__xa_slice_chk") {
		return []any{3, 3, "rt_slice_chk", nil}
	} else if alEqual(hn, "__xa_str_range_to_str") {
		return []any{3, 3, "rt_str_range_to_str", nil}
	} else if alEqual(hn, "__xa_str_range_to_sym") {
		return []any{3, 3, "rt_str_range_to_sym", nil}
	} else if alEqual(hn, "__xa_map_get_str_range") {
		return []any{4, 4, "rt_map_get_str_range", nil}
	} else if alEqual(hn, "__xa_str_range_eq") {
		return []any{4, 4, "rt_str_range_eq", nil}
	} else {
		return alOr(xaAirLRtBuiltinEb(hn), func() any { return xaAirLW13FpBuiltin(hn) })
	}
}

// Returns `(list min-args max-args rt-name cap-or-nil)` for `mut-bytes-*` builtins, else nil.
// local
func xaAirLRtBuiltinMb(hn any) any {
	if alEqual(hn, "mut-bytes-len") {
		return []any{1, 1, "rt_mut_bytes_len", nil}
	} else if alEqual(hn, "mut-bytes-u8-at") {
		return []any{2, 2, "rt_mut_bytes_u8_at", nil}
	} else if alEqual(hn, "mut-bytes-u16-at") {
		return []any{2, 2, "rt_mut_bytes_u16_at", nil}
	} else if alEqual(hn, "mut-bytes-u32-at") {
		return []any{2, 2, "rt_mut_bytes_u32_at", nil}
	} else if alEqual(hn, "mut-bytes-i64-at") {
		return []any{2, 2, "rt_mut_bytes_i64_at", nil}
	} else if alEqual(hn, "mut-bytes-set-u8!") {
		return []any{3, 3, "rt_mut_bytes_set_u8", nil}
	} else if alEqual(hn, "mut-bytes-set-u16!") {
		return []any{3, 3, "rt_mut_bytes_set_u16", nil}
	} else if alEqual(hn, "mut-bytes-set-u32!") {
		return []any{3, 3, "rt_mut_bytes_set_u32", nil}
	} else if alEqual(hn, "mut-bytes-set-i64!") {
		return []any{3, 3, "rt_mut_bytes_set_i64", nil}
	} else if alEqual(hn, "mut-bytes-fill!") {
		return []any{4, 4, "rt_mut_bytes_fill", nil}
	} else if alEqual(hn, "mut-bytes-copy-from!") {
		return []any{5, 5, "rt_mut_bytes_copy_from", nil}
	} else if alEqual(hn, "mut-bytes-swizzle4!") {
		return []any{6, 6, "rt_mut_bytes_swizzle4", nil}
	} else if alEqual(hn, "mut-bytes-color-conv!") {
		return []any{9, 9, "rt_mut_bytes_color_conv", nil}
	} else if alEqual(hn, "mut-bytes-png-unfilter-row!") {
		return []any{9, 9, "rt_mut_bytes_png_unfilter", nil}
	} else if alEqual(hn, "mut-bytes-yuv420-to-rgba!") {
		return []any{9, 9, "rt_mut_bytes_yuv420_to_rgba", nil}
	} else {
		return nil
	}
}

// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte in `109..114` (`m`..`r`), else nil.
func xaAirLRtBuiltinMid(hn any) any {
	if alTruthy(stringEqAt(hn, 0, "mut-bytes-")) {
		return xaAirLRtBuiltinMb(hn)
	} else if alEqual(hn, "nth") {
		return []any{2, 2, "rt_b_nth", nil}
	} else if alEqual(hn, "put") {
		return []any{3, 3, "rt_b_put", nil}
	} else if alEqual(hn, "reverse") {
		return []any{1, 1, "rt_b_reverse", nil}
	} else if alEqual(hn, "member") {
		return []any{2, 2, "rt_b_member", nil}
	} else if alEqual(hn, "make-map") {
		return []any{0, 0, "rt_b_make_map", nil}
	} else if alEqual(hn, "map-has") {
		return []any{2, 2, "rt_b_map_has", nil}
	} else if alEqual(hn, "map-del") {
		return []any{2, 2, "rt_b_map_del", nil}
	} else if alEqual(hn, "map-len") {
		return []any{1, 1, "rt_b_map_len", nil}
	} else if alEqual(hn, "map-keys") {
		return []any{1, 1, "rt_b_map_keys", nil}
	} else if alEqual(hn, "map-from-pairs") {
		return []any{1, 1, "rt_b_map_from_pairs", nil}
	} else if alEqual(hn, "map-merge") {
		return []any{2, 2, "rt_b_map_merge", nil}
	} else if alEqual(hn, "map-fold") {
		return []any{3, 3, "rt_b_map_fold", nil}
	} else if alEqual(hn, "number-to-string") {
		return []any{1, 1, "rt_b_number_to_string", nil}
	} else if alEqual(hn, "numberp") {
		return []any{1, 1, "rt_b_numberp", nil}
	} else if alEqual(hn, "parse-lisp") {
		return []any{1, 1, "rt_b_parse_lisp", nil}
	} else if alEqual(hn, "print") {
		return []any{0, -1, "rt_b_print", "io"}
	} else if alEqual(hn, "print-err") {
		return []any{0, -1, "rt_b_print_err", "io"}
	} else if alEqual(hn, "read-line") {
		return []any{0, 0, "rt_b_read_line", "io"}
	} else if alEqual(hn, "proc-spawn") {
		return []any{1, 1, "rt_b_proc_spawn", "exec"}
	} else if alEqual(hn, "proc-write") {
		return []any{2, 2, "rt_b_proc_write", "exec"}
	} else if alEqual(hn, "proc-read-line") {
		return []any{1, 1, "rt_b_proc_read_line", "exec"}
	} else if alEqual(hn, "proc-wait") {
		return []any{1, 1, "rt_b_proc_wait", "exec"}
	} else if alEqual(hn, "read-file") {
		return []any{1, 1, "rt_b_read_file", "fs-ro"}
	} else {
		return nil
	}
}

// Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `>= 115` (`s`..`z`), else nil.
func xaAirLRtBuiltinHi(hn any) any {
	if alEqual(hn, "str") {
		return []any{1, 1, "rt_b_str", nil}
	} else if alEqual(hn, "sym") {
		return []any{1, 1, "rt_b_sym", nil}
	} else if (alEqual(hn, "sub") || alEqual(hn, "substring")) {
		return []any{3, 3, "rt_b_substring", nil}
	} else if alEqual(hn, "symbol-to-string") {
		return []any{1, 1, "rt_b_symbol_to_string", nil}
	} else if alEqual(hn, "string-downcase") {
		return []any{1, 1, "rt_b_string_downcase", nil}
	} else if alEqual(hn, "string-to-symbol") {
		return []any{1, 1, "rt_b_string_to_symbol", nil}
	} else if alEqual(hn, "string-to-number") {
		return []any{1, 1, "rt_b_string_to_number", nil}
	} else if alEqual(hn, "string-ref") {
		return []any{2, 2, "rt_b_string_ref", nil}
	} else if alEqual(hn, "string-find") {
		return []any{3, 3, "rt_b_string_find", nil}
	} else if alEqual(hn, "string-eq-at") {
		return []any{3, 3, "rt_b_string_eq_at", nil}
	} else if alEqual(hn, "string-join") {
		return []any{2, 2, "rt_b_string_join", nil}
	} else if alEqual(hn, "sha256") {
		return []any{1, 1, "rt_b_sha256", nil}
	} else if alEqual(hn, "sys-argv") {
		return []any{0, 0, "rt_b_sys_argv", "io"}
	} else if alEqual(hn, "sys-time-ns") {
		return []any{0, 0, "rt_b_sys_time_ns", "io"}
	} else if alEqual(hn, "sys-wall-seconds") {
		return []any{0, 0, "rt_b_sys_wall_seconds", "io"}
	} else if alEqual(hn, "sys-random-bytes") {
		return []any{1, 1, "rt_b_sys_random_bytes", "fs-ro"}
	} else if alEqual(hn, "secret-slot-random") {
		return []any{1, 1, "rt_b_secret_slot_random", "fs-ro"}
	} else if alEqual(hn, "secret-slot-from-ffi") {
		return []any{2, 2, "rt_b_secret_slot_from_ffi", "ffi"}
	} else if alEqual(hn, "sys-fd-read-ptr") {
		return []any{3, 3, "rt_b_sys_fd_read_ptr", "io+ffi"}
	} else if alEqual(hn, "sys-fd-read-exact-ptr") {
		return []any{3, 3, "rt_b_sys_fd_read_exact_ptr", "io+ffi"}
	} else if alEqual(hn, "sys-fd-write-ptr") {
		return []any{3, 3, "rt_b_sys_fd_write_ptr", "io+ffi"}
	} else if alEqual(hn, "sys-fd-read-bytes") {
		return []any{2, 2, "rt_b_sys_fd_read_bytes", "io+fs-ro"}
	} else if alEqual(hn, "sys-fd-write-bytes") {
		return []any{4, 4, "rt_b_sys_fd_write_bytes", "io+fs-rw"}
	} else if alEqual(hn, "write-file") {
		return []any{2, 2, "rt_b_write_file", "fs-rw"}
	} else if alEqual(hn, "write-stdout") {
		return []any{1, 1, "rt_b_write_stdout", "io"}
	} else if alEqual(hn, "xa-try") {
		return []any{1, 1, "rt_b_xa_try", "try"}
	} else if alEqual(hn, "uring-probe") {
		return []any{0, 0, "rt_b_uring_probe", "fs-ro"}
	} else if alEqual(hn, "uring-batch-pwrite-sync") {
		return []any{4, 4, "rt_b_uring_batch_pwrite_sync", "fs-rw"}
	} else if alEqual(hn, "uring-batch-pread-u8") {
		return []any{3, 3, "rt_b_uring_batch_pread_u8", "fs-ro"}
	} else if alEqual(hn, "uring-open") {
		return []any{1, 1, "rt_b_uring_open", "fs-ro"}
	} else if alEqual(hn, "uring-close") {
		return []any{1, 1, "rt_b_uring_close", "fs-ro"}
	} else if alEqual(hn, "uring-ring-pwrite-sync") {
		return []any{5, 5, "rt_b_uring_ring_pwrite_sync", "fs-rw"}
	} else if alEqual(hn, "uring-ring-pread-u8") {
		return []any{4, 4, "rt_b_uring_ring_pread_u8", "fs-ro"}
	} else {
		return nil
	}
}

// Returns `(list min-args max-args rt-name cap-or-nil)` or nil, dispatched by first character before general fallback.
func xaAirLRtBuiltin(hn any) any {
	c0 := func() any { if (stringp(hn) && (alLen(hn) > 0)) { return alAt(hn, 0) }; return 0 }()
	hit := func() any {
		if (c0 < 109) {
			return xaAirLRtBuiltinLo(hn)
		} else if (c0 < 115) {
			return xaAirLRtBuiltinMid(hn)
		} else {
			return xaAirLRtBuiltinHi(hn)
		}
	}()
	if (!(hit == nil)) {
		return hit
	} else {
		bi := xaBuiltinInfo(hn)
		if (bi == nil) {
			return nil
		} else {
			ar := nth(0, bi)
			rt := nth(1, bi)
			rng := xaBuiltinArityRange(hn, ar)
			cap_2 := xaOpRequiredCap(hn)
			return []any{alHead(rng), alTail(rng), rt, cap_2}
		}
	}
}

// Left-fold a variadic arithmetic operator over evaluated SSA operands using binary AIR-H instructions.
func xaAirLFoldBinopLoop(op any, acc any, vnames any, st any) any {
	if (vnames == nil) {
		return alCons(acc, st)
	} else {
		r := xaAirLEmit1(
			"v",
			"val",
			op,
			[]any{[]any{alSym("var"), acc}, []any{alSym("var"), alHead(vnames)}},
			st,
		)
		return xaAirLFoldBinopLoop(op, alHead(r), alTail(vnames), alTail(r))
	}
}

// Fold the third and later operands of a direct +, - or * call, tagging each step `(attr vfold t)` so its cold path
// (rt_add2_fold / rt_sub2_fold / rt_mul2_fold) raises alien-eval's f64-fold diagnostic for a non-f64 operand.
func xaAirLFoldArithLoop(op any, acc any, vnames any, st any) any {
	if (vnames == nil) {
		return alCons(acc, st)
	} else {
		r := xaAirLEmit1Attrs(
			"v",
			"val",
			op,
			[]any{[]any{alSym("var"), acc}, []any{alSym("var"), alHead(vnames)}},
			[]any{[]any{"vfold", true}},
			st,
		)
		return xaAirLFoldArithLoop(op, alHead(r), alTail(vnames), alTail(r))
	}
}

// Left-fold a direct 2+ operand +, - or *: the first binary step is a plain AIR-H op (so (+ 1.5 2) still raises
// "Expected integer") and every later step continues the fold through xa-air-l-fold-arith-loop.
func xaAirLFoldArith(op any, vnames any, st any) any {
	r := xaAirLEmit1(
		"v",
		"val",
		op,
		[]any{[]any{alSym("var"), alHead(vnames)}, []any{alSym("var"), alHead(alTail(vnames))}},
		st,
	)
	return xaAirLFoldArithLoop(op, alHead(r), alTail(alTail(vnames)), alTail(r))
}

// Right-fold reversed evaluated element SSA values into a linked list via `h.cons` instructions.
func xaAirLBuildListLoop(revVs any, tailV any, st any) any {
	if (revVs == nil) {
		return alCons(tailV, st)
	} else {
		r := xaAirLEmit1(
			"p",
			"val",
			"h.cons",
			[]any{[]any{alSym("var"), alHead(revVs)}, []any{alSym("var"), tailV}},
			st,
		)
		return xaAirLBuildListLoop(alTail(revVs), alHead(r), alTail(r))
	}
}

// Sequentially insert evaluated key/value SSA pairs into a map via `h.map.put` instructions.
func xaAirLBuildMapLoop(vs any, curM any, st any) any {
	if (vs == nil) {
		return alCons(curM, st)
	} else {
		k := alHead(vs)
		v := nth(1, vs)
		r := xaAirLEmit1(
			"m",
			"val",
			"h.map.put",
			[]any{[]any{alSym("var"), curM}, []any{alSym("var"), k}, []any{alSym("var"), v}},
			st,
		)
		return xaAirLBuildMapLoop(alTail(alTail(vs)), alHead(r), alTail(r))
	}
}

// Validate parallel `let` bindings for syntactic well-formedness and duplicate variable names.
func xaAirLCheckLetBinds(bs any, seen any) any {
	if (bs == nil) {
		return xaAirOk(true)
	} else {
		bn := xaAirLLetBindName(alHead(bs))
		if (bn == nil) {
			return xaAirErr("air-lower: malformed let binding")
		} else {
			nm := alHead(bn)
			if alTruthy(xaSbHasP(nm, seen)) {
				return xaAirErr(alCat("air-lower: duplicate let binding ", nm))
			} else {
				return xaAirLCheckLetBinds(alTail(bs), xaSbPut(nm, true, seen))
			}
		}
	}
}

// Validate `mv-let`/`bind` target variable symbols, rejecting non-symbols and duplicates.
func xaAirLCheckMvVars(vars any, seen any) any {
	if (vars == nil) {
		return xaAirOk(true)
	} else {
		v := alHead(vars)
		if (!symbolp(v)) {
			return xaAirErr("air-lower: mv-let/bind target must be symbol")
		} else {
			nm := xaAirLVarSymStr(v)
			if (nm == nil) {
				return xaAirErr("air-lower: invalid mv-let/bind variable")
			} else if alTruthy(xaSbHasP(nm, seen)) {
				return xaAirErr(alCat("air-lower: duplicate mv-let/bind variable ", nm))
			} else {
				return xaAirLCheckMvVars(alTail(vars), xaSbPut(nm, true, seen))
			}
		}
	}
}

// Resolve an environment entry to its current SSA variable name, dereferencing `(mut key)` slots via state.
func xaAirLLookupVar(vh any, st any) any {
	if (pairp(vh) && alEq(alHead(vh), alSym("mut"))) {
		return xaSbGetVal(nth(1, vh), xaAirLStMutvals(st))
	} else {
		return vh
	}
}

// Bind a lexical variable in the environment, allocating a threaded `(mut key)` slot when the name is
// mutated by `__xa_setq`.
func xaAirLBindLex(nm any, ssaVar any, env any, st0 any) any {
	stD := func() any { if (xaAirLStDbg(st0) == nil) { return st0 }; return xaDwsLRecordLocal(st0, nm, ssaVar) }()
	st := func() any { if (xaAirLStFbip(stD) == nil) { return stD }; return xaAirLUniqBind(stD, nm, ssaVar) }()
	sq := xaAirLStSetqnames(st)
	if ((sq == nil) || (xaSbHasP(nm, sq) == nil)) {
		return alCons(xaSbPut(nm, ssaVar, env), st)
	} else {
		mid := xaAirLStMutid(st)
		mkey := alCat(nm, alCat("@", alStr(mid)))
		nenv := xaSbPut(nm, []any{alSym("mut"), mkey}, env)
		st1 := xaAirLStSetMut(
			st,
			xaAppendFast(xaAirLStMutkeys(st), []any{mkey}),
			xaSbPut(mkey, ssaVar, xaAirLStMutvals(st)),
			alWrap((mid + 1)),
		)
		return alCons(nenv, st1)
	}
}

// Commit all evaluated parallel `let` bindings into the lexical environment and mutable-variable state.
func xaAirLBindParallelEnvSt(pairs any, env any, st any) any {
	if (pairs == nil) {
		return alCons(env, st)
	} else {
		p := alHead(pairs)
		br := xaAirLBindLex(alHead(p), alTail(p), env, st)
		return xaAirLBindParallelEnvSt(alTail(pairs), alHead(br), alTail(br))
	}
}

// Bind `mv-let`/`bind` target variables to produced SSA values, threading mutable slots for `setq`-assigned names.
func xaAirLBindMvEnvSt(vars any, vnames any, env any, st any) any {
	if (vars == nil) {
		return alCons(env, st)
	} else {
		nm := xaAirLVarSymStr(alHead(vars))
		if (nm == nil) {
			return xaAirLBindMvEnvSt(alTail(vars), alTail(vnames), env, st)
		} else {
			br := xaAirLBindLex(nm, alHead(vnames), env, st)
			return xaAirLBindMvEnvSt(alTail(vars), alTail(vnames), alHead(br), alTail(br))
		}
	}
}

// Bind a list of `(name . ssa-var)` pairs directly into an immutable lexical environment.
func xaAirLBindParallelEnv(pairs any, env any) any {
	if (pairs == nil) {
		return env
	} else {
		p := alHead(pairs)
		return xaAirLBindParallelEnv(alTail(pairs), xaSbPut(alHead(p), alTail(p), env))
	}
}

// Bind target variable symbols to SSA value names directly into an immutable lexical environment.
func xaAirLBindMvEnv(vars any, vnames any, env any) any {
	if (vars == nil) {
		return env
	} else {
		nm := xaAirLVarSymStr(alHead(vars))
		if (nm == nil) {
			return xaAirLBindMvEnv(alTail(vars), alTail(vnames), env)
		} else {
			return xaAirLBindMvEnv(alTail(vars), alTail(vnames), xaSbPut(nm, alHead(vnames), env))
		}
	}
}

// Collect `(var <ssa>)` branch arguments for an ordered list of active mutable-variable keys.
func xaAirLMutBlkArgsKeys(mkeys any, mvals any, acc any) any {
	if (mkeys == nil) {
		return reverse(acc)
	} else {
		mv := xaSbGetVal(alHead(mkeys), mvals)
		return xaAirLMutBlkArgsKeys(
			alTail(mkeys),
			mvals,
			alCons([]any{alSym("var"), func() any { if (mv == nil) { return "" }; return mv }()}, acc),
		)
	}
}

// Collect implicit branch arguments for all currently active mutable variables in state.
func xaAirLMutBlkArgs(st any) any {
	mkeys := xaAirLStMutkeys(st)
	if (mkeys == nil) {
		return nil
	} else {
		return xaAirLMutBlkArgsKeys(mkeys, xaAirLStMutvals(st), nil)
	}
}

// Rebind active mutable-variable keys to the fresh SSA block parameters of a newly opened block.
func xaAirLPutMutParams(mkeys any, mpnames any, mvals any) any {
	if ((mkeys == nil) || (mpnames == nil)) {
		return mvals
	} else {
		return xaAirLPutMutParams(
			alTail(mkeys),
			alTail(mpnames),
			xaSbPut(alHead(mkeys), alHead(mpnames), mvals),
		)
	}
}

// Open a basic block and append fresh SSA block parameters for all active mutable variables.
func xaAirLOpenBlkMut(bname any, bparams any, battrs any, st any) any {
	mkeys := xaAirLStMutkeys(st)
	if (mkeys == nil) {
		return xaAirLOpenBlk(bname, bparams, battrs, st)
	} else {
		vr := xaAirLFreshValsLoop("mv_", xaListLen(mkeys), st, nil)
		mpnames := alHead(vr)
		st1 := alTail(vr)
		mparams := xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(mpnames, nil), nil)
		nmvals := xaAirLPutMutParams(mkeys, mpnames, xaAirLStMutvals(st1))
		st2 := xaAirLStSetMut(st1, mkeys, nmvals, xaAirLStMutid(st1))
		return xaAirLOpenBlk(bname, xaAppendFast(bparams, mparams), battrs, st2)
	}
}

// Build an unconditional `jump` terminator forwarding explicit arguments plus all active
// mutable-variable SSA values.
func xaAirLJumpTerm(target any, argVars any, st any) any {
	vargs := xaAirLMapVars(argVars, nil)
	margs := xaAirLMutBlkArgs(st)
	return xaAirMkTerm(
		"jump",
		[]any{
			[]any{
				alSym("blk-ref"),
				target,
				func() any { if (margs == nil) { return vargs }; return xaAppendFast(vargs, margs) }(),
			},
		},
		nil,
		nil,
	)
}

// Build a conditional `br` terminator forwarding all active mutable-variable SSA values along both branches.
func xaAirLBrTerm(cvar any, tBlk any, fBlk any, st any) any {
	margs := xaAirLMutBlkArgs(st)
	return xaAirMkTerm(
		"br",
		[]any{
			[]any{alSym("var"), cvar},
			[]any{alSym("blk-ref"), tBlk, margs},
			[]any{alSym("blk-ref"), fBlk, margs},
		},
		nil,
		nil,
	)
}

// Carry a known-struct proof (see `xa-air-l-sacc-note`) from SSA value `v` to its refinement `nv`.
func xaAirLSaccCopy(v any, nv any, st any) any {
	km := xaAirLNthOrNil(xaAirLStFbip(st), 2)
	hit := func() any { if (km == nil) { return nil }; return xaSbGetVal(xaAirLSaccKey(v), km) }()
	if pairp(hit) {
		return xaAirLStSetFbipAt(st, 2, xaSbPut(xaAirLSaccKey(nv), hit, km))
	} else {
		return st
	}
}

// Emit an `h.refine` flow-sensitive type narrowing instruction at a branch target and rebind the refined variable
// (the fixnum kind is the bare `fix` fact; every other predicate kind is a `(kind K)` fact). The refinement is the same
// object, so it inherits the variable's ownership and known-struct facts (`xa-air-l-s1-km-copy`): a raw f64/i64 struct
// parameter its own body-wrapping guard refines keeps its unchecked, unboxed field reads.
func xaAirLApplyRefine(bname any, refInfo any, env any, st any) any {
	if ((!(refInfo == nil)) && alEqual(bname, nth(0, refInfo))) {
		sym := nth(1, refInfo)
		origV := nth(2, refInfo)
		kind := nth(3, refInfo)
		rr := xaAirLEmit1(
			alCat(sym, "_r"),
			"val",
			"h.refine",
			[]any{
				[]any{alSym("var"), origV},
				[]any{
					alSym("imm-fact"),
					func() any { if alEqual(kind, "fix") { return "fix" }; return []any{"kind", kind} }(),
				},
			},
			st,
		)
		return alCons(xaSbPut(sym, alHead(rr), env), xaAirLRefineOwnCopy(sym, origV, alHead(rr), xaAirLS1KmCopy(origV, alHead(rr), alTail(rr))))
	} else {
		return alCons(env, st)
	}
}

// Emit `h.check` runtime guards for each non-nil parameter guard slot on a self-tail-call edge so
// recursive iterations enforce declared scalar parameter types identically to function entry. A descriptor
// with no single AIR kind (the `int` union) re-enforces through the same member chain function entry uses.
func xaAirLApplyPguardsLoop(vnames any, pguards any, st any, acc any) any {
	if ((vnames == nil) || (pguards == nil)) {
		return alCons(xaRevPrepend(acc, vnames), st)
	} else if (alHead(pguards) == nil) {
		return xaAirLApplyPguardsLoop(alTail(vnames), alTail(pguards), st, alCons(alHead(vnames), acc))
	} else if stringp(xaAirLGkExpand(alHead(pguards))) {
		r := xaAirLEmit1(
			"pg",
			"val",
			"h.check",
			[]any{
				[]any{alSym("imm-kind"), xaAirLGkExpand(alHead(pguards))},
				[]any{alSym("var"), alHead(vnames)},
			},
			st,
		)
		return xaAirLApplyPguardsLoop(alTail(vnames), alTail(pguards), alTail(r), alCons(alHead(r), acc))
	} else {
		r := xaAirLEmitOneRetguardNonopt(alHead(vnames), xaAirLGkExpand(alHead(pguards)), st)
		return xaAirLApplyPguardsLoop(alTail(vnames), alTail(pguards), alTail(r), alCons(alHead(r), acc))
	}
}

// Build a plain conditional `br` terminator without mutable-variable block arguments for local guard checks.
func xaAirLEmitBrPlain(cvar any, tBlk any, fBlk any) any {
	return xaAirMkTerm(
		"br",
		[]any{
			[]any{alSym("var"), cvar},
			[]any{alSym("blk-ref"), tBlk, nil},
			[]any{alSym("blk-ref"), fBlk, nil},
		},
		nil,
		nil,
	)
}

// Branch to `bok` iff `v` is a plain tag-5 boxed vector (subtag 104 only, rejecting raw structs 120/152), else `btr`.
// The vec-family test goes through `h.is`, whose own header read is lowered in H->L (so no AIR-H kind window
// applies), and the subtag read is taken through an `h.refine (kind vec)` justified by that test, keeping the
// `-5` offset in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint fact such as `(kind pair)`.
func xaAirLEmitPlainVecGuardBr(v any, bok any, btr any, st any) any {
	kr := xaAirLEmit1(
		"pvk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "vec"}, []any{alSym("var"), v}},
		st,
	)
	bh := xaAirLFreshBlk("pvh_", alTail(kr))
	st1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(kr), alHead(bh), btr), alTail(bh))
	st2 := xaAirLOpenBlk(alHead(bh), nil, nil, st1)
	vvr := xaAirLEmit1(
		"pvv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", "vec"}}},
		st2,
	)
	hdr := xaAirLEmit1(
		"pvhd",
		"i64",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), alHead(vvr)},
			[]any{alSym("imm-i"), -5},
		},
		alTail(vvr),
	)
	subr := xaAirLEmit1(
		"pvsb",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(hdr)}, []any{alSym("imm-i"), 248}},
		alTail(hdr),
	)
	i104 := xaAirLEmit1(
		"pv104",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 104}},
		alTail(subr),
	)
	return xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(i104), bok, btr), alTail(i104))
}

// Mint a guard's success block, reusing the caller's block when a union member supplies one.
func xaAirLGuardOkBlk(pfx any, bok0 any, st any) any {
	if (bok0 == nil) {
		return xaAirLFreshBlk(pfx, st)
	} else {
		return alCons(bok0, st)
	}
}

// Mint a guard's failure block: the caller's next-member block for a union member, else a private trap block.
func xaAirLGuardFailBlk(pfx any, bfail any, st any) any {
	if (bfail == nil) {
		return xaAirLFreshBlk(pfx, st)
	} else {
		return alCons(bfail, st)
	}
}

// Close a guard emitted in trapping mode by raising `Type error` on the cold failure block and opening the
// success block; a union member (non-nil `bfail`) leaves both blocks to the chain that owns them.
func xaAirLFinishGuardBlks(bok any, btr any, bfail any, st any) any {
	if (bfail == nil) {
		__th_1 := st
		__th_2 := xaAirLOpenBlk(btr, nil, []any{"cold"}, __th_1)
		__th_3 := xaAirLCloseBlk(xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "type"}}, nil, nil), __th_2)
		return xaAirLOpenBlk(bok, nil, nil, __th_3)
	} else {
		return st
	}
}

// Emit a runtime return guard validating a `(tuple ...)` plain boxed vector (subtag 104) of exact length `n`.
// `bok0`/`bfail` are nil for a standalone guard (own success block, trap on failure) and name the chain's
// blocks when this is one member of a `(or ...)` union guard.
func xaAirLEmitTupRetguard(v any, n any, bok0 any, bfail any, st any) any {
	bl := xaAirLFreshBlk("tgl_", st)
	okr := xaAirLGuardOkBlk("tgok_", bok0, alTail(bl))
	trr := xaAirLGuardFailBlk("tgtr_", bfail, alTail(okr))
	bok := alHead(okr)
	btr := alHead(trr)
	if (n == nil) {
		__th_1 := xaAirLEmitPlainVecGuardBr(v, bok, btr, alTail(trr))
		__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
		return alCons(v, __th_2)
	} else {
		st1 := xaAirLEmitPlainVecGuardBr(v, alHead(bl), btr, alTail(trr))
		st2 := xaAirLOpenBlk(alHead(bl), nil, nil, st1)
		vvr := xaAirLEmit1(
			"tgv",
			"val",
			"h.refine",
			[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", "vec"}}},
			st2,
		)
		lnr := xaAirLEmit1(
			"tgln",
			"i64",
			"l.load",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), alHead(vvr)},
				[]any{alSym("imm-i"), 3},
			},
			alTail(vvr),
		)
		lck := xaAirLEmit1(
			"tglk",
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(lnr)}, []any{alSym("imm-i"), n}},
			alTail(lnr),
		)
		__th_1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(lck), bok, btr), alTail(lck))
		__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
		return alCons(alHead(vvr), __th_2)
	}
}

// Emit a runtime return guard validating a Wave-T9B length-indexed typed vector (`f64-vec` .. `u8-vec`) of
// exact length `n`: the AIR kind test, then the element count the header stores at +3. The count load runs on
// the refined value, so its offset stays inside that kind's layout window for `xa-air-verify-mod`.
// `bok0`/`bfail` are nil for a standalone guard and name the chain's blocks inside a `(or ...)` union guard.
func xaAirLEmitTvecRetguard(v any, kind any, n any, bok0 any, bfail any, st any) any {
	bl := xaAirLFreshBlk("tvl_", st)
	okr := xaAirLGuardOkBlk("tvok_", bok0, alTail(bl))
	trr := xaAirLGuardFailBlk("tvtr_", bfail, alTail(okr))
	bok := alHead(okr)
	btr := alHead(trr)
	kr := xaAirLEmit1(
		"tvk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), kind}, []any{alSym("var"), v}},
		alTail(trr),
	)
	st1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(kr), alHead(bl), btr), alTail(kr))
	st2 := xaAirLOpenBlk(alHead(bl), nil, nil, st1)
	vvr := xaAirLEmit1(
		"tvv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", kind}}},
		st2,
	)
	lnr := xaAirLEmit1(
		"tvln",
		"i64",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), alHead(vvr)},
			[]any{alSym("imm-i"), 3},
		},
		alTail(vvr),
	)
	lck := xaAirLEmit1(
		"tvlk",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(lnr)}, []any{alSym("imm-i"), n}},
		alTail(lnr),
	)
	__th_1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(lck), bok, btr), alTail(lck))
	__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
	return alCons(alHead(vvr), __th_2)
}

// Emit a runtime guard validating an ADT value: a plain boxed vector whose slot-0 fixnum tag lies in
// `[base, base + nvars)`. Returns the `vec`-refined value so field reads inside the guarded region stay in bounds.
func xaAirLEmitAdtRetguard(v any, base any, nvars any, bok0 any, bfail any, st any) any {
	bl := xaAirLFreshBlk("agl_", st)
	bt := xaAirLFreshBlk("agt_", alTail(bl))
	blo := xaAirLFreshBlk("aglo_", alTail(bt))
	bhi := xaAirLFreshBlk("aghi_", alTail(blo))
	okr := xaAirLGuardOkBlk("agok_", bok0, alTail(bhi))
	trr := xaAirLGuardFailBlk("agtr_", bfail, alTail(okr))
	bok := alHead(okr)
	btr := alHead(trr)
	st1 := xaAirLEmitPlainVecGuardBr(v, alHead(bl), btr, alTail(trr))
	st2 := xaAirLOpenBlk(alHead(bl), nil, nil, st1)
	vvr := xaAirLEmit1(
		"agv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", "vec"}}},
		st2,
	)
	lnr := xaAirLEmit1(
		"agln",
		"i64",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), alHead(vvr)},
			[]any{alSym("imm-i"), 3},
		},
		alTail(vvr),
	)
	lck := xaAirLEmit1(
		"aglk",
		"b1",
		"l.ge",
		[]any{[]any{alSym("var"), alHead(lnr)}, []any{alSym("imm-i"), 1}},
		alTail(lnr),
	)
	st3 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(lck), alHead(bt), btr), alTail(lck))
	st4 := xaAirLOpenBlk(alHead(bt), nil, nil, st3)
	t0r := xaAirLEmit1(
		"agtg",
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(vvr)},
			[]any{alSym("imm-i"), 11},
		},
		st4,
	)
	fkr := xaAirLEmit1(
		"agfk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "fix"}, []any{alSym("var"), alHead(t0r)}},
		alTail(t0r),
	)
	st5 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(fkr), alHead(blo), btr), alTail(fkr))
	st6 := xaAirLOpenBlk(alHead(blo), nil, nil, st5)
	tfr := xaAirLEmit1(
		"agtf",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), alHead(t0r)}, []any{alSym("imm-fact"), "fix"}},
		st6,
	)
	cbr := xaAirLEmitInt(base, alTail(tfr))
	g1r := xaAirLEmit1(
		"agg1",
		"b1",
		"h.fx.ge",
		[]any{[]any{alSym("var"), alHead(tfr)}, []any{alSym("var"), alHead(cbr)}},
		alTail(cbr),
	)
	st7 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(g1r), alHead(bhi), btr), alTail(g1r))
	st8 := xaAirLOpenBlk(alHead(bhi), nil, nil, st7)
	cer := xaAirLEmitInt(alWrap((base + nvars)), st8)
	g2r := xaAirLEmit1(
		"agg2",
		"b1",
		"h.fx.lt",
		[]any{[]any{alSym("var"), alHead(tfr)}, []any{alSym("var"), alHead(cer)}},
		alTail(cer),
	)
	__th_1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(g2r), bok, btr), alTail(g2r))
	__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
	return alCons(alHead(vvr), __th_2)
}

// Emit a runtime guard validating a boxed (`struct`) or raw (`raw-f64-struct` / `raw-i64-struct`) struct value:
// its kind, its exact field count, and its slot-0 tag symbol. The field reads go through an `h.refine` justified
// by the kind test just branched on, so the header and slot offsets stay in bounds for `xa-air-verify-mod` even
// when `v` still carries a disjoint fact such as `(kind pair)` (a union member sees exactly that).
func xaAirLEmitStructRetguard(v any, gk any, bok0 any, bfail any, st any) any {
	isBoxed := alEq(alHead(gk), alSym("struct"))
	kstr := func() any {
		if alEq(alHead(gk), alSym("raw-f64-struct")) {
			return "raw-f64-struct"
		} else if alEq(alHead(gk), alSym("raw-i64-struct")) {
			return "raw-i64-struct"
		} else {
			return "vec"
		}
	}()
	nf := nth(1, gk)
	tsymStr := nth(2, gk)
	bl := xaAirLFreshBlk("sgl_", st)
	bt := xaAirLFreshBlk("sgt_", alTail(bl))
	okr := xaAirLGuardOkBlk("sgok_", bok0, alTail(bt))
	trr := xaAirLGuardFailBlk("sgtr_", bfail, alTail(okr))
	bok := alHead(okr)
	btr := alHead(trr)
	st1 := func() any {
		if alTruthy(isBoxed) {
			return xaAirLEmitPlainVecGuardBr(v, alHead(bl), btr, alTail(trr))
		} else {
			kr := xaAirLEmit1(
				"sgk",
				"b1",
				"h.is",
				[]any{[]any{alSym("imm-kind"), kstr}, []any{alSym("var"), v}},
				alTail(trr),
			)
			return xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(kr), alHead(bl), btr), alTail(kr))
		}
	}()
	st2 := xaAirLOpenBlk(alHead(bl), nil, nil, st1)
	vvr := xaAirLEmit1(
		"sgv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", kstr}}},
		st2,
	)
	sv := alHead(vvr)
	rawP := (!(alEq(alHead(gk), alSym("struct"))))
	lck := func() any {
		if alTruthy(rawP) {
			hdr := xaAirLEmit1(
				"sghd",
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), sv}, []any{alSym("imm-i"), -5}},
				alTail(vvr),
			)
			szr := xaAirLEmit1(
				"sgsz",
				"i64",
				"l.shr",
				[]any{[]any{alSym("var"), alHead(hdr)}, []any{alSym("imm-i"), 8}},
				alTail(hdr),
			)
			return xaAirLEmit1(
				"sglk",
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(szr)}, []any{alSym("imm-i"), alWrap((8 * alWrap((nf + 2))))}},
				alTail(szr),
			)
		} else {
			lnr := xaAirLEmit1(
				"sgln",
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), sv}, []any{alSym("imm-i"), 3}},
				alTail(vvr),
			)
			return xaAirLEmit1(
				"sglk",
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(lnr)}, []any{alSym("imm-i"), alWrap((nf + 1))}},
				alTail(lnr),
			)
		}
	}()
	st3 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(lck), alHead(bt), btr), alTail(lck))
	st4 := xaAirLOpenBlk(alHead(bt), nil, nil, st3)
	t0r := xaAirLEmit1(
		"sgt0",
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), sv},
			[]any{alSym("imm-i"), func() any { if alTruthy(rawP) { return 3 }; return 11 }()},
		},
		st4,
	)
	tgr := xaAirLQuoteEval(alSym(tsymStr), alTail(t0r))
	tck := xaAirLEmit1(
		"sgtk",
		"b1",
		"h.eq",
		[]any{[]any{alSym("var"), alHead(t0r)}, []any{alSym("var"), alHead(tgr)}},
		alTail(tgr),
	)
	__th_1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(tck), bok, btr), alTail(tck))
	__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
	return alCons(sv, __th_2)
}

// Emit one non-optional return-type guard (scalar `h.check`, boxed/raw struct, ADT, `pvec`, `tup`, or `(or ...)`
// union) on `v`; a nested `(opt ...)` descriptor goes back through the nullable wrapper.
func xaAirLEmitOneRetguardNonopt(v any, gk0 any, st any) any {
	gk := xaAirLGkExpand(gk0)
	if stringp(gk) {
		return xaAirLEmit1(
			"rg",
			"val",
			"h.check",
			[]any{[]any{alSym("imm-kind"), gk}, []any{alSym("var"), v}},
			st,
		)
	} else if alTruthy(xaAirLGkOrP(gk)) {
		return xaAirLEmitOrRetguard(v, alTail(gk), st)
	} else if (pairp(gk) && alEq(alHead(gk), alSym("opt"))) {
		return xaAirLEmitOneRetguard(v, gk, st)
	} else if (pairp(gk) && alEq(alHead(gk), alSym("adt"))) {
		return xaAirLEmitAdtRetguard(v, nth(1, gk), nth(2, gk), nil, nil, st)
	} else if (pairp(gk) &&
		(alEq(alHead(gk), alSym("struct")) ||
			alEq(alHead(gk), alSym("raw-f64-struct")) ||
			alEq(alHead(gk), alSym("raw-i64-struct")))) {
		return xaAirLEmitStructRetguard(v, gk, nil, nil, st)
	} else if (pairp(gk) && alEq(alHead(gk), alSym("pvec"))) {
		return xaAirLEmitPvecRetguard(v, nil, nil, st)
	} else if (pairp(gk) && alEq(alHead(gk), alSym("tup"))) {
		return xaAirLEmitTupRetguard(v, nth(1, gk), nil, nil, st)
	} else if alTruthy(xaAirLGkTvecP(gk)) {
		return xaAirLEmitTvecRetguard(v, nth(1, gk), nth(2, gk), nil, nil, st)
	} else if alTruthy(xaAirLGkSymlitP(gk)) {
		return xaAirLEmitSymlitRetguard(v, nth(1, gk), nil, nil, st)
	} else if alTruthy(xaAirLGkRecP(gk)) {
		return xaAirLEmitRecRetguard(v, nth(2, gk), nil, nil, st)
	} else {
		return alCons(v, st)
	}
}

// True for a Wave-T12 singleton symbol guard descriptor `(symlit "<name>")`. Carrying it as a first-class return
// guard (not a body-wrapping `let`) keeps self and same-guard tail calls in tail position.
func xaAirLGkSymlitP(gk any) any {
	return (pairp(gk) && alEq(alHead(gk), alSym("symlit")) && pairp(alTail(gk)) && stringp(nth(1, gk)))
}

// Emit a singleton symbol guard: `v` must be `eq` to the interned symbol `nm`, so a wrong symbol and every
// non-symbol fail. `bok0`/`bfail` are nil for a standalone trapping guard and name the chain's blocks when this
// is one member of a `(or ...)` union guard.
func xaAirLEmitSymlitRetguard(v any, nm any, bok0 any, bfail any, st any) any {
	okr := xaAirLGuardOkBlk("ylok_", bok0, st)
	trr := xaAirLGuardFailBlk("yltr_", bfail, alTail(okr))
	bok := alHead(okr)
	btr := alHead(trr)
	sr := xaAirLEmitSym(nm, alTail(trr))
	ck := xaAirLEmit1(
		"ylk",
		"b1",
		"h.eq",
		[]any{[]any{alSym("var"), v}, []any{alSym("var"), alHead(sr)}},
		alTail(sr),
	)
	__th_1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(ck), bok, btr), alTail(ck))
	__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
	return alCons(v, __th_2)
}

// True for a Wave-T15 record guard descriptor `(rec "<canon>" "<predicate>")`. Equality of two descriptors compares
// the full canonical shape, so a self or same-record tail call stays a direct tail call.
func xaAirLGkRecP(gk any) any {
	return (pairp(gk) &&
		alEq(alHead(gk), alSym("rec")) &&
		pairp(alTail(gk)) &&
		stringp(nth(1, gk)) &&
		pairp(alTail(alTail(gk))) &&
		stringp(nth(2, gk)))
}

// Emit a record guard: one call to the unit's pure predicate `pname`, which tests `mapp`, the declared keys and
// field values and closed-record exactness; a nil answer fails. `bok0`/`bfail` are nil for a standalone trapping
// guard and name the chain's blocks inside a `(or ...)` / `(opt ...)` guard.
func xaAirLEmitRecRetguard(v any, pname any, bok0 any, bfail any, st any) any {
	okr := xaAirLGuardOkBlk("rcok_", bok0, st)
	trr := xaAirLGuardFailBlk("rctr_", bfail, alTail(okr))
	bok := alHead(okr)
	btr := alHead(trr)
	cr := xaAirLEmit1(
		"rcc",
		"val",
		"call",
		[]any{[]any{alSym("imm-sym"), pname}, []any{alSym("var"), v}},
		alTail(trr),
	)
	nr := xaAirLEmit1("rcn", "b1", "h.null?", []any{[]any{alSym("var"), alHead(cr)}}, alTail(cr))
	__th_1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(nr), btr, bok), alTail(nr))
	__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
	return alCons(v, __th_2)
}

// True for a union guard descriptor `(cons 'or members)`: the value must satisfy at least one member.
func xaAirLGkOrP(gk any) any {
	return (pairp(gk) && alEq(alHead(gk), alSym("or")))
}

// True for the `int` guard descriptor (spelled `int` or `integer` in source): the Alien integer type, whose
// values are the 61-bit tagged fixnums and the heap BigInts alike, never an `f64`. It is kept as a descriptor
// string rather than an AIR kind because no single header kind covers both representations, so the closed-world
// analysis can still reason about it while `xa-air-l-gk-expand` turns it into a test at every emission site.
func xaAirLGkIntP(gk any) any {
	return (stringp(gk) && (alEqual(gk, "int") || alEqual(gk, "integer")))
}

// Expand a scalar guard descriptor into one an emitter can lower directly: `int` becomes the `(or fix bigint)`
// union matching `integerp` (a BigInt argument must never trap), `num` the `number` kind matching `numberp`
// (fixnum, BigInt or `f64`), and every other descriptor passes through untouched. Both expansions use only
// kinds `h.is` already lowers, so x86-64 and AArch64, `-O1` and `-O2` enforce the identical test.
func xaAirLGkExpand(gk any) any {
	if alTruthy(xaAirLGkIntP(gk)) {
		return []any{alSym("or"), "fix", "bigint"}
	} else if (stringp(gk) && alEqual(gk, "num")) {
		return "number"
	} else {
		return gk
	}
}

// True for the kinds the `int` guard accepts: a tagged fixnum, a heap BigInt, or the union `"int"` (never `f64`).
func xaAirLIntKindP(k any) any {
	return (alEqual(k, "fix") || alEqual(k, "bigint") || alEqual(k, "int"))
}

// True for the head symbol of a composite guard descriptor, so a descriptor carried as the cdr of a dotted
// `(cons 'opt inner)` is recognized as the whole inner descriptor and never read as a one-element list.
func xaAirLGkHeadP(h any) any {
	return (alEq(h, alSym("or")) ||
		alEq(h, alSym("opt")) ||
		alEq(h, alSym("pvec")) ||
		alEq(h, alSym("tup")) ||
		alEq(h, alSym("adt")) ||
		alEq(h, alSym("tvec")) ||
		alEq(h, alSym("symlit")) ||
		alEq(h, alSym("rec")) ||
		alEq(h, alSym("struct")) ||
		alEq(h, alSym("raw-f64-struct")) ||
		alEq(h, alSym("raw-i64-struct")))
}

// Inner descriptor of a nullable guard descriptor, accepting the canonical `(list 'opt inner)` spelling and the
// dotted `(cons 'opt inner)` one a normalized `(? T)` type carries.
func xaAirLGkOptInner(gk any) any {
	d := alTail(gk)
	if (!pairp(d)) {
		return d
	} else if alTruthy(xaAirLGkHeadP(alHead(d))) {
		return d
	} else if (alTail(d) == nil) {
		return alHead(d)
	} else {
		return d
	}
}

// True for an AIR kind name `h.is` can test (exactly the names `xa-air-h2l-kind-spec` lowers); an unknown name
// would lower to a constant-false test, so a guard naming one is elided instead of rejecting every value.
func xaAirLKindTestableP(k any) any {
	return (stringp(k) && (!(xaAirH2lKindSpec(k) == nil)))
}

// Emit an unconditional jump to `blk`, used when a guard descriptor carries no runtime check.
func xaAirLEmitGuardJump(v any, blk any, st any) any {
	return alCons(v, xaAirLCloseBlk(xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), blk, nil}}, nil, nil), st))
}

// Emit a scalar kind test on `v` branching to `bok` or `bfail` (the non-trapping `h.is` form of `h.check`).
func xaAirLEmitKindTestBr(v any, k any, bok any, bfail any, st any) any {
	if (xaAirLKindTestableP(k) == nil) {
		return xaAirLEmitGuardJump(v, bok, st)
	} else {
		kr := xaAirLEmit1("mgk", "b1", "h.is", []any{[]any{alSym("imm-kind"), k}, []any{alSym("var"), v}}, st)
		return alCons(v, xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(kr), bok, bfail), alTail(kr)))
	}
}

// Emit a nullable guard test: `nil` short-circuits to `bok`, any other value must satisfy `inner`.
func xaAirLEmitOptTestBr(v any, inner any, bok any, bfail any, st any) any {
	knil := xaAirLEmit1("ogn", "b1", "h.null?", []any{[]any{alSym("var"), v}}, st)
	bchk := xaAirLFreshBlk("ogc_", alTail(knil))
	st1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(knil), bok, alHead(bchk)), alTail(bchk))
	return xaAirLEmitGuardTestBr(v, inner, bok, bfail, xaAirLOpenBlk(alHead(bchk), nil, nil, st1))
}

// Emit one guard descriptor as a test on `v` branching to `bok` (passes) or `bfail` (fails), never trapping:
// the building block union members chain through. An unrecognized descriptor jumps to `bok` (no check).
func xaAirLEmitGuardTestBr(v any, gk0 any, bok any, bfail any, st any) any {
	gk := xaAirLGkExpand(gk0)
	if alEqual(gk, 1) {
		return xaAirLEmitKindTestBr(v, "fix", bok, bfail, st)
	} else if stringp(gk) {
		return xaAirLEmitKindTestBr(v, gk, bok, bfail, st)
	} else if (!pairp(gk)) {
		return xaAirLEmitGuardJump(v, bok, st)
	} else if alEq(alHead(gk), alSym("or")) {
		return xaAirLEmitOrMembersBr(v, alTail(gk), bok, bfail, st)
	} else if alEq(alHead(gk), alSym("opt")) {
		return xaAirLEmitOptTestBr(v, xaAirLGkOptInner(gk), bok, bfail, st)
	} else if alEq(alHead(gk), alSym("adt")) {
		return xaAirLEmitAdtRetguard(v, nth(1, gk), nth(2, gk), bok, bfail, st)
	} else if (alEq(alHead(gk), alSym("struct")) ||
		alEq(alHead(gk), alSym("raw-f64-struct")) ||
		alEq(alHead(gk), alSym("raw-i64-struct"))) {
		return xaAirLEmitStructRetguard(v, gk, bok, bfail, st)
	} else if alEq(alHead(gk), alSym("pvec")) {
		return xaAirLEmitPvecRetguard(v, bok, bfail, st)
	} else if alEq(alHead(gk), alSym("tup")) {
		return xaAirLEmitTupRetguard(v, nth(1, gk), bok, bfail, st)
	} else if alEq(alHead(gk), alSym("tvec")) {
		return xaAirLEmitTvecRetguard(v, nth(1, gk), nth(2, gk), bok, bfail, st)
	} else if alTruthy(xaAirLGkSymlitP(gk)) {
		return xaAirLEmitSymlitRetguard(v, nth(1, gk), bok, bfail, st)
	} else if alTruthy(xaAirLGkRecP(gk)) {
		return xaAirLEmitRecRetguard(v, nth(2, gk), bok, bfail, st)
	} else {
		return xaAirLEmitGuardJump(v, bok, st)
	}
}

// Emit a short-circuiting chain of union member tests: the first member that accepts `v` jumps to `bok`, and
// the last member's failure falls through to `bfail`. An empty member list carries no check.
func xaAirLEmitOrMembersBr(v any, ms any, bok any, bfail any, st any) any {
	if (ms == nil) {
		return xaAirLEmitGuardJump(v, bok, st)
	} else if (alTail(ms) == nil) {
		return xaAirLEmitGuardTestBr(v, alHead(ms), bok, bfail, st)
	} else {
		bn := xaAirLFreshBlk("orn_", st)
		r := xaAirLEmitGuardTestBr(v, alHead(ms), bok, alHead(bn), alTail(bn))
		return xaAirLEmitOrMembersBr(v, alTail(ms), bok, bfail, xaAirLOpenBlk(alHead(bn), nil, nil, alTail(r)))
	}
}

// Emit a refined `(or "fix" "bigint")` (`int`) guard joining `h.refine fix` and `h.refine bigint` into a
// block parameter so H->L multi-pred kind inference proves `"int"` (non-string) without extra runtime checks.
func xaAirLEmitIntRetguard(v any, st any) any {
	bf := xaAirLFreshBlk("orfx_", st)
	bn := xaAirLFreshBlk("orn_", alTail(bf))
	bb := xaAirLFreshBlk("orbg_", alTail(bn))
	bok := xaAirLFreshBlk("orok_", alTail(bb))
	btr := xaAirLFreshBlk("ortr_", alTail(bok))
	vr := xaAirLFreshVal("ori_", alTail(btr))
	kf := xaAirLEmit1(
		"mgk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "fix"}, []any{alSym("var"), v}},
		alTail(vr),
	)
	st1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(kf), alHead(bf), alHead(bn)), alTail(kf))
	rf := xaAirLEmit1(
		"rfx",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), "fix"}},
		xaAirLOpenBlk(alHead(bf), nil, nil, st1),
	)
	st2 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alHead(bok), []any{[]any{alSym("var"), alHead(rf)}}}},
			nil,
			nil,
		),
		alTail(rf),
	)
	kb := xaAirLEmit1(
		"mgk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "bigint"}, []any{alSym("var"), v}},
		xaAirLOpenBlk(alHead(bn), nil, nil, st2),
	)
	st3 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(kb), alHead(bb), alHead(btr)), alTail(kb))
	rb := xaAirLEmit1(
		"rbg",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", "bigint"}}},
		xaAirLOpenBlk(alHead(bb), nil, []any{"cold"}, st3),
	)
	st4 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alHead(bok), []any{[]any{alSym("var"), alHead(rb)}}}},
			nil,
			nil,
		),
		alTail(rb),
	)
	__th_1 := st4
	__th_2 := xaAirLOpenBlk(alHead(btr), nil, []any{"cold"}, __th_1)
	__th_3 := xaAirLCloseBlk(xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "type"}}, nil, nil), __th_2)
	__th_4 := xaAirLOpenBlk(alHead(bok), []any{[]any{alHead(vr), "val", nil}}, nil, __th_3)
	return alCons(alHead(vr), __th_4)
}

// Emit a union return guard: `v` must satisfy at least one member descriptor, else it raises `Type error`.
// The result keeps the unrefined value because each member proves a different kind on its own edge.
func xaAirLEmitOrRetguard(v any, ms any, st any) any {
	if (alEqual(ms, []any{"fix", "bigint"}) || alEqual(ms, []any{"bigint", "fix"})) {
		return xaAirLEmitIntRetguard(v, st)
	} else {
		bok := xaAirLFreshBlk("orok_", st)
		btr := xaAirLFreshBlk("ortr_", alTail(bok))
		r := xaAirLEmitOrMembersBr(v, ms, alHead(bok), alHead(btr), alTail(btr))
		__th_1 := alTail(r)
		__th_2 := xaAirLOpenBlk(alHead(btr), nil, []any{"cold"}, __th_1)
		__th_3 := xaAirLCloseBlk(xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "type"}}, nil, nil), __th_2)
		__th_4 := xaAirLOpenBlk(alHead(bok), nil, nil, __th_3)
		return alCons(v, __th_4)
	}
}

// Emit one return-type guard on `v`, handling optional `(? T)` (`(opt inner-gk)`) by short-circuiting `nil`.
func xaAirLEmitOneRetguard(v any, gk any, st any) any {
	if (pairp(gk) && alEq(alHead(gk), alSym("opt"))) {
		knil := xaAirLEmit1("ogn", "b1", "h.null?", []any{[]any{alSym("var"), v}}, st)
		bchk := xaAirLFreshBlk("ogc_", alTail(knil))
		bok := xaAirLFreshBlk("ogok_", alTail(bchk))
		st1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(knil), alHead(bok), alHead(bchk)), alTail(bok))
		st2 := xaAirLOpenBlk(alHead(bchk), nil, nil, st1)
		ir := xaAirLEmitOneRetguardNonopt(v, xaAirLGkOptInner(gk), st2)
		__th_1 := xaAirLCloseBlk(
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), alHead(bok), nil}}, nil, nil),
			alTail(ir),
		)
		__th_2 := xaAirLOpenBlk(alHead(bok), nil, nil, __th_1)
		return alCons(v, __th_2)
	} else {
		return xaAirLEmitOneRetguardNonopt(v, gk, st)
	}
}

// Emit a full AIR-H return guard validating all `xa-pvec-ok-p` invariants (N-10) on value `v`:
// 5-slot plain vec tagged `'__pvec`, fixnum `cnt >= 0`, fixnum `shift` in `{5,10,...,60}`,
// 32-slot `tail` vec, and `nil` or 32-slot `root` vec. `bok0`/`bfail` name the chain's blocks when this is
// one member of a `(or ...)` union guard, and are nil for a standalone trapping guard.
func xaAirLEmitPvecRetguard(v any, bok0 any, bfail any, st any) any {
	bl := xaAirLFreshBlk("pvl_", st)
	bt := xaAirLFreshBlk("pvt_", alTail(bl))
	bc := xaAirLFreshBlk("pvc_", alTail(bt))
	bcg := xaAirLFreshBlk("pvcg_", alTail(bc))
	bs := xaAirLFreshBlk("pvs_", alTail(bcg))
	bsg := xaAirLFreshBlk("pvsg_", alTail(bs))
	bsl := xaAirLFreshBlk("pvsl_", alTail(bsg))
	bsm := xaAirLFreshBlk("pvsm_", alTail(bsl))
	btl := xaAirLFreshBlk("pvtl_", alTail(bsm))
	btll := xaAirLFreshBlk("pvtll_", alTail(btl))
	br := xaAirLFreshBlk("pvr_", alTail(btll))
	brv := xaAirLFreshBlk("pvrv_", alTail(br))
	brvl := xaAirLFreshBlk("pvrvl_", alTail(brv))
	okr := xaAirLGuardOkBlk("pvok_", bok0, alTail(brvl))
	trr := xaAirLGuardFailBlk("pvtr_", bfail, alTail(okr))
	bok := alHead(okr)
	btr := alHead(trr)
	st1 := xaAirLEmitPlainVecGuardBr(v, alHead(bl), btr, alTail(trr))
	st2 := xaAirLOpenBlk(alHead(bl), nil, nil, st1)
	lnr := xaAirLEmit1("pvln", "val", "h.vec.len", []any{[]any{alSym("var"), v}}, st2)
	c5 := xaAirLEmitInt(5, alTail(lnr))
	lck := xaAirLEmit1(
		"pvlk",
		"b1",
		"h.fx.eq",
		[]any{[]any{alSym("var"), alHead(lnr)}, []any{alSym("var"), alHead(c5)}},
		alTail(c5),
	)
	st3 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(lck), alHead(bt), btr), alTail(lck))
	st4 := xaAirLOpenBlk(alHead(bt), nil, nil, st3)
	c0 := xaAirLEmitInt(0, st4)
	t0r := xaAirLEmit1(
		"pvt0",
		"val",
		"h.vec.ref",
		[]any{[]any{alSym("var"), v}, []any{alSym("var"), alHead(c0)}},
		alTail(c0),
	)
	tgr := xaAirLQuoteEval(alSym("__pvec"), alTail(t0r))
	tck := xaAirLEmit1(
		"pvtk",
		"b1",
		"h.eq",
		[]any{[]any{alSym("var"), alHead(t0r)}, []any{alSym("var"), alHead(tgr)}},
		alTail(tgr),
	)
	st5 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(tck), alHead(bc), btr), alTail(tck))
	st6 := xaAirLOpenBlk(alHead(bc), nil, nil, st5)
	c1 := xaAirLEmitInt(1, st6)
	cntr := xaAirLEmit1(
		"pvcnt",
		"val",
		"h.vec.ref",
		[]any{[]any{alSym("var"), v}, []any{alSym("var"), alHead(c1)}},
		alTail(c1),
	)
	cfix := xaAirLEmit1(
		"pvcf",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "fix"}, []any{alSym("var"), alHead(cntr)}},
		alTail(cntr),
	)
	st7 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(cfix), alHead(bcg), btr), alTail(cfix))
	st8 := xaAirLOpenBlk(alHead(bcg), nil, nil, st7)
	z0 := xaAirLEmitInt(0, st8)
	cge := xaAirLEmit1(
		"pvcg",
		"b1",
		"h.fx.ge",
		[]any{[]any{alSym("var"), alHead(cntr)}, []any{alSym("var"), alHead(z0)}},
		alTail(z0),
	)
	st9 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(cge), alHead(bs), btr), alTail(cge))
	st10 := xaAirLOpenBlk(alHead(bs), nil, nil, st9)
	c2 := xaAirLEmitInt(2, st10)
	shfr := xaAirLEmit1(
		"pvshf",
		"val",
		"h.vec.ref",
		[]any{[]any{alSym("var"), v}, []any{alSym("var"), alHead(c2)}},
		alTail(c2),
	)
	sfix := xaAirLEmit1(
		"pvsf",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "fix"}, []any{alSym("var"), alHead(shfr)}},
		alTail(shfr),
	)
	st11 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(sfix), alHead(bsg), btr), alTail(sfix))
	st12 := xaAirLOpenBlk(alHead(bsg), nil, nil, st11)
	k5 := xaAirLEmitInt(5, st12)
	sge5 := xaAirLEmit1(
		"pvsg5",
		"b1",
		"h.fx.ge",
		[]any{[]any{alSym("var"), alHead(shfr)}, []any{alSym("var"), alHead(k5)}},
		alTail(k5),
	)
	st13 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(sge5), alHead(bsl), btr), alTail(sge5))
	st14 := xaAirLOpenBlk(alHead(bsl), nil, nil, st13)
	k60 := xaAirLEmitInt(60, st14)
	sle60 := xaAirLEmit1(
		"pvsl60",
		"b1",
		"h.fx.le",
		[]any{[]any{alSym("var"), alHead(shfr)}, []any{alSym("var"), alHead(k60)}},
		alTail(k60),
	)
	st15 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(sle60), alHead(bsm), btr), alTail(sle60))
	st16 := xaAirLOpenBlk(alHead(bsm), nil, nil, st15)
	k60b := xaAirLEmitInt(60, st16)
	seq60 := xaAirLEmit1(
		"pvse60",
		"b1",
		"h.fx.eq",
		[]any{[]any{alSym("var"), alHead(shfr)}, []any{alSym("var"), alHead(k60b)}},
		alTail(k60b),
	)
	bmask := xaAirLFreshBlk("pvmk_", alTail(seq60))
	st17 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(seq60), alHead(btl), alHead(bmask)), alTail(bmask))
	st18 := xaAirLOpenBlk(alHead(bmask), nil, nil, st17)
	km := xaAirLEmitInt(37191016277640224, st18)
	k1 := xaAirLEmitInt(1, alTail(km))
	shr1 := xaAirLEmit1(
		"pvshr",
		"val",
		"h.fx.shr",
		[]any{[]any{alSym("var"), alHead(km)}, []any{alSym("var"), alHead(shfr)}},
		alTail(k1),
	)
	and1 := xaAirLEmit1(
		"pvand",
		"val",
		"h.fx.and",
		[]any{[]any{alSym("var"), alHead(shr1)}, []any{alSym("var"), alHead(k1)}},
		alTail(shr1),
	)
	meq1 := xaAirLEmit1(
		"pvmeq",
		"b1",
		"h.fx.eq",
		[]any{[]any{alSym("var"), alHead(and1)}, []any{alSym("var"), alHead(k1)}},
		alTail(and1),
	)
	st19 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(meq1), alHead(btl), btr), alTail(meq1))
	st20 := xaAirLOpenBlk(alHead(btl), nil, nil, st19)
	c4 := xaAirLEmitInt(4, st20)
	tlr := xaAirLEmit1(
		"pvtl",
		"val",
		"h.vec.ref",
		[]any{[]any{alSym("var"), v}, []any{alSym("var"), alHead(c4)}},
		alTail(c4),
	)
	tlvec := xaAirLEmit1(
		"pvtlv",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "vec"}, []any{alSym("var"), alHead(tlr)}},
		alTail(tlr),
	)
	st21 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(tlvec), alHead(btll), btr), alTail(tlvec))
	st22 := xaAirLOpenBlk(alHead(btll), nil, nil, st21)
	tlln := xaAirLEmit1("pvtll", "val", "h.vec.len", []any{[]any{alSym("var"), alHead(tlr)}}, st22)
	k32a := xaAirLEmitInt(32, alTail(tlln))
	tllck := xaAirLEmit1(
		"pvtlk",
		"b1",
		"h.fx.eq",
		[]any{[]any{alSym("var"), alHead(tlln)}, []any{alSym("var"), alHead(k32a)}},
		alTail(k32a),
	)
	st23 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(tllck), alHead(br), btr), alTail(tllck))
	st24 := xaAirLOpenBlk(alHead(br), nil, nil, st23)
	c3 := xaAirLEmitInt(3, st24)
	rtr := xaAirLEmit1(
		"pvrt",
		"val",
		"h.vec.ref",
		[]any{[]any{alSym("var"), v}, []any{alSym("var"), alHead(c3)}},
		alTail(c3),
	)
	rtnil := xaAirLEmit1("pvrn", "b1", "h.null?", []any{[]any{alSym("var"), alHead(rtr)}}, alTail(rtr))
	st25 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(rtnil), bok, alHead(brv)), alTail(rtnil))
	st26 := xaAirLOpenBlk(alHead(brv), nil, nil, st25)
	rtvec := xaAirLEmit1(
		"pvrv",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "vec"}, []any{alSym("var"), alHead(rtr)}},
		st26,
	)
	st27 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(rtvec), alHead(brvl), btr), alTail(rtvec))
	st28 := xaAirLOpenBlk(alHead(brvl), nil, nil, st27)
	rtln := xaAirLEmit1("pvrl", "val", "h.vec.len", []any{[]any{alSym("var"), alHead(rtr)}}, st28)
	k32b := xaAirLEmitInt(32, alTail(rtln))
	rtlck := xaAirLEmit1(
		"pvrlk",
		"b1",
		"h.fx.eq",
		[]any{[]any{alSym("var"), alHead(rtln)}, []any{alSym("var"), alHead(k32b)}},
		alTail(k32b),
	)
	__th_1 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(rtlck), bok, btr), alTail(rtlck))
	__th_2 := xaAirLFinishGuardBlks(bok, btr, bfail, __th_1)
	return alCons(v, __th_2)
}

// Emit return type guards for each non-nil guard slot before a function returns.
func xaAirLApplyRetguardsLoop(rvars any, rguards any, st any, acc any) any {
	if ((rvars == nil) || (rguards == nil)) {
		return alCons(xaRevPrepend(acc, rvars), st)
	} else if (alHead(rguards) == nil) {
		return xaAirLApplyRetguardsLoop(alTail(rvars), alTail(rguards), st, alCons(alHead(rvars), acc))
	} else {
		r := xaAirLEmitOneRetguard(alHead(rvars), alHead(rguards), st)
		return xaAirLApplyRetguardsLoop(alTail(rvars), alTail(rguards), alTail(r), alCons(alHead(r), acc))
	}
}

// Classify the current function's tail-call return guard for `rt_tail_guard`: nil (var-results, direct tailcall),
// `"any"` (MV truncation only), `"<kind>"` (primitive type guard + truncation, which `(pid M)` normalizes into),
// or `'unsupported` (struct/ADT/`pvec`/tuple/union/MV, all composite checks that need a full post-call guard, and
// any raw `f64` return, whose caller reads an FP register that no tagged-`val` tail callee writes).
func xaAirLTailRetguardKind(st any) any {
	rcnt := xaAirLStRetcnt(st)
	rguards := xaAirLStRetguards(st)
	if ((rcnt < 0) && (rguards == nil)) {
		return nil
	} else if alEqual(xaAirLRccCurRty(st), "f64") {
		return alSym("unsupported")
	} else if (rcnt == 1) {
		if (rguards == nil) {
			return "any"
		} else if (alTail(rguards) == nil) {
			g0 := alHead(rguards)
			if (g0 == nil) {
				return "any"
			} else if alEqual(g0, "strbuf") {
				return alSym("unsupported")
			} else if alTruthy(xaAirLGkIntP(g0)) {
				return alSym("unsupported")
			} else if stringp(g0) {
				return g0
			} else {
				return alSym("unsupported")
			}
		} else {
			return alSym("unsupported")
		}
	} else {
		return alSym("unsupported")
	}
}

// Extract the static or dynamic (`"call"` / join / handler) result-count metadata carried by a lowered
// value result.
func xaAirLResultCount(vres any) any {
	count := nth(3, vres)
	if (!(count == nil)) {
		return count
	} else if alEq(alHead(vres), alSym("ok")) {
		return 1
	} else {
		return xaListLen(nth(1, vres))
	}
}

// Emit `h.catch.exit` on normal or local-return exit from `catch-return`, attaching result-count
// metadata for multi-value handlers.
func xaAirLEmitCatchExit(handler any, vres any, st any) any {
	if (handler == nil) {
		return xaAirLEmit0("h.catch.exit", nil, st)
	} else {
		count := xaAirLResultCount(vres)
		args := func() any { if alEqual(count, "call") { return []any{[]any{alSym("var"), alHead(nth(1, vres))}} }; return nil }()
		attrs := []any{[]any{"catch-result-count", count}}
		return xaAirLEmitInst(xaAirMkInst(nil, "h.catch.exit", args, nil, nil, attrs), st)
	}
}

// Coerce a lowered expression result to the caller's expected value arity, or emit return guards and
// close the block with `ret` in tail position.
func xaAirLFinishVal(vres any, inTail any, wantMv any, st any) any {
	if (alEq(alHead(vres), alSym("err")) || alEq(alHead(vres), alSym("term"))) {
		return alCons(vres, st)
	} else if (inTail == nil) {
		tag := alHead(vres)
		if (alEq(tag, alSym("ok")) && (wantMv > 1)) {
			pr := xaAirLPadValsLoop([]any{nth(1, vres)}, wantMv, st, nil)
			return alCons([]any{alSym("mv"), alHead(pr), nil, 1}, alTail(pr))
		} else if (alEq(tag, alSym("mv")) && (wantMv == 1)) {
			vs := nth(1, vres)
			if pairp(vs) {
				return alCons([]any{alSym("ok"), alHead(vs)}, st)
			} else {
				nr := xaAirLEmitNil(st)
				return alCons([]any{alSym("ok"), alHead(nr)}, alTail(nr))
			}
		} else {
			return alCons(vres, st)
		}
	} else {
		rcnt := xaAirLStRetcnt(st)
		vs := func() any { if alEq(alHead(vres), alSym("ok")) { return []any{nth(1, vres)} }; return nth(1, vres) }()
		pr := func() any {
			if (rcnt < 0) {
				return alCons(vs, st)
			} else if (xaListLen(vs) < rcnt) {
				return xaAirLPadValsLoop(vs, rcnt, st, nil)
			} else {
				return alCons(xaAirLTakeN(vs, rcnt, nil), st)
			}
		}()
		rguards := xaAirLStRetguards(st)
		gr0 := func() any { if (rguards == nil) { return pr }; return xaAirLApplyRetguardsLoop(alHead(pr), rguards, alTail(pr), nil) }()
		gr := func() any {
			if ((rcnt == 1) && pairp(alHead(gr0)) && alEqual(xaAirLRccCurRty(alTail(gr0)), "f64")) {
				u := xaAirLEmit1(
					"ur",
					"f64",
					"h.f64.unbox",
					[]any{[]any{alSym("var"), alHead(alHead(gr0))}},
					alTail(gr0),
				)
				return alCons([]any{alHead(u)}, alTail(u))
			} else {
				return gr0
			}
		}()
		rvars := alHead(gr)
		st1 := alTail(gr)
		attrs := func() any { if (rcnt < 0) { return func() any { if (nth(3, vres) == nil) { return nth(2, vres) }; return []any{[]any{"catch-result-count", nth(3, vres)}} }() }; return nil }()
		term := xaAirMkTerm("ret", xaAirLMapVars(rvars, nil), nil, attrs)
		return alCons([]any{alSym("term")}, xaAirLCloseBlk(term, st1))
	}
}

// True when every non-nil caller return guard slot is implied by the callee's own (identical) declared guard,
// i.e. a tail call may skip the caller's guard because the callee checks its result itself.
func xaAirLRetGuardsCoveredP(caller any, callee any) any {
	if (caller == nil) {
		return true
	} else if (callee == nil) {
		return nil
	} else if ((alHead(caller) == nil) || alEqual(alHead(caller), alHead(callee))) {
		return xaAirLRetGuardsCoveredP(alTail(caller), alTail(callee))
	} else {
		return nil
	}
}

// Slow path of `xa-air-l-apply-retcnt-defs`: rebuilds `d` and updates `fn-sigs` when `rc` or `exact-m` changed.
// local
func xaAirLApplyRetcntUpd(d any, fname any, rc any, ex any, rest any, fnRetMap any, exactM any, fnSigs any, acc any) any {
	params := nth(1, d)
	caps := nth(3, d)
	fbip := func() any { if (xaListLen(d) > 10) { return nth(10, d) }; return nil }()
	nd := func() any {
		if (rc == nth(2, d)) {
			return d
		} else {
			return xaAppendFast(
				[]any{
					fname,
					params,
					rc,
					caps,
					nth(4, d),
					nth(5, d),
					nth(6, d),
					nth(7, d),
					nth(8, d),
					nth(9, d),
					fbip,
				},
				xaAirLDefTail(d, 11),
			)
		}
	}()
	nsigs := xaSbPut(fname, []any{xaListLen(params), rc, caps, nth(7, d), ex}, fnSigs)
	return xaAirLApplyRetcntDefs(rest, fnRetMap, exactM, nsigs, alCons(nd, acc))
}

