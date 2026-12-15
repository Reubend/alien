// [Alien pure view (go) | 296 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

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

// Match `n1` of an `int` type guard: either `(= g1 (l.eq tn 6))` alone, OR recomputed `w2 = (l.val.bits r); t2 = (l.and w2 7); g1 = (l.eq t2 6)`
// congruent to `w`, all local to `n1`; returns `(g1 . extra-sweep-names)` or nil.
func xaBeLeafRwIntGuardN1(ref any, nb any, nta any, tn any, w any) any {
	g1 := func() any { if alTruthy(nta) { return xaBeLeafRwVname(alHead(nta)) }; return nil }()
	g1i := xaBeLeafRwDop(ref, g1, "l.eq")
	is := xaBeLeafRbInsts(nb)
	if ((g1i == nil) ||
		(!(alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(g1i, 1), 6)))) ||
		(!(xaBeLeafRwNuses(ref, g1) == 1))) {
		return nil
	} else if (alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(g1i, 0), tn)) && alEqual(is, []any{g1i})) {
		return alCons(g1, nil)
	} else if ((xaListLen(is) == 3) && alEqual(nth(2, is), g1i)) {
		i0 := nth(0, is)
		i1 := nth(1, is)
		w2 := xaBeLeafRwD0(i0)
		t2 := xaBeLeafRwD0(i1)
		if (alEqual(xaBeLeafRwOp(i0), "l.val.bits") &&
			alTruthy(xaBeLeafRwWordEqP(ref, w2, w)) &&
			alEqual(xaBeLeafRwOp(i1), "l.and") &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0), w2)) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(i1, 1), 7)) &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(g1i, 0), t2)) &&
			(xaBeLeafRwNuses(ref, w2) == 1) &&
			(xaBeLeafRwNuses(ref, t2) == 1)) {
			return alCons(g1, []any{w2, t2})
		} else {
			return nil
		}
	} else {
		return nil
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
	m1 := func() any { if alTruthy(nta) { return xaBeLeafRwIntGuardN1(ref, nb, nta, tn, w) }; return nil }()
	tr := func() any { if alTruthy(nta) { return nth(1, nth(2, nta)) }; return nil }()
	trb := func() any { if alTruthy(tr) { return xaBeLeafRwBlk(ref, tr) }; return nil }()
	if (alTruthy(m1) &&
		alEqual(nth(1, nth(1, nta)), ok) &&
		(nth(2, nth(1, ta)) == nil) &&
		(nth(2, nth(1, nta)) == nil) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, n1, hn, 2)) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, tr, n1, 2)) &&
		alTruthy(trb) &&
		alTruthy(xaBeLeafRwColdP(trb)) &&
		(xaBeLeafRbInsts(trb) == nil) &&
		alTruthy(xaBeLeafRwTypeTrapP(xaBeLeafRbTerm(trb)))) {
		return []any{hn, n1, tr, tn, g0, alHead(m1)}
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
// True when operand `o` is a valid `val-bool` word operand for `l.select`: `w`, `nil`=7, `t`=15, a `bool-word-canon`,
// or (recursively up to depth 3) a single-use `i64` `l.select` of two valid `val-bool` word operands (tail-recursive
// worklist; single-use guarantees the sibling producer can be rewritten in place to `{0, 1}` with zero external users).
func xaBeLeafRwBoolSelOpP(ref any, pset any, o any, w any) any {
	return xaBeLeafRwBoolSelOpWl(ref, pset, w, []any{alCons(o, 3)}, map[any]any{})
}

func xaBeLeafRwBoolSelOpWl(ref any, pset any, w any, wl any, seen any) any {
	if (wl == nil) {
		return true
	} else {
		o := alHead(alHead(wl))
		depth := alTail(alHead(wl))
		rest := alTail(wl)
		if (alTruthy(xaBeLeafRwVarP(o, w)) ||
			alTruthy(xaBeLeafRwImmP(o, 7)) ||
			alTruthy(xaBeLeafRwImmP(o, 15)) ||
			(!(xaBeLeafRwBoolWordCanon(ref, pset, o) == nil))) {
			return xaBeLeafRwBoolSelOpWl(ref, pset, w, rest, seen)
		} else if (depth <= 0) {
			return nil
		} else {
			sn := xaBeLeafRwVname(o)
			si := func() any { if (alTruthy(sn) && (!(alHas(seen, sn))) && (xaBeLeafRwNuses(ref, sn) == 1)) { return xaBeLeafRwDop(ref, sn, "l.select") }; return nil }()
			if (alTruthy(si) &&
				alEqual(xaBeLeafRwDty(si), "i64") &&
				(!(alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(si, 0), w))))) {
				d1 := alWrap((depth - 1))
				return xaBeLeafRwBoolSelOpWl(
					ref,
					pset,
					w,
					alCons(alCons(xaBeLeafRwArg(si, 1), d1), alCons(alCons(xaBeLeafRwArg(si, 2), d1), rest)),
					alPut(seen, sn, true),
				)
			} else {
				return nil
			}
		}
	}
}

// True when every site of `val-bool` word `w` is a truthiness/bool-eq comparison or a `l.select` of `val-bool` words
// whose own uses recursively satisfy this predicate (bounded depth, tail-recursive worklist).
func xaBeLeafRwBoolWordOkP(ref any, pset any, ss any, w any) any {
	return xaBeLeafRwBoolWordOkWl(ref, pset, []any{[]any{ss, w, 4}})
}

func xaBeLeafRwBoolWordOkWl(ref any, pset any, wl any) any {
	if (wl == nil) {
		return true
	} else {
		item := alHead(wl)
		ss := nth(0, item)
		w := nth(1, item)
		depth := nth(2, item)
		rest := alTail(wl)
		if (ss == nil) {
			return xaBeLeafRwBoolWordOkWl(ref, pset, rest)
		} else if (depth < 0) {
			return nil
		} else {
			i := nth(2, alHead(ss))
			op := func() any { if alEq(nth(1, alHead(ss)), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
			as := func() any { if alEq(nth(1, alHead(ss)), alSym("inst")) { return xaAirInstArgs(i) }; return nil }()
			a0 := func() any { if pairp(as) { return alHead(as) }; return nil }()
			a1 := func() any { if (pairp(as) && pairp(alTail(as))) { return nth(1, as) }; return nil }()
			a2 := func() any { if (pairp(as) && pairp(alTail(as)) && pairp(alTail(alTail(as)))) { return nth(2, as) }; return nil }()
			tail := alCons([]any{alTail(ss), w, depth}, rest)
			if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
				((alTruthy(xaBeLeafRwVarP(a0, w)) &&
						(alTruthy(xaBeLeafRwImmP(a1, 7)) ||
							alTruthy(xaBeLeafRwImmP(a1, 15)) ||
							(!(xaBeLeafRwBoolWordCanon(ref, pset, a1) == nil)))) ||
					(alTruthy(xaBeLeafRwVarP(a1, w)) &&
						(alTruthy(xaBeLeafRwImmP(a0, 7)) ||
							alTruthy(xaBeLeafRwImmP(a0, 15)) ||
							(!(xaBeLeafRwBoolWordCanon(ref, pset, a0) == nil)))))) {
				return xaBeLeafRwBoolWordOkWl(ref, pset, tail)
			} else if (alEqual(op, "l.select") &&
				alEqual(xaBeLeafRwDty(i), "i64") &&
				(!(alTruthy(xaBeLeafRwVarP(a0, w)))) &&
				alTruthy(xaBeLeafRwBoolSelOpP(ref, pset, a1, w)) &&
				alTruthy(xaBeLeafRwBoolSelOpP(ref, pset, a2, w))) {
				d := xaBeLeafRwD0(i)
				return xaBeLeafRwBoolWordOkWl(
					ref,
					pset,
					alCons([]any{xaBeLeafRwSites(ref, d), d, alWrap((depth - 1))}, tail),
				)
			} else {
				return nil
			}
		}
	}
}

// Rewrite every truthiness, bool-eq, or `l.select` read of words ws (`(q . w)`) to canonical `{0, 1}` words and delete
// the `l.val.bits` words (R7/R7b consumers).
func xaBeLeafRwBoolWordsRw(ref any, pset any, ws any) any {
	if (ws == nil) {
		return ref
	} else {
		q := alHead(alHead(ws))
		w := alTail(alHead(ws))
		r1 := xaBeLeafRwBoolWordSites(ref, pset, xaBeLeafRwSites(ref, w), q, w, 4)
		return xaBeLeafRwBoolWordsRw(xaBeLeafRwDelDef(r1, w, alSym("r7")), pset, alTail(ws))
	}
}

func xaBeLeafRwBoolWordSites(ref any, pset any, ss any, q any, w any, depth any) any {
	return xaBeLeafRwBoolWordSitesWl(ref, pset, []any{[]any{ss, q, w, depth}})
}

func xaBeLeafRwBoolWordSitesWl(ref any, pset any, wl any) any {
	if (wl == nil) {
		return ref
	} else {
		item := alHead(wl)
		ss := nth(0, item)
		q := nth(1, item)
		w := nth(2, item)
		depth := nth(3, item)
		rest := alTail(wl)
		if ((ss == nil) || (depth < 0)) {
			return xaBeLeafRwBoolWordSitesWl(ref, pset, rest)
		} else {
			bn := nth(0, alHead(ss))
			i := nth(2, alHead(ss))
			op := xaBeLeafRwOp(i)
			tail := alCons([]any{alTail(ss), q, w, depth}, rest)
			if alEqual(op, "l.select") {
				d := xaBeLeafRwD0(i)
				ci := xaBeLeafRwDinst(ref, d)
				a0 := xaBeLeafRwArg(ci, 0)
				a1 := xaBeLeafRwArg(ci, 1)
				a2 := xaBeLeafRwArg(ci, 2)
				r0 := xaBeLeafRwBoolSelSibRw(ref, pset, a1, q, w, 3)
				r0b := xaBeLeafRwBoolSelSibRw(r0, pset, a2, q, w, 3)
				na1 := xaBeLeafRwBoolOpRw(r0b, pset, a1, q, w)
				na2 := xaBeLeafRwBoolOpRw(r0b, pset, a2, q, w)
				ni := xaAirMkInst(
					xaAirInstDsts(ci),
					xaAirInstOp(ci),
					[]any{a0, na1, na2},
					xaAirInstFacts(ci),
					xaAirInstSrc(ci),
					xaAirInstAttrs(ci),
				)
				r1 := xaBeLeafRwReplInst(r0b, bn, ci, ni)
				return xaBeLeafRwBoolWordSitesWl(
					r1,
					pset,
					alCons([]any{xaBeLeafRwSites(r1, d), d, d, alWrap((depth - 1))}, tail),
				)
			} else {
				d := xaBeLeafRwD0(i)
				ci := xaBeLeafRwDinst(ref, d)
				if (ci == nil) {
					return xaBeLeafRwBoolWordSitesWl(ref, pset, tail)
				} else {
					a0 := xaBeLeafRwArg(ci, 0)
					a1 := xaBeLeafRwArg(ci, 1)
					na0 := xaBeLeafRwBoolOpRw(ref, pset, a0, q, w)
					na1 := xaBeLeafRwBoolOpRw(ref, pset, a1, q, w)
					ni := xaAirMkInst(
						xaAirInstDsts(ci),
						xaAirInstOp(ci),
						[]any{na0, na1},
						xaAirInstFacts(ci),
						xaAirInstSrc(ci),
						xaAirInstAttrs(ci),
					)
					return xaBeLeafRwBoolWordSitesWl(xaBeLeafRwReplInst(ref, bn, ci, ni), pset, tail)
				}
			}
		}
	}
}

// Rewrite any single-use sibling `i64` `l.select` tree feeding an R7b select from tagged `{7, 15}` to `{0, 1}` (tail-recursive worklist).
func xaBeLeafRwBoolSelSibRw(ref any, pset any, o any, q any, w any, depth any) any {
	return xaBeLeafRwBoolSelSibWl(ref, pset, q, w, []any{alCons(o, depth)}, map[any]any{})
}

func xaBeLeafRwBoolSelSibWl(ref any, pset any, q any, w any, wl any, seen any) any {
	if (wl == nil) {
		return ref
	} else {
		o := alHead(alHead(wl))
		depth := alTail(alHead(wl))
		rest := alTail(wl)
		sn := func() any {
			if ((depth > 0) &&
				(!(alTruthy(xaBeLeafRwVarP(o, w)))) &&
				(xaBeLeafRwBoolWordCanon(ref, pset, o) == nil)) {
				return xaBeLeafRwVname(o)
			} else {
				return nil
			}
		}()
		si := func() any { if (alTruthy(sn) && (!(alHas(seen, sn)))) { return xaBeLeafRwDop(ref, sn, "l.select") }; return nil }()
		if ((si == nil) || (!(alEqual(xaBeLeafRwDty(si), "i64")))) {
			return xaBeLeafRwBoolSelSibWl(ref, pset, q, w, rest, seen)
		} else {
			sbn := alHead(xaBeLeafRwDef(ref, sn))
			a0 := xaBeLeafRwArg(si, 0)
			a1 := xaBeLeafRwArg(si, 1)
			a2 := xaBeLeafRwArg(si, 2)
			na1 := xaBeLeafRwBoolOpRw(ref, pset, a1, q, w)
			na2 := xaBeLeafRwBoolOpRw(ref, pset, a2, q, w)
			ni := xaAirMkInst(
				xaAirInstDsts(si),
				xaAirInstOp(si),
				[]any{a0, na1, na2},
				xaAirInstFacts(si),
				xaAirInstSrc(si),
				xaAirInstAttrs(si),
			)
			r1 := xaBeLeafRwReplInst(ref, sbn, si, ni)
			d1 := alWrap((depth - 1))
			return xaBeLeafRwBoolSelSibWl(
				r1,
				pset,
				q,
				w,
				alCons(alCons(a1, d1), alCons(alCons(a2, d1), rest)),
				alPut(seen, sn, true),
			)
		}
	}
}

func xaBeLeafRwBoolOpRw(ref any, pset any, o any, q any, w any) any {
	if alTruthy(xaBeLeafRwVarP(o, w)) {
		return []any{alSym("var"), q}
	} else if alTruthy(xaBeLeafRwImmP(o, 7)) {
		return []any{alSym("imm-i"), 0}
	} else if alTruthy(xaBeLeafRwImmP(o, 15)) {
		return []any{alSym("imm-i"), 1}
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

// Scan block `abn` after `p = (l.alloc sz hdr)` (`16 <= sz <= 64`, `sz mod 8 == 0`, `hdr != 4312`) for immutable
// initialization stores `(l.store ty p off val_op)` strictly preceding a single tag `b = (l.tag p tbits)` (`tbits`
// in `{1, 5}`), OR a completely dead allocation whose ONLY uses are initialization `l.store`s (after `l.tag` was DCE'd).
// Returns `(b-or-nil tbits hdr fmap stores tag-inst-or-nil alloc-inst)` or nil.
func xaBeLeafRwR5sInfo(ref any, abn any, p any) any {
	ai := xaBeLeafRwDop(ref, p, "l.alloc")
	a0 := func() any { if alTruthy(ai) { return xaBeLeafRwArg(ai, 0) }; return nil }()
	a1 := func() any { if alTruthy(ai) { return xaBeLeafRwArg(ai, 1) }; return nil }()
	sz := func() any { if (pairp(a0) && alEq(alHead(a0), alSym("imm-i"))) { return nth(1, a0) }; return -1 }()
	hdr := func() any { if (pairp(a1) && alEq(alHead(a1), alSym("imm-i"))) { return nth(1, a1) }; return nil }()
	if (!(alTruthy(ai) &&
		alTruthy(hdr) &&
		((hdr == 6152) || ((hdr & 248) == 104)) &&
		(sz >= 16) &&
		(sz <= 64) &&
		((sz & 7) == 0))) {
		return nil
	} else {
		is := xaBeLeafRbInsts(xaBeLeafRwBlk(ref, abn))
		tail := xaBeLeafRwR5sAfter(is, p)
		sc := func() any { if alTruthy(tail) { return xaBeLeafRwR5sScan(tail, p, sz, map[any]any{}, nil) }; return nil }()
		nu := xaBeLeafRwNuses(ref, p)
		if (alTruthy(sc) && alTruthy(nth(0, sc)) && (nu == alWrap((xaListLen(nth(3, sc)) + 1)))) {
			return []any{nth(0, sc), nth(1, sc), hdr, nth(2, sc), nth(3, sc), nth(4, sc), ai}
		} else if (alTruthy(sc) && (nth(0, sc) == nil) && (nu == xaListLen(nth(3, sc)))) {
			return []any{nil, 0, hdr, nth(2, sc), nth(3, sc), nil, ai}
		} else {
			return nil
		}
	}
}

func xaBeLeafRwR5sAfter(is any, p any) any {
	if (is == nil) {
		return nil
	} else if alEqual(xaBeLeafRwD0(alHead(is)), p) {
		return alTail(is)
	} else {
		return xaBeLeafRwR5sAfter(alTail(is), p)
	}
}

func xaBeLeafRwR5sScan(is any, p any, sz any, fmap any, sts any) any {
	if (is == nil) {
		return []any{nil, 0, fmap, reverse(sts), nil}
	} else {
		i := alHead(is)
		op := xaBeLeafRwOp(i)
		if (alEqual(op, "l.store") && alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 1), p))) {
			ta := xaBeLeafRwArg(i, 0)
			ty := func() any { if (pairp(ta) && alEq(alHead(ta), alSym("imm-type"))) { return alStr(nth(1, ta)) }; return "" }()
			oa := xaBeLeafRwArg(i, 2)
			off := func() any { if (pairp(oa) && alEq(alHead(oa), alSym("imm-i"))) { return nth(1, oa) }; return -1 }()
			vop := xaBeLeafRwArg(i, 3)
			if (alTruthy(member(ty, []any{"i64", "val", "f64"})) &&
				(off >= 8) &&
				(off < sz) &&
				((off & 7) == 0) &&
				(!(alHas(fmap, off)))) {
				return xaBeLeafRwR5sScan(alTail(is), p, sz, alPut(fmap, off, alCons(ty, vop)), alCons(i, sts))
			} else {
				return nil
			}
		} else if (alEqual(op, "l.tag") && alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), p))) {
			tb := xaBeLeafRwArg(i, 1)
			tbits := func() any { if (pairp(tb) && alEq(alHead(tb), alSym("imm-i"))) { return nth(1, tb) }; return -1 }()
			if ((tbits == 1) || (tbits == 5)) {
				return []any{xaBeLeafRwD0(i), tbits, fmap, reverse(sts), i}
			} else {
				return nil
			}
		} else {
			return xaBeLeafRwR5sScan(alTail(is), p, sz, fmap, sts)
		}
	}
}

// True when every use of tagged value `b` is strictly a direct non-escaping read-only `l.load` or a tag-only
// `l.val.bits` (whose uses are solely `(l.and w 7)` or `(l.eq|l.ne w imm)`): rejects all stores, calls, selects,
// and terminator/block-param escapes that could alias and mutate a subtag-104 vector/struct.
func xaBeLeafRwR5sImmutP(ref any, b any, ss any) any {
	if (ss == nil) {
		return true
	} else {
		s := alHead(ss)
		kind := nth(1, s)
		i := nth(2, s)
		op := func() any { if alEq(kind, alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		return alAnd(
			alOr(
				alAnd(alEqual(op, "l.load"), func() any { return xaBeLeafRwVarP(xaBeLeafRwArg(i, 1), b) }),
				func() any {
					return alAnd(
						alEqual(op, "l.val.bits"),
						func() any {
							return alAnd(
								xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), b),
								func() any {
									return xaBeLeafRwR5sWOkP(xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
								},
							)
						},
					)
				},
			),
			func() any {
				return xaBeLeafRwR5sImmutP(ref, b, alTail(ss))
			},
		)
	}
}

func xaBeLeafRwR5sWOkP(w any, ss any) any {
	if (ss == nil) {
		return true
	} else {
		s := alHead(ss)
		kind := nth(1, s)
		i := nth(2, s)
		op := func() any { if alEq(kind, alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		as := func() any { if alEq(kind, alSym("inst")) { return xaAirInstArgs(i) }; return nil }()
		a0 := func() any { if pairp(as) { return alHead(as) }; return nil }()
		a1 := func() any { if (pairp(as) && pairp(alTail(as))) { return nth(1, as) }; return nil }()
		return alAnd(
			alOr(
				alAnd(
					alEqual(op, "l.and"),
					func() any {
						return alOr(
							alAnd(xaBeLeafRwVarP(a0, w), func() any { return xaBeLeafRwImmP(a1, 7) }),
							func() any {
								return alAnd(xaBeLeafRwVarP(a1, w), func() any { return xaBeLeafRwImmP(a0, 7) })
							},
						)
					},
				),
				func() any {
					return alAnd(
						(alEqual(op, "l.eq") || alEqual(op, "l.ne")),
						func() any {
							return alOr(
								alAnd(
									xaBeLeafRwVarP(a0, w),
									func() any {
										return (pairp(a1) && alEq(alHead(a1), alSym("imm-i")))
									},
								),
								func() any {
									return alAnd(
										xaBeLeafRwVarP(a1, w),
										func() any {
											return (pairp(a0) && alEq(alHead(a0), alSym("imm-i")))
										},
									)
								},
							)
						},
					)
				},
			),
			func() any {
				return xaBeLeafRwR5sWOkP(w, alTail(ss))
			},
		)
	}
}

// Symbol name of `(h.const (imm-sym S))` defining `v`, or nil.
func xaBeLeafRwSymConst(ref any, o any) any {
	vn := xaBeLeafRwVname(o)
	wi := func() any { if alTruthy(vn) { return xaBeLeafRwDop(ref, vn, "l.val.bits") }; return nil }()
	sv := func() any { if alTruthy(wi) { return xaBeLeafRwVname(xaBeLeafRwArg(wi, 0)) }; return vn }()
	ci := func() any { if alTruthy(sv) { return xaBeLeafRwDop(ref, sv, "h.const") }; return nil }()
	a0 := func() any { if alTruthy(ci) { return xaBeLeafRwArg(ci, 0) }; return nil }()
	if (pairp(a0) && alEq(alHead(a0), alSym("imm-sym"))) {
		return alStr(nth(1, a0))
	} else {
		return nil
	}
}

// Fold `(l.eq|l.ne (l.val.bits (h.const (imm-sym S1))) (l.val.bits (h.const (imm-sym S2))))` on uses of forwarded `val` `d`.
func xaBeLeafRwR5sFoldSymeq(ref any, v any) any {
	return xaBeLeafRwR5sFsyW(ref, xaBeLeafRwSites(ref, v))
}

func xaBeLeafRwR5sFsyW(ref any, ss any) any {
	if (ss == nil) {
		return ref
	} else {
		s := alHead(ss)
		i := nth(2, s)
		if (alEq(nth(1, s), alSym("inst")) && alEqual(xaBeLeafRwOp(i), "l.val.bits")) {
			return xaBeLeafRwR5sFsyW(xaBeLeafRwR5sFsyC(ref, xaBeLeafRwSites(ref, xaBeLeafRwD0(i))), alTail(ss))
		} else {
			return xaBeLeafRwR5sFsyW(ref, alTail(ss))
		}
	}
}

func xaBeLeafRwR5sFsyC(ref any, ss any) any {
	if (ss == nil) {
		return ref
	} else {
		s := alHead(ss)
		i := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) {
			s0 := xaBeLeafRwSymConst(ref, xaBeLeafRwArg(i, 0))
			s1 := xaBeLeafRwSymConst(ref, xaBeLeafRwArg(i, 1))
			if (alTruthy(s0) && alTruthy(s1)) {
				eqp := alEqual(s0, s1)
				kv := func() any {
					if alEqual(op, "l.eq") {
						if alTruthy(eqp) {
							return 1
						} else {
							return 0
						}
					} else if alTruthy(eqp) {
						return 0
					} else {
						return 1
					}
				}()
				ni := xaAirMkInst(
					xaAirInstDsts(i),
					"l.eq",
					[]any{[]any{alSym("imm-i"), kv}, []any{alSym("imm-i"), 1}},
					xaAirInstFacts(i),
					xaAirInstSrc(i),
					xaAirInstAttrs(i),
				)
				return xaBeLeafRwR5sFsyC(xaBeLeafRwReplInst(ref, nth(0, s), i, ni), alTail(ss))
			} else {
				return xaBeLeafRwR5sFsyC(ref, alTail(ss))
			}
		} else {
			return xaBeLeafRwR5sFsyC(ref, alTail(ss))
		}
	}
}

// Forward dominated `l.load` and tag-check sites of fresh immutable allocation `b` (returns `(ref . changed-p)`).
func xaBeLeafRwR5sFwdSites(ref any, idom any, abi any, b any, tbits any, hdr any, fmap any, ss any, chg any) any {
	if (ss == nil) {
		return alCons(ref, chg)
	} else {
		s := alHead(ss)
		bn := nth(0, s)
		i := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		bi := xaBeLeafIvBidx(alGet(ref, "an"), bn)
		domP := alAnd(bi, func() any { return xaBeLeafIvDomP(idom, abi, bi) })
		if (alTruthy(domP) && alEqual(op, "l.load") && alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 1), b))) {
			ta := xaBeLeafRwArg(i, 0)
			ty := func() any { if (pairp(ta) && alEq(alHead(ta), alSym("imm-type"))) { return alStr(nth(1, ta)) }; return "" }()
			oa := xaBeLeafRwArg(i, 2)
			off := func() any { if (pairp(oa) && alEq(alHead(oa), alSym("imm-i"))) { return alWrap((nth(1, oa) + tbits)) }; return -1 }()
			dn := xaBeLeafRwD0(i)
			rep := func() any {
				if ((off == 0) && alEqual(ty, "i64")) {
					return []any{alSym("imm-i"), hdr}
				} else if (alHas(fmap, off) && alEqual(alHead(alGet(fmap, off)), ty)) {
					return alTail(alGet(fmap, off))
				} else {
					return nil
				}
			}()
			if (rep == nil) {
				return xaBeLeafRwR5sFwdSites(ref, idom, abi, b, tbits, hdr, fmap, alTail(ss), chg)
			} else {
				r1 := xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, dn, rep), dn, alSym("r5s"))
				rv := xaBeLeafRwVname(rep)
				r2 := func() any { if (alTruthy(rv) && alEqual(ty, "val")) { return xaBeLeafRwR5sFoldSymeq(r1, rv) }; return r1 }()
				return xaBeLeafRwR5sFwdSites(r2, idom, abi, b, tbits, hdr, fmap, alTail(ss), true)
			}
		} else if (alTruthy(domP) &&
			alEqual(op, "l.val.bits") &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), b))) {
			res := xaBeLeafRwR5sFoldTag(ref, xaBeLeafRwD0(i), tbits)
			return xaBeLeafRwR5sFwdSites(
				alHead(res),
				idom,
				abi,
				b,
				tbits,
				hdr,
				fmap,
				alTail(ss),
				alOr(chg, func() any { return alTail(res) }),
			)
		} else {
			return xaBeLeafRwR5sFwdSites(ref, idom, abi, b, tbits, hdr, fmap, alTail(ss), chg)
		}
	}
}

func xaBeLeafRwR5sFoldTag(ref any, w any, tbits any) any {
	return xaBeLeafRwR5sFtA(ref, xaBeLeafRwSites(ref, w), tbits, nil)
}

func xaBeLeafRwR5sFtA(ref any, ss any, tbits any, chg any) any {
	if (ss == nil) {
		return alCons(ref, chg)
	} else {
		s := alHead(ss)
		i := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		if (alEqual(op, "l.and") && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 7))) {
			r1 := xaBeLeafRwR5sFtEq(ref, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)), tbits, chg)
			return xaBeLeafRwR5sFtA(alHead(r1), alTail(ss), tbits, alTail(r1))
		} else if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			pairp(xaBeLeafRwArg(i, 1)) &&
			alEq(alHead(xaBeLeafRwArg(i, 1)), alSym("imm-i")) &&
			(!(alMod(nth(1, xaBeLeafRwArg(i, 1)), 8) == tbits))) {
			kv := func() any { if alEqual(op, "l.eq") { return 0 }; return 1 }()
			ni := xaAirMkInst(
				xaAirInstDsts(i),
				"l.eq",
				[]any{[]any{alSym("imm-i"), kv}, []any{alSym("imm-i"), 1}},
				xaAirInstFacts(i),
				xaAirInstSrc(i),
				xaAirInstAttrs(i),
			)
			return xaBeLeafRwR5sFtA(xaBeLeafRwReplInst(ref, nth(0, s), i, ni), alTail(ss), tbits, true)
		} else {
			return xaBeLeafRwR5sFtA(ref, alTail(ss), tbits, chg)
		}
	}
}

func xaBeLeafRwR5sFtEq(ref any, ss any, tbits any, chg any) any {
	if (ss == nil) {
		return alCons(ref, chg)
	} else {
		s := alHead(ss)
		i := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			pairp(xaBeLeafRwArg(i, 1)) &&
			alEq(alHead(xaBeLeafRwArg(i, 1)), alSym("imm-i"))) {
			k := nth(1, xaBeLeafRwArg(i, 1))
			eqp := (k == tbits)
			kv := func() any {
				if alEqual(op, "l.eq") {
					if alTruthy(eqp) {
						return 1
					} else {
						return 0
					}
				} else if alTruthy(eqp) {
					return 0
				} else {
					return 1
				}
			}()
			ni := xaAirMkInst(
				xaAirInstDsts(i),
				"l.eq",
				[]any{[]any{alSym("imm-i"), kv}, []any{alSym("imm-i"), 1}},
				xaAirInstFacts(i),
				xaAirInstSrc(i),
				xaAirInstAttrs(i),
			)
			return xaBeLeafRwR5sFtEq(xaBeLeafRwReplInst(ref, nth(0, s), i, ni), alTail(ss), tbits, true)
		} else {
			return xaBeLeafRwR5sFtEq(ref, alTail(ss), tbits, chg)
		}
	}
}

// (R5s) Scalar-replace a fresh immutable `l.alloc` `p` (cons pair tag 1 or struct/ADT tag 5): forwards all dominated
// header/field `l.load`s and tag checks (plus interned symbol `l.eq`/`l.ne`), and deletes `b`, init `l.store`s, and `p`
// once `b` has zero remaining uses.
func xaBeLeafRwR5s(ref any, p any) any {
	d := xaBeLeafRwDef(ref, p)
	abn := func() any { if (alTruthy(d) && (!(alEq(alTail(d), alSym("param"))))) { return alHead(d) }; return nil }()
	info := func() any { if alTruthy(abn) { return xaBeLeafRwR5sInfo(ref, abn, p) }; return nil }()
	if (info == nil) {
		return alSym("fail")
	} else {
		b := nth(0, info)
		tbits := nth(1, info)
		hdr := nth(2, info)
		fmap := nth(3, info)
		sts := nth(4, info)
		ti := nth(5, info)
		ai := nth(6, info)
		if (b == nil) {
			return xaBeLeafRwDirty(
				xaBeLeafRwLog(
					xaBeLeafRwDelInsts(ref, abn, xaAppendFast(sts, []any{ai})),
					[]any{alSym("r5s"), p},
				),
			)
		} else {
			bss := xaBeLeafRwSites(ref, b)
			if (!(alTruthy(xaBeLeafRwR5sImmutP(ref, b, bss)))) {
				return alSym("fail")
			} else {
				ra := xaBeLeafRwAn(ref)
				ref1 := alHead(ra)
				an := alTail(ra)
				abi := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafIvBidx(an, abn) }()
				if (abi == nil) {
					return alSym("fail")
				} else {
					fw := xaBeLeafRwR5sFwdSites(ref1, alGet(an, "idom"), abi, b, tbits, hdr, fmap, bss, nil)
					r1 := alHead(fw)
					chg := alTail(fw)
					deadP := (xaBeLeafRwNuses(r1, b) == 0)
					r2 := func() any { if alTruthy(deadP) { return xaBeLeafRwDelInsts(r1, abn, alCons(ti, xaAppendFast(sts, []any{ai}))) }; return r1 }()
					if (alTruthy(chg) || alTruthy(deadP)) {
						return xaBeLeafRwDirty(xaBeLeafRwLog(r2, []any{alSym("r5s"), p}))
					} else {
						return alSym("fail")
					}
				}
			}
		}
	}
}

// Insert new block `blk` into `ref` immediately after `after` in block order.
func xaBeLeafRwAddBlk(ref any, after any, blk any) any {
	r1 := xaBeLeafRwPutBlk(ref, blk)
	return alPut(r1, "order", xaBeLeafRwSplice(alGet(r1, "order"), after, []any{after, xaBeLeafRbName(blk)}))
}

// Static BigInt integer value of SSA name `n` (via `h.const (imm-data lbl)`), or nil.
func xaBeLeafRwR5u64aBig(ref any, n any) any {
	hi := func() any { if alTruthy(n) { return xaBeLeafRwDop(ref, n, "h.const") }; return nil }()
	a0 := func() any { if alTruthy(hi) { return xaBeLeafRwArg(hi, 0) }; return nil }()
	bigs := alGet(ref, "bigs")
	if (pairp(a0) &&
		alEq(alHead(a0), alSym("imm-data")) &&
		mapp(bigs) &&
		alHas(bigs, alStr(nth(1, a0)))) {
		return alGet(bigs, alStr(nth(1, a0)))
	} else {
		return nil
	}
}

// Signed 64-bit two's-complement word `(imm-i s64)` of integer `v` in `[-2^63, 2^64 - 1]`.
func xaBeLeafRwR5u64aImm(v any) any {
	return []any{alSym("imm-i"), alHead(xaBeLeafIvWord(v))}
}

// True when `v` is an exact static `u64` constant in `[0, 2^64 - 1]`.
func xaBeLeafRwR5u64aUconst(ref any, n any) any {
	b := xaBeLeafRwR5u64aBig(ref, n)
	if (alTruthy(b) && (b >= 0) && (b <= alBigInt("18446744073709551615"))) {
		return b
	} else {
		return nil
	}
}

// True when `v` is an exact static signed `i64` constant in `[-2^63, 2^63 - 1]`.
func xaBeLeafRwR5u64aSconst(ref any, n any) any {
	b := xaBeLeafRwR5u64aBig(ref, n)
	if (alTruthy(b) && (b >= -9223372036854775808) && (b <= 9223372036854775807)) {
		return b
	} else {
		return nil
	}
}

// True when `n` is a proven fixnum (`Z`) at `bn`, returning `(lo_int . hi_int)` or nil.
func xaBeLeafRwR5u64aFxRng(an any, bn any, n any) any {
	av := xaBeLeafRwAv(an, bn, []any{alSym("var"), n})
	if alTruthy(xaBeLeafIvZ(av)) {
		return alCons(xaBeLeafIvFdiv(xaBeLeafIvLo(av), 8), xaBeLeafIvFdiv(xaBeLeafIvHi(av), 8))
	} else {
		return nil
	}
}

// Extract tag-0 head `(fn cn c tt mv)` of a numeric-op diamond at `hn`, or nil.
func xaBeLeafRwR5u64aHead(ref any, hn any) any {
	h := xaBeLeafRwBlk(ref, hn)
	ta := func() any { if (alTruthy(h) && alEqual(xaBeLeafRwTop(h), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(h)) }; return nil }()
	c := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	ci := xaBeLeafRwDop(ref, c, "l.eq")
	tt := func() any { if (alTruthy(ci) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1), 0))) { return xaBeLeafRwVname(xaBeLeafRwArg(ci, 0)) }; return nil }()
	ti := xaBeLeafRwDop(ref, tt, "l.and")
	mv := func() any { if (alTruthy(ti) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1), 7))) { return xaBeLeafRwVname(xaBeLeafRwArg(ti, 0)) }; return nil }()
	fn := func() any { if alTruthy(ta) { return nth(1, nth(1, ta)) }; return nil }()
	cn := func() any { if alTruthy(ta) { return nth(1, nth(2, ta)) }; return nil }()
	if (alTruthy(mv) &&
		alTruthy(fn) &&
		alTruthy(cn) &&
		(!(alEqual(fn, cn))) &&
		(nth(2, nth(1, ta)) == nil) &&
		(nth(2, nth(2, ta)) == nil)) {
		return []any{fn, cn, c, tt, mv}
	} else {
		return nil
	}
}

// Extract `(rsym a b jn)` from a cold arithmetic block `cb`, or nil.
func xaBeLeafRwR5u64aColdCall(ref any, cb any) any {
	cis := func() any {
		if (alTruthy(cb) &&
			alTruthy(xaBeLeafRwColdP(cb)) &&
			alEqual(xaBeLeafRwTop(cb), "jump") &&
			alTruthy(xaBeLeafRwLocalDefsP(ref, cb))) {
			return xaBeLeafRbInsts(cb)
		} else {
			return nil
		}
	}()
	call := func() any {
		if (pairp(cis) && (alTail(cis) == nil)) {
			return alHead(cis)
		} else if (pairp(cis) &&
			pairp(alTail(cis)) &&
			(alTail(alTail(cis)) == nil) &&
			alEqual(xaBeLeafRwOp(alHead(cis)), "h.const")) {
			return nth(1, cis)
		} else {
			return nil
		}
	}()
	rsym := func() any { if (alTruthy(call) && (xaListLen(xaAirInstArgs(call)) == 3)) { return xaBeLeafRwRtSym(call) }; return "" }()
	jn := func() any { if alTruthy(call) { return xaBeLeafRwJumpTgt(xaBeLeafRbTerm(cb), xaBeLeafRwD0(call)) }; return nil }()
	a := func() any { if alTruthy(jn) { return xaBeLeafRwVname(xaBeLeafRwArg(call, 1)) }; return nil }()
	b := func() any { if alTruthy(jn) { return xaBeLeafRwVname(xaBeLeafRwArg(call, 2)) }; return nil }()
	if (alTruthy(a) &&
		alTruthy(b) &&
		alTruthy(xaBeX64LeafInP(rsym, []any{"rt_div2", "rt_sub2", "rt_mul2", "rt_add2"}))) {
		return []any{rsym, a, b, jn}
	} else {
		return nil
	}
}

// True when `c2` is a cold copy of `csig = (rsym a b jn)` (produced by R0 cold splitting).
func xaBeLeafRwR5u64aSameColdP(ref any, c2 any, csig any) any {
	s2 := xaBeLeafRwR5u64aColdCall(ref, xaBeLeafRwBlk(ref, c2))
	return alAnd(
		s2,
		func() any {
			return alAnd(
				alEqual(nth(0, s2), nth(0, csig)),
				func() any {
					return alAnd(
						alEqual(nth(1, s2), nth(1, csig)),
						func() any {
							return alAnd(
								alEqual(nth(3, s2), nth(3, csig)),
								func() any {
									return alOr(
										alEqual(nth(2, s2), nth(2, csig)),
										func() any {
											return func() any {
												k1 := xaBeLeafRwU64Const(ref, nth(2, csig))
												k2 := xaBeLeafRwU64Const(ref, nth(2, s2))
												return alAnd(k1, func() any { return alAnd(k2, func() any { return (nth(1, k1) == nth(1, k2)) }) })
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

// True when every instruction destination defined in blocks `bs` is used ONLY inside blocks in `inm`.
func xaBeLeafRwR5u64aDefsInP(ref any, bs any, inm any) any {
	if (bs == nil) {
		return true
	} else {
		return alAnd(
			xaBeLeafRwR5u64aBdefsOkP(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(bs))), inm),
			func() any {
				return xaBeLeafRwR5u64aDefsInP(ref, alTail(bs), inm)
			},
		)
	}
}

func xaBeLeafRwR5u64aBdefsOkP(ref any, is any, inm any) any {
	if (is == nil) {
		return true
	} else {
		return alAnd(
			xaBeLeafRwR5u64aDsInP(ref, xaAirInstDsts(alHead(is)), inm),
			func() any {
				return xaBeLeafRwR5u64aBdefsOkP(ref, alTail(is), inm)
			},
		)
	}
}

func xaBeLeafRwR5u64aDsInP(ref any, ds any, inm any) any {
	if (ds == nil) {
		return true
	} else {
		return alAnd(
			xaBeLeafRwR5u64aSsInP(xaBeLeafRwSites(ref, xaAirVDstName(alHead(ds))), inm),
			func() any {
				return xaBeLeafRwR5u64aDsInP(ref, alTail(ds), inm)
			},
		)
	}
}

func xaBeLeafRwR5u64aSsInP(ss any, inm any) any {
	if (ss == nil) {
		return true
	} else if alHas(inm, nth(0, alHead(ss))) {
		return xaBeLeafRwR5u64aSsInP(alTail(ss), inm)
	} else {
		return nil
	}
}

// Collect all internal fast-arm and split-cold blocks of a binary arithmetic diamond starting at `fn`, verifying every
// path exits ONLY to `cn` (or an R0 cold copy matching `csig`) or `jn` (1 arg), and all internal defs stay in diamond.
func xaBeLeafRwR5u64aFblks(ref any, hn any, fn any, cn any, jn any, csig any, wl any, seen any, colds any, fuel any) any {
	if (wl == nil) {
		fs := mapKeys(seen)
		cs := mapKeys(colds)
		inm := xaBeLeafRwSetAdd(seen, cs)
		if alTruthy(xaBeLeafRwR5u64aDefsInP(ref, fs, inm)) {
			return alCons(fs, cs)
		} else {
			return nil
		}
	} else if (fuel <= 0) {
		return nil
	} else {
		bn := alHead(wl)
		b := xaBeLeafRwBlk(ref, bn)
		if ((b == nil) || (!(alTruthy(xaBeLeafRwR5u64aPredsInP(xaBeLeafRwRefsTo(ref, bn), hn, seen))))) {
			return nil
		} else {
			top := xaBeLeafRwTop(b)
			ta := xaAirTermArgs(xaBeLeafRbTerm(b))
			nx := func() any {
				if alEqual(top, "jump") {
					return []any{alHead(ta)}
				} else if alEqual(top, "br") {
					return []any{nth(1, ta), nth(2, ta)}
				} else {
					return nil
				}
			}()
			if (nx == nil) {
				return nil
			} else {
				w1 := xaBeLeafRwR5u64aStepNx(ref, nx, cn, jn, csig, seen, colds, alTail(wl))
				if alEq(w1, alSym("bad")) {
					return nil
				} else {
					return xaBeLeafRwR5u64aFblks(
						ref,
						hn,
						fn,
						cn,
						jn,
						csig,
						nth(0, w1),
						nth(1, w1),
						nth(2, w1),
						alWrap((fuel - 1)),
					)
				}
			}
		}
	}
}

func xaBeLeafRwR5u64aPredsInP(rs any, hn any, seen any) any {
	if (rs == nil) {
		return true
	} else if (alEqual(nth(0, alHead(rs)), hn) || alHas(seen, nth(0, alHead(rs)))) {
		return xaBeLeafRwR5u64aPredsInP(alTail(rs), hn, seen)
	} else {
		return nil
	}
}

func xaBeLeafRwR5u64aStepNx(ref any, refs any, cn any, jn any, csig any, seen any, colds any, wl any) any {
	if (refs == nil) {
		return []any{wl, seen, colds}
	} else {
		r := alHead(refs)
		t0 := func() any { if (pairp(r) && alEq(alHead(r), alSym("blk-ref"))) { return nth(1, r) }; return nil }()
		as := func() any { if alTruthy(t0) { return nth(2, r) }; return nil }()
		if (t0 == nil) {
			return alSym("bad")
		} else if (alEqual(t0, cn) && (as == nil)) {
			return xaBeLeafRwR5u64aStepNx(ref, alTail(refs), cn, jn, csig, seen, colds, wl)
		} else if ((as == nil) && alTruthy(xaBeLeafRwR5u64aSameColdP(ref, t0, csig))) {
			return xaBeLeafRwR5u64aStepNx(ref, alTail(refs), cn, jn, csig, seen, alPut(colds, t0, true), wl)
		} else if (alEqual(t0, jn) && pairp(as) && (alTail(as) == nil)) {
			return xaBeLeafRwR5u64aStepNx(ref, alTail(refs), cn, jn, csig, seen, colds, wl)
		} else if ((as == nil) && alHas(seen, t0)) {
			return xaBeLeafRwR5u64aStepNx(ref, alTail(refs), cn, jn, csig, seen, colds, wl)
		} else if (as == nil) {
			return xaBeLeafRwR5u64aStepNx(
				ref,
				alTail(refs),
				cn,
				jn,
				csig,
				alPut(seen, t0, true),
				colds,
				alCons(t0, wl),
			)
		} else {
			return alSym("bad")
		}
	}
}

// Verify every cold block in `cblks` has predecessors strictly inside `{hn} U fblks U cblks`, and every external
// predecessor of join `jn` (outside the diamond) passes a same-sort `'s`/`'u` value or matching static 64-bit BigInt.
func xaBeLeafRwR5u64aRsort(ref any, rsym any, b any) any {
	if alEqual(rsym, "rt_add2") {
		return alSym("s")
	} else if (alEqual(rsym, "rt_sub2") && (xaBeLeafRwR5u64aBig(ref, b) == nil)) {
		return alSym("s")
	} else {
		return alSym("u")
	}
}

func xaBeLeafRwR5u64aClosedDiaP(ref any, hn any, cblks any, jn any, fblks any, cm any, st any) any {
	okm := xaBeLeafRwSetAdd(xaBeLeafRwSetAdd(alPut(map[any]any{}, hn, true), fblks), cblks)
	return alAnd(
		xaBeLeafRwR5u64aCpredsOkP(ref, cblks, okm),
		func() any {
			return xaBeLeafRwR5u64aJpredsOkP(ref, xaBeLeafRwRefsTo(ref, jn), okm, cm, st)
		},
	)
}

func xaBeLeafRwR5u64aJpredsOkP(ref any, rs any, okm any, cm any, st any) any {
	if (rs == nil) {
		return true
	} else {
		r := alHead(rs)
		p := nth(0, r)
		as := nth(2, r)
		vn := func() any { if (pairp(as) && (alTail(as) == nil)) { return xaBeLeafRwVname(alHead(as)) }; return nil }()
		return alAnd(
			alOr(
				alHas(okm, p),
				func() any {
					return alAnd(
						vn,
						func() any {
							return ((alHas(cm, vn) && alEq(alGet(cm, vn), st)) ||
								(alEq(st, alSym("s")) && (!(xaBeLeafRwR5u64aSconst(ref, vn) == nil))) ||
								(alEq(st, alSym("u")) && (!(xaBeLeafRwR5u64aUconst(ref, vn) == nil))))
						},
					)
				},
			),
			func() any {
				return xaBeLeafRwR5u64aJpredsOkP(ref, alTail(rs), okm, cm, st)
			},
		)
	}
}

func xaBeLeafRwR5u64aCpredsOkP(ref any, cs any, okm any) any {
	if (cs == nil) {
		return true
	} else if alTruthy(xaBeLeafRwR5u64aSsInP(xaBeLeafRwRefsTo(ref, alHead(cs)), okm)) {
		return xaBeLeafRwR5u64aCpredsOkP(ref, alTail(cs), okm)
	} else {
		return nil
	}
}

// True when `hn` is a cold block still targeted by a `br` diamond (so diamond matching owns it, not straight-line).
func xaBeLeafRwR5u64aInBrDiaP(ref any, hn any, b any) any {
	return alAnd(
		xaBeLeafRwColdP(b),
		func() any {
			return xaBeLeafRwR5u64aAnyBrPredP(ref, xaBeLeafRwRefsTo(ref, hn))
		},
	)
}

func xaBeLeafRwR5u64aAnyBrPredP(ref any, rs any) any {
	if (rs == nil) {
		return nil
	} else if alEqual(xaBeLeafRwTop(xaBeLeafRwBlk(ref, nth(0, alHead(rs)))), "br") {
		return true
	} else {
		return xaBeLeafRwR5u64aAnyBrPredP(ref, alTail(rs))
	}
}

// Match a straight-line (post-R1bt) `call.rt` (`rt_div2`/`rt_sub2`/`rt_add2`) in block `hn`, returning
// `(kind sort hn call-inst dst nil a b extra)` or nil.
func xaBeLeafRwR5u64aSline(ref any, an any, tch any, cm any, hn any) any {
	b := xaBeLeafRwBlk(ref, hn)
	is := func() any { if (alTruthy(b) && (!(alTruthy(xaBeLeafRwR5u64aInBrDiaP(ref, hn, b))))) { return xaBeLeafRbInsts(b) }; return nil }()
	return xaBeLeafRwR5u64aSlIs(ref, an, tch, cm, hn, is)
}

func xaBeLeafRwR5u64aSlIs(ref any, an any, tch any, cm any, hn any, is any) any {
	if (is == nil) {
		return nil
	} else {
		i := alHead(is)
		rsym := func() any { if (xaListLen(xaAirInstArgs(i)) == 3) { return xaBeLeafRwRtSym(i) }; return "" }()
		dn := func() any { if alTruthy(xaBeX64LeafInP(rsym, []any{"rt_div2", "rt_sub2", "rt_add2"})) { return xaBeLeafRwD0(i) }; return nil }()
		if ((dn == nil) || alHas(cm, dn)) {
			return xaBeLeafRwR5u64aSlIs(ref, an, tch, cm, hn, alTail(is))
		} else {
			a := xaBeLeafRwVname(xaBeLeafRwArg(i, 1))
			b := xaBeLeafRwVname(xaBeLeafRwArg(i, 2))
			au := alAnd(
				a,
				func() any {
					return ((alHas(cm, a) && alEq(alGet(cm, a), alSym("u"))) || (!(xaBeLeafRwR5u64aUconst(ref, a) == nil)))
				},
			)
			bu := alAnd(b, func() any { return (alHas(cm, b) && alEq(alGet(cm, b), alSym("u"))) })
			ar := func() any { if alTruthy(a) { return xaBeLeafRwR5u64aFxRng(an, hn, a) }; return nil }()
			br := func() any { if alTruthy(b) { return xaBeLeafRwR5u64aFxRng(an, hn, b) }; return nil }()
			ab := func() any { if alTruthy(a) { return xaBeLeafRwR5u64aBig(ref, a) }; return nil }()
			bb := func() any { if alTruthy(b) { return xaBeLeafRwR5u64aBig(ref, b) }; return nil }()
			if (alEqual(rsym, "rt_div2") && alTruthy(au) && (alTruthy(bu) || alTruthy(br))) {
				return []any{
					alSym("sl-udiv"),
					alSym("u"),
					hn,
					i,
					dn,
					nil,
					a,
					b,
					alCons(func() any { if alTruthy(bu) { return alSym("u") }; return alSym("fx") }(), true),
				}
			} else if (alEqual(rsym, "rt_sub2") &&
				alTruthy(ar) &&
				alTruthy(bb) &&
				((alHead(ar) - bb) >= 0) &&
				((alTail(ar) - bb) <= alBigInt("18446744073709551615"))) {
				return []any{alSym("sl-usub"), alSym("u"), hn, i, dn, nil, a, b, bb}
			} else if (alEqual(rsym, "rt_add2") && alTruthy(ab) && (ab == -9223372036854775808) && alTruthy(bu)) {
				return []any{alSym("sl-sadd"), alSym("s"), hn, i, dn, nil, b, a, ab}
			} else if (alEqual(rsym, "rt_add2") &&
				alTruthy(bb) &&
				(bb == -9223372036854775808) &&
				alHas(cm, a) &&
				alEq(alGet(cm, a), alSym("u"))) {
				return []any{alSym("sl-sadd"), alSym("s"), hn, i, dn, nil, a, b, bb}
			} else {
				return xaBeLeafRwR5u64aSlIs(ref, an, tch, cm, hn, alTail(is))
			}
		}
	}
}

// True when operand `o` is the tagged word of SSA `val` `v` (`l.val.bits v` or `(imm-i 8*k)` for fixnum `h.const k`).
func xaBeLeafRwR5u64aWopP(ref any, o any, v any) any {
	if (!pairp(o)) {
		return nil
	} else if alEq(alHead(o), alSym("var")) {
		return xaBeLeafRwWordOfP(ref, nth(1, o), v)
	} else if (alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		hi := xaBeLeafRwDop(ref, v, "h.const")
		a0 := func() any { if alTruthy(hi) { return xaBeLeafRwArg(hi, 0) }; return nil }()
		return alAnd(
			pairp(a0),
			func() any {
				return alAnd(
					alEq(alHead(a0), alSym("imm-i")),
					func() any {
						return alAnd(
							numberp(nth(1, a0)),
							func() any {
								return alAnd(xaBeLeafIvFixP(nth(1, a0)), func() any { return (nth(1, o) == (8 * nth(1, a0))) })
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// True when operand `o` is the untagged `i64` fixnum value of `v` (`(l.sar (word v) 3)` or `(imm-i k)` for `h.const k`).
func xaBeLeafRwR5u64aRopP(ref any, o any, v any) any {
	if (!pairp(o)) {
		return nil
	} else if alEq(alHead(o), alSym("var")) {
		si := xaBeLeafRwDop(ref, nth(1, o), "l.sar")
		return alAnd(
			si,
			func() any {
				return alAnd(
					xaBeLeafRwImmP(xaBeLeafRwArg(si, 1), 3),
					func() any {
						return xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(si, 0), v)
					},
				)
			},
		)
	} else if (alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		hi := xaBeLeafRwDop(ref, v, "h.const")
		a0 := func() any { if alTruthy(hi) { return xaBeLeafRwArg(hi, 0) }; return nil }()
		return alAnd(
			pairp(a0),
			func() any {
				return alAnd(
					alEq(alHead(a0), alSym("imm-i")),
					func() any {
						return alAnd(
							numberp(nth(1, a0)),
							func() any {
								return alAnd(xaBeLeafIvFixP(nth(1, a0)), func() any { return (nth(1, o) == nth(1, a0)) })
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// True when `v` is a static 61-bit fixnum `(h.const (imm-i k))`.
func xaBeLeafRwR5u64aFixconstP(ref any, v any) any {
	hi := xaBeLeafRwDop(ref, v, "h.const")
	a0 := func() any { if alTruthy(hi) { return xaBeLeafRwArg(hi, 0) }; return nil }()
	return alAnd(
		pairp(a0),
		func() any {
			return alAnd(
				alEq(alHead(a0), alSym("imm-i")),
				func() any {
					return alAnd(numberp(nth(1, a0)), func() any { return xaBeLeafIvFixP(nth(1, a0)) })
				},
			)
		},
	)
}

// True when diamond head tag word `mv` proves both `a` and `b` are tag-0 fixnums on the true edge of `(l.eq (l.and mv 7) 0)`.
func xaBeLeafRwR5u64aMvOkP(ref any, an any, hn any, mv any, a any, b any) any {
	oi := xaBeLeafRwDop(ref, mv, "l.or")
	if (alTruthy(oi) && (xaListLen(xaAirInstArgs(oi)) == 2)) {
		o0 := xaBeLeafRwArg(oi, 0)
		o1 := xaBeLeafRwArg(oi, 1)
		return alOr(
			alAnd(xaBeLeafRwR5u64aWopP(ref, o0, a), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, b) }),
			func() any {
				return alAnd(xaBeLeafRwR5u64aWopP(ref, o0, b), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, a) })
			},
		)
	} else if (alTruthy(xaBeLeafRwR5u64aWopP(ref, []any{alSym("var"), mv}, a)) &&
		((!(xaBeLeafRwR5u64aFxRng(an, hn, b) == nil)) || alTruthy(xaBeLeafRwR5u64aFixconstP(ref, b)))) {
		return true
	} else if (alTruthy(xaBeLeafRwR5u64aWopP(ref, []any{alSym("var"), mv}, b)) &&
		((!(xaBeLeafRwR5u64aFxRng(an, hn, a) == nil)) || alTruthy(xaBeLeafRwR5u64aFixconstP(ref, a)))) {
		return true
	} else {
		return nil
	}
}

// True when `q` is directly `(l.sdiv ra rb)` matching `(a, b)`.
func xaBeLeafRwR5u64aSdivInstP(ref any, q any, a any, b any) any {
	qi := func() any { if alTruthy(q) { return xaBeLeafRwDop(ref, q, "l.sdiv") }; return nil }()
	return alAnd(
		qi,
		func() any {
			return alAnd(
				xaBeLeafRwR5u64aRopP(ref, xaBeLeafRwArg(qi, 0), a),
				func() any {
					return xaBeLeafRwR5u64aRopP(ref, xaBeLeafRwArg(qi, 1), b)
				},
			)
		},
	)
}

// True when `q` is `(l.sdiv ra rb)` or its floored-division adjustment (`l.add q0 mask` or `l.select`) matching `(a, b)`.
func xaBeLeafRwR5u64aSdivOfP(ref any, q any, a any, b any) any {
	qi := func() any { if alTruthy(q) { return xaBeLeafRwDinst(ref, q) }; return nil }()
	if (qi == nil) {
		return nil
	} else if alEqual(xaBeLeafRwOp(qi), "l.sdiv") {
		return xaBeLeafRwR5u64aSdivInstP(ref, q, a, b)
	} else if alEqual(xaBeLeafRwOp(qi), "l.add") {
		return alOr(
			xaBeLeafRwR5u64aSdivInstP(ref, xaBeLeafRwVname(xaBeLeafRwArg(qi, 0)), a, b),
			func() any {
				return xaBeLeafRwR5u64aSdivInstP(ref, xaBeLeafRwVname(xaBeLeafRwArg(qi, 1)), a, b)
			},
		)
	} else if alEqual(xaBeLeafRwOp(qi), "l.select") {
		q1 := xaBeLeafRwVname(xaBeLeafRwArg(qi, 1))
		q2 := xaBeLeafRwVname(xaBeLeafRwArg(qi, 2))
		return alOr(
			xaBeLeafRwR5u64aSdivInstP(ref, q2, a, b),
			func() any {
				return xaBeLeafRwR5u64aSdivInstP(ref, q1, a, b)
			},
		)
	} else {
		return nil
	}
}

// True when fast-arm result `vout` passed to join `jn` computes the exact fixnum op matching `rsym` on `(a, b)`.
func xaBeLeafRwR5u64aFvalOkP(ref any, vout any, rsym any, a any, b any) any {
	vn := xaBeLeafRwVname(vout)
	fi := xaBeLeafRwDop(ref, vn, "l.fix.word")
	rw := func() any { if alTruthy(fi) { return xaBeLeafRwVname(xaBeLeafRwArg(fi, 0)) }; return nil }()
	ri := func() any { if alTruthy(rw) { return xaBeLeafRwDinst(ref, rw) }; return nil }()
	rop := func() any { if alTruthy(ri) { return xaBeLeafRwOp(ri) }; return "" }()
	if (ri == nil) {
		return nil
	} else if (alEqual(rsym, "rt_add2") && (alEqual(rop, "l.add.ovf") || alEqual(rop, "l.add"))) {
		o0 := xaBeLeafRwArg(ri, 0)
		o1 := xaBeLeafRwArg(ri, 1)
		return alOr(
			alAnd(xaBeLeafRwR5u64aWopP(ref, o0, a), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, b) }),
			func() any {
				return alAnd(xaBeLeafRwR5u64aWopP(ref, o0, b), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, a) })
			},
		)
	} else if (alEqual(rsym, "rt_sub2") && (alEqual(rop, "l.sub.ovf") || alEqual(rop, "l.sub"))) {
		return alAnd(
			xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(ri, 0), a),
			func() any {
				return xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(ri, 1), b)
			},
		)
	} else if (alEqual(rsym, "rt_mul2") && (alEqual(rop, "l.mul.ovf") || alEqual(rop, "l.mul"))) {
		o0 := xaBeLeafRwArg(ri, 0)
		o1 := xaBeLeafRwArg(ri, 1)
		return alOr(
			alAnd(xaBeLeafRwR5u64aRopP(ref, o0, a), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, b) }),
			func() any {
				return alOr(
					alAnd(xaBeLeafRwR5u64aWopP(ref, o0, a), func() any { return xaBeLeafRwR5u64aRopP(ref, o1, b) }),
					func() any {
						return alOr(
							alAnd(xaBeLeafRwR5u64aRopP(ref, o0, b), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, a) }),
							func() any {
								return alAnd(xaBeLeafRwR5u64aWopP(ref, o0, b), func() any { return xaBeLeafRwR5u64aRopP(ref, o1, a) })
							},
						)
					},
				)
			},
		)
	} else if alEqual(rsym, "rt_div2") {
		if (alEqual(rop, "l.shl") && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ri, 1), 3))) {
			return xaBeLeafRwR5u64aSdivOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(ri, 0)), a, b)
		} else if (alEqual(rop, "l.and") && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ri, 1), -8))) {
			si := xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(ri, 0)), "l.sar")
			k := func() any {
				if (alTruthy(si) &&
					pairp(xaBeLeafRwArg(si, 1)) &&
					alEq(alHead(xaBeLeafRwArg(si, 1)), alSym("imm-i"))) {
					return nth(1, xaBeLeafRwArg(si, 1))
				} else {
					return -1
				}
			}()
			bc := xaBeLeafRwU64Const(ref, b)
			return alAnd(
				si,
				func() any {
					return alAnd(
						bc,
						func() any {
							return alAnd(
								(k >= 1),
								func() any {
									return alAnd(
										(k <= 60),
										func() any {
											return alAnd(
												(nth(1, bc) == xaBeLeafIvPow2(k)),
												func() any {
													return xaBeLeafRwR5u64aWopP(ref, xaBeLeafRwArg(si, 0), a)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when every block in `fblks` contains only pure (or `l.sdiv`/`l.srem` for `rt_div2`) ops and every edge to `jn`
// passes the matching fixnum computation on `(a, b)`.
func xaBeLeafRwR5u64aFblksOkP(ref any, fblks any, jn any, rsym any, a any, b any) any {
	if (fblks == nil) {
		return true
	} else {
		blk := xaBeLeafRwBlk(ref, alHead(fblks))
		return alAnd(
			blk,
			func() any {
				return alAnd(
					xaBeLeafRwR5u64aFisOkP(xaBeLeafRbInsts(blk), alEqual(rsym, "rt_div2")),
					func() any {
						return alAnd(
							xaBeLeafRwR5u64aFrefsOkP(ref, xaBeLeafIvTermRefs(xaBeLeafRbTerm(blk)), jn, rsym, a, b),
							func() any {
								return xaBeLeafRwR5u64aFblksOkP(ref, alTail(fblks), jn, rsym, a, b)
							},
						)
					},
				)
			},
		)
	}
}

func xaBeLeafRwR5u64aFisOkP(is any, divP any) any {
	if (is == nil) {
		return true
	} else if (alTruthy(xaBeLeafRwPureP(alHead(is))) ||
		(alTruthy(divP) &&
			(alEqual(xaBeLeafRwOp(alHead(is)), "l.sdiv") || alEqual(xaBeLeafRwOp(alHead(is)), "l.srem")))) {
		return xaBeLeafRwR5u64aFisOkP(alTail(is), divP)
	} else {
		return nil
	}
}

func xaBeLeafRwR5u64aFrefsOkP(ref any, rs any, jn any, rsym any, a any, b any) any {
	if (rs == nil) {
		return true
	} else if alEqual(nth(1, alHead(rs)), jn) {
		return alAnd(
			pairp(nth(2, alHead(rs))),
			func() any {
				return alAnd(
					(alTail(nth(2, alHead(rs))) == nil),
					func() any {
						return alAnd(
							xaBeLeafRwR5u64aFvalOkP(ref, alHead(nth(2, alHead(rs))), rsym, a, b),
							func() any {
								return xaBeLeafRwR5u64aFrefsOkP(ref, alTail(rs), jn, rsym, a, b)
							},
						)
					},
				)
			},
		)
	} else {
		return xaBeLeafRwR5u64aFrefsOkP(ref, alTail(rs), jn, rsym, a, b)
	}
}

// True when comparison fast arm `fb` contains only pure ops and its `br` condition `fc` matches `rsym` on `(a, b)`.
func xaBeLeafRwR5u64aCmpFbOkP(ref any, fb any, fc any, rsym any, a any, b any) any {
	fci := xaBeLeafRwDinst(ref, xaBeLeafRwVname(fc))
	fop := func() any { if alTruthy(fci) { return xaBeLeafRwOp(fci) }; return "" }()
	exp := xaBeLeafRwR5u64aCmpOp(rsym, nil)
	flp := func() any {
		if alEqual(exp, "l.lt") {
			return "l.gt"
		} else if alEqual(exp, "l.le") {
			return "l.ge"
		} else if alEqual(exp, "l.gt") {
			return "l.lt"
		} else if alEqual(exp, "l.ge") {
			return "l.le"
		} else if alEqual(exp, "l.eq") {
			return "l.eq"
		} else {
			return nil
		}
	}()
	return alAnd(
		fci,
		func() any {
			return alAnd(
				xaBeLeafRwR5u64aFisOkP(xaBeLeafRbInsts(fb), nil),
				func() any {
					return alAnd(
						(xaListLen(xaAirInstArgs(fci)) == 2),
						func() any {
							return func() any {
								o0 := xaBeLeafRwArg(fci, 0)
								o1 := xaBeLeafRwArg(fci, 1)
								return alOr(
									alAnd(
										alEqual(fop, exp),
										func() any {
											return alOr(
												alAnd(xaBeLeafRwR5u64aWopP(ref, o0, a), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, b) }),
												func() any {
													return alAnd(xaBeLeafRwR5u64aRopP(ref, o0, a), func() any { return xaBeLeafRwR5u64aRopP(ref, o1, b) })
												},
											)
										},
									),
									func() any {
										return alAnd(
											alEqual(fop, flp),
											func() any {
												return alOr(
													alAnd(xaBeLeafRwR5u64aWopP(ref, o0, b), func() any { return xaBeLeafRwR5u64aWopP(ref, o1, a) }),
													func() any {
														return alAnd(xaBeLeafRwR5u64aRopP(ref, o0, b), func() any { return xaBeLeafRwR5u64aRopP(ref, o1, a) })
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
		},
	)
}

// Match one 64-bit arithmetic diamond (or post-R1bt straight-line call) at `hn` under `an`, `tch`, and `cm`.
// Returns `(kind sort hn jn-or-inst jp dead-blks a b c-extra)` or nil.
func xaBeLeafRwR5u64aArith(ref any, an any, tch any, cm any, hn any) any {
	hd := xaBeLeafRwR5u64aHead(ref, hn)
	if (hd == nil) {
		return xaBeLeafRwR5u64aSline(ref, an, tch, cm, hn)
	} else {
		fn := nth(0, hd)
		cn := nth(1, hd)
		mv := nth(4, hd)
		cb := xaBeLeafRwBlk(ref, cn)
		csig := xaBeLeafRwR5u64aColdCall(ref, cb)
		rsym := func() any { if alTruthy(csig) { return nth(0, csig) }; return "" }()
		a := func() any { if alTruthy(csig) { return nth(1, csig) }; return nil }()
		b := func() any { if alTruthy(csig) { return nth(2, csig) }; return nil }()
		jn := func() any { if alTruthy(csig) { return nth(3, csig) }; return nil }()
		jb := func() any { if alTruthy(jn) { return xaBeLeafRwBlk(ref, jn) }; return nil }()
		jps := func() any { if alTruthy(jb) { return xaBeLeafRbParams(jb) }; return nil }()
		jp := func() any { if (pairp(jps) && (alTail(jps) == nil) && alEqual(alStr(xaAirVParamType(alHead(jps))), "val")) { return xaAirVParamName(alHead(jps)) }; return nil }()
		fres := func() any {
			if (alTruthy(jp) && alTruthy(xaBeLeafRwR5u64aMvOkP(ref, an, hn, mv, a, b))) {
				return xaBeLeafRwR5u64aFblks(
					ref,
					hn,
					fn,
					cn,
					jn,
					csig,
					[]any{fn},
					alPut(map[any]any{}, fn, true),
					alPut(map[any]any{}, cn, true),
					8,
				)
			} else {
				return nil
			}
		}()
		fblks := func() any { if alTruthy(fres) { return alHead(fres) }; return nil }()
		cblks := func() any { if alTruthy(fres) { return alTail(fres) }; return nil }()
		if ((fres == nil) ||
			(!(alTruthy(xaBeLeafRwR5u64aFblksOkP(ref, fblks, jn, rsym, a, b)))) ||
			(!(alTruthy(xaBeLeafRwR5u64aClosedDiaP(ref, hn, cblks, jn, fblks, cm, xaBeLeafRwR5u64aRsort(ref, rsym, b)))))) {
			if (csig == nil) {
				return xaBeLeafRwR5u64aSline(ref, an, tch, cm, hn)
			} else {
				return nil
			}
		} else {
			dead := xaAppendFast(cblks, fblks)
			au := ((alHas(cm, a) && alEq(alGet(cm, a), alSym("u"))) || (!(xaBeLeafRwR5u64aUconst(ref, a) == nil)))
			bu := (alHas(cm, b) && alEq(alGet(cm, b), alSym("u")))
			as := (alHas(cm, a) && alEq(alGet(cm, a), alSym("s")))
			ar := xaBeLeafRwR5u64aFxRng(an, hn, a)
			br := xaBeLeafRwR5u64aFxRng(an, hn, b)
			ab := xaBeLeafRwR5u64aBig(ref, a)
			bb := xaBeLeafRwR5u64aBig(ref, b)
			bc := xaBeLeafRwU64Const(ref, b)
			if (alEqual(rsym, "rt_div2") && alTruthy(au) && (alTruthy(bu) || alTruthy(br))) {
				return []any{
					alSym("udiv"),
					alSym("u"),
					hn,
					jn,
					jp,
					dead,
					a,
					b,
					alCons(func() any { if alTruthy(bu) { return alSym("u") }; return alSym("fx") }(), true),
				}
			} else if (alEqual(rsym, "rt_sub2") &&
				alTruthy(ar) &&
				alTruthy(bb) &&
				((alHead(ar) - bb) >= 0) &&
				((alTail(ar) - bb) <= alBigInt("18446744073709551615"))) {
				return []any{alSym("usub"), alSym("u"), hn, jn, jp, dead, a, b, bb}
			} else if (alEqual(rsym, "rt_mul2") && alHas(cm, a) && alEq(alGet(cm, a), alSym("u")) && alTruthy(br)) {
				return []any{
					alSym("umul"),
					alSym("u"),
					hn,
					jn,
					jp,
					dead,
					a,
					b,
					func() any { if (alHead(br) >= 0) { return alSym("nn") }; return alSym("chk") }(),
				}
			} else if (alEqual(rsym, "rt_mul2") && alTruthy(bu) && alTruthy(ar)) {
				return []any{
					alSym("umul"),
					alSym("u"),
					hn,
					jn,
					jp,
					dead,
					b,
					a,
					func() any { if (alHead(ar) >= 0) { return alSym("nn") }; return alSym("chk") }(),
				}
			} else if (alEqual(rsym, "rt_add2") && alTruthy(ab) && (ab == -9223372036854775808) && alTruthy(bu)) {
				return []any{alSym("sadd"), alSym("s"), hn, jn, jp, dead, b, a, ab}
			} else if (alEqual(rsym, "rt_add2") &&
				alTruthy(bb) &&
				(bb == -9223372036854775808) &&
				alHas(cm, a) &&
				alEq(alGet(cm, a), alSym("u"))) {
				return []any{alSym("sadd"), alSym("s"), hn, jn, jp, dead, a, b, bb}
			} else if (alEqual(rsym, "rt_sub2") && alTruthy(as) && alTruthy(bc) && (nth(1, bc) == 1)) {
				return []any{alSym("ssub1"), alSym("s"), hn, jn, jp, dead, a, b, 1}
			} else {
				return nil
			}
		}
	}
}

// Map runtime comparison symbol to unsigned or signed AIR-L comparison opcode (nil if unknown).
func xaBeLeafRwR5u64aCmpOp(rsym any, unsP any) any {
	if alEqual(rsym, "rt_b_lt") {
		if alTruthy(unsP) {
			return "l.ult"
		} else {
			return "l.lt"
		}
	} else if alEqual(rsym, "rt_b_le") {
		if alTruthy(unsP) {
			return "l.ule"
		} else {
			return "l.le"
		}
	} else if alEqual(rsym, "rt_b_gt") {
		if alTruthy(unsP) {
			return "l.ugt"
		} else {
			return "l.gt"
		}
	} else if alEqual(rsym, "rt_b_ge") {
		if alTruthy(unsP) {
			return "l.uge"
		} else {
			return "l.ge"
		}
	} else if alEqual(rsym, "rt_b_num_eq") {
		return "l.eq"
	} else {
		return nil
	}
}

// Match one 64-bit unsigned or signed comparison diamond headed by `hn` under `an` and `cm`.
// Returns `(kind lop hn fn cn a b ak bk tref fref rebox-info)` or nil.
func xaBeLeafRwR5u64aCmp(ref any, an any, cm any, hn any) any {
	hd := xaBeLeafRwR5u64aHead(ref, hn)
	if (hd == nil) {
		return nil
	} else {
		fn := nth(0, hd)
		cn := nth(1, hd)
		mv := nth(4, hd)
		fb := xaBeLeafRwBlk(ref, fn)
		cb := xaBeLeafRwBlk(ref, cn)
		if (!(alTruthy(fb) &&
			alTruthy(cb) &&
			(!alTruthy(xaBeLeafRwColdP(fb))) &&
			alTruthy(xaBeLeafRwColdP(cb)) &&
			alTruthy(xaBeLeafRwSingleEntryP(ref, fn, hn, 1)) &&
			alTruthy(xaBeLeafRwSingleEntryP(ref, cn, hn, 2)) &&
			alTruthy(xaBeLeafRwLocalDefsP(ref, fb)) &&
			alTruthy(xaBeLeafRwLocalDefsP(ref, cb)) &&
			alEqual(xaBeLeafRwTop(fb), "br") &&
			alEqual(xaBeLeafRwTop(cb), "br"))) {
			return nil
		} else {
			fta := xaAirTermArgs(xaBeLeafRbTerm(fb))
			cta := xaAirTermArgs(xaBeLeafRbTerm(cb))
			cis := xaBeLeafRbInsts(cb)
			nc := xaListLen(cis)
			i0 := func() any {
				if (nc == 3) {
					return nth(0, cis)
				} else if ((nc == 4) && alEqual(xaBeLeafRwOp(nth(0, cis)), "h.const")) {
					return nth(1, cis)
				} else {
					return nil
				}
			}()
			i1 := func() any {
				if (nc == 3) {
					return nth(1, cis)
				} else if (nc == 4) {
					return nth(2, cis)
				} else {
					return nil
				}
			}()
			i2 := func() any {
				if (nc == 3) {
					return nth(2, cis)
				} else if (nc == 4) {
					return nth(3, cis)
				} else {
					return nil
				}
			}()
			rsym := func() any { if (alTruthy(i0) && (xaListLen(xaAirInstArgs(i0)) == 3)) { return xaBeLeafRwRtSym(i0) }; return "" }()
			okCold := alAnd(
				i0,
				func() any {
					return alAnd(
						alEqual(nth(1, fta), nth(1, cta)),
						func() any {
							return alAnd(
								alEqual(nth(2, fta), nth(2, cta)),
								func() any {
									return alAnd(
										alEqual(xaBeLeafRwOp(i1), "l.val.bits"),
										func() any {
											return alAnd(
												xaBeLeafRwVarP(xaBeLeafRwArg(i1, 0), xaBeLeafRwD0(i0)),
												func() any {
													return alAnd(
														alEqual(xaBeLeafRwOp(i2), "l.ne"),
														func() any {
															return alAnd(
																xaBeLeafRwVarP(xaBeLeafRwArg(i2, 0), xaBeLeafRwD0(i1)),
																func() any {
																	return alAnd(
																		xaBeLeafRwImmP(xaBeLeafRwArg(i2, 1), 7),
																		func() any {
																			return xaBeLeafRwVarP(alHead(cta), xaBeLeafRwD0(i2))
																		},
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
			a := func() any { if alTruthy(okCold) { return xaBeLeafRwVname(xaBeLeafRwArg(i0, 1)) }; return nil }()
			b := func() any { if alTruthy(okCold) { return xaBeLeafRwVname(xaBeLeafRwArg(i0, 2)) }; return nil }()
			if (!(alTruthy(a) &&
				alTruthy(b) &&
				alTruthy(xaBeLeafRwR5u64aCmpOp(rsym, true)) &&
				alTruthy(xaBeLeafRwR5u64aMvOkP(ref, an, hn, mv, a, b)) &&
				alTruthy(xaBeLeafRwR5u64aCmpFbOkP(ref, fb, alHead(fta), rsym, a, b)))) {
				return nil
			} else {
				au := (alHas(cm, a) && alEq(alGet(cm, a), alSym("u")))
				bu := (alHas(cm, b) && alEq(alGet(cm, b), alSym("u")))
				as := (alHas(cm, a) && alEq(alGet(cm, a), alSym("s")))
				bs := (alHas(cm, b) && alEq(alGet(cm, b), alSym("s")))
				ar := xaBeLeafRwR5u64aFxRng(an, hn, a)
				br := xaBeLeafRwR5u64aFxRng(an, hn, b)
				if ((alTruthy(au) || alTruthy(bu)) &&
					(alTruthy(au) || (alTruthy(ar) && (alHead(ar) >= 0))) &&
					(alTruthy(bu) || (alTruthy(br) && (alHead(br) >= 0)))) {
					lop := xaBeLeafRwR5u64aCmpOp(rsym, true)
					rb := func() any {
						if (alTruthy(au) && (!alTruthy(bu)) && alEqual(rsym, "rt_b_ge")) {
							return alCons(alSym("f"), a)
						} else if (alTruthy(au) && (!alTruthy(bu)) && alEqual(rsym, "rt_b_lt")) {
							return alCons(true, a)
						} else {
							return nil
						}
					}()
					return []any{
						alSym("ucmp"),
						lop,
						hn,
						fn,
						cn,
						a,
						b,
						func() any { if alTruthy(au) { return alSym("raw") }; return alSym("fx") }(),
						func() any { if alTruthy(bu) { return alSym("raw") }; return alSym("fx") }(),
						nth(1, fta),
						nth(2, fta),
						rb,
					}
				} else if ((alTruthy(as) || alTruthy(bs)) &&
					(alTruthy(as) || alTruthy(ar)) &&
					(alTruthy(bs) || alTruthy(br))) {
					return []any{
						alSym("scmp"),
						xaBeLeafRwR5u64aCmpOp(rsym, nil),
						hn,
						fn,
						cn,
						a,
						b,
						func() any { if alTruthy(as) { return alSym("raw") }; return alSym("fx") }(),
						func() any { if alTruthy(bs) { return alSym("raw") }; return alSym("fx") }(),
						nth(1, fta),
						nth(2, fta),
						nil,
					}
				} else {
					return nil
				}
			}
		}
	}
}

// Grow candidate `(cm . arith-map)` to a fixpoint over arithmetic diamonds and same-sort non-entry `val` params.
func xaBeLeafRwR5u64aGrow(ref any, an any, tch any, cm any, am any) any {
	r1 := xaBeLeafRwR5u64aGrowAr(ref, an, tch, alGet(ref, "order"), cm, am)
	cm1 := alHead(r1)
	am1 := alTail(r1)
	cm2 := xaBeLeafRwR5u64aGrowPs(ref, alTail(alGet(ref, "order")), cm1)
	if (alLen(cm2) == alLen(cm)) {
		return alCons(cm2, am1)
	} else {
		return xaBeLeafRwR5u64aGrow(ref, an, tch, cm2, am1)
	}
}

func xaBeLeafRwR5u64aGrowAr(ref any, an any, tch any, ns any, cm any, am any) any {
	if (ns == nil) {
		return alCons(cm, am)
	} else {
		m := xaBeLeafRwR5u64aArith(ref, an, tch, cm, alHead(ns))
		if (alTruthy(m) && (!(alHas(cm, nth(4, m))))) {
			return xaBeLeafRwR5u64aGrowAr(
				ref,
				an,
				tch,
				alTail(ns),
				alPut(cm, nth(4, m), nth(1, m)),
				alPut(am, nth(4, m), m),
			)
		} else {
			return xaBeLeafRwR5u64aGrowAr(ref, an, tch, alTail(ns), cm, am)
		}
	}
}

func xaBeLeafRwR5u64aGrowPs(ref any, ns any, cm any) any {
	if (ns == nil) {
		return cm
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		ps := xaBeLeafRbParams(b)
		rs := func() any { if pairp(ps) { return xaBeLeafRwRefsTo(ref, bn) }; return nil }()
		return xaBeLeafRwR5u64aGrowPs(
			ref,
			alTail(ns),
			func() any { if pairp(rs) { return xaBeLeafRwR5u64aGp(ref, ps, 0, rs, cm) }; return cm }(),
		)
	}
}

func xaBeLeafRwR5u64aGp(ref any, ps any, j any, rs any, cm any) any {
	if (ps == nil) {
		return cm
	} else {
		pn := xaAirVParamName(alHead(ps))
		st := func() any { if (alEqual(alStr(xaAirVParamType(alHead(ps))), "val") && (!(alHas(cm, pn)))) { return xaBeLeafRwR5u64aPargsSort(ref, rs, j, cm, nil, nil) }; return nil }()
		return xaBeLeafRwR5u64aGp(
			ref,
			alTail(ps),
			alWrap((j + 1)),
			rs,
			func() any { if alTruthy(st) { return alPut(cm, pn, st) }; return cm }(),
		)
	}
}

func xaBeLeafRwR5u64aPargsSort(ref any, rs any, j any, cm any, cur any, hasCm any) any {
	if (rs == nil) {
		if alTruthy(hasCm) {
			return cur
		} else {
			return nil
		}
	} else {
		a := nth(j, nth(2, alHead(rs)))
		vn := xaBeLeafRwVname(a)
		if (alTruthy(vn) && alHas(cm, vn)) {
			s := alGet(cm, vn)
			if ((cur == nil) || alEq(cur, s)) {
				return xaBeLeafRwR5u64aPargsSort(ref, alTail(rs), j, cm, s, true)
			} else {
				return nil
			}
		} else if (alTruthy(vn) &&
			((cur == nil) || alEq(cur, alSym("s"))) &&
			alTruthy(xaBeLeafRwR5u64aSconst(ref, vn))) {
			return xaBeLeafRwR5u64aPargsSort(ref, alTail(rs), j, cm, alSym("s"), hasCm)
		} else if (alTruthy(vn) &&
			((cur == nil) || alEq(cur, alSym("u"))) &&
			alTruthy(xaBeLeafRwR5u64aUconst(ref, vn))) {
			return xaBeLeafRwR5u64aPargsSort(ref, alTail(rs), j, cm, alSym("u"), hasCm)
		} else {
			return nil
		}
	}
}

// Collect all matched comparison diamonds under `cm`, returning a list of cmp descriptors.
func xaBeLeafRwR5u64aCmps(ref any, an any, cm any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		m := xaBeLeafRwR5u64aCmp(ref, an, cm, alHead(ns))
		return xaBeLeafRwR5u64aCmps(
			ref,
			an,
			cm,
			alTail(ns),
			func() any { if alTruthy(m) { return alCons(m, acc) }; return acc }(),
		)
	}
}

// Build ownership maps `(del-own sl-own hd-own cmp-map)` for matched arith/cmp diamonds: `del-own` holds ONLY deleted
// arm blocks (never head `hn`), `sl-own` holds matched straight-line `call.rt` dsts, `hd-own` holds matched diamond
// heads (for tag-check sweeps only), and `cmp-map` maps deleted `fn`/`cn` blocks to their cmp descriptor.
func xaBeLeafRwR5u64aOwned(am any, ks any, cmps any) any {
	r1 := xaBeLeafRwR5u64aOwnAr(am, ks, map[any]any{}, map[any]any{}, map[any]any{})
	return xaBeLeafRwR5u64aOwnCmp(cmps, nth(0, r1), nth(1, r1), nth(2, r1), map[any]any{})
}

func xaBeLeafRwR5u64aOwnAr(am any, ks any, delm any, slm any, hdm any) any {
	if (ks == nil) {
		return []any{delm, slm, hdm}
	} else {
		d := alGet(am, alHead(ks))
		if (d == nil) {
			return xaBeLeafRwR5u64aOwnAr(am, alTail(ks), delm, slm, hdm)
		} else if (alEq(nth(0, d), alSym("sl-udiv")) ||
			alEq(nth(0, d), alSym("sl-usub")) ||
			alEq(nth(0, d), alSym("sl-sadd"))) {
			return xaBeLeafRwR5u64aOwnAr(am, alTail(ks), delm, alPut(slm, nth(4, d), true), hdm)
		} else {
			return xaBeLeafRwR5u64aOwnAr(
				am,
				alTail(ks),
				xaBeLeafRwSetAdd(delm, nth(5, d)),
				slm,
				alPut(hdm, nth(2, d), true),
			)
		}
	}
}

func xaBeLeafRwR5u64aOwnCmp(cs any, delm any, slm any, hdm any, cmpm any) any {
	if (cs == nil) {
		return []any{delm, slm, hdm, cmpm}
	} else {
		c := alHead(cs)
		return xaBeLeafRwR5u64aOwnCmp(
			alTail(cs),
			alPut(alPut(delm, nth(3, c), true), nth(4, c), true),
			slm,
			alPut(hdm, nth(2, c), true),
			alPut(alPut(cmpm, nth(3, c), c), nth(4, c), c),
		)
	}
}

// True when every occurrence of `v` in `bref = (blk-ref tgt args)` targets either a same-sort param in `cm` or (when
// `rebox-ok` is true) a non-`cm` `val` param that `maybe-rebox` will rebox.
func xaBeLeafRwR5u64aBrefOkP(ref any, cm any, vs any, v any, bref any, reboxOk any) any {
	tb := xaBeLeafRwBlk(ref, nth(1, bref))
	return alAnd(
		tb,
		func() any {
			return xaBeLeafRwR5u64aBargsOkP(cm, vs, v, nth(2, bref), xaBeLeafRbParams(tb), reboxOk)
		},
	)
}

func xaBeLeafRwR5u64aBargsOkP(cm any, vs any, v any, as any, ps any, reboxOk any) any {
	if (as == nil) {
		return true
	} else if (ps == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwVarP(alHead(as), v)) {
		pn := xaAirVParamName(alHead(ps))
		return alAnd(
			alOr(
				(alHas(cm, pn) && alEq(alGet(cm, pn), vs)),
				func() any {
					return alAnd(reboxOk, func() any { return (!(alHas(cm, pn))) })
				},
			),
			func() any {
				return xaBeLeafRwR5u64aBargsOkP(cm, vs, v, alTail(as), alTail(ps), reboxOk)
			},
		)
	} else {
		return xaBeLeafRwR5u64aBargsOkP(cm, vs, v, alTail(as), alTail(ps), reboxOk)
	}
}

// True when terminator `tm` only passes `v` as `blk-ref` edge arguments targeting same-sort params in `cm`.
func xaBeLeafRwR5u64aTermOkP(ref any, cm any, vs any, v any, tm any) any {
	op := alStr(xaAirTermOp(tm))
	return alAnd(
		(!(alEqual(op, "ret"))),
		func() any {
			return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, xaAirTermArgs(tm))
		},
	)
}

func xaBeLeafRwR5u64aTopsOkP(ref any, cm any, vs any, v any, os any) any {
	if (os == nil) {
		return true
	} else if (!pairp(alHead(os))) {
		return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, alTail(os))
	} else if alTruthy(xaBeLeafRwVarP(alHead(os), v)) {
		return nil
	} else if alEq(alHead(alHead(os)), alSym("blk-ref")) {
		return alAnd(
			xaBeLeafRwR5u64aBrefOkP(ref, cm, vs, v, alHead(os), nil),
			func() any {
				return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, alTail(os))
			},
		)
	} else if alEq(alHead(alHead(os)), alSym("sw-arm")) {
		return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, xaAppendFast(alTail(alTail(alHead(os))), alTail(os)))
	} else {
		return xaBeLeafRwR5u64aTopsOkP(ref, cm, vs, v, alTail(os))
	}
}

// True when a `l.and w 7` tag extraction is strictly used by `(l.eq t 0)` in a matched diamond head `hd-own` or an int guard.
func xaBeLeafRwR5u64aTagOkP(ref any, delm any, hdm any, tnm any, ss any) any {
	if (ss == nil) {
		return true
	} else {
		s := alHead(ss)
		bn := nth(0, s)
		kind := nth(1, s)
		i := nth(2, s)
		op := func() any { if alEq(kind, alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		return alAnd(
			alOr(
				alHas(delm, bn),
				func() any {
					return alAnd(
						alEqual(op, "l.eq"),
						func() any {
							return alAnd(
								xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 0),
								func() any {
									return xaBeLeafRwR5u64aEqBrOkP(delm, hdm, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
								},
							)
						},
					)
				},
			),
			func() any {
				return xaBeLeafRwR5u64aTagOkP(ref, delm, hdm, tnm, alTail(ss))
			},
		)
	}
}

func xaBeLeafRwR5u64aEqBrOkP(delm any, hdm any, ss any) any {
	if (ss == nil) {
		return true
	} else if (alHas(delm, nth(0, alHead(ss))) ||
		(alEq(nth(1, alHead(ss)), alSym("term")) && alHas(hdm, nth(0, alHead(ss))))) {
		return xaBeLeafRwR5u64aEqBrOkP(delm, hdm, alTail(ss))
	} else {
		return nil
	}
}

// True when every site of `v` in `cm` is strictly consumed by a deleted arith/cmp arm, a matched straight-line `call.rt`,
// a same-sort param in `cm`, a bounded `maybe-rebox` cmp arm, or an owned tag test / exempt `int` guard on `v`.
func xaBeLeafRwR5u64aUsesOkP(ref any, cm any, own any, v any, ss any) any {
	if (ss == nil) {
		return true
	} else {
		s := alHead(ss)
		bn := nth(0, s)
		kind := nth(1, s)
		i := nth(2, s)
		op := func() any { if alEq(kind, alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		delm := nth(0, own)
		slm := nth(1, own)
		hdm := nth(2, own)
		cmpm := nth(3, own)
		vs := alGet(cm, v)
		return alAnd(
			func() any {
				if (alEq(kind, alSym("term")) && alHas(cmpm, bn)) {
					c := alGet(cmpm, bn)
					rb := nth(11, c)
					return alAnd(
						xaBeLeafRwR5u64aBrefOkP(
							ref,
							cm,
							vs,
							v,
							nth(9, c),
							alAnd(rb, func() any { return (alEq(alHead(rb), true) && alEqual(alTail(rb), v)) }),
						),
						func() any {
							return xaBeLeafRwR5u64aBrefOkP(
								ref,
								cm,
								vs,
								v,
								nth(10, c),
								alAnd(rb, func() any { return (alEq(alHead(rb), alSym("f")) && alEqual(alTail(rb), v)) }),
							)
						},
					)
				} else if alHas(delm, bn) {
					return true
				} else if (alEq(kind, alSym("inst")) && alHas(slm, xaBeLeafRwD0(i))) {
					return true
				} else if (alEq(kind, alSym("inst")) && alEqual(op, "l.val.bits")) {
					return xaBeLeafRwR5u64aWOkP(ref, delm, hdm, xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
				} else if alEq(kind, alSym("term")) {
					return xaBeLeafRwR5u64aTermOkP(ref, cm, vs, v, i)
				} else {
					return nil
				}
			}(),
			func() any {
				return xaBeLeafRwR5u64aUsesOkP(ref, cm, own, v, alTail(ss))
			},
		)
	}
}

func xaBeLeafRwR5u64aWOkP(ref any, delm any, hdm any, w any, ss any) any {
	if (ss == nil) {
		return true
	} else {
		s := alHead(ss)
		bn := nth(0, s)
		kind := nth(1, s)
		i := nth(2, s)
		op := func() any { if alEq(kind, alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		return alAnd(
			alOr(
				alHas(delm, bn),
				func() any {
					return alOr(
						alAnd(
							alEqual(op, "l.and"),
							func() any {
								return alAnd(
									xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 7),
									func() any {
										return alOr(
											(!(xaBeLeafRwIntGuard(ref, w) == nil)),
											func() any {
												return xaBeLeafRwR5u64aTagOkP(ref, delm, hdm, xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
											},
										)
									},
								)
							},
						),
						func() any {
							return alAnd(
								alEqual(op, "l.or"),
								func() any {
									return xaBeLeafRwR5u64aOrOkP(ref, delm, hdm, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
								},
							)
						},
					)
				},
			),
			func() any {
				return xaBeLeafRwR5u64aWOkP(ref, delm, hdm, w, alTail(ss))
			},
		)
	}
}

func xaBeLeafRwR5u64aOrOkP(ref any, delm any, hdm any, ss any) any {
	if (ss == nil) {
		return true
	} else {
		s := alHead(ss)
		bn := nth(0, s)
		kind := nth(1, s)
		i := nth(2, s)
		op := func() any { if alEq(kind, alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		return alAnd(
			alOr(
				alHas(delm, bn),
				func() any {
					return alAnd(
						alEqual(op, "l.and"),
						func() any {
							return alAnd(
								xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 7),
								func() any {
									return xaBeLeafRwR5u64aTagOkP(ref, delm, hdm, xaBeLeafRwD0(i), xaBeLeafRwSites(ref, xaBeLeafRwD0(i)))
								},
							)
						},
					)
				},
			),
			func() any {
				return xaBeLeafRwR5u64aOrOkP(ref, delm, hdm, alTail(ss))
			},
		)
	}
}

// Prune `cm` to the greatest closed subset whose producers and consumers are all admitted.
func xaBeLeafRwR5u64aPrune(ref any, an any, tch any, cm any, am any) any {
	cmps := xaBeLeafRwR5u64aCmps(ref, an, cm, alGet(ref, "order"), nil)
	own := xaBeLeafRwR5u64aOwned(am, mapKeys(cm), cmps)
	cm1 := xaBeLeafRwR5u64aKeep(ref, an, tch, cm, am, own, mapKeys(cm), map[any]any{})
	if (alLen(cm1) == alLen(cm)) {
		return []any{cm1, am, cmps}
	} else {
		return xaBeLeafRwR5u64aPrune(ref, an, tch, cm1, am)
	}
}

func xaBeLeafRwR5u64aKeep(ref any, an any, tch any, cm any, am any, own any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		v := alHead(ks)
		prodOk := func() any {
			if alHas(am, v) {
				return (!(xaBeLeafRwR5u64aArith(ref, an, tch, alDel(cm, v), nth(2, alGet(am, v))) == nil))
			} else {
				d := xaBeLeafRwDef(ref, v)
				b := func() any { if (alTruthy(d) && alEq(alTail(d), alSym("param"))) { return xaBeLeafRwBlk(ref, alHead(d)) }; return nil }()
				j := func() any { if alTruthy(b) { return xaBeLeafRwPidx(xaBeLeafRbParams(b), v, 0) }; return nil }()
				return alAnd(
					j,
					func() any {
						return alEq(xaBeLeafRwR5u64aPargsSort(ref, xaBeLeafRwRefsTo(ref, alHead(d)), j, cm, nil, nil), alGet(cm, v))
					},
				)
			}
		}()
		return xaBeLeafRwR5u64aKeep(
			ref,
			an,
			tch,
			cm,
			am,
			own,
			alTail(ks),
			func() any {
				if (alTruthy(prodOk) &&
					alTruthy(xaBeLeafRwR5u64aUsesOkP(ref, cm, own, v, xaBeLeafRwSites(ref, v)))) {
					return alPut(acc, v, alGet(cm, v))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Emit raw `i64` operand for `n` in `cm` (or static BigInt, or `fx` via `l.val.bits`+`l.sar 3`): returns `(ref op insts)`.
func xaBeLeafRwR5u64aRaw(ref any, pfx any, n any, kind any) any {
	if alEq(kind, alSym("raw")) {
		return []any{ref, []any{alSym("var"), n}, nil}
	} else if alEq(kind, alSym("uconst")) {
		return []any{ref, xaBeLeafRwR5u64aImm(xaBeLeafRwR5u64aUconst(ref, n)), nil}
	} else if alEq(kind, alSym("sconst")) {
		return []any{ref, xaBeLeafRwR5u64aImm(xaBeLeafRwR5u64aSconst(ref, n)), nil}
	} else {
		fr := xaBeLeafRwFreshes(ref, []any{alCat(pfx, "_w"), alCat(pfx, "_u")}, nil)
		wn := nth(0, alHead(fr))
		un := nth(1, alHead(fr))
		return []any{
			alTail(fr),
			[]any{alSym("var"), un},
			[]any{
				xaBeLeafRwMk(wn, "i64", "l.val.bits", []any{[]any{alSym("var"), n}}),
				xaBeLeafRwMk(un, "i64", "l.sar", []any{[]any{alSym("var"), wn}, []any{alSym("imm-i"), 3}}),
			},
		}
	}
}

// Rewrite all matched comparison diamonds `cmps` (inserting bounded `< fx` fixnum rebox trampoline when needed).
func xaBeLeafRwR5u64aApplyCmps(ref any, cm any, cmps any) any {
	if (cmps == nil) {
		return ref
	} else {
		c := alHead(cmps)
		lop := nth(1, c)
		hn := nth(2, c)
		fn := nth(3, c)
		cn := nth(4, c)
		a := nth(5, c)
		b := nth(6, c)
		ak := nth(7, c)
		bk := nth(8, c)
		tr0 := nth(9, c)
		fr0 := nth(10, c)
		rb := nth(11, c)
		hb := xaBeLeafRwBlk(ref, hn)
		if (hb == nil) {
			return xaBeLeafRwR5u64aApplyCmps(ref, cm, alTail(cmps))
		} else {
			ra := xaBeLeafRwR5u64aRaw(ref, alCat(hn, "_ca"), a, ak)
			rb0 := xaBeLeafRwR5u64aRaw(nth(0, ra), alCat(hn, "_cb"), b, bk)
			fr1 := xaBeLeafRwFresh(nth(0, rb0), alCat(hn, "_cc"))
			cnm := alHead(fr1)
			r0 := alTail(fr1)
			is := xaAppendFast(
				nth(2, ra),
				xaAppendFast(nth(2, rb0), []any{xaBeLeafRwMk(cnm, "b1", lop, []any{nth(1, ra), nth(1, rb0)})}),
			)
			trRb := xaBeLeafRwR5u64aMaybeRebox(
				r0,
				cm,
				hn,
				tr0,
				func() any { if (alTruthy(rb) && alEq(alHead(rb), true)) { return alTail(rb) }; return nil }(),
			)
			frRb := xaBeLeafRwR5u64aMaybeRebox(
				alHead(trRb),
				cm,
				hn,
				fr0,
				func() any { if (alTruthy(rb) && alEq(alHead(rb), alSym("f"))) { return alTail(rb) }; return nil }(),
			)
			r1 := xaBeLeafRwPutBlk(
				alHead(frRb),
				xaBeLeafRbMk(
					hn,
					xaBeLeafRbParams(hb),
					xaAppendFast(xaBeLeafRbInsts(hb), is),
					xaAirMkTerm("br", []any{[]any{alSym("var"), cnm}, alTail(trRb), alTail(frRb)}, nil, nil),
					xaBeLeafRbAttrs(hb),
				),
			)
			r2 := xaBeLeafRwRmBlks(r1, []any{fn, cn})
			return xaBeLeafRwR5u64aApplyCmps(r2, cm, alTail(cmps))
		}
	}
}

func xaBeLeafRwR5u64aMaybeRebox(ref any, cm any, hn any, bref any, uv any) any {
	tb := func() any { if alTruthy(uv) { return xaBeLeafRwBlk(ref, nth(1, bref)) }; return nil }()
	ps := func() any { if alTruthy(tb) { return xaBeLeafRbParams(tb) }; return nil }()
	if ((uv == nil) || (!(alTruthy(xaBeLeafRwR5u64aNeedsReboxP(cm, nth(2, bref), ps, uv))))) {
		return alCons(ref, bref)
	} else {
		fr := xaBeLeafRwFreshes(ref, []any{alCat(hn, "_rbx"), alCat(hn, "_rbs"), alCat(hn, "_rbf")}, nil)
		rbn := nth(0, alHead(fr))
		sh := nth(1, alHead(fr))
		fx_2 := nth(2, alHead(fr))
		nargs := xaBeLeafRwR5u64aSubstAs(cm, nth(2, bref), ps, uv, []any{alSym("var"), fx_2}, nil)
		rblk := xaBeLeafRbMk(
			rbn,
			nil,
			[]any{
				xaBeLeafRwMk(sh, "i64", "l.shl", []any{[]any{alSym("var"), uv}, []any{alSym("imm-i"), 3}}),
				xaBeLeafRwMk(fx_2, "val", "l.fix.word", []any{[]any{alSym("var"), sh}}),
			},
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), nth(1, bref), nargs}}, nil, nil),
			nil,
		)
		r1 := xaBeLeafRwLog(xaBeLeafRwAddBlk(alTail(fr), hn, rblk), []any{alSym("r6ok"), rbn})
		return alCons(r1, []any{alSym("blk-ref"), rbn, nil})
	}
}

func xaBeLeafRwR5u64aNeedsReboxP(cm any, as any, ps any, v any) any {
	if ((as == nil) || (ps == nil)) {
		return nil
	} else if (alTruthy(xaBeLeafRwVarP(alHead(as), v)) && (!(alHas(cm, xaAirVParamName(alHead(ps)))))) {
		return true
	} else {
		return xaBeLeafRwR5u64aNeedsReboxP(cm, alTail(as), alTail(ps), v)
	}
}

func xaBeLeafRwR5u64aSubstAs(cm any, as any, ps any, v any, rep any, acc any) any {
	if ((as == nil) || (ps == nil)) {
		return xaRevPrepend(acc, as)
	} else {
		hit := alAnd(
			xaBeLeafRwVarP(alHead(as), v),
			func() any {
				return (!(alHas(cm, xaAirVParamName(alHead(ps)))))
			},
		)
		return xaBeLeafRwR5u64aSubstAs(
			cm,
			alTail(as),
			alTail(ps),
			v,
			rep,
			alCons(func() any { if alTruthy(hit) { return rep }; return alHead(as) }(), acc),
		)
	}
}

// Rewrite all matched arithmetic diamonds in `am` whose destination `jp` survived in `cm`.
func xaBeLeafRwR5u64aApplyAr(ref any, cm any, am any, ks any) any {
	if (ks == nil) {
		return ref
	} else {
		d := alGet(am, alHead(ks))
		if (d == nil) {
			return xaBeLeafRwR5u64aApplyAr(ref, cm, am, alTail(ks))
		} else {
			return xaBeLeafRwR5u64aApplyAr(xaBeLeafRwR5u64aOneAr(ref, cm, d), cm, am, alTail(ks))
		}
	}
}

func xaBeLeafRwR5u64aOneAr(ref any, cm any, d any) any {
	kind := nth(0, d)
	hn := nth(2, d)
	jn := nth(3, d)
	jp := nth(4, d)
	dead := nth(5, d)
	a := nth(6, d)
	b := nth(7, d)
	ex := nth(8, d)
	hb := xaBeLeafRwBlk(ref, hn)
	if (hb == nil) {
		return ref
	} else if (alEq(kind, alSym("sl-udiv")) || alEq(kind, alSym("sl-usub")) || alEq(kind, alSym("sl-sadd"))) {
		return xaBeLeafRwR5u64aOneSl(ref, cm, kind, hn, jn, jp, a, b, ex, hb)
	} else if alEq(kind, alSym("udiv")) {
		bk := alHead(ex)
		needG := alTail(ex)
		ra := xaBeLeafRwR5u64aRaw(
			ref,
			alCat(hn, "_da"),
			a,
			func() any { if alHas(cm, a) { return alSym("raw") }; return alSym("uconst") }(),
		)
		rb := xaBeLeafRwR5u64aRaw(
			nth(0, ra),
			alCat(hn, "_db"),
			b,
			func() any { if alEq(bk, alSym("u")) { return alSym("raw") }; return alSym("fx") }(),
		)
		if (!alTruthy(needG)) {
			fr := xaBeLeafRwFresh(nth(0, rb), alCat(hn, "_dv"))
			dn := alHead(fr)
			is := xaAppendFast(
				nth(2, ra),
				xaAppendFast(
					nth(2, rb),
					[]any{xaBeLeafRwMk(dn, "i64", "l.udiv", []any{nth(1, ra), nth(1, rb)})},
				),
			)
			r1 := xaBeLeafRwPutBlk(
				alTail(fr),
				xaBeLeafRbMk(
					hn,
					xaBeLeafRbParams(hb),
					xaAppendFast(xaBeLeafRbInsts(hb), is),
					xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), jn, []any{[]any{alSym("var"), dn}}}},
						nil,
						nil,
					),
					xaBeLeafRbAttrs(hb),
				),
			)
			return xaBeLeafRwLog(
				xaBeLeafRwRmBlks(r1, dead),
				[]any{alSym("r5u64add"), hn, dn, "l.udiv", alSym("add")},
			)
		} else {
			fr := xaBeLeafRwFreshes(
				nth(0, rb),
				[]any{alCat(hn, "_dc"), alCat(hn, "_dv"), alCat(hn, "_dok"), alCat(hn, "_dbl")},
				nil,
			)
			dc := nth(0, alHead(fr))
			dn := nth(1, alHead(fr))
			okn := nth(2, alHead(fr))
			bln := nth(3, alHead(fr))
			his := xaAppendFast(
				nth(2, ra),
				xaAppendFast(
					nth(2, rb),
					[]any{
						xaBeLeafRwMk(
							dc,
							"b1",
							func() any { if alEq(bk, alSym("u")) { return "l.ne" }; return "l.gt" }(),
							[]any{nth(1, rb), []any{alSym("imm-i"), 0}},
						),
					},
				),
			)
			r1 := xaBeLeafRwPutBlk(
				alTail(fr),
				xaBeLeafRbMk(
					hn,
					xaBeLeafRbParams(hb),
					xaAppendFast(xaBeLeafRbInsts(hb), his),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), dc},
							[]any{alSym("blk-ref"), okn, nil},
							[]any{alSym("blk-ref"), bln, nil},
						},
						nil,
						nil,
					),
					xaBeLeafRbAttrs(hb),
				),
			)
			okb := xaBeLeafRbMk(
				okn,
				nil,
				[]any{xaBeLeafRwMk(dn, "i64", "l.udiv", []any{nth(1, ra), nth(1, rb)})},
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), jn, []any{[]any{alSym("var"), dn}}}},
					nil,
					nil,
				),
				nil,
			)
			blb := xaBeLeafRbMk(bln, nil, nil, xaBeLeafRwBailTerm(), []any{"cold"})
			r2 := xaBeLeafRwLog(
				xaBeLeafRwAddBlk(
					xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, okb), []any{alSym("r6ok"), okn}),
					okn,
					blb,
				),
				[]any{alSym("r8"), bln},
			)
			return xaBeLeafRwLog(
				xaBeLeafRwRmBlks(r2, dead),
				[]any{alSym("r5u64add"), okn, dn, "l.udiv", alSym("add")},
			)
		}
	} else if alEq(kind, alSym("usub")) {
		ra := xaBeLeafRwR5u64aRaw(ref, alCat(hn, "_sa"), a, alSym("fx"))
		fr := xaBeLeafRwFresh(nth(0, ra), alCat(hn, "_sb"))
		dn := alHead(fr)
		is := xaAppendFast(
			nth(2, ra),
			[]any{xaBeLeafRwMk(dn, "i64", "l.sub", []any{nth(1, ra), xaBeLeafRwR5u64aImm(ex)})},
		)
		r1 := xaBeLeafRwPutBlk(
			alTail(fr),
			xaBeLeafRbMk(
				hn,
				xaBeLeafRbParams(hb),
				xaAppendFast(xaBeLeafRbInsts(hb), is),
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), jn, []any{[]any{alSym("var"), dn}}}},
					nil,
					nil,
				),
				xaBeLeafRbAttrs(hb),
			),
		)
		return xaBeLeafRwRmBlks(r1, dead)
	} else if alEq(kind, alSym("sadd")) {
		fr := xaBeLeafRwFresh(ref, alCat(hn, "_ad"))
		dn := alHead(fr)
		is := []any{xaBeLeafRwMk(dn, "i64", "l.add", []any{xaBeLeafRwR5u64aImm(ex), []any{alSym("var"), a}})}
		r1 := xaBeLeafRwPutBlk(
			alTail(fr),
			xaBeLeafRbMk(
				hn,
				xaBeLeafRbParams(hb),
				xaAppendFast(xaBeLeafRbInsts(hb), is),
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), jn, []any{[]any{alSym("var"), dn}}}},
					nil,
					nil,
				),
				xaBeLeafRbAttrs(hb),
			),
		)
		return xaBeLeafRwRmBlks(r1, dead)
	} else if alEq(kind, alSym("umul")) {
		rb := xaBeLeafRwR5u64aRaw(ref, alCat(hn, "_mb"), b, alSym("fx"))
		fr := xaBeLeafRwFreshes(
			nth(0, rb),
			[]any{
				alCat(hn, "_mh"),
				alCat(hn, "_mc"),
				alCat(hn, "_mg"),
				alCat(hn, "_mp"),
				alCat(hn, "_mok1"),
				alCat(hn, "_mok"),
				alCat(hn, "_mbl"),
			},
			nil,
		)
		mh := nth(0, alHead(fr))
		mc := nth(1, alHead(fr))
		mg := nth(2, alHead(fr))
		mp := nth(3, alHead(fr))
		ok1 := nth(4, alHead(fr))
		okn := nth(5, alHead(fr))
		bln := nth(6, alHead(fr))
		blb := xaBeLeafRbMk(bln, nil, nil, xaBeLeafRwBailTerm(), []any{"cold"})
		okb := xaBeLeafRbMk(
			okn,
			nil,
			[]any{xaBeLeafRwMk(mp, "i64", "l.mul", []any{[]any{alSym("var"), a}, nth(1, rb)})},
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), jn, []any{[]any{alSym("var"), mp}}}},
				nil,
				nil,
			),
			nil,
		)
		if alEq(ex, alSym("chk")) {
			his := xaAppendFast(
				nth(2, rb),
				[]any{xaBeLeafRwMk(mg, "b1", "l.ge", []any{nth(1, rb), []any{alSym("imm-i"), 0}})},
			)
			r1 := xaBeLeafRwPutBlk(
				alTail(fr),
				xaBeLeafRbMk(
					hn,
					xaBeLeafRbParams(hb),
					xaAppendFast(xaBeLeafRbInsts(hb), his),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), mg},
							[]any{alSym("blk-ref"), ok1, nil},
							[]any{alSym("blk-ref"), bln, nil},
						},
						nil,
						nil,
					),
					xaBeLeafRbAttrs(hb),
				),
			)
			o1b := xaBeLeafRbMk(
				ok1,
				nil,
				[]any{
					xaBeLeafRwMk(mh, "i64", "l.umulh", []any{[]any{alSym("var"), a}, nth(1, rb)}),
					xaBeLeafRwMk(mc, "b1", "l.eq", []any{[]any{alSym("var"), mh}, []any{alSym("imm-i"), 0}}),
				},
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), mc},
						[]any{alSym("blk-ref"), okn, nil},
						[]any{alSym("blk-ref"), bln, nil},
					},
					nil,
					nil,
				),
				nil,
			)
			r2 := xaBeLeafRwLog(
				xaBeLeafRwAddBlk(
					xaBeLeafRwLog(
						xaBeLeafRwAddBlk(
							xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, o1b), []any{alSym("r6ok"), ok1}),
							ok1,
							okb,
						),
						[]any{alSym("r6ok"), okn},
					),
					okn,
					blb,
				),
				[]any{alSym("r8"), bln},
			)
			return xaBeLeafRwRmBlks(r2, dead)
		} else {
			his := xaAppendFast(
				nth(2, rb),
				[]any{
					xaBeLeafRwMk(mh, "i64", "l.umulh", []any{[]any{alSym("var"), a}, nth(1, rb)}),
					xaBeLeafRwMk(mc, "b1", "l.eq", []any{[]any{alSym("var"), mh}, []any{alSym("imm-i"), 0}}),
				},
			)
			r1 := xaBeLeafRwPutBlk(
				alTail(fr),
				xaBeLeafRbMk(
					hn,
					xaBeLeafRbParams(hb),
					xaAppendFast(xaBeLeafRbInsts(hb), his),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), mc},
							[]any{alSym("blk-ref"), okn, nil},
							[]any{alSym("blk-ref"), bln, nil},
						},
						nil,
						nil,
					),
					xaBeLeafRbAttrs(hb),
				),
			)
			r2 := xaBeLeafRwLog(
				xaBeLeafRwAddBlk(
					xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, okb), []any{alSym("r6ok"), okn}),
					okn,
					blb,
				),
				[]any{alSym("r8"), bln},
			)
			return xaBeLeafRwRmBlks(r2, dead)
		}
	} else if alEq(kind, alSym("ssub1")) {
		fr := xaBeLeafRwFreshes(
			ref,
			[]any{alCat(hn, "_sd"), alCat(hn, "_so"), alCat(hn, "_sok"), alCat(hn, "_sbl")},
			nil,
		)
		sd := nth(0, alHead(fr))
		so := nth(1, alHead(fr))
		okn := nth(2, alHead(fr))
		bln := nth(3, alHead(fr))
		oi := xaAirMkInst(
			[]any{[]any{sd, "i64"}, []any{so, "b1"}},
			"l.sub.ovf",
			[]any{[]any{alSym("var"), a}, []any{alSym("imm-i"), 1}},
			nil,
			nil,
			nil,
		)
		r1 := xaBeLeafRwPutBlk(
			alTail(fr),
			xaBeLeafRbMk(
				hn,
				xaBeLeafRbParams(hb),
				xaAppendFast(xaBeLeafRbInsts(hb), []any{oi}),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), so},
						[]any{alSym("blk-ref"), bln, nil},
						[]any{alSym("blk-ref"), okn, nil},
					},
					nil,
					nil,
				),
				xaBeLeafRbAttrs(hb),
			),
		)
		okb := xaBeLeafRbMk(
			okn,
			nil,
			nil,
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), jn, []any{[]any{alSym("var"), sd}}}},
				nil,
				nil,
			),
			nil,
		)
		blb := xaBeLeafRbMk(bln, nil, nil, xaBeLeafRwBailTerm(), []any{"cold"})
		r2 := xaBeLeafRwLog(
			xaBeLeafRwAddBlk(
				xaBeLeafRwLog(xaBeLeafRwAddBlk(r1, hn, okb), []any{alSym("r6ok"), okn}),
				okn,
				blb,
			),
			[]any{alSym("r8"), bln},
		)
		return xaBeLeafRwRmBlks(r2, dead)
	} else {
		return ref
	}
}

// Rewrite one straight-line (post-R1bt) `call.rt` (`sl-udiv`/`sl-usub`/`sl-sadd`) in its current defining block,
// replacing `call-inst` in place (or splitting the block with an `R9g`-logged W2 nonzero bail guard for `sl-udiv`).
func xaBeLeafRwR5u64aOneSl(ref any, cm any, kind any, _hn any, callI any, jp any, a any, b any, ex any, _hb any) any {
	df := xaBeLeafRwDef(ref, jp)
	hn := func() any { if (alTruthy(df) && (!(alEq(alTail(df), alSym("param"))))) { return alHead(df) }; return nil }()
	hb := func() any { if alTruthy(hn) { return xaBeLeafRwBlk(ref, hn) }; return nil }()
	sp := func() any { if alTruthy(hb) { return xaBeLeafRwR9gSplit(xaBeLeafRbInsts(hb), callI, nil) }; return nil }()
	if (sp == nil) {
		return ref
	} else {
		pre := alHead(sp)
		post := alTail(alTail(sp))
		if alEq(kind, alSym("sl-usub")) {
			r0 := xaBeLeafRwLog(ref, []any{alSym("r5u64a"), hn, jp, "call.rt"})
			ra := xaBeLeafRwR5u64aRaw(r0, alCat(hn, "_sa"), a, alSym("fx"))
			ni := xaBeLeafRwMk(jp, "i64", "l.sub", []any{nth(1, ra), xaBeLeafRwR5u64aImm(ex)})
			return xaBeLeafRwPutBlk(
				nth(0, ra),
				xaBeLeafRbMk(
					hn,
					xaBeLeafRbParams(hb),
					xaAppendFast(pre, xaAppendFast(nth(2, ra), alCons(ni, post))),
					xaBeLeafRbTerm(hb),
					xaBeLeafRbAttrs(hb),
				),
			)
		} else if alEq(kind, alSym("sl-sadd")) {
			r0 := xaBeLeafRwLog(ref, []any{alSym("r5u64a"), hn, jp, "call.rt"})
			ni := xaBeLeafRwMk(jp, "i64", "l.add", []any{xaBeLeafRwR5u64aImm(ex), []any{alSym("var"), a}})
			return xaBeLeafRwPutBlk(
				r0,
				xaBeLeafRbMk(
					hn,
					xaBeLeafRbParams(hb),
					xaAppendFast(pre, alCons(ni, post)),
					xaBeLeafRbTerm(hb),
					xaBeLeafRbAttrs(hb),
				),
			)
		} else if alEq(kind, alSym("sl-udiv")) {
			bk := alHead(ex)
			needG := alTail(ex)
			ra := xaBeLeafRwR5u64aRaw(
				ref,
				alCat(hn, "_da"),
				a,
				func() any { if alHas(cm, a) { return alSym("raw") }; return alSym("uconst") }(),
			)
			rb := xaBeLeafRwR5u64aRaw(
				nth(0, ra),
				alCat(hn, "_db"),
				b,
				func() any { if alEq(bk, alSym("u")) { return alSym("raw") }; return alSym("fx") }(),
			)
			ni := xaBeLeafRwMk(jp, "i64", "l.udiv", []any{nth(1, ra), nth(1, rb)})
			if (!alTruthy(needG)) {
				return xaBeLeafRwLog(
					xaBeLeafRwLog(
						xaBeLeafRwPutBlk(
							nth(0, rb),
							xaBeLeafRbMk(
								hn,
								xaBeLeafRbParams(hb),
								xaAppendFast(pre, xaAppendFast(nth(2, ra), xaAppendFast(nth(2, rb), alCons(ni, post)))),
								xaBeLeafRbTerm(hb),
								xaBeLeafRbAttrs(hb),
							),
						),
						[]any{alSym("r5u64a"), hn, jp, "call.rt"},
					),
					[]any{alSym("r5u64add"), hn, jp, "l.udiv", alSym("add")},
				)
			} else {
				fr := xaBeLeafRwFreshes(
					nth(0, rb),
					[]any{alCat(hn, "_dc"), alCat(hn, "_dok"), alCat(hn, "_dbl")},
					nil,
				)
				dc := nth(0, alHead(fr))
				okn := nth(1, alHead(fr))
				bln := nth(2, alHead(fr))
				his := xaAppendFast(
					pre,
					xaAppendFast(
						nth(2, ra),
						xaAppendFast(
							nth(2, rb),
							[]any{
								xaBeLeafRwMk(
									dc,
									"b1",
									func() any { if alEq(bk, alSym("u")) { return "l.ne" }; return "l.gt" }(),
									[]any{nth(1, rb), []any{alSym("imm-i"), 0}},
								),
							},
						),
					),
				)
				r1 := xaBeLeafRwPutBlk(
					alTail(fr),
					xaBeLeafRbMk(
						hn,
						xaBeLeafRbParams(hb),
						his,
						xaAirMkTerm(
							"br",
							[]any{
								[]any{alSym("var"), dc},
								[]any{alSym("blk-ref"), okn, nil},
								[]any{alSym("blk-ref"), bln, nil},
							},
							nil,
							nil,
						),
						xaBeLeafRbAttrs(hb),
					),
				)
				okb := xaBeLeafRbMk(okn, nil, alCons(ni, post), xaBeLeafRbTerm(hb), nil)
				blb := xaBeLeafRbMk(bln, nil, nil, xaBeLeafRwBailTerm(), []any{"cold"})
				r2 := xaBeLeafRwLog(
					xaBeLeafRwAddBlk(xaBeLeafRwAddBlk(r1, hn, okb), okn, blb),
					[]any{alSym("r9g"), hn, okn, bln, jp},
				)
				return xaBeLeafRwLog(
					xaBeLeafRwLog(r2, []any{alSym("r5u64a"), okn, jp, "call.rt"}),
					[]any{alSym("r5u64add"), okn, jp, "l.udiv", alSym("add")},
				)
			}
		} else {
			return ref
		}
	}
}

// Rewrite static BigInt edge arguments targeting `cm` params to `(imm-i word64)` and retype all `cm` params to `i64`.
func xaBeLeafRwR5u64aEdges(ref any, cm any, ns any) any {
	if (ns == nil) {
		return ref
	} else {
		bn := alHead(ns)
		tm := xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn))
		ntm := xaAirMkTerm(
			xaAirTermOp(tm),
			xaBeLeafRwR5u64aEops(ref, cm, xaAirTermArgs(tm), nil),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
		return xaBeLeafRwR5u64aEdges(xaBeLeafRwSetTerm(ref, bn, ntm), cm, alTail(ns))
	}
}

func xaBeLeafRwR5u64aEops(ref any, cm any, os any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if (pairp(alHead(os)) && alEq(alHead(alHead(os)), alSym("blk-ref"))) {
		b := xaBeLeafRwBlk(ref, nth(1, alHead(os)))
		return xaBeLeafRwR5u64aEops(
			ref,
			cm,
			alTail(os),
			alCons([]any{
				alSym("blk-ref"),
				nth(1, alHead(os)),
				xaBeLeafRwR5u64aEargs(ref, cm, nth(2, alHead(os)), xaBeLeafRbParams(b), nil),
			}, acc),
		)
	} else {
		return xaBeLeafRwR5u64aEops(ref, cm, alTail(os), alCons(alHead(os), acc))
	}
}

func xaBeLeafRwR5u64aEargs(ref any, cm any, as any, ps any, acc any) any {
	if ((as == nil) || (ps == nil)) {
		return reverse(acc)
	} else {
		a := alHead(as)
		pn := xaAirVParamName(alHead(ps))
		vn := func() any { if alHas(cm, pn) { return xaBeLeafRwVname(a) }; return nil }()
		bv := func() any { if (alTruthy(vn) && (!(alHas(cm, vn)))) { return xaBeLeafRwR5u64aBig(ref, vn) }; return nil }()
		return xaBeLeafRwR5u64aEargs(
			ref,
			cm,
			alTail(as),
			alTail(ps),
			alCons(func() any { if alTruthy(bv) { return xaBeLeafRwR5u64aImm(bv) }; return a }(), acc),
		)
	}
}

func xaBeLeafRwR5u64aRetype(ref any, ks any) any {
	if (ks == nil) {
		return ref
	} else {
		d := xaBeLeafRwDef(ref, alHead(ks))
		return xaBeLeafRwR5u64aRetype(
			func() any { if (alTruthy(d) && alEq(alTail(d), alSym("param"))) { return xaBeLeafRwRetypeParam(ref, alHead(ks), "i64") }; return ref }(),
			alTail(ks),
		)
	}
}

// Fold exempt `int` guards on every `v` in `ks`.
func xaBeLeafRwR5u64aGuards(ref any, ks any) any {
	if (ks == nil) {
		return ref
	} else {
		ws := xaBeLeafRwR5u64Words(xaBeLeafRwSites(ref, alHead(ks)), nil)
		gs := xaBeLeafRwR5u64Guards(ref, ws, nil)
		return xaBeLeafRwR5u64aGuards(xaBeLeafRwFoldGuards(ref, gs), alTail(ks))
	}
}

// Sweep dead `l.val.bits` -> `l.or` -> `l.and` -> `l.eq` tag tests left behind by rewritten diamonds for `ks`.
func xaBeLeafRwR5u64aSweep(ref any, ks any) any {
	ws := xaBeLeafRwR5u64aAllWords(ref, ks, nil)
	ors := xaBeLeafRwR5u64aOpUses(ref, ws, "l.or", nil)
	ands := xaBeLeafRwR5u64aOpUses(ref, xaAppendFast(ors, ws), "l.and", nil)
	eqs := xaBeLeafRwR5u64aOpUses(ref, ands, "l.eq", nil)
	return xaBeLeafRwSweep(ref, xaAppendFast(eqs, xaAppendFast(ands, xaAppendFast(ors, ws))))
}

func xaBeLeafRwR5u64aAllWords(ref any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaBeLeafRwR5u64aAllWords(
			ref,
			alTail(ks),
			xaBeLeafRwR5u64Words(xaBeLeafRwSites(ref, alHead(ks)), acc),
		)
	}
}

func xaBeLeafRwR5u64aOpUses(ref any, vs any, op any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		return xaBeLeafRwR5u64aOpUses(
			ref,
			alTail(vs),
			op,
			xaBeLeafRwR5u64aOuSs(xaBeLeafRwSites(ref, alHead(vs)), op, acc),
		)
	}
}

func xaBeLeafRwR5u64aOuSs(ss any, op any, acc any) any {
	if (ss == nil) {
		return acc
	} else if (alEq(nth(1, alHead(ss)), alSym("inst")) && alEqual(xaBeLeafRwOp(nth(2, alHead(ss))), op)) {
		d := xaBeLeafRwD0(nth(2, alHead(ss)))
		return xaBeLeafRwR5u64aOuSs(
			alTail(ss),
			op,
			func() any { if alTruthy(member(d, acc)) { return acc }; return alCons(d, acc) }(),
		)
	} else {
		return xaBeLeafRwR5u64aOuSs(alTail(ss), op, acc)
	}
}

// True when every `(trap "leaf_bail")` block of `ref` satisfies `touched-effect[bn] == false`.
func xaBeLeafRwR5u64aBailsOkP(ref any) any {
	rt := xaBeLeafRwTouchedRes(xaBeLeafRwDirty(ref))
	r1 := alHead(rt)
	tch := alTail(rt)
	return xaBeLeafRwR5u64aBoNs(r1, alGet(r1, "order"), tch)
}

func xaBeLeafRwR5u64aBoNs(ref any, ns any, tch any) any {
	if (ns == nil) {
		return true
	} else if (alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(ns))))) &&
		alHas(tch, alHead(ns))) {
		return nil
	} else {
		return xaBeLeafRwR5u64aBoNs(ref, alTail(ns), tch)
	}
}

// (R5u64a) Closed-network 64-bit unsigned (`u64`) and signed-bias (`i64`) arithmetic/comparison unboxing: lowers
// `rt_div2`/`rt_sub2`/`rt_mul2`/`rt_add2`/`rt_b_*` diamonds over static 64-bit BigInt constants and fixnums directly
// to native `l.udiv`/`l.sub`/`l.umulh`+`l.mul`/`l.add`/`l.sub.ovf`/`l.u*`/`l.*` with zero heap allocation.
func xaBeLeafRwR5u64a(ref any) any {
	if (alLen(alGet(ref, "bigs")) == 0) {
		return alSym("fail")
	} else {
		ra := xaBeLeafRwAn(ref)
		ref1 := alHead(ra)
		an := alTail(ra)
		if alEq(an, alSym("fail")) {
			return alSym("fail")
		} else {
			rt := xaBeLeafRwTouchedRes(ref1)
			ref2 := alHead(rt)
			tch := alTail(rt)
			gr := xaBeLeafRwR5u64aGrow(ref2, an, tch, map[any]any{}, map[any]any{})
			pr := func() any { if (alLen(alHead(gr)) == 0) { return nil }; return xaBeLeafRwR5u64aPrune(ref2, an, tch, alHead(gr), alTail(gr)) }()
			cm := func() any { if alTruthy(pr) { return nth(0, pr) }; return map[any]any{} }()
			am := func() any { if alTruthy(pr) { return nth(1, pr) }; return map[any]any{} }()
			cmps := func() any { if alTruthy(pr) { return nth(2, pr) }; return nil }()
			if (alLen(cm) == 0) {
				return alSym("fail")
			} else {
				ks := mapKeys(cm)
				r1 := xaBeLeafRwR5u64aGuards(ref2, ks)
				r2 := xaBeLeafRwR5u64aApplyCmps(r1, cm, cmps)
				r3 := xaBeLeafRwR5u64aApplyAr(r2, cm, am, ks)
				r4 := xaBeLeafRwR5u64aEdges(r3, cm, alGet(r3, "order"))
				r5 := xaBeLeafRwR5u64aRetype(r4, ks)
				r6 := xaBeLeafRwR5u64aSweep(r5, ks)
				if ((!(alTruthy(xaBeLeafRwClosureEmptyP(r6, ks)))) ||
					((!alTruthy(xaBeLeafRwR5u64aBailsOkP(r6))) &&
						alTruthy(xaBeLeafUbHasMemOpP(r6, alGet(r6, "order"))))) {
					return alSym("fail")
				} else {
					return xaBeLeafRwDirty(xaBeLeafRwLog(r6, []any{alSym("r5u64a"), ks}))
				}
			}
		}
	}
}

// Use closure of a `raw-ptr56` carrier set P: each q in P is read only by single-operand `(l.val.bits q)` words and by
// edge arguments into P. Returns the word sites `(bn . ins)` or 'fail.
func xaBeLeafRwPtrClosure(ref any, pset any, qs any, acc any) any {
	if (qs == nil) {
		return acc
	} else {
		r := xaBeLeafRwPtrQ(ref, pset, alHead(qs), xaBeLeafRwSites(ref, alHead(qs)), acc)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafRwPtrClosure(ref, pset, alTail(qs), r)
		}
	}
}

func xaBeLeafRwPtrQ(ref any, pset any, q any, ss any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		s := alHead(ss)
		ins := nth(2, s)
		if alTruthy(xaBeLeafRwEdgeSiteP(ref, s, q, pset)) {
			return xaBeLeafRwPtrQ(ref, pset, q, alTail(ss), acc)
		} else if (alEq(nth(1, s), alSym("inst")) &&
			alEqual(xaBeLeafRwOp(ins), "l.val.bits") &&
			(xaListLen(xaAirInstArgs(ins)) == 1) &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0), q)) &&
			alEqual(xaBeLeafRwDty(ins), "i64")) {
			return xaBeLeafRwPtrQ(ref, pset, q, alTail(ss), alCons(alCons(nth(0, s), ins), acc))
		} else {
			return alSym("fail")
		}
	}
}

// Rewrite every word `(= (w i64) (l.val.bits q))` of ws to the bit-identical `(= (w i64) (l.shl q (i 3)))`.
func xaBeLeafRwPtrWords(ref any, ws any) any {
	if (ws == nil) {
		return ref
	} else {
		bn := alHead(alHead(ws))
		ins := alTail(alHead(ws))
		ni := xaAirMkInst(
			xaAirInstDsts(ins),
			"l.shl",
			[]any{xaBeLeafRwArg(ins, 0), []any{alSym("imm-i"), 3}},
			nil,
			xaAirInstSrc(ins),
			nil,
		)
		return xaBeLeafRwPtrWords(xaBeLeafRwReplInst(ref, bn, ins, ni), alTail(ws))
	}
}

// True when every name of qs is a block or function parameter of type `val`.
func xaBeLeafRwValParamsP(ref any, qs any) any {
	if (qs == nil) {
		return true
	} else if alTruthy(func() any {
		d := xaBeLeafRwDef(ref, alHead(qs))
		b := func() any { if (pairp(d) && alEq(alTail(d), alSym("param"))) { return xaBeLeafRwBlk(ref, alHead(d)) }; return nil }()
		p := func() any { if alTruthy(b) { return xaBeLeafRwFindParam(xaBeLeafRbParams(b), alHead(qs)) }; return nil }()
		return alAnd(p, func() any { return alEqual(alStr(xaAirVParamType(p)), "val") })
	}()) {
		return xaBeLeafRwValParamsP(ref, alTail(qs))
	} else {
		return nil
	}
}

// Profitability filter of R11p, part 1: some word of ws is untagged for an address, i.e. read by `(l.shr w (i 3))`
// or `(l.sar w (i 3))`.
func xaBeLeafRwPtrDerefP(ref any, ws any) any {
	if (ws == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwUntag3P(xaBeLeafRwSites(ref, xaBeLeafRwD0(alTail(alHead(ws)))))) {
		return true
	} else {
		return xaBeLeafRwPtrDerefP(ref, alTail(ws))
	}
}

func xaBeLeafRwUntag3P(ss any) any {
	if (ss == nil) {
		return nil
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		return alAnd(
			alEq(nth(1, alHead(ss)), alSym("inst")),
			func() any {
				return alAnd(
					(alEqual(xaBeLeafRwOp(i), "l.shr") || alEqual(xaBeLeafRwOp(i), "l.sar")),
					func() any {
						return xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 3)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaBeLeafRwUntag3P(alTail(ss))
	}
}

// Profitability filter of R11p, part 2: every read of every word of ws is a right shift by 3 or a compare with an
// immediate, which R12 cancels or descales (an unused pointer has no words and qualifies). A pointer used only in
// tagged arithmetic fails both parts and keeps its tagged carrier and its exact code.
func xaBeLeafRwPtrFreeP(ref any, ws any) any {
	if (ws == nil) {
		return true
	} else if alTruthy(xaBeLeafRwPtrFreeSs(xaBeLeafRwSites(ref, xaBeLeafRwD0(alTail(alHead(ws)))))) {
		return xaBeLeafRwPtrFreeP(ref, alTail(ws))
	} else {
		return nil
	}
}

func xaBeLeafRwPtrFreeSs(ss any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		return alAnd(
			alEq(nth(1, alHead(ss)), alSym("inst")),
			func() any {
				return alOr(
					alAnd(
						(alEqual(xaBeLeafRwOp(i), "l.shr") || alEqual(xaBeLeafRwOp(i), "l.sar")),
						func() any {
							return xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), 3)
						},
					),
					func() any {
						return alAnd(
							xaBeLeafIvCmpOpP(xaBeLeafRwOp(i)),
							func() any {
								return alOr(
									xaBeLeafRwImmS(xaBeLeafRwArg(i, 0)),
									func() any {
										return xaBeLeafRwImmS(xaBeLeafRwArg(i, 1))
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwPtrFreeSs(alTail(ss))
	} else {
		return nil
	}
}

// (R11p) `raw-ptr56` carrier transaction for a C `c-ptr` parameter pn (tag `tagged-56-ptr`): the `c-sym` entry keeps
// its `x >> 56 == 0` check but passes x raw instead of `x << 3`. Every read of the tagged word `(l.val.bits q)` (q the
// parameter or a pass-through parameter carrying it) becomes `(l.shl q (i 3))`, the same 64-bit value, and the
// carriers are retyped to `i64`. Any other read of the old `val` (call, store, `ret`, refinement), or failing both
// profitability filters, fails the transaction.
func xaBeLeafRwR11Ptr(ref any, pn any) any {
	tg := alGet(alGet(ref, "tags"), pn)
	pset := func() any { if (alEqual(tg, "tagged-56-ptr") && alTruthy(xaBeLeafRwEntryPassP(ref, pn))) { return xaBeLeafRwPassClosure(ref, []any{pn}) }; return nil }()
	ws := func() any { if (alTruthy(pset) && alTruthy(xaBeLeafRwValParamsP(ref, pset))) { return xaBeLeafRwPtrClosure(ref, pset, pset, nil) }; return alSym("fail") }()
	if (alEq(ws, alSym("fail")) ||
		(!(alTruthy(xaBeLeafRwPtrDerefP(ref, ws)) || alTruthy(xaBeLeafRwPtrFreeP(ref, ws))))) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwRetypeAll(xaBeLeafRwPtrWords(ref, ws), pset, "i64")
		if (!(alTruthy(xaBeLeafRwClosureEmptyP(r1, pset)))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(
				xaBeLeafRwLog(
					alPut(r1, "tags", alPut(alGet(r1, "tags"), pn, "raw-ptr56")),
					[]any{alSym("r11"), pn, "raw-ptr56"},
				),
			)
		}
	}
}

// `(x . a)` when w is defined by `(op x (i a))` with exactly two operands, an `i64` destination, an `i64` variable x,
// and `1 <= a <= amax`, else nil (a narrow shift wraps at its own width, so it never matches).
func xaBeLeafRwShiftSrc(ref any, w any, op any, amax any) any {
	i := xaBeLeafRwDop(ref, w, op)
	k := func() any { if alTruthy(i) { return xaBeLeafRwArg(i, 1) }; return nil }()
	x := func() any { if alTruthy(i) { return xaBeLeafRwVname(xaBeLeafRwArg(i, 0)) }; return nil }()
	if (alTruthy(x) &&
		(xaListLen(xaAirInstArgs(i)) == 2) &&
		alEqual(xaBeLeafRwDty(i), "i64") &&
		alEqual(xaBeLeafRwTy(ref, x), "i64") &&
		pairp(k) &&
		alEq(alHead(k), alSym("imm-i")) &&
		numberp(nth(1, k)) &&
		(nth(1, k) >= 1) &&
		(nth(1, k) <= amax)) {
		return alCons(x, nth(1, k))
	} else {
		return nil
	}
}

// `(x . a)` for an `i64` word `(l.shl x (i a))`, `1 <= a <= 62`, else nil.
func xaBeLeafRwShlSrc(ref any, w any) any {
	return xaBeLeafRwShiftSrc(ref, w, "l.shl", 62)
}

// `(x . a)` for an `i64` word `(l.sar x (i a))`, `1 <= a <= 3`, else nil.
func xaBeLeafRwSarSrc(ref any, w any) any {
	return xaBeLeafRwShiftSrc(ref, w, "l.sar", 3)
}

// Signed 64-bit machine word of operand o when it is an `(imm-i k)` (k reduced mod 2^64 first, Sol R4-1), else nil.
func xaBeLeafRwImmS(o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		return alHead(xaBeLeafIvWord(nth(1, o)))
	} else {
		return nil
	}
}

// Shift amount of operand o when it is `(imm-i b)` with `1 <= b <= 63`, else nil.
func xaBeLeafRwShamt(o any) any {
	if (pairp(o) &&
		alEq(alHead(o), alSym("imm-i")) &&
		numberp(nth(1, o)) &&
		(nth(1, o) >= 1) &&
		(nth(1, o) <= 63)) {
		return nth(1, o)
	} else {
		return nil
	}
}

// True when the signed view of x at block bn lies in [lo, hi].
func xaBeLeafRwSrcInP(an any, bn any, x any, lo any, hi any) any {
	v := xaBeLeafRwAv(an, bn, []any{alSym("var"), x})
	return ((!(alEq(v, alSym("bot")))) && (xaBeLeafIvLo(v) >= lo) && (xaBeLeafIvHi(v) <= hi))
}

// Descaled compare operand of o for R12 at shift a: `(src . (var x))` for a word `(l.shl x (i a))` with x in
// `[lo, 2^(63-a) - 1]` at bn; for an immediate, its signed 64-bit word s (and `s >= 0` for an unsigned compare, lo = 0,
// where the unsigned word then equals s) divided by 2^a under rounding rd: 'exact (s must be a multiple), 'floor or
// 'ceil, giving `(imm . (imm-i k'))`; else nil.
func xaBeLeafRwR12Opnd(ref any, an any, bn any, o any, a any, lo any, rd any) any {
	xs := xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(o))
	m := xaBeLeafIvPow2(a)
	sw := xaBeLeafRwImmS(o)
	if (alTruthy(xs) &&
		(alTail(xs) == a) &&
		alTruthy(xaBeLeafRwSrcInP(an, bn, alHead(xs), lo, (xaBeLeafIvPow2(alWrap((63 - a))) - 1)))) {
		return alCons(alSym("src"), []any{alSym("var"), alHead(xs)})
	} else if ((sw == nil) || ((lo >= 0) && (sw < 0))) {
		return nil
	} else if alEq(rd, alSym("floor")) {
		return alCons(alSym("imm"), []any{alSym("imm-i"), xaBeLeafIvFdiv(sw, m)})
	} else if alEq(rd, alSym("ceil")) {
		return alCons(alSym("imm"), []any{alSym("imm-i"), (0 - xaBeLeafIvFdiv((0 - sw), m))})
	} else if (alMod(sw, m) == 0) {
		return alCons(alSym("imm"), []any{alSym("imm-i"), alDiv(sw, m)})
	} else {
		return nil
	}
}

// Rounding of an immediate compared against a shift word x * 2^a under compare op, with the immediate on the right
// (`x*2^a op k`) when right-p, else on the left (`k op x*2^a`): `x*2^a < k` iff `x < ceil(k/2^a)`, `x*2^a <= k` iff
// `x <= floor(k/2^a)`, and symmetrically; equality needs an exact multiple.
func xaBeLeafRwR12Round(op any, rightP any) any {
	if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) {
		return alSym("exact")
	} else if alTruthy(xaBeX64LeafInP(op, []any{"l.lt", "l.ult", "l.ge", "l.uge"})) {
		if alTruthy(rightP) {
			return alSym("ceil")
		} else {
			return alSym("floor")
		}
	} else {
		if alTruthy(rightP) {
			return alSym("floor")
		} else {
			return alSym("ceil")
		}
	}
}

// True when every variable operand of os has AIR type `i64`.
func xaBeLeafRwI64OpndsP(ref any, os any) any {
	if (os == nil) {
		return true
	} else if (alTruthy(xaBeLeafRwVname(alHead(os))) &&
		(!(alEqual(xaBeLeafRwTy(ref, xaBeLeafRwVname(alHead(os))), "i64")))) {
		return nil
	} else {
		return xaBeLeafRwI64OpndsP(ref, alTail(os))
	}
}

// Shift a of the first shift-word operand of a compare, or nil.
func xaBeLeafRwR12CmpA(ref any, os any) any {
	if (os == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(alHead(os)))) {
		return alTail(xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(alHead(os))))
	} else {
		return xaBeLeafRwR12CmpA(ref, alTail(os))
	}
}

// R12's in-place rewrites (shift cancellation and compare descale) keep the cached interval analysis: each preserves
// the value of every surviving SSA name (and the truth of every rewritten compare) and creates no name, so the
// analysis of the earlier program stays a sound over-approximation of the new one. The base R12 distribution creates a
// name and dirties the analysis; the R12g distribution keeps it (the rewritten name keeps its value, and its fresh names
// read as top) until the explicit `R12w` refresh steps that open each R12g pass and close the R12g fixpoint.
// `xa-be-leaf-rw-fresh` never hands out a name the cached analysis still knows (a name deleted since the last analysis
// keeps its old interval there). Search and replay both reuse the analysis computed at the last dirtying step, so they
// decide identically.
func xaBeLeafRwKeepAn(ref any) any {
	return ref
}

// Replace nm's defining instruction ins (in bn) by `(= (nm i64) (op (var x) (i k)))`, or by x itself when k is 0.
func xaBeLeafRwR12Set(ref any, bn any, ins any, nm any, op any, x any, k any) any {
	return xaBeLeafRwKeepAn(
		func() any {
			if (k == 0) {
				return xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, nm, []any{alSym("var"), x}), nm, alSym("r12"))
			} else {
				return xaBeLeafRwLog(
					xaBeLeafRwReplInst(
						ref,
						bn,
						ins,
						xaAirMkInst(
							xaAirInstDsts(ins),
							op,
							[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), k}},
							nil,
							xaAirInstSrc(ins),
							nil,
						),
					),
					[]any{alSym("r12"), bn, nm},
				)
			}
		}(),
	)
}

// Shift-distribution operand of o at shift a for R12: `(var x)` for a single-use word `(l.shl x (i a))`, `(i k/2^a)`
// for an immediate multiple of 2^a, else nil.
func xaBeLeafRwR12Dopnd(ref any, o any, a any) any {
	xs := xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(o))
	if (alTruthy(xs) && (alTail(xs) == a) && (xaBeLeafRwNuses(ref, xaBeLeafRwVname(o)) == 1)) {
		return []any{alSym("var"), alHead(xs)}
	} else if (alTruthy(xaBeLeafRwImmS(o)) && (alMod(xaBeLeafRwImmS(o), xaBeLeafIvPow2(a)) == 0)) {
		return []any{alSym("imm-i"), alDiv(xaBeLeafRwImmS(o), xaBeLeafIvPow2(a))}
	} else {
		return nil
	}
}

// True when every read of nm is an instruction `(l.sar nm (i a))` or `(l.shr nm (i a))`, or (g) an `i64` `l.add`,
// `l.sub`, `l.and`, `l.or` or `l.xor` (a distribution candidate itself, so a scaled chain unwinds bottom-up).
func xaBeLeafRwSarAUsesP(ss any, nm any, a any, g any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(func() any {
		i := nth(2, alHead(ss))
		return alAnd(
			alEq(nth(1, alHead(ss)), alSym("inst")),
			func() any {
				return alOr(
					alAnd(
						(alEqual(xaBeLeafRwOp(i), "l.sar") || alEqual(xaBeLeafRwOp(i), "l.shr")),
						func() any {
							return alAnd(
								xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), nm),
								func() any {
									return xaBeLeafRwImmP(xaBeLeafRwArg(i, 1), a)
								},
							)
						},
					),
					func() any {
						return alAnd(
							g,
							func() any {
								return alAnd(
									xaBeX64LeafInP(xaBeLeafRwOp(i), []any{"l.add", "l.sub", "l.and", "l.or", "l.xor"}),
									func() any {
										return alEqual(xaBeLeafRwDty(i), "i64")
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwSarAUsesP(alTail(ss), nm, a, g)
	} else {
		return nil
	}
}

// Folded right shift of y by a for the R12 mask arm: `(l.sar x (i k+a))` when y is `(l.sar x (i k))`, `(l.shr x (i k+a))`
// when y is `(l.shr x (i k))` with `k >= 1` (both exact: shifts by k then a compose, a sar past 63 is a sar by 63),
// as `(op x k')`, else nil. The shifts are matched by `xa-be-leaf-rw-shift-src` (two operands, `i64` only).
func xaBeLeafRwR12Yfold(ref any, o any, a any) any {
	y := xaBeLeafRwVname(o)
	si := func() any { if alTruthy(y) { return xaBeLeafRwShiftSrc(ref, y, "l.sar", 63) }; return nil }()
	hi := func() any { if (alTruthy(y) && (si == nil)) { return xaBeLeafRwShiftSrc(ref, y, "l.shr", 63) }; return nil }()
	if alTruthy(si) {
		return []any{"l.sar", alHead(si), xaBeLeafIvMin(63, alWrap((alTail(si) + a)))}
	} else if (alTruthy(hi) && (alWrap((alTail(hi) + a)) <= 63)) {
		return []any{"l.shr", alHead(hi), alWrap((alTail(hi) + a))}
	} else {
		return nil
	}
}

// Mask immediate m = s / 2^a of operand o for the R12 mask arm: its signed word s is a multiple of 2^a with
// `0 <= s / 2^a < 2^(64-a)` (no bit at or above 64 - a, so the sign bits a right shift brings in are masked off), else nil.
func xaBeLeafRwR12Mask(o any, a any) any {
	sw := xaBeLeafRwImmS(o)
	if (alTruthy(sw) &&
		(sw >= 0) &&
		(alMod(sw, xaBeLeafIvPow2(a)) == 0) &&
		(alDiv(sw, xaBeLeafIvPow2(a)) < xaBeLeafIvPow2(alWrap((64 - a))))) {
		return alDiv(sw, xaBeLeafIvPow2(a))
	} else {
		return nil
	}
}

// (R12, distribution) `(op w0 w1)`, op one of `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`, over single-use shift words
// `(l.shl x (i a))` and immediate multiples of 2^a, becomes `t = (op x0 x1)` then `(l.shl t (i a))`: every op commutes
// with a left shift modulo 2^64. Mask arm: `(l.and y (i m * 2^a))` with y a right shift folded as above and
// `0 <= m < 2^(64-a)` becomes `t = (l.and (y >> a) m)`, `(l.shl t (i a))` (a defaults to 3 when no shift word is
// present). Applied only when every read of the result is a right shift by a or another distribution candidate.
func xaBeLeafRwR12Dist(ref any, bn any, ins any, nm any, op any, g any) any {
	as := xaAirInstArgs(ins)
	a0 := xaBeLeafRwR12CmpA(ref, as)
	a := func() any {
		if alTruthy(a0) {
			return a0
		} else if (alEqual(op, "l.and") &&
			(alTruthy(xaBeLeafRwR12Mask(nth(0, as), 3)) || alTruthy(xaBeLeafRwR12Mask(nth(1, as), 3)))) {
			return 3
		} else {
			return nil
		}
	}()
	p := func() any { if alTruthy(a) { return xaBeLeafRwR12Dopnd(ref, nth(0, as), a) }; return nil }()
	q := func() any { if alTruthy(a) { return xaBeLeafRwR12Dopnd(ref, nth(1, as), a) }; return nil }()
	fy := func() any {
		if ((a == nil) || (!alTruthy(g)) || (!(alEqual(op, "l.and")))) {
			return nil
		} else if ((p == nil) &&
			pairp(q) &&
			alEq(alHead(q), alSym("imm-i")) &&
			alTruthy(xaBeLeafRwR12Mask(nth(1, as), a))) {
			return alCons(0, xaBeLeafRwR12Yfold(ref, nth(0, as), a))
		} else if ((q == nil) &&
			pairp(p) &&
			alEq(alHead(p), alSym("imm-i")) &&
			alTruthy(xaBeLeafRwR12Mask(nth(0, as), a))) {
			return alCons(1, xaBeLeafRwR12Yfold(ref, nth(1, as), a))
		} else {
			return nil
		}
	}()
	ss := xaBeLeafRwSites(ref, nm)
	if ((a == nil) || (!pairp(ss)) || (!(alTruthy(xaBeLeafRwSarAUsesP(ss, nm, a, g))))) {
		return alSym("fail")
	} else if (alTruthy(p) && alTruthy(q) && (alEq(alHead(p), alSym("var")) || alEq(alHead(q), alSym("var")))) {
		return xaBeLeafRwR12DistEmit(ref, bn, ins, nm, op, a, p, q, nil, g)
	} else if (alTruthy(fy) && alTruthy(alTail(fy))) {
		return xaBeLeafRwR12DistMask(
			ref,
			bn,
			ins,
			nm,
			a,
			alHead(fy),
			alTail(fy),
			func() any { if (alHead(fy) == 0) { return q }; return p }(),
		)
	} else {
		return alSym("fail")
	}
}

// Emit `[pre...] t = (op p q)`, `nm = (l.shl t (i a))` in place of ins. R12 dirties the analysis; R12g keeps it (nm keeps
// its value, and the fresh names, never known to the cached analysis, read as top until the explicit R12w refresh
// that starts the next R12g pass).
func xaBeLeafRwR12DistEmit(ref any, bn any, ins any, nm any, op any, a any, p any, q any, pre any, g any) any {
	fr := xaBeLeafRwFresh(ref, alCat(nm, "_r12t"))
	tn := alHead(fr)
	r1 := xaBeLeafRwLog(
		xaBeLeafRwReplInstMany(
			alTail(fr),
			bn,
			ins,
			xaAppendFast(
				pre,
				[]any{
					xaBeLeafRwMk(tn, "i64", op, []any{p, q}),
					xaAirMkInst(
						xaAirInstDsts(ins),
						"l.shl",
						[]any{[]any{alSym("var"), tn}, []any{alSym("imm-i"), a}},
						nil,
						xaAirInstSrc(ins),
						nil,
					),
				},
			),
		),
		[]any{alSym("r12"), bn, nm},
	)
	if alTruthy(g) {
		return xaBeLeafRwKeepAn(r1)
	} else {
		return xaBeLeafRwDirty(r1)
	}
}

// Mask arm: `y' = (op x k)` (the folded right shift), then `t = (l.and y' m)` in the original operand order.
func xaBeLeafRwR12DistMask(ref any, bn any, ins any, nm any, a any, side any, fold any, m any) any {
	fr := xaBeLeafRwFresh(ref, alCat(nm, "_r12y"))
	yn := alHead(fr)
	yi := xaBeLeafRwMk(
		yn,
		"i64",
		nth(0, fold),
		[]any{[]any{alSym("var"), nth(1, fold)}, []any{alSym("imm-i"), nth(2, fold)}},
	)
	if (side == 0) {
		return xaBeLeafRwR12DistEmit(
			alTail(fr),
			bn,
			ins,
			nm,
			"l.and",
			a,
			[]any{alSym("var"), yn},
			m,
			[]any{yi},
			true,
		)
	} else {
		return xaBeLeafRwR12DistEmit(
			alTail(fr),
			bn,
			ins,
			nm,
			"l.and",
			a,
			m,
			[]any{alSym("var"), yn},
			[]any{yi},
			true,
		)
	}
}

// (R12) Exact shift-pair cancellation on `i64` words (Tier-1 untagging). With `w = (l.shl x (i a))`:
// `(l.sar w (i b))` for x in `[-2^(63-a), 2^(63-a) - 1]`, or `(l.shr w (i b))` for x in `[0, 2^(63-a) - 1]`, never
// drops a bit of x, so it equals `x` (a = b), `(l.shl x (i a-b))` (a > b), or `(op x (i b-a))` (a < b). With
// `w = (l.sar x (i a))`, `a <= 3`, and x proven `Z` (low 3 bits zero), `(l.shl w (i b))` equals `x`, `(l.shl x (i b-a))`,
// or `(l.sar x (i a-b))`. A compare of `(l.shl x (i a))` words (one shared a, all `i64`) and immediates equals the
// compare of the sources and the immediates' signed 64-bit words divided by 2^a (exactly for `l.eq`/`l.ne`, else
// rounded toward the side that keeps the order: `x*2^a < k` iff `x < ceil(k/2^a)`) when every source lies in
// `[-2^(63-a), 2^(63-a) - 1]` (unsigned compares: `[0, 2^(63-a) - 1]` and immediate words `>= 0`), because
// `x -> x * 2^a` is then exact and strictly monotonic in both views.
func xaBeLeafRwR12(ref any, nm any) any {
	return xaBeLeafRwR12Opt(ref, nm, nil)
}

// R12 (g nil) or R12g (g t: the distribution also covers `l.and`/`l.or`/`l.xor`, the mask arm, and results read by
// further distribution candidates).
func xaBeLeafRwR12Opt(ref any, nm any, g any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	d := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafRwDef(ref1, nm) }()
	ins := func() any { if (pairp(d) && (!(alEq(alTail(d), alSym("param"))))) { return alTail(d) }; return nil }()
	bn := func() any { if alTruthy(ins) { return alHead(d) }; return nil }()
	op := func() any { if alTruthy(ins) { return xaBeLeafRwOp(ins) }; return "" }()
	two := alAnd(
		ins,
		func() any {
			return ((xaListLen(xaAirInstArgs(ins)) == 2) &&
				alEqual(xaBeLeafRwDty(ins), func() any { if alTruthy(xaBeLeafIvCmpOpP(op)) { return "b1" }; return "i64" }()))
		},
	)
	b := func() any { if alTruthy(two) { return xaBeLeafRwShamt(xaBeLeafRwArg(ins, 1)) }; return nil }()
	w := func() any { if alTruthy(two) { return xaBeLeafRwVname(xaBeLeafRwArg(ins, 0)) }; return nil }()
	if (alTruthy(b) &&
		alTruthy(w) &&
		(alEqual(op, "l.sar") || alEqual(op, "l.shr")) &&
		alTruthy(xaBeLeafRwShlSrc(ref1, w))) {
		xs := xaBeLeafRwShlSrc(ref1, w)
		x := alHead(xs)
		a := alTail(xs)
		hi := (xaBeLeafIvPow2(alWrap((63 - a))) - 1)
		if (!(alTruthy(xaBeLeafRwSrcInP(
			an,
			bn,
			x,
			func() any { if alEqual(op, "l.sar") { return (0 - xaBeLeafIvPow2(alWrap((63 - a)))) }; return 0 }(),
			hi,
		)))) {
			return alSym("fail")
		} else if (a >= b) {
			return xaBeLeafRwR12Set(ref1, bn, ins, nm, "l.shl", x, alWrap((a - b)))
		} else {
			return xaBeLeafRwR12Set(ref1, bn, ins, nm, op, x, alWrap((b - a)))
		}
	} else if (alTruthy(b) && alTruthy(w) && alEqual(op, "l.shl") && alTruthy(xaBeLeafRwSarSrc(ref1, w))) {
		xs := xaBeLeafRwSarSrc(ref1, w)
		x := alHead(xs)
		a := alTail(xs)
		v := xaBeLeafRwAv(an, bn, []any{alSym("var"), x})
		if (alEq(v, alSym("bot")) || (!alTruthy(xaBeLeafIvZ(v)))) {
			return alSym("fail")
		} else if (b >= a) {
			return xaBeLeafRwR12Set(ref1, bn, ins, nm, "l.shl", x, alWrap((b - a)))
		} else {
			return xaBeLeafRwR12Set(ref1, bn, ins, nm, "l.sar", x, alWrap((a - b)))
		}
	} else if (alTruthy(two) &&
		(alEqual(op, "l.add") ||
			alEqual(op, "l.sub") ||
			(alTruthy(g) && alTruthy(xaBeX64LeafInP(op, []any{"l.and", "l.or", "l.xor"}))))) {
		return xaBeLeafRwR12Dist(ref1, bn, ins, nm, op, g)
	} else if (alTruthy(two) &&
		alTruthy(xaBeLeafIvCmpOpP(op)) &&
		alTruthy(xaBeLeafRwR12CmpA(ref1, xaAirInstArgs(ins))) &&
		alTruthy(xaBeLeafRwI64OpndsP(ref1, xaAirInstArgs(ins)))) {
		a := xaBeLeafRwR12CmpA(ref1, xaAirInstArgs(ins))
		lo := func() any { if alTruthy(xaBeX64LeafInP(op, []any{"l.ult", "l.ule", "l.ugt", "l.uge"})) { return 0 }; return (0 - xaBeLeafIvPow2(alWrap((63 - a)))) }()
		p := xaBeLeafRwR12Opnd(ref1, an, bn, xaBeLeafRwArg(ins, 0), a, lo, xaBeLeafRwR12Round(op, nil))
		q := xaBeLeafRwR12Opnd(ref1, an, bn, xaBeLeafRwArg(ins, 1), a, lo, xaBeLeafRwR12Round(op, true))
		if (alTruthy(p) && alTruthy(q) && (alEq(alHead(p), alSym("src")) || alEq(alHead(q), alSym("src")))) {
			return xaBeLeafRwKeepAn(
				xaBeLeafRwLog(
					xaBeLeafRwReplInst(
						ref1,
						bn,
						ins,
						xaAirMkInst(
							xaAirInstDsts(ins),
							xaAirInstOp(ins),
							[]any{alTail(p), alTail(q)},
							xaAirInstFacts(ins),
							xaAirInstSrc(ins),
							xaAirInstAttrs(ins),
						),
					),
					[]any{alSym("r12"), bn, nm},
				),
			)
		} else {
			return alSym("fail")
		}
	} else {
		return alSym("fail")
	}
}

// True when operand o is an `(imm-i k)` whose signed 64-bit word is a multiple of 8.
func xaBeLeafRwImm8P(o any) any {
	return alAnd(xaBeLeafRwImmS(o), func() any { return (alMod(xaBeLeafRwImmS(o), 8) == 0) })
}

// `(y . c)` when ins is `(l.add y (i c))`, `(l.add (i c) y)`, or `(l.sub y (i -c))` on `i64` with c a multiple of 8.
func xaBeLeafRwIv8Step(ins any) any {
	op := xaBeLeafRwOp(ins)
	as := xaAirInstArgs(ins)
	a0 := func() any { if pairp(as) { return alHead(as) }; return nil }()
	a1 := func() any { if (pairp(as) && pairp(alTail(as))) { return nth(1, as) }; return nil }()
	if ((!(alEqual(xaBeLeafRwDty(ins), "i64"))) || (!(xaListLen(as) == 2))) {
		return nil
	} else if (alEqual(op, "l.add") && alTruthy(xaBeLeafRwVname(a0)) && alTruthy(xaBeLeafRwImm8P(a1))) {
		return alCons(xaBeLeafRwVname(a0), xaBeLeafRwImmS(a1))
	} else if (alEqual(op, "l.add") && alTruthy(xaBeLeafRwVname(a1)) && alTruthy(xaBeLeafRwImm8P(a0))) {
		return alCons(xaBeLeafRwVname(a1), xaBeLeafRwImmS(a0))
	} else if (alEqual(op, "l.sub") && alTruthy(xaBeLeafRwVname(a0)) && alTruthy(xaBeLeafRwImm8P(a1))) {
		return alCons(xaBeLeafRwVname(a0), (0 - xaBeLeafRwImmS(a1)))
	} else {
		return nil
	}
}

// Closure state `(seen adds params consumers)` of R13 from the worklist: member block parameters `(bn . j)` (non-entry,
// `i64`) whose every incoming argument is a member, an immediate multiple of 8, or a word `(l.shl x (i 3))` with x in
// `[-2^60, 2^60 - 1]`; member steps `(bn . ins)` (`l.add`/`l.sub` by a multiple of 8 of a member, proven free of signed
// overflow); and consumers `(l.sar m (i 3))`. Every other read of a member fails ('fail).
func xaBeLeafRwIv8Close(ref any, an any, work any, st any, fuel any) any {
	if (work == nil) {
		return st
	} else if (fuel <= 0) {
		return alSym("fail")
	} else if alHas(nth(0, st), alHead(work)) {
		return xaBeLeafRwIv8Close(ref, an, alTail(work), st, fuel)
	} else {
		n := alHead(work)
		st1 := []any{alPut(nth(0, st), n, true), nth(1, st), nth(2, st), nth(3, st)}
		r := xaBeLeafRwIv8Def(ref, an, n, st1)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			u := xaBeLeafRwIv8Uses(ref, n, xaBeLeafRwSites(ref, n), alHead(r), alTail(r))
			if alEq(u, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafRwIv8Close(
					ref,
					an,
					xaAppendFast(alHead(u), alTail(work)),
					alTail(u),
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Definition obligations of member n: `(new-work . st)` or 'fail.
func xaBeLeafRwIv8Def(ref any, an any, n any, st any) any {
	d := xaBeLeafRwDef(ref, n)
	if (d == nil) {
		return alSym("fail")
	} else if alEq(alTail(d), alSym("param")) {
		bn := alHead(d)
		b := xaBeLeafRwBlk(ref, bn)
		ps := xaBeLeafRbParams(b)
		j := xaBeLeafRwPidx(ps, n, 0)
		p := func() any { if alTruthy(j) { return nth(j, ps) }; return nil }()
		if ((j == nil) ||
			alEqual(bn, alHead(alGet(ref, "order"))) ||
			(!(alEqual(alStr(xaAirVParamType(p)), "i64")))) {
			return alSym("fail")
		} else {
			w := xaBeLeafRwIv8Ins(ref, an, xaBeLeafRwRefsTo(ref, bn), j, nil)
			if alEq(w, alSym("fail")) {
				return alSym("fail")
			} else {
				return alCons(w, []any{nth(0, st), nth(1, st), alCons(alCons(bn, j), nth(2, st)), nth(3, st)})
			}
		}
	} else {
		bn := alHead(d)
		ins := alTail(d)
		yc := xaBeLeafRwIv8Step(ins)
		v := func() any { if alTruthy(yc) { return xaBeLeafRwAv(an, bn, []any{alSym("var"), alHead(yc)}) }; return alSym("bot") }()
		if (alEq(v, alSym("bot")) ||
			((xaBeLeafIvLo(v) + alTail(yc)) < xaBeLeafIvSmin()) ||
			((xaBeLeafIvHi(v) + alTail(yc)) > xaBeLeafIvSmax())) {
			return alSym("fail")
		} else {
			return alCons([]any{alHead(yc)}, []any{nth(0, st), alCons(alCons(bn, ins), nth(1, st)), nth(2, st), nth(3, st)})
		}
	}
}

// Incoming arguments at position j over the references rs `(pbn slot args)`: member names to visit, or 'fail.
func xaBeLeafRwIv8Ins(ref any, an any, rs any, j any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		a := nth(j, nth(2, alHead(rs)))
		y := xaBeLeafRwVname(a)
		xs := func() any { if alTruthy(y) { return xaBeLeafRwShlSrc(ref, y) }; return nil }()
		if alTruthy(xaBeLeafRwImm8P(a)) {
			return xaBeLeafRwIv8Ins(ref, an, alTail(rs), j, acc)
		} else if (alTruthy(xs) &&
			(alTail(xs) == 3) &&
			alTruthy(xaBeLeafRwSrcInP(
				an,
				nth(0, alHead(rs)),
				alHead(xs),
				(0 - xaBeLeafIvPow2(60)),
				(xaBeLeafIvPow2(60) - 1),
			))) {
			return xaBeLeafRwIv8Ins(ref, an, alTail(rs), j, acc)
		} else if (alTruthy(y) && (!alTruthy(xs))) {
			return xaBeLeafRwIv8Ins(ref, an, alTail(rs), j, alCons(y, acc))
		} else {
			return alSym("fail")
		}
	}
}

// Read obligations of member n over its sites ss: `(new-work . st)` or 'fail.
func xaBeLeafRwIv8Uses(ref any, n any, ss any, work any, st any) any {
	if (ss == nil) {
		return alCons(work, st)
	} else {
		s := alHead(ss)
		ins := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(ins) }; return "" }()
		if (alEqual(op, "l.sar") &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0), n)) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ins, 1), 3)) &&
			(xaListLen(xaAirInstArgs(ins)) == 2) &&
			alEqual(xaBeLeafRwDty(ins), "i64")) {
			return xaBeLeafRwIv8Uses(
				ref,
				n,
				alTail(ss),
				work,
				[]any{nth(0, st), nth(1, st), nth(2, st), alCons(xaBeLeafRwD0(ins), nth(3, st))},
			)
		} else if (alEqual(op, "l.add") &&
			alTruthy(xaBeLeafRwIv8Step(ins)) &&
			alEqual(alHead(xaBeLeafRwIv8Step(ins)), n) &&
			(xaBeLeafRwCountOps(xaAirInstArgs(ins), n, 0) == 1)) {
			return xaBeLeafRwIv8Uses(ref, n, alTail(ss), alCons(xaBeLeafRwD0(ins), work), st)
		} else if (alEqual(op, "l.sub") &&
			alTruthy(xaBeLeafRwIv8Step(ins)) &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0), n))) {
			return xaBeLeafRwIv8Uses(ref, n, alTail(ss), alCons(xaBeLeafRwD0(ins), work), st)
		} else if (alEq(nth(1, s), alSym("term")) &&
			(xaBeLeafRwCountOps(xaAirTermArgs(ins), n, 0) == xaBeLeafRwCountRefArgs(xaBeLeafIvTermRefs(ins), n, 0))) {
			return xaBeLeafRwIv8Uses(
				ref,
				n,
				alTail(ss),
				xaBeLeafRwIv8Targets(ref, xaBeLeafIvTermRefs(ins), n, work),
				st,
			)
		} else {
			return alSym("fail")
		}
	}
}

// Parameter names receiving n through the block references rs.
func xaBeLeafRwIv8Targets(ref any, rs any, n any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafRwIv8Targets(
			ref,
			alTail(rs),
			n,
			xaBeLeafRwIv8TgtPs(
				nth(2, alHead(rs)),
				xaBeLeafRbParams(xaBeLeafRwBlk(ref, nth(1, alHead(rs)))),
				n,
				acc,
			),
		)
	}
}

func xaBeLeafRwIv8TgtPs(as any, ps any, n any, acc any) any {
	if ((as == nil) || (ps == nil)) {
		return acc
	} else if alTruthy(xaBeLeafRwVarP(alHead(as), n)) {
		return xaBeLeafRwIv8TgtPs(alTail(as), alTail(ps), n, alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafRwIv8TgtPs(alTail(as), alTail(ps), n, acc)
	}
}

// Descaled incoming argument: `(i k/8)` for `(i k)`, x for a word `(l.shl x (i 3))`, else unchanged.
func xaBeLeafRwIv8Arg(ref any, a any) any {
	xs := func() any { if alTruthy(xaBeLeafRwVname(a)) { return xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(a)) }; return nil }()
	if alTruthy(xaBeLeafRwImm8P(a)) {
		return []any{alSym("imm-i"), alDiv(xaBeLeafRwImmS(a), 8)}
	} else if (alTruthy(xs) && (alTail(xs) == 3)) {
		return []any{alSym("var"), alHead(xs)}
	} else {
		return a
	}
}

func xaBeLeafRwIv8Nth(ref any, xs any, j any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (j == 0) {
		return xaRevPrepend(acc, alCons(xaBeLeafRwIv8Arg(ref, alHead(xs)), alTail(xs)))
	} else {
		return xaBeLeafRwIv8Nth(ref, alTail(xs), alWrap((j - 1)), alCons(alHead(xs), acc))
	}
}

func xaBeLeafRwIv8Ops(ref any, os any, bn any, j any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if (pairp(alHead(os)) &&
		alEq(alHead(alHead(os)), alSym("blk-ref")) &&
		alEqual(nth(1, alHead(os)), bn)) {
		return xaBeLeafRwIv8Ops(
			ref,
			alTail(os),
			bn,
			j,
			alCons([]any{alSym("blk-ref"), bn, xaBeLeafRwIv8Nth(ref, nth(2, alHead(os)), j, nil)}, acc),
		)
	} else if (pairp(alHead(os)) &&
		alEq(alHead(alHead(os)), alSym("sw-arm")) &&
		pairp(nth(2, alHead(os))) &&
		alEqual(nth(1, nth(2, alHead(os))), bn)) {
		return xaBeLeafRwIv8Ops(
			ref,
			alTail(os),
			bn,
			j,
			alCons([]any{
				alSym("sw-arm"),
				nth(1, alHead(os)),
				[]any{alSym("blk-ref"), bn, xaBeLeafRwIv8Nth(ref, nth(2, nth(2, alHead(os))), j, nil)},
			}, acc),
		)
	} else {
		return xaBeLeafRwIv8Ops(ref, alTail(os), bn, j, alCons(alHead(os), acc))
	}
}

// Descale argument j of every reference to member parameter block bn (over its predecessors pns).
func xaBeLeafRwIv8Edges(ref any, pns any, bn any, j any) any {
	if (pns == nil) {
		return ref
	} else {
		tm := xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(pns)))
		return xaBeLeafRwIv8Edges(
			xaBeLeafRwSetTerm(
				ref,
				alHead(pns),
				xaAirMkTerm(
					xaAirTermOp(tm),
					xaBeLeafRwIv8Ops(ref, xaAirTermArgs(tm), bn, j, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				),
			),
			alTail(pns),
			bn,
			j,
		)
	}
}

func xaBeLeafRwIv8Params(ref any, ps any) any {
	if (ps == nil) {
		return ref
	} else {
		bn := alHead(alHead(ps))
		pr := alGet(ref, "preds")
		pns := func() any { if alHas(pr, bn) { return mapKeys(alGet(pr, bn)) }; return nil }()
		return xaBeLeafRwIv8Params(xaBeLeafRwIv8Edges(ref, pns, bn, alTail(alHead(ps))), alTail(ps))
	}
}

func xaBeLeafRwIv8Adds(ref any, as any) any {
	if (as == nil) {
		return ref
	} else {
		bn := alHead(alHead(as))
		ins := alTail(alHead(as))
		nas := xaBeLeafRwIv8OpsImm(xaAirInstArgs(ins), nil)
		return xaBeLeafRwIv8Adds(
			xaBeLeafRwReplInst(
				ref,
				bn,
				ins,
				xaAirMkInst(xaAirInstDsts(ins), xaAirInstOp(ins), nas, nil, xaAirInstSrc(ins), nil),
			),
			alTail(as),
		)
	}
}

func xaBeLeafRwIv8OpsImm(os any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeLeafRwImm8P(alHead(os))) {
		return xaBeLeafRwIv8OpsImm(
			alTail(os),
			alCons([]any{alSym("imm-i"), alDiv(xaBeLeafRwImmS(alHead(os)), 8)}, acc),
		)
	} else {
		return xaBeLeafRwIv8OpsImm(alTail(os), alCons(alHead(os), acc))
	}
}

func xaBeLeafRwIv8Cons(ref any, cs any) any {
	if (cs == nil) {
		return ref
	} else {
		ins := xaBeLeafRwDinst(ref, alHead(cs))
		m := xaBeLeafRwArg(ins, 0)
		return xaBeLeafRwIv8Cons(
			xaBeLeafRwDelDef(xaBeLeafRwSubst(ref, alHead(cs), m), alHead(cs), alSym("r13")),
			alTail(cs),
		)
	}
}

// (R13) Descale a scaled `i64` induction network seeded at block parameter q: every member m is a multiple of 8 whose
// only non-member reads are `(l.sar m (i 3))`. Each member is replaced by `sar(m, 3)` in place: parameters keep their
// names, entering immediates k become k/8, entering `(l.shl x (i 3))` words become x, steps `m +/- c` become `m +/- c/8`
// (exact because the old step is proven free of signed overflow), and every `(l.sar m (i 3))` read takes m directly.
func xaBeLeafRwR13(ref any, q any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	st := func() any { if alEq(an, alSym("fail")) { return alSym("fail") }; return xaBeLeafRwIv8Close(ref1, an, []any{q}, []any{map[any]any{}, nil, nil, nil}, 64) }()
	if (alEq(st, alSym("fail")) || (nth(3, st) == nil) || (nth(2, st) == nil)) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwIv8Params(ref1, nth(2, st))
		r2 := xaBeLeafRwIv8Adds(r1, nth(1, st))
		r3 := xaBeLeafRwIv8Cons(r2, nth(3, st))
		return xaBeLeafRwDirty(xaBeLeafRwLog(r3, []any{alSym("r13"), q}))
	}
}

// Closure state `(seen members words)` of R14 from the worklist: member parameters are non-entry `val` block
// parameters connected through block edges (a member's incoming member arguments and the parameters its edges reach);
// every read of a member is a single-operand `(l.val.bits m)` word (collected as `(bn . ins)`) or an edge argument into
// a member; every incoming argument is a variable of type `val`. Anything else fails ('fail).
func xaBeLeafRwR14Close(ref any, work any, st any, fuel any) any {
	if (work == nil) {
		return st
	} else if (fuel <= 0) {
		return alSym("fail")
	} else if alHas(nth(0, st), alHead(work)) {
		return xaBeLeafRwR14Close(ref, alTail(work), st, fuel)
	} else {
		n := alHead(work)
		d := xaBeLeafRwDef(ref, n)
		bn := func() any { if (pairp(d) && alEq(alTail(d), alSym("param"))) { return alHead(d) }; return nil }()
		j := func() any { if alTruthy(bn) { return xaBeLeafRwPidx(xaBeLeafRbParams(xaBeLeafRwBlk(ref, bn)), n, 0) }; return nil }()
		if ((j == nil) ||
			alEqual(bn, alHead(alGet(ref, "order"))) ||
			(!(alEqual(xaBeLeafRwTy(ref, n), "val")))) {
			return alSym("fail")
		} else {
			ins := xaBeLeafRwR14Ins(ref, xaBeLeafRwRefsTo(ref, bn), j, nil)
			us := func() any { if alEq(ins, alSym("fail")) { return alSym("fail") }; return xaBeLeafRwR14Uses(ref, n, xaBeLeafRwSites(ref, n), nil, nth(2, st)) }()
			if alEq(us, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafRwR14Close(
					ref,
					xaAppendFast(ins, xaAppendFast(alHead(us), alTail(work))),
					[]any{alPut(nth(0, st), n, alCons(bn, j)), alCons(n, nth(1, st)), alTail(us)},
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Incoming arguments at position j: the `val` parameters of non-entry blocks among them (to visit), or 'fail when an
// argument is not a `val` variable.
func xaBeLeafRwR14Ins(ref any, rs any, j any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		a := nth(j, nth(2, alHead(rs)))
		y := xaBeLeafRwVname(a)
		d := func() any { if alTruthy(y) { return xaBeLeafRwDef(ref, y) }; return nil }()
		if ((y == nil) || (!(alEqual(xaBeLeafRwTy(ref, y), "val")))) {
			return alSym("fail")
		} else if (pairp(d) &&
			alEq(alTail(d), alSym("param")) &&
			(!(alEqual(alHead(d), alHead(alGet(ref, "order")))))) {
			return xaBeLeafRwR14Ins(ref, alTail(rs), j, alCons(y, acc))
		} else {
			return xaBeLeafRwR14Ins(ref, alTail(rs), j, acc)
		}
	}
}

// Reads of member n over its sites ss: `(params-to-visit . words)` or 'fail.
func xaBeLeafRwR14Uses(ref any, n any, ss any, work any, ws any) any {
	if (ss == nil) {
		return alCons(work, ws)
	} else {
		s := alHead(ss)
		ins := nth(2, s)
		if (alEq(nth(1, s), alSym("inst")) &&
			alEqual(xaBeLeafRwOp(ins), "l.val.bits") &&
			(xaListLen(xaAirInstArgs(ins)) == 1) &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(ins, 0), n)) &&
			alEqual(xaBeLeafRwDty(ins), "i64") &&
			(!(alTruthy(xaBeLeafRwR14CmpReadP(xaBeLeafRwSites(ref, xaBeLeafRwD0(ins))))))) {
			return xaBeLeafRwR14Uses(ref, n, alTail(ss), work, alCons(alCons(nth(0, s), ins), ws))
		} else if (alEq(nth(1, s), alSym("term")) &&
			(!(alEqual(alStr(xaAirTermOp(ins)), "switch"))) &&
			(xaBeLeafRwCountOps(xaAirTermArgs(ins), n, 0) == xaBeLeafRwCountRefArgs(xaBeLeafIvTermRefs(ins), n, 0))) {
			return xaBeLeafRwR14Uses(
				ref,
				n,
				alTail(ss),
				xaBeLeafRwIv8Targets(ref, xaBeLeafIvTermRefs(ins), n, work),
				ws,
			)
		} else {
			return alSym("fail")
		}
	}
}

// True when some read in ss is a compare: a carrier whose word is compared is a loop counter or bound, which the
// interval analysis models as a counted-loop closed form over the tagged word, so R14 leaves it tagged.
func xaBeLeafRwR14CmpReadP(ss any) any {
	if (ss == nil) {
		return nil
	} else if (alEq(nth(1, alHead(ss)), alSym("inst")) &&
		alTruthy(xaBeLeafIvCmpOpP(xaBeLeafRwOp(nth(2, alHead(ss)))))) {
		return true
	} else {
		return xaBeLeafRwR14CmpReadP(alTail(ss))
	}
}

// Replace argument j of the block reference into bn at slot (the `xa-be-leaf-iv-term-refs` numbering: 0 jump, 1/2 br,
// 3.. switch targets over arms and default) of block pbn's terminator by operand o; 'fail unless exactly one reference
// sits at that slot, targets bn and has an argument j.
func xaBeLeafRwR14SetArg(ref any, pbn any, bn any, slot any, j any, o any) any {
	tm := xaBeLeafRbTerm(xaBeLeafRwBlk(ref, pbn))
	op := alStr(xaAirTermOp(tm))
	ta := xaAirTermArgs(tm)
	r := func() any {
		if alEqual(op, "jump") {
			return xaBeLeafRwR14Args(ta, 0, bn, slot, j, o, nil, 0)
		} else if ((alEqual(op, "br") || alEqual(op, "switch")) && pairp(ta)) {
			rr := xaBeLeafRwR14Args(
				alTail(ta),
				func() any { if alEqual(op, "br") { return 1 }; return 3 }(),
				bn,
				slot,
				j,
				o,
				nil,
				0,
			)
			return alCons(alCons(alHead(ta), alHead(rr)), alTail(rr))
		} else {
			return alCons(nil, 0)
		}
	}()
	if (!(alTail(r) == 1)) {
		return alSym("fail")
	} else {
		return xaBeLeafRwSetTerm(
			ref,
			pbn,
			xaAirMkTerm(xaAirTermOp(tm), alHead(r), xaAirTermSrc(tm), xaAirTermAttrs(tm)),
		)
	}
}

// Walk terminator operands as from slot k like `xa-be-leaf-iv-brefs` (a bare `blk-ref` or a `sw-arm` around one takes a
// slot): `(operands . hits)` with the reference at slot rewritten when it targets bn and has an argument j.
func xaBeLeafRwR14Args(as any, k any, bn any, slot any, j any, o any, acc any, hit any) any {
	if (as == nil) {
		return alCons(reverse(acc), hit)
	} else if (pairp(alHead(as)) && alEq(alHead(alHead(as)), alSym("blk-ref"))) {
		ok := ((k == slot) && alEqual(nth(1, alHead(as)), bn) && (j < xaListLen(nth(2, alHead(as)))))
		return xaBeLeafRwR14Args(
			alTail(as),
			alWrap((k + 1)),
			bn,
			slot,
			j,
			o,
			alCons(func() any { if alTruthy(ok) { return []any{alSym("blk-ref"), bn, xaBeLeafRwR14Nth(nth(2, alHead(as)), j, o, nil)} }; return alHead(as) }(), acc),
			func() any { if alTruthy(ok) { return alWrap((hit + 1)) }; return hit }(),
		)
	} else if (pairp(alHead(as)) &&
		alEq(alHead(alHead(as)), alSym("sw-arm")) &&
		pairp(alTail(alTail(alHead(as)))) &&
		pairp(nth(2, alHead(as))) &&
		alEq(alHead(nth(2, alHead(as))), alSym("blk-ref"))) {
		br := nth(2, alHead(as))
		ok := ((k == slot) && alEqual(nth(1, br), bn) && (j < xaListLen(nth(2, br))))
		return xaBeLeafRwR14Args(
			alTail(as),
			alWrap((k + 1)),
			bn,
			slot,
			j,
			o,
			alCons(func() any {
				if alTruthy(ok) {
					return []any{
						alSym("sw-arm"),
						nth(1, alHead(as)),
						[]any{alSym("blk-ref"), bn, xaBeLeafRwR14Nth(nth(2, br), j, o, nil)},
					}
				} else {
					return alHead(as)
				}
			}(), acc),
			func() any { if alTruthy(ok) { return alWrap((hit + 1)) }; return hit }(),
		)
	} else {
		return xaBeLeafRwR14Args(alTail(as), k, bn, slot, j, o, alCons(alHead(as), acc), hit)
	}
}

func xaBeLeafRwR14Nth(xs any, j any, o any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (j == 0) {
		return xaRevPrepend(acc, alCons(o, alTail(xs)))
	} else {
		return xaBeLeafRwR14Nth(alTail(xs), alWrap((j - 1)), o, alCons(alHead(xs), acc))
	}
}

// Append instructions is to the end of block bn (before its terminator).
func xaBeLeafRwAppendInsts(ref any, bn any, is any) any {
	b := xaBeLeafRwBlk(ref, bn)
	return xaBeLeafRwPutBlk(
		ref,
		xaBeLeafRbMk(
			bn,
			xaBeLeafRbParams(b),
			xaAppendFast(xaBeLeafRbInsts(b), is),
			xaBeLeafRbTerm(b),
			xaBeLeafRbAttrs(b),
		),
	)
}

// Raw entering value of a non-member `val` argument y, computed at the end of predecessor pbn: the immediate n when y
// is the fixnum constant `(h.const (i n))`, `(l.sar w (i 3))` when y is `(l.fix.word w)` (whose bits are w with the
// low 3 bits cleared), else `(l.sar (l.val.bits y) (i 3))`. A `(attr tag0 t)` fix.word emits a plain move (its bits are
// w itself), so it is unwrapped only when the analysis an (of the ref before R14) proves `Z(w)`; otherwise the third
// form keeps y live, and the final obligations re-check it (`xa-be-leaf-ub-vals-fx-p`). Returns `(ref . operand)`.
func xaBeLeafRwR14Raw(ref any, an any, pbn any, y any) any {
	fi := xaBeLeafRwDop(ref, y, "l.fix.word")
	w0 := xaBeLeafRwR14Fixw(ref, y)
	w := func() any {
		if (alTruthy(w0) &&
			((!(alTruthy(xaBeX64AttrFlagP(xaAirInstAttrs(fi), "tag0")))) ||
				alTruthy(xaBeLeafRwR14ZP(ref, an, y, w0)))) {
			return w0
		} else {
			return nil
		}
	}()
	fr := xaBeLeafRwFreshes(ref, []any{alCat(y, "_r14w"), alCat(y, "_r14r")}, nil)
	wn := nth(0, alHead(fr))
	tn := nth(1, alHead(fr))
	if alTruthy(xaBeLeafRwR14Const(ref, y)) {
		return alCons(ref, []any{alSym("imm-i"), xaBeLeafRwR14Const(ref, y)})
	} else if alTruthy(w) {
		return alCons(xaBeLeafRwAppendInsts(
			alTail(fr),
			pbn,
			[]any{xaBeLeafRwMk(tn, "i64", "l.sar", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 3}})},
		), []any{alSym("var"), tn})
	} else {
		return alCons(xaBeLeafRwAppendInsts(
			alTail(fr),
			pbn,
			[]any{
				xaBeLeafRwMk(wn, "i64", "l.val.bits", []any{[]any{alSym("var"), y}}),
				xaBeLeafRwMk(tn, "i64", "l.sar", []any{[]any{alSym("var"), wn}, []any{alSym("imm-i"), 3}}),
			},
		), []any{alSym("var"), tn})
	}
}

// The `i64` variable w when y is defined by `(l.fix.word w)` with exactly one operand, else nil (the one matcher of
// `xa-be-leaf-rw-r14-raw` and `xa-be-leaf-rw-r14-need-rs`).
func xaBeLeafRwR14Fixw(ref any, y any) any {
	fi := func() any { if alTruthy(y) { return xaBeLeafRwDop(ref, y, "l.fix.word") }; return nil }()
	w := func() any { if (alTruthy(fi) && (xaListLen(xaAirInstArgs(fi)) == 1)) { return xaBeLeafRwVname(xaBeLeafRwArg(fi, 0)) }; return nil }()
	if (alTruthy(w) && alEqual(xaBeLeafRwTy(ref, w), "i64")) {
		return w
	} else {
		return nil
	}
}

// True when `Z(w)` (low 3 bits zero) holds: structurally for `(l.and x (i m))` with m a multiple of 8 or `(l.shl x (i k))`
// with `3 <= k <= 63`, else when the analysis an proves it at the block defining y (false when an is nil or 'fail).
func xaBeLeafRwR14ZP(ref any, an any, y any, w any) any {
	d := xaBeLeafRwDef(ref, y)
	return alOr(
		xaBeLeafRwR14ZsP(ref, w),
		func() any {
			return alAnd(
				an,
				func() any {
					return alAnd(
						(!(alEq(an, alSym("fail")))),
						func() any {
							return alAnd(
								pairp(d),
								func() any {
									return alAnd(
										(!(alEq(xaBeLeafRwAv(an, alHead(d), []any{alSym("var"), w}), alSym("bot")))),
										func() any {
											return xaBeLeafIvZ(xaBeLeafRwAv(an, alHead(d), []any{alSym("var"), w}))
										},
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

// Structural `Z(w)`: w is an `i64` `(l.and x (i m))` (either operand order) with m's word a multiple of 8, or
// `(l.shl x (i k))` with `3 <= k <= 63`.
func xaBeLeafRwR14ZsP(ref any, w any) any {
	ai := xaBeLeafRwDop(ref, w, "l.and")
	si := xaBeLeafRwShiftSrc(ref, w, "l.shl", 63)
	return alOr(
		alAnd(si, func() any { return (alTail(si) >= 3) }),
		func() any {
			return alAnd(
				ai,
				func() any {
					return alAnd(
						(xaListLen(xaAirInstArgs(ai)) == 2),
						func() any {
							return alAnd(
								alEqual(xaBeLeafRwDty(ai), "i64"),
								func() any {
									return alOr(
										xaBeLeafRwR14M8P(xaBeLeafRwArg(ai, 0)),
										func() any {
											return xaBeLeafRwR14M8P(xaBeLeafRwArg(ai, 1))
										},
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

func xaBeLeafRwR14M8P(o any) any {
	v := xaBeLeafRwImmS(o)
	return alAnd(v, func() any { return (alMod(v, 8) == 0) })
}

// True when some non-member argument entering a member is a `tag0` fix.word whose `Z` is not structural (the
// analysis is then needed by `xa-be-leaf-rw-r14-raw`).
func xaBeLeafRwR14NeedAnP(ref any, mem any, ms any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwR14NeedRs(
		ref,
		mem,
		xaBeLeafRwRefsTo(ref, alHead(alGet(mem, alHead(ms)))),
		alTail(alGet(mem, alHead(ms))),
	)) {
		return true
	} else {
		return xaBeLeafRwR14NeedAnP(ref, mem, alTail(ms))
	}
}

func xaBeLeafRwR14NeedRs(ref any, mem any, rs any, j any) any {
	if (rs == nil) {
		return nil
	} else {
		y := xaBeLeafRwVname(nth(j, nth(2, alHead(rs))))
		w := func() any { if (alTruthy(y) && (!(alHas(mem, y)))) { return xaBeLeafRwR14Fixw(ref, y) }; return nil }()
		return alOr(
			alAnd(
				w,
				func() any {
					return alAnd(
						xaBeX64AttrFlagP(xaAirInstAttrs(xaBeLeafRwDop(ref, y, "l.fix.word")), "tag0"),
						func() any {
							return (!(alTruthy(xaBeLeafRwR14ZsP(ref, w))))
						},
					)
				},
			),
			func() any {
				return xaBeLeafRwR14NeedRs(ref, mem, alTail(rs), j)
			},
		)
	}
}

// The fixnum n of y when y is `(h.const (i n))` with n in the signed 61-bit range (its word is `n << 3`), else nil.
func xaBeLeafRwR14Const(ref any, y any) any {
	i := xaBeLeafRwDop(ref, y, "h.const")
	a := func() any { if alTruthy(i) { return xaBeLeafRwArg(i, 0) }; return nil }()
	if (pairp(a) && alEq(alHead(a), alSym("imm-i")) && alTruthy(xaBeLeafIvFixP(nth(1, a)))) {
		return nth(1, a)
	} else {
		return nil
	}
}

// Rewrite every non-member argument of every reference into member parameter (bn . j) to its raw entering value,
// deleting an argument definition (such as its `l.fix.word`) that is pure and left unread.
func xaBeLeafRwR14Edges(ref any, an any, mem any, ms any) any {
	if (ms == nil) {
		return ref
	} else {
		bj := alGet(mem, alHead(ms))
		r1 := xaBeLeafRwR14Refs(ref, an, mem, alHead(bj), xaBeLeafRwRefsTo(ref, alHead(bj)), alTail(bj))
		if alEq(r1, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafRwR14Edges(r1, an, mem, alTail(ms))
		}
	}
}

// Rewrite the references rs `(pbn slot args)` into member parameter (bn . j); 'fail when one cannot be matched.
func xaBeLeafRwR14Refs(ref any, an any, mem any, bn any, rs any, j any) any {
	if (rs == nil) {
		return ref
	} else {
		r := alHead(rs)
		y := xaBeLeafRwVname(nth(j, nth(2, r)))
		if alHas(mem, y) {
			return xaBeLeafRwR14Refs(ref, an, mem, bn, alTail(rs), j)
		} else {
			rr := xaBeLeafRwR14Raw(ref, an, nth(0, r), y)
			r1 := xaBeLeafRwR14SetArg(alHead(rr), nth(0, r), bn, nth(1, r), j, alTail(rr))
			yi := func() any { if alEq(r1, alSym("fail")) { return nil }; return xaBeLeafRwDinst(r1, y) }()
			if alEq(r1, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafRwR14Refs(
					func() any { if (alTruthy(yi) && (xaBeLeafRwNuses(r1, y) == 0) && alTruthy(xaBeLeafRwPureP(yi))) { return xaBeLeafRwDelDef(r1, y, alSym("r14")) }; return r1 }(),
					an,
					mem,
					bn,
					alTail(rs),
					j,
				)
			}
		}
	}
}

// (R14) Raw loop-carried fixnum carriers: a closed network of non-entry `val` block parameters (seeded at q) whose
// only reads are `(l.val.bits m)` words and edges into the network becomes `i64` parameters holding `w >> 3` (w the
// fixnum word). Every word becomes `(l.shl m (i 3))`; every entering non-member argument becomes `(l.sar w (i 3))` of
// its fix.word operand or of its `l.val.bits`. Exact: a fixnum word has its low 3 bits zero (every `val` left in the
// clone is re-checked `Z` by the final obligations), so `shl (sar w 3) 3` is the word itself.
func xaBeLeafRwR14(ref any, q any) any {
	st := xaBeLeafRwR14Close(ref, []any{q}, []any{map[any]any{}, nil, nil}, 64)
	if (alEq(st, alSym("fail")) ||
		(nth(1, st) == nil) ||
		(!(alTruthy(xaBeLeafRwR14ClosedP(ref, nth(1, st), nth(1, st))))) ||
		(!(alTruthy(xaBeLeafRwR14LoopP(ref, nth(0, st), nth(1, st))))) ||
		(!(alTruthy(xaBeLeafRwR14MaskedP(ref, nth(0, st), nth(1, st)))))) {
		return alSym("fail")
	} else {
		ra := func() any { if alTruthy(xaBeLeafRwR14NeedAnP(ref, nth(0, st), nth(1, st))) { return xaBeLeafRwAn(ref) }; return nil }()
		ref1 := func() any { if alTruthy(ra) { return alHead(ra) }; return ref }()
		an := func() any { if alTruthy(ra) { return alTail(ra) }; return nil }()
		r1 := xaBeLeafRwR14Edges(ref1, an, nth(0, st), nth(1, st))
		r2 := func() any { if alEq(r1, alSym("fail")) { return alSym("fail") }; return xaBeLeafRwPtrWords(r1, nth(2, st)) }()
		r3 := func() any { if alEq(r2, alSym("fail")) { return alSym("fail") }; return xaBeLeafRwRetypeAll(r2, nth(1, st), "i64") }()
		if (alEq(r3, alSym("fail")) || (!(alTruthy(xaBeLeafRwClosureEmptyP(r3, nth(1, st)))))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(xaBeLeafRwLog(r3, []any{alSym("r14"), q}))
		}
	}
}

// True when some member of ms is a parameter of a block on a CFG cycle (a loop-carried value; straight-line joins keep
// their tagged carriers, where the raw form only adds rescaling).
func xaBeLeafRwR14LoopP(ref any, mem any, ms any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbCyclicP(ref, alHead(alGet(mem, alHead(ms))))) {
		return true
	} else {
		return xaBeLeafRwR14LoopP(ref, mem, alTail(ms))
	}
}

// Profitability filter of R14: every non-member value entering a member from a predecessor on a CFG cycle is
// `(l.fix.word (l.and x (i m)))` with `m >= 0` (a masked value) or `(l.fix.word (l.shl x (i 3)))` (a re-tagged raw value),
// whose raw forms need no wrap normalization (an unmasked loop-carried sum keeps a `shl 3` / `sar 3` pair per iteration
// in raw form, so it stays tagged).
func xaBeLeafRwR14MaskedP(ref any, mem any, ms any) any {
	if (ms == nil) {
		return true
	} else if alTruthy(xaBeLeafRwR14MaskedRs(
		ref,
		mem,
		xaBeLeafRwRefsTo(ref, alHead(alGet(mem, alHead(ms)))),
		alTail(alGet(mem, alHead(ms))),
	)) {
		return xaBeLeafRwR14MaskedP(ref, mem, alTail(ms))
	} else {
		return nil
	}
}

func xaBeLeafRwR14MaskedRs(ref any, mem any, rs any, j any) any {
	if (rs == nil) {
		return true
	} else {
		y := xaBeLeafRwVname(nth(j, nth(2, alHead(rs))))
		fi := func() any { if alTruthy(y) { return xaBeLeafRwDop(ref, y, "l.fix.word") }; return nil }()
		wn := func() any { if alTruthy(fi) { return xaBeLeafRwVname(xaBeLeafRwArg(fi, 0)) }; return nil }()
		ai := func() any { if alTruthy(wn) { return xaBeLeafRwDop(ref, wn, "l.and") }; return nil }()
		ok := alOr(
			alHas(mem, y),
			func() any {
				return alOr(
					(!(alTruthy(xaBeLeafUbCyclicP(ref, nth(0, alHead(rs)))))),
					func() any {
						return alOr(
							alAnd(
								ai,
								func() any {
									return alOr(
										xaBeLeafRwR12Mask(xaBeLeafRwArg(ai, 1), 0),
										func() any {
											return xaBeLeafRwR12Mask(xaBeLeafRwArg(ai, 0), 0)
										},
									)
								},
							),
							func() any {
								return alAnd(
									wn,
									func() any {
										return alAnd(xaBeLeafRwShlSrc(ref, wn), func() any { return (alTail(xaBeLeafRwShlSrc(ref, wn)) == 3) })
									},
								)
							},
						)
					},
				)
			},
		)
		return alAnd(ok, func() any { return xaBeLeafRwR14MaskedRs(ref, mem, alTail(rs), j) })
	}
}

// True when every edge read of each member of ms passes it only into members of pset.
func xaBeLeafRwR14ClosedP(ref any, ms any, pset any) any {
	if (ms == nil) {
		return true
	} else if alTruthy(xaBeLeafRwR14EdgesInP(ref, alHead(ms), xaBeLeafRwSites(ref, alHead(ms)), pset)) {
		return xaBeLeafRwR14ClosedP(ref, alTail(ms), pset)
	} else {
		return nil
	}
}

func xaBeLeafRwR14EdgesInP(ref any, n any, ss any, pset any) any {
	if (ss == nil) {
		return true
	} else if alEq(nth(1, alHead(ss)), alSym("inst")) {
		return xaBeLeafRwR14EdgesInP(ref, n, alTail(ss), pset)
	} else if alTruthy(xaBeLeafRwEdgeSiteP(ref, alHead(ss), n, pset)) {
		return xaBeLeafRwR14EdgesInP(ref, n, alTail(ss), pset)
	} else {
		return nil
	}
}

