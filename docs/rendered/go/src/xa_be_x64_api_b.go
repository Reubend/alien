// [Alien pure view (go) | 224 fns, 0 structs | 3 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Scan one AIR-L function's block terminators for single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
func xaBeX64SvScanBlks(blks any, i any, n any, fnLblMap any, deps any) any {
	if (i >= n) {
		return alCons(true, deps)
	} else {
		blk := xaAirVBlkAt(blks, i)
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaBeX64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
		} else {
			top0 := xaAirTermOp(tm)
			top := func() any {
				if stringp(top0) {
					return top0
				} else if symbolp(top0) {
					return alStr(top0)
				} else {
					return alStr(top0)
				}
			}()
			targs := xaAirTermArgs(tm)
			if alEqual(top, "ret") {
				if (xaListLen(targs) > 1) {
					return alCons(nil, nil)
				} else {
					return xaBeX64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
				}
			} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) {
				flbl := xaBeX64FnLbl(xaAirVCalleeName(targs), fnLblMap)
				return xaBeX64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, alCons(flbl, deps))
			} else if alEqual(top, "tailcall.rt") {
				rnm := xaAirVCalleeName(targs)
				if alTruthy(xaBeX64PeepRtSvP(rnm)) {
					return xaBeX64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if (alEqual(top, "tailcall.clo") || alEqual(top, "h.catch-ret")) {
				return alCons(nil, nil)
			} else {
				return xaBeX64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
			}
		}
	}
}

// Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
func xaBeX64SvInitLoop(funcs any, fnLblMap any, svM any, deps any) any {
	if (funcs == nil) {
		return alCons(svM, deps)
	} else {
		fn := alHead(funcs)
		blks := xaAirFnBlocks(fn)
		flbl := xaBeX64FnLbl(xaAirFnName(fn), fnLblMap)
		sr := func() any { if alTruthy(xaAirFnNoSvClearP(fn)) { return alCons(nil, nil) }; return xaBeX64SvScanBlks(blks, 0, xaAirVNblks(blks), fnLblMap, nil) }()
		if alTruthy(alHead(sr)) {
			return xaBeX64SvInitLoop(
				alTail(funcs),
				fnLblMap,
				alPut(svM, flbl, true),
				func() any { if (alTail(sr) == nil) { return deps }; return alCons(alCons(flbl, alTail(sr)), deps) }(),
			)
		} else {
			return xaBeX64SvInitLoop(alTail(funcs), fnLblMap, svM, deps)
		}
	}
}

// One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
func xaBeX64SvPrunePass(deps any, svM any, keep any, chg any) any {
	if (deps == nil) {
		return []any{svM, keep, chg}
	} else {
		ent := alHead(deps)
		flbl := alHead(ent)
		if (!(alHas(svM, flbl))) {
			return xaBeX64SvPrunePass(alTail(deps), svM, keep, chg)
		} else if alTruthy(xaAirPwfRoCsInP(alTail(ent), svM)) {
			return xaBeX64SvPrunePass(alTail(deps), svM, alCons(ent, keep), chg)
		} else {
			return xaBeX64SvPrunePass(alTail(deps), alDel(svM, flbl), keep, true)
		}
	}
}

// Iterate single-value tailcall pruning to a fixed point.
func xaBeX64SvFixpoint(deps any, svM any) any {
	pr := xaBeX64SvPrunePass(deps, svM, nil, nil)
	if alTruthy(nth(2, pr)) {
		return xaBeX64SvFixpoint(nth(1, pr), nth(0, pr))
	} else {
		return nth(0, pr)
	}
}

// Compute the exact set of module function labels guaranteed to return with `gs:[224] == 0`.
func xaBeX64ComputeSvLbls(funcs any, fnLblMap any) any {
	ir := xaBeX64SvInitLoop(funcs, fnLblMap, map[any]any{}, nil)
	if (alTail(ir) == nil) {
		return alHead(ir)
	} else {
		return xaBeX64SvFixpoint(alTail(ir), alHead(ir))
	}
}

// Classify a call for transitive GC analysis. Only explicit, audited runtime
// entries qualify; an instruction-level `nogc` hint is not a transitive proof.
// Tail calls carrying `(attr ret-guard ...)` lower through `rt_tail_guard`, so
// they are excluded to stay aligned with MIR verification.
// local
func xaBeX64NogcCallDeps(op any, args any, attrs any, deps any) any {
	callee := xaAirVCalleeName(args)
	if ((callee == nil) ||
		alTruthy(xaAirVHasAttrP(attrs, "safepoint")) ||
		alTruthy(xaAirVHasAttrP(attrs, "ret-guard"))) {
		return nil
	} else if alTruthy(xaAirVCallOpP(op)) {
		return alCons(callee, func() any { if alEq(deps, true) { return nil }; return deps }())
	} else if (alTruthy(xaBeX64RtNogcP(callee)) &&
		(!(alTruthy(stringEqAt(callee, 0, "rt_arena_")))) &&
		(!(alEqual(op, "tailcall.rt") && alTruthy(xaBeX64RtVariadicP(callee))))) {
		return deps
	} else {
		return nil
	}
}

// Scan one block's instructions. Dependencies are t (none yet), a nonempty
// list of callees, or nil for a locally unproved function.
// local
func xaBeX64NogcInstDeps(insts any, i any, n any, deps any) any {
	if ((deps == nil) || (i >= n)) {
		return deps
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		d1 := func() any {
			if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "call.rt")) {
				return xaBeX64NogcCallDeps(op, xaAirInstArgs(ins), xaAirInstAttrs(ins), deps)
			} else if (alEqual(op, "h.const") || alEqual(op, "h.refine")) {
				return deps
			} else if alTruthy(stringEqAt(op, 0, "v.")) {
				return deps
			} else if (alTruthy(stringEqAt(op, 0, "l.")) &&
				(!(alEqual(op, "l.alloc") ||
					alEqual(op, "l.alloc.fill") ||
					alEqual(op, "l.gc.poll") ||
					alEqual(op, "l.sys") ||
					alEqual(op, "l.store.wb")))) {
				return deps
			} else {
				return nil
			}
		}()
		return xaBeX64NogcInstDeps(insts, alWrap((i + 1)), n, d1)
	}
}

// Scan every block, including cold overflow paths and tail jumps that leave
// no MIR safepoint in this frame but can still allocate in the destination.
// local
func xaBeX64NogcBlkDeps(blocks any, i any, n any, deps any) any {
	if ((deps == nil) || (i >= n)) {
		return deps
	} else {
		blk := xaAirVBlkAt(blocks, i)
		ins := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		d1 := func() any {
			if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) {
				return nil
			} else if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "tailcall.rt")) {
				return xaBeX64NogcCallDeps(op, args, xaAirTermAttrs(tm), deps)
			} else if (alEqual(op, "ret") ||
				alEqual(op, "jump") ||
				alEqual(op, "br") ||
				alEqual(op, "switch") ||
				alEqual(op, "unreachable")) {
				return deps
			} else if (alEqual(op, "trap") && (!(alEqual(alStr(xaAirVOpArg1(alHead(args))), "user")))) {
				return deps
			} else {
				return nil
			}
		}()
		return xaBeX64NogcBlkDeps(
			blocks,
			alWrap((i + 1)),
			n,
			xaBeX64NogcInstDeps(ins, 0, xaAirVNinsts(ins), d1),
		)
	}
}

// Collect optimistic candidates and edges. Calls to missing or GC-capable
// functions are rejected by pruning, while closed recursive cycles survive.
// local
func xaBeX64NogcInit(funcs any, candidates any, edges any) any {
	if (funcs == nil) {
		return alCons(candidates, edges)
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		blocks := xaAirFnBlocks(fn)
		deps := xaBeX64NogcBlkDeps(blocks, 0, xaAirVNblks(blocks), true)
		return xaBeX64NogcInit(
			alTail(funcs),
			func() any { if alTruthy(deps) { return alPut(candidates, nm, true) }; return candidates }(),
			func() any { if pairp(deps) { return alCons(alCons(nm, deps), edges) }; return edges }(),
		)
	}
}

// Prove transitive no-GC over the functions actually supplied to this backend
// invocation. External callees (including other XAO shards) remain unknown.
func xaBeX64ComputeNogcFns(funcs any) any {
	init := xaBeX64NogcInit(funcs, map[any]any{}, nil)
	return xaBeX64MapOrNil(xaBeX64SvFixpoint(alTail(init), alHead(init)))
}

// Whitelist non-allocating runtime entries that never read/write `r12`/`r13` (neither inline nor out-of-line)
// and never require GC-rooted argv staging.
func xaBeX64RtNhrP(callee any) any {
	return alAnd(
		xaBeX64RtNogcP(callee),
		func() any {
			return ((!(alTruthy(stringEqAt(callee, 0, "rt_arena_")))) &&
				(!alTruthy(xaBeX64RtVariadicP(callee))) &&
				(!(alEqual(callee, "rt_rem_slot"))) &&
				(!(alEqual(callee, "rt_b_recv_stash_put"))) &&
				(!(alEqual(callee, "rt_ffi_memset"))) &&
				(!(alEqual(callee, "rt_fatal_str"))) &&
				(!(alEqual(callee, "rt_w1d_in_nursery"))) &&
				(!(alEqual(callee, "rt_w1d_vec_writable"))) &&
				(!(alEqual(callee, "rt_w1d_hash_seed"))) &&
				(!(alEqual(callee, "rt_w1d_strbuf_writable"))) &&
				(!(alEqual(callee, "rt_b_equal"))) &&
				(!(alEqual(callee, "rt_equal_bool"))) &&
				(!(alEqual(callee, "rt_b_map_get"))) &&
				(!(alEqual(callee, "rt_b_map_has"))) &&
				(!(alEqual(callee, "rt_b_map_get_raw"))) &&
				(!(alEqual(callee, "rt_b_map_get_id_sub"))) &&
				(!(alEqual(callee, "rt_b_map_has_raw"))) &&
				(!(alEqual(callee, "rt_b_map_get_str_sub"))) &&
				(!(alEqual(callee, "rt_b_map_get_sym_raw"))) &&
				(!(alEqual(callee, "rt_b_map_has_sym_raw"))) &&
				(!(alEqual(callee, "rt_map_get_str_range"))) &&
				(!(alEqual(callee, "rt_b_fx_add"))) &&
				(!(alEqual(callee, "rt_b_fx_sub"))) &&
				(!(alEqual(callee, "rt_b_fx_mul"))) &&
				(!(alEqual(callee, "rt_b_fx_div"))) &&
				(!(alEqual(callee, "rt_b_fx_mod"))))
		},
	)
}

// Names of the raw-ABI module leaves (`no-tc`, such as Alien-S `call-leaf` targets) among the functions being compiled.
func xaBeX64LeafFns(funcs any, m any) any {
	if (funcs == nil) {
		return m
	} else if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(alHead(funcs)), "no-tc")) {
		return xaBeX64LeafFns(alTail(funcs), alPut(m, xaAirFnName(alHead(funcs)), true))
	} else {
		return xaBeX64LeafFns(alTail(funcs), m)
	}
}

// A non-safepoint `call.rt` (site `nogc` hint, no GC/alloc/io effects) to a `no-tc` leaf compiled in the same module:
// the callee runs without an Alien thread context, so it cannot reach the collector, and the caller's analysis may
// treat the site as an ordinary call-graph edge whose callee body is then checked transitively.
func xaBeX64LeafCallP(op any, callee any, attrs any, leafM any) any {
	return alAnd(
		(!(leafM == nil)),
		func() any {
			return alAnd(
				alEqual(op, "call.rt"),
				func() any {
					return alAnd(
						alHas(leafM, callee),
						func() any {
							return alAnd(
								pairp(attrs),
								func() any {
									return func() any {
										ng := xaAirVGetAttr(attrs, "nogc")
										return ((!(ng == nil)) &&
											(!(alTail(ng) == nil)) &&
											((alTail(xaAirVAttrEffMask(attrs, 0, nil)) & 28) == 0))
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

// Classify a call for transitive no-heap-regs analysis (strictly stronger than `nogc`: rejects heap-reg RT helpers,
// variadic staging calls, and `ret-guard` tail calls lowered through `rt_tail_guard`, so `r12`/`r13` can be
// unlocked as callee-saved GPRs in uncounted frames).
// local
func xaBeX64NhrCallDeps(op any, args any, attrs any, deps any, leafM any) any {
	callee := xaAirVCalleeName(args)
	if ((callee == nil) ||
		alTruthy(xaAirVHasAttrP(attrs, "safepoint")) ||
		alTruthy(xaAirVHasAttrP(attrs, "ret-guard"))) {
		return nil
	} else if alTruthy(xaAirVCallOpP(op)) {
		return alCons(callee, func() any { if alEq(deps, true) { return nil }; return deps }())
	} else if alTruthy(xaBeX64RtNhrP(callee)) {
		return deps
	} else if alTruthy(xaBeX64LeafCallP(op, callee, attrs, leafM)) {
		return alCons(callee, func() any { if alEq(deps, true) { return nil }; return deps }())
	} else {
		return nil
	}
}

// Scan one block's instructions for no-heap-regs eligibility (excluding alloc, GC, WB, syscall, hp/hl, and fp.get).
// local
func xaBeX64NhrInstDeps(insts any, i any, n any, deps any, leafM any) any {
	if ((deps == nil) || (i >= n)) {
		return deps
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		d1 := func() any {
			if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "call.rt")) {
				return xaBeX64NhrCallDeps(op, xaAirInstArgs(ins), xaAirInstAttrs(ins), deps, leafM)
			} else if (alEqual(op, "h.const") || alEqual(op, "h.refine")) {
				return deps
			} else if alTruthy(stringEqAt(op, 0, "v.")) {
				return deps
			} else if (alTruthy(stringEqAt(op, 0, "l.")) &&
				(!(alEqual(op, "l.alloc") ||
					alEqual(op, "l.alloc.fill") ||
					alEqual(op, "l.gc.poll") ||
					alEqual(op, "l.sys") ||
					alEqual(op, "l.store.wb") ||
					alEqual(op, "l.fp.get") ||
					alEqual(op, "l.arena.enter") ||
					alEqual(op, "l.arena.exit") ||
					alEqual(op, "l.hp.get") ||
					alEqual(op, "l.hp.set") ||
					alEqual(op, "l.hl.get") ||
					alEqual(op, "l.hl.set")))) {
				return deps
			} else {
				return nil
			}
		}()
		return xaBeX64NhrInstDeps(insts, alWrap((i + 1)), n, d1, leafM)
	}
}

// Scan all blocks of one function for no-heap-regs eligibility (rejecting handlers, user traps, and non-nhr calls).
// local
func xaBeX64NhrBlkDeps(blocks any, i any, n any, deps any, leafM any) any {
	if ((deps == nil) || (i >= n)) {
		return deps
	} else {
		blk := xaAirVBlkAt(blocks, i)
		ins := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		d1 := func() any {
			if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) {
				return nil
			} else if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "tailcall.rt")) {
				return xaBeX64NhrCallDeps(op, args, xaAirTermAttrs(tm), deps, leafM)
			} else if (alEqual(op, "ret") ||
				alEqual(op, "jump") ||
				alEqual(op, "br") ||
				alEqual(op, "switch") ||
				alEqual(op, "unreachable")) {
				return deps
			} else if (alEqual(op, "trap") && (!(alEqual(alStr(xaAirVOpArg1(alHead(args))), "user")))) {
				return deps
			} else {
				return nil
			}
		}()
		return xaBeX64NhrBlkDeps(
			blocks,
			alWrap((i + 1)),
			n,
			xaBeX64NhrInstDeps(ins, 0, xaAirVNinsts(ins), d1, leafM),
			leafM,
		)
	}
}

// Collect optimistic no-heap-regs candidates and call-graph edges across `funcs` for GFP pruning.
// local
func xaBeX64NhrInit(funcs any, candidates any, edges any, leafM any) any {
	if (funcs == nil) {
		return alCons(candidates, edges)
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		blocks := xaAirFnBlocks(fn)
		deps := xaBeX64NhrBlkDeps(blocks, 0, xaAirVNblks(blocks), true, leafM)
		return xaBeX64NhrInit(
			alTail(funcs),
			func() any { if alTruthy(deps) { return alPut(candidates, nm, true) }; return candidates }(),
			func() any { if pairp(deps) { return alCons(alCons(nm, deps), edges) }; return edges }(),
			leafM,
		)
	}
}

// Prove transitive no-heap-regs over `funcs`: functions in the returned map never read/write `r12`/`r13`
// directly or transitively (even across mutual recursion) and can unlock `r12`/`r13` as callee-saved GPRs.
func xaBeX64ComputeNhrFns(funcs any) any {
	init := xaBeX64NhrInit(funcs, map[any]any{}, nil, xaBeX64LeafFns(funcs, map[any]any{}))
	return xaBeX64MapOrNil(xaBeX64SvFixpoint(alTail(init), alHead(init)))
}

// Build a hoisted `(nhr-fns . nhr-target)` context once per module/chunk (or nil when no function qualifies).
func xaBeX64MkNhrCtx(funcs any, target any) any {
	if ((target == nil) || (!(alEqual(xaAirRaTgtName(target), "x86-64")))) {
		return nil
	} else {
		nhr := xaBeX64ComputeNhrFns(funcs)
		if (nhr == nil) {
			return nil
		} else {
			return alCons(nhr, xaAirRaTargetX64ForNhr(target))
		}
	}
}

// Single-function no-heap-regs check for callers without module-wide facts: succeeds on leaf, RT-nhr-only,
// or purely self-recursive functions.
func xaBeX64FnLocalNhrP(airFn any) any {
	blocks := xaAirFnBlocks(airFn)
	deps := xaBeX64NhrBlkDeps(blocks, 0, xaAirVNblks(blocks), true, nil)
	if (deps == nil) {
		return nil
	} else if alEq(deps, true) {
		return true
	} else {
		return xaBeX64JrfAllP(deps, xaAirFnName(airFn))
	}
}

// Initial IPRA state `(vec leaf-m name-m lbl-m callee-m)` (no-tc no-heap-regs leaves; callee name and label -> mask;
// leaves called from inside the module), or nil.
func xaBeX64IpraInit(funcs any, nhrCtx any) any {
	nhr := func() any { if pairp(nhrCtx) { return alHead(nhrCtx) }; return nil }()
	if (!alTruthy(xaCmodMapP(nhr))) {
		return nil
	} else {
		leafM := xaBeX64IpraLeafSet(funcs, nhr, map[any]any{})
		if (alLen(leafM) == 0) {
			return nil
		} else {
			return []any{leafM, map[any]any{}, map[any]any{}, xaBeX64IpraCallees(funcs, leafM, map[any]any{})}
		}
	}
}

// Leaves in `leaf-m` that some function in `funcs` reaches through a raw leaf call (xa-be-x64-leaf-call-p).
func xaBeX64IpraCallees(funcs any, leafM any, m any) any {
	if (funcs == nil) {
		return m
	} else {
		blocks := xaAirFnBlocks(alHead(funcs))
		return xaBeX64IpraCallees(
			alTail(funcs),
			leafM,
			xaBeX64IpraCalleesBlks(blocks, 0, xaAirVNblks(blocks), leafM, m),
		)
	}
}

// Block walk of xa-be-x64-ipra-callees.
func xaBeX64IpraCalleesBlks(blocks any, i any, n any, leafM any, m any) any {
	if (i >= n) {
		return m
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blocks, i))
		return xaBeX64IpraCalleesBlks(
			blocks,
			alWrap((i + 1)),
			n,
			leafM,
			xaBeX64IpraCalleesInsts(insts, 0, xaAirVNinsts(insts), leafM, m),
		)
	}
}

// Instruction walk of xa-be-x64-ipra-callees.
func xaBeX64IpraCalleesInsts(insts any, j any, n any, leafM any, m any) any {
	if (j >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, j)
		args := xaAirInstArgs(ins)
		callee := func() any { if pairp(args) { return xaAirVCalleeName(args) }; return nil }()
		return xaBeX64IpraCalleesInsts(
			insts,
			alWrap((j + 1)),
			n,
			leafM,
			func() any {
				if (stringp(callee) &&
					alTruthy(xaBeX64LeafCallP(alStr(xaAirInstOp(ins)), callee, xaAirInstAttrs(ins), leafM))) {
					return alPut(m, callee, true)
				} else {
					return m
				}
			}(),
		)
	}
}

// True when `m` is a non-empty map (a module-wide fact set rather than a tag like 'local).
func xaCmodMapP(m any) any {
	return ((!(m == nil)) && (!symbolp(m)) && (!pairp(m)) && (alLen(m) > 0))
}

// Names of the `no-tc` functions in `funcs` that the no-heap-regs analysis proved (their r12/r13 are saved) and
// whose parameters and results are all integers or raw pointers (an FP/SIMD value crosses the call in XMM registers,
// which the narrowed clobbers never list).
func xaBeX64IpraLeafSet(funcs any, nhr any, m any) any {
	if (funcs == nil) {
		return m
	} else if (alTruthy(xaAirVHasAttrP(xaAirFnAttrs(alHead(funcs)), "no-tc")) &&
		alHas(nhr, xaAirFnName(alHead(funcs))) &&
		alTruthy(xaBeX64IpraIntParamsP(xaAirFnParams(alHead(funcs)))) &&
		alTruthy(xaBeX64IpraIntTysP(xaAirFnRets(alHead(funcs))))) {
		return xaBeX64IpraLeafSet(alTail(funcs), nhr, alPut(m, xaAirFnName(alHead(funcs)), true))
	} else {
		return xaBeX64IpraLeafSet(alTail(funcs), nhr, m)
	}
}

// True for the integer and raw-pointer AIR types that travel in GPRs only.
func xaBeX64IpraIntTyP(ty any) any {
	t0 := func() any { if stringp(ty) { return ty }; return alStr(ty) }()
	return (alEqual(t0, "i64") ||
		alEqual(t0, "i32") ||
		alEqual(t0, "i16") ||
		alEqual(t0, "i8") ||
		alEqual(t0, "b1") ||
		alEqual(t0, "ptr"))
}

// True when every type in the list is an integer or raw pointer type.
func xaBeX64IpraIntTysP(tys any) any {
	if (tys == nil) {
		return true
	} else if alTruthy(xaBeX64IpraIntTyP(alHead(tys))) {
		return xaBeX64IpraIntTysP(alTail(tys))
	} else {
		return nil
	}
}

// True when every `(name type)` parameter has an integer or raw pointer type.
func xaBeX64IpraIntParamsP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		alTruthy(xaBeX64IpraIntTyP(nth(1, alHead(ps))))) {
		return xaBeX64IpraIntParamsP(alTail(ps))
	} else {
		return nil
	}
}

// True when every call argument is an integer literal or an integer/pointer variable.
func xaBeX64IpraIntArgsP(args any, valtbl any) any {
	if (args == nil) {
		return true
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) {
		return xaBeX64IpraIntArgsP(alTail(args), valtbl)
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alTruthy(xaBeX64IpraIntTyP(xaAirVOpType(alHead(args), valtbl)))) {
		return xaBeX64IpraIntArgsP(alTail(args), valtbl)
	} else {
		return nil
	}
}

// True when every `(name type)` destination has an integer or raw pointer type.
func xaBeX64IpraIntDstsP(ds any) any {
	if (ds == nil) {
		return true
	} else if alTruthy(xaBeX64IpraIntTyP(xaAirVParamType(alHead(ds)))) {
		return xaBeX64IpraIntDstsP(alTail(ds))
	} else {
		return nil
	}
}

// Records the clobber mask of a just-compiled leaf under its name and every entry label of its IR.
func xaBeX64IpraRecord(ipra any, fn any, ir any) any {
	if ((ipra == nil) || (!(alHas(alVecRef(ipra, 0), xaAirFnName(fn))))) {
		return ipra
	} else {
		mask := xaBeX64IpraIrMask(ir, xaBeX64IpraOwnLbls(ir, map[any]any{}), alVecRef(ipra, 2), 0)
		if (mask < 0) {
			return ipra
		} else {
			return []any{
				alVecRef(ipra, 0),
				alPut(alVecRef(ipra, 1), xaAirFnName(fn), mask),
				xaBeX64IpraPutLbls(ir, mask, alVecRef(ipra, 2)),
				alVecRef(ipra, 3),
			}
		}
	}
}

// String labels defined in a function's IR (its entry label and aliases).
func xaBeX64IpraOwnLbls(ir any, m any) any {
	if (ir == nil) {
		return m
	} else if ((alHead(alHead(ir)) == 0) && stringp(nth(1, alHead(ir)))) {
		return xaBeX64IpraOwnLbls(alTail(ir), alPut(m, nth(1, alHead(ir)), true))
	} else {
		return xaBeX64IpraOwnLbls(alTail(ir), m)
	}
}

// Maps every string label defined in `ir` to `mask`.
func xaBeX64IpraPutLbls(ir any, mask any, m any) any {
	if (ir == nil) {
		return m
	} else if ((alHead(alHead(ir)) == 0) && stringp(nth(1, alHead(ir)))) {
		return xaBeX64IpraPutLbls(alTail(ir), mask, alPut(m, nth(1, alHead(ir)), mask))
	} else {
		return xaBeX64IpraPutLbls(alTail(ir), mask, m)
	}
}

// Mask contribution of a call or jump target: local numeric labels and the function's own labels add nothing, a
// no-return runtime error entry never comes back, a recorded leaf adds its mask, anything else is unknown (-1).
func xaBeX64IpraTgtMask(tgt any, own any, lblM any) any {
	if numberp(tgt) {
		return 0
	} else if (!stringp(tgt)) {
		return -1
	} else if alHas(own, tgt) {
		return 0
	} else if alTruthy(xaBeX64NoreturnRtP(tgt)) {
		return 0
	} else if alHas(lblM, tgt) {
		return alGet(lblM, tgt)
	} else {
		return -1
	}
}

// GPRs (read or) written by one final IR instruction for IPRA, or -1 when it is outside the audited set or writes
// an FP/SIMD register.
func xaBeX64IpraInsMask(ins any, own any, lblM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 9:
		return xaBeX64IpraTgtMask(nth(1, ins), own, lblM)
	case 5, 6:
		return xaBeX64IpraTgtMask(nth(2, ins), own, lblM)
	case 7, 8:
		return xaBeX64IpraTgtMask(nth(1, ins), own, lblM)
	case 20, 21, 75:
		return 0
	case 18, 19, 57:
		return alWrap(alShl(1, nth(1, ins)))
	case 79, 92:
		return -1
	default:
		return xaBeX64CcwInsGprMask(ins)
	}
}

// Union of the instruction masks of `ir` restricted to the caller-saved GPRs (callee-saved ones are restored by
// every function's own frame), or -1 as soon as one instruction is unknown.
func xaBeX64IpraIrMask(ir any, own any, lblM any, acc any) any {
	if (ir == nil) {
		return (acc & 4039)
	} else {
		m := xaBeX64IpraInsMask(alHead(ir), own, lblM)
		if (m < 0) {
			return -1
		} else {
			return xaBeX64IpraIrMask(alTail(ir), own, lblM, (acc | m))
		}
	}
}

// Caller-saved allocatable GPR names by register number (r11 is the reserved scratch and never allocated).
func xaBeX64IpraGprName(r any) any {
	__xar_case_k := r
	switch __xar_case_k {
	case 0:
		return "rax"
	case 1:
		return "rcx"
	case 2:
		return "rdx"
	case 6:
		return "rsi"
	case 7:
		return "rdi"
	case 8:
		return "r8"
	case 9:
		return "r9"
	case 10:
		return "r10"
	default:
		return nil
	}
}

// Register names for the bits of `mask` among `regs`.
func xaBeX64IpraMaskNames(regs any, mask any, acc any) any {
	if (regs == nil) {
		return reverse(acc)
	} else if ((mask & alWrap(alShl(1, alHead(regs)))) == 0) {
		return xaBeX64IpraMaskNames(alTail(regs), mask, acc)
	} else {
		return xaBeX64IpraMaskNames(alTail(regs), mask, alCons(xaBeX64IpraGprName(alHead(regs)), acc))
	}
}

// Narrow the MIR clobbers of every eligible raw leaf call (see xa-be-x64-ipra-site-mask) in `mir` (the
// xa-be-x64-build-mir-nogc result). MIR block i and instruction j mirror AIR block i, instruction j.
func xaBeX64IpraApply(mir any, airFn any, ipraM any) any {
	blocks := xaAirFnBlocks(airFn)
	if ((ipraM == nil) ||
		(alLen(ipraM) == 0) ||
		alTruthy(xaAirRaBlocksHaveHandlerP(blocks, 0, xaAirVNblks(blocks)))) {
		return mir
	} else {
		mfn := nth(0, mir)
		return alCons(vecSet(
			mfn,
			3,
			xaBeX64IpraApplyBlks(
				blocks,
				0,
				xaAirVNblks(blocks),
				xaAirRaMfnBlks(mfn),
				ipraM,
				xaAirFnValtbl(airFn),
			),
		), alTail(mir))
	}
}

// Rewrites the MIR blocks for xa-be-x64-ipra-apply, returning the updated block vector.
func xaBeX64IpraApplyBlks(blocks any, i any, n any, mblks any, ipraM any, valtbl any) any {
	if (i >= n) {
		return mblks
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blocks, i))
		mb := alVecRef(mblks, i)
		ms := xaAirRaMblkMinsts(mb)
		ms1 := xaBeX64IpraApplyInsts(insts, 0, xaAirVNinsts(insts), ms, ipraM, valtbl)
		return xaBeX64IpraApplyBlks(
			blocks,
			alWrap((i + 1)),
			n,
			func() any { if alEq(ms1, ms) { return mblks }; return vecSet(mblks, i, vecSet(mb, 4, ms1)) }(),
			ipraM,
			valtbl,
		)
	}
}

// Replaces each eligible call minst by a plain (non-call) instruction with the narrowed explicit clobbers, returning
// the updated instruction vector.
func xaBeX64IpraApplyInsts(insts any, j any, n any, minsts any, ipraM any, valtbl any) any {
	if (j >= n) {
		return minsts
	} else {
		mi := alVecRef(minsts, j)
		mask := xaBeX64IpraSiteMask(xaAirVInstAt(insts, j), mi, ipraM, valtbl)
		return xaBeX64IpraApplyInsts(
			insts,
			alWrap((j + 1)),
			n,
			func() any {
				if (mask >= 0) {
					return vecSet(
						minsts,
						j,
						xaAirRaMkMinst(
							alVecRef(mi, 0),
							alVecRef(mi, 1),
							alVecRef(mi, 2),
							alCons("flags", xaBeX64IpraMaskNames([]any{0, 1, 2, 6, 7, 8, 9, 10}, mask, nil)),
							0,
						),
					)
				} else {
					return minsts
				}
			}(),
			ipraM,
			valtbl,
		)
	}
}

// Clobbered GPR mask of an eligible site, or -1: a `nogc` call.rt (no GC/alloc/io effects) with at most six
// integer/pointer arguments and results to a recorded leaf, whose MIR is a plain call (flag 2 only: no safepoint,
// cold-call or other bits). Clearing that flag only changes the allocator's crossing and clobber sets: frame layout,
// stack alignment and frameless decisions come from the AIR scan (xa-be-x64-scan-fn-frame), which still sees the call.
func xaBeX64IpraSiteMask(ins any, mi any, ipraM any, valtbl any) any {
	args := xaAirInstArgs(ins)
	callee := func() any { if pairp(args) { return xaAirVCalleeName(args) }; return nil }()
	if (stringp(callee) &&
		alHas(ipraM, callee) &&
		(alVecRef(mi, 4) == 2) &&
		(xaListLen(alTail(args)) <= 6) &&
		alTruthy(xaBeX64IpraIntArgsP(alTail(args), valtbl)) &&
		alTruthy(xaBeX64IpraIntDstsP(xaAirInstDsts(ins))) &&
		alTruthy(xaBeX64LeafCallP(alStr(xaAirInstOp(ins)), callee, xaAirInstAttrs(ins), ipraM))) {
		return (alGet(ipraM, callee) | (1 | xaBeX64CcwEntryMask(xaListLen(alTail(args)))))
	} else {
		return -1
	}
}

// True when `insts[i..n)` uses ONLY strictly audited single-value ops, direct calls outside `mv-m`, and
// positive-allowlisted runtime entries in `rt-m` (rejects all closure/HOF/JIT/try/parallel/unwind/MV entries).
// local
func xaAirIpaSvnmLocalInstsOkP(insts any, i int64, n int64, mvM any, rtM any) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (pairp(ds) && pairp(alTail(ds))) {
			return nil
		} else if (alEqual(op, "call") || alEqual(op, "call.u")) {
			cnm := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
			if (alEqual(cnm, "") || alHas(mvM, cnm)) {
				return nil
			} else {
				return xaAirIpaSvnmLocalInstsOkP(insts, alWrap((i + 1)), n, mvM, rtM)
			}
		} else if alEqual(op, "call.rt") {
			rtn := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
			if ((!(alEqual(rtn, ""))) && (alTruthy(xaBeX64PeepRtSvP(rtn)) || alHas(rtM, rtn))) {
				return xaAirIpaSvnmLocalInstsOkP(insts, alWrap((i + 1)), n, mvM, rtM)
			} else {
				panic("non-exhaustive")
			}
		} else if (alEqual(op, "h.const") ||
			alEqual(op, "h.refine") ||
			alTruthy(stringEqAt(op, 0, "v.")) ||
			alTruthy(func() any {
				info := xaAirOpInfo(op)
				return ((!(info == nil)) &&
					alEqual(nth(0, info), "l") &&
					(!(alEqual(op, "l.tc.store"))) &&
					(!(alEqual(op, "l.sys"))) &&
					(!(alEqual(op, "l.arena.exit"))))
			}())) {
			return xaAirIpaSvnmLocalInstsOkP(insts, alWrap((i + 1)), n, mvM, rtM)
		} else {
			return nil
		}
	}
}

// True when every block in `blks[b..nb)` has only single-value returns/calls, no `mv-m` calls/tailcalls, and no `handler`.
// local
func xaAirIpaSvnmLocalBlksOkP(blks any, b int64, nb int64, mvM any, rtM any) bool {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		ins := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) {
			return nil
		} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) {
			if (pairp(targs) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")) &&
				(!(alHas(mvM, alStr(xaAirVOpArg1(alHead(targs)))))) &&
				alTruthy(xaAirIpaSvnmLocalInstsOkP(ins, 0, alLen(ins), mvM, rtM))) {
				return xaAirIpaSvnmLocalBlksOkP(blks, alWrap((b + 1)), nb, mvM, rtM)
			} else {
				panic("non-exhaustive")
			}
		} else if ((alEqual(top, "ret") && (xaListLen(targs) <= 1)) ||
			alEqual(top, "jump") ||
			alEqual(top, "br") ||
			alEqual(top, "switch") ||
			alEqual(top, "trap") ||
			alEqual(top, "unreachable")) {
			if alTruthy(xaAirIpaSvnmLocalInstsOkP(ins, 0, alLen(ins), mvM, rtM)) {
				return xaAirIpaSvnmLocalBlksOkP(blks, alWrap((b + 1)), nb, mvM, rtM)
			} else {
				panic("non-exhaustive")
			}
		} else {
			return nil
		}
	}
}

// True when any `".lambda"` prefix of `nm` starting at `pos` appears in `mv-m`.
// local
func xaAirM4bInMvmDot(nm string, pos int64, mvM any) bool {
	p := stringFind(nm, ".lambda", pos)
	if (p < 0) {
		return nil
	} else if ((p > 0) && alHas(mvM, alSub(nm, 0, p))) {
		return true
	} else {
		return xaAirM4bInMvmDot(nm, alWrap((p + 1)), mvM)
	}
}

// True when any `"_"`-delimited owner prefix of `"__air_lam_<owner>_..."` starting at `pos` appears in `mv-m`.
// local
func xaAirM4bInMvmAirlam(nm string, pos int64, mvM any) bool {
	p := stringFind(nm, "_", pos)
	if (p < 0) {
		return nil
	} else if ((p > 10) && alHas(mvM, alSub(nm, 10, p))) {
		return true
	} else {
		return xaAirM4bInMvmAirlam(nm, alWrap((p + 1)), mvM)
	}
}

// True when `nm` or any lifted-lambda owner prefix (`<owner>.lambda*` or `__air_lam_<owner>_*`) appears in `mv-m`.
// local
func xaAirM4bInMvmP(nm string, mvM any) bool {
	return (alHas(mvM, nm) ||
		alTruthy(xaAirM4bInMvmDot(nm, 0, mvM)) ||
		((alLen(nm) > 10) &&
			alTruthy(stringEqAt(nm, 0, "__air_lam_")) &&
			alTruthy(xaAirM4bInMvmAirlam(nm, 10, mvM))))
}

// Tag one AIR-L function with `"sv-clean-x64"` inside a closed-world standalone ELF when outside `mv-m` (which holds
// every MV producer, every MV caller, every transitive tail-callee of any MV caller, and every non-clean callee when
// closures could be called by an MV caller) and locally proven single-value clean under positive allowlist `rt-m`.
func xaAirIpaSvnmTagOneX64(fn any, mvCtx any) any {
	mvM := alHead(mvCtx)
	rtM := alTail(mvCtx)
	nm := alStr(xaAirFnName(fn))
	at := xaAirFnAttrs(fn)
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((nb > 0) &&
		(!(alTruthy(xaAirM4bInMvmP(nm, mvM)))) &&
		(xaListLen(xaAirFnRets(fn)) <= 1) &&
		(!(alTruthy(xaAirVHasAttrP(at, "sv-nomv")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "sv-clean-x64")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "entry")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "no-tc")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "raw-mv")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "var-results")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "isr")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "noguard")))) &&
		alTruthy(xaAirIpaSvnmLocalBlksOkP(blks, 0, nb, mvM, rtM))) {
		return xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			blks,
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			alCons("sv-clean-x64", at),
		)
	} else {
		return fn
	}
}

// True when any instruction in `insts[i..n)` invokes `rt_ffi_f64_dot_norm_ptr` or has >1 destinations.
// local
func xaAirIpaSvnmInstsMvP(insts any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && pairp(alTail(ds))) {
			return true
		} else {
			op := alStr(xaAirInstOp(ins))
			args := xaAirInstArgs(ins)
			if (alEqual(op, "call.rt") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				alEqual(alStr(xaAirVOpArg1(alHead(args))), "rt_ffi_f64_dot_norm_ptr")) {
				return true
			} else {
				return xaAirIpaSvnmInstsMvP(insts, alWrap((i + 1)), n)
			}
		}
	}
}

// True when any block of `blks[b..nb)` returns >1 values or executes a multi-value call.
// local
func xaAirIpaSvnmBlksMvP(blks any, b int64, nb int64) bool {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (alEqual(top, "ret") && (xaListLen(xaAirTermArgs(tm)) > 1)) {
			return true
		} else {
			ins := xaAirBlkInsts(blk)
			if alTruthy(xaAirIpaSvnmInstsMvP(ins, 0, alLen(ins))) {
				return true
			} else {
				return xaAirIpaSvnmBlksMvP(blks, alWrap((b + 1)), nb)
			}
		}
	}
}

// True when any function in `fns` declares or emits multi-value returns or multi-result calls.
// local
func xaAirIpaSvnmAnyMvP(fns any) bool {
	if (fns == nil) {
		return nil
	} else {
		fn := alHead(fns)
		at := xaAirFnAttrs(fn)
		blks := xaAirFnBlocks(fn)
		if ((xaListLen(xaAirFnRets(fn)) > 1) ||
			alTruthy(xaAirVHasAttrP(at, "raw-mv")) ||
			alTruthy(xaAirVHasAttrP(at, "var-results")) ||
			alTruthy(xaAirIpaSvnmBlksMvP(blks, 0, alLen(blks)))) {
			return true
		} else {
			return xaAirIpaSvnmAnyMvP(alTail(fns))
		}
	}
}

// Record direct tailcall targets of one non-clean function's blocks into `bad-tc`.
// local
func xaAirIpaSvnmDirtyTcBlks(blks any, b int64, nb int64, badTc any) any {
	if (b >= nb) {
		return badTc
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		m1 := func() any {
			if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(targs) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
				return alPut(badTc, alStr(xaAirVOpArg1(alHead(targs))), true)
			} else {
				return badTc
			}
		}()
		return xaAirIpaSvnmDirtyTcBlks(blks, alWrap((b + 1)), nb, m1)
	}
}

// Collect direct tailcall targets of every function in `fns` outside `clean-m`.
// local
func xaAirIpaSvnmDirtyTc(fns any, cleanM any, badTc any) any {
	if (fns == nil) {
		return badTc
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		return xaAirIpaSvnmDirtyTc(
			alTail(fns),
			cleanM,
			func() any {
				if alHas(cleanM, nm) {
					return badTc
				} else {
					blks := xaAirFnBlocks(fn)
					return xaAirIpaSvnmDirtyTcBlks(blks, 0, alLen(blks), badTc)
				}
			}(),
		)
	}
}

// Attach `"sv-clean-x64"` to eligible callee-clean functions not tailcalled from non-clean callers.
// local
func xaAirIpaSvnmTagCleanLoop(fns any, cleanM any, badTc any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := alStr(xaAirFnName(fn))
		at := xaAirFnAttrs(fn)
		ok := (alHas(cleanM, nm) &&
			(!(alHas(badTc, nm))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "sv-nomv")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "sv-clean-x64")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "entry")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "no-tc")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "raw-mv")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "var-results")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "isr")))) &&
			(!(alTruthy(xaAirVHasAttrP(at, "noguard")))))
		return xaAirIpaSvnmTagCleanLoop(
			alTail(fns),
			cleanM,
			badTc,
			alCons(func() any {
				if alTruthy(ok) {
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						xaAirFnBlocks(fn),
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						alCons("sv-clean-x64", at),
					)
				} else {
					return fn
				}
			}(), acc),
		)
	}
}

// Whole-module `-O1`/`-O2` x86-64 `"sv-clean-x64"` tagger: in single-value modules with zero multi-value returns or
// multi-result calls, tags every callee-clean function (not tailcalled from a non-clean caller) so `xa-be-x64` elides
// dead 13-byte `mov qword gs:[224], 0` epilogue clears without changing optimizer attributes.
func xaAirIpaSvnmTagCleanX64(fns any) any {
	if ((fns == nil) || alTruthy(xaAirIpaSvnmAnyMvP(fns))) {
		return fns
	} else {
		cleanM := xaAirIpaSvnmX64CleanMap(fns)
		if (alLen(cleanM) == 0) {
			return fns
		} else {
			return xaAirIpaSvnmTagCleanLoop(fns, cleanM, xaAirIpaSvnmDirtyTc(fns, cleanM, map[any]any{}), nil)
		}
	}
}

// Compile one AIR-L function with optional module-wide single-value, GC, and no-heap-regs facts.
func xaBeX64CompileFnWithFactsNhr(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nogcFns any, nhrCtx any) any {
	return xaBeX64CompileFnWithFactsIpra(
		airLFn,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		svM,
		nogcFns,
		nhrCtx,
		nil,
	)
}

// As xa-be-x64-compile-fn-with-facts-nhr, also narrowing the clobbers of raw leaf calls to the callee masks in `ipra-m`.
func xaBeX64CompileFnWithFactsIpra(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nogcFns any, nhrCtx any, ipraM any) any {
	mvM := func() any { if ((!(fnLblMap == nil)) && alHas(fnLblMap, alSym("xa-mv-excl-map"))) { return alGet(fnLblMap, alSym("xa-mv-excl-map")) }; return nil }()
	airLFn := func() any { if (!(mvM == nil)) { return xaAirIpaSvnmTagOneX64(airLFn0, mvM) }; return airLFn0 }()
	wideSite := xaBeX64WideAbiSite(airLFn)
	if (wideSite == nil) {
		return xaBeX64CompileFnRaSvTdIpra(
			airLFn,
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			target,
			svM,
			nil,
			nogcFns,
			nhrCtx,
			ipraM,
		)
	} else {
		return xaAirErr(alCat("x64 SIMD: 256-bit vector crosses a function boundary as ", alCat(wideSite, alCat(" in ", alStr(xaAirFnName(airLFn))))))
	}
}

// Compile one AIR-L function with optional module-wide single-value and GC facts (using local no-heap-regs check).
// local
func xaBeX64CompileFnWithFacts(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nogcFns any) any {
	return xaBeX64CompileFnWithFactsNhr(
		airLFn,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		svM,
		nogcFns,
		alSym("local"),
	)
}

// Compile one AIR-L function to x86-64 IR, returning an error value (fail closed) when a 256-bit vector would cross
// a function boundary, which the SysV lowering cannot carry; otherwise `xa-be-x64-compile-fn-ra` does the work.
func xaBeX64CompileFnWithTgt(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any) any {
	return xaBeX64CompileFnWithFacts(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, nil, nil)
}

// An empty map as nil, so the boolean-join consumers (all nil-guarded) skip their per-branch lookups.
func xaBeX64MapOrNil(m any) any {
	if (alLen(m) == 0) {
		return nil
	} else {
		return m
	}
}

// xa-be-x64-ra-remat with the raw leaf call clobbers narrowed by `ipra-m` (callee name -> clobbered GPR mask) and
// optional `fn-lbl-map` for exact self-tailcall label resolution. A function holding a dual-width AVX2 select
// (xa-air-opt-lv-avx2-p) whose allocation leaves a 256-bit instruction without a register-resident lowering (the fast
// allocator, or xa-be-x64-wide-unlowered-p: a spilled vector, or a load / store whose base and offset both spilled) is
// allocated again with every select sent to its 128-bit arm (xa-air-opt-lv-avx2-strip-fn), so it never fails to
// compile.
func xaBeX64RaRematIpra(airFn00 any, fastRaP any, checkP any, target any, nogcFns any, ipraM any, fnLblMap any) any {
	dual := xaAirOptLvAvx2P(airFn00)
	r := func() any { if (alTruthy(dual) && alTruthy(fastRaP)) { return nil }; return xaBeX64RaRematCore(airFn00, fastRaP, checkP, target, nogcFns, ipraM, fnLblMap) }()
	if (alTruthy(dual) &&
		((r == nil) ||
			alTruthy(xaBeX64WideUnloweredP(nth(0, r), nth(1, nth(1, r)), xaAirRaResLocMap(nth(2, r)))))) {
		return xaBeX64RaRematCore(
			xaAirOptLvAvx2StripFn(airFn00),
			fastRaP,
			checkP,
			target,
			nogcFns,
			ipraM,
			fnLblMap,
		)
	} else {
		return r
	}
}

// Collect all `val` function parameter names of `params` (candidates whose tag witness may be elided or split).
func xaBeX64R1wFixParams(params any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		return xaBeX64R1wFixParams(
			alTail(params),
			func() any { if alEqual(ty, "val") { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Scan `blocks[b..nb)` for bit 1 = any call/alloc/wb (`xa-air-l-r1w-calls-p`), bit 2 = any `tag0` `l.fix.word`.
func xaBeX64R1wPneedInsts(insts any, i any, n any, mask any) any {
	if ((i >= n) || (mask == 3)) {
		return mask
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		m1 := func() any { if alTruthy(xaAirLR1wCallInsP(ins)) { return (mask | 1) }; return mask }()
		m2 := func() any { if (alEqual(op, "l.fix.word") && alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0"))) { return (m1 | 2) }; return m1 }()
		return xaBeX64R1wPneedInsts(insts, alWrap((i + 1)), n, m2)
	}
}

// True when `blocks[b..nb)` contains both a call/alloc safepoint and a `tag0` `l.fix.word`.
func xaBeX64R1wPneedP(blocks any, b any, nb any, mask any) any {
	if (mask == 3) {
		return true
	} else if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaBeX64R1wPneedP(
			blocks,
			alWrap((b + 1)),
			nb,
			xaBeX64R1wPneedInsts(insts, 0, alLen(insts), mask),
		)
	}
}

// True when `op` is a pure non-branching op that cannot split a MIR basic block between `l.val.bits` and `l.and`.
// local
func xaBeX64R1wGuardSafeOpP(op any) any {
	return (alEqual(op, "l.val.bits") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shr") ||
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
		alEqual(op, "l.load") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "h.const"))
}

// Extract variable name `v` from 2-arg commutative `(op (var v) (imm-i k))` or `(op (imm-i k) (var v))`, else nil.
// local
func xaBeX64R1wVarImmEq(as any, k any) any {
	if (!(pairp(as) && pairp(alTail(as)) && (alTail(alTail(as)) == nil))) {
		return nil
	} else {
		a0 := nth(0, as)
		a1 := nth(1, as)
		if (alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(a1), k)) {
			return xaAirVOpArg1(a0)
		} else if (alEq(xaAirVOpTag(a1), alSym("var")) &&
			alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(a0), k)) {
			return xaAirVOpArg1(a1)
		} else {
			return nil
		}
	}
}

// Scan `insts[i..end)` collecting in-block `(l.val.bits v)` definitions for any `val` variable `v`,
// resetting whenever a MIR-block-splitting or unsafe op intervenes.
// local
func xaBeX64R1wBlkBits(insts any, i any, end any, bitsM any) any {
	if (i >= end) {
		return bitsM
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (!alTruthy(xaBeX64R1wGuardSafeOpP(op))) {
			return xaBeX64R1wBlkBits(insts, alWrap((i + 1)), end, map[any]any{})
		} else if (alEqual(op, "l.val.bits") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
			return xaBeX64R1wBlkBits(
				insts,
				alWrap((i + 1)),
				end,
				alPut(bitsM, xaAirVDstName(alHead(ds)), xaAirVOpArg1(alHead(as))),
			)
		} else {
			return xaBeX64R1wBlkBits(insts, alWrap((i + 1)), end, bitsM)
		}
	}
}

// Record `pos` under every GPR register saved to a non-GC raw slot in one CSP save pair list.
// local
func xaBeX64R1wCspRawPairs(pos any, pairs any, m any) any {
	if (pairs == nil) {
		return m
	} else {
		sv := alHead(pairs)
		rl := nth(0, sv)
		sl := nth(1, sv)
		return xaBeX64R1wCspRawPairs(
			pos,
			alTail(pairs),
			func() any { if (alTruthy(xaAirRaRawSlotP(sl)) && stringp(rl)) { return alPut(m, rl, alCons(pos, alGet(m, rl))) }; return m }(),
		)
	}
}

// Build `reg -> descending raw-CSP pos list` across RA `save-plan` (which is in ascending pos order).
// local
func xaBeX64R1wCspRawPos(plan any, m any) any {
	if (plan == nil) {
		return m
	} else {
		ent := alHead(plan)
		return xaBeX64R1wCspRawPos(alTail(plan), xaBeX64R1wCspRawPairs(alHead(ent), alTail(ent), m))
	}
}

// Reverse every position list in `reg -> pos-list` map `m` so each list is ascending for `xa-air-ra-ranges-keep-across`.
// local
func xaBeX64R1wRevPosM(ks any, m any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaBeX64R1wRevPosM(alTail(ks), m, alPut(acc, alHead(ks), reverse(alGet(m, alHead(ks)))))
	}
}

// Collect exact vreg IDs whose live ranges actually cross a CSP position where their assigned GPR is raw-saved.
// local
func xaBeX64R1wCspRawVidsLoop(ivs any, locMap any, rposM any, acc any) any {
	if (ivs == nil) {
		return acc
	} else {
		iv := alHead(ivs)
		vid := alVecRef(iv, 0)
		loc := alGet(locMap, vid)
		ps := func() any { if stringp(loc) { return alGet(rposM, loc) }; return nil }()
		hit := (pairp(ps) && pairp(xaAirRaRangesKeepAcross(ps, xaAirRaIvRanges(iv), nil)))
		return xaBeX64R1wCspRawVidsLoop(
			alTail(ivs),
			locMap,
			rposM,
			func() any { if alTruthy(hit) { return alPut(acc, vid, true) }; return acc }(),
		)
	}
}

// Compute the set of vreg IDs live across at least one CSP raw-slot save of their assigned GPR.
// local
func xaBeX64R1wCspRawVids(ra any, locMap any) any {
	plan := xaAirRaResSavePlan(ra)
	if (plan == nil) {
		return map[any]any{}
	} else {
		rpm0 := xaBeX64R1wCspRawPos(plan, map[any]any{})
		if (alLen(rpm0) == 0) {
			return map[any]any{}
		} else {
			rpm := xaBeX64R1wRevPosM(mapKeys(rpm0), rpm0, map[any]any{})
			ivi := xaAirRaResIvinfo(ra)
			if (ivi == nil) {
				return map[any]any{}
			} else {
				return xaBeX64R1wCspRawVidsLoop(xaAirRaIvinfoIvs(ivi), locMap, rpm, map[any]any{})
			}
		}
	}
}

// True when SSA name `vn` is spilled to a non-GC raw stack slot (which can become raw `vkind = 2` via slot sharing/merges).
// Note: paired straight-line CSP raw save/restore of a non-raw `vkind in {1, 3}, nfx = 0` GPR clears `rslots[off]` before
// the cold call and reloads `vkind = 3, nfx = 0` (still R1-safe), losing only `aux.dec` (blocked via `raw-vids` below).
// local
func xaBeX64R1wRawSpilledP(vn any, vmap any, locMap any) any {
	vid := xaAirRaVmapGet(vmap, vn)
	loc := func() any { if (vid == nil) { return nil }; return alGet(locMap, vid) }()
	return alAnd((!(loc == nil)), func() any { return xaAirRaRawSlotP(loc) })
}

// True when SSA name `vn` is assigned a GPR (not a stack slot).
// local
func xaBeX64R1wGprCleanP(vn any, vmap any, locMap any) any {
	vid := xaAirRaVmapGet(vmap, vn)
	loc := func() any { if (vid == nil) { return nil }; return alGet(locMap, vid) }()
	return stringp(loc)
}

// True when SSA name `vn` is assigned a GPR in `rax..r11` (tracked by MIR `aux.dec`, bits 48..59) and not live across
// any CSP raw-slot save (which clobbers `aux.dec` across the cold call).
// local
func xaBeX64R1wDecRegP(vn any, vmap any, locMap any, rawVids any) any {
	vid := xaAirRaVmapGet(vmap, vn)
	loc := func() any { if (vid == nil) { return nil }; return alGet(locMap, vid) }()
	return (stringp(loc) &&
		(!(alHas(rawVids, vid))) &&
		(!(alEqual(loc, "r12"))) &&
		(!(alEqual(loc, "r13"))) &&
		(!(alEqual(loc, "r14"))) &&
		(!(alEqual(loc, "r15"))) &&
		(!(alEqual(loc, "rsp"))) &&
		(!(alEqual(loc, "rbp"))))
}

// Match a block's fused MIR fixnum tag-guard exit (`[(l.or b0 b1)] (l.and x 7) (l.eq/l.ne m 0) (br c T F)`),
// returning `(cons checked-succ-bid guarded-ssa-names)` bound strictly to the checked branch polarity, else nil.
// Credits `xname` (in GPR, always refined to `vkind=1, aux.fx=1, nfx=0` by `xav-fx-guard-mask`), and credits its
// `val` source `p` only when `p` is an immutable entry param (block 0 has no back-edge, so `nfx=0` even in a
// `gc-slot`) or GPR-resident (`vid(r_x)==vid(r_p)`).
// local
func xaBeX64R1wBlkGuard(blk any, blocks any, blkidx any, pm0 any, ucm any, vmap any, locMap any) any {
	tm := xaAirBlkTerm(blk)
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	insts := xaAirBlkInsts(blk)
	ni := alLen(insts)
	if (!((ni >= 2) &&
		(!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "br") &&
		(xaAirTermAttrs(tm) == nil) &&
		(xaListLen(ta) == 3) &&
		alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")))) {
		return nil
	} else {
		cname := xaAirVOpArg1(nth(0, ta))
		tref := nth(1, ta)
		fref := nth(2, ta)
		tnm := xaAirVOpArg1(tref)
		fnm := xaAirVOpArg1(fref)
		tid := alGet(blkidx, tnm)
		fid := alGet(blkidx, fnm)
		lastIns := alVecRef(insts, alWrap((ni - 1)))
		lop := alStr(xaAirInstOp(lastIns))
		lds := xaAirInstDsts(lastIns)
		mname := func() any {
			if ((alEqual(lop, "l.eq") || alEqual(lop, "l.ne")) &&
				pairp(lds) &&
				(alTail(lds) == nil) &&
				alEqual(xaAirVDstName(alHead(lds)), cname) &&
				alEqual(xaBeX64UseCnt(ucm, cname), 1)) {
				return xaBeX64R1wVarImmEq(xaAirInstArgs(lastIns), 0)
			} else {
				return nil
			}
		}()
		succId := func() any {
			if (mname == nil) {
				return -1
			} else if alEqual(lop, "l.eq") {
				return tid
			} else {
				return fid
			}
		}()
		succRef := func() any { if alEqual(lop, "l.eq") { return tref }; return fref }()
		if ((mname == nil) ||
			(!numberp(tid)) ||
			(!numberp(fid)) ||
			(tid == fid) ||
			(!numberp(succId)) ||
			(succId <= 0) ||
			(!(nth(2, succRef) == nil)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, succId)), "handler")) ||
			(!(alEqual(xaBeX64UseCnt(ucm, mname), 1)))) {
			return nil
		} else {
			prevIns := alVecRef(insts, alWrap((ni - 2)))
			pop := alStr(xaAirInstOp(prevIns))
			pds := xaAirInstDsts(prevIns)
			xname := func() any {
				if (alEqual(pop, "l.and") &&
					pairp(pds) &&
					(alTail(pds) == nil) &&
					alEqual(xaAirVDstName(alHead(pds)), mname) &&
					alEqual(alStr(xaAirVParamType(alHead(pds))), "i64")) {
					return xaBeX64R1wVarImmEq(xaAirInstArgs(prevIns), 7)
				} else {
					return nil
				}
			}()
			if (xname == nil) {
				return nil
			} else {
				bm2 := xaBeX64R1wBlkBits(insts, 0, alWrap((ni - 2)), map[any]any{})
				if alHas(bm2, xname) {
					p := alGet(bm2, xname)
					if alTruthy(xaBeX64R1wGprCleanP(xname, vmap, locMap)) {
						pOk := alAnd(
							(!(alTruthy(xaBeX64R1wRawSpilledP(p, vmap, locMap)))),
							func() any {
								return alOr(alHas(pm0, p), func() any { return xaBeX64R1wGprCleanP(p, vmap, locMap) })
							},
						)
						return alCons(succId, func() any { if alTruthy(pOk) { return []any{p, xname} }; return []any{xname} }())
					} else {
						return nil
					}
				} else if (ni < 3) {
					return nil
				} else {
					ins3 := alVecRef(insts, alWrap((ni - 3)))
					op3 := alStr(xaAirInstOp(ins3))
					ds3 := xaAirInstDsts(ins3)
					as3 := xaAirInstArgs(ins3)
					if (!(alEqual(op3, "l.or") &&
						pairp(ds3) &&
						(alTail(ds3) == nil) &&
						alEqual(xaAirVDstName(alHead(ds3)), xname) &&
						alEqual(xaBeX64UseCnt(ucm, xname), 1) &&
						pairp(as3) &&
						pairp(alTail(as3)) &&
						(alTail(alTail(as3)) == nil) &&
						alEq(xaAirVOpTag(nth(0, as3)), alSym("var")) &&
						alEq(xaAirVOpTag(nth(1, as3)), alSym("var")))) {
						return nil
					} else {
						b0 := xaAirVOpArg1(nth(0, as3))
						b1 := xaAirVOpArg1(nth(1, as3))
						bm3 := xaBeX64R1wBlkBits(insts, 0, alWrap((ni - 3)), map[any]any{})
						if (alHas(bm3, b0) &&
							alHas(bm3, b1) &&
							alTruthy(xaBeX64R1wGprCleanP(xname, vmap, locMap)) &&
							alTruthy(xaBeX64R1wGprCleanP(b0, vmap, locMap)) &&
							alTruthy(xaBeX64R1wGprCleanP(b1, vmap, locMap))) {
							p0 := alGet(bm3, b0)
							p1 := alGet(bm3, b1)
							g0 := []any{b0, b1}
							g1 := func() any {
								if ((!(alTruthy(xaBeX64R1wRawSpilledP(p0, vmap, locMap)))) &&
									(alHas(pm0, p0) || alTruthy(xaBeX64R1wGprCleanP(p0, vmap, locMap)))) {
									return alCons(p0, g0)
								} else {
									return g0
								}
							}()
							g2 := func() any {
								if ((!(alTruthy(xaBeX64R1wRawSpilledP(p1, vmap, locMap)))) &&
									(alHas(pm0, p1) || alTruthy(xaBeX64R1wGprCleanP(p1, vmap, locMap)))) {
									return alCons(p1, g1)
								} else {
									return g1
								}
							}()
							return alCons(succId, g2)
						} else {
							return nil
						}
					}
				}
			}
		}
	}
}

// Precompute `xa-be-x64-r1w-blk-guard` for every block `0..nb-1` into a vector.
// local
func xaBeX64R1wAllGuards(blocks any, b any, nb any, blkidx any, pm0 any, ucm any, vmap any, locMap any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaBeX64R1wAllGuards(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			pm0,
			ucm,
			vmap,
			locMap,
			alCons(xaBeX64R1wBlkGuard(alVecRef(blocks, b), blocks, blkidx, pm0, ucm, vmap, locMap), acc),
		)
	}
}

// Intersect map `m1` (whose keys are `ks`) with map `m2`.
// local
func xaBeX64R1wMapInter(ks any, m1 any, m2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else if alHas(m2, alHead(ks)) {
		return xaBeX64R1wMapInter(alTail(ks), m1, m2, alPut(acc, alHead(ks), true))
	} else {
		return xaBeX64R1wMapInter(alTail(ks), m1, m2, acc)
	}
}

// Guard fact map holding along edge `src -> dst` given `g-in` (`bid -> guard-map`) and `guards`.
// local
func xaBeX64R1wEdgeGuards(src any, dst any, gIn any, guards any) any {
	gb0 := alGet(gIn, src)
	gb := func() any { if (gb0 == nil) { return map[any]any{} }; return gb0 }()
	gd := alVecRef(guards, src)
	if ((!(gd == nil)) && (dst == alHead(gd))) {
		return xaObjX64StrSet(alTail(gd), gb)
	} else {
		return gb
	}
}

// Propagate guard facts from block `b` across its terminator target operands `ops` into `g-in`, returning `(g-in . chg)`.
// local
func xaBeX64R1wGfEdges(b any, ops any, blocks any, blkidx any, guards any, gIn any, chg any) any {
	if (ops == nil) {
		return alCons(gIn, chg)
	} else {
		a := alHead(ops)
		br := func() any {
			if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
				return a
			} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		sid := func() any { if (br == nil) { return nil }; return alGet(blkidx, xaAirVOpArg1(br)) }()
		if ((!numberp(sid)) ||
			(sid <= 0) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, sid)), "handler"))) {
			return xaBeX64R1wGfEdges(b, alTail(ops), blocks, blkidx, guards, gIn, chg)
		} else {
			eg := xaBeX64R1wEdgeGuards(b, sid, gIn, guards)
			cur := alGet(gIn, sid)
			if (cur == nil) {
				return xaBeX64R1wGfEdges(b, alTail(ops), blocks, blkidx, guards, alPut(gIn, sid, eg), true)
			} else {
				inter := xaBeX64R1wMapInter(mapKeys(cur), cur, eg, map[any]any{})
				if (alLen(inter) < alLen(cur)) {
					return xaBeX64R1wGfEdges(b, alTail(ops), blocks, blkidx, guards, alPut(gIn, sid, inter), true)
				} else {
					return xaBeX64R1wGfEdges(b, alTail(ops), blocks, blkidx, guards, gIn, chg)
				}
			}
		}
	}
}

// One forward intersection sweep of guard facts across `blocks[b..nb)`.
// local
func xaBeX64R1wGfSweep(blocks any, b any, nb any, blkidx any, guards any, gIn any, chg any) any {
	if (b >= nb) {
		return alCons(gIn, chg)
	} else if (!(alHas(gIn, b))) {
		return xaBeX64R1wGfSweep(blocks, alWrap((b + 1)), nb, blkidx, guards, gIn, chg)
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		if (tm == nil) {
			return xaBeX64R1wGfSweep(blocks, alWrap((b + 1)), nb, blkidx, guards, gIn, chg)
		} else {
			r := xaBeX64R1wGfEdges(b, xaAirTermArgs(tm), blocks, blkidx, guards, gIn, chg)
			return xaBeX64R1wGfSweep(blocks, alWrap((b + 1)), nb, blkidx, guards, alHead(r), alTail(r))
		}
	}
}

// Compute greatest-fixpoint forward intersection guard facts `g-in` (`bid -> guard-map`; empty on block 0, handlers,
// and unreachable/unguarded paths).
// local
func xaBeX64R1wGuardFlowLoop(blocks any, nb any, blkidx any, guards any, gIn any) any {
	r := xaBeX64R1wGfSweep(blocks, 0, nb, blkidx, guards, gIn, nil)
	if alTruthy(alTail(r)) {
		return xaBeX64R1wGuardFlowLoop(blocks, nb, blkidx, guards, alHead(r))
	} else {
		return alHead(r)
	}
}

// Seed empty guard facts for every `handler` block in `blocks[b..nb)` (entered by implicit `h.catch.enter` edges).
// local
func xaBeX64R1wGfSeedHandlers(blocks any, b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "handler")) {
		return xaBeX64R1wGfSeedHandlers(blocks, alWrap((b + 1)), nb, alPut(m, b, map[any]any{}))
	} else {
		return xaBeX64R1wGfSeedHandlers(blocks, alWrap((b + 1)), nb, m)
	}
}

// Initialize `g-in` (block 0 and every handler -> `(map)`) and solve forward intersection guard flow.
// local
func xaBeX64R1wGuardFlow(blocks any, nb any, blkidx any, guards any) any {
	return xaBeX64R1wGuardFlowLoop(
		blocks,
		nb,
		blkidx,
		guards,
		xaBeX64R1wGfSeedHandlers(blocks, 0, nb, alPut(map[any]any{}, 0, map[any]any{})),
	)
}

// True when `op` is `l.mul`/`l.mul.ovf` with an immediate multiple of 8 (proves `aux.fx = 1` in MIR `imul-rri`/`imul-rr`).
// local
func xaBeX64R1wMul8P(op any, args any) any {
	return ((alEqual(op, "l.mul") || alEqual(op, "l.mul.ovf")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		((alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(nth(0, args))) &&
				(!(f64p(xaAirVOpArg1(nth(0, args))))) &&
				(alMod(xaAirVOpArg1(nth(0, args)), 8) == 0)) ||
			(alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(nth(1, args))) &&
				(!(f64p(xaAirVOpArg1(nth(1, args))))) &&
				(alMod(xaAirVOpArg1(nth(1, args)), 8) == 0))))
}

// True when `ins` proves low-3-bits-zero `aux.fx = 1` unconditionally in x86-64 MIR (`l.and %8==0`, `l.shl >=3`,
// or `l.mul`/`l.mul.ovf` by an immediate multiple of 8).
// local
func xaBeX64R1wClearsX64P(ins any) any {
	return alOr(
		xaAirLR1wClearsP(ins),
		func() any {
			return xaBeX64R1wMul8P(alStr(xaAirInstOp(ins)), xaAirInstArgs(ins))
		},
	)
}

// True when operand `a` is an immediate multiple of 8 or a var proven `vkind = 1, nfx = 0` in `ok-i64` or block guard `gb`.
// local
func xaBeX64R1wVk1ArgP(a any, okI64 any, gb any) any {
	tg := xaAirVOpTag(a)
	if alEq(tg, alSym("imm-i")) {
		k := xaAirVOpArg1(a)
		return (numberp(k) && (!f64p(k)) && (alMod(k, 8) == 0))
	} else if alEq(tg, alSym("var")) {
		v := xaAirVOpArg1(a)
		return (alHas(okI64, v) || alHas(gb, v))
	} else {
		return nil
	}
}

// Collect `val` function parameter names whose ABI entry `vkind` is `1` (strictly the first 6 GPR ABI slots, excluding
// `f64`/`f32` XMM params; params 7+ load from `gs:[512..]` with `vkind = 3` and require a bound dominated fixnum guard).
// local
func xaBeX64R1wEntryVk1Vals(params any, gprI any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		isFp := (alEqual(ty, "f64") || alEqual(ty, "f32"))
		nextG := func() any { if alTruthy(isFp) { return gprI }; return alWrap((gprI + 1)) }()
		ok := (alEqual(ty, "val") && (gprI < 6))
		return xaBeX64R1wEntryVk1Vals(
			alTail(params),
			nextG,
			func() any { if alTruthy(ok) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// True when `a` is an `'imm-i` operand fitting in a signed 32-bit x86-64 `imm32` (for `imul-rri` op 77).
// local
func xaBeX64R1wImm32P(a any) any {
	return alAnd(
		alEq(xaAirVOpTag(a), alSym("imm-i")),
		func() any {
			return func() any {
				k := xaAirVOpArg1(a)
				return (numberp(k) && (!f64p(k)) && (k >= -2147483648) && (k <= 2147483647))
			}()
		},
	)
}

// True when `i64` instruction `ins` preserves `vkind = 1, nfx = 0` in x86-64 MIR (`xav-amir-update-vkind`) given
// `ok-val`, `ok-i64`, block guard map `gb`, and in-block decoded-fixnum (`sar 3` in `rax..r11`) map `dec-m`.
// local
func xaBeX64R1wPreservesVk1P(ins any, okVal any, okI64 any, gb any, decM any) any {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	if alTruthy(xaBeX64R1wClearsX64P(ins)) {
		return true
	} else if alEqual(op, "l.val.bits") {
		return alAnd(
			pairp(as),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(alHead(as)), alSym("var")),
					func() any {
						return func() any {
							v := xaAirVOpArg1(alHead(as))
							return (alHas(okVal, v) || alHas(gb, v))
						}()
					},
				)
			},
		)
	} else if (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.add.ovf") ||
		alEqual(op, "l.sub.ovf")) {
		return alAnd(
			pairp(as),
			func() any {
				return alAnd(
					pairp(alTail(as)),
					func() any {
						return alAnd(
							xaBeX64R1wVk1ArgP(nth(0, as), okI64, gb),
							func() any {
								return xaBeX64R1wVk1ArgP(nth(1, as), okI64, gb)
							},
						)
					},
				)
			},
		)
	} else if (alEqual(op, "l.shl") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaBeX64R1wVk1ArgP(nth(0, as), okI64, gb))) {
		return true
	} else if ((alEqual(op, "l.mul") || alEqual(op, "l.mul.ovf")) && pairp(as) && pairp(alTail(as))) {
		a0 := nth(0, as)
		a1 := nth(1, as)
		return alOr(
			alAnd(xaBeX64R1wVk1ArgP(a0, okI64, gb), func() any { return xaBeX64R1wVk1ArgP(a1, okI64, gb) }),
			func() any {
				return alOr(
					alAnd(xaBeX64R1wVk1ArgP(a0, okI64, gb), func() any { return xaBeX64R1wImm32P(a1) }),
					func() any {
						return alOr(
							alAnd(
								alEqual(op, "l.mul"),
								func() any {
									return alAnd(xaBeX64R1wVk1ArgP(a1, okI64, gb), func() any { return xaBeX64R1wImm32P(a0) })
								},
							),
							func() any {
								return alOr(
									alAnd(
										xaBeX64R1wVk1ArgP(a0, okI64, gb),
										func() any {
											return (alEq(xaAirVOpTag(a1), alSym("var")) && alHas(decM, xaAirVOpArg1(a1)))
										},
									),
									func() any {
										return alAnd(
											xaBeX64R1wVk1ArgP(a1, okI64, gb),
											func() any {
												return (alEq(xaAirVOpTag(a0), alSym("var")) && alHas(decM, xaAirVOpArg1(a0)))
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
	} else if (alEqual(op, "l.select") && (xaListLen(as) >= 3)) {
		return alAnd(
			xaBeX64R1wVk1ArgP(nth(1, as), okI64, gb),
			func() any {
				return xaBeX64R1wVk1ArgP(nth(2, as), okI64, gb)
			},
		)
	} else {
		return nil
	}
}

// Strict positive allowlist of runtime helpers proven disjoint from both `xav-rt-i64-unbox-p` and `xav-rt-nonfx-ret-p`
// AND never inline-expanded by `xa-be-x64-emit-call-rt` (`src/xa_be_x64_isel_a2.aln`, which only inlines
// `rt_w1d_{in_nursery,vec_writable,hash_seed}`), so every allowlisted site emits `(9 rt-name)` and `xav-amir-call-post-st`
// unconditionally assigns `vkind = 1, nfx = 0` to its `"val"` return in `rax`.
// local
func xaBeX64R1wRtVk1P(tgt any) any {
	return alAnd(
		stringp(tgt),
		func() any {
			return func() any {
				__xar_case_k := tgt
				switch __xar_case_k {
				case "rt_b_bytes_skip_ws", "rt_b_bytes_scan_atom", "rt_b_bytes_find_byte", "rt_b_bytes_find_byte_in", "rt_b_bytes_find_html_special", "rt_b_len", "rt_b_vec_len", "rt_b_str_len", "rt_b_map_len", "rt_b_at", "rt_b_vec_ref", "rt_b_car", "rt_b_cdr", "rt_b_nth", "rt_b_map_get", "rt_b_map_get_id_sub", "rt_b_map_get_sym_raw", "rt_b_map_has_sym_raw", "rt_b_map_get_str_sub", "rt_add2", "rt_sub2", "rt_mul2", "rt_div2", "rt_mod2", "rt_neg", "rt_add2_fold", "rt_sub2_fold", "rt_mul2_fold", "rt_i64_to_val", "rt_u64_to_val", "rt_str_range_to_sym", "rt_str_range_to_str":
					return true
				default:
					return nil
				}
			}()
		},
	)
}

// True when string `s` ends with `"$f64"` (f64-ABI callee whose `ret-vk` is raw `2` in `xav-amir-call-post-st`).
// local
func xaBeX64R1wF64abiP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd((alLen(s) >= 4), func() any { return stringEqAt(s, alWrap((alLen(s) - 4)), "$f64") })
		},
	)
}

// True when `tgt` is in the caller's `ipra-m` map (IPRA call where `rdx/rcx/r8` do not receive `vkind = 1` in IRV).
// local
func xaBeX64R1wIpraTgtP(tgt any, ipraM any) any {
	return (stringp(tgt) && (!(ipraM == nil)) && alHas(ipraM, tgt))
}

// Seed all leading `"val"` destinations `0..3` of a non-IPRA, non-`$f64` `mv-exact` direct user call into `ok-val`
// (`rax/rdx/rcx/r8` all receive `vkind = 1, nfx = 0` in `xav-amir-call-post-st` without `mov $7` / `cmovge`).
// local
func xaBeX64R1wSeedMvVals(ds any, idx any, okVal any) any {
	if ((ds == nil) || (idx >= 4)) {
		return okVal
	} else {
		d := alHead(ds)
		if alEqual(alStr(xaAirVParamType(d)), "val") {
			return xaBeX64R1wSeedMvVals(alTail(ds), alWrap((idx + 1)), alPut(okVal, xaAirVDstName(d), true))
		} else {
			return okVal
		}
	}
}

// True when `ins` is a `call`/`call.u`/`call.clo`/`call.rt` whose `"val"` dst in `rax` unconditionally gets `vkind = 1, nfx = 0`.
// local
func xaBeX64R1wCallVk1P(op any, as any, ipraM any) any {
	if alEqual(op, "call.clo") {
		return true
	} else if (alEqual(op, "call") || alEqual(op, "call.u")) {
		tgt := func() any { if pairp(as) { return xaAirVCalleeName(as) }; return nil }()
		return (stringp(tgt) &&
			(!alTruthy(xaBeX64R1wF64abiP(tgt))) &&
			((!(alTruthy(xaBeX64R1wIpraTgtP(tgt, ipraM)))) || (!((alGet(ipraM, tgt) & 1) == 0))))
	} else if alEqual(op, "call.rt") {
		tgt := func() any { if pairp(as) { return xaAirVCalleeName(as) }; return nil }()
		return alAnd(
			xaBeX64R1wRtVk1P(tgt),
			func() any {
				return ((!(alTruthy(xaBeX64R1wIpraTgtP(tgt, ipraM)))) || (!((alGet(ipraM, tgt) & 1) == 0)))
			},
		)
	} else {
		return nil
	}
}

// True when a multi-dst `mv-exact` direct call guarantees `vkind = 1, nfx = 0` on `rax/rdx/rcx/r8` in `xav-amir-call-post-st`.
// local
func xaBeX64R1wMvCallVk1P(op any, as any, attrs any, ipraM any) any {
	return alAnd(
		(alEqual(op, "call") || alEqual(op, "call.u")),
		func() any {
			return alAnd(
				(!(xaAirVGetAttr(attrs, "mv-exact") == nil)),
				func() any {
					return alAnd(
						pairp(as),
						func() any {
							return func() any {
								tgt := xaAirVCalleeName(as)
								return (stringp(tgt) &&
									(!(alEqual(tgt, "rt_b_funcall"))) &&
									(!alTruthy(xaBeX64R1wF64abiP(tgt))) &&
									(!(alTruthy(xaBeX64R1wIpraTgtP(tgt, ipraM)))))
							}()
						},
					)
				},
			)
		},
	)
}

// Initialize optimistic greatest-fixpoint sets `(ok-val . ok-i64)` across `blocks[b..nb)` (excluding raw-spilled `i64`s
// and BigInt `h.const` immediates outside 61-bit fixnum range, which lower to static `xbig_*` loads with `nfx = 1`).
// local
func xaBeX64R1wVk1SeedInsts(insts any, j any, n any, vmap any, locMap any, ipraM any, okVal any, okI64 any) any {
	if (j >= n) {
		return alCons(okVal, okI64)
	} else {
		ins := alVecRef(insts, j)
		ds := xaAirInstDsts(ins)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d0 := func() any { if pairp(ds) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dt := func() any { if pairp(ds) { return alStr(xaAirVParamType(alHead(ds))) }; return "" }()
		ov1 := func() any {
			if (pairp(ds) &&
				pairp(alTail(ds)) &&
				alTruthy(xaBeX64R1wMvCallVk1P(op, as, xaAirInstAttrs(ins), ipraM))) {
				return xaBeX64R1wSeedMvVals(ds, 0, okVal)
			} else if ((!(d0 == nil)) &&
				alEqual(dt, "val") &&
				((alEqual(op, "h.const") &&
						pairp(as) &&
						alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
						alTruthy(func() any {
							k := xaAirVOpArg1(alHead(as))
							return alAnd(
								numberp(k),
								func() any {
									return alAnd((!f64p(k)), func() any { return xaBeX64FixnumFits(k) })
								},
							)
						}())) ||
					alEqual(op, "l.fix.word") ||
					alEqual(op, "l.select") ||
					alEqual(op, "h.refine") ||
					alEqual(op, "l.copy") ||
					alTruthy(xaBeX64R1wCallVk1P(op, as, ipraM)))) {
				return alPut(okVal, d0, true)
			} else {
				return okVal
			}
		}()
		oi1 := func() any { if ((!(d0 == nil)) && alEqual(dt, "i64") && (!(alTruthy(xaBeX64R1wRawSpilledP(d0, vmap, locMap))))) { return alPut(okI64, d0, true) }; return okI64 }()
		return xaBeX64R1wVk1SeedInsts(insts, alWrap((j + 1)), n, vmap, locMap, ipraM, ov1, oi1)
	}
}

// Seed non-entry block parameters into optimistic `(ok-val . ok-i64)` (excluding raw-spilled `i64` params).
// local
func xaBeX64R1wVk1SeedPs(ps any, vmap any, locMap any, okVal any, okI64 any) any {
	if (ps == nil) {
		return alCons(okVal, okI64)
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		ov1 := func() any { if alEqual(ty, "val") { return alPut(okVal, nm, true) }; return okVal }()
		oi1 := func() any { if (alEqual(ty, "i64") && (!(alTruthy(xaBeX64R1wRawSpilledP(nm, vmap, locMap))))) { return alPut(okI64, nm, true) }; return okI64 }()
		return xaBeX64R1wVk1SeedPs(alTail(ps), vmap, locMap, ov1, oi1)
	}
}

// Seed optimistic `(ok-val . ok-i64)` across all `blocks[b..nb)` (never seeding entry or `handler` block params).
// local
func xaBeX64R1wVk1SeedBlks(blocks any, b any, nb any, vmap any, locMap any, ipraM any, okVal any, okI64 any) any {
	if (b >= nb) {
		return alCons(okVal, okI64)
	} else {
		blk := alVecRef(blocks, b)
		r0 := func() any { if ((b > 0) && (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) { return xaBeX64R1wVk1SeedPs(xaAirBlkParams(blk), vmap, locMap, okVal, okI64) }; return alCons(okVal, okI64) }()
		insts := xaAirBlkInsts(blk)
		r1 := xaBeX64R1wVk1SeedInsts(insts, 0, alLen(insts), vmap, locMap, ipraM, alHead(r0), alTail(r0))
		return xaBeX64R1wVk1SeedBlks(blocks, alWrap((b + 1)), nb, vmap, locMap, ipraM, alHead(r1), alTail(r1))
	}
}

// Prune any `ok-val` / `ok-i64` destination in `insts[j..n)` whose op no longer proves `vkind = 1, nfx = 0`.
// Any `tag0` `l.fix.word` whose operand is in `tm0` always produces `vkind = 1, nfx = 0` in the emitted MIR: if its
// operand stays in `ok-i64`/`gb` it inherits `vkind = 1, nfx = 0`, otherwise `strip-blks` strips `tag0` so it emits
// `and -8` (which unconditionally produces `vkind = 1, nfx = 0`), preventing one cold raw spill from poisoning a loop.
// local
func xaBeX64R1wVk1Insts(insts any, j any, n any, gb any, vmap any, locMap any, rawRegs any, tm0 any, decM any, okVal any, okI64 any) any {
	if (j >= n) {
		return alCons(okVal, okI64)
	} else {
		ins := alVecRef(insts, j)
		ds := xaAirInstDsts(ins)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d0 := func() any { if pairp(ds) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dt := func() any { if pairp(ds) { return alStr(xaAirVParamType(alHead(ds))) }; return "" }()
		ov1 := func() any {
			if ((d0 == nil) || (!(alEqual(dt, "val"))) || (!(alHas(okVal, d0)))) {
				return okVal
			} else if (alEqual(op, "h.const") ||
				alEqual(op, "call") ||
				alEqual(op, "call.u") ||
				alEqual(op, "call.clo") ||
				alEqual(op, "call.rt")) {
				return okVal
			} else if alEqual(op, "l.fix.word") {
				if ((!(alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0")))) ||
					(pairp(as) &&
						(alTruthy(xaBeX64R1wVk1ArgP(alHead(as), okI64, gb)) ||
							(alEq(xaAirVOpTag(alHead(as)), alSym("var")) && alHas(tm0, xaAirVOpArg1(alHead(as))))))) {
					return okVal
				} else {
					return alDel(okVal, d0)
				}
			} else if (alEqual(op, "l.select") && (xaListLen(as) >= 3)) {
				a1 := nth(1, as)
				a2 := nth(2, as)
				if (alEq(xaAirVOpTag(a1), alSym("var")) &&
					alTruthy(func() any {
						v1 := xaAirVOpArg1(a1)
						return (alHas(okVal, v1) || alHas(gb, v1))
					}()) &&
					alEq(xaAirVOpTag(a2), alSym("var")) &&
					alTruthy(func() any {
						v2 := xaAirVOpArg1(a2)
						return (alHas(okVal, v2) || alHas(gb, v2))
					}())) {
					return okVal
				} else {
					return alDel(okVal, d0)
				}
			} else if (alEqual(op, "h.refine") || alEqual(op, "l.copy")) {
				if (pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
					alTruthy(func() any {
						v0 := xaAirVOpArg1(alHead(as))
						return (alHas(okVal, v0) || alHas(gb, v0))
					}())) {
					return okVal
				} else {
					return alDel(okVal, d0)
				}
			} else {
				return alDel(okVal, d0)
			}
		}()
		oi1 := func() any {
			if ((!(d0 == nil)) &&
				alEqual(dt, "i64") &&
				alHas(okI64, d0) &&
				(!(alTruthy(xaBeX64R1wPreservesVk1P(ins, ov1, okI64, gb, decM))))) {
				return alDel(okI64, d0)
			} else {
				return okI64
			}
		}()
		dec1 := func() any {
			if (alEqual(op, "l.select") || alTruthy(xaAirLR1wCallInsP(ins))) {
				return map[any]any{}
			} else if (alEqual(op, "l.sar") &&
				(!(d0 == nil)) &&
				alEqual(dt, "i64") &&
				pairp(as) &&
				pairp(alTail(as)) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
				alTruthy(xaBeX64R1wVk1ArgP(nth(0, as), oi1, gb)) &&
				alTruthy(xaBeX64R1wDecRegP(d0, vmap, locMap, rawRegs))) {
				return alPut(decM, d0, true)
			} else {
				return decM
			}
		}()
		return xaBeX64R1wVk1Insts(insts, alWrap((j + 1)), n, gb, vmap, locMap, rawRegs, tm0, dec1, ov1, oi1)
	}
}

// Collect incoming edge `(src-bid . arg-list)` pairs per block name into `inc-m`.
// local
func xaBeX64R1wIncEdgesOps(src any, ops any, incM any) any {
	if (ops == nil) {
		return incM
	} else {
		a := alHead(ops)
		br := func() any {
			if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
				return a
			} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		return xaBeX64R1wIncEdgesOps(
			src,
			alTail(ops),
			func() any {
				if (br == nil) {
					return incM
				} else {
					nm := xaAirVOpArg1(br)
					return alPut(incM, nm, alCons(alCons(src, nth(2, br)), alGet(incM, nm)))
				}
			}(),
		)
	}
}

// Collect all incoming edge `(src-bid . arg-list)` lists across `blocks[b..nb)`.
// local
func xaBeX64R1wIncEdges(blocks any, b any, nb any, incM any) any {
	if (b >= nb) {
		return incM
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaBeX64R1wIncEdges(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (tm == nil) { return incM }; return xaBeX64R1wIncEdgesOps(b, xaAirTermArgs(tm), incM) }(),
		)
	}
}

// True when terminator `(op . ta)` is a direct self-tailcall (`tailcall`/`tailcall.u` resolved via `xa-be-x64-fn-lbl`,
// or non-variadic `tailcall.rt` targeting its raw symbol) whose emitted jump label matches `fn-lbl` or an `(entry ...)`
// alias in `aliases`.
// local
func xaBeX64R1wSelfTcP(op any, ta any, fnLbl any, aliases any, fnLblMap any) any {
	return alAnd(
		pairp(ta),
		func() any {
			return func() any {
				cn := xaAirVCalleeName(ta)
				return alAnd(
					stringp(cn),
					func() any {
						return func() any {
							tgt := func() any {
								if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
									return xaBeX64FnLbl(cn, fnLblMap)
								} else if (alEqual(op, "tailcall.rt") && (!alTruthy(xaBeX64RtVariadicP(cn)))) {
									return cn
								} else {
									return nil
								}
							}()
							return ((!(tgt == nil)) &&
								(alEqual(tgt, fnLbl) || (pairp(aliases) && (!(member(tgt, aliases) == nil)))))
						}()
					},
				)
			}()
		},
	)
}

// Add every direct self-tailcall in `blocks[b..nb)` to `inc-m` as an incoming edge `(src-bid . arg-list)` of block 0
// (`b0nm`): a self tail call re-enters the entry, so alien-ir-verify joins its arguments into the entry parameter state.
// local
func xaBeX64R1wSelfTcEdges(blocks any, b any, nb any, fnLbl any, aliases any, fnLblMap any, b0nm any, incM any) any {
	if (b >= nb) {
		return incM
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		return xaBeX64R1wSelfTcEdges(
			blocks,
			alWrap((b + 1)),
			nb,
			fnLbl,
			aliases,
			fnLblMap,
			b0nm,
			func() any { if alTruthy(xaBeX64R1wSelfTcP(op, ta, fnLbl, aliases, fnLblMap)) { return alPut(incM, b0nm, alCons(alCons(b, alTail(ta)), alGet(incM, b0nm))) }; return incM }(),
		)
	}
}

// True when every incoming edge `(src-bid . arg-list)` in `edges` passes an `ok` operand (or self `pnm`) at index `idx`.
// local
func xaBeX64R1wPhiAllOkP(edges any, dst any, idx any, pnm any, isVal any, gIn any, guards any, okVal any, okI64 any) any {
	if (edges == nil) {
		return true
	} else {
		ed := alHead(edges)
		src := alHead(ed)
		args := alTail(ed)
		eg := xaBeX64R1wEdgeGuards(src, dst, gIn, guards)
		a := func() any { if (idx < xaListLen(args)) { return nth(idx, args) }; return nil }()
		if ((!(a == nil)) &&
			((alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) ||
				alTruthy(func() any {
					if alTruthy(isVal) {
						return alAnd(
							alEq(xaAirVOpTag(a), alSym("var")),
							func() any {
								return func() any {
									v := xaAirVOpArg1(a)
									return (alHas(okVal, v) || alHas(eg, v))
								}()
							},
						)
					} else {
						return xaBeX64R1wVk1ArgP(a, okI64, eg)
					}
				}()))) {
			return xaBeX64R1wPhiAllOkP(alTail(edges), dst, idx, pnm, isVal, gIn, guards, okVal, okI64)
		} else {
			return nil
		}
	}
}

// Prune any block param in `ok-val`/`ok-i64` that has a non-`ok` incoming edge.
// local
func xaBeX64R1wVk1Phis(ps any, idx any, dst any, edges any, gIn any, guards any, okVal any, okI64 any) any {
	if (ps == nil) {
		return alCons(okVal, okI64)
	} else {
		p := alHead(ps)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		ov1 := func() any {
			if (alEqual(ty, "val") &&
				alHas(okVal, nm) &&
				((edges == nil) ||
					(!(alTruthy(xaBeX64R1wPhiAllOkP(edges, dst, idx, nm, true, gIn, guards, okVal, okI64)))))) {
				return alDel(okVal, nm)
			} else {
				return okVal
			}
		}()
		oi1 := func() any {
			if (alEqual(ty, "i64") &&
				alHas(okI64, nm) &&
				((edges == nil) ||
					(!(alTruthy(xaBeX64R1wPhiAllOkP(edges, dst, idx, nm, nil, gIn, guards, ov1, okI64)))))) {
				return alDel(okI64, nm)
			} else {
				return okI64
			}
		}()
		return xaBeX64R1wVk1Phis(alTail(ps), alWrap((idx + 1)), dst, edges, gIn, guards, ov1, oi1)
	}
}

// One greatest-fixpoint prune sweep over `blocks[b..nb)` (enforcing back-edge soundness on loop-header block 0 too).
// local
func xaBeX64R1wVk1Blks(blocks any, b any, nb any, incM any, gIn any, guards any, vmap any, locMap any, rawVids any, tm0 any, okVal any, okI64 any) any {
	if (b >= nb) {
		return alCons(okVal, okI64)
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		edges := alGet(incM, xaAirBlkName(blk))
		r0 := func() any {
			if (ps == nil) {
				return alCons(okVal, okI64)
			} else if ((b == 0) && (edges == nil)) {
				return alCons(okVal, okI64)
			} else {
				return xaBeX64R1wVk1Phis(ps, 0, b, edges, gIn, guards, okVal, okI64)
			}
		}()
		gb0 := alGet(gIn, b)
		gb := func() any { if (gb0 == nil) { return map[any]any{} }; return gb0 }()
		insts := xaAirBlkInsts(blk)
		r1 := xaBeX64R1wVk1Insts(
			insts,
			0,
			alLen(insts),
			gb,
			vmap,
			locMap,
			rawVids,
			tm0,
			map[any]any{},
			alHead(r0),
			alTail(r0),
		)
		return xaBeX64R1wVk1Blks(
			blocks,
			alWrap((b + 1)),
			nb,
			incM,
			gIn,
			guards,
			vmap,
			locMap,
			rawVids,
			tm0,
			alHead(r1),
			alTail(r1),
		)
	}
}

// Greatest fixpoint computing `ok-i64` (values proven `vkind = 1, nfx = 0` without raw spill loss or unproven ops).
// local
func xaBeX64R1wVk1Fix(blocks any, nb any, incM any, gIn any, guards any, vmap any, locMap any, rawVids any, tm0 any, okVal any, okI64 any) any {
	r := xaBeX64R1wVk1Blks(blocks, 0, nb, incM, gIn, guards, vmap, locMap, rawVids, tm0, okVal, okI64)
	if ((alLen(alHead(r)) == alLen(okVal)) && (alLen(alTail(r)) == alLen(okI64))) {
		return alTail(r)
	} else {
		return xaBeX64R1wVk1Fix(
			blocks,
			nb,
			incM,
			gIn,
			guards,
			vmap,
			locMap,
			rawVids,
			tm0,
			alHead(r),
			alTail(r),
		)
	}
}

// True when `ins` is a `tag0` `l.fix.word` whose input is in `tm0` and unproven by both `ok-i64` and block guard `gb`.
// local
func xaBeX64R1wStripOneP(ins any, tm0 any, okI64 any, gb any) any {
	return alAnd(
		alEqual(alStr(xaAirInstOp(ins)), "l.fix.word"),
		func() any {
			return alAnd(
				xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0"),
				func() any {
					return alAnd(
						pairp(xaAirInstArgs(ins)),
						func() any {
							return func() any {
								a0 := alHead(xaAirInstArgs(ins))
								return alAnd(
									alEq(xaAirVOpTag(a0), alSym("var")),
									func() any {
										return func() any {
											v := xaAirVOpArg1(a0)
											return (alHas(tm0, v) && (!(alHas(okI64, v))) && ((gb == nil) || (!(alHas(gb, v)))))
										}()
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

// Strip `tag0` from unproven `l.fix.word` sites in `insts[i..n)` of one block, or return nil if unchanged.
// local
func xaBeX64R1wStripInsts(insts any, i any, n any, tm0 any, okI64 any, gb any, acc any, chg any) any {
	if (i >= n) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		if alTruthy(xaBeX64R1wStripOneP(ins, tm0, okI64, gb)) {
			return xaBeX64R1wStripInsts(
				insts,
				alWrap((i + 1)),
				n,
				tm0,
				okI64,
				gb,
				alCons(xaAirMkInst(
					xaAirInstDsts(ins),
					xaAirInstOp(ins),
					xaAirInstArgs(ins),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirLR1wDropTag0(xaAirInstAttrs(ins), nil),
				), acc),
				true,
			)
		} else {
			return xaBeX64R1wStripInsts(insts, alWrap((i + 1)), n, tm0, okI64, gb, alCons(ins, acc), chg)
		}
	}
}

// Strip `tag0` per block across `blocks[b..nb)` using `g-in` (or unconditionally for `tm0` when `g-in` is nil).
// local
func xaBeX64R1wStripBlks(blocks any, b any, nb any, tm0 any, okI64 any, gIn any, acc any, chg any) any {
	if (b >= nb) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		gb := func() any { if (gIn == nil) { return nil }; return alGet(gIn, b) }()
		ni := xaBeX64R1wStripInsts(insts, 0, alLen(insts), tm0, okI64, gb, nil, nil)
		return xaBeX64R1wStripBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			tm0,
			okI64,
			gIn,
			alCons(func() any {
				if (ni == nil) {
					return blk
				} else {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						ni,
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				}
			}(), acc),
			alOr(chg, func() any { return (!(ni == nil)) }),
		)
	}
}

// Propagate `val`-param taint through `val` select/refine/copy/tag0-fixword and `i64` ops in `insts[j..n)` into
// `(vtm . tm)`. Skips memory loads (`l.load`/`l.loadx`, which never propagate index low-bits) and `aux.fx`-proving ops.
func xaBeX64R1wPtInsts(insts any, j any, n any, vtm any, tm any) any {
	if (j >= n) {
		return alCons(vtm, tm)
	} else {
		ins := alVecRef(insts, j)
		ds := xaAirInstDsts(ins)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		d0 := func() any { if pairp(ds) { return xaAirVDstName(alHead(ds)) }; return nil }()
		dty := func() any { if pairp(ds) { return alStr(xaAirVParamType(alHead(ds))) }; return "" }()
		vtaintP := alAnd(
			(!(d0 == nil)),
			func() any {
				return alAnd(
					alEqual(dty, "val"),
					func() any {
						return func() any {
							if (alEqual(op, "l.select") && (xaListLen(as) >= 3)) {
								return alOr(
									xaAirLR1wTaintedOpP(nth(1, as), vtm),
									func() any {
										return xaAirLR1wTaintedOpP(nth(2, as), vtm)
									},
								)
							} else if (alEqual(op, "h.refine") || alEqual(op, "l.copy")) {
								return alAnd(pairp(as), func() any { return xaAirLR1wTaintedOpP(alHead(as), vtm) })
							} else if (alEqual(op, "l.fix.word") && alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0"))) {
								return alAnd(pairp(as), func() any { return xaAirLR1wTaintedOpP(alHead(as), tm) })
							} else {
								return nil
							}
						}()
					},
				)
			},
		)
		vtm1 := func() any { if alTruthy(vtaintP) { return alPut(vtm, d0, true) }; return vtm }()
		taintP := alAnd(
			(!(d0 == nil)),
			func() any {
				return alAnd(
					alEqual(dty, "i64"),
					func() any {
						return func() any {
							if alEqual(op, "l.val.bits") {
								return (pairp(as) &&
									alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
									alHas(vtm1, xaAirVOpArg1(alHead(as))))
							} else if alTruthy(xaBeX64R1wClearsX64P(ins)) {
								return nil
							} else if (alEqual(op, "l.load") || alEqual(op, "l.loadx")) {
								return nil
							} else if alTruthy(stringEqAt(op, 0, "l.")) {
								return xaAirLR1wAnyTaintedP(as, tm)
							} else {
								return nil
							}
						}()
					},
				)
			},
		)
		return xaBeX64R1wPtInsts(
			insts,
			alWrap((j + 1)),
			n,
			vtm1,
			func() any { if alTruthy(taintP) { return alPut(tm, d0, true) }; return tm }(),
		)
	}
}

// Propagate `val` and `i64` param taint along one edge `(params, vals)`.
func xaBeX64R1wPtParams(params any, vals any, vtm any, tm any) any {
	if ((params == nil) || (vals == nil)) {
		return alCons(vtm, tm)
	} else {
		p := alHead(params)
		ty := alStr(xaAirVParamType(p))
		nm := xaAirVParamName(p)
		v := alHead(vals)
		return xaBeX64R1wPtParams(
			alTail(params),
			alTail(vals),
			func() any { if (alEqual(ty, "val") && alTruthy(xaAirLR1wTaintedOpP(v, vtm))) { return alPut(vtm, nm, true) }; return vtm }(),
			func() any { if (alEqual(ty, "i64") && alTruthy(xaAirLR1wTaintedOpP(v, tm))) { return alPut(tm, nm, true) }; return tm }(),
		)
	}
}

// Propagate `(vtm . tm)` across all outgoing terminator edges `args` of a block.
func xaBeX64R1wPtEdges(args any, fn any, vtm any, tm any) any {
	if (args == nil) {
		return alCons(vtm, tm)
	} else {
		a := alHead(args)
		br := func() any {
			if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
				return a
			} else if alEq(xaAirVOpTag(a), alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		bi := func() any { if (br == nil) { return nil }; return alGet(xaAirFnBlkidx(fn), xaAirVOpArg1(br)) }()
		if numberp(bi) {
			r := xaBeX64R1wPtParams(xaAirBlkParams(alVecRef(xaAirFnBlocks(fn), bi)), nth(2, br), vtm, tm)
			return xaBeX64R1wPtEdges(alTail(args), fn, alHead(r), alTail(r))
		} else {
			return xaBeX64R1wPtEdges(alTail(args), fn, vtm, tm)
		}
	}
}

// One pass of `val`-param taint over `blocks[b..nb)`.
func xaBeX64R1wPtBlks(blocks any, b any, nb any, fn any, vtm any, tm any) any {
	if (b >= nb) {
		return alCons(vtm, tm)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ri := xaBeX64R1wPtInsts(insts, 0, alLen(insts), vtm, tm)
		vtm1 := alHead(ri)
		tm1 := alTail(ri)
		term := xaAirBlkTerm(blk)
		if (!(term == nil)) {
			r := xaBeX64R1wPtEdges(xaAirTermArgs(term), fn, vtm1, tm1)
			return xaBeX64R1wPtBlks(blocks, alWrap((b + 1)), nb, fn, alHead(r), alTail(r))
		} else {
			return xaBeX64R1wPtBlks(blocks, alWrap((b + 1)), nb, fn, vtm1, tm1)
		}
	}
}

// Fixpoint of `val`-param taint returning the candidate tainted `i64` map.
func xaBeX64R1wPtFix(blocks any, nb any, fn any, vtm any, tm any) any {
	r := xaBeX64R1wPtBlks(blocks, 0, nb, fn, vtm, tm)
	if ((alLen(alHead(r)) == alLen(vtm)) && (alLen(alTail(r)) == alLen(tm))) {
		return alTail(r)
	} else {
		return xaBeX64R1wPtFix(blocks, nb, fn, alHead(r), alTail(r))
	}
}

// Post-RA R1 legalization for `val`-param-derived `l.fix.word (attr tag0 t)` sites: collects ALL `val`-param
// candidates (never globally exempting guarded params), solves path-sensitive forward-intersection guard facts bound
// strictly to fused `l.and 7 + l.eq/ne 0 + br` edges, and runs a greatest-fixpoint `vkind = 1, nfx = 0` proof over
// RA's `loc-map`, CSP `save-plan`, instructions, and phi/back-edge joins (including loop-header block 0).
func xaBeX64R1wParamRaFn(fn any, mfn any, vmap any, ra any, fnLblMap any, ipraM any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	if ((nb == 0) || (!(alTruthy(xaBeX64R1wPneedP(blocks, 0, nb, 0))))) {
		return nil
	} else {
		pm0 := xaBeX64R1wFixParams(xaAirFnParams(fn), map[any]any{})
		if (alLen(pm0) == 0) {
			return nil
		} else {
			tm0 := xaBeX64R1wPtFix(blocks, nb, fn, pm0, map[any]any{})
			if (alLen(tm0) == 0) {
				return nil
			} else {
				blkidx := xaAirFnBlkidx(fn)
				locMap := xaAirRaResLocMap(ra)
				rawVids := xaBeX64R1wCspRawVids(ra, locMap)
				ucm := xaBeX64CountFnUses(blocks, nb, vmap, alLen(xaAirRaMfnVregs(mfn)))
				fnLbl := xaBeX64FnLbl(alStr(xaAirFnName(fn)), fnLblMap)
				incM := xaBeX64R1wSelfTcEdges(
					blocks,
					0,
					nb,
					fnLbl,
					xaBeX64FnEntryAliases(xaAirFnAttrs(fn), nil),
					fnLblMap,
					xaAirBlkName(alVecRef(blocks, 0)),
					xaBeX64R1wIncEdges(blocks, 0, nb, map[any]any{}),
				)
				immPm0 := func() any { if (alGet(incM, xaAirBlkName(alVecRef(blocks, 0))) == nil) { return pm0 }; return map[any]any{} }()
				guards := xaBeX64R1wAllGuards(blocks, 0, nb, blkidx, immPm0, ucm, vmap, locMap, nil)
				gIn := xaBeX64R1wGuardFlow(blocks, nb, blkidx, guards)
				okV0 := xaBeX64R1wEntryVk1Vals(xaAirFnParams(fn), 0, map[any]any{})
				seed := xaBeX64R1wVk1SeedBlks(blocks, 0, nb, vmap, locMap, ipraM, okV0, map[any]any{})
				okI64 := xaBeX64R1wVk1Fix(
					blocks,
					nb,
					incM,
					gIn,
					guards,
					vmap,
					locMap,
					rawVids,
					tm0,
					alHead(seed),
					alTail(seed),
				)
				nbs := xaBeX64R1wStripBlks(blocks, 0, nb, tm0, okI64, gIn, nil, nil)
				if (nbs == nil) {
					return nil
				} else {
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						nbs,
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						blkidx,
						xaAirFnAttrs(fn),
					)
				}
			}
		}
	}
}

// Fail-closed conservative strip: drop `tag0` from every `val`-param-derived `l.fix.word` in `fn`, or nil if none.
// local
func xaBeX64R1wStripAllFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	if ((nb == 0) || (!(alTruthy(xaBeX64R1wPneedP(blocks, 0, nb, 0))))) {
		return nil
	} else {
		pm0 := xaBeX64R1wFixParams(xaAirFnParams(fn), map[any]any{})
		if (alLen(pm0) == 0) {
			return nil
		} else {
			tm0 := xaBeX64R1wPtFix(blocks, nb, fn, pm0, map[any]any{})
			nbs := func() any { if (alLen(tm0) == 0) { return nil }; return xaBeX64R1wStripBlks(blocks, 0, nb, tm0, map[any]any{}, nil, nil, nil) }()
			if (nbs == nil) {
				return nil
			} else {
				return xaAirMkFn(
					xaAirFnName(fn),
					xaAirFnParams(fn),
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					nbs,
					xaAirFnValtbl(fn),
					xaAirFnValord(fn),
					xaAirFnBlkidx(fn),
					xaAirFnAttrs(fn),
				)
			}
		}
	}
}

// Single RA (+ optional remat) pass returning `(list air-fn mir ra)`.
// local
func xaBeX64RaRematOnce(airFn any, fastRaP any, checkP any, target any, nogcFns any, ipraM any) any {
	mir0 := xaBeX64IpraApply(xaBeX64BuildMirNogc(airFn, target, nogcFns), airFn, ipraM)
	ra0 := func() any { if alTruthy(fastRaP) { return xaAirRaAllocateFastOpts(nth(0, mir0), target, checkP) }; return xaAirRaAllocateOpts(nth(0, mir0), target, checkP) }()
	fn1 := func() any { if alTruthy(fastRaP) { return nil }; return xaAirRaRematFn(airFn, nth(0, mir0), ra0, target) }()
	if (fn1 == nil) {
		return []any{airFn, mir0, ra0}
	} else {
		mir1 := xaBeX64IpraApply(xaBeX64BuildMirNogc(fn1, target, nogcFns), fn1, ipraM)
		ra1 := xaAirRaAllocateOpts(nth(0, mir1), target, checkP)
		if alTruthy(xaAirRaRematBetterP(ra0, ra1)) {
			return []any{fn1, mir1, ra1}
		} else {
			return []any{airFn, mir0, ra0}
		}
	}
}

// Bounded post-RA fixpoint applying `xa-be-x64-r1w-param-ra-fn` until verified clean; fails closed by stripping all
// remaining `val`-param-derived `tag0` sites and re-allocating once if the iteration bound `rem` is exhausted.
// local
func xaBeX64R1wPostRaFix(airFn any, mir any, ra any, fastRaP any, checkP any, target any, nogcFns any, ipraM any, fnLblMap any, rem any) any {
	nfn := xaBeX64R1wParamRaFn(airFn, nth(0, mir), nth(1, mir), ra, fnLblMap, ipraM)
	if (nfn == nil) {
		return []any{airFn, mir, ra}
	} else if (rem <= 0) {
		ffn := xaBeX64R1wStripAllFn(airFn)
		if (ffn == nil) {
			return []any{airFn, mir, ra}
		} else {
			return xaBeX64RaRematOnce(ffn, fastRaP, checkP, target, nogcFns, ipraM)
		}
	} else {
		r := xaBeX64RaRematOnce(nfn, fastRaP, checkP, target, nogcFns, ipraM)
		return xaBeX64R1wPostRaFix(
			nth(0, r),
			nth(1, r),
			nth(2, r),
			fastRaP,
			checkP,
			target,
			nogcFns,
			ipraM,
			fnLblMap,
			alWrap((rem - 1)),
		)
	}
}

// xa-be-x64-ra-remat-ipra without the AVX2 retry: product tags are legalized for GC-root rule R1 first
// (xa-air-l-r1w-fn), vector offsets fold into SIB displacements (xa-be-x64-vsib-fold-fn), RA runs, and post-RA
// unguarded-param R1 legalization fires only if an unguarded-param `i64` actually lost `vkind = 1` via raw spill.
func xaBeX64RaRematCore(airFn00 any, fastRaP any, checkP any, target any, nogcFns any, ipraM any, fnLblMap any) any {
	airFn0 := xaBeX64VsibFoldFn(xaAirLR1wFn(airFn00))
	airFn := func() any { if alTruthy(fastRaP) { return airFn0 }; return xaAirRaRematPresplit(airFn0, target) }()
	r0 := xaBeX64RaRematOnce(airFn, fastRaP, checkP, target, nogcFns, ipraM)
	return xaBeX64R1wPostRaFix(
		nth(0, r0),
		nth(1, r0),
		nth(2, r0),
		fastRaP,
		checkP,
		target,
		nogcFns,
		ipraM,
		fnLblMap,
		3,
	)
}

// Lower one ABI-checked AIR-L function with optional module-wide `sv-m`, target descriptor `td`, `nogc-fns`, and
// `nhr-ctx` (`(nhr-fns . nhr-target)`, `('local . nhr-target)` / `'local` for self-only check, or `nil`).
func xaBeX64CompileFnRaSvTdNhr(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target0 any, svM any, td any, nogcFns any, nhrCtx any) any {
	return xaBeX64CompileFnRaSvTdIpra(
		airLFn0,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target0,
		svM,
		td,
		nogcFns,
		nhrCtx,
		nil,
	)
}

// Attach internal proof metadata once per module compilation, never under a user function's string key.
func xaBeX64FpxLabelMap(labels any) any {
	m := func() any { if (labels == nil) { return map[any]any{} }; return labels }()
	if alHas(m, alSym("xa-fpx-preconditions")) {
		return m
	} else {
		return alPut(m, alSym("xa-fpx-preconditions"), xaBeX64FpxUserTable())
	}
}

// Legalize before RA. Only the private full-runtime XAO label map carries the trusted proof key.
func xaBeX64CompileFnRaSvTdIpra(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target0 any, svM any, td any, nogcFns any, nhrCtx any, ipraM any) any {
	rt := alAnd(fnLblMap, func() any { return alGet(fnLblMap, alSym("xa-fpx-runtime-preconditions")) })
	p := alOr(
		rt,
		func() any {
			return alAnd(fnLblMap, func() any { return alGet(fnLblMap, alSym("xa-fpx-preconditions")) })
		},
	)
	return xaBeX64CompileFnLegalized(
		xaBeX64LegalizeFpx(airLFn0, p, (!(rt == nil))),
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target0,
		svM,
		td,
		nogcFns,
		nhrCtx,
		ipraM,
	)
}

// True when x86-64 MIR op `op` reads or writes the thread context (`gs:` / pinned-`r15` TC slot, `rd/wrgsbase`).
// local
func xaBeX64R15bTcOpP(op int64) bool {
	return ((op == 70) || (op == 71) || (op == 150) || (op == 177) || (op == 178))
}

// True when MIR `ins` may sit in a borrowing function's entry prefix (`r15` still the caller's TC): a label, `align32`,
// the stack guard's own `r11` forms and jumps, or the multi-value marker reset; none of them writes `r15`.
// local
func xaBeX64R15bPfxInsP(ins any) any {
	op := alHead(ins)
	return ((op == 0) ||
		(op == 191) ||
		(op == 267) ||
		(op == 5) ||
		(op == 7) ||
		alEqual(ins, []any{150, 224, 0}) ||
		((op == 70) && (nth(1, ins) == 11)) ||
		((op == 22) && (nth(1, ins) == 4) && (nth(2, ins) == 11)) ||
		((op == 28) && (nth(1, ins) == 11) && (nth(2, ins) == 11)) ||
		((op == 11) && (nth(1, ins) == 11)))
}

// Jump target label of a `jcc`/`jmp` MIR instruction (ops 5 to 8), or nil for any other op.
// local
func xaBeX64R15bJmpLbl(ins any) any {
	op := alHead(ins)
	if ((op == 5) || (op == 6)) {
		return nth(2, ins)
	} else if ((op == 7) || (op == 8)) {
		return nth(1, ins)
	} else {
		return nil
	}
}

// True when `ir` saves `r15` (a raw `(3 5 off 15)` store or a `(18 15)` push), so the function borrows it.
// local
func xaBeX64R15bUsesR15P(ir any) any {
	if (ir == nil) {
		return nil
	} else if (alEqual(alHead(ir), []any{18, 15}) ||
		((alHead(alHead(ir)) == 3) && (nth(1, alHead(ir)) == 5) && alEqual(nth(3, alHead(ir)), 15))) {
		return true
	} else {
		return xaBeX64R15bUsesR15P(alTail(ir))
	}
}

// Set of the labels `ir` defines (`(0 lbl)`), added to map `m`.
// local
func xaBeX64R15bLbls(ir any, m any) any {
	if (ir == nil) {
		return m
	} else if (alHead(alHead(ir)) == 0) {
		return xaBeX64R15bLbls(alTail(ir), alPut(m, nth(1, alHead(ir)), true))
	} else {
		return xaBeX64R15bLbls(alTail(ir), m)
	}
}

// Safety net for an `r15` borrower: no call, `syscall` or indirect jump; TC ops only in the entry prefix (whose jumps
// reach `rt_sb_stack_err` or `defs`); later jumps only to `defs` labels no prefix TC op or guard jump follows.
// local
func xaBeX64R15bIrOkP(ir any, pfx any, defs any, bad any, pend any) any {
	if (ir == nil) {
		return true
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		l := xaBeX64R15bJmpLbl(ins)
		if ((op == 9) || (op == 59) || (op == 53) || (op == 60)) {
			return nil
		} else if (alTruthy(pfx) &&
			alTruthy(xaBeX64R15bPfxInsP(ins)) &&
			((l == nil) ||
				alEqual(l, "rt_sb_stack_err") ||
				(alHas(defs, l) && (!(alTruthy(member(l, bad)))) && (!(alTruthy(member(l, pend))))))) {
			if (op == 0) {
				return xaBeX64R15bIrOkP(alTail(ir), true, defs, bad, alCons(nth(1, ins), pend))
			} else if (alTruthy(xaBeX64R15bTcOpP(op)) || alEqual(l, "rt_sb_stack_err")) {
				return xaBeX64R15bIrOkP(alTail(ir), true, defs, append(pend, bad), nil)
			} else {
				return xaBeX64R15bIrOkP(alTail(ir), true, defs, bad, pend)
			}
		} else if alTruthy(xaBeX64R15bTcOpP(op)) {
			return nil
		} else if ((!(l == nil)) && ((!(alHas(defs, l))) || alTruthy(member(l, bad)))) {
			return nil
		} else {
			return xaBeX64R15bIrOkP(alTail(ir), nil, defs, bad, pend)
		}
	}
}

// True when `ir`, past its entry prefix, opens exactly the raw `rbp` frame the `-g` CFI walker describes (`push rbp;
// mov rbp, rsp; [push hdr]; sub rsp, k`) and saves `r15` in the run of distinct aligned stores that follows it.
// local
func xaBeX64R15bFrameOkP(ir any) any {
	if (ir == nil) {
		return nil
	} else if alTruthy(xaBeX64R15bPfxInsP(alHead(ir))) {
		return xaBeX64R15bFrameOkP(alTail(ir))
	} else if (alEqual(alHead(ir), []any{18, 5}) &&
		pairp(alTail(ir)) &&
		alEqual(alHead(alTail(ir)), []any{1, 5, 4})) {
		r := alTail(alTail(ir))
		hdr := (pairp(r) && (alHead(alHead(r)) == 20))
		r2 := func() any { if alTruthy(hdr) { return alTail(r) }; return r }()
		return alAnd(
			pairp(r2),
			func() any {
				return alAnd(
					(alHead(alHead(r2)) == 12),
					func() any {
						return alAnd(
							(nth(1, alHead(r2)) == 4),
							func() any {
								return alAnd(
									numberp(nth(2, alHead(r2))),
									func() any {
										return xaBeX64R15bSavesR15P(
											alTail(r2),
											alWrap((nth(2, alHead(r2)) + func() any { if alTruthy(hdr) { return 8 }; return 0 }())),
											func() any { if alTruthy(hdr) { return -16 }; return -8 }(),
											nil,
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

// True when the leading `(3 5 off reg)` stores of `ir` (callee-saved `reg`, distinct, 8-aligned `off` in
// `[-lim, top]`, `lim` the frame bytes below `rbp`) include `r15`; `seen` holds the registers and offsets so far.
// local
func xaBeX64R15bSavesR15P(ir any, lim any, top any, seen any) any {
	ins := func() any { if pairp(ir) { return alHead(ir) }; return nil }()
	return alAnd(
		pairp(ins),
		func() any {
			return alAnd(
				(alHead(ins) == 3),
				func() any {
					return alAnd(
						(nth(1, ins) == 5),
						func() any {
							return alAnd(
								numberp(nth(2, ins)),
								func() any {
									return alAnd(
										(nth(2, ins) <= top),
										func() any {
											return alAnd(
												(nth(2, ins) >= alWrap((0 - lim))),
												func() any {
													return alAnd(
														((nth(2, ins) & 7) == 0),
														func() any {
															return alAnd(
																xaDwcCsRegP(nth(3, ins)),
																func() any {
																	return alAnd(
																		(!(alTruthy(member(nth(3, ins), seen)))),
																		func() any {
																			return alAnd(
																				(!(alTruthy(member(nth(2, ins), seen)))),
																				func() any {
																					return alOr(
																						(nth(3, ins) == 15),
																						func() any {
																							return xaBeX64R15bSavesR15P(alTail(ir), lim, top, alCons(nth(3, ins), alCons(nth(2, ins), seen)))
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

// True when `ir` contains a `(150 224 0)` multi-value marker reset; a `no-tc` routine has none and may run before
// its thread has a TC, so it must never gain one.
// local
func xaBeX64R15bHasMvResetP(ir any) any {
	if (ir == nil) {
		return nil
	} else if alEqual(alHead(ir), []any{150, 224, 0}) {
		return true
	} else {
		return xaBeX64R15bHasMvResetP(alTail(ir))
	}
}

// True when `ir` starts with a string entry label `(0 "name")`, or an `align16`/`align32` (`51`/`191`) before one.
// local
func xaBeX64R15bEntryLeadP(ir any) any {
	op := alHead(alHead(ir))
	if (op == 0) {
		return stringp(nth(1, alHead(ir)))
	} else if ((op == 51) || (op == 191) || (op == 267)) {
		return alAnd(pairp(alTail(ir)), func() any { return xaBeX64R15bEntryLeadP(alTail(ir)) })
	} else {
		return nil
	}
}

// Moves every `(150 224 0)` reset of `ir` to one right after the leading entry labels: a call-free function never sets
// the marker, so clearing it on entry (while `r15` is still the TC) equals clearing it on every return.
// local
func xaBeX64R15bMoveMvReset(ir any, lead any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ir), []any{150, 224, 0}) {
		return xaBeX64R15bMoveMvReset(alTail(ir), lead, acc)
	} else if (alTruthy(lead) && alTruthy(xaBeX64R15bEntryLeadP(ir))) {
		return xaBeX64R15bMoveMvReset(alTail(ir), true, alCons(alHead(ir), acc))
	} else if alTruthy(lead) {
		return xaBeX64R15bMoveMvReset(ir, nil, alCons([]any{150, 224, 0}, acc))
	} else {
		return xaBeX64R15bMoveMvReset(alTail(ir), nil, alCons(alHead(ir), acc))
	}
}

// True when no instruction of `insts[i..n)` may reach a call, safepoint, heap allocation, barrier or the TC; the
// code-free `h.const`, `h.refine` and stack `l.alloca` pass (a lazily built quote is caught after emission).
// local
func xaBeX64R15bInstsOkP(insts any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		ins := xaAirVInstAt(insts, i)
		o := alStr(xaAirInstOp(ins))
		return alAnd(
			xaAirLR1wCallInsP(ins),
			func() any {
				return ((!(alEqual(o, "h.const"))) && (!(alEqual(o, "h.refine"))) && (!(alEqual(o, "l.alloca"))))
			},
		)
	}()) {
		return nil
	} else if alTruthy(func() any {
		o := alStr(xaAirInstOp(xaAirVInstAt(insts, i)))
		return alOr(stringEqAt(o, 0, "l.tc."), func() any { return alEqual(o, "l.sys") })
	}()) {
		return nil
	} else {
		return xaBeX64R15bInstsOkP(insts, alWrap((i + 1)), n)
	}
}

// True when every block of `blocks[b..nb)` is call- and TC-free and ends in `jump`, `br` or a single-value `ret`
// (no trap, tail call, jump-table `switch` or multi-value return).
// local
func xaBeX64R15bBlksOkP(blocks any, b int64, nb int64) bool {
	if (b >= nb) {
		return true
	} else {
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		return (alTruthy(xaBeX64R15bInstsOkP(insts, 0, xaAirVNinsts(insts))) &&
			(alEqual(op, "jump") ||
				alEqual(op, "br") ||
				(alEqual(op, "ret") && (xaListLen(xaAirTermArgs(tm)) <= 1))) &&
			alTruthy(xaBeX64R15bBlksOkP(blocks, alWrap((b + 1)), nb)))
	}
}

// True when root-register `target` pins `r15` for a Linux/Android `tc-r15` TC and AIR-L `fn` may borrow it: not a
// leaf C-ABI clone or sandbox, at most 6 params (no TC staging); `-g` changes nothing, keeping images byte-identical.
// local
func xaBeX64R15bCandP(fn any, target any, td any, cmod any, dataMap any) any {
	return alAnd(
		(!(td == nil)),
		func() any {
			return alAnd(
				xaTgtTcR15P(td),
				func() any {
					return alAnd(
						(!alTruthy(xaTgtWin64AbiP(td))),
						func() any {
							return alAnd(
								(!alTruthy(xaCmodSandboxP(cmod))),
								func() any {
									return alAnd(
										(xaBeLeafCtxOf(dataMap) == nil),
										func() any {
											return alAnd(
												alEqual(xaAirRaTgtName(target), "x86-64"),
												func() any {
													return alAnd(
														xaAirRaTgtIsPinnedP(target, "r15"),
														func() any {
															return alAnd(
																(!(alTruthy(xaAirRaTgtIsPinnedP(target, "rbx")))),
																func() any {
																	return alAnd(
																		(xaListLen(xaAirFnRets(fn)) <= 1),
																		func() any {
																			return alAnd(
																				(xaListLen(xaAirFnParams(fn)) <= 6),
																				func() any {
																					return func() any {
																						blocks := xaAirFnBlocks(fn)
																						return xaBeX64R15bBlksOkP(blocks, 0, xaAirVNblks(blocks))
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
}

// The `r15`-unpinned twin of a pinned-TC x86-64 RA target: the no-heap-regs one when `r12`/`r13` are free.
// local
func xaBeX64R15bTarget(target any) any {
	if alTruthy(xaAirRaTgtIsPinnedP(target, "r12")) {
		return xaAirRaTargetX64()
	} else {
		return xaAirRaTargetX64Nhr()
	}
}

// Shared post-legalization backend; runtime callers apply their trusted whole-module context first. A call-free
// `tc-r15` function may borrow `r15` (xa-be-x64-r15b-cand-p), recompiled with it pinned if its IR fails the check.
func xaBeX64CompileFnLegalized(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target0 any, svM any, td any, nogcFns any, nhrCtx any, ipraM any) any {
	return xaBeX64CompileFnLegalizedB(
		airLFn0,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target0,
		svM,
		td,
		nogcFns,
		nhrCtx,
		ipraM,
		(!alTruthy(fastRaP)),
	)
}

// xa-be-x64-compile-fn-legalized with `r15` borrowing allowed only when `r15b-ok`.
// local
func xaBeX64CompileFnLegalizedB(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target0 any, svM any, td any, nogcFns any, nhrCtx any, ipraM any, r15bOk any) any {
	if (alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn0), "x64-hw-leaf")) &&
		((td == nil) || (!alTruthy(xaTgtWindowsP(td))))) {
		return xaX64CompileMediaLeaf(xaAirFnName(airLFn0), cmod)
	} else if (alEqual(xaAirFnName(airLFn0), "rt_sha1_blocks_shani") &&
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn0), "hw-sha1")) &&
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn0), "noguard")) &&
		((td == nil) || (!alTruthy(xaTgtWindowsP(td))))) {
		bl := xaBeX64ReserveBlkLbls(2, cmod)
		return xaAirOk(
			[]any{
				xaBeX64Sha1HwIr(
					xaBeX64FnLbl("rt_sha1_blocks_shani", fnLblMap),
					alHead(bl),
					alWrap((alHead(bl) + 1)),
				),
				alTail(bl),
				[]any{
					0,
					0,
					0,
					alSym("fast"),
					func() any { if alTruthy(checkP) { return []any{nil, 0, true, 0} }; return nil }(),
				},
			},
		)
	} else {
		fn0Name := xaAirFnName(airLFn0)
		nhrTag := func() any { if pairp(nhrCtx) { return alHead(nhrCtx) }; return nhrCtx }()
		nhrTgt := func() any { if pairp(nhrCtx) { return alTail(nhrCtx) }; return nil }()
		isNhr := alAnd(
			(!alTruthy(fastRaP)),
			func() any {
				return alAnd(
					(!alTruthy(xaCmodSandboxP(cmod))),
					func() any {
						return alAnd(
							alEqual(xaAirRaTgtName(target0), "x86-64"),
							func() any {
								return func() any {
									if alEq(nhrTag, alSym("local")) {
										return xaBeX64FnLocalNhrP(airLFn0)
									} else if (nhrTag == nil) {
										return nil
									} else {
										return alHas(nhrTag, fn0Name)
									}
								}()
							},
						)
					},
				)
			},
		)
		target1 := func() any { if alTruthy(isNhr) { return func() any { if (nhrTgt == nil) { return xaAirRaTargetX64ForNhr(target0) }; return nhrTgt }() }; return target0 }()
		r15bP := alAnd(r15bOk, func() any { return xaBeX64R15bCandP(airLFn0, target1, td, cmod, dataMap) })
		target := func() any { if alTruthy(r15bP) { return xaBeX64R15bTarget(target1) }; return target1 }()
		effNogc := func() any {
			if (!alTruthy(isNhr)) {
				return nogcFns
			} else if (nogcFns == nil) {
				if alTruthy(xaCmodMapP(nhrTag)) {
					return nhrTag
				} else {
					return alPut(map[any]any{}, fn0Name, true)
				}
			} else if alTruthy(xaCmodMapP(nhrTag)) {
				return xaObjX64StrSet(mapKeys(nhrTag), nogcFns)
			} else if alHas(nogcFns, fn0Name) {
				return nogcFns
			} else {
				return alPut(nogcFns, fn0Name, true)
			}
		}()
		rm := xaBeX64RaRematIpra(airLFn0, fastRaP, checkP, target, effNogc, ipraM, fnLblMap)
		airLFn := nth(0, rm)
		mirRes := nth(1, rm)
		mfn := nth(0, mirRes)
		vmap := nth(1, mirRes)
		vrepM := nth(2, mirRes)
		bmap := nth(3, mirRes)
		cloSelfVids := nth(4, mirRes)
		raRes := nth(2, rm)
		raChk := func() any { if alTruthy(checkP) { return xaAirRaCheckResult(mfn, target, raRes) }; return []any{true, nil} }()
		if (nth(0, raChk) == nil) {
			return xaAirErr(alCat("Post-RA check failed in ", alCat(xaAirFnName(airLFn), alCat(": ", xaBeX64JoinErrs(nth(1, raChk))))))
		} else {
			fname := xaAirFnName(airLFn)
			fnLbl := xaBeX64FnLbl(fname, fnLblMap)
			fattrs := xaAirFnAttrs(airLFn)
			noguardP := xaAirVHasAttrP(fattrs, "noguard")
			entryAliases := xaBeX64FnEntryAliases(fattrs, nil)
			blks := xaAirFnBlocks(airLFn)
			nblks := xaAirVNblks(blks)
			blRes := xaBeX64ReserveBlkLbls(nblks, cmod)
			blkLblMap := alHead(blRes)
			cmod1 := alTail(blRes)
			locMap := xaAirRaResLocMap(raRes)
			useCntM := xaBeX64CountFnUses(blks, nblks, vmap, alLen(xaAirRaMfnVregs(mfn)))
			bjoinM := xaBeX64MapOrNil(xaBeX64BuildBoolJoins(blks, 0, nblks, useCntM, map[any]any{}))
			emitOrd0 := xaBeX64PartitionColdOrderEx(xaAirRaResOrder(raRes), blks, bjoinM, nil, nil)
			emitOrd := xaBeX64R3LatchFallthrough(emitOrd0, blks, airLFn)
			leafPlan := xaBeLeafCAbiPlan(dataMap)
			xcands := func() any { if ((!(td == nil)) && alTruthy(xaTgtWin64AbiP(td)) && (!(xaBeLeafCtxOf(dataMap) == nil))) { return []any{5, 4, 3, 2, 1, 0} }; return nil }()
			fmode0 := func() any { if (!(leafPlan == nil)) { return alSym("force-frame") }; return alSym("try-frameless") }()
			fr0 := xaBeX64FrWithXmmCands(
				xaBeX64FrWithScratch(xaBeX64BuildFrameOpts(airLFn, mfn, raRes, vrepM, fmode0), target),
				xcands,
			)
			res0 := xaBeX64EmitFnBodySvTd(
				airLFn,
				raRes,
				locMap,
				vmap,
				fr0,
				fnLblMap,
				dataMap,
				fnLbl,
				entryAliases,
				noguardP,
				blkLblMap,
				bmap,
				useCntM,
				bjoinM,
				emitOrd,
				target,
				cloSelfVids,
				cmod1,
				svM,
				td,
			)
			needRetry := alAnd(xaBeX64FrFramelessP(fr0), func() any { return xaBeX64IrUsesNegRbpP(alHead(res0)) })
			fr := func() any {
				if alTruthy(needRetry) {
					return xaBeX64FrWithXmmCands(
						xaBeX64FrWithScratch(
							xaBeX64BuildFrameOpts(airLFn, mfn, raRes, vrepM, alSym("force-frame")),
							target,
						),
						xcands,
					)
				} else {
					return fr0
				}
			}()
			res1 := func() any {
				if alTruthy(needRetry) {
					return xaBeX64EmitFnBodySvTd(
						airLFn,
						raRes,
						locMap,
						vmap,
						fr,
						fnLblMap,
						dataMap,
						fnLbl,
						entryAliases,
						noguardP,
						blkLblMap,
						bmap,
						useCntM,
						bjoinM,
						emitOrd,
						target,
						cloSelfVids,
						cmod1,
						svM,
						td,
					)
				} else {
					return res0
				}
			}()
			irList := func() any { if (alTruthy(r15bP) && alTruthy(xaBeX64R15bHasMvResetP(alHead(res1)))) { return xaBeX64R15bMoveMvReset(alHead(res1), true, nil) }; return alHead(res1) }()
			newCmod := alTail(res1)
			nVregs := alLen(xaAirRaMfnVregs(mfn))
			nGcSlots := xaBeX64FrNTot(fr)
			totBytes := xaBeX64FrTotBytes(fr)
			pushi0 := xaBeX64IrFirstPushi(irList)
			nGcMin := func() any { if (numberp(pushi0) && (pushi0 < nGcSlots) && alTruthy(xaCmodO2P(cmod1))) { return xaListLen(xaBeX64FrSavedRoots(fr)) }; return nGcSlots }()
			minGuard := func() any { if alTruthy(xaBeX64FrFramelessP(fr)) { return 0 }; return alWrap((totBytes + 16)) }()
			chk := func() any { if alTruthy(checkP) { return xaBeX64CheckIrFull(irList, xaBeX64FrCountedP(fr), nGcMin, noguardP, minGuard) }; return alCons(true, nil) }()
			if (alTruthy(r15bP) &&
				((!(alTruthy(xaBeX64R15bIrOkP(irList, true, xaBeX64R15bLbls(irList, map[any]any{}), nil, nil)))) ||
					(alTruthy(xaBeX64R15bUsesR15P(irList)) && (!alTruthy(xaBeX64R15bFrameOkP(irList)))) ||
					(!(alEq(xaCmodXcmquos(newCmod), xaCmodXcmquos(cmod)))))) {
				return xaBeX64CompileFnLegalizedB(
					airLFn0,
					fnLblMap,
					dataMap,
					cmod,
					fastRaP,
					checkP,
					target0,
					svM,
					td,
					nogcFns,
					nhrCtx,
					ipraM,
					nil,
				)
			} else if (alHead(chk) == nil) {
				return xaAirErr(alCat("Post-emission IR check failed in ", alCat(fname, alCat(": ", xaBeX64JoinErrs(alTail(chk))))))
			} else {
				return xaAirOk(
					[]any{
						irList,
						newCmod,
						[]any{
							nVregs,
							nGcSlots,
							totBytes,
							xaAirRaResMode(raRes),
							func() any { if alTruthy(checkP) { return []any{xaBeX64FrCountedP(fr), nGcMin, noguardP, minGuard} }; return nil }(),
							func() any { if (!(leafPlan == nil)) { return xaBeX64LeafParamHomes(airLFn, leafPlan, locMap, vmap, fr) }; return nil }(),
						},
					},
				)
			}
		}
	}
}

// Re-run the post-emission check on a checked function's peepholed IR, the instructions the assembler encodes, with
// the frame facts its compile meta carries; nil when it passes, else the diagnostic (also when the facts are absent).
func xaBeX64FinalIrErr(fname any, ir any, meta any) any {
	ca := xaNthSafe(4, meta)
	chk := func() any { if pairp(ca) { return xaBeX64CheckIrFull(ir, nth(0, ca), nth(1, ca), nth(2, ca), nth(3, ca)) }; return alCons(nil, []any{"no post-emission frame facts"}) }()
	if alTruthy(alHead(chk)) {
		return nil
	} else {
		return alCat("Post-peephole IR check failed in ", alCat(fname, alCat(": ", xaBeX64JoinErrs(alTail(chk)))))
	}
}

// Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m` and target descriptor `td`.
func xaBeX64CompileFnRaSvTd(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, td any, nogcFns any) any {
	return xaBeX64CompileFnRaSvTdNhr(
		airLFn0,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		svM,
		td,
		nogcFns,
		alSym("local"),
	)
}

// Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m`.
func xaBeX64CompileFnRaSv(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any) any {
	return xaBeX64CompileFnRaSvTd(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nil, nil)
}

// Lower one ABI-checked AIR-L function: MIR build, full or fast RA, optional post-RA check, optimistic frameless
// emission with automatic framed retry on negative-rbp access, and IR check.
func xaBeX64CompileFnRa(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any) any {
	return xaBeX64CompileFnRaSv(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, nil)
}

// Compile one AIR-L function to x86-64 IR using the default x86-64 RA target descriptor and caller-chosen check flags.
func xaBeX64CompileFnOpts(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any) any {
	return xaBeX64CompileFnWithTgt(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, xaAirRaTargetX64())
}

// Compile one AIR-L function to x86-64 IR with post-RA and post-emission checks enabled.
func xaBeX64CompileFn(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any) any {
	return xaBeX64CompileFnOpts(airLFn, fnLblMap, dataMap, cmod, fastRaP, true)
}

// Build a lookup map from AIR module `(data name kind payload)` entries for constant lowering.
func xaBeX64BuildDataMapLoop(entries any, dm any) any {
	if (entries == nil) {
		return dm
	} else {
		d := alHead(entries)
		return xaBeX64BuildDataMapLoop(
			alTail(entries),
			alPut(dm, alStr(nth(0, d)), []any{alStr(nth(1, d)), nth(2, d)}),
		)
	}
}

// `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
// and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
func xaBeX64DataQuote(kind any, lbl any, payload any, cm any) any {
	if (alEqual(kind, "vec") ||
		(alEqual(kind, "f64") && f64p(payload) && (xaBeX64FloatSpecialBits(alStr(payload)) == nil))) {
		hit := xaCmodQuoteLblGet(lbl, payload, cm)
		if (hit == nil) {
			return xaCmodAddQuoteLbl(lbl, payload, xaBeX64NormQval(payload), cm)
		} else {
			return alCons(hit, cm)
		}
	} else {
		return xaCmodAddQuote(xaBeX64NormQval(payload), cm)
	}
}

// Compile each function with the same module facts, while threading updated intern tables and, for raw-ABI leaves,
// the interprocedural clobber facts (`ipra`, see xa-be-x64-ipra-init) that later call sites in the module reuse. The
// caller peepholes the returned IR, so checked builds also check that peepholed form (xa-be-x64-final-ir-err).
// Optional `keep-call-trap-p` (default `nil`) enforces direct call-trap preservation for `"rt_prim_oob"`.
// local
func xaBeX64CompileModLoopFactsEx(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nogcFns any, nhrCtx any, ipra any, keepCallTrapP any, acc any) any {
	if (funcs == nil) {
		return xaAirOk([]any{reverse(acc), cmod})
	} else {
		res := xaBeX64CompileFnWithFactsIpra(
			alHead(funcs),
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			target,
			svM,
			nogcFns,
			nhrCtx,
			func() any { if (ipra == nil) { return nil }; return alVecRef(ipra, 1) }(),
		)
		if alTruthy(xaAirErrP(res)) {
			return res
		} else {
			payload := alTail(res)
			fnIr := xaBeX64PeepKeepCallTrap(nth(0, payload), keepCallTrapP)
			cmod1 := nth(1, payload)
			e := func() any {
				if alTruthy(checkP) {
					return xaBeX64FinalIrErr(
						xaAirFnName(alHead(funcs)),
						xaBeX64PeepKeepCallTrap(xaPeepholeForMod(fnIr, cmod1), keepCallTrapP),
						nth(2, payload),
					)
				} else {
					return nil
				}
			}()
			if alTruthy(e) {
				return xaAirErr(e)
			} else {
				return xaBeX64CompileModLoopFactsEx(
					alTail(funcs),
					fnLblMap,
					dataMap,
					cmod1,
					fastRaP,
					checkP,
					target,
					svM,
					nogcFns,
					nhrCtx,
					xaBeX64IpraRecord(ipra, alHead(funcs), fnIr),
					keepCallTrapP,
					alCons(xaBeX64IpraAlign(ipra, alHead(funcs), fnIr), acc),
				)
			}
		}
	}
}

// Default module-compilation loop with `keep-call-trap-p = nil` for hosted builds and preassembled templates.
// local
func xaBeX64CompileModLoopFacts(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nogcFns any, nhrCtx any, ipra any, acc any) any {
	return xaBeX64CompileModLoopFactsEx(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		svM,
		nogcFns,
		nhrCtx,
		ipra,
		nil,
		acc,
	)
}

// Starts each raw module leaf that other module functions call on a 32-byte boundary (`align32`, op 191): small hot
// leaves at a 48 mod 64 start measurably starve the front end; entry points called only from outside stay packed.
func xaBeX64IpraAlign(ipra any, fn any, ir any) any {
	if ((ipra == nil) || (!(alHas(alVecRef(ipra, 3), xaAirFnName(fn))))) {
		return ir
	} else {
		return alCons([]any{191}, ir)
	}
}

// Compute the GC and no-heap-regs facts once for all functions supplied to the module backend.
func xaBeX64CompileModLoopTgtSv(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, acc any) any {
	nhrCtx := xaBeX64MkNhrCtx(funcs, target)
	return xaBeX64CompileModLoopFacts(
		funcs,
		xaBeX64FpxLabelMap(fnLblMap),
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		svM,
		xaBeX64ComputeNogcFns(funcs),
		nhrCtx,
		func() any { if alTruthy(fastRaP) { return nil }; return xaBeX64IpraInit(funcs, nhrCtx) }(),
		acc,
	)
}

// Compile every function in an AIR-L module sequentially while threading updated cmod intern tables.
func xaBeX64CompileModLoopOpts(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, acc any) any {
	return xaBeX64CompileModLoopTgtSv(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		xaAirRaTargetX64(),
		xaBeX64ComputeSvLbls(funcs, fnLblMap),
		acc,
	)
}

// Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege, check, and `keep-call-trap-p` flags.
func xaBeX64CompileModFullOptsEx(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any, verifyP any, checkP any, keepCallTrapP any) any {
	vres := func() any { if alTruthy(verifyP) { return xaAirVerifyModOpts(airLMod, allowPrivP) }; return []any{true, nil} }()
	if (nth(0, vres) == nil) {
		return xaAirErr(alCat("AIR module verification failed: ", xaBeX64JoinErrs(nth(1, vres))))
	} else {
		dm := xaBeX64BuildDataMapLoop(xaAirModData(airLMod), map[any]any{})
		funcs := xaAirModFuncs(airLMod)
		target := xaAirRaTargetX64()
		svM := xaBeX64ComputeSvLbls(funcs, fnLblMap)
		nhrCtx := xaBeX64MkNhrCtx(funcs, target)
		return xaBeX64CompileModLoopFactsEx(
			funcs,
			xaBeX64FpxLabelMap(fnLblMap),
			dm,
			cmod,
			fastRaP,
			checkP,
			target,
			svM,
			xaBeX64ComputeNogcFns(funcs),
			nhrCtx,
			func() any { if alTruthy(fastRaP) { return nil }; return xaBeX64IpraInit(funcs, nhrCtx) }(),
			keepCallTrapP,
			nil,
		)
	}
}

// Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege and check flags.
func xaBeX64CompileModFullOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any, verifyP any, checkP any) any {
	return xaBeX64CompileModFullOptsEx(airLMod, fnLblMap, cmod, fastRaP, allowPrivP, verifyP, checkP, nil)
}

// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
func xaBeX64CompileModOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any) any {
	return xaBeX64CompileModFullOpts(airLMod, fnLblMap, cmod, fastRaP, allowPrivP, true, true)
}

// Look up an external host symbol address, failing closed on names missing from `rt_jit_symtab`.
func xaBeX64JitLookupExt(sym any, extTbl any) any {
	hit := alGet(extTbl, sym)
	if (hit == nil) {
		panic(alCat("Unknown x86-64 JIT symbol: ", alStr(sym)))
	} else {
		return hit
	}
}

// True iff a rel32/RIP-relative reference from anywhere inside the 32 MiB (+64 KiB) JIT buffer at `jitvbase`
// reaches `addr` without signed 32-bit displacement overflow.
func xaBeX64JitRel32SafeP(addr any, jitvbase any) any {
	return (((addr - (jitvbase + 33619968)) >= -2147483648) && ((addr - jitvbase) <= 2147483647))
}

// Record every string label defined in a normalized IR/data list (numeric labels stay function-local).
func xaBeX64JitCollectLbls(insts any, tbl any) any {
	if (insts == nil) {
		return tbl
	} else {
		ins := alHead(insts)
		if (pairp(ins) && (alHead(ins) == 0) && stringp(nth(1, ins))) {
			return xaBeX64JitCollectLbls(alTail(insts), alPut(tbl, nth(1, ins), true))
		} else {
			return xaBeX64JitCollectLbls(alTail(insts), tbl)
		}
	}
}

// Record the string labels of every normalized function IR in `irs`.
func xaBeX64JitCollectIrsLbls(irs any, tbl any) any {
	if (irs == nil) {
		return tbl
	} else {
		return xaBeX64JitCollectIrsLbls(alTail(irs), xaBeX64JitCollectLbls(alHead(irs), tbl))
	}
}

// Add to `need` every string label that a label-referencing opcode in the normalized list `insts` names and the unit
// does not define: `jmp`/`jmps`/`call`/`mov-ripr`/`quad-label` keep it in slot 1, `jcc`/`jccs`/`lea-rip`/`mov-rrip`
// in slot 2 (exactly the forms `xa-be-x64-jit-rw-ins` and `xa-be-x64-jit-rewrite-data` resolve against the host).
func xaBeX64JitNeedLbls(insts any, localLbls any, need any) any {
	if (insts == nil) {
		return need
	} else {
		ins := alHead(insts)
		lbl := func() any {
			__xar_case_k := alHead(ins)
			switch __xar_case_k {
			case 7, 8, 9, 17, 47:
				return nth(1, ins)
			case 5, 6, 15, 16, 180:
				return nth(2, ins)
			default:
				return nil
			}
		}()
		return xaBeX64JitNeedLbls(
			alTail(insts),
			localLbls,
			func() any { if (stringp(lbl) && (!(alHas(localLbls, lbl))) && (!(alHas(need, lbl)))) { return alPut(need, lbl, true) }; return need }(),
		)
	}
}

// Collect the external labels referenced by every normalized function IR in `irs`.
func xaBeX64JitNeedIrs(irs any, localLbls any, need any) any {
	if (irs == nil) {
		return need
	} else {
		return xaBeX64JitNeedIrs(alTail(irs), localLbls, xaBeX64JitNeedLbls(alHead(irs), localLbls, need))
	}
}

// Bind the host symbols a unit references to their `rt_jit_symtab` addresses in one pass over the alist. Only names in
// `need` are inserted (a later duplicate wins, as in a full-table build), so a unit pays one hash probe per host
// symbol instead of two full 1,100+ entry map builds; the result is both the external table and the assembler seed.
func xaBeX64JitExtNeed(symalist any, need any, tbl any) any {
	if (symalist == nil) {
		return tbl
	} else {
		ent := alHead(symalist)
		return xaBeX64JitExtNeed(
			alTail(symalist),
			need,
			func() any { if alHas(need, alHead(ent)) { return alPut(tbl, alHead(ent), alTail(ent)) }; return tbl }(),
		)
	}
}

// Normalize every function IR in `irs` to numeric opcodes, preserving order.
func xaBeX64JitNormIrs(irs any, acc any) any {
	if (irs == nil) {
		return reverse(acc)
	} else {
		return xaBeX64JitNormIrs(alTail(irs), alCons(xaNormInsts(alHead(irs)), acc))
	}
}

// External target of a label operand: a string label not defined by the unit itself, else nil.
func xaBeX64JitExtTarget(lbl any, localLbls any) any {
	if (stringp(lbl) && (!(alHas(localLbls, lbl)))) {
		return lbl
	} else {
		return nil
	}
}

// Clear the hot and cold code accumulators of an xa-cmod. Plain functions stand in for `xa-cmod-upd` here: that
// macro is defined in a later module, which the single-pass Stage-0 VM cannot expand inside this file.
func xaBeX64CmodResetCode(mod any) any {
	return alCons(nil, alCons(nil, alTail(alTail(mod))))
}

// Clear only the hot code accumulator of an xa-cmod, keeping its cold code, id counter, and metadata.
func xaBeX64CmodResetHot(mod any) any {
	return alCons(nil, alTail(mod))
}

// Set the pure flag (metadata slot 20) and `xcmo2` (slot 21) of an xa-cmod, as for sandboxed JIT modules.
func xaBeX64CmodSetPureO2(mod any, o2val any) any {
	return xaCmodWithV(mod, alPut(alPut(alTail(alTail(alTail(mod))), 20, true), 21, o2val))
}

// First veneer id at or after `id` whose `.Ljit_ven_<id>` label collides with no unit-local or external label.
func xaBeX64JitFreeVenId(id any, localLbls any, extTbl any) any {
	vlbl := alCat(".Ljit_ven_", alStr(id))
	if (alHas(localLbls, vlbl) || alHas(extTbl, vlbl)) {
		return xaBeX64JitFreeVenId(alWrap((id + 1)), localLbls, extTbl)
	} else {
		return id
	}
}

// Return (label next-id ven-map ven-rev) for the deduplicated register-free far veneer
// `jmp qword ptr [rip + 2]; ud2; .quad addr` (`FF 25 02 00 00 00 0F 0B` = 796855659068007935 LE + 8-byte addr).
// Preserves every GPR (including r11 live into rt_tail_guard / rt_tail_guard_chk), flags, and stack.
func xaBeX64JitAddVeneer(sym any, jc any, nextId any, venMap any, venRev any) any {
	hit := alGet(venMap, sym)
	if (!(hit == nil)) {
		return []any{hit, nextId, venMap, venRev}
	} else {
		addr := xaBeX64JitLookupExt(sym, nth(1, jc))
		vid := xaBeX64JitFreeVenId(nextId, nth(0, jc), nth(1, jc))
		vlbl := alCat(".Ljit_ven_", alStr(vid))
		venRev2 := alCons([]any{46, addr}, alCons([]any{46, 796855659068007935}, alCons([]any{0, vlbl}, venRev)))
		return []any{vlbl, alWrap((vid + 1)), alPut(venMap, sym, vlbl), venRev2}
	}
}

// Rewrite one branch (`op`/`cc` prefix + external `ext`) as a rel32 form when near, else through a far veneer;
// short rel8 forms are widened since external targets are never within rel8 range.
func xaBeX64JitRwBranch(wop any, cc any, ext any, jc any, nextId any, venMap any, venRev any, acc any) any {
	addr := xaBeX64JitLookupExt(ext, nth(1, jc))
	if alTruthy(xaBeX64JitRel32SafeP(addr, nth(2, jc))) {
		return []any{
			alCons(func() any { if (cc == nil) { return []any{wop, ext} }; return []any{wop, cc, ext} }(), acc),
			nextId,
			venMap,
			venRev,
		}
	} else {
		vr := xaBeX64JitAddVeneer(ext, jc, nextId, venMap, venRev)
		vlbl := nth(0, vr)
		return []any{
			alCons(func() any { if (cc == nil) { return []any{wop, vlbl} }; return []any{wop, cc, vlbl} }(), acc),
			nth(1, vr),
			nth(2, vr),
			nth(3, vr),
		}
	}
}

// Rewrite one normalized instruction against the JIT link context `jc` = (local-lbls ext-tbl jitvbase), returning
// (acc next-id ven-map ven-rev): far `lea-rip`/`mov-rrip` become `movabs` (+ load), far `mov-ripr` stores go
// through r11, and external `quad-label` words become absolute quads.
func xaBeX64JitRwIns(ins any, jc any, nextId any, venMap any, venRev any, acc any) any {
	op := alHead(ins)
	localLbls := nth(0, jc)
	extTbl := nth(1, jc)
	jitvbase := nth(2, jc)
	if ((op == 7) || (op == 8) || (op == 9)) {
		ext := xaBeX64JitExtTarget(nth(1, ins), localLbls)
		if (ext == nil) {
			return []any{alCons(ins, acc), nextId, venMap, venRev}
		} else {
			return xaBeX64JitRwBranch(
				func() any { if (op == 9) { return 9 }; return 7 }(),
				nil,
				ext,
				jc,
				nextId,
				venMap,
				venRev,
				acc,
			)
		}
	} else if ((op == 5) || (op == 6)) {
		ext := xaBeX64JitExtTarget(nth(2, ins), localLbls)
		if (ext == nil) {
			return []any{alCons(ins, acc), nextId, venMap, venRev}
		} else {
			return xaBeX64JitRwBranch(5, nth(1, ins), ext, jc, nextId, venMap, venRev, acc)
		}
	} else if ((op == 15) || (op == 16)) {
		ext := xaBeX64JitExtTarget(nth(2, ins), localLbls)
		if (ext == nil) {
			return []any{alCons(ins, acc), nextId, venMap, venRev}
		} else {
			addr := xaBeX64JitLookupExt(ext, extTbl)
			reg := nth(1, ins)
			if alTruthy(xaBeX64JitRel32SafeP(addr, jitvbase)) {
				return []any{alCons(ins, acc), nextId, venMap, venRev}
			} else if (op == 15) {
				return []any{alCons([]any{4, reg, addr}, acc), nextId, venMap, venRev}
			} else {
				return []any{alCons([]any{2, reg, reg, 0}, alCons([]any{4, reg, addr}, acc)), nextId, venMap, venRev}
			}
		}
	} else if (op == 17) {
		ext := xaBeX64JitExtTarget(nth(1, ins), localLbls)
		if (ext == nil) {
			return []any{alCons(ins, acc), nextId, venMap, venRev}
		} else {
			addr := xaBeX64JitLookupExt(ext, extTbl)
			reg := nth(2, ins)
			if alTruthy(xaBeX64JitRel32SafeP(addr, jitvbase)) {
				return []any{alCons(ins, acc), nextId, venMap, venRev}
			} else if (reg == 11) {
				panic("x86-64 JIT far mov-ripr from r11 unsupported")
			} else {
				return []any{alCons([]any{3, 11, 0, reg}, alCons([]any{4, 11, addr}, acc)), nextId, venMap, venRev}
			}
		}
	} else if (op == 180) {
		ext := xaBeX64JitExtTarget(nth(2, ins), localLbls)
		if (ext == nil) {
			return []any{alCons(ins, acc), nextId, venMap, venRev}
		} else {
			addr := xaBeX64JitLookupExt(ext, extTbl)
			reg := nth(1, ins)
			if alTruthy(xaBeX64JitRel32SafeP(addr, jitvbase)) {
				return []any{alCons(ins, acc), nextId, venMap, venRev}
			} else {
				return []any{alCons([]any{81, reg, 11, 0}, alCons([]any{4, 11, addr}, acc)), nextId, venMap, venRev}
			}
		}
	} else if (op == 47) {
		ext := xaBeX64JitExtTarget(nth(1, ins), localLbls)
		if (ext == nil) {
			return []any{alCons(ins, acc), nextId, venMap, venRev}
		} else {
			return []any{alCons([]any{46, xaBeX64JitLookupExt(ext, extTbl)}, acc), nextId, venMap, venRev}
		}
	} else {
		return []any{alCons(ins, acc), nextId, venMap, venRev}
	}
}

// Rewrite normalized function IR, threading veneer state only for opcodes with possible external references.
func xaBeX64JitRwLoop(insts any, jc any, nextId any, venMap any, venRev any, acc any) any {
	if (insts == nil) {
		return []any{reverse(acc), nextId, venMap, venRev}
	} else {
		ins := alHead(insts)
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case 5, 6, 7, 8, 9, 15, 16, 17, 47, 180:
			r := xaBeX64JitRwIns(ins, jc, nextId, venMap, venRev, acc)
			return xaBeX64JitRwLoop(alTail(insts), jc, nth(1, r), nth(2, r), nth(3, r), nth(0, r))
		default:
			return xaBeX64JitRwLoop(alTail(insts), jc, nextId, venMap, venRev, alCons(ins, acc))
		}
	}
}

// Resolve external `quad-label` words in JIT data to absolute host addresses (all data references are absolute).
func xaBeX64JitRewriteData(dforms any, localLbls any, extTbl any, acc any) any {
	if (dforms == nil) {
		return reverse(acc)
	} else {
		ins := alHead(dforms)
		ext := func() any { if (alHead(ins) == 47) { return xaBeX64JitExtTarget(nth(1, ins), localLbls) }; return nil }()
		return xaBeX64JitRewriteData(
			alTail(dforms),
			localLbls,
			extTbl,
			alCons(func() any { if (ext == nil) { return ins }; return []any{46, xaBeX64JitLookupExt(ext, extTbl)} }(), acc),
		)
	}
}

// Rewrite and stream each function IR into `sst` (per-function numeric label scopes), threading veneer state;
// returns (sst next-id ven-map ven-rev).
func xaBeX64JitStreamIrs(irs any, jc any, nextId any, venMap any, venRev any, sst any) any {
	if (irs == nil) {
		return []any{sst, nextId, venMap, venRev}
	} else {
		rw := xaBeX64JitRwLoop(alHead(irs), jc, nextId, venMap, venRev, nil)
		return xaBeX64JitStreamIrs(
			alTail(irs),
			jc,
			nth(1, rw),
			nth(2, rw),
			nth(3, rw),
			xaStreamAddFnIr(nth(0, rw), nth(2, jc), sst),
		)
	}
}

// Link user, init, and top-level IR plus data into a W^X JIT package at `jitvbase`: user functions precede
// `xa_init_program` (the backtrace symbolization bound), top-level code and far veneers follow it. The host-symbol
// table holds only the externals the unit references (per call, so nothing is shared or stale across threads or
// units); it doubles as the assembler seed since no referenced external is a unit-local label.
func xaBeX64EmitJit(uIrs any, initIr any, topIrs any, udata any, symalist any, jitvbase any) any {
	uN := xaBeX64JitNormIrs(uIrs, nil)
	initN := xaNormInsts(initIr)
	topN := xaBeX64JitNormIrs(topIrs, nil)
	udataN := xaNormInsts(udata)
	localLbls := func() any {
		__th_1 := map[any]any{}
		__th_2 := xaBeX64JitCollectIrsLbls(uN, __th_1)
		__th_3 := xaBeX64JitCollectLbls(initN, __th_2)
		__th_4 := xaBeX64JitCollectIrsLbls(topN, __th_3)
		return xaBeX64JitCollectLbls(udataN, __th_4)
	}()
	need := func() any {
		__th_1 := map[any]any{}
		__th_2 := xaBeX64JitNeedIrs(uN, localLbls, __th_1)
		__th_3 := xaBeX64JitNeedLbls(initN, localLbls, __th_2)
		__th_4 := xaBeX64JitNeedIrs(topN, localLbls, __th_3)
		return xaBeX64JitNeedLbls(udataN, localLbls, __th_4)
	}()
	extTbl := func() any { if (alLen(need) == 0) { return map[any]any{} }; return xaBeX64JitExtNeed(symalist, need, map[any]any{}) }()
	jc := []any{localLbls, extTbl, jitvbase}
	sst0 := xaStreamNew(0, extTbl)
	r1 := xaBeX64JitStreamIrs(uN, jc, 0, map[any]any{}, nil, sst0)
	r2 := xaBeX64JitStreamIrs([]any{initN}, jc, nth(1, r1), nth(2, r1), nth(3, r1), nth(0, r1))
	r3 := xaBeX64JitStreamIrs(topN, jc, nth(1, r2), nth(2, r2), nth(3, r2), nth(0, r2))
	venRev := nth(3, r3)
	sst4 := func() any { if (venRev == nil) { return nth(0, r3) }; return xaStreamAddIr(reverse(venRev), jitvbase, nth(0, r3)) }()
	return xaStreamFinishJit(sst4, xaBeX64JitRewriteData(udataN, localLbls, extTbl, nil), jitvbase)
}

// Synthesize the JIT unit's `xa_init_program`: frame-sized gs:[504] stack check, sandbox fuel tick, counted frame,
// symbol/bigint/quote init, the rt_w2s_jit_init_freeze hook (non-sandbox units: a multicore CLI unit's constants go
// to the perm heap before any top-level form runs), then a call to the post-init top-level function (no standalone
// const freeze or sandbox-worker skip: those belong to the host binary); returns (cmod . peepholed-ir).
func xaBeX64JitInitProgramIr(cmod any, topFn any, fnLblMap any) any {
	initregs := []any{3, 14, 15}
	ctx0 := makeXaFnctx("", "", nil, nil, 0, 0, nil, nil, nil, nil, nil, initregs, 0, nil)
	qmod0 := xaBeX64CmodResetCode(cmod)
	rq := xaInitQuotesLoop(reverse(xaCmodXcmquos(qmod0)), ctx0, qmod0)
	qmod1 := alTail(rq)
	quocode := reverse(xaCmodXcmcode(qmod1))
	smod2 := xaBeX64CmodResetHot(qmod1)
	objpfx := xaCmodXcmobjpfx(smod2)
	nslots0 := alWrap((3 + xaFnctxXfcmaxslot(alHead(rq))))
	nslots := func() any { if ((nslots0 & 1) == 0) { return alWrap((nslots0 + 1)) }; return nslots0 }()
	sbP := xaCmodSandboxP(smod2)
	_sbFchk := func() any { if (alTruthy(sbP) && (nslots > 4096)) { return func() any { panic("Sandbox frame size limit exceeded") }() }; return true }()
	sgSt := xaBeX64EmitStackGuard(
		alWrap((8 * alWrap((nslots + 4)))),
		[]any{[]any{[]any{0, "xa_init_program"}}, nil, smod2},
	)
	b0 := nth(0, sgSt)
	smod3 := nth(2, sgSt)
	b1 := func() any { if alTruthy(sbP) { return xaAsm(b0, movRgs(11, 328), subRi(11, 1), movGsr(328, 11), jcc("l", "rt_sandbox_fuel_err")) }; return b0 }()
	b2 := xaRtProWith(nslots, 0, b1)
	b3 := xaInitSymsBuf(reverse(xaCmodXcmsymord(smod3)), objpfx, b2)
	b4 := xaInitBigsBuf(reverse(xaCmodXcmbigord(smod3)), objpfx, b3)
	b5 := xaRevPrepend(quocode, b4)
	b5f := func() any { if alTruthy(sbP) { return b5 }; return xaAsm(b5, call("rt_w2s_jit_init_freeze")) }()
	b6 := func() any { if (xaCmodXcmtops(smod3) == nil) { return b5f }; return xaAsm(b5f, call(xaBeX64FnLbl(topFn, fnLblMap))) }()
	b7 := xaRtEpiOnto(b6)
	return alCons(smod3, xaPeepholeForMod(reverse(b7), smod3))
}

// Compile AIR-L functions to peepholed x86-64 IR lists one after another (`o2-peep-p`: the AOT O2 peephole used for
// non-sandbox user code, else the module peephole), threading cmod intern tables; returns (irs . cmod).
func xaBeX64JitCompileIrsSeq(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, o2PeepP any, target any, nogcFns any, nhrCtx any, acc any) any {
	if (funcs == nil) {
		return alCons(reverse(acc), cmod)
	} else {
		res := xaBeX64CompileFnWithFactsNhr(
			alHead(funcs),
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			target,
			nil,
			nogcFns,
			nhrCtx,
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			cmod1 := xaBeX64CmodResetHot(nth(1, payload))
			ir := nth(0, payload)
			opt := func() any { if alTruthy(o2PeepP) { return xaPeepholeO2(ir) }; return xaPeepholeForMod(ir, cmod1) }()
			return xaBeX64JitCompileIrsSeq(
				alTail(funcs),
				fnLblMap,
				dataMap,
				cmod1,
				fastRaP,
				checkP,
				o2PeepP,
				target,
				nogcFns,
				nhrCtx,
				alCons(opt, acc),
			)
		}
	}
}

// Label-id span reserved for each parallel JIT codegen chunk (chunk k counts up from `id0 + (k+1) * span`), so worker
// labels never collide; a chunk that would outgrow it fails closed in `xa-be-x64-jit-par-merge`.
func xaBeX64JitParSpan() any {
	return 10000000
}

// Worker cmod for one chunk: the fork-time module (its intern maps resolve what earlier code interned) with empty code,
// cold code, intern order lists, quotes and data, and the chunk's private label-id base.
func xaBeX64JitParCmod(mod any, baseId any) any {
	v := alTail(alTail(alTail(mod)))
	return alCons(nil, alCons(nil, alCons(baseId, alPut(alPut(alPut(alPut(alPut(v, 7, nil), 9, nil), 11, nil), 12, nil), 13, nil))))
}

// `pmap-vec` worker: compile one contiguous chunk of functions in order, exactly as the sequential loop would from the
// fork-time module; returns #(irs symord strord bigord quos data cold base-id final-id), the lists holding only
// what the chunk added (newest first).
func xaBeX64JitParChunk(task any) any {
	r := xaBeX64JitCompileIrsSeq(
		alAt(task, 1),
		alAt(task, 3),
		alAt(task, 4),
		alAt(task, 2),
		alAt(task, 5),
		alAt(task, 6),
		alAt(task, 7),
		xaAirRaTargetX64(),
		alAt(task, 8),
		alAt(task, 9),
		nil,
	)
	cm := alTail(r)
	return []any{
		alHead(r),
		xaCmodXcmsymord(cm),
		xaCmodXcmstrord(cm),
		xaCmodXcmbigord(cm),
		xaCmodXcmquos(cm),
		xaCmodXcmdata(cm),
		xaCmodXcmcold(cm),
		alAt(task, 0),
		xaCmodXcmid(cm),
	}
}

// Build the contiguous, order-preserving chunk tasks from the chunk lists of `xa-be-x64-jit-par-split`.
func xaBeX64JitParTasks(chunks any, k any, id0 any, cmod any, fnLblMap any, dataMap any, fastRaP any, checkP any, o2PeepP any, nogcFns any, nhrCtx any, acc any) any {
	if (chunks == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		base := alWrap((id0 + alWrap((alWrap((k + 1)) * xaBeX64JitParSpan()))))
		return xaBeX64JitParTasks(
			alTail(chunks),
			alWrap((k + 1)),
			id0,
			cmod,
			fnLblMap,
			dataMap,
			fastRaP,
			checkP,
			o2PeepP,
			nogcFns,
			nhrCtx,
			alCons([]any{
				base,
				alHead(chunks),
				xaBeX64JitParCmod(cmod, base),
				fnLblMap,
				dataMap,
				fastRaP,
				checkP,
				o2PeepP,
				nogcFns,
				nhrCtx,
			}, acc),
		)
	}
}

// Codegen cost proxy of one AIR-L function: its instruction count plus one per block.
func xaBeX64JitFnWeightLoop(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeX64JitFnWeightLoop(
			blks,
			alWrap((i + 1)),
			n,
			alWrap((acc + alWrap((1 + xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blks, i))))))),
		)
	}
}

// Weights of `funcs` in order.
func xaBeX64JitFnWeights(funcs any, acc any) any {
	if (funcs == nil) {
		return reverse(acc)
	} else {
		blks := xaAirFnBlocks(alHead(funcs))
		return xaBeX64JitFnWeights(
			alTail(funcs),
			alCons(xaBeX64JitFnWeightLoop(blks, 0, xaAirVNblks(blks), 0), acc),
		)
	}
}

// Index of the first chunk boundary `j*wt/k` (j <= k) that cumulative weight `c` has not reached.
func xaBeX64JitParNextJ(c any, k any, wt any, j any) any {
	if ((j < k) && (alWrap((c * k)) >= alWrap((j * wt)))) {
		return xaBeX64JitParNextJ(c, k, wt, alWrap((j + 1)))
	} else {
		return j
	}
}

// Cut `funcs` (weights `ws`, total `wt`) into at most `k` contiguous non-empty chunks of about `wt/k` weight each,
// closing a chunk once the running weight `c` passes the next boundary; deterministic in the input alone.
func xaBeX64JitParSplit(funcs any, ws any, k any, wt any, c any, j any, cur any, acc any) any {
	if (funcs == nil) {
		return reverse(func() any { if (cur == nil) { return acc }; return alCons(reverse(cur), acc) }())
	} else {
		c1 := alWrap((c + alHead(ws)))
		cur1 := alCons(alHead(funcs), cur)
		if ((j < k) && (alWrap((c1 * k)) >= alWrap((j * wt)))) {
			return xaBeX64JitParSplit(
				alTail(funcs),
				alTail(ws),
				k,
				wt,
				c1,
				xaBeX64JitParNextJ(c1, k, wt, j),
				nil,
				alCons(reverse(cur1), acc),
			)
		} else {
			return xaBeX64JitParSplit(alTail(funcs), alTail(ws), k, wt, c1, j, cur1, acc)
		}
	}
}

// Sum of a weight list.
func xaBeX64JitSum(ws any, acc any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaBeX64JitSum(alTail(ws), alWrap((acc + alHead(ws))))
	}
}

// Fold one chunk's new intern entries (`fwd`, oldest first) into the module table `tbl` and order list `mord`: a key
// that an earlier chunk already interned keeps the module's id, and the chunk's label (`pfx` + id) for it is mapped to
// the module label in `ren`, exactly the dedup a sequential compile performs; returns (tbl mord ren).
func xaBeX64JitParMergeOrd(fwd any, pfx any, mod any, tbl any, mord any, ren any) any {
	if (fwd == nil) {
		return []any{tbl, mord, ren}
	} else {
		it := alHead(fwd)
		hit := xaSbGetVal(alTail(it), tbl)
		if (hit == nil) {
			return xaBeX64JitParMergeOrd(
				alTail(fwd),
				pfx,
				mod,
				xaSbPut(alTail(it), alHead(it), tbl),
				alCons(it, mord),
				ren,
			)
		} else {
			return xaBeX64JitParMergeOrd(
				alTail(fwd),
				pfx,
				mod,
				tbl,
				mord,
				alPut(ren, xaObjSym(pfx, alHead(it), mod), xaObjSym(pfx, hit, mod)),
			)
		}
	}
}

// The renamed label operand of one IR instruction (label-bearing opcodes as in `xa-be-x64-jit-need-lbls`, symbolic or
// numeric), or nil when it carries no label from `ren`.
func xaBeX64JitParRenLbl(ins any, ren any) any {
	op := func() any { if numberp(alHead(ins)) { return alHead(ins) }; return xaOpId(alHead(ins)) }()
	__xar_case_k := op
	switch __xar_case_k {
	case 7, 8, 9, 17, 47:
		return alGet(ren, nth(1, ins))
	case 5, 6, 15, 16:
		return alGet(ren, nth(2, ins))
	default:
		return nil
	}
}

// True when some instruction of `insts` references a label renamed in `ren`.
func xaBeX64JitParRenHitP(insts any, ren any) any {
	if (insts == nil) {
		return nil
	} else if (xaBeX64JitParRenLbl(alHead(insts), ren) == nil) {
		return xaBeX64JitParRenHitP(alTail(insts), ren)
	} else {
		return true
	}
}

// Rewrite the label operands of `insts` through `ren` (renamed instructions come out in numeric-opcode form).
func xaBeX64JitParRenInsts(insts any, ren any, acc any) any {
	if (insts == nil) {
		return reverse(acc)
	} else {
		ins := alHead(insts)
		nl := xaBeX64JitParRenLbl(ins, ren)
		op := func() any { if numberp(alHead(ins)) { return alHead(ins) }; return xaOpId(alHead(ins)) }()
		return xaBeX64JitParRenInsts(
			alTail(insts),
			ren,
			alCons(func() any {
				if (nl == nil) {
					return ins
				} else if alTruthy(func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case 7, 8, 9, 17, 47:
						return true
					default:
						return nil
					}
				}()) {
					return alCons(op, alCons(nl, alTail(alTail(ins))))
				} else {
					return alCons(op, alCons(nth(1, ins), alCons(nl, alTail(alTail(alTail(ins))))))
				}
			}(), acc),
		)
	}
}

// Apply `ren` to each function IR of a chunk, copying only the IRs that reference a renamed label.
func xaBeX64JitParRenIrs(irs any, ren any, acc any) any {
	if (irs == nil) {
		return reverse(acc)
	} else {
		return xaBeX64JitParRenIrs(
			alTail(irs),
			ren,
			alCons(func() any { if alTruthy(xaBeX64JitParRenHitP(alHead(irs), ren)) { return xaBeX64JitParRenInsts(alHead(irs), ren, nil) }; return alHead(irs) }(), acc),
		)
	}
}

// Merge chunk results in chunk order into the fork-time module `mod`: intern entries are deduplicated and renamed as
// above, quotes, data and cold code are prepended chunk by chunk, so the module and every IR match what the
// sequential loop produces up to label names; returns (irs . cmod) with the id counter past every chunk's span.
func xaBeX64JitParMerge(resVec any, idx any, mod any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any, cold any, irsRev any) any {
	if (idx >= alLen(resVec)) {
		v := alTail(alTail(alTail(mod)))
		return alCons(reverse(irsRev), alCons(nil, alCons(cold, alCons(alWrap((xaCmodXcmid(mod) + alWrap((alWrap((idx + 1)) * xaBeX64JitParSpan())))), alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(v, 6, syms), 7, symord), 8, strs), 9, strord), 10, bigs), 11, bigord), 12, quos), 13, data)))))
	} else {
		res := alAt(resVec, idx)
		if (alAt(res, 8) >= alWrap((alAt(res, 7) + xaBeX64JitParSpan()))) {
			panic("x86-64 JIT parallel codegen: chunk label-id span exhausted")
		} else {
			ms := xaBeX64JitParMergeOrd(reverse(alAt(res, 1)), "xsym_", mod, syms, symord, map[any]any{})
			mt := xaBeX64JitParMergeOrd(reverse(alAt(res, 2)), "xstr_", mod, strs, strord, nth(2, ms))
			mb := xaBeX64JitParMergeOrd(reverse(alAt(res, 3)), "xbig_", mod, bigs, bigord, nth(2, mt))
			ren := nth(2, mb)
			dupP := (alLen(ren) > 0)
			cirs := func() any { if alTruthy(dupP) { return xaBeX64JitParRenIrs(alAt(res, 0), ren, nil) }; return alAt(res, 0) }()
			cdata := func() any { if alTruthy(dupP) { return xaBeX64JitParRenInsts(alAt(res, 5), ren, nil) }; return alAt(res, 5) }()
			return xaBeX64JitParMerge(
				resVec,
				alWrap((idx + 1)),
				mod,
				nth(0, ms),
				nth(1, ms),
				nth(0, mt),
				nth(1, mt),
				nth(0, mb),
				nth(1, mb),
				xaAppendFast(alAt(res, 4), quos),
				xaAppendFast(cdata, data),
				xaAppendFast(alAt(res, 6), cold),
				xaRevPrepend(cirs, irsRev),
			)
		}
	}
}

// Compile `n` (>= the parallel threshold) non-sandbox functions as up to `k` weight-balanced contiguous chunks over
// `pmap-vec` (the pool claims chunks dynamically; the runtime runs them inline inside an `xa-jit-call`, a sandbox or a
// non-main thread), then merge them deterministically. Quoted data labels are registered on the parent module first,
// so chunks never build a second quote object for a label another chunk also references.
func xaBeX64JitParCompileIrs(funcs any, n any, fnLblMap any, dataMap any, cmod0 any, fastRaP any, checkP any, o2PeepP any) any {
	cmod := xaCmodPreregQuoteDm(dataMap, cmod0)
	ws := xaBeX64JitFnWeights(funcs, nil)
	k := xaBeX64JitParNchunks(n)
	chunks := xaBeX64JitParSplit(funcs, ws, k, xaBeX64JitSum(ws, 0), 0, 1, nil, nil)
	tasks := xaBeX64JitParTasks(
		chunks,
		0,
		xaCmodXcmid(cmod),
		cmod,
		fnLblMap,
		dataMap,
		fastRaP,
		checkP,
		o2PeepP,
		xaBeX64ComputeNogcFns(funcs),
		xaBeX64MkNhrCtx(funcs, xaAirRaTargetX64()),
		nil,
	)
	resVec := pmapVec(xaBeX64JitParChunk, tasks)
	return xaBeX64JitParMerge(
		resVec,
		0,
		cmod,
		xaCmodXcmsyms(cmod),
		xaCmodXcmsymord(cmod),
		xaCmodXcmstrs(cmod),
		xaCmodXcmstrord(cmod),
		xaCmodXcmbigs(cmod),
		xaCmodXcmbigord(cmod),
		xaCmodXcmquos(cmod),
		xaCmodXcmdata(cmod),
		xaCmodXcmcold(cmod),
		nil,
	)
}

// Chunk count for `n` functions: about three functions per chunk, between 8 and 24, so the 8-thread pool can balance.
func xaBeX64JitParNchunks(n any) any {
	k := alWrap(alDiv(n, 3))
	if (k < 8) {
		return 8
	} else if (k > 24) {
		return 24
	} else {
		return k
	}
}

// Compile AIR-L functions to peepholed x86-64 IR lists, returning (irs . cmod). From 24 functions, non-sandbox units
// fan out over parallel chunk workers whose deterministic merge yields the sequential loop's IRs and module tables up
// to label names (so the linked package bytes are identical); sandbox units and smaller lists stay sequential.
func xaBeX64JitCompileIrs(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, o2PeepP any, target any, acc any) any {
	n := func() any { if ((acc == nil) && (xaCmodSandboxP(cmod) == nil)) { return xaListLen(funcs) }; return 0 }()
	if (n >= 24) {
		return xaBeX64JitParCompileIrs(funcs, n, fnLblMap, dataMap, cmod, fastRaP, checkP, o2PeepP)
	} else {
		return xaBeX64JitCompileIrsSeq(
			funcs,
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			o2PeepP,
			target,
			xaBeX64ComputeNogcFns(funcs),
			xaBeX64MkNhrCtx(funcs, target),
			acc,
		)
	}
}

// Lower a prepared cmod through AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for
// sandboxes) to x86-64 and link a W^X JIT package; the top-level function and its lifted lambdas are split past
// `xa_init_program` exactly like the AOT layout so top-level quotes and backtraces behave identically.
func xaBeX64CompileJitFromCmod(cmod0 any, symalist any, jitvbase any) any {
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"jit", true, nil})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	dataMap := xaAirBuildDataMapLoop(xaAirModData(hmod), map[any]any{})
	sb := (!(xaCmodSandboxP(cmod0) == nil))
	lmod := func() any { if alTruthy(sb) { return xaAirOptVerifyHmod(true, hmod) }; return xaAirOptCompileHmod(nil, hmod) }()
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
	cmod0b := xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0)
	target := xaAirRaTargetX64()
	fSp := xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), nil, nil)
	upr := xaBeX64JitCompileIrs(
		alHead(fSp),
		fnLblMap,
		dataMap,
		cmod0b,
		sb,
		sb,
		(!alTruthy(sb)),
		target,
		nil,
	)
	tpr := xaBeX64JitCompileIrs(alTail(fSp), fnLblMap, dataMap, alTail(upr), sb, sb, nil, target, nil)
	ipr := xaBeX64JitInitProgramIr(alTail(tpr), topFn, fnLblMap)
	return xaBeX64EmitJit(
		alHead(upr),
		alTail(ipr),
		alHead(tpr),
		xaBuildUserData(alHead(ipr)),
		symalist,
		jitvbase,
	)
}

// Run the x86-64 JIT front end over raw Alien forms on the whole program (user macros, std prelude, scan, &rest
// lowering, export uniqueness, function caps, uniqueness, shake, fixparams and type inference), so every checked
// error is raised before any codegen; returns `(cmod . uforms)` with the user-macro-expanded forms.
// !caps: (!jit !io !try)
func xaBeX64JitFrontend(forms any) any {
	upm := xaExpandUserMacrosPm(forms, nil, nil)
	uforms := alHead(upm)
	mforms := xaModLocalizeGenPrivs(
		xaPrepFormsWith(
			uforms,
			alOr(xaFormsUseStdP([]any{uforms}), func() any { return xaAirRestApplyPlpP(uforms) }),
		),
		alTail(upm),
	)
	noTc := xaCliNoTypecheckP()
	strictTc := xaCliStrictTypesP()
	mod0a := xaCmodNew()
	mod0 := func() any { if (alTruthy(noTc) || alTruthy(strictTc)) { return xaCmodSetO2(mod0a, []any{nil, nil, nil, xaCflagsWithTc(nil, noTc, strictTc)}) }; return mod0a }()
	mod1r := xaScanTopLoopPre(mforms, mod0)
	_ffi := xaFfiValidateMod(mod1r)
	mod1 := xaRstlLowerCmod(mod1r)
	mod1s := xaShakeMod(xaCheckUniqueMod(xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), nil)), nil)
	mod1f := xaInferFixparams(mod1s)
	mod1ty := xaInferTypesMod(mod1f)
	return alCons(mod1ty, uforms)
}

// Compile raw Alien forms (user macros, std prelude, scan, shake, fixparam and type inference) into an x86-64
// AIR W^X JIT package linked against the host runtime symbols in `symalist`.
// !caps: (!jit !io !try)
func xaBeX64CompileJit(forms any, symalist any, jitvbase any) any {
	return xaBeX64CompileJitFromCmod(alHead(xaBeX64JitFrontend(forms)), symalist, jitvbase)
}

// Hardened sandbox front end (AST shape/cost budget, purity, no defmacro, no std redefinition, static caps) that
// compiles untrusted forms into a fuel-ticked x86-64 AIR W^X JIT package. Macros expand once, under the node
// budget, and the scan takes that output as is: a second expansion would rerun trait Pass A over its own
// `__xat_` helpers and reject them. The defmacro expander's scratch unit compiles only the functions its walker and
// user macros reach (`xa-umac-scratch-shake`), and when its helpers shadow builtins its generated code calls them by
// their `__xa_b_` aliases (`xa-umac-shield-forms`).
// !caps: !io
func xaBeX64CompileJitSandbox(forms0 any, symalist any, jitvbase any, caps any) any {
	forms := xaNormVecLits(forms0)
	mscratch := xaMacroScratchCapsP(caps)
	_dchk := func() any { if alTruthy(mscratch) { return true }; return xaSbxCheckDepth(forms) }()
	_chk := xaCheckNoInternalOps(forms)
	_pchk := xaCheckPureSyntax(forms)
	_sbok := func() any { if alTruthy(mscratch) { return true }; return xaSbValidateAst(forms) }()
	_nchk := xaModChkNestedModimp(forms)
	mforms := func() any { if alTruthy(xaModHasFormsP(forms)) { return xaExpandModules(forms) }; return forms }()
	_nomac := func() any { if alTruthy(xaUmacHasDefmacroP(mforms)) { return func() any { panic("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first") }() }; return true }()
	expanded := xaExpandMacrosLim(mforms, func() any { if alTruthy(mscratch) { return 0 }; return 20000 }())
	_dchk2 := func() any { if alTruthy(mscratch) { return true }; return xaSbxCheckDepth(expanded) }()
	_nstd := xaSbCheckNoStdRedef(expanded)
	snames := xaPrepShadowNames(expanded, nil)
	uforms := func() any { if (alTruthy(mscratch) && (!(snames == nil))) { return xaUmacShieldForms(expanded, snames) }; return expanded }()
	stdforms := xaPrepStdFormsSn(snames)
	pforms := xaAppendFast(stdforms, uforms)
	cspec := xaSandboxCapsSpec(caps)
	cf := xaCflagsWithTc([]any{nil, cspec, true}, xaCliNoTypecheckDirectP(), xaCliStrictTypesDirectP())
	mod0a := xaCmodNew()
	mod0 := xaBeX64CmodSetPureO2(mod0a, []any{nil, nil, nil, cf})
	mod1 := xaRstlLowerCmod(xaScanTopLoopPre(pforms, mod0))
	mod1u := xaCheckUniqueMod(xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), true))
	mod1s := func() any { if alTruthy(mscratch) { return xaUmacScratchShake(mod1u, uforms, stdforms) }; return xaShakeMod(mod1u, nil) }()
	mod1c := xaCheckCapsMod(xaCheckFnCapsMod(mod1s, true))
	mod1f := xaInferFixparams(mod1c)
	mod1ty := xaInferTypesMod(mod1f)
	return xaBeX64CompileJitFromCmod(mod1ty, symalist, jitvbase)
}

// Strictly audited x86-64 pure XMM-to-memory store opcodes (`movsd`/`movupd`/`movss [base+disp], xmm`)
// proven against `xa-enc-pfx-xmem-raw` to never write any GPR (`r11`, `b`, `i`) or alter control flow.
// local
func xaBeX64Lea11SafeOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 96, 98, 115:
		return true
	default:
		return nil
	}
}

// Eliminate back-to-back identical `(148 11 b i sc d)` (`lea r11, [b + i*2^sc + d]`) across non-GPR stores/FP ops.
// local
func xaBeX64DedupLea11Loop(xs any, cur any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 148) &&
			(xaListLen(ins) >= 4) &&
			(nth(1, ins) == 11) &&
			(!(nth(2, ins) == 11)) &&
			(!(nth(3, ins) == 11))) {
			if alEqual(ins, cur) {
				return xaBeX64DedupLea11Loop(alTail(xs), cur, acc)
			} else {
				return xaBeX64DedupLea11Loop(alTail(xs), ins, alCons(ins, acc))
			}
		} else if ((!(cur == nil)) && alTruthy(xaBeX64Lea11SafeOpP(op))) {
			return xaBeX64DedupLea11Loop(alTail(xs), cur, alCons(ins, acc))
		} else {
			return xaBeX64DedupLea11Loop(alTail(xs), nil, alCons(ins, acc))
		}
	}
}

// Drop redundant duplicate `lea r11, [base + idx*sc + disp]` instructions emitted across consecutive scalar FP stores.
func xaBeX64DedupLeaR11(ir any) any {
	if pairp(ir) {
		return xaBeX64DedupLea11Loop(ir, nil, nil)
	} else {
		return ir
	}
}

// Build a map from each local label `(0 lbl)` to its instruction-list tail in `xs`.
// local
func xaBeX64LblTailMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaBeX64LblTailMap(
			alTail(xs),
			func() any { if (alHead(ins) == 0) { return alPut(m, nth(1, ins), alTail(xs)) }; return m }(),
		)
	}
}

// Walk worklist `wl` of acyclic instruction tails confirming `r11` (bit 11 = 2048) is killed before any read on every path.
// Uses `'done` for cleanly terminated paths; falling off end-of-IR (`(null cur)`) fails closed (`nil`).
// local
func xaBeX64R11DeadWl(cur any, wl any, lblM any, defs any, seen any, budget int64) any {
	if (budget <= 0) {
		return nil
	} else if alEq(cur, alSym("done")) {
		if (wl == nil) {
			return true
		} else {
			return xaBeX64R11DeadWl(alHead(wl), alTail(wl), lblM, defs, seen, alWrap((budget - 1)))
		}
	} else if (cur == nil) {
		return nil
	} else {
		ins := alHead(cur)
		op := alHead(ins)
		b1 := alWrap((budget - 1))
		if (op == 0) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				return xaBeX64R11DeadWl(alSym("done"), wl, lblM, defs, seen, b1)
			} else {
				return xaBeX64R11DeadWl(alTail(cur), wl, lblM, defs, alPut(seen, lbl, true), b1)
			}
		} else if (op == 21) {
			return xaBeX64R11DeadWl(alSym("done"), wl, lblM, defs, seen, b1)
		} else if ((op == 7) || (op == 8)) {
			tgt := nth(1, ins)
			if alHas(lblM, tgt) {
				if alHas(seen, tgt) {
					return xaBeX64R11DeadWl(alSym("done"), wl, lblM, defs, seen, b1)
				} else {
					return xaBeX64R11DeadWl(alGet(lblM, tgt), wl, lblM, defs, alPut(seen, tgt, true), b1)
				}
			} else if alTruthy(xaBeX64R11ExtClobberP(tgt, defs)) {
				return xaBeX64R11DeadWl(alSym("done"), wl, lblM, defs, seen, b1)
			} else {
				return nil
			}
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			if alHas(lblM, tgt) {
				wl1 := func() any { if alHas(seen, tgt) { return wl }; return alCons(alGet(lblM, tgt), wl) }()
				s1 := func() any { if alHas(seen, tgt) { return seen }; return alPut(seen, tgt, true) }()
				return xaBeX64R11DeadWl(alTail(cur), wl1, lblM, defs, s1, b1)
			} else if alTruthy(xaBeX64R11ExtClobberP(tgt, defs)) {
				return xaBeX64R11DeadWl(alTail(cur), wl, lblM, defs, seen, b1)
			} else {
				return nil
			}
		} else if (op == 9) {
			if alTruthy(xaBeX64R11ExtClobberP(nth(1, ins), defs)) {
				return xaBeX64R11DeadWl(alSym("done"), wl, lblM, defs, seen, b1)
			} else {
				return nil
			}
		} else if ((op == 78) || (op == 139)) {
			if (nth(2, ins) == 11) {
				return nil
			} else {
				return xaBeX64R11DeadWl(alTail(cur), wl, lblM, defs, seen, b1)
			}
		} else {
			u := xaBeX64LvStep(ins, 0, nil, nil, nil, 61759)
			a := xaBeX64LvStep(ins, 131071, nil, nil, nil, 61759)
			if (!((u & 2048) == 0)) {
				return nil
			} else if ((a & 2048) == 0) {
				return xaBeX64R11DeadWl(alSym("done"), wl, lblM, defs, seen, b1)
			} else {
				return xaBeX64R11DeadWl(alTail(cur), wl, lblM, defs, seen, b1)
			}
		}
	}
}

// True when `r11` is provably dead on every path forward from `xs` in acyclic function IR `ir` (fails closed).
func xaBeX64R11DeadCfgP(xs any, lblM any, defs any) any {
	return xaBeX64R11DeadWl(xs, nil, lblM, defs, map[any]any{}, 96)
}

// Build local label-to-tail lookup map for `xa-be-x64-r11-dead-cfg-p`.
func xaBeX64TcOvfLblTails(ir any) any {
	return xaBeX64LblTailMap(ir, map[any]any{})
}

// Reorder `emit-ord` so any hot tiny (<= 5 insts, 0-param, pred-cnt <= 2, non-cold) loop-latch target `F` of a
// hot `br` block `b` (or a 2-hop chain `b -> g -> F` where `g` is a 1-inst pure guard) falls straight through after `b`.
// local
func xaBeX64R3LatchInstsOk(iv []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (alEqual(op, "l.add") ||
			alEqual(op, "l.sub") ||
			alEqual(op, "l.loadx") ||
			alEqual(op, "l.storex") ||
			alEqual(op, "l.trunc") ||
			alEqual(op, "l.sext") ||
			alEqual(op, "l.zext") ||
			alEqual(op, "l.shl") ||
			alEqual(op, "l.fix.word")) {
			return xaBeX64R3LatchInstsOk(iv, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// local
func xaBeX64R3TinyLatchP(blk any, blks any, blkidx any) any {
	tm := xaAirBlkTerm(blk)
	at := xaAirBlkAttrs(blk)
	iv := xaAirBlkInsts(blk)
	return alAnd(
		(xaAirBlkParams(blk) == nil),
		func() any {
			return alAnd(
				(alLen(iv) <= 5),
				func() any {
					return alAnd(
						xaBeX64R3LatchInstsOk(iv, 0, alLen(iv)),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(at, "cold")))),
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
																				return xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blks, tid)), "loop-header")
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
}

// local
func xaBeX64R4GuardCmpP(op string) any {
	return (alEqual(op, "l.ule") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne"))
}

// If non-cold 0-param single-pred block `gid` holds <= 1 pure cmp inst ending in `br` to a tiny latch `L`, return `L` else nil.
// local
func xaBeX64R4FastGuardLatch(gid int64, b int64, blks any, blkidx any, predCnt any) any {
	if ((gid <= 0) || (gid == b) || (!(alEqual(alGet(predCnt, gid), 1)))) {
		return nil
	} else {
		gblk := alVecRef(blks, gid)
		gt := xaAirBlkTerm(gblk)
		gat := xaAirBlkAttrs(gblk)
		giv := xaAirBlkInsts(gblk)
		if (pairp(xaAirBlkParams(gblk)) ||
			(alLen(giv) > 1) ||
			((alLen(giv) == 1) && (!(alTruthy(xaBeX64R4GuardCmpP(alStr(xaAirInstOp(alVecRef(giv, 0)))))))) ||
			alTruthy(xaAirVHasAttrP(gat, "cold")) ||
			alTruthy(xaAirVHasAttrP(gat, "handler")) ||
			alTruthy(xaAirVHasAttrP(gat, "loop-header")) ||
			(gt == nil) ||
			(!(alEqual(alStr(xaAirTermOp(gt)), "br")))) {
			return nil
		} else {
			tas := xaAirTermArgs(gt)
			t2 := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref"))) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
			f2 := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
			t2Ok := alAnd(
				(!(t2 == nil)),
				func() any {
					return alAnd(
						(t2 > 0),
						func() any {
							return alAnd(
								(!(t2 == b)),
								func() any {
									return alAnd(
										(!(t2 == gid)),
										func() any {
											return alAnd(
												func() any {
													pc := alGet(predCnt, t2)
													return ((!(pc == nil)) && (pc <= 2))
												}(),
												func() any {
													return xaBeX64R3TinyLatchP(alVecRef(blks, t2), blks, blkidx)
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
			f2Ok := alAnd(
				(!(f2 == nil)),
				func() any {
					return alAnd(
						(f2 > 0),
						func() any {
							return alAnd(
								(!(f2 == b)),
								func() any {
									return alAnd(
										(!(f2 == gid)),
										func() any {
											return alAnd(
												func() any {
													pc := alGet(predCnt, f2)
													return ((!(pc == nil)) && (pc <= 2))
												}(),
												func() any {
													return xaBeX64R3TinyLatchP(alVecRef(blks, f2), blks, blkidx)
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
			if (alTruthy(t2Ok) && (!alTruthy(f2Ok))) {
				return t2
			} else if (alTruthy(f2Ok) && (!alTruthy(t2Ok))) {
				return f2
			} else {
				return nil
			}
		}
	}
}

func xaBeX64R3DropId(ord any, mv int64, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else if (alHead(ord) == mv) {
		return xaBeX64R3DropId(alTail(ord), mv, acc)
	} else {
		return xaBeX64R3DropId(alTail(ord), mv, alCons(alHead(ord), acc))
	}
}

// local
func xaBeX64R3InsAfter(ord any, aft int64, mv int64, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else if (alHead(ord) == aft) {
		return xaBeX64R3InsAfter(alTail(ord), aft, mv, alCons(mv, alCons(alHead(ord), acc)))
	} else {
		return xaBeX64R3InsAfter(alTail(ord), aft, mv, alCons(alHead(ord), acc))
	}
}

// local
func xaBeX64R3LatchFind(ord any, blks any, blkidx any, predCnt any) any {
	if ((ord == nil) || (alTail(ord) == nil)) {
		return nil
	} else {
		b := alHead(ord)
		nx := alHead(alTail(ord))
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))) {
			return xaBeX64R3LatchFind(alTail(ord), blks, blkidx, predCnt)
		} else {
			tas := xaAirTermArgs(tm)
			tid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref"))) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
			fid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) { return alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
			ft := alAnd(
				(!(fid == nil)),
				func() any {
					return alAnd(
						(fid > 0),
						func() any {
							return alAnd(
								(!(fid == nx)),
								func() any {
									return alAnd(
										func() any {
											pc := alGet(predCnt, fid)
											return ((!(pc == nil)) && (pc <= 2))
										}(),
										func() any {
											return xaBeX64R3TinyLatchP(alVecRef(blks, fid), blks, blkidx)
										},
									)
								},
							)
						},
					)
				},
			)
			tt := alAnd(
				(!(tid == nil)),
				func() any {
					return alAnd(
						(tid > 0),
						func() any {
							return alAnd(
								(!(tid == nx)),
								func() any {
									return alAnd(
										func() any {
											pc := alGet(predCnt, tid)
											return ((!(pc == nil)) && (pc <= 2))
										}(),
										func() any {
											return xaBeX64R3TinyLatchP(alVecRef(blks, tid), blks, blkidx)
										},
									)
								},
							)
						},
					)
				},
			)
			tg := func() any { if (alTruthy(ft) || alTruthy(tt) || (tid == nil)) { return nil }; return xaBeX64R4FastGuardLatch(tid, b, blks, blkidx, predCnt) }()
			fg := func() any { if (alTruthy(ft) || alTruthy(tt) || (!(tg == nil)) || (fid == nil)) { return nil }; return xaBeX64R4FastGuardLatch(fid, b, blks, blkidx, predCnt) }()
			if (alTruthy(ft) && (!alTruthy(tt))) {
				return []any{b, fid}
			} else if (alTruthy(tt) && (!alTruthy(ft))) {
				return []any{b, tid}
			} else if (!(tg == nil)) {
				return []any{b, tid, tg}
			} else if (!(fg == nil)) {
				return []any{b, fid, fg}
			} else {
				return xaBeX64R3LatchFind(alTail(ord), blks, blkidx, predCnt)
			}
		}
	}
}

// Returns `'yes` if reachable subgraph calls `fname`, `'no` if exhausted without calling `fname`, `'unk` on fuel limit.
// local
func xaBeX64R4HasSelfCallP(wl any, blks any, bi any, fname any, seen any, fuel int64) any {
	if (wl == nil) {
		return alSym("no")
	} else if (fuel <= 0) {
		return alSym("unk")
	} else if alHas(seen, alHead(wl)) {
		return xaBeX64R4HasSelfCallP(alTail(wl), blks, bi, fname, seen, fuel)
	} else {
		b := alHead(wl)
		blk := alVecRef(blks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if alTruthy(xaBeX64R4IvCallsFn(iv, 0, alLen(iv), fname)) {
			return alSym("yes")
		} else {
			tgs := func() any { if (tm == nil) { return nil }; return xaAirR2eqTargs(xaAirTermArgs(tm), bi, nil) }()
			return xaBeX64R4HasSelfCallP(
				xaRevPrepend(tgs, alTail(wl)),
				blks,
				bi,
				fname,
				alPut(seen, b, true),
				alWrap((fuel - 1)),
			)
		}
	}
}

// local
func xaBeX64R4IvCallsFn(iv []any, i int64, n int64, fname any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "call") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname)) {
			return true
		} else {
			return xaBeX64R4IvCallsFn(iv, alWrap((i + 1)), n, fname)
		}
	}
}

// local
func xaBeX64R4ReachBlks(wl any, blks any, bi any, seen any, fuel int64) any {
	if ((wl == nil) || (fuel <= 0)) {
		return seen
	} else if alHas(seen, alHead(wl)) {
		return xaBeX64R4ReachBlks(alTail(wl), blks, bi, seen, fuel)
	} else {
		b := alHead(wl)
		tm := xaAirBlkTerm(alVecRef(blks, b))
		tgs := func() any { if (tm == nil) { return nil }; return xaAirR2eqTargs(xaAirTermArgs(tm), bi, nil) }()
		return xaBeX64R4ReachBlks(
			xaRevPrepend(tgs, alTail(wl)),
			blks,
			bi,
			alPut(seen, b, true),
			alWrap((fuel - 1)),
		)
	}
}

// local
func xaBeX64R4PartOrd(ord any, lset any, keepA any, tailA any) any {
	if (ord == nil) {
		return xaAppendFast(reverse(keepA), reverse(tailA))
	} else {
		b := alHead(ord)
		if alHas(lset, b) {
			return xaBeX64R4PartOrd(alTail(ord), lset, keepA, alCons(b, tailA))
		} else {
			return xaBeX64R4PartOrd(alTail(ord), lset, alCons(b, keepA), tailA)
		}
	}
}

// local
func xaBeX64R4SetDiff(ks any, rset any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaBeX64R4SetDiff(
			alTail(ks),
			rset,
			func() any { if alHas(rset, alHead(ks)) { return acc }; return alPut(acc, alHead(ks), true) }(),
		)
	}
}

// local
func xaBeX64R4EntryRecFallthrough(ord any, blks any, airFn any, bi any) any {
	if ((ord == nil) || (alTail(ord) == nil) || (!(alHead(ord) == 0))) {
		return ord
	} else {
		b0 := alVecRef(blks, 0)
		tm := xaAirBlkTerm(b0)
		nx := alHead(alTail(ord))
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
			return ord
		} else {
			tas := xaAirTermArgs(tm)
			tid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref"))) { return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas)))) }; return nil }()
			fid := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) { return alGet(bi, alStr(xaAirVOpArg1(nth(2, tas)))) }; return nil }()
			fnm := alStr(xaAirFnName(airFn))
			if ((!(tid == nil)) &&
				(!(fid == nil)) &&
				(tid == nx) &&
				(!(fid == nx)) &&
				(fid > 0) &&
				alEq(xaBeX64R4HasSelfCallP([]any{tid}, blks, bi, fnm, map[any]any{}, 128), alSym("no")) &&
				alEq(xaBeX64R4HasSelfCallP([]any{fid}, blks, bi, fnm, map[any]any{}, 128), alSym("yes"))) {
				l0 := xaBeX64R4ReachBlks([]any{tid}, blks, bi, map[any]any{}, 256)
				r0 := xaBeX64R4ReachBlks([]any{fid}, blks, bi, map[any]any{}, 256)
				lonly := alDel(xaBeX64R4SetDiff(mapKeys(l0), r0, map[any]any{}), 0)
				if alHas(lonly, fid) {
					return ord
				} else {
					return xaBeX64R4PartOrd(ord, lonly, nil, nil)
				}
			} else {
				return ord
			}
		}
	}
}

// local
func xaBeX64R3LatchFallthrough(ord any, blks any, airFn any) any {
	bi := xaAirFnBlkidx(airFn)
	nb := alLen(blks)
	ord0 := xaBeX64R4EntryRecFallthrough(ord, blks, airFn, bi)
	pc := func() any { if (nb < 4) { return nil }; return xaAirOptLDpPredCounts(blks, 0, nb, bi, map[any]any{}) }()
	hit := func() any { if (pc == nil) { return nil }; return xaBeX64R3LatchFind(ord0, blks, bi, pc) }()
	if (hit == nil) {
		return ord0
	} else if (xaListLen(hit) == 2) {
		return xaBeX64R3InsAfter(xaBeX64R3DropId(ord0, nth(1, hit), nil), nth(0, hit), nth(1, hit), nil)
	} else {
		b := nth(0, hit)
		g := nth(1, hit)
		l := nth(2, hit)
		o1 := xaBeX64R3InsAfter(xaBeX64R3DropId(ord0, g, nil), b, g, nil)
		return xaBeX64R3InsAfter(xaBeX64R3DropId(o1, l, nil), g, l, nil)
	}
}

// Selftest helper: check whether an IR list contains any instruction with the given opcode number.
func xaBeX64IrHasOpP(ir any, op any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == op)) {
		return true
	} else {
		return xaBeX64IrHasOpP(alTail(ir), op)
	}
}

