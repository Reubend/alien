// [Alien pure view (go) | 26 fns, 0 structs | 0 effectful]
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

// Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
func xaAirOptLoopLsrHdrGp(ps any, n int64) int64 {
	if (ps == nil) {
		return n
	} else {
		return xaAirOptLoopLsrHdrGp(
			alTail(ps),
			func() any { if alEq(xaAirOptLicmRclass(nth(1, alHead(ps))), alSym("gp")) { return alWrap((n + 1)) }; return n }(),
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

// Counts distinct canonicalized non-rematerializable `'gp` values in `ks` defined outside loop `lp`.
// local
func xaAirOptLoopLsrCountGp(ks any, lp any, fx_2 any, inv any) int64 {
	if (ks == nil) {
		return alLen(inv)
	} else {
		u := xaAirOptLoopLsrCanonVar(alHead(ks), fx_2, 0)
		vt := alVecRef(fx_2, 2)
		st := func() any { if ((!(alHas(inv, u))) && alEq(xaAirOptLicmRclass(xaAirOptLicmTypeOf(u, vt)), alSym("gp"))) { return xaAirOptLicmSite(u, vt, alVecRef(fx_2, 0)) }; return nil }()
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
		mo := xaAirOptR2PostMod(xaAirOptLInlineStraightMod(xaAirOptR4M4bPostLoop(m0, xaAirPwfRoFns(m0, map[any]any{}), nil)))
		return []any{
			xaAirPrintMod(xaAirMkMod(nm, md, sp, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, mp, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, so, at)),
			xaAirPrintMod(xaAirMkMod(nm, md, mo, at)),
		}
	}
}

