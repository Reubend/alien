// [Alien pure view (go) | 217 fns, 0 structs | 0 effectful]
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

// local
func xaAirR9bmChk(r int64, m int64, lut int64, c int64, th int64, isUge any) any {
	if (r > m) {
		return true
	} else {
		want := (!((alShr(lut, r) & 1) == 0))
		u := (r ^ c)
		got := func() any { if alTruthy(isUge) { return (u >= th) }; return (u < th) }()
		if alEq(want, got) {
			return xaAirR9bmChk(alWrap((r + 1)), m, lut, c, th, isUge)
		} else {
			return nil
		}
	}
}

// local
func xaAirR9bmPop(r int64, m int64, lut int64, acc int64) int64 {
	if (r > m) {
		return acc
	} else {
		return xaAirR9bmPop(
			alWrap((r + 1)),
			m,
			lut,
			func() any { if (!((alShr(lut, r) & 1) == 0)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// local
func xaAirR9bmFindC(c int64, m int64, lut int64, pop int64) any {
	if (c > m) {
		return nil
	} else {
		thGe := alWrap((alWrap((m + 1)) - pop))
		if ((thGe >= 1) && (thGe <= m) && alTruthy(xaAirR9bmChk(0, m, lut, c, thGe, true))) {
			return []any{c, thGe, true}
		} else if ((pop >= 1) && (pop <= m) && alTruthy(xaAirR9bmChk(0, m, lut, c, pop, nil))) {
			return []any{c, pop, nil}
		} else {
			return xaAirR9bmFindC(alWrap((c + 1)), m, lut, pop)
		}
	}
}

// Returns `(cons nc add-is)` emitting either XOR-threshold (2-3 insts) or general shift-LUT (4 insts).
func xaAirR9bmEmit(x any, mAll int64, lut int64, vt any) any {
	pow2m1 := ((mAll >= 1) && (mAll <= 30) && ((mAll & alWrap((mAll + 1))) == 0))
	pop := func() any { if alTruthy(pow2m1) { return xaAirR9bmPop(0, mAll, lut, 0) }; return 0 }()
	hit := func() any { if (alTruthy(pow2m1) && (pop >= 1) && (pop <= mAll)) { return xaAirR9bmFindC(0, mAll, lut, pop) }; return nil }()
	n1 := xaAirOptLoopFreshBlk("_r7bm_i_", "", 0, vt, map[any]any{})
	tk1 := alPut(map[any]any{}, n1, true)
	if (!(hit == nil)) {
		c := nth(0, hit)
		th := nth(1, hit)
		isUge := nth(2, hit)
		cop := func() any { if alTruthy(isUge) { return "l.uge" }; return "l.ult" }()
		if (c == 0) {
			nc := xaAirOptLoopFreshBlk("_r7bm_c_", "", 0, vt, tk1)
			return alCons(nc, []any{
				xaAirMkInst(
					[]any{[]any{n1, "i64"}},
					"l.and",
					[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), mAll}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{nc, "b1"}},
					cop,
					[]any{[]any{alSym("var"), n1}, []any{alSym("imm-i"), th}},
					nil,
					nil,
					nil,
				),
			})
		} else {
			nx := xaAirOptLoopFreshBlk("_r7bm_x_", "", 0, vt, tk1)
			nc := xaAirOptLoopFreshBlk("_r7bm_c_", "", 0, vt, alPut(tk1, nx, true))
			return alCons(nc, []any{
				xaAirMkInst(
					[]any{[]any{n1, "i64"}},
					"l.and",
					[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), mAll}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{nx, "i64"}},
					"l.xor",
					[]any{[]any{alSym("var"), n1}, []any{alSym("imm-i"), c}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{nc, "b1"}},
					cop,
					[]any{[]any{alSym("var"), nx}, []any{alSym("imm-i"), th}},
					nil,
					nil,
					nil,
				),
			})
		}
	} else {
		n2 := xaAirOptLoopFreshBlk("_r7bm_s_", "", 0, vt, tk1)
		tk2 := alPut(tk1, n2, true)
		n3 := xaAirOptLoopFreshBlk("_r7bm_b_", "", 0, vt, tk2)
		tk3 := alPut(tk2, n3, true)
		nc := xaAirOptLoopFreshBlk("_r7bm_c_", "", 0, vt, tk3)
		return alCons(nc, []any{
			xaAirMkInst(
				[]any{[]any{n1, "i64"}},
				"l.and",
				[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), mAll}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{n2, "i64"}},
				"l.shr",
				[]any{[]any{alSym("imm-i"), lut}, []any{alSym("var"), n1}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{n3, "i64"}},
				"l.and",
				[]any{[]any{alSym("var"), n2}, []any{alSym("imm-i"), 1}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{nc, "b1"}},
				"l.ne",
				[]any{[]any{alSym("var"), n3}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			),
		})
	}
}

// local
func xaAirR9tdPureOpP(op any) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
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
		alEqual(op, "l.select"))
}

// local
func xaAirR9tdInstsOkP(iv []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		if (alTruthy(xaAirR9tdPureOpP(op)) && pairp(ds) && (alTail(ds) == nil)) {
			return xaAirR9tdInstsOkP(iv, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// local
func xaAirR9tdMarkExtArgs(as any, b int64, dbM any, extM any) any {
	if (as == nil) {
		return extM
	} else {
		a := alHead(as)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			db := alGet(dbM, xaAirVOpArg1(a))
			return xaAirR9tdMarkExtArgs(
				alTail(as),
				b,
				dbM,
				func() any { if ((!(db == nil)) && (!(db == b))) { return alPut(extM, db, true) }; return extM }(),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR9tdMarkExtArgs(xaAppendFast(xaAirVOpArg2(a), alTail(as)), b, dbM, extM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR9tdMarkExtArgs(alCons(nth(2, a), alTail(as)), b, dbM, extM)
		} else {
			return xaAirR9tdMarkExtArgs(alTail(as), b, dbM, extM)
		}
	}
}

// Mark defining blocks of any SSA names referenced inside fact S-exprs (`len-of`, `len-lin`, etc.) when `db != b`.
// local
func xaAirR9tdMarkExtFacts(stk any, b int64, dbM any, extM any) any {
	if (stk == nil) {
		return extM
	} else {
		x := alHead(stk)
		r := alTail(stk)
		if (stringp(x) || (symbolp(x) && (!(x == nil)))) {
			db := alGet(dbM, func() any { if stringp(x) { return x }; return alStr(x) }())
			return xaAirR9tdMarkExtFacts(
				r,
				b,
				dbM,
				func() any { if ((!(db == nil)) && (!(db == b))) { return alPut(extM, db, true) }; return extM }(),
			)
		} else if pairp(x) {
			return xaAirR9tdMarkExtFacts(alCons(alHead(x), alCons(alTail(x), r)), b, dbM, extM)
		} else {
			return xaAirR9tdMarkExtFacts(r, b, dbM, extM)
		}
	}
}

// Mark defining blocks of any SSA names referenced inside block-parameter facts of block `b`.
// local
func xaAirR9tdMarkExtPfacts(ps any, b int64, dbM any, extM any) any {
	if (ps == nil) {
		return extM
	} else {
		return xaAirR9tdMarkExtPfacts(
			alTail(ps),
			b,
			dbM,
			xaAirR9tdMarkExtFacts(xaAirVParamFacts(alHead(ps)), b, dbM, extM),
		)
	}
}

// local
func xaAirR9tdMarkExtIv(iv []any, i int64, n int64, b int64, dbM any, extM any) any {
	if (i >= n) {
		return extM
	} else {
		ins := alVecRef(iv, i)
		e1 := xaAirR9tdMarkExtArgs(xaAirInstArgs(ins), b, dbM, extM)
		e2 := xaAirR9tdMarkExtFacts(xaAirInstFacts(ins), b, dbM, e1)
		return xaAirR9tdMarkExtIv(iv, alWrap((i + 1)), n, b, dbM, e2)
	}
}

// local
func xaAirR9tdExtBlks(blks []any, b int64, nb int64, dbM any, extM any) any {
	if (b >= nb) {
		return extM
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		e0 := xaAirR9tdMarkExtPfacts(xaAirBlkParams(blk), b, dbM, extM)
		e1 := xaAirR9tdMarkExtIv(iv, 0, alLen(iv), b, dbM, e0)
		tm := xaAirBlkTerm(blk)
		e2 := func() any { if (tm == nil) { return e1 }; return xaAirR9tdMarkExtArgs(xaAirTermArgs(tm), b, dbM, e1) }()
		return xaAirR9tdExtBlks(blks, alWrap((b + 1)), nb, dbM, e2)
	}
}

// local
func xaAirR9tdRpoPos(rpo any, k int64, m any) any {
	if (rpo == nil) {
		return m
	} else {
		return xaAirR9tdRpoPos(alTail(rpo), alWrap((k + 1)), alPut(m, alHead(rpo), k))
	}
}

// local
func xaAirR9tdLhRefP(ref any, m int64, bi any, blks []any, rpM any) any {
	if (!(alEq(xaAirVOpTag(ref), alSym("blk-ref")))) {
		return nil
	} else {
		ti := alGet(bi, alStr(xaAirVOpArg1(ref)))
		return alAnd(
			(!(ti == nil)),
			func() any {
				return alAnd(
					(!(ti == m)),
					func() any {
						return alOr(
							xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, ti)), "loop-header"),
							func() any {
								return (alHas(rpM, ti) && alHas(rpM, m) && (alGet(rpM, ti) <= alGet(rpM, m)))
							},
						)
					},
				)
			},
		)
	}
}

// local
func xaAirR9tdTermOkP(tm any, m int64, bi any, blks []any, rpM any) any {
	if (tm == nil) {
		return nil
	} else {
		top := alStr(xaAirTermOp(tm))
		tas := xaAirTermArgs(tm)
		if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
			return xaAirR9tdLhRefP(nth(0, tas), m, bi, blks, rpM)
		} else if (alEqual(top, "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) {
			t1 := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			t2 := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			return alAnd(
				(!(t1 == nil)),
				func() any {
					return alAnd(
						(!(t2 == nil)),
						func() any {
							return alAnd(
								(!(t1 == m)),
								func() any {
									return alAnd(
										(!(t2 == m)),
										func() any {
											return alOr(
												xaAirR9tdLhRefP(nth(1, tas), m, bi, blks, rpM),
												func() any {
													return xaAirR9tdLhRefP(nth(2, tas), m, bi, blks, rpM)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		} else if alEqual(top, "ret") {
			return true
		} else {
			return nil
		}
	}
}

// True when no block parameter name in `ps` is referenced by any relational fact in `frefs`.
// local
func xaAirR9tdPsCleanP(ps any, frefs any) any {
	if (ps == nil) {
		return true
	} else if alHas(frefs, xaAirVParamName(alHead(ps))) {
		return nil
	} else {
		return xaAirR9tdPsCleanP(alTail(ps), frefs)
	}
}

// True when no single-dst instruction in `iv[i..n-1]` is referenced by any relational fact in `frefs`.
// local
func xaAirR9tdIvCleanP(iv []any, i int64, n int64, frefs any) any {
	if (i >= n) {
		return true
	} else {
		d := xaAirR4OneDst(alVecRef(iv, i))
		if ((!(d == nil)) && alHas(frefs, d)) {
			return nil
		} else {
			return xaAirR9tdIvCleanP(iv, alWrap((i + 1)), n, frefs)
		}
	}
}

// local
func xaAirR9tdBlkOkP(blks []any, b int64, bi any, pc any, it any, extM any, rpM any, frefs any) any {
	blk := alVecRef(blks, b)
	ats := xaAirBlkAttrs(blk)
	iv := xaAirBlkInsts(blk)
	ni := alLen(iv)
	bnm := alStr(xaAirBlkName(blk))
	pv := alGet(pc, b)
	return alAnd(
		(b > 0),
		func() any {
			return alAnd(
				(!(pv == nil)),
				func() any {
					return alAnd(
						(pv >= 2),
						func() any {
							return alAnd(
								(!(alHas(it, bnm))),
								func() any {
									return alAnd(
										(!(alHas(extM, b))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(ats, "cold")))),
												func() any {
													return alAnd(
														(!(alTruthy(xaAirVHasAttrP(ats, "pwf-cold")))),
														func() any {
															return alAnd(
																(!(alTruthy(xaAirVHasAttrP(ats, "handler")))),
																func() any {
																	return alAnd(
																		(!(alTruthy(xaAirVHasAttrP(ats, "loop-header")))),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaAirVHasAttrP(ats, "lv-avx2")))),
																				func() any {
																					return alAnd(
																						(!(alTruthy(xaAirVHasAttrP(ats, "lv-wdisp")))),
																						func() any {
																							return alAnd(
																								(!(alTruthy(xaAirVHasAttrP(ats, "lv-wfh")))),
																								func() any {
																									return alAnd(
																										(ni <= 3),
																										func() any {
																											return alAnd(
																												xaAirR9tdPsCleanP(xaAirBlkParams(blk), frefs),
																												func() any {
																													return alAnd(
																														xaAirR9tdIvCleanP(iv, 0, ni, frefs),
																														func() any {
																															return alAnd(
																																xaAirR9tdInstsOkP(iv, 0, ni),
																																func() any {
																																	return xaAirR9tdTermOkP(xaAirBlkTerm(blk), b, bi, blks, rpM)
																																},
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
}

// local
func xaAirR9tdCollectPreds(blks []any, p int64, nb int64, m int64, mnm string, np int64, bi any, acc any) any {
	if (p >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blks, p)
		ats := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		if ((!(p == m)) &&
			(!(tm == nil)) &&
			(!(alTruthy(xaAirVHasAttrP(ats, "cold")))) &&
			(!(alTruthy(xaAirVHasAttrP(ats, "pwf-cold")))) &&
			(!(alTruthy(xaAirVHasAttrP(ats, "handler")))) &&
			alEqual(alStr(xaAirTermOp(tm)), "jump") &&
			(xaListLen(xaAirTermArgs(tm)) == 1) &&
			alTruthy(func() any {
				ref := alHead(xaAirTermArgs(tm))
				return (alEq(xaAirVOpTag(ref), alSym("blk-ref")) &&
					alEqual(alStr(xaAirVOpArg1(ref)), mnm) &&
					(xaListLen(xaAirVOpArg2(ref)) == np))
			}())) {
			return xaAirR9tdCollectPreds(blks, alWrap((p + 1)), nb, m, mnm, np, bi, alCons(p, acc))
		} else {
			return xaAirR9tdCollectPreds(blks, alWrap((p + 1)), nb, m, mnm, np, bi, acc)
		}
	}
}

// local
func xaAirR9tdBindPs(ps any, args any, sub any) any {
	if ((ps == nil) || (args == nil)) {
		return sub
	} else {
		return xaAirR9tdBindPs(alTail(ps), alTail(args), alPut(sub, xaAirVParamName(alHead(ps)), alHead(args)))
	}
}

// local
func xaAirR9tdCloneIv(iv []any, i int64, n int64, pfx string, sub any, vt any, tk any, acc any) any {
	if (i >= n) {
		return []any{reverse(acc), sub, tk}
	} else {
		ins := alVecRef(iv, i)
		d0 := alHead(xaAirInstDsts(ins))
		dnm := xaAirVParamName(d0)
		op := alStr(xaAirInstOp(ins))
		nnm := xaAirOptLoopFreshBlk(pfx, dnm, 0, vt, tk)
		tk1 := alPut(tk, nnm, true)
		nas := xaAirOptSubstOps(xaAirInstArgs(ins), sub, nil)
		nats := func() any { if alEqual(op, "l.fix.word") { return xaAirInstAttrs(ins) }; return nil }()
		ni := xaAirMkInst([]any{[]any{nnm, xaAirVDstType(d0)}}, op, nas, nil, xaAirInstSrc(ins), nats)
		return xaAirR9tdCloneIv(
			iv,
			alWrap((i + 1)),
			n,
			pfx,
			alPut(sub, dnm, []any{alSym("var"), nnm}),
			vt,
			tk1,
			alCons(ni, acc),
		)
	}
}

// local
func xaAirR9tdDupPreds(preds any, blks []any, mblk any, vt any, tk any, edits any) any {
	if (preds == nil) {
		return alCons(edits, tk)
	} else {
		p := alHead(preds)
		pblk := alVecRef(blks, p)
		ptm := xaAirBlkTerm(pblk)
		jargs := xaAirVOpArg2(alHead(xaAirTermArgs(ptm)))
		sub0 := xaAirR9tdBindPs(xaAirBlkParams(mblk), jargs, map[any]any{})
		miv := xaAirBlkInsts(mblk)
		pfx := alCat("_r9td", alStr(p), "_")
		cl := xaAirR9tdCloneIv(miv, 0, alLen(miv), pfx, sub0, vt, tk, nil)
		cis := nth(0, cl)
		sub1 := nth(1, cl)
		tk1 := nth(2, cl)
		mtm := xaAirBlkTerm(mblk)
		ntm := xaAirMkTerm(
			xaAirTermOp(mtm),
			xaAirOptSubstOps(xaAirTermArgs(mtm), sub1, nil),
			xaAirTermSrc(mtm),
			xaAirTermAttrs(mtm),
		)
		piv := xaAirBlkInsts(pblk)
		niv := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(piv, 0, alLen(piv), nil)), cis))
		npblk := xaAirMkBlk(p, xaAirBlkName(pblk), xaAirBlkParams(pblk), niv, ntm, xaAirBlkAttrs(pblk))
		return xaAirR9tdDupPreds(alTail(preds), blks, mblk, vt, tk1, alPut(edits, p, npblk))
	}
}

// local
func xaAirR9tdFind(blks []any, b int64, nb int64, bi any, pc any, it any, extM any, rpM any, frefs any) any {
	if (b >= nb) {
		return nil
	} else if (!(alTruthy(xaAirR9tdBlkOkP(blks, b, bi, pc, it, extM, rpM, frefs)))) {
		return xaAirR9tdFind(blks, alWrap((b + 1)), nb, bi, pc, it, extM, rpM, frefs)
	} else {
		mblk := alVecRef(blks, b)
		mnm := alStr(xaAirBlkName(mblk))
		np := xaListLen(xaAirBlkParams(mblk))
		preds := xaAirR9tdCollectPreds(blks, 0, nb, b, mnm, np, bi, nil)
		k := xaListLen(preds)
		if ((k >= 2) && (k <= 36)) {
			return []any{b, preds}
		} else {
			return xaAirR9tdFind(blks, alWrap((b + 1)), nb, bi, pc, it, extM, rpM, frefs)
		}
	}
}

// local
func xaAirR9tdRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 4) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			rpM := xaAirR9tdRpoPos(rpo, 0, map[any]any{})
			pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
			extM := xaAirR9tdExtBlks(blks, 0, nb, dbM, map[any]any{})
			frefs := xaAirUivFactRefs(fn, blks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			hit := xaAirR9tdFind(blks, 1, nb, bi, pc, it, extM, rpM, frefs)
			if (hit == nil) {
				return fn
			} else {
				m := nth(0, hit)
				preds := nth(1, hit)
				mblk := alVecRef(blks, m)
				dr := xaAirR9tdDupPreds(preds, blks, mblk, vt, map[any]any{}, map[any]any{})
				nblks := xaAirR2ApplyEdits(blks, 0, nb, alHead(dr), nil)
				f1 := xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, nblks)))
				return xaAirR9tdRounds(f1, alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR9TailDupFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f1 := xaAirR9tdRounds(fn, 4)
		if alEq(f1, fn) {
			return fn
		} else {
			__th_1 := f1
			__th_2 := xaAirOptR5UntagAffineFn(__th_1)
			__th_3 := xaAirOptR4I32Sar3Fn(__th_2)
			__th_4 := xaAirOptR5CastAddrFn(__th_3)
			return xaAirOptLCfgDce(__th_4)
		}
	}
}

// local
func xaAirR9umSimpleLeafP(node any) any {
	return (alEq(alHead(node), alSym("imm")) || alEq(alHead(node), alSym("shl")))
}

// local
func xaAirR9umSimpleNodeP(node any) any {
	if alEq(alHead(node), alSym("imm")) {
		return true
	} else if alEq(alHead(node), alSym("shl")) {
		return true
	} else if alEq(alHead(node), alSym("bin")) {
		return alAnd(
			xaAirR9umSimpleLeafP(nth(2, node)),
			func() any {
				return xaAirR9umSimpleLeafP(nth(3, node))
			},
		)
	} else {
		return nil
	}
}

// local
func xaAirR9umArgOkP(a any, swM any, utM any) any {
	tg := xaAirVOpTag(a)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(a)
		return alAnd(xaAirS3FixnumP(k), func() any { return ((k & 7) == 0) })
	} else if alEq(tg, alSym("var")) {
		v := xaAirVOpArg1(a)
		w := alGet(swM, v)
		nd := alGet(utM, v)
		return alAnd(
			(!(w == nil)),
			func() any {
				return alAnd(
					(w <= 56),
					func() any {
						return alAnd((!(nd == nil)), func() any { return xaAirR9umSimpleNodeP(nd) })
					},
				)
			},
		)
	} else {
		return nil
	}
}

// local
func xaAirR9umEmitLeaf(node any, vt any, tk any) any {
	if alEq(alHead(node), alSym("imm")) {
		return []any{[]any{alSym("imm-i"), nth(1, node)}, nil, tk}
	} else {
		x := nth(1, node)
		k := nth(2, node)
		if (k == 3) {
			return []any{[]any{alSym("var"), x}, nil, tk}
		} else {
			nv := xaAirOptLoopFreshBlk("_r9um_s_", "", 0, vt, tk)
			ins := xaAirMkInst(
				[]any{[]any{nv, "i64"}},
				"l.shl",
				[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), alWrap((k - 3))}},
				nil,
				nil,
				nil,
			)
			return []any{[]any{alSym("var"), nv}, []any{ins}, alPut(tk, nv, true)}
		}
	}
}

// local
func xaAirR9umEmitArg(a any, utM any, vt any, tk any) any {
	if alEq(xaAirVOpTag(a), alSym("imm-i")) {
		return []any{[]any{alSym("imm-i"), alDiv(xaAirVOpArg1(a), 8)}, nil, tk}
	} else {
		nd := alGet(utM, xaAirVOpArg1(a))
		if (!(alEq(alHead(nd), alSym("bin")))) {
			return xaAirR9umEmitLeaf(nd, vt, tk)
		} else {
			e0 := xaAirR9umEmitLeaf(nth(2, nd), vt, tk)
			e1 := xaAirR9umEmitLeaf(nth(3, nd), vt, nth(2, e0))
			nv := xaAirOptLoopFreshBlk("_r9um_b_", "", 0, vt, nth(2, e1))
			ins := xaAirMkInst([]any{[]any{nv, "i64"}}, nth(1, nd), []any{nth(0, e0), nth(0, e1)}, nil, nil, nil)
			return []any{
				[]any{alSym("var"), nv},
				xaAppendFast(nth(1, e0), xaAppendFast(nth(1, e1), []any{ins})),
				alPut(nth(2, e1), nv, true),
			}
		}
	}
}

// local
func xaAirR9umArgUsesP(as any, pnm string) any {
	if (as == nil) {
		return nil
	} else {
		a := alHead(as)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) {
			return true
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR9umArgUsesP(xaAppendFast(xaAirVOpArg2(a), alTail(as)), pnm)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR9umArgUsesP(alCons(nth(2, a), alTail(as)), pnm)
		} else {
			return xaAirR9umArgUsesP(alTail(as), pnm)
		}
	}
}

// Scan all uses of `pnm`: returns `(list ok sar-cnt cold-blks-map)`.
// local
func xaAirR9umScanUsesIv(iv []any, i int64, n int64, b int64, coldP any, pnm string, sc int64, cbM any, frefs any) any {
	if (i >= n) {
		return []any{true, sc, cbM}
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		if (!(alTruthy(xaAirR9umArgUsesP(as, pnm)))) {
			return xaAirR9umScanUsesIv(iv, alWrap((i + 1)), n, b, coldP, pnm, sc, cbM, frefs)
		} else {
			op := alStr(xaAirInstOp(ins))
			d := xaAirR4OneDst(ins)
			if (alEqual(op, "l.sar") &&
				(xaListLen(as) == 2) &&
				(!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				(!(alHas(frefs, d))) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), pnm) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
				return xaAirR9umScanUsesIv(iv, alWrap((i + 1)), n, b, coldP, pnm, alWrap((sc + 1)), cbM, frefs)
			} else if (alTruthy(coldP) &&
				(!(alEqual(op, "l.sar") &&
					(xaListLen(as) == 2) &&
					(!(d == nil)) &&
					(xaAirInstFacts(ins) == nil) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, as)), pnm) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 3)))) {
				return xaAirR9umScanUsesIv(iv, alWrap((i + 1)), n, b, coldP, pnm, sc, alPut(cbM, b, true), frefs)
			} else {
				return []any{nil, 0, cbM}
			}
		}
	}
}

// local
func xaAirR9umScanUsesBlks(blks []any, b int64, nb int64, pnm string, sc int64, cbM any, frefs any) any {
	if (b >= nb) {
		return []any{true, sc, cbM}
	} else {
		blk := alVecRef(blks, b)
		ats := xaAirBlkAttrs(blk)
		coldP := alOr(xaAirVHasAttrP(ats, "cold"), func() any { return xaAirVHasAttrP(ats, "pwf-cold") })
		iv := xaAirBlkInsts(blk)
		r := xaAirR9umScanUsesIv(iv, 0, alLen(iv), b, coldP, pnm, sc, cbM, frefs)
		if (!(alTruthy(nth(0, r)))) {
			return r
		} else {
			tm := xaAirBlkTerm(blk)
			tHit := alAnd((!(tm == nil)), func() any { return xaAirR9umArgUsesP(xaAirTermArgs(tm), pnm) })
			if (alTruthy(tHit) && (!alTruthy(coldP))) {
				return []any{nil, 0, cbM}
			} else {
				return xaAirR9umScanUsesBlks(
					blks,
					alWrap((b + 1)),
					nb,
					pnm,
					nth(1, r),
					func() any { if alTruthy(tHit) { return alPut(nth(2, r), b, true) }; return nth(2, r) }(),
					frefs,
				)
			}
		}
	}
}

// local
func xaAirR9umCheckRef(ref any, mnm string, pidx int64, swM any, utM any, ec int64) int64 {
	if (alEq(xaAirVOpTag(ref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(ref)), mnm)) {
		jargs := xaAirVOpArg2(ref)
		if ((pidx < xaListLen(jargs)) && alTruthy(xaAirR9umArgOkP(nth(pidx, jargs), swM, utM))) {
			return alWrap((ec + 1))
		} else {
			return -1
		}
	} else {
		return ec
	}
}

// local
func xaAirR9umRefsBlkP(as any, mnm string) any {
	if (as == nil) {
		return nil
	} else {
		a := alHead(as)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), mnm)) {
			return true
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR9umRefsBlkP(alCons(nth(2, a), alTail(as)), mnm)
		} else {
			return xaAirR9umRefsBlkP(alTail(as), mnm)
		}
	}
}

// Check ALL incoming edges to `mnm` across `blks`: returns edge count (> 0) if all OK, else -1.
// Rejects self-edges (`b == mb`) and any non-jump/br terminator that mentions `mnm`.
// local
func xaAirR9umCheckEdges(blks []any, b int64, nb int64, mb int64, mnm string, pidx int64, swM any, utM any, ec int64) int64 {
	if (b >= nb) {
		return ec
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR9umCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, swM, utM, ec)
		} else {
			top := alStr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			if ((b == mb) && alTruthy(xaAirR9umRefsBlkP(tas, mnm))) {
				return -1
			} else if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
				e1 := xaAirR9umCheckRef(nth(0, tas), mnm, pidx, swM, utM, ec)
				if (e1 < 0) {
					return -1
				} else {
					return xaAirR9umCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, swM, utM, e1)
				}
			} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
				e1 := xaAirR9umCheckRef(nth(1, tas), mnm, pidx, swM, utM, ec)
				e2 := func() any { if (e1 < 0) { return -1 }; return xaAirR9umCheckRef(nth(2, tas), mnm, pidx, swM, utM, e1) }()
				if (e2 < 0) {
					return -1
				} else {
					return xaAirR9umCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, swM, utM, e2)
				}
			} else if alTruthy(xaAirR9umRefsBlkP(tas, mnm)) {
				return -1
			} else {
				return xaAirR9umCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, swM, utM, ec)
			}
		}
	}
}

// local
func xaAirR9umFindParam(ps any, idx int64, b int64, mnm string, blks []any, nb int64, swM any, utM any, frefs any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		pfs := xaAirVParamFacts(p)
		if (alEqual(pty, "i64") && (pfs == nil) && (!(alHas(frefs, pnm)))) {
			ec := xaAirR9umCheckEdges(blks, 0, nb, b, mnm, idx, swM, utM, 0)
			if (ec >= 2) {
				ur := xaAirR9umScanUsesBlks(blks, 0, nb, pnm, 0, map[any]any{}, frefs)
				if (alTruthy(nth(0, ur)) && (nth(1, ur) >= 1)) {
					return []any{b, mnm, idx, pnm, nth(2, ur)}
				} else {
					return xaAirR9umFindParam(alTail(ps), alWrap((idx + 1)), b, mnm, blks, nb, swM, utM, frefs)
				}
			} else {
				return xaAirR9umFindParam(alTail(ps), alWrap((idx + 1)), b, mnm, blks, nb, swM, utM, frefs)
			}
		} else {
			return xaAirR9umFindParam(alTail(ps), alWrap((idx + 1)), b, mnm, blks, nb, swM, utM, frefs)
		}
	}
}

// local
func xaAirR9umFind(blks []any, b int64, nb int64, pc any, it any, swM any, utM any, frefs any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		ats := xaAirBlkAttrs(blk)
		bnm := alStr(xaAirBlkName(blk))
		pv := alGet(pc, b)
		if ((b > 0) &&
			(!(pv == nil)) &&
			(pv >= 2) &&
			(!(alHas(it, bnm))) &&
			(!(alTruthy(xaAirVHasAttrP(ats, "handler")))) &&
			(!(alTruthy(xaAirVHasAttrP(ats, "loop-header")))) &&
			pairp(xaAirBlkParams(blk))) {
			hit := xaAirR9umFindParam(xaAirBlkParams(blk), 0, b, bnm, blks, nb, swM, utM, frefs)
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR9umFind(blks, alWrap((b + 1)), nb, pc, it, swM, utM, frefs)
			}
		} else {
			return xaAirR9umFind(blks, alWrap((b + 1)), nb, pc, it, swM, utM, frefs)
		}
	}
}

// local
func xaAirR9umSetNth(xs any, i int64, nv any, k int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirR9umSetNth(
			alTail(xs),
			i,
			nv,
			alWrap((k + 1)),
			alCons(func() any { if (k == i) { return nv }; return alHead(xs) }(), acc),
		)
	}
}

// local
func xaAirR9umRwRef(ref any, mnm string, pidx int64, utM any, vt any, tk any) any {
	if (alEq(xaAirVOpTag(ref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(ref)), mnm)) {
		jargs := xaAirVOpArg2(ref)
		em := xaAirR9umEmitArg(nth(pidx, jargs), utM, vt, tk)
		nj := xaAirR9umSetNth(jargs, pidx, nth(0, em), 0, nil)
		return []any{[]any{alSym("blk-ref"), xaAirVOpArg1(ref), nj}, nth(1, em), nth(2, em)}
	} else {
		return []any{ref, nil, tk}
	}
}

// local
func xaAirR9umRwSarIv(iv []any, i int64, n int64, pnm string, subM any, acc any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), subM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), pnm) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR9umRwSarIv(iv, alWrap((i + 1)), n, pnm, alPut(subM, d, []any{alSym("var"), pnm}), acc)
		} else {
			return xaAirR9umRwSarIv(iv, alWrap((i + 1)), n, pnm, subM, alCons(ins, acc))
		}
	}
}

// local
func xaAirR9umRwBlks(blks []any, b int64, nb int64, mnm string, pidx int64, pnm string, cbM any, utM any, vt any, tk any, subM any, acc any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), subM)
	} else {
		blk := alVecRef(blks, b)
		iv0 := xaAirBlkInsts(blk)
		sr := xaAirR9umRwSarIv(iv0, 0, alLen(iv0), pnm, subM, nil)
		iv1 := alHead(sr)
		sub1 := alTail(sr)
		tm0 := xaAirBlkTerm(blk)
		er := func() any {
			if (tm0 == nil) {
				return []any{tm0, nil, tk}
			} else {
				top := alStr(xaAirTermOp(tm0))
				tas := xaAirTermArgs(tm0)
				if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
					r0 := xaAirR9umRwRef(nth(0, tas), mnm, pidx, utM, vt, tk)
					return []any{
						xaAirMkTerm(top, []any{nth(0, r0)}, xaAirTermSrc(tm0), xaAirTermAttrs(tm0)),
						nth(1, r0),
						nth(2, r0),
					}
				} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
					r1 := xaAirR9umRwRef(nth(1, tas), mnm, pidx, utM, vt, tk)
					r2 := xaAirR9umRwRef(nth(2, tas), mnm, pidx, utM, vt, nth(2, r1))
					return []any{
						xaAirMkTerm(
							top,
							[]any{nth(0, tas), nth(0, r1), nth(0, r2)},
							xaAirTermSrc(tm0),
							xaAirTermAttrs(tm0),
						),
						xaAppendFast(nth(1, r1), nth(1, r2)),
						nth(2, r2),
					}
				} else {
					return []any{tm0, nil, tk}
				}
			}
		}()
		tm1 := nth(0, er)
		addEnd := nth(1, er)
		tk1 := nth(2, er)
		iv2 := func() any { if (addEnd == nil) { return iv1 }; return xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0, alLen(iv1), nil)), addEnd)) }()
		if (!(alHas(cbM, b))) {
			return xaAirR9umRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				mnm,
				pidx,
				pnm,
				cbM,
				utM,
				vt,
				tk1,
				sub1,
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv2, tm1, xaAirBlkAttrs(blk)), acc),
			)
		} else {
			rt := xaAirOptLoopFreshBlk("_r9um_rt_", "", 0, vt, tk1)
			tk2 := alPut(tk1, rt, true)
			csub := alPut(map[any]any{}, pnm, []any{alSym("var"), rt})
			rti := xaAirMkInst(
				[]any{[]any{rt, "i64"}},
				"l.shl",
				[]any{[]any{alSym("var"), pnm}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			iv3 := xaAirR2rlSubInsts(iv2, csub)
			iv4 := xaAirListToVec(alCons(rti, reverse(xaAirOptGvnPrefix(iv3, 0, alLen(iv3), nil))))
			tm2 := func() any {
				if (tm1 == nil) {
					return nil
				} else {
					return xaAirMkTerm(
						xaAirTermOp(tm1),
						xaAirOptSubstOps(xaAirTermArgs(tm1), csub, nil),
						xaAirTermSrc(tm1),
						xaAirTermAttrs(tm1),
					)
				}
			}()
			return xaAirR9umRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				mnm,
				pidx,
				pnm,
				cbM,
				utM,
				vt,
				tk2,
				sub1,
				alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv4, tm2, xaAirBlkAttrs(blk)), acc),
			)
		}
	}
}

// local
func xaAirR9umRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				sc := xaAirR5uaScanRpo(rpo, blks, vt, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
				swM := nth(0, sc)
				utM := nth(1, sc)
				frefs := xaAirUivFactRefs(fn, blks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
				hit := xaAirR9umFind(blks, 1, nb, pc, it, swM, utM, frefs)
				if (hit == nil) {
					return fn
				} else {
					mnm := nth(1, hit)
					pidx := nth(2, hit)
					pnm := nth(3, hit)
					cbM := nth(4, hit)
					rr := xaAirR9umRwBlks(blks, 0, nb, mnm, pidx, pnm, cbM, utM, vt, map[any]any{}, map[any]any{}, nil)
					b1 := alHead(rr)
					subM := alTail(rr)
					b2 := func() any { if (alLen(subM) == 0) { return b1 }; return xaAirR5SubBlks(b1, 0, nb, subM, nil) }()
					f1 := xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2)))
					return xaAirR9umRounds(f1, alWrap((rem - 1)))
				}
			}
		}
	}
}

func xaAirOptR9UntagMparamFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR9umRounds(fn, 6)
	}
}

// local
func xaAirR9lfScanAddIv(iv []any, i int64, n int64, am any) any {
	if (i >= n) {
		return am
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) && alEqual(op, "l.add") && (xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			k := func() any {
				if (alEq(xaAirVOpTag(a0), alSym("var")) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1)))) {
					return xaAirVOpArg1(a1)
				} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
					alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0)))) {
					return xaAirVOpArg1(a0)
				} else {
					return 0
				}
			}()
			return xaAirR9lfScanAddIv(
				iv,
				alWrap((i + 1)),
				n,
				func() any { if ((!(k == 0)) && (k >= -268435456) && (k <= 268435455)) { return alPut(am, d, k) }; return am }(),
			)
		} else {
			return xaAirR9lfScanAddIv(iv, alWrap((i + 1)), n, am)
		}
	}
}

// local
func xaAirR9lfScanAddBlks(blks []any, b int64, nb int64, am any) any {
	if (b >= nb) {
		return am
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR9lfScanAddBlks(blks, alWrap((b + 1)), nb, xaAirR9lfScanAddIv(iv, 0, alLen(iv), am))
	}
}

// local
func xaAirR9lfFind(blks []any, b int64, nb int64, bi any, pc any, it any, ucM any, am any, frefs any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		bats := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) ||
			alTruthy(xaAirVHasAttrP(bats, "cold")) ||
			alTruthy(xaAirVHasAttrP(bats, "pwf-cold")) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(xaAirTermArgs(tm)) == 3))) {
			return xaAirR9lfFind(blks, alWrap((b + 1)), nb, bi, pc, it, ucM, am, frefs)
		} else {
			tas := xaAirTermArgs(tm)
			tr := nth(1, tas)
			fr := nth(2, tas)
			if (!(alEq(xaAirVOpTag(tr), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(fr), alSym("blk-ref")) &&
				(xaListLen(xaAirVOpArg2(tr)) == 1) &&
				(xaAirVOpArg2(fr) == nil))) {
				return xaAirR9lfFind(blks, alWrap((b + 1)), nb, bi, pc, it, ucM, am, frefs)
			} else {
				idxOp := alHead(xaAirVOpArg2(tr))
				fnm := alStr(xaAirVOpArg1(tr))
				snm := alStr(xaAirVOpArg1(fr))
				fi := alGet(bi, fnm)
				si := alGet(bi, snm)
				if ((!(alEq(xaAirVOpTag(idxOp), alSym("var")))) ||
					(!(alHas(am, xaAirVOpArg1(idxOp)))) ||
					(fi == nil) ||
					(si == nil) ||
					(!(si == alWrap((b + 1)))) ||
					(!(fi == alWrap((b + 2)))) ||
					(!(alEqual(alGet(pc, fi), 2))) ||
					(!(alEqual(alGet(pc, si), 1))) ||
					alHas(it, fnm) ||
					alHas(it, snm)) {
					return xaAirR9lfFind(blks, alWrap((b + 1)), nb, bi, pc, it, ucM, am, frefs)
				} else {
					fblk := alVecRef(blks, fi)
					sblk := alVecRef(blks, si)
					fats := xaAirBlkAttrs(fblk)
					sats := xaAirBlkAttrs(sblk)
					fps := xaAirBlkParams(fblk)
					fiv := xaAirBlkInsts(fblk)
					stm := xaAirBlkTerm(sblk)
					if (alTruthy(xaAirVHasAttrP(sats, "cold")) &&
						(!(alTruthy(xaAirVHasAttrP(fats, "cold")))) &&
						(!(alTruthy(xaAirVHasAttrP(fats, "pwf-cold")))) &&
						(!(alTruthy(xaAirVHasAttrP(fats, "loop-header")))) &&
						(!(alTruthy(xaAirVHasAttrP(fats, "handler")))) &&
						(!(alTruthy(xaAirVHasAttrP(fats, "lv-avx2")))) &&
						(!(alTruthy(xaAirVHasAttrP(fats, "lv-wdisp")))) &&
						(!(alTruthy(xaAirVHasAttrP(fats, "lv-wfh")))) &&
						(!(alTruthy(xaAirVHasAttrP(sats, "handler")))) &&
						(xaListLen(fps) == 1) &&
						alEqual(alStr(xaAirVParamType(alHead(fps))), "i64") &&
						(xaAirVParamFacts(alHead(fps)) == nil) &&
						(!(alHas(frefs, xaAirVParamName(alHead(fps))))) &&
						(alLen(fiv) >= 1) &&
						(!(stm == nil)) &&
						alEqual(alStr(xaAirTermOp(stm)), "br") &&
						(xaListLen(xaAirTermArgs(stm)) == 3) &&
						alTruthy(func() any {
							str1 := nth(1, xaAirTermArgs(stm))
							str2 := nth(2, xaAirTermArgs(stm))
							return (alEq(xaAirVOpTag(str1), alSym("blk-ref")) &&
								alEqual(alStr(xaAirVOpArg1(str1)), fnm) &&
								(xaListLen(xaAirVOpArg2(str1)) == 1) &&
								(!(alEq(xaAirVOpTag(str2), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(str2)), fnm))))
						}()) &&
						alTruthy(func() any {
							pnm := xaAirVParamName(alHead(fps))
							ld := alVecRef(fiv, 0)
							las := xaAirInstArgs(ld)
							ldst := xaAirR4OneDst(ld)
							return alAnd(
								(!(ldst == nil)),
								func() any {
									return alAnd(
										(xaAirInstFacts(ld) == nil),
										func() any {
											return alAnd(
												alEqual(alStr(xaAirInstOp(ld)), "l.loadx"),
												func() any {
													return alAnd(
														(xaListLen(las) == 5),
														func() any {
															return alAnd(
																alEqual(alGet(ucM, pnm), 1),
																func() any {
																	return alAnd(
																		alEq(xaAirVOpTag(nth(2, las)), alSym("var")),
																		func() any {
																			return alAnd(
																				alEqual(xaAirVOpArg1(nth(2, las)), pnm),
																				func() any {
																					return alAnd(
																						(!(alEq(xaAirVOpTag(nth(1, las)), alSym("var")) && alEqual(xaAirVOpArg1(nth(1, las)), pnm))),
																						func() any {
																							return alAnd(
																								alEq(xaAirVOpTag(nth(3, las)), alSym("imm-i")),
																								func() any {
																									return alAnd(
																										alEq(xaAirVOpTag(nth(4, las)), alSym("imm-i")),
																										func() any {
																											return func() any {
																												sc := xaAirVOpArg1(nth(3, las))
																												d0 := xaAirVOpArg1(nth(4, las))
																												k := alGet(am, xaAirVOpArg1(idxOp))
																												d2 := alWrap((d0 + alWrap((k * sc))))
																												return (((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)) &&
																													(d2 >= -2147483648) &&
																													(d2 <= 2147483647))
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
												},
											)
										},
									)
								},
							)
						}())) {
						ld := alVecRef(fiv, 0)
						ldst := xaAirR4OneDst(ld)
						hasSx := alAnd(
							(alLen(fiv) >= 2),
							func() any {
								return alAnd(
									alEqual(alGet(ucM, ldst), 1),
									func() any {
										return alAnd(
											(!(alHas(frefs, ldst))),
											func() any {
												return func() any {
													s1 := alVecRef(fiv, 1)
													sas := xaAirInstArgs(s1)
													return ((!(xaAirR4OneDst(s1) == nil)) &&
														(xaAirInstFacts(s1) == nil) &&
														(alEqual(alStr(xaAirInstOp(s1)), "l.sext") || alEqual(alStr(xaAirInstOp(s1)), "l.zext")) &&
														(xaListLen(sas) == 2) &&
														alEq(xaAirVOpTag(nth(1, sas)), alSym("var")) &&
														alEqual(xaAirVOpArg1(nth(1, sas)), ldst))
												}()
											},
										)
									},
								)
							},
						)
						return []any{b, fi, si, idxOp, hasSx}
					} else {
						return xaAirR9lfFind(blks, alWrap((b + 1)), nb, bi, pc, it, ucM, am, frefs)
					}
				}
			}
		}
	}
}

// local
func xaAirR9lfRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
			am := xaAirR9lfScanAddBlks(blks, 0, nb, map[any]any{})
			frefs := xaAirUivFactRefs(fn, blks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			hit := xaAirR9lfFind(blks, 0, nb, bi, pc, it, ucM, am, frefs)
			if (hit == nil) {
				return fn
			} else {
				b := nth(0, hit)
				fi := nth(1, hit)
				si := nth(2, hit)
				idxOp := nth(3, hit)
				hasSx := nth(4, hit)
				bblk := alVecRef(blks, b)
				fblk := alVecRef(blks, fi)
				sblk := alVecRef(blks, si)
				fnm := alStr(xaAirBlkName(fblk))
				fiv := xaAirBlkInsts(fblk)
				ld := alVecRef(fiv, 0)
				ld0 := alHead(xaAirInstDsts(ld))
				vty0 := xaAirVDstType(ld0)
				las := xaAirInstArgs(ld)
				sx := func() any { if alTruthy(hasSx) { return alVecRef(fiv, 1) }; return nil }()
				outD0 := func() any { if alTruthy(hasSx) { return alHead(xaAirInstDsts(sx)) }; return ld0 }()
				outNm := xaAirVParamName(outD0)
				outTy := xaAirVDstType(outD0)
				stm := xaAirBlkTerm(sblk)
				stas := xaAirTermArgs(stm)
				idx2Op := alHead(xaAirVOpArg2(nth(1, stas)))
				btm := xaAirBlkTerm(bblk)
				btas := xaAirTermArgs(btm)
				ffnm := xaAirOptLoopFreshBlk("_r9lf_f_", fnm, 0, bi, map[any]any{})
				sonm := xaAirOptLoopFreshBlk("_r9lf_s_", fnm, 0, bi, alPut(map[any]any{}, ffnm, true))
				vf := xaAirOptLoopFreshBlk("_r9lv_f_", "", 0, vt, map[any]any{})
				tk1 := alPut(map[any]any{}, vf, true)
				vs := xaAirOptLoopFreshBlk("_r9lv_s_", "", 0, vt, tk1)
				tk2 := alPut(tk1, vs, true)
				xf := func() any { if alTruthy(hasSx) { return xaAirOptLoopFreshBlk("_r9lx_f_", "", 0, vt, tk2) }; return vf }()
				tk3 := func() any { if alTruthy(hasSx) { return alPut(tk2, xf, true) }; return tk2 }()
				xs := func() any { if alTruthy(hasSx) { return xaAirOptLoopFreshBlk("_r9lx_s_", "", 0, vt, tk3) }; return vs }()
				ldf := xaAirMkInst(
					[]any{[]any{vf, vty0}},
					"l.loadx",
					[]any{nth(0, las), nth(1, las), idxOp, nth(3, las), nth(4, las)},
					nil,
					xaAirInstSrc(ld),
					xaAirInstAttrs(ld),
				)
				lds := xaAirMkInst(
					[]any{[]any{vs, vty0}},
					"l.loadx",
					[]any{nth(0, las), nth(1, las), idx2Op, nth(3, las), nth(4, las)},
					nil,
					xaAirInstSrc(ld),
					xaAirInstAttrs(ld),
				)
				ffIs := func() any {
					if alTruthy(hasSx) {
						return []any{
							ldf,
							xaAirMkInst(
								[]any{[]any{xf, outTy}},
								xaAirInstOp(sx),
								[]any{nth(0, xaAirInstArgs(sx)), []any{alSym("var"), vf}},
								nil,
								xaAirInstSrc(sx),
								xaAirInstAttrs(sx),
							),
						}
					} else {
						return []any{ldf}
					}
				}()
				soIs := func() any {
					if alTruthy(hasSx) {
						return []any{
							lds,
							xaAirMkInst(
								[]any{[]any{xs, outTy}},
								xaAirInstOp(sx),
								[]any{nth(0, xaAirInstArgs(sx)), []any{alSym("var"), vs}},
								nil,
								xaAirInstSrc(sx),
								xaAirInstAttrs(sx),
							),
						}
					} else {
						return []any{lds}
					}
				}()
				nbtm := xaAirMkTerm(
					"br",
					[]any{nth(0, btas), []any{alSym("blk-ref"), ffnm, nil}, nth(2, btas)},
					xaAirTermSrc(btm),
					xaAirTermAttrs(btm),
				)
				nstm := xaAirMkTerm(
					"br",
					[]any{nth(0, stas), []any{alSym("blk-ref"), sonm, nil}, nth(2, stas)},
					xaAirTermSrc(stm),
					xaAirTermAttrs(stm),
				)
				nbblk := xaAirMkBlk(
					b,
					xaAirBlkName(bblk),
					xaAirBlkParams(bblk),
					xaAirBlkInsts(bblk),
					nbtm,
					xaAirBlkAttrs(bblk),
				)
				nsblk := xaAirMkBlk(
					nb,
					xaAirBlkName(sblk),
					xaAirBlkParams(sblk),
					xaAirBlkInsts(sblk),
					nstm,
					xaAirBlkAttrs(sblk),
				)
				dropK := func() any { if alTruthy(hasSx) { return 2 }; return 1 }()
				nfiv := xaAirListToVec(reverse(xaAirOptGvnPrefix(fiv, dropK, alLen(fiv), nil)))
				nfblk := xaAirMkBlk(
					fi,
					xaAirBlkName(fblk),
					[]any{[]any{outNm, outTy, nil}},
					nfiv,
					xaAirBlkTerm(fblk),
					xaAirBlkAttrs(fblk),
				)
				ffblk := xaAirMkBlk(
					si,
					ffnm,
					nil,
					xaAirListToVec(ffIs),
					xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), fnm, []any{[]any{alSym("var"), xf}}}},
						xaAirInstSrc(ld),
						nil,
					),
					nil,
				)
				soblk := xaAirMkBlk(
					alWrap((nb + 1)),
					sonm,
					nil,
					xaAirListToVec(soIs),
					xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), fnm, []any{[]any{alSym("var"), xs}}}},
						xaAirInstSrc(ld),
						nil,
					),
					xaAirBlkAttrs(sblk),
				)
				eds := alPut(alPut(alPut(map[any]any{}, b, nbblk), fi, nfblk), si, ffblk)
				b1 := xaAirR2ApplyEdits(blks, 0, nb, eds, nil)
				b2 := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(b1, 0, nb, nil)), []any{nsblk, soblk}))
				return xaAirR9lfRounds(xaAirOptRebuildFn(fn, b2), alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR9LoadxFastFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR9lfRounds(fn, 64)
	}
}

// local
func xaAirR9alEscOps(ops any, skip0 any, m any) any {
	if (ops == nil) {
		return m
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alTruthy(skip0) {
			return xaAirR9alEscOps(alTail(ops), nil, m)
		} else if alEq(tg, alSym("imm-sym")) {
			s := alStr(xaAirVOpArg1(a))
			pt := xaAirWproofPartner(s)
			m1 := alPut(m, s, true)
			return xaAirR9alEscOps(
				alTail(ops),
				nil,
				func() any { if (pt == nil) { return m1 }; return alPut(m1, pt, true) }(),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR9alEscOps(xaAppendFast(xaAirVOpArg2(a), alTail(ops)), nil, m)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR9alEscOps(alCons(nth(2, a), alTail(ops)), nil, m)
		} else {
			return xaAirR9alEscOps(alTail(ops), nil, m)
		}
	}
}

// local
func xaAirR9alEscIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		isDc := (alEqual(op, "call") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")))
		return xaAirR9alEscIv(iv, alWrap((i + 1)), n, xaAirR9alEscOps(as, isDc, m))
	}
}

// local
func xaAirR9alEscBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		m1 := xaAirR9alEscIv(iv, 0, alLen(iv), m)
		m2 := func() any {
			if (tm == nil) {
				return m1
			} else {
				top := alStr(xaAirTermOp(tm))
				tas := xaAirTermArgs(tm)
				isDt := (alEqual(top, "tailcall") && pairp(tas) && alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym")))
				return xaAirR9alEscOps(tas, isDt, m1)
			}
		}()
		return xaAirR9alEscBlks(blks, alWrap((b + 1)), nb, m2)
	}
}

// local
func xaAirR9alEscFns(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		return xaAirR9alEscFns(alTail(fns), xaAirR9alEscBlks(blks, 0, alLen(blks), m))
	}
}

// Extract integer `N` (`0 <= N <= 1048576`) from `(len-is N)` in fact list `fs`, else `-1`.
// local
func xaAirR9alLenVal(fs any) int64 {
	if (fs == nil) {
		return -1
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "len-is") &&
		pairp(alTail(alHead(fs))) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		(nth(1, alHead(fs)) >= 0) &&
		(nth(1, alHead(fs)) <= 1048576)) {
		return nth(1, alHead(fs))
	} else {
		return xaAirR9alLenVal(alTail(fs))
	}
}

// local
func xaAirR9alMerge(accM any, cnm string, lv int64) any {
	old := alGet(accM, cnm)
	if (old == nil) {
		return alPut(accM, cnm, func() any { if (lv >= 0) { return lv }; return -2 }())
	} else if (old < 0) {
		return accM
	} else if (old == lv) {
		return accM
	} else {
		return alPut(accM, cnm, -2)
	}
}

// local
func xaAirR9alScanCall(caller string, p0nm string, as any, vt any, accM any) any {
	if ((as == nil) || (!(alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")))) || (alTail(as) == nil)) {
		return accM
	} else {
		cnm := alStr(xaAirVOpArg1(alHead(as)))
		a0 := nth(1, as)
		if (alEqual(cnm, caller) && alEq(xaAirVOpTag(a0), alSym("var")) && alEqual(xaAirVOpArg1(a0), p0nm)) {
			return accM
		} else {
			lv := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaAirR9alLenVal(xaAirVValFacts(xaAirVOpArg1(a0), vt)) }; return -1 }()
			return xaAirR9alMerge(accM, cnm, lv)
		}
	}
}

// local
func xaAirR9alScanIv(iv []any, i int64, n int64, caller string, p0nm string, vt any, accM any) any {
	if (i >= n) {
		return accM
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		return xaAirR9alScanIv(
			iv,
			alWrap((i + 1)),
			n,
			caller,
			p0nm,
			vt,
			func() any { if alEqual(op, "call") { return xaAirR9alScanCall(caller, p0nm, xaAirInstArgs(ins), vt, accM) }; return accM }(),
		)
	}
}

// local
func xaAirR9alScanBlks(blks []any, b int64, nb int64, caller string, p0nm string, vt any, accM any) any {
	if (b >= nb) {
		return accM
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		m1 := xaAirR9alScanIv(iv, 0, alLen(iv), caller, p0nm, vt, accM)
		m2 := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "tailcall")) { return xaAirR9alScanCall(caller, p0nm, xaAirTermArgs(tm), vt, m1) }; return m1 }()
		return xaAirR9alScanBlks(blks, alWrap((b + 1)), nb, caller, p0nm, vt, m2)
	}
}

// local
func xaAirR9alScanFns(fns any, deadM any, accM any) any {
	if (fns == nil) {
		return accM
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		if alHas(deadM, nm) {
			return xaAirR9alScanFns(alTail(fns), deadM, accM)
		} else {
			ps := xaAirFnParams(fn)
			p0nm := func() any { if pairp(ps) { return xaAirVParamName(alHead(ps)) }; return "" }()
			blks := xaAirFnBlocks(fn)
			return xaAirR9alScanFns(
				alTail(fns),
				deadM,
				xaAirR9alScanBlks(blks, 0, alLen(blks), nm, p0nm, xaAirFnValtbl(fn), accM),
			)
		}
	}
}

// Eligible callee: `__pwf` twin in `ptw-m` (`xa-air-r3-ptw-twins-map` maps `<base>__pwf -> t` ONLY for
// verifier-backed `mod-local`/`closed-world` non-`entry` non-`ffi-export` twins) OR `private`/`mod-local`/`closed-world`
// non-`entry` non-`ffi-export`, NOT escaped, param 0 has typed-vec `kind` fact and no existing `len-is` fact, and `b0`
// has 0 incoming CFG edges (`pc[0] <= 2`) or param 0 is unchanged across every backedge to `b0`.
// local
func xaAirR9alApplyFn(fn any, lv int64) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	ps := xaAirFnParams(fn)
	if ((nb < 1) || (ps == nil)) {
		return fn
	} else {
		p0 := alHead(ps)
		p0fs := xaAirVParamFacts(p0)
		b0 := alVecRef(blks, 0)
		b0ps := xaAirBlkParams(b0)
		if ((b0ps == nil) || (!(alEqual(xaAirVParamName(alHead(b0ps)), xaAirVParamName(p0))))) {
			return fn
		} else {
			pc := xaAirOptLDpPredCounts(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{})
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			b0nm := alStr(xaAirBlkName(b0))
			p0nm := xaAirVParamName(p0)
			if (alHas(it, b0nm) ||
				((func() any {
						c := alGet(pc, 0)
						if (c == nil) {
							return 0
						} else {
							return c
						}
					}() > 2) &&
					(!(alTruthy(xaAirR5uaParamAliasOf(blks, 0, nb, b0nm, 0, p0nm, p0nm)))))) {
				return fn
			} else {
				lf := []any{"len-is", lv}
				np0 := []any{p0nm, xaAirVParamType(p0), alCons(lf, p0fs)}
				nps := alCons(np0, alTail(ps))
				nb0p0 := []any{p0nm, xaAirVParamType(alHead(b0ps)), alCons(lf, xaAirVParamFacts(alHead(b0ps)))}
				nb0 := xaAirMkBlk(
					0,
					b0nm,
					alCons(nb0p0, alTail(b0ps)),
					xaAirBlkInsts(b0),
					xaAirBlkTerm(b0),
					xaAirBlkAttrs(b0),
				)
				nblks := xaAirR2ApplyEdits(blks, 0, nb, alPut(map[any]any{}, 0, nb0), nil)
				nf0 := xaAirMkFn(
					xaAirFnName(fn),
					nps,
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					nblks,
					map[any]any{},
					nil,
					map[any]any{},
					xaAirFnAttrs(fn),
				)
				nf1 := xaAirOptRebuildFn(nf0, nblks)
				return xaAirOptLCfgDce(xaAirOptR5StrideBceFn(xaAirOptR6VecLenOptFn(nf1)))
			}
		}
	}
}

// local
func xaAirR9alVisOkP(at any, pwfM any, nm string) any {
	return alAnd(
		(!(alTruthy(xaAirVHasAttrP(at, "entry")))),
		func() any {
			return alAnd(
				(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(at, "isr")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(at, "no-tc")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(at, "noguard")))),
												func() any {
													return alOr(
														alHas(pwfM, nm),
														func() any {
															return alOr(
																xaAirVHasAttrP(at, "private"),
																func() any {
																	return alOr(xaAirVHasAttrP(at, "mod-local"), func() any { return xaAirVHasAttrP(at, "closed-world") })
																},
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

// local
func xaAirR9alMapFns(fns any, pwfM any, escM any, lenM any, acc any, chg any) any {
	if (fns == nil) {
		return alCons(func() any { if alTruthy(chg) { return reverse(acc) }; return fns }(), chg)
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		lv := alGet(lenM, nm)
		ps := xaAirFnParams(fn)
		ok := alAnd(
			(!(lv == nil)),
			func() any {
				return alAnd(
					(lv >= 0),
					func() any {
						return alAnd(
							(!(alHas(escM, nm))),
							func() any {
								return alAnd(
									(!(alEqual(nm, "main"))),
									func() any {
										return alAnd(
											xaAirOptLoopEnabledP(fn),
											func() any {
												return alAnd(
													xaAirR9alVisOkP(xaAirFnAttrs(fn), pwfM, nm),
													func() any {
														return alAnd(
															pairp(ps),
															func() any {
																return alAnd(
																	alEqual(alStr(xaAirVParamType(alHead(ps))), "val"),
																	func() any {
																		return func() any {
																			pfs := xaAirVParamFacts(alHead(ps))
																			return ((xaAirR9alLenVal(pfs) < 0) && (!(xaAirR6mKindFact(pfs) == nil)))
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
			},
		)
		nfn := func() any { if alTruthy(ok) { return xaAirR9alApplyFn(fn, lv) }; return fn }()
		return xaAirR9alMapFns(
			alTail(fns),
			pwfM,
			escM,
			lenM,
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// local
func xaAirR9alRounds(fns any, pwfM any, escM any, deadM any, rem int64) any {
	if (rem <= 0) {
		return fns
	} else {
		lenM := xaAirR9alScanFns(fns, deadM, map[any]any{})
		if (alLen(lenM) == 0) {
			return fns
		} else {
			r := xaAirR9alMapFns(fns, pwfM, escM, lenM, nil, nil)
			if (!alTruthy(alTail(r))) {
				return fns
			} else {
				return xaAirR9alRounds(alHead(r), pwfM, escM, deadM, alWrap((rem - 1)))
			}
		}
	}
}

// local
func xaAirR9alDeadPriv(fns any, pwfM any, refM any, deadM any) any {
	if (fns == nil) {
		return deadM
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		d1 := func() any {
			if ((!(alHas(deadM, nm))) &&
				(!(alHas(refM, nm))) &&
				(!(alEqual(nm, "main"))) &&
				alTruthy(xaAirR9alVisOkP(xaAirFnAttrs(fn), pwfM, nm))) {
				return alPut(deadM, nm, true)
			} else {
				return deadM
			}
		}()
		return xaAirR9alDeadPriv(alTail(fns), pwfM, refM, d1)
	}
}

// Propagate uniform `(len-is N)` to non-escaped module-local callees, seeding escapes/refs from `mod-data`.
func xaAirOptR9PropArgLenFnsData(fns any, ptwM any, deadM any, modData any) any {
	dref := func() any { if (modData == nil) { return map[any]any{} }; return xaAirIpa2ScanData(modData, map[any]any{}) }()
	escM := xaAirR9alEscFns(fns, dref)
	dead2 := xaAirR9alDeadPriv(fns, ptwM, xaAirR7mRefFns(fns, dref), deadM)
	return xaAirR9alRounds(fns, ptwM, escM, dead2, 4)
}

// Legacy 3-arg wrapper forwarding `nil` `mod-data` for callers without module data payloads.
func xaAirOptR9PropArgLenFns(fns any, ptwM any, deadM any) any {
	return xaAirOptR9PropArgLenFnsData(fns, ptwM, deadM, nil)
}

// Collect dead uncalled PTW wrapper names, seeding live references from `mod-data`.
func xaAirR7mDeadPtwMapData(fns any, ptwM any, modData any) any {
	if (alLen(ptwM) == 0) {
		return map[any]any{}
	} else {
		wrM := xaAirR7mPtwWrappers(mapKeys(ptwM), ptwM, map[any]any{})
		dref := func() any { if (modData == nil) { return map[any]any{} }; return xaAirIpa2ScanData(modData, map[any]any{}) }()
		refM := xaAirR7mRefFns(fns, dref)
		return xaAirR7mDeadWrappers(fns, wrM, refM, map[any]any{})
	}
}

// Legacy 2-arg wrapper forwarding `nil` `mod-data`.
func xaAirR7mDeadPtwMap(fns any, ptwM any) any {
	return xaAirR7mDeadPtwMapData(fns, ptwM, nil)
}

// Module-wide R5/R9/R10 post-pass pipeline honoring `mod-data` symbol escapes and references.
func xaAirOptR5PostModData(fns any, modData any) any {
	dref := func() any { if (modData == nil) { return map[any]any{} }; return xaAirIpa2ScanData(modData, map[any]any{}) }()
	ptwM0 := xaAirR3PtwTwinsMap(fns)
	fns0 := xaAirOptR16InlLeafPwfFns(fns, ptwM0)
	ptwM := func() any { if alEq(fns0, fns) { return ptwM0 }; return xaAirR3PtwTwinsMap(fns0) }()
	bad0 := alTail(xaAirR3lpScanCFns(fns0, map[any]any{}, dref))
	lpM := xaAirR18lpCollect(fns0, ptwM, bad0, map[any]any{}, 8)
	deadM := xaAirR7mDeadPtwMapData(fns0, ptwM, modData)
	f1a := func() any { if (alLen(lpM) == 0) { return fns0 }; return xaAirR6mRoundsData(fns0, ptwM, lpM, deadM, dref, 4) }()
	ptw1 := func() any { if alEq(f1a, fns0) { return ptwM }; return xaAirR3PtwTwinsMap(f1a) }()
	f1 := xaAirOptR16InlLeafPwfFns(f1a, ptw1)
	f2 := xaAirOptR18PropArgLenFnsData(
		f1,
		func() any { if alEq(f1, f1a) { return ptw1 }; return xaAirR3PtwTwinsMap(f1) }(),
		lpM,
		deadM,
		modData,
	)
	return xaAirOptR18PostR10LenData(xaAirOptR10PostModFns(xaAirOptR17RetParamFns(f2), nil), modData)
}

// Legacy 1-arg wrapper forwarding `nil` `mod-data`.
func xaAirOptR5PostMod(fns any) any {
	return xaAirOptR5PostModData(fns, nil)
}

// Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`.
// local
func xaAirR10fmScanShlIv(iv []any, i int64, n int64, swM any, sm any) any {
	if (i >= n) {
		return sm
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			u := xaAirVOpArg1(nth(0, as))
			wu := alGet(swM, u)
			return xaAirR10fmScanShlIv(
				iv,
				alWrap((i + 1)),
				n,
				swM,
				func() any { if ((!(wu == nil)) && (wu > 0) && (wu <= 36)) { return alPut(sm, d, u) }; return sm }(),
			)
		} else {
			return xaAirR10fmScanShlIv(iv, alWrap((i + 1)), n, swM, sm)
		}
	}
}

// local
func xaAirR10fmScanShlBlks(blks []any, b int64, nb int64, swM any, sm any) any {
	if (b >= nb) {
		return sm
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR10fmScanShlBlks(
			blks,
			alWrap((b + 1)),
			nb,
			swM,
			xaAirR10fmScanShlIv(iv, 0, alLen(iv), swM, sm),
		)
	}
}

// Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`,
// AND also map `v -> (imm K)` for every `v = (h.const (i K))` with `K` in signed `i32` (`[-2^31, 2^31-1]`).
// local
func xaAirR10fmScanFwIv(iv []any, i int64, n int64, shlM any, fm any) any {
	if (i >= n) {
		return fm
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.fix.word") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alTruthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")) &&
			alHas(shlM, xaAirVOpArg1(alHead(as)))) {
			return xaAirR10fmScanFwIv(
				iv,
				alWrap((i + 1)),
				n,
				shlM,
				alPut(fm, d, []any{alSym("var"), alGet(shlM, xaAirVOpArg1(alHead(as)))}),
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "h.const") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(as)))) &&
			(xaAirVOpArg1(alHead(as)) >= -2147483648) &&
			(xaAirVOpArg1(alHead(as)) <= 2147483647)) {
			return xaAirR10fmScanFwIv(
				iv,
				alWrap((i + 1)),
				n,
				shlM,
				alPut(fm, d, []any{alSym("imm-i"), xaAirVOpArg1(alHead(as))}),
			)
		} else {
			return xaAirR10fmScanFwIv(iv, alWrap((i + 1)), n, shlM, fm)
		}
	}
}

// local
func xaAirR10fmScanFwBlks(blks []any, b int64, nb int64, shlM any, fm any) any {
	if (b >= nb) {
		return fm
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR10fmScanFwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			shlM,
			xaAirR10fmScanFwIv(iv, 0, alLen(iv), shlM, fm),
		)
	}
}

// local
func xaAirR10fmCheckRef(ref any, mnm string, pidx int64, fwM any, cnt int64) any {
	if (!(alEq(xaAirVOpTag(ref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(ref)), mnm))) {
		return cnt
	} else {
		as := xaAirVOpArg2(ref)
		if (pidx >= xaListLen(as)) {
			return -1
		} else {
			a := nth(pidx, as)
			if (alEq(xaAirVOpTag(a), alSym("var")) && alHas(fwM, xaAirVOpArg1(a))) {
				return alWrap((cnt + 1))
			} else {
				return -1
			}
		}
	}
}

// local
func xaAirR10fmCheckEdges(blks []any, b int64, nb int64, mb int64, mnm string, pidx int64, fwM any, cnt int64) any {
	if (cnt < 0) {
		return -1
	} else if (b >= nb) {
		return cnt
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR10fmCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, fwM, cnt)
		} else {
			top := alStr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
				r0 := nth(0, tas)
				hits := (alEq(xaAirVOpTag(r0), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(r0)), mnm))
				if (alTruthy(hits) && (b == mb)) {
					return -1
				} else {
					return xaAirR10fmCheckEdges(
						blks,
						alWrap((b + 1)),
						nb,
						mb,
						mnm,
						pidx,
						fwM,
						xaAirR10fmCheckRef(r0, mnm, pidx, fwM, cnt),
					)
				}
			} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
				r1 := nth(1, tas)
				r2 := nth(2, tas)
				h1 := (alEq(xaAirVOpTag(r1), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(r1)), mnm))
				h2 := (alEq(xaAirVOpTag(r2), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(r2)), mnm))
				if ((alTruthy(h1) || alTruthy(h2)) && (b == mb)) {
					return -1
				} else {
					c1 := xaAirR10fmCheckRef(r1, mnm, pidx, fwM, cnt)
					c2 := func() any { if (c1 < 0) { return -1 }; return xaAirR10fmCheckRef(r2, mnm, pidx, fwM, c1) }()
					return xaAirR10fmCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, fwM, c2)
				}
			} else {
				if alTruthy(xaAirR9umRefsBlkP(tas, mnm)) {
					return -1
				} else {
					return xaAirR10fmCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, fwM, cnt)
				}
			}
		}
	}
}

// Check whether `pnm` has at least one facts-clean `(l.val.bits pnm)` use, and whether any OTHER use exists!
// Returns `(cons has-vb has-other)`.
// local
func xaAirR10fmUsesIv(fn any, blks []any, iv []any, i int64, n int64, pnm string, hvb any, hot any) any {
	if (i >= n) {
		return alCons(hvb, hot)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), pnm) &&
			(xaAirInstFacts(ins) == nil) &&
			alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
			return xaAirR10fmUsesIv(fn, blks, iv, alWrap((i + 1)), n, pnm, true, hot)
		} else {
			u := alHas(xaAirR4CollectVarsOps(as, map[any]any{}), pnm)
			return xaAirR10fmUsesIv(fn, blks, iv, alWrap((i + 1)), n, pnm, hvb, alOr(hot, func() any { return u }))
		}
	}
}

// local
func xaAirR10fmUsesBlks(fn any, blks []any, b int64, nb int64, pnm string, hvb any, hot any) any {
	if (b >= nb) {
		return alCons(hvb, hot)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r := xaAirR10fmUsesIv(fn, blks, iv, 0, alLen(iv), pnm, hvb, hot)
		tu := func() any { if (tm == nil) { return nil }; return alHas(xaAirR4CollectVarsOps(xaAirTermArgs(tm), map[any]any{}), pnm) }()
		return xaAirR10fmUsesBlks(
			fn,
			blks,
			alWrap((b + 1)),
			nb,
			pnm,
			alHead(r),
			alOr(alTail(r), func() any { return tu }),
		)
	}
}

// local
func xaAirR10fmFindPs(fn any, blks []any, nb int64, mb int64, mnm string, ps any, pidx int64, fwM any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		if (alEqual(alStr(xaAirVParamType(p)), "val") &&
			(xaAirVParamFacts(p) == nil) &&
			alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, pnm, true))) &&
			(xaAirR10fmCheckEdges(blks, 0, nb, mb, mnm, pidx, fwM, 0) >= 2)) {
			ur := xaAirR10fmUsesBlks(fn, blks, 0, nb, pnm, nil, nil)
			if alTruthy(alHead(ur)) {
				return []any{mb, mnm, pidx, pnm, alTail(ur)}
			} else {
				return xaAirR10fmFindPs(fn, blks, nb, mb, mnm, alTail(ps), alWrap((pidx + 1)), fwM)
			}
		} else {
			return xaAirR10fmFindPs(fn, blks, nb, mb, mnm, alTail(ps), alWrap((pidx + 1)), fwM)
		}
	}
}

// local
func xaAirR10fmFind(fn any, blks []any, b int64, nb int64, pc any, it any, fwM any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		at := xaAirBlkAttrs(blk)
		ps := xaAirBlkParams(blk)
		k := func() any {
			c := alGet(pc, b)
			if (c == nil) {
				return 0
			} else {
				return c
			}
		}()
		if ((ps == nil) ||
			(k < 2) ||
			alTruthy(xaAirVHasAttrP(at, "loop-header")) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alHas(it, bnm)) {
			return xaAirR10fmFind(fn, blks, alWrap((b + 1)), nb, pc, it, fwM)
		} else {
			hit := xaAirR10fmFindPs(fn, blks, nb, b, bnm, ps, 0, fwM)
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR10fmFind(fn, blks, alWrap((b + 1)), nb, pc, it, fwM)
			}
		}
	}
}

// local
func xaAirR10fmRwRef(ref any, mnm string, pidx int64, fwM any) any {
	if (!(alEq(xaAirVOpTag(ref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(ref)), mnm))) {
		return ref
	} else {
		as := xaAirVOpArg2(ref)
		v := xaAirVOpArg1(nth(pidx, as))
		return []any{alSym("blk-ref"), xaAirVOpArg1(ref), xaAirR9umSetNth(as, pidx, alGet(fwM, v), 0, nil)}
	}
}

// local
func xaAirR10fmRwVbIv(fn any, blks []any, iv []any, i int64, n int64, pnm string, psh string, subM any, acc any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), subM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), pnm) &&
			(xaAirInstFacts(ins) == nil) &&
			alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
			return xaAirR10fmRwVbIv(
				fn,
				blks,
				iv,
				alWrap((i + 1)),
				n,
				pnm,
				psh,
				alPut(subM, d, []any{alSym("var"), psh}),
				acc,
			)
		} else {
			return xaAirR10fmRwVbIv(fn, blks, iv, alWrap((i + 1)), n, pnm, psh, subM, alCons(ins, acc))
		}
	}
}

// local
func xaAirR10fmRwBlks(fn any, blks []any, b int64, nb int64, mb int64, mnm string, pidx int64, pnm string, pu string, psh string, needFw any, fwM any, subM any, acc any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), subM)
	} else {
		blk := alVecRef(blks, b)
		iv0 := xaAirBlkInsts(blk)
		vr := xaAirR10fmRwVbIv(fn, blks, iv0, 0, alLen(iv0), pnm, psh, subM, nil)
		iv1 := alHead(vr)
		sub1 := alTail(vr)
		nps := func() any { if (b == mb) { return xaAirR9umSetNth(xaAirBlkParams(blk), pidx, []any{pu, "i64"}, 0, nil) }; return xaAirBlkParams(blk) }()
		iv2 := func() any {
			if (!(b == mb)) {
				return iv1
			} else {
				shI := xaAirMkInst(
					[]any{[]any{psh, "i64"}},
					"l.shl",
					[]any{[]any{alSym("var"), pu}, []any{alSym("imm-i"), 3}},
					nil,
					nil,
					nil,
				)
				hdr := func() any {
					if alTruthy(needFw) {
						return []any{
							shI,
							xaAirMkInst(
								[]any{[]any{pnm, "val"}},
								"l.fix.word",
								[]any{[]any{alSym("var"), psh}},
								nil,
								nil,
								[]any{[]any{"tag0", true}},
							),
						}
					} else {
						return []any{shI}
					}
				}()
				return xaAirListToVec(xaAppendFast(hdr, reverse(xaAirOptGvnPrefix(iv1, 0, alLen(iv1), nil))))
			}
		}()
		tm0 := xaAirBlkTerm(blk)
		tm1 := func() any {
			if (tm0 == nil) {
				return nil
			} else {
				top := alStr(xaAirTermOp(tm0))
				tas := xaAirTermArgs(tm0)
				if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
					return xaAirMkTerm(
						top,
						[]any{xaAirR10fmRwRef(nth(0, tas), mnm, pidx, fwM)},
						xaAirTermSrc(tm0),
						xaAirTermAttrs(tm0),
					)
				} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
					return xaAirMkTerm(
						top,
						[]any{
							nth(0, tas),
							xaAirR10fmRwRef(nth(1, tas), mnm, pidx, fwM),
							xaAirR10fmRwRef(nth(2, tas), mnm, pidx, fwM),
						},
						xaAirTermSrc(tm0),
						xaAirTermAttrs(tm0),
					)
				} else {
					return tm0
				}
			}
		}()
		return xaAirR10fmRwBlks(
			fn,
			blks,
			alWrap((b + 1)),
			nb,
			mb,
			mnm,
			pidx,
			pnm,
			pu,
			psh,
			needFw,
			fwM,
			sub1,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nps, iv2, tm1, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR10fmRounds(fn any, rem int64, chg any) any {
	if (rem <= 0) {
		return alCons(fn, chg)
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return alCons(fn, chg)
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			if (!(xaListLen(rpo) == nb)) {
				return alCons(fn, chg)
			} else {
				pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				swM := nth(
					0,
					xaAirR5uaScanRpo(rpo, blks, vt, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
				)
				i32fM := xaAirR11ssCollectI32f(blks, 0, nb, map[any]any{})
				i32M := alHead(xaAirR11ssFix(blks, nb, it, vt, i32fM, map[any]any{}, map[any]any{}, 4))
				sw2 := xaAirR12fsI32ToSw(mapKeys(i32M), swM)
				shlM := xaAirR10fmScanShlBlks(blks, 0, nb, sw2, map[any]any{})
				fwM := func() any { if (alLen(shlM) == 0) { return map[any]any{} }; return xaAirR10fmScanFwBlks(blks, 0, nb, shlM, map[any]any{}) }()
				hit := func() any { if (alLen(fwM) == 0) { return nil }; return xaAirR10fmFind(fn, blks, 1, nb, pc, it, fwM) }()
				if (hit == nil) {
					return alCons(fn, chg)
				} else {
					pu := xaAirOptLoopFreshBlk("_r10fm_u_", "", 0, vt, map[any]any{})
					psh := xaAirOptLoopFreshBlk("_r10fm_s_", "", 0, vt, alPut(map[any]any{}, pu, true))
					rr := xaAirR10fmRwBlks(
						fn,
						blks,
						0,
						nb,
						nth(0, hit),
						nth(1, hit),
						nth(2, hit),
						nth(3, hit),
						pu,
						psh,
						nth(4, hit),
						fwM,
						map[any]any{},
						nil,
					)
					b1 := alHead(rr)
					subM := alTail(rr)
					b2 := func() any { if (alLen(subM) == 0) { return b1 }; return xaAirR5SubBlks(b1, 0, nb, subM, nil) }()
					f1 := xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, b2)))
					return xaAirR10fmRounds(f1, alWrap((rem - 1)), true)
				}
			}
		}
	}
}

func xaAirOptR10UnboxFixMparamFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		r := xaAirR10fmRounds(fn, 8, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			return xaAirOptLCfgDce(xaAirOptR5CastAddrFn(xaAirOptR4I32Sar3Fn(xaAirOptR5UntagAffineFn(alHead(r)))))
		}
	}
}

// local
func xaAirR10tuUltIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		return xaAirR10tuUltIv(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if ((!(d == nil)) && alEqual(alStr(xaAirInstOp(ins)), "l.ult") && (xaListLen(as) == 2)) { return alPut(m, d, as) }; return m }(),
		)
	}
}

// local
func xaAirR10tuUltBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR10tuUltBlks(blks, alWrap((b + 1)), nb, xaAirR10tuUltIv(iv, 0, alLen(iv), m))
	}
}

// True when none of `ps` parameter names appear in `frefs`.
// local
func xaAirR10tuPsFcleanP(ps any, frefs any) any {
	if (ps == nil) {
		return true
	} else if alHas(frefs, xaAirVParamName(alHead(ps))) {
		return nil
	} else {
		return xaAirR10tuPsFcleanP(alTail(ps), frefs)
	}
}

// True when none of instruction destinations in `iv[i..n)` appear in `frefs`.
// local
func xaAirR10tuIvFcleanP(iv []any, i int64, n int64, frefs any) any {
	if (i >= n) {
		return true
	} else {
		d := xaAirR4OneDst(alVecRef(iv, i))
		if ((!(d == nil)) && alHas(frefs, d)) {
			return nil
		} else {
			return xaAirR10tuIvFcleanP(iv, alWrap((i + 1)), n, frefs)
		}
	}
}

// If block `ti` has `0` params, `pc[ti] == 1`, not handler/inst-tgt, and contains ONLY `c2 = (l.ult a0 a1)`
// (`uc[c2] == 1`, facts-clean, exact same `(a0, a1)` as `ult-as`) followed by `(br c2 refT refF)`, return `refT` else `nil`.
// local
func xaAirR10tuMatchRecheck(blks []any, ti int64, pc any, it any, ucM any, frefs any, ultAs any) any {
	if ((ti <= 0) || (!(alEqual(alGet(pc, ti), 1)))) {
		return nil
	} else {
		blk := alVecRef(blks, ti)
		bnm := alStr(xaAirBlkName(blk))
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (pairp(xaAirBlkParams(blk)) ||
			(!(alLen(iv) == 1)) ||
			(tm == nil) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alHas(it, bnm) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(xaAirTermArgs(tm)) == 3))) {
			return nil
		} else {
			ins := alVecRef(iv, 0)
			d := xaAirR4OneDst(ins)
			tas := xaAirTermArgs(tm)
			if ((!(d == nil)) &&
				alEqual(alGet(ucM, d), 1) &&
				(!(alHas(frefs, d))) &&
				alEqual(alStr(xaAirInstOp(ins)), "l.ult") &&
				alEqual(xaAirInstArgs(ins), ultAs) &&
				alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, tas)), d) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(1, tas)) == nil)) {
				return nth(1, tas)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR10tuFind(blks []any, b int64, nb int64, bi any, pc any, it any, extM any, defM any, ucM any, frefs any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) ||
			alTruthy(xaAirVHasAttrP(at, "cold")) ||
			alTruthy(xaAirVHasAttrP(at, "pwf-cold")) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(xaAirTermArgs(tm)) == 3))) {
			return xaAirR10tuFind(blks, alWrap((b + 1)), nb, bi, pc, it, extM, defM, ucM, frefs)
		} else {
			tas := xaAirTermArgs(tm)
			c0 := nth(0, tas)
			rh := nth(1, tas)
			rs := nth(2, tas)
			uas := func() any { if alEq(xaAirVOpTag(c0), alSym("var")) { return alGet(defM, xaAirVOpArg1(c0)) }; return nil }()
			hi := func() any {
				if ((!(uas == nil)) &&
					alEq(xaAirVOpTag(rh), alSym("blk-ref")) &&
					(xaAirVOpArg2(rh) == nil) &&
					((!(alEq(xaAirVOpTag(rs), alSym("blk-ref")))) ||
						(!(alEqual(alStr(xaAirVOpArg1(rh)), alStr(xaAirVOpArg1(rs))))))) {
					return alGet(bi, alStr(xaAirVOpArg1(rh)))
				} else {
					return nil
				}
			}()
			if ((hi == nil) || (hi <= 0) || (hi == b) || (!(alEqual(alGet(pc, hi), 1)))) {
				return xaAirR10tuFind(blks, alWrap((b + 1)), nb, bi, pc, it, extM, defM, ucM, frefs)
			} else {
				hblk := alVecRef(blks, hi)
				hat := xaAirBlkAttrs(hblk)
				htm := xaAirBlkTerm(hblk)
				hnm := alStr(xaAirBlkName(hblk))
				mref := func() any {
					if ((!(htm == nil)) &&
						(!(alTruthy(xaAirVHasAttrP(hat, "cold")))) &&
						(!(alTruthy(xaAirVHasAttrP(hat, "handler")))) &&
						(!(alHas(it, hnm))) &&
						alEqual(alStr(xaAirTermOp(htm)), "jump") &&
						(xaListLen(xaAirTermArgs(htm)) == 1) &&
						alEq(xaAirVOpTag(alHead(xaAirTermArgs(htm))), alSym("blk-ref"))) {
						return alHead(xaAirTermArgs(htm))
					} else {
						return nil
					}
				}()
				mi := func() any { if (mref == nil) { return nil }; return alGet(bi, alStr(xaAirVOpArg1(mref))) }()
				if ((mi == nil) || (mi <= 0) || (mi == hi) || (mi == b) || alHas(extM, mi)) {
					return xaAirR10tuFind(blks, alWrap((b + 1)), nb, bi, pc, it, extM, defM, ucM, frefs)
				} else {
					mblk := alVecRef(blks, mi)
					mat := xaAirBlkAttrs(mblk)
					miv := xaAirBlkInsts(mblk)
					mni := alLen(miv)
					mtm := xaAirBlkTerm(mblk)
					mnm := alStr(xaAirBlkName(mblk))
					mpv := func() any {
						c := alGet(pc, mi)
						if (c == nil) {
							return 0
						} else {
							return c
						}
					}()
					if ((mpv < 2) ||
						(mni > 3) ||
						(mtm == nil) ||
						alHas(it, mnm) ||
						alTruthy(xaAirVHasAttrP(mat, "cold")) ||
						alTruthy(xaAirVHasAttrP(mat, "handler")) ||
						alTruthy(xaAirVHasAttrP(mat, "loop-header")) ||
						alTruthy(xaAirVHasAttrP(mat, "lv-avx2")) ||
						alTruthy(xaAirVHasAttrP(mat, "lv-wdisp")) ||
						alTruthy(xaAirVHasAttrP(mat, "lv-wfh")) ||
						(!(xaListLen(xaAirBlkParams(mblk)) == xaListLen(xaAirVOpArg2(mref)))) ||
						(!(alTruthy(xaAirR10tuPsFcleanP(xaAirBlkParams(mblk), frefs)))) ||
						(!(alTruthy(xaAirR10tuIvFcleanP(miv, 0, mni, frefs)))) ||
						(!(alTruthy(xaAirR9tdInstsOkP(miv, 0, mni)))) ||
						(!(alEqual(alStr(xaAirTermOp(mtm)), "br"))) ||
						(!(xaListLen(xaAirTermArgs(mtm)) == 3))) {
						return xaAirR10tuFind(blks, alWrap((b + 1)), nb, bi, pc, it, extM, defM, ucM, frefs)
					} else {
						mtas := xaAirTermArgs(mtm)
						rt := nth(1, mtas)
						rf := nth(2, mtas)
						ti := func() any { if (alEq(xaAirVOpTag(rt), alSym("blk-ref")) && (xaAirVOpArg2(rt) == nil)) { return alGet(bi, alStr(xaAirVOpArg1(rt))) }; return -1 }()
						fi := func() any { if (alEq(xaAirVOpTag(rf), alSym("blk-ref")) && (xaAirVOpArg2(rf) == nil)) { return alGet(bi, alStr(xaAirVOpArg1(rf))) }; return -1 }()
						t2 := func() any { if (ti > 0) { return xaAirR10tuMatchRecheck(blks, ti, pc, it, ucM, frefs, uas) }; return nil }()
						f2 := func() any { if ((t2 == nil) && (fi > 0)) { return xaAirR10tuMatchRecheck(blks, fi, pc, it, ucM, frefs, uas) }; return nil }()
						if (!(t2 == nil)) {
							return []any{hi, mi, xaAirVOpArg2(mref), true, t2}
						} else if (!(f2 == nil)) {
							return []any{hi, mi, xaAirVOpArg2(mref), nil, f2}
						} else {
							return xaAirR10tuFind(blks, alWrap((b + 1)), nb, bi, pc, it, extM, defM, ucM, frefs)
						}
					}
				}
			}
		}
	}
}

// local
func xaAirR10tuRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 4) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
			extM := xaAirR9tdExtBlks(blks, 0, nb, dbM, map[any]any{})
			defM := xaAirR10tuUltBlks(blks, 0, nb, map[any]any{})
			ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
			frefs := xaAirUivFactRefs(fn, blks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			hit := xaAirR10tuFind(blks, 0, nb, bi, pc, it, extM, defM, ucM, frefs)
			if (hit == nil) {
				return fn
			} else {
				hi := nth(0, hit)
				mi := nth(1, hit)
				margs := nth(2, hit)
				isT := nth(3, hit)
				nref := nth(4, hit)
				hblk := alVecRef(blks, hi)
				mblk := alVecRef(blks, mi)
				hiv := xaAirBlkInsts(hblk)
				miv := xaAirBlkInsts(mblk)
				mtm := xaAirBlkTerm(mblk)
				sub0 := xaAirR9tdBindPs(xaAirBlkParams(mblk), margs, map[any]any{})
				cl := xaAirR9tdCloneIv(
					miv,
					0,
					alLen(miv),
					alCat("_r10tu_", alStr(hi), "_"),
					sub0,
					vt,
					map[any]any{},
					nil,
				)
				sub1 := nth(1, cl)
				mtas := xaAirOptSubstOps(xaAirTermArgs(mtm), sub1, nil)
				nref1 := alHead(xaAirOptSubstOps([]any{nref}, sub1, nil))
				ntas := func() any { if alTruthy(isT) { return []any{nth(0, mtas), nref1, nth(2, mtas)} }; return []any{nth(0, mtas), nth(1, mtas), nref1} }()
				ntm := xaAirMkTerm("br", ntas, xaAirTermSrc(mtm), xaAirTermAttrs(mtm))
				niv := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(hiv, 0, alLen(hiv), nil)), nth(0, cl)))
				nhblk := xaAirMkBlk(hi, xaAirBlkName(hblk), xaAirBlkParams(hblk), niv, ntm, xaAirBlkAttrs(hblk))
				b1 := xaAirR2ApplyEdits(blks, 0, nb, alPut(map[any]any{}, hi, nhblk), nil)
				f1 := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1))
				return xaAirR10tuRounds(f1, alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR10ThreadHotUltFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR10tuRounds(fn, 6)
	}
}

// local
func xaAirR10seFindInst(iv []any, i int64, n int64, ucM any, frefs any, condNm any, tVs any, fVs any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alEqual(alGet(ucM, d), 1) &&
			(!(alHas(frefs, d))) &&
			(alEqual(op, "l.shl") || alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
			(!(alEqual(d, condNm)))) {
			inT := alHas(tVs, d)
			inF := alHas(fVs, d)
			if (alTruthy(inT) && (!alTruthy(inF))) {
				return []any{i, d, true}
			} else if (alTruthy(inF) && (!alTruthy(inT))) {
				return []any{i, d, nil}
			} else {
				return xaAirR10seFindInst(iv, alWrap((i + 1)), n, ucM, frefs, condNm, tVs, fVs)
			}
		} else {
			return xaAirR10seFindInst(iv, alWrap((i + 1)), n, ucM, frefs, condNm, tVs, fVs)
		}
	}
}

// True when block `b` has at least one non-cold predecessor (so we never split cold-only blocks into hot code!).
// local
func xaAirR10seHasHotPredP(blks []any, p int64, nb int64, bnm string) any {
	if (p >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, p)
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) &&
			(!(alTruthy(xaAirVHasAttrP(at, "cold")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "pwf-cold")))) &&
			alTruthy(xaAirR9umRefsBlkP(xaAirTermArgs(tm), bnm))) {
			return true
		} else {
			return xaAirR10seHasHotPredP(blks, alWrap((p + 1)), nb, bnm)
		}
	}
}

// local
func xaAirR10seFind(blks []any, b int64, nb int64, bi any, ucM any, frefs any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		bnm := alStr(xaAirBlkName(blk))
		if ((tm == nil) ||
			alTruthy(xaAirVHasAttrP(at, "cold")) ||
			alTruthy(xaAirVHasAttrP(at, "pwf-cold")) ||
			((b > 0) && (!(alTruthy(xaAirR10seHasHotPredP(blks, 0, nb, bnm))))) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(xaAirTermArgs(tm)) == 3))) {
			return xaAirR10seFind(blks, alWrap((b + 1)), nb, bi, ucM, frefs)
		} else {
			tas := xaAirTermArgs(tm)
			c0 := nth(0, tas)
			rt := nth(1, tas)
			rf := nth(2, tas)
			if ((!(alEq(xaAirVOpTag(rt), alSym("blk-ref")))) ||
				(!(alEq(xaAirVOpTag(rf), alSym("blk-ref")))) ||
				alEqual(alStr(xaAirVOpArg1(rt)), alStr(xaAirVOpArg1(rf)))) {
				return xaAirR10seFind(blks, alWrap((b + 1)), nb, bi, ucM, frefs)
			} else {
				cnm := func() any { if alEq(xaAirVOpTag(c0), alSym("var")) { return xaAirVOpArg1(c0) }; return "" }()
				tvs := xaAirR4CollectVarsOps(xaAirVOpArg2(rt), map[any]any{})
				fvs := xaAirR4CollectVarsOps(xaAirVOpArg2(rf), map[any]any{})
				iv := xaAirBlkInsts(blk)
				ih := xaAirR10seFindInst(iv, 0, alLen(iv), ucM, frefs, cnm, tvs, fvs)
				if (ih == nil) {
					return xaAirR10seFind(blks, alWrap((b + 1)), nb, bi, ucM, frefs)
				} else {
					isT := nth(2, ih)
					tgtNm := alStr(xaAirVOpArg1(func() any { if alTruthy(isT) { return rt }; return rf }()))
					ti := alGet(bi, tgtNm)
					if ((!(ti == nil)) && alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, ti)), "loop-header"))) {
						return []any{b, nth(0, ih), isT}
					} else {
						return xaAirR10seFind(blks, alWrap((b + 1)), nb, bi, ucM, frefs)
					}
				}
			}
		}
	}
}

// local
func xaAirR10seInsAfter(blks []any, i int64, nb int64, at int64, nb1 any, nb2 any, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(reverse(acc))
	} else if (i == at) {
		return xaAirR10seInsAfter(blks, alWrap((i + 1)), nb, at, nb1, nb2, alCons(nb2, alCons(nb1, acc)))
	} else {
		return xaAirR10seInsAfter(blks, alWrap((i + 1)), nb, at, nb1, nb2, alCons(alVecRef(blks, i), acc))
	}
}

// local
func xaAirR10seDropI(iv []any, i int64, n int64, di int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR10seDropI(
			iv,
			alWrap((i + 1)),
			n,
			di,
			func() any { if (i == di) { return acc }; return alCons(alVecRef(iv, i), acc) }(),
		)
	}
}

// local
func xaAirR10seRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 2) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
			frefs := xaAirUivFactRefs(fn, blks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			hit := xaAirR10seFind(blks, 0, nb, bi, ucM, frefs)
			if (hit == nil) {
				return fn
			} else {
				b := nth(0, hit)
				di := nth(1, hit)
				isT := nth(2, hit)
				blk := alVecRef(blks, b)
				iv := xaAirBlkInsts(blk)
				tm := xaAirBlkTerm(blk)
				tas := xaAirTermArgs(tm)
				sins := alVecRef(iv, di)
				enm := xaAirOptLoopFreshBlk("_r10se_", alStr(b), 0, bi, map[any]any{})
				eref := []any{alSym("blk-ref"), enm, nil}
				tref := func() any { if alTruthy(isT) { return nth(1, tas) }; return nth(2, tas) }()
				ntas := func() any { if alTruthy(isT) { return []any{nth(0, tas), eref, nth(2, tas)} }; return []any{nth(0, tas), nth(1, tas), eref} }()
				nb1 := xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirR10seDropI(iv, 0, alLen(iv), di, nil),
					xaAirMkTerm("br", ntas, xaAirTermSrc(tm), xaAirTermAttrs(tm)),
					xaAirBlkAttrs(blk),
				)
				nb2 := xaAirMkBlk(
					-1,
					enm,
					nil,
					xaAirListToVec([]any{sins}),
					xaAirMkTerm("jump", []any{tref}, xaAirTermSrc(tm), nil),
					nil,
				)
				b1 := xaAirR10seInsAfter(blks, 0, nb, b, nb1, nb2, nil)
				return xaAirR10seRounds(xaAirOptRebuildFn(fn, b1), alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR10SinkEdgeAluFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR10seRounds(fn, 4)
	}
}

// local
func xaAirR11ucCmpOpP(op string) any {
	return (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge"))
}

// Collect entry-block `b0` params carrying `(fix)` that are unchanged across every backedge to `b0` (or `pc[0] <= 2`).
// local
func xaAirR11ucInvFixPs(ps any, idx int64, blks []any, nb int64, b0nm string, b0Np any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		ok := alAnd(
			alEqual(alStr(xaAirVParamType(p)), "val"),
			func() any {
				return alAnd(
					(xaListLen(p) >= 3),
					func() any {
						return alAnd(
							xaAirR5sbHasFixP(nth(2, p)),
							func() any {
								return alOr(b0Np, func() any { return xaAirR5uaParamAliasOf(blks, 0, nb, b0nm, idx, pnm, pnm) })
							},
						)
					},
				)
			},
		)
		return xaAirR11ucInvFixPs(
			alTail(ps),
			alWrap((idx + 1)),
			blks,
			nb,
			b0nm,
			b0Np,
			func() any { if alTruthy(ok) { return alPut(m, pnm, true) }; return m }(),
		)
	}
}

// Scan `iv` for `i64` `d = (l.shl x 3)` (`x` also `i64` with `sw[x] <= 56`) -> `sh3-m[d] = x`,
// and `d = (l.val.bits p)` (`p` in `inv-m`) -> `vb-m[d] = p`.
// local
func xaAirR11ucScanIv(iv []any, i int64, n int64, vt any, swM any, invM any, sh3M any, vbM any) any {
	if (i >= n) {
		return alCons(sh3M, vbM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			x := xaAirVOpArg1(nth(0, as))
			wx := alGet(swM, x)
			return xaAirR11ucScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				swM,
				invM,
				func() any { if ((!(wx == nil)) && (wx > 0) && (wx <= 56)) { return alPut(sh3M, d, x) }; return sh3M }(),
				vbM,
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(invM, xaAirVOpArg1(alHead(as)))) {
			return xaAirR11ucScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				swM,
				invM,
				sh3M,
				alPut(vbM, d, xaAirVOpArg1(alHead(as))),
			)
		} else {
			return xaAirR11ucScanIv(iv, alWrap((i + 1)), n, vt, swM, invM, sh3M, vbM)
		}
	}
}

// local
func xaAirR11ucScanBlks(blks []any, b int64, nb int64, vt any, swM any, invM any, sh3M any, vbM any) any {
	if (b >= nb) {
		return alCons(sh3M, vbM)
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR11ucScanIv(iv, 0, alLen(iv), vt, swM, invM, sh3M, vbM)
		return xaAirR11ucScanBlks(blks, alWrap((b + 1)), nb, vt, swM, invM, alHead(r), alTail(r))
	}
}

// Reuse any existing `(l.sar (l.val.bits p) 3)` already in `b0`, storing `(cons s3-var def-idx)` so uses in `b0`
// only reuse it strictly after `def-idx` (guaranteeing SSA dominance in `b0` and across all `b >= 1`!).
// local
func xaAirR11ucB0Exist(iv []any, i int64, n int64, invM any, vb0M any, exM any) any {
	if (i >= n) {
		return exM
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(invM, xaAirVOpArg1(alHead(as)))) {
			return xaAirR11ucB0Exist(iv, alWrap((i + 1)), n, invM, alPut(vb0M, d, xaAirVOpArg1(alHead(as))), exM)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(vb0M, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			p := alGet(vb0M, xaAirVOpArg1(nth(0, as)))
			return xaAirR11ucB0Exist(
				iv,
				alWrap((i + 1)),
				n,
				invM,
				vb0M,
				func() any { if alHas(exM, p) { return exM }; return alPut(exM, p, alCons(d, i)) }(),
			)
		} else {
			return xaAirR11ucB0Exist(iv, alWrap((i + 1)), n, invM, vb0M, exM)
		}
	}
}

// local
func xaAirR11ucGetS3(p string, b int64, curI int64, exM any, hoistM any, vt any, tk any) any {
	ex := alGet(exM, p)
	if ((!(ex == nil)) && ((b > 0) || (alTail(ex) < curI))) {
		return []any{alHead(ex), hoistM, tk}
	} else if alHas(hoistM, p) {
		return []any{nth(1, alGet(hoistM, p)), hoistM, tk}
	} else {
		hv := xaAirOptLoopFreshBlk("_r11cb_", "", alLen(tk), vt, tk)
		tk1 := alPut(tk, hv, true)
		hs := xaAirOptLoopFreshBlk("_r11cs_", "", alLen(tk1), vt, tk1)
		tk2 := alPut(tk1, hs, true)
		return []any{hs, alPut(hoistM, p, []any{hv, hs}), tk2}
	}
}

// local
func xaAirR11ucRwIv(iv []any, i int64, n int64, b int64, pe0 int64, sh3M any, vbM any, exM any, hoistM any, vt any, tk any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			hoistM,
			tk,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if (!((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alTruthy(xaAirR11ucCmpOpP(op)) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")))) {
			return xaAirR11ucRwIv(
				iv,
				alWrap((i + 1)),
				n,
				b,
				pe0,
				sh3M,
				vbM,
				exM,
				hoistM,
				vt,
				tk,
				alCons(ins, acc),
				chg,
			)
		} else {
			v0 := xaAirVOpArg1(nth(0, as))
			v1 := xaAirVOpArg1(nth(1, as))
			hoistOk := ((b > 0) || (i >= pe0))
			if (alHas(sh3M, v0) && alHas(sh3M, v1)) {
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					[]any{[]any{alSym("var"), alGet(sh3M, v0)}, []any{alSym("var"), alGet(sh3M, v1)}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
				return xaAirR11ucRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					pe0,
					sh3M,
					vbM,
					exM,
					hoistM,
					vt,
					tk,
					alCons(ni, acc),
					true,
				)
			} else if (alTruthy(hoistOk) && alHas(sh3M, v0) && alHas(vbM, v1)) {
				sr := xaAirR11ucGetS3(alGet(vbM, v1), b, i, exM, hoistM, vt, tk)
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					[]any{[]any{alSym("var"), alGet(sh3M, v0)}, []any{alSym("var"), nth(0, sr)}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
				return xaAirR11ucRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					pe0,
					sh3M,
					vbM,
					exM,
					nth(1, sr),
					vt,
					nth(2, sr),
					alCons(ni, acc),
					true,
				)
			} else if (alTruthy(hoistOk) && alHas(vbM, v0) && alHas(sh3M, v1)) {
				sr := xaAirR11ucGetS3(alGet(vbM, v0), b, i, exM, hoistM, vt, tk)
				ni := xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					[]any{[]any{alSym("var"), nth(0, sr)}, []any{alSym("var"), alGet(sh3M, v1)}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
				return xaAirR11ucRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					pe0,
					sh3M,
					vbM,
					exM,
					nth(1, sr),
					vt,
					nth(2, sr),
					alCons(ni, acc),
					true,
				)
			} else {
				return xaAirR11ucRwIv(
					iv,
					alWrap((i + 1)),
					n,
					b,
					pe0,
					sh3M,
					vbM,
					exM,
					hoistM,
					vt,
					tk,
					alCons(ins, acc),
					chg,
				)
			}
		}
	}
}

// local
func xaAirR11ucRwBlks(blks []any, b int64, nb int64, pe0 int64, sh3M any, vbM any, exM any, hoistM any, vt any, tk any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(),
			hoistM,
			chg,
		}
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR11ucRwIv(iv, 0, alLen(iv), b, pe0, sh3M, vbM, exM, hoistM, vt, tk, nil, nil)
		if alTruthy(nth(3, r)) {
			return xaAirR11ucRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				pe0,
				sh3M,
				vbM,
				exM,
				nth(1, r),
				vt,
				nth(2, r),
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				), acc),
				true,
			)
		} else {
			return xaAirR11ucRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				pe0,
				sh3M,
				vbM,
				exM,
				nth(1, r),
				vt,
				nth(2, r),
				alCons(blk, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR11ucHoistIs(ks any, hoistM any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		pnm := alHead(ks)
		pr := alGet(hoistM, pnm)
		hv := nth(0, pr)
		hs := nth(1, pr)
		i1 := xaAirMkInst(
			[]any{[]any{hv, "i64"}},
			"l.val.bits",
			[]any{[]any{alSym("var"), pnm}},
			nil,
			nil,
			nil,
		)
		i2 := xaAirMkInst(
			[]any{[]any{hs, "i64"}},
			"l.sar",
			[]any{[]any{alSym("var"), hv}, []any{alSym("imm-i"), 3}},
			nil,
			nil,
			nil,
		)
		return xaAirR11ucHoistIs(alTail(ks), hoistM, alCons(i2, alCons(i1, acc)))
	}
}

// local
func xaAirR11ucPrefixEnd(iv []any, i int64, n int64) any {
	if (i >= n) {
		return i
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "h.refine") || alEqual(op, "h.arena.enter") || alEqual(op, "h.arena.exit")) {
			return xaAirR11ucPrefixEnd(iv, alWrap((i + 1)), n)
		} else {
			return i
		}
	}
}

func xaAirOptR11UntagCmpFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
				b0 := alVecRef(blks, 0)
				b0nm := alStr(xaAirBlkName(b0))
				b0Np := (func() any {
					c := alGet(pc, 0)
					if (c == nil) {
						return 0
					} else {
						return c
					}
				}() <= 2)
				invM := func() any { if alTruthy(b0Np) { return xaAirR11ucInvFixPs(xaAirBlkParams(b0), 0, blks, nb, b0nm, true, map[any]any{}) }; return map[any]any{} }()
				swM := nth(
					0,
					xaAirR5uaScanRpo(rpo, blks, vt, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
				)
				sr := xaAirR11ucScanBlks(blks, 0, nb, vt, swM, invM, map[any]any{}, map[any]any{})
				sh3M := alHead(sr)
				vbM := alTail(sr)
				if (alLen(sh3M) == 0) {
					return fn
				} else {
					iv0 := xaAirBlkInsts(b0)
					pe0 := xaAirR11ucPrefixEnd(iv0, 0, alLen(iv0))
					exM := xaAirR11ucB0Exist(iv0, 0, alLen(iv0), invM, map[any]any{}, map[any]any{})
					rr := xaAirR11ucRwBlks(blks, 0, nb, pe0, sh3M, vbM, exM, map[any]any{}, vt, map[any]any{}, nil, nil)
					if (!(alTruthy(nth(2, rr)))) {
						return fn
					} else {
						b1 := nth(0, rr)
						hm := nth(1, rr)
						b2 := func() any {
							if (alLen(hm) == 0) {
								return b1
							} else {
								nb0 := alVecRef(b1, 0)
								niv0 := xaAirBlkInsts(nb0)
								pe := xaAirR11ucPrefixEnd(niv0, 0, alLen(niv0))
								his := xaAirR11ucHoistIs(mapKeys(hm), hm, nil)
								fiv := xaAirListToVec(
									xaAppendFast(
										reverse(xaAirOptGvnPrefix(niv0, 0, pe, nil)),
										xaAppendFast(his, reverse(xaAirOptGvnPrefix(niv0, pe, alLen(niv0), nil))),
									),
								)
								return xaAirR2ApplyEdits(
									b1,
									0,
									nb,
									alPut(map[any]any{}, 0, xaAirMkBlk(0, b0nm, xaAirBlkParams(nb0), fiv, xaAirBlkTerm(nb0), xaAirBlkAttrs(nb0))),
									nil,
								)
							}
						}()
						return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2))
					}
				}
			}
		}
	}
}

// local
func xaAirR11ssI32OpP(op any, i32M any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		return alHas(i32M, xaAirVOpArg1(op))
	} else if alEq(tg, alSym("imm-i")) {
		v := xaAirVOpArg1(op)
		return alAnd(xaAirS3FixnumP(v), func() any { return ((v >= -2147483648) && (v <= 2147483647)) })
	} else {
		return nil
	}
}

// local
func xaAirR11ssX8OpP(op any, x8M any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		return alHas(x8M, xaAirVOpArg1(op))
	} else if alEq(tg, alSym("imm-i")) {
		v := xaAirVOpArg1(op)
		return alAnd(
			xaAirS3FixnumP(v),
			func() any {
				return (((v & 7) == 0) && (v >= -17179869184) && (v <= 17179869176))
			},
		)
	} else {
		return nil
	}
}

// local
func xaAirR11ssI32fParamP(p any) any {
	return alAnd(
		alEqual(alStr(xaAirVParamType(p)), "val"),
		func() any {
			return alAnd((xaListLen(p) >= 3), func() any { return xaAirR11ssI32fFs(nth(2, p), nil, nil) })
		},
	)
}

// local
func xaAirR11ssI32fFs(fs any, hf any, hr any) any {
	if (fs == nil) {
		return alAnd(hf, func() any { return hr })
	} else if alEqual(alStr(alHead(fs)), "fix") {
		return xaAirR11ssI32fFs(alTail(fs), true, hr)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		(xaListLen(alHead(fs)) == 3) &&
		alTruthy(xaAirS3FixnumP(nth(1, alHead(fs)))) &&
		alTruthy(xaAirS3FixnumP(nth(2, alHead(fs)))) &&
		(nth(1, alHead(fs)) >= -2147483648) &&
		(nth(2, alHead(fs)) <= 2147483647)) {
		return xaAirR11ssI32fFs(alTail(fs), hf, true)
	} else {
		return xaAirR11ssI32fFs(alTail(fs), hf, hr)
	}
}

// local
func xaAirR11ssCollectI32f(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR11ssCollectI32f(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR11ssCi32fPs(xaAirBlkParams(alVecRef(blks, b)), m),
		)
	}
}

// local
func xaAirR11ssCi32fPs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		return xaAirR11ssCi32fPs(
			alTail(ps),
			func() any { if alTruthy(xaAirR11ssI32fParamP(p)) { return alPut(m, xaAirVParamName(p), true) }; return m }(),
		)
	}
}

// local
func xaAirR11ssScanIv(iv []any, i int64, n int64, vt any, i32fM any, i32M any, x8M any, chg any) any {
	if (i >= n) {
		return []any{i32M, x8M, chg}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((d == nil) || (!(alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64")))) {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, i32M, x8M, chg)
		} else if ((!(alHas(i32M, d))) &&
			alEqual(op, "l.sext") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alTruthy(func() any {
				sty := alStr(xaAirVOpType(nth(1, as), vt))
				return (alEqual(sty, "i32") || alEqual(sty, "i16") || alEqual(sty, "i8") || alEqual(sty, "b1"))
			}())) {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, alPut(i32M, d, true), x8M, true)
		} else if ((!(alHas(i32M, d))) &&
			alEqual(op, "l.zext") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alTruthy(func() any {
				sty := alStr(xaAirVOpType(nth(1, as), vt))
				return (alEqual(sty, "i16") || alEqual(sty, "i8") || alEqual(sty, "b1"))
			}())) {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, alPut(i32M, d, true), x8M, true)
		} else if ((!(alHas(i32M, d))) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alTruthy(xaAirR11ssI32OpP(nth(1, as), i32M)) &&
			alTruthy(xaAirR11ssI32OpP(nth(2, as), i32M))) {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, alPut(i32M, d, true), x8M, true)
		} else if ((!(alHas(i32M, d))) &&
			alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(x8M, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, alPut(i32M, d, true), x8M, true)
		} else if ((!(alHas(x8M, d))) &&
			alEqual(op, "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(i32fM, xaAirVOpArg1(alHead(as)))) {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, i32M, alPut(x8M, d, true), true)
		} else if ((!(alHas(x8M, d))) &&
			alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(i32M, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, i32M, alPut(x8M, d, true), true)
		} else {
			return xaAirR11ssScanIv(iv, alWrap((i + 1)), n, vt, i32fM, i32M, x8M, chg)
		}
	}
}

// local
func xaAirR11ssScanBlks(blks []any, b int64, nb int64, vt any, i32fM any, i32M any, x8M any, chg any) any {
	if (b >= nb) {
		return []any{i32M, x8M, chg}
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR11ssScanIv(iv, 0, alLen(iv), vt, i32fM, i32M, x8M, chg)
		return xaAirR11ssScanBlks(blks, alWrap((b + 1)), nb, vt, i32fM, nth(0, r), nth(1, r), nth(2, r))
	}
}

// local
func xaAirR11ssEdgesOk(blks []any, b int64, nb int64, tnm string, pi int64, pn string, m any, isX8 any, seen any) any {
	if alEq(seen, alSym("bad")) {
		return alSym("bad")
	} else if (b >= nb) {
		return seen
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR11ssEdgesOk(blks, alWrap((b + 1)), nb, tnm, pi, pn, m, isX8, seen)
		} else {
			r := xaAirR11ssOpsOk(xaAirTermArgs(tm), tnm, pi, pn, m, isX8, seen)
			return xaAirR11ssEdgesOk(blks, alWrap((b + 1)), nb, tnm, pi, pn, m, isX8, r)
		}
	}
}

// local
func xaAirR11ssOpsOk(ops any, tnm string, pi int64, pn string, m any, isX8 any, seen any) any {
	if (alEq(seen, alSym("bad")) || (ops == nil)) {
		return seen
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), tnm)) {
			as := xaAirVOpArg2(o)
			if (pi >= xaListLen(as)) {
				return alSym("bad")
			} else {
				a := nth(pi, as)
				if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pn)) {
					return xaAirR11ssOpsOk(alTail(ops), tnm, pi, pn, m, isX8, seen)
				} else if alTruthy(func() any { if alTruthy(isX8) { return xaAirR11ssX8OpP(a, m) }; return xaAirR11ssI32OpP(a, m) }()) {
					return xaAirR11ssOpsOk(alTail(ops), tnm, pi, pn, m, isX8, true)
				} else {
					return alSym("bad")
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR11ssOpsOk(alCons(nth(2, o), alTail(ops)), tnm, pi, pn, m, isX8, seen)
		} else {
			return xaAirR11ssOpsOk(alTail(ops), tnm, pi, pn, m, isX8, seen)
		}
	}
}

// local
func xaAirR11ssScanPs(ps any, pi int64, blks []any, nb int64, tnm string, i32M any, x8M any, chg any) any {
	if (ps == nil) {
		return []any{i32M, x8M, chg}
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		if (!(alEqual(alStr(xaAirVParamType(p)), "i64"))) {
			return xaAirR11ssScanPs(alTail(ps), alWrap((pi + 1)), blks, nb, tnm, i32M, x8M, chg)
		} else {
			ok32 := ((!(alHas(i32M, pn))) &&
				alEq(xaAirR11ssEdgesOk(blks, 0, nb, tnm, pi, pn, i32M, nil, nil), true))
			okx8 := ((!(alHas(x8M, pn))) && alEq(xaAirR11ssEdgesOk(blks, 0, nb, tnm, pi, pn, x8M, true, nil), true))
			return xaAirR11ssScanPs(
				alTail(ps),
				alWrap((pi + 1)),
				blks,
				nb,
				tnm,
				func() any { if alTruthy(ok32) { return alPut(i32M, pn, true) }; return i32M }(),
				func() any { if alTruthy(okx8) { return alPut(x8M, pn, true) }; return x8M }(),
				alOr(chg, func() any { return alOr(ok32, func() any { return okx8 }) }),
			)
		}
	}
}

// local
func xaAirR11ssScanPblks(blks []any, b int64, nb int64, it any, i32M any, x8M any, chg any) any {
	if (b >= nb) {
		return []any{i32M, x8M, chg}
	} else {
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(it, bnm)) {
			return xaAirR11ssScanPblks(blks, alWrap((b + 1)), nb, it, i32M, x8M, chg)
		} else {
			r := xaAirR11ssScanPs(xaAirBlkParams(blk), 0, blks, nb, bnm, i32M, x8M, chg)
			return xaAirR11ssScanPblks(blks, alWrap((b + 1)), nb, it, nth(0, r), nth(1, r), nth(2, r))
		}
	}
}

// local
func xaAirR11ssFix(blks []any, nb int64, it any, vt any, i32fM any, i32M any, x8M any, rem int64) any {
	if (rem <= 0) {
		return alCons(i32M, x8M)
	} else {
		r1 := xaAirR11ssScanBlks(blks, 0, nb, vt, i32fM, i32M, x8M, nil)
		r2 := xaAirR11ssScanPblks(blks, 1, nb, it, nth(0, r1), nth(1, r1), nth(2, r1))
		if alTruthy(nth(2, r2)) {
			return xaAirR11ssFix(blks, nb, it, vt, i32fM, nth(0, r2), nth(1, r2), alWrap((rem - 1)))
		} else {
			return alCons(nth(0, r2), nth(1, r2))
		}
	}
}

// local
func xaAirR11ssCollectMaps(blks []any, b int64, nb int64, i32M any, m8 any, trM any, srM any) any {
	if (b >= nb) {
		return alCons(trM, srM)
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR11ssCmIv(iv, 0, alLen(iv), i32M, m8, trM, srM)
		return xaAirR11ssCollectMaps(blks, alWrap((b + 1)), nb, i32M, m8, alHead(r), alTail(r))
	}
}

// local
func xaAirR11ssCmIv(iv []any, i int64, n int64, i32M any, m8 any, trM any, srM any) any {
	if (i >= n) {
		return alCons(trM, srM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.trunc") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(i32M, xaAirVOpArg1(nth(1, as)))) {
			return xaAirR11ssCmIv(iv, alWrap((i + 1)), n, i32M, m8, alPut(trM, d, xaAirVOpArg1(nth(1, as))), srM)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(m8, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR11ssCmIv(iv, alWrap((i + 1)), n, i32M, m8, trM, alPut(srM, d, xaAirVOpArg1(nth(0, as))))
		} else {
			return xaAirR11ssCmIv(iv, alWrap((i + 1)), n, i32M, m8, trM, srM)
		}
	}
}

// Collect all rewrite candidates `d -> rep` without deleting yet, transitively resolve chains (`d2 -> d1 -> x`)
// so NO surviving reference can ever name a deleted instruction, then drop only resolved keys and substitute!
// local
func xaAirR11ssFindIv(fn any, blks []any, iv []any, i int64, n int64, trM any, srM any, subM any) any {
	if (i >= n) {
		return subM
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		rep := func() any {
			if ((!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				alEqual(op, "l.sext") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alHas(trM, xaAirVOpArg1(nth(1, as))) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
				return alGet(trM, xaAirVOpArg1(nth(1, as)))
			} else if ((!(d == nil)) &&
				(xaAirInstFacts(ins) == nil) &&
				alEqual(op, "l.shl") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alHas(srM, xaAirVOpArg1(nth(0, as))) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
				return alGet(srM, xaAirVOpArg1(nth(0, as)))
			} else {
				return nil
			}
		}()
		return xaAirR11ssFindIv(
			fn,
			blks,
			iv,
			alWrap((i + 1)),
			n,
			trM,
			srM,
			func() any { if ((!(rep == nil)) && (!(alEqual(rep, d)))) { return alPut(subM, d, rep) }; return subM }(),
		)
	}
}

// local
func xaAirR11ssFindBlks(fn any, blks []any, b int64, nb int64, trM any, srM any, subM any) any {
	if (b >= nb) {
		return subM
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR11ssFindBlks(
			fn,
			blks,
			alWrap((b + 1)),
			nb,
			trM,
			srM,
			xaAirR11ssFindIv(fn, blks, iv, 0, alLen(iv), trM, srM, subM),
		)
	}
}

// local
func xaAirR11ssChase(v any, rawM any, fuel int64) any {
	if (fuel <= 0) {
		return nil
	} else if alHas(rawM, v) {
		return xaAirR11ssChase(alGet(rawM, v), rawM, alWrap((fuel - 1)))
	} else {
		return v
	}
}

// local
func xaAirR11ssResolve(ks any, rawM any, outM any) any {
	if (ks == nil) {
		return outM
	} else {
		d := alHead(ks)
		fin := xaAirR11ssChase(alGet(rawM, d), rawM, 32)
		return xaAirR11ssResolve(
			alTail(ks),
			rawM,
			func() any { if ((!(fin == nil)) && (!(alEqual(fin, d)))) { return alPut(outM, d, []any{alSym("var"), fin}) }; return outM }(),
		)
	}
}

// local
func xaAirR11ssDropIv(iv []any, i int64, n int64, dropM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) && alHas(dropM, d)) {
			return xaAirR11ssDropIv(iv, alWrap((i + 1)), n, dropM, acc, true)
		} else {
			return xaAirR11ssDropIv(iv, alWrap((i + 1)), n, dropM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR11ssDropBlks(blks []any, b int64, nb int64, dropM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR11ssDropIv(iv, 0, alLen(iv), dropM, nil, nil)
		nbk := func() any {
			if alTruthy(alTail(r)) {
				return xaAirMkBlk(
					b,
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
		return xaAirR11ssDropBlks(blks, alWrap((b + 1)), nb, dropM, alCons(nbk, acc))
	}
}

// local
func xaAirR11ssRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			vt := xaAirFnValtbl(fn)
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			i32fM := xaAirR11ssCollectI32f(blks, 0, nb, map[any]any{})
			fx_2 := xaAirR11ssFix(blks, nb, it, vt, i32fM, map[any]any{}, map[any]any{}, 4)
			m8 := xaAirR6R3lpCollectM8(blks, nb, nil, vt)
			cm := xaAirR11ssCollectMaps(blks, 0, nb, alHead(fx_2), m8, map[any]any{}, map[any]any{})
			if ((alLen(alHead(cm)) == 0) && (alLen(alTail(cm)) == 0)) {
				return fn
			} else {
				rawM := xaAirR11ssFindBlks(fn, blks, 0, nb, alHead(cm), alTail(cm), map[any]any{})
				subM := func() any { if (alLen(rawM) == 0) { return map[any]any{} }; return xaAirR11ssResolve(mapKeys(rawM), rawM, map[any]any{}) }()
				if (alLen(subM) == 0) {
					return fn
				} else {
					b0 := xaAirR11ssDropBlks(blks, 0, nb, subM, nil)
					b1 := xaAirR5SubBlks(b0, 0, nb, subM, nil)
					f1 := xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, b1)))
					return xaAirR11ssRounds(f1, alWrap((rem - 1)))
				}
			}
		}
	}
}

func xaAirOptR11I32SextShlFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR11ssRounds(fn, 3)
	}
}

// Map `v -> (untagged-i64-op)` for `(h.const (i K))` (`K` in `i32`) and `(l.fix.word (l.shl u 3)) (tag0)`.
// local
func xaAirR12fsScanIv(iv []any, i int64, n int64, shlM any, vm any) any {
	if (i >= n) {
		return vm
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(op, "h.const") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(as)))) &&
			(xaAirVOpArg1(alHead(as)) >= -2147483648) &&
			(xaAirVOpArg1(alHead(as)) <= 2147483647)) {
			return xaAirR12fsScanIv(
				iv,
				alWrap((i + 1)),
				n,
				shlM,
				alPut(vm, d, []any{alSym("imm-i"), xaAirVOpArg1(alHead(as))}),
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.fix.word") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alTruthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")) &&
			alHas(shlM, xaAirVOpArg1(alHead(as)))) {
			return xaAirR12fsScanIv(
				iv,
				alWrap((i + 1)),
				n,
				shlM,
				alPut(vm, d, []any{alSym("var"), alGet(shlM, xaAirVOpArg1(alHead(as)))}),
			)
		} else {
			return xaAirR12fsScanIv(iv, alWrap((i + 1)), n, shlM, vm)
		}
	}
}

// local
func xaAirR12fsScanBlks(blks []any, b int64, nb int64, shlM any, vm any) any {
	if (b >= nb) {
		return vm
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR12fsScanBlks(
			blks,
			alWrap((b + 1)),
			nb,
			shlM,
			xaAirR12fsScanIv(iv, 0, alLen(iv), shlM, vm),
		)
	}
}

// local
func xaAirR12fsFactsOkP(fs any) any {
	return ((fs == nil) || (pairp(fs) && (alTail(fs) == nil) && alEqual(alStr(alHead(fs)), "fix")))
}

// local
func xaAirR12fsRwIv(iv []any, i int64, n int64, vm any, vt any, tk any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			tk,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "val") &&
			alTruthy(xaAirR12fsFactsOkP(xaAirInstFacts(ins))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(vm, xaAirVOpArg1(nth(1, as))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alHas(vm, xaAirVOpArg1(nth(2, as)))) {
			u0 := alGet(vm, xaAirVOpArg1(nth(1, as)))
			u1 := alGet(vm, xaAirVOpArg1(nth(2, as)))
			du := xaAirOptLoopFreshBlk("_r12fs_u_", "", alLen(tk), vt, tk)
			tk1 := alPut(tk, du, true)
			ds := xaAirOptLoopFreshBlk("_r12fs_s_", "", alLen(tk1), vt, tk1)
			tk2 := alPut(tk1, ds, true)
			iSel := xaAirMkInst(
				[]any{[]any{du, "i64"}},
				"l.select",
				[]any{nth(0, as), u0, u1},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			iShl := xaAirMkInst(
				[]any{[]any{ds, "i64"}},
				"l.shl",
				[]any{[]any{alSym("var"), du}, []any{alSym("imm-i"), 3}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			iFw := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.fix.word",
				[]any{[]any{alSym("var"), ds}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				[]any{[]any{"tag0", true}},
			)
			return xaAirR12fsRwIv(
				iv,
				alWrap((i + 1)),
				n,
				vm,
				vt,
				tk2,
				alCons(iFw, alCons(iShl, alCons(iSel, acc))),
				true,
			)
		} else {
			return xaAirR12fsRwIv(iv, alWrap((i + 1)), n, vm, vt, tk, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR12fsRwBlks(blks []any, b int64, nb int64, vm any, vt any, tk any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR12fsRwIv(iv, 0, alLen(iv), vm, vt, tk, nil, nil)
		if alTruthy(nth(2, r)) {
			return xaAirR12fsRwBlks(
				blks,
				alWrap((b + 1)),
				nb,
				vm,
				vt,
				nth(1, r),
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				), acc),
				true,
			)
		} else {
			return xaAirR12fsRwBlks(blks, alWrap((b + 1)), nb, vm, vt, nth(1, r), alCons(blk, acc), chg)
		}
	}
}

// local
func xaAirR12fsRounds(fn any, rem int64, chg any) any {
	if (rem <= 0) {
		return alCons(fn, chg)
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 1) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return alCons(fn, chg)
		} else {
			vt := xaAirFnValtbl(fn)
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			i32fM := xaAirR11ssCollectI32f(blks, 0, nb, map[any]any{})
			i32M := alHead(xaAirR11ssFix(blks, nb, it, vt, i32fM, map[any]any{}, map[any]any{}, 4))
			shlM := xaAirR10fmScanShlBlks(
				blks,
				0,
				nb,
				xaAirR12fsI32ToSw(mapKeys(i32M), map[any]any{}),
				map[any]any{},
			)
			vm := xaAirR12fsScanBlks(blks, 0, nb, shlM, map[any]any{})
			if (alLen(vm) == 0) {
				return alCons(fn, chg)
			} else {
				rr := xaAirR12fsRwBlks(blks, 0, nb, vm, vt, map[any]any{}, nil, nil)
				if (!alTruthy(alTail(rr))) {
					return alCons(fn, chg)
				} else {
					f1 := xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(rr))))
					return xaAirR12fsRounds(f1, alWrap((rem - 1)), true)
				}
			}
		}
	}
}

// local
func xaAirR12fsI32ToSw(ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirR12fsI32ToSw(alTail(ks), alPut(m, alHead(ks), 32))
	}
}

func xaAirOptR12UnboxFixSelFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return alHead(xaAirR12fsRounds(fn, 4, nil))
	}
}

// Classify `h.const` vars by truthiness: `nil -> 0`, `t` or `(i K)` -> `1`!
// local
func xaAirR12nmScanCIv(iv []any, i int64, n int64, cm any) any {
	if (i >= n) {
		return cm
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) && alEqual(op, "h.const") && (xaListLen(as) == 1)) {
			a := alHead(as)
			tg := xaAirVOpTag(a)
			if alEq(tg, alSym("imm-nil")) {
				return xaAirR12nmScanCIv(iv, alWrap((i + 1)), n, alPut(cm, d, 0))
			} else if (alEq(tg, alSym("imm-t")) || alEq(tg, alSym("imm-i"))) {
				return xaAirR12nmScanCIv(iv, alWrap((i + 1)), n, alPut(cm, d, 1))
			} else {
				return xaAirR12nmScanCIv(iv, alWrap((i + 1)), n, cm)
			}
		} else {
			return xaAirR12nmScanCIv(iv, alWrap((i + 1)), n, cm)
		}
	}
}

// local
func xaAirR12nmScanCBlks(blks []any, b int64, nb int64, cm any) any {
	if (b >= nb) {
		return cm
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR12nmScanCBlks(blks, alWrap((b + 1)), nb, xaAirR12nmScanCIv(iv, 0, alLen(iv), cm))
	}
}

// Also classify `(l.select cond a b)` where `a, b` are in `cm` with opposite nilness -> `(list cond a-nil b-nil)`!
// local
func xaAirR12nmScanSIv(iv []any, i int64, n int64, cm any, sm any) any {
	if (i >= n) {
		return sm
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(cm, xaAirVOpArg1(nth(1, as))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alHas(cm, xaAirVOpArg1(nth(2, as)))) {
			return xaAirR12nmScanSIv(
				iv,
				alWrap((i + 1)),
				n,
				cm,
				alPut(sm, d, []any{nth(0, as), alGet(cm, xaAirVOpArg1(nth(1, as))), alGet(cm, xaAirVOpArg1(nth(2, as)))}),
			)
		} else {
			return xaAirR12nmScanSIv(iv, alWrap((i + 1)), n, cm, sm)
		}
	}
}

// local
func xaAirR12nmScanSBlks(blks []any, b int64, nb int64, cm any, sm any) any {
	if (b >= nb) {
		return sm
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR12nmScanSBlks(blks, alWrap((b + 1)), nb, cm, xaAirR12nmScanSIv(iv, 0, alLen(iv), cm, sm))
	}
}

// Verify `pnm` has `uc == 1` used ONLY in `vb = (l.val.bits pnm)` (`uc[vb] == 1`) used ONLY in `(l.eq|l.ne vb (i 7))`.
// local
func xaAirR12nmFindVb(blks []any, b int64, nb int64, pnm string) any {
	if (b >= nb) {
		return nil
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirR12nmFvbIv(iv, 0, alLen(iv), pnm)
		if (!(r == nil)) {
			return r
		} else {
			return xaAirR12nmFindVb(blks, alWrap((b + 1)), nb, pnm)
		}
	}
}

// local
func xaAirR12nmFvbIv(iv []any, i int64, n int64, pnm string) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), pnm)) {
			return d
		} else {
			return xaAirR12nmFvbIv(iv, alWrap((i + 1)), n, pnm)
		}
	}
}

// local
func xaAirR12nmHasEq7Blks(blks []any, b int64, nb int64, vb string) any {
	if (b >= nb) {
		return nil
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		if alTruthy(xaAirR12nmHeq7Iv(iv, 0, alLen(iv), vb)) {
			return true
		} else {
			return xaAirR12nmHasEq7Blks(blks, alWrap((b + 1)), nb, vb)
		}
	}
}

// local
func xaAirR12nmHeq7Iv(iv []any, i int64, n int64, vb string) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			(xaListLen(as) == 2) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, as)), vb) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 7)) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), vb) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(0, as)), 7)))) {
			return true
		} else {
			return xaAirR12nmHeq7Iv(iv, alWrap((i + 1)), n, vb)
		}
	}
}

// local
func xaAirR12nmCheckRef(ref any, mnm string, pidx int64, cm any, sm any, cnt int64) any {
	if (!(alEq(xaAirVOpTag(ref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(ref)), mnm))) {
		return cnt
	} else {
		as := xaAirVOpArg2(ref)
		if (pidx >= xaListLen(as)) {
			return -1
		} else {
			a := nth(pidx, as)
			if (alEq(xaAirVOpTag(a), alSym("var")) &&
				(alHas(cm, xaAirVOpArg1(a)) || alHas(sm, xaAirVOpArg1(a)))) {
				return alWrap((cnt + 1))
			} else {
				return -1
			}
		}
	}
}

// local
func xaAirR12nmCheckEdges(blks []any, b int64, nb int64, mb int64, mnm string, pidx int64, cm any, sm any, cnt int64) any {
	if (cnt < 0) {
		return -1
	} else if (b >= nb) {
		return cnt
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if (tm == nil) {
			return xaAirR12nmCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, cm, sm, cnt)
		} else {
			top := alStr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
				r0 := nth(0, tas)
				h := (alEq(xaAirVOpTag(r0), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(r0)), mnm))
				if (alTruthy(h) && (b == mb)) {
					return -1
				} else {
					return xaAirR12nmCheckEdges(
						blks,
						alWrap((b + 1)),
						nb,
						mb,
						mnm,
						pidx,
						cm,
						sm,
						xaAirR12nmCheckRef(r0, mnm, pidx, cm, sm, cnt),
					)
				}
			} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
				r1 := nth(1, tas)
				r2 := nth(2, tas)
				h1 := (alEq(xaAirVOpTag(r1), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(r1)), mnm))
				h2 := (alEq(xaAirVOpTag(r2), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(r2)), mnm))
				if ((alTruthy(h1) || alTruthy(h2)) && (b == mb)) {
					return -1
				} else {
					c1 := xaAirR12nmCheckRef(r1, mnm, pidx, cm, sm, cnt)
					c2 := func() any { if (c1 < 0) { return -1 }; return xaAirR12nmCheckRef(r2, mnm, pidx, cm, sm, c1) }()
					return xaAirR12nmCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, cm, sm, c2)
				}
			} else {
				if alTruthy(xaAirR9umRefsBlkP(tas, mnm)) {
					return -1
				} else {
					return xaAirR12nmCheckEdges(blks, alWrap((b + 1)), nb, mb, mnm, pidx, cm, sm, cnt)
				}
			}
		}
	}
}

// local
func xaAirR12nmFindPs(fn any, blks []any, nb int64, mb int64, mnm string, ps any, pidx int64, ucM any, cm any, sm any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		if (alEqual(alStr(xaAirVParamType(p)), "val") &&
			(xaAirVParamFacts(p) == nil) &&
			alEqual(alGet(ucM, pnm), 1) &&
			alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, pnm, true))) &&
			(xaAirR12nmCheckEdges(blks, 0, nb, mb, mnm, pidx, cm, sm, 0) >= 2)) {
			vb := xaAirR12nmFindVb(blks, 0, nb, pnm)
			if ((!(vb == nil)) &&
				alEqual(alGet(ucM, vb), 1) &&
				alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, vb, true))) &&
				alTruthy(xaAirR12nmHasEq7Blks(blks, 0, nb, vb))) {
				return []any{mb, mnm, pidx, pnm, vb}
			} else {
				return xaAirR12nmFindPs(fn, blks, nb, mb, mnm, alTail(ps), alWrap((pidx + 1)), ucM, cm, sm)
			}
		} else {
			return xaAirR12nmFindPs(fn, blks, nb, mb, mnm, alTail(ps), alWrap((pidx + 1)), ucM, cm, sm)
		}
	}
}

// local
func xaAirR12nmFind(fn any, blks []any, b int64, nb int64, pc any, it any, ucM any, cm any, sm any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		at := xaAirBlkAttrs(blk)
		ps := xaAirBlkParams(blk)
		k := func() any {
			c := alGet(pc, b)
			if (c == nil) {
				return 0
			} else {
				return c
			}
		}()
		if ((ps == nil) ||
			(k < 2) ||
			alTruthy(xaAirVHasAttrP(at, "loop-header")) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alHas(it, bnm)) {
			return xaAirR12nmFind(fn, blks, alWrap((b + 1)), nb, pc, it, ucM, cm, sm)
		} else {
			hit := xaAirR12nmFindPs(fn, blks, nb, b, bnm, ps, 0, ucM, cm, sm)
			if (!(hit == nil)) {
				return hit
			} else {
				return xaAirR12nmFind(fn, blks, alWrap((b + 1)), nb, pc, it, ucM, cm, sm)
			}
		}
	}
}

// local
func xaAirR12nmRwRef(ref any, mnm string, pidx int64, cm any, sm any, vt any, tk any) any {
	if (!(alEq(xaAirVOpTag(ref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(ref)), mnm))) {
		return []any{ref, nil, tk}
	} else {
		as := xaAirVOpArg2(ref)
		v := xaAirVOpArg1(nth(pidx, as))
		if alHas(cm, v) {
			return []any{
				[]any{
					alSym("blk-ref"),
					xaAirVOpArg1(ref),
					xaAirR9umSetNth(as, pidx, []any{alSym("imm-i"), alGet(cm, v)}, 0, nil),
				},
				nil,
				tk,
			}
		} else {
			sp := alGet(sm, v)
			dn := xaAirOptLoopFreshBlk("_r12nm_s_", "", alLen(tk), vt, tk)
			si := xaAirMkInst(
				[]any{[]any{dn, "i64"}},
				"l.select",
				[]any{nth(0, sp), []any{alSym("imm-i"), nth(1, sp)}, []any{alSym("imm-i"), nth(2, sp)}},
				nil,
				nil,
				nil,
			)
			return []any{
				[]any{
					alSym("blk-ref"),
					xaAirVOpArg1(ref),
					xaAirR9umSetNth(as, pidx, []any{alSym("var"), dn}, 0, nil),
				},
				[]any{si},
				alPut(tk, dn, true),
			}
		}
	}
}

// local
func xaAirR12nmRwIv(iv []any, i int64, n int64, vb string, pn string, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) && alEqual(d, vb)) {
			return xaAirR12nmRwIv(iv, alWrap((i + 1)), n, vb, pn, acc)
		} else if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			(xaListLen(as) == 2) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, as)), vb) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 7)) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), vb) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(0, as)), 7)))) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				op,
				[]any{[]any{alSym("var"), pn}, []any{alSym("imm-i"), 0}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR12nmRwIv(iv, alWrap((i + 1)), n, vb, pn, alCons(ni, acc))
		} else {
			return xaAirR12nmRwIv(iv, alWrap((i + 1)), n, vb, pn, alCons(ins, acc))
		}
	}
}

// local
func xaAirR12nmRwBlks(blks []any, b int64, nb int64, mb int64, mnm string, pidx int64, vb string, pn string, cm any, sm any, vt any, tk any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		iv1 := xaAirR12nmRwIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), vb, pn, nil)
		nps := func() any { if (b == mb) { return xaAirR9umSetNth(xaAirBlkParams(blk), pidx, []any{pn, "i64"}, 0, nil) }; return xaAirBlkParams(blk) }()
		tm0 := xaAirBlkTerm(blk)
		er := func() any {
			if (tm0 == nil) {
				return []any{tm0, nil, tk}
			} else {
				top := alStr(xaAirTermOp(tm0))
				tas := xaAirTermArgs(tm0)
				if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
					r0 := xaAirR12nmRwRef(nth(0, tas), mnm, pidx, cm, sm, vt, tk)
					return []any{
						xaAirMkTerm(top, []any{nth(0, r0)}, xaAirTermSrc(tm0), xaAirTermAttrs(tm0)),
						nth(1, r0),
						nth(2, r0),
					}
				} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
					r1 := xaAirR12nmRwRef(nth(1, tas), mnm, pidx, cm, sm, vt, tk)
					r2 := xaAirR12nmRwRef(nth(2, tas), mnm, pidx, cm, sm, vt, nth(2, r1))
					return []any{
						xaAirMkTerm(
							top,
							[]any{nth(0, tas), nth(0, r1), nth(0, r2)},
							xaAirTermSrc(tm0),
							xaAirTermAttrs(tm0),
						),
						xaAppendFast(nth(1, r1), nth(1, r2)),
						nth(2, r2),
					}
				} else {
					return []any{tm0, nil, tk}
				}
			}
		}()
		iv2 := func() any { if (nth(1, er) == nil) { return iv1 }; return xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(iv1, 0, alLen(iv1), nil)), nth(1, er))) }()
		return xaAirR12nmRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			mb,
			mnm,
			pidx,
			vb,
			pn,
			cm,
			sm,
			vt,
			nth(2, er),
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nps, iv2, nth(0, er), xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Simplify `(l.select (l.eq pn 0) 0 1)` -> `pn` (and `(l.select (l.ne pn 0) 1 0)` -> `pn`) when `pn` is known in `{0, 1}`!
// local
func xaAirR12nmFoldSelIv(fn any, blks []any, iv []any, i int64, n int64, pn string, eq0M any, ne0M any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			eq0M,
			ne0M,
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		if ((!(d == nil)) &&
			alEqual(op, "l.eq") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), pn) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0)) {
			return xaAirR12nmFoldSelIv(
				fn,
				blks,
				iv,
				alWrap((i + 1)),
				n,
				pn,
				alPut(eq0M, d, true),
				ne0M,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.ne") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), pn) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0)) {
			return xaAirR12nmFoldSelIv(
				fn,
				blks,
				iv,
				alWrap((i + 1)),
				n,
				pn,
				eq0M,
				alPut(ne0M, d, true),
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			((alHas(eq0M, xaAirVOpArg1(nth(0, as))) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 0) &&
					alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, as)), 1)) ||
				(alHas(ne0M, xaAirVOpArg1(nth(0, as))) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 1) &&
					alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, as)), 0))) &&
			alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, d, true)))) {
			return xaAirR12nmFoldSelIv(
				fn,
				blks,
				iv,
				alWrap((i + 1)),
				n,
				pn,
				eq0M,
				ne0M,
				alPut(subM, d, []any{alSym("var"), pn}),
				acc,
				true,
			)
		} else {
			return xaAirR12nmFoldSelIv(
				fn,
				blks,
				iv,
				alWrap((i + 1)),
				n,
				pn,
				eq0M,
				ne0M,
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR12nmFoldSelBlks(fn any, blks []any, b int64, nb int64, pn string, eq0M any, ne0M any, subM any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(),
			subM,
			chg,
		}
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR12nmFoldSelIv(fn, blks, iv, 0, alLen(iv), pn, eq0M, ne0M, subM, nil, nil)
		nbk := func() any {
			if alTruthy(nth(4, r)) {
				return xaAirMkBlk(
					b,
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
		return xaAirR12nmFoldSelBlks(
			fn,
			blks,
			alWrap((b + 1)),
			nb,
			pn,
			nth(1, r),
			nth(2, r),
			nth(3, r),
			alCons(nbk, acc),
			alOr(chg, func() any { return nth(4, r) }),
		)
	}
}

// local
func xaAirR12nmRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
			cm := xaAirR12nmScanCBlks(blks, 0, nb, map[any]any{})
			sm := func() any { if (alLen(cm) == 0) { return map[any]any{} }; return xaAirR12nmScanSBlks(blks, 0, nb, cm, map[any]any{}) }()
			hit := func() any { if (alLen(cm) == 0) { return nil }; return xaAirR12nmFind(fn, blks, 1, nb, pc, it, ucM, cm, sm) }()
			if (hit == nil) {
				return fn
			} else {
				pn := xaAirOptLoopFreshBlk("_r12nm_p_", "", 0, vt, map[any]any{})
				b1 := xaAirR12nmRwBlks(
					blks,
					0,
					nb,
					nth(0, hit),
					nth(1, hit),
					nth(2, hit),
					nth(4, hit),
					pn,
					cm,
					sm,
					vt,
					alPut(map[any]any{}, pn, true),
					nil,
				)
				f1 := xaAirOptRebuildFn(fn, b1)
				b1v := xaAirFnBlocks(f1)
				fr := xaAirR12nmFoldSelBlks(
					f1,
					b1v,
					0,
					alLen(b1v),
					pn,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nil,
					nil,
				)
				b2 := func() any { if alTruthy(nth(2, fr)) { return xaAirR5SubBlks(nth(0, fr), 0, alLen(b1v), nth(1, fr), nil) }; return b1v }()
				f2 := xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(f1, b2)))
				return xaAirR12nmRounds(f2, alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR12UnboxNilMparamFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR12nmRounds(fn, 4)
	}
}

// local
func xaAirR13IdomGet(idom any, b int64) any {
	if vecp(idom) {
		return alVecRef(idom, b)
	} else {
		return alGet(idom, b)
	}
}

// local
func xaAirR13DomP(idom any, a int64, b int64, fuel int64) any {
	if (a == b) {
		return true
	} else if ((b <= 0) || (fuel <= 0)) {
		return nil
	} else {
		p := xaAirR13IdomGet(idom, b)
		if ((p == nil) || (p < 0) || (p == b)) {
			return nil
		} else {
			return xaAirR13DomP(idom, a, p, alWrap((fuel - 1)))
		}
	}
}

// Collect natural-loop body blocks by backward DFS from each backedge `p -> h` (`dom(h, p)`).
// local
func xaAirR13LoopWalk(wl any, h int64, predsM any, seen any) any {
	if (wl == nil) {
		return seen
	} else {
		u := alHead(wl)
		if ((u == h) || alHas(seen, u)) {
			return xaAirR13LoopWalk(alTail(wl), h, predsM, alPut(seen, u, true))
		} else {
			return xaAirR13LoopWalk(xaAppendFast(alGet(predsM, u), alTail(wl)), h, predsM, alPut(seen, u, true))
		}
	}
}

// local
func xaAirR13LoopSuccs(tas any, b int64, bi any, idom any, nb int64, predsM any, lm any) any {
	if (tas == nil) {
		return lm
	} else {
		op := alHead(tas)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("sw-arm")) {
			return xaAirR13LoopSuccs(alCons(nth(2, op), alTail(tas)), b, bi, idom, nb, predsM, lm)
		} else if alEq(tg, alSym("blk-ref")) {
			h := alGet(bi, alStr(xaAirVOpArg1(op)))
			return xaAirR13LoopSuccs(
				alTail(tas),
				b,
				bi,
				idom,
				nb,
				predsM,
				func() any { if ((!(h == nil)) && alTruthy(xaAirR13DomP(idom, h, b, nb))) { return xaAirR13LoopWalk([]any{b}, h, predsM, alPut(lm, h, true)) }; return lm }(),
			)
		} else {
			return xaAirR13LoopSuccs(alTail(tas), b, bi, idom, nb, predsM, lm)
		}
	}
}

// local
func xaAirR13InLoopM(blks []any, b int64, nb int64, bi any, idom any, predsM any, lm any) any {
	if (b >= nb) {
		return lm
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		return xaAirR13InLoopM(
			blks,
			alWrap((b + 1)),
			nb,
			bi,
			idom,
			predsM,
			func() any { if (tm == nil) { return lm }; return xaAirR13LoopSuccs(xaAirTermArgs(tm), b, bi, idom, nb, predsM, lm) }(),
		)
	}
}

// local
func xaAirR13OpsCnt(ops any, nm string, acc int64) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(op), nm)) {
			return xaAirR13OpsCnt(alTail(ops), nm, alWrap((acc + 1)))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR13OpsCnt(xaAppendFast(xaAirVOpArg2(op), alTail(ops)), nm, acc)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR13OpsCnt(alCons(nth(2, op), alTail(ops)), nm, acc)
		} else {
			return xaAirR13OpsCnt(alTail(ops), nm, acc)
		}
	}
}

// local
func xaAirR13BlkUc(iv []any, i int64, n int64, nm string, acc int64) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirR13BlkUc(
			iv,
			alWrap((i + 1)),
			n,
			nm,
			xaAirR13OpsCnt(xaAirInstArgs(alVecRef(iv, i)), nm, acc),
		)
	}
}

// local
func xaAirR13BlkUsesVarP(blk any, nm string) any {
	iv := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	c1 := xaAirR13BlkUc(iv, 0, alLen(iv), nm, 0)
	c2 := func() any { if (tm == nil) { return c1 }; return xaAirR13OpsCnt(xaAirTermArgs(tm), nm, c1) }()
	return (c2 > 0)
}

// local
func xaAirR13UsesDomP(blks []any, k int64, nb int64, skipB int64, domB int64, nm string, idom any) any {
	if (k >= nb) {
		return true
	} else if (k == skipB) {
		return xaAirR13UsesDomP(blks, alWrap((k + 1)), nb, skipB, domB, nm, idom)
	} else if (alTruthy(xaAirR13BlkUsesVarP(alVecRef(blks, k), nm)) &&
		(!(alTruthy(xaAirR13DomP(idom, domB, k, nb))))) {
		return nil
	} else {
		return xaAirR13UsesDomP(blks, alWrap((k + 1)), nb, skipB, domB, nm, idom)
	}
}

// local
func xaAirR13sgFindDef(iv []any, i int64, n int64, nm string) any {
	if (i >= n) {
		return -1
	} else if alEqual(xaAirR4OneDst(alVecRef(iv, i)), nm) {
		return i
	} else {
		return xaAirR13sgFindDef(iv, alWrap((i + 1)), n, nm)
	}
}

// local
func xaAirR13sgMatchChain(iv []any, n int64, cnm string, vt any) any {
	ci := xaAirR13sgFindDef(iv, 0, n, cnm)
	if (ci < 0) {
		return nil
	} else {
		cins := alVecRef(iv, ci)
		cas := xaAirInstArgs(cins)
		if (!(alEqual(alStr(xaAirInstOp(cins)), "l.ult") &&
			(xaAirInstFacts(cins) == nil) &&
			(xaAirInstAttrs(cins) == nil) &&
			(xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")))) {
			return nil
		} else {
			anm := xaAirVOpArg1(nth(0, cas))
			nop := nth(1, cas)
			ai := xaAirR13sgFindDef(iv, 0, ci, anm)
			if (ai < 0) {
				return nil
			} else {
				ains := alVecRef(iv, ai)
				aas := xaAirInstArgs(ains)
				if (!(alEqual(alStr(xaAirInstOp(ains)), "l.add") &&
					(xaAirInstFacts(ains) == nil) &&
					(xaAirInstAttrs(ains) == nil) &&
					(xaListLen(aas) == 2))) {
					return nil
				} else {
					a0 := nth(0, aas)
					a1 := nth(1, aas)
					kp := func() any {
						if (alEq(xaAirVOpTag(a0), alSym("imm-i")) && alEq(xaAirVOpTag(a1), alSym("var"))) {
							return alCons(a0, a1)
						} else if (alEq(xaAirVOpTag(a1), alSym("imm-i")) && alEq(xaAirVOpTag(a0), alSym("var"))) {
							return alCons(a1, a0)
						} else {
							return nil
						}
					}()
					if (kp == nil) {
						return nil
					} else {
						kv := xaAirVOpArg1(alHead(kp))
						snm := xaAirVOpArg1(alTail(kp))
						si := func() any { if (alTruthy(xaAirS3FixnumP(kv)) && (kv >= 1) && (kv <= 1048576)) { return xaAirR13sgFindDef(iv, 0, ai, snm) }; return -1 }()
						if (si < 0) {
							return nil
						} else {
							sins := alVecRef(iv, si)
							sas := xaAirInstArgs(sins)
							if (alEqual(alStr(xaAirInstOp(sins)), "l.shl") &&
								(xaAirInstFacts(sins) == nil) &&
								(xaAirInstAttrs(sins) == nil) &&
								(xaListLen(sas) == 2) &&
								alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
								alEqual(alStr(xaAirVOpType(nth(0, sas), vt)), "i64") &&
								alEq(xaAirVOpTag(nth(1, sas)), alSym("imm-i")) &&
								alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, sas)))) &&
								(xaAirVOpArg1(nth(1, sas)) >= 1) &&
								(xaAirVOpArg1(nth(1, sas)) <= 16)) {
								return []any{ci, ai, si, anm, snm, xaAirVOpArg1(nth(0, sas)), xaAirVOpArg1(nth(1, sas)), kv, nop}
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

// local
func xaAirR13sgMatchBlk(fn any, blks []any, b int64, nb int64, bi any, vt any, pc any, it any, ucM any, dbM any, idom any, inLoopM any, hoistM any) any {
	blk := alVecRef(blks, b)
	at := xaAirBlkAttrs(blk)
	tm := xaAirBlkTerm(blk)
	bnm := alStr(xaAirBlkName(blk))
	if ((tm == nil) ||
		alHas(it, bnm) ||
		alTruthy(xaAirVHasAttrP(at, "cold")) ||
		alTruthy(xaAirVHasAttrP(at, "pwf-cold")) ||
		((b > 0) && (!(alTruthy(xaAirR10seHasHotPredP(blks, 0, nb, bnm))))) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(xaListLen(xaAirTermArgs(tm)) == 3))) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		c0 := nth(0, tas)
		rt := nth(1, tas)
		rf := nth(2, tas)
		if ((!(alEq(xaAirVOpTag(c0), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(rt), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(rf), alSym("blk-ref")))) ||
			(!(xaAirVOpArg2(rt) == nil)) ||
			(!(xaAirVOpArg2(rf) == nil))) {
			return nil
		} else {
			tnm := alStr(xaAirVOpArg1(rt))
			fnm := alStr(xaAirVOpArg1(rf))
			tb := alGet(bi, tnm)
			fb := alGet(bi, fnm)
			cnm := xaAirVOpArg1(c0)
			iv := xaAirBlkInsts(blk)
			n := alLen(iv)
			if ((tb == nil) ||
				(fb == nil) ||
				(tb <= 0) ||
				(fb <= 0) ||
				(tb == fb) ||
				(tb == b) ||
				(fb == b) ||
				alHas(it, tnm) ||
				alHas(it, fnm) ||
				(!(xaAirBlkParams(alVecRef(blks, tb)) == nil)) ||
				(!(xaAirBlkParams(alVecRef(blks, fb)) == nil)) ||
				(!(alEqual(alGet(ucM, cnm), 1)))) {
				return nil
			} else {
				ch := xaAirR13sgMatchChain(iv, n, cnm, vt)
				if (ch == nil) {
					return nil
				} else {
					ci := nth(0, ch)
					ai := nth(1, ch)
					si := nth(2, ch)
					anm := nth(3, ch)
					snm := nth(4, ch)
					vnm := nth(5, ch)
					sk := nth(6, ch)
					kv := nth(7, ch)
					nop := nth(8, ch)
					aucB := xaAirR13BlkUc(iv, 0, n, anm, 0)
					aOk := alAnd(
						(aucB == 1),
						func() any {
							return alAnd(
								xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, anm, true)),
								func() any {
									return alOr(
										alEqual(alGet(ucM, anm), 1),
										func() any {
											return alAnd(
												alEqual(alGet(pc, fb), 1),
												func() any {
													return xaAirR13UsesDomP(blks, 0, nb, b, fb, anm, idom)
												},
											)
										},
									)
								},
							)
						},
					)
					sucB := xaAirR13BlkUc(iv, 0, n, snm, 0)
					sinkS := alAnd(
						(sucB == 1),
						func() any {
							return alAnd(
								alEqual(alGet(pc, tb), 1),
								func() any {
									return alAnd(
										xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, snm, true)),
										func() any {
											return xaAirR13UsesDomP(blks, 0, nb, b, tb, snm, idom)
										},
									)
								},
							)
						},
					)
					ntag := xaAirVOpTag(nop)
					if (!alTruthy(aOk)) {
						return nil
					} else if (alEq(ntag, alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nop))) &&
						(xaAirVOpArg1(nop) > kv)) {
						lm := alWrap((alShr(alWrap((alWrap((xaAirVOpArg1(nop) - kv)) - 1)), sk) + 1))
						return []any{b, tb, fb, ci, ai, si, vnm, sk, kv, nop, []any{alSym("imm-i"), lm}, -1, sinkS}
					} else if alEq(ntag, alSym("var")) {
						nv := xaAirVOpArg1(nop)
						db := alGet(dbM, nv)
						hkey := alCat(nv, "#", alStr(kv), "#", alStr(sk))
						exLm := alGet(hoistM, hkey)
						if ((!(exLm == nil)) && (!(db == nil)) && (!(db == b)) && alTruthy(xaAirR13DomP(idom, db, b, nb))) {
							return []any{b, tb, fb, ci, ai, si, vnm, sk, kv, nop, []any{alSym("var"), exLm}, -1, sinkS}
						} else if ((!(db == nil)) &&
							(!(db == b)) &&
							(!(alHas(it, alStr(xaAirBlkName(alVecRef(blks, db)))))) &&
							(!(alHas(inLoopM, db))) &&
							alHas(inLoopM, b) &&
							alTruthy(xaAirR13DomP(idom, db, b, nb))) {
							return []any{b, tb, fb, ci, ai, si, vnm, sk, kv, nop, nil, db, sinkS}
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

// local
func xaAirR13sgFind(fn any, blks []any, b int64, nb int64, bi any, vt any, pc any, it any, ucM any, dbM any, idom any, inLoopM any, hoistM any) any {
	if (b >= nb) {
		return nil
	} else {
		hit := xaAirR13sgMatchBlk(fn, blks, b, nb, bi, vt, pc, it, ucM, dbM, idom, inLoopM, hoistM)
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirR13sgFind(fn, blks, alWrap((b + 1)), nb, bi, vt, pc, it, ucM, dbM, idom, inLoopM, hoistM)
		}
	}
}

// local
func xaAirR13sgRwIv(iv []any, i int64, n int64, ci int64, ai int64, si int64, sinkS any, nc any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else if (i == ai) {
		return xaAirR13sgRwIv(iv, alWrap((i + 1)), n, ci, ai, si, sinkS, nc, acc)
	} else if (alTruthy(sinkS) && (i == si)) {
		return xaAirR13sgRwIv(iv, alWrap((i + 1)), n, ci, ai, si, sinkS, nc, acc)
	} else if (i == ci) {
		return xaAirR13sgRwIv(iv, alWrap((i + 1)), n, ci, ai, si, sinkS, nc, alCons(nc, acc))
	} else {
		return xaAirR13sgRwIv(iv, alWrap((i + 1)), n, ci, ai, si, sinkS, nc, alCons(alVecRef(iv, i), acc))
	}
}

// Collect `d -> t` for every `(= (d i64) (l.sext (type i64) x:i32))` (`-2^31 <= d <= 2^31 - 1`).
// local
func xaAirR13sgSx32Iv(iv []any, i int64, n int64, vt any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		ok := ((!(d == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.sext") &&
			(xaListLen(as) == 2) &&
			alEqual(alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))), "i64") &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32"))
		return xaAirR13sgSx32Iv(
			iv,
			alWrap((i + 1)),
			n,
			vt,
			func() any { if alTruthy(ok) { return alPut(m, d, true) }; return m }(),
		)
	}
}

// local
func xaAirR13sgSx32Blks(blks []any, b int64, nb int64, vt any, m any) any {
	if (b >= nb) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR13sgSx32Blks(blks, alWrap((b + 1)), nb, vt, xaAirR13sgSx32Iv(iv, 0, alLen(iv), vt, m))
	}
}

// local
func xaAirR13sgRounds(fn any, rem int64, hoistM any) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 4) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			predsM := nth(0, pri)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				if (alLen(it) > 0) {
					return fn
				} else {
					pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
					ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
					dbM := xaAirR5caDefBlks(blks, 0, nb, map[any]any{})
					inLoopM := xaAirR13InLoopM(blks, 0, nb, bi, idom, predsM, map[any]any{})
					hit := xaAirR13sgFind(fn, blks, 0, nb, bi, vt, pc, it, ucM, dbM, idom, inLoopM, hoistM)
					if (hit == nil) {
						return fn
					} else {
						b := nth(0, hit)
						tb := nth(1, hit)
						fb := nth(2, hit)
						ci := nth(3, hit)
						ai := nth(4, hit)
						si := nth(5, hit)
						vnm := nth(6, hit)
						sk := nth(7, hit)
						kv := nth(8, hit)
						nop := nth(9, hit)
						limOp0 := nth(10, hit)
						hdb := nth(11, hit)
						sinkS := nth(12, hit)
						blk := alVecRef(blks, b)
						iv := xaAirBlkInsts(blk)
						tm := xaAirBlkTerm(blk)
						cins := alVecRef(iv, ci)
						ains := alVecRef(iv, ai)
						sins := alVecRef(iv, si)
						anm := xaAirR4OneDst(ains)
						sx32M := xaAirR13sgSx32Blks(blks, 0, nb, vt, map[any]any{})
						wgDf := xaAirR13sgWgDirectP(blks, b, tb, fb, pc)
						sinkS_2 := func() any { if (alTruthy(wgDf) && (!(alEqual(alGet(ucM, anm), 1)))) { return nil }; return nth(12, hit) }()
						directF := alOr(
							wgDf,
							func() any {
								return alAnd(
									alHas(sx32M, vnm),
									func() any {
										return alAnd(
											alEqual(alGet(ucM, anm), 1),
											func() any {
												return alAnd(
													(kv >= 1),
													func() any {
														return alAnd(
															(kv <= 1048576),
															func() any {
																return alAnd(
																	(sk >= 1),
																	func() any {
																		return alAnd(
																			(sk <= 16),
																			func() any {
																				return func() any {
																					vlm := xaAirR13nnVlenBlks(blks, 0, nb, vt, map[any]any{})
																					cmpm := xaAirR13nnCmpBlks(blks, 0, nb, map[any]any{})
																					nno := nth(
																						2,
																						xaAirR13nnRpo(
																							rpo,
																							blks,
																							vt,
																							idom,
																							pc,
																							it,
																							cmpm,
																							vlm,
																							map[any]any{},
																							map[any]any{},
																							map[any]any{},
																							nil,
																						),
																					)
																					nnb := alGet(nno, b)
																					return ((!(nnb == nil)) && alHas(nnb, vnm))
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
						src0 := xaAirInstSrc(cins)
						tk0 := map[any]any{}
						hr := func() any {
							if (!(limOp0 == nil)) {
								return []any{limOp0, nil, hoistM, tk0}
							} else {
								nv := xaAirVOpArg1(nop)
								gn := xaAirOptLoopFreshBlk("_r13sg_g_", "", 0, vt, tk0)
								t1 := alPut(tk0, gn, true)
								dn := xaAirOptLoopFreshBlk("_r13sg_d_", "", 0, vt, t1)
								t2 := alPut(t1, dn, true)
								qn := xaAirOptLoopFreshBlk("_r13sg_q_", "", 0, vt, t2)
								t3 := alPut(t2, qn, true)
								pn := xaAirOptLoopFreshBlk("_r13sg_p_", "", 0, vt, t3)
								t4 := alPut(t3, pn, true)
								ln := xaAirOptLoopFreshBlk("_r13sg_l_", "", 0, vt, t4)
								t5 := alPut(t4, ln, true)
								his := []any{
									xaAirMkInst(
										[]any{[]any{gn, "b1"}},
										"l.ult",
										[]any{[]any{alSym("imm-i"), kv}, nop},
										nil,
										src0,
										nil,
									),
									xaAirMkInst(
										[]any{[]any{dn, "i64"}},
										"l.sub",
										[]any{nop, []any{alSym("imm-i"), alWrap((kv + 1))}},
										nil,
										src0,
										nil,
									),
									xaAirMkInst(
										[]any{[]any{qn, "i64"}},
										"l.shr",
										[]any{[]any{alSym("var"), dn}, []any{alSym("imm-i"), sk}},
										nil,
										src0,
										nil,
									),
									xaAirMkInst(
										[]any{[]any{pn, "i64"}},
										"l.add",
										[]any{[]any{alSym("var"), qn}, []any{alSym("imm-i"), 1}},
										nil,
										src0,
										nil,
									),
									xaAirMkInst(
										[]any{[]any{ln, "i64"}},
										"l.select",
										[]any{[]any{alSym("var"), gn}, []any{alSym("var"), pn}, []any{alSym("imm-i"), 0}},
										nil,
										src0,
										nil,
									),
								}
								hkey := alCat(nv, "#", alStr(kv), "#", alStr(sk))
								return []any{[]any{alSym("var"), ln}, his, alPut(hoistM, hkey, ln), t5}
							}
						}()
						limOp := nth(0, hr)
						his := nth(1, hr)
						hm1 := nth(2, hr)
						tk1 := nth(3, hr)
						cnm := xaAirOptLoopFreshBlk("_r13sg_c_", "", 0, bi, tk1)
						tk2 := alPut(tk1, cnm, true)
						ccn := xaAirOptLoopFreshBlk("_r13sg_cc_", "", 0, vt, tk2)
						tk3 := alPut(tk2, ccn, true)
						scn := func() any { if alTruthy(sinkS_2) { return xaAirOptLoopFreshBlk("_r13sg_sc_", "", 0, vt, tk3) }; return nil }()
						tas := xaAirTermArgs(tm)
						rt := nth(1, tas)
						rf := nth(2, tas)
						nc := xaAirMkInst(
							xaAirInstDsts(cins),
							"l.ult",
							[]any{[]any{alSym("var"), vnm}, limOp},
							nil,
							src0,
							nil,
						)
						niv := xaAirR13sgRwIv(iv, 0, alLen(iv), ci, ai, si, sinkS_2, nc, nil)
						ntm := func() any {
							if alTruthy(directF) {
								return tm
							} else {
								return xaAirMkTerm(
									"br",
									[]any{nth(0, tas), rt, []any{alSym("blk-ref"), cnm, nil}},
									xaAirTermSrc(tm),
									xaAirTermAttrs(tm),
								)
							}
						}()
						nblk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk))
						cbIs := func() any {
							if alTruthy(directF) {
								return nil
							} else if alTruthy(sinkS_2) {
								return []any{
									xaAirMkInst(
										[]any{[]any{scn, "i64"}},
										"l.shl",
										[]any{[]any{alSym("var"), vnm}, []any{alSym("imm-i"), sk}},
										nil,
										xaAirInstSrc(sins),
										nil,
									),
									xaAirMkInst(
										xaAirInstDsts(ains),
										"l.add",
										[]any{[]any{alSym("imm-i"), kv}, []any{alSym("var"), scn}},
										nil,
										xaAirInstSrc(ains),
										nil,
									),
									xaAirMkInst(
										[]any{[]any{ccn, "b1"}},
										"l.ult",
										[]any{[]any{alSym("var"), xaAirR4OneDst(ains)}, nop},
										nil,
										src0,
										nil,
									),
								}
							} else {
								return []any{
									ains,
									xaAirMkInst(
										[]any{[]any{ccn, "b1"}},
										"l.ult",
										[]any{[]any{alSym("var"), xaAirR4OneDst(ains)}, nop},
										nil,
										src0,
										nil,
									),
								}
							}
						}()
						cblk := func() any {
							if alTruthy(directF) {
								return nil
							} else {
								return xaAirMkBlk(
									nb,
									cnm,
									nil,
									xaAirListToVec(cbIs),
									xaAirMkTerm("br", []any{[]any{alSym("var"), ccn}, rt, rf}, src0, nil),
									[]any{"cold"},
								)
							}
						}()
						ed0 := func() any { if (alTruthy(directF) && (!(alEqual(alGet(ucM, anm), 1)))) { return xaAirR13sgSinkAFb(alPut(map[any]any{}, b, nblk), blks, fb, ains) }; return alPut(map[any]any{}, b, nblk) }()
						ed1 := func() any {
							if (!alTruthy(sinkS_2)) {
								return ed0
							} else {
								tblk := alVecRef(blks, tb)
								tiv := xaAirBlkInsts(tblk)
								ntiv := xaAirListToVec(alCons(sins, reverse(xaAirOptGvnPrefix(tiv, 0, alLen(tiv), nil))))
								return alPut(ed0, tb, xaAirMkBlk(
									tb,
									xaAirBlkName(tblk),
									xaAirBlkParams(tblk),
									ntiv,
									xaAirBlkTerm(tblk),
									xaAirBlkAttrs(tblk),
								))
							}
						}()
						ed2 := func() any {
							if ((hdb < 0) || (his == nil)) {
								return ed1
							} else {
								dblk := alVecRef(blks, hdb)
								div := xaAirBlkInsts(dblk)
								ndiv := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(div, 0, alLen(div), nil)), his))
								return alPut(ed1, hdb, xaAirMkBlk(
									hdb,
									xaAirBlkName(dblk),
									xaAirBlkParams(dblk),
									ndiv,
									xaAirBlkTerm(dblk),
									xaAirBlkAttrs(dblk),
								))
							}
						}()
						b1 := xaAirR2ApplyEdits(blks, 0, nb, ed2, nil)
						b2 := func() any { if alTruthy(directF) { return b1 }; return xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(b1, 0, nb, nil)), []any{cblk})) }()
						return xaAirR13sgRounds(xaAirOptRebuildFn(fn, b2), alWrap((rem - 1)), hm1)
					}
				}
			}
		}
	}
}

func xaAirOptR13ScaleGuardFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR13sgRounds(fn, 24, map[any]any{})
	}
}

// Record `d` in `vlen-m` ONLY when `d = (l.load (type i64) base (i 3))` and `base` is a tagged `val` carrying an explicit
// typed-vector `(kind i32-vec|i64-vec|f32-vec|f64-vec)` fact in `vt` (so offset 3 is the non-negative length < 2^50).
// local
func xaAirR13nnScanVlen(iv []any, i int64, n int64, vt any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.load") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "val") &&
			alTruthy(func() any {
				kf := xaAirR6mKindFact(xaAirVValFacts(xaAirVOpArg1(nth(1, as)), vt))
				return alAnd(
					(!(kf == nil)),
					func() any {
						return func() any {
							ks := alStr(nth(1, kf))
							return (alEqual(ks, "i32-vec") ||
								alEqual(ks, "i64-vec") ||
								alEqual(ks, "f32-vec") ||
								alEqual(ks, "f64-vec"))
						}()
					},
				)
			}()) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 3)) {
			return xaAirR13nnScanVlen(iv, alWrap((i + 1)), n, vt, alPut(m, d, true))
		} else {
			return xaAirR13nnScanVlen(iv, alWrap((i + 1)), n, vt, m)
		}
	}
}

// local
func xaAirR13nnVlenBlks(blks []any, b int64, nb int64, vt any, m any) any {
	if (b >= nb) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR13nnVlenBlks(blks, alWrap((b + 1)), nb, vt, xaAirR13nnScanVlen(iv, 0, alLen(iv), vt, m))
	}
}

// local
func xaAirR13nnScanCmps(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if ((!(d == nil)) &&
			(xaListLen(as) == 2) &&
			(alEqual(op, "l.ult") ||
				alEqual(op, "l.ule") ||
				alEqual(op, "l.uge") ||
				alEqual(op, "l.ge") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.gt"))) {
			return xaAirR13nnScanCmps(iv, alWrap((i + 1)), n, alPut(m, d, []any{op, nth(0, as), nth(1, as)}))
		} else {
			return xaAirR13nnScanCmps(iv, alWrap((i + 1)), n, m)
		}
	}
}

// local
func xaAirR13nnCmpBlks(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR13nnCmpBlks(blks, alWrap((b + 1)), nb, xaAirR13nnScanCmps(iv, 0, alLen(iv), m))
	}
}

// local
func xaAirR13nnEdgeAdd(p int64, bnm string, blks []any, vt any, cmpM any, vlenM any, nn any) any {
	tm := xaAirBlkTerm(alVecRef(blks, p))
	if ((tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(xaListLen(xaAirTermArgs(tm)) == 3))) {
		return nn
	} else {
		tas := xaAirTermArgs(tm)
		c0 := nth(0, tas)
		rt := nth(1, tas)
		rf := nth(2, tas)
		if ((!(alEq(xaAirVOpTag(c0), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(rt), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(rf), alSym("blk-ref")))) ||
			alEqual(alStr(xaAirVOpArg1(rt)), alStr(xaAirVOpArg1(rf)))) {
			return nn
		} else {
			ci := alGet(cmpM, xaAirVOpArg1(c0))
			isT := alEqual(alStr(xaAirVOpArg1(rt)), bnm)
			isF := alEqual(alStr(xaAirVOpArg1(rf)), bnm)
			if (ci == nil) {
				return nn
			} else {
				cop := nth(0, ci)
				a0 := nth(1, ci)
				a1 := nth(2, ci)
				a0I64 := (alEq(xaAirVOpTag(a0), alSym("var")) && alEqual(alStr(xaAirVOpType(a0, vt)), "i64"))
				if (!alTruthy(a0I64)) {
					return nn
				} else if ((alTruthy(isT) && alEqual(cop, "l.ult")) || (alTruthy(isF) && alEqual(cop, "l.uge"))) {
					if (alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
						(xaAirVOpArg1(a1) > 0) &&
						(xaAirVOpArg1(a1) <= 576460752303423488)) {
						return alPut(nn, xaAirVOpArg1(a0), xaAirVOpArg1(a1))
					} else if (alEq(xaAirVOpTag(a1), alSym("var")) && alHas(vlenM, xaAirVOpArg1(a1))) {
						return alPut(nn, xaAirVOpArg1(a0), 1125899906842624)
					} else {
						return nn
					}
				} else if (alTruthy(isT) &&
					alEqual(cop, "l.ule") &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
					(xaAirVOpArg1(a1) >= 0) &&
					(xaAirVOpArg1(a1) < 576460752303423488)) {
					return alPut(nn, xaAirVOpArg1(a0), alWrap((xaAirVOpArg1(a1) + 1)))
				} else if (alTruthy(isT) &&
					alEqual(cop, "l.ge") &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(a1), 0)) {
					if alHas(nn, xaAirVOpArg1(a0)) {
						return nn
					} else {
						return alPut(nn, xaAirVOpArg1(a0), 0)
					}
				} else if (alTruthy(isF) &&
					alEqual(cop, "l.lt") &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(a1), 0)) {
					if alHas(nn, xaAirVOpArg1(a0)) {
						return nn
					} else {
						return alPut(nn, xaAirVOpArg1(a0), 0)
					}
				} else {
					return nn
				}
			}
		}
	}
}

// local
func xaAirR13nnOpUb(op any, nn any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		return alGet(nn, xaAirVOpArg1(op))
	} else if (alEq(tg, alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
		(xaAirVOpArg1(op) >= 0)) {
		if (xaAirVOpArg1(op) < 576460752303423488) {
			return alWrap((xaAirVOpArg1(op) + 1))
		} else {
			return 0
		}
	} else {
		return nil
	}
}

// local
func xaAirR13nnStepIv(iv []any, i int64, n int64, vt any, nn any, trM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			nn,
			trM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d := xaAirR4OneDst(ins)
		dty := func() any { if (d == nil) { return "" }; return alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))) }()
		if ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(alEqual(op, "l.ne") || alEqual(op, "l.eq")) &&
			(xaListLen(as) == 2) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
					alHas(nn, xaAirVOpArg1(nth(0, as))) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
					(xaAirVOpArg1(nth(1, as)) < 0)) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i64") &&
					alHas(nn, xaAirVOpArg1(nth(1, as))) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, as)))) &&
					(xaAirVOpArg1(nth(0, as)) < 0)))) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				func() any { if alEqual(op, "l.ne") { return "l.eq" }; return "l.ne" }(),
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR13nnStepIv(iv, alWrap((i + 1)), n, vt, nn, trM, alCons(ni, acc), true)
		} else if ((!(d == nil)) &&
			(alEqual(op, "l.fix.word") || alEqual(op, "l.val.bits") || alEqual(op, "h.refine")) &&
			(alEqual(dty, "i64") || alEqual(dty, "val")) &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alTruthy(func() any {
				sty := alStr(xaAirVOpType(alHead(as), vt))
				return (alEqual(sty, "i64") || alEqual(sty, "val"))
			}()) &&
			alHas(nn, xaAirVOpArg1(alHead(as)))) {
			return xaAirR13nnStepIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(nn, d, alGet(nn, xaAirVOpArg1(alHead(as)))),
				trM,
				alCons(ins, acc),
				chg,
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.trunc") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i64")) {
			ux := alGet(nn, xaAirVOpArg1(nth(1, as)))
			return xaAirR13nnStepIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				nn,
				func() any { if ((!(ux == nil)) && (ux > 0) && (ux <= 2147483648)) { return alPut(trM, d, ux) }; return trM }(),
				alCons(ins, acc),
				chg,
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.sext") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(trM, xaAirVOpArg1(nth(1, as)))) {
			return xaAirR13nnStepIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(nn, d, alGet(trM, xaAirVOpArg1(nth(1, as)))),
				trM,
				alCons(ins, acc),
				chg,
			)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.sar") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alHas(nn, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 62)) {
			ux := alGet(nn, xaAirVOpArg1(nth(0, as)))
			k := xaAirVOpArg1(nth(1, as))
			u1 := func() any { if (ux > 0) { return alWrap((alShr(alWrap((ux - 1)), k) + 1)) }; return 0 }()
			return xaAirR13nnStepIv(iv, alWrap((i + 1)), n, vt, alPut(nn, d, u1), trM, alCons(ins, acc), chg)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.shr") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 1) &&
			(xaAirVOpArg1(nth(1, as)) <= 63)) {
			k := xaAirVOpArg1(nth(1, as))
			u1 := func() any { if (k >= 5) { return alWrap(alShl(1, alWrap((64 - k)))) }; return 0 }()
			return xaAirR13nnStepIv(iv, alWrap((i + 1)), n, vt, alPut(nn, d, u1), trM, alCons(ins, acc), chg)
		} else if ((!(d == nil)) &&
			alEqual(op, "l.shl") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alHas(nn, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 16)) {
			ux := alGet(nn, xaAirVOpArg1(nth(0, as)))
			k := xaAirVOpArg1(nth(1, as))
			return xaAirR13nnStepIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				func() any { if ((ux > 0) && (ux <= alShr(576460752303423488, k))) { return alPut(nn, d, alWrap((alWrap(alShl(alWrap((ux - 1)), k)) + 1))) }; return nn }(),
				trM,
				alCons(ins, acc),
				chg,
			)
		} else if ((!(d == nil)) && alEqual(op, "l.and") && alEqual(dty, "i64") && (xaListLen(as) == 2)) {
			m0 := func() any {
				if (alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
					(xaAirVOpArg1(nth(1, as)) >= 0) &&
					(xaAirVOpArg1(nth(1, as)) <= 1073741824)) {
					return xaAirVOpArg1(nth(1, as))
				} else if (alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, as)))) &&
					(xaAirVOpArg1(nth(0, as)) >= 0) &&
					(xaAirVOpArg1(nth(0, as)) <= 1073741824)) {
					return xaAirVOpArg1(nth(0, as))
				} else {
					return -1
				}
			}()
			return xaAirR13nnStepIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				func() any { if (m0 >= 0) { return alPut(nn, d, alWrap((m0 + 1))) }; return nn }(),
				trM,
				alCons(ins, acc),
				chg,
			)
		} else if ((!(d == nil)) && alEqual(op, "l.select") && alEqual(dty, "i64") && (xaListLen(as) == 3)) {
			ua := xaAirR13nnOpUb(nth(1, as), nn)
			ub := xaAirR13nnOpUb(nth(2, as), nn)
			if ((!(ua == nil)) && (!(ub == nil))) {
				u1 := func() any { if ((ua > 0) && (ub > 0)) { return func() any { if (ua > ub) { return ua }; return ub }() }; return 0 }()
				return xaAirR13nnStepIv(iv, alWrap((i + 1)), n, vt, alPut(nn, d, u1), trM, alCons(ins, acc), chg)
			} else {
				return xaAirR13nnStepIv(iv, alWrap((i + 1)), n, vt, nn, trM, alCons(ins, acc), chg)
			}
		} else {
			return xaAirR13nnStepIv(iv, alWrap((i + 1)), n, vt, nn, trM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR13nnRpo(rpo any, blks []any, vt any, idom any, pc any, it any, cmpM any, vlenM any, nnOut any, trOut any, ed any, chg any) any {
	if (rpo == nil) {
		return []any{ed, chg, nnOut}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		p := func() any { if (b == 0) { return -1 }; return xaAirR13IdomGet(idom, b) }()
		itP := alHas(it, bnm)
		nn0 := func() any { if (alTruthy(itP) || (b <= 0) || (p == nil) || (p < 0)) { return map[any]any{} }; return alOr(alGet(nnOut, p), func() any { return map[any]any{} }) }()
		tr0 := func() any { if (alTruthy(itP) || (b <= 0) || (p == nil) || (p < 0)) { return map[any]any{} }; return alOr(alGet(trOut, p), func() any { return map[any]any{} }) }()
		nn1 := func() any { if ((!alTruthy(itP)) && (b > 0) && (!(p == nil)) && (p >= 0) && alEqual(alGet(pc, b), 1)) { return xaAirR13nnEdgeAdd(p, bnm, blks, vt, cmpM, vlenM, nn0) }; return nn0 }()
		iv := xaAirBlkInsts(blk)
		st := xaAirR13nnStepIv(iv, 0, alLen(iv), vt, nn1, tr0, nil, nil)
		bchg := nth(3, st)
		ed1 := func() any {
			if alTruthy(bchg) {
				return alPut(ed, b, xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, st),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return ed
			}
		}()
		return xaAirR13nnRpo(
			alTail(rpo),
			blks,
			vt,
			idom,
			pc,
			it,
			cmpM,
			vlenM,
			alPut(nnOut, b, nth(1, st)),
			alPut(trOut, b, nth(2, st)),
			ed1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

// local
func xaAirR13bpParamIdx(ps any, nm string, idx int64) any {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), nm) {
		return idx
	} else {
		return xaAirR13bpParamIdx(alTail(ps), nm, alWrap((idx + 1)))
	}
}

// local
func xaAirR13bpMatchHdr(blks []any, h int64, nb int64, bi any, pc any, ucM any, it any) any {
	blk := alVecRef(blks, h)
	hnm := alStr(xaAirBlkName(blk))
	ats := xaAirBlkAttrs(blk)
	ps := xaAirBlkParams(blk)
	iv := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if ((h <= 0) ||
		(ps == nil) ||
		(!(alLen(iv) == 1)) ||
		(tm == nil) ||
		alHas(it, hnm) ||
		alTruthy(xaAirVHasAttrP(ats, "cold")) ||
		alTruthy(xaAirVHasAttrP(ats, "pwf-cold")) ||
		alTruthy(xaAirVHasAttrP(ats, "handler")) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(xaListLen(xaAirTermArgs(tm)) == 3))) {
		return nil
	} else {
		ins := alVecRef(iv, 0)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		cd := xaAirR4OneDst(ins)
		tas := xaAirTermArgs(tm)
		c0 := nth(0, tas)
		rt := nth(1, tas)
		rf := nth(2, tas)
		if ((cd == nil) ||
			(!(xaAirInstFacts(ins) == nil)) ||
			(!(alEqual(alGet(ucM, cd), 1))) ||
			(!(alEq(xaAirVOpTag(c0), alSym("var")))) ||
			(!(alEqual(xaAirVOpArg1(c0), cd))) ||
			(!(alEq(xaAirVOpTag(rt), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(rf), alSym("blk-ref")))) ||
			(!(xaAirVOpArg2(rt) == nil)) ||
			(!(xaAirVOpArg2(rf) == nil)) ||
			(!(xaListLen(as) == 2)) ||
			(!(alEq(xaAirVOpTag(nth(0, as)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")))) ||
			(!(alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))))) {
			return nil
		} else {
			pidx := xaAirR13bpParamIdx(ps, xaAirVOpArg1(nth(0, as)), 0)
			kv := xaAirVOpArg1(nth(1, as))
			tb := alGet(bi, alStr(xaAirVOpArg1(rt)))
			fb := alGet(bi, alStr(xaAirVOpArg1(rf)))
			if ((pidx < 0) ||
				(!(alEqual(alStr(xaAirVParamType(nth(pidx, ps))), "i64"))) ||
				(tb == nil) ||
				(fb == nil) ||
				(tb <= 0) ||
				(fb <= 0) ||
				(tb == fb) ||
				(tb == h) ||
				(fb == h)) {
				return nil
			} else {
				spec := func() any {
					if (alEqual(op, "l.eq") && (kv < 0)) {
						return []any{alSym("nn"), fb, nil, 0}
					} else if (alEqual(op, "l.ne") && (kv < 0)) {
						return []any{alSym("nn"), tb, true, 0}
					} else if (alEqual(op, "l.ult") && (kv > 0) && (kv <= 576460752303423488)) {
						return []any{alSym("ult"), tb, true, kv}
					} else {
						return nil
					}
				}()
				if (spec == nil) {
					return nil
				} else {
					bb := nth(1, spec)
					ob := func() any { if alTruthy(nth(2, spec)) { return fb }; return tb }()
					bblk := alVecRef(blks, bb)
					bbnm := alStr(xaAirBlkName(bblk))
					bats := xaAirBlkAttrs(bblk)
					if (alEqual(alGet(pc, bb), 1) &&
						(!(alHas(it, bbnm))) &&
						(xaAirBlkParams(bblk) == nil) &&
						(!(alTruthy(xaAirVHasAttrP(bats, "handler")))) &&
						(!(alTruthy(xaAirVHasAttrP(bats, "cold")))) &&
						(!(alTruthy(xaAirVHasAttrP(bats, "pwf-cold"))))) {
						return []any{h, bb, nth(0, spec), nth(2, spec), nth(3, spec), pidx, ob}
					} else {
						return nil
					}
				}
			}
		}
	}
}

// local
func xaAirR13bpEdgeOkP(arg any, kind any, lim int64, nn any) any {
	ub := xaAirR13nnOpUb(arg, nn)
	if (ub == nil) {
		return nil
	} else if alEq(kind, alSym("nn")) {
		return true
	} else {
		return ((ub > 0) && (ub <= lim))
	}
}

// Only collect loop-backedge predecessors `p` strictly dominated by `h` so `h` stays reachable and dominating.
// local
func xaAirR13bpCollectPreds(blks []any, p int64, nb int64, h int64, hnm string, np int64, pidx int64, kind any, lim int64, idom any, nnOut any, acc any) any {
	if (p >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blks, p)
		tm := xaAirBlkTerm(blk)
		if ((!(p == h)) &&
			alTruthy(xaAirR13DomP(idom, h, p, nb)) &&
			(!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "jump") &&
			(xaListLen(xaAirTermArgs(tm)) == 1) &&
			alTruthy(func() any {
				ref := alHead(xaAirTermArgs(tm))
				return alAnd(
					alEq(xaAirVOpTag(ref), alSym("blk-ref")),
					func() any {
						return alAnd(
							alEqual(alStr(xaAirVOpArg1(ref)), hnm),
							func() any {
								return alAnd(
									(xaListLen(xaAirVOpArg2(ref)) == np),
									func() any {
										return xaAirR13bpEdgeOkP(
											nth(pidx, xaAirVOpArg2(ref)),
											kind,
											lim,
											alOr(alGet(nnOut, p), func() any { return map[any]any{} }),
										)
									},
								)
							},
						)
					},
				)
			}())) {
			return xaAirR13bpCollectPreds(
				blks,
				alWrap((p + 1)),
				nb,
				h,
				hnm,
				np,
				pidx,
				kind,
				lim,
				idom,
				nnOut,
				alCons(p, acc),
			)
		} else {
			return xaAirR13bpCollectPreds(blks, alWrap((p + 1)), nb, h, hnm, np, pidx, kind, lim, idom, nnOut, acc)
		}
	}
}

// Verify every use of `pnm` outside `h` is either dominated by `bb` (so renamed to `bb`'s fresh param) or dominated
// by `ob` when `pc[ob] == 1` (sole pred `h`): since `ob` dominates `k` in the original CFG, no path from `bb` can
// reach `k` without visiting `ob`, and `pc[ob] == 1` forces every visit to `ob` through `h` (binding fresh `h` params).
// local
func xaAirR13bpVarUsesOkP(blks []any, k int64, nb int64, h int64, bb int64, ob int64, obSpP any, pnm string, idom any) any {
	if (k >= nb) {
		return true
	} else if (k == h) {
		return xaAirR13bpVarUsesOkP(blks, alWrap((k + 1)), nb, h, bb, ob, obSpP, pnm, idom)
	} else if (!(alTruthy(xaAirR13BlkUsesVarP(alVecRef(blks, k), pnm)))) {
		return xaAirR13bpVarUsesOkP(blks, alWrap((k + 1)), nb, h, bb, ob, obSpP, pnm, idom)
	} else if (alTruthy(xaAirR13DomP(idom, bb, k, nb)) ||
		(alTruthy(obSpP) && alTruthy(xaAirR13DomP(idom, ob, k, nb)))) {
		return xaAirR13bpVarUsesOkP(blks, alWrap((k + 1)), nb, h, bb, ob, obSpP, pnm, idom)
	} else {
		return nil
	}
}

// local
func xaAirR13bpPsUsesOkP(ps any, blks []any, nb int64, h int64, bb int64, ob int64, obSpP any, idom any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaAirR13bpVarUsesOkP(blks, 0, nb, h, bb, ob, obSpP, xaAirVParamName(alHead(ps)), idom)) {
		return xaAirR13bpPsUsesOkP(alTail(ps), blks, nb, h, bb, ob, obSpP, idom)
	} else {
		return nil
	}
}

// local
func xaAirR13bpMkPs(ps any, idx int64, vt any, tk any, nps any, subM any, vops any) any {
	if (ps == nil) {
		return []any{reverse(nps), subM, reverse(vops)}
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		nnm := xaAirOptLoopFreshBlk("_r13bp_", alCat(alStr(idx), "_"), 0, vt, tk)
		np := func() any { if (xaListLen(p) >= 3) { return []any{nnm, xaAirVParamType(p), nth(2, p)} }; return []any{nnm, xaAirVParamType(p)} }()
		return xaAirR13bpMkPs(
			alTail(ps),
			alWrap((idx + 1)),
			vt,
			alPut(tk, nnm, true),
			alCons(np, nps),
			alPut(subM, pnm, []any{alSym("var"), nnm}),
			alCons([]any{alSym("var"), pnm}, vops),
		)
	}
}

// local
func xaAirR13bpDomSubBlks(blks []any, b int64, nb int64, bb int64, idom any, subM any, ed any) any {
	if (b >= nb) {
		return ed
	} else if (!(alTruthy(xaAirR13DomP(idom, bb, b, nb)))) {
		return xaAirR13bpDomSubBlks(blks, alWrap((b + 1)), nb, bb, idom, subM, ed)
	} else {
		blk := func() any { if alHas(ed, b) { return alGet(ed, b) }; return alVecRef(blks, b) }()
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		niv := xaAirR2rlSubInsts(iv, subM)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirOptSubstOps(xaAirTermArgs(tm), subM, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR13bpDomSubBlks(
			blks,
			alWrap((b + 1)),
			nb,
			bb,
			idom,
			subM,
			alPut(ed, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk))),
		)
	}
}

// local
func xaAirR13bpRwPreds(preds any, blks []any, bbnm string, ed any) any {
	if (preds == nil) {
		return ed
	} else {
		p := alHead(preds)
		blk := func() any { if alHas(ed, p) { return alGet(ed, p) }; return alVecRef(blks, p) }()
		tm := xaAirBlkTerm(blk)
		args := xaAirVOpArg2(alHead(xaAirTermArgs(tm)))
		ntm := xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), bbnm, args}},
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
		return xaAirR13bpRwPreds(
			alTail(preds),
			blks,
			bbnm,
			alPut(ed, p, xaAirMkBlk(
				p,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				ntm,
				xaAirBlkAttrs(blk),
			)),
		)
	}
}

// local
func xaAirR13bpFind(blks []any, h int64, nb int64, bi any, pc any, ucM any, it any, idom any, nnOut any) any {
	if (h >= nb) {
		return nil
	} else {
		hm := xaAirR13bpMatchHdr(blks, h, nb, bi, pc, ucM, it)
		if (hm == nil) {
			return xaAirR13bpFind(blks, alWrap((h + 1)), nb, bi, pc, ucM, it, idom, nnOut)
		} else {
			hblk := alVecRef(blks, h)
			hnm := alStr(xaAirBlkName(hblk))
			hps := xaAirBlkParams(hblk)
			np := xaListLen(hps)
			bb := nth(1, hm)
			ob := nth(6, hm)
			obSpP := alEqual(alGet(pc, ob), 1)
			preds := func() any {
				if alTruthy(xaAirR13bpPsUsesOkP(hps, blks, nb, h, bb, ob, obSpP, idom)) {
					return xaAirR13bpCollectPreds(
						blks,
						0,
						nb,
						h,
						hnm,
						np,
						nth(5, hm),
						nth(2, hm),
						nth(4, hm),
						idom,
						nnOut,
						nil,
					)
				} else {
					return nil
				}
			}()
			if (preds == nil) {
				return xaAirR13bpFind(blks, alWrap((h + 1)), nb, bi, pc, ucM, it, idom, nnOut)
			} else {
				return alCons(hm, preds)
			}
		}
	}
}

// local
func xaAirR13bpRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		f0 := xaAirOptLCfgDce(fn)
		blks := xaAirFnBlocks(f0)
		nb := alLen(blks)
		if ((nb < 3) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(f0)
			vt := xaAirFnValtbl(f0)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				if (alLen(it) > 0) {
					return fn
				} else {
					pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
					ucM := xaAirR5UcBlks(blks, 0, nb, map[any]any{})
					vlenM := xaAirR13nnVlenBlks(blks, 0, nb, vt, map[any]any{})
					cmpM := xaAirR13nnCmpBlks(blks, 0, nb, map[any]any{})
					r0 := xaAirR13nnRpo(
						rpo,
						blks,
						vt,
						idom,
						pc,
						it,
						cmpM,
						vlenM,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						nil,
					)
					nnOut := nth(2, r0)
					if alTruthy(nth(1, r0)) {
						return xaAirR13bpRounds(
							xaAirOptLFnCore(xaAirOptRebuildFn(f0, xaAirR2ApplyEdits(blks, 0, nb, nth(0, r0), nil))),
							alWrap((rem - 1)),
						)
					} else {
						hit := xaAirR13bpFind(blks, 1, nb, bi, pc, ucM, it, idom, nnOut)
						if (hit == nil) {
							return fn
						} else {
							hm := alHead(hit)
							preds := alTail(hit)
							h := nth(0, hm)
							bb := nth(1, hm)
							isT := nth(3, hm)
							hblk := alVecRef(blks, h)
							bblk := alVecRef(blks, bb)
							bbnm := alStr(xaAirBlkName(bblk))
							hps := xaAirBlkParams(hblk)
							pr := xaAirR13bpMkPs(hps, 0, vt, map[any]any{}, nil, map[any]any{}, nil)
							nps := nth(0, pr)
							subM := nth(1, pr)
							vops := nth(2, pr)
							if (!(alTruthy(xaAirR2uFactsCleanP(f0, blks, subM)))) {
								return fn
							} else {
								htm := xaAirBlkTerm(hblk)
								htas := xaAirTermArgs(htm)
								bref := []any{alSym("blk-ref"), bbnm, vops}
								nhtas := func() any { if alTruthy(isT) { return []any{nth(0, htas), bref, nth(2, htas)} }; return []any{nth(0, htas), nth(1, htas), bref} }()
								nhtm := xaAirMkTerm("br", nhtas, xaAirTermSrc(htm), xaAirTermAttrs(htm))
								nhblk := xaAirMkBlk(h, xaAirBlkName(hblk), hps, xaAirBlkInsts(hblk), nhtm, xaAirBlkAttrs(hblk))
								bats0 := xaAirBlkAttrs(bblk)
								bats1 := func() any {
									if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(hblk), "loop-header")) &&
										(!(alTruthy(xaAirVHasAttrP(bats0, "loop-header"))))) {
										return alCons("loop-header", bats0)
									} else {
										return bats0
									}
								}()
								nbblk0 := xaAirMkBlk(bb, xaAirBlkName(bblk), nps, xaAirBlkInsts(bblk), xaAirBlkTerm(bblk), bats1)
								ed0 := alPut(alPut(map[any]any{}, h, nhblk), bb, nbblk0)
								ed1 := xaAirR13bpRwPreds(preds, blks, bbnm, ed0)
								ed2 := xaAirR13bpDomSubBlks(blks, 0, nb, bb, idom, subM, ed1)
								b1 := xaAirR2ApplyEdits(blks, 0, nb, ed2, nil)
								return xaAirR13bpRounds(xaAirOptLCfgDce(xaAirOptRebuildFn(f0, b1)), alWrap((rem - 1)))
							}
						}
					}
				}
			}
		}
	}
}

func xaAirOptR13NonnegNeNegFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR13bpRounds(fn, 4)
	}
}

func xaAirOptR13NonnegNeNegText(src string) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		f := alHead(xaAirModFuncs(m))
		f1 := xaAirOptR13NonnegNeNegFn(f)
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), []any{f1}, xaAirModAttrs(m)))
	}
}

// local
func xaAirR14duHasFixP(fs any) any {
	if (fs == nil) {
		return nil
	} else if ((!pairp(alHead(fs))) && alEqual(alStr(alHead(fs)), "fix")) {
		return true
	} else {
		return xaAirR14duHasFixP(alTail(fs))
	}
}

// local
func xaAirR14duM8OpP(op any, m8M any) any {
	tg := xaAirVOpTag(op)
	return alOr(
		(alEq(tg, alSym("var")) && alHas(m8M, xaAirVOpArg1(op))),
		func() any {
			return alAnd(
				alEq(tg, alSym("imm-i")),
				func() any {
					return alAnd(xaAirS3FixnumP(xaAirVOpArg1(op)), func() any { return ((xaAirVOpArg1(op) & 7) == 0) })
				},
			)
		},
	)
}

// local
func xaAirR14duLimOkP(op any, vlenM any) any {
	tg := xaAirVOpTag(op)
	return alOr(
		(alEq(tg, alSym("var")) && alHas(vlenM, xaAirVOpArg1(op))),
		func() any {
			return alAnd(
				alEq(tg, alSym("imm-i")),
				func() any {
					return alAnd(
						xaAirS3FixnumP(xaAirVOpArg1(op)),
						func() any {
							return ((xaAirVOpArg1(op) >= 0) && (xaAirVOpArg1(op) <= 72057594037927936))
						},
					)
				},
			)
		},
	)
}

// local
func xaAirR14duScanIv(iv []any, i int64, n int64, vt any, m8M any, vlenM any, ugeM any, subM any, sar3M any, ultM any, add8M any, addlM any, ult2M any) any {
	if (i >= n) {
		return []any{m8M, vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M}
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		dty := func() any { if (d == nil) { return "" }; return alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))) }()
		if (d == nil) {
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				m8M,
				vlenM,
				ugeM,
				subM,
				sar3M,
				ultM,
				add8M,
				addlM,
				ult2M,
			)
		} else if (alEqual(op, "l.val.bits") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alTruthy(xaAirR14duHasFixP(xaAirVValFacts(xaAirVOpArg1(nth(0, as)), vt)))) {
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(m8M, d, true),
				vlenM,
				ugeM,
				subM,
				sar3M,
				ultM,
				add8M,
				addlM,
				ult2M,
			)
		} else if (alEqual(op, "l.shl") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 3) &&
			(xaAirVOpArg1(nth(1, as)) <= 63)) {
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(m8M, d, true),
				vlenM,
				ugeM,
				subM,
				sar3M,
				ultM,
				add8M,
				addlM,
				ult2M,
			)
		} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && alEqual(dty, "i64") && (xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			m81 := func() any { if (alTruthy(xaAirR14duM8OpP(a0, m8M)) && alTruthy(xaAirR14duM8OpP(a1, m8M))) { return alPut(m8M, d, true) }; return m8M }()
			sub1 := func() any {
				if (alEqual(op, "l.sub") &&
					alEq(xaAirVOpTag(a0), alSym("var")) &&
					alHas(vlenM, xaAirVOpArg1(a0)) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
					(xaAirVOpArg1(a1) >= 0) &&
					(xaAirVOpArg1(a1) <= 1048576)) {
					return alPut(subM, d, alCons(xaAirVOpArg1(a0), xaAirVOpArg1(a1)))
				} else {
					return subM
				}
			}()
			a81 := func() any {
				if alEqual(op, "l.add") {
					if (alEq(xaAirVOpTag(a0), alSym("var")) &&
						alHas(m8M, xaAirVOpArg1(a0)) &&
						alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
						(xaAirVOpArg1(a1) >= 0) &&
						(xaAirVOpArg1(a1) <= 8388608) &&
						((xaAirVOpArg1(a1) & 7) == 0)) {
						return alPut(add8M, d, []any{xaAirVOpArg1(a0), alShr(xaAirVOpArg1(a1), 3)})
					} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
						alHas(m8M, xaAirVOpArg1(a1)) &&
						alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
						(xaAirVOpArg1(a0) >= 0) &&
						(xaAirVOpArg1(a0) <= 8388608) &&
						((xaAirVOpArg1(a0) & 7) == 0)) {
						return alPut(add8M, d, []any{xaAirVOpArg1(a1), alShr(xaAirVOpArg1(a0), 3)})
					} else {
						return add8M
					}
				} else {
					return add8M
				}
			}()
			al1 := func() any {
				if alEqual(op, "l.add") {
					if (alEq(xaAirVOpTag(a0), alSym("var")) &&
						alHas(sar3M, xaAirVOpArg1(a0)) &&
						alTruthy(xaAirR14duLimOkP(a1, vlenM))) {
						return alPut(addlM, d, []any{xaAirVOpArg1(a0), a1})
					} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
						alHas(sar3M, xaAirVOpArg1(a1)) &&
						alTruthy(xaAirR14duLimOkP(a0, vlenM))) {
						return alPut(addlM, d, []any{xaAirVOpArg1(a1), a0})
					} else {
						return addlM
					}
				} else {
					return addlM
				}
			}()
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				m81,
				vlenM,
				ugeM,
				sub1,
				sar3M,
				ultM,
				a81,
				al1,
				ult2M,
			)
		} else if (alEqual(op, "l.uge") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(vlenM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 1048576)) {
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				m8M,
				vlenM,
				alPut(ugeM, d, alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))),
				subM,
				sar3M,
				ultM,
				add8M,
				addlM,
				ult2M,
			)
		} else if (alEqual(op, "l.select") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(ugeM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(subM, xaAirVOpArg1(nth(1, as))) &&
			alEqual(alGet(ugeM, xaAirVOpArg1(nth(0, as))), alGet(subM, xaAirVOpArg1(nth(1, as)))) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 0)) {
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				m8M,
				alPut(vlenM, d, true),
				ugeM,
				subM,
				sar3M,
				ultM,
				add8M,
				addlM,
				ult2M,
			)
		} else if (alEqual(op, "l.sar") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(m8M, xaAirVOpArg1(nth(0, as))) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				m8M,
				vlenM,
				ugeM,
				subM,
				alPut(sar3M, d, xaAirVOpArg1(nth(0, as))),
				ultM,
				add8M,
				addlM,
				ult2M,
			)
		} else if (alEqual(op, "l.ult") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
			a0nm := xaAirVOpArg1(nth(0, as))
			o1 := nth(1, as)
			u1 := func() any { if (alHas(sar3M, a0nm) && alTruthy(xaAirR14duLimOkP(o1, vlenM))) { return alPut(ultM, d, []any{alGet(sar3M, a0nm), a0nm, o1}) }; return ultM }()
			al := alGet(addlM, a0nm)
			u2 := func() any { if ((!(al == nil)) && alEqual(nth(1, al), o1)) { return alPut(ult2M, d, al) }; return ult2M }()
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				m8M,
				vlenM,
				ugeM,
				subM,
				sar3M,
				u1,
				add8M,
				addlM,
				u2,
			)
		} else {
			return xaAirR14duScanIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				m8M,
				vlenM,
				ugeM,
				subM,
				sar3M,
				ultM,
				add8M,
				addlM,
				ult2M,
			)
		}
	}
}

// local
func xaAirR14duScanRpo(rpo any, blks []any, vt any, m8M any, vlenM any, ugeM any, subM any, sar3M any, ultM any, add8M any, addlM any, ult2M any) any {
	if (rpo == nil) {
		return []any{ultM, add8M, ult2M}
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, alHead(rpo)))
		r := xaAirR14duScanIv(iv, 0, alLen(iv), vt, m8M, vlenM, ugeM, subM, sar3M, ultM, add8M, addlM, ult2M)
		return xaAirR14duScanRpo(
			alTail(rpo),
			blks,
			vt,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
			nth(4, r),
			nth(5, r),
			nth(6, r),
			nth(7, r),
			nth(8, r),
		)
	}
}

// Verify 2-pred negative-wrap diamond `p -> b` + `p -> neg -> b` proving `-L <= s < L <= 2^56` at `b`!
// local
func xaAirR14duNegDiamondP(p int64, b int64, bnm string, rf any, blks []any, bi any, pc any, ult2M any, snm string, nop any) any {
	nnm := alStr(xaAirVOpArg1(rf))
	neg := alGet(bi, nnm)
	if ((neg == nil) ||
		(neg == b) ||
		(neg == p) ||
		(b == p) ||
		(!(alEqual(alGet(pc, neg), 1))) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, b)), "handler")) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, neg)), "handler"))) {
		return nil
	} else {
		ntm := xaAirBlkTerm(alVecRef(blks, neg))
		if ((ntm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(ntm)), "br"))) ||
			(!(xaListLen(xaAirTermArgs(ntm)) == 3))) {
			return nil
		} else {
			nas := xaAirTermArgs(ntm)
			c2 := nth(0, nas)
			t2 := nth(1, nas)
			f2 := nth(2, nas)
			return (alEq(xaAirVOpTag(c2), alSym("var")) &&
				alEq(xaAirVOpTag(t2), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(f2), alSym("blk-ref")) &&
				alEqual(alStr(xaAirVOpArg1(t2)), bnm) &&
				(!(alEqual(alStr(xaAirVOpArg1(f2)), bnm))) &&
				alEqual(alGet(ult2M, xaAirVOpArg1(c2)), []any{snm, nop}))
		}
	}
}

// local
func xaAirR14duAddDom(dm any, xnm string, snm string, add8M any) any {
	d1 := alPut(dm, xnm, alCons(snm, 0))
	ent := alGet(add8M, xnm)
	if ((ent == nil) || alHas(d1, nth(0, ent))) {
		return d1
	} else {
		return alPut(d1, nth(0, ent), alCons(snm, nth(1, ent)))
	}
}

// local
func xaAirR14duRwIv(iv []any, i int64, n int64, vt any, nnM any, bdM any, add8M any, frefs any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		d := xaAirR4OneDst(ins)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		dty := func() any { if (d == nil) { return "" }; return alStr(xaAirVDstType(alHead(xaAirInstDsts(ins)))) }()
		clean := ((!(d == nil)) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(!(alHas(frefs, d))))
		if (alTruthy(clean) &&
			alEqual(op, "l.sar") &&
			alEqual(dty, "i64") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
			alTruthy(func() any {
				ent := alGet(add8M, xaAirVOpArg1(nth(0, as)))
				return ((!(ent == nil)) && alHas(bdM, nth(0, ent)))
			}())) {
			ent := alGet(add8M, xaAirVOpArg1(nth(0, as)))
			pr := alGet(bdM, nth(0, ent))
			s := alHead(pr)
			dk := alWrap((nth(1, ent) - alTail(pr)))
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.add",
				[]any{[]any{alSym("var"), s}, []any{alSym("imm-i"), dk}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR14duRwIv(iv, alWrap((i + 1)), n, vt, nnM, bdM, add8M, frefs, alCons(ni, acc), true)
		} else if (alTruthy(clean) &&
			alEqual(op, "l.ge") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0) &&
			alTruthy(func() any {
				a := xaAirVOpArg1(nth(0, as))
				p0 := alGet(nnM, a)
				ent := alGet(add8M, a)
				return alOr(
					((!(p0 == nil)) && (alTail(p0) == 0)),
					func() any {
						return alAnd(
							(!(ent == nil)),
							func() any {
								return func() any {
									px := alGet(nnM, nth(0, ent))
									return ((!(px == nil)) && (nth(1, ent) >= alTail(px)))
								}()
							},
						)
					},
				)
			}())) {
			ni := xaAirMkInst(
				xaAirInstDsts(ins),
				"l.eq",
				[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR14duRwIv(iv, alWrap((i + 1)), n, vt, nnM, bdM, add8M, frefs, alCons(ni, acc), true)
		} else {
			return xaAirR14duRwIv(iv, alWrap((i + 1)), n, vt, nnM, bdM, add8M, frefs, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR14duWalkRpo(rpo any, blks []any, bi any, idom any, pc any, vt any, ultM any, ult2M any, add8M any, frefs any, nnMs any, bdMs any, edits any, chg any) any {
	if (rpo == nil) {
		return alCons(edits, chg)
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		p := func() any { if (b == 0) { return -1 }; return xaAirR13IdomGet(idom, b) }()
		nn0 := func() any {
			if ((b == 0) || (p == nil) || (p < 0)) {
				return map[any]any{}
			} else {
				m := alGet(nnMs, p)
				if (m == nil) {
					return map[any]any{}
				} else {
					return m
				}
			}
		}()
		bd0 := func() any {
			if ((b == 0) || (p == nil) || (p < 0)) {
				return map[any]any{}
			} else {
				m := alGet(bdMs, p)
				if (m == nil) {
					return map[any]any{}
				} else {
					return m
				}
			}
		}()
		pbv := alGet(pc, b)
		ptm := func() any { if ((b > 0) && (!(p == nil)) && (p >= 0) && (alEqual(pbv, 1) || alEqual(pbv, 2))) { return xaAirBlkTerm(alVecRef(blks, p)) }; return nil }()
		hit := func() any {
			if ((!(ptm == nil)) &&
				alEqual(alStr(xaAirTermOp(ptm)), "br") &&
				(xaListLen(xaAirTermArgs(ptm)) == 3) &&
				alEq(xaAirVOpTag(nth(0, xaAirTermArgs(ptm))), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, xaAirTermArgs(ptm))), alSym("blk-ref")) &&
				alEq(xaAirVOpTag(nth(2, xaAirTermArgs(ptm))), alSym("blk-ref")) &&
				alEqual(alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(ptm)))), bnm) &&
				(!(alEqual(alStr(xaAirVOpArg1(nth(2, xaAirTermArgs(ptm)))), bnm)))) {
				return alGet(ultM, xaAirVOpArg1(nth(0, xaAirTermArgs(ptm))))
			} else {
				return nil
			}
		}()
		nn1 := func() any {
			if ((!(hit == nil)) &&
				alEqual(pbv, 1) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) {
				return xaAirR14duAddDom(nn0, nth(0, hit), nth(1, hit), add8M)
			} else {
				return nn0
			}
		}()
		bd1 := func() any {
			if ((!(hit == nil)) &&
				alEqual(pbv, 1) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) {
				return xaAirR14duAddDom(bd0, nth(0, hit), nth(1, hit), add8M)
			} else if ((!(hit == nil)) &&
				alEqual(pbv, 2) &&
				alTruthy(xaAirR14duNegDiamondP(
					p,
					b,
					bnm,
					nth(2, xaAirTermArgs(ptm)),
					blks,
					bi,
					pc,
					ult2M,
					nth(1, hit),
					nth(2, hit),
				))) {
				return xaAirR14duAddDom(bd0, nth(0, hit), nth(1, hit), add8M)
			} else {
				return bd0
			}
		}()
		iv := xaAirBlkInsts(blk)
		rr := func() any { if ((alLen(nn1) == 0) && (alLen(bd1) == 0)) { return alCons(iv, nil) }; return xaAirR14duRwIv(iv, 0, alLen(iv), vt, nn1, bd1, add8M, frefs, nil, nil) }()
		ed1 := func() any {
			if alTruthy(alTail(rr)) {
				return alPut(edits, b, xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(rr),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return edits
			}
		}()
		return xaAirR14duWalkRpo(
			alTail(rpo),
			blks,
			bi,
			idom,
			pc,
			vt,
			ultM,
			ult2M,
			add8M,
			frefs,
			alPut(nnMs, b, nn1),
			alPut(bdMs, b, bd1),
			ed1,
			alOr(chg, func() any { return alTail(rr) }),
		)
	}
}

func xaAirOptR14DomUntagFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		if ((nb < 2) || (!(alTruthy(xaAirR4NoRegP(blks, 0, nb))))) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
				if (alLen(it) > 0) {
					return fn
				} else {
					vl0 := xaAirR13nnVlenBlks(blks, 0, nb, vt, map[any]any{})
					sc := xaAirR14duScanRpo(
						rpo,
						blks,
						vt,
						map[any]any{},
						vl0,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
					ultM := nth(0, sc)
					add8M := nth(1, sc)
					ult2M := nth(2, sc)
					if (alLen(ultM) == 0) {
						return fn
					} else {
						pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
						frefs := xaAirUivFactRefs(fn, blks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
						wr := xaAirR14duWalkRpo(
							rpo,
							blks,
							bi,
							idom,
							pc,
							vt,
							ultM,
							ult2M,
							add8M,
							frefs,
							map[any]any{},
							map[any]any{},
							map[any]any{},
							nil,
						)
						if (!alTruthy(alTail(wr))) {
							return fn
						} else {
							return xaAirOptLCfgDce(xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blks, 0, nb, alHead(wr), nil))))
						}
					}
				}
			}
		}
	}
}

// Direct AIR-L text harness for R14-2 soundness unit tests.
func xaAirOptR14DomUntagText(src string) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		f := alHead(xaAirModFuncs(m))
		f1 := xaAirOptR14DomUntagFn(f)
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), []any{f1}, xaAirModAttrs(m)))
	}
}

// Direct AIR-L text harness for R13-1/R15-A scale-guard soundness unit tests.
func xaAirOptR13ScaleGuardText(src string) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		f := alHead(xaAirModFuncs(m))
		f1 := xaAirOptR13ScaleGuardFn(f)
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), []any{f1}, xaAirModAttrs(m)))
	}
}

func xaAirOptR6PostFn(fn any) any {
	fdu0 := xaAirOptR14DomUntagFn(fn)
	fdu := func() any {
		if alEq(fdu0, fn) {
			return fn
		} else {
			u := xaAirOptR5UntagAffineFn(fdu0)
			return xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(u, 16))))
		}
	}()
	f0a := xaAirOptR12UnboxFixSelFn(fdu)
	f0b := xaAirOptR12UnboxNilMparamFn(f0a)
	f0 := xaAirOptR11UntagCmpFn(f0b)
	f1 := xaAirOptR10UnboxFixMparamFn(f0)
	f2 := xaAirOptR9UntagMparamFn(f1)
	f3 := xaAirOptR9TailDupFn(f2)
	f3b := xaAirOptR11I32SextShlFn(f3)
	f4 := xaAirOptR9LoadxFastFn(f3b)
	return f4
}

// Post-module-IPA final CFG cleanup (`R10-B2` hot `l.ult` threading + `R10-B1` ALU sinking ->
// `R11-1` untag-cmp -> `R13-1` scale-guard -> `R13-2` nonneg-ne-neg + loop-header guard bypass):
// runs strictly AFTER `xa-air-r6m-rounds` so length-preservation proofs on single-pred store guards stay intact!
func xaAirOptR10PostModFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		f1 := xaAirOptR10SinkEdgeAluFn(xaAirOptR10ThreadHotUltFn(fn))
		f1b := xaAirOptR11UntagCmpFn(f1)
		f2 := xaAirOptR13ScaleGuardFn(f1b)
		f3 := xaAirOptR17PostModFn(xaAirOptR13NonnegNeNegFn(f2))
		return xaAirOptR10PostModFns(alTail(fns), alCons(f3, acc))
	}
}

// Post-`r4-unbox-fix-param` cleanup: re-run `untag-affine` + `i32-sar3` + `win-guard` on unboxed functions!
func xaAirOptR6PostR4ufFn(fn any) any {
	u := xaAirOptR5UntagAffineFn(fn)
	if alEq(u, fn) {
		return fn
	} else {
		return xaAirOptLCfgDce(xaAirOptR3WinGuardFn(xaAirOptR4I32Sar3Fn(xaAirR2jLoop(u, 16))))
	}
}

// Apply `xa-air-opt-r6-post-fn` to each function in `fns` (used by `xa-air-opt-r6-post-air-str`).
// local
func xaAirOptR6PostFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptR6PostFns(alTail(fns), alCons(xaAirOptR6PostFn(alHead(fns)), acc))
	}
}

// Parse an AIR-L module string, run `xa-air-opt-r6-post-fn` on every function, and return the printed AIR-L text.
func xaAirOptR6PostAirStr(src any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alCat("ERR:", alStr(alTail(pr)))
	} else {
		m := alTail(pr)
		fns1 := xaAirOptR6PostFns(xaAirModFuncs(m), nil)
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), fns1, xaAirModAttrs(m)))
	}
}

// Parse an AIR-L module string, run `xa-air-opt-r10-post-mod-fns` on its functions, and return the printed AIR-L text.
func xaAirOptR10PostAirStr(src any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alCat("ERR:", alStr(alTail(pr)))
	} else {
		m := alTail(pr)
		fns1 := xaAirOptR10PostModFns(xaAirModFuncs(m), nil)
		return xaAirPrintMod(xaAirMkMod(xaAirModName(m), xaAirModData(m), fns1, xaAirModAttrs(m)))
	}
}

