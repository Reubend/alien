// [Alien pure view (go) | 129 fns, 0 structs | 0 effectful]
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

// Self-test helper looking up an optimized function record by name in an AIR module.
func xaAirOptStFindFn(mod any, fname any) any {
	return xaAirOptStFindFnLoop(xaAirModFuncs(mod), fname)
}

// Tail-recursive function-list search backing xa-air-opt-st-find-fn.
func xaAirOptStFindFnLoop(fns any, fname any) any {
	if (fns == nil) {
		return nil
	} else if alEqual(xaAirFnName(alHead(fns)), fname) {
		return alHead(fns)
	} else {
		return xaAirOptStFindFnLoop(alTail(fns), fname)
	}
}

// Self-test helper counting instructions with a given opcode within a single block.
func xaAirOptStCountOpInsts(insts any, i any, n any, opname any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ok := alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), opname)
		return xaAirOptStCountOpInsts(
			insts,
			alWrap((i + 1)),
			n,
			opname,
			func() any { if alTruthy(ok) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Self-test helper counting total occurrences of an opcode across an AIR function.
func xaAirOptStCountOp(fn any, opname any) any {
	return xaAirOptStCountOpBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), opname, 0)
}

// Self-test helper: true when an instruction is a direct `call`/`call.u` to a specific symbolic callee.
func xaAirOptStIsCalleeInsP(ins any, callee any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	return ((alEqual(op, "call") || alEqual(op, "call.u")) &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(args))), callee))
}

// Self-test helper: true when a terminator is a `tailcall`/`tailcall.u` to a specific symbolic callee.
func xaAirOptStIsCalleeTermP(term any, callee any) any {
	if (term == nil) {
		return nil
	} else {
		op := alStr(xaAirTermOp(term))
		targs := xaAirTermArgs(term)
		return ((alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) &&
			pairp(targs) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(targs))), callee))
	}
}

// Self-test helper counting `(call|tailcall ... (sym <callee>) ...)` sites across one function.
func xaAirOptStCountCalleeInsts(insts any, i any, n any, callee any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptStCountCalleeInsts(
			insts,
			alWrap((i + 1)),
			n,
			callee,
			func() any { if alTruthy(xaAirOptStIsCalleeInsP(alVecRef(insts, i), callee)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Tail-recursive block loop backing xa-air-opt-st-count-callee.
func xaAirOptStCountCalleeBlks(blocks any, b any, nb any, callee any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		ic := xaAirOptStCountCalleeInsts(insts, 0, alLen(insts), callee, acc)
		tc := func() any { if alTruthy(xaAirOptStIsCalleeTermP(term, callee)) { return alWrap((ic + 1)) }; return ic }()
		return xaAirOptStCountCalleeBlks(blocks, alWrap((b + 1)), nb, callee, tc)
	}
}

// Self-test helper counting `(call (sym <callee>) ...)` or tail `(tailcall (sym <callee>) ...)` sites across one function.
func xaAirOptStCountCallee(fn any, callee any) any {
	return xaAirOptStCountCalleeBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), callee, 0)
}

// Tail-recursive block loop backing xa-air-opt-st-count-op.
func xaAirOptStCountOpBlks(blocks any, b any, nb any, opname any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptStCountOpBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			opname,
			xaAirOptStCountOpInsts(insts, 0, alLen(insts), opname, acc),
		)
	}
}

// Self-test helper returning the first instruction matching an opcode name in a block.
func xaAirOptStFindInstOpLoop(insts any, i any, n any, opname any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		if alEqual(alStr(xaAirInstOp(ins)), opname) {
			return ins
		} else {
			return xaAirOptStFindInstOpLoop(insts, alWrap((i + 1)), n, opname)
		}
	}
}

// Self-test helper returning the first instruction matching an opcode across a function.
func xaAirOptStFindInst(fn any, opname any) any {
	return xaAirOptStFindInstBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), opname)
}

// Tail-recursive block loop backing xa-air-opt-st-find-inst.
func xaAirOptStFindInstBlks(blocks any, b any, nb any, opname any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirOptStFindInstOpLoop(insts, 0, alLen(insts), opname)
		if (!(r == nil)) {
			return r
		} else {
			return xaAirOptStFindInstBlks(blocks, alWrap((b + 1)), nb, opname)
		}
	}
}

// Self-test helper counting instructions in a block matching an opcode and (key . val) attribute.
func xaAirOptStCountAttrInsts(insts any, i any, n any, opname any, key any, val any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		ah := xaAirVGetAttr(xaAirInstAttrs(ins), key)
		ok := (alEqual(alStr(xaAirInstOp(ins)), opname) && (!(ah == nil)) && alEqual(alTail(ah), val))
		return xaAirOptStCountAttrInsts(
			insts,
			alWrap((i + 1)),
			n,
			opname,
			key,
			val,
			func() any { if alTruthy(ok) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Self-test helper counting instructions in a function matching an opcode and attribute value (e.g., tag0, alloc-batch-*).
func xaAirOptStCountAttr(fn any, opname any, key any, val any) any {
	return xaAirOptStCountAttrBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), opname, key, val, 0)
}

// Tail-recursive block loop backing xa-air-opt-st-count-attr.
func xaAirOptStCountAttrBlks(blocks any, b any, nb any, opname any, key any, val any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptStCountAttrBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			opname,
			key,
			val,
			xaAirOptStCountAttrInsts(insts, 0, alLen(insts), opname, key, val, acc),
		)
	}
}

// Self-test predicate checking whether a function contains an (h.const (i val)) matching a target integer.
func xaAirOptStHasConstIP(fn any, val any) any {
	return xaAirOptStHasConstBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), val)
}

// Tail-recursive block loop backing xa-air-opt-st-has-const-i-p.
func xaAirOptStHasConstBlks(blocks any, b any, nb any, val any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirOptStHasConstInsts(insts, 0, alLen(insts), val)) {
			return true
		} else {
			return xaAirOptStHasConstBlks(blocks, alWrap((b + 1)), nb, val)
		}
	}
}

// Tail-recursive instruction scan checking for (h.const (i val)) inside a single block.
func xaAirOptStHasConstInsts(insts any, i any, n any, val any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		if (alEqual(alStr(xaAirInstOp(ins)), "h.const") &&
			pairp(xaAirInstArgs(ins)) &&
			alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("imm-i")) &&
			(xaAirVOpArg1(alHead(xaAirInstArgs(ins))) == val)) {
			return true
		} else {
			return xaAirOptStHasConstInsts(insts, alWrap((i + 1)), n, val)
		}
	}
}

// Self-test predicate verifying that every h.eq instruction in a block folded to (h.eq nil nil).
func xaAirOptStAllHeqTrueP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		if alEqual(alStr(xaAirInstOp(ins)), "h.eq") {
			if alEqual(xaAirInstArgs(ins), []any{[]any{alSym("imm-nil")}, []any{alSym("imm-nil")}}) {
				return xaAirOptStAllHeqTrueP(insts, alWrap((i + 1)), n)
			} else {
				return nil
			}
		} else {
			return xaAirOptStAllHeqTrueP(insts, alWrap((i + 1)), n)
		}
	}
}

// Self-test helper returning the target block name of a named block's `jump` terminator, or nil.
func xaAirOptStJumpTarget(fn any, bname any) any {
	b := alGet(xaAirFnBlkidx(fn), bname)
	if (b == nil) {
		return nil
	} else {
		term := xaAirBlkTerm(alVecRef(xaAirFnBlocks(fn), b))
		if ((!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "jump") &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(term))), alSym("blk-ref"))) {
			return xaAirVOpArg1(alHead(xaAirTermArgs(term)))
		} else {
			return nil
		}
	}
}

// Checks that a threaded false edge reaches its final target after the second AIR-H pass prunes the empty intermediary.
// local
func xaAirOptStFalseEdgeBypassedP(fn any, from any, bypassed any, target any) any {
	if (fn == nil) {
		return nil
	} else {
		idx := xaAirFnBlkidx(fn)
		b := alGet(idx, from)
		return alAnd(
			(!(b == nil)),
			func() any {
				return alAnd(
					(!(alHas(idx, bypassed))),
					func() any {
						return func() any {
							term := xaAirBlkTerm(alVecRef(xaAirFnBlocks(fn), b))
							return alAnd(
								alEqual(xaAirTermOp(term), "br"),
								func() any {
									return func() any {
										edge := nth(2, xaAirTermArgs(term))
										return (alEq(xaAirVOpTag(edge), alSym("blk-ref")) && alEqual(xaAirVOpArg1(edge), target))
									}()
								},
							)
						}()
					},
				)
			},
		)
	}
}

// Self-test: tagged constants beyond +-2^57 only prove tag 0, raw words beyond the fixnum range give nothing, and
// tag extraction and masking stay BigInt-safe.
func xaAirOptStJtBigintP() any {
	return (alEqual(xaAirOptJtImmInfo([]any{alSym("imm-i"), 144115188075855872}, nil), alCons(true, 0)) &&
		alEqual(xaAirOptJtImmInfo([]any{alSym("imm-i"), -144115188075855872}, nil), alCons(alSym("b"), -1152921504606846976)) &&
		(xaAirOptJtImmInfo([]any{alSym("imm-i"), 1152921504606846976}, true) == nil) &&
		(xaAirOptJtLow3(-9223372036854775807) == 1) &&
		alEqual(xaAirOptJtAndInfo(alCons(alSym("b"), 9223372036854775807), alCons(alSym("b"), 7)), alCons(alSym("b"), 7)) &&
		(xaAirOptJtAndInfo(alCons(alSym("b"), 9223372036854775807), alCons(alSym("b"), 12)) == nil))
}

// Self-test: `l.fix.word` clears the low three bits of an exact word and proves tag 0 otherwise.
func xaAirOptStJtFixWordP() any {
	cst := alCons(map[any]any{}, map[any]any{})
	return (alEqual(xaAirOptJtEvalOp("l.fix.word", []any{[]any{alSym("imm-i"), 7}}, nil, cst, "val", nil), alCons(alSym("b"), 0)) &&
		alEqual(xaAirOptJtEvalOp("l.fix.word", []any{[]any{alSym("imm-i"), 13}}, nil, cst, "val", nil), alCons(alSym("b"), 8)) &&
		alEqual(xaAirOptJtEvalOp(
			"l.fix.word",
			[]any{[]any{alSym("var"), "w"}},
			[]any{alCons("w", alCons(true, 5))},
			cst,
			"val",
			"i64",
		), alCons(true, 0)))
}

// Self-test: raw arithmetic and ordered comparisons fold only at i64, never at a narrower wrapping width.
func xaAirOptStJtNarrowP() any {
	cst := alCons(map[any]any{}, map[any]any{})
	big := []any{[]any{alSym("imm-i"), 2147483647}, []any{alSym("imm-i"), 1}}
	cmp := []any{[]any{alSym("imm-i"), 2147483648}, []any{alSym("imm-i"), 0}}
	return ((xaAirOptJtEvalOp("l.add", big, nil, cst, "i32", "i32") == nil) &&
		alEqual(xaAirOptJtEvalOp("l.add", big, nil, cst, "i64", "i64"), alCons(alSym("b"), 2147483648)) &&
		(xaAirOptJtEvalOp("l.lt", cmp, nil, cst, "b1", "i32") == nil) &&
		alEqual(xaAirOptJtEvalOp("l.lt", cmp, nil, cst, "b1", "i64"), alCons(alSym("b"), 0)) &&
		(xaAirOptJtEvalOp("l.eq", cmp, nil, cst, "b1", "i8") == nil))
}

// Builds the test-chain blocks of the wide-join self-test: block t<i> compares x with i and on a match jumps to the
// join with y, else falls through to t<i+1>; the last block passes nil, the only edge the join's null test decides.
func xaAirOptStWideBlks(i int64, n int64, acc any) any {
	if (i > n) {
		return acc
	} else {
		si := alStr(i)
		line := func() any { if (i == n) { return alCat("    (block t", si, " ()\n      (= (nv val) (h.const nil))\n      (jump (j nv)))\n") }; return alCat("    (block t", si, " ()\n      (= (k", si, " val) (h.const (i ", si, ")))\n      (= (c", si, " b1) (h.eq x k", si, "))\n      (br c", si, " (j y) t", alStr(alWrap((i + 1))), "))\n") }()
		return xaAirOptStWideBlks(alWrap((i + 1)), n, alCat(acc, line))
	}
}

// Self-test helper running the jump-threading dominance check for bypassing join `bn` toward `sn` (other successor
// `on`, names used in block `un`) over a parsed function's own CFG; returns (ok . fuel-left).
func xaAirOptStJtDom(fn any, bn any, on any, sn any, un any, fuel int64) any {
	blocks := xaAirFnBlocks(fn)
	blkidx := xaAirFnBlkidx(fn)
	rr := xaAirOptBlksRpoOpt(blocks, blkidx, nil)
	pm := xaAirOptGvnPredsOpt(alHead(rr), blocks, blkidx, map[any]any{}, true)
	idom := xaAirOptJtIdom(alHead(rr), pm, alTail(rr), map[any]any{}, 6)
	return alCons(alAnd(
		(!(idom == nil)),
		func() any {
			return xaAirOptJtDomOkP(
				alGet(blkidx, bn),
				alGet(blkidx, on),
				alGet(blkidx, sn),
				[]any{alGet(blkidx, un)},
				alCons(idom, pm),
			)
		},
	), fuel)
}

// Self-test: a join fed by a 600-deep test chain threads its decided nil edge (the unused entry test only makes the
// function big enough for GVN), and the dominance check behind that bypass walks only the other successor's own region
// (no fuel spent) instead of the whole dominator chain.
func xaAirOptStJtWideJoinP() any {
	n := 600
	src := alCat("(air-module jt_wide\n  (func w ((x val) (y val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((x val) (y val))\n      (= (q b1) (h.is (kind fix) x))\n      (jump t0))\n", xaAirOptStWideBlks(0, n, ""), "    (block j ((v val))\n      (= (z b1) (h.null? v))\n      (br z none some))\n", "    (block none ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n", "    (block some () (ret v))))\n")
	pr := xaAirParseStr(src)
	fn0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return xaAirOptStFindFn(alTail(pr), "w") }()
	dr := func() any { if (fn0 == nil) { return nil }; return xaAirOptStJtDom(fn0, "j", "some", "none", "some", 100) }()
	or1 := func() any { if alTruthy(xaAirErrP(pr)) { return pr }; return xaAirOptHMod(alTail(pr)) }()
	fn := func() any { if alTruthy(xaAirErrP(or1)) { return nil }; return xaAirOptStFindFn(alTail(or1), "w") }()
	return alAnd(
		pairp(dr),
		func() any {
			return alAnd(
				alEq(alHead(dr), true),
				func() any {
					return alAnd(
						(alTail(dr) == 100),
						func() any {
							return xaAirOptStFalseEdgeBypassedP(
								fn,
								alCat("t", alStr(alWrap((n - 1)))),
								alCat("t", alStr(n)),
								"none",
							)
						},
					)
				},
			)
		},
	)
}

// Self-test: a decided edge is not threaded past a join whose parameter is used where the other successor's path
// merges with the taken one, and a use behind a diamond inside the other successor's region still threads.
func xaAirOptStJtMergeUseP() any {
	src := alCat("(air-module jt_merge\n", "  (func m ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((x val) (y val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n", "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n", "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n", "    (block empty () (= (e0 val) (h.const (i 1))) (jump (tail e0)))\n", "    (block full () (= (e1 val) (h.const (i 2))) (jump (tail e1)))\n", "    (block tail ((k val)) (ret v)))\n", "  (func d ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((x val) (y val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n", "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n", "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n", "    (block empty ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n", "    (block full ()\n      (= (c1 b1) (h.is (kind fix) y))\n      (br c1 fa fb))\n", "    (block fa () (= (a0 val) (h.const (i 1))) (jump (fj a0)))\n", "    (block fb () (= (b0 val) (h.const (i 2))) (jump (fj b0)))\n", "    (block fj ((k val)) (ret v))))\n")
	pr := xaAirParseStr(src)
	m0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return xaAirOptStFindFn(alTail(pr), "m") }()
	d0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return xaAirOptStFindFn(alTail(pr), "d") }()
	mr := func() any { if (m0 == nil) { return nil }; return xaAirOptStJtDom(m0, "join", "full", "empty", "tail", 100) }()
	dr := func() any { if (d0 == nil) { return nil }; return xaAirOptStJtDom(d0, "join", "full", "empty", "fj", 100) }()
	or1 := func() any { if alTruthy(xaAirErrP(pr)) { return pr }; return xaAirOptHMod(alTail(pr)) }()
	vr := func() any { if alTruthy(xaAirErrP(or1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(or1)) }()
	m1 := func() any { if alTruthy(xaAirErrP(or1)) { return nil }; return xaAirOptStFindFn(alTail(or1), "m") }()
	d1 := func() any { if alTruthy(xaAirErrP(or1)) { return nil }; return xaAirOptStFindFn(alTail(or1), "d") }()
	return alAnd(
		pairp(mr),
		func() any {
			return alAnd(
				(alHead(mr) == nil),
				func() any {
					return alAnd(
						pairp(dr),
						func() any {
							return alAnd(
								alEq(alHead(dr), true),
								func() any {
									return alAnd(
										(!(alHead(vr) == nil)),
										func() any {
											return alAnd(
												(!(m1 == nil)),
												func() any {
													return alAnd(
														(!(d1 == nil)),
														func() any {
															return alAnd(
																alEqual(xaAirOptStJumpTarget(m1, "notp"), "join"),
																func() any {
																	return xaAirOptStFalseEdgeBypassedP(d1, "entry", "notp", "empty")
																},
															)
														},
													)
												},
											)
										},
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

// Self-test: after jump threading leaves a join with one predecessor, the second fact round folds the type tests on
// its parameter, so AIR-L carries no header load on the now statically known pair for the verifier to reject.
func xaAirOptStRefoldE2eP() any {
	h0 := xaAirLowerStr(
		"opt_refold",
		alCat("(def rf (x) (let ((v (if x nil (cons x x)))) (if (null v) 0 (list (i64-vecp v) (mapp v) (pairp v)))))", " (rf 1)"),
	)
	h1 := func() any { if alTruthy(xaAirErrP(h0)) { return h0 }; return xaAirOptHMod(alTail(h0)) }()
	hv := func() any { if alTruthy(xaAirErrP(h1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(h1)) }()
	l0 := func() any { if alTruthy(xaAirErrP(h1)) { return h1 }; return xaAirH2lMod(alTail(h1)) }()
	l1 := func() any { if alTruthy(xaAirErrP(l0)) { return l0 }; return xaAirOptLMod(alTail(l0)) }()
	lv := func() any { if alTruthy(xaAirErrP(l1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(l1)) }()
	fn := func() any { if alTruthy(xaAirErrP(h1)) { return nil }; return xaAirOptStFindFn(alTail(h1), "rf") }()
	return ((!(alHead(hv) == nil)) &&
		(!(alHead(lv) == nil)) &&
		(!(fn == nil)) &&
		(xaAirOptStCountOp(fn, "h.is") == 0))
}

// Self-test helper: lowers `src` to AIR-H, optimizes it, and reports whether AIR-H and the optimized AIR-L both
// verify and function `fname` keeps no h.is type test.
func xaAirOptStSrcFoldsP(modName any, src any, fname any) any {
	h0 := xaAirLowerStr(modName, src)
	h1 := func() any { if alTruthy(xaAirErrP(h0)) { return h0 }; return xaAirOptHMod(alTail(h0)) }()
	hv := func() any { if alTruthy(xaAirErrP(h1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(h1)) }()
	l0 := func() any { if alTruthy(xaAirErrP(h1)) { return h1 }; return xaAirH2lMod(alTail(h1)) }()
	l1 := func() any { if alTruthy(xaAirErrP(l0)) { return l0 }; return xaAirOptLMod(alTail(l0)) }()
	lv := func() any { if alTruthy(xaAirErrP(l1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(l1)) }()
	fn := func() any { if alTruthy(xaAirErrP(h1)) { return nil }; return xaAirOptStFindFn(alTail(h1), fname) }()
	return ((!(alHead(hv) == nil)) &&
		(!(alHead(lv) == nil)) &&
		(!(fn == nil)) &&
		(xaAirOptStCountOp(fn, "h.is") == 0))
}

// Builds stages `i`..`n` of a refold cascade: stage i joins y with (cons v<i-1> z) on (i64-vecp v<i-1>), so its join
// keeps a single live predecessor only once the previous stage's test folds.
func xaAirOptStCascadeLets(i int64, n int64, acc any) any {
	if (i > n) {
		return acc
	} else {
		pv := alCat("v", alStr(alWrap((i - 1))))
		return xaAirOptStCascadeLets(
			alWrap((i + 1)),
			n,
			alCat(acc, " (let ((v", alStr(i), " (if (i64-vecp ", pv, ") y (cons ", pv, " z))))"),
		)
	}
}

// Appends `k` copies of `s` to `acc` (the closing parentheses of a generated cascade).
func xaAirOptStRepeatStr(s any, k int64, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaAirOptStRepeatStr(s, alWrap((k - 1)), alCat(acc, s))
	}
}

// Source of an `n`-stage refold cascade function `casc` (threading the nil edge of v0 starts it).
func xaAirOptStCascadeSrc(n int64) any {
	vn := alCat("v", alStr(n))
	return alCat("(def casc (x y z) (let ((v0 (if x nil (cons x x)))) (if (null v0) 0", xaAirOptStCascadeLets(1, n, ""), " (if (i64-vecp ", vn, ") 1 (if (pairp ", vn, ") (car ", vn, ") 3))", xaAirOptStRepeatStr(")", n, ""), "))) (casc nil 1 2)")
}

// Self-test (rev-2 R21 HIGH-1): joins left with one predecessor in a cascade (the second only once the first one's
// type test folds and its dead arm goes) fold every type test, for the two-stage reproducer and a 24-stage chain, so
// AIR-L verifies instead of rejecting a header load on a statically known pair.
func xaAirOptStRefoldCascadeP() any {
	return alAnd(
		xaAirOptStSrcFoldsP(
			"opt_refold2",
			alCat("(def worker (x y z) (let ((v1 (if x nil (cons x x)))) (if (null v1) 0", " (let ((v2 (if (i64-vecp v1) y (cons v1 z)))) (if (i64-vecp v2) 1 (if (pairp v2) (car v2) 3))))))", " (worker nil 1 2)"),
			"worker",
		),
		func() any {
			return xaAirOptStSrcFoldsP("opt_refold24", xaAirOptStCascadeSrc(24), "casc")
		},
	)
}

// Self-test: one fact pass folds a type test that only a dead edge kept open. Entry's test on the pair `p` folds
// false, so join `j` takes `v` only from `b` and folds its own test in the same pass, the two-block dead arm `a`/`a2`
// included; `j`'s check on `z` is elided to `z` itself, not to b's check result (which does not dominate `j` while
// `a2` still enters it), so the pass output verifies. In `g` the first test stays open and nothing folds.
func xaAirOptStFactsDeadEdgeP() any {
	src := alCat("(air-module dedge\n", "  (func f ((x val) (y val) (z val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val) (z val))\n", "      (= (p val) (h.cons x y))\n", "      (= (c1 b1) (h.is (kind i64-vec) p))\n", "      (br c1 a b))\n", "    (block a () (jump a2))\n", "    (block a2 () (jump (j y)))\n", "    (block b ()\n", "      (= (k val) (h.check (kind pair) z))\n", "      (= (q val) (h.cons p k))\n", "      (jump (j q)))\n", "    (block j ((v val))\n", "      (= (k2 val) (h.check (kind pair) z))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret k2))\n", "    (block f2 () (ret v)))\n", "  (func g ((x val) (y val) (z val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val) (z val))\n", "      (= (c1 b1) (h.is (kind i64-vec) x))\n", "      (br c1 a b))\n", "    (block a () (jump (j y)))\n", "    (block b ()\n", "      (= (q val) (h.cons x z))\n", "      (jump (j q)))\n", "    (block j ((v val))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret y))\n", "    (block f2 () (ret v))))\n")
	pr := xaAirParseStr(src)
	m0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return alTail(pr) }()
	f0 := func() any { if (m0 == nil) { return nil }; return xaAirOptStFindFn(m0, "f") }()
	g0 := func() any { if (m0 == nil) { return nil }; return xaAirOptStFindFn(m0, "g") }()
	f1 := func() any { if (f0 == nil) { return nil }; return xaAirOptHFacts(f0) }()
	g1 := func() any { if (g0 == nil) { return nil }; return xaAirOptHFacts(g0) }()
	vr := func() any { if ((f1 == nil) || (g1 == nil)) { return []any{nil, nil} }; return xaAirVerifyMod(xaAirMkMod(xaAirModName(m0), xaAirModData(m0), []any{f1, g1}, xaAirModAttrs(m0))) }()
	return ((!(alHead(vr) == nil)) &&
		(xaAirOptStCountOp(f1, "h.is") == 0) &&
		(xaAirOptStCountOp(f1, "h.check") == 1) &&
		(xaAirOptStCountOp(g1, "h.is") == 2))
}

// Self-test: refold repeats its round while one folds a branch. The entry branch on `(h.eq k1 k2)` of two distinct
// constants is left to cfold (the fact pass only folds `cp`), and only the round after that fold sees join `j` with
// one predecessor and folds its test on the pair `p`; a single round left that h.is for the AIR-L verifier.
func xaAirOptStRefoldRepeatP() any {
	src := alCat("(air-module rrep\n", "  (func g ((x val) (y val)) -> (val)\n", "    (attrs (effects read alloc move hp trap))\n", "    (block entry ((x val) (y val))\n", "      (= (p val) (h.cons x y))\n", "      (= (cp b1) (h.is (kind pair) p))\n", "      (= (k1 val) (h.const (i 1)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c b1) (h.eq k1 k2))\n", "      (br c a b))\n", "    (block a () (jump (j y)))\n", "    (block b () (jump (j p)))\n", "    (block j ((v val))\n", "      (= (c2 b1) (h.is (kind i64-vec) v))\n", "      (br c2 t2 f2))\n", "    (block t2 () (ret y))\n", "    (block f2 () (ret v))))\n")
	pr := xaAirParseStr(src)
	m0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return alTail(pr) }()
	f0 := func() any { if (m0 == nil) { return nil }; return xaAirOptStFindFn(m0, "g") }()
	rf := func() any { if (f0 == nil) { return nil }; return xaAirOptHRefold(xaAirFnBlocks(f0), xaAirFnBlkidx(f0)) }()
	f1 := func() any { if pairp(rf) { return xaAirOptRebuildFn(f0, alHead(rf)) }; return nil }()
	vr := func() any { if (f1 == nil) { return []any{nil, nil} }; return xaAirVerifyMod(xaAirMkMod(xaAirModName(m0), xaAirModData(m0), []any{f1}, xaAirModAttrs(m0))) }()
	return (pairp(rf) &&
		alEq(alTail(rf), true) &&
		(!(alHead(vr) == nil)) &&
		(xaAirOptStCountOp(f1, "h.is") == 0) &&
		(alGet(xaAirFnBlkidx(f1), "a") == nil))
}

// Self-test (rev-2 R21 CRIT-1): a decided edge is not threaded past a join whose other successor is the entry block,
// here the target of a self-TCO jump from the join. The call enters it with no CFG edge, so it dominates the taken
// successor and every use, and threading `notp` to `s` would leave u's use of `v` undominated.
func xaAirOptStJtEntryOtherP() any {
	src := alCat("(air-module ce1\n", "  (func bad_entry ((x val) (y val)) -> (val)\n", "    (attrs (effects read trap div))\n", "    (block entry ((x val) (y val)) (= (c0 b1) (h.is (kind pair) x)) (br c0 isp notp))\n", "    (block isp () (= (hd val) (h.car x)) (jump (join hd)))\n", "    (block notp () (= (nv val) (h.const nil)) (jump (join nv)))\n", "    (block join ((v val)) (= (k val) (h.car v)) (= (z b1) (h.null? v)) (br z s (entry v y)))\n", "    (block s () (= (t0 val) (h.const (i 1))) (jump u))\n", "    (block u () (ret k))))\n")
	pr := xaAirParseStr(src)
	v0 := func() any { if alTruthy(xaAirErrP(pr)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(pr)) }()
	f0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return xaAirOptStFindFn(alTail(pr), "bad_entry") }()
	dr := func() any { if (f0 == nil) { return nil }; return xaAirOptStJtDom(f0, "join", "entry", "s", "u", 100) }()
	or1 := func() any { if alTruthy(xaAirErrP(pr)) { return pr }; return xaAirOptHMod(alTail(pr)) }()
	v1 := func() any { if alTruthy(xaAirErrP(or1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(or1)) }()
	f1 := func() any { if alTruthy(xaAirErrP(or1)) { return nil }; return xaAirOptStFindFn(alTail(or1), "bad_entry") }()
	return ((!(alHead(v0) == nil)) &&
		pairp(dr) &&
		(alHead(dr) == nil) &&
		(!(alHead(v1) == nil)) &&
		(!(f1 == nil)) &&
		alEqual(xaAirOptStJumpTarget(f1, "notp"), "join"))
}

// Converts a self-test boolean assertion into nil on pass or the check's name string on failure.
func xaAirOptStCheck(ok any, name any) any {
	if alTruthy(ok) {
		return nil
	} else {
		return name
	}
}

// Builds the body of an n-block trivial parameter chain to verify path-compressed subst resolution > 64 hops.
func xaAirOptStChainBlks(i any, n any, acc any) any {
	if (i > n) {
		return acc
	} else {
		si := alStr(i)
		sn := alStr(alWrap((i + 1)))
		line := func() any { if (i == n) { return alCat("    (block b", si, " ((p", si, " i64)) (ret p", si, ")))\n") }; return alCat("    (block b", si, " ((p", si, " i64)) (jump (b", sn, " p", si, ")))\n") }()
		return xaAirOptStChainBlks(alWrap((i + 1)), n, alCat(acc, line))
	}
}

// Verifies that a 68-block trivial block-param chain collapses to 1 block and passes AIR verification.
func xaAirOptStLongChainP() any {
	src := alCat("(air-module chain68\n  (func f ((x i64)) -> (i64)\n", "    (block entry ((x i64)) (jump (b1 x)))\n", xaAirOptStChainBlks(1, 68, ""), ")\n")
	pr := xaAirParseStr(src)
	or1 := func() any { if alTruthy(xaAirErrP(pr)) { return pr }; return xaAirOptLMod(alTail(pr)) }()
	vr := func() any { if alTruthy(xaAirErrP(or1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(or1)) }()
	fn := func() any { if alTruthy(xaAirErrP(or1)) { return nil }; return xaAirOptStFindFn(alTail(or1), "f") }()
	return ((!(alHead(vr) == nil)) && (!(fn == nil)) && (alLen(xaAirFnBlocks(fn)) == 1))
}

// Exercises M4b static closure dispatch, scalar tail truncation, and dynamic-call fallbacks.
func xaAirOptStCallSpecializationP() any {
	r := xaAirLowerStr(
		"call-test",
		alCat("(def s (x) (+ 1 (funcall (lambda (a) (fx+ a 2)) x)))\n", "(def tt (x) -> any (let ((f (lambda (a) (fx+ a 2)))) (funcall f x)))\n", "(def gg (x) -> i64 (funcall (lambda (a) (fx+ a 2)) x))\n", "(def cap (x) (funcall (lambda (a) (fx+ a x)) 1))\n", "(def bad (x) (funcall (lambda (a) (fx+ a 2)) x x))\n", "(def mv (x) (bind (a b c) (funcall (lambda (a) (values a 2)) x) (list a b c)))\n", "(def keep (x) (let ((f (lambda (a) (fx+ a 2)))) (list (funcall f x) f)))\n"),
	)
	fs := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirModFuncs(alTail(r)) }()
	f1 := xaAirOptHKnownCloLocal(fs)
	m := xaAirMkMod("call-test", nil, f1, nil)
	s := xaAirOptStFindFn(m, "s")
	tt := xaAirOptStFindFn(m, "tt")
	gg := xaAirOptStFindFn(m, "gg")
	cap_2 := xaAirOptStFindFn(m, "cap")
	bad := xaAirOptStFindFn(m, "bad")
	mv := xaAirOptStFindFn(m, "mv")
	keep := xaAirOptStFindFn(m, "keep")
	return alAnd(
		s,
		func() any {
			return alAnd(
				tt,
				func() any {
					return alAnd(
						gg,
						func() any {
							return alAnd(
								cap_2,
								func() any {
									return alAnd(
										bad,
										func() any {
											return alAnd(
												mv,
												func() any {
													return alAnd(
														keep,
														func() any {
															return ((xaAirOptStCountOp(s, "call") == 1) &&
																(xaAirOptStCountOp(s, "h.clo.new") == 0) &&
																alEqual(xaAirTermOp(xaAirBlkTerm(alVecRef(xaAirFnBlocks(tt), 0))), "tailcall") &&
																(xaAirTermAttrs(xaAirBlkTerm(alVecRef(xaAirFnBlocks(tt), 0))) == nil) &&
																alEqual(xaAirTermAttrs(xaAirBlkTerm(alVecRef(xaAirFnBlocks(gg), 0))), []any{[]any{"ret-guard", "fix"}}) &&
																(xaAirOptStCountOp(cap_2, "h.clo.new") == 1) &&
																(xaAirOptStCountOp(bad, "h.clo.new") == 1) &&
																(xaAirOptStCountOp(mv, "h.clo.new") == 1) &&
																(xaAirOptStCountOp(keep, "h.clo.new") == 1))
														},
													)
												},
											)
										},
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

// Checks that DCE preserves untouched vectors and copies a retained suffix in order after a deletion.
func xaAirOptStDceVectorP() any {
	keep1 := xaAirMkInst(
		[]any{[]any{"v1", "i64"}},
		"l.add",
		[]any{[]any{alSym("imm-i"), 1}, []any{alSym("imm-i"), 2}},
		nil,
		nil,
		nil,
	)
	dead := xaAirMkInst(
		[]any{[]any{"v2", "i64"}},
		"l.add",
		[]any{[]any{alSym("imm-i"), 3}, []any{alSym("imm-i"), 4}},
		nil,
		nil,
		nil,
	)
	keep2 := xaAirMkInst(
		[]any{[]any{"v3", "i64"}},
		"l.add",
		[]any{[]any{alSym("imm-i"), 5}, []any{alSym("imm-i"), 6}},
		nil,
		nil,
		nil,
	)
	keep3 := xaAirMkInst(
		[]any{[]any{"v4", "i64"}},
		"l.add",
		[]any{[]any{alSym("imm-i"), 7}, []any{alSym("imm-i"), 8}},
		nil,
		nil,
		nil,
	)
	insts := []any{keep1, dead, keep2, keep3}
	uses := map[any]any{"v1": 1, "v3": 1, "v4": 1}
	filtered := xaAirOptDceFilterRev(insts, 3, uses, nil, nil)
	kept := xaAirOptDceFilterRev(insts, 3, alPut(uses, "v2", 1), nil, nil)
	return (alEqual(alHead(filtered), []any{keep1, keep2, keep3}) &&
		alEq(alHead(kept), insts) &&
		(nth(2, kept) == nil))
}

// Check every current shortcut member against the authoritative effects/flags, not the optimized path itself.
func xaAirOptStShortcutsP(ops any) any {
	if (ops == nil) {
		return true
	} else {
		op := alHead(ops)
		info := xaAirOpInfo(op)
		pure := xaAirOptDcePureFastP(op)
		return alAnd(
			(!(info == nil)),
			func() any {
				return alAnd(
					xaAirOptGvnNonbarrierFastP(op),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirOptGvnBarrierP(op, []any{alSym("test-metadata")})))),
							func() any {
								return alAnd(
									((!alTruthy(pure)) ||
										((nth(4, info) == 0) && (nth(5, info) == 0) && (!alTruthy(xaAirOptProtectedOpP(op))))),
									func() any {
										return xaAirOptStShortcutsP(alTail(ops))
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

// Ensure shortcut opcodes keep their metadata contracts, including purity for the DCE subset.
func xaAirOptStOpShortcutsP() any {
	return xaAirOptStShortcutsP(
		[]any{
			"h.const",
			"h.car",
			"h.cdr",
			"h.eq",
			"h.fx.add",
			"h.fx.sub",
			"h.fx.mul",
			"h.fx.and",
			"h.fx.or",
			"h.fx.xor",
			"h.fx.shl",
			"h.fx.shr",
			"h.fx.eq",
			"h.fx.lt",
			"h.fx.gt",
			"h.fx.le",
			"h.fx.ge",
			"h.is",
			"h.null?",
			"h.refine",
			"h.str.len",
			"h.str.byte",
			"h.vec.len",
			"h.vec.ref",
			"l.add",
			"l.and",
			"l.add.ovf",
			"l.eq",
			"l.fix.word",
			"l.fadd",
			"l.fsub",
			"l.fmul",
			"l.fdiv",
			"l.fsqrt",
			"l.ffloor",
			"l.fceil",
			"l.ftrunc",
			"l.fma",
			"l.fcmp",
			"l.gt",
			"l.ge",
			"l.load",
			"l.loadx",
			"l.load.imm",
			"l.lt",
			"l.le",
			"l.mul",
			"l.mul.ovf",
			"l.ne",
			"l.neg",
			"l.not",
			"l.or",
			"l.sub",
			"l.sub.ovf",
			"l.shl",
			"l.shr",
			"l.sar",
			"l.select",
			"l.sext",
			"l.tag",
			"l.tc.load",
			"l.ult",
			"l.ule",
			"l.ugt",
			"l.uge",
			"l.val.bits",
			"l.xor",
			"l.zext",
		},
	)
}

// Exercise GVN's own branch fold, not the later jump threader, on both edges and at their merge.
func xaAirOptStGvnPrecomputedComplementP() any {
	lt := "h.fxcmp.lt:vi:x:0"
	ge := "h.fxcmp.ge:vi:x:0"
	av := xaAirOptPmapAdd(
		xaAirOptPmapAdd(xaAirOptPmapEmpty(), lt, []any{"lt", "b1", nil}),
		ge,
		[]any{"ge", "b1", nil},
	)
	state := alCons(av, []any{lt, "taken", "untaken"})
	tests := map[any]any{"lt": lt, "ge": ge}
	term := xaAirMkTerm(
		"br",
		[]any{
			[]any{alSym("var"), "ge"},
			[]any{alSym("blk-ref"), "yes", []any{[]any{alSym("var"), "x"}}},
			[]any{alSym("blk-ref"), "no", []any{[]any{alSym("var"), "y"}}},
		},
		nil,
		nil,
	)
	yes := xaAirOptGvnInEdge(state, "untaken")
	no := xaAirOptGvnInEdge(state, "taken")
	jyes := xaAirOptGvnTerm(term, yes, tests)
	jno := xaAirOptGvnTerm(term, no, tests)
	return (alEqual(xaAirTermOp(jyes), "jump") &&
		alEqual(xaAirTermArgs(jyes), []any{[]any{alSym("blk-ref"), "yes", []any{[]any{alSym("var"), "x"}}}}) &&
		alEqual(xaAirTermOp(jno), "jump") &&
		alEqual(xaAirTermArgs(jno), []any{[]any{alSym("blk-ref"), "no", []any{[]any{alSym("var"), "y"}}}}) &&
		alEq(term, xaAirOptGvnTerm(term, xaAirOptPmapInter(yes, no), tests)))
}

// Verify that two successive fusions keep all three joins' edge values in SSA order.
func xaAirOptStFdChainP() any {
	src := alCat("(air-module fd_chain\n", "  (func f ((test b1) (x i64) (y i64)) -> (i64)\n", "    (block entry ((test b1) (x i64) (y i64)) (br test h1 c1))\n", "    (block h1 () (jump j1 x))\n", "    (block c1 () (jump j1 y))\n", "    (block j1 ((a i64)) (br test h2 c2))\n", "    (block h2 () (= (xh i64) (l.add a x)) (jump j2 xh))\n", "    (block c2 () (= (yc i64) (l.sub a x)) (jump j2 yc))\n", "    (block j2 ((b i64)) (br test h3 c3))\n", "    (block h3 () (= (rh i64) (l.add a b)) (jump j3 rh))\n", "    (block c3 () (= (rc i64) (l.sub a b)) (jump j3 rc))\n", "    (block j3 ((r i64)) (= (s i64) (l.add a b)) (= (v i64) (l.add s r)) (ret v))))")
	pr := xaAirParseStr(src)
	m := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return alTail(pr) }()
	fn := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				alHead(xaAirVerifyMod(m)),
				func() any {
					return func() any {
						idx := xaAirFnBlkidx(fn)
						fd := xaAirOptLFuseDiamondsCore(xaAirFnBlocks(fn), idx, nil, nil)
						p := xaAirOptPruneUnreachableCore(alHead(fd), idx)
						f := xaAirOptRebuildFn(fn, nth(0, p))
						j := alGet(xaAirFnBlkidx(f), "j3")
						return alAnd(
							alTail(fd),
							func() any {
								return alAnd(
									(alLen(xaAirFnBlocks(f)) == 4),
									func() any {
										return alAnd(
											(!(j == nil)),
											func() any {
												return alAnd(
													alEqual(xaAirBlkParams(alVecRef(xaAirFnBlocks(f), j)), []any{[]any{"a", "i64", nil}, []any{"b", "i64", nil}, []any{"r", "i64", nil}}),
													func() any {
														return alHead(xaAirVerifyMod(xaAirMkMod("fd_chain", nil, []any{f}, nil)))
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

// Supply AIR-H cases for propagation, branch-local refinements, and join threading.
// local
func xaAirOptStHFlowSrc() any {
	return alCat("  (func h_facts ((a val) (b val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((a val) (b val))\n", "      (= (s val) (h.fx.add a b))\n", "      (= (s2 val) (h.check (kind fix) s))\n", "      (= (c0 b1) (h.is (kind fix) s2))\n", "      (br c0 ok dead))\n", "    (block ok ()\n", "      (= (p val) (h.cons s2 b))\n", "      (= (p2 val) (h.check (kind pair) p))\n", "      (= (np b1) (h.null? p2))\n", "      (br np dead ok2))\n", "    (block ok2 ()\n", "      (= (v val) (h.vec.new s2 b))\n", "      (= (v2 val) (h.check (kind vec) v))\n", "      (ret v2))\n", "    (block dead ()\n", "      (= (z val) (h.const (i 99)))\n", "      (ret z)))\n", "  (func h_refine_no_hoist ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 then_b else_b))\n", "    (block then_b ()\n", "      (= (xr val) (h.refine x (fact (kind pair))))\n", "      (= (xc val) (h.check (kind pair) xr))\n", "      (ret xc))\n", "    (block else_b ()\n", "      (= (xe val) (h.check (kind pair) x))\n", "      (ret xe)))\n", "  (func h_caret_names ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (^r b1) (h.null? x))\n", "      (= (r val) (h.cdr x))\n", "      (br ^r none some))\n", "    (block none ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block some () (ret r)))\n", "  (func h_jt_join ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (c0 b1) (h.is (kind pair) x))\n", "      (br c0 isp notp))\n", "    (block isp ()\n", "      (= (hd val) (h.car x))\n", "      (jump (join hd)))\n", "    (block notp ()\n", "      (= (nv val) (h.const nil))\n", "      (jump (join nv)))\n", "    (block join ((v val))\n", "      (= (z b1) (h.null? v))\n", "      (br z empty full))\n", "    (block empty ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block full () (ret v)))\n", "  (func h_jt_loop ((x val)) -> (val)\n", "    (attrs (effects alloc move hp trap div))\n", "    (block entry ((x val))\n", "      (= (z val) (h.const (i 0)))\n", "      (= (one val) (h.const (i 1)))\n", "      (= (empty val) (h.const nil))\n", "      (= (start b1) (h.eq z z))\n", "      (= (gate b1) (h.null? x))\n", "      (br gate skip (head start empty z)))\n", "    (block skip () (ret z))\n", "    (block head ((prev b1) (v val) (n val))\n", "      (= (next b1) (h.null? v))\n", "      (br prev body (done n)))\n", "    (block body ()\n", "      (= (m val) (h.add n one))\n", "      (jump (head next z m)))\n", "    (block done ((total val)) (ret total)))\n", "  (func h_cc_chain ((x val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (r val) (h.cdr x))\n", "      (= (z b1) (h.null? r))\n", "      (br z none some))\n", "    (block none ()\n", "      (= (e val) (h.const (i 0)))\n", "      (ret e))\n", "    (block some ()\n", "      (= (a val) (h.car x))\n", "      (ret a)))\n")
}

// Supply AIR-H cases for value numbering, constant folding, and catch isolation.
// local
func xaAirOptStHFoldSrc() any {
	return alCat("  (func h_eq_facts ((x val) (y val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val) (y val))\n", "      (= (p val) (h.cons y y))\n", "      (= (e b1) (h.eq x p))\n", "      (br e same diff))\n", "    (block same ()\n", "      (= (a val) (h.car x))\n", "      (ret a))\n", "    (block diff () (ret y)))\n", "  (func h_gvn_diamond ((x val) (f b1)) -> (val val)\n", "    (block entry ((x val) (f b1))\n", "      (= (a val) (h.car x))\n", "      (br f yes no))\n", "    (block yes () (jump join))\n", "    (block no () (jump join))\n", "    (block join ()\n", "      (= (b val) (h.car x))\n", "      (ret a b)))\n", "  (func h_gvn_false ((x val)) -> (b1)\n", "    (block entry ((x val))\n", "      (= (a b1) (h.is (kind pair) x))\n", "      (br a yes no))\n", "    (block yes () (ret a))\n", "    (block no ()\n", "      (= (b b1) (h.is (kind pair) x))\n", "      (ret b)))\n", "  (func h_cfold_wrap ((x val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val))\n", "      (= (hi val) (h.const (i 1152921504606846975)))\n", "      (= (one val) (h.const (i 1)))\n", "      (= (w val) (h.fx.add hi one))\n", "      (= (big val) (h.add hi one))\n", "      (= (c0 b1) (h.fx.lt w one))\n", "      (br c0 yes_b no_b))\n", "    (block yes_b ()\n", "      (= (s val) (h.fx.add w big))\n", "      (ret s))\n", "    (block no_b ()\n", "      (ret big)))\n", "  (func h_catch_keep () -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ()\n", "      (h.catch.enter (blk hnd))\n", "      (= (c b1) (h.eq nil nil))\n", "      (br c ok dead))\n", "    (block ok ()\n", "      (h.catch.exit)\n", "      (= (r val) (h.const (i 7)))\n", "      (ret r))\n", "    (block dead ()\n", "      (h.catch.exit)\n", "      (= (d val) (h.const (i 8)))\n", "      (ret d))\n", "    (block hnd ((hv val)) (attrs handler)\n", "      (ret hv)))\n", "  (func catch_leak ((x val)) -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((x val))\n", "      (h.catch.enter (blk hnd))\n", "      (= (r val) (call may_throw))\n", "      (= (xf val) (h.check (kind fix) x))\n", "      (h.catch.exit)\n", "      (ret xf))\n", "    (block hnd ((hv val)) (attrs handler)\n", "      (= (x2 val) (h.check (kind fix) x))\n", "      (ret x2)))\n", "  (func vec_subkind ((s val)) -> (b1)\n", "    (attrs (effects trap))\n", "    (block entry ((s val))\n", "      (= (v val) (h.check (kind vec) s))\n", "      (= (is_rf b1) (h.is (kind raw-f64-struct) v))\n", "      (ret is_rf)))\n", "  (func h_eq_t_sym () -> (b1 b1)\n", "    (block entry ()\n", "      (= (ct val) (h.const t))\n", "      (= (cst val) (h.const (sym t)))\n", "      (= (e1 b1) (h.eq ct cst))\n", "      (= (cfoo_u val) (h.const (sym FOO)))\n", "      (= (cfoo_l val) (h.const (sym foo)))\n", "      (= (e2 b1) (h.eq cfoo_u cfoo_l))\n", "      (ret e1 e2)))\n")
}

// Supply AIR-H caller and callee cases for inlining and runtime return facts.
// local
func xaAirOptStHInlineSrc() any {
	return alCat("  (func h_inl_leaf ((x val)) -> (val)\n", "    (attrs (effects alloc trap))\n", "    (block entry ((x val))\n", "      (= (c1 val) (h.const (i 1)))\n", "      (= (r val) (h.fx.add x c1))\n", "      (ret r)))\n", "  (func h_inl_ret_nil ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (ret nil)))\n", "  (func h_inl_noinline ((x val)) -> (val)\n", "    (attrs noinline)\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func h_inl_cap_io ((x val)) -> (val)\n", "    (attrs (caps io))\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func h_inl_2blk ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (jump (done x)))\n", "    (block done ((y val))\n", "      (ret y)))\n", "  (func h_inl_diamond ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (= (c b1) (h.null? x))\n", "      (br c tb fb))\n", "    (block tb ()\n", "      (= (t0 val) (h.const (i 10)))\n", "      (jump (join t0)))\n", "    (block fb ()\n", "      (= (f0 val) (h.const (i 20)))\n", "      (jump (join f0)))\n", "    (block join ((res val))\n", "      (ret res)))\n", "  (func h_inl_loop ((x val)) -> (val)\n", "    (block entry ((x val))\n", "      (jump (hdr x)))\n", "    (block hdr ((v val))\n", "      (= (c b1) (h.null? v))\n", "      (br c done hdr_loop))\n", "    (block hdr_loop ()\n", "      (jump (hdr v)))\n", "    (block done ()\n", "      (ret x)))\n", "  (func h_inl_mv ((x val)) -> (val val)\n", "    (block entry ((x val))\n", "      (jump (done x)))\n", "    (block done ((y val))\n", "      (ret y x)))\n", "  (func h_inl_caller ((a val) (b val)) -> (val val)\n", "    (attrs (effects read write alloc move hp trap) (caps))\n", "    (block entry ((a val) (b val))\n", "      (= (r1 val) (call (sym h_inl_leaf) a))\n", "      (= (r2 val) (call (sym h_inl_ret_nil) nil))\n", "      (= (r3 val) (call (sym h_inl_noinline) r1))\n", "      (= (r4 val) (call (sym h_inl_2blk) r2))\n", "      (= (r5 val) (call (sym h_inl_diamond) r4))\n", "      (= (r6 val) (h.cons r3 r5))\n", "      (ret r6 r1)))\n", "  (func h_inl_rej_multi ((x val)) -> (val val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val))\n", "      (= (a val) (call (sym h_inl_loop) x))\n", "      (= ((b val) (c val)) (call (sym h_inl_mv) a))\n", "      (ret b c)))\n", "  (func h_fxshr_add_fix ((x val)) -> (val val)\n", "    (attrs (effects trap))\n", "    (block entry ((x val))\n", "      (= (xf val) (h.check (kind fix) x))\n", "      (= (k1 val) (h.const (i 1)))\n", "      (= (sh val) (h.fx.shr xf k1))\n", "      (= (c1 val) (h.const (i 10)))\n", "      (= (c5 val) (h.const (i 5)))\n", "      (= (s1 val) (h.add sh c1))\n", "      (= (s2 val) (h.sub c5 sh))\n", "      (= (c2 val) (h.check (kind fix) s1))\n", "      (= (c3 val) (h.check (kind fix) s2))\n", "      (ret c2 c3)))\n", "  (func h_inl_self ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_inl_self) n))\n", "      (ret r)))\n", "  (func h_inl_cap_ok ((a val)) -> (val)\n", "    (attrs (effects trap) (caps io))\n", "    (block entry ((a val))\n", "      (= (r val) (call (sym h_inl_cap_io) a))\n", "      (ret r)))\n", "  (func h_rt_facts ((a val) (b val)) -> (val val val val val)\n", "    (attrs (effects read write alloc move hp trap div sync))\n", "    (block entry ((a val) (b val))\n", "      (= (f val) (call.rt (sym rt_b_f64_add) a b))\n", "      (= (fc val) (h.check (kind f64) f))\n", "      (= (s val) (call.rt (sym rt_b_f64_to_str) fc))\n", "      (= (sc val) (h.check (kind string) s))\n", "      (= (n val) (call.rt (sym rt_b_string_length) sc))\n", "      (= (nc val) (h.check (kind fix) n))\n", "      (= (m val) (call.rt (sym rt_b_make_map)))\n", "      (= (mc val) (h.check (kind map) m))\n", "      (= (y val) (call.rt (sym rt_b_sym) sc))\n", "      (= (yc val) (h.check (kind symbol) y))\n", "      (ret fc sc nc mc yc)))\n", "  (func h_tc_cold ((n val)) -> (val)\n", "    (block entry ((n val))\n", "      (= (c val) (h.const (i 9)))\n", "      (ret c)))\n", "  (func h_tc_fast ((n val)) -> (val)\n", "    (block entry ((n val))\n", "      (= (c b1) (h.null? n))\n", "      (br c cold fast))\n", "    (block fast ()\n", "      (= (r val) (h.const (i 7)))\n", "      (ret r))\n", "    (block cold ()\n", "      (tailcall (sym h_tc_cold) n)))\n", "  (func h_tc_caller ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_tc_fast) n))\n", "      (ret r)))\n", "  (func h_tc_self ((n val)) -> (val)\n", "    (attrs (effects div trap))\n", "    (block entry ((n val))\n", "      (= (c b1) (h.null? n))\n", "      (br c done rec))\n", "    (block rec ()\n", "      (tailcall (sym h_tc_self) n))\n", "    (block done ()\n", "      (ret n)))\n", "  (func h_tc_self_caller ((n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((n val))\n", "      (= (r val) (call (sym h_tc_self) n))\n", "      (ret r)))")
}

// Assemble the shared AIR-H fixture as one module for optimization and verification.
// local
func xaAirOptStHSrc() any {
	return alCat("(air-module opt_h_test\n", xaAirOptStHFlowSrc(), xaAirOptStHFoldSrc(), xaAirOptStHInlineSrc(), ")\n")
}

// Supply AIR-L cases for allocation coalescing and integer strength reduction.
// local
func xaAirOptStLStrengthSrc() any {
	return alCat("  (func l_sr_tag0 ((x i64) (fv val fix)) -> (val val i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (fv val fix))\n", "      (= (w0 i64) (l.val.bits fv))\n", "      (= (w1 i64) (l.mul x (i 8)))\n", "      (= (w2 i64) (l.add w0 w1))\n", "      (= (w3 i64) (l.add w2 (i 0)))\n", "      (= (fx0 val) (l.fix.word w3))\n", "      (= (rt1 i64) (l.val.bits fx0))\n", "      (= (rt2 val) (l.fix.word w0))\n", "      (= (dead i64) (l.add (i 10) (i 20)))\n", "      (= (cmp b1) (l.lt (i 3) (i 5)))\n", "      (br cmp pt deadb))\n", "    (block pt ()\n", "      (jump (done fx0 rt2 rt1)))\n", "    (block deadb ()\n", "      (= (z i64) (l.sdiv x (i 0)))\n", "      (ret fv fv x))\n", "    (block done ((r0 val) (r1 val) (r2 i64))\n", "      (ret r0 r1 r2)))\n", "  (func l_coalesce_ok ((a val) (b val) (c val)) -> (val)\n", "    (attrs (effects alloc move hp))\n", "    (block entry ((a val) (b val) (c val))\n", "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p1 (i 8) a)\n", "      (l.store (type val) p1 (i 16) b)\n", "      (= (v1 val) (l.tag p1 (i 1)))\n", "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p2 (i 8) v1)\n", "      (l.store (type val) p2 (i 16) c)\n", "      (= (v2 val) (l.tag p2 (i 1)))\n", "      (ret v2)))\n", "  (func l_coalesce_barrier ((a val) (b val) (d i64) (d2 i64)) -> (val)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((a val) (b val) (d i64) (d2 i64))\n", "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p1 (i 8) a)\n", "      (l.store (type val) p1 (i 16) b)\n", "      (= (v1 val) (l.tag p1 (i 1)))\n", "      (= (q i64) (l.sdiv d d2))\n", "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p2 (i 8) v1)\n", "      (l.store (type val) p2 (i 16) b)\n", "      (= (v2 val) (l.tag p2 (i 1)))\n", "      (ret v2)))\n", "  (func l_valbits_const ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (c8 val) (h.const (i 8)))\n", "      (= (w8 i64) (l.val.bits c8))\n", "      (= (m i64) (l.mul x w8))\n", "      (= (c0 val) (h.const (i 0)))\n", "      (= (w0 i64) (l.val.bits c0))\n", "      (= (r i64) (l.add m w0))\n", "      (= (cn val) (h.const nil))\n", "      (= (wn i64) (l.val.bits cn))\n", "      (= (rn b1) (l.eq wn (i 7)))\n", "      (br rn then_b else_b))\n", "    (block then_b ()\n", "      (ret r))\n", "    (block else_b ()\n", "      (ret x)))\n", "  (func l_udivrem_sr ((x i64) (y i32)) -> (i64 i64 i64 i64 i64 i32)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (y i32))\n", "      (= (q8 i64) (l.udiv x (i 8)))\n", "      (= (r8 i64) (l.urem x (i 8)))\n", "      (= (q3 i64) (l.udiv x (i 3)))\n", "      (= (r7 i64) (l.urem x (i 7)))\n", "      (= (q0 i64) (l.udiv x (i 0)))\n", "      (= (q32 i32) (l.udiv y (i 3)))\n", "      (ret q8 r8 q3 r7 q0 q32)))\n")
}

// Supply AIR-L cases for select/branch folding, tag extraction, and f64 forwarding.
// local
func xaAirOptStLSelectBoxSrc() any {
	return alCat("  (func l_cbr_select ((a f64) (b f64) (flag b1)) -> (i64)\n", "    (block entry ((a f64) (b f64) (flag b1))\n", "      (br flag fast slow))\n", "    (block fast ()\n", "      (= (c b1) (l.fcmp (sym ogt) a b))\n", "      (= (vt val) (h.const t))\n", "      (= (vn val) (h.const nil))\n", "      (= (s val) (l.select c vt vn))\n", "      (jump (join s)))\n", "    (block slow ()\n", "      (= (k b1) (l.fcmp (sym olt) a b))\n", "      (= (vt2 val) (h.const t))\n", "      (= (vn2 val) (h.const nil))\n", "      (= (sv val) (l.select k vt2 vn2))\n", "      (jump (join sv)))\n", "    (block join ((r0 val))\n", "      (= (bits i64) (l.val.bits r0))\n", "      (= (is_nil b1) (l.eq bits (i 7)))\n", "      (br is_nil f_blk t_blk))\n", "    (block t_blk ()\n", "      (ret (i 1)))\n", "    (block f_blk ()\n", "      (ret (i 0))))\n", "  (func l_cbr_keep_multi ((a f64) (b f64)) -> (val)\n", "    (block entry ((a f64) (b f64))\n", "      (= (c b1) (l.fcmp (sym ogt) a b))\n", "      (= (vt val) (h.const t))\n", "      (= (vn val) (h.const nil))\n", "      (= (s val) (l.select c vt vn))\n", "      (jump (join s)))\n", "    (block join ((r0 val))\n", "      (= (bits i64) (l.val.bits r0))\n", "      (= (is_nil b1) (l.eq bits (i 7)))\n", "      (br is_nil f_blk t_blk))\n", "    (block t_blk ()\n", "      (ret r0))\n", "    (block f_blk ()\n", "      (ret r0)))\n", "  (func l_tag_valbits_and7 () -> (i64)\n", "    (attrs (effects alloc move hp))\n", "    (block entry ()\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (b i64) (l.val.bits v))\n", "      (= (tg i64) (l.and b (i 7)))\n", "      (= (c b1) (l.eq tg (i 5)))\n", "      (br c ok bad))\n", "    (block ok ()\n", "      (ret tg))\n", "    (block bad ()\n", "      (ret (i 0))))\n", "  (func l_f64_box_fwd ((x f64)) -> (f64)\n", "    (attrs (effects read write alloc move hp))\n", "    (block entry ((x f64))\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) p (i 8) x)\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (y f64) (l.load (type f64) v (i 3)))\n", "      (= (z f64) (l.fadd y x))\n", "      (ret z)))\n", "  (func l_f64_box_barrier ((x f64) (k i64)) -> (f64 val)\n", "    (attrs (effects read write alloc move hp))\n", "    (block entry ((x f64) (k i64))\n", "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) p (i 8) x)\n", "      (= (v val) (l.tag p (i 5)))\n", "      (= (p2 ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type i64) p2 (i 8) k)\n", "      (= (v2 val) (l.tag p2 (i 5)))\n", "      (= (y f64) (l.load (type f64) v (i 3)))\n", "      (ret y v2)))\n")
}

// Supply AIR-L cases for arithmetic rewrites, guarded reuse, and load barriers.
// local
func xaAirOptStLArithGvnSrc() any {
	return alCat("  (func l_sar_shl_61 ((b8 i8) (u i64)) -> (i64 i64)\n", "    (block entry ((b8 i8) (u i64))\n", "      (= (z i64) (l.zext (type i64) b8))\n", "      (= (s1 i64) (l.shl z (i 3)))\n", "      (= (r1 i64) (l.sar s1 (i 3)))\n", "      (= (s2 i64) (l.shl u (i 3)))\n", "      (= (r2 i64) (l.sar s2 (i 3)))\n", "      (ret r1 r2)))\n", "  (func l_masked_shifts ((x i64) (n i64) (w i32)) -> (i64 i32 i64)\n", "    (block entry ((x i64) (n i64) (w i32))\n", "      (= (m i64) (l.and (i 63) n))\n", "      (jump (shift)))\n", "    (block shift ()\n", "      (= (a i64) (l.shr x m))\n", "      (= (b i32) (l.sar w m))\n", "      (ret a b m)))\n", "  (func l_sdivrem_sr ((x i64) (fv val fix)) -> (i64 i64 i64 i64 i64 i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (fv val fix))\n", "      (= (q2 i64) (l.sdiv x (i 2)))\n", "      (= (r4 i64) (l.srem x (i 4)))\n", "      (= (q3 i64) (l.sdiv x (i 3)))\n", "      (= (r7 i64) (l.srem x (i 7)))\n", "      (= (q1b i64) (l.sdiv x (i 1000000007)))\n", "      (= (wb i64) (l.val.bits fv))\n", "      (= (tg0 i64) (l.and wb (i 7)))\n", "      (ret q2 r4 q3 r7 q1b tg0)))\n", "  (func l_add_sub_reassoc ((x i64)) -> (i64 i64 i64 i64)\n", "    (block entry ((x i64))\n", "      (= (a1 i64) (l.add x (i 8)))\n", "      (= (a2 i64) (l.add a1 (i 16)))\n", "      (= (b1 i64) (l.add x (i 10)))\n", "      (= (b2 i64) (l.sub b1 (i 10)))\n", "      (= (c1 i64) (l.add x (i 5)))\n", "      (= (c2 i64) (l.sub c1 (i 12)))\n", "      (= (d1 i64) (l.add x (i 2000000000)))\n", "      (= (d2 i64) (l.add d1 (i 2000000000)))\n", "      (ret a2 b2 c2 d2)))\n", "  (func l_gvn_guard ((x i64) (n i64)) -> (i64)\n", "    (block entry ((x i64) (n i64))\n", "      (= (a b1) (l.ult x n))\n", "      (br a yes no))\n", "    (block yes ()\n", "      (= (yt b1) (l.ult x n))\n", "      (br yt (out (i 1)) wrong))\n", "    (block no ()\n", "      (= (nt b1) (l.ult x n))\n", "      (br nt wrong (out (i 2))))\n", "    (block wrong () (ret (i 3)))\n", "    (block out ((v i64)) (ret v)))\n", "  (func l_gvn_valload ((v val)) -> (i64 i64)\n", "    (block entry ((v val))\n", "      (= (a i64) (l.load (type i64) v (i -5)))\n", "      (= (b i64) (l.load (type i64) v (i -5)))\n", "      (ret a b)))\n", "  (func l_jt_noparam ((x i64) (z i64)) -> (i64)\n", "    (block entry ((x i64) (z i64))\n", "      (= (c b1) (l.eq x (i 7)))\n", "      (br c pa j))\n", "    (block pa ()\n", "      (= (y i64) (l.add x (i 1)))\n", "      (= (e b1) (l.eq z (i 9)))\n", "      (br e out j))\n", "    (block out () (ret y))\n", "    (block j ()\n", "      (= (d b1) (l.eq x (i 7)))\n", "      (br d yes no))\n", "    (block yes () (ret (i 1)))\n", "    (block no () (ret (i 2))))\n", "  (func l_gvn_store ((p ptr)) -> (i64 i64)\n", "    (block entry ((p ptr))\n", "      (= (a i64) (l.load (type i64) p (i 0)))\n", "      (l.store (type i64) p (i 0) (i 42))\n", "      (= (b i64) (l.load (type i64) p (i 0)))\n", "      (ret a b)))\n", "  (func l_gvn_safepoint ((v val) (flag b1)) -> (i64 i64)\n", "    (block entry ((v val) (flag b1))\n", "      (= (a i64) (l.val.bits v))\n", "      (br flag call_arm join))\n", "    (block call_arm ()\n", "      (= (w val) (call.rt (sym rt_b_cons) v v))\n", "      (jump join))\n", "    (block join ()\n", "      (= (b i64) (l.val.bits v))\n", "      (ret a b)))\n", "  (func l_gvn_immutable ((v val (immutable))) -> (i64 i64)\n", "    (block entry ((v val (immutable)))\n", "      (= (a i64) (l.load.imm (type i64) v (i 0)))\n", "      (= (b i64) (l.load.imm (type i64) v (i 0)))\n", "      (ret a b)))\n")
}

// Supply AIR-L cases for CFG cleanup and metadata preservation across block rewrites.
// local
func xaAirOptStLCfgSrc() any {
	return alCat("  (func l_zext_cmp ((f b1)) -> (b1)\n", "    (block entry ((f b1))\n", "      (= (w i64) (l.zext (type i64) f))\n", "      (= (p b1) (l.eq (i 1) w))\n", "      (ret p)))\n", "  (func l_tag_cse_spred ((v val) (flag b1)) -> (i64 i64)\n", "    (block entry ((v val) (flag b1))\n", "      (= (b0 i64) (l.val.bits v))\n", "      (= (t0 i64) (l.and b0 (i 7)))\n", "      (br flag single_p other_p))\n", "    (block single_p ()\n", "      (= (b1 i64) (l.val.bits v))\n", "      (= (t1 i64) (l.and b1 (i 7)))\n", "      (jump (join t1)))\n", "    (block other_p ()\n", "      (jump (join t0)))\n", "    (block join ((jv i64))\n", "      (= (b2 i64) (l.val.bits v))\n", "      (ret jv b2)))\n", "  (func l_inv_bparam ((x val) (n i64)) -> (val i64)\n", "    (block entry ((x val) (n i64))\n", "      (jump (hdr x n)))\n", "    (block hdr ((px val) (pn i64)) (attrs loop-header)\n", "      (= (c b1) (l.gt pn (i 0)))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (n1 i64) (l.sub pn (i 1)))\n", "      (jump (hdr px n1)))\n", "    (block done ()\n", "      (ret px pn)))\n", "  (func l_merge_chain ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (a i64) (l.add x (i 1)))\n", "      (jump (b1 a)))\n", "    (block b1 ((p1 i64))\n", "      (= (b i64) (l.add p1 (i 2)))\n", "      (jump (b2 b)))\n", "    (block b2 ((p2 i64))\n", "      (ret p2)))\n", "  (func l_merge_cold_split ((x i64) (f b1)) -> (i64)\n", "    (block entry ((x i64) (f b1))\n", "      (br f hot_b cold_pre))\n", "    (block hot_b ()\n", "      (jump cold_dst))\n", "    (block cold_pre ()\n", "      (ret x))\n", "    (block cold_dst () (attrs cold)\n", "      (ret (i 0))))\n", "  (func l_sc_imm_keep ((x val (immutable)) (v val)) -> (val)\n", "    (attrs (effects write) (caps))\n", "    (block entry ((x val (immutable)) (v val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val))\n", "      (l.store.wb p (i 8) v)\n", "      (ret p)))\n", "  (func l_sc_const_keep ((v val)) -> (val)\n", "    (attrs (effects write) (caps))\n", "    (block entry ((v val))\n", "      (= (c val) (h.const (i 0)))\n", "      (jump (b1 c)))\n", "    (block b1 ((p val))\n", "      (l.store.wb p (i 8) v)\n", "      (ret p)))\n", "  (func l_sc_hrefine_keep ((x val)) -> (val i64)\n", "    (attrs (effects) (caps))\n", "    (block entry ((x val))\n", "      (= (k i64) (l.val.bits x))\n", "      (jump b1))\n", "    (block b1 ()\n", "      (= (rx val) (h.refine x (fact fix)))\n", "      (ret rx k)))\n", "  (func l_sc_hcase_keep ((x val) (a i64) (b i64)) -> (i64)\n", "    (attrs (effects trap) (caps))\n", "    (block entry ((x val) (a i64) (b i64))\n", "      (h.case x (((i 1) (t1 b))) (default (t1 b)))\n", "      (jump (t1 a)))\n", "    (block t1 ((p i64))\n", "      (ret p)))\n", "  (func l_sc_lenof_rename ((x val) (base ptr)) -> (i64)\n", "    (attrs (effects read) (caps))\n", "    (block entry ((x val) (base ptr))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val))\n", "      (= (n i64) (l.load (type i64) base (i 0)) (facts (len-of p)))\n", "      (ret n)))\n", "  (func l_sc_atomic_tag ((x val)) -> (i64)\n", "    (attrs (effects read sync) (caps))\n", "    (block entry ((x val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val (tag 1)))\n", "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n", "      (ret v)))\n", "  (func l_sc_atomic_kind ((x val)) -> (i64)\n", "    (attrs (effects read sync) (caps))\n", "    (block entry ((x val))\n", "      (jump (b1 x)))\n", "    (block b1 ((p val (kind pair)))\n", "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n", "      (ret v)))")
}

// Assemble the shared AIR-L fixture as one module for optimization and verification.
// local
func xaAirOptStLSrc() any {
	return alCat("(air-module opt_l_test\n", xaAirOptStLStrengthSrc(), xaAirOptStLSelectBoxSrc(), xaAirOptStLArithGvnSrc(), xaAirOptStLCfgSrc(), ")\n")
}

// Optimize the capability-rejected caller for the inlining check, or return nil on error.
// local
func xaAirOptStCapRejFn() any {
	capSrc := alCat("(air-module cap_rej_test\n", "  (func cap_callee ((x val)) -> (val)\n", "    (attrs (caps io))\n", "    (block entry ((x val))\n", "      (ret x)))\n", "  (func cap_caller ((a val)) -> (val)\n", "    (attrs (effects trap) (caps))\n", "    (block entry ((a val))\n", "      (= (r val) (call (sym cap_callee) a))\n", "      (ret r))))\n")
	capP := xaAirParseStr(capSrc)
	capO := func() any { if alTruthy(xaAirErrP(capP)) { return capP }; return xaAirOptHMod(alTail(capP)) }()
	fnCapRej := func() any { if alTruthy(xaAirErrP(capO)) { return nil }; return xaAirOptStFindFn(alTail(capO), "cap_caller") }()
	return fnCapRej
}

// Capture the verifier result and optimized caller for the unprivileged effect check.
// local
func xaAirOptStUnprivEffResults() any {
	effSrc := alCat("(air-module unpriv_eff_test\n", "  (func f ((a val) (b val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps))\n", "    (block entry ((a val) (b val))\n", "      (= (p val) (call.rt (sym rt_b_cons) a b) (eff read))\n", "      (ret p))))\n")
	effP := xaAirParseStr(effSrc)
	effO := func() any { if alTruthy(xaAirErrP(effP)) { return effP }; return xaAirOptLMod(alTail(effP)) }()
	effV := func() any { if alTruthy(xaAirErrP(effO)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(effO)) }()
	fnEffUnpriv := func() any { if alTruthy(xaAirErrP(effO)) { return nil }; return xaAirOptStFindFn(alTail(effO), "f") }()
	return alCons(effV, fnEffUnpriv)
}

// Check optimizer primitives and AIR-H facts, folding, and catch isolation in suite order.
// local
func xaAirOptStHChecks(hver any, fnHf any, fxInst any, consInst any, vecInst any, fnHn any, fnHc any, fnHk any, fnCl any, clHndChkKept any, fnVs any, refinedFlist any, fnEq any, eqInsts any) any {
	return []any{
		xaAirOptStCheck(xaAirOptStDceVectorP(), "dce-vector-reuse"),
		xaAirOptStCheck(xaAirOptStOpShortcutsP(), "op-shortcuts-match-metadata"),
		xaAirOptStCheck(xaAirOptStGvnPrecomputedComplementP(), "h-gvn-precomputed-complement"),
		xaAirOptStCheck(xaAirOptStFdChainP(), "l-fuse-diamond-chain"),
		xaAirOptStCheck((!(alHead(hver) == nil)), "h-verify"),
		xaAirOptStCheck(
			((!(fnHf == nil)) && (xaAirOptStCountOp(fnHf, "h.check") == 0)),
			"h-check-elided",
		),
		xaAirOptStCheck(((!(fnHf == nil)) && (alLen(xaAirFnBlocks(fnHf)) == 3)), "h-dead-blk-pruned"),
		xaAirOptStCheck(
			alAnd((!(fxInst == nil)), func() any { return xaAirVHasFactP(xaAirInstFacts(fxInst), "fix") }),
			"h-fact-fix",
		),
		xaAirOptStCheck(
			alAnd(
				(!(consInst == nil)),
				func() any {
					return xaAirOptListHasEqP(xaAirInstFacts(consInst), []any{"kind", "pair"})
				},
			),
			"h-fact-pair",
		),
		xaAirOptStCheck(
			alAnd(
				(!(vecInst == nil)),
				func() any {
					return xaAirOptListHasEqP(xaAirInstFacts(vecInst), []any{"kind", "vec"})
				},
			),
			"h-fact-vec",
		),
		xaAirOptStCheck(
			((!(fnHn == nil)) && (xaAirOptStCountOp(fnHn, "h.check") == 1)),
			"h-no-hoist-refine",
		),
		xaAirOptStCheck(
			alAnd((!(fnHc == nil)), func() any { return xaAirOptStHasConstIP(fnHc, -1152921504606846976) }),
			"h-fx-wrap-fold",
		),
		xaAirOptStCheck(((!(fnHc == nil)) && (xaAirOptStCountOp(fnHc, "h.add") == 1)), "h-bigint-kept"),
		xaAirOptStCheck(((!(fnHc == nil)) && (alLen(xaAirFnBlocks(fnHc)) == 2)), "h-br-folded"),
		xaAirOptStCheck(((!(fnHk == nil)) && (alLen(xaAirFnBlocks(fnHk)) == 3)), "h-catch-kept"),
		xaAirOptStCheck(
			alAnd(
				(!(fnCl == nil)),
				func() any {
					return alAnd(clHndChkKept, func() any { return (xaAirOptStCountOp(fnCl, "h.check") == 2) })
				},
			),
			"h-catch-no-leak",
		),
		xaAirOptStCheck(
			alAnd(
				(!(fnVs == nil)),
				func() any {
					return alAnd(
						(xaAirOptStCountOp(fnVs, "h.is") == 1),
						func() any {
							return alAnd(
								(xaAirOptHFactsDisjointP([]any{[]any{"kind", "vec"}}, "raw-f64-struct") == nil),
								func() any {
									return alAnd(
										xaAirOptHFactsSatisfyP([]any{[]any{"kind", "raw-f64-struct"}}, "vec"),
										func() any {
											return alAnd(
												xaAirOptHFactsSatisfyP(refinedFlist, "raw-f64-struct"),
												func() any {
													return xaAirOptHFactsDisjointP(refinedFlist, "raw-i64-struct")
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
			"h-vec-subkind-sym",
		),
		xaAirOptStCheck(
			alAnd(
				(!(fnEq == nil)),
				func() any {
					return alAnd(
						(!(eqInsts == nil)),
						func() any {
							return alAnd(
								(xaAirOptStCountOp(fnEq, "h.eq") == 2),
								func() any {
									return xaAirOptStAllHeqTrueP(eqInsts, 0, alLen(eqInsts))
								},
							)
						},
					)
				},
			),
			"h-eq-t-sym-fold",
		),
	}
}

// Check AIR-L strength reduction, allocation batching, and select rewrites in suite order.
// local
func xaAirOptStLStrengthChecks(lver any, fnLs any, fnLc any, fnLb any, fnLvc any, shlLvc any, fnLms any, fnSum2 any, fnLud any, fnCbr any, fnCbk any) any {
	return []any{
		xaAirOptStCheck((!(alHead(lver) == nil)), "l-verify"),
		xaAirOptStCheck(
			((!(fnLs == nil)) && (xaAirOptStCountOp(fnLs, "l.mul") == 0)),
			"l-sr-mul-to-shl",
		),
		xaAirOptStCheck(
			((!(fnLs == nil)) && (xaAirOptStCountOp(fnLs, "l.shl") == 1)),
			"l-sr-shl-emitted",
		),
		xaAirOptStCheck(
			((!(fnLs == nil)) && (xaAirOptStCountAttr(fnLs, "l.fix.word", "tag0", true) == 1)),
			"l-tag0-fixword",
		),
		xaAirOptStCheck(
			((!(fnLs == nil)) && (xaAirOptStCountOp(fnLs, "l.val.bits") == 1)),
			"l-roundtrip-valbits",
		),
		xaAirOptStCheck(
			((!(fnLs == nil)) && (xaAirOptStCountOp(fnLs, "l.fix.word") == 1)),
			"l-roundtrip-fixword",
		),
		xaAirOptStCheck(((!(fnLs == nil)) && (alLen(xaAirFnBlocks(fnLs)) == 1)), "l-jump-thread-prune"),
		xaAirOptStCheck(((!(fnLs == nil)) && ((xaAirFnEffects(fnLs) & 32) == 0)), "l-fix-effects"),
		xaAirOptStCheck(
			((!(fnLc == nil)) && (xaAirOptStCountAttr(fnLc, "l.alloc", "alloc-batch-total", 48) == 1)),
			"l-coalesce-leader",
		),
		xaAirOptStCheck(
			((!(fnLc == nil)) && (xaAirOptStCountAttr(fnLc, "l.alloc", "alloc-batch-member", true) == 1)),
			"l-coalesce-member",
		),
		xaAirOptStCheck(
			((!(fnLb == nil)) && (xaAirOptStCountAttr(fnLb, "l.alloc", "alloc-batch-member", true) == 0)),
			"l-coalesce-barrier",
		),
		xaAirOptStCheck(
			((!(fnLvc == nil)) &&
				(xaAirOptStCountOp(fnLvc, "l.val.bits") == 0) &&
				(xaAirOptStCountOp(fnLvc, "l.mul") == 0) &&
				(xaAirOptStCountOp(fnLvc, "l.add") == 0)),
			"l-valbits-const-fold",
		),
		xaAirOptStCheck(
			((!(shlLvc == nil)) && alEqual(nth(1, xaAirInstArgs(shlLvc)), []any{alSym("imm-i"), 6})),
			"l-valbits-const-shl6",
		),
		xaAirOptStCheck(
			((!(fnLms == nil)) &&
				(xaAirOptStCountOp(fnLms, "l.and") == 1) &&
				alEqual(nth(1, xaAirInstArgs(xaAirOptStFindInst(fnLms, "l.shr"))), []any{alSym("var"), "n"}) &&
				alEqual(nth(1, xaAirInstArgs(xaAirOptStFindInst(fnLms, "l.sar"))), []any{alSym("var"), "n"})),
			"l-bypass-mod64-shift-count-only",
		),
		xaAirOptStCheck(
			((!(fnLvc == nil)) && (alLen(xaAirFnBlocks(fnLvc)) == 1)),
			"l-valbits-nil-prune",
		),
		xaAirOptStCheck(
			((!(fnSum2 == nil)) &&
				(xaAirOptStCountOp(fnSum2, "l.val.bits") == 1) &&
				(xaAirOptStCountOp(fnSum2, "l.add.ovf") == 0)),
			"e2e-sum2-const-valbits",
		),
		xaAirOptStCheck(
			((!(fnLud == nil)) &&
				(xaAirOptStCountOp(fnLud, "l.udiv") == 2) &&
				(xaAirOptStCountOp(fnLud, "l.urem") == 0) &&
				(xaAirOptStCountOp(fnLud, "l.umulh") == 2) &&
				(xaAirOptStCountOp(fnLud, "l.and") == 1)),
			"l-udivrem-sr",
		),
		xaAirOptStCheck(
			((!(fnCbr == nil)) &&
				(xaAirOptStCountOp(fnCbr, "l.select") == 0) &&
				(xaAirOptStCountOp(fnCbr, "l.val.bits") == 0)),
			"l-cbr-select-elim",
		),
		xaAirOptStCheck(
			((!(fnCbk == nil)) && (xaAirOptStCountOp(fnCbk, "l.select") == 1)),
			"l-cbr-keep-multi-use",
		),
	}
}

// Check which AIR-H calls inline and which checks survive propagation in suite order.
// local
func xaAirOptStHInlineChecks(fnInlc any, fnInlrj any, fnFxshr any, fnInls any, fnInlio any, fnCapRej any, fnRtf any, fnTcc any, fnTcs any) any {
	return []any{
		xaAirOptStCheck(xaAirOptStCallSpecializationP(), "h-known-call-specialization"),
		xaAirOptStCheck(
			((!(fnTcc == nil)) && (xaAirOptStCountCallee(fnTcc, "h_tc_fast") == 0)),
			"h-inline-cold-tailcall-helper",
		),
		xaAirOptStCheck(
			((!(fnTcs == nil)) && (xaAirOptStCountCallee(fnTcs, "h_tc_self") >= 1)),
			"h-inline-no-self-tailcall",
		),
		xaAirOptStCheck(
			((!(fnInlc == nil)) &&
				(xaAirOptStCountOp(fnInlc, "call") == 1) &&
				(alLen(xaAirFnBlocks(fnInlc)) >= 5) &&
				(xaAirOptStCountOp(fnInlc, "h.fx.add") == 1)),
			"h-inline-leaf-multiblk",
		),
		xaAirOptStCheck(
			alAnd(
				fnInlrj,
				func() any {
					return ((xaAirOptStCountOp(fnInlrj, "call") == 1) &&
						alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(xaAirOptStFindInst(fnInlrj, "call")))), "h_inl_loop"))
				},
			),
			"h-inline-reject-loop-accept-mv",
		),
		xaAirOptStCheck(
			((!(fnFxshr == nil)) && (xaAirOptStCountOp(fnFxshr, "h.check") == 1)),
			"h-fxshr-add-fix",
		),
		xaAirOptStCheck(
			((!(fnInls == nil)) && (xaAirOptStCountOp(fnInls, "call") == 1)),
			"h-inline-no-self",
		),
		xaAirOptStCheck(
			((!(fnInlio == nil)) && (xaAirOptStCountOp(fnInlio, "call") == 0)),
			"h-inline-caps-ok",
		),
		xaAirOptStCheck(
			((!(fnCapRej == nil)) && (xaAirOptStCountOp(fnCapRej, "call") == 1)),
			"h-inline-caps-reject",
		),
		xaAirOptStCheck(
			((!(fnRtf == nil)) && (xaAirOptStCountOp(fnRtf, "h.check") == 0)),
			"h-rt-proven-facts",
		),
	}
}

// Check AIR-L numeric and tagged-value rewrites in suite order.
// local
func xaAirOptStLNumericChecks(fnLtg any, fnLff any, fnLfb any, fnLss any, fnLsd any, fnLas any, fnLtc any) any {
	return []any{
		xaAirOptStCheck(
			((!(fnLtg == nil)) &&
				(xaAirOptStCountOp(fnLtg, "l.and") == 0) &&
				(alLen(xaAirFnBlocks(fnLtg)) == 1)),
			"l-tag-valbits-and7",
		),
		xaAirOptStCheck(
			((!(fnLff == nil)) && (xaAirOptStCountOp(fnLff, "l.load") == 0)),
			"l-f64-box-fwd",
		),
		xaAirOptStCheck(
			((!(fnLfb == nil)) && (xaAirOptStCountOp(fnLfb, "l.load") == 1)),
			"l-f64-box-barrier",
		),
		xaAirOptStCheck(
			((!(fnLss == nil)) &&
				(xaAirOptStCountOp(fnLss, "l.sar") == 1) &&
				(xaAirOptStCountOp(fnLss, "l.shl") == 1)),
			"l-sar-shl-61",
		),
		xaAirOptStCheck(
			((!(fnLsd == nil)) &&
				(xaAirOptStCountOp(fnLsd, "l.sdiv") == 0) &&
				(xaAirOptStCountOp(fnLsd, "l.srem") == 0) &&
				(xaAirOptStCountOp(fnLsd, "l.mulh") == 3) &&
				(xaAirOptStCountOp(fnLsd, "l.and") == 0)),
			"l-sdivrem-sr-tag0",
		),
		xaAirOptStCheck(
			((!(fnLas == nil)) &&
				(xaAirOptStCountOp(fnLas, "l.add") == 3) &&
				(xaAirOptStCountOp(fnLas, "l.sub") == 1)),
			"l-add-sub-reassoc",
		),
		xaAirOptStCheck(
			((!(fnLtc == nil)) &&
				(xaAirOptStCountOp(fnLtc, "l.val.bits") == 1) &&
				(xaAirOptStCountOp(fnLtc, "l.and") == 1)),
			"l-tag-cse-at-join",
		),
	}
}

// Check value numbering, edge facts, and jump threading across both IR levels in suite order.
// local
func xaAirOptStEdgeChecks(fnGvh any, fnGvf any, fnGvg any, fnGvs any, fnGva any, fnGvi any, fnJtj any, fnJtloop any, fnCcc any, fnEqf any, fnGvv any, fnJtl any, fnCrt any) any {
	return []any{
		xaAirOptStCheck(
			alAnd(fnGvh, func() any { return (xaAirOptStCountOp(fnGvh, "h.car") == 1) }),
			"h-gvn-diamond",
		),
		xaAirOptStCheck(
			alAnd(
				fnGvf,
				func() any {
					return ((xaAirOptStCountOp(fnGvf, "h.is") == 1) && (xaAirOptStCountOp(fnGvf, "h.eq") == 1))
				},
			),
			"h-gvn-false-edge",
		),
		xaAirOptStCheck(
			alAnd(
				fnGvg,
				func() any {
					return ((xaAirOptStCountOp(fnGvg, "l.ult") == 1) && (alGet(xaAirFnBlkidx(fnGvg), "wrong") == nil))
				},
			),
			"l-gvn-both-bounds-edges",
		),
		xaAirOptStCheck(
			alAnd(fnGvs, func() any { return (xaAirOptStCountOp(fnGvs, "l.load") == 2) }),
			"l-gvn-mutable-load",
		),
		xaAirOptStCheck(
			alAnd(fnGva, func() any { return (xaAirOptStCountOp(fnGva, "l.val.bits") == 2) }),
			"l-gvn-safepoint-arm",
		),
		xaAirOptStCheck(
			alAnd(fnGvi, func() any { return (xaAirOptStCountOp(fnGvi, "l.load.imm") == 1) }),
			"l-gvn-immutable-load",
		),
		xaAirOptStCheck(
			alAnd(
				xaAirOptStFalseEdgeBypassedP(fnJtj, "entry", "notp", "empty"),
				func() any {
					return (xaAirOptStCountOp(fnJtj, "h.null?") == 1)
				},
			),
			"h-jt-decided-nil-edge",
		),
		xaAirOptStCheck(
			alAnd(fnJtloop, func() any { return alEqual(xaAirOptStJumpTarget(fnJtloop, "body"), "head") }),
			"h-jt-unannotated-loop",
		),
		xaAirOptStCheck(
			alAnd(fnCcc, func() any { return (xaAirOptStCountAttr(fnCcc, "h.car", "k0", "pair") == 1) }),
			"h-cdr-non-nil-pair-src",
		),
		xaAirOptStCheck(
			alAnd(fnEqf, func() any { return (xaAirOptStCountAttr(fnEqf, "h.car", "k0", "pair") == 1) }),
			"h-eq-edge-shares-facts",
		),
		xaAirOptStCheck(
			alAnd(fnGvv, func() any { return (xaAirOptStCountOp(fnGvv, "l.load") == 1) }),
			"l-gvn-val-base-load",
		),
		xaAirOptStCheck(
			alAnd(
				fnJtl,
				func() any {
					return ((alGet(xaAirFnBlkidx(fnJtl), "j") == nil) && (xaAirOptStCountOp(fnJtl, "l.eq") == 2))
				},
			),
			"l-jt-paramless-join",
		),
		xaAirOptStCheck(
			alAnd(fnCrt, func() any { return (xaAirOptStCountOp(fnCrt, "h.cdr") == 1) }),
			"h-caret-ssa-names",
		),
		xaAirOptStCheck(xaAirOptStJtBigintP(), "jt-bigint-words"),
		xaAirOptStCheck(xaAirOptStJtFixWordP(), "jt-fix-word-masks"),
		xaAirOptStCheck(xaAirOptStJtNarrowP(), "jt-narrow-int-no-fold"),
		xaAirOptStCheck(xaAirOptStJtWideJoinP(), "jt-wide-join-region-walk"),
		xaAirOptStCheck(xaAirOptStJtMergeUseP(), "jt-merge-use-not-threaded"),
		xaAirOptStCheck(xaAirOptStRefoldE2eP(), "h-refold-single-pred-kind"),
		xaAirOptStCheck(xaAirOptStJtEntryOtherP(), "jt-entry-other-not-threaded"),
		xaAirOptStCheck(xaAirOptStRefoldCascadeP(), "h-refold-cascade-fixpoint"),
		xaAirOptStCheck(xaAirOptStRefoldRepeatP(), "h-refold-repeat-after-cfold"),
		xaAirOptStCheck(xaAirOptStFactsDeadEdgeP(), "h-facts-dead-edge-joins"),
	}
}

// Check AIR-L block simplification and the diamond fusion safety gates in suite order.
// local
func xaAirOptStCfgChecks(fnZb any, fnInvp any, fnMch any, fnMcs any, lenofLd any) any {
	return []any{
		xaAirOptStCheck(
			alAnd(
				fnZb,
				func() any {
					return ((xaAirOptStCountOp(fnZb, "l.zext") == 0) && (xaAirOptStCountOp(fnZb, "l.eq") == 0))
				},
			),
			"l-zext-b1-cmp",
		),
		xaAirOptStCheck(
			alAnd(
				fnInvp,
				func() any {
					return (xaListLen(xaAirBlkParams(alVecRef(xaAirFnBlocks(fnInvp), 1))) == 1)
				},
			),
			"l-inv-bparam-elim",
		),
		xaAirOptStCheck(
			alAnd(fnMch, func() any { return (alLen(xaAirFnBlocks(fnMch)) == 1) }),
			"l-merge-chain-1blk",
		),
		xaAirOptStCheck(
			alAnd(fnMcs, func() any { return (!(alGet(xaAirFnBlkidx(fnMcs), "cold_dst") == nil)) }),
			"l-merge-cold-kept",
		),
		xaAirOptStCheck(
			alAnd(
				lenofLd,
				func() any {
					return xaAirOptListHasEqP(xaAirInstFacts(lenofLd), []any{"len-of", "x"})
				},
			),
			"l-sc-lenof-renamed",
		),
		xaAirOptStCheck(xaAirOptStLongChainP(), "l-sc-chain68"),
		xaAirOptStCheck(xaAirOptStW8OptP(), "w8-h-jt-pre-nan-l-fuse-dia"),
		xaAirOptStCheck(xaAirOptStW8FdGatesP(), "w8-l-fuse-dia-safety-gates"),
	}
}

// Check end-to-end verification and optimizer boundary cases in suite order.
// local
func xaAirOptStE2eChecks(e2eHv any, e2eLv any, effResults any) any {
	effV := alHead(effResults)
	fnEffUnpriv := alTail(effResults)
	return []any{
		xaAirOptStCheck((!(alHead(e2eHv) == nil)), "e2e-h-verify"),
		xaAirOptStCheck((!(alHead(e2eLv) == nil)), "e2e-l-verify"),
		xaAirOptStCheck(
			((!(alHead(effV) == nil)) && (!(fnEffUnpriv == nil)) && (xaAirFnEffects(fnEffUnpriv) == 127)),
			"l-unpriv-callrt-no-eff-forge",
		),
		xaAirOptStCheck(
			func() any {
				er := xaAirOptBlksRpoOpt([]any{}, nil, nil)
				return ((alHead(er) == nil) && (xaAirOptRnCount(alTail(er)) == 0))
			}(),
			"rpo-empty-blocks",
		),
		xaAirOptStCheck(xaAirOptStHcaseKeptP(), "h-l-hcase-targets-kept"),
	}
}

// Check that known runtime returns lose their guards without misclassifying byte strings or wide integers.
// local
func xaAirOptStFfiFactsP() any {
	p := xaAirParseStr(alCat("(air-module ffi_facts (func f ((p val) (q val) (n val)) -> (val val val val) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((p val) (q val) (n val)) ", "(= (a val) (call.rt (sym rt_b_bytes_find_json_special) p q n)) (= (aa val) (h.check (kind fix) a)) ", "(= (b val) (call.rt (sym rt_ffi_read_u8) p q)) (= (bb val) (h.check (kind fix) b)) ", "(= (c val) (call.rt (sym rt_ffi_memcpy) p q n)) (= (cc val) (h.check (kind fix) c)) ", "(= (d val) (call.rt (sym rt_b_bytes_byte) n)) (= (dd val) (h.check (kind string) d)) ", "(ret aa bb cc dd))))"))
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptHMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return ((xaAirOptStCountOp(fn, "h.check") == 0) &&
				alEqual(xaAirOptHRtProvenFact("rt_b_bytes_byte"), []any{"kind", "string"}) &&
				(xaAirOptHRtProvenFact("rt_ffi_read_i64") == nil) &&
				(xaAirOptHRtProvenFact("rt_ffi_ptr_add") == nil) &&
				(xaAirOptHRtProvenFact("rt_ffi_read_cstr") == nil) &&
				(xaAirOptHRtProvenFact("rt_b_bytes_i64_at") == nil) &&
				(xaAirOptHRtProvenFact("rt_b_bytes_u64_at") == nil))
		},
	)
}

// Test tag-mask and comparison elimination through bitwise operations and dynamic left shifts.
// local
func xaAirOptStFfiTag0P() any {
	p := xaAirParseStr(alCat("(air-module tag0_bits (func f ((x i64) (y i64)) -> (i64) (block entry ((x i64) (y i64)) ", "(= (a i64) (l.shl x (i 3))) (= (b i64) (l.shl y (i 4))) ", "(= (c i64) (l.or a b)) (= (d i64) (l.xor c b)) ", "(= (e i64) (l.and d y)) (= (f0 i64) (l.mul e x)) (= (g i64) (l.shl f0 y)) ", "(= (mask i64) (l.and g (i 7))) (= (ok b1) (l.eq mask (i 0))) ", "(br ok good bad)) (block good () (ret g)) (block bad () (ret y))))"))
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return ((xaAirOptStCountOp(fn, "l.and") == 1) && (xaAirOptStCountOp(fn, "l.eq") == 0))
		},
	)
}

// Run the same guard diamond with or without an intervening effect on one arm.
// local
func xaAirOptStFfiSandboxP(cmp any, arm any, loads any) any {
	p := xaAirParseStr(alCat("(air-module sb_guard ", func() any { if alTruthy(stringEqAt(arm, 0, "(l.tc.store")) { return "(attrs privileged) " }; return "" }(), "(func f ((x i64) (flag b1) (ptr0 ptr)) -> (i64) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((x i64) (flag b1) (ptr0 ptr)) ", "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) (= (s b1) (l.eq sb (i 2))) (br s cold fast)) ", "(block fast () (= (p b1) (", cmp, " x (i 0))) (br p split cold)) ", "(block split () (br flag dirty clean)) (block dirty () ", arm, " (jump join)) ", "(block clean () (jump join)) (block join () ", "(= (p2 b1) (", cmp, " x (i 0))) (br p2 check cold)) ", "(block check () (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (s2 b1) (l.eq sb2 (i 2))) (br s2 cold done)) ", "(block cold () (ret (i 0))) (block done () (ret (i 1)))))"))
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.tc.load") == loads),
				func() any {
					return alAnd(
						(xaAirOptStCountOp(fn, "l.eq") == loads),
						func() any {
							return alAnd(
								((loads == 2) || (xaAirOptStCountOp(fn, cmp) == 1)),
								func() any {
									return alHead(xaAirVerifyModOpts(alTail(r), true))
								},
							)
						},
					)
				},
			)
		},
	)
}

// A catch handler and a loop header reached after a call both need a fresh sandbox read.
// local
func xaAirOptStFfiSandboxAbnormalP() any {
	p := xaAirParseStr(alCat("(air-module sb_paths ", "(func catches () -> (i64) (attrs (effects read write alloc move hp trap div sync)) ", "(block entry () (= (s i64) (l.tc.load (type i64) (sym sandbox))) ", "(h.catch.enter (blk handler0)) (call.rt (sym rt_sandbox_tick)) (h.catch.exit) (ret s)) ", "(block handler0 ((err val)) (attrs handler) ", "(= (s2 i64) (l.tc.load (type i64) (sym sandbox))) (ret s2))) ", "(func loops ((again b1)) -> (i64) (attrs (effects read write alloc move hp trap div sync)) ", "(block entry ((again b1)) (= (s i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (c b1) (l.eq s (i 2))) (br c cold loop)) ", "(block loop () (= (s2 i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (d b1) (l.eq s2 (i 2))) (br d cold go)) ", "(block go () (br again back done)) (block back () (call.rt (sym rt_sandbox_tick)) (jump loop)) ", "(block cold () (ret (i 2))) (block done () (ret (i 0)))))"))
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	h := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "catches") }()
	l := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "loops") }()
	return alAnd(
		h,
		func() any {
			return alAnd(
				l,
				func() any {
					return ((xaAirOptStCountOp(h, "l.tc.load") == 2) && (xaAirOptStCountOp(l, "l.tc.load") == 2))
				},
			)
		},
	)
}

// Only the canonical one-slot access can share the sandbox key, never an explicit base or another slot/type.
// local
func xaAirOptStFfiSandboxKeyP() any {
	return alAnd(
		xaAirOptGvnSandboxKey(
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
			nil,
		),
		func() any {
			return ((xaAirOptGvnSandboxKey(
					[]any{
						[]any{alSym("imm-type"), "i64"},
						[]any{alSym("imm-sym"), "sandbox"},
						[]any{alSym("var"), "p"},
					},
					nil,
				) == nil) &&
				(xaAirOptGvnSandboxKey(
					[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("imm-sym"), "sandbox"}},
					nil,
				) == nil) &&
				(xaAirOptGvnSandboxKey(
					[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "fuel"}},
					nil,
				) == nil))
		},
	)
}

// Check full result binding for valid calls and defensive rejection of malformed guard/arity shapes.
// local
func xaAirOptStMvInlineP(rets any, dests any, guard any, calls any) any {
	p := xaAirParseStr(alCat("(air-module mv_inline (func callee ((c b1) (a val) (b val) (v val)) -> (", rets, ") ", "(block entry ((c b1) (a val) (b val) (v val)) (br c lhs rhs)) ", "(block lhs () (ret a b", func() any { if alEqual(rets, "val val") { return "" }; return " v" }(), ")) ", "(block rhs () (ret b a", func() any { if alEqual(rets, "val val") { return "" }; return " a" }(), "))) ", "(func caller ((c b1) (a val) (b val) (v val)) -> (val val) ", "(attrs (effects read write alloc move hp trap div sync)) (block entry ((c b1) (a val) (b val) (v val)) ", "(= (", dests, ") (call (sym callee) c a b v) ", guard, ") (ret r s))))"))
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptHMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "caller") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "call") == calls),
				func() any {
					return alOr((calls == 1), func() any { return alHead(xaAirVerifyMod(alTail(r))) })
				},
			)
		},
	)
}

// Verify AIR-H inliner refuses to inline an `!ffi` callee into a pure (`caps == 0`) caller, while inlining it
// into an `!ffi` caller (cap-subset soundness + real `(cap ffi)` call.rt acceptance).
// local
func xaAirOptStFfiCapIsolatedP() any {
	src := alCat("(air-module t (attrs)\n", "  (func f_leaf ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call.rt (sym rt_ffi_find_json_special) p lo hi) (cap ffi))\n", "      (ret r)))\n", "  (func pure_caller ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call (sym f_leaf) p lo hi))\n", "      (ret r)))\n", "  (func ffi_caller ((p val) (lo val) (hi val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n", "    (block entry ((p val) (lo val) (hi val))\n", "      (= (r val) (call (sym f_leaf) p lo hi))\n", "      (ret r))))\n")
	p := xaAirParseStr(src)
	m := func() any { if alTruthy(xaAirErrP(p)) { return nil }; return xaAirOptHInlineMod(alTail(p)) }()
	fp := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "pure_caller") }()
	ff := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "ffi_caller") }()
	return alAnd(
		fp,
		func() any {
			return alAnd(
				ff,
				func() any {
					return ((xaAirOptStCountOp(fp, "call") == 1) &&
						(xaAirOptStCountOp(ff, "call") == 0) &&
						(xaAirOptStCountOp(ff, "call.rt") == 1))
				},
			)
		},
	)
}

// Backtrace-frame regression: `xa-air-opt-h-inline-mod` (the default, JIT, AArch64 and ACR pipelines) keeps a callee
// whose non-tail direct call keeps its frame live (`kf_wrap` stays called, so `kf_wrap` shows in backtraces raised
// under `kf_slow`), still splices a tailcall-only fast path (`kf_tc`), while the x86-64 `-O2` M4b path inlines both.
// local
func xaAirOptStKeepFramesP() any {
	src := alCat("(air-module kf ", "(func kf_slow ((x val)) -> (val) (attrs noinline) (block entry ((x val)) (ret x))) ", "(func kf_wrap ((x val)) -> (val) (block entry ((x val)) ", "(= (r val) (call (sym kf_slow) x)) (= (c val) (h.cons x r)) (ret c))) ", "(func kf_tc ((x val)) -> (val) (block entry ((x val)) (= (n b1) (h.null? x)) (br n fast cold)) ", "(block fast () (ret x)) (block cold () (tailcall (sym kf_slow) x))) ", "(func kf_caller ((x val)) -> (val val) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((x val)) (= (a val) (call (sym kf_wrap) x)) (= (b val) (call (sym kf_tc) x)) (ret a b))))")
	p := xaAirParseStr(src)
	m1 := func() any { if alTruthy(xaAirErrP(p)) { return nil }; return xaAirOptHInlineMod(alTail(p)) }()
	f1 := func() any { if (m1 == nil) { return nil }; return xaAirOptStFindFn(m1, "kf_caller") }()
	fs2 := func() any {
		if alTruthy(xaAirErrP(p)) {
			return nil
		} else {
			return xaAirOptHInlineM4bFns(
				xaAirModFuncs(alTail(p)),
				xaAirOptHInlineBuildDataKinds(xaAirModData(alTail(p)), map[any]any{}),
			)
		}
	}()
	f2 := xaAirOptStFindFnLoop(fs2, "kf_caller")
	return alAnd(
		f1,
		func() any {
			return alAnd(
				f2,
				func() any {
					return ((xaAirOptStCountCallee(f1, "kf_wrap") == 1) &&
						(xaAirOptStCountCallee(f1, "kf_tc") == 0) &&
						(xaAirOptStCountCallee(f2, "kf_wrap") == 0) &&
						(xaAirOptStCountCallee(f2, "kf_tc") == 0))
				},
			)
		},
	)
}

// W8A regression: `xa-air-opt-h-fn-slot-fix-build` proves every slot fix for a mv helper whose only `ret`
// returns fixnum-fitting `imm-i` operands (soundness positive); a mixed-ret helper where one slot returns
// `nil` leaves that slot unproven (soundness negative).
// local
func xaAirOptStW8aFnFixMapP() any {
	src := alCat("(air-module w8a_fix ", "(func mv_fix ((x i64)) -> (val val) ", "(block entry ((x i64)) (ret (i 1) (i 2)))) ", "(func mv_mix ((x i64)) -> (val val) ", "(block entry ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0)) ", "(block t0 () (ret (i 3) (i 4))) ", "(block f0 () (ret (i 5) nil))))")
	p := xaAirParseStr(src)
	mod := func() any { if alTruthy(xaAirErrP(p)) { return nil }; return alTail(p) }()
	funcs := func() any { if (mod == nil) { return nil }; return xaAirModFuncs(mod) }()
	fm := func() any { if (funcs == nil) { return map[any]any{} }; return xaAirOptHFnSlotFixBuild(funcs) }()
	fixBs := alGet(fm, "mv_fix")
	mixBs := alGet(fm, "mv_mix")
	csrc := alCat("(air-module w8a_chain ", "(func f0 ((x i64)) -> (val val) (block e ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0b)) (block t0 () (ret (i 1) (i 2))) (block f0b () (tailcall (sym f1) x))) ", "(func f1 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f2) x))) ", "(func f2 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f3) x))) ", "(func f3 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f4) x))) ", "(func f4 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f5) x))) ", "(func f5 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f6) x))) ", "(func f6 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f7) x))) ", "(func f7 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f8) x))) ", "(func f8 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f9) x))) ", "(func f9 ((x i64)) -> (val val) (block e ((x i64)) (ret (i 1) nil))))")
	cp := xaAirParseStr(csrc)
	cfm := func() any { if alTruthy(xaAirErrP(cp)) { return nil }; return xaAirOptHFnSlotFixBuild(xaAirModFuncs(alTail(cp))) }()
	f0Bs := func() any { if (cfm == nil) { return []any{true, true} }; return alGet(cfm, "f0") }()
	return ((!(fixBs == nil)) &&
		(!(mixBs == nil)) &&
		alEqual(fixBs, []any{true, true}) &&
		alEqual(mixBs, []any{true, nil}) &&
		((f0Bs == nil) || (!(alTruthy(nth(1, f0Bs))))))
}

// W8A regression: `xa-air-opt-l-sbpos-init-fix-v-params` seeds entry fix-v from (facts fix) params.
// local
func xaAirOptStW8aInitFixVP() any {
	m := xaAirOptLSbposInitFixVParams(
		[]any{
			[]any{"p", alSym("i64"), []any{"fix"}},
			[]any{"q", alSym("i64")},
			[]any{"r", alSym("val"), []any{"kind", "vec"}},
		},
		map[any]any{},
	)
	return ((alLen(m) == 1) && alHas(m, "p"))
}

// W8A regression: new FFI builtins (`rt_ffi_scan_copy_json_str`, `rt_ffi_parse_i64_to`,
// `rt_ffi_parse_f64_to`) propagate nz facts on their pointer slots (slots 0 and 3).
// local
func xaAirOptStW8aRtNzArgsP() any {
	args := []any{
		[]any{alSym("imm-sym"), "rt_ffi_scan_copy_json_str"},
		[]any{alSym("var"), "p"},
		[]any{alSym("var"), "i"},
		[]any{alSym("var"), "n"},
		[]any{alSym("var"), "dst"},
		[]any{alSym("var"), "cap"},
		[]any{alSym("var"), "pos"},
	}
	m := xaAirOptLSbposRtNzArgs("rt_ffi_scan_copy_json_str", args, map[any]any{}, map[any]any{})
	args2 := []any{
		[]any{alSym("imm-sym"), "rt_ffi_parse_i64_to"},
		[]any{alSym("var"), "src"},
		[]any{alSym("var"), "i"},
		[]any{alSym("var"), "n"},
		[]any{alSym("var"), "out"},
		[]any{alSym("var"), "neg"},
	}
	m2 := xaAirOptLSbposRtNzArgs("rt_ffi_parse_i64_to", args2, map[any]any{}, map[any]any{})
	args3 := []any{
		[]any{alSym("imm-sym"), "rt_ffi_parse_f64_to"},
		[]any{alSym("var"), "src"},
		[]any{alSym("var"), "i"},
		[]any{alSym("var"), "n"},
		[]any{alSym("var"), "out"},
		[]any{alSym("var"), "neg"},
	}
	m3 := xaAirOptLSbposRtNzArgs("rt_ffi_parse_f64_to", args3, map[any]any{}, map[any]any{})
	return (alHas(m, "p") &&
		alHas(m, "dst") &&
		(alLen(m) == 2) &&
		alHas(m2, "src") &&
		alHas(m2, "out") &&
		(alLen(m2) == 2) &&
		alHas(m3, "src") &&
		alHas(m3, "out") &&
		(alLen(m3) == 2))
}

// W8A regression: the `l.gt > 0` guard on a `(p i64)` param with `(facts fix)` folds to a b1 constant after
// a gated FFI runtime call, because init-fix-v is now seeded from parameter facts.
// local
func xaAirOptStW8aSbposParamFoldP() any {
	src := alCat("(air-module w8a_fold ", "(func f ((p i64 fix) (lo i64) (hi i64)) -> (i64) ", "(attrs (effects read write alloc move hp trap div sync) (caps ffi)) ", "(block entry ((p i64 fix) (lo i64) (hi i64)) ", "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) ", "(= (s b1) (l.eq sb (i 2))) (br s cold fast)) ", "(block fast () (= (r0 val) (call.rt (sym rt_ffi_skip_json_ws) p lo hi) (cap ffi)) ", "(= (pb i64) (l.val.bits p)) (= (gt b1) (l.gt pb (i 0))) (br gt use cold)) ", "(block use () (ret (i 1))) (block cold () (ret (i 0)))))")
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.gt") == 0),
				func() any {
					return alHead(xaAirVerifyModOpts(alTail(r), true))
				},
			)
		},
	)
}

// W9A: `l.store` + gated `call.rt` preserves both `sb-not2` and `nz`, folding second guards.
// local
func xaAirOptStW9aStorePreservesSbP() any {
	return xaAirOptStFfiSandboxP(
		"l.gt",
		"(l.store (type i64) ptr0 (i 0) x) (= (q val) (call.rt (sym rt_ffi_write_i64) x x x))",
		1,
	)
}

// W9A negative: `l.tc.store` STILL kills `sb-not2` (delegates to existing ffi-guard-tc-store-diamond).
// local
func xaAirOptStW9aTcStoreKillsSbP() any {
	return xaAirOptStFfiSandboxP("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2)
}

// W9A: `rt_ffi_write_i64` with non-zero offset unconditionally marks `p1` as `nz`.
// local
func xaAirOptStW9aNzUnconditionalP() any {
	args := []any{
		[]any{alSym("imm-sym"), "rt_ffi_write_i64"},
		[]any{alSym("var"), "p"},
		[]any{alSym("var"), "off"},
		[]any{alSym("var"), "v"},
	}
	m := xaAirOptLSbposRtNzArgs("rt_ffi_write_i64", args, map[any]any{}, map[any]any{})
	args2 := []any{
		[]any{alSym("imm-sym"), "rt_ffi_ptr_add"},
		[]any{alSym("var"), "q"},
		[]any{alSym("var"), "d"},
	}
	m2 := xaAirOptLSbposRtNzArgs("rt_ffi_ptr_add", args2, map[any]any{}, map[any]any{})
	return (alHas(m, "p") && (alLen(m) == 1) && alHas(m2, "q") && (alLen(m2) == 1))
}

// W9A positive: `(facts fix)` param and `rt_ffi_scan_copy_json_str` return fold `(l.eq (l.and (l.val.bits v) 7) 0)` to true.
// local
func xaAirOptStW9aFixTagFoldP() any {
	src := "(air-module w9a_fixtag (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (vb i64) (l.val.bits p)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))) (func g ((a val) (b val) (c val) (d val) (e val) (h val)) -> (i64) (attrs (effects read write trap)) (block entry ((a val) (b val) (c val) (d val) (e val) (h val)) (= (rv val) (call.rt (sym rt_ffi_scan_copy_json_str) a b c d e h)) (jump (join rv))) (block join ((jv val fix)) (= (rb i64) (l.val.bits jv)) (= (a7 i64) (l.and rb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))))"
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	gn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "g") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				gn,
				func() any {
					return alAnd(
						(xaAirOptStCountOp(fn, "l.and") == 0),
						func() any {
							return alAnd(
								(xaAirOptStCountOp(gn, "l.and") == 0),
								func() any {
									return alHead(xaAirVerifyModOpts(alTail(r), true))
								},
							)
						},
					)
				},
			)
		},
	)
}

// W9A: `(l.ne (l.and (l.val.bits v) 7) 0)` folds to false when v is known fix.
// local
func xaAirOptStW9aNfixTagFoldP() any {
	src := "(air-module w9a_nfix (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (pb i64) (l.val.bits p)) (= (a7 i64) (l.and pb (i 7))) (= (tg b1) (l.ne a7 (i 0))) (br tg cold done)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))"
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.ne") == 0),
				func() any {
					return alHead(xaAirVerifyModOpts(alTail(r), true))
				},
			)
		},
	)
}

// W9A negative: an unknown `val` param does NOT fold fixnum tag checks.
// local
func xaAirOptStW9aUnknownNoFoldP() any {
	src := "(air-module w9a_unk (func f ((v val)) -> (i64) (attrs (effects read trap)) (block entry ((v val)) (= (vb i64) (l.val.bits v)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg done cold)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))"
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.eq") == 1),
				func() any {
					return alHead(xaAirVerifyModOpts(alTail(r), true))
				},
			)
		},
	)
}

// W10B positive: diamond join where one arm refines an unknown `val` via a fixnum branch guard and the other
// passes a fixnum constant folds the join param's redundant fixnum tag check to true and collapses to 1 block (0 l.eq).
// local
func xaAirOptStW10bJoinDiamondP() any {
	src := alCat("(air-module w10b_dia (func f ((x val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((x val)) (= (xb i64) (l.val.bits x)) (= (xa i64) (l.and xb (i 7))) ", "(= (isx b1) (l.eq xa (i 0))) (br isx (join x) armf)) ", "(block armf () (= (c0 val) (h.const (i 42))) (jump (join c0))) ", "(block join ((p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg ok cold)) ", "(block ok () (ret (i 1))) (block cold () (ret (i 0)))))")
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.eq") == 0),
				func() any {
					return alAnd(
						(alLen(xaAirFnBlocks(fn)) == 1),
						func() any {
							return alHead(xaAirVerifyModOpts(alTail(r), true))
						},
					)
				},
			)
		},
	)
}

// W10B positive: loop header whose preheader passes a fixnum and whose backedges pass self-param or l.fix.word
// folds the loop param's fixnum tag test to true.
// local
func xaAirOptStW10bJoinLoopP() any {
	src := alCat("(air-module w10b_lp (func f ((n i64)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) ", "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (= (e b1) (l.eq k1 (i 1))) ", "(= (p1 val) (l.fix.word (i 8))) (br e (hdr k1 p) (hdr k1 p1))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))")
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.and") == 0),
				func() any {
					return alHead(xaAirVerifyModOpts(alTail(r), true))
				},
			)
		},
	)
}

// W10B negative: a loop header with a fixnum preheader but an unproven backedge MUST keep its fixnum tag check
// (verifying stale loop-header facts from sweep 1 are cleared on non-fix backedges).
// local
func xaAirOptStW10bBadBackedgeP() any {
	src := alCat("(air-module w10b_neg1 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) ", "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 u))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))")
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.eq") == 1),
				func() any {
					return alHead(xaAirVerifyModOpts(alTail(r), true))
				},
			)
		},
	)
}

// W10B negative: a loop header with swapped params (p1, p0) from (fix, unknown) MUST keep its fixnum tag check.
// local
func xaAirOptStW10bSwapParamsP() any {
	src := alCat("(air-module w10b_neg2 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) ", "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z u))) ", "(block hdr ((k i64) (p0 val) (p1 val)) (= (pb i64) (l.val.bits p0)) (= (pa i64) (l.and pb (i 7))) ", "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) ", "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) ", "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 p1 p0))) ", "(block done () (ret (i 1))) (block cold () (ret (i 0)))))")
	p := xaAirParseStr(src)
	r := func() any { if alTruthy(xaAirErrP(p)) { return p }; return xaAirOptLMod(alTail(p)) }()
	fn := func() any { if alTruthy(xaAirErrP(r)) { return nil }; return xaAirOptStFindFn(alTail(r), "f") }()
	return alAnd(
		fn,
		func() any {
			return alAnd(
				(xaAirOptStCountOp(fn, "l.eq") == 1),
				func() any {
					return alHead(xaAirVerifyModOpts(alTail(r), true))
				},
			)
		},
	)
}

// Collect optimizer regressions for correctly classified runtime returns, FFI guards, and multi-value calls.
// local
func xaAirOptStFfiMvChecks() any {
	return []any{
		xaAirOptStCheck(xaAirOptStFfiFactsP(), "ffi-rt-facts"),
		xaAirOptStCheck(xaAirOptStFfiTag0P(), "ffi-bitwise-tag0"),
		xaAirOptStCheck(xaAirOptStFfiSandboxP("l.gt", "", 1), "ffi-guards-clean-diamond"),
		xaAirOptStCheck(xaAirOptStFfiSandboxP("l.ge", "", 1), "ffi-guards-nonnegative"),
		xaAirOptStCheck(
			xaAirOptStFfiSandboxP("l.gt", "(call.rt (sym rt_sandbox_tick))", 2),
			"ffi-guard-call-diamond",
		),
		xaAirOptStCheck(
			xaAirOptStFfiSandboxP("l.gt", "(call.rt (sym rt_ffi_find_json_special) x x x)", 2),
			"ffi-guard-leaf-rt-call-diamond",
		),
		xaAirOptStCheck(xaAirOptGvnKeyMemP("l.load:var:0:i64:p"), "gvn-mem-l-load"),
		xaAirOptStCheck(xaAirOptGvnKeyMemP("l.loadx:var:0:i64:p"), "gvn-mem-l-loadx"),
		xaAirOptStCheck(xaAirOptGvnKeyMemP("l.tc.load:sandbox"), "gvn-mem-tc-load"),
		xaAirOptStCheck((!alTruthy(xaAirOptGvnKeyMemP("l.gt:i0:wp"))), "gvn-pure-l-gt"),
		xaAirOptStCheck((!alTruthy(xaAirOptGvnKeyMemP("l.and:7:wp"))), "gvn-pure-l-and"),
		xaAirOptStCheck(
			(!alTruthy(xaAirOptGvnKeyMemP("l.load.imm:data:0:val:cst"))),
			"gvn-pure-l-load-imm",
		),
		xaAirOptStCheck(xaAirOptStFfiCapIsolatedP(), "ffi-inline-cap-isolated"),
		xaAirOptStCheck(xaAirOptStKeepFramesP(), "h-inline-keep-frames"),
		xaAirOptStCheck(xaAirOptHInlineLeafRtP("rt_ffi_find_json_special"), "h-inline-leaf-rt-ffi"),
		xaAirOptStCheck(
			(!alTruthy(xaAirOptHInlineLeafRtP("rt_sandbox_tick"))),
			"h-inline-leaf-rt-not-tick",
		),
		xaAirOptStCheck(
			(!alTruthy(xaAirOptHInlineLeafRtP("rt_b_char_code_at"))),
			"h-inline-leaf-rt-not-non-ffi",
		),
		xaAirOptStCheck(
			xaAirOptStFfiSandboxP("l.gt", "(l.store (type i64) ptr0 (i 0) x)", 1),
			"ffi-guard-store-diamond",
		),
		xaAirOptStCheck(
			xaAirOptStFfiSandboxP("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2),
			"ffi-guard-tc-store-diamond",
		),
		xaAirOptStCheck(xaAirOptStFfiSandboxAbnormalP(), "ffi-guard-handler-loop"),
		xaAirOptStCheck(xaAirOptStFfiSandboxKeyP(), "ffi-guard-canonical-key"),
		xaAirOptStCheck(xaAirOptStMvInlineP("val val", "(r val) (s val)", "", 0), "inline-two-results"),
		xaAirOptStCheck(
			xaAirOptStMvInlineP("val val val", "(r val) (s val) (t0 val)", "", 0),
			"inline-three-results",
		),
		xaAirOptStCheck(
			xaAirOptStMvInlineP("val val", "(r val) (s val)", "(attr ret-guard fix)", 1),
			"inline-ret-guard-kept",
		),
		xaAirOptStCheck(
			xaAirOptStMvInlineP("val val val", "(r val) (s val)", "", 1),
			"inline-arity-mismatch",
		),
		xaAirOptStCheck(xaAirOptStW8aFnFixMapP(), "w8a-fn-slot-fix-map"),
		xaAirOptStCheck(xaAirOptStW8aInitFixVP(), "w8a-init-fix-v-params"),
		xaAirOptStCheck(xaAirOptStW8aRtNzArgsP(), "w8a-rt-nz-args-new-ffi"),
		xaAirOptStCheck(xaAirOptStW8aSbposParamFoldP(), "w8a-sbpos-param-fix-fold"),
		xaAirOptStCheck(xaAirOptStW9aStorePreservesSbP(), "w9a-store-preserves-sb"),
		xaAirOptStCheck(xaAirOptStW9aTcStoreKillsSbP(), "w9a-tc-store-kills-sb"),
		xaAirOptStCheck(xaAirOptStW9aNzUnconditionalP(), "w9a-nz-unconditional"),
		xaAirOptStCheck(xaAirOptStW9aFixTagFoldP(), "w9a-fix-tag-fold"),
		xaAirOptStCheck(xaAirOptStW9aNfixTagFoldP(), "w9a-nfix-tag-fold"),
		xaAirOptStCheck(xaAirOptStW9aUnknownNoFoldP(), "w9a-unknown-no-fold"),
		xaAirOptStCheck(xaAirOptStW10bJoinDiamondP(), "w10b-join-diamond-fix"),
		xaAirOptStCheck(xaAirOptStW10bJoinLoopP(), "w10b-join-loop-fix"),
		xaAirOptStCheck(xaAirOptStW10bBadBackedgeP(), "w10b-bad-backedge-kept"),
		xaAirOptStCheck(xaAirOptStW10bSwapParamsP(), "w10b-swap-params-kept"),
		xaAirOptStCheck((xaAirWproofSelftest() == nil), "w13c-wproof"),
		xaAirOptStCheck(xaWordLoopPostSelftest(), "word-loop-post-sound"),
	}
}

// Run the AIR-H, AIR-L, and H-to-L optimizer regressions and report the count or failed labels.
func xaAirOptSelftest() any {
	hSrc := xaAirOptStHSrc()
	hp := xaAirParseStr(hSrc)
	hr := func() any { if alTruthy(xaAirErrP(hp)) { return hp }; return xaAirOptHMod(alTail(hp)) }()
	hmod := func() any { if alTruthy(xaAirErrP(hr)) { return nil }; return alTail(hr) }()
	hver := func() any { if (hmod == nil) { return []any{nil, []any{"parse/opt error"}} }; return xaAirVerifyMod(hmod) }()
	fnHf := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_facts") }()
	fnHn := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_refine_no_hoist") }()
	fnHc := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_cfold_wrap") }()
	fnHk := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_catch_keep") }()
	fnCl := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "catch_leak") }()
	fnVs := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "vec_subkind") }()
	fnEq := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_eq_t_sym") }()
	fnInlc := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_inl_caller") }()
	fnInls := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_inl_self") }()
	fnInlio := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_inl_cap_ok") }()
	fnInlrj := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_inl_rej_multi") }()
	fnTcCaller := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_tc_caller") }()
	fnTcSelfc := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_tc_self_caller") }()
	fnFxshr := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_fxshr_add_fix") }()
	fnRtf := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_rt_facts") }()
	clHndInsts := func() any { if ((!(fnCl == nil)) && (alLen(xaAirFnBlocks(fnCl)) >= 2)) { return xaAirBlkInsts(alVecRef(xaAirFnBlocks(fnCl), 1)) }; return nil }()
	clHndChkKept := ((!(clHndInsts == nil)) &&
		(xaAirOptStCountOpInsts(clHndInsts, 0, alLen(clHndInsts), "h.check", 0) == 1))
	eqInsts := func() any { if ((!(fnEq == nil)) && (alLen(xaAirFnBlocks(fnEq)) >= 1)) { return xaAirBlkInsts(alVecRef(xaAirFnBlocks(fnEq), 0)) }; return nil }()
	refinedFlist := []any{[]any{"kind", "vec"}, []any{"kind", "raw-f64-struct"}}
	fxInst := func() any { if (fnHf == nil) { return nil }; return xaAirOptStFindInst(fnHf, "h.fx.add") }()
	consInst := func() any { if (fnHf == nil) { return nil }; return xaAirOptStFindInst(fnHf, "h.cons") }()
	vecInst := func() any { if (fnHf == nil) { return nil }; return xaAirOptStFindInst(fnHf, "h.vec.new") }()
	lSrc := xaAirOptStLSrc()
	lp := xaAirParseStr(lSrc)
	lr := func() any { if alTruthy(xaAirErrP(lp)) { return lp }; return xaAirOptLMod(alTail(lp)) }()
	lmod := func() any { if alTruthy(xaAirErrP(lr)) { return nil }; return alTail(lr) }()
	lver := func() any { if (lmod == nil) { return []any{nil, []any{"parse/opt error"}} }; return xaAirVerifyMod(lmod) }()
	fnLs := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_sr_tag0") }()
	fnLc := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_coalesce_ok") }()
	fnLb := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_coalesce_barrier") }()
	fnLvc := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_valbits_const") }()
	fnLud := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_udivrem_sr") }()
	fnCbr := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_cbr_select") }()
	fnCbk := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_cbr_keep_multi") }()
	fnLtg := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_tag_valbits_and7") }()
	fnLff := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_f64_box_fwd") }()
	fnLfb := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_f64_box_barrier") }()
	fnLss := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_sar_shl_61") }()
	fnLsd := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_sdivrem_sr") }()
	fnLms := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_masked_shifts") }()
	fnLas := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_add_sub_reassoc") }()
	fnLtc := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_tag_cse_spred") }()
	fnGvh := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_gvn_diamond") }()
	fnGvf := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_gvn_false") }()
	fnGvg := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_gvn_guard") }()
	fnGvs := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_gvn_store") }()
	fnGva := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_gvn_safepoint") }()
	fnGvi := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_gvn_immutable") }()
	fnJtj := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_jt_join") }()
	fnJtloop := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_jt_loop") }()
	fnCrt := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_caret_names") }()
	fnCcc := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_cc_chain") }()
	fnEqf := func() any { if (hmod == nil) { return nil }; return xaAirOptStFindFn(hmod, "h_eq_facts") }()
	fnGvv := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_gvn_valload") }()
	fnJtl := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_jt_noparam") }()
	fnZb := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_zext_cmp") }()
	fnInvp := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_inv_bparam") }()
	fnMch := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_merge_chain") }()
	fnMcs := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_merge_cold_split") }()
	fnLenof := func() any { if (lmod == nil) { return nil }; return xaAirOptStFindFn(lmod, "l_sc_lenof_rename") }()
	lenofLd := func() any { if (fnLenof == nil) { return nil }; return xaAirOptStFindInst(fnLenof, "l.load") }()
	shlLvc := func() any { if (fnLvc == nil) { return nil }; return xaAirOptStFindInst(fnLvc, "l.shl") }()
	e2eSrc := "(def sum2 ((x fixnum)) (+ (fx+ x 10) 0)) (sum2 32)"
	e2eH0 := xaAirLowerStr("opt_e2e", e2eSrc)
	e2eH1 := func() any { if alTruthy(xaAirErrP(e2eH0)) { return e2eH0 }; return xaAirOptHMod(alTail(e2eH0)) }()
	e2eHv := func() any { if alTruthy(xaAirErrP(e2eH1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(e2eH1)) }()
	e2eL0 := func() any { if alTruthy(xaAirErrP(e2eH1)) { return e2eH1 }; return xaAirH2lMod(alTail(e2eH1)) }()
	e2eL1 := func() any { if alTruthy(xaAirErrP(e2eL0)) { return e2eL0 }; return xaAirOptLMod(alTail(e2eL0)) }()
	e2eLv := func() any { if alTruthy(xaAirErrP(e2eL1)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(e2eL1)) }()
	fnSum2 := func() any { if alTruthy(xaAirErrP(e2eL1)) { return nil }; return xaAirOptStFindFn(alTail(e2eL1), "sum2") }()
	fnCapRej := xaAirOptStCapRejFn()
	effResults := xaAirOptStUnprivEffResults()
	hChecks := xaAirOptStHChecks(
		hver,
		fnHf,
		fxInst,
		consInst,
		vecInst,
		fnHn,
		fnHc,
		fnHk,
		fnCl,
		clHndChkKept,
		fnVs,
		refinedFlist,
		fnEq,
		eqInsts,
	)
	lChecks := xaAirOptStLStrengthChecks(
		lver,
		fnLs,
		fnLc,
		fnLb,
		fnLvc,
		shlLvc,
		fnLms,
		fnSum2,
		fnLud,
		fnCbr,
		fnCbk,
	)
	inlineChecks := xaAirOptStHInlineChecks(
		fnInlc,
		fnInlrj,
		fnFxshr,
		fnInls,
		fnInlio,
		fnCapRej,
		fnRtf,
		fnTcCaller,
		fnTcSelfc,
	)
	numericChecks := xaAirOptStLNumericChecks(fnLtg, fnLff, fnLfb, fnLss, fnLsd, fnLas, fnLtc)
	edgeChecks := xaAirOptStEdgeChecks(
		fnGvh,
		fnGvf,
		fnGvg,
		fnGvs,
		fnGva,
		fnGvi,
		fnJtj,
		fnJtloop,
		fnCcc,
		fnEqf,
		fnGvv,
		fnJtl,
		fnCrt,
	)
	cfgChecks := xaAirOptStCfgChecks(fnZb, fnInvp, fnMch, fnMcs, lenofLd)
	e2eChecks := xaAirOptStE2eChecks(e2eHv, e2eLv, effResults)
	checks := append(
		hChecks,
		append(
			lChecks,
			append(
				inlineChecks,
				append(
					numericChecks,
					append(edgeChecks, append(cfgChecks, append(e2eChecks, xaAirOptStFfiMvChecks()))),
				),
			),
		),
	)
	fails := append(
		xaAirOptStCollectFails(
			append(checks, append(xaAirOptStLoopRp8c3Checks(), xaAirOptStW6cChecks())),
			nil,
		),
		append(
			xaAirOptLicmSelftest(),
			append(
				xaAirOptKbSelftest(),
				append(
					xaAirOptLoopSelftest(),
					append(
						xaAirOptLvSelftest(),
						append(xaAirSroaSelftest(), append(xaAirIpaSelftest(), xaAirOptStScanIvSelftest())),
					),
				),
			),
		),
	)
	if (fails == nil) {
		return []any{true, "xa-air-opt-selftest", alWrap((xaListLen(checks) + 2))}
	} else {
		return []any{nil, "xa-air-opt-selftest", fails}
	}
}

// Self-test: both AIR-H and AIR-L optimizers preserve h.case arm target blocks and stay verifier-clean.
// local
func xaAirOptStHcaseKeptP() any {
	src := "(air-module st_hcase (func f ((x val)) -> (val) (attrs (effects trap) (caps)) (block entry ((x val)) (= (r val) (h.case x (foo (b1)) (default (b2)))) (ret r)) (block b1 () (ret x)) (block b2 () (ret x))))"
	pr := xaAirParseStr(src)
	ho := func() any { if alTruthy(xaAirErrP(pr)) { return pr }; return xaAirOptHMod(alTail(pr)) }()
	hv := func() any { if alTruthy(xaAirErrP(ho)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(ho)) }()
	hfn := func() any { if alTruthy(xaAirErrP(ho)) { return nil }; return xaAirOptStFindFn(alTail(ho), "f") }()
	lo := func() any { if alTruthy(xaAirErrP(pr)) { return pr }; return xaAirOptLMod(alTail(pr)) }()
	lv := func() any { if alTruthy(xaAirErrP(lo)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(lo)) }()
	lfn := func() any { if alTruthy(xaAirErrP(lo)) { return nil }; return xaAirOptStFindFn(alTail(lo), "f") }()
	return alAnd(
		(!(alHead(hv) == nil)),
		func() any {
			return alAnd(
				(!(hfn == nil)),
				func() any {
					return alAnd(
						(alLen(xaAirFnBlocks(hfn)) == 3),
						func() any {
							return alAnd(
								(!(alHead(lv) == nil)),
								func() any {
									return alAnd(
										(!(lfn == nil)),
										func() any {
											return alAnd((alLen(xaAirFnBlocks(lfn)) == 3), func() any { return xaAirIpa2SoundnessStP() })
										},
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

// Tests AIR-H fixnum-cmp complement + passthrough threading + first-inst read-only PRE, NaN safety for non-fixnum
// comparisons, and AIR-L consecutive same-condition diamond fusion (all verified by xa-air-verify-mod).
func xaAirOptStW8OptP() any {
	hsrc := alCat("(air-module w8_h\n", "  (func jt_pre ((s val ((kind string))) (i0 val (fix)) (n val (fix))) -> (val)\n", "    (attrs (effects read trap))\n", "    (block entry ((s val ((kind string))) (i0 val (fix)) (n val (fix)))\n", "      (= (c1 b1) (h.lt i0 n))\n", "      (br c1 and_2 els_1))\n", "    (block and_2 ()\n", "      (= (v2 val) (h.str.byte s i0))\n", "      (= (v3 val) (h.const (i 59)))\n", "      (= (c4 b1) (h.num.eq v2 v3))\n", "      (br c4 thn_0 els_1))\n", "    (block thn_0 ()\n", "      (= (v5 val) (h.const (i 1)))\n", "      (= (r5 val) (h.fx.add i0 v5))\n", "      (jump ifj_3 r5))\n", "    (block els_1 ()\n", "      (jump ifj_3 i0))\n", "    (block ifj_3 ((mr val))\n", "      (= (c7 b1) (h.ge mr n))\n", "      (br c7 thn_4 els_5))\n", "    (block thn_4 ()\n", "      (= (z val) (h.const (i 0)))\n", "      (ret z))\n", "    (block els_5 ()\n", "      (= (v9 val) (h.str.byte s mr))\n", "      (ret v9)))\n", "  (func lift_chain ((flag b1) (x val (fix)) (y val (fix)) (n val (fix))) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((flag b1) (x val (fix)) (y val (fix)) (n val (fix)))\n", "      (br flag e1 p3))\n", "    (block p3 () (jump b2 y))\n", "    (block e1 ()\n", "      (= (c0 b1) (h.lt x n))\n", "      (br c0 p1 p2))\n", "    (block p1 () (jump b x))\n", "    (block p2 () (jump b y))\n", "    (block b ((mr val))\n", "      (= (cb b1) (h.ge mr n))\n", "      (br cb (b2 mr) s))\n", "    (block s () (ret mr))\n", "    (block b2 ((k val))\n", "      (= (c2 b1) (h.lt k n))\n", "      (br c2 t2 (o2 k)))\n", "    (block t2 () (ret x))\n", "    (block o2 ((r val)) (ret r)))\n", "  (func nan_safe ((a val) (b val)) -> (val)\n", "    (attrs (effects trap))\n", "    (block entry ((a val) (b val))\n", "      (= (c1 b1) (h.lt a b))\n", "      (br c1 t1 f1))\n", "    (block t1 ()\n", "      (= (r1 val) (h.const (i 1)))\n", "      (ret r1))\n", "    (block f1 ()\n", "      (= (c2 b1) (h.ge a b))\n", "      (br c2 t2 f2))\n", "    (block t2 ()\n", "      (= (r2 val) (h.const (i 2)))\n", "      (ret r2))\n", "    (block f2 ()\n", "      (= (r3 val) (h.const (i 3)))\n", "      (ret r3))))")
	hp := xaAirParseStr(hsrc)
	ho := func() any { if alTruthy(xaAirErrP(hp)) { return hp }; return xaAirOptHModOpts(alTail(hp), true) }()
	hv := func() any { if alTruthy(xaAirErrP(ho)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(ho)) }()
	fPre := func() any { if alTruthy(xaAirErrP(ho)) { return nil }; return xaAirOptStFindFn(alTail(ho), "jt_pre") }()
	fNan := func() any { if alTruthy(xaAirErrP(ho)) { return nil }; return xaAirOptStFindFn(alTail(ho), "nan_safe") }()
	lsrc := alCat("(air-module w8_l\n", "  (func fuse_dia ((x val) (k i64)) -> (val)\n", "    (attrs (effects read))\n", "    (block entry ((x val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (l.load (type val) x (i 19)))\n", "      (jump j1 a1))\n", "    (block c1b () (attrs cold)\n", "      (= (b1 val) (l.load (type val) x (i 11)))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (a2 val) (l.load (type val) x (i 27)))\n", "      (jump j2 a2))\n", "    (block c2b () (attrs cold)\n", "      (= (b2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 b2))\n", "    (block j2 ((p2 val))\n", "      (ret p1))))")
	lp := xaAirParseStr(lsrc)
	lo := func() any { if alTruthy(xaAirErrP(lp)) { return lp }; return xaAirOptLMod(alTail(lp)) }()
	lv := func() any { if alTruthy(xaAirErrP(lo)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(lo)) }()
	fFd := func() any { if alTruthy(xaAirErrP(lo)) { return nil }; return xaAirOptStFindFn(alTail(lo), "fuse_dia") }()
	return ((!(hv == nil)) &&
		(!(alHead(hv) == nil)) &&
		(!(fPre == nil)) &&
		(alGet(xaAirFnBlkidx(fPre), "els_1") == nil) &&
		(xaListLen(xaAirBlkParams(alVecRef(xaAirFnBlocks(fPre), alGet(xaAirFnBlkidx(fPre), "els_5")))) == 2) &&
		(!(fNan == nil)) &&
		(xaAirOptStCountOp(fNan, "h.lt") == 1) &&
		(xaAirOptStCountOp(fNan, "h.ge") == 1) &&
		(!(lv == nil)) &&
		(!(alHead(lv) == nil)) &&
		(!(fFd == nil)) &&
		(alGet(xaAirFnBlkidx(fFd), "j1") == nil) &&
		(xaAirOptStCountOp(fFd, "l.eq") == 1))
}

// Regression gate for AIR-L diamond fusion safety: every join parameter that is `ptr`-typed or carries a
// non-droppable fact (`unique`, `young`), every arm that kills carried values (`h.arena.exit`, consuming
// reuse), and every arm whose leading instruction is pinned (`h.refine`) must block fusion, keeping `j1`
// alive and `xa-air-verify-mod` clean after `xa-air-opt-l-mod`.
func xaAirOptStW8FdGatesP() any {
	src := alCat("(air-module w8_fd_gates\n", "  (func fd_arena ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (h.arena.enter)\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (call.rt (sym rt_b_cons) x y))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 val) (call.rt (sym rt_b_cons) y x))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (v1 val) (l.load (type val) p1 (i 7)))\n", "      (= (r1 val) (h.arena.exit v1))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (v2 val) (l.load (type val) p1 (i 15)))\n", "      (= (r2 val) (h.arena.exit k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_ptr ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 ptr) (l.addr x))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 ptr) (l.addr y))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 ptr))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (v1 val) (l.load (type val) p1 (i 8)))\n", "      (= (r1 val) (call.rt (sym rt_b_cons) v1 x))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (v2 val) (l.load (type val) p1 (i 8)))\n", "      (= (r2 val) (call.rt (sym rt_b_cons) v2 k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_unique ((x val) (idx val (fix)) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (idx val (fix)) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (p0 ptr) (l.alloc (i 32) (i 8296)))\n", "      (l.store (type i64) p0 (i 8) (i 2))\n", "      (l.store (type val) p0 (i 16) x)\n", "      (l.store (type val) p0 (i 24) x)\n", "      (= (a1 val) (l.tag p0 (i 5)) (facts unique))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (p0b ptr) (l.alloc (i 32) (i 8296)))\n", "      (l.store (type i64) p0b (i 8) (i 2))\n", "      (l.store (type val) p0b (i 16) x)\n", "      (l.store (type val) p0b (i 24) idx)\n", "      (= (b1 val) (l.tag p0b (i 5)) (facts unique))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val (unique)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (call.rt (sym rt_fbip_vec_set) p1 idx x) (reuse t))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2)))\n", "  (func fd_young ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (p0 ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p0 (i 8) x)\n", "      (l.store (type val) p0 (i 16) y)\n", "      (= (a1 val) (l.tag p0 (i 1)) (facts young))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (p0b ptr) (l.alloc (i 24) (i 6152)))\n", "      (l.store (type val) p0b (i 8) y)\n", "      (l.store (type val) p0b (i 16) x)\n", "      (= (b1 val) (l.tag p0b (i 1)) (facts young))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val (young)))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (call.rt (sym rt_b_cons) p1 x))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (call.rt (sym rt_b_cons) p1 k2))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p1)))\n", "  (func fd_refine ((x val) (y val) (k i64)) -> (val)\n", "    (attrs (effects read))\n", "    (block entry ((x val) (y val) (k i64))\n", "      (= (c1 b1) (l.eq k (i 104)))\n", "      (br c1 h1 c1b))\n", "    (block h1 ()\n", "      (= (a1 val) (l.load (type val) x (i 19)))\n", "      (jump j1 a1))\n", "    (block c1b ()\n", "      (= (b1 val) (l.load (type val) y (i 11)))\n", "      (jump j1 b1))\n", "    (block j1 ((p1 val))\n", "      (= (k2 val) (h.const (i 2)))\n", "      (= (c2 b1) (l.eq k (i 104)))\n", "      (br c2 h2 c2b))\n", "    (block h2 ()\n", "      (= (r1 val) (h.refine p1 (tag 0)))\n", "      (jump j2 r1))\n", "    (block c2b ()\n", "      (= (r2 val) (l.load (type val) k2 (i 0)))\n", "      (jump j2 r2))\n", "    (block j2 ((p2 val))\n", "      (ret p2))))")
	pr := xaAirParseStr(src)
	pv := func() any { if alTruthy(xaAirErrP(pr)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(pr)) }()
	lo := func() any { if alTruthy(xaAirErrP(pr)) { return pr }; return xaAirOptLMod(alTail(pr)) }()
	lv := func() any { if alTruthy(xaAirErrP(lo)) { return []any{nil, nil} }; return xaAirVerifyMod(alTail(lo)) }()
	names := []any{"fd_arena", "fd_ptr", "fd_unique", "fd_young", "fd_refine"}
	return alAnd(
		(!(alHead(pv) == nil)),
		func() any {
			return alAnd(
				(!alTruthy(xaAirErrP(lo))),
				func() any {
					return alAnd((!(alHead(lv) == nil)), func() any { return xaAirOptStW8FdJoinsKeptP(alTail(lo), names) })
				},
			)
		},
	)
}

// Confirms each named function still owns its unfused `j1` join block after the AIR-L pipeline ran.
func xaAirOptStW8FdJoinsKeptP(m any, names any) any {
	if (names == nil) {
		return true
	} else {
		fn := xaAirOptStFindFn(m, alHead(names))
		if ((fn == nil) || (alGet(xaAirFnBlkidx(fn), "j1") == nil)) {
			return nil
		} else {
			return xaAirOptStW8FdJoinsKeptP(m, alTail(names))
		}
	}
}

// Filters a list of self-test check outcomes to collect only non-nil failure names.
func xaAirOptStCollectFails(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirOptStCollectFails(
			alTail(xs),
			func() any { if (alHead(xs) == nil) { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// rp8c3 loop-pass fixture: a tagged-IV vector loop with a safepoint (`rt_b_cons`) whose limit `n` is `(fix)` when
// `nfix` holds and an unproven `val` (possibly a heap pointer) otherwise.
func xaAirOptStLpGcbSrc(fname any, nfix any) any {
	return alCat("  (func ", fname, " ((v val ((kind i64-vec))) (i val (fix)) (n val", func() any { if alTruthy(nfix) { return " (fix)" }; return "" }(), ") (acc val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val", func() any { if alTruthy(nfix) { return " (fix)" }; return "" }(), ") (acc val (fix)))\n", "      (jump (hdr i acc)))\n", "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n))\n", "      (= (c b1) (l.lt x lim))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) v (i 3)))\n", "      (= (ok b1) (l.ult ix ln))\n", "      (br ok rd oob))\n", "    (block rd ()\n", "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11)))\n", "      (= (cc val) (call.rt (sym rt_b_cons) ba ba))\n", "      (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba))\n", "      (= (s i64) (l.add ab ws))\n", "      (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na)))\n", "    (block oob () (attrs cold)\n", "      (trap (sym bounds)))\n", "    (block done ()\n", "      (ret ba)))\n")
}

// rp8c3 loop-pass fixture: the header carries the vector `hv` and its length `hl` with a `(len-of hv)` fact, both
// loop invariant, so the versioning dispatch block copies a `len-of` parameter fact.
func xaAirOptStLpLenofSrc() any {
	return alCat("  (func lp_lenof ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix)))\n", "      (= (l0 i64) (l.load (type i64) v (i 3)) (facts (len-of v)))\n", "      (jump (hdr i acc v l0)))\n", "    (block hdr ((bi val (fix)) (ba val (fix)) (hv val ((kind i64-vec))) (hl i64 ((len-of hv))))\n", "      (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n))\n", "      (= (c b1) (l.lt x lim))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) hv (i 3)))\n", "      (= (ok b1) (l.ult ix ln))\n", "      (br ok rd oob))\n", "    (block rd ()\n", "      (= (w i64) (l.loadx (type i64) hv ix (i 8) (i 11)))\n", "      (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba))\n", "      (= (s i64) (l.add ab ws))\n", "      (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na hv hl)))\n", "    (block oob () (attrs cold)\n", "      (trap (sym bounds)))\n", "    (block done ()\n", "      (ret ba)))\n")
}

// First block of `fn` whose name contains `part`, or nil.
func xaAirOptStBlkNamedLike(fn any, part any) any {
	return xaAirOptStBlkLikeLoop(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), part)
}

// Tail-recursive block loop backing xa-air-opt-st-blk-named-like.
func xaAirOptStBlkLikeLoop(blocks any, i any, n any, part any) any {
	if (i >= n) {
		return nil
	} else if (stringFind(alStr(xaAirBlkName(alVecRef(blocks, i))), part, 0) >= 0) {
		return alVecRef(blocks, i)
	} else {
		return xaAirOptStBlkLikeLoop(blocks, alWrap((i + 1)), n, part)
	}
}

// True when the BCE phase versions `lp_lenof` (before any cleanup) with a dispatch block whose length parameter's
// `len-of` fact names the dispatch block's own vector parameter, not the header's `hv`.
func xaAirOptStLpLenofDispP(fn0 any) any {
	f1 := func() any { if (fn0 == nil) { return nil }; return nth(0, xaAirOptLoopPhase(alSym("bce"), fn0, map[any]any{}, 0, 6)) }()
	d := func() any { if (f1 == nil) { return nil }; return xaAirOptStBlkNamedLike(f1, "_lvd") }()
	ps := func() any { if (d == nil) { return nil }; return xaAirBlkParams(d) }()
	return ((xaListLen(ps) == 4) &&
		(!(alEqual(nth(0, nth(2, ps)), "hv"))) &&
		alEqual(nth(2, nth(3, ps)), []any{[]any{"len-of", nth(0, nth(2, ps))}}))
}

// True when every block-parameter `len-of` fact of `fn` names a value of its value table (no dangling referent).
func xaAirOptStParamLenofOkP(fn any) any {
	return xaAirOptStParamLenofBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), xaAirFnValtbl(fn))
}

// Tail-recursive block loop backing xa-air-opt-st-param-lenof-ok-p.
func xaAirOptStParamLenofBlks(blocks any, i any, n any, vt any) any {
	if (i >= n) {
		return true
	} else if (!(alTruthy(xaAirOptStParamLenofPs(xaAirBlkParams(alVecRef(blocks, i)), vt)))) {
		return nil
	} else {
		return xaAirOptStParamLenofBlks(blocks, alWrap((i + 1)), n, vt)
	}
}

// True when no parameter of the list has a `len-of` fact naming a value missing from `vt`.
func xaAirOptStParamLenofPs(ps any, vt any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaAirOptStDanglingLenofP(nth(2, alHead(ps)), vt)) {
		return nil
	} else {
		return xaAirOptStParamLenofPs(alTail(ps), vt)
	}
}

// True when a fact list holds a `len-of` fact naming a value missing from `vt`.
func xaAirOptStDanglingLenofP(facts any, vt any) any {
	if (!pairp(facts)) {
		return nil
	} else if (pairp(alHead(facts)) &&
		alEqual(alHead(alHead(facts)), "len-of") &&
		(!(pairp(alGet(vt, nth(1, alHead(facts))))))) {
		return true
	} else {
		return xaAirOptStDanglingLenofP(alTail(facts), vt)
	}
}

// rp8c3 regressions for the loop pass: no stale pre-GC pointer bits materialized at the loop entry across a loop
// safepoint (with a `(fix)` positive control), and dispatch parameter `len-of` facts renamed to dispatch names and
// never left dangling after the cleanup, with the transformed module verifier clean.
func xaAirOptStLoopRp8c3Checks() any {
	src := alCat("(air-module loop_rp8c3 (attrs privileged)\n", xaAirOptStLpGcbSrc("lp_gcb_ptr", nil), xaAirOptStLpGcbSrc("lp_gcb_fix", true), xaAirOptStLpLenofSrc(), ")\n")
	pr := xaAirParseStr(src)
	m0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return alTail(pr) }()
	m := func() any { if (m0 == nil) { return nil }; return xaAirOptLoopMod(m0) }()
	fp := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "lp_gcb_ptr") }()
	ff := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "lp_gcb_fix") }()
	fl := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "lp_lenof") }()
	return []any{
		xaAirOptStCheck(
			alAnd(m0, func() any { return alHead(xaAirVerifyModOpts(m0, true)) }),
			"loop-rp8c3-fixture-verify",
		),
		xaAirOptStCheck(
			alAnd(m, func() any { return alHead(xaAirVerifyModOpts(m, true)) }),
			"loop-rp8c3-out-verify",
		),
		xaAirOptStCheck(
			alAnd(fp, func() any { return alEq(fp, xaAirOptStFindFn(m0, "lp_gcb_ptr")) }),
			"loop-valbits-ptr-not-materialized",
		),
		xaAirOptStCheck(
			alAnd(ff, func() any { return (!(xaAirOptStBlkNamedLike(ff, "_lf") == nil)) }),
			"loop-valbits-fix-versioned",
		),
		xaAirOptStCheck(
			alAnd(m0, func() any { return xaAirOptStLpLenofDispP(xaAirOptStFindFn(m0, "lp_lenof")) }),
			"loop-disp-lenof-renamed",
		),
		xaAirOptStCheck(
			alAnd(
				fl,
				func() any {
					return alAnd(
						(!(xaAirOptStBlkNamedLike(fl, "_lf") == nil)),
						func() any {
							return xaAirOptStParamLenofOkP(fl)
						},
					)
				},
			),
			"loop-lenof-versioned-no-dangling",
		),
	}
}

// Returns the target block name of arm `arm-i` (1=true, 2=false) of a `br` terminator in `bname`, or nil.
// local
func xaAirOptStBrArmTarget(fn any, bname any, armI int64) any {
	b := alGet(xaAirFnBlkidx(fn), bname)
	if (b == nil) {
		return nil
	} else {
		term := xaAirBlkTerm(alVecRef(xaAirFnBlocks(fn), b))
		if ((!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			alEq(xaAirVOpTag(nth(armI, xaAirTermArgs(term))), alSym("blk-ref"))) {
			return xaAirVOpArg1(nth(armI, xaAirTermArgs(term)))
		} else {
			return nil
		}
	}
}

// Regression tests for W6-C soundness fixes: signed-negative unsigned-cmp edge bounds and AIR-L jump-threading
// purity (`l.load.vol`, `l.store`, `l.sdiv`) and join-parameter dominance checks.
// local
func xaAirOptStW6cChecks() any {
	src := alCat("(air-module w6c_sound (attrs privileged)\n", "  (func l_dp_ult_neg_no ((a i64) (b i64)) -> (i64)\n", "    (block entry ((a i64) (b i64))\n", "      (= (c1 b1) (l.ge b (i -5)))\n", "      (br c1 chk_hi bad))\n", "    (block chk_hi () (= (c2 b1) (l.le b (i 10))) (br c2 chk_u bad))\n", "    (block chk_u () (= (cu b1) (l.ult a b)) (br cu inner bad))\n", "    (block inner () (= (ca b1) (l.lt a (i 10))) (br ca ok bad))\n", "    (block ok () (ret (i 1))) (block bad () (ret (i 0))))\n", "  (func l_jt_vol_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects read sync))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (v i64) (l.load.vol (type i64) p (i 0))) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_store_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects write))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (l.store (type i64) p (i 0) (i 9)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_trap_no ((x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects trap))\n", "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j (i -1))))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (q i64) (l.sdiv x r)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n", "  (func l_jt_param_use_no ((x i64) (f2 b1)) -> (i64)\n", "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j x)))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (ret r)))\n", "  (func l_jt_param_ok ((p ptr) (x i64) (f2 b1)) -> (i64)\n", "    (attrs (effects write))\n", "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n", "    (block pa () (br f2 out1 (j (i 0))))\n", "    (block pb () (br f2 out2 (j x)))\n", "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n", "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n", "    (block neg () (ret (i -1))) (block pos () (l.store (type i64) p (i 0) (i 7)) (ret (i 7)))))\n")
	pr := xaAirParseStr(src)
	m0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return alTail(pr) }()
	r := func() any { if (m0 == nil) { return nil }; return xaAirOptLMod(m0) }()
	m := func() any { if ((r == nil) || alTruthy(xaAirErrP(r))) { return nil }; return alTail(r) }()
	fnUlt := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "l_dp_ult_neg_no") }()
	fnVol := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "l_jt_vol_no") }()
	fnSt := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "l_jt_store_no") }()
	fnTr := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "l_jt_trap_no") }()
	fnPu := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "l_jt_param_use_no") }()
	fnOk := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "l_jt_param_ok") }()
	return []any{
		xaAirOptStCheck(
			alAnd(m, func() any { return alHead(xaAirVerifyModOpts(m, true)) }),
			"w6c-sound-verify",
		),
		xaAirOptStCheck(
			alAnd(fnUlt, func() any { return (xaAirOptStCountOp(fnUlt, "l.lt") == 1) }),
			"w6c-dp-ult-neg-no-fold",
		),
		xaAirOptStCheck(
			alAnd(
				fnVol,
				func() any {
					return ((xaAirOptStCountOp(fnVol, "l.load.vol") == 1) &&
						alEqual(xaAirOptStBrArmTarget(fnVol, "pa", 2), "j"))
				},
			),
			"w6c-jt-vol-no-bypass",
		),
		xaAirOptStCheck(
			alAnd(
				fnSt,
				func() any {
					return ((xaAirOptStCountOp(fnSt, "l.store") == 1) &&
						alEqual(xaAirOptStBrArmTarget(fnSt, "pa", 2), "j"))
				},
			),
			"w6c-jt-store-no-bypass",
		),
		xaAirOptStCheck(
			alAnd(
				fnTr,
				func() any {
					return ((xaAirOptStCountOp(fnTr, "l.sdiv") == 1) && alEqual(xaAirOptStBrArmTarget(fnTr, "pa", 2), "j"))
				},
			),
			"w6c-jt-trap-no-bypass",
		),
		xaAirOptStCheck(
			alAnd(fnPu, func() any { return alEqual(xaAirOptStBrArmTarget(fnPu, "pa", 2), "j") }),
			"w6c-jt-param-use-no-bypass",
		),
		xaAirOptStCheck(
			alAnd(fnOk, func() any { return alEqual(xaAirOptStBrArmTarget(fnOk, "pa", 2), "pos") }),
			"w6c-jt-param-ok-threaded",
		),
		xaAirOptStR1BrsCheck(),
	}
}

// True when `v` has a `(kind strbuf)` fact in `valtbl`.
// local
func xaAirSbbStrbufP(v any, valtbl any) any {
	return xaAirSbbHasKindP(xaAirVValFacts(v, valtbl), "strbuf")
}

// local
func xaAirSbbHasKindP(fs any, k any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		alEqual(alStr(nth(1, alHead(fs))), k)) {
		return true
	} else {
		return xaAirSbbHasKindP(alTail(fs), k)
	}
}

// Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
// Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
// local
func xaAirSbbMatchCap(cblk any, blkidx any, valtbl any, needSbP any) any {
	insts := xaAirBlkInsts(cblk)
	tm := xaAirBlkTerm(cblk)
	if ((!(alLen(insts) == 4)) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		i1 := alVecRef(insts, 1)
		i2 := alVecRef(insts, 2)
		i3 := alVecRef(insts, 3)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		a3 := xaAirInstArgs(i3)
		d0 := xaAirInstDsts(i0)
		d1 := xaAirInstDsts(i1)
		d2 := xaAirInstDsts(i2)
		d3 := xaAirInstDsts(i3)
		tas := xaAirTermArgs(tm)
		if (!(alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
			alEqual(alStr(xaAirInstOp(i1)), "l.load") &&
			alEqual(alStr(xaAirInstOp(i2)), "l.add") &&
			alEqual(alStr(xaAirInstOp(i3)), "l.ule") &&
			pairp(d0) &&
			pairp(d1) &&
			pairp(d2) &&
			pairp(d3) &&
			(xaListLen(a0) == 3) &&
			(xaListLen(a1) == 3) &&
			(xaListLen(a2) == 2) &&
			(xaListLen(a3) == 2) &&
			alEq(xaAirVOpTag(nth(0, a0)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, a0))), "i64") &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, a1))), "i64") &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, a0)), 3) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, a1)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, a1)), 11) &&
			alEqual(xaAirVOpArg1(nth(1, a0)), xaAirVOpArg1(nth(1, a1))) &&
			((!alTruthy(needSbP)) || alTruthy(xaAirSbbStrbufP(xaAirVOpArg1(nth(1, a0)), valtbl))) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a2)), xaAirVDstName(alHead(d0))) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(nth(1, a2))) &&
			alEq(xaAirVOpTag(nth(0, a3)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a3)), xaAirVDstName(alHead(d2))) &&
			alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a3)), xaAirVDstName(alHead(d1))) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(d3))) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil))) {
			return nil
		} else {
			fid := alGet(blkidx, xaAirVOpArg1(nth(1, tas)))
			a := xaAirVOpArg1(nth(1, a2))
			if ((!(fid == nil)) && (a >= 1) && (a <= 8)) {
				return []any{
					xaAirBlkId(cblk),
					xaAirVOpArg1(nth(1, a0)),
					xaAirVDstName(alHead(d0)),
					xaAirVDstName(alHead(d1)),
					a,
					fid,
					xaAirVOpArg1(nth(2, tas)),
					xaAirVDstName(alHead(d2)),
					xaAirVDstName(alHead(d3)),
				}
			} else {
				return nil
			}
		}
	}
}

// True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
// local
func xaAirSbbImmStrP(v any, valtbl any) any {
	return xaAirOptLicmStrKindP(xaAirVValFacts(v, valtbl))
}

// True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
// local
func xaAirSbbUsesNoneP(as any, forbid any) any {
	if (as == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) && alHas(forbid, xaAirVOpArg1(alHead(as)))) {
		return nil
	} else {
		return xaAirSbbUsesNoneP(alTail(as), forbid)
	}
}

// Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
// or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
// local
func xaAirSbbMatchFast(fblk any, cap_2 any, blkidx any, valtbl any, extraForb any) any {
	sb := alVecRef(cap_2, 1)
	ln := alVecRef(cap_2, 2)
	f0 := func() any { if (extraForb == nil) { return map[any]any{} }; return extraForb }()
	forb := alPut(alPut(alPut(alPut(alPut(f0, sb, true), ln, true), alVecRef(cap_2, 3), true), alVecRef(cap_2, 7), true), alVecRef(cap_2, 8), true)
	insts := xaAirBlkInsts(fblk)
	n := alLen(insts)
	tm := xaAirBlkTerm(fblk)
	if ((n < 3) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "jump")))) {
		return nil
	} else {
		sx := alVecRef(insts, alWrap((n - 3)))
		ad := alVecRef(insts, alWrap((n - 2)))
		st := alVecRef(insts, alWrap((n - 1)))
		sxa := xaAirInstArgs(sx)
		ada := xaAirInstArgs(ad)
		sta := xaAirInstArgs(st)
		add := xaAirInstDsts(ad)
		tas := xaAirTermArgs(tm)
		jref := func() any { if (pairp(tas) && (alTail(tas) == nil) && alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref"))) { return alHead(tas) }; return nil }()
		jargs := func() any { if (jref == nil) { return nil }; return xaAirVOpArg2(jref) }()
		jn := xaListLen(jargs)
		if (!(alEqual(alStr(xaAirInstOp(sx)), "l.storex") &&
			(xaListLen(sxa) == 6) &&
			alEq(xaAirVOpTag(nth(1, sxa)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, sxa)), sb) &&
			alEq(xaAirVOpTag(nth(2, sxa)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(2, sxa)), ln) &&
			alEq(xaAirVOpTag(nth(3, sxa)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, sxa)), 1) &&
			alEq(xaAirVOpTag(nth(4, sxa)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(4, sxa)), 19) &&
			alTruthy(xaAirSbbUsesNoneP([]any{nth(5, sxa)}, forb)) &&
			alEqual(alStr(xaAirInstOp(ad)), "l.add") &&
			pairp(add) &&
			(xaListLen(ada) == 2) &&
			alEq(xaAirVOpTag(nth(0, ada)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ada)), ln) &&
			alEq(xaAirVOpTag(nth(1, ada)), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(nth(1, ada))) &&
			alEqual(alStr(xaAirInstOp(st)), "l.store") &&
			(xaListLen(sta) == 4) &&
			alEq(xaAirVOpTag(nth(0, sta)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, sta))), "i64") &&
			alEq(xaAirVOpTag(nth(1, sta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, sta)), sb) &&
			alEq(xaAirVOpTag(nth(2, sta)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, sta)), 3) &&
			alEq(xaAirVOpTag(nth(3, sta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(3, sta)), xaAirVDstName(alHead(add))) &&
			(!(jref == nil)) &&
			((jn == 1) || (jn == 2)) &&
			alEq(xaAirVOpTag(nth(0, jargs)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, jargs)), sb) &&
			((jn == 1) ||
				(alEq(xaAirVOpTag(nth(1, jargs)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(1, jargs)), 1))) &&
			alTruthy(xaAirSbbPureSliceP(insts, 0, alWrap((n - 3)), forb, valtbl)))) {
			return nil
		} else {
			jid := alGet(blkidx, xaAirVOpArg1(jref))
			w := xaAirVOpArg1(nth(1, ada))
			if ((!(jid == nil)) && (w >= 1) && (w <= 8)) {
				return []any{
					reverse(xaAirOptGvnPrefix(insts, 0, alWrap((n - 3)), nil)),
					sx,
					w,
					jid,
					(jn == 2),
					tm,
					xaAirVDstName(alHead(add)),
				}
			} else {
				return nil
			}
		}
	}
}

// True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
// that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
// local
func xaAirSbbPureSliceP(insts []any, i int64, n int64, forbid any, valtbl any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		okOp := func() any {
			if (alEqual(op, "l.add") ||
				alEqual(op, "l.sub") ||
				alEqual(op, "l.mul") ||
				alEqual(op, "l.and") ||
				alEqual(op, "l.or") ||
				alEqual(op, "l.xor") ||
				alEqual(op, "l.shl") ||
				alEqual(op, "l.shr") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.zext") ||
				alEqual(op, "l.sext") ||
				alEqual(op, "l.trunc") ||
				alEqual(op, "l.bswap") ||
				alEqual(op, "l.val.bits") ||
				alEqual(op, "l.fix.word") ||
				alEqual(op, "h.const")) {
				return true
			} else if (alEqual(op, "l.loadx") &&
				pairp(as) &&
				pairp(alTail(as)) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				(!(alTruthy(xaAirOptLicmTagP(xaAirInstAttrs(ins), "volatile")))) &&
				alTruthy(xaAirSbbImmStrP(xaAirVOpArg1(nth(1, as)), valtbl))) {
				return true
			} else {
				return nil
			}
		}()
		if (alTruthy(okOp) && alTruthy(xaAirSbbUsesNoneP(as, forbid))) {
			return xaAirSbbPureSliceP(insts, alWrap((i + 1)), n, forbid, valtbl)
		} else {
			return nil
		}
	}
}

// Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
// to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
// local
func xaAirSbbMatchJoin(jblk any, pwfP any, blkidx any, valtbl any, extraForb any) any {
	ps := xaAirBlkParams(jblk)
	insts := xaAirBlkInsts(jblk)
	n := alLen(insts)
	tm := xaAirBlkTerm(jblk)
	if ((tm == nil) || (!(xaListLen(ps) == func() any { if alTruthy(pwfP) { return 2 }; return 1 }()))) {
		return nil
	} else {
		sbP := xaAirVDstName(nth(0, ps))
		pwfNm := func() any { if alTruthy(pwfP) { return xaAirVDstName(nth(1, ps)) }; return nil }()
		f0 := func() any { if (extraForb == nil) { return map[any]any{} }; return extraForb }()
		forb := func() any { if (pwfNm == nil) { return alPut(f0, sbP, true) }; return alPut(alPut(f0, sbP, true), pwfNm, true) }()
		top := alStr(xaAirTermOp(tm))
		tas := xaAirTermArgs(tm)
		if (alTruthy(pwfP) &&
			alEqual(top, "br") &&
			(n >= 1) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil)) {
			last := alVecRef(insts, alWrap((n - 1)))
			la := xaAirInstArgs(last)
			ld := xaAirInstDsts(last)
			c2id := alGet(blkidx, xaAirVOpArg1(nth(2, tas)))
			if ((!(c2id == nil)) &&
				alEqual(alStr(xaAirInstOp(last)), "l.eq") &&
				pairp(ld) &&
				alEqual(xaAirVDstName(alHead(ld)), xaAirVOpArg1(nth(0, tas))) &&
				(xaListLen(la) == 2) &&
				alEq(xaAirVOpTag(nth(0, la)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, la)), pwfNm) &&
				alEq(xaAirVOpTag(nth(1, la)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, la)), 0) &&
				alTruthy(xaAirSbbPureSliceP(insts, 0, alWrap((n - 1)), forb, valtbl))) {
				return []any{
					xaAirBlkId(jblk),
					sbP,
					reverse(xaAirOptGvnPrefix(insts, 0, alWrap((n - 1)), nil)),
					c2id,
					xaAirVDstName(alHead(ld)),
					pwfNm,
				}
			} else {
				return nil
			}
		} else if (alEqual(top, "jump") &&
			(xaListLen(tas) == 1) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(alHead(tas)) == nil) &&
			alTruthy(xaAirSbbPureSliceP(insts, 0, n, forb, valtbl))) {
			c2id := alGet(blkidx, xaAirVOpArg1(alHead(tas)))
			if (c2id == nil) {
				return nil
			} else {
				return []any{xaAirBlkId(jblk), sbP, reverse(xaAirOptGvnPrefix(insts, 0, n, nil)), c2id, nil, pwfNm}
			}
		} else {
			return nil
		}
	}
}

// Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
// local
func xaAirSbbChain(cid any, expSb any, blocks any, blkidx any, predCnt any, valtbl any, cforb any, seen any, rem int64, acc any) any {
	if ((rem <= 0) || alHas(seen, cid)) {
		return reverse(acc)
	} else {
		cap_2 := xaAirSbbMatchCap(alVecRef(blocks, cid), blkidx, valtbl, (expSb == nil))
		if ((cap_2 == nil) || ((!(expSb == nil)) && (!(alEqual(alVecRef(cap_2, 1), expSb))))) {
			return reverse(acc)
		} else {
			fid := alVecRef(cap_2, 5)
			cf1 := alPut(alPut(func() any { if (cforb == nil) { return map[any]any{} }; return cforb }(), alVecRef(cap_2, 7), true), alVecRef(cap_2, 8), true)
			cf2 := func() any { if (expSb == nil) { return cf1 }; return alPut(alPut(cf1, alVecRef(cap_2, 2), true), alVecRef(cap_2, 3), true) }()
			fst := func() any { if alEqual(alGet(predCnt, fid), 1) { return xaAirSbbMatchFast(alVecRef(blocks, fid), cap_2, blkidx, valtbl, cf2) }; return nil }()
			if (fst == nil) {
				return reverse(acc)
			} else {
				jid := alVecRef(fst, 3)
				cf3 := alPut(cf2, alVecRef(fst, 6), true)
				jn := func() any { if (rem > 1) { return xaAirSbbMatchJoin(alVecRef(blocks, jid), alVecRef(fst, 4), blkidx, valtbl, cf3) }; return nil }()
				if (jn == nil) {
					return reverse(alCons([]any{cap_2, fst, nil}, acc))
				} else {
					c2 := nth(3, jn)
					if (xaAirSbbMatchCap(alVecRef(blocks, c2), blkidx, valtbl, nil) == nil) {
						return reverse(alCons([]any{cap_2, fst, nil}, acc))
					} else {
						return xaAirSbbChain(
							c2,
							nth(1, jn),
							blocks,
							blkidx,
							predCnt,
							valtbl,
							cf3,
							alPut(seen, cid, true),
							alWrap((rem - 1)),
							alCons([]any{cap_2, fst, jn}, acc),
						)
					}
				}
			}
		}
	}
}

// Add all defs from instruction list `is` into set `m`.
// local
func xaAirSbbAddDefs(is any, m any) any {
	if (is == nil) {
		return m
	} else {
		ds := xaAirInstDsts(alHead(is))
		return xaAirSbbAddDefs(
			alTail(is),
			func() any { if pairp(ds) { return alPut(m, xaAirVDstName(alHead(ds)), true) }; return m }(),
		)
	}
}

// Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
// before `J_k`) and internal defined SSA vars of chain `ch`.
// local
func xaAirSbbAddCold(blk any, blkidx any, bset any, depth int64) any {
	if ((depth <= 0) || (blk == nil)) {
		return bset
	} else {
		id := xaAirBlkId(blk)
		if alHas(bset, id) {
			return bset
		} else {
			b1 := alPut(bset, id, true)
			tm := xaAirBlkTerm(blk)
			op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			if ((alEqual(op, "jump") || alEqual(op, "br")) && pairp(tas)) {
				return xaAirSbbAddColdRefs(tas, blkidx, b1, alWrap((depth - 1)))
			} else {
				return b1
			}
		}
	}
}

// local
func xaAirSbbAddColdRefs(tas any, blkidx any, bset any, depth int64) any {
	if (tas == nil) {
		return bset
	} else {
		a := alHead(tas)
		tid := func() any { if alEq(xaAirVOpTag(a), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(a)) }; return nil }()
		return xaAirSbbAddColdRefs(
			alTail(tas),
			blkidx,
			func() any { if ((tid == nil) || alHas(bset, tid)) { return bset }; return alPut(bset, tid, true) }(),
			depth,
		)
	}
}

// local
func xaAirSbbChainSets(ch any, blocks any, blkidx any, bset any, dset any, firstP any) any {
	if (ch == nil) {
		return alCons(bset, dset)
	} else {
		e := alHead(ch)
		cap_2 := nth(0, e)
		fst := nth(1, e)
		jn := nth(2, e)
		b1 := alPut(bset, alVecRef(cap_2, 5), true)
		d0 := alPut(alPut(alPut(dset, alVecRef(fst, 6), true), alVecRef(cap_2, 7), true), alVecRef(cap_2, 8), true)
		d0b := func() any { if alTruthy(firstP) { return d0 }; return alPut(alPut(d0, alVecRef(cap_2, 2), true), alVecRef(cap_2, 3), true) }()
		d1 := xaAirSbbAddDefs(alVecRef(fst, 0), d0b)
		if ((jn == nil) || (alTail(ch) == nil)) {
			return xaAirSbbChainSets(alTail(ch), blocks, blkidx, b1, d1, nil)
		} else {
			jid := nth(0, jn)
			jblk := alVecRef(blocks, jid)
			jtm := xaAirBlkTerm(jblk)
			jtas := func() any { if (jtm == nil) { return nil }; return xaAirTermArgs(jtm) }()
			pwfId := func() any {
				if (alEqual(alStr(xaAirTermOp(jtm)), "br") &&
					(xaListLen(jtas) == 3) &&
					alEq(xaAirVOpTag(nth(1, jtas)), alSym("blk-ref"))) {
					return alGet(blkidx, xaAirVOpArg1(nth(1, jtas)))
				} else {
					return nil
				}
			}()
			c2 := nth(0, alHead(alTail(ch)))
			c2id := alVecRef(c2, 0)
			g2id := alGet(blkidx, alVecRef(c2, 6))
			b2 := alPut(alPut(b1, jid, true), c2id, true)
			b3 := func() any { if (g2id == nil) { return b2 }; return alPut(b2, g2id, true) }()
			b4 := func() any { if (pwfId == nil) { return b3 }; return xaAirSbbAddCold(alVecRef(blocks, pwfId), blkidx, b3, 2) }()
			peq := nth(4, jn)
			pnm := nth(5, jn)
			d1b := alPut(d1, nth(1, jn), true)
			d1c := func() any { if (pnm == nil) { return d1b }; return alPut(d1b, pnm, true) }()
			d2 := xaAirSbbAddDefs(
				nth(2, jn),
				func() any { if (peq == nil) { return d1c }; return alPut(d1c, peq, true) }(),
			)
			return xaAirSbbChainSets(alTail(ch), blocks, blkidx, b4, d2, nil)
		}
	}
}

// Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
// local
func xaAirSbbCloneInsts(is any, pfx any, vm any, valtbl any, taken any, acc any) any {
	if (is == nil) {
		return []any{acc, vm, taken}
	} else {
		ins := alHead(is)
		ds := xaAirInstDsts(ins)
		nargs := xaAirOptSubstOps(xaAirInstArgs(ins), vm, nil)
		hasD := (pairp(ds) && (alTail(ds) == nil))
		onm := func() any { if alTruthy(hasD) { return xaAirVDstName(alHead(ds)) }; return nil }()
		nnm := func() any { if alTruthy(hasD) { return xaAirOptLoopFreshBlk(alCat(pfx, onm), "_", 0, valtbl, taken) }; return nil }()
		tk1 := func() any { if alTruthy(hasD) { return alPut(taken, nnm, true) }; return taken }()
		nds := func() any { if alTruthy(hasD) { return []any{[]any{nnm, xaAirVDstType(alHead(ds))}} }; return ds }()
		nins := xaAirMkInst(
			nds,
			xaAirInstOp(ins),
			nargs,
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
		return xaAirSbbCloneInsts(
			alTail(is),
			pfx,
			func() any { if alTruthy(hasD) { return alPut(vm, onm, []any{alSym("var"), nnm}) }; return vm }(),
			valtbl,
			tk1,
			alCons(nins, acc),
		)
	}
}

// Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
// local
func xaAirSbbBuildBody(ch any, sb any, ln any, off int64, need int64, pfx any, vm any, valtbl any, taken any, acc any) any {
	e := alHead(ch)
	cap_2 := nth(0, e)
	fst := nth(1, e)
	jn := nth(2, e)
	cl1 := xaAirSbbCloneInsts(alVecRef(fst, 0), pfx, vm, valtbl, taken, acc)
	vm1 := nth(1, cl1)
	tk1 := nth(2, cl1)
	sx := alVecRef(fst, 1)
	sxa := xaAirInstArgs(sx)
	vop := alHead(xaAirOptSubstOps([]any{nth(5, sxa)}, vm1, nil))
	nsx := xaAirMkInst(
		nil,
		"l.storex",
		[]any{
			nth(0, sxa),
			[]any{alSym("var"), sb},
			[]any{alSym("var"), ln},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), alWrap((19 + off))},
			vop,
		},
		xaAirInstFacts(sx),
		xaAirInstSrc(sx),
		xaAirInstAttrs(sx),
	)
	a := alVecRef(cap_2, 4)
	w := alVecRef(fst, 2)
	need1 := func() any {
		c := alWrap((off + a))
		if (c > need) {
			return c
		} else {
			return need
		}
	}()
	off1 := alWrap((off + w))
	acc1 := alCons(nsx, nth(0, cl1))
	if (alTail(ch) == nil) {
		lnEnd := xaAirOptLoopFreshBlk(alCat(pfx, "ln_end"), "_", 0, valtbl, tk1)
		tk2 := alPut(tk1, lnEnd, true)
		iad := xaAirMkInst(
			[]any{[]any{lnEnd, "i64"}},
			"l.add",
			[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), off1}},
			nil,
			nil,
			nil,
		)
		ist := xaAirMkInst(
			nil,
			"l.store",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), sb},
				[]any{alSym("imm-i"), 3},
				[]any{alSym("var"), lnEnd},
			},
			nil,
			nil,
			nil,
		)
		ltm := alVecRef(fst, 5)
		jref := alHead(xaAirTermArgs(ltm))
		njargs := xaAirOptSubstOps(xaAirVOpArg2(jref), vm1, nil)
		ntm := xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), xaAirVOpArg1(jref), njargs}},
			xaAirTermSrc(ltm),
			xaAirTermAttrs(ltm),
		)
		return []any{alCons(ist, alCons(iad, acc1)), off1, need1, ntm, tk2}
	} else {
		vm2 := alPut(vm1, nth(1, jn), []any{alSym("var"), sb})
		cl2 := xaAirSbbCloneInsts(nth(2, jn), pfx, vm2, valtbl, tk1, acc1)
		return xaAirSbbBuildBody(
			alTail(ch),
			sb,
			ln,
			off1,
			need1,
			pfx,
			nth(1, cl2),
			valtbl,
			nth(2, cl2),
			nth(0, cl2),
		)
	}
}

// Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
// local
func xaAirSbbScan(blocks []any, b int64, nb int64, blkidx any, predCnt any, valtbl any, taken any, skipM any, edits any, extra any, seq int64) any {
	if (b >= nb) {
		return []any{edits, reverse(extra)}
	} else if alHas(skipM, b) {
		return xaAirSbbScan(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			predCnt,
			valtbl,
			taken,
			skipM,
			edits,
			extra,
			seq,
		)
	} else {
		ch := xaAirSbbChain(b, nil, blocks, blkidx, predCnt, valtbl, nil, map[any]any{}, 16, nil)
		if (xaListLen(ch) < 2) {
			return xaAirSbbScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				predCnt,
				valtbl,
				taken,
				skipM,
				edits,
				extra,
				seq,
			)
		} else {
			lastJid := alVecRef(nth(1, alHead(reverse(ch))), 3)
			sets := xaAirSbbChainSets(ch, blocks, blkidx, alPut(map[any]any{}, b, true), map[any]any{}, true)
			bset := alDel(alHead(sets), lastJid)
			if (!(alTruthy(xaAirSbbNoEscapeP(blocks, 0, nb, bset, alTail(sets))))) {
				return xaAirSbbScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					predCnt,
					valtbl,
					taken,
					skipM,
					edits,
					extra,
					seq,
				)
			} else {
				c0 := nth(0, alHead(ch))
				sb := alVecRef(c0, 1)
				ln := alVecRef(c0, 2)
				cp := alVecRef(c0, 3)
				cblk := alVecRef(blocks, b)
				cinsts := xaAirBlkInsts(cblk)
				pfx := alCat(xaAirOptLoopFreshBlk("sbb", "_", seq, valtbl, taken), "_")
				bfNm := xaAirOptLoopFreshBlk("sbb_f", "", seq, blkidx, taken)
				bsNm := xaAirOptLoopFreshBlk("sbb_s", "", seq, blkidx, alPut(taken, bfNm, true))
				tk2 := alPut(alPut(taken, bfNm, true), bsNm, true)
				bd := xaAirSbbBuildBody(ch, sb, ln, 0, 0, pfx, map[any]any{}, valtbl, tk2, nil)
				need := alVecRef(bd, 2)
				tk3 := alVecRef(bd, 4)
				leNm := xaAirOptLoopFreshBlk(alCat(pfx, "le"), "_", 0, valtbl, tk3)
				rmNm := xaAirOptLoopFreshBlk(alCat(pfx, "rm"), "_", 0, valtbl, alPut(tk3, leNm, true))
				okNm := xaAirOptLoopFreshBlk(
					alCat(pfx, "ok"),
					"_",
					0,
					valtbl,
					alPut(alPut(tk3, leNm, true), rmNm, true),
				)
				c1Nm := xaAirOptLoopFreshBlk(
					"sbb_c",
					"",
					seq,
					blkidx,
					alPut(alPut(alPut(tk3, leNm, true), rmNm, true), okNm, true),
				)
				tk4 := alPut(alPut(alPut(alPut(tk3, leNm, true), rmNm, true), okNm, true), c1Nm, true)
				ncInsts := xaAirListToVec(
					[]any{
						alVecRef(cinsts, 0),
						alVecRef(cinsts, 1),
						xaAirMkInst(
							[]any{[]any{leNm, "b1"}},
							"l.ule",
							[]any{[]any{alSym("var"), ln}, []any{alSym("var"), cp}},
							nil,
							nil,
							nil,
						),
					},
				)
				ncBlk := xaAirMkBlk(
					b,
					xaAirBlkName(cblk),
					xaAirBlkParams(cblk),
					ncInsts,
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), leNm},
							[]any{alSym("blk-ref"), c1Nm, nil},
							[]any{alSym("blk-ref"), bsNm, nil},
						},
						nil,
						nil,
					),
					xaAirBlkAttrs(cblk),
				)
				c1Blk := xaAirMkBlk(
					-1,
					c1Nm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{rmNm, "i64"}},
								"l.sub",
								[]any{[]any{alSym("var"), cp}, []any{alSym("var"), ln}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{okNm, "b1"}},
								"l.ule",
								[]any{[]any{alSym("imm-i"), need}, []any{alSym("var"), rmNm}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), okNm},
							[]any{alSym("blk-ref"), bfNm, nil},
							[]any{alSym("blk-ref"), bsNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bfBlk := xaAirMkBlk(-1, bfNm, nil, xaAirListToVec(reverse(alVecRef(bd, 0))), alVecRef(bd, 3), nil)
				bsBlk := xaAirMkBlk(
					-1,
					bsNm,
					nil,
					xaAirListToVec([]any{alVecRef(cinsts, 2), alVecRef(cinsts, 3)}),
					xaAirBlkTerm(cblk),
					[]any{"cold"},
				)
				skip1 := xaAirSbbMarkChain(ch, skipM)
				return xaAirSbbScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					predCnt,
					valtbl,
					tk4,
					skip1,
					alPut(edits, b, ncBlk),
					alCons(bsBlk, alCons(bfBlk, alCons(c1Blk, extra))),
					alWrap((seq + 1)),
				)
			}
		}
	}
}

// local
func xaAirSbbMarkChain(ch any, m any) any {
	if (ch == nil) {
		return m
	} else {
		return xaAirSbbMarkChain(alTail(ch), alPut(m, alVecRef(nth(0, alHead(ch)), 0), true))
	}
}

// Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
func xaAirOptSbBatchFn(fn any) any {
	attrs := xaAirFnAttrs(fn)
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 6) ||
		alTruthy(xaAirVHasAttrP(attrs, "opt-size")) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn)))) {
		return xaAirOptSar3CancelFn(fn)
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
		res := xaAirSbbScan(
			blocks,
			0,
			nb,
			blkidx,
			predCnt,
			valtbl,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			0,
		)
		edits := nth(0, res)
		extra := nth(1, res)
		if (extra == nil) {
			return xaAirOptSar3CancelFn(fn)
		} else {
			merged := xaAirOptHMergeBlks(blocks, 0, nb, edits, nil)
			return xaAirOptSar3CancelFn(xaAirOptDceFn(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(merged, 0, nb, extra, nil))))
		}
	}
}

// Build a 3-site PWF chain AIR-L fixture whose intermediate join `j1` loads `(len-of vj1)` so chain fusion clones it.
// local
func xaAirOptR496PwfSrc() any {
	return alCat("(air-module r496_pwf (func f ((v0 val ((kind u8-vec))) (x val (fix))) -> (val) (attrs (effects read write alloc move hp trap div) loop-opt)\n", "  (block h1 ((v0 val ((kind u8-vec))) (x val (fix)))\n", "    (= (sb1 i64) (l.tc.load (type i64) (sym sandbox))) (= (c1 b1) (l.ne sb1 (i 2))) (br c1 w1 f1))\n", "  (block w1 () (= (b1 i64) (l.val.bits v0)) (= (o1 i64) (l.sub b1 (i 5)))\n", "    (= (ow1 i64) (call.rt (sym rt_w1d_vec_writable) o1)) (= (wc1 b1) (l.ne ow1 (i 0))) (br wc1 p1 f1))\n", "  (block p1 () (= (z1 i8) (l.trunc (type i8) (i 1))) (l.store (type i8) v0 (i 11) z1) (jump j1 v0))\n", "  (block f1 () (attrs cold) (= (r1 val) (call.rt (sym rt_fbip_u8_vec_set) v0 (i 0) x)) (jump j1 r1))\n", "  (block j1 ((vj1 val)) (= (ln1 i64) (l.load (type i64) vj1 (i 3)) (facts (len-of vj1)))\n", "    (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) (= (c2 b1) (l.ne sb2 (i 2))) (br c2 w2 f2))\n", "  (block w2 () (= (b2 i64) (l.val.bits vj1)) (= (o2 i64) (l.sub b2 (i 5)))\n", "    (= (ow2 i64) (call.rt (sym rt_w1d_vec_writable) o2)) (= (wc2 b1) (l.ne ow2 (i 0))) (br wc2 p2 f2))\n", "  (block p2 () (= (t2 i8) (l.trunc (type i8) ln1)) (l.store (type i8) vj1 (i 12) t2) (jump j2 vj1))\n", "  (block f2 () (attrs cold) (= (r2 val) (call.rt (sym rt_fbip_u8_vec_set) vj1 (i 8) x)) (jump j2 r2))\n", "  (block j2 ((vj2 val)) (= (sb3 i64) (l.tc.load (type i64) (sym sandbox))) (= (c3 b1) (l.ne sb3 (i 2))) (br c3 w3 f3))\n", "  (block w3 () (= (b3 i64) (l.val.bits vj2)) (= (o3 i64) (l.sub b3 (i 5)))\n", "    (= (ow3 i64) (call.rt (sym rt_w1d_vec_writable) o3)) (= (wc3 b1) (l.ne ow3 (i 0))) (br wc3 p3 f3))\n", "  (block p3 () (= (z3 i8) (l.trunc (type i8) (i 3))) (l.store (type i8) vj2 (i 13) z3) (jump j3 vj2))\n", "  (block f3 () (attrs cold) (= (r3 val) (call.rt (sym rt_fbip_u8_vec_set) vj2 (i 16) x)) (jump j3 r3))\n", "  (block j3 ((vj3 val)) (ret vj3))))\n")
}

// True when every instruction `len-of` fact in `blocks[b..nb)` references a value present in `vt` and none names `bad`.
// local
func xaAirOptR496InstLenofOkP(blocks any, b any, nb any, vt any, bad any) any {
	if (b >= nb) {
		return true
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		ok := xaAirOptR496InstsLenofOkP(insts, 0, alLen(insts), vt, bad)
		if alTruthy(ok) {
			return xaAirOptR496InstLenofOkP(blocks, alWrap((b + 1)), nb, vt, bad)
		} else {
			return nil
		}
	}
}

// Inner loop for `xa-air-opt-r496-inst-lenof-ok-p`.
// local
func xaAirOptR496InstsLenofOkP(insts any, i any, n any, vt any, bad any) any {
	if (i >= n) {
		return true
	} else {
		fs := xaAirInstFacts(alVecRef(insts, i))
		if alTruthy(xaAirOptR496FactsOkP(fs, vt, bad)) {
			return xaAirOptR496InstsLenofOkP(insts, alWrap((i + 1)), n, vt, bad)
		} else {
			return nil
		}
	}
}

// True when no `("len-of" v)` in `fs` is absent from `vt` or equals `bad`.
// local
func xaAirOptR496FactsOkP(fs any, vt any, bad any) any {
	if (fs == nil) {
		return true
	} else if (pairp(alHead(fs)) && alEqual(alStr(alHead(alHead(fs))), "len-of") && pairp(alTail(alHead(fs)))) {
		vn := alStr(nth(1, alHead(fs)))
		if (alEqual(vn, bad) || (alGet(vt, vn) == nil)) {
			return nil
		} else {
			return xaAirOptR496FactsOkP(alTail(fs), vt, bad)
		}
	} else {
		return xaAirOptR496FactsOkP(alTail(fs), vt, bad)
	}
}

// Regressions for 05712de25 AIR passes: (1) dom-prop must not alias raw-struct `vec` across `rt_b_vec_set` into `s104:`/`vl:`,
// and (2) PWF straight-line store-chain fusion must rewrite `(len-of vj1)` facts on cloned instructions to `v0`.
func xaAirOptR496Selftest() any {
	sDp := alCat("(air-module r496_dp (func f ((v val ((kind vec))) (k val (fix)) (x val)) -> (i64)\n", "  (attrs (effects write alloc trap) loop-opt)\n", "  (block e ((v val ((kind vec))) (k val (fix)) (x val))\n", "    (= (v2 val) (call.rt (sym rt_b_vec_set) v k x))\n", "    (= (h2 i64) (l.load (type i64) v2 (i -5))) (= (sub2 i64) (l.and h2 (i 248)))\n", "    (= (c b1) (l.eq sub2 (i 104))) (br c ok bad))\n", "  (block ok () (= (l2 i64) (l.load (type i64) v2 (i 3))) (= (l1 i64) (l.load (type i64) v (i 3)))\n", "    (= (sum i64) (l.add l2 l1)) (ret sum))\n", "  (block bad () (attrs cold) (ret (i 0)))))\n")
	pDp := xaAirParseStr(sDp)
	fDp := func() any { if alTruthy(xaAirErrP(pDp)) { return nil }; return xaAirOptLDomPropFn(alHead(xaAirModFuncs(alTail(pDp)))) }()
	dpOk := ((!(fDp == nil)) && (xaAirOptStCountOp(fDp, "l.load") == 3))
	pPw := xaAirParseStr(xaAirOptR496PwfSrc())
	mPw := func() any { if alTruthy(xaAirErrP(pPw)) { return nil }; return alTail(pPw) }()
	fPw0 := func() any { if (mPw == nil) { return nil }; return alHead(xaAirModFuncs(mPw)) }()
	fPw := func() any { if (fPw0 == nil) { return nil }; return xaAirPwfRun(fPw0, xaAirFnBlocks(fPw0), alLen(xaAirFnBlocks(fPw0)), map[any]any{}) }()
	p1Blk := func() any { if (fPw == nil) { return nil }; return xaAirOptStBlkNamedLike(fPw, "p1") }()
	vrPw := func() any { if (fPw == nil) { return nil }; return xaAirVerifyModOpts(xaAirMkMod("r496_pwf", nil, []any{fPw}, nil), true) }()
	pwOk := alAnd(
		(!(fPw == nil)),
		func() any {
			return alAnd(
				(!(p1Blk == nil)),
				func() any {
					return alAnd(
						(alLen(xaAirBlkInsts(p1Blk)) >= 4),
						func() any {
							return alAnd(
								xaAirOptR496InstLenofOkP([]any{p1Blk}, 0, 1, xaAirFnValtbl(fPw), "vj1"),
								func() any {
									return ((!(vrPw == nil)) && (!(alHead(vrPw) == nil)))
								},
							)
						},
					)
				},
			)
		},
	)
	pst := alPut(alPut(alPut(alPut(map[any]any{}, "v0", alCons(alSym("f64"), "p0")), "v1", alCons(alSym("f64"), "p1")), "v2", alCons(alSym("f64"), "p0")), "v3", alCons(alSym("f64"), nil))
	pl2 := []any{alCons(0, "a"), alCons(1, "b")}
	pl1 := []any{alCons(0, "a")}
	ptwProvOk := alAnd(
		xaAirPtwCallArgsOkP(
			pl2,
			[]any{[]any{alSym("var"), "v0"}, []any{alSym("var"), "v1"}},
			pst,
			alSym("f64"),
		),
		func() any {
			return alAnd(
				(!(alTruthy(xaAirPtwCallArgsOkP(
					pl2,
					[]any{[]any{alSym("var"), "v0"}, []any{alSym("var"), "v2"}},
					pst,
					alSym("f64"),
				)))),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirPtwCallArgsOkP(
							pl2,
							[]any{[]any{alSym("var"), "v0"}, []any{alSym("var"), "v3"}},
							pst,
							alSym("f64"),
						)))),
						func() any {
							return alAnd(
								xaAirPtwCallArgsOkP(pl1, []any{[]any{alSym("var"), "v3"}}, pst, alSym("f64")),
								func() any {
									return (alEqual(xaAirPtwMeetVal(alCons(alSym("f64"), "p0"), alCons(alSym("f64"), "p1")), alCons(alSym("f64"), nil)) &&
										alEqual(xaAirPtwMeetVal(alCons(alSym("f64"), "p0"), alCons(alSym("f64"), "p0")), alCons(alSym("f64"), "p0")))
								},
							)
						},
					)
				},
			)
		},
	)
	sRg := alCat("(air-module c3_sl_retguard\n", "  (func lp_any ((x val) (n i64)) -> (val) (attrs (effects div) loop-opt)\n", "    (block e ((x val) (n i64)) (jump (h x n)))\n", "    (block h ((px val) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n", "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n", "    (block d () (ret px)))\n", "  (func caller ((v val) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n", "    (block e ((v val) (n i64)) (tailcall (sym lp_any) v n (attr ret-guard \"fix\")))))\n")
	pRg := xaAirParseStr(sRg)
	fnsRg := func() any { if alTruthy(xaAirErrP(pRg)) { return nil }; return xaAirOptLInlineStraightMod(xaAirModFuncs(alTail(pRg))) }()
	fcRg := func() any { if (fnsRg == nil) { return nil }; return xaAirOptStFindFnLoop(fnsRg, "caller") }()
	vrRg := func() any { if (fnsRg == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("c3_sl_retguard", nil, fnsRg, nil)) }()
	rgOk := ((!(fcRg == nil)) &&
		(!(vrRg == nil)) &&
		(!(alHead(vrRg) == nil)) &&
		(xaAirOptStCountCallee(fcRg, "lp_any") == 1))
	return append(
		xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck(dpOk, "r496-dp-raw-vec-set-no-vl-cse"),
				xaAirOptLicmStCheck(pwOk, "r496-pwf-chain-lenof-fact-subst"),
				xaAirOptLicmStCheck(ptwProvOk, "ptw-provenance-alias-guard"),
				xaAirOptLicmStCheck(rgOk, "c3-sl-loop-retguard-fix-kept"),
				xaAirOptLicmStCheck(xaAirOptR2StGuardsP(), "r2-trm-width-and-r3-sink-refine"),
			},
			nil,
		),
		xaAirOptLC3Selftest(),
	)
}

