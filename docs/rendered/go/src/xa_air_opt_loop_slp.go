// [Alien pure view (go) | 205 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Normalized relation (rel . t-on-true) of a header comparison `cop` read as `A rel B` with A its first operand, or
// its second when `swapped` (`(l.lt B A)` is `not (A <= B)`); nil for any other opcode.
func xaAirOptLvURel(cop any, swapped any) any {
	if alEqual(cop, "l.lt") {
		if alTruthy(swapped) {
			return alCons(alSym("le"), nil)
		} else {
			return alCons(alSym("lt"), true)
		}
	} else if alEqual(cop, "l.le") {
		if alTruthy(swapped) {
			return alCons(alSym("lt"), nil)
		} else {
			return alCons(alSym("le"), true)
		}
	} else if alEqual(cop, "l.gt") {
		if alTruthy(swapped) {
			return alCons(alSym("lt"), true)
		} else {
			return alCons(alSym("le"), nil)
		}
	} else if alEqual(cop, "l.ge") {
		if alTruthy(swapped) {
			return alCons(alSym("le"), true)
		} else {
			return alCons(alSym("lt"), nil)
		}
	} else {
		return nil
	}
}

// IV side of a guard operand.
func xaAirOptLvUXside(a any, h any, fx any) any {
	op := xaAirOptLoopDefOp(a, fx)
	aa := func() any { if alEqual(op, "l.add") { return xaAirOptLoopDefArgs(a, fx) }; return nil }()
	c0 := func() any { if (xaListLen(aa) == 2) { return xaAirOptLoopImm(nth(1, aa)) }; return nil }()
	c1 := func() any { if (xaListLen(aa) == 2) { return xaAirOptLoopImm(nth(0, aa)) }; return nil }()
	xc := func() any {
		if numberp(c0) {
			return alCons(nth(0, aa), c0)
		} else if numberp(c1) {
			return alCons(nth(1, aa), c1)
		} else {
			return alCons(a, 0)
		}
	}()
	x := alHead(xc)
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), h))
	xop := xaAirOptLoopDefOp(x, fx)
	pv := func() any {
		if (!alTruthy(xaAirOptLicmVarP(x))) {
			return nil
		} else if alEqual(xop, "l.val.bits") {
			return alHead(xaAirOptLoopDefArgs(x, fx))
		} else {
			return x
		}
	}()
	k := func() any { if alTruthy(xaAirOptLicmVarP(pv)) { return xaAirOptLoopParamIdx(hps, nth(1, pv), 0) }; return -1 }()
	pty := func() any { if (k < 0) { return nil }; return nth(1, nth(k, hps)) }()
	tagged := alAnd(
		alEqual(pty, "val"),
		func() any {
			return alAnd(
				alEqual(xop, "l.val.bits"),
				func() any {
					return xaAirOptLicmTagP(nth(2, nth(k, hps)), "fix")
				},
			)
		},
	)
	c := alTail(xc)
	if ((k >= 0) &&
		(c >= 0) &&
		(c < 1048576) &&
		(alTruthy(tagged) || (alEqual(pty, "i64") && (!(alEqual(xop, "l.val.bits"))))) &&
		((!alTruthy(tagged)) || ((c & 7) == 0)) &&
		(!(alTruthy(xaAirOptLoopAllLatchesInvP(
			alGet(alVecRef(fx, 6), h),
			xaAirBlkName(alVecRef(alVecRef(fx, 0), h)),
			nth(1, pv),
			k,
			alVecRef(fx, 0),
		))))) {
		return []any{k, nth(1, pv), tagged, c, x}
	} else {
		return nil
	}
}

// Guard of a two-latch header `h`: #(t-ref e-ref pidx pname tagged c rel l-opnd x-opnd) where the main arm T runs
// while `X + c REL L` (REL 'lt or 'le) holds and E is the remainder arm, or nil.
func xaAirOptLvUGuard(h any, fx any) any {
	term := xaAirBlkTerm(alVecRef(alVecRef(fx, 0), h))
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	ok := alAnd(
		(!(term == nil)),
		func() any {
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"),
				func() any {
					return alAnd(
						(xaListLen(args) == 3),
						func() any {
							return alAnd(
								xaAirOptLicmVarP(nth(0, args)),
								func() any {
									return alAnd(
										xaAirOptLoopRefP(nth(1, args)),
										func() any {
											return alAnd(
												xaAirOptLoopRefP(nth(2, args)),
												func() any {
													return alEqual(xaAirOptLoopDblk(nth(1, nth(0, args)), fx), h)
												},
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
	cop := func() any { if alTruthy(ok) { return xaAirOptLoopDefOp(nth(0, args), fx) }; return nil }()
	ca := func() any { if alTruthy(ok) { return xaAirOptLoopDefArgs(nth(0, args), fx) }; return nil }()
	s0 := func() any { if (xaListLen(ca) == 2) { return xaAirOptLvUXside(nth(0, ca), h, fx) }; return nil }()
	s1 := func() any { if ((s0 == nil) && (xaListLen(ca) == 2)) { return xaAirOptLvUXside(nth(1, ca), h, fx) }; return nil }()
	rl := func() any {
		if (!(s0 == nil)) {
			return xaAirOptLvURel(cop, nil)
		} else if (!(s1 == nil)) {
			return xaAirOptLvURel(cop, true)
		} else {
			return nil
		}
	}()
	xs := func() any { if (s0 == nil) { return s1 }; return s0 }()
	if (rl == nil) {
		return nil
	} else {
		return []any{
			nth(func() any { if alTruthy(alTail(rl)) { return 1 }; return 2 }(), args),
			nth(func() any { if alTruthy(alTail(rl)) { return 2 }; return 1 }(), args),
			nth(0, xs),
			nth(1, xs),
			nth(2, xs),
			nth(3, xs),
			alHead(rl),
			func() any { if (s0 == nil) { return nth(0, ca) }; return nth(1, ca) }(),
			nth(4, xs),
		}
	}
}

// True when no block of `bids` other than `h` lies in the block-id map `other`.
func xaAirOptLvUDisjP(bids any, h int64, other any) any {
	if (bids == nil) {
		return true
	} else if ((!(alHead(bids) == h)) && alHas(other, alHead(bids))) {
		return nil
	} else {
		return xaAirOptLvUDisjP(alTail(bids), h, other)
	}
}

// Virtual canonical loop #(h body bids latch pre hname la pa) of the main arm of two-latch header `h` with guard.
func xaAirOptLvURec(h any, g any, fx any) any {
	blocks := alVecRef(fx, 0)
	predsM := alVecRef(fx, 3)
	latches := alGet(alVecRef(fx, 6), h)
	ti := alGet(alVecRef(fx, 1), nth(1, alVecRef(g, 0)))
	ei := alGet(alVecRef(fx, 1), nth(1, alVecRef(g, 1)))
	two := (pairp(latches) &&
		pairp(alTail(latches)) &&
		(alTail(alTail(latches)) == nil) &&
		numberp(ti) &&
		numberp(ei))
	b1 := func() any {
		if alTruthy(two) {
			return xaAirOptLicmBodyWl(
				[]any{alHead(latches)},
				alPut(map[any]any{}, h, true),
				predsM,
				alVecRef(fx, 7),
			)
		} else {
			return nil
		}
	}()
	b2 := func() any {
		if alTruthy(two) {
			return xaAirOptLicmBodyWl(
				[]any{nth(1, latches)},
				alPut(map[any]any{}, h, true),
				predsM,
				alVecRef(fx, 7),
			)
		} else {
			return nil
		}
	}()
	m1 := alAnd(
		two,
		func() any {
			return (alHas(b1, ti) && (!(alHas(b1, ei))) && alHas(b2, ei) && (!(alHas(b2, ti))))
		},
	)
	m2 := alAnd(
		two,
		func() any {
			return (alHas(b2, ti) && (!(alHas(b2, ei))) && alHas(b1, ei) && (!(alHas(b1, ti))))
		},
	)
	bm := func() any {
		if alTruthy(m1) {
			return b1
		} else if alTruthy(m2) {
			return b2
		} else {
			return nil
		}
	}()
	bo := func() any { if alTruthy(m1) { return b2 }; return b1 }()
	bids := func() any { if (bm == nil) { return nil }; return xaAirOptLicmBodyOrder(alVecRef(fx, 4), bm, nil) }()
	outs := func() any { if (bm == nil) { return nil }; return xaAirOptLicmOutsidePreds(xaAirOptLicmOutsidePreds(alGet(predsM, h), bm, nil), bo, nil) }()
	pre := func() any {
		if (bm == nil) {
			return nil
		} else if (h == 0) {
			if (outs == nil) {
				return alSym("entry")
			} else {
				return nil
			}
		} else if (pairp(outs) && (alTail(outs) == nil)) {
			return alHead(outs)
		} else {
			return nil
		}
	}()
	lat := func() any { if alTruthy(m1) { return alHead(latches) }; return nth(1, latches) }()
	hname := xaAirBlkName(alVecRef(blocks, h))
	if ((pre == nil) ||
		(xaListLen(bids) > 96) ||
		(!(alTruthy(xaAirOptLvUDisjP(bids, h, bo)))) ||
		(!(alEqual(alGet(predsM, ti), []any{h}))) ||
		alTruthy(xaAirOptLoopNestedP(bids, h, alVecRef(fx, 6)))) {
		return nil
	} else if alEq(pre, alSym("entry")) {
		return alSym("entry")
	} else {
		la := xaAirOptLoopEdgeArgs(alVecRef(blocks, lat), hname)
		pa := xaAirOptLoopEdgeArgs(alVecRef(blocks, pre), hname)
		if (alEq(la, alSym("no")) || alEq(pa, alSym("no"))) {
			return nil
		} else {
			return []any{h, bm, bids, lat, pre, hname, la, pa}
		}
	}
}

// IV record #(pidx pname pval x l step t-ref e-ref 'add nil nil nil k span) of a two-latch main arm, whose latch.
func xaAirOptLvUIv(lp any, g any, fx any) any {
	pidx := alVecRef(g, 2)
	pval := alVecRef(g, 4)
	d := xaAirOptLoopPlainStep(nth(pidx, alVecRef(lp, 6)), alVecRef(g, 3), pval, fx)
	c := alVecRef(g, 5)
	kg := func() any { if alEq(alVecRef(g, 6), alSym("lt")) { return alWrap((c + func() any { if alTruthy(pval) { return 8 }; return 1 }())) }; return c }()
	k := func() any { if (numberp(d) && (d > kg)) { return d }; return kg }()
	if numberp(d) {
		return []any{
			pidx,
			alVecRef(g, 3),
			pval,
			alVecRef(g, 8),
			alVecRef(g, 7),
			d,
			alVecRef(g, 0),
			alVecRef(g, 1),
			alSym("add"),
			nil,
			nil,
			nil,
			k,
			0,
		}
	} else {
		return nil
	}
}

// Operand `a` resolved through the hot-path block-parameter bindings `pb`.
func xaAirOptLvURes(a any, pb any, d int64) any {
	if (alTruthy(xaAirOptLicmVarP(a)) && alHas(pb, nth(1, a)) && (d < 64)) {
		return xaAirOptLvURes(alGet(pb, nth(1, a)), pb, alWrap((d + 1)))
	} else {
		return a
	}
}

// True when `(l.load (type f64|f32) V (i off))` reads an immutable constant datum (`(h.const (data ...))`) at off >= 0.
// local
func xaAirOptLvUConstldP(args any, pb any, fx any) any {
	return alAnd(
		(xaListLen(args) == 3),
		func() any {
			return alAnd(
				pairp(nth(0, args)),
				func() any {
					return alAnd(
						alEq(alHead(nth(0, args)), alSym("imm-type")),
						func() any {
							return alAnd(
								func() any {
									ty := alStr(nth(1, nth(0, args)))
									return (alEqual(ty, "f64") || alEqual(ty, "f32"))
								}(),
								func() any {
									return func() any {
										v := xaAirOptLvURes(nth(1, args), pb, 0)
										off := xaAirOptLoopImm(nth(2, args))
										dins := func() any { if alTruthy(xaAirOptLicmVarP(v)) { return xaAirOptLoopDef(nth(1, v), fx) }; return nil }()
										da := func() any { if ((!(dins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(dins)), "h.const")) { return xaAirInstArgs(dins) }; return nil }()
										return (numberp(off) &&
											(off >= 0) &&
											pairp(da) &&
											(alTail(da) == nil) &&
											pairp(alHead(da)) &&
											alEq(alHead(alHead(da)), alSym("imm-data")))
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

// True when `(l.load (type T) V (i off))` reads an immutable packed-vector/string length word or constant float datum.
func xaAirOptLvULenldP(args any, pb any, fx any) any {
	return alOr(
		xaAirOptLvUConstldP(args, pb, fx),
		func() any {
			return alAnd(
				(xaListLen(args) == 3),
				func() any {
					return alAnd(
						pairp(nth(0, args)),
						func() any {
							return alAnd(
								alEq(alHead(nth(0, args)), alSym("imm-type")),
								func() any {
									return alAnd(
										alEqual(alStr(nth(1, nth(0, args))), "i64"),
										func() any {
											return func() any {
												v := xaAirOptLvURes(nth(1, args), pb, 0)
												f := func() any { if alTruthy(xaAirOptLicmVarP(v)) { return xaAirOptLicmFactsOf(nth(1, v), alVecRef(fx, 2)) }; return nil }()
												off := xaAirOptLoopImm(nth(2, args))
												return alOr(
													alAnd(alEqual(off, 3), func() any { return xaAirOptLicmPvecKindP(f) }),
													func() any {
														return alAnd(alEqual(off, 6), func() any { return xaAirOptLoopKindP(f, "string") })
													},
												)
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

// Walk class of a main-arm instruction.
func xaAirOptLvUClass(ins any, pb any, fx any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if (alEq(xaAirOptLicmOpClass(op), alSym("pure")) && (!(alEqual(op, "l.sym.addr")))) {
		return alSym("emit")
	} else if alTruthy(xaAirOptLvCmpOpP(op)) {
		return alSym("emit")
	} else if alEqual(op, "l.load") {
		if alTruthy(xaAirOptLvULenldP(args, pb, fx)) {
			return alSym("emit")
		} else {
			return nil
		}
	} else if alEqual(op, "l.loadx") {
		return alSym("ld")
	} else if alEqual(op, "l.storex") {
		if ((xaListLen(args) == 6) &&
			pairp(nth(0, args)) &&
			alEq(alHead(nth(0, args)), alSym("imm-type")) &&
			alTruthy(xaAirOptLicmStrInP(alStr(nth(1, nth(0, args))), []any{"f64", "i64", "i32", "i16", "i8", "f32"}))) {
			return alSym("st")
		} else {
			return nil
		}
	} else if (alEqual(op, "call.rt") && alEqual(xaAirVCalleeName(args), "rt_w1d_vec_writable")) {
		return alSym("wr")
	} else if alTruthy(xaAirOptLicmSandboxTcP(op, args)) {
		return alSym("sb")
	} else {
		return nil
	}
}

// Walk state #(env pb items lds sts chks taken n la lar) with field `i` replaced by `v`.
func xaAirOptLvUWs(ws any, i int64, v any) any {
	return []any{
		func() any { if (i == 0) { return v }; return alVecRef(ws, 0) }(),
		func() any { if (i == 1) { return v }; return alVecRef(ws, 1) }(),
		func() any { if (i == 2) { return v }; return alVecRef(ws, 2) }(),
		func() any { if (i == 3) { return v }; return alVecRef(ws, 3) }(),
		func() any { if (i == 4) { return v }; return alVecRef(ws, 4) }(),
		func() any { if (i == 5) { return v }; return alVecRef(ws, 5) }(),
		func() any { if (i == 6) { return v }; return alVecRef(ws, 6) }(),
		func() any { if (i == 7) { return v }; return alVecRef(ws, 7) }(),
		func() any { if (i == 8) { return v }; return alVecRef(ws, 8) }(),
		func() any { if (i == 9) { return v }; return alVecRef(ws, 9) }(),
	}
}

// Appends main-arm instruction `ins` of class `cls` to the walk state.
func xaAirOptLvUInst(ins any, cls any, ws any, fx any) any {
	ds := xaAirInstDsts(ins)
	if (alEq(cls, alSym("wr")) || alEq(cls, alSym("sb"))) {
		if (pairp(ds) && (alTail(ds) == nil)) {
			return xaAirOptLvUWs(
				ws,
				0,
				alPut(alVecRef(ws, 0), nth(0, alHead(ds)), []any{alSym("imm-i"), func() any { if alEq(cls, alSym("wr")) { return 1 }; return 0 }()}),
			)
		} else {
			return nil
		}
	} else {
		r := xaAirOptLoopNameVals(ds, fx, alVecRef(ws, 0), alVecRef(ws, 6))
		si := xaAirOptSubstInst(ins, alVecRef(ws, 0))
		ni := xaAirMkInst(
			xaAirOptLoopRenDs(xaAirInstDsts(si), alHead(r), nil),
			xaAirInstOp(si),
			xaAirInstArgs(si),
			xaAirInstFacts(si),
			xaAirInstSrc(si),
			xaAirInstAttrs(si),
		)
		pos := alVecRef(ws, 7)
		return []any{
			alHead(r),
			alVecRef(ws, 1),
			alCons(alCons(cls, ni), alVecRef(ws, 2)),
			func() any { if (alEq(cls, alSym("ld")) && pairp(ds)) { return alPut(alVecRef(ws, 3), nth(0, alHead(ds)), alCons(pos, ins)) }; return alVecRef(ws, 3) }(),
			func() any { if alEq(cls, alSym("st")) { return alCons(alCons(pos, ins), alVecRef(ws, 4)) }; return alVecRef(ws, 4) }(),
			alVecRef(ws, 5),
			alTail(r),
			alWrap((pos + 1)),
			alVecRef(ws, 8),
			alVecRef(ws, 9),
		}
	}
}

// Appends the instructions.
func xaAirOptLvUInsts(insts any, i int64, n int64, ws any, fx any) any {
	if (i >= n) {
		return ws
	} else {
		ins := alVecRef(insts, i)
		cls := xaAirOptLvUClass(ins, alVecRef(ws, 1), fx)
		w1 := func() any { if (cls == nil) { return nil }; return xaAirOptLvUInst(ins, cls, ws, fx) }()
		if (w1 == nil) {
			return nil
		} else {
			return xaAirOptLvUInsts(insts, alWrap((i + 1)), n, w1, fx)
		}
	}
}

// Byte width of a supported SLP vector element type (`f64`/`i64` = 8, `f32`/`i32` = 4, `i8` = 1), else 0.
// local
func xaAirOptLvEb(ety any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "i64")) {
		return 8
	} else if (alEqual(ety, "f32") || alEqual(ety, "i32")) {
		return 4
	} else if alEqual(ety, "i8") {
		return 1
	} else {
		return 0
	}
}

// 128-bit lane count of a supported SLP vector element type (`f64`/`i64` = 2, `f32`/`i32` = 4, `i8` = 16), else 0.
// local
func xaAirOptLvVf(ety any) any {
	if (alEqual(ety, "f64") || alEqual(ety, "i64")) {
		return 2
	} else if (alEqual(ety, "f32") || alEqual(ety, "i32")) {
		return 4
	} else if alEqual(ety, "i8") {
		return 16
	} else {
		return 0
	}
}

// Map of `pwfc-<name>` proven-writable flag header parameter names of header block `hblk`.
// local
func xaAirOptLvUPwfMap(hps any, attrs any, m any) any {
	if (hps == nil) {
		return m
	} else if alTruthy(xaAirOptLicmTagP(attrs, alCat("pwfc-", nth(0, alHead(hps))))) {
		return xaAirOptLvUPwfMap(alTail(hps), attrs, alPut(m, nth(0, alHead(hps)), true))
	} else {
		return xaAirOptLvUPwfMap(alTail(hps), attrs, m)
	}
}

// True when block `bid` is a pure check-only PWF slow-check chain (`sandbox != 2` / `rt_w1d_vec_writable`, cold fail)
// joining directly into `fnm` within `steps` blocks (no loads or stores).
// local
func xaAirOptLvUPwfOkP(bid int64, fnm any, pb any, fx any, steps int64) any {
	if (steps <= 0) {
		return nil
	} else {
		blk := alVecRef(alVecRef(fx, 0), bid)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if (!((xaAirBlkParams(blk) == nil) &&
			(!(alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")))) &&
			alTruthy(xaAirOptLvUPwfInstsP(insts, 0, alLen(insts), pb, fx)) &&
			(!(term == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
			(xaListLen(args) == 3) &&
			alTruthy(xaAirOptLicmVarP(nth(0, args))) &&
			alTruthy(xaAirOptLoopRefP(nth(1, args))) &&
			(nth(2, nth(1, args)) == nil) &&
			alTruthy(xaAirOptLoopRefP(nth(2, args))))) {
			return nil
		} else {
			fi := alGet(alVecRef(fx, 1), nth(1, nth(2, args)))
			ck := xaAirOptLvUChk(nth(0, args), pb, fx)
			tnm := nth(1, nth(1, args))
			if (!(numberp(fi) &&
				alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(alVecRef(fx, 0), fi)), "cold")) &&
				pairp(ck) &&
				(alEq(alHead(ck), alSym("s")) || alEq(alHead(ck), alSym("w"))))) {
				return nil
			} else if alEqual(tnm, fnm) {
				return true
			} else {
				ti := alGet(alVecRef(fx, 1), tnm)
				return alAnd(
					numberp(ti),
					func() any {
						return xaAirOptLvUPwfOkP(ti, fnm, pb, fx, alWrap((steps - 1)))
					},
				)
			}
		}
	}
}

// True when every instruction.
// local
func xaAirOptLvUPwfInstsP(insts any, i int64, n int64, pb any, fx any) any {
	if (i >= n) {
		return true
	} else {
		cls := xaAirOptLvUClass(alVecRef(insts, i), pb, fx)
		if (alEq(cls, alSym("emit")) || alEq(cls, alSym("wr")) || alEq(cls, alSym("sb"))) {
			return xaAirOptLvUPwfInstsP(insts, alWrap((i + 1)), n, pb, fx)
		} else {
			return nil
		}
	}
}

// Check record of hot-path branch condition `c`.
func xaAirOptLvUChk(c any, pb any, fx any) any {
	cop := xaAirOptLoopDefOp(c, fx)
	ca := xaAirOptLoopDefArgs(c, fx)
	c0 := func() any { if (xaListLen(ca) == 2) { return nth(0, ca) }; return nil }()
	w := func() any { if alTruthy(xaAirOptLicmVarP(c0)) { return xaAirOptLoopDef(nth(1, c0), fx) }; return nil }()
	wop := func() any { if (w == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(w)) }()
	wa := func() any { if (w == nil) { return nil }; return xaAirInstArgs(w) }()
	if (!(xaListLen(ca) == 2)) {
		return nil
	} else if alEqual(cop, "l.ult") {
		return []any{alSym("b"), nth(0, ca), nth(1, ca)}
	} else if (alEqual(cop, "l.ge") && alEqual(nth(1, ca), []any{alSym("imm-i"), -2147483648})) {
		return []any{alSym("r32-lo"), xaAirOptLvURes(nth(0, ca), pb, 0)}
	} else if (alEqual(cop, "l.le") && alEqual(nth(1, ca), []any{alSym("imm-i"), 2147483647})) {
		return []any{alSym("r32-hi"), xaAirOptLvURes(nth(0, ca), pb, 0)}
	} else if (alEqual(cop, "l.ule") && alEqual(nth(1, ca), []any{alSym("imm-i"), 255})) {
		return []any{alSym("r8"), xaAirOptLvURes(nth(0, ca), pb, 0)}
	} else if (!(alEqual(cop, "l.ne"))) {
		return nil
	} else if (alEqual(nth(1, ca), []any{alSym("imm-i"), 0}) &&
		alEqual(wop, "call.rt") &&
		alEqual(xaAirVCalleeName(wa), "rt_w1d_vec_writable") &&
		(xaListLen(wa) == 2) &&
		alEqual(xaAirOptLoopDefOp(nth(1, wa), fx), "l.sub") &&
		alEqual(nth(1, xaAirOptLoopDefArgs(nth(1, wa), fx)), []any{alSym("imm-i"), 5}) &&
		alEqual(xaAirOptLoopDefOp(nth(0, xaAirOptLoopDefArgs(nth(1, wa), fx)), fx), "l.val.bits")) {
		return []any{
			alSym("w"),
			xaAirOptLvURes(
				alHead(xaAirOptLoopDefArgs(nth(0, xaAirOptLoopDefArgs(nth(1, wa), fx)), fx)),
				pb,
				0,
			),
		}
	} else if (alEqual(nth(1, ca), []any{alSym("imm-i"), 2}) &&
		(!(w == nil)) &&
		alTruthy(xaAirOptLicmSandboxTcP(wop, wa))) {
		return []any{alSym("s")}
	} else {
		return nil
	}
}

// Hot-path successor of main-arm block `blk`.
func xaAirOptLvUNext(blk any, pb any, pwfm any, fx any) any {
	term := xaAirBlkTerm(blk)
	op := func() any { if (term == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(term)) }()
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (alEqual(op, "jump") && (xaListLen(args) == 1) && alTruthy(xaAirOptLoopRefP(alHead(args)))) {
		return alCons(alHead(args), nil)
	} else if (!(alEqual(op, "br") &&
		(xaListLen(args) == 3) &&
		alTruthy(xaAirOptLicmVarP(nth(0, args))) &&
		alTruthy(xaAirOptLoopRefP(nth(1, args))) &&
		alTruthy(xaAirOptLoopRefP(nth(2, args))))) {
		return nil
	} else {
		fi := alGet(alVecRef(fx, 1), nth(1, nth(2, args)))
		ck := xaAirOptLvUChk(nth(0, args), pb, fx)
		if (numberp(fi) &&
			(!(ck == nil)) &&
			alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(alVecRef(fx, 0), fi)), "cold"))) {
			return alCons(nth(1, args), ck)
		} else if ((alLen(pwfm) > 0) &&
			(nth(2, nth(1, args)) == nil) &&
			(nth(2, nth(2, args)) == nil) &&
			alEqual(xaAirOptLoopDefOp(nth(0, args), fx), "l.eq") &&
			alTruthy(func() any {
				ea := xaAirOptLoopDefArgs(nth(0, args), fx)
				return alAnd(
					(xaListLen(ea) == 2),
					func() any {
						return alAnd(
							alEqual(nth(1, ea), []any{alSym("imm-i"), 0}),
							func() any {
								return func() any {
									rv := xaAirOptLvURes(nth(0, ea), pb, 0)
									return alAnd(xaAirOptLicmVarP(rv), func() any { return alHas(pwfm, nth(1, rv)) })
								}()
							},
						)
					},
				)
			}())) {
			ti := alGet(alVecRef(fx, 1), nth(1, nth(1, args)))
			if (numberp(ti) && alTruthy(xaAirOptLvUPwfOkP(ti, nth(1, nth(2, args)), pb, fx, 2))) {
				return alCons(nth(1, args), nil)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Binds hot-path block parameters `ps` to edge arguments `as`, resolved through the bindings, in both the binding map
// and the rename environment: returns the state or nil on an arity mismatch.
func xaAirOptLvUBind(ps any, as any, ws any) any {
	if ((ps == nil) && (as == nil)) {
		return ws
	} else if ((ps == nil) || (as == nil)) {
		return nil
	} else {
		ra := xaAirOptLvURes(alHead(as), alVecRef(ws, 1), 0)
		pn := nth(0, alHead(ps))
		return xaAirOptLvUBind(
			alTail(ps),
			alTail(as),
			xaAirOptLvUWs(
				xaAirOptLvUWs(ws, 0, alPut(alVecRef(ws, 0), pn, xaAirOptSubstOp(ra, alVecRef(ws, 0)))),
				1,
				alPut(alVecRef(ws, 1), pn, ra),
			),
		)
	}
}

// Resolved (through the bindings) or renamed (through the environment) forms of the operands `as`.
func xaAirOptLvUArgs(as any, ws any, ren any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		ra := xaAirOptLvURes(alHead(as), alVecRef(ws, 1), 0)
		return xaAirOptLvUArgs(
			alTail(as),
			ws,
			ren,
			alCons(func() any { if alTruthy(ren) { return xaAirOptSubstOp(ra, alVecRef(ws, 0)) }; return ra }(), acc),
		)
	}
}

// Walks the hot path of the main arm from block `b` up to the main latch's jump to the header (at most 160 blocks and
// 400 instructions): returns the final state carrying the resolved and renamed latch arguments, or nil.
func xaAirOptLvUWalk(b int64, ws any, lp any, pwfm any, fx any, steps int64) any {
	if ((steps > 160) ||
		(alVecRef(ws, 7) > 400) ||
		(!(alHas(alVecRef(lp, 1), b))) ||
		(b == alVecRef(lp, 0)) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(alVecRef(fx, 0), b)), "cold"))) {
		return nil
	} else {
		blk := alVecRef(alVecRef(fx, 0), b)
		w1 := xaAirOptLvUInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), ws, fx)
		nx := func() any { if (w1 == nil) { return nil }; return xaAirOptLvUNext(blk, alVecRef(w1, 1), pwfm, fx) }()
		ref := func() any { if (nx == nil) { return nil }; return alHead(nx) }()
		tid := func() any { if (ref == nil) { return nil }; return alGet(alVecRef(fx, 1), nth(1, ref)) }()
		if (ref == nil) {
			return nil
		} else if alEqual(nth(1, ref), alVecRef(lp, 5)) {
			if ((b == alVecRef(lp, 3)) && (alTail(nx) == nil)) {
				return xaAirOptLvUWs(
					xaAirOptLvUWs(w1, 8, xaAirOptLvUArgs(nth(2, ref), w1, nil, nil)),
					9,
					xaAirOptLvUArgs(nth(2, ref), w1, true, nil),
				)
			} else {
				return nil
			}
		} else if (!numberp(tid)) {
			return nil
		} else {
			w2 := xaAirOptLvUBind(
				xaAirBlkParams(alVecRef(alVecRef(fx, 0), tid)),
				nth(2, ref),
				func() any { if (alTail(nx) == nil) { return w1 }; return xaAirOptLvUWs(w1, 5, alCons(alTail(nx), alVecRef(w1, 5))) }(),
			)
			if (w2 == nil) {
				return nil
			} else {
				return xaAirOptLvUWalk(tid, w2, lp, pwfm, fx, alWrap((steps + 1)))
			}
		}
	}
}

// Runs the hot-path walk of the main arm (the header's instructions, then T onwards) with initial rename environment
// `env0` and name map `taken`: returns the final walk state or nil.
func xaAirOptLvURun(lp any, iv any, fx any, env0 any, taken any) any {
	hblk := alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))
	pwfm := xaAirOptLvUPwfMap(xaAirBlkParams(hblk), xaAirBlkAttrs(hblk), map[any]any{})
	w0 := []any{env0, map[any]any{}, nil, map[any]any{}, nil, nil, taken, 0, nil, nil}
	w1 := xaAirOptLvUInsts(xaAirBlkInsts(hblk), 0, alLen(xaAirBlkInsts(hblk)), w0, fx)
	tref := alVecRef(iv, 6)
	ti := alGet(alVecRef(fx, 1), nth(1, tref))
	w2 := func() any { if ((w1 == nil) || (!numberp(ti))) { return nil }; return xaAirOptLvUBind(xaAirBlkParams(alVecRef(alVecRef(fx, 0), ti)), nth(2, tref), w1) }()
	if (w2 == nil) {
		return nil
	} else {
		return xaAirOptLvUWalk(ti, w2, lp, pwfm, fx, 0)
	}
}

// Count of `pwfc-` header parameters whose resolved latch argument is `(imm-i 1)` (excluding IV `pidx`).
// local
func xaAirOptLvUPwfCnt(hps any, la any, k int64, pidx int64, pwfm any, n int64) any {
	if ((hps == nil) || (la == nil)) {
		return n
	} else if ((!(k == pidx)) &&
		alHas(pwfm, nth(0, alHead(hps))) &&
		alEqual(alHead(la), []any{alSym("imm-i"), 1})) {
		return xaAirOptLvUPwfCnt(alTail(hps), alTail(la), alWrap((k + 1)), pidx, pwfm, alWrap((n + 1)))
	} else {
		return xaAirOptLvUPwfCnt(alTail(hps), alTail(la), alWrap((k + 1)), pidx, pwfm, n)
	}
}

// Header-parameter map of the names the resolved main latch arguments `la` pass back unchanged (the IV excluded).
func xaAirOptLvUHinv(hps any, la any, k int64, pidx int64, m any) any {
	if ((hps == nil) || (la == nil)) {
		return m
	} else if ((!(k == pidx)) && alEqual(alHead(la), []any{alSym("var"), nth(0, alHead(hps))})) {
		return xaAirOptLvUHinv(
			alTail(hps),
			alTail(la),
			alWrap((k + 1)),
			pidx,
			alPut(m, nth(0, alHead(hps)), true),
		)
	} else {
		return xaAirOptLvUHinv(alTail(hps), alTail(la), alWrap((k + 1)), pidx, m)
	}
}

// Materializes main-arm operand `a` in the dispatch (context #(lp fx am pb ivname tagged hinv)) with the raw IV.
func xaAirOptLvEv(a any, cx any, xv any, ms any, flags any, d int64) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	dkey := func() any { if (alTruthy(xaAirOptLicmVarP(r)) && (!(xv == nil))) { return alCat(nth(1, r), alCat("@", alStr(xv))) }; return "" }()
	if (!alTruthy(xaAirOptLicmVarP(r))) {
		return []any{r, ms, flags, nil}
	} else if (d > 20) {
		return nil
	} else if alHas(alVecRef(ms, 2), nth(1, r)) {
		return []any{alGet(alVecRef(ms, 2), nth(1, r)), ms, flags, nil}
	} else if alHas(alVecRef(ms, 2), dkey) {
		return []any{alGet(alVecRef(ms, 2), dkey), ms, flags, true}
	} else {
		return xaAirOptLvEvVar(nth(1, r), cx, xv, ms, flags, d)
	}
}

// Variable case of xa-air-opt-lv-ev: outside values stay, hot-invariant header parameters read the dispatch copies,
// an untagged IV reads `xv`, and main-arm instructions go to xa-air-opt-lv-ev-ins.
func xaAirOptLvEvVar(vn any, cx any, xv any, ms any, flags any, d int64) any {
	lp := alVecRef(cx, 0)
	fx := alVecRef(cx, 1)
	site := xaAirOptLicmSite(vn, alVecRef(fx, 2), alVecRef(fx, 0))
	if (site == nil) {
		return nil
	} else if (!(alHas(alVecRef(lp, 1), nth(0, site)))) {
		return []any{[]any{alSym("var"), vn}, ms, flags, nil}
	} else if (!(nth(1, site) == nil)) {
		return xaAirOptLvEvIns(nth(1, site), cx, xv, ms, flags, d)
	} else if (!(nth(0, site) == alVecRef(lp, 0))) {
		return nil
	} else if alEqual(vn, alVecRef(cx, 4)) {
		if (alTruthy(alVecRef(cx, 5)) || (xv == nil)) {
			return nil
		} else {
			return []any{xv, ms, flags, true}
		}
	} else if alHas(alVecRef(cx, 6), vn) {
		return []any{alGet(alVecRef(cx, 2), vn), ms, flags, nil}
	} else {
		return nil
	}
}

// Instruction case of xa-air-opt-lv-ev (one non-pointer, non-`b1` result).
func xaAirOptLvEvIns(ins any, cx any, xv any, ms any, flags any, d int64) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	dty := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return nth(1, alHead(ds)) }; return nil }()
	if (!(stringp(dty) && (!(alEqual(dty, "ptr"))) && (!(alEqual(dty, "b1"))))) {
		return nil
	} else if (alEqual(op, "l.val.bits") &&
		alTruthy(alVecRef(cx, 5)) &&
		alEqual(xaAirOptLvURes(alHead(args), alVecRef(cx, 3), 0), []any{alSym("var"), alVecRef(cx, 4)})) {
		if (xv == nil) {
			return nil
		} else {
			return []any{xv, ms, flags, true}
		}
	} else if ((alEq(xaAirOptLicmOpClass(op), alSym("pure")) && (!(alEqual(op, "l.sym.addr")))) ||
		(alEqual(op, "l.load") && alTruthy(xaAirOptLvULenldP(args, alVecRef(cx, 3), alVecRef(cx, 1))))) {
		r := xaAirOptLvEvArgs(args, cx, xv, ms, flags, d, nil, 0, 0, -1)
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLvEvOp(
				op,
				nth(0, alHead(ds)),
				dty,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
				nth(4, r),
				func() any { if (xv == nil) { return "" }; return alCat(nth(0, alHead(ds)), alCat("@", alStr(xv))) }(),
				alVecRef(cx, 1),
			)
		}
	} else {
		return nil
	}
}

// Materializes an operand list for xa-air-opt-lv-ev: (list ops ms flags ndep dpos), with ndep the number of
// IV-dependent operands and dpos the index of the last one, or nil.
func xaAirOptLvEvArgs(args any, cx any, xv any, ms any, flags any, d int64, acc any, k int64, ndep int64, dpos int64) any {
	if (args == nil) {
		return []any{reverse(acc), ms, flags, ndep, dpos}
	} else {
		r := xaAirOptLvEv(alHead(args), cx, xv, ms, flags, alWrap((d + 1)))
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLvEvArgs(
				alTail(args),
				cx,
				xv,
				nth(1, r),
				nth(2, r),
				d,
				alCons(nth(0, r), acc),
				alWrap((k + 1)),
				func() any { if alTruthy(nth(3, r)) { return alWrap((ndep + 1)) }; return ndep }(),
				func() any { if alTruthy(nth(3, r)) { return k }; return dpos }(),
			)
		}
	}
}

// Small constant factor (|c| in 1..64) of a `l.mul` with its other operand at `dpos`, or 2^s of `l.shl` by 0 <= s <= 6.
func xaAirOptLvEvFactor(op any, ops any, dpos int64) any {
	c := xaAirOptLoopImm(nth(func() any { if (dpos == 0) { return 1 }; return 0 }(), ops))
	if (!numberp(c)) {
		return nil
	} else if alEqual(op, "l.shl") {
		if ((dpos == 0) && (c >= 0) && (c <= 6)) {
			return alWrap(alShl(1, c))
		} else {
			return nil
		}
	} else if alEqual(op, "l.mul") {
		if ((c >= -64) && (c <= 64) && (!(c == 0))) {
			return c
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Emits one evaluated instruction for xa-air-opt-lv-ev.
func xaAirOptLvEvOp(op any, dn any, dty any, ops any, ms any, flags any, ndep int64, dpos int64, dkey any, fx any) any {
	fac := func() any { if (ndep == 1) { return xaAirOptLvEvFactor(op, ops, dpos) }; return nil }()
	e := func() any {
		if (ndep == 0) {
			e0 := xaAirOptLoopEmit(ms, dn, dty, op, ops, fx)
			return []any{alHead(e0), nil, alTail(e0)}
		} else if (!((ndep == 1) && alEqual(dty, "i64"))) {
			return nil
		} else if (alEqual(op, "l.add") || alEqual(op, "l.sub")) {
			return xaAirOptLoopEmit2(ms, dn, "i64", "lv_of", "b1", alCat(op, ".ovf"), ops, fx)
		} else if (alEqual(op, "l.sar") && (dpos == 0) && numberp(xaAirOptLoopImm(nth(1, ops)))) {
			e0 := xaAirOptLoopEmit(ms, dn, "i64", op, ops, fx)
			return []any{alHead(e0), nil, alTail(e0)}
		} else if numberp(fac) {
			return xaAirOptLoopEmit2(
				ms,
				dn,
				"i64",
				"lv_of",
				"b1",
				"l.mul.ovf",
				[]any{nth(dpos, ops), []any{alSym("imm-i"), fac}},
				fx,
			)
		} else {
			return nil
		}
	}()
	m2 := func() any { if (e == nil) { return nil }; return nth(2, e) }()
	if (e == nil) {
		return nil
	} else {
		return []any{
			nth(0, e),
			[]any{
				alVecRef(m2, 0),
				alVecRef(m2, 1),
				alPut(alVecRef(m2, 2), func() any { if (ndep == 0) { return dn }; return dkey }(), nth(0, e)),
			},
			func() any { if (nth(1, e) == nil) { return flags }; return alCons(nth(1, e), flags) }(),
			(ndep > 0),
		}
	}
}

// One condition `no flag of fs is set` (their zero-extensions or-ed together and compared with 0) added to `conds`:
// returns (conds . ms).
func xaAirOptLvUNoflags(fs any, ms any, fx any, conds any) any {
	if (fs == nil) {
		return alCons(conds, ms)
	} else {
		o := xaAirOptLoopFold("l.or", fs, ms, fx)
		e := xaAirOptLoopEmit(
			alTail(o),
			"lv_nf",
			"b1",
			"l.eq",
			[]any{alHead(o), []any{alSym("imm-i"), 0}},
			fx,
		)
		return alCons(alCons(alHead(e), conds), alTail(e))
	}
}

// Structural key of main-arm operand `a`: immediates as is, outside values and parameters by name, pure ops and
// length words of the main arm as (op keys...), anything else by name.
func xaAirOptLvSk(a any, cx any, d int64) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	site := func() any { if alTruthy(xaAirOptLicmVarP(r)) { return xaAirOptLicmSite(nth(1, r), alVecRef(fx, 2), alVecRef(fx, 0)) }; return nil }()
	ins := func() any { if ((site == nil) || (!(alHas(alVecRef(alVecRef(cx, 0), 1), nth(0, site))))) { return nil }; return nth(1, site) }()
	op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
	if (!alTruthy(xaAirOptLicmVarP(r))) {
		return r
	} else if ((ins == nil) ||
		(d > 8) ||
		(!((alEq(xaAirOptLicmOpClass(op), alSym("pure")) && (!(alEqual(op, "l.sym.addr")))) ||
			(alEqual(op, "l.load") && alTruthy(xaAirOptLvULenldP(xaAirInstArgs(ins), alVecRef(cx, 3), fx)))))) {
		return []any{alSym("n"), nth(1, r)}
	} else {
		return alCons(op, xaAirOptLvSks(xaAirInstArgs(ins), cx, alWrap((d + 1)), nil))
	}
}

// Structural keys of an operand list (xa-air-opt-lv-sk).
func xaAirOptLvSks(as any, cx any, d int64, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLvSks(alTail(as), cx, d, alCons(xaAirOptLvSk(alHead(as), cx, d), acc))
	}
}

// Constant `c` when |c| < 2^20, else nil.
func xaAirOptLvSmall(c any) any {
	if (numberp(c) && (c < 1048576) && (c > -1048576)) {
		return c
	} else {
		return nil
	}
}

// Group record (key base s c n) of bounds check ('b I N).
func xaAirOptLvUBkey(ck any, cx any) any {
	r := xaAirOptLvURes(nth(1, ck), alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	s := (alEqual(xaAirOptLoopDefOp(r, fx), "l.sar") &&
		alEqual(nth(1, xaAirOptLoopDefArgs(r, fx)), []any{alSym("imm-i"), 3}))
	in := xaAirOptLvURes(
		func() any { if alTruthy(s) { return alHead(xaAirOptLoopDefArgs(r, fx)) }; return r }(),
		alVecRef(cx, 3),
		0,
	)
	op := xaAirOptLoopDefOp(in, fx)
	ia := xaAirOptLoopDefArgs(in, fx)
	c1 := func() any { if (xaListLen(ia) == 2) { return xaAirOptLvSmall(xaAirOptLoopImm(nth(1, ia))) }; return nil }()
	c0 := func() any { if (alEqual(op, "l.add") && (xaListLen(ia) == 2)) { return xaAirOptLvSmall(xaAirOptLoopImm(nth(0, ia))) }; return nil }()
	bc := func() any {
		if (alEqual(op, "l.add") && numberp(c1)) {
			return alCons(nth(0, ia), c1)
		} else if (alEqual(op, "l.sub") && numberp(c1)) {
			return alCons(nth(0, ia), alWrap((0 - c1)))
		} else if numberp(c0) {
			return alCons(nth(1, ia), c0)
		} else {
			return alCons(in, 0)
		}
	}()
	return []any{
		alStr([]any{xaAirOptLvSk(alHead(bc), cx, 0), s, xaAirOptLvSk(nth(2, ck), cx, 0)}),
		alHead(bc),
		s,
		alTail(bc),
		nth(2, ck),
	}
}

// Groups the bounds checks of `chks` by key: returns (groups . keys) with groups mapping a key to (base s n cmin
// cmax) and keys in first-seen order.
func xaAirOptLvUBgroups(chks any, cx any, gm any, keys any) any {
	if (chks == nil) {
		return alCons(gm, keys)
	} else if (!(alEq(alHead(alHead(chks)), alSym("b")))) {
		return xaAirOptLvUBgroups(alTail(chks), cx, gm, keys)
	} else {
		b := xaAirOptLvUBkey(alHead(chks), cx)
		k := nth(0, b)
		c := nth(3, b)
		old := alGet(gm, k)
		if (old == nil) {
			return xaAirOptLvUBgroups(
				alTail(chks),
				cx,
				alPut(gm, k, []any{nth(1, b), nth(2, b), nth(4, b), c, c}),
				alCons(k, keys),
			)
		} else {
			return xaAirOptLvUBgroups(
				alTail(chks),
				cx,
				alPut(gm, k, []any{
					nth(0, old),
					nth(1, old),
					nth(2, old),
					func() any { if (c < nth(3, old)) { return c }; return nth(3, old) }(),
					func() any { if (c > nth(4, old)) { return c }; return nth(4, old) }(),
				}),
				keys,
			)
		}
	}
}

// Index `base + c` (a plain wrapping add, as in the trace), untagged when `s`, at IV bits `xv`: returns (list opnd ms
// flags dep) or nil. The base itself is evaluated with flag-checked arithmetic.
func xaAirOptLvUBidx(base any, s any, c int64, cx any, xv any, ms any, flags any) any {
	fx := alVecRef(cx, 1)
	rb := xaAirOptLvEv(base, cx, xv, ms, flags, 0)
	ra := func() any {
		if ((rb == nil) || (c == 0)) {
			return rb
		} else {
			e := xaAirOptLoopEmit(
				nth(1, rb),
				"lv_bc",
				"i64",
				"l.add",
				[]any{nth(0, rb), []any{alSym("imm-i"), c}},
				fx,
			)
			return []any{alHead(e), alTail(e), nth(2, rb), nth(3, rb)}
		}
	}()
	if ((ra == nil) || (!alTruthy(s))) {
		return ra
	} else {
		e := xaAirOptLoopEmit(
			nth(1, ra),
			"lv_bs",
			"i64",
			"l.sar",
			[]any{nth(0, ra), []any{alSym("imm-i"), 3}},
			fx,
		)
		return []any{alHead(e), alTail(e), nth(2, ra), nth(3, ra)}
	}
}

// Dispatch conditions of the bounds-check groups `keys` of `gm`, each with N invariant and below 2^58.
func xaAirOptLvUBconds(keys any, gm any, cx any, x0 any, xl any, ms any, conds any, flags any) any {
	if (keys == nil) {
		return []any{conds, ms, flags}
	} else {
		g := alGet(gm, alHead(keys))
		fx := alVecRef(cx, 1)
		rn := xaAirOptLvEv(nth(2, g), cx, nil, ms, flags, 0)
		cb := func() any {
			if ((rn == nil) || alTruthy(nth(3, rn))) {
				return nil
			} else {
				return xaAirOptLoopEmit(
					nth(1, rn),
					"lv_nb",
					"b1",
					"l.ult",
					[]any{nth(0, rn), []any{alSym("imm-i"), 288230376151711744}},
					fx,
				)
			}
		}()
		bn := xaAirOptLvCn(nth(0, g), cx, 0)
		dv := func() any { if pairp(bn) { return xaAirOptLvDv(alHead(bn), cx, 8, 0) }; return nil }()
		l0 := func() any { if (cb == nil) { return nil }; return xaAirOptLvUBidx(nth(0, g), nth(1, g), nth(3, g), cx, x0, alTail(cb), nth(2, rn)) }()
		h0 := func() any { if (l0 == nil) { return nil }; return xaAirOptLvUBidx(nth(0, g), nth(1, g), nth(4, g), cx, x0, nth(1, l0), nth(2, l0)) }()
		dep := alAnd((!(h0 == nil)), func() any { return alOr(nth(3, l0), func() any { return nth(3, h0) }) })
		l1 := func() any { if alTruthy(dep) { return xaAirOptLvUBidx(nth(0, g), nth(1, g), nth(3, g), cx, xl, nth(1, h0), nth(2, h0)) }; return h0 }()
		h1 := func() any { if (alTruthy(dep) && (!(l1 == nil))) { return xaAirOptLvUBidx(nth(0, g), nth(1, g), nth(4, g), cx, xl, nth(1, l1), nth(2, l1)) }; return l1 }()
		is := func() any {
			if (h1 == nil) {
				return nil
			} else if (!alTruthy(dep)) {
				return []any{nth(0, l0), nth(0, h0)}
			} else if (numberp(dv) && (dv > 0)) {
				return []any{nth(0, l0), nth(0, h1)}
			} else if (numberp(dv) && (dv < 0)) {
				return []any{nth(0, l1), nth(0, h0)}
			} else {
				return []any{nth(0, l0), nth(0, h0), nth(0, l1), nth(0, h1)}
			}
		}()
		if (is == nil) {
			return nil
		} else {
			cs := xaAirOptLvUUlts(is, nth(0, rn), nth(1, h1), fx, alCons(alHead(cb), conds))
			return xaAirOptLvUBconds(alTail(keys), gm, cx, x0, xl, alTail(cs), alHead(cs), nth(2, h1))
		}
	}
}

// Conditions `(l.ult i n)` for every index operand of `is` (duplicates skipped): returns (conds . ms).
func xaAirOptLvUUlts(is any, n any, ms any, fx any, conds any) any {
	if (is == nil) {
		return alCons(conds, ms)
	} else if alTruthy(xaAirOptLvMemOpP(alHead(is), alTail(is))) {
		return xaAirOptLvUUlts(alTail(is), n, ms, fx, conds)
	} else {
		e := xaAirOptLoopEmit(ms, "lv_bk", "b1", "l.ult", []any{alHead(is), n}, fx)
		return xaAirOptLvUUlts(alTail(is), n, alTail(e), fx, alCons(alHead(e), conds))
	}
}

// One `rt_w1d_vec_writable` probe per stored vector of the 'w checks in `chks` (keyed in `seen`), emitted before any
// raw pointer bits are taken; then one sandbox test when an 's check exists. Returns (conds . ms) or nil.
func xaAirOptLvUWchks(chks any, cx any, ms any, conds any, seen any) any {
	if (chks == nil) {
		if alHas(seen, "s") {
			fx := alVecRef(cx, 1)
			sb := xaAirOptLoopEmit(
				ms,
				"lv_sb",
				"i64",
				"l.tc.load",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
				fx,
			)
			cs := xaAirOptLoopEmit(
				alTail(sb),
				"lv_ns",
				"b1",
				"l.ne",
				[]any{alHead(sb), []any{alSym("imm-i"), 2}},
				fx,
			)
			return alCons(alCons(alHead(cs), conds), alTail(cs))
		} else {
			return alCons(conds, ms)
		}
	} else {
		ck := alHead(chks)
		fx := alVecRef(cx, 1)
		key := alCat("w:", alStr(nth(1, ck)))
		if alEq(alHead(ck), alSym("s")) {
			return xaAirOptLvUWchks(alTail(chks), cx, ms, conds, alPut(seen, "s", true))
		} else if ((!(alEq(alHead(ck), alSym("w")))) || alHas(seen, key)) {
			return xaAirOptLvUWchks(alTail(chks), cx, ms, conds, seen)
		} else {
			rd := xaAirOptLvEv(nth(1, ck), cx, nil, ms, nil, 0)
			bits := func() any { if ((rd == nil) || alTruthy(nth(3, rd))) { return nil }; return xaAirOptLoopEmit(nth(1, rd), "lv_d0", "i64", "l.val.bits", []any{nth(0, rd)}, fx) }()
			dp := func() any {
				if (bits == nil) {
					return nil
				} else {
					return xaAirOptLoopEmit(
						alTail(bits),
						"lv_dp",
						"i64",
						"l.sub",
						[]any{alHead(bits), []any{alSym("imm-i"), 5}},
						fx,
					)
				}
			}()
			wr := func() any {
				if (dp == nil) {
					return nil
				} else {
					return xaAirOptLoopEmit(
						alTail(dp),
						"lv_wr",
						"i64",
						"call.rt",
						[]any{[]any{alSym("imm-sym"), "rt_w1d_vec_writable"}, alHead(dp)},
						fx,
					)
				}
			}()
			cw := func() any {
				if (wr == nil) {
					return nil
				} else {
					return xaAirOptLoopEmit(
						alTail(wr),
						"lv_cw",
						"b1",
						"l.ne",
						[]any{alHead(wr), []any{alSym("imm-i"), 0}},
						fx,
					)
				}
			}()
			if (cw == nil) {
				return nil
			} else {
				return xaAirOptLvUWchks(
					alTail(chks),
					cx,
					alTail(cw),
					alCons(alHead(cw), conds),
					alPut(seen, key, true),
				)
			}
		}
	}
}

// Tail-recursive worklist proof that every `(opnd tag-p depth)` item in `wl` stays inside signed `i32`.
// local
func xaAirOptLvInRangeP(wl any, isU8 any, cx any, lds any, acc any) any {
	if (wl == nil) {
		return alCons(true, acc)
	} else {
		it := alHead(wl)
		r := xaAirOptLvURes(nth(0, it), alVecRef(cx, 3), 0)
		tagP := nth(1, it)
		d := nth(2, it)
		fx := alVecRef(cx, 1)
		ev := func() any { if (d < 10) { return xaAirOptLvEv(r, cx, nil, xaAirOptLoopMs(map[any]any{}), nil, 0) }; return nil }()
		if (d > 10) {
			return nil
		} else if (pairp(ev) && (nth(3, ev) == nil)) {
			return xaAirOptLvInRangeP(alTail(wl), isU8, cx, lds, alCons(alCons(r, tagP), acc))
		} else if (!alTruthy(xaAirOptLicmVarP(r))) {
			return nil
		} else {
			op := xaAirOptLoopDefOp(r, fx)
			args := xaAirOptLoopDefArgs(r, fx)
			msk := func() any { if alTruthy(tagP) { return 2040 }; return 255 }()
			if ((!alTruthy(tagP)) &&
				alEqual(op, "l.sar") &&
				(xaListLen(args) == 2) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
				return xaAirOptLvInRangeP(
					alCons([]any{nth(0, args), true, alWrap((d + 1))}, alTail(wl)),
					isU8,
					cx,
					lds,
					acc,
				)
			} else if (alTruthy(tagP) &&
				alEqual(op, "l.shl") &&
				(xaListLen(args) == 2) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
				return xaAirOptLvInRangeP(
					alCons([]any{nth(0, args), nil, alWrap((d + 1))}, alTail(wl)),
					isU8,
					cx,
					lds,
					acc,
				)
			} else if (alTruthy(isU8) &&
				alEqual(op, "l.and") &&
				(xaListLen(args) == 2) &&
				(alEqual(xaAirOptLoopImm(nth(1, args)), msk) || alEqual(xaAirOptLoopImm(nth(0, args)), msk))) {
				return xaAirOptLvInRangeP(alTail(wl), isU8, cx, lds, acc)
			} else if ((!alTruthy(tagP)) &&
				alEqual(op, func() any { if alTruthy(isU8) { return "l.zext" }; return "l.sext" }()) &&
				(xaListLen(args) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(1, args))) &&
				alHas(lds, nth(1, nth(1, args))) &&
				alEqual(alStr(nth(1, nth(0, xaAirInstArgs(alTail(alGet(lds, nth(1, nth(1, args)))))))), func() any { if alTruthy(isU8) { return "i8" }; return "i32" }())) {
				return xaAirOptLvInRangeP(alTail(wl), isU8, cx, lds, acc)
			} else if ((alEqual(op, "l.xor") || alEqual(op, "l.and") || alEqual(op, "l.or")) &&
				(xaListLen(args) == 2)) {
				return xaAirOptLvInRangeP(
					alCons([]any{nth(0, args), tagP, alWrap((d + 1))}, alCons([]any{nth(1, args), tagP, alWrap((d + 1))}, alTail(wl))),
					isU8,
					cx,
					lds,
					acc,
				)
			} else {
				return nil
			}
		}
	}
}

// Emit D2 range checks for each `(op . tag-p)` scalar leaf of a proven `i32` (`is-u8 = nil`) or `u8` (`is-u8 = t`)
// expression: returns `(conds . ms)` or nil.
// local
func xaAirOptLvURscChks(scs any, isU8 any, cx any, ms any, conds any, seen any) any {
	if (scs == nil) {
		return alCons(conds, ms)
	} else {
		sc := alHead(scs)
		key := alCat(func() any { if alTruthy(isU8) { return "ru8:" }; return "ri32:" }(), alStr(sc))
		fx := alVecRef(cx, 1)
		if alHas(seen, key) {
			return xaAirOptLvURscChks(alTail(scs), isU8, cx, ms, conds, seen)
		} else {
			ri := xaAirOptLvEv(alHead(sc), cx, nil, ms, nil, 0)
			if ((ri == nil) || alTruthy(nth(3, ri))) {
				return nil
			} else {
				tagP := alTail(sc)
				tl := func() any {
					if alTruthy(tagP) {
						return xaAirOptLoopEmit(
							nth(1, ri),
							"lv_tl",
							"i64",
							"l.and",
							[]any{nth(0, ri), []any{alSym("imm-i"), 7}},
							fx,
						)
					} else {
						return nil
					}
				}()
				ct := func() any {
					if alTruthy(tagP) {
						return xaAirOptLoopEmit(
							alTail(tl),
							"lv_tf",
							"b1",
							"l.eq",
							[]any{alHead(tl), []any{alSym("imm-i"), 0}},
							fx,
						)
					} else {
						return nil
					}
				}()
				su := func() any {
					if alTruthy(tagP) {
						return xaAirOptLoopEmit(
							alTail(ct),
							"lv_su",
							"i64",
							"l.sar",
							[]any{nth(0, ri), []any{alSym("imm-i"), 3}},
							fx,
						)
					} else {
						return alCons(nth(0, ri), nth(1, ri))
					}
				}()
				cs0 := func() any { if alTruthy(tagP) { return alCons(alHead(ct), conds) }; return conds }()
				if alTruthy(isU8) {
					cu := xaAirOptLoopEmit(
						alTail(su),
						"lv_r8",
						"b1",
						"l.ult",
						[]any{alHead(su), []any{alSym("imm-i"), 256}},
						fx,
					)
					return xaAirOptLvURscChks(
						alTail(scs),
						isU8,
						cx,
						alTail(cu),
						alCons(alHead(cu), cs0),
						alPut(seen, key, true),
					)
				} else {
					c1 := xaAirOptLoopEmit(
						alTail(su),
						"lv_r1",
						"b1",
						"l.ge",
						[]any{alHead(su), []any{alSym("imm-i"), -2147483648}},
						fx,
					)
					c2 := xaAirOptLoopEmit(
						alTail(c1),
						"lv_r2",
						"b1",
						"l.le",
						[]any{alHead(su), []any{alSym("imm-i"), 2147483647}},
						fx,
					)
					return xaAirOptLvURscChks(
						alTail(scs),
						isU8,
						cx,
						alTail(c2),
						alCons(alHead(c2), alCons(alHead(c1), cs0)),
						alPut(seen, key, true),
					)
				}
			}
		}
	}
}

// Hoist or statically discharge every `'r32-lo`/`'r32-hi`/`'r8` value-range check in `chks` (SLP plans only): returns
// `(conds . ms)` or nil.
// local
func xaAirOptLvURchks(chks any, cx any, lds any, slpP any, ms any, conds any, seen any) any {
	if (chks == nil) {
		return alCons(conds, ms)
	} else {
		ck := alHead(chks)
		k := alHead(ck)
		if (!(alEq(k, alSym("r32-lo")) || alEq(k, alSym("r32-hi")) || alEq(k, alSym("r8")))) {
			return xaAirOptLvURchks(alTail(chks), cx, lds, slpP, ms, conds, seen)
		} else if (!alTruthy(slpP)) {
			return nil
		} else {
			isU8 := alEq(k, alSym("r8"))
			pr := xaAirOptLvInRangeP([]any{[]any{nth(1, ck), nil, 0}}, isU8, cx, lds, nil)
			if (pr == nil) {
				return nil
			} else {
				rc := xaAirOptLvURscChks(alTail(pr), isU8, cx, ms, conds, seen)
				if (rc == nil) {
					return nil
				} else {
					return xaAirOptLvURchks(alTail(chks), cx, lds, slpP, alTail(rc), alHead(rc), seen)
				}
			}
		}
	}
}

// Hoists every recorded check of a trace into dispatch conditions.
func xaAirOptLvUHoist(chks any, cx any, x0 any, xl any, ms any, lds any, slpP any) any {
	hw := xaAirOptLvUWchks(chks, cx, ms, nil, map[any]any{})
	hr := func() any { if (hw == nil) { return nil }; return xaAirOptLvURchks(chks, cx, lds, slpP, alTail(hw), alHead(hw), map[any]any{}) }()
	gk := func() any { if (hr == nil) { return nil }; return xaAirOptLvUBgroups(chks, cx, map[any]any{}, nil) }()
	hb := func() any { if (hr == nil) { return nil }; return xaAirOptLvUBconds(reverse(alTail(gk)), alHead(gk), cx, x0, xl, alTail(hr), alHead(hr), nil) }()
	if (hb == nil) {
		return nil
	} else {
		return xaAirOptLvUNoflags(nth(2, hb), nth(1, hb), alVecRef(cx, 1), nth(0, hb))
	}
}

// Canonical index form (root . c) of main-arm integer operand `a`, its value being root + c.
func xaAirOptLvCn(a any, cx any, d int64) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	if numberp(xaAirOptLoopImm(r)) {
		return alCons(nil, xaAirOptLoopImm(r))
	} else if (!alTruthy(xaAirOptLicmVarP(r))) {
		return nil
	} else if (d > 12) {
		return alCons([]any{alSym("v"), nth(1, r)}, 0)
	} else {
		return xaAirOptLvCnVar(nth(1, r), cx, d)
	}
}

// Variable case of xa-air-opt-lv-cn.
func xaAirOptLvCnVar(vn any, cx any, d int64) any {
	fx := alVecRef(cx, 1)
	site := xaAirOptLicmSite(vn, alVecRef(fx, 2), alVecRef(fx, 0))
	ins := func() any { if (site == nil) { return nil }; return nth(1, site) }()
	op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	two := (xaListLen(args) == 2)
	if (site == nil) {
		return nil
	} else if (!(alHas(alVecRef(alVecRef(cx, 0), 1), nth(0, site)))) {
		return alCons([]any{alSym("o"), vn}, 0)
	} else if (ins == nil) {
		return alCons([]any{alSym("hp"), vn}, 0)
	} else if (alTruthy(two) && alEqual(op, "l.add")) {
		return xaAirOptLvCnComb(
			xaAirOptLvCn(nth(0, args), cx, alWrap((d + 1))),
			xaAirOptLvCn(nth(1, args), cx, alWrap((d + 1))),
			1,
		)
	} else if (alTruthy(two) && alEqual(op, "l.sub")) {
		return xaAirOptLvCnComb(
			xaAirOptLvCn(nth(0, args), cx, alWrap((d + 1))),
			xaAirOptLvCn(nth(1, args), cx, alWrap((d + 1))),
			-1,
		)
	} else if (alTruthy(two) && alEqual(op, "l.sar") && alEqual(xaAirOptLoopImm(nth(1, args)), 3)) {
		return xaAirOptLvCnSar(xaAirOptLvCn(nth(0, args), cx, alWrap((d + 1))), cx)
	} else if (alEqual(op, "l.val.bits") && pairp(args)) {
		x := xaAirOptLvCn(alHead(args), cx, alWrap((d + 1)))
		if (pairp(x) && (!(alHead(x) == nil)) && (alTail(x) == 0)) {
			return alCons([]any{alSym("bits"), alHead(x)}, 0)
		} else {
			return alCons([]any{alSym("v"), vn}, 0)
		}
	} else {
		return alCons([]any{alSym("v"), vn}, 0)
	}
}

// Sum (sgn 1) or difference (sgn -1) of two canonical index forms, or nil.
func xaAirOptLvCnComb(x any, y any, sgn int64) any {
	if ((x == nil) || (y == nil)) {
		return nil
	} else if (alHead(y) == nil) {
		return alCons(alHead(x), alWrap((alTail(x) + alWrap((sgn * alTail(y))))))
	} else if ((alHead(x) == nil) && (sgn == 1)) {
		return alCons(alHead(y), alWrap((alTail(x) + alTail(y))))
	} else {
		return alCons([]any{
			func() any { if (sgn == 1) { return alSym("add") }; return alSym("sub") }(),
			alHead(x),
			alHead(y),
		}, alWrap((alTail(x) + alWrap((sgn * alTail(y))))))
	}
}

// Split of an untagging `(l.sar x 3)` of a canonical form: (('sar r) . c/8) when c is a multiple of 8, since floor((r
// + 8k) / 8) = floor(r / 8) + k for the overflow-free indices the dispatch proves; else an opaque root.
func xaAirOptLvCnSar(x any, cx any) any {
	if (x == nil) {
		return nil
	} else if ((alTail(x) & 7) == 0) {
		return alCons(func() any { if (alHead(x) == nil) { return nil }; return []any{alSym("sar"), alHead(x)} }(), alWrap(alDiv(alTail(x), 8)))
	} else {
		return alCons([]any{alSym("sar3"), alHead(x), alTail(x)}, 0)
	}
}

// True when every root of the worklist `wl` is a multiple of 8: raw bits of a `fix` value, or sums and differences.
func xaAirOptLvM8P(wl any, cx any) any {
	if (wl == nil) {
		return true
	} else {
		r := alHead(wl)
		if (r == nil) {
			return xaAirOptLvM8P(alTail(wl), cx)
		} else if (alEq(alHead(r), alSym("add")) || alEq(alHead(r), alSym("sub"))) {
			return xaAirOptLvM8P(alCons(nth(1, r), alCons(nth(2, r), alTail(wl))), cx)
		} else if (alEq(alHead(r), alSym("bits")) &&
			pairp(nth(1, r)) &&
			(alEq(alHead(nth(1, r)), alSym("hp")) || alEq(alHead(nth(1, r)), alSym("o"))) &&
			alTruthy(xaAirOptLicmTagP(xaAirOptLicmFactsOf(nth(1, nth(1, r)), alVecRef(alVecRef(cx, 1), 2)), "fix"))) {
			return xaAirOptLvM8P(alTail(wl), cx)
		} else {
			return nil
		}
	}
}

// Byte position (root . c) of an `l.loadx`/`l.storex` address `base + idx * sc` relative to its base.
func xaAirOptLvBpos(idx any, sc int64, cx any) any {
	x := xaAirOptLvCn(idx, cx, 0)
	if (x == nil) {
		return nil
	} else if (sc == 1) {
		return x
	} else if (sc == 4) {
		if (alHead(x) == nil) {
			return alCons(nil, alWrap((4 * alTail(x))))
		} else {
			return alCons([]any{alSym("x4"), alHead(x)}, alWrap((4 * alTail(x))))
		}
	} else if (!(sc == 8)) {
		return nil
	} else if (alHead(x) == nil) {
		return alCons(nil, alWrap((8 * alTail(x))))
	} else if (alEq(alHead(alHead(x)), alSym("sar")) && alTruthy(xaAirOptLvM8P([]any{nth(1, alHead(x))}, cx))) {
		return alCons(nth(1, alHead(x)), alWrap((8 * alTail(x))))
	} else {
		return alCons([]any{alSym("x8"), alHead(x)}, alWrap((8 * alTail(x))))
	}
}

// Fields (ety vterm root cb sc off val idx) of a raw packed-vector `l.loadx`/`l.storex`.
func xaAirOptLvMem(ins any, cx any) any {
	args := xaAirInstArgs(ins)
	st := alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.storex")
	ok := (xaListLen(args) == func() any { if alTruthy(st) { return 6 }; return 5 }())
	ety := func() any { if (alTruthy(ok) && pairp(nth(0, args)) && alEq(alHead(nth(0, args)), alSym("imm-type"))) { return alStr(nth(1, nth(0, args))) }; return "" }()
	eb := xaAirOptLvEb(ety)
	vt := func() any { if (alTruthy(ok) && (eb > 0)) { return xaAirOptLvCn(nth(1, args), cx, 0) }; return nil }()
	sc := func() any { if (alTruthy(ok) && (eb > 0)) { return xaAirOptLoopImm(nth(3, args)) }; return nil }()
	off := func() any { if (alTruthy(ok) && (eb > 0)) { return xaAirOptLoopImm(nth(4, args)) }; return nil }()
	scOk := (numberp(sc) && ((sc == eb) || ((eb == 8) && (sc == 1))))
	bp := func() any { if alTruthy(scOk) { return xaAirOptLvBpos(nth(2, args), sc, cx) }; return nil }()
	if ((eb > 0) &&
		pairp(vt) &&
		pairp(alHead(vt)) &&
		(alTail(vt) == 0) &&
		(alEq(alHead(alHead(vt)), alSym("o")) ||
			(alEq(alHead(alHead(vt)), alSym("hp")) && alHas(alVecRef(cx, 6), nth(1, alHead(vt))))) &&
		alEqual(xaAirOptLicmTypeOf(nth(1, alHead(vt)), alVecRef(alVecRef(cx, 1), 2)), "val") &&
		pairp(bp) &&
		numberp(off)) {
		return []any{
			ety,
			alHead(vt),
			alHead(bp),
			alWrap((alTail(bp) + off)),
			sc,
			off,
			func() any { if alTruthy(st) { return nth(5, args) }; return nil }(),
			xaAirOptLvURes(nth(2, args), alVecRef(cx, 3), 0),
		}
	} else {
		return nil
	}
}

// Build an `'l` trace-load leaf `(list 'l vterm root cb sc off pos idx load-nm)` for load variable `lnm` of type
// `ety`, or nil if `lnm` is not a matching trace load.
// local
func xaAirOptLvVtLd(lnm any, cx any, ety any, lds any) any {
	if (!(alHas(lds, lnm))) {
		return nil
	} else {
		m := xaAirOptLvMem(alTail(alGet(lds, lnm)), cx)
		if (pairp(m) && alEqual(nth(0, m), ety)) {
			return []any{
				alSym("l"),
				nth(1, m),
				nth(2, m),
				nth(3, m),
				nth(4, m),
				nth(5, m),
				alHead(alGet(lds, lnm)),
				nth(7, m),
				lnm,
			}
		} else {
			return nil
		}
	}
}

// True when operand `r` is IV-free in `cx` (can be materialized in the dispatch block).
// local
func xaAirOptLvVtInvP(r any, cx any) any {
	e := xaAirOptLvEv(r, cx, nil, xaAirOptLoopMs(map[any]any{}), nil, 0)
	return (pairp(e) && (nth(3, e) == nil))
}

// Match one leaf of a widened `f32` op (`l.cvt.f64.f32` of a trace `f32` load, or an IV-free `f64` scalar guarded to
// exact `f32` round-trip in D2): returns `'l` or `('if32 r)` or nil.
// local
func xaAirOptLvVtF32Leaf(a any, cx any, lds any) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	if (alTruthy(xaAirOptLicmVarP(r)) && alEqual(xaAirOptLoopDefOp(r, fx), "l.cvt.f64.f32")) {
		la := xaAirOptLvURes(alHead(xaAirOptLoopDefArgs(r, fx)), alVecRef(cx, 3), 0)
		if alTruthy(xaAirOptLicmVarP(la)) {
			return xaAirOptLvVtLd(nth(1, la), cx, "f32", lds)
		} else {
			return nil
		}
	} else if (((!alTruthy(xaAirOptLicmVarP(r))) ||
			alEqual(xaAirOptLicmTypeOf(nth(1, r), alVecRef(fx, 2)), "f64")) &&
		alTruthy(xaAirOptLvVtInvP(r, cx))) {
		return []any{alSym("if32"), r}
	} else {
		return nil
	}
}

// Match one operand of an explicit `f32` `l.fma` (raw trace `f32` load or IV-free `f32`): returns `'l`, `('i r)`, or nil.
// local
func xaAirOptLvVtF32Raw(a any, cx any, lds any) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	if (alTruthy(xaAirOptLicmVarP(r)) && alHas(lds, nth(1, r))) {
		return xaAirOptLvVtLd(nth(1, r), cx, "f32", lds)
	} else if (alTruthy(xaAirOptLicmVarP(r)) &&
		alEqual(xaAirOptLicmTypeOf(nth(1, r), alVecRef(fx, 2)), "f32") &&
		alTruthy(xaAirOptLvVtInvP(r, cx))) {
		return []any{alSym("i"), r}
	} else {
		return nil
	}
}

// Value tree of a stored `f32` operand `a`: IV-free `f32` fill, direct/widened-narrowed `f32` copy, single widened
// `f64` op (`+`/`-`/`*`/`min`/`max`, zero double-rounding on `f32` leaves), or explicit `f32` `l.fma`.
// local
func xaAirOptLvVtF32(a any, cx any, lds any) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	ty := func() any { if alTruthy(xaAirOptLicmVarP(r)) { return xaAirOptLicmTypeOf(nth(1, r), alVecRef(fx, 2)) }; return nil }()
	if (!(alEqual(ty, "f32"))) {
		return nil
	} else if alTruthy(xaAirOptLvVtInvP(r, cx)) {
		return []any{alSym("i"), r}
	} else if alHas(lds, nth(1, r)) {
		return xaAirOptLvVtLd(nth(1, r), cx, "f32", lds)
	} else if (alEqual(xaAirOptLoopDefOp(r, fx), "l.fma") && (xaListLen(xaAirOptLoopDefArgs(r, fx)) == 3)) {
		fa := xaAirOptLoopDefArgs(r, fx)
		x := xaAirOptLvVtF32Raw(nth(0, fa), cx, lds)
		y := func() any { if alTruthy(x) { return xaAirOptLvVtF32Raw(nth(1, fa), cx, lds) }; return nil }()
		z := func() any { if alTruthy(y) { return xaAirOptLvVtF32Raw(nth(2, fa), cx, lds) }; return nil }()
		if alTruthy(z) {
			return []any{alSym("f"), "v.fma", x, y, z}
		} else {
			return nil
		}
	} else if alEqual(xaAirOptLoopDefOp(r, fx), "l.cvt.f32.f64") {
		w := xaAirOptLvURes(alHead(xaAirOptLoopDefArgs(r, fx)), alVecRef(cx, 3), 0)
		wop := func() any { if alTruthy(xaAirOptLicmVarP(w)) { return xaAirOptLoopDefOp(w, fx) }; return "" }()
		wa := func() any { if alTruthy(xaAirOptLicmVarP(w)) { return xaAirOptLoopDefArgs(w, fx) }; return nil }()
		if alEqual(wop, "l.cvt.f64.f32") {
			ld := xaAirOptLvURes(alHead(wa), alVecRef(cx, 3), 0)
			if (alTruthy(xaAirOptLicmVarP(ld)) && alHas(lds, nth(1, ld))) {
				ll := xaAirOptLvVtLd(nth(1, ld), cx, "f32", lds)
				if alTruthy(ll) {
					return []any{alSym("o"), "v.add", ll, []any{alSym("if32-nz")}}
				} else {
					return nil
				}
			} else if (alTruthy(xaAirOptLicmVarP(ld)) && alEqual(xaAirOptLoopDefOp(ld, fx), "l.fma")) {
				return xaAirOptLvVtF32(ld, cx, lds)
			} else {
				return nil
			}
		} else if ((xaListLen(wa) == 2) &&
			(alEqual(wop, "l.fadd") ||
				alEqual(wop, "l.fsub") ||
				alEqual(wop, "l.fmul") ||
				alEqual(wop, "l.fmin") ||
				alEqual(wop, "l.fmax"))) {
			vop := xaAirOptLvMapVop(wop, "f32")
			lx := xaAirOptLvVtF32Leaf(nth(0, wa), cx, lds)
			ly0 := xaAirOptLvVtF32Leaf(nth(1, wa), cx, lds)
			ly := func() any {
				if (pairp(ly0) &&
					alEq(alHead(ly0), alSym("l")) &&
					(alEqual(vop, "v.min") || alEqual(vop, "v.max"))) {
					return []any{alSym("o"), "v.add", ly0, []any{alSym("if32-nz")}}
				} else {
					return ly0
				}
			}()
			if (alTruthy(vop) && alTruthy(lx) && alTruthy(ly)) {
				return []any{alSym("o"), vop, lx, ly}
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

// Value tree inside a peeled `i32` (`is-u8 = nil`) or `i8` (`is-u8 = t`) expression of `i64` ops.
// local
func xaAirOptLvVtSubint(a any, isU8 any, tagP any, wrapP any, cx any, lds any, d int64) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	ety := func() any { if alTruthy(isU8) { return "i8" }; return "i32" }()
	if (d > 10) {
		return nil
	} else if ((numberp(xaAirOptLoopImm(r)) ||
			(alTruthy(xaAirOptLicmVarP(r)) &&
				alEqual(xaAirOptLicmTypeOf(nth(1, r), alVecRef(fx, 2)), "i64"))) &&
		alTruthy(xaAirOptLvVtInvP(r, cx))) {
		return []any{
			func() any {
				if (!alTruthy(isU8)) {
					return alSym("ii32")
				} else if alTruthy(wrapP) {
					return alSym("ii8w")
				} else {
					return alSym("ii8")
				}
			}(),
			r,
			tagP,
		}
	} else if (!alTruthy(xaAirOptLicmVarP(r))) {
		return nil
	} else {
		op := xaAirOptLoopDefOp(r, fx)
		args := xaAirOptLoopDefArgs(r, fx)
		if (alTruthy(tagP) &&
			alEqual(op, "l.shl") &&
			(xaListLen(args) == 2) &&
			alEqual(nth(1, args), []any{alSym("imm-i"), 3})) {
			return xaAirOptLvVtSubint(nth(0, args), isU8, nil, wrapP, cx, lds, alWrap((d + 1)))
		} else if ((!alTruthy(tagP)) &&
			alEqual(op, func() any { if alTruthy(isU8) { return "l.zext" }; return "l.sext" }()) &&
			(xaListLen(args) == 2)) {
			la := xaAirOptLvURes(nth(1, args), alVecRef(cx, 3), 0)
			if alTruthy(xaAirOptLicmVarP(la)) {
				return xaAirOptLvVtLd(nth(1, la), cx, ety, lds)
			} else {
				return nil
			}
		} else if (alTruthy(isU8) &&
			(!alTruthy(wrapP)) &&
			(d == 0) &&
			alEqual(op, "l.and") &&
			(xaListLen(args) == 2) &&
			alTruthy(func() any {
				msk := func() any { if alTruthy(tagP) { return 2040 }; return 255 }()
				return (alEqual(xaAirOptLoopImm(nth(1, args)), msk) || alEqual(xaAirOptLoopImm(nth(0, args)), msk))
			}())) {
			msk := func() any { if alTruthy(tagP) { return 2040 }; return 255 }()
			in := func() any { if alEqual(xaAirOptLoopImm(nth(1, args)), msk) { return nth(0, args) }; return nth(1, args) }()
			if alEqual(xaAirOptLoopDefOp(in, fx), "l.add") {
				return xaAirOptLvVtSubint(in, true, tagP, true, cx, lds, alWrap((d + 1)))
			} else {
				return nil
			}
		} else if ((xaListLen(args) == 2) &&
			(alEqual(op, "l.xor") ||
				alEqual(op, "l.and") ||
				alEqual(op, "l.or") ||
				(alTruthy(isU8) && alTruthy(wrapP) && alEqual(op, "l.add")))) {
			return xaAirOptLvVtSubintBin(op, args, ety, isU8, tagP, wrapP, cx, lds, d)
		} else {
			return nil
		}
	}
}

// Mutual helper for binary ops inside `xa-air-opt-lv-vt-subint` (keeps `vt-subint` free of non-tail self-recursion).
// local
func xaAirOptLvVtSubintBin(op any, args any, ety any, isU8 any, tagP any, wrapP any, cx any, lds any, d int64) any {
	vop := func() any { if alEqual(op, "l.add") { return "v.add" }; return xaAirOptLvMapVop(op, ety) }()
	lx := xaAirOptLvVtSubint(nth(0, args), isU8, tagP, wrapP, cx, lds, alWrap((d + 1)))
	ly := xaAirOptLvVtSubint(nth(1, args), isU8, tagP, wrapP, cx, lds, alWrap((d + 1)))
	if (alTruthy(vop) && alTruthy(lx) && alTruthy(ly)) {
		return []any{alSym("o"), vop, lx, ly}
	} else {
		return nil
	}
}

// Value tree of a stored `i32` or `i8` operand `a`: direct trace load, or `(l.trunc ety x)` (peeling `(l.sar y 3)`).
// local
func xaAirOptLvVtInt(a any, cx any, ety any, lds any) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	isU8 := alEqual(ety, "i8")
	ty := func() any { if alTruthy(xaAirOptLicmVarP(r)) { return xaAirOptLicmTypeOf(nth(1, r), alVecRef(fx, 2)) }; return nil }()
	if (!(alEqual(ty, ety))) {
		return nil
	} else if alHas(lds, nth(1, r)) {
		return xaAirOptLvVtLd(nth(1, r), cx, ety, lds)
	} else if (alEqual(xaAirOptLoopDefOp(r, fx), "l.trunc") && (xaListLen(xaAirOptLoopDefArgs(r, fx)) == 2)) {
		ta := xaAirOptLvURes(nth(1, xaAirOptLoopDefArgs(r, fx)), alVecRef(cx, 3), 0)
		sarP := alAnd(
			xaAirOptLicmVarP(ta),
			func() any {
				return (alEqual(xaAirOptLoopDefOp(ta, fx), "l.sar") &&
					alEqual(nth(1, xaAirOptLoopDefArgs(ta, fx)), []any{alSym("imm-i"), 3}))
			},
		)
		v0 := func() any { if alTruthy(sarP) { return nth(0, xaAirOptLoopDefArgs(ta, fx)) }; return ta }()
		return xaAirOptLvVtSubint(v0, isU8, sarP, nil, cx, lds, 0)
	} else if alTruthy(xaAirOptLvVtInvP(r, cx)) {
		return []any{alSym("i"), r}
	} else {
		return nil
	}
}

// Value tree of lane operand `a` for SLP matching over element type `ety`.
func xaAirOptLvVt(a any, cx any, ety any, lds any, d int64) any {
	if alEqual(ety, "f32") {
		if (d == 0) {
			return xaAirOptLvVtF32(a, cx, lds)
		} else {
			return nil
		}
	} else if (alEqual(ety, "i32") || alEqual(ety, "i8")) {
		if (d == 0) {
			return xaAirOptLvVtInt(a, cx, ety, lds)
		} else {
			return nil
		}
	} else {
		r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
		fx := alVecRef(cx, 1)
		ty := func() any {
			if alTruthy(xaAirOptLicmVarP(r)) {
				return xaAirOptLicmTypeOf(nth(1, r), alVecRef(fx, 2))
			} else if numberp(xaAirOptLoopImm(r)) {
				return "i64"
			} else {
				return nil
			}
		}()
		inv := alAnd(
			alEqual(ty, ety),
			func() any {
				return alAnd((d < 18), func() any { return xaAirOptLvVtInvP(r, cx) })
			},
		)
		if ((d > 18) || (!(alEqual(ty, ety)))) {
			return nil
		} else if alTruthy(inv) {
			return []any{alSym("i"), r}
		} else if alHas(lds, nth(1, r)) {
			return xaAirOptLvVtLd(nth(1, r), cx, ety, lds)
		} else {
			return xaAirOptLvVtOp(r, cx, ety, lds, d)
		}
	}
}

// Arithmetic node case of xa-air-opt-lv-vt. A negative product can only feed a store because it is emitted per lane.
func xaAirOptLvVtOp(r any, cx any, ety any, lds any, d int64) any {
	ins := xaAirOptLoopDef(nth(1, r), alVecRef(cx, 1))
	op := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	vop := func() any { if (alEqual(ety, "f64") && alEqual(op, "l.fmsub") && (d == 0)) { return "l.fmsub" }; return xaAirOptLvMapVop(op, ety) }()
	un := alEqual(vop, "v.sqrt")
	ternary := (alEqual(vop, "v.fma") || alEqual(vop, "l.fmsub"))
	site := xaAirOptLicmSite(nth(1, r), alVecRef(alVecRef(cx, 1), 2), alVecRef(alVecRef(cx, 1), 0))
	if ((vop == nil) ||
		(!(xaListLen(args) == func() any {
			if alTruthy(un) {
				return 1
			} else if alTruthy(ternary) {
				return 3
			} else {
				return 2
			}
		}())) ||
		(site == nil) ||
		(!(alHas(alVecRef(alVecRef(cx, 0), 1), nth(0, site))))) {
		return nil
	} else {
		x := xaAirOptLvVt(nth(0, args), cx, ety, lds, alWrap((d + 1)))
		y := func() any { if alTruthy(un) { return nil }; return xaAirOptLvVt(nth(1, args), cx, ety, lds, alWrap((d + 1))) }()
		z := func() any { if alTruthy(ternary) { return xaAirOptLvVt(nth(2, args), cx, ety, lds, alWrap((d + 1))) }; return nil }()
		if (x == nil) {
			return nil
		} else if alTruthy(un) {
			return []any{alSym("u"), vop, x}
		} else if (y == nil) {
			return nil
		} else if alTruthy(ternary) {
			if (z == nil) {
				return nil
			} else {
				return []any{alSym("f"), vop, x, y, z}
			}
		} else {
			return []any{alSym("o"), vop, x, y}
		}
	}
}

// True when `node` is any SLP invariant leaf (`'i`, `'if32`, `'if32-nz`, `'ii32`, `'ii8`, or `'ii8w`).
// local
func xaAirOptLvVtInvNodeP(node any) any {
	return (pairp(node) &&
		(alEq(alHead(node), alSym("i")) ||
			alEq(alHead(node), alSym("if32")) ||
			alEq(alHead(node), alSym("if32-nz")) ||
			alEq(alHead(node), alSym("ii32")) ||
			alEq(alHead(node), alSym("ii8")) ||
			alEq(alHead(node), alSym("ii8w"))))
}

// Dispatch-table invariant payload for an invariant leaf node: operand itself for `'i`, whole node for typed scalars.
// local
func xaAirOptLvVtInvKey(node any) any {
	if alEq(alHead(node), alSym("i")) {
		return nth(1, node)
	} else {
		return node
	}
}

// True when value tree `y` of lane l equals tree `x` of lane 0 with every load's byte position advanced by `eb * l`
// (worklist `wl` of tree pairs).
func xaAirOptLvVtEq(wl any, l int64, eb int64) any {
	if (wl == nil) {
		return true
	} else {
		x := alHead(alHead(wl))
		y := alTail(alHead(wl))
		if ((x == nil) || (y == nil) || (!(alEq(alHead(x), alHead(y))))) {
			return nil
		} else if alTruthy(xaAirOptLvVtInvNodeP(x)) {
			if alEqual(x, y) {
				return xaAirOptLvVtEq(alTail(wl), l, eb)
			} else {
				return nil
			}
		} else if alEq(alHead(x), alSym("l")) {
			if (alEqual(nth(1, x), nth(1, y)) &&
				alEqual(nth(2, x), nth(2, y)) &&
				(alWrap((nth(3, x) + alWrap((eb * l)))) == nth(3, y)) &&
				alEqual(nth(4, x), nth(4, y))) {
				return xaAirOptLvVtEq(alTail(wl), l, eb)
			} else {
				return nil
			}
		} else if (alEq(alHead(x), alSym("o")) || alEq(alHead(x), alSym("f"))) {
			if alEqual(nth(1, x), nth(1, y)) {
				rest := func() any { if alEq(alHead(x), alSym("f")) { return alCons(alCons(nth(4, x), nth(4, y)), alTail(wl)) }; return alTail(wl) }()
				return xaAirOptLvVtEq(
					alCons(alCons(nth(2, x), nth(2, y)), alCons(alCons(nth(3, x), nth(3, y)), rest)),
					l,
					eb,
				)
			} else {
				return nil
			}
		} else if alEq(alHead(x), alSym("u")) {
			if alEqual(nth(1, x), nth(1, y)) {
				return xaAirOptLvVtEq(alCons(alCons(nth(2, x), nth(2, y)), alTail(wl)), l, eb)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Load leaves ('l ...) and invariant leaves of the value trees in worklist `wl` (a unary node's missing second child
// is nil and skipped): returns (loads . invs).
func xaAirOptLvVtLeaves(wl any, lds any, invs any) any {
	if (wl == nil) {
		return alCons(lds, invs)
	} else if (alHead(wl) == nil) {
		return xaAirOptLvVtLeaves(alTail(wl), lds, invs)
	} else if alEq(alHead(alHead(wl)), alSym("l")) {
		return xaAirOptLvVtLeaves(alTail(wl), alCons(alHead(wl), lds), invs)
	} else if alTruthy(xaAirOptLvVtInvNodeP(alHead(wl))) {
		return xaAirOptLvVtLeaves(alTail(wl), lds, alCons(xaAirOptLvVtInvKey(alHead(wl)), invs))
	} else if alEq(alHead(alHead(wl)), alSym("f")) {
		return xaAirOptLvVtLeaves(append(alTail(alTail(alHead(wl))), alTail(wl)), lds, invs)
	} else {
		return xaAirOptLvVtLeaves(
			alCons(nth(2, alHead(wl)), alCons(nth(3, alHead(wl)), alTail(wl))),
			lds,
			invs,
		)
	}
}

// Store entries `(pos inst ety vterm root cb sc off val idx)` of the trace store records `sts`.
func xaAirOptLvSlpEnts(sts any, cx any, acc any) any {
	if (sts == nil) {
		return reverse(acc)
	} else {
		m := xaAirOptLvMem(alTail(alHead(sts)), cx)
		if ((m == nil) || (nth(6, m) == nil)) {
			return nil
		} else {
			return xaAirOptLvSlpEnts(
				alTail(sts),
				cx,
				alCons(alCons(alHead(alHead(sts)), alCons(alTail(alHead(sts)), m)), acc),
			)
		}
	}
}

// Store entry of `es` with the least byte position (ties keep the earlier one).
func xaAirOptLvSlpMin(es any, best any) any {
	if (es == nil) {
		return best
	} else if (nth(5, alHead(es)) < nth(5, best)) {
		return xaAirOptLvSlpMin(alTail(es), alHead(es))
	} else {
		return xaAirOptLvSlpMin(alTail(es), best)
	}
}

// Lane map ((cb - c0) / eb -> store entry) when every entry of `es` shares the element type, vector, root, scale and
// displacement of `first` and the byte positions are distinct multiples of `eb` above c0 within g lanes; else nil.
func xaAirOptLvSlpLanes(es any, first any, c0 int64, g int64, eb int64, m any) any {
	if (es == nil) {
		return m
	} else {
		e := alHead(es)
		dc := alWrap((nth(5, e) - c0))
		k := alWrap(alDiv(dc, eb))
		if ((!(alWrap((k * eb)) == dc)) ||
			(k < 0) ||
			(k >= g) ||
			alHas(m, k) ||
			(!(alEqual(nth(2, e), nth(2, first)))) ||
			(!(alEqual(nth(3, e), nth(3, first)))) ||
			(!(alEqual(nth(4, e), nth(4, first)))) ||
			(!(alEqual(nth(6, e), nth(6, first))))) {
			return nil
		} else {
			return xaAirOptLvSlpLanes(alTail(es), first, c0, g, eb, alPut(m, k, e))
		}
	}
}

// Value trees of lanes l..g-1, each checked against lane 0's tree `t0` advanced by its lane: returns all trees or nil.
func xaAirOptLvSlpTrees(lanes any, l int64, g int64, eb int64, cx any, ety any, lds any, t0 any, acc any) any {
	if (l >= g) {
		return acc
	} else {
		tl := xaAirOptLvVt(nth(8, alGet(lanes, l)), cx, ety, lds, 0)
		if ((!(tl == nil)) && alTruthy(xaAirOptLvVtEq([]any{alCons(t0, tl)}, l, eb))) {
			return xaAirOptLvSlpTrees(lanes, alWrap((l + 1)), g, eb, cx, ety, lds, t0, alCons(tl, acc))
		} else {
			return nil
		}
	}
}

// True when no store entry of `es` before trace position `pos` writes byte position `c`.
func xaAirOptLvSlpUnwrittenP(es any, pos int64, c int64) any {
	if (es == nil) {
		return true
	} else if ((nth(0, alHead(es)) < pos) && (nth(5, alHead(es)) == c)) {
		return nil
	} else {
		return xaAirOptLvSlpUnwrittenP(alTail(es), pos, c)
	}
}

// Same-vector screen of load leaf `x` against the lane group `gr` (#(g lanes dterm droot trees es c0 early)).
func xaAirOptLvMsSameP(x any, gr any, mode any, u int64, eb int64) any {
	e := alHead(alVecRef(gr, 5))
	dc := alWrap((alVecRef(gr, 6) - nth(3, x)))
	k := alWrap(alDiv(dc, eb))
	return alAnd(
		alEqual(nth(2, x), alVecRef(gr, 3)),
		func() any {
			return alAnd(
				(alWrap((k * eb)) == dc),
				func() any {
					return func() any {
						if alEq(mode, alSym("u")) {
							return xaAirOptLvSlpUnwrittenP(alVecRef(gr, 5), nth(6, x), nth(3, x))
						} else if alEq(mode, alSym("s2")) {
							return alAnd(
								xaAirOptLvSlpUnwrittenP(alVecRef(gr, 5), nth(6, x), nth(3, x)),
								func() any {
									return (!((k >= 1) && (k < alWrap((2 * u)))))
								},
							)
						} else {
							return (!(((k >= 1) && (k < u)) || ((k == 0) && (nth(6, x) > nth(0, e)))))
						}
					}()
				},
			)
		},
	)
}

// Vector pair list `ps` with the unordered pair (a . b) added unless present.
func xaAirOptLvPairPlus(a any, b any, ps any) any {
	if (alTruthy(xaAirOptLvMemOpP(alCons(a, b), ps)) || alTruthy(xaAirOptLvMemOpP(alCons(b, a), ps))) {
		return ps
	} else {
		return alCons(alCons(a, b), ps)
	}
}

// Same-vector runtime non-overlap guard record `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` for a single-latch
// `'s` load `x` reading group `gr`'s vector at a distinct root advancing `eb` bytes/iter; nil when unsupported.
// local
func xaAirOptLvMsNoov(x any, gr any, eb int64, vf int64) any {
	e := alHead(alVecRef(gr, 5))
	wbytes := alWrap((alWrap((2 * vf)) * eb))
	if ((wbytes > 0) && (!(nth(9, e) == nil)) && (!(nth(7, x) == nil))) {
		return []any{
			alSym("noov"),
			nth(9, e),
			nth(6, e),
			nth(7, e),
			nth(7, x),
			nth(4, x),
			nth(5, x),
			wbytes,
			(nth(6, x) < nth(0, e)),
		}
	} else {
		return nil
	}
}

// Load leaf `x` against the lane groups `gs`: a group whose vector it reads must pass xa-air-opt-lv-ms-same-p (or emit
// a `'noov` runtime offset guard on `'s`), every other group's vector is paired for a dispatch inequality test.
func xaAirOptLvMsX(x any, gs any, mode any, u int64, eb int64, vf int64, ps any) any {
	if (gs == nil) {
		return ps
	} else if alEqual(nth(1, x), alVecRef(alHead(gs), 2)) {
		if alTruthy(xaAirOptLvMsSameP(x, alHead(gs), mode, u, eb)) {
			return xaAirOptLvMsX(x, alTail(gs), mode, u, eb, vf, ps)
		} else if alEq(mode, alSym("s")) {
			nv := xaAirOptLvMsNoov(x, alHead(gs), eb, vf)
			if (nv == nil) {
				return alSym("no")
			} else {
				return xaAirOptLvMsX(
					x,
					alTail(gs),
					mode,
					u,
					eb,
					vf,
					func() any { if alTruthy(xaAirOptLvMemOpP(nv, ps)) { return ps }; return alCons(nv, ps) }(),
				)
			}
		} else {
			return alSym("no")
		}
	} else {
		return xaAirOptLvMsX(
			x,
			alTail(gs),
			mode,
			u,
			eb,
			vf,
			xaAirOptLvPairPlus(
				[]any{alSym("var"), nth(1, alVecRef(alHead(gs), 2))},
				[]any{alSym("var"), nth(1, nth(1, x))},
				ps,
			),
		)
	}
}

// Alias and coverage screen of the load leaves `ls` against the lane groups `gs` (xa-air-opt-lv-ms-x).
func xaAirOptLvMsAlias(ls any, gs any, mode any, cx any, c int64, u int64, eb int64, vf int64, chk any, poss any, ps any) any {
	if (ls == nil) {
		return alCons(poss, ps)
	} else {
		x := alHead(ls)
		ok := func() any {
			if alEq(mode, alSym("u")) {
				return alHas(chk, xaAirOptLvSlpIdxKey(nth(7, x), alVecRef(cx, 3), alVecRef(cx, 1)))
			} else if alEq(mode, alSym("s2")) {
				return alEqual(xaAirOptLvDv(nth(2, x), cx, c, 0), alWrap((2 * eb)))
			} else {
				return alEqual(xaAirOptLvDv(nth(2, x), cx, c, 0), eb)
			}
		}()
		p2 := func() any { if alTruthy(ok) { return xaAirOptLvMsX(x, gs, mode, u, eb, vf, ps) }; return alSym("no") }()
		if alEq(p2, alSym("no")) {
			return nil
		} else {
			return xaAirOptLvMsAlias(alTail(ls), gs, mode, cx, c, u, eb, vf, chk, alPut(poss, nth(6, x), true), p2)
		}
	}
}

// Inequality pairs `ps` extended with every pair of lane-group vectors (`rest` the groups after the first of `gs`):
// 'no when two groups store the same vector, which a dispatch could not order.
func xaAirOptLvMsGpairs(gs any, rest any, ps any) any {
	if (gs == nil) {
		return ps
	} else if (rest == nil) {
		return xaAirOptLvMsGpairs(
			alTail(gs),
			func() any { if pairp(alTail(gs)) { return alTail(alTail(gs)) }; return nil }(),
			ps,
		)
	} else if alEqual(alVecRef(alHead(gs), 2), alVecRef(alHead(rest), 2)) {
		return alSym("no")
	} else {
		return xaAirOptLvMsGpairs(
			gs,
			alTail(rest),
			xaAirOptLvPairPlus(
				[]any{alSym("var"), nth(1, alVecRef(alHead(gs), 2))},
				[]any{alSym("var"), nth(1, alVecRef(alHead(rest), 2))},
				ps,
			),
		)
	}
}

// Value trees of every lane group of `gs`, appended in group order.
func xaAirOptLvMsTrees(gs any, acc any) any {
	if (gs == nil) {
		return acc
	} else {
		return xaAirOptLvMsTrees(alTail(gs), append(acc, alVecRef(alHead(gs), 4)))
	}
}

// True when a load leaf of `ls` reads vector `dterm`.
func xaAirOptLvMsLdP(ls any, dterm any) any {
	if (ls == nil) {
		return nil
	} else if alEqual(nth(1, alHead(ls)), dterm) {
		return true
	} else {
		return xaAirOptLvMsLdP(alTail(ls), dterm)
	}
}

// Lane groups `gs` with field 7 set: true when a single-latch group's vector no later group's value trees load, so
// its stores may follow its own values at once (other vectors are proven distinct); two-latch groups store last.
func xaAirOptLvMsEarly(gs any, mode any, acc any) any {
	if (gs == nil) {
		return reverse(acc)
	} else {
		gr := alHead(gs)
		ok := (alEq(mode, alSym("s")) &&
			(!(alTruthy(xaAirOptLvMsLdP(
				alHead(xaAirOptLvVtLeaves(xaAirOptLvMsTrees(alTail(gs), nil), nil, nil)),
				alVecRef(gr, 2),
			)))))
		return xaAirOptLvMsEarly(
			alTail(gs),
			mode,
			alCons([]any{
				alVecRef(gr, 0),
				alVecRef(gr, 1),
				alVecRef(gr, 2),
				alVecRef(gr, 3),
				alVecRef(gr, 4),
				alVecRef(gr, 5),
				alVecRef(gr, 6),
				ok,
			}, acc),
		)
	}
}

// Invariant first operands (deduplicated) of the `v.add`/`v.mul` nodes of the value trees in worklist `wl`.
func xaAirOptLvNnScan(wl any, acc any) any {
	if (wl == nil) {
		return acc
	} else if (alHead(wl) == nil) {
		return xaAirOptLvNnScan(alTail(wl), acc)
	} else if alEq(alHead(alHead(wl)), alSym("o")) {
		x := alHead(wl)
		a := nth(2, x)
		hit := ((alEqual(nth(1, x), "v.add") || alEqual(nth(1, x), "v.mul")) &&
			alEq(alHead(a), alSym("i")) &&
			(!(alTruthy(xaAirOptLvMemOpP(nth(1, a), acc)))))
		return xaAirOptLvNnScan(
			alCons(nth(2, x), alCons(nth(3, x), alTail(wl))),
			func() any { if alTruthy(hit) { return alCons(nth(1, a), acc) }; return acc }(),
		)
	} else if alEq(alHead(alHead(wl)), alSym("u")) {
		return xaAirOptLvNnScan(alCons(nth(2, alHead(wl)), alTail(wl)), acc)
	} else {
		return xaAirOptLvNnScan(alTail(wl), acc)
	}
}

// Plan #(ety u groups pairs invs mode nn) of the lane groups `gs` (nil on failure) whose load leaves pass the alias.
func xaAirOptLvMsPlan(gs any, ety any, u int64, mode any, cx any, c int64, chk any, lds any) any {
	eb := xaAirOptLvEb(ety)
	vf := xaAirOptLvVf(ety)
	ts := func() any { if ((gs == nil) || (eb <= 0)) { return nil }; return xaAirOptLvMsTrees(gs, nil) }()
	lv := func() any { if (ts == nil) { return nil }; return xaAirOptLvVtLeaves(ts, nil, nil) }()
	gp := func() any { if (ts == nil) { return alSym("no") }; return xaAirOptLvMsGpairs(gs, alTail(gs), nil) }()
	al := func() any { if alEq(gp, alSym("no")) { return nil }; return xaAirOptLvMsAlias(alHead(lv), gs, mode, cx, c, u, eb, vf, chk, map[any]any{}, gp) }()
	if ((al == nil) || (!(alLen(alHead(al)) == alLen(lds)))) {
		return nil
	} else {
		return []any{
			ety,
			u,
			xaAirOptLvMsEarly(gs, mode, nil),
			alTail(al),
			alTail(lv),
			mode,
			func() any { if (alEqual(ety, "f64") || alEqual(ety, "f32")) { return xaAirOptLvNnScan(ts, nil) }; return nil }(),
		}
	}
}

// Canonical bounds-check key for `op`: normalizes `(l.val.bits v)` of a non-pointer `v` to `"vb:<v>"`.
func xaAirOptLvSlpIdxKey(op any, pb any, fx any) any {
	da := func() any { if alEqual(xaAirOptLoopDefOp(op, fx), "l.val.bits") { return xaAirOptLoopDefArgs(op, fx) }; return nil }()
	v := func() any { if (pairp(da) && (alTail(da) == nil)) { return xaAirOptLvURes(alHead(da), pb, 0) }; return nil }()
	if (alTruthy(xaAirOptLicmVarP(v)) && alTruthy(xaAirOptBwNonptrP(nth(1, v), fx))) {
		return alCat("vb:", nth(1, v))
	} else {
		return alStr(op)
	}
}

// Map of the resolved index operands (canonicalized keys) of the bounds checks among `chks`.
func xaAirOptLvSlpChk(chks any, pb any, fx any, m any) any {
	if (chks == nil) {
		return m
	} else if alEq(alHead(alHead(chks)), alSym("b")) {
		return xaAirOptLvSlpChk(
			alTail(chks),
			pb,
			fx,
			alPut(m, xaAirOptLvSlpIdxKey(xaAirOptLvURes(nth(1, alHead(chks)), pb, 0), pb, fx), true),
		)
	} else {
		return xaAirOptLvSlpChk(alTail(chks), pb, fx, m)
	}
}

// True when the index of every store entry of `es` is a checked index of `chk`.
func xaAirOptLvSlpStChkP(es any, chk any, pb any, fx any) any {
	if (es == nil) {
		return true
	} else if alHas(chk, xaAirOptLvSlpIdxKey(nth(9, alHead(es)), pb, fx)) {
		return xaAirOptLvSlpStChkP(alTail(es), chk, pb, fx)
	} else {
		return nil
	}
}

// True when operand `a` is in the list `xs`.
func xaAirOptLvMemOpP(a any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(a, alHead(xs)) {
		return true
	} else {
		return xaAirOptLvMemOpP(a, alTail(xs))
	}
}

// Store entries `es` (in trace order) partitioned by element type, vector, root, scale and displacement into
// lane-group candidates, in first-seen order (`keys` reversed), entries in trace order.
func xaAirOptLvSlpPart(es any, keys any, m any) any {
	if (es == nil) {
		return xaAirOptLvSlpPartOut(keys, m, nil)
	} else {
		e := alHead(es)
		k := alStr([]any{nth(2, e), nth(3, e), nth(4, e), nth(6, e)})
		return xaAirOptLvSlpPart(
			alTail(es),
			func() any { if alHas(m, k) { return keys }; return alCons(k, keys) }(),
			alPut(m, k, alCons(e, alGet(m, k))),
		)
	}
}

// Partitions of `m` for the reversed key list `rk`, returned in first-seen order with entries in trace order.
func xaAirOptLvSlpPartOut(rk any, m any, acc any) any {
	if (rk == nil) {
		return acc
	} else {
		return xaAirOptLvSlpPartOut(alTail(rk), m, alCons(reverse(alGet(m, alHead(rk))), acc))
	}
}

// Lane groups #(g lanes dterm droot trees es c0 early) of the store partitions `ps` of a two-latch trace.
func xaAirOptLvSlpGbuild(ps any, cx any, ety any, lds any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		eb := xaAirOptLvEb(ety)
		vf := xaAirOptLvVf(ety)
		es := alHead(ps)
		g := xaListLen(es)
		first := xaAirOptLvSlpMin(alTail(es), alHead(es))
		lanes := func() any {
			if ((eb > 0) &&
				(g >= vf) &&
				(g <= alWrap((8 * vf))) &&
				(alMod(g, vf) == 0) &&
				alEqual(nth(2, first), ety)) {
				return xaAirOptLvSlpLanes(es, first, nth(5, first), g, eb, map[any]any{})
			} else {
				return nil
			}
		}()
		t0 := func() any { if (lanes == nil) { return nil }; return xaAirOptLvVt(nth(8, alGet(lanes, 0)), cx, ety, lds, 0) }()
		ts := func() any { if (t0 == nil) { return nil }; return xaAirOptLvSlpTrees(lanes, 1, g, eb, cx, ety, lds, t0, []any{t0}) }()
		if (ts == nil) {
			return nil
		} else {
			return xaAirOptLvSlpGbuild(
				alTail(ps),
				cx,
				ety,
				lds,
				alCons([]any{g, lanes, nth(3, first), nth(4, first), ts, es, nth(5, first), nil}, acc),
			)
		}
	}
}

// SLP plan (xa-air-opt-lv-ms-plan) of a two-latch trace with walk state `ws`.
func xaAirOptLvSlpPlan(ws any, cx any) any {
	es := xaAirOptLvSlpEnts(reverse(alVecRef(ws, 4)), cx, nil)
	chk := xaAirOptLvSlpChk(alVecRef(ws, 5), alVecRef(ws, 1), alVecRef(cx, 1), map[any]any{})
	ety := func() any { if pairp(es) { return nth(2, alHead(es)) }; return "" }()
	ps := func() any { if (pairp(es) && alTruthy(xaAirOptLvSlpStChkP(es, chk, alVecRef(ws, 1), alVecRef(cx, 1)))) { return xaAirOptLvSlpPart(es, nil, map[any]any{}) }; return nil }()
	gs := func() any { if (pairp(ps) && (xaListLen(ps) <= 4)) { return xaAirOptLvSlpGbuild(ps, cx, ety, alVecRef(ws, 3), nil) }; return nil }()
	return xaAirOptLvMsPlan(gs, ety, 0, alSym("u"), cx, 0, chk, alVecRef(ws, 3))
}

// Byte offset `idx * sc + off` of renamed element index `idx` (`sc` 1, 4, or 8): returns (opnd . ms).
func xaAirOptLvSvBoff(idx any, sc int64, off int64, env any, pb any, ms any, fx any) any {
	ri := xaAirOptSubstOp(xaAirOptLvURes(idx, pb, 0), env)
	sh := func() any {
		if (sc == 8) {
			return xaAirOptLoopEmit(ms, "lv_sh", "i64", "l.shl", []any{ri, []any{alSym("imm-i"), 3}}, fx)
		} else if (sc == 4) {
			return xaAirOptLoopEmit(ms, "lv_s4", "i64", "l.shl", []any{ri, []any{alSym("imm-i"), 2}}, fx)
		} else {
			return alCons(ri, ms)
		}
	}()
	return xaAirOptLoopEmit(
		alTail(sh),
		"lv_bo",
		"i64",
		"l.add",
		[]any{alHead(sh), []any{alSym("imm-i"), off}},
		fx,
	)
}

// Rematerializable `f64` constant descriptor `('bc imm-i)` or `('dl imm-data off)` for in-body broadcast, else nil.
// local
func xaAirOptLvKcInfo(op any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(op)) { return xaAirOptLoopDef(nth(1, op), fx) }; return nil }()
	iop := func() any { if (ins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
	ia := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	if (alEqual(iop, "l.bitcast") &&
		(xaListLen(ia) == 2) &&
		pairp(nth(1, ia)) &&
		alEq(alHead(nth(1, ia)), alSym("imm-i"))) {
		return []any{alSym("bc"), nth(1, ia)}
	} else if (alEqual(iop, "l.load") &&
		(xaListLen(ia) == 3) &&
		alTruthy(xaAirOptLicmVarP(nth(1, ia))) &&
		numberp(xaAirOptLoopImm(nth(2, ia)))) {
		di := xaAirOptLoopDef(nth(1, nth(1, ia)), fx)
		da := func() any { if ((!(di == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(di)), "h.const")) { return xaAirInstArgs(di) }; return nil }()
		if (pairp(da) &&
			(alTail(da) == nil) &&
			pairp(alHead(da)) &&
			alEq(alHead(alHead(da)), alSym("imm-data"))) {
			return []any{alSym("dl"), alHead(da), nth(2, ia)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Emit in-body scalar constant + `v.broadcast` for descriptor `kc` (`('bc imm)` or `('dl data off)`): returns `(op . ms)`.
// local
func xaAirOptLvSvKc(kc any, vty any, ms any, fx any) any {
	sc := func() any {
		if alEq(alHead(kc), alSym("bc")) {
			return xaAirOptLoopEmit(
				ms,
				"lv_kf",
				"f64",
				"l.bitcast",
				[]any{[]any{alSym("imm-type"), "f64"}, nth(1, kc)},
				fx,
			)
		} else {
			dc := xaAirOptLoopEmit(ms, "lv_kd", "val", "h.const", []any{nth(1, kc)}, fx)
			return xaAirOptLoopEmit(
				alTail(dc),
				"lv_kl",
				"f64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "f64"}, alHead(dc), nth(2, kc)},
				fx,
			)
		}
	}()
	return xaAirOptLoopEmit(
		alTail(sc),
		"lv_kv",
		vty,
		"v.broadcast",
		[]any{[]any{alSym("imm-type"), vty}, alHead(sc)},
		fx,
	)
}

// Vector value of lane operand `a` for the sub-group that starts at its lane.
func xaAirOptLvSv(a any, cx any, env any, bm any, lds any, vty any, ms any, d int64) any {
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	fx := alVecRef(cx, 1)
	key := alStr(r)
	if (d > 20) {
		return nil
	} else if alHas(bm, key) {
		return alCons(alGet(bm, key), ms)
	} else if alHas(bm, alCat("kc:", key)) {
		return xaAirOptLvSvKc(alGet(bm, alCat("kc:", key)), vty, ms, fx)
	} else if (!alTruthy(xaAirOptLicmVarP(r))) {
		return nil
	} else if alHas(alVecRef(ms, 2), nth(1, r)) {
		return alCons(alGet(alVecRef(ms, 2), nth(1, r)), ms)
	} else {
		e := func() any {
			if alHas(lds, nth(1, r)) {
				args := xaAirInstArgs(alTail(alGet(lds, nth(1, r))))
				bo := xaAirOptLvSvBoff(
					nth(2, args),
					xaAirOptLoopImm(nth(3, args)),
					xaAirOptLoopImm(nth(4, args)),
					env,
					alVecRef(cx, 3),
					ms,
					fx,
				)
				vb := xaAirOptSubstOp(xaAirOptLvURes(nth(1, args), alVecRef(cx, 3), 0), env)
				return xaAirOptLoopEmit(
					alTail(bo),
					"lv_vl",
					vty,
					"v.load",
					[]any{[]any{alSym("imm-type"), vty}, vb, alHead(bo)},
					fx,
				)
			} else {
				return xaAirOptLvSvOp(r, cx, env, bm, lds, vty, ms, d)
			}
		}()
		if (e == nil) {
			return nil
		} else {
			return alCons(alHead(e), []any{
				alVecRef(alTail(e), 0),
				alVecRef(alTail(e), 1),
				alPut(alVecRef(alTail(e), 2), nth(1, r), alHead(e)),
			})
		}
	}
}

// Unary-, binary-, and ternary-op case of xa-air-opt-lv-sv (evaluates `v.fma` arg 2 first so Horner chains need <= 4 YMMs).
func xaAirOptLvSvOp(r any, cx any, env any, bm any, lds any, vty any, ms any, d int64) any {
	ins := xaAirOptLoopDef(nth(1, r), alVecRef(cx, 1))
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	vop := func() any { if (ins == nil) { return nil }; return xaAirOptLvMapVop(xaAirOptLicmOpstr(xaAirInstOp(ins)), nth(1, vty)) }()
	un := alEqual(vop, "v.sqrt")
	ternary := alEqual(vop, "v.fma")
	ok := ((!(vop == nil)) &&
		(xaListLen(args) == func() any {
			if alTruthy(un) {
				return 1
			} else if alTruthy(ternary) {
				return 3
			} else {
				return 2
			}
		}()))
	if (!alTruthy(ok)) {
		return nil
	} else if alTruthy(ternary) {
		z := xaAirOptLvSv(nth(2, args), cx, env, bm, lds, vty, ms, alWrap((d + 1)))
		x := func() any { if alTruthy(z) { return xaAirOptLvSv(nth(0, args), cx, env, bm, lds, vty, alTail(z), alWrap((d + 1))) }; return nil }()
		y := func() any { if alTruthy(x) { return xaAirOptLvSv(nth(1, args), cx, env, bm, lds, vty, alTail(x), alWrap((d + 1))) }; return nil }()
		if (y == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit(
				alTail(y),
				"lv_vo",
				vty,
				vop,
				[]any{alHead(x), alHead(y), alHead(z)},
				alVecRef(cx, 1),
			)
		}
	} else {
		cm := alAnd((!alTruthy(un)), func() any { return xaAirOptLvSvCommP(nth(0, args), vop, cx, bm, vty) })
		rb := func() any { if ((!alTruthy(un)) && (!alTruthy(cm))) { return xaAirOptLvSvRebc(nth(0, args), cx, env, bm, vty, ms) }; return nil }()
		x := func() any {
			if alTruthy(cm) {
				return xaAirOptLvSv(nth(1, args), cx, env, bm, lds, vty, ms, alWrap((d + 1)))
			} else if (!(rb == nil)) {
				return rb
			} else {
				return xaAirOptLvSv(nth(0, args), cx, env, bm, lds, vty, ms, alWrap((d + 1)))
			}
		}()
		y := func() any {
			if ((x == nil) || alTruthy(un)) {
				return x
			} else if alTruthy(cm) {
				return xaAirOptLvSv(nth(0, args), cx, env, bm, lds, vty, alTail(x), alWrap((d + 1)))
			} else {
				return xaAirOptLvSv(nth(1, args), cx, env, bm, lds, vty, alTail(x), alWrap((d + 1)))
			}
		}()
		if (y == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit(
				alTail(y),
				"lv_vo",
				vty,
				vop,
				func() any { if alTruthy(un) { return []any{alHead(x)} }; return []any{alHead(x), alHead(y)} }(),
				alVecRef(cx, 1),
			)
		}
	}
}

// Pack the three vector inputs of a store-root FMSUB for ordered, fused lane stores.
func xaAirOptLvSvFmsub(args any, cx any, env any, bm any, lds any, vty any, ms any, acc any) any {
	if (args == nil) {
		return alCons(alCons(alSym("fmsub"), reverse(acc)), ms)
	} else {
		r := xaAirOptLvSv(alHead(args), cx, env, bm, lds, vty, ms, 1)
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLvSvFmsub(alTail(args), cx, env, bm, lds, vty, alTail(r), alCons(alHead(r), acc))
		}
	}
}

// True when the body may compute `a vop b` as `b vop a` with the hoisted broadcast of the invariant.
func xaAirOptLvSvCommP(a any, vop any, cx any, bm any, vty any) any {
	key := alStr(xaAirOptLvURes(a, alVecRef(cx, 3), 0))
	return alAnd(
		alHas(bm, "cm"),
		func() any {
			return alAnd(
				alHas(bm, key),
				func() any {
					return func() any {
						if (alEqual(nth(1, vty), "f64") || alEqual(nth(1, vty), "f32")) {
							return ((alEqual(vop, "v.add") || alEqual(vop, "v.mul")) && alHas(bm, alCat("nn:", key)))
						} else {
							return (alEqual(vop, "v.add") ||
								alEqual(vop, "v.and") ||
								alEqual(vop, "v.or") ||
								alEqual(vop, "v.xor"))
						}
					}()
				},
			)
		},
	)
}

// Emit vector value directly from a parsed `f32`/`i32`/`i8` value tree `node`, memoizing trace loads by load name in
// `ms[2]` so multi-store bodies share loads across stores. Returns `(opnd . ms)` or nil.
// local
func xaAirOptLvSvTree(node any, cx any, env any, bm any, lds any, vty any, ms any, d int64) any {
	fx := alVecRef(cx, 1)
	if ((node == nil) || (d > 12)) {
		return nil
	} else if alTruthy(xaAirOptLvVtInvNodeP(node)) {
		key := alStr(xaAirOptLvVtInvKey(node))
		if alHas(bm, key) {
			return alCons(alGet(bm, key), ms)
		} else {
			return nil
		}
	} else if alEq(alHead(node), alSym("l")) {
		lnm := nth(8, node)
		if alHas(alVecRef(ms, 2), lnm) {
			return alCons(alGet(alVecRef(ms, 2), lnm), ms)
		} else if (!(alHas(lds, lnm))) {
			return nil
		} else {
			args := xaAirInstArgs(alTail(alGet(lds, lnm)))
			bo := xaAirOptLvSvBoff(
				nth(2, args),
				xaAirOptLoopImm(nth(3, args)),
				xaAirOptLoopImm(nth(4, args)),
				env,
				alVecRef(cx, 3),
				ms,
				fx,
			)
			vb := xaAirOptSubstOp(xaAirOptLvURes(nth(1, args), alVecRef(cx, 3), 0), env)
			e := xaAirOptLoopEmit(
				alTail(bo),
				"lv_vl",
				vty,
				"v.load",
				[]any{[]any{alSym("imm-type"), vty}, vb, alHead(bo)},
				fx,
			)
			return alCons(alHead(e), []any{
				alVecRef(alTail(e), 0),
				alVecRef(alTail(e), 1),
				alPut(alVecRef(alTail(e), 2), lnm, alHead(e)),
			})
		}
	} else if (alEq(alHead(node), alSym("f")) || alEq(alHead(node), alSym("o"))) {
		return xaAirOptLvSvTreeOp(node, cx, env, bm, lds, vty, ms, d)
	} else {
		return nil
	}
}

// Mutual helper for `'f` and `'o` nodes of `xa-air-opt-lv-sv-tree` (keeps `sv-tree` free of non-tail self-recursion).
// local
func xaAirOptLvSvTreeOp(node any, cx any, env any, bm any, lds any, vty any, ms any, d int64) any {
	fx := alVecRef(cx, 1)
	if alEq(alHead(node), alSym("f")) {
		rx := xaAirOptLvSvTree(nth(2, node), cx, env, bm, lds, vty, ms, alWrap((d + 1)))
		ry := func() any { if alTruthy(rx) { return xaAirOptLvSvTree(nth(3, node), cx, env, bm, lds, vty, alTail(rx), alWrap((d + 1))) }; return nil }()
		rz := func() any { if alTruthy(ry) { return xaAirOptLvSvTree(nth(4, node), cx, env, bm, lds, vty, alTail(ry), alWrap((d + 1))) }; return nil }()
		if alTruthy(rz) {
			return xaAirOptLoopEmit(
				alTail(rz),
				"lv_vo",
				vty,
				nth(1, node),
				[]any{alHead(rx), alHead(ry), alHead(rz)},
				fx,
			)
		} else {
			return nil
		}
	} else {
		vop := nth(1, node)
		nx := nth(2, node)
		ny := nth(3, node)
		xkey := func() any { if alTruthy(xaAirOptLvVtInvNodeP(nx)) { return alStr(xaAirOptLvVtInvKey(nx)) }; return "" }()
		cm := alAnd(
			xaAirOptLvVtInvNodeP(nx),
			func() any {
				return alAnd(
					alHas(bm, "cm"),
					func() any {
						return alAnd(
							alHas(bm, xkey),
							func() any {
								return func() any {
									if alEqual(nth(1, vty), "f32") {
										return ((alEqual(vop, "v.add") || alEqual(vop, "v.mul")) && alHas(bm, alCat("nn:", xkey)))
									} else {
										return (alEqual(vop, "v.add") ||
											alEqual(vop, "v.and") ||
											alEqual(vop, "v.or") ||
											alEqual(vop, "v.xor"))
									}
								}()
							},
						)
					},
				)
			},
		)
		r0 := xaAirOptLvSvTree(
			func() any { if alTruthy(cm) { return ny }; return nx }(),
			cx,
			env,
			bm,
			lds,
			vty,
			ms,
			alWrap((d + 1)),
		)
		r1 := func() any {
			if alTruthy(r0) {
				return xaAirOptLvSvTree(
					func() any { if alTruthy(cm) { return nx }; return ny }(),
					cx,
					env,
					bm,
					lds,
					vty,
					alTail(r0),
					alWrap((d + 1)),
				)
			} else {
				return nil
			}
		}()
		if alTruthy(r1) {
			return xaAirOptLoopEmit(alTail(r1), "lv_vo", vty, vop, []any{alHead(r0), alHead(r1)}, fx)
		} else {
			return nil
		}
	}
}

// In-body `v.broadcast` of an invariant first operand `a` that is a header parameter or an outside value.
func xaAirOptLvSvRebc(a any, cx any, env any, bm any, vty any, ms any) any {
	fx := alVecRef(cx, 1)
	r := xaAirOptLvURes(a, alVecRef(cx, 3), 0)
	nm := func() any { if alTruthy(xaAirOptLicmVarP(r)) { return nth(1, r) }; return "" }()
	site := func() any { if alTruthy(xaAirOptLicmVarP(r)) { return xaAirOptLicmSite(nm, alVecRef(fx, 2), alVecRef(fx, 0)) }; return nil }()
	invOk := (pairp(site) &&
		alHas(bm, alStr(r)) &&
		((!(alHas(alVecRef(alVecRef(cx, 0), 1), nth(0, site)))) || alHas(alVecRef(cx, 6), nm)))
	if alTruthy(invOk) {
		return xaAirOptLoopEmit(
			ms,
			"lv_vr",
			vty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, xaAirOptSubstOp(r, env)},
			fx,
		)
	} else {
		return nil
	}
}

// Trace items kept by an SLP body from the item list `items` in trace order.
func xaAirOptLvSlpKeep(items any, dropped any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		ins := alTail(it)
		ds := xaAirInstDsts(ins)
		iop := xaAirOptLicmOpstr(xaAirInstOp(ins))
		fconst := (pairp(ds) &&
			(alEqual(nth(1, alHead(ds)), "f64") || alEqual(nth(1, alHead(ds)), "f32")) &&
			(alEqual(iop, "l.bitcast") || alEqual(iop, "l.load")))
		ok := (alEq(alHead(it), alSym("emit")) &&
			(!alTruthy(fconst)) &&
			(!(alTruthy(xaAirOptLvUsesAnyP(xaAirInstArgs(ins), dropped)))))
		if alTruthy(ok) {
			return xaAirOptLvSlpKeep(alTail(items), dropped, alCons(ins, acc))
		} else {
			return xaAirOptLvSlpKeep(alTail(items), xaAirOptLvPutDs(ds, dropped), acc)
		}
	}
}

// True when an operand list names a variable of the map `m`.
func xaAirOptLvUsesAnyP(args any, m any) any {
	if (args == nil) {
		return nil
	} else if (alTruthy(xaAirOptLicmVarP(alHead(args))) && alHas(m, nth(1, alHead(args)))) {
		return true
	} else {
		return xaAirOptLvUsesAnyP(alTail(args), m)
	}
}

// The map `m` with every destination name of `ds` added.
func xaAirOptLvPutDs(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaAirOptLvPutDs(alTail(ds), alPut(m, nth(0, alHead(ds)), true))
	}
}

// Materialize and guard one invariant payload of `invs` (`'if32`, `'if32-nz`, `'ii32`, `'ii8`, `'ii8w`, or plain
// operand): returns `(list scalar-op conds ms nn-p)` or nil.
// local
func xaAirOptLvSlpInvOne(inv any, cx any, ms any, conds any) any {
	fx := alVecRef(cx, 1)
	tag := func() any { if pairp(inv) { return alHead(inv) }; return nil }()
	if alEq(tag, alSym("if32-nz")) {
		f0 := xaAirOptLoopEmit(
			ms,
			"lv_nz",
			"f64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("imm-i"), -9223372036854775808}},
			fx,
		)
		s32 := xaAirOptLoopEmit(alTail(f0), "lv_nf", "f32", "l.cvt.f32.f64", []any{alHead(f0)}, fx)
		return []any{alHead(s32), conds, alTail(s32), true}
	} else if alEq(tag, alSym("if32")) {
		ri := xaAirOptLvEv(nth(1, inv), cx, nil, ms, nil, 0)
		if ((ri == nil) || alTruthy(nth(3, ri))) {
			return nil
		} else {
			s32 := xaAirOptLoopEmit(nth(1, ri), "lv_sf", "f32", "l.cvt.f32.f64", []any{nth(0, ri)}, fx)
			sb := xaAirOptLoopEmit(alTail(s32), "lv_sb", "f64", "l.cvt.f64.f32", []any{alHead(s32)}, fx)
			ceq := xaAirOptLoopEmit(
				alTail(sb),
				"lv_se",
				"b1",
				"l.fcmp",
				[]any{[]any{alSym("imm-sym"), "oeq"}, alHead(sb), nth(0, ri)},
				fx,
			)
			return []any{alHead(s32), alCons(alHead(ceq), conds), alTail(ceq), true}
		}
	} else if (alEq(tag, alSym("ii32")) || alEq(tag, alSym("ii8")) || alEq(tag, alSym("ii8w"))) {
		ri := xaAirOptLvEv(nth(1, inv), cx, nil, ms, nil, 0)
		if ((ri == nil) || alTruthy(nth(3, ri))) {
			return nil
		} else {
			tp := nth(2, inv)
			tl := func() any {
				if alTruthy(tp) {
					return xaAirOptLoopEmit(
						nth(1, ri),
						"lv_tl",
						"i64",
						"l.and",
						[]any{nth(0, ri), []any{alSym("imm-i"), 7}},
						fx,
					)
				} else {
					return nil
				}
			}()
			ct := func() any {
				if alTruthy(tp) {
					return xaAirOptLoopEmit(
						alTail(tl),
						"lv_tf",
						"b1",
						"l.eq",
						[]any{alHead(tl), []any{alSym("imm-i"), 0}},
						fx,
					)
				} else {
					return nil
				}
			}()
			su := func() any {
				if alTruthy(tp) {
					return xaAirOptLoopEmit(
						alTail(ct),
						"lv_su",
						"i64",
						"l.sar",
						[]any{nth(0, ri), []any{alSym("imm-i"), 3}},
						fx,
					)
				} else {
					return alCons(nth(0, ri), nth(1, ri))
				}
			}()
			cs0 := func() any { if alTruthy(tp) { return alCons(alHead(ct), conds) }; return conds }()
			if alEq(tag, alSym("ii8w")) {
				return []any{alHead(su), cs0, alTail(su), nil}
			} else if alEq(tag, alSym("ii8")) {
				cu := xaAirOptLoopEmit(
					alTail(su),
					"lv_s8",
					"b1",
					"l.ult",
					[]any{alHead(su), []any{alSym("imm-i"), 256}},
					fx,
				)
				return []any{alHead(su), alCons(alHead(cu), cs0), alTail(cu), nil}
			} else {
				c1 := xaAirOptLoopEmit(
					alTail(su),
					"lv_s1",
					"b1",
					"l.ge",
					[]any{alHead(su), []any{alSym("imm-i"), -2147483648}},
					fx,
				)
				c2 := xaAirOptLoopEmit(
					alTail(c1),
					"lv_s2",
					"b1",
					"l.le",
					[]any{alHead(su), []any{alSym("imm-i"), 2147483647}},
					fx,
				)
				return []any{alHead(su), alCons(alHead(c2), alCons(alHead(c1), cs0)), alTail(c2), nil}
			}
		}
	} else {
		ri := xaAirOptLvEv(inv, cx, nil, ms, nil, 0)
		if ((ri == nil) || alTruthy(nth(3, ri))) {
			return nil
		} else {
			return []any{nth(0, ri), conds, nth(1, ri), nil}
		}
	}
}

// Materialize and guard all invariant leaves `invs` once in D2: returns `(list conds ms scmap bm)` or nil.
// local
func xaAirOptLvSlpInvPrep(invs any, cx any, ms any, conds any, scmap any, bm any) any {
	if (invs == nil) {
		return []any{conds, ms, scmap, bm}
	} else if alHas(scmap, alStr(alHead(invs))) {
		return xaAirOptLvSlpInvPrep(alTail(invs), cx, ms, conds, scmap, bm)
	} else {
		r := xaAirOptLvSlpInvOne(alHead(invs), cx, ms, conds)
		if (r == nil) {
			return nil
		} else {
			k := alStr(alHead(invs))
			bm1 := func() any { if alTruthy(nth(3, r)) { return alPut(bm, alCat("nn:", k), true) }; return bm }()
			return xaAirOptLvSlpInvPrep(alTail(invs), cx, nth(2, r), nth(1, r), alPut(scmap, k, nth(0, r)), bm1)
		}
	}
}

// Broadcast each pre-materialized invariant of `invs` (looked up in `scmap`) at vector type `vty`: returns `(ms . bm)`.
// Under `ibc` (high-degree `f64` polynomials with > 6 invariants when `cm` is off), rematerializable constants go in-body.
// local
func xaAirOptLvSlpBcast(invs any, scmap any, vty any, ms any, bm any, fx any) any {
	if (invs == nil) {
		return alCons(ms, bm)
	} else if (alHas(bm, alStr(alHead(invs))) || alHas(bm, alCat("kc:", alStr(alHead(invs))))) {
		return xaAirOptLvSlpBcast(alTail(invs), scmap, vty, ms, bm, fx)
	} else {
		k := alStr(alHead(invs))
		kc := func() any { if (alHas(bm, "ibc") && alEqual(nth(1, vty), "f64")) { return xaAirOptLvKcInfo(alHead(invs), fx) }; return nil }()
		if (!(kc == nil)) {
			return xaAirOptLvSlpBcast(alTail(invs), scmap, vty, ms, alPut(bm, alCat("kc:", k), kc), fx)
		} else {
			vb := xaAirOptLoopEmit(
				ms,
				"lv_vs",
				vty,
				"v.broadcast",
				[]any{[]any{alSym("imm-type"), vty}, alGet(scmap, k)},
				fx,
			)
			return xaAirOptLvSlpBcast(
				alTail(invs),
				scmap,
				vty,
				alTail(vb),
				alPut(alPut(bm, k, alHead(vb)), alCat("bc:", nth(1, alHead(vb))), true),
				fx,
			)
		}
	}
}

// Evaluate one byte offset `idx * sc + off` at entry IV `x0`: returns `(list opnd ms flags)` or nil.
// local
func xaAirOptLvNoovOff(idx any, sc int64, off int64, cx any, x0 any, ms any, flags any) any {
	ri := xaAirOptLvEv(idx, cx, x0, ms, flags, 0)
	if (ri == nil) {
		return nil
	} else {
		fx := alVecRef(cx, 1)
		sh := func() any {
			if (sc == 8) {
				return xaAirOptLoopEmit(
					nth(1, ri),
					"lv_ns",
					"i64",
					"l.shl",
					[]any{nth(0, ri), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else if (sc == 4) {
				return xaAirOptLoopEmit(
					nth(1, ri),
					"lv_ns",
					"i64",
					"l.shl",
					[]any{nth(0, ri), []any{alSym("imm-i"), 2}},
					fx,
				)
			} else {
				return alCons(nth(0, ri), nth(1, ri))
			}
		}()
		ad := xaAirOptLoopEmit(
			alTail(sh),
			"lv_no",
			"i64",
			"l.add",
			[]any{alHead(sh), []any{alSym("imm-i"), off}},
			fx,
		)
		return []any{alHead(ad), alTail(ad), nth(2, ri)}
	}
}

// Emit one same-vector non-overlap guard `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` at `x0`: `(conds . ms)` or nil.
// local
func xaAirOptLvNoovChk(rec any, cx any, x0 any, ms any, conds any) any {
	fx := alVecRef(cx, 1)
	rd := xaAirOptLvNoovOff(nth(1, rec), nth(2, rec), nth(3, rec), cx, x0, ms, nil)
	rl := func() any { if (rd == nil) { return nil }; return xaAirOptLvNoovOff(nth(4, rec), nth(5, rec), nth(6, rec), cx, x0, nth(1, rd), nth(2, rd)) }()
	if (rl == nil) {
		return nil
	} else {
		nf := xaAirOptLvUNoflags(nth(2, rl), nth(1, rl), fx, conds)
		df := xaAirOptLoopEmit(alTail(nf), "lv_nd", "i64", "l.sub", []any{nth(0, rd), nth(0, rl)}, fx)
		wb := nth(7, rec)
		ok := func() any {
			if alTruthy(nth(8, rec)) {
				dm := xaAirOptLoopEmit(
					alTail(df),
					"lv_nm",
					"i64",
					"l.sub",
					[]any{alHead(df), []any{alSym("imm-i"), 1}},
					fx,
				)
				return xaAirOptLoopEmit(
					alTail(dm),
					"lv_nk",
					"b1",
					"l.uge",
					[]any{alHead(dm), []any{alSym("imm-i"), alWrap((wb - 1))}},
					fx,
				)
			} else {
				return xaAirOptLoopEmit(
					alTail(df),
					"lv_nk",
					"b1",
					"l.uge",
					[]any{alHead(df), []any{alSym("imm-i"), wb}},
					fx,
				)
			}
		}()
		return alCons(alCons(alHead(ok), alHead(nf)), alTail(ok))
	}
}

// SLP dispatch extras after the hoisted checks: vector disjointness / `'noov` offset guards for `pairs`, guarded
// materialization + optional `v.broadcast` (`vty` non-nil) per invariant leaf of `invs`, and NaN tests for `nn`.
func xaAirOptLvSlpPre(pairs any, invs any, nn any, cx any, vty any, x0 any, ms any, conds any, bm any) any {
	fx := alVecRef(cx, 1)
	if (pairp(pairs) && pairp(alHead(pairs)) && alEq(alHead(alHead(pairs)), alSym("noov"))) {
		nv := xaAirOptLvNoovChk(alHead(pairs), cx, x0, ms, conds)
		if (nv == nil) {
			return nil
		} else {
			return xaAirOptLvSlpPre(alTail(pairs), invs, nn, cx, vty, x0, alTail(nv), alHead(nv), bm)
		}
	} else if pairp(pairs) {
		rd := xaAirOptLvEv(alHead(alHead(pairs)), cx, nil, ms, nil, 0)
		rs := func() any { if ((rd == nil) || alTruthy(nth(3, rd))) { return nil }; return xaAirOptLvEv(alTail(alHead(pairs)), cx, nil, nth(1, rd), nil, 0) }()
		db := func() any { if ((rs == nil) || alTruthy(nth(3, rs))) { return nil }; return xaAirOptLoopEmit(nth(1, rs), "lv_db", "i64", "l.val.bits", []any{nth(0, rd)}, fx) }()
		sb := func() any { if (db == nil) { return nil }; return xaAirOptLoopEmit(alTail(db), "lv_sb", "i64", "l.val.bits", []any{nth(0, rs)}, fx) }()
		ne := func() any { if (sb == nil) { return nil }; return xaAirOptLoopEmit(alTail(sb), "lv_dj", "b1", "l.ne", []any{alHead(db), alHead(sb)}, fx) }()
		if (ne == nil) {
			return nil
		} else {
			return xaAirOptLvSlpPre(
				alTail(pairs),
				invs,
				nn,
				cx,
				vty,
				x0,
				alTail(ne),
				alCons(alHead(ne), conds),
				bm,
			)
		}
	} else {
		ip := xaAirOptLvSlpInvPrep(invs, cx, ms, conds, map[any]any{}, bm)
		if (ip == nil) {
			return nil
		} else {
			bc := func() any { if (vty == nil) { return alCons(nth(1, ip), nth(3, ip)) }; return xaAirOptLvSlpBcast(invs, nth(2, ip), vty, nth(1, ip), nth(3, ip), fx) }()
			sn := xaAirOptLvSlpNn(nn, invs, cx, alHead(bc), nth(0, ip), alTail(bc))
			return []any{nth(0, sn), nth(1, sn), nth(2, sn), nth(2, ip)}
		}
	}
}

// Sub-group vector values (sub-group index k from 0, w = the lane count of `vty`) of every lane group of the plan.
func xaAirOptLvSlpGroups(plan any, k int64, cx any, env any, bm any, lds any, vty any, ms any, acc any) any {
	r := xaAirOptLvSlpGk(
		alVecRef(plan, 2),
		k,
		cx,
		env,
		bm,
		lds,
		vty,
		[]any{alVecRef(ms, 0), alVecRef(ms, 1), map[any]any{}},
		acc,
		nil,
	)
	if (r == nil) {
		return nil
	} else if alTruthy(nth(2, r)) {
		return xaAirOptLvSlpGroups(plan, alWrap((k + 1)), cx, env, bm, lds, vty, nth(0, r), nth(1, r))
	} else {
		return xaAirOptLvSlpStores(reverse(nth(1, r)), cx, env, vty, nth(0, r))
	}
}

// Sub-group k of each lane group of `gs`: its vector value (xa-air-opt-lv-sv for 8-byte lanes, xa-air-opt-lv-sv-tree
// for sub-64-bit lanes), stored at once for an early group or queued in `acc`. Returns (list ms acc any) or nil.
func xaAirOptLvSlpGk(gs any, k int64, cx any, env any, bm any, lds any, vty any, ms any, acc any, any_2 any) any {
	w := nth(2, vty)
	ety := nth(1, vty)
	if (gs == nil) {
		return []any{ms, acc, any_2}
	} else if (alWrap((k * w)) >= alVecRef(alHead(gs), 0)) {
		return xaAirOptLvSlpGk(alTail(gs), k, cx, env, bm, lds, vty, ms, acc, any_2)
	} else {
		e := alGet(alVecRef(alHead(gs), 1), alWrap((k * w)))
		a := xaAirOptLvURes(nth(8, e), alVecRef(cx, 3), 0)
		fx := alVecRef(cx, 1)
		v := func() any {
			if (alEqual(ety, "f32") || alEqual(ety, "i32") || alEqual(ety, "i8")) {
				return xaAirOptLvSvTree(xaAirOptLvVt(a, cx, ety, lds, 0), cx, env, bm, lds, vty, ms, 0)
			} else if alEqual(xaAirOptLoopDefOp(a, fx), "l.fmsub") {
				return xaAirOptLvSvFmsub(xaAirOptLoopDefArgs(a, fx), cx, env, bm, lds, vty, ms, nil)
			} else {
				return xaAirOptLvSv(a, cx, env, bm, lds, vty, ms, 0)
			}
		}()
		if (v == nil) {
			return nil
		} else if alTruthy(alVecRef(alHead(gs), 7)) {
			return xaAirOptLvSlpGk(
				alTail(gs),
				k,
				cx,
				env,
				bm,
				lds,
				vty,
				xaAirOptLvSlpStores([]any{alCons(e, alHead(v))}, cx, env, vty, alTail(v)),
				acc,
				true,
			)
		} else {
			return xaAirOptLvSlpGk(
				alTail(gs),
				k,
				cx,
				env,
				bm,
				lds,
				vty,
				alTail(v),
				alCons(alCons(e, alHead(v)), acc),
				true,
			)
		}
	}
}

// Emits the `v.store` of each (store-entry . vector) pair at its first lane's byte offset: returns ms.
func xaAirOptLvSlpStores(evs any, cx any, env any, vty any, ms any) any {
	if (evs == nil) {
		return ms
	} else {
		e := alHead(alHead(evs))
		args := xaAirInstArgs(nth(1, e))
		bo := xaAirOptLvSvBoff(nth(2, args), nth(6, e), nth(7, e), env, alVecRef(cx, 3), ms, alVecRef(cx, 1))
		db := xaAirOptSubstOp(xaAirOptLvURes(nth(1, args), alVecRef(cx, 3), 0), env)
		v := alTail(alHead(evs))
		m1 := alTail(bo)
		m2 := func() any {
			if alEq(alHead(v), alSym("fmsub")) {
				return xaAirOptLvFmsubStores(alTail(v), db, alHead(bo), vty, 0, m1, alVecRef(cx, 1))
			} else {
				si := xaAirMkInst(
					nil,
					"v.store",
					[]any{[]any{alSym("imm-type"), vty}, db, alHead(bo), v},
					nil,
					nil,
					nil,
				)
				return []any{alCons(si, alVecRef(m1, 0)), alVecRef(m1, 1), alVecRef(m1, 2)}
			}
		}()
		return xaAirOptLvSlpStores(alTail(evs), cx, env, vty, m2)
	}
}

// Constant addend (y . c) of a trace instruction `(l.add y (i c))`, `(l.add (i c) y)` or `(l.sub y (i c))` with an
// `i64` result and |c| < 2^20, or nil.
func xaAirOptLvUAddk(ins any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	c1 := func() any { if (xaListLen(args) == 2) { return xaAirOptLoopImm(nth(1, args)) }; return nil }()
	c0 := func() any { if (xaListLen(args) == 2) { return xaAirOptLoopImm(nth(0, args)) }; return nil }()
	r := func() any {
		if (!(pairp(ds) && (alTail(ds) == nil) && alEqual(nth(1, alHead(ds)), "i64"))) {
			return nil
		} else if (alEqual(op, "l.add") && numberp(c1) && alTruthy(xaAirOptLicmVarP(nth(0, args)))) {
			return alCons(nth(0, args), c1)
		} else if (alEqual(op, "l.add") && numberp(c0) && alTruthy(xaAirOptLicmVarP(nth(1, args)))) {
			return alCons(nth(1, args), c0)
		} else if (alEqual(op, "l.sub") && numberp(c1) && alTruthy(xaAirOptLicmVarP(nth(0, args)))) {
			return alCons(nth(0, args), alWrap((0 - c1)))
		} else {
			return nil
		}
	}()
	if (pairp(r) && (alTail(r) < 1048576) && (alTail(r) > -1048576)) {
		return r
	} else {
		return nil
	}
}

// Index operand `idx` and displacement `off` of an access with scale `sc` after folding the constant addends.
func xaAirOptLvUFoldIdx(idx any, sc int64, off int64, adds any, d int64) any {
	a := func() any { if (alTruthy(xaAirOptLicmVarP(idx)) && (d < 4)) { return alGet(adds, nth(1, idx)) }; return nil }()
	if (pairp(a) &&
		(alWrap((off + alWrap((sc * alTail(a))))) < 1073741824) &&
		(alWrap((off + alWrap((sc * alTail(a))))) > -1073741824)) {
		return xaAirOptLvUFoldIdx(
			alHead(a),
			sc,
			alWrap((off + alWrap((sc * alTail(a))))),
			adds,
			alWrap((d + 1)),
		)
	} else {
		return alCons(idx, off)
	}
}

// Instructions of the reversed trace item list `items` in trace order, every `l.loadx`/`l.storex` index's constant
// addends folded into its displacement (xa-air-opt-lv-u-fold-idx).
func xaAirOptLvUItems(items any, acc any) any {
	return xaAirOptLvUFold(reverse(items), map[any]any{}, nil)
}

// Forward fold loop of xa-air-opt-lv-u-items over trace items `its` in order: returns the instruction list.
func xaAirOptLvUFold(its any, adds any, acc any) any {
	if (its == nil) {
		return reverse(acc)
	} else {
		ins := alTail(alHead(its))
		args := xaAirInstArgs(ins)
		ak := xaAirOptLvUAddk(ins)
		sc := func() any { if (xaListLen(args) >= 5) { return xaAirOptLoopImm(nth(3, args)) }; return nil }()
		off := func() any { if (xaListLen(args) >= 5) { return xaAirOptLoopImm(nth(4, args)) }; return nil }()
		mem := ((alEq(alHead(alHead(its)), alSym("ld")) || alEq(alHead(alHead(its)), alSym("st"))) &&
			numberp(sc) &&
			numberp(off))
		fo := func() any { if alTruthy(mem) { return xaAirOptLvUFoldIdx(nth(2, args), sc, off, adds, 0) }; return nil }()
		ni := func() any {
			if (alTruthy(mem) && (!(alEqual(alTail(fo), off)))) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					xaAirInstOp(ins),
					xaAirOptLvSetNth(
						xaAirOptLvSetNth(args, 2, alHead(fo), 0, nil),
						4,
						[]any{alSym("imm-i"), alTail(fo)},
						0,
						nil,
					),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		return xaAirOptLvUFold(
			alTail(its),
			func() any { if (ak == nil) { return adds }; return alPut(adds, nth(0, alHead(xaAirInstDsts(ins))), ak) }(),
			alCons(ni, acc),
		)
	}
}

// Vector-loop body block.
func xaAirOptLvUBody(vbNm any, vh any, wc any, plan any, cx any, bm any, iv any, w int64) any {
	fx := alVecRef(cx, 1)
	ms := func() any {
		if (plan == nil) {
			return nil
		} else {
			return xaAirOptLvSlpGroups(
				plan,
				0,
				cx,
				alVecRef(wc, 0),
				bm,
				alVecRef(wc, 3),
				[]any{alSym("vec"), alVecRef(plan, 0), w},
				[]any{
					xaAirOptLvSlpKeep(reverse(alVecRef(wc, 2)), map[any]any{}, nil),
					alVecRef(wc, 6),
					map[any]any{},
				},
				nil,
			)
		}
	}()
	sv := ((!(ms == nil)) &&
		(alEq(alVecRef(plan, 5), alSym("s")) || alEq(alVecRef(plan, 5), alSym("s2"))))
	in := func() any { if alTruthy(sv) { return xaAirOptLvStepIv(nth(4, vh), iv, alVecRef(plan, 1), ms, fx) }; return nil }()
	ms2 := func() any { if alTruthy(sv) { return alTail(in) }; return ms }()
	args := func() any { if alTruthy(sv) { return xaAirOptLvSetNth(nth(2, vh), alVecRef(iv, 0), alHead(in), 0, nil) }; return alVecRef(wc, 9) }()
	term := xaAirOptLoopJump([]any{alSym("blk-ref"), nth(1, vh), args})
	if (plan == nil) {
		return alCons(xaAirMkBlk(-1, vbNm, nil, xaAirListToVec(xaAirOptLvUItems(alVecRef(wc, 2), nil)), term, nil), alVecRef(wc, 6))
	} else if (ms2 == nil) {
		return nil
	} else {
		return alCons(xaAirMkBlk(
			-1,
			vbNm,
			nil,
			xaAirListToVec(xaAirOptLvUSink(reverse(alVecRef(ms2, 0)), args)),
			term,
			nil,
		), alVecRef(ms2, 1))
	}
}

// SLP body instructions `insts` (in order) with every pure integer instruction whose results only the latch jump.
func xaAirOptLvUSink(insts any, jargs any) any {
	lat := xaAirOptLvUSinkScan(
		reverse(insts),
		xaAirOptLvUSinkNames(jargs, map[any]any{}),
		map[any]any{},
		map[any]any{},
	)
	if (alLen(lat) == 0) {
		return insts
	} else {
		return append(xaAirOptLvUSinkPick(insts, lat, nil, nil), xaAirOptLvUSinkPick(insts, lat, true, nil))
	}
}

// The map `m` with the variable names among operands `as` added.
func xaAirOptLvUSinkNames(as any, m any) any {
	if (as == nil) {
		return m
	} else if alTruthy(xaAirOptLicmVarP(alHead(as))) {
		return xaAirOptLvUSinkNames(alTail(as), alPut(m, nth(1, alHead(as)), true))
	} else {
		return xaAirOptLvUSinkNames(alTail(as), m)
	}
}

// Backward scan of xa-air-opt-lv-u-sink over the reversed instructions `rv`: `luse` holds the names the latch jump or
// a latch-only instruction reads, `nuse` the names any other instruction reads.
func xaAirOptLvUSinkScan(rv any, luse any, nuse any, lat any) any {
	if (rv == nil) {
		return lat
	} else {
		ins := alHead(rv)
		ds := xaAirInstDsts(ins)
		nm := func() any { if pairp(ds) { return nth(0, alHead(ds)) }; return nil }()
		ok := alAnd(
			stringp(nm),
			func() any {
				return alAnd(
					(alTail(ds) == nil),
					func() any {
						return alAnd(
							alHas(luse, nm),
							func() any {
								return alAnd(
									(!(alHas(nuse, nm))),
									func() any {
										return xaAirOptLvUSinkOpP(xaAirOptLicmOpstr(xaAirInstOp(ins)))
									},
								)
							},
						)
					},
				)
			},
		)
		if alTruthy(ok) {
			return xaAirOptLvUSinkScan(
				alTail(rv),
				xaAirOptLvUSinkNames(xaAirInstArgs(ins), luse),
				nuse,
				alPut(lat, nm, true),
			)
		} else {
			return xaAirOptLvUSinkScan(alTail(rv), luse, xaAirOptLvUSinkNames(xaAirInstArgs(ins), nuse), lat)
		}
	}
}

// True for the pure, trap-free integer ops an SLP body may move toward its latch.
func xaAirOptLvUSinkOpP(op any) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.val.bits"))
}

// Instructions of `insts` in order whose first destination is (`moved` true) or is not (`moved` nil) in `lat`.
func xaAirOptLvUSinkPick(insts any, lat any, moved any, acc any) any {
	if (insts == nil) {
		return reverse(acc)
	} else {
		ds := xaAirInstDsts(alHead(insts))
		inP := (pairp(ds) && alHas(lat, nth(0, alHead(ds))))
		return xaAirOptLvUSinkPick(
			alTail(insts),
			lat,
			moved,
			func() any { if alEq(func() any { if alTruthy(inP) { return true }; return nil }(), moved) { return alCons(alHead(insts), acc) }; return acc }(),
		)
	}
}

// First dispatch stage of a trace or SLP rewrite.
func xaAirOptLvUD1(iv any, dk any, cx any, fx any, m int64) any {
	b0 := xaAirOptLoopB0(iv, dk, xaAirOptLoopMs(alVecRef(dk, 3)), fx)
	rl := xaAirOptLvEv(alVecRef(iv, 4), cx, nil, alTail(b0), nil, 0)
	xl := func() any {
		if ((rl == nil) || alTruthy(nth(3, rl))) {
			return nil
		} else {
			return xaAirOptLoopEmit2(
				nth(1, rl),
				"lv_xl",
				"i64",
				"lv_xo",
				"b1",
				"l.sub.ovf",
				[]any{nth(0, rl), []any{alSym("imm-i"), alVecRef(iv, 12)}},
				fx,
			)
		}
	}()
	xm := func() any {
		if (xl == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit2(
				nth(2, xl),
				"lv_xm",
				"i64",
				"lv_xo",
				"b1",
				"l.sub.ovf",
				[]any{nth(0, xl), []any{alSym("imm-i"), alWrap((alWrap((m - 1)) * alVecRef(iv, 12)))}},
				fx,
			)
		}
	}()
	if (xm == nil) {
		return nil
	} else {
		nf := xaAirOptLvUNoflags([]any{nth(1, xl), nth(1, xm)}, nth(2, xm), fx, nil)
		c1 := xaAirOptLoopEmit(alTail(nf), "lv_x1", "b1", "l.le", []any{alHead(b0), nth(0, xm)}, fx)
		a1 := xaAirOptLoopAll([]any{alHead(alHead(nf)), alHead(c1)}, alTail(c1), fx)
		return []any{alHead(b0), nth(0, xl), alHead(a1), alTail(a1), nth(0, xm)}
	}
}

// Adds (name . entry-operand) for the vector operand of trace access `ins` to `acc` (deduplicated) when it resolves.
func xaAirOptLvURoute(ins any, cx any, hps any, dps any, acc any) any {
	fx := alVecRef(cx, 1)
	v := xaAirOptLvURes(nth(1, xaAirInstArgs(ins)), alVecRef(cx, 3), 0)
	nm := func() any { if alTruthy(xaAirOptLicmVarP(v)) { return nth(1, v) }; return "" }()
	site := func() any { if alTruthy(xaAirOptLicmVarP(v)) { return xaAirOptLicmSite(nm, alVecRef(fx, 2), alVecRef(fx, 0)) }; return nil }()
	j := xaAirOptLoopParamIdx(hps, nm, 0)
	op := func() any {
		if ((site == nil) ||
			alHas(acc, nm) ||
			(!(alEqual(xaAirOptLicmTypeOf(nm, alVecRef(fx, 2)), "val")))) {
			return nil
		} else if (!(alHas(alVecRef(alVecRef(cx, 0), 1), nth(0, site)))) {
			return v
		} else if ((j >= 0) && alHas(alVecRef(cx, 6), nm)) {
			return nth(j, dps)
		} else {
			return nil
		}
	}()
	if (op == nil) {
		return acc
	} else {
		return alPut(acc, nm, op)
	}
}

// Map name -> entry operand of the outside or hot-invariant `val` vectors the trace's loads (keys `ks` of `lds`) and
// stores (`sts`) address (for xa-air-opt-lv-u-rsel).
func xaAirOptLvURoutes(ks any, lds any, sts any, cx any, hps any, dps any, acc any) any {
	if pairp(ks) {
		return xaAirOptLvURoutes(
			alTail(ks),
			lds,
			sts,
			cx,
			hps,
			dps,
			xaAirOptLvURoute(alTail(alGet(lds, alHead(ks))), cx, hps, dps, acc),
		)
	} else if pairp(sts) {
		return xaAirOptLvURoutes(
			nil,
			lds,
			alTail(sts),
			cx,
			hps,
			dps,
			xaAirOptLvURoute(alTail(alHead(sts)), cx, hps, dps, acc),
		)
	} else {
		return acc
	}
}

// Rebinds every routed vector (names `ns` of map `rm`) in the dispatch block as `(l.select c v v)`.
func xaAirOptLvURsel(ns any, rm any, c any, hps any, ms any, fx any, env any, args any) any {
	if (ns == nil) {
		return []any{env, args, ms}
	} else {
		e := xaAirOptLoopEmit(
			ms,
			"lv_rb",
			"val",
			"l.select",
			[]any{c, alGet(rm, alHead(ns)), alGet(rm, alHead(ns))},
			fx,
		)
		j := xaAirOptLoopParamIdx(hps, alHead(ns), 0)
		return xaAirOptLvURsel(
			alTail(ns),
			rm,
			c,
			hps,
			alTail(e),
			fx,
			func() any { if (j >= 0) { return env }; return alPut(env, alHead(ns), alHead(e)) }(),
			func() any { if (j >= 0) { return xaAirOptLvSetNth(args, j, alHead(e), 0, nil) }; return args }(),
		)
	}
}

// Environment `env` extended with the entries `ks` of map `m`.
func xaAirOptLvUEnvPlus(ks any, m any, env any) any {
	if (ks == nil) {
		return env
	} else {
		return xaAirOptLvUEnvPlus(alTail(ks), m, alPut(env, alHead(ks), alGet(m, alHead(ks))))
	}
}

// Shared dispatch prefix of a trace or SLP rewrite: stage D1 (xa-air-opt-lv-u-d1, at least `m` vector iterations) and
// the trace checks hoisted into D2 over IV bits [X0, XL + span]. Returns (list d1 hb), hb = (conds . ms), or nil.
func xaAirOptLvUPfx(fx any, iv any, dk any, cx any, wa any, slpP any, m int64) any {
	d1 := xaAirOptLvUD1(iv, dk, cx, fx, m)
	ms1 := func() any { if (d1 == nil) { return nil }; return nth(3, d1) }()
	xs := func() any {
		if (d1 == nil) {
			return nil
		} else if (alVecRef(iv, 13) == 0) {
			return alCons(nth(1, d1), []any{nil, alVecRef(ms1, 1), alVecRef(ms1, 2)})
		} else {
			return xaAirOptLoopEmit(
				[]any{nil, alVecRef(ms1, 1), alVecRef(ms1, 2)},
				"lv_xs",
				"i64",
				"l.add",
				[]any{nth(1, d1), []any{alSym("imm-i"), alVecRef(iv, 13)}},
				fx,
			)
		}
	}()
	hb := func() any { if (xs == nil) { return nil }; return xaAirOptLvUHoist(alVecRef(wa, 5), cx, nth(0, d1), alHead(xs), alTail(xs), alVecRef(wa, 3), slpP) }()
	if (hb == nil) {
		return nil
	} else {
		return []any{d1, hb}
	}
}

// D2 tail shared by the single- and dual-width builds over the D2 conditions `conds` and state `ms`.
func xaAirOptLvUD2(fx any, lp any, dk any, cx any, wa any, conds any, ms any, c1 any) any {
	a2 := func() any { if (conds == nil) { return nil }; return xaAirOptLoopAll(conds, ms, fx) }()
	ms2a := func() any { if (a2 == nil) { return ms }; return alTail(a2) }()
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
	rm := xaAirOptLvURoutes(
		mapKeys(alVecRef(wa, 3)),
		alVecRef(wa, 3),
		alVecRef(wa, 4),
		cx,
		hps,
		dps,
		map[any]any{},
	)
	return []any{
		a2,
		xaAirOptLvURsel(
			mapKeys(rm),
			rm,
			func() any { if (a2 == nil) { return c1 }; return alHead(a2) }(),
			hps,
			ms2a,
			fx,
			map[any]any{},
			dps,
		),
		dps,
	}
}

// Builds and assembles a trace or SLP rewrite.
func xaAirOptLvUBuild(fn any, fx any, lp any, iv any, dk any, cx any, plan any, wa any, cm any) any {
	w128 := func() any { if (plan == nil) { return 2 }; return xaAirOptLvVf(alVecRef(plan, 0)) }()
	pf := xaAirOptLvUPfx(
		fx,
		iv,
		dk,
		cx,
		wa,
		(!(plan == nil)),
		func() any {
			if (plan == nil) {
				return 3
			} else if (w128 >= 16) {
				return 1
			} else {
				return 2
			}
		}(),
	)
	d1 := alHead(pf)
	hb := nth(1, pf)
	vty := func() any { if (plan == nil) { return nil }; return []any{alSym("vec"), alVecRef(plan, 0), w128} }()
	sp := func() any {
		if (pf == nil) {
			return nil
		} else if (plan == nil) {
			return []any{alHead(hb), alTail(hb), map[any]any{}}
		} else {
			return xaAirOptLvSlpPre(
				alVecRef(plan, 3),
				alVecRef(plan, 4),
				func() any { if alTruthy(cm) { return alVecRef(plan, 6) }; return nil }(),
				cx,
				vty,
				nth(0, d1),
				alTail(hb),
				alHead(hb),
				func() any {
					if alTruthy(cm) {
						return alPut(map[any]any{}, "cm", true)
					} else if (alEqual(alVecRef(plan, 0), "f64") && (xaListLen(alVecRef(plan, 4)) > 6)) {
						return alPut(map[any]any{}, "ibc", true)
					} else {
						return map[any]any{}
					}
				}(),
			)
		}
	}()
	if (sp == nil) {
		return nil
	} else {
		tk0 := alVecRef(nth(1, sp), 1)
		d2Nm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_lve", 0, alVecRef(fx, 1), tk0)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), alPut(tk0, d2Nm, true))
		d2 := xaAirOptLvUD2(fx, lp, dk, cx, wa, nth(0, sp), nth(1, sp), nth(2, d1))
		a2 := nth(0, d2)
		rsel := nth(1, d2)
		dps := nth(2, d2)
		ms2 := nth(2, rsel)
		hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
		vh := xaAirOptLvMkVhdr(
			lp,
			iv,
			fx,
			nth(1, d1),
			nil,
			vbNm,
			nil,
			alPut(alPut(alVecRef(ms2, 1), d2Nm, true), vbNm, true),
		)
		env0 := xaAirOptLvUEnvPlus(
			mapKeys(nth(0, rsel)),
			nth(0, rsel),
			xaAirOptLoopAmFrom(hps, nth(2, vh), map[any]any{}),
		)
		wc := xaAirOptLvURun(lp, iv, fx, env0, nth(5, vh))
		vbr := func() any { if (wc == nil) { return nil }; return xaAirOptLvUBody(vbNm, vh, wc, plan, cx, nth(2, sp), iv, w128) }()
		vb0 := func() any { if (vbr == nil) { return nil }; return alHead(vbr) }()
		vb := func() any {
			if ((vb0 == nil) ||
				(plan == nil) ||
				alTruthy(xaAirOptLvPressOkP(vb0, vh, nth(2, sp), fx, cm, pairp(alTail(alVecRef(plan, 2)))))) {
				return vb0
			} else {
				return nil
			}
		}()
		if (vb == nil) {
			return nil
		} else {
			href := []any{alSym("blk-ref"), alVecRef(lp, 5), dps}
			vref := []any{alSym("blk-ref"), nth(1, vh), nth(1, rsel)}
			wf := alAnd((!(a2 == nil)), func() any { return xaAirOptLvUHasWP(alVecRef(wa, 5)) })
			b1 := xaAirOptLoopDispBlk(
				dk,
				nth(3, d1),
				xaAirMkTerm("br", []any{nth(2, d1), []any{alSym("blk-ref"), d2Nm, nil}, href}, nil, nil),
			)
			b2 := xaAirMkBlk(
				-1,
				d2Nm,
				nil,
				xaAirListToVec(reverse(alVecRef(ms2, 0))),
				func() any { if (a2 == nil) { return xaAirOptLoopJump(vref) }; return xaAirMkTerm("br", []any{alHead(a2), vref, href}, nil, nil) }(),
				func() any { if alTruthy(wf) { return []any{"lv-wdisp"} }; return nil }(),
			)
			vhb := func() any { if alTruthy(wf) { return xaAirOptLvMarkWfh(nth(0, vh)) }; return nth(0, vh) }()
			return alCons(xaAirOptLoopAssemble(fn, fx, lp, map[any]any{}, []any{b1, b2, vhb, vb}, alVecRef(dk, 0)), nth(1, vh))
		}
	}
}

// NaN tests of a dual-width SLP dispatch: an ordered self-comparison per plain scalar of `nn` that is an invariant
// leaf of `invs`, marked "nn:" in `bm` for xa-air-opt-lv-sv-comm-p (skipping keys already marked).
func xaAirOptLvSlpNn(nn any, invs any, cx any, ms any, conds any, bm any) any {
	if (nn == nil) {
		return []any{conds, ms, bm}
	} else {
		key := alStr(alHead(nn))
		ri := func() any { if ((!(alHas(bm, alCat("nn:", key)))) && alTruthy(xaAirOptLvMemOpP(alHead(nn), invs))) { return xaAirOptLvEv(alHead(nn), cx, nil, ms, nil, 0) }; return nil }()
		ce := func() any {
			if ((ri == nil) || alTruthy(nth(3, ri))) {
				return nil
			} else {
				return xaAirOptLoopEmit(
					nth(1, ri),
					"lv_nn",
					"b1",
					"l.fcmp",
					[]any{[]any{alSym("imm-sym"), "oeq"}, nth(0, ri), nth(0, ri)},
					alVecRef(cx, 1),
				)
			}
		}()
		if (ce == nil) {
			return xaAirOptLvSlpNn(alTail(nn), invs, cx, ms, conds, bm)
		} else {
			return xaAirOptLvSlpNn(
				alTail(nn),
				invs,
				cx,
				alTail(ce),
				alCons(alHead(ce), conds),
				alPut(bm, alCat("nn:", key), true),
			)
		}
	}
}

// One arm of a dual-width SLP rewrite at `w` lanes per vector.
func xaAirOptLvUArm(fx any, lp any, iv any, cx any, plan any, w int64, lim any, preNm any, vbNm any, vzNm any, bm0 any, scmap any, rsel any, memo any, taken any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	vh := xaAirOptLvMkVhdr(lp, iv, fx, lim, nil, vbNm, nil, taken)
	bc := xaAirOptLvSlpBcast(
		alVecRef(plan, 4),
		scmap,
		[]any{alSym("vec"), alVecRef(plan, 0), w},
		[]any{nil, nth(5, vh), memo},
		bm0,
		fx,
	)
	bm := alTail(bc)
	env0 := xaAirOptLvUEnvPlus(
		mapKeys(nth(0, rsel)),
		nth(0, rsel),
		xaAirOptLoopAmFrom(hps, nth(2, vh), map[any]any{}),
	)
	wc := xaAirOptLvURun(lp, iv, fx, env0, alVecRef(alHead(bc), 1))
	vbr := func() any { if (wc == nil) { return nil }; return xaAirOptLvUBody(vbNm, vh, wc, plan, cx, bm, iv, w) }()
	wideP := (w > xaAirOptLvVf(alVecRef(plan, 0)))
	if ((vbr == nil) ||
		(!(alTruthy(xaAirOptLvPressOkP(
			alHead(vbr),
			vh,
			bm,
			fx,
			alOr(wideP, func() any { return alHas(bm, "cm") }),
			pairp(alTail(alVecRef(plan, 2))),
		))))) {
		return nil
	} else {
		return []any{
			func() any { if (vzNm == nil) { return nth(0, vh) }; return xaAirOptLvAvx2Hexit(nth(0, vh), vzNm) }(),
			xaAirMkBlk(
				-1,
				preNm,
				nil,
				xaAirListToVec(reverse(alVecRef(alHead(bc), 0))),
				xaAirOptLoopJump([]any{alSym("blk-ref"), nth(1, vh), nth(1, rsel)}),
				nil,
			),
			alHead(vbr),
			nth(1, vh),
			alTail(vbr),
			nth(2, vh),
		}
	}
}

// Fresh block names #(d2 sel p4 p2 vb4 vb2 vz taken) of a dual-width rewrite of loop `lp`, `taken` extended with all.
func xaAirOptLvUDualNames(lp any, fx any, taken any) any {
	h := alVecRef(lp, 5)
	bi := alVecRef(fx, 1)
	n0 := xaAirOptLoopFreshBlk(h, "_lve", 0, bi, taken)
	t0 := alPut(taken, n0, true)
	n1 := xaAirOptLoopFreshBlk(h, "_lvx", 0, bi, t0)
	t1 := alPut(t0, n1, true)
	n2 := xaAirOptLoopFreshBlk(h, "_vp", 0, bi, t1)
	t2 := alPut(t1, n2, true)
	n3 := xaAirOptLoopFreshBlk(h, "_vp", 0, bi, t2)
	t3 := alPut(t2, n3, true)
	n4 := xaAirOptLoopFreshBlk(h, "_vb", 0, bi, t3)
	t4 := alPut(t3, n4, true)
	n5 := xaAirOptLoopFreshBlk(h, "_vb", 0, bi, t4)
	t5 := alPut(t4, n5, true)
	n6 := xaAirOptLoopFreshBlk(h, "_vz", 0, bi, t5)
	return []any{n0, n1, n2, n3, n4, n5, n6, alPut(t5, n6, true)}
}

// Dual-width SLP rewrite of `plan` (128-bit, `w128` lanes) and `plan4` (256-bit, `2 * w128` lanes).
func xaAirOptLvUDual(fn any, fx any, lp any, iv any, dk any, cx any, plan any, plan4 any, wa any, cm any) any {
	w128 := xaAirOptLvVf(alVecRef(plan, 0))
	pf := xaAirOptLvUPfx(fx, iv, dk, cx, wa, true, 2)
	d1 := alHead(pf)
	hb := nth(1, pf)
	sp := func() any {
		if (pf == nil) {
			return nil
		} else {
			return xaAirOptLvSlpPre(
				alVecRef(plan, 3),
				alVecRef(plan, 4),
				func() any { if alTruthy(cm) { return alVecRef(plan, 6) }; return nil }(),
				cx,
				nil,
				nth(0, d1),
				alTail(hb),
				alHead(hb),
				func() any {
					if alTruthy(cm) {
						return alPut(map[any]any{}, "cm", true)
					} else if (alEqual(alVecRef(plan, 0), "f64") && (xaListLen(alVecRef(plan, 4)) > 6)) {
						return alPut(map[any]any{}, "ibc", true)
					} else {
						return map[any]any{}
					}
				}(),
			)
		}
	}()
	if (sp == nil) {
		return nil
	} else {
		d2 := xaAirOptLvUD2(fx, lp, dk, cx, wa, nth(0, sp), nth(1, sp), nth(2, d1))
		rsel := nth(1, d2)
		ms2 := nth(2, rsel)
		nm := xaAirOptLvUDualNames(lp, fx, alVecRef(ms2, 1))
		arm2 := xaAirOptLvUArm(
			fx,
			lp,
			iv,
			cx,
			plan,
			w128,
			nth(1, d1),
			alVecRef(nm, 3),
			alVecRef(nm, 5),
			nil,
			nth(2, sp),
			nth(3, sp),
			rsel,
			alVecRef(ms2, 2),
			alVecRef(nm, 7),
		)
		lim4 := func() any { if (alEq(alVecRef(plan, 5), alSym("s")) || alEq(alVecRef(plan4, 5), alSym("s2"))) { return nth(4, d1) }; return nth(1, d1) }()
		arm4 := func() any {
			if (arm2 == nil) {
				return nil
			} else {
				return xaAirOptLvUArm(
					fx,
					lp,
					iv,
					cx,
					plan4,
					alWrap((2 * w128)),
					lim4,
					alVecRef(nm, 2),
					alVecRef(nm, 4),
					alVecRef(nm, 6),
					nth(2, sp),
					nth(3, sp),
					rsel,
					alVecRef(ms2, 2),
					nth(4, arm2),
				)
			}
		}()
		if (arm4 == nil) {
			return nil
		} else {
			return xaAirOptLvUDualAsm(fn, fx, lp, dk, wa, d1, d2, nm, arm2, arm4)
		}
	}
}

// Blocks of a dual-width rewrite.
func xaAirOptLvUDualAsm(fn any, fx any, lp any, dk any, wa any, d1 any, d2 any, nm any, arm2 any, arm4 any) any {
	a2 := nth(0, d2)
	ms2 := nth(2, nth(1, d2))
	href := []any{alSym("blk-ref"), alVecRef(lp, 5), nth(2, d2)}
	sref := []any{alSym("blk-ref"), alVecRef(nm, 1), nil}
	wf := alAnd((!(a2 == nil)), func() any { return xaAirOptLvUHasWP(alVecRef(wa, 5)) })
	sel := xaAirOptLvAvx2Sel(alVecRef(nm, 1), alVecRef(nm, 2), alVecRef(nm, 3), nth(4, arm4), fx)
	b1 := xaAirOptLoopDispBlk(
		dk,
		nth(3, d1),
		xaAirMkTerm(
			"br",
			[]any{nth(2, d1), []any{alSym("blk-ref"), alVecRef(nm, 0), nil}, href},
			nil,
			nil,
		),
	)
	b2 := xaAirMkBlk(
		-1,
		alVecRef(nm, 0),
		nil,
		xaAirListToVec(reverse(alVecRef(ms2, 0))),
		func() any { if (a2 == nil) { return xaAirOptLoopJump(sref) }; return xaAirMkTerm("br", []any{alHead(a2), sref, href}, nil, nil) }(),
		func() any { if alTruthy(wf) { return []any{"lv-wdisp"} }; return nil }(),
	)
	vz := xaAirOptLvAvx2Vz(alVecRef(nm, 6), alVecRef(lp, 5), nth(5, arm4))
	h4 := func() any { if alTruthy(wf) { return xaAirOptLvMarkWfh(nth(0, arm4)) }; return nth(0, arm4) }()
	h2 := func() any { if alTruthy(wf) { return xaAirOptLvMarkWfh(nth(0, arm2)) }; return nth(0, arm2) }()
	return alCons(xaAirOptLvAvx2Eff(
		xaAirOptLoopAssemble(
			fn,
			fx,
			lp,
			map[any]any{},
			[]any{b1, b2, alHead(sel), nth(1, arm4), h4, nth(2, arm4), vz, nth(1, arm2), h2, nth(2, arm2)},
			alVecRef(dk, 0),
		),
	), []any{nth(3, arm2), nth(3, arm4)})
}

// Vector header block `b` with the `lv-wfh` mark added (the fast header ACR revocation must find unreachable).
func xaAirOptLvMarkWfh(b any) any {
	return xaAirMkBlk(
		xaAirBlkId(b),
		xaAirBlkName(b),
		xaAirBlkParams(b),
		xaAirBlkInsts(b),
		xaAirBlkTerm(b),
		alCons("lv-wfh", xaAirBlkAttrs(b)),
	)
}

// True when the check records `chks` hold a writability probe ('w): the dispatch then proves ownership once for the
// whole vector loop, so ACR revocation (xa-air-opt-loop-unforce-fn) must be able to route it to the checked loop.
func xaAirOptLvUHasWP(chks any) any {
	if (chks == nil) {
		return nil
	} else if alEq(alHead(alHead(chks)), alSym("w")) {
		return true
	} else {
		return xaAirOptLvUHasWP(alTail(chks))
	}
}

// SLP rewrite of `plan`.
func xaAirOptLvUSlp(fn any, fx any, lp any, iv any, dk any, cx any, plan any, wa any, plan4 any) any {
	d0 := func() any { if (plan4 == nil) { return nil }; return xaAirOptLvUDual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, true) }()
	d := func() any { if ((!(d0 == nil)) || (plan4 == nil)) { return d0 }; return xaAirOptLvUDual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, nil) }()
	if (!(d == nil)) {
		return d
	} else {
		r := xaAirOptLvUBuild(fn, fx, lp, iv, dk, cx, plan, wa, true)
		if (r == nil) {
			return xaAirOptLvUBuild(fn, fx, lp, iv, dk, cx, plan, wa, nil)
		} else {
			return r
		}
	}
}

// The plan of a two-latch trace when it also runs 256-bit vectors (every lane group a multiple of 2*vf lanes and
// every value-tree op supported at 256-bit width by xa-air-opt-lv-w4-ety-p), else nil.
func xaAirOptLvW4Plan(plan any) any {
	if ((!(plan == nil)) &&
		alTruthy(xaAirOptLvW4EtyP(alVecRef(plan, 0), alVecRef(plan, 2))) &&
		alTruthy(xaAirOptLvW4GsP(alVecRef(plan, 2), alWrap((2 * xaAirOptLvVf(alVecRef(plan, 0))))))) {
		return plan
	} else {
		return nil
	}
}

// True when lane groups `gs` of element type `ety` have a register-resident 256-bit form for every value-tree op: any
// `f64` tree, `i64` add/xor/or, `f32` add/mul/fma, or `i32`/`i8` xor/or (copies and fills always qualify).
func xaAirOptLvW4EtyP(ety any, gs any) any {
	if alEqual(ety, "f64") {
		return true
	} else if alEqual(ety, "i64") {
		return xaAirOptLvW4OpsP(xaAirOptLvMsTrees(gs, nil), []any{"v.add", "v.xor", "v.or"})
	} else if alEqual(ety, "f32") {
		return xaAirOptLvW4OpsP(xaAirOptLvMsTrees(gs, nil), []any{"v.add", "v.mul", "v.fma"})
	} else if (alEqual(ety, "i32") || alEqual(ety, "i8")) {
		return xaAirOptLvW4OpsP(xaAirOptLvMsTrees(gs, nil), []any{"v.xor", "v.or"})
	} else {
		return nil
	}
}

// True when every op node of the value trees in worklist `wl` is in `allow` (no unary node).
func xaAirOptLvW4OpsP(wl any, allow any) any {
	if (wl == nil) {
		return true
	} else if (alHead(wl) == nil) {
		return xaAirOptLvW4OpsP(alTail(wl), allow)
	} else if alEq(alHead(alHead(wl)), alSym("o")) {
		return alAnd(
			xaAirOptLicmStrInP(nth(1, alHead(wl)), allow),
			func() any {
				return xaAirOptLvW4OpsP(alCons(nth(2, alHead(wl)), alCons(nth(3, alHead(wl)), alTail(wl))), allow)
			},
		)
	} else if alEq(alHead(alHead(wl)), alSym("f")) {
		return alAnd(
			xaAirOptLicmStrInP(nth(1, alHead(wl)), allow),
			func() any {
				return xaAirOptLvW4OpsP(append(alTail(alTail(alHead(wl))), alTail(wl)), allow)
			},
		)
	} else if alEq(alHead(alHead(wl)), alSym("u")) {
		return nil
	} else {
		return xaAirOptLvW4OpsP(alTail(wl), allow)
	}
}

// True when every lane group of `gs` holds a multiple of `w256` lanes.
func xaAirOptLvW4GsP(gs any, w256 int64) any {
	if (gs == nil) {
		return true
	} else if ((w256 > 0) && (alMod(alVecRef(alHead(gs), 0), w256) == 0)) {
		return xaAirOptLvW4GsP(alTail(gs), w256)
	} else {
		return nil
	}
}

// True when the vector body `vb` under the vector header `vh` fits the register budget (xa-air-opt-lv-press).
func xaAirOptLvPressOkP(vb any, vh any, bm any, fx any, strict any, multi any) any {
	p := xaAirOptLvPress(vb, vh, bm, fx)
	return (((!(alTruthy(strict) || alTruthy(multi))) || (alHead(p) <= 14)) &&
		((!alTruthy(multi)) || (alTail(p) <= 11)))
}

// Peak register demand (xmm . gpr) of the vector body `vb` under the vector header `vh`, after the repeated pure.
func xaAirOptLvPress(vb any, vh any, bm any, fx any) any {
	hi := xaAirBlkInsts(nth(0, vh))
	hg := xaAirOptLvPressGvn(hi, 0, alLen(hi), map[any]any{}, map[any]any{}, nil)
	bi := xaAirBlkInsts(vb)
	g := xaAirOptLvPressGvn(bi, 0, alLen(bi), nth(1, hg), nth(2, hg), nil)
	insts := xaAirListToVec(reverse(nth(0, g)))
	n := alLen(insts)
	bt := xaAirOptLvPressDefs(insts, 0, n, map[any]any{})
	pt := xaAirOptLvPressDs(xaAirBlkParams(nth(0, vh)), map[any]any{})
	ta := xaAirTermArgs(xaAirBlkTerm(vb))
	ja := func() any { if alTruthy(xaAirOptLoopRefP(alHead(ta))) { return xaAirOptSubstOps(nth(2, alHead(ta)), nth(1, g), nil) }; return nil }()
	s0 := xaAirOptLvPressUse(
		ja,
		bt,
		pt,
		bm,
		fx,
		[]any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, 0, 0},
	)
	s := xaAirOptLvPressScan(insts, n, bt, pt, bm, fx, s0)
	return alCons(alWrap((alVecRef(s, 4) + alLen(alVecRef(s, 2)))), alWrap((alWrap((alVecRef(s, 5) + alLen(alVecRef(s, 3)))) + 1)))
}

// Instructions of insts[i..n) (renamed through `cn`) without the repeats of a pure single-result computation (same.
func xaAirOptLvPressGvn(insts any, i int64, n int64, cn any, seen any, acc any) any {
	if (i >= n) {
		return []any{acc, cn, seen}
	} else {
		si := xaAirOptSubstInst(alVecRef(insts, i), cn)
		ds := xaAirInstDsts(si)
		op := xaAirOptLicmOpstr(xaAirInstOp(si))
		key := func() any { if (pairp(ds) && (alTail(ds) == nil) && alEq(xaAirOptLicmOpClass(op), alSym("pure"))) { return alStr([]any{op, xaAirInstArgs(si), xaAirInstAttrs(si)}) }; return nil }()
		old := func() any { if (key == nil) { return nil }; return alGet(seen, key) }()
		if (!(old == nil)) {
			return xaAirOptLvPressGvn(insts, alWrap((i + 1)), n, alPut(cn, nth(0, alHead(ds)), old), seen, acc)
		} else if (key == nil) {
			return xaAirOptLvPressGvn(insts, alWrap((i + 1)), n, cn, seen, alCons(si, acc))
		} else {
			return xaAirOptLvPressGvn(
				insts,
				alWrap((i + 1)),
				n,
				cn,
				alPut(seen, key, []any{alSym("var"), nth(0, alHead(ds))}),
				alCons(si, acc),
			)
		}
	}
}

// Backward pressure scan over insts[0..i) from state #(lx lg ox og px.
func xaAirOptLvPressScan(insts any, i int64, bt any, pt any, bm any, fx any, s any) any {
	if (i <= 0) {
		return s
	} else {
		ins := alVecRef(insts, alWrap((i - 1)))
		ds := xaAirOptLvPressDnames(xaAirInstDsts(ins), nil)
		if (pairp(ds) && (!(alTruthy(xaAirOptLvPressLiveP(ds, s))))) {
			return xaAirOptLvPressScan(insts, alWrap((i - 1)), bt, pt, bm, fx, s)
		} else {
			s1 := xaAirOptLvPressUse(ds, bt, pt, bm, fx, s)
			nx := alLen(alVecRef(s1, 0))
			ng := alLen(alVecRef(s1, 1))
			s2 := xaAirOptLvPressKill(
				ds,
				[]any{
					alVecRef(s1, 0),
					alVecRef(s1, 1),
					alVecRef(s1, 2),
					alVecRef(s1, 3),
					func() any { if (nx > alVecRef(s1, 4)) { return nx }; return alVecRef(s1, 4) }(),
					func() any { if (ng > alVecRef(s1, 5)) { return ng }; return alVecRef(s1, 5) }(),
				},
			)
			return xaAirOptLvPressScan(
				insts,
				alWrap((i - 1)),
				bt,
				pt,
				bm,
				fx,
				xaAirOptLvPressUse(xaAirInstArgs(ins), bt, pt, bm, fx, s2),
			)
		}
	}
}

// True when a destination operand of `ds` is live in the body sets of scan state `s`.
func xaAirOptLvPressLiveP(ds any, s any) any {
	if (ds == nil) {
		return nil
	} else if (alHas(alVecRef(s, 0), nth(1, alHead(ds))) || alHas(alVecRef(s, 1), nth(1, alHead(ds)))) {
		return true
	} else {
		return xaAirOptLvPressLiveP(alTail(ds), s)
	}
}

// Scan state `s` after the operands `as` are read: body values (typed in `bt`) join the live sets lx (XMM) / lg
// (GPR), values from outside the body the whole-loop sets ox / og (classes from xa-air-opt-lv-press-of).
func xaAirOptLvPressUse(as any, bt any, pt any, bm any, fx any, s any) any {
	if (as == nil) {
		return s
	} else if (!alTruthy(xaAirOptLicmVarP(alHead(as)))) {
		return xaAirOptLvPressUse(alTail(as), bt, pt, bm, fx, s)
	} else {
		nm := nth(1, alHead(as))
		c := xaAirOptLvPressOf(nm, bt, pt, bm, fx)
		j := func() any {
			if alEq(c, alSym("x")) {
				if alHas(bt, nm) {
					return 0
				} else {
					return 2
				}
			} else if alHas(bt, nm) {
				return 1
			} else {
				return 3
			}
		}()
		return xaAirOptLvPressUse(
			alTail(as),
			bt,
			pt,
			bm,
			fx,
			xaAirOptLvPsSet(s, j, alPut(alVecRef(s, j), nm, true)),
		)
	}
}

// Scan state `s` with the destination operands `ds` removed from the live body sets.
func xaAirOptLvPressKill(ds any, s any) any {
	if (ds == nil) {
		return s
	} else {
		nm := nth(1, alHead(ds))
		return xaAirOptLvPressKill(
			alTail(ds),
			[]any{
				func() any { if alHas(alVecRef(s, 0), nm) { return alDel(alVecRef(s, 0), nm) }; return alVecRef(s, 0) }(),
				func() any { if alHas(alVecRef(s, 1), nm) { return alDel(alVecRef(s, 1), nm) }; return alVecRef(s, 1) }(),
				alVecRef(s, 2),
				alVecRef(s, 3),
				alVecRef(s, 4),
				alVecRef(s, 5),
			},
		)
	}
}

// Pressure scan state `s` with field j (0..5) replaced by `v`.
func xaAirOptLvPsSet(s any, j int64, v any) any {
	return []any{
		func() any { if (j == 0) { return v }; return alVecRef(s, 0) }(),
		func() any { if (j == 1) { return v }; return alVecRef(s, 1) }(),
		func() any { if (j == 2) { return v }; return alVecRef(s, 2) }(),
		func() any { if (j == 3) { return v }; return alVecRef(s, 3) }(),
		func() any { if (j == 4) { return v }; return alVecRef(s, 4) }(),
		func() any { if (j == 5) { return v }; return alVecRef(s, 5) }(),
	}
}

// Operands `(var name)` of the destination list `ds`.
func xaAirOptLvPressDnames(ds any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLvPressDnames(alTail(ds), alCons([]any{alSym("var"), nth(0, alHead(ds))}, acc))
	}
}

// Type map (name -> type) of the destinations.
func xaAirOptLvPressDefs(insts any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirOptLvPressDefs(
			insts,
			alWrap((i + 1)),
			n,
			xaAirOptLvPressDs(xaAirInstDsts(alVecRef(insts, i)), m),
		)
	}
}

// Type map `m` extended with the (name type ...) entries of a destination or parameter list.
func xaAirOptLvPressDs(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaAirOptLvPressDs(alTail(ds), alPut(m, nth(0, alHead(ds)), nth(1, alHead(ds))))
	}
}

// Register class ('x XMM or 'g GPR) of a value the vector body reads: its body type (`bt`), else its vector-header
// parameter type (`pt`), a hoisted broadcast (marked "bc:" in `bm`), else its function-wide type.
func xaAirOptLvPressOf(nm any, bt any, pt any, bm any, fx any) any {
	return xaAirOptLvPressCls(
		func() any {
			if alHas(bt, nm) {
				return alGet(bt, nm)
			} else if alHas(pt, nm) {
				return alGet(pt, nm)
			} else if alHas(bm, alCat("bc:", nm)) {
				return []any{alSym("vec")}
			} else {
				return xaAirOptLicmTypeOf(nm, alVecRef(fx, 2))
			}
		}(),
	)
}

// Register class of a value type: 'x for vector and floating-point types, else 'g (`b1` results live in GPRs too).
func xaAirOptLvPressCls(ty any) any {
	if pairp(ty) {
		return alSym("x")
	} else if (alEqual(ty, "f64") || alEqual(ty, "f32")) {
		return alSym("x")
	} else {
		return alSym("g")
	}
}

// Per-iteration change of byte-position root `r` (a canonical form) when the IV's raw bits advance by `c`.
func xaAirOptLvDv(r any, cx any, c int64, d int64) any {
	if (r == nil) {
		return 0
	} else if (d > 12) {
		return nil
	} else if (alEq(alHead(r), alSym("bits")) && alEqual(nth(1, r), []any{alSym("hp"), alVecRef(cx, 4)})) {
		if alTruthy(alVecRef(cx, 5)) {
			return c
		} else {
			return nil
		}
	} else if (alEq(alHead(r), alSym("hp")) && alEqual(nth(1, r), alVecRef(cx, 4))) {
		if alTruthy(alVecRef(cx, 5)) {
			return nil
		} else {
			return c
		}
	} else if (alEq(alHead(r), alSym("add")) || alEq(alHead(r), alSym("sub"))) {
		return xaAirOptLvDv2(r, cx, c, d)
	} else if (alEq(alHead(r), alSym("sar")) || alEq(alHead(r), alSym("x8")) || alEq(alHead(r), alSym("x4"))) {
		return xaAirOptLvDv1(r, cx, c, d)
	} else if (alEq(alHead(r), alSym("o")) || alEq(alHead(r), alSym("hp"))) {
		return 0
	} else if (alEq(alHead(r), alSym("bits")) &&
		pairp(nth(1, r)) &&
		(alEq(alHead(nth(1, r)), alSym("o")) || alEq(alHead(nth(1, r)), alSym("hp")))) {
		return 0
	} else if (alEq(alHead(r), alSym("v")) &&
		alTruthy(func() any {
			e := xaAirOptLvEv([]any{alSym("var"), nth(1, r)}, cx, nil, xaAirOptLoopMs(map[any]any{}), nil, 0)
			return (pairp(e) && (nth(3, e) == nil))
		}())) {
		return 0
	} else {
		return nil
	}
}

// Change of an untagging ('sar r) (exact when the inner change is a multiple of 8) or a scaling ('x8 / 'x4 r) for
// xa-air-opt-lv-dv.
func xaAirOptLvDv1(r any, cx any, c int64, d int64) any {
	x := xaAirOptLvDv(nth(1, r), cx, c, alWrap((d + 1)))
	if (!numberp(x)) {
		return nil
	} else if alEq(alHead(r), alSym("x8")) {
		return alWrap((8 * x))
	} else if alEq(alHead(r), alSym("x4")) {
		return alWrap((4 * x))
	} else if ((x & 7) == 0) {
		return alWrap(alDiv(x, 8))
	} else {
		return nil
	}
}

// Change of a sum or difference root for xa-air-opt-lv-dv.
func xaAirOptLvDv2(r any, cx any, c int64, d int64) any {
	x := xaAirOptLvDv(nth(1, r), cx, c, alWrap((d + 1)))
	y := xaAirOptLvDv(nth(2, r), cx, c, alWrap((d + 1)))
	if (numberp(x) && numberp(y)) {
		if alEq(alHead(r), alSym("add")) {
			return alWrap((x + y))
		} else {
			return alWrap((x - y))
		}
	} else {
		return nil
	}
}

// One-lane groups #(u lanes dterm droot trees es c0 early) of the single-latch store entries `es`: each stores
// element type `ety` at a root advancing `eb` bytes per iteration (IV raw step `c`) and has a value tree.
func xaAirOptLvSGbuild(es any, cx any, c int64, u int64, eb int64, ety any, lds any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		t0 := func() any { if (alEqual(nth(2, e), ety) && alEqual(xaAirOptLvDv(nth(4, e), cx, c, 0), eb)) { return xaAirOptLvVt(nth(8, e), cx, ety, lds, 0) }; return nil }()
		if (t0 == nil) {
			return nil
		} else {
			return xaAirOptLvSGbuild(
				alTail(es),
				cx,
				c,
				u,
				eb,
				ety,
				lds,
				alCons([]any{u, alPut(map[any]any{}, 0, e), nth(3, e), nth(4, e), []any{t0}, []any{e}, nth(5, e), nil}, acc),
			)
		}
	}
}

// SLP plan (xa-air-opt-lv-ms-plan) of a single-latch trace whose lanes are `u` consecutive iterations.
func xaAirOptLvSPlan(ws any, cx any, c int64, u int64) any {
	es := xaAirOptLvSlpEnts(reverse(alVecRef(ws, 4)), cx, nil)
	ety := func() any { if pairp(es) { return nth(2, alHead(es)) }; return "" }()
	eb := xaAirOptLvEb(ety)
	gs := func() any { if (pairp(es) && (eb > 0) && (xaListLen(es) <= 4)) { return xaAirOptLvSGbuild(es, cx, c, u, eb, ety, alVecRef(ws, 3), nil) }; return nil }()
	return xaAirOptLvMsPlan(gs, ety, u, alSym("s"), cx, c, map[any]any{}, alVecRef(ws, 3))
}

// Element type of the first store in walk state `wa`, or "".
// local
func xaAirOptLvSEty(wa any) any {
	sts := alVecRef(wa, 4)
	s0 := func() any { if pairp(sts) { return alTail(alHead(sts)) }; return nil }()
	a0 := func() any { if (s0 == nil) { return nil }; return alHead(xaAirInstArgs(s0)) }()
	if (pairp(a0) && alEq(alHead(a0), alSym("imm-type"))) {
		return alStr(nth(1, a0))
	} else {
		return ""
	}
}

// Validate/resize 2-lane groups `gs` for `u` iterations (1 -> 2 lanes, 2 -> 4 lanes) advancing `2*eb` bytes per iter.
// local
func xaAirOptLvS2Gs(gs any, cx any, c int64, u int64, eb int64, acc any) any {
	if (gs == nil) {
		return reverse(acc)
	} else {
		gr := alHead(gs)
		if ((alVecRef(gr, 0) == 2) && alEqual(xaAirOptLvDv(alVecRef(gr, 3), cx, c, 0), alWrap((2 * eb)))) {
			return xaAirOptLvS2Gs(
				alTail(gs),
				cx,
				c,
				u,
				eb,
				alCons([]any{
					alWrap((2 * u)),
					alVecRef(gr, 1),
					alVecRef(gr, 2),
					alVecRef(gr, 3),
					alVecRef(gr, 4),
					alVecRef(gr, 5),
					alVecRef(gr, 6),
					nil,
				}, acc),
			)
		} else {
			return nil
		}
	}
}

// 2x-unrolled single-latch SLP plan (`mode = 's2`, `u = 1` for 128-bit or `u = 2` for 256-bit) over 2-lane groups.
// local
func xaAirOptLvS2Plan(ws any, cx any, c int64, u int64) any {
	es := xaAirOptLvSlpEnts(reverse(alVecRef(ws, 4)), cx, nil)
	ety := func() any { if pairp(es) { return nth(2, alHead(es)) }; return "" }()
	eb := xaAirOptLvEb(ety)
	ps := func() any { if (pairp(es) && (xaAirOptLvVf(ety) == 2)) { return xaAirOptLvSlpPart(es, nil, map[any]any{}) }; return nil }()
	gs0 := func() any { if (pairp(ps) && (xaListLen(ps) <= 4)) { return xaAirOptLvSlpGbuild(ps, cx, ety, alVecRef(ws, 3), nil) }; return nil }()
	gs := func() any { if (gs0 == nil) { return nil }; return xaAirOptLvS2Gs(gs0, cx, c, u, eb, nil) }()
	return xaAirOptLvMsPlan(gs, ety, u, alSym("s2"), cx, c, map[any]any{}, alVecRef(ws, 3))
}

// 256-bit `s2` plan doubling a 2-lane two-latch `plan` across 2 iterations when `iv.k == iv.step` and ops fit 256-bit.
// local
func xaAirOptLvW4S2Plan(plan any, ws any, cx any, iv any) any {
	ety := func() any { if (plan == nil) { return "" }; return alVecRef(plan, 0) }()
	eb := xaAirOptLvEb(ety)
	c := alVecRef(iv, 5)
	if ((!(plan == nil)) &&
		(xaAirOptLvVf(ety) == 2) &&
		(alVecRef(iv, 12) == c) &&
		alTruthy(xaAirOptLvW4EtyP(ety, alVecRef(plan, 2)))) {
		gs := xaAirOptLvS2Gs(alVecRef(plan, 2), cx, c, 2, eb, nil)
		if (gs == nil) {
			return nil
		} else {
			return xaAirOptLvMsPlan(gs, ety, 2, alSym("s2"), cx, c, map[any]any{}, alVecRef(ws, 3))
		}
	} else {
		return nil
	}
}

// True when every dispatch pair or `'noov` guard of `ps` is in `qs` (so a 256-bit arm never drops a guard).
// local
func xaAirOptLvSubP(ps any, qs any) any {
	return alOr(
		(ps == nil),
		func() any {
			return alAnd(xaAirOptLvMemOpP(alHead(ps), qs), func() any { return xaAirOptLvSubP(alTail(ps), qs) })
		},
	)
}

// Attempts the iteration-lane SLP rewrite of a canonical single-latch loop (`lp`, `iv`, `step = 1` or 2x-unrolled `step = 2`).
func xaAirOptLvSTry(fn any, fx any, lp any, iv any) any {
	c := alVecRef(iv, 5)
	unit := func() any { if alTruthy(alVecRef(iv, 2)) { return 8 }; return 1 }()
	s2P := (c == alWrap((2 * unit)))
	wa := func() any { if alEq(alVecRef(iv, 8), alSym("add")) { return xaAirOptLvURun(lp, iv, fx, map[any]any{}, map[any]any{}) }; return nil }()
	vf := func() any { if (wa == nil) { return 0 }; return xaAirOptLvVf(xaAirOptLvSEty(wa)) }()
	if ((vf <= 0) || (alTruthy(s2P) && (!(vf == 2)))) {
		return nil
	} else {
		lp2 := []any{
			alVecRef(lp, 0),
			alVecRef(lp, 1),
			alVecRef(lp, 2),
			alVecRef(lp, 3),
			alVecRef(lp, 4),
			alVecRef(lp, 5),
			alVecRef(wa, 8),
			alVecRef(lp, 7),
		}
		iv2 := []any{
			alVecRef(iv, 0),
			alVecRef(iv, 1),
			alVecRef(iv, 2),
			alVecRef(iv, 3),
			alVecRef(iv, 4),
			c,
			alVecRef(iv, 6),
			alVecRef(iv, 7),
			alSym("add"),
			nil,
			nil,
			nil,
			func() any { if alTruthy(s2P) { return c }; return alWrap((vf * c)) }(),
			func() any { if alTruthy(s2P) { return 0 }; return alWrap((alWrap((vf - 1)) * c)) }(),
		}
		hblk := alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))
		hps := xaAirBlkParams(hblk)
		pwfm := xaAirOptLvUPwfMap(hps, xaAirBlkAttrs(hblk), map[any]any{})
		hinv := xaAirOptLvUHinv(hps, alVecRef(lp2, 6), 0, alVecRef(iv, 0), map[any]any{})
		npwf := xaAirOptLvUPwfCnt(hps, alVecRef(lp2, 6), 0, alVecRef(iv, 0), pwfm, 0)
		dk := xaAirOptLoopDisp(lp2, fx, map[any]any{})
		cx := []any{lp2, fx, alVecRef(dk, 2), alVecRef(wa, 1), alVecRef(iv, 1), alVecRef(iv, 2), hinv}
		invOk := (alWrap((alLen(hinv) + npwf)) == alWrap((xaListLen(hps) - 1)))
		plan := func() any {
			if (!alTruthy(invOk)) {
				return nil
			} else if alTruthy(s2P) {
				return xaAirOptLvS2Plan(wa, cx, c, 1)
			} else {
				return xaAirOptLvSPlan(wa, cx, c, vf)
			}
		}()
		p4 := func() any { if ((!(plan == nil)) && alTruthy(xaAirOptLvW4EtyP(alVecRef(plan, 0), alVecRef(plan, 2)))) { return func() any { if alTruthy(s2P) { return xaAirOptLvS2Plan(wa, cx, c, 2) }; return xaAirOptLvSPlan(wa, cx, c, alWrap((2 * vf))) }() }; return nil }()
		plan4 := func() any { if ((!(p4 == nil)) && alTruthy(xaAirOptLvSubP(alVecRef(p4, 3), alVecRef(plan, 3)))) { return p4 }; return nil }()
		if (plan == nil) {
			return nil
		} else {
			return xaAirOptLvUSlp(fn, fx, lp2, iv2, dk, cx, plan, wa, plan4)
		}
	}
}

// True when a header parameter other than the IV (index `pidx`) is a loop-carried `f64` (not in `hinv`).
func xaAirOptLvUFaccP(hps any, hinv any, pidx int64, k int64) any {
	if (hps == nil) {
		return nil
	} else if ((!(k == pidx)) && alEqual(nth(1, alHead(hps)), "f64") && (!(alHas(hinv, nth(0, alHead(hps)))))) {
		return true
	} else {
		return xaAirOptLvUFaccP(alTail(hps), hinv, pidx, alWrap((k + 1)))
	}
}

// Attempts the hot-path trace / SLP rewrite of the two-latch loop headed by `h`.
func xaAirOptLvUTry(fn any, fx any, h int64) any {
	g := func() any { if alTruthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "acr-preempt")) { return nil }; return xaAirOptLvUGuard(h, fx) }()
	lp0 := func() any { if (g == nil) { return nil }; return xaAirOptLvURec(h, g, fx) }()
	iv := func() any { if ((lp0 == nil) || alEq(lp0, alSym("entry"))) { return nil }; return xaAirOptLvUIv(lp0, g, fx) }()
	wa := func() any { if (iv == nil) { return nil }; return xaAirOptLvURun(lp0, iv, fx, map[any]any{}, map[any]any{}) }()
	if alEq(lp0, alSym("entry")) {
		return alSym("entry")
	} else if (wa == nil) {
		return nil
	} else {
		lp := []any{
			alVecRef(lp0, 0),
			alVecRef(lp0, 1),
			alVecRef(lp0, 2),
			alVecRef(lp0, 3),
			alVecRef(lp0, 4),
			alVecRef(lp0, 5),
			alVecRef(wa, 8),
			alVecRef(lp0, 7),
		}
		hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), h))
		hinv := xaAirOptLvUHinv(hps, alVecRef(lp, 6), 0, alVecRef(iv, 0), map[any]any{})
		dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
		cx := []any{lp, fx, alVecRef(dk, 2), alVecRef(wa, 1), alVecRef(iv, 1), alVecRef(iv, 2), hinv}
		plan := func() any { if (alLen(hinv) == alWrap((xaListLen(hps) - 1))) { return xaAirOptLvSlpPlan(wa, cx) }; return nil }()
		p4a := xaAirOptLvW4Plan(plan)
		p4b := func() any { if (!(p4a == nil)) { return p4a }; return xaAirOptLvW4S2Plan(plan, wa, cx, iv) }()
		p4 := func() any { if ((!(p4b == nil)) && alTruthy(xaAirOptLvSubP(alVecRef(p4b, 3), alVecRef(plan, 3)))) { return p4b }; return nil }()
		r := func() any { if (plan == nil) { return nil }; return xaAirOptLvUSlp(fn, fx, lp, iv, dk, cx, plan, wa, p4) }()
		if (!(r == nil)) {
			return r
		} else if ((!(plan == nil)) && (alTail(alVecRef(plan, 2)) == nil)) {
			return nil
		} else if ((alVecRef(wa, 5) == nil) || alTruthy(xaAirOptLvUFaccP(hps, hinv, alVecRef(iv, 0), 0))) {
			return nil
		} else {
			return xaAirOptLvUBuild(fn, fx, lp, iv, dk, cx, nil, wa, nil)
		}
	}
}

// True when `insts[i..n)` contains a `call.rt` to an `rt_ffi_*` routine.
// local
func xaAirOptLoopFfiHasRtP(insts any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		if (alEqual(op, "call.rt") &&
			alTruthy(func() any {
				cn := xaAirVCalleeName(xaAirInstArgs(ins))
				return alAnd(stringp(cn), func() any { return stringEqAt(cn, 0, "rt_ffi_") })
			}())) {
			return true
		} else {
			return xaAirOptLoopFfiHasRtP(insts, alWrap((i + 1)), n)
		}
	}
}

// True when block id `bid` is a cold block containing a `call.rt rt_ffi_*`.
func xaAirOptLoopFfiColdP(bid any, blocks any) any {
	if (!numberp(bid)) {
		return nil
	} else {
		blk := alVecRef(blocks, bid)
		insts := xaAirBlkInsts(blk)
		return alAnd(
			xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"),
			func() any {
				return xaAirOptLoopFfiHasRtP(insts, 0, alLen(insts))
			},
		)
	}
}

// Returns `(op . need-fix-p)` when `a` is an invariant `i64` (already materializable, `need-fix-p = nil`) or
// `(l.val.bits pv)` for an invariant `val` var `pv` (`need-fix-p = t`), else nil.
// local
func xaAirOptLoopFfiInvWp(a any, lp any, fx any) any {
	if alTruthy(xaAirOptLoopInvI64P(a, lp, fx)) {
		return alCons(a, nil)
	} else if (alEqual(xaAirOptLoopDefOp(a, fx), "l.val.bits") &&
		alTruthy(func() any {
			va := alHead(xaAirOptLoopDefArgs(a, fx))
			return alAnd(
				xaAirOptLicmVarP(va),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmTypeOf(nth(1, va), alVecRef(fx, 2)), "val"),
						func() any {
							return xaAirOptLoopInvP(va, lp, fx)
						},
					)
				},
			)
		}())) {
		return alCons(alHead(xaAirOptLoopDefArgs(a, fx)), true)
	} else {
		return nil
	}
}

// True when operand `a` is `(l.tc.load (type i64) (sym sandbox))`.
// local
func xaAirOptLoopFfiSbOpP(a any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(a)) { return xaAirOptLoopDef(nth(1, a), fx) }; return nil }()
	return alAnd(
		(!(ins == nil)),
		func() any {
			return xaAirOptLicmSandboxTcP(xaAirOptLicmOpstr(xaAirInstOp(ins)), xaAirInstArgs(ins))
		},
	)
}

// Match `(l.add a0 a1)` as `(wp-spec . wo-spec)` with one invariant base and one linear offset (`sar = nil`, <= 1 term).
// local
func xaAirOptLoopFfiSumParts(a0 any, a1 any, lp any, iv any, fx any) any {
	w0 := xaAirOptLoopFfiInvWp(a0, lp, fx)
	s1 := func() any { if (w0 == nil) { return nil }; return xaAirOptLoopIdx(a1, lp, iv, fx) }()
	if ((!(s1 == nil)) && (!(alTruthy(nth(2, s1)))) && (xaListLen(nth(2, nth(0, s1))) <= 1)) {
		return alCons(w0, s1)
	} else {
		w1 := xaAirOptLoopFfiInvWp(a1, lp, fx)
		s0 := func() any { if (w1 == nil) { return nil }; return xaAirOptLoopIdx(a0, lp, iv, fx) }()
		if ((!(s0 == nil)) && (!(alTruthy(nth(2, s0)))) && (xaListLen(nth(2, nth(0, s0))) <= 1)) {
			return alCons(w1, s0)
		} else {
			return nil
		}
	}
}

// Inspect non-cold body block `b` for an FFI guard branching to a cold `rt_ffi_*` block: returns `(kind bid pass-arm
// wp-spec extra)` or nil.
func xaAirOptLoopFfiCheck(b any, lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	term := xaAirBlkTerm(alVecRef(blocks, b))
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	c := func() any {
		if ((!(term == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
			(xaListLen(targs) == 3) &&
			alTruthy(xaAirOptLicmVarP(nth(0, targs)))) {
			return nth(0, targs)
		} else {
			return nil
		}
	}()
	cop := func() any { if (c == nil) { return "" }; return xaAirOptLoopDefOp(c, fx) }()
	ca := func() any { if (c == nil) { return nil }; return xaAirOptLoopDefArgs(c, fx) }()
	tbid := func() any { if (c == nil) { return nil }; return alGet(blkidx, nth(1, nth(1, targs))) }()
	fbid := func() any { if (c == nil) { return nil }; return alGet(blkidx, nth(1, nth(2, targs))) }()
	if ((c == nil) || (!(xaListLen(ca) == 2))) {
		return nil
	} else if (alEqual(cop, "l.eq") &&
		alEqual(xaAirOptLoopImm(nth(1, ca)), 2) &&
		alTruthy(xaAirOptLoopFfiSbOpP(nth(0, ca), fx)) &&
		alTruthy(xaAirOptLoopFfiColdP(tbid, blocks))) {
		return []any{alSym("sb"), b, 2, nil, nil}
	} else if (alEqual(cop, "l.ne") &&
		alEqual(xaAirOptLoopImm(nth(1, ca)), 2) &&
		alTruthy(xaAirOptLoopFfiSbOpP(nth(0, ca), fx)) &&
		alTruthy(xaAirOptLoopFfiColdP(fbid, blocks))) {
		return []any{alSym("sb"), b, 1, nil, nil}
	} else if (!(alTruthy(xaAirOptLoopFfiColdP(fbid, blocks)))) {
		return nil
	} else if (alEqual(cop, "l.eq") &&
		alEqual(xaAirOptLoopImm(nth(1, ca)), 0) &&
		alEqual(xaAirOptLoopDefOp(nth(0, ca), fx), "l.and") &&
		alTruthy(func() any {
			aa := xaAirOptLoopDefArgs(nth(0, ca), fx)
			return ((xaListLen(aa) == 2) && alEqual(xaAirOptLoopImm(nth(1, aa)), 7))
		}())) {
		ws := xaAirOptLoopFfiInvWp(nth(0, xaAirOptLoopDefArgs(nth(0, ca), fx)), lp, fx)
		if (ws == nil) {
			return nil
		} else {
			return []any{alSym("fix"), b, 1, ws, nil}
		}
	} else if ((alEqual(cop, "l.gt") || alEqual(cop, "l.ge")) && alEqual(xaAirOptLoopImm(nth(1, ca)), 0)) {
		lhs := nth(0, ca)
		geP := alEqual(cop, "l.ge")
		ws := xaAirOptLoopFfiInvWp(lhs, lp, fx)
		if (!(ws == nil)) {
			return []any{alSym("pos"), b, 1, ws, geP}
		} else if (alEqual(xaAirOptLoopDefOp(lhs, fx), "l.add") && (xaListLen(xaAirOptLoopDefArgs(lhs, fx)) == 2)) {
			la := xaAirOptLoopDefArgs(lhs, fx)
			sp := xaAirOptLoopFfiSumParts(nth(0, la), nth(1, la), lp, iv, fx)
			if (sp == nil) {
				return nil
			} else {
				return []any{alSym("sum"), b, 1, alHead(sp), []any{alTail(sp), geP}}
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Collect FFI guards across non-cold body blocks dominated by the loop guard's continuing arm (up to 64).
func xaAirOptLoopFfiChecks(bids any, lp any, iv any, fx any, acc any) any {
	if ((bids == nil) || (xaListLen(acc) >= 64)) {
		return reverse(acc)
	} else if ((alHead(bids) == alVecRef(lp, 0)) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(alVecRef(fx, 0), alHead(bids))), "cold")) ||
		(!(alTruthy(xaAirVDomP(alGet(alVecRef(fx, 1), nth(1, alVecRef(iv, 6))), alHead(bids), alVecRef(fx, 5)))))) {
		return xaAirOptLoopFfiChecks(alTail(bids), lp, iv, fx, acc)
	} else {
		ck := xaAirOptLoopFfiCheck(alHead(bids), lp, iv, fx)
		return xaAirOptLoopFfiChecks(
			alTail(bids),
			lp,
			iv,
			fx,
			func() any { if (ck == nil) { return acc }; return alCons(ck, acc) }(),
		)
	}
}

// Record each FFI guard's forced pass arm in forcing map `m`.
func xaAirOptLoopFfiFmap(fcks any, m any) any {
	if (fcks == nil) {
		return m
	} else {
		return xaAirOptLoopFfiFmap(alTail(fcks), alPut(m, nth(1, alHead(fcks)), nth(2, alHead(fcks))))
	}
}

// Force each FFI guard block in cloned blocks `cblks` to jump along its pass arm.
func xaAirOptLoopFfiForce(fcks any, cblks any, blocks any, bmap any) any {
	if (fcks == nil) {
		return cblks
	} else {
		fc := alHead(fcks)
		return xaAirOptLoopFfiForce(
			alTail(fcks),
			xaAirOptLoopForce(cblks, []any{nth(1, fc)}, blocks, bmap, nth(2, fc)),
			blocks,
			bmap,
		)
	}
}

// Materialize FFI base `ws = (op . need-fix-p)` into dispatch state `st`, adding `mwp & 7 == 0` when `need-fix-p`.
// local
func xaAirOptLoopFfiMatWp(ws any, lp any, fx any, am any, st any) any {
	r := xaAirOptLoopMat(alHead(ws), lp, fx, am, alVecRef(st, 2), 0)
	if (r == nil) {
		return nil
	} else {
		st1 := []any{alVecRef(st, 0), alVecRef(st, 1), alTail(r)}
		if (!alTruthy(alTail(ws))) {
			return alCons(alHead(r), st1)
		} else {
			vb := xaAirOptLoopSemit(st1, "lv_fw", "i64", "l.val.bits", []any{alHead(r)}, fx)
			tg := xaAirOptLoopSemit(
				alTail(vb),
				"lv_ft",
				"i64",
				"l.and",
				[]any{alHead(vb), []any{alSym("imm-i"), 7}},
				fx,
			)
			st2 := xaAirOptLoopGood("l.eq", alHead(tg), []any{alSym("imm-i"), 0}, alTail(tg), fx)
			return alCons(alHead(vb), st2)
		}
	}
}

// Emit dispatch check for one FFI guard `fc` into `(st . seen)`, or nil if an operand cannot materialize.
// local
func xaAirOptLoopFfiCond1(fc any, lp any, iv any, fx any, am any, ep any, st any, seen any) any {
	k := nth(0, fc)
	if alEq(k, alSym("sb")) {
		if alHas(seen, "sb") {
			return alCons(st, seen)
		} else {
			sb := xaAirOptLoopSemit(
				st,
				"lv_sb",
				"i64",
				"l.tc.load",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
				fx,
			)
			st1 := xaAirOptLoopGood("l.ne", alHead(sb), []any{alSym("imm-i"), 2}, alTail(sb), fx)
			return alCons(st1, alPut(seen, "sb", true))
		}
	} else if alEq(k, alSym("fix")) {
		mw := xaAirOptLoopFfiMatWp(nth(3, fc), lp, fx, am, st)
		if (mw == nil) {
			return nil
		} else {
			key := alCat("fx:", alStr(alHead(mw)))
			if alHas(seen, key) {
				return alCons(alTail(mw), seen)
			} else {
				tg := xaAirOptLoopSemit(
					alTail(mw),
					"lv_ft",
					"i64",
					"l.and",
					[]any{alHead(mw), []any{alSym("imm-i"), 7}},
					fx,
				)
				st1 := xaAirOptLoopGood("l.eq", alHead(tg), []any{alSym("imm-i"), 0}, alTail(tg), fx)
				return alCons(st1, alPut(seen, key, true))
			}
		}
	} else if alEq(k, alSym("pos")) {
		mw := xaAirOptLoopFfiMatWp(nth(3, fc), lp, fx, am, st)
		if (mw == nil) {
			return nil
		} else {
			op := func() any { if alTruthy(nth(4, fc)) { return "l.ge" }; return "l.gt" }()
			key := alCat(op, alCat(":", alStr(alHead(mw))))
			if alHas(seen, key) {
				return alCons(alTail(mw), seen)
			} else {
				return alCons(xaAirOptLoopGood(op, alHead(mw), []any{alSym("imm-i"), 0}, alTail(mw), fx), alPut(seen, key, true))
			}
		}
	} else {
		mw := xaAirOptLoopFfiMatWp(nth(3, fc), lp, fx, am, st)
		sp := nth(0, nth(4, fc))
		geP := nth(1, nth(4, fc))
		l := nth(0, sp)
		rs := func() any { if ((mw == nil) || (nth(1, l) == nil)) { return func() any { if (mw == nil) { return nil }; return alCons(nil, alVecRef(alTail(mw), 2)) }() }; return xaAirOptLoopMat(nth(1, l), lp, fx, am, alVecRef(alTail(mw), 2), 0) }()
		rt := func() any { if (rs == nil) { return nil }; return xaAirOptLoopMatTs(nth(2, l), lp, fx, am, alTail(rs), nil) }()
		if (rt == nil) {
			return nil
		} else {
			st0 := []any{alVecRef(alTail(mw), 0), alVecRef(alTail(mw), 1), alTail(rt)}
			sv := alHead(rs)
			s := nth(0, l)
			bx := alEq(nth(1, sp), alSym("x"))
			st1 := func() any { if (sv == nil) { return st0 }; return xaAirOptLoopGood("l.ge", sv, []any{alSym("imm-i"), 0}, st0, fx) }()
			w0 := func() any {
				if (sv == nil) {
					return alCons(alVecRef(ep, func() any { if alTruthy(bx) { return 0 }; return 2 }()), st1)
				} else {
					return xaAirOptLoopOvf(
						"l.mul.ovf",
						alVecRef(ep, func() any { if alTruthy(bx) { return 0 }; return 2 }()),
						sv,
						st1,
						fx,
					)
				}
			}()
			w1 := func() any {
				if (sv == nil) {
					return alCons(alVecRef(ep, func() any { if alTruthy(bx) { return 1 }; return 3 }()), alTail(w0))
				} else {
					return xaAirOptLoopOvf(
						"l.mul.ovf",
						alVecRef(ep, func() any { if alTruthy(bx) { return 1 }; return 3 }()),
						sv,
						alTail(w0),
						fx,
					)
				}
			}()
			tt := xaAirOptLoopTsum(alHead(rt), nil, alTail(w1), fx)
			lo := xaAirOptLoopGend(
				alHead(func() any { if (s < 0) { return w1 }; return w0 }()),
				s,
				alHead(tt),
				nth(3, l),
				nil,
				alTail(tt),
				fx,
			)
			hi := xaAirOptLoopGend(
				alHead(func() any { if (s < 0) { return w0 }; return w1 }()),
				s,
				alHead(tt),
				nth(3, l),
				nil,
				alTail(lo),
				fx,
			)
			sl := xaAirOptLoopOvf("l.add.ovf", alHead(mw), alHead(lo), alTail(hi), fx)
			sh := xaAirOptLoopOvf("l.add.ovf", alHead(mw), alHead(hi), alTail(sl), fx)
			op := func() any { if alTruthy(geP) { return "l.ge" }; return "l.gt" }()
			st2 := xaAirOptLoopGood(
				op,
				alHead(sh),
				[]any{alSym("imm-i"), 0},
				xaAirOptLoopGood(op, alHead(sl), []any{alSym("imm-i"), 0}, alTail(sh), fx),
				fx,
			)
			return alCons(st2, seen)
		}
	}
}

// Emit dispatch checks for all FFI guards `fcks` into `st`, returning updated state or nil.
func xaAirOptLoopFfiConds(fcks any, lp any, iv any, fx any, am any, ep any, st any, seen any) any {
	if ((fcks == nil) || (st == nil)) {
		return st
	} else {
		r := xaAirOptLoopFfiCond1(alHead(fcks), lp, iv, fx, am, ep, st, seen)
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLoopFfiConds(alTail(fcks), lp, iv, fx, am, ep, alHead(r), alTail(r))
		}
	}
}

// True when `args` forwards `ps` unchanged (`((var p0) ... (var pk))`) and (when `uses` is non-nil) every param has
// at most one operand use.
func xaAirOptLvIdFwdP(ps any, args any, uses any) any {
	if ((ps == nil) && (args == nil)) {
		return true
	} else if ((ps == nil) || (args == nil)) {
		return nil
	} else if alTruthy(func() any {
		pn := xaAirVParamName(alHead(ps))
		return alAnd(
			alEqual(alHead(args), []any{alSym("var"), pn}),
			func() any {
				return alOr(
					(uses == nil),
					func() any {
						return func() any {
							c := alGet(uses, pn)
							return (numberp(c) && (c <= 1))
						}()
					},
				)
			},
		)
	}()) {
		return xaAirOptLvIdFwdP(alTail(ps), alTail(args), uses)
	} else {
		return nil
	}
}

// True when any non-entry block has parameters, 0 insts, no attrs, and a `jump` forwarding its params unchanged.
func xaAirOptLvAnyTrampP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if (pairp(ps) &&
			(xaAirVNinsts(xaAirBlkInsts(blk)) == 0) &&
			(xaAirBlkAttrs(blk) == nil) &&
			(!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "jump") &&
			pairp(targs) &&
			(alTail(targs) == nil) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
			alTruthy(xaAirOptLvIdFwdP(ps, xaAirVOpArg2(alHead(targs)), nil))) {
			return true
		} else {
			return xaAirOptLvAnyTrampP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// Map of back-edge identity jump trampolines `B -> T`.
func xaAirOptLvIdTramps(blocks any, b any, nb any, idom any, irr any, uses any, blkidx any, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		bref := func() any {
			if (pairp(ps) &&
				(!(alHas(irr, b))) &&
				(xaAirVNinsts(xaAirBlkInsts(blk)) == 0) &&
				(xaAirBlkAttrs(blk) == nil) &&
				(!(term == nil)) &&
				alEqual(alStr(xaAirTermOp(term)), "jump") &&
				pairp(targs) &&
				(alTail(targs) == nil) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref"))) {
				return alHead(targs)
			} else {
				return nil
			}
		}()
		tn := func() any { if (bref == nil) { return nil }; return xaAirVOpArg1(bref) }()
		ti := func() any { if (tn == nil) { return nil }; return alGet(blkidx, tn) }()
		return xaAirOptLvIdTramps(
			blocks,
			alWrap((b + 1)),
			nb,
			idom,
			irr,
			uses,
			blkidx,
			func() any {
				if (numberp(ti) &&
					(!(ti == b)) &&
					alTruthy(xaAirVDomP(ti, b, idom)) &&
					alTruthy(xaAirOptLvIdFwdP(ps, xaAirVOpArg2(bref), uses))) {
					return alPut(m, xaAirBlkName(blk), tn)
				} else {
					return m
				}
			}(),
		)
	}
}

// Follows trampoline chains in `tm` from `nm` up to `left` steps; returns nil if a cycle or step cap is hit.
func xaAirOptLvTrampTgt(nm any, tm any, seen any, left int64) any {
	nx := alGet(tm, nm)
	if (nx == nil) {
		return nm
	} else if ((left <= 0) || alHas(seen, nx)) {
		return nil
	} else {
		return xaAirOptLvTrampTgt(nx, tm, alPut(seen, nm, true), alWrap((left - 1)))
	}
}

// Resolves every key `ks` of `tm` to its final target, dropping any cycle or self-mapping entry.
func xaAirOptLvTrampRes(ks any, tm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		t1 := xaAirOptLvTrampTgt(alHead(ks), tm, alPut(map[any]any{}, alHead(ks), true), 16)
		return xaAirOptLvTrampRes(
			alTail(ks),
			tm,
			func() any { if ((t1 == nil) || alEqual(t1, alHead(ks))) { return acc }; return alPut(acc, alHead(ks), t1) }(),
		)
	}
}

// Retargets terminators of `blocks[b..nb-1]` through trampoline map `tm`.
func xaAirOptLvTrampRw(blocks any, b any, nb any, tm any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptLvTrampRw(
			blocks,
			alWrap((b + 1)),
			nb,
			tm,
			alCons(xaAirOptLoopRetarget(alVecRef(blocks, b), tm, nil, nil), acc),
		)
	}
}

// Collapses back-edge parameterized identity jump trampolines (merged-latch forwarders left by loop BCE).
func xaAirOptLvIdTrampFn(fn any) any {
	b0 := xaAirFnBlocks(fn)
	n0 := func() any { if vecp(b0) { return alLen(b0) }; return 0 }()
	if ((n0 < 3) ||
		(n0 > 600) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(!(alTruthy(xaAirOptLvAnyTrampP(b0, 1, n0))))) {
		return fn
	} else {
		pr0 := xaAirOptPruneUnreachableCore(b0, xaAirFnBlkidx(fn))
		f0 := func() any { if alTruthy(nth(2, pr0)) { return xaAirOptRebuildFn(fn, alHead(pr0)) }; return fn }()
		blks := xaAirFnBlocks(f0)
		nb := alLen(blks)
		bi := xaAirFnBlkidx(f0)
		cfg := xaAirPwfCfg(blks, 0, nb, bi, map[any]any{}, map[any]any{})
		idom := nth(2, xaAirOptBlksPri(blks, bi))
		tm0 := xaAirOptLvIdTramps(
			blks,
			1,
			nb,
			idom,
			alTail(cfg),
			xaAirPwfUses(blks, 0, nb, map[any]any{}),
			bi,
			map[any]any{},
		)
		tm := func() any { if (alLen(tm0) == 0) { return tm0 }; return xaAirOptLvTrampRes(mapKeys(tm0), tm0, map[any]any{}) }()
		if (alLen(tm) == 0) {
			return fn
		} else {
			f1 := xaAirOptRebuildFn(f0, xaAirOptLvTrampRw(blks, 0, nb, tm, nil))
			pr1 := xaAirOptPruneUnreachableCore(xaAirFnBlocks(f1), xaAirFnBlkidx(f1))
			f2 := func() any { if alTruthy(nth(2, pr1)) { return xaAirOptRebuildFn(f1, alHead(pr1)) }; return f1 }()
			if alTruthy(xaAirOptLoopFnOkP(f2)) {
				return f2
			} else {
				return fn
			}
		}
	}
}

// Emit a `(vec f64 2)` tree `nd` inside the loop body, memoizing loads in `ms[2]`: `(op . ms)`.
// local
func xaAirOptLvFrEmitTree(nd any, off any, lmap any, smap any, vty any, ms any, fx any) any {
	tg := alHead(nd)
	if alEq(tg, alSym("sc")) {
		return alCons(alGet(smap, alStr(nth(1, nd))), ms)
	} else if alEq(tg, alSym("ld")) {
		k := alStr(alCons(nth(1, nd), nth(2, nd)))
		if alHas(alVecRef(ms, 2), k) {
			return alCons(alGet(alVecRef(ms, 2), k), ms)
		} else {
			ent := alGet(lmap, k)
			bo := func() any { if (alTail(ent) == nil) { return alCons(off, ms) }; return xaAirOptLoopEmit(ms, "lv_lo", "i64", "l.add", []any{off, alTail(ent)}, fx) }()
			ld := xaAirOptLoopEmit(
				alTail(bo),
				"lv_vl",
				vty,
				"v.load",
				[]any{[]any{alSym("imm-type"), vty}, alHead(ent), alHead(bo)},
				fx,
			)
			return alCons(alHead(ld), []any{
				alVecRef(alTail(ld), 0),
				alVecRef(alTail(ld), 1),
				alPut(alVecRef(alTail(ld), 2), k, alHead(ld)),
			})
		}
	} else {
		return xaAirOptLvFrEmitOp(nd, off, lmap, smap, vty, ms, fx)
	}
}

// Arithmetic node emitter for `xa-air-opt-lv-fr-emit-tree` (mutual helper, zero non-tail self-recursion).
// local
func xaAirOptLvFrEmitOp(nd any, off any, lmap any, smap any, vty any, ms any, fx any) any {
	tg := alHead(nd)
	if alEq(tg, alSym("un")) {
		rx := xaAirOptLvFrEmitTree(nth(2, nd), off, lmap, smap, vty, ms, fx)
		return xaAirOptLoopEmit(alTail(rx), "lv_vo", vty, nth(1, nd), []any{alHead(rx)}, fx)
	} else if alEq(tg, alSym("bin")) {
		rx := xaAirOptLvFrEmitTree(nth(2, nd), off, lmap, smap, vty, ms, fx)
		ry := xaAirOptLvFrEmitTree(nth(3, nd), off, lmap, smap, vty, alTail(rx), fx)
		return xaAirOptLoopEmit(alTail(ry), "lv_vo", vty, nth(1, nd), []any{alHead(rx), alHead(ry)}, fx)
	} else {
		rx := xaAirOptLvFrEmitTree(nth(1, nd), off, lmap, smap, vty, ms, fx)
		ry := xaAirOptLvFrEmitTree(nth(2, nd), off, lmap, smap, vty, alTail(rx), fx)
		rz := xaAirOptLvFrEmitTree(nth(3, nd), off, lmap, smap, vty, alTail(ry), fx)
		return xaAirOptLoopEmit(
			alTail(rz),
			"lv_vf",
			vty,
			"v.fma",
			[]any{alHead(rx), alHead(ry), alHead(rz)},
			fx,
		)
	}
}

// Preheader init & bit-equality guards for Mode A pairs `prs`: `(list conds vinits ms)`.
// local
func xaAirOptLvFrAInits(prs any, dps any, vty any, conds any, vinits any, ms any, fx any) any {
	if (prs == nil) {
		return []any{conds, reverse(vinits), ms}
	} else {
		a0 := nth(nth(0, alHead(prs)), dps)
		a1 := nth(nth(1, alHead(prs)), dps)
		b0 := xaAirOptLoopEmit(
			ms,
			"lv_b0",
			"i64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i64"}, a0},
			fx,
		)
		b1 := xaAirOptLoopEmit(
			alTail(b0),
			"lv_b1",
			"i64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i64"}, a1},
			fx,
		)
		eq := xaAirOptLoopEmit(alTail(b1), "lv_eq", "b1", "l.eq", []any{alHead(b0), alHead(b1)}, fx)
		vi := xaAirOptLoopEmit(
			alTail(eq),
			"lv_vi",
			vty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, a0},
			fx,
		)
		return xaAirOptLvFrAInits(
			alTail(prs),
			dps,
			vty,
			alCons(alHead(eq), conds),
			alCons(alHead(vi), vinits),
			alTail(vi),
			fx,
		)
	}
}

// Emit Mode A body updates for pairs `prs` over vector acc vars `evars`: `(rev-new-vas . ms)`.
// local
func xaAirOptLvFrASteps(prs any, evars any, off any, lmap any, smap any, vty any, ms any, fx any, acc any) any {
	if (prs == nil) {
		return alCons(reverse(acc), ms)
	} else {
		u := nth(2, alHead(prs))
		va := alHead(evars)
		r := func() any {
			if alEq(alHead(u), alSym("ufma")) {
				rx := xaAirOptLvFrEmitTree(nth(1, u), off, lmap, smap, vty, ms, fx)
				ry := xaAirOptLvFrEmitTree(nth(2, u), off, lmap, smap, vty, alTail(rx), fx)
				return xaAirOptLoopEmit(alTail(ry), "lv_va", vty, "v.fma", []any{alHead(rx), alHead(ry), va}, fx)
			} else {
				rt := xaAirOptLvFrEmitTree(nth(3, u), off, lmap, smap, vty, ms, fx)
				as := func() any { if alTruthy(nth(2, u)) { return []any{va, alHead(rt)} }; return []any{alHead(rt), va} }()
				return xaAirOptLoopEmit(alTail(rt), "lv_va", vty, nth(1, u), as, fx)
			}
		}()
		return xaAirOptLvFrASteps(
			alTail(prs),
			alTail(evars),
			off,
			lmap,
			smap,
			vty,
			alTail(r),
			fx,
			alCons(alHead(r), acc),
		)
	}
}

// Emit Mode B body updates (exact lane 0 then lane 1 fold) for `bspecs`: `(hvars' . ms)`.
// local
func xaAirOptLvFrBSteps(bspecs any, hvars any, off any, lmap any, smap any, vty any, ms any, fx any) any {
	if (bspecs == nil) {
		return alCons(hvars, ms)
	} else {
		sp := alHead(bspecs)
		k := nth(0, sp)
		sop := nth(1, sp)
		af := nth(2, sp)
		ak := nth(k, hvars)
		rt := xaAirOptLvFrEmitTree(nth(3, sp), off, lmap, smap, vty, ms, fx)
		e0 := xaAirOptLoopEmit(
			alTail(rt),
			"lv_e0",
			"f64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "f64"}, alHead(rt), []any{alSym("imm-i"), 0}},
			fx,
		)
		e1 := xaAirOptLoopEmit(
			alTail(e0),
			"lv_e1",
			"f64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "f64"}, alHead(rt), []any{alSym("imm-i"), 1}},
			fx,
		)
		a1 := xaAirOptLoopEmit(
			alTail(e1),
			"lv_a1",
			"f64",
			sop,
			func() any { if alTruthy(af) { return []any{ak, alHead(e0)} }; return []any{alHead(e0), ak} }(),
			fx,
		)
		a2 := xaAirOptLoopEmit(
			alTail(a1),
			"lv_a2",
			"f64",
			sop,
			func() any { if alTruthy(af) { return []any{alHead(a1), alHead(e1)} }; return []any{alHead(e1), alHead(a1)} }(),
			fx,
		)
		return xaAirOptLvFrBSteps(
			alTail(bspecs),
			xaAirOptLvSetNth(hvars, k, alHead(a2), 0, nil),
			off,
			lmap,
			smap,
			vty,
			alTail(a2),
			fx,
		)
	}
}

// Set every cache index in `cidxs` of `hvs` to `nl`.
// local
func xaAirOptLvFrZeroCaches(cidxs any, hvs any, nl any) any {
	if (cidxs == nil) {
		return hvs
	} else {
		return xaAirOptLvFrZeroCaches(alTail(cidxs), xaAirOptLvSetNth(hvs, alHead(cidxs), nl, 0, nil), nl)
	}
}

// Extract lanes 0 and 1 of each Mode A exit vector acc `evars` into `hvs`: `(hvs' . ms)`.
// local
func xaAirOptLvFrAEx(prs any, evars any, hvs any, ms any, fx any) any {
	if (prs == nil) {
		return alCons(hvs, ms)
	} else {
		p := alHead(prs)
		e0 := xaAirOptLoopEmit(
			ms,
			"lv_x0",
			"f64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "f64"}, alHead(evars), []any{alSym("imm-i"), 0}},
			fx,
		)
		e1 := xaAirOptLoopEmit(
			alTail(e0),
			"lv_x1",
			"f64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "f64"}, alHead(evars), []any{alSym("imm-i"), 1}},
			fx,
		)
		h1 := xaAirOptLvSetNth(
			xaAirOptLvSetNth(hvs, nth(0, p), alHead(e0), 0, nil),
			nth(1, p),
			alHead(e1),
			0,
			nil,
		)
		return xaAirOptLvFrAEx(alTail(prs), alTail(evars), h1, alTail(e1), fx)
	}
}

// Allocate fresh `(name (vec f64 2))` header params for Mode A pairs: `(eps . taken)`.
// local
func xaAirOptLvFrEps(prs any, vty any, fx any, taken any, acc any) any {
	if (prs == nil) {
		return alCons(reverse(acc), taken)
	} else {
		nm := xaAirOptLicmFresh("lv_va", "_", 0, alVecRef(fx, 2), taken)
		return xaAirOptLvFrEps(alTail(prs), vty, fx, alPut(taken, nm, true), alCons([]any{nm, vty}, acc))
	}
}

// Emit Mode A or Mode B `(vec f64 2)` reduction loop with D1 trip-count fast filter and optional 2x body unroll (4 elems/iter).
// local
func xaAirOptLvFrEmit(fn any, fx any, lp any, iv any, mode any, specs any, cidxs any, lds any, scs any, nacc int64) any {
	vty := []any{alSym("vec"), "f64", 2}
	unit := func() any { if alTruthy(alVecRef(iv, 2)) { return 8 }; return 1 }()
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	u2 := ((xaListLen(lds) <= 4) && (nacc <= 2))
	ve := func() any { if alTruthy(u2) { return 4 }; return 2 }()
	minE := func() any { if alEq(mode, alSym("b")) { return 32 }; return 16 }()
	am := alVecRef(dk, 2)
	b0 := xaAirOptLoopB0(iv, dk, xaAirOptLoopMs(alVecRef(dk, 3)), fx)
	ml := xaAirOptLoopMat(alVecRef(iv, 4), lp, fx, am, alTail(b0), 0)
	vl := func() any {
		if (ml == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit2(
				alTail(ml),
				"lv_vl",
				"i64",
				"lv_vo",
				"b1",
				"l.sub.ovf",
				[]any{alHead(ml), []any{alSym("imm-i"), alWrap((ve * unit))}},
				fx,
			)
		}
	}()
	ml2 := func() any {
		if (vl == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit2(
				nth(2, vl),
				"lv_ml",
				"i64",
				"lv_mo",
				"b1",
				"l.sub.ovf",
				[]any{alHead(ml), []any{alSym("imm-i"), alWrap((minE * unit))}},
				fx,
			)
		}
	}()
	nf1 := func() any { if (ml2 == nil) { return nil }; return xaAirOptLvUNoflags([]any{nth(1, vl), nth(1, ml2)}, nth(2, ml2), fx, nil) }()
	c1 := func() any { if (nf1 == nil) { return nil }; return xaAirOptLoopEmit(alTail(nf1), "lv_ge", "b1", "l.le", []any{alHead(b0), nth(0, ml2)}, fx) }()
	a1 := func() any { if (c1 == nil) { return nil }; return xaAirOptLoopAll(alCons(alHead(c1), alHead(nf1)), alTail(c1), fx) }()
	hl := func() any {
		if (a1 == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit(
				xaAirOptLoopMs(alVecRef(alTail(a1), 1)),
				"lv_hl",
				"i64",
				"l.add",
				[]any{nth(0, vl), []any{alSym("imm-i"), alWrap((alWrap((ve - 1)) * unit))}},
				fx,
			)
		}
	}()
	cl := func() any { if (hl == nil) { return nil }; return xaAirOptLvFrChkLds(lds, alHead(b0), alHead(hl), iv, lp, fx, am, nil, map[any]any{}, alTail(hl)) }()
	sb := func() any { if (cl == nil) { return nil }; return xaAirOptLvFrBcast(scs, vty, lp, fx, am, map[any]any{}, nth(2, cl)) }()
	if (sb == nil) {
		return nil
	} else {
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		ai := func() any { if alEq(mode, alSym("a")) { return xaAirOptLvFrAInits(specs, dps, vty, nth(0, cl), nil, alTail(sb), fx) }; return []any{nth(0, cl), nil, alTail(sb)} }()
		all := xaAirOptLoopAll(nth(0, ai), nth(2, ai), fx)
		tk0 := alVecRef(alTail(all), 1)
		needEx := (alEq(mode, alSym("a")) || pairp(cidxs))
		d2Nm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_lve", 0, alVecRef(fx, 1), tk0)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), alPut(tk0, d2Nm, true))
		veNm := func() any {
			if alTruthy(needEx) {
				return xaAirOptLoopFreshBlk(
					alVecRef(lp, 5),
					"_ve",
					0,
					alVecRef(fx, 1),
					alPut(alPut(tk0, d2Nm, true), vbNm, true),
				)
			} else {
				return nil
			}
		}()
		tk1 := func() any { if alTruthy(needEx) { return alPut(alPut(alPut(tk0, d2Nm, true), vbNm, true), veNm, true) }; return alPut(alPut(tk0, d2Nm, true), vbNm, true) }()
		epr := func() any { if alEq(mode, alSym("a")) { return xaAirOptLvFrEps(specs, vty, fx, tk1, nil) }; return alCons(nil, tk1) }()
		vh := xaAirOptLvMkVhdr(lp, iv, fx, nth(0, vl), alHead(epr), vbNm, veNm, alTail(epr))
		off := xaAirOptLvByteOff(nth(4, vh), iv, 8, 11, xaAirOptLoopMs(nth(5, vh)), fx)
		st1 := func() any {
			if alEq(mode, alSym("a")) {
				return xaAirOptLvFrASteps(
					specs,
					nth(3, vh),
					alHead(off),
					nth(1, cl),
					alHead(sb),
					vty,
					alTail(off),
					fx,
					nil,
				)
			} else {
				return xaAirOptLvFrBSteps(specs, nth(2, vh), alHead(off), nth(1, cl), alHead(sb), vty, alTail(off), fx)
			}
		}()
		st := func() any {
			if (!alTruthy(u2)) {
				return st1
			} else {
				m1 := []any{alVecRef(alTail(st1), 0), alVecRef(alTail(st1), 1), map[any]any{}}
				o2 := xaAirOptLoopEmit(m1, "lv_o2", "i64", "l.add", []any{alHead(off), []any{alSym("imm-i"), 16}}, fx)
				if alEq(mode, alSym("a")) {
					return xaAirOptLvFrASteps(
						specs,
						alHead(st1),
						alHead(o2),
						nth(1, cl),
						alHead(sb),
						vty,
						alTail(o2),
						fx,
						nil,
					)
				} else {
					return xaAirOptLvFrBSteps(specs, alHead(st1), alHead(o2), nth(1, cl), alHead(sb), vty, alTail(o2), fx)
				}
			}
		}()
		in := xaAirOptLvStepIv(
			nth(4, vh),
			iv,
			func() any {
				if alEq(mode, alSym("a")) {
					if alTruthy(u2) {
						return 2
					} else {
						return 1
					}
				} else if alTruthy(u2) {
					return 4
				} else {
					return 2
				}
			}(),
			alTail(st),
			fx,
		)
		jargs := func() any { if alEq(mode, alSym("a")) { return append(xaAirOptLvSetNth(nth(2, vh), alVecRef(iv, 0), alHead(in), 0, nil), alHead(st)) }; return xaAirOptLvSetNth(alHead(st), alVecRef(iv, 0), alHead(in), 0, nil) }()
		vbody := xaAirMkBlk(
			-1,
			vbNm,
			nil,
			xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
			xaAirOptLoopJump([]any{alSym("blk-ref"), nth(1, vh), jargs}),
			nil,
		)
		vexit := func() any { if (!alTruthy(needEx)) { return nil }; return xaAirOptLvFrMkExit(veNm, lp, mode, specs, cidxs, vty, fx, alVecRef(alTail(in), 1)) }()
		href := []any{alSym("blk-ref"), alVecRef(lp, 5), dps}
		dblk := xaAirOptLoopDispBlk(
			dk,
			alTail(a1),
			xaAirMkTerm("br", []any{alHead(a1), []any{alSym("blk-ref"), d2Nm, nil}, href}, nil, nil),
		)
		d2blk := xaAirMkBlk(
			-1,
			d2Nm,
			nil,
			xaAirListToVec(reverse(alVecRef(alTail(all), 0))),
			xaAirMkTerm(
				"br",
				[]any{alHead(all), []any{alSym("blk-ref"), nth(1, vh), append(dps, nth(1, ai))}, href},
				nil,
				nil,
			),
			nil,
		)
		nblks := func() any { if alTruthy(needEx) { return []any{dblk, d2blk, nth(0, vh), vbody, vexit} }; return []any{dblk, d2blk, nth(0, vh), vbody} }()
		return alCons(xaAirOptLoopAssemble(fn, fx, lp, map[any]any{}, nblks, alVecRef(dk, 0)), nth(1, vh))
	}
}

// Build exit block `ve-nm` for Mode A (extract paired lanes) and/or lazy-rebox caches (reset `cidxs` to `nil`).
// local
func xaAirOptLvFrMkExit(veNm any, lp any, mode any, specs any, cidxs any, vty any, fx any, taken any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	rn := xaAirOptLoopNameVals(hps, fx, map[any]any{}, taken)
	eps0 := xaAirOptLoopRenParams(hps, alHead(rn), nil)
	hvs0 := xaAirOptLoopParamVars(eps0, nil)
	epr := func() any { if alEq(mode, alSym("a")) { return xaAirOptLvFrEps(specs, vty, fx, alTail(rn), nil) }; return alCons(nil, alTail(rn)) }()
	ms0 := xaAirOptLoopMs(alTail(epr))
	ex1 := func() any { if alEq(mode, alSym("a")) { return xaAirOptLvFrAEx(specs, xaAirOptLoopParamVars(alHead(epr), nil), hvs0, ms0, fx) }; return alCons(hvs0, ms0) }()
	nl := func() any { if pairp(cidxs) { return xaAirOptLoopEmit(alTail(ex1), "lv_nl", "val", "h.const", []any{[]any{alSym("imm-nil")}}, fx) }; return alCons(nil, alTail(ex1)) }()
	hvs2 := func() any { if pairp(cidxs) { return xaAirOptLvFrZeroCaches(cidxs, alHead(ex1), alHead(nl)) }; return alHead(ex1) }()
	return xaAirMkBlk(
		-1,
		veNm,
		append(eps0, alHead(epr)),
		xaAirListToVec(reverse(alVecRef(alTail(nl), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), alVecRef(lp, 5), hvs2}),
		nil,
	)
}

// Collect all expression trees from Mode A pairs or Mode B specs for `xa-air-opt-lv-fr-scan`.
// local
func xaAirOptLvFrTrees(mode any, specs any, acc any) any {
	if (specs == nil) {
		return acc
	} else if alEq(mode, alSym("a")) {
		u := nth(2, alHead(specs))
		return xaAirOptLvFrTrees(
			mode,
			alTail(specs),
			func() any { if alEq(alHead(u), alSym("ufma")) { return alCons(nth(1, u), alCons(nth(2, u), acc)) }; return alCons(nth(3, u), acc) }(),
		)
	} else {
		return xaAirOptLvFrTrees(mode, alTail(specs), alCons(nth(3, alHead(specs)), acc))
	}
}

// Count loads in `lds` carrying non-empty invariant offset addends (`invs`).
// local
func xaAirOptLvFrNoffs(lds any, n int64) any {
	if (lds == nil) {
		return n
	} else {
		return xaAirOptLvFrNoffs(
			alTail(lds),
			func() any { if pairp(alTail(alHead(lds))) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Try bit-exact `(vec f64 2)` reduction vectorization (Mode A: 2x-unrolled paired accs; Mode B: `2..4` acc term SIMD).
func xaAirOptLvTryF64Red(fn any, fx any, lp any, iv any) any {
	blocks := alVecRef(fx, 0)
	bids := alVecRef(lp, 2)
	unit := func() any { if alTruthy(alVecRef(iv, 2)) { return 8 }; return 1 }()
	mode := func() any {
		if (alVecRef(iv, 5) == alWrap((2 * unit))) {
			return alSym("a")
		} else if (alVecRef(iv, 5) == unit) {
			return alSym("b")
		} else {
			return nil
		}
	}()
	tbid := alGet(alVecRef(fx, 1), nth(1, alVecRef(iv, 6)))
	tblk := func() any { if ((!(mode == nil)) && (xaListLen(bids) == 2) && numberp(tbid)) { return alVecRef(blocks, tbid) }; return nil }()
	mc := func() any { if ((!(tblk == nil)) && alTruthy(xaAirOptLvPureBlkP(tblk))) { return xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0) }; return nil }()
	if (!(pairp(mc) && (alHead(mc) >= 1) && (alTail(mc) == 0))) {
		return nil
	} else {
		hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
		cmap := xaAirOptLvMvCacheMap(lp, iv, fx)
		pr := xaAirOptLvFrParams(hps, 0, iv, lp, cmap, fx, nil, nil)
		accs := func() any { if (pr == nil) { return nil }; return alHead(pr) }()
		nacc := xaListLen(accs)
		if ((pr == nil) || (nacc < 2) || (nacc > 4)) {
			return nil
		} else if alEq(mode, alSym("a")) {
			sp := func() any { if ((nacc == 2) || (nacc == 4)) { return xaAirOptLvFrSplitA(accs, hps, lp, iv, fx, nil, nil) }; return nil }()
			prs := func() any { if (pairp(sp) && (xaListLen(alHead(sp)) == xaListLen(alTail(sp)))) { return xaAirOptLvFrPairA(alHead(sp), alTail(sp), map[any]any{}, nil) }; return nil }()
			sc := func() any { if pairp(prs) { return xaAirOptLvFrScan(xaAirOptLvFrTrees(alSym("a"), prs, nil), nil, nil, nil, 0) }; return nil }()
			if (pairp(sc) &&
				(xaListLen(nth(0, sc)) >= 1) &&
				(xaListLen(nth(0, sc)) <= 5) &&
				(xaListLen(nth(1, sc)) <= 6)) {
				return xaAirOptLvFrEmit(fn, fx, lp, iv, alSym("a"), prs, alTail(pr), nth(0, sc), nth(1, sc), nacc)
			} else {
				return nil
			}
		} else {
			bs := xaAirOptLvFrMatchB(accs, hps, lp, iv, fx, nil)
			sc := func() any { if pairp(bs) { return xaAirOptLvFrScan(xaAirOptLvFrTrees(alSym("b"), bs, nil), nil, nil, nil, 0) }; return nil }()
			nlds := func() any { if pairp(sc) { return xaListLen(nth(0, sc)) }; return 0 }()
			noffs := func() any { if pairp(sc) { return xaAirOptLvFrNoffs(nth(0, sc), 0) }; return 0 }()
			if (pairp(sc) &&
				(alWrap((nlds + nth(3, sc))) > alWrap((noffs + nacc))) &&
				(nlds >= 1) &&
				(nlds <= 5) &&
				(xaListLen(nth(1, sc)) <= 4)) {
				return xaAirOptLvFrEmit(fn, fx, lp, iv, alSym("b"), bs, alTail(pr), nth(0, sc), nth(1, sc), nacc)
			} else {
				return nil
			}
		}
	}
}

// True when a cache `l.select` with condition `cond-op` and new/nil on true arm iff `arm-t` matches `ula` of `unm`.
func xaAirOptLvCacheSelMatchP(condOp any, armT any, fvOrNil any, unm any, ula any, fx any) any {
	uop := xaAirOptLoopDefOp(ula, fx)
	uas := xaAirOptLoopDefArgs(ula, fx)
	uv := []any{alSym("var"), unm}
	if (alEqual(uop, "l.select") && (xaListLen(uas) == 3) && alEqual(nth(0, uas), condOp)) {
		if alTruthy(armT) {
			return (alEqual(nth(2, uas), uv) && ((fvOrNil == nil) || alEqual(nth(1, uas), fvOrNil)))
		} else {
			return (alEqual(nth(1, uas), uv) && ((fvOrNil == nil) || alEqual(nth(2, uas), fvOrNil)))
		}
	} else if ((alEqual(uop, "l.fmin") || alEqual(uop, "l.fmax")) &&
		(xaListLen(uas) == 2) &&
		alEqual(nth(1, uas), uv) &&
		((fvOrNil == nil) || alEqual(nth(0, uas), fvOrNil)) &&
		alEqual(xaAirOptLoopDefOp(condOp, fx), "l.fcmp")) {
		fa := xaAirOptLoopDefArgs(condOp, fx)
		cc := func() any { if ((xaListLen(fa) == 3) && pairp(nth(0, fa)) && alEq(alHead(nth(0, fa)), alSym("imm-sym"))) { return alStr(nth(1, nth(0, fa))) }; return nil }()
		vop := func() any { if alEqual(uop, "l.fmin") { return "v.min" }; return "v.max" }()
		return ((alEqual(cc, "olt") || alEqual(cc, "ogt")) &&
			alEqual(xaAirOptLvMmDir(cc, nth(1, fa), nth(2, fa), nth(0, uas), uv, armT), alCons(vop, nil)))
	} else {
		return nil
	}
}

// True when `la` resets cache `cnm` (3 total uses) to `nil` on the exact min/max update condition of `uidx`.
func xaAirOptLvFmmCacheLaOkP(la any, cnm any, uidx int64, lp any, fx any) any {
	blocks := alVecRef(fx, 0)
	hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
	as := func() any { if alEqual(xaAirOptLoopDefOp(la, fx), "l.select") { return xaAirOptLoopDefArgs(la, fx) }; return nil }()
	cv := []any{alSym("var"), cnm}
	nlT := ((xaListLen(as) == 3) &&
		alEqual(nth(2, as), cv) &&
		alEqual(xaAirOptLoopDefOp(nth(1, as), fx), "h.const") &&
		alEqual(xaAirOptLoopDefArgs(nth(1, as), fx), []any{[]any{alSym("imm-nil")}}))
	nlF := ((xaListLen(as) == 3) &&
		alEqual(nth(1, as), cv) &&
		alEqual(xaAirOptLoopDefOp(nth(2, as), fx), "h.const") &&
		alEqual(xaAirOptLoopDefArgs(nth(2, as), fx), []any{[]any{alSym("imm-nil")}}))
	return alAnd(
		alOr(nlT, func() any { return nlF }),
		func() any {
			return alAnd(
				(xaAirOptLvVarUses(blocks, 0, alLen(blocks), cv, 0) == 3),
				func() any {
					return xaAirOptLvCacheSelMatchP(
						nth(0, as),
						nlT,
						nil,
						nth(0, nth(uidx, hps)),
						nth(uidx, alVecRef(lp, 6)),
						fx,
					)
				},
			)
		},
	)
}

// True when every `(cidx . uidx)` pair in `cidxs` targets a matched accumulator `uidx` in `items`.
func xaAirOptLvFmmCidxsOkP(cidxs any, items any) any {
	return alOr(
		(cidxs == nil),
		func() any {
			return alAnd(
				xaAirOptLvFmmHasUidxP(alTail(alHead(cidxs)), items),
				func() any {
					return xaAirOptLvFmmCidxsOkP(alTail(cidxs), items)
				},
			)
		},
	)
}

// True when accumulator index `uidx` appears in Family 5 `items`.
// local
func xaAirOptLvFmmHasUidxP(uidx int64, items any) any {
	return alAnd(
		pairp(items),
		func() any {
			return alOr(
				(nth(2, alHead(items)) == uidx),
				func() any {
					return xaAirOptLvFmmHasUidxP(uidx, alTail(items))
				},
			)
		},
	)
}

