// [Alien pure view (go) | 260 fns, 0 structs | 0 effectful]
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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
}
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

// O(nb) incoming-edge argument collector (`blk-name -> (arg-list ...)`), replacing O(nb^2) all-block scans in `m8` & `r11ss`.
// local
func xaAirR5IncOps(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("blk-ref")) {
			tnm := alStr(xaAirVOpArg1(o))
			return xaAirR5IncOps(alTail(ops), alPut(m, tnm, alCons(xaAirVOpArg2(o), alGet(m, tnm))))
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR5IncOps(alCons(nth(2, o), alTail(ops)), m)
		} else {
			return xaAirR5IncOps(alTail(ops), m)
		}
	}
}

func xaAirR5CollectIncArgs(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		return xaAirR5CollectIncArgs(
			blks,
			alWrap((b + 1)),
			nb,
			func() any { if (tm == nil) { return m }; return xaAirR5IncOps(xaAirTermArgs(tm), m) }(),
		)
	}
}

// Build `idom[b] -> ascending list of direct dom-tree children` in O(nb) for fast dominated-subtree walks.
func xaAirR5DomChildren(b int64, idom any, m any) any {
	if (b <= 0) {
		return m
	} else {
		p := alGet(idom, b)
		return xaAirR5DomChildren(
			alWrap((b - 1)),
			idom,
			func() any { if (p == nil) { return m }; return alPut(m, p, alCons(b, alGet(m, p))) }(),
		)
	}
}

// O(deg_in) check whether any predecessor of `b` in `preds-m` is non-cold (`not cold` and `not pwf-cold`).
func xaAirR5HasHotPredM(blks []any, ps any) bool {
	if (ps == nil) {
		return nil
	} else {
		at := xaAirBlkAttrs(alVecRef(blks, alHead(ps)))
		if ((!(alTruthy(xaAirVHasAttrP(at, "cold")))) && (!(alTruthy(xaAirVHasAttrP(at, "pwf-cold"))))) {
			return true
		} else {
			return xaAirR5HasHotPredM(blks, alTail(ps))
		}
	}
}

// O(|m|) unordered `map-fold` collecting already-used `"ll<N>#"` prefixes from `blkidx` or `valtbl`.
func xaAirR5LlUsedPfx(m any, acc any) any {
	return alMapFold(func(u any, k any, _v any) any {
		s := func() any { if stringp(k) { return k }; return alStr(k) }()
		if ((alLen(s) >= 4) && alTruthy(stringEqAt(s, 0, "ll"))) {
			p := stringFind(s, "#", 2)
			if (p >= 2) {
				return alPut(u, alSub(s, 0, alWrap((p + 1))), true)
			} else {
				return u
			}
		} else {
			return u
		}
	}, acc, m)
}

// O(nb) `jump`/`br`-only incoming edge collector: maps `bname -> 'bad` on self-edge or non-jump/br ref, else list of edge arg-lists.
// local
func xaAirR5JbMarkBad(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("blk-ref")) {
			return xaAirR5JbMarkBad(alTail(ops), alPut(m, alStr(xaAirVOpArg1(o)), alSym("bad")))
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR5JbMarkBad(alCons(nth(2, o), alTail(ops)), m)
		} else {
			return xaAirR5JbMarkBad(alTail(ops), m)
		}
	}
}

// local
func xaAirR5JbAddRef(ref any, bnm string, m any) any {
	if (!(alEq(xaAirVOpTag(ref), alSym("blk-ref")))) {
		return m
	} else {
		tnm := alStr(xaAirVOpArg1(ref))
		if alEqual(tnm, bnm) {
			return alPut(m, tnm, alSym("bad"))
		} else if alEq(alGet(m, tnm), alSym("bad")) {
			return m
		} else {
			return alPut(m, tnm, alCons(xaAirVOpArg2(ref), alGet(m, tnm)))
		}
	}
}

func xaAirR5CollectJbInc(blks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaAirR5CollectJbInc(blks, alWrap((b + 1)), nb, m)
		} else {
			bnm := alStr(xaAirBlkName(blk))
			top := alStr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			return xaAirR5CollectJbInc(
				blks,
				alWrap((b + 1)),
				nb,
				func() any {
					if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
						return xaAirR5JbAddRef(nth(0, tas), bnm, m)
					} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
						return xaAirR5JbAddRef(nth(2, tas), bnm, xaAirR5JbAddRef(nth(1, tas), bnm, m))
					} else {
						return xaAirR5JbMarkBad(tas, m)
					}
				}(),
			)
		}
	}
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

// Propagate `nn-m` exclusive upper bounds `0 <= v < C` into non-entry, non-handler, non-inst-target `i64` block
// parameters `p` when EVERY incoming edge `pred -> b` passes either `p` itself (inductive self-copy), an immediate
// in `[0, 67108863]`, or a var `v` proven `< C_e` on `pred -> b` (via `xa-air-r17sf-edge-ult-lim`), with >= 1 non-self edge.
// Return `-1` on unproven or unrecognized edge, `-2` if all refs to `tbnm` in `ops` were self-copies, or `hi > 0`.
// Starts with `best = -3` ("not yet seen") so any listed predecessor with no recognized ref to `tbnm` fails closed (`-1`).
// local
func xaAirR19nnEdgeLim(p int64, tb int64, tbnm string, j int64, pnm string, blks []any, bi any, defM any, m any, idom any, nb int64) int64 {
	tm := xaAirBlkTerm(alVecRef(blks, p))
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	return xaAirR19nnOpsLim(tas, p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, -3)
}

// local
func xaAirR19nnOpsLim(ops any, p int64, tb int64, tbnm string, j int64, pnm string, blks []any, bi any, defM any, m any, idom any, nb int64, best int64) int64 {
	if (ops == nil) {
		if (best == -3) {
			return -1
		} else {
			return best
		}
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), tbnm)) {
			as := xaAirVOpArg2(a)
			if (!(j < xaListLen(as))) {
				return -1
			} else {
				op := nth(j, as)
				ot := xaAirVOpTag(op)
				el := func() any {
					if (alEq(ot, alSym("var")) && alEqual(xaAirVOpArg1(op), pnm)) {
						return -2
					} else if (alEq(ot, alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
						(xaAirVOpArg1(op) >= 0) &&
						(xaAirVOpArg1(op) < 67108864)) {
						return alWrap((xaAirVOpArg1(op) + 1))
					} else if alEq(ot, alSym("var")) {
						return xaAirR17sfEdgeUltLim(p, tb, xaAirVOpArg1(op), blks, bi, defM, m, idom, nb)
					} else {
						return -1
					}
				}()
				if (el == -1) {
					return -1
				} else if (el == -2) {
					return xaAirR19nnOpsLim(
						alTail(ops),
						p,
						tb,
						tbnm,
						j,
						pnm,
						blks,
						bi,
						defM,
						m,
						idom,
						nb,
						func() any { if (best == -3) { return -2 }; return best }(),
					)
				} else {
					return xaAirR19nnOpsLim(
						alTail(ops),
						p,
						tb,
						tbnm,
						j,
						pnm,
						blks,
						bi,
						defM,
						m,
						idom,
						nb,
						func() any { if (el > best) { return el }; return best }(),
					)
				}
			}
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR19nnOpsLim(
				alCons(nth(2, a), alTail(ops)),
				p,
				tb,
				tbnm,
				j,
				pnm,
				blks,
				bi,
				defM,
				m,
				idom,
				nb,
				best,
			)
		} else {
			return xaAirR19nnOpsLim(alTail(ops), p, tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, best)
		}
	}
}

// local
func xaAirR19nnPredsLim(ps any, tb int64, tbnm string, j int64, pnm string, blks []any, bi any, defM any, m any, idom any, nb int64, hi int64) int64 {
	if (ps == nil) {
		return hi
	} else {
		el := xaAirR19nnEdgeLim(alHead(ps), tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb)
		if (el == -1) {
			return -1
		} else if (el == -2) {
			return xaAirR19nnPredsLim(alTail(ps), tb, tbnm, j, pnm, blks, bi, defM, m, idom, nb, hi)
		} else {
			return xaAirR19nnPredsLim(
				alTail(ps),
				tb,
				tbnm,
				j,
				pnm,
				blks,
				bi,
				defM,
				m,
				idom,
				nb,
				func() any { if (el > hi) { return el }; return hi }(),
			)
		}
	}
}

// local
func xaAirR19nnPs(ps any, j int64, b int64, bnm string, preds any, blks []any, bi any, defM any, idom any, nb int64, m any, chg any) any {
	if (ps == nil) {
		return alCons(m, chg)
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		if ((!(alEqual(pty, "i64"))) || alHas(m, pnm)) {
			return xaAirR19nnPs(alTail(ps), alWrap((j + 1)), b, bnm, preds, blks, bi, defM, idom, nb, m, chg)
		} else {
			hl := xaAirR19nnPredsLim(preds, b, bnm, j, pnm, blks, bi, defM, m, idom, nb, -2)
			if (hl > 0) {
				return xaAirR19nnPs(
					alTail(ps),
					alWrap((j + 1)),
					b,
					bnm,
					preds,
					blks,
					bi,
					defM,
					idom,
					nb,
					alPut(m, pnm, alCons(alCons(b, hl), alGet(m, pnm))),
					true,
				)
			} else {
				return xaAirR19nnPs(alTail(ps), alWrap((j + 1)), b, bnm, preds, blks, bi, defM, idom, nb, m, chg)
			}
		}
	}
}

// local
func xaAirR19nnBlks(blks []any, b int64, nb int64, bi any, predsM any, defM any, idom any, it any, m any, chg any) any {
	if (b >= nb) {
		return alCons(m, chg)
	} else {
		blk := alVecRef(blks, b)
		bnm := alStr(xaAirBlkName(blk))
		ps := xaAirBlkParams(blk)
		pr := alGet(predsM, b)
		if ((b == 0) ||
			(ps == nil) ||
			(pr == nil) ||
			alHas(it, bnm) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) {
			return xaAirR19nnBlks(blks, alWrap((b + 1)), nb, bi, predsM, defM, idom, it, m, chg)
		} else {
			r := xaAirR19nnPs(ps, 0, b, bnm, pr, blks, bi, defM, idom, nb, m, chg)
			return xaAirR19nnBlks(blks, alWrap((b + 1)), nb, bi, predsM, defM, idom, it, alHead(r), alTail(r))
		}
	}
}

func xaAirR19NnBparams(blks []any, nb int64, bi any, predsM any, defM any, idom any, m any, rem int64) any {
	if (rem <= 0) {
		return m
	} else {
		it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
		r := xaAirR19nnBlks(blks, 1, nb, bi, predsM, defM, idom, it, m, nil)
		if alTruthy(alTail(r)) {
			return xaAirR19NnBparams(blks, nb, bi, predsM, defM, idom, alHead(r), alWrap((rem - 1)))
		} else {
			return alHead(r)
		}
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

// local
func xaAirR19sbU64GeP(s int64, n int64) bool {
	return ((n > 0) && ((s < 0) || (s >= n)))
}

// Match `(l.eq v (i S))` or `(l.ne v (i S))` (either arg order) -> `(is-ne v-nm S)` or nil.
// local
func xaAirR19sbMatchCmp(ins any) any {
	if ((ins == nil) || (!(xaAirInstFacts(ins) == nil))) {
		return nil
	} else {
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) && (xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			ne := alEqual(op, "l.ne")
			if (alEq(xaAirVOpTag(a0), alSym("var")) &&
				alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1)))) {
				return []any{ne, xaAirVOpArg1(a0), xaAirVOpArg1(a1)}
			} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
				alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0)))) {
				return []any{ne, xaAirVOpArg1(a1), xaAirVOpArg1(a0)}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Check whether all var args in `ops` are strictly defined in blocks dominating `hbid` (`db != hbid`).
// local
func xaAirR19sbOpsSdomP(ops any, hbid int64, vt any, idom any, nb int64) bool {
	if (ops == nil) {
		return true
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if (!(alEq(tg, alSym("var")))) {
			return xaAirR19sbOpsSdomP(alTail(ops), hbid, vt, idom, nb)
		} else {
			ve := alGet(vt, xaAirVOpArg1(op))
			db := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
			if (numberp(db) && (db >= 0) && (!(db == hbid)) && alTruthy(xaAirR1DomP(db, hbid, idom, nb))) {
				return xaAirR19sbOpsSdomP(alTail(ops), hbid, vt, idom, nb)
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Find param index of `xnm` in `ps` (directly if `i64`, or via `l.val.bits p` if `val`!) -> `(pidx . is-val)` or nil.
// local
func xaAirR19sbFindXp(ps any, xnm string, defM any, j int64) any {
	ins := alGet(defM, xnm)
	vbP := ((!(ins == nil)) &&
		alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
		pairp(xaAirInstArgs(ins)) &&
		alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("var")))
	tgt := func() any { if alTruthy(vbP) { return xaAirVOpArg1(alHead(xaAirInstArgs(ins))) }; return xnm }()
	return xaAirR19sbPidxL(ps, tgt, vbP, j)
}

// local
func xaAirR19sbPidxL(ps any, tgt string, vbP any, j int64) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (alEqual(xaAirVParamName(p), tgt) &&
			alEqual(alStr(xaAirVParamType(p)), func() any { if alTruthy(vbP) { return "val" }; return "i64" }())) {
			return alCons(j, vbP)
		} else {
			return xaAirR19sbPidxL(alTail(ps), tgt, vbP, alWrap((j + 1)))
		}
	}
}

// Extract `i64` var compared against `S` corresponding to edge argument `a-op` (either `a-op` itself if `i64`,
// or `w` if `a-op = (l.fix.word w)` with explicit `(attr tag0 t)` when `vb-p`!).
// local
func xaAirR19sbEdgeVnm(aOp any, vbP any, defM any) any {
	if (!(alEq(xaAirVOpTag(aOp), alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(aOp)
		if (!alTruthy(vbP)) {
			return vn
		} else {
			ins := alGet(defM, vn)
			if ((!(ins == nil)) &&
				alTruthy(xaAirOptR16FixwordTag0P(ins)) &&
				pairp(xaAirInstArgs(ins)) &&
				alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("var"))) {
				return xaAirVOpArg1(alHead(xaAirInstArgs(ins)))
			} else {
				return nil
			}
		}
	}
}

// Inspect predecessor `pb` of `hnm` (multi-param header, checked arg at `pidx`):
// return `('guard pb s e-ref h-ref)` or `('maybe pb a-op vnm)` or nil.
// local
func xaAirR19sbChkPred(pb int64, blks []any, hnm string, pidx int64, vbP any, n int64, defM any) any {
	blk := alVecRef(blks, pb)
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (alEqual(top, "br") &&
		(xaListLen(tas) == 3) &&
		(xaAirTermAttrs(tm) == nil) &&
		alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) {
		r1 := nth(1, tas)
		r2 := nth(2, tas)
		t1 := func() any { if alEq(xaAirVOpTag(r1), alSym("blk-ref")) { return alStr(xaAirVOpArg1(r1)) }; return "" }()
		t2 := func() any { if alEq(xaAirVOpTag(r2), alSym("blk-ref")) { return alStr(xaAirVOpArg1(r2)) }; return "" }()
		in1 := alEqual(t1, hnm)
		in2 := alEqual(t2, hnm)
		if ((alTruthy(in1) && alTruthy(in2)) || ((!alTruthy(in1)) && (!alTruthy(in2)))) {
			return nil
		} else {
			href := func() any { if alTruthy(in1) { return r1 }; return r2 }()
			eref := func() any { if alTruthy(in1) { return r2 }; return r1 }()
			has := xaAirVOpArg2(href)
			a0 := func() any { if (pidx < xaListLen(has)) { return nth(pidx, has) }; return nil }()
			vnm := func() any { if (a0 == nil) { return nil }; return xaAirR19sbEdgeVnm(a0, vbP, defM) }()
			cm := xaAirR19sbMatchCmp(alGet(defM, xaAirVOpArg1(nth(0, tas))))
			if ((!(vnm == nil)) &&
				(!(cm == nil)) &&
				alEqual(nth(1, cm), vnm) &&
				alEq(nth(0, cm), in1) &&
				alTruthy(xaAirR19sbU64GeP(nth(2, cm), n))) {
				return []any{alSym("guard"), pb, nth(2, cm), eref, href}
			} else if (!(a0 == nil)) {
				return []any{alSym("maybe"), pb, a0, vnm}
			} else {
				return nil
			}
		}
	} else if (alEqual(top, "jump") &&
		(xaListLen(tas) == 1) &&
		(xaAirTermAttrs(tm) == nil) &&
		alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(tas))), hnm)) {
		has := xaAirVOpArg2(alHead(tas))
		if (pidx < xaListLen(has)) {
			a0 := nth(pidx, has)
			return []any{alSym("maybe"), pb, a0, xaAirR19sbEdgeVnm(a0, vbP, defM)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// local
func xaAirR19sbAllPreds(ps any, blks []any, hnm string, pidx int64, vbP any, n int64, defM any, sCur any, eCur any, gs any, ms any) any {
	if (ps == nil) {
		if ((gs == nil) || (eCur == nil)) {
			return nil
		} else {
			return []any{sCur, eCur, gs, ms}
		}
	} else {
		r := xaAirR19sbChkPred(alHead(ps), blks, hnm, pidx, vbP, n, defM)
		if (r == nil) {
			return nil
		} else if alEq(alHead(r), alSym("guard")) {
			sv := nth(2, r)
			er := nth(3, r)
			if ((eCur == nil) || ((sv == sCur) && alEqual(er, eCur))) {
				return xaAirR19sbAllPreds(alTail(ps), blks, hnm, pidx, vbP, n, defM, sv, er, alCons(r, gs), ms)
			} else {
				return nil
			}
		} else {
			return xaAirR19sbAllPreds(alTail(ps), blks, hnm, pidx, vbP, n, defM, sCur, eCur, gs, alCons(r, ms))
		}
	}
}

// Verify every non-sentinel-guarded predecessor's argument `a0` / `vnm` provably satisfies `!= s`.
// local
func xaAirR19sbMaybesOkP(ms any, s int64, nnM any, idom any, nb int64) bool {
	if (ms == nil) {
		return true
	} else {
		m := alHead(ms)
		pb := nth(1, m)
		a0 := nth(2, m)
		vnm := nth(3, m)
		tg := xaAirVOpTag(a0)
		if (alEq(tg, alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
			(!(xaAirVOpArg1(a0) == s))) {
			return xaAirR19sbMaybesOkP(alTail(ms), s, nnM, idom, nb)
		} else if (!(vnm == nil)) {
			du := xaAirR17sfDomUb(alGet(nnM, vnm), pb, idom, nb, -1)
			if ((du >= 0) && ((s < 0) || (s > du))) {
				return xaAirR19sbMaybesOkP(alTail(ms), s, nnM, idom, nb)
			} else {
				panic("non-exhaustive")
			}
		} else {
			return nil
		}
	}
}

// local
func xaAirR19sbApplyGuards(gs any, blks []any, edits any) any {
	if (gs == nil) {
		return edits
	} else {
		g := alHead(gs)
		pb := nth(1, g)
		href := nth(4, g)
		blk := alVecRef(blks, pb)
		tm := xaAirBlkTerm(blk)
		return xaAirR19sbApplyGuards(
			alTail(gs),
			blks,
			alPut(edits, pb, xaAirMkBlk(
				pb,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				xaAirMkTerm("jump", []any{href}, xaAirTermSrc(tm), nil),
				xaAirBlkAttrs(blk),
			)),
		)
	}
}

// True when NO sentinel-guarded predecessor `pb` in `gs` loses dominance over exit block `ebid` when edges
// move to `b -> CheckSent -> ebid` (if `pb` already dominates `b`, it still dominates `ebid` through `b`!).
// local
func xaAirR19sbNoGdomP(gs any, b int64, ebid int64, idom any, nb int64) bool {
	if (gs == nil) {
		return true
	} else {
		pb := nth(1, alHead(gs))
		if (alTruthy(xaAirR1DomP(pb, ebid, idom, nb)) && (!(alTruthy(xaAirR1DomP(pb, b, idom, nb))))) {
			return nil
		} else {
			return xaAirR19sbNoGdomP(alTail(gs), b, ebid, idom, nb)
		}
	}
}

// True when `H`'s parameter facts remain sound once sentinel `v == S` enters `H` (forbids facts on `ps[pidx]`
// other than `fix` for `vb-p`, and forbids `(range ...)` facts on any other parameter of `H`).
// local
func xaAirR19sbPsSafeP(ps any, j int64, pidx int64, vbP any) bool {
	if (ps == nil) {
		return true
	} else {
		fs := xaAirVParamFacts(alHead(ps))
		if alTruthy(func() any {
			if (j == pidx) {
				return alOr(
					(fs == nil),
					func() any {
						return alAnd(vbP, func() any { return ((alTail(fs) == nil) && alEqual(alStr(alHead(fs)), "fix")) })
					},
				)
			} else {
				return (!(alTruthy(xaAirVHasFactP(fs, "range"))))
			}
		}()) {
			return xaAirR19sbPsSafeP(alTail(ps), alWrap((j + 1)), pidx, vbP)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Try sentinel-fused BCE on non-entry multi-pred block `b > 0` (`block 0` receives external caller args!).
// local
func xaAirR19sbTryHdr(b int64, blks []any, nb int64, predsM any, vt any, bi any, defM any, nnM any, idom any, it any, seq int64) any {
	blk := alVecRef(blks, b)
	at := xaAirBlkAttrs(blk)
	ps := xaAirBlkParams(blk)
	iv := xaAirBlkInsts(blk)
	k := alLen(iv)
	tm := xaAirBlkTerm(blk)
	hnm := alStr(xaAirBlkName(blk))
	pr := alGet(predsM, b)
	if (!((b > 0) &&
		(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
		(!(alHas(it, hnm))) &&
		pairp(ps) &&
		pairp(pr) &&
		pairp(alTail(pr)) &&
		(k >= 1) &&
		(k <= 8) &&
		alTruthy(xaAirR19sbPurePreP(iv, 0, alWrap((k - 1)))) &&
		(!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "br") &&
		(xaAirTermAttrs(tm) == nil) &&
		(xaListLen(xaAirTermArgs(tm)) == 3))) {
		return nil
	} else {
		ins := alVecRef(iv, alWrap((k - 1)))
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		tas := xaAirTermArgs(tm)
		cOp := nth(0, tas)
		tRef := nth(1, tas)
		fRef := nth(2, tas)
		if (!(alEqual(op, "l.ult") &&
			(xaListLen(as) == 2) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) > 0) &&
			alEq(xaAirVOpTag(cOp), alSym("var")) &&
			alEqual(xaAirVOpArg1(cOp), xaAirVDstName(alHead(ds))) &&
			alEq(xaAirVOpTag(fRef), alSym("blk-ref")))) {
			return nil
		} else {
			xnm := xaAirVOpArg1(nth(0, as))
			xp := xaAirR19sbFindXp(ps, xnm, defM, 0)
			if (xp == nil) {
				return nil
			} else {
				pidx := alHead(xp)
				vbP := alTail(xp)
				n := xaAirVOpArg1(nth(1, as))
				ar := xaAirR19sbAllPreds(pr, blks, hnm, pidx, vbP, n, defM, 0, nil, nil, nil)
				ebid := func() any { if ((!(ar == nil)) && alEq(xaAirVOpTag(nth(1, ar)), alSym("blk-ref"))) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, ar)))) }; return nil }()
				if ((ar == nil) ||
					(ebid == nil) ||
					(!(alTruthy(xaAirR19sbPsSafeP(ps, 0, pidx, vbP)))) ||
					(!(alTruthy(xaAirR19sbNoGdomP(nth(2, ar), b, ebid, idom, nb)))) ||
					(!(alTruthy(xaAirR19sbMaybesOkP(nth(3, ar), nth(0, ar), nnM, idom, nb)))) ||
					(!(alTruthy(xaAirR19sbOpsSdomP(xaAirVOpArg2(nth(1, ar)), b, vt, idom, nb))))) {
					return nil
				} else {
					sv := nth(0, ar)
					eref := nth(1, ar)
					gs := nth(2, ar)
					csBnm := alCat("_r19sb_chk_", alStr(seq))
					csVnm := alCat("_r19sb_eq_", alStr(seq))
					if (alHas(vt, csVnm) || alHas(bi, csBnm)) {
						return nil
					} else {
						csBlk := xaAirMkBlk(
							-1,
							csBnm,
							nil,
							[]any{
								xaAirMkInst(
									[]any{[]any{csVnm, "b1"}},
									"l.eq",
									[]any{[]any{alSym("var"), xnm}, []any{alSym("imm-i"), sv}},
									nil,
									xaAirInstSrc(ins),
									nil,
								),
							},
							xaAirMkTerm("br", []any{[]any{alSym("var"), csVnm}, eref, fRef}, xaAirTermSrc(tm), nil),
							[]any{"cold"},
						)
						nhBlk := xaAirMkBlk(
							b,
							hnm,
							ps,
							iv,
							xaAirMkTerm("br", []any{cOp, tRef, []any{alSym("blk-ref"), csBnm, nil}}, xaAirTermSrc(tm), nil),
							at,
						)
						ed0 := xaAirR19sbApplyGuards(gs, blks, alPut(map[any]any{}, b, nhBlk))
						return alCons(ed0, csBlk)
					}
				}
			}
		}
	}
}

// local
func xaAirR19sbPurePreP(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			(alEqual(op, "l.add") ||
				alEqual(op, "l.sub") ||
				alEqual(op, "l.shl") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.shr") ||
				alEqual(op, "l.and") ||
				alEqual(op, "l.or") ||
				alEqual(op, "l.xor") ||
				alEqual(op, "l.val.bits") ||
				alEqual(op, "l.fix.word") ||
				alEqual(op, "h.const"))) {
			return xaAirR19sbPurePreP(iv, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Sound return-fact coverage for leaf-loop inlining: if `cfn` is proven header-safe / non-resizing (`allow-fbip-p = t`)
// and a `ret` returns param 0 (`p0nm`), its inlined result IS caller's `arg0` with unmodified `(kind K)` & `(len-is N)`!
// local
func xaAirR19llLkFacts(fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		return xaAirR19llLkFacts(
			alTail(fs),
			func() any { if (pairp(f) && (alEqual(alStr(alHead(f)), "kind") || alEqual(alStr(alHead(f)), "len-is"))) { return alCons(f, acc) }; return acc }(),
		)
	}
}

// local
func xaAirR19llRetsLoop(cblks []any, b int64, nb int64, cvaltbl any, p0nm string, a0Lk any, needFacts any) bool {
	if (b >= nb) {
		return true
	} else {
		tm := xaAirBlkTerm(alVecRef(cblks, b))
		if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret")) {
			rv := alHead(xaAirTermArgs(tm))
			hf0 := xaAirOptLlArgFacts(rv, cvaltbl, cblks)
			hf := func() any { if (pairp(a0Lk) && alEq(xaAirVOpTag(rv), alSym("var")) && alEqual(xaAirVOpArg1(rv), p0nm)) { return xaAppendFast(a0Lk, hf0) }; return hf0 }()
			if alTruthy(xaAirOptLlFactsCoverP(needFacts, hf)) {
				return xaAirR19llRetsLoop(cblks, alWrap((b + 1)), nb, cvaltbl, p0nm, a0Lk, needFacts)
			} else {
				panic("non-exhaustive")
			}
		} else {
			return xaAirR19llRetsLoop(cblks, alWrap((b + 1)), nb, cvaltbl, p0nm, a0Lk, needFacts)
		}
	}
}

// True when every incoming edge to callee block 0 passes param 0 (`p0nm`) unchanged.
// local
func xaAirR19llP0EdgesSelfP(eds any, p0nm string) bool {
	if (eds == nil) {
		return true
	} else {
		op := alTail(alHead(eds))
		if (alEq(xaAirVOpTag(op), alSym("var")) && alEqual(xaAirVOpArg1(op), p0nm)) {
			return xaAirR19llP0EdgesSelfP(alTail(eds), p0nm)
		} else {
			panic("non-exhaustive")
		}
	}
}

func xaAirR19llRetsCoverP(cfn any, cblks []any, cargs any, callerVt any, callerBlks any, needFacts any) bool {
	if (needFacts == nil) {
		return true
	} else {
		cnb := alLen(cblks)
		cps := xaAirFnParams(cfn)
		p0nm := func() any { if pairp(cps) { return xaAirVParamName(alHead(cps)) }; return "" }()
		a0Lk := func() any {
			if (pairp(cargs) &&
				(alLen(p0nm) > 0) &&
				alTruthy(xaAirR19llP0EdgesSelfP(
					xaAirUivInEdges(cblks, 0, cnb, alStr(xaAirBlkName(alVecRef(cblks, 0))), 0, nil),
					p0nm,
				)) &&
				alTruthy(xaAirR18lpHdrSafePEx(cfn, cblks, cnb, map[any]any{}, true))) {
				return xaAirR19llLkFacts(xaAirOptLlArgFacts(alHead(cargs), callerVt, callerBlks), nil)
			} else {
				return nil
			}
		}()
		return xaAirR19llRetsLoop(cblks, 0, cnb, xaAirFnValtbl(cfn), p0nm, a0Lk, needFacts)
	}
}

// True when no block reachable from `tbid` (without passing through `bid`) references any param name in `bp-m`.
// local
func xaAirR19sbTbidNoBpsP(tbid int64, bid int64, blks []any, bi any, bpM any) bool {
	return xaAirR19sbBfsNobp([]any{tbid}, bid, blks, bi, bpM, map[any]any{})
}

// local
func xaAirR19sbBfsNobp(wl any, bid int64, blks []any, bi any, bpM any, seen any) bool {
	if (wl == nil) {
		return true
	} else {
		cur := alHead(wl)
		if ((cur == bid) || alHas(seen, cur)) {
			return xaAirR19sbBfsNobp(alTail(wl), bid, blks, bi, bpM, seen)
		} else {
			blk := alVecRef(blks, cur)
			iv := xaAirBlkInsts(blk)
			tm := xaAirBlkTerm(blk)
			if (alTruthy(xaAirR19veIvNoForbP(iv, 0, alLen(iv), bpM)) &&
				((tm == nil) || alTruthy(xaAirR19veOpsNoForbP(xaAirTermArgs(tm), bpM)))) {
				return xaAirR19sbBfsNobp(
					func() any { if (tm == nil) { return alTail(wl) }; return xaAirR3dbTargs(xaAirTermArgs(tm), bi, alTail(wl)) }(),
					bid,
					blks,
					bi,
					bpM,
					alPut(seen, cur, true),
				)
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Build `bps[i] -> bargs[i]` substitution map when lengths match, else nil.
// local
func xaAirR19sbBpSm(bps any, bargs any, sm any) any {
	if ((bps == nil) && (bargs == nil)) {
		return sm
	} else if ((bps == nil) || (bargs == nil)) {
		return nil
	} else {
		return xaAirR19sbBpSm(
			alTail(bps),
			alTail(bargs),
			alPut(sm, xaAirVParamName(alHead(bps)), alHead(bargs)),
		)
	}
}

// Header-first sentinel-fused BCE: `H` checks `(l.eq x (i S)) -> br c E (B bargs...)` (or `l.ne -> B E`),
// and `B` (0 or more params, pure ALU prefix + last inst `(l.ult x (i N))`) checks `(l.ult x (i N)) -> br u Body Slow`
// with `N > 0 && (S < 0 || S >= N)`.
// - If `B` has 0 params and 1 pred (`H`): moves `B`'s prefix + `l.ult` into `H`, moves `l.eq` into cold `B`.
// - Otherwise (`bk == 1`, `B` does NOT dominate `Body` when `B` has params so `Body` cannot directly reference
//   `B`'s params!): clones `l.ult` into `H` -> `br cu Body[bps->bargs] CheckSent`, where cold `CheckSent` does
//   `(l.eq x (i S)) -> br c E (B bargs...)` (preserving `B` & `Slow` dominance 100%!).
// local
func xaAirR19sbTryHfirst(b int64, blks []any, nb int64, predsM any, vt any, bi any, ucM any, idom any, it any, seq int64) any {
	blk := alVecRef(blks, b)
	at := xaAirBlkAttrs(blk)
	iv := xaAirBlkInsts(blk)
	k := alLen(iv)
	tm := xaAirBlkTerm(blk)
	hnm := alStr(xaAirBlkName(blk))
	if (!(alTruthy(xaAirVHasAttrP(at, "loop-header")) &&
		(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
		(!(alHas(it, hnm))) &&
		(k >= 1) &&
		(!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "br") &&
		(xaAirTermAttrs(tm) == nil) &&
		(xaListLen(xaAirTermArgs(tm)) == 3))) {
		return nil
	} else {
		ci := alVecRef(iv, alWrap((k - 1)))
		cds := xaAirInstDsts(ci)
		cm := xaAirR19sbMatchCmp(ci)
		tas := xaAirTermArgs(tm)
		cdnm := func() any { if (pairp(cds) && (alTail(cds) == nil)) { return xaAirVDstName(alHead(cds)) }; return "" }()
		if (!((!(cm == nil)) &&
			(alLen(cdnm) > 0) &&
			alEqual(alGet(ucM, cdnm), 1) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), cdnm))) {
			return nil
		} else {
			isNe := nth(0, cm)
			xnm := nth(1, cm)
			sv := nth(2, cm)
			eref := func() any { if alTruthy(isNe) { return nth(2, tas) }; return nth(1, tas) }()
			bref := func() any { if alTruthy(isNe) { return nth(1, tas) }; return nth(2, tas) }()
			bnm := func() any { if alEq(xaAirVOpTag(bref), alSym("blk-ref")) { return alStr(xaAirVOpArg1(bref)) }; return "" }()
			bargs := func() any { if alEq(xaAirVOpTag(bref), alSym("blk-ref")) { return xaAirVOpArg2(bref) }; return nil }()
			bid := func() any { if (alLen(bnm) > 0) { return alGet(bi, bnm) }; return nil }()
			if ((bid == nil) ||
				(bid == b) ||
				alHas(it, bnm) ||
				(alEq(xaAirVOpTag(eref), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(eref)), bnm))) {
				return nil
			} else {
				bblk := alVecRef(blks, bid)
				bat := xaAirBlkAttrs(bblk)
				bps := xaAirBlkParams(bblk)
				biv := xaAirBlkInsts(bblk)
				bk := alLen(biv)
				btm := xaAirBlkTerm(bblk)
				onePred := ((bps == nil) &&
					(xaListLen(alGet(predsM, bid)) == 1) &&
					(!(alTruthy(xaAirVHasAttrP(bat, "loop-header")))))
				bpSm := func() any { if (bps == nil) { return map[any]any{} }; return xaAirR19sbBpSm(bps, bargs, map[any]any{}) }()
				if (!((!(bpSm == nil)) &&
					(!(alTruthy(xaAirVHasAttrP(bat, "handler")))) &&
					(bk >= 1) &&
					(bk <= 8) &&
					(alTruthy(onePred) || (bk == 1)) &&
					alTruthy(xaAirR19sbPurePreP(biv, 0, alWrap((bk - 1)))) &&
					(!(btm == nil)) &&
					alEqual(alStr(xaAirTermOp(btm)), "br") &&
					(xaAirTermAttrs(btm) == nil) &&
					(xaListLen(xaAirTermArgs(btm)) == 3))) {
					return nil
				} else {
					ui := alVecRef(biv, alWrap((bk - 1)))
					uas := xaAirInstArgs(ui)
					uds := xaAirInstDsts(ui)
					btas := xaAirTermArgs(btm)
					tref0 := nth(1, btas)
					tbid := func() any { if alEq(xaAirVOpTag(tref0), alSym("blk-ref")) { return alGet(bi, alStr(xaAirVOpArg1(tref0))) }; return nil }()
					udnm := func() any { if (pairp(uds) && (alTail(uds) == nil)) { return xaAirVDstName(alHead(uds)) }; return "" }()
					if (!(alEqual(alStr(xaAirInstOp(ui)), "l.ult") &&
						(xaListLen(uas) == 2) &&
						(alLen(udnm) > 0) &&
						alEqual(alGet(ucM, udnm), 1) &&
						alEq(xaAirVOpTag(nth(0, uas)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, uas)), xnm) &&
						alEq(xaAirVOpTag(nth(1, uas)), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, uas)))) &&
						alTruthy(xaAirR19sbU64GeP(sv, xaAirVOpArg1(nth(1, uas)))) &&
						alEq(xaAirVOpTag(nth(0, btas)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, btas)), udnm) &&
						(!(tbid == nil)) &&
						(!(tbid == bid)) &&
						((bps == nil) ||
							((!(alHas(xaAirR18alPnames(bps, map[any]any{}), xnm))) &&
								((!(alTruthy(xaAirR1DomP(bid, tbid, idom, nb)))) ||
									alTruthy(xaAirR19sbTbidNoBpsP(tbid, bid, blks, bi, xaAirR18alPnames(bps, map[any]any{})))))))) {
						return nil
					} else if alTruthy(onePred) {
						hivPre := xaAirOptLlVecSlice(iv, 0, alWrap((k - 1)), nil)
						nhIv := xaAirOptLicmVecAppend(hivPre, 0, alLen(hivPre), xaAirVecToList(biv, 0, bk, nil), nil)
						nhBlk := xaAirMkBlk(
							b,
							hnm,
							xaAirBlkParams(blk),
							nhIv,
							xaAirMkTerm(
								"br",
								[]any{nth(0, btas), tref0, []any{alSym("blk-ref"), bnm, nil}},
								xaAirTermSrc(tm),
								nil,
							),
							at,
						)
						nbAt := func() any { if alTruthy(xaAirVHasAttrP(bat, "cold")) { return bat }; return alCons("cold", bat) }()
						nbBlk := xaAirMkBlk(
							bid,
							bnm,
							nil,
							[]any{ci},
							xaAirMkTerm(
								"br",
								[]any{
									nth(0, tas),
									func() any { if alTruthy(isNe) { return nth(2, btas) }; return eref }(),
									func() any { if alTruthy(isNe) { return eref }; return nth(2, btas) }(),
								},
								xaAirTermSrc(btm),
								nil,
							),
							nbAt,
						)
						return alCons(alPut(alPut(map[any]any{}, b, nhBlk), bid, nbBlk), nil)
					} else {
						csBnm := alCat("_r19sb_hf_", alStr(seq))
						cuVnm := alCat("_r19sb_hu_", alStr(seq))
						tref1 := func() any { if (bps == nil) { return tref0 }; return []any{alSym("blk-ref"), xaAirVOpArg1(tref0), xaAirOptSubstOps(xaAirVOpArg2(tref0), bpSm, nil)} }()
						fTgt := func() any { if (bps == nil) { return nth(2, btas) }; return bref }()
						if (alHas(vt, cuVnm) || alHas(bi, csBnm)) {
							return nil
						} else {
							nui := xaAirMkInst([]any{[]any{cuVnm, "b1"}}, "l.ult", uas, nil, xaAirInstSrc(ui), nil)
							hivPre := xaAirOptLlVecSlice(iv, 0, alWrap((k - 1)), nil)
							nhIv := xaAirOptLicmVecAppend(hivPre, 0, alLen(hivPre), []any{nui}, nil)
							nhBlk := xaAirMkBlk(
								b,
								hnm,
								xaAirBlkParams(blk),
								nhIv,
								xaAirMkTerm(
									"br",
									[]any{[]any{alSym("var"), cuVnm}, tref1, []any{alSym("blk-ref"), csBnm, nil}},
									xaAirTermSrc(tm),
									nil,
								),
								at,
							)
							csBlk := xaAirMkBlk(
								-1,
								csBnm,
								nil,
								[]any{ci},
								xaAirMkTerm(
									"br",
									[]any{
										nth(0, tas),
										func() any { if alTruthy(isNe) { return fTgt }; return eref }(),
										func() any { if alTruthy(isNe) { return eref }; return fTgt }(),
									},
									xaAirTermSrc(btm),
									nil,
								),
								[]any{"cold"},
							)
							return alCons(alPut(map[any]any{}, b, nhBlk), csBlk)
						}
					}
				}
			}
		}
	}
}

// local
func xaAirVecToList(v []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirVecToList(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// local
func xaAirR19sbScan(blks []any, b int64, nb int64, predsM any, vt any, bi any, ucM any, defM any, nnM any, idom any, it any, seq int64) any {
	if (b >= nb) {
		return nil
	} else {
		h0 := xaAirR19sbTryHfirst(b, blks, nb, predsM, vt, bi, ucM, idom, it, seq)
		hit := func() any { if (!(h0 == nil)) { return h0 }; return xaAirR19sbTryHdr(b, blks, nb, predsM, vt, bi, defM, nnM, idom, it, seq) }()
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirR19sbScan(
				blks,
				alWrap((b + 1)),
				nb,
				predsM,
				vt,
				bi,
				ucM,
				defM,
				nnM,
				idom,
				it,
				alWrap((seq + 1)),
			)
		}
	}
}

// local
func xaAirR19sbRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		vt := xaAirFnValtbl(fn)
		bi := xaAirFnBlkidx(fn)
		pri := xaAirOptBlksPri(blks, bi)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if (!(xaListLen(rpo) == nb)) {
			return fn
		} else {
			defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
			ucM := xaAirOptCountUsesBlks(blks, 0, nb, map[any]any{})
			nn0 := xaAirR17sfScanNn(
				blks,
				0,
				nb,
				bi,
				predsM,
				defM,
				xaAirR17sfParamNn(xaAirFnParams(fn), map[any]any{}),
			)
			nnM := xaAirR17sfScanNnJoins(blks, 0, nb, bi, predsM, defM, idom, nn0)
			it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
			hit := xaAirR19sbScan(blks, 0, nb, predsM, vt, bi, ucM, defM, nnM, idom, it, 0)
			if (hit == nil) {
				return fn
			} else {
				bv1 := xaAirR2ApplyEdits(blks, 0, nb, alHead(hit), nil)
				bv2 := func() any { if (alTail(hit) == nil) { return bv1 }; return xaAirOptLicmVecAppend(bv1, 0, alLen(bv1), []any{alTail(hit)}, nil) }()
				nf := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, bv2))
				if alTruthy(xaAirOptLoopFnOkP(nf)) {
					return xaAirR19sbRounds(nf, alWrap((rem - 1)))
				} else {
					return fn
				}
			}
		}
	}
}

func xaAirOptR19SentinelBceFn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wproof-body"))) {
		return fn
	} else {
		return xaAirR19sbRounds(fn, 4)
	}
}

// local
func xaAirR19veSeedOpP(op string) bool {
	return (alEqual(op, "l.sar") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.cvt.f64.i64") ||
		alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.bitcast") ||
		alEqual(op, "h.const") ||
		alEqual(op, "l.val.bits"))
}

// local
func xaAirR19veInOpP(op string) bool {
	return (alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.bitcast"))
}

// local
func xaAirR19vePostOpP(op string) bool {
	return (alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.select") ||
		alEqual(op, "h.const"))
}

// local
func xaAirR19veIvOkP(iv []any, i int64, n int64, kind any) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		if (pairp(ds) &&
			(alTail(ds) == nil) &&
			alTruthy(func() any {
				if alEq(kind, alSym("seed")) {
					return xaAirR19veSeedOpP(op)
				} else if alEq(kind, alSym("in")) {
					return alAnd(
						xaAirR19veInOpP(op),
						func() any {
							return alEqual(alStr(xaAirVDstType(alHead(ds))), "f64")
						},
					)
				} else {
					return xaAirR19vePostOpP(op)
				}
			}())) {
			return xaAirR19veIvOkP(iv, alWrap((i + 1)), n, kind)
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR19veBlkDefset(blk any, m any) any {
	m1 := xaAirR18alPnames(xaAirBlkParams(blk), m)
	iv := xaAirBlkInsts(blk)
	return xaAirR19veIvDefset(iv, 0, alLen(iv), m1)
}

// local
func xaAirR19veIvDefset(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ds := xaAirInstDsts(alVecRef(iv, i))
		return xaAirR19veIvDefset(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if pairp(ds) { return alPut(m, xaAirVDstName(alHead(ds)), true) }; return m }(),
		)
	}
}

// Match constant-exit block (`lim_exit` or `esc_exit`): returns `(const-inst . arg-op)` or nil.
// local
func xaAirR19veConstExit(blk any, postNm string) any {
	iv := xaAirBlkInsts(blk)
	k := alLen(iv)
	tm := xaAirBlkTerm(blk)
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!((xaAirBlkParams(blk) == nil) &&
		(!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		(xaAirTermAttrs(tm) == nil) &&
		(xaListLen(tas) == 1) &&
		alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(tas))), postNm) &&
		(xaListLen(xaAirVOpArg2(alHead(tas))) == 1))) {
		return nil
	} else {
		rv := alHead(xaAirVOpArg2(alHead(tas)))
		if ((k == 0) && alEq(xaAirVOpTag(rv), alSym("imm-i"))) {
			return alCons(nil, rv)
		} else if ((k == 1) &&
			alEqual(alStr(xaAirInstOp(alVecRef(iv, 0))), "h.const") &&
			alEq(xaAirVOpTag(rv), alSym("var")) &&
			alEqual(xaAirVDstName(alHead(xaAirInstDsts(alVecRef(iv, 0)))), xaAirVOpArg1(rv))) {
			return alCons(alVecRef(iv, 0), rv)
		} else {
			return nil
		}
	}
}

// Find `iv_idx` (the single `i64` param in `h_in`, with all other params `f64`) -> `iv_idx` or `-1`.
// local
func xaAirR19veHinIvIdx(ps any, j int64, ivI int64) int64 {
	if (ps == nil) {
		return ivI
	} else {
		ty := alStr(xaAirVParamType(alHead(ps)))
		if alEqual(ty, "f64") {
			return xaAirR19veHinIvIdx(alTail(ps), alWrap((j + 1)), ivI)
		} else if (alEqual(ty, "i64") && (ivI < 0)) {
			return xaAirR19veHinIvIdx(alTail(ps), alWrap((j + 1)), j)
		} else {
			return -1
		}
	}
}

// Collect post-body DAG block indices starting from `wl` (stopping at `h_out`), verifying acyclicity and purity.
// local
func xaAirR19vePostDag(wl any, blks []any, bi any, hOut int64, forbM any, seen any, ord any) any {
	if (wl == nil) {
		return reverse(ord)
	} else {
		b := alHead(wl)
		if (b == hOut) {
			return xaAirR19vePostDag(alTail(wl), blks, bi, hOut, forbM, seen, ord)
		} else if alHas(forbM, b) {
			return nil
		} else if alHas(seen, b) {
			return xaAirR19vePostDag(alTail(wl), blks, bi, hOut, forbM, seen, ord)
		} else if (xaListLen(ord) >= 16) {
			return nil
		} else {
			blk := alVecRef(blks, b)
			at := xaAirBlkAttrs(blk)
			iv := xaAirBlkInsts(blk)
			tm := xaAirBlkTerm(blk)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			if (alTruthy(xaAirVHasAttrP(at, "loop-header")) ||
				alTruthy(xaAirVHasAttrP(at, "handler")) ||
				(!(alTruthy(xaAirR19veIvOkP(iv, 0, alLen(iv), alSym("post"))))) ||
				(!(alEqual(top, "jump") || alEqual(top, "br"))) ||
				(!(xaAirTermAttrs(tm) == nil))) {
				return nil
			} else {
				nxt := xaAirR3dbTargs(xaAirTermArgs(tm), bi, alTail(wl))
				return xaAirR19vePostDag(nxt, blks, bi, hOut, forbM, alPut(seen, b, true), alCons(b, ord))
			}
		}
	}
}

// Verify post-body DAG has no internal cycles (3-color DFS on small <=16-node DAG) and no extra block params.
// local
func xaAirR19vePostAcycP(pBlks any, blks []any, bi any, hOut int64, postB int64) bool {
	return xaAirR19vePostAcycL(pBlks, blks, bi, hOut, postB, map[any]any{})
}

// local
func xaAirR19vePostAcycL(rem any, blks []any, bi any, hOut int64, postB int64, st any) bool {
	if (rem == nil) {
		return true
	} else {
		b := alHead(rem)
		if ((!(b == postB)) && pairp(xaAirBlkParams(alVecRef(blks, b)))) {
			return nil
		} else {
			s1 := xaAirR19veDfs(b, blks, bi, hOut, st)
			if (s1 == nil) {
				return nil
			} else {
				return xaAirR19vePostAcycL(alTail(rem), blks, bi, hOut, postB, s1)
			}
		}
	}
}

// local
func xaAirR19veDfs(b int64, blks []any, bi any, hOut int64, st any) any {
	if (b == hOut) {
		return st
	} else if alEq(alGet(st, b), alSym("done")) {
		return st
	} else if alEq(alGet(st, b), alSym("gray")) {
		return nil
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		ts := xaAirR3dbTargs(xaAirTermArgs(tm), bi, nil)
		s1 := xaAirR19veDfsList(ts, blks, bi, hOut, alPut(st, b, alSym("gray")))
		if (s1 == nil) {
			return nil
		} else {
			return alPut(s1, b, alSym("done"))
		}
	}
}

// local
func xaAirR19veDfsList(ts any, blks []any, bi any, hOut int64, st any) any {
	if (ts == nil) {
		return st
	} else {
		s1 := xaAirR19veDfs(alHead(ts), blks, bi, hOut, st)
		if (s1 == nil) {
			return nil
		} else {
			return xaAirR19veDfsList(alTail(ts), blks, bi, hOut, s1)
		}
	}
}

// Check whether operand `op` in post-body equals `x_var + step` (or `l.fix.word(x_var + step)` if `x-val-p`).
// Returns `step > 0`, `0` if outer-invariant, or `-1` if unknown.
// local
func xaAirR19veNextXStep(op any, xnm string, xValP any, defM any, invM any) int64 {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return -1
	} else {
		vn := xaAirVOpArg1(op)
		if alHas(invM, vn) {
			return 0
		} else {
			ins0 := alGet(defM, vn)
			ins := func() any {
				if (alTruthy(xValP) &&
					(!(ins0 == nil)) &&
					alEqual(alStr(xaAirInstOp(ins0)), "l.fix.word") &&
					pairp(xaAirInstArgs(ins0)) &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins0))), alSym("var"))) {
					return alGet(defM, xaAirVOpArg1(alHead(xaAirInstArgs(ins0))))
				} else {
					return ins0
				}
			}()
			if ((!(ins == nil)) &&
				alEqual(alStr(xaAirInstOp(ins)), "l.add") &&
				(xaListLen(xaAirInstArgs(ins)) == 2)) {
				a0 := nth(0, xaAirInstArgs(ins))
				a1 := nth(1, xaAirInstArgs(ins))
				if (alEq(xaAirVOpTag(a0), alSym("var")) &&
					alEqual(xaAirVOpArg1(a0), xnm) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
					(xaAirVOpArg1(a1) > 0)) {
					return xaAirVOpArg1(a1)
				} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
					alEqual(xaAirVOpArg1(a1), xnm) &&
					alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
					(xaAirVOpArg1(a0) > 0)) {
					return xaAirVOpArg1(a0)
				} else {
					return -1
				}
			} else {
				return -1
			}
		}
	}
}

// Check all `H_out` jump edges from `p-blks`: return uniform `step > 0` or `-1`.
// local
func xaAirR19vePostStep(pBlks any, blks []any, hnm string, xnm string, xValP any, defM any, invM any, st int64) int64 {
	if (pBlks == nil) {
		return st
	} else {
		blk := alVecRef(blks, alHead(pBlks))
		tm := xaAirBlkTerm(blk)
		top := alStr(xaAirTermOp(tm))
		tas := xaAirTermArgs(tm)
		if (!(alEqual(top, "jump"))) {
			if alTruthy(xaAirR19veBrNoHoutP(tas, hnm)) {
				return xaAirR19vePostStep(alTail(pBlks), blks, hnm, xnm, xValP, defM, invM, st)
			} else {
				return -1
			}
		} else {
			ref := alHead(tas)
			if (!(alEqual(alStr(xaAirVOpArg1(ref)), hnm))) {
				return xaAirR19vePostStep(alTail(pBlks), blks, hnm, xnm, xValP, defM, invM, st)
			} else {
				as := xaAirVOpArg2(ref)
				k := func() any { if pairp(as) { return xaAirR19veNextXStep(alHead(as), xnm, xValP, defM, invM) }; return -1 }()
				if (k < 0) {
					return -1
				} else if (k == 0) {
					return xaAirR19vePostStep(alTail(pBlks), blks, hnm, xnm, xValP, defM, invM, st)
				} else if ((st <= 0) || (st == k)) {
					return xaAirR19vePostStep(alTail(pBlks), blks, hnm, xnm, xValP, defM, invM, k)
				} else {
					return -1
				}
			}
		}
	}
}

// local
func xaAirR19veBrNoHoutP(tas any, hnm string) bool {
	return ((!(alEqual(alStr(xaAirVOpArg1(nth(1, tas))), hnm))) &&
		(!(alEqual(alStr(xaAirVOpArg1(nth(2, tas))), hnm))))
}

// Verify no block in `p-blks` references any variable in `forb-vars` (inner-loop/seed defs).
// local
func xaAirR19veOpsNoForbP(ops any, forbVars any) bool {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			if alHas(forbVars, xaAirVOpArg1(a)) {
				return nil
			} else {
				return xaAirR19veOpsNoForbP(alTail(ops), forbVars)
			}
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR19veOpsNoForbP(xaAppendFast(xaAirVOpArg2(a), alTail(ops)), forbVars)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR19veOpsNoForbP(alCons(nth(2, a), alTail(ops)), forbVars)
		} else {
			return xaAirR19veOpsNoForbP(alTail(ops), forbVars)
		}
	}
}

// local
func xaAirR19vePostVarsOkP(pBlks any, blks []any, forbVars any) bool {
	if (pBlks == nil) {
		return true
	} else {
		blk := alVecRef(blks, alHead(pBlks))
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirR19veIvNoForbP(iv, 0, alLen(iv), forbVars)) &&
			alTruthy(xaAirR19veOpsNoForbP(xaAirTermArgs(tm), forbVars))) {
			return xaAirR19vePostVarsOkP(alTail(pBlks), blks, forbVars)
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR19veIvNoForbP(iv []any, i int64, n int64, forbVars any) bool {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirR19veOpsNoForbP(xaAirInstArgs(alVecRef(iv, i)), forbVars)) {
		return xaAirR19veIvNoForbP(iv, alWrap((i + 1)), n, forbVars)
	} else {
		panic("non-exhaustive")
	}
}

// Verify `seed-b` insts depend only on `inv-m` + `xnm` + `seed-b`-local defs; collect x-tainted set.
// local
func xaAirR19veSeedTaint(iv []any, i int64, n int64, xnm string, invM any, locM any, tntM any) any {
	if (i >= n) {
		return tntM
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		if (!(alTruthy(xaAirR19veOpsInP(as, invM, locM, xnm)))) {
			return nil
		} else {
			tnt := xaAirR19veOpsTntP(as, xnm, tntM)
			return xaAirR19veSeedTaint(
				iv,
				alWrap((i + 1)),
				n,
				xnm,
				invM,
				alPut(locM, dnm, true),
				func() any { if alTruthy(tnt) { return alPut(tntM, dnm, true) }; return tntM }(),
			)
		}
	}
}

// local
func xaAirR19veOpsInP(ops any, invM any, locM any, xnm string) bool {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		if ((!(alEq(xaAirVOpTag(a), alSym("var")))) ||
			alTruthy(func() any {
				vn := xaAirVOpArg1(a)
				return (alEqual(vn, xnm) || alHas(invM, vn) || alHas(locM, vn))
			}())) {
			return xaAirR19veOpsInP(alTail(ops), invM, locM, xnm)
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR19veOpsTntP(ops any, xnm string, tntM any) bool {
	if (ops == nil) {
		return nil
	} else {
		a := alHead(ops)
		if (alEq(xaAirVOpTag(a), alSym("var")) &&
			alTruthy(func() any {
				vn := xaAirVOpArg1(a)
				return (alEqual(vn, xnm) || alHas(tntM, vn))
			}())) {
			return true
		} else {
			return xaAirR19veOpsTntP(alTail(ops), xnm, tntM)
		}
	}
}

// Collect ALL external `f64` vars referenced by `in-body` & `h-in` init args: `(seed-var . inv-f64-list)` or nil.
// local
func xaAirR19veInExtOps(ops any, locM any, tntM any, vt any, sdV any, invAcc any) any {
	if (ops == nil) {
		return alCons(sdV, invAcc)
	} else {
		a := alHead(ops)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return xaAirR19veInExtOps(alTail(ops), locM, tntM, vt, sdV, invAcc)
		} else {
			vn := xaAirVOpArg1(a)
			if alHas(locM, vn) {
				return xaAirR19veInExtOps(alTail(ops), locM, tntM, vt, sdV, invAcc)
			} else if (!(alEqual(alStr(xaAirVOpType(a, vt)), "f64"))) {
				return nil
			} else if alHas(tntM, vn) {
				if ((sdV == nil) || alEqual(sdV, vn)) {
					return xaAirR19veInExtOps(alTail(ops), locM, tntM, vt, vn, invAcc)
				} else {
					return nil
				}
			} else {
				return xaAirR19veInExtOps(
					alTail(ops),
					locM,
					tntM,
					vt,
					sdV,
					func() any { if alTruthy(xaAirR19veMemStrP(vn, invAcc)) { return invAcc }; return alCons(vn, invAcc) }(),
				)
			}
		}
	}
}

// local
func xaAirR19veMemStrP(s string, xs any) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xaAirR19veMemStrP(s, alTail(xs))
	}
}

// local
func xaAirR19veInExtIv(iv []any, i int64, n int64, locM any, tntM any, vt any, sdV any, invAcc any) any {
	if (i >= n) {
		return alCons(sdV, invAcc)
	} else {
		ins := alVecRef(iv, i)
		dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		r := xaAirR19veInExtOps(xaAirInstArgs(ins), locM, tntM, vt, sdV, invAcc)
		if (r == nil) {
			return nil
		} else {
			return xaAirR19veInExtIv(
				iv,
				alWrap((i + 1)),
				n,
				alPut(locM, dnm, true),
				tntM,
				vt,
				alHead(r),
				alTail(r),
			)
		}
	}
}

// Rename & clone `seed-b` x-tainted insts for lane `j`.
// local
func xaAirR19veCloneSeed(iv []any, i int64, n int64, sfx string, tntM any, sm any, acc any) any {
	if (i >= n) {
		return alCons(reverse(acc), sm)
	} else {
		ins := alVecRef(iv, i)
		d0 := alHead(xaAirInstDsts(ins))
		dnm := xaAirVDstName(d0)
		if (!(alHas(tntM, dnm))) {
			return xaAirR19veCloneSeed(iv, alWrap((i + 1)), n, sfx, tntM, sm, acc)
		} else {
			nnm := alCat("_r19s", sfx, "_", dnm)
			nas := xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil)
			ni := xaAirMkInst(
				[]any{[]any{nnm, xaAirVDstType(d0)}},
				xaAirInstOp(ins),
				nas,
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR19veCloneSeed(
				iv,
				alWrap((i + 1)),
				n,
				sfx,
				tntM,
				alPut(sm, dnm, []any{alSym("var"), nnm}),
				alCons(ni, acc),
			)
		}
	}
}

// Collect pure constant/bitcast `f64` insts from `seed-b` and optional `in-pre` into `v_pre`.
// local
func xaAirR19veCollectConsts(iv []any, i int64, n int64, tntM any, needM any, sm any, acc any) any {
	if (i >= n) {
		return alCons(acc, sm)
	} else {
		ins := alVecRef(iv, i)
		d0 := alHead(xaAirInstDsts(ins))
		dnm := xaAirVDstName(d0)
		if (alHas(tntM, dnm) || (!(alHas(needM, dnm)))) {
			return xaAirR19veCollectConsts(iv, alWrap((i + 1)), n, tntM, needM, sm, acc)
		} else {
			nnm := alCat("_r19c_", dnm)
			ni := xaAirMkInst(
				[]any{[]any{nnm, xaAirVDstType(d0)}},
				xaAirInstOp(ins),
				xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil),
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR19veCollectConsts(
				iv,
				alWrap((i + 1)),
				n,
				tntM,
				needM,
				alPut(sm, dnm, []any{alSym("var"), nnm}),
				alCons(ni, acc),
			)
		}
	}
}

// Reverse-pass complete transitive backward dependency closure over straight-line block `iv[k..0]`:
// any untainted inst whose dst is in `m` pulls ALL its var operands into `m`, preserving exact SSA dominance!
// local
func xaAirR19veNeedClosure(iv []any, k int64, tntM any, m any) any {
	if (k < 0) {
		return m
	} else {
		ins := alVecRef(iv, k)
		dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		return xaAirR19veNeedClosure(
			iv,
			alWrap((k - 1)),
			tntM,
			func() any { if (alHas(tntM, dnm) || alHas(m, dnm)) { return xaAirR19veOpsVarset(xaAirInstArgs(ins), m) }; return m }(),
		)
	}
}

// local
func xaAirR19veOpsVarset(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		a := alHead(ops)
		return xaAirR19veOpsVarset(
			alTail(ops),
			func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return alPut(m, xaAirVOpArg1(a), true) }; return m }(),
		)
	}
}

// Emit `(v.broadcast (type (vec f64 4)) v)` for every var in `inv-f64s` -> `(insts-rev . vmap)`.
// local
func xaAirR19veBcastInvs(invs any, csm any, vmap any, acc any) any {
	if (invs == nil) {
		return alCons(acc, vmap)
	} else {
		vn := alHead(invs)
		srcOp := func() any {
			m := alGet(csm, vn)
			if (m == nil) {
				return []any{alSym("var"), vn}
			} else {
				return m
			}
		}()
		bnm := alCat("_r19b_", vn)
		v4 := []any{alSym("vec"), "f64", 4}
		bi := xaAirMkInst(
			[]any{[]any{bnm, v4}},
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), v4}, srcOp},
			nil,
			nil,
			nil,
		)
		return xaAirR19veBcastInvs(
			alTail(invs),
			csm,
			alPut(vmap, vn, []any{alSym("var"), bnm}),
			alCons(bi, acc),
		)
	}
}

// Vectorize `in-body` insts `0..n-2` (`l.fadd->v.add`, `l.fsub->v.sub`, `l.fmul->v.mul`, `l.bitcast->v.broadcast`).
// local
func xaAirR19veVecBody(iv []any, i int64, n int64, vmap any, acc any) any {
	if (i >= n) {
		return alCons(reverse(acc), vmap)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		v4 := []any{alSym("vec"), "f64", 4}
		vnm := alCat("_r19v_", dnm)
		if alEqual(op, "l.bitcast") {
			snm := alCat("_r19vs_", dnm)
			i0 := xaAirMkInst(
				[]any{[]any{snm, "f64"}},
				"l.bitcast",
				xaAirInstArgs(ins),
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			i1 := xaAirMkInst(
				[]any{[]any{vnm, v4}},
				"v.broadcast",
				[]any{[]any{alSym("imm-type"), v4}, []any{alSym("var"), snm}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirR19veVecBody(
				iv,
				alWrap((i + 1)),
				n,
				alPut(vmap, dnm, []any{alSym("var"), vnm}),
				alCons(i1, alCons(i0, acc)),
			)
		} else {
			vop := func() any {
				if alEqual(op, "l.fadd") {
					return "v.add"
				} else if alEqual(op, "l.fsub") {
					return "v.sub"
				} else {
					return "v.mul"
				}
			}()
			nas := xaAirOptSubstOps(xaAirInstArgs(ins), vmap, nil)
			vi := xaAirMkInst([]any{[]any{vnm, v4}}, vop, nas, nil, xaAirInstSrc(ins), nil)
			return xaAirR19veVecBody(
				iv,
				alWrap((i + 1)),
				n,
				alPut(vmap, dnm, []any{alSym("var"), vnm}),
				alCons(vi, acc),
			)
		}
	}
}

// local
func xaAirR19veHinVparams(ps any, inArgs any, j int64, ivI int64, vmap any, pAcc any, aAcc any) any {
	if (ps == nil) {
		return []any{reverse(pAcc), vmap, reverse(aAcc)}
	} else if (j == ivI) {
		return xaAirR19veHinVparams(alTail(ps), alTail(inArgs), alWrap((j + 1)), ivI, vmap, pAcc, aAcc)
	} else {
		pnm := xaAirVParamName(alHead(ps))
		vnm := alCat("_r19vp_", pnm)
		ia := alHead(inArgs)
		iva := alGet(vmap, xaAirVOpArg1(ia))
		return xaAirR19veHinVparams(
			alTail(ps),
			alTail(inArgs),
			alWrap((j + 1)),
			ivI,
			alPut(vmap, pnm, []any{alSym("var"), vnm}),
			alCons([]any{vnm, []any{alSym("vec"), "f64", 4}}, pAcc),
			alCons(iva, aAcc),
		)
	}
}

// local
func xaAirR19veLatchVargs(origArgs any, j int64, ivI int64, vmap any, acc any) any {
	if (origArgs == nil) {
		return reverse(acc)
	} else if (j == ivI) {
		return xaAirR19veLatchVargs(alTail(origArgs), alWrap((j + 1)), ivI, vmap, acc)
	} else {
		return xaAirR19veLatchVargs(
			alTail(origArgs),
			alWrap((j + 1)),
			ivI,
			vmap,
			alCons(alHead(xaAirOptSubstOps([]any{alHead(origArgs)}, vmap, nil)), acc),
		)
	}
}

// local
func xaAirR19veClonePPs(ps any, sfx string, sm any, acc any) any {
	if (ps == nil) {
		return alCons(reverse(acc), sm)
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		nnm := alCat(sfx, nm)
		ty := xaAirVParamType(p)
		fs := xaAirVParamFacts(p)
		np := func() any { if (fs == nil) { return []any{nnm, ty} }; return []any{nnm, ty, fs} }()
		return xaAirR19veClonePPs(alTail(ps), sfx, alPut(sm, nm, []any{alSym("var"), nnm}), alCons(np, acc))
	}
}

// local
func xaAirR19veClonePMaps(pBlks any, blks []any, sfx string, vren any, bren any) any {
	if (pBlks == nil) {
		return alCons(vren, bren)
	} else {
		blk := alVecRef(blks, alHead(pBlks))
		bnm := alStr(xaAirBlkName(blk))
		iv := xaAirBlkInsts(blk)
		v1 := xaAirR19veClonePIvM(iv, 0, alLen(iv), sfx, vren)
		return xaAirR19veClonePMaps(alTail(pBlks), blks, sfx, v1, alPut(bren, bnm, alCat(sfx, bnm)))
	}
}

// local
func xaAirR19veClonePIvM(iv []any, i int64, n int64, sfx string, vren any) any {
	if (i >= n) {
		return vren
	} else {
		dnm := xaAirVDstName(alHead(xaAirInstDsts(alVecRef(iv, i))))
		return xaAirR19veClonePIvM(
			iv,
			alWrap((i + 1)),
			n,
			sfx,
			alPut(vren, dnm, []any{alSym("var"), alCat(sfx, dnm)}),
		)
	}
}

// local
func xaAirR19veClonePBlk(pb int64, postB int64, blks []any, hnm string, xnm string, xValP any, defM any, invM any, j int64, pEntryPs any, vren any, bren any, nextTgt string, vtosNm string) any {
	blk := alVecRef(blks, pb)
	bnm := alStr(xaAirBlkName(blk))
	iv := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	top := alStr(xaAirTermOp(tm))
	tas := xaAirTermArgs(tm)
	niv := xaAirOptBwRenInsts(iv, 0, vren, bren, nil)
	ntm := func() any {
		if (alEqual(top, "jump") && alEqual(alStr(xaAirVOpArg1(alHead(tas))), hnm)) {
			oas := xaAirVOpArg2(alHead(tas))
			isStep := (xaAirR19veNextXStep(alHead(oas), xnm, xValP, defM, invM) > 0)
			ras := xaAirOptSubstOps(oas, vren, nil)
			if alTruthy(isStep) {
				return xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), nextTgt, func() any { if (j < 3) { return alTail(ras) }; return ras }()}},
					xaAirTermSrc(tm),
					nil,
				)
			} else {
				return xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), vtosNm, ras}}, xaAirTermSrc(tm), nil)
			}
		} else {
			return xaAirOptBwRenTerm(tm, vren, bren, "", nil)
		}
	}()
	return xaAirMkBlk(
		-1,
		alGet(bren, bnm),
		func() any { if (pb == postB) { return pEntryPs }; return nil }(),
		niv,
		ntm,
		nil,
	)
}

// local
func xaAirR19veClonePLane(pBlks any, postB int64, blks []any, hnm string, xnm string, xValP any, defM any, invM any, j int64, pEntryPs any, vren any, bren any, nextTgt string, vtosNm string, acc any) any {
	if (pBlks == nil) {
		return reverse(acc)
	} else {
		return xaAirR19veClonePLane(
			alTail(pBlks),
			postB,
			blks,
			hnm,
			xnm,
			xValP,
			defM,
			invM,
			j,
			pEntryPs,
			vren,
			bren,
			nextTgt,
			vtosNm,
			alCons(xaAirR19veClonePBlk(
				alHead(pBlks),
				postB,
				blks,
				hnm,
				xnm,
				xValP,
				defM,
				invM,
				j,
				pEntryPs,
				vren,
				bren,
				nextTgt,
				vtosNm,
			), acc),
		)
	}
}

// local
func xaAirR19veEmitLaneRes(j int64, mfin string, rTy string, cEsc any, cLim any, acc any) any {
	sn := alCat("_r19m_s", alStr(j))
	an := alCat("_r19m_a", alStr(j))
	cn := alCat("_r19m_c", alStr(j))
	rn := alCat("_r19m_r", alStr(j))
	i0 := func() any {
		if (j == 0) {
			return nil
		} else {
			return xaAirMkInst(
				[]any{[]any{sn, "i64"}},
				"l.shr",
				[]any{[]any{alSym("var"), mfin}, []any{alSym("imm-i"), j}},
				nil,
				nil,
				nil,
			)
		}
	}()
	a0 := func() any { if (j == 0) { return []any{alSym("var"), mfin} }; return []any{alSym("var"), sn} }()
	i1 := xaAirMkInst(
		[]any{[]any{an, "i64"}},
		"l.and",
		[]any{a0, []any{alSym("imm-i"), 1}},
		nil,
		nil,
		nil,
	)
	i2 := xaAirMkInst(
		[]any{[]any{cn, "b1"}},
		"l.ne",
		[]any{[]any{alSym("var"), an}, []any{alSym("imm-i"), 0}},
		nil,
		nil,
		nil,
	)
	i3 := xaAirMkInst(
		[]any{[]any{rn, rTy}},
		"l.select",
		[]any{[]any{alSym("var"), cn}, cEsc, cLim},
		nil,
		nil,
		nil,
	)
	a1 := func() any { if (i0 == nil) { return acc }; return alCons(i0, acc) }()
	return alCons(rn, alCons(i3, alCons(i2, alCons(i1, a1))))
}

// local
func xaAirR19veStrset(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaAirR19veStrset(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// local
func xaAirR19veBuildPl(j int64, pBlks any, postB int64, blks []any, hnm string, xnm string, p0Nm string, pRnm string, stPs any, xValP any, defM any, invM any, xjNm string, xjVnm string, rjNm string, nextTgt string, vtosNm string) any {
	sfx := alCat("_r19p", alStr(j), "_")
	pr := xaAirR19veClonePPs(stPs, sfx, map[any]any{}, nil)
	v0 := alPut(alPut(alPut(alTail(pr), xnm, []any{alSym("var"), xjNm}), p0Nm, []any{alSym("var"), xjVnm}), pRnm, []any{alSym("var"), rjNm})
	ms := xaAirR19veClonePMaps(pBlks, blks, sfx, v0, map[any]any{})
	return xaAirR19veClonePLane(
		pBlks,
		postB,
		blks,
		hnm,
		xnm,
		xValP,
		defM,
		invM,
		j,
		alHead(pr),
		alHead(ms),
		alTail(ms),
		nextTgt,
		vtosNm,
		nil,
	)
}

// local
func xaAirR19veEmitPre(blks []any, m any) any {
	preB := nth(0, m)
	hOut := nth(1, m)
	seedB := nth(2, m)
	inPre := nth(3, m)
	limV := nth(13, m)
	step := nth(14, m)
	invF64s := nth(23, m)
	tntM := nth(24, m)
	bPre := alVecRef(blks, preB)
	bHout := alVecRef(blks, hOut)
	bSeed := alVecRef(blks, seedB)
	siv := xaAirBlkInsts(bSeed)
	sn := alLen(siv)
	preRef := alHead(xaAirTermArgs(xaAirBlkTerm(bPre)))
	initArgs := xaAirVOpArg2(preRef)
	ipIv := func() any { if (inPre >= 0) { return xaAirBlkInsts(alVecRef(blks, inPre)) }; return nil }()
	need1 := func() any {
		if (ipIv == nil) {
			return xaAirR19veStrset(invF64s, map[any]any{})
		} else {
			return xaAirR19veNeedClosure(
				ipIv,
				alWrap((alLen(ipIv) - 1)),
				map[any]any{},
				xaAirR19veStrset(invF64s, map[any]any{}),
			)
		}
	}()
	need0 := xaAirR19veNeedClosure(siv, alWrap((sn - 1)), tntM, need1)
	c0 := xaAirR19veCollectConsts(siv, 0, sn, tntM, need0, map[any]any{}, nil)
	c1 := func() any { if (ipIv == nil) { return c0 }; return xaAirR19veCollectConsts(ipIv, 0, alLen(ipIv), map[any]any{}, need0, alTail(c0), alHead(c0)) }()
	bc := xaAirR19veBcastInvs(invF64s, alTail(c1), map[any]any{}, alHead(c1))
	step4 := alWrap((4 * step))
	vpreIv := xaAirListToVec(
		reverse(
			alCons(xaAirMkInst(
				[]any{[]any{"_r19v_lim", "i64"}},
				"l.sub",
				[]any{[]any{alSym("var"), limV}, []any{alSym("imm-i"), step4}},
				nil,
				nil,
				nil,
			), alHead(bc)),
		),
	)
	bVpre := xaAirMkBlk(
		-1,
		"_r19v_pre",
		nil,
		vpreIv,
		xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), "_r19v_hdr", initArgs}}, nil, nil),
		nil,
	)
	bSel := xaAirMkBlk(
		-1,
		"_r19v_sel",
		nil,
		[]any{
			xaAirMkInst(
				[]any{[]any{"_r19v_hx", "b1"}},
				"l.cpu.has",
				[]any{[]any{alSym("imm-sym"), "avx2-fma"}},
				nil,
				nil,
				nil,
			),
		},
		xaAirMkTerm(
			"br",
			[]any{[]any{alSym("var"), "_r19v_hx"}, []any{alSym("blk-ref"), "_r19v_grd", nil}, preRef},
			nil,
			nil,
		),
		[]any{"lv-avx2"},
	)
	bVgrd := xaAirMkBlk(
		-1,
		"_r19v_grd",
		nil,
		[]any{
			xaAirMkInst(
				[]any{[]any{"_r19v_gv", "b1"}},
				"l.ge",
				[]any{[]any{alSym("var"), limV}, []any{alSym("imm-i"), step4}},
				nil,
				nil,
				nil,
			),
		},
		xaAirMkTerm(
			"br",
			[]any{[]any{alSym("var"), "_r19v_gv"}, []any{alSym("blk-ref"), "_r19v_pre", nil}, preRef},
			nil,
			nil,
		),
		nil,
	)
	bPre1 := xaAirMkBlk(
		preB,
		xaAirBlkName(bPre),
		xaAirBlkParams(bPre),
		xaAirBlkInsts(bPre),
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), "_r19v_sel", nil}},
			xaAirTermSrc(xaAirBlkTerm(bPre)),
			nil,
		),
		xaAirBlkAttrs(bPre),
	)
	return []any{bPre1, bSel, bVgrd, bVpre, alTail(c1), alTail(bc), bHout}
}

// Emit the complete `lv-avx2` 4-wide lockstep vectorized function from verified match record `m`.
// local
func xaAirR19veEmit(fn any, blks []any, nb int64, m any) any {
	ep := xaAirR19veEmitPre(blks, m)
	bPre1 := nth(0, ep)
	bSel := nth(1, ep)
	bVgrd := nth(2, ep)
	bVpre := nth(3, ep)
	csm := nth(4, ep)
	bmap := nth(5, ep)
	bHout := nth(6, ep)
	preB := nth(0, m)
	seedB := nth(2, m)
	inPre := nth(3, m)
	hIn := nth(4, m)
	inBody := nth(5, m)
	inLatch := nth(6, m)
	limEx := nth(7, m)
	escEx := nth(8, m)
	postB := nth(9, m)
	pBlks := nth(10, m)
	xnm := nth(11, m)
	xValP := nth(12, m)
	step := nth(14, m)
	ivI := nth(15, m)
	iv0 := nth(16, m)
	ivLim := nth(17, m)
	ivStep := nth(18, m)
	cmpOp := nth(19, m)
	cmpL := nth(20, m)
	cmpR := nth(21, m)
	sdV := nth(22, m)
	tntM := nth(24, m)
	defM := nth(25, m)
	invM := nth(26, m)
	bSeed := alVecRef(blks, seedB)
	bHin := alVecRef(blks, hIn)
	bIb := alVecRef(blks, inBody)
	bIl := alVecRef(blks, inLatch)
	bPost := alVecRef(blks, postB)
	hnm := alStr(xaAirBlkName(bHout))
	psOut := xaAirBlkParams(bHout)
	p0Nm := xaAirVParamName(alHead(psOut))
	vhPr := xaAirR19veClonePPs(psOut, "_r19vh_", map[any]any{}, nil)
	vhPs := alHead(vhPr)
	vhP0 := xaAirVParamName(alHead(vhPs))
	vhPvars := xaAirR16a4Pvars(vhPs, nil)
	vl0Nm := func() any { if alTruthy(xValP) { return "_r19vh_l0" }; return vhP0 }()
	vhIv := func() any {
		if alTruthy(xValP) {
			return []any{
				xaAirMkInst(
					[]any{[]any{vl0Nm, "i64"}},
					"l.val.bits",
					[]any{[]any{alSym("var"), vhP0}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{"_r19vh_ok", "b1"}},
					"l.le",
					[]any{[]any{alSym("var"), vl0Nm}, []any{alSym("var"), "_r19v_lim"}},
					nil,
					nil,
					nil,
				),
			}
		} else {
			return []any{
				xaAirMkInst(
					[]any{[]any{"_r19vh_ok", "b1"}},
					"l.le",
					[]any{[]any{alSym("var"), vl0Nm}, []any{alSym("var"), "_r19v_lim"}},
					nil,
					nil,
					nil,
				),
			}
		}
	}()
	bVh := xaAirMkBlk(
		-1,
		"_r19v_hdr",
		vhPs,
		vhIv,
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), "_r19vh_ok"},
				[]any{alSym("blk-ref"), "_r19v_bdy", nil},
				[]any{alSym("blk-ref"), "_r19v_tos", vhPvars},
			},
			nil,
			nil,
		),
		[]any{"loop-header"},
	)
	vtPr := xaAirR19veClonePPs(psOut, "_r19vt_", map[any]any{}, nil)
	bVtos := xaAirMkBlk(
		-1,
		"_r19v_tos",
		alHead(vtPr),
		[]any{xaAirMkInst(nil, "v.zeroupper", nil, nil, nil, nil)},
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), hnm, xaAirR16a4Pvars(alHead(vtPr), nil)}},
			nil,
			nil,
		),
		nil,
	)
	xi1 := xaAirMkInst(
		[]any{[]any{"_r19v_x1", "i64"}},
		"l.add",
		[]any{[]any{alSym("var"), vl0Nm}, []any{alSym("imm-i"), step}},
		nil,
		nil,
		nil,
	)
	xi2 := xaAirMkInst(
		[]any{[]any{"_r19v_x2", "i64"}},
		"l.add",
		[]any{[]any{alSym("var"), vl0Nm}, []any{alSym("imm-i"), alWrap((2 * step))}},
		nil,
		nil,
		nil,
	)
	xi3 := xaAirMkInst(
		[]any{[]any{"_r19v_x3", "i64"}},
		"l.add",
		[]any{[]any{alSym("var"), vl0Nm}, []any{alSym("imm-i"), alWrap((3 * step))}},
		nil,
		nil,
		nil,
	)
	siv := xaAirBlkInsts(bSeed)
	sn := alLen(siv)
	sd0 := xaAirR19veCloneSeed(siv, 0, sn, "0", tntM, alPut(csm, xnm, []any{alSym("var"), vl0Nm}), nil)
	sd1 := xaAirR19veCloneSeed(
		siv,
		0,
		sn,
		"1",
		tntM,
		alPut(csm, xnm, []any{alSym("var"), "_r19v_x1"}),
		nil,
	)
	sd2 := xaAirR19veCloneSeed(
		siv,
		0,
		sn,
		"2",
		tntM,
		alPut(csm, xnm, []any{alSym("var"), "_r19v_x2"}),
		nil,
	)
	sd3 := xaAirR19veCloneSeed(
		siv,
		0,
		sn,
		"3",
		tntM,
		alPut(csm, xnm, []any{alSym("var"), "_r19v_x3"}),
		nil,
	)
	v2 := []any{alSym("vec"), "f64", 2}
	v4 := []any{alSym("vec"), "f64", 4}
	pkIs := []any{
		xaAirMkInst(
			[]any{[]any{"_r19v_plo", v2}},
			"v.pack",
			[]any{[]any{alSym("imm-type"), v2}, alGet(alTail(sd0), sdV), alGet(alTail(sd1), sdV)},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{"_r19v_phi", v2}},
			"v.pack",
			[]any{[]any{alSym("imm-type"), v2}, alGet(alTail(sd2), sdV), alGet(alTail(sd3), sdV)},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{"_r19v_sd", v4}},
			"v.pack",
			[]any{
				[]any{alSym("imm-type"), v4},
				[]any{alSym("var"), "_r19v_plo"},
				[]any{alSym("var"), "_r19v_phi"},
			},
			nil,
			nil,
			nil,
		),
	}
	inPreBlk := func() any { if (inPre >= 0) { return alVecRef(blks, inPre) }; return bSeed }()
	hinInitArgs := xaAirVOpArg2(alHead(xaAirTermArgs(xaAirBlkTerm(inPreBlk))))
	vpR := xaAirR19veHinVparams(
		xaAirBlkParams(bHin),
		hinInitArgs,
		0,
		ivI,
		alPut(bmap, sdV, []any{alSym("var"), "_r19v_sd"}),
		nil,
		nil,
	)
	vbIs := xaAppendFast(
		[]any{xi1, xi2, xi3},
		xaAppendFast(
			alHead(sd0),
			xaAppendFast(alHead(sd1), xaAppendFast(alHead(sd2), xaAppendFast(alHead(sd3), pkIs))),
		),
	)
	bVb := xaAirMkBlk(
		-1,
		"_r19v_bdy",
		nil,
		xaAirListToVec(vbIs),
		xaAirMkTerm(
			"jump",
			[]any{
				[]any{
					alSym("blk-ref"),
					"_r19v_inh",
					xaAppendFast(nth(2, vpR), []any{[]any{alSym("imm-i"), iv0}, []any{alSym("imm-i"), 0}}),
				},
			},
			nil,
			nil,
		),
		nil,
	)
	vinhPs := xaAppendFast(nth(0, vpR), []any{[]any{"_r19v_iv", "i64"}, []any{"_r19v_mk", "i64"}})
	bVinh := xaAirMkBlk(
		-1,
		"_r19v_inh",
		vinhPs,
		[]any{
			xaAirMkInst(
				[]any{[]any{"_r19v_ic", "b1"}},
				"l.ge",
				[]any{[]any{alSym("var"), "_r19v_iv"}, []any{alSym("imm-i"), ivLim}},
				nil,
				nil,
				nil,
			),
		},
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), "_r19v_ic"},
				[]any{alSym("blk-ref"), "_r19v_ind", []any{[]any{alSym("var"), "_r19v_mk"}}},
				[]any{alSym("blk-ref"), "_r19v_inb", nil},
			},
			nil,
			nil,
		),
		[]any{"loop-header"},
	)
	ibIv := xaAirBlkInsts(bIb)
	ibN := alWrap((alLen(ibIv) - 1))
	vbr := xaAirR19veVecBody(ibIv, 0, ibN, nth(1, vpR), nil)
	vm2 := alTail(vbr)
	vlOp := alHead(xaAirOptSubstOps([]any{cmpL}, vm2, nil))
	vrOp := alHead(xaAirOptSubstOps([]any{cmpR}, vm2, nil))
	cmpAs := func() any { if alEqual(cmpOp, "ogt") { return []any{vlOp, vrOp} }; return []any{vrOp, vlOp} }()
	tailIs := []any{
		xaAirMkInst([]any{[]any{"_r19v_gt", v4}}, "v.cmpgt", cmpAs, nil, nil, nil),
		xaAirMkInst(
			[]any{[]any{"_r19v_cm", "i64"}},
			"v.movemask",
			[]any{[]any{alSym("imm-type"), v4}, []any{alSym("var"), "_r19v_gt"}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{"_r19v_am", "i64"}},
			"l.or",
			[]any{[]any{alSym("var"), "_r19v_mk"}, []any{alSym("var"), "_r19v_cm"}},
			nil,
			nil,
			nil,
		),
		xaAirMkInst(
			[]any{[]any{"_r19v_a15", "b1"}},
			"l.eq",
			[]any{[]any{alSym("var"), "_r19v_am"}, []any{alSym("imm-i"), 15}},
			nil,
			nil,
			nil,
		),
	}
	bVinb := xaAirMkBlk(
		-1,
		"_r19v_inb",
		nil,
		xaAirListToVec(xaAppendFast(alHead(vbr), tailIs)),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), "_r19v_a15"},
				[]any{alSym("blk-ref"), "_r19v_ind", []any{[]any{alSym("var"), "_r19v_am"}}},
				[]any{alSym("blk-ref"), "_r19v_inl", nil},
			},
			nil,
			nil,
		),
		nil,
	)
	ilArgs := xaAirVOpArg2(alHead(xaAirTermArgs(xaAirBlkTerm(bIl))))
	bVinl := xaAirMkBlk(
		-1,
		"_r19v_inl",
		nil,
		[]any{
			xaAirMkInst(
				[]any{[]any{"_r19v_iv1", "i64"}},
				"l.add",
				[]any{[]any{alSym("var"), "_r19v_iv"}, []any{alSym("imm-i"), ivStep}},
				nil,
				nil,
				nil,
			),
		},
		xaAirMkTerm(
			"jump",
			[]any{
				[]any{
					alSym("blk-ref"),
					"_r19v_inh",
					xaAppendFast(
						xaAirR19veLatchVargs(ilArgs, 0, ivI, vm2, nil),
						[]any{[]any{alSym("var"), "_r19v_iv1"}, []any{alSym("var"), "_r19v_am"}},
					),
				},
			},
			nil,
			nil,
		),
		nil,
	)
	pParam := alHead(xaAirBlkParams(bPost))
	pRnm := xaAirVParamName(pParam)
	pRty := alStr(xaAirVParamType(pParam))
	ceI := alHead(escEx)
	clI := alHead(limEx)
	ceOp := func() any { if (ceI == nil) { return alTail(escEx) }; return []any{alSym("var"), "_r19v_ce"} }()
	clOp := func() any { if (clI == nil) { return alTail(limEx) }; return []any{alSym("var"), "_r19v_cl"} }()
	di0 := func() any {
		a0 := func() any {
			if (ceI == nil) {
				return nil
			} else {
				return []any{
					xaAirMkInst(
						[]any{[]any{"_r19v_ce", pRty}},
						"h.const",
						xaAirInstArgs(ceI),
						xaAirInstFacts(ceI),
						nil,
						nil,
					),
				}
			}
		}()
		a1 := func() any {
			if (clI == nil) {
				return a0
			} else {
				return alCons(xaAirMkInst(
					[]any{[]any{"_r19v_cl", pRty}},
					"h.const",
					xaAirInstArgs(clI),
					xaAirInstFacts(clI),
					nil,
					nil,
				), a0)
			}
		}()
		if alTruthy(xValP) {
			return alCons(xaAirMkInst(
				[]any{[]any{"_r19v_x3v", "val"}},
				"l.fix.word",
				[]any{[]any{alSym("var"), "_r19v_x3"}},
				nil,
				nil,
				[]any{[]any{"tag0", true}},
			), alCons(xaAirMkInst(
				[]any{[]any{"_r19v_x2v", "val"}},
				"l.fix.word",
				[]any{[]any{alSym("var"), "_r19v_x2"}},
				nil,
				nil,
				[]any{[]any{"tag0", true}},
			), alCons(xaAirMkInst(
				[]any{[]any{"_r19v_x1v", "val"}},
				"l.fix.word",
				[]any{[]any{alSym("var"), "_r19v_x1"}},
				nil,
				nil,
				[]any{[]any{"tag0", true}},
			), a1)))
		} else {
			return a1
		}
	}()
	lr0 := xaAirR19veEmitLaneRes(0, "_r19v_mf", pRty, ceOp, clOp, di0)
	lr1 := xaAirR19veEmitLaneRes(1, "_r19v_mf", pRty, ceOp, clOp, alTail(lr0))
	lr2 := xaAirR19veEmitLaneRes(2, "_r19v_mf", pRty, ceOp, clOp, alTail(lr1))
	lr3 := xaAirR19veEmitLaneRes(3, "_r19v_mf", pRty, ceOp, clOp, alTail(lr2))
	postNm := alStr(xaAirBlkName(bPost))
	bVind := xaAirMkBlk(
		-1,
		"_r19v_ind",
		[]any{[]any{"_r19v_mf", "i64"}},
		xaAirListToVec(reverse(alTail(lr3))),
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alCat("_r19p0_", postNm), alTail(vhPvars)}},
			nil,
			nil,
		),
		nil,
	)
	p0Blks := xaAirR19veBuildPl(
		0,
		pBlks,
		postB,
		blks,
		hnm,
		xnm,
		p0Nm,
		pRnm,
		alTail(psOut),
		xValP,
		defM,
		invM,
		vl0Nm,
		vhP0,
		alHead(lr0),
		alCat("_r19p1_", postNm),
		"_r19v_tos",
	)
	p1Blks := xaAirR19veBuildPl(
		1,
		pBlks,
		postB,
		blks,
		hnm,
		xnm,
		p0Nm,
		pRnm,
		alTail(psOut),
		xValP,
		defM,
		invM,
		"_r19v_x1",
		func() any { if alTruthy(xValP) { return "_r19v_x1v" }; return "_r19v_x1" }(),
		alHead(lr1),
		alCat("_r19p2_", postNm),
		"_r19v_tos",
	)
	p2Blks := xaAirR19veBuildPl(
		2,
		pBlks,
		postB,
		blks,
		hnm,
		xnm,
		p0Nm,
		pRnm,
		alTail(psOut),
		xValP,
		defM,
		invM,
		"_r19v_x2",
		func() any { if alTruthy(xValP) { return "_r19v_x2v" }; return "_r19v_x2" }(),
		alHead(lr2),
		alCat("_r19p3_", postNm),
		"_r19v_tos",
	)
	p3Blks := xaAirR19veBuildPl(
		3,
		pBlks,
		postB,
		blks,
		hnm,
		xnm,
		p0Nm,
		pRnm,
		alTail(psOut),
		xValP,
		defM,
		invM,
		"_r19v_x3",
		func() any { if alTruthy(xValP) { return "_r19v_x3v" }; return "_r19v_x3" }(),
		alHead(lr3),
		"_r19v_hdr",
		"_r19v_tos",
	)
	bv0 := xaAirR2ApplyEdits(blks, 0, nb, alPut(map[any]any{}, preB, bPre1), nil)
	extra := xaAppendFast(
		[]any{bSel, bVgrd, bVpre, bVh, bVtos, bVb, bVinh, bVinb, bVinl, bVind},
		xaAppendFast(p0Blks, xaAppendFast(p1Blks, xaAppendFast(p2Blks, p3Blks))),
	)
	bv1 := xaAirOptLicmVecAppend(bv0, 0, alLen(bv0), extra, nil)
	return xaAirOptLvAvx2Eff(xaAirOptRebuildFn(fn, bv1))
}

// Structural matcher for R19-1 -> match list (27 elems) or nil.
// local
func xaAirR19veMatch(fn any, blks []any, nb int64) any {
	vt := xaAirFnValtbl(fn)
	bi := xaAirFnBlkidx(fn)
	pri := xaAirOptBlksPri(blks, bi)
	predsM := nth(0, pri)
	defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
	b0 := alVecRef(blks, 0)
	t0 := xaAirBlkTerm(b0)
	if (!((nb >= 8) &&
		(xaListLen(nth(1, pri)) == nb) &&
		(!(t0 == nil)) &&
		alEqual(alStr(xaAirTermOp(t0)), "jump") &&
		(xaAirTermAttrs(t0) == nil) &&
		(xaListLen(xaAirTermArgs(t0)) == 1) &&
		alEq(xaAirVOpTag(alHead(xaAirTermArgs(t0))), alSym("blk-ref")))) {
		return nil
	} else {
		hOut := alGet(bi, alStr(xaAirVOpArg1(alHead(xaAirTermArgs(t0)))))
		if ((hOut == nil) || (hOut == 0)) {
			return nil
		} else {
			bHout := alVecRef(blks, hOut)
			psOut := xaAirBlkParams(bHout)
			ivH := xaAirBlkInsts(bHout)
			th := xaAirBlkTerm(bHout)
			kh := alLen(ivH)
			invM := xaAirR19veBlkDefset(b0, xaAirR18alPnames(xaAirFnParams(fn), map[any]any{}))
			if (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bHout), "loop-header")) &&
				pairp(psOut) &&
				pairp(alTail(psOut)) &&
				(!(th == nil)) &&
				alEqual(alStr(xaAirTermOp(th)), "br") &&
				(xaAirTermAttrs(th) == nil) &&
				(xaListLen(xaAirTermArgs(th)) == 3) &&
				((kh == 1) || (kh == 2)))) {
				return nil
			} else {
				p0Nm := xaAirVParamName(alHead(psOut))
				p0Ty := alStr(xaAirVParamType(alHead(psOut)))
				xValP := ((kh == 2) &&
					alEqual(p0Ty, "val") &&
					alEqual(alStr(xaAirInstOp(alVecRef(ivH, 0))), "l.val.bits") &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(alVecRef(ivH, 0)))), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(alVecRef(ivH, 0)))), p0Nm))
				xnm := func() any {
					if alTruthy(xValP) {
						return xaAirVDstName(alHead(xaAirInstDsts(alVecRef(ivH, 0))))
					} else if ((kh == 1) && alEqual(p0Ty, "i64")) {
						return p0Nm
					} else {
						return ""
					}
				}()
				ci := alVecRef(ivH, alWrap((kh - 1)))
				cas := xaAirInstArgs(ci)
				thas := xaAirTermArgs(th)
				seedRef := nth(2, thas)
				exitRef := nth(1, thas)
				if (!((alLen(xnm) > 0) &&
					alEqual(alStr(xaAirInstOp(ci)), "l.ge") &&
					(xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, cas)), xnm) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("var")) &&
					alHas(invM, xaAirVOpArg1(nth(1, cas))) &&
					alEq(xaAirVOpTag(nth(0, thas)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, thas)), xaAirVDstName(alHead(xaAirInstDsts(ci)))) &&
					(xaAirVOpArg2(exitRef) == nil) &&
					(xaAirVOpArg2(seedRef) == nil))) {
					return nil
				} else {
					return xaAirR19veMatchInner(
						fn,
						blks,
						nb,
						vt,
						bi,
						predsM,
						defM,
						invM,
						hOut,
						alGet(bi, alStr(xaAirVOpArg1(seedRef))),
						xnm,
						xValP,
						xaAirVOpArg1(nth(1, cas)),
					)
				}
			}
		}
	}
}

// local
func xaAirR19veMatchInner(fn any, blks []any, nb int64, vt any, bi any, predsM any, defM any, invM any, hOut int64, seedB any, xnm string, xValP any, limV string) any {
	if ((seedB == nil) || (!(xaListLen(alGet(predsM, seedB)) == 1))) {
		return nil
	} else {
		bSeed := alVecRef(blks, seedB)
		siv := xaAirBlkInsts(bSeed)
		ts := xaAirBlkTerm(bSeed)
		if (!((xaAirBlkParams(bSeed) == nil) &&
			alTruthy(xaAirR19veIvOkP(siv, 0, alLen(siv), alSym("seed"))) &&
			(!(ts == nil)) &&
			alEqual(alStr(xaAirTermOp(ts)), "jump") &&
			(xaAirTermAttrs(ts) == nil))) {
			return nil
		} else {
			tntM := xaAirR19veSeedTaint(siv, 0, alLen(siv), xnm, invM, map[any]any{}, map[any]any{})
			nxt0 := alGet(bi, alStr(xaAirVOpArg1(alHead(xaAirTermArgs(ts)))))
			isHin0 := alAnd(
				(!(nxt0 == nil)),
				func() any {
					return xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, nxt0)), "loop-header")
				},
			)
			inPre := func() any { if alTruthy(isHin0) { return -1 }; return func() any { if ((!(nxt0 == nil)) && (xaListLen(alGet(predsM, nxt0)) == 1)) { return nxt0 }; return -1 }() }()
			hIn := func() any {
				if alTruthy(isHin0) {
					return nxt0
				} else if (inPre >= 0) {
					tp := xaAirBlkTerm(alVecRef(blks, inPre))
					if ((!(tp == nil)) &&
						alEqual(alStr(xaAirTermOp(tp)), "jump") &&
						(xaAirTermAttrs(tp) == nil) &&
						alTruthy(xaAirR19veIvOkP(
							xaAirBlkInsts(alVecRef(blks, inPre)),
							0,
							alLen(xaAirBlkInsts(alVecRef(blks, inPre))),
							alSym("seed"),
						))) {
						return alGet(bi, alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tp)))))
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			if ((tntM == nil) || (hIn == nil) || (!(xaListLen(alGet(predsM, hIn)) == 2))) {
				return nil
			} else {
				bHin := alVecRef(blks, hIn)
				hps := xaAirBlkParams(bHin)
				hiv := xaAirBlkInsts(bHin)
				th := xaAirBlkTerm(bHin)
				ivI := xaAirR19veHinIvIdx(hps, 0, -1)
				inPreBlk := func() any { if (inPre >= 0) { return alVecRef(blks, inPre) }; return bSeed }()
				hInits := xaAirVOpArg2(alHead(xaAirTermArgs(xaAirBlkTerm(inPreBlk))))
				iv0Op := func() any { if ((ivI >= 0) && (xaListLen(hInits) == xaListLen(hps))) { return nth(ivI, hInits) }; return nil }()
				if (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bHin), "loop-header")) &&
					(ivI >= 0) &&
					(xaListLen(hps) >= 2) &&
					(xaListLen(hps) <= 7) &&
					(!(iv0Op == nil)) &&
					alEq(xaAirVOpTag(iv0Op), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(iv0Op))) &&
					(alLen(hiv) == 1) &&
					alEqual(alStr(xaAirInstOp(alVecRef(hiv, 0))), "l.ge") &&
					(!(th == nil)) &&
					alEqual(alStr(xaAirTermOp(th)), "br") &&
					(xaAirTermAttrs(th) == nil))) {
					return nil
				} else {
					ivNm := xaAirVParamName(nth(ivI, hps))
					iv0 := xaAirVOpArg1(iv0Op)
					hcas := xaAirInstArgs(alVecRef(hiv, 0))
					htas := xaAirTermArgs(th)
					limExB := alGet(bi, alStr(xaAirVOpArg1(nth(1, htas))))
					inBody := alGet(bi, alStr(xaAirVOpArg1(nth(2, htas))))
					if (!(alEq(xaAirVOpTag(nth(0, hcas)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, hcas)), ivNm) &&
						alEq(xaAirVOpTag(nth(1, hcas)), alSym("imm-i")) &&
						alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, hcas)))) &&
						(xaAirVOpArg1(nth(1, hcas)) > iv0) &&
						alEq(xaAirVOpTag(nth(0, htas)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, htas)), xaAirVDstName(alHead(xaAirInstDsts(alVecRef(hiv, 0))))) &&
						(!(limExB == nil)) &&
						(!(inBody == nil)) &&
						(xaListLen(alGet(predsM, limExB)) == 1) &&
						(xaListLen(alGet(predsM, inBody)) == 1))) {
						return nil
					} else {
						return xaAirR19veMatchBody(
							fn,
							blks,
							nb,
							vt,
							bi,
							predsM,
							defM,
							invM,
							hOut,
							seedB,
							inPre,
							hIn,
							limExB,
							inBody,
							xnm,
							xValP,
							limV,
							ivI,
							ivNm,
							iv0,
							xaAirVOpArg1(nth(1, hcas)),
							hInits,
							tntM,
						)
					}
				}
			}
		}
	}
}

// Verify every non-`iv` `h-in` init arg is a `'var` and every `in-pre` inst/init-arg avoids `in-pre`'s own params.
// local
func xaAirR19veAllVarsP(ops any) bool {
	if (ops == nil) {
		return true
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("var")) {
		return xaAirR19veAllVarsP(alTail(ops))
	} else {
		return nil
	}
}

// Require every `l.bitcast` inside `in-body` to be strictly a constant `(l.bitcast (type f64) (i K))`
// with ZERO variable operands (never lane-varying or referencing non-dominating scalar `H_in` params!).
// local
func xaAirR19veBitcastImmOkP(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.bitcast") &&
			(!((xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, as))), "f64") &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))))) {
			return nil
		} else {
			return xaAirR19veBitcastImmOkP(iv, alWrap((i + 1)), n)
		}
	}
}

// local
func xaAirR19veInpreCleanP(blks []any, inPre int64, hInits any, invM any, seedUntM any) bool {
	ipBlk := func() any { if (inPre >= 0) { return alVecRef(blks, inPre) }; return nil }()
	ipPs := func() any { if (ipBlk == nil) { return map[any]any{} }; return xaAirR18alPnames(xaAirBlkParams(ipBlk), map[any]any{}) }()
	iv := func() any { if (ipBlk == nil) { return nil }; return xaAirBlkInsts(ipBlk) }()
	return (((ipBlk == nil) || alTruthy(xaAirR19veIvNoForbP(iv, 0, alLen(iv), ipPs))) &&
		alTruthy(xaAirR19veOpsNoForbP(hInits, ipPs)) &&
		((ipBlk == nil) || alTruthy(xaAirR19veUntOpsOkP(iv, 0, alLen(iv), invM, seedUntM))))
}

// local
func xaAirR19veUntOpsOkP(iv []any, i int64, n int64, invM any, locM any) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		dnm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		if alTruthy(xaAirR19veOpsInP(xaAirInstArgs(ins), invM, locM, "")) {
			return xaAirR19veUntOpsOkP(iv, alWrap((i + 1)), n, invM, alPut(locM, dnm, true))
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR19veUntSet(iv []any, i int64, n int64, tntM any, m any) any {
	if (i >= n) {
		return m
	} else {
		dnm := xaAirVDstName(alHead(xaAirInstDsts(alVecRef(iv, i))))
		return xaAirR19veUntSet(
			iv,
			alWrap((i + 1)),
			n,
			tntM,
			func() any { if alHas(tntM, dnm) { return m }; return alPut(m, dnm, true) }(),
		)
	}
}

// local
func xaAirR19veMatchBody(fn any, blks []any, nb int64, vt any, bi any, predsM any, defM any, invM any, hOut int64, seedB int64, inPre int64, hIn int64, limExB int64, inBody int64, xnm string, xValP any, limV string, ivI int64, ivNm string, iv0 int64, ivLim int64, hInits any, tntM any) any {
	bIb := alVecRef(blks, inBody)
	ibv := xaAirBlkInsts(bIb)
	ibk := alLen(ibv)
	tib := xaAirBlkTerm(bIb)
	if (!((xaAirBlkParams(bIb) == nil) &&
		(ibk >= 2) &&
		(ibk <= 24) &&
		alTruthy(xaAirR19veIvOkP(ibv, 0, alWrap((ibk - 1)), alSym("in"))) &&
		alTruthy(xaAirR19veBitcastImmOkP(ibv, 0, alWrap((ibk - 1)))) &&
		(!(tib == nil)) &&
		alEqual(alStr(xaAirTermOp(tib)), "br") &&
		(xaAirTermAttrs(tib) == nil))) {
		return nil
	} else {
		fci := alVecRef(ibv, alWrap((ibk - 1)))
		fcas := xaAirInstArgs(fci)
		fcOk := (alEqual(alStr(xaAirInstOp(fci)), "l.fcmp") &&
			(xaListLen(fcas) == 3) &&
			alEq(xaAirVOpTag(nth(0, fcas)), alSym("imm-sym")) &&
			(alEqual(alStr(xaAirVOpArg1(nth(0, fcas))), "ogt") ||
				alEqual(alStr(xaAirVOpArg1(nth(0, fcas))), "olt")) &&
			alEq(xaAirVOpTag(nth(1, fcas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, fcas)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, fcas), vt)), "f64") &&
			alEqual(alStr(xaAirVOpType(nth(2, fcas), vt)), "f64") &&
			alEq(xaAirVOpTag(nth(0, xaAirTermArgs(tib))), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, xaAirTermArgs(tib))), xaAirVDstName(alHead(xaAirInstDsts(fci)))))
		escExB := func() any { if alTruthy(fcOk) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, xaAirTermArgs(tib))))) }; return nil }()
		inLatch := func() any { if alTruthy(fcOk) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, xaAirTermArgs(tib))))) }; return nil }()
		if ((escExB == nil) ||
			(inLatch == nil) ||
			(!(xaListLen(alGet(predsM, escExB)) == 1)) ||
			(!(xaListLen(alGet(predsM, inLatch)) == 1))) {
			return nil
		} else {
			bIl := alVecRef(blks, inLatch)
			ilv := xaAirBlkInsts(bIl)
			til := xaAirBlkTerm(bIl)
			ilAs := func() any {
				if ((xaAirBlkParams(bIl) == nil) &&
					(alLen(ilv) == 1) &&
					(!(til == nil)) &&
					alEqual(alStr(xaAirTermOp(til)), "jump") &&
					(xaAirTermAttrs(til) == nil) &&
					alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(til)))), alStr(xaAirBlkName(alVecRef(blks, hIn))))) {
					return xaAirVOpArg2(alHead(xaAirTermArgs(til)))
				} else {
					return nil
				}
			}()
			ivStep := func() any { if pairp(ilAs) { return xaAirR19veNextXStep(nth(ivI, ilAs), ivNm, nil, defM, map[any]any{}) }; return -1 }()
			tLex := xaAirBlkTerm(alVecRef(blks, limExB))
			postB := func() any { if ((!(tLex == nil)) && alEqual(alStr(xaAirTermOp(tLex)), "jump")) { return alGet(bi, alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tLex))))) }; return nil }()
			postNm := func() any { if (postB == nil) { return "" }; return alStr(xaAirBlkName(alVecRef(blks, postB))) }()
			limEx := func() any { if (postB == nil) { return nil }; return xaAirR19veConstExit(alVecRef(blks, limExB), postNm) }()
			escEx := func() any { if (postB == nil) { return nil }; return xaAirR19veConstExit(alVecRef(blks, escExB), postNm) }()
			if ((ivStep <= 0) ||
				(ivStep > 65536) ||
				(iv0 < -1048576) ||
				(ivLim > 1048576) ||
				(limEx == nil) ||
				(escEx == nil) ||
				(!(xaListLen(xaAirBlkParams(alVecRef(blks, postB))) == 1)) ||
				(!(xaListLen(alGet(predsM, postB)) == 2))) {
				return nil
			} else {
				hinLoc := xaAirR18alPnames(xaAirBlkParams(alVecRef(blks, hIn)), map[any]any{})
				ibLoc := xaAirR19veIvDefset(ibv, 0, alWrap((ibk - 1)), hinLoc)
				sInits := xaAirR19veDropNth(hInits, 0, ivI, nil)
				sLatch := xaAirR19veDropNth(ilAs, 0, ivI, nil)
				seedUnt := xaAirR19veUntSet(
					xaAirBlkInsts(alVecRef(blks, seedB)),
					0,
					alLen(xaAirBlkInsts(alVecRef(blks, seedB))),
					tntM,
					map[any]any{},
				)
				e0 := func() any {
					if (alTruthy(xaAirR19veAllVarsP(sInits)) &&
						alTruthy(xaAirR19veAllVarsP(sLatch)) &&
						alTruthy(xaAirR19veInpreCleanP(blks, inPre, sInits, invM, seedUnt))) {
						return xaAirR19veInExtIv(ibv, 0, alWrap((ibk - 1)), hinLoc, tntM, vt, nil, nil)
					} else {
						return nil
					}
				}()
				e1 := func() any { if (e0 == nil) { return nil }; return xaAirR19veInExtOps([]any{nth(1, fcas), nth(2, fcas)}, ibLoc, tntM, vt, alHead(e0), alTail(e0)) }()
				e1b := func() any { if (e1 == nil) { return nil }; return xaAirR19veInExtOps(sLatch, ibLoc, tntM, vt, alHead(e1), alTail(e1)) }()
				e2 := func() any { if (e1b == nil) { return nil }; return xaAirR19veInExtOps(sInits, map[any]any{}, tntM, vt, alHead(e1b), alTail(e1b)) }()
				forbB := alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(map[any]any{}, 0, true), seedB, true), inPre, true), hIn, true), inBody, true), inLatch, true), limExB, true), escExB, true)
				pBlks := func() any { if ((e2 == nil) || (alHead(e2) == nil)) { return nil }; return xaAirR19vePostDag([]any{postB}, blks, bi, hOut, forbB, map[any]any{}, nil) }()
				forbV := xaAirR19veForbVars(
					blks,
					[]any{seedB, hIn, inBody, inLatch, limExB, escExB},
					func() any { if (inPre >= 0) { return xaAirR19veBlkDefset(alVecRef(blks, inPre), map[any]any{}) }; return map[any]any{} }(),
				)
				p0Fix := alOr(
					(!alTruthy(xValP)),
					func() any {
						return xaAirVHasFactP(xaAirVParamFacts(alHead(xaAirBlkParams(alVecRef(blks, hOut)))), "fix")
					},
				)
				step := func() any {
					if (alTruthy(p0Fix) &&
						pairp(pBlks) &&
						alTruthy(xaAirR19vePostAcycP(pBlks, blks, bi, hOut, postB)) &&
						alTruthy(xaAirR19vePostVarsOkP(pBlks, blks, forbV))) {
						return xaAirR19vePostStep(
							pBlks,
							blks,
							alStr(xaAirBlkName(alVecRef(blks, hOut))),
							xnm,
							xValP,
							defM,
							invM,
							0,
						)
					} else {
						return -1
					}
				}()
				if ((step <= 0) || (step > 65536) || (alTruthy(xValP) && (!((step & 7) == 0)))) {
					return nil
				} else {
					return []any{
						0,
						hOut,
						seedB,
						inPre,
						hIn,
						inBody,
						inLatch,
						limEx,
						escEx,
						postB,
						pBlks,
						xnm,
						xValP,
						limV,
						step,
						ivI,
						iv0,
						ivLim,
						ivStep,
						alStr(xaAirVOpArg1(nth(0, fcas))),
						nth(1, fcas),
						nth(2, fcas),
						alHead(e2),
						alTail(e2),
						tntM,
						defM,
						invM,
					}
				}
			}
		}
	}
}

// local
func xaAirR19veDropNth(xs any, j int64, skip int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirR19veDropNth(
			alTail(xs),
			alWrap((j + 1)),
			skip,
			func() any { if (j == skip) { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// local
func xaAirR19veForbVars(blks []any, bs any, m any) any {
	if (bs == nil) {
		return m
	} else {
		return xaAirR19veForbVars(blks, alTail(bs), xaAirR19veBlkDefset(alVecRef(blks, alHead(bs)), m))
	}
}

func xaAirOptR19SimdEarlyExitFn(fn any) any {
	at := xaAirFnAttrs(fn)
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	bi := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(nb < 8) ||
		(nb > 48) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		alTruthy(xaAirVHasAttrP(at, "ffi-export")) ||
		alTruthy(xaAirOptLvAvx2P(fn)) ||
		alTruthy(xaAirOptHasHandlerP(blks, 0, nb)) ||
		(!(alTruthy(xaAirOptBwPfxFreeM(bi, "_r19")))) ||
		(!(alTruthy(xaAirOptBwPfxFreeM(vt, "_r19"))))) {
		return fn
	} else {
		m := xaAirR19veMatch(fn, blks, nb)
		if (m == nil) {
			return fn
		} else {
			out := xaAirOptLCfgDce(xaAirR19veEmit(fn, blks, nb, m))
			if alTruthy(xaAirOptLoopFnOkP(out)) {
				return out
			} else {
				return fn
			}
		}
	}
}

// local
func xaAirR20AddNnBuild(ks any, defM any, m any) any {
	if (ks == nil) {
		return m
	} else {
		r := alHead(ks)
		ins := alGet(defM, r)
		op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		if (alEqual(op, "l.add") && (xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			pr := func() any {
				if (alEq(xaAirVOpTag(a0), alSym("var")) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
					(xaAirVOpArg1(a1) > 0) &&
					(xaAirVOpArg1(a1) <= 65536)) {
					return alCons(xaAirVOpArg1(a0), xaAirVOpArg1(a1))
				} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
					alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
					(xaAirVOpArg1(a0) > 0) &&
					(xaAirVOpArg1(a0) <= 65536)) {
					return alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0))
				} else {
					return nil
				}
			}()
			if (pr == nil) {
				return xaAirR20AddNnBuild(alTail(ks), defM, m)
			} else {
				k := alCat(alHead(pr), alCat(":", alStr(alTail(pr))))
				prev := alGet(m, k)
				return xaAirR20AddNnBuild(alTail(ks), defM, alPut(m, k, alCons(r, prev)))
			}
		} else {
			return xaAirR20AddNnBuild(alTail(ks), defM, m)
		}
	}
}

func xaAirR20AddNnMap(nnM any, defM any) any {
	return xaAirR20AddNnBuild(mapKeys(nnM), defM, map[any]any{})
}

// local
func xaAirR20AddNnCheck(rs any, b int64, nnM any, idom any, nb int64, endB int64) bool {
	if (rs == nil) {
		return nil
	} else {
		r := alHead(rs)
		ub := xaAirR17sfDomUb(alGet(nnM, r), b, idom, nb, -1)
		if ((ub >= 0) && (ub <= 268435456) && (alWrap((11 + alWrap((alWrap((4 * ub)) + 4)))) <= endB)) {
			return true
		} else {
			return xaAirR20AddNnCheck(alTail(rs), b, nnM, idom, nb, endB)
		}
	}
}

func xaAirR20AddNnInboundsP(idx string, xo int64, b int64, endB int64, nnM any, addNnM any, idom any, nb int64) bool {
	if ((xo <= 11) || (!((alWrap((xo - 11)) & 3) == 0))) {
		return nil
	} else {
		c := alShr(alWrap((xo - 11)), 2)
		rs := alGet(addNnM, alCat(idx, alCat(":", alStr(c))))
		if (rs == nil) {
			return nil
		} else {
			return xaAirR20AddNnCheck(rs, b, nnM, idom, nb, endB)
		}
	}
}

// local
func xaAirR20ddPureLdP(op string) bool {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.lshr") ||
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
		alEqual(op, "l.select"))
}

// local
func xaAirR20ddIvInfo(iv []any, i int64, n int64, hasLd any, hasSt any) any {
	if (i >= n) {
		return alCons(hasLd, hasSt)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		if (!alTruthy(xaAirR20ddPureLdP(op))) {
			return nil
		} else {
			return xaAirR20ddIvInfo(
				iv,
				alWrap((i + 1)),
				n,
				alOr(hasLd, func() any { return (alEqual(op, "l.load") || alEqual(op, "l.loadx")) }),
				alOr(hasSt, func() any { return nil }),
			)
		}
	}
}

// local
func xaAirR20ddHasStP(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "l.store") || alEqual(op, "l.storex")) {
			return true
		} else {
			return xaAirR20ddHasStP(iv, alWrap((i + 1)), n)
		}
	}
}

// local
func xaAirR20ddCollectDefs(ps any, iv []any, i int64, n int64, m any) any {
	if pairp(ps) {
		return xaAirR20ddCollectDefs(alTail(ps), iv, i, n, alPut(m, xaAirVParamName(alHead(ps)), true))
	} else if (i >= n) {
		return m
	} else {
		ds := xaAirInstDsts(alVecRef(iv, i))
		return xaAirR20ddCollectDefs(
			nil,
			iv,
			alWrap((i + 1)),
			n,
			func() any { if pairp(ds) { return alPut(m, xaAirVDstName(alHead(ds)), true) }; return m }(),
		)
	}
}

// local
func xaAirR20ddOpsNoDefP(ops any, dm any) bool {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("var")) && alHas(dm, xaAirVOpArg1(a))) {
			return nil
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR20ddOpsNoDefP(xaAppendFast(xaAirVOpArg2(a), alTail(ops)), dm)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR20ddOpsNoDefP(alCons(nth(2, a), alTail(ops)), dm)
		} else {
			return xaAirR20ddOpsNoDefP(alTail(ops), dm)
		}
	}
}

// True when no `("len-of" v)` fact in `fs` references a variable in `dm`.
// local
func xaAirR20ddFactsNoDefP(fs any, dm any) bool {
	if (fs == nil) {
		return true
	} else if (pairp(alHead(fs)) &&
		alEqual(alHead(alHead(fs)), "len-of") &&
		pairp(alTail(alHead(fs))) &&
		alHas(dm, nth(1, alHead(fs)))) {
		return nil
	} else {
		return xaAirR20ddFactsNoDefP(alTail(fs), dm)
	}
}

// True when no block parameter in `ps` carries a `("len-of" v)` fact referencing `dm`.
// local
func xaAirR20ddParamsNoDefP(ps any, dm any) bool {
	if (ps == nil) {
		return true
	} else if alTruthy(xaAirR20ddFactsNoDefP(xaAirVParamFacts(alHead(ps)), dm)) {
		return xaAirR20ddParamsNoDefP(alTail(ps), dm)
	} else {
		return nil
	}
}

// local
func xaAirR20ddIvNoDefP(iv []any, i int64, n int64, dm any) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		if (alTruthy(xaAirR20ddOpsNoDefP(xaAirInstArgs(ins), dm)) &&
			alTruthy(xaAirR20ddFactsNoDefP(xaAirInstFacts(ins), dm))) {
			return xaAirR20ddIvNoDefP(iv, alWrap((i + 1)), n, dm)
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR20ddDefsLocalP(blks []any, b int64, nb int64, d1 int64, d2 int64, dm any) bool {
	if (b >= nb) {
		return true
	} else if ((b == d1) || (b == d2)) {
		return xaAirR20ddDefsLocalP(blks, alWrap((b + 1)), nb, d1, d2, dm)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirR20ddParamsNoDefP(xaAirBlkParams(blk), dm)) &&
			alTruthy(xaAirR20ddIvNoDefP(iv, 0, alLen(iv), dm)) &&
			((tm == nil) || alTruthy(xaAirR20ddOpsNoDefP(xaAirTermArgs(tm), dm)))) {
			return xaAirR20ddDefsLocalP(blks, alWrap((b + 1)), nb, d1, d2, dm)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Find the unique SSA def of `D` used outside `D` (returning `'none` if 0, var-name str if 1 used ONLY inside
// sole-pred successor `d2` and NOT in `D`'s other branch args, or `'many` if >= 2 or used outside `d2`).
// local
func xaAirR20ddOpsExtDef(ops any, dm any, found any) any {
	if (ops == nil) {
		return found
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("var")) && alHas(dm, xaAirVOpArg1(a))) {
			v := xaAirVOpArg1(a)
			if alEq(found, alSym("none")) {
				return xaAirR20ddOpsExtDef(alTail(ops), dm, v)
			} else if (stringp(found) && alEqual(found, v)) {
				return xaAirR20ddOpsExtDef(alTail(ops), dm, found)
			} else {
				return alSym("many")
			}
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR20ddOpsExtDef(xaAppendFast(xaAirVOpArg2(a), alTail(ops)), dm, found)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR20ddOpsExtDef(alCons(nth(2, a), alTail(ops)), dm, found)
		} else {
			return xaAirR20ddOpsExtDef(alTail(ops), dm, found)
		}
	}
}

// Track any `("len-of" v)` fact referent in `dm` into the unique-external-def lattice (`'none`, var-str, `'many`).
// local
func xaAirR20ddFactsExtDef(fs any, dm any, found any) any {
	if (fs == nil) {
		return found
	} else {
		f := alHead(fs)
		if (pairp(f) && alEqual(alHead(f), "len-of") && pairp(alTail(f)) && alHas(dm, nth(1, f))) {
			v := nth(1, f)
			if alEq(found, alSym("none")) {
				return xaAirR20ddFactsExtDef(alTail(fs), dm, v)
			} else if (stringp(found) && alEqual(found, v)) {
				return xaAirR20ddFactsExtDef(alTail(fs), dm, found)
			} else {
				return alSym("many")
			}
		} else {
			return xaAirR20ddFactsExtDef(alTail(fs), dm, found)
		}
	}
}

// local
func xaAirR20ddIvExtDef(iv []any, i int64, n int64, dm any, found any) any {
	if (i >= n) {
		return found
	} else {
		ins := alVecRef(iv, i)
		f1 := xaAirR20ddOpsExtDef(xaAirInstArgs(ins), dm, found)
		f2 := func() any { if alEq(f1, alSym("many")) { return alSym("many") }; return xaAirR20ddFactsExtDef(xaAirInstFacts(ins), dm, f1) }()
		if alEq(f2, alSym("many")) {
			return alSym("many")
		} else {
			return xaAirR20ddIvExtDef(iv, alWrap((i + 1)), n, dm, f2)
		}
	}
}

// local
func xaAirR20ddBlkExtDef(blk any, dm any, found any) any {
	iv := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	f1 := xaAirR20ddIvExtDef(iv, 0, alLen(iv), dm, found)
	if (alEq(f1, alSym("many")) || (tm == nil)) {
		return f1
	} else {
		return xaAirR20ddOpsExtDef(xaAirTermArgs(tm), dm, f1)
	}
}

// local
func xaAirR20ddTryD2Param(cand int64, d1 int64, blks []any, nb int64, predsM any, it any, dm1 any, otherRef any) any {
	if ((cand == nil) || (cand <= 0) || (cand == d1)) {
		return nil
	} else {
		blk := alVecRef(blks, cand)
		at := xaAirBlkAttrs(blk)
		ps := alGet(predsM, cand)
		if (pairp(ps) &&
			(alTail(ps) == nil) &&
			(alHead(ps) == d1) &&
			(xaAirBlkParams(blk) == nil) &&
			(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "cold")))) &&
			(!(alHas(it, alStr(xaAirBlkName(blk))))) &&
			alTruthy(xaAirR20ddDefsLocalP(blks, 0, nb, d1, cand, dm1)) &&
			alTruthy(xaAirR20ddOpsNoDefP(xaAirVOpArg2(otherRef), dm1))) {
			v := xaAirR20ddBlkExtDef(blk, dm1, alSym("none"))
			if stringp(v) {
				return alCons(cand, v)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// local
func xaAirR20ddFindStPreds(ps any, d1 int64, d2 int64, d1nm string, blks []any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		blk := alVecRef(blks, p)
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		ok := alAnd(
			(!(p == d1)),
			func() any {
				return alAnd(
					(!(p == d2)),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(at, "cold")))),
							func() any {
								return alAnd(
									(!(alTruthy(xaAirVHasAttrP(at, "handler")))),
									func() any {
										return alAnd(
											(!(tm == nil)),
											func() any {
												return alAnd(
													alEqual(alStr(xaAirTermOp(tm)), "jump"),
													func() any {
														return alAnd(
															(xaAirTermAttrs(tm) == nil),
															func() any {
																return alAnd(
																	(xaListLen(tas) == 1),
																	func() any {
																		return alAnd(
																			alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref")),
																			func() any {
																				return alAnd(
																					alEqual(alStr(xaAirVOpArg1(alHead(tas))), d1nm),
																					func() any {
																						return xaAirR20ddHasStP(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)))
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
		return xaAirR20ddFindStPreds(
			alTail(ps),
			d1,
			d2,
			d1nm,
			blks,
			func() any { if alTruthy(ok) { return alCons(p, acc) }; return acc }(),
		)
	}
}

// local
func xaAirR20ddFindCand(blks []any, b int64, nb int64, bi any, predsM any, it any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		bnm := alStr(xaAirBlkName(blk))
		ps := alGet(predsM, b)
		if (!((b > 0) &&
			pairp(ps) &&
			pairp(alTail(ps)) &&
			(xaListLen(ps) <= 64) &&
			(alLen(iv) >= 1) &&
			(alLen(iv) <= 8) &&
			(!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "cold")))) &&
			(!(alHas(it, bnm))) &&
			(!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaAirTermAttrs(tm) == nil) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) {
			return xaAirR20ddFindCand(blks, alWrap((b + 1)), nb, bi, predsM, it)
		} else {
			ii := xaAirR20ddIvInfo(iv, 0, alLen(iv), nil, nil)
			if ((ii == nil) || (!alTruthy(alHead(ii)))) {
				return xaAirR20ddFindCand(blks, alWrap((b + 1)), nb, bi, predsM, it)
			} else {
				dm1 := xaAirR20ddCollectDefs(xaAirBlkParams(blk), iv, 0, alLen(iv), map[any]any{})
				loc0 := xaAirR20ddDefsLocalP(blks, 0, nb, b, -1, dm1)
				d2p := func() any {
					if alTruthy(loc0) {
						return nil
					} else {
						t1 := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
						t2 := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
						diffP := ((!(t1 == nil)) && (!(t2 == nil)) && (!(t1 == t2)))
						r1 := func() any { if alTruthy(diffP) { return xaAirR20ddTryD2Param(t1, b, blks, nb, predsM, it, dm1, nth(2, tas)) }; return nil }()
						if (!(r1 == nil)) {
							return r1
						} else if alTruthy(diffP) {
							return xaAirR20ddTryD2Param(t2, b, blks, nb, predsM, it, dm1, nth(1, tas))
						} else {
							return nil
						}
					}
				}()
				d2 := func() any { if (d2p == nil) { return -1 }; return alHead(d2p) }()
				vout := func() any { if (d2p == nil) { return "" }; return alTail(d2p) }()
				locOk := alOr(loc0, func() any { return (!(d2p == nil)) })
				sps := func() any { if alTruthy(locOk) { return xaAirR20ddFindStPreds(ps, b, d2, bnm, blks, nil) }; return nil }()
				if (alTruthy(locOk) && pairp(sps) && (xaListLen(sps) <= 48)) {
					return []any{b, d2, vout, sps}
				} else {
					return xaAirR20ddFindCand(blks, alWrap((b + 1)), nb, bi, predsM, it)
				}
			}
		}
	}
}

// local
func xaAirR20ddBindPs(ps any, args any, sm any) any {
	if ((ps == nil) || (args == nil)) {
		return sm
	} else {
		return xaAirR20ddBindPs(alTail(ps), alTail(args), alPut(sm, xaAirVParamName(alHead(ps)), alHead(args)))
	}
}

// local
func xaAirR20ddCloneIv(iv []any, i int64, n int64, sm any, pfx string, acc any) any {
	if (i >= n) {
		return alCons(reverse(acc), sm)
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		nargs := xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil)
		fs := xaAirInstFacts(ins)
		nfacts := func() any { if (pairp(fs) && alTruthy(xaAirOptSubstFactsNeedP(fs, sm))) { return xaAirOptSubstFacts(fs, sm, nil) }; return fs }()
		dr := func() any {
			if pairp(ds) {
				onm := xaAirVDstName(alHead(ds))
				nnm := alCat(pfx, onm)
				return alCons([]any{[]any{nnm, xaAirVDstType(alHead(ds))}}, alPut(sm, onm, []any{alSym("var"), nnm}))
			} else {
				return alCons(ds, sm)
			}
		}()
		nins := xaAirMkInst(alHead(dr), xaAirInstOp(ins), nargs, nfacts, xaAirInstSrc(ins), xaAirInstAttrs(ins))
		return xaAirR20ddCloneIv(iv, alWrap((i + 1)), n, alTail(dr), pfx, alCons(nins, acc))
	}
}

// local
func xaAirR20ddRwBrRef(ref any, d2nm string, vout string, sm any) any {
	tnm := alStr(xaAirVOpArg1(ref))
	nargs0 := xaAirOptSubstOps(xaAirVOpArg2(ref), sm, nil)
	nargs := func() any {
		if ((!(alEqual(d2nm, ""))) && alEqual(tnm, d2nm) && (!(alEqual(vout, "")))) {
			vop := alHead(xaAirOptSubstOps([]any{[]any{alSym("var"), vout}}, sm, nil))
			return xaAppendFast(nargs0, []any{vop})
		} else {
			return nargs0
		}
	}()
	return []any{alSym("blk-ref"), tnm, nargs}
}

// local
func xaAirR20ddApplyPreds(sps any, d1 int64, d2nm string, vout string, blks []any, rd int64, k int64, edits any) any {
	if (sps == nil) {
		return edits
	} else {
		p := alHead(sps)
		pblk := alVecRef(blks, p)
		piv := xaAirBlkInsts(pblk)
		d1blk := alVecRef(blks, d1)
		d1iv := xaAirBlkInsts(d1blk)
		d1tm := xaAirBlkTerm(d1blk)
		jargs := xaAirVOpArg2(alHead(xaAirTermArgs(xaAirBlkTerm(pblk))))
		sm0 := xaAirR20ddBindPs(xaAirBlkParams(d1blk), jargs, map[any]any{})
		pfx := alCat("_r20d", alCat(alStr(rd), alCat("x", alCat(alStr(k), "_"))))
		c1 := xaAirR20ddCloneIv(d1iv, 0, alLen(d1iv), sm0, pfx, nil)
		sm1 := alTail(c1)
		d1tas := xaAirTermArgs(d1tm)
		nc1 := alHead(xaAirOptSubstOps([]any{nth(0, d1tas)}, sm1, nil))
		ntm1 := xaAirMkTerm(
			"br",
			[]any{
				nc1,
				xaAirR20ddRwBrRef(nth(1, d1tas), d2nm, vout, sm1),
				xaAirR20ddRwBrRef(nth(2, d1tas), d2nm, vout, sm1),
			},
			xaAirTermSrc(d1tm),
			nil,
		)
		niv1 := xaAirListToVec(xaAppendFast(reverse(xaAirOptGvnPrefix(piv, 0, alLen(piv), nil)), alHead(c1)))
		npblk := xaAirMkBlk(p, xaAirBlkName(pblk), xaAirBlkParams(pblk), niv1, ntm1, xaAirBlkAttrs(pblk))
		return xaAirR20ddApplyPreds(
			alTail(sps),
			d1,
			d2nm,
			vout,
			blks,
			rd,
			alWrap((k + 1)),
			alPut(edits, p, npblk),
		)
	}
}

// local
func xaAirR20ddOne(fn any, rd int64) any {
	at := xaAirFnAttrs(fn)
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	bi := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	p0 := alCat("_r20d", alCat(alStr(rd), "x"))
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) || (nb < 6) || alTruthy(xaAirVHasAttrP(at, "opt-size"))) {
		return fn
	} else {
		predsM := nth(0, xaAirOptBlksPri(blks, bi))
		it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
		hit := xaAirR20ddFindCand(blks, 1, nb, bi, predsM, it)
		if ((hit == nil) ||
			(!(alTruthy(xaAirOptBwPfxFreeM(bi, p0)))) ||
			(!(alTruthy(xaAirOptBwPfxFreeM(vt, p0))))) {
			return fn
		} else {
			d1 := nth(0, hit)
			d2 := nth(1, hit)
			vout := nth(2, hit)
			sps := nth(3, hit)
			d2nm := func() any { if (d2 >= 0) { return alStr(xaAirBlkName(alVecRef(blks, d2))) }; return "" }()
			ed0 := xaAirR20ddApplyPreds(sps, d1, d2nm, vout, blks, rd, 0, map[any]any{})
			ed1 := func() any {
				if (d2 < 0) {
					return ed0
				} else {
					d1blk := alVecRef(blks, d1)
					d1tm := xaAirBlkTerm(d1blk)
					d1tas := xaAirTermArgs(d1tm)
					ntm1 := xaAirMkTerm(
						"br",
						[]any{
							nth(0, d1tas),
							xaAirR20ddRwBrRef(nth(1, d1tas), d2nm, vout, map[any]any{}),
							xaAirR20ddRwBrRef(nth(2, d1tas), d2nm, vout, map[any]any{}),
						},
						xaAirTermSrc(d1tm),
						xaAirTermAttrs(d1tm),
					)
					nd1 := xaAirMkBlk(
						d1,
						xaAirBlkName(d1blk),
						xaAirBlkParams(d1blk),
						xaAirBlkInsts(d1blk),
						ntm1,
						xaAirBlkAttrs(d1blk),
					)
					d2blk := alVecRef(blks, d2)
					vpnm := alCat(p0, "_p")
					vty := xaAirVOpType([]any{alSym("var"), vout}, vt)
					d2ps := xaAppendFast(xaAirBlkParams(d2blk), []any{[]any{vpnm, vty}})
					d2sm := alPut(map[any]any{}, vout, []any{alSym("var"), vpnm})
					nd2 := alVecRef(xaAirOptApplySubstBlks(
						xaAirListToVec([]any{xaAirMkBlk(d2, d2nm, d2ps, xaAirBlkInsts(d2blk), xaAirBlkTerm(d2blk), xaAirBlkAttrs(d2blk))}),
						0,
						1,
						d2sm,
						nil,
					), 0)
					return alPut(alPut(ed0, d1, nd1), d2, nd2)
				}
			}()
			b1 := xaAirR2ApplyEdits(blks, 0, nb, ed1, nil)
			out := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b1))
			if alTruthy(xaAirOptLoopFnOkP(out)) {
				return out
			} else {
				return fn
			}
		}
	}
}

// local
func xaAirR20ddRounds(fn any, rd int64, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		nfn := xaAirR20ddOne(fn, rd)
		if alEq(nfn, fn) {
			return fn
		} else {
			return xaAirR20ddRounds(nfn, alWrap((rd + 1)), alWrap((rem - 1)))
		}
	}
}

func xaAirOptR20DupDispFn(fn any) any {
	return xaAirR20ddRounds(fn, 0, 3)
}

// local
func xaAirR20rfIsect(old any, lo int64, hi int64) any {
	l1 := func() any { if pairp(old) { return func() any { if (alHead(old) > lo) { return alHead(old) }; return lo }() }; return lo }()
	h1 := func() any { if pairp(old) { return func() any { if (alTail(old) < hi) { return alTail(old) }; return hi }() }; return hi }()
	if (l1 <= h1) {
		return alCons(l1, h1)
	} else {
		return old
	}
}

// True when any operand in `ops` is a `blk-ref` targeting `bnm` (e.g. `h.catch.enter (blk h)`).
// local
func xaAirR20rfOpsHasBlkP(ops any, bnm string) bool {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(ops))), bnm)) {
		return true
	} else {
		return xaAirR20rfOpsHasBlkP(alTail(ops), bnm)
	}
}

// True when any instruction in `iv` carries an instruction-level branch/unwind edge to `bnm`.
// local
func xaAirR20rfInstHasBlkP(iv []any, i int64, n int64, bnm string) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirR20rfOpsHasBlkP(xaAirInstArgs(alVecRef(iv, i)), bnm)) {
		return true
	} else {
		return xaAirR20rfInstHasBlkP(iv, alWrap((i + 1)), n, bnm)
	}
}

func xaAirR20RfEdgeRm(b int64, blks []any, bi any, predsM any, defM any, vt any, outRmM any, idom any) any {
	idb := alGet(idom, b)
	rm0 := func() any { if ((b > 0) && (!(idb == nil)) && alHas(outRmM, idb)) { return alGet(outRmM, idb) }; return map[any]any{} }()
	ps := alGet(predsM, b)
	bblk := func() any { if (b > 0) { return alVecRef(blks, b) }; return nil }()
	if (!((b > 0) &&
		pairp(ps) &&
		(alTail(ps) == nil) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bblk), "handler")))))) {
		return rm0
	} else {
		p := alHead(ps)
		pblk := alVecRef(blks, p)
		tm := xaAirBlkTerm(pblk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (!((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))) {
			return rm0
		} else {
			tb := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			fb := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			piv := xaAirBlkInsts(pblk)
			if ((tb == nil) ||
				(fb == nil) ||
				(tb == fb) ||
				((!(b == tb)) && (!(b == fb))) ||
				alTruthy(xaAirR20rfInstHasBlkP(piv, 0, alLen(piv), alStr(xaAirBlkName(bblk))))) {
				return rm0
			} else {
				isT := (b == tb)
				ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
				cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
				cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
				if (!((xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEqual(alStr(xaAirVOpType(nth(0, cas), vt)), "i64") &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))))) {
					return rm0
				} else {
					x := xaAirVOpArg1(nth(0, cas))
					k := xaAirVOpArg1(nth(1, cas))
					old := alGet(rm0, x)
					nr := func() any {
						if (alEqual(cop, "l.ult") && alTruthy(isT) && (k > 0)) {
							return alCons(0, alWrap((k - 1)))
						} else if (alEqual(cop, "l.ule") && alTruthy(isT) && (k >= 0)) {
							return alCons(0, k)
						} else if (alEqual(cop, "l.eq") && alTruthy(isT)) {
							return alCons(k, k)
						} else if (!pairp(old)) {
							return nil
						} else if (alEqual(cop, "l.lt") && alTruthy(isT) && (k > alHead(old))) {
							return alCons(alHead(old), alWrap((k - 1)))
						} else if (alEqual(cop, "l.lt") && (!alTruthy(isT))) {
							return alCons(k, alTail(old))
						} else if (alEqual(cop, "l.le") && alTruthy(isT)) {
							return alCons(alHead(old), k)
						} else if (alEqual(cop, "l.le") && (!alTruthy(isT)) && (k < alTail(old))) {
							return alCons(alWrap((k + 1)), alTail(old))
						} else if (alEqual(cop, "l.ge") && alTruthy(isT)) {
							return alCons(k, alTail(old))
						} else if (alEqual(cop, "l.ge") && (!alTruthy(isT)) && (k > alHead(old))) {
							return alCons(alHead(old), alWrap((k - 1)))
						} else if (alEqual(cop, "l.gt") && alTruthy(isT) && (k < alTail(old))) {
							return alCons(alWrap((k + 1)), alTail(old))
						} else if (alEqual(cop, "l.gt") && (!alTruthy(isT))) {
							return alCons(alHead(old), k)
						} else {
							return nil
						}
					}()
					if (nr == nil) {
						return rm0
					} else {
						return alPut(rm0, x, xaAirR20rfIsect(old, alHead(nr), alTail(nr)))
					}
				}
			}
		}
	}
}

// Direct AIR-L text wrapper for `xa-air-opt-r16-inl-leaf-pwf-fns` (tags functions `mod-local` and runs full AIR verifier).
func xaAirR19InlPwfText(txt string) string {
	pr := xaAirParseStr(txt)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		fns := xaAirR7mTagMl(xaAirModFuncs(m), nil)
		out := xaAirOptR16InlLeafPwfFns(fns, xaAirR3PtwTwinsMap(fns))
		nm := xaAirMkMod(xaAirModName(m), xaAirModData(m), out, xaAirModAttrs(m))
		vr := xaAirVerifyMod(nm)
		if alTruthy(alHead(vr)) {
			return xaAirPrintMod(nm)
		} else {
			panic(xaAirDrvJoinErrs(nth(1, vr), ""))
		}
	}
}

// Fail-closed AIR-L module verifier wrapper for unit tests: returns `"OK"` iff `txt` parses and passes `xa-air-verify-mod`.
func xaAirR19VerifyText(txt string) string {
	pr := xaAirParseStr(txt)
	if (alHead(pr) == nil) {
		return alCat("PARSE-ERR:", alStr(alTail(pr)))
	} else {
		vr := xaAirVerifyMod(alTail(pr))
		if alTruthy(alHead(vr)) {
			return "OK"
		} else {
			return alCat("VERIFY-ERR:", xaAirDrvJoinErrs(nth(1, vr), ""))
		}
	}
}

// Division rewrite record `(op t u32-p a_hi d-or-nil names-ok)` for `xa-air-opt-kd-div-rw`: d is the constant
// divisor when interval `rb` is a point, and names-ok is true when none of the multiply-high temporaries
// `_kdu_q_<dn>`, `_kdu_h_<dn>`, `_kdu_p_<dn>` already names a value in `valtbl` (distinct prefixes and the unique
// destination `dn` keep the temporaries of different rewrites apart).
func xaAirOptKdDrw(opstr any, u32P any, ra any, rb any, dn any, valtbl any) any {
	sdn := alStr(dn)
	return []any{
		opstr,
		true,
		u32P,
		alTail(ra),
		func() any { if (alHead(rb) == alTail(rb)) { return alHead(rb) }; return nil }(),
		((!(valtbl == nil)) &&
			(!(alHas(valtbl, alCat("_kdu_q_", sdn)) ||
				alHas(valtbl, alCat("_kdu_h_", sdn)) ||
				alHas(valtbl, alCat("_kdu_p_", sdn))))),
	}
}

// Range-aware remainder step for `xa-air-opt-kd-step-inst` (state vec: rng loc fold cmp vbits div mul div-rw): a
// truncating `l.srem`/`l.urem` of a dividend in [0, a_hi] by a divisor in [b_lo >= 1, b_hi] equals the unsigned
// remainder and lies in [0, min(a_hi, b_hi - 1)], so record that interval (folding the floor sign fix) and mark the
// instruction for `xa-air-opt-kd-div-rw` (`xa-air-opt-kd-drw`).
func xaAirOptKdRemSt(st any, dn any, opstr any, ra any, rb any, valtbl any) any {
	if (pairp(ra) && pairp(rb) && (alHead(ra) >= 0) && (alHead(rb) >= 1)) {
		bm1 := (alTail(rb) - 1)
		rr := alCons(0, func() any { if (alTail(ra) < bm1) { return alTail(ra) }; return bm1 }())
		return []any{
			alPut(alVecRef(st, 0), dn, rr),
			alPut(alVecRef(st, 1), dn, rr),
			alVecRef(st, 2),
			alVecRef(st, 3),
			alVecRef(st, 4),
			alVecRef(st, 5),
			alVecRef(st, 6),
			alPut(alVecRef(st, 7), dn, xaAirOptKdDrw(opstr, nil, ra, rb, dn, valtbl)),
		}
	} else {
		return st
	}
}

// Smallest shift s in [s, 63] whose magic m = ceil(2^(64+s)/d) fits 64 bits and satisfies x' * (m*d - 2^(64+s)) <
// 2^(64+s) (`p` = 2^(64+s)) for x' = (floor(xmax/d) + 1)*d - 1 >= xmax, as `(s . m)`, else nil. Then floor(x*m / 2^(64+s))
// = floor(x/d) for every x in [0, x']: with x = q*d + r and e = m*d - 2^(64+s), x*m / 2^(64+s) = q + (r + x*e / 2^(64+s)) / d
// and r + x*e / 2^(64+s) < d. Using x' (not xmax) matches the leaf C-ABI check `xa-be-leaf-iv-gm-ineq` exactly.
func xaAirOptKdUmagic(d any, xmax any, s int64, p any) any {
	if (s > 63) {
		return nil
	} else {
		m := (alDiv(p, d) + func() any { if (alMod(p, d) == 0) { return 0 }; return 1 }())
		e := ((m * d) - p)
		xr := (((alDiv(xmax, d) + 1) * d) - 1)
		if (m >= alBigInt("18446744073709551616")) {
			return nil
		} else if ((xr * e) < p) {
			return alCons(s, m)
		} else {
			return xaAirOptKdUmagic(d, xmax, alWrap((s + 1)), (p * 2))
		}
	}
}

// Rewrite one range-proven division `ins` for `xa-air-opt-kd-rw-insts` from `drw` (`xa-air-opt-kd-drw`). A constant
// non-power-of-two divisor d >= 3 with a bounded magic and free temporary names becomes q = umulh(a, m) [>> s]
// (rem: a - q*d), returned as a reversed instruction list (no add/shift fixup and no sign fix: the dividend is proven
// in [0, a_hi]). Otherwise `l.udiv`/`l.urem` with `nz` (plus `u32` for 32-bit quotient operands), or nil if unchanged.
func xaAirOptKdDivRw(ins any, opstr any, drw any) any {
	dsts := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	src := xaAirInstSrc(ins)
	attrs0 := xaAirInstAttrs(ins)
	remP := (alEqual(opstr, "l.srem") || alEqual(opstr, "l.urem"))
	xmax := nth(3, drw)
	d := nth(4, drw)
	mg := func() any {
		if (alTruthy(nth(5, drw)) &&
			numberp(d) &&
			(!f64p(d)) &&
			(d >= 3) &&
			(xaAirOptU64Pow2Exp(d) < 1) &&
			numberp(xmax) &&
			(!f64p(xmax)) &&
			(xmax >= d)) {
			return xaAirOptKdUmagic(d, xmax, 0, alBigInt("18446744073709551616"))
		} else {
			return nil
		}
	}()
	if (numberp(d) &&
		(!f64p(d)) &&
		(d >= 1) &&
		numberp(xmax) &&
		(!f64p(xmax)) &&
		(xmax >= 0) &&
		(xmax < d)) {
		return xaAirMkInst(
			dsts,
			"l.add",
			[]any{
				func() any { if alTruthy(remP) { return nth(0, args) }; return []any{alSym("imm-i"), 0} }(),
				[]any{alSym("imm-i"), 0},
			},
			xaAirInstFacts(ins),
			src,
			nil,
		)
	} else if (!(mg == nil)) {
		dn := alStr(xaAirVDstName(alHead(dsts)))
		a0 := nth(0, args)
		s := alHead(mg)
		fa := xaAirOptAttrsDel(xaAirOptAttrsDel(attrs0, "nz"), "u32")
		qn := func() any { if alTruthy(remP) { return alCat("_kdu_q_", dn) }; return nil }()
		qDsts := func() any { if alTruthy(remP) { return []any{[]any{qn, "i64"}} }; return dsts }()
		hn := alCat("_kdu_h_", dn)
		qi := func() any {
			if (s == 0) {
				return []any{
					xaAirMkInst(
						qDsts,
						"l.umulh",
						[]any{a0, []any{alSym("imm-i"), xaAirOptI64Wrap(alTail(mg))}},
						func() any { if alTruthy(remP) { return nil }; return xaAirInstFacts(ins) }(),
						src,
						func() any { if alTruthy(remP) { return nil }; return fa }(),
					),
				}
			} else {
				return []any{
					xaAirMkInst(
						qDsts,
						"l.shr",
						[]any{[]any{alSym("var"), hn}, []any{alSym("imm-i"), s}},
						func() any { if alTruthy(remP) { return nil }; return xaAirInstFacts(ins) }(),
						src,
						func() any { if alTruthy(remP) { return nil }; return fa }(),
					),
					xaAirMkInst(
						[]any{[]any{hn, "i64"}},
						"l.umulh",
						[]any{a0, []any{alSym("imm-i"), xaAirOptI64Wrap(alTail(mg))}},
						nil,
						src,
						nil,
					),
				}
			}
		}()
		if (!alTruthy(remP)) {
			return qi
		} else {
			pn := alCat("_kdu_p_", dn)
			return alCons(xaAirMkInst(dsts, "l.sub", []any{a0, []any{alSym("var"), pn}}, xaAirInstFacts(ins), src, fa), alCons(xaAirMkInst(
				[]any{[]any{pn, "i64"}},
				"l.mul",
				[]any{[]any{alSym("var"), qn}, []any{alSym("imm-i"), d}},
				nil,
				src,
				nil,
			), qi))
		}
	} else {
		u32P := nth(2, drw)
		hasNz := xaAirOptTagsHasP(attrs0, "nz")
		hasU32 := xaAirOptTagsHasP(attrs0, "u32")
		if (alEqual(opstr, "l.sdiv") ||
			alEqual(opstr, "l.srem") ||
			(!alTruthy(hasNz)) ||
			(alTruthy(u32P) && (!alTruthy(hasU32)))) {
			a1 := func() any { if alTruthy(hasNz) { return attrs0 }; return xaAirOptAttrsSet(attrs0, "nz", true) }()
			a2 := func() any { if (alTruthy(u32P) && (!alTruthy(hasU32))) { return xaAirOptAttrsSet(a1, "u32", true) }; return a1 }()
			return xaAirMkInst(
				dsts,
				func() any { if alTruthy(remP) { return "l.urem" }; return "l.udiv" }(),
				args,
				xaAirInstFacts(ins),
				src,
				a2,
			)
		} else {
			return nil
		}
	}
}

// Count of `op` instructions in function `f` of optimized module `m`, or -1 when optimization failed.
// local
func xaAirOptKdRemStN(m any, f any, op any) any {
	if (m == nil) {
		return -1
	} else {
		return xaAirOptLoopStN(m, f, op)
	}
}

// True when `xa-air-opt-kd-umagic` finds a magic for (d, xmax) and floor(x*m / 2^(64+s)) = floor(x/d) at each x in xs.
// local
func xaAirOptKdUmagicOk(d any, xmax any, xs any) any {
	mg := xaAirOptKdUmagic(d, xmax, 0, alBigInt("18446744073709551616"))
	return alAnd(
		(!(mg == nil)),
		func() any {
			return xaAirOptKdUmagicPts(d, alTail(mg), xaAirOptKbPow2(alWrap((64 + alHead(mg)))), xs)
		},
	)
}

// True when floor(x*m / p) = floor(x/d) for every x in xs.
// local
func xaAirOptKdUmagicPts(d any, m any, p any, xs any) any {
	return alOr(
		(xs == nil),
		func() any {
			return alAnd(
				(alDiv((alHead(xs) * m), p) == alDiv(alHead(xs), d)),
				func() any {
					return xaAirOptKdUmagicPts(d, m, p, alTail(xs))
				},
			)
		},
	)
}

// AIR-L self-test for range-proven remainder narrowing and bounded-dividend magic (`xa-air-opt-kd-rem-st`,
// `xa-air-opt-kd-div-rw`): non-negative `l.srem` by a positive variable divisor becomes `l.urem` with its floor sign
// fix folded; constant divisors become a fixup-free `l.umulh` sequence; unbounded or negative-divisor forms stay signed.
func xaAirOptKdRemSelftest() any {
	src := alCat("(air-module kr_st\n", "  (func kr_rem_var ((x i64) (y i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64) (y i64)) (= (m i64) (l.and x (i 4095))) (= (b i64) (l.and y (i 255)))\n", "      (= (d i64) (l.add b (i 1))) (= (r i64) (l.srem m d)) (= (a i64) (l.sar r (i 63)))\n", "      (= (o i64) (l.add r a)) (ret o)))\n", "  (func kr_rem_const ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n", "      (= (a i64) (l.sar r (i 63))) (= (k i64) (l.and a (i 100))) (= (o i64) (l.add r k)) (ret o)))\n", "  (func kr_div_wide ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 1152921504606846975))) (= (q i64) (l.sdiv m (i 7))) (ret q)))\n", "  (func kr_rem_signed ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (r i64) (l.srem x (i 100))) (ret r)))\n", "  (func kr_rem_negd ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i -7))) (ret r)))\n", "  (func kr_small ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64)) (= (m i64) (l.and x (i 63))) (= (r i64) (l.srem m (i 100))) (= (q i64) (l.sdiv m (i 100)))\n", "      (= (o i64) (l.add r q)) (ret o)))\n", "  (func kr_name_clash ((x i64) (_kdu_q_r i64)) -> (i64) (attrs (effects div trap) loop-opt)\n", "    (block e ((x i64) (_kdu_q_r i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n", "      (= (o i64) (l.add r _kdu_q_r)) (ret o))))\n")
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return []any{alCat("kr-parse: ", alStr(alTail(pr)))}
	} else {
		m0 := alTail(pr)
		lo := xaAirOptLMod(m0)
		m := func() any { if alTruthy(xaAirErrP(lo)) { return nil }; return alTail(lo) }()
		v1 := func() any { if (m == nil) { return []any{nil, nil} }; return xaAirVerifyModOpts(m, true) }()
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck((!(alHead(v1) == nil)), "kr-out-verify"),
				xaAirOptLicmStCheck(
					((xaAirOptKdRemStN(m, "kr_rem_var", "l.urem") == 1) &&
						(xaAirOptKdRemStN(m, "kr_rem_var", "l.srem") == 0) &&
						(xaAirOptKdRemStN(m, "kr_rem_var", "l.sar") == 0)),
					"kr-rem-var-urem-floor-fix-folded",
				),
				xaAirOptLicmStCheck(
					((xaAirOptKdRemStN(m, "kr_rem_const", "l.umulh") == 1) &&
						(xaAirOptKdRemStN(m, "kr_rem_const", "l.srem") == 0) &&
						(xaAirOptKdRemStN(m, "kr_rem_const", "l.urem") == 0) &&
						(xaAirOptKdRemStN(m, "kr_rem_const", "l.mulh") == 0) &&
						(xaAirOptKdRemStN(m, "kr_rem_const", "l.sar") == 0) &&
						(xaAirOptKdRemStN(m, "kr_rem_const", "l.shr") == 0)),
					"kr-rem-const-bounded-magic",
				),
				xaAirOptLicmStCheck(
					((xaAirOptKdRemStN(m, "kr_div_wide", "l.umulh") == 1) &&
						(xaAirOptKdRemStN(m, "kr_div_wide", "l.sdiv") == 0) &&
						(xaAirOptKdRemStN(m, "kr_div_wide", "l.udiv") == 0) &&
						(xaAirOptKdRemStN(m, "kr_div_wide", "l.sub") == 0) &&
						(xaAirOptKdRemStN(m, "kr_div_wide", "l.add") == 0)),
					"kr-div-wide-fixup-free-magic",
				),
				xaAirOptLicmStCheck(
					((xaAirOptKdRemStN(m, "kr_rem_signed", "l.umulh") == 0) &&
						(xaAirOptKdRemStN(m, "kr_rem_signed", "l.urem") == 0)),
					"kr-rem-unbounded-stays-signed",
				),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirOptKdRemStN(m, "kr_name_clash", "l.srem") == 0),
						func() any {
							return alAnd(
								(xaAirOptKdRemStN(m, "kr_name_clash", "l.shr") >= 1),
								func() any {
									return alAnd(
										(!(xaAirOptKdDrw(
											"l.srem",
											nil,
											alCons(0, 9),
											alCons(100, 100),
											"r",
											alPut(map[any]any{}, "_kdu_q_r", true),
										) == nil)),
										func() any {
											return alAnd(
												(nth(
													5,
													xaAirOptKdDrw(
														"l.srem",
														nil,
														alCons(0, 9),
														alCons(100, 100),
														"r",
														alPut(map[any]any{}, "_kdu_q_r", true),
													),
												) == nil),
												func() any {
													return nth(
														5,
														xaAirOptKdDrw(
															"l.srem",
															nil,
															alCons(0, 9),
															alCons(100, 100),
															"r",
															alPut(map[any]any{}, "x", true),
														),
													)
												},
											)
										},
									)
								},
							)
						},
					),
					"kr-temp-name-clash-falls-back",
				),
				xaAirOptLicmStCheck(
					((xaAirOptKdRemStN(m, "kr_small", "l.umulh") == 0) &&
						(xaAirOptKdRemStN(m, "kr_small", "l.mulh") == 0) &&
						(xaAirOptKdRemStN(m, "kr_small", "l.srem") == 0) &&
						(xaAirOptKdRemStN(m, "kr_small", "l.sdiv") == 0) &&
						(xaAirOptKdRemStN(m, "kr_small", "l.urem") == 0) &&
						(xaAirOptKdRemStN(m, "kr_small", "l.udiv") == 0)),
					"kr-dividend-below-divisor-folds",
				),
				xaAirOptLicmStCheck(
					func() any {
						w63 := 9223372036854775807
						return alAnd(
							alEqual(alHead(xaAirOptKdUmagic(100, 1023, 0, alBigInt("18446744073709551616"))), 0),
							func() any {
								return alAnd(
									xaAirOptKdUmagicOk(100, 1023, []any{0, 99, 100, 101, 1023}),
									func() any {
										return alAnd(
											xaAirOptKdUmagicOk(7, 1152921504606846975, []any{0, 6, 7, 8, 1152921504606846975}),
											func() any {
												return alAnd(
													xaAirOptKdUmagicOk(100, w63, []any{0, 99, 100, (w63 - 1), w63}),
													func() any {
														return alAnd(
															(xaAirOptKdUmagic((w63 - 1), w63, 0, alBigInt("18446744073709551616")) == nil),
															func() any {
																return alAnd(
																	xaAirOptKdUmagicOk(3, w63, []any{0, 2, 3, (w63 - 1), w63}),
																	func() any {
																		return (alTail(xaAirOptKdUmagic(100, w63, 0, alBigInt("18446744073709551616"))) >= alBigInt("9223372036854775808"))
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
					}(),
					"kr-umagic-exact-at-bounds",
				),
				xaAirOptLicmStCheck(
					((xaAirOptKdRemStN(m, "kr_rem_negd", "l.umulh") == 0) &&
						(xaAirOptKdRemStN(m, "kr_rem_negd", "l.urem") == 0)),
					"kr-rem-neg-divisor-stays-signed",
				),
			},
			nil,
		)
	}
}

// Phi-translation helpers for R17-2 `xa-air-r17sf-blks-rpo` (drops stale entries naming rebound target params).
// local
func xaAirR17sfEdgeArgs(ops any, bnm string) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(ops))), bnm)) {
		return xaAirVOpArg2(alHead(ops))
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) {
		return xaAirR17sfEdgeArgs(alCons(nth(2, alHead(ops)), alTail(ops)), bnm)
	} else {
		return xaAirR17sfEdgeArgs(alTail(ops), bnm)
	}
}

// local
func xaAirR17sfEdgeMap(ps any, args any, m any) any {
	if ((ps == nil) || (args == nil)) {
		return m
	} else {
		return xaAirR17sfEdgeMap(
			alTail(ps),
			alTail(args),
			func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("var")) { return alPut(m, xaAirVOpArg1(alHead(args)), xaAirVParamName(alHead(ps))) }; return m }(),
		)
	}
}

// local
func xaAirR17sfXlatNm(x any, em any, bps any) any {
	if (!stringp(x)) {
		return x
	} else if alHas(em, x) {
		return alGet(em, x)
	} else if (xaAirR17spFindPidx(bps, x, 0) >= 0) {
		return alSym("stale")
	} else {
		return x
	}
}

// local
func xaAirR17sfBpP(x any, bps any) bool {
	return (stringp(x) && (xaAirR17spFindPidx(bps, x, 0) >= 0))
}

// local
func xaAirR17sfXlatEnts(ents any, em any, bps any, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else {
		e := alHead(ents)
		ev := nth(3, e)
		vv := alEq(xaAirVOpTag(ev), alSym("var"))
		vn := func() any { if alTruthy(vv) { return xaAirVOpArg1(ev) }; return nil }()
		eb1 := xaAirR17sfXlatNm(nth(0, e), em, bps)
		ei1 := xaAirR17sfXlatNm(nth(1, e), em, bps)
		ev1 := func() any { if alTruthy(vv) { return xaAirR17sfXlatNm(vn, em, bps) }; return nil }()
		ne := []any{
			eb1,
			ei1,
			nth(2, e),
			func() any { if alTruthy(vv) { return []any{alSym("var"), ev1} }; return ev }(),
		}
		a1 := func() any { if (alEq(eb1, alSym("stale")) || alEq(ei1, alSym("stale")) || alEq(ev1, alSym("stale"))) { return acc }; return alCons(ne, acc) }()
		oOk := (!(alEqual(ne, e) ||
			alTruthy(xaAirR17sfBpP(nth(0, e), bps)) ||
			alTruthy(xaAirR17sfBpP(nth(1, e), bps)) ||
			alTruthy(xaAirR17sfBpP(vn, bps))))
		return xaAirR17sfXlatEnts(
			alTail(ents),
			em,
			bps,
			func() any { if alTruthy(oOk) { return alCons(e, a1) }; return a1 }(),
		)
	}
}

// local
func xaAirR17sfEdgeCnt(ops any, bnm string, k int64) int64 {
	if (ops == nil) {
		return k
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(ops))), bnm)) {
		return xaAirR17sfEdgeCnt(alTail(ops), bnm, alWrap((k + 1)))
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) {
		return xaAirR17sfEdgeCnt(alCons(nth(2, alHead(ops)), alTail(ops)), bnm, k)
	} else {
		return xaAirR17sfEdgeCnt(alTail(ops), bnm, k)
	}
}

func xaAirR17sfPredEnts(p int64, blks []any, bnm string, bps any, outM any) any {
	pe := alGet(outM, p)
	if ((pe == nil) || (bps == nil)) {
		return pe
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, p))
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (!(xaAirR17sfEdgeCnt(tas, bnm, 0) == 1)) {
			return nil
		} else {
			return xaAirR17sfXlatEnts(
				pe,
				xaAirR17sfEdgeMap(bps, xaAirR17sfEdgeArgs(tas, bnm), map[any]any{}),
				bps,
				nil,
			)
		}
	}
}

// R17-6: Small Constant-Trip-Count (2..4) Counted-Loop Full Unroller (`xa-air-opt-r17-unroll-const-fn`).
// local
func xaAirR17cuInstsOkP(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "call") ||
			alEqual(op, "call.u") ||
			alEqual(op, "call.clo") ||
			alEqual(op, "call.ext") ||
			alEqual(op, "call.ext.raw") ||
			alEqual(op, "tailcall")) {
			return nil
		} else {
			return xaAirR17cuInstsOkP(iv, alWrap((i + 1)), n)
		}
	}
}

// BFS interior loop body `B` from `body-b`, stopping at `hbid` (<= 24 blocks, <= 80 insts, call-free).
// local
func xaAirR17cuBfs(wl any, blks []any, bi any, hbid int64, exitB int64, bset any, nbIn int64, ni int64) any {
	if (wl == nil) {
		return []any{bset, ni}
	} else {
		b := alHead(wl)
		if ((b == hbid) || alHas(bset, b)) {
			return xaAirR17cuBfs(alTail(wl), blks, bi, hbid, exitB, bset, nbIn, ni)
		} else if ((b == 0) || (b == exitB) || (nbIn >= 24)) {
			return nil
		} else {
			blk := alVecRef(blks, b)
			at := xaAirBlkAttrs(blk)
			iv := xaAirBlkInsts(blk)
			n1 := alWrap((ni + alLen(iv)))
			tm := xaAirBlkTerm(blk)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			if ((n1 > 80) ||
				alTruthy(xaAirVHasAttrP(at, "handler")) ||
				alTruthy(xaAirVHasAttrP(at, "loop-header")) ||
				(!(alTruthy(xaAirR17cuInstsOkP(iv, 0, alLen(iv))))) ||
				(!(alEqual(top, "jump") ||
					alEqual(top, "br") ||
					alEqual(top, "switch") ||
					alEqual(top, "trap") ||
					alEqual(top, "unreachable")))) {
				return nil
			} else {
				return xaAirR17cuBfs(
					xaRevPrepend(xaAirR3dbTargs(xaAirTermArgs(tm), bi, nil), alTail(wl)),
					blks,
					bi,
					hbid,
					exitB,
					alPut(bset, b, true),
					alWrap((nbIn + 1)),
					n1,
				)
			}
		}
	}
}

// Inspect terminator edges of block `b` targeting `hnm`, `body-b`, or `bset`; returns `(list lo lbid largs)` or nil.
// local
func xaAirR17cuScanOps(ops any, b int64, inB any, hnm string, bodyB int64, bset any, bi any, lo any, lbid any, largs any) any {
	if (ops == nil) {
		return []any{lo, lbid, largs}
	} else {
		a := alHead(ops)
		if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17cuScanOps(alCons(nth(2, a), alTail(ops)), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs)
		} else if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
			tnm := alStr(xaAirVOpArg1(a))
			tid := alGet(bi, tnm)
			ea := xaAirVOpArg2(a)
			if (((!alTruthy(inB)) && (!(tid == nil)) && alHas(bset, tid)) ||
				(alTruthy(inB) && (!(tid == nil)) && (tid == bodyB))) {
				return nil
			} else if (!(alEqual(tnm, hnm))) {
				return xaAirR17cuScanOps(alTail(ops), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs)
			} else if alTruthy(inB) {
				if ((lbid >= 0) || (ea == nil)) {
					return nil
				} else {
					return xaAirR17cuScanOps(alTail(ops), b, inB, hnm, bodyB, bset, bi, lo, b, ea)
				}
			} else if (pairp(ea) &&
				alEq(xaAirVOpTag(alHead(ea)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(ea)))) &&
				(xaAirVOpArg1(alHead(ea)) >= -1048576) &&
				(xaAirVOpArg1(alHead(ea)) <= 1048576) &&
				((lo == nil) || (lo == xaAirVOpArg1(alHead(ea))))) {
				return xaAirR17cuScanOps(
					alTail(ops),
					b,
					inB,
					hnm,
					bodyB,
					bset,
					bi,
					xaAirVOpArg1(alHead(ea)),
					lbid,
					largs,
				)
			} else {
				return nil
			}
		} else {
			return xaAirR17cuScanOps(alTail(ops), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs)
		}
	}
}

// local
func xaAirR17cuScanEdges(blks []any, b int64, nb int64, hbid int64, hnm string, bodyB int64, bset any, bi any, lo any, lbid any, largs any) any {
	if (b >= nb) {
		return []any{lo, lbid, largs}
	} else if (b == hbid) {
		return xaAirR17cuScanEdges(blks, alWrap((b + 1)), nb, hbid, hnm, bodyB, bset, bi, lo, lbid, largs)
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		inB := alHas(bset, b)
		r := func() any { if (tm == nil) { return []any{lo, lbid, largs} }; return xaAirR17cuScanOps(xaAirTermArgs(tm), b, inB, hnm, bodyB, bset, bi, lo, lbid, largs) }()
		if (r == nil) {
			return nil
		} else {
			return xaAirR17cuScanEdges(
				blks,
				alWrap((b + 1)),
				nb,
				hbid,
				hnm,
				bodyB,
				bset,
				bi,
				nth(0, r),
				nth(1, r),
				nth(2, r),
			)
		}
	}
}

// local
func xaAirR17cuAddPs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR17cuAddPs(alTail(ps), alPut(m, xaAirVParamName(alHead(ps)), true))
	}
}

// local
func xaAirR17cuAddDs(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaAirR17cuAddDs(alTail(ds), alPut(m, xaAirVDstName(alHead(ds)), true))
	}
}

// local
func xaAirR17cuAddIv(iv []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirR17cuAddIv(iv, alWrap((i + 1)), n, xaAirR17cuAddDs(xaAirInstDsts(alVecRef(iv, i)), m))
	}
}

// local
func xaAirR17cuBodyDefs(blks []any, ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		blk := alVecRef(blks, alHead(ks))
		m1 := xaAirR17cuAddPs(xaAirBlkParams(blk), m)
		return xaAirR17cuBodyDefs(
			blks,
			alTail(ks),
			xaAirR17cuAddIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), m1),
		)
	}
}

// local
func xaAirR17cuOpsFreeP(ops any, badM any) bool {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			if alHas(badM, xaAirVOpArg1(a)) {
				return nil
			} else {
				return xaAirR17cuOpsFreeP(alTail(ops), badM)
			}
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR17cuOpsFreeP(xaAppendFast(xaAirVOpArg2(a), alTail(ops)), badM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR17cuOpsFreeP(alCons(nth(2, a), alTail(ops)), badM)
		} else {
			return xaAirR17cuOpsFreeP(alTail(ops), badM)
		}
	}
}

// local
func xaAirR17cuIvFreeP(iv []any, i int64, n int64, badM any) bool {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirR17cuOpsFreeP(xaAirInstArgs(alVecRef(iv, i)), badM)) {
		return xaAirR17cuIvFreeP(iv, alWrap((i + 1)), n, badM)
	} else {
		panic("non-exhaustive")
	}
}

// local
func xaAirR17cuExtCleanP(blks []any, b int64, nb int64, hbid int64, bset any, badM any) bool {
	if (b >= nb) {
		return true
	} else if ((b == hbid) || alHas(bset, b)) {
		return xaAirR17cuExtCleanP(blks, alWrap((b + 1)), nb, hbid, bset, badM)
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirR17cuIvFreeP(iv, 0, alLen(iv), badM)) &&
			((tm == nil) || alTruthy(xaAirR17cuOpsFreeP(xaAirTermArgs(tm), badM)))) {
			return xaAirR17cuExtCleanP(blks, alWrap((b + 1)), nb, hbid, bset, badM)
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR17cuMapHps(ps any, pfx string, vm any) any {
	if (ps == nil) {
		return vm
	} else {
		nm := xaAirVParamName(alHead(ps))
		return xaAirR17cuMapHps(alTail(ps), pfx, alPut(vm, nm, []any{alSym("var"), alCat(pfx, nm)}))
	}
}

// local
func xaAirR17cuMapDs(ds any, pfx string, vm any) any {
	if (ds == nil) {
		return vm
	} else {
		nm := xaAirVDstName(alHead(ds))
		return xaAirR17cuMapDs(alTail(ds), pfx, alPut(vm, nm, []any{alSym("var"), alCat(pfx, nm)}))
	}
}

// local
func xaAirR17cuMapIv(iv []any, i int64, n int64, pfx string, vm any) any {
	if (i >= n) {
		return vm
	} else {
		return xaAirR17cuMapIv(
			iv,
			alWrap((i + 1)),
			n,
			pfx,
			xaAirR17cuMapDs(xaAirInstDsts(alVecRef(iv, i)), pfx, vm),
		)
	}
}

// local
func xaAirR17cuMapBlks(blks []any, ks any, pfx string, vm any, bm any) any {
	if (ks == nil) {
		return alCons(vm, bm)
	} else {
		blk := alVecRef(blks, alHead(ks))
		bnm := alStr(xaAirBlkName(blk))
		vm2 := xaAirR17cuMapIv(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			pfx,
			xaAirR17cuMapHps(xaAirBlkParams(blk), pfx, vm),
		)
		return xaAirR17cuMapBlks(blks, alTail(ks), pfx, vm2, alPut(bm, bnm, alCat(pfx, bnm)))
	}
}

// local
func xaAirR17cuIterMaps(blks []any, ks any, pfx string, p0 string, ivVal int64, hpsRest any, vmap any, bmap any) any {
	return xaAirR17cuMapBlks(
		blks,
		ks,
		pfx,
		xaAirR17cuMapHps(hpsRest, pfx, alPut(vmap, p0, []any{alSym("imm-i"), ivVal})),
		bmap,
	)
}

// local
func xaAirR17cuRenPs(ps any, pfx string, vm any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		nm := alCat(pfx, xaAirVParamName(p))
		ty := nth(1, p)
		np := func() any { if (xaListLen(p) >= 3) { return []any{nm, ty, xaAirOptSubstFacts(nth(2, p), vm, nil)} }; return []any{nm, ty} }()
		return xaAirR17cuRenPs(alTail(ps), pfx, vm, alCons(np, acc))
	}
}

// local
func xaAirR17cuRenDs(ds any, pfx string, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		return xaAirR17cuRenDs(alTail(ds), pfx, alCons([]any{alCat(pfx, xaAirVDstName(d)), nth(1, d)}, acc))
	}
}

// local
func xaAirR17cuRenIv(iv []any, i int64, n int64, pfx string, vm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		s := xaAirOptSubstInst(alVecRef(iv, i), vm)
		return xaAirR17cuRenIv(
			iv,
			alWrap((i + 1)),
			n,
			pfx,
			vm,
			alCons(xaAirMkInst(
				xaAirR17cuRenDs(xaAirInstDsts(s), pfx, nil),
				xaAirInstOp(s),
				xaAirInstArgs(s),
				xaAirInstFacts(s),
				xaAirInstSrc(s),
				xaAirInstAttrs(s),
			), acc),
		)
	}
}

// local
func xaAirR17cuRenRef(a any, bm any, hnm string, nextTgt string, finalIv any) any {
	tnm := alStr(xaAirVOpArg1(a))
	ea := xaAirVOpArg2(a)
	if alEqual(tnm, hnm) {
		return []any{
			alSym("blk-ref"),
			nextTgt,
			func() any { if (finalIv == nil) { return alTail(ea) }; return alCons([]any{alSym("imm-i"), finalIv}, alTail(ea)) }(),
		}
	} else if alHas(bm, tnm) {
		return []any{alSym("blk-ref"), alGet(bm, tnm), ea}
	} else {
		return a
	}
}

// local
func xaAirR17cuRenOps(ops any, bm any, hnm string, nextTgt string, finalIv any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		a := alHead(ops)
		if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17cuRenOps(
				alTail(ops),
				bm,
				hnm,
				nextTgt,
				finalIv,
				alCons([]any{alSym("sw-arm"), nth(1, a), xaAirR17cuRenRef(nth(2, a), bm, hnm, nextTgt, finalIv)}, acc),
			)
		} else if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
			return xaAirR17cuRenOps(
				alTail(ops),
				bm,
				hnm,
				nextTgt,
				finalIv,
				alCons(xaAirR17cuRenRef(a, bm, hnm, nextTgt, finalIv), acc),
			)
		} else {
			return xaAirR17cuRenOps(alTail(ops), bm, hnm, nextTgt, finalIv, alCons(a, acc))
		}
	}
}

// local
func xaAirR17cuCloneIter(blks []any, ks any, bodyB int64, hpsRest any, pfx string, vm any, bm any, hnm string, nextTgt string, finalIv any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		b := alHead(ks)
		blk := alVecRef(blks, b)
		bnm := alGet(bm, alStr(xaAirBlkName(blk)))
		ps := xaAirR17cuRenPs(
			func() any { if (b == bodyB) { return hpsRest }; return xaAirBlkParams(blk) }(),
			pfx,
			vm,
			nil,
		)
		niv := xaAirR17cuRenIv(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), pfx, vm, nil)
		tm0 := xaAirOptSubstTerm(xaAirBlkTerm(blk), vm)
		ntm := xaAirMkTerm(
			xaAirTermOp(tm0),
			xaAirR17cuRenOps(xaAirTermArgs(tm0), bm, hnm, nextTgt, finalIv, nil),
			xaAirTermSrc(tm0),
			xaAirTermAttrs(tm0),
		)
		return xaAirR17cuCloneIter(
			blks,
			alTail(ks),
			bodyB,
			hpsRest,
			pfx,
			vm,
			bm,
			hnm,
			nextTgt,
			finalIv,
			alCons(xaAirMkBlk(0, bnm, ps, niv, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR17cuCloneAll(blks []any, ks any, bodyB int64, bodyNm string, p0 string, hpsRest any, lo int64, step int64, k int64, trip int64, hnm string, basePfx string, acc any) any {
	if (k >= trip) {
		return reverse(acc)
	} else {
		pfx := alCat(basePfx, alCat(alStr(k), "_"))
		mps := xaAirR17cuIterMaps(
			blks,
			ks,
			pfx,
			p0,
			alWrap((lo + alWrap((k * step)))),
			hpsRest,
			map[any]any{},
			map[any]any{},
		)
		lastP := (alWrap((k + 1)) == trip)
		nextTgt := func() any { if alTruthy(lastP) { return hnm }; return alCat(basePfx, alCat(alStr(alWrap((k + 1))), alCat("_", bodyNm))) }()
		finalIv := func() any { if alTruthy(lastP) { return alWrap((lo + alWrap((trip * step)))) }; return nil }()
		return xaAirR17cuCloneAll(
			blks,
			ks,
			bodyB,
			bodyNm,
			p0,
			hpsRest,
			lo,
			step,
			alWrap((k + 1)),
			trip,
			hnm,
			basePfx,
			xaAirR17cuCloneIter(
				blks,
				ks,
				bodyB,
				hpsRest,
				pfx,
				alHead(mps),
				alTail(mps),
				hnm,
				nextTgt,
				finalIv,
				acc,
			),
		)
	}
}

// local
func xaAirR17cuDropLh(at any, acc any) any {
	if (at == nil) {
		return reverse(acc)
	} else if alEqual(alStr(alHead(at)), "loop-header") {
		return xaAirR17cuDropLh(alTail(at), acc)
	} else {
		return xaAirR17cuDropLh(alTail(at), alCons(alHead(at), acc))
	}
}

// local
func xaAirR17cuRwOuter(blks []any, b int64, nb int64, hbid int64, hnm string, bset any, exitRef any, b0Nm string, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		if alHas(bset, b) {
			return xaAirR17cuRwOuter(blks, alWrap((b + 1)), nb, hbid, hnm, bset, exitRef, b0Nm, acc)
		} else if (b == hbid) {
			blk := alVecRef(blks, b)
			return xaAirR17cuRwOuter(
				blks,
				alWrap((b + 1)),
				nb,
				hbid,
				hnm,
				bset,
				exitRef,
				b0Nm,
				alCons(xaAirMkBlk(
					0,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					[]any{},
					xaAirMkTerm("jump", []any{exitRef}, nil, nil),
					xaAirR17cuDropLh(xaAirBlkAttrs(blk), nil),
				), acc),
			)
		} else {
			blk := alVecRef(blks, b)
			tm := xaAirBlkTerm(blk)
			ntm := func() any {
				if (tm == nil) {
					return nil
				} else {
					return xaAirMkTerm(
						xaAirTermOp(tm),
						xaAirR17cuRenOps(xaAirTermArgs(tm), map[any]any{}, hnm, b0Nm, nil, nil),
						xaAirTermSrc(tm),
						xaAirTermAttrs(tm),
					)
				}
			}()
			return xaAirR17cuRwOuter(
				blks,
				alWrap((b + 1)),
				nb,
				hbid,
				hnm,
				bset,
				exitRef,
				b0Nm,
				alCons(xaAirMkBlk(
					0,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					ntm,
					xaAirBlkAttrs(blk),
				), acc),
			)
		}
	}
}

// Find first unrollable small constant-trip-count (2..4) loop header in `b..nb-1` and unroll it, or return `fn`.
// local
func xaAirR17cuTryBlks(fn any, blks []any, b int64, nb int64, bi any, defM any, uid int64) any {
	if (b >= nb) {
		return fn
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		hps := xaAirBlkParams(blk)
		hiv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((b == 0) ||
			(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alTruthy(xaAirVHasAttrP(at, "cold")) ||
			(hps == nil) ||
			(!(alLen(hiv) == 1)) ||
			(tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(tas) == 3)) ||
			(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))))) {
			return xaAirR17cuTryBlks(fn, blks, alWrap((b + 1)), nb, bi, defM, uid)
		} else {
			p0 := xaAirVParamName(alHead(hps))
			p0Ty := alStr(nth(1, alHead(hps)))
			cins := alVecRef(hiv, 0)
			cop := alStr(xaAirInstOp(cins))
			cas := xaAirInstArgs(cins)
			cds := xaAirInstDsts(cins)
			cnm := func() any { if pairp(cds) { return xaAirVDstName(alHead(cds)) }; return "" }()
			isGe := alEqual(cop, "l.ge")
			isLt := alEqual(cop, "l.lt")
			cmpOk := alAnd(
				alEqual(p0Ty, "i64"),
				func() any {
					return alAnd(
						alOr(isGe, func() any { return isLt }),
						func() any {
							return alAnd(
								alEqual(cnm, xaAirVOpArg1(nth(0, tas))),
								func() any {
									return alAnd(
										(xaListLen(cas) == 2),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(0, cas)), alSym("var")),
												func() any {
													return alAnd(
														alEqual(xaAirVOpArg1(nth(0, cas)), p0),
														func() any {
															return alAnd(
																alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")),
																func() any {
																	return alAnd(
																		xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas))),
																		func() any {
																			return (xaAirVOpArg1(nth(1, cas)) <= 1048576)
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
			if (!alTruthy(cmpOk)) {
				return xaAirR17cuTryBlks(fn, blks, alWrap((b + 1)), nb, bi, defM, uid)
			} else {
				hi := xaAirVOpArg1(nth(1, cas))
				hnm := alStr(xaAirBlkName(blk))
				exitRef := func() any { if alTruthy(isGe) { return nth(1, tas) }; return nth(2, tas) }()
				bodyRef := func() any { if alTruthy(isGe) { return nth(2, tas) }; return nth(1, tas) }()
				exitB := alGet(bi, alStr(xaAirVOpArg1(exitRef)))
				bodyB := alGet(bi, alStr(xaAirVOpArg1(bodyRef)))
				okT := alAnd(
					(!(exitB == nil)),
					func() any {
						return alAnd(
							(!(bodyB == nil)),
							func() any {
								return alAnd(
									(!(exitB == b)),
									func() any {
										return alAnd(
											(!(bodyB == b)),
											func() any {
												return alAnd(
													(!(exitB == bodyB)),
													func() any {
														return alAnd(
															(xaAirVOpArg2(bodyRef) == nil),
															func() any {
																return alAnd(
																	(xaAirBlkParams(alVecRef(blks, bodyB)) == nil),
																	func() any {
																		return xaAirR17cuOpsFreeP([]any{exitRef}, alPut(map[any]any{}, cnm, true))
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
				bf := func() any { if alTruthy(okT) { return xaAirR17cuBfs([]any{bodyB}, blks, bi, b, exitB, map[any]any{}, 0, 0) }; return nil }()
				if (bf == nil) {
					return xaAirR17cuTryBlks(fn, blks, alWrap((b + 1)), nb, bi, defM, uid)
				} else {
					bset := nth(0, bf)
					er := xaAirR17cuScanEdges(blks, 0, nb, b, hnm, bodyB, bset, bi, nil, -1, nil)
					lo := func() any { if (er == nil) { return nil }; return nth(0, er) }()
					lbid := func() any { if (er == nil) { return -1 }; return nth(1, er) }()
					largs := func() any { if (er == nil) { return nil }; return nth(2, er) }()
					step := func() any {
						if ((!(lo == nil)) &&
							(lbid >= 0) &&
							alEqual(alStr(xaAirTermOp(xaAirBlkTerm(alVecRef(blks, lbid)))), "jump") &&
							(xaListLen(largs) == xaListLen(hps)) &&
							alEq(xaAirVOpTag(alHead(largs)), alSym("var"))) {
							sins := alGet(defM, xaAirVOpArg1(alHead(largs)))
							sop := func() any { if (sins == nil) { return "" }; return alStr(xaAirInstOp(sins)) }()
							sas := func() any { if (sins == nil) { return nil }; return xaAirInstArgs(sins) }()
							if (alEqual(sop, "l.add") &&
								(xaListLen(sas) == 2) &&
								alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(0, sas)), p0) &&
								alEq(xaAirVOpTag(nth(1, sas)), alSym("imm-i")) &&
								alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, sas))))) {
								return xaAirVOpArg1(nth(1, sas))
							} else if (alEqual(sop, "l.add") &&
								(xaListLen(sas) == 2) &&
								alEq(xaAirVOpTag(nth(1, sas)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(1, sas)), p0) &&
								alEq(xaAirVOpTag(nth(0, sas)), alSym("imm-i")) &&
								alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, sas))))) {
								return xaAirVOpArg1(nth(0, sas))
							} else {
								return 0
							}
						} else {
							return 0
						}
					}()
					trip := func() any { if ((step > 0) && (step <= 64) && (lo < hi)) { return alWrap((alDiv(alWrap((alWrap((hi - lo)) - 1)), step) + 1)) }; return 0 }()
					ks := mapKeys(bset)
					bdefs := func() any { if ((trip >= 2) && (trip <= 4)) { return xaAirR17cuBodyDefs(blks, ks, alPut(map[any]any{}, cnm, true)) }; return nil }()
					if ((bdefs == nil) ||
						(!(alTruthy(xaAirR17cuExtCleanP(blks, 0, nb, b, bset, bdefs)))) ||
						(!(alTruthy(xaAirR17cuExtCleanP(blks, 0, nb, b, map[any]any{}, alPut(map[any]any{}, cnm, true))))) ||
						(!(alTruthy(xaAirR2uFactsCleanP(fn, blks, alPut(map[any]any{}, p0, []any{alSym("imm-i"), lo})))))) {
						return xaAirR17cuTryBlks(fn, blks, alWrap((b + 1)), nb, bi, defM, uid)
					} else {
						bodyNm := alStr(xaAirBlkName(alVecRef(blks, bodyB)))
						basePfx := xaAirR17cuFreshPfx(alCat("_cu", alStr(uid), "_"), bodyNm, bi, xaAirFnValtbl(fn), 0)
						clones := xaAirR17cuCloneAll(
							blks,
							ks,
							bodyB,
							bodyNm,
							p0,
							alTail(hps),
							lo,
							step,
							0,
							trip,
							hnm,
							basePfx,
							nil,
						)
						outer := xaAirR17cuRwOuter(blks, 0, nb, b, hnm, bset, exitRef, alCat(basePfx, alCat("0_", bodyNm)), nil)
						return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirListToVec(xaAppendFast(outer, clones))))
					}
				}
			}
		}
	}
}

// local
func xaAirR17cuFreshPfx(stem string, bodyNm string, bi any, vt any, k int64) string {
	pfx := alCat(stem, alCat(alStr(k), "_"))
	probe := alCat(pfx, alCat("0_", bodyNm))
	if (alHas(bi, probe) || alHas(vt, probe)) {
		return xaAirR17cuFreshPfx(stem, bodyNm, bi, vt, alWrap((k + 1)))
	} else {
		return pfx
	}
}

// local
func xaAirR17cuRounds(fn any, rem int64, uid int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		f1 := xaAirR17cuTryBlks(
			fn,
			blks,
			1,
			nb,
			xaAirFnBlkidx(fn),
			nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})),
			uid,
		)
		if alEq(f1, fn) {
			return fn
		} else {
			return xaAirR17cuRounds(f1, alWrap((rem - 1)), alWrap((uid + 1)))
		}
	}
}

// Unroll up to 8 small constant-trip-count (`2..4`) counted loops in `fn` (skipped on `opt-size`).
func xaAirOptR17UnrollConstFn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size"))) {
		return fn
	} else {
		return xaAirR17cuRounds(fn, 8, 0)
	}
}

// Extract the known tagged-fixnum `i64` bit word of `val` operand `op` via `def-m`, or nil.
// local
func xaAirR17usFixWord(op any, defM any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		ins := alGet(defM, xaAirVOpArg1(op))
		iop := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		ias := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		if (alEqual(iop, "l.fix.word") && (xaListLen(ias) == 1)) {
			return nth(0, ias)
		} else if (alEqual(iop, "h.const") &&
			(xaListLen(ias) == 1) &&
			alEq(xaAirVOpTag(nth(0, ias)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, ias)))) &&
			(xaAirVOpArg1(nth(0, ias)) >= -1048576) &&
			(xaAirVOpArg1(nth(0, ias)) <= 1048576)) {
			return []any{alSym("imm-i"), alWrap(alShl(xaAirVOpArg1(nth(0, ias)), 3))}
		} else {
			return nil
		}
	}
}

// Step 1: hoist untagged `i64` select alongside `val` `(l.select c a b)` and map `(l.val.bits v_sel) -> _r17us_`.
// local
func xaAirR17usHoistIv(iv []any, i int64, n int64, defM any, vt any, selW any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			selW,
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(nth(1, alHead(ds))), "val") &&
			(xaAirInstAttrs(ins) == nil)) {
			wa := xaAirR17usFixWord(nth(1, as), defM)
			wb := func() any { if (wa == nil) { return nil }; return xaAirR17usFixWord(nth(2, as), defM) }()
			dnm := xaAirVDstName(alHead(ds))
			if ((wb == nil) || alHas(selW, dnm)) {
				return xaAirR17usHoistIv(iv, alWrap((i + 1)), n, defM, vt, selW, subM, alCons(ins, acc), chg)
			} else {
				wnm := xaAirOptLoopFreshBlk("_r17us_", dnm, 0, vt, map[any]any{})
				wins := xaAirMkInst([]any{[]any{wnm, "i64"}}, "l.select", []any{nth(0, as), wa, wb}, nil, nil, nil)
				return xaAirR17usHoistIv(
					iv,
					alWrap((i + 1)),
					n,
					defM,
					vt,
					alPut(selW, dnm, wnm),
					subM,
					alCons(wins, alCons(ins, acc)),
					true,
				)
			}
		} else if (alEqual(op, "l.val.bits") &&
			(xaListLen(as) == 1) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil)) {
			v := xaAirVOpArg1(nth(0, as))
			fw := func() any { if alHas(selW, v) { return []any{alSym("var"), alGet(selW, v)} }; return xaAirR17usFixWord(nth(0, as), defM) }()
			if (fw == nil) {
				return xaAirR17usHoistIv(iv, alWrap((i + 1)), n, defM, vt, selW, subM, alCons(ins, acc), chg)
			} else {
				return xaAirR17usHoistIv(
					iv,
					alWrap((i + 1)),
					n,
					defM,
					vt,
					selW,
					alPut(subM, xaAirVDstName(alHead(ds)), fw),
					acc,
					true,
				)
			}
		} else {
			return xaAirR17usHoistIv(iv, alWrap((i + 1)), n, defM, vt, selW, subM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR17usHoistBlks(rpo any, blks []any, defM any, vt any, selW any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{xaAirR2ApplyEdits(blks, 0, alLen(blks), edits, nil), subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirR17usHoistIv(iv, 0, alLen(iv), defM, vt, selW, map[any]any{}, nil, nil)
		bchg := nth(3, r)
		edits1 := func() any {
			if alTruthy(bchg) {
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
		sm1 := func() any { if (alLen(nth(2, r)) == 0) { return subM }; return xaAirR2mMergeMap(mapKeys(nth(2, r)), nth(2, r), subM) }()
		return xaAirR17usHoistBlks(
			alTail(rpo),
			blks,
			defM,
			vt,
			nth(1, r),
			sm1,
			edits1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Helper: match `(var v)` mapped in `unsc-m` (`v -> (unscaled-var . (lo . hi))`) OR `(imm-i 8*K)`.
// local
func xaAirR17usUnscOp(op any, unscM any) any {
	if (alEq(xaAirVOpTag(op), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(op))) &&
		((xaAirVOpArg1(op) & 7) == 0) &&
		(xaAirVOpArg1(op) >= -8388608) &&
		(xaAirVOpArg1(op) <= 8388608)) {
		k := alShr(xaAirVOpArg1(op), 3)
		return []any{[]any{alSym("imm-i"), k}, k, k}
	} else if (alEq(xaAirVOpTag(op), alSym("var")) && alHas(unscM, xaAirVOpArg1(op))) {
		return alGet(unscM, xaAirVOpArg1(op))
	} else {
		return nil
	}
}

// Step 2: unscale `shl 3` chains (`l.add 8*D`, `l.gt 8*C`, `l.select 8*K`, `l.sar 3`), CSE duplicate `l.select`,
// and track exact `[lo, hi]` intervals to fold provably-true `l.ge _ -2^31` & `sext(trunc(v)) == v` branches.
// local
func xaAirR17usUnscIv(iv []any, i int64, n int64, vt any, unscM any, rngM any, gtM any, truM any, selM any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return iv }(),
			unscM,
			rngM,
			gtM,
			truM,
			selM,
			subM,
			chg,
		}
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dnm := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return "" }()
		d64 := ((!(alEqual(dnm, ""))) && alEqual(alStr(nth(1, alHead(ds))), "i64"))
		if (alEqual(op, "l.sext") &&
			(xaListLen(as) == 2) &&
			alTruthy(d64) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i64") &&
			alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i32")) {
			rm1 := alPut(rngM, dnm, alCons(-2147483648, 2147483647))
			rm2 := func() any {
				if (alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alHas(rngM, alCat("tr:", xaAirVOpArg1(nth(1, as))))) {
					return alPut(rm1, alCat("sx:", dnm), alGet(rngM, alCat("tr:", xaAirVOpArg1(nth(1, as)))))
				} else {
					return rm1
				}
			}()
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				rm2,
				gtM,
				truM,
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alTruthy(d64) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
			alHas(rngM, xaAirVOpArg1(nth(0, as))) &&
			alTruthy(func() any {
				rg := alGet(rngM, xaAirVOpArg1(nth(0, as)))
				return ((alHead(rg) >= -1152921504606846976) && (alTail(rg) <= 1152921504606846975))
			}())) {
			rg := alGet(rngM, xaAirVOpArg1(nth(0, as)))
			lo := alHead(rg)
			hi := alTail(rg)
			rm1 := func() any { if ((lo >= 0) && (hi <= 67108864)) { return alPut(rngM, dnm, alCons(alWrap(alShl(lo, 3)), alWrap(alShl(hi, 3)))) }; return rngM }()
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(unscM, dnm, []any{nth(0, as), lo, hi}),
				rm1,
				gtM,
				truM,
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alTruthy(d64) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 6) &&
			(xaAirInstFacts(ins) == nil) &&
			alHas(rngM, xaAirVOpArg1(nth(0, as))) &&
			(alHead(alGet(rngM, xaAirVOpArg1(nth(0, as)))) >= -2147483648) &&
			(alTail(alGet(rngM, xaAirVOpArg1(nth(0, as)))) <= 2147483647)) {
			s3 := xaAirOptLoopFreshBlk("_r17s3_", dnm, 0, vt, map[any]any{})
			i3 := xaAirMkInst(
				[]any{[]any{s3, "i64"}},
				"l.shl",
				[]any{nth(0, as), []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			v0 := xaAirVOpArg1(nth(0, as))
			rg := alGet(rngM, v0)
			lo3 := alWrap(alShl(alHead(rg), 3))
			hi3 := alWrap(alShl(alTail(rg), 3))
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				alPut(unscM, dnm, []any{[]any{alSym("var"), s3}, lo3, hi3}),
				alPut(rngM, s3, alCons(lo3, hi3)),
				gtM,
				truM,
				selM,
				subM,
				alCons(ins, alCons(i3, acc)),
				true,
			)
		} else if (alEqual(op, "l.add") &&
			(xaListLen(as) == 2) &&
			alTruthy(d64) &&
			(xaAirInstFacts(ins) == nil) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alHas(unscM, xaAirVOpArg1(nth(0, as))) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alHas(unscM, xaAirVOpArg1(nth(1, as))) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i"))))) {
			v0p := alEq(xaAirVOpTag(nth(0, as)), alSym("var"))
			vnm := xaAirVOpArg1(func() any { if alTruthy(v0p) { return nth(0, as) }; return nth(1, as) }())
			k8 := xaAirVOpArg1(func() any { if alTruthy(v0p) { return nth(1, as) }; return nth(0, as) }())
			ui := alGet(unscM, vnm)
			if (alTruthy(xaAirS3FixnumP(k8)) &&
				((k8 & 7) == 0) &&
				(k8 >= -8192) &&
				(k8 <= 8192) &&
				(nth(1, ui) >= -1099511627776) &&
				(nth(2, ui) <= 1099511627776)) {
				d := alShr(k8, 3)
				lo1 := (nth(1, ui) + d)
				hi1 := (nth(2, ui) + d)
				unm := xaAirOptLoopFreshBlk("_r17ua_", dnm, 0, vt, map[any]any{})
				uins := xaAirMkInst(
					[]any{[]any{unm, "i64"}},
					"l.add",
					[]any{nth(0, ui), []any{alSym("imm-i"), d}},
					nil,
					nil,
					nil,
				)
				return xaAirR17usUnscIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					alPut(unscM, dnm, []any{[]any{alSym("var"), unm}, lo1, hi1}),
					alPut(rngM, unm, alCons(lo1, hi1)),
					gtM,
					truM,
					selM,
					subM,
					alCons(ins, alCons(uins, acc)),
					true,
				)
			} else {
				return xaAirR17usUnscIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					unscM,
					rngM,
					gtM,
					truM,
					selM,
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alEqual(op, "l.add") &&
			(xaListLen(as) == 2) &&
			alTruthy(d64) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(rngM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= -1024) &&
			(xaAirVOpArg1(nth(1, as)) <= 1024) &&
			alTruthy(func() any {
				rg := alGet(rngM, xaAirVOpArg1(nth(0, as)))
				return ((alHead(rg) >= -4611686018427387904) && (alTail(rg) <= 4611686018427387903))
			}())) {
			rg := alGet(rngM, xaAirVOpArg1(nth(0, as)))
			d := xaAirVOpArg1(nth(1, as))
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				alPut(rngM, dnm, alCons((alHead(rg) + d), (alTail(rg) + d))),
				gtM,
				truM,
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.gt") &&
			(xaListLen(as) == 2) &&
			(!(alEqual(dnm, ""))) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alHas(unscM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			((xaAirVOpArg1(nth(1, as)) & 7) == 0) &&
			(xaAirVOpArg1(nth(1, as)) >= -8388608) &&
			(xaAirVOpArg1(nth(1, as)) <= 8388608)) {
			vnm := xaAirVOpArg1(nth(0, as))
			ui := alGet(unscM, vnm)
			c := alShr(xaAirVOpArg1(nth(1, as)), 3)
			nins := xaAirMkInst(
				ds,
				"l.gt",
				[]any{nth(0, ui), []any{alSym("imm-i"), c}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			unm := func() any { if alEq(xaAirVOpTag(nth(0, ui)), alSym("var")) { return xaAirVOpArg1(nth(0, ui)) }; return vnm }()
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				rngM,
				alPut(alPut(gtM, dnm, alCons(vnm, c)), alCat("u:", dnm), alCons(unm, c)),
				truM,
				selM,
				subM,
				alCons(nins, acc),
				true,
			)
		} else if (alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alTruthy(d64) &&
			(xaAirInstFacts(ins) == nil)) {
			ua := xaAirR17usUnscOp(nth(1, as), unscM)
			ub := xaAirR17usUnscOp(nth(2, as), unscM)
			aOp := func() any { if (alEq(xaAirVOpTag(nth(1, as)), alSym("var")) && alHas(subM, xaAirVOpArg1(nth(1, as)))) { return alGet(subM, xaAirVOpArg1(nth(1, as))) }; return nth(1, as) }()
			bOp := func() any { if (alEq(xaAirVOpTag(nth(2, as)), alSym("var")) && alHas(subM, xaAirVOpArg1(nth(2, as)))) { return alGet(subM, xaAirVOpArg1(nth(2, as))) }; return nth(2, as) }()
			ckey := []any{nth(0, as), aOp, bOp}
			if alHas(selM, ckey) {
				hit := alGet(selM, ckey)
				hn := alHead(hit)
				hr := alTail(hit)
				return xaAirR17usUnscIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					unscM,
					func() any { if (hr == nil) { return rngM }; return alPut(rngM, dnm, hr) }(),
					gtM,
					truM,
					selM,
					alPut(subM, dnm, []any{alSym("var"), hn}),
					acc,
					true,
				)
			} else if ((!(ua == nil)) && (!(ub == nil))) {
				gi := func() any { if alEq(xaAirVOpTag(nth(0, as)), alSym("var")) { return alGet(gtM, xaAirVOpArg1(nth(0, as))) }; return nil }()
				bHi := func() any {
					if ((!(gi == nil)) &&
						alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
						alEqual(alHead(gi), xaAirVOpArg1(nth(2, as))) &&
						(alTail(gi) < nth(2, ub))) {
						return alTail(gi)
					} else {
						return nth(2, ub)
					}
				}()
				lo := func() any { if (nth(1, ua) < nth(1, ub)) { return nth(1, ua) }; return nth(1, ub) }()
				hi := func() any { if (nth(2, ua) > bHi) { return nth(2, ua) }; return bHi }()
				unm := xaAirOptLoopFreshBlk("_r17ue_", dnm, 0, vt, map[any]any{})
				ukey := []any{nth(0, as), nth(0, ua), nth(0, ub)}
				uins := xaAirMkInst(
					[]any{[]any{unm, "i64"}},
					"l.select",
					[]any{nth(0, as), nth(0, ua), nth(0, ub)},
					nil,
					nil,
					nil,
				)
				return xaAirR17usUnscIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					alPut(unscM, dnm, []any{[]any{alSym("var"), unm}, lo, hi}),
					alPut(rngM, unm, alCons(lo, hi)),
					gtM,
					truM,
					alPut(selM, ukey, alCons(unm, alCons(lo, hi))),
					subM,
					alCons(ins, alCons(uins, acc)),
					true,
				)
			} else if (alEq(xaAirVOpTag(aOp), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(aOp))) &&
				alEq(xaAirVOpTag(bOp), alSym("var")) &&
				alHas(rngM, xaAirVOpArg1(bOp))) {
				ka := xaAirVOpArg1(aOp)
				bn := xaAirVOpArg1(bOp)
				br := alGet(rngM, bn)
				gi := func() any { if alEq(xaAirVOpTag(nth(0, as)), alSym("var")) { return alGet(gtM, alCat("u:", xaAirVOpArg1(nth(0, as)))) }; return nil }()
				bHi := func() any { if ((!(gi == nil)) && alEqual(alHead(gi), bn) && (alTail(gi) < alTail(br))) { return alTail(gi) }; return alTail(br) }()
				lo := func() any { if (ka < alHead(br)) { return ka }; return alHead(br) }()
				hi := func() any { if (ka > bHi) { return ka }; return bHi }()
				return xaAirR17usUnscIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					unscM,
					alPut(rngM, dnm, alCons(lo, hi)),
					gtM,
					truM,
					alPut(selM, ckey, alCons(dnm, alCons(lo, hi))),
					subM,
					alCons(ins, acc),
					chg,
				)
			} else {
				return xaAirR17usUnscIv(
					iv,
					alWrap((i + 1)),
					n,
					vt,
					unscM,
					rngM,
					gtM,
					truM,
					selM,
					subM,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alTruthy(d64) &&
			(xaAirInstFacts(ins) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(unscM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			ui := alGet(unscM, xaAirVOpArg1(nth(0, as)))
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				alPut(rngM, dnm, alCons(nth(1, ui), nth(2, ui))),
				gtM,
				truM,
				selM,
				alPut(subM, dnm, nth(0, ui)),
				acc,
				true,
			)
		} else if (alEqual(op, "l.ult") &&
			(xaListLen(as) == 2) &&
			(!(alEqual(dnm, ""))) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alHas(rngM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) > 0) &&
			alTruthy(func() any {
				rg := alGet(rngM, xaAirVOpArg1(nth(0, as)))
				return ((alHead(rg) >= 0) && (alTail(rg) < xaAirVOpArg1(nth(1, as))))
			}())) {
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				rngM,
				gtM,
				alPut(truM, dnm, true),
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.ge") &&
			(xaListLen(as) == 2) &&
			(!(alEqual(dnm, ""))) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), vt)), "i64") &&
			alHas(rngM, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), -2147483648) &&
			(alHead(alGet(rngM, xaAirVOpArg1(nth(0, as)))) >= -2147483648)) {
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				rngM,
				gtM,
				alPut(truM, dnm, true),
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.trunc") &&
			(xaListLen(as) == 2) &&
			(!(alEqual(dnm, ""))) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(alStr(xaAirVOpType(nth(1, as), vt)), "i64") &&
			alHas(rngM, xaAirVOpArg1(nth(1, as))) &&
			(alHead(alGet(rngM, xaAirVOpArg1(nth(1, as)))) >= -2147483648) &&
			(alTail(alGet(rngM, xaAirVOpArg1(nth(1, as)))) <= 2147483647)) {
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				alPut(rngM, alCat("tr:", dnm), xaAirVOpArg1(nth(1, as))),
				gtM,
				truM,
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.eq") &&
			(xaListLen(as) == 2) &&
			(!(alEqual(dnm, ""))) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alTruthy(func() any {
				s0 := alGet(rngM, alCat("sx:", xaAirVOpArg1(nth(0, as))))
				s1 := alGet(rngM, alCat("sx:", xaAirVOpArg1(nth(1, as))))
				return (((!(s0 == nil)) && alEqual(s0, xaAirVOpArg1(nth(1, as)))) ||
					((!(s1 == nil)) && alEqual(s1, xaAirVOpArg1(nth(0, as)))))
			}())) {
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				rngM,
				gtM,
				alPut(truM, dnm, true),
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		} else {
			return xaAirR17usUnscIv(
				iv,
				alWrap((i + 1)),
				n,
				vt,
				unscM,
				rngM,
				gtM,
				truM,
				selM,
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// Seed `rng-m` at block `b` from its immediate-dominator's `br (l.ult x:i64 C) b _` edge (`0 <= x <= C - 1`) when `b` has sole pred `sp`.
// local
func xaAirR17usSeedBrRng(b int64, sp int64, blks []any, bi any, predsM any, defM any, vt any, ir any) any {
	ps := alGet(predsM, b)
	if (!((sp >= 0) && pairp(ps) && (alTail(ps) == nil) && (alHead(ps) == sp))) {
		return ir
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, sp))
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			(!(xaListLen(tas) == 3)) ||
			(!(alEq(xaAirVOpTag(nth(0, tas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))) ||
			(!(alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))))) {
			return ir
		} else {
			tb := alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
			fb := alGet(bi, alStr(xaAirVOpArg1(nth(2, tas))))
			cins := alGet(defM, xaAirVOpArg1(nth(0, tas)))
			cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
			cas := func() any { if (cins == nil) { return nil }; return xaAirInstArgs(cins) }()
			if (alEqual(cop, "l.ult") &&
				(xaListLen(cas) == 2) &&
				(!(tb == nil)) &&
				(tb == b) &&
				(!(alEqual(tb, fb))) &&
				alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
				alEqual(alStr(xaAirVOpType(nth(0, cas), vt)), "i64") &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
				(xaAirVOpArg1(nth(1, cas)) > 0) &&
				(xaAirVOpArg1(nth(1, cas)) <= 67108864)) {
				return alPut(ir, xaAirVOpArg1(nth(0, cas)), alCons(0, alWrap((xaAirVOpArg1(nth(1, cas)) - 1))))
			} else {
				return ir
			}
		}
	}
}

// local
func xaAirR17usUnscBlks(rpo any, blks []any, bi any, predsM any, idom any, defM any, vt any, outU any, outR any, outG any, outT any, outS any, subM any, edits any, chg any) any {
	if (rpo == nil) {
		return []any{xaAirR2ApplyEdits(blks, 0, alLen(blks), edits, nil), subM, chg}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		sp := func() any { if ((b > 0) && alHas(idom, b)) { return alGet(idom, b) }; return -1 }()
		iu := func() any { if ((sp >= 0) && alHas(outU, sp)) { return alGet(outU, sp) }; return map[any]any{} }()
		ir0 := func() any { if ((sp >= 0) && alHas(outR, sp)) { return alGet(outR, sp) }; return map[any]any{} }()
		ir := xaAirR17usSeedBrRng(b, sp, blks, bi, predsM, defM, vt, ir0)
		ig := func() any { if ((sp >= 0) && alHas(outG, sp)) { return alGet(outG, sp) }; return map[any]any{} }()
		it := func() any { if ((sp >= 0) && alHas(outT, sp)) { return alGet(outT, sp) }; return map[any]any{} }()
		is := func() any { if ((sp >= 0) && alHas(outS, sp)) { return alGet(outS, sp) }; return map[any]any{} }()
		r := xaAirR17usUnscIv(iv, 0, alLen(iv), vt, iu, ir, ig, it, is, map[any]any{}, nil, nil)
		tM := nth(4, r)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		foldBr := ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alHas(tM, xaAirVOpArg1(nth(0, tas))))
		ntm := func() any { if alTruthy(foldBr) { return xaAirMkTerm("jump", []any{nth(1, tas)}, xaAirTermSrc(tm), xaAirTermAttrs(tm)) }; return tm }()
		bchg := alOr(nth(7, r), func() any { return foldBr })
		edits1 := func() any { if alTruthy(bchg) { return alPut(edits, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, r), ntm, xaAirBlkAttrs(blk))) }; return edits }()
		sm1 := func() any { if (alLen(nth(6, r)) == 0) { return subM }; return xaAirR2mMergeMap(mapKeys(nth(6, r)), nth(6, r), subM) }()
		return xaAirR17usUnscBlks(
			alTail(rpo),
			blks,
			bi,
			predsM,
			idom,
			defM,
			vt,
			alPut(outU, b, nth(1, r)),
			alPut(outR, b, nth(2, r)),
			alPut(outG, b, nth(3, r)),
			alPut(outT, b, tM),
			alPut(outS, b, nth(5, r)),
			sm1,
			edits1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Apply R17-7 tagged-fixnum `l.select` unboxing + unscaled `i32` range-check elision to `fn`.
func xaAirOptR17UntagSelectFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		vt := xaAirFnValtbl(fn)
		bi := xaAirFnBlkidx(fn)
		pri := xaAirOptBlksPri(blks, bi)
		rpo := nth(1, pri)
		defM := nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}))
		r1 := func() any { if (xaListLen(rpo) == nb) { return xaAirR17usHoistBlks(rpo, blks, defM, vt, map[any]any{}, map[any]any{}, map[any]any{}, nil) }; return nil }()
		f1 := func() any {
			if ((r1 == nil) || (!(alTruthy(nth(2, r1))))) {
				return fn
			} else {
				sm0 := nth(1, r1)
				n0 := alLen(sm0)
				sm := func() any { if (n0 == 0) { return sm0 }; return xaAirR2mFlatten(mapKeys(sm0), sm0, alWrap((n0 + 2)), map[any]any{}) }()
				if ((sm == nil) || ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blks, sm)))))) {
					return fn
				} else {
					b2 := func() any { if (alLen(sm) == 0) { return nth(0, r1) }; return xaAirOptApplySubstBlks(nth(0, r1), 0, nb, sm, nil) }()
					return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, b2))
				}
			}
		}()
		blks2 := xaAirFnBlocks(f1)
		nb2 := alLen(blks2)
		vt2 := xaAirFnValtbl(f1)
		bi2 := xaAirFnBlkidx(f1)
		pri2 := xaAirOptBlksPri(blks2, bi2)
		rpo2 := nth(1, pri2)
		defM2 := nth(
			0,
			xaAirR1ScanBlks(blks2, 0, nb2, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
		)
		r2 := func() any {
			if (xaListLen(rpo2) == nb2) {
				return xaAirR17usUnscBlks(
					rpo2,
					blks2,
					bi2,
					nth(0, pri2),
					nth(2, pri2),
					defM2,
					vt2,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nil,
				)
			} else {
				return nil
			}
		}()
		if ((r2 == nil) || (!(alTruthy(nth(2, r2))))) {
			return f1
		} else {
			sm0 := nth(1, r2)
			n0 := alLen(sm0)
			sm := func() any { if (n0 == 0) { return sm0 }; return xaAirR2mFlatten(mapKeys(sm0), sm0, alWrap((n0 + 2)), map[any]any{}) }()
			if ((sm == nil) || ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(f1, blks2, sm)))))) {
				return f1
			} else {
				b2 := func() any { if (alLen(sm) == 0) { return nth(0, r2) }; return xaAirOptApplySubstBlks(nth(0, r2), 0, nb2, sm, nil) }()
				return xaAirOptLCfgDce(xaAirOptRebuildFn(f1, b2))
			}
		}
	}
}

// R17-8: Disjoint-Store Reordering for Cross-Edge STLF (`xa-air-opt-r17-stlf-sink-fn`).
// local
func xaAirR17ssHdrLoad(iv []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.loadx") &&
			(xaListLen(as) == 5) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, as))))) {
			return []any{xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(2, as)), xaAirVOpArg1(nth(4, as))}
		} else if alTruthy(xaAirR17spPureOpP(op)) {
			return xaAirR17ssHdrLoad(iv, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// local
func xaAirR17ssFindStx(iv []any, i int64, n int64, base string, idx string, off int64, best int64) int64 {
	if (i >= n) {
		return best
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		hit := (alEqual(op, "l.storex") &&
			(xaListLen(as) == 6) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(2, as)), idx) &&
			alEq(xaAirVOpTag(nth(3, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, as)), 4) &&
			alEq(xaAirVOpTag(nth(4, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(4, as)), off))
		return xaAirR17ssFindStx(
			iv,
			alWrap((i + 1)),
			n,
			base,
			idx,
			off,
			func() any { if alTruthy(hit) { return i }; return best }(),
		)
	}
}

// local
func xaAirR17ssTailOkP(iv []any, i int64, n int64, base string, idx string, off int64, defM any, blks []any, nb int64) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if alTruthy(xaAirR17spPureOpP(op)) {
			return xaAirR17ssTailOkP(iv, alWrap((i + 1)), n, base, idx, off, defM, blks, nb)
		} else if (alEqual(op, "l.store") &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, as))), "i32") &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), base) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
			alTruthy(xaAirR17spStrideDisjP(idx, off, xaAirVOpArg1(nth(2, as)), defM, blks, nb))) {
			return xaAirR17ssTailOkP(iv, alWrap((i + 1)), n, base, idx, off, defM, blks, nb)
		} else {
			return nil
		}
	}
}

// local
func xaAirR17ssMoveEnd(iv []any, i int64, n int64, k int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(alCons(alVecRef(iv, k), acc)))
	} else {
		return xaAirR17ssMoveEnd(
			iv,
			alWrap((i + 1)),
			n,
			k,
			func() any { if (i == k) { return acc }; return alCons(alVecRef(iv, i), acc) }(),
		)
	}
}

// local
func xaAirR17ssScanBlks(blks []any, b int64, nb int64, bi any, defM any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(), chg)
	} else {
		blk := alVecRef(blks, b)
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		nblk := func() any {
			if (alTruthy(xaAirVHasAttrP(at, "cold")) ||
				(tm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(tm)), "jump"))) ||
				(!(xaListLen(tas) == 1)) ||
				(!(alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref"))))) {
				return blk
			} else {
				ti := alGet(bi, alStr(xaAirVOpArg1(alHead(tas))))
				targs := xaAirVOpArg2(alHead(tas))
				hblk := func() any { if (ti == nil) { return nil }; return alVecRef(blks, ti) }()
				hl := func() any { if (hblk == nil) { return nil }; return xaAirR17ssHdrLoad(xaAirBlkInsts(hblk), 0, alLen(xaAirBlkInsts(hblk))) }()
				pk := func() any { if (hl == nil) { return -1 }; return xaAirR17spFindPidx(xaAirBlkParams(hblk), nth(1, hl), 0) }()
				aop := func() any { if ((pk >= 0) && (pk < xaListLen(targs))) { return nth(pk, targs) }; return nil }()
				if ((aop == nil) || (!(alEq(xaAirVOpTag(aop), alSym("var"))))) {
					return blk
				} else {
					iv := xaAirBlkInsts(blk)
					ni := alLen(iv)
					base := nth(0, hl)
					idx := xaAirVOpArg1(aop)
					off := nth(2, hl)
					k := xaAirR17ssFindStx(iv, 0, ni, base, idx, off, -1)
					if ((k >= 0) &&
						(k < alWrap((ni - 1))) &&
						alTruthy(xaAirR17ssTailOkP(iv, alWrap((k + 1)), ni, base, idx, off, defM, blks, nb))) {
						return xaAirMkBlk(
							b,
							xaAirBlkName(blk),
							xaAirBlkParams(blk),
							xaAirR17ssMoveEnd(iv, 0, ni, k, nil),
							tm,
							at,
						)
					} else {
						return blk
					}
				}
			}
		}()
		return xaAirR17ssScanBlks(
			blks,
			alWrap((b + 1)),
			nb,
			bi,
			defM,
			alCons(nblk, acc),
			alOr(chg, func() any { return (!(alEq(nblk, blk))) }),
		)
	}
}

// Sink proven-disjoint `l.storex` to block end before `jump H` when `H` leads with matching `l.loadx`.
func xaAirOptR17StlfSinkFn(fn any) any {
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) || (alLen(xaAirFnBlocks(fn)) < 3)) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		r := xaAirR17ssScanBlks(
			blks,
			0,
			nb,
			xaAirFnBlkidx(fn),
			nth(0, xaAirR1ScanBlks(blks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})),
			nil,
			nil,
		)
		if alTruthy(alTail(r)) {
			return xaAirOptRebuildFn(fn, alHead(r))
		} else {
			return fn
		}
	}
}

// True when `b -> (tb, fb)` is an `r3-win-guard` fast/slow split so `r13-scale-guard` may route `false` straight to `fb`.
func xaAirR13sgWgDirectP(blks []any, b int64, tb int64, fb int64, pc any) bool {
	return (alEqual(alGet(pc, fb), 1) &&
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, b)), "r3wg-done")) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, tb)), "cold")))) &&
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, fb)), "r3wg-done")) &&
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, fb)), "cold")))
}

// Prepend `ains` onto sole-pred slow block `fb` in `ed` when `direct-f` drops `_r13sg_c` and `fb` still uses `anm`.
func xaAirR13sgSinkAFb(ed any, blks []any, fb int64, ains any) any {
	fblk := alVecRef(blks, fb)
	fiv := xaAirBlkInsts(fblk)
	return alPut(ed, fb, xaAirMkBlk(
		fb,
		xaAirBlkName(fblk),
		xaAirBlkParams(fblk),
		xaAirListToVec(alCons(ains, reverse(xaAirOptGvnPrefix(fiv, 0, alLen(fiv), nil)))),
		xaAirBlkTerm(fblk),
		xaAirBlkAttrs(fblk),
	))
}

// R17-9: Greatest-Fixed-Point Loop-Invariant Block-Parameter Elimination (`xa-air-opt-r17-inv-bparam-fn`).
// local
func xaAirR17ipFactInP(f any, fs any) bool {
	if (fs == nil) {
		return nil
	} else if alEqual(alHead(fs), f) {
		return true
	} else {
		return xaAirR17ipFactInP(f, alTail(fs))
	}
}

// local
func xaAirR17ipFactsCoverP(pfs any, rfs any) bool {
	if (pfs == nil) {
		return true
	} else if alTruthy(xaAirR17ipFactInP(alHead(pfs), rfs)) {
		return xaAirR17ipFactsCoverP(alTail(pfs), rfs)
	} else {
		return nil
	}
}

// local
func xaAirR17ipSeedPs(ps any, rty string, rfs any, vt any, eqM any) any {
	if (ps == nil) {
		return eqM
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		pfs := xaAirVValFacts(pnm, vt)
		ok := alAnd(
			alEqual(alStr(nth(1, p)), rty),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasFactP(pfs, "unique")))),
					func() any {
						return xaAirR17ipFactsCoverP(pfs, rfs)
					},
				)
			},
		)
		return xaAirR17ipSeedPs(
			alTail(ps),
			rty,
			rfs,
			vt,
			func() any { if alTruthy(ok) { return alPut(eqM, pnm, true) }; return eqM }(),
		)
	}
}

// local
func xaAirR17ipSeedBlks(blks []any, b int64, nb int64, rty string, rfs any, vt any, it any, eqM any) any {
	if (b >= nb) {
		return eqM
	} else {
		blk := alVecRef(blks, b)
		eq1 := func() any { if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) || alHas(it, alStr(xaAirBlkName(blk)))) { return eqM }; return xaAirR17ipSeedPs(xaAirBlkParams(blk), rty, rfs, vt, eqM) }()
		return xaAirR17ipSeedBlks(blks, alWrap((b + 1)), nb, rty, rfs, vt, it, eq1)
	}
}

// local
func xaAirR17ipDropArgs(ps any, args any, eqM any, chg any) any {
	if ((ps == nil) || (args == nil)) {
		return alCons(eqM, chg)
	} else {
		pnm := xaAirVParamName(alHead(ps))
		a := alHead(args)
		if (alHas(eqM, pnm) && (!(alEq(xaAirVOpTag(a), alSym("var")) && alHas(eqM, xaAirVOpArg1(a))))) {
			return xaAirR17ipDropArgs(alTail(ps), alTail(args), alDel(eqM, pnm), true)
		} else {
			return xaAirR17ipDropArgs(alTail(ps), alTail(args), eqM, chg)
		}
	}
}

// local
func xaAirR17ipDropOps(ops any, blks []any, bi any, eqM any, chg any) any {
	if (ops == nil) {
		return alCons(eqM, chg)
	} else {
		a := alHead(ops)
		if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
			tid := alGet(bi, alStr(xaAirVOpArg1(a)))
			r := func() any { if (tid == nil) { return alCons(eqM, chg) }; return xaAirR17ipDropArgs(xaAirBlkParams(alVecRef(blks, tid)), xaAirVOpArg2(a), eqM, chg) }()
			return xaAirR17ipDropOps(alTail(ops), blks, bi, alHead(r), alTail(r))
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17ipDropOps(alCons(nth(2, a), alTail(ops)), blks, bi, eqM, chg)
		} else {
			return xaAirR17ipDropOps(alTail(ops), blks, bi, eqM, chg)
		}
	}
}

// local
func xaAirR17ipFpRound(blks []any, b int64, nb int64, bi any, eqM any, chg any) any {
	if (b >= nb) {
		return alCons(eqM, chg)
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		r := func() any { if (tm == nil) { return alCons(eqM, chg) }; return xaAirR17ipDropOps(xaAirTermArgs(tm), blks, bi, eqM, chg) }()
		return xaAirR17ipFpRound(blks, alWrap((b + 1)), nb, bi, alHead(r), alTail(r))
	}
}

// local
func xaAirR17ipFp(blks []any, nb int64, bi any, eqM any, rem int64) any {
	if (rem <= 0) {
		return map[any]any{}
	} else {
		r := xaAirR17ipFpRound(blks, 0, nb, bi, eqM, nil)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaAirR17ipFp(blks, nb, bi, alHead(r), alWrap((rem - 1)))
		}
	}
}

// local
func xaAirR17ipFilterPs(ps any, eqM any, root string, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		pnm := xaAirVParamName(alHead(ps))
		return xaAirR17ipFilterPs(
			alTail(ps),
			eqM,
			root,
			func() any { if (alHas(eqM, pnm) && (!(alEqual(pnm, root)))) { return acc }; return alCons(alHead(ps), acc) }(),
		)
	}
}

// local
func xaAirR17ipFilterArgs(ps any, args any, eqM any, root string, acc any) any {
	if ((ps == nil) || (args == nil)) {
		return reverse(acc)
	} else {
		pnm := xaAirVParamName(alHead(ps))
		return xaAirR17ipFilterArgs(
			alTail(ps),
			alTail(args),
			eqM,
			root,
			func() any { if (alHas(eqM, pnm) && (!(alEqual(pnm, root)))) { return acc }; return alCons(alHead(args), acc) }(),
		)
	}
}

// local
func xaAirR17ipRwOps(ops any, blks []any, bi any, eqM any, root string, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		a := alHead(ops)
		if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
			tid := alGet(bi, alStr(xaAirVOpArg1(a)))
			na := func() any {
				if ((tid == nil) || (tid == 0)) {
					return a
				} else {
					return []any{
						alSym("blk-ref"),
						xaAirVOpArg1(a),
						xaAirR17ipFilterArgs(xaAirBlkParams(alVecRef(blks, tid)), xaAirVOpArg2(a), eqM, root, nil),
					}
				}
			}()
			return xaAirR17ipRwOps(alTail(ops), blks, bi, eqM, root, alCons(na, acc))
		} else if (alEq(xaAirVOpTag(a), alSym("sw-arm")) && alEq(xaAirVOpTag(nth(2, a)), alSym("blk-ref"))) {
			r := nth(2, a)
			tid := alGet(bi, alStr(xaAirVOpArg1(r)))
			nr := func() any {
				if ((tid == nil) || (tid == 0)) {
					return r
				} else {
					return []any{
						alSym("blk-ref"),
						xaAirVOpArg1(r),
						xaAirR17ipFilterArgs(xaAirBlkParams(alVecRef(blks, tid)), xaAirVOpArg2(r), eqM, root, nil),
					}
				}
			}()
			return xaAirR17ipRwOps(
				alTail(ops),
				blks,
				bi,
				eqM,
				root,
				alCons([]any{alSym("sw-arm"), nth(1, a), nr}, acc),
			)
		} else {
			return xaAirR17ipRwOps(alTail(ops), blks, bi, eqM, root, alCons(a, acc))
		}
	}
}

// local
func xaAirR17ipRwBlks(blks []any, b int64, nb int64, bi any, eqM any, root string, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		nps := func() any { if (b == 0) { return xaAirBlkParams(blk) }; return xaAirR17ipFilterPs(xaAirBlkParams(blk), eqM, root, nil) }()
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR17ipRwOps(xaAirTermArgs(tm), blks, bi, eqM, root, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR17ipRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			bi,
			eqM,
			root,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), nps, xaAirBlkInsts(blk), ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirR17ipMkSub(ks any, root string, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaAirR17ipMkSub(
			alTail(ks),
			root,
			func() any { if alEqual(alHead(ks), root) { return m }; return alPut(m, alHead(ks), []any{alSym("var"), root}) }(),
		)
	}
}

// local
func xaAirR17ipTryRoots(fn any, roots any, pidx int64) any {
	if (roots == nil) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		b0nm := alStr(xaAirBlkName(alVecRef(blks, 0)))
		p := alHead(roots)
		root := xaAirVParamName(p)
		rty := alStr(nth(1, p))
		rfs := xaAirVValFacts(root, vt)
		it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
		eq0 := func() any {
			if (alEqual(rty, "val") &&
				(!(alTruthy(xaAirVHasFactP(rfs, "fix")))) &&
				(!(rfs == nil)) &&
				alTruthy(xaAirR17rpB0InvP(blks, 0, nb, b0nm, pidx, root))) {
				return xaAirR17ipSeedBlks(blks, 1, nb, rty, rfs, vt, it, alPut(map[any]any{}, root, true))
			} else {
				return map[any]any{}
			}
		}()
		eq1 := func() any { if (alLen(eq0) <= 1) { return eq0 }; return xaAirR17ipFp(blks, nb, bi, eq0, 16) }()
		sm := func() any { if (alLen(eq1) <= 1) { return map[any]any{} }; return xaAirR17ipMkSub(mapKeys(eq1), root, map[any]any{}) }()
		if (alLen(sm) == 0) {
			return xaAirR17ipTryRoots(fn, alTail(roots), alWrap((pidx + 1)))
		} else {
			return xaAirR17ipTryRoots(
				xaAirOptRebuildFn(
					fn,
					xaAirOptApplySubstBlks(xaAirR17ipRwBlks(blks, 0, nb, bi, eq1, root, nil), 0, nb, sm, nil),
				),
				alTail(roots),
				alWrap((pidx + 1)),
			)
		}
	}
}

// True when `blks` contains at least one backedge (`tid <= b`) (acyclic DAGs use `l-dead-bparam`).
// local
func xaAirR17ipOpsBackP(ops any, b int64, bi any) bool {
	if (ops == nil) {
		return nil
	} else {
		a := alHead(ops)
		if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
			tid := alGet(bi, alStr(xaAirVOpArg1(a)))
			if ((!(tid == nil)) && (tid <= b)) {
				return true
			} else {
				return xaAirR17ipOpsBackP(alTail(ops), b, bi)
			}
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17ipOpsBackP(alCons(nth(2, a), alTail(ops)), b, bi)
		} else {
			return xaAirR17ipOpsBackP(alTail(ops), b, bi)
		}
	}
}

// local
func xaAirR17ipHasLoopP(blks []any, b int64, nb int64, bi any) bool {
	if (b >= nb) {
		return nil
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if ((!(tm == nil)) && alTruthy(xaAirR17ipOpsBackP(xaAirTermArgs(tm), b, bi))) {
			return true
		} else {
			return xaAirR17ipHasLoopP(blks, alWrap((b + 1)), nb, bi)
		}
	}
}

// Collapse loop-invariant non-fix typed `val` container block-parameter cycles back to entry params.
func xaAirOptR17InvBparamFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(nb < 3) ||
		(!(alTruthy(xaAirR17ipHasLoopP(blks, 0, nb, xaAirFnBlkidx(fn)))))) {
		return fn
	} else {
		return xaAirR17ipTryRoots(fn, xaAirBlkParams(alVecRef(blks, 0)), 0)
	}
}

// R17-10: No-Alloc Leaf Return-Parameter Propagation (`xa-air-opt-r17-ret-param-fns`).
// local
func xaAirR17rpNoallocIv(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if alEqual(op, "call.rt") {
			if ((xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
				alTruthy(func() any {
					sn := alStr(xaAirVOpArg1(alHead(as)))
					return (alEqual(sn, "rt_err_i32_rng") ||
						alEqual(sn, "rt_err_u8_rng") ||
						alEqual(sn, "rt_prim_oob") ||
						alEqual(sn, "rt_div_zero"))
				}())) {
				return xaAirR17rpNoallocIv(iv, alWrap((i + 1)), n)
			} else {
				panic("non-exhaustive")
			}
		} else if (alTruthy(stringEqAt(op, 0, "call")) ||
			alTruthy(stringEqAt(op, 0, "l.alloc")) ||
			(alTruthy(stringEqAt(op, 0, "h.")) && (!(alEqual(op, "h.const"))))) {
			return nil
		} else {
			return xaAirR17rpNoallocIv(iv, alWrap((i + 1)), n)
		}
	}
}

// local
func xaAirR17rpFnK(blks []any, b int64, nb int64, pmap any, cur int64) int64 {
	if (b >= nb) {
		return cur
	} else {
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if ((!(alTruthy(xaAirR17rpNoallocIv(iv, 0, alLen(iv))))) || alTruthy(xaAirVTailcallOpP(top))) {
			return -1
		} else if alEqual(top, "ret") {
			if ((xaListLen(tas) == 1) &&
				alEq(xaAirVOpTag(alHead(tas)), alSym("var")) &&
				alHas(pmap, xaAirVOpArg1(alHead(tas)))) {
				k := alGet(pmap, xaAirVOpArg1(alHead(tas)))
				if ((cur < 0) || (cur == k)) {
					return xaAirR17rpFnK(blks, alWrap((b + 1)), nb, pmap, k)
				} else {
					return -1
				}
			} else {
				return -1
			}
		} else {
			return xaAirR17rpFnK(blks, alWrap((b + 1)), nb, pmap, cur)
		}
	}
}

// local
func xaAirR17rpPmap(ps any, k int64, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR17rpPmap(alTail(ps), alWrap((k + 1)), alPut(m, xaAirVParamName(alHead(ps)), k))
	}
}

// local
func xaAirR17rpB0OpsInvP(ops any, b0nm string, k int64, pnm string) bool {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) && alEqual(alStr(xaAirVOpArg1(a)), b0nm)) {
			ea := xaAirVOpArg2(a)
			if ((k < xaListLen(ea)) && alEqual(nth(k, ea), []any{alSym("var"), pnm})) {
				return xaAirR17rpB0OpsInvP(alTail(ops), b0nm, k, pnm)
			} else {
				panic("non-exhaustive")
			}
		} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
			return xaAirR17rpB0OpsInvP(alCons(nth(2, a), alTail(ops)), b0nm, k, pnm)
		} else {
			return xaAirR17rpB0OpsInvP(alTail(ops), b0nm, k, pnm)
		}
	}
}

// local
func xaAirR17rpB0InvP(blks []any, b int64, nb int64, b0nm string, k int64, pnm string) bool {
	if (b >= nb) {
		return true
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		if ((tm == nil) || alTruthy(xaAirR17rpB0OpsInvP(xaAirTermArgs(tm), b0nm, k, pnm))) {
			return xaAirR17rpB0InvP(blks, alWrap((b + 1)), nb, b0nm, k, pnm)
		} else {
			panic("non-exhaustive")
		}
	}
}

// local
func xaAirR17rpScanFns(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		fn := alHead(fns)
		at := xaAirFnAttrs(fn)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		ps := xaAirFnParams(fn)
		ok := alAnd(
			xaAirVHasAttrP(at, "sv-nomv"),
			func() any {
				return ((!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
					(!(alTruthy(xaAirVHasAttrP(at, "wproof-body")))) &&
					(xaListLen(xaAirFnRets(fn)) == 1) &&
					(nb >= 1))
			},
		)
		k0 := func() any { if alTruthy(ok) { return xaAirR17rpFnK(blks, 0, nb, xaAirR17rpPmap(ps, 0, map[any]any{}), -1) }; return -1 }()
		k := func() any {
			if ((k0 >= 0) &&
				(k0 < xaListLen(ps)) &&
				alTruthy(xaAirR17rpB0InvP(
					blks,
					0,
					nb,
					alStr(xaAirBlkName(alVecRef(blks, 0))),
					k0,
					xaAirVParamName(nth(k0, ps)),
				))) {
				return k0
			} else {
				return -1
			}
		}()
		return xaAirR17rpScanFns(
			alTail(fns),
			func() any { if (k >= 0) { return alPut(m, alStr(xaAirFnName(fn)), k) }; return m }(),
		)
	}
}

// local
func xaAirR17rpSubIv(iv []any, i int64, n int64, rpM any, vt any, sm any) any {
	if (i >= n) {
		return sm
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alHas(rpM, alStr(xaAirVOpArg1(alHead(as))))) {
			k := alGet(rpM, alStr(xaAirVOpArg1(alHead(as))))
			cargs := alTail(as)
			a := func() any { if (k < xaListLen(cargs)) { return nth(k, cargs) }; return nil }()
			dnm := xaAirVDstName(alHead(ds))
			dty := alStr(nth(1, alHead(ds)))
			if ((!(a == nil)) &&
				alEq(xaAirVOpTag(a), alSym("var")) &&
				alTruthy(func() any {
					v := xaAirVOpArg1(a)
					dfs := xaAirVValFacts(dnm, vt)
					vfs := xaAirVValFacts(v, vt)
					return alAnd(
						(!(alEqual(v, dnm))),
						func() any {
							return alAnd(
								alEqual(alStr(xaAirVOpType(a, vt)), dty),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasFactP(vfs, "unique")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasFactP(dfs, "unique")))),
												func() any {
													return xaAirR17ipFactsCoverP(dfs, vfs)
												},
											)
										},
									)
								},
							)
						},
					)
				}())) {
				return xaAirR17rpSubIv(iv, alWrap((i + 1)), n, rpM, vt, alPut(sm, dnm, a))
			} else {
				return xaAirR17rpSubIv(iv, alWrap((i + 1)), n, rpM, vt, sm)
			}
		} else {
			return xaAirR17rpSubIv(iv, alWrap((i + 1)), n, rpM, vt, sm)
		}
	}
}

// local
func xaAirR17rpSubBlks(blks []any, b int64, nb int64, rpM any, vt any, sm any) any {
	if (b >= nb) {
		return sm
	} else {
		iv := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirR17rpSubBlks(
			blks,
			alWrap((b + 1)),
			nb,
			rpM,
			vt,
			xaAirR17rpSubIv(iv, 0, alLen(iv), rpM, vt, sm),
		)
	}
}

// local
func xaAirR17rpApplyFns(fns any, rpM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		sm0 := func() any { if alTruthy(xaAirOptLoopEnabledP(fn)) { return xaAirR17rpSubBlks(blks, 0, nb, rpM, xaAirFnValtbl(fn), map[any]any{}) }; return map[any]any{} }()
		n0 := alLen(sm0)
		sm := func() any { if (n0 == 0) { return sm0 }; return xaAirR2mFlatten(mapKeys(sm0), sm0, alWrap((n0 + 2)), map[any]any{}) }()
		fn1 := func() any { if ((sm == nil) || (alLen(sm) == 0)) { return fn }; return xaAirOptR17InvBparamFn(xaAirOptRebuildFn(fn, xaAirOptApplySubstBlks(blks, 0, nb, sm, nil))) }()
		return xaAirR17rpApplyFns(alTail(fns), rpM, alCons(fn1, acc))
	}
}

// Substitute uses of `d = (call g a0..ak..)` with `a_k` for no-alloc `sv-nomv` leaves always returning invariant param `k`.
func xaAirOptR17RetParamFns(fns any) any {
	rpM := xaAirR17rpScanFns(fns, map[any]any{})
	if (alLen(rpM) == 0) {
		return fns
	} else {
		return xaAirR17rpApplyFns(fns, rpM, nil)
	}
}

