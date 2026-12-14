// [Alien pure view (go) | 161 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Tag-0 & constant-i64 helpers
// Checks whether an i64 operand is provably a multiple of 8 (low 3 tag bits == 0) for tag0/mask optimizations.
func xaAirOptLOpTag0P(opnd any, tag0M any) any {
	if (!pairp(opnd)) {
		return nil
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("imm-i")) {
			return (alMod(nth(1, opnd), 8) == 0)
		} else if alEq(tag, alSym("var")) {
			return alHas(tag0M, nth(1, opnd))
		} else {
			return nil
		}
	}
}

// Tail-recursive helper searching for an unsigned 64-bit power-of-two exponent in 1..63, or -1.
func xaAirOptU64Pow2ExpLoop(n any, p any, k any) any {
	if (k > 63) {
		return -1
	} else if (n == p) {
		return k
	} else if (n < p) {
		return -1
	} else {
		return xaAirOptU64Pow2ExpLoop(n, (p * 2), alWrap((k + 1)))
	}
}

// Returns the base-2 exponent for powers of two in 2..2^63, or -1; used by constant div/rem strength reduction.
func xaAirOptU64Pow2Exp(n any) any {
	if ((!numberp(n)) || f64p(n) || (n < 2)) {
		return -1
	} else {
		return xaAirOptU64Pow2ExpLoop(n, 2, 1)
	}
}

// Computes (ceil(log2(d)) . 2^ceil(log2(d))) for Granlund-Montgomery unsigned division magic synthesis.
func xaAirOptCeilLog2Pair(d any, p any, k any) any {
	if (d < p) {
		return alCons(k, p)
	} else {
		return xaAirOptCeilLog2Pair(d, (p * 2), alWrap((k + 1)))
	}
}

// Reinterprets a signed 64-bit integer as its unsigned [0, 2^64-1] value for udiv/urem constant folding.
func xaAirOptU64Wrap(n any) any {
	if (n < 0) {
		return (n + alBigInt("18446744073709551616"))
	} else {
		return n
	}
}

// Wraps an unsigned 64-bit value [0, 2^64-1] back into signed two's-complement 64-bit range.
func xaAirOptI64Wrap(n any) any {
	if (n >= alBigInt("9223372036854775808")) {
		return (n - alBigInt("18446744073709551616"))
	} else {
		return n
	}
}

// Allocates a fresh suffixed SSA or block name that does not collide with existing keys in valtbl.
func xaAirOptFreshVar(pfx any, id any, valtbl any) any {
	cand := alCat(pfx, alStr(id))
	if ((!(valtbl == nil)) && alHas(valtbl, cand)) {
		return xaAirOptFreshVar(pfx, alWrap((id + 1)), valtbl)
	} else {
		return alCons(cand, alWrap((id + 1)))
	}
}

// Classifies an AIR-L val operand as statically 'k-nil or 'k-non-nil to detect boolean l.select patterns.
func xaAirOptValKind(opnd any, defM any) any {
	if (!pairp(opnd)) {
		return nil
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("imm-nil")) {
			return alSym("k-nil")
		} else if (alEq(tag, alSym("imm-t")) ||
			alEq(tag, alSym("imm-sym")) ||
			alEq(tag, alSym("imm-i")) ||
			alEq(tag, alSym("imm-f")) ||
			alEq(tag, alSym("imm-str")) ||
			alEq(tag, alSym("imm-data"))) {
			return alSym("k-non-nil")
		} else if alEq(tag, alSym("var")) {
			d := alGet(defM, nth(1, opnd))
			if (d == nil) {
				return nil
			} else if alEq(alHead(d), alSym("const-nil")) {
				return alSym("k-nil")
			} else if (alEq(alHead(d), alSym("const-fix")) ||
				alEq(alHead(d), alSym("const-non-nil")) ||
				alEq(alHead(d), alSym("fix-word"))) {
				return alSym("k-non-nil")
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Matches (l.eq v 7) or (l.ne v 7) (either argument order) representing a runtime nil-tag test.
func xaAirOptMatchEq7Var(opstr any, args any) any {
	if ((alEqual(opstr, "l.eq") || alEqual(opstr, "l.ne")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil)) {
		a0 := nth(0, args)
		a1 := nth(1, args)
		if (alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
			(xaAirVOpArg1(a1) == 7)) {
			return xaAirVOpArg1(a0)
		} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
			alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
			(xaAirVOpArg1(a0) == 7)) {
			return xaAirVOpArg1(a1)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Resolves an AIR-L i64 operand to a known integer constant from 'imm-i or the propagated ci64-m map.
func xaAirOptLOpConstI64(opnd any, ci64M any) any {
	if (!pairp(opnd)) {
		return nil
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("imm-i")) {
			return alCons(true, nth(1, opnd))
		} else if alEq(tag, alSym("var")) {
			return xaSbGet(nth(1, opnd), ci64M)
		} else {
			return nil
		}
	}
}

// Constant-folds AIR-L binary i64 arithmetic/bitwise/shift ops (61-bit fast path + full 64-bit bitwise/shift).
func xaAirOptLEvalBin(opstr any, a any, b any) any {
	if (!(alTruthy(xaAirLFixnumFits(a)) && alTruthy(xaAirLFixnumFits(b)))) {
		return xaAirOptLEvalBin64(opstr, a, b)
	} else if alEqual(opstr, "l.add") {
		r := (a + b)
		return alCons(true, func() any { if alTruthy(xaAirLFixnumFits(r)) { return r }; return xaAirOptKbWrap(r) }())
	} else if alEqual(opstr, "l.sub") {
		r := (a - b)
		return alCons(true, func() any { if alTruthy(xaAirLFixnumFits(r)) { return r }; return xaAirOptKbWrap(r) }())
	} else if alEqual(opstr, "l.mul") {
		r := (a * b)
		return alCons(true, func() any { if alTruthy(xaAirLFixnumFits(r)) { return r }; return xaAirOptKbWrap(r) }())
	} else if alEqual(opstr, "l.and") {
		return alCons(true, (a & b))
	} else if alEqual(opstr, "l.or") {
		return alCons(true, (a | b))
	} else if alEqual(opstr, "l.xor") {
		return alCons(true, (a ^ b))
	} else if alEqual(opstr, "l.sar") {
		return alCons(true, alShr(a, (b & 63)))
	} else if alEqual(opstr, "l.shr") {
		if (a >= 0) {
			return alCons(true, alShr(a, (b & 63)))
		} else {
			return xaAirOptLEvalBin64(opstr, a, b)
		}
	} else if alEqual(opstr, "l.shl") {
		s := (b & 63)
		if (s == 0) {
			return alCons(true, a)
		} else if (a == 0) {
			return alCons(true, 0)
		} else if (s > 60) {
			return xaAirOptLEvalBin64(opstr, a, b)
		} else {
			r := (a * xaAirOptPow2Val(s, 1))
			if alTruthy(xaAirLFixnumFits(r)) {
				return alCons(true, r)
			} else {
				return xaAirOptLEvalBin64(opstr, a, b)
			}
		}
	} else {
		return nil
	}
}

// Constant-folds signed and unsigned AIR-L integer comparisons (l.eq..l.uge) on two integer constants.
func xaAirOptLEvalCmp(opstr any, a any, b any) any {
	if alEqual(opstr, "l.eq") {
		return alCons(true, (a == b))
	} else if alEqual(opstr, "l.ne") {
		return alCons(true, (!(a == b)))
	} else if alEqual(opstr, "l.lt") {
		return alCons(true, (a < b))
	} else if alEqual(opstr, "l.le") {
		return alCons(true, (a <= b))
	} else if alEqual(opstr, "l.gt") {
		return alCons(true, (a > b))
	} else if alEqual(opstr, "l.ge") {
		return alCons(true, (a >= b))
	} else if alEqual(opstr, "l.ult") {
		return alCons(true, xaAirOptU64Lt(a, b))
	} else if alEqual(opstr, "l.ule") {
		return alCons(true, alOr((a == b), func() any { return xaAirOptU64Lt(a, b) }))
	} else if alEqual(opstr, "l.ugt") {
		return alCons(true, xaAirOptU64Lt(b, a))
	} else if alEqual(opstr, "l.uge") {
		return alCons(true, alOr((a == b), func() any { return xaAirOptU64Lt(b, a) }))
	} else {
		return nil
	}
}

// Returns the static boolean truth value for reflexive integer comparisons (x op x).
func xaAirOptLSameCmpTruth(opstr any) any {
	if (alEqual(opstr, "l.eq") ||
		alEqual(opstr, "l.le") ||
		alEqual(opstr, "l.ge") ||
		alEqual(opstr, "l.ule") ||
		alEqual(opstr, "l.uge")) {
		return alCons(true, true)
	} else if (alEqual(opstr, "l.ne") ||
		alEqual(opstr, "l.lt") ||
		alEqual(opstr, "l.gt") ||
		alEqual(opstr, "l.ult") ||
		alEqual(opstr, "l.ugt")) {
		return alCons(true, nil)
	} else {
		return nil
	}
}

// Materializes a folded AIR-L b1 constant as (l.eq 0 0) for true or (l.eq 0 1) for false.
func xaAirOptLB1FoldInst(dsts any, src any, attrs any, truthP any) any {
	rhs := func() any { if alTruthy(truthP) { return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}} }; return []any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}} }()
	return xaAirMkInst(dsts, "l.eq", rhs, nil, src, attrs)
}

// Recognizes values that have a fixnum fact or are made by l.fix.word, which masks off the tag bits.
func xaAirOptLValHasFixP(opnd any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(opnd)
		ent := xaAirVValEntry(vn, valtbl)
		if (ent == nil) {
			return nil
		} else if alTruthy(xaAirVHasFactP(nth(2, ent), "fix")) {
			return true
		} else {
			op0 := nth(5, ent)
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			return alOr(
				alEqual(op, "l.fix.word"),
				func() any {
					return alAnd(
						(alEqual(op, "h.refine") || alEqual(op, "h.check")),
						func() any {
							return xaAirVChainHasFactLoop(vn, "fix", valtbl, blocks, map[any]any{}, 0)
						},
					)
				},
			)
		}
	}
}

// Predicate matching the AIR-L binary i64 arithmetic, bitwise, and shift opcodes handled by strength reduction.
func xaAirOptLBinOpP(opstr any) any {
	if ((alLen(opstr) < 3) || (!(alAt(opstr, 0) == 108))) {
		return nil
	} else {
		c2 := alAt(opstr, 2)
		if (c2 == 97) {
			return (alEqual(opstr, "l.add") || alEqual(opstr, "l.and"))
		} else if (c2 == 109) {
			return alEqual(opstr, "l.mul")
		} else if (c2 == 111) {
			return alEqual(opstr, "l.or")
		} else if (c2 == 115) {
			return (alEqual(opstr, "l.sub") ||
				alEqual(opstr, "l.shl") ||
				alEqual(opstr, "l.sar") ||
				alEqual(opstr, "l.shr"))
		} else if (c2 == 120) {
			return alEqual(opstr, "l.xor")
		} else {
			return nil
		}
	}
}

// Predicate matching the ten signed and unsigned AIR-L integer comparison opcodes.
func xaAirOptLCmpOpP(opstr any) any {
	if ((alLen(opstr) < 3) || (!(alAt(opstr, 0) == 108))) {
		return nil
	} else {
		c2 := alAt(opstr, 2)
		if (c2 == 101) {
			return alEqual(opstr, "l.eq")
		} else if (c2 == 103) {
			return (alEqual(opstr, "l.gt") || alEqual(opstr, "l.ge"))
		} else if (c2 == 108) {
			return (alEqual(opstr, "l.lt") || alEqual(opstr, "l.le"))
		} else if (c2 == 110) {
			return alEqual(opstr, "l.ne")
		} else if (c2 == 117) {
			return (alEqual(opstr, "l.ult") ||
				alEqual(opstr, "l.ule") ||
				alEqual(opstr, "l.ugt") ||
				alEqual(opstr, "l.uge"))
		} else {
			return nil
		}
	}
}

// Identify comparison results that the native backends already materialize as full-width 0 or 1.
func xaAirOptLCmpResultP(op any, valtbl any) any {
	return alAnd(
		alEq(xaAirVOpTag(op), alSym("var")),
		func() any {
			return func() any {
				defOp := alStr(nth(5, xaAirVValEntry(xaAirVOpArg1(op), valtbl)))
				return alOr(xaAirOptLCmpOpP(defOp), func() any { return alEqual(defOp, "l.fcmp") })
			}()
		},
	)
}

// Bypass an SSA count mask at the shift use. AIR reduces every shift count modulo 64,
// including shifts of narrow integers. Normal DCE handles an otherwise unused mask.
func xaAirOptLUnmaskShiftCount(op any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return op
	} else {
		ent := xaAirVValEntry(xaAirVOpArg1(op), valtbl)
		if (!(alEqual(alStr(nth(5, ent)), "l.and"))) {
			return op
		} else {
			blk := xaAirVBlkAt(blocks, nth(3, ent))
			ins := xaAirVInstAt(xaAirBlkInsts(blk), nth(4, ent))
			args := xaAirInstArgs(ins)
			a := nth(0, args)
			b := nth(1, args)
			if alEqual(a, []any{alSym("imm-i"), 63}) {
				return b
			} else if alEqual(b, []any{alSym("imm-i"), 63}) {
				return a
			} else {
				return op
			}
		}
	}
}

// Remove a nearby block from the remaining layout, rebuilding only the short prefix scanned.
func xaAirOptRemoveNearbyBlock(ord any, bid any, budget any, prefix any) any {
	if ((ord == nil) || (budget == 0)) {
		return nil
	} else if (alHead(ord) == bid) {
		return alCons(true, xaRevPrepend(prefix, alTail(ord)))
	} else {
		return xaAirOptRemoveNearbyBlock(alTail(ord), bid, alWrap((budget - 1)), alCons(alHead(ord), prefix))
	}
}

// Recognize a hot single-block loop whose body can fall through to the condition.
// Leave the exit immediately after the condition so the only loop branch is the backedge.
func xaAirOptLoopLayoutBody(head any, ord any, blks any, bmap any) any {
	term := xaAirBlkTerm(head)
	args := xaAirTermArgs(term)
	take := nth(1, args)
	if (alEqual(alStr(xaAirTermOp(term)), "br") && (xaAirVOpArg2(take) == nil)) {
		bodyId := alGet(bmap, xaAirVOpArg1(take))
		exitId := alGet(bmap, xaAirVOpArg1(nth(2, args)))
		rest := func() any { if ((bodyId == nil) || (bodyId == 0)) { return nil }; return xaAirOptRemoveNearbyBlock(ord, bodyId, 8, nil) }()
		if (pairp(alTail(rest)) && alEqual(alHead(alTail(rest)), exitId)) {
			body := xaAirVBlkAt(blks, bodyId)
			attrs := xaAirBlkAttrs(body)
			back := xaAirBlkTerm(body)
			if ((xaAirBlkParams(body) == nil) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "cold")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "handler")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "loop-header")))) &&
				alEqual(alStr(xaAirTermOp(back)), "jump") &&
				alEqual(xaAirVOpArg1(alHead(xaAirTermArgs(back))), xaAirBlkName(head))) {
				return alCons(bodyId, alTail(rest))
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

// Rotate native block layout while leaving every CFG edge and its copies in place.
// Record new loop-body alignment in the returned map for the x86-64 emitter.
func xaAirOptLoopLayout(ord any, blks any, bmap any, acc any, alignM any) any {
	if (ord == nil) {
		return alCons(reverse(acc), alignM)
	} else {
		bid := alHead(ord)
		blk := xaAirVBlkAt(blks, bid)
		attrs := xaAirBlkAttrs(blk)
		rot := func() any {
			if ((bid > 0) &&
				pairp(attrs) &&
				alTruthy(xaAirVHasAttrP(attrs, "loop-header")) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "cold")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "handler"))))) {
				return xaAirOptLoopLayoutBody(blk, alTail(ord), blks, bmap)
			} else {
				return nil
			}
		}()
		if (rot == nil) {
			return xaAirOptLoopLayout(alTail(ord), blks, bmap, alCons(bid, acc), alignM)
		} else {
			m := func() any { if (alignM == nil) { return map[any]any{} }; return alignM }()
			return xaAirOptLoopLayout(
				alTail(rot),
				blks,
				bmap,
				alCons(bid, alCons(alHead(rot), acc)),
				alPut(alPut(m, bid, alSym("head")), alHead(rot), alSym("body")),
			)
		}
	}
}

// Checks whether a single fact ("fix" or fixnum-bounded range) proves an i64 value fits in signed 61 bits.
func xaAirOptLFactFit61P(f any) any {
	if alEqual(f, "fix") {
		return true
	} else if (pairp(f) && alEqual(alHead(f), "range") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
		return alAnd(xaAirLFixnumFits(nth(1, f)), func() any { return xaAirLFixnumFits(nth(2, f)) })
	} else {
		return nil
	}
}

// Checks whether any fact in a list proves an i64 value fits in signed 61 bits.
func xaAirOptLFactsFit61P(flist any) any {
	if (flist == nil) {
		return nil
	} else if alTruthy(xaAirOptLFactFit61P(alHead(flist))) {
		return true
	} else {
		return xaAirOptLFactsFit61P(alTail(flist))
	}
}

// Tests whether an i64 operand is provably signed 61-bit so (l.sar (l.shl x 3) 3) can safely fold to x.
func xaAirOptLOpFit61P(opnd any, fit61M any, valtbl any) any {
	if (!pairp(opnd)) {
		return nil
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("imm-i")) {
			return xaAirLFixnumFits(nth(1, opnd))
		} else if alEq(tag, alSym("var")) {
			vn := nth(1, opnd)
			return alOr(alHas(fit61M, vn), func() any { return xaAirOptLFactsFit61P(xaAirVValFacts(vn, valtbl)) })
		} else {
			return nil
		}
	}
}

// Identifies instructions that may mutate heap memory or trigger GC/calls, invalidating intra-block f64 forwarding.
func xaAirOptLSrKillsMemP(ins any) any {
	op := xaAirInstOp(ins)
	opstr := alStr(op)
	info := xaAirOpInfo(op)
	if (info == nil) {
		return true
	} else {
		eff := xaAirOptInstEffWithInfo(ins, info)
		return alOr(
			xaAirVAnyCallOpP(opstr),
			func() any {
				return (alEqual(opstr, "h.mv.call") ||
					alEqual(opstr, "l.alloc.fill") ||
					alEqual(opstr, "l.store") ||
					alEqual(opstr, "l.storex") ||
					alEqual(opstr, "l.store.wb") ||
					alEqual(opstr, "l.store.rel") ||
					alEqual(opstr, "l.store.sc") ||
					alEqual(opstr, "l.memcpy") ||
					alEqual(opstr, "l.memset") ||
					alEqual(opstr, "l.tc.store") ||
					alEqual(opstr, "v.store") ||
					alEqual(opstr, "l.cas") ||
					alEqual(opstr, "l.xchg") ||
					alEqual(opstr, "l.xadd") ||
					alEqual(opstr, "l.sys") ||
					alEqual(opstr, "h.arena.enter") ||
					alEqual(opstr, "h.arena.exit") ||
					alEqual(opstr, "h.catch.enter") ||
					alEqual(opstr, "h.catch.exit") ||
					((!(alEqual(opstr, "l.alloc"))) && (!((eff & 130) == 0))))
			},
		)
	}
}

// Matches (l.val.bits (l.tag p k)) via def-m and returns tag k so (l.and ... 7) folds to a constant.
func xaAirOptLMatchTagValbits(xOp any, defM any) any {
	if (!(alEq(xaAirVOpTag(xOp), alSym("var")))) {
		return nil
	} else {
		dx := alGet(defM, xaAirVOpArg1(xOp))
		if ((!(dx == nil)) &&
			alEq(alHead(dx), alSym("val-bits")) &&
			alEq(xaAirVOpTag(nth(1, dx)), alSym("var"))) {
			dv := alGet(defM, xaAirVOpArg1(nth(1, dx)))
			if ((!(dv == nil)) && alEq(alHead(dv), alSym("tag"))) {
				return alCons(true, nth(2, dv))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Matches chained wrapping i64 l.add/l.sub with constants via def-m, returning (base-op combined-imm) when signed 32-bit.
func xaAirOptLMatchAddImm(opstr any, a0 any, a1 any, ca any, cb any, defM any) any {
	if ((alEqual(opstr, "l.add") || alEqual(opstr, "l.sub")) &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		(!(cb == nil)) &&
		numberp(alTail(cb)) &&
		(!f64p(alTail(cb)))) {
		da := alGet(defM, xaAirVOpArg1(a0))
		if ((!(da == nil)) && alEq(alHead(da), alSym("add-imm"))) {
			d1 := nth(2, da)
			k2 := alTail(cb)
			comb := func() any { if alEqual(opstr, "l.add") { return (d1 + k2) }; return (d1 - k2) }()
			if ((comb >= -2147483648) && (comb <= 2147483647)) {
				return []any{nth(1, da), comb}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.add") &&
		alEq(xaAirVOpTag(a1), alSym("var")) &&
		(!(ca == nil)) &&
		numberp(alTail(ca)) &&
		(!f64p(alTail(ca)))) {
		db := alGet(defM, xaAirVOpArg1(a1))
		if ((!(db == nil)) && alEq(alHead(db), alSym("add-imm"))) {
			comb := (nth(2, db) + alTail(ca))
			if ((comb >= -2147483648) && (comb <= 2147483647)) {
				return []any{nth(1, db), comb}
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

// Matches an f64 l.load against a tracked f64 store to a fresh l.alloc (directly or via l.tag) for box forwarding.
func xaAirOptLMatchF64Load(args any, valtbl any, defM any, fstoreM any) any {
	mops := xaAirVMemOperands(args)
	mty := nth(0, mops)
	baseOp := nth(1, mops)
	offOp := nth(2, mops)
	if (((mty == nil) || alEqual(alStr(mty), "f64")) &&
		alEq(xaAirVOpTag(baseOp), alSym("var")) &&
		alEq(xaAirVOpTag(offOp), alSym("imm-i"))) {
		bname := xaAirVOpArg1(baseOp)
		loff := xaAirVOpArg1(offOp)
		dh := alGet(fstoreM, bname)
		if ((!(dh == nil)) && (loff == alHead(dh))) {
			return alTail(dh)
		} else {
			dv := alGet(defM, bname)
			if ((!(dv == nil)) &&
				alEq(alHead(dv), alSym("tag")) &&
				alEq(xaAirVOpTag(nth(1, dv)), alSym("var"))) {
				th := alGet(fstoreM, xaAirVOpArg1(nth(1, dv)))
				if ((!(th == nil)) && ((loff + nth(2, dv)) == alHead(th))) {
					return alTail(th)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Tracks a single-entry f64 store to a freshly allocated l.alloc base at a constant offset for load forwarding.
func xaAirOptLUpdateFstore(args any, valtbl any, allocM any) any {
	if (allocM == nil) {
		return nil
	} else {
		mops := xaAirVMemOperands(args)
		mty := nth(0, mops)
		baseOp := nth(1, mops)
		offOp := nth(2, mops)
		valOp := nth(3, mops)
		if (((mty == nil) || alEqual(alStr(mty), "f64")) &&
			(!(valOp == nil)) &&
			alEqual(alStr(xaAirVOpType(valOp, valtbl)), "f64") &&
			alEq(xaAirVOpTag(baseOp), alSym("var")) &&
			alEq(xaAirVOpTag(offOp), alSym("imm-i")) &&
			alHas(allocM, xaAirVOpArg1(baseOp))) {
			return alPut(map[any]any{}, xaAirVOpArg1(baseOp), alCons(xaAirVOpArg1(offOp), valOp))
		} else {
			return nil
		}
	}
}

// Records a type-safe copy/immediate replacement in subst and propagates tag0, ci64, def, and fit61 metadata.
func xaAirOptLCopyToOp(d0 any, repOp any, d0ty any, valtbl any, tag0M any, ci64M any, defM any, fit61M any, subst any) any {
	isVar := alEq(xaAirVOpTag(repOp), alSym("var"))
	sameTy := alAnd(isVar, func() any { return alEqual(alStr(xaAirVOpType(repOp, valtbl)), d0ty) })
	isI64Imm := (alEqual(d0ty, "i64") && alEq(xaAirVOpTag(repOp), alSym("imm-i")))
	isF64Imm := (alEqual(d0ty, "f64") && alEq(xaAirVOpTag(repOp), alSym("imm-f")))
	canSubst := alOr(sameTy, func() any { return alOr(isI64Imm, func() any { return isF64Imm }) })
	nsubst := func() any { if alTruthy(canSubst) { return alPut(subst, d0, repOp) }; return subst }()
	ntag0 := func() any { if (alEqual(d0ty, "i64") && alTruthy(xaAirOptLOpTag0P(repOp, tag0M))) { return alPut(tag0M, d0, true) }; return tag0M }()
	rc := xaAirOptLOpConstI64(repOp, ci64M)
	nci64 := func() any { if (alEqual(d0ty, "i64") && (!(rc == nil))) { return alPut(ci64M, d0, alTail(rc)) }; return ci64M }()
	ndef := func() any {
		if alTruthy(isVar) {
			d := alGet(defM, xaAirVOpArg1(repOp))
			if (d == nil) {
				return defM
			} else {
				return alPut(defM, d0, d)
			}
		} else {
			return defM
		}
	}()
	nfit := func() any { if (alEqual(d0ty, "i64") && alTruthy(xaAirOptLOpFit61P(repOp, fit61M, valtbl))) { return alPut(fit61M, d0, true) }; return fit61M }()
	return []any{nsubst, ntag0, nci64, ndef, nfit}
}

// Strength-reduces unsigned l.udiv/l.urem by constant d>1 into shift/mask (pow2) or Granlund-Montgomery
// l.umulh multiply-shift sequences (with a - q*d subtraction for remainder).
func xaAirOptLEmitUdivremSr(isRem any, dsts any, a0 any, d any, facts any, src any, attrs any, valtbl any, tmpId any, acc any) any {
	p2k := xaAirOptU64Pow2Exp(d)
	if (p2k >= 1) {
		nins := func() any { if alTruthy(isRem) { return xaAirMkInst(dsts, "l.and", []any{a0, []any{alSym("imm-i"), (d - 1)}}, facts, src, attrs) }; return xaAirMkInst(dsts, "l.shr", []any{a0, []any{alSym("imm-i"), p2k}}, facts, src, attrs) }()
		return alCons(alCons(nins, acc), tmpId)
	} else {
		lp := xaAirOptCeilLog2Pair(d, 2, 1)
		l := alHead(lp)
		pL := alTail(lp)
		s := alWrap((l - 1))
		pS := alDiv(pL, 2)
		w64 := alBigInt("18446744073709551616")
		p64s := (w64 * pS)
		r2 := (d - alMod(p64s, d))
		nworst := ((w64 - 1) - alMod(w64, d))
		use2op := ((nworst * r2) < p64s)
		qr := func() any { if alTruthy(isRem) { return xaAirOptFreshVar("_sr_q_", tmpId, valtbl) }; return alCons(nil, tmpId) }()
		qv := alHead(qr)
		id1 := alTail(qr)
		qDsts := func() any { if alTruthy(isRem) { return []any{[]any{qv, "i64"}} }; return dsts }()
		qFacts := func() any { if alTruthy(isRem) { return nil }; return facts }()
		qAttrs := func() any { if alTruthy(isRem) { return nil }; return attrs }()
		qres := func() any {
			if alTruthy(use2op) {
				m2 := (alDiv(p64s, d) + 1)
				tr1 := xaAirOptFreshVar("_sr_t_", id1, valtbl)
				t1 := alHead(tr1)
				id2 := alTail(tr1)
				i1 := xaAirMkInst(
					[]any{[]any{t1, "i64"}},
					"l.umulh",
					[]any{a0, []any{alSym("imm-i"), m2}},
					nil,
					src,
					nil,
				)
				i2 := xaAirMkInst(
					qDsts,
					"l.shr",
					[]any{[]any{alSym("var"), t1}, []any{alSym("imm-i"), s}},
					qFacts,
					src,
					qAttrs,
				)
				return alCons(alCons(i2, alCons(i1, acc)), id2)
			} else {
				m1 := (alDiv((w64 * (pL - d)), d) + 1)
				tr1 := xaAirOptFreshVar("_sr_t_", id1, valtbl)
				t1 := alHead(tr1)
				tr2 := xaAirOptFreshVar("_sr_t_", alTail(tr1), valtbl)
				t2 := alHead(tr2)
				tr3 := xaAirOptFreshVar("_sr_t_", alTail(tr2), valtbl)
				t3 := alHead(tr3)
				tr4 := xaAirOptFreshVar("_sr_t_", alTail(tr3), valtbl)
				t4 := alHead(tr4)
				id2 := alTail(tr4)
				i1 := xaAirMkInst(
					[]any{[]any{t1, "i64"}},
					"l.umulh",
					[]any{a0, []any{alSym("imm-i"), m1}},
					nil,
					src,
					nil,
				)
				i2 := xaAirMkInst([]any{[]any{t2, "i64"}}, "l.sub", []any{a0, []any{alSym("var"), t1}}, nil, src, nil)
				i3 := xaAirMkInst(
					[]any{[]any{t3, "i64"}},
					"l.shr",
					[]any{[]any{alSym("var"), t2}, []any{alSym("imm-i"), 1}},
					nil,
					src,
					nil,
				)
				i4 := xaAirMkInst(
					[]any{[]any{t4, "i64"}},
					"l.add",
					[]any{[]any{alSym("var"), t1}, []any{alSym("var"), t3}},
					nil,
					src,
					nil,
				)
				i5 := xaAirMkInst(
					qDsts,
					"l.shr",
					[]any{[]any{alSym("var"), t4}, []any{alSym("imm-i"), s}},
					qFacts,
					src,
					qAttrs,
				)
				return alCons(alCons(i5, alCons(i4, alCons(i3, alCons(i2, alCons(i1, acc))))), id2)
			}
		}()
		if (!alTruthy(isRem)) {
			return qres
		} else {
			qdr := xaAirOptFreshVar("_sr_qd_", alTail(qres), valtbl)
			qd := alHead(qdr)
			ir1 := xaAirMkInst(
				[]any{[]any{qd, "i64"}},
				"l.mul",
				[]any{[]any{alSym("var"), qv}, []any{alSym("imm-i"), d}},
				nil,
				src,
				nil,
			)
			ir2 := xaAirMkInst(dsts, "l.sub", []any{a0, []any{alSym("var"), qd}}, facts, src, attrs)
			return alCons(alCons(ir2, alCons(ir1, alHead(qres))), alTail(qdr))
		}
	}
}

// Searches for the minimal shift and magic multiplier (s . m) for signed 64-bit division by constant d.
func xaAirOptSdivMagicLoop(d any, anc any, p any, p2 any) any {
	r := alMod(p2, d)
	e := (d - r)
	if ((p >= 127) || ((e * anc) < p2)) {
		return alCons(alWrap((p - 64)), alDiv((p2 + e), d))
	} else {
		return xaAirOptSdivMagicLoop(d, anc, alWrap((p + 1)), (p2 * 2))
	}
}

// Computes Hacker's Delight signed 64-bit division magic parameters for a positive constant divisor.
func xaAirOptSdivMagic(d any) any {
	h := alBigInt("9223372036854775808")
	anc := ((h - 1) - alMod(h, d))
	return xaAirOptSdivMagicLoop(d, anc, 64, alBigInt("18446744073709551616"))
}

// Truncate-toward-zero signed integer division matching x86-64 idiv semantics for l.sdiv constant folding.
func xaAirOptTruncSdiv(a any, d any) any {
	if (a >= 0) {
		return alDiv(a, d)
	} else {
		return (0 - alDiv((0 - a), d))
	}
}

// Truncate-toward-zero signed remainder matching x86-64 idiv semantics for l.srem constant folding.
func xaAirOptTruncSrem(a any, d any) any {
	if (a >= 0) {
		return alMod(a, d)
	} else {
		return (0 - alMod((0 - a), d))
	}
}

// Strength-reduces signed l.sdiv/l.srem by constant d>1 into sign-biased shifts (pow2) or l.mulh plus
// sign-correction sequences (with a - q*d subtraction for remainder).
func xaAirOptLEmitSdivremSr(isRem any, dsts any, a0 any, d any, facts any, src any, attrs any, valtbl any, tmpId any, acc any) any {
	p2k := xaAirOptU64Pow2Exp(d)
	qr := func() any { if alTruthy(isRem) { return xaAirOptFreshVar("_sr_sq_", tmpId, valtbl) }; return alCons(nil, tmpId) }()
	qv := alHead(qr)
	id1 := alTail(qr)
	qDsts := func() any { if alTruthy(isRem) { return []any{[]any{qv, "i64"}} }; return dsts }()
	qFacts := func() any { if alTruthy(isRem) { return nil }; return facts }()
	qAttrs := func() any { if alTruthy(isRem) { return nil }; return attrs }()
	if (p2k >= 1) {
		qres := func() any {
			if (p2k == 1) {
				tr1 := xaAirOptFreshVar("_sr_st_", id1, valtbl)
				t1 := alHead(tr1)
				tr2 := xaAirOptFreshVar("_sr_st_", alTail(tr1), valtbl)
				t2 := alHead(tr2)
				id2 := alTail(tr2)
				i1 := xaAirMkInst(
					[]any{[]any{t1, "i64"}},
					"l.shr",
					[]any{a0, []any{alSym("imm-i"), 63}},
					nil,
					src,
					nil,
				)
				i2 := xaAirMkInst([]any{[]any{t2, "i64"}}, "l.add", []any{a0, []any{alSym("var"), t1}}, nil, src, nil)
				i3 := xaAirMkInst(
					qDsts,
					"l.sar",
					[]any{[]any{alSym("var"), t2}, []any{alSym("imm-i"), 1}},
					qFacts,
					src,
					qAttrs,
				)
				return alCons(alCons(i3, alCons(i2, alCons(i1, acc))), id2)
			} else {
				tr1 := xaAirOptFreshVar("_sr_st_", id1, valtbl)
				t1 := alHead(tr1)
				tr2 := xaAirOptFreshVar("_sr_st_", alTail(tr1), valtbl)
				t2 := alHead(tr2)
				tr3 := xaAirOptFreshVar("_sr_st_", alTail(tr2), valtbl)
				t3 := alHead(tr3)
				id2 := alTail(tr3)
				i1 := xaAirMkInst(
					[]any{[]any{t1, "i64"}},
					"l.sar",
					[]any{a0, []any{alSym("imm-i"), 63}},
					nil,
					src,
					nil,
				)
				i2 := xaAirMkInst(
					[]any{[]any{t2, "i64"}},
					"l.shr",
					[]any{[]any{alSym("var"), t1}, []any{alSym("imm-i"), alWrap((64 - p2k))}},
					nil,
					src,
					nil,
				)
				i3 := xaAirMkInst([]any{[]any{t3, "i64"}}, "l.add", []any{a0, []any{alSym("var"), t2}}, nil, src, nil)
				i4 := xaAirMkInst(
					qDsts,
					"l.sar",
					[]any{[]any{alSym("var"), t3}, []any{alSym("imm-i"), p2k}},
					qFacts,
					src,
					qAttrs,
				)
				return alCons(alCons(i4, alCons(i3, alCons(i2, alCons(i1, acc)))), id2)
			}
		}()
		if (!alTruthy(isRem)) {
			return qres
		} else {
			qdr := xaAirOptFreshVar("_sr_sqd_", alTail(qres), valtbl)
			qd := alHead(qdr)
			ir1 := xaAirMkInst(
				[]any{[]any{qd, "i64"}},
				"l.shl",
				[]any{[]any{alSym("var"), qv}, []any{alSym("imm-i"), p2k}},
				nil,
				src,
				nil,
			)
			ir2 := xaAirMkInst(dsts, "l.sub", []any{a0, []any{alSym("var"), qd}}, facts, src, attrs)
			return alCons(alCons(ir2, alCons(ir1, alHead(qres))), alTail(qdr))
		}
	} else {
		mg := xaAirOptSdivMagic(d)
		s := alHead(mg)
		ms := xaAirOptI64Wrap(alTail(mg))
		tr0 := xaAirOptFreshVar("_sr_sm_", id1, valtbl)
		t0 := alHead(tr0)
		id2 := alTail(tr0)
		i0 := xaAirMkInst(
			[]any{[]any{t0, "i64"}},
			"l.mulh",
			[]any{a0, []any{alSym("imm-i"), ms}},
			nil,
			src,
			nil,
		)
		acc0 := alCons(i0, acc)
		fixPair := func() any {
			if (ms < 0) {
				tr1 := xaAirOptFreshVar("_sr_sm_", id2, valtbl)
				t1 := alHead(tr1)
				ia := xaAirMkInst([]any{[]any{t1, "i64"}}, "l.add", []any{[]any{alSym("var"), t0}, a0}, nil, src, nil)
				return []any{t1, alCons(ia, acc0), alTail(tr1)}
			} else {
				return []any{t0, acc0, id2}
			}
		}()
		v1 := nth(0, fixPair)
		acc1 := nth(1, fixPair)
		id3 := nth(2, fixPair)
		shPair := func() any {
			if (s > 0) {
				tr2 := xaAirOptFreshVar("_sr_sm_", id3, valtbl)
				t2 := alHead(tr2)
				ish := xaAirMkInst(
					[]any{[]any{t2, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), v1}, []any{alSym("imm-i"), s}},
					nil,
					src,
					nil,
				)
				return []any{t2, alCons(ish, acc1), alTail(tr2)}
			} else {
				return []any{v1, acc1, id3}
			}
		}()
		v2 := nth(0, shPair)
		acc2 := nth(1, shPair)
		id4 := nth(2, shPair)
		trs := xaAirOptFreshVar("_sr_ss_", id4, valtbl)
		ts := alHead(trs)
		id5 := alTail(trs)
		isgn := xaAirMkInst(
			[]any{[]any{ts, "i64"}},
			"l.shr",
			[]any{a0, []any{alSym("imm-i"), 63}},
			nil,
			src,
			nil,
		)
		iq := xaAirMkInst(
			qDsts,
			"l.add",
			[]any{[]any{alSym("var"), v2}, []any{alSym("var"), ts}},
			qFacts,
			src,
			qAttrs,
		)
		qres := alCons(alCons(iq, alCons(isgn, acc2)), id5)
		if (!alTruthy(isRem)) {
			return qres
		} else {
			qdr := xaAirOptFreshVar("_sr_sqd_", alTail(qres), valtbl)
			qd := alHead(qdr)
			ir1 := xaAirMkInst(
				[]any{[]any{qd, "i64"}},
				"l.mul",
				[]any{[]any{alSym("var"), qv}, []any{alSym("imm-i"), d}},
				nil,
				src,
				nil,
			)
			ir2 := xaAirMkInst(dsts, "l.sub", []any{a0, []any{alSym("var"), qd}}, facts, src, attrs)
			return alCons(alCons(ir2, alCons(ir1, alHead(qres))), alTail(qdr))
		}
	}
}

// Finds the b1 underlying an i64 zero-extension tested against a bit constant.
func xaAirOptLMatchZextB1(op any, a any, b any, ca any, cb any, defM any) any {
	if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) {
		rhsConst := ((!(cb == nil)) && alEq(xaAirVOpTag(a), alSym("var")))
		lhsConst := ((!(ca == nil)) && alEq(xaAirVOpTag(b), alSym("var")))
		d := func() any {
			if alTruthy(rhsConst) {
				return alGet(defM, xaAirVOpArg1(a))
			} else if alTruthy(lhsConst) {
				return alGet(defM, xaAirVOpArg1(b))
			} else {
				return nil
			}
		}()
		k := func() any { if alTruthy(rhsConst) { return cb }; return ca }()
		if (pairp(d) &&
			alEq(alHead(d), alSym("zext-b1")) &&
			(!(k == nil)) &&
			((alTail(k) == 0) || (alTail(k) == 1))) {
			return alCons(nth(1, d), alEq(alEqual(op, "l.eq"), (alTail(k) == 1)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Appends an instruction into the lazy-copied block accumulator, materializing the prefix only on first edit.
func xaAirOptLSrAcc(insts any, i any, ins any, acc any, chg any, newChg any) any {
	if alTruthy(chg) {
		return alCons(ins, acc)
	} else if alTruthy(newChg) {
		return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
	} else {
		return nil
	}
}

// Intra-block AIR-L strength reduction and simplification: constant folding, algebraic identities, tag0/fit61
// tracking, val.bits/fix.word and sar/shl round-trips, add/sub reassociation, f64 box forwarding, and div/rem lowering.
func xaAirOptLSrInsts(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext any, tmpId any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			nth(0, ext),
			tmpId,
			chg,
			((!(nth(1, ext) == nil)) && alHas(nth(1, ext), "__hcase__")),
		}
	} else {
		orig := alVecRef(insts, i)
		ins := func() any { if (alLen(subst) == 0) { return orig }; return xaAirOptSubstInst(orig, subst) }()
		subChg := (!(alEq(ins, orig)))
		dsts := xaAirInstDsts(ins)
		iop := xaAirInstOp(ins)
		iargs := xaAirInstArgs(ins)
		ifacts := xaAirInstFacts(ins)
		isrc := xaAirInstSrc(ins)
		iattrs := xaAirInstAttrs(ins)
		d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		fit61M := nth(0, ext)
		allocM := nth(1, ext)
		fstoreM := nth(2, ext)
		if (!stringp(d0)) {
			return xaAirOptLSrVoidInst(
				insts,
				i,
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				defM,
				subst,
				ext,
				tmpId,
				acc,
				chg,
				iop,
				iargs,
				ifacts,
				isrc,
				iattrs,
				ins,
				subChg,
				fit61M,
				allocM,
				fstoreM,
			)
		} else {
			op := iop
			opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
			olen := alLen(opstr)
			c0 := func() any { if (olen >= 3) { return alAt(opstr, 0) }; return 0 }()
			c2 := func() any { if (olen >= 3) { return alAt(opstr, 2) }; return 0 }()
			args0 := iargs
			count0 := func() any {
				if ((c0 == 108) &&
					(c2 == 115) &&
					(alEqual(opstr, "l.shl") || alEqual(opstr, "l.shr") || alEqual(opstr, "l.sar"))) {
					return nth(1, args0)
				} else {
					return nil
				}
			}()
			count1 := func() any { if (count0 == nil) { return nil }; return xaAirOptLUnmaskShiftCount(count0, valtbl, blocks) }()
			args := func() any { if alEq(count0, count1) { return args0 }; return []any{alHead(args0), xaAirOptSubstOp(count1, subst)} }()
			facts := ifacts
			attrs := iattrs
			subChg_2 := alOr(subChg, func() any { return (!(alEq(args, args0))) })
			ins_2 := func() any { if alEq(args, args0) { return ins }; return xaAirMkInst(dsts, op, args, facts, isrc, attrs) }()
			fstore1 := func() any { if ((!(fstoreM == nil)) && alTruthy(xaAirOptLSrKillsMemP(ins_2))) { return nil }; return fstoreM }()
			ext1 := func() any { if alEq(fstore1, fstoreM) { return ext }; return []any{fit61M, allocM, fstore1} }()
			accKeep := xaAirOptLSrAcc(insts, i, ins_2, acc, chg, subChg_2)
			nchgKeep := alOr(chg, func() any { return subChg_2 })
			if (c0 == 104) {
				return xaAirOptLSrHigh(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					op,
					opstr,
					c2,
					args,
					facts,
					isrc,
					attrs,
					ins_2,
					subChg_2,
					fit61M,
					allocM,
					fstore1,
				)
			} else if (!(c0 == 108)) {
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					accKeep,
					nchgKeep,
				)
			} else if ((c2 == 118) && alEqual(opstr, "l.val.bits") && pairp(args)) {
				return xaAirOptLSrValBits(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					args,
					facts,
					isrc,
					attrs,
					ins_2,
					fit61M,
					allocM,
					fstore1,
				)
			} else if ((c2 == 102) && alEqual(opstr, "l.fix.word") && pairp(args)) {
				return xaAirOptLSrFixWord(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					op,
					args,
					facts,
					isrc,
					attrs,
					ins_2,
					subChg_2,
					fit61M,
				)
			} else if ((c2 == 97) && alEqual(opstr, "l.alloc")) {
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					[]any{
						fit61M,
						alPut(func() any { if (allocM == nil) { return map[any]any{} }; return allocM }(), d0, true),
						fstore1,
					},
					tmpId,
					accKeep,
					nchgKeep,
				)
			} else if ((c2 == 116) &&
				alEqual(opstr, "l.tag") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
				ndef := alPut(defM, d0, []any{alSym("tag"), nth(0, args), xaAirVOpArg1(nth(1, args))})
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					ndef,
					subst,
					ext1,
					tmpId,
					accKeep,
					nchgKeep,
				)
			} else if ((c2 == 108) &&
				alEqual(opstr, "l.load") &&
				(!(fstore1 == nil)) &&
				alEqual(alStr(xaAirVDstType(alHead(dsts))), "f64") &&
				pairp(args)) {
				return xaAirOptLSrF64Load(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					args,
					ins_2,
					fit61M,
					fstore1,
				)
			} else if ((c2 == 108) &&
				alEqual(opstr, "l.load") &&
				alTruthy(xaAirVTypeIsP(xaAirVDstType(alHead(dsts)), "i64")) &&
				pairp(alTail(alTail(args))) &&
				alTruthy(xaAirOptLSrLenLoadFit61P(args, valtbl))) {
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					[]any{alPut(fit61M, d0, true), allocM, fstore1},
					tmpId,
					accKeep,
					nchgKeep,
				)
			} else if ((c2 == 108) && alEqual(opstr, "l.loadx") && pairp(args)) {
				lxf0 := xaAirOptLFoldLoadxInst(dsts, args, facts, isrc, attrs, ci64M)
				lxf := func() any { if (lxf0 == nil) { return xaWordLFoldLoadxAdd(dsts, args, facts, isrc, attrs, defM) }; return lxf0 }()
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					func() any { if (lxf == nil) { return accKeep }; return xaAirOptLSrAcc(insts, i, lxf, acc, chg, true) }(),
					alOr(nchgKeep, func() any { return (!(lxf == nil)) }),
				)
			} else if ((c2 == 117) &&
				alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				(alEqual(opstr, "l.udiv") || alEqual(opstr, "l.urem") || alEqual(opstr, "l.umulh")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEqual(alStr(xaAirVOpType(nth(0, args), valtbl)), "i64")) {
				return xaAirOptLSrUnsignedDivrem(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					opstr,
					args,
					facts,
					isrc,
					attrs,
					fit61M,
					allocM,
					fstore1,
				)
			} else if ((c2 == 115) &&
				alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				(alEqual(opstr, "l.sdiv") || alEqual(opstr, "l.srem")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEqual(alStr(xaAirVOpType(nth(0, args), valtbl)), "i64")) {
				return xaAirOptLSrSignedDivrem(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					opstr,
					args,
					facts,
					isrc,
					attrs,
					fit61M,
					allocM,
					fstore1,
				)
			} else if (alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xaAirOptLBinOpP(opstr))) {
				return xaAirOptLSrBinop(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					opstr,
					args,
					facts,
					isrc,
					attrs,
					ins_2,
					fit61M,
					allocM,
					fstore1,
				)
			} else if ((alEqual(opstr, "l.add.ovf") || alEqual(opstr, "l.sub.ovf") || alEqual(opstr, "l.mul.ovf")) &&
				pairp(args) &&
				pairp(alTail(args))) {
				return xaAirOptLSrOverflow(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					opstr,
					args,
					d0,
					dsts,
					ins_2,
					fit61M,
					allocM,
					fstore1,
				)
			} else if (pairp(args) && pairp(alTail(args)) && alTruthy(xaAirOptLCmpOpP(opstr))) {
				return xaAirOptLSrCompare(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					opstr,
					args,
					isrc,
					attrs,
					ins_2,
					fit61M,
				)
			} else if ((c2 == 115) &&
				alEqual(opstr, "l.select") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				pairp(alTail(alTail(args)))) {
				return xaAirOptLSrSelect(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					args,
					ins_2,
					fit61M,
					allocM,
					fstore1,
				)
			} else if ((c2 == 122) &&
				alEqual(opstr, "l.zext") &&
				alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				pairp(args)) {
				return xaAirOptLSrZext(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					acc,
					chg,
					accKeep,
					nchgKeep,
					d0,
					dsts,
					args,
					facts,
					isrc,
					attrs,
					fit61M,
					allocM,
					fstore1,
				)
			} else if ((c2 == 115) &&
				alEqual(opstr, "l.sext") &&
				alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				pairp(args)) {
				return xaAirOptLSrSext(
					insts,
					i,
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					accKeep,
					nchgKeep,
					d0,
					args,
					fit61M,
					allocM,
					fstore1,
				)
			} else if (alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				pairp(args) &&
				(alEqual(opstr, "l.ctz") || alEqual(opstr, "l.not"))) {
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					alPut(defM, d0, []any{
						func() any { if alEqual(opstr, "l.ctz") { return alSym("ctz") }; return alSym("not") }(),
						nth(0, args),
					}),
					subst,
					ext1,
					tmpId,
					accKeep,
					nchgKeep,
				)
			} else {
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					notB1M,
					defM,
					subst,
					ext1,
					tmpId,
					accKeep,
					nchgKeep,
				)
			}
		}
	}
}

// Records high-level constant definitions and marks blocks containing h.case.
// local
func xaAirOptLSrHigh(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, op any, opstr any, c2 any, args any, facts any, isrc any, attrs any, ins any, subChg any, fit61M any, allocM any, fstore1 any) any {
	if ((c2 == 99) && alEqual(opstr, "h.const") && pairp(args)) {
		a0 := nth(0, args)
		atag := xaAirVOpTag(a0)
		if (alEq(atag, alSym("imm-i")) && alTruthy(xaAirLFixnumFits(xaAirVOpArg1(a0)))) {
			nval := xaAirVOpArg1(a0)
			nfacts := xaAirOptFactsAdd(facts, "fix")
			fchg := (!(alEqual(nfacts, facts)))
			nins := func() any { if alTruthy(fchg) { return xaAirMkInst(dsts, op, args, nfacts, isrc, attrs) }; return ins }()
			ndef := alPut(defM, d0, []any{alSym("const-fix"), nval})
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				ndef,
				subst,
				ext1,
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, alOr(subChg, func() any { return fchg })),
				alOr(nchgKeep, func() any { return fchg }),
			)
		} else if alEq(atag, alSym("imm-nil")) {
			ndef := alPut(defM, d0, []any{alSym("const-nil")})
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				ndef,
				subst,
				ext1,
				tmpId,
				accKeep,
				nchgKeep,
			)
		} else if (alEq(atag, alSym("imm-t")) ||
			alEq(atag, alSym("imm-sym")) ||
			alEq(atag, alSym("imm-i")) ||
			alEq(atag, alSym("imm-f")) ||
			alEq(atag, alSym("imm-str")) ||
			alEq(atag, alSym("imm-data"))) {
			ndef := alPut(defM, d0, []any{alSym("const-non-nil")})
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				ndef,
				subst,
				ext1,
				tmpId,
				accKeep,
				nchgKeep,
			)
		} else {
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				defM,
				subst,
				ext1,
				tmpId,
				accKeep,
				nchgKeep,
			)
		}
	} else if ((c2 == 99) && alEqual(opstr, "h.case")) {
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			[]any{
				fit61M,
				alPut(func() any { if (allocM == nil) { return map[any]any{} }; return allocM }(), "__hcase__", true),
				fstore1,
			},
			tmpId,
			accKeep,
			nchgKeep,
		)
	} else {
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
		)
	}
}

// Folds fixnum and nil bit patterns and records facts for remaining l.val.bits.
// local
func xaAirOptLSrValBits(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, args any, facts any, isrc any, attrs any, ins any, fit61M any, allocM any, fstore1 any) any {
	a0 := nth(0, args)
	a0IsVar := alEq(xaAirVOpTag(a0), alSym("var"))
	d := func() any { if alTruthy(a0IsVar) { return alGet(defM, xaAirVOpArg1(a0)) }; return nil }()
	if ((!(d == nil)) && alEq(alHead(d), alSym("fix-word"))) {
		wOp := nth(1, d)
		hasT0Attr := alAnd(pairp(alTail(alTail(d))), func() any { return nth(2, d) })
		if (alTruthy(xaAirOptLOpTag0P(wOp, tag0M)) || alTruthy(hasT0Attr)) {
			cr := xaAirOptLCopyToOp(d0, wOp, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
			next := []any{nth(4, cr), allocM, fstore1}
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				nth(1, cr),
				nth(2, cr),
				cb1M,
				notB1M,
				nth(3, cr),
				nth(0, cr),
				next,
				tmpId,
				xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
				true,
			)
		} else {
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				alPut(tag0M, d0, true),
				ci64M,
				cb1M,
				notB1M,
				alPut(defM, d0, []any{alSym("val-bits"), a0}),
				subst,
				ext1,
				tmpId,
				accKeep,
				nchgKeep,
			)
		}
	} else if ((!(d == nil)) &&
		alEq(alHead(d), alSym("select-val")) &&
		(attrs == nil) &&
		(!(xaAirOptLFixwordTag0(nth(2, d), defM, tag0M) == nil)) &&
		(!(xaAirOptLFixwordTag0(nth(3, d), defM, tag0M) == nil))) {
		cOp := nth(1, d)
		wa := xaAirOptLFixwordTag0(nth(2, d), defM, tag0M)
		wb := xaAirOptLFixwordTag0(nth(3, d), defM, tag0M)
		nins := xaAirMkInst(dsts, "l.select", []any{cOp, wa, wb}, facts, isrc, nil)
		ndef := alPut(defM, d0, []any{alSym("select-i64"), cOp, wa, wb})
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			alPut(tag0M, d0, true),
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if ((!(d == nil)) &&
		alEq(alHead(d), alSym("select-val")) &&
		(attrs == nil) &&
		alTruthy(xaAirOptLDiffBlkP(nth(2, d), d0, valtbl)) &&
		alTruthy(xaAirOptLDiffBlkP(nth(3, d), d0, valtbl))) {
		cOp := nth(1, d)
		sa := nth(2, d)
		sb := nth(3, d)
		tr1 := xaAirOptFreshVar("_sr_vb_", tmpId, valtbl)
		t1 := alHead(tr1)
		tr2 := xaAirOptFreshVar("_sr_vb_", alTail(tr1), valtbl)
		t2 := alHead(tr2)
		i1 := xaAirMkInst([]any{[]any{t1, "i64"}}, "l.val.bits", []any{sa}, nil, isrc, nil)
		i2 := xaAirMkInst([]any{[]any{t2, "i64"}}, "l.val.bits", []any{sb}, nil, isrc, nil)
		i3 := xaAirMkInst(
			dsts,
			"l.select",
			[]any{cOp, []any{alSym("var"), t1}, []any{alSym("var"), t2}},
			facts,
			isrc,
			nil,
		)
		acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
		nacc := alCons(i3, alCons(i2, alCons(i1, acc0)))
		isFix := alOr(
			xaAirOptLValHasFixP(a0, valtbl, blocks),
			func() any {
				return alAnd(
					xaAirOptLValHasFixP(sa, valtbl, blocks),
					func() any {
						return xaAirOptLValHasFixP(sb, valtbl, blocks)
					},
				)
			},
		)
		ntag0 := func() any { if alTruthy(isFix) { return alPut(tag0M, d0, true) }; return tag0M }()
		ndef := alPut(alPut(alPut(defM, t1, []any{alSym("val-bits"), sa}), t2, []any{alSym("val-bits"), sb}), d0, []any{alSym("select-i64"), cOp, []any{alSym("var"), t1}, []any{alSym("var"), t2}})
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			alTail(tr2),
			nacc,
			true,
		)
	} else if (((!(d == nil)) && alEq(alHead(d), alSym("const-fix"))) ||
		(!(xaAirOptLHconstFix(a0, valtbl, blocks) == nil))) {
		kv := func() any { if ((!(d == nil)) && alEq(alHead(d), alSym("const-fix"))) { return nth(1, d) }; return xaAirOptLHconstFix(a0, valtbl, blocks) }()
		w := (kv * 8)
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), w}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), w})
		nci64 := alPut(ci64M, d0, w)
		ntag0 := alPut(tag0M, d0, true)
		nfit := func() any { if alTruthy(xaAirLFixnumFits(w)) { return alPut(fit61M, d0, true) }; return fit61M }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (alEq(xaAirVOpTag(a0), alSym("imm-nil")) ||
		((!(d == nil)) && alEq(alHead(d), alSym("const-nil")))) {
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), 7}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), 7})
		nci64 := alPut(ci64M, d0, 7)
		nfit := alPut(fit61M, d0, true)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if alTruthy(xaAirOptLValHasFixP(a0, valtbl, blocks)) {
		rk := func() any { if alTruthy(a0IsVar) { return xaAirOptLRangeSingleton(xaAirVValFacts(xaAirVOpArg1(a0), valtbl)) }; return nil }()
		if (!(rk == nil)) {
			w := (rk * 8)
			nins := xaAirMkInst(
				dsts,
				"l.add",
				[]any{[]any{alSym("imm-i"), w}, []any{alSym("imm-i"), 0}},
				facts,
				isrc,
				attrs,
			)
			nsubst := alPut(subst, d0, []any{alSym("imm-i"), w})
			nci64 := alPut(ci64M, d0, w)
			ntag0 := alPut(tag0M, d0, true)
			nfit := func() any { if alTruthy(xaAirLFixnumFits(w)) { return alPut(fit61M, d0, true) }; return fit61M }()
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				ntag0,
				nci64,
				cb1M,
				notB1M,
				defM,
				nsubst,
				[]any{nfit, allocM, fstore1},
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		} else {
			ntag0 := alPut(tag0M, d0, true)
			ndef := alPut(defM, d0, []any{alSym("val-bits"), a0})
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				ntag0,
				ci64M,
				cb1M,
				notB1M,
				ndef,
				subst,
				ext1,
				tmpId,
				accKeep,
				nchgKeep,
			)
		}
	} else {
		ndef := alPut(defM, d0, []any{alSym("val-bits"), a0})
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
		)
	}
}

// Cancels a proven fixnum bit round-trip or records the l.fix.word definition.
// local
func xaAirOptLSrFixWord(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, op any, args any, facts any, isrc any, attrs any, ins any, subChg any, fit61M any) any {
	a0 := nth(0, args)
	a0IsVar := alEq(xaAirVOpTag(a0), alSym("var"))
	d := func() any { if alTruthy(a0IsVar) { return alGet(defM, xaAirVOpArg1(a0)) }; return nil }()
	if ((!(d == nil)) &&
		alEq(alHead(d), alSym("val-bits")) &&
		alTruthy(xaAirOptLValHasFixP(nth(1, d), valtbl, blocks))) {
		xOp := nth(1, d)
		cr := xaAirOptLCopyToOp(d0, xOp, "val", valtbl, tag0M, ci64M, defM, fit61M, subst)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			cb1M,
			notB1M,
			nth(3, cr),
			nth(0, cr),
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else if alTruthy(xaAirOptLOpTag0P(a0, tag0M)) {
		hasT0 := xaAirOptTagsHasP(attrs, "tag0")
		nattrs := func() any { if alTruthy(hasT0) { return attrs }; return xaAirOptAttrsSet(attrs, "tag0", true) }()
		nins := func() any { if alTruthy(hasT0) { return ins }; return xaAirMkInst(dsts, op, args, facts, isrc, nattrs) }()
		ndef := alPut(defM, d0, []any{alSym("fix-word"), a0, true})
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, alOr(subChg, func() any { return (!alTruthy(hasT0)) })),
			alOr(nchgKeep, func() any { return (!alTruthy(hasT0)) }),
		)
	} else {
		ndef := alPut(defM, d0, []any{alSym("fix-word"), a0, xaAirOptKdAttrTrueP(attrs, "tag0")})
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
		)
	}
}

// Forwards a tracked f64 box store to a matching load when available.
// local
func xaAirOptLSrF64Load(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, args any, ins any, fit61M any, fstore1 any) any {
	fwd := xaAirOptLMatchF64Load(args, valtbl, defM, fstore1)
	if (fwd == nil) {
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
		)
	} else {
		cr := xaAirOptLCopyToOp(d0, fwd, "f64", valtbl, tag0M, ci64M, defM, fit61M, subst)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			cb1M,
			notB1M,
			nth(3, cr),
			nth(0, cr),
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	}
}

// Folds or lowers unsigned division and remainder by supported positive constants.
// local
func xaAirOptLSrUnsignedDivrem(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, opstr any, args any, facts any, isrc any, attrs any, fit61M any, allocM any, fstore1 any) any {
	a0 := nth(0, args)
	a1 := nth(1, args)
	ca := xaAirOptLOpConstI64(a0, ci64M)
	cb := xaAirOptLOpConstI64(a1, ci64M)
	d := func() any { if (cb == nil) { return nil }; return alTail(cb) }()
	dOk := ((!(d == nil)) && numberp(d) && (!f64p(d)) && (d > 0) && (d < alBigInt("18446744073709551616")))
	isRem := alEqual(opstr, "l.urem")
	if alEqual(opstr, "l.umulh") {
		return xaWordLSrUmulhStep(
			insts,
			i,
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			acc,
			chg,
			accKeep,
			nchgKeep,
			d0,
			dsts,
			a0,
			a1,
			ca,
			cb,
			facts,
			isrc,
			attrs,
			fit61M,
			allocM,
			fstore1,
		)
	} else if (!alTruthy(dOk)) {
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
		)
	} else if ((!(ca == nil)) &&
		numberp(alTail(ca)) &&
		(!f64p(alTail(ca))) &&
		(xaAirOptU64Wrap(alTail(ca)) >= 0) &&
		(xaAirOptU64Wrap(alTail(ca)) < alBigInt("18446744073709551616"))) {
		ua := xaAirOptU64Wrap(alTail(ca))
		urv := func() any { if alTruthy(isRem) { return alMod(ua, d) }; return alDiv(ua, d) }()
		rv := xaAirOptI64Wrap(urv)
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), rv}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), rv})
		nci64 := alPut(ci64M, d0, rv)
		ntag0 := func() any { if (alMod(rv, 8) == 0) { return alPut(tag0M, d0, true) }; return tag0M }()
		nfit := func() any { if alTruthy(xaAirLFixnumFits(rv)) { return alPut(fit61M, d0, true) }; return fit61M }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (d == 1) {
		if alTruthy(isRem) {
			nins := xaAirMkInst(
				dsts,
				"l.add",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
				facts,
				isrc,
				attrs,
			)
			nsubst := alPut(subst, d0, []any{alSym("imm-i"), 0})
			nci64 := alPut(ci64M, d0, 0)
			ntag0 := alPut(tag0M, d0, true)
			nfit := alPut(fit61M, d0, true)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				ntag0,
				nci64,
				cb1M,
				notB1M,
				defM,
				nsubst,
				[]any{nfit, allocM, fstore1},
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		} else {
			nins := xaAirMkInst(dsts, "l.add", []any{a0, []any{alSym("imm-i"), 0}}, facts, isrc, attrs)
			cr := xaAirOptLCopyToOp(d0, a0, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				nth(1, cr),
				nth(2, cr),
				cb1M,
				notB1M,
				nth(3, cr),
				nth(0, cr),
				[]any{nth(4, cr), allocM, fstore1},
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		}
	} else {
		acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
		sr := xaAirOptLEmitUdivremSr(isRem, dsts, a0, d, facts, isrc, attrs, valtbl, tmpId, acc0)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			alTail(sr),
			alHead(sr),
			true,
		)
	}
}

// Folds or lowers signed division and remainder by supported positive constants.
// local
func xaAirOptLSrSignedDivrem(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, opstr any, args any, facts any, isrc any, attrs any, fit61M any, allocM any, fstore1 any) any {
	a0 := nth(0, args)
	a1 := nth(1, args)
	ca := xaAirOptLOpConstI64(a0, ci64M)
	cb := xaAirOptLOpConstI64(a1, ci64M)
	d := func() any { if (cb == nil) { return nil }; return xaAirOptI64Wrap(alTail(cb)) }()
	dOk := ((!(d == nil)) && numberp(d) && (!f64p(d)) && (d > 0) && (d < alBigInt("9223372036854775808")))
	isRem := alEqual(opstr, "l.srem")
	if (!alTruthy(dOk)) {
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
		)
	} else if ((!(ca == nil)) && numberp(alTail(ca)) && (!f64p(alTail(ca)))) {
		sa := xaAirOptI64Wrap(alTail(ca))
		rv := func() any { if alTruthy(isRem) { return xaAirOptTruncSrem(sa, d) }; return xaAirOptTruncSdiv(sa, d) }()
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), rv}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), rv})
		nci64 := alPut(ci64M, d0, rv)
		ntag0 := func() any { if (alMod(rv, 8) == 0) { return alPut(tag0M, d0, true) }; return tag0M }()
		nfit := func() any { if alTruthy(xaAirLFixnumFits(rv)) { return alPut(fit61M, d0, true) }; return fit61M }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (d == 1) {
		if alTruthy(isRem) {
			nins := xaAirMkInst(
				dsts,
				"l.add",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
				facts,
				isrc,
				attrs,
			)
			nsubst := alPut(subst, d0, []any{alSym("imm-i"), 0})
			nci64 := alPut(ci64M, d0, 0)
			ntag0 := alPut(tag0M, d0, true)
			nfit := alPut(fit61M, d0, true)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				ntag0,
				nci64,
				cb1M,
				notB1M,
				defM,
				nsubst,
				[]any{nfit, allocM, fstore1},
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		} else {
			nins := xaAirMkInst(dsts, "l.add", []any{a0, []any{alSym("imm-i"), 0}}, facts, isrc, attrs)
			cr := xaAirOptLCopyToOp(d0, a0, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				nth(1, cr),
				nth(2, cr),
				cb1M,
				notB1M,
				nth(3, cr),
				nth(0, cr),
				[]any{nth(4, cr), allocM, fstore1},
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		}
	} else {
		acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
		sr := xaAirOptLEmitSdivremSr(isRem, dsts, a0, d, facts, isrc, attrs, valtbl, tmpId, acc0)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			alTail(sr),
			alHead(sr),
			true,
		)
	}
}

// Tracks tag0, defining operations, and fit61 on binops left unchanged.
// local
func xaAirOptLSrBinopFacts(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, accKeep any, nchgKeep any, d0 any, opstr any, fit61M any, allocM any, fstore1 any, a0 any, a1 any, ca any, cb any) any {
	isT0 := func() any {
		if alEqual(opstr, "l.shl") {
			return alOr(
				alAnd(
					(!(cb == nil)),
					func() any {
						return alAnd(xaAirLFixnumFits(alTail(cb)), func() any { return ((alTail(cb) & 63) >= 3) })
					},
				),
				func() any {
					return xaAirOptLOpTag0P(a0, tag0M)
				},
			)
		} else if (alEqual(opstr, "l.mul") || alEqual(opstr, "l.and")) {
			return alOr(
				xaAirOptLOpTag0P(a0, tag0M),
				func() any {
					return alOr(
						xaAirOptLOpTag0P(a1, tag0M),
						func() any {
							return (((!(ca == nil)) && (alMod(alTail(ca), 8) == 0)) ||
								((!(cb == nil)) && (alMod(alTail(cb), 8) == 0)))
						},
					)
				},
			)
		} else if (alEqual(opstr, "l.add") ||
			alEqual(opstr, "l.sub") ||
			alEqual(opstr, "l.or") ||
			alEqual(opstr, "l.xor")) {
			return alAnd(xaAirOptLOpTag0P(a0, tag0M), func() any { return xaAirOptLOpTag0P(a1, tag0M) })
		} else {
			return nil
		}
	}()
	ntag0 := func() any { if alTruthy(isT0) { return alPut(tag0M, d0, true) }; return tag0M }()
	ndef := func() any {
		if (alEqual(opstr, "l.shl") && (!(cb == nil)) && alTruthy(xaAirLFixnumFits(alTail(cb)))) {
			sh := (alTail(cb) & 63)
			if (sh == 3) {
				return alPut(alPut(defM, d0, []any{alSym("shl"), a0, sh}), "!s3!", true)
			} else {
				return alPut(defM, d0, []any{alSym("shl"), a0, sh})
			}
		} else if (alEqual(opstr, "l.and") && alHas(defM, "!s3!")) {
			as3 := xaAirOptLMatchAndShl3(a0, a1, ca, cb, defM, valtbl)
			if (as3 == nil) {
				return xaAirOptLSrRecordBitDef(defM, d0, opstr, a0, a1, ca, cb, valtbl)
			} else {
				return alPut(defM, d0, as3)
			}
		} else if (alEqual(opstr, "l.add") &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			(!(cb == nil)) &&
			numberp(alTail(cb)) &&
			(!f64p(alTail(cb))) &&
			alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64")) {
			return alPut(defM, d0, []any{alSym("add-imm"), a0, alTail(cb)})
		} else if (alEqual(opstr, "l.add") &&
			alEq(xaAirVOpTag(a1), alSym("var")) &&
			(!(ca == nil)) &&
			numberp(alTail(ca)) &&
			(!f64p(alTail(ca))) &&
			alEqual(alStr(xaAirVOpType(a1, valtbl)), "i64")) {
			return alPut(defM, d0, []any{alSym("add-imm"), a1, alTail(ca)})
		} else if (alEqual(opstr, "l.sub") &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			(!(cb == nil)) &&
			numberp(alTail(cb)) &&
			(!f64p(alTail(cb))) &&
			alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64")) {
			return alPut(defM, d0, []any{alSym("add-imm"), a0, (0 - alTail(cb))})
		} else {
			return xaAirOptLSrRecordBitDef(defM, d0, opstr, a0, a1, ca, cb, valtbl)
		}
	}()
	isF61 := func() any {
		if alEqual(opstr, "l.sar") {
			return alOr(
				alAnd(
					(!(cb == nil)),
					func() any {
						return alAnd(xaAirLFixnumFits(alTail(cb)), func() any { return ((alTail(cb) & 63) >= 3) })
					},
				),
				func() any {
					return xaAirOptLOpFit61P(a0, fit61M, valtbl)
				},
			)
		} else if alEqual(opstr, "l.shr") {
			return alAnd(
				(!(cb == nil)),
				func() any {
					return alAnd(xaAirLFixnumFits(alTail(cb)), func() any { return ((alTail(cb) & 63) >= 4) })
				},
			)
		} else if alEqual(opstr, "l.and") {
			return alOr(
				((!(ca == nil)) && (alTail(ca) >= 0) && (alTail(ca) <= 1152921504606846975)),
				func() any {
					return alOr(
						((!(cb == nil)) && (alTail(cb) >= 0) && (alTail(cb) <= 1152921504606846975)),
						func() any {
							return alAnd(
								xaAirOptLOpFit61P(a0, fit61M, valtbl),
								func() any {
									return xaAirOptLOpFit61P(a1, fit61M, valtbl)
								},
							)
						},
					)
				},
			)
		} else if (alEqual(opstr, "l.or") || alEqual(opstr, "l.xor")) {
			return alAnd(
				xaAirOptLOpFit61P(a0, fit61M, valtbl),
				func() any {
					return xaAirOptLOpFit61P(a1, fit61M, valtbl)
				},
			)
		} else {
			return nil
		}
	}()
	nfit := func() any { if alTruthy(isF61) { return alPut(fit61M, d0, true) }; return fit61M }()
	next := func() any { if alEq(nfit, fit61M) { return ext1 }; return []any{nfit, allocM, fstore1} }()
	return xaAirOptLSrInsts(
		insts,
		alWrap((i + 1)),
		n,
		valtbl,
		blocks,
		ntag0,
		ci64M,
		cb1M,
		notB1M,
		ndef,
		subst,
		next,
		tmpId,
		accKeep,
		nchgKeep,
	)
}

// Applies tag and shift rewrites before falling back to binop fact tracking.
// local
func xaAirOptLSrBinopBits(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, opstr any, facts any, isrc any, attrs any, ins any, fit61M any, allocM any, fstore1 any, a0 any, a1 any, ca any, cb any) any {
	if (alEqual(opstr, "l.and") &&
		(((!(cb == nil)) && (alTail(cb) == 7) && (!(xaAirOptLMatchTagValbits(a0, defM) == nil))) ||
			((!(ca == nil)) && (alTail(ca) == 7) && (!(xaAirOptLMatchTagValbits(a1, defM) == nil))))) {
		tv := func() any { if ((!(cb == nil)) && (alTail(cb) == 7)) { return xaAirOptLMatchTagValbits(a0, defM) }; return xaAirOptLMatchTagValbits(a1, defM) }()
		rv := alTail(tv)
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), rv}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), rv})
		nci64 := alPut(ci64M, d0, rv)
		nfit := alPut(fit61M, d0, true)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (alEqual(opstr, "l.and") &&
		(((!(cb == nil)) &&
				(alTail(cb) >= 0) &&
				(alTail(cb) <= 7) &&
				alTruthy(xaAirOptLOpTag0P(a0, tag0M))) ||
			((!(ca == nil)) &&
				(alTail(ca) >= 0) &&
				(alTail(ca) <= 7) &&
				alTruthy(xaAirOptLOpTag0P(a1, tag0M))))) {
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), 0})
		nci64 := alPut(ci64M, d0, 0)
		ntag0 := alPut(tag0M, d0, true)
		nfit := alPut(fit61M, d0, true)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (alEqual(opstr, "l.sar") &&
		(!(cb == nil)) &&
		(alTail(cb) == 3) &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		alTruthy(func() any {
			da0 := alGet(defM, xaAirVOpArg1(a0))
			return alAnd(
				(!(da0 == nil)),
				func() any {
					return alAnd(
						alEq(alHead(da0), alSym("shl")),
						func() any {
							return alAnd((nth(2, da0) == 3), func() any { return xaAirOptLOpFit61P(nth(1, da0), fit61M, valtbl) })
						},
					)
				},
			)
		}())) {
		xOp := nth(1, alGet(defM, xaAirVOpArg1(a0)))
		cr := xaAirOptLCopyToOp(d0, xOp, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			cb1M,
			notB1M,
			nth(3, cr),
			nth(0, cr),
			[]any{nth(4, cr), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else if (alEqual(opstr, "l.sar") &&
		(!(cb == nil)) &&
		(alTail(cb) == 3) &&
		(!(xaAirOptLMatchSar3AddExt(a0, defM, valtbl, blocks) == nil))) {
		mr := xaAirOptLMatchSar3AddExt(a0, defM, valtbl, blocks)
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{alHead(mr), []any{alSym("imm-i"), alTail(mr)}},
			facts,
			isrc,
			attrs,
		)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			alPut(defM, d0, []any{alSym("add-imm"), alHead(mr), alTail(mr)}),
			subst,
			[]any{alPut(fit61M, d0, true), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (alEqual(opstr, "l.sar") &&
		(!(cb == nil)) &&
		(alTail(cb) >= 1) &&
		(alTail(cb) <= 63) &&
		(attrs == nil) &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		alTruthy(func() any {
			da0 := alGet(defM, xaAirVOpArg1(a0))
			return alAnd(
				pairp(da0),
				func() any {
					return alAnd(
						alEq(alHead(da0), alSym("select-i64")),
						func() any {
							return alAnd(
								xaAirOptLSarSelArmP(nth(2, da0), d0, defM, valtbl),
								func() any {
									return xaAirOptLSarSelArmP(nth(3, da0), d0, defM, valtbl)
								},
							)
						},
					)
				},
			)
		}())) {
		da0 := alGet(defM, xaAirVOpArg1(a0))
		k := alTail(cb)
		cOp := nth(1, da0)
		sa := nth(2, da0)
		sb := nth(3, da0)
		tr1 := xaAirOptFreshVar("_sr_ss_", tmpId, valtbl)
		t1 := alHead(tr1)
		tr2 := xaAirOptFreshVar("_sr_ss_", alTail(tr1), valtbl)
		t2 := alHead(tr2)
		i1 := xaAirMkInst(
			[]any{[]any{t1, "i64"}},
			"l.sar",
			[]any{sa, []any{alSym("imm-i"), k}},
			nil,
			isrc,
			nil,
		)
		i2 := xaAirMkInst(
			[]any{[]any{t2, "i64"}},
			"l.sar",
			[]any{sb, []any{alSym("imm-i"), k}},
			nil,
			isrc,
			nil,
		)
		i3 := xaAirMkInst(
			dsts,
			"l.select",
			[]any{cOp, []any{alSym("var"), t1}, []any{alSym("var"), t2}},
			facts,
			isrc,
			nil,
		)
		acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
		nacc := alCons(i3, alCons(i2, alCons(i1, acc0)))
		nfit := func() any { if (k >= 3) { return alPut(alPut(alPut(fit61M, t1, true), t2, true), d0, true) }; return fit61M }()
		ndef := alPut(defM, d0, []any{alSym("select-i64"), cOp, []any{alSym("var"), t1}, []any{alSym("var"), t2}})
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			[]any{nfit, allocM, fstore1},
			alTail(tr2),
			nacc,
			true,
		)
	} else if (!(xaAirOptR2MatchMulReassoc(opstr, a0, a1, ca, cb, defM, attrs) == nil)) {
		return xaAirOptR2EmitMulReassoc(
			insts,
			i,
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			acc,
			chg,
			d0,
			dsts,
			facts,
			isrc,
			attrs,
			ins,
			fit61M,
			allocM,
			fstore1,
			xaAirOptR2MatchMulReassoc(opstr, a0, a1, ca, cb, defM, attrs),
		)
	} else if (alEqual(opstr, "l.mul") &&
		(((!(cb == nil)) && (xaAirOptR2Pow2Exp64(alTail(cb)) >= 1)) ||
			((!(ca == nil)) && (xaAirOptR2Pow2Exp64(alTail(ca)) >= 1)))) {
		rightP := ((!(cb == nil)) && (xaAirOptR2Pow2Exp64(alTail(cb)) >= 1))
		xOp := func() any { if alTruthy(rightP) { return a0 }; return a1 }()
		k := xaAirOptR2Pow2Exp64(func() any { if alTruthy(rightP) { return alTail(cb) }; return alTail(ca) }())
		nins := xaAirMkInst(dsts, "l.shl", []any{xOp, []any{alSym("imm-i"), k}}, facts, isrc, attrs)
		isT0 := alOr((k >= 3), func() any { return xaAirOptLOpTag0P(xOp, tag0M) })
		ntag0 := func() any { if alTruthy(isT0) { return alPut(tag0M, d0, true) }; return tag0M }()
		ndef := func() any {
			d1 := alPut(defM, d0, []any{alSym("shl"), xOp, k})
			if (k == 3) {
				return alPut(d1, "!s3!", true)
			} else {
				return d1
			}
		}()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (!(xaAirOptLMatchMulK(opstr, a0, a1, ca, cb, defM, tag0M) == nil)) {
		return xaAirOptLSrMulK(
			insts,
			i,
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			xaAirOptR2RecMulDef(defM, d0, opstr, a0, a1, ca, cb, valtbl),
			subst,
			ext1,
			tmpId,
			acc,
			chg,
			d0,
			dsts,
			facts,
			isrc,
			attrs,
			xaAirOptLMatchMulK(opstr, a0, a1, ca, cb, defM, tag0M),
		)
	} else if (!(xaAirOptLMatchBitReassoc(opstr, a0, a1, ca, cb, defM, tag0M) == nil)) {
		br := xaAirOptLMatchBitReassoc(opstr, a0, a1, ca, cb, defM, tag0M)
		bk := alHead(br)
		bx := nth(1, br)
		bv := nth(2, br)
		if alEq(bk, alSym("const")) {
			nins := xaAirMkInst(
				dsts,
				"l.add",
				[]any{[]any{alSym("imm-i"), bv}, []any{alSym("imm-i"), 0}},
				facts,
				isrc,
				attrs,
			)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				func() any { if (alMod(bv, 8) == 0) { return alPut(tag0M, d0, true) }; return tag0M }(),
				alPut(ci64M, d0, bv),
				cb1M,
				notB1M,
				defM,
				alPut(subst, d0, []any{alSym("imm-i"), bv}),
				[]any{
					func() any { if alTruthy(xaAirLFixnumFits(bv)) { return alPut(fit61M, d0, true) }; return fit61M }(),
					allocM,
					fstore1,
				},
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		} else if alEq(bk, alSym("copy")) {
			cr := xaAirOptLCopyToOp(d0, bx, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				nth(1, cr),
				nth(2, cr),
				cb1M,
				notB1M,
				nth(3, cr),
				nth(0, cr),
				[]any{nth(4, cr), allocM, fstore1},
				tmpId,
				xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
				true,
			)
		} else {
			nins := xaAirMkInst(dsts, opstr, []any{bx, []any{alSym("imm-i"), bv}}, facts, isrc, attrs)
			ndef := xaAirOptLSrRecordBitDef(
				defM,
				d0,
				opstr,
				bx,
				[]any{alSym("imm-i"), bv},
				nil,
				alCons(true, bv),
				valtbl,
			)
			nt0 := func() any { if ((alEqual(opstr, "l.shl") && (bv >= 3)) || (alEqual(opstr, "l.and") && (alMod(bv, 8) == 0))) { return alPut(tag0M, d0, true) }; return tag0M }()
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				nt0,
				ci64M,
				cb1M,
				notB1M,
				ndef,
				subst,
				ext1,
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		}
	} else if (!(xaAirOptLMatchCtzBit(opstr, a0, a1, defM, valtbl) == nil)) {
		cm := xaAirOptLMatchCtzBit(opstr, a0, a1, defM, valtbl)
		wOp := alTail(cm)
		tr := xaAirOptFreshVar("_sr_bt_", tmpId, valtbl)
		tv := alHead(tr)
		i1 := xaAirMkInst(
			[]any{[]any{tv, "i64"}},
			func() any { if alEq(alHead(cm), alSym("set-low0")) { return "l.add" }; return "l.sub" }(),
			[]any{wOp, []any{alSym("imm-i"), 1}},
			nil,
			isrc,
			nil,
		)
		i2 := xaAirMkInst(dsts, opstr, []any{wOp, []any{alSym("var"), tv}}, facts, isrc, attrs)
		acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			alTail(tr),
			alCons(i2, alCons(i1, acc0)),
			true,
		)
	} else {
		return xaAirOptLSrBinopFacts(
			insts,
			i,
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
			d0,
			opstr,
			fit61M,
			allocM,
			fstore1,
			a0,
			a1,
			ca,
			cb,
		)
	}
}

// Folds raw integer binops and applies algebraic identities and reassociation first.
// local
func xaAirOptLSrBinop(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, opstr any, args any, facts any, isrc any, attrs any, ins any, fit61M any, allocM any, fstore1 any) any {
	a0 := nth(0, args)
	a1 := nth(1, args)
	ca := func() any { if alTruthy(xaAirOptR2HoistedOpP(a0)) { return nil }; return xaAirOptLOpConstI64X(a0, ci64M, valtbl, blocks) }()
	cb := func() any { if alTruthy(xaAirOptR2HoistedOpP(a1)) { return nil }; return xaAirOptLOpConstI64X(a1, ci64M, valtbl, blocks) }()
	cfold := func() any { if ((!(ca == nil)) && (!(cb == nil)) && (!alTruthy(xaAirOptR2HoistedVarP(d0)))) { return xaAirOptLEvalBin(opstr, alTail(ca), alTail(cb)) }; return nil }()
	addRe := func() any { if ((cfold == nil) && (alEqual(opstr, "l.add") || alEqual(opstr, "l.sub"))) { return xaAirOptLMatchAddImm(opstr, a0, a1, ca, cb, defM) }; return nil }()
	if (!(cfold == nil)) {
		rv := alTail(cfold)
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), rv}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), rv})
		nci64 := alPut(ci64M, d0, rv)
		ntag0 := func() any { if (alMod(rv, 8) == 0) { return alPut(tag0M, d0, true) }; return tag0M }()
		nfit := func() any { if alTruthy(xaAirLFixnumFits(rv)) { return alPut(fit61M, d0, true) }; return fit61M }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if ((alEqual(opstr, "l.mul") &&
			(((!(ca == nil)) && (alTail(ca) == 0)) || ((!(cb == nil)) && (alTail(cb) == 0)))) ||
		(alEqual(opstr, "l.and") &&
			(((!(ca == nil)) && (alTail(ca) == 0)) || ((!(cb == nil)) && (alTail(cb) == 0)))) ||
		((alEqual(opstr, "l.sub") || alEqual(opstr, "l.xor")) &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("var")) &&
			alEqual(xaAirVOpArg1(a0), xaAirVOpArg1(a1)))) {
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), 0})
		nci64 := alPut(ci64M, d0, 0)
		ntag0 := alPut(tag0M, d0, true)
		nfit := alPut(fit61M, d0, true)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else if (((alEqual(opstr, "l.add") ||
				alEqual(opstr, "l.sub") ||
				alEqual(opstr, "l.or") ||
				alEqual(opstr, "l.xor")) &&
			(!(cb == nil)) &&
			(alTail(cb) == 0)) ||
		((alEqual(opstr, "l.shl") || alEqual(opstr, "l.sar") || alEqual(opstr, "l.shr")) &&
			(!(cb == nil)) &&
			alTruthy(xaAirLFixnumFits(alTail(cb))) &&
			((alTail(cb) & 63) == 0)) ||
		(alEqual(opstr, "l.mul") && (!(cb == nil)) && (alTail(cb) == 1)) ||
		(alEqual(opstr, "l.and") && (!(cb == nil)) && (alTail(cb) == -1)) ||
		((alEqual(opstr, "l.and") || alEqual(opstr, "l.or")) &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("var")) &&
			alEqual(xaAirVOpArg1(a0), xaAirVOpArg1(a1)))) {
		cr := xaAirOptLCopyToOp(d0, a0, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			cb1M,
			notB1M,
			nth(3, cr),
			nth(0, cr),
			[]any{nth(4, cr), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else if (((alEqual(opstr, "l.add") || alEqual(opstr, "l.or") || alEqual(opstr, "l.xor")) &&
			(!(ca == nil)) &&
			(alTail(ca) == 0)) ||
		(alEqual(opstr, "l.mul") && (!(ca == nil)) && (alTail(ca) == 1)) ||
		(alEqual(opstr, "l.and") && (!(ca == nil)) && (alTail(ca) == -1))) {
		cr := xaAirOptLCopyToOp(d0, a1, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			cb1M,
			notB1M,
			nth(3, cr),
			nth(0, cr),
			[]any{nth(4, cr), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else if (!(addRe == nil)) {
		xOp := nth(0, addRe)
		comb := nth(1, addRe)
		if (comb == 0) {
			cr := xaAirOptLCopyToOp(d0, xOp, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				nth(1, cr),
				nth(2, cr),
				cb1M,
				notB1M,
				nth(3, cr),
				nth(0, cr),
				[]any{nth(4, cr), allocM, fstore1},
				tmpId,
				xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
				true,
			)
		} else {
			useSub := ((comb < 0) && (comb >= -2147483647))
			nins := func() any { if alTruthy(useSub) { return xaAirMkInst(dsts, "l.sub", []any{xOp, []any{alSym("imm-i"), (0 - comb)}}, facts, isrc, attrs) }; return xaAirMkInst(dsts, "l.add", []any{xOp, []any{alSym("imm-i"), comb}}, facts, isrc, attrs) }()
			isT0 := alAnd(xaAirOptLOpTag0P(xOp, tag0M), func() any { return (alMod(comb, 8) == 0) })
			ntag0 := func() any { if alTruthy(isT0) { return alPut(tag0M, d0, true) }; return tag0M }()
			ndef := alPut(defM, d0, []any{alSym("add-imm"), xOp, comb})
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				ntag0,
				ci64M,
				cb1M,
				notB1M,
				ndef,
				subst,
				ext1,
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		}
	} else {
		return xaAirOptLSrBinopBits(
			insts,
			i,
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			acc,
			chg,
			accKeep,
			nchgKeep,
			d0,
			dsts,
			opstr,
			facts,
			isrc,
			attrs,
			ins,
			fit61M,
			allocM,
			fstore1,
			a0,
			a1,
			ca,
			cb,
		)
	}
}

// Folds integer comparisons and tracks direct or negated b1 equivalents.
// local
func xaAirOptLSrCompare(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, opstr any, args any, isrc any, attrs any, ins any, fit61M any) any {
	a0 := nth(0, args)
	a1 := nth(1, args)
	ca := xaAirOptLOpConstI64(a0, ci64M)
	cb := xaAirOptLOpConstI64(a1, ci64M)
	res := func() any {
		if (alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("var")) &&
			alEqual(xaAirVOpArg1(a0), xaAirVOpArg1(a1))) {
			return xaAirOptLSameCmpTruth(opstr)
		} else if ((!(ca == nil)) &&
			(!(cb == nil)) &&
			alTruthy(xaAirLFixnumFits(alTail(ca))) &&
			alTruthy(xaAirLFixnumFits(alTail(cb)))) {
			return xaAirOptLEvalCmp(opstr, alTail(ca), alTail(cb))
		} else {
			return nil
		}
	}()
	if (!(res == nil)) {
		truth := alTail(res)
		nins := xaAirOptLB1FoldInst(dsts, isrc, attrs, truth)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			alPut(cb1M, d0, func() any { if alTruthy(truth) { return alSym("true") }; return alSym("false") }()),
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else {
		zb := xaAirOptLMatchZextB1(opstr, a0, a1, ca, cb, defM)
		eq7v := func() any { if (zb == nil) { return xaAirOptMatchEq7Var(opstr, args) }; return nil }()
		vb := func() any { if (eq7v == nil) { return nil }; return alGet(defM, eq7v) }()
		selOp := func() any {
			if ((!(vb == nil)) &&
				alEq(alHead(vb), alSym("val-bits")) &&
				alEq(xaAirVOpTag(nth(1, vb)), alSym("var"))) {
				return alGet(defM, xaAirVOpArg1(nth(1, vb)))
			} else {
				return nil
			}
		}()
		shl3R := func() any { if ((zb == nil) && (selOp == nil) && (alLen(opstr) == 4) && alHas(defM, "!s3!")) { return xaAirOptLSrCmpShl3(opstr, a0, a1, ca, cb, attrs, defM, fit61M, valtbl, blocks) }; return nil }()
		defM1 := func() any { if pairp(shl3R) { return alHead(shl3R) }; return defM }()
		shl3 := func() any { if pairp(shl3R) { return alTail(shl3R) }; return nil }()
		as3 := func() any { if ((zb == nil) && (selOp == nil) && (shl3 == nil) && alHas(defM, "!s3!")) { return xaAirOptLMatchCmpAndShl3(opstr, a0, a1, ca, cb, defM) }; return nil }()
		if (pairp(zb) && alTruthy(alTail(zb))) {
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				defM,
				alPut(subst, d0, alHead(zb)),
				ext1,
				tmpId,
				xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
				true,
			)
		} else if pairp(zb) {
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				alPut(notB1M, d0, alHead(zb)),
				defM,
				subst,
				ext1,
				tmpId,
				accKeep,
				nchgKeep,
			)
		} else if ((!(selOp == nil)) &&
			(alEq(alHead(selOp), alSym("const-nil")) ||
				alEq(alHead(selOp), alSym("const-non-nil")) ||
				alEq(alHead(selOp), alSym("const-fix")))) {
			isNilVal := alEq(alHead(selOp), alSym("const-nil"))
			truth := alEq(alEqual(opstr, "l.eq"), isNilVal)
			nins := xaAirOptLB1FoldInst(dsts, isrc, attrs, truth)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				alPut(cb1M, d0, func() any { if alTruthy(truth) { return alSym("true") }; return alSym("false") }()),
				notB1M,
				defM,
				subst,
				ext1,
				tmpId,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
				true,
			)
		} else if ((!(selOp == nil)) &&
			alEq(alHead(selOp), alSym("select-bool")) &&
			alEq(xaAirVOpTag(nth(1, selOp)), alSym("var"))) {
			flagOp := nth(1, selOp)
			tIsNil := nth(2, selOp)
			isEq := alEqual(opstr, "l.eq")
			if alEq(isEq, tIsNil) {
				cr := xaAirOptLCopyToOp(d0, flagOp, "b1", valtbl, tag0M, ci64M, defM, fit61M, subst)
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					nth(1, cr),
					nth(2, cr),
					cb1M,
					notB1M,
					nth(3, cr),
					nth(0, cr),
					ext1,
					tmpId,
					xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
					true,
				)
			} else {
				return xaAirOptLSrInsts(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					blocks,
					tag0M,
					ci64M,
					cb1M,
					alPut(notB1M, d0, flagOp),
					defM,
					subst,
					ext1,
					tmpId,
					accKeep,
					nchgKeep,
				)
			}
		} else if (pairp(shl3) && alEq(alHead(shl3), alSym("const"))) {
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				alPut(cb1M, d0, func() any { if alTruthy(alTail(shl3)) { return alSym("true") }; return alSym("false") }()),
				notB1M,
				defM1,
				subst,
				ext1,
				tmpId,
				xaAirOptLSrAcc(insts, i, xaAirOptLB1FoldInst(dsts, isrc, nil, alTail(shl3)), acc, chg, true),
				true,
			)
		} else if (pairp(shl3) && alEq(alHead(shl3), alSym("cmp"))) {
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				defM1,
				subst,
				ext1,
				tmpId,
				xaAirOptLSrAcc(
					insts,
					i,
					xaAirMkInst(dsts, nth(1, shl3), []any{nth(2, shl3), nth(3, shl3)}, nil, isrc, nil),
					acc,
					chg,
					true,
				),
				true,
			)
		} else if pairp(as3) {
			tr := xaAirOptFreshVar("_sr_as_", tmpId, valtbl)
			tv := alHead(tr)
			i1 := xaAirMkInst(
				[]any{[]any{tv, "i64"}},
				"l.and",
				[]any{nth(0, as3), []any{alSym("imm-i"), nth(1, as3)}},
				nil,
				isrc,
				nil,
			)
			i2 := xaAirMkInst(
				dsts,
				opstr,
				[]any{[]any{alSym("var"), tv}, []any{alSym("imm-i"), 0}},
				nil,
				isrc,
				nil,
			)
			acc1 := xaAirOptLSrAcc(insts, i, i1, acc, chg, true)
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				defM1,
				subst,
				ext1,
				alTail(tr),
				alCons(i2, acc1),
				true,
			)
		} else {
			return xaAirOptLSrInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				blocks,
				tag0M,
				ci64M,
				cb1M,
				notB1M,
				defM1,
				subst,
				ext1,
				tmpId,
				accKeep,
				nchgKeep,
			)
		}
	}
}

// Eliminates constant selects or records boolean and fit61 facts about their arms.
// local
func xaAirOptLSrSelect(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, args any, ins any, fit61M any, allocM any, fstore1 any) any {
	cOp := nth(0, args)
	cv := func() any { if alEq(xaAirVOpTag(cOp), alSym("var")) { return alGet(cb1M, xaAirVOpArg1(cOp)) }; return nil }()
	if (!(cv == nil)) {
		arm := func() any { if alEq(cv, alSym("true")) { return nth(1, args) }; return nth(2, args) }()
		cr := xaAirOptLCopyToOp(
			d0,
			arm,
			alStr(xaAirVDstType(alHead(dsts))),
			valtbl,
			tag0M,
			ci64M,
			defM,
			fit61M,
			subst,
		)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			cb1M,
			notB1M,
			nth(3, cr),
			nth(0, cr),
			[]any{nth(4, cr), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else {
		dty := alStr(xaAirVDstType(alHead(dsts)))
		tk := xaAirOptValKind(nth(1, args), defM)
		fk := xaAirOptValKind(nth(2, args), defM)
		ndef := func() any {
			if ((!(tk == nil)) && (!(fk == nil)) && (!(alEq(tk, fk)))) {
				return alPut(defM, d0, []any{alSym("select-bool"), cOp, alEq(tk, alSym("k-nil"))})
			} else if alEqual(dty, "i64") {
				return alPut(defM, d0, []any{alSym("select-i64"), cOp, nth(1, args), nth(2, args)})
			} else if alEqual(dty, "val") {
				return alPut(defM, d0, []any{alSym("select-val"), cOp, nth(1, args), nth(2, args)})
			} else {
				return defM
			}
		}()
		nfit := func() any {
			if (alEqual(dty, "i64") &&
				alTruthy(xaAirOptLOpFit61P(nth(1, args), fit61M, valtbl)) &&
				alTruthy(xaAirOptLOpFit61P(nth(2, args), fit61M, valtbl))) {
				return alPut(fit61M, d0, true)
			} else {
				return fit61M
			}
		}()
		next := func() any { if alEq(nfit, fit61M) { return ext1 }; return []any{nfit, allocM, fstore1} }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			next,
			tmpId,
			accKeep,
			nchgKeep,
		)
	}
}

// Folds zero-extended b1 constants and tracks the width of narrow extensions.
// local
func xaAirOptLSrZext(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, args any, facts any, isrc any, attrs any, fit61M any, allocM any, fstore1 any) any {
	sOp := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) { return nth(1, args) }; return alHead(args) }()
	cv := func() any { if ((!(sOp == nil)) && alEq(xaAirVOpTag(sOp), alSym("var"))) { return alGet(cb1M, xaAirVOpArg1(sOp)) }; return nil }()
	if (cv == nil) {
		sty := func() any { if (sOp == nil) { return nil }; return alStr(xaAirVOpType(sOp, valtbl)) }()
		isSmall := (alEqual(sty, "b1") || alEqual(sty, "i8") || alEqual(sty, "i16") || alEqual(sty, "i32"))
		nfit := func() any { if alTruthy(isSmall) { return alPut(fit61M, d0, true) }; return fit61M }()
		ndef := func() any { if (alEqual(sty, "b1") && alEq(xaAirVOpTag(sOp), alSym("var"))) { return alPut(defM, d0, []any{alSym("zext-b1"), sOp}) }; return defM }()
		next := func() any { if alEq(nfit, fit61M) { return ext1 }; return []any{nfit, allocM, fstore1} }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			ndef,
			subst,
			next,
			tmpId,
			accKeep,
			nchgKeep,
		)
	} else {
		rv := func() any { if alEq(cv, alSym("true")) { return 1 }; return 0 }()
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), rv}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), rv})
		nci64 := alPut(ci64M, d0, rv)
		nfit := alPut(fit61M, d0, true)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			tag0M,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	}
}

// Marks narrow sign extensions as fitting within a signed fixnum.
// local
func xaAirOptLSrSext(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, accKeep any, nchgKeep any, d0 any, args any, fit61M any, allocM any, fstore1 any) any {
	sOp := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) { return nth(1, args) }; return alHead(args) }()
	sty := func() any { if (sOp == nil) { return nil }; return alStr(xaAirVOpType(sOp, valtbl)) }()
	isSmall := (alEqual(sty, "i8") || alEqual(sty, "i16") || alEqual(sty, "i32"))
	nfit := func() any { if alTruthy(isSmall) { return alPut(fit61M, d0, true) }; return fit61M }()
	next := func() any { if alEq(nfit, fit61M) { return ext1 }; return []any{nfit, allocM, fstore1} }()
	return xaAirOptLSrInsts(
		insts,
		alWrap((i + 1)),
		n,
		valtbl,
		blocks,
		tag0M,
		ci64M,
		cb1M,
		notB1M,
		defM,
		subst,
		next,
		tmpId,
		accKeep,
		nchgKeep,
	)
}

// Inverts br targets when branching on a tracked negated b1, then folds constant branches into jumps.
func xaAirOptLSrTerm(term any, notB1M any, cb1M any) any {
	t1 := func() any {
		if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br") && (alLen(notB1M) > 0)) {
			args := xaAirTermArgs(term)
			cOp := nth(0, args)
			if alEq(xaAirVOpTag(cOp), alSym("var")) {
				origC := alGet(notB1M, xaAirVOpArg1(cOp))
				if (origC == nil) {
					return term
				} else {
					return xaAirMkTerm(
						"br",
						[]any{origC, nth(2, args), nth(1, args)},
						xaAirTermSrc(term),
						xaAirTermAttrs(term),
					)
				}
			} else {
				return term
			}
		} else {
			return term
		}
	}()
	return xaAirOptCfoldTerm(t1, cb1M)
}

// Drives AIR-L strength reduction across blocks in RPO order while keeping alloc/fstore tracking block-local.
func xaAirOptLSrRpoLoop(rpo any, blocks any, valtbl any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, fit61M any, subst any, tmpId any, blksM any, cfgChg any, hasHcase any) any {
	if (rpo == nil) {
		return []any{subst, blksM, cfgChg, hasHcase}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		bparams := xaAirBlkParams(blk)
		insts := xaAirBlkInsts(blk)
		origTerm := xaAirBlkTerm(blk)
		battrs := xaAirBlkAttrs(blk)
		ir := xaAirOptLSrInsts(
			insts,
			0,
			alLen(insts),
			valtbl,
			blocks,
			tag0M,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			[]any{fit61M, nil, nil},
			tmpId,
			nil,
			nil,
		)
		ir1 := alTail(ir)
		nt0 := alHead(ir1)
		ir2 := alTail(ir1)
		nci := alHead(ir2)
		ir3 := alTail(ir2)
		ncb1 := alHead(ir3)
		ir4 := alTail(ir3)
		nnotb1 := alHead(ir4)
		ir5 := alTail(ir4)
		ndef := alHead(ir5)
		ir6 := alTail(ir5)
		nsubst := alHead(ir6)
		ir7 := alTail(ir6)
		nfit := alHead(ir7)
		ir8 := alTail(ir7)
		ntmp := alHead(ir8)
		ir9 := alTail(ir8)
		ichg := alHead(ir9)
		nhcase := alOr(hasHcase, func() any { return alHead(alTail(ir9)) })
		term0 := func() any { if (alLen(nsubst) == 0) { return origTerm }; return xaAirOptSubstTerm(origTerm, nsubst) }()
		nterm := xaAirOptLSrTerm(term0, nnotb1, ncb1)
		tchg := (!(alEq(nterm, term0)))
		bchg := alOr(ichg, func() any { return (!(alEq(nterm, origTerm))) })
		nblksM := func() any { if alTruthy(bchg) { return alPut(blksM, b, xaAirMkBlk(b, bname, bparams, nth(0, ir), nterm, battrs)) }; return blksM }()
		return xaAirOptLSrRpoLoop(
			alTail(rpo),
			blocks,
			valtbl,
			nt0,
			nci,
			ncb1,
			nnotb1,
			ndef,
			nfit,
			nsubst,
			ntmp,
			nblksM,
			alOr(cfgChg, func() any { return tchg }),
			nhcase,
		)
	}
}

// Runs AIR-L strength reduction with a precomputed has-hnd flag so RPO avoids re-scanning handler attrs.
// Returns (blocks changed rpo-pair has-hcase).
func xaAirOptLSrWithRpoOpt(blocks any, valtbl any, blkidx any, hasHnd any) any {
	nb := alLen(blocks)
	if (nb <= 0) {
		return []any{blocks, nil, nil, nil}
	} else {
		rpoPair := func() any { if (nb == 1) { return alCons([]any{0}, alPut(map[any]any{}, 0, 0)) }; return xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd) }()
		rpo := alHead(rpoPair)
		rr := xaAirOptLSrRpoLoop(
			rpo,
			blocks,
			valtbl,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			0,
			map[any]any{},
			nil,
			nil,
		)
		subst := nth(0, rr)
		blksM := nth(1, rr)
		cfgChg := nth(2, rr)
		hasHcase := nth(3, rr)
		if ((alLen(blksM) == 0) && (alLen(subst) == 0)) {
			return []any{blocks, nil, rpoPair, hasHcase}
		} else {
			blks0 := func() any { if (alLen(blksM) == 0) { return blocks }; return xaAirOptHMergeBlks(blocks, 0, nb, blksM, nil) }()
			allVis := (xaAirOptRnCount(alTail(rpoPair)) == nb)
			blks1 := func() any { if ((alLen(subst) == 0) || alTruthy(allVis)) { return blks0 }; return xaAirOptApplySubstBlks(blks0, 0, alLen(blks0), subst, nil) }()
			return []any{
				blks1,
				true,
				func() any { if alTruthy(cfgChg) { return nil }; return rpoPair }(),
				hasHcase,
			}
		}
	}
}

// Runs AIR-L strength reduction over a block vector, merges edited blocks, and applies deferred substitutions.
func xaAirOptLSrWithRpo(blocks any, valtbl any, blkidx any) any {
	nb := alLen(blocks)
	return xaAirOptLSrWithRpoOpt(
		blocks,
		valtbl,
		blkidx,
		func() any { if (nb <= 1) { return nil }; return xaAirOptHasHandlerP(blocks, 0, nb) }(),
	)
}

// Runs AIR-L strength reduction and algebraic simplification over raw block arrays, returning `(blocks . changed-p)`.
func xaAirOptLSrCore(blocks any, valtbl any, blkidx any) any {
	sr := xaAirOptLSrWithRpo(blocks, valtbl, blkidx)
	return alCons(nth(0, sr), nth(1, sr))
}

// Standalone AIR-L strength-reduction and algebraic-simplification pass on a function.
func xaAirOptLSr(fn any) any {
	sr := xaAirOptLSrCore(xaAirFnBlocks(fn), xaAirFnValtbl(fn), xaAirFnBlkidx(fn))
	if (alTail(sr) == nil) {
		return fn
	} else {
		return xaAirOptRebuildFn(fn, alHead(sr))
	}
}

// True when some entry block parameter of `ps` has type `"val"`.
// local
func xaAirPwfPtwValParamP(ps any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(alStr(xaAirVParamType(alHead(ps))), "val") {
		return true
	} else {
		return xaAirPwfPtwValParamP(alTail(ps))
	}
}

// Cheap AIR-H header screen matching `xa-air-ptw-analyze-fn` and `xa-air-ptw-forbid-attr-p` invariants.
// local
func xaAirPwfPtwEligP(fn any) any {
	nm := xaAirFnName(fn)
	nl := alLen(nm)
	at := xaAirFnAttrs(fn)
	bs := xaAirFnBlocks(fn)
	return alAnd(
		vecp(bs),
		func() any {
			return alAnd(
				(alLen(bs) >= 1),
				func() any {
					return alAnd(
						xaAirVHasAttrP(at, "loop-opt"),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(at, "entry")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(at, "wproof-calls")))),
												func() any {
													return alAnd(
														(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
														func() any {
															return alAnd(
																(!alTruthy(xaAirPtwForbidAttrP(fn))),
																func() any {
																	return alAnd(
																		(!((nl >= 5) && alTruthy(stringEqAt(nm, alWrap((nl - 5)), "__pwf")))),
																		func() any {
																			return xaAirPwfPtwValParamP(xaAirBlkParams(alVecRef(bs, 0)))
																		},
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
}

// Scan AIR-H instructions `i..n-1` for packed-vector FBIP writes and direct call or closure-capture targets.
// local
func xaAirPwfPtwScanInsts(insts any, i any, n any, fb any, cs any) any {
	if (i >= n) {
		return alCons(fb, cs)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		if alEqual(op, "call.rt") {
			k := xaAirPwfRtKind(xaAirVCalleeName(args))
			return xaAirPwfPtwScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				alOr(fb, func() any { return ((!(k == nil)) && (!(alEq(k, alSym("strbuf"))))) }),
				cs,
			)
		} else if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "h.clo.new")) {
			cn := xaAirVCalleeName(args)
			return xaAirPwfPtwScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				fb,
				func() any { if stringp(cn) { return alCons(cn, cs) }; return cs }(),
			)
		} else {
			return xaAirPwfPtwScanInsts(insts, alWrap((i + 1)), n, fb, cs)
		}
	}
}

// Scan AIR-H blocks `b..nb-1` for packed-vector FBIP writes and direct/tailcall/closure targets.
// local
func xaAirPwfPtwScanBlks(blks any, b any, nb any, fb any, cs any) any {
	if (b >= nb) {
		return alCons(fb, cs)
	} else {
		blk := alVecRef(blks, b)
		ins := xaAirBlkInsts(blk)
		ir := xaAirPwfPtwScanInsts(ins, 0, xaAirVNinsts(ins), fb, cs)
		term := xaAirBlkTerm(blk)
		cn := func() any { if ((!(term == nil)) && alTruthy(xaAirVCallOpP(alStr(xaAirTermOp(term))))) { return xaAirVCalleeName(xaAirTermArgs(term)) }; return nil }()
		return xaAirPwfPtwScanBlks(
			blks,
			alWrap((b + 1)),
			nb,
			alHead(ir),
			func() any { if stringp(cn) { return alCons(cn, alTail(ir)) }; return alTail(ir) }(),
		)
	}
}

// Record `caller` in the reverse-call adjacency map `rev` for each callee in `cs`.
// local
func xaAirPwfPtwAddRev(cs any, caller any, rev any) any {
	if (cs == nil) {
		return rev
	} else {
		c := alHead(cs)
		old := alGet(rev, c)
		return xaAirPwfPtwAddRev(
			alTail(cs),
			caller,
			alPut(rev, c, alCons(caller, func() any { if (old == nil) { return nil }; return old }())),
		)
	}
}

// Single-pass AIR-H module scan: builds `(all-names rev-calls fbip-seeds)` in O(insts).
// local
func xaAirPwfPtwScanAll(fns any, allM any, rev any, seeds any) any {
	if (fns == nil) {
		return []any{allM, rev, seeds}
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		am := alPut(allM, nm, true)
		if (!alTruthy(xaAirPwfPtwEligP(fn))) {
			return xaAirPwfPtwScanAll(alTail(fns), am, rev, seeds)
		} else {
			bs := xaAirFnBlocks(fn)
			sr := xaAirPwfPtwScanBlks(bs, 0, alLen(bs), nil, nil)
			return xaAirPwfPtwScanAll(
				alTail(fns),
				am,
				xaAirPwfPtwAddRev(alTail(sr), nm, rev),
				func() any { if alTruthy(alHead(sr)) { return alCons(nm, seeds) }; return seeds }(),
			)
		}
	}
}

// Reverse-call BFS from packed-vector FBIP seeds, excluding names whose `<name>__pwf` collides with `all-m` or `flm0`.
// local
func xaAirPwfPtwBfs(wl any, rev any, allM any, flm0 any, sel any) any {
	if (wl == nil) {
		return sel
	} else {
		x := alHead(wl)
		tw := alCat(x, "__pwf")
		if (alHas(sel, x) || alHas(allM, tw) || (!(xaSbGet(tw, flm0) == nil))) {
			return xaAirPwfPtwBfs(alTail(wl), rev, allM, flm0, sel)
		} else {
			return xaAirPwfPtwBfs(xaRevPrepend(alGet(rev, x), alTail(wl)), rev, allM, flm0, alPut(sel, x, true))
		}
	}
}

// Partition `fns` into `(ptw-fns . rest-fns)` by membership in `sel`, preserving module order.
// local
func xaAirPwfPtwPart(fns any, sel any, pacc any, racc any) any {
	if (fns == nil) {
		return alCons(reverse(pacc), reverse(racc))
	} else {
		fn := alHead(fns)
		if alHas(sel, xaAirFnName(fn)) {
			return xaAirPwfPtwPart(alTail(fns), sel, alCons(fn, pacc), racc)
		} else {
			return xaAirPwfPtwPart(alTail(fns), sel, pacc, alCons(fn, racc))
		}
	}
}

// True when unique-param list `pu` names a packed-vector base type (or external `!any`).
// local
func xaAirPwfPuPvecP(pu any) any {
	if (!pairp(pu)) {
		return nil
	} else {
		x := alHead(pu)
		if (stringp(x) &&
			(alEqual(x, "i64-vec") ||
				alEqual(x, "f64-vec") ||
				alEqual(x, "i32-vec") ||
				alEqual(x, "f32-vec") ||
				alEqual(x, "u8-vec") ||
				alEqual(x, "!any"))) {
			return true
		} else {
			return xaAirPwfPuPvecP(alTail(pu))
		}
	}
}

// True when any function in `ks` declares a packed-vector `!`-parameter in `utbl`.
// local
func xaAirPwfUtblKsP(ks any, utbl any) any {
	if (ks == nil) {
		return nil
	} else {
		ent := xaSbGetVal(alHead(ks), utbl)
		if (pairp(ent) && alTruthy(xaAirPwfPuPvecP(alHead(ent)))) {
			return true
		} else {
			return xaAirPwfUtblKsP(alTail(ks), utbl)
		}
	}
}

// True when `utbl` declares at least one packed-vector `!`-parameter (fast-skips `!strbuf`/`!vec`/`!map`-only modules).
func xaAirPwfUtblPvecP(utbl any) any {
	if (!alTruthy(xaUqUtblNonemptyP(utbl))) {
		return nil
	} else {
		return xaAirPwfUtblKsP(
			func() any { if alTruthy(xaSbHasP(" ?saw_fnmeta", utbl)) { return xaSbGetVal(" ?uq_pfns", utbl) }; return mapKeys(utbl) }(),
			utbl,
		)
	}
}

// Map of newly emitted twin names in `fns` (names absent from `all-m`), plus `nm -> fn` lookup from `pre`.
// local
func xaAirPwfPtwFnMap(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirPwfPtwFnMap(alTail(fns), alPut(acc, xaAirFnName(alHead(fns)), alHead(fns)))
	}
}

// Mark twin `nm` and every callee in `cs` that is also in `twm` as chained twins in `acc`.
// local
func xaAirPwfPtwMarkCs(cs any, nm any, twm any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		c := alHead(cs)
		return xaAirPwfPtwMarkCs(
			alTail(cs),
			nm,
			twm,
			func() any { if alHas(twm, c) { return alPut(alPut(acc, nm, true), c, true) }; return acc }(),
		)
	}
}

// Keep only twins participating in a multi-callee/recursive twin call edge (drops standalone single-fn self-loops).
// local
func xaAirPwfPtwChained(fns any, twm any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		if (!(alHas(twm, nm))) {
			return xaAirPwfPtwChained(alTail(fns), twm, acc)
		} else {
			bs := xaAirFnBlocks(fn)
			sr := xaAirPwfPtwScanBlks(bs, 0, alLen(bs), nil, nil)
			return xaAirPwfPtwChained(alTail(fns), twm, xaAirPwfPtwMarkCs(alTail(sr), nm, twm, acc))
		}
	}
}

// Keep wrapped originals for twins in `keep` (restoring unwrapped `prem` fns for dropped standalone twins) and tag
// kept twins with `("ipa-owner" orig)` for exact backtraces and `-g` symbols. Returns `(marked-fns . new-twins)`.
// local
func xaAirPwfPtwFilterMark(fns any, allM any, keep any, prem any, macc any, tacc any) any {
	if (fns == nil) {
		return alCons(reverse(macc), reverse(tacc))
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		if alHas(allM, nm) {
			return xaAirPwfPtwFilterMark(
				alTail(fns),
				allM,
				keep,
				prem,
				alCons(func() any { if alHas(keep, alCat(nm, "__pwf")) { return fn }; return alGet(prem, nm) }(), macc),
				tacc,
			)
		} else if (!(alHas(keep, nm))) {
			return xaAirPwfPtwFilterMark(alTail(fns), allM, keep, prem, macc, tacc)
		} else {
			at := xaAirFnAttrs(fn)
			nl := alLen(nm)
			fn1 := func() any {
				if ((xaAirVGetAttr(at, "ipa-owner") == nil) &&
					(nl > 5) &&
					alTruthy(stringEqAt(nm, alWrap((nl - 5)), "__pwf"))) {
					return xaAirMkFn(
						nm,
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						xaAirFnBlocks(fn),
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						alCons([]any{"ipa-owner", alSub(nm, 0, alWrap((nl - 5)))}, at),
					)
				} else {
					return fn
				}
			}()
			return xaAirPwfPtwFilterMark(alTail(fns), allM, keep, prem, alCons(fn1, macc), alCons(fn1, tacc))
		}
	}
}

// Set of newly emitted twin names in `fns` (names absent from `all-m`).
// local
func xaAirPwfPtwTwinSet(fns any, allM any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		nm := xaAirFnName(alHead(fns))
		return xaAirPwfPtwTwinSet(
			alTail(fns),
			allM,
			func() any { if alHas(allM, nm) { return acc }; return alPut(acc, nm, true) }(),
		)
	}
}

// Wrap pre-lowered AIR-L functions `lfns` with `'ptw-l` tags so fused M4b workers run only `xa-air-opt-l-fn-post`.
func xaAirPwfPtwTag(lfns any, acc any) any {
	if (lfns == nil) {
		return reverse(acc)
	} else {
		return xaAirPwfPtwTag(alTail(lfns), alCons(alCons(alSym("ptw-l"), alHead(lfns)), acc))
	}
}

// True for the `__xa_vec_lit` / `__xa_map_lit` heads that make a quoted pair a vector or map literal.
func xaQsMarkerP(hd any) any {
	return alAnd(
		symbolp(hd),
		func() any {
			return alAnd(
				(!(hd == nil)),
				func() any {
					return func() any {
						s := alStr(hd)
						return (alEqual(s, "__xa_vec_lit") || alEqual(s, "__xa_map_lit"))
					}()
				},
			)
		},
	)
}

// Route a module with pending W-proof proposals or `-O2` packed-vector `!` signatures through AIR-H lowering and
// `xa-air-m4b-finish-hmod-par` so `xa-air-wproof-certify-fns-opt`, closed-world `mod-local` IPA, and `xa-air-pwf-ptw-par-prep` all run.
func xaAirM4bWproofRoute(cmod any, topFn any, prof any, chk any) any {
	sr := xaAirLScanCmod(cmod, topFn, nil)
	sigs := func() any { if alTruthy(xaAirErrP(sr)) { return func() any { panic(alTail(sr)) }() }; return nth(0, alTail(sr)) }()
	hd := xaAirM4bLowerDefsPar(nth(1, alTail(sr)), sigs, topFn, xaAirLCmodPureCloP(cmod, true))
	hf0 := func() any {
		if (alTruthy(xaCmodO2P(cmod)) &&
			(!(alTruthy(xaAirM4bNoInlineP(cmod, prof)))) &&
			(!alTruthy(xaAirWproofModuleProposalsP(cmod)))) {
			return xaAirOptHKnownCloLocal(alHead(hd))
		} else {
			return alHead(hd)
		}
	}()
	hf := xaAirLTagModLocals(hf0, cmod, topFn, nil)
	return xaAirM4bFinishHmodPar(cmod, topFn, prof, hf, alTail(hd), chk)
}

// Record all `var` names appearing in operand list `ops` into `used-m`.
// local
func xaAirDbpMarkOps(ops any, usedM any) any {
	if (ops == nil) {
		return usedM
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("var")) {
			return xaAirDbpMarkOps(alTail(ops), alPut(usedM, xaAirVOpArg1(op), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirDbpMarkOps(xaAppendFast(nth(2, op), alTail(ops)), usedM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirDbpMarkOps(alCons(nth(2, op), alTail(ops)), usedM)
		} else {
			return xaAirDbpMarkOps(alTail(ops), usedM)
		}
	}
}

// Collect any block target referenced inside an instruction operand (e.g. `h.catch.enter`) into `inst-tgt-m`.
// local
func xaAirDbpInstTgtsOps(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			return xaAirDbpInstTgtsOps(
				xaAppendFast(nth(2, op), alTail(ops)),
				alPut(m, alStr(xaAirVOpArg1(op)), true),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirDbpInstTgtsOps(alCons(nth(2, op), alTail(ops)), m)
		} else {
			return xaAirDbpInstTgtsOps(alTail(ops), m)
		}
	}
}

// Scan all instructions of `blks` collecting instruction-referenced block names into `m`.
// local
func xaAirDbpInstTgtsBlks(blks any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		m1 := xaAirDbpInstTgtsIs(insts, 0, alLen(insts), m)
		return xaAirDbpInstTgtsBlks(blks, alWrap((b + 1)), nb, m1)
	}
}

// Scan instructions `i..n-1` for instruction-level `blk-ref` targets.
// local
func xaAirDbpInstTgtsIs(insts any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirDbpInstTgtsIs(
			insts,
			alWrap((i + 1)),
			n,
			xaAirDbpInstTgtsOps(xaAirInstArgs(alVecRef(insts, i)), m),
		)
	}
}

// Mark every string/symbol name referenced inside relational `facts` (e.g. `len-of`, `len-lin`) as used.
// local
func xaAirDbpMarkFacts(stk any, usedM any) any {
	if (stk == nil) {
		return usedM
	} else {
		x := alHead(stk)
		r := alTail(stk)
		if stringp(x) {
			return xaAirDbpMarkFacts(r, alPut(usedM, x, true))
		} else if (symbolp(x) && (!(x == nil))) {
			return xaAirDbpMarkFacts(r, alPut(usedM, alStr(x), true))
		} else if pairp(x) {
			return xaAirDbpMarkFacts(alCons(alHead(x), alCons(alTail(x), r)), usedM)
		} else {
			return xaAirDbpMarkFacts(r, usedM)
		}
	}
}

// Mark all var names in `insts` args and relational facts.
// local
func xaAirDbpMarkInsts(insts any, i int64, n int64, usedM any) any {
	if (i >= n) {
		return usedM
	} else {
		ins := alVecRef(insts, i)
		__th_1 := usedM
		__th_2 := xaAirDbpMarkOps(xaAirInstArgs(ins), __th_1)
		__th_3 := xaAirDbpMarkFacts(xaAirInstFacts(ins), __th_2)
		return xaAirDbpMarkInsts(insts, alWrap((i + 1)), n, __th_3)
	}
}

// Mark param facts of `ps` into `used-m`.
// local
func xaAirDbpMarkPfacts(ps any, usedM any) any {
	if (ps == nil) {
		return usedM
	} else {
		return xaAirDbpMarkPfacts(alTail(ps), xaAirDbpMarkFacts(xaAirVParamFacts(alHead(ps)), usedM))
	}
}

// Record non-self-identity uses of `blk-ref` args: passing `(var pn)` to param `pn` of `tbi` is self-only.
// local
func xaAirDbpMarkBref(targs any, bps any, usedM any) any {
	if (targs == nil) {
		return usedM
	} else {
		a := alHead(targs)
		pn := func() any { if pairp(bps) { return xaAirVParamName(alHead(bps)) }; return nil }()
		selfId := ((!(pn == nil)) && alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pn))
		return xaAirDbpMarkBref(
			alTail(targs),
			func() any { if pairp(bps) { return alTail(bps) }; return nil }(),
			func() any { if alTruthy(selfId) { return usedM }; return xaAirDbpMarkOps([]any{a}, usedM) }(),
		)
	}
}

// Record non-self-identity var uses across terminator operands `ops`.
// local
func xaAirDbpMarkTerm(ops any, blkidx any, blks any, usedM any) any {
	if (ops == nil) {
		return usedM
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			tbi := alGet(blkidx, alStr(xaAirVOpArg1(op)))
			bps := func() any { if (tbi == nil) { return nil }; return xaAirBlkParams(alVecRef(blks, tbi)) }()
			return xaAirDbpMarkTerm(alTail(ops), blkidx, blks, xaAirDbpMarkBref(nth(2, op), bps, usedM))
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirDbpMarkTerm(alCons(nth(2, op), alTail(ops)), blkidx, blks, usedM)
		} else {
			return xaAirDbpMarkTerm(alTail(ops), blkidx, blks, xaAirDbpMarkOps([]any{op}, usedM))
		}
	}
}

// Collect all variables with at least one real (non-self-identity) use across `blks` (including relational facts).
// local
func xaAirDbpUsedBlks(blks any, b int64, nb int64, blkidx any, usedM any) any {
	if (b >= nb) {
		return usedM
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		u0 := xaAirDbpMarkPfacts(xaAirBlkParams(blk), usedM)
		u1 := xaAirDbpMarkInsts(insts, 0, alLen(insts), u0)
		tm := xaAirBlkTerm(blk)
		u2 := func() any { if (tm == nil) { return u1 }; return xaAirDbpMarkTerm(xaAirTermArgs(tm), blkidx, blks, u1) }()
		return xaAirDbpUsedBlks(blks, alWrap((b + 1)), nb, blkidx, u2)
	}
}

// Build map `bname -> keep-bool-list` for non-entry, non-handler, non-inst-targeted blocks with >= 1 dead self-only param.
// local
func xaAirDbpPlan(blks any, b int64, nb int64, usedM any, instTgts any, dropM any) any {
	if (b >= nb) {
		return dropM
	} else {
		blk := alVecRef(blks, b)
		bn := alStr(xaAirBlkName(blk))
		bps := xaAirBlkParams(blk)
		if ((bps == nil) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(instTgts, bn)) {
			return xaAirDbpPlan(blks, alWrap((b + 1)), nb, usedM, instTgts, dropM)
		} else {
			kr := xaAirDbpKeepList(bps, usedM, nil, nil)
			return xaAirDbpPlan(
				blks,
				alWrap((b + 1)),
				nb,
				usedM,
				instTgts,
				func() any { if alTruthy(alTail(kr)) { return alPut(dropM, bn, alHead(kr)) }; return dropM }(),
			)
		}
	}
}

// Build parallel keep-flags list for `ps` against `used-m`.
// local
func xaAirDbpKeepList(ps any, usedM any, acc any, anyDrop any) any {
	if (ps == nil) {
		return alCons(reverse(acc), anyDrop)
	} else {
		k := (!(alGet(usedM, xaAirVParamName(alHead(ps))) == nil))
		return xaAirDbpKeepList(
			alTail(ps),
			usedM,
			alCons(k, acc),
			alOr(anyDrop, func() any { return (!alTruthy(k)) }),
		)
	}
}

// Filter list `xs` by parallel boolean list `ks`.
// local
func xaAirDbpFilter(xs any, ks any, acc any) any {
	if ((xs == nil) || (ks == nil)) {
		return reverse(acc)
	} else {
		return xaAirDbpFilter(
			alTail(xs),
			alTail(ks),
			func() any { if alTruthy(alHead(ks)) { return alCons(alHead(xs), acc) }; return acc }(),
		)
	}
}

// Rewrite one `blk-ref` operand according to `drop-m`, returning `(op1 . chg)`.
// local
func xaAirDbpRwBref(op any, dropM any) any {
	tbn := alStr(xaAirVOpArg1(op))
	ks := alGet(dropM, tbn)
	if (ks == nil) {
		return alCons(op, nil)
	} else {
		return alCons([]any{alSym("blk-ref"), xaAirVOpArg1(op), xaAirDbpFilter(nth(2, op), ks, nil)}, true)
	}
}

// Rewrite `blk-ref`/`sw-arm` edge arg lists according to `drop-m`.
// local
func xaAirDbpRwOps(ops any, dropM any, acc any, chg any) any {
	if (ops == nil) {
		return alCons(reverse(acc), chg)
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			rr := xaAirDbpRwBref(op, dropM)
			return xaAirDbpRwOps(
				alTail(ops),
				dropM,
				alCons(alHead(rr), acc),
				alOr(chg, func() any { return alTail(rr) }),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			rr := func() any { if alEq(xaAirVOpTag(nth(2, op)), alSym("blk-ref")) { return xaAirDbpRwBref(nth(2, op), dropM) }; return alCons(nth(2, op), nil) }()
			return xaAirDbpRwOps(
				alTail(ops),
				dropM,
				alCons(func() any { if alTruthy(alTail(rr)) { return []any{alSym("sw-arm"), nth(1, op), alHead(rr)} }; return op }(), acc),
				alOr(chg, func() any { return alTail(rr) }),
			)
		} else {
			return xaAirDbpRwOps(alTail(ops), dropM, alCons(op, acc), chg)
		}
	}
}

// Drop unused self-only block parameters (like loop-invariant `c_lh0` copied by LICM) to free live registers.
func xaAirOptDropDeadBpFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if (nb <= 1) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		instTgts := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
		usedM := xaAirDbpUsedBlks(blks, 0, nb, blkidx, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
		dropM := xaAirDbpPlan(blks, 1, nb, usedM, instTgts, map[any]any{})
		if (alLen(dropM) == 0) {
			return fn
		} else {
			nblks := xaAirDbpRwBlks(blks, 0, nb, dropM, nil)
			return xaAirOptRebuildFn(fn, nblks)
		}
	}
}

// Rebuild all blocks applying `drop-m` to block params and terminator edges.
// local
func xaAirDbpRwBlks(blks any, b int64, nb int64, dropM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		bn := alStr(xaAirBlkName(blk))
		ks := alGet(dropM, bn)
		nbp := func() any { if (ks == nil) { return xaAirBlkParams(blk) }; return xaAirDbpFilter(xaAirBlkParams(blk), ks, nil) }()
		tm := xaAirBlkTerm(blk)
		tr := func() any { if (tm == nil) { return alCons(nil, nil) }; return xaAirDbpRwOps(xaAirTermArgs(tm), dropM, nil, nil) }()
		ntm := func() any { if alTruthy(alTail(tr)) { return xaAirMkTerm(xaAirTermOp(tm), alHead(tr), xaAirTermSrc(tm), xaAirTermAttrs(tm)) }; return tm }()
		return xaAirDbpRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			dropM,
			alCons(func() any { if ((!(ks == nil)) || alTruthy(alTail(tr))) { return xaAirMkBlk(b, xaAirBlkName(blk), nbp, xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk)) }; return blk }(), acc),
		)
	}
}

// Collect incoming edges to target block `hname`: returns list of `(from-bid . arg-at-pos)`.
func xaAirUivInEdges(blks any, b int64, nb int64, hname any, pos int64, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		return xaAirUivInEdges(blks, alWrap((b + 1)), nb, hname, pos, xaAirUivInOps(targs, b, hname, pos, acc))
	}
}

// Collect incoming edges to target block `hname` from terminator operands `ops`.
// local
func xaAirUivInOps(ops any, b int64, hname any, pos int64, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(op)), hname)) {
			return xaAirUivInOps(alTail(ops), b, hname, pos, alCons(alCons(b, nth(pos, nth(2, op))), acc))
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirUivInOps(alCons(nth(2, op), alTail(ops)), b, hname, pos, acc)
		} else {
			return xaAirUivInOps(alTail(ops), b, hname, pos, acc)
		}
	}
}

// True when `vn` is defined inside `blks` with a single `l.val.bits` instruction of a `val (fix)` value,
// or is a constant immediate multiple of 8 (proven fit61).
// local
func xaAirUivFixBitsP(opnd any, valtbl any, blks any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		return (numberp(k) &&
			(!f64p(k)) &&
			(alMod(k, 8) == 0) &&
			(k >= -4611686018427387904) &&
			(k <= 4611686018427387903))
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(opnd)
		site := xaAirOptLicmSite(vn, valtbl, blks)
		return alAnd(
			(!(site == nil)),
			func() any {
				return alAnd(
					(!(nth(1, site) == nil)),
					func() any {
						return func() any {
							ins := nth(1, site)
							args := xaAirInstArgs(ins)
							return alAnd(
								alEqual(alStr(xaAirInstOp(ins)), "l.val.bits"),
								func() any {
									return alAnd(
										pairp(args),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(alHead(args)), alSym("var")),
												func() any {
													return xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(alHead(args)), valtbl), "fix")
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
	} else {
		return nil
	}
}

// Scan all uses of `iv` and `iv-bits` across `blks` to verify strict unbox eligibility;
// returns `(list (add-var . step-op) sub8-list cmps sars)` or nil.
// local
func xaAirUivCheckUses(blks any, nb int64, iv any, ivBits any, backVar any, valtbl any) any {
	return xaAirUivChkBlks(blks, 0, nb, iv, ivBits, backVar, valtbl, nil, nil, nil, nil)
}

// Walk blocks `b..nb-1` checking all instruction and terminator uses of `iv` and `iv-bits`.
// local
func xaAirUivChkBlks(blks any, b int64, nb int64, iv any, ivBits any, backVar any, valtbl any, stepOp any, sub8M any, cmps any, sars any) any {
	if (b >= nb) {
		if ((!(stepOp == nil)) && (pairp(sub8M) || pairp(sars))) {
			return []any{stepOp, sub8M, cmps, sars}
		} else {
			return nil
		}
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		ir := xaAirUivChkInsts(
			insts,
			0,
			alLen(insts),
			iv,
			ivBits,
			backVar,
			valtbl,
			blks,
			stepOp,
			sub8M,
			cmps,
			sars,
		)
		if (ir == nil) {
			return nil
		} else {
			tm := xaAirBlkTerm(blk)
			targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			if alTruthy(xaAirUivOpsMentionP(targs, iv, ivBits)) {
				return nil
			} else {
				return xaAirUivChkBlks(
					blks,
					alWrap((b + 1)),
					nb,
					iv,
					ivBits,
					backVar,
					valtbl,
					nth(0, ir),
					nth(1, ir),
					nth(2, ir),
					nth(3, ir),
				)
			}
		}
	}
}

// True when operand list `ops` references variable `v1` or `v2` (recursing into `blk-ref`/`sw-arm`).
// local
func xaAirUivOpsMentionP(ops any, v1 any, v2 any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) &&
		(alEqual(xaAirVOpArg1(alHead(ops)), v1) || alEqual(xaAirVOpArg1(alHead(ops)), v2))) {
		return true
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) {
		return xaAirUivOpsMentionP(xaAppendFast(nth(2, alHead(ops)), alTail(ops)), v1, v2)
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) {
		return xaAirUivOpsMentionP(alCons(nth(2, alHead(ops)), alTail(ops)), v1, v2)
	} else {
		return xaAirUivOpsMentionP(alTail(ops), v1, v2)
	}
}

// Classify every instruction use of `iv` and `iv-bits` in `insts[i..n)`, failing closed on any unknown use.
// local
func xaAirUivChkInsts(insts any, i int64, n int64, iv any, ivBits any, backVar any, valtbl any, blks any, stepOp any, sub8M any, cmps any, sars any) any {
	if (i >= n) {
		return []any{stepOp, sub8M, cmps, sars}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		hasIv := xaAirUivOpsMentionP(args, iv, "__none__")
		hasB := xaAirUivOpsMentionP(args, ivBits, "__none__")
		if ((!alTruthy(hasIv)) && (!alTruthy(hasB))) {
			return xaAirUivChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				backVar,
				valtbl,
				blks,
				stepOp,
				sub8M,
				cmps,
				sars,
			)
		} else if (alTruthy(hasIv) &&
			(!alTruthy(hasB)) &&
			alTruthy(one) &&
			alEqual(d0, ivBits) &&
			alEqual(op, "l.val.bits")) {
			return xaAirUivChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				backVar,
				valtbl,
				blks,
				stepOp,
				sub8M,
				cmps,
				sars,
			)
		} else if alTruthy(hasIv) {
			return nil
		} else if (alTruthy(one) &&
			(alEqual(op, "l.gt") || alEqual(op, "l.ge") || alEqual(op, "l.lt") || alEqual(op, "l.le")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, args)), ivBits) &&
			alTruthy(xaAirUivFixBitsP(nth(1, args), valtbl, blks))) {
			return xaAirUivChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				backVar,
				valtbl,
				blks,
				stepOp,
				sub8M,
				alCons(alCons(d0, nth(1, args)), cmps),
				sars,
			)
		} else if (alTruthy(one) &&
			((alEqual(op, "l.sub") &&
					pairp(args) &&
					pairp(alTail(args)) &&
					alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, args)), ivBits) &&
					alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
					(xaAirVOpArg1(nth(1, args)) == 8)) ||
				(alEqual(op, "l.add") &&
					pairp(args) &&
					pairp(alTail(args)) &&
					alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, args)), ivBits) &&
					alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, args)), ivBits)))) {
			return xaAirUivChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				backVar,
				valtbl,
				blks,
				stepOp,
				alCons(alCons(d0, func() any { if alEqual(op, "l.add") { return alSym("dbl") }; return alSym("sub1") }()), sub8M),
				cmps,
				sars,
			)
		} else if (alTruthy(one) &&
			alEqual(op, "l.sar") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, args)), ivBits) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			(xaAirVOpArg1(nth(1, args)) == 3)) {
			return xaAirUivChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				backVar,
				valtbl,
				blks,
				stepOp,
				sub8M,
				cmps,
				alCons(d0, sars),
			)
		} else if (alTruthy(one) &&
			(alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			(stepOp == nil) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, args)), ivBits) &&
			alTruthy(xaAirUivFixBitsP(nth(1, args), valtbl, blks)) &&
			alTruthy(func() any {
				bsite := xaAirOptLicmSite(backVar, valtbl, blks)
				return ((!(bsite == nil)) &&
					(!(nth(1, bsite) == nil)) &&
					alEqual(alStr(xaAirInstOp(nth(1, bsite))), "l.fix.word") &&
					pairp(xaAirInstArgs(nth(1, bsite))) &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(nth(1, bsite)))), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(nth(1, bsite)))), d0))
			}())) {
			return xaAirUivChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				backVar,
				valtbl,
				blks,
				alCons(d0, nth(1, args)),
				sub8M,
				cmps,
				sars,
			)
		} else {
			return nil
		}
	}
}

// Lookup `vn` in `sub8-m` alist `((name . kind) ...)`, returning `'sub1`/`'dbl` or nil.
// local
func xaAirUivSub8Kind(vn any, sub8M any) any {
	if (sub8M == nil) {
		return nil
	} else if alEqual(alHead(alHead(sub8M)), vn) {
		return alTail(alHead(sub8M))
	} else {
		return xaAirUivSub8Kind(vn, alTail(sub8M))
	}
}

// local
func xaAirUivSub8Names(sub8M any, acc any) any {
	if (sub8M == nil) {
		return acc
	} else {
		return xaAirUivSub8Names(alTail(sub8M), alCons(alHead(alHead(sub8M)), acc))
	}
}

// Verify that every use of each `sub8` temp in `sub8-m` is strictly `(l.sar sub8 3)` (no other uses).
// local
func xaAirUivCheckSub8s(blks any, b int64, nb int64, sub8M any, sarM any) any {
	if (b >= nb) {
		return sarM
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirUivChkSub8Insts(insts, 0, alLen(insts), sub8M, sarM)
		if (r == nil) {
			return nil
		} else {
			tm := xaAirBlkTerm(blk)
			targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			if alTruthy(xaAirUivAnyInOpsP(targs, xaAirUivSub8Names(sub8M, nil))) {
				return nil
			} else {
				return xaAirUivCheckSub8s(blks, alWrap((b + 1)), nb, sub8M, r)
			}
		}
	}
}

// True when any variable name in list `vs` appears in operand list `ops`.
// local
func xaAirUivAnyInOpsP(ops any, vs any) any {
	if (vs == nil) {
		return nil
	} else if alTruthy(xaAirUivOpsMentionP(ops, alHead(vs), "__none__")) {
		return true
	} else {
		return xaAirUivAnyInOpsP(ops, alTail(vs))
	}
}

// Verify every use of `sub8-m` variables in `insts[i..n)` is `(l.sar sub8 3)` and record dsts in `sar-m`.
// local
func xaAirUivChkSub8Insts(insts any, i int64, n int64, sub8M any, sarM any) any {
	if (i >= n) {
		return sarM
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		snames := xaAirUivSub8Names(sub8M, nil)
		if (!(alTruthy(xaAirUivAnyInOpsP(args, snames)))) {
			return xaAirUivChkSub8Insts(insts, alWrap((i + 1)), n, sub8M, sarM)
		} else if (pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(op, "l.sar") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			(!(xaAirUivSub8Kind(xaAirVOpArg1(nth(0, args)), sub8M) == nil)) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
			(xaAirVOpArg1(nth(1, args)) == 3)) {
			return xaAirUivChkSub8Insts(
				insts,
				alWrap((i + 1)),
				n,
				sub8M,
				alPut(sarM, xaAirVDstName(alHead(dsts)), xaAirUivSub8Kind(xaAirVOpArg1(nth(0, args)), sub8M)),
			)
		} else {
			return nil
		}
	}
}

// Count total mentions of `vn` across operand list `ops` (recursing into `blk-ref`/`sw-arm`).
// local
func xaAirUivCountOps(ops any, vn any, acc int64) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(op), vn)) {
			return xaAirUivCountOps(alTail(ops), vn, alWrap((acc + 1)))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirUivCountOps(xaAppendFast(nth(2, op), alTail(ops)), vn, acc)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirUivCountOps(alCons(nth(2, op), alTail(ops)), vn, acc)
		} else {
			return xaAirUivCountOps(alTail(ops), vn, acc)
		}
	}
}

// Verify `vn` has zero instruction uses (except optionally `allow-dst`) and exact required terminator count `want-tc`.
// local
func xaAirUivSingleUseP(blks any, b int64, nb int64, vn any, allowDst any, wantTc int64, tc int64) any {
	if (b >= nb) {
		return (tc == wantTc)
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		if (!(alTruthy(xaAirUivSuInsts(insts, 0, alLen(insts), vn, allowDst)))) {
			return nil
		} else {
			tm := xaAirBlkTerm(blk)
			addC := func() any { if (tm == nil) { return 0 }; return xaAirUivCountOps(xaAirTermArgs(tm), vn, 0) }()
			if (alWrap((tc + addC)) > wantTc) {
				return nil
			} else {
				return xaAirUivSingleUseP(blks, alWrap((b + 1)), nb, vn, allowDst, wantTc, alWrap((tc + addC)))
			}
		}
	}
}

// Verify no instruction in `insts[i..n)` uses `vn` except optionally the single instruction defining `allow-dst`.
// local
func xaAirUivSuInsts(insts any, i int64, n int64, vn any, allowDst any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (alTruthy(xaAirUivOpsMentionP(xaAirInstArgs(ins), vn, "__none__")) &&
			((allowDst == nil) || (!(alEqual(d0, allowDst))))) {
			return nil
		} else {
			return xaAirUivSuInsts(insts, alWrap((i + 1)), n, vn, allowDst)
		}
	}
}

// Extract proven `(lo . hi)` untagged integer range for a `step-src` (`imm`, `pre-val`, `pre-bits`), or nil.
// local
func xaAirUivSrcRng(src any, valtbl any) any {
	if alEq(alHead(src), alSym("imm")) {
		return alCons(alTail(src), alTail(src))
	} else if (alEq(alHead(src), alSym("pre-val")) && alEq(xaAirVOpTag(alTail(src)), alSym("var"))) {
		return xaAirOptKbParamRng(xaAirVValFacts(xaAirVOpArg1(alTail(src)), valtbl))
	} else {
		return nil
	}
}

// True when alist `sub8-m` contains any `'dbl` `(l.add iv-bits iv-bits)` entry.
// local
func xaAirUivHasDblP(sub8M any) any {
	if (sub8M == nil) {
		return nil
	} else if alEq(alTail(alHead(sub8M)), alSym("dbl")) {
		return true
	} else {
		return xaAirUivHasDblP(alTail(sub8M))
	}
}

// Prove zero 61-bit wraparound for `iv - 1`, `iv + step`, `iv - step`, and (when `has-dbl`) 64-bit `2 * (iv * 8)` (`|iv| <= 2^59 - 1`).
// local
func xaAirUivNowrapP(ivFs any, stepSrc any, valtbl any, hasDbl any) any {
	ir := xaAirOptKbParamRng(ivFs)
	sr := xaAirUivSrcRng(stepSrc, valtbl)
	return (pairp(ir) &&
		pairp(sr) &&
		((alHead(ir) - 1) >= -576460752303423488) &&
		((alHead(ir) + alHead(sr)) >= -576460752303423488) &&
		((alTail(ir) + alTail(sr)) <= 576460752303423487) &&
		((alHead(ir) - alTail(sr)) >= -576460752303423488) &&
		((alTail(ir) - alHead(sr)) <= 576460752303423487) &&
		((!alTruthy(hasDbl)) ||
			((alHead(ir) >= -576460752303423487) && (alTail(ir) <= 576460752303423487))))
}

// True when `opnd` is loop-invariant wrt loop header `hbid` (defined in `pre-bid` or an immediate, or `l.val.bits` of a
// loop-invariant block param passed unchanged on the back-edge!).
// local
func xaAirUivInvSrc(opnd any, preBid any, hbid any, blks any, valtbl any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		return alCons(alSym("imm"), alDiv(xaAirVOpArg1(opnd), 8))
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(opnd)
		site := xaAirOptLicmSite(vn, valtbl, blks)
		if ((site == nil) || (nth(1, site) == nil)) {
			return nil
		} else {
			ins := nth(1, site)
			srcOp := alHead(xaAirInstArgs(ins))
			sbid := nth(0, site)
			if (!(alEq(xaAirVOpTag(srcOp), alSym("var")))) {
				return nil
			} else if (sbid == preBid) {
				return alCons(alSym("pre-bits"), vn)
			} else {
				svn := xaAirVOpArg1(srcOp)
				hblk := alVecRef(blks, hbid)
				hps := xaAirBlkParams(hblk)
				idx := xaAirUivBpIdx(hps, svn, 0)
				if (idx < 0) {
					return nil
				} else {
					eds := xaAirUivInEdges(blks, 0, alLen(blks), alStr(xaAirBlkName(hblk)), idx, nil)
					if ((xaListLen(eds) == 2) &&
						(alHead(nth(0, eds)) == preBid) &&
						alEq(xaAirVOpTag(alTail(nth(1, eds))), alSym("var")) &&
						alEqual(xaAirVOpArg1(alTail(nth(1, eds))), svn)) {
						return alCons(alSym("pre-val"), alTail(nth(0, eds)))
					} else {
						return nil
					}
				}
			}
		}
	} else {
		return nil
	}
}

// Return 0-based index of parameter `nm` in `ps`, or -1 if absent.
// local
func xaAirUivBpIdx(ps any, nm any, i int64) any {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), nm) {
		return i
	} else {
		return xaAirUivBpIdx(alTail(ps), nm, alWrap((i + 1)))
	}
}

// Emit preheader untagging `(val -> bits -> sar 3)` for a loop-invariant `inv-src`, returning `(opnd . insts-rev)`.
// local
func xaAirUivEmitPre(src any, pfx any, preRev any) any {
	if alEq(alHead(src), alSym("imm")) {
		return alCons([]any{alSym("imm-i"), alTail(src)}, preRev)
	} else if alEq(alHead(src), alSym("pre-bits")) {
		un := alCat(pfx, "_u")
		i1 := xaAirMkInst(
			[]any{[]any{un, "i64"}},
			"l.sar",
			[]any{[]any{alSym("var"), alTail(src)}, []any{alSym("imm-i"), 3}},
			nil,
			nil,
			nil,
		)
		return alCons([]any{alSym("var"), un}, alCons(i1, preRev))
	} else {
		bn := alCat(pfx, "_b")
		un := alCat(pfx, "_u")
		i1 := xaAirMkInst([]any{[]any{bn, "i64"}}, "l.val.bits", []any{alTail(src)}, nil, nil, nil)
		i2 := xaAirMkInst(
			[]any{[]any{un, "i64"}},
			"l.sar",
			[]any{[]any{alSym("var"), bn}, []any{alSym("imm-i"), 3}},
			nil,
			nil,
			nil,
		)
		return alCons([]any{alSym("var"), un}, alCons(i2, alCons(i1, preRev)))
	}
}

// Rewrite instructions of one block for unboxed IV `iv_u`.
// local
func xaAirUivRwInsts(insts any, i int64, n int64, ivBits any, ivU any, addVar any, stepU any, backVar any, sub8M any, sarM any, cmpM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (alTruthy(one) &&
			(alEqual(d0, ivBits) || alEqual(d0, backVar) || (!(xaAirUivSub8Kind(d0, sub8M) == nil)))) {
			return xaAirUivRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				addVar,
				stepU,
				backVar,
				sub8M,
				sarM,
				cmpM,
				acc,
			)
		} else if (alTruthy(one) && alEqual(d0, addVar)) {
			nins := xaAirMkInst(
				dsts,
				xaAirInstOp(ins),
				[]any{[]any{alSym("var"), ivU}, stepU},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirUivRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				addVar,
				stepU,
				backVar,
				sub8M,
				sarM,
				cmpM,
				alCons(nins, acc),
			)
		} else if (alTruthy(one) && (!(alGet(sarM, d0) == nil))) {
			sk := alGet(sarM, d0)
			nins := func() any {
				if alEq(sk, alSym("id")) {
					return xaAirMkInst(
						dsts,
						"l.or",
						[]any{[]any{alSym("var"), ivU}, []any{alSym("imm-i"), 0}},
						nil,
						xaAirInstSrc(ins),
						nil,
					)
				} else if alEq(sk, alSym("dbl")) {
					return xaAirMkInst(
						dsts,
						"l.add",
						[]any{[]any{alSym("var"), ivU}, []any{alSym("var"), ivU}},
						nil,
						xaAirInstSrc(ins),
						nil,
					)
				} else {
					return xaAirMkInst(
						dsts,
						"l.sub",
						[]any{[]any{alSym("var"), ivU}, []any{alSym("imm-i"), 1}},
						nil,
						xaAirInstSrc(ins),
						nil,
					)
				}
			}()
			return xaAirUivRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				addVar,
				stepU,
				backVar,
				sub8M,
				sarM,
				cmpM,
				alCons(nins, acc),
			)
		} else if (alTruthy(one) && (!(alGet(cmpM, d0) == nil))) {
			nins := xaAirMkInst(
				dsts,
				xaAirInstOp(ins),
				[]any{[]any{alSym("var"), ivU}, alGet(cmpM, d0)},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirUivRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				addVar,
				stepU,
				backVar,
				sub8M,
				sarM,
				cmpM,
				alCons(nins, acc),
			)
		} else {
			return xaAirUivRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				addVar,
				stepU,
				backVar,
				sub8M,
				sarM,
				cmpM,
				alCons(ins, acc),
			)
		}
	}
}

// Replace element at 0-based index `pos` in list `xs` with `v`.
func xaAirUivSetNth(xs any, pos int64, v any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pos == 0) {
		return xaAirUivSetNth(alTail(xs), -1, v, alCons(v, acc))
	} else {
		return xaAirUivSetNth(alTail(xs), alWrap((pos - 1)), v, alCons(alHead(xs), acc))
	}
}

// Rewrite terminator `tm` replacing arg `pos` on edges targeting `hname` with `new-op`.
// local
func xaAirUivRwTerm(tm any, hname any, pos int64, newOp any) any {
	if (tm == nil) {
		return tm
	} else {
		return xaAirMkTerm(
			xaAirTermOp(tm),
			xaAirUivRwTops(xaAirTermArgs(tm), hname, pos, newOp, nil),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
	}
}

// Replace arg `pos` in one `blk-ref` targeting `hname` with `new-op`.
// local
func xaAirUivRwOneBref(op any, hname any, pos int64, newOp any) any {
	if (alEq(xaAirVOpTag(op), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(op)), hname)) {
		return []any{alSym("blk-ref"), xaAirVOpArg1(op), xaAirUivSetNth(nth(2, op), pos, newOp, nil)}
	} else {
		return op
	}
}

// Rewrite terminator operand list `ops` updating edges targeting `hname`.
// local
func xaAirUivRwTops(ops any, hname any, pos int64, newOp any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			return xaAirUivRwTops(
				alTail(ops),
				hname,
				pos,
				newOp,
				alCons(xaAirUivRwOneBref(op, hname, pos, newOp), acc),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirUivRwTops(
				alTail(ops),
				hname,
				pos,
				newOp,
				alCons([]any{alSym("sw-arm"), nth(1, op), xaAirUivRwOneBref(nth(2, op), hname, pos, newOp)}, acc),
			)
		} else {
			return xaAirUivRwTops(alTail(ops), hname, pos, newOp, alCons(op, acc))
		}
	}
}

// Collect all variable names referenced inside relational facts across `fn` (params + insts).
func xaAirUivFactRefs(fn any, blks any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		__th_1 := acc
		__th_2 := xaAirDbpMarkPfacts(xaAirBlkParams(blk), __th_1)
		__th_3 := xaAirUivFactRefsIs(insts, 0, alLen(insts), __th_2)
		return xaAirUivFactRefs(fn, blks, alWrap((b + 1)), nb, __th_3)
	}
}

// Mark all strings/symbols inside instruction facts of `insts[i..n)` into `acc`.
// local
func xaAirUivFactRefsIs(insts any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirUivFactRefsIs(
			insts,
			alWrap((i + 1)),
			n,
			xaAirDbpMarkFacts(xaAirInstFacts(alVecRef(insts, i)), acc),
		)
	}
}

// True when none of the variable names in `vs` appear in fact-reference map `fm`.
// local
func xaAirUivNoFactRefsP(vs any, fm any) any {
	if (vs == nil) {
		return true
	} else if alHas(fm, alHead(vs)) {
		return nil
	} else {
		return xaAirUivNoFactRefsP(alTail(vs), fm)
	}
}

// Insert bare `(l.sar iv-bits 3)` dsts into `sar-m` mapped to `'id`.
// local
func xaAirUivAddIdSars(sars any, m any) any {
	if (sars == nil) {
		return m
	} else {
		return xaAirUivAddIdSars(alTail(sars), alPut(m, alHead(sars), alSym("id")))
	}
}

// Attempt to unbox one tagged-fixnum IV parameter of a single-preheader loop header `hbid` in `fn`.
// local
func xaAirUivTryParam(fn any, blks any, hbid any, preBid any, pos int64, valtbl any) any {
	hblk := alVecRef(blks, hbid)
	hname := alStr(xaAirBlkName(hblk))
	p := nth(pos, xaAirBlkParams(hblk))
	iv := xaAirVParamName(p)
	ivFs := xaAirVParamFacts(p)
	eds := xaAirUivInEdges(blks, 0, alLen(blks), hname, pos, nil)
	if (!(alEqual(alStr(xaAirVParamType(p)), "val") &&
		alTruthy(xaAirVHasFactP(ivFs, "fix")) &&
		(!(alHas(valtbl, alCat("uiv_", iv)))) &&
		(xaListLen(eds) == 2) &&
		(alHead(nth(0, eds)) == preBid) &&
		alEq(xaAirVOpTag(alTail(nth(1, eds))), alSym("var")))) {
		return nil
	} else {
		initOp := alTail(nth(0, eds))
		backBid := alHead(nth(1, eds))
		backVar := xaAirVOpArg1(alTail(nth(1, eds)))
		hinsts := xaAirBlkInsts(hblk)
		ivBits := xaAirUivFindVbits(hinsts, 0, alLen(hinsts), iv)
		if ((ivBits == nil) || (!(alTruthy(xaAirUivSingleUseP(blks, 0, alLen(blks), backVar, nil, 1, 0))))) {
			return nil
		} else {
			ur := xaAirUivCheckUses(blks, alLen(blks), iv, ivBits, backVar, valtbl)
			if (ur == nil) {
				return nil
			} else {
				addVar := alHead(nth(0, ur))
				stepOp := alTail(nth(0, ur))
				sub8M := nth(1, ur)
				cmps := nth(2, ur)
				sars := nth(3, ur)
				sarM0 := xaAirUivCheckSub8s(blks, 0, alLen(blks), sub8M, map[any]any{})
				sarM := func() any { if (sarM0 == nil) { return nil }; return xaAirUivAddIdSars(sars, sarM0) }()
				stepSrc := xaAirUivInvSrc(stepOp, preBid, hbid, blks, valtbl)
				limR := xaAirUivBuildCmps(cmps, preBid, hbid, blks, valtbl, nil)
				frefs := xaAirUivFactRefs(fn, blks, 0, alLen(blks), xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
				if ((sarM == nil) ||
					(stepSrc == nil) ||
					(limR == nil) ||
					(!(alTruthy(xaAirUivNowrapP(ivFs, stepSrc, valtbl, xaAirUivHasDblP(sub8M))))) ||
					(!(alTruthy(xaAirUivNoFactRefsP(
						alCons(iv, alCons(ivBits, alCons(addVar, alCons(backVar, xaAirUivSub8Names(sub8M, nil))))),
						frefs,
					)))) ||
					(!(alTruthy(xaAirUivFreshNamesP(iv, alTail(limR), valtbl)))) ||
					(!(alTruthy(xaAirUivSingleUseP(blks, 0, alLen(blks), addVar, backVar, 0, 0))))) {
					return nil
				} else {
					return xaAirUivApply(
						fn,
						blks,
						hbid,
						preBid,
						backBid,
						pos,
						iv,
						ivBits,
						initOp,
						addVar,
						stepSrc,
						backVar,
						sub8M,
						sarM,
						limR,
					)
				}
			}
		}
	}
}

// Verify none of the synthesized `uiv*` temp names already exist in `valtbl`.
// local
func xaAirUivFreshNamesP(iv any, lims any, valtbl any) any {
	return alAnd(
		(!(alHas(valtbl, alCat("uivi_", alCat(iv, "_b"))))),
		func() any {
			return alAnd(
				(!(alHas(valtbl, alCat("uivi_", alCat(iv, "_u"))))),
				func() any {
					return alAnd(
						(!(alHas(valtbl, alCat("uivs_", alCat(iv, "_b"))))),
						func() any {
							return alAnd(
								(!(alHas(valtbl, alCat("uivs_", alCat(iv, "_u"))))),
								func() any {
									return xaAirUivFreshLimsP(iv, lims, 0, valtbl)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Verify synthesized limit temp names `uivl_<iv>_<k>_{b,u}` are absent from `valtbl`.
// local
func xaAirUivFreshLimsP(iv any, lims any, k int64, valtbl any) any {
	if (lims == nil) {
		return true
	} else {
		pfx := alCat("uivl_", alCat(iv, alCat("_", alStr(k))))
		if (alHas(valtbl, alCat(pfx, "_b")) || alHas(valtbl, alCat(pfx, "_u"))) {
			return nil
		} else {
			return xaAirUivFreshLimsP(iv, alTail(lims), alWrap((k + 1)), valtbl)
		}
	}
}

// Find the single `l.val.bits(iv)` instruction defining `iv-bits` in `insts`.
func xaAirUivFindVbits(insts any, i int64, n int64, iv any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(args)), iv)) {
			return xaAirVDstName(alHead(dsts))
		} else {
			return xaAirUivFindVbits(insts, alWrap((i + 1)), n, iv)
		}
	}
}

// Collect loop-invariant `inv-src` descriptors for every comparison limit in `cmps`.
// local
func xaAirUivBuildCmps(cmps any, preBid any, hbid any, blks any, valtbl any, acc any) any {
	if (cmps == nil) {
		return alCons(true, reverse(acc))
	} else {
		src := xaAirUivInvSrc(alTail(alHead(cmps)), preBid, hbid, blks, valtbl)
		if (src == nil) {
			return nil
		} else {
			return xaAirUivBuildCmps(
				alTail(cmps),
				preBid,
				hbid,
				blks,
				valtbl,
				alCons(alCons(alHead(alHead(cmps)), src), acc),
			)
		}
	}
}

// Apply the verified tagged-IV unboxing transformation and run `xa-air-opt-l-fn-pre` to fold offsets.
// local
func xaAirUivApply(fn any, blks any, hbid any, preBid any, backBid any, pos any, iv any, ivBits any, initOp any, addVar any, stepSrc any, backVar any, sub8M any, sarM any, limR any) any {
	hblk := alVecRef(blks, hbid)
	hname := alStr(xaAirBlkName(hblk))
	pblk := alVecRef(blks, preBid)
	pinsts := xaAirBlkInsts(pblk)
	ivU := alCat("uiv_", iv)
	r0 := xaAirUivEmitPre(
		alCons(alSym("pre-val"), initOp),
		alCat("uivi_", iv),
		xaAirOptGvnPrefix(pinsts, 0, alLen(pinsts), nil),
	)
	initU := alHead(r0)
	r1 := xaAirUivEmitPre(stepSrc, alCat("uivs_", iv), alTail(r0))
	stepU := alHead(r1)
	r2 := xaAirUivEmitLims(alTail(limR), iv, 0, alTail(r1), map[any]any{})
	preInsts := xaAirListToVec(reverse(alHead(r2)))
	cmpM := alTail(r2)
	nb := alLen(blks)
	nblks := xaAirUivRwBlks(
		blks,
		0,
		nb,
		hbid,
		preBid,
		backBid,
		hname,
		pos,
		preInsts,
		initU,
		ivU,
		ivBits,
		addVar,
		stepU,
		backVar,
		sub8M,
		sarM,
		cmpM,
		nil,
	)
	return xaAirOptLFnPre(xaAirOptRebuildFn(fn, nblks))
}

// Emit preheader untagging for each comparison limit with separated `uivl_<iv>_<k>` names.
// local
func xaAirUivEmitLims(lims any, iv any, k int64, preRev any, cmpM any) any {
	if (lims == nil) {
		return alCons(preRev, cmpM)
	} else {
		r := xaAirUivEmitPre(alTail(alHead(lims)), alCat("uivl_", alCat(iv, alCat("_", alStr(k)))), preRev)
		return xaAirUivEmitLims(
			alTail(lims),
			iv,
			alWrap((k + 1)),
			alTail(r),
			alPut(cmpM, alHead(alHead(lims)), alHead(r)),
		)
	}
}

// Rebuild all blocks replacing `iv` with `iv-u` and updating preheader/latch edges.
// local
func xaAirUivRwBlks(blks any, b int64, nb int64, hbid any, preBid any, backBid any, hname any, pos any, preInsts any, initU any, ivU any, ivBits any, addVar any, stepU any, backVar any, sub8M any, sarM any, cmpM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		nbp := func() any { if (b == hbid) { return xaAirUivSetNth(xaAirBlkParams(blk), pos, []any{ivU, "i64", nil}, nil) }; return xaAirBlkParams(blk) }()
		nins := func() any {
			if (b == preBid) {
				return preInsts
			} else {
				return xaAirUivRwInsts(
					xaAirBlkInsts(blk),
					0,
					alLen(xaAirBlkInsts(blk)),
					ivBits,
					ivU,
					addVar,
					stepU,
					backVar,
					sub8M,
					sarM,
					cmpM,
					nil,
				)
			}
		}()
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (b == preBid) {
				return xaAirUivRwTerm(tm, hname, pos, initU)
			} else if (b == backBid) {
				return xaAirUivRwTerm(tm, hname, pos, []any{alSym("var"), addVar})
			} else {
				return tm
			}
		}()
		return xaAirUivRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			hbid,
			preBid,
			backBid,
			hname,
			pos,
			preInsts,
			initU,
			ivU,
			ivBits,
			addVar,
			stepU,
			backVar,
			sub8M,
			sarM,
			cmpM,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nbp, nins, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Scan `fn` for eligible non-handler, non-inst-targeted `loop-header` blocks with single preheader (`b - 1`).
func xaAirOptUnboxTagIvFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if (nb < 3) {
		return fn
	} else {
		return xaAirUivScanBlks(
			fn,
			blks,
			1,
			nb,
			xaAirFnValtbl(fn),
			xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{}),
		)
	}
}

// Walk blocks `b..nb-1` looking for one unboxable tagged-fixnum IV.
// local
func xaAirUivScanBlks(fn any, blks any, b int64, nb int64, valtbl any, instTgts any) any {
	if (b >= nb) {
		return fn
	} else {
		blk := alVecRef(blks, b)
		bn := alStr(xaAirBlkName(blk))
		pblk := alVecRef(blks, alWrap((b - 1)))
		ptm := xaAirBlkTerm(pblk)
		preOk := alAnd(
			xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"),
			func() any {
				return ((!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
					(!(alHas(instTgts, bn))) &&
					(!(ptm == nil)) &&
					alEqual(alStr(xaAirTermOp(ptm)), "jump") &&
					pairp(xaAirTermArgs(ptm)) &&
					alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(ptm)))), bn))
			},
		)
		hit := func() any { if alTruthy(preOk) { return xaAirUivScanPs(fn, blks, b, alWrap((b - 1)), 0, xaListLen(xaAirBlkParams(blk)), valtbl) }; return nil }()
		if (hit == nil) {
			return xaAirUivScanBlks(fn, blks, alWrap((b + 1)), nb, valtbl, instTgts)
		} else {
			return hit
		}
	}
}

// Try unboxing each parameter `p..np-1` of header `hbid`.
// local
func xaAirUivScanPs(fn any, blks any, hbid any, preBid any, p int64, np int64, valtbl any) any {
	if (p >= np) {
		return nil
	} else {
		r := xaAirUivTryParam(fn, blks, hbid, preBid, p, valtbl)
		if (r == nil) {
			return xaAirUivScanPs(fn, blks, hbid, preBid, alWrap((p + 1)), np, valtbl)
		} else {
			return r
		}
	}
}

// Detect strictly length-preserving functions `fn`: every `ret` returns a vector provably sharing entry param 0's length.
// local
func xaAirIpaLrLpresInsts(insts any, i int64, n int64, fname any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		keep := func() any {
			if (!alTruthy(one)) {
				return nil
			} else if ((alEqual(op, "l.copy") || alEqual(op, "h.refine")) &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return alHas(st, xaAirVOpArg1(alHead(args)))
			} else if (alEqual(op, "call.rt") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				alTruthy(xaAirIpaLrSetRtP(alStr(xaAirVOpArg1(alHead(args))))) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
				return alHas(st, xaAirVOpArg1(nth(1, args)))
			} else if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				alEqual(alStr(xaAirVOpArg1(alHead(args))), fname) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
				return alHas(st, xaAirVOpArg1(nth(1, args)))
			} else {
				return nil
			}
		}()
		st1 := func() any {
			if alTruthy(keep) {
				return alPut(st, d0, true)
			} else if (d0 == nil) {
				return st
			} else if alHas(st, d0) {
				return alDel(st, d0)
			} else {
				return st
			}
		}()
		return xaAirIpaLrLpresInsts(insts, alWrap((i + 1)), n, fname, st1)
	}
}

// local
func xaAirIpaLrLpresEdge(ref any, blks any, blkidx any, st any, bmap any) any {
	if (!(pairp(ref) && alEq(alHead(ref), alSym("blk-ref")))) {
		return bmap
	} else {
		ti := alGet(blkidx, nth(1, ref))
		eargs := nth(2, ref)
		if (ti == nil) {
			return bmap
		} else {
			return xaAirIpaLrLpresMergeBps(ti, xaAirBlkParams(alVecRef(blks, ti)), eargs, st, 0, bmap)
		}
	}
}

// local
func xaAirIpaLrLpresMergeBps(ti any, bps any, eargs any, st any, j int64, bmap any) any {
	if (bps == nil) {
		return bmap
	} else {
		k := alCat(alStr(ti), ":", alStr(j))
		ok := (pairp(eargs) &&
			alEq(xaAirVOpTag(alHead(eargs)), alSym("var")) &&
			alHas(st, xaAirVOpArg1(alHead(eargs))))
		cur := alGet(bmap, k)
		nv := func() any {
			if alEq(cur, alSym("bad")) {
				return alSym("bad")
			} else if alTruthy(ok) {
				return alSym("ok")
			} else {
				return alSym("bad")
			}
		}()
		return xaAirIpaLrLpresMergeBps(
			ti,
			alTail(bps),
			func() any { if pairp(eargs) { return alTail(eargs) }; return nil }(),
			st,
			alWrap((j + 1)),
			alPut(bmap, k, nv),
		)
	}
}

// local
func xaAirIpaLrLpresLoadBps(ti any, bps any, j int64, bmap any, st any) any {
	if (bps == nil) {
		return st
	} else {
		pn := xaAirVParamName(alHead(bps))
		v := alGet(bmap, alCat(alStr(ti), ":", alStr(j)))
		st1 := func() any {
			if alEq(v, alSym("ok")) {
				return alPut(st, pn, true)
			} else if alHas(st, pn) {
				return alDel(st, pn)
			} else {
				return st
			}
		}()
		return xaAirIpaLrLpresLoadBps(ti, alTail(bps), alWrap((j + 1)), bmap, st1)
	}
}

// local
func xaAirIpaLrLpresPass(rpo any, idom any, blks any, blkidx any, fname any, p0nm any, bmap any, exM any, okP any, retSeen any) any {
	if ((rpo == nil) || (!alTruthy(okP))) {
		return []any{okP, bmap, retSeen}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) {
			return []any{nil, bmap, nil}
		} else {
			domSt := func() any {
				if (b == 0) {
					if alEq(alGet(bmap, "0:0"), alSym("bad")) {
						return map[any]any{}
					} else {
						return alPut(map[any]any{}, p0nm, true)
					}
				} else {
					d := alGet(idom, b)
					if (d == nil) {
						return map[any]any{}
					} else {
						s := alGet(exM, d)
						if (s == nil) {
							return map[any]any{}
						} else {
							return s
						}
					}
				}
			}()
			st0 := func() any { if (b == 0) { return domSt }; return xaAirIpaLrLpresLoadBps(b, xaAirBlkParams(blk), 0, bmap, domSt) }()
			insts := xaAirBlkInsts(blk)
			st1 := xaAirIpaLrLpresInsts(insts, 0, alLen(insts), fname, st0)
			ex1 := alPut(exM, b, st1)
			term := xaAirBlkTerm(blk)
			top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
			targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
			if (alEqual(top, "jump") && pairp(targs)) {
				return xaAirIpaLrLpresPass(
					alTail(rpo),
					idom,
					blks,
					blkidx,
					fname,
					p0nm,
					xaAirIpaLrLpresEdge(alHead(targs), blks, blkidx, st1, bmap),
					ex1,
					true,
					retSeen,
				)
			} else if (alEqual(top, "br") && (xaListLen(targs) >= 3)) {
				bm1 := xaAirIpaLrLpresEdge(nth(1, targs), blks, blkidx, st1, bmap)
				bm2 := xaAirIpaLrLpresEdge(nth(2, targs), blks, blkidx, st1, bm1)
				return xaAirIpaLrLpresPass(alTail(rpo), idom, blks, blkidx, fname, p0nm, bm2, ex1, true, retSeen)
			} else if alEqual(top, "ret") {
				rok := (pairp(targs) &&
					(alTail(targs) == nil) &&
					alEq(xaAirVOpTag(alHead(targs)), alSym("var")) &&
					alHas(st1, xaAirVOpArg1(alHead(targs))))
				return xaAirIpaLrLpresPass(alTail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, rok, true)
			} else if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(targs) &&
				pairp(alTail(targs)) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")) &&
				alEqual(alStr(xaAirVOpArg1(alHead(targs))), fname) &&
				alEq(xaAirVOpTag(nth(1, targs)), alSym("var")) &&
				alHas(st1, xaAirVOpArg1(nth(1, targs)))) {
				return xaAirIpaLrLpresPass(alTail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, true, retSeen)
			} else if (alEqual(top, "trap") || alEqual(top, "unreachable")) {
				return xaAirIpaLrLpresPass(alTail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, true, retSeen)
			} else {
				return []any{nil, bmap, nil}
			}
		}
	}
}

// local
func xaAirIpaLrLpresFp(rpo any, idom any, blks any, blkidx any, fname any, p0nm any, bmap any, rem int64) any {
	if (rem <= 0) {
		return nil
	} else {
		r := xaAirIpaLrLpresPass(rpo, idom, blks, blkidx, fname, p0nm, bmap, map[any]any{}, true, nil)
		if (!(alTruthy(nth(0, r)))) {
			return nil
		} else if alEqual(nth(1, r), bmap) {
			return nth(2, r)
		} else {
			return xaAirIpaLrLpresFp(rpo, idom, blks, blkidx, fname, p0nm, nth(1, r), alWrap((rem - 1)))
		}
	}
}

func xaAirIpaLrLpres(fns any, pris any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		blks := xaAirFnBlocks(fn)
		pi := alGet(pris, nm)
		b0 := func() any { if (alLen(blks) > 0) { return alVecRef(blks, 0) }; return nil }()
		ps := func() any { if (b0 == nil) { return nil }; return xaAirBlkParams(b0) }()
		p0 := func() any { if pairp(ps) { return alHead(ps) }; return nil }()
		ok := alAnd(
			(!(pi == nil)),
			func() any {
				return alAnd(
					(alLen(nth(3, pi)) == 0),
					func() any {
						return alAnd(
							(!(p0 == nil)),
							func() any {
								return alAnd(
									xaAirDpVecKindP(xaAirVParamFacts(p0)),
									func() any {
										return xaAirIpaLrLpresFp(
											nth(0, pi),
											nth(1, pi),
											blks,
											xaAirFnBlkidx(fn),
											nm,
											xaAirVParamName(p0),
											map[any]any{},
											8,
										)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirIpaLrLpres(
			alTail(fns),
			pris,
			func() any { if alTruthy(ok) { return alPut(acc, nm, 0) }; return acc }(),
		)
	}
}

// Stamp converged `(len-is K)` and `(range lo hi)` onto direct `call`/`call.u` dsts returning known-length/range values.
func xaAirIpaLrStampInsts(insts any, i int64, n int64, rlen any, rrng any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		fs0 := xaAirInstFacts(ins)
		isDc := (pairp(dsts) &&
			(alTail(dsts) == nil) &&
			(alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
		tgt := func() any { if alTruthy(isDc) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		lv := func() any { if (alTruthy(isDc) && alTruthy(xaAirDpVecKindP(fs0)) && (xaAirDpLenIsFact(fs0) == nil)) { return alGet(rlen, tgt) }; return nil }()
		addL := (pairp(lv) && alEq(alHead(lv), alSym("len")))
		fs1 := func() any { if alTruthy(addL) { return alCons([]any{"len-is", alTail(lv)}, fs0) }; return fs0 }()
		rv := func() any { if (alTruthy(isDc) && alTruthy(xaAirVHasFactP(fs1, "fix"))) { return alGet(rrng, tgt) }; return nil }()
		rr := func() any {
			if pairp(rv) {
				rlo := func() any { if (alHead(rv) == nil) { return -1152921504606846976 }; return alHead(rv) }()
				rhi := func() any { if (alTail(rv) == nil) { return 1152921504606846975 }; return alTail(rv) }()
				if ((rlo <= rhi) && ((rlo > -1152921504606846976) || (rhi < 1152921504606846975))) {
					return xaAirIpaLrAddRng(fs1, rlo, rhi)
				} else {
					return alCons(fs1, nil)
				}
			} else {
				return alCons(fs1, nil)
			}
		}()
		ichg := alOr(addL, func() any { return alTail(rr) })
		nins := func() any { if alTruthy(ichg) { return xaAirMkInst(dsts, xaAirInstOp(ins), args, alHead(rr), xaAirInstSrc(ins), xaAirInstAttrs(ins)) }; return ins }()
		nacc := func() any {
			if alTruthy(chg) {
				return alCons(nins, acc)
			} else if alTruthy(ichg) {
				return alCons(nins, xaAirOptGvnPrefix(insts, 0, i, nil))
			} else {
				return nil
			}
		}()
		return xaAirIpaLrStampInsts(
			insts,
			alWrap((i + 1)),
			n,
			rlen,
			rrng,
			nacc,
			alOr(chg, func() any { return ichg }),
		)
	}
}

// Pointwise intersection `m-old ∩ m-new` for sound Cousot narrowing `X_{k+1} = X_k ∩ F(X_k)`.
func xaAirIpaLrNarrowInter(ks any, mOld any, mNew any, out any) any {
	if (ks == nil) {
		return out
	} else {
		k := alHead(ks)
		ov := alGet(mOld, k)
		nv := alGet(mNew, k)
		if ((ov == nil) || alEq(ov, alSym("bot"))) {
			return xaAirIpaLrNarrowInter(alTail(ks), mOld, mNew, out)
		} else if ((nv == nil) || alEq(nv, alSym("bot"))) {
			return xaAirIpaLrNarrowInter(alTail(ks), mOld, mNew, alPut(out, k, ov))
		} else if alEq(nv, alSym("top")) {
			return xaAirIpaLrNarrowInter(alTail(ks), mOld, mNew, alPut(out, k, ov))
		} else if alEq(ov, alSym("top")) {
			return xaAirIpaLrNarrowInter(alTail(ks), mOld, mNew, alPut(out, k, nv))
		} else if (pairp(ov) && pairp(nv)) {
			lo := func() any {
				if (alHead(ov) == nil) {
					return alHead(nv)
				} else if (alHead(nv) == nil) {
					return alHead(ov)
				} else if (alHead(nv) > alHead(ov)) {
					return alHead(nv)
				} else {
					return alHead(ov)
				}
			}()
			hi := func() any {
				if (alTail(ov) == nil) {
					return alTail(nv)
				} else if (alTail(nv) == nil) {
					return alTail(ov)
				} else if (alTail(nv) < alTail(ov)) {
					return alTail(nv)
				} else {
					return alTail(ov)
				}
			}()
			if alTruthy(xaAirIpaLrRngOkP(lo, hi)) {
				return xaAirIpaLrNarrowInter(alTail(ks), mOld, mNew, alPut(out, k, alCons(lo, hi)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Box-forwarding fixtures, part 1: unboxes of a raw parameter's box in two blocks (forwarded, box deleted), a
// value-only re-box of a proven `f64` join parameter (replaced), the same re-box returned, consed or `eq`-compared
// (kept), and a re-box of a parameter not proven `f64` (kept with its unbox). Each re-boxed value is a parameter of a
// block the entry jumps to, so only the identity and proof rules can keep its box.
func xaAirSroaStBxSrcA() any {
	hd := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	rb := "      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n"
	e1 := alCat("    (block entry ((v0 val ((kind f64))))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n", rb)
	e2 := "      (jump k v0))\n    (block k ((v val"
	return alCat("  (func bx_fwd ((x f64) (c b1)) -> (f64)\n", hd, "    (block entry ((x f64) (c b1))\n", "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (br c l r))\n", "    (block l ()\n      (= (u f64) (h.f64.unbox b))\n      (ret u))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n", "  (func bx_rebox ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n", e2, " ((kind f64))))\n", rb, "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n", "  (func bx_ret ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (ret b)))\n", "  (func bx_cons ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (= (p val) (h.cons b v))\n      (ret p)))\n", "  (func bx_eq ((v0 val ((kind f64)))) -> (val)\n", hd, e1, "      (= (e b1) (h.eq b v))\n      (br e y n))\n", "    (block y ()\n      (= (t1 val) (h.const t))\n      (ret t1))\n", "    (block n ()\n      (= (n1 val) (h.const nil))\n      (ret n1)))\n", "  (func bx_unproven ((v0 val) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val) (w val ((kind f64))))\n", e2, "))\n", rb, "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n")
}

// Box-forwarding fixtures, part 2: re-boxes merged at a join whose parameter only feeds an `f64` multiply (replaced)
// or is returned (kept), an unbox through an `h.check` alias (forwarded), a two-level box chain (forwarded to the raw
// value), an unbox of a re-box re-targeted to the boxed source in its own block, the re-box of a checked field read
// (not raw-available: kept, its unbox not re-targeted), and the same chain without `loop-opt` (untouched).
func xaAirSroaStBxSrcB() any {
	hd := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	arms := alCat("    (block entry ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1))\n      (jump k v0 w0))\n", "    (block k ((v val ((kind f64))) (w val ((kind f64))))\n      (br c l r))\n", "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1))\n      (jump j b1))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox w))\n      (= (b2 val) (h.f64.box u2))\n      (jump j b2))\n")
	chain := alCat("    (block entry ((x f64))\n      (= (b1 val) (h.f64.box x))\n      (= (u1 f64) (h.f64.unbox b1))\n", "      (= (b2 val) (h.f64.box u1))\n      (jump j))\n", "    (block j ()\n      (= (u2 f64) (h.f64.unbox b2))\n      (ret u2)))\n")
	return alCat("  (func bx_join ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (f64)\n", hd, arms, "    (block j ((p val))\n      (= (s val) (call.rt (sym rt_b_f64_mul) p p))\n      (= (o f64) (h.f64.unbox s))\n", "      (ret o)))\n", "  (func bx_join_ret ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (val)\n", hd, arms, "    (block j ((p val))\n      (ret p)))\n", "  (func bx_alias ((x f64)) -> (f64)\n", hd, "    (block entry ((x f64))\n", "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (= (c val) (h.check (kind f64) b))\n", "      (= (u f64) (h.f64.unbox c))\n      (ret u)))\n", "  (func bx_chain ((x f64)) -> (f64)\n", hd, chain, "  (func bx_retarget ((v0 val) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val) (c b1))\n      (jump k v0))\n", "    (block k ((v val))\n      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u))\n      (br c l r))\n", "    (block l ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2))\n    (block r ()\n      (ret u)))\n", "  (func bx_loaded ((p val) (w val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((p val) (w val ((kind f64))) (c b1))\n", "      (= (f val) (l.load (type val) p (i 19)))\n      (= (g val) (h.check (kind f64) f))\n", "      (= (u f64) (h.f64.unbox g))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n      (br c l r))\n", "    (block l ()\n      (= (s val) (call.rt (sym rt_b_f64_add) b w))\n      (= (o f64) (h.f64.unbox s))\n      (ret o))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n", "  (func bx_noattr ((x f64)) -> (f64)\n    (attrs (effects read write alloc move hp trap div))\n", chain)
}

// Text of the chained value-only re-boxes `u_i = unbox b_(i-1)`, `b_i = box u_i` for `i` from `i` to `n`.
func xaAirSroaStBxChain(i any, n any, acc any) any {
	if (i > n) {
		return acc
	} else {
		return xaAirSroaStBxChain(
			alWrap((i + 1)),
			n,
			alCat(acc, "      (= (u", alStr(i), " f64) (h.f64.unbox b", alStr(alWrap((i - 1))), "))\n      (= (b", alStr(i), " val) (h.f64.box u", alStr(i), ") (facts (kind f64)))\n"),
		)
	}
}

// Box-forwarding fixtures, part 3: a chain of 65 value-only re-boxes (every use resolves to the chain's root, not to a
// deleted link), and `unique` re-boxes merged into a `unique` join parameter (kept: the parameter's edges must stay
// unique).
func xaAirSroaStBxSrcC() any {
	hd := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	return alCat("  (func bx_deep ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n      (jump k v0))\n    (block k ((b0 val ((kind f64))))\n", xaAirSroaStBxChain(1, 65, ""), "      (= (r val) (call.rt (sym rt_b_f64_add) b65 w))\n      (ret r)))\n", "  (func bx_unique ((v0 val ((kind f64))) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n      (br c l r))\n", "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1) (facts (kind f64) unique))\n      (jump j b1))\n", "    (block r ()\n      (= (u2 f64) (h.f64.unbox v))\n      (= (b2 val) (h.f64.box u2) (facts (kind f64) unique))\n      (jump j b2))\n", "    (block j ((p val ((kind f64) unique)))\n      (= (s val) (call.rt (sym rt_b_f64_add) p p))\n      (ret s)))\n")
}

// Instruction `op` of function `fname` reads variable `vn` in some operand.
func xaAirSroaStReadsP(m any, fname any, op any, vn any) any {
	fn := xaAirOptLicmStFindFn(m, fname)
	return alAnd(
		(!(fn == nil)),
		func() any {
			return xaAirSroaStReadsBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), op, vn)
		},
	)
}

// Block walk of `xa-air-sroa-st-reads-p`.
func xaAirSroaStReadsBlks(blocks any, b any, nb any, op any, vn any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirSroaStReadsInsts(xaAirBlkInsts(alVecRef(blocks, b)), 0, op, vn)) {
		return true
	} else {
		return xaAirSroaStReadsBlks(blocks, alWrap((b + 1)), nb, op, vn)
	}
}

// Instruction walk of `xa-air-sroa-st-reads-p`.
func xaAirSroaStReadsInsts(insts any, i any, op any, vn any) any {
	if (i >= alLen(insts)) {
		return nil
	} else if (alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), op) &&
		alTruthy(xaAirVInListP([]any{alSym("var"), vn}, xaAirInstArgs(alVecRef(insts, i))))) {
		return true
	} else {
		return xaAirSroaStReadsInsts(insts, alWrap((i + 1)), op, vn)
	}
}

// Box-forwarding fixtures, part 4: unreachable block and unreachable cycle with non-f64 facts (excluded from
// xa-air-opt-edge-fed-params), reachable contradicting h.refine and block-param facts (kept for l.load offset window),
// and a reachable all-f64 loop feeding rt_b_f64_vec_set (forwarded).
// local
func xaAirSroaStBxSrcD() any {
	hd := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	return alCat("  (func bx_dead_efp ((v0 val ((kind f64)))) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n", "    (block dead ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld)))\n", "  (func bx_dead_cyc_efp ((v0 val ((kind f64)))) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n", "    (block dead1 ((p1 val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p1))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (jump dead2 p1))\n", "    (block dead2 ((p2 val ((kind pair) (tag 0))))\n      (jump dead1 p2)))\n", "  (func bx_refine_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (p1 val) (h.refine p (fact (kind pair))))\n", "      (= (pr val) (h.refine p1 (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n", "  (func bx_param_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n", "  (func bx_efp_fset ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (jump lp v0 fv))\n", "    (block lp ((p val) (cur val))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n", "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) cur ix b1))\n      (br c (lp p nv) (done nv)))\n", "    (block done ((r val))\n      (ret r)))\n")
}

// Box-forwarding fixtures, part 5: payload loads through `h.refine` alias chains of forwarded boxes (F1 alias kind over
// tag-0 parent, F2 pair parent under tag-5 alias, F3 fact-free box under tag-2 alias, F4 transitive two-box chain where
// only the outer box can forward), plus a load-free `h.refine` alias feeding `rt_b_f64_vec_set` (forwarded).
// local
func xaAirSroaStBxSrcE() any {
	hd := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	ex := "    (block exit ((z val ((kind f64))))\n      (= (u9 f64) (h.f64.unbox z))\n      (ret u9)))\n"
	return alCat("  (func bx_f1_alias_kind ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f2_pair_tag5 ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pk val) (h.refine p (fact (kind pair))))\n      (= (u1 f64) (h.f64.unbox pk))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 5))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f3_nofacts_tag2 ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val ((kind f64))))\n      (= (u1 f64) (h.f64.unbox p))\n", "      (= (b1 val) (h.f64.box u1))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 2))))\n", "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f4_trans ((v0 val ((kind f64))) (c b1)) -> (f64)\n", hd, "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u0 f64) (h.f64.unbox pr))\n", "      (= (b0 val) (h.f64.box u0) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (w val) (h.refine b0 (fact (kind f64))))\n      (= (u1 f64) (h.f64.unbox w))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n", ex, "  (func bx_f6_lane_alias ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n", hd, "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (br c (k v0) (exit fv)))\n", "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n", "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n", "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n", "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) fv ix b2))\n      (ret nv))\n", "    (block exit ((z val))\n      (ret z)))\n")
}

// Runs the box-forwarding self-test over the five fixture parts. Returns the failing check names.
func xaAirSroaBxSelftest() any {
	pr := xaAirParseStr(alCat("(air-module st_bx\n", xaAirSroaStBxSrcA(), xaAirSroaStBxSrcB(), xaAirSroaStBxSrcC(), xaAirSroaStBxSrcD(), xaAirSroaStBxSrcE(), ")\n"))
	if alTruthy(xaAirErrP(pr)) {
		return []any{alCat("bx-parse: ", alStr(alTail(pr)))}
	} else {
		m0 := alTail(pr)
		m := xaAirMkMod(
			xaAirModName(m0),
			xaAirModData(m0),
			xaAirSroaStMap(xaAirModFuncs(m0), nil),
			xaAirModAttrs(m0),
		)
		v0 := xaAirVerifyMod(m0)
		v1 := xaAirVerifyMod(m)
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck((!(alHead(v0) == nil)), "bx-fixture-verify"),
				xaAirOptLicmStCheck((!(alHead(v1) == nil)), "bx-out-verify"),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(m, "bx_fwd", "h.f64.box") == 0) &&
						(xaAirSroaStN(m, "bx_fwd", "h.f64.unbox") == 0)),
					"bx-unbox-forwarded",
				),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirSroaStN(m, "bx_rebox", "h.f64.box") == 0),
						func() any {
							return alAnd(
								(xaAirSroaStN(m, "bx_rebox", "h.f64.unbox") == 0),
								func() any {
									return xaAirSroaStReadsP(m, "bx_rebox", "call.rt", "v")
								},
							)
						},
					),
					"bx-rebox-replaced",
				),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_ret", "h.f64.box") == 1), "bx-returned-kept"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_cons", "h.f64.box") == 1), "bx-consed-kept"),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirSroaStN(m, "bx_eq", "h.f64.box") == 1),
						func() any {
							return xaAirSroaStReadsP(m, "bx_eq", "h.eq", "b")
						},
					),
					"bx-identity-kept",
				),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(m, "bx_unproven", "h.f64.box") == 1) &&
						(xaAirSroaStN(m, "bx_unproven", "h.f64.unbox") == 1)),
					"bx-unproven-kept",
				),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_join", "h.f64.box") == 0), "bx-join-replaced"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_join_ret", "h.f64.box") == 2), "bx-join-escape-kept"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_alias", "h.f64.unbox") == 0), "bx-alias-forwarded"),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(m, "bx_chain", "h.f64.box") == 0) &&
						(xaAirSroaStN(m, "bx_chain", "h.f64.unbox") == 0)),
					"bx-chain-forwarded",
				),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(m, "bx_retarget", "h.f64.box") == 0) &&
						(xaAirSroaStN(m, "bx_retarget", "h.f64.unbox") == 2) &&
						(!(alTruthy(xaAirSroaStReadsP(m, "bx_retarget", "h.f64.unbox", "b"))))),
					"bx-unbox-retargeted",
				),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirSroaStN(m, "bx_loaded", "h.f64.box") == 1),
						func() any {
							return alAnd(
								xaAirSroaStReadsP(m, "bx_loaded", "h.f64.unbox", "b"),
								func() any {
									return xaAirSroaStReadsP(m, "bx_loaded", "call.rt", "b")
								},
							)
						},
					),
					"bx-loaded-rebox-kept",
				),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirSroaStN(m, "bx_deep", "h.f64.box") == 0),
						func() any {
							return xaAirSroaStReadsP(m, "bx_deep", "call.rt", "b0")
						},
					),
					"bx-deep-chain-resolved",
				),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_unique", "h.f64.box") == 2), "bx-unique-param-kept"),
				xaAirOptLicmStCheck(
					alEq(xaAirOptLicmStFindFn(m, "bx_noattr"), xaAirOptLicmStFindFn(m0, "bx_noattr")),
					"bx-no-attr-untouched",
				),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_dead_efp", "h.f64.box") == 1), "bx-dead-efp-kept"),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "bx_dead_cyc_efp", "h.f64.box") == 1),
					"bx-dead-cyc-efp-kept",
				),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_refine_win", "h.f64.box") == 1), "bx-refine-win-kept"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "bx_param_win", "h.f64.box") == 1), "bx-param-win-kept"),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirSroaStN(m, "bx_efp_fset", "h.f64.box") == 0),
						func() any {
							return xaAirSroaStReadsP(m, "bx_efp_fset", "call.rt", "p")
						},
					),
					"bx-efp-fset-forwarded",
				),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "bx_f1_alias_kind", "h.f64.box") == 1),
					"bx-f1-alias-kind-kept",
				),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "bx_f2_pair_tag5", "h.f64.box") == 1),
					"bx-f2-pair-tag5-kept",
				),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "bx_f3_nofacts_tag2", "h.f64.box") == 1),
					"bx-f3-nofacts-tag2-kept",
				),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirSroaStN(m, "bx_f4_trans", "h.f64.box") == 1),
						func() any {
							return xaAirSroaStReadsP(m, "bx_f4_trans", "l.load", "w")
						},
					),
					"bx-f4-trans-inner-kept",
				),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "bx_f6_lane_alias", "h.f64.box") == 0),
					"bx-f6-lane-alias-forwarded",
				),
			},
			nil,
		)
	}
}

// Fixtures for l.i64.to.ptr CSE, GVN l.le threading, loop-IV Tarski interval prover, and 4x scan-loop unrolling.
// local
func xaAirOptStScanIvSrc() any {
	return alCat("(air-module st_scan_iv (attrs privileged)\n", "  (func si_i2p_cse ((b i64)) -> (i64) (attrs (effects read write) noguard no-tc)\n", "    (block entry ((b i64)) (= (p1 ptr) (l.i64.to.ptr b)) (l.store (type i64) p1 (i 0) (i 7))\n", "      (= (p2 ptr) (l.i64.to.ptr b)) (= (v i64) (l.load (type i64) p2 (i 8))) (ret v)))\n", "  (func si_i2p_sp ((b i64) (x val)) -> (i64) (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((b i64) (x val)) (= (p1 ptr) (l.i64.to.ptr b)) (= (v1 i64) (l.load (type i64) p1 (i 0)))\n", "      (= (r val) (call.rt (sym rt_b_cons) x x)) (= (p2 ptr) (l.i64.to.ptr b))\n", "      (= (v2 i64) (l.load (type i64) p2 (i 8))) (= (s i64) (l.add v1 v2)) (ret s)))\n", "  (func si_iv_bce ((b i64) (n i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp (i 0) (i 0))))\n", "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n", "    (block dn ((res i64)) (ret res)))\n", "  (func si_iv_neg_keep ((b i64) (n i64) (i0 i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64) (i0 i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp i0 (i 0))))\n", "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n", "    (block dn ((res i64)) (ret res)))\n", "  (func si_ctz_nn ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (lp (i 0))))\n", "    (block lp ((off i64)) (attrs loop-header) (= (w i64) (l.load (type i64) p off))\n", "      (= (ne b1) (l.ne w (i -1))) (br ne hit nxt))\n", "    (block hit () (= (sh i64) (l.shl off (i 3))) (= (nw i64) (l.xor w (i -1)))\n", "      (= (tz i64) (l.ctz nw)) (= (r i64) (l.add sh tz)) (jump (chk r)))\n", "    (block nxt () (= (o2 i64) (l.add off (i 8))) (= (go b1) (l.le o2 (i 1016))) (br go (lp o2) miss))\n", "    (block miss () (ret (i -3)))\n", "    (block chk ((v i64)) (= (neg b1) (l.lt v (i 0))) (br neg miss (ok v)))\n", "    (block ok ((v2 i64)) (ret v2)))\n", "  (func si_gvn_le_jt ((x i64) (y i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((x i64) (y i64)) (= (c0 b1) (l.le x (i 4064))) (br c0 b1 jn))\n", "    (block b1 () (= (c1 b1) (l.eq y (i 0))) (br c1 ret0 jn))\n", "    (block ret0 () (ret (i 0)))\n", "    (block jn () (= (c2 b1) (l.le x (i 4064))) (br c2 t2 f2))\n", "    (block t2 () (ret (i 1)))\n", "    (block f2 () (ret (i 2))))\n", "  (func si_scan_u4 ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n", "    (block body () (= (w0 i64) (l.load (type i64) p g)) (= (g1 i64) (l.add g (i 8)))\n", "      (= (w1 i64) (l.load (type i64) p g1)) (= (o0 i64) (l.or w0 w1))\n", "      (= (z b1) (l.eq o0 (i 0))) (br z lat hit))\n", "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n", "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_scan_vol_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n", "    (block body () (= (w0 i64) (l.load (type i64) p g) (attr volatile t))\n", "      (= (z b1) (l.eq w0 (i 0))) (br z lat hit))\n", "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n", "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_irred_keep ((b i64) (n i64) (f i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n", "    (block entry ((b i64) (n i64) (f i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 100)))\n", "      (br bad er ok))\n", "    (block er () (ret (i -1)))\n", "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp disp))\n", "    (block trp () (attrs cold) (trap (sym bounds)))\n", "    (block disp () (= (cf b1) (l.eq f (i 0))) (br cf (ba i) (bb (i 200))))\n", "    (block ba ((x i64)) (= (lt10 b1) (l.lt x (i 10))) (br lt10 (bb (i 500)) (hdr x)))\n", "    (block bb ((y i64)) (= (gt300 b1) (l.gt y (i 300))) (br gt300 (ba y) (dn y)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func si_same_tgt_keep ((c i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((c i64)) (= (b b1) (l.eq c (i 0))) (br b (jn (i 0)) (jn (i 100))))\n", "    (block jn ((x i64)) (= (lt b1) (l.lt x (i 10))) (br lt t1 f1))\n", "    (block t1 () (ret (i 1)))\n", "    (block f1 () (ret (i 2))))\n", "  (func si_gvn_attr_keep ((x i64)) -> (i64) (attrs (effects) noguard no-tc)\n", "    (block entry ((x i64)) (= (c1 b1) (l.le x (i 10)) (attr ct secret))\n", "      (= (c2 b1) (l.le x (i 10)) (attr ct secret)) (br c1 b1 b2))\n", "    (block b1 () (br c2 t1 f1))\n", "    (block b2 () (ret (i 0)))\n", "    (block t1 () (ret (i 1)))\n", "    (block f1 () (ret (i 2)))))\n")
}

// Unit checks for signed 64-bit interval arithmetic overflow guards at +-2^62 and INT64_MIN/MAX.
// local
func xaAirOptStSrngBinopChecks() any {
	p62 := 4611686018427387904
	n62 := -4611686018427387904
	imax := 9223372036854775807
	imin := -9223372036854775808
	return []any{
		xaAirOptLicmStCheck(
			alEqual(xaAirOptLDpSrngBinop(nil, alCons(0, p62), alCons(0, (p62 - 1))), alCons(0, imax)),
			"srng-add-2p62-ok",
		),
		xaAirOptLicmStCheck(
			(xaAirOptLDpSrngBinop(nil, alCons(0, p62), alCons(0, p62)) == nil),
			"srng-add-2p62-ovf",
		),
		xaAirOptLicmStCheck(
			alEqual(xaAirOptLDpSrngBinop(nil, alCons(n62, 0), alCons(n62, 0)), alCons(imin, 0)),
			"srng-add-n2p62-ok",
		),
		xaAirOptLicmStCheck(
			(xaAirOptLDpSrngBinop(nil, alCons(imin, 0), alCons(-1, 0)) == nil),
			"srng-add-imin-ovf",
		),
		xaAirOptLicmStCheck(
			alEqual(xaAirOptLDpSrngBinop(true, alCons(-1, -1), alCons(imin, imin)), alCons(imax, imax)),
			"srng-sub-imin-ok",
		),
		xaAirOptLicmStCheck(
			(xaAirOptLDpSrngBinop(true, alCons(0, 0), alCons(imin, imin)) == nil),
			"srng-sub-imin-ovf",
		),
		xaAirOptLicmStCheck(
			(xaAirOptLDpSrngBinop(true, alCons(-2, 0), alCons(0, imax)) == nil),
			"srng-sub-imax-ovf",
		),
		xaAirOptLicmStCheck(
			(xaAirOptLDpSrngBinop(nil, alCons(10, 5), alCons(0, 1)) == nil),
			"srng-inv-lo-hi-reject",
		),
	}
}

// Regression checks for l.i64.to.ptr CSE, GVN l.le threading, loop-IV BCE/ctz proofs, and 4x scan unrolling.
func xaAirOptStScanIvSelftest() any {
	pr := xaAirParseStr(xaAirOptStScanIvSrc())
	if alTruthy(xaAirErrP(pr)) {
		return []any{alCat("scan-iv-parse: ", alStr(alTail(pr)))}
	} else {
		m0 := alTail(pr)
		v0 := xaAirVerifyModOpts(m0, true)
		lo := xaAirOptLMod(m0)
		m := func() any { if alTruthy(xaAirErrP(lo)) { return nil }; return alTail(lo) }()
		v1 := func() any { if (m == nil) { return []any{nil, nil} }; return xaAirVerifyModOpts(m, true) }()
		fCse := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_i2p_cse") }()
		fSp := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_i2p_sp") }()
		fBce := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_iv_bce") }()
		fNeg := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_iv_neg_keep") }()
		fCtz := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_ctz_nn") }()
		fGjt := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_gvn_le_jt") }()
		fU4 := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_scan_u4") }()
		fVol := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_scan_vol_keep") }()
		fIrr := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_irred_keep") }()
		fSame := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_same_tgt_keep") }()
		fAttr := func() any { if (m == nil) { return nil }; return xaAirOptStFindFn(m, "si_gvn_attr_keep") }()
		return xaAirOptLicmStFails(
			append(
				[]any{
					xaAirOptLicmStCheck((!(alHead(v0) == nil)), "scan-iv-in-verify"),
					xaAirOptLicmStCheck((!(alHead(v1) == nil)), "scan-iv-out-verify"),
					xaAirOptLicmStCheck(
						alAnd(fCse, func() any { return (xaAirOptStCountOp(fCse, "l.i64.to.ptr") == 1) }),
						"scan-iv-i2p-cse",
					),
					xaAirOptLicmStCheck(
						alAnd(fSp, func() any { return (xaAirOptStCountOp(fSp, "l.i64.to.ptr") == 2) }),
						"scan-iv-i2p-sp-kept",
					),
					xaAirOptLicmStCheck(
						alAnd(fBce, func() any { return (xaAirOptStCountOp(fBce, "l.ugt") == 0) }),
						"scan-iv-bce-folded",
					),
					xaAirOptLicmStCheck(
						alAnd(fNeg, func() any { return (xaAirOptStCountOp(fNeg, "l.ugt") == 1) }),
						"scan-iv-neg-kept",
					),
					xaAirOptLicmStCheck(
						alAnd(fCtz, func() any { return (xaAirOptStCountOp(fCtz, "l.lt") == 0) }),
						"scan-iv-ctz-nn-folded",
					),
					xaAirOptLicmStCheck(
						alAnd(fGjt, func() any { return (xaAirOptStCountOp(fGjt, "l.le") == 1) }),
						"scan-iv-gvn-le-jt",
					),
					xaAirOptLicmStCheck(
						alAnd(fU4, func() any { return (xaAirOptStCountOp(fU4, "l.load") == 10) }),
						"scan-iv-unroll4",
					),
					xaAirOptLicmStCheck(
						alAnd(fVol, func() any { return (xaAirOptStCountOp(fVol, "l.load") == 1) }),
						"scan-iv-vol-kept",
					),
					xaAirOptLicmStCheck(
						alAnd(fIrr, func() any { return (xaAirOptStCountOp(fIrr, "l.ugt") == 1) }),
						"scan-iv-irred-kept",
					),
					xaAirOptLicmStCheck(
						alAnd(fSame, func() any { return (xaAirOptStCountOp(fSame, "l.lt") == 1) }),
						"scan-iv-same-tgt-kept",
					),
					xaAirOptLicmStCheck(
						alAnd(fAttr, func() any { return (xaAirOptStCountOp(fAttr, "l.le") == 2) }),
						"scan-iv-gvn-attr-kept",
					),
					xaAirOptLicmStCheck(
						alEqual(xaBeX64DropDeadBlks(
							[]any{
								[]any{0, "fn"},
								[]any{5, "e", 10},
								[]any{4, 0, 1},
								[]any{21},
								[]any{4, 0, 99},
								[]any{21},
								[]any{0, 10},
								[]any{4, 0, 2},
								[]any{21},
							},
							nil,
						), []any{
							[]any{0, "fn"},
							[]any{5, "e", 10},
							[]any{4, 0, 1},
							[]any{21},
							[]any{0, 10},
							[]any{4, 0, 2},
							[]any{21},
						}),
						"x64-ddb-unlabeled-bs",
					),
					xaAirOptLicmStCheck(
						alEqual(xaBeX64DropDeadBlks(
							[]any{
								[]any{0, "fn"},
								[]any{5, "e", 100000},
								[]any{0, 1},
								[]any{4, 0, 1},
								[]any{21},
								[]any{4, 0, 99},
								[]any{21},
								[]any{0, 100000},
								[]any{4, 0, 2},
								[]any{21},
							},
							nil,
						), []any{
							[]any{0, "fn"},
							[]any{5, "e", 100000},
							[]any{0, 1},
							[]any{4, 0, 1},
							[]any{21},
							[]any{0, 100000},
							[]any{4, 0, 2},
							[]any{21},
						}),
						"x64-ddb-unlabeled-map",
					),
					xaAirOptLicmStCheck(
						alEqual(xaBeX64DropDeadBlks(
							[]any{[]any{0, "fn"}, []any{4, 0, 1}, []any{21}, []any{0, 70000}, []any{4, 0, 7}, []any{21}},
							alPut(map[any]any{}, 70000, true),
						), []any{[]any{0, "fn"}, []any{4, 0, 1}, []any{21}, []any{0, 70000}, []any{4, 0, 7}, []any{21}}),
						"x64-ddb-ref0-kept",
					),
					xaAirOptLicmStCheck(
						func() any {
							p := xaAirParseStr(alCat("(air-module o2fold ", "(func l ((a val) (b val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((a val) (b val)) (= (a1 val) (h.check (kind fix) a)) (= (b1 val) (h.check (kind fix) b)) (jump b0 a1 b1)) ", "(block b0 ((p0 val) (p1 val)) (= (r val) (h.fx.add p0 p1)) (ret r))) ", "(func m ((x val) (y val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((x val) (y val)) (= (x1 val) (h.check (kind fix) x)) (= (y1 val) (h.check (kind fix) y)) (jump b0 x1 y1)) ", "(block b0 ((q0 val) (q1 val)) (= (r val) (call (sym l) q0 q1)) (ret r))) ", "(func c ((z val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((z val)) (= (k val) (h.const (i 7))) (jump b1)) ", "(block b1 () (= (k2 val) (h.refine k (fact fix))) (= (z2 val) (h.refine z (fact fix))) (= (r val) (call (sym m) k2 z2)) (ret r))))"))
							hm := func() any { if (alHead(p) == nil) { return nil }; return alTail(p) }()
							fs := func() any { if (hm == nil) { return nil }; return xaAirOptHInlineLocalFns(xaAirModFuncs(hm), map[any]any{}) }()
							fc := func() any { if (fs == nil) { return nil }; return xaAirOptStFindFnLoop(fs, "c") }()
							vr := func() any { if (fs == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("o2fold", nil, fs, nil)) }()
							return alAnd(
								(!(fc == nil)),
								func() any {
									return alAnd(
										(!(vr == nil)),
										func() any {
											return alAnd(
												alHead(vr),
												func() any {
													return ((xaAirOptStCountCallee(fc, "m") == 0) && (xaAirOptStCountCallee(fc, "l") == 0))
												},
											)
										},
									)
								},
							)
						}(),
						"o2-interpass-fold-3hop-verified",
					),
					xaAirOptStHcheckBpCheck(),
				},
				xaAirOptStSrngBinopChecks(),
			),
			append(
				xaAirOptSuSelftest(),
				append(xaAirOptKdSelftest(), append(xaAirOptKdRemSelftest(), xaAirOptR496Selftest())),
			),
		)
	}
}

// Verify `-O2` AIR-H inter-pass folding preserves `(kind u8-vec)` loop-header block params fed by `h.check` or `h.refine`.
// local
func xaAirOptStHcheckBpCheck() any {
	return xaAirOptLicmStCheck(
		func() any {
			p := xaAirParseStr(alCat("(air-module o2hchk ", "(func h ((x val)) -> (val) (attrs (effects trap) loop-opt) ", "(block e ((x val)) (= (k1 val) (h.const (i 1))) (= (r val) (h.fx.add x k1)) (ret r))) ", "(func lp ((w val) (a val) (i val)) -> (val) (attrs (effects read alloc move hp trap div noreturn) loop-opt) ", "(block e ((w val) (a val) (i val)) (= (w1 val) (h.check (kind u8-vec) w)) ", "(= (i1 val) (h.check (kind fix) i)) (= (ok b1) (h.is (kind u8-vec) a)) (br ok e2 bad)) ", "(block bad () (trap (sym type))) ", "(block e2 () (= (a1 val) (h.refine a (fact (kind u8-vec)))) (jump body_0 w1 a1 i1)) ", "(block body_0 ((bp_w val ((kind u8-vec))) (bp_a val ((kind u8-vec))) (bp_i val (fix))) (attrs loop-header) ", "(= (k8 val) (h.const (i 8))) (= (c b1) (h.fx.ge bp_i k8)) (br c done step)) ", "(block done () (= (pr val) (h.cons bp_w bp_a)) (ret pr)) ", "(block step () (= (ni val) (call (sym h) bp_i)) (jump body_0 bp_w bp_a ni))))"))
			hm := func() any { if (alHead(p) == nil) { return nil }; return alTail(p) }()
			fs := func() any { if (hm == nil) { return nil }; return xaAirOptHInlineLocalFns(xaAirModFuncs(hm), map[any]any{}) }()
			fl := func() any { if (fs == nil) { return nil }; return xaAirOptStFindFnLoop(fs, "lp") }()
			bid := func() any { if (fl == nil) { return nil }; return alGet(xaAirFnBlkidx(fl), "body_0") }()
			b0 := func() any { if numberp(bid) { return alVecRef(xaAirFnBlocks(fl), bid) }; return nil }()
			vr := func() any { if (fs == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("o2hchk", nil, fs, nil)) }()
			return alAnd(
				(!(b0 == nil)),
				func() any {
					return alAnd(
						(!(vr == nil)),
						func() any {
							return alAnd(
								alHead(vr),
								func() any {
									return ((xaAirOptStCountCallee(fl, "h") == 0) && (xaListLen(xaAirBlkParams(b0)) == 3))
								},
							)
						},
					)
				},
			)
		}(),
		"o2-hcheck-hrefine-kind-bp-kept",
	)
}

// W13-C `wproof` revalidation regressions on in-memory AIR-L (clauses cannot be parsed): the certified site stays on
// its twin, and every weakening (another compared value, opposite polarity, another constant or peer, operand
// substitution, a kill or a hoist above the guard, a W3 clause outside a twin or with a wrong fact, a clause-less or
// address-taken worker) is demoted to the checked same-rep partner and rejected by the strict backstop; the AIR-L
// peer drop removes stale `len-of` facts. Returns the failing labels (nil when all pass).
func xaAirWproofSelftest() any {
	site := "      (tailcall (sym __air_u_f) a b d))"
	w1 := []any{[]any{0, "w12", alCons(1, []any{alCons(1, 1)})}}
	w2 := []any{[]any{0, "w12", alCons(2, []any{alCons(1, 1)})}}
	tw := []any{alCons(0, alCons(1, []any{alCons(1, 1)}))}
	fOk := xaAirWproofStFn(xaAirWproofStSrc("s", "ok bad", "", site))
	f3 := xaAirWproofStFn(xaAirWproofStSrc("r1", "ok bad", "", site))
	w3 := []any{[]any{0, "w3", alCons(1, []any{alCons(1, 1)})}}
	cs := []any{
		alCons("pos", xaAirWproofStCaseP(fOk, w1, nil, true, nil)),
		alCons("other-value", xaAirWproofStCaseP(
			xaAirWproofStFn(xaAirWproofStSrc("r1", "ok bad", "", site)),
			w1,
			nil,
			nil,
			"f",
		)),
		alCons("polarity", xaAirWproofStCaseP(
			xaAirWproofStFn(xaAirWproofStSrc("s", "bad ok", "", site)),
			w1,
			nil,
			nil,
			"f",
		)),
		alCons("constant", xaAirWproofStCaseP(fOk, w2, nil, nil, "f")),
		alCons("substitution", xaAirWproofStCaseP(
			xaAirWproofStFn(xaAirWproofStSrc("s", "ok bad", "", "      (tailcall (sym __air_u_f) b a d))")),
			w1,
			nil,
			nil,
			"f",
		)),
		alCons("kill", xaAirWproofStCaseP(
			xaAirWproofStFn(xaAirWproofStSrc("s", "ok bad", "      (= (k val) (call (sym g) a))\n", site)),
			w1,
			nil,
			nil,
			"f",
		)),
		alCons("no-clause", xaAirWproofStCaseP(xaAirWproofStStrip(xaAirWproofStAttach(fOk, w1)), nil, true, nil, "f")),
		alCons("user-name", func() any {
			l := xaAirWproofLCheck(fOk)
			return (alEqual(xaAirWproofStCallee(l, "ok"), "__air_u_f") &&
				(xaAirWproofVerifyMod([]any{fOk}, nil) == nil))
		}()),
		alCons("w3-twin", xaAirWproofStCaseP(xaAirWproofStTwin(f3, tw), w3, nil, true, nil)),
		alCons("w3-checked", xaAirWproofStCaseP(f3, w3, nil, nil, "f")),
		alCons("w3-constant", xaAirWproofStCaseP(xaAirWproofStTwin(f3, tw), w2, nil, nil, "f")),
		alCons("w3-peer", xaAirWproofStCaseP(
			xaAirWproofStTwin(f3, []any{alCons(0, alCons(1, []any{alCons(2, 1)}))}),
			w3,
			nil,
			nil,
			"f",
		)),
		alCons("partners", (alEqual(xaAirWproofPartner("__air_u_f"), "f") &&
			alEqual(xaAirWproofPartner("__air_lamu_f_f64"), "__air_lam_f_f64"))),
		alCons("u2", pairp(
			xaAirWproofVerifyMod(
				[]any{
					xaAirWproofStFn(
						xaAirWproofStSrc(
							"s",
							"ok bad",
							"      (= (k val) (l.sym.addr (sym __air_u_f)))\n",
							"      (ret k))",
						),
					),
					xaAirWproofStCalleeTwin(),
				},
				nil,
			),
		)),
		alCons("cert-parse", (alHead(xaAirParseStr(
			xaAirWproofStSrc(
				"s",
				"ok bad",
				"      (= (k val) (h.const (i 0)) (facts (cert (len-lin 1))))\n",
				"      (ret k))",
			),
		)) == nil)),
		alCons("bounds", xaAirWproofStBoundsP()),
		alCons("peer-drop", xaAirWproofStPeerDropP()),
		alCons("ipa-partner", xaAirWproofIpaStP()),
	}
	return xaAirWproofStFails(cs, nil)
}

// Labels of the failing `(label . ok)` cases of `cs`.
func xaAirWproofStFails(cs any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else if alTruthy(alTail(alHead(cs))) {
		return xaAirWproofStFails(alTail(cs), acc)
	} else {
		return xaAirWproofStFails(alTail(cs), alCons(alHead(alHead(cs)), acc))
	}
}

