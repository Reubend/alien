// [Alien pure view (go) | 93 fns, 0 structs | 0 effectful]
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

// Proven-Z congruence key for R3/R3w address matching: unwraps `(l.fix.word w)` strictly when `Z(w)` holds at `lbn`.
func xaBeLeafRwZkey(cfg any, an any, lbn any, nm any) any {
	return xaBeLeafRwZkeyF(cfg, an, lbn, nm, 16)
}

func xaBeLeafRwZkeyF(cfg any, an any, lbn any, nm any, fuel any) any {
	k := xaBeLeafIvCkey(cfg, nm)
	ins := func() any { if (fuel > 0) { return xaBeLeafIvDef(cfg, k) }; return nil }()
	w := func() any { if (alTruthy(ins) && alEqual(alStr(xaAirInstOp(ins)), "l.fix.word")) { return xaBeLeafIvA0var(ins) }; return nil }()
	if (alTruthy(w) && alTruthy(xaBeLeafIvZ(xaBeLeafRwAv(an, lbn, []any{alSym("var"), w})))) {
		return xaBeLeafRwZkeyF(cfg, an, lbn, w, alWrap((fuel - 1)))
	} else {
		return k
	}
}

// Nontrapping address proof (N1)-(N3) at block lbn for address tuple `(wp wo disp)` against cold call `(pv ov)`:
// tag-0 base and offset words, base `lo >= 8`, and exact sum in `[8, 2^63 - 8]` or a dominating positive `l.add`.
func xaBeLeafRwAddrSafeP(ref any, an any, lbn any, ad any, pv any, ov any) any {
	cfg := alGet(an, "cfg")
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
								alEqual(xaBeLeafRwZkey(cfg, an, lbn, nth(0, ad)), xaBeLeafRwZkey(cfg, an, lbn, pvn)),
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
											return alEqual(xaBeLeafRwZkey(cfg, an, lbn, nth(1, ad)), xaBeLeafRwZkey(cfg, an, lbn, ovn))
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

// Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1).
func xaBeLeafRwR3SafeP(ref any, an any, m any) any {
	ld := nth(5, m)
	lbn := alHead(xaBeLeafRwDef(ref, ld))
	return xaBeLeafRwAddrSafeP(ref, an, lbn, xaBeLeafRwLoadAddr(ref, ld), nth(7, m), nth(8, m))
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
							alEqual(xaBeLeafRwZkey(cfg, an, lbn, xaBeLeafRwVname(a)), xaBeLeafRwZkey(cfg, an, lbn, wp)),
							func() any {
								return alAnd(
									func() any {
										if (wo == nil) {
											return xaBeLeafRwImmP(b, k)
										} else {
											return alAnd(
												xaBeLeafRwVname(b),
												func() any {
													return alEqual(xaBeLeafRwZkey(cfg, an, lbn, xaBeLeafRwVname(b)), xaBeLeafRwZkey(cfg, an, lbn, wo))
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
	m := xaBeLeafRwR3Match(ref, jn)
	if (m == nil) {
		return alSym("fail")
	} else {
		ra := xaBeLeafRwAn(ref)
		ref1 := alHead(ra)
		an := alTail(ra)
		r := func() any { if alEq(an, alSym("fail")) { return nil }; return alHead(alHead(xaBeLeafRbParams(xaBeLeafRwBlk(ref1, jn)))) }()
		pset := func() any { if alTruthy(r) { return xaBeLeafRwPassClosure(ref1, []any{r}) }; return nil }()
		cl := func() any { if (alTruthy(r) && alTruthy(xaBeLeafRwR3SafeP(ref1, an, m))) { return xaBeLeafRwR3Closure(ref1, pset, r, xaBeLeafRwSites(ref1, r), nil, nil) }; return alSym("fail") }()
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

// Cold write call of an R3w cold block `cb`: either `((call.rt ...))` (4 args) or `((= c (h.const (i k))) (call.rt ... c ...))`
// where the cold-sunk pure fixnum offset constant c is used solely as arg 2 (offv).
func xaBeLeafRwR3wColdCall(ref any, cb any) any {
	ci := func() any { if (alTruthy(cb) && alTruthy(xaBeLeafRwColdP(cb))) { return xaBeLeafRbInsts(cb) }; return nil }()
	if (pairp(ci) && (alTail(ci) == nil) && (xaListLen(xaAirInstArgs(alHead(ci))) == 4)) {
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
			(xaListLen(xaAirInstArgs(call)) == 4) &&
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

// True when terminator tm is `(jump jn)` (0 args) or `(jump jn x)` (1 arg).
func xaBeLeafRwR3wJmpP(tm any, jn any) any {
	ta := xaAirTermArgs(tm)
	return (alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		pairp(ta) &&
		alEqual(nth(1, alHead(ta)), jn) &&
		(xaListLen(nth(2, alHead(ta))) <= 1))
}

// Address and value operand of an `i64` `l.store`/`l.storex` instruction: `(wp wo-or-nil disp val-op)` or nil.
func xaBeLeafRwStoreAddr(ref any, st any) any {
	op := xaBeLeafRwOp(st)
	as := xaAirInstArgs(st)
	pi := func() any {
		if ((alEqual(op, "l.store") || alEqual(op, "l.storex")) &&
			alTruthy(xaBeLeafOpTyP(nth(0, as), "i64"))) {
			return xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(1, as)), "l.i64.to.ptr")
		} else {
			return nil
		}
	}()
	cap_2 := func() any { if alTruthy(pi) { return xaAirVGetAttr(xaAirInstAttrs(pi), "cap") }; return nil }()
	bi := func() any { if (alTruthy(pi) && alTruthy(cap_2) && alEqual(alStr(alTail(cap_2)), "ffi")) { return xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(pi, 0)), "l.shr") }; return nil }()
	wp := func() any { if (alTruthy(bi) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(bi, 1), 3))) { return xaBeLeafRwVname(xaBeLeafRwArg(bi, 0)) }; return nil }()
	if (wp == nil) {
		return nil
	} else if (alEqual(op, "l.store") &&
		(xaListLen(as) == 4) &&
		pairp(nth(2, as)) &&
		alEq(alHead(nth(2, as)), alSym("imm-i"))) {
		return []any{wp, nil, nth(1, nth(2, as)), nth(3, as)}
	} else if (alEqual(op, "l.storex") &&
		(xaListLen(as) == 6) &&
		alTruthy(xaBeLeafRwImmP(nth(3, as), 1)) &&
		alTruthy(xaBeLeafRwImmP(nth(4, as), 0))) {
		oi := xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(2, as)), "l.sar")
		if (alTruthy(oi) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(oi, 1), 3))) {
			return []any{wp, xaBeLeafRwVname(xaBeLeafRwArg(oi, 0)), nil, nth(5, as)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Single effect instruction of block sb (must be an `l.store`/`l.storex`, all other instructions pure), else nil.
func xaBeLeafRwR3wOnlyStore(is any, found any) any {
	if (is == nil) {
		return found
	} else if (alEqual(xaBeLeafRwOp(alHead(is)), "l.store") || alEqual(xaBeLeafRwOp(alHead(is)), "l.storex")) {
		if alTruthy(found) {
			return nil
		} else {
			return xaBeLeafRwR3wOnlyStore(alTail(is), alHead(is))
		}
	} else if alTruthy(xaBeLeafRwPureP(alHead(is))) {
		return xaBeLeafRwR3wOnlyStore(alTail(is), found)
	} else {
		return nil
	}
}

// Unboxed word `(raw-name . rp)` of a boxed value `val-v` (`rt_w1d_u64_to_val` -> 'unsigned, `rt_w1d_i64_to_val` ->
// 'signed), verified within the value domain of write builtin sym at block ffo; nil when unprovable.
func xaBeLeafRwR3wRaw(ref any, an any, ffo any, sym any, valV any) any {
	vn := xaBeLeafRwVname(valV)
	vi := func() any { if alTruthy(vn) { return xaBeLeafRwDinst(ref, vn) }; return nil }()
	rs := func() any { if alTruthy(vi) { return xaBeLeafRwRtSym(vi) }; return "" }()
	rw := func() any { if (alTruthy(vi) && (xaListLen(xaAirInstArgs(vi)) == 2)) { return xaBeLeafRwVname(xaBeLeafRwArg(vi, 1)) }; return nil }()
	av := func() any { if (alTruthy(rw) && alEqual(xaBeLeafRwTy(ref, rw), "i64")) { return xaBeLeafRwAv(an, ffo, []any{alSym("var"), rw}) }; return nil }()
	if (av == nil) {
		return nil
	} else if (alEqual(sym, "rt_ffi_write_i64") && alEqual(rs, "rt_w1d_i64_to_val")) {
		return alCons(rw, vn)
	} else if (alEqual(sym, "rt_ffi_write_i64") &&
		alEqual(rs, "rt_w1d_u64_to_val") &&
		(xaBeLeafIvUhi(av) <= xaBeLeafIvSmax())) {
		return alCons(rw, vn)
	} else if (alEqual(sym, "rt_ffi_write_u64_be") && alEqual(rs, "rt_w1d_u64_to_val")) {
		return alCons(rw, vn)
	} else if (alEqual(sym, "rt_ffi_write_u64_be") &&
		alEqual(rs, "rt_w1d_i64_to_val") &&
		(xaBeLeafIvLo(av) >= 0)) {
		return alCons(rw, vn)
	} else {
		return nil
	}
}

// Split predecessors rs of join jn into `(non-cold-list . cold-list)`.
func xaBeLeafRwR3wSplit(ref any, rs any, nc any, cl any) any {
	if (rs == nil) {
		return alCons(reverse(nc), reverse(cl))
	} else {
		bn := nth(0, alHead(rs))
		b := xaBeLeafRwBlk(ref, bn)
		if alTruthy(xaBeLeafRwColdP(b)) {
			return xaBeLeafRwR3wSplit(ref, alTail(rs), nc, alCons(bn, cl))
		} else {
			return xaBeLeafRwR3wSplit(ref, alTail(rs), alCons(bn, nc), cl)
		}
	}
}

// Match the `rt_ffi_write_i64` or `rt_ffi_write_u64_be` value-tag diamond at join jn:
// `(ffo store-blk st-ins shift-name bswap-ins-or-nil raw-name box-name sweep-names)` or nil.
func xaBeLeafRwR3wMatch(ref any, an any, jn any) any {
	jb := xaBeLeafRwBlk(ref, jn)
	ps := func() any { if alTruthy(jb) { return xaBeLeafRbParams(jb) }; return nil }()
	pOk := alAnd(
		jb,
		func() any {
			return ((ps == nil) || ((alTail(ps) == nil) && (xaBeLeafRwNuses(ref, alHead(alHead(ps))) == 0)))
		},
	)
	sp := func() any { if alTruthy(pOk) { return xaBeLeafRwR3wSplit(ref, xaBeLeafRwRefsTo(ref, jn), nil, nil) }; return nil }()
	nc := func() any { if alTruthy(sp) { return alHead(sp) }; return nil }()
	cl := func() any { if alTruthy(sp) { return alTail(sp) }; return nil }()
	sbn := func() any { if (pairp(nc) && (alTail(nc) == nil)) { return alHead(nc) }; return nil }()
	ncl := xaListLen(cl)
	if ((sbn == nil) || (!((ncl == 1) || (ncl == 2)))) {
		return nil
	} else if (ncl == 1) {
		return xaBeLeafRwR3wI64(ref, an, jn, sbn, alHead(cl))
	} else {
		return xaBeLeafRwR3wU64be(ref, an, jn, sbn, nth(0, cl), nth(1, cl))
	}
}

// Match `rt_ffi_write_i64` shape: `ffo -(fvf)-> sbn, cn -> jn`.
func xaBeLeafRwR3wI64(ref any, an any, jn any, sbn any, cn any) any {
	cb := xaBeLeafRwBlk(ref, cn)
	call := xaBeLeafRwR3wColdCall(ref, cb)
	crs := xaBeLeafRwRefsTo(ref, cn)
	ffo := func() any {
		if (alTruthy(call) &&
			alEqual(xaBeLeafRwRtSym(call), "rt_ffi_write_i64") &&
			pairp(crs) &&
			(alTail(crs) == nil) &&
			(nth(1, alHead(crs)) == 2)) {
			return nth(0, alHead(crs))
		} else {
			return nil
		}
	}()
	sb := xaBeLeafRwBlk(ref, sbn)
	st := func() any {
		if (alTruthy(ffo) &&
			alTruthy(xaBeLeafRwSingleEntryP(ref, sbn, ffo, 1)) &&
			alTruthy(xaBeLeafRwSingleEntryP(ref, cn, ffo, 2)) &&
			alTruthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(sb), jn)) &&
			alTruthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(cb), jn))) {
			return xaBeLeafRwR3wOnlyStore(xaBeLeafRbInsts(sb), nil)
		} else {
			return nil
		}
	}()
	ad := func() any { if alTruthy(st) { return xaBeLeafRwStoreAddr(ref, st) }; return nil }()
	valV := func() any { if alTruthy(call) { return xaBeLeafRwArg(call, 3) }; return nil }()
	fvf := func() any { if alTruthy(ffo) { return xaBeLeafRwR3wTagBr(ref, ffo, xaBeLeafRwVname(valV)) }; return nil }()
	shi := func() any { if alTruthy(ad) { return xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(3, ad)), "l.sar") }; return nil }()
	shOk := alAnd(
		shi,
		func() any {
			return alAnd(
				xaBeLeafRwImmP(xaBeLeafRwArg(shi, 1), 3),
				func() any {
					return xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(shi, 0)), xaBeLeafRwVname(valV))
				},
			)
		},
	)
	raw := func() any {
		if (alTruthy(fvf) &&
			alTruthy(shOk) &&
			alTruthy(xaBeLeafRwAddrSafeP(ref, an, sbn, ad, xaBeLeafRwArg(call, 1), xaBeLeafRwArg(call, 2)))) {
			return xaBeLeafRwR3wRaw(ref, an, ffo, "rt_ffi_write_i64", valV)
		} else {
			return nil
		}
	}()
	if alTruthy(raw) {
		return []any{ffo, sbn, st, xaBeLeafRwD0(shi), nil, alHead(raw), alTail(raw), fvf}
	} else {
		return nil
	}
}

// Match `rt_ffi_write_u64_be` shape: `ffo -(fvf)-> ffv, c0; ffv -(ffq: fvw >= 0)-> sbn, c1 -> jn`.
func xaBeLeafRwR3wU64be(ref any, an any, jn any, sbn any, ca any, cb0 any) any {
	sbrs := xaBeLeafRwRefsTo(ref, sbn)
	ffv := func() any { if (pairp(sbrs) && (alTail(sbrs) == nil) && (nth(1, alHead(sbrs)) == 1)) { return nth(0, alHead(sbrs)) }; return nil }()
	c1 := func() any {
		if (alTruthy(ffv) && alTruthy(xaBeLeafRwSingleEntryP(ref, ca, ffv, 2))) {
			return ca
		} else if (alTruthy(ffv) && alTruthy(xaBeLeafRwSingleEntryP(ref, cb0, ffv, 2))) {
			return cb0
		} else {
			return nil
		}
	}()
	c0 := func() any { if alTruthy(c1) { return func() any { if alEqual(c1, ca) { return cb0 }; return ca }() }; return nil }()
	vrs := func() any { if alTruthy(ffv) { return xaBeLeafRwRefsTo(ref, ffv) }; return nil }()
	ffo := func() any {
		if (alTruthy(c0) &&
			pairp(vrs) &&
			(alTail(vrs) == nil) &&
			(nth(1, alHead(vrs)) == 1) &&
			alTruthy(xaBeLeafRwSingleEntryP(ref, c0, nth(0, alHead(vrs)), 2))) {
			return nth(0, alHead(vrs))
		} else {
			return nil
		}
	}()
	b0 := func() any { if alTruthy(c0) { return xaBeLeafRwBlk(ref, c0) }; return nil }()
	b1 := func() any { if alTruthy(c1) { return xaBeLeafRwBlk(ref, c1) }; return nil }()
	k0 := xaBeLeafRwR3wColdCall(ref, b0)
	k1 := xaBeLeafRwR3wColdCall(ref, b1)
	valV := func() any {
		if (alTruthy(k0) &&
			alTruthy(k1) &&
			alEqual(xaBeLeafRwRtSym(k0), "rt_ffi_write_u64_be") &&
			alEqual(xaBeLeafRwRtSym(k1), "rt_ffi_write_u64_be") &&
			alEqual(xaBeLeafRwArg(k0, 1), xaBeLeafRwArg(k1, 1)) &&
			alEqual(xaBeLeafRwArg(k0, 3), xaBeLeafRwArg(k1, 3))) {
			return xaBeLeafRwArg(k0, 3)
		} else {
			return nil
		}
	}()
	vb := func() any { if alTruthy(ffv) { return xaBeLeafRwBlk(ref, ffv) }; return nil }()
	vi := func() any { if alTruthy(vb) { return xaBeLeafRbInsts(vb) }; return nil }()
	ffq := func() any {
		if (alTruthy(valV) &&
			pairp(vi) &&
			(alTail(vi) == nil) &&
			alEqual(xaBeLeafRwOp(alHead(vi)), "l.ge") &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(alHead(vi), 1), 0)) &&
			alTruthy(xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(alHead(vi), 0)), xaBeLeafRwVname(valV))) &&
			alEqual(xaBeLeafRwTop(vb), "br") &&
			alTruthy(xaBeLeafRwVarP(alHead(xaAirTermArgs(xaBeLeafRbTerm(vb))), xaBeLeafRwD0(alHead(vi))))) {
			return xaBeLeafRwD0(alHead(vi))
		} else {
			return nil
		}
	}()
	sb := xaBeLeafRwBlk(ref, sbn)
	st := func() any {
		if (alTruthy(ffo) &&
			alTruthy(ffq) &&
			alTruthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(sb), jn)) &&
			alTruthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(b0), jn)) &&
			alTruthy(xaBeLeafRwR3wJmpP(xaBeLeafRbTerm(b1), jn))) {
			return xaBeLeafRwR3wOnlyStore(xaBeLeafRbInsts(sb), nil)
		} else {
			return nil
		}
	}()
	ad := func() any { if alTruthy(st) { return xaBeLeafRwStoreAddr(ref, st) }; return nil }()
	bsi := func() any { if alTruthy(ad) { return xaBeLeafRwDop(ref, xaBeLeafRwVname(nth(3, ad)), "l.bswap") }; return nil }()
	shi := func() any { if alTruthy(bsi) { return xaBeLeafRwDop(ref, xaBeLeafRwVname(xaBeLeafRwArg(bsi, 0)), "l.shr") }; return nil }()
	shOk := alAnd(
		shi,
		func() any {
			return alAnd(
				xaBeLeafRwImmP(xaBeLeafRwArg(shi, 1), 3),
				func() any {
					return xaBeLeafRwWordOfP(ref, xaBeLeafRwVname(xaBeLeafRwArg(shi, 0)), xaBeLeafRwVname(valV))
				},
			)
		},
	)
	fvf := func() any { if alTruthy(ffo) { return xaBeLeafRwR3wTagBr(ref, ffo, xaBeLeafRwVname(valV)) }; return nil }()
	raw := func() any {
		if (alTruthy(fvf) &&
			alTruthy(shOk) &&
			alTruthy(xaBeLeafRwAddrSafeP(ref, an, sbn, ad, xaBeLeafRwArg(k0, 1), xaBeLeafRwArg(k0, 2))) &&
			alTruthy(xaBeLeafRwAddrSafeP(ref, an, sbn, ad, xaBeLeafRwArg(k1, 1), xaBeLeafRwArg(k1, 2)))) {
			return xaBeLeafRwR3wRaw(ref, an, ffo, "rt_ffi_write_u64_be", valV)
		} else {
			return nil
		}
	}()
	if alTruthy(raw) {
		return []any{ffo, sbn, st, xaBeLeafRwD0(shi), bsi, alHead(raw), alTail(raw), alCons(ffq, fvf)}
	} else {
		return nil
	}
}

// Match `br (l.eq (l.and (l.val.bits vn) 7) 0)` at block ffo; returns `(fvf fvt fvw)` or nil.
func xaBeLeafRwR3wTagBr(ref any, ffo any, vn any) any {
	b := xaBeLeafRwBlk(ref, ffo)
	ta := func() any { if (alTruthy(b) && alEqual(xaBeLeafRwTop(b), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
	c := func() any { if alTruthy(ta) { return xaBeLeafRwVname(alHead(ta)) }; return nil }()
	ci := xaBeLeafRwDop(ref, c, "l.eq")
	t1 := func() any { if (alTruthy(ci) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ci, 1), 0))) { return xaBeLeafRwVname(xaBeLeafRwArg(ci, 0)) }; return nil }()
	ti := xaBeLeafRwDop(ref, t1, "l.and")
	w := func() any { if (alTruthy(ti) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(ti, 1), 7))) { return xaBeLeafRwVname(xaBeLeafRwArg(ti, 0)) }; return nil }()
	if (alTruthy(vn) && alTruthy(w) && alTruthy(xaBeLeafRwWordOfP(ref, w, vn))) {
		return []any{c, t1, w}
	} else {
		return nil
	}
}

// Fast structural pre-check for R3w candidate join jn (avoids running `iv-analyze` on non-join blocks).
func xaBeLeafRwR3wPreP(ref any, jn any) any {
	jb := xaBeLeafRwBlk(ref, jn)
	ps := func() any { if alTruthy(jb) { return xaBeLeafRbParams(jb) }; return nil }()
	pOk := alAnd(
		jb,
		func() any {
			return ((ps == nil) || ((alTail(ps) == nil) && (xaBeLeafRwNuses(ref, alHead(alHead(ps))) == 0)))
		},
	)
	sp := func() any { if alTruthy(pOk) { return xaBeLeafRwR3wSplit(ref, xaBeLeafRwRefsTo(ref, jn), nil, nil) }; return nil }()
	return alAnd(
		sp,
		func() any {
			return (pairp(alHead(sp)) &&
				(alTail(alHead(sp)) == nil) &&
				((xaListLen(alTail(sp)) == 1) || (xaListLen(alTail(sp)) == 2)))
		},
	)
}

// (R3w) Wide-write collapse at join jn: replace the stored word directly by raw_w, fold `ffo` to `(jump store-blk)`,
// prune the cold write copy(s) and dead value checks, and delete/log the now-dead `rt_w1d_u64_to_val`/`i64_to_val` box.
func xaBeLeafRwR3w(ref any, jn any) any {
	if (!(alTruthy(xaBeLeafRwR3wPreP(ref, jn)))) {
		return alSym("fail")
	} else {
		ra := xaBeLeafRwAn(ref)
		ref1 := alHead(ra)
		an := alTail(ra)
		m := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafRwR3wMatch(ref1, an, jn) }()
		if (m == nil) {
			return alSym("fail")
		} else {
			ffo := nth(0, m)
			sbn := nth(1, m)
			st := nth(2, m)
			shn := nth(3, m)
			bsi := nth(4, m)
			rw := nth(5, m)
			boxn := nth(6, m)
			sw := nth(7, m)
			r1 := func() any {
				if alTruthy(bsi) {
					return xaBeLeafRwReplInst(
						ref1,
						sbn,
						bsi,
						xaAirMkInst(
							xaAirInstDsts(bsi),
							xaAirInstOp(bsi),
							[]any{[]any{alSym("var"), rw}},
							nil,
							xaAirInstSrc(bsi),
							xaAirInstAttrs(bsi),
						),
					)
				} else {
					return xaBeLeafRwReplInst(
						ref1,
						sbn,
						st,
						xaAirMkInst(
							xaAirInstDsts(st),
							xaAirInstOp(st),
							xaBeLeafRwSubstOps(xaAirInstArgs(st), shn, []any{alSym("var"), rw}),
							nil,
							xaAirInstSrc(st),
							xaAirInstAttrs(st),
						),
					)
				}
			}()
			r2 := xaBeLeafRwPrune(
				xaBeLeafRwSetTerm(
					r1,
					ffo,
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), sbn, nil}}, nil, nil),
				),
			)
			r3 := xaBeLeafRwSweep(r2, alCons(shn, sw))
			r4 := func() any { if (xaBeLeafRwNuses(r3, boxn) == 0) { return xaBeLeafRwDelDef(r3, boxn, alSym("r3w")) }; return r3 }()
			return xaBeLeafRwDirty(xaBeLeafRwLog(r4, []any{alSym("r3w"), jn}))
		}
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

// (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val) x))`:
// when `U(x) <= 2^60 - 1`, `rt_w1d_u64_to_val`'s fast path ALWAYS returns `(l.fix.word (l.shl x 3))` without
// allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5). Replaces the call in place and logs `call.rt`.
func xaBeLeafRwR5u(ref any, dn any) any {
	d := xaBeLeafRwDef(ref, dn)
	ci := func() any { if (alTruthy(d) && (!(alEq(alTail(d), alSym("param"))))) { return alTail(d) }; return nil }()
	xo := func() any {
		if (alTruthy(ci) &&
			alEqual(xaBeLeafRwRtSym(ci), "rt_w1d_u64_to_val") &&
			(xaListLen(xaAirInstArgs(ci)) == 2)) {
			return xaBeLeafRwArg(ci, 1)
		} else {
			return nil
		}
	}()
	xn := func() any { if alTruthy(xo) { return xaBeLeafRwVname(xo) }; return nil }()
	if (!(alTruthy(xn) && alEqual(xaBeLeafRwTy(ref, xn), "i64"))) {
		return alSym("fail")
	} else {
		ra := xaBeLeafRwAn(ref)
		ref1 := alHead(ra)
		an := alTail(ra)
		av := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafRwAv(an, alHead(d), xo) }()
		if ((av == nil) || (xaBeLeafIvUhi(av) > 1152921504606846975)) {
			return alSym("fail")
		} else {
			fr := xaBeLeafRwFresh(ref1, alCat(dn, "_fx"))
			sh := alHead(fr)
			i1 := xaBeLeafRwMk(sh, "i64", "l.shl", []any{xo, []any{alSym("imm-i"), 3}})
			i2 := xaBeLeafRwMk(dn, "val", "l.fix.word", []any{[]any{alSym("var"), sh}})
			r1 := xaBeLeafRwReplInstMany(alTail(fr), alHead(d), ci, []any{i1, i2})
			return xaBeLeafRwDirty(xaBeLeafRwLog(r1, []any{alSym("r5u"), alHead(d), dn, "call.rt"}))
		}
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

// Canonical `val-bool` operand relative to candidate set C (`h.const t`/`nil`, `vb`, or in C), or nil.
func xaBeLeafRwR7bOp(ref any, cm any, o any) any {
	n := xaBeLeafRwVname(o)
	if (n == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwBoolConst(ref, n)) {
		return xaBeLeafRwBoolConst(ref, n)
	} else if alHas(cm, n) {
		return o
	} else if alHas(func() any { if (alGet(ref, "vb") == nil) { return map[any]any{} }; return alGet(ref, "vb") }(), n) {
		return o
	} else {
		return nil
	}
}

// Grow candidate `val-bool` set C: `val` `l.select` of two `val-bool` operands, and non-entry `val` block parameters
// with `>= 1` use whose EVERY incoming reference passes a `val-bool` operand.
func xaBeLeafRwR7bGrow(ref any, cm any) any {
	cm1 := xaBeLeafRwR7bGrowNs(ref, alGet(ref, "order"), cm)
	if (alLen(cm1) == alLen(cm)) {
		return cm
	} else {
		return xaBeLeafRwR7bGrow(ref, cm1)
	}
}

func xaBeLeafRwR7bGrowNs(ref any, ns any, cm any) any {
	if (ns == nil) {
		return cm
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		c1 := xaBeLeafRwR7bGrowIs(ref, xaBeLeafRbInsts(b), cm)
		c2 := func() any { if alEqual(bn, alHead(alGet(ref, "order"))) { return c1 }; return xaBeLeafRwR7bGrowPs(ref, xaBeLeafRbParams(b), 0, xaBeLeafRwRefsTo(ref, bn), c1) }()
		return xaBeLeafRwR7bGrowNs(ref, alTail(ns), c2)
	}
}

func xaBeLeafRwR7bGrowIs(ref any, is any, cm any) any {
	if (is == nil) {
		return cm
	} else if alTruthy(func() any {
		i := alHead(is)
		return alAnd(
			alEqual(xaBeLeafRwOp(i), "l.select"),
			func() any {
				return alAnd(
					alEqual(xaBeLeafRwDty(i), "val"),
					func() any {
						return alAnd(
							(!(alHas(cm, xaBeLeafRwD0(i)))),
							func() any {
								return alAnd(
									xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(i, 1)),
									func() any {
										return xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(i, 2))
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwR7bGrowIs(ref, alTail(is), alPut(cm, xaBeLeafRwD0(alHead(is)), alSym("sel")))
	} else {
		return xaBeLeafRwR7bGrowIs(ref, alTail(is), cm)
	}
}

func xaBeLeafRwR7bGrowPs(ref any, ps any, j any, rs any, cm any) any {
	if (ps == nil) {
		return cm
	} else if alTruthy(func() any {
		pn := alHead(alHead(ps))
		return alAnd(
			pairp(rs),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirVParamType(alHead(ps))), "val"),
					func() any {
						return alAnd(
							(!(alHas(cm, pn))),
							func() any {
								return alAnd(
									(xaBeLeafRwNuses(ref, pn) > 0),
									func() any {
										return xaBeLeafRwR7bArgsOkP(ref, cm, rs, j)
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwR7bGrowPs(
			ref,
			alTail(ps),
			alWrap((j + 1)),
			rs,
			alPut(cm, alHead(alHead(ps)), alSym("param")),
		)
	} else {
		return xaBeLeafRwR7bGrowPs(ref, alTail(ps), alWrap((j + 1)), rs, cm)
	}
}

func xaBeLeafRwR7bArgsOkP(ref any, cm any, rs any, j any) any {
	if (rs == nil) {
		return true
	} else if alTruthy(xaBeLeafRwR7bOp(ref, cm, nth(j, nth(2, alHead(rs))))) {
		return xaBeLeafRwR7bArgsOkP(ref, cm, alTail(rs), j)
	} else {
		return nil
	}
}

// Prune C to the greatest closed subset whose every member has ONLY admitted `val-bool` producers and consumers.
func xaBeLeafRwR7bPrune(ref any, cm any) any {
	cm1 := xaBeLeafRwR7bKeep(ref, cm, mapKeys(cm), map[any]any{})
	if (alLen(cm1) == alLen(cm)) {
		return cm
	} else {
		return xaBeLeafRwR7bPrune(ref, cm1)
	}
}

func xaBeLeafRwR7bKeep(ref any, cm any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		v := alHead(ks)
		return xaBeLeafRwR7bKeep(
			ref,
			cm,
			alTail(ks),
			func() any {
				if (alTruthy(xaBeLeafRwR7bProdOkP(ref, cm, v)) &&
					alTruthy(xaBeLeafRwR7bUsesOkP(ref, cm, v, xaBeLeafRwSites(ref, v)))) {
					return alPut(acc, v, alGet(cm, v))
				} else {
					return acc
				}
			}(),
		)
	}
}

func xaBeLeafRwR7bProdOkP(ref any, cm any, v any) any {
	d := xaBeLeafRwDef(ref, v)
	if (d == nil) {
		return nil
	} else if alEq(alTail(d), alSym("param")) {
		b := xaBeLeafRwBlk(ref, alHead(d))
		j := xaBeLeafRwPidx(xaBeLeafRbParams(b), v, 0)
		return alAnd(
			j,
			func() any {
				return xaBeLeafRwR7bArgsOkP(ref, cm, xaBeLeafRwRefsTo(ref, alHead(d)), j)
			},
		)
	} else {
		return alAnd(
			xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(alTail(d), 1)),
			func() any {
				return xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(alTail(d), 2))
			},
		)
	}
}

func xaBeLeafRwR7bUsesOkP(ref any, cm any, v any, ss any) any {
	if (ss == nil) {
		return true
	} else {
		s := alHead(ss)
		i := nth(2, s)
		op := func() any { if alEq(nth(1, s), alSym("inst")) { return xaBeLeafRwOp(i) }; return "" }()
		ks := mapKeys(cm)
		return alAnd(
			func() any {
				if alTruthy(xaBeLeafRwEdgeSiteP(ref, s, v, ks)) {
					return true
				} else if (alEqual(op, "l.select") &&
					alHas(cm, xaBeLeafRwD0(i)) &&
					(!(alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(i, 0), v))))) {
					return true
				} else if (alEq(nth(1, s), alSym("term")) &&
					alEqual(alStr(xaAirTermOp(i)), "ret") &&
					(alEqual(alGet(ref, "cret"), "bool") || alEqual(alGet(ref, "cret"), "void"))) {
					return true
				} else if (alEqual(op, "l.val.bits") &&
					alTruthy(xaBeLeafRwBoolWordOkP(ref, ks, xaBeLeafRwSites(ref, xaBeLeafRwD0(i)), xaBeLeafRwD0(i)))) {
					return true
				} else {
					return nil
				}
			}(),
			func() any {
				return xaBeLeafRwR7bUsesOkP(ref, cm, v, alTail(ss))
			},
		)
	}
}

// Collect `(v . w)` for every `l.val.bits` word reading any v in ks.
func xaBeLeafRwR7bWords(ref any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaBeLeafRwR7bWords(
			ref,
			alTail(ks),
			xaBeLeafRwR7bWordsV(alHead(ks), xaBeLeafRwSites(ref, alHead(ks)), acc),
		)
	}
}

func xaBeLeafRwR7bWordsV(v any, ss any, acc any) any {
	if (ss == nil) {
		return acc
	} else if (alEq(nth(1, alHead(ss)), alSym("inst")) &&
		alEqual(xaBeLeafRwOp(nth(2, alHead(ss))), "l.val.bits")) {
		return xaBeLeafRwR7bWordsV(v, alTail(ss), alCons(alCons(v, xaBeLeafRwD0(nth(2, alHead(ss)))), acc))
	} else {
		return xaBeLeafRwR7bWordsV(v, alTail(ss), acc)
	}
}

// Rewrite `h.const t` / `h.const nil` edge arguments targeting block parameters in cm across all terminators.
func xaBeLeafRwR7bEdges(ref any, cm any, ns any) any {
	if (ns == nil) {
		return ref
	} else {
		bn := alHead(ns)
		tm := xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn))
		ntm := xaAirMkTerm(
			xaAirTermOp(tm),
			xaBeLeafRwR7bEops(ref, cm, xaAirTermArgs(tm), nil),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
		return xaBeLeafRwR7bEdges(xaBeLeafRwSetTerm(ref, bn, ntm), cm, alTail(ns))
	}
}

func xaBeLeafRwR7bEops(ref any, cm any, os any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if (pairp(alHead(os)) && alEq(alHead(alHead(os)), alSym("blk-ref"))) {
		b := xaBeLeafRwBlk(ref, nth(1, alHead(os)))
		return xaBeLeafRwR7bEops(
			ref,
			cm,
			alTail(os),
			alCons([]any{
				alSym("blk-ref"),
				nth(1, alHead(os)),
				xaBeLeafRwR7bEargs(ref, cm, nth(2, alHead(os)), xaBeLeafRbParams(b), nil),
			}, acc),
		)
	} else if (pairp(alHead(os)) &&
		alEq(alHead(alHead(os)), alSym("sw-arm")) &&
		pairp(nth(2, alHead(os))) &&
		alEq(alHead(nth(2, alHead(os))), alSym("blk-ref"))) {
		br := nth(2, alHead(os))
		b := xaBeLeafRwBlk(ref, nth(1, br))
		return xaBeLeafRwR7bEops(
			ref,
			cm,
			alTail(os),
			alCons([]any{
				alSym("sw-arm"),
				nth(1, alHead(os)),
				[]any{
					alSym("blk-ref"),
					nth(1, br),
					xaBeLeafRwR7bEargs(ref, cm, nth(2, br), xaBeLeafRbParams(b), nil),
				},
			}, acc),
		)
	} else {
		return xaBeLeafRwR7bEops(ref, cm, alTail(os), alCons(alHead(os), acc))
	}
}

func xaBeLeafRwR7bEargs(ref any, cm any, as any, ps any, acc any) any {
	if ((as == nil) || (ps == nil)) {
		return reverse(acc)
	} else {
		a := alHead(as)
		pn := alHead(alHead(ps))
		na := func() any {
			if alHas(cm, pn) {
				c := xaBeLeafRwR7bOp(ref, cm, a)
				if alTruthy(c) {
					return c
				} else {
					return a
				}
			} else {
				return a
			}
		}()
		return xaBeLeafRwR7bEargs(ref, cm, alTail(as), alTail(ps), alCons(na, acc))
	}
}

// Retype every `l.select` and block parameter in cm to `i64` (rewriting select const operands to 0/1).
func xaBeLeafRwR7bRetype(ref any, cm any, ks any) any {
	if (ks == nil) {
		return ref
	} else {
		v := alHead(ks)
		k := alGet(cm, alHead(ks))
		return xaBeLeafRwR7bRetype(
			func() any {
				if alEq(k, alSym("param")) {
					return xaBeLeafRwRetypeParam(ref, v, "i64")
				} else {
					si := xaBeLeafRwDinst(ref, v)
					return xaBeLeafRwRetypeDst(
						ref,
						v,
						"i64",
						[]any{
							xaBeLeafRwArg(si, 0),
							xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(si, 1)),
							xaBeLeafRwR7bOp(ref, cm, xaBeLeafRwArg(si, 2)),
						},
					)
				}
			}(),
			cm,
			alTail(ks),
		)
	}
}

// (R7b) Promote the maximal closed `val-bool` network of `val` `l.select`s and non-entry `val` block parameters to
// canonical `{0, 1}` `i64` words (unlocking `-> bool` joins, boolean helpers, and `eq` of booleans without `rt_val_t`).
func xaBeLeafRwR7b(ref any) any {
	cm := xaBeLeafRwR7bPrune(ref, xaBeLeafRwR7bGrow(ref, map[any]any{}))
	if (alLen(cm) == 0) {
		return alSym("fail")
	} else {
		ks := mapKeys(cm)
		ws := xaBeLeafRwR7bWords(ref, ks, nil)
		r1 := xaBeLeafRwR7bEdges(ref, cm, alGet(ref, "order"))
		r2 := xaBeLeafRwR7bRetype(r1, cm, ks)
		r3 := xaBeLeafRwBoolWordsRw(r2, ks, ws)
		if (!(alTruthy(xaBeLeafRwClosureEmptyP(r3, ks)))) {
			return alSym("fail")
		} else {
			return xaBeLeafRwDirty(xaBeLeafRwLog(alPut(r3, "vb", xaBeLeafRwSetAdd(alGet(r3, "vb"), ks)), []any{alSym("r7b"), ks}))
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
		(alHas(xaBeLeafRwTouched(ref1), bn) || alTruthy(xaBeLeafRwNonpreBlkAtP(ref1, an, bn, b)))) {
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

// Flip an integer compare opcode when swapping operands `(imm op x) -> (x op' imm)`.
func xaBeLeafRwSwapCmp(op any) any {
	if alEqual(op, "l.eq") {
		return "l.eq"
	} else if alEqual(op, "l.ne") {
		return "l.ne"
	} else if alEqual(op, "l.lt") {
		return "l.gt"
	} else if alEqual(op, "l.le") {
		return "l.ge"
	} else if alEqual(op, "l.gt") {
		return "l.lt"
	} else if alEqual(op, "l.ge") {
		return "l.le"
	} else if alEqual(op, "l.ult") {
		return "l.ugt"
	} else if alEqual(op, "l.ule") {
		return "l.uge"
	} else if alEqual(op, "l.ugt") {
		return "l.ult"
	} else if alEqual(op, "l.uge") {
		return "l.ule"
	} else {
		return ""
	}
}

// Branch slot (`1` true edge, `2` false edge, or nil) of `(op x (imm-i k))` that proves 64-bit `x != 0`, restricted
// to immediate bounds lowered directly by x86-64 `cmp r, i32` / `test r, r` and AArch64 `cmp-i`/`cmn-i`/`cbz`/`tbz`.
// For `l.ne`/`l.eq` against 0, matches full-width zero tests; for ordered compares against small signed 32-bit
// immediates, matches exact sign/range proofs (`x > c >= 0`, `x >= c >= 1`, `x < c <= 0`, `x <= c <= -1`, `u(x) > u`,
// `u(x) >= u >= 1`) that both MIR verifiers independently re-verify on the final post-peephole machine stream.
func xaBeLeafRwW2Slot(op any, k any) any {
	w := xaBeLeafIvWord(k)
	s := alHead(w)
	u := alTail(w)
	i32P := ((s >= -2147483648) && (s <= 2147483647))
	if (alEqual(op, "l.ne") && (u == 0)) {
		return 1
	} else if (alEqual(op, "l.eq") && (u == 0)) {
		return 2
	} else if (!alTruthy(i32P)) {
		return nil
	} else if (alEqual(op, "l.gt") && (s >= 0)) {
		return 1
	} else if (alEqual(op, "l.gt") && (s <= -1)) {
		return 2
	} else if (alEqual(op, "l.le") && (s >= 0)) {
		return 2
	} else if (alEqual(op, "l.le") && (s <= -1)) {
		return 1
	} else if (alEqual(op, "l.ge") && (s >= 1)) {
		return 1
	} else if (alEqual(op, "l.ge") && (s <= 0)) {
		return 2
	} else if (alEqual(op, "l.lt") && (s <= 0)) {
		return 1
	} else if (alEqual(op, "l.lt") && (s >= 1)) {
		return 2
	} else if alEqual(op, "l.ugt") {
		return 1
	} else if alEqual(op, "l.ule") {
		return 2
	} else if (alEqual(op, "l.uge") && (u >= 1)) {
		return 1
	} else if (alEqual(op, "l.ult") && (u >= 1)) {
		return 2
	} else {
		return nil
	}
}

// Extract `(x-name . nz-slot)` from a 64-bit compare instruction ci against an immediate proving `x != 0`, or nil.
func xaBeLeafRwW2Cmp(ci any) any {
	op := func() any { if alTruthy(ci) { return xaBeLeafRwOp(ci) }; return "" }()
	as := func() any { if alTruthy(ci) { return xaAirInstArgs(ci) }; return nil }()
	a0 := func() any { if pairp(as) { return alHead(as) }; return nil }()
	a1 := func() any { if (pairp(as) && pairp(alTail(as))) { return nth(1, as) }; return nil }()
	if (alTruthy(xaBeLeafRwVname(a0)) &&
		pairp(a1) &&
		alEq(alHead(a1), alSym("imm-i")) &&
		numberp(nth(1, a1))) {
		sl := xaBeLeafRwW2Slot(op, nth(1, a1))
		if alTruthy(sl) {
			return alCons(xaBeLeafRwVname(a0), sl)
		} else {
			return nil
		}
	} else if (alTruthy(xaBeLeafRwVname(a1)) &&
		pairp(a0) &&
		alEq(alHead(a0), alSym("imm-i")) &&
		numberp(nth(1, a0))) {
		sl := xaBeLeafRwW2Slot(xaBeLeafRwSwapCmp(op), nth(1, a0))
		if alTruthy(sl) {
			return alCons(xaBeLeafRwVname(a1), sl)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// W2 witness of divisor dv at block dbn: a surviving nonzero compare (`l.ne`/`l.eq` 0, or ordered nonzero compare
// `l.gt`/`l.le`/`l.ge`/`l.lt`/`l.ugt`/`l.ule`/`l.uge`/`l.ult` against a signed 32-bit immediate) on a word congruent
// to dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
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
	cm := xaBeLeafRwW2Cmp(ci)
	x := func() any { if alTruthy(cm) { return alHead(cm) }; return nil }()
	sl := func() any { if alTruthy(cm) { return alTail(cm) }; return nil }()
	nz := func() any { if alTruthy(sl) { return nth(1, nth(sl, ta)) }; return nil }()
	cfg := func() any { if alEq(an, alSym("fail")) { return nil }; return alGet(an, "cfg") }()
	dirP := alAnd(
		x,
		func() any {
			return alAnd(
				cfg,
				func() any {
					return (alEqual(x, dv) || alEqual(xaBeLeafIvCkey(cfg, x), xaBeLeafIvCkey(cfg, dv)))
				},
			)
		},
	)
	si := func() any { if alTruthy(dirP) { return nil }; return xaBeLeafRwDop(ref, dv, "l.sar") }()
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
		(alTruthy(dirP) || alTruthy(sarP)) &&
		alTruthy(xaBeLeafRwSingleEntryP(ref, nz, tn, sl)) &&
		alTruthy(xaBeLeafIvBidx(an, nz)) &&
		alTruthy(xaBeLeafIvBidx(an, dbn)) &&
		alTruthy(xaBeLeafIvDomP(alGet(an, "idom"), xaBeLeafIvBidx(an, nz), xaBeLeafIvBidx(an, dbn)))) {
		return alCons(alSym("w2"), sarP)
	} else {
		return nil
	}
}

// Index of candidate W2 nonzero-branch witnesses `ckey(x) -> list of (tn nz-bidx x sl)` under analysis an:
// walks `order` checking `single-entry-p` (constant for 0/1 pred at this two-edge `br` site; in general `refs-to`
// avoids an `order` scan for 0/1 distinct pred while inspecting terminator edges, and scans `order` on multi-pred joins).
func xaBeLeafRwW2Index(ref any, an any) any {
	if alEq(an, alSym("fail")) {
		return map[any]any{}
	} else {
		return xaBeLeafRwW2iNs(ref, an, alGet(an, "cfg"), alGet(ref, "order"), map[any]any{})
	}
}

func xaBeLeafRwW2iNs(ref any, an any, cfg any, ns any, wm any) any {
	if (ns == nil) {
		return wm
	} else {
		tn := alHead(ns)
		b := xaBeLeafRwBlk(ref, tn)
		ta := func() any { if (alTruthy(b) && alEqual(xaBeLeafRwTop(b), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
		ci := func() any { if alTruthy(ta) { return xaBeLeafRwDinst(ref, xaBeLeafRwVname(alHead(ta))) }; return nil }()
		cm := xaBeLeafRwW2Cmp(ci)
		x := func() any { if alTruthy(cm) { return alHead(cm) }; return nil }()
		sl := func() any { if alTruthy(cm) { return alTail(cm) }; return nil }()
		nz := func() any { if alTruthy(sl) { return nth(1, nth(sl, ta)) }; return nil }()
		nzbi := func() any { if (alTruthy(nz) && alTruthy(xaBeLeafRwSingleEntryP(ref, nz, tn, sl))) { return xaBeLeafIvBidx(an, nz) }; return nil }()
		if alTruthy(nzbi) {
			k := xaBeLeafIvCkey(cfg, x)
			e := []any{tn, nzbi, x, sl}
			wm1 := alPut(wm, k, alCons(e, func() any { if alHas(wm, k) { return alGet(wm, k) }; return nil }()))
			return xaBeLeafRwW2iNs(ref, an, cfg, alTail(ns), wm1)
		} else {
			return xaBeLeafRwW2iNs(ref, an, cfg, alTail(ns), wm)
		}
	}
}

// Indexed W2 lookup for divisor dv at block dbn via `wm` (walks `idom` in `xa-be-leaf-iv-dom-p` per candidate): returns `('w2 . sar-p)` or nil.
func xaBeLeafRwW2Wm(ref any, an any, wm any, dbn any, dv any) any {
	dbi := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafIvBidx(an, dbn) }()
	if (dbi == nil) {
		return nil
	} else {
		cfg := alGet(an, "cfg")
		idom := alGet(an, "idom")
		dk := xaBeLeafIvCkey(cfg, dv)
		dHit := func() any { if alHas(wm, dk) { return xaBeLeafRwW2iHit(an, idom, dbi, alGet(wm, dk), nil) }; return nil }()
		if alTruthy(dHit) {
			return alCons(alSym("w2"), nil)
		} else {
			si := xaBeLeafRwDop(ref, dv, "l.sar")
			v0 := func() any { if (alTruthy(si) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1), 3))) { return xaBeLeafRwVname(xaBeLeafRwArg(si, 0)) }; return nil }()
			sk := func() any { if alTruthy(v0) { return xaBeLeafIvCkey(cfg, v0) }; return nil }()
			if (alTruthy(sk) &&
				alHas(wm, sk) &&
				alTruthy(xaBeLeafRwW2iHit(an, idom, dbi, alGet(wm, sk), true))) {
				return alCons(alSym("w2"), true)
			} else {
				return nil
			}
		}
	}
}

func xaBeLeafRwW2iHit(an any, idom any, dbi any, es any, needZ any) any {
	if (es == nil) {
		return nil
	} else if alTruthy(func() any {
		e := alHead(es)
		return alAnd(
			xaBeLeafIvDomP(idom, nth(1, e), dbi),
			func() any {
				return alOr(
					(!alTruthy(needZ)),
					func() any {
						return xaBeLeafIvZ(xaBeLeafRwAv(an, nth(0, e), []any{alSym("var"), nth(2, e)}))
					},
				)
			},
		)
	}()) {
		return nth(0, alHead(es))
	} else {
		return xaBeLeafRwW2iHit(an, idom, dbi, alTail(es), needZ)
	}
}

// Return the SOLE W2 witness block name `tn` for divisor dv at block dbn via `wm` (walks `idom` per candidate), or nil when 0 or >= 2.
func xaBeLeafRwW2SoleWm(ref any, an any, wm any, dbn any, dv any) any {
	dbi := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafIvBidx(an, dbn) }()
	if (dbi == nil) {
		return nil
	} else {
		cfg := alGet(an, "cfg")
		idom := alGet(an, "idom")
		dk := xaBeLeafIvCkey(cfg, dv)
		acc1 := func() any { if alHas(wm, dk) { return xaBeLeafRwW2iCollect(an, idom, dbi, alGet(wm, dk), nil, nil) }; return nil }()
		if (pairp(acc1) && pairp(alTail(acc1))) {
			return nil
		} else {
			si := xaBeLeafRwDop(ref, dv, "l.sar")
			v0 := func() any { if (alTruthy(si) && alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(si, 1), 3))) { return xaBeLeafRwVname(xaBeLeafRwArg(si, 0)) }; return nil }()
			sk := func() any { if alTruthy(v0) { return xaBeLeafIvCkey(cfg, v0) }; return nil }()
			acc2 := func() any { if (alTruthy(sk) && alHas(wm, sk)) { return xaBeLeafRwW2iCollect(an, idom, dbi, alGet(wm, sk), true, acc1) }; return acc1 }()
			if (pairp(acc2) && (alTail(acc2) == nil)) {
				return alHead(acc2)
			} else {
				return nil
			}
		}
	}
}

func xaBeLeafRwW2iCollect(an any, idom any, dbi any, es any, needZ any, acc any) any {
	if ((es == nil) || (pairp(acc) && pairp(alTail(acc)))) {
		return acc
	} else if alTruthy(func() any {
		e := alHead(es)
		return alAnd(
			(!(alTruthy(member(nth(0, e), acc)))),
			func() any {
				return alAnd(
					xaBeLeafIvDomP(idom, nth(1, e), dbi),
					func() any {
						return alOr(
							(!alTruthy(needZ)),
							func() any {
								return xaBeLeafIvZ(xaBeLeafRwAv(an, nth(0, e), []any{alSym("var"), nth(2, e)}))
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafRwW2iCollect(an, idom, dbi, alTail(es), needZ, alCons(nth(0, alHead(es)), acc))
	} else {
		return xaBeLeafRwW2iCollect(an, idom, dbi, alTail(es), needZ, acc)
	}
}

// Indexed W1/W2 divisor witness derivation using precomputed `wm`.
func xaBeLeafRwDivWitWm(ref any, an any, wm any, dbn any, i any) any {
	op := func() any { if alTruthy(i) { return xaBeLeafRwOp(i) }; return "" }()
	if (!(alTruthy(i) &&
		alTruthy(xaBeX64LeafInP(op, []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) &&
		alEqual(xaBeLeafRwDty(i), "i64"))) {
		return nil
	} else {
		dvo := xaBeLeafRwArg(i, 1)
		w1 := (pairp(dvo) &&
			alEq(alHead(dvo), alSym("imm-i")) &&
			numberp(nth(1, dvo)) &&
			(!(alTail(xaBeLeafIvWord(nth(1, dvo))) == 0)))
		if alTruthy(w1) {
			return alCons(alSym("w1"), alTail(xaBeLeafIvWord(nth(1, dvo))))
		} else if ((!(alEq(an, alSym("fail")))) && alTruthy(xaBeLeafRwVname(dvo))) {
			return xaBeLeafRwW2Wm(ref, an, wm, dbn, xaBeLeafRwAliasSrc(ref, xaBeLeafRwVname(dvo), 8))
		} else {
			return nil
		}
	}
}

// Shared W1/W2 divisor witness derivation for a 64-bit integer division instruction `i` in block `dbn` of `ref`:
// returns `('w1 . u)` (u nonzero normalized word), `('w2 . sar-p)`, or nil.
func xaBeLeafRwDivWit(ref any, an any, dbn any, i any) any {
	op := func() any { if alTruthy(i) { return xaBeLeafRwOp(i) }; return "" }()
	if (!(alTruthy(i) &&
		alTruthy(xaBeX64LeafInP(op, []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) &&
		alEqual(xaBeLeafRwDty(i), "i64"))) {
		return nil
	} else {
		dvo := xaBeLeafRwArg(i, 1)
		w1 := (pairp(dvo) &&
			alEq(alHead(dvo), alSym("imm-i")) &&
			numberp(nth(1, dvo)) &&
			(!(alTail(xaBeLeafIvWord(nth(1, dvo))) == 0)))
		if alTruthy(w1) {
			return alCons(alSym("w1"), alTail(xaBeLeafIvWord(nth(1, dvo))))
		} else if ((!(alEq(an, alSym("fail")))) && alTruthy(xaBeLeafRwVname(dvo))) {
			return xaBeLeafRwW2(ref, an, dbn, xaBeLeafRwAliasSrc(ref, xaBeLeafRwVname(dvo), 8))
		} else {
			return nil
		}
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
		wit := xaBeLeafRwDivWit(ref1, an, alHead(d), i)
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

