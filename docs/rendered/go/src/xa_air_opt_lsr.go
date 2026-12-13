// [Alien pure view (go) | 46 fns, 0 structs | 0 effectful]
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

// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
func xaAirOptLoopLsrColdDomP(b int64, h int64, blocks any, idom any, fuel int64) any {
	at := xaAirBlkAttrs(alVecRef(blocks, b))
	p := alGet(idom, b)
	if (alTruthy(xaAirOptLicmTagP(at, "cold")) || alTruthy(xaAirOptLicmTagP(at, "pwf-cold"))) {
		return true
	} else if ((b == h) || (fuel <= 0) || (p == nil) || (p == b)) {
		return nil
	} else {
		return xaAirOptLoopLsrColdDomP(p, h, blocks, idom, alWrap((fuel - 1)))
	}
}

// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
func xaAirOptLoopLsrCspScan(blocks any, b int64, nb int64, i int64, insts any, ni int64) any {
	if (i < ni) {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i)))
		return alAnd(
			(!(alEqual(op, "h.catch.enter") || alEqual(op, "h.arena.enter") || alEqual(op, "h.arena.exit"))),
			func() any {
				return xaAirOptLoopLsrCspScan(blocks, b, nb, alWrap((i + 1)), insts, ni)
			},
		)
	} else if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		return alAnd(
			(!(alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "handler")))),
			func() any {
				return xaAirOptLoopLsrCspScan(blocks, alWrap((b + 1)), nb, 0, is, alLen(is))
			},
		)
	}
}

// Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
// local
func xaAirOptLoopLsrRegBit(r any) int64 {
	if alEqual(r, "rax") {
		return 1
	} else if alEqual(r, "rcx") {
		return 2
	} else if alEqual(r, "rdx") {
		return 4
	} else if alEqual(r, "rsi") {
		return 8
	} else if alEqual(r, "rdi") {
		return 16
	} else if alEqual(r, "r8") {
		return 32
	} else if alEqual(r, "r9") {
		return 64
	} else if alEqual(r, "r10") {
		return 128
	} else {
		return 0
	}
}

// Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
// local
func xaAirOptLoopLsrRegsMask(rs any, m int64) int64 {
	if alEq(rs, alSym("all")) {
		return 255
	} else if ((rs == nil) || (m == 255)) {
		return m
	} else {
		return xaAirOptLoopLsrRegsMask(alTail(rs), (m | xaAirOptLoopLsrRegBit(alHead(rs))))
	}
}

// Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
// local
func xaAirOptLoopLsrPop8(m int64, acc int64) int64 {
	if (m == 0) {
		return acc
	} else {
		return xaAirOptLoopLsrPop8((m & alWrap((m - 1))), alWrap((acc + 1)))
	}
}

// Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
// only in `cold` blocks of CSP-eligible functions.
func xaAirOptLoopLsrInstClobMask(ins any, cspHere any) int64 {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	ln := alLen(op)
	c0 := func() any { if (ln > 0) { return alAt(op, 0) }; return 0 }()
	if (c0 == 108) {
		c2 := func() any { if (ln > 2) { return alAt(op, 2) }; return 0 }()
		if ((c2 == 105) &&
			alEqual(op, "l.isa") &&
			alTruthy(func() any {
				ka := xaAirVGetAttr(xaAirInstAttrs(ins), "isa")
				return (pairp(ka) && (alEqual(alTail(ka), "a64-hvc0") || alEqual(alTail(ka), "a64-smc0")))
			}())) {
			return 255
		} else {
			return xaAirOptLoopLsrRegsMask(xaBeX64MirLClobbers(op, c2, xaAirInstArgs(ins), alSym("all")), 0)
		}
	} else if (c0 == 118) {
		return 0
	} else if (c0 == 104) {
		info := xaAirOpInfo(op)
		if ((info == nil) || (!((nth(5, info) & 497) == 0))) {
			return 255
		} else {
			return 0
		}
	} else if (c0 == 99) {
		if (alEqual(op, "call.ext") || alEqual(op, "call.ext.raw") || alEqual(op, "call.clo")) {
			return 255
		} else if alEqual(op, "call.rt") {
			as := xaAirInstArgs(ins)
			nm := xaAirVCalleeName(as)
			na := xaListLen(as)
			nd := xaListLen(xaAirInstDsts(ins))
			if (alEqual(nm, "rt_w1d_hash_seed") && (na == 1) && (nd == 1)) {
				return 0
			} else if ((alEqual(nm, "rt_w1d_in_nursery") || alEqual(nm, "rt_w1d_vec_writable")) &&
				(na == 2) &&
				(nd == 1)) {
				return 128
			} else if (alTruthy(cspHere) &&
				(!(stringp(nm) && alTruthy(xaBeX64RtNogcP(nm)))) &&
				(!(alTruthy(xaAirOptLDpNogcCallP(op, xaAirInstAttrs(ins)))))) {
				return 0
			} else {
				return 255
			}
		} else if (alTruthy(cspHere) && (alEqual(op, "call") || alEqual(op, "call.u"))) {
			return 0
		} else {
			return 255
		}
	} else {
		return 255
	}
}

// Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
func xaAirOptLoopLsrClob(bids any, fn any, blocks any, csp any, mask int64, i int64, insts any, ni int64, cspHere any) int64 {
	if (mask == 255) {
		return 8
	} else if (i < ni) {
		return xaAirOptLoopLsrClob(
			bids,
			fn,
			blocks,
			csp,
			(mask | xaAirOptLoopLsrInstClobMask(alVecRef(insts, i), cspHere)),
			alWrap((i + 1)),
			insts,
			ni,
			cspHere,
		)
	} else if (bids == nil) {
		return xaAirOptLoopLsrPop8(mask, 0)
	} else {
		blk := alVecRef(blocks, alHead(bids))
		dc := xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")
		fa := xaAirFnAttrs(fn)
		is := xaAirBlkInsts(blk)
		csp1 := func() any {
			if (alTruthy(dc) && alEq(csp, alSym("unk"))) {
				return alAnd(
					(!(alTruthy(xaAirOptLicmTagP(fa, "isr")))),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirOptLicmTagP(fa, "acr-preempt")))),
							func() any {
								return xaAirOptLoopLsrCspScan(blocks, 0, alLen(blocks), 0, nil, 0)
							},
						)
					},
				)
			} else {
				return csp
			}
		}()
		return xaAirOptLoopLsrClob(
			alTail(bids),
			fn,
			blocks,
			csp1,
			mask,
			0,
			is,
			alLen(is),
			alAnd(dc, func() any { return csp1 }),
		)
	}
}

// True when AIR type `ty` occupies a GPR (`'gp` class or materialized `b1`; excludes FP and SIMD).
// local
func xaAirOptLoopLsrGpTyP(ty any) any {
	return (alEq(xaAirOptLicmRclass(ty), alSym("gp")) || alEqual(ty, "b1"))
}

// Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD).
func xaAirOptLoopLsrHdrGp(ps any, n int64) int64 {
	if (ps == nil) {
		return n
	} else {
		return xaAirOptLoopLsrHdrGp(
			alTail(ps),
			func() any { if alTruthy(xaAirOptLoopLsrGpTyP(nth(1, alHead(ps)))) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
func xaAirOptLoopLsrCanonVar(vn any, fx_2 any, d int64) any {
	ins := func() any { if (d >= 8) { return nil }; return xaAirOptLoopDef(vn, fx_2) }()
	if (ins == nil) {
		return vn
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (pairp(as) &&
			alTruthy(xaAirOptLicmVarP(alHead(as))) &&
			(alEqual(op, "l.val.bits") ||
				alEqual(op, "l.fix.word") ||
				alEqual(op, "l.copy") ||
				alEqual(op, "h.refine"))) {
			return xaAirOptLoopLsrCanonVar(nth(1, alHead(as)), fx_2, alWrap((d + 1)))
		} else {
			return vn
		}
	}
}

// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
func xaAirOptLoopLsrRematP(ins any) any {
	return alAnd(
		(!(ins == nil)),
		func() any {
			return func() any {
				op := xaAirOptLicmOpstr(xaAirInstOp(ins))
				as := xaAirInstArgs(ins)
				return alOr(
					alAnd(
						alEqual(op, "h.const"),
						func() any {
							return alAnd(
								pairp(as),
								func() any {
									return alAnd(
										pairp(alHead(as)),
										func() any {
											return func() any {
												tg := alHead(alHead(as))
												return (alEq(tg, alSym("imm-nil")) ||
													alEq(tg, alSym("imm-t")) ||
													(alEq(tg, alSym("imm-i")) &&
														numberp(nth(1, alHead(as))) &&
														(nth(1, alHead(as)) >= -268435456) &&
														(nth(1, alHead(as)) < 268435456)))
											}()
										},
									)
								},
							)
						},
					),
					func() any {
						return alAnd(alEqual(op, "l.add"), func() any { return xaAirOptLicmNoVarsP(as) })
					},
				)
			}()
		},
	)
}

// Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
// local
func xaAirOptLoopLsrSuccsOps(ops any, blkidx any, seen any, acc any) any {
	if (ops == nil) {
		return alCons(seen, acc)
	} else {
		a := alHead(ops)
		bn := func() any {
			if (pairp(a) && alEq(alHead(a), alSym("blk-ref"))) {
				return nth(1, a)
			} else if (pairp(a) &&
				alEq(alHead(a), alSym("sw-arm")) &&
				pairp(nth(2, a)) &&
				alEq(alHead(nth(2, a)), alSym("blk-ref"))) {
				return nth(1, nth(2, a))
			} else {
				return nil
			}
		}()
		tid := func() any { if (bn == nil) { return nil }; return alGet(blkidx, bn) }()
		if (numberp(tid) && (!(alHas(seen, tid)))) {
			return xaAirOptLoopLsrSuccsOps(alTail(ops), blkidx, alPut(seen, tid, true), alCons(tid, acc))
		} else {
			return xaAirOptLoopLsrSuccsOps(alTail(ops), blkidx, seen, acc)
		}
	}
}

// Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
// local
func xaAirOptLoopLsrBlkSuccs(blk any, blkidx any, i int64, insts []any, ni int64, seen any, acc any) any {
	if (i < ni) {
		r := xaAirOptLoopLsrSuccsOps(xaAirInstArgs(alVecRef(insts, i)), blkidx, seen, acc)
		return xaAirOptLoopLsrBlkSuccs(blk, blkidx, alWrap((i + 1)), insts, ni, alHead(r), alTail(r))
	} else {
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return acc
		} else {
			return alTail(xaAirOptLoopLsrSuccsOps(xaAirTermArgs(tm), blkidx, seen, acc))
		}
	}
}

// Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
// local
func xaAirOptLoopLsrAddUnseen(ss any, wl any, reach any) any {
	if (ss == nil) {
		return alCons(wl, reach)
	} else if alHas(reach, alHead(ss)) {
		return xaAirOptLoopLsrAddUnseen(alTail(ss), wl, reach)
	} else {
		return xaAirOptLoopLsrAddUnseen(alTail(ss), alCons(alHead(ss), wl), alPut(reach, alHead(ss), true))
	}
}

// Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
// local
func xaAirOptLoopLsrReach(wl any, blocks any, blkidx any, reach any, succM any, cap_2 int64) any {
	if (alLen(reach) > cap_2) {
		return nil
	} else if (wl == nil) {
		return alCons(reach, succM)
	} else {
		b := alHead(wl)
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		ss := xaAirOptLoopLsrBlkSuccs(blk, blkidx, 0, is, alLen(is), map[any]any{}, nil)
		pr := xaAirOptLoopLsrAddUnseen(ss, alTail(wl), reach)
		return xaAirOptLoopLsrReach(alHead(pr), blocks, blkidx, alTail(pr), alPut(succM, b, ss), cap_2)
	}
}

// Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
// local
func xaAirOptLoopLsrRevReach(rpo any, reach any, acc any) any {
	if (rpo == nil) {
		return acc
	} else if alHas(reach, alHead(rpo)) {
		return xaAirOptLoopLsrRevReach(alTail(rpo), reach, alCons(alHead(rpo), acc))
	} else {
		return xaAirOptLoopLsrRevReach(alTail(rpo), reach, acc)
	}
}

// Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
// local
func xaAirOptLoopLsrOpsUses(ops any, defs any, uses any) any {
	if (ops == nil) {
		return uses
	} else {
		a := alHead(ops)
		if alTruthy(xaAirOptLicmVarP(a)) {
			vn := nth(1, a)
			return xaAirOptLoopLsrOpsUses(
				alTail(ops),
				defs,
				func() any { if (alHas(defs, vn) || alHas(uses, vn)) { return uses }; return alPut(uses, vn, true) }(),
			)
		} else if (pairp(a) && alEq(alHead(a), alSym("blk-ref"))) {
			return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2, a), alTail(ops)), defs, uses)
		} else if (pairp(a) &&
			alEq(alHead(a), alSym("sw-arm")) &&
			pairp(nth(2, a)) &&
			alEq(alHead(nth(2, a)), alSym("blk-ref"))) {
			return xaAirOptLoopLsrOpsUses(xaAppendFast(nth(2, nth(2, a)), alTail(ops)), defs, uses)
		} else {
			return xaAirOptLoopLsrOpsUses(alTail(ops), defs, uses)
		}
	}
}

// Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
// local
func xaAirOptLoopLsrBlkUd(insts []any, i int64, ni int64, uses any, defs any) any {
	if (i >= ni) {
		return alCons(uses, defs)
	} else {
		ins := alVecRef(insts, i)
		u1 := xaAirOptLoopLsrOpsUses(xaAirInstArgs(ins), defs, uses)
		d1 := xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirInstDsts(ins), nil), defs)
		return xaAirOptLoopLsrBlkUd(insts, alWrap((i + 1)), ni, u1, d1)
	}
}

// Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
// local
func xaAirOptLoopLsrUdMap(rbids any, blocks any, acc any) any {
	if (rbids == nil) {
		return acc
	} else {
		b := alHead(rbids)
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		pd := xaAirOptLicmNameSet(xaAirOptLicmDstList(xaAirBlkParams(blk), nil), map[any]any{})
		ud := xaAirOptLoopLsrBlkUd(is, 0, alLen(is), map[any]any{}, pd)
		u2 := func() any { if (tm == nil) { return alHead(ud) }; return xaAirOptLoopLsrOpsUses(xaAirTermArgs(tm), alTail(ud), alHead(ud)) }()
		return xaAirOptLoopLsrUdMap(alTail(rbids), blocks, alPut(acc, b, alCons(u2, alTail(ud))))
	}
}

// Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
// local
func xaAirOptLoopLsrSuccsIn(ss any, lin any, defs any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		li := alGet(lin, alHead(ss))
		return xaAirOptLoopLsrSuccsIn(
			alTail(ss),
			lin,
			defs,
			func() any { if (li == nil) { return acc }; return xaAirOptLicmLvUnion(mapKeys(li), li, defs, acc) }(),
		)
	}
}

// One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
// local
func xaAirOptLoopLsrLivePass(rbids any, udM any, succM any, lin any, chg any) any {
	if (rbids == nil) {
		return alCons(lin, chg)
	} else {
		b := alHead(rbids)
		ud := alGet(udM, b)
		old := alGet(lin, b)
		in1 := xaAirOptLoopLsrSuccsIn(alGet(succM, b), lin, alTail(ud), alHead(ud))
		grew := ((old == nil) || (!(alLen(in1) == alLen(old))))
		return xaAirOptLoopLsrLivePass(
			alTail(rbids),
			udM,
			succM,
			alPut(lin, b, in1),
			alOr(chg, func() any { return grew }),
		)
	}
}

// Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
// local
func xaAirOptLoopLsrLiveFix(rbids any, udM any, succM any, lin any, k int64, lim int64) any {
	r := xaAirOptLoopLsrLivePass(rbids, udM, succM, lin, nil)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (k >= lim) {
		return nil
	} else {
		return xaAirOptLoopLsrLiveFix(rbids, udM, succM, alHead(r), alWrap((k + 1)), lim)
	}
}

// Counts distinct canonicalized non-rematerializable GPR values in `ks` defined outside loop `lp`.
// Materialized `b1` values occupy `raw-int` GPRs across the loop (only intra-block flag-resident compares stay in
// RFLAGS, and those are defined inside `lp` rather than crossing from outside `lp` into header `h`).
// local
func xaAirOptLoopLsrCountGp(ks any, lp any, fx_2 any, inv any) int64 {
	if (ks == nil) {
		return alLen(inv)
	} else {
		u := xaAirOptLoopLsrCanonVar(alHead(ks), fx_2, 0)
		vt := alVecRef(fx_2, 2)
		st := func() any { if ((!(alHas(inv, u))) && alTruthy(xaAirOptLoopLsrGpTyP(xaAirOptLicmTypeOf(u, vt)))) { return xaAirOptLicmSite(u, vt, alVecRef(fx_2, 0)) }; return nil }()
		add := (pairp(st) &&
			(!(alHas(alVecRef(lp, 1), nth(0, st)))) &&
			(!(alTruthy(xaAirOptLoopLsrRematP(nth(1, st))))))
		return xaAirOptLoopLsrCountGp(
			alTail(ks),
			lp,
			fx_2,
			func() any { if alTruthy(add) { return alPut(inv, u, true) }; return inv }(),
		)
	}
}

// Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
// Fails closed to 8 if the reachable CFG exceeds the liveness budget.
func xaAirOptLoopLsrInvGp(lp any, fx_2 any) int64 {
	h := alVecRef(lp, 0)
	blocks := alVecRef(fx_2, 0)
	blkidx := alVecRef(fx_2, 1)
	rr := xaAirOptLoopLsrReach(
		[]any{h},
		blocks,
		blkidx,
		alPut(map[any]any{}, h, true),
		map[any]any{},
		512,
	)
	if (rr == nil) {
		return 8
	} else {
		rb0 := xaAirOptLoopLsrRevReach(alVecRef(fx_2, 4), alHead(rr), nil)
		rbids := func() any { if (xaListLen(rb0) == alLen(alHead(rr))) { return rb0 }; return mapKeys(alHead(rr)) }()
		udM := xaAirOptLoopLsrUdMap(rbids, blocks, map[any]any{})
		lin := xaAirOptLoopLsrLiveFix(rbids, udM, alTail(rr), map[any]any{}, 0, 32)
		if (lin == nil) {
			return 8
		} else {
			lh := alGet(lin, h)
			if (lh == nil) {
				return 0
			} else {
				return xaAirOptLoopLsrCountGp(mapKeys(lh), lp, fx_2, map[any]any{})
			}
		}
	}
}

// Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
func xaAirOptR4M4bPreLoop(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptR4M4bPreLoop(alTail(fns), alCons(xaAirM4bOptLFnPre(alHead(fns)), acc))
	}
}

// Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
func xaAirOptR4M4bPostLoop(fns any, roFns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptR4M4bPostLoop(alTail(fns), roFns, alCons(xaAirM4bOptLFnPostRo(alHead(fns), roFns), acc))
	}
}

// Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
// printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
func xaAirOptPtwOrderDump(src any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alTail(pr)
	} else {
		m := alTail(pr)
		nm := xaAirModName(m)
		md := xaAirModData(m)
		at := xaAirModAttrs(m)
		fns0 := xaAirOptKdModPass(xaAirModFuncs(m), md)
		sp := xaAirOptLFnsPreLoop(fns0, nil)
		mp := xaAirOptR4M4bPreLoop(fns0, nil)
		so := xaAirPtwPostFnsData(xaAirPtwModPassSafe(sp, md), md)
		m0 := xaAirIpaSvnmPromoteX64(xaAirOptLInlineRoLoopFns(xaAirIpaLenRangeLMod(xaAirPtwModPassSafe(mp, md), md)))
		mo := xaAirOptR2PostModData(
			xaAirOptLInlineStraightMod(xaAirOptR4M4bPostLoop(m0, xaAirPwfRoFns(m0, map[any]any{}), nil)),
			md,
		)
		return []any{
			xaAirPrintMod(xaAirMkMod(nm, md, sp, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, mp, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, so, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, mo, at)),
		}
	}
}

// Collect `sb-m` (`var -> t` for `(l.tc.load (type i64) (sym sandbox))`) and `cmp-m` (`var -> 'f|'t` for `==2` / `!=2`).
// local
func xaAirNosb2ScanInsts(insts any, i int64, n int64, sbM any, cmpM any) any {
	if (i >= n) {
		return alCons(sbM, cmpM)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alTruthy(xaAirOptLicmSandboxTcP(op, as))) {
			return xaAirNosb2ScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(sbM, xaAirVDstName(alHead(ds)), true),
				cmpM,
			)
		} else if (pairp(ds) &&
			(alTail(ds) == nil) &&
			(alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
			pairp(as) &&
			pairp(alTail(as)) &&
			(alTail(alTail(as)) == nil) &&
			alTruthy(func() any {
				a0 := nth(0, as)
				a1 := nth(1, as)
				return ((alEq(xaAirVOpTag(a0), alSym("var")) &&
						alHas(sbM, xaAirVOpArg1(a0)) &&
						alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(a1), 2)) ||
					(alEq(xaAirVOpTag(a1), alSym("var")) &&
						alHas(sbM, xaAirVOpArg1(a1)) &&
						alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(a0), 2)))
			}())) {
			return xaAirNosb2ScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				sbM,
				alPut(cmpM, xaAirVDstName(alHead(ds)), func() any { if alEqual(op, "l.eq") { return alSym("f") }; return true }()),
			)
		} else {
			return xaAirNosb2ScanInsts(insts, alWrap((i + 1)), n, sbM, cmpM)
		}
	}
}

// Scan all blocks of a function for `sandbox == 2` / `sandbox != 2` comparisons (two passes handle reverse block order).
// local
func xaAirNosb2ScanBlks(blks any, b int64, nb int64, sbM any, cmpM any) any {
	if (b >= nb) {
		return alCons(sbM, cmpM)
	} else {
		is := xaAirBlkInsts(alVecRef(blks, b))
		r := xaAirNosb2ScanInsts(is, 0, alLen(is), sbM, cmpM)
		return xaAirNosb2ScanBlks(blks, alWrap((b + 1)), nb, alHead(r), alTail(r))
	}
}

// Rewrite `l.eq/l.ne sb 2` instructions to constant comparisons (`0 == 1` / `0 == 0`) for any non-branch uses (e.g. `l.select`).
// local
func xaAirNosb2RwInsts(insts any, i int64, n int64, cmpM any, acc any, chg any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		k := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alGet(cmpM, xaAirVDstName(alHead(ds))) }; return nil }()
		if (k == nil) {
			return xaAirNosb2RwInsts(insts, alWrap((i + 1)), n, cmpM, alCons(ins, acc), chg)
		} else {
			nins := xaAirMkInst(
				ds,
				"l.eq",
				[]any{
					[]any{alSym("imm-i"), 0},
					[]any{alSym("imm-i"), func() any { if alEq(k, true) { return 0 }; return 1 }()},
				},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirNosb2RwInsts(insts, alWrap((i + 1)), n, cmpM, alCons(nins, acc), true)
		}
	}
}

// Rewrite `(br c t-tgt f-tgt)` to `(jump f-tgt)` / `(jump t-tgt)` when `c` is in `cmp-m` (strict 3-arg `br` arity check).
// local
func xaAirNosb2RwTerm(tm any, cmpM any) any {
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return alCons(tm, nil)
	} else {
		as := xaAirTermArgs(tm)
		ok3 := (pairp(as) &&
			pairp(alTail(as)) &&
			pairp(alTail(alTail(as))) &&
			(alTail(alTail(alTail(as))) == nil))
		c := func() any { if alTruthy(ok3) { return alHead(as) }; return nil }()
		k := func() any { if ((!(c == nil)) && alEq(xaAirVOpTag(c), alSym("var"))) { return alGet(cmpM, xaAirVOpArg1(c)) }; return nil }()
		if (k == nil) {
			return alCons(tm, nil)
		} else {
			return alCons(xaAirMkTerm(
				"jump",
				[]any{func() any { if alEq(k, true) { return nth(1, as) }; return nth(2, as) }()},
				xaAirTermSrc(tm),
				xaAirTermAttrs(tm),
			), true)
		}
	}
}

// Rewrite all blocks of `fn` using `cmp-m`.
// local
func xaAirNosb2RwBlks(blks any, b int64, nb int64, cmpM any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		blk := alVecRef(blks, b)
		is := xaAirBlkInsts(blk)
		ri := xaAirNosb2RwInsts(is, 0, alLen(is), cmpM, nil, nil)
		rt := xaAirNosb2RwTerm(xaAirBlkTerm(blk), cmpM)
		c1 := alOr(alTail(ri), func() any { return alTail(rt) })
		nb1 := func() any {
			if alTruthy(c1) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(ri),
					alHead(rt),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirNosb2RwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			cmpM,
			alCons(nb1, acc),
			alOr(chg, func() any { return c1 }),
		)
	}
}

// Fold `(l.tc.load sandbox) == 2` -> false in one AIR-L function, then clean up CFG & dead code.
func xaAirOptNoSb2Fn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	s0 := xaAirNosb2ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{})
	s1 := func() any { if (alLen(alHead(s0)) == 0) { return s0 }; return xaAirNosb2ScanBlks(blks, 0, nb, alHead(s0), alTail(s0)) }()
	cmpM := alTail(s1)
	if (alLen(cmpM) == 0) {
		return fn
	} else {
		rw := xaAirNosb2RwBlks(blks, 0, nb, cmpM, nil, nil)
		if (!alTruthy(alTail(rw))) {
			return fn
		} else {
			return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alHead(rw)))
		}
	}
}

// Fold `(l.tc.load sandbox) == 2` -> false across a list of AIR-L functions.
func xaAirOptNoSb2Fns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptNoSb2Fns(alTail(fns), alCons(xaAirOptNoSb2Fn(alHead(fns)), acc))
	}
}

// Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module.
func xaAirOptNoSb2Mod(lmod any) any {
	return xaAirMkMod(
		xaAirModName(lmod),
		xaAirModData(lmod),
		xaAirOptNoSb2Fns(xaAirModFuncs(lmod), nil),
		xaAirModAttrs(lmod),
	)
}

// True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard).
func xaAirR5HasLhP(blks []any, b int64, nb int64) bool {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, b)), "loop-header")) {
		return true
	} else {
		return xaAirR5HasLhP(blks, alWrap((b + 1)), nb)
	}
}

// Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`.
func xaAirR5ubOpsHasVar(ops any, pnm any) bool {
	if (ops == nil) {
		return nil
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) {
			return true
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR5ubOpsHasVar(xaAppendFast(xaAirVOpArg2(a), alTail(ops)), pnm)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR5ubOpsHasVar(alCons(nth(2, a), alTail(ops)), pnm)
		} else {
			return xaAirR5ubOpsHasVar(alTail(ops), pnm)
		}
	}
}

// True when `iv[i..n)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
// local
func xaAirR5IvHasLenloadP(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.load") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), 3)) {
			return true
		} else {
			return xaAirR5IvHasLenloadP(iv, alWrap((i + 1)), n)
		}
	}
}

// True when any block in `blks[b..nb)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
func xaAirR5HasLenloadP(blks []any, b int64, nb int64) bool {
	if (b >= nb) {
		return nil
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		if alTruthy(xaAirR5IvHasLenloadP(iv, 0, alLen(iv))) {
			return true
		} else {
			return xaAirR5HasLenloadP(blks, alWrap((b + 1)), nb)
		}
	}
}

// Single-pass opcode bitmask scan for `xa-air-opt-r5-post-fn` fast-path guards (zero map allocations).
// Bits: 1=loop-header, 2=l.load i64 3, 4=l.sar, 8=l.shl, 16=l.ult, 32=l.ge -2^31, 64=trunc/sext/loadx/storex, 128=cold.
// local
func xaAirR5ScanIv(iv []any, i int64, n int64, fl int64) int64 {
	if ((i >= n) || ((fl & 126) == 126)) {
		return fl
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		f1 := func() any {
			if alEqual(op, "l.sar") {
				return (fl | 4)
			} else if alEqual(op, "l.shl") {
				return (fl | 8)
			} else if alEqual(op, "l.ult") {
				return (fl | 16)
			} else if (alEqual(op, "l.trunc") ||
				alEqual(op, "l.sext") ||
				alEqual(op, "l.loadx") ||
				alEqual(op, "l.storex")) {
				return (fl | 64)
			} else if (alEqual(op, "l.load") &&
				(xaListLen(as) == 3) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
				alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(2, as)), 3)) {
				return (fl | 2)
			} else if (alEqual(op, "l.ge") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), -2147483648)) {
				return (fl | 32)
			} else {
				return fl
			}
		}()
		return xaAirR5ScanIv(iv, alWrap((i + 1)), n, f1)
	}
}

// Accumulate `xa-air-r5-scan-iv` bits plus `"loop-header"` (1) and `"cold"` (128) across `blks[b..nb)`.
func xaAirR5ScanFlags(blks []any, b int64, nb int64, fl int64) int64 {
	if ((b >= nb) || (fl == 255)) {
		return fl
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		f1 := func() any { if alTruthy(xaAirVHasAttrP(at, "loop-header")) { return (fl | 1) }; return fl }()
		f2 := func() any { if alTruthy(xaAirVHasAttrP(at, "cold")) { return (f1 | 128) }; return f1 }()
		return xaAirR5ScanFlags(blks, alWrap((b + 1)), nb, xaAirR5ScanIv(iv, 0, alLen(iv), f2))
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

