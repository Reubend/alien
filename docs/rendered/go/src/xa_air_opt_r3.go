// [Alien pure view (go) | 305 fns, 0 structs | 0 effectful]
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

// local
func xaAirR3uConstFix(op any, defM any, vt any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(op)
		ins := alGet(defM, vn)
		if ((!(ins == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "h.const") &&
			pairp(xaAirInstArgs(ins)) &&
			alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("imm-i"))) {
			k := xaAirVOpArg1(alHead(xaAirInstArgs(ins)))
			if (alTruthy(xaAirS3FixnumP(k)) && (k >= -1000000000) && (k <= 1000000000)) {
				return k
			} else {
				return nil
			}
		} else {
			fs := xaAirVValFacts(vn, vt)
			rg := func() any { if alTruthy(xaAirOptTagsHasP(fs, "fix")) { return xaAirOptBwRangeFact(fs) }; return nil }()
			if ((!(rg == nil)) &&
				alTruthy(xaAirS3FixnumP(alHead(rg))) &&
				alEqual(alHead(rg), alTail(rg)) &&
				(alHead(rg) >= -1000000000) &&
				(alHead(rg) <= 1000000000)) {
				return alHead(rg)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR3uPartEdges(eds any, hbid int64, idom any, nb int64, defM any, vt any, exts any, backs any) any {
	if (eds == nil) {
		if ((exts == nil) || (backs == nil)) {
			return nil
		} else {
			return alCons(exts, backs)
		}
	} else {
		e := alHead(eds)
		pb := alHead(e)
		op := alTail(e)
		if alTruthy(xaAirR1DomP(hbid, pb, idom, nb)) {
			return xaAirR3uPartEdges(alTail(eds), hbid, idom, nb, defM, vt, exts, alCons(e, backs))
		} else {
			k := xaAirR3uConstFix(op, defM, vt)
			if (k == nil) {
				return nil
			} else {
				return xaAirR3uPartEdges(alTail(eds), hbid, idom, nb, defM, vt, alCons(alCons(pb, k), exts), backs)
			}
		}
	}
}

// local
func xaAirR3uMatchBacks(backs any, ivBits any, defM any, ucntM any, fwM any, addM any) any {
	if (backs == nil) {
		return alCons(fwM, addM)
	} else {
		op := alTail(alHead(backs))
		if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
			return nil
		} else {
			bv := xaAirVOpArg1(op)
			fi := alGet(defM, bv)
			fas := func() any { if ((!(fi == nil)) && alEqual(alStr(xaAirInstOp(fi)), "l.fix.word") && (xaAirInstFacts(fi) == nil)) { return xaAirInstArgs(fi) }; return nil }()
			av := func() any { if (pairp(fas) && (alTail(fas) == nil) && alEq(xaAirVOpTag(alHead(fas)), alSym("var"))) { return xaAirVOpArg1(alHead(fas)) }; return nil }()
			ai := func() any { if ((!(av == nil)) && alEqual(alGet(ucntM, av), 1)) { return alGet(defM, av) }; return nil }()
			aas := func() any {
				if ((!(ai == nil)) &&
					alEqual(alStr(xaAirInstOp(ai)), "l.add") &&
					(xaAirInstFacts(ai) == nil) &&
					alTruthy(xaAirR2jtAttrsOkP(xaAirInstAttrs(ai)))) {
					return xaAirInstArgs(ai)
				} else {
					return nil
				}
			}()
			st8 := func() any {
				if ((xaListLen(aas) == 2) &&
					alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, aas)), ivBits) &&
					alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas))))) {
					return xaAirVOpArg1(nth(1, aas))
				} else {
					return -1
				}
			}()
			stp := func() any { if ((st8 > 0) && (st8 <= 8192) && ((st8 & 7) == 0)) { return alShr(st8, 3) }; return -1 }()
			if (stp <= 0) {
				return nil
			} else {
				return xaAirR3uMatchBacks(alTail(backs), ivBits, defM, ucntM, alPut(fwM, bv, av), alPut(addM, av, stp))
			}
		}
	}
}

// local
func xaAirR3uHdrBoundOk(hblk any, ivBits any, hbid int64, blocks any, blkidx any, idom any, nb int64) any {
	tm := xaAirBlkTerm(hblk)
	is := xaAirBlkInsts(hblk)
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br"))) || (alLen(is) < 2)) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		ci := alVecRef(is, alWrap((alLen(is) - 1)))
		cop := alStr(xaAirInstOp(ci))
		cas := xaAirInstArgs(ci)
		cds := xaAirInstDsts(ci)
		ok := alAnd(
			(alEqual(cop, "l.gt") || alEqual(cop, "l.ge")),
			func() any {
				return alAnd(
					pairp(cds),
					func() any {
						return alAnd(
							(alTail(cds) == nil),
							func() any {
								return alAnd(
									(xaListLen(cas) == 2),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(nth(0, cas)), alSym("var")),
											func() any {
												return alAnd(
													alEqual(xaAirVOpArg1(nth(0, cas)), ivBits),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")),
															func() any {
																return alAnd(
																	xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas))),
																	func() any {
																		return ((xaAirVOpArg1(nth(1, cas)) >= 0) &&
																			(xaAirVOpArg1(nth(1, cas)) <= 8000000000) &&
																			((xaAirVOpArg1(nth(1, cas)) & 7) == 0) &&
																			(xaListLen(tas) >= 3) &&
																			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
																			alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(cds))) &&
																			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))
																	},
																)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				)
			},
		)
		ebid := func() any { if alTruthy(ok) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
		etm := func() any { if (ebid == nil) { return nil }; return xaAirBlkTerm(alVecRef(blocks, ebid)) }()
		return ((!(etm == nil)) && alEqual(alStr(xaAirTermOp(etm)), "ret"))
	}
}

// local
func xaAirR3uChkInsts(insts []any, i int64, n int64, iv any, ivBits any, fwM any, addM any, ucntM any, sarM any, offM any, cmpM any) any {
	if (i >= n) {
		return []any{sarM, offM, cmpM}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return "" }()
		useIv := (!(alTruthy(xaAirR2uNoEscOps(as, alPut(map[any]any{}, iv, true)))))
		useVb := (!(alTruthy(xaAirR2uNoEscOps(as, alPut(map[any]any{}, ivBits, true)))))
		useFw := (!(alTruthy(xaAirR2uNoEscOps(as, fwM))))
		if alTruthy(useFw) {
			return nil
		} else if alTruthy(useIv) {
			if (alTruthy(one) && alEqual(op, "l.val.bits") && alEqual(dn, ivBits)) {
				return xaAirR3uChkInsts(insts, alWrap((i + 1)), n, iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM)
			} else {
				return nil
			}
		} else if (!alTruthy(useVb)) {
			return xaAirR3uChkInsts(insts, alWrap((i + 1)), n, iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM)
		} else if alHas(addM, dn) {
			return xaAirR3uChkInsts(insts, alWrap((i + 1)), n, iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM)
		} else if (alTruthy(one) &&
			alEqual(op, "l.sar") &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), ivBits) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR3uChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				fwM,
				addM,
				ucntM,
				alPut(sarM, dn, true),
				offM,
				cmpM,
			)
		} else if (alTruthy(one) &&
			(alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEqual(alGet(ucntM, dn), 1) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), ivBits) &&
			((alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
					(xaAirVOpArg1(nth(1, as)) >= -8000000000) &&
					(xaAirVOpArg1(nth(1, as)) <= 8000000000) &&
					((xaAirVOpArg1(nth(1, as)) & 7) == 0)) ||
				(alEqual(op, "l.add") &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), ivBits)))) {
			kind := func() any { if alEq(xaAirVOpTag(nth(1, as)), alSym("var")) { return alSym("dbl") }; return alCons(op, alDiv(xaAirVOpArg1(nth(1, as)), 8)) }()
			return xaAirR3uChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				fwM,
				addM,
				ucntM,
				sarM,
				alPut(offM, dn, kind),
				cmpM,
			)
		} else if (alTruthy(one) &&
			(alEqual(op, "l.gt") ||
				alEqual(op, "l.ge") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.le") ||
				alEqual(op, "l.eq") ||
				alEqual(op, "l.ne")) &&
			(xaAirInstFacts(ins) == nil) &&
			alTruthy(xaAirR2jtAttrsOkP(xaAirInstAttrs(ins))) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), ivBits) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= -8000000000) &&
			(xaAirVOpArg1(nth(1, as)) <= 8000000000) &&
			((xaAirVOpArg1(nth(1, as)) & 7) == 0)) {
			return xaAirR3uChkInsts(
				insts,
				alWrap((i + 1)),
				n,
				iv,
				ivBits,
				fwM,
				addM,
				ucntM,
				sarM,
				offM,
				alPut(cmpM, dn, alCons(op, alDiv(xaAirVOpArg1(nth(1, as)), 8))),
			)
		} else {
			return nil
		}
	}
}

// local
func xaAirR3uChkBlks(blocks []any, b int64, nb int64, hname any, pos int64, iv any, ivBits any, fwM any, addM any, ucntM any, sarM any, offM any, cmpM any) any {
	if (b >= nb) {
		return []any{sarM, offM, cmpM}
	} else {
		blk := alVecRef(blocks, b)
		iv0 := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r := xaAirR3uChkInsts(iv0, 0, alLen(iv0), iv, ivBits, fwM, addM, ucntM, sarM, offM, cmpM)
		tmOk := alAnd(
			(!(r == nil)),
			func() any {
				return alOr(
					(tm == nil),
					func() any {
						return xaAirR3uTermOk(xaAirTermArgs(tm), hname, pos, iv, ivBits, fwM)
					},
				)
			},
		)
		if (!alTruthy(tmOk)) {
			return nil
		} else {
			return xaAirR3uChkBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				hname,
				pos,
				iv,
				ivBits,
				fwM,
				addM,
				ucntM,
				nth(0, r),
				nth(1, r),
				nth(2, r),
			)
		}
	}
}

// Verify every argument at index != `skip-pos` on a `blk-ref` to `hname` never references `iv`, `iv-bits`, or `fw-m`.
// local
func xaAirR3uBrefOtherOk(as any, i int64, skipPos int64, iv any, ivBits any, fwM any) any {
	if (as == nil) {
		return true
	} else if (i == skipPos) {
		return xaAirR3uBrefOtherOk(alTail(as), alWrap((i + 1)), skipPos, iv, ivBits, fwM)
	} else {
		a := alHead(as)
		if (alEq(xaAirVOpTag(a), alSym("var")) &&
			alTruthy(func() any {
				v := xaAirVOpArg1(a)
				return (alEqual(v, iv) || alEqual(v, ivBits) || alHas(fwM, v))
			}())) {
			return nil
		} else {
			return xaAirR3uBrefOtherOk(alTail(as), alWrap((i + 1)), skipPos, iv, ivBits, fwM)
		}
	}
}

// local
func xaAirR3uTermOk(ops any, hname any, pos int64, iv any, ivBits any, fwM any) any {
	if (ops == nil) {
		return true
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			v := xaAirVOpArg1(o)
			if (alEqual(v, iv) || alEqual(v, ivBits) || alHas(fwM, v)) {
				return nil
			} else {
				return xaAirR3uTermOk(alTail(ops), hname, pos, iv, ivBits, fwM)
			}
		} else if alEq(tg, alSym("blk-ref")) {
			if alEqual(alStr(xaAirVOpArg1(o)), hname) {
				if alTruthy(xaAirR3uBrefOtherOk(nth(2, o), 0, pos, iv, ivBits, fwM)) {
					return xaAirR3uTermOk(alTail(ops), hname, pos, iv, ivBits, fwM)
				} else {
					return nil
				}
			} else if (alTruthy(xaAirR2uNoEscOps(nth(2, o), alPut(alPut(map[any]any{}, iv, true), ivBits, true))) &&
				alTruthy(xaAirR2uNoEscOps(nth(2, o), fwM))) {
				return xaAirR3uTermOk(alTail(ops), hname, pos, iv, ivBits, fwM)
			} else {
				return nil
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR3uTermOk(alCons(nth(2, o), alTail(ops)), hname, pos, iv, ivBits, fwM)
		} else {
			return xaAirR3uTermOk(alTail(ops), hname, pos, iv, ivBits, fwM)
		}
	}
}

// local
func xaAirR3uChkOffs(blocks []any, b int64, nb int64, offM any, offSarM any) any {
	if (b >= nb) {
		return offSarM
	} else {
		blk := alVecRef(blocks, b)
		iv0 := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		tmOk := alOr((tm == nil), func() any { return xaAirR2uNoEscOps(xaAirTermArgs(tm), offM) })
		if (!alTruthy(tmOk)) {
			return nil
		} else {
			r := xaAirR3uCoInsts(iv0, 0, alLen(iv0), offM, offSarM)
			if (r == nil) {
				return nil
			} else {
				return xaAirR3uChkOffs(blocks, alWrap((b + 1)), nb, offM, r)
			}
		}
	}
}

// local
func xaAirR3uCoInsts(insts []any, i int64, n int64, offM any, offSarM any) any {
	if (i >= n) {
		return offSarM
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		usesO := (!(alTruthy(xaAirR2uNoEscOps(as, offM))))
		if (!alTruthy(usesO)) {
			return xaAirR3uCoInsts(insts, alWrap((i + 1)), n, offM, offSarM)
		} else if (alEqual(op, "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(offM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR3uCoInsts(
				insts,
				alWrap((i + 1)),
				n,
				offM,
				alPut(offSarM, xaAirVDstName(alHead(ds)), xaAirVOpArg1(nth(0, as))),
			)
		} else {
			return nil
		}
	}
}

// local
func xaAirR3uRwInsts(insts []any, i int64, n int64, ivBits any, ivU any, fwM any, addM any, sarM any, offM any, offSarM any, cmpM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return "" }()
		if (alEqual(dn, ivBits) || alHas(fwM, dn) || alHas(sarM, dn) || alHas(offSarM, dn)) {
			return xaAirR3uRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				fwM,
				addM,
				sarM,
				offM,
				offSarM,
				cmpM,
				acc,
			)
		} else if alHas(addM, dn) {
			ni := xaAirMkInst(
				ds,
				"l.add",
				[]any{[]any{alSym("var"), ivU}, []any{alSym("imm-i"), alGet(addM, dn)}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR3uRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				fwM,
				addM,
				sarM,
				offM,
				offSarM,
				cmpM,
				alCons(ni, acc),
			)
		} else if alHas(offM, dn) {
			k := alGet(offM, dn)
			ni := func() any {
				if alEq(k, alSym("dbl")) {
					return xaAirMkInst(
						ds,
						"l.add",
						[]any{[]any{alSym("var"), ivU}, []any{alSym("var"), ivU}},
						nil,
						xaAirInstSrc(ins),
						nil,
					)
				} else {
					return xaAirMkInst(
						ds,
						alHead(k),
						[]any{[]any{alSym("var"), ivU}, []any{alSym("imm-i"), alTail(k)}},
						nil,
						xaAirInstSrc(ins),
						nil,
					)
				}
			}()
			return xaAirR3uRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				fwM,
				addM,
				sarM,
				offM,
				offSarM,
				cmpM,
				alCons(ni, acc),
			)
		} else if alHas(cmpM, dn) {
			c := alGet(cmpM, dn)
			ni := xaAirMkInst(
				ds,
				alHead(c),
				[]any{[]any{alSym("var"), ivU}, []any{alSym("imm-i"), alTail(c)}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR3uRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				fwM,
				addM,
				sarM,
				offM,
				offSarM,
				cmpM,
				alCons(ni, acc),
			)
		} else {
			return xaAirR3uRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivBits,
				ivU,
				fwM,
				addM,
				sarM,
				offM,
				offSarM,
				cmpM,
				alCons(ins, acc),
			)
		}
	}
}

// local
func xaAirR3uRwTerm(tm any, hname any, pos int64, b int64, extM any, fwM any) any {
	if (tm == nil) {
		return tm
	} else {
		return xaAirMkTerm(
			xaAirTermOp(tm),
			xaAirR3uRwTops(xaAirTermArgs(tm), hname, pos, b, extM, fwM, nil),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
	}
}

// local
func xaAirR3uRwBref(o any, hname any, pos int64, b int64, extM any, fwM any) any {
	if (alEq(xaAirVOpTag(o), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), hname)) {
		as := nth(2, o)
		a := nth(pos, as)
		na := func() any {
			if alHas(extM, b) {
				return []any{alSym("imm-i"), alGet(extM, b)}
			} else if (alEq(xaAirVOpTag(a), alSym("var")) && alHas(fwM, xaAirVOpArg1(a))) {
				return []any{alSym("var"), alGet(fwM, xaAirVOpArg1(a))}
			} else {
				return a
			}
		}()
		return []any{alSym("blk-ref"), xaAirVOpArg1(o), xaAirUivSetNth(as, pos, na, nil)}
	} else {
		return o
	}
}

// local
func xaAirR3uRwTops(ops any, hname any, pos int64, b int64, extM any, fwM any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		no := func() any {
			if alEq(tg, alSym("blk-ref")) {
				return xaAirR3uRwBref(o, hname, pos, b, extM, fwM)
			} else if alEq(tg, alSym("sw-arm")) {
				return []any{alSym("sw-arm"), nth(1, o), xaAirR3uRwBref(nth(2, o), hname, pos, b, extM, fwM)}
			} else {
				return o
			}
		}()
		return xaAirR3uRwTops(alTail(ops), hname, pos, b, extM, fwM, alCons(no, acc))
	}
}

// local
func xaAirR3uBuildSm(ks any, ivU any, offSarM any, sm any) any {
	if (ks == nil) {
		return sm
	} else {
		return xaAirR3uBuildSm(
			alTail(ks),
			ivU,
			offSarM,
			alPut(sm, alHead(ks), []any{
				alSym("var"),
				func() any { if (offSarM == nil) { return ivU }; return alGet(offSarM, alHead(ks)) }(),
			}),
		)
	}
}

// Returns nil if the same predecessor block `pb` carries two conflicting external init constants.
// local
func xaAirR3uPutPairs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		pb := alHead(alHead(ps))
		kv := alTail(alHead(ps))
		if (alHas(m, pb) && (!(alEqual(alGet(m, pb), kv)))) {
			return nil
		} else {
			return xaAirR3uPutPairs(alTail(ps), alPut(m, pb, kv))
		}
	}
}

// local
func xaAirR3uRwBlks(blocks []any, b int64, nb int64, hbid int64, hname any, pos int64, ivBits any, ivU any, extM any, fwM any, addM any, sarM any, offM any, offSarM any, cmpM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		nps := func() any { if (b == hbid) { return xaAirUivSetNth(xaAirBlkParams(blk), pos, []any{ivU, "i64", nil}, nil) }; return xaAirBlkParams(blk) }()
		nis := xaAirR3uRwInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			ivBits,
			ivU,
			fwM,
			addM,
			sarM,
			offM,
			offSarM,
			cmpM,
			nil,
		)
		ntm := xaAirR3uRwTerm(xaAirBlkTerm(blk), hname, pos, b, extM, fwM)
		return xaAirR3uRwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			hbid,
			hname,
			pos,
			ivBits,
			ivU,
			extM,
			fwM,
			addM,
			sarM,
			offM,
			offSarM,
			cmpM,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nps, nis, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR3uTryParam(fn any, blocks []any, hbid int64, pos int64, idom any, blkidx any, vt any, defM any, ucntM any) any {
	nb := alLen(blocks)
	hblk := alVecRef(blocks, hbid)
	hname := alStr(xaAirBlkName(hblk))
	p := nth(pos, xaAirBlkParams(hblk))
	iv := xaAirVParamName(p)
	ivFs := xaAirVParamFacts(p)
	if (!(alEqual(alStr(xaAirVParamType(p)), "val") && alTruthy(xaAirVHasFactP(ivFs, "fix")))) {
		return nil
	} else {
		ivBits := xaAirUivFindVbits(xaAirBlkInsts(hblk), 0, alLen(xaAirBlkInsts(hblk)), iv)
		if ((ivBits == nil) ||
			(!(alTruthy(xaAirR3uHdrBoundOk(hblk, ivBits, hbid, blocks, blkidx, idom, nb))))) {
			return nil
		} else {
			eds := xaAirUivInEdges(blocks, 0, nb, hname, pos, nil)
			pe := func() any { if (xaListLen(eds) >= 2) { return xaAirR3uPartEdges(eds, hbid, idom, nb, defM, vt, nil, nil) }; return nil }()
			if (pe == nil) {
				return nil
			} else {
				extM0 := xaAirR3uPutPairs(alHead(pe), map[any]any{})
				bm := func() any { if (extM0 == nil) { return nil }; return xaAirR3uMatchBacks(alTail(pe), ivBits, defM, ucntM, map[any]any{}, map[any]any{}) }()
				if (bm == nil) {
					return nil
				} else {
					fwM := alHead(bm)
					addM := alTail(bm)
					cr := xaAirR3uChkBlks(
						blocks,
						0,
						nb,
						hname,
						pos,
						iv,
						ivBits,
						fwM,
						addM,
						ucntM,
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
					if (cr == nil) {
						return nil
					} else {
						sarM := nth(0, cr)
						offM := nth(1, cr)
						cmpM := nth(2, cr)
						offSarM := func() any { if (alLen(offM) == 0) { return map[any]any{} }; return xaAirR3uChkOffs(blocks, 0, nb, offM, map[any]any{}) }()
						if ((offSarM == nil) ||
							(!(alLen(offSarM) == alLen(offM))) ||
							((alLen(sarM) == 0) && (alLen(offM) == 0))) {
							return nil
						} else {
							killM := xaAirR2mMergeMap(
								mapKeys(offM),
								offM,
								xaAirR2mMergeMap(
									mapKeys(addM),
									addM,
									xaAirR2mMergeMap(
										mapKeys(offSarM),
										offSarM,
										xaAirR2mMergeMap(
											mapKeys(sarM),
											sarM,
											xaAirR2mMergeMap(mapKeys(fwM), fwM, alPut(alPut(map[any]any{}, iv, true), ivBits, true)),
										),
									),
								),
							)
							if (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, killM)))) {
								return nil
							} else {
								ivU := xaAirOptLoopFreshBlk(alCat("_r3u_", iv), "", hbid, vt, map[any]any{})
								extM := extM0
								b1 := xaAirR3uRwBlks(
									blocks,
									0,
									nb,
									hbid,
									hname,
									pos,
									ivBits,
									ivU,
									extM,
									fwM,
									addM,
									sarM,
									offM,
									offSarM,
									cmpM,
									nil,
								)
								sm0 := xaAirR3uBuildSm(mapKeys(sarM), ivU, nil, map[any]any{})
								sm := xaAirR3uBuildSm(mapKeys(offSarM), ivU, offSarM, sm0)
								b2 := func() any { if (alLen(sm) == 0) { return b1 }; return xaAirOptApplySubstBlks(b1, 0, nb, sm, nil) }()
								return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2))
							}
						}
					}
				}
			}
		}
	}
}

// local
func xaAirR3uScanPs(fn any, blocks []any, hbid int64, p int64, np int64, idom any, blkidx any, vt any, defM any, ucntM any) any {
	if (p >= np) {
		return nil
	} else {
		r := xaAirR3uTryParam(fn, blocks, hbid, p, idom, blkidx, vt, defM, ucntM)
		if (!(r == nil)) {
			return r
		} else {
			return xaAirR3uScanPs(fn, blocks, hbid, alWrap((p + 1)), np, idom, blkidx, vt, defM, ucntM)
		}
	}
}

// local
func xaAirR3uScanBlks(fn any, blocks []any, b int64, nb int64, idom any, blkidx any, vt any, instTgts any, defM any, ucntM any) any {
	if (b >= nb) {
		return fn
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		if (alTruthy(xaAirVHasAttrP(at, "loop-header")) &&
			(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
			(!(alHas(instTgts, alStr(xaAirBlkName(blk)))))) {
			r := xaAirR3uScanPs(fn, blocks, b, 0, xaListLen(xaAirBlkParams(blk)), idom, blkidx, vt, defM, ucntM)
			if (!(r == nil)) {
				return r
			} else {
				return xaAirR3uScanBlks(fn, blocks, alWrap((b + 1)), nb, idom, blkidx, vt, instTgts, defM, ucntM)
			}
		} else {
			return xaAirR3uScanBlks(fn, blocks, alWrap((b + 1)), nb, idom, blkidx, vt, instTgts, defM, ucntM)
		}
	}
}

// local
func xaAirR3uRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 3) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			idom := nth(2, xaAirOptBlksPri(blocks, bi))
			it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			sc := xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
			ur := xaAirR1UcntBlks(blocks, 0, nb, map[any]any{}, map[any]any{})
			fn1 := xaAirR3uScanBlks(fn, blocks, 1, nb, idom, bi, vt, it, nth(0, sc), alHead(ur))
			if alEq(fn1, fn) {
				return fn
			} else {
				return xaAirR3uRounds(fn1, alWrap((rem - 1)))
			}
		}
	}
}

// Public R3-W1A entry: post-splice multi-backedge constant-bounded tagged-IV unboxer.
func xaAirOptR3UnboxCboundIvFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR3uRounds(fn, 4)
	}
}

// Nearest Common Dominator (NCA) of blocks `a` and `b` in dominator tree `idom`.
// local
func xaAirR3sdDomAnc(x int64, idom any, m any, fuel int64) any {
	if ((x < 0) || (fuel <= 0)) {
		return m
	} else {
		p := alGet(idom, x)
		if ((p == nil) || (p == x)) {
			return alPut(m, x, true)
		} else {
			return xaAirR3sdDomAnc(p, idom, alPut(m, x, true), alWrap((fuel - 1)))
		}
	}
}

// local
func xaAirR3sdClimb(y int64, idom any, am any, fuel int64) any {
	if ((y < 0) || (fuel <= 0)) {
		return -1
	} else if alHas(am, y) {
		return y
	} else {
		p := alGet(idom, y)
		if ((p == nil) || (p == y)) {
			return -1
		} else {
			return xaAirR3sdClimb(p, idom, am, alWrap((fuel - 1)))
		}
	}
}

// local
func xaAirR3sdNca(a int64, b int64, idom any) int64 {
	if (a == b) {
		return a
	} else if ((a < 0) || (b < 0)) {
		return -1
	} else {
		return xaAirR3sdClimb(b, idom, xaAirR3sdDomAnc(a, idom, map[any]any{}, 64), 64)
	}
}

// local
func xaAirR3sdMarkOps(ops any, b int64, idom any, um any) any {
	if (ops == nil) {
		return um
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			v := xaAirVOpArg1(o)
			cur := alGet(um, v)
			nv := func() any {
				if (cur == nil) {
					return b
				} else if (cur == b) {
					return b
				} else {
					return xaAirR3sdNca(cur, b, idom)
				}
			}()
			return xaAirR3sdMarkOps(alTail(ops), b, idom, alPut(um, v, nv))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR3sdMarkOps(xaAppendFast(nth(2, o), alTail(ops)), b, idom, um)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR3sdMarkOps(alCons(nth(2, o), alTail(ops)), b, idom, um)
		} else {
			return xaAirR3sdMarkOps(alTail(ops), b, idom, um)
		}
	}
}

// local
func xaAirR3sdUblks(blocks []any, b int64, nb int64, idom any, um any) any {
	if (b >= nb) {
		return um
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		u1 := xaAirR3sdUinsts(iv, 0, alLen(iv), b, idom, um)
		u2 := func() any { if (tm == nil) { return u1 }; return xaAirR3sdMarkOps(xaAirTermArgs(tm), b, idom, u1) }()
		return xaAirR3sdUblks(blocks, alWrap((b + 1)), nb, idom, u2)
	}
}

// Mark every SSA var referenced in a pinned op's operands or `imm-fact` payload as un-sinkable (`-1`).
// local
func xaAirR3sdPinFact(stk any, um any) any {
	if (stk == nil) {
		return um
	} else {
		x := alHead(stk)
		tl := alTail(stk)
		if pairp(x) {
			return xaAirR3sdPinFact(alCons(alHead(x), alCons(alTail(x), tl)), um)
		} else if stringp(x) {
			return xaAirR3sdPinFact(tl, alPut(um, x, -1))
		} else if symbolp(x) {
			return xaAirR3sdPinFact(tl, alPut(um, alStr(x), -1))
		} else {
			return xaAirR3sdPinFact(tl, um)
		}
	}
}

// Mark all operands of a pinned instruction (`h.refine`) as un-sinkable (`-1`) so defs never sink past it.
// local
func xaAirR3sdPinOps(ops any, um any) any {
	if (ops == nil) {
		return um
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			return xaAirR3sdPinOps(alTail(ops), alPut(um, xaAirVOpArg1(o), -1))
		} else if alEq(tg, alSym("imm-fact")) {
			return xaAirR3sdPinOps(alTail(ops), xaAirR3sdPinFact([]any{xaAirVOpArg1(o)}, um))
		} else {
			return xaAirR3sdPinOps(alTail(ops), um)
		}
	}
}

// local
func xaAirR3sdUinsts(iv []any, i int64, n int64, b int64, idom any, um any) any {
	if (i >= n) {
		return um
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		info := xaAirOpInfo(op)
		pinned := (alEqual(op, "h.refine") || ((!(info == nil)) && (!((nth(5, info) & 4) == 0))))
		u1 := func() any { if alTruthy(pinned) { return xaAirR3sdPinOps(xaAirInstArgs(ins), um) }; return xaAirR3sdMarkOps(xaAirInstArgs(ins), b, idom, um) }()
		return xaAirR3sdUinsts(iv, alWrap((i + 1)), n, b, idom, u1)
	}
}

// local
func xaAirR3sdPathOk(cur int64, src int64, blocks any, idom any, instTgts any, fuel int64) any {
	if (cur == src) {
		return true
	} else if ((cur <= 0) || (fuel <= 0)) {
		return nil
	} else {
		blk := alVecRef(blocks, cur)
		at := xaAirBlkAttrs(blk)
		if (alTruthy(xaAirVHasAttrP(at, "loop-header")) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alHas(instTgts, alStr(xaAirBlkName(blk)))) {
			return nil
		} else {
			p := alGet(idom, cur)
			if ((p == nil) || (p == cur)) {
				return nil
			} else {
				return xaAirR3sdPathOk(p, src, blocks, idom, instTgts, alWrap((fuel - 1)))
			}
		}
	}
}

// True when operand list `ops` references any variable present in map `m`.
func xaAirR3sdOpsInP(ops any, m any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alHas(m, xaAirVOpArg1(alHead(ops)))) {
		return true
	} else {
		return xaAirR3sdOpsInP(alTail(ops), m)
	}
}

// Mark any block parameter of type `ptr` into `m`.
// local
func xaAirR3sdRawPs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		return xaAirR3sdRawPs(
			alTail(ps),
			func() any { if alEqual(alStr(xaAirVParamType(p)), "ptr") { return alPut(m, xaAirVParamName(p), true) }; return m }(),
		)
	}
}

// Mark dsts of `iv[i..n)` that are `ptr`, `l.val.bits` of a non-fixnum `val`, or `i64` derived from `m`.
// local
func xaAirR3sdRawIs(iv []any, i int64, n int64, vt any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		bad := alAnd(
			one,
			func() any {
				return alOr(
					alEqual(dty, "ptr"),
					func() any {
						return alOr(
							(alEqual(op, "l.val.bits") &&
								(!(pairp(as) &&
									alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
									alTruthy(xaAirOptLicmTagP(xaAirVValFacts(xaAirVOpArg1(alHead(as)), vt), "fix"))))),
							func() any {
								return alAnd(alEqual(dty, "i64"), func() any { return xaAirR3sdOpsInP(as, m) })
							},
						)
					},
				)
			},
		)
		return xaAirR3sdRawIs(
			iv,
			alWrap((i + 1)),
			n,
			vt,
			func() any { if alTruthy(bad) { return alPut(m, dn, true) }; return m }(),
		)
	}
}

// Collect variables holding raw heap pointers or non-fixnum `l.val.bits` (never sink their consumers across safepoints).
func xaAirR3sdRawBlks(rpo any, blocks []any, vt any, m any) any {
	if (rpo == nil) {
		return m
	} else {
		blk := alVecRef(blocks, alHead(rpo))
		m1 := xaAirR3sdRawPs(xaAirBlkParams(blk), m)
		iv := xaAirBlkInsts(blk)
		return xaAirR3sdRawBlks(alTail(rpo), blocks, vt, xaAirR3sdRawIs(iv, 0, alLen(iv), vt, m1))
	}
}

// local
func xaAirR3sdScanBlk(iv []any, i int64, n int64, src int64, blocks any, idom any, instTgts any, um any, frefs any, rawM any, kept any, movedM any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(kept)), movedM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return "" }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
		tgt := func() any { if alTruthy(one) { return alGet(um, dn) }; return nil }()
		ok := alAnd(
			one,
			func() any {
				return alAnd(
					(!(tgt == nil)),
					func() any {
						return alAnd(
							(tgt >= 0),
							func() any {
								return alAnd(
									(!(tgt == src)),
									func() any {
										return alAnd(
											xaAirR2ssPureSinkP(op, dty),
											func() any {
												return alAnd(
													(xaAirInstFacts(ins) == nil),
													func() any {
														return alAnd(
															(xaAirInstAttrs(ins) == nil),
															func() any {
																return alAnd(
																	(!(alHas(frefs, dn))),
																	func() any {
																		return alAnd(
																			(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, tgt, dn)))),
																			func() any {
																				return alAnd(
																					(!(alTruthy(xaAirR3sdOpsInP(xaAirInstArgs(ins), rawM)))),
																					func() any {
																						return xaAirR3sdPathOk(tgt, src, blocks, idom, instTgts, 16)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											},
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
			return xaAirR3sdScanBlk(
				iv,
				alWrap((i + 1)),
				n,
				src,
				blocks,
				idom,
				instTgts,
				um,
				frefs,
				rawM,
				kept,
				alPut(movedM, tgt, alCons(ins, alGet(movedM, tgt))),
			)
		} else {
			return xaAirR3sdScanBlk(
				iv,
				alWrap((i + 1)),
				n,
				src,
				blocks,
				idom,
				instTgts,
				um,
				frefs,
				rawM,
				alCons(ins, kept),
				movedM,
			)
		}
	}
}

// local
func xaAirR3sdPass(rpo any, blocks []any, idom any, instTgts any, um any, frefs any, rawM any, stripM any, movedM any, chg any) any {
	if (rpo == nil) {
		return []any{stripM, movedM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		if (alTruthy(xaAirVHasAttrP(at, "handler")) || alHas(instTgts, alStr(xaAirBlkName(blk)))) {
			return xaAirR3sdPass(alTail(rpo), blocks, idom, instTgts, um, frefs, rawM, stripM, movedM, chg)
		} else {
			iv := xaAirBlkInsts(blk)
			r := xaAirR3sdScanBlk(iv, 0, alLen(iv), b, blocks, idom, instTgts, um, frefs, rawM, nil, movedM)
			bchg := (!(alLen(alHead(r)) == alLen(iv)))
			return xaAirR3sdPass(
				alTail(rpo),
				blocks,
				idom,
				instTgts,
				um,
				frefs,
				rawM,
				func() any { if alTruthy(bchg) { return alPut(stripM, b, alHead(r)) }; return stripM }(),
				alTail(r),
				alOr(chg, func() any { return bchg }),
			)
		}
	}
}

// True when no block in `blocks[b..nb)` contains an arena/catch region op (prevents sinking across `h.arena.exit`).
// local
func xaAirR3sdNoRegBlks(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return true
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirR2rlNoRegP(iv, 0, alLen(iv))) {
			return xaAirR3sdNoRegBlks(blocks, alWrap((b + 1)), nb)
		} else {
			return nil
		}
	}
}

// local
func xaAirR3sdRebuild(blocks []any, b int64, nb int64, stripM any, movedM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		iv0 := func() any { if alHas(stripM, b) { return alGet(stripM, b) }; return xaAirBlkInsts(blk) }()
		mv := alGet(movedM, b)
		iv1 := func() any { if (mv == nil) { return iv0 }; return xaAirR1PrependVec(reverse(mv), iv0, 0, alLen(iv0), nil) }()
		nbk := func() any {
			if ((!(alHas(stripM, b))) && (mv == nil)) {
				return blk
			} else {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					iv1,
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			}
		}()
		return xaAirR3sdRebuild(blocks, alWrap((b + 1)), nb, stripM, movedM, alCons(nbk, acc))
	}
}

// Public R3-W1B entry (3 rounds in RPO order so chains `a -> b -> c` sink in exact topological dominance order!).
// local
func xaAirR3sdRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 3) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blocks, bi)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			if (!(xaListLen(rpo) == nb)) {
				return fn
			} else {
				it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
				um := xaAirR3sdUblks(blocks, 0, nb, idom, map[any]any{})
				frefs := xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
				rawM := xaAirR3sdRawBlks(rpo, blocks, xaAirFnValtbl(fn), map[any]any{})
				pr := xaAirR3sdPass(rpo, blocks, idom, it, um, frefs, rawM, map[any]any{}, map[any]any{}, nil)
				if (!(alTruthy(nth(2, pr)))) {
					return fn
				} else {
					return xaAirR3sdRounds(
						xaAirOptRebuildFn(fn, xaAirR3sdRebuild(blocks, 0, nb, nth(0, pr), nth(1, pr), nil)),
						alWrap((rem - 1)),
					)
				}
			}
		}
	}
}

// local
func xaAirR3olTinyLatchP(blk any, blocks any, blkidx any) any {
	tm := xaAirBlkTerm(blk)
	at := xaAirBlkAttrs(blk)
	return alAnd(
		(xaAirBlkParams(blk) == nil),
		func() any {
			return alAnd(
				(alLen(xaAirBlkInsts(blk)) <= 2),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirVHasAttrP(at, "handler")))),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))),
								func() any {
									return alAnd(
										(!(tm == nil)),
										func() any {
											return alAnd(
												alEqual(alStr(xaAirTermOp(tm)), "jump"),
												func() any {
													return func() any {
														as := xaAirTermArgs(tm)
														tid := func() any { if (pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("blk-ref"))) { return alGet(blkidx, alStr(xaAirVOpArg1(alHead(as)))) }; return nil }()
														return alAnd(
															(!(tid == nil)),
															func() any {
																return xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, tid)), "loop-header")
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
		},
	)
}

// local
func xaAirR3olFind(blocks []any, b int64, nb int64, blkidx any, predCnt any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
			return xaAirR3olFind(blocks, alWrap((b + 1)), nb, blkidx, predCnt)
		} else {
			tas := xaAirTermArgs(tm)
			tid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref"))) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
			fid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
			if ((!(tid == nil)) &&
				(!(fid == nil)) &&
				(!(fid == alWrap((b + 1)))) &&
				(fid > 0) &&
				alEqual(alGet(predCnt, fid), 1) &&
				alTruthy(xaAirR3olTinyLatchP(alVecRef(blocks, fid), blocks, blkidx)) &&
				(!(alTruthy(xaAirR3olTinyLatchP(alVecRef(blocks, tid), blocks, blkidx))))) {
				return alCons(b, fid)
			} else {
				return xaAirR3olFind(blocks, alWrap((b + 1)), nb, blkidx, predCnt)
			}
		}
	}
}

// local
func xaAirR3olReorder(blocks []any, i int64, nb int64, after int64, mv int64, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(reverse(acc))
	} else if (i == mv) {
		return xaAirR3olReorder(blocks, alWrap((i + 1)), nb, after, mv, acc)
	} else if (i == after) {
		return xaAirR3olReorder(
			blocks,
			alWrap((i + 1)),
			nb,
			after,
			mv,
			alCons(alVecRef(blocks, mv), alCons(alVecRef(blocks, i), acc)),
		)
	} else {
		return xaAirR3olReorder(blocks, alWrap((i + 1)), nb, after, mv, alCons(alVecRef(blocks, i), acc))
	}
}

func xaAirOptR3OrderLatchFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 4) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
			hit := xaAirR3olFind(blocks, 1, nb, bi, pc)
			if (hit == nil) {
				return fn
			} else {
				return xaAirOptRebuildFn(fn, xaAirR3olReorder(blocks, 0, nb, alHead(hit), alTail(hit), nil))
			}
		}
	}
}

// Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is verified as a compiler-generated
// PTW twin ONLY when either (a) it carries `(ipa-owner base)` or (b) the same module `fns` defines the matching wrapper
// `base` whose entry block 0 is the compiler-reserved `ptw_sb` stub tailcalling `nm`. User functions named `*__pwf`
// never have a matching `ptw_sb` wrapper, so name collisions are impossible.
// local
func xaAirR3PtwSbTargets(blks []any, twinNm any) any {
	if (alLen(blks) < 1) {
		return nil
	} else {
		b0 := alVecRef(blks, 0)
		tm := xaAirBlkTerm(b0)
		return alAnd(
			alEqual(alStr(xaAirBlkName(b0)), "ptw_sb"),
			func() any {
				return alAnd(
					(!(tm == nil)),
					func() any {
						return func() any {
							top := alStr(xaAirTermOp(tm))
							tas := xaAirTermArgs(tm)
							return alOr(
								((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
									pairp(tas) &&
									alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym")) &&
									alEqual(alStr(xaAirVOpArg1(alHead(tas))), twinNm)),
								func() any {
									return xaAirR3PtwBlkTcP(blks, 1, alLen(blks), twinNm)
								},
							)
						}()
					},
				)
			},
		)
	}
}

// local
func xaAirR3PtwBlkTcP(blks []any, b int64, nb int64, twinNm any) any {
	if (b >= nb) {
		return nil
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		ok := ((!(tm == nil)) &&
			(alEqual(alStr(xaAirTermOp(tm)), "tailcall") || alEqual(alStr(xaAirTermOp(tm)), "tailcall.u")) &&
			pairp(xaAirTermArgs(tm)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm)))), twinNm))
		if alTruthy(ok) {
			return true
		} else {
			return xaAirR3PtwBlkTcP(blks, alWrap((b + 1)), nb, twinNm)
		}
	}
}

// local
func xaAirR3PtwWrapMap(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		return xaAirR3PtwWrapMap(
			alTail(fns),
			func() any { if ((alLen(blks) >= 1) && alEqual(alStr(xaAirBlkName(alVecRef(blks, 0))), "ptw_sb")) { return alPut(acc, xaAirFnName(fn), blks) }; return acc }(),
		)
	}
}

// Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is admitted ONLY when:
// 1) it carries verifier-backed module-private visibility (`mod-local` or `closed-world`, non-`entry`, non-`ffi-export`), AND
// 2) the same module `fns` defines the matching `ptw_sb` wrapper `<base>` tailcalling `nm`.
// Because `xa-air-ptw-twin-attrs` stamps `mod-local` on every compiler-generated twin (never externally exported),
// no externally linkable XAO/`--lib` function can spoof visibility even with a crafted `ptw_sb` block.
// local
func xaAirR3PtwTwinsLoop(fns any, wm any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		n := alLen(nm)
		visOk := alAnd(
			alOr(xaAirVHasAttrP(at, "mod-local"), func() any { return xaAirVHasAttrP(at, "closed-world") }),
			func() any {
				return ((!(alTruthy(xaAirVHasAttrP(at, "entry")))) && (!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))))
			},
		)
		ok := alAnd(
			visOk,
			func() any {
				return alAnd(
					(n > 5),
					func() any {
						return alAnd(
							stringEqAt(nm, alWrap((n - 5)), "__pwf"),
							func() any {
								return func() any {
									wblks := alGet(wm, alSub(nm, 0, alWrap((n - 5))))
									return alAnd((!(wblks == nil)), func() any { return xaAirR3PtwSbTargets(wblks, nm) })
								}()
							},
						)
					},
				)
			},
		)
		return xaAirR3PtwTwinsLoop(
			alTail(fns),
			wm,
			func() any { if alTruthy(ok) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

func xaAirR3PtwTwinsMap(fns any) any {
	return xaAirR3PtwTwinsLoop(fns, xaAirR3PtwWrapMap(fns, map[any]any{}), map[any]any{})
}

func xaAirR3ipPwfNameP(nm any) any {
	n := alLen(nm)
	return alAnd((n >= 5), func() any { return stringEqAt(nm, alWrap((n - 5)), "__pwf") })
}

// local
func xaAirR3ipInstsOk(iv []any, i int64, n int64, top string) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		info := xaAirOpInfo(op)
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "call.rt") &&
				(i == alWrap((n - 1))) &&
				alEqual(top, "unreachable") &&
				(xaAirInstDsts(ins) == nil) &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alTruthy(func() any {
					sn := alStr(xaAirVOpArg1(alHead(as)))
					return (alEqual(sn, "rt_err_i32_rng") ||
						alEqual(sn, "rt_err_u8_rng") ||
						alEqual(sn, "rt_prim_oob") ||
						alEqual(sn, "rt_div_zero"))
				}())) ||
			((!(info == nil)) &&
				(!alTruthy(xaAirVAnyCallOpP(op))) &&
				(!(alEqual(op, "l.alloc"))) &&
				(!(alEqual(op, "h.alloc"))) &&
				((nth(4, info) & 156) == 0))) {
			return xaAirR3ipInstsOk(iv, alWrap((i + 1)), n, top)
		} else {
			return nil
		}
	}
}

func xaAirR3ipBlksOk(blocks []any, b int64, nb int64, vt any, blkidx any, ni int64) int64 {
	if (b >= nb) {
		return ni
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		k := alLen(iv)
		ni1 := alWrap((ni + k))
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tmOk := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					(xaAirTermAttrs(tm) == nil),
					func() any {
						return alAnd(
							xaAirOptHInlineTermRefsValidP(tas, blkidx),
							func() any {
								return alOr(
									alEqual(top, "jump"),
									func() any {
										return alOr(
											alEqual(top, "br"),
											func() any {
												return alOr(
													alEqual(top, "unreachable"),
													func() any {
														return alOr(
															xaAirOptNonuserTrapP(top, tas),
															func() any {
																return alAnd(
																	alEqual(top, "ret"),
																	func() any {
																		return alAnd((xaListLen(tas) == 1), func() any { return xaAirOptLicmVarP(alHead(tas)) })
																	},
																)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				)
			},
		)
		if ((ni1 <= 480) &&
			alTruthy(tmOk) &&
			(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
			alTruthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), vt)) &&
			alTruthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
			alTruthy(xaAirR3ipInstsOk(iv, 0, k, top))) {
			return xaAirR3ipBlksOk(blocks, alWrap((b + 1)), nb, vt, blkidx, ni1)
		} else {
			return -1
		}
	}
}

// local
func xaAirR3ipCands(fns any, ptwM any, badM any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		ok0 := alAnd(
			alHas(ptwM, nm),
			func() any {
				return alAnd(
					(!(alHas(badM, nm))),
					func() any {
						return alAnd(
							xaAirOptLicmTagP(at, "loop-opt"),
							func() any {
								return ((!(alTruthy(xaAirVHasAttrP(at, "opt-size")))) &&
									(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))) &&
									(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))) &&
									(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
									(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))) &&
									(xaListLen(xaAirFnRets(fn)) == 1) &&
									(nb >= 1) &&
									(nb <= 24) &&
									(xaListLen(xaAirBlkParams(alVecRef(blocks, 0))) == xaAirFnParamsLen(fn)))
							},
						)
					},
				)
			},
		)
		ni := func() any { if alTruthy(ok0) { return xaAirR3ipBlksOk(blocks, 0, nb, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), 0) }; return -1 }()
		return xaAirR3ipCands(
			alTail(fns),
			ptwM,
			badM,
			func() any { if (ni >= 0) { return alPut(acc, nm, alCons(fn, ni)) }; return acc }(),
		)
	}
}

// local
func xaAirFnParamsLen(fn any) int64 {
	return xaListLen(xaAirFnParams(fn))
}

// local
func xaAirR3ipMap(fns any, ptwM any, cands any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nfn := func() any {
			if (alHas(ptwM, nm) &&
				alTruthy(xaAirOptLicmTagP(at, "loop-opt")) &&
				(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))) &&
				(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))) &&
				(!(alTruthy(xaAirOptHasHandlerP(blocks, 0, alLen(blocks)))))) {
				return xaAirOptLlFnLoop(fn, cands, 8, 600)
			} else {
				return fn
			}
		}()
		return xaAirR3ipMap(alTail(fns), ptwM, cands, alCons(nfn, acc))
	}
}

// local
func xaAirR3UnrollMod(fns any, ptwM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		f := alHead(fns)
		isP := alAnd(xaAirOptLoopEnabledP(f), func() any { return alHas(ptwM, xaAirFnName(f)) })
		fj := func() any { if alTruthy(isP) { return xaAirR2jLoop(f, 64) }; return f }()
		f0 := func() any { if alEq(fj, f) { return f }; return xaAirOptLFnCore(fj) }()
		f1 := func() any { if alTruthy(isP) { return xaAirR2uRounds(f0, 10) }; return f0 }()
		f2 := func() any { if alEq(f1, f0) { return f0 }; return xaAirOptLFnCore(xaAirR2jLoop(f1, 64)) }()
		return xaAirR3UnrollMod(alTail(fns), ptwM, alCons(f2, acc))
	}
}

func xaAirOptR3InlPwfFns(fns any) any {
	ptwM := xaAirR3PtwTwinsMap(fns)
	f0 := func() any { if (alLen(ptwM) == 0) { return fns }; return xaAirR3UnrollMod(fns, ptwM, nil) }()
	bad0 := func() any { if (alLen(ptwM) == 0) { return map[any]any{} }; return alTail(xaAirR3lpScanCFns(f0, map[any]any{}, map[any]any{})) }()
	c1 := func() any { if (alLen(ptwM) == 0) { return map[any]any{} }; return xaAirR3ipCands(f0, ptwM, bad0, map[any]any{}) }()
	f1 := func() any { if (alLen(c1) == 0) { return f0 }; return xaAirR3ipMap(f0, ptwM, c1, nil) }()
	f1u := func() any { if alEq(f1, f0) { return f1 }; return xaAirR3UnrollMod(f1, ptwM, nil) }()
	bad1 := func() any { if alEq(f1u, f0) { return bad0 }; return alTail(xaAirR3lpScanCFns(f1u, map[any]any{}, map[any]any{})) }()
	c2 := func() any { if alEq(f1u, f0) { return map[any]any{} }; return xaAirR3ipCands(f1u, ptwM, bad1, map[any]any{}) }()
	f2 := func() any { if (alLen(c2) == 0) { return f1u }; return xaAirR3ipMap(f1u, ptwM, c2, nil) }()
	if alEq(f2, f1u) {
		return f2
	} else {
		return xaAirR3UnrollMod(f2, ptwM, nil)
	}
}

// Public R2/R3 post-splice module pass driver (relocated from `xa_air_fmt` to keep it < 3000 LOC).
func xaAirOptR2PostFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f0a := xaAirOptR2RecTcPeelFn(fn)
		f0b := xaAirOptR2RecLeafFn(f0a)
		f0c := xaAirOptR2SplitDomEqFn(f0b)
		f0 := xaAirOptR3SplitDomUleFn(f0c)
		f1 := xaAirR2uRounds(f0, 10)
		f1b0 := func() any { if alEq(f1, f0) { return f1 }; return xaAirR2jLoop(f1, 64) }()
		f1b := xaAirOptR3FixI32ParamFn(f1b0)
		f1s := xaAirOptR1Sar3FnEx(f1b, true)
		f1c0 := func() any { if (alEq(f1b, f0) && alEq(f1s, f1b)) { return f1s }; return xaAirOptLFnCore(f1s) }()
		f1d := xaAirOptR3DomSar3Fn(f1c0)
		f1c := xaAirOptR3WinGuardFn(func() any { if alEq(f1b, f0) { return f1d }; return xaAirOptBwFn(f1d) }())
		f2a := xaAirOptR3DropDupBceFn(xaAirOptR3WrapCseFn(xaAirOptR3FoldI32CmpFn(xaAirOptR2PostDomFn(f1c))))
		f2m := xaAirOptR3PredStFwdFn(f2a)
		f2 := xaAirOptR16F64DivsqrtSlpFn(xaAirOptR3DeadStorexFn(xaAirOptR2MemfwdFn(xaAirOptR2Slp2Fn(f2m))))
		f2u := xaAirOptR2UnswitchLeafFn(f2)
		f2u2 := func() any { if alEq(f2u, f2) { return f2u }; return xaAirR2uRounds(f2u, 4) }()
		f2j := xaAirOptR2JthreadFn(f2u2)
		f2s := xaAirOptR3SinkDomFn(f2j)
		f2b := xaAirOptR2SchedSelFn(f2s)
		f3 := xaAirOptR2ConstHoistFn(f2b)
		f3u0 := xaAirOptUnboxTagIvFn(f3)
		f3u := xaAirOptR3UnboxCboundIvFn(f3u0)
		f4 := xaAirOptR2Unroll2StridedFn(f3u)
		f4s := func() any { if alEq(f4, f3u) { return f4 }; return xaAirOptR1Sar3FnEx(f4, true) }()
		f5 := xaAirOptR3MlLoopFn(f4s)
		f5b := xaAirOptR4PostFn(f5)
		f6 := xaAirOptR3OrderLatchFn(f5b)
		if alEq(f6, fn) {
			return fn
		} else {
			return xaAirOptLCseImm64Fn(xaAirOptLHoistImm64Fn(f6))
		}
	}
}

// Run R2/R3/R4/R5/R9/R10 post-splice module passes with `mod-data` escape tracking.
func xaAirOptR2PostModData(fns any, modData any) any {
	f1 := xaAirOptR3InlPwfFns(fns)
	f2 := xaAirOptR3PropLenRetFnsData(xaAirOptR3IpaI32PwfFnsData(f1, modData), modData)
	return xaAirOptR4PostModData(xaAirOptR2PostModLoop(f2, nil), modData)
}

// Legacy 1-arg wrapper forwarding `nil` `mod-data`.
func xaAirOptR2PostMod(fns any) any {
	return xaAirOptR2PostModData(fns, nil)
}

// local
func xaAirOptR2PostModLoop(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptR2PostModLoop(alTail(fns), alCons(xaAirOptR2PostFn(alHead(fns)), acc))
	}
}

func xaAirOptR3SinkDomFn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "ffi-export")) ||
		alTruthy(func() any {
			blks := xaAirFnBlocks(fn)
			return (!(alTruthy(xaAirR3sdNoRegBlks(blks, 0, alLen(blks)))))
		}())) {
		return fn
	} else {
		return xaAirR3sdRounds(fn, 3)
	}
}

// R3-W5A: Dominating `l.ule x K` Short-Circuit Join Splitting (`and_5 -> els_3` where `0 <= x <= K` is proven!).
// When `P` ends in `br (l.ule x (i K)) A J` and `A` (1-pred) branches to `J` (`pred-cnt[J] == 2`, `<= 14` non-loop
// reachable blocks in `J`'s region containing `(l.gt x K)` or `(l.lt x 0)`), clone `J`'s region for `A -> J`
// folding `(l.gt x K) -> 0` and `(l.lt x 0) -> 0` (100% sound: `x <=u K` implies `0 <= x <= K`!).
// local
func xaAirR3ulHasCmp(iv []any, i int64, n int64, x any, k int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if ((xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), x) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			((alEqual(op, "l.gt") && alEqual(xaAirVOpArg1(nth(1, as)), k)) ||
				(alEqual(op, "l.lt") && alEqual(xaAirVOpArg1(nth(1, as)), 0)))) {
			return true
		} else {
			return xaAirR3ulHasCmp(iv, alWrap((i + 1)), n, x, k)
		}
	}
}

// local
func xaAirR3ulFoldIs(iv []any, i int64, n int64, x any, k int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		hit := (pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), x) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			((alEqual(op, "l.gt") && alEqual(xaAirVOpArg1(nth(1, as)), k)) ||
				(alEqual(op, "l.lt") && alEqual(xaAirVOpArg1(nth(1, as)), 0))))
		nins := func() any {
			if alTruthy(hit) {
				return xaAirMkInst(
					ds,
					"l.eq",
					[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		return xaAirR3ulFoldIs(iv, alWrap((i + 1)), n, x, k, alCons(nins, acc))
	}
}

// local
func xaAirR3ulReach(wl any, blocks any, bi any, jbid int64, seen any, lim int64) any {
	if (wl == nil) {
		return seen
	} else if (lim <= 0) {
		return nil
	} else {
		b := alHead(wl)
		if alHas(seen, b) {
			return xaAirR3ulReach(alTail(wl), blocks, bi, jbid, seen, lim)
		} else {
			blk := alVecRef(blocks, b)
			at := xaAirBlkAttrs(blk)
			if (alTruthy(xaAirVHasAttrP(at, "handler")) || alTruthy(xaAirVHasAttrP(at, "loop-header"))) {
				if (b == jbid) {
					return nil
				} else {
					return xaAirR3ulReach(alTail(wl), blocks, bi, jbid, seen, lim)
				}
			} else {
				tm := xaAirBlkTerm(blk)
				nx := func() any { if (tm == nil) { return nil }; return xaAirR2eqTargs(xaAirTermArgs(tm), bi, nil) }()
				return xaAirR3ulReach(
					xaRevPrepend(nx, alTail(wl)),
					blocks,
					bi,
					jbid,
					alPut(seen, b, true),
					alWrap((lim - 1)),
				)
			}
		}
	}
}

// local
func xaAirR3ulClone(bids any, blocks any, vren any, bsetN any, sfx any, x any, k int64, acc any) any {
	if (bids == nil) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, alHead(bids))
		bn := alCat(alStr(xaAirBlkName(blk)), sfx)
		nps := xaAirR2uRenDsts(xaAirBlkParams(blk), vren, nil)
		iv0 := xaAirR3ulFoldIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), x, k, nil)
		nis := xaAirR2uRenInsts(iv0, 0, alLen(iv0), vren, bsetN, "", "", sfx, nil)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR3ulClone(
			alTail(bids),
			blocks,
			vren,
			bsetN,
			sfx,
			x,
			k,
			alCons(xaAirMkBlk(-1, bn, nps, nis, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR3ulScan(blocks []any, b int64, nb int64, bi any, predCnt any, defM any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br"))) || (!(xaAirTermAttrs(tm) == nil))) {
			return xaAirR3ulScan(blocks, alWrap((b + 1)), nb, bi, predCnt, defM)
		} else {
			tas := xaAirTermArgs(tm)
			ci := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
			cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ule")) { return xaAirInstArgs(ci) }; return nil }()
			abid := func() any {
				if ((xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
					(xaAirVOpArg1(nth(1, cas)) >= 0) &&
					alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
					(nth(2, nth(1, tas)) == nil) &&
					alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
					(nth(2, nth(2, tas)) == nil)) {
					return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
				} else {
					return nil
				}
			}()
			jbid := func() any { if (abid == nil) { return nil }; return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }()
			ablk := func() any {
				if ((!(abid == nil)) &&
					(!(jbid == nil)) &&
					(!(abid == jbid)) &&
					alEqual(alGet(predCnt, abid), 1) &&
					alEqual(alGet(predCnt, jbid), 2)) {
					return alVecRef(blocks, abid)
				} else {
					return nil
				}
			}()
			atm := func() any { if (ablk == nil) { return nil }; return xaAirBlkTerm(ablk) }()
			atas := func() any { if ((!(atm == nil)) && alEqual(alStr(xaAirTermOp(atm)), "br") && (xaAirTermAttrs(atm) == nil)) { return xaAirTermArgs(atm) }; return nil }()
			jnm := func() any { if (jbid == nil) { return "" }; return alStr(xaAirBlkName(alVecRef(blocks, jbid))) }()
			aToJ := ((xaListLen(atas) >= 3) &&
				alEq(xaAirVOpTag(nth(2, atas)), alSym("blk-ref")) &&
				alEqual(alStr(xaAirVOpArg1(nth(2, atas))), jnm) &&
				(nth(2, nth(2, atas)) == nil))
			x := func() any { if alTruthy(aToJ) { return xaAirVOpArg1(nth(0, cas)) }; return nil }()
			k := func() any { if alTruthy(aToJ) { return xaAirVOpArg1(nth(1, cas)) }; return 0 }()
			rset := func() any {
				if (alTruthy(aToJ) &&
					alTruthy(xaAirR3ulHasCmp(
						xaAirBlkInsts(alVecRef(blocks, jbid)),
						0,
						alLen(xaAirBlkInsts(alVecRef(blocks, jbid))),
						x,
						k,
					))) {
					return xaAirR3ulReach([]any{jbid}, blocks, bi, jbid, map[any]any{}, 18)
				} else {
					return nil
				}
			}()
			if (!(rset == nil)) {
				return []any{abid, jbid, x, k, rset, mapKeys(rset)}
			} else {
				return xaAirR3ulScan(blocks, alWrap((b + 1)), nb, bi, predCnt, defM)
			}
		}
	}
}

// local
func xaAirR3ulFindClamp(iv []any, i int64, n int64, gtM any, ltM any, nsel int64, b0Dset any, skipX any) any {
	if (i >= n) {
		if (nsel < 4) {
			return nil
		} else {
			return xaAirR3ulMatchClamp(mapKeys(gtM), gtM, ltM)
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ns1 := func() any { if alEqual(op, "l.select") { return alWrap((nsel + 1)) }; return nsel }()
		two := ((xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")))
		x := func() any { if alTruthy(two) { return xaAirVOpArg1(nth(0, as)) }; return nil }()
		k := func() any { if alTruthy(two) { return xaAirVOpArg1(nth(1, as)) }; return 0 }()
		okx := alAnd(
			two,
			func() any {
				return alAnd(
					(!(alEqual(x, skipX))),
					func() any {
						return alAnd((!(alHas(b0Dset, x))), func() any { return xaAirS3FixnumP(k) })
					},
				)
			},
		)
		gm1 := func() any { if (alTruthy(okx) && alEqual(op, "l.gt") && (k > 0)) { return alPut(gtM, x, k) }; return gtM }()
		lm1 := func() any { if (alTruthy(okx) && alEqual(op, "l.lt") && (k == 0)) { return alPut(ltM, x, true) }; return ltM }()
		return xaAirR3ulFindClamp(iv, alWrap((i + 1)), n, gm1, lm1, ns1, b0Dset, skipX)
	}
}

// local
func xaAirR3ulMatchClamp(ks any, gtM any, ltM any) any {
	if (ks == nil) {
		return nil
	} else if alHas(ltM, alHead(ks)) {
		return alCons(alHead(ks), alGet(gtM, alHead(ks)))
	} else {
		return xaAirR3ulMatchClamp(alTail(ks), gtM, ltM)
	}
}

// local
func xaAirR3ulAddDsts(ds any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		return xaAirR3ulAddDsts(alTail(ds), alPut(acc, xaAirVParamName(alHead(ds)), true))
	}
}

// local
func xaAirR3ulBlkDset(iv []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirR3ulBlkDset(iv, alWrap((i + 1)), n, xaAirR3ulAddDsts(xaAirInstDsts(alVecRef(iv, i)), acc))
	}
}

// local
func xaAirR3ulGuardScan(blocks []any, b int64, nb int64, bi any, pc any, skipX any, origJnm any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		ok0 := ((b > 0) &&
			alEqual(alStr(xaAirBlkName(blk)), origJnm) &&
			(xaAirBlkParams(blk) == nil) &&
			alEqual(alGet(pc, b), 1) &&
			(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "cold")))) &&
			(alLen(iv) >= 8))
		bd := func() any { if alTruthy(ok0) { return xaAirR3ulBlkDset(iv, 0, alLen(iv), map[any]any{}) }; return nil }()
		cl := func() any { if alTruthy(ok0) { return xaAirR3ulFindClamp(iv, 0, alLen(iv), map[any]any{}, map[any]any{}, 0, bd, skipX) }; return nil }()
		rset := func() any { if (!(cl == nil)) { return xaAirR3ulReach([]any{b}, blocks, bi, b, map[any]any{}, 18) }; return nil }()
		if (!(rset == nil)) {
			return []any{b, alHead(cl), alTail(cl), rset, mapKeys(rset)}
		} else {
			return xaAirR3ulGuardScan(blocks, alWrap((b + 1)), nb, bi, pc, skipX, origJnm)
		}
	}
}

// local
func xaAirR3ulPickVnm(pfx any, vt any, k int64) any {
	c := alCat(pfx, alStr(k))
	if alHas(vt, c) {
		return xaAirR3ulPickVnm(pfx, vt, alWrap((k + 1)))
	} else {
		return c
	}
}

// local
func xaAirR3ulPickBnm(pfx any, bi any, k int64) any {
	c := alCat(pfx, alStr(k))
	if alHas(bi, c) {
		return xaAirR3ulPickBnm(pfx, bi, alWrap((k + 1)))
	} else {
		return c
	}
}

// On the FALSE branch of `l.ule x K` (`K >= 0`), `x` is NOT in `[0, K]`, so `(l.gt x K)` is equivalent to `(l.ge x 0)`
// and `(l.select (l.lt x 0) a (l.select (l.gt x K) b c))` becomes `(l.select (l.lt x 0) a b)` (`c` dead!).
// local
func xaAirR3ulFoldOobIs(iv []any, i int64, n int64, x any, k int64, ltV any, gtV any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVParamName(alHead(ds)) }; return nil }()
		isGt := ((!(dnm == nil)) &&
			alEqual(op, "l.gt") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), x) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), k))
		isLt := ((!(dnm == nil)) &&
			alEqual(op, "l.lt") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), x) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 0))
		gt1 := func() any { if alTruthy(isGt) { return dnm }; return gtV }()
		lt1 := func() any { if alTruthy(isLt) { return dnm }; return ltV }()
		nins := func() any {
			if alTruthy(isGt) {
				return xaAirMkInst(
					ds,
					"l.ge",
					[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), 0}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		return xaAirR3ulFoldOobIs(iv, alWrap((i + 1)), n, x, k, lt1, gt1, alCons(nins, acc))
	}
}

// local
func xaAirR3ulSimpOobSel(iv []any, i int64, n int64, ltV any, gtV any, ltSel any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVParamName(alHead(ds)) }; return nil }()
		isLs := ((!(ltV == nil)) &&
			(!(dnm == nil)) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), ltV))
		ls1 := func() any { if alTruthy(isLs) { return alPut(ltSel, dnm, nth(1, as)) }; return ltSel }()
		isGs := ((!(gtV == nil)) &&
			alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), gtV) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alHas(ls1, xaAirVOpArg1(nth(2, as))))
		nins := func() any {
			if alTruthy(isGs) {
				return xaAirMkInst(
					ds,
					"l.select",
					[]any{nth(0, as), nth(1, as), alGet(ls1, xaAirVOpArg1(nth(2, as)))},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		return xaAirR3ulSimpOobSel(iv, alWrap((i + 1)), n, ltV, gtV, ls1, alCons(nins, acc))
	}
}

// local
func xaAirR3ulFindV(iv []any, i int64, n int64, opS any, x any, k int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(op, opS) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), x) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), k)) {
			return xaAirVParamName(alHead(ds))
		} else {
			return xaAirR3ulFindV(iv, alWrap((i + 1)), n, opS, x, k)
		}
	}
}

// local
func xaAirR3ulOobBlk(blk any, x any, k int64) any {
	iv := xaAirBlkInsts(blk)
	n := alLen(iv)
	ltV := xaAirR3ulFindV(iv, 0, n, "l.lt", x, 0)
	gtV := xaAirR3ulFindV(iv, 0, n, "l.gt", x, k)
	if ((ltV == nil) || (gtV == nil)) {
		return blk
	} else {
		iv1 := xaAirR3ulFoldOobIs(iv, 0, n, x, k, nil, nil, nil)
		iv2 := xaAirR3ulSimpOobSel(iv1, 0, alLen(iv1), ltV, gtV, map[any]any{}, nil)
		return xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			iv2,
			xaAirBlkTerm(blk),
			xaAirBlkAttrs(blk),
		)
	}
}

// local
func xaAirR3ulGuardFn(fn any, skipX any, skipK int64, origJnm any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 4) ||
		(nb > 64) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
		it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		hit := xaAirR3ulGuardScan(blocks, 0, nb, bi, pc, skipX, origJnm)
		if (hit == nil) {
			return fn
		} else {
			jbid := nth(0, hit)
			x := nth(1, hit)
			k := nth(2, hit)
			rset := nth(3, hit)
			rbids := nth(4, hit)
			db := xaAirR2eqDset(rbids, blocks, map[any]any{}, map[any]any{})
			if ((!(alTruthy(xaAirR2eqNoTgtsP(mapKeys(alTail(db)), it)))) ||
				(!(alTruthy(xaAirR2uNoEsc(blocks, 0, nb, rset, alHead(db))))) ||
				(!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, alPut(alHead(db), x, true)))))) {
				return fn
			} else {
				sfx := xaAirR2PickSfx("_ug", mapKeys(alHead(db)), mapKeys(alTail(db)), vt, bi, 1)
				cnm := xaAirR3ulPickVnm("_ugc", vt, 1)
				onm := xaAirR3ulPickBnm(alCat(alStr(xaAirBlkName(alVecRef(blocks, jbid))), "_uo"), bi, 1)
				vren := xaAirR2uBuildVren(mapKeys(alHead(db)), sfx, map[any]any{})
				jblk0 := xaAirR3ulOobBlk(alVecRef(blocks, jbid), skipX, skipK)
				blks0 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, jbid, jblk0), nil)
				clones := xaAirR3ulClone(rbids, blks0, vren, alTail(db), sfx, x, k, nil)
				jnm := alStr(xaAirBlkName(jblk0))
				inNm := alCat(jnm, sfx)
				gblk := xaAirMkBlk(
					jbid,
					jnm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{cnm, "b1"}},
								"l.ule",
								[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), k}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), cnm},
							[]any{alSym("blk-ref"), inNm, nil},
							[]any{alSym("blk-ref"), onm, nil},
						},
						nil,
						nil,
					),
					xaAirBlkAttrs(jblk0),
				)
				oblk := xaAirMkBlk(
					-1,
					onm,
					nil,
					xaAirBlkInsts(jblk0),
					xaAirBlkTerm(jblk0),
					alCons("cold", xaAirBlkAttrs(jblk0)),
				)
				blks1 := xaAirR2ApplyEdits(blks0, 0, nb, alPut(map[any]any{}, jbid, gblk), nil)
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(blks1, 0, nb, alCons(oblk, clones), nil)))
			}
		}
	}
}

// local
func xaAirR3ulMapOob(blks any, jcnm any, x any, k int64, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		return xaAirR3ulMapOob(
			alTail(blks),
			jcnm,
			x,
			k,
			alCons(func() any { if alEqual(alStr(xaAirBlkName(b)), jcnm) { return xaAirR3ulOobBlk(b, x, k) }; return b }(), acc),
		)
	}
}

func xaAirOptR3SplitDomUleFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 5) ||
		(nb > 48) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
		defM := nth(
			0,
			xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
		)
		it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		hit := xaAirR3ulScan(blocks, 0, nb, bi, pc, defM)
		if (hit == nil) {
			return fn
		} else {
			abid := nth(0, hit)
			jbid := nth(1, hit)
			x := nth(2, hit)
			k := nth(3, hit)
			rset := nth(4, hit)
			rbids := nth(5, hit)
			db := xaAirR2eqDset(rbids, blocks, map[any]any{}, map[any]any{})
			if ((!(alTruthy(xaAirR2eqNoTgtsP(mapKeys(alTail(db)), it)))) ||
				(!(alTruthy(xaAirR2uNoEsc(blocks, 0, nb, rset, alHead(db))))) ||
				(!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, alPut(alHead(db), x, true)))))) {
				return fn
			} else {
				sfx := xaAirR2PickSfx("_ul", mapKeys(alHead(db)), mapKeys(alTail(db)), vt, bi, 1)
				vren := xaAirR2uBuildVren(mapKeys(alHead(db)), sfx, map[any]any{})
				ablk := alVecRef(blocks, abid)
				atm := xaAirBlkTerm(ablk)
				atas := xaAirTermArgs(atm)
				aci := func() any { if alEq(xaAirVOpTag(nth(0, atas)), alSym("var")) { return alGet(defM, xaAirVOpArg1(nth(0, atas))) }; return nil }()
				acas := func() any { if ((!(aci == nil)) && alEqual(alStr(xaAirInstOp(aci)), "l.ule")) { return xaAirInstArgs(aci) }; return nil }()
				hasY := alAnd(
					(xaListLen(acas) == 2),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(nth(0, acas)), alSym("var")),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(nth(1, acas)), alSym("imm-i")),
									func() any {
										return alAnd(
											xaAirS3FixnumP(xaAirVOpArg1(nth(1, acas))),
											func() any {
												return (xaAirVOpArg1(nth(1, acas)) >= 0)
											},
										)
									},
								)
							},
						)
					},
				)
				clones0 := xaAirR3ulClone(rbids, blocks, vren, alTail(db), sfx, x, k, nil)
				jcnm := alCat(alStr(xaAirBlkName(alVecRef(blocks, jbid))), sfx)
				clones := func() any { if alTruthy(hasY) { return xaAirR3ulMapOob(clones0, jcnm, xaAirVOpArg1(nth(0, acas)), xaAirVOpArg1(nth(1, acas)), nil) }; return clones0 }()
				jref := nth(2, atas)
				nablk := xaAirMkBlk(
					abid,
					xaAirBlkName(ablk),
					xaAirBlkParams(ablk),
					xaAirBlkInsts(ablk),
					xaAirMkTerm(
						"br",
						[]any{
							nth(0, atas),
							nth(1, atas),
							[]any{alSym("blk-ref"), alCat(alStr(xaAirVOpArg1(jref)), sfx), nth(2, jref)},
						},
						xaAirTermSrc(atm),
						nil,
					),
					xaAirBlkAttrs(ablk),
				)
				blks1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, abid, nablk), nil)
				return xaAirR3ulGuardFn(
					xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(blks1, 0, nb, clones, nil))),
					x,
					k,
					alStr(xaAirBlkName(alVecRef(blocks, jbid))),
				)
			}
		}
	}
}

// Collect block params that only ever receive `p0nm` (directly or across loop-header phis).
// local
func xaAirR3lpRecArgs(ps any, as any, pm any) any {
	if ((ps == nil) || (as == nil)) {
		return pm
	} else {
		pn := xaAirVParamName(alHead(ps))
		a := alHead(as)
		v := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
		cur := alGet(pm, pn)
		return xaAirR3lpRecArgs(
			alTail(ps),
			alTail(as),
			alPut(pm, pn, func() any {
				if (v == nil) {
					return alSym("bad")
				} else if alEq(cur, alSym("bad")) {
					return alSym("bad")
				} else {
					return alCons(v, cur)
				}
			}()),
		)
	}
}

// Scan terminator block-ref arguments for non-entry, non-handler, non-inst-target blocks into `pm`.
// local
func xaAirR3lpScanTargs(tas any, bi any, blks any, it any, pm any) any {
	if (tas == nil) {
		return pm
	} else {
		op := alHead(tas)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			bnm := alStr(xaAirVOpArg1(op))
			bid := alGet(bi, bnm)
			blk := func() any { if ((!(bid == nil)) && (bid > 0) && (!(alHas(it, bnm)))) { return alVecRef(blks, bid) }; return nil }()
			ok := ((!(blk == nil)) && (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
			return xaAirR3lpScanTargs(
				alTail(tas),
				bi,
				blks,
				it,
				func() any { if alTruthy(ok) { return xaAirR3lpRecArgs(xaAirBlkParams(blk), nth(2, op), pm) }; return pm }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR3lpScanTargs(alCons(nth(2, op), alTail(tas)), bi, blks, it, pm)
		} else {
			return xaAirR3lpScanTargs(alTail(tas), bi, blks, it, pm)
		}
	}
}

// Accumulate incoming terminator arguments per non-entry block param using precomputed `it` inst-target set.
// local
func xaAirR3lpScanBlksIt(blks []any, b int64, nb int64, bi any, it any, pm any) any {
	if (b >= nb) {
		return pm
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		return xaAirR3lpScanBlksIt(
			blks,
			alWrap((b + 1)),
			nb,
			bi,
			it,
			func() any { if (tm == nil) { return pm }; return xaAirR3lpScanTargs(xaAirTermArgs(tm), bi, blks, it, pm) }(),
		)
	}
}

// Collect incoming terminator args for non-entry, non-handler, non-inst-target block params across `blks`.
// local
func xaAirR3lpScanBlks(blks []any, b int64, nb int64, bi any, pm any) any {
	return xaAirR3lpScanBlksIt(blks, b, nb, bi, xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{}), pm)
}

// local
func xaAirR3lpInEqP(vs any, eqm any, pn any) any {
	if (vs == nil) {
		return true
	} else if (alEqual(alHead(vs), pn) || alHas(eqm, alHead(vs))) {
		return xaAirR3lpInEqP(alTail(vs), eqm, pn)
	} else {
		return nil
	}
}

// local
func xaAirR3lpEqStep(ks any, pm any, eqm any, chg any) any {
	if (ks == nil) {
		return alCons(eqm, chg)
	} else {
		k := alHead(ks)
		vs := alGet(pm, k)
		if (alHas(eqm, k) ||
			alEq(vs, alSym("bad")) ||
			(vs == nil) ||
			(!(alTruthy(xaAirR3lpInEqP(vs, eqm, k))))) {
			return xaAirR3lpEqStep(alTail(ks), pm, eqm, chg)
		} else {
			return xaAirR3lpEqStep(alTail(ks), pm, alPut(eqm, k, true), true)
		}
	}
}

// Injective length-prefixed pair key `(base, idx)`: collision-free for all SSA identifier strings.
// local
func xaAirR3lpPairKey(a any, b any) any {
	return alCat(alStr(alLen(a)), ":", a, ":", b)
}

// Resolve the canonical vector base whose length is represented by `len-op`:
// `(l.load (type i64) base (i 3))` where `base` has `(kind *-vec)` -> `base`; or nil.
// local
func xaAirR3lpLenBase(lenOp any, defM any, vt any) any {
	if (!(alEq(xaAirVOpTag(lenOp), alSym("var")))) {
		return nil
	} else {
		ins := alGet(defM, xaAirVOpArg1(lenOp))
		if (ins == nil) {
			return nil
		} else {
			iop := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (alEqual(iop, "l.load") &&
				(xaListLen(as) == 3) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alTruthy(xaAirDpVecKindP(xaAirVValFacts(xaAirVOpArg1(nth(1, as)), vt))) &&
				alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(2, as)), 3)) {
				return xaAirVOpArg1(nth(1, as))
			} else {
				return nil
			}
		}
	}
}

// True when `base` has `(len-is L)` (`L > 0`) and constant `k` satisfies `0 <= k < L`.
// local
func xaAirR3lpConstInBaseP(base any, k int64, vt any) any {
	lf := xaAirR3lpLenFact(xaAirVValFacts(base, vt))
	return alAnd(
		pairp(lf),
		func() any {
			return alAnd(
				pairp(alTail(lf)),
				func() any {
					return alAnd(
						xaAirS3FixnumP(alHead(alTail(lf))),
						func() any {
							return ((k >= 0) && (k < alHead(alTail(lf))))
						},
					)
				},
			)
		},
	)
}

// True when `(base, idx-op)` is proven strictly in-bounds of `base`'s own element payload `[0, len(base))`!
// local
func xaAirR3lpIdxSafeP(base any, idxOp any, vt any, nnM any) any {
	tg := xaAirVOpTag(idxOp)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(idxOp)
		return alAnd(xaAirS3FixnumP(k), func() any { return xaAirR3lpConstInBaseP(base, k, vt) })
	} else if alEq(tg, alSym("var")) {
		v := xaAirVOpArg1(idxOp)
		rg := xaAirOptBwRangeFact(xaAirVValFacts(v, vt))
		lf := xaAirR3lpLenFact(xaAirVValFacts(base, vt))
		return alOr(
			alHas(nnM, xaAirR3lpPairKey(base, alCat("v:", v))),
			func() any {
				return alAnd(
					(!(rg == nil)),
					func() any {
						return alAnd(
							pairp(lf),
							func() any {
								return alAnd(
									pairp(alTail(lf)),
									func() any {
										return alAnd(
											xaAirS3FixnumP(alHead(rg)),
											func() any {
												return alAnd(
													xaAirS3FixnumP(alTail(rg)),
													func() any {
														return alAnd(
															xaAirS3FixnumP(alHead(alTail(lf))),
															func() any {
																return ((alHead(rg) >= 0) && (alTail(rg) < alHead(alTail(lf))))
															},
														)
													},
												)
											},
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
}

// local
func xaAirR3lpKindIsP(fs any, k any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		alEqual(alStr(alHead(alTail(alHead(fs)))), k)) {
		return true
	} else {
		return xaAirR3lpKindIsP(alTail(fs), k)
	}
}

// local
func xaAirR3lpElemSz(fs any, tyS any) int64 {
	if (alEqual(tyS, "i32") && alTruthy(xaAirR3lpKindIsP(fs, "i32-vec"))) {
		return 4
	} else if (alEqual(tyS, "i64") && alTruthy(xaAirR3lpKindIsP(fs, "i64-vec"))) {
		return 8
	} else if (alEqual(tyS, "f64") && alTruthy(xaAirR3lpKindIsP(fs, "f64-vec"))) {
		return 8
	} else if (alEqual(tyS, "i8") && alTruthy(xaAirR3lpKindIsP(fs, "u8-vec"))) {
		return 1
	} else if (alEqual(tyS, "val") && alTruthy(xaAirR3lpKindIsP(fs, "vec"))) {
		return 8
	} else {
		return -1
	}
}

// Optional inductive `l1` map (`var -> (len-is L)`) proven solely via entry facts + header-safe `lp-m` ret0 calls + phis.
// By strong induction on execution step `t`, verifying every store in `fn` lies strictly in `[11, 11+L*esz)` under `l1`
// proves zero headers are ever mutated, establishing `len(v) == L` for all `v in l1` at every step `t`!
// local
func xaAirR3lpHdrSafeOpP(op any, as any, vt any, nnM any, l1 any, m8 any) any {
	if (alTruthy(xaAirR3dsPureOpP(op)) ||
		alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc") ||
		alEqual(op, "l.bitcast") ||
		alEqual(op, "l.tag") ||
		alEqual(op, "l.sdiv") ||
		alEqual(op, "l.srem") ||
		alEqual(op, "l.udiv") ||
		alEqual(op, "l.urem") ||
		alEqual(op, "l.umulh") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.lshr") ||
		alEqual(op, "l.fneg") ||
		alEqual(op, "l.fabs") ||
		alEqual(op, "l.i2f") ||
		alEqual(op, "l.f2i") ||
		alEqual(op, "l.feq") ||
		alEqual(op, "l.flt") ||
		alEqual(op, "l.fle") ||
		alEqual(op, "l.fgt") ||
		alEqual(op, "l.fge") ||
		alEqual(op, "v.load") ||
		alEqual(op, "v.add") ||
		alEqual(op, "v.sub") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.div") ||
		alEqual(op, "v.sqrt") ||
		alEqual(op, "v.broadcast") ||
		alEqual(op, "v.pack") ||
		alEqual(op, "v.packh") ||
		alEqual(op, "v.extract")) {
		return true
	} else if (alEqual(op, "l.store") &&
		(xaListLen(as) >= 3) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
		base := xaAirVOpArg1(nth(1, as))
		fs := xaAirVValFacts(base, vt)
		esz := xaAirR3lpElemSz(fs, alStr(xaAirVOpArg1(nth(0, as))))
		d := xaAirVOpArg1(nth(2, as))
		return alAnd(
			(esz > 0),
			func() any {
				return alAnd(
					(d >= 11),
					func() any {
						return alAnd(
							(alWrap((d - 11)) == alWrap((alDiv(alWrap((d - 11)), esz) * esz))),
							func() any {
								return func() any {
									k := alDiv(alWrap((d - 11)), esz)
									return alOr(
										xaAirR3lpConstInBaseP(base, k, vt),
										func() any {
											return alOr(
												xaAirR6R3lpL1InBaseP(base, k, l1),
												func() any {
													return alOr(
														alHas(nnM, xaAirR3lpPairKey(base, alCat("i:", alStr(k)))),
														func() any {
															return func() any {
																ml := alGet(nnM, alCat("ml:", base))
																return ((!(ml == nil)) && (k < ml))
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
			},
		)
	} else if (alEqual(op, "l.storex") &&
		(xaListLen(as) >= 5) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
		alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as))))) {
		base := xaAirVOpArg1(nth(1, as))
		fs := xaAirVValFacts(base, vt)
		esz := xaAirR3lpElemSz(fs, alStr(xaAirVOpArg1(nth(0, as))))
		disp := xaAirVOpArg1(nth(4, as))
		return alAnd(
			(esz > 0),
			func() any {
				return alAnd(
					alEqual(xaAirVOpArg1(nth(3, as)), esz),
					func() any {
						return alAnd(
							(disp >= 11),
							func() any {
								return alAnd(
									(alWrap((disp - 11)) == alWrap((alDiv(alWrap((disp - 11)), esz) * esz))),
									func() any {
										return func() any {
											c := alDiv(alWrap((disp - 11)), esz)
											if (c == 0) {
												return xaAirR3lpIdxSafeP(base, nth(2, as), vt, nnM)
											} else {
												return xaAirR6R3lpStorexOffOk(base, nth(2, as), c, fs, nnM, l1, m8)
											}
										}()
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
}

// local
func xaAirR3lpInstsLenSafeP(iv []any, i int64, n int64, lpM any, vt any, nnM any, l1 any, m8 any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call") || alEqual(op, "call.u")) {
			if ((xaListLen(as) >= 2) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alHas(lpM, alStr(xaAirVOpArg1(alHead(as))))) {
				return xaAirR3lpInstsLenSafeP(iv, alWrap((i + 1)), n, lpM, vt, nnM, l1, m8)
			} else {
				return nil
			}
		} else if (alEqual(op, "call.rt") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alTruthy(xaBeX64NoreturnRtP(alStr(xaAirVOpArg1(alHead(as)))))) {
			return xaAirR3lpInstsLenSafeP(iv, alWrap((i + 1)), n, lpM, vt, nnM, l1, m8)
		} else if alTruthy(xaAirR3lpHdrSafeOpP(op, as, vt, nnM, l1, m8)) {
			return xaAirR3lpInstsLenSafeP(iv, alWrap((i + 1)), n, lpM, vt, nnM, l1, m8)
		} else {
			return nil
		}
	}
}

// Extract list of `(base . idx-key)` facts from `(l.ult idx len_base)`:
// local
func xaAirR3lpBrUltPair(cOp any, defM any, vt any) any {
	if (!(alEq(xaAirVOpTag(cOp), alSym("var")))) {
		return nil
	} else {
		ci := alGet(defM, xaAirVOpArg1(cOp))
		cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
		base := func() any { if (xaListLen(cas) == 2) { return xaAirR3lpLenBase(nth(1, cas), defM, vt) }; return nil }()
		if (base == nil) {
			return nil
		} else {
			a0 := nth(0, cas)
			if alEq(xaAirVOpTag(a0), alSym("var")) {
				return alCons(base, alCat("v:", xaAirVOpArg1(a0)))
			} else if (alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
				(xaAirVOpArg1(a0) >= 0)) {
				return alCons(base, alCat("i:", alStr(xaAirVOpArg1(a0))))
			} else {
				return nil
			}
		}
	}
}

// `xa-air-r3lp-nn-edge` and `xa-air-r3lp-nn-add-ps` live in `src/xa_air_opt_r5.aln` (keeps `r3.aln` <= 3,000 LOC).
// local
func xaAirR3lpHdrDfs(wl any, blks []any, nb int64, kids any, idom any, pc any, defM any, lpM any, vt any, l1 any, m8 any) any {
	if (wl == nil) {
		return true
	} else {
		e := alHead(wl)
		b := alHead(e)
		nn0 := alTail(e)
		blk := alVecRef(blks, b)
		nn1 := func() any {
			if (b > 0) {
				return xaAirR3lpNnAddPs(
					xaAirBlkParams(blk),
					0,
					blks,
					nb,
					alStr(xaAirBlkName(blk)),
					idom,
					pc,
					defM,
					vt,
					nn0,
					l1,
				)
			} else {
				return nn0
			}
		}()
		iv := xaAirBlkInsts(blk)
		if (!(alTruthy(xaAirR3lpInstsLenSafeP(iv, 0, alLen(iv), lpM, vt, nn1, l1, m8)))) {
			return nil
		} else {
			return xaAirR3lpHdrDfs(
				xaAirR3lpHdrPush(alGet(kids, b), b, blks, pc, defM, vt, nn1, l1, alTail(wl)),
				blks,
				nb,
				kids,
				idom,
				pc,
				defM,
				lpM,
				vt,
				l1,
				m8,
			)
		}
	}
}

// local
func xaAirR3lpHdrPush(ks any, p int64, blks []any, pc any, defM any, vt any, nnM any, l1 any, wl any) any {
	if (ks == nil) {
		return wl
	} else {
		k := alHead(ks)
		nn1 := xaAirR3lpNnEdge(p, k, blks, pc, defM, vt, nnM, l1)
		return xaAirR3lpHdrPush(alTail(ks), p, blks, pc, defM, vt, nnM, l1, alCons(alCons(k, nn1), wl))
	}
}

func xaAirR3lpFnHdrSafePEx(fn any, blks []any, nb int64, lpM any, l1 any) any {
	bi := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	pri := xaAirOptBlksPri(blks, bi)
	rpo := nth(1, pri)
	idom := nth(2, pri)
	if (!(xaListLen(rpo) == nb)) {
		return nil
	} else {
		pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
		kids := xaAirR3icBuildKids(1, nb, idom, map[any]any{})
		defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
		m8M := xaAirR6R3lpCollectM8(blks, nb, defM, vt)
		return xaAirR3lpHdrDfs(
			[]any{alCons(0, map[any]any{})},
			blks,
			nb,
			kids,
			idom,
			pc,
			defM,
			lpM,
			vt,
			l1,
			m8M,
		)
	}
}

// local
func xaAirR3lpFnHdrSafeP(fn any, blks []any, nb int64, lpM any) any {
	return xaAirR3lpFnHdrSafePEx(fn, blks, nb, lpM, nil)
}

// Seed `eqm` with `p0nm` + dsts of direct calls to `lp-m` functions whose arg 0 is in `eqm`, plus phis of `eqm`.
// local
func xaAirR3lpEqCalls(blks []any, b int64, nb int64, lpM any, eqm any, chg any) any {
	if (b >= nb) {
		return alCons(eqm, chg)
	} else {
		r := xaAirR3lpEqCis(
			xaAirBlkInsts(alVecRef(blks, b)),
			0,
			alLen(xaAirBlkInsts(alVecRef(blks, b))),
			lpM,
			eqm,
			chg,
		)
		return xaAirR3lpEqCalls(blks, alWrap((b + 1)), nb, lpM, alHead(r), alTail(r))
	}
}

// local
func xaAirR3lpEqCis(iv []any, i int64, n int64, lpM any, eqm any, chg any) any {
	if (i >= n) {
		return alCons(eqm, chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any {
			if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				(xaListLen(as) >= 2) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alHas(lpM, alStr(xaAirVOpArg1(alHead(as)))) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alHas(eqm, xaAirVOpArg1(nth(1, as)))) {
				return xaAirVParamName(alHead(ds))
			} else {
				return nil
			}
		}()
		if ((dnm == nil) || alHas(eqm, dnm)) {
			return xaAirR3lpEqCis(iv, alWrap((i + 1)), n, lpM, eqm, chg)
		} else {
			return xaAirR3lpEqCis(iv, alWrap((i + 1)), n, lpM, alPut(eqm, dnm, true), true)
		}
	}
}

// local
func xaAirR3lpEqFix(blks any, nb int64, lpM any, ks any, pm any, eqm any, rem int64) any {
	if (rem <= 0) {
		return eqm
	} else {
		r1 := xaAirR3lpEqCalls(blks, 0, nb, lpM, eqm, nil)
		r2 := xaAirR3lpEqStep(ks, pm, alHead(r1), alTail(r1))
		if alTruthy(alTail(r2)) {
			return xaAirR3lpEqFix(blks, nb, lpM, ks, pm, alHead(r2), alWrap((rem - 1)))
		} else {
			return alHead(r2)
		}
	}
}

// True when every `ret` returns a value in `eqm` and every `tailcall` targets `self-nm` or a callee in `lp-m` with arg 0 in `eqm`.
// local
func xaAirR3lpBlksRet0P(blocks []any, b int64, nb int64, selfNm any, lpM any, eqm any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if alEqual(top, "ret") {
			as := xaAirTermArgs(tm)
			if (pairp(as) &&
				(alTail(as) == nil) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alHas(eqm, xaAirVOpArg1(alHead(as)))) {
				return xaAirR3lpBlksRet0P(blocks, alWrap((b + 1)), nb, selfNm, lpM, eqm)
			} else {
				return nil
			}
		} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) {
			as := xaAirTermArgs(tm)
			if ((xaListLen(as) >= 2) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alTruthy(func() any {
					cnm := alStr(xaAirVOpArg1(alHead(as)))
					return (alEqual(cnm, selfNm) || alHas(lpM, cnm))
				}()) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alHas(eqm, xaAirVOpArg1(nth(1, as)))) {
				return xaAirR3lpBlksRet0P(blocks, alWrap((b + 1)), nb, selfNm, lpM, eqm)
			} else {
				return nil
			}
		} else if (alEqual(top, "tailcall.ind") || alEqual(top, "tailcall.rt")) {
			return nil
		} else {
			return xaAirR3lpBlksRet0P(blocks, alWrap((b + 1)), nb, selfNm, lpM, eqm)
		}
	}
}

// local
func xaAirR3lpCollectStep(fns any, ptwM any, badM any, lpM any, chg any) any {
	if (fns == nil) {
		return alCons(lpM, chg)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		ps0 := func() any { if (nb >= 1) { return xaAirBlkParams(alVecRef(blks, 0)) }; return nil }()
		p0nm := func() any { if pairp(ps0) { return xaAirVParamName(alHead(ps0)) }; return nil }()
		visOk := alAnd(
			(!(alHas(badM, nm))),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
					func() any {
						return alOr(
							alHas(ptwM, nm),
							func() any {
								return alOr(xaAirVHasAttrP(at, "mod-local"), func() any { return xaAirVHasAttrP(at, "closed-world") })
							},
						)
					},
				)
			},
		)
		ok0 := alAnd(
			visOk,
			func() any {
				return alAnd(
					(!(alHas(lpM, nm))),
					func() any {
						return alAnd(
							(xaListLen(xaAirFnRets(fn)) == 1),
							func() any {
								return alAnd((!(p0nm == nil)), func() any { return xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM) })
							},
						)
					},
				)
			},
		)
		pm := func() any { if alTruthy(ok0) { return xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{}) }; return nil }()
		eqm := func() any { if alTruthy(ok0) { return xaAirR3lpEqFix(blks, nb, lpM, mapKeys(pm), pm, alPut(map[any]any{}, p0nm, true), 8) }; return nil }()
		p0Eds := func() any { if alTruthy(ok0) { return xaAirUivInEdges(blks, 0, nb, alStr(xaAirBlkName(alVecRef(blks, 0))), 0, nil) }; return nil }()
		b0Ok := alOr((p0Eds == nil), func() any { return xaAirR3lpEdsInEqmP(p0Eds, eqm) })
		ok := alAnd(
			ok0,
			func() any {
				return alAnd(b0Ok, func() any { return xaAirR3lpBlksRet0P(blks, 0, nb, nm, lpM, eqm) })
			},
		)
		return xaAirR3lpCollectStep(
			alTail(fns),
			ptwM,
			badM,
			func() any { if alTruthy(ok) { return alPut(lpM, nm, true) }; return lpM }(),
			alOr(chg, func() any { return ok }),
		)
	}
}

// local
func xaAirR3lpCollect(fns any, ptwM any, badM any, lpM any, rem int64) any {
	if (rem <= 0) {
		return lpM
	} else {
		r := xaAirR3lpCollectStep(fns, ptwM, badM, lpM, nil)
		if alTruthy(alTail(r)) {
			return xaAirR3lpCollect(fns, ptwM, badM, alHead(r), alWrap((rem - 1)))
		} else {
			return alHead(r)
		}
	}
}

// local
func xaAirR3lpLenFact(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) && alEqual(alStr(alHead(alHead(fs))), "len-is")) {
		return alHead(fs)
	} else {
		return xaAirR3lpLenFact(alTail(fs))
	}
}

// local
func xaAirR3lpAddFacts(vs any, fs any) any {
	if (vs == nil) {
		return fs
	} else {
		v := alHead(vs)
		vfs := xaAirVParamFacts(v)
		lf := func() any { if alTruthy(xaAirDpVecKindP(vfs)) { return xaAirR3lpLenFact(vfs) }; return nil }()
		return xaAirR3lpAddFacts(
			alTail(vs),
			func() any { if (lf == nil) { return fs }; return alPut(fs, xaAirVParamName(v), lf) }(),
		)
	}
}

// local
func xaAirR3lpInitBlks(blks []any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blks, b)
		a1 := xaAirR3lpAddFacts(xaAirBlkParams(blk), acc)
		return xaAirR3lpInitBlks(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirR3lpInitIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), a1),
		)
	}
}

// local
func xaAirR3lpInitIs(iv []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		ifs := xaAirInstFacts(ins)
		lf := func() any { if alTruthy(xaAirDpVecKindP(ifs)) { return xaAirR3lpLenFact(ifs) }; return nil }()
		return xaAirR3lpInitIs(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(ds) && (alTail(ds) == nil) && (!(lf == nil))) { return alPut(acc, xaAirVParamName(alHead(ds)), lf) }; return acc }(),
		)
	}
}

// local
func xaAirR3lpEdgeLen(vs any, lmap any, pn any, cur any) any {
	if (vs == nil) {
		return cur
	} else if alEqual(alHead(vs), pn) {
		return xaAirR3lpEdgeLen(alTail(vs), lmap, pn, cur)
	} else {
		lf := alGet(lmap, alHead(vs))
		if (lf == nil) {
			return nil
		} else if (cur == nil) {
			return xaAirR3lpEdgeLen(alTail(vs), lmap, pn, lf)
		} else if alEqual(cur, lf) {
			return xaAirR3lpEdgeLen(alTail(vs), lmap, pn, cur)
		} else {
			return nil
		}
	}
}

// local
func xaAirR3lpPropCalls(blks []any, b int64, nb int64, lpM any, lmap any, chg any) any {
	if (b >= nb) {
		return alCons(lmap, chg)
	} else {
		r := xaAirR3lpPropCis(
			xaAirBlkInsts(alVecRef(blks, b)),
			0,
			alLen(xaAirBlkInsts(alVecRef(blks, b))),
			lpM,
			lmap,
			chg,
		)
		return xaAirR3lpPropCalls(blks, alWrap((b + 1)), nb, lpM, alHead(r), alTail(r))
	}
}

// local
func xaAirR3lpPropCis(iv []any, i int64, n int64, lpM any, lmap any, chg any) any {
	if (i >= n) {
		return alCons(lmap, chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any {
			if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				(xaListLen(as) >= 2) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alHas(lpM, alStr(xaAirVOpArg1(alHead(as)))) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				return xaAirVParamName(alHead(ds))
			} else {
				return nil
			}
		}()
		lf := func() any { if ((!(dnm == nil)) && (!(alHas(lmap, dnm)))) { return alGet(lmap, xaAirVOpArg1(nth(1, as))) }; return nil }()
		if (lf == nil) {
			return xaAirR3lpPropCis(iv, alWrap((i + 1)), n, lpM, lmap, chg)
		} else {
			return xaAirR3lpPropCis(iv, alWrap((i + 1)), n, lpM, alPut(lmap, dnm, lf), true)
		}
	}
}

// local
func xaAirR3lpPropPs(ks any, pm any, lmap any, chg any) any {
	if (ks == nil) {
		return alCons(lmap, chg)
	} else {
		k := alHead(ks)
		vs := alGet(pm, k)
		if (alHas(lmap, k) || alEq(vs, alSym("bad")) || (vs == nil)) {
			return xaAirR3lpPropPs(alTail(ks), pm, lmap, chg)
		} else {
			lf := xaAirR3lpEdgeLen(vs, lmap, k, nil)
			if (lf == nil) {
				return xaAirR3lpPropPs(alTail(ks), pm, lmap, chg)
			} else {
				return xaAirR3lpPropPs(alTail(ks), pm, alPut(lmap, k, lf), true)
			}
		}
	}
}

// Mark every parameter in `ps` as `'bad` in `pm` so intraprocedural CFG-edge propagation never stamps them.
// local
func xaAirR3lpMarkPsBad(ps any, pm any) any {
	if (ps == nil) {
		return pm
	} else {
		return xaAirR3lpMarkPsBad(alTail(ps), alPut(pm, xaAirVParamName(alHead(ps)), alSym("bad")))
	}
}

// Exclude block-0 entry parameters (which receive caller arguments) and `handler` parameters from phi fact inference.
// local
func xaAirR3lpMaskUnsafePm(blks []any, b int64, nb int64, pm any) any {
	if (b >= nb) {
		return pm
	} else {
		blk := alVecRef(blks, b)
		pm1 := func() any { if ((b == 0) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) { return xaAirR3lpMarkPsBad(xaAirBlkParams(blk), pm) }; return pm }()
		return xaAirR3lpMaskUnsafePm(blks, alWrap((b + 1)), nb, pm1)
	}
}

// Bounded fixpoint loop propagating `(len-is K)` / `(kind K)` across `lp-m` call sites and non-entry CFG phis.
// local
func xaAirR3lpFixLoop(blks any, nb int64, lpM any, pm any, ks any, lmap any, rem int64) any {
	if (rem <= 0) {
		return lmap
	} else {
		r1 := xaAirR3lpPropCalls(blks, 0, nb, lpM, lmap, nil)
		r2 := xaAirR3lpPropPs(ks, pm, alHead(r1), alTail(r1))
		if alTruthy(alTail(r2)) {
			return xaAirR3lpFixLoop(blks, nb, lpM, pm, ks, alHead(r2), alWrap((rem - 1)))
		} else {
			return alHead(r2)
		}
	}
}

// Run bounded intraprocedural fact fixpoint after masking entry and handler parameters in `pm`.
// local
func xaAirR3lpFix(blks any, nb int64, lpM any, pm any, ks any, lmap any, rem int64) any {
	return xaAirR3lpFixLoop(blks, nb, lpM, xaAirR3lpMaskUnsafePm(blks, 0, nb, pm), ks, lmap, rem)
}

// local
func xaAirR3lpRwPs(ps any, lmap any, acc any, chg any) any {
	if (ps == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		lf := alGet(lmap, pn)
		if ((lf == nil) || (!(xaAirR3lpLenFact(xaAirVParamFacts(p)) == nil))) {
			return xaAirR3lpRwPs(alTail(ps), lmap, alCons(p, acc), chg)
		} else {
			return xaAirR3lpRwPs(
				alTail(ps),
				lmap,
				alCons([]any{pn, xaAirVParamType(p), alCons(lf, xaAirVParamFacts(p))}, acc),
				true,
			)
		}
	}
}

// local
func xaAirR3lpRwIs(iv []any, i int64, n int64, lmap any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		isLl := (alEqual(op, "l.load") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 3) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 3))
		llf := func() any { if alTruthy(isLl) { return alGet(lmap, xaAirVOpArg1(nth(1, as))) }; return nil }()
		llk := func() any { if (pairp(llf) && pairp(alTail(llf)) && alTruthy(xaAirS3FixnumP(alHead(alTail(llf))))) { return alHead(alTail(llf)) }; return nil }()
		if (!(llk == nil)) {
			return xaAirR3lpRwIs(
				iv,
				alWrap((i + 1)),
				n,
				lmap,
				alCons(xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("imm-i"), llk}, []any{alSym("imm-i"), 0}},
					nil,
					xaAirInstSrc(ins),
					nil,
				), acc),
				true,
			)
		} else {
			dnm := func() any { if (pairp(ds) && (alTail(ds) == nil) && (xaAirR3lpLenFact(xaAirInstFacts(ins)) == nil)) { return xaAirVParamName(alHead(ds)) }; return nil }()
			lf := func() any { if (dnm == nil) { return nil }; return alGet(lmap, dnm) }()
			if (lf == nil) {
				return xaAirR3lpRwIs(iv, alWrap((i + 1)), n, lmap, alCons(ins, acc), chg)
			} else {
				return xaAirR3lpRwIs(
					iv,
					alWrap((i + 1)),
					n,
					lmap,
					alCons(xaAirMkInst(
						ds,
						xaAirInstOp(ins),
						as,
						alCons(lf, xaAirInstFacts(ins)),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					), acc),
					true,
				)
			}
		}
	}
}

// local
func xaAirR3lpRwFn(fn any, lpM any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		l0 := xaAirR3lpInitBlks(blks, 0, nb, map[any]any{})
		if ((alLen(l0) == 0) || (!(alTruthy(xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM))))) {
			return fn
		} else {
			pm := xaAirR3lpScanBlks(blks, 0, nb, xaAirFnBlkidx(fn), map[any]any{})
			l1 := xaAirR3lpFix(blks, nb, lpM, pm, mapKeys(pm), l0, 8)
			r := xaAirR3lpRwBlks(blks, 0, nb, l1, nil, nil)
			if alTruthy(alTail(r)) {
				return xaAirOptLFnPostRo(xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r))), nil)
			} else {
				return fn
			}
		}
	}
}

// local
func xaAirR3lpRwBlks(blks []any, b int64, nb int64, lmap any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		blk := alVecRef(blks, b)
		rp := func() any { if (b == 0) { return alCons(xaAirBlkParams(blk), nil) }; return xaAirR3lpRwPs(xaAirBlkParams(blk), lmap, nil, nil) }()
		ri := xaAirR3lpRwIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), lmap, nil, nil)
		c1 := alOr(alTail(rp), func() any { return alTail(ri) })
		nbk := func() any {
			if alTruthy(c1) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					func() any { if alTruthy(alTail(rp)) { return alHead(rp) }; return xaAirBlkParams(blk) }(),
					alHead(ri),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirR3lpRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			lmap,
			alCons(nbk, acc),
			alOr(chg, func() any { return c1 }),
		)
	}
}

// local
func xaAirR3lpMarkSyms(ops any, badM any) any {
	if (ops == nil) {
		return badM
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("imm-sym")) {
			return xaAirR3lpMarkSyms(alTail(ops), alPut(badM, alStr(xaAirVOpArg1(o)), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR3lpMarkSyms(xaAppendFast(nth(2, o), alTail(ops)), badM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR3lpMarkSyms(alCons(nth(2, o), alTail(ops)), badM)
		} else {
			return xaAirR3lpMarkSyms(alTail(ops), badM)
		}
	}
}

// local
func xaAirR3lpCallLenAdd(cnm any, as any, selfNm any, p0nm any, vt any, csM any) any {
	if ((as == nil) || (!(alEq(xaAirVOpTag(alHead(as)), alSym("var"))))) {
		return alPut(csM, cnm, alSym("bad"))
	} else {
		anm := xaAirVOpArg1(alHead(as))
		if (alEqual(cnm, selfNm) && alEqual(anm, p0nm)) {
			return csM
		} else {
			lf := xaAirR3lpLenFact(xaAirVValFacts(anm, vt))
			cur := alGet(csM, cnm)
			if (lf == nil) {
				return alPut(csM, cnm, alSym("bad"))
			} else if alEq(cur, alSym("bad")) {
				return csM
			} else if (cur == nil) {
				return alPut(csM, cnm, lf)
			} else if alEqual(cur, lf) {
				return csM
			} else {
				return alPut(csM, cnm, alSym("bad"))
			}
		}
	}
}

// local
func xaAirR3lpScanCIs(iv []any, i int64, n int64, selfNm any, p0nm any, vt any, csM any, badM any) any {
	if (i >= n) {
		return alCons(csM, badM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		isC := ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")))
		cs1 := func() any { if alTruthy(isC) { return xaAirR3lpCallLenAdd(alStr(xaAirVOpArg1(alHead(as))), alTail(as), selfNm, p0nm, vt, csM) }; return csM }()
		bm1 := xaAirR3lpMarkSyms(func() any { if alTruthy(isC) { return alTail(as) }; return as }(), badM)
		return xaAirR3lpScanCIs(iv, alWrap((i + 1)), n, selfNm, p0nm, vt, cs1, bm1)
	}
}

// local
func xaAirR3lpScanCBlks(blks []any, b int64, nb int64, selfNm any, p0nm any, vt any, csM any, badM any) any {
	if (b >= nb) {
		return alCons(csM, badM)
	} else {
		blk := alVecRef(blks, b)
		r := xaAirR3lpScanCIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), selfNm, p0nm, vt, csM, badM)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		isTc := ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
			pairp(tas) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym")))
		cs1 := func() any { if alTruthy(isTc) { return xaAirR3lpCallLenAdd(alStr(xaAirVOpArg1(alHead(tas))), alTail(tas), selfNm, p0nm, vt, alHead(r)) }; return alHead(r) }()
		bm1 := xaAirR3lpMarkSyms(
			func() any { if alTruthy(isTc) { return alTail(tas) }; return tas }(),
			alTail(r),
		)
		return xaAirR3lpScanCBlks(blks, alWrap((b + 1)), nb, selfNm, p0nm, vt, cs1, bm1)
	}
}

// local
func xaAirR3lpScanCFns(fns any, csM any, badM any) any {
	if (fns == nil) {
		return alCons(csM, badM)
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		ps0 := func() any { if (nb >= 1) { return xaAirBlkParams(alVecRef(blks, 0)) }; return nil }()
		p0nm := func() any { if pairp(ps0) { return xaAirVParamName(alHead(ps0)) }; return "" }()
		r := xaAirR3lpScanCBlks(blks, 0, nb, xaAirFnName(fn), p0nm, xaAirFnValtbl(fn), csM, badM)
		return xaAirR3lpScanCFns(alTail(fns), alHead(r), alTail(r))
	}
}

// Verify every internal back-edge targeting `b0` passes a value proven equivalent in length to `p0nm` (in `eqm`).
// local
func xaAirR3lpB0InOkP(fn any, blks []any, nb int64, bi any, b0nm any, p0nm any, lpM any) any {
	eds := xaAirUivInEdges(blks, 0, nb, b0nm, 0, nil)
	if (eds == nil) {
		return true
	} else if (!(alTruthy(xaAirR3lpFnHdrSafeP(fn, blks, nb, lpM)))) {
		return nil
	} else {
		pm := xaAirR3lpScanBlks(blks, 0, nb, bi, map[any]any{})
		eqm := xaAirR3lpEqFix(blks, nb, lpM, mapKeys(pm), pm, alPut(map[any]any{}, p0nm, true), 8)
		return xaAirR3lpEdsInEqmP(eds, eqm)
	}
}

// local
func xaAirR3lpEdsInEqmP(eds any, eqm any) any {
	if (eds == nil) {
		return true
	} else {
		o := alTail(alHead(eds))
		if (alEq(xaAirVOpTag(o), alSym("var")) && alHas(eqm, xaAirVOpArg1(o))) {
			return xaAirR3lpEdsInEqmP(alTail(eds), eqm)
		} else {
			return nil
		}
	}
}

// local
func xaAirR3lpAddP0Fns(fns any, ptwM any, csM any, badM any, lpM any, acc any, chg any) any {
	if (fns == nil) {
		return alCons(func() any { if alTruthy(chg) { return reverse(acc) }; return nil }(), chg)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		lf := alGet(csM, nm)
		ps0 := func() any { if (nb >= 1) { return xaAirBlkParams(alVecRef(blks, 0)) }; return nil }()
		ok := alAnd(
			(!(lf == nil)),
			func() any {
				return alAnd(
					(!(alEq(lf, alSym("bad")))),
					func() any {
						return alAnd(
							(!(alHas(badM, nm))),
							func() any {
								return alAnd(
									alOr(
										alHas(ptwM, nm),
										func() any {
											return alOr(xaAirVHasAttrP(at, "mod-local"), func() any { return xaAirVHasAttrP(at, "closed-world") })
										},
									),
									func() any {
										return alAnd(
											xaAirOptLoopEnabledP(fn),
											func() any {
												return alAnd(
													pairp(ps0),
													func() any {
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
																					xaAirDpVecKindP(xaAirVParamFacts(alHead(ps0))),
																					func() any {
																						return alAnd(
																							(xaAirR3lpLenFact(xaAirVParamFacts(alHead(ps0))) == nil),
																							func() any {
																								return xaAirR3lpB0InOkP(
																									fn,
																									blks,
																									nb,
																									xaAirFnBlkidx(fn),
																									alStr(xaAirBlkName(alVecRef(blks, 0))),
																									xaAirVParamName(alHead(ps0)),
																									lpM,
																								)
																							},
																						)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				)
			},
		)
		if (!alTruthy(ok)) {
			return xaAirR3lpAddP0Fns(alTail(fns), ptwM, csM, badM, lpM, alCons(fn, acc), chg)
		} else {
			b0 := alVecRef(blks, 0)
			p0 := alHead(ps0)
			np0 := []any{xaAirVParamName(p0), xaAirVParamType(p0), alCons(lf, xaAirVParamFacts(p0))}
			nps0 := alCons(np0, alTail(ps0))
			nb0 := xaAirMkBlk(0, xaAirBlkName(b0), nps0, xaAirBlkInsts(b0), xaAirBlkTerm(b0), xaAirBlkAttrs(b0))
			nblks := xaAirR2ApplyEdits(blks, 0, nb, alPut(map[any]any{}, 0, nb0), nil)
			fn1 := xaAirMkFn(
				nm,
				nps0,
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				nblks,
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				at,
			)
			nfn := xaAirOptLFnPostRo(xaAirOptRebuildFn(fn1, nblks), nil)
			return xaAirR3lpAddP0Fns(alTail(fns), ptwM, csM, badM, lpM, alCons(nfn, acc), true)
		}
	}
}

// local
func xaAirR3lpRounds(fns any, ptwM any, lpM any, dref any, rem int64) any {
	if (rem <= 0) {
		return fns
	} else {
		sc := xaAirR3lpScanCFns(fns, map[any]any{}, dref)
		r1 := xaAirR3lpAddP0Fns(fns, ptwM, alHead(sc), alTail(sc), lpM, nil, nil)
		f1 := func() any { if alTruthy(alTail(r1)) { return alHead(r1) }; return fns }()
		r2 := func() any { if (alLen(lpM) == 0) { return alCons(f1, nil) }; return xaAirR3lpMapFns(f1, lpM, nil, nil) }()
		if ((!alTruthy(alTail(r1))) && (!alTruthy(alTail(r2)))) {
			return f1
		} else {
			return xaAirR3lpRounds(
				func() any { if alTruthy(alTail(r2)) { return alHead(r2) }; return f1 }(),
				ptwM,
				lpM,
				dref,
				alWrap((rem - 1)),
			)
		}
	}
}

func xaAirOptR3PropLenRetFnsData(fns any, modData any) any {
	dref := func() any { if (modData == nil) { return map[any]any{} }; return xaAirIpa2ScanData(modData, map[any]any{}) }()
	ptwM := xaAirR3PtwTwinsMap(fns)
	bad0 := alTail(xaAirR3lpScanCFns(fns, map[any]any{}, dref))
	return xaAirR3lpRounds(fns, ptwM, xaAirR3lpCollect(fns, ptwM, bad0, map[any]any{}, 6), dref, 6)
}

func xaAirOptR3PropLenRetFns(fns any) any {
	return xaAirOptR3PropLenRetFnsData(fns, nil)
}

// local
func xaAirR3lpMapFns(fns any, lpM any, acc any, chg any) any {
	if (fns == nil) {
		return alCons(func() any { if alTruthy(chg) { return reverse(acc) }; return nil }(), chg)
	} else {
		f0 := alHead(fns)
		f1 := xaAirR3lpRwFn(f0, lpM)
		return xaAirR3lpMapFns(
			alTail(fns),
			lpM,
			alCons(f1, acc),
			alOr(chg, func() any { return (!(alEq(f1, f0))) }),
		)
	}
}

// R3-W5C: Intra-block & dominating redundant `l.storex` elimination: when `(l.storex (type i32) base idx 4 off v)`
// stores back the exact `i32` value already loaded from `(base, idx, 4, off)` with zero intervening aliasing writes,
// drop the no-op store (e.g. `Bounce` `x`-only bounce storing unchanged `yv` back to `b[idx+3]`).
// Uses injective length-prefixed keys `(len(base):base:len(idx):idx:off)` and stores `(list base idx off dnm)`.
// local
func xaAirR3dsKey(base any, idx any, off int64) any {
	return alCat(alStr(alLen(base)), ":", base, ":", alStr(alLen(idx)), ":", idx, ":", alStr(off))
}

// Retain ONLY entries with the EXACT same SSA `base` AND EXACT same SSA `idx` AND disjoint offset (`|e.off - off| >= 4`);
// ALL entries with any different SSA base, any different SSA index, or overlapping offset are conservatively dropped!
// local
func xaAirR3dsKillBase(lm any, base any, idx any, off int64, sameIdxP any) any {
	if (!alTruthy(sameIdxP)) {
		return map[any]any{}
	} else {
		return xaAirR3dsKillK(mapKeys(lm), lm, base, idx, off, map[any]any{})
	}
}

// local
func xaAirR3dsKillK(ks any, lm any, base any, idx any, off int64, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		e := alGet(lm, k)
		keep := (alEqual(nth(0, e), base) &&
			alEqual(nth(1, e), idx) &&
			((alWrap((nth(2, e) - off)) >= 4) || (alWrap((off - nth(2, e))) >= 4)))
		return xaAirR3dsKillK(
			alTail(ks),
			lm,
			base,
			idx,
			off,
			func() any { if alTruthy(keep) { return alPut(acc, k, e) }; return acc }(),
		)
	}
}

// local
func xaAirR3dsPureOpP(op any) any {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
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
		alEqual(op, "l.select") ||
		alEqual(op, "h.const"))
}

// local
func xaAirR3dsScanIs(iv []any, i int64, n int64, lm any, sxM any, trM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVParamName(alHead(ds)) }; return nil }()
		if (alEqual(op, "l.loadx") &&
			(!(dnm == nil)) &&
			(xaListLen(as) == 5) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as))))) {
			b := xaAirVOpArg1(nth(1, as))
			idx := xaAirVOpArg1(nth(2, as))
			off := xaAirVOpArg1(nth(4, as))
			k := xaAirR3dsKey(b, idx, off)
			return xaAirR3dsScanIs(
				iv,
				alWrap((i + 1)),
				n,
				alPut(lm, k, []any{b, idx, off, dnm}),
				sxM,
				trM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.sext") &&
			(!(dnm == nil)) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			return xaAirR3dsScanIs(
				iv,
				alWrap((i + 1)),
				n,
				lm,
				alPut(sxM, dnm, xaAirVOpArg1(nth(1, as))),
				trM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.trunc") &&
			(!(dnm == nil)) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			src := xaAirVOpArg1(nth(1, as))
			orig := alGet(sxM, src)
			return xaAirR3dsScanIs(
				iv,
				alWrap((i + 1)),
				n,
				lm,
				sxM,
				func() any { if (orig == nil) { return trM }; return alPut(trM, dnm, orig) }(),
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.storex") &&
			(xaListLen(as) == 6) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as)))) &&
			alEq(xaAirVOpTag(nth(5, as)), alSym("var"))) {
			b := xaAirVOpArg1(nth(1, as))
			idx := xaAirVOpArg1(nth(2, as))
			off := xaAirVOpArg1(nth(4, as))
			v := xaAirVOpArg1(nth(5, as))
			orig := func() any {
				t0 := alGet(trM, v)
				if (t0 == nil) {
					return v
				} else {
					return t0
				}
			}()
			e := alGet(lm, xaAirR3dsKey(b, idx, off))
			if ((!(e == nil)) && alEqual(nth(3, e), orig)) {
				return xaAirR3dsScanIs(iv, alWrap((i + 1)), n, lm, sxM, trM, acc, true)
			} else {
				return xaAirR3dsScanIs(
					iv,
					alWrap((i + 1)),
					n,
					xaAirR3dsKillBase(lm, b, idx, off, true),
					sxM,
					trM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if alTruthy(xaAirR3dsPureOpP(op)) {
			return xaAirR3dsScanIs(iv, alWrap((i + 1)), n, lm, sxM, trM, alCons(ins, acc), chg)
		} else {
			return xaAirR3dsScanIs(iv, alWrap((i + 1)), n, map[any]any{}, sxM, trM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR3dsDomChain(b int64, idom any, predCnt any, rem int64, acc any) any {
	p := alGet(idom, b)
	if ((rem <= 0) || (p == nil) || (p < 0) || (p == b)) {
		return acc
	} else {
		a1 := alCons(p, acc)
		if alEqual(alGet(predCnt, p), 1) {
			return xaAirR3dsDomChain(p, idom, predCnt, alWrap((rem - 1)), a1)
		} else {
			return a1
		}
	}
}

// local
func xaAirR3dsDomFold(ps any, blks []any, lm any, sxM any, trM any) any {
	if (ps == nil) {
		return []any{lm, sxM, trM}
	} else {
		piv := xaAirBlkInsts(alVecRef(blks, alHead(ps)))
		st := xaAirR3dsCollectBlk(piv, 0, alLen(piv), lm, sxM, trM)
		return xaAirR3dsDomFold(alTail(ps), blks, nth(0, st), nth(1, st), nth(2, st))
	}
}

// local
func xaAirR3dsDomIn(blks []any, b int64, idom any, predCnt any) any {
	return xaAirR3dsDomFold(
		xaAirR3dsDomChain(b, idom, predCnt, 4, nil),
		blks,
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
}

// local
func xaAirR3dsCollectBlk(iv []any, i int64, n int64, lm any, sxM any, trM any) any {
	if (i >= n) {
		return []any{lm, sxM, trM}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVParamName(alHead(ds)) }; return nil }()
		if (alEqual(op, "l.loadx") &&
			(!(dnm == nil)) &&
			(xaListLen(as) == 5) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as))))) {
			b := xaAirVOpArg1(nth(1, as))
			idx := xaAirVOpArg1(nth(2, as))
			off := xaAirVOpArg1(nth(4, as))
			k := xaAirR3dsKey(b, idx, off)
			return xaAirR3dsCollectBlk(iv, alWrap((i + 1)), n, alPut(lm, k, []any{b, idx, off, dnm}), sxM, trM)
		} else if (alEqual(op, "l.sext") &&
			(!(dnm == nil)) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			return xaAirR3dsCollectBlk(iv, alWrap((i + 1)), n, lm, alPut(sxM, dnm, xaAirVOpArg1(nth(1, as))), trM)
		} else if alTruthy(xaAirR3dsPureOpP(op)) {
			return xaAirR3dsCollectBlk(iv, alWrap((i + 1)), n, lm, sxM, trM)
		} else {
			return xaAirR3dsCollectBlk(iv, alWrap((i + 1)), n, map[any]any{}, sxM, trM)
		}
	}
}

// local
func xaAirR3dsBlks(blks []any, b int64, nb int64, idom any, predCnt any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		st := func() any { if ((b > 0) && alEqual(alGet(predCnt, b), 1)) { return xaAirR3dsDomIn(blks, b, idom, predCnt) }; return []any{map[any]any{}, map[any]any{}, map[any]any{}} }()
		r := xaAirR3dsScanIs(iv, 0, alLen(iv), nth(0, st), nth(1, st), nth(2, st), nil, nil)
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
		return xaAirR3dsBlks(
			blks,
			alWrap((b + 1)),
			nb,
			idom,
			predCnt,
			alCons(nbk, acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

func xaAirOptR3DeadStorexFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(nb < 2) ||
		(nb > 128) ||
		alTruthy(xaAirOptHasHandlerP(blks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
		idom := nth(2, xaAirOptBlksPri(blks, bi))
		r := xaAirR3dsBlks(blks, 0, nb, idom, pc, nil, nil)
		if alTruthy(alTail(r)) {
			return xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r)))
		} else {
			return fn
		}
	}
}

// R3-W5D: Dominator-tree exact `i32`-range closure (`[-2^31, 2^31-1]`): folds `l.ge x -2^31`, `l.le x 2^31-1`,
// `l.lt x -2^31`, `l.gt x 2^31-1` for sign-extended `i32`/`i16`/`i8`, zero-extended `i16`/`i8`/`b1`, `l.sar`,
// bitwise `l.and`/`l.or`/`l.xor` of `i32` operands, and `l.select` of `i32` operands (eliminates ~180 overflow checks in Richards!).
// local
func xaAirR3icOpOkP(op any, i32m any) any {
	t0 := xaAirVOpTag(op)
	if alEq(t0, alSym("var")) {
		return alHas(i32m, xaAirVOpArg1(op))
	} else if alEq(t0, alSym("imm-i")) {
		k := xaAirVOpArg1(op)
		return alAnd(xaAirS3FixnumP(k), func() any { return ((k >= -2147483648) && (k <= 2147483647)) })
	} else {
		return nil
	}
}

// local
func xaAirR3icDstOkP(op any, as any, vt any, i32m any) any {
	if (alEqual(op, "l.sext") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		st := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		return (alEqual(st, "i32") || alEqual(st, "i16") || alEqual(st, "i8"))
	} else if (alEqual(op, "l.zext") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		st := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		return (alEqual(st, "i16") || alEqual(st, "i8") || alEqual(st, "b1"))
	} else if (alEqual(op, "l.sar") &&
		(xaListLen(as) == 2) &&
		alTruthy(xaAirR3icOpOkP(nth(0, as), i32m)) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
		(xaAirVOpArg1(nth(1, as)) >= 0) &&
		(xaAirVOpArg1(nth(1, as)) <= 63)) {
		return true
	} else if ((alEqual(op, "l.or") || alEqual(op, "l.and") || alEqual(op, "l.xor")) && (xaListLen(as) == 2)) {
		return alAnd(xaAirR3icOpOkP(nth(0, as), i32m), func() any { return xaAirR3icOpOkP(nth(1, as), i32m) })
	} else if (alEqual(op, "l.select") && (xaListLen(as) == 3)) {
		return alAnd(xaAirR3icOpOkP(nth(1, as), i32m), func() any { return xaAirR3icOpOkP(nth(2, as), i32m) })
	} else {
		return nil
	}
}

// local
func xaAirR3icFoldCmp(op any, as any, i32m any) any {
	if ((xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
		alHas(i32m, xaAirVOpArg1(nth(0, as))) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		if (alEqual(op, "l.ge") && (k <= -2147483648)) {
			return 1
		} else if (alEqual(op, "l.le") && (k >= 2147483647)) {
			return 1
		} else if (alEqual(op, "l.lt") && (k <= -2147483648)) {
			return 0
		} else if (alEqual(op, "l.gt") && (k >= 2147483647)) {
			return 0
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// local
func xaAirR3icInsts(iv []any, i int64, n int64, i32m any, vt any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			chg,
			i32m,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVParamName(alHead(ds)) }; return nil }()
		i32m1 := func() any { if ((!(dnm == nil)) && alTruthy(xaAirR3icDstOkP(op, as, vt, i32m))) { return alPut(i32m, dnm, true) }; return i32m }()
		fv := func() any { if (pairp(ds) && (alTail(ds) == nil) && (xaAirInstFacts(ins) == nil)) { return xaAirR3icFoldCmp(op, as, i32m1) }; return -1 }()
		if (fv >= 0) {
			ni := xaAirMkInst(
				ds,
				"l.eq",
				[]any{
					[]any{alSym("imm-i"), 0},
					[]any{alSym("imm-i"), func() any { if (fv == 1) { return 0 }; return 1 }()},
				},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR3icInsts(iv, alWrap((i + 1)), n, i32m1, vt, alCons(ni, acc), true)
		} else {
			return xaAirR3icInsts(iv, alWrap((i + 1)), n, i32m1, vt, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR3icBuildKids(b int64, nb int64, idom any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		p := alGet(idom, b)
		return xaAirR3icBuildKids(
			alWrap((b + 1)),
			nb,
			idom,
			func() any { if ((!(p == nil)) && (!(p == b))) { return alPut(acc, p, alCons(b, alGet(acc, p))) }; return acc }(),
		)
	}
}

// local
func xaAirR3icPush(ks any, i32m any, wl any) any {
	if (ks == nil) {
		return wl
	} else {
		return xaAirR3icPush(alTail(ks), i32m, alCons(alCons(alHead(ks), i32m), wl))
	}
}

// local
func xaAirR3icDfs(wl any, blks []any, kids any, vt any, edits any, chg any) any {
	if (wl == nil) {
		return alCons(edits, chg)
	} else {
		e := alHead(wl)
		b := alHead(e)
		i32m0 := alTail(e)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR3icInsts(iv, 0, alLen(iv), i32m0, vt, nil, nil)
		chg1 := alOr(chg, func() any { return nth(1, r) })
		ed1 := func() any {
			if alTruthy(nth(1, r)) {
				return alPut(edits, b, xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return edits
			}
		}()
		return xaAirR3icDfs(xaAirR3icPush(alGet(kids, b), nth(2, r), alTail(wl)), blks, kids, vt, ed1, chg1)
	}
}

func xaAirOptR3FoldI32CmpFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 2)) {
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
			kids := xaAirR3icBuildKids(1, nb, idom, map[any]any{})
			r := xaAirR3icDfs([]any{alCons(0, map[any]any{})}, blks, kids, vt, map[any]any{}, nil)
			if (!alTruthy(alTail(r))) {
				return fn
			} else {
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blks, 0, nb, alHead(r), nil)))
			}
		}
	}
}

// R3-W5E: Predecessor-Store -> Merge-Block-Load Phi Forwarding (partial `jump` fallback, up to 4 rounds).
// When merge block `M` (`pred-cnt >= 2`, non-loop-header, non-handler, non-inst-tgt) starts with
// `(= (d i32) (l.load (type i32) base (i off)))`, every predecessor `P` ending in `(l.store (type i32) base_P (i off) v_P)`
// (zero intervening memory writes) passes `v_P` directly as a new `i32` block param on `M`; any remaining unconditional
// `jump` predecessor `Q` materializes the exact same `l.load` right before `(jump M ...)` (0 speculative loads!).
// local
func xaAirR3pfParamIdx(ps any, nm any, idx int64) any {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), nm) {
		return idx
	} else {
		return xaAirR3pfParamIdx(alTail(ps), nm, alWrap((idx + 1)))
	}
}

// local
func xaAirR3pfFindSt(iv []any, i int64, bnm any, off int64) any {
	if (i < 0) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), bnm) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), off)) {
			return nth(3, as)
		} else if alTruthy(xaAirR3dsPureOpP(op)) {
			return xaAirR3pfFindSt(iv, alWrap((i - 1)), bnm, off)
		} else {
			return nil
		}
	}
}

// local
func xaAirR3pfEdgeBase(as any, pidx int64, bnm any) any {
	if (pidx >= 0) {
		if ((pidx < xaListLen(as)) && alEq(xaAirVOpTag(nth(pidx, as)), alSym("var"))) {
			return xaAirVOpArg1(nth(pidx, as))
		} else {
			return nil
		}
	} else {
		return bnm
	}
}

// local
func xaAirR3pfEdgeVal(blk []any, as any, pidx int64, bnm any, off int64, vt any) any {
	eb := xaAirR3pfEdgeBase(as, pidx, bnm)
	v := func() any { if (eb == nil) { return nil }; return xaAirR3pfFindSt(blk, alWrap((alLen(blk) - 1)), eb, off) }()
	if ((!(v == nil)) &&
		((alEq(xaAirVOpTag(v), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(v))) &&
				(xaAirVOpArg1(v) >= -2147483648) &&
				(xaAirVOpArg1(v) <= 2147483647)) ||
			alEqual(alStr(xaAirVOpType(v, vt)), "i32"))) {
		return v
	} else {
		return nil
	}
}

// Returns `(cons hits misses)` or `nil` if any predecessor targeting `mnm` cannot safely supply the value.
// local
func xaAirR3pfCheckPreds(blks []any, b int64, nb int64, mbid int64, mnm any, pidx int64, bnm any, off int64, vt any, hits int64, miss int64) any {
	if (b >= nb) {
		if ((hits >= 2) && (hits >= miss)) {
			return alCons(hits, miss)
		} else {
			return nil
		}
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaAirR3pfCheckPreds(blks, alWrap((b + 1)), nb, mbid, mnm, pidx, bnm, off, vt, hits, miss)
		} else {
			r := xaAirR3pfCheckTargs(
				xaAirTermArgs(tm),
				alStr(xaAirTermOp(tm)),
				(b == mbid),
				mnm,
				xaAirBlkInsts(blk),
				pidx,
				bnm,
				off,
				vt,
				hits,
				miss,
			)
			if (r == nil) {
				return nil
			} else {
				return xaAirR3pfCheckPreds(
					blks,
					alWrap((b + 1)),
					nb,
					mbid,
					mnm,
					pidx,
					bnm,
					off,
					vt,
					alHead(r),
					alTail(r),
				)
			}
		}
	}
}

// local
func xaAirR3pfCheckTargs(tas any, top any, selfP any, mnm any, iv []any, pidx int64, bnm any, off int64, vt any, hits int64, miss int64) any {
	if (tas == nil) {
		return alCons(hits, miss)
	} else {
		o := alHead(tas)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), mnm)) {
			if alTruthy(selfP) {
				return nil
			} else {
				v := xaAirR3pfEdgeVal(iv, nth(2, o), pidx, bnm, off, vt)
				if (!(v == nil)) {
					return xaAirR3pfCheckTargs(
						alTail(tas),
						top,
						selfP,
						mnm,
						iv,
						pidx,
						bnm,
						off,
						vt,
						alWrap((hits + 1)),
						miss,
					)
				} else if (alEqual(top, "jump") && (!(xaAirR3pfEdgeBase(nth(2, o), pidx, bnm) == nil))) {
					return xaAirR3pfCheckTargs(
						alTail(tas),
						top,
						selfP,
						mnm,
						iv,
						pidx,
						bnm,
						off,
						vt,
						hits,
						alWrap((miss + 1)),
					)
				} else {
					return nil
				}
			}
		} else if (alEq(tg, alSym("sw-arm")) &&
			alTruthy(func() any {
				br := nth(2, o)
				return (alEq(xaAirVOpTag(br), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(br)), mnm))
			}())) {
			return nil
		} else {
			return xaAirR3pfCheckTargs(alTail(tas), top, selfP, mnm, iv, pidx, bnm, off, vt, hits, miss)
		}
	}
}

// local
func xaAirR3pfScan(blks []any, b int64, nb int64, pc any, it any, vt any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		mnm := alStr(xaAirBlkName(blk))
		ok0 := ((b > 0) &&
			(func() any {
				c := alGet(pc, b)
				if (c == nil) {
					return 0
				} else {
					return c
				}
			}() >= 2) &&
			(!(alHas(it, mnm))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
			(alLen(iv) >= 1))
		if (!alTruthy(ok0)) {
			return xaAirR3pfScan(blks, alWrap((b + 1)), nb, pc, it, vt)
		} else {
			ins0 := alVecRef(iv, 0)
			op := alStr(xaAirInstOp(ins0))
			as := xaAirInstArgs(ins0)
			ds := xaAirInstDsts(ins0)
			ok1 := alAnd(
				alEqual(op, "l.load"),
				func() any {
					return alAnd(
						pairp(ds),
						func() any {
							return alAnd(
								(alTail(ds) == nil),
								func() any {
									return alAnd(
										(xaListLen(as) == 3),
										func() any {
											return alAnd(
												(xaAirInstAttrs(ins0) == nil),
												func() any {
													return alAnd(
														(xaAirInstFacts(ins0) == nil),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")),
																func() any {
																	return alAnd(
																		alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32"),
																		func() any {
																			return alAnd(
																				alEq(xaAirVOpTag(nth(1, as)), alSym("var")),
																				func() any {
																					return alAnd(
																						alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")),
																						func() any {
																							return xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))
																						},
																					)
																				},
																			)
																		},
																	)
																},
															)
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
			if (!alTruthy(ok1)) {
				return xaAirR3pfScan(blks, alWrap((b + 1)), nb, pc, it, vt)
			} else {
				bnm := xaAirVOpArg1(nth(1, as))
				off := xaAirVOpArg1(nth(2, as))
				pidx := xaAirR3pfParamIdx(xaAirBlkParams(blk), bnm, 0)
				if (!(xaAirR3pfCheckPreds(blks, 0, nb, b, mnm, pidx, bnm, off, vt, 0, 0) == nil)) {
					return []any{b, mnm, pidx, bnm, off, alHead(ds), xaAirInstSrc(ins0)}
				} else {
					return xaAirR3pfScan(blks, alWrap((b + 1)), nb, pc, it, vt)
				}
			}
		}
	}
}

// local
func xaAirR3pfRwTargs(tas any, mnm any, iv []any, pidx int64, bnm any, off int64, vt any, lsrc any, b int64, acc any, chg any, extra any) any {
	if (tas == nil) {
		return []any{reverse(acc), chg, extra}
	} else {
		o := alHead(tas)
		if (alEq(xaAirVOpTag(o), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), mnm)) {
			v := xaAirR3pfEdgeVal(iv, nth(2, o), pidx, bnm, off, vt)
			if (!(v == nil)) {
				return xaAirR3pfRwTargs(
					alTail(tas),
					mnm,
					iv,
					pidx,
					bnm,
					off,
					vt,
					lsrc,
					b,
					alCons([]any{alSym("blk-ref"), xaAirVOpArg1(o), xaAppendFast(nth(2, o), []any{v})}, acc),
					true,
					extra,
				)
			} else {
				eb := xaAirR3pfEdgeBase(nth(2, o), pidx, bnm)
				ldn := xaAirR3ulPickVnm(alCat("_pf", alStr(b), "_"), vt, 1)
				ldi := xaAirMkInst(
					[]any{[]any{ldn, "i32"}},
					"l.load",
					[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), eb}, []any{alSym("imm-i"), off}},
					nil,
					lsrc,
					nil,
				)
				return xaAirR3pfRwTargs(
					alTail(tas),
					mnm,
					iv,
					pidx,
					bnm,
					off,
					vt,
					lsrc,
					b,
					alCons([]any{
						alSym("blk-ref"),
						xaAirVOpArg1(o),
						xaAppendFast(nth(2, o), []any{[]any{alSym("var"), ldn}}),
					}, acc),
					true,
					alCons(ldi, extra),
				)
			}
		} else {
			return xaAirR3pfRwTargs(alTail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, alCons(o, acc), chg, extra)
		}
	}
}

// local
func xaAirR3pfApplyBlks(blks []any, b int64, nb int64, mbid int64, mnm any, pidx int64, bnm any, off int64, ndst any, lsrc any, vt any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		rt := func() any { if (tm == nil) { return []any{nil, nil, nil} }; return xaAirR3pfRwTargs(xaAirTermArgs(tm), mnm, iv, pidx, bnm, off, vt, lsrc, b, nil, nil, nil) }()
		ntm := func() any { if alTruthy(nth(1, rt)) { return xaAirMkTerm(xaAirTermOp(tm), nth(0, rt), xaAirTermSrc(tm), xaAirTermAttrs(tm)) }; return tm }()
		niv := func() any { if (nth(2, rt) == nil) { return iv }; return xaAirOptLicmVecAppend(iv, 0, alLen(iv), reverse(nth(2, rt)), nil) }()
		nbk := func() any {
			if (b == mbid) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAppendFast(xaAirBlkParams(blk), []any{ndst}),
					xaAirR1VecSlice(iv, 1, alLen(iv), nil),
					ntm,
					xaAirBlkAttrs(blk),
				)
			} else if alTruthy(nth(1, rt)) {
				return xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk))
			} else {
				return blk
			}
		}()
		return xaAirR3pfApplyBlks(
			blks,
			alWrap((b + 1)),
			nb,
			mbid,
			mnm,
			pidx,
			bnm,
			off,
			ndst,
			lsrc,
			vt,
			alCons(nbk, acc),
		)
	}
}

// local
func xaAirR3pfRounds(fn any, rem int64) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	at := xaAirFnAttrs(fn)
	if ((rem <= 0) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 3) ||
		alTruthy(xaAirOptHasHandlerP(blks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		rpo := nth(1, xaAirOptBlksPri(blks, bi))
		if (!(xaListLen(rpo) == nb)) {
			return fn
		} else {
			pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			h := xaAirR3pfScan(blks, 0, nb, pc, it, vt)
			if (h == nil) {
				return fn
			} else {
				nblks := xaAirR3pfApplyBlks(
					blks,
					0,
					nb,
					nth(0, h),
					nth(1, h),
					nth(2, h),
					nth(3, h),
					nth(4, h),
					nth(5, h),
					nth(6, h),
					vt,
					nil,
				)
				fn1 := xaAirOptLFnCore(xaAirOptRebuildFn(fn, nblks))
				return xaAirR3pfRounds(fn1, alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR3PredStFwdFn(fn any) any {
	return xaAirR3pfRounds(fn, 12)
}

// R3-W6A: Dominated-`l.ult` Exact `sar 3` Distribution (`DeltaBlue` 98% of runtime!).
// When `s = (l.sar x (i 3))` is guarded by a dominating `(br (l.ult s len) T F)` (where `len` is a vector header length
// `< 2^56` or non-negative `imm-i < 2^56`) and `x` is provably divisible by 8 (`x & 7 == 0`), then on every block
// dominated by `T`, `0 <= x < 2^59`, so `(l.sar (l.add x (i 8*K)) (i 3))` (`|K| <= 128`) cannot overflow 64-bit signed
// and equals `(l.add s (i K))` bit-for-bit, immediately unlocking `bw-fn` and `r3-win-guard` across all struct fields!
// local
func xaAirR3ds3Mul8P(v any, defM any, vt any, fuel int64) any {
	if (fuel <= 0) {
		return nil
	} else {
		ins := alGet(defM, v)
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (alEqual(op, "l.val.bits") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				return xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(alHead(as)), vt), "fix")
			} else if (alEqual(op, "l.shl") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) >= 3)) {
				return true
			} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
				return alAnd(
					xaAirR3ds3OpMul8P(nth(0, as), defM, vt, alWrap((fuel - 1))),
					func() any {
						return xaAirR3ds3OpMul8P(nth(1, as), defM, vt, alWrap((fuel - 1)))
					},
				)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR3ds3OpMul8P(op any, defM any, vt any, fuel int64) any {
	t0 := xaAirVOpTag(op)
	if alEq(t0, alSym("var")) {
		return xaAirR3ds3Mul8P(xaAirVOpArg1(op), defM, vt, fuel)
	} else if alEq(t0, alSym("imm-i")) {
		return alAnd(xaAirS3FixnumP(xaAirVOpArg1(op)), func() any { return ((xaAirVOpArg1(op) & 7) == 0) })
	} else {
		return nil
	}
}

// local
func xaAirR3ds3LenOkP(op any, defM any, vt any) any {
	t0 := xaAirVOpTag(op)
	if alEq(t0, alSym("imm-i")) {
		return alAnd(
			xaAirS3FixnumP(xaAirVOpArg1(op)),
			func() any {
				return ((xaAirVOpArg1(op) >= 0) && (xaAirVOpArg1(op) < 72057594037927936))
			},
		)
	} else if alEq(t0, alSym("var")) {
		ins := alGet(defM, xaAirVOpArg1(op))
		if (ins == nil) {
			return nil
		} else {
			iop := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			return alAnd(
				alEqual(iop, "l.load"),
				func() any {
					return alAnd(
						(xaListLen(as) == 3),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")),
								func() any {
									return alAnd(
										alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64"),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(1, as)), alSym("var")),
												func() any {
													return alAnd(
														xaAirDpVecKindP(xaAirVValFacts(xaAirVOpArg1(nth(1, as)), vt)),
														func() any {
															return (alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(2, as)), 3))
														},
													)
												},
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
	} else {
		return nil
	}
}

// True when `wbid` is a single-pred wrap-check block `(br (l.ult (l.add s len) len) k _)` proving `-len <= s < 0` on `wbid -> k`.
// local
func xaAirR3ds3WrapOkP(wbid int64, knm any, s any, lenOp any, blks []any, defM any, pc any) any {
	if (!(alEqual(alGet(pc, wbid), 1))) {
		return nil
	} else {
		wblk := alVecRef(blks, wbid)
		tm := xaAirBlkTerm(wblk)
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
			return nil
		} else {
			tas := xaAirTermArgs(tm)
			isT := ((xaListLen(tas) >= 3) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				alEqual(alStr(xaAirVOpArg1(nth(1, tas))), knm) &&
				((!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) ||
					(!(alEqual(alStr(xaAirVOpArg1(nth(2, tas))), knm)))))
			ci := func() any { if (alTruthy(isT) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
			cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
			ai := func() any {
				if ((xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEqual(nth(1, cas), lenOp)) {
					return alGet(defM, xaAirVOpArg1(nth(0, cas)))
				} else {
					return nil
				}
			}()
			aas := func() any { if ((!(ai == nil)) && alEqual(alStr(xaAirInstOp(ai)), "l.add")) { return xaAirInstArgs(ai) }; return nil }()
			return ((xaListLen(aas) == 2) &&
				((alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, aas)), s) &&
						alEqual(nth(1, aas), lenOp)) ||
					(alEq(xaAirVOpTag(nth(1, aas)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(1, aas)), s) &&
						alEqual(nth(0, aas), lenOp))))
		}
	}
}

// local
func xaAirR3ds3EdgeAdd(p int64, k int64, blks []any, bi any, pc any, defM any, vt any, x2s any) any {
	pblk := alVecRef(blks, p)
	tm := xaAirBlkTerm(pblk)
	knm := alStr(xaAirBlkName(alVecRef(blks, k)))
	kpc := alGet(pc, k)
	if ((tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(!(alEqual(kpc, 1) || alEqual(kpc, 2)))) {
		return x2s
	} else {
		tas := xaAirTermArgs(tm)
		isT := ((xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEqual(alStr(xaAirVOpArg1(nth(1, tas))), knm) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(!(alEqual(alStr(xaAirVOpArg1(nth(2, tas))), knm))))
		ci := func() any { if (alTruthy(isT) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
		cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
		s := func() any {
			if ((xaListLen(cas) == 2) &&
				alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
				alTruthy(xaAirR3ds3LenOkP(nth(1, cas), defM, vt))) {
				return xaAirVOpArg1(nth(0, cas))
			} else {
				return nil
			}
		}()
		fbid := func() any { if ((!(s == nil)) && alEqual(kpc, 2)) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		edgeOk := alAnd(
			(!(s == nil)),
			func() any {
				return alOr(
					alEqual(kpc, 1),
					func() any {
						return alAnd(
							(!(fbid == nil)),
							func() any {
								return xaAirR3ds3WrapOkP(fbid, knm, s, nth(1, cas), blks, defM, pc)
							},
						)
					},
				)
			},
		)
		si := func() any { if alTruthy(edgeOk) { return alGet(defM, s) }; return nil }()
		sas := func() any { if ((!(si == nil)) && alEqual(alStr(xaAirInstOp(si)), "l.sar")) { return xaAirInstArgs(si) }; return nil }()
		x := func() any {
			if ((xaListLen(sas) == 2) &&
				alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, sas)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, sas)), 3) &&
				alTruthy(xaAirR3ds3Mul8P(xaAirVOpArg1(nth(0, sas)), defM, vt, 5))) {
				return xaAirVOpArg1(nth(0, sas))
			} else {
				return nil
			}
		}()
		if (x == nil) {
			return x2s
		} else {
			return alPut(x2s, x, s)
		}
	}
}

// local
func xaAirR3ds3RwIs(iv []any, i int64, n int64, x2s any, defM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(), chg)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		ai := func() any {
			if (alEqual(op, "l.sar") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				(xaAirInstFacts(ins) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
				return alGet(defM, xaAirVOpArg1(nth(0, as)))
			} else {
				return nil
			}
		}()
		aas := func() any {
			if ((!(ai == nil)) &&
				alEqual(alStr(xaAirInstOp(ai)), "l.add") &&
				(xaListLen(xaAirInstArgs(ai)) == 2)) {
				return xaAirInstArgs(ai)
			} else {
				return nil
			}
		}()
		hit := func() any {
			if (aas == nil) {
				return nil
			} else if (alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
				alHas(x2s, xaAirVOpArg1(nth(0, aas))) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas)))) &&
				((xaAirVOpArg1(nth(1, aas)) & 7) == 0) &&
				(xaAirVOpArg1(nth(1, aas)) >= -1024) &&
				(xaAirVOpArg1(nth(1, aas)) <= 1024)) {
				return alCons(alGet(x2s, xaAirVOpArg1(nth(0, aas))), alDiv(xaAirVOpArg1(nth(1, aas)), 8))
			} else if (alEq(xaAirVOpTag(nth(1, aas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(0, aas)), alSym("imm-i")) &&
				alHas(x2s, xaAirVOpArg1(nth(1, aas))) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, aas)))) &&
				((xaAirVOpArg1(nth(0, aas)) & 7) == 0) &&
				(xaAirVOpArg1(nth(0, aas)) >= -1024) &&
				(xaAirVOpArg1(nth(0, aas)) <= 1024)) {
				return alCons(alGet(x2s, xaAirVOpArg1(nth(1, aas))), alDiv(xaAirVOpArg1(nth(0, aas)), 8))
			} else {
				return nil
			}
		}()
		if (hit == nil) {
			return xaAirR3ds3RwIs(iv, alWrap((i + 1)), n, x2s, defM, alCons(ins, acc), chg)
		} else {
			return xaAirR3ds3RwIs(
				iv,
				alWrap((i + 1)),
				n,
				x2s,
				defM,
				alCons(xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("var"), alHead(hit)}, []any{alSym("imm-i"), alTail(hit)}},
					nil,
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				), acc),
				true,
			)
		}
	}
}

// local
func xaAirR3ds3Push(ks any, p int64, blks []any, bi any, pc any, defM any, vt any, x2s any, wl any) any {
	if (ks == nil) {
		return wl
	} else {
		k := alHead(ks)
		m1 := xaAirR3ds3EdgeAdd(p, k, blks, bi, pc, defM, vt, x2s)
		return xaAirR3ds3Push(alTail(ks), p, blks, bi, pc, defM, vt, x2s, alCons(alCons(k, m1), wl))
	}
}

// local
func xaAirR3ds3Dfs(wl any, blks []any, kids any, bi any, pc any, defM any, vt any, edits any, chg any) any {
	if (wl == nil) {
		return alCons(edits, chg)
	} else {
		e := alHead(wl)
		b := alHead(e)
		x2s := alTail(e)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := func() any { if (alLen(x2s) == 0) { return alCons(iv, nil) }; return xaAirR3ds3RwIs(iv, 0, alLen(iv), x2s, defM, nil, nil) }()
		ed1 := func() any {
			if alTruthy(alTail(r)) {
				return alPut(edits, b, xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return edits
			}
		}()
		return xaAirR3ds3Dfs(
			xaAirR3ds3Push(alGet(kids, b), b, blks, bi, pc, defM, vt, x2s, alTail(wl)),
			blks,
			kids,
			bi,
			pc,
			defM,
			vt,
			ed1,
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// local
func xaAirR3ds3NoCallsIs(iv []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.ind")) {
			return nil
		} else {
			return xaAirR3ds3NoCallsIs(iv, alWrap((i + 1)), n)
		}
	}
}

// local
func xaAirR3ds3NoCallsBlks(blks []any, b int64, nb int64) any {
	if (b >= nb) {
		return true
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		if alTruthy(xaAirR3ds3NoCallsIs(iv, 0, alLen(iv))) {
			return xaAirR3ds3NoCallsBlks(blks, alWrap((b + 1)), nb)
		} else {
			return nil
		}
	}
}

func xaAirOptR3DomSar3Fn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 3) ||
		(!(alTruthy(xaAirR3ds3NoCallsBlks(blks, 0, nb))))) {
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
			pc := xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{})
			kids := xaAirR3icBuildKids(1, nb, idom, map[any]any{})
			defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
			r := xaAirR3ds3Dfs([]any{alCons(0, map[any]any{})}, blks, kids, bi, pc, defM, vt, map[any]any{}, nil)
			if (!alTruthy(alTail(r))) {
				return fn
			} else {
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blks, 0, nb, alHead(r), nil)))
			}
		}
	}
}

// local
func xaAirR3wcLimKey(lim any, lenM any) any {
	if (alEq(xaAirVOpTag(lim), alSym("var")) && alHas(lenM, xaAirVOpArg1(lim))) {
		return alCat("v:", xaAirVOpArg1(lim))
	} else if (alEq(xaAirVOpTag(lim), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(lim))) &&
		(xaAirVOpArg1(lim) > 0) &&
		(xaAirVOpArg1(lim) < 72057594037927936)) {
		return alCat("i:", alStr(xaAirVOpArg1(lim)))
	} else {
		return nil
	}
}

// Match wrap-diamond starting at block `b`: returns `(list key jid jnm p0 wid)` or nil.
// local
func xaAirR3wcMatch(b int64, blocks any, blkidx any, predCnt any, defM any, lenM any, instTgts any) any {
	blk := alVecRef(blocks, b)
	tm := xaAirBlkTerm(blk)
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br"))) || (!(xaAirTermAttrs(tm) == nil))) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		if ((xaListLen(tas) < 3) ||
			(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) ||
			(!(nth(2, nth(2, tas)) == nil))) {
			return nil
		} else {
			ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.ult")) { return xaAirInstArgs(ci) }; return nil }()
			jnm := alStr(xaAirVOpArg1(nth(1, tas)))
			wnm := alStr(xaAirVOpArg1(nth(2, tas)))
			jid := alGet(blkidx, jnm)
			wid := alGet(blkidx, wnm)
			jas := nth(2, nth(1, tas))
			if ((jid == nil) ||
				(wid == nil) ||
				(jid == b) ||
				(wid == b) ||
				(jid == wid) ||
				(!(xaListLen(cas) == 2)) ||
				(!(alEq(xaAirVOpTag(nth(0, cas)), alSym("var")))) ||
				(!pairp(jas)) ||
				pairp(alTail(jas)) ||
				(!(alEqual(alHead(jas), nth(0, cas)))) ||
				(!(alEqual(alGet(predCnt, wid), 1))) ||
				alHas(instTgts, wnm) ||
				alHas(instTgts, jnm)) {
				return nil
			} else {
				idx := xaAirVOpArg1(nth(0, cas))
				lim := nth(1, cas)
				lk := xaAirR3wcLimKey(lim, lenM)
				wblk := alVecRef(blocks, wid)
				wis := xaAirBlkInsts(wblk)
				wtm := xaAirBlkTerm(wblk)
				jblk := alVecRef(blocks, jid)
				jps := xaAirBlkParams(jblk)
				jat := xaAirBlkAttrs(jblk)
				wat := xaAirBlkAttrs(wblk)
				if ((lk == nil) ||
					(jid == 0) ||
					alTruthy(xaAirVHasAttrP(wat, "handler")) ||
					alTruthy(xaAirVHasAttrP(wat, "loop-header")) ||
					alTruthy(xaAirVHasAttrP(jat, "handler")) ||
					alTruthy(xaAirVHasAttrP(jat, "loop-header")) ||
					(!(xaAirBlkParams(wblk) == nil)) ||
					(!(alLen(wis) == 2)) ||
					(wtm == nil) ||
					(!(alEqual(alStr(xaAirTermOp(wtm)), "br"))) ||
					(!(xaAirTermAttrs(wtm) == nil)) ||
					(!pairp(jps)) ||
					pairp(alTail(jps)) ||
					(!(alEqual(alStr(xaAirVParamType(alHead(jps))), "i64")))) {
					return nil
				} else {
					wi0 := alVecRef(wis, 0)
					wi1 := alVecRef(wis, 1)
					wa0 := xaAirInstArgs(wi0)
					wa1 := xaAirInstArgs(wi1)
					wd0 := xaAirInstDsts(wi0)
					wd1 := xaAirInstDsts(wi1)
					wtas := xaAirTermArgs(wtm)
					wOk := alAnd(
						alEqual(alStr(xaAirInstOp(wi0)), "l.add"),
						func() any {
							return alAnd(
								pairp(wd0),
								func() any {
									return alAnd(
										(alTail(wd0) == nil),
										func() any {
											return alAnd(
												(xaListLen(wa0) == 2),
												func() any {
													return alAnd(
														((alEqual(nth(0, wa0), nth(0, cas)) && alEqual(nth(1, wa0), lim)) ||
															(alEqual(nth(1, wa0), nth(0, cas)) && alEqual(nth(0, wa0), lim))),
														func() any {
															return alAnd(
																alEqual(alStr(xaAirInstOp(wi1)), "l.ult"),
																func() any {
																	return alAnd(
																		pairp(wd1),
																		func() any {
																			return alAnd(
																				(alTail(wd1) == nil),
																				func() any {
																					return alAnd(
																						(xaListLen(wa1) == 2),
																						func() any {
																							return alAnd(
																								alEq(xaAirVOpTag(nth(0, wa1)), alSym("var")),
																								func() any {
																									return alAnd(
																										alEqual(xaAirVOpArg1(nth(0, wa1)), xaAirVDstName(alHead(wd0))),
																										func() any {
																											return alAnd(
																												alEqual(nth(1, wa1), lim),
																												func() any {
																													return alAnd(
																														(xaListLen(wtas) >= 3),
																														func() any {
																															return alAnd(
																																alEq(xaAirVOpTag(nth(0, wtas)), alSym("var")),
																																func() any {
																																	return alAnd(
																																		alEqual(xaAirVOpArg1(nth(0, wtas)), xaAirVDstName(alHead(wd1))),
																																		func() any {
																																			return alAnd(
																																				alEq(xaAirVOpTag(nth(1, wtas)), alSym("blk-ref")),
																																				func() any {
																																					return alAnd(
																																						alEqual(alStr(xaAirVOpArg1(nth(1, wtas))), jnm),
																																						func() any {
																																							return alAnd(
																																								pairp(nth(2, nth(1, wtas))),
																																								func() any {
																																									return alAnd(
																																										(alTail(nth(2, nth(1, wtas))) == nil),
																																										func() any {
																																											return alAnd(
																																												alEq(xaAirVOpTag(alHead(nth(2, nth(1, wtas)))), alSym("var")),
																																												func() any {
																																													return alAnd(
																																														alEqual(xaAirVOpArg1(alHead(nth(2, nth(1, wtas)))), xaAirVDstName(alHead(wd0))),
																																														func() any {
																																															return alAnd(
																																																alEq(xaAirVOpTag(nth(2, wtas)), alSym("blk-ref")),
																																																func() any {
																																																	return func() any {
																																																		tbid := alGet(blkidx, alStr(xaAirVOpArg1(nth(2, wtas))))
																																																		return alAnd((!(tbid == nil)), func() any { return xaAirR2rlColdTrapP(alVecRef(blocks, tbid)) })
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
																												},
																											)
																										},
																									)
																								},
																							)
																						},
																					)
																				},
																			)
																		},
																	)
																},
															)
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
					if alTruthy(wOk) {
						return []any{xaAirR3lpPairKey(idx, lk), jid, jnm, xaAirVParamName(alHead(jps)), wid}
					} else {
						return nil
					}
				}
			}
		}
	}
}

// RPO dominator walk recording `key -> p0` at `J` and rewriting any dominated duplicate wrap diamond `B2` to `(jump (J2 p0))`!
// local
func xaAirR3wcWalk(rpo any, blocks any, blkidx any, idom any, predCnt any, defM any, lenM any, instTgts any, jInM any, exM any, edits any, chg any) any {
	if (rpo == nil) {
		return alCons(edits, chg)
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		isH := alOr(
			xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"),
			func() any {
				return alHas(instTgts, alStr(xaAirBlkName(blk)))
			},
		)
		pid := func() any { if ((b == 0) || alTruthy(isH)) { return nil }; return alGet(idom, b) }()
		wm0 := func() any {
			if (pid == nil) {
				return map[any]any{}
			} else {
				s := alGet(exM, pid)
				if (s == nil) {
					return map[any]any{}
				} else {
					return s
				}
			}
		}()
		jadd := alGet(jInM, b)
		wm := func() any { if (jadd == nil) { return wm0 }; return alPut(wm0, alHead(jadd), alTail(jadd)) }()
		m := func() any { if alTruthy(isH) { return nil }; return xaAirR3wcMatch(b, blocks, blkidx, predCnt, defM, lenM, instTgts) }()
		if (m == nil) {
			return xaAirR3wcWalk(
				alTail(rpo),
				blocks,
				blkidx,
				idom,
				predCnt,
				defM,
				lenM,
				instTgts,
				jInM,
				alPut(exM, b, wm),
				edits,
				chg,
			)
		} else if alHas(wm, nth(0, m)) {
			p0 := alGet(wm, nth(0, m))
			jnm := nth(2, m)
			tm := xaAirBlkTerm(blk)
			nbk := xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), jnm, []any{[]any{alSym("var"), p0}}}},
					xaAirTermSrc(tm),
					nil,
				),
				xaAirBlkAttrs(blk),
			)
			return xaAirR3wcWalk(
				alTail(rpo),
				blocks,
				blkidx,
				idom,
				predCnt,
				defM,
				lenM,
				instTgts,
				jInM,
				alPut(exM, b, wm),
				alPut(edits, b, nbk),
				true,
			)
		} else {
			j1 := func() any { if alEqual(alGet(predCnt, nth(1, m)), 2) { return alPut(jInM, nth(1, m), alCons(nth(0, m), nth(3, m))) }; return jInM }()
			return xaAirR3wcWalk(
				alTail(rpo),
				blocks,
				blkidx,
				idom,
				predCnt,
				defM,
				lenM,
				instTgts,
				j1,
				alPut(exM, b, wm),
				edits,
				chg,
			)
		}
	}
}

func xaAirOptR3WrapCseFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 5) {
			return fn
		} else {
			bi := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			pri := xaAirOptBlksPri(blocks, bi)
			if (!(xaListLen(nth(1, pri)) == nb)) {
				return fn
			} else {
				lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
				defM := nth(
					0,
					xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
				)
				pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
				it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
				wr := xaAirR3wcWalk(
					nth(1, pri),
					blocks,
					bi,
					nth(2, pri),
					pc,
					defM,
					lenM,
					it,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nil,
				)
				if (!alTruthy(alTail(wr))) {
					return fn
				} else {
					return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blocks, 0, nb, alHead(wr), nil)))
				}
			}
		}
	}
}

// SLP load-pairing helpers (relocated from `xa_air_lower_h2l` to keep it < 3000 LOC).
func xaAirR2vF64LimScan(fs any, ln int64, hasK any) int64 {
	if (fs == nil) {
		if (alTruthy(hasK) && (ln > 0)) {
			return alWrap((11 + alWrap((8 * ln))))
		} else {
			return -1
		}
	} else {
		f := alHead(fs)
		if (pairp(f) &&
			alEqual(alStr(alHead(f)), "len-is") &&
			pairp(alTail(f)) &&
			numberp(alHead(alTail(f))) &&
			alTruthy(xaAirS3FixnumP(alHead(alTail(f))))) {
			return xaAirR2vF64LimScan(alTail(fs), alHead(alTail(f)), hasK)
		} else if (pairp(f) &&
			alEqual(alStr(alHead(f)), "kind") &&
			pairp(alTail(f)) &&
			alEqual(alStr(alHead(alTail(f))), "f64-vec")) {
			return xaAirR2vF64LimScan(alTail(fs), ln, true)
		} else {
			return xaAirR2vF64LimScan(alTail(fs), ln, hasK)
		}
	}
}

// local
func xaAirR2vNoStoreP(insts []any, i int64, end int64, base any, blim int64) any {
	if (i >= end) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ok := alOr(
			xaAirR2vRoPureP(op),
			func() any {
				return alAnd(
					(blim > 0),
					func() any {
						return alAnd(
							alEqual(op, "l.load"),
							func() any {
								return alAnd(
									(xaListLen(as) == 3),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")),
											func() any {
												return alAnd(
													alEqual(alStr(xaAirVOpArg1(nth(0, as))), "f64"),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(nth(1, as)), alSym("var")),
															func() any {
																return alAnd(
																	alEqual(xaAirVOpArg1(nth(1, as)), base),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")),
																			func() any {
																				return alAnd(
																					xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))),
																					func() any {
																						return ((xaAirVOpArg1(nth(2, as)) >= 11) && (alWrap((xaAirVOpArg1(nth(2, as)) + 8)) <= blim))
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											},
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
			return xaAirR2vNoStoreP(insts, alWrap((i + 1)), end, base, blim)
		} else {
			return nil
		}
	}
}

func xaAirR2vBuildLdMaps(ks any, wantLd any, posM any, insts any, vt any, p0M any, p1M any) any {
	if (ks == nil) {
		return alCons(p0M, p1M)
	} else {
		pr := alGet(wantLd, alHead(ks))
		p0 := alHead(pr)
		p1 := alTail(pr)
		i0 := alGet(posM, p0)
		i1 := alGet(posM, p1)
		a0 := func() any { if (i0 == nil) { return nil }; return xaAirInstArgs(alVecRef(insts, i0)) }()
		base := func() any { if (a0 == nil) { return "" }; return xaAirVOpArg1(nth(1, a0)) }()
		d0 := func() any { if (a0 == nil) { return -1 }; return xaAirVOpArg1(nth(2, a0)) }()
		blim0 := func() any { if (a0 == nil) { return -1 }; return xaAirR2vF64LimScan(xaAirVValFacts(base, vt), -1, nil) }()
		blim := func() any { if ((blim0 > 0) && (d0 >= 11) && (alWrap((d0 + 16)) <= blim0)) { return blim0 }; return -1 }()
		ok := alAnd(
			(!(i0 == nil)),
			func() any {
				return alAnd(
					(!(i1 == nil)),
					func() any {
						return alAnd(
							(i0 < i1),
							func() any {
								return alAnd(
									(!(alHas(p0M, p0))),
									func() any {
										return alAnd(
											(!(alHas(p1M, p0))),
											func() any {
												return alAnd(
													(!(alHas(p0M, p1))),
													func() any {
														return alAnd(
															(!(alHas(p1M, p1))),
															func() any {
																return xaAirR2vNoStoreP(insts, alWrap((i0 + 1)), i1, base, blim)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirR2vBuildLdMaps(
			alTail(ks),
			wantLd,
			posM,
			insts,
			vt,
			func() any { if alTruthy(ok) { return alPut(p0M, p0, p1) }; return p0M }(),
			func() any { if alTruthy(ok) { return alPut(p1M, p1, true) }; return p1M }(),
		)
	}
}

// local
func xaAirR3i32OpOkP(op any, pnm any, defM any, vt any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else if alEqual(xaAirVOpArg1(op), pnm) {
		return true
	} else {
		vn := xaAirVOpArg1(op)
		fs := xaAirVValFacts(vn, vt)
		rg := func() any { if alTruthy(xaAirOptTagsHasP(fs, "fix")) { return xaAirOptBwRangeFact(fs) }; return nil }()
		if ((!(rg == nil)) &&
			alTruthy(xaAirS3FixnumP(alHead(rg))) &&
			alTruthy(xaAirS3FixnumP(alTail(rg))) &&
			(alHead(rg) >= -2147483648) &&
			(alTail(rg) <= 2147483647)) {
			return true
		} else {
			ins := alGet(defM, vn)
			if (ins == nil) {
				return nil
			} else {
				iop := alStr(xaAirInstOp(ins))
				ias := xaAirInstArgs(ins)
				if (alEqual(iop, "h.const") &&
					pairp(ias) &&
					alEq(xaAirVOpTag(alHead(ias)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(ias)))) &&
					(xaAirVOpArg1(alHead(ias)) >= -2147483648) &&
					(xaAirVOpArg1(alHead(ias)) <= 2147483647)) {
					return true
				} else if (alEqual(iop, "l.fix.word") &&
					pairp(ias) &&
					alEq(xaAirVOpTag(alHead(ias)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(ias)))) &&
					((xaAirVOpArg1(alHead(ias)) & 7) == 0) &&
					(alDiv(xaAirVOpArg1(alHead(ias)), 8) >= -2147483648) &&
					(alDiv(xaAirVOpArg1(alHead(ias)), 8) <= 2147483647)) {
					return true
				} else if (alEqual(iop, "l.fix.word") && pairp(ias) && alEq(xaAirVOpTag(alHead(ias)), alSym("var"))) {
					sins := alGet(defM, xaAirVOpArg1(alHead(ias)))
					sas := func() any { if ((!(sins == nil)) && alEqual(alStr(xaAirInstOp(sins)), "l.shl")) { return xaAirInstArgs(sins) }; return nil }()
					xins := func() any {
						if ((xaListLen(sas) == 2) &&
							alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
							alEq(xaAirVOpTag(nth(1, sas)), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(nth(1, sas)), 3)) {
							return alGet(defM, xaAirVOpArg1(nth(0, sas)))
						} else {
							return nil
						}
					}()
					return alAnd(
						(!(xins == nil)),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirInstOp(xins)), "l.sext"),
								func() any {
									return alAnd(
										(xaListLen(xaAirInstArgs(xins)) == 2),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(1, xaAirInstArgs(xins))), alSym("var")),
												func() any {
													return func() any {
														st := alStr(xaAirVValType(xaAirVOpArg1(nth(1, xaAirInstArgs(xins))), vt))
														return (alEqual(st, "i32") || alEqual(st, "i16") || alEqual(st, "i8"))
													}()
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
			}
		}
	}
}

// local
func xaAirR3i32AllEdsOk(eds any, pnm any, defM any, vt any) any {
	if (eds == nil) {
		return true
	} else if alTruthy(xaAirR3i32OpOkP(alTail(alHead(eds)), pnm, defM, vt)) {
		return xaAirR3i32AllEdsOk(alTail(eds), pnm, defM, vt)
	} else {
		return nil
	}
}

// local
func xaAirR3i32RwParams(ps any, pos int64, hname any, blocks []any, defM any, vt any, acc any, chg any) any {
	if (ps == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pt := alStr(xaAirVParamType(p))
		fs := xaAirVParamFacts(p)
		need := alAnd(
			alEqual(pt, "val"),
			func() any {
				return alAnd(xaAirVHasFactP(fs, "fix"), func() any { return (xaAirOptBwRangeFact(fs) == nil) })
			},
		)
		eds := func() any { if alTruthy(need) { return xaAirUivInEdges(blocks, 0, alLen(blocks), hname, pos, nil) }; return nil }()
		ok := alAnd(
			need,
			func() any {
				return alAnd(pairp(eds), func() any { return xaAirR3i32AllEdsOk(eds, pn, defM, vt) })
			},
		)
		np := func() any { if alTruthy(ok) { return []any{pn, xaAirVParamType(p), alCons([]any{"range", -2147483648, 2147483647}, fs)} }; return p }()
		return xaAirR3i32RwParams(
			alTail(ps),
			alWrap((pos + 1)),
			hname,
			blocks,
			defM,
			vt,
			alCons(np, acc),
			alOr(chg, func() any { return ok }),
		)
	}
}

// local
func xaAirR3i32Blks(blocks []any, b int64, nb int64, instTgts any, defM any, vt any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		bn := alStr(xaAirBlkName(blk))
		if ((b > 0) &&
			alTruthy(xaAirVHasAttrP(at, "loop-header")) &&
			(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
			(!(alHas(instTgts, bn))) &&
			pairp(xaAirBlkParams(blk))) {
			pr := xaAirR3i32RwParams(xaAirBlkParams(blk), 0, bn, blocks, defM, vt, nil, nil)
			nbk := func() any { if alTruthy(alTail(pr)) { return xaAirMkBlk(b, xaAirBlkName(blk), alHead(pr), xaAirBlkInsts(blk), xaAirBlkTerm(blk), at) }; return blk }()
			return xaAirR3i32Blks(
				blocks,
				alWrap((b + 1)),
				nb,
				instTgts,
				defM,
				vt,
				alCons(nbk, acc),
				alOr(chg, func() any { return alTail(pr) }),
			)
		} else {
			return xaAirR3i32Blks(blocks, alWrap((b + 1)), nb, instTgts, defM, vt, alCons(blk, acc), chg)
		}
	}
}

func xaAirOptR3FixI32ParamFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 2) {
			return fn
		} else {
			vt := xaAirFnValtbl(fn)
			it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			defM := nth(
				0,
				xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
			)
			r := xaAirR3i32Blks(blocks, 0, nb, it, defM, vt, nil, nil)
			if alTruthy(alTail(r)) {
				return xaAirOptRebuildFn(fn, alHead(r))
			} else {
				return fn
			}
		}
	}
}

// Relocated from `xa_comp_rec_ty` to keep it < 3000 LOC.
func xaAirR1ShlImmAddP(op any, as any, ctx any) any {
	return alAnd(
		(alEqual(op, "l.add") || alEqual(op, "l.sub")),
		func() any {
			return alAnd(
				(xaListLen(as) == 2),
				func() any {
					return func() any {
						a0 := nth(0, as)
						a1 := nth(1, as)
						swp := (alEqual(op, "l.add") &&
							alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
							alEq(xaAirVOpTag(a1), alSym("var")))
						vo := func() any { if alTruthy(swp) { return a1 }; return a0 }()
						io := func() any { if alTruthy(swp) { return a0 }; return a1 }()
						return alAnd(
							alEq(xaAirVOpTag(vo), alSym("var")),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(io), alSym("imm-i")),
									func() any {
										return alAnd(
											xaAirS3FixnumP(xaAirVOpArg1(io)),
											func() any {
												return alAnd(
													((xaAirVOpArg1(io) & 7) == 0),
													func() any {
														return func() any {
															di := alGet(alVecRef(ctx, 0), xaAirVOpArg1(vo))
															return alAnd(
																(!(di == nil)),
																func() any {
																	return alAnd(
																		alEqual(alStr(xaAirInstOp(di)), "l.shl"),
																		func() any {
																			return alAnd(
																				(xaListLen(xaAirInstArgs(di)) == 2),
																				func() any {
																					return alAnd(
																						alEq(xaAirVOpTag(nth(0, xaAirInstArgs(di))), alSym("var")),
																						func() any {
																							return alAnd(
																								alEq(xaAirVOpTag(nth(1, xaAirInstArgs(di))), alSym("imm-i")),
																								func() any {
																									return alAnd(
																										xaAirS3FixnumP(xaAirVOpArg1(nth(1, xaAirInstArgs(di)))),
																										func() any {
																											return func() any {
																												s := xaAirVOpArg1(nth(1, xaAirInstArgs(di)))
																												wx := xaAirR1OpSw(nth(0, xaAirInstArgs(di)), alVecRef(ctx, 1))
																												return ((s >= 3) && (s <= 12) && (alWrap((wx + s)) <= 62))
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
														}()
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

// Recursively mark any `imm-sym` (including inside `blk-ref` args and `sw-arm` targets) as address-taken.
// local
func xaAirR3ip32CollectOps(ops any, fnm any, badM any) any {
	return xaAirR3lpMarkSyms(ops, badM)
}

// local
func xaAirR3ip32ScanInsts(iv []any, i int64, n int64, defM any, vt any, callsM any, badM any) any {
	if (i >= n) {
		return alCons(callsM, badM)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym"))) {
			cnm := alStr(xaAirVOpArg1(alHead(as)))
			b1 := xaAirR3ip32CollectOps(alTail(as), cnm, badM)
			c1 := alPut(callsM, cnm, alCons([]any{alTail(as), defM, vt}, alGet(callsM, cnm)))
			return xaAirR3ip32ScanInsts(iv, alWrap((i + 1)), n, defM, vt, c1, b1)
		} else {
			return xaAirR3ip32ScanInsts(
				iv,
				alWrap((i + 1)),
				n,
				defM,
				vt,
				callsM,
				xaAirR3ip32CollectOps(as, "", badM),
			)
		}
	}
}

// local
func xaAirR3ip32ScanBlks(blocks []any, b int64, nb int64, defM any, vt any, callsM any, badM any) any {
	if (b >= nb) {
		return alCons(callsM, badM)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r1 := xaAirR3ip32ScanInsts(iv, 0, alLen(iv), defM, vt, callsM, badM)
		cm1 := alHead(r1)
		bm1 := alTail(r1)
		if (tm == nil) {
			return xaAirR3ip32ScanBlks(blocks, alWrap((b + 1)), nb, defM, vt, cm1, bm1)
		} else {
			top := alStr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(tas) &&
				alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym"))) {
				cnm := alStr(xaAirVOpArg1(alHead(tas)))
				bm2 := xaAirR3ip32CollectOps(alTail(tas), cnm, bm1)
				cm2 := alPut(cm1, cnm, alCons([]any{alTail(tas), defM, vt}, alGet(cm1, cnm)))
				return xaAirR3ip32ScanBlks(blocks, alWrap((b + 1)), nb, defM, vt, cm2, bm2)
			} else {
				return xaAirR3ip32ScanBlks(
					blocks,
					alWrap((b + 1)),
					nb,
					defM,
					vt,
					cm1,
					xaAirR3ip32CollectOps(tas, "", bm1),
				)
			}
		}
	}
}

// local
func xaAirR3ip32ScanFns(fns any, deadM any, callsM any, badM any) any {
	if (fns == nil) {
		return alCons(callsM, badM)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		if alHas(deadM, nm) {
			return xaAirR3ip32ScanFns(alTail(fns), deadM, callsM, badM)
		} else {
			blocks := xaAirFnBlocks(fn)
			nb := alLen(blocks)
			defM := nth(
				0,
				xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
			)
			r := xaAirR3ip32ScanBlks(blocks, 0, nb, defM, xaAirFnValtbl(fn), callsM, badM)
			return xaAirR3ip32ScanFns(alTail(fns), deadM, alHead(r), alTail(r))
		}
	}
}

// local
func xaAirR3ip32SitesOk(sites any, pos int64, np int64) any {
	if (sites == nil) {
		return true
	} else {
		s := alHead(sites)
		cargs := nth(0, s)
		if ((xaListLen(cargs) == np) &&
			alTruthy(xaAirR3i32OpOkP(nth(pos, cargs), "", nth(1, s), nth(2, s)))) {
			return xaAirR3ip32SitesOk(alTail(sites), pos, np)
		} else {
			return nil
		}
	}
}

// local
func xaAirR3ip32RwPs(ps any, pos int64, np int64, b0name any, blocks []any, sites any, defM any, vt any, acc any, chg any) any {
	if (ps == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pt := alStr(xaAirVParamType(p))
		fs := xaAirVParamFacts(p)
		need := alAnd(
			alEqual(pt, "val"),
			func() any {
				return alAnd(xaAirVHasFactP(fs, "fix"), func() any { return (xaAirOptBwRangeFact(fs) == nil) })
			},
		)
		eds := func() any { if alTruthy(need) { return xaAirUivInEdges(blocks, 0, alLen(blocks), b0name, pos, nil) }; return nil }()
		ok := alAnd(
			need,
			func() any {
				return alAnd(
					xaAirR3ip32SitesOk(sites, pos, np),
					func() any {
						return alOr((eds == nil), func() any { return xaAirR3i32AllEdsOk(eds, pn, defM, vt) })
					},
				)
			},
		)
		np1 := func() any { if alTruthy(ok) { return []any{pn, xaAirVParamType(p), alCons([]any{"range", -2147483648, 2147483647}, fs)} }; return p }()
		return xaAirR3ip32RwPs(
			alTail(ps),
			alWrap((pos + 1)),
			np,
			b0name,
			blocks,
			sites,
			defM,
			vt,
			alCons(np1, acc),
			alOr(chg, func() any { return ok }),
		)
	}
}

// local
func xaAirR3ip32ApplyFns(fns any, ptwM any, callsM any, badM any, acc any, chg any) any {
	if (fns == nil) {
		return alCons(reverse(acc), chg)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		sites := alGet(callsM, nm)
		ok0 := alAnd(
			alHas(ptwM, nm),
			func() any {
				return alAnd(
					xaAirOptLoopEnabledP(fn),
					func() any {
						return (pairp(sites) &&
							(!(alHas(badM, nm))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "entry")))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
							(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))))
					},
				)
			},
		)
		nfn := func() any {
			if (!alTruthy(ok0)) {
				return fn
			} else {
				blocks := xaAirFnBlocks(fn)
				nb := alLen(blocks)
				if (nb < 1) {
					return fn
				} else {
					b0 := alVecRef(blocks, 0)
					fps := xaAirFnParams(fn)
					bps := xaAirBlkParams(b0)
					if (!(xaListLen(fps) == xaListLen(bps))) {
						return fn
					} else {
						defM := nth(
							0,
							xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
						)
						pr := xaAirR3ip32RwPs(
							bps,
							0,
							xaListLen(bps),
							alStr(xaAirBlkName(b0)),
							blocks,
							sites,
							defM,
							xaAirFnValtbl(fn),
							nil,
							nil,
						)
						if (!alTruthy(alTail(pr))) {
							return fn
						} else {
							nb0 := xaAirMkBlk(
								0,
								xaAirBlkName(b0),
								alHead(pr),
								xaAirBlkInsts(b0),
								xaAirBlkTerm(b0),
								xaAirBlkAttrs(b0),
							)
							nblks := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, 0, nb0), nil)
							fn1 := xaAirMkFn(
								nm,
								alHead(pr),
								xaAirFnRets(fn),
								xaAirFnEffects(fn),
								xaAirFnCaps(fn),
								nblks,
								xaAirFnValtbl(fn),
								xaAirFnValord(fn),
								xaAirFnBlkidx(fn),
								xaAirFnAttrs(fn),
							)
							return xaAirOptRebuildFn(fn1, nblks)
						}
					}
				}
			}
		}()
		return xaAirR3ip32ApplyFns(
			alTail(fns),
			ptwM,
			callsM,
			badM,
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// local
func xaAirR3ip32Rounds(fns any, ptwM any, deadM any, rem int64) any {
	if ((rem <= 0) || (alLen(ptwM) == 0)) {
		return fns
	} else {
		sr := xaAirR3ip32ScanFns(fns, deadM, map[any]any{}, map[any]any{})
		if (alLen(alHead(sr)) == 0) {
			return fns
		} else {
			r := xaAirR3ip32ApplyFns(fns, ptwM, alHead(sr), alTail(sr), nil, nil)
			if (!alTruthy(alTail(r))) {
				return fns
			} else {
				return xaAirR3ip32Rounds(alHead(r), ptwM, deadM, alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR3IpaI32PwfFnsData(fns any, modData any) any {
	ptwM := xaAirR3PtwTwinsMap(fns)
	deadM := xaAirR7mDeadPtwMapData(fns, ptwM, modData)
	return xaAirR3ip32Rounds(fns, ptwM, deadM, 4)
}

func xaAirOptR3IpaI32PwfFns(fns any) any {
	return xaAirOptR3IpaI32PwfFnsData(fns, nil)
}

// R3-W4D: Struct-in-Array Bounds-Check Window Fast-Path Guarding (`(base+k_min) <u (L-span)` ==> `(base+k) <u L` in Z/2^64Z).
// local
func xaAirR3wgBaseOff(v any, defM any) any {
	ins := alGet(defM, v)
	if ((!(ins == nil)) && alEqual(alStr(xaAirInstOp(ins)), "l.add")) {
		as := xaAirInstArgs(ins)
		if ((xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 0) &&
			(xaAirVOpArg1(nth(1, as)) <= 64)) {
			return alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))
		} else if ((xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, as)))) &&
			(xaAirVOpArg1(nth(0, as)) >= 0) &&
			(xaAirVOpArg1(nth(0, as)) <= 64)) {
			return alCons(xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(0, as)))
		} else {
			return alCons(v, 0)
		}
	} else {
		return alCons(v, 0)
	}
}

// Scan all `l.ult` sites in `blocks[b..nb)` belonging to `dset` matching `(base, lk)`; returns `(list cnt kmin kmax)`.
// local
func xaAirR3wgScanDom(blocks []any, b int64, nb int64, dset any, base any, lk any, defM any, lenM any, cnt int64, kmin int64, kmax int64) any {
	if (b >= nb) {
		return []any{cnt, kmin, kmax}
	} else if ((!(alHas(dset, b))) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "cold"))) {
		return xaAirR3wgScanDom(blocks, alWrap((b + 1)), nb, dset, base, lk, defM, lenM, cnt, kmin, kmax)
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirR3wgScanIs(iv, 0, alLen(iv), base, lk, defM, lenM, cnt, kmin, kmax)
		return xaAirR3wgScanDom(
			blocks,
			alWrap((b + 1)),
			nb,
			dset,
			base,
			lk,
			defM,
			lenM,
			nth(0, r),
			nth(1, r),
			nth(2, r),
		)
	}
}

// local
func xaAirR3wgScanIs(iv []any, i int64, n int64, base any, lk any, defM any, lenM any, cnt int64, kmin int64, kmax int64) any {
	if (i >= n) {
		return []any{cnt, kmin, kmax}
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		hit := (alEqual(alStr(xaAirInstOp(ins)), "l.ult") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirR3wcLimKey(nth(1, as), lenM), lk))
		bo := func() any { if alTruthy(hit) { return xaAirR3wgBaseOff(xaAirVOpArg1(nth(0, as)), defM) }; return nil }()
		if (alTruthy(hit) && alEqual(alHead(bo), base)) {
			k := alTail(bo)
			return xaAirR3wgScanIs(
				iv,
				alWrap((i + 1)),
				n,
				base,
				lk,
				defM,
				lenM,
				alWrap((cnt + 1)),
				func() any { if ((cnt == 0) || (k < kmin)) { return k }; return kmin }(),
				func() any { if ((cnt == 0) || (k > kmax)) { return k }; return kmax }(),
			)
		} else {
			return xaAirR3wgScanIs(iv, alWrap((i + 1)), n, base, lk, defM, lenM, cnt, kmin, kmax)
		}
	}
}

// Collect `dset` (all blocks dominated by `b0`) and verify no handler/inst-tgts inside `dset` and <= 900 blocks.
// Inner `loop-header`s strictly dominated by `b0` have all their back-edges inside `dset` and rename cleanly in `bset-n`.
// local
func xaAirR3wgDomSet(blocks []any, b int64, nb int64, b0 int64, idom any, instTgts any, acc any, n int64) any {
	if (n > 1500) {
		return nil
	} else if (b >= nb) {
		return alCons(acc, n)
	} else if (!(alTruthy(xaAirR1DomP(b0, b, idom, nb)))) {
		return xaAirR3wgDomSet(blocks, alWrap((b + 1)), nb, b0, idom, instTgts, acc, n)
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		if (alTruthy(xaAirVHasAttrP(at, "handler")) || alHas(instTgts, alStr(xaAirBlkName(blk)))) {
			return nil
		} else {
			return xaAirR3wgDomSet(
				blocks,
				alWrap((b + 1)),
				nb,
				b0,
				idom,
				instTgts,
				alPut(acc, b, true),
				alWrap((n + 1)),
			)
		}
	}
}

// Collect all SSA defs & block names in `bids`, excluding `b0`'s prefix `0..split-idx-1` and `b0`'s params.
// local
func xaAirR3wgDset(bids any, b0 int64, sp int64, blocks any, dset any, bsetN any) any {
	if (bids == nil) {
		return alCons(dset, bsetN)
	} else {
		b := alHead(bids)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		d1 := func() any { if (b == b0) { return xaAirOptLoopDsetInsts(iv, sp, alLen(iv), dset) }; return xaAirOptLoopDset(xaAirBlkParams(blk), xaAirOptLoopDsetInsts(iv, 0, alLen(iv), dset)) }()
		return xaAirR3wgDset(alTail(bids), b0, sp, blocks, d1, alPut(bsetN, alStr(xaAirBlkName(blk)), true))
	}
}

// Find first `l.ult` in `b0` on `(base, lim)` where `base` & `lim` are defined strictly before `idx` (or in strict dominator of `b0`).
// local
func xaAirR3wgB0Ult(iv []any, i int64, n int64, b0 int64, dposM any, idom any, nb int64, defM any, lenM any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		ok := (alEqual(alStr(xaAirInstOp(ins)), "l.ult") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")))
		lk := func() any { if alTruthy(ok) { return xaAirR3wcLimKey(nth(1, as), lenM) }; return nil }()
		if (lk == nil) {
			return xaAirR3wgB0Ult(iv, alWrap((i + 1)), n, b0, dposM, idom, nb, defM, lenM)
		} else {
			bo := xaAirR3wgBaseOff(xaAirVOpArg1(nth(0, as)), defM)
			base := alHead(bo)
			lim := nth(1, as)
			bp := alGet(dposM, base)
			bAvail := alOr(
				(bp == nil),
				func() any {
					return alOr(
						((alHead(bp) == b0) && (alTail(bp) < i)),
						func() any {
							return alAnd((!(alHead(bp) == b0)), func() any { return xaAirR1DomP(alHead(bp), b0, idom, nb) })
						},
					)
				},
			)
			lp := func() any { if alEq(xaAirVOpTag(lim), alSym("var")) { return alGet(dposM, xaAirVOpArg1(lim)) }; return nil }()
			lAvail := alOr(
				(!(alEq(xaAirVOpTag(lim), alSym("var")))),
				func() any {
					return alOr(
						(lp == nil),
						func() any {
							return alOr(
								((alHead(lp) == b0) && (alTail(lp) < i)),
								func() any {
									return alAnd((!(alHead(lp) == b0)), func() any { return xaAirR1DomP(alHead(lp), b0, idom, nb) })
								},
							)
						},
					)
				},
			)
			if (alTruthy(bAvail) && alTruthy(lAvail)) {
				bDom := alOr(
					(bp == nil),
					func() any {
						return alAnd((!(alHead(bp) == b0)), func() any { return xaAirR1DomP(alHead(bp), b0, idom, nb) })
					},
				)
				lDom := alOr(
					(!(alEq(xaAirVOpTag(lim), alSym("var")))),
					func() any {
						return alOr(
							(lp == nil),
							func() any {
								return alAnd((!(alHead(lp) == b0)), func() any { return xaAirR1DomP(alHead(lp), b0, idom, nb) })
							},
						)
					},
				)
				pfx := xaAirOptLicmSinkPfx(iv, 0, n)
				return []any{
					func() any { if (alTruthy(bDom) && alTruthy(lDom)) { return pfx }; return i }(),
					base,
					lim,
					lk,
				}
			} else {
				return xaAirR3wgB0Ult(iv, alWrap((i + 1)), n, b0, dposM, idom, nb, defM, lenM)
			}
		}
	}
}

// Find best candidate `(list b0 sp base lim lk kmin kmax dset cnt)` in RPO order (`cnt >= 3`, or `cnt >= 2` for const `L` / `span <= 8`).
// local
func xaAirR3wgPick(rpo any, fn any, blocks any, idom any, instTgts any, dposM any, defM any, lenM any, best any) any {
	if (rpo == nil) {
		return best
	} else {
		b0 := alHead(rpo)
		blk := alVecRef(blocks, b0)
		at := xaAirBlkAttrs(blk)
		nb := alLen(blocks)
		if ((b0 == 0) ||
			alTruthy(xaAirVHasAttrP(at, "loop-header")) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alTruthy(xaAirVHasAttrP(at, "cold")) ||
			alTruthy(xaAirVHasAttrP(at, "r3wg-done")) ||
			alHas(instTgts, alStr(xaAirBlkName(blk)))) {
			return xaAirR3wgPick(alTail(rpo), fn, blocks, idom, instTgts, dposM, defM, lenM, best)
		} else {
			iv := xaAirBlkInsts(blk)
			u := xaAirR3wgB0Ult(iv, 0, alLen(iv), b0, dposM, idom, nb, defM, lenM)
			if (u == nil) {
				return xaAirR3wgPick(alTail(rpo), fn, blocks, idom, instTgts, dposM, defM, lenM, best)
			} else {
				sp := nth(0, u)
				base := nth(1, u)
				lim := nth(2, u)
				lk := nth(3, u)
				dsr := xaAirR3wgDomSet(blocks, 0, nb, b0, idom, instTgts, map[any]any{}, 0)
				sc := func() any { if (dsr == nil) { return nil }; return xaAirR3wgScanDom(blocks, 0, nb, alHead(dsr), base, lk, defM, lenM, 0, 0, 0) }()
				cnt := func() any { if (sc == nil) { return 0 }; return nth(0, sc) }()
				kmin := func() any { if (sc == nil) { return 0 }; return nth(1, sc) }()
				kmax := func() any { if (sc == nil) { return 0 }; return nth(2, sc) }()
				span := alWrap((kmax - kmin))
				limOk := ((!(alEq(xaAirVOpTag(lim), alSym("imm-i")))) || (xaAirVOpArg1(lim) > span))
				minCnt := func() any {
					if ((!(dsr == nil)) && (alTail(dsr) > 400)) {
						return 8
					} else if ((!(dsr == nil)) && (alTail(dsr) > 120)) {
						return 4
					} else {
						return 3
					}
				}()
				db := func() any { if (alTruthy(limOk) && (cnt >= minCnt) && (span <= 32)) { return xaAirR3wgDset(mapKeys(alHead(dsr)), b0, sp, blocks, map[any]any{}, map[any]any{}) }; return nil }()
				ok := alAnd(
					(!(db == nil)),
					func() any {
						return alAnd(
							xaAirR2uNoEsc(blocks, 0, nb, alHead(dsr), alHead(db)),
							func() any {
								return xaAirR2uFactsCleanP(fn, blocks, alHead(db))
							},
						)
					},
				)
				nbest := func() any { if (alTruthy(ok) && ((best == nil) || (cnt > nth(8, best)))) { return []any{b0, sp, base, lim, lk, kmin, kmax, alHead(dsr), cnt, alHead(db), alTail(db)} }; return best }()
				return xaAirR3wgPick(alTail(rpo), fn, blocks, idom, instTgts, dposM, defM, lenM, nbest)
			}
		}
	}
}

// Rewrite instructions in a cloned fast block: fold any `(l.ult (base + k) L)` with `kmin <= k <= kmax` to `(l.eq 0 0)`!
// local
func xaAirR3wgFoldIs(iv []any, i int64, n int64, base any, lk any, kmin int64, kmax int64, defM any, lenM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		hit := (alEqual(alStr(xaAirInstOp(ins)), "l.ult") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirR3wcLimKey(nth(1, as), lenM), lk))
		bo := func() any { if alTruthy(hit) { return xaAirR3wgBaseOff(xaAirVOpArg1(nth(0, as)), defM) }; return nil }()
		fold := alAnd(
			hit,
			func() any {
				return (alEqual(alHead(bo), base) && (alTail(bo) >= kmin) && (alTail(bo) <= kmax))
			},
		)
		nins := func() any {
			if alTruthy(fold) {
				return xaAirMkInst(
					ds,
					"l.eq",
					[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		return xaAirR3wgFoldIs(iv, alWrap((i + 1)), n, base, lk, kmin, kmax, defM, lenM, alCons(nins, acc))
	}
}

// local
func xaAirR3wgCloneBlks(bids any, b0 int64, sp int64, blocks any, vren any, bsetN any, sfx any, base any, lk any, kmin int64, kmax int64, defM any, lenM any, acc any) any {
	if (bids == nil) {
		return reverse(acc)
	} else {
		b := alHead(bids)
		blk := alVecRef(blocks, b)
		iv0 := xaAirBlkInsts(blk)
		iv1 := func() any { if (b == b0) { return xaAirR1VecSlice(iv0, sp, alLen(iv0), nil) }; return iv0 }()
		iv2 := xaAirR3wgFoldIs(iv1, 0, alLen(iv1), base, lk, kmin, kmax, defM, lenM, nil)
		nis := xaAirR2uRenInsts(iv2, 0, alLen(iv2), vren, bsetN, "", "", sfx, nil)
		nps := func() any { if (b == b0) { return nil }; return xaAirR2uRenDsts(xaAirBlkParams(blk), vren, nil) }()
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		nat := func() any { if (b == b0) { return alCons("r3wg-done", xaAirBlkAttrs(blk)) }; return xaAirBlkAttrs(blk) }()
		return xaAirR3wgCloneBlks(
			alTail(bids),
			b0,
			sp,
			blocks,
			vren,
			bsetN,
			sfx,
			base,
			lk,
			kmin,
			kmax,
			defM,
			lenM,
			alCons(xaAirMkBlk(-1, alCat(alStr(xaAirBlkName(blk)), sfx), nps, nis, ntm, nat), acc),
		)
	}
}

// local
func xaAirR3wgMarkCold(blocks []any, b int64, nb int64, b0 int64, hb int64, hIs any, dset any, nb0 any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		nblk := func() any {
			if (b == b0) {
				return nb0
			} else if (b == hb) {
				iv := xaAirBlkInsts(blk)
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirOptLicmVecAppend(iv, 0, alLen(iv), hIs, nil),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else if alHas(dset, b) {
				at := xaAirBlkAttrs(blk)
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirBlkTerm(blk),
					func() any { if alTruthy(xaAirVHasAttrP(at, "cold")) { return at }; return alCons("cold", at) }(),
				)
			} else {
				return blk
			}
		}()
		return xaAirR3wgMarkCold(blocks, alWrap((b + 1)), nb, b0, hb, hIs, dset, nb0, alCons(nblk, acc))
	}
}

// local
func xaAirR3wgOnce(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 6) ||
		(nb > 2400) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		pri := xaAirOptBlksPri(blocks, bi)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if (!(xaListLen(rpo) == nb)) {
			return fn
		} else {
			it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			sc := xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
			lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
			hit := xaAirR3wgPick(rpo, fn, blocks, idom, it, nth(1, sc), nth(0, sc), lenM, nil)
			if (hit == nil) {
				return fn
			} else {
				b0 := nth(0, hit)
				sp := nth(1, hit)
				base := nth(2, hit)
				lim := nth(3, hit)
				lk := nth(4, hit)
				kmin := nth(5, hit)
				kmax := nth(6, hit)
				dset := nth(7, hit)
				defset := nth(9, hit)
				bsetN := nth(10, hit)
				span := alWrap((kmax - kmin))
				blk0 := alVecRef(blocks, b0)
				b0nm := alStr(xaAirBlkName(blk0))
				iv0 := xaAirBlkInsts(blk0)
				snm := xaAirOptLoopFreshBlk(alCat(b0nm, "_wgs"), "", b0, bi, map[any]any{})
				anm := xaAirOptLoopFreshBlk("_wg_a", "", b0, vt, map[any]any{})
				gnm := xaAirOptLoopFreshBlk("_wg_g", "", b0, vt, alPut(map[any]any{}, anm, true))
				dnm := xaAirOptLoopFreshBlk("_wg_d", "", b0, vt, alPut(alPut(map[any]any{}, anm, true), gnm, true))
				lnm := xaAirOptLoopFreshBlk(
					"_wg_l",
					"",
					b0,
					vt,
					alPut(alPut(alPut(map[any]any{}, anm, true), gnm, true), dnm, true),
				)
				cnm := xaAirOptLoopFreshBlk(
					"_wg_c",
					"",
					b0,
					vt,
					alPut(alPut(alPut(alPut(map[any]any{}, anm, true), gnm, true), dnm, true), lnm, true),
				)
				vt1 := alPut(alPut(alPut(alPut(alPut(vt, anm, true), gnm, true), dnm, true), lnm, true), cnm, true)
				bi1 := alPut(bi, snm, true)
				sfx := xaAirR2PickSfx("_wgf", mapKeys(defset), mapKeys(bsetN), vt1, bi1, 0)
				vren := xaAirR2uBuildVren(mapKeys(defset), sfx, map[any]any{})
				fnm := alCat(b0nm, sfx)
				aOp := func() any { if (kmin == 0) { return []any{alSym("var"), base} }; return []any{alSym("var"), anm} }()
				aIs := func() any {
					if (kmin == 0) {
						return nil
					} else {
						return []any{
							xaAirMkInst(
								[]any{[]any{anm, "i64"}},
								"l.add",
								[]any{[]any{alSym("var"), base}, []any{alSym("imm-i"), kmin}},
								nil,
								nil,
								nil,
							),
						}
					}
				}()
				isImm := alEq(xaAirVOpTag(lim), alSym("imm-i"))
				lOp := func() any {
					if alTruthy(isImm) {
						return []any{
							alSym("imm-i"),
							func() any { if (xaAirVOpArg1(lim) >= span) { return alWrap((xaAirVOpArg1(lim) - span)) }; return 0 }(),
						}
					} else if (span == 0) {
						return lim
					} else {
						return []any{alSym("var"), lnm}
					}
				}()
				lIs := func() any {
					if (alTruthy(isImm) || (span == 0)) {
						return nil
					} else {
						return []any{
							xaAirMkInst(
								[]any{[]any{gnm, "b1"}},
								"l.uge",
								[]any{lim, []any{alSym("imm-i"), span}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{dnm, "i64"}},
								"l.sub",
								[]any{lim, []any{alSym("imm-i"), span}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{lnm, "i64"}},
								"l.select",
								[]any{[]any{alSym("var"), gnm}, []any{alSym("var"), dnm}, []any{alSym("imm-i"), 0}},
								nil,
								nil,
								nil,
							),
						}
					}
				}()
				lp := func() any { if ((!(lIs == nil)) && alEq(xaAirVOpTag(lim), alSym("var"))) { return alGet(nth(1, sc), xaAirVOpArg1(lim)) }; return nil }()
				hb := func() any {
					if ((!(lp == nil)) &&
						(!(alHead(lp) == b0)) &&
						(!(alHas(dset, alHead(lp)))) &&
						alTruthy(xaAirR1DomP(alHead(lp), b0, idom, nb))) {
						return alHead(lp)
					} else {
						return -1
					}
				}()
				b0Lis := func() any { if (hb >= 0) { return nil }; return lIs }()
				cIs := []any{xaAirMkInst([]any{[]any{cnm, "b1"}}, "l.ult", []any{aOp, lOp}, nil, nil, nil)}
				preIs := reverse(xaAirOptGvnPrefix(iv0, 0, sp, nil))
				nb0 := xaAirMkBlk(
					b0,
					xaAirBlkName(blk0),
					xaAirBlkParams(blk0),
					xaAirListToVec(xaAppendFast(preIs, xaAppendFast(aIs, xaAppendFast(b0Lis, cIs)))),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), cnm},
							[]any{alSym("blk-ref"), fnm, nil},
							[]any{alSym("blk-ref"), snm, nil},
						},
						nil,
						nil,
					),
					alCons("r3wg-done", xaAirBlkAttrs(blk0)),
				)
				sblk := xaAirMkBlk(
					-1,
					snm,
					nil,
					xaAirR1VecSlice(iv0, sp, alLen(iv0), nil),
					xaAirBlkTerm(blk0),
					alCons("cold", alCons("r3wg-done", xaAirBlkAttrs(blk0))),
				)
				fblks := xaAirR3wgCloneBlks(
					mapKeys(dset),
					b0,
					sp,
					blocks,
					vren,
					bsetN,
					sfx,
					base,
					lk,
					kmin,
					kmax,
					nth(0, sc),
					lenM,
					nil,
				)
				blks1 := xaAirR3wgMarkCold(blocks, 0, nb, b0, hb, lIs, dset, nb0, nil)
				blks2 := xaAirOptLAppendBlks(blks1, 0, nb, alCons(sblk, fblks), nil)
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, blks2))
			}
		}
	}
}

// local
func xaAirR3wgRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		f1 := xaAirR3wgOnce(fn)
		if alEq(f1, fn) {
			return fn
		} else {
			return xaAirR3wgRounds(f1, alWrap((rem - 1)))
		}
	}
}

func xaAirOptR3WinGuardFn(fn any) any {
	return xaAirR3wgRounds(fn, 8)
}

// Multi-latch fixnum unbox, state-split, monotone-IV/arena BCE, and len-sub hoist.
// Collect `var -> (dom-bid ...)` where dominating `l.ult`/`l.ule` on `len-m` proves `|var| < 2^56`.
// local
func xaAirR3usDomw(blocks []any, b int64, nb int64, bi any, pc any, defM any, lenM any, dm any) any {
	if (b >= nb) {
		return dm
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		okb := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))
		ci := func() any { if alTruthy(okb) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
		cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
		cas := func() any { if (alEqual(cop, "l.ult") || alEqual(cop, "l.ule")) { return xaAirInstArgs(ci) }; return nil }()
		ok := ((xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, cas)), alSym("var")) &&
			alHas(lenM, xaAirVOpArg1(nth(1, cas))))
		tid := func() any { if alTruthy(ok) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
		xv := func() any { if alTruthy(ok) { return xaAirVOpArg1(nth(0, cas)) }; return "" }()
		tpc := func() any { if (tid == nil) { return 0 }; return alGet(pc, tid) }()
		hit := alAnd(
			ok,
			func() any {
				return ((!(tid == nil)) &&
					(alEqual(tpc, 1) ||
						(alEqual(cop, "l.ult") &&
							alEqual(tpc, 2) &&
							(!(xaAirR3wcMatch(b, blocks, bi, pc, defM, lenM, map[any]any{}) == nil)))))
			},
		)
		return xaAirR3usDomw(
			blocks,
			alWrap((b + 1)),
			nb,
			bi,
			pc,
			defM,
			lenM,
			func() any { if alTruthy(hit) { return alPut(dm, xv, alCons(tid, alGet(dm, xv))) }; return dm }(),
		)
	}
}

// Propagate `dom-w` backward from `l.add/l.sub x (imm-i c)` (`|c| <= 1024`) and `(l.sar (l.add/l.sub b0_fix (l.shl x 3)) 3)` (only when `sw0[x] <= 61`).
// local
func xaAirR3usDomwAdd(ks any, dm0 any, defM any, shlM any, sw0 any, vt any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		ins := alGet(defM, k)
		op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		x0 := func() any {
			if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) >= -1024) &&
				(xaAirVOpArg1(nth(1, as)) <= 1024)) {
				return xaAirVOpArg1(nth(0, as))
			} else if (alEqual(op, "l.sar") &&
				(xaListLen(as) == 2) &&
				alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
				ai := alGet(defM, xaAirVOpArg1(nth(0, as)))
				aop := func() any { if (ai == nil) { return "" }; return alStr(xaAirInstOp(ai)) }()
				aas := func() any { if (ai == nil) { return nil }; return xaAirInstArgs(ai) }()
				if (!((alEqual(aop, "l.add") || alEqual(aop, "l.sub")) &&
					(xaListLen(aas) == 2) &&
					alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, aas)), alSym("var")))) {
					return nil
				} else {
					v0 := xaAirVOpArg1(nth(0, aas))
					v1 := xaAirVOpArg1(nth(1, aas))
					s0 := alGet(shlM, v0)
					s1 := alGet(shlM, v1)
					cand := func() any {
						if ((!(s1 == nil)) && alTruthy(xaAirR3usB54P(v0, defM, vt))) {
							return s1
						} else if ((!(s0 == nil)) && alTruthy(xaAirR3usB54P(v1, defM, vt))) {
							return s0
						} else {
							return nil
						}
					}()
					cw := func() any { if (cand == nil) { return nil }; return alGet(sw0, cand) }()
					if ((!(cw == nil)) && (cw <= 61)) {
						return cand
					} else {
						return nil
					}
				}
			} else {
				return nil
			}
		}()
		return xaAirR3usDomwAdd(
			alTail(ks),
			dm0,
			defM,
			shlM,
			sw0,
			vt,
			func() any { if (!(x0 == nil)) { return alPut(acc, x0, xaAppendFast(alGet(dm0, k), alGet(acc, x0))) }; return acc }(),
		)
	}
}

// True when `v` is `(l.val.bits p)` for a fixnum `p` with range in `[-2^54, 2^54 - 1]`.
// local
func xaAirR3usB54P(v any, defM any, vt any) any {
	ins := alGet(defM, v)
	as := func() any { if ((!(ins == nil)) && alEqual(alStr(xaAirInstOp(ins)), "l.val.bits")) { return xaAirInstArgs(ins) }; return nil }()
	return alAnd(
		(xaListLen(as) == 1),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(alHead(as)), alSym("var")),
				func() any {
					return func() any {
						fs := xaAirVValFacts(xaAirVOpArg1(alHead(as)), vt)
						rg := func() any { if alTruthy(xaAirVHasFactP(fs, "fix")) { return xaAirOptBwRangeFact(fs) }; return nil }()
						return (pairp(rg) && (alHead(rg) >= -18014398509481984) && (alTail(rg) <= 18014398509481983))
					}()
				},
			)
		},
	)
}

// True if any block id in `bs` dominates `b`.
// local
func xaAirR3usAnyDomP(bs any, b int64, idom any, nb int64) any {
	if (bs == nil) {
		return nil
	} else if alTruthy(xaAirR1DomP(alHead(bs), b, idom, nb)) {
		return true
	} else {
		return xaAirR3usAnyDomP(alTail(bs), b, idom, nb)
	}
}

// Signed bit-width of operand `op` at block `b` (`<= 58` means `|op| < 2^57`).
// local
func xaAirR3usSwAt(op any, b int64, swM any, domW any, idom any, nb int64) int64 {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(op)
		if (!(numberp(k) && (!f64p(k)))) {
			return 64
		} else if ((k >= -2147483648) && (k <= 2147483647)) {
			return 32
		} else if ((k >= -72057594037927936) && (k <= 72057594037927935)) {
			return 57
		} else if ((k >= -576460752303423488) && (k <= 576460752303423487)) {
			return 61
		} else {
			return 64
		}
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(op)
		w0 := alGet(swM, vn)
		w1 := func() any { if (w0 == nil) { return 64 }; return w0 }()
		if ((w1 > 57) && alTruthy(xaAirR3usAnyDomP(alGet(domW, vn), b, idom, nb))) {
			return 57
		} else {
			return w1
		}
	} else {
		return 64
	}
}

// Signed bit-width of instruction `ins` at block `b`.
// local
func xaAirR3usInstSw(ins any, b int64, swM any, domW any, idom any, nb int64, defM any, lenM any, vt any) int64 {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if (pairp(ds) && alHas(lenM, xaAirVDstName(alHead(ds)))) {
		return 57
	} else if (alEqual(op, "l.sext") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		st := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		if (alEqual(st, "i32") || alEqual(st, "i16") || alEqual(st, "i8")) {
			return 32
		} else {
			return 64
		}
	} else if (alEqual(op, "l.zext") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		st := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		if (alEqual(st, "i16") || alEqual(st, "i8")) {
			return 17
		} else {
			return 64
		}
	} else if (alEqual(op, "l.sar") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
		s := xaAirVOpArg1(nth(1, as))
		if (alEqual(s, 3) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
			vi := alGet(defM, xaAirVOpArg1(nth(0, as)))
			vop := func() any { if (vi == nil) { return "" }; return alStr(xaAirInstOp(vi)) }()
			vas := func() any { if (vi == nil) { return nil }; return xaAirInstArgs(vi) }()
			if (alEqual(vop, "l.val.bits") && pairp(vas) && alEq(xaAirVOpTag(alHead(vas)), alSym("var"))) {
				rg := xaAirOptBwRangeFact(xaAirVValFacts(xaAirVOpArg1(alHead(vas)), vt))
				if (pairp(rg) && (alHead(rg) >= -18014398509481984) && (alTail(rg) <= 18014398509481983)) {
					return 55
				} else {
					return 61
				}
			} else if ((alEqual(vop, "l.add") || alEqual(vop, "l.sub")) &&
				(xaListLen(vas) == 2) &&
				alEq(xaAirVOpTag(nth(0, vas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, vas)), alSym("imm-i"))) {
				si := alGet(defM, xaAirVOpArg1(nth(0, vas)))
				sas := func() any { if ((!(si == nil)) && alEqual(alStr(xaAirInstOp(si)), "l.shl")) { return xaAirInstArgs(si) }; return nil }()
				c8 := xaAirVOpArg1(nth(1, vas))
				if ((xaListLen(sas) == 2) &&
					alEqual(nth(1, sas), []any{alSym("imm-i"), 3}) &&
					alTruthy(xaAirS3FixnumP(c8)) &&
					(c8 >= -8192) &&
					(c8 <= 8192) &&
					(xaAirR3usSwAt(nth(0, sas), b, swM, domW, idom, nb) <= 57)) {
					return 58
				} else {
					return 61
				}
			} else {
				return 61
			}
		} else if (alTruthy(xaAirS3FixnumP(s)) && (s >= 3) && (s <= 60)) {
			return alWrap((64 - s))
		} else if (alTruthy(xaAirS3FixnumP(s)) && (s >= 1) && (s <= 2)) {
			w0 := xaAirR3usSwAt(nth(0, as), b, swM, domW, idom, nb)
			if (w0 <= s) {
				return 1
			} else {
				return alWrap((w0 - s))
			}
		} else {
			return 64
		}
	} else if (alEqual(op, "l.and") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
		m := xaAirVOpArg1(nth(1, as))
		if (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 2147483647)) {
			return 32
		} else if (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 1152921504606846975)) {
			return 61
		} else if alEqual(m, -8) {
			return xaAirR3usSwAt(nth(0, as), b, swM, domW, idom, nb)
		} else {
			return 64
		}
	} else if ((alEqual(op, "l.xor") || alEqual(op, "l.or")) && (xaListLen(as) == 2)) {
		w0 := xaAirR3usSwAt(nth(0, as), b, swM, domW, idom, nb)
		w1 := xaAirR3usSwAt(nth(1, as), b, swM, domW, idom, nb)
		if (w0 > w1) {
			return w0
		} else {
			return w1
		}
	} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
		w0 := xaAirR3usSwAt(nth(0, as), b, swM, domW, idom, nb)
		w1 := xaAirR3usSwAt(nth(1, as), b, swM, domW, idom, nb)
		wm := func() any { if (w0 > w1) { return w0 }; return w1 }()
		if (wm >= 63) {
			return 64
		} else {
			return alWrap((wm + 1))
		}
	} else if (alEqual(op, "l.shl") &&
		(xaListLen(as) == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
		(xaAirVOpArg1(nth(1, as)) >= 0) &&
		(xaAirVOpArg1(nth(1, as)) <= 60)) {
		w := alWrap((xaAirR3usSwAt(nth(0, as), b, swM, domW, idom, nb) + xaAirVOpArg1(nth(1, as))))
		if (w > 64) {
			return 64
		} else {
			return w
		}
	} else {
		return 64
	}
}

// Propagate signed bit-widths across all block params and instructions.
// local
func xaAirR3usSwPass(blocks []any, b int64, nb int64, swM any, domW any, idom any, defM any, lenM any, vt any) any {
	if (b >= nb) {
		return swM
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		s1 := func() any { if (b == 0) { return swM }; return xaAirR3usSwPs(xaAirBlkParams(blk), 0, alStr(xaAirBlkName(blk)), blocks, nb, swM, domW, idom) }()
		return xaAirR3usSwPass(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirR3usSwIs(iv, 0, alLen(iv), b, s1, domW, idom, nb, defM, lenM, vt),
			domW,
			idom,
			defM,
			lenM,
			vt,
		)
	}
}

// Update `sw-m` for `i64` block params of `bname`.
// local
func xaAirR3usSwPs(ps any, j int64, bname any, blocks []any, nb int64, swM any, domW any, idom any) any {
	if (ps == nil) {
		return swM
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		w := func() any { if alEqual(alStr(xaAirVParamType(p)), "i64") { return xaAirR3usEdsMaxw(xaAirUiv2Edges(blocks, 0, nb, bname, j, nil), pn, swM, domW, idom, nb, 1, nil) }; return 64 }()
		return xaAirR3usSwPs(
			alTail(ps),
			alWrap((j + 1)),
			bname,
			blocks,
			nb,
			func() any { if (w < 64) { return alPut(swM, pn, w) }; return swM }(),
			domW,
			idom,
		)
	}
}

// Max signed width across non-self incoming edges to `pn`.
// local
func xaAirR3usEdsMaxw(eds any, pn any, swM any, domW any, idom any, nb int64, mw int64, got any) any {
	if (eds == nil) {
		if alTruthy(got) {
			return mw
		} else {
			return 64
		}
	} else if (alEq(xaAirVOpTag(alTail(alHead(eds))), alSym("var")) &&
		alEqual(xaAirVOpArg1(alTail(alHead(eds))), pn)) {
		return xaAirR3usEdsMaxw(alTail(eds), pn, swM, domW, idom, nb, mw, got)
	} else {
		w := xaAirR3usSwAt(alTail(alHead(eds)), alHead(alHead(eds)), swM, domW, idom, nb)
		return xaAirR3usEdsMaxw(
			alTail(eds),
			pn,
			swM,
			domW,
			idom,
			nb,
			func() any { if (w > mw) { return w }; return mw }(),
			true,
		)
	}
}

// Update `sw-m` for `i64` instructions in block `b`.
// local
func xaAirR3usSwIs(iv []any, i int64, n int64, b int64, swM any, domW any, idom any, nb int64, defM any, lenM any, vt any) any {
	if (i >= n) {
		return swM
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		w := func() any { if (pairp(ds) && (alTail(ds) == nil) && alEqual(alStr(xaAirVDstType(alHead(ds))), "i64")) { return xaAirR3usInstSw(ins, b, swM, domW, idom, nb, defM, lenM, vt) }; return 64 }()
		return xaAirR3usSwIs(
			iv,
			alWrap((i + 1)),
			n,
			b,
			func() any { if (w < 64) { return alPut(swM, xaAirVDstName(alHead(ds)), w) }; return swM }(),
			domW,
			idom,
			nb,
			defM,
			lenM,
			vt,
		)
	}
}

// Collect `d -> x` for every `(= d (l.shl (var x) (i 3)))` across `blocks`.
// local
func xaAirR3usShl3(blocks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR3usShl3(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirR3usShl3Is(
				xaAirBlkInsts(alVecRef(blocks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blocks, b))),
				"l.shl",
				nil,
				m,
			),
		)
	}
}

// Scan `iv[i..n)` for `(want (var x) (i 3))` (`rev` maps `x -> d`, else `d -> x`).
// local
func xaAirR3usShl3Is(iv []any, i int64, n int64, want any, rev any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		ok := (alEqual(alStr(xaAirInstOp(ins)), want) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 3}))
		return xaAirR3usShl3Is(
			iv,
			alWrap((i + 1)),
			n,
			want,
			rev,
			func() any { if alTruthy(ok) { return func() any { if alTruthy(rev) { return alPut(m, xaAirVOpArg1(nth(0, as)), xaAirVDstName(alHead(ds))) }; return alPut(m, xaAirVDstName(alHead(ds)), xaAirVOpArg1(nth(0, as))) }() }; return m }(),
		)
	}
}

// Seed entry-invariant `(l.sar v (i 3))` right after `v` in non-loop block 0 (reusing only an immediately adjacent `l.sar`).
// local
func xaAirR3usB0Seed(iv []any, i int64, n int64, defM any, vt any, tid int64, shlM any, swM any, acc any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), shlM, swM, tid}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return "" }()
		w := func() any {
			if (!alTruthy(one)) {
				return 64
			} else if (alEqual(op, "l.and") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
				m := xaAirVOpArg1(nth(1, as))
				if (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 2147483640) && (alMod(m, 8) == 0)) {
					return 29
				} else if (alEqual(m, -8) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
					ai := alGet(defM, xaAirVOpArg1(nth(0, as)))
					aas := func() any { if ((!(ai == nil)) && alEqual(alStr(xaAirInstOp(ai)), "l.sar")) { return xaAirInstArgs(ai) }; return nil }()
					s := func() any { if ((xaListLen(aas) == 2) && alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i"))) { return xaAirVOpArg1(nth(1, aas)) }; return 0 }()
					if (alTruthy(xaAirS3FixnumP(s)) && (s >= 10) && (s <= 56)) {
						return alWrap((61 - s))
					} else {
						return 64
					}
				} else {
					return 64
				}
			} else if (alEqual(op, "l.val.bits") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alTruthy(xaAirR3usB54P(dn, defM, vt))) {
				return 55
			} else {
				return 64
			}
		}()
		nx := func() any { if ((w <= 55) && (alWrap((i + 1)) < n)) { return alVecRef(iv, alWrap((i + 1))) }; return nil }()
		nxDs := func() any { if (nx == nil) { return nil }; return xaAirInstDsts(nx) }()
		adj := func() any {
			if ((!(nx == nil)) &&
				alEqual(alStr(xaAirInstOp(nx)), "l.sar") &&
				pairp(nxDs) &&
				(alTail(nxDs) == nil) &&
				alEqual(xaAirInstArgs(nx), []any{[]any{alSym("var"), dn}, []any{alSym("imm-i"), 3}})) {
				return xaAirVDstName(alHead(nxDs))
			} else {
				return nil
			}
		}()
		if (w > 55) {
			return xaAirR3usB0Seed(iv, alWrap((i + 1)), n, defM, vt, tid, shlM, swM, alCons(ins, acc))
		} else if (!(adj == nil)) {
			return xaAirR3usB0Seed(
				iv,
				alWrap((i + 1)),
				n,
				defM,
				vt,
				tid,
				alPut(shlM, dn, adj),
				alPut(swM, adj, w),
				alCons(ins, acc),
			)
		} else {
			fv := xaAirOptFreshVar("_us0_", tid, vt)
			un := alHead(fv)
			return xaAirR3usB0Seed(
				iv,
				alWrap((i + 1)),
				n,
				defM,
				alPut(vt, un, true),
				alTail(fv),
				alPut(shlM, dn, un),
				alPut(swM, un, w),
				alCons(xaAirMkInst(
					[]any{[]any{un, "i64"}},
					"l.sar",
					[]any{[]any{alSym("var"), dn}, []any{alSym("imm-i"), 3}},
					nil,
					xaAirInstSrc(ins),
					nil,
				), alCons(ins, acc)),
			)
		}
	}
}

// Unwrap `shl3`-tagged operand `op` to `(untagged-op . is-shl3-var)` when signed width at `b` is `<= maxw`.
// local
func xaAirR3usUnwrap(op any, b int64, maxw int64, shl3M any, swM any, domW any, idom any, nb int64) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		x := alGet(shl3M, xaAirVOpArg1(op))
		if ((!(x == nil)) && (xaAirR3usSwAt([]any{alSym("var"), x}, b, swM, domW, idom, nb) <= maxw)) {
			return alCons([]any{alSym("var"), x}, true)
		} else {
			return nil
		}
	} else if alEq(tg, alSym("imm-i")) {
		k8 := xaAirVOpArg1(op)
		if (numberp(k8) &&
			(!f64p(k8)) &&
			(alMod(k8, 8) == 0) &&
			(k8 >= -4611686018427387904) &&
			(k8 <= 4611686018427387903)) {
			k := alDiv(k8, 8)
			if ((maxw >= 61) || ((k >= -72057594037927936) && (k <= 72057594037927935))) {
				return alCons([]any{alSym("imm-i"), k}, nil)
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

// Rewrite `shl3`-wrapped `l.sar 3`, singleton `(range k k)` unbox, `l.and`, and compares (never emitting new `l.shl 3`).
// local
func xaAirR3usRwIs(iv []any, i int64, n int64, b int64, shl3M any, defM any, swM any, domW any, idom any, nb int64, vt any, tid int64, sm any, acc any, chg any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), sm, tid, chg}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		one := (pairp(ds) && (alTail(ds) == nil) && (xaAirInstFacts(ins) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return "" }()
		src := xaAirInstSrc(ins)
		if (alTruthy(one) &&
			alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
			v := xaAirVOpArg1(nth(0, as))
			ux := xaAirR3usUnwrap(nth(0, as), b, 61, shl3M, swM, domW, idom, nb)
			if ((!(ux == nil)) && alTruthy(alTail(ux)) && (!(alEqual(xaAirVOpArg1(alHead(ux)), dn)))) {
				return xaAirR3usRwIs(
					iv,
					alWrap((i + 1)),
					n,
					b,
					shl3M,
					defM,
					swM,
					domW,
					idom,
					nb,
					vt,
					tid,
					alPut(sm, dn, alHead(ux)),
					acc,
					true,
				)
			} else {
				di := alGet(defM, v)
				dop := func() any { if (di == nil) { return "" }; return alStr(xaAirInstOp(di)) }()
				das := func() any { if (di == nil) { return nil }; return xaAirInstArgs(di) }()
				if (alEqual(dop, "l.val.bits") &&
					pairp(das) &&
					alEq(xaAirVOpTag(alHead(das)), alSym("var")) &&
					alTruthy(func() any {
						fs := xaAirVValFacts(xaAirVOpArg1(alHead(das)), vt)
						rg := func() any { if alTruthy(xaAirVHasFactP(fs, "fix")) { return xaAirOptBwRangeFact(fs) }; return nil }()
						return alAnd(
							pairp(rg),
							func() any {
								return alAnd(alEqual(alHead(rg), alTail(rg)), func() any { return xaAirS3FixnumP(alHead(rg)) })
							},
						)
					}())) {
					return xaAirR3usRwIs(
						iv,
						alWrap((i + 1)),
						n,
						b,
						shl3M,
						defM,
						swM,
						domW,
						idom,
						nb,
						vt,
						tid,
						alPut(sm, dn, []any{
							alSym("imm-i"),
							alHead(xaAirOptBwRangeFact(xaAirVValFacts(xaAirVOpArg1(alHead(das)), vt))),
						}),
						acc,
						true,
					)
				} else if (alEqual(dop, "l.and") &&
					(xaListLen(das) == 2) &&
					alEq(xaAirVOpTag(nth(0, das)), alSym("var")) &&
					alHas(shl3M, xaAirVOpArg1(nth(0, das))) &&
					alEq(xaAirVOpTag(nth(1, das)), alSym("imm-i")) &&
					alTruthy(func() any {
						m := xaAirVOpArg1(nth(1, das))
						return (numberp(m) && (!f64p(m)) && (m >= 0) && (m <= 1152921504606846975) && (alMod(m, 8) == 0))
					}())) {
					return xaAirR3usRwIs(
						iv,
						alWrap((i + 1)),
						n,
						b,
						shl3M,
						defM,
						swM,
						domW,
						idom,
						nb,
						vt,
						tid,
						sm,
						alCons(xaAirMkInst(
							ds,
							"l.and",
							[]any{
								[]any{alSym("var"), alGet(shl3M, xaAirVOpArg1(nth(0, das)))},
								[]any{alSym("imm-i"), alDiv(xaAirVOpArg1(nth(1, das)), 8)},
							},
							nil,
							src,
							nil,
						), acc),
						true,
					)
				} else if ((alEqual(dop, "l.add") || alEqual(dop, "l.sub")) && (xaListLen(das) == 2)) {
					u0 := xaAirR3usUnwrap(nth(0, das), b, 58, shl3M, swM, domW, idom, nb)
					u1 := xaAirR3usUnwrap(nth(1, das), b, 58, shl3M, swM, domW, idom, nb)
					if ((!(u0 == nil)) && (!(u1 == nil)) && (alTruthy(alTail(u0)) || alTruthy(alTail(u1)))) {
						return xaAirR3usRwIs(
							iv,
							alWrap((i + 1)),
							n,
							b,
							shl3M,
							defM,
							swM,
							domW,
							idom,
							nb,
							vt,
							tid,
							sm,
							alCons(xaAirMkInst(ds, dop, []any{alHead(u0), alHead(u1)}, nil, src, nil), acc),
							true,
						)
					} else {
						return xaAirR3usRwIs(
							iv,
							alWrap((i + 1)),
							n,
							b,
							shl3M,
							defM,
							swM,
							domW,
							idom,
							nb,
							vt,
							tid,
							sm,
							alCons(ins, acc),
							chg,
						)
					}
				} else {
					return xaAirR3usRwIs(
						iv,
						alWrap((i + 1)),
						n,
						b,
						shl3M,
						defM,
						swM,
						domW,
						idom,
						nb,
						vt,
						tid,
						sm,
						alCons(ins, acc),
						chg,
					)
				}
			}
		} else if (alTruthy(one) &&
			(alEqual(op, "l.eq") ||
				alEqual(op, "l.ne") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.le") ||
				alEqual(op, "l.gt") ||
				alEqual(op, "l.ge")) &&
			(xaListLen(as) == 2)) {
			u0 := xaAirR3usUnwrap(nth(0, as), b, 61, shl3M, swM, domW, idom, nb)
			u1 := xaAirR3usUnwrap(nth(1, as), b, 61, shl3M, swM, domW, idom, nb)
			if ((!(u0 == nil)) && (!(u1 == nil)) && (alTruthy(alTail(u0)) || alTruthy(alTail(u1)))) {
				return xaAirR3usRwIs(
					iv,
					alWrap((i + 1)),
					n,
					b,
					shl3M,
					defM,
					swM,
					domW,
					idom,
					nb,
					vt,
					tid,
					sm,
					alCons(xaAirMkInst(ds, op, []any{alHead(u0), alHead(u1)}, nil, src, nil), acc),
					true,
				)
			} else {
				di := func() any { if ((!(u1 == nil)) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) { return alGet(defM, xaAirVOpArg1(nth(0, as))) }; return nil }()
				dop := func() any { if (di == nil) { return "" }; return alStr(xaAirInstOp(di)) }()
				das := func() any { if (di == nil) { return nil }; return xaAirInstArgs(di) }()
				a0u := func() any { if ((alEqual(dop, "l.add") || alEqual(dop, "l.sub")) && (xaListLen(das) == 2)) { return xaAirR3usUnwrap(nth(0, das), b, 58, shl3M, swM, domW, idom, nb) }; return nil }()
				a1u := func() any { if (!(a0u == nil)) { return xaAirR3usUnwrap(nth(1, das), b, 58, shl3M, swM, domW, idom, nb) }; return nil }()
				if ((!(a0u == nil)) && (!(a1u == nil)) && (alTruthy(alTail(a0u)) || alTruthy(alTail(a1u)))) {
					f1 := xaAirOptFreshVar("_us_", tid, vt)
					tn := alHead(f1)
					return xaAirR3usRwIs(
						iv,
						alWrap((i + 1)),
						n,
						b,
						shl3M,
						defM,
						swM,
						domW,
						idom,
						nb,
						alPut(vt, tn, true),
						alTail(f1),
						sm,
						alCons(xaAirMkInst(ds, op, []any{[]any{alSym("var"), tn}, alHead(u1)}, nil, src, nil), alCons(xaAirMkInst([]any{[]any{tn, "i64"}}, dop, []any{alHead(a0u), alHead(a1u)}, nil, src, nil), acc)),
						true,
					)
				} else {
					return xaAirR3usRwIs(
						iv,
						alWrap((i + 1)),
						n,
						b,
						shl3M,
						defM,
						swM,
						domW,
						idom,
						nb,
						vt,
						tid,
						sm,
						alCons(ins, acc),
						chg,
					)
				}
			}
		} else {
			return xaAirR3usRwIs(
				iv,
				alWrap((i + 1)),
				n,
				b,
				shl3M,
				defM,
				swM,
				domW,
				idom,
				nb,
				vt,
				tid,
				sm,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// Apply `xa-air-r3us-rw-is` across all blocks of `fn`.
// local
func xaAirR3usRwBlks(blocks []any, b int64, nb int64, shl3M any, defM any, swM any, domW any, idom any, vt any, tid int64, sm any, acc any, chg any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), sm, chg}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR3usRwIs(iv, 0, alLen(iv), b, shl3M, defM, swM, domW, idom, nb, vt, tid, sm, nil, nil)
		return xaAirR3usRwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			shl3M,
			defM,
			swM,
			domW,
			idom,
			vt,
			nth(2, r),
			nth(1, r),
			alCons(func() any {
				if alTruthy(nth(3, r)) {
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
			}(), acc),
			alOr(chg, func() any { return nth(3, r) }),
		)
	}
}

// Run `rem` rounds of 61-bit signed-width-aware `shl3` unwrapping.
// local
func xaAirR3usRounds(fn any, rem int64) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vt := xaAirFnValtbl(fn)
	if ((rem <= 0) || (nb < 2)) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		idom := nth(2, xaAirOptBlksPri(blocks, bi))
		pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
		defM := nth(
			0,
			xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
		)
		lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
		shl0 := xaAirR3usShl3(blocks, 0, nb, map[any]any{})
		dm0 := xaAirR3usDomw(blocks, 0, nb, bi, pc, defM, lenM, map[any]any{})
		sw0 := xaAirR3usSwPass(
			blocks,
			0,
			nb,
			xaAirR3usSwPass(blocks, 0, nb, map[any]any{}, dm0, idom, defM, lenM, vt),
			dm0,
			idom,
			defM,
			lenM,
			vt,
		)
		dm1 := xaAirR3usDomwAdd(mapKeys(dm0), dm0, defM, shl0, sw0, vt, dm0)
		sw1 := xaAirR3usSwPass(blocks, 0, nb, map[any]any{}, dm1, idom, defM, lenM, vt)
		sw3 := xaAirR3usSwPass(
			blocks,
			0,
			nb,
			xaAirR3usSwPass(blocks, 0, nb, sw1, dm1, idom, defM, lenM, vt),
			dm1,
			idom,
			defM,
			lenM,
			vt,
		)
		b0 := alVecRef(blocks, 0)
		b0iv := xaAirBlkInsts(b0)
		b0sr := func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b0), "loop-header")) { return []any{b0iv, shl0, sw3, 0} }; return xaAirR3usB0Seed(b0iv, 0, alLen(b0iv), defM, vt, 0, shl0, sw3, nil) }()
		blocks0 := func() any {
			if (alLen(nth(0, b0sr)) == alLen(b0iv)) {
				return blocks
			} else {
				return xaAirR2ApplyEdits(
					blocks,
					0,
					nb,
					alPut(map[any]any{}, 0, xaAirMkBlk(
						0,
						xaAirBlkName(b0),
						xaAirBlkParams(b0),
						nth(0, b0sr),
						xaAirBlkTerm(b0),
						xaAirBlkAttrs(b0),
					)),
					nil,
				)
			}
		}()
		r := xaAirR3usRwBlks(
			blocks0,
			0,
			nb,
			nth(1, b0sr),
			defM,
			nth(2, b0sr),
			dm1,
			idom,
			vt,
			nth(3, b0sr),
			map[any]any{},
			nil,
			nil,
		)
		if (!(alTruthy(nth(2, r)))) {
			return fn
		} else {
			b1 := nth(0, r)
			sm := nth(1, r)
			f1 := xaAirOptLCfgDce(
				xaAirOptRebuildFn(
					fn,
					func() any { if (alLen(sm) == 0) { return b1 }; return xaAirOptApplySubstBlks(b1, 0, nb, sm, nil) }(),
				),
			)
			if alTruthy(xaAirOptLoopFnOkP(f1)) {
				return xaAirR3usRounds(f1, alWrap((rem - 1)))
			} else {
				return fn
			}
		}
	}
}

// Hoist/CSE `(l.val.bits p)` strictly inside pure loop bodies `body` (never across exit calls or safepoints).
// local
func xaAirR3usHoistVbFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	bi := xaAirFnBlkidx(fn)
	if ((nb < 3) || alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		pri := xaAirOptBlksPri(blocks, bi)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if ((!(xaListLen(rpo) == nb)) || alTruthy(xaAirOptRpoHasHcaseP(rpo, blocks))) {
			return fn
		} else {
			hm := xaAirOptLicmBackedges(rpo, blocks, bi, idom, map[any]any{})
			rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			r := xaAirR3usHvbBlks(
				blocks,
				0,
				nb,
				predsM,
				hm,
				idom,
				rn,
				it,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
			)
			if (!(alTruthy(nth(3, r)))) {
				return fn
			} else {
				nfn := xaAirOptRebuildFn(
					fn,
					xaAirOptApplySubstBlks(
						xaAirR3usHvbApply(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), nil),
						0,
						nb,
						nth(1, r),
						nil,
					),
				)
				if alTruthy(xaAirOptLoopFnOkP(nfn)) {
					return nfn
				} else {
					return fn
				}
			}
		}
	}
}

// Scan pure `loop-header` blocks and collect safepoint-free hoisted/CSE'd `(l.val.bits p)` defs.
// local
func xaAirR3usHvbBlks(blocks []any, h int64, nb int64, predsM any, hm any, idom any, rn any, it any, prepM any, subM any, dropM any, chg any) any {
	if (h >= nb) {
		return []any{prepM, subM, dropM, chg}
	} else {
		blk := alVecRef(blocks, h)
		at := xaAirBlkAttrs(blk)
		backs := alGet(hm, h)
		body := func() any {
			if ((h > 0) &&
				pairp(backs) &&
				alTruthy(xaAirVHasAttrP(at, "loop-header")) &&
				(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
				(!(alHas(it, alStr(xaAirBlkName(blk))))) &&
				pairp(xaAirBlkParams(blk))) {
				return xaAirOptLicmBodyWl(backs, alPut(map[any]any{}, h, true), predsM, rn)
			} else {
				return nil
			}
		}()
		if ((body == nil) || (!(alTruthy(xaAirR3mbPureBodyP(mapKeys(body), blocks))))) {
			return xaAirR3usHvbBlks(blocks, alWrap((h + 1)), nb, predsM, hm, idom, rn, it, prepM, subM, dropM, chg)
		} else {
			r := xaAirR3usHvbPs(xaAirBlkParams(blk), h, body, blocks, nb, idom, prepM, subM, dropM, chg)
			return xaAirR3usHvbBlks(
				blocks,
				alWrap((h + 1)),
				nb,
				predsM,
				hm,
				idom,
				rn,
				it,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
			)
		}
	}
}

// Collect hoist/CSE entries for each `val (fix)` param of pure header `h` (requires `>= 1` occurrence in `body`).
// local
func xaAirR3usHvbPs(ps any, h int64, body any, blocks []any, nb int64, idom any, prepM any, subM any, dropM any, chg any) any {
	if (ps == nil) {
		return []any{prepM, subM, dropM, chg}
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		ok := alAnd(
			alEqual(alStr(xaAirVParamType(p)), "val"),
			func() any {
				return xaAirVHasFactP(xaAirVParamFacts(p), "fix")
			},
		)
		dr := func() any { if alTruthy(ok) { return xaAirR3usHvbFind(blocks, 0, nb, h, body, pn, idom, nil, nil) }; return nil }()
		ds := func() any { if (dr == nil) { return nil }; return alHead(dr) }()
		if ((ds == nil) || (!alTruthy(alTail(dr))) || ((alTail(ds) == nil) && (alHead(alHead(ds)) == h))) {
			return xaAirR3usHvbPs(alTail(ps), h, body, blocks, nb, idom, prepM, subM, dropM, chg)
		} else {
			hn := xaAirR3usHvbPick(ds, h, alHead(ds))
			kn := alHead(alTail(hn))
			hoist := (!(alHead(hn) == h))
			return xaAirR3usHvbPs(
				alTail(ps),
				h,
				body,
				blocks,
				nb,
				idom,
				func() any { if alTruthy(hoist) { return alPut(prepM, h, alCons(alTail(alTail(hn)), alGet(prepM, h))) }; return prepM }(),
				xaAirR3usHvbSubs(ds, kn, subM),
				func() any { if alTruthy(hoist) { return alPut(dropM, kn, true) }; return dropM }(),
				true,
			)
		}
	}
}

// Find `(l.val.bits pn)` defs strictly inside pure loop `body` blocks dominated by `h`, returning `(defs . any-in-body)`.
// local
func xaAirR3usHvbFind(blocks []any, b int64, nb int64, h int64, body any, pn any, idom any, acc any, inB any) any {
	if (b >= nb) {
		return alCons(acc, inB)
	} else {
		ok := alAnd(alHas(body, b), func() any { return xaAirR1DomP(h, b, idom, nb) })
		a1 := func() any {
			if alTruthy(ok) {
				return xaAirR3usHvbIs(
					xaAirBlkInsts(alVecRef(blocks, b)),
					0,
					alLen(xaAirBlkInsts(alVecRef(blocks, b))),
					b,
					pn,
					acc,
				)
			} else {
				return acc
			}
		}()
		return xaAirR3usHvbFind(
			blocks,
			alWrap((b + 1)),
			nb,
			h,
			body,
			pn,
			idom,
			a1,
			alOr(inB, func() any { return (!(alEq(a1, acc))) }),
		)
	}
}

// Scan instructions for metadata-free `(l.val.bits pn)`.
// local
func xaAirR3usHvbIs(iv []any, i int64, n int64, b int64, pn any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		hit := (alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEqual(xaAirInstArgs(ins), []any{[]any{alSym("var"), pn}}))
		return xaAirR3usHvbIs(
			iv,
			alWrap((i + 1)),
			n,
			b,
			pn,
			func() any { if alTruthy(hit) { return alCons(alCons(b, alCons(xaAirVDstName(alHead(ds)), ins)), acc) }; return acc }(),
		)
	}
}

// Pick `h`'s earliest `(l.val.bits p)` def if present (last match in `ds` since `hvb-is` prepends), else `best`.
// local
func xaAirR3usHvbPick(ds any, h int64, best any) any {
	if (ds == nil) {
		return best
	} else if (alHead(alHead(ds)) == h) {
		return xaAirR3usHvbPick(alTail(ds), h, alHead(ds))
	} else {
		return xaAirR3usHvbPick(alTail(ds), h, best)
	}
}

// Map redundant `(l.val.bits p)` dsts in `ds` to `kn`.
// local
func xaAirR3usHvbSubs(ds any, kn any, subM any) any {
	if (ds == nil) {
		return subM
	} else {
		dn := alHead(alTail(alHead(ds)))
		return xaAirR3usHvbSubs(
			alTail(ds),
			kn,
			func() any { if alEqual(dn, kn) { return subM }; return alPut(subM, dn, []any{alSym("var"), kn}) }(),
		)
	}
}

// Apply hoisted/CSE'd `(l.val.bits p)` edits across `blocks`.
// local
func xaAirR3usHvbApply(blocks []any, b int64, nb int64, prepM any, subM any, dropM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		pr := alGet(prepM, b)
		kept := xaAirR3usHvbFlt(iv, 0, alLen(iv), subM, dropM, nil)
		return xaAirR3usHvbApply(
			blocks,
			alWrap((b + 1)),
			nb,
			prepM,
			subM,
			dropM,
			alCons(xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirListToVec(func() any { if (pr == nil) { return kept }; return xaAppendFast(reverse(pr), kept) }()),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Filter out hoisted or CSE'd `(l.val.bits p)` instructions.
// local
func xaAirR3usHvbFlt(iv []any, i int64, n int64, subM any, dropM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return "" }()
		return xaAirR3usHvbFlt(
			iv,
			alWrap((i + 1)),
			n,
			subM,
			dropM,
			func() any { if (alHas(subM, dn) || alHas(dropM, dn)) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Public Pass 1 entry: safepoint-free `l.val.bits` hoist, multi-latch `uiv2` (skipping `call.rt` rebox `uiv2xv_`), and `shl3` unwrap.
func xaAirOptR3MlUnboxIvFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f1 := xaAirR3usHoistVbFn(fn)
		f2a := alHead(xaAirOptUiv2FnEx(f1))
		f2 := func() any {
			if (alEq(f2a, f1) ||
				(xaAirR3mlScanBlks(xaAirFnBlocks(f2a), 0, alLen(xaAirFnBlocks(f2a)), alSym("uivx"), 0) > 0)) {
				return f1
			} else {
				return f2a
			}
		}()
		return xaAirR3usRounds(func() any { if alEq(f2, f1) { return f1 }; return xaAirOptLFnCore(f2) }(), 3)
	}
}

// Shared cold-marker + preheader replacement for `r3ss-peel-entry` and `r3mb-ver`.
// local
func xaAirR3mlMarkCold(blocks []any, b int64, nb int64, h int64, flag any, pre int64, npre any, dset any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		cat1 := func() any { if alTruthy(xaAirVHasAttrP(at, "cold")) { return at }; return alCons("cold", at) }()
		nbk := func() any {
			if (b == pre) {
				return npre
			} else if (b == h) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirBlkTerm(blk),
					alCons(flag, cat1),
				)
			} else if alHas(dset, b) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirBlkTerm(blk),
					cat1,
				)
			} else {
				return blk
			}
		}()
		return xaAirR3mlMarkCold(blocks, alWrap((b + 1)), nb, h, flag, pre, npre, dset, alCons(nbk, acc))
	}
}

// Shared `dset` cloner for `r3ss-peel-entry` (`sp = nil`) and `r3mb-ver` (folds strictly inside `body`).
// local
func xaAirR3mlClone(bids any, h int64, flag any, blocks []any, vren any, bsetN any, sfx any, sp any, body any, idom any, nb int64, defM any, acc any) any {
	if (bids == nil) {
		return reverse(acc)
	} else {
		b := alHead(bids)
		blk := alVecRef(blocks, b)
		iv0 := xaAirBlkInsts(blk)
		iv1 := func() any { if ((!(sp == nil)) && alHas(body, b)) { return xaAirR3mbFoldIs(iv0, 0, alLen(iv0), b, sp, idom, nb, defM, nil) }; return iv0 }()
		nis := xaAirR2uRenInsts(iv1, 0, alLen(iv1), vren, bsetN, "", "", sfx, nil)
		nps := xaAirR2uRenDsts(xaAirBlkParams(blk), vren, nil)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		nat := func() any { if (b == h) { return alCons(flag, xaAirBlkAttrs(blk)) }; return xaAirBlkAttrs(blk) }()
		return xaAirR3mlClone(
			alTail(bids),
			h,
			flag,
			blocks,
			vren,
			bsetN,
			sfx,
			sp,
			body,
			idom,
			nb,
			defM,
			alCons(xaAirMkBlk(-1, alCat(alStr(xaAirBlkName(blk)), sfx), nps, nis, ntm, nat), acc),
		)
	}
}

// Drop block params whose non-self incoming edges all carry the same dominating operand.
// local
func xaAirR3ssElimInv(fn any, rem int64) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	bi := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	if ((rem <= 0) || (nb < 3)) {
		return fn
	} else {
		idom := nth(2, xaAirOptBlksPri(blocks, bi))
		it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		frefs := xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
		f1 := xaAirR3ssEiScan(fn, blocks, 1, nb, idom, it, frefs, vt)
		if alEq(f1, fn) {
			return fn
		} else {
			return xaAirR3ssElimInv(f1, alWrap((rem - 1)))
		}
	}
}

// Scan blocks `b..nb-1` for invariant block params and substitute them out.
// local
func xaAirR3ssEiScan(fn any, blocks []any, b int64, nb int64, idom any, it any, frefs any, vt any) any {
	if (b >= nb) {
		return fn
	} else {
		blk := alVecRef(blocks, b)
		bn := alStr(xaAirBlkName(blk))
		ps := xaAirBlkParams(blk)
		at := xaAirBlkAttrs(blk)
		if ((ps == nil) || alTruthy(xaAirVHasAttrP(at, "handler")) || alHas(it, bn)) {
			return xaAirR3ssEiScan(fn, blocks, alWrap((b + 1)), nb, idom, it, frefs, vt)
		} else {
			r := xaAirR3ssEiPart(ps, 0, b, bn, blocks, nb, idom, frefs, vt, map[any]any{}, map[any]any{}, nil)
			if (alLen(nth(0, r)) == 0) {
				return xaAirR3ssEiScan(fn, blocks, alWrap((b + 1)), nb, idom, it, frefs, vt)
			} else {
				nbk := xaAirMkBlk(b, xaAirBlkName(blk), nth(2, r), xaAirBlkInsts(blk), xaAirBlkTerm(blk), at)
				b1 := xaAirR3ssDropEdges(
					xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, b, nbk), nil),
					0,
					nb,
					bn,
					nth(0, r),
					nil,
				)
				nfn := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirOptApplySubstBlks(b1, 0, nb, nth(1, r), nil)))
				if alTruthy(xaAirOptLoopFnOkP(nfn)) {
					return nfn
				} else {
					return xaAirR3ssEiScan(fn, blocks, alWrap((b + 1)), nb, idom, it, frefs, vt)
				}
			}
		}
	}
}

// Partition `ps` into `(list drop-idx-m sub-m kept-ps)`.
// local
func xaAirR3ssEiPart(ps any, j int64, b int64, bn any, blocks []any, nb int64, idom any, frefs any, vt any, dm any, sm any, kept any) any {
	if (ps == nil) {
		return []any{dm, sm, reverse(kept)}
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		v := func() any { if alHas(frefs, pn) { return nil }; return xaAirR3ssEiSame(xaAirUiv2Edges(blocks, 0, nb, bn, j, nil), pn, nil) }()
		ok := alAnd(
			(!(v == nil)),
			func() any {
				return alOr(
					alEq(xaAirVOpTag(v), alSym("imm-i")),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(v), alSym("var")),
							func() any {
								return func() any {
									db := nth(3, xaAirVValEntry(xaAirVOpArg1(v), vt))
									return alAnd(
										(!(db == nil)),
										func() any {
											return alOr(
												(db < 0),
												func() any {
													return alAnd((!(db == b)), func() any { return xaAirR1DomP(db, b, idom, nb) })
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
		return xaAirR3ssEiPart(
			alTail(ps),
			alWrap((j + 1)),
			b,
			bn,
			blocks,
			nb,
			idom,
			frefs,
			vt,
			func() any { if alTruthy(ok) { return alPut(dm, j, true) }; return dm }(),
			func() any { if alTruthy(ok) { return alPut(sm, pn, v) }; return sm }(),
			func() any { if alTruthy(ok) { return kept }; return alCons(p, kept) }(),
		)
	}
}

// Return the single non-self operand shared by all edges in `eds`, or nil.
// local
func xaAirR3ssEiSame(eds any, pn any, cur any) any {
	if (eds == nil) {
		return cur
	} else {
		a := alTail(alHead(eds))
		if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pn)) {
			return xaAirR3ssEiSame(alTail(eds), pn, cur)
		} else if ((cur == nil) || alEqual(a, cur)) {
			return xaAirR3ssEiSame(alTail(eds), pn, a)
		} else {
			return nil
		}
	}
}

// Drop arg indices in `dm` from every `blk-ref` to `bn`.
// local
func xaAirR3ssDropEdges(blocks []any, b int64, nb int64, bn any, dm any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR3ssDropOps(xaAirTermArgs(tm), bn, dm, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR3ssDropEdges(
			blocks,
			alWrap((b + 1)),
			nb,
			bn,
			dm,
			alCons(xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				ntm,
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Rewrite `blk-ref`/`sw-arm` args targeting `bn` by dropping indices in `dm`.
// local
func xaAirR3ssDropOps(ops any, bn any, dm any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		no := func() any {
			if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), bn)) {
				return []any{alSym("blk-ref"), xaAirVOpArg1(o), xaAirR3ssFlt(nth(2, o), 0, dm, true, nil)}
			} else if (alEq(tg, alSym("sw-arm")) && alEqual(alStr(xaAirVOpArg1(nth(2, o))), bn)) {
				return []any{
					alSym("sw-arm"),
					nth(1, o),
					[]any{
						alSym("blk-ref"),
						xaAirVOpArg1(nth(2, o)),
						xaAirR3ssFlt(nth(2, nth(2, o)), 0, dm, true, nil),
					},
				}
			} else {
				return o
			}
		}()
		return xaAirR3ssDropOps(alTail(ops), bn, dm, alCons(no, acc))
	}
}

// Keep elements of `xs` where `(has m j)` matches `(not neg)`.
// local
func xaAirR3ssFlt(xs any, j int64, m any, neg any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirR3ssFlt(
			alTail(xs),
			alWrap((j + 1)),
			m,
			neg,
			func() any { if alTruthy(func() any { if alTruthy(neg) { return (!(alHas(m, j))) }; return alHas(m, j) }()) { return alCons(alHead(xs), acc) }; return acc }(),
		)
	}
}

// Map `H`'s param names to indices (nil if any param is referenced in a fact).
// local
func xaAirR3ssPidx(ps any, j int64, frefs any, m any) any {
	if (ps == nil) {
		return m
	} else {
		pn := xaAirVParamName(alHead(ps))
		if alHas(frefs, pn) {
			return nil
		} else {
			return xaAirR3ssPidx(alTail(ps), alWrap((j + 1)), frefs, alPut(m, pn, j))
		}
	}
}

// Verify every use of `p-idx` keys outside `h` lies in `dom_t` or `dom_f`, returning `(lt-m . lf-m)` or nil.
// local
func xaAirR3ssChkUses(blocks []any, b int64, nb int64, h int64, pIdx any, dt any, df any, lt any, lf any) any {
	if (b >= nb) {
		return alCons(lt, lf)
	} else if (b == h) {
		return xaAirR3ssChkUses(blocks, alWrap((b + 1)), nb, h, pIdx, dt, df, lt, lf)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r1 := xaAirR3ssCuIs(iv, 0, alLen(iv), pIdx, alHas(dt, b), alHas(df, b), lt, lf)
		r2 := func() any { if ((r1 == nil) || (tm == nil)) { return r1 }; return xaAirR3ssCuOps(xaAirTermArgs(tm), pIdx, alHas(dt, b), alHas(df, b), alHead(r1), alTail(r1)) }()
		if (r2 == nil) {
			return nil
		} else {
			return xaAirR3ssChkUses(blocks, alWrap((b + 1)), nb, h, pIdx, dt, df, alHead(r2), alTail(r2))
		}
	}
}

// Check instruction args in one block for `xa-air-r3ss-chk-uses`.
// local
func xaAirR3ssCuIs(iv []any, i int64, n int64, pIdx any, inT any, inF any, lt any, lf any) any {
	if (i >= n) {
		return alCons(lt, lf)
	} else {
		r := xaAirR3ssCuOps(xaAirInstArgs(alVecRef(iv, i)), pIdx, inT, inF, lt, lf)
		if (r == nil) {
			return nil
		} else {
			return xaAirR3ssCuIs(iv, alWrap((i + 1)), n, pIdx, inT, inF, alHead(r), alTail(r))
		}
	}
}

// Record `lt`/`lf` liveness of `p-idx` keys across operand list `ops`.
// local
func xaAirR3ssCuOps(ops any, pIdx any, inT any, inF any, lt any, lf any) any {
	if (ops == nil) {
		return alCons(lt, lf)
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			idx := alGet(pIdx, xaAirVOpArg1(o))
			if ((idx == nil) || (idx < 0)) {
				if ((!(idx == nil)) && (!alTruthy(inT)) && (!alTruthy(inF))) {
					return nil
				} else {
					return xaAirR3ssCuOps(alTail(ops), pIdx, inT, inF, lt, lf)
				}
			} else if ((!alTruthy(inT)) && (!alTruthy(inF))) {
				return nil
			} else {
				return xaAirR3ssCuOps(
					alTail(ops),
					pIdx,
					inT,
					inF,
					func() any { if alTruthy(inT) { return alPut(lt, idx, true) }; return lt }(),
					func() any { if alTruthy(inF) { return alPut(lf, idx, true) }; return lf }(),
				)
			}
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR3ssCuOps(xaAppendFast(nth(2, o), alTail(ops)), pIdx, inT, inF, lt, lf)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR3ssCuOps(alCons(nth(2, o), alTail(ops)), pIdx, inT, inF, lt, lf)
		} else {
			return xaAirR3ssCuOps(alTail(ops), pIdx, inT, inF, lt, lf)
		}
	}
}

// Build renamed params + subst-map for one split arm (`lm`).
// local
func xaAirR3ssMkArmPs(hps any, j int64, lm any, sfx any, vt any, ps any, sm any) any {
	if (hps == nil) {
		return alCons(reverse(ps), sm)
	} else if (!(alHas(lm, j))) {
		return xaAirR3ssMkArmPs(alTail(hps), alWrap((j + 1)), lm, sfx, vt, ps, sm)
	} else {
		p := alHead(hps)
		pn := xaAirVParamName(p)
		nn := xaAirOptLoopFreshBlk(alCat(pn, sfx), "", j, vt, map[any]any{})
		return xaAirR3ssMkArmPs(
			alTail(hps),
			alWrap((j + 1)),
			lm,
			sfx,
			alPut(vt, nn, true),
			alCons([]any{nn, xaAirVParamType(p), xaAirVParamFacts(p)}, ps),
			alPut(sm, pn, []any{alSym("var"), nn}),
		)
	}
}

// Static arm `'t`, `'f`, or `'u` for edge from `pb` passing `arg` to dispatch `(cmp pd k)`.
// local
func xaAirR3ssEdgeDir(arg any, pb int64, cmp any, pd any, k any, dt any, df any, defM any, swM any, dm any, idom any, nb int64) any {
	if (alEq(xaAirVOpTag(arg), alSym("imm-i")) && alTruthy(xaAirS3FixnumP(xaAirVOpArg1(arg)))) {
		v := xaAirVOpArg1(arg)
		if alTruthy(func() any {
			if alEqual(cmp, "l.eq") {
				return (v == k)
			} else if alEqual(cmp, "l.ne") {
				return (!(v == k))
			} else if alEqual(cmp, "l.lt") {
				return (v < k)
			} else if alEqual(cmp, "l.le") {
				return (v <= k)
			} else if alEqual(cmp, "l.gt") {
				return (v > k)
			} else if alEqual(cmp, "l.ge") {
				return (v >= k)
			} else {
				return nil
			}
		}()) {
			return true
		} else {
			return alSym("f")
		}
	} else if (alEq(xaAirVOpTag(arg), alSym("var")) && alEqual(xaAirVOpArg1(arg), pd)) {
		if alHas(dt, pb) {
			return true
		} else if alHas(df, pb) {
			return alSym("f")
		} else {
			return alSym("u")
		}
	} else if (alEq(xaAirVOpTag(arg), alSym("var")) &&
		(xaAirR3usSwAt([]any{alSym("var"), pd}, pb, swM, dm, idom, nb) <= 61)) {
		ins := alGet(defM, xaAirVOpArg1(arg))
		iop := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		d := func() any {
			if ((alEqual(iop, "l.add") || alEqual(iop, "l.sub")) &&
				(xaListLen(as) == 2) &&
				alEqual(nth(0, as), []any{alSym("var"), pd}) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) >= -16) &&
				(xaAirVOpArg1(nth(1, as)) <= 16)) {
				if alEqual(iop, "l.sub") {
					return alWrap((0 - xaAirVOpArg1(nth(1, as))))
				} else {
					return xaAirVOpArg1(nth(1, as))
				}
			} else {
				return 0
			}
		}()
		if ((d > 0) && alHas(dt, pb) && (alEqual(cmp, "l.gt") || alEqual(cmp, "l.ge"))) {
			return true
		} else if ((d > 0) && alHas(df, pb) && (alEqual(cmp, "l.lt") || alEqual(cmp, "l.le"))) {
			return alSym("f")
		} else if ((d < 0) && alHas(dt, pb) && (alEqual(cmp, "l.lt") || alEqual(cmp, "l.le"))) {
			return true
		} else if ((d < 0) && alHas(df, pb) && (alEqual(cmp, "l.gt") || alEqual(cmp, "l.ge"))) {
			return alSym("f")
		} else {
			return alSym("u")
		}
	} else {
		return alSym("u")
	}
}

// Redirect one `blk-ref` targeting `H` in block `pb`, returning `(list new-op ht-ed hf-ed)`.
// local
func xaAirR3ssRwOne(o any, pb int64, st any, htEd any, hfEd any) any {
	if (alEq(xaAirVOpTag(o), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(o)), alVecRef(st, 1))) {
		as := nth(2, o)
		dir := xaAirR3ssEdgeDir(
			nth(alVecRef(st, 6), as),
			pb,
			alVecRef(st, 7),
			alVecRef(st, 8),
			alVecRef(st, 9),
			alVecRef(st, 10),
			alVecRef(st, 11),
			alVecRef(st, 18),
			alVecRef(st, 19),
			alVecRef(st, 20),
			alVecRef(st, 21),
			alVecRef(st, 22),
		)
		if alEq(dir, true) {
			return []any{
				[]any{alSym("blk-ref"), alVecRef(st, 3), xaAirR3ssFlt(as, 0, alVecRef(st, 12), nil, nil)},
				true,
				hfEd,
			}
		} else if alEq(dir, alSym("f")) {
			return []any{
				[]any{alSym("blk-ref"), alVecRef(st, 5), xaAirR3ssFlt(as, 0, alVecRef(st, 13), nil, nil)},
				htEd,
				true,
			}
		} else {
			return []any{o, htEd, hfEd}
		}
	} else {
		return []any{o, htEd, hfEd}
	}
}

// Redirect `blk-ref` edges to `H` in block `pb`, returning `(list ops ht-ed hf-ed)`.
// local
func xaAirR3ssRwOps(ops any, pb int64, st any, htEd any, hfEd any, acc any) any {
	if (ops == nil) {
		return []any{reverse(acc), htEd, hfEd}
	} else {
		o := alHead(ops)
		r := func() any {
			if alEq(xaAirVOpTag(o), alSym("sw-arm")) {
				r1 := xaAirR3ssRwOne(nth(2, o), pb, st, htEd, hfEd)
				return []any{[]any{alSym("sw-arm"), nth(1, o), nth(0, r1)}, nth(1, r1), nth(2, r1)}
			} else {
				return xaAirR3ssRwOne(o, pb, st, htEd, hfEd)
			}
		}()
		return xaAirR3ssRwOps(alTail(ops), pb, st, nth(1, r), nth(2, r), alCons(nth(0, r), acc))
	}
}

// True when prefix insts `iv[i..end)` are pure metadata-free scalar ops not in `frefs`/`skip`.
// local
func xaAirR3ssPfxOk(iv []any, i int64, end int64, frefs any, skip any) any {
	if (i >= end) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(!(alHas(frefs, xaAirVDstName(alHead(ds))))) &&
			(!(alEqual(xaAirVDstName(alHead(ds)), skip))) &&
			(alEqual(op, "l.shl") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.and") ||
				alEqual(op, "l.or") ||
				alEqual(op, "l.xor") ||
				alEqual(op, "l.add") ||
				alEqual(op, "l.sub") ||
				alEqual(op, "l.val.bits"))) {
			return xaAirR3ssPfxOk(iv, alWrap((i + 1)), end, frefs, skip)
		} else {
			return nil
		}
	}
}

// Clone prefix insts `iv[i..end)` with fresh dsts for one split arm, updating `sm`.
// local
func xaAirR3ssClonePfx(iv []any, i int64, end int64, sfx any, vt any, sm any, acc any) any {
	if (i >= end) {
		return alCons(reverse(acc), sm)
	} else {
		ins := alVecRef(iv, i)
		d0 := alHead(xaAirInstDsts(ins))
		dn := xaAirVDstName(d0)
		ndn := xaAirOptLoopFreshBlk(alCat(dn, sfx), "", i, vt, map[any]any{})
		return xaAirR3ssClonePfx(
			iv,
			alWrap((i + 1)),
			end,
			sfx,
			alPut(vt, ndn, true),
			alPut(sm, dn, []any{alSym("var"), ndn}),
			alCons(xaAirMkInst(
				[]any{[]any{ndn, xaAirVDstType(d0)}},
				xaAirInstOp(ins),
				xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil),
				nil,
				xaAirInstSrc(ins),
				nil,
			), acc),
		)
	}
}

// Add prefix dsts (`-1`) into `p-idx` or mark prefix-referenced header params live in `m`.
// local
func xaAirR3ssPfxScan(iv []any, i int64, end int64, pIdx any, mode any, m any) any {
	if (i >= end) {
		return m
	} else {
		return xaAirR3ssPfxScan(
			iv,
			alWrap((i + 1)),
			end,
			pIdx,
			mode,
			func() any { if alEq(mode, alSym("idx")) { return alPut(m, xaAirVDstName(alHead(xaAirInstDsts(alVecRef(iv, i)))), -1) }; return alHead(xaAirR3ssCuOps(xaAirInstArgs(alVecRef(iv, i)), pIdx, true, nil, m, m)) }(),
		)
	}
}

// Rewrite all blocks for one dispatch state-split of header `h`.
// local
func xaAirR3ssRwBlks(blocks []any, b int64, nb int64, st any, htEd any, hfEd any, acc any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), htEd, hfEd}
	} else {
		blk := alVecRef(blocks, b)
		iv0 := xaAirBlkInsts(blk)
		tm0 := xaAirBlkTerm(blk)
		h := alVecRef(st, 0)
		bt := alVecRef(st, 2)
		bf := alVecRef(st, 4)
		lsm := func() any {
			if alHas(alVecRef(st, 10), b) {
				return alVecRef(st, 16)
			} else if alHas(alVecRef(st, 11), b) {
				return alVecRef(st, 17)
			} else {
				return nil
			}
		}()
		iv0b := func() any {
			if (b == h) {
				return xaAirListToVec([]any{alVecRef(iv0, alWrap((alLen(iv0) - 1)))})
			} else if ((b == bt) && pairp(alVecRef(st, 23))) {
				return xaAirListToVec(xaAppendFast(alVecRef(st, 23), reverse(xaAirOptGvnPrefix(iv0, 0, alLen(iv0), nil))))
			} else if ((b == bf) && pairp(alVecRef(st, 24))) {
				return xaAirListToVec(xaAppendFast(alVecRef(st, 24), reverse(xaAirOptGvnPrefix(iv0, 0, alLen(iv0), nil))))
			} else {
				return iv0
			}
		}()
		iv1 := func() any { if (lsm == nil) { return iv0b }; return xaAirOptSubstInstsIfChanged(iv0b, 0, alLen(iv0b), lsm) }()
		tm1 := func() any { if ((tm0 == nil) || (lsm == nil)) { return tm0 }; return xaAirOptSubstTerm(tm0, lsm) }()
		tr := func() any {
			if (b == h) {
				hvs := xaAirOptLoopParamVars(xaAirBlkParams(blk), nil)
				return []any{
					xaAirMkTerm(
						"br",
						[]any{
							alHead(xaAirTermArgs(tm0)),
							[]any{alSym("blk-ref"), alVecRef(st, 3), xaAirR3ssFlt(hvs, 0, alVecRef(st, 12), nil, nil)},
							[]any{alSym("blk-ref"), alVecRef(st, 5), xaAirR3ssFlt(hvs, 0, alVecRef(st, 13), nil, nil)},
						},
						xaAirTermSrc(tm0),
						xaAirTermAttrs(tm0),
					),
					htEd,
					hfEd,
				}
			} else if (tm1 == nil) {
				return []any{nil, htEd, hfEd}
			} else {
				rr := xaAirR3ssRwOps(xaAirTermArgs(tm1), b, st, htEd, hfEd, nil)
				return []any{
					xaAirMkTerm(xaAirTermOp(tm1), nth(0, rr), xaAirTermSrc(tm1), xaAirTermAttrs(tm1)),
					nth(1, rr),
					nth(2, rr),
				}
			}
		}()
		nps := func() any {
			if (b == bt) {
				return alVecRef(st, 14)
			} else if (b == bf) {
				return alVecRef(st, 15)
			} else {
				return xaAirBlkParams(blk)
			}
		}()
		at0 := xaAirBlkAttrs(blk)
		nat := func() any { if (((b == bt) || (b == bf)) && (!(alTruthy(xaAirVHasAttrP(at0, "loop-header"))))) { return alCons("loop-header", at0) }; return at0 }()
		return xaAirR3ssRwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			st,
			nth(1, tr),
			nth(2, tr),
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nps, iv1, nth(0, tr), nat), acc),
		)
	}
}

// Strip `"loop-header"` from split arms that received zero redirected edges.
// local
func xaAirR3ssFixLh(blocks []any, bt int64, htEd any, bf int64, hfEd any) any {
	e0 := func() any {
		if alTruthy(htEd) {
			return map[any]any{}
		} else {
			bk := alVecRef(blocks, bt)
			return alPut(map[any]any{}, bt, xaAirMkBlk(
				bt,
				xaAirBlkName(bk),
				xaAirBlkParams(bk),
				xaAirBlkInsts(bk),
				xaAirBlkTerm(bk),
				xaAirR3ssRmLh(xaAirBlkAttrs(bk), nil),
			))
		}
	}()
	e1 := func() any {
		if alTruthy(hfEd) {
			return e0
		} else {
			bk := alVecRef(blocks, bf)
			return alPut(e0, bf, xaAirMkBlk(
				bf,
				xaAirBlkName(bk),
				xaAirBlkParams(bk),
				xaAirBlkInsts(bk),
				xaAirBlkTerm(bk),
				xaAirR3ssRmLh(xaAirBlkAttrs(bk), nil),
			))
		}
	}()
	if (alLen(e1) == 0) {
		return blocks
	} else {
		return xaAirR2ApplyEdits(blocks, 0, alLen(blocks), e1, nil)
	}
}

// Remove `"loop-header"` from an attribute list.
// local
func xaAirR3ssRmLh(at any, acc any) any {
	if (at == nil) {
		return reverse(acc)
	} else if alEqual(alHead(at), "loop-header") {
		return xaAirR3ssRmLh(alTail(at), acc)
	} else {
		return xaAirR3ssRmLh(alTail(at), alCons(alHead(at), acc))
	}
}

// Count back-edges in `eds` passing constant `(i k)`.
// local
func xaAirR3ssCntEqT(eds any, body any, k any, nt int64) int64 {
	if (eds == nil) {
		return nt
	} else {
		e := alHead(eds)
		return xaAirR3ssCntEqT(
			alTail(eds),
			body,
			k,
			func() any {
				if (alHas(body, alHead(e)) &&
					alEq(xaAirVOpTag(alTail(e)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(alTail(e)), k)) {
					return alWrap((nt + 1))
				} else {
					return nt
				}
			}(),
		)
	}
}

// Preheader dispatch specialization for unknown-entry `pre -> H` when `>= 2` back-edges pass `(i k)`.
// local
func xaAirR3ssPeelEntry(fn any, blocks []any, nb int64, h int64, hnm any, dp int64, k any, predsM any, hm any, bi any, idom any, rn any, it any, vt any) any {
	hb := alVecRef(blocks, h)
	hat := xaAirBlkAttrs(hb)
	fat := xaAirFnAttrs(fn)
	body := xaAirOptLicmBodyWl(alGet(hm, h), alPut(map[any]any{}, h, true), predsM, rn)
	outs := xaAirOptLicmOutsidePreds(alGet(predsM, h), body, nil)
	pre := func() any {
		if (pairp(outs) &&
			(alTail(outs) == nil) &&
			(!(alHead(outs) == h)) &&
			(!(alTruthy(xaAirVHasAttrP(hat, "r3ss-peeled")))) &&
			(!(alTruthy(xaAirVHasAttrP(hat, "cold")))) &&
			(!(alTruthy(xaAirVHasAttrP(fat, "opt-size")))) &&
			(!(alTruthy(xaAirVHasAttrP(fat, "wproof-body")))) &&
			(nb <= 800)) {
			return alHead(outs)
		} else {
			return -1
		}
	}()
	preEa := func() any { if (pre >= 0) { return xaAirOptLoopEdgeArgs(alVecRef(blocks, pre), hnm) }; return alSym("no") }()
	need := ((pre >= 0) &&
		pairp(preEa) &&
		(!(nth(dp, preEa) == nil)) &&
		(!(alEq(xaAirVOpTag(nth(dp, preEa)), alSym("imm-i")))) &&
		(xaAirR3ssCntEqT(xaAirUiv2Edges(blocks, 0, nb, hnm, dp, nil), body, k, 0) >= 2))
	dsr := func() any { if alTruthy(need) { return xaAirR3wgDomSet(blocks, 0, nb, h, idom, it, map[any]any{}, 0) }; return nil }()
	dset := func() any { if ((!(dsr == nil)) && (alTail(dsr) <= 500)) { return alHead(dsr) }; return nil }()
	dks := func() any { if (dset == nil) { return nil }; return mapKeys(dset) }()
	db := func() any { if (dset == nil) { return nil }; return xaAirR3wgDset(dks, -1, 0, blocks, map[any]any{}, map[any]any{}) }()
	ok := alAnd(
		(!(db == nil)),
		func() any {
			return alAnd(
				xaAirR2uNoEsc(blocks, 0, nb, dset, alHead(db)),
				func() any {
					return xaAirR2uFactsCleanP(fn, blocks, alHead(db))
				},
			)
		},
	)
	if (!alTruthy(ok)) {
		return nil
	} else {
		sfx := xaAirR2PickSfx("_sp", mapKeys(alHead(db)), mapKeys(alTail(db)), vt, bi, 0)
		vren := xaAirR2uBuildVren(mapKeys(alHead(db)), sfx, map[any]any{})
		dpNm := xaAirOptLoopFreshBlk(alCat(hnm, "_spd"), "", h, bi, map[any]any{})
		dps := alHead(xaAirR3ssMkArmPs(
			xaAirBlkParams(hb),
			0,
			xaAirR3mbAllSlots(xaAirBlkParams(hb), 0, map[any]any{}),
			"_sdp",
			vt,
			nil,
			map[any]any{},
		))
		dpvs := xaAirOptLoopParamVars(dps, nil)
		cnm := alHead(xaAirOptFreshVar("_spc_", 0, vt))
		dblk := xaAirMkBlk(
			-1,
			dpNm,
			dps,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{cnm, "b1"}},
						"l.eq",
						[]any{nth(dp, dpvs), []any{alSym("imm-i"), k}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), cnm},
					[]any{
						alSym("blk-ref"),
						alCat(hnm, sfx),
						xaAirUivSetNth(dpvs, dp, []any{alSym("imm-i"), k}, nil),
					},
					[]any{alSym("blk-ref"), hnm, dpvs},
				},
				nil,
				nil,
			),
			nil,
		)
		fblks := xaAirR3mlClone(
			dks,
			h,
			"r3ss-peeled",
			blocks,
			vren,
			alTail(db),
			sfx,
			nil,
			nil,
			nil,
			nb,
			nil,
			nil,
		)
		npre := xaAirOptLoopRetarget(alVecRef(blocks, pre), alPut(map[any]any{}, hnm, dpNm), nil, nil)
		f1 := xaAirOptLFnCore(
			xaAirOptRebuildFn(
				fn,
				xaAirOptLAppendBlks(
					xaAirR3mlMarkCold(blocks, 0, nb, h, "r3ss-peeled", pre, npre, dset, nil),
					0,
					nb,
					alCons(dblk, fblks),
					nil,
				),
			),
		)
		if alTruthy(xaAirOptLoopFnOkP(f1)) {
			return f1
		} else {
			return nil
		}
	}
}

// Try state-splitting the first eligible dispatch loop-header in `hdrs`.
// local
func xaAirR3ssScan(hdrs any, fn any, blocks []any, nb int64, predsM any, hm any, bi any, idom any, pc any, rn any, it any, frefs any, defM any, ucntM any, swM any, dm any, vt any) any {
	if (hdrs == nil) {
		return nil
	} else {
		h := alHead(hdrs)
		hb := alVecRef(blocks, h)
		hat := xaAirBlkAttrs(hb)
		hnm := alStr(xaAirBlkName(hb))
		his := xaAirBlkInsts(hb)
		ni := alLen(his)
		htm := xaAirBlkTerm(hb)
		hps := xaAirBlkParams(hb)
		ok0 := alAnd(
			(h > 0),
			func() any {
				return alAnd(
					xaAirVHasAttrP(hat, "loop-header"),
					func() any {
						return ((!(alTruthy(xaAirVHasAttrP(hat, "lv-bce-fh")))) &&
							(!(alTruthy(xaAirVHasAttrP(hat, "handler")))) &&
							(!(alTruthy(xaAirVHasAttrP(hat, "cold")))) &&
							(!(alHas(it, hnm))) &&
							(ni >= 1) &&
							(ni <= 5) &&
							pairp(hps) &&
							(!(htm == nil)) &&
							alEqual(alStr(xaAirTermOp(htm)), "br") &&
							(xaAirTermAttrs(htm) == nil))
					},
				)
			},
		)
		if (!alTruthy(ok0)) {
			return xaAirR3ssScan(
				alTail(hdrs),
				fn,
				blocks,
				nb,
				predsM,
				hm,
				bi,
				idom,
				pc,
				rn,
				it,
				frefs,
				defM,
				ucntM,
				swM,
				dm,
				vt,
			)
		} else {
			ci := alVecRef(his, alWrap((ni - 1)))
			cmp := alStr(xaAirInstOp(ci))
			cas := xaAirInstArgs(ci)
			cds := xaAirInstDsts(ci)
			tas := xaAirTermArgs(htm)
			pIdx0 := xaAirR3ssPidx(hps, 0, frefs, map[any]any{})
			ok1 := alAnd(
				(!(pIdx0 == nil)),
				func() any {
					return alAnd(
						pairp(cds),
						func() any {
							return alAnd(
								(alTail(cds) == nil),
								func() any {
									return alAnd(
										alEqual(alGet(ucntM, xaAirVDstName(alHead(cds))), 1),
										func() any {
											return alAnd(
												(alEqual(cmp, "l.eq") ||
													alEqual(cmp, "l.ne") ||
													alEqual(cmp, "l.lt") ||
													alEqual(cmp, "l.le") ||
													alEqual(cmp, "l.gt") ||
													alEqual(cmp, "l.ge")),
												func() any {
													return alAnd(
														(xaListLen(cas) == 2),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(0, cas)), alSym("var")),
																func() any {
																	return alAnd(
																		alHas(pIdx0, xaAirVOpArg1(nth(0, cas))),
																		func() any {
																			return alAnd(
																				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")),
																				func() any {
																					return alAnd(
																						xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas))),
																						func() any {
																							return alAnd(
																								xaAirR3ssPfxOk(his, 0, alWrap((ni - 1)), frefs, xaAirVOpArg1(nth(0, cas))),
																								func() any {
																									return ((xaListLen(tas) == 3) &&
																										alEqual(nth(0, tas), []any{alSym("var"), xaAirVDstName(alHead(cds))}) &&
																										alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
																										(nth(2, nth(1, tas)) == nil) &&
																										alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
																										(nth(2, nth(2, tas)) == nil))
																								},
																							)
																						},
																					)
																				},
																			)
																		},
																	)
																},
															)
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
			btnm := func() any { if alTruthy(ok1) { return alStr(xaAirVOpArg1(nth(1, tas))) }; return "" }()
			bfnm := func() any { if alTruthy(ok1) { return alStr(xaAirVOpArg1(nth(2, tas))) }; return "" }()
			bt := func() any { if alTruthy(ok1) { return alGet(bi, btnm) }; return nil }()
			bf := func() any { if alTruthy(ok1) { return alGet(bi, bfnm) }; return nil }()
			ok2 := alAnd(
				ok1,
				func() any {
					return ((!(bt == nil)) &&
						(!(bf == nil)) &&
						(!(bt == h)) &&
						(!(bf == h)) &&
						(!(bt == bf)) &&
						alEqual(alGet(pc, bt), 1) &&
						alEqual(alGet(pc, bf), 1) &&
						(xaAirBlkParams(alVecRef(blocks, bt)) == nil) &&
						(xaAirBlkParams(alVecRef(blocks, bf)) == nil) &&
						(!(alHas(it, btnm))) &&
						(!(alHas(it, bfnm))) &&
						(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, bt)), "handler")))) &&
						(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, bf)), "handler")))) &&
						(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, bt)), "loop-header")))) &&
						(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, bf)), "loop-header")))))
				},
			)
			dt := func() any { if alTruthy(ok2) { return alHead(xaAirR3wgDomSet(blocks, 0, nb, bt, idom, it, map[any]any{}, 0)) }; return nil }()
			df := func() any { if alTruthy(ok2) { return alHead(xaAirR3wgDomSet(blocks, 0, nb, bf, idom, it, map[any]any{}, 0)) }; return nil }()
			cu := func() any {
				if ((!(dt == nil)) && (!(df == nil))) {
					return xaAirR3ssChkUses(
						blocks,
						0,
						nb,
						h,
						xaAirR3ssPfxScan(his, 0, alWrap((ni - 1)), pIdx0, alSym("idx"), pIdx0),
						dt,
						df,
						map[any]any{},
						map[any]any{},
					)
				} else {
					return nil
				}
			}()
			if (cu == nil) {
				return xaAirR3ssScan(
					alTail(hdrs),
					fn,
					blocks,
					nb,
					predsM,
					hm,
					bi,
					idom,
					pc,
					rn,
					it,
					frefs,
					defM,
					ucntM,
					swM,
					dm,
					vt,
				)
			} else {
				pd := xaAirVOpArg1(nth(0, cas))
				dp := alGet(pIdx0, pd)
				kv := xaAirVOpArg1(nth(1, cas))
				peeled := func() any { if alEqual(cmp, "l.eq") { return xaAirR3ssPeelEntry(fn, blocks, nb, h, hnm, dp, kv, predsM, hm, bi, idom, rn, it, vt) }; return nil }()
				if (!(peeled == nil)) {
					return peeled
				} else {
					lt := xaAirR3ssPfxScan(his, 0, alWrap((ni - 1)), pIdx0, alSym("live"), alHead(cu))
					lf := xaAirR3ssPfxScan(his, 0, alWrap((ni - 1)), pIdx0, alSym("live"), alTail(cu))
					tp := xaAirR3ssMkArmPs(hps, 0, lt, "_st", vt, nil, map[any]any{})
					fp := xaAirR3ssMkArmPs(hps, 0, lf, "_sf", vt, nil, map[any]any{})
					pt := xaAirR3ssClonePfx(his, 0, alWrap((ni - 1)), "_pst", vt, alTail(tp), nil)
					pf := xaAirR3ssClonePfx(his, 0, alWrap((ni - 1)), "_psf", vt, alTail(fp), nil)
					rw := xaAirR3ssRwBlks(
						blocks,
						0,
						nb,
						[]any{
							h,
							hnm,
							bt,
							btnm,
							bf,
							bfnm,
							dp,
							cmp,
							pd,
							kv,
							dt,
							df,
							lt,
							lf,
							alHead(tp),
							alHead(fp),
							alTail(pt),
							alTail(pf),
							defM,
							swM,
							dm,
							idom,
							nb,
							alHead(pt),
							alHead(pf),
						},
						nil,
						nil,
						nil,
					)
					if ((!(alTruthy(nth(1, rw)))) && (!(alTruthy(nth(2, rw))))) {
						return xaAirR3ssScan(
							alTail(hdrs),
							fn,
							blocks,
							nb,
							predsM,
							hm,
							bi,
							idom,
							pc,
							rn,
							it,
							frefs,
							defM,
							ucntM,
							swM,
							dm,
							vt,
						)
					} else {
						f1 := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirR3ssFixLh(nth(0, rw), bt, nth(1, rw), bf, nth(2, rw))))
						if alTruthy(xaAirOptLoopFnOkP(f1)) {
							return f1
						} else {
							return xaAirR3ssScan(
								alTail(hdrs),
								fn,
								blocks,
								nb,
								predsM,
								hm,
								bi,
								idom,
								pc,
								rn,
								it,
								frefs,
								defM,
								ucntM,
								swM,
								dm,
								vt,
							)
						}
					}
				}
			}
		}
	}
}

// Run `rem` rounds of state-machine loop-header splitting + invariant param elimination.
// local
func xaAirR3ssRounds(fn any, rem int64) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((rem <= 0) || (nb < 4) || alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		pri := xaAirOptBlksPri(blocks, bi)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if ((!(xaListLen(rpo) == nb)) || alTruthy(xaAirOptRpoHasHcaseP(rpo, blocks))) {
			return fn
		} else {
			hm := xaAirOptLicmBackedges(rpo, blocks, bi, idom, map[any]any{})
			hdrs := xaAirOptLicmHeaders(rpo, hm, nil)
			pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
			rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			frefs := xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			defM := nth(
				0,
				xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
			)
			ucntM := alHead(xaAirR1UcntBlks(blocks, 0, nb, map[any]any{}, map[any]any{}))
			lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
			dm := xaAirR3usDomw(blocks, 0, nb, bi, pc, defM, lenM, map[any]any{})
			sw2 := xaAirR3usSwPass(
				blocks,
				0,
				nb,
				xaAirR3usSwPass(blocks, 0, nb, map[any]any{}, dm, idom, defM, lenM, vt),
				dm,
				idom,
				defM,
				lenM,
				vt,
			)
			hit := xaAirR3ssScan(
				hdrs,
				fn,
				blocks,
				nb,
				predsM,
				hm,
				bi,
				idom,
				pc,
				rn,
				it,
				frefs,
				defM,
				ucntM,
				sw2,
				dm,
				vt,
			)
			if (hit == nil) {
				return fn
			} else {
				return xaAirR3ssRounds(xaAirR3ssElimInv(hit, 4), alWrap((rem - 1)))
			}
		}
	}
}

// Public Pass 2 entry: state-machine loop-header dispatch splitting.
func xaAirOptR3StateSplitFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR3ssRounds(xaAirR3ssElimInv(fn, 4), 4)
	}
}

// True when every block in `bids` has zero calls, allocs, resizes, or `< 11`-offset stores.
// local
func xaAirR3mbPureBodyP(bids any, blocks []any) any {
	if (bids == nil) {
		return true
	} else if alTruthy(xaAirR3mbPureIvP(
		xaAirBlkInsts(alVecRef(blocks, alHead(bids))),
		0,
		alLen(xaAirBlkInsts(alVecRef(blocks, alHead(bids)))),
	)) {
		return xaAirR3mbPureBodyP(alTail(bids), blocks)
	} else {
		return nil
	}
}

// True when `iv[i..n)` contains no call, alloc, safepoint, barrier, volatile/atomic op, or `< 11`-offset store.
// local
func xaAirR3mbPureIvP(iv []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		info := xaAirOpInfo(op)
		rem := func() any { if (pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("imm-type"))) { return alTail(as) }; return as }()
		bad := alOr(
			(info == nil),
			func() any {
				return alOr(
					xaAirVAnyCallOpP(op),
					func() any {
						return ((!((nth(5, info) & 481) == 0)) ||
							(!((nth(4, info) & 156) == 0)) ||
							alEqual(op, "l.memcpy") ||
							alEqual(op, "l.memset") ||
							alEqual(op, "l.tc.store") ||
							alEqual(op, "l.store.wb") ||
							((alEqual(op, "l.store") || alEqual(op, "v.store")) &&
								((xaListLen(rem) < 2) ||
									(!(alEq(xaAirVOpTag(nth(1, rem)), alSym("imm-i")))) ||
									(!(alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, rem)))))) ||
									(xaAirVOpArg1(nth(1, rem)) < 11))) ||
							(alEqual(op, "l.storex") &&
								((xaListLen(rem) < 5) ||
									(!(alEq(xaAirVOpTag(nth(3, rem)), alSym("imm-i")))) ||
									(!(alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(3, rem)))))) ||
									(xaAirVOpArg1(nth(3, rem)) < 11))))
					},
				)
			},
		)
		if alTruthy(bad) {
			return nil
		} else {
			return xaAirR3mbPureIvP(iv, alWrap((i + 1)), n)
		}
	}
}

// Mode 3A: collect dominating `L >= kmin` facts for `len-m` vars.
// local
func xaAirR3mbDaScan(blocks []any, b int64, nb int64, h int64, bi any, idom any, pc any, defM any, lenM any, km any) any {
	if (b >= nb) {
		return km
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		okb := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) >= 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))
		ci := func() any { if alTruthy(okb) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
		cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
		cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
		tid := func() any { if alTruthy(okb) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
		fid := func() any { if alTruthy(okb) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		k1 := func() any { if ((!(tid == nil)) && alEqual(alGet(pc, tid), 1) && alTruthy(xaAirR1DomP(tid, h, idom, nb))) { return xaAirR3mbDaAdd(cop, cas, true, lenM, km) }; return km }()
		k2 := func() any { if ((!(fid == nil)) && alEqual(alGet(pc, fid), 1) && alTruthy(xaAirR1DomP(fid, h, idom, nb))) { return xaAirR3mbDaAdd(cop, cas, nil, lenM, k1) }; return k1 }()
		return xaAirR3mbDaScan(blocks, alWrap((b + 1)), nb, h, bi, idom, pc, defM, lenM, k2)
	}
}

// Record a dominating `L >= lo` bound from one comparison edge.
// local
func xaAirR3mbDaAdd(cop any, cas any, onT any, lenM any, km any) any {
	if (!((xaListLen(cas) == 2) &&
		alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
		alHas(lenM, xaAirVOpArg1(nth(0, cas))) &&
		alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))))) {
		return km
	} else {
		lv := xaAirVOpArg1(nth(0, cas))
		k := xaAirVOpArg1(nth(1, cas))
		old := alGet(km, lv)
		lo := func() any {
			if (alTruthy(onT) && (alEqual(cop, "l.gt") || alEqual(cop, "l.ugt")) && (k >= 0)) {
				return alWrap((k + 1))
			} else if (alTruthy(onT) && (alEqual(cop, "l.ge") || alEqual(cop, "l.uge")) && (k >= 1)) {
				return k
			} else if ((!alTruthy(onT)) && (alEqual(cop, "l.lt") || alEqual(cop, "l.ult")) && (k >= 1)) {
				return k
			} else if ((!alTruthy(onT)) && (alEqual(cop, "l.le") || alEqual(cop, "l.ule")) && (k >= 0)) {
				return alWrap((k + 1))
			} else {
				return 0
			}
		}()
		if ((lo > 0) && ((old == nil) || (lo > old))) {
			return alPut(km, lv, lo)
		} else {
			return km
		}
	}
}

// Fold proven constant/masked `l.ult` checks across pure loop blocks (Mode 3A).
// local
func xaAirR3mbDaBlks(bids any, blocks []any, km any, defM any, edits any, chg any) any {
	if (bids == nil) {
		return alCons(edits, chg)
	} else {
		b := alHead(bids)
		blk := func() any { if alHas(edits, b) { return alGet(edits, b) }; return alVecRef(blocks, b) }()
		r := xaAirR3mbDaFoldIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), km, defM, nil, nil)
		return xaAirR3mbDaBlks(
			alTail(bids),
			blocks,
			km,
			defM,
			func() any {
				if alTruthy(alTail(r)) {
					return alPut(edits, b, xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						alHead(r),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					))
				} else {
					return edits
				}
			}(),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// Fold `(l.ult C L)`, `(l.ult (l.and _ M) L)`, `(l.ult (l.sar (l.and _ M8) 3) L)`, and `(l.ult (l.add (l.and _ M) O) L)`.
// local
func xaAirR3mbDaFoldIs(iv []any, i int64, n int64, km any, defM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		lo := func() any {
			if (alEqual(alStr(xaAirInstOp(ins)), "l.ult") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				return alGet(km, xaAirVOpArg1(nth(1, as)))
			} else {
				return nil
			}
		}()
		hit := func() any {
			if (lo == nil) {
				return nil
			} else {
				a0 := nth(0, as)
				if (alEq(xaAirVOpTag(a0), alSym("imm-i")) && alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0)))) {
					return ((xaAirVOpArg1(a0) >= 0) && (xaAirVOpArg1(a0) < lo))
				} else if alEq(xaAirVOpTag(a0), alSym("var")) {
					di := alGet(defM, xaAirVOpArg1(a0))
					dop := func() any { if (di == nil) { return "" }; return alStr(xaAirInstOp(di)) }()
					das := func() any { if (di == nil) { return nil }; return xaAirInstArgs(di) }()
					if (alEqual(dop, "l.and") &&
						(xaListLen(das) == 2) &&
						alEq(xaAirVOpTag(nth(1, das)), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, das))))) {
						return ((xaAirVOpArg1(nth(1, das)) >= 0) && (xaAirVOpArg1(nth(1, das)) < lo))
					} else if (alEqual(dop, "l.sar") &&
						(xaListLen(das) == 2) &&
						alEq(xaAirVOpTag(nth(0, das)), alSym("var")) &&
						alEqual(nth(1, das), []any{alSym("imm-i"), 3})) {
						ai := alGet(defM, xaAirVOpArg1(nth(0, das)))
						aas := func() any { if ((!(ai == nil)) && alEqual(alStr(xaAirInstOp(ai)), "l.and")) { return xaAirInstArgs(ai) }; return nil }()
						return alAnd(
							(xaListLen(aas) == 2),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")),
									func() any {
										return alAnd(
											xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas))),
											func() any {
												return ((xaAirVOpArg1(nth(1, aas)) >= 0) && (alShr(xaAirVOpArg1(nth(1, aas)), 3) < lo))
											},
										)
									},
								)
							},
						)
					} else if (alEqual(dop, "l.add") &&
						(xaListLen(das) == 2) &&
						alEq(xaAirVOpTag(nth(0, das)), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, das)), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, das)))) &&
						(xaAirVOpArg1(nth(1, das)) >= 0) &&
						(xaAirVOpArg1(nth(1, das)) <= 1024)) {
						ai := alGet(defM, xaAirVOpArg1(nth(0, das)))
						aas := func() any { if ((!(ai == nil)) && alEqual(alStr(xaAirInstOp(ai)), "l.and")) { return xaAirInstArgs(ai) }; return nil }()
						return alAnd(
							(xaListLen(aas) == 2),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")),
									func() any {
										return alAnd(
											xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas))),
											func() any {
												return func() any {
													m := xaAirVOpArg1(nth(1, aas))
													o := xaAirVOpArg1(nth(1, das))
													return ((m >= 0) && (m < lo) && (o < alWrap((lo - m))))
												}()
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
		}()
		return xaAirR3mbDaFoldIs(
			iv,
			alWrap((i + 1)),
			n,
			km,
			defM,
			alCons(func() any {
				if alTruthy(hit) {
					return xaAirMkInst(
						ds,
						"l.eq",
						[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				} else {
					return ins
				}
			}(), acc),
			alOr(chg, func() any { return hit }),
		)
	}
}

// Mode 3A driver: zero-cloning dominating-fact arena BCE across pure loops.
// local
func xaAirR3mbDomArena(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	bi := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	if ((nb < 3) || alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		pri := xaAirOptBlksPri(blocks, bi)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if ((!(xaListLen(rpo) == nb)) || alTruthy(xaAirOptRpoHasHcaseP(rpo, blocks))) {
			return fn
		} else {
			hm := xaAirOptLicmBackedges(rpo, blocks, bi, idom, map[any]any{})
			hdrs := xaAirOptLicmHeaders(rpo, hm, nil)
			pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
			rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			defM := nth(
				0,
				xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
			)
			lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
			r := xaAirR3mbDaHdrs(hdrs, blocks, nb, predsM, hm, bi, idom, pc, rn, defM, lenM, map[any]any{}, nil)
			if (!alTruthy(alTail(r))) {
				return fn
			} else {
				f1 := xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirR2ApplyEdits(blocks, 0, nb, alHead(r), nil)))
				if alTruthy(xaAirOptLoopFnOkP(f1)) {
					return f1
				} else {
					return fn
				}
			}
		}
	}
}

// Walk loop headers for Mode 3A dominating-arena BCE.
// local
func xaAirR3mbDaHdrs(hdrs any, blocks []any, nb int64, predsM any, hm any, bi any, idom any, pc any, rn any, defM any, lenM any, edits any, chg any) any {
	if (hdrs == nil) {
		return alCons(edits, chg)
	} else {
		h := alHead(hdrs)
		km := xaAirR3mbDaScan(blocks, 0, nb, h, bi, idom, pc, defM, lenM, map[any]any{})
		bks := func() any { if (alLen(km) == 0) { return nil }; return mapKeys(xaAirOptLicmBodyWl(alGet(hm, h), alPut(map[any]any{}, h, true), predsM, rn)) }()
		if ((bks == nil) || (!(alTruthy(xaAirR3mbPureBodyP(bks, blocks))))) {
			return xaAirR3mbDaHdrs(alTail(hdrs), blocks, nb, predsM, hm, bi, idom, pc, rn, defM, lenM, edits, chg)
		} else {
			r := xaAirR3mbDaBlks(bks, blocks, km, defM, edits, chg)
			return xaAirR3mbDaHdrs(
				alTail(hdrs),
				blocks,
				nb,
				predsM,
				hm,
				bi,
				idom,
				pc,
				rn,
				defM,
				lenM,
				alHead(r),
				alTail(r),
			)
		}
	}
}

// Constant step `k` (`-2..2`) if `op` is `p`, `p +/- k`, or `(l.sar (l.add/sub (l.shl p 3) 8*k) 3)`, else `99`.
// local
func xaAirR3mbStep(op any, p any, defM any) int64 {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return 99
	} else if alEqual(xaAirVOpArg1(op), p) {
		return 0
	} else {
		ins := alGet(defM, xaAirVOpArg1(op))
		iop := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		if ((alEqual(iop, "l.add") || alEqual(iop, "l.sub")) &&
			(xaListLen(as) == 2) &&
			alEqual(nth(0, as), []any{alSym("var"), p}) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= -2) &&
			(xaAirVOpArg1(nth(1, as)) <= 2)) {
			if alEqual(iop, "l.sub") {
				return alWrap((0 - xaAirVOpArg1(nth(1, as))))
			} else {
				return xaAirVOpArg1(nth(1, as))
			}
		} else if (alEqual(iop, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
			ai := alGet(defM, xaAirVOpArg1(nth(0, as)))
			aop := func() any { if (ai == nil) { return "" }; return alStr(xaAirInstOp(ai)) }()
			aas := func() any { if (ai == nil) { return nil }; return xaAirInstArgs(ai) }()
			if ((alEqual(aop, "l.add") || alEqual(aop, "l.sub")) &&
				(xaListLen(aas) == 2) &&
				alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas)))) &&
				((xaAirVOpArg1(nth(1, aas)) & 7) == 0) &&
				(xaAirVOpArg1(nth(1, aas)) >= -16) &&
				(xaAirVOpArg1(nth(1, aas)) <= 16) &&
				alTruthy(func() any {
					si := alGet(defM, xaAirVOpArg1(nth(0, aas)))
					return ((!(si == nil)) &&
						alEqual(alStr(xaAirInstOp(si)), "l.shl") &&
						alEqual(xaAirInstArgs(si), []any{[]any{alSym("var"), p}, []any{alSym("imm-i"), 3}}))
				}())) {
				k := alShr(xaAirVOpArg1(nth(1, aas)), 3)
				if alEqual(aop, "l.sub") {
					return alWrap((0 - k))
				} else {
					return k
				}
			} else {
				return 99
			}
		} else {
			return 99
		}
	}
}

// Match header `h` guard on `i64` param `idx` (`'up` or `'down`), accepting `nz-d` (`idx == 0`) strictly on `'up` for `idx`.
// local
func xaAirR3mbHdrGuard(h int64, blocks []any, bi any, body any, defM any) any {
	hb := alVecRef(blocks, h)
	his := xaAirBlkInsts(hb)
	tm := xaAirBlkTerm(hb)
	hps := xaAirBlkParams(hb)
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br"))) || (hps == nil) || (alLen(his) == 0)) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		c0 := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) { return xaAirVOpArg1(nth(0, tas)) }; return "" }()
		ci := alGet(defM, c0)
		cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
		cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
		f0 := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
		if (alEqual(cop, "l.eq") &&
			(xaListLen(cas) == 2) &&
			alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
			alEqual(nth(1, cas), []any{alSym("imm-i"), 0}) &&
			(!(f0 == nil)) &&
			(!(f0 == h)) &&
			(xaAirBlkParams(alVecRef(blocks, f0)) == nil)) {
			g := xaAirR3mbCmpBlk(f0, hps, blocks, bi, body, defM)
			if ((g == nil) ||
				(!(alEq(alHead(g), alSym("up")))) ||
				(!(alEqual(nth(0, cas), []any{alSym("var"), nth(1, g)})))) {
				return nil
			} else {
				return xaAppendFast(g, []any{c0})
			}
		} else {
			g := xaAirR3mbCmpBlk(h, hps, blocks, bi, body, defM)
			if (g == nil) {
				return nil
			} else {
				return xaAppendFast(g, []any{nil})
			}
		}
	}
}

// Index of `i64` param `pn` in `ps`, or `-1`.
// local
func xaAirR3mbPpos(ps any, pn any, j int64) int64 {
	if (ps == nil) {
		return -1
	} else if (alEqual(xaAirVParamName(alHead(ps)), pn) && alEqual(alStr(xaAirVParamType(alHead(ps))), "i64")) {
		return j
	} else {
		return xaAirR3mbPpos(alTail(ps), pn, alWrap((j + 1)))
	}
}

// Match `'up` (`idx [+1] < lim`) or `'down` (`idx >= lo`) loop exit compare in block `b` using `body` membership.
// local
func xaAirR3mbCmpBlk(b int64, hps any, blocks []any, bi any, body any, defM any) any {
	tm := xaAirBlkTerm(alVecRef(blocks, b))
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if ((tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
		(xaListLen(tas) < 3) ||
		(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
		(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))))) {
		return nil
	} else {
		ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
		cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
		cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
		tid := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
		fid := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
		if ((tid == nil) || (fid == nil) || (!(xaListLen(cas) == 2))) {
			return nil
		} else {
			a0 := nth(0, cas)
			a1 := nth(1, cas)
			tIn := alHas(body, tid)
			fIn := alHas(body, fid)
			iv0 := func() any {
				if (!(alEq(xaAirVOpTag(a0), alSym("var")))) {
					return nil
				} else if (xaAirR3mbPpos(hps, xaAirVOpArg1(a0), 0) >= 0) {
					return alCons(xaAirVOpArg1(a0), 0)
				} else {
					ai := alGet(defM, xaAirVOpArg1(a0))
					aas := func() any { if ((!(ai == nil)) && alEqual(alStr(xaAirInstOp(ai)), "l.add")) { return xaAirInstArgs(ai) }; return nil }()
					if ((xaListLen(aas) == 2) &&
						alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
						alEqual(nth(1, aas), []any{alSym("imm-i"), 1}) &&
						(xaAirR3mbPpos(hps, xaAirVOpArg1(nth(0, aas)), 0) >= 0)) {
						return alCons(xaAirVOpArg1(nth(0, aas)), 1)
					} else {
						return nil
					}
				}
			}()
			if (iv0 == nil) {
				return nil
			} else {
				idx := alHead(iv0)
				off := alTail(iv0)
				ip := xaAirR3mbPpos(hps, idx, 0)
				lp := func() any { if alEq(xaAirVOpTag(a1), alSym("var")) { return xaAirR3mbPpos(hps, xaAirVOpArg1(a1), 0) }; return -1 }()
				loOk := alOr(
					alEq(xaAirVOpTag(a1), alSym("var")),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(a1), alSym("imm-i")),
							func() any {
								return alAnd(xaAirS3FixnumP(xaAirVOpArg1(a1)), func() any { return (xaAirVOpArg1(a1) >= 0) })
							},
						)
					},
				)
				if (alEqual(cop, "l.ge") &&
					(off == 0) &&
					alTruthy(fIn) &&
					((lp >= 0) || alEq(xaAirVOpTag(a1), alSym("var")))) {
					return []any{alSym("up"), idx, ip, a1, lp, 0, fid}
				} else if (alEqual(cop, "l.lt") && alTruthy(tIn) && ((lp >= 0) || alEq(xaAirVOpTag(a1), alSym("var")))) {
					return []any{alSym("up"), idx, ip, a1, lp, off, tid}
				} else if (alEqual(cop, "l.lt") && (off == 0) && alTruthy(fIn) && alTruthy(loOk)) {
					return []any{alSym("down"), idx, ip, a1, lp, 0, fid}
				} else if (alEqual(cop, "l.ge") && (off == 0) && alTruthy(tIn) && alTruthy(loOk)) {
					return []any{alSym("down"), idx, ip, a1, lp, 0, tid}
				} else {
					return nil
				}
			}
		}
	}
}

// Verify every back-edge advances `idx` (and optional `lim`) monotonically inside `tbid` (never both `ks > 0` and `ls < 0`).
// local
func xaAirR3mbAllBacks(backs any, h int64, hnm any, dir any, idx any, ip int64, lim any, lp int64, tbid int64, blocks []any, idom any, nb int64, defM any, s int64, ld int64) any {
	if (backs == nil) {
		if (s == 0) {
			return nil
		} else {
			return alCons(s, ld)
		}
	} else {
		pb := alHead(backs)
		ea := xaAirOptLoopEdgeArgs(alVecRef(blocks, pb), hnm)
		if (!pairp(ea)) {
			return nil
		} else {
			ks := xaAirR3mbStep(nth(ip, ea), idx, defM)
			ls := func() any { if (lp >= 0) { return xaAirR3mbStep(nth(lp, ea), xaAirVOpArg1(lim), defM) }; return 0 }()
			inT := xaAirR1DomP(tbid, pb, idom, nb)
			ok := func() any {
				if alEq(dir, alSym("up")) {
					return alAnd(
						alOr(
							(ks == 0),
							func() any {
								return alAnd(inT, func() any { return ((ks == 1) || (ks == 2)) })
							},
						),
						func() any {
							return alAnd(
								alOr((ls == 0), func() any { return alAnd(inT, func() any { return (ls == -2) }) }),
								func() any {
									return ((!((ks > 0) && (ls < 0))) && ((ks == 0) || (s == 0) || (ks == s)))
								},
							)
						},
					)
				} else if alEq(dir, alSym("down")) {
					return alAnd(
						alOr((ks == 0), func() any { return alAnd(inT, func() any { return (ks == -1) }) }),
						func() any {
							return (ls == 0)
						},
					)
				} else {
					return nil
				}
			}()
			if (!alTruthy(ok)) {
				return nil
			} else {
				return xaAirR3mbAllBacks(
					alTail(backs),
					h,
					hnm,
					dir,
					idx,
					ip,
					lim,
					lp,
					tbid,
					blocks,
					idom,
					nb,
					defM,
					func() any { if (ks == 0) { return s }; return ks }(),
					func() any { if (ls == 0) { return ld }; return ls }(),
				)
			}
		}
	}
}

// True when `a0` of `(l.ult a0 L)` inside `tbid` is guaranteed `<u L` by Mode-3B spec `sp` (`lim - 2` requires `s == 2` or `off == 1`).
// local
func xaAirR3mbUltHitP(a0 any, b int64, sp any, idom any, nb int64, defM any) any {
	if (!(alTruthy(xaAirR1DomP(alVecRef(sp, 6), b, idom, nb)))) {
		return nil
	} else {
		dir := alVecRef(sp, 0)
		idx := alVecRef(sp, 1)
		lim := alVecRef(sp, 2)
		s := alVecRef(sp, 3)
		ld := alVecRef(sp, 4)
		base := alVecRef(sp, 7)
		if alEq(dir, alSym("up")) {
			ki := xaAirR3mbStep(a0, idx, defM)
			kl := func() any { if alEq(xaAirVOpTag(lim), alSym("var")) { return xaAirR3mbStep(a0, xaAirVOpArg1(lim), defM) }; return 99 }()
			return ((ki == 0) ||
				((s == 2) && (ki == 1)) ||
				((ld == -2) && ((kl == -1) || ((kl == -2) && ((s == 2) || (alVecRef(sp, 5) == 1))))))
		} else if alEq(dir, alSym("down")) {
			if (base == nil) {
				return (xaAirR3mbStep(a0, idx, defM) == 0)
			} else {
				return alAnd(
					alEq(xaAirVOpTag(a0), alSym("var")),
					func() any {
						return func() any {
							di := alGet(defM, xaAirVOpArg1(a0))
							as := func() any { if ((!(di == nil)) && alEqual(alStr(xaAirInstOp(di)), "l.add")) { return xaAirInstArgs(di) }; return nil }()
							return ((xaListLen(as) == 2) &&
								((alEqual(nth(0, as), []any{alSym("var"), base}) &&
										alEqual(nth(1, as), []any{alSym("var"), idx})) ||
									(alEqual(nth(1, as), []any{alSym("var"), base}) &&
										alEqual(nth(0, as), []any{alSym("var"), idx}))))
						}()
					},
				)
			}
		} else {
			return nil
		}
	}
}

// Count foldable `l.ult` sites in `bids` (or locate optional `'down` invariant `base` when `sp` is nil).
// local
func xaAirR3mbScanHits(bids any, blocks []any, sp any, idx any, lv any, idom any, nb int64, defM any, acc any) any {
	if (bids == nil) {
		return acc
	} else {
		b := alHead(bids)
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirR3mbScanIs(iv, 0, alLen(iv), b, sp, idx, lv, idom, nb, defM, acc)
		if ((sp == nil) && (!(r == nil))) {
			return r
		} else {
			return xaAirR3mbScanHits(alTail(bids), blocks, sp, idx, lv, idom, nb, defM, r)
		}
	}
}

// Instruction scan helper for `xa-air-r3mb-scan-hits`.
// local
func xaAirR3mbScanIs(iv []any, i int64, n int64, b int64, sp any, idx any, lv any, idom any, nb int64, defM any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		ok := (alEqual(alStr(xaAirInstOp(ins)), "l.ult") &&
			(xaListLen(as) == 2) &&
			alEqual(nth(1, as), []any{alSym("var"), func() any { if (sp == nil) { return lv }; return alVecRef(sp, 8) }()}))
		if (!(sp == nil)) {
			return xaAirR3mbScanIs(
				iv,
				alWrap((i + 1)),
				n,
				b,
				sp,
				idx,
				lv,
				idom,
				nb,
				defM,
				func() any { if (alTruthy(ok) && alTruthy(xaAirR3mbUltHitP(nth(0, as), b, sp, idom, nb, defM))) { return alWrap((acc + 1)) }; return acc }(),
			)
		} else {
			di := func() any { if (alTruthy(ok) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) { return alGet(defM, xaAirVOpArg1(nth(0, as))) }; return nil }()
			das := func() any { if ((!(di == nil)) && alEqual(alStr(xaAirInstOp(di)), "l.add")) { return xaAirInstArgs(di) }; return nil }()
			b0 := func() any {
				if ((xaListLen(das) == 2) &&
					alEqual(nth(1, das), []any{alSym("var"), idx}) &&
					alEq(xaAirVOpTag(nth(0, das)), alSym("var"))) {
					return xaAirVOpArg1(nth(0, das))
				} else if ((xaListLen(das) == 2) &&
					alEqual(nth(0, das), []any{alSym("var"), idx}) &&
					alEq(xaAirVOpTag(nth(1, das)), alSym("var"))) {
					return xaAirVOpArg1(nth(1, das))
				} else {
					return nil
				}
			}()
			if (!(b0 == nil)) {
				return b0
			} else {
				return xaAirR3mbScanIs(iv, alWrap((i + 1)), n, b, sp, idx, lv, idom, nb, defM, acc)
			}
		}
	}
}

// Pick first dominating `len-m` var `L` with `>= 1` foldable `l.ult` site in `bks`.
// local
func xaAirR3mbPickLen(lks any, bks any, h int64, blocks []any, dir any, idx any, lim any, s int64, ld int64, off int64, tbid int64, nzD any, idom any, nb int64, defM any, lenM any, vt any) any {
	if (lks == nil) {
		return nil
	} else {
		lv := alHead(lks)
		lb := alGet(lenM, lv)
		if ((lb == nil) || (lb == h) || (!(alTruthy(xaAirR1DomP(lb, h, idom, nb))))) {
			return xaAirR3mbPickLen(
				alTail(lks),
				bks,
				h,
				blocks,
				dir,
				idx,
				lim,
				s,
				ld,
				off,
				tbid,
				nzD,
				idom,
				nb,
				defM,
				lenM,
				vt,
			)
		} else {
			sp0 := []any{dir, idx, lim, s, ld, off, tbid, nil, lv, nzD}
			if (xaAirR3mbScanHits(bks, blocks, sp0, idx, lv, idom, nb, defM, 0) > 0) {
				return sp0
			} else {
				bs := func() any { if alEq(dir, alSym("down")) { return xaAirR3mbScanHits(bks, blocks, nil, idx, lv, idom, nb, defM, nil) }; return nil }()
				bdb := func() any { if (bs == nil) { return nil }; return nth(3, xaAirVValEntry(bs, vt)) }()
				sp1 := func() any {
					if ((!(bs == nil)) &&
						(!(bdb == nil)) &&
						((bdb < 0) || ((!(bdb == h)) && alTruthy(xaAirR1DomP(bdb, h, idom, nb))))) {
						return []any{dir, idx, lim, s, ld, off, tbid, bs, lv, nzD}
					} else {
						return nil
					}
				}()
				if ((!(sp1 == nil)) && (xaAirR3mbScanHits(bks, blocks, sp1, idx, lv, idom, nb, defM, 0) > 0)) {
					return sp1
				} else {
					return xaAirR3mbPickLen(
						alTail(lks),
						bks,
						h,
						blocks,
						dir,
						idx,
						lim,
						s,
						ld,
						off,
						tbid,
						nzD,
						idom,
						nb,
						defM,
						lenM,
						vt,
					)
				}
			}
		}
	}
}

// Fold proven `l.ult`, `nz-d`, and nowrap `shl3`-step `l.sar 3` on `idx` (and `'up` `lim`) inside cloned fast `body` blocks.
// local
func xaAirR3mbFoldIs(iv []any, i int64, n int64, b int64, sp any, idom any, nb int64, defM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		one := (pairp(ds) && (alTail(ds) == nil))
		dn := func() any { if alTruthy(one) { return xaAirVDstName(alHead(ds)) }; return "" }()
		nzD := alVecRef(sp, 9)
		idx := alVecRef(sp, 1)
		isS3 := alAnd(
			one,
			func() any {
				return (alEqual(op, "l.sar") &&
					(xaListLen(as) == 2) &&
					alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")))
			},
		)
		ki := func() any { if alTruthy(isS3) { return xaAirR3mbStep([]any{alSym("var"), dn}, idx, defM) }; return 99 }()
		kl := func() any {
			if (alEq(alVecRef(sp, 0), alSym("up")) &&
				alTruthy(isS3) &&
				(ki == 99) &&
				alEq(xaAirVOpTag(alVecRef(sp, 2)), alSym("var"))) {
				return xaAirR3mbStep([]any{alSym("var"), dn}, xaAirVOpArg1(alVecRef(sp, 2)), defM)
			} else {
				return 99
			}
		}()
		ni := func() any {
			if ((!(nzD == nil)) && alEqual(dn, nzD)) {
				return xaAirMkInst(
					ds,
					"l.eq",
					[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 1}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else if (alTruthy(one) &&
				alEqual(op, "l.ult") &&
				(xaListLen(as) == 2) &&
				alEqual(nth(1, as), []any{alSym("var"), alVecRef(sp, 8)}) &&
				alTruthy(xaAirR3mbUltHitP(nth(0, as), b, sp, idom, nb, defM))) {
				return xaAirMkInst(
					ds,
					"l.eq",
					[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else if ((ki >= -2) && (ki <= 2) && (!(ki == 0))) {
				return xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("var"), idx}, []any{alSym("imm-i"), ki}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
			} else if ((kl >= -2) && (kl <= 2) && (!(kl == 0))) {
				return xaAirMkInst(
					ds,
					"l.add",
					[]any{alVecRef(sp, 2), []any{alSym("imm-i"), kl}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
			} else {
				return ins
			}
		}()
		return xaAirR3mbFoldIs(iv, alWrap((i + 1)), n, b, sp, idom, nb, defM, alCons(ni, acc))
	}
}

// Chain dispatch guard clauses (`(insts . b1-var)`) into `br` blocks targeting `fast-ref` or `slow-ref`.
// local
func xaAirR3mbChain(cls any, k int64, dpNm any, dps any, slowRef any, fastRef any, acc any) any {
	cl := alHead(cls)
	nm := func() any { if (k == 0) { return dpNm }; return alCat(dpNm, "_d", alStr(k)) }()
	tref := func() any { if (alTail(cls) == nil) { return fastRef }; return []any{alSym("blk-ref"), alCat(dpNm, "_d", alStr(alWrap((k + 1)))), nil} }()
	blk := xaAirMkBlk(
		-1,
		nm,
		func() any { if (k == 0) { return dps }; return nil }(),
		xaAirListToVec(alHead(cl)),
		xaAirMkTerm("br", []any{[]any{alSym("var"), alTail(cl)}, tref, slowRef}, nil, nil),
		nil,
	)
	if (alTail(cls) == nil) {
		return reverse(alCons(blk, acc))
	} else {
		return xaAirR3mbChain(alTail(cls), alWrap((k + 1)), dpNm, dps, slowRef, fastRef, alCons(blk, acc))
	}
}

// Build Mode-3B preheader dispatch blocks checking all overflow-free entry bounds.
// local
func xaAirR3mbDisp(dpNm any, hnm any, fnm any, hps any, ip int64, lp int64, sp any, vt any) any {
	dps := alHead(xaAirR3ssMkArmPs(
		hps,
		0,
		xaAirR3mbAllSlots(hps, 0, map[any]any{}),
		"_mbd",
		vt,
		nil,
		map[any]any{},
	))
	dpvs := xaAirOptLoopParamVars(dps, nil)
	io := nth(ip, dpvs)
	lo := func() any { if (lp >= 0) { return nth(lp, dpvs) }; return alVecRef(sp, 2) }()
	lv := []any{alSym("var"), alVecRef(sp, 8)}
	f0 := xaAirOptFreshVar("_mbc_", 0, vt)
	f1 := xaAirOptFreshVar("_mbc_", alTail(f0), vt)
	f2 := xaAirOptFreshVar("_mbc_", alTail(f1), vt)
	f3 := xaAirOptFreshVar("_mbc_", alTail(f2), vt)
	f4 := xaAirOptFreshVar("_mbc_", alTail(f3), vt)
	f5 := xaAirOptFreshVar("_mbc_", alTail(f4), vt)
	c0 := alHead(f0)
	c1 := alHead(f1)
	c2 := alHead(f2)
	c3 := alHead(f3)
	c4 := alHead(f4)
	c5 := alHead(f5)
	cls := func() any {
		if alEq(alVecRef(sp, 0), alSym("up")) {
			cl0 := []any{
				alCons([]any{
					xaAirMkInst(
						[]any{[]any{c0, "b1"}},
						"l.ge",
						[]any{
							io,
							[]any{alSym("imm-i"), func() any { if (alVecRef(sp, 9) == nil) { return 0 }; return 1 }()},
						},
						nil,
						nil,
						nil,
					),
				}, c0),
				alCons([]any{xaAirMkInst([]any{[]any{c1, "b1"}}, "l.ule", []any{io, lo}, nil, nil, nil)}, c1),
				alCons([]any{xaAirMkInst([]any{[]any{c2, "b1"}}, "l.ule", []any{lo, lv}, nil, nil, nil)}, c2),
			}
			if ((alVecRef(sp, 3) == 2) && (alVecRef(sp, 5) == 0)) {
				return xaAppendFast(
					cl0,
					[]any{
						alCons([]any{
							xaAirMkInst([]any{[]any{c3, "i64"}}, "l.xor", []any{io, lo}, nil, nil, nil),
							xaAirMkInst(
								[]any{[]any{c4, "i64"}},
								"l.and",
								[]any{[]any{alSym("var"), c3}, []any{alSym("imm-i"), 1}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{c5, "b1"}},
								"l.eq",
								[]any{[]any{alSym("var"), c4}, []any{alSym("imm-i"), 0}},
								nil,
								nil,
								nil,
							),
						}, c5),
					},
				)
			} else {
				return cl0
			}
		} else {
			bs := alVecRef(sp, 7)
			cl0 := func() any { if alEq(xaAirVOpTag(lo), alSym("imm-i")) { return nil }; return []any{alCons([]any{xaAirMkInst([]any{[]any{c0, "b1"}}, "l.ge", []any{lo, []any{alSym("imm-i"), 0}}, nil, nil, nil)}, c0)} }()
			if (bs == nil) {
				return xaAppendFast(
					cl0,
					[]any{alCons([]any{xaAirMkInst([]any{[]any{c1, "b1"}}, "l.ult", []any{io, lv}, nil, nil, nil)}, c1)},
				)
			} else {
				return xaAppendFast(
					cl0,
					[]any{
						alCons([]any{xaAirMkInst([]any{[]any{c1, "b1"}}, "l.ge", []any{io, []any{alSym("imm-i"), 0}}, nil, nil, nil)}, c1),
						alCons([]any{xaAirMkInst([]any{[]any{c2, "b1"}}, "l.ult", []any{[]any{alSym("var"), bs}, lv}, nil, nil, nil)}, c2),
						alCons([]any{
							xaAirMkInst([]any{[]any{c3, "i64"}}, "l.add", []any{[]any{alSym("var"), bs}, io}, nil, nil, nil),
							xaAirMkInst([]any{[]any{c4, "b1"}}, "l.ult", []any{[]any{alSym("var"), c3}, lv}, nil, nil, nil),
						}, c4),
					},
				)
			}
		}
	}()
	return xaAirR3mbChain(
		cls,
		0,
		dpNm,
		dps,
		[]any{alSym("blk-ref"), hnm, dpvs},
		[]any{alSym("blk-ref"), fnm, dpvs},
		nil,
	)
}

// Build a full index map `0..len(ps)-1 -> t`.
// local
func xaAirR3mbAllSlots(ps any, j int64, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR3mbAllSlots(alTail(ps), alWrap((j + 1)), alPut(m, j, true))
	}
}

// Try Mode-3B preheader-versioned multi-latch BCE on the first eligible loop header in `hdrs` (`ml-only` prioritizes outer/multi-latch).
// local
func xaAirR3mbVerHdrs(hdrs any, fn any, blocks []any, nb int64, predsM any, hm any, bi any, idom any, pc any, rn any, it any, defM any, lenM any, lks any, vt any, mlOnly any) any {
	if (hdrs == nil) {
		return nil
	} else {
		h := alHead(hdrs)
		hb := alVecRef(blocks, h)
		hnm := alStr(xaAirBlkName(hb))
		hat := xaAirBlkAttrs(hb)
		backs := alGet(hm, h)
		body := xaAirOptLicmBodyWl(backs, alPut(map[any]any{}, h, true), predsM, rn)
		bks := mapKeys(body)
		outs := xaAirOptLicmOutsidePreds(alGet(predsM, h), body, nil)
		pre := func() any {
			if ((h > 0) &&
				((!alTruthy(mlOnly)) || pairp(alTail(backs))) &&
				pairp(outs) &&
				(alTail(outs) == nil) &&
				(!(alHead(outs) == h)) &&
				alTruthy(xaAirVHasAttrP(hat, "loop-header")) &&
				(!(alTruthy(xaAirVHasAttrP(hat, "r3mlb-done")))) &&
				(!(alTruthy(xaAirVHasAttrP(hat, "cold")))) &&
				(!(alTruthy(xaAirVHasAttrP(hat, "handler")))) &&
				(!(alHas(it, hnm))) &&
				alTruthy(xaAirR3mbPureBodyP(bks, blocks))) {
				return alHead(outs)
			} else {
				return -1
			}
		}()
		gd := func() any { if (pre >= 0) { return xaAirR3mbHdrGuard(h, blocks, bi, body, defM) }; return nil }()
		br := func() any {
			if (gd == nil) {
				return nil
			} else {
				return xaAirR3mbAllBacks(
					backs,
					h,
					hnm,
					nth(0, gd),
					nth(1, gd),
					nth(2, gd),
					nth(3, gd),
					nth(4, gd),
					nth(6, gd),
					blocks,
					idom,
					nb,
					defM,
					0,
					0,
				)
			}
		}()
		limOk := alAnd(
			(!(br == nil)),
			func() any {
				return alOr(
					(nth(4, gd) >= 0),
					func() any {
						return alOr(
							alEq(xaAirVOpTag(nth(3, gd)), alSym("imm-i")),
							func() any {
								return func() any {
									ldb := nth(3, xaAirVValEntry(xaAirVOpArg1(nth(3, gd)), vt))
									return alAnd(
										(!(ldb == nil)),
										func() any {
											return alOr(
												(ldb < 0),
												func() any {
													return alAnd((!(ldb == h)), func() any { return xaAirR1DomP(ldb, h, idom, nb) })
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
		sp := func() any {
			if alTruthy(limOk) {
				return xaAirR3mbPickLen(
					lks,
					bks,
					h,
					blocks,
					nth(0, gd),
					nth(1, gd),
					nth(3, gd),
					alHead(br),
					alTail(br),
					nth(5, gd),
					nth(6, gd),
					nth(7, gd),
					idom,
					nb,
					defM,
					lenM,
					vt,
				)
			} else {
				return nil
			}
		}()
		dsr := func() any { if (sp == nil) { return nil }; return xaAirR3wgDomSet(blocks, 0, nb, h, idom, it, map[any]any{}, 0) }()
		dset := func() any { if ((!(dsr == nil)) && (alTail(dsr) <= 900)) { return alHead(dsr) }; return nil }()
		dks := func() any { if (dset == nil) { return nil }; return mapKeys(dset) }()
		db := func() any { if (dset == nil) { return nil }; return xaAirR3wgDset(dks, -1, 0, blocks, map[any]any{}, map[any]any{}) }()
		ok := alAnd(
			(!(db == nil)),
			func() any {
				return alAnd(
					xaAirR2uNoEsc(blocks, 0, nb, dset, alHead(db)),
					func() any {
						return xaAirR2uFactsCleanP(fn, blocks, alHead(db))
					},
				)
			},
		)
		if (!alTruthy(ok)) {
			return xaAirR3mbVerHdrs(
				alTail(hdrs),
				fn,
				blocks,
				nb,
				predsM,
				hm,
				bi,
				idom,
				pc,
				rn,
				it,
				defM,
				lenM,
				lks,
				vt,
				mlOnly,
			)
		} else {
			sfx := xaAirR2PickSfx("_mlf", mapKeys(alHead(db)), mapKeys(alTail(db)), vt, bi, 0)
			vren := xaAirR2uBuildVren(mapKeys(alHead(db)), sfx, map[any]any{})
			dpNm := xaAirOptLoopFreshBlk(alCat(hnm, "_mld"), "", h, bi, map[any]any{})
			dblks := xaAirR3mbDisp(dpNm, hnm, alCat(hnm, sfx), xaAirBlkParams(hb), nth(2, gd), nth(4, gd), sp, vt)
			fblks := xaAirR3mlClone(
				dks,
				h,
				"r3mlb-done",
				blocks,
				vren,
				alTail(db),
				sfx,
				sp,
				body,
				idom,
				nb,
				defM,
				nil,
			)
			npre := xaAirOptLoopRetarget(alVecRef(blocks, pre), alPut(map[any]any{}, hnm, dpNm), nil, nil)
			f1 := xaAirOptLFnCore(
				xaAirOptRebuildFn(
					fn,
					xaAirOptLAppendBlks(
						xaAirR3mlMarkCold(blocks, 0, nb, h, "r3mlb-done", pre, npre, dset, nil),
						0,
						nb,
						xaAppendFast(dblks, fblks),
						nil,
					),
				),
			)
			if alTruthy(xaAirOptLoopFnOkP(f1)) {
				return f1
			} else {
				return xaAirR3mbVerHdrs(
					alTail(hdrs),
					fn,
					blocks,
					nb,
					predsM,
					hm,
					bi,
					idom,
					pc,
					rn,
					it,
					defM,
					lenM,
					lks,
					vt,
					mlOnly,
				)
			}
		}
	}
}

// Run `rem` rounds of Mode-3B preheader-versioned multi-latch BCE (multi-latch headers before inner single-latch).
// local
func xaAirR3mbVerRounds(fn any, rem int64) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	at := xaAirFnAttrs(fn)
	if ((rem <= 0) ||
		(nb < 4) ||
		(nb > 1600) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		pri := xaAirOptBlksPri(blocks, bi)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if ((!(xaListLen(rpo) == nb)) || alTruthy(xaAirOptRpoHasHcaseP(rpo, blocks))) {
			return fn
		} else {
			hm := xaAirOptLicmBackedges(rpo, blocks, bi, idom, map[any]any{})
			hdrs := xaAirOptLicmHeaders(rpo, hm, nil)
			pc := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
			rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			it := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			defM := nth(
				0,
				xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
			)
			lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
			lks := mapKeys(lenM)
			hit := func() any {
				h0 := xaAirR3mbVerHdrs(
					hdrs,
					fn,
					blocks,
					nb,
					predsM,
					hm,
					bi,
					idom,
					pc,
					rn,
					it,
					defM,
					lenM,
					lks,
					vt,
					true,
				)
				if (!(h0 == nil)) {
					return h0
				} else {
					return xaAirR3mbVerHdrs(
						hdrs,
						fn,
						blocks,
						nb,
						predsM,
						hm,
						bi,
						idom,
						pc,
						rn,
						it,
						defM,
						lenM,
						lks,
						vt,
						nil,
					)
				}
			}()
			if (hit == nil) {
				return fn
			} else {
				return xaAirR3mbVerRounds(hit, alWrap((rem - 1)))
			}
		}
	}
}

// Public Pass 3 entry: dominating-arena BCE (Mode 3A) + multi-latch monotone-IV BCE (Mode 3B).
func xaAirOptR3MlBceFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR3mbVerRounds(xaAirR3mbDomArena(fn), 6)
	}
}

// Pass 4: scan instructions for invariant `(l.uge L k); (l.sub L k); (l.select g d 0)` triples to hoist/CSE.
// local
func xaAirR3hlScan(iv []any, i int64, n int64, b int64, lenM any, idom any, nb int64, ucntM any, seen any, hm any, sm any, acc any, chg any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), seen, hm, sm, chg}
	} else {
		i0 := alVecRef(iv, i)
		as0 := xaAirInstArgs(i0)
		ds0 := xaAirInstDsts(i0)
		ok0 := alAnd(
			(alWrap((i + 3)) <= n),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirInstOp(i0)), "l.uge"),
					func() any {
						return alAnd(
							pairp(ds0),
							func() any {
								return alAnd(
									(alTail(ds0) == nil),
									func() any {
										return alAnd(
											(xaListLen(as0) == 2),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(nth(0, as0)), alSym("var")),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(nth(1, as0)), alSym("imm-i")),
															func() any {
																return alAnd(
																	xaAirS3FixnumP(xaAirVOpArg1(nth(1, as0))),
																	func() any {
																		return func() any {
																			lb := alGet(lenM, xaAirVOpArg1(nth(0, as0)))
																			return alAnd(
																				(!(lb == nil)),
																				func() any {
																					return alAnd((!(lb == b)), func() any { return xaAirR1DomP(lb, b, idom, nb) })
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
							},
						)
					},
				)
			},
		)
		i1 := func() any { if alTruthy(ok0) { return alVecRef(iv, alWrap((i + 1))) }; return nil }()
		i2 := func() any { if alTruthy(ok0) { return alVecRef(iv, alWrap((i + 2))) }; return nil }()
		gn := func() any { if alTruthy(ok0) { return xaAirVDstName(alHead(ds0)) }; return "" }()
		dn := func() any { if (alTruthy(ok0) && pairp(xaAirInstDsts(i1))) { return xaAirVDstName(alHead(xaAirInstDsts(i1))) }; return "" }()
		ok := alAnd(
			ok0,
			func() any {
				return (alEqual(alStr(xaAirInstOp(i1)), "l.sub") &&
					alEqual(xaAirInstArgs(i1), as0) &&
					alEqual(alStr(xaAirInstOp(i2)), "l.select") &&
					pairp(xaAirInstDsts(i2)) &&
					alEqual(xaAirInstArgs(i2), []any{[]any{alSym("var"), gn}, []any{alSym("var"), dn}, []any{alSym("imm-i"), 0}}) &&
					alEqual(alGet(ucntM, gn), 1) &&
					alEqual(alGet(ucntM, dn), 1))
			},
		)
		if (!alTruthy(ok)) {
			return xaAirR3hlScan(
				iv,
				alWrap((i + 1)),
				n,
				b,
				lenM,
				idom,
				nb,
				ucntM,
				seen,
				hm,
				sm,
				alCons(i0, acc),
				chg,
			)
		} else {
			lv := xaAirVOpArg1(nth(0, as0))
			lb := alGet(lenM, lv)
			key := alCat(lv, ":", alStr(xaAirVOpArg1(nth(1, as0))))
			ln := xaAirVDstName(alHead(xaAirInstDsts(i2)))
			ex := alGet(seen, key)
			if (!(ex == nil)) {
				return xaAirR3hlScan(
					iv,
					alWrap((i + 3)),
					n,
					b,
					lenM,
					idom,
					nb,
					ucntM,
					seen,
					hm,
					alPut(sm, ln, []any{alSym("var"), ex}),
					acc,
					true,
				)
			} else {
				return xaAirR3hlScan(
					iv,
					alWrap((i + 3)),
					n,
					b,
					lenM,
					idom,
					nb,
					ucntM,
					alPut(seen, key, ln),
					alPut(hm, lb, alCons(i2, alCons(i1, alCons(i0, alGet(hm, lb))))),
					sm,
					acc,
					true,
				)
			}
		}
	}
}

// Scan all blocks for `xa-air-opt-r3-hoist-len-sub-fn`.
// local
func xaAirR3hlBlks(blocks []any, b int64, nb int64, lenM any, idom any, ucntM any, seen any, hm any, sm any, acc any, chg any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), hm, sm, chg}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR3hlScan(iv, 0, alLen(iv), b, lenM, idom, nb, ucntM, seen, hm, sm, nil, nil)
		return xaAirR3hlBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			lenM,
			idom,
			ucntM,
			nth(1, r),
			nth(2, r),
			nth(3, r),
			alCons(func() any {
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
			}(), acc),
			alOr(chg, func() any { return nth(4, r) }),
		)
	}
}

// Append hoisted `(l.uge; l.sub; l.select)` triples into their dominating defining blocks.
// local
func xaAirR3hlIns(blocks []any, b int64, nb int64, hm any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		hi := alGet(hm, b)
		iv := xaAirBlkInsts(blk)
		return xaAirR3hlIns(
			blocks,
			alWrap((b + 1)),
			nb,
			hm,
			alCons(func() any {
				if (hi == nil) {
					return blk
				} else {
					return xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirOptLicmVecAppend(iv, 0, alLen(iv), reverse(hi), nil),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				}
			}(), acc),
		)
	}
}

// Public Pass 4 entry: hoist & CSE loop-invariant clamped `L - k` window-guard triples.
func xaAirOptR3HoistLenSubFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vt := xaAirFnValtbl(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(nb < 3) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		idom := nth(2, xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn)))
		lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
		r := func() any {
			if (alLen(lenM) == 0) {
				return []any{blocks, map[any]any{}, map[any]any{}, nil}
			} else {
				return xaAirR3hlBlks(
					blocks,
					0,
					nb,
					lenM,
					idom,
					alHead(xaAirR1UcntBlks(blocks, 0, nb, map[any]any{}, map[any]any{})),
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nil,
					nil,
				)
			}
		}()
		if (!(alTruthy(nth(3, r)))) {
			return fn
		} else {
			nfn := xaAirOptRebuildFn(
				fn,
				xaAirOptApplySubstBlks(xaAirR3hlIns(nth(0, r), 0, nb, nth(1, r), nil), 0, nb, nth(2, r), nil),
			)
			if alTruthy(xaAirOptLoopFnOkP(nfn)) {
				return nfn
			} else {
				return fn
			}
		}
	}
}

// True when operand list `as` references any `uiv2xv_` reboxed exit var.
// local
func xaAirR3mlOpsUivxP(as any) any {
	if (as == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
		alTruthy(func() any {
			s := xaAirVOpArg1(alHead(as))
			return ((alLen(s) >= 7) && alEqual(alSub(s, 0, 7), "uiv2xv_"))
		}())) {
		return true
	} else {
		return xaAirR3mlOpsUivxP(alTail(as))
	}
}

// Scan `blocks` for pre-PTW `rt_fbip_*` (`'fbip`), `call.rt` `uiv2xv_` (`'uivx`), hot `(l.shl _ (i 3))` (`'shl3`), or hot `l.ult` (`'ult`).
// local
func xaAirR3mlScanBlks(blocks []any, b int64, nb int64, mode any, acc int64) int64 {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		hot := (alEq(mode, alSym("shl3")) || alEq(mode, alSym("ult")))
		n1 := func() any {
			if (alTruthy(hot) &&
				(alTruthy(xaAirVHasAttrP(at, "cold")) || alTruthy(xaAirVHasAttrP(at, "pwf-cold")))) {
				return acc
			} else {
				return xaAirR3mlScanIv(iv, 0, alLen(iv), mode, acc)
			}
		}()
		if ((!alTruthy(hot)) && (n1 > 0)) {
			return 1
		} else {
			return xaAirR3mlScanBlks(blocks, alWrap((b + 1)), nb, mode, n1)
		}
	}
}

// Instruction scan helper for `xa-air-r3ml-scan-blks`.
// local
func xaAirR3mlScanIv(iv []any, i int64, n int64, mode any, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		hit := func() any {
			if alEq(mode, alSym("fbip")) {
				return alAnd(
					alEqual(op, "call.rt"),
					func() any {
						return alAnd(
							pairp(as),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")),
									func() any {
										return func() any {
											s := alStr(xaAirVOpArg1(alHead(as)))
											return ((alLen(s) >= 8) && alEqual(alSub(s, 0, 8), "rt_fbip_"))
										}()
									},
								)
							},
						)
					},
				)
			} else if alEq(mode, alSym("uivx")) {
				return alAnd(
					alEqual(op, "call.rt"),
					func() any {
						return alAnd(pairp(as), func() any { return xaAirR3mlOpsUivxP(alTail(as)) })
					},
				)
			} else if alEq(mode, alSym("ult")) {
				return alEqual(op, "l.ult")
			} else {
				return (alEqual(op, "l.shl") && (xaListLen(as) == 2) && alEqual(nth(1, as), []any{alSym("imm-i"), 3}))
			}
		}()
		return xaAirR3mlScanIv(
			iv,
			alWrap((i + 1)),
			n,
			mode,
			func() any { if alTruthy(hit) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// True when `hs` contains a pure (call/alloc/safepoint-free) multi-latch loop header (`>= 2` back-edges).
// local
func xaAirR3mlAnyMlP(hs any, hm any, predsM any, rn any, blocks []any) any {
	if (hs == nil) {
		return nil
	} else {
		h := alHead(hs)
		backs := alGet(hm, h)
		ok := alAnd(
			pairp(alTail(backs)),
			func() any {
				return xaAirR3mbPureBodyP(
					mapKeys(xaAirOptLicmBodyWl(backs, alPut(map[any]any{}, h, true), predsM, rn)),
					blocks,
				)
			},
		)
		if alTruthy(ok) {
			return true
		} else {
			return xaAirR3mlAnyMlP(alTail(hs), hm, predsM, rn, blocks)
		}
	}
}

// True when `fn` contains a pure multi-latch loop header (avoids perturbing single-latch AVX2 and call-containing loops).
// local
func xaAirR3mlHasMlP(fn any, blocks []any, nb int64) any {
	bi := xaAirFnBlkidx(fn)
	pri := xaAirOptBlksPri(blocks, bi)
	rpo := nth(1, pri)
	if (!(xaListLen(rpo) == nb)) {
		return nil
	} else {
		hm := xaAirOptLicmBackedges(rpo, blocks, bi, nth(2, pri), map[any]any{})
		return xaAirR3mlAnyMlP(
			mapKeys(hm),
			hm,
			nth(0, pri),
			xaAirOptBuildRpoNum(rpo, 0, map[any]any{}),
			blocks,
		)
	}
}

// Public combined multi-latch loop driver called from `xa-air-opt-loop-fn` (`m4b` + all targets) and `xa-air-opt-r2-post-fn`.
func xaAirOptR3MlLoopFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(nb < 3) ||
		(xaAirR3mlScanBlks(blocks, 0, nb, alSym("fbip"), 0) > 0)) {
		return fn
	} else if (!(alTruthy(xaAirR3mlHasMlP(fn, blocks, nb)))) {
		f1 := xaAirOptR3HoistLenSubFn(xaAirR3mbDomArena(fn))
		if alEq(f1, fn) {
			return fn
		} else {
			return xaAirOptLFnCore(f1)
		}
	} else {
		f0 := xaAirOptR3MlUnboxIvFn(fn)
		f1 := func() any { if alEq(f0, fn) { return fn }; return xaAirOptR3SinkDomFn(f0) }()
		f2 := xaAirOptR3StateSplitFn(f1)
		f2b := func() any { if alEq(f2, f1) { return f2 }; return xaAirOptR3SinkDomFn(xaAirR3usRounds(xaAirOptLFnCore(f2), 3)) }()
		f3 := xaAirOptR3MlBceFn(f2b)
		f3b := func() any { if alEq(f3, f2b) { return f3 }; return xaAirR3usRounds(f3, 3) }()
		f4 := xaAirOptR3HoistLenSubFn(f3b)
		if alEq(f4, fn) {
			return fn
		} else {
			didBce := (!(alEq(f3, f2b)))
			didBig := alOr(didBce, func() any { return ((!(alEq(f2, f1))) || (!(alEq(f4, f3b)))) })
			f5 := func() any { if (!alTruthy(didBig)) { return f4 }; return xaAirOptR3DeadStorexFn(xaAirOptR2MemfwdFn(xaAirOptR3WrapCseFn(xaAirOptR3FoldI32CmpFn(xaAirOptR3DomSar3Fn(f4))))) }()
			out := xaAirOptR3SinkDomFn(xaAirOptR1Sar3FnEx(xaAirR2jLoop(xaAirOptLFnCore(f5), 64), true))
			ob := xaAirFnBlocks(out)
			onb := alLen(ob)
			if (alTruthy(didBce) ||
				(xaAirR3mlScanBlks(ob, 0, onb, alSym("ult"), 0) < xaAirR3mlScanBlks(blocks, 0, nb, alSym("ult"), 0)) ||
				(xaAirR3mlScanBlks(ob, 0, onb, alSym("shl3"), 0) <= xaAirR3mlScanBlks(blocks, 0, nb, alSym("shl3"), 0))) {
				return out
			} else {
				return fn
			}
		}
	}
}

// Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
// local
func xaAirR3dbIvOkP(iv []any, i int64, n int64, mode any) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		if ((alLen(op) >= 2) && alEqual(alSub(op, 0, 2), "v.")) {
			return nil
		} else if alEq(mode, alSym("fast")) {
			return xaAirR3dbIvOkP(iv, alWrap((i + 1)), n, mode)
		} else {
			info := xaAirOpInfo(op)
			if ((info == nil) ||
				alTruthy(xaAirVAnyCallOpP(op)) ||
				alEqual(op, "l.ult") ||
				(!((nth(4, info) & 510) == 0)) ||
				(!((nth(5, info) & 2031) == 0))) {
				return nil
			} else {
				return xaAirR3dbIvOkP(iv, alWrap((i + 1)), n, mode)
			}
		}
	}
}

// Pushes target block indices from terminator operand list `as` onto `wl`.
// local
func xaAirR3dbTargs(as any, bi any, wl any) any {
	if (as == nil) {
		return wl
	} else if (pairp(alHead(as)) && alEq(alHead(alHead(as)), alSym("blk-ref"))) {
		ti := alGet(bi, nth(1, alHead(as)))
		return xaAirR3dbTargs(
			alTail(as),
			bi,
			func() any { if (ti == nil) { return wl }; return alCons(ti, wl) }(),
		)
	} else if (pairp(alHead(as)) && alEq(alHead(alHead(as)), alSym("sw-arm"))) {
		return xaAirR3dbTargs(alCons(nth(2, alHead(as)), alTail(as)), bi, wl)
	} else {
		return xaAirR3dbTargs(alTail(as), bi, wl)
	}
}

// Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
// local
func xaAirR3dbReachOkP(wl any, seen any, blocks []any, bi any, mode any) bool {
	if (wl == nil) {
		return true
	} else if alHas(seen, alHead(wl)) {
		return xaAirR3dbReachOkP(alTail(wl), seen, blocks, bi, mode)
	} else {
		b := alHead(wl)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (!(alTruthy(xaAirR3dbIvOkP(iv, 0, alLen(iv), mode)))) {
			return nil
		} else if (alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")) {
			return xaAirR3dbReachOkP(
				xaAirR3dbTargs(xaAirTermArgs(tm), bi, alTail(wl)),
				alPut(seen, b, true),
				blocks,
				bi,
				mode,
			)
		} else if (alEqual(top, "ret") ||
			alEqual(top, "tailcall") ||
			alEqual(top, "tailcall.u") ||
			(alEq(mode, alSym("fast")) && (alEqual(top, "trap") || alEqual(top, "unreachable")))) {
			return xaAirR3dbReachOkP(alTail(wl), alPut(seen, b, true), blocks, bi, mode)
		} else {
			return nil
		}
	}
}

// Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
// local
func xaAirR3dbScan(blocks []any, d int64, nb int64, bi any, acc any, chg any) any {
	if (d >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, d)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		r1 := func() any {
			if ((!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "br") &&
				(xaListLen(tas) == 3) &&
				(xaAirTermAttrs(tm) == nil)) {
				return nth(1, tas)
			} else {
				return nil
			}
		}()
		r2 := func() any { if (r1 == nil) { return nil }; return nth(2, tas) }()
		si := func() any { if (pairp(r1) && alEq(alHead(r1), alSym("blk-ref"))) { return alGet(bi, nth(1, r1)) }; return nil }()
		ti := func() any { if (pairp(r2) && alEq(alHead(r2), alSym("blk-ref")) && (nth(2, r2) == nil)) { return alGet(bi, nth(1, r2)) }; return nil }()
		tb := func() any { if ((!(si == nil)) && (!(ti == nil)) && (!(ti == d)) && (!(si == d)) && (!(ti == si))) { return alVecRef(blocks, ti) }; return nil }()
		ttm := func() any {
			if ((!(tb == nil)) &&
				(xaAirBlkParams(tb) == nil) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "lv-wdisp")))) &&
				alTruthy(xaAirR3dbIvOkP(xaAirBlkInsts(tb), 0, alLen(xaAirBlkInsts(tb)), alSym("slow")))) {
				return xaAirBlkTerm(tb)
			} else {
				return nil
			}
		}()
		ttas := func() any {
			if ((!(ttm == nil)) &&
				alEqual(alStr(xaAirTermOp(ttm)), "br") &&
				(xaListLen(xaAirTermArgs(ttm)) == 3) &&
				(xaAirTermAttrs(ttm) == nil)) {
				return xaAirTermArgs(ttm)
			} else {
				return nil
			}
		}()
		fr := func() any { if (ttas == nil) { return nil }; return nth(1, ttas) }()
		sr2 := func() any { if (ttas == nil) { return nil }; return nth(2, ttas) }()
		fi := func() any {
			if (pairp(fr) &&
				alEq(alHead(fr), alSym("blk-ref")) &&
				pairp(sr2) &&
				alEq(alHead(sr2), alSym("blk-ref")) &&
				alEqual(nth(1, sr2), nth(1, r1)) &&
				alEqual(nth(2, sr2), nth(2, r1)) &&
				alEqual(nth(2, fr), nth(2, r1))) {
				return alGet(bi, nth(1, fr))
			} else {
				return nil
			}
		}()
		fb := func() any { if ((!(fi == nil)) && (!(fi == si)) && (!(fi == ti)) && (!(fi == d))) { return alVecRef(blocks, fi) }; return nil }()
		hit := alAnd(
			(!(fb == nil)),
			func() any {
				return alAnd(
					xaAirVHasAttrP(xaAirBlkAttrs(fb), "lv-bce-fh"),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(fb), "lv-wfh")))),
							func() any {
								return alAnd(
									xaAirR3dbReachOkP([]any{si}, map[any]any{}, blocks, bi, alSym("slow")),
									func() any {
										return xaAirR3dbReachOkP([]any{fi}, map[any]any{}, blocks, bi, alSym("fast"))
									},
								)
							},
						)
					},
				)
			},
		)
		nbk := func() any {
			if alTruthy(hit) {
				return xaAirMkBlk(
					d,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirMkTerm("jump", []any{r1}, xaAirTermSrc(tm), nil),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirR3dbScan(
			blocks,
			alWrap((d + 1)),
			nb,
			bi,
			alCons(nbk, acc),
			alOr(chg, func() any { return hit }),
		)
	}
}

// Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
func xaAirOptR3DropDupBceFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(nb < 4) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		r := xaAirR3dbScan(blocks, 0, nb, xaAirFnBlkidx(fn), nil, nil)
		if (!alTruthy(alTail(r))) {
			return fn
		} else {
			out := xaAirOptLFnCore(xaAirOptRebuildFn(fn, alHead(r)))
			if alTruthy(xaAirOptLoopFnOkP(out)) {
				return out
			} else {
				return fn
			}
		}
	}
}

