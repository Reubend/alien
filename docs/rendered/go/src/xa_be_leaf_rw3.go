// [Alien pure view (go) | 49 fns, 0 structs | 0 effectful]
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

// Analysis AV of operand o at the block defining-or-using name bn (via the current ref analysis an).
func xaBeLeafRwAv(an any, bn any, o any) any {
	bi := xaBeLeafIvBidx(an, bn)
	if (bi == nil) {
		return xaBeLeafIvTop()
	} else {
		return xaBeLeafIvAt(an, bi, o)
	}
}

// Cold reread instruction of an R3 cold block `cb`: either `((call.rt ...))` or `((= c (h.const (i k))) (call.rt ... c))`
// where the cold-sunk pure fixnum offset constant `c` is used solely as the call's offset operand.
func xaBeLeafRwR3ColdCall(ref any, cb any) any {
	ci := func() any { if (alTruthy(cb) && alTruthy(xaBeLeafRwColdP(cb))) { return xaBeLeafRbInsts(cb) }; return nil }()
	if (pairp(ci) && (alTail(ci) == nil) && (xaListLen(xaAirInstArgs(alHead(ci))) == 3)) {
		return alHead(ci)
	} else if (pairp(ci) && pairp(alTail(ci)) && (alTail(alTail(ci)) == nil)) {
		c0 := alHead(ci)
		call := nth(1, ci)
		ds := xaAirInstDsts(c0)
		cn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		a0 := func() any { if alEqual(xaBeLeafRwOp(c0), "h.const") { return xaBeLeafRwArg(c0, 0) }; return nil }()
		if (alTruthy(cn) &&
			(xaListLen(xaAirInstArgs(c0)) == 1) &&
			pairp(a0) &&
			alEq(alHead(a0), alSym("imm-i")) &&
			numberp(nth(1, a0)) &&
			alTruthy(xaBeLeafIvFixP(nth(1, a0))) &&
			(xaListLen(xaAirInstArgs(call)) == 3) &&
			alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(call, 2), cn)) &&
			(xaBeLeafRwNuses(ref, cn) == 1)) {
			return call
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Match the R3 transaction at join block jn: `(L O C sym w ld lb fits-names pv offv)` or nil.
func xaBeLeafRwR3Match(ref any, jn any) any {
	jb := xaBeLeafRwBlk(ref, jn)
	rs := func() any { if alTruthy(jb) { return xaBeLeafRwRefsTo(ref, jn) }; return nil }()
	two := alAnd(
		jb,
		func() any {
			return ((xaListLen(xaBeLeafRbParams(jb)) == 1) && (xaListLen(rs) == 2))
		},
	)
	c1 := func() any { if alTruthy(two) { return xaBeLeafRwBlk(ref, nth(0, alHead(rs))) }; return nil }()
	coldFirst := alAnd(c1, func() any { return xaBeLeafRwColdP(c1) })
	cn := func() any { if alTruthy(two) { return nth(0, func() any { if alTruthy(coldFirst) { return alHead(rs) }; return nth(1, rs) }()) }; return nil }()
	on := func() any { if alTruthy(two) { return nth(0, func() any { if alTruthy(coldFirst) { return nth(1, rs) }; return alHead(rs) }()) }; return nil }()
	cb := func() any { if alTruthy(cn) { return xaBeLeafRwBlk(ref, cn) }; return nil }()
	call := xaBeLeafRwR3ColdCall(ref, cb)
	sym := func() any { if alTruthy(call) { return xaBeLeafRwRtSym(call) }; return "" }()
	crs := func() any { if alTruthy(cn) { return xaBeLeafRwRefsTo(ref, cn) }; return nil }()
	ln := func() any { if (pairp(crs) && (alTail(crs) == nil) && (nth(1, alHead(crs)) == 2)) { return nth(0, alHead(crs)) }; return nil }()
	if (alTruthy(ln) &&
		alTruthy(call) &&
		(alEqual(sym, "rt_ffi_read_i64") || alEqual(sym, "rt_ffi_read_u64_be")) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, on, ln, 1)) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, cn, ln, 2)) &&
		alEqual(xaBeLeafRwJumpTgt(xaBeLeafRbTerm(cb), xaBeLeafRwD0(call)), jn)) {
		return xaBeLeafRwR3MatchLoad(ref, jn, ln, on, cn, sym, call)
	} else {
		return nil
	}
}

// Match the load block ln, the exact pure `ffok_` arm on, the fits test and the load/address/endian flow.
func xaBeLeafRwR3MatchLoad(ref any, jn any, ln any, on any, cn any, sym any, call any) any {
	signedP := alEqual(sym, "rt_ffi_read_i64")
	lb := xaBeLeafRwBlk(ref, ln)
	lta := xaAirTermArgs(xaBeLeafRbTerm(lb))
	fits := func() any { if alEqual(xaBeLeafRwTop(lb), "br") { return xaBeLeafRwVname(alHead(lta)) }; return nil }()
	fi := func() any { if alTruthy(fits) { return xaBeLeafRwDinst(ref, fits) }; return nil }()
	ob := xaBeLeafRwBlk(ref, on)
	oi := xaBeLeafRbInsts(ob)
	x := xaBeLeafRwFfokX(ref, oi, signedP)
	w := func() any {
		if (fi == nil) {
			return nil
		} else if alTruthy(signedP) {
			return xaBeLeafRwFitsI64W(ref, fi, alHead(oi))
		} else if (alEqual(xaBeLeafRwOp(fi), "l.ult") &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(fi, 1), 1152921504606846976))) {
			return xaBeLeafRwVname(xaBeLeafRwArg(fi, 0))
		} else {
			return nil
		}
	}()
	ld := func() any {
		if (w == nil) {
			return nil
		} else if alTruthy(signedP) {
			return w
		} else {
			bs := xaBeLeafRwDop(ref, w, "l.bswap")
			if alTruthy(bs) {
				return xaBeLeafRwVname(xaBeLeafRwArg(bs, 0))
			} else {
				return nil
			}
		}
	}()
	u64ArmOk := alOr(
		signedP,
		func() any {
			return alAnd(x, func() any { return xaBeLeafRwVarP(xaBeLeafRwArg(alHead(oi), 0), w) })
		},
	)
	if (alTruthy(x) &&
		alTruthy(w) &&
		alTruthy(ld) &&
		alTruthy(u64ArmOk) &&
		alTruthy(xaBeLeafRwJumpTgt(xaBeLeafRbTerm(ob), x)) &&
		alEqual(xaBeLeafRwJumpTgt(xaBeLeafRbTerm(ob), x), jn) &&
		(nth(2, nth(1, lta)) == nil) &&
		(nth(2, nth(2, lta)) == nil)) {
		return []any{ln, on, cn, sym, w, ld, fits, xaBeLeafRwArg(call, 1), xaBeLeafRwArg(call, 2)}
	} else {
		return nil
	}
}

// The `ffok_` arm body is EXACTLY `(= x (l.fix.word h))` (i64) or `(= h' (l.shl w 3)) (= x (l.fix.word h'))` (u64-be);
// returns x or nil (the `tag0` attribute is never trusted).
func xaBeLeafRwFfokX(ref any, oi any, signedP any) any {
	if (alTruthy(signedP) &&
		pairp(oi) &&
		(alTail(oi) == nil) &&
		alEqual(xaBeLeafRwOp(alHead(oi)), "l.fix.word")) {
		return xaBeLeafRwD0(alHead(oi))
	} else if ((!alTruthy(signedP)) &&
		pairp(oi) &&
		pairp(alTail(oi)) &&
		(alTail(alTail(oi)) == nil) &&
		alEqual(xaBeLeafRwOp(alHead(oi)), "l.shl") &&
		alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(alHead(oi), 1), 3)) &&
		alEqual(xaBeLeafRwOp(nth(1, oi)), "l.fix.word") &&
		alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(nth(1, oi), 0), xaBeLeafRwD0(alHead(oi))))) {
		return xaBeLeafRwD0(nth(1, oi))
	} else {
		return nil
	}
}

// `rt_ffi_read_i64` fits test `(l.eq (l.sar h 3) w)` with `h = (l.shl w 3)` that the `ffok_` fix.word boxes; returns w.
func xaBeLeafRwFitsI64W(ref any, fi any, fx any) any {
	s := func() any { if alEqual(xaBeLeafRwOp(fi), "l.eq") { return xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(fi, 0)), "l.sar") }; return nil }()
	h := func() any { if (alTruthy(s) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(s, 1), 3))) { return xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(s, 0)), "l.shl") }; return nil }()
	w := func() any { if (alTruthy(h) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(h, 1), 3))) { return xaBeLeafRwVname(xaBeLeafRwArg(h, 0)) }; return nil }()
	if (alTruthy(w) &&
		alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(fi, 1), w)) &&
		alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(fx, 0), xaBeLeafRwVname(xaBeLeafRwArg(s, 0))))) {
		return w
	} else {
		return nil
	}
}

// Address flow of load ld: `(base-word offset-word-or-nil disp-n)` for `(l.load i64 ptr d)` / `(l.loadx i64 ptr off 1 0)`
// with `ptr = (l.i64.to.ptr (l.shr wp 3))` carrying `("cap" "ffi")`, or nil.
func xaBeLeafRwLoadAddr(ref any, ld any) any {
	li := xaBeLeafRwDinst(ref, ld)
	op := func() any { if alTruthy(li) { return xaBeLeafRwOp(li) }; return "" }()
	pi := func() any {
		if (alTruthy(li) &&
			alTruthy(xaBeLeafOpTyP(xaBeLeafRwArg(li, 0), "i64")) &&
			alEqual(xaBeLeafRwDty(li), "i64")) {
			return xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(li, 1)), "l.i64.to.ptr")
		} else {
			return nil
		}
	}()
	cap_2 := func() any { if alTruthy(pi) { return xaAirVGetAttr(xaAirInstAttrs(pi), "cap") }; return nil }()
	bi := func() any { if (alTruthy(pi) && alTruthy(cap_2) && alEqual(alStr(alTail(cap_2)), "ffi")) { return xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(pi, 0)), "l.shr") }; return nil }()
	wp := func() any { if (alTruthy(bi) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(bi, 1), 3))) { return xaBeLeafRwVname(xaBeLeafRwArg(bi, 0)) }; return nil }()
	if (wp == nil) {
		return nil
	} else if (alEqual(op, "l.load") &&
		(xaListLen(xaAirInstArgs(li)) == 3) &&
		pairp(xaBeLeafRwArg(li, 2)) &&
		alEq(alHead(xaBeLeafRwArg(li, 2)), alSym("imm-i"))) {
		return []any{wp, nil, nth(1, xaBeLeafRwArg(li, 2))}
	} else if (alEqual(op, "l.loadx") &&
		(xaListLen(xaAirInstArgs(li)) == 5) &&
		alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(li, 3), 1)) &&
		alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(li, 4), 0))) {
		oi := xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(li, 2)), "l.sar")
		if (alTruthy(oi) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(oi, 1), 3))) {
			return []any{wp, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0)), nil}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1): tag-0 base and offset words, base
// `lo >= 8`, and an exact sum inside `[8, 2^63 - 8]` or a dominating positive `l.add` of congruent words.
func xaBeLeafRwR3SafeP(ref any, an any, m any) any {
	ld := nth(5, m)
	lbn := alHead(xaBeLeafRwDef(ref, ld))
	ad := xaBeLeafRwLoadAddr(ref, ld)
	cfg := alGet(an, "cfg")
	pv := nth(7, m)
	ov := nth(8, m)
	pvn := xaBeLeafRwVname(pv)
	ovn := xaBeLeafRwVname(ov)
	oc := func() any { if alTruthy(ovn) { return xaBeLeafRwDop(ref, ovn, "h.const") }; return nil }()
	cn := func() any {
		if (alTruthy(oc) &&
			pairp(xaBeLeafRwArg(oc, 0)) &&
			alEq(alHead(xaBeLeafRwArg(oc, 0)), alSym("imm-i"))) {
			return nth(1, xaBeLeafRwArg(oc, 0))
		} else {
			return nil
		}
	}()
	addrOk := alAnd(
		ad,
		func() any {
			return alAnd(
				pvn,
				func() any {
					return alAnd(
						ovn,
						func() any {
							return alAnd(
								alEqual(xaBeLeafIvCkey(cfg, nth(0, ad)), xaBeLeafIvVkey(cfg, pvn)),
								func() any {
									return func() any {
										if (nth(1, ad) == nil) {
											return alAnd(
												cn,
												func() any {
													return alAnd(xaBeLeafIvFixP(cn), func() any { return (cn == nth(2, ad)) })
												},
											)
										} else {
											return alEqual(xaBeLeafIvCkey(cfg, nth(1, ad)), xaBeLeafIvVkey(cfg, ovn))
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
	awp := func() any { if alTruthy(addrOk) { return xaBeLeafRwAv(an, lbn, []any{alSym("var"), nth(0, ad)}) }; return nil }()
	awo := func() any {
		if (!alTruthy(addrOk)) {
			return nil
		} else if (nth(1, ad) == nil) {
			return xaBeLeafIvConst((8 * cn))
		} else {
			return xaBeLeafRwAv(an, lbn, []any{alSym("var"), nth(1, ad)})
		}
	}()
	return alAnd(
		addrOk,
		func() any {
			return alAnd(
				xaBeLeafIvZ(awp),
				func() any {
					return alAnd(
						xaBeLeafIvZ(awo),
						func() any {
							return alAnd(
								(xaBeLeafIvLo(awp) >= 8),
								func() any {
									return alOr(
										(((xaBeLeafIvLo(awp) + xaBeLeafIvLo(awo)) >= 8) &&
											((xaBeLeafIvHi(awp) + xaBeLeafIvHi(awo)) <= (xaBeLeafIvP63() - 8))),
										func() any {
											return xaBeLeafRwSumGuardP(
												ref,
												an,
												lbn,
												nth(0, ad),
												nth(1, ad),
												func() any { if (nth(1, ad) == nil) { return (8 * cn) }; return nil }(),
											)
										},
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

// True when some `(= s (l.add a b))` with a congruent to the base word and b congruent to the offset word (or the
// immediate 8n), defined in a block that DOMINATES the load block, has `S(s) lo > 0` at the load block (a surviving
// dominating `(l.gt sum 0)` true edge). A sum computed in a sibling block carries that block's path refinement (for
// example `off > 0`), which never holds at a load the sibling does not dominate (Neon R1 CRITICAL-4).
func xaBeLeafRwSumGuardP(ref any, an any, lbn any, wp any, wo any, k any) any {
	return xaBeLeafRwSumGuardNs(ref, an, lbn, wp, wo, k, alGet(ref, "order"))
}

func xaBeLeafRwSumGuardNs(ref any, an any, lbn any, wp any, wo any, k any, ns any) any {
	if (ns == nil) {
		return nil
	} else if (alTruthy(func() any {
			bidx := xaBeLeafIvBidx(an, alHead(ns))
			lidx := xaBeLeafIvBidx(an, lbn)
			return alAnd(
				bidx,
				func() any {
					return alAnd(lidx, func() any { return xaBeLeafIvDomP(alGet(an, "idom"), bidx, lidx) })
				},
			)
		}()) &&
		alTruthy(xaBeLeafRwSumGuardIs(ref, an, lbn, wp, wo, k, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns)))))) {
		return true
	} else {
		return xaBeLeafRwSumGuardNs(ref, an, lbn, wp, wo, k, alTail(ns))
	}
}

func xaBeLeafRwSumGuardIs(ref any, an any, lbn any, wp any, wo any, k any, is any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(func() any {
		i := alHead(is)
		cfg := alGet(an, "cfg")
		a := xaBeLeafRwArg(i, 0)
		b := xaBeLeafRwArg(i, 1)
		return alAnd(
			alEqual(xaBeLeafRwOp(i), "l.add"),
			func() any {
				return alAnd(
					xaBeLeafRwVname(a),
					func() any {
						return alAnd(
							alEqual(xaBeLeafIvCkey(cfg, xaBeLeafRwVname(a)), xaBeLeafIvCkey(cfg, wp)),
							func() any {
								return alAnd(
									func() any {
										if (wo == nil) {
											return xaBeLeafRwImmP(b, k)
										} else {
											return alAnd(
												xaBeLeafRwVname(b),
												func() any {
													return alEqual(xaBeLeafIvCkey(cfg, xaBeLeafRwVname(b)), xaBeLeafIvCkey(cfg, wo))
												},
											)
										}
									}(),
									func() any {
										return (xaBeLeafIvLo(xaBeLeafRwAv(an, lbn, []any{alSym("var"), xaBeLeafRwD0(i)})) > 0)
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaBeLeafRwSumGuardIs(ref, an, lbn, wp, wo, k, alTail(is))
	}
}

// Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
// `-> int` return-guard exemption, an R4 diamond head, or the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond (each
// head is then re-matched exactly by the collapse, and the empty-closure check rejects any arm left uncollapsed).
// Returns `(guards words tags)` (the R4 heads' tags, swept with their compares after the collapse) or 'fail.
func xaBeLeafRwR3Closure(ref any, pset any, r any, ss any, gs any, ws any) any {
	return xaBeLeafRwR3ClosureT(ref, pset, r, ss, gs, ws, nil)
}

func xaBeLeafRwR3ClosureT(ref any, pset any, r any, ss any, gs any, ws any, ts any) any {
	if (ss == nil) {
		return []any{gs, ws, ts}
	} else {
		s := alHead(ss)
		i := nth(2, s)
		if alTruthy(xaBeLeafRwEdgeSiteP(ref, s, r, pset)) {
			return xaBeLeafRwR3ClosureT(ref, pset, r, alTail(ss), gs, ws, ts)
		} else if (alEq(nth(1, s), alSym("term")) && alEqual(alStr(xaAirTermOp(i)), "ret")) {
			return xaBeLeafRwR3ClosureT(ref, pset, r, alTail(ss), gs, ws, ts)
		} else if (alEq(nth(1, s), alSym("inst")) &&
			alEqual(xaBeLeafRwOp(i), "call.rt") &&
			alEqual(xaBeLeafRwRtSym(i), "rt_w1d_val_to_low_u64")) {
			return xaBeLeafRwR3ClosureT(ref, pset, r, alTail(ss), gs, ws, ts)
		} else if (alEq(nth(1, s), alSym("inst")) && alEqual(xaBeLeafRwOp(i), "l.val.bits")) {
			w := xaBeLeafRwD0(i)
			g := xaBeLeafRwIntGuard(ref, w)
			wt := xaBeLeafRwU64W(ref, w, xaBeLeafRwSites(ref, w), nil)
			if ((g == nil) && alEq(wt, alSym("fail"))) {
				return alSym("fail")
			} else {
				return xaBeLeafRwR3ClosureT(
					ref,
					pset,
					r,
					alTail(ss),
					func() any { if alTruthy(g) { return alCons(g, gs) }; return gs }(),
					alCons(w, ws),
					func() any { if alEq(wt, alSym("fail")) { return ts }; return xaAppendFast(wt, ts) }(),
				)
			}
		} else {
			return alSym("fail")
		}
	}
}

// (R3) Wide-read collapse at join jn: replace the join parameter by the raw loaded word (sort `i64-raw`, return
// provenance signed for `rt_ffi_read_i64`, unsigned for `rt_ffi_read_u64_be`), delete the pure `ffok_` arm and the
// cold reread (unobservable under the stable-storage precondition and the nontrapping-read proof), and consume every
// use of the parameter in the same transaction.
func xaBeLeafRwR3(ref any, jn any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	m := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafRwR3Match(ref1, jn) }()
	r := func() any { if alTruthy(m) { return alHead(alHead(xaBeLeafRbParams(xaBeLeafRwBlk(ref1, jn)))) }; return nil }()
	pset := func() any { if alTruthy(r) { return xaBeLeafRwPassClosure(ref1, []any{r}) }; return nil }()
	cl := func() any { if (alTruthy(m) && alTruthy(xaBeLeafRwR3SafeP(ref1, an, m))) { return xaBeLeafRwR3Closure(ref1, pset, r, xaBeLeafRwSites(ref1, r), nil, nil) }; return alSym("fail") }()
	if alEq(cl, alSym("fail")) {
		return alSym("fail")
	} else {
		w := nth(4, m)
		r1 := xaBeLeafRwFoldGuards(ref1, nth(0, cl))
		r2 := xaBeLeafRwCollapseQ(r1, r, xaBeLeafRwDiamondHeads(r1, r, alGet(r1, "order"), nil, nil))
		sw := xaAppendFast(xaBeLeafRwTagEqs(ref1, nth(2, cl), nil), xaAppendFast(nth(2, cl), nth(1, cl)))
		r3 := func() any { if alEq(r2, alSym("fail")) { return alSym("fail") }; return xaBeLeafRwSweep(xaBeLeafRwR3Apply(r2, jn, m, r, w), sw) }()
		if (alEq(r3, alSym("fail")) ||
			(!(alTruthy(xaBeLeafRwClosureEmptyP(r3, alCons(w, xaBeLeafRwListRm(pset, r))))))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(
				xaBeLeafRwLog(
					alPut(xaBeLeafRwRetypeAll(r3, xaBeLeafRwListRm(pset, r), "i64"), "rp", xaBeLeafRwRpAll(
						alGet(r3, "rp"),
						alCons(w, xaBeLeafRwListRm(pset, r)),
						func() any { if alEqual(nth(3, m), "rt_ffi_read_i64") { return alSym("signed") }; return alSym("unsigned") }(),
					)),
					[]any{alSym("r3"), jn, nth(3, m)},
				),
			)
		}
	}
}

func xaBeLeafRwRpAll(m any, ns any, v any) any {
	if (ns == nil) {
		return m
	} else {
		return xaBeLeafRwRpAll(alPut(m, alHead(ns), v), alTail(ns), v)
	}
}

func xaBeLeafRwFoldGuards(ref any, gs any) any {
	if (gs == nil) {
		return ref
	} else {
		return xaBeLeafRwFoldGuards(xaBeLeafRwGuardFoldKeep(ref, alHead(gs)), alTail(gs))
	}
}

// Apply the matched R3 footprint: L jumps to J, O and C are deleted, J's parameter becomes the word w, and the dead
// fits chain and the parameter's dead words are swept.
func xaBeLeafRwR3Apply(ref any, jn any, m any, r any, w any) any {
	jb := xaBeLeafRwBlk(ref, jn)
	r1 := xaBeLeafRwPutBlk(
		ref,
		xaBeLeafRbMk(jn, nil, xaBeLeafRbInsts(jb), xaBeLeafRbTerm(jb), xaBeLeafRbAttrs(jb)),
	)
	r2 := xaBeLeafRwSetTerm(
		r1,
		nth(0, m),
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jn, nil}}, nil, nil),
	)
	r3 := xaBeLeafRwRmBlks(r2, []any{nth(1, m), nth(2, m)})
	r4 := xaBeLeafRwSubst(r3, r, []any{alSym("var"), w})
	return xaBeLeafRwSweep(r4, xaBeLeafRwR3Chain(r4, nth(6, m), nil))
}

// The fits compare and its pure operand chain (sar/shl of w), collected by name.
func xaBeLeafRwR3Chain(ref any, fits any, acc any) any {
	i := func() any { if alTruthy(fits) { return xaBeLeafRwDinst(ref, fits) }; return nil }()
	if ((i == nil) ||
		(!alTruthy(xaBeLeafRwPureP(i))) ||
		alTruthy(member(fits, acc)) ||
		(xaListLen(acc) > 4)) {
		return acc
	} else {
		return xaBeLeafRwR3Chain(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 0)), alCons(fits, acc))
	}
}

// (R5) `(ret (call.rt (sym rt_w1d_u64_to_val) r))` whose box is read only by that `ret` of a C `-> u64` export:
// return r (sort `i64-raw`, `rp = unsigned`).
func xaBeLeafRwR5(ref any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	ta := func() any { if (alTruthy(b) && alEqual(xaBeLeafRwTop(b), "ret")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
	v := func() any { if (alTruthy(ta) && (alTail(ta) == nil)) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	ci := func() any { if alTruthy(v) { return xaBeLeafRwDinst(ref, v) }; return nil }()
	if ((ci == nil) ||
		(!(alEqual(alGet(ref, "cret"), "u64"))) ||
		(!(alEqual(xaBeLeafRwRtSym(ci), "rt_w1d_u64_to_val"))) ||
		(!(xaListLen(xaAirInstArgs(ci)) == 2)) ||
		(!(xaBeLeafRwNuses(ref, v) == 1)) ||
		(xaBeLeafRwVname(xaBeLeafRwArg(ci, 1)) == nil)) {
		return alSym("fail")
	} else {
		x := xaBeLeafRwArg(ci, 1)
		return xaBeLeafRwDirty(
			xaBeLeafRwLog(
				alPut(xaBeLeafRwDelDef(
					xaBeLeafRwSetTerm(ref, bn, xaAirMkTerm("ret", []any{x}, nil, nil)),
					v,
					alSym("r5"),
				), "rp", alPut(alGet(ref, "rp"), xaBeLeafRwVname(x), alSym("unsigned"))),
				[]any{alSym("r5"), bn},
			),
		)
	}
}

// Canonical `val-bool` immediate of a `h.const t` / `h.const nil` value name, or nil.
func xaBeLeafRwBoolConst(ref any, n any) any {
	i := xaBeLeafRwDop(ref, n, "h.const")
	if (i == nil) {
		return nil
	} else if alEqual(xaBeLeafRwArg(i, 0), []any{alSym("imm-t")}) {
		return []any{alSym("imm-i"), 1}
	} else if alEqual(xaBeLeafRwArg(i, 0), []any{alSym("imm-nil")}) {
		return []any{alSym("imm-i"), 0}
	} else {
		return nil
	}
}

// Canonical operand of a `val-bool` producer operand o (constant or member of the `val-bool` set), or nil.
func xaBeLeafRwVbOp(ref any, o any) any {
	n := xaBeLeafRwVname(o)
	if (n == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwBoolConst(ref, n)) {
		return xaBeLeafRwBoolConst(ref, n)
	} else if alHas(func() any { if (alGet(ref, "vb") == nil) { return map[any]any{} }; return alGet(ref, "vb") }(), n) {
		return o
	} else {
		return nil
	}
}

// (R7) Canonicalize the `val` select sn of two `val-bool` operands to an `i64` select of `{0, 1}` words, rewriting its
// whole consumer closure (`ret`, truthiness tests) in the same transaction.
func xaBeLeafRwR7(ref any, sn any) any {
	si := xaBeLeafRwDop(ref, sn, "l.select")
	o1 := func() any { if alTruthy(si) { return xaBeLeafRwVbOp(ref, xaBeLeafRwArg(si, 1)) }; return nil }()
	o2 := func() any { if alTruthy(si) { return xaBeLeafRwVbOp(ref, xaBeLeafRwArg(si, 2)) }; return nil }()
	ws := func() any { if (alTruthy(o1) && alTruthy(o2) && alEqual(xaBeLeafRwDty(si), "val")) { return xaBeLeafRwBoolClosure(ref, []any{sn}, []any{sn}, nil) }; return alSym("fail") }()
	if alEq(ws, alSym("fail")) {
		return alSym("fail")
	} else {
		r1 := xaBeLeafRwRetypeDst(ref, sn, "i64", []any{xaBeLeafRwArg(si, 0), o1, o2})
		r2 := xaBeLeafRwTruthyRewrite(r1, ws)
		if (!(alTruthy(xaBeLeafRwClosureEmptyP(r2, []any{sn})))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(
				xaBeLeafRwLog(
					alPut(r2, "vb", xaBeLeafRwSetAdd(alGet(r2, "vb"), []any{sn})),
					[]any{alSym("r7"), sn},
				),
			)
		}
	}
}

// Uniform AIR return type of C return type cret: `"f64"` for `f64`, `"i64"` for every other admitted type.
func xaBeLeafRwUniformRet(cret any) any {
	if alEqual(cret, "f64") {
		return "f64"
	} else {
		return "i64"
	}
}

// AIR type of SSA name n in ref ("" when unknown).
func xaBeLeafRwTy(ref any, n any) any {
	d := xaBeLeafRwDef(ref, n)
	if (d == nil) {
		return ""
	} else if alEq(alTail(d), alSym("param")) {
		return alStr(xaAirVParamType(xaBeLeafRwFindParam(xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(d))), n)))
	} else {
		return xaBeLeafRwDty(alTail(d))
	}
}

// Sort class of the `ret` operand name v at block bn: `('fx n-or-nil av)` (`val-fx`, with the constant n of an
// in-range `h.const`), `('vb)`, `('bool k)` (a `t`/`nil` constant), `('raw rp av)` (`i64-raw` with provenance),
// `('f64)`, or nil (no sort: declines).
func xaBeLeafRwRetClass(ref any, an any, bn any, v any) any {
	ty := xaBeLeafRwTy(ref, v)
	hc := xaBeLeafRwDop(ref, v, "h.const")
	av := xaBeLeafRwAv(an, bn, []any{alSym("var"), v})
	if alEqual(ty, "f64") {
		return []any{alSym("f64")}
	} else if (alEqual(ty, "i64") &&
		alHas(func() any { if (alGet(ref, "vb") == nil) { return map[any]any{} }; return alGet(ref, "vb") }(), v)) {
		return []any{alSym("vb")}
	} else if alEqual(ty, "i64") {
		if alHas(alGet(ref, "rp"), v) {
			return []any{alSym("raw"), alGet(alGet(ref, "rp"), v), av}
		} else {
			return nil
		}
	} else if (alEqual(ty, "val") && alTruthy(hc) && alTruthy(xaBeLeafRwBoolConst(ref, v))) {
		return []any{alSym("bool"), nth(1, xaBeLeafRwBoolConst(ref, v))}
	} else if (alEqual(ty, "val") &&
		alTruthy(hc) &&
		pairp(xaBeLeafRwArg(hc, 0)) &&
		alEq(alHead(xaBeLeafRwArg(hc, 0)), alSym("imm-i")) &&
		alTruthy(xaBeLeafIvFixP(nth(1, xaBeLeafRwArg(hc, 0))))) {
		return []any{alSym("fx"), nth(1, xaBeLeafRwArg(hc, 0)), av}
	} else if (alEqual(ty, "val") && alTruthy(xaBeLeafIvZ(av))) {
		return []any{alSym("fx"), nil, av}
	} else {
		return nil
	}
}

// Conversion plan of class cl for C return type cret: `('imm n)`, `('var)`, `('sar)`, `('chk-sar lo hi)` (tagged
// word range then `sar 3`), `('chk-s lo hi)` / `('chk-u hi)` (raw word range), or nil (declines).
func xaBeLeafRwR6Plan(cl any, cret any) any {
	k := func() any { if pairp(cl) { return alHead(cl) }; return nil }()
	if (k == nil) {
		if alEqual(cret, "void") {
			return []any{alSym("imm"), 0}
		} else {
			return nil
		}
	} else if alEqual(cret, "void") {
		return []any{alSym("imm"), 0}
	} else if alEqual(cret, "f64") {
		if alEq(k, alSym("f64")) {
			return []any{alSym("var")}
		} else {
			return nil
		}
	} else if alEqual(cret, "bool") {
		if alEq(k, alSym("vb")) {
			return []any{alSym("var")}
		} else if alEq(k, alSym("fx")) {
			return []any{alSym("imm"), 1}
		} else if alEq(k, alSym("bool")) {
			return []any{alSym("imm"), nth(1, cl)}
		} else {
			return nil
		}
	} else if alEq(k, alSym("fx")) {
		return xaBeLeafRwR6Fx(nth(1, cl), nth(2, cl), cret)
	} else if alEq(k, alSym("raw")) {
		return xaBeLeafRwR6Raw(nth(1, cl), nth(2, cl), cret)
	} else {
		return nil
	}
}

func xaBeLeafRwR6Fx(n any, av any, cret any) any {
	rng := func() any {
		if (alEqual(cret, "i64") || alEqual(cret, "int")) {
			return []any{xaBeLeafIvSmin(), xaBeLeafIvSmax()}
		} else if alEqual(cret, "u64") {
			return []any{0, xaBeLeafIvSmax()}
		} else if alEqual(cret, "i32") {
			return []any{(0 - xaBeLeafIvPow2(34)), (xaBeLeafIvPow2(34) - 8)}
		} else if alEqual(cret, "u32") {
			return []any{0, (xaBeLeafIvPow2(35) - 8)}
		} else {
			return nil
		}
	}()
	lo := func() any { if alTruthy(rng) { return nth(0, rng) }; return 0 }()
	hi := func() any { if alTruthy(rng) { return nth(1, rng) }; return 0 }()
	if (rng == nil) {
		return nil
	} else if (alTruthy(n) && ((8 * n) >= lo) && ((8 * n) <= hi)) {
		return []any{alSym("imm"), n}
	} else if ((xaBeLeafIvLo(av) >= lo) && (xaBeLeafIvHi(av) <= hi)) {
		return []any{alSym("sar")}
	} else {
		return []any{alSym("chk-sar"), lo, hi}
	}
}

func xaBeLeafRwSInP(av any, lo any, hi any) any {
	return ((xaBeLeafIvLo(av) >= lo) && (xaBeLeafIvHi(av) <= hi))
}

func xaBeLeafRwR6Raw(rp any, av any, cret any) any {
	m63 := xaBeLeafIvSmax()
	m31 := (xaBeLeafIvPow2(31) - 1)
	m32 := (xaBeLeafIvPow2(32) - 1)
	n31 := (0 - xaBeLeafIvPow2(31))
	if (alEqual(cret, "i64") || alEqual(cret, "int")) {
		if alEq(rp, alSym("signed")) {
			return []any{alSym("var")}
		} else if (xaBeLeafIvUhi(av) <= m63) {
			return []any{alSym("var")}
		} else {
			return []any{alSym("chk-u"), m63}
		}
	} else if alEqual(cret, "u64") {
		if alEq(rp, alSym("unsigned")) {
			return []any{alSym("var")}
		} else if (xaBeLeafIvLo(av) >= 0) {
			return []any{alSym("var")}
		} else {
			return []any{alSym("chk-u"), m63}
		}
	} else if alEqual(cret, "i32") {
		if alEq(rp, alSym("signed")) {
			if alTruthy(xaBeLeafRwSInP(av, n31, m31)) {
				return []any{alSym("var")}
			} else {
				return []any{alSym("chk-s"), n31, m31}
			}
		} else if (xaBeLeafIvUhi(av) <= m31) {
			return []any{alSym("var")}
		} else {
			return []any{alSym("chk-u"), m31}
		}
	} else if alEqual(cret, "u32") {
		if alTruthy(func() any { if alEq(rp, alSym("signed")) { return xaBeLeafRwSInP(av, 0, m32) }; return (xaBeLeafIvUhi(av) <= m32) }()) {
			return []any{alSym("var")}
		} else {
			return []any{alSym("chk-u"), m32}
		}
	} else {
		return nil
	}
}

// Fresh names `(n1 n2 ...)` from bases, threading ref: returns `(names . ref)`.
func xaBeLeafRwFreshes(ref any, bases any, acc any) any {
	if (bases == nil) {
		return alCons(reverse(acc), ref)
	} else {
		r := xaBeLeafRwFresh(ref, alHead(bases))
		return xaBeLeafRwFreshes(alTail(r), alTail(bases), alCons(alHead(r), acc))
	}
}

// Instruction `(= (d ty) (op args...))`.
func xaBeLeafRwMk(d any, ty any, op any, args any) any {
	return xaAirMkInst([]any{[]any{d, ty}}, op, args, nil, nil, nil)
}

// Range-check instructions on word operand x for `x in [lo, hi]` (signed view; `lo = 0` folds to one unsigned
// compare) or unsigned `x <= hi` (lo nil): `(insts . ck-name)`, threading fresh names from base.
func xaBeLeafRwChkInsts(ref any, base any, x any, lo any, hi any) any {
	fr := xaBeLeafRwFreshes(ref, []any{alCat(base, "_rca"), alCat(base, "_rck")}, nil)
	a := nth(0, alHead(fr))
	ck := nth(1, alHead(fr))
	if ((lo == nil) || (lo == 0)) {
		return []any{
			alTail(fr),
			[]any{xaBeLeafRwMk(ck, "b1", "l.ule", []any{x, []any{alSym("imm-i"), hi}})},
			ck,
		}
	} else {
		return []any{
			alTail(fr),
			[]any{
				xaBeLeafRwMk(a, "i64", "l.sub", []any{x, []any{alSym("imm-i"), lo}}),
				xaBeLeafRwMk(ck, "b1", "l.ule", []any{[]any{alSym("var"), a}, []any{alSym("imm-i"), (hi - lo)}}),
			},
			ck,
		}
	}
}

// (R6) Lower the C-ABI return conversion of the reachable `ret` of block bn in that block (Section 3.4 return matrix);
// an unproven range inserts a `PRE` range check whose failure edge enters a fresh cold `(trap "leaf_bail")` block
// (the R0 bail block), legal only at `touched-effect == false`.
func xaBeLeafRwR6(ref any, bn any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	b := xaBeLeafRwBlk(ref1, bn)
	ta := func() any { if (alTruthy(b) && alEqual(xaBeLeafRwTop(b), "ret")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
	v := func() any { if (alTruthy(ta) && (alTail(ta) == nil)) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	done := alHas(func() any { if (alGet(ref1, "conv") == nil) { return map[any]any{} }; return alGet(ref1, "conv") }(), bn)
	cret := alGet(ref1, "cret")
	plan := func() any {
		if (alTruthy(v) && (!alTruthy(done)) && (!(alEq(an, alSym("fail"))))) {
			return xaBeLeafRwR6Plan(xaBeLeafRwRetClass(ref1, an, bn, v), cret)
		} else if (alTruthy(ta) && (!alTruthy(done)) && alEqual(cret, "void")) {
			return []any{alSym("imm"), 0}
		} else {
			return nil
		}
	}()
	if (plan == nil) {
		return alSym("fail")
	} else if ((alLen(alStr(alHead(plan))) >= 3) &&
		alEqual(alSub(alStr(alHead(plan)), 0, 3), "chk") &&
		(alHas(xaBeLeafRwTouched(ref1), bn) || alTruthy(xaBeLeafRwNonpreBlkP(b)))) {
		return alSym("fail")
	} else {
		return xaBeLeafRwDirty(
			xaBeLeafRwLog(
				xaBeLeafRwConvAdd(xaBeLeafRwR6Apply(ref1, bn, b, v, plan), bn),
				[]any{alSym("r6"), bn, alHead(plan)},
			),
		)
	}
}

// Apply conversion plan to ret block bn returning v.
func xaBeLeafRwR6Apply(ref any, bn any, b any, v any, plan any) any {
	k := alHead(plan)
	is := xaBeLeafRbInsts(b)
	if alEq(k, alSym("imm")) {
		return xaBeLeafRwSetTerm(
			ref,
			bn,
			xaAirMkTerm("ret", []any{[]any{alSym("imm-i"), nth(1, plan)}}, nil, nil),
		)
	} else if alEq(k, alSym("var")) {
		return ref
	} else if alEq(k, alSym("sar")) {
		fr := xaBeLeafRwFreshes(ref, []any{alCat(bn, "_rcw"), alCat(bn, "_rcd")}, nil)
		w := nth(0, alHead(fr))
		d := nth(1, alHead(fr))
		return xaBeLeafRwPutBlk(
			alTail(fr),
			xaBeLeafRbMk(
				bn,
				xaBeLeafRbParams(b),
				xaAppendFast(
					is,
					[]any{
						xaBeLeafRwMk(w, "i64", "l.val.bits", []any{[]any{alSym("var"), v}}),
						xaBeLeafRwMk(d, "i64", "l.sar", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 3}}),
					},
				),
				xaAirMkTerm("ret", []any{[]any{alSym("var"), d}}, nil, nil),
				xaBeLeafRbAttrs(b),
			),
		)
	} else {
		return xaBeLeafRwR6Chk(ref, bn, b, v, plan)
	}
}

// Range-checked conversion: block bn ends `br ck ok bail`, `ok` returns the converted word, `bail` is cold
// `(trap "leaf_bail")`.
func xaBeLeafRwR6Chk(ref any, bn any, b any, v any, plan any) any {
	sarP := alEq(alHead(plan), alSym("chk-sar"))
	fr := xaBeLeafRwFreshes(
		ref,
		[]any{alCat(bn, "_rcw"), alCat(bn, "_rcd"), alCat(bn, "_rok"), alCat(bn, "_rbail")},
		nil,
	)
	w := nth(0, alHead(fr))
	d := nth(1, alHead(fr))
	okn := nth(2, alHead(fr))
	bln := nth(3, alHead(fr))
	x := func() any { if alTruthy(sarP) { return []any{alSym("var"), w} }; return []any{alSym("var"), v} }()
	ci := xaBeLeafRwChkInsts(
		alTail(fr),
		bn,
		x,
		func() any { if alEq(alHead(plan), alSym("chk-u")) { return nil }; return nth(1, plan) }(),
		func() any { if alEq(alHead(plan), alSym("chk-u")) { return nth(1, plan) }; return nth(2, plan) }(),
	)
	pre := func() any { if alTruthy(sarP) { return []any{xaBeLeafRwMk(w, "i64", "l.val.bits", []any{[]any{alSym("var"), v}})} }; return nil }()
	r1 := xaBeLeafRwPutBlk(
		nth(0, ci),
		xaBeLeafRbMk(
			bn,
			xaBeLeafRbParams(b),
			xaAppendFast(xaBeLeafRbInsts(b), xaAppendFast(pre, nth(1, ci))),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), nth(2, ci)},
					[]any{alSym("blk-ref"), okn, nil},
					[]any{alSym("blk-ref"), bln, nil},
				},
				nil,
				nil,
			),
			xaBeLeafRbAttrs(b),
		),
	)
	r2 := xaBeLeafRwPutBlk(
		r1,
		xaBeLeafRbMk(
			okn,
			nil,
			func() any { if alTruthy(sarP) { return []any{xaBeLeafRwMk(d, "i64", "l.sar", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 3}})} }; return nil }(),
			xaAirMkTerm(
				"ret",
				[]any{func() any { if alTruthy(sarP) { return []any{alSym("var"), d} }; return []any{alSym("var"), v} }()},
				nil,
				nil,
			),
			nil,
		),
	)
	r3 := xaBeLeafRwPutBlk(r2, xaBeLeafRbMk(bln, nil, nil, xaBeLeafRwBailTerm(), []any{"cold"}))
	return xaBeLeafRwConvAdd(
		xaBeLeafRwLog(
			xaBeLeafRwLog(
				alPut(r3, "order", xaBeLeafRwSplice(alGet(r3, "order"), bn, []any{bn, okn, bln})),
				[]any{alSym("r0"), bln, alSym("bail")},
			),
			[]any{alSym("r6ok"), okn},
		),
		okn,
	)
}

// Mark ret block bn converted.
func xaBeLeafRwConvAdd(ref any, bn any) any {
	return alPut(ref, "conv", alPut(func() any { if (alGet(ref, "conv") == nil) { return map[any]any{} }; return alGet(ref, "conv") }(), bn, true))
}

// Ret blocks of ref, in order.
func xaBeLeafRwRetBlks(ref any, ns any) any {
	return xaBeLeafRwRetBlksAcc(ref, ns, nil)
}

func xaBeLeafRwRetBlksAcc(ref any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if alEqual(xaBeLeafRwTop(xaBeLeafRwBlk(ref, alHead(ns))), "ret") {
		return xaBeLeafRwRetBlksAcc(ref, alTail(ns), alCons(alHead(ns), acc))
	} else {
		return xaBeLeafRwRetBlksAcc(ref, alTail(ns), acc)
	}
}

// True when the ret operand of block bn has the uniform type ty.
func xaBeLeafRwRetTyOkP(ref any, bn any, ty any) any {
	ta := xaAirTermArgs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn)))
	o := func() any { if pairp(ta) { return alHead(ta) }; return nil }()
	return alAnd(
		pairp(ta),
		func() any {
			return alAnd(
				(alTail(ta) == nil),
				func() any {
					return func() any {
						if (pairp(o) && alEq(alHead(o), alSym("imm-i"))) {
							return alEqual(ty, "i64")
						} else if alTruthy(xaBeLeafRwVname(o)) {
							return alEqual(xaBeLeafRwTy(ref, xaBeLeafRwVname(o)), ty)
						} else {
							return nil
						}
					}()
				},
			)
		},
	)
}

// (R6, final) Once every reachable `ret` is converted, the function return type becomes the uniform type.
func xaBeLeafRwR6Final(ref any) any {
	ty := xaBeLeafRwUniformRet(alGet(ref, "cret"))
	rb := xaBeLeafRwRetBlks(ref, alGet(ref, "order"))
	conv := func() any { if (alGet(ref, "conv") == nil) { return map[any]any{} }; return alGet(ref, "conv") }()
	if (pairp(rb) && alTruthy(xaBeLeafRwAllConvP(ref, rb, conv, ty))) {
		return xaBeLeafRwDirty(xaBeLeafRwLog(alPut(ref, "rets", []any{ty}), []any{alSym("r6"), alSym("final"), ty}))
	} else {
		return alSym("fail")
	}
}

func xaBeLeafRwAllConvP(ref any, rb any, conv any, ty any) any {
	if (rb == nil) {
		return true
	} else if (alHas(conv, alHead(rb)) && alTruthy(xaBeLeafRwRetTyOkP(ref, alHead(rb), ty))) {
		return xaBeLeafRwAllConvP(ref, alTail(rb), conv, ty)
	} else {
		return nil
	}
}

// Instruction attrs without keys ks.
func xaBeLeafRwAttrsRm(as any, ks any) any {
	return xaBeLeafRwAttrsRmAcc(as, ks, nil)
}

func xaBeLeafRwAttrsRmAcc(as any, ks any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else if (pairp(alHead(as)) && alTruthy(member(alStr(alHead(alHead(as))), ks))) {
		return xaBeLeafRwAttrsRmAcc(alTail(as), ks, acc)
	} else if alTruthy(member(alStr(alHead(as)), ks)) {
		return xaBeLeafRwAttrsRmAcc(alTail(as), ks, acc)
	} else {
		return xaBeLeafRwAttrsRmAcc(alTail(as), ks, alCons(alHead(as), acc))
	}
}

// W2 witness of divisor dv at block dbn: a surviving zero test `(l.ne x 0)` (true edge) / `(l.eq x 0)` (false edge)
// on dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
// that single incoming reference and dominates dbn. Returns `('w2 . sar-p)` or nil.
func xaBeLeafRwW2(ref any, an any, dbn any, dv any) any {
	return xaBeLeafRwW2Ns(ref, an, dbn, dv, alGet(ref, "order"))
}

func xaBeLeafRwW2Ns(ref any, an any, dbn any, dv any, ns any) any {
	if (ns == nil) {
		return nil
	} else {
		r := xaBeLeafRwW2At(ref, an, dbn, dv, alHead(ns))
		if alTruthy(r) {
			return r
		} else {
			return xaBeLeafRwW2Ns(ref, an, dbn, dv, alTail(ns))
		}
	}
}

func xaBeLeafRwW2At(ref any, an any, dbn any, dv any, tn any) any {
	b := xaBeLeafRwBlk(ref, tn)
	ta := func() any { if alEqual(xaBeLeafRwTop(b), "br") { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
	ci := func() any { if alTruthy(ta) { return xaBeLeafRwDinst(ref, xaBeLeafRwVname(alHead(ta))) }; return nil }()
	op := func() any { if alTruthy(ci) { return xaBeLeafRwOp(ci) }; return "" }()
	x := func() any {
		if (alTruthy(ci) &&
			(alEqual(op, "l.ne") || alEqual(op, "l.eq")) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1), 0))) {
			return xaBeLeafRwVname(xaBeLeafRwArg(ci, 0))
		} else {
			return nil
		}
	}()
	nz := func() any { if alTruthy(x) { return nth(1, func() any { if alEqual(op, "l.ne") { return nth(1, ta) }; return nth(2, ta) }()) }; return nil }()
	cfg := func() any { if alEq(an, alSym("fail")) { return nil }; return alGet(an, "cfg") }()
	si := xaBeLeafRwDop(ref, dv, "l.sar")
	sarP := alAnd(
		x,
		func() any {
			return alAnd(
				cfg,
				func() any {
					return alAnd(
						si,
						func() any {
							return alAnd(
								xaBeLeafRwImmP(xaBeLeafRwArg(si, 1), 3),
								func() any {
									return alAnd(
										xaBeLeafRwVname(xaBeLeafRwArg(si, 0)),
										func() any {
											return alAnd(
												alEqual(xaBeLeafIvCkey(cfg, x), xaBeLeafIvCkey(cfg, xaBeLeafRwVname(xaBeLeafRwArg(si, 0)))),
												func() any {
													return xaBeLeafIvZ(xaBeLeafRwAv(an, tn, []any{alSym("var"), x}))
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	if (alTruthy(nz) &&
		alTruthy(cfg) &&
		(alEqual(x, dv) || alTruthy(sarP)) &&
		alTruthy(xaBeLeafRwSingleEntryP(
			ref,
			nz,
			tn,
			func() any { if alEqual(op, "l.ne") { return 1 }; return 2 }(),
		)) &&
		alTruthy(xaBeLeafIvBidx(an, nz)) &&
		alTruthy(xaBeLeafIvBidx(an, dbn)) &&
		alTruthy(xaBeLeafIvDomP(alGet(an, "idom"), xaBeLeafIvBidx(an, nz), xaBeLeafIvBidx(an, dbn)))) {
		return alCons(alSym("w2"), sarP)
	} else {
		return nil
	}
}

// The divisor value itself through single-source block parameters (a non-entry parameter every incoming reference
// of which passes the same SSA value is that value).
func xaBeLeafRwAliasSrc(ref any, nm any, fuel any) any {
	d := xaBeLeafRwDef(ref, nm)
	src := func() any {
		if (alTruthy(d) &&
			alEq(alTail(d), alSym("param")) &&
			(!(alEqual(alHead(d), alHead(alGet(ref, "order"))))) &&
			(fuel > 0)) {
			return xaBeLeafRwSingleSrc(
				xaBeLeafRwRefsTo(ref, alHead(d)),
				xaBeLeafRwPidx(xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(d))), nm, 0),
				nil,
			)
		} else {
			return nil
		}
	}()
	if alTruthy(src) {
		return xaBeLeafRwAliasSrc(ref, src, alWrap((fuel - 1)))
	} else {
		return nm
	}
}

func xaBeLeafRwSingleSrc(rs any, j any, acc any) any {
	if (rs == nil) {
		return acc
	} else if alTruthy(func() any {
		a := xaBeLeafRwVname(nth(j, nth(2, alHead(rs))))
		return alAnd(a, func() any { return ((acc == nil) || alEqual(a, acc)) })
	}()) {
		return xaBeLeafRwSingleSrc(alTail(rs), j, xaBeLeafRwVname(nth(j, nth(2, alHead(rs)))))
	} else {
		return nil
	}
}

// (R9) Strip every `"u32"` attribute from division dn and attach `(attr nz t)` only with a re-derived full-width
// witness (inherited `"nz"` is never trusted). Records the witness for the MIR verifier: `('w1 . u)` with u the
// normalized nonzero divisor word, or `('w2 . sar-p)`.
func xaBeLeafRwR9(ref any, dn any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	d := xaBeLeafRwDef(ref1, dn)
	i := func() any { if (alTruthy(d) && (!(alEq(alTail(d), alSym("param"))))) { return alTail(d) }; return nil }()
	op := func() any { if alTruthy(i) { return xaBeLeafRwOp(i) }; return "" }()
	if ((i == nil) ||
		(!(alTruthy(xaBeX64LeafInP(op, []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})))) ||
		(!(alEqual(xaBeLeafRwDty(i), "i64")))) {
		return alSym("fail")
	} else {
		dvo := xaBeLeafRwArg(i, 1)
		w1 := (pairp(dvo) &&
			alEq(alHead(dvo), alSym("imm-i")) &&
			numberp(nth(1, dvo)) &&
			(!(alTail(xaBeLeafIvWord(nth(1, dvo))) == 0)))
		wit := func() any {
			if alTruthy(w1) {
				return alCons(alSym("w1"), alTail(xaBeLeafIvWord(nth(1, dvo))))
			} else if alTruthy(xaBeLeafRwVname(dvo)) {
				return xaBeLeafRwW2(ref1, an, alHead(d), xaBeLeafRwAliasSrc(ref1, xaBeLeafRwVname(dvo), 8))
			} else {
				return nil
			}
		}()
		as := xaBeLeafRwAttrsRm(xaAirInstAttrs(i), []any{"u32", "nz"})
		ni := xaAirMkInst(
			xaAirInstDsts(i),
			xaAirInstOp(i),
			xaAirInstArgs(i),
			xaAirInstFacts(i),
			xaAirInstSrc(i),
			func() any { if alTruthy(wit) { return xaAppendFast(as, []any{[]any{"nz", true}}) }; return as }(),
		)
		return xaBeLeafRwLog(
			alPut(xaBeLeafRwReplInst(ref1, alHead(d), i, ni), "nz", alPut(func() any { if (alGet(ref1, "nz") == nil) { return map[any]any{} }; return alGet(ref1, "nz") }(), dn, func() any { if alTruthy(wit) { return wit }; return alSym("none") }())),
			[]any{
				alSym("r9"),
				dn,
				func() any { if alTruthy(wit) { return alHead(wit) }; return alSym("none") }(),
			},
		)
	}
}

