// [Alien pure view (go) | 100 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Write tagged nil into RA-scheduled dead GC slots before arena exit so stale arena pointers are not evacuated.
func xaBeX64EmitScrubList(locs any, fr any, st any) any {
	if (locs == nil) {
		return st
	} else {
		xloc := xaBeX64ResolveLoc(alHead(locs), fr)
		return xaBeX64EmitScrubList(
			alTail(locs),
			fr,
			xaBeX64StoreConstXloc(xloc, []any{alSym("imm-nil")}, nil, nil, st),
		)
	}
}

// Look up the list of GC locations to scrub at a given arena-exit instruction position.
func xaBeX64FindScrubLocs(aePos any, plan any) any {
	if (plan == nil) {
		return nil
	} else if (nth(0, alHead(plan)) == aePos) {
		return nth(1, alHead(plan))
	} else {
		return xaBeX64FindScrubLocs(aePos, alTail(plan))
	}
}

// Mark every GC slot index whose interval spans linear position `t-pos` into `live-m`.
// local
func xaBeX64LiveGcAtIvs(ivs any, tPos any, locMap any, liveM any) any {
	if (ivs == nil) {
		return liveM
	} else {
		iv := alHead(ivs)
		s := alVecRef(iv, 2)
		e := alVecRef(iv, 3)
		if ((s <= tPos) && (e >= tPos)) {
			loc := alGet(locMap, alVecRef(iv, 0))
			if alTruthy(xaAirRaGcSlotP(loc)) {
				return xaBeX64LiveGcAtIvs(alTail(ivs), tPos, locMap, alPut(liveM, nth(1, loc), true))
			} else {
				return xaBeX64LiveGcAtIvs(alTail(ivs), tPos, locMap, liveM)
			}
		} else {
			return xaBeX64LiveGcAtIvs(alTail(ivs), tPos, locMap, liveM)
		}
	}
}

// Mark every GC slot index assigned to a target block parameter of `dblk` into `live-m`.
// local
func xaBeX64LiveGcBparams(bparams any, vmap any, locMap any, liveM any) any {
	if (bparams == nil) {
		return liveM
	} else {
		vid := xaAirRaVmapGet(vmap, xaAirVParamName(alHead(bparams)))
		loc := func() any { if (vid == nil) { return nil }; return alGet(locMap, vid) }()
		if alTruthy(xaAirRaGcSlotP(loc)) {
			return xaBeX64LiveGcBparams(alTail(bparams), vmap, locMap, alPut(liveM, nth(1, loc), true))
		} else {
			return xaBeX64LiveGcBparams(alTail(bparams), vmap, locMap, liveM)
		}
	}
}

// Collect dead `(gc-slot k)` locations for `k` in `[k-lo, k-hi)` that were written in the loop (`written-m`) and dead at entry (`live-m`).
// local
func xaBeX64CollectDeadGc(k any, kHi any, liveM any, writtenM any, acc any) any {
	if (k >= kHi) {
		return reverse(acc)
	} else {
		return xaBeX64CollectDeadGc(
			alWrap((k + 1)),
			kHi,
			liveM,
			writtenM,
			func() any { if (alHas(writtenM, k) && (!(alHas(liveM, k)))) { return alCons([]any{alSym("gc-slot"), k}, acc) }; return acc }(),
		)
	}
}

// Return true when any block-reference operand (or switch case arm, resolved through `bjoin-m`) targets `tgt-name`.
// local
func xaBeX64ArgsHitBlkP(args any, tgtName any, bjoinM any) any {
	if (!pairp(args)) {
		return nil
	} else {
		a := alHead(args)
		tg := func() any { if (pairp(a) || vecp(a)) { return xaAirVOpTag(a) }; return nil }()
		br0 := func() any {
			if alEq(tg, alSym("blk-ref")) {
				return a
			} else if (alEq(tg, alSym("sw-arm")) &&
				(pairp(xaAirVOpArg2(a)) || vecp(xaAirVOpArg2(a))) &&
				alEq(xaAirVOpTag(xaAirVOpArg2(a)), alSym("blk-ref"))) {
				return xaAirVOpArg2(a)
			} else {
				return nil
			}
		}()
		br1 := func() any { if ((br0 == nil) || (bjoinM == nil)) { return br0 }; return xaBeX64ResolveBref(br0, bjoinM, 6) }()
		if ((!(br1 == nil)) && alEqual(xaAirVOpArg1(br1), tgtName)) {
			return true
		} else {
			return xaBeX64ArgsHitBlkP(alTail(args), tgtName, bjoinM)
		}
	}
}

// Find the maximum linear end position among backedge source blocks (`start >= t-pos`) branching to `tgt-name`.
// local
func xaBeX64LoopMaxEnd(blks any, idx any, nblks any, tgtName any, tPos any, blkSpans any, bjoinM any, best any) any {
	if (idx >= nblks) {
		return best
	} else {
		blk := xaAirVBlkAt(blks, idx)
		sp := alGet(blkSpans, idx)
		tm := xaAirBlkTerm(blk)
		best1 := func() any {
			if (pairp(sp) &&
				(!(tm == nil)) &&
				(alHead(sp) >= tPos) &&
				(alTail(sp) > best) &&
				alTruthy(xaBeX64ArgsHitBlkP(xaAirTermArgs(tm), tgtName, bjoinM))) {
				return alTail(sp)
			} else {
				return best
			}
		}()
		return xaBeX64LoopMaxEnd(blks, alWrap((idx + 1)), nblks, tgtName, tPos, blkSpans, bjoinM, best1)
	}
}

// Return true when any GC safepoint position in `sps` falls within `[lo, hi)`.
// local
func xaBeX64HasSpInRangeP(sps any, lo any, hi any) any {
	if (!pairp(sps)) {
		return nil
	} else if (alHead(sps) >= hi) {
		return nil
	} else if (alHead(sps) >= lo) {
		return true
	} else {
		return xaBeX64HasSpInRangeP(alTail(sps), lo, hi)
	}
}

// Return true when `valtbl` proves vreg `nm` can only hold a non-pointer immediate (`fix`, `bool`, or `nil`).
// local
func xaBeX64ValImmP(nm any, valtbl any) any {
	ent := xaAirVValEntry(nm, valtbl)
	if (ent == nil) {
		return nil
	} else {
		fs := nth(2, ent)
		return alOr(
			xaAirVHasFactP(fs, "fix"),
			func() any {
				return alOr(xaAirVHasFactP(fs, "bool"), func() any { return xaAirVHasFactP(fs, "nil") })
			},
		)
	}
}

// Return true when runtime helper `rtn` always returns a boxed non-pointer immediate `val` (fixnum, bool, or nil).
// local
func xaBeX64RtImmRetP(rtn any) any {
	return (alEqual(rtn, "rt_b_bytes_scan_atom") ||
		alEqual(rtn, "rt_b_bytes_skip_ws") ||
		alEqual(rtn, "rt_b_bytes_find_byte") ||
		alEqual(rtn, "rt_b_bytes_find_byte_in") ||
		alEqual(rtn, "rt_b_bytes_find_html_special") ||
		alEqual(rtn, "rt_b_equal") ||
		alEqual(rtn, "rt_b_len"))
}

// Return true when AIR-L instruction `ins` unconditionally produces a boxed non-pointer immediate `val` (61-bit fixnum/bool/nil).
// local
func xaBeX64InstImmValP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if alEqual(op, "l.fix.word") {
		return true
	} else if alEqual(op, "h.const") {
		return alAnd(
			pairp(args),
			func() any {
				return func() any {
					tg := xaAirVOpTag(alHead(args))
					return alOr(
						alEq(tg, alSym("imm-bool")),
						func() any {
							return alOr(
								alEq(tg, alSym("imm-nil")),
								func() any {
									return alAnd(
										alEq(tg, alSym("imm-i")),
										func() any {
											return func() any {
												k := xaAirVOpArg1(alHead(args))
												return alAnd(
													numberp(k),
													func() any {
														return alAnd((!f64p(k)), func() any { return xaBeX64FixnumFits(k) })
													},
												)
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
	} else if alEqual(op, "call.rt") {
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
					func() any {
						return xaBeX64RtImmRetP(alStr(xaAirVOpArg1(alHead(args))))
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Seed `name -> t` for single-dst `val` instructions in `insts[i..n)` guaranteed to produce an immediate `val`.
// local
func xaBeX64ImmSeedInsts(insts any, i int64, n int64, nmM any) any {
	if (i >= n) {
		return nmM
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		m1 := func() any {
			if (pairp(ds) &&
				(alTail(ds) == nil) &&
				alEqual(alStr(xaAirVParamType(alHead(ds))), "val") &&
				alTruthy(xaBeX64InstImmValP(ins))) {
				return alPut(nmM, xaAirVDstName(alHead(ds)), true)
			} else {
				return nmM
			}
		}()
		return xaBeX64ImmSeedInsts(insts, alWrap((i + 1)), n, m1)
	}
}

// Seed `name -> t` from instruction producers across `blks[b..nb)`.
// local
func xaBeX64ImmSeedBlks(blks any, b int64, nb int64, nmM any) any {
	if (b >= nb) {
		return nmM
	} else {
		is := xaAirBlkInsts(xaAirVBlkAt(blks, b))
		return xaBeX64ImmSeedBlks(blks, alWrap((b + 1)), nb, xaBeX64ImmSeedInsts(is, 0, alLen(is), nmM))
	}
}

// Return true when operand `op` is a known non-pointer immediate `val` (61-bit fixnum, bool, nil, or in `nm-m`).
func xaBeX64ImmOpP(op any, nmM any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		return alHas(nmM, xaAirVOpArg1(op))
	} else if (alEq(tg, alSym("imm-bool")) || alEq(tg, alSym("imm-nil"))) {
		return true
	} else if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(op)
		return alAnd(
			numberp(k),
			func() any {
				return alAnd((!f64p(k)), func() any { return xaBeX64FixnumFits(k) })
			},
		)
	} else {
		return nil
	}
}

// Record incoming edge operands of `bref` against block `blk`'s params: mark `bad-m` for any non-immediate arg and `seen-m` for seen params.
// local
func xaBeX64ImmEdgePs(ps any, ops any, nmM any, seenM any, badM any) any {
	if ((ps == nil) || (ops == nil)) {
		return alCons(seenM, badM)
	} else {
		pnm := xaAirVParamName(alHead(ps))
		ok := xaBeX64ImmOpP(alHead(ops), nmM)
		return xaBeX64ImmEdgePs(
			alTail(ps),
			alTail(ops),
			nmM,
			alPut(seenM, pnm, true),
			func() any { if alTruthy(ok) { return badM }; return alPut(badM, pnm, true) }(),
		)
	}
}

// Scan terminator args `targs` for block references and update `(seen-m . bad-m)`.
// local
func xaBeX64ImmTargs(targs any, blks any, blkidx any, nmM any, seenM any, badM any) any {
	if (!pairp(targs)) {
		return alCons(seenM, badM)
	} else {
		a := alHead(targs)
		tg := func() any { if (pairp(a) || vecp(a)) { return xaAirVOpTag(a) }; return nil }()
		br := func() any {
			if alEq(tg, alSym("blk-ref")) {
				return a
			} else if ((alEq(tg, alSym("sw-arm")) || alEq(tg, alSym("case"))) &&
				(pairp(xaAirVOpArg2(a)) || vecp(xaAirVOpArg2(a))) &&
				alEq(xaAirVOpTag(xaAirVOpArg2(a)), alSym("blk-ref"))) {
				return xaAirVOpArg2(a)
			} else {
				return nil
			}
		}()
		sb := func() any {
			if (br == nil) {
				return alCons(seenM, badM)
			} else {
				bid := alGet(blkidx, xaAirVOpArg1(br))
				if (bid == nil) {
					return alCons(seenM, badM)
				} else {
					return xaBeX64ImmEdgePs(xaAirBlkParams(xaAirVBlkAt(blks, bid)), xaAirVOpArg2(br), nmM, seenM, badM)
				}
			}
		}()
		return xaBeX64ImmTargs(alTail(targs), blks, blkidx, nmM, alHead(sb), alTail(sb))
	}
}

// Scan all terminators in `blks[b..nb)` to build `(seen-m . bad-m)` for block-param immediate propagation.
// local
func xaBeX64ImmScanEdges(blks any, b int64, nb int64, blkidx any, nmM any, seenM any, badM any) any {
	if (b >= nb) {
		return alCons(seenM, badM)
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, b))
		sb := func() any { if (tm == nil) { return alCons(seenM, badM) }; return xaBeX64ImmTargs(xaAirTermArgs(tm), blks, blkidx, nmM, seenM, badM) }()
		return xaBeX64ImmScanEdges(blks, alWrap((b + 1)), nb, blkidx, nmM, alHead(sb), alTail(sb))
	}
}

// Promote `val` block params in `ps` that have >=1 incoming edge (`seen-m`) and zero non-imm edges (`bad-m`) into `nm-m`.
// local
func xaBeX64ImmPromPs(ps any, seenM any, badM any, nmM any, chg any) any {
	if (ps == nil) {
		return alCons(nmM, chg)
	} else {
		p := alHead(ps)
		pnm := xaAirVParamName(p)
		add := (alEqual(alStr(xaAirVParamType(p)), "val") &&
			(!(alHas(nmM, pnm))) &&
			alHas(seenM, pnm) &&
			(!(alHas(badM, pnm))))
		return xaBeX64ImmPromPs(
			alTail(ps),
			seenM,
			badM,
			func() any { if alTruthy(add) { return alPut(nmM, pnm, true) }; return nmM }(),
			alOr(chg, func() any { return add }),
		)
	}
}

// Promote eligible non-entry non-handler block params across `blks[b..nb)`.
// local
func xaBeX64ImmPromBlks(blks any, b int64, nb int64, seenM any, badM any, nmM any, chg any) any {
	if (b >= nb) {
		return alCons(nmM, chg)
	} else {
		blk := xaAirVBlkAt(blks, b)
		r := func() any { if ((b == 0) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) { return alCons(nmM, chg) }; return xaBeX64ImmPromPs(xaAirBlkParams(blk), seenM, badM, nmM, chg) }()
		return xaBeX64ImmPromBlks(blks, alWrap((b + 1)), nb, seenM, badM, alHead(r), alTail(r))
	}
}

// Bounded fixpoint propagating non-pointer immediate `val` proofs into merge block parameters.
// local
func xaBeX64ImmPropLoop(blks any, nb int64, blkidx any, nmM any, fuel int64) any {
	if (fuel <= 0) {
		return nmM
	} else {
		sb := xaBeX64ImmScanEdges(blks, 0, nb, blkidx, nmM, map[any]any{}, map[any]any{})
		pr := xaBeX64ImmPromBlks(blks, 1, nb, alHead(sb), alTail(sb), nmM, nil)
		if alTruthy(alTail(pr)) {
			return xaBeX64ImmPropLoop(blks, nb, blkidx, alHead(pr), alWrap((fuel - 1)))
		} else {
			return alHead(pr)
		}
	}
}

// Seed `name -> t` from `valtbl` facts across `ks`.
// local
func xaBeX64ImmSeedVt(ks any, valtbl any, nmM any) any {
	if (ks == nil) {
		return nmM
	} else {
		nm := alHead(ks)
		return xaBeX64ImmSeedVt(
			alTail(ks),
			valtbl,
			func() any { if alTruthy(xaBeX64ValImmP(nm, valtbl)) { return alPut(nmM, nm, true) }; return nmM }(),
		)
	}
}

// Mark any `vid` that has at least one coalesced SSA name in `ks` NOT proven immediate (`nm-m`) into `bad-v`.
// local
func xaBeX64ImmBadVids(ks any, nmM any, vmap any, badV any) any {
	if (ks == nil) {
		return badV
	} else {
		nm := alHead(ks)
		b1 := func() any {
			if alHas(nmM, nm) {
				return badV
			} else {
				vid := xaAirRaVmapGet(vmap, nm)
				if (vid == nil) {
					return badV
				} else {
					return alPut(badV, vid, true)
				}
			}
		}()
		return xaBeX64ImmBadVids(alTail(ks), nmM, vmap, b1)
	}
}

// Convert `name -> t` map `nm-m` into `vid -> t` via `vmap`, excluding any `vid` in `bad-v` (coalesced with a non-imm name).
// local
func xaBeX64ImmToVids(ks any, vmap any, badV any, m any) any {
	if (ks == nil) {
		return m
	} else {
		vid := xaAirRaVmapGet(vmap, alHead(ks))
		return xaBeX64ImmToVids(
			alTail(ks),
			vmap,
			badV,
			func() any { if ((vid == nil) || alHas(badV, vid)) { return m }; return alPut(m, vid, true) }(),
		)
	}
}

// Build `vid -> t` for all `val` vregs in `air-fn` where EVERY SSA name mapped to `vid` is a proven immediate (`fix`/`bool`/`nil`).
// local
func xaBeX64ImmVidMap(airFn any, vmap any) any {
	valtbl := xaAirFnValtbl(airFn)
	valord := xaAirFnValord(airFn)
	blks := xaAirFnBlocks(airFn)
	nb := xaAirVNblks(blks)
	m0 := xaBeX64ImmSeedVt(valord, valtbl, map[any]any{})
	m1 := xaBeX64ImmSeedBlks(blks, 0, nb, m0)
	m2 := xaBeX64ImmPropLoop(blks, nb, xaAirFnBlkidx(airFn), m1, 4)
	bad0 := xaBeX64ImmBadVids(valord, m2, vmap, map[any]any{})
	bad1 := xaBeX64ImmBadVids(mapKeys(valtbl), m2, vmap, bad0)
	bad2 := xaBeX64ImmBadVids(mapKeys(vmap), m2, vmap, bad1)
	return xaBeX64ImmToVids(mapKeys(m2), vmap, bad2, map[any]any{})
}

// Mark every physical `(gc-slot k)` that is assigned ANY interval across the entire function not proven immediate in `imm-m`.
// A slot absent from `nonimm-slot-m` is initialized to `nil` at entry and can only ever receive immediate values anywhere in the function.
// local
func xaBeX64NonimmGcSlots(ivs any, locMap any, immM any, nonimmM any) any {
	if (ivs == nil) {
		return nonimmM
	} else {
		vid := alVecRef(alHead(ivs), 0)
		loc := alGet(locMap, vid)
		m1 := func() any { if (alTruthy(xaAirRaGcSlotP(loc)) && (!(alHas(immM, vid)))) { return alPut(nonimmM, nth(1, loc), true) }; return nonimmM }()
		return xaBeX64NonimmGcSlots(alTail(ivs), locMap, immM, m1)
	}
}

// Mark every physical `(gc-slot k)` written inside `(lo, hi]` that may ever hold a heap pointer (`nonimm-slot-m`) into `wr-m`.
// local
func xaBeX64WrittenGcInLoop(ivs any, lo any, hi any, locMap any, nonimmSlotM any, wrM any) any {
	if (ivs == nil) {
		return wrM
	} else {
		iv := alHead(ivs)
		vid := alVecRef(iv, 0)
		s := alVecRef(iv, 2)
		if ((s > lo) && (s <= hi)) {
			loc := alGet(locMap, vid)
			if (alTruthy(xaAirRaGcSlotP(loc)) && alHas(nonimmSlotM, nth(1, loc))) {
				return xaBeX64WrittenGcInLoop(alTail(ivs), lo, hi, locMap, nonimmSlotM, alPut(wrM, nth(1, loc), true))
			} else {
				return xaBeX64WrittenGcInLoop(alTail(ivs), lo, hi, locMap, nonimmSlotM, wrM)
			}
		} else {
			return xaBeX64WrittenGcInLoop(alTail(ivs), lo, hi, locMap, nonimmSlotM, wrM)
		}
	}
}

// Return dead `(gc-slot k)` locations (excluding callee-saved root slots) to scrub on an edge into a `"loop-header"` block,
// ONLY when full RA ran (`mode != 'fast`) and `[t-pos, loop-end)` has a GC safepoint and writes to a GC slot that may hold a heap pointer.
func xaBeX64BackedgeScrubLocs(bref any, airFn any, ctx any) any {
	fr := alAt(ctx, 4)
	raRes := alAt(ctx, 5)
	nGc := xaBeX64FrNGcRa(fr)
	kRoots := xaListLen(xaBeX64FrSavedRoots(fr))
	if ((!alTruthy(xaBeX64FrCountedP(fr))) ||
		(nGc <= kRoots) ||
		alEq(xaAirRaResMode(raRes), alSym("fast"))) {
		return nil
	} else {
		tgtName := xaAirVOpArg1(bref)
		dstBid := alGet(alAt(ctx, 7), tgtName)
		blks := xaAirFnBlocks(airFn)
		dblk := xaAirVBlkAt(blks, dstBid)
		battrs := xaAirBlkAttrs(dblk)
		if (!(pairp(battrs) && alTruthy(xaAirVHasAttrP(battrs, "loop-header")))) {
			return nil
		} else {
			ivinfo := xaAirRaResIvinfo(raRes)
			blkSpans := func() any { if (ivinfo == nil) { return nil }; return xaAirRaIvinfoBlkSpans(ivinfo) }()
			sp := func() any { if (blkSpans == nil) { return nil }; return alGet(blkSpans, dstBid) }()
			if (sp == nil) {
				return nil
			} else {
				tPos := alHead(sp)
				bjoinM := func() any { if (alLen(ctx) > 9) { return alAt(ctx, 9) }; return nil }()
				loopEnd := xaBeX64LoopMaxEnd(blks, 0, xaAirVNblks(blks), tgtName, tPos, blkSpans, bjoinM, alTail(sp))
				if (!(alTruthy(xaBeX64HasSpInRangeP(xaAirRaIvinfoSafepoints(ivinfo), tPos, loopEnd)) ||
					alTruthy(xaBeX64HasSpInRangeP(xaAirRaIvinfoCsps(ivinfo), tPos, loopEnd)))) {
					return nil
				} else {
					ivs := xaAirRaIvinfoIvs(ivinfo)
					locMap := alAt(ctx, 2)
					immM := xaBeX64ImmVidMap(airFn, alAt(ctx, 3))
					nonimmM := xaBeX64NonimmGcSlots(ivs, locMap, immM, map[any]any{})
					wrM := xaBeX64WrittenGcInLoop(ivs, tPos, loopEnd, locMap, nonimmM, map[any]any{})
					if (alLen(wrM) == 0) {
						return nil
					} else {
						live0 := xaBeX64LiveGcAtIvs(ivs, tPos, locMap, map[any]any{})
						live1 := xaBeX64LiveGcBparams(xaAirBlkParams(dblk), alAt(ctx, 3), locMap, live0)
						return xaBeX64CollectDeadGc(kRoots, nGc, live1, wrM, nil)
					}
				}
			}
		}
	}
}

// Copy evacuated multi-value results out of GC staging slots into h.arena.exit destinations.
func xaBeX64MoveStageToDsts(dsts any, idx any, argc any, fr any, locMap any, vmap any, st any) any {
	if (dsts == nil) {
		return st
	} else {
		d := alHead(dsts)
		xloc := xaBeX64VregLoc(xaAirVDstName(d), locMap, vmap, fr)
		st1 := func() any { if (idx < argc) { return xaBeX64MovXloc(xloc, alCons(alSym("mem"), xaBeX64StageSlotOff(fr, idx)), fr, st) }; return xaBeX64StoreConstXloc(xloc, []any{alSym("imm-nil")}, nil, nil, st) }()
		return xaBeX64MoveStageToDsts(alTail(dsts), alWrap((idx + 1)), argc, fr, locMap, vmap, st1)
	}
}

// Lower h.arena.exit: scrub dead arena refs and call rt_arena_exit (single) or stage + rt_arena_exit_mv (multi).
func xaBeX64EmitArenaExit(dsts any, args any, ipos any, raRes any, locMap any, vmap any, fr any, dataMap any, st any) any {
	nd := xaListLen(dsts)
	slocs := xaBeX64FindScrubLocs(ipos, xaAirRaResScrubPlan(raRes))
	if (nd <= 1) {
		st1 := func() any { if pairp(args) { return xaBeX64LoadOpGpr(alHead(args), 7, locMap, vmap, fr, nil, dataMap, st) }; return xaBeX64Emit([]any{4, 7, 7}, st) }()
		st2 := xaBeX64EmitScrubList(slocs, fr, st1)
		st3 := func() any {
			__th_1 := st2
			__th_2 := xaBeX64Emit([]any{4, 11, 0}, __th_1)
			__th_3 := xaBeX64Emit([]any{71, 224, 11}, __th_2)
			return xaBeX64Emit([]any{9, "rt_arena_exit"}, __th_3)
		}()
		if (nd == 1) {
			return xaBeX64StoreGpr(xaBeX64VregLoc(xaAirVDstName(alHead(dsts)), locMap, vmap, fr), 0, st3)
		} else {
			return st3
		}
	} else {
		argc := xaListLen(args)
		__th_1 := st
		__th_2 := xaBeX64StageArgsLoop(args, 0, xaBeX64FrStageStart(fr), locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64EmitScrubList(slocs, fr, __th_2)
		__th_4 := xaBeX64Emit([]any{9, "rt_arena_exit_mv"}, __th_3)
		__th_5 := xaBeX64MoveStageToDsts(dsts, 0, argc, fr, locMap, vmap, __th_4)
		return xaBeX64ScrubStageSlots(argc, fr, __th_5)
	}
}

// Lower h.catch.enter: push a 32-byte catch frame (prev, rbp, rsp, handler-rip) onto the
// thread-context catch stack (gs:[208]) with overflow trap to rt_err_catch_depth.
func xaBeX64EmitCatchEnter(args any, blkLblMap any, bmap any, st any) any {
	bref := alHead(args)
	hbid := alGet(bmap, xaAirVOpArg1(bref))
	hlbl := xaBeX64BlockLabel(blkLblMap, hbid)
	lzR := xaBeX64NewLbl(".Lctz_", st)
	lzer := alHead(lzR)
	lpR := xaBeX64NewLbl(".Lctp_", alTail(lzR))
	lpush := alHead(lpR)
	leR := xaBeX64NewLbl(".Lcte_", alTail(lpR))
	lerr := alHead(leR)
	__th_1 := alTail(leR)
	__th_2 := xaBeX64Emit([]any{70, 10, 208}, __th_1)
	__th_3 := xaBeX64Emit([]any{10, 10, 0}, __th_2)
	__th_4 := xaBeX64Emit([]any{5, "e", lzer}, __th_3)
	__th_5 := xaBeX64Emit([]any{14, 11, 10, 32}, __th_4)
	__th_6 := xaBeX64Emit([]any{70, 0, 0}, __th_5)
	__th_7 := xaBeX64Emit([]any{11, 0, 63392}, __th_6)
	__th_8 := xaBeX64Emit([]any{22, 11, 0}, __th_7)
	__th_9 := xaBeX64Emit([]any{5, "ae", lerr}, __th_8)
	__th_10 := xaBeX64EmitCold([]any{0, lerr}, __th_9)
	__th_11 := xaBeX64EmitCold([]any{9, "rt_err_catch_depth"}, __th_10)
	__th_12 := xaBeX64EmitCold([]any{75}, __th_11)
	__th_13 := xaBeX64Emit([]any{7, lpush}, __th_12)
	__th_14 := xaBeX64Emit([]any{0, lzer}, __th_13)
	__th_15 := xaBeX64Emit([]any{70, 11, 0}, __th_14)
	__th_16 := xaBeX64Emit([]any{11, 11, 8704}, __th_15)
	__th_17 := xaBeX64Emit([]any{0, lpush}, __th_16)
	__th_18 := xaBeX64Emit([]any{3, 11, 0, 10}, __th_17)
	__th_19 := xaBeX64Emit([]any{3, 11, 8, 5}, __th_18)
	__th_20 := xaBeX64Emit([]any{3, 11, 16, 4}, __th_19)
	__th_21 := xaBeX64Emit([]any{15, 0, hlbl}, __th_20)
	__th_22 := xaBeX64Emit([]any{3, 11, 24, 0}, __th_21)
	__th_23 := xaBeX64Emit([]any{71, 208, 11}, __th_22)
	__th_24 := xaBeX64Emit([]any{163, 0, 0}, __th_23)
	__th_25 := xaBeX64Emit([]any{163, 10, 10}, __th_24)
	return xaBeX64Emit([]any{163, 11, 11}, __th_25)
}

// Lower l.clz via `bsr` + `xor 63` with an explicit zero branch returning 64 (baseline x86-64, no LZCNT required).
func xaBeX64EmitClzClean(dstXloc any, opA any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeX64OpGprId(dstXloc)
	rD := func() any { if (dg >= 0) { return dg }; return 11 }()
	ag := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
	srcR := func() any { if ((ag >= 0) && (!(ag == rD))) { return ag }; return 11 }()
	lzeroR := xaBeX64NewLbl(".Lclz0_", st)
	lzero := alHead(lzeroR)
	ldnR := xaBeX64NewLbl(".Lclzd_", alTail(lzeroR))
	ldn := alHead(ldnR)
	st0 := func() any { if (srcR == ag) { return alTail(ldnR) }; return xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, alTail(ldnR)) }()
	if ((!(rD == 11)) && (!(srcR == 11))) {
		__th_1 := st0
		__th_2 := xaBeX64Emit([]any{4, 11, 127}, __th_1)
		__th_3 := xaBeX64Emit([]any{139, rD, srcR}, __th_2)
		__th_4 := xaBeX64Emit([]any{76, "e", rD, 11}, __th_3)
		__th_5 := xaBeX64Emit([]any{33, rD, 63}, __th_4)
		return xaBeX64StoreGpr(dstXloc, rD, __th_5)
	} else if (!(rD == 11)) {
		__th_1 := st0
		__th_2 := xaBeX64Emit([]any{4, rD, 127}, __th_1)
		__th_3 := xaBeX64Emit([]any{139, 11, 11}, __th_2)
		__th_4 := xaBeX64Emit([]any{76, "ne", rD, 11}, __th_3)
		__th_5 := xaBeX64Emit([]any{33, rD, 63}, __th_4)
		return xaBeX64StoreGpr(dstXloc, rD, __th_5)
	} else {
		__th_1 := st0
		__th_2 := xaBeX64Emit([]any{28, srcR, srcR}, __th_1)
		__th_3 := xaBeX64Emit([]any{5, "e", lzero}, __th_2)
		__th_4 := xaBeX64Emit([]any{139, rD, srcR}, __th_3)
		__th_5 := xaBeX64Emit([]any{33, rD, 63}, __th_4)
		__th_6 := xaBeX64Emit([]any{7, ldn}, __th_5)
		__th_7 := xaBeX64Emit([]any{0, lzero}, __th_6)
		__th_8 := xaBeX64Emit([]any{4, rD, 64}, __th_7)
		__th_9 := xaBeX64Emit([]any{0, ldn}, __th_8)
		return xaBeX64StoreGpr(dstXloc, rD, __th_9)
	}
}

// Load an operand into an XMM register, pooling `imm-f` constants and narrowing to f32 via cvtsd2ss when ety is "f32".
func xaBeX64LoadOpXmmTyped(op any, ety any, xreg any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeX64LoadOpXmmPooled(op, ety, xreg, locMap, vmap, fr, dataMap, st)
}

// Encode AVX2 `vpcmpgtb ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 64 ModRM`) padded with a 3-byte NOP
// (`0F 1F 00`) as a positive 56-bit fixnum for opcode 46 (`quad-data`).
// local
func xaBeX64VpcmpgtbQ64(dst any, src1 any, src2 any) any {
	rb := func() any { if (dst >= 8) { return 0 }; return 1 }()
	bb := func() any { if (src2 >= 8) { return 0 }; return 1 }()
	b1 := (alWrap(alShl(rb, 7)) | (64 | (alWrap(alShl(bb, 5)) | 1)))
	b2 := (alWrap(alShl(alWrap((15 - src1)), 3)) | 5)
	modrm := (192 | (alWrap(alShl((dst & 7), 3)) | (src2 & 7)))
	lo := (196 | (alWrap(alShl(b1, 8)) | (alWrap(alShl(b2, 16)) | alWrap(alShl(100, 24)))))
	hi := (modrm | 2035456)
	return (lo | alWrap(alShl(hi, 32)))
}

// Encode AVX2 `vpcmpgtd ymm_dst, ymm_src1, ymm_src2` (3-byte VEX `C4 b1 b2 66 ModRM` + 3-byte NOP `0F 1F 00`).
// local
func xaBeX64VpcmpgtdQ64(dst any, src1 any, src2 any) any {
	rb := func() any { if (dst >= 8) { return 0 }; return 1 }()
	bb := func() any { if (src2 >= 8) { return 0 }; return 1 }()
	b1 := (alWrap(alShl(rb, 7)) | (64 | (alWrap(alShl(bb, 5)) | 1)))
	b2 := (alWrap(alShl(alWrap((15 - src1)), 3)) | 5)
	modrm := (192 | (alWrap(alShl((dst & 7), 3)) | (src2 & 7)))
	lo := (196 | (alWrap(alShl(b1, 8)) | (alWrap(alShl(b2, 16)) | alWrap(alShl(102, 24)))))
	hi := (modrm | 2035456)
	return (lo | alWrap(alShl(hi, 32)))
}

// Encode AVX `vmovmskps r32, ymm_src` (3-byte VEX `C4 b1 7C 50 ModRM` + 3-byte NOP `0F 1F 00`).
// local
func xaBeX64VmovmskpsQ64(dg any, sx any) any {
	rb := func() any { if (dg >= 8) { return 0 }; return 1 }()
	bb := func() any { if (sx >= 8) { return 0 }; return 1 }()
	b1 := (alWrap(alShl(rb, 7)) | (64 | (alWrap(alShl(bb, 5)) | 1)))
	modrm := (192 | (alWrap(alShl((dg & 7), 3)) | (sx & 7)))
	lo := (196 | (alWrap(alShl(b1, 8)) | (alWrap(alShl(124, 16)) | alWrap(alShl(80, 24)))))
	hi := (modrm | 2035456)
	return (lo | alWrap(alShl(hi, 32)))
}

// Encode AVX `vmovmskpd r32, ymm_src` (3-byte VEX `C4 b1 7D 50 ModRM` + 3-byte NOP `0F 1F 00`).
// local
func xaBeX64VmovmskpdQ64(dg any, sx any) any {
	rb := func() any { if (dg >= 8) { return 0 }; return 1 }()
	bb := func() any { if (sx >= 8) { return 0 }; return 1 }()
	b1 := (alWrap(alShl(rb, 7)) | (64 | (alWrap(alShl(bb, 5)) | 1)))
	modrm := (192 | (alWrap(alShl((dg & 7), 3)) | (sx & 7)))
	lo := (196 | (alWrap(alShl(b1, 8)) | (alWrap(alShl(125, 16)) | alWrap(alShl(80, 24)))))
	hi := (modrm | 2035456)
	return (lo | alWrap(alShl(hi, 32)))
}

// Encode AVX `vcmppd ymm_dst, ymm_src1, ymm_src2, imm` prefixed with canonical 2-byte NOP `66 90`
// with `imm` in `{0 (EQ_OQ), 1 (LT_OS)}` (< 8, so the 8-byte word fits strictly inside a positive 57-bit fixnum).
// local
func xaBeX64VcmppdQ64(dst any, src1 any, src2 any, imm any) any {
	rb := func() any { if (dst >= 8) { return 0 }; return 1 }()
	bb := func() any { if (src2 >= 8) { return 0 }; return 1 }()
	b1 := (alWrap(alShl(rb, 7)) | (64 | (alWrap(alShl(bb, 5)) | 1)))
	b2 := (alWrap(alShl(alWrap((15 - src1)), 3)) | 5)
	modrm := (192 | (alWrap(alShl((dst & 7), 3)) | (src2 & 7)))
	lo := (102 | (alWrap(alShl(144, 8)) | (alWrap(alShl(196, 16)) | alWrap(alShl(b1, 24)))))
	hi := (b2 | (alWrap(alShl(194, 8)) | (alWrap(alShl(modrm, 16)) | alWrap(alShl(imm, 24)))))
	return (lo | alWrap(alShl(hi, 32)))
}

// Float/SIMD binary op helper on XMM (dst = op-a op op-b; preserves operand order for NaN payload parity;
// `f32-cvt-p` promotes f32->f64->op->f32; `simd16-p` uses 128b save/restore).
func xaBeX64EmitXmmBinopEx(xxOp any, dstXloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any, ety any, f32CvtP any, simd16P any) any {
	dx := xaBeX64OpXmmId(dstXloc)
	bVarP := alEq(xaAirVOpTag(opB), alSym("var"))
	bXloc := func() any { if alTruthy(bVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }()
	aXloc := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }()
	bx := func() any { if alTruthy(bVarP) { return xaBeX64OpXmmId(bXloc) }; return -1 }()
	ax := func() any { if (aXloc == nil) { return -1 }; return xaBeX64OpXmmId(aXloc) }()
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	ldOp := func() any { if (alTruthy(simd16P) || alTruthy(xaBeX64FrHasSimd(fr))) { return 97 }; return 95 }()
	stOp := func() any { if (alTruthy(simd16P) || alTruthy(xaBeX64FrHasSimd(fr))) { return 98 }; return 96 }()
	immBF32 := (alEqual(ety, "f32") && (!alTruthy(bVarP)))
	rD := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, func() any { if (bx >= 0) { return []any{bx} }; return nil }()) }()
	st0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSaveOp(fr, stOp, tmp0, rD, st) }; return st }()
	if (alTruthy(f32CvtP) ||
		alTruthy(immBF32) ||
		((bx >= 0) && (bx == rD) && (!(alEqual(aXloc, bXloc))))) {
		t1 := xaBeX64PickXmmTemp(
			fr,
			[]any{
				rD,
				func() any { if (ax >= 0) { return ax }; return -1 }(),
				func() any { if (bx >= 0) { return bx }; return -1 }(),
			},
		)
		s1 := func() any {
			__th_1 := st0
			__th_2 := xaBeX64EmitXmmTmpSaveOp(fr, stOp, tmp1, t1, __th_1)
			__th_3 := xaBeX64LoadOpXmmTyped(opB, ety, t1, locMap, vmap, fr, dataMap, __th_2)
			return xaBeX64LoadOpXmmTyped(opA, ety, rD, locMap, vmap, fr, dataMap, __th_3)
		}()
		s2 := func() any {
			if alTruthy(f32CvtP) {
				__th_1 := s1
				__th_2 := xaBeX64Emit([]any{116, rD, rD}, __th_1)
				__th_3 := xaBeX64Emit([]any{116, t1, t1}, __th_2)
				__th_4 := xaBeX64Emit([]any{xxOp, rD, t1}, __th_3)
				return xaBeX64Emit([]any{117, rD, rD}, __th_4)
			} else {
				return xaBeX64Emit([]any{xxOp, rD, t1}, s1)
			}
		}()
		s3 := func() any {
			__th_1 := s2
			__th_2 := xaBeX64EmitXmmTmpRestOp(fr, ldOp, t1, tmp1, __th_1)
			return xaBeX64StoreXmm(dstXloc, rD, fr, __th_2)
		}()
		if (dx < 0) {
			return xaBeX64EmitXmmTmpRestOp(fr, ldOp, rD, tmp0, s3)
		} else {
			return s3
		}
	} else {
		st1 := xaBeX64LoadOpXmmTyped(opA, ety, rD, locMap, vmap, fr, dataMap, st0)
		st2 := func() any {
			if (bx >= 0) {
				return xaBeX64Emit([]any{xxOp, rD, bx}, st1)
			} else {
				t1 := xaBeX64PickXmmTemp(fr, []any{rD})
				__th_1 := st1
				__th_2 := xaBeX64EmitXmmTmpSaveOp(fr, stOp, tmp1, t1, __th_1)
				__th_3 := xaBeX64LoadOpXmmTyped(opB, ety, t1, locMap, vmap, fr, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{xxOp, rD, t1}, __th_3)
				return xaBeX64EmitXmmTmpRestOp(fr, ldOp, t1, tmp1, __th_4)
			}
		}()
		st3 := xaBeX64StoreXmm(dstXloc, rD, fr, st2)
		if (dx < 0) {
			return xaBeX64EmitXmmTmpRestOp(fr, ldOp, rD, tmp0, st3)
		} else {
			return st3
		}
	}
}

// Emit `ucomisd` (promoting f32 operands via cvtss2sd and swapping operands for lt/le/ugt/uge)
// without clobbering live XMM vregs, returning the normalized predicate.
func xaBeX64EmitFcmpFlags(args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasPred := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
	pred0 := func() any { if alTruthy(hasPred) { return stringDowncase(xaAirVOpArg1(alHead(args))) }; return "eq" }()
	pred := func() any {
		if alEqual(pred0, "==") {
			return "eq"
		} else if alEqual(pred0, "!=") {
			return "une"
		} else if alEqual(pred0, "<") {
			return "olt"
		} else if alEqual(pred0, "<=") {
			return "ole"
		} else if alEqual(pred0, ">") {
			return "ogt"
		} else if alEqual(pred0, ">=") {
			return "oge"
		} else {
			return pred0
		}
	}()
	rem := func() any { if alTruthy(hasPred) { return alTail(args) }; return args }()
	opA := nth(0, rem)
	opB := nth(1, rem)
	f32P := alOr(
		xaAirVTypeIsP(xaAirVOpType(opA, valtbl), "f32"),
		func() any {
			return xaAirVTypeIsP(xaAirVOpType(opB, valtbl), "f32")
		},
	)
	swapP := (alEqual(pred, "olt") ||
		alEqual(pred, "lt") ||
		alEqual(pred, "ole") ||
		alEqual(pred, "le") ||
		alEqual(pred, "ugt") ||
		alEqual(pred, "uge"))
	lhs := func() any { if alTruthy(swapP) { return opB }; return opA }()
	rhs := func() any { if alTruthy(swapP) { return opA }; return opB }()
	lx := func() any { if alEq(xaAirVOpTag(lhs), alSym("var")) { return xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(lhs), locMap, vmap, fr)) }; return -1 }()
	rx := func() any { if alEq(xaAirVOpTag(rhs), alSym("var")) { return xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(rhs), locMap, vmap, fr)) }; return -1 }()
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	needTl := alOr(f32P, func() any { return (lx < 0) })
	needTr := alOr(f32P, func() any { return (rx < 0) })
	tl := func() any { if (!alTruthy(needTl)) { return lx }; return xaBeX64PickXmmTemp(fr, func() any { if (rx >= 0) { return []any{rx} }; return nil }()) }()
	tr := func() any { if (!alTruthy(needTr)) { return rx }; return xaBeX64PickXmmTemp(fr, []any{tl, func() any { if (lx >= 0) { return lx }; return -1 }()}) }()
	s0 := func() any {
		if alTruthy(needTl) {
			__th_1 := st
			__th_2 := xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tl, __th_1)
			return xaBeX64LoadOpXmmTyped(
				lhs,
				func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
				tl,
				locMap,
				vmap,
				fr,
				dataMap,
				__th_2,
			)
		} else {
			return st
		}
	}()
	s0b := func() any { if alTruthy(f32P) { return xaBeX64Emit([]any{116, tl, tl}, s0) }; return s0 }()
	s1 := func() any {
		if alTruthy(needTr) {
			__th_1 := s0b
			__th_2 := xaBeX64EmitXmmTmpSave(fr, 5, tmp1, tr, __th_1)
			return xaBeX64LoadOpXmmTyped(
				rhs,
				func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
				tr,
				locMap,
				vmap,
				fr,
				dataMap,
				__th_2,
			)
		} else {
			return s0b
		}
	}()
	s1b := func() any { if alTruthy(f32P) { return xaBeX64Emit([]any{116, tr, tr}, s1) }; return s1 }()
	s2 := xaBeX64Emit([]any{91, tl, tr}, s1b)
	s3 := func() any { if alTruthy(needTr) { return xaBeX64EmitXmmTmpRest(fr, tr, 5, tmp1, s2) }; return s2 }()
	s4 := func() any { if alTruthy(needTl) { return xaBeX64EmitXmmTmpRest(fr, tl, 5, tmp0, s3) }; return s3 }()
	return alCons(pred, s4)
}

// Materialize an IEEE-754 floating-point comparison (ordered/unordered NaN semantics) to 0/1 in a GPR.
func xaBeX64EmitFcmp(dstXloc any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	res := xaBeX64EmitFcmpFlags(args, valtbl, locMap, vmap, fr, dataMap, st)
	pred := alHead(res)
	s4 := alTail(res)
	tmp0 := xaBeX64FrTmp0(fr)
	dg := xaBeX64OpGprId(dstXloc)
	t0 := func() any { if (dg < 0) { return xaBeX64PickGprTemp(nil) }; return -1 }()
	rd2 := func() any { if (dg >= 0) { return dg }; return t0 }()
	s5 := func() any { if (dg < 0) { return xaBeX64Emit([]any{3, 5, tmp0, rd2}, s4) }; return s4 }()
	s6 := func() any {
		if (alEqual(pred, "oeq") || alEqual(pred, "eq")) {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "e", rd2}, __th_1)
			__th_3 := xaBeX64Emit([]any{141, rd2}, __th_2)
			__th_4 := xaBeX64Emit([]any{4, 11, 0}, __th_3)
			return xaBeX64Emit([]any{76, "b", rd2, 11}, __th_4)
		} else if alEqual(pred, "ueq") {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "e", rd2}, __th_1)
			return xaBeX64Emit([]any{141, rd2}, __th_2)
		} else if alEqual(pred, "one") {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "ne", rd2}, __th_1)
			return xaBeX64Emit([]any{141, rd2}, __th_2)
		} else if (alEqual(pred, "une") || alEqual(pred, "ne")) {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "ne", rd2}, __th_1)
			__th_3 := xaBeX64Emit([]any{141, rd2}, __th_2)
			__th_4 := xaBeX64Emit([]any{4, 11, 1}, __th_3)
			return xaBeX64Emit([]any{76, "b", rd2, 11}, __th_4)
		} else if (alEqual(pred, "ult") || alEqual(pred, "ugt")) {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "b", rd2}, __th_1)
			return xaBeX64Emit([]any{141, rd2}, __th_2)
		} else if (alEqual(pred, "ule") || alEqual(pred, "uge")) {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "be", rd2}, __th_1)
			return xaBeX64Emit([]any{141, rd2}, __th_2)
		} else if alEqual(pred, "ord") {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "ae", rd2}, __th_1)
			__th_3 := xaBeX64Emit([]any{141, rd2}, __th_2)
			__th_4 := xaBeX64Emit([]any{4, 11, 1}, __th_3)
			return xaBeX64Emit([]any{76, "ne", rd2, 11}, __th_4)
		} else if alEqual(pred, "uno") {
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, "b", rd2}, __th_1)
			__th_3 := xaBeX64Emit([]any{141, rd2}, __th_2)
			__th_4 := xaBeX64Emit([]any{4, 11, 0}, __th_3)
			return xaBeX64Emit([]any{76, "ne", rd2, 11}, __th_4)
		} else {
			cc := func() any { if (alEqual(pred, "ole") || alEqual(pred, "le") || alEqual(pred, "oge") || alEqual(pred, "ge")) { return "ae" }; return "a" }()
			__th_1 := s5
			__th_2 := xaBeX64Emit([]any{140, cc, rd2}, __th_1)
			return xaBeX64Emit([]any{141, rd2}, __th_2)
		}
	}()
	if (dg >= 0) {
		return s6
	} else {
		__th_1 := s6
		__th_2 := xaBeX64StoreGpr(dstXloc, rd2, __th_1)
		return xaBeX64Emit([]any{2, rd2, 5, tmp0}, __th_2)
	}
}

// Emit a runtime CPUID feature-bit probe (preserving rbx, checking max leaf and optional
// OSXSAVE/XGETBV YMM state) returning 0/1.
func xaBeX64EmitCpuidBit(leaf any, subleaf any, regId any, mask any, needXgetbv any, d0Xloc any, fr any, st any) any {
	tmp0 := xaBeX64FrTmp0(fr)
	lfailR := xaBeX64NewLbl(".Lcpf_", st)
	lfail := alHead(lfailR)
	ldoneR := xaBeX64NewLbl(".Lcpd_", alTail(lfailR))
	ldone := alHead(ldoneR)
	isExt := (leaf >= 2147483648)
	st1 := func() any {
		__th_1 := alTail(ldoneR)
		__th_2 := xaBeX64Emit([]any{3, 5, tmp0, 3}, __th_1)
		__th_3 := xaBeX64Emit(
			[]any{4, 0, func() any { if alTruthy(isExt) { return 2147483648 }; return 0 }()},
			__th_2,
		)
		__th_4 := xaBeX64Emit([]any{103}, __th_3)
		__th_5 := xaBeX64Emit([]any{4, 11, leaf}, __th_4)
		__th_6 := xaBeX64Emit([]any{22, 0, 11}, __th_5)
		return xaBeX64Emit([]any{5, "b", lfail}, __th_6)
	}()
	st2 := func() any {
		if alTruthy(needXgetbv) {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{4, 0, 1}, __th_1)
			__th_3 := xaBeX64Emit([]any{103}, __th_2)
			__th_4 := xaBeX64Emit([]any{31, 1, 402653184}, __th_3)
			__th_5 := xaBeX64Emit([]any{10, 1, 402653184}, __th_4)
			__th_6 := xaBeX64Emit([]any{5, "ne", lfail}, __th_5)
			__th_7 := xaBeX64Emit([]any{27, 1, 1}, __th_6)
			__th_8 := xaBeX64Emit([]any{104}, __th_7)
			__th_9 := xaBeX64Emit([]any{31, 0, 6}, __th_8)
			__th_10 := xaBeX64Emit([]any{10, 0, 6}, __th_9)
			return xaBeX64Emit([]any{5, "ne", lfail}, __th_10)
		} else {
			return st1
		}
	}()
	st3 := func() any {
		__th_1 := st2
		__th_2 := xaBeX64Emit([]any{4, 0, leaf}, __th_1)
		__th_3 := xaBeX64Emit([]any{4, 1, subleaf}, __th_2)
		__th_4 := xaBeX64Emit([]any{103}, __th_3)
		__th_5 := xaBeX64Emit([]any{4, 11, mask}, __th_4)
		__th_6 := xaBeX64Emit([]any{28, regId, 11}, __th_5)
		__th_7 := xaBeX64Emit([]any{5, "e", lfail}, __th_6)
		__th_8 := xaBeX64Emit([]any{4, 11, 1}, __th_7)
		__th_9 := xaBeX64Emit([]any{7, ldone}, __th_8)
		__th_10 := xaBeX64Emit([]any{0, lfail}, __th_9)
		__th_11 := xaBeX64Emit([]any{4, 11, 0}, __th_10)
		__th_12 := xaBeX64Emit([]any{0, ldone}, __th_11)
		return xaBeX64Emit([]any{2, 3, 5, tmp0}, __th_12)
	}()
	return xaBeX64StoreGpr(d0Xloc, 11, st3)
}

// Lower l.cpu.has for named x86-64 ISA features (sse2, sse4.2, popcnt, fma, avx2, bmi1/tzcnt, bmi2, lzcnt) by CPUID,
// and `avx2-fma` (the vectorizer's 256-bit arm select) as one load of the cached startup flag `rt_has_avx2_fma` (AVX2 +
// FMA + OS-enabled YMM state, see m4b_detect_cpu_features), which clobbers no register beyond the destination.
func xaBeX64EmitCpuHas(d0Xloc any, args any, fr any, st any) any {
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	raw := func() any { if ((!(a0 == nil)) && stringp(xaAirVOpArg1(a0))) { return stringDowncase(xaAirVOpArg1(a0)) }; return "" }()
	dg := xaBeX64OpGprId(d0Xloc)
	if (alEqual(raw, "avx2-fma") ||
		alEqual(raw, "f16c") ||
		alEqual(raw, "sse41") ||
		alEqual(raw, "avx512vl-dq")) {
		label := func() any {
			if alEqual(raw, "f16c") {
				return "rt_has_f16c"
			} else if alEqual(raw, "sse41") {
				return "rt_has_sse41"
			} else if alEqual(raw, "avx512vl-dq") {
				return "rt_has_avx512vl_dq"
			} else {
				return "rt_has_avx2_fma"
			}
		}()
		if (dg >= 0) {
			return xaBeX64Emit([]any{16, dg, label}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{16, 11, label}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, 11, __th_2)
		}
	} else if alEqual(raw, "sse2") {
		return xaBeX64EmitCpuidBit(1, 0, 2, 67108864, nil, d0Xloc, fr, st)
	} else if alEqual(raw, "sse4.1") {
		return xaBeX64EmitCpuidBit(1, 0, 1, 524288, nil, d0Xloc, fr, st)
	} else if alEqual(raw, "sse4.2") {
		return xaBeX64EmitCpuidBit(1, 0, 1, 1048576, nil, d0Xloc, fr, st)
	} else if alEqual(raw, "popcnt") {
		return xaBeX64EmitCpuidBit(1, 0, 1, 8388608, nil, d0Xloc, fr, st)
	} else if alEqual(raw, "fma") {
		return xaBeX64EmitCpuidBit(1, 0, 1, 4096, true, d0Xloc, fr, st)
	} else if alEqual(raw, "avx2") {
		return xaBeX64EmitCpuidBit(7, 0, 3, 32, true, d0Xloc, fr, st)
	} else if (alEqual(raw, "bmi1") || alEqual(raw, "tzcnt")) {
		return xaBeX64EmitCpuidBit(7, 0, 3, 8, nil, d0Xloc, fr, st)
	} else if alEqual(raw, "bmi2") {
		return xaBeX64EmitCpuidBit(7, 0, 3, 256, nil, d0Xloc, fr, st)
	} else if alEqual(raw, "lzcnt") {
		return xaBeX64EmitCpuidBit(2147483649, 0, 1, 32, nil, d0Xloc, fr, st)
	} else {
		return xaBeX64StoreConstXloc(d0Xloc, []any{alSym("imm-i"), 0}, nil, nil, st)
	}
}

// Lower l.tc.load from a named thread-context `gs:` slot (direct displacement or indexed off `gs:[0]`).
func xaBeX64EmitTcLoad(dstXloc any, args any, d0Ty any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	sname := xaAirVTcSlotName(alHead(rem))
	sinfo := xaAirTcSlotInfo(sname)
	off := nth(0, sinfo)
	hasIdx := (xaListLen(rem) >= 2)
	opIdx := func() any { if alTruthy(hasIdx) { return nth(1, rem) }; return nil }()
	idxImm := alAnd(
		hasIdx,
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(opIdx), alSym("imm-i")),
				func() any {
					return xaBeX64I32Fits((off + (8 * xaAirVOpArg1(opIdx))))
				},
			)
		},
	)
	effOff := func() any { if alTruthy(idxImm) { return (off + (8 * xaAirVOpArg1(opIdx))) }; return off }()
	if ((!alTruthy(hasIdx)) || alTruthy(idxImm)) {
		if alTruthy(xaAirVFloatTypeP(d0Ty)) {
			dx := xaBeX64OpXmmId(dstXloc)
			if (dx >= 0) {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{70, 11, effOff}, __th_1)
				return xaBeX64Emit([]any{79, dx, 11}, __th_2)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{70, 11, effOff}, __th_1)
				return xaBeX64StoreGpr(dstXloc, 11, __th_2)
			}
		} else {
			dg := xaBeX64OpGprId(dstXloc)
			if (dg >= 0) {
				return xaBeX64Emit([]any{70, dg, effOff}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{70, 11, effOff}, __th_1)
				return xaBeX64StoreGpr(dstXloc, 11, __th_2)
			}
		}
	} else {
		dg := xaBeX64OpGprId(dstXloc)
		areg := xaBeX64PickGprTemp(func() any { if (dg >= 0) { return []any{dg} }; return nil }())
		t0 := xaBeX64PickGprTemp(func() any { if (dg >= 0) { return []any{dg, areg} }; return []any{areg} }())
		tmp0 := xaBeX64FrTmp0(fr)
		tmp1 := xaBeX64FrTmp1(fr)
		mty := func() any { if alTruthy(xaAirVFloatTypeP(d0Ty)) { return "f64" }; return "i64" }()
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{3, 5, tmp0, areg}, __th_1)
		__th_3 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_2)
		__th_4 := xaBeX64LoadOpGpr(opIdx, areg, locMap, vmap, fr, nil, dataMap, __th_3)
		__th_5 := xaBeX64Emit([]any{34, areg, 3}, __th_4)
		__th_6 := xaBeX64Emit([]any{70, t0, 0}, __th_5)
		__th_7 := xaBeX64Emit([]any{23, areg, t0}, __th_6)
		__th_8 := xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_7)
		__th_9 := xaBeX64LoadFromMem(dstXloc, mty, areg, off, fr, __th_8)
		return xaBeX64Emit([]any{2, areg, 5, tmp0}, __th_9)
	}
}

// Emit a direct store into thread-context slot `[gs:off]` from a GPR, XMM register, i32 immediate, or materialized operand.
func xaBeX64EmitTcStoreDirect(off any, opV any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vVarP := alEq(xaAirVOpTag(opV), alSym("var"))
	vxloc := func() any { if alTruthy(vVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opV), locMap, vmap, fr) }; return nil }()
	vg := func() any { if alTruthy(vVarP) { return xaBeX64OpGprId(vxloc) }; return -1 }()
	vx := func() any { if alTruthy(vVarP) { return xaBeX64OpXmmId(vxloc) }; return -1 }()
	if (vg >= 0) {
		return xaBeX64Emit([]any{71, off, vg}, st)
	} else if (vx >= 0) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{80, 11, vx}, __th_1)
		return xaBeX64Emit([]any{71, off, 11}, __th_2)
	} else {
		imm32 := xaBeX64ConstI32IfOk(opV, nil, dataMap)
		if (!(imm32 == nil)) {
			return xaBeX64Emit([]any{150, off, imm32}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opV, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{71, off, 11}, __th_2)
		}
	}
}

// Lower l.tc.store into a named thread-context `gs:` slot (2-arg direct or 3-arg indexed).
func xaBeX64EmitTcStore(args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	sname := xaAirVTcSlotName(alHead(rem))
	sinfo := xaAirTcSlotInfo(sname)
	off := nth(0, sinfo)
	nrem := xaListLen(rem)
	if (nrem == 2) {
		return xaBeX64EmitTcStoreDirect(off, nth(1, rem), locMap, vmap, fr, dataMap, st)
	} else {
		opIdx := nth(1, rem)
		opV := nth(2, rem)
		idxImm := alAnd(
			alEq(xaAirVOpTag(opIdx), alSym("imm-i")),
			func() any {
				return xaBeX64I32Fits((off + (8 * xaAirVOpArg1(opIdx))))
			},
		)
		vg := func() any { if alEq(xaAirVOpTag(opV), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opV), locMap, vmap, fr)) }; return -1 }()
		mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return "i64" }()
		if alTruthy(idxImm) {
			return xaBeX64EmitTcStoreDirect((off + (8 * xaAirVOpArg1(opIdx))), opV, locMap, vmap, fr, dataMap, st)
		} else {
			areg := xaBeX64PickGprTemp(func() any { if (vg >= 0) { return []any{vg} }; return nil }())
			tmp0 := xaBeX64FrTmp0(fr)
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{3, 5, tmp0, areg}, __th_1)
			__th_3 := xaBeX64LoadOpGpr(opIdx, areg, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeX64Emit([]any{34, areg, 3}, __th_3)
			__th_5 := xaBeX64Emit([]any{70, 11, 0}, __th_4)
			__th_6 := xaBeX64Emit([]any{23, areg, 11}, __th_5)
			__th_7 := xaBeX64StoreToMem(mty, areg, off, opV, nil, locMap, vmap, fr, dataMap, __th_6)
			return xaBeX64Emit([]any{2, areg, 5, tmp0}, __th_7)
		}
	}
}

// Return the lane bitmask (0xff, 0xffff, or 0xffffffff) for sub-64-bit atomic emulation.
func xaBeX64Sub64Mask(mty any) any {
	if (alEqual(mty, "b1") || alEqual(mty, "i8")) {
		return 255
	} else if alEqual(mty, "i16") {
		return 65535
	} else {
		return 4294967295
	}
}

// Atomic CAS retry loop for <64b widths (i8, i16, i32, f32) mapped onto aligned 64-bit qword
func xaBeX64EmitSub64Atomic(kind any, mty any, dsts any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	opBase := nth(0, args)
	opOff := nth(1, args)
	isCas := alEqual(kind, "cas")
	isXadd := alEqual(kind, "xadd")
	isStore := alEqual(kind, "store")
	opOld := func() any { if alTruthy(isCas) { return nth(2, args) }; return nil }()
	opVal := func() any { if alTruthy(isCas) { return nth(3, args) }; return nth(2, args) }()
	mask := xaBeX64Sub64Mask(mty)
	d0Xloc := func() any { if pairp(dsts) { return xaBeX64VregLoc(xaAirVDstName(nth(0, dsts)), locMap, vmap, fr) }; return nil }()
	d1Xloc := func() any { if (alTruthy(isCas) && (xaListLen(dsts) >= 2)) { return xaBeX64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr) }; return nil }()
	d0g := func() any { if (d0Xloc == nil) { return -1 }; return xaBeX64OpGprId(d0Xloc) }()
	d1g := func() any { if (d1Xloc == nil) { return -1 }; return xaBeX64OpGprId(d1Xloc) }()
	saveRax := ((!(d0g == 0)) && (!(d1g == 0)))
	t0 := xaBeX64PickGprTemp([]any{0, 1})
	t1 := xaBeX64PickGprTemp([]any{0, 1, t0})
	t2 := xaBeX64PickGprTemp([]any{0, 1, t0, t1})
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	tmp2 := xaBeX64FrTmp2(fr)
	tmp3 := xaBeX64FrTmp3(fr)
	lloopR := xaBeX64NewLbl(".Ls64lp_", st)
	lloop := alHead(lloopR)
	lfailR := xaBeX64NewLbl(".Ls64fl_", alTail(lloopR))
	lfail := alHead(lfailR)
	ldoneR := xaBeX64NewLbl(".Ls64dn_", alTail(lfailR))
	ldone := alHead(ldoneR)
	s0 := func() any {
		__th_1 := alTail(ldoneR)
		__th_2 := xaBeX64Emit([]any{18, 1}, __th_1)
		__th_3 := xaBeX64Emit([]any{18, t0}, __th_2)
		__th_4 := xaBeX64Emit([]any{18, t1}, __th_3)
		return xaBeX64Emit([]any{18, t2}, __th_4)
	}()
	s0b := func() any { if alTruthy(saveRax) { return xaBeX64Emit([]any{18, 0}, s0) }; return s0 }()
	s1 := func() any {
		__th_1 := s0b
		__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeX64Emit([]any{3, 5, tmp1, 11}, __th_2)
	}()
	s1b := func() any {
		if alTruthy(isCas) {
			__th_1 := s1
			__th_2 := xaBeX64LoadOpGpr(opOld, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{3, 5, tmp3, 11}, __th_2)
		} else {
			return s1
		}
	}()
	s2 := func() any {
		__th_1 := s1b
		__th_2 := xaBeX64EmitAddrAdd(11, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{1, 1, 11}, __th_2)
		__th_4 := xaBeX64Emit([]any{31, 1, 7}, __th_3)
		__th_5 := xaBeX64Emit([]any{34, 1, 3}, __th_4)
		__th_6 := xaBeX64Emit([]any{1, t0, 11}, __th_5)
		__th_7 := xaBeX64Emit([]any{31, t0, -8}, __th_6)
		__th_8 := xaBeX64Emit([]any{4, 11, mask}, __th_7)
		__th_9 := xaBeX64Emit([]any{57, 11}, __th_8)
		__th_10 := xaBeX64Emit([]any{62, 11}, __th_9)
		__th_11 := xaBeX64Emit([]any{3, 5, tmp0, 11}, __th_10)
		return xaBeX64Emit([]any{2, t1, 5, tmp1}, __th_11)
	}()
	s2b := func() any {
		if alEqual(mty, "b1") {
			__th_1 := s2
			__th_2 := xaBeX64Emit([]any{28, t1, t1}, __th_1)
			__th_3 := xaBeX64Emit([]any{140, "ne", t1}, __th_2)
			return xaBeX64Emit([]any{141, t1}, __th_3)
		} else if alEqual(mty, "i8") {
			return xaBeX64Emit([]any{31, t1, 255}, s2)
		} else if alEqual(mty, "i16") {
			return xaBeX64Emit([]any{31, t1, 65535}, s2)
		} else {
			return xaBeX64Emit([]any{56, t1, t1}, s2)
		}
	}()
	s3 := func() any {
		if alTruthy(isCas) {
			stO := xaBeX64Emit([]any{2, t2, 5, tmp3}, s2b)
			if alEqual(mty, "b1") {
				__th_1 := stO
				__th_2 := xaBeX64Emit([]any{28, t2, t2}, __th_1)
				__th_3 := xaBeX64Emit([]any{140, "ne", t2}, __th_2)
				return xaBeX64Emit([]any{141, t2}, __th_3)
			} else if alEqual(mty, "i8") {
				return xaBeX64Emit([]any{31, t2, 255}, stO)
			} else if alEqual(mty, "i16") {
				return xaBeX64Emit([]any{31, t2, 65535}, stO)
			} else {
				return xaBeX64Emit([]any{56, t2, t2}, stO)
			}
		} else {
			return s2b
		}
	}()
	s4 := func() any {
		__th_1 := s3
		__th_2 := xaBeX64Emit([]any{2, 0, t0, 0}, __th_1)
		__th_3 := xaBeX64Emit([]any{0, lloop}, __th_2)
		__th_4 := xaBeX64Emit([]any{3, 5, tmp1, 0}, __th_3)
		return xaBeX64Emit([]any{58, 0}, __th_4)
	}()
	s4b := func() any {
		if alEqual(mty, "b1") {
			__th_1 := s4
			__th_2 := xaBeX64Emit([]any{31, 0, 255}, __th_1)
			__th_3 := xaBeX64Emit([]any{28, 0, 0}, __th_2)
			__th_4 := xaBeX64Emit([]any{140, "ne", 0}, __th_3)
			return xaBeX64Emit([]any{141, 0}, __th_4)
		} else if alEqual(mty, "i8") {
			return xaBeX64Emit([]any{31, 0, 255}, s4)
		} else if alEqual(mty, "i16") {
			return xaBeX64Emit([]any{31, 0, 65535}, s4)
		} else {
			return xaBeX64Emit([]any{56, 0, 0}, s4)
		}
	}()
	s4c := xaBeX64Emit([]any{3, 5, tmp2, 0}, s4b)
	s5 := func() any {
		if alTruthy(isCas) {
			__th_1 := s4c
			__th_2 := xaBeX64Emit([]any{22, 0, t2}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "ne", lfail}, __th_2)
			return xaBeX64Emit([]any{1, 0, t1}, __th_3)
		} else if alTruthy(isXadd) {
			__th_1 := s4c
			return xaBeX64Emit([]any{23, 0, t1}, __th_1)
		} else {
			__th_1 := s4c
			return xaBeX64Emit([]any{1, 0, t1}, __th_1)
		}
	}()
	s5b := func() any {
		if alEqual(mty, "b1") {
			return xaBeX64Emit([]any{31, 0, 1}, s5)
		} else if alEqual(mty, "i8") {
			return xaBeX64Emit([]any{31, 0, 255}, s5)
		} else if alEqual(mty, "i16") {
			return xaBeX64Emit([]any{31, 0, 65535}, s5)
		} else {
			return xaBeX64Emit([]any{56, 0, 0}, s5)
		}
	}()
	s6 := func() any {
		__th_1 := s5b
		__th_2 := xaBeX64Emit([]any{57, 0}, __th_1)
		__th_3 := xaBeX64Emit([]any{2, 11, 5, tmp1}, __th_2)
		__th_4 := xaBeX64Emit([]any{18, 0}, __th_3)
		__th_5 := xaBeX64Emit([]any{2, 0, 5, tmp0}, __th_4)
		__th_6 := xaBeX64Emit([]any{26, 11, 0}, __th_5)
		__th_7 := xaBeX64Emit([]any{19, 0}, __th_6)
		__th_8 := xaBeX64Emit([]any{25, 11, 0}, __th_7)
		__th_9 := xaBeX64Emit([]any{2, 0, 5, tmp1}, __th_8)
		__th_10 := xaBeX64Emit([]any{74, t0, 0, 11}, __th_9)
		__th_11 := xaBeX64Emit([]any{5, "ne", lloop}, __th_10)
		__th_12 := xaBeX64Emit([]any{4, 11, 1}, __th_11)
		__th_13 := xaBeX64Emit([]any{3, 5, tmp3, 11}, __th_12)
		__th_14 := xaBeX64Emit([]any{7, ldone}, __th_13)
		__th_15 := xaBeX64Emit([]any{0, lfail}, __th_14)
		__th_16 := xaBeX64Emit([]any{4, 11, 0}, __th_15)
		__th_17 := xaBeX64Emit([]any{3, 5, tmp3, 11}, __th_16)
		return xaBeX64Emit([]any{0, ldone}, __th_17)
	}()
	s9 := func() any { if alTruthy(saveRax) { return xaBeX64Emit([]any{19, 0}, s6) }; return s6 }()
	s10 := func() any {
		__th_1 := s9
		__th_2 := xaBeX64Emit([]any{19, t2}, __th_1)
		__th_3 := xaBeX64Emit([]any{19, t1}, __th_2)
		__th_4 := xaBeX64Emit([]any{19, t0}, __th_3)
		return xaBeX64Emit([]any{19, 1}, __th_4)
	}()
	s11 := func() any {
		if (d0Xloc == nil) {
			return s10
		} else {
			__th_1 := s10
			__th_2 := xaBeX64Emit([]any{2, 11, 5, tmp2}, __th_1)
			__th_3 := xaBeX64WrapRegWidth(11, mty, true, __th_2)
			return xaBeX64StoreGpr(d0Xloc, 11, __th_3)
		}
	}()
	if (!(d1Xloc == nil)) {
		__th_1 := s11
		__th_2 := xaBeX64Emit([]any{2, 11, 5, tmp3}, __th_1)
		return xaBeX64StoreGpr(d1Xloc, 11, __th_2)
	} else {
		return s11
	}
}

// SIMD type helper: (list ety lanes eb tot-bytes)
func xaBeX64VecInfo(vty any) any {
	if (pairp(vty) && alEq(alHead(vty), alSym("vec"))) {
		ety := alStr(nth(1, vty))
		lanes := nth(2, vty)
		eb := xaAirScalarTypeBytes(ety)
		return []any{ety, lanes, eb, alWrap((lanes * eb))}
	} else {
		return []any{"f64", 2, 8, 16}
	}
}

// Lower 128-bit (or sub-128-bit 4B/8B) vector memory loads into an XMM register or SIMD spill slot (a folded
// displacement, xa-be-x64-vsib-fold-fn, rides on the final load). Uses reserved scratch r11 so no live GPR is spilled.
func xaBeX64EmitVLoad(d0Xloc any, d0Ty any, rem any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vi := xaBeX64VecInfo(d0Ty)
	tb := nth(3, vi)
	dx := xaBeX64OpXmmId(d0Xloc)
	tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
	tmp0 := xaBeX64FrTmp0(fr)
	d := xaBeX64VExtDisp(alTail(alTail(rem)))
	s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSaveOp(fr, 98, tmp0, tx, st) }; return st }()
	s1 := func() any {
		__th_1 := s0
		__th_2 := xaBeX64EmitAddrAdd(11, nth(0, rem), nth(1, rem), locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64Emit(
			func() any {
				if (tb <= 4) {
					return []any{114, tx, 11, d}
				} else if (tb <= 8) {
					return []any{95, tx, 11, d}
				} else {
					return []any{97, tx, 11, d}
				}
			}(),
			__th_2,
		)
		return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
	}()
	if (dx < 0) {
		return xaBeX64EmitXmmTmpRestOp(fr, 97, tx, tmp0, s1)
	} else {
		return s1
	}
}

// Lower 128-bit (or sub-128-bit 4B/8B) vector memory stores from an XMM operand (with any folded displacement).
// Loads the value into `tx` before computing the address into reserved scratch `r11` so no live GPR is spilled.
func xaBeX64EmitVStore(vty any, rem any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vi := xaBeX64VecInfo(vty)
	tb := nth(3, vi)
	tx := xaBeX64PickXmmTemp(fr, nil)
	tmp0 := xaBeX64FrTmp0(fr)
	d := xaBeX64VExtDisp(alTail(alTail(alTail(rem))))
	__th_1 := st
	__th_2 := xaBeX64EmitXmmTmpSaveOp(fr, 98, tmp0, tx, __th_1)
	__th_3 := xaBeX64LoadOpXmm(nth(2, rem), tx, locMap, vmap, fr, dataMap, __th_2)
	__th_4 := xaBeX64EmitAddrAdd(11, nth(0, rem), nth(1, rem), locMap, vmap, fr, dataMap, __th_3)
	__th_5 := xaBeX64Emit(
		func() any {
			if (tb <= 4) {
				return []any{115, 11, d, tx}
			} else if (tb <= 8) {
				return []any{96, 11, d, tx}
			} else {
				return []any{98, 11, d, tx}
			}
		}(),
		__th_4,
	)
	return xaBeX64EmitXmmTmpRestOp(fr, 97, tx, tmp0, __th_5)
}

// Precompute the 64-bit replicated lane pattern for a compile-time integer v.broadcast constant (i8/i16/i32/i64).
// Returns a signed two's-complement i64 suitable for opcode 4 (mov-ri / movabs), or nil for non-integer lanes.
func xaBeX64ConstBcastRep64(ety any, imm any) any {
	if alEqual(ety, "i8") {
		c := alMod(imm, 256)
		if (c == 0) {
			return 0
		} else {
			return xaBeX64U64ToI64((c * 72340172838076673))
		}
	} else if alEqual(ety, "i16") {
		c := alMod(imm, 65536)
		if (c == 0) {
			return 0
		} else {
			return xaBeX64U64ToI64((c * 281479271743489))
		}
	} else if alEqual(ety, "i32") {
		c := alMod(imm, 4294967296)
		if (c == 0) {
			return 0
		} else {
			return xaBeX64U64ToI64((c * 4294967297))
		}
	} else if alEqual(ety, "i64") {
		c := alMod(imm, alBigInt("18446744073709551616"))
		if (c == 0) {
			return 0
		} else {
			return xaBeX64U64ToI64(c)
		}
	} else {
		return nil
	}
}

// Emit a deduplicated 16-byte static data constant and load it into `tx` via single-instruction RIP-relative `movdqu`,
// avoiding `lea r11`, `r11` clobber, 10-byte `movabsq`, GPR->XMM crossing, and `punpcklqdq`.
// local
func xaBeX64EmitConstV16Load(rep64 any, tx any, st any) any {
	return xaBeX64EmitPoolV16Load(rep64, rep64, "xbx_vb16_", tx, st)
}

// Lower v.broadcast by replicating a scalar across all 128-bit XMM lanes (movddup, shifts+punpcklqdq, or byte-splat multiply).
func xaBeX64EmitVBroadcast(d0Xloc any, d0Ty any, srcOp any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vi := xaBeX64VecInfo(d0Ty)
	ety := nth(0, vi)
	dx := xaBeX64OpXmmId(d0Xloc)
	tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	constRep := func() any { if alEq(xaAirVOpTag(srcOp), alSym("imm-i")) { return xaBeX64ConstBcastRep64(ety, xaAirVOpArg1(srcOp)) }; return nil }()
	s0 := func() any { if (dx < 0) { return xaBeX64Emit([]any{98, 5, tmp0, tx}, st) }; return st }()
	s1 := func() any {
		if alEqual(ety, "f64") {
			__th_1 := s0
			__th_2 := xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_1)
			return xaBeX64Emit([]any{101, tx, tx}, __th_2)
		} else if alEqual(ety, "f32") {
			t0 := xaBeX64PickGprTemp(nil)
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
			__th_3 := xaBeX64LoadOpXmmTyped(srcOp, "f32", tx, locMap, vmap, fr, dataMap, __th_2)
			__th_4 := xaBeX64Emit([]any{80, 11, tx}, __th_3)
			__th_5 := xaBeX64Emit([]any{56, 11, 11}, __th_4)
			__th_6 := xaBeX64Emit([]any{1, t0, 11}, __th_5)
			__th_7 := xaBeX64Emit([]any{34, t0, 32}, __th_6)
			__th_8 := xaBeX64Emit([]any{25, 11, t0}, __th_7)
			__th_9 := xaBeX64Emit([]any{79, tx, 11}, __th_8)
			__th_10 := xaBeX64Emit([]any{85, tx, tx}, __th_9)
			return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_10)
		} else if (!(constRep == nil)) {
			if (constRep == 0) {
				return xaBeX64Emit([]any{168, tx, tx}, s0)
			} else {
				return xaBeX64EmitConstV16Load(constRep, tx, s0)
			}
		} else if alEqual(ety, "i64") {
			__th_1 := s0
			__th_2 := xaBeX64LoadOpGpr(srcOp, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{79, tx, 11}, __th_2)
			return xaBeX64Emit([]any{85, tx, tx}, __th_3)
		} else if alEqual(ety, "i32") {
			t0 := xaBeX64PickGprTemp(nil)
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
			__th_3 := xaBeX64LoadOpGpr(srcOp, 11, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeX64Emit([]any{56, 11, 11}, __th_3)
			__th_5 := xaBeX64Emit([]any{1, t0, 11}, __th_4)
			__th_6 := xaBeX64Emit([]any{34, t0, 32}, __th_5)
			__th_7 := xaBeX64Emit([]any{25, 11, t0}, __th_6)
			__th_8 := xaBeX64Emit([]any{79, tx, 11}, __th_7)
			__th_9 := xaBeX64Emit([]any{85, tx, tx}, __th_8)
			return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_9)
		} else {
			t0 := xaBeX64PickGprTemp(nil)
			mask := func() any { if alEqual(ety, "i16") { return 65535 }; return 255 }()
			mulK := func() any { if alEqual(ety, "i16") { return 281479271743489 }; return 72340172838076673 }()
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
			__th_3 := xaBeX64LoadOpGpr(srcOp, 11, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeX64Emit([]any{31, 11, mask}, __th_3)
			__th_5 := xaBeX64Emit([]any{4, t0, mulK}, __th_4)
			__th_6 := xaBeX64Emit([]any{37, 11, t0}, __th_5)
			__th_7 := xaBeX64Emit([]any{79, tx, 11}, __th_6)
			__th_8 := xaBeX64Emit([]any{85, tx, tx}, __th_7)
			return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_8)
		}
	}()
	s2 := xaBeX64StoreXmm(d0Xloc, tx, fr, s1)
	if (dx < 0) {
		return xaBeX64Emit([]any{97, tx, 5, tmp0}, s2)
	} else {
		return s2
	}
}

// Sign-extend rax (0) and r11 (11) to lane width `ety` and compute signed `rax > r11` as -1 / 0 in rax.
// local
func xaBeX64SimdIntCmpgt(ety any, st any) any {
	sh := func() any {
		if alEqual(ety, "i8") {
			return 56
		} else if alEqual(ety, "i16") {
			return 48
		} else if alEqual(ety, "i32") {
			return 32
		} else {
			return 0
		}
	}()
	s0 := func() any {
		if (sh > 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{34, 0, sh}, __th_1)
			__th_3 := xaBeX64Emit([]any{36, 0, sh}, __th_2)
			__th_4 := xaBeX64Emit([]any{34, 11, sh}, __th_3)
			return xaBeX64Emit([]any{36, 11, sh}, __th_4)
		} else {
			return st
		}
	}()
	__th_1 := s0
	__th_2 := xaBeX64Emit([]any{22, 0, 11}, __th_1)
	__th_3 := xaBeX64Emit([]any{4, 0, 0}, __th_2)
	__th_4 := xaBeX64Emit([]any{4, 11, -1}, __th_3)
	return xaBeX64Emit([]any{76, "g", 0, 11}, __th_4)
}

// Emit scalar emulation for one SIMD lane (f32, f64 or integer i8/i16/i32/i64) operating in tmp0/tmp1/tmp2; an op
// the lane type has no emulation for fails closed instead of falling into another op's sequence.
func xaBeX64SimdLaneStep(opstr any, ety any, off any, tmp0 any, tmp1 any, tmp2 any, tx any, t2 any, st any) any {
	dA := alWrap((tmp0 + off))
	dB := alWrap((tmp1 + off))
	dC := alWrap((tmp2 + off))
	fopc := xaBeX64SimdFltLaneOpc(opstr, ety)
	if (!(fopc == nil)) {
		return xaBeX64SimdFltLaneBinop(fopc, ety, dA, dB, tx, t2, st)
	} else if alEqual(ety, "f64") {
		panic(alCat("x64 SIMD: no f64 lane emulation for ", opstr))
	} else if alEqual(ety, "f32") {
		if alEqual(opstr, "v.fma") {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{114, tx, 5, dA}, __th_1)
			__th_3 := xaBeX64Emit([]any{114, t2, 5, dB}, __th_2)
			__th_4 := xaBeX64Emit([]any{116, tx, tx}, __th_3)
			__th_5 := xaBeX64Emit([]any{116, t2, t2}, __th_4)
			__th_6 := xaBeX64Emit([]any{88, tx, t2}, __th_5)
			__th_7 := xaBeX64Emit([]any{114, t2, 5, dC}, __th_6)
			__th_8 := xaBeX64Emit([]any{116, t2, t2}, __th_7)
			__th_9 := xaBeX64Emit([]any{86, tx, t2}, __th_8)
			__th_10 := xaBeX64Emit([]any{117, tx, tx}, __th_9)
			return xaBeX64Emit([]any{115, 5, dA, tx}, __th_10)
		} else if (alEqual(opstr, "v.cmpeq") || alEqual(opstr, "v.cmpgt")) {
			lfR := xaBeX64NewLbl(".Lvf32cf_", st)
			lf := alHead(lfR)
			ldnR := xaBeX64NewLbl(".Lvf32cd_", alTail(lfR))
			ldn := alHead(ldnR)
			s0 := func() any {
				__th_1 := alTail(ldnR)
				__th_2 := xaBeX64Emit([]any{114, tx, 5, dA}, __th_1)
				__th_3 := xaBeX64Emit([]any{114, t2, 5, dB}, __th_2)
				__th_4 := xaBeX64Emit([]any{116, tx, tx}, __th_3)
				__th_5 := xaBeX64Emit([]any{116, t2, t2}, __th_4)
				return xaBeX64Emit([]any{91, tx, t2}, __th_5)
			}()
			s1 := func() any {
				if alEqual(opstr, "v.cmpgt") {
					return xaBeX64Emit([]any{5, "be", lf}, s0)
				} else {
					__th_1 := s0
					__th_2 := xaBeX64Emit([]any{5, "b", lf}, __th_1)
					return xaBeX64Emit([]any{5, "ne", lf}, __th_2)
				}
			}()
			__th_1 := s1
			__th_2 := xaBeX64Emit([]any{4, 11, -1}, __th_1)
			__th_3 := xaBeX64Emit([]any{7, ldn}, __th_2)
			__th_4 := xaBeX64Emit([]any{0, lf}, __th_3)
			__th_5 := xaBeX64Emit([]any{4, 11, 0}, __th_4)
			__th_6 := xaBeX64Emit([]any{0, ldn}, __th_5)
			return xaBeX64Emit([]any{136, 5, dA, 11}, __th_6)
		} else {
			panic(alCat("x64 SIMD: no f32 lane emulation for ", opstr))
		}
	} else {
		ldIns := func() any {
			if alEqual(ety, "i8") {
				return 38
			} else if alEqual(ety, "i32") {
				return 135
			} else {
				return 2
			}
		}()
		s1 := func() any {
			if alEqual(ety, "i16") {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{38, 0, 5, dA}, __th_1)
				__th_3 := xaBeX64Emit([]any{38, 11, 5, alWrap((dA + 1))}, __th_2)
				__th_4 := xaBeX64Emit([]any{34, 11, 8}, __th_3)
				return xaBeX64Emit([]any{25, 0, 11}, __th_4)
			} else {
				return xaBeX64Emit([]any{ldIns, 0, 5, dA}, st)
			}
		}()
		s2 := func() any {
			if alEqual(ety, "i16") {
				__th_1 := s1
				__th_2 := xaBeX64Emit([]any{38, 11, 5, dB}, __th_1)
				__th_3 := xaBeX64Emit([]any{18, 0}, __th_2)
				__th_4 := xaBeX64Emit([]any{38, 0, 5, alWrap((dB + 1))}, __th_3)
				__th_5 := xaBeX64Emit([]any{34, 0, 8}, __th_4)
				__th_6 := xaBeX64Emit([]any{25, 11, 0}, __th_5)
				return xaBeX64Emit([]any{19, 0}, __th_6)
			} else {
				return xaBeX64Emit([]any{ldIns, 11, 5, dB}, s1)
			}
		}()
		s3 := func() any {
			if alEqual(opstr, "v.add") {
				return xaBeX64Emit([]any{23, 0, 11}, s2)
			} else if alEqual(opstr, "v.sub") {
				return xaBeX64Emit([]any{24, 0, 11}, s2)
			} else if alEqual(opstr, "v.mul") {
				return xaBeX64Emit([]any{37, 0, 11}, s2)
			} else if alEqual(opstr, "v.fma") {
				s3a := xaBeX64Emit([]any{37, 0, 11}, s2)
				if alEqual(ety, "i16") {
					__th_1 := s3a
					__th_2 := xaBeX64Emit([]any{38, 11, 5, dC}, __th_1)
					__th_3 := xaBeX64Emit([]any{23, 0, 11}, __th_2)
					__th_4 := xaBeX64Emit([]any{38, 11, 5, alWrap((dC + 1))}, __th_3)
					__th_5 := xaBeX64Emit([]any{34, 11, 8}, __th_4)
					return xaBeX64Emit([]any{23, 0, 11}, __th_5)
				} else {
					__th_1 := s3a
					__th_2 := xaBeX64Emit([]any{ldIns, 11, 5, dC}, __th_1)
					return xaBeX64Emit([]any{23, 0, 11}, __th_2)
				}
			} else if alEqual(opstr, "v.cmpgt") {
				return xaBeX64SimdIntCmpgt(ety, s2)
			} else if (alEqual(opstr, "v.min") || alEqual(opstr, "v.max")) {
				return xaBeX64SimdIntMinmax(opstr, ety, s2)
			} else if alEqual(opstr, "v.cmpeq") {
				__th_1 := s2
				__th_2 := xaBeX64Emit([]any{22, 0, 11}, __th_1)
				__th_3 := xaBeX64Emit([]any{4, 0, 0}, __th_2)
				__th_4 := xaBeX64Emit([]any{4, 11, -1}, __th_3)
				return xaBeX64Emit([]any{76, "e", 0, 11}, __th_4)
			} else {
				panic(alCat("x64 SIMD: no integer lane emulation for ", opstr))
			}
		}()
		if alEqual(ety, "i8") {
			return xaBeX64Emit([]any{39, 5, dA, 0}, s3)
		} else if alEqual(ety, "i16") {
			__th_1 := s3
			__th_2 := xaBeX64Emit([]any{39, 5, dA, 0}, __th_1)
			__th_3 := xaBeX64Emit([]any{35, 0, 8}, __th_2)
			return xaBeX64Emit([]any{39, 5, alWrap((dA + 1)), 0}, __th_3)
		} else if alEqual(ety, "i32") {
			return xaBeX64Emit([]any{136, 5, dA, 0}, s3)
		} else {
			return xaBeX64Emit([]any{3, 5, dA, 0}, s3)
		}
	}
}

// Unroll scalar lane-by-lane emulation for SIMD ops without a baseline SSE2 instruction (e.g. v.cmpeq f64, i32/f32 ops).
func xaBeX64SimdLaneLoop(opstr any, ety any, idx any, lanes any, eb any, tmp0 any, tmp1 any, tmp2 any, tx any, t2 any, st any) any {
	if (idx >= lanes) {
		return st
	} else {
		off := alWrap((idx * eb))
		st1 := func() any {
			if (alEqual(ety, "f64") && (alEqual(opstr, "v.cmpeq") || alEqual(opstr, "v.cmpgt"))) {
				lfR := xaBeX64NewLbl(".Lvf64cf_", st)
				lf := alHead(lfR)
				ldnR := xaBeX64NewLbl(".Lvf64cd_", alTail(lfR))
				ldn := alHead(ldnR)
				s0 := func() any {
					__th_1 := alTail(ldnR)
					__th_2 := xaBeX64Emit([]any{95, tx, 5, alWrap((tmp0 + off))}, __th_1)
					__th_3 := xaBeX64Emit([]any{95, t2, 5, alWrap((tmp1 + off))}, __th_2)
					return xaBeX64Emit([]any{91, tx, t2}, __th_3)
				}()
				s1 := func() any {
					if alEqual(opstr, "v.cmpgt") {
						return xaBeX64Emit([]any{5, "be", lf}, s0)
					} else {
						__th_1 := s0
						__th_2 := xaBeX64Emit([]any{5, "b", lf}, __th_1)
						return xaBeX64Emit([]any{5, "ne", lf}, __th_2)
					}
				}()
				__th_1 := s1
				__th_2 := xaBeX64Emit([]any{4, 11, -1}, __th_1)
				__th_3 := xaBeX64Emit([]any{7, ldn}, __th_2)
				__th_4 := xaBeX64Emit([]any{0, lf}, __th_3)
				__th_5 := xaBeX64Emit([]any{4, 11, 0}, __th_4)
				__th_6 := xaBeX64Emit([]any{0, ldn}, __th_5)
				return xaBeX64Emit([]any{3, 5, alWrap((tmp0 + off)), 11}, __th_6)
			} else {
				return xaBeX64SimdLaneStep(opstr, ety, off, tmp0, tmp1, tmp2, tx, t2, st)
			}
		}()
		return xaBeX64SimdLaneLoop(opstr, ety, alWrap((idx + 1)), lanes, eb, tmp0, tmp1, tmp2, tx, t2, st1)
	}
}

// Spill vector inputs into tmp0..tmp2, run scalar lane-by-lane emulation, and reload the 128-bit result.
func xaBeX64EmitVLaneOp(opstr any, d0Xloc any, vty any, opA any, opB any, opC any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vi := xaBeX64VecInfo(vty)
	ety := nth(0, vi)
	lanes := nth(1, vi)
	eb := nth(2, vi)
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	tmp2 := xaBeX64FrTmp2(fr)
	bx := func() any { if ((!(opB == nil)) && alEq(xaAirVOpTag(opB), alSym("var"))) { return xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)) }; return -1 }()
	cx := func() any { if ((!(opC == nil)) && alEq(xaAirVOpTag(opC), alSym("var"))) { return xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr)) }; return -1 }()
	tx := xaBeX64PickXmmTemp(fr, []any{bx, cx})
	t2 := xaBeX64PickXmmTemp(fr, []any{tx, bx, cx})
	isFl := (alEqual(ety, "f64") || alEqual(ety, "f32"))
	s0 := func() any {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{12, 4, 32}, __th_1)
		__th_3 := xaBeX64Emit([]any{98, 4, 0, tx}, __th_2)
		return xaBeX64Emit([]any{98, 4, 16, t2}, __th_3)
	}()
	s1 := func() any { if alTruthy(isFl) { return s0 }; return xaBeX64Emit([]any{18, 0}, s0) }()
	s2 := func() any {
		__th_1 := s1
		__th_2 := xaBeX64LoadOpXmm(opA, tx, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{98, 5, tmp0, tx}, __th_2)
		__th_4 := xaBeX64LoadOpXmm(opB, tx, locMap, vmap, fr, dataMap, __th_3)
		return xaBeX64Emit([]any{98, 5, tmp1, tx}, __th_4)
	}()
	s3 := func() any {
		if (opC == nil) {
			return s2
		} else {
			__th_1 := s2
			__th_2 := xaBeX64LoadOpXmm(opC, tx, locMap, vmap, fr, dataMap, __th_1)
			return xaBeX64Emit([]any{98, 5, tmp2, tx}, __th_2)
		}
	}()
	s4 := xaBeX64SimdLaneLoop(opstr, ety, 0, lanes, eb, tmp0, tmp1, tmp2, tx, t2, s3)
	s5 := func() any { if alTruthy(isFl) { return s4 }; return xaBeX64Emit([]any{19, 0}, s4) }()
	s6 := func() any {
		__th_1 := s5
		__th_2 := xaBeX64Emit([]any{97, t2, 4, 16}, __th_1)
		__th_3 := xaBeX64Emit([]any{97, tx, 4, 0}, __th_2)
		return xaBeX64Emit([]any{11, 4, 32}, __th_3)
	}()
	dx := xaBeX64OpXmmId(d0Xloc)
	if (dx >= 0) {
		return xaBeX64Emit([]any{97, dx, 5, tmp0}, s6)
	} else {
		return xaBeX64MovXloc(d0Xloc, alCons(alSym("mem-simd"), tmp0), fr, s6)
	}
}

// Lower v.add, v.sub, v.mul, v.min, v.max, v.cmpeq, v.cmpgt using native SSE2 when available, else lane emulation.
func xaBeX64EmitVBinop(opstr any, d0Xloc any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	opA := nth(0, args)
	opB := nth(1, args)
	vty := xaAirVOpType(opA, valtbl)
	vi := xaBeX64VecInfo(vty)
	ety := nth(0, vi)
	tb := nth(3, vi)
	opc := func() any { if (tb == 16) { return xaBeX64VBinopOpc16(opstr, ety) }; return nil }()
	if (!(opc == nil)) {
		return xaBeX64EmitXmmBinopEx(
			opc,
			d0Xloc,
			opA,
			opB,
			locMap,
			vmap,
			fr,
			dataMap,
			st,
			func() any { if alTruthy(xaBeX64VFloatP(ety)) { return ety }; return "i64" }(),
			nil,
			true,
		)
	} else {
		return xaBeX64EmitVLaneOp(opstr, d0Xloc, vty, opA, opB, nil, locMap, vmap, fr, dataMap, st)
	}
}

// Find an allocated XMM operand, or report that it needs materialization.
func xaBeX64OpXmmReg(op any, locMap any, vmap any, fr any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr))
	} else {
		return -1
	}
}

// Preserve borrowed XMM/YMM temporaries around VEX ops, using 8-byte movsd when the function has no SIMD.
// local
func xaBeX64FpxSave(xs any, off any, save any, fr any, st any) any {
	if (xs == nil) {
		return st
	} else {
		simd := xaBeX64FrHasSimd(fr)
		step := func() any { if alTruthy(simd) { return 32 }; return 16 }()
		ins := func() any {
			if alTruthy(simd) {
				if alTruthy(save) {
					return []any{128, 4, off, alHead(xs)}
				} else {
					return []any{127, alHead(xs), 4, off}
				}
			} else if alTruthy(save) {
				return []any{96, 4, off, alHead(xs)}
			} else {
				return []any{95, alHead(xs), 4, off}
			}
		}()
		return xaBeX64FpxSave(alTail(xs), alWrap((off + step)), save, fr, xaBeX64Emit(ins, st))
	}
}

// F16C widens the low four half lanes; a legacy shuffle selects lanes 4..7 without modifying the input.
// local
func xaBeX64F16Widen(vecP any, dst any, a any, hi any, lm any, vm any, fr any, dm any, st any) any {
	dx := xaBeX64OpXmmId(dst)
	r := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
	saved := func() any { if ((dx < 0) && (!(alTruthy(xaBeX64XmmFreeP(fr, r))))) { return []any{r} }; return nil }()
	nb := func() any { if alTruthy(xaBeX64FrHasSimd(fr)) { return 32 }; return 16 }()
	s := func() any {
		if alTruthy(saved) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{12, 4, nb}, __th_1)
			return xaBeX64FpxSave(saved, 0, true, fr, __th_2)
		} else {
			return st
		}
	}()
	v := func() any {
		if alTruthy(vecP) {
			return xaBeX64LoadOpXmm(a, r, lm, vm, fr, dm, s)
		} else {
			__th_1 := s
			__th_2 := xaBeX64LoadOpGpr(a, 11, lm, vm, fr, nil, dm, __th_1)
			__th_3 := xaBeX64Emit([]any{31, 11, 65535}, __th_2)
			return xaBeX64Emit([]any{79, r, 11}, __th_3)
		}
	}()
	o := func() any {
		__th_1 := func() any { if alTruthy(hi) { return xaBeX64Emit([]any{155, r, r, 238}, v) }; return v }()
		__th_2 := xaBeX64Emit([]any{225, r, r}, __th_1)
		return xaBeX64StoreXmm(dst, r, fr, __th_2)
	}()
	if alTruthy(saved) {
		__th_1 := o
		__th_2 := xaBeX64FpxSave(saved, 0, nil, fr, __th_1)
		return xaBeX64Emit([]any{11, 4, nb}, __th_2)
	} else {
		return o
	}
}

// Narrow one lane and canonicalize every half NaN in the integer domain, ignoring the converted NaN's sign/payload.
// local
func xaBeX64F16NarrowS(dst any, x any, lm any, vm any, fr any, dm any, st any) any {
	r := xaBeX64PickXmmTemp(fr, nil)
	saved := func() any { if alTruthy(xaBeX64XmmFreeP(fr, r)) { return nil }; return []any{r} }()
	nb := func() any { if alTruthy(xaBeX64FrHasSimd(fr)) { return 32 }; return 16 }()
	nan := xaBeX64NewLbl(".Lf16nan_", st)
	done := xaBeX64NewLbl(".Lf16ok_", alTail(nan))
	s0 := func() any {
		if alTruthy(saved) {
			__th_1 := alTail(done)
			__th_2 := xaBeX64Emit([]any{12, 4, nb}, __th_1)
			return xaBeX64FpxSave(saved, 0, true, fr, __th_2)
		} else {
			return alTail(done)
		}
	}()
	s1 := func() any {
		__th_1 := s0
		__th_2 := xaBeX64LoadOpXmmTyped(x, "f32", r, lm, vm, fr, dm, __th_1)
		__th_3 := xaBeX64Emit([]any{80, 11, r}, __th_2)
		__th_4 := xaBeX64Emit([]any{56, 11, 11}, __th_3)
		__th_5 := xaBeX64Emit([]any{79, r, 11}, __th_4)
		__th_6 := xaBeX64Emit([]any{226, r, r, 0}, __th_5)
		__th_7 := xaBeX64Emit([]any{80, 11, r}, __th_6)
		__th_8 := xaBeX64Emit([]any{31, 11, 65535}, __th_7)
		__th_9 := xaBeX64Emit([]any{10, 11, 64512}, __th_8)
		__th_10 := xaBeX64Emit([]any{5, "a", alHead(nan)}, __th_9)
		__th_11 := xaBeX64Emit([]any{10, 11, 32768}, __th_10)
		__th_12 := xaBeX64Emit([]any{5, "ae", alHead(done)}, __th_11)
		__th_13 := xaBeX64Emit([]any{10, 11, 31744}, __th_12)
		__th_14 := xaBeX64Emit([]any{5, "be", alHead(done)}, __th_13)
		__th_15 := xaBeX64Emit([]any{0, alHead(nan)}, __th_14)
		__th_16 := xaBeX64Emit([]any{4, 11, 32256}, __th_15)
		__th_17 := xaBeX64Emit([]any{0, alHead(done)}, __th_16)
		return xaBeX64StoreGpr(dst, 11, __th_17)
	}()
	if alTruthy(saved) {
		__th_1 := s1
		__th_2 := xaBeX64FpxSave(saved, 0, nil, fr, __th_1)
		return xaBeX64Emit([]any{11, 4, nb}, __th_2)
	} else {
		return s1
	}
}

// Convert the two halves with RNE and blend in the positive canonical NaN using packed unordered masks.
// local
func xaBeX64F16NarrowV(dst any, lo any, hi any, lm any, vm any, fr any, dm any, st any) any {
	avoid := []any{xaBeX64OpXmmId(dst), xaBeX64VOpXid(lo, lm, vm, fr), xaBeX64VOpXid(hi, lm, vm, fr)}
	a := xaBeX64SdotTemp(avoid)
	b := xaBeX64SdotTemp(alCons(a, avoid))
	m := xaBeX64SdotTemp(alCons(b, alCons(a, avoid)))
	n := xaBeX64SdotTemp(alCons(m, alCons(b, alCons(a, avoid))))
	xs := []any{a, b, m, n}
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{12, 4, 128}, __th_1)
	__th_3 := xaBeX64FpxSave(xs, 0, true, fr, __th_2)
	__th_4 := xaBeX64LoadOpXmm(lo, m, lm, vm, fr, dm, __th_3)
	__th_5 := xaBeX64LoadOpXmm(hi, n, lm, vm, fr, dm, __th_4)
	__th_6 := xaBeX64Emit([]any{226, a, m, 0}, __th_5)
	__th_7 := xaBeX64Emit([]any{226, b, n, 0}, __th_6)
	__th_8 := xaBeX64Emit([]any{85, a, b}, __th_7)
	__th_9 := xaBeX64Emit([]any{223, m, m, 3}, __th_8)
	__th_10 := xaBeX64Emit([]any{223, n, n, 3}, __th_9)
	__th_11 := xaBeX64Emit([]any{222, m, n}, __th_10)
	__th_12 := xaBeX64Emit([]any{4, 11, 9079395389357981184}, __th_11)
	__th_13 := xaBeX64Emit([]any{79, b, 11}, __th_12)
	__th_14 := xaBeX64Emit([]any{85, b, b}, __th_13)
	__th_15 := xaBeX64Emit([]any{195, b, m}, __th_14)
	__th_16 := xaBeX64Emit([]any{224, m, a}, __th_15)
	__th_17 := xaBeX64Emit([]any{83, m, b}, __th_16)
	__th_18 := xaBeX64StoreXmm(dst, m, fr, __th_17)
	__th_19 := xaBeX64FpxSave(xs, 0, nil, fr, __th_18)
	return xaBeX64Emit([]any{11, 4, 128}, __th_19)
}

// Select only the hot, feature-marked FP16 forms; the other arm has already become an ordinary runtime call.
func xaBeX64EmitF16(ins any, dst any, lm any, vm any, fr any, dm any, st any) any {
	op := xaAirInstOp(ins)
	args := xaAirInstArgs(ins)
	xaBeX64FpxRequire(ins, "f16c")
	if alEqual(op, "l.f16.widen") {
		return xaBeX64F16Widen(nil, dst, alHead(args), nil, lm, vm, fr, dm, st)
	} else if alEqual(op, "l.f16.narrow") {
		return xaBeX64F16NarrowS(dst, alHead(args), lm, vm, fr, dm, st)
	} else if alEqual(op, "v.f16.widen") {
		return xaBeX64F16Widen(
			true,
			dst,
			alHead(args),
			alEqual(nth(1, args), []any{alSym("imm-i"), 1}),
			lm,
			vm,
			fr,
			dm,
			st,
		)
	} else {
		return xaBeX64F16NarrowV(dst, alHead(args), nth(1, args), lm, vm, fr, dm, st)
	}
}

// Use a negated-product FMA for scalar subtraction so input NaN signs are not changed before propagation.
func xaBeX64EmitHwFmaEx(packedP any, subP any, ety any, dst any, opA any, opB any, opC any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dx := xaBeX64OpXmmId(dst)
	ax := xaBeX64OpXmmReg(opA, locMap, vmap, fr)
	bx := xaBeX64OpXmmReg(opB, locMap, vmap, fr)
	cx := xaBeX64OpXmmReg(opC, locMap, vmap, fr)
	rd := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, []any{ax, bx, cx}) }()
	forbid := []any{rd, ax, bx, cx}
	saveA := ((ax < 0) || ((ax == rd) && (!(cx == rd))))
	ra := func() any { if alTruthy(saveA) { return xaBeX64PickXmmTemp(fr, forbid) }; return ax }()
	sameAb := alAnd(saveA, func() any { return alEqual(opA, opB) })
	saveB := ((!alTruthy(sameAb)) && ((bx < 0) || ((bx == rd) && (!(cx == rd)))))
	rb := func() any {
		if alTruthy(sameAb) {
			return ra
		} else if alTruthy(saveB) {
			return xaBeX64PickXmmTemp(fr, alCons(ra, forbid))
		} else {
			return bx
		}
	}()
	saved := xaAppendFast(
		func() any { if ((dx < 0) && (!(alTruthy(xaBeX64XmmFreeP(fr, rd))))) { return []any{rd} }; return nil }(),
		xaAppendFast(
			func() any { if (alTruthy(saveA) && (!(alTruthy(xaBeX64XmmFreeP(fr, ra))))) { return []any{ra} }; return nil }(),
			func() any { if (alTruthy(saveB) && (!(alTruthy(xaBeX64XmmFreeP(fr, rb))))) { return []any{rb} }; return nil }(),
		),
	)
	nb := alWrap((xaListLen(saved) * func() any { if alTruthy(xaBeX64FrHasSimd(fr)) { return 32 }; return 16 }()))
	s0 := func() any {
		if alTruthy(saved) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{12, 4, nb}, __th_1)
			return xaBeX64FpxSave(saved, 0, true, fr, __th_2)
		} else {
			return st
		}
	}()
	s1 := func() any { if alTruthy(saveA) { return xaBeX64LoadOpXmmTyped(opA, ety, ra, locMap, vmap, fr, dataMap, s0) }; return s0 }()
	s2 := func() any { if alTruthy(saveB) { return xaBeX64LoadOpXmmTyped(opB, ety, rb, locMap, vmap, fr, dataMap, s1) }; return s1 }()
	opc := func() any {
		if alTruthy(packedP) {
			if alEqual(ety, "f32") {
				return 125
			} else {
				return 110
			}
		} else if alTruthy(subP) {
			if alEqual(ety, "f32") {
				return 216
			} else {
				return 215
			}
		} else if alEqual(ety, "f32") {
			return 162
		} else {
			return 161
		}
	}()
	s3 := func() any {
		__th_1 := s2
		__th_2 := xaBeX64LoadOpXmmTyped(opC, ety, rd, locMap, vmap, fr, dataMap, __th_1)
		return xaBeX64Emit(
			func() any { if alTruthy(packedP) { return []any{opc, rd, ra, rb, 0} }; return []any{opc, rd, ra, rb} }(),
			__th_2,
		)
	}()
	s4 := xaBeX64StoreXmm(dst, rd, fr, s3)
	if alTruthy(saved) {
		__th_1 := s4
		__th_2 := xaBeX64FpxSave(saved, 0, nil, fr, __th_1)
		return xaBeX64Emit([]any{11, 4, nb}, __th_2)
	} else {
		return s4
	}
}

// Select the feature-marked 128-bit FP FMA or the unchanged integer lane emulation.
func xaBeX64EmitVFma(ins any, d0Xloc any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	opA := nth(0, args)
	opB := nth(1, args)
	opC := nth(2, args)
	vty := xaAirVOpType(opA, valtbl)
	vi := xaBeX64VecInfo(vty)
	ety := nth(0, vi)
	lanes := nth(1, vi)
	if ((alEqual(ety, "f64") && (lanes == 2)) || (alEqual(ety, "f32") && (lanes == 4))) {
		xaBeX64FpxRequire(ins, "fma3")
		return xaBeX64EmitHwFmaEx(true, nil, ety, d0Xloc, opA, opB, opC, locMap, vmap, fr, dataMap, st)
	} else if alTruthy(xaAirVFloatTypeP(ety)) {
		panic("x64 FP v.fma has no legal native lowering")
	} else {
		return xaBeX64EmitVLaneOp("v.fma", d0Xloc, vty, opA, opB, opC, locMap, vmap, fr, dataMap, st)
	}
}

// Extract the high-byte sign bit of each multi-byte lane from a pmovmskb result into consecutive low bits.
func xaBeX64PackMovemaskLoop(idx any, lanes any, eb any, rd any, tmp0 any, st any) any {
	if (idx >= lanes) {
		return st
	} else {
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{2, 11, 5, tmp0}, __th_1)
			__th_3 := xaBeX64Emit([]any{35, 11, alWrap((alWrap((idx * eb)) + alWrap((eb - 1))))}, __th_2)
			return xaBeX64Emit([]any{31, 11, 1}, __th_3)
		}()
		return xaBeX64PackMovemaskLoop(
			alWrap((idx + 1)),
			lanes,
			eb,
			rd,
			tmp0,
			func() any {
				if (idx == 0) {
					return xaBeX64Emit([]any{25, rd, 11}, st1)
				} else {
					__th_1 := st1
					__th_2 := xaBeX64Emit([]any{34, 11, idx}, __th_1)
					return xaBeX64Emit([]any{25, rd, 11}, __th_2)
				}
			}(),
		)
	}
}

// Lower v.movemask via SSE2 `pmovmskb`, masking for sub-16-byte vectors or packing wider-lane sign bits.
func xaBeX64EmitVMovemask(d0Xloc any, srcOp any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vty := xaAirVOpType(srcOp, valtbl)
	vi := xaBeX64VecInfo(vty)
	lanes := nth(1, vi)
	eb := nth(2, vi)
	dg := xaBeX64OpGprId(d0Xloc)
	t0 := func() any { if (dg >= 0) { return dg }; return xaBeX64PickGprTemp(nil) }()
	tx := xaBeX64PickXmmTemp(fr, nil)
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	s0 := func() any { if (dg < 0) { return xaBeX64Emit([]any{3, 5, tmp1, t0}, st) }; return st }()
	s1 := func() any {
		__th_1 := s0
		__th_2 := xaBeX64Emit([]any{98, 5, tmp0, tx}, __th_1)
		__th_3 := xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_2)
		__th_4 := xaBeX64Emit([]any{84, t0, tx}, __th_3)
		return xaBeX64Emit([]any{97, tx, 5, tmp0}, __th_4)
	}()
	s2 := func() any {
		if (eb == 1) {
			lmask := alWrap((alWrap(alShl(1, lanes)) - 1))
			if (lanes < 16) {
				return xaBeX64Emit([]any{31, t0, lmask}, s1)
			} else {
				return s1
			}
		} else {
			__th_1 := s1
			__th_2 := xaBeX64Emit([]any{3, 5, tmp0, t0}, __th_1)
			__th_3 := xaBeX64Emit([]any{4, t0, 0}, __th_2)
			return xaBeX64PackMovemaskLoop(0, lanes, eb, t0, tmp0, __th_3)
		}
	}()
	s3 := xaBeX64StoreGpr(d0Xloc, t0, s2)
	if (dg < 0) {
		return xaBeX64Emit([]any{2, t0, 5, tmp1}, s3)
	} else {
		return s3
	}
}

// Emit one horizontal floating-point reduction step (add, mul, or NaN-propagating min/max) on XMM accumulators.
func xaBeX64SimdRedFloatStep(rop any, ety any, dX any, tx any, t2 any, st any) any {
	s0 := func() any {
		if alEqual(ety, "f32") {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{114, t2, 5, dX}, __th_1)
			return xaBeX64Emit([]any{116, t2, t2}, __th_2)
		} else {
			return xaBeX64Emit([]any{95, t2, 5, dX}, st)
		}
	}()
	if alEqual(rop, "mul") {
		return xaBeX64Emit([]any{88, tx, t2}, s0)
	} else if (alEqual(rop, "min") || alEqual(rop, "max")) {
		lskR := xaBeX64NewLbl(".Lvrfs_", s0)
		lsk := alHead(lskR)
		lcpR := xaBeX64NewLbl(".Lvrfc_", alTail(lskR))
		lcp := alHead(lcpR)
		cc := func() any { if alEqual(rop, "min") { return "ae" }; return "be" }()
		__th_1 := alTail(lcpR)
		__th_2 := xaBeX64Emit([]any{91, tx, tx}, __th_1)
		__th_3 := xaBeX64Emit([]any{5, "b", lsk}, __th_2)
		__th_4 := xaBeX64Emit([]any{91, t2, t2}, __th_3)
		__th_5 := xaBeX64Emit([]any{5, "b", lcp}, __th_4)
		__th_6 := xaBeX64Emit([]any{91, t2, tx}, __th_5)
		__th_7 := xaBeX64Emit([]any{5, cc, lsk}, __th_6)
		__th_8 := xaBeX64Emit([]any{0, lcp}, __th_7)
		__th_9 := xaBeX64Emit([]any{94, tx, t2}, __th_8)
		return xaBeX64Emit([]any{0, lsk}, __th_9)
	} else {
		return xaBeX64Emit([]any{86, tx, t2}, s0)
	}
}

// Unroll horizontal floating-point vector reduction across lanes 1..N-1.
func xaBeX64SimdRedFloatLoop(rop any, ety any, idx any, lanes any, eb any, tmp0 any, tx any, t2 any, st any) any {
	if (idx >= lanes) {
		return st
	} else {
		return xaBeX64SimdRedFloatLoop(
			rop,
			ety,
			alWrap((idx + 1)),
			lanes,
			eb,
			tmp0,
			tx,
			t2,
			xaBeX64SimdRedFloatStep(rop, ety, alWrap((tmp0 + alWrap((idx * eb)))), tx, t2, st),
		)
	}
}

// Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes 1..N-1.
func xaBeX64SimdRedIntLoop(rop any, ety any, idx any, lanes any, eb any, tmp0 any, rAcc any, st any) any {
	if (idx >= lanes) {
		return st
	} else {
		dX := alWrap((tmp0 + alWrap((idx * eb))))
		s1 := func() any {
			if alEqual(ety, "i8") {
				return xaBeX64Emit([]any{38, 11, 5, dX}, st)
			} else if alEqual(ety, "i16") {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{38, 11, 5, dX}, __th_1)
				__th_3 := xaBeX64Emit([]any{18, rAcc}, __th_2)
				__th_4 := xaBeX64Emit([]any{38, rAcc, 5, alWrap((dX + 1))}, __th_3)
				__th_5 := xaBeX64Emit([]any{34, rAcc, 8}, __th_4)
				__th_6 := xaBeX64Emit([]any{25, 11, rAcc}, __th_5)
				return xaBeX64Emit([]any{19, rAcc}, __th_6)
			} else if alEqual(ety, "i32") {
				return xaBeX64Emit([]any{135, 11, 5, dX}, st)
			} else {
				return xaBeX64Emit([]any{2, 11, 5, dX}, st)
			}
		}()
		sh := func() any {
			if alEqual(ety, "i8") {
				return 56
			} else if alEqual(ety, "i16") {
				return 48
			} else if alEqual(ety, "i32") {
				return 32
			} else {
				return 0
			}
		}()
		s2 := func() any {
			if ((alEqual(rop, "min") || alEqual(rop, "max")) && (sh > 0)) {
				__th_1 := s1
				__th_2 := xaBeX64Emit([]any{34, 11, sh}, __th_1)
				return xaBeX64Emit([]any{36, 11, sh}, __th_2)
			} else {
				return s1
			}
		}()
		s3 := func() any {
			if alEqual(rop, "mul") {
				return xaBeX64Emit([]any{37, rAcc, 11}, s2)
			} else if alEqual(rop, "and") {
				return xaBeX64Emit([]any{26, rAcc, 11}, s2)
			} else if alEqual(rop, "or") {
				return xaBeX64Emit([]any{25, rAcc, 11}, s2)
			} else if alEqual(rop, "xor") {
				return xaBeX64Emit([]any{27, rAcc, 11}, s2)
			} else if alEqual(rop, "min") {
				__th_1 := s2
				__th_2 := xaBeX64Emit([]any{22, 11, rAcc}, __th_1)
				return xaBeX64Emit([]any{76, "l", rAcc, 11}, __th_2)
			} else if alEqual(rop, "max") {
				__th_1 := s2
				__th_2 := xaBeX64Emit([]any{22, 11, rAcc}, __th_1)
				return xaBeX64Emit([]any{76, "g", rAcc, 11}, __th_2)
			} else {
				return xaBeX64Emit([]any{23, rAcc, 11}, s2)
			}
		}()
		return xaBeX64SimdRedIntLoop(rop, ety, alWrap((idx + 1)), lanes, eb, tmp0, rAcc, s3)
	}
}

// Lower v.reduce by spilling the vector to tmp0 and folding all lanes into a scalar GPR or XMM result.
func xaBeX64EmitVReduce(d0Xloc any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	a0 := alHead(args)
	hasRop := (pairp(args) && alEq(xaAirVOpTag(a0), alSym("imm-sym")))
	rop := func() any { if alTruthy(hasRop) { return stringDowncase(xaAirVOpArg1(a0)) }; return "add" }()
	rem := func() any { if alTruthy(hasRop) { return alTail(args) }; return args }()
	hasTy := (pairp(rem) && alEq(xaAirVOpTag(alHead(rem)), alSym("imm-type")))
	srcOp := func() any { if alTruthy(hasTy) { return nth(1, rem) }; return alHead(rem) }()
	vty := xaAirVOpType(srcOp, valtbl)
	vi := xaBeX64VecInfo(vty)
	ety := nth(0, vi)
	lanes := nth(1, vi)
	eb := nth(2, vi)
	isFl := (alEqual(ety, "f64") || alEqual(ety, "f32"))
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	tx := func() any { if (xaBeX64OpXmmId(d0Xloc) >= 0) { return xaBeX64OpXmmId(d0Xloc) }; return xaBeX64PickXmmTemp(fr, nil) }()
	if alTruthy(isFl) {
		dx := xaBeX64OpXmmId(d0Xloc)
		t2 := xaBeX64PickXmmTemp(fr, []any{tx})
		s0 := func() any { if (dx < 0) { return xaBeX64Emit([]any{98, 5, tmp1, tx}, st) }; return st }()
		s1 := func() any {
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{12, 4, 16}, __th_1)
			__th_3 := xaBeX64Emit([]any{98, 4, 0, t2}, __th_2)
			__th_4 := xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_3)
			return xaBeX64Emit([]any{98, 5, tmp0, tx}, __th_4)
		}()
		s2 := func() any {
			if alEqual(ety, "f32") {
				__th_1 := s1
				return xaBeX64Emit([]any{116, tx, tx}, __th_1)
			} else {
				return s1
			}
		}()
		s3 := xaBeX64SimdRedFloatLoop(rop, ety, 1, lanes, eb, tmp0, tx, t2, s2)
		s4 := func() any { if alEqual(ety, "f32") { return xaBeX64Emit([]any{117, tx, tx}, s3) }; return s3 }()
		s5 := func() any {
			__th_1 := s4
			__th_2 := xaBeX64Emit([]any{97, t2, 4, 0}, __th_1)
			__th_3 := xaBeX64Emit([]any{11, 4, 16}, __th_2)
			return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
		}()
		if (dx < 0) {
			return xaBeX64Emit([]any{97, tx, 5, tmp1}, s5)
		} else {
			return s5
		}
	} else {
		dg := xaBeX64OpGprId(d0Xloc)
		rd := func() any { if (dg >= 0) { return dg }; return xaBeX64PickGprTemp(nil) }()
		s0 := func() any { if (dg < 0) { return xaBeX64Emit([]any{3, 5, tmp1, rd}, st) }; return st }()
		s1 := func() any {
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{12, 4, 16}, __th_1)
			__th_3 := xaBeX64Emit([]any{98, 4, 0, tx}, __th_2)
			__th_4 := xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_3)
			__th_5 := xaBeX64Emit([]any{98, 5, tmp0, tx}, __th_4)
			__th_6 := xaBeX64Emit([]any{97, tx, 4, 0}, __th_5)
			return xaBeX64Emit([]any{11, 4, 16}, __th_6)
		}()
		s2 := func() any {
			if alEqual(ety, "i8") {
				return xaBeX64Emit([]any{38, rd, 5, tmp0}, s1)
			} else if alEqual(ety, "i16") {
				__th_1 := s1
				__th_2 := xaBeX64Emit([]any{38, rd, 5, tmp0}, __th_1)
				__th_3 := xaBeX64Emit([]any{38, 11, 5, alWrap((tmp0 + 1))}, __th_2)
				__th_4 := xaBeX64Emit([]any{34, 11, 8}, __th_3)
				return xaBeX64Emit([]any{25, rd, 11}, __th_4)
			} else if alEqual(ety, "i32") {
				return xaBeX64Emit([]any{135, rd, 5, tmp0}, s1)
			} else {
				return xaBeX64Emit([]any{2, rd, 5, tmp0}, s1)
			}
		}()
		sh := func() any {
			if alEqual(ety, "i8") {
				return 56
			} else if alEqual(ety, "i16") {
				return 48
			} else if alEqual(ety, "i32") {
				return 32
			} else {
				return 0
			}
		}()
		s2b := func() any {
			if ((alEqual(rop, "min") || alEqual(rop, "max")) && (sh > 0)) {
				__th_1 := s2
				__th_2 := xaBeX64Emit([]any{34, rd, sh}, __th_1)
				return xaBeX64Emit([]any{36, rd, sh}, __th_2)
			} else {
				return s2
			}
		}()
		s3 := xaBeX64SimdRedIntLoop(rop, ety, 1, lanes, eb, tmp0, rd, s2b)
		s4 := xaBeX64WrapRegWidth(rd, ety, true, s3)
		s5 := xaBeX64StoreGpr(d0Xloc, rd, s4)
		if (dg < 0) {
			return xaBeX64Emit([]any{2, rd, 5, tmp1}, s5)
		} else {
			return s5
		}
	}
}

// Test whether an AIR opcode name is one of the 10 integer comparison ops (l.eq..l.uge).
func xaBeX64CmpOpP(opstr any) any {
	n := alLen(opstr)
	if ((n < 4) || (n > 5) || (!(alAt(opstr, 0) == 108))) {
		return nil
	} else {
		__xar_case_k := alAt(opstr, 2)
		switch __xar_case_k {
		case 101:
			return alEqual(opstr, "l.eq")
		case 110:
			return alEqual(opstr, "l.ne")
		case 108:
			return (alEqual(opstr, "l.lt") || alEqual(opstr, "l.le"))
		case 103:
			return (alEqual(opstr, "l.gt") || alEqual(opstr, "l.ge"))
		case 117:
			return (alEqual(opstr, "l.ult") ||
				alEqual(opstr, "l.ule") ||
				alEqual(opstr, "l.ugt") ||
				alEqual(opstr, "l.uge"))
		default:
			return nil
		}
	}
}

// Map an AIR integer comparison opcode to its x86-64 condition code string (e, ne, l, le, g, ge, b, be, a, ae).
func xaBeX64CmpOpCc(opstr any) any {
	if alEqual(opstr, "l.eq") {
		return "e"
	} else if alEqual(opstr, "l.ne") {
		return "ne"
	} else if alEqual(opstr, "l.lt") {
		return "l"
	} else if alEqual(opstr, "l.le") {
		return "le"
	} else if alEqual(opstr, "l.gt") {
		return "g"
	} else if alEqual(opstr, "l.ge") {
		return "ge"
	} else if alEqual(opstr, "l.ult") {
		return "b"
	} else if alEqual(opstr, "l.ule") {
		return "be"
	} else if alEqual(opstr, "l.ugt") {
		return "a"
	} else {
		return "ae"
	}
}

// Return an operand's allocated GPR id if it is a GPR-resident vreg, or -1.
func xaBeX64SelOpGpr(op any, locMap any, vmap any, fr any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr))
	} else {
		return -1
	}
}

// Check whether a select arm can feed branchless cmovcc (either a constant or a GPR-resident vreg).
func xaBeX64SelArmOkP(op any, locMap any, vmap any, fr any) any {
	return ((!(alEq(xaAirVOpTag(op), alSym("var")))) || (xaBeX64SelOpGpr(op, locMap, vmap, fr) >= 0))
}

// Check whether materializing a constant operand leaves RFLAGS untouched (avoiding `add` on string tags).
func xaBeX64ConstFlagsSafeP(op any) any {
	tag := xaAirVOpTag(op)
	return (alEq(tag, alSym("imm-nil")) ||
		alEq(tag, alSym("imm-t")) ||
		alEq(tag, alSym("imm-i")) ||
		alEq(tag, alSym("imm-sym")) ||
		(alEq(tag, alSym("imm-str")) && (alLen(xaAirVOpArg1(op)) == 0)))
}

// Load a select arm (already in a GPR or constant) into a target GPR for branchless cmov setup.
func xaBeX64EmitSelLoadGpr(op any, reg any, gprId any, dataMap any, st any) any {
	if (gprId >= 0) {
		if (reg == gprId) {
			return st
		} else {
			return xaBeX64Emit([]any{1, reg, gprId}, st)
		}
	} else {
		return xaBeX64LoadConstReg(op, reg, nil, dataMap, st)
	}
}

// Emit the minimal branchless `cmovcc` sequence given RFLAGS set from the select condition and aliasing info.
func xaBeX64EmitSelCmov(dg any, opT any, tg any, opF any, fg any, dataMap any, st any) any {
	if ((dg == tg) && (dg == fg)) {
		return st
	} else if (dg == tg) {
		st1 := func() any { if (fg >= 0) { return st }; return xaBeX64LoadConstReg(opF, 11, nil, dataMap, st) }()
		return xaBeX64Emit([]any{76, "e", dg, func() any { if (fg >= 0) { return fg }; return 11 }()}, st1)
	} else if (dg == fg) {
		st1 := func() any { if (tg >= 0) { return st }; return xaBeX64LoadConstReg(opT, 11, nil, dataMap, st) }()
		return xaBeX64Emit([]any{76, "ne", dg, func() any { if (tg >= 0) { return tg }; return 11 }()}, st1)
	} else {
		st1 := xaBeX64EmitSelLoadGpr(opF, dg, fg, dataMap, st)
		st2 := func() any { if (tg >= 0) { return st1 }; return xaBeX64LoadConstReg(opT, 11, nil, dataMap, st1) }()
		return xaBeX64Emit([]any{76, "ne", dg, func() any { if (tg >= 0) { return tg }; return 11 }()}, st2)
	}
}

// True when resolved location `xloc` is an 8-byte scalar GPR or stack slot (never an XMM/SIMD vector).
// local
func xaBeX64SelScalarXlocP(xloc any) any {
	return (pairp(xloc) && (alEq(alHead(xloc), alSym("gpr")) || alEq(alHead(xloc), alSym("mem"))))
}

// True when select arm `op` is a scalar constant, GPR, or 8-byte stack slot eligible for branchless `cmovcc`.
// local
func xaBeX64SelScalarOpP(op any, locMap any, vmap any, fr any) any {
	return alOr(
		(!(alEq(xaAirVOpTag(op), alSym("var")))),
		func() any {
			return xaBeX64SelScalarXlocP(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr))
		},
	)
}

// Branchless `cmovcc` fallback for scalar `l.select` when arms or dst are spilled or constants clobber RFLAGS:
// preserves constant-time `l.select` semantics under register pressure (matching AArch64 `csel`).
// local
func xaBeX64EmitSelCmovSpill(d0Xloc any, opC any, opT any, opF any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeX64OpGprId(d0Xloc)
	cg := xaBeX64SelOpGpr(opC, locMap, vmap, fr)
	tg := xaBeX64SelOpGpr(opT, locMap, vmap, fr)
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	tmp2 := xaBeX64FrTmp2(fr)
	if ((dg >= 0) && (cg >= 0) && (!(cg == dg)) && (!(cg == 11))) {
		if (tg == dg) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opF, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{28, cg, cg}, __th_2)
			return xaBeX64Emit([]any{76, "e", dg, 11}, __th_3)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opF, dg, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64LoadOpGpr(opT, 11, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeX64Emit([]any{28, cg, cg}, __th_3)
			return xaBeX64Emit([]any{76, "ne", dg, 11}, __th_4)
		}
	} else if (dg >= 0) {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(opC, 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{3, 5, tmp2, 11}, __th_2)
		__th_4 := xaBeX64LoadOpGpr(opT, 11, locMap, vmap, fr, nil, dataMap, __th_3)
		__th_5 := xaBeX64Emit([]any{3, 5, tmp1, 11}, __th_4)
		__th_6 := xaBeX64LoadOpGpr(opF, dg, locMap, vmap, fr, nil, dataMap, __th_5)
		__th_7 := xaBeX64Emit([]any{2, 11, 5, tmp2}, __th_6)
		__th_8 := xaBeX64Emit([]any{28, 11, 11}, __th_7)
		__th_9 := xaBeX64Emit([]any{2, 11, 5, tmp1}, __th_8)
		return xaBeX64Emit([]any{76, "ne", dg, 11}, __th_9)
	} else {
		rd := xaBeX64PickGprTemp(nil)
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(opC, 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{3, 5, tmp2, 11}, __th_2)
		__th_4 := xaBeX64LoadOpGpr(opT, 11, locMap, vmap, fr, nil, dataMap, __th_3)
		__th_5 := xaBeX64Emit([]any{3, 5, tmp1, 11}, __th_4)
		__th_6 := xaBeX64LoadOpGpr(opF, 11, locMap, vmap, fr, nil, dataMap, __th_5)
		__th_7 := xaBeX64Emit([]any{3, 5, tmp0, rd}, __th_6)
		__th_8 := xaBeX64Emit([]any{1, rd, 11}, __th_7)
		__th_9 := xaBeX64Emit([]any{2, 11, 5, tmp2}, __th_8)
		__th_10 := xaBeX64Emit([]any{28, 11, 11}, __th_9)
		__th_11 := xaBeX64Emit([]any{2, 11, 5, tmp1}, __th_10)
		__th_12 := xaBeX64Emit([]any{76, "ne", rd, 11}, __th_11)
		__th_13 := xaBeX64Emit([]any{1, 11, rd}, __th_12)
		__th_14 := xaBeX64Emit([]any{2, rd, 5, tmp0}, __th_13)
		return xaBeX64StoreGpr(d0Xloc, 11, __th_14)
	}
}

// Fallback lowering for l.select (uses branchless cmovcc for all scalar selects; triggers framed retry when tmp0..2 needed).
func xaBeX64EmitSelBranch(d0Xloc any, opC any, opT any, opF any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (alTruthy(xaBeX64SelScalarXlocP(d0Xloc)) &&
		alTruthy(xaBeX64SelScalarOpP(opT, locMap, vmap, fr)) &&
		alTruthy(xaBeX64SelScalarOpP(opF, locMap, vmap, fr))) {
		return xaBeX64EmitSelCmovSpill(d0Xloc, opC, opT, opF, locMap, vmap, fr, dataMap, st)
	} else {
		lfR := xaBeX64NewLbl(".Lself_", st)
		lf := alHead(lfR)
		ldnR := xaBeX64NewLbl(".Lseldn_", alTail(lfR))
		ldn := alHead(ldnR)
		__th_1 := alTail(ldnR)
		__th_2 := xaBeX64LoadOpGpr(opC, 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{28, 11, 11}, __th_2)
		__th_4 := xaBeX64Emit([]any{5, "e", lf}, __th_3)
		__th_5 := xaBeX64MoveOpToXloc(d0Xloc, opT, locMap, vmap, fr, nil, dataMap, __th_4)
		__th_6 := xaBeX64Emit([]any{7, ldn}, __th_5)
		__th_7 := xaBeX64Emit([]any{0, lf}, __th_6)
		__th_8 := xaBeX64MoveOpToXloc(d0Xloc, opF, locMap, vmap, fr, nil, dataMap, __th_7)
		return xaBeX64Emit([]any{0, ldn}, __th_8)
	}
}

// Lower l.select: use branchless `test` + `cmovcc` when safe (handling dst==cond/true/false aliases), else branch.
func xaBeX64EmitSelect(d0Xloc any, opC any, opT any, opF any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeX64OpGprId(d0Xloc)
	if (!((dg >= 0) &&
		alTruthy(xaBeX64SelArmOkP(opT, locMap, vmap, fr)) &&
		alTruthy(xaBeX64SelArmOkP(opF, locMap, vmap, fr)))) {
		return xaBeX64EmitSelBranch(d0Xloc, opC, opT, opF, locMap, vmap, fr, dataMap, st)
	} else {
		tg := xaBeX64SelOpGpr(opT, locMap, vmap, fr)
		fg := xaBeX64SelOpGpr(opF, locMap, vmap, fr)
		cg := xaBeX64SelOpGpr(opC, locMap, vmap, fr)
		safeT := alOr((tg >= 0), func() any { return xaBeX64ConstFlagsSafeP(opT) })
		safeF := alOr((fg >= 0), func() any { return xaBeX64ConstFlagsSafeP(opF) })
		if (alTruthy(safeT) && alTruthy(safeF)) {
			st1 := func() any {
				if (cg >= 0) {
					return xaBeX64Emit([]any{28, cg, cg}, st)
				} else {
					__th_1 := st
					__th_2 := xaBeX64LoadOpGpr(opC, 11, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeX64Emit([]any{28, 11, 11}, __th_2)
				}
			}()
			return xaBeX64EmitSelCmov(dg, opT, tg, opF, fg, dataMap, st1)
		} else if ((cg >= 0) && (!(cg == dg))) {
			if ((dg == tg) && (dg == fg)) {
				return st
			} else if (dg == tg) {
				st1 := func() any { if (fg >= 0) { return st }; return xaBeX64LoadConstReg(opF, 11, nil, dataMap, st) }()
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{28, cg, cg}, __th_1)
				return xaBeX64Emit([]any{76, "e", dg, func() any { if (fg >= 0) { return fg }; return 11 }()}, __th_2)
			} else if (dg == fg) {
				st1 := func() any { if (tg >= 0) { return st }; return xaBeX64LoadConstReg(opT, 11, nil, dataMap, st) }()
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{28, cg, cg}, __th_1)
				return xaBeX64Emit([]any{76, "ne", dg, func() any { if (tg >= 0) { return tg }; return 11 }()}, __th_2)
			} else {
				st1 := xaBeX64EmitSelLoadGpr(opF, dg, fg, dataMap, st)
				st2 := func() any { if (tg >= 0) { return st1 }; return xaBeX64LoadConstReg(opT, 11, nil, dataMap, st1) }()
				__th_1 := st2
				__th_2 := xaBeX64Emit([]any{28, cg, cg}, __th_1)
				return xaBeX64Emit([]any{76, "ne", dg, func() any { if (tg >= 0) { return tg }; return 11 }()}, __th_2)
			}
		} else {
			return xaBeX64EmitSelBranch(d0Xloc, opC, opT, opF, locMap, vmap, fr, dataMap, st)
		}
	}
}

// Emit unrolled 8-byte load/store pairs (rsi -> rdi via r11) for small constant-length l.memcpy.
func xaBeX64EmitMemcpyImmQwords(off any, rem any, st any) any {
	if (rem < 8) {
		return alCons(off, st)
	} else {
		return xaBeX64EmitMemcpyImmQwords(
			alWrap((off + 8)),
			alWrap((rem - 8)),
			func() any {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{2, 11, 6, off}, __th_1)
				return xaBeX64Emit([]any{3, 7, off, 11}, __th_2)
			}(),
		)
	}
}

// Emit unrolled 1-byte load/store pairs for trailing bytes (<4) of a constant-length l.memcpy.
func xaBeX64EmitMemcpyImmBytes(off any, rem any, st any) any {
	if (rem <= 0) {
		return st
	} else {
		return xaBeX64EmitMemcpyImmBytes(
			alWrap((off + 1)),
			alWrap((rem - 1)),
			func() any {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{38, 11, 6, off}, __th_1)
				return xaBeX64Emit([]any{39, 7, off, 11}, __th_2)
			}(),
		)
	}
}

// Emit a load-all-before-store copy for constant l.memcpy <= 32B (using only rdi/rsi/rdx/rcx/r11 already
// clobbered by l.memcpy for overlap consistency), and unrolled 8B/4B/1B chunks for 33..64B.
func xaBeX64EmitMemcpyImm(off any, rem any, st any) any {
	if (rem <= 0) {
		return st
	} else if (rem == 1) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{38, 11, 6, off}, __th_1)
		return xaBeX64Emit([]any{39, 7, off, 11}, __th_2)
	} else if (rem <= 3) {
		s1 := func() any {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{38, 11, 6, off}, __th_1)
			return xaBeX64Emit([]any{38, 1, 6, alWrap((off + 1))}, __th_2)
		}()
		if (rem == 2) {
			__th_1 := s1
			__th_2 := xaBeX64Emit([]any{39, 7, off, 11}, __th_1)
			return xaBeX64Emit([]any{39, 7, alWrap((off + 1)), 1}, __th_2)
		} else {
			__th_1 := s1
			__th_2 := xaBeX64Emit([]any{38, 2, 6, alWrap((off + 2))}, __th_1)
			__th_3 := xaBeX64Emit([]any{39, 7, off, 11}, __th_2)
			__th_4 := xaBeX64Emit([]any{39, 7, alWrap((off + 1)), 1}, __th_3)
			return xaBeX64Emit([]any{39, 7, alWrap((off + 2)), 2}, __th_4)
		}
	} else if (rem == 4) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{135, 11, 6, off}, __th_1)
		return xaBeX64Emit([]any{136, 7, off, 11}, __th_2)
	} else if (rem <= 7) {
		t4 := alWrap((off + alWrap((rem - 4))))
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{135, 11, 6, off}, __th_1)
		__th_3 := xaBeX64Emit([]any{135, 1, 6, t4}, __th_2)
		__th_4 := xaBeX64Emit([]any{136, 7, off, 11}, __th_3)
		return xaBeX64Emit([]any{136, 7, t4, 1}, __th_4)
	} else if (rem == 8) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{2, 11, 6, off}, __th_1)
		return xaBeX64Emit([]any{3, 7, off, 11}, __th_2)
	} else if (rem <= 16) {
		t8 := alWrap((off + alWrap((rem - 8))))
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{2, 11, 6, off}, __th_1)
		__th_3 := xaBeX64Emit([]any{2, 1, 6, t8}, __th_2)
		__th_4 := xaBeX64Emit([]any{3, 7, off, 11}, __th_3)
		return xaBeX64Emit([]any{3, 7, t8, 1}, __th_4)
	} else if (rem <= 24) {
		t8 := alWrap((off + alWrap((rem - 8))))
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{2, 11, 6, off}, __th_1)
		__th_3 := xaBeX64Emit([]any{2, 1, 6, alWrap((off + 8))}, __th_2)
		__th_4 := xaBeX64Emit([]any{2, 2, 6, t8}, __th_3)
		__th_5 := xaBeX64Emit([]any{3, 7, off, 11}, __th_4)
		__th_6 := xaBeX64Emit([]any{3, 7, alWrap((off + 8)), 1}, __th_5)
		return xaBeX64Emit([]any{3, 7, t8, 2}, __th_6)
	} else if (rem <= 32) {
		t8 := alWrap((off + alWrap((rem - 8))))
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{2, 11, 6, off}, __th_1)
		__th_3 := xaBeX64Emit([]any{2, 1, 6, alWrap((off + 8))}, __th_2)
		__th_4 := xaBeX64Emit([]any{2, 2, 6, alWrap((off + 16))}, __th_3)
		__th_5 := xaBeX64Emit([]any{2, 6, 6, t8}, __th_4)
		__th_6 := xaBeX64Emit([]any{3, 7, off, 11}, __th_5)
		__th_7 := xaBeX64Emit([]any{3, 7, alWrap((off + 8)), 1}, __th_6)
		__th_8 := xaBeX64Emit([]any{3, 7, alWrap((off + 16)), 2}, __th_7)
		return xaBeX64Emit([]any{3, 7, t8, 6}, __th_8)
	} else {
		qr := xaBeX64EmitMemcpyImmQwords(off, rem, st)
		off1 := alHead(qr)
		st1 := alTail(qr)
		rem1 := (rem & 7)
		has4 := (rem1 >= 4)
		st2 := func() any {
			if alTruthy(has4) {
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{135, 11, 6, off1}, __th_1)
				return xaBeX64Emit([]any{136, 7, off1, 11}, __th_2)
			} else {
				return st1
			}
		}()
		return xaBeX64EmitMemcpyImmBytes(
			func() any { if alTruthy(has4) { return alWrap((off1 + 4)) }; return off1 }(),
			func() any { if alTruthy(has4) { return alWrap((rem1 - 4)) }; return rem1 }(),
			st2,
		)
	}
}

// XMM register id of a vector var operand, or -1 (a spilled vreg or a constant).
func xaBeX64VOpXid(op any, locMap any, vmap any, fr any) any {
	if (pairp(op) && alEq(xaAirVOpTag(op), alSym("var"))) {
		return xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr))
	} else {
		return -1
	}
}

// Byte width of an AIR vector type, or 0 for a non-vector type.
func xaBeX64VBytes(vty any) any {
	if (pairp(vty) && alEq(alHead(vty), alSym("vec"))) {
		return nth(3, xaBeX64VecInfo(vty))
	} else {
		return 0
	}
}

// Opcode of a register-resident vector binop: 3-operand VEX for 32-byte vectors (AVX/AVX2; the bitwise `v.or` /
// integer-lane `v.xor` are vpor / vpxor for every lane width) and 2-address SSE2/SSE for 16-byte vectors; nil for a
// lane type without a native form (the lane-emulation lowering handles it).
func xaBeX64VBinopOpc(opstr any, ety any, tb any) any {
	if (tb == 32) {
		if alEqual(opstr, "v.add") {
			if alEqual(ety, "f64") {
				return 108
			} else if alEqual(ety, "f32") {
				return 123
			} else if alEqual(ety, "i32") {
				return 129
			} else if alEqual(ety, "i64") {
				return 172
			} else {
				return nil
			}
		} else if alEqual(opstr, "v.sub") {
			if alEqual(ety, "f64") {
				return 212
			} else {
				return nil
			}
		} else if alEqual(opstr, "v.mul") {
			if alEqual(ety, "f64") {
				return 109
			} else if alEqual(ety, "f32") {
				return 124
			} else if alEqual(ety, "i32") {
				return 130
			} else {
				return nil
			}
		} else if alEqual(opstr, "v.div") {
			if alEqual(ety, "f64") {
				return 213
			} else {
				return nil
			}
		} else if alEqual(opstr, "v.cmpeq") {
			if alEqual(ety, "i8") {
				return 131
			} else if alEqual(ety, "f64") {
				return alSym("vcmpeqpd")
			} else {
				return nil
			}
		} else if alEqual(opstr, "v.cmpgt") {
			if alEqual(ety, "i8") {
				return alSym("vpcmpgtb")
			} else if alEqual(ety, "i32") {
				return alSym("vpcmpgtd")
			} else if alEqual(ety, "f64") {
				return alSym("vcmpgtpd")
			} else {
				return nil
			}
		} else if alEqual(opstr, "v.or") {
			return 174
		} else if alEqual(opstr, "v.xor") {
			if alTruthy(xaBeX64VFloatP(ety)) {
				return nil
			} else {
				return 113
			}
		} else {
			return nil
		}
	} else if (tb == 16) {
		return xaBeX64VBinopOpc16(opstr, ety)
	} else {
		return nil
	}
}

// Register-resident vector binop: 32-byte forms are 3-operand VEX; 16-byte forms are 2-address SSE, computing
// `a op b` in place when dst = a, after a register copy when dst is distinct, and commuted for integer lanes or the
// bitwise `v.or` when dst = b (float arithmetic keeps the `a op b` operand order, so NaN-payload selection matches
// the scalar path).
func xaBeX64VFastBinop(opstr any, args any, d0Xloc any, d0Ty any, valtbl any, locMap any, vmap any, fr any, st any) any {
	opA := nth(0, args)
	opB := nth(1, args)
	vty := xaAirVOpType(opA, valtbl)
	vi := xaBeX64VecInfo(vty)
	ety := nth(0, vi)
	tb := xaBeX64VBytes(vty)
	opc := xaBeX64VBinopOpc(opstr, ety, tb)
	dx := xaBeX64OpXmmId(d0Xloc)
	ax := xaBeX64VOpXid(opA, locMap, vmap, fr)
	bx := xaBeX64VOpXid(opB, locMap, vmap, fr)
	if ((dx < 0) || (ax < 0) || (bx < 0)) {
		return nil
	} else if ((tb == 16) && alEqual(ety, "i32") && alEqual(opstr, "v.mul")) {
		return xaBeX64VFastI32Mul(dx, ax, bx, fr, st)
	} else if ((tb == 16) && alEqual(ety, "i32") && (alEqual(opstr, "v.min") || alEqual(opstr, "v.max"))) {
		return xaBeX64VFastI32Minmax(alEqual(opstr, "v.min"), dx, ax, bx, fr, st)
	} else if (opc == nil) {
		return nil
	} else if (tb == 32) {
		if alEq(opc, alSym("vpcmpgtb")) {
			return xaBeX64Emit([]any{46, xaBeX64VpcmpgtbQ64(dx, ax, bx)}, st)
		} else if alEq(opc, alSym("vpcmpgtd")) {
			return xaBeX64Emit([]any{46, xaBeX64VpcmpgtdQ64(dx, ax, bx)}, st)
		} else if alEq(opc, alSym("vcmpeqpd")) {
			return xaBeX64Emit([]any{46, xaBeX64VcmppdQ64(dx, ax, bx, 0)}, st)
		} else if alEq(opc, alSym("vcmpgtpd")) {
			return xaBeX64Emit([]any{46, xaBeX64VcmppdQ64(dx, bx, ax, 1)}, st)
		} else {
			return xaBeX64Emit([]any{opc, dx, ax, bx}, st)
		}
	} else if (dx == ax) {
		return xaBeX64Emit([]any{opc, dx, bx}, st)
	} else if (!(dx == bx)) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{152, dx, ax}, __th_1)
		return xaBeX64Emit([]any{opc, dx, bx}, __th_2)
	} else if (alEqual(opstr, "v.cmpgt") ||
		alEqual(opstr, "v.sub") ||
		alEqual(opstr, "v.min") ||
		alEqual(opstr, "v.max") ||
		(alTruthy(xaBeX64VFloatP(ety)) &&
			(!(alEqual(opstr, "v.or") || alEqual(opstr, "v.and") || alEqual(opstr, "v.xor"))))) {
		return nil
	} else {
		return xaBeX64Emit([]any{opc, dx, ax}, st)
	}
}

// Whether a vector lane element type is floating point.
func xaBeX64VFloatP(ety any) any {
	return (alEqual(ety, "f64") || alEqual(ety, "f32"))
}

// Register-resident 32-byte `v.fma` (dst = a*b + c) as `vfmadd231` accumulating into the addend's register: the RA
// ties dst to c, otherwise c is first copied into a distinct dst. The 231 form keeps the operand order of the
// reference kernels (and of their NaN-payload selection). When the RA gives dst a dying multiplicand's register
// instead (c stays live), `vfmadd213` computes the same single-rounding a*b + c in place.
func xaBeX64VFastFma(args any, d0Xloc any, d0Ty any, locMap any, vmap any, fr any, st any) any {
	vi := xaBeX64VecInfo(d0Ty)
	ety := nth(0, vi)
	tb := nth(3, vi)
	opc := func() any {
		if (tb == 32) {
			if alEqual(ety, "f64") {
				return 110
			} else if alEqual(ety, "f32") {
				return 125
			} else {
				return nil
			}
		} else {
			return nil
		}
	}()
	opc213 := func() any { if alEqual(ety, "f64") { return 175 }; return 176 }()
	dx := xaBeX64OpXmmId(d0Xloc)
	ax := xaBeX64VOpXid(nth(0, args), locMap, vmap, fr)
	bx := xaBeX64VOpXid(nth(1, args), locMap, vmap, fr)
	cx := xaBeX64VOpXid(nth(2, args), locMap, vmap, fr)
	if ((opc == nil) || (dx < 0) || (ax < 0) || (bx < 0) || (cx < 0)) {
		return nil
	} else if (dx == cx) {
		return xaBeX64Emit([]any{opc, dx, ax, bx}, st)
	} else if (dx == ax) {
		return xaBeX64Emit([]any{opc213, dx, bx, cx}, st)
	} else if (dx == bx) {
		return xaBeX64Emit([]any{opc213, dx, ax, cx}, st)
	} else {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{164, dx, cx}, __th_1)
		return xaBeX64Emit([]any{opc, dx, ax, bx}, __th_2)
	}
}

// Register-resident `v.broadcast`: a zero splat is the xor idiom; 32-byte f64/f32/i8 splats are AVX2
// vbroadcastsd/vbroadcastss/vpbroadcastb from a register (a spilled f64/f32 scalar is first loaded into the
// destination register itself) and 32-byte i32/i64 splats `movq xmm, gpr` (a spilled scalar or literal through r11)
// then vbroadcastss/vbroadcastsd, which copy the low lane bits unchanged; a 16-byte i8 splat multiplies the low byte by
// 0x01010101 in r11 and pshufd-replicates the dword; a 16-byte f64 splat is unpcklpd. Other forms return nil
// (xa-be-x64-wide-bcast-bad-p mirrors the 32-byte cases).
func xaBeX64VFastBroadcast(srcOp any, d0Xloc any, d0Ty any, locMap any, vmap any, fr any, st any) any {
	vi := xaBeX64VecInfo(d0Ty)
	ety := nth(0, vi)
	tb := nth(3, vi)
	dx := xaBeX64OpXmmId(d0Xloc)
	tag := xaAirVOpTag(srcOp)
	zeroP := ((alEq(tag, alSym("imm-i")) && alEqual(xaAirVOpArg1(srcOp), 0)) ||
		(alEq(tag, alSym("imm-f")) && alEqual(xaAirVOpArg1(srcOp), "0.0")))
	if (dx < 0) {
		return nil
	} else if alTruthy(zeroP) {
		if (tb == 32) {
			return xaBeX64Emit([]any{113, dx, dx, dx}, st)
		} else if (tb == 16) {
			return xaBeX64Emit([]any{168, dx, dx}, st)
		} else {
			return nil
		}
	} else if ((tb == 32) && (alEqual(ety, "f64") || alEqual(ety, "f32"))) {
		sx := xaBeX64VOpXid(srcOp, locMap, vmap, fr)
		opc := func() any { if alEqual(ety, "f64") { return 165 }; return 166 }()
		sl := func() any { if alEq(tag, alSym("var")) { return xaBeX64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr) }; return nil }()
		if (sx >= 0) {
			return xaBeX64Emit([]any{opc, dx, sx}, st)
		} else if (alEqual(ety, "f64") && pairp(sl) && alEq(alHead(sl), alSym("mem"))) {
			return xaBeX64Emit([]any{111, dx, 5, alTail(sl)}, st)
		} else if alEq(tag, alSym("var")) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpXmm(srcOp, dx, locMap, vmap, fr, nil, __th_1)
			return xaBeX64Emit([]any{opc, dx, dx}, __th_2)
		} else if (alEqual(ety, "f64") && alEq(tag, alSym("imm-f"))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpXmm(srcOp, dx, locMap, vmap, fr, nil, __th_1)
			return xaBeX64Emit([]any{opc, dx, dx}, __th_2)
		} else {
			return nil
		}
	} else if ((tb == 32) && alEqual(ety, "i8")) {
		sg := xaBeX64SelOpGpr(srcOp, locMap, vmap, fr)
		if (sg < 0) {
			return nil
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{79, dx, sg}, __th_1)
			return xaBeX64Emit([]any{133, dx, dx}, __th_2)
		}
	} else if ((tb == 32) && (alEqual(ety, "i32") || alEqual(ety, "i64"))) {
		sg := xaBeX64SelOpGpr(srcOp, locMap, vmap, fr)
		bop := func() any { if alEqual(ety, "i32") { return 166 }; return 165 }()
		if (sg >= 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{79, dx, sg}, __th_1)
			return xaBeX64Emit([]any{bop, dx, dx}, __th_2)
		} else if (alEq(tag, alSym("var")) || alEq(tag, alSym("imm-i"))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(srcOp, 11, locMap, vmap, fr, nil, nil, __th_1)
			__th_3 := xaBeX64Emit([]any{79, dx, 11}, __th_2)
			return xaBeX64Emit([]any{bop, dx, dx}, __th_3)
		} else {
			return nil
		}
	} else if (tb == 16) {
		return xaBeX64VFastBroadcast16(ety, srcOp, dx, locMap, vmap, fr, st)
	} else {
		return nil
	}
}

// Register-resident SIMD lowering (the hot path of the runtime vector kernels): vector operands in XMM/YMM
// registers and addresses as a base GPR plus an i32 immediate or a GPR offset, so each v.* op is one or two
// instructions with no stack staging. Returns nil when an operand is spilled or a form has no native encoding;
// the caller then uses the memory-staged 128-bit lowering, and fails closed for 256-bit vectors.
func xaBeX64EmitVFast(opstr any, args any, d0Xloc any, d0Ty any, valtbl any, locMap any, vmap any, fr any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	if alEqual(opstr, "v.load") {
		vi := xaBeX64VecInfo(d0Ty)
		fl := xaBeX64VFloatP(nth(0, vi))
		tb := nth(3, vi)
		dx := xaBeX64OpXmmId(d0Xloc)
		opc := func() any {
			if (tb == 32) {
				if alTruthy(fl) {
					return 106
				} else {
					return 127
				}
			} else if (tb == 16) {
				if alTruthy(fl) {
					return 97
				} else {
					return 81
				}
			} else {
				return nil
			}
		}()
		if ((opc == nil) || (dx < 0)) {
			return nil
		} else {
			ad := xaBeX64VMemAddr(nth(0, rem), nth(1, rem), alTail(alTail(rem)), locMap, vmap, fr, st)
			return xaBeX64VMemEmit(ad, opc, dx, xaBeX64VKind(tb, fl), nil)
		}
	} else if alEqual(opstr, "v.store") {
		vty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return xaAirVOpType(nth(2, rem), valtbl) }()
		vi := xaBeX64VecInfo(vty)
		fl := xaBeX64VFloatP(nth(0, vi))
		tb := xaBeX64VBytes(vty)
		sx := xaBeX64VOpXid(nth(2, rem), locMap, vmap, fr)
		opc := func() any {
			if (tb == 32) {
				if alTruthy(fl) {
					return 107
				} else {
					return 128
				}
			} else if (tb == 16) {
				if alTruthy(fl) {
					return 98
				} else {
					return 151
				}
			} else {
				return nil
			}
		}()
		if ((opc == nil) || (sx < 0)) {
			return nil
		} else {
			ad := xaBeX64VMemAddr(nth(0, rem), nth(1, rem), alTail(alTail(alTail(rem))), locMap, vmap, fr, st)
			return xaBeX64VMemEmit(ad, opc, sx, xaBeX64VKind(tb, fl), true)
		}
	} else if (alEqual(opstr, "v.add") ||
		alEqual(opstr, "v.sub") ||
		alEqual(opstr, "v.mul") ||
		alEqual(opstr, "v.min") ||
		alEqual(opstr, "v.max") ||
		alEqual(opstr, "v.cmpeq") ||
		alEqual(opstr, "v.cmpgt") ||
		alEqual(opstr, "v.or") ||
		alEqual(opstr, "v.and") ||
		alEqual(opstr, "v.xor") ||
		alEqual(opstr, "v.div")) {
		return xaBeX64VFastBinop(opstr, args, d0Xloc, d0Ty, valtbl, locMap, vmap, fr, st)
	} else if alEqual(opstr, "v.sqrt") {
		return xaBeX64VFastSqrt(alHead(rem), d0Xloc, d0Ty, locMap, vmap, fr, st)
	} else if alEqual(opstr, "v.fma") {
		return xaBeX64VFastFma(args, d0Xloc, d0Ty, locMap, vmap, fr, st)
	} else if alEqual(opstr, "v.broadcast") {
		return xaBeX64VFastBroadcast(alHead(rem), d0Xloc, d0Ty, locMap, vmap, fr, st)
	} else if alEqual(opstr, "v.movemask") {
		srcOp := alHead(rem)
		sty := xaAirVOpType(srcOp, valtbl)
		ety := nth(0, xaBeX64VecInfo(sty))
		tb := xaBeX64VBytes(sty)
		sx := xaBeX64VOpXid(srcOp, locMap, vmap, fr)
		opc := func() any {
			if (alEqual(ety, "i8") && (tb == 32)) {
				return 132
			} else if (alEqual(ety, "i8") && (tb == 16)) {
				return 84
			} else if (alEqual(ety, "i32") && (tb == 32)) {
				return alSym("vmovmskps")
			} else if (alEqual(ety, "f64") && (tb == 32)) {
				return alSym("vmovmskpd")
			} else {
				return nil
			}
		}()
		dg := xaBeX64OpGprId(d0Xloc)
		if ((opc == nil) || (sx < 0)) {
			return nil
		} else if alEq(opc, alSym("vmovmskps")) {
			if (dg >= 0) {
				return xaBeX64Emit([]any{46, xaBeX64VmovmskpsQ64(dg, sx)}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{46, xaBeX64VmovmskpsQ64(11, sx)}, __th_1)
				return xaBeX64StoreGpr(d0Xloc, 11, __th_2)
			}
		} else if alEq(opc, alSym("vmovmskpd")) {
			if (dg >= 0) {
				return xaBeX64Emit([]any{46, xaBeX64VmovmskpdQ64(dg, sx)}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{46, xaBeX64VmovmskpdQ64(11, sx)}, __th_1)
				return xaBeX64StoreGpr(d0Xloc, 11, __th_2)
			}
		} else if (dg >= 0) {
			return xaBeX64Emit([]any{opc, dg, sx}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{opc, 11, sx}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, 11, __th_2)
		}
	} else if alEqual(opstr, "v.widen") {
		tb := xaBeX64VBytes(d0Ty)
		ety := nth(0, xaBeX64VecInfo(d0Ty))
		dx := xaBeX64OpXmmId(d0Xloc)
		sx := xaBeX64VOpXid(alHead(rem), locMap, vmap, fr)
		if ((tb == 32) && (dx >= 0) && (sx >= 0)) {
			return xaBeX64Emit(
				[]any{func() any { if alEqual(ety, "f64") { return 167 }; return 173 }(), dx, sx},
				st,
			)
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.zeroupper") {
		return xaBeX64Emit([]any{105}, st)
	} else if alEqual(opstr, "v.extract") {
		return xaBeX64VFastExtract(
			alHead(rem),
			xaAirVOpArg1(nth(1, rem)),
			d0Xloc,
			d0Ty,
			valtbl,
			locMap,
			vmap,
			fr,
			st,
		)
	} else {
		return nil
	}
}

// Register-resident `v.extract`: the high 16-byte half of a 32-byte vector is vextractf128 (the low half is the
// register itself, copied with a VEX move); f64 lane k is half k/2 then unpckhpd for odd k; f32 lane k is half k/4
// then pshufd. Copies of 16-byte sources stay legacy-SSE (valid on SSE2-only hosts). Other forms return nil.
func xaBeX64VFastExtract(srcOp any, k any, d0Xloc any, d0Ty any, valtbl any, locMap any, vmap any, fr any, st any) any {
	sty := xaAirVOpType(srcOp, valtbl)
	sb := xaBeX64VBytes(sty)
	ety := nth(0, xaBeX64VecInfo(sty))
	sx := xaBeX64VOpXid(srcOp, locMap, vmap, fr)
	dx := xaBeX64OpXmmId(d0Xloc)
	copyOp := func() any { if (sb == 32) { return 164 }; return 152 }()
	if ((sx < 0) || (dx < 0) || (!numberp(k))) {
		return nil
	} else if (pairp(d0Ty) && alEq(alHead(d0Ty), alSym("vec"))) {
		if (!((xaBeX64VBytes(d0Ty) == 16) && (sb == 32))) {
			return nil
		} else if (k == 0) {
			if (dx == sx) {
				return st
			} else {
				return xaBeX64Emit([]any{164, dx, sx}, st)
			}
		} else if (k == 1) {
			return xaBeX64Emit([]any{112, dx, sx, 1}, st)
		} else {
			return nil
		}
	} else if alEqual(ety, "f64") {
		hiP := ((sb == 32) && (k >= 2))
		s1 := func() any {
			if alTruthy(hiP) {
				return xaBeX64Emit([]any{112, dx, sx, 1}, st)
			} else if (dx == sx) {
				return st
			} else {
				return xaBeX64Emit([]any{copyOp, dx, sx}, st)
			}
		}()
		if ((k & 1) == 1) {
			return xaBeX64Emit([]any{102, dx, dx}, s1)
		} else {
			return s1
		}
	} else if alEqual(ety, "f32") {
		hiP := ((sb == 32) && (k >= 4))
		s1 := func() any { if alTruthy(hiP) { return xaBeX64Emit([]any{112, dx, sx, 1}, st) }; return st }()
		src := func() any { if alTruthy(hiP) { return dx }; return sx }()
		kk := (k & 3)
		if (!(kk == 0)) {
			return xaBeX64Emit([]any{155, dx, src, kk}, s1)
		} else if (dx == src) {
			return s1
		} else {
			return xaBeX64Emit([]any{copyOp, dx, src}, s1)
		}
	} else {
		return nil
	}
}

// Whether a SIMD instruction touches a 32-byte vector (its result, stored value or movemask source), whose only
// lowering is the register-resident fast path: the 16-byte memory-staged paths would silently truncate it.
func xaBeX64VWideInstP(opstr any, args any, d0Ty any, valtbl any) any {
	return alOr(xaBeX64WideTyP(d0Ty), func() any { return xaBeX64WideOpsP(args, valtbl) })
}

// Memory-staged `v.extract` from a source of at most 16 bytes in any location (spilled vector, integer lane, 16-byte
// sub-vector): the source is staged into tmp0 through a saved XMM temp; a float lane or a 4/8/16-byte sub-vector is
// loaded from tmp0 into the destination through that temp, an integer lane loads 8 bytes into r11 and is
// sign-extended from its width (the AArch64 lowering's convention). 256-bit sources never get here (fail closed).
func xaBeX64EmitVExtractMem(srcOp any, k any, d0Xloc any, d0Ty any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	sty := xaAirVOpType(srcOp, valtbl)
	svi := xaBeX64VecInfo(sty)
	ety := nth(0, svi)
	eb := nth(2, svi)
	vecP := (pairp(d0Ty) && alEq(alHead(d0Ty), alSym("vec")))
	db := func() any { if alTruthy(vecP) { return xaBeX64VBytes(d0Ty) }; return eb }()
	tmp0 := xaBeX64FrTmp0(fr)
	off := alWrap((tmp0 + alWrap((k * db))))
	dx := xaBeX64OpXmmId(d0Xloc)
	tx := xaBeX64PickXmmTemp(fr, func() any { if (dx >= 0) { return []any{dx} }; return nil }())
	s0 := func() any {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{12, 4, 16}, __th_1)
		__th_3 := xaBeX64Emit([]any{98, 4, 0, tx}, __th_2)
		__th_4 := xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_3)
		return xaBeX64Emit([]any{98, 5, tmp0, tx}, __th_4)
	}()
	s1 := func() any {
		if (alTruthy(vecP) || alTruthy(xaBeX64VFloatP(ety))) {
			ld := func() any {
				if (db == 16) {
					return 97
				} else if (db == 8) {
					return 95
				} else if (db == 4) {
					return 114
				} else {
					panic(alCat("x64 SIMD: v.extract of a ", alCat(alStr(db), "-byte part is unsupported")))
				}
			}()
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{ld, tx, 5, off}, __th_1)
			return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_2)
		} else {
			sh := alWrap((64 - alWrap((8 * eb))))
			s2 := xaBeX64Emit([]any{2, 11, 5, off}, s0)
			s3 := func() any {
				if (sh > 0) {
					__th_1 := s2
					__th_2 := xaBeX64Emit([]any{34, 11, sh}, __th_1)
					return xaBeX64Emit([]any{36, 11, sh}, __th_2)
				} else {
					return s2
				}
			}()
			return xaBeX64StoreGpr(d0Xloc, 11, s3)
		}
	}()
	__th_1 := s1
	__th_2 := xaBeX64Emit([]any{97, tx, 4, 0}, __th_1)
	return xaBeX64Emit([]any{11, 4, 16}, __th_2)
}

// Memory-staged `v.widen` into a destination of at most 16 bytes (f32 lanes to f64, i32 lanes to i64, sign-extended)
// for operands in any location: the source is staged into tmp0 through a saved XMM temp, each low lane is
// converted into tmp1 (cvtss2sd, or an r11 shl/sar sign extension), and tmp1 is stored to the destination.
func xaBeX64EmitVWidenMem(srcOp any, d0Xloc any, d0Ty any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vi := xaBeX64VecInfo(d0Ty)
	lanes := nth(1, vi)
	flP := alEqual(nth(0, vi), "f64")
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	dx := xaBeX64OpXmmId(d0Xloc)
	tx := xaBeX64PickXmmTemp(fr, func() any { if (dx >= 0) { return []any{dx} }; return nil }())
	__th_1 := func() any {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{12, 4, 16}, __th_1)
		__th_3 := xaBeX64Emit([]any{98, 4, 0, tx}, __th_2)
		__th_4 := xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_3)
		return xaBeX64Emit([]any{98, 5, tmp0, tx}, __th_4)
	}()
	__th_2 := xaBeX64EmitVWidenLanes(0, lanes, flP, tmp0, tmp1, tx, __th_1)
	__th_3 := xaBeX64Emit([]any{97, tx, 5, tmp1}, __th_2)
	__th_4 := xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
	__th_5 := xaBeX64Emit([]any{97, tx, 4, 0}, __th_4)
	return xaBeX64Emit([]any{11, 4, 16}, __th_5)
}

// Converts staged lanes k..lanes-1 of `xa-be-x64-emit-v-widen-mem` (4-byte sources in tmp0, 8-byte results in tmp1).
func xaBeX64EmitVWidenLanes(k any, lanes any, flP any, tmp0 any, tmp1 any, tx any, st any) any {
	if (k >= lanes) {
		return st
	} else {
		return xaBeX64EmitVWidenLanes(
			alWrap((k + 1)),
			lanes,
			flP,
			tmp0,
			tmp1,
			tx,
			func() any {
				if alTruthy(flP) {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{114, tx, 5, alWrap((tmp0 + alWrap((4 * k))))}, __th_1)
					__th_3 := xaBeX64Emit([]any{116, tx, tx}, __th_2)
					return xaBeX64Emit([]any{96, 5, alWrap((tmp1 + alWrap((8 * k)))), tx}, __th_3)
				} else {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{2, 11, 5, alWrap((tmp0 + alWrap((4 * k))))}, __th_1)
					__th_3 := xaBeX64Emit([]any{34, 11, 32}, __th_2)
					__th_4 := xaBeX64Emit([]any{36, 11, 32}, __th_3)
					return xaBeX64Emit([]any{3, 5, alWrap((tmp1 + alWrap((8 * k)))), 11}, __th_4)
				}
			}(),
		)
	}
}

