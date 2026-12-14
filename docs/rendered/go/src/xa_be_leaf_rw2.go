// [Alien pure view (go) | 133 fns, 0 structs | 0 effectful]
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

// True when operand o is `(imm-i v)`.
func xaBeLeafRwImmP(o any, v any) any {
	return (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o)) && (nth(1, o) == v))
}

// Instruction defining nm when its opcode is op, else nil.
func xaBeLeafRwDop(ref any, nm any, op any) any {
	i := func() any { if alTruthy(nm) { return xaBeLeafRwDinst(ref, nm) }; return nil }()
	if (alTruthy(i) && alEqual(xaBeLeafRwOp(i), op)) {
		return i
	} else {
		return nil
	}
}

// `(call.rt (sym s) args...)` symbol name of ins, or "".
func xaBeLeafRwRtSym(ins any) any {
	a := xaAirInstArgs(ins)
	if (alEqual(xaBeLeafRwOp(ins), "call.rt") &&
		pairp(a) &&
		pairp(alHead(a)) &&
		alEq(alHead(alHead(a)), alSym("imm-sym"))) {
		return alStr(nth(1, alHead(a)))
	} else {
		return ""
	}
}

// Operand i of ins.
func xaBeLeafRwArg(ins any, i any) any {
	return nth(i, xaAirInstArgs(ins))
}

// Use sites of nm restricted to instructions.
func xaBeLeafRwInstSites(ss any) any {
	return xaBeLeafRwInstSitesAcc(ss, nil)
}

func xaBeLeafRwInstSitesAcc(ss any, acc any) any {
	if (ss == nil) {
		return reverse(acc)
	} else if alEq(nth(1, alHead(ss)), alSym("inst")) {
		return xaBeLeafRwInstSitesAcc(alTail(ss), alCons(alHead(ss), acc))
	} else {
		return xaBeLeafRwInstSitesAcc(alTail(ss), acc)
	}
}

// True when the only reads of nm are the instructions/terminators whose identity is in allowed (a list of records).
func xaBeLeafRwUsesWithinP(ref any, nm any, allowed any) any {
	return xaBeLeafRwSitesInP(xaBeLeafRwSites(ref, nm), allowed)
}

func xaBeLeafRwSitesInP(ss any, allowed any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(xaBeLeafRwMemq(nth(2, alHead(ss)), allowed)) {
		return xaBeLeafRwSitesInP(alTail(ss), allowed)
	} else {
		return nil
	}
}

func xaBeLeafRwMemq(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEq(x, alHead(xs)) {
		return true
	} else {
		return xaBeLeafRwMemq(x, alTail(xs))
	}
}

// Block whose terminator is tm (by identity), or nil.
func xaBeLeafRwTermBlk(ref any, tm any) any {
	return xaBeLeafRwTermBlkNs(ref, alGet(ref, "order"), tm)
}

func xaBeLeafRwTermBlkNs(ref any, ns any, tm any) any {
	if (ns == nil) {
		return nil
	} else if alEq(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(ns))), tm) {
		return alHead(ns)
	} else {
		return xaBeLeafRwTermBlkNs(ref, alTail(ns), tm)
	}
}

// True when block bn has no parameters and exactly one incoming reference, from block pb slot k (calls `refs-to`,
// which avoids an `order` scan for 0 or 1 distinct predecessor block while still scanning that predecessor's
// terminator and matching edges, and scans `order` on multi-pred joins).
func xaBeLeafRwSingleEntryP(ref any, bn any, pb any, k any) any {
	b := xaBeLeafRwBlk(ref, bn)
	rs := xaBeLeafRwRefsTo(ref, bn)
	return alAnd(
		b,
		func() any {
			return ((xaBeLeafRbParams(b) == nil) &&
				pairp(rs) &&
				(alTail(rs) == nil) &&
				alEqual(nth(0, alHead(rs)), pb) &&
				(nth(1, alHead(rs)) == k))
		},
	)
}

// Retype parameter pn to type ty in the function parameter list and in its defining block's parameter list.
func xaBeLeafRwRetypeParam(ref any, pn any, ty any) any {
	d := xaBeLeafRwDef(ref, pn)
	b := func() any { if alTruthy(d) { return xaBeLeafRwBlk(ref, alHead(d)) }; return nil }()
	r1 := func() any { if (alTruthy(b) && alEqual(alHead(d), alHead(alGet(ref, "order")))) { return alPut(ref, "params", xaBeLeafRwRetypePs(alGet(ref, "params"), pn, ty)) }; return ref }()
	if (b == nil) {
		return r1
	} else {
		return xaBeLeafRwPutBlk(
			r1,
			xaBeLeafRbMk(
				alHead(d),
				xaBeLeafRwRetypePs(xaBeLeafRbParams(b), pn, ty),
				xaBeLeafRbInsts(b),
				xaBeLeafRbTerm(b),
				xaBeLeafRbAttrs(b),
			),
		)
	}
}

func xaBeLeafRwRetypePs(ps any, pn any, ty any) any {
	return xaBeLeafRwRetypePsAcc(ps, pn, ty, nil)
}

func xaBeLeafRwRetypePsAcc(ps any, pn any, ty any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if alEqual(alHead(alHead(ps)), pn) {
		return xaRevPrepend(acc, alCons([]any{pn, ty, nil}, alTail(ps)))
	} else {
		return xaBeLeafRwRetypePsAcc(alTail(ps), pn, ty, alCons(alHead(ps), acc))
	}
}

// Retype the (single) destination nm of its defining instruction to ty, optionally replacing its operands.
func xaBeLeafRwRetypeDst(ref any, nm any, ty any, args any) any {
	d := xaBeLeafRwDef(ref, nm)
	ins := alTail(d)
	return xaBeLeafRwReplInst(
		ref,
		alHead(d),
		ins,
		xaAirMkInst(
			[]any{[]any{nm, ty}},
			xaAirInstOp(ins),
			func() any { if (args == nil) { return xaAirInstArgs(ins) }; return args }(),
			nil,
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		),
	)
}

// Pass-through closure: P grows by every non-entry block parameter receiving `(var q)` with q in P on EVERY incoming
// reference (R10's enumeration). Returns the list.
func xaBeLeafRwPassClosure(ref any, pset any) any {
	n := xaBeLeafRwPassStep(ref, alTail(alGet(ref, "order")), pset)
	if (xaListLen(n) == xaListLen(pset)) {
		return pset
	} else {
		return xaBeLeafRwPassClosure(ref, n)
	}
}

func xaBeLeafRwPassStep(ref any, ns any, pset any) any {
	if (ns == nil) {
		return pset
	} else {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		rs := xaBeLeafRwRefsTo(ref, alHead(ns))
		return xaBeLeafRwPassStep(ref, alTail(ns), xaBeLeafRwPassPs(xaBeLeafRbParams(b), 0, rs, pset))
	}
}

func xaBeLeafRwPassPs(ps any, j any, rs any, pset any) any {
	if (ps == nil) {
		return pset
	} else if (pairp(rs) &&
		(!(alTruthy(member(alHead(alHead(ps)), pset)))) &&
		alTruthy(xaBeLeafRwAllArgsInP(rs, j, pset))) {
		return xaBeLeafRwPassPs(alTail(ps), alWrap((j + 1)), rs, alCons(alHead(alHead(ps)), pset))
	} else {
		return xaBeLeafRwPassPs(alTail(ps), alWrap((j + 1)), rs, pset)
	}
}

func xaBeLeafRwAllArgsInP(rs any, j any, pset any) any {
	if (rs == nil) {
		return true
	} else if alTruthy(func() any {
		a := nth(j, nth(2, alHead(rs)))
		return alAnd(xaBeLeafRwVname(a), func() any { return member(xaBeLeafRwVname(a), pset) })
	}()) {
		return xaBeLeafRwAllArgsInP(alTail(rs), j, pset)
	} else {
		return nil
	}
}

// True when site s is a terminator that passes nm only as block-reference arguments into parameters in P.
func xaBeLeafRwEdgeSiteP(ref any, s any, nm any, pset any) any {
	return alAnd(
		alEq(nth(1, s), alSym("term")),
		func() any {
			return alAnd(
				xaBeLeafRwEdgeArgsOkP(ref, xaBeLeafIvTermRefs(nth(2, s)), nm, pset),
				func() any {
					return (xaBeLeafRwCountOps(xaAirTermArgs(nth(2, s)), nm, 0) == xaBeLeafRwCountRefArgs(xaBeLeafIvTermRefs(nth(2, s)), nm, 0))
				},
			)
		},
	)
}

func xaBeLeafRwCountRefArgs(rs any, nm any, n any) any {
	if (rs == nil) {
		return n
	} else {
		return xaBeLeafRwCountRefArgs(alTail(rs), nm, xaBeLeafRwCountOps(nth(2, alHead(rs)), nm, n))
	}
}

func xaBeLeafRwEdgeArgsOkP(ref any, rs any, nm any, pset any) any {
	if (rs == nil) {
		return true
	} else if alTruthy(xaBeLeafRwEdgeArgsInP(
		nth(2, alHead(rs)),
		xaBeLeafRbParams(xaBeLeafRwBlk(ref, nth(1, alHead(rs)))),
		nm,
		pset,
	)) {
		return xaBeLeafRwEdgeArgsOkP(ref, alTail(rs), nm, pset)
	} else {
		return nil
	}
}

func xaBeLeafRwEdgeArgsInP(as any, ps any, nm any, pset any) any {
	if ((as == nil) || (ps == nil)) {
		return true
	} else if (alTruthy(xaBeLeafRwVarP(alHead(as), nm)) && (!(alTruthy(member(alHead(alHead(ps)), pset))))) {
		return nil
	} else {
		return xaBeLeafRwEdgeArgsInP(alTail(as), alTail(ps), nm, pset)
	}
}

// Match the R4 diamond headed by block hn on carrier name q (`(l.eq (l.and W 7) 0)` true -> F, false -> C):
// `(F C J tt c)` or nil. F is exactly `(= x (l.sar W' 3))` + `(jump J x)`, C a cold block holding exactly
// `(= y (call.rt rt_w1d_val_to_low_u64 q))` + `(jump J y)`, both parameterless single-entry arms, and J has exactly
// one parameter and exactly the two predecessors F and C.
func xaBeLeafRwR4Match(ref any, hn any, q any) any {
	h := xaBeLeafRwBlk(ref, hn)
	ta := func() any { if (alTruthy(h) && alEqual(xaBeLeafRwTop(h), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(h)) }; return nil }()
	c := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	ci := xaBeLeafRwDop(ref, c, "l.eq")
	tt := func() any { if (alTruthy(ci) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1), 0))) { return xaBeLeafRwVname(xaBeLeafRwArg(ci, 0)) }; return nil }()
	ti := xaBeLeafRwDop(ref, tt, "l.and")
	w := func() any { if (alTruthy(ti) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1), 7))) { return xaBeLeafRwVname(xaBeLeafRwArg(ti, 0)) }; return nil }()
	fn := func() any { if alTruthy(ta) { return nth(1, nth(1, ta)) }; return nil }()
	cn := func() any { if alTruthy(ta) { return nth(1, nth(2, ta)) }; return nil }()
	fb := func() any { if alTruthy(fn) { return xaBeLeafRwBlk(ref, fn) }; return nil }()
	cb := func() any { if alTruthy(cn) { return xaBeLeafRwBlk(ref, cn) }; return nil }()
	if (alTruthy(w) &&
		alTruthy(xaBeLeafRwWordOfP(ref, w, q)) &&
		alTruthy(fb) &&
		alTruthy(cb) &&
		(!(alEqual(fn, cn))) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1)) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2)) &&
		(nth(2, nth(1, ta)) == nil) &&
		(nth(2, nth(2, ta)) == nil)) {
		fi := xaBeLeafRbInsts(fb)
		ci2 := xaBeLeafRbInsts(cb)
		ftm := xaBeLeafRbTerm(fb)
		ctm := xaBeLeafRbTerm(cb)
		x := func() any {
			if (pairp(fi) &&
				(alTail(fi) == nil) &&
				alEqual(xaBeLeafRwOp(alHead(fi)), "l.sar") &&
				alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(alHead(fi), 1), 3)) &&
				alTruthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(alHead(fi), 0)), q))) {
				return xaBeLeafRwD0(alHead(fi))
			} else {
				return nil
			}
		}()
		y := func() any {
			if (pairp(ci2) &&
				(alTail(ci2) == nil) &&
				alTruthy(xaBeLeafRwColdP(cb)) &&
				alEqual(xaBeLeafRwRtSym(alHead(ci2)), "rt_w1d_val_to_low_u64") &&
				(xaListLen(xaAirInstArgs(alHead(ci2))) == 2) &&
				alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(alHead(ci2), 1), q))) {
				return xaBeLeafRwD0(alHead(ci2))
			} else {
				return nil
			}
		}()
		jn := xaBeLeafRwJumpTgt(ftm, x)
		jb := func() any { if alTruthy(jn) { return xaBeLeafRwBlk(ref, jn) }; return nil }()
		if (alTruthy(x) &&
			alTruthy(y) &&
			alTruthy(jn) &&
			alEqual(jn, xaBeLeafRwJumpTgt(ctm, y)) &&
			alTruthy(jb) &&
			(xaListLen(xaBeLeafRbParams(jb)) == 1) &&
			(xaListLen(xaBeLeafRwRefsTo(ref, jn)) == 2)) {
			return []any{fn, cn, jn, tt, c}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Target of `(jump J (var v))` terminator tm passing exactly v, else nil.
func xaBeLeafRwJumpTgt(tm any, v any) any {
	ta := xaAirTermArgs(tm)
	if (alTruthy(v) &&
		alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		pairp(ta) &&
		pairp(nth(2, alHead(ta))) &&
		(alTail(nth(2, alHead(ta))) == nil) &&
		alTruthy(xaBeLeafRwVarP(alHead(nth(2, alHead(ta))), v))) {
		return nth(1, alHead(ta))
	} else {
		return nil
	}
}

// True when i64 name w is `(l.val.bits q)` (the word of carrier q; vb-m congruent through h.refine) or q itself.
func xaBeLeafRwWordOfP(ref any, w any, q any) any {
	if (w == nil) {
		return nil
	} else if alEqual(w, q) {
		return true
	} else {
		i := xaBeLeafRwDop(ref, w, "l.val.bits")
		return alAnd(i, func() any { return xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), q) })
	}
}

// Apply a matched diamond `(F C J tt c)` headed by hn: J's parameter becomes the raw word `word` (operand), the head
// becomes `(jump J)`, and both arms are deleted (the dead tag test is left to the closure sweep).
func xaBeLeafRwR4Apply(ref any, hn any, m any, word any) any {
	jn := nth(2, m)
	jb := xaBeLeafRwBlk(ref, jn)
	pn := alHead(alHead(xaBeLeafRbParams(jb)))
	r1 := xaBeLeafRwPutBlk(
		ref,
		xaBeLeafRbMk(jn, nil, xaBeLeafRbInsts(jb), xaBeLeafRbTerm(jb), xaBeLeafRbAttrs(jb)),
	)
	r2 := xaBeLeafRwSetTerm(
		r1,
		hn,
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jn, nil}}, nil, nil),
	)
	r3 := xaBeLeafRwRmBlks(r2, []any{nth(0, m), nth(1, m)})
	return xaBeLeafRwLog(xaBeLeafRwSubst(r3, pn, word), []any{alSym("r4"), hn, jn})
}

// Match the exact `int` type guard on word w (`t = (l.and w 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`,
// tr a cold block holding only `(trap (sym type))` reachable only from n1's false edge, n1 reachable only from the
// head's false edge): `(head n1 tr t g0 g1)` or nil. The exemption's tag t may also feed R4 diamond heads.
func xaBeLeafRwIntGuard(ref any, w any) any {
	return xaBeLeafRwIntGuardNs(ref, alGet(ref, "order"), w)
}

func xaBeLeafRwIntGuardNs(ref any, ns any, w any) any {
	if (ns == nil) {
		return nil
	} else {
		m := xaBeLeafRwIntGuardAt(ref, alHead(ns), w)
		if alTruthy(m) {
			return m
		} else {
			return xaBeLeafRwIntGuardNs(ref, alTail(ns), w)
		}
	}
}

func xaBeLeafRwIntGuardAt(ref any, hn any, w any) any {
	h := xaBeLeafRwBlk(ref, hn)
	ta := func() any { if alEqual(xaBeLeafRwTop(h), "br") { return xaAirTermArgs(xaBeLeafRbTerm(h)) }; return nil }()
	g0 := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	gi := xaBeLeafRwDop(ref, g0, "l.eq")
	tn := func() any { if (alTruthy(gi) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(gi, 1), 0))) { return xaBeLeafRwVname(xaBeLeafRwArg(gi, 0)) }; return nil }()
	ti := xaBeLeafRwDop(ref, tn, "l.and")
	ok := func() any {
		if (alTruthy(ti) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1), 7)) &&
			alTruthy(xaBeLeafRwWordEqP(ref, xaBeLeafRwVname(xaBeLeafRwArg(ti, 0)), w))) {
			return nth(1, nth(1, ta))
		} else {
			return nil
		}
	}()
	n1 := func() any { if alTruthy(ok) { return nth(1, nth(2, ta)) }; return nil }()
	nb := func() any { if alTruthy(n1) { return xaBeLeafRwBlk(ref, n1) }; return nil }()
	nta := func() any { if (alTruthy(nb) && alEqual(xaBeLeafRwTop(nb), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(nb)) }; return nil }()
	g1 := func() any { if alTruthy(nta) { return xaBeLeafRwVname(alHead(nta)) }; return nil }()
	g1i := xaBeLeafRwDop(ref, g1, "l.eq")
	tr := func() any { if alTruthy(nta) { return nth(1, nth(2, nta)) }; return nil }()
	trb := func() any { if alTruthy(tr) { return xaBeLeafRwBlk(ref, tr) }; return nil }()
	if (alTruthy(g1i) &&
		alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(g1i, 0), tn)) &&
		alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(g1i, 1), 6)) &&
		alEqual(nth(1, nth(1, nta)), ok) &&
		(nth(2, nth(1, ta)) == nil) &&
		(nth(2, nth(1, nta)) == nil) &&
		alEqual(xaBeLeafRbInsts(nb), []any{xaBeLeafRwDinst(ref, g1)}) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, n1, hn, 2)) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, tr, n1, 2)) &&
		alTruthy(trb) &&
		alTruthy(xaBeLeafRwColdP(trb)) &&
		(xaBeLeafRbInsts(trb) == nil) &&
		alTruthy(xaBeLeafRwTypeTrapP(xaBeLeafRbTerm(trb))) &&
		(xaBeLeafRwNuses(ref, g0) == 1) &&
		(xaBeLeafRwNuses(ref, g1) == 1)) {
		return []any{hn, n1, tr, tn, g0, g1}
	} else {
		return nil
	}
}

// True when word names a and b are congruent (`l.val.bits` of the same val, or equal).
func xaBeLeafRwWordEqP(ref any, a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(a, b) {
		return true
	} else {
		ia := xaBeLeafRwDop(ref, a, "l.val.bits")
		ib := xaBeLeafRwDop(ref, b, "l.val.bits")
		return alAnd(
			ia,
			func() any {
				return alAnd(ib, func() any { return alEqual(xaBeLeafRwArg(ia, 0), xaBeLeafRwArg(ib, 0)) })
			},
		)
	}
}

// True when tm is exactly `(trap (sym type))`.
func xaBeLeafRwTypeTrapP(tm any) any {
	return (alEqual(alStr(xaAirTermOp(tm)), "trap") &&
		pairp(xaAirTermArgs(tm)) &&
		(alTail(xaAirTermArgs(tm)) == nil) &&
		alEqual(xaAirVTrapKindNorm(alHead(xaAirTermArgs(tm))), "type"))
}

// Delete, to a fixpoint, every pure instruction among names ns that became dead.
func xaBeLeafRwSweep(ref any, ns any) any {
	r := xaBeLeafRwSweepPass(ref, ns, nil)
	if alTruthy(alTail(r)) {
		return xaBeLeafRwSweep(alHead(r), ns)
	} else {
		return alHead(r)
	}
}

func xaBeLeafRwSweepPass(ref any, ns any, chg any) any {
	if (ns == nil) {
		return alCons(ref, chg)
	} else {
		i := xaBeLeafRwDinst(ref, alHead(ns))
		if (alTruthy(i) &&
			alTruthy(xaBeLeafRwPureP(i)) &&
			alTruthy(xaBeLeafRwAllDeadP(ref, xaBeX64LeafNames(xaAirInstDsts(i), nil)))) {
			return xaBeLeafRwSweepPass(xaBeLeafRwDelDef(ref, alHead(ns), alSym("r10")), alTail(ns), true)
		} else {
			return xaBeLeafRwSweepPass(ref, alTail(ns), chg)
		}
	}
}

// Every SSA name defined by an instruction in ref.
func xaBeLeafRwAllDsts(ref any) any {
	return xaBeLeafRwAllDstsNs(ref, alGet(ref, "order"), nil)
}

func xaBeLeafRwAllDstsNs(ref any, ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		return xaBeLeafRwAllDstsNs(
			ref,
			alTail(ns),
			xaBeLeafRwBlkDsts(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), acc),
		)
	}
}

// True when every incoming reference to the entry block (a self-tail backedge) passes `(var pn)` at position j.
func xaBeLeafRwEntryPassP(ref any, pn any) any {
	en := alHead(alGet(ref, "order"))
	j := xaBeLeafRwPidx(xaBeLeafRbParams(xaBeLeafRwBlk(ref, en)), pn, 0)
	return alAnd(j, func() any { return xaBeLeafRwAllArgsInP(xaBeLeafRwRefsTo(ref, en), j, []any{pn}) })
}

func xaBeLeafRwPidx(ps any, pn any, i any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(alHead(alHead(ps)), pn) {
		return i
	} else {
		return xaBeLeafRwPidx(alTail(ps), pn, alWrap((i + 1)))
	}
}

// Classify the use closure of a `raw-u64-mod` carrier set P (Section 3.4 admission rule): each q in P is read only by
// `l.val.bits` words, the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond, and edge arguments into P; each word
// only by its tag `l.and w 7` or an R4 fast-arm `l.sar w 3`; each tag only by `l.eq t 0` / `l.eq t 6`. Returns
// `(words tags)` or 'fail.
func xaBeLeafRwU64Closure(ref any, pset any, qs any, ws any, ts any) any {
	if (qs == nil) {
		return []any{ws, ts}
	} else {
		r := xaBeLeafRwU64Q(ref, pset, alHead(qs), xaBeLeafRwSites(ref, alHead(qs)), ws, ts)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafRwU64Closure(ref, pset, alTail(qs), nth(0, r), nth(1, r))
		}
	}
}

func xaBeLeafRwU64Q(ref any, pset any, q any, ss any, ws any, ts any) any {
	if (ss == nil) {
		return []any{ws, ts}
	} else {
		s := alHead(ss)
		ins := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(ins) }; return "" }()
		if alTruthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset)) {
			return xaBeLeafRwU64Q(ref, pset, q, alTail(ss), ws, ts)
		} else if (alEqual(op, "call.rt") && alEqual(xaBeLeafRwRtSym(ins), "rt_w1d_val_to_low_u64")) {
			return xaBeLeafRwU64Q(ref, pset, q, alTail(ss), ws, ts)
		} else if alEqual(op, "l.val.bits") {
			tr := xaBeLeafRwU64W(ref, xaBeLeafRwD0(ins), xaBeLeafRwSites(ref, xaBeLeafRwD0(ins)), ts)
			if alEq(tr, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafRwU64Q(ref, pset, q, alTail(ss), alCons(alCons(q, xaBeLeafRwD0(ins)), ws), tr)
			}
		} else {
			return alSym("fail")
		}
	}
}

func xaBeLeafRwU64W(ref any, w any, ss any, ts any) any {
	if (ss == nil) {
		return ts
	} else {
		ins := nth(2, alHead(ss))
		op := func() any { if alEq(nth(1, alHead(ss)), alSym("inst")) { return xaBeLeafRwOp(ins) }; return "" }()
		if (alEqual(op, "l.and") &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0), w)) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ins, 1), 7)) &&
			alTruthy(xaBeLeafRwTagUsesOkP(ref, xaBeLeafRwD0(ins)))) {
			return xaBeLeafRwU64W(ref, w, alTail(ss), alCons(xaBeLeafRwD0(ins), ts))
		} else if (alEqual(op, "l.sar") &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0), w)) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ins, 1), 3))) {
			return xaBeLeafRwU64W(ref, w, alTail(ss), ts)
		} else {
			return alSym("fail")
		}
	}
}

func xaBeLeafRwTagUsesOkP(ref any, tn any) any {
	return xaBeLeafRwTagSitesOkP(xaBeLeafRwSites(ref, tn), tn)
}

func xaBeLeafRwTagSitesOkP(ss any, tn any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		return alAnd(
			alEq(nth(1, alHead(ss)), alSym("inst")),
			func() any {
				return alAnd(
					alEqual(xaBeLeafRwOp(i), "l.eq"),
					func() any {
						return alAnd(
							xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), tn),
							func() any {
								return alOr(
									xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 0),
									func() any {
										return xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 6)
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwTagSitesOkP(alTail(ss), tn)
	} else {
		return nil
	}
}

// Heads of R4 diamonds on carrier q: blocks whose `br` condition is `(l.eq t 0)` over a tag of a word of q, except the
// entry-guard head g0name.
func xaBeLeafRwDiamondHeads(ref any, q any, ns any, g0name any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		ta := func() any { if alEqual(xaBeLeafRwTop(b), "br") { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
		c := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
		ci := xaBeLeafRwDop(ref, c, "l.eq")
		ti := func() any { if (alTruthy(ci) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1), 0))) { return xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(ci, 0)), "l.and") }; return nil }()
		hit := alAnd(
			ti,
			func() any {
				return alAnd(
					(!(alEqual(c, g0name))),
					func() any {
						return xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(ti, 0)), q)
					},
				)
			},
		)
		return xaBeLeafRwDiamondHeads(
			ref,
			q,
			alTail(ns),
			g0name,
			func() any { if alTruthy(hit) { return alCons(alHead(ns), acc) }; return acc }(),
		)
	}
}

// Collapse every R4 diamond on each carrier of qs (each re-matched on the current ref); 'fail when a head does not
// match exactly.
func xaBeLeafRwCollapseAll(ref any, qs any, g0name any) any {
	if (qs == nil) {
		return ref
	} else {
		r := xaBeLeafRwCollapseQ(
			ref,
			alHead(qs),
			xaBeLeafRwDiamondHeads(ref, alHead(qs), alGet(ref, "order"), g0name, nil),
		)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafRwCollapseAll(r, alTail(qs), g0name)
		}
	}
}

func xaBeLeafRwCollapseQ(ref any, q any, heads any) any {
	if (heads == nil) {
		return ref
	} else {
		m := xaBeLeafRwR4Match(ref, alHead(heads), q)
		if (m == nil) {
			return alSym("fail")
		} else {
			return xaBeLeafRwCollapseQ(
				xaBeLeafRwR4Apply(ref, alHead(heads), m, []any{alSym("var"), q}),
				q,
				alTail(heads),
			)
		}
	}
}

// True when no carrier of qs keeps an `l.val.bits`, `h.refine`, or `call.rt` read (empty old-val closure).
func xaBeLeafRwClosureEmptyP(ref any, qs any) any {
	if (qs == nil) {
		return true
	} else if alTruthy(xaBeLeafRwNoValReadsP(xaBeLeafRwSites(ref, alHead(qs)))) {
		return xaBeLeafRwClosureEmptyP(ref, alTail(qs))
	} else {
		return nil
	}
}

func xaBeLeafRwNoValReadsP(ss any) any {
	if (ss == nil) {
		return true
	} else if (alEq(nth(1, alHead(ss)), alSym("inst")) &&
		alTruthy(xaBeX64LeafInP(
			xaBeLeafRwOp(nth(2, alHead(ss))),
			[]any{"l.val.bits", "h.refine", "call.rt", "l.store", "l.storex", "l.load", "l.loadx"},
		))) {
		return nil
	} else {
		return xaBeLeafRwNoValReadsP(alTail(ss))
	}
}

// Retype every name of qs (block or function parameters) to ty.
func xaBeLeafRwRetypeAll(ref any, qs any, ty any) any {
	if (qs == nil) {
		return ref
	} else {
		return xaBeLeafRwRetypeAll(xaBeLeafRwRetypeParam(ref, alHead(qs), ty), alTail(qs), ty)
	}
}

// (R11) `raw-u64-mod` carrier transaction for C `u64` / `i64` / `int` parameter pn: retype the parameter and every
// pass-through parameter carrying it to `i64`, fold its exempt `int` entry guard to `jump ok`, collapse every R4
// diamond, and require the old-val use closure to be empty afterwards; 'fail otherwise (the parameter then keeps its
// tagged fallback tag).
func xaBeLeafRwR11U64(ref any, pn any) any {
	tg := alGet(alGet(ref, "tags"), pn)
	pset := func() any {
		if ((alEqual(tg, "tagged-60-unsigned") || alEqual(tg, "tagged-61-signed")) &&
			alTruthy(xaBeLeafRwEntryPassP(ref, pn))) {
			return xaBeLeafRwPassClosure(ref, []any{pn})
		} else {
			return nil
		}
	}()
	cl := func() any { if alTruthy(pset) { return xaBeLeafRwU64Closure(ref, pset, pset, nil, nil) }; return alSym("fail") }()
	g := func() any { if alEq(cl, alSym("fail")) { return nil }; return xaBeLeafRwU64Guard(ref, pn, nth(0, cl)) }()
	if (alEq(cl, alSym("fail")) || alEq(g, alSym("fail"))) {
		return alSym("fail")
	} else {
		r1 := func() any { if (g == nil) { return ref }; return xaBeLeafRwGuardFoldKeep(ref, g) }()
		r2 := xaBeLeafRwCollapseAll(
			r1,
			pset,
			func() any { if alTruthy(g) { return nth(4, g) }; return nil }(),
		)
		r3 := func() any {
			if alEq(r2, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafRwSweep(
					r2,
					xaAppendFast(
						xaBeLeafRwTagEqs(ref, nth(1, cl), nil),
						xaAppendFast(nth(1, cl), xaBeLeafRwCdrs(nth(0, cl), nil)),
					),
				)
			}
		}()
		r4 := func() any { if alEq(r3, alSym("fail")) { return alSym("fail") }; return xaBeLeafRwRetypeAll(r3, pset, "i64") }()
		if (alEq(r4, alSym("fail")) || (!(alTruthy(xaBeLeafRwClosureEmptyP(r4, pset))))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(
				xaBeLeafRwLog(
					alPut(r4, "tags", alPut(alGet(r4, "tags"), pn, "raw-u64-mod")),
					[]any{alSym("r11"), pn, "raw-u64-mod"},
				),
			)
		}
	}
}

func xaBeLeafRwCdrs(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeLeafRwCdrs(alTail(xs), alCons(alTail(alHead(xs)), acc))
	}
}

// Destinations of the `(l.eq t k)` tests of tags ts (the transaction's own head/guard compares).
func xaBeLeafRwTagEqs(ref any, ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xaBeLeafRwTagEqs(
			ref,
			alTail(ts),
			xaAppendFast(xaBeLeafRwSiteDsts(xaBeLeafRwSites(ref, alHead(ts))), acc),
		)
	}
}

func xaBeLeafRwSiteDsts(ss any) any {
	return xaBeLeafRwSiteDstsAcc(ss, nil)
}

func xaBeLeafRwSiteDstsAcc(ss any, acc any) any {
	if (ss == nil) {
		return reverse(acc)
	} else if alEq(nth(1, alHead(ss)), alSym("inst")) {
		return xaBeLeafRwSiteDstsAcc(alTail(ss), alCons(xaBeLeafRwD0(nth(2, alHead(ss))), acc))
	} else {
		return xaBeLeafRwSiteDstsAcc(alTail(ss), acc)
	}
}

// The exempt `int` entry guard of parameter pn among its words (at most one; nil when absent; 'fail when a word's
// tag test is a guard of any other shape, e.g. a narrow `(a i64)` tag-0-only guard).
func xaBeLeafRwU64Guard(ref any, pn any, ws any) any {
	return xaBeLeafRwU64GuardWs(ref, pn, ws, nil)
}

func xaBeLeafRwU64GuardWs(ref any, pn any, ws any, found any) any {
	if (ws == nil) {
		return found
	} else {
		g := func() any { if alEqual(alHead(alHead(ws)), pn) { return xaBeLeafRwIntGuard(ref, alTail(alHead(ws))) }; return nil }()
		if (alTruthy(g) && alTruthy(found) && (!(alEqual(nth(0, g), nth(0, found))))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwU64GuardWs(
				ref,
				pn,
				alTail(ws),
				func() any { if alTruthy(g) { return g }; return found }(),
			)
		}
	}
}

// Fold an exempt guard (idempotent if already folded) but keep its tag value when an R4 diamond head still reads it.
func xaBeLeafRwGuardFoldKeep(ref any, g any) any {
	h := xaBeLeafRwBlk(ref, nth(0, g))
	if ((h == nil) || (!(alEqual(xaBeLeafRwTop(h), "br")))) {
		return ref
	} else {
		ok := nth(1, xaAirTermArgs(xaBeLeafRbTerm(h)))
		r1 := xaBeLeafRwSetTerm(ref, nth(0, g), xaAirMkTerm("jump", []any{ok}, nil, nil))
		return xaBeLeafRwLog(
			xaBeLeafRwSweep(xaBeLeafRwPrune(r1), []any{nth(4, g), nth(3, g)}),
			[]any{alSym("guard"), nth(0, g)},
		)
	}
}

// Classify the `raw-bool` closure of carrier set P: each q read only by truthiness words (`l.val.bits` whose only
// reads are `(l.eq w 7)` / `(l.ne w 7)`), edge arguments into P, and `ret`. Returns the word names or 'fail.
func xaBeLeafRwBoolClosure(ref any, pset any, qs any, acc any) any {
	if (qs == nil) {
		return acc
	} else {
		r := xaBeLeafRwBoolQ(ref, pset, alHead(qs), xaBeLeafRwSites(ref, alHead(qs)), acc)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafRwBoolClosure(ref, pset, alTail(qs), r)
		}
	}
}

func xaBeLeafRwBoolQ(ref any, pset any, q any, ss any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		s := alHead(ss)
		ins := nth(2, s)
		if alTruthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset)) {
			return xaBeLeafRwBoolQ(ref, pset, q, alTail(ss), acc)
		} else if (alEq(nth(1, s), alSym("term")) && alEqual(alStr(xaAirTermOp(ins)), "ret")) {
			return xaBeLeafRwBoolQ(ref, pset, q, alTail(ss), acc)
		} else if (alEq(nth(1, s), alSym("inst")) &&
			alEqual(xaBeLeafRwOp(ins), "l.val.bits") &&
			alTruthy(xaBeLeafRwTruthySitesP(xaBeLeafRwSites(ref, xaBeLeafRwD0(ins)), xaBeLeafRwD0(ins)))) {
			return xaBeLeafRwBoolQ(ref, pset, q, alTail(ss), alCons(alCons(q, xaBeLeafRwD0(ins)), acc))
		} else {
			return alSym("fail")
		}
	}
}

func xaBeLeafRwTruthySitesP(ss any, w any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		return alAnd(
			alEq(nth(1, alHead(ss)), alSym("inst")),
			func() any {
				return alAnd(
					(alEqual(xaBeLeafRwOp(i), "l.eq") || alEqual(xaBeLeafRwOp(i), "l.ne")),
					func() any {
						return alAnd(
							xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), w),
							func() any {
								return xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 7)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwTruthySitesP(alTail(ss), w)
	} else {
		return nil
	}
}

// Rewrite every truthiness test `(l.eq|l.ne (l.val.bits v) 7)` of the words ws to `(l.eq|l.ne vb 0)` and delete the
// words (R7 consumers).
func xaBeLeafRwTruthyRewrite(ref any, ws any) any {
	if (ws == nil) {
		return ref
	} else {
		q := alHead(alHead(ws))
		w := alTail(alHead(ws))
		r1 := xaBeLeafRwTruthySites(ref, xaBeLeafRwSites(ref, w), q)
		return xaBeLeafRwTruthyRewrite(xaBeLeafRwDelDef(r1, w, alSym("r7")), alTail(ws))
	}
}

func xaBeLeafRwTruthySites(ref any, ss any, q any) any {
	if (ss == nil) {
		return ref
	} else {
		i := nth(2, alHead(ss))
		ni := xaAirMkInst(
			xaAirInstDsts(i),
			xaAirInstOp(i),
			[]any{[]any{alSym("var"), q}, []any{alSym("imm-i"), 0}},
			xaAirInstFacts(i),
			xaAirInstSrc(i),
			xaAirInstAttrs(i),
		)
		return xaBeLeafRwTruthySites(xaBeLeafRwReplInst(ref, nth(0, alHead(ss)), i, ni), alTail(ss), q)
	}
}

// (R11) `raw-bool` carrier transaction for C `bool` parameter pn: the closure is exactly the R7 consumers
// (truthiness tests, pass-through parameters, `ret`), rewritten in the same transaction; the carrier becomes `i64`
// (sort `val-bool`).
func xaBeLeafRwR11Bool(ref any, pn any) any {
	tg := alGet(alGet(ref, "tags"), pn)
	pset := func() any { if (alEqual(tg, "val-bool-pending") && alTruthy(xaBeLeafRwEntryPassP(ref, pn))) { return xaBeLeafRwPassClosure(ref, []any{pn}) }; return nil }()
	ws := func() any { if alTruthy(pset) { return xaBeLeafRwBoolClosure(ref, pset, pset, nil) }; return alSym("fail") }()
	if alEq(ws, alSym("fail")) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwRetypeAll(xaBeLeafRwTruthyRewrite(ref, ws), pset, "i64")
		if (!(alTruthy(xaBeLeafRwClosureEmptyP(r1, pset)))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(
				xaBeLeafRwLog(
					alPut(alPut(r1, "tags", alPut(alGet(r1, "tags"), pn, "raw-bool")), "vb", xaBeLeafRwSetAdd(alGet(r1, "vb"), pset)),
					[]any{alSym("r11"), pn, "raw-bool"},
				),
			)
		}
	}
}

// Canonical operand for a `val-bool` word w = `(l.val.bits v)` when v is in pset or a `t`/`nil` constant, else nil.
func xaBeLeafRwBoolWordCanon(ref any, pset any, o any) any {
	wn := xaBeLeafRwVname(o)
	wi := func() any { if alTruthy(wn) { return xaBeLeafRwDop(ref, wn, "l.val.bits") }; return nil }()
	vn := func() any { if alTruthy(wi) { return xaBeLeafRwVname(xaBeLeafRwArg(wi, 0)) }; return nil }()
	if (vn == nil) {
		return nil
	} else if alTruthy(member(vn, pset)) {
		return []any{alSym("var"), vn}
	} else {
		return xaBeLeafRwBoolConst(ref, vn)
	}
}

// True when every read of `l.val.bits` word w is a truthiness test `(l.eq|l.ne w 7)` (either order) OR a boolean
// equality `(l.eq|l.ne w w2)` where w2 is also `(l.val.bits v2)` of a `val-bool` in pset or `h.const t`/`nil`.
func xaBeLeafRwBoolWordOkP(ref any, pset any, ss any, w any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		op := func() any { if alEq(nth(1, alHead(ss)), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		a0 := func() any { if pairp(xaAirInstArgs(i)) { return xaBeLeafRwArg(i, 0) }; return nil }()
		a1 := func() any { if (pairp(xaAirInstArgs(i)) && pairp(alTail(xaAirInstArgs(i)))) { return xaBeLeafRwArg(i, 1) }; return nil }()
		return alAnd(
			(alEqual(op, "l.eq") || alEqual(op, "l.ne")),
			func() any {
				return alOr(
					alAnd(
						xaBeLeafRwVarP(a0, w),
						func() any {
							return alOr(
								xaBeLeafRwImmP(a1, 7),
								func() any {
									return (!(xaBeLeafRwBoolWordCanon(ref, pset, a1) == nil))
								},
							)
						},
					),
					func() any {
						return alAnd(
							xaBeLeafRwVarP(a1, w),
							func() any {
								return alOr(
									xaBeLeafRwImmP(a0, 7),
									func() any {
										return (!(xaBeLeafRwBoolWordCanon(ref, pset, a0) == nil))
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwBoolWordOkP(ref, pset, alTail(ss), w)
	} else {
		return nil
	}
}

// Rewrite every truthiness or bool-eq read of words ws (`(q . w)`) to canonical `{0, 1}` comparisons and delete the
// words (R7 consumers).
func xaBeLeafRwBoolWordsRw(ref any, pset any, ws any) any {
	if (ws == nil) {
		return ref
	} else {
		q := alHead(alHead(ws))
		w := alTail(alHead(ws))
		r1 := xaBeLeafRwBoolWordSites(ref, pset, xaBeLeafRwSites(ref, w), q, w)
		return xaBeLeafRwBoolWordsRw(xaBeLeafRwDelDef(r1, w, alSym("r7")), pset, alTail(ws))
	}
}

func xaBeLeafRwBoolWordSites(ref any, pset any, ss any, q any, w any) any {
	if (ss == nil) {
		return ref
	} else {
		i := nth(2, alHead(ss))
		a0 := xaBeLeafRwArg(i, 0)
		a1 := xaBeLeafRwArg(i, 1)
		na0 := xaBeLeafRwBoolOpRw(ref, pset, a0, q, w)
		na1 := xaBeLeafRwBoolOpRw(ref, pset, a1, q, w)
		ni := xaAirMkInst(
			xaAirInstDsts(i),
			xaAirInstOp(i),
			[]any{na0, na1},
			xaAirInstFacts(i),
			xaAirInstSrc(i),
			xaAirInstAttrs(i),
		)
		return xaBeLeafRwBoolWordSites(
			xaBeLeafRwReplInst(ref, nth(0, alHead(ss)), i, ni),
			pset,
			alTail(ss),
			q,
			w,
		)
	}
}

func xaBeLeafRwBoolOpRw(ref any, pset any, o any, q any, w any) any {
	if alTruthy(xaBeLeafRwVarP(o, w)) {
		return []any{alSym("var"), q}
	} else if alTruthy(xaBeLeafRwImmP(o, 7)) {
		return []any{alSym("imm-i"), 0}
	} else if alTruthy(func() any {
		c := xaBeLeafRwBoolWordCanon(ref, pset, o)
		return alAnd(c, func() any { return alEq(alHead(c), alSym("imm-i")) })
	}()) {
		return xaBeLeafRwBoolWordCanon(ref, pset, o)
	} else {
		return o
	}
}

// Classify the extended `raw-bool` closure of carrier set P (admitting truthiness and bool-eq among P / t / nil).
func xaBeLeafRwBoolClosureExt(ref any, pset any, qs any, acc any) any {
	if (qs == nil) {
		return acc
	} else {
		r := xaBeLeafRwBoolQExt(ref, pset, alHead(qs), xaBeLeafRwSites(ref, alHead(qs)), acc)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafRwBoolClosureExt(ref, pset, alTail(qs), r)
		}
	}
}

func xaBeLeafRwBoolQExt(ref any, pset any, q any, ss any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		s := alHead(ss)
		ins := nth(2, s)
		if alTruthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset)) {
			return xaBeLeafRwBoolQExt(ref, pset, q, alTail(ss), acc)
		} else if (alEq(nth(1, s), alSym("term")) && alEqual(alStr(xaAirTermOp(ins)), "ret")) {
			return xaBeLeafRwBoolQExt(ref, pset, q, alTail(ss), acc)
		} else if (alEq(nth(1, s), alSym("inst")) &&
			alEqual(xaBeLeafRwOp(ins), "l.val.bits") &&
			alTruthy(xaBeLeafRwBoolWordOkP(ref, pset, xaBeLeafRwSites(ref, xaBeLeafRwD0(ins)), xaBeLeafRwD0(ins)))) {
			return xaBeLeafRwBoolQExt(ref, pset, q, alTail(ss), alCons(alCons(q, xaBeLeafRwD0(ins)), acc))
		} else {
			return alSym("fail")
		}
	}
}

// Pending `bool` parameters of ref.
func xaBeLeafRwPendingBool(ref any, ps any) any {
	return xaBeLeafRwPendingBoolAcc(ref, ps, nil)
}

func xaBeLeafRwPendingBoolAcc(ref any, ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if alEqual(alGet(alGet(ref, "tags"), alHead(alHead(ps))), "val-bool-pending") {
		return xaBeLeafRwPendingBoolAcc(ref, alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafRwPendingBoolAcc(ref, alTail(ps), acc)
	}
}

func xaBeLeafRwAllEntryPassP(ref any, ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaBeLeafRwEntryPassP(ref, alHead(ps))) {
		return xaBeLeafRwAllEntryPassP(ref, alTail(ps))
	} else {
		return nil
	}
}

// (R11, joint `raw-bool` batch) over all pending `bool` parameters (needed when two bool parameters are compared with
// `(eq a b)`): rewrites truthiness and bool-eq comparisons atomically and retypes all carriers to `i64`.
func xaBeLeafRwR11BoolJoint(ref any) any {
	bpend := xaBeLeafRwPendingBool(ref, alGet(ref, "params"))
	pset := func() any { if (pairp(bpend) && alTruthy(xaBeLeafRwAllEntryPassP(ref, bpend))) { return xaBeLeafRwPassClosure(ref, bpend) }; return nil }()
	ws := func() any { if alTruthy(pset) { return xaBeLeafRwBoolClosureExt(ref, pset, pset, nil) }; return alSym("fail") }()
	if alEq(ws, alSym("fail")) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwRetypeAll(xaBeLeafRwBoolWordsRw(ref, pset, ws), pset, "i64")
		if (!(alTruthy(xaBeLeafRwClosureEmptyP(r1, pset)))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(
				xaBeLeafRwLog(
					alPut(alPut(r1, "tags", xaBeLeafRwTagAll(alGet(r1, "tags"), bpend, "raw-bool")), "vb", xaBeLeafRwSetAdd(alGet(r1, "vb"), pset)),
					[]any{alSym("r11"), bpend, "raw-bool"},
				),
			)
		}
	}
}

func xaBeLeafRwSetAdd(m any, xs any) any {
	if (xs == nil) {
		if (m == nil) {
			return map[any]any{}
		} else {
			return m
		}
	} else {
		return xaBeLeafRwSetAdd(
			alPut(func() any { if (m == nil) { return map[any]any{} }; return m }(), alHead(xs), true),
			alTail(xs),
		)
	}
}

// f64-typed operand check: an `f64` SSA value of ref.
func xaBeLeafRwF64VarP(ref any, o any) any {
	n := xaBeLeafRwVname(o)
	return alAnd(
		n,
		func() any {
			return func() any {
				d := xaBeLeafRwDef(ref, n)
				if (d == nil) {
					return nil
				} else if alEq(alTail(d), alSym("param")) {
					return alEqual(alStr(xaAirVParamType(xaBeLeafRwFindParam(xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(d))), n))), "f64")
				} else {
					return alEqual(xaBeLeafRwDty(alTail(d)), "f64")
				}
			}()
		},
	)
}

func xaBeLeafRwFindParam(ps any, n any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(alHead(alHead(ps)), n) {
		return alHead(ps)
	} else {
		return xaBeLeafRwFindParam(alTail(ps), n)
	}
}

// Fresh non-escaping `f64` boxes of ref: `(b payload footprint-insts blk)` for the inline triple
// `p = l.alloc 16 4312; l.store f64 p 8 r; b = l.tag p 5` (one block, this order, p read only by the store and tag) or
// `b = call.rt rt_f64_box r`.
func xaBeLeafRwBoxes(ref any) any {
	return xaBeLeafRwBoxesNs(ref, alGet(ref, "order"), nil)
}

func xaBeLeafRwBoxesNs(ref any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafRwBoxesNs(
			ref,
			alTail(ns),
			xaBeLeafRwBoxesIs(ref, alHead(ns), xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), acc),
		)
	}
}

func xaBeLeafRwBoxesIs(ref any, bn any, is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		i := alHead(is)
		op := xaBeLeafRwOp(i)
		if (alEqual(xaBeLeafRwRtSym(i), "rt_f64_box") &&
			(xaListLen(xaAirInstArgs(i)) == 2) &&
			alTruthy(xaBeLeafRwF64VarP(ref, xaBeLeafRwArg(i, 1)))) {
			return xaBeLeafRwBoxesIs(
				ref,
				bn,
				alTail(is),
				alCons([]any{xaBeLeafRwD0(i), xaBeLeafRwArg(i, 1), []any{i}, bn}, acc),
			)
		} else if (alEqual(op, "l.alloc") &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 0), 16)) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 4312))) {
			m := xaBeLeafRwBoxTail(ref, xaBeLeafRwD0(i), alTail(is), nil)
			return xaBeLeafRwBoxesIs(
				ref,
				bn,
				alTail(is),
				func() any { if alTruthy(m) { return alCons([]any{nth(0, m), nth(1, m), alCons(i, nth(2, m)), bn}, acc) }; return acc }(),
			)
		} else {
			return xaBeLeafRwBoxesIs(ref, bn, alTail(is), acc)
		}
	}
}

func xaBeLeafRwBoxTail(ref any, p any, is any, st any) any {
	if (is == nil) {
		return nil
	} else if ((st == nil) &&
		alEqual(xaBeLeafRwOp(alHead(is)), "l.store") &&
		(xaListLen(xaAirInstArgs(alHead(is))) == 4) &&
		alTruthy(xaBeLeafOpTyP(xaBeLeafRwArg(alHead(is), 0), "f64")) &&
		alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(alHead(is), 1), p)) &&
		alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(alHead(is), 2), 8)) &&
		alTruthy(xaBeLeafRwF64VarP(ref, xaBeLeafRwArg(alHead(is), 3)))) {
		return xaBeLeafRwBoxTail(ref, p, alTail(is), alHead(is))
	} else if (alTruthy(st) &&
		alEqual(xaBeLeafRwOp(alHead(is)), "l.tag") &&
		alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(alHead(is), 0), p)) &&
		alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(alHead(is), 1), 5)) &&
		(xaBeLeafRwNuses(ref, p) == 2)) {
		return []any{xaBeLeafRwD0(alHead(is)), xaBeLeafRwArg(st, 3), []any{st, alHead(is)}}
	} else {
		return xaBeLeafRwBoxTail(ref, p, alTail(is), st)
	}
}

// Admitted map name -> payload operand: raw-f64 parameters (payload themselves) and boxes (their `f64` payload),
// then promoted `f64` selects and block parameters to a fixpoint.
func xaBeLeafRwF64Admit(ref any, fpend any, boxes any) any {
	return xaBeLeafRwF64Promote(
		ref,
		xaBeLeafRwF64AdmitBoxes(boxes, xaBeLeafRwF64AdmitPs(fpend, map[any]any{})),
	)
}

func xaBeLeafRwF64AdmitPs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeLeafRwF64AdmitPs(alTail(ps), alPut(m, alHead(ps), []any{alSym("var"), alHead(ps)}))
	}
}

func xaBeLeafRwF64AdmitBoxes(bs any, m any) any {
	if (bs == nil) {
		return m
	} else {
		return xaBeLeafRwF64AdmitBoxes(alTail(bs), alPut(m, nth(0, alHead(bs)), nth(1, alHead(bs))))
	}
}

func xaBeLeafRwF64Promote(ref any, adm any) any {
	adm1 := xaBeLeafRwF64PromoteNs(ref, alGet(ref, "order"), adm)
	if (alLen(adm1) == alLen(adm)) {
		return adm
	} else {
		return xaBeLeafRwF64Promote(ref, adm1)
	}
}

func xaBeLeafRwF64PromoteNs(ref any, ns any, adm any) any {
	if (ns == nil) {
		return adm
	} else {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		adm1 := xaBeLeafRwF64PromoteIs(xaBeLeafRbInsts(b), adm)
		a2 := func() any { if alEqual(alHead(ns), alHead(alGet(ref, "order"))) { return adm1 }; return xaBeLeafRwF64PromotePs(xaBeLeafRbParams(b), 0, xaBeLeafRwRefsTo(ref, alHead(ns)), adm1) }()
		return xaBeLeafRwF64PromoteNs(ref, alTail(ns), a2)
	}
}

func xaBeLeafRwF64PromoteIs(is any, adm any) any {
	if (is == nil) {
		return adm
	} else if (alEqual(xaBeLeafRwOp(alHead(is)), "l.select") &&
		alEqual(xaBeLeafRwDty(alHead(is)), "val") &&
		(!(alHas(adm, xaBeLeafRwD0(alHead(is))))) &&
		alTruthy(xaBeLeafRwVname(xaBeLeafRwArg(alHead(is), 1))) &&
		alHas(adm, xaBeLeafRwVname(xaBeLeafRwArg(alHead(is), 1))) &&
		alTruthy(xaBeLeafRwVname(xaBeLeafRwArg(alHead(is), 2))) &&
		alHas(adm, xaBeLeafRwVname(xaBeLeafRwArg(alHead(is), 2)))) {
		return xaBeLeafRwF64PromoteIs(
			alTail(is),
			alPut(adm, xaBeLeafRwD0(alHead(is)), []any{alSym("var"), xaBeLeafRwD0(alHead(is))}),
		)
	} else {
		return xaBeLeafRwF64PromoteIs(alTail(is), adm)
	}
}

func xaBeLeafRwF64PromotePs(ps any, j any, rs any, adm any) any {
	if (ps == nil) {
		return adm
	} else if (pairp(rs) &&
		alEqual(alStr(xaAirVParamType(alHead(ps))), "val") &&
		(!(alHas(adm, alHead(alHead(ps))))) &&
		alTruthy(xaBeLeafRwAllArgsInP(rs, j, mapKeys(adm)))) {
		return xaBeLeafRwF64PromotePs(
			alTail(ps),
			alWrap((j + 1)),
			rs,
			alPut(adm, alHead(alHead(ps)), []any{alSym("var"), alHead(alHead(ps))}),
		)
	} else {
		return xaBeLeafRwF64PromotePs(alTail(ps), alWrap((j + 1)), rs, adm)
	}
}

// Provenance-true check b1s of admitted values: `(l.eq (l.and (l.val.bits a) 7) 5)` (tag 5) and
// `(l.eq (l.and (l.load i64 a|alias -5) 248) 216)` (header 4312 subtag), proved by provenance, never by an interval.
func xaBeLeafRwF64Trues(ref any, adm any, ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		return xaBeLeafRwF64Trues(
			ref,
			adm,
			alTail(ns),
			xaBeLeafRwF64TruesIs(ref, adm, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), acc),
		)
	}
}

func xaBeLeafRwF64TruesIs(ref any, adm any, is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		return xaBeLeafRwF64TruesIs(
			ref,
			adm,
			alTail(is),
			func() any { if alTruthy(xaBeLeafRwF64TrueP(ref, adm, alHead(is))) { return alCons(xaBeLeafRwD0(alHead(is)), acc) }; return acc }(),
		)
	}
}

func xaBeLeafRwF64TrueP(ref any, adm any, i any) any {
	return alAnd(
		alEqual(xaBeLeafRwOp(i), "l.eq"),
		func() any {
			return func() any {
				t1 := xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 0)), "l.and")
				return alAnd(
					t1,
					func() any {
						return func() any {
							if (alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 5)) &&
								alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(t1, 1), 7))) {
								w := xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(t1, 0)), "l.val.bits")
								return alAnd(w, func() any { return xaBeLeafRwF64BaseP(ref, adm, xaBeLeafRwArg(w, 0)) })
							} else if (alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 216)) &&
								alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(t1, 1), 248))) {
								h := xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(t1, 0)), "l.load")
								return alAnd(h, func() any { return xaBeLeafRwHdrLoadP(ref, adm, h) })
							} else {
								return nil
							}
						}()
					},
				)
			}()
		},
	)
}

// Admitted base: an admitted value or an `h.refine` alias `(h.refine a (fact (tag 5)))` of one.
func xaBeLeafRwF64BaseP(ref any, adm any, o any) any {
	n := xaBeLeafRwVname(o)
	if (n == nil) {
		return nil
	} else if alHas(adm, n) {
		return true
	} else {
		r := xaBeLeafRwDop(ref, n, "h.refine")
		return alAnd(r, func() any { return alHas(adm, xaBeLeafRwVname(xaBeLeafRwArg(r, 0))) })
	}
}

func xaBeLeafRwHdrLoadP(ref any, adm any, h any) any {
	return alAnd(
		xaBeLeafOpTyP(xaBeLeafRwArg(h, 0), "i64"),
		func() any {
			return alAnd(
				xaBeLeafRwImmP(xaBeLeafRwArg(h, 2), -5),
				func() any {
					return alAnd(
						(xaListLen(xaAirInstArgs(h)) == 3),
						func() any {
							return xaBeLeafRwF64BaseP(ref, adm, xaBeLeafRwArg(h, 1))
						},
					)
				},
			)
		},
	)
}

func xaBeLeafRwPayLoadP(ref any, adm any, h any) any {
	return alAnd(
		alEqual(xaBeLeafRwOp(h), "l.load"),
		func() any {
			return alAnd(
				xaBeLeafOpTyP(xaBeLeafRwArg(h, 0), "f64"),
				func() any {
					return alAnd(
						xaBeLeafRwImmP(xaBeLeafRwArg(h, 2), 3),
						func() any {
							return alAnd(
								(xaListLen(xaAirInstArgs(h)) == 3),
								func() any {
									return xaBeLeafRwF64BaseP(ref, adm, xaBeLeafRwArg(h, 1))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Fold every `br` whose condition is in the provenance-true set T to its true edge, propagate constant-`b1` block
// parameters (every remaining incoming argument true), and prune the false-edge blocks, to a fixpoint.
func xaBeLeafRwFoldTrues(ref any, trues any, fuel any) any {
	r1 := xaBeLeafRwPrune(xaBeLeafRwFoldTruesNs(ref, alGet(ref, "order"), trues))
	trues1 := xaBeLeafRwTrueParams(r1, alTail(alGet(r1, "order")), trues)
	if ((fuel <= 0) || (xaListLen(trues1) == xaListLen(trues))) {
		return r1
	} else {
		return xaBeLeafRwFoldTrues(r1, trues1, alWrap((fuel - 1)))
	}
}

func xaBeLeafRwFoldTruesNs(ref any, ns any, trues any) any {
	if (ns == nil) {
		return ref
	} else {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		ta := func() any { if alEqual(xaBeLeafRwTop(b), "br") { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
		c := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
		return xaBeLeafRwFoldTruesNs(
			func() any {
				if (alTruthy(c) && alTruthy(member(c, trues))) {
					return xaBeLeafRwLog(
						xaBeLeafRwSetTerm(ref, alHead(ns), xaAirMkTerm("jump", []any{nth(1, ta)}, nil, nil)),
						[]any{alSym("r11f"), alHead(ns)},
					)
				} else {
					return ref
				}
			}(),
			alTail(ns),
			trues,
		)
	}
}

func xaBeLeafRwTrueParams(ref any, ns any, trues any) any {
	if (ns == nil) {
		return trues
	} else {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		rs := xaBeLeafRwRefsTo(ref, alHead(ns))
		return xaBeLeafRwTrueParams(ref, alTail(ns), xaBeLeafRwTruePs(xaBeLeafRbParams(b), 0, rs, trues))
	}
}

func xaBeLeafRwTruePs(ps any, j any, rs any, trues any) any {
	if (ps == nil) {
		return trues
	} else if (pairp(rs) &&
		alEqual(alStr(xaAirVParamType(alHead(ps))), "b1") &&
		(!(alTruthy(member(alHead(alHead(ps)), trues)))) &&
		alTruthy(xaBeLeafRwAllArgsInP(rs, j, trues))) {
		return xaBeLeafRwTruePs(alTail(ps), alWrap((j + 1)), rs, alCons(alHead(alHead(ps)), trues))
	} else {
		return xaBeLeafRwTruePs(alTail(ps), alWrap((j + 1)), rs, trues)
	}
}

// Classify every remaining read of admitted value a (after the provenance folds): `ret` of a C `-> f64` export, a
// value operand of an admitted select, an edge argument into an admitted parameter, or an unbox read (tag check word,
// `h.refine` alias, header load, payload load). Returns the list of unbox-read instructions or 'fail.
func xaBeLeafRwF64Sites(ref any, adm any, trues any, a any, ss any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		s := alHead(ss)
		i := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		if alTruthy(xaBeLeafRwEdgeSiteP(ref, s, a, mapKeys(adm))) {
			return xaBeLeafRwF64Sites(ref, adm, trues, a, alTail(ss), acc)
		} else if (alEq(nth(1, s), alSym("term")) &&
			alEqual(alStr(xaAirTermOp(i)), "ret") &&
			alEqual(alGet(ref, "cret"), "f64")) {
			return xaBeLeafRwF64Sites(ref, adm, trues, a, alTail(ss), acc)
		} else if (alEqual(op, "l.select") &&
			alHas(adm, xaBeLeafRwD0(i)) &&
			(!(alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), a))))) {
			return xaBeLeafRwF64Sites(ref, adm, trues, a, alTail(ss), acc)
		} else if (alEqual(op, "l.val.bits") && alTruthy(xaBeLeafRwTagwordOkP(ref, trues, xaBeLeafRwD0(i)))) {
			return xaBeLeafRwF64Sites(ref, adm, trues, a, alTail(ss), alCons(i, acc))
		} else if (alEqual(op, "h.refine") && alTruthy(xaBeLeafRwRefineOkP(ref, adm, trues, xaBeLeafRwD0(i)))) {
			return xaBeLeafRwF64Sites(ref, adm, trues, a, alTail(ss), alCons(i, acc))
		} else if (alEqual(op, "l.load") &&
			alTruthy(xaBeLeafRwHdrLoadP(ref, adm, i)) &&
			alTruthy(xaBeLeafRwHdrUsesOkP(ref, trues, xaBeLeafRwD0(i)))) {
			return xaBeLeafRwF64Sites(ref, adm, trues, a, alTail(ss), alCons(i, acc))
		} else if (alEqual(op, "l.load") && alTruthy(xaBeLeafRwPayLoadP(ref, adm, i))) {
			return xaBeLeafRwF64Sites(ref, adm, trues, a, alTail(ss), alCons(i, acc))
		} else {
			return alSym("fail")
		}
	}
}

// A tag-check word: read only by `(l.and w 7)` tags read only by provenance-true `(l.eq t 5)` checks.
func xaBeLeafRwTagwordOkP(ref any, trues any, w any) any {
	return xaBeLeafRwChainOkP(ref, trues, xaBeLeafRwSites(ref, w), w, 7)
}

// A header word: read only by `(l.and h 248)` read only by provenance-true `(l.eq m 216)` checks.
func xaBeLeafRwHdrUsesOkP(ref any, trues any, h any) any {
	return xaBeLeafRwChainOkP(ref, trues, xaBeLeafRwSites(ref, h), h, 248)
}

func xaBeLeafRwChainOkP(ref any, trues any, ss any, w any, mask any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		return alAnd(
			alEq(nth(1, alHead(ss)), alSym("inst")),
			func() any {
				return alAnd(
					alEqual(xaBeLeafRwOp(i), "l.and"),
					func() any {
						return alAnd(
							xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), w),
							func() any {
								return alAnd(
									xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), mask),
									func() any {
										return xaBeLeafRwTrueUsesOkP(ref, trues, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwChainOkP(ref, trues, alTail(ss), w, mask)
	} else {
		return nil
	}
}

func xaBeLeafRwTrueUsesOkP(ref any, trues any, ss any) any {
	if (ss == nil) {
		return true
	} else if (alEq(nth(1, alHead(ss)), alSym("inst")) &&
		alTruthy(member(xaBeLeafRwD0(nth(2, alHead(ss))), trues)) &&
		alTruthy(xaBeLeafRwTrueEdgeUsesOkP(ref, trues, xaBeLeafRwD0(nth(2, alHead(ss)))))) {
		return xaBeLeafRwTrueUsesOkP(ref, trues, alTail(ss))
	} else {
		return nil
	}
}

func xaBeLeafRwTrueEdgeUsesOkP(ref any, trues any, c any) any {
	return xaBeLeafRwTrueEdgeSitesP(ref, trues, xaBeLeafRwSites(ref, c), c)
}

func xaBeLeafRwTrueEdgeSitesP(ref any, trues any, ss any, c any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(xaBeLeafRwEdgeSiteP(ref, alHead(ss), c, trues)) {
		return xaBeLeafRwTrueEdgeSitesP(ref, trues, alTail(ss), c)
	} else {
		return nil
	}
}

// An `h.refine` alias read only by header and payload loads.
func xaBeLeafRwRefineOkP(ref any, adm any, trues any, r any) any {
	return xaBeLeafRwRefineSitesP(ref, adm, trues, xaBeLeafRwSites(ref, r))
}

func xaBeLeafRwRefineSitesP(ref any, adm any, trues any, ss any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		return alAnd(
			alEq(nth(1, alHead(ss)), alSym("inst")),
			func() any {
				return alOr(
					alAnd(
						xaBeLeafRwHdrLoadP(ref, adm, i),
						func() any {
							return alAnd(
								alEqual(xaBeLeafRwOp(i), "l.load"),
								func() any {
									return xaBeLeafRwHdrUsesOkP(ref, trues, xaBeLeafRwD0(i))
								},
							)
						},
					),
					func() any {
						return xaBeLeafRwPayLoadP(ref, adm, i)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwRefineSitesP(ref, adm, trues, alTail(ss))
	} else {
		return nil
	}
}

// Classify the reads of every admitted name; returns all unbox-read instructions or 'fail.
func xaBeLeafRwF64Classify(ref any, adm any, trues any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		r := xaBeLeafRwF64Sites(ref, adm, trues, alHead(ks), xaBeLeafRwSites(ref, alHead(ks)), acc)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafRwF64Classify(ref, adm, trues, alTail(ks), r)
		}
	}
}

// Payload operand of the admitted base of a payload/header load (through an `h.refine` alias).
func xaBeLeafRwF64Payload(ref any, adm any, o any) any {
	n := xaBeLeafRwVname(o)
	if alHas(adm, n) {
		return alGet(adm, n)
	} else {
		return alGet(adm, xaBeLeafRwVname(xaBeLeafRwArg(xaBeLeafRwDop(ref, n, "h.refine"), 0)))
	}
}

// Apply the transaction footprint: payload loads replaced by their payload, constant-`b1` parameters pruned on every
// incoming reference, the dead check chains, aliases and header loads deleted, boxes deleted and replaced by their
// payload, and admitted selects / parameters retyped to `f64`.
func xaBeLeafRwF64Apply(ref any, adm any, trues any, boxes any, rule any) any {
	r1 := xaBeLeafRwF64Payloads(ref, adm, alGet(ref, "order"))
	r2 := xaBeLeafRwPruneTrueParams(r1, trues, alTail(alGet(r1, "order")))
	r3 := xaBeLeafRwF64DelChains(r2, adm)
	r4 := xaBeLeafRwF64DelBoxes(r3, boxes)
	r5 := xaBeLeafRwF64Retype(r4, mapKeys(adm))
	return r5
}

func xaBeLeafRwF64Payloads(ref any, adm any, ns any) any {
	if (ns == nil) {
		return ref
	} else {
		return xaBeLeafRwF64Payloads(
			xaBeLeafRwF64PayloadsIs(ref, adm, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns)))),
			adm,
			alTail(ns),
		)
	}
}

func xaBeLeafRwF64PayloadsIs(ref any, adm any, is any) any {
	if (is == nil) {
		return ref
	} else if alTruthy(xaBeLeafRwPayLoadP(ref, adm, alHead(is))) {
		f := xaBeLeafRwD0(alHead(is))
		pl := xaBeLeafRwF64Payload(ref, adm, xaBeLeafRwArg(alHead(is), 1))
		return xaBeLeafRwF64PayloadsIs(
			xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, f, pl), f, alSym("r11f")),
			adm,
			alTail(is),
		)
	} else {
		return xaBeLeafRwF64PayloadsIs(ref, adm, alTail(is))
	}
}

func xaBeLeafRwPruneTrueParams(ref any, trues any, ns any) any {
	if (ns == nil) {
		return ref
	} else {
		return xaBeLeafRwPruneTrueParams(xaBeLeafRwPruneTps(ref, alHead(ns), trues, 0), trues, alTail(ns))
	}
}

func xaBeLeafRwPruneTps(ref any, bn any, trues any, j any) any {
	ps := xaBeLeafRbParams(xaBeLeafRwBlk(ref, bn))
	if (j >= xaListLen(ps)) {
		return ref
	} else if (alTruthy(member(alHead(nth(j, ps)), trues)) && (xaBeLeafRwNuses(ref, alHead(nth(j, ps))) == 0)) {
		r := xaBeLeafRwR10p(ref, bn, j)
		if alEq(r, alSym("fail")) {
			return ref
		} else {
			return xaBeLeafRwPruneTps(r, bn, trues, j)
		}
	} else {
		return xaBeLeafRwPruneTps(ref, bn, trues, alWrap((j + 1)))
	}
}

// Delete the provenance check chains, header loads and aliases now unread (checks, tags, words, loads, refines).
func xaBeLeafRwF64DelChains(ref any, adm any) any {
	r := xaBeLeafRwF64DelPass(ref, adm, xaBeLeafRwAllDsts(ref), nil)
	if alTruthy(alTail(r)) {
		return xaBeLeafRwF64DelChains(alHead(r), adm)
	} else {
		return alHead(r)
	}
}

func xaBeLeafRwF64DelPass(ref any, adm any, ns any, chg any) any {
	if (ns == nil) {
		return alCons(ref, chg)
	} else {
		i := xaBeLeafRwDinst(ref, alHead(ns))
		if (alTruthy(i) &&
			(xaBeLeafRwNuses(ref, alHead(ns)) == 0) &&
			alTruthy(xaBeLeafRwF64ChainInstP(ref, adm, i))) {
			return xaBeLeafRwF64DelPass(xaBeLeafRwDelDef(ref, alHead(ns), alSym("r11f")), adm, alTail(ns), true)
		} else {
			return xaBeLeafRwF64DelPass(ref, adm, alTail(ns), chg)
		}
	}
}

func xaBeLeafRwF64ChainInstP(ref any, adm any, i any) any {
	op := xaBeLeafRwOp(i)
	return alOr(
		alAnd(alEqual(op, "l.load"), func() any { return xaBeLeafRwHdrLoadP(ref, adm, i) }),
		func() any {
			return alOr(
				(alEqual(op, "h.refine") && alHas(adm, xaBeLeafRwVname(xaBeLeafRwArg(i, 0)))),
				func() any {
					return alOr(
						(alEqual(op, "l.val.bits") && alHas(adm, xaBeLeafRwVname(xaBeLeafRwArg(i, 0)))),
						func() any {
							return alAnd(
								(alEqual(op, "l.and") || alEqual(op, "l.eq")),
								func() any {
									return alAnd(
										xaBeLeafRwPureP(i),
										func() any {
											return func() any {
												s := xaBeLeafRwDinst(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 0)))
												return alAnd(s, func() any { return xaBeLeafRwF64ChainInstP(ref, adm, s) })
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
}

func xaBeLeafRwF64DelBoxes(ref any, bs any) any {
	if (bs == nil) {
		return ref
	} else {
		b := xaBeLeafRwBoxNamed(xaBeLeafRwBoxes(ref), nth(0, alHead(bs)))
		r1 := func() any { if alTruthy(b) { return xaBeLeafRwSubst(ref, nth(0, b), nth(1, b)) }; return ref }()
		r2 := func() any { if alTruthy(b) { return xaBeLeafRwDelInsts(r1, nth(3, b), xaBeLeafRwBoxInsts(r1, nth(3, b), nth(2, b))) }; return r1 }()
		return xaBeLeafRwF64DelBoxes(xaBeLeafRwLog(r2, []any{alSym("r5f"), nth(0, alHead(bs))}), alTail(bs))
	}
}

// Box record named bn among bs, or nil.
func xaBeLeafRwBoxNamed(bs any, bn any) any {
	if (bs == nil) {
		return nil
	} else if alEqual(nth(0, alHead(bs)), bn) {
		return alHead(bs)
	} else {
		return xaBeLeafRwBoxNamed(alTail(bs), bn)
	}
}

// Current records (by destination name, or by identity for the 0-destination store) of footprint is in block bn.
func xaBeLeafRwBoxInsts(ref any, bn any, is any) any {
	return is
}

func xaBeLeafRwDelInsts(ref any, bn any, is any) any {
	if (is == nil) {
		return ref
	} else {
		b := xaBeLeafRwBlk(ref, bn)
		return xaBeLeafRwDelInsts(
			xaBeLeafRwLog(
				xaBeLeafRwPutBlk(
					ref,
					xaBeLeafRbMk(
						bn,
						xaBeLeafRbParams(b),
						xaBeLeafRwRmInst(xaBeLeafRbInsts(b), alHead(is), nil),
						xaBeLeafRbTerm(b),
						xaBeLeafRbAttrs(b),
					),
				),
				[]any{alSym("r5f"), bn, xaBeLeafRwD0(alHead(is)), xaBeLeafRwOp(alHead(is))},
			),
			bn,
			alTail(is),
		)
	}
}

func xaBeLeafRwF64Retype(ref any, ks any) any {
	if (ks == nil) {
		return ref
	} else {
		d := xaBeLeafRwDef(ref, alHead(ks))
		return xaBeLeafRwF64Retype(
			func() any {
				if (d == nil) {
					return ref
				} else if alEq(alTail(d), alSym("param")) {
					return xaBeLeafRwRetypeParam(ref, alHead(ks), "f64")
				} else if alEqual(xaBeLeafRwOp(alTail(d)), "l.select") {
					return xaBeLeafRwRetypeDst(ref, alHead(ks), "f64", nil)
				} else {
					return ref
				}
			}(),
			alTail(ks),
		)
	}
}

// Joint `raw-f64` R11 batch over the pending `f64` parameters FP (or, with FP empty, a pure R5f transaction) together
// with every fresh box and every value they promote: fold the provenance-true checks, remove the false-edge blocks
// under (a), require the whole use closure to be admitted, then apply; all-or-nothing. The admission is recomputed on
// the folded function and must contain every value admitted before the fold; it may grow when a join parameter loses
// its only non-box incoming values with the removed false-edge copies (the untyped `(f64+ a b)` shape, whose shared
// `rt_b_f64_add` cold arm R0 split per edge feeds the result join).
func xaBeLeafRwF64Tx(ref any, fpend any, rule any) any {
	boxes := xaBeLeafRwBoxes(ref)
	adm := xaBeLeafRwF64Admit(ref, fpend, boxes)
	trues := xaBeLeafRwF64Trues(ref, adm, alGet(ref, "order"), nil)
	if ((fpend == nil) && (boxes == nil)) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwFoldTrues(ref, trues, 16)
		adm1 := xaBeLeafRwF64Admit(r1, fpend, xaBeLeafRwBoxes(r1))
		trues1 := xaBeLeafRwTrueParams(r1, alTail(alGet(r1, "order")), trues)
		cl := xaBeLeafRwF64Classify(r1, adm1, trues1, mapKeys(adm1), nil)
		if (alEq(cl, alSym("fail")) ||
			(alLen(adm1) < alLen(adm)) ||
			(!(alTruthy(xaBeLeafRwAdmSubP(adm, adm1, mapKeys(adm)))))) {
			return alSym("fail")
		} else {
			r2 := xaBeLeafRwF64Apply(r1, adm1, trues1, xaBeLeafRwBoxes(r1), rule)
			if ((!(alTruthy(xaBeLeafRwClosureEmptyP(r2, xaBeLeafRwF64Live(r2, mapKeys(adm1)))))) ||
				(!(alTruthy(xaBeLeafRwBoxesGoneP(r2, boxes))))) {
				return alSym("fail")
			} else {
				return xaBeLeafRwDirty(
					xaBeLeafRwLog(
						alPut(r2, "tags", xaBeLeafRwTagAll(alGet(r2, "tags"), fpend, "raw-f64")),
						[]any{rule, fpend},
					),
				)
			}
		}
	}
}

// True when every key of ks (admitted in adm) is admitted in adm1.
func xaBeLeafRwAdmSubP(adm any, adm1 any, ks any) any {
	if (ks == nil) {
		return true
	} else if alHas(adm1, alHead(ks)) {
		return xaBeLeafRwAdmSubP(adm, adm1, alTail(ks))
	} else {
		return nil
	}
}

func xaBeLeafRwF64Live(ref any, ks any) any {
	return xaBeLeafRwF64LiveAcc(ref, ks, nil)
}

func xaBeLeafRwF64LiveAcc(ref any, ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeLeafRwDef(ref, alHead(ks))) {
		return xaBeLeafRwF64LiveAcc(ref, alTail(ks), alCons(alHead(ks), acc))
	} else {
		return xaBeLeafRwF64LiveAcc(ref, alTail(ks), acc)
	}
}

func xaBeLeafRwBoxesGoneP(ref any, bs any) any {
	if (bs == nil) {
		return true
	} else if (xaBeLeafRwNuses(ref, nth(0, alHead(bs))) > 0) {
		return nil
	} else {
		return xaBeLeafRwBoxesGoneP(ref, alTail(bs))
	}
}

func xaBeLeafRwTagAll(m any, ps any, tg any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeLeafRwTagAll(alPut(m, alHead(ps), tg), alTail(ps), tg)
	}
}

// (R11, joint `raw-f64` batch) over every pending `f64` parameter.
func xaBeLeafRwR11F64(ref any) any {
	fpend := xaBeLeafRwPendingF64(ref, alGet(ref, "params"))
	if (fpend == nil) {
		return alSym("fail")
	} else {
		return xaBeLeafRwF64Tx(ref, fpend, alSym("r11"))
	}
}

func xaBeLeafRwPendingF64(ref any, ps any) any {
	return xaBeLeafRwPendingF64Acc(ref, ps, nil)
}

func xaBeLeafRwPendingF64Acc(ref any, ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if alEqual(alGet(alGet(ref, "tags"), alHead(alHead(ps))), "f64-pending") {
		return xaBeLeafRwPendingF64Acc(ref, alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafRwPendingF64Acc(ref, alTail(ps), acc)
	}
}

// (R5f) Box-only transaction (no pending `f64` parameter).
func xaBeLeafRwR5f(ref any) any {
	if pairp(xaBeLeafRwPendingF64(ref, alGet(ref, "params"))) {
		return alSym("fail")
	} else {
		return xaBeLeafRwF64Tx(ref, nil, alSym("r5f"))
	}
}

