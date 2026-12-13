// [Alien pure view (go) | 194 fns, 0 structs | 0 effectful]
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

// Mask limit 2^58 (strictly inside 61-bit positive fixnums so all mask ops stay fixnum-exact).
// local
func xaAirOptLDmLim() any {
	return 288230376151711744
}

// Trailing-zero bitmask `(2^k - 1)` for non-negative `i64` constant `c` (`0 < c < 2^58`); 0 for odd, `2^58 - 1` for 0.
// True when `v` is an unboxed Alien fixnum integer (never an f64 or bignum, safe for `fx*` ops).
// local
func xaAirOptLDmFxP(v any) any {
	return alAnd(
		numberp(v),
		func() any {
			return alAnd((!f64p(v)), func() any { return xaAirLFixnumFits(v) })
		},
	)
}

// Bitmask of guaranteed trailing zeros of constant `c` within `[0, 2^58)`, or `0` otherwise.
// local
func xaAirOptLDmTzm(c any) any {
	if (!alTruthy(xaAirOptLDmFxP(c))) {
		return 0
	} else if (c == 0) {
		return alWrap((xaAirOptLDmLim() - 1))
	} else if ((c < 0) || (c >= xaAirOptLDmLim())) {
		return 0
	} else {
		return alWrap(((c & alWrap((0 - c))) - 1))
	}
}

// Fill all bits below MSB of positive mask `m < 2^58` -> `(2^(msb(m)+1) - 1)`, or `'all` if outside range.
// local
func xaAirOptLDmFillLow(m any) any {
	if alEq(m, alSym("all")) {
		return alSym("all")
	} else if (m == 0) {
		return 0
	} else if ((m < 0) || (m >= xaAirOptLDmLim())) {
		return alSym("all")
	} else {
		x1 := (m | alShr(m, 1))
		x2 := (x1 | alShr(x1, 2))
		x3 := (x2 | alShr(x2, 4))
		x4 := (x3 | alShr(x3, 8))
		x5 := (x4 | alShr(x4, 16))
		return (x5 | alShr(x5, 32))
	}
}

// Trailing-zero mask of operand `opnd` from `lzm`, or 0.
// local
func xaAirOptLDmOpLz(opnd any, lzm any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		return xaAirOptLDmTzm(xaAirVOpArg1(opnd))
	} else if alEq(tg, alSym("var")) {
		z := alGet(lzm, xaAirVOpArg1(opnd))
		if numberp(z) {
			return z
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// True when fact list `fl` contains any `(range ...)` fact (so narrow demand must not drop high-bit masks).
// local
func xaAirOptLDmHasRangeP(fl any) any {
	if (fl == nil) {
		return nil
	} else if (pairp(alHead(fl)) && alEqual(alHead(alHead(fl)), "range")) {
		return true
	} else {
		return xaAirOptLDmHasRangeP(alTail(fl))
	}
}

// Forward pass over instructions `i..n-1` recording guaranteed trailing-zero masks in `lzm`.
// local
func xaAirOptLDmLzInsts(insts any, i any, n any, valtbl any, lzm any) any {
	if (i >= n) {
		return lzm
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alHead(dsts) }; return nil }()
		dnm := func() any { if (d0 == nil) { return nil }; return xaAirVDstName(d0) }()
		dty := func() any { if (d0 == nil) { return "" }; return alStr(xaAirVDstType(d0)) }()
		z := func() any {
			if (dnm == nil) {
				return 0
			} else if (alEqual(op, "l.fix.word") && alEqual(dty, "val") && pairp(args)) {
				return (xaAirOptLDmOpLz(alHead(args), lzm) | 7)
			} else if (alEqual(op, "l.select") &&
				(alEqual(dty, "i64") || alEqual(dty, "val")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				pairp(alTail(alTail(args)))) {
				return (xaAirOptLDmOpLz(nth(1, args), lzm) & xaAirOptLDmOpLz(nth(2, args), lzm))
			} else if (!(alEqual(dty, "i64"))) {
				return 0
			} else if (alEqual(op, "l.val.bits") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				z0 := xaAirOptLDmOpLz(alHead(args), lzm)
				fxp := xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(alHead(args)), valtbl), "fix")
				if alTruthy(fxp) {
					return (z0 | 7)
				} else {
					return z0
				}
			} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub") || alEqual(op, "l.or") || alEqual(op, "l.xor")) &&
				pairp(args) &&
				pairp(alTail(args))) {
				return (xaAirOptLDmOpLz(nth(0, args), lzm) & xaAirOptLDmOpLz(nth(1, args), lzm))
			} else if (alEqual(op, "l.mul") && pairp(args) && pairp(alTail(args))) {
				return (xaAirOptLDmOpLz(nth(0, args), lzm) | xaAirOptLDmOpLz(nth(1, args), lzm))
			} else if (alEqual(op, "l.and") && pairp(args) && pairp(alTail(args))) {
				return (xaAirOptLDmOpLz(nth(0, args), lzm) | xaAirOptLDmOpLz(nth(1, args), lzm))
			} else if (alEqual(op, "l.shl") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
				k := xaAirVOpArg1(nth(1, args))
				if (alTruthy(xaAirOptLDmFxP(k)) && (k >= 0) && (k < 57)) {
					lim1 := alWrap((xaAirOptLDmLim() - 1))
					z0 := xaAirOptLDmOpLz(nth(0, args), lzm)
					low := alWrap((alWrap(alShl(1, k)) - 1))
					hi := alWrap(alShl((z0 & alShr(lim1, k)), k))
					return (low | hi)
				} else {
					return 0
				}
			} else {
				return 0
			}
		}()
		return xaAirOptLDmLzInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			func() any { if (z > 0) { return alPut(lzm, dnm, z) }; return lzm }(),
		)
	}
}

// If block `blk` ends in a fixnum entry-guard (`l.and x 7 == 0` branching to `next` vs `trap`), record `x -> 7` in `lzm`.
// local
func xaAirOptLDmLzGuard(blk any, blocks any, blkidx any, lzm any) any {
	g := xaAirOptLSlFixGuard(blk, blocks, blkidx)
	if (g == nil) {
		return lzm
	} else {
		d0 := alHead(xaAirInstDsts(nth(2, g)))
		return alPut(lzm, xaAirVDstName(d0), 7)
	}
}

// Compute forward trailing-zero map across all blocks `b..nb-1`.
// local
func xaAirOptLDmLzBlks(blocks any, b any, nb any, blkidx any, valtbl any, lzm any) any {
	if (b >= nb) {
		return lzm
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		__th_1 := lzm
		__th_2 := xaAirOptLDmLzInsts(insts, 0, alLen(insts), valtbl, __th_1)
		__th_3 := xaAirOptLDmLzGuard(blk, blocks, blkidx, __th_2)
		return xaAirOptLDmLzBlks(blocks, alWrap((b + 1)), nb, blkidx, valtbl, __th_3)
	}
}

// Merge demand `d` into demand map `dm` for SSA var `nm` (`'all` dominates); returns `(dm . changed)`.
// local
func xaAirOptLDmAdd(dm any, nm any, d any, chg any) any {
	cur := alGet(dm, nm)
	if alEq(cur, alSym("all")) {
		return alCons(dm, chg)
	} else if alEq(d, alSym("all")) {
		return alCons(alPut(dm, nm, alSym("all")), true)
	} else if (d == 0) {
		return alCons(dm, chg)
	} else if (cur == nil) {
		return alCons(alPut(dm, nm, d), true)
	} else {
		nv := (cur | d)
		if (nv == cur) {
			return alCons(dm, chg)
		} else {
			return alCons(alPut(dm, nm, nv), true)
		}
	}
}

// Merge demand `d` onto a flat list of `'var` operands `vs` (used inside `'blk-ref` args).
// local
func xaAirOptLDmMarkVars(vs any, d any, dm any, chg any) any {
	if (vs == nil) {
		return alCons(dm, chg)
	} else {
		o := alHead(vs)
		if alEq(xaAirVOpTag(o), alSym("var")) {
			r := xaAirOptLDmAdd(dm, xaAirVOpArg1(o), d, chg)
			return xaAirOptLDmMarkVars(alTail(vs), d, alHead(r), alTail(r))
		} else {
			return xaAirOptLDmMarkVars(alTail(vs), d, dm, chg)
		}
	}
}

// Merge demand `d` onto all `'var` operands in `ops`; returns `(dm . changed)`.
// local
func xaAirOptLDmMarkOps(ops any, d any, dm any, chg any) any {
	if (ops == nil) {
		return alCons(dm, chg)
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			r := xaAirOptLDmAdd(dm, xaAirVOpArg1(o), d, chg)
			return xaAirOptLDmMarkOps(alTail(ops), d, alHead(r), alTail(r))
		} else if alEq(tg, alSym("blk-ref")) {
			r := xaAirOptLDmMarkVars(nth(2, o), d, dm, chg)
			return xaAirOptLDmMarkOps(alTail(ops), d, alHead(r), alTail(r))
		} else if (alEq(tg, alSym("sw-arm")) && pairp(nth(2, o)) && alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
			r := xaAirOptLDmMarkVars(nth(2, nth(2, o)), d, dm, chg)
			return xaAirOptLDmMarkOps(alTail(ops), d, alHead(r), alTail(r))
		} else {
			return xaAirOptLDmMarkOps(alTail(ops), d, dm, chg)
		}
	}
}

// Propagate backward bit demand across one instruction `ins`; returns `(dm . changed)`.
// local
func xaAirOptLDmBackInst(ins any, valtbl any, dm any, chg any) any {
	dsts := xaAirInstDsts(ins)
	op0 := xaAirInstOp(ins)
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	args := xaAirInstArgs(ins)
	d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alHead(dsts) }; return nil }()
	dnm := func() any { if (d0 == nil) { return nil }; return xaAirVDstName(d0) }()
	dty := func() any { if (d0 == nil) { return "" }; return alStr(xaAirVDstType(d0)) }()
	od0 := func() any {
		if (dnm == nil) {
			return alSym("all")
		} else {
			v := alGet(dm, dnm)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}
	}()
	od := func() any { if (stringp(dnm) && alTruthy(xaAirOptLDmHasRangeP(xaAirVValFacts(dnm, valtbl)))) { return alSym("all") }; return od0 }()
	if (dnm == nil) {
		return xaAirOptLDmMarkOps(args, alSym("all"), dm, chg)
	} else if (alEqual(op, "l.fix.word") && alEqual(dty, "val") && pairp(args)) {
		nd := func() any { if numberp(od) { return (od | 7) }; return alSym("all") }()
		return xaAirOptLDmMarkOps([]any{nth(0, args)}, nd, dm, chg)
	} else if (alEqual(op, "l.val.bits") && alEqual(dty, "i64") && pairp(args)) {
		return xaAirOptLDmMarkOps([]any{nth(0, args)}, od, dm, chg)
	} else if (alEqual(op, "l.select") &&
		(alEqual(dty, "i64") || alEqual(dty, "val")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args)))) {
		r1 := xaAirOptLDmMarkOps([]any{nth(0, args)}, alSym("all"), dm, chg)
		return xaAirOptLDmMarkOps(alTail(args), od, alHead(r1), alTail(r1))
	} else if (!(alEqual(dty, "i64"))) {
		return xaAirOptLDmMarkOps(args, alSym("all"), dm, chg)
	} else if (alEqual(op, "l.and") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
		c := xaAirVOpArg1(nth(1, args))
		if (alTruthy(xaAirOptLDmFxP(c)) && (c >= 0) && (c < xaAirOptLDmLim())) {
			nd := func() any { if alEq(od, alSym("all")) { return c }; return (od & c) }()
			return xaAirOptLDmMarkOps([]any{nth(0, args)}, nd, dm, chg)
		} else {
			return xaAirOptLDmMarkOps(args, alSym("all"), dm, chg)
		}
	} else if ((alEqual(op, "l.or") || alEqual(op, "l.xor")) && pairp(args) && pairp(alTail(args))) {
		return xaAirOptLDmMarkOps(args, od, dm, chg)
	} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub") || alEqual(op, "l.mul") || alEqual(op, "l.neg")) &&
		pairp(args)) {
		return xaAirOptLDmMarkOps(args, xaAirOptLDmFillLow(od), dm, chg)
	} else if (alEqual(op, "l.shl") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
		k := xaAirVOpArg1(nth(1, args))
		if (alTruthy(xaAirOptLDmFxP(k)) && (k >= 0) && (k < 58) && numberp(od)) {
			return xaAirOptLDmMarkOps([]any{nth(0, args)}, alShr(od, k), dm, chg)
		} else {
			return xaAirOptLDmMarkOps(args, alSym("all"), dm, chg)
		}
	} else {
		return xaAirOptLDmMarkOps(args, alSym("all"), dm, chg)
	}
}

// Backward pass over instructions `i` down to `0`; returns `(dm . changed)`.
// local
func xaAirOptLDmBackInsts(insts any, i any, valtbl any, dm any, chg any) any {
	if (i < 0) {
		return alCons(dm, chg)
	} else {
		r := xaAirOptLDmBackInst(alVecRef(insts, i), valtbl, dm, chg)
		return xaAirOptLDmBackInsts(insts, alWrap((i - 1)), valtbl, alHead(r), alTail(r))
	}
}

// Backward pass over blocks `b` down to `0`; returns `(dm . changed)`.
// local
func xaAirOptLDmBackBlks(blocks any, b any, valtbl any, dm any, chg any) any {
	if (b < 0) {
		return alCons(dm, chg)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		r1 := func() any { if (tm == nil) { return alCons(dm, chg) }; return xaAirOptLDmMarkOps(xaAirTermArgs(tm), alSym("all"), dm, chg) }()
		insts := xaAirBlkInsts(blk)
		r2 := xaAirOptLDmBackInsts(insts, alWrap((alLen(insts) - 1)), valtbl, alHead(r1), alTail(r1))
		return xaAirOptLDmBackBlks(blocks, alWrap((b - 1)), valtbl, alHead(r2), alTail(r2))
	}
}

// Run backward demand propagation to fixpoint (up to `left` sweeps); returns converged map or nil if unconverged.
// local
func xaAirOptLDmBackFix(blocks any, nb any, valtbl any, dm any, left any) any {
	if (left <= 0) {
		return nil
	} else {
		r := xaAirOptLDmBackBlks(blocks, alWrap((nb - 1)), valtbl, dm, nil)
		if (alTail(r) == nil) {
			return alHead(r)
		} else {
			return xaAirOptLDmBackFix(blocks, nb, valtbl, alHead(r), alWrap((left - 1)))
		}
	}
}

// Find the FIRST redundant `(= (v i64) (l.and x (i M)))` in `insts[i..n-1]`; returns `(cons vnm x-op)` or nil.
// Committing one mask removal per sweep and recomputing `lzm`/`dm` prevents simultaneous removals from invalidating each other.
// local
func xaAirOptLDmFindOneInsts(insts any, i any, n any, lzm any, dm any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		if (alEqual(op, "l.and") &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
			vnm := xaAirVDstName(alHead(dsts))
			m := xaAirVOpArg1(nth(1, args))
			d := alGet(dm, vnm)
			if (alTruthy(xaAirOptLDmFxP(m)) &&
				(m > 0) &&
				(m < xaAirOptLDmLim()) &&
				numberp(d) &&
				(d > 0) &&
				(d < xaAirOptLDmLim())) {
				cleared := alWrap((d - (d & m)))
				lzx := xaAirOptLDmOpLz(nth(0, args), lzm)
				if ((cleared & lzx) == cleared) {
					return alCons(vnm, nth(0, args))
				} else {
					return xaAirOptLDmFindOneInsts(insts, alWrap((i + 1)), n, lzm, dm)
				}
			} else {
				return xaAirOptLDmFindOneInsts(insts, alWrap((i + 1)), n, lzm, dm)
			}
		} else {
			return xaAirOptLDmFindOneInsts(insts, alWrap((i + 1)), n, lzm, dm)
		}
	}
}

// Find the FIRST redundant mask across blocks `b..nb-1`; returns `(cons vnm x-op)` or nil.
// local
func xaAirOptLDmFindOneBlks(blocks any, b any, nb any, lzm any, dm any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		hit := xaAirOptLDmFindOneInsts(insts, 0, alLen(insts), lzm, dm)
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirOptLDmFindOneBlks(blocks, alWrap((b + 1)), nb, lzm, dm)
		}
	}
}

// Drop the single dead `(= (vnm ...) ...)` definition across blocks `b..nb-1` immediately after substituting `vnm -> x`.
// local
func xaAirOptLDmDropDefInsts(insts any, i any, n any, vnm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		matchP := (pairp(dsts) && (alTail(dsts) == nil) && alEqual(xaAirVDstName(alHead(dsts)), vnm))
		return xaAirOptLDmDropDefInsts(
			insts,
			alWrap((i + 1)),
			n,
			vnm,
			func() any { if alTruthy(matchP) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// local
func xaAirOptLDmDropDefBlks(blocks any, b any, nb any, vnm any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		ni := xaAirOptLDmDropDefInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), vnm, nil)
		return xaAirOptLDmDropDefBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			vnm,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				ni,
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Iterate single-mask removals up to `rem` sweeps, recomputing `lzm` and `dm` fresh after every removal.
// local
func xaAirOptLDmElimIter(blocks any, nb any, blkidx any, vt any, rem any, chg any) any {
	if (rem <= 0) {
		return alCons(blocks, chg)
	} else {
		lzm := xaAirOptLDmLzBlks(blocks, 0, nb, blkidx, vt, map[any]any{})
		dm1 := xaAirOptLDmBackFix(blocks, nb, vt, map[any]any{}, 8)
		hit := func() any { if (dm1 == nil) { return nil }; return xaAirOptLDmFindOneBlks(blocks, 0, nb, lzm, dm1) }()
		if (hit == nil) {
			return alCons(blocks, chg)
		} else {
			rep := alPut(map[any]any{}, alHead(hit), alTail(hit))
			b1 := xaAirOptLSlApplySm(blocks, 0, nb, rep, nil)
			b2 := xaAirOptLDmDropDefBlks(b1, 0, nb, alHead(hit), nil)
			return xaAirOptLDmElimIter(b2, nb, blkidx, vt, alWrap((rem - 1)), true)
		}
	}
}

// Stamp `(attr tag0 t)` onto any `(l.fix.word x)` lacking `tag0` whose input `x` has proven `lz >= 7` in `lzm`.
// local
func xaAirOptLDmTag0Insts(insts any, i any, n any, lzm any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		at := xaAirInstAttrs(ins)
		addT0 := (alEqual(op, "l.fix.word") &&
			pairp(args) &&
			(!(alTruthy(xaAirVHasAttrP(at, "tag0")))) &&
			((xaAirOptLDmOpLz(alHead(args), lzm) & 7) == 7))
		nins := func() any {
			if alTruthy(addT0) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					op0,
					args,
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					alCons([]any{"tag0", true}, at),
				)
			} else {
				return ins
			}
		}()
		return xaAirOptLDmTag0Insts(
			insts,
			alWrap((i + 1)),
			n,
			lzm,
			alCons(nins, acc),
			alOr(chg, func() any { return addT0 }),
		)
	}
}

// Apply `xa-air-opt-l-dm-tag0-insts` across blocks `b..nb-1`; returns `(blocks1 . changed)`.
// local
func xaAirOptLDmTag0Blks(blocks any, b any, nb any, lzm any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirOptLDmTag0Insts(insts, 0, alLen(insts), lzm, nil, nil)
		nblk := func() any {
			if alTruthy(alTail(r)) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirOptLDmTag0Blks(
			blocks,
			alWrap((b + 1)),
			nb,
			lzm,
			alCons(nblk, acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// Public AIR-L pass: eliminate `i64` `l.and x (i M)` masks one-at-a-time with fresh demand/known-zero recomputation,
// then compute fresh `lzm` on the rewritten IR before re-stamping proven `(attr tag0 t)` on `l.fix.word`.
func xaAirOptLDemandedMaskFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if (nb <= 0) {
		return fn
	} else {
		vt := xaAirFnValtbl(fn)
		bi := xaAirFnBlkidx(fn)
		er := xaAirOptLDmElimIter(blocks, nb, bi, vt, 64, nil)
		b1 := alHead(er)
		lzmFinal := xaAirOptLDmLzBlks(b1, 0, nb, bi, vt, map[any]any{})
		t0r := xaAirOptLDmTag0Blks(b1, 0, nb, lzmFinal, nil, nil)
		if ((alTail(er) == nil) && (alTail(t0r) == nil)) {
			return fn
		} else {
			return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, alHead(t0r), bi))
		}
	}
}

// Check if block `blk` is a pure 3-inst fixnum type-guard (`l.val.bits p; l.and 7; l.eq 0; br c next trap`).
// Returns `(list pnm next-id bits-inst m1-nm c2-nm)` or nil.
func xaAirOptLSlFixGuard(blk any, blks any, blkidx any) any {
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if ((!(alLen(insts) == 3)) ||
		(tm == nil) ||
		alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		i1 := alVecRef(insts, 1)
		i2 := alVecRef(insts, 2)
		targs := xaAirTermArgs(tm)
		if (alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
			alEqual(alStr(xaAirInstOp(i1)), "l.and") &&
			alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
			(xaListLen(targs) == 3) &&
			alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
			(nth(2, nth(1, targs)) == nil) &&
			alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref")) &&
			(nth(2, nth(2, targs)) == nil) &&
			pairp(xaAirInstArgs(i0)) &&
			alEq(xaAirVOpTag(alHead(xaAirInstArgs(i0))), alSym("var"))) {
			b0 := xaAirVDstName(alHead(xaAirInstDsts(i0)))
			a1 := xaAirInstArgs(i1)
			m1 := xaAirVDstName(alHead(xaAirInstDsts(i1)))
			a2 := xaAirInstArgs(i2)
			c2 := xaAirVDstName(alHead(xaAirInstDsts(i2)))
			tid := alGet(blkidx, nth(1, nth(1, targs)))
			fid := alGet(blkidx, nth(1, nth(2, targs)))
			if (pairp(a1) &&
				pairp(alTail(a1)) &&
				alEqual(nth(0, a1), []any{alSym("var"), b0}) &&
				alEqual(nth(1, a1), []any{alSym("imm-i"), 7}) &&
				pairp(a2) &&
				pairp(alTail(a2)) &&
				alEqual(nth(0, a2), []any{alSym("var"), m1}) &&
				alEqual(nth(1, a2), []any{alSym("imm-i"), 0}) &&
				alEqual(nth(0, targs), []any{alSym("var"), c2}) &&
				numberp(tid) &&
				numberp(fid) &&
				alTruthy(func() any {
					fb := alVecRef(blks, fid)
					ft := xaAirBlkTerm(fb)
					return ((alLen(xaAirBlkInsts(fb)) == 0) && (!(ft == nil)) && alEqual(alStr(xaAirTermOp(ft)), "trap"))
				}())) {
				return []any{xaAirVOpArg1(alHead(xaAirInstArgs(i0))), tid, i0, m1, c2}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// True when none of the dropped peeled-guard temporary SSA names in `drops` are referenced by `insts` or `rv`.
// local
func xaAirOptLSlDropsUnusedP(drops any, insts any, rv any) any {
	if (drops == nil) {
		return true
	} else if (alTruthy(xaAirOptLIcOpsUseP([]any{rv}, alHead(drops))) ||
		alTruthy(xaAirOptLIcVecUsesP(insts, 0, alLen(insts), alHead(drops)))) {
		return nil
	} else {
		return xaAirOptLSlDropsUnusedP(alTail(drops), insts, rv)
	}
}

// Walk linear fixnum entry-guard blocks from `bid` to a single pure straight-line body block.
// Returns `(list body-blk guarded-pnames-set hoisted-bits-insts-fwd)` or nil.
// local
func xaAirOptLSlPeelGuards(bid any, blks any, blkidx any, left any, gpM any, bitsAcc any, drops any) any {
	if (left <= 0) {
		return nil
	} else {
		blk := alVecRef(blks, bid)
		rv := xaAirOptLIcRet1(blk)
		if (!(rv == nil)) {
			insts := xaAirBlkInsts(blk)
			if ((alLen(insts) <= 280) &&
				alEq(xaAirVOpTag(rv), alSym("var")) &&
				(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))) &&
				alTruthy(xaAirOptLIcArmOkP(insts, 0, alLen(insts))) &&
				alTruthy(xaAirOptLSlDropsUnusedP(drops, insts, rv))) {
				return []any{blk, gpM, reverse(bitsAcc)}
			} else {
				return nil
			}
		} else {
			g := xaAirOptLSlFixGuard(blk, blks, blkidx)
			if (g == nil) {
				return nil
			} else {
				return xaAirOptLSlPeelGuards(
					nth(1, g),
					blks,
					blkidx,
					alWrap((left - 1)),
					alPut(gpM, nth(0, g), true),
					alCons(nth(2, g), bitsAcc),
					alCons(nth(3, g), alCons(nth(4, g), drops)),
				)
			}
		}
	}
}

// True when fact list `fs` contains only `"fix"` and/or `("range" lo hi)` facts (never var-referencing facts like `len-of`).
// Allow `"fix"`, `(range lo hi)`, `(len-is K)`, and `(kind T)` facts on loop-splice candidates.
// local
func xaAirOptLSlFactsOkP(fs any) any {
	if (fs == nil) {
		return true
	} else if alEqual(alStr(alHead(fs)), "fix") {
		return xaAirOptLSlFactsOkP(alTail(fs))
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		pairp(alTail(alHead(fs))) &&
		pairp(alTail(alTail(alHead(fs)))) &&
		numberp(nth(1, alHead(fs))) &&
		numberp(nth(2, alHead(fs)))) {
		return xaAirOptLSlFactsOkP(alTail(fs))
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "len-is") &&
		pairp(alTail(alHead(fs))) &&
		(alTail(alTail(alHead(fs))) == nil) &&
		numberp(nth(1, alHead(fs)))) {
		return xaAirOptLSlFactsOkP(alTail(fs))
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		(alTail(alTail(alHead(fs))) == nil)) {
		return xaAirOptLSlFactsOkP(alTail(fs))
	} else {
		return nil
	}
}

// Seed `gp-m` with every parameter in `ps` that carries `"fix"`, returning `'reject` on any non-fix/non-range fact.
// local
func xaAirOptLSlSeedParamFix(ps any, gpM any) any {
	if (ps == nil) {
		return gpM
	} else {
		p := alHead(ps)
		fs := xaAirVParamFacts(p)
		if (fs == nil) {
			return xaAirOptLSlSeedParamFix(alTail(ps), gpM)
		} else if alTruthy(xaAirOptLSlFactsOkP(fs)) {
			return xaAirOptLSlSeedParamFix(
				alTail(ps),
				func() any { if alTruthy(xaAirVHasFactP(fs, "fix")) { return alPut(gpM, xaAirVParamName(p), true) }; return gpM }(),
			)
		} else {
			return alSym("reject")
		}
	}
}

// True when every parameter in `ps` carries only plain, `(fix)`, or `(range lo hi)` facts.
// local
func xaAirOptLSlParamsFixOnlyP(ps any) any {
	return (!(alEq(xaAirOptLSlSeedParamFix(ps, map[any]any{}), alSym("reject"))))
}

// Collect `l.fix.word` and fixnum `h.const` definitions across `insts[i..n-1]` into `gp`.
// local
func xaAirOptLSlFixInsts(insts any, i any, n any, gp any) any {
	if (i >= n) {
		return gp
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alHead(dsts) }; return nil }()
		dnm := func() any { if (d0 == nil) { return nil }; return xaAirVDstName(d0) }()
		isFx := alAnd(
			stringp(dnm),
			func() any {
				return alOr(
					alEqual(op, "l.fix.word"),
					func() any {
						return alAnd(
							alEqual(op, "h.const"),
							func() any {
								return alAnd(
									pairp(args),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")),
											func() any {
												return alAnd(
													numberp(xaAirVOpArg1(alHead(args))),
													func() any {
														return xaAirLFixnumFits(xaAirVOpArg1(alHead(args)))
													},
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
		return xaAirOptLSlFixInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(isFx) { return alPut(gp, dnm, true) }; return gp }(),
		)
	}
}

// Collect `l.fix.word` and fixnum `h.const` definitions across `blks[b..nb-1]` into `gp`.
// local
func xaAirOptLSlFixBlks(blks any, b any, nb any, gp any) any {
	if (b >= nb) {
		return gp
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirOptLSlFixBlks(blks, alWrap((b + 1)), nb, xaAirOptLSlFixInsts(insts, 0, alLen(insts), gp))
	}
}

// Candidate descriptor `(list fn body-blk gp-m bits-insts)` for a straight-line pure helper, or nil.
// local
func xaAirOptLSlCandDesc(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	vt := xaAirFnValtbl(fn)
	if ((nb <= 0) ||
		(!mapp(xaAirFnBlkidx(fn))) ||
		(!mapp(vt)) ||
		(!(alEqual(xaAirFnCaps(fn), 0))) ||
		alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn)) ||
		(!(alTruthy(xaAirOptHInlineParamsOkP(xaAirFnParams(fn), vt)))) ||
		(!(xaListLen(xaAirFnRets(fn)) == 1))) {
		return nil
	} else {
		ep := xaAirBlkParams(alVecRef(blks, 0))
		bps := func() any { if (ep == nil) { return xaAirFnParams(fn) }; return ep }()
		gp0 := xaAirOptLSlSeedParamFix(bps, map[any]any{})
		if alEq(gp0, alSym("reject")) {
			return nil
		} else {
			r := xaAirOptLSlPeelGuards(0, blks, xaAirFnBlkidx(fn), 8, gp0, nil, nil)
			if (r == nil) {
				return nil
			} else {
				return []any{fn, nth(0, r), nth(1, r), nth(2, r)}
			}
		}
	}
}

// Index pure straight-line helpers (incl. guarded `ffi-export` helpers) by function name.
// local
func xaAirOptLSlCollect(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		d := xaAirOptLSlCandDesc(alHead(fns))
		return xaAirOptLSlCollect(
			alTail(fns),
			func() any { if (d == nil) { return m }; return alPut(m, alStr(xaAirFnName(alHead(fns))), d) }(),
		)
	}
}

// Check that every caller argument's type in `caller-vt` matches its corresponding callee parameter type.
// local
func xaAirOptLSlArgsTyOkP(ps any, args any, callerVt any) any {
	if ((ps == nil) && (args == nil)) {
		return true
	} else if ((ps == nil) || (args == nil)) {
		return nil
	} else {
		aty := xaAirVOpType(alHead(args), callerVt)
		if ((!(aty == nil)) && alEqual(alStr(aty), alStr(xaAirVParamType(alHead(ps))))) {
			return xaAirOptLSlArgsTyOkP(alTail(ps), alTail(args), callerVt)
		} else {
			return nil
		}
	}
}

// Walk linear single-pred entry fixnum guards of a caller function to collect entry-proved fixnum params.
// local
func xaAirOptLSlEntryFixWalk(bid any, blks any, blkidx any, ic any, seen any, left any, fm any) any {
	if ((left <= 0) || alHas(seen, bid)) {
		return fm
	} else {
		g := xaAirOptLSlFixGuard(alVecRef(blks, bid), blks, blkidx)
		if (g == nil) {
			return fm
		} else {
			nid := nth(1, g)
			if ((nid == 0) || (!(alGet(ic, nid) == 1))) {
				return fm
			} else {
				return xaAirOptLSlEntryFixWalk(
					nid,
					blks,
					blkidx,
					ic,
					alPut(seen, bid, true),
					alWrap((left - 1)),
					alPut(fm, nth(0, g), true),
				)
			}
		}
	}
}

// Collect vars in `insts[i..n-1]` statically known to hold tagged fixnums (`l.fix.word`, integer `h.const`, or `l.select`).
// local
func xaAirOptLSlInstsFix(insts any, i any, n any, fm any) any {
	if (i >= n) {
		return fm
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		if (!(pairp(dsts) && (alTail(dsts) == nil))) {
			return xaAirOptLSlInstsFix(insts, alWrap((i + 1)), n, fm)
		} else {
			dn := xaAirVDstName(alHead(dsts))
			op0 := xaAirInstOp(ins)
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			args := xaAirInstArgs(ins)
			isFx := func() any {
				if alEqual(op, "l.fix.word") {
					return true
				} else if (alEqual(op, "h.const") &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
					alTruthy(func() any {
						k := xaAirVOpArg1(alHead(args))
						return (numberp(k) && (!f64p(k)) && (k >= -1152921504606846976) && (k <= 1152921504606846975))
					}())) {
					return true
				} else if (alEqual(op, "l.select") &&
					(xaListLen(args) == 3) &&
					alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
					alHas(fm, xaAirVOpArg1(nth(1, args))) &&
					alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
					alHas(fm, xaAirVOpArg1(nth(2, args)))) {
					return true
				} else {
					return nil
				}
			}()
			return xaAirOptLSlInstsFix(
				insts,
				alWrap((i + 1)),
				n,
				func() any { if alTruthy(isFx) { return alPut(fm, dn, true) }; return fm }(),
			)
		}
	}
}

// Sweep all blocks `b..nb-1` to collect known-fixnum SSA vars into `fm`.
// local
func xaAirOptLSlBlksFix(blks any, b any, nb any, fm any) any {
	if (b >= nb) {
		return fm
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirOptLSlBlksFix(blks, alWrap((b + 1)), nb, xaAirOptLSlInstsFix(insts, 0, alLen(insts), fm))
	}
}

// Build caller known-fixnum var map (entry-guarded params when no catch handler exists + `l.fix.word` + int `h.const` + `l.select`).
// Note: `xa-air-opt-l-sl-fix-guard` requires every failure edge to be an empty 0-inst `(trap ...)` block with 0 successors,
// and each peeled guard block has strictly 3 pure ALU ops (0 calls), so every call in `fn` is strictly dominated by all peeled guards.
// local
func xaAirOptLSlCallerFixMap(fn any, blks any, nb any) any {
	bi := xaAirFnBlkidx(fn)
	ic := xaAirOptLIcIncnts(blks, 0, nb, bi, map[any]any{})
	__th_1 := func() any { if ((nb > 0) && (!(alTruthy(xaAirOptHasHandlerP(blks, 0, nb))))) { return xaAirOptLSlEntryFixWalk(0, blks, bi, ic, map[any]any{}, 8, map[any]any{}) }; return map[any]any{} }()
	__th_2 := xaAirOptLSlBlksFix(blks, 0, nb, __th_1)
	return xaAirOptLSlBlksFix(blks, 0, nb, __th_2)
}

// Check that every guarded or `(fix)`-annotated parameter in `gp-m` receives a caller argument proven `fix` in `caller-vt` or `caller-fm`.
// local
func xaAirOptLSlArgsFixP(ps any, args any, gpM any, callerVt any, callerFm any) any {
	if ((ps == nil) || (args == nil)) {
		return true
	} else if alHas(gpM, xaAirVParamName(alHead(ps))) {
		if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alTruthy(func() any {
				an := xaAirVOpArg1(alHead(args))
				return alOr(
					alHas(callerFm, an),
					func() any {
						return xaAirVHasFactP(xaAirVValFacts(an, callerVt), "fix")
					},
				)
			}())) {
			return xaAirOptLSlArgsFixP(alTail(ps), alTail(args), gpM, callerVt, callerFm)
		} else {
			return nil
		}
	} else {
		return xaAirOptLSlArgsFixP(alTail(ps), alTail(args), gpM, callerVt, callerFm)
	}
}

// Substitute one AIR operand through var-replacement map `sm` (var-name -> operand).
// local
func xaAirOptLSlSubOp(o any, sm any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("var")) {
		h := alGet(sm, xaAirVOpArg1(o))
		if (h == nil) {
			return o
		} else {
			return h
		}
	} else if alEq(tg, alSym("blk-ref")) {
		return []any{alSym("blk-ref"), nth(1, o), xaAirOptLSlSubOps(nth(2, o), sm, nil)}
	} else if (alEq(tg, alSym("sw-arm")) && pairp(nth(2, o)) && alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
		br := nth(2, o)
		return []any{
			alSym("sw-arm"),
			nth(1, o),
			[]any{alSym("blk-ref"), nth(1, br), xaAirOptLSlSubOps(nth(2, br), sm, nil)},
		}
	} else {
		return o
	}
}

// Substitute an operand list through `sm`.
// local
func xaAirOptLSlSubOps(ops any, sm any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLSlSubOps(alTail(ops), sm, alCons(xaAirOptLSlSubOp(alHead(ops), sm), acc))
	}
}

// Seed parameter substitution map `p_i -> arg_i`.
// local
func xaAirOptLSlBindParams(ps any, args any, sm any) any {
	if ((ps == nil) || (args == nil)) {
		return sm
	} else {
		return xaAirOptLSlBindParams(
			alTail(ps),
			alTail(args),
			alPut(sm, xaAirVParamName(alHead(ps)), alHead(args)),
		)
	}
}

// Splice renamed callee instructions `i..n-1` onto `acc`, extending local rename map `lm`.
// local
func xaAirOptLSlSplice(cinsts any, i any, n any, pfx any, lm any, acc any) any {
	if (i >= n) {
		return alCons(acc, lm)
	} else {
		ins := alVecRef(cinsts, i)
		d0 := alHead(xaAirInstDsts(ins))
		onm := xaAirVDstName(d0)
		nnm := alCat(pfx, onm)
		nargs := xaAirOptLSlSubOps(xaAirInstArgs(ins), lm, nil)
		nins := xaAirMkInst(
			[]any{[]any{nnm, xaAirVDstType(d0)}},
			xaAirInstOp(ins),
			nargs,
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
		return xaAirOptLSlSplice(
			cinsts,
			alWrap((i + 1)),
			n,
			pfx,
			alPut(lm, onm, []any{alSym("var"), nnm}),
			alCons(nins, acc),
		)
	}
}

// Splice renamed callee list instructions onto `acc`, extending local rename map `lm`.
// local
func xaAirOptLSlSpliceList(xs any, pfx any, lm any, acc any) any {
	if (xs == nil) {
		return alCons(acc, lm)
	} else {
		ins := alHead(xs)
		d0 := alHead(xaAirInstDsts(ins))
		onm := xaAirVDstName(d0)
		nnm := alCat(pfx, onm)
		nargs := xaAirOptLSlSubOps(xaAirInstArgs(ins), lm, nil)
		nins := xaAirMkInst(
			[]any{[]any{nnm, xaAirVDstType(d0)}},
			xaAirInstOp(ins),
			nargs,
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
		return xaAirOptLSlSpliceList(
			alTail(xs),
			pfx,
			alPut(lm, onm, []any{alSym("var"), nnm}),
			alCons(nins, acc),
		)
	}
}

// True when no key in `ks` starts with string prefix `pfx`.
// local
func xaAirOptLSlPfxFreeKeysP(ks any, pfx any, plen any) any {
	if (ks == nil) {
		return true
	} else if alTruthy(func() any {
		k := alHead(ks)
		return alAnd(
			stringp(k),
			func() any {
				return alAnd((alLen(k) >= plen), func() any { return stringEqAt(k, 0, pfx) })
			},
		)
	}()) {
		return nil
	} else {
		return xaAirOptLSlPfxFreeKeysP(alTail(ks), pfx, plen)
	}
}

// Choose a fresh prefix `<base><k>_` guaranteed unused as a prefix of any SSA var or block label in `fn`.
// local
func xaAirOptLSlFreshPfx(base any, vks any, bks any, k any) any {
	pfx := alCat(base, alCat(alStr(k), "_"))
	if (alTruthy(xaAirOptLSlPfxFreeKeysP(vks, pfx, alLen(pfx))) &&
		alTruthy(xaAirOptLSlPfxFreeKeysP(bks, pfx, alLen(pfx)))) {
		return pfx
	} else {
		return xaAirOptLSlFreshPfx(base, vks, bks, alWrap((k + 1)))
	}
}

// True when a direct `call`/`call.u` instruction has no attributes or ownership facts blocking AIR-L splicing
// (a `(ret-guard "fix")` attr is allowed iff the callee's return value is independently proved `"fix"` at the splice site).
// local
func xaAirOptLSlCallAttrsOkP(ins any, callerVt any) any {
	attrs := xaAirInstAttrs(ins)
	facts := xaAirInstFacts(ins)
	rg := xaAirVGetAttr(attrs, "ret-guard")
	return ((!(alTruthy(xaAirVHasAttrP(attrs, "noinline")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "cap")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "caps")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "abi")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "handler")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "safepoint")))) &&
		((rg == nil) || alEqual(alTail(rg), "fix")) &&
		(!(alTruthy(xaAirVHasFactP(facts, "unique")))) &&
		(!(alTruthy(xaAirVHasFactP(facts, "consuming")))) &&
		(!(alTruthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), callerVt)))))
}

// True when any parameter in `ps` carries declared AIR facts that caller arguments must cover.
// local
func xaAirOptLSlParamsHaveFactsP(ps any) any {
	if (ps == nil) {
		return nil
	} else if (!(xaAirVParamFacts(alHead(ps)) == nil)) {
		return true
	} else {
		return xaAirOptLSlParamsHaveFactsP(alTail(ps))
	}
}

// Tighten `[lo . hi]` range `r` of var `vn` using dominating single-pred branch bounds `(lo-m . hi-m)` in `dom-b`.
// local
func xaAirOptLSlApplyDomB(vn any, r any, domB any) any {
	if ((r == nil) || (domB == nil)) {
		return r
	} else {
		loM := alHead(domB)
		hiM := alTail(domB)
		lo0 := alHead(r)
		hi0 := alTail(r)
		lo1 := func() any {
			if alHas(loM, vn) {
				dl := alGet(loM, vn)
				if (dl > lo0) {
					return dl
				} else {
					return lo0
				}
			} else {
				return lo0
			}
		}()
		hi1 := func() any {
			if alHas(hiM, vn) {
				dh := alGet(hiM, vn)
				if (dh < hi0) {
					return dh
				} else {
					return hi0
				}
			} else {
				return hi0
			}
		}()
		if (lo1 <= hi1) {
			return alCons(lo1, hi1)
		} else {
			return r
		}
	}
}

// Extract proven `[lo . hi]` untagged fixnum range from a leaf `i64` bits operand (`l.val.bits` or `imm-i` mult-of-8).
// local
func xaAirOptLSlBitsLeaf(opnd any, valtbl any, blocks any, domB any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		if (numberp(k) && (!f64p(k)) && (alMod(k, 8) == 0) && alTruthy(xaAirOptLAfS60P(k))) {
			return alCons(alDiv(k, 8), alDiv(k, 8))
		} else {
			return nil
		}
	} else if alEq(tg, alSym("var")) {
		ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
		b := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
		idx := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
		if (!(numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0))) {
			return nil
		} else {
			ins := alVecRef(xaAirBlkInsts(alVecRef(blocks, b)), idx)
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (alEqual(op, "l.val.bits") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				vn := xaAirVOpArg1(alHead(as))
				return xaAirOptLSlApplyDomB(vn, xaAirOptKbParamRng(xaAirVValFacts(vn, valtbl)), domB)
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Extract proven `[lo . hi]` untagged fixnum range from a leaf or `l.add`/`l.sub` of two leaf `i64` bits operands.
// local
func xaAirOptLSlBitsRange(opnd any, valtbl any, blocks any, domB any) any {
	r0 := xaAirOptLSlBitsLeaf(opnd, valtbl, blocks, domB)
	if pairp(r0) {
		return r0
	} else if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
		b := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
		idx := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
		if (!(numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0))) {
			return nil
		} else {
			ins := alVecRef(xaAirBlkInsts(alVecRef(blocks, b)), idx)
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
				r1 := xaAirOptLSlBitsLeaf(nth(0, as), valtbl, blocks, domB)
				r2 := xaAirOptLSlBitsLeaf(nth(1, as), valtbl, blocks, domB)
				if (pairp(r1) && pairp(r2)) {
					nlo := func() any { if alEqual(op, "l.add") { return (alHead(r1) + alHead(r2)) }; return (alHead(r1) - alTail(r2)) }()
					nhi := func() any { if alEqual(op, "l.add") { return (alTail(r1) + alTail(r2)) }; return (alTail(r1) - alHead(r2)) }()
					if (alTruthy(xaAirOptLAfS60P(nlo)) && alTruthy(xaAirOptLAfS60P(nhi))) {
						return alCons(nlo, nhi)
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

// Extract proven `[lo . hi]` fixnum range from constant `h.const`/`imm-i`, `l.fix.word (l.and _ (i 8*m))`,
// or `l.fix.word` of ranged `l.val.bits` / `l.add`/`l.sub` expression (tightened by `dom-b`), or nil.
// local
func xaAirOptLSlArgRangeLeaf(a any, valtbl any, blocks any, domB any) any {
	if (alEq(xaAirVOpTag(a), alSym("imm-i")) && alTruthy(xaAirOptLAfS60P(xaAirVOpArg1(a)))) {
		return alCons(xaAirVOpArg1(a), xaAirVOpArg1(a))
	} else if alEq(xaAirVOpTag(a), alSym("var")) {
		an := xaAirVOpArg1(a)
		pr := xaAirOptLSlApplyDomB(an, xaAirOptKbParamRng(xaAirVValFacts(an, valtbl)), domB)
		if pairp(pr) {
			return pr
		} else {
			ve := xaAirVValEntry(an, valtbl)
			b := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
			idx := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
			if (numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0)) {
				ins := alVecRef(xaAirBlkInsts(alVecRef(blocks, b)), idx)
				op := alStr(xaAirInstOp(ins))
				as := xaAirInstArgs(ins)
				if (alEqual(op, "h.const") &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
					alTruthy(xaAirOptLAfS60P(xaAirVOpArg1(alHead(as))))) {
					return alCons(xaAirVOpArg1(alHead(as)), xaAirVOpArg1(alHead(as)))
				} else if (alEqual(op, "l.fix.word") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
					br := xaAirOptLSlBitsRange(alHead(as), valtbl, blocks, domB)
					if pairp(br) {
						return br
					} else {
						ve2 := xaAirVValEntry(xaAirVOpArg1(alHead(as)), valtbl)
						b2 := func() any { if (ve2 == nil) { return -1 }; return nth(3, ve2) }()
						i2 := func() any { if (ve2 == nil) { return -1 }; return nth(4, ve2) }()
						if (numberp(b2) && (b2 >= 0) && numberp(i2) && (i2 >= 0)) {
							in2 := alVecRef(xaAirBlkInsts(alVecRef(blocks, b2)), i2)
							vi := func() any { if alEqual(alStr(xaAirInstOp(in2)), "l.and") { return xaAirOptLAfVarImm(xaAirInstArgs(in2)) }; return nil }()
							if ((!(vi == nil)) && alTruthy(xaAirOptLAfU60P(alTail(vi))) && (alMod(alTail(vi), 8) == 0)) {
								return alCons(0, alDiv(alTail(vi), 8))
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
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Extend `xa-air-opt-l-sl-arg-range-leaf` by one `l.select` join (`min(lo1, lo2) .. max(hi1, hi2)`).
// local
func xaAirOptLSlArgRangeDh(a any, valtbl any, blocks any, domHi any) any {
	r0 := xaAirOptLSlArgRangeLeaf(a, valtbl, blocks, domHi)
	if (!(r0 == nil)) {
		return r0
	} else if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(a), valtbl)
		b := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
		idx := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
		if (!(numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0))) {
			return nil
		} else {
			ins := alVecRef(xaAirBlkInsts(alVecRef(blocks, b)), idx)
			as := xaAirInstArgs(ins)
			if (alEqual(alStr(xaAirInstOp(ins)), "l.select") && (xaListLen(as) == 3)) {
				r1 := xaAirOptLSlArgRangeLeaf(nth(1, as), valtbl, blocks, domHi)
				r2 := xaAirOptLSlArgRangeLeaf(nth(2, as), valtbl, blocks, domHi)
				if ((!(r1 == nil)) && (!(r2 == nil))) {
					return alCons(func() any { if (alHead(r1) < alHead(r2)) { return alHead(r1) }; return alHead(r2) }(), func() any { if (alTail(r1) > alTail(r2)) { return alTail(r1) }; return alTail(r2) }())
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirOptLSlArgRange(a any, valtbl any, blocks any) any {
	return xaAirOptLSlArgRangeDh(a, valtbl, blocks, nil)
}

// True when every fact in `need` is covered by `caller-fm` (`"fix"`), proven range `cr` (`(range lo hi)`/`"fix"`), or `caller-vt`.
// local
func xaAirOptLSlNeedCoveredP(need any, a any, bp any, callerVt any, callerBlks any, callerFm any, cr any) any {
	if (need == nil) {
		return true
	} else {
		f := alHead(need)
		if ((alEqual(f, "fix") &&
				((!(cr == nil)) || (alEq(xaAirVOpTag(a), alSym("var")) && alHas(callerFm, xaAirVOpArg1(a))))) ||
			((!(cr == nil)) &&
				pairp(f) &&
				alEqual(alStr(alHead(f)), "range") &&
				(xaListLen(f) == 3) &&
				numberp(nth(1, f)) &&
				numberp(nth(2, f)) &&
				(alHead(cr) >= nth(1, f)) &&
				(alTail(cr) <= nth(2, f))) ||
			(alEq(xaAirVOpTag(a), alSym("var")) &&
				alTruthy(xaAirOptLicmFactsSubP([]any{f}, xaAirVValFacts(xaAirVOpArg1(a), callerVt))))) {
			return xaAirOptLSlNeedCoveredP(alTail(need), a, bp, callerVt, callerBlks, callerFm, cr)
		} else {
			return nil
		}
	}
}

// Verify caller arguments cover callee parameter facts (with optional dominating-guard `dom-hi` range tightening).
// local
func xaAirOptLSlArgsFactsOkDh(cargs any, bps any, callerVt any, callerBlks any, callerFm any, domHi any) any {
	if ((cargs == nil) || (bps == nil)) {
		return ((cargs == nil) && (bps == nil))
	} else {
		a := alHead(cargs)
		bp := alHead(bps)
		need := xaAirVParamFacts(bp)
		aty := xaAirVOpType(a, callerVt)
		pty := xaAirVParamType(bp)
		cr := func() any { if (need == nil) { return nil }; return xaAirOptLSlArgRangeDh(a, callerVt, callerBlks, domHi) }()
		if ((!(aty == nil)) &&
			alTruthy(xaAirTypeEqP(aty, pty)) &&
			((need == nil) ||
				alTruthy(xaAirOptLlArgsOkP([]any{a}, []any{bp}, callerVt, callerBlks)) ||
				alTruthy(xaAirOptLSlNeedCoveredP(need, a, bp, callerVt, callerBlks, callerFm, cr)))) {
			return xaAirOptLSlArgsFactsOkDh(alTail(cargs), alTail(bps), callerVt, callerBlks, callerFm, domHi)
		} else {
			return nil
		}
	}
}

// local
func xaAirOptLSlArgsFactsOkP(cargs any, bps any, callerVt any, callerBlks any, callerFm any) any {
	return xaAirOptLSlArgsFactsOkDh(cargs, bps, callerVt, callerBlks, callerFm, nil)
}

// Verify caller arguments cover callee parameter facts (when any parameter declares facts).
// local
func xaAirOptLSlPfsOkP(bps any, cargs any, callerVt any, callerBlks any, callerFm any) any {
	if (!alTruthy(xaAirOptLSlParamsHaveFactsP(bps))) {
		return true
	} else {
		return xaAirOptLSlArgsFactsOkP(cargs, bps, callerVt, callerBlks, callerFm)
	}
}

// True when `need` destination facts on a call are covered by the callee's return operand or its substituted caller var.
// local
func xaAirOptLSlRetFactsOkP(need any, rvCal any, rvSub any, callee any, callerVt any) any {
	calleeVt := xaAirFnValtbl(callee)
	cblks := xaAirFnBlocks(callee)
	if (need == nil) {
		return true
	} else if (alEq(xaAirVOpTag(rvCal), alSym("var")) &&
		alTruthy(xaAirOptLSlNeedCoveredP(
			need,
			rvCal,
			nil,
			calleeVt,
			cblks,
			xaAirOptLSlCallerFixMap(callee, cblks, alLen(cblks)),
			xaAirOptLSlArgRange(rvCal, calleeVt, cblks),
		))) {
		return true
	} else if (alEq(xaAirVOpTag(rvSub), alSym("var")) &&
		alTruthy(xaAirOptLicmFactsSubP(need, xaAirVValFacts(xaAirVOpArg1(rvSub), callerVt)))) {
		return true
	} else {
		return nil
	}
}

// Scan one block's instructions `i..n-1`, splicing calls to straight-line pure helpers in `cands`.
// local
func xaAirOptLSlBlkInsts(insts any, i any, n any, cands any, selfNm any, callerVt any, callerBlks any, callerFm any, maxSz any, pfx0 any, sm any, cnt any, acc any, chg any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), sm, cnt, chg, callerFm}
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		calNm := func() any {
			if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
				pairp(dsts) &&
				(alTail(dsts) == nil) &&
				pairp(args) &&
				alTruthy(xaAirOptLSlCallAttrsOkP(ins, callerVt))) {
				return xaAirVCalleeName(args)
			} else {
				return nil
			}
		}()
		desc := func() any { if (stringp(calNm) && (!(alEqual(calNm, selfNm)))) { return alGet(cands, calNm) }; return nil }()
		callee := func() any { if (desc == nil) { return nil }; return nth(0, desc) }()
		cargs := func() any { if (desc == nil) { return nil }; return xaAirOptLSlSubOps(alTail(args), sm, nil) }()
		bps := func() any {
			if (desc == nil) {
				return nil
			} else {
				cb0 := alVecRef(xaAirFnBlocks(callee), 0)
				ep := xaAirBlkParams(cb0)
				if (ep == nil) {
					return xaAirFnParams(callee)
				} else {
					return ep
				}
			}
		}()
		bodyB := func() any { if (desc == nil) { return nil }; return nth(1, desc) }()
		rv0 := func() any { if (bodyB == nil) { return nil }; return xaAirOptLIcRet1(bodyB) }()
		needF0 := xaAirInstFacts(ins)
		needF := func() any {
			if ((!(xaAirVGetAttr(xaAirInstAttrs(ins), "ret-guard") == nil)) &&
				(!(alTruthy(xaAirVHasFactP(needF0, "fix"))))) {
				return alCons("fix", needF0)
			} else {
				return needF0
			}
		}()
		if ((!(desc == nil)) &&
			(alLen(xaAirBlkInsts(nth(1, desc))) <= maxSz) &&
			(xaListLen(cargs) == xaListLen(bps)) &&
			alEqual(alStr(xaAirVDstType(alHead(dsts))), alStr(alHead(xaAirFnRets(callee)))) &&
			alTruthy(xaAirOptLSlArgsTyOkP(bps, alTail(args), callerVt)) &&
			alTruthy(xaAirOptLSlArgsFixP(bps, cargs, nth(2, desc), callerVt, callerFm)) &&
			alTruthy(xaAirOptLSlPfsOkP(bps, cargs, callerVt, callerBlks, callerFm)) &&
			alTruthy(xaAirOptLSlRetFactsOkP(
				needF,
				rv0,
				xaAirOptLSlSubOp(rv0, xaAirOptLSlBindParams(bps, cargs, map[any]any{})),
				callee,
				callerVt,
			))) {
			lm0 := xaAirOptLSlBindParams(bps, cargs, map[any]any{})
			pfx := alCat(pfx0, alCat(alStr(cnt), "_"))
			sp0 := xaAirOptLSlSpliceList(nth(3, desc), pfx, lm0, acc)
			sp := xaAirOptLSlSplice(
				xaAirBlkInsts(bodyB),
				0,
				alLen(xaAirBlkInsts(bodyB)),
				pfx,
				alTail(sp0),
				alHead(sp0),
			)
			rv := xaAirOptLSlSubOp(rv0, alTail(sp))
			if alEq(xaAirVOpTag(rv), alSym("var")) {
				fm1 := func() any { if alTruthy(xaAirOptLSlRetFactsOkP([]any{"fix"}, rv0, xaAirOptLSlSubOp(rv0, lm0), callee, callerVt)) { return alPut(callerFm, xaAirVOpArg1(rv), true) }; return callerFm }()
				return xaAirOptLSlBlkInsts(
					insts,
					alWrap((i + 1)),
					n,
					cands,
					selfNm,
					callerVt,
					callerBlks,
					fm1,
					maxSz,
					pfx0,
					alPut(sm, xaAirVDstName(alHead(dsts)), rv),
					alWrap((cnt + 1)),
					alHead(sp),
					true,
				)
			} else {
				nins := func() any {
					if (alLen(sm) == 0) {
						return ins
					} else {
						return xaAirMkInst(
							dsts,
							op0,
							xaAirOptLSlSubOps(args, sm, nil),
							needF0,
							xaAirInstSrc(ins),
							xaAirInstAttrs(ins),
						)
					}
				}()
				return xaAirOptLSlBlkInsts(
					insts,
					alWrap((i + 1)),
					n,
					cands,
					selfNm,
					callerVt,
					callerBlks,
					callerFm,
					maxSz,
					pfx0,
					sm,
					cnt,
					alCons(nins, acc),
					chg,
				)
			}
		} else {
			nins := func() any {
				if (alLen(sm) == 0) {
					return ins
				} else {
					return xaAirMkInst(
						dsts,
						op0,
						xaAirOptLSlSubOps(args, sm, nil),
						needF0,
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				}
			}()
			return xaAirOptLSlBlkInsts(
				insts,
				alWrap((i + 1)),
				n,
				cands,
				selfNm,
				callerVt,
				callerBlks,
				callerFm,
				maxSz,
				pfx0,
				sm,
				cnt,
				alCons(nins, acc),
				chg,
			)
		}
	}
}

// Apply accumulated substitution `sm` across all blocks of `fn` when any splice occurred.
// local
func xaAirOptLSlApplySm(blocks any, b any, nb any, sm any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		ninsts := xaAirOptLSlApplyInsts(insts, 0, ni, sm, nil)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirOptLSlSubOps(xaAirTermArgs(tm), sm, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirOptLSlApplySm(
			blocks,
			alWrap((b + 1)),
			nb,
			sm,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				ninsts,
				ntm,
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Helper for `xa-air-opt-l-sl-apply-sm` over one block's instructions.
// local
func xaAirOptLSlApplyInsts(insts any, i any, n any, sm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		return xaAirOptLSlApplyInsts(
			insts,
			alWrap((i + 1)),
			n,
			sm,
			alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				xaAirOptLSlSubOps(xaAirInstArgs(ins), sm, nil),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// Inline a plain `tailcall`/`tailcall.u` terminator (no `ret-guard`/ABI/handler attrs) into `blk` if its callee is in `cands`.
// local
func xaAirOptLSlTryTail(blk any, cands any, selfNm any, callerVt any, callerBlks any, callerFm any, maxSz any, callerRet any, pfx0 any, sm any, cnt any) any {
	tm := xaAirBlkTerm(blk)
	top := func() any {
		if (tm == nil) {
			return ""
		} else {
			o := xaAirTermOp(tm)
			if stringp(o) {
				return o
			} else {
				return alStr(o)
			}
		}
	}()
	targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
		(xaAirTermAttrs(tm) == nil) &&
		pairp(targs) &&
		stringp(callerRet))) {
		return nil
	} else {
		calNm := xaAirVCalleeName(targs)
		desc := func() any { if (stringp(calNm) && (!(alEqual(calNm, selfNm)))) { return alGet(cands, calNm) }; return nil }()
		callee := func() any { if (desc == nil) { return nil }; return nth(0, desc) }()
		cargs := func() any { if (desc == nil) { return nil }; return xaAirOptLSlSubOps(alTail(targs), sm, nil) }()
		bps := func() any {
			if (desc == nil) {
				return nil
			} else {
				cb0 := alVecRef(xaAirFnBlocks(callee), 0)
				ep := xaAirBlkParams(cb0)
				if (ep == nil) {
					return xaAirFnParams(callee)
				} else {
					return ep
				}
			}
		}()
		if ((!(desc == nil)) &&
			(alLen(xaAirBlkInsts(nth(1, desc))) <= maxSz) &&
			(xaListLen(cargs) == xaListLen(bps)) &&
			alEqual(callerRet, alStr(alHead(xaAirFnRets(callee)))) &&
			alTruthy(xaAirOptLSlArgsTyOkP(bps, alTail(targs), callerVt)) &&
			alTruthy(xaAirOptLSlArgsFixP(bps, cargs, nth(2, desc), callerVt, callerFm)) &&
			alTruthy(xaAirOptLSlPfsOkP(bps, cargs, callerVt, callerBlks, callerFm))) {
			bodyB := nth(1, desc)
			lm0 := xaAirOptLSlBindParams(bps, cargs, map[any]any{})
			pfx := alCat(pfx0, alCat(alStr(cnt), "_"))
			curI := xaAirBlkInsts(blk)
			acc0 := xaAirOptLIcPushVec(curI, 0, alLen(curI), nil)
			sp0 := xaAirOptLSlSpliceList(nth(3, desc), pfx, lm0, acc0)
			sp := xaAirOptLSlSplice(
				xaAirBlkInsts(bodyB),
				0,
				alLen(xaAirBlkInsts(bodyB)),
				pfx,
				alTail(sp0),
				alHead(sp0),
			)
			rv := xaAirOptLSlSubOp(xaAirOptLIcRet1(bodyB), alTail(sp))
			nblk := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirListToVec(reverse(alHead(sp))),
				xaAirMkTerm("ret", []any{rv}, xaAirTermSrc(tm), nil),
				xaAirBlkAttrs(blk),
			)
			return []any{nblk, alWrap((cnt + 1)), true}
		} else {
			return nil
		}
	}
}

// Transitively resolve variable substitution chain `sm` (so out-of-order block vectors `[entry, use, def]` never leave dangling deleted defs).
// local
func xaAirOptLSlResOp(o any, sm any, left any) any {
	if (!(alEq(xaAirVOpTag(o), alSym("var")))) {
		return o
	} else {
		h := alGet(sm, xaAirVOpArg1(o))
		if (h == nil) {
			return o
		} else if (left <= 0) {
			return nil
		} else {
			return xaAirOptLSlResOp(h, sm, alWrap((left - 1)))
		}
	}
}

// Flatten `sm` so every mapped key resolves directly to its final non-deleted operand.
// local
func xaAirOptLSlFlattenSm(ks any, sm any, lim any, out any) any {
	if (ks == nil) {
		return out
	} else {
		rv := xaAirOptLSlResOp(alGet(sm, alHead(ks)), sm, lim)
		if (rv == nil) {
			return nil
		} else {
			return xaAirOptLSlFlattenSm(alTail(ks), sm, lim, alPut(out, alHead(ks), rv))
		}
	}
}

// Inline straight-line pure-ALU helpers across one caller function, then run ifconv + algebraic + demanded-mask cleanup.
// local
func xaAirOptLSlInlineFn(fn any, cands any) any {
	if ((!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")))) ||
		(!mapp(xaAirFnValtbl(fn))) ||
		(!mapp(xaAirFnBlkidx(fn)))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		selfNm := alStr(xaAirFnName(fn))
		callerVt := xaAirFnValtbl(fn)
		callerBi := xaAirFnBlkidx(fn)
		callerFm := xaAirOptLSlCallerFixMap(fn, blks, nb)
		maxSz := func() any { if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact")) { return 240 }; return 280 }()
		rets := xaAirFnRets(fn)
		callerRet := func() any { if (pairp(rets) && (alTail(rets) == nil)) { return alStr(alHead(rets)) }; return nil }()
		pfx0 := xaAirOptLSlFreshPfx("_sl", mapKeys(callerVt), mapKeys(callerBi), 0)
		r := xaAirOptLSlBlks(
			blks,
			0,
			nb,
			cands,
			selfNm,
			callerVt,
			callerFm,
			maxSz,
			callerRet,
			pfx0,
			map[any]any{},
			0,
			nil,
			nil,
		)
		if (nth(2, r) == nil) {
			return fn
		} else {
			b1 := xaAirListToVec(reverse(nth(0, r)))
			sm0 := nth(1, r)
			smN := alLen(sm0)
			sm1 := func() any { if (smN == 0) { return sm0 }; return xaAirOptLSlFlattenSm(mapKeys(sm0), sm0, alWrap((smN + 1)), map[any]any{}) }()
			if (sm1 == nil) {
				return fn
			} else {
				b2 := func() any { if (smN == 0) { return b1 }; return xaAirOptLSlApplySm(b1, 0, nb, sm1, nil) }()
				return xaAirOptLDemandedMaskFn(xaAirOptLAlgFoldFn(xaAirOptLIfconvFn(xaAirOptLFnCore(xaAirOptRebuildFnBi(fn, b2, callerBi)))))
			}
		}
	}
}

// Loop over blocks `b..nb-1` splicing calls and tailcalls to straight-line pure helpers.
// local
func xaAirOptLSlBlks(blks any, b any, nb any, cands any, selfNm any, callerVt any, callerFm any, maxSz any, callerRet any, pfx0 any, sm any, cnt any, acc any, chg any) any {
	if (b >= nb) {
		return []any{acc, sm, chg}
	} else {
		blk := alVecRef(blks, b)
		r := xaAirOptLSlBlkInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			cands,
			selfNm,
			callerVt,
			blks,
			callerFm,
			maxSz,
			pfx0,
			sm,
			cnt,
			nil,
			nil,
		)
		nblk0 := xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			nth(0, r),
			xaAirBlkTerm(blk),
			xaAirBlkAttrs(blk),
		)
		tr := xaAirOptLSlTryTail(
			nblk0,
			cands,
			selfNm,
			callerVt,
			blks,
			nth(4, r),
			maxSz,
			callerRet,
			pfx0,
			nth(1, r),
			nth(2, r),
		)
		nblk := func() any { if (tr == nil) { return nblk0 }; return nth(0, tr) }()
		cnt1 := func() any { if (tr == nil) { return nth(2, r) }; return nth(1, tr) }()
		chg1 := alOr(chg, func() any { return alOr(nth(3, r), func() any { return (!(tr == nil)) }) })
		return xaAirOptLSlBlks(
			blks,
			alWrap((b + 1)),
			nb,
			cands,
			selfNm,
			callerVt,
			nth(4, r),
			maxSz,
			callerRet,
			pfx0,
			nth(1, r),
			cnt1,
			alCons(nblk, acc),
			chg1,
		)
	}
}

// One sweep of straight-line pure-ALU helper inlining across `fns`; returns `(fns1 . changed)`.
// local
func xaAirOptLSlModSweep(fns any, cands any, acc any, chg any) any {
	if (fns == nil) {
		return alCons(reverse(acc), chg)
	} else {
		f0 := alHead(fns)
		f1 := xaAirOptLSlInlineFn(f0, cands)
		return xaAirOptLSlModSweep(
			alTail(fns),
			cands,
			alCons(f1, acc),
			alOr(chg, func() any { return (!(alEq(f1, f0))) }),
		)
	}
}

// True when AIR-L opcode string `op` is a safe `nogc` memory/FP/ALU op allowed inside spliced loops.
// local
func xaAirOptLSlMemOpP(op any) any {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc") ||
		alEqual(op, "l.fma") ||
		alEqual(op, "l.fmsub") ||
		alEqual(op, "l.fmin") ||
		alEqual(op, "l.fmax") ||
		alEqual(op, "l.fcmp") ||
		alEqual(op, "l.bitcast") ||
		alEqual(op, "l.cvt.f64.i64") ||
		alEqual(op, "l.cvt.i64.f64") ||
		alEqual(op, "l.add.ovf") ||
		alEqual(op, "l.sub.ovf") ||
		alEqual(op, "l.umulh") ||
		alEqual(op, "l.mulh"))
}

// Build unique-predecessor map `tid -> pred-bid` (or `-1` if multi-pred) for dominating-guard range tightening.
// Sound because callers with handlers or catch/arena regions are rejected by `xa-air-opt-l-sl-tail-loop-fn`.
// local
func xaAirOptLSlPredOps(ops any, b any, blkidx any, pm any) any {
	if (ops == nil) {
		return pm
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("blk-ref")) {
			tid := alGet(blkidx, nth(1, o))
			return xaAirOptLSlPredOps(
				alTail(ops),
				b,
				blkidx,
				func() any { if (tid == nil) { return pm }; return alPut(pm, tid, func() any { if alHas(pm, tid) { return -1 }; return b }()) }(),
			)
		} else if (alEq(tg, alSym("sw-arm")) && pairp(nth(2, o))) {
			return xaAirOptLSlPredOps(alCons(nth(2, o), alTail(ops)), b, blkidx, pm)
		} else {
			return xaAirOptLSlPredOps(alTail(ops), b, blkidx, pm)
		}
	}
}

// Map each block ID in `blks[b..nb-1]` to its unique CFG predecessor block ID, or `-1` if multi-pred.
// local
func xaAirOptLSlUniqPreds(blks any, b any, nb any, blkidx any, pm any) any {
	if (b >= nb) {
		return pm
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		return xaAirOptLSlUniqPreds(
			blks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return pm }; return xaAirOptLSlPredOps(xaAirTermArgs(tm), b, blkidx, pm) }(),
		)
	}
}

// Extract `(list dir var-name bound)` (`'hi` or `'lo`) proved on the false edge of `br c other child`.
// local
func xaAirOptLSlBrFalseBnd(pblk any, childNm any, blks any, valtbl any) any {
	tm := xaAirBlkTerm(pblk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!(alEqual(top, "br") &&
		(xaListLen(ta) == 3) &&
		alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
		alEqual(alStr(nth(1, nth(2, ta))), childNm))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(nth(0, ta)), valtbl)
		cb := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
		ci := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
		if (!(numberp(cb) && (cb >= 0) && numberp(ci) && (ci >= 0))) {
			return nil
		} else {
			cins := alVecRef(xaAirBlkInsts(alVecRef(blks, cb)), ci)
			cop := alStr(xaAirInstOp(cins))
			cas := xaAirInstArgs(cins)
			if (!((alEqual(cop, "l.gt") ||
					alEqual(cop, "l.ge") ||
					alEqual(cop, "l.eq") ||
					alEqual(cop, "l.lt") ||
					alEqual(cop, "l.le")) &&
				(xaListLen(cas) == 2) &&
				alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")))) {
				return nil
			} else {
				k := xaAirVOpArg1(nth(1, cas))
				if (!(alTruthy(xaAirOptLAfS60P(k)) && (alMod(k, 8) == 0))) {
					return nil
				} else {
					ve2 := xaAirVValEntry(xaAirVOpArg1(nth(0, cas)), valtbl)
					b2 := func() any { if (ve2 == nil) { return -1 }; return nth(3, ve2) }()
					i2 := func() any { if (ve2 == nil) { return -1 }; return nth(4, ve2) }()
					if (!(numberp(b2) && (b2 >= 0) && numberp(i2) && (i2 >= 0))) {
						return nil
					} else {
						bi := alVecRef(xaAirBlkInsts(alVecRef(blks, b2)), i2)
						bas := xaAirInstArgs(bi)
						if (!(alEqual(alStr(xaAirInstOp(bi)), "l.val.bits") &&
							pairp(bas) &&
							alEq(xaAirVOpTag(alHead(bas)), alSym("var")))) {
							return nil
						} else {
							vn := xaAirVOpArg1(alHead(bas))
							qk := alDiv(k, 8)
							if alEqual(cop, "l.gt") {
								return []any{alSym("hi"), vn, qk}
							} else if alEqual(cop, "l.ge") {
								return []any{alSym("hi"), vn, (qk - 1)}
							} else if alEqual(cop, "l.lt") {
								return []any{alSym("lo"), vn, qk}
							} else if alEqual(cop, "l.le") {
								return []any{alSym("lo"), vn, (qk + 1)}
							} else if alEqual(cop, "l.eq") {
								pr := xaAirOptKbParamRng(xaAirVValFacts(vn, valtbl))
								if (pairp(pr) && (alHead(pr) == qk)) {
									return []any{alSym("lo"), vn, (qk + 1)}
								} else if (pairp(pr) && (alTail(pr) == qk)) {
									return []any{alSym("hi"), vn, (qk - 1)}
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
		}
	}
}

// Walk up single-pred chain (up to `left` hops) from block `bid`, accumulating `(lo-m . hi-m)` dominating bounds.
// local
func xaAirOptLSlDomHiWalk(bid any, blks any, upred any, valtbl any, left any, bnds any) any {
	if ((left <= 0) || (bid <= 0)) {
		return bnds
	} else {
		pb := alGet(upred, bid)
		if ((pb == nil) || (pb < 0)) {
			return bnds
		} else {
			h := xaAirOptLSlBrFalseBnd(
				alVecRef(blks, pb),
				alStr(xaAirBlkName(alVecRef(blks, bid))),
				blks,
				valtbl,
			)
			loM := alHead(bnds)
			hiM := alTail(bnds)
			bnds1 := func() any {
				if (h == nil) {
					return bnds
				} else if alEq(nth(0, h), alSym("hi")) {
					old := alGet(hiM, nth(1, h))
					return alCons(loM, func() any { if ((old == nil) || (nth(2, h) < old)) { return alPut(hiM, nth(1, h), nth(2, h)) }; return hiM }())
				} else {
					old := alGet(loM, nth(1, h))
					return alCons(func() any { if ((old == nil) || (nth(2, h) > old)) { return alPut(loM, nth(1, h), nth(2, h)) }; return loM }(), hiM)
				}
			}()
			return xaAirOptLSlDomHiWalk(pb, blks, upred, valtbl, alWrap((left - 1)), bnds1)
		}
	}
}

// Verify all instructions in `insts[i..n-1]` are safe `nogc` ALU/mem/FP ops (or optional mutual call to `mut-cal`).
// Returns `(cons ok-p mut-callee-name-or-nil)` where `mut-callee` is `'none` (no calls), a string (1 target), or `'bad`.
// local
func xaAirOptLSlMemInstsOkP(insts any, i any, n any, allowMutP any, mutTgt any) any {
	if (i >= n) {
		return alCons(true, mutTgt)
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		if (alTruthy(xaAirOptLIcOpOkP(op)) || alTruthy(xaAirOptLSlMemOpP(op))) {
			return xaAirOptLSlMemInstsOkP(insts, alWrap((i + 1)), n, allowMutP, mutTgt)
		} else if (alTruthy(allowMutP) &&
			(alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(xaAirInstArgs(ins))) {
			cnm := xaAirVCalleeName(xaAirInstArgs(ins))
			if (stringp(cnm) && (alEq(mutTgt, alSym("none")) || alEqual(mutTgt, cnm))) {
				return xaAirOptLSlMemInstsOkP(insts, alWrap((i + 1)), n, allowMutP, cnm)
			} else {
				return alCons(nil, alSym("bad"))
			}
		} else {
			return alCons(nil, alSym("bad"))
		}
	}
}

// Verify all blocks `bi..nb-1` of a loop candidate contain only allowed ops, safe param facts, and valid terms.
// Returns `(cons ok-p mut-tgt)` (`'none` = 0 calls; string = tail-only mutual call target).
// local
func xaAirOptLSlLoopBlksOkP(blks any, bi any, nb any, tot any, maxIns any, allowMemP any, mutTgt any) any {
	if (bi >= nb) {
		return alCons((tot <= maxIns), mutTgt)
	} else {
		blk := alVecRef(blks, bi)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		tm := xaAirBlkTerm(blk)
		top := func() any {
			if (tm == nil) {
				return ""
			} else {
				o := xaAirTermOp(tm)
				if stringp(o) {
					return o
				} else {
					return alStr(o)
				}
			}
		}()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tok := alOr(
			(alEqual(top, "ret") && pairp(targs) && (alTail(targs) == nil)),
			func() any {
				return alOr(
					(alEqual(top, "jump") &&
						pairp(targs) &&
						(alTail(targs) == nil) &&
						alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref"))),
					func() any {
						return alOr(
							(alEqual(top, "br") &&
								(xaListLen(targs) == 3) &&
								alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
								alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref"))),
							func() any {
								return alAnd(
									allowMemP,
									func() any {
										return alOr(xaAirOptNonuserTrapP(top, targs), func() any { return alEqual(top, "unreachable") })
									},
								)
							},
						)
					},
				)
			},
		)
		ir := func() any { if alTruthy(allowMemP) { return xaAirOptLSlMemInstsOkP(insts, 0, ni, true, mutTgt) }; return alCons(xaAirOptLIcArmOkP(insts, 0, ni), alSym("none")) }()
		if (alTruthy(tok) &&
			alTruthy(alHead(ir)) &&
			alTruthy(xaAirOptLSlParamsFixOnlyP(xaAirBlkParams(blk))) &&
			alTruthy(func() any {
				ba := xaAirBlkAttrs(blk)
				return (!(alTruthy(xaAirOptTagsHasP(ba, "handler")) ||
					alTruthy(xaAirOptTagsHasP(ba, "lv-wfh")) ||
					alTruthy(xaAirOptTagsHasP(ba, "lv-wdisp"))))
			}())) {
			return xaAirOptLSlLoopBlksOkP(
				blks,
				alWrap((bi + 1)),
				nb,
				alWrap((tot + ni)),
				maxIns,
				allowMemP,
				alTail(ir),
			)
		} else {
			return alCons(nil, alSym("bad"))
		}
	}
}

// Increment call-site count for `nm` in `cm`.
// local
func xaAirOptLSlCcInc(cm any, nm any) any {
	if (!stringp(nm)) {
		return cm
	} else {
		v := alGet(cm, nm)
		return alPut(cm, nm, func() any { if (v == nil) { return 1 }; return alWrap((v + 1)) }())
	}
}

// Count direct calls across `insts[i..n-1]`.
// local
func xaAirOptLSlCcInsts(insts any, i any, n any, cm any) any {
	if (i >= n) {
		return cm
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		cm1 := func() any { if (alEqual(op, "call") || alEqual(op, "call.u")) { return xaAirOptLSlCcInc(cm, xaAirVCalleeName(xaAirInstArgs(ins))) }; return cm }()
		return xaAirOptLSlCcInsts(insts, alWrap((i + 1)), n, cm1)
	}
}

// Count direct calls and tailcalls across `blks[b..nb-1]`.
// local
func xaAirOptLSlCcBlks(blks any, b any, nb any, cm any) any {
	if (b >= nb) {
		return cm
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		cm1 := xaAirOptLSlCcInsts(insts, 0, alLen(insts), cm)
		tm := xaAirBlkTerm(blk)
		top := func() any {
			if (tm == nil) {
				return ""
			} else {
				o := xaAirTermOp(tm)
				if stringp(o) {
					return o
				} else {
					return alStr(o)
				}
			}
		}()
		cm2 := func() any { if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) { return xaAirOptLSlCcInc(cm1, xaAirVCalleeName(xaAirTermArgs(tm))) }; return cm1 }()
		return xaAirOptLSlCcBlks(blks, alWrap((b + 1)), nb, cm2)
	}
}

// Count total direct call/tailcall sites per callee across `fns`.
// local
func xaAirOptLSlCallCounts(fns any, cm any) any {
	if (fns == nil) {
		return cm
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaAirOptLSlCallCounts(alTail(fns), xaAirOptLSlCcBlks(blks, 0, alLen(blks), cm))
	}
}

// True when `nm` ends in `"__pwf"` (PTW fast twin whose sole extra site is the wrapper tailcall).
// local
func xaAirOptLSlPwfNameP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alAnd((alLen(nm) >= 5), func() any { return stringEqAt(nm, alWrap((alLen(nm) - 5)), "__pwf") })
		},
	)
}

// Structural `nogc` proof for a function `fn` in mutual pair `{self-nm, partner-nm}`:
// verifies every block contains zero allocations, zero GC runtime calls (only cold `rt_err_*`/`rt_prim_*` before
// `unreachable`), and zero calls/tailcalls outside `{self-nm, partner-nm}`.
// local
func xaAirOptLSlInstsNogcP(insts any, i any, n any, selfNm any, partnerNm any, termUnreachP any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alTruthy(xaAirOptLIcOpOkP(op)) || alTruthy(xaAirOptLSlMemOpP(op))) {
			return xaAirOptLSlInstsNogcP(insts, alWrap((i + 1)), n, selfNm, partnerNm, termUnreachP)
		} else if ((alEqual(op, "call") || alEqual(op, "call.u")) && pairp(as)) {
			cnm := xaAirVCalleeName(as)
			if (stringp(cnm) && (alEqual(cnm, selfNm) || alEqual(cnm, partnerNm))) {
				return xaAirOptLSlInstsNogcP(insts, alWrap((i + 1)), n, selfNm, partnerNm, termUnreachP)
			} else {
				return nil
			}
		} else if (alTruthy(termUnreachP) && alEqual(op, "call.rt") && (alWrap((i + 1)) == n) && pairp(as)) {
			rtn := xaAirVCalleeName(as)
			return alAnd(
				stringp(rtn),
				func() any {
					return alOr(stringEqAt(rtn, 0, "rt_err_"), func() any { return stringEqAt(rtn, 0, "rt_prim_") })
				},
			)
		} else {
			return nil
		}
	}
}

// local
func xaAirOptLSlBlksNogcP(blks any, bi any, nb any, selfNm any, partnerNm any) any {
	if (bi >= nb) {
		return true
	} else {
		blk := alVecRef(blks, bi)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tok := func() any {
			if (alEqual(top, "ret") ||
				alEqual(top, "jump") ||
				alEqual(top, "br") ||
				alEqual(top, "trap") ||
				alEqual(top, "unreachable")) {
				return true
			} else if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) && pairp(targs)) {
				cnm := xaAirVCalleeName(targs)
				return (stringp(cnm) && (alEqual(cnm, selfNm) || alEqual(cnm, partnerNm)))
			} else {
				return nil
			}
		}()
		if (alTruthy(tok) &&
			(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))) &&
			alTruthy(xaAirOptLSlInstsNogcP(insts, 0, alLen(insts), selfNm, partnerNm, alEqual(top, "unreachable")))) {
			return xaAirOptLSlBlksNogcP(blks, alWrap((bi + 1)), nb, selfNm, partnerNm)
		} else {
			return nil
		}
	}
}

// local
func xaAirOptLSlFnNogcP(fn any, selfNm any, partnerNm any) any {
	blks := xaAirFnBlocks(fn)
	return xaAirOptLSlBlksNogcP(blks, 0, alLen(blks), selfNm, partnerNm)
}

// Collect pure-scalar & structurally verified `nogc` memory-loop helpers for tail/single-site splicing.
// Note: splicing clones the callee without deleting it; `pwf-twin-p` (`__pwf`, `cnt == 2`) keeps the wrapper's tailcall intact.
// local
func xaAirOptLSlLoopCollect(fns any, cc any, m any) any {
	if (fns == nil) {
		return m
	} else {
		f := alHead(fns)
		nm := alStr(xaAirFnName(f))
		blks := xaAirFnBlocks(f)
		nb := alLen(blks)
		at := xaAirFnAttrs(f)
		vt := xaAirFnValtbl(f)
		cnt := func() any {
			v := alGet(cc, nm)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		singleP := (cnt == 1)
		pwfTwinP := alAnd(xaAirOptLSlPwfNameP(nm), func() any { return (cnt == 2) })
		memP := alOr(singleP, func() any { return pwfTwinP })
		maxB := func() any {
			if alTruthy(memP) {
				return 20
			} else {
				return 16
			}
		}()
		maxI := func() any {
			if alTruthy(memP) {
				return 160
			} else {
				return 140
			}
		}()
		bps := func() any { if (nb <= 0) { return nil }; return xaAirOptLSlCalleeBps(f) }()
		gpM := func() any { if (nb >= 2) { return xaAirOptLSlSeedParamFix(bps, map[any]any{}) }; return alSym("reject") }()
		br := func() any {
			if ((nb >= 2) &&
				(nb <= maxB) &&
				mapp(vt) &&
				(!(alEq(gpM, alSym("reject")))) &&
				alEqual(xaAirFnCaps(f), 0) &&
				(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(f))) &&
				(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
				alTruthy(xaAirOptHInlineParamsOkP(xaAirFnParams(f), vt)) &&
				(xaListLen(xaAirFnRets(f)) == 1)) {
				return xaAirOptLSlLoopBlksOkP(blks, 0, nb, 0, maxI, memP, alSym("none"))
			} else {
				return alCons(nil, alSym("bad"))
			}
		}()
		ok := alAnd(
			alHead(br),
			func() any {
				return (alEq(alTail(br), alSym("none")) || (stringp(alTail(br)) && (!(alEqual(alTail(br), nm)))))
			},
		)
		return xaAirOptLSlLoopCollect(
			alTail(fns),
			cc,
			func() any {
				if alTruthy(ok) {
					return alPut(m, nm, []any{
						f,
						alAnd(memP, func() any { return alEq(alTail(br), alSym("none")) }),
						bps,
						gpM,
						alTail(br),
					})
				} else {
					return m
				}
			}(),
		)
	}
}

// Prefix block-ref target names (with disjoint `"b_"` namespace) and SSA var names across an operand for loop splicing.
// local
func xaAirOptLSlRenOp(o any, pfx any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("var")) {
		return []any{alSym("var"), alCat(pfx, xaAirVOpArg1(o))}
	} else if alEq(tg, alSym("blk-ref")) {
		return []any{
			alSym("blk-ref"),
			alCat(pfx, alCat("b_", nth(1, o))),
			xaAirOptLSlRenOps(nth(2, o), pfx, nil),
		}
	} else {
		return o
	}
}

// Prefix all operands in `ops` with `pfx`.
// local
func xaAirOptLSlRenOps(ops any, pfx any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLSlRenOps(alTail(ops), pfx, alCons(xaAirOptLSlRenOp(alHead(ops), pfx), acc))
	}
}

// Filter param facts keeping verified `"fix"`, `(len-is K)`, and `(kind T)` (dropping `(range ...)`).
// local
func xaAirOptLSlKeepFacts(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		return xaAirOptLSlKeepFacts(
			alTail(fs),
			func() any {
				if (alEqual(alStr(f), "fix") ||
					(pairp(f) && (alEqual(alStr(alHead(f)), "len-is") || alEqual(alStr(alHead(f)), "kind")))) {
					return alCons(f, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Prefix all parameter names in `ps` with `pfx`, preserving only verified `"fix"` / `(len-is K)` / `(kind T)` facts.
// local
func xaAirOptLSlRenParams(ps any, pfx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		nnm := alCat(pfx, xaAirVParamName(p))
		ty := xaAirVParamType(p)
		kfs := xaAirOptLSlKeepFacts(xaAirVParamFacts(p), nil)
		np := func() any { if (kfs == nil) { return []any{nnm, ty} }; return []any{nnm, ty, kfs} }()
		return xaAirOptLSlRenParams(alTail(ps), pfx, alCons(np, acc))
	}
}

// Prefix every dst descriptor in `ds` (handles 0-dst stores, 1-dst ops, and 2-dst `l.*.ovf`).
// local
func xaAirOptLSlRenDsts(ds any, pfx any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		return xaAirOptLSlRenDsts(
			alTail(ds),
			pfx,
			alCons([]any{alCat(pfx, xaAirVDstName(d)), xaAirVDstType(d)}, acc),
		)
	}
}

// Prefix dst names and operand names across `insts[i..n-1]`.
// local
func xaAirOptLSlRenInsts(insts any, i any, n any, pfx any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		ndsts := xaAirOptLSlRenDsts(xaAirInstDsts(ins), pfx, nil)
		nins := xaAirMkInst(
			ndsts,
			xaAirInstOp(ins),
			xaAirOptLSlRenOps(xaAirInstArgs(ins), pfx, nil),
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
		return xaAirOptLSlRenInsts(insts, alWrap((i + 1)), n, pfx, alCons(nins, acc))
	}
}

// Clone callee blocks `bi..nb-1` with prefix `pfx` and IDs from `next-id`; if `ret-cont` is non-nil, rewrite `ret v` -> `jump ret-cont v`.
// local
func xaAirOptLSlCloneLoopBlks(cblks any, bi any, nb any, pfx any, fnPs any, retCont any, nextId any, acc any) any {
	if (bi >= nb) {
		return reverse(acc)
	} else {
		b := alVecRef(cblks, bi)
		bps0 := func() any { if ((bi == 0) && (xaAirBlkParams(b) == nil)) { return fnPs }; return xaAirBlkParams(b) }()
		nbps := xaAirOptLSlRenParams(bps0, pfx, nil)
		ninsts := xaAirOptLSlRenInsts(xaAirBlkInsts(b), 0, alLen(xaAirBlkInsts(b)), pfx, nil)
		tm := xaAirBlkTerm(b)
		top0 := xaAirTermOp(tm)
		top := func() any { if stringp(top0) { return top0 }; return alStr(top0) }()
		rargs := xaAirOptLSlRenOps(xaAirTermArgs(tm), pfx, nil)
		ntm := func() any { if (stringp(retCont) && alEqual(top, "ret")) { return xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), retCont, rargs}}, xaAirTermSrc(tm), nil) }; return xaAirMkTerm(top0, rargs, xaAirTermSrc(tm), xaAirTermAttrs(tm)) }()
		nb1 := xaAirMkBlk(
			nextId,
			alCat(pfx, alCat("b_", xaAirBlkName(b))),
			nbps,
			ninsts,
			ntm,
			xaAirBlkAttrs(b),
		)
		return xaAirOptLSlCloneLoopBlks(
			cblks,
			alWrap((bi + 1)),
			nb,
			pfx,
			fnPs,
			retCont,
			alWrap((nextId + 1)),
			alCons(nb1, acc),
		)
	}
}

// Copy slice `insts[i..end-1]` into a vector.
// local
func xaAirOptLSlSliceInsts(insts any, i any, end any, acc any) any {
	if (i >= end) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptLSlSliceInsts(insts, alWrap((i + 1)), end, alCons(alVecRef(insts, i), acc))
	}
}

// True when any instruction in `insts[i..n-1]` opens/closes a catch/arena region or is an `h.case`.
// local
func xaAirOptLSlInstsRegionP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		o := xaAirInstOp(alVecRef(insts, i))
		s := func() any { if stringp(o) { return o }; return alStr(o) }()
		return alOr(
			alEqual(s, "h.case"),
			func() any {
				return alOr(stringEqAt(s, 0, "h.catch"), func() any { return stringEqAt(s, 0, "h.arena") })
			},
		)
	}()) {
		return true
	} else {
		return xaAirOptLSlInstsRegionP(insts, alWrap((i + 1)), n)
	}
}

// True when any block in `blks[b..nb-1]` contains a catch/arena region or `h.case` instruction.
// local
func xaAirOptLSlHasRegionP(blks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		if alTruthy(xaAirOptLSlInstsRegionP(insts, 0, alLen(insts))) {
			return true
		} else {
			return xaAirOptLSlHasRegionP(blks, alWrap((b + 1)), nb)
		}
	}
}

// Return entry block parameters of `callee`, falling back to function-level parameters when entry block omits them.
// local
func xaAirOptLSlCalleeBps(callee any) any {
	ep := xaAirBlkParams(alVecRef(xaAirFnBlocks(callee), 0))
	if (ep == nil) {
		return xaAirFnParams(callee)
	} else {
		return ep
	}
}

// Verify every `ret` operand across `cblks[bi..cnb-1]` covers `need` facts after `ren-params` cloning.
// local
func xaAirOptLSlLoopRetsOkP(cblks any, bi any, cnb any, calleeVt any, need any) any {
	if ((need == nil) || (bi >= cnb)) {
		return true
	} else {
		rv := xaAirOptLIcRet1(alVecRef(cblks, bi))
		if (rv == nil) {
			return xaAirOptLSlLoopRetsOkP(cblks, alWrap((bi + 1)), cnb, calleeVt, need)
		} else if alEq(xaAirVOpTag(rv), alSym("var")) {
			ve := xaAirVValEntry(xaAirVOpArg1(rv), calleeVt)
			fs := func() any { if (ve == nil) { return nil }; return nth(2, ve) }()
			idx := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
			pfs := func() any { if (numberp(idx) && (idx >= 0)) { return fs }; return xaAirOptLSlKeepFacts(fs, nil) }()
			if alTruthy(xaAirOptLicmFactsSubP(need, pfs)) {
				return xaAirOptLSlLoopRetsOkP(cblks, alWrap((bi + 1)), cnb, calleeVt, need)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Find the first non-tail `(call (sym single-site-loop) ...)` in `insts[i..n-1]`; returns `(list i callee dst args facts)` or nil.
// local
func xaAirOptLSlFindNtLoop(insts any, i any, n any, lcands any, selfNm any, callerVt any, callerBlks any, callerFm any, domHi any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			pairp(args) &&
			alTruthy(xaAirOptLSlCallAttrsOkP(ins, callerVt))) {
			cnm := xaAirVCalleeName(args)
			ent := func() any { if (stringp(cnm) && (!(alEqual(cnm, selfNm)))) { return alGet(lcands, cnm) }; return nil }()
			d0 := alHead(dsts)
			if (pairp(ent) &&
				(!(nth(1, ent) == nil)) &&
				alTruthy(func() any {
					cfn := nth(0, ent)
					bps := nth(2, ent)
					gpM := nth(3, ent)
					cblks := xaAirFnBlocks(cfn)
					return alAnd(
						(xaListLen(alTail(args)) == xaListLen(bps)),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirVDstType(d0)), alStr(alHead(xaAirFnRets(cfn)))),
								func() any {
									return alAnd(
										xaAirOptLSlArgsTyOkP(bps, alTail(args), callerVt),
										func() any {
											return alAnd(
												xaAirOptLSlArgsFixP(bps, alTail(args), gpM, callerVt, callerFm),
												func() any {
													return alAnd(
														xaAirOptLSlArgsFactsOkDh(alTail(args), bps, callerVt, callerBlks, callerFm, domHi),
														func() any {
															return xaAirOptLSlLoopRetsOkP(cblks, 0, alLen(cblks), xaAirFnValtbl(cfn), xaAirInstFacts(ins))
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				}())) {
				return []any{i, nth(0, ent), d0, alTail(args), xaAirInstFacts(ins)}
			} else {
				return xaAirOptLSlFindNtLoop(
					insts,
					alWrap((i + 1)),
					n,
					lcands,
					selfNm,
					callerVt,
					callerBlks,
					callerFm,
					domHi,
				)
			}
		} else {
			return xaAirOptLSlFindNtLoop(
				insts,
				alWrap((i + 1)),
				n,
				lcands,
				selfNm,
				callerVt,
				callerBlks,
				callerFm,
				domHi,
			)
		}
	}
}

// Merge effects of all spliced cyclic callees in `cfns` onto `fn` (including `div` bit 64 unless `fn` is `total`).
// local
func xaAirOptLSlMergeEffs(fn any, cfns any) any {
	if (cfns == nil) {
		return fn
	} else {
		return xaAirOptLSlMergeEffs(xaAirOptLlMergeEff(fn, alHead(cfns)), alTail(cfns))
	}
}

// Splice pure-scalar / single-site `nogc` memory-loop tailcalls and non-tail loop calls into `fn`.
// local
func xaAirOptLSlTailLoopFn(fn any, lcands any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")))) ||
		alTruthy(xaAirIpaTopInitP(fn)) ||
		(!mapp(xaAirFnValtbl(fn))) ||
		(!mapp(xaAirFnBlkidx(fn))) ||
		(nb > 56) ||
		alTruthy(xaAirOptHasHandlerP(blks, 0, nb)) ||
		alTruthy(xaAirOptLSlHasRegionP(blks, 0, nb))) {
		return fn
	} else {
		selfNm := alStr(xaAirFnName(fn))
		callerVt := xaAirFnValtbl(fn)
		callerBi := xaAirFnBlkidx(fn)
		callerFm := xaAirOptLSlCallerFixMap(fn, blks, nb)
		upred := xaAirOptLSlUniqPreds(blks, 0, nb, callerBi, map[any]any{})
		rets := xaAirFnRets(fn)
		cret := func() any { if (pairp(rets) && (alTail(rets) == nil)) { return alStr(alHead(rets)) }; return nil }()
		pfx0 := xaAirOptLSlFreshPfx("_lp", mapKeys(callerVt), mapKeys(callerBi), 0)
		r := xaAirOptLSlTlScan(
			fn,
			blks,
			0,
			nb,
			lcands,
			selfNm,
			callerVt,
			callerFm,
			upred,
			cret,
			pfx0,
			nb,
			0,
			nil,
			nil,
			nil,
			nil,
		)
		if (nth(2, r) == nil) {
			return fn
		} else {
			allB := xaAirListToVec(xaAppendFast(reverse(nth(0, r)), nth(1, r)))
			fn1 := xaAirOptLSlMergeEffs(xaAirOptRebuildFn(fn, allB), nth(2, r))
			fn2 := xaAirOptLFnCore(fn1)
			fn3 := func() any { if alTruthy(nth(3, r)) { return fn2 }; return xaAirOptLicmFn(fn2) }()
			return xaAirOptUnboxTagIvFn(xaAirOptLDemandedMaskFn(xaAirOptLAlgFoldFn(fn3)))
		}
	}
}

// Scan blocks `b..nb-1` for single-site non-tail loop calls or plain/mutual tailcall loops; returns `(list upd-rev app-fwd cfns has-mut-call)`.
// local
func xaAirOptLSlTlScan(callerFn any, blks any, b any, nb any, lcands any, selfNm any, callerVt any, callerFm any, upred any, cret any, pfx0 any, nextId any, cnt any, bacc any, appAcc any, cfns any, hasMut any) any {
	if (b >= nb) {
		return []any{bacc, appAcc, cfns, hasMut}
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		domHi := xaAirOptLSlDomHiWalk(b, blks, upred, callerVt, 4, alCons(map[any]any{}, map[any]any{}))
		nt := func() any { if (nextId < 60) { return xaAirOptLSlFindNtLoop(insts, 0, ni, lcands, selfNm, callerVt, blks, callerFm, domHi) }; return nil }()
		if (!(nt == nil)) {
			ci := nth(0, nt)
			callee := nth(1, nt)
			d0 := nth(2, nt)
			cargs := nth(3, nt)
			dfacts := nth(4, nt)
			cblks := xaAirFnBlocks(callee)
			cnb := alLen(cblks)
			pfx := alCat(pfx0, alCat(alStr(cnt), "_"))
			contNm := alCat(pfx, "_cont")
			cloned := xaAirOptLSlCloneLoopBlks(cblks, 0, cnb, pfx, xaAirFnParams(callee), contNm, nextId, nil)
			b0Nm := alCat(pfx, alCat("b_", xaAirBlkName(alVecRef(cblks, 0))))
			bPre := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirOptLSlSliceInsts(insts, 0, ci, nil),
				xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), b0Nm, cargs}}, nil, nil),
				xaAirBlkAttrs(blk),
			)
			cparam := func() any { if (dfacts == nil) { return []any{xaAirVDstName(d0), xaAirVDstType(d0)} }; return []any{xaAirVDstName(d0), xaAirVDstType(d0), dfacts} }()
			bCont := xaAirMkBlk(
				alWrap((nextId + cnb)),
				contNm,
				[]any{cparam},
				xaAirOptLSlSliceInsts(insts, alWrap((ci + 1)), ni, nil),
				xaAirBlkTerm(blk),
				nil,
			)
			return xaAirOptLSlTlScan(
				callerFn,
				blks,
				alWrap((b + 1)),
				nb,
				lcands,
				selfNm,
				callerVt,
				callerFm,
				upred,
				cret,
				pfx0,
				alWrap((alWrap((nextId + cnb)) + 1)),
				alWrap((cnt + 1)),
				alCons(bPre, bacc),
				xaAppendFast(appAcc, xaAppendFast(cloned, []any{bCont})),
				alCons(callee, cfns),
				hasMut,
			)
		} else {
			tm := xaAirBlkTerm(blk)
			top := func() any {
				if (tm == nil) {
					return ""
				} else {
					o := xaAirTermOp(tm)
					if stringp(o) {
						return o
					} else {
						return alStr(o)
					}
				}
			}()
			targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			calNm := func() any {
				if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
					(xaAirTermAttrs(tm) == nil) &&
					pairp(targs) &&
					stringp(cret)) {
					return xaAirVCalleeName(targs)
				} else {
					return nil
				}
			}()
			ent := func() any { if (stringp(calNm) && (!(alEqual(calNm, selfNm))) && (nextId < 60)) { return alGet(lcands, calNm) }; return nil }()
			callee := func() any { if pairp(ent) { return nth(0, ent) }; return nil }()
			bps := func() any { if pairp(ent) { return nth(2, ent) }; return nil }()
			gpM := func() any { if pairp(ent) { return nth(3, ent) }; return nil }()
			mutTgt := func() any { if pairp(ent) { return nth(4, ent) }; return alSym("bad") }()
			mutOk := alOr(
				alEq(mutTgt, alSym("none")),
				func() any {
					return alAnd(
						alEqual(mutTgt, selfNm),
						func() any {
							return alAnd(
								xaAirOptLSlFnNogcP(callerFn, selfNm, calNm),
								func() any {
									return xaAirOptLSlFnNogcP(callee, calNm, selfNm)
								},
							)
						},
					)
				},
			)
			if ((!(callee == nil)) &&
				alTruthy(mutOk) &&
				(xaListLen(alTail(targs)) == xaListLen(bps)) &&
				alEqual(cret, alStr(alHead(xaAirFnRets(callee)))) &&
				alTruthy(xaAirOptLSlArgsTyOkP(bps, alTail(targs), callerVt)) &&
				alTruthy(xaAirOptLSlArgsFixP(bps, alTail(targs), gpM, callerVt, callerFm)) &&
				alTruthy(xaAirOptLSlArgsFactsOkDh(alTail(targs), bps, callerVt, blks, callerFm, domHi))) {
				cblks := xaAirFnBlocks(callee)
				cnb := alLen(cblks)
				pfx := alCat(pfx0, alCat(alStr(cnt), "_"))
				cloned := xaAirOptLSlCloneLoopBlks(cblks, 0, cnb, pfx, xaAirFnParams(callee), nil, nextId, nil)
				b0Nm := alCat(pfx, alCat("b_", xaAirBlkName(alVecRef(cblks, 0))))
				nblk := xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					insts,
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), b0Nm, alTail(targs)}}, xaAirTermSrc(tm), nil),
					xaAirBlkAttrs(blk),
				)
				return xaAirOptLSlTlScan(
					callerFn,
					blks,
					alWrap((b + 1)),
					nb,
					lcands,
					selfNm,
					callerVt,
					callerFm,
					upred,
					cret,
					pfx0,
					alWrap((nextId + cnb)),
					alWrap((cnt + 1)),
					alCons(nblk, bacc),
					xaAppendFast(appAcc, cloned),
					alCons(callee, cfns),
					alOr(hasMut, func() any { return (!(alEq(mutTgt, alSym("none")))) }),
				)
			} else {
				return xaAirOptLSlTlScan(
					callerFn,
					blks,
					alWrap((b + 1)),
					nb,
					lcands,
					selfNm,
					callerVt,
					callerFm,
					upred,
					cret,
					pfx0,
					nextId,
					cnt,
					alCons(blk, bacc),
					appAcc,
					cfns,
					hasMut,
				)
			}
		}
	}
}

// One sweep of loop splicing across `fns`.
// local
func xaAirOptLSlTlSweep(fns any, lcands any, acc any, chg any) any {
	if (fns == nil) {
		return alCons(reverse(acc), chg)
	} else {
		f0 := alHead(fns)
		f1 := xaAirOptLSlTailLoopFn(f0, lcands)
		return xaAirOptLSlTlSweep(
			alTail(fns),
			lcands,
			alCons(f1, acc),
			alOr(chg, func() any { return (!(alEq(f1, f0))) }),
		)
	}
}

// Bounded loop splice fixpoint (up to `rem` sweeps so nested pure loops collapse into their entry export).
// local
func xaAirOptLSlTlIter(fns any, rem any) any {
	if (rem <= 0) {
		return fns
	} else {
		cc := xaAirOptLSlCallCounts(fns, map[any]any{})
		lc := xaAirOptLSlLoopCollect(fns, cc, map[any]any{})
		if (alLen(lc) == 0) {
			return fns
		} else {
			r := xaAirOptLSlTlSweep(fns, lc, nil, nil)
			if (alTail(r) == nil) {
				return alHead(r)
			} else {
				return xaAirOptLSlTlIter(alHead(r), alWrap((rem - 1)))
			}
		}
	}
}

// Bounded straight-line inlining fixpoint (up to `rem` sweeps so 3-4 level pure-ALU helper chains collapse completely).
// local
func xaAirOptLSlModIter(fns any, rem any) any {
	if (rem <= 0) {
		return fns
	} else {
		cands := xaAirOptLSlCollect(fns, map[any]any{})
		if (alLen(cands) == 0) {
			return fns
		} else {
			s := xaAirOptLSlModSweep(fns, cands, nil, nil)
			if (alTail(s) == nil) {
				return alHead(s)
			} else {
				return xaAirOptLSlModIter(alHead(s), alWrap((rem - 1)))
			}
		}
	}
}

// Post-PTW/loop-versioning/splice algebraic fold + unbox-tag-iv pass over `fns`.
// local
func xaAirOptLSlPostAlg(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		f0 := alHead(fns)
		f1 := xaAirOptLAlgFoldFn(f0)
		f2 := xaAirOptUnboxTagIvFn(f1)
		f3 := func() any { if alEq(f2, f1) { return f2 }; return xaAirOptLAlgFoldFn(f2) }()
		return xaAirOptLSlPostAlg(alTail(fns), alCons(f3, acc))
	}
}

// Pre-splice tagged-IV unboxing pass over `fns` so loop callees unbox while retaining IPA `(range ...)` facts.
// local
func xaAirOptLSlPreUiv(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLSlPreUiv(alTail(fns), alCons(xaAirOptUnboxTagIvFn(alHead(fns)), acc))
	}
}

// Module pass: inline pure-ALU straight-line helpers, pre-unbox tagged IVs, splice loops, and run post-LV/PTW algebraic folds.
func xaAirOptLInlineStraightMod(fns any) any {
	return xaAirOptLSlPostAlg(
		xaAirOptLSlTlIter(xaAirOptLSlPreUiv(xaAirOptLSlModIter(fns, 4), nil), 4),
		nil,
	)
}

// Whitelist of pure, trap-free, cheap scalar ALU opcodes safe to speculate across a branch into `l.select`.
// local
func xaAirOptLIcOpOkP(op any) any {
	return (alEqual(op, "h.const") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.select") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.neg") ||
		alEqual(op, "l.not") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.trunc"))
}

// Scalar value types accepted by `l.select` across x86-64, AArch64, and Wasm32 backends.
// local
func xaAirOptLIcSelTyP(ty any) any {
	ts := func() any { if stringp(ty) { return ty }; return alStr(ty) }()
	return (alEqual(ts, "i64") ||
		alEqual(ts, "i32") ||
		alEqual(ts, "i16") ||
		alEqual(ts, "i8") ||
		alEqual(ts, "b1") ||
		alEqual(ts, "val") ||
		alEqual(ts, "ptr") ||
		alEqual(ts, "f64") ||
		alEqual(ts, "f32"))
}

// True when `op` is an integer comparison whose output fuses with an immediately following `l.select`.
// local
func xaAirOptLIcCmpOpP(op any) any {
	return (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge"))
}

// Verify all instructions `i..n-1` of a candidate arm are pure, single-dst, trap-free scalar ALU ops.
// local
func xaAirOptLIcArmOkP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		if (!(pairp(dsts) && (alTail(dsts) == nil))) {
			return nil
		} else if (!alTruthy(xaAirOptLIcOpOkP(op))) {
			return nil
		} else if alEqual(op, "h.const") {
			a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
			if (pairp(a0) &&
				(alEq(alHead(a0), alSym("imm-i")) ||
					alEq(alHead(a0), alSym("imm-nil")) ||
					alEq(alHead(a0), alSym("imm-t")))) {
				return xaAirOptLIcArmOkP(insts, alWrap((i + 1)), n)
			} else {
				return nil
			}
		} else if (alEqual(op, "l.shl") || alEqual(op, "l.shr") || alEqual(op, "l.sar")) {
			a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
			if (pairp(a1) &&
				alEq(alHead(a1), alSym("imm-i")) &&
				alTruthy(xaAirOptLDmFxP(nth(1, a1))) &&
				(nth(1, a1) >= 0) &&
				(nth(1, a1) < 64)) {
				return xaAirOptLIcArmOkP(insts, alWrap((i + 1)), n)
			} else {
				return nil
			}
		} else {
			return xaAirOptLIcArmOkP(insts, alWrap((i + 1)), n)
		}
	}
}

// Strip branch-predicated facts/attrs from hoisted instructions (except unconditional `h.const` facts).
// local
func xaAirOptLIcStripInst(ins any) any {
	op0 := xaAirInstOp(ins)
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	if alEqual(op, "h.const") {
		return ins
	} else {
		return xaAirMkInst(xaAirInstDsts(ins), op0, xaAirInstArgs(ins), nil, xaAirInstSrc(ins), nil)
	}
}

// True when any operand in `ops` is `(var nm)`.
// local
func xaAirOptLIcOpsUseP(ops any, nm any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(ops)), nm)) {
		return true
	} else {
		return xaAirOptLIcOpsUseP(alTail(ops), nm)
	}
}

// True when any instruction in `insts[i..n-1]` uses `(var nm)`.
// local
func xaAirOptLIcVecUsesP(insts any, i any, n any, nm any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirOptLIcOpsUseP(xaAirInstArgs(alVecRef(insts, i)), nm)) {
		return true
	} else {
		return xaAirOptLIcVecUsesP(insts, alWrap((i + 1)), n, nm)
	}
}

// Collect single-dst type bindings from an arm instruction vector into `tm`.
// local
func xaAirOptLIcArmTypes(insts any, i any, n any, tm any) any {
	if (i >= n) {
		return tm
	} else {
		d0 := alHead(xaAirInstDsts(alVecRef(insts, i)))
		return xaAirOptLIcArmTypes(
			insts,
			alWrap((i + 1)),
			n,
			alPut(tm, xaAirVDstName(d0), alStr(xaAirVDstType(d0))),
		)
	}
}

// Resolve type string of `'var` operand `opnd` from `valtbl` or hoisted-arm type map `tm`, else nil.
// local
func xaAirOptLIcVarTy(opnd any, valtbl any, tm any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		nm := xaAirVOpArg1(opnd)
		t0 := alGet(tm, nm)
		if stringp(t0) {
			return t0
		} else {
			ty := xaAirVOpType(opnd, valtbl)
			if (ty == nil) {
				return nil
			} else if stringp(ty) {
				return ty
			} else {
				return alStr(ty)
			}
		}
	}
}

// First fresh SSA name `ic_s_<n>` absent from `valtbl`, `blkidx`, and `used`.
// local
func xaAirOptLIcFresh(n any, valtbl any, blkidx any, used any) any {
	nm := alCat("ic_s_", alStr(n))
	if ((!(alGet(valtbl, nm) == nil)) || (!(alGet(blkidx, nm) == nil)) || alHas(used, nm)) {
		return xaAirOptLIcFresh(alWrap((n + 1)), valtbl, blkidx, used)
	} else {
		return alCons(nm, alWrap((n + 1)))
	}
}

// True when `opnd` is proven `fix` in `valtbl` or `fm` (from `l.fix.word` / integer `h.const`).
// local
func xaAirOptLIcFixP(opnd any, valtbl any, fm any) any {
	return alAnd(
		alEq(xaAirVOpTag(opnd), alSym("var")),
		func() any {
			return func() any {
				nm := xaAirVOpArg1(opnd)
				return alOr(alHas(fm, nm), func() any { return xaAirVHasFactP(xaAirVValFacts(nm, valtbl), "fix") })
			}()
		},
	)
}

// Collect proven-`fix` dst names from pure arm instructions `i..n-1` into `fm`.
// local
func xaAirOptLIcArmFix(insts any, i any, n any, valtbl any, fm any) any {
	if (i >= n) {
		return fm
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		args := xaAirInstArgs(ins)
		isFx := alOr(
			alEqual(op, "l.fix.word"),
			func() any {
				return alOr(
					alAnd(
						alEqual(op, "h.const"),
						func() any {
							return alAnd(
								pairp(args),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")),
										func() any {
											return xaAirLFixnumFits(xaAirVOpArg1(alHead(args)))
										},
									)
								},
							)
						},
					),
					func() any {
						return alAnd(
							alEqual(op, "l.select"),
							func() any {
								return alAnd(
									pairp(args),
									func() any {
										return alAnd(
											pairp(alTail(args)),
											func() any {
												return alAnd(
													pairp(alTail(alTail(args))),
													func() any {
														return alAnd(
															xaAirOptLIcFixP(nth(1, args), valtbl, fm),
															func() any {
																return xaAirOptLIcFixP(nth(2, args), valtbl, fm)
															},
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
		return xaAirOptLIcArmFix(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			func() any { if alTruthy(isFx) { return alPut(fm, dnm, true) }; return fm }(),
		)
	}
}

// Build select instructions and final arg list for join parameters `jps`, true-args `tas`, false-args `fas`.
// Returns `(list sel-insts-fwd final-args next-n used1)` or nil if any operand pair is incompatible.
// local
func xaAirOptLIcBuildSels(cOp any, jps any, tas any, fas any, src any, valtbl any, blkidx any, tm any, fm any, n any, used any, sels any, args any) any {
	if (jps == nil) {
		return []any{reverse(sels), reverse(args), n, used}
	} else if ((tas == nil) || (fas == nil)) {
		return nil
	} else {
		ta := alHead(tas)
		fa := alHead(fas)
		pty := func() any { if stringp(alHead(jps)) { return alHead(jps) }; return alStr(xaAirVParamType(alHead(jps))) }()
		if alEqual(ta, fa) {
			return xaAirOptLIcBuildSels(
				cOp,
				alTail(jps),
				alTail(tas),
				alTail(fas),
				src,
				valtbl,
				blkidx,
				tm,
				fm,
				n,
				used,
				sels,
				alCons(ta, args),
			)
		} else {
			tt := xaAirOptLIcVarTy(ta, valtbl, tm)
			ft := xaAirOptLIcVarTy(fa, valtbl, tm)
			if (stringp(tt) &&
				stringp(ft) &&
				alEqual(tt, pty) &&
				alEqual(ft, pty) &&
				alTruthy(xaAirOptLIcSelTyP(pty))) {
				fr := xaAirOptLIcFresh(n, valtbl, blkidx, used)
				snm := alHead(fr)
				fcts := func() any {
					if (alEqual(pty, "val") &&
						alTruthy(xaAirOptLIcFixP(ta, valtbl, fm)) &&
						alTruthy(xaAirOptLIcFixP(fa, valtbl, fm))) {
						return []any{"fix"}
					} else {
						return nil
					}
				}()
				si := xaAirMkInst([]any{[]any{snm, pty}}, "l.select", []any{cOp, ta, fa}, fcts, src, nil)
				return xaAirOptLIcBuildSels(
					cOp,
					alTail(jps),
					alTail(tas),
					alTail(fas),
					src,
					valtbl,
					blkidx,
					tm,
					func() any { if pairp(fcts) { return alPut(fm, snm, true) }; return fm }(),
					alTail(fr),
					alPut(used, snm, true),
					alCons(si, sels),
					alCons([]any{alSym("var"), snm}, args),
				)
			} else {
				return nil
			}
		}
	}
}

// Append stripped instructions from `vec[i..n-1]` onto reversed accumulator `acc`.
// local
func xaAirOptLIcPushArm(v any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptLIcPushArm(v, alWrap((i + 1)), n, alCons(xaAirOptLIcStripInst(alVecRef(v, i)), acc))
	}
}

// Push list `xs` in order onto reversed accumulator `acc`.
// local
func xaAirOptLIcPushList(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirOptLIcPushList(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Push vector slice `v[i..n-1]` verbatim onto reversed accumulator `acc`.
func xaAirOptLIcPushVec(v any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptLIcPushVec(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Combine `p-insts` with hoisted `t-insts`/`e-insts` and `sel-insts`, placing arms before a trailing `c = l.<cmp>`
// when neither arm references `c` so backends fuse `cmp` + `cmovcc`/`csel` directly.
// local
func xaAirOptLIcSpliceInsts(pInsts any, cName any, tInsts any, eInsts any, selInsts any) any {
	np := alLen(pInsts)
	nt := func() any { if (tInsts == nil) { return 0 }; return alLen(tInsts) }()
	ne := func() any { if (eInsts == nil) { return 0 }; return alLen(eInsts) }()
	lastI := func() any { if (np > 0) { return alVecRef(pInsts, alWrap((np - 1))) }; return nil }()
	lDsts := func() any { if (lastI == nil) { return nil }; return xaAirInstDsts(lastI) }()
	lOp := func() any {
		if (lastI == nil) {
			return ""
		} else {
			o := xaAirInstOp(lastI)
			if stringp(o) {
				return o
			} else {
				return alStr(o)
			}
		}
	}()
	hoistBeforeCmp := alAnd(
		(np > 0),
		func() any {
			return alAnd(
				pairp(lDsts),
				func() any {
					return alAnd(
						(alTail(lDsts) == nil),
						func() any {
							return alAnd(
								alEqual(xaAirVDstName(alHead(lDsts)), cName),
								func() any {
									return alAnd(
										xaAirOptLIcCmpOpP(lOp),
										func() any {
											return (((nt == 0) || (!(alTruthy(xaAirOptLIcVecUsesP(tInsts, 0, nt, cName))))) &&
												((ne == 0) || (!(alTruthy(xaAirOptLIcVecUsesP(eInsts, 0, ne, cName))))))
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	if alTruthy(hoistBeforeCmp) {
		a0 := xaAirOptLIcPushVec(pInsts, 0, alWrap((np - 1)), nil)
		a1 := func() any { if (nt == 0) { return a0 }; return xaAirOptLIcPushArm(tInsts, 0, nt, a0) }()
		__th_1 := func() any { if (ne == 0) { return a1 }; return xaAirOptLIcPushArm(eInsts, 0, ne, a1) }()
		__th_2 := alCons(lastI, __th_1)
		__th_3 := xaAirOptLIcPushList(selInsts, __th_2)
		__th_4 := reverse(__th_3)
		return xaAirListToVec(__th_4)
	} else {
		a0 := xaAirOptLIcPushVec(pInsts, 0, np, nil)
		a1 := func() any { if (nt == 0) { return a0 }; return xaAirOptLIcPushArm(tInsts, 0, nt, a0) }()
		__th_1 := func() any { if (ne == 0) { return a1 }; return xaAirOptLIcPushArm(eInsts, 0, ne, a1) }()
		__th_2 := xaAirOptLIcPushList(selInsts, __th_1)
		__th_3 := reverse(__th_2)
		return xaAirListToVec(__th_3)
	}
}

// True when block `blk` (id `bid`) is a valid single-predecessor pure-ALU arm (`<= 5` insts, no params/attrs).
// local
func xaAirOptLIcValidArmP(blk any, bid any, pId any, ic any, dead any, modM any) any {
	return alAnd(
		(!(bid == pId)),
		func() any {
			return alAnd(
				(!(bid == 0)),
				func() any {
					return alAnd(
						(!(alHas(dead, bid))),
						func() any {
							return alAnd(
								(!(alHas(modM, bid))),
								func() any {
									return alAnd(
										alEqual(alGet(ic, bid), 1),
										func() any {
											return alAnd(
												(xaAirBlkParams(blk) == nil),
												func() any {
													return alAnd(
														xaAirOptLFdPlainBlkP(blk),
														func() any {
															return func() any {
																ni := alLen(xaAirBlkInsts(blk))
																return alAnd((ni <= 18), func() any { return xaAirOptLIcArmOkP(xaAirBlkInsts(blk), 0, ni) })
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
		},
	)
}

// If `blk` is a shared (`ic > 1`) plain 0-param block whose sole instruction is `(= (d val) (h.const (i K)))`
// ending in `(ret d)`, clone that single const instruction with a fresh SSA name; returns `(list insts-vec ret-op next-n used1)` or nil.
// local
func xaAirOptLIcSharedCret(blk any, bid any, pId any, dead any, modM any, valtbl any, blkidx any, n any, used any) any {
	if ((bid == pId) ||
		(bid == 0) ||
		alHas(dead, bid) ||
		alHas(modM, bid) ||
		(!(xaAirBlkParams(blk) == nil)) ||
		(!alTruthy(xaAirOptLFdPlainBlkP(blk)))) {
		return nil
	} else {
		rv := xaAirOptLIcRet1(blk)
		insts := xaAirBlkInsts(blk)
		if ((!(rv == nil)) && alEq(xaAirVOpTag(rv), alSym("var")) && (alLen(insts) == 1)) {
			ins := alVecRef(insts, 0)
			dsts := xaAirInstDsts(ins)
			op0 := xaAirInstOp(ins)
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			args := xaAirInstArgs(ins)
			if (alEqual(op, "h.const") &&
				pairp(dsts) &&
				(alTail(dsts) == nil) &&
				alEqual(xaAirVDstName(alHead(dsts)), xaAirVOpArg1(rv)) &&
				pairp(args) &&
				alEq(alHead(alHead(args)), alSym("imm-i"))) {
				fr := xaAirOptLIcFresh(n, valtbl, blkidx, used)
				fnm := alHead(fr)
				nins := xaAirMkInst(
					[]any{[]any{fnm, xaAirVDstType(alHead(dsts))}},
					xaAirInstOp(ins),
					args,
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return []any{xaAirListToVec([]any{nins}), []any{alSym("var"), fnm}, alTail(fr), alPut(used, fnm, true)}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Handle 2-ret if-conversion where at least one arm is a shared 1-inst `h.const` ret block (cloned with a fresh SSA name).
// local
func xaAirOptLIcTryRet2Shared(blk any, b any, bt any, be any, tId any, eId any, tOk any, eOk any, cOp any, cName any, src any, valtbl any, blkidx any, dead any, modM any, n any, used any) any {
	vt0 := func() any { if alTruthy(tOk) { return xaAirOptLIcRet1(bt) }; return nil }()
	ve0 := func() any { if alTruthy(eOk) { return xaAirOptLIcRet1(be) }; return nil }()
	ct := func() any { if (!(vt0 == nil)) { return nil }; return xaAirOptLIcSharedCret(bt, tId, b, dead, modM, valtbl, blkidx, n, used) }()
	n1 := func() any { if (ct == nil) { return n }; return nth(2, ct) }()
	u1 := func() any { if (ct == nil) { return used }; return nth(3, ct) }()
	ce := func() any { if (!(ve0 == nil)) { return nil }; return xaAirOptLIcSharedCret(be, eId, b, dead, modM, valtbl, blkidx, n1, u1) }()
	if ((tId == eId) || ((vt0 == nil) && (ct == nil)) || ((ve0 == nil) && (ce == nil))) {
		return nil
	} else {
		ti := func() any { if (ct == nil) { return xaAirBlkInsts(bt) }; return nth(0, ct) }()
		ei := func() any { if (ce == nil) { return xaAirBlkInsts(be) }; return nth(0, ce) }()
		vt := func() any { if (ct == nil) { return vt0 }; return nth(1, ct) }()
		ve := func() any { if (ce == nil) { return ve0 }; return nth(1, ce) }()
		n2 := func() any { if (ce == nil) { return n1 }; return nth(2, ce) }()
		u2 := func() any { if (ce == nil) { return u1 }; return nth(3, ce) }()
		dids := xaAppendFast(
			func() any { if (ct == nil) { return []any{tId} }; return nil }(),
			func() any { if (ce == nil) { return []any{eId} }; return nil }(),
		)
		if (alWrap((alLen(ti) + alLen(ei))) > 28) {
			return nil
		} else {
			tm1 := xaAirOptLIcArmTypes(ei, 0, alLen(ei), xaAirOptLIcArmTypes(ti, 0, alLen(ti), map[any]any{}))
			fm1 := xaAirOptLIcArmFix(
				ei,
				0,
				alLen(ei),
				valtbl,
				xaAirOptLIcArmFix(ti, 0, alLen(ti), valtbl, map[any]any{}),
			)
			rty := xaAirOptLIcVarTy(vt, valtbl, tm1)
			sr := func() any {
				if stringp(rty) {
					return xaAirOptLIcBuildSels(
						cOp,
						[]any{rty},
						[]any{vt},
						[]any{ve},
						src,
						valtbl,
						blkidx,
						tm1,
						fm1,
						n2,
						u2,
						nil,
						nil,
					)
				} else {
					return nil
				}
			}()
			if (sr == nil) {
				return nil
			} else {
				ninsts := xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, ti, ei, nth(0, sr))
				nterm := xaAirMkTerm("ret", nth(1, sr), src, nil)
				return []any{
					xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						ninsts,
						nterm,
						xaAirBlkAttrs(blk),
					),
					dids,
					nth(2, sr),
					nth(3, sr),
				}
			}
		}
	}
}

// Single-value `ret` operand of `blk`, or nil.
// local
func xaAirOptLIcRet1(blk any) any {
	tm := xaAirBlkTerm(blk)
	op := func() any {
		if (tm == nil) {
			return ""
		} else {
			o := xaAirTermOp(tm)
			if stringp(o) {
				return o
			} else {
				return alStr(o)
			}
		}
	}()
	args := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (alEqual(op, "ret") && pairp(args) && (alTail(args) == nil)) {
		return alHead(args)
	} else {
		return nil
	}
}

// Attempt to if-convert block `b` into straight-line `l.select` (diamond to J, triangle to J, or 2-ret diamond).
// Returns `(list new-blk dead-ids next-n used1)` or nil.
// local
func xaAirOptLIcTryBlk(blk any, b any, blocks any, blkidx any, valtbl any, ic any, dead any, modM any, n any, used any) any {
	tm := xaAirBlkTerm(blk)
	op := func() any {
		if (tm == nil) {
			return ""
		} else {
			o := xaAirTermOp(tm)
			if stringp(o) {
				return o
			} else {
				return alStr(o)
			}
		}
	}()
	targs := func() any { if alEqual(op, "br") { return xaAirTermArgs(tm) }; return nil }()
	if (!(pairp(targs) &&
		(xaListLen(targs) == 3) &&
		alEq(xaAirVOpTag(nth(0, targs)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref")))) {
		return nil
	} else {
		cOp := nth(0, targs)
		cName := xaAirVOpArg1(cOp)
		tRef := nth(1, targs)
		eRef := nth(2, targs)
		tId := alGet(blkidx, nth(1, tRef))
		eId := alGet(blkidx, nth(1, eRef))
		tEa := nth(2, tRef)
		eEa := nth(2, eRef)
		src := xaAirTermSrc(tm)
		if ((tId == nil) || (eId == nil) || (tId == b) || (eId == b)) {
			return nil
		} else {
			bt := alVecRef(blocks, tId)
			be := alVecRef(blocks, eId)
			tOk := alAnd((tEa == nil), func() any { return xaAirOptLIcValidArmP(bt, tId, b, ic, dead, modM) })
			eOk := alAnd((eEa == nil), func() any { return xaAirOptLIcValidArmP(be, eId, b, ic, dead, modM) })
			tj := func() any { if alTruthy(tOk) { return xaAirOptLFdJump(bt, blkidx) }; return nil }()
			ej := func() any { if alTruthy(eOk) { return xaAirOptLFdJump(be, blkidx) }; return nil }()
			if (alTruthy(tOk) &&
				alTruthy(eOk) &&
				(!(tId == eId)) &&
				(!(tj == nil)) &&
				(!(ej == nil)) &&
				(alHead(tj) == alHead(ej))) {
				jId := alHead(tj)
				bj := alVecRef(blocks, jId)
				jps := xaAirBlkParams(bj)
				ti := xaAirBlkInsts(bt)
				ei := xaAirBlkInsts(be)
				if ((!(jId == b)) &&
					(!(jId == 0)) &&
					(!(jId == tId)) &&
					(!(jId == eId)) &&
					pairp(jps) &&
					(xaListLen(jps) <= 2) &&
					(alWrap((alLen(ti) + alLen(ei))) <= 14)) {
					tm1 := xaAirOptLIcArmTypes(ei, 0, alLen(ei), xaAirOptLIcArmTypes(ti, 0, alLen(ti), map[any]any{}))
					fm1 := xaAirOptLIcArmFix(
						ei,
						0,
						alLen(ei),
						valtbl,
						xaAirOptLIcArmFix(ti, 0, alLen(ti), valtbl, map[any]any{}),
					)
					sr := xaAirOptLIcBuildSels(
						cOp,
						jps,
						alTail(tj),
						alTail(ej),
						src,
						valtbl,
						blkidx,
						tm1,
						fm1,
						n,
						used,
						nil,
						nil,
					)
					if (sr == nil) {
						return nil
					} else {
						ninsts := xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, ti, ei, nth(0, sr))
						nterm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), xaAirBlkName(bj), nth(1, sr)}}, src, nil)
						return []any{
							xaAirMkBlk(
								xaAirBlkId(blk),
								xaAirBlkName(blk),
								xaAirBlkParams(blk),
								ninsts,
								nterm,
								xaAirBlkAttrs(blk),
							),
							[]any{tId, eId},
							nth(2, sr),
							nth(3, sr),
						}
					}
				} else {
					return nil
				}
			} else if ((tEa == nil) &&
				(eEa == nil) &&
				(!(tId == eId)) &&
				(!(xaAirOptLIcRet1(bt) == nil)) &&
				(!(xaAirOptLIcRet1(be) == nil))) {
				return xaAirOptLIcTryRet2Shared(
					blk,
					b,
					bt,
					be,
					tId,
					eId,
					tOk,
					eOk,
					cOp,
					cName,
					src,
					valtbl,
					blkidx,
					dead,
					modM,
					n,
					used,
				)
			} else if (alTruthy(tOk) && (!(tj == nil)) && (alHead(tj) == eId) && (!(eId == 0))) {
				bj := be
				jps := xaAirBlkParams(bj)
				ti := xaAirBlkInsts(bt)
				if (pairp(jps) && (xaListLen(jps) <= 2)) {
					tm1 := xaAirOptLIcArmTypes(ti, 0, alLen(ti), map[any]any{})
					fm1 := xaAirOptLIcArmFix(ti, 0, alLen(ti), valtbl, map[any]any{})
					sr := xaAirOptLIcBuildSels(
						cOp,
						jps,
						alTail(tj),
						eEa,
						src,
						valtbl,
						blkidx,
						tm1,
						fm1,
						n,
						used,
						nil,
						nil,
					)
					if (sr == nil) {
						return nil
					} else {
						ninsts := xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, ti, nil, nth(0, sr))
						nterm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), xaAirBlkName(bj), nth(1, sr)}}, src, nil)
						return []any{
							xaAirMkBlk(
								xaAirBlkId(blk),
								xaAirBlkName(blk),
								xaAirBlkParams(blk),
								ninsts,
								nterm,
								xaAirBlkAttrs(blk),
							),
							[]any{tId},
							nth(2, sr),
							nth(3, sr),
						}
					}
				} else {
					return nil
				}
			} else if (alTruthy(eOk) && (!(ej == nil)) && (alHead(ej) == tId) && (!(tId == 0))) {
				bj := bt
				jps := xaAirBlkParams(bj)
				ei := xaAirBlkInsts(be)
				if (pairp(jps) && (xaListLen(jps) <= 2)) {
					tm1 := xaAirOptLIcArmTypes(ei, 0, alLen(ei), map[any]any{})
					fm1 := xaAirOptLIcArmFix(ei, 0, alLen(ei), valtbl, map[any]any{})
					sr := xaAirOptLIcBuildSels(
						cOp,
						jps,
						tEa,
						alTail(ej),
						src,
						valtbl,
						blkidx,
						tm1,
						fm1,
						n,
						used,
						nil,
						nil,
					)
					if (sr == nil) {
						return nil
					} else {
						ninsts := xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, nil, ei, nth(0, sr))
						nterm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), xaAirBlkName(bj), nth(1, sr)}}, src, nil)
						return []any{
							xaAirMkBlk(
								xaAirBlkId(blk),
								xaAirBlkName(blk),
								xaAirBlkParams(blk),
								ninsts,
								nterm,
								xaAirBlkAttrs(blk),
							),
							[]any{eId},
							nth(2, sr),
							nth(3, sr),
						}
					}
				} else {
					return nil
				}
			} else if ((tId == eId) && (!(tId == 0))) {
				bj := bt
				jps := xaAirBlkParams(bj)
				if (pairp(jps) && (xaListLen(jps) <= 2)) {
					sr := xaAirOptLIcBuildSels(
						cOp,
						jps,
						tEa,
						eEa,
						src,
						valtbl,
						blkidx,
						map[any]any{},
						map[any]any{},
						n,
						used,
						nil,
						nil,
					)
					if (sr == nil) {
						return nil
					} else {
						ninsts := xaAirOptLIcSpliceInsts(xaAirBlkInsts(blk), cName, nil, nil, nth(0, sr))
						nterm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), xaAirBlkName(bj), nth(1, sr)}}, src, nil)
						return []any{
							xaAirMkBlk(
								xaAirBlkId(blk),
								xaAirBlkName(blk),
								xaAirBlkParams(blk),
								ninsts,
								nterm,
								xaAirBlkAttrs(blk),
							),
							nil,
							nth(2, sr),
							nth(3, sr),
						}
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

// Add block IDs in `ids` to map `m`.
// local
func xaAirOptLIcMarkDead(ids any, m any) any {
	if (ids == nil) {
		return m
	} else {
		return xaAirOptLIcMarkDead(alTail(ids), alPut(m, alHead(ids), true))
	}
}

// Compute incoming edge count map across all blocks `b..nb-1`.
func xaAirOptLIcIncnts(blocks any, b any, nb any, blkidx any, ic any) any {
	if (b >= nb) {
		return ic
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirOptLIcIncnts(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return ic }; return xaAirOptLFdIncntOps(xaAirTermArgs(tm), blkidx, ic) }(),
		)
	}
}

// Scan all blocks for one if-conversion pass: `(list blks-m changed)`.
// local
func xaAirOptLIcScan(blocks any, b any, nb any, blkidx any, valtbl any, ic any, dead any, modM any, n any, used any, chg any) any {
	if (b >= nb) {
		return alCons(modM, chg)
	} else if alHas(dead, b) {
		return xaAirOptLIcScan(blocks, alWrap((b + 1)), nb, blkidx, valtbl, ic, dead, modM, n, used, chg)
	} else {
		r := xaAirOptLIcTryBlk(alVecRef(blocks, b), b, blocks, blkidx, valtbl, ic, dead, modM, n, used)
		if (r == nil) {
			return xaAirOptLIcScan(blocks, alWrap((b + 1)), nb, blkidx, valtbl, ic, dead, modM, n, used, chg)
		} else {
			return xaAirOptLIcScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				ic,
				xaAirOptLIcMarkDead(nth(1, r), dead),
				alPut(modM, b, nth(0, r)),
				nth(2, r),
				nth(3, r),
				true,
			)
		}
	}
}

// One bounded fixpoint iteration of pure-ALU diamond/triangle/2-ret if-conversion on `fn`.
// True when any block in `blocks[b..nb-1]` contains an `h.case` body-edge instruction.
// local
func xaAirOptLIcInstsHcaseP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		o := xaAirInstOp(alVecRef(insts, i))
		return alEqual(func() any { if stringp(o) { return o }; return alStr(o) }(), "h.case")
	}()) {
		return true
	} else {
		return xaAirOptLIcInstsHcaseP(insts, alWrap((i + 1)), n)
	}
}

func xaAirOptLIcHasHcaseP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirOptLIcInstsHcaseP(insts, 0, alLen(insts))) {
			return true
		} else {
			return xaAirOptLIcHasHcaseP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// local
func xaAirOptLIfconvIter(fn any, left any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((left <= 0) ||
		(nb < 3) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptLIcHasHcaseP(blocks, 0, nb))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		ic := xaAirOptLIcIncnts(blocks, 0, nb, blkidx, map[any]any{})
		r := xaAirOptLIcScan(
			blocks,
			0,
			nb,
			blkidx,
			valtbl,
			ic,
			map[any]any{},
			map[any]any{},
			0,
			map[any]any{},
			nil,
		)
		if (alTail(r) == nil) {
			return fn
		} else {
			nblks := xaAirOptLFdRebuild(blocks, 0, nb, alHead(r), nil)
			fn1 := xaAirOptLFnCore(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, nblks, blkidx)))
			return xaAirOptLIfconvIter(fn1, alWrap((left - 1)))
		}
	}
}

// Public AIR-L pass: convert small pure-ALU diamonds, triangles, and 2-ret diamonds into branchless `l.select`.
func xaAirOptLIfconvFn(fn any) any {
	if (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")))) {
		return fn
	} else {
		return xaAirOptLIfconvIter(fn, 6)
	}
}

// Self-test Cycle 3 AIR-L straight-line/loop-splice guards: forged `(fix)` param facts and immediate-return identity calls stay sound.
func xaAirOptLC3Selftest() any {
	s1 := alCat("(air-module c3_sl_fix\n", "  (func h_fix ((x val (fix))) -> (val) (attrs loop-opt)\n", "    (block e ((x val (fix))) (= (b i64) (l.val.bits x)) (= (r val) (l.fix.word b) (attr tag0 t)) (ret r)))\n", "  (func id_i ((x i64)) -> (i64) (attrs loop-opt)\n", "    (block e ((x i64)) (ret x)))\n", "  (func lp_fix ((x val (fix)) (n i64)) -> (val) (attrs (effects div) loop-opt)\n", "    (block e ((x val (fix)) (n i64)) (jump (h x n)))\n", "    (block h ((px val (fix)) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n", "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n", "    (block d () (ret px)))\n", "  (func caller ((v val) (c b1) (y i64) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n", "    (block e ((v val) (c b1) (y i64) (n i64))\n", "      (= (a val) (call (sym h_fix) v))\n", "      (= (k i64) (call (sym id_i) (i 42)))\n", "      (= (z i64) (l.select c k y))\n", "      (= (b val) (call (sym lp_fix) a z))\n", "      (ret b))))\n")
	p1 := xaAirParseStr(s1)
	fns1 := func() any { if alTruthy(xaAirErrP(p1)) { return nil }; return xaAirOptLInlineStraightMod(xaAirModFuncs(alTail(p1))) }()
	fc := func() any { if (fns1 == nil) { return nil }; return xaAirOptStFindFnLoop(fns1, "caller") }()
	vr := func() any { if (fns1 == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod("c3_sl_fix", nil, fns1, nil)) }()
	ok := ((!(fc == nil)) &&
		(!(vr == nil)) &&
		(!(alHead(vr) == nil)) &&
		(xaAirOptStCountCallee(fc, "h_fix") == 1) &&
		(xaAirOptStCountCallee(fc, "id_i") == 1) &&
		(xaAirOptStCountCallee(fc, "lp_fix") == 1))
	return append(
		xaAirOptLicmStFails([]any{xaAirOptLicmStCheck(ok, "c3-sl-fix-imm-loop-guards")}, nil),
		xaAirOptR2Selftest(),
	)
}

// True when `v` is a non-negative 60-bit fixnum safe for `fxand`/`fxor` (bitwise OR) without sign/bignum overflow.
// local
func xaAirOptLAfU60P(v any) any {
	return (numberp(v) && (!f64p(v)) && (v >= 0) && (v <= 1152921504606846975))
}

// True when `v` is a signed 60-bit fixnum.
func xaAirOptLAfS60P(v any) any {
	return (numberp(v) && (!f64p(v)) && (v >= -1152921504606846976) && (v <= 1152921504606846975))
}

// True when `m` is an exact power of two in `[1, 2^60 - 1]`.
// local
func xaAirOptLAfPow2P(m any) any {
	return alAnd(xaAirOptLAfU60P(m), func() any { return ((m > 0) && ((m & alWrap((m - 1))) == 0)) })
}

// Shift non-negative 60-bit mask `m` left by `sh` bits (`0 < sh < 60`), returning nil on overflow past bit 59.
// local
func xaAirOptLAfShlU60(m any, sh any) any {
	if ((!alTruthy(xaAirOptLAfU60P(m))) || (!numberp(sh)) || f64p(sh) || (sh <= 0) || (sh >= 60)) {
		return nil
	} else if (m <= alShr(1152921504606846975, sh)) {
		return alWrap(alShl(m, sh))
	} else {
		return nil
	}
}

// Allocate a fresh SSA name `_af_<k>` absent from `valtbl` and `used`. Returns `(list name next-k used1)`.
// local
func xaAirOptLAfFresh(pfx any, k any, valtbl any, used any) any {
	nm := alCat(pfx, alStr(k))
	if (alHas(valtbl, nm) || alHas(used, nm)) {
		return xaAirOptLAfFresh(pfx, alWrap((k + 1)), valtbl, used)
	} else {
		return []any{nm, alWrap((k + 1)), alPut(used, nm, true)}
	}
}

// Build function-wide single-dst SSA definition map `var-name -> inst` across blocks `b..nb-1`.
// local
func xaAirOptLAfFdefInsts(insts any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		return xaAirOptLAfFdefInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alPut(m, xaAirVDstName(alHead(dsts)), ins) }; return m }(),
		)
	}
}

func xaAirOptLAfFdefBlks(blks any, b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirOptLAfFdefBlks(blks, alWrap((b + 1)), nb, xaAirOptLAfFdefInsts(insts, 0, alLen(insts), m))
	}
}

// Match `(var, imm-i)` in either order of binary `args`; returns `(cons var-name imm-val)` or nil.
func xaAirOptLAfVarImm(args any) any {
	if (!(pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil))) {
		return nil
	} else {
		a0 := nth(0, args)
		a1 := nth(1, args)
		if (alEq(xaAirVOpTag(a0), alSym("var")) && alEq(xaAirVOpTag(a1), alSym("imm-i"))) {
			return alCons(xaAirVOpArg1(a0), xaAirVOpArg1(a1))
		} else if (alEq(xaAirVOpTag(a1), alSym("var")) && alEq(xaAirVOpTag(a0), alSym("imm-i"))) {
			return alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0))
		} else {
			return nil
		}
	}
}

// Tail-recursively decompose `opnd` into `(list base-var mask-bits const-bits)` over `l.and`/`l.or` with u60 masks.
// local
func xaAirOptLAfOrDecompWl(wl any, fdef any, xAcc any, mAcc any, kAcc any, rem any) any {
	if (wl == nil) {
		return []any{xAcc, mAcc, kAcc}
	} else if (rem <= 0) {
		return nil
	} else {
		opnd := alHead(wl)
		rest := alTail(wl)
		tg := xaAirVOpTag(opnd)
		if alEq(tg, alSym("imm-i")) {
			k := xaAirVOpArg1(opnd)
			if alTruthy(xaAirOptLAfU60P(k)) {
				return xaAirOptLAfOrDecompWl(rest, fdef, xAcc, mAcc, (kAcc | k), alWrap((rem - 1)))
			} else {
				return nil
			}
		} else if alEq(tg, alSym("var")) {
			di := alGet(fdef, xaAirVOpArg1(opnd))
			if (di == nil) {
				return nil
			} else {
				op0 := xaAirInstOp(di)
				op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
				as := xaAirInstArgs(di)
				if alEqual(op, "l.and") {
					vi := xaAirOptLAfVarImm(as)
					if ((!(vi == nil)) &&
						alTruthy(xaAirOptLAfU60P(alTail(vi))) &&
						((xAcc == nil) || alEqual(xAcc, alHead(vi)))) {
						return xaAirOptLAfOrDecompWl(rest, fdef, alHead(vi), (mAcc | alTail(vi)), kAcc, alWrap((rem - 1)))
					} else {
						return nil
					}
				} else if (alEqual(op, "l.or") && (xaListLen(as) == 2)) {
					return xaAirOptLAfOrDecompWl(
						alCons(nth(0, as), alCons(nth(1, as), rest)),
						fdef,
						xAcc,
						mAcc,
						kAcc,
						alWrap((rem - 1)),
					)
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// local
func xaAirOptLAfOrDecomp(opnd any, fdef any, depth any) any {
	return xaAirOptLAfOrDecompWl([]any{opnd}, fdef, nil, 0, 0, alWrap((depth * 4)))
}

// Try 4A.1 OR-mask merge on `ins`; returns `(list rev-new-insts next-k used1)` or nil.
// local
func xaAirOptLAfTryOrMask(ins any, d0 any, fdef any, valtbl any, k any, used any) any {
	as := xaAirInstArgs(ins)
	if (!(alEqual(alStr(xaAirVDstType(d0)), "i64") && (xaListLen(as) == 2))) {
		return nil
	} else {
		r0 := xaAirOptLAfOrDecomp(nth(0, as), fdef, 10)
		if (r0 == nil) {
			return nil
		} else {
			r1 := xaAirOptLAfOrDecomp(nth(1, as), fdef, 10)
			if (r1 == nil) {
				return nil
			} else {
				x0 := nth(0, r0)
				x1 := nth(0, r1)
				x := func() any { if (x0 == nil) { return x1 }; return x0 }()
				if ((x == nil) || ((!(x0 == nil)) && (!(x1 == nil)) && (!(alEqual(x0, x1))))) {
					return nil
				} else {
					mRaw := (nth(1, r0) | nth(1, r1))
					k0 := nth(2, r0)
					k1 := nth(2, r1)
					kRaw := (k0 | k1)
					mEff := alWrap((mRaw - (mRaw & kRaw)))
					worth := (((!(x0 == nil)) && (!(x1 == nil))) ||
						(!((mRaw & kRaw) == 0)) ||
						((!(k0 == 0)) && (!(k1 == 0))))
					src := xaAirInstSrc(ins)
					dsts := xaAirInstDsts(ins)
					if (!alTruthy(worth)) {
						return nil
					} else if (mEff == 0) {
						return []any{
							[]any{
								xaAirMkInst(
									dsts,
									"l.or",
									[]any{[]any{alSym("imm-i"), kRaw}, []any{alSym("imm-i"), 0}},
									nil,
									src,
									nil,
								),
							},
							k,
							used,
						}
					} else if (kRaw == 0) {
						return []any{
							[]any{
								xaAirMkInst(
									dsts,
									"l.and",
									[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), mEff}},
									nil,
									src,
									nil,
								),
							},
							k,
							used,
						}
					} else {
						fr := xaAirOptLAfFresh("_af_", k, valtbl, used)
						i1 := xaAirMkInst(
							[]any{[]any{nth(0, fr), "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), mEff}},
							nil,
							src,
							nil,
						)
						i2 := xaAirMkInst(
							dsts,
							"l.or",
							[]any{[]any{alSym("var"), nth(0, fr)}, []any{alSym("imm-i"), kRaw}},
							nil,
							src,
							nil,
						)
						return []any{[]any{i2, i1}, nth(1, fr), nth(2, fr)}
					}
				}
			}
		}
	}
}

// Try 4A.2 shifted single-bit equality fold `((x >> sh) & m) == {0, m}` -> `(x & (m << sh)) {==, !=} 0`.
// local
func xaAirOptLAfTryShbit(ins any, op any, d0 any, fdef any, valtbl any, k any, used any) any {
	vi := xaAirOptLAfVarImm(xaAirInstArgs(ins))
	if ((vi == nil) || (!(alEqual(alStr(xaAirVDstType(d0)), "b1")))) {
		return nil
	} else {
		kv := alTail(vi)
		ai := alGet(fdef, alHead(vi))
		aop := func() any {
			if (ai == nil) {
				return ""
			} else {
				o := xaAirInstOp(ai)
				if stringp(o) {
					return o
				} else {
					return alStr(o)
				}
			}
		}()
		if (!(alEqual(aop, "l.and"))) {
			return nil
		} else {
			avi := xaAirOptLAfVarImm(xaAirInstArgs(ai))
			if ((avi == nil) ||
				(!alTruthy(xaAirOptLAfPow2P(alTail(avi)))) ||
				(!((kv == 0) || (kv == alTail(avi))))) {
				return nil
			} else {
				m := alTail(avi)
				si := alGet(fdef, alHead(avi))
				sop := func() any {
					if (si == nil) {
						return ""
					} else {
						o := xaAirInstOp(si)
						if stringp(o) {
							return o
						} else {
							return alStr(o)
						}
					}
				}()
				sas := func() any { if (si == nil) { return nil }; return xaAirInstArgs(si) }()
				if (!((alEqual(sop, "l.sar") || alEqual(sop, "l.shr")) &&
					(xaListLen(sas) == 2) &&
					alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, sas)), alSym("imm-i")))) {
					return nil
				} else {
					xv := xaAirVOpArg1(nth(0, sas))
					sh := xaAirVOpArg1(nth(1, sas))
					m2 := func() any { if alEqual(alStr(xaAirVOpType(nth(0, sas), valtbl)), "i64") { return xaAirOptLAfShlU60(m, sh) }; return nil }()
					if (m2 == nil) {
						return nil
					} else {
						fr := xaAirOptLAfFresh("_af_", k, valtbl, used)
						src := xaAirInstSrc(ins)
						nop := func() any {
							if (kv == 0) {
								return op
							} else if alEqual(op, "l.eq") {
								return "l.ne"
							} else {
								return "l.eq"
							}
						}()
						i1 := xaAirMkInst(
							[]any{[]any{nth(0, fr), "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), xv}, []any{alSym("imm-i"), m2}},
							nil,
							src,
							nil,
						)
						i2 := xaAirMkInst(
							xaAirInstDsts(ins),
							nop,
							[]any{[]any{alSym("var"), nth(0, fr)}, []any{alSym("imm-i"), 0}},
							nil,
							src,
							nil,
						)
						return []any{[]any{i2, i1}, nth(1, fr), nth(2, fr)}
					}
				}
			}
		}
	}
}

// Match a constant `0` or `1` operand of type `val` (`h.const (i 0|1)`) or `i64` (`imm-i 0|1`).
// local
func xaAirOptLAfConst01(opnd any, ty any, fdef any) any {
	if alEqual(ty, "i64") {
		if (alEq(xaAirVOpTag(opnd), alSym("imm-i")) &&
			((xaAirVOpArg1(opnd) == 0) || (xaAirVOpArg1(opnd) == 1))) {
			return xaAirVOpArg1(opnd)
		} else {
			return nil
		}
	} else if (alEqual(ty, "val") && alEq(xaAirVOpTag(opnd), alSym("var"))) {
		di := alGet(fdef, xaAirVOpArg1(opnd))
		if ((!(di == nil)) &&
			alEqual(alStr(xaAirInstOp(di)), "h.const") &&
			pairp(xaAirInstArgs(di)) &&
			alEq(xaAirVOpTag(alHead(xaAirInstArgs(di))), alSym("imm-i"))) {
			v := xaAirVOpArg1(alHead(xaAirInstArgs(di)))
			if ((v == 0) || (v == 1)) {
				return v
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

// Walk a conjunction `l.select` chain rooted at `ins` returning `{1, 0}` of type `ty` (`val` or `i64`).
// Returns reversed list of `b1` condition var-names (len >= 2) or nil.
// local
func xaAirOptLAfSelChain(ins any, ty any, bdef any, acc any, depth any) any {
	if ((ins == nil) || (depth <= 0)) {
		return nil
	} else {
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		as := xaAirInstArgs(ins)
		if (!(alEqual(op, "l.select") && (xaListLen(as) == 3) && alEq(xaAirVOpTag(nth(0, as)), alSym("var")))) {
			return nil
		} else {
			cn := xaAirVOpArg1(nth(0, as))
			ta := nth(1, as)
			fa := nth(2, as)
			if (!(alEqual(xaAirOptLAfConst01(fa, ty, bdef), 0))) {
				return nil
			} else {
				tv := xaAirOptLAfConst01(ta, ty, bdef)
				if alEqual(tv, 1) {
					if pairp(acc) {
						return alCons(cn, acc)
					} else {
						return nil
					}
				} else if alEq(xaAirVOpTag(ta), alSym("var")) {
					return xaAirOptLAfSelChain(
						alGet(bdef, xaAirVOpArg1(ta)),
						ty,
						bdef,
						alCons(cn, acc),
						alWrap((depth - 1)),
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Collect inner `l.select` var names consumed by another `l.select` in the same block so only chain roots rewrite.
// local
func xaAirOptLAfSelInner(insts any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		as := xaAirInstArgs(ins)
		return xaAirOptLAfSelInner(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (alEqual(op, "l.select") && (xaListLen(as) == 3) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) { return alPut(m, xaAirVOpArg1(nth(1, as)), true) }; return m }(),
		)
	}
}

// Match `c = (l.ge (var x) (imm-i 0))` or `(l.le (imm-i 0) (var x))` on `i64` `x`; returns `x` or nil.
// local
func xaAirOptLAfGe0Var(cn any, fdef any, valtbl any) any {
	di := alGet(fdef, cn)
	if (di == nil) {
		return nil
	} else {
		op0 := xaAirInstOp(di)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		as := xaAirInstArgs(di)
		if (alEqual(op, "l.ge") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 0}) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), valtbl)), "i64")) {
			return xaAirVOpArg1(nth(0, as))
		} else if (alEqual(op, "l.le") &&
			(xaListLen(as) == 2) &&
			alEqual(nth(0, as), []any{alSym("imm-i"), 0}) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, as), valtbl)), "i64")) {
			return xaAirVOpArg1(nth(1, as))
		} else {
			return nil
		}
	}
}

// Partition condition vars `cs` into `(cons ge0-xs other-cs)`.
// local
func xaAirOptLAfPartGe0(cs any, fdef any, valtbl any, gx any, oc any) any {
	if (cs == nil) {
		return alCons(reverse(gx), reverse(oc))
	} else {
		x := xaAirOptLAfGe0Var(alHead(cs), fdef, valtbl)
		if (x == nil) {
			return xaAirOptLAfPartGe0(alTail(cs), fdef, valtbl, gx, alCons(alHead(cs), oc))
		} else {
			return xaAirOptLAfPartGe0(alTail(cs), fdef, valtbl, alCons(x, gx), oc)
		}
	}
}

// Emit `l.or` chain over `xs` (`len >= 2`) onto `acc`; returns `(list res-var rev-acc next-k used1)`.
// local
func xaAirOptLAfEmitOrXs(cur any, xs any, src any, valtbl any, k any, used any, acc any) any {
	if (xs == nil) {
		return []any{cur, acc, k, used}
	} else {
		fr := xaAirOptLAfFresh("_af_", k, valtbl, used)
		ni := xaAirMkInst(
			[]any{[]any{nth(0, fr), "i64"}},
			"l.or",
			[]any{[]any{alSym("var"), cur}, []any{alSym("var"), alHead(xs)}},
			nil,
			src,
			nil,
		)
		return xaAirOptLAfEmitOrXs(
			nth(0, fr),
			alTail(xs),
			src,
			valtbl,
			nth(1, fr),
			nth(2, fr),
			alCons(ni, acc),
		)
	}
}

// Emit `l.zext b1 -> i64` + `l.and` conjunction over `cs` (`len >= 1`); returns `(list res-var rev-acc next-k used1)`.
// local
func xaAirOptLAfEmitAndCs(cur any, cs any, src any, valtbl any, k any, used any, acc any) any {
	if (cs == nil) {
		return []any{cur, acc, k, used}
	} else {
		f1 := xaAirOptLAfFresh("_af_", k, valtbl, used)
		iz := xaAirMkInst(
			[]any{[]any{nth(0, f1), "i64"}},
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(cs)}},
			nil,
			src,
			nil,
		)
		if (cur == nil) {
			return xaAirOptLAfEmitAndCs(
				nth(0, f1),
				alTail(cs),
				src,
				valtbl,
				nth(1, f1),
				nth(2, f1),
				alCons(iz, acc),
			)
		} else {
			f2 := xaAirOptLAfFresh("_af_", nth(1, f1), valtbl, nth(2, f1))
			ia := xaAirMkInst(
				[]any{[]any{nth(0, f2), "i64"}},
				"l.and",
				[]any{[]any{alSym("var"), cur}, []any{alSym("var"), nth(0, f1)}},
				nil,
				src,
				nil,
			)
			return xaAirOptLAfEmitAndCs(
				nth(0, f2),
				alTail(cs),
				src,
				valtbl,
				nth(1, f2),
				nth(2, f2),
				alCons(ia, alCons(iz, acc)),
			)
		}
	}
}

// Try 4A.4 boolean `l.select` conjunction + sign-bit OR fold on root `ins`.
// local
func xaAirOptLAfTryBoolSel(ins any, d0 any, bdef any, fdef any, inner any, valtbl any, k any, used any) any {
	dn := xaAirVDstName(d0)
	ty := alStr(xaAirVDstType(d0))
	if (alHas(inner, dn) || (!(alEqual(ty, "val") || alEqual(ty, "i64")))) {
		return nil
	} else {
		cs := xaAirOptLAfSelChain(ins, ty, bdef, nil, 16)
		if ((cs == nil) || (xaListLen(cs) < 2)) {
			return nil
		} else {
			pt := xaAirOptLAfPartGe0(cs, fdef, valtbl, nil, nil)
			gx := alHead(pt)
			oc := alTail(pt)
			src := xaAirInstSrc(ins)
			rGe := func() any {
				if (xaListLen(gx) >= 2) {
					ro := xaAirOptLAfEmitOrXs(alHead(gx), alTail(gx), src, valtbl, k, used, nil)
					fc := xaAirOptLAfFresh("_af_", nth(2, ro), valtbl, nth(3, ro))
					ic := xaAirMkInst(
						[]any{[]any{nth(0, fc), "b1"}},
						"l.ge",
						[]any{[]any{alSym("var"), nth(0, ro)}, []any{alSym("imm-i"), 0}},
						nil,
						src,
						nil,
					)
					return []any{alCons(nth(0, fc), oc), alCons(ic, nth(1, ro)), nth(1, fc), nth(2, fc)}
				} else {
					return []any{cs, nil, k, used}
				}
			}()
			ra := xaAirOptLAfEmitAndCs(nil, nth(0, rGe), src, valtbl, nth(2, rGe), nth(3, rGe), nth(1, rGe))
			if alEqual(ty, "i64") {
				icp := xaAirMkInst(
					xaAirInstDsts(ins),
					"l.or",
					[]any{[]any{alSym("var"), nth(0, ra)}, []any{alSym("imm-i"), 0}},
					nil,
					src,
					nil,
				)
				return []any{alCons(icp, nth(1, ra)), nth(2, ra), nth(3, ra)}
			} else {
				fsh := xaAirOptLAfFresh("_af_", nth(2, ra), valtbl, nth(3, ra))
				ish := xaAirMkInst(
					[]any{[]any{nth(0, fsh), "i64"}},
					"l.shl",
					[]any{[]any{alSym("var"), nth(0, ra)}, []any{alSym("imm-i"), 3}},
					nil,
					src,
					nil,
				)
				ifx := xaAirMkInst(
					xaAirInstDsts(ins),
					"l.fix.word",
					[]any{[]any{alSym("var"), nth(0, fsh)}},
					[]any{"fix"},
					src,
					[]any{[]any{"tag0", true}},
				)
				return []any{alCons(ifx, alCons(ish, nth(1, ra))), nth(1, fsh), nth(2, fsh)}
			}
		}
	}
}

// Try B2.1 two-constant `l.add.ovf`/`l.sub.ovf` fold (s60 operands guarantee zero 64-bit signed overflow).
// local
func xaAirOptLAfTryConstOvf(ins any, op any, dsts any, k any, used any) any {
	as := xaAirInstArgs(ins)
	if (!((alEqual(op, "l.add.ovf") || alEqual(op, "l.sub.ovf")) &&
		(xaListLen(dsts) == 2) &&
		(xaListLen(as) == 2) &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alEqual(alStr(xaAirVDstType(nth(0, dsts))), "i64") &&
		alEqual(alStr(xaAirVDstType(nth(1, dsts))), "b1"))) {
		return nil
	} else {
		a := xaAirVOpArg1(nth(0, as))
		b := xaAirVOpArg1(nth(1, as))
		if (!(alTruthy(xaAirOptLAfS60P(a)) && alTruthy(xaAirOptLAfS60P(b)))) {
			return nil
		} else {
			res := func() any { if alEqual(op, "l.add.ovf") { return (a + b) }; return (a - b) }()
			src := xaAirInstSrc(ins)
			i1 := xaAirMkInst(
				[]any{nth(0, dsts)},
				"l.or",
				[]any{[]any{alSym("imm-i"), res}, []any{alSym("imm-i"), 0}},
				nil,
				src,
				nil,
			)
			i2 := xaAirMkInst(
				[]any{nth(1, dsts)},
				"l.ne",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
				nil,
				src,
				nil,
			)
			return []any{[]any{i2, i1}, k, used}
		}
	}
}

// True when `vn` is defined by `(l.sext (type i64) i32_var)` (strictly `[-2^31, 2^31-1]`).
// local
func xaAirOptLAfSext32P(vn any, fdef any, valtbl any) any {
	di := alGet(fdef, vn)
	return alAnd(
		(!(di == nil)),
		func() any {
			return alAnd(
				alEqual(alStr(xaAirInstOp(di)), "l.sext"),
				func() any {
					return func() any {
						as := xaAirInstArgs(di)
						return ((xaListLen(as) == 2) &&
							alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
							alEqual(alStr(xaAirVOpType(nth(1, as), valtbl)), "i32"))
					}()
				},
			)
		},
	)
}

// Strictly tail-recursive worklist check that every var in `wl` lies in `[-2^32, 2^32]`
// (`sext i32`, `add`/`sub` of two `sext i32`, negated, or `l.select` of two).
// local
func xaAirOptLAfS32xWl(wl any, fdef any, valtbl any, rem any) any {
	if (wl == nil) {
		return true
	} else if (rem <= 0) {
		return nil
	} else if alTruthy(xaAirOptLAfSext32P(alHead(wl), fdef, valtbl)) {
		return xaAirOptLAfS32xWl(alTail(wl), fdef, valtbl, alWrap((rem - 1)))
	} else {
		di := alGet(fdef, alHead(wl))
		if (di == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(di))
			as := xaAirInstArgs(di)
			if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alTruthy(xaAirOptLAfSext32P(xaAirVOpArg1(nth(0, as)), fdef, valtbl)) &&
				alTruthy(xaAirOptLAfSext32P(xaAirVOpArg1(nth(1, as)), fdef, valtbl))) {
				return xaAirOptLAfS32xWl(alTail(wl), fdef, valtbl, alWrap((rem - 1)))
			} else if (alEqual(op, "l.sub") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
				(xaAirVOpArg1(nth(0, as)) == 0) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				return xaAirOptLAfS32xWl(alCons(xaAirVOpArg1(nth(1, as)), alTail(wl)), fdef, valtbl, alWrap((rem - 1)))
			} else if (alEqual(op, "l.select") &&
				(xaListLen(as) == 3) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(2, as)), alSym("var"))) {
				return xaAirOptLAfS32xWl(
					alCons(xaAirVOpArg1(nth(1, as)), alCons(xaAirVOpArg1(nth(2, as)), alTail(wl))),
					fdef,
					valtbl,
					alWrap((rem - 1)),
				)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirOptLAfS32xP(vn any, fdef any, valtbl any) any {
	return xaAirOptLAfS32xWl([]any{vn}, fdef, valtbl, 16)
}

// If `vn` is `(l.shl src (i 3))` with `s32x` `src`, return `src` var name; else nil.
// local
func xaAirOptLAfShl3S32x(vn any, fdef any, valtbl any) any {
	di := alGet(fdef, vn)
	if (di == nil) {
		return nil
	} else {
		op := alStr(xaAirInstOp(di))
		as := xaAirInstArgs(di)
		if (alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			(xaAirVOpArg1(nth(1, as)) == 3) &&
			alTruthy(xaAirOptLAfS32xP(xaAirVOpArg1(nth(0, as)), fdef, valtbl))) {
			return xaAirVOpArg1(nth(0, as))
		} else {
			return nil
		}
	}
}

// Try B2.3 `sext i32` + `l.shl _ 3` shift cancellation (`add`/`sub 0`/`select`/`sar`/`cmp`).
// local
func xaAirOptLAfTryShl3(ins any, op any, d0 any, fdef any, valtbl any, k any, used any) any {
	as := xaAirInstArgs(ins)
	src := xaAirInstSrc(ins)
	dsts := xaAirInstDsts(ins)
	if (alEqual(op, "l.add") &&
		alEqual(alStr(xaAirVDstType(d0)), "i64") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		a := xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(0, as)), fdef, valtbl)
		b := xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(1, as)), fdef, valtbl)
		if ((!(a == nil)) &&
			(!(b == nil)) &&
			alTruthy(xaAirOptLAfSext32P(a, fdef, valtbl)) &&
			alTruthy(xaAirOptLAfSext32P(b, fdef, valtbl))) {
			fr := xaAirOptLAfFresh("_af_", k, valtbl, used)
			i1 := xaAirMkInst(
				[]any{[]any{nth(0, fr), "i64"}},
				"l.add",
				[]any{[]any{alSym("var"), a}, []any{alSym("var"), b}},
				nil,
				src,
				nil,
			)
			i2 := xaAirMkInst(
				dsts,
				"l.shl",
				[]any{[]any{alSym("var"), nth(0, fr)}, []any{alSym("imm-i"), 3}},
				nil,
				src,
				nil,
			)
			return []any{[]any{i2, i1}, nth(1, fr), nth(2, fr)}
		} else {
			return nil
		}
	} else if (alEqual(op, "l.sub") &&
		alEqual(alStr(xaAirVDstType(d0)), "i64") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
		(xaAirVOpArg1(nth(0, as)) == 0) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		a := xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(1, as)), fdef, valtbl)
		if (a == nil) {
			return nil
		} else {
			fr := xaAirOptLAfFresh("_af_", k, valtbl, used)
			i1 := xaAirMkInst(
				[]any{[]any{nth(0, fr), "i64"}},
				"l.sub",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("var"), a}},
				nil,
				src,
				nil,
			)
			i2 := xaAirMkInst(
				dsts,
				"l.shl",
				[]any{[]any{alSym("var"), nth(0, fr)}, []any{alSym("imm-i"), 3}},
				nil,
				src,
				nil,
			)
			return []any{[]any{i2, i1}, nth(1, fr), nth(2, fr)}
		}
	} else if (alEqual(op, "l.select") &&
		alEqual(alStr(xaAirVDstType(d0)), "i64") &&
		(xaListLen(as) == 3) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("var"))) {
		a := xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(1, as)), fdef, valtbl)
		b := xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(2, as)), fdef, valtbl)
		if ((!(a == nil)) && (!(b == nil))) {
			fr := xaAirOptLAfFresh("_af_", k, valtbl, used)
			i1 := xaAirMkInst(
				[]any{[]any{nth(0, fr), "i64"}},
				"l.select",
				[]any{nth(0, as), []any{alSym("var"), a}, []any{alSym("var"), b}},
				nil,
				src,
				nil,
			)
			i2 := xaAirMkInst(
				dsts,
				"l.shl",
				[]any{[]any{alSym("var"), nth(0, fr)}, []any{alSym("imm-i"), 3}},
				nil,
				src,
				nil,
			)
			return []any{[]any{i2, i1}, nth(1, fr), nth(2, fr)}
		} else {
			return nil
		}
	} else if (alEqual(op, "l.sar") &&
		alEqual(alStr(xaAirVDstType(d0)), "i64") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		(xaAirVOpArg1(nth(1, as)) == 3)) {
		a := xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(0, as)), fdef, valtbl)
		if (a == nil) {
			return nil
		} else {
			return []any{
				[]any{
					xaAirMkInst(
						dsts,
						"l.or",
						[]any{[]any{alSym("var"), a}, []any{alSym("imm-i"), 0}},
						nil,
						src,
						nil,
					),
				},
				k,
				used,
			}
		}
	} else if (alEqual(alStr(xaAirVDstType(d0)), "b1") &&
		(xaListLen(as) == 2) &&
		(alEqual(op, "l.ge") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.ule") ||
			alEqual(op, "l.ult")) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
		a := xaAirOptLAfShl3S32x(xaAirVOpArg1(nth(0, as)), fdef, valtbl)
		kv := xaAirVOpArg1(nth(1, as))
		if ((!(a == nil)) &&
			alTruthy(xaAirOptLAfS60P(kv)) &&
			(alMod(kv, 8) == 0) &&
			((!(alEqual(op, "l.ule") || alEqual(op, "l.ult"))) || (kv >= 0))) {
			return []any{
				[]any{
					xaAirMkInst(
						dsts,
						op,
						[]any{[]any{alSym("var"), a}, []any{alSym("imm-i"), alDiv(kv, 8)}},
						nil,
						src,
						nil,
					),
				},
				k,
				used,
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Rewrite instructions `i..n-1` of one block with 4A.1 (OR-mask), 4A.2 (shifted bit cmp), 4A.4 (bool select),
// B2.1 (two-const `l.add.ovf`/`l.sub.ovf`), and B2.3 (`sext i32` + `l.shl 3` cancellation).
// local
func xaAirOptLAfRwInsts(insts any, i any, n any, bdef any, fdef any, inner any, valtbl any, k any, used any, acc any, chg any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), fdef, k, used, chg}
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return alHead(dsts) }; return nil }()
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		rw := func() any {
			if (!alTruthy(one)) {
				return xaAirOptLAfTryConstOvf(ins, op, dsts, k, used)
			} else if alEqual(op, "l.or") {
				return xaAirOptLAfTryOrMask(ins, d0, fdef, valtbl, k, used)
			} else if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) {
				return alOr(
					xaAirOptLAfTryShbit(ins, op, d0, fdef, valtbl, k, used),
					func() any {
						return xaAirOptLAfTryShl3(ins, op, d0, fdef, valtbl, k, used)
					},
				)
			} else if alEqual(op, "l.select") {
				return alOr(
					xaAirOptLAfTryBoolSel(ins, d0, bdef, fdef, inner, valtbl, k, used),
					func() any {
						return xaAirOptLAfTryShl3(ins, op, d0, fdef, valtbl, k, used)
					},
				)
			} else if (alEqual(op, "l.add") ||
				alEqual(op, "l.sub") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.ge") ||
				alEqual(op, "l.le") ||
				alEqual(op, "l.gt") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.ule") ||
				alEqual(op, "l.ult")) {
				return xaAirOptLAfTryShl3(ins, op, d0, fdef, valtbl, k, used)
			} else {
				return nil
			}
		}()
		if (rw == nil) {
			return xaAirOptLAfRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				bdef,
				fdef,
				inner,
				valtbl,
				k,
				used,
				alCons(ins, acc),
				chg,
			)
		} else {
			rnew := nth(0, rw)
			fdef1 := xaAirOptLAfFdefList(rnew, fdef)
			return xaAirOptLAfRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				bdef,
				fdef1,
				inner,
				valtbl,
				nth(1, rw),
				nth(2, rw),
				xaAppendFast(rnew, acc),
				true,
			)
		}
	}
}

// Add newly generated instructions in list `xs` to `fdef`.
// local
func xaAirOptLAfFdefList(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		dsts := xaAirInstDsts(ins)
		return xaAirOptLAfFdefList(
			alTail(xs),
			func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alPut(m, xaAirVDstName(alHead(dsts)), ins) }; return m }(),
		)
	}
}

// Sweep all blocks `b..nb-1` for algebraic instruction folds (4A.1, 4A.2, 4A.4).
// local
func xaAirOptLAfInstBlks(blks any, b any, nb any, fdef any, valtbl any, k any, used any, acc any, chg any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), chg}
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		bdef := xaAirOptLAfFdefInsts(insts, 0, ni, map[any]any{})
		inner := xaAirOptLAfSelInner(insts, 0, ni, map[any]any{})
		r := xaAirOptLAfRwInsts(insts, 0, ni, bdef, fdef, inner, valtbl, k, used, nil, nil)
		nblk := func() any {
			if alTruthy(nth(4, r)) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirOptLAfInstBlks(
			blks,
			alWrap((b + 1)),
			nb,
			nth(1, r),
			valtbl,
			nth(2, r),
			nth(3, r),
			alCons(nblk, acc),
			alOr(chg, func() any { return nth(4, r) }),
		)
	}
}

// Count references to SSA var names inside operand list `ops` (strictly tail-recursive over `blk-ref`/`sw-arm`).
// local
func xaAirOptLAfAddOpUses(ops any, bid any, m any) any {
	if (ops == nil) {
		return m
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			vn := xaAirVOpArg1(o)
			old := alGet(m, vn)
			return xaAirOptLAfAddOpUses(
				alTail(ops),
				bid,
				alPut(m, vn, func() any {
					if (old == nil) {
						return bid
					} else if (old == bid) {
						return bid
					} else {
						return -1
					}
				}()),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirOptLAfAddOpUses(xaAppendFast(nth(2, o), alTail(ops)), bid, m)
		} else if (alEq(tg, alSym("sw-arm")) && pairp(nth(2, o)) && alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
			return xaAirOptLAfAddOpUses(xaAppendFast(nth(2, nth(2, o)), alTail(ops)), bid, m)
		} else {
			return xaAirOptLAfAddOpUses(alTail(ops), bid, m)
		}
	}
}

// local
func xaAirOptLAfBlkUsesI(insts any, i any, n any, bid any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirOptLAfBlkUsesI(
			insts,
			alWrap((i + 1)),
			n,
			bid,
			xaAirOptLAfAddOpUses(xaAirInstArgs(alVecRef(insts, i)), bid, m),
		)
	}
}

// Map each used var to its sole using block index, or `-1` if used in multiple blocks.
func xaAirOptLAfVarUblk(blks any, b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		m1 := xaAirOptLAfBlkUsesI(insts, 0, alLen(insts), b, m)
		m2 := func() any { if (tm == nil) { return m1 }; return xaAirOptLAfAddOpUses(xaAirTermArgs(tm), b, m1) }()
		return xaAirOptLAfVarUblk(blks, alWrap((b + 1)), nb, m2)
	}
}

// Verify all instructions in block `bid` are pure bit-test ops whose defs are never used outside `bid`.
// local
func xaAirOptLAfPureLocalP(insts any, i any, n any, bid any, ublk any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		if ((alEqual(op, "l.and") ||
				alEqual(op, "l.eq") ||
				alEqual(op, "l.ne") ||
				alEqual(op, "l.val.bits")) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alTruthy(func() any {
				u := alGet(ublk, xaAirVDstName(alHead(dsts)))
				return ((u == nil) || (u == bid))
			}())) {
			return xaAirOptLAfPureLocalP(insts, alWrap((i + 1)), n, bid, ublk)
		} else {
			return nil
		}
	}
}

// Extract normalized bit-test `(list x m k)` meaning `jump-target iff (x & m) != k`, for condition `cn`
// with `jump-on-true-p`. Supports `(x & m) != k`, `(x & m) == k` (flipped), and single-bit `(x & m) == 0`.
// local
func xaAirOptLAfBittestOf(cn any, jumpOnTrueP any, fdef any, valtbl any) any {
	ci := alGet(fdef, cn)
	if (ci == nil) {
		return nil
	} else {
		op0 := xaAirInstOp(ci)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		vi := func() any { if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) { return xaAirOptLAfVarImm(xaAirInstArgs(ci)) }; return nil }()
		if ((vi == nil) || (!alTruthy(xaAirOptLAfU60P(alTail(vi))))) {
			return nil
		} else {
			ai := alGet(fdef, alHead(vi))
			aop := func() any {
				if (ai == nil) {
					return ""
				} else {
					o := xaAirInstOp(ai)
					if stringp(o) {
						return o
					} else {
						return alStr(o)
					}
				}
			}()
			avi := func() any { if alEqual(aop, "l.and") { return xaAirOptLAfVarImm(xaAirInstArgs(ai)) }; return nil }()
			if ((avi == nil) ||
				(!alTruthy(xaAirOptLAfU60P(alTail(avi)))) ||
				(!(alEqual(alStr(xaAirVOpType([]any{alSym("var"), alHead(avi)}, valtbl)), "i64")))) {
				return nil
			} else {
				x := alHead(avi)
				m := alTail(avi)
				kv := alTail(vi)
				neJump := func() any { if alTruthy(jumpOnTrueP) { return alEqual(op, "l.ne") }; return alEqual(op, "l.eq") }()
				if (alTruthy(neJump) && ((kv & m) == kv)) {
					return []any{x, m, kv}
				} else if ((!alTruthy(neJump)) && (kv == 0) && alTruthy(xaAirOptLAfPow2P(m))) {
					return []any{x, m, m}
				} else if ((!alTruthy(neJump)) && (kv == m) && alTruthy(xaAirOptLAfPow2P(m))) {
					return []any{x, m, 0}
				} else {
					return nil
				}
			}
		}
	}
}

// Try 4A.3 disjoint bit-test branch fusion on block `b`. Returns `(list new-blk dead-nid next-k used1)` or nil.
// local
func xaAirOptLAfTryBtbr(blk any, b any, blks any, blkidx any, ic any, ublk any, fdef any, valtbl any, dead any, k any, used any) any {
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!(alEqual(top, "br") &&
		(xaListLen(ta) == 3) &&
		alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")))) {
		return nil
	} else {
		cn1 := xaAirVOpArg1(nth(0, ta))
		tref := nth(1, ta)
		eref := nth(2, ta)
		return alOr(
			xaAirOptLAfBtbrDir(
				blk,
				b,
				cn1,
				true,
				tref,
				eref,
				blks,
				blkidx,
				ic,
				ublk,
				fdef,
				valtbl,
				dead,
				k,
				used,
			),
			func() any {
				return xaAirOptLAfBtbrDir(
					blk,
					b,
					cn1,
					nil,
					eref,
					tref,
					blks,
					blkidx,
					ic,
					ublk,
					fdef,
					valtbl,
					dead,
					k,
					used,
				)
			},
		)
	}
}

// Directional helper for 4A.3: `b` jumps to `tref` when `cn1 == jtrue1`, else falls to single-pred `nref`.
// local
func xaAirOptLAfBtbrDir(blk any, b any, cn1 any, jtrue1 any, tref any, nref any, blks any, blkidx any, ic any, ublk any, fdef any, valtbl any, dead any, k any, used any) any {
	if (!(nth(2, nref) == nil)) {
		return nil
	} else {
		nid := alGet(blkidx, nth(1, nref))
		if ((nid == nil) || (nid == b) || (nid == 0) || alHas(dead, nid) || (!(alGet(ic, nid) == 1))) {
			return nil
		} else {
			nb := alVecRef(blks, nid)
			ninsts := xaAirBlkInsts(nb)
			ntm := xaAirBlkTerm(nb)
			ntop := func() any { if (ntm == nil) { return "" }; return alStr(xaAirTermOp(ntm)) }()
			nta := func() any { if (ntm == nil) { return nil }; return xaAirTermArgs(ntm) }()
			if (!((xaAirBlkParams(nb) == nil) &&
				alEqual(ntop, "br") &&
				(xaListLen(nta) == 3) &&
				alEq(xaAirVOpTag(nth(0, nta)), alSym("var")) &&
				alTruthy(xaAirOptLAfPureLocalP(ninsts, 0, alLen(ninsts), nid, ublk)))) {
				return nil
			} else {
				bt1 := xaAirOptLAfBittestOf(cn1, jtrue1, fdef, valtbl)
				nt1 := nth(1, nta)
				ne1 := nth(2, nta)
				mTrue := alEqual(nt1, tref)
				mFalse := ((!alTruthy(mTrue)) && alEqual(ne1, tref))
				if ((bt1 == nil) || ((!alTruthy(mTrue)) && (!alTruthy(mFalse)))) {
					return nil
				} else {
					bt2 := xaAirOptLAfBittestOf(xaAirVOpArg1(nth(0, nta)), mTrue, fdef, valtbl)
					finRef := func() any { if alTruthy(mTrue) { return ne1 }; return nt1 }()
					if ((bt2 == nil) ||
						(!(nth(2, finRef) == nil)) ||
						(!(nth(2, tref) == nil)) ||
						(!(alEqual(nth(0, bt1), nth(0, bt2)))) ||
						(!((nth(1, bt1) & nth(1, bt2)) == 0)) ||
						alEqual(nth(1, finRef), xaAirBlkName(nb))) {
						return nil
					} else {
						f1 := xaAirOptLAfFresh("_af_", k, valtbl, used)
						f2 := xaAirOptLAfFresh("_af_", nth(1, f1), valtbl, nth(2, f1))
						src := xaAirTermSrc(xaAirBlkTerm(blk))
						ia := xaAirMkInst(
							[]any{[]any{nth(0, f1), "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), nth(0, bt1)}, []any{alSym("imm-i"), (nth(1, bt1) | nth(1, bt2))}},
							nil,
							src,
							nil,
						)
						icm := xaAirMkInst(
							[]any{[]any{nth(0, f2), "b1"}},
							"l.ne",
							[]any{[]any{alSym("var"), nth(0, f1)}, []any{alSym("imm-i"), (nth(2, bt1) | nth(2, bt2))}},
							nil,
							src,
							nil,
						)
						bi := xaAirBlkInsts(blk)
						nvec := xaAirListToVec(reverse(alCons(icm, alCons(ia, xaAirOptLIcPushVec(bi, 0, alLen(bi), nil)))))
						nterm := xaAirMkTerm("br", []any{[]any{alSym("var"), nth(0, f2)}, tref, finRef}, src, nil)
						return []any{
							xaAirMkBlk(
								xaAirBlkId(blk),
								xaAirBlkName(blk),
								xaAirBlkParams(blk),
								nvec,
								nterm,
								xaAirBlkAttrs(blk),
							),
							nid,
							nth(1, f2),
							nth(2, f2),
						}
					}
				}
			}
		}
	}
}

// Try B2.2 signed-range unsigned compare fusion `(x >= 0) && (x <= K)` -> `(l.ule x (i K))` (or `< K` -> `l.ult`).
// local
func xaAirOptLAfTryRngbr(blk any, b any, blks any, blkidx any, ic any, ublk any, fdef any, valtbl any, dead any, k any, used any) any {
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!(alEqual(top, "br") &&
		(xaListLen(ta) == 3) &&
		alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
		(nth(2, nth(1, ta)) == nil))) {
		return nil
	} else {
		cn1 := xaAirVOpArg1(nth(0, ta))
		nref := nth(1, ta)
		fref := nth(2, ta)
		ci1 := alGet(fdef, cn1)
		nid := alGet(blkidx, nth(1, nref))
		if ((ci1 == nil) ||
			(nid == nil) ||
			(nid == b) ||
			(nid == 0) ||
			alHas(dead, nid) ||
			(!(alGet(ic, nid) == 1))) {
			return nil
		} else {
			op1 := alStr(xaAirInstOp(ci1))
			as1 := xaAirInstArgs(ci1)
			x := func() any {
				if (alEqual(op1, "l.ge") &&
					(xaListLen(as1) == 2) &&
					alEq(xaAirVOpTag(nth(0, as1)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as1)), alSym("imm-i")) &&
					(xaAirVOpArg1(nth(1, as1)) == 0)) {
					return xaAirVOpArg1(nth(0, as1))
				} else if (alEqual(op1, "l.gt") &&
					(xaListLen(as1) == 2) &&
					alEq(xaAirVOpTag(nth(0, as1)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as1)), alSym("imm-i")) &&
					(xaAirVOpArg1(nth(1, as1)) == -1)) {
					return xaAirVOpArg1(nth(0, as1))
				} else {
					return nil
				}
			}()
			nb := alVecRef(blks, nid)
			ninsts := xaAirBlkInsts(nb)
			ntm := xaAirBlkTerm(nb)
			ntop := func() any { if (ntm == nil) { return "" }; return alStr(xaAirTermOp(ntm)) }()
			nta := func() any { if (ntm == nil) { return nil }; return xaAirTermArgs(ntm) }()
			if ((x == nil) ||
				(!(alEqual(alStr(xaAirVOpType([]any{alSym("var"), x}, valtbl)), "i64"))) ||
				(!(xaAirBlkParams(nb) == nil)) ||
				(!(xaAirBlkAttrs(nb) == nil)) ||
				(!(alLen(ninsts) == 1)) ||
				(!(alEqual(ntop, "br"))) ||
				(!(xaListLen(nta) == 3)) ||
				(!(alEq(xaAirVOpTag(nth(0, nta)), alSym("var")))) ||
				(!(alEq(xaAirVOpTag(nth(1, nta)), alSym("blk-ref")))) ||
				(!(nth(2, nth(1, nta)) == nil)) ||
				(!(nth(2, fref) == nil)) ||
				(!(alEqual(nth(2, nta), fref))) ||
				alEqual(nth(1, nth(1, nta)), xaAirBlkName(nb))) {
				return nil
			} else {
				ci2 := alVecRef(ninsts, 0)
				ds2 := xaAirInstDsts(ci2)
				cn2 := xaAirVOpArg1(nth(0, nta))
				op2 := alStr(xaAirInstOp(ci2))
				as2 := xaAirInstArgs(ci2)
				if (!(pairp(ds2) &&
					(alTail(ds2) == nil) &&
					alEqual(xaAirVDstName(alHead(ds2)), cn2) &&
					alTruthy(func() any {
						u := alGet(ublk, cn2)
						return ((u == nil) || (u == nid))
					}()) &&
					(alEqual(op2, "l.le") || alEqual(op2, "l.lt")) &&
					(xaListLen(as2) == 2) &&
					alEq(xaAirVOpTag(nth(0, as2)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, as2)), x) &&
					alEq(xaAirVOpTag(nth(1, as2)), alSym("imm-i")))) {
					return nil
				} else {
					kv := xaAirVOpArg1(nth(1, as2))
					if (!(alTruthy(xaAirOptLAfS60P(kv)) &&
						alTruthy(func() any { if alEqual(op2, "l.le") { return (kv >= 0) }; return (kv > 0) }()))) {
						return nil
					} else {
						fr := xaAirOptLAfFresh("_af_", k, valtbl, used)
						src := xaAirTermSrc(tm)
						uop := func() any { if alEqual(op2, "l.le") { return "l.ule" }; return "l.ult" }()
						icm := xaAirMkInst(
							[]any{[]any{nth(0, fr), "b1"}},
							uop,
							[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), kv}},
							nil,
							src,
							nil,
						)
						bi := xaAirBlkInsts(blk)
						nvec := xaAirListToVec(reverse(alCons(icm, xaAirOptLIcPushVec(bi, 0, alLen(bi), nil))))
						nterm := xaAirMkTerm("br", []any{[]any{alSym("var"), nth(0, fr)}, nth(1, nta), fref}, src, nil)
						return []any{
							xaAirMkBlk(
								xaAirBlkId(blk),
								xaAirBlkName(blk),
								xaAirBlkParams(blk),
								nvec,
								nterm,
								xaAirBlkAttrs(blk),
							),
							nid,
							nth(1, fr),
							nth(2, fr),
						}
					}
				}
			}
		}
	}
}

// One pass of 4A.3 disjoint bit-test branch fusion + B2.2 signed-range unsigned fusion across `blks[b..nb-1]`.
// local
func xaAirOptLAfBtbrScan(blks any, b any, nb any, blkidx any, ic any, ublk any, fdef any, valtbl any, dead any, modM any, k any, used any, chg any) any {
	if (b >= nb) {
		return alCons(modM, chg)
	} else if alHas(dead, b) {
		return xaAirOptLAfBtbrScan(
			blks,
			alWrap((b + 1)),
			nb,
			blkidx,
			ic,
			ublk,
			fdef,
			valtbl,
			dead,
			modM,
			k,
			used,
			chg,
		)
	} else {
		r := alOr(
			xaAirOptLAfTryBtbr(alVecRef(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used),
			func() any {
				return xaAirOptLAfTryRngbr(alVecRef(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used)
			},
		)
		if (r == nil) {
			return xaAirOptLAfBtbrScan(
				blks,
				alWrap((b + 1)),
				nb,
				blkidx,
				ic,
				ublk,
				fdef,
				valtbl,
				dead,
				modM,
				k,
				used,
				chg,
			)
		} else {
			return xaAirOptLAfBtbrScan(
				blks,
				alWrap((b + 1)),
				nb,
				blkidx,
				ic,
				ublk,
				fdef,
				valtbl,
				alPut(dead, nth(1, r), true),
				alPut(modM, b, nth(0, r)),
				nth(2, r),
				nth(3, r),
				true,
			)
		}
	}
}

// local
func xaAirOptLAfBtbrIter(fn any, left any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((left <= 0) || (nb < 3)) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		ic := xaAirOptLIcIncnts(blks, 0, nb, bi, map[any]any{})
		ub := xaAirOptLAfVarUblk(blks, 0, nb, map[any]any{})
		fdef := xaAirOptLAfFdefBlks(blks, 0, nb, map[any]any{})
		r := xaAirOptLAfBtbrScan(
			blks,
			0,
			nb,
			bi,
			ic,
			ub,
			fdef,
			vt,
			map[any]any{},
			map[any]any{},
			0,
			map[any]any{},
			nil,
		)
		if (alTail(r) == nil) {
			return fn
		} else {
			nblks := xaAirOptLFdRebuild(blks, 0, nb, alHead(r), nil)
			fn1 := xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, nblks, bi)))
			return xaAirOptLAfBtbrIter(fn1, alWrap((left - 1)))
		}
	}
}

// Match a block's final `br` as `(list scrut-var key-imm arm-ref next-ref cond-name)` for 4A.5, or nil.
// local
func xaAirOptLAfEqBr(blk any, b any, fdef any, valtbl any, ublk any, singleInstP any) any {
	insts := xaAirBlkInsts(blk)
	ni := alLen(insts)
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!(alEqual(top, "br") &&
		(xaListLen(ta) == 3) &&
		alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
		alTruthy(func() any { if alTruthy(singleInstP) { return (ni == 1) }; return (ni >= 1) }()))) {
		return nil
	} else {
		cn := xaAirVOpArg1(nth(0, ta))
		ci := func() any { if alTruthy(singleInstP) { return alVecRef(insts, 0) }; return alGet(fdef, cn) }()
		cop := func() any {
			if (ci == nil) {
				return ""
			} else {
				o := xaAirInstOp(ci)
				if stringp(o) {
					return o
				} else {
					return alStr(o)
				}
			}
		}()
		vi := func() any { if (alEqual(cop, "l.eq") || alEqual(cop, "l.ne")) { return xaAirOptLAfVarImm(xaAirInstArgs(ci)) }; return nil }()
		if ((vi == nil) ||
			(!alTruthy(xaAirOptLAfS60P(alTail(vi)))) ||
			(!(alEqual(alStr(xaAirVOpType([]any{alSym("var"), alHead(vi)}, valtbl)), "i64"))) ||
			(alTruthy(singleInstP) &&
				alTruthy(func() any {
					ds := xaAirInstDsts(ci)
					return (!(pairp(ds) &&
						(alTail(ds) == nil) &&
						alEqual(xaAirVDstName(alHead(ds)), cn) &&
						alTruthy(func() any {
							u := alGet(ublk, cn)
							return ((u == nil) || (u == b))
						}())))
				}()))) {
			return nil
		} else if alEqual(cop, "l.eq") {
			return []any{alHead(vi), alTail(vi), nth(1, ta), nth(2, ta), cn}
		} else {
			return []any{alHead(vi), alTail(vi), nth(2, ta), nth(1, ta), cn}
		}
	}
}

// Walk linear `l.eq` chain from `nid` collecting `(arms-rev chain-ids-map default-ref)`.
// local
func xaAirOptLAfEqWalk(nid any, scrut any, blks any, blkidx any, ic any, fdef any, valtbl any, ublk any, keys any, arms any, cids any) any {
	blk := alVecRef(blks, nid)
	if ((nid == 0) || alHas(cids, nid) || (!(alGet(ic, nid) == 1)) || (!(xaAirBlkParams(blk) == nil))) {
		return []any{arms, cids, []any{alSym("blk-ref"), xaAirBlkName(blk), nil}}
	} else {
		eb := xaAirOptLAfEqBr(blk, nid, fdef, valtbl, ublk, true)
		if ((eb == nil) ||
			(!(alEqual(nth(0, eb), scrut))) ||
			alHas(keys, nth(1, eb)) ||
			(!(nth(2, nth(2, eb)) == nil)) ||
			(!(nth(2, nth(3, eb)) == nil))) {
			return []any{arms, cids, []any{alSym("blk-ref"), xaAirBlkName(blk), nil}}
		} else {
			nref := nth(3, eb)
			arms1 := alCons(alCons(nth(1, eb), nth(2, eb)), arms)
			cids1 := alPut(cids, nid, true)
			keys1 := alPut(keys, nth(1, eb), true)
			nxt := alGet(blkidx, nth(1, nref))
			if (nxt == nil) {
				return []any{arms1, cids1, nref}
			} else {
				return xaAirOptLAfEqWalk(nxt, scrut, blks, blkidx, ic, fdef, valtbl, ublk, keys1, arms1, cids1)
			}
		}
	}
}

// Tail-recursive insertion-sort for `(key . arm-ref)` pairs in ascending `key` order.
// local
func xaAirOptLAfInsArm(item any, xs any, pref any) any {
	if (xs == nil) {
		return xaRevPrepend(pref, []any{item})
	} else if (alHead(item) < alHead(alHead(xs))) {
		return xaRevPrepend(pref, alCons(item, xs))
	} else {
		return xaAirOptLAfInsArm(item, alTail(xs), alCons(alHead(xs), pref))
	}
}

func xaAirOptLAfSortArms(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirOptLAfSortArms(alTail(xs), xaAirOptLAfInsArm(alHead(xs), acc, nil))
	}
}

// Verify no arm or default target jumps back into any consumed chain block in `cids`.
func xaAirOptLAfTargetsSafeP(arms any, dref any, cids any, blkidx any) any {
	if (arms == nil) {
		id := alGet(blkidx, nth(1, dref))
		return ((id == nil) || (!(alHas(cids, id))))
	} else {
		id := alGet(blkidx, nth(1, alTail(alHead(arms))))
		if ((!(id == nil)) && alHas(cids, id)) {
			return nil
		} else {
			return xaAirOptLAfTargetsSafeP(alTail(arms), dref, cids, blkidx)
		}
	}
}

// Allocate a fresh block name `_afb_<k>` absent from `blkidx` and `bused`.
// local
func xaAirOptLAfFreshBlk(k any, blkidx any, bused any) any {
	nm := alCat("_afb_", alStr(k))
	if (alHas(blkidx, nm) || alHas(bused, nm)) {
		return xaAirOptLAfFreshBlk(alWrap((k + 1)), blkidx, bused)
	} else {
		return []any{nm, alWrap((k + 1)), alPut(bused, nm, true)}
	}
}

// Split list `xs` at index `n` into `(cons prefix suffix)`.
// local
func xaAirOptLAfSplitN(xs any, n any, acc any) any {
	if ((n <= 0) || (xs == nil)) {
		return alCons(reverse(acc), xs)
	} else {
		return xaAirOptLAfSplitN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Tail-recursive worklist builder for balanced binary decision tree over sorted `arms` (`len >= 1`).
// Each work item is `(list is-root bid bnm sub-arms)`. Returns `(list root-insts root-term new-blks-rev)`.
// local
func xaAirOptLAfBtWl(wl any, scrut any, dref any, src any, nbid any, vk any, bk any, vt any, blkidx any, vused any, bused any, rInsts any, rTerm any, blksAcc any) any {
	if (wl == nil) {
		return []any{rInsts, rTerm, blksAcc}
	} else {
		it := alHead(wl)
		rest := alTail(wl)
		isRoot := nth(0, it)
		bid := nth(1, it)
		bnm := nth(2, it)
		arms := nth(3, it)
		lenA := xaListLen(arms)
		if (lenA == 1) {
			fc := xaAirOptLAfFresh("_af_", vk, vt, vused)
			ic := xaAirMkInst(
				[]any{[]any{nth(0, fc), "b1"}},
				"l.eq",
				[]any{[]any{alSym("var"), scrut}, []any{alSym("imm-i"), alHead(alHead(arms))}},
				nil,
				src,
				nil,
			)
			tm := xaAirMkTerm("br", []any{[]any{alSym("var"), nth(0, fc)}, alTail(alHead(arms)), dref}, src, nil)
			if alTruthy(isRoot) {
				return xaAirOptLAfBtWl(
					rest,
					scrut,
					dref,
					src,
					nbid,
					nth(1, fc),
					bk,
					vt,
					blkidx,
					nth(2, fc),
					bused,
					[]any{ic},
					tm,
					blksAcc,
				)
			} else {
				nb := xaAirMkBlk(bid, bnm, nil, xaAirListToVec([]any{ic}), tm, nil)
				return xaAirOptLAfBtWl(
					rest,
					scrut,
					dref,
					src,
					nbid,
					nth(1, fc),
					bk,
					vt,
					blkidx,
					nth(2, fc),
					bused,
					rInsts,
					rTerm,
					alCons(nb, blksAcc),
				)
			}
		} else if (lenA == 2) {
			rb := xaAirOptLAfFreshBlk(bk, blkidx, bused)
			rnm := nth(0, rb)
			rid := nbid
			fc := xaAirOptLAfFresh("_af_", vk, vt, vused)
			ic := xaAirMkInst(
				[]any{[]any{nth(0, fc), "b1"}},
				"l.eq",
				[]any{[]any{alSym("var"), scrut}, []any{alSym("imm-i"), alHead(alHead(arms))}},
				nil,
				src,
				nil,
			)
			tm := xaAirMkTerm(
				"br",
				[]any{[]any{alSym("var"), nth(0, fc)}, alTail(alHead(arms)), []any{alSym("blk-ref"), rnm, nil}},
				src,
				nil,
			)
			wl1 := alCons([]any{nil, rid, rnm, alTail(arms)}, rest)
			if alTruthy(isRoot) {
				return xaAirOptLAfBtWl(
					wl1,
					scrut,
					dref,
					src,
					alWrap((nbid + 1)),
					nth(1, fc),
					nth(1, rb),
					vt,
					blkidx,
					nth(2, fc),
					nth(2, rb),
					[]any{ic},
					tm,
					blksAcc,
				)
			} else {
				nb := xaAirMkBlk(bid, bnm, nil, xaAirListToVec([]any{ic}), tm, nil)
				return xaAirOptLAfBtWl(
					wl1,
					scrut,
					dref,
					src,
					alWrap((nbid + 1)),
					nth(1, fc),
					nth(1, rb),
					vt,
					blkidx,
					nth(2, fc),
					nth(2, rb),
					rInsts,
					rTerm,
					alCons(nb, blksAcc),
				)
			}
		} else {
			sp := xaAirOptLAfSplitN(arms, alWrap(alDiv(lenA, 2)), nil)
			lArms := alHead(sp)
			rArms := alTail(sp)
			piv := alHead(alHead(rArms))
			lb := xaAirOptLAfFreshBlk(bk, blkidx, bused)
			rb := xaAirOptLAfFreshBlk(nth(1, lb), blkidx, nth(2, lb))
			lnm := nth(0, lb)
			rnm := nth(0, rb)
			lid := nbid
			rid := alWrap((nbid + 1))
			fc := xaAirOptLAfFresh("_af_", vk, vt, vused)
			ic := xaAirMkInst(
				[]any{[]any{nth(0, fc), "b1"}},
				"l.lt",
				[]any{[]any{alSym("var"), scrut}, []any{alSym("imm-i"), piv}},
				nil,
				src,
				nil,
			)
			tm := xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), nth(0, fc)},
					[]any{alSym("blk-ref"), lnm, nil},
					[]any{alSym("blk-ref"), rnm, nil},
				},
				src,
				nil,
			)
			wl1 := alCons([]any{nil, lid, lnm, lArms}, alCons([]any{nil, rid, rnm, rArms}, rest))
			if alTruthy(isRoot) {
				return xaAirOptLAfBtWl(
					wl1,
					scrut,
					dref,
					src,
					alWrap((nbid + 2)),
					nth(1, fc),
					nth(1, rb),
					vt,
					blkidx,
					nth(2, fc),
					nth(2, rb),
					[]any{ic},
					tm,
					blksAcc,
				)
			} else {
				nb := xaAirMkBlk(bid, bnm, nil, xaAirListToVec([]any{ic}), tm, nil)
				return xaAirOptLAfBtWl(
					wl1,
					scrut,
					dref,
					src,
					alWrap((nbid + 2)),
					nth(1, fc),
					nth(1, rb),
					vt,
					blkidx,
					nth(2, fc),
					nth(2, rb),
					rInsts,
					rTerm,
					alCons(nb, blksAcc),
				)
			}
		}
	}
}

// Try 4A.5 balanced binary search tree conversion on linear `>= 5`-arm `l.eq` chain rooted at `b`.
// local
func xaAirOptLAfBsearchScan(blks any, b any, nb any, blkidx any, ic any, fdef any, vt any, ublk any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		eb := xaAirOptLAfEqBr(blk, b, fdef, vt, ublk, nil)
		if ((eb == nil) || (!(nth(2, nth(2, eb)) == nil)) || (!(nth(2, nth(3, eb)) == nil))) {
			return xaAirOptLAfBsearchScan(blks, alWrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
		} else {
			nid := alGet(blkidx, nth(1, nth(3, eb)))
			if (nid == nil) {
				return xaAirOptLAfBsearchScan(blks, alWrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
			} else {
				wk := xaAirOptLAfEqWalk(
					nid,
					nth(0, eb),
					blks,
					blkidx,
					ic,
					fdef,
					vt,
					ublk,
					alPut(map[any]any{}, nth(1, eb), true),
					[]any{alCons(nth(1, eb), nth(2, eb))},
					alPut(map[any]any{}, b, true),
				)
				arms := nth(0, wk)
				cids := nth(1, wk)
				dref := nth(2, wk)
				if ((xaListLen(arms) >= 5) && alTruthy(xaAirOptLAfTargetsSafeP(arms, dref, cids, blkidx))) {
					return []any{b, nth(0, eb), xaAirOptLAfSortArms(arms, nil), dref}
				} else {
					return xaAirOptLAfBsearchScan(blks, alWrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
				}
			}
		}
	}
}

// local
func xaAirOptLAfBsearchFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if (nb < 6) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		ic := xaAirOptLIcIncnts(blks, 0, nb, bi, map[any]any{})
		fdef := xaAirOptLAfFdefBlks(blks, 0, nb, map[any]any{})
		ub := xaAirOptLAfVarUblk(blks, 0, nb, map[any]any{})
		hit := xaAirOptLAfBsearchScan(blks, 0, nb, bi, ic, fdef, vt, ub)
		if (hit == nil) {
			return fn
		} else {
			b0 := nth(0, hit)
			blk := alVecRef(blks, b0)
			bt := xaAirOptLAfBtWl(
				[]any{[]any{true, b0, xaAirBlkName(blk), nth(2, hit)}},
				nth(1, hit),
				nth(3, hit),
				xaAirTermSrc(xaAirBlkTerm(blk)),
				nb,
				0,
				0,
				vt,
				bi,
				map[any]any{},
				map[any]any{},
				nil,
				nil,
				nil,
			)
			bi0 := xaAirBlkInsts(blk)
			ni0 := xaAirListToVec(xaAppendFast(reverse(xaAirOptLIcPushVec(bi0, 0, alLen(bi0), nil)), nth(0, bt)))
			nblk0 := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				ni0,
				nth(1, bt),
				xaAirBlkAttrs(blk),
			)
			base := xaAirOptLFdRebuild(blks, 0, nb, alPut(map[any]any{}, b0, nblk0), nil)
			allB := xaAirListToVec(xaAppendFast(reverse(xaAirOptLIcPushVec(base, 0, alLen(base), nil)), reverse(nth(2, bt))))
			return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn, allB)))
		}
	}
}

// Sink single-use `br` comparison `cn` to the end of `blk` past pure intervening instructions (restores cmp+jcc fusion).
// local
func xaAirOptLAfSinkBrcmpBlk(blk any) any {
	insts := xaAirBlkInsts(blk)
	ni := alLen(insts)
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!((ni >= 2) &&
		alEqual(top, "br") &&
		(xaListLen(ta) == 3) &&
		alEq(xaAirVOpTag(nth(0, ta)), alSym("var")))) {
		return nil
	} else {
		cn := xaAirVOpArg1(nth(0, ta))
		lastI := alVecRef(insts, alWrap((ni - 1)))
		lds := xaAirInstDsts(lastI)
		if (pairp(lds) && (alTail(lds) == nil) && alEqual(xaAirVDstName(alHead(lds)), cn)) {
			return nil
		} else {
			ci := xaAirOptLAfFindCmpIdx(insts, 0, alWrap((ni - 1)), cn)
			if ((ci < 0) || (!(alTruthy(xaAirOptLAfTailPureNoUseP(insts, alWrap((ci + 1)), ni, cn))))) {
				return nil
			} else {
				cins := alVecRef(insts, ci)
				pre := xaAirOptLIcPushVec(insts, 0, ci, nil)
				mid := xaAirOptLIcPushVec(insts, alWrap((ci + 1)), ni, pre)
				nvec := xaAirListToVec(reverse(alCons(cins, mid)))
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nvec,
					tm,
					xaAirBlkAttrs(blk),
				)
			}
		}
	}
}

// local
func xaAirOptLAfFindCmpIdx(insts any, i any, lim any, cn any) any {
	if (i >= lim) {
		return -1
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(xaAirVDstName(alHead(ds)), cn) &&
			alTruthy(xaAirOptLCmpOpP(alStr(xaAirInstOp(ins))))) {
			return i
		} else {
			return xaAirOptLAfFindCmpIdx(insts, alWrap((i + 1)), lim, cn)
		}
	}
}

// local
func xaAirOptLAfTailPureNoUseP(insts any, i any, n any, cn any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (alTruthy(xaAirOptLIcOpOkP(op)) &&
			(!(alTruthy(xaAirUivOpsMentionP(xaAirInstArgs(ins), cn, "__none__"))))) {
			return xaAirOptLAfTailPureNoUseP(insts, alWrap((i + 1)), n, cn)
		} else {
			return nil
		}
	}
}

// local
func xaAirOptLAfSinkBlks(blks any, b any, nb any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		blk := alVecRef(blks, b)
		nb1 := xaAirOptLAfSinkBrcmpBlk(blk)
		return xaAirOptLAfSinkBlks(
			blks,
			alWrap((b + 1)),
			nb,
			alCons(func() any { if (nb1 == nil) { return blk }; return nb1 }(), acc),
			alOr(chg, func() any { return (!(nb1 == nil)) }),
		)
	}
}

// Public AIR-L pass: algebraic folds (OR-mask merge, shifted bit-test, bool select + sign-bit OR,
// two-const `l.*.ovf`, `sext i32` + `l.shl 3` cancellation, disjoint bit-test & signed-range branch fusion,
// balanced binary search for dense `l.eq` chains, and branch-compare sinking).
func xaAirOptLAlgFoldFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")))) ||
		(nb <= 0) ||
		alTruthy(xaAirOptHasHandlerP(blks, 0, nb)) ||
		alTruthy(xaAirOptLIcHasHcaseP(blks, 0, nb))) {
		return fn
	} else {
		fdef := xaAirOptLAfFdefBlks(blks, 0, nb, map[any]any{})
		vt := xaAirFnValtbl(fn)
		r1 := xaAirOptLAfInstBlks(blks, 0, nb, fdef, vt, 0, map[any]any{}, nil, nil)
		fn1 := func() any { if alTruthy(nth(1, r1)) { return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, nth(0, r1), xaAirFnBlkidx(fn))) }; return fn }()
		fn2 := xaAirOptLAfBtbrIter(fn1, 4)
		fn3 := xaAirOptLAfBsearchFn(fn2)
		fn4 := func() any { if (alEq(fn1, fn) && alEq(fn2, fn1) && alEq(fn3, fn2)) { return fn }; return xaAirOptLFnCore(fn3) }()
		b4 := xaAirFnBlocks(fn4)
		sr := xaAirOptLAfSinkBlks(b4, 0, alLen(b4), nil, nil)
		if alTruthy(alTail(sr)) {
			return xaAirOptRebuildFnBi(fn4, alHead(sr), xaAirFnBlkidx(fn4))
		} else {
			return fn4
		}
	}
}

// Rewrite the cloned `l.eq`/`l.ne` loop guard instruction `cn` to `l.uge`/`l.ult` with IV `xn` on the left.
// local
func xaAirOptLoopEq2uInsts(insts any, i int64, n int64, cn any, xn any, eop any, nop any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		op := func() any { if alEqual(d0, cn) { return xaAirOptLicmOpstr(xaAirInstOp(ins)) }; return nil }()
		as := func() any { if alEqual(op, eop) { return xaAirInstArgs(ins) }; return nil }()
		nins := func() any {
			if ((xaListLen(as) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, as))) &&
				alEqual(nth(1, nth(0, as)), xn)) {
				return xaAirMkInst(ds, nop, as, xaAirInstFacts(ins), xaAirInstSrc(ins), nil)
			} else if ((xaListLen(as) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(1, as))) &&
				alEqual(nth(1, nth(1, as)), xn)) {
				return xaAirMkInst(ds, nop, []any{nth(1, as), nth(0, as)}, xaAirInstFacts(ins), xaAirInstSrc(ins), nil)
			} else {
				return ins
			}
		}()
		return xaAirOptLoopEq2uInsts(insts, alWrap((i + 1)), n, cn, xn, eop, nop, alCons(nins, acc))
	}
}

// Walk fast-clone blocks `blks` to rewrite guard block `gbn`'s `l.eq`/`l.ne` guard to `l.uge`/`l.ult`.
// local
func xaAirOptLoopEq2uBlks(blks any, gbn any, cn any, xn any, eop any, nop any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		b1 := func() any {
			if alEqual(xaAirBlkName(b), gbn) {
				is := xaAirBlkInsts(b)
				return xaAirMkBlk(
					xaAirBlkId(b),
					xaAirBlkName(b),
					xaAirBlkParams(b),
					xaAirOptLoopEq2uInsts(is, 0, alLen(is), cn, xn, eop, nop, nil),
					xaAirBlkTerm(b),
					xaAirBlkAttrs(b),
				)
			} else {
				return b
			}
		}()
		return xaAirOptLoopEq2uBlks(alTail(blks), gbn, cn, xn, eop, nop, alCons(b1, acc))
	}
}

// Rewrite the cloned `l.eq`/`l.ne` loop guard in `cblks` to `l.uge`/`l.ult` once the BCE dispatch proved
// `0 <= b0 < lim`, `lim + c > lim`, and `(lim - b0) & (c - 1) = 0`, exposing `0 <=u iv <u lim` to AIR-L/MIR CT checks.
func xaAirOptLoopEqToU(cblks any, lp any, iv any, dk any, fx_2 any, blocks any, bmap any, vmap any) any {
	gbn := func() any { if (alTruthy(alVecRef(iv, 15)) && (alVecRef(iv, 13) == nil) && (alVecRef(iv, 14) == 0)) { return alGet(bmap, xaAirBlkName(alVecRef(blocks, alVecRef(iv, 12)))) }; return nil }()
	cv := func() any { if (gbn == nil) { return nil }; return alGet(vmap, alVecRef(iv, 10)) }()
	cn := func() any { if alTruthy(xaAirOptLicmVarP(cv)) { return nth(1, cv) }; return nil }()
	x := alVecRef(iv, 3)
	xn := func() any {
		if ((!(cn == nil)) && alTruthy(xaAirOptLicmVarP(x))) {
			rx := alGet(vmap, nth(1, x))
			if alTruthy(xaAirOptLicmVarP(rx)) {
				return nth(1, rx)
			} else {
				return nth(1, x)
			}
		} else {
			return nil
		}
	}()
	if (xn == nil) {
		return cblks
	} else {
		inv := alVecRef(iv, 11)
		return xaAirOptLoopEq2uBlks(
			cblks,
			gbn,
			cn,
			xn,
			func() any { if alTruthy(inv) { return "l.eq" }; return "l.ne" }(),
			func() any { if alTruthy(inv) { return "l.uge" }; return "l.ult" }(),
			nil,
		)
	}
}

