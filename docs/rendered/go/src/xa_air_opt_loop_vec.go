// [Alien pure view (go) | 195 fns, 0 structs | 0 effectful]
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

// True when indexed memory op scale `isc` and index `idx` access unit-strided lane `u` of stride `sc`: either
// untagged IV `u` with scale `sc`, or (for 8-byte lanes on a tagged IV) raw tagged bits `X` with scale 1.
func xaAirOptLvIdxOkP(idx any, isc any, sc int64, iv any, fx any) any {
	return alOr(
		alAnd(
			alEqual(isc, sc),
			func() any {
				return xaAirOptLoopUP(idx, alVecRef(iv, 1), alVecRef(iv, 2), fx)
			},
		),
		func() any {
			return alAnd(
				(sc == 8),
				func() any {
					return alAnd(
						alVecRef(iv, 2),
						func() any {
							return alAnd(alEqual(isc, 1), func() any { return xaAirOptLoopXP(idx, alVecRef(iv, 1), true, fx) })
						},
					)
				},
			)
		},
	)
}

// True when `op` is a `l.loadx` reading a contiguous unit-indexed element of type `ety`, scale `sc`, offset `off`
// from an invariant vector/string with kind `kind`, using the loop's IV. Returns the base operand or nil.
func xaAirOptLvLoadxBase(ins any, ety any, sc int64, off int64, kind any, lp any, iv any, fx any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if (alEqual(op, "l.loadx") &&
		(xaListLen(args) == 5) &&
		pairp(nth(0, args)) &&
		alEq(alHead(nth(0, args)), alSym("imm-type")) &&
		alEqual(alStr(nth(1, nth(0, args))), ety) &&
		alEqual(xaAirOptLoopImm(nth(4, args)), off) &&
		alTruthy(xaAirOptLvIdxOkP(nth(2, args), xaAirOptLoopImm(nth(3, args)), sc, iv, fx)) &&
		alTruthy(xaAirOptLicmVarP(nth(1, args))) &&
		alTruthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1, nth(1, args)), alVecRef(fx, 2)), kind)) &&
		alTruthy(xaAirOptLoopInvP(nth(1, args), lp, fx))) {
		return nth(1, args)
	} else {
		return nil
	}
}

// True when operand `a` is `(l.loadx ...)` matching `xa-air-opt-lv-loadx-base`; returns base operand or nil.
func xaAirOptLvLoadxOp(a any, ety any, sc int64, off int64, kind any, lp any, iv any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(a)) { return xaAirOptLoopDef(nth(1, a), fx) }; return nil }()
	if (ins == nil) {
		return nil
	} else {
		return xaAirOptLvLoadxBase(ins, ety, sc, off, kind, lp, iv, fx)
	}
}

// True when `a` is an `i64` zero-extension of a contiguous `i8` load from `kind` at offset `off`: returns (base .
// nil) for untagged `(l.zext i64 b)` or (base . t) for tagged `(l.shl (l.zext i64 b) 3)`, else nil.
func xaAirOptLvByteOp(a any, kind any, off int64, lp any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(a, fx)
	args := xaAirOptLoopDefArgs(a, fx)
	if (alEqual(op, "l.zext") && (xaListLen(args) == 2)) {
		b := xaAirOptLvLoadxOp(nth(1, args), "i8", 1, off, kind, lp, iv, fx)
		if (b == nil) {
			return nil
		} else {
			return alCons(b, nil)
		}
	} else if (alEqual(op, "l.shl") && (xaListLen(args) == 2) && alEqual(xaAirOptLoopImm(nth(1, args)), 3)) {
		z := nth(0, args)
		za := func() any { if alEqual(xaAirOptLoopDefOp(z, fx), "l.zext") { return xaAirOptLoopDefArgs(z, fx) }; return nil }()
		b := func() any { if (pairp(za) && (xaListLen(za) == 2)) { return xaAirOptLvLoadxOp(nth(1, za), "i8", 1, off, kind, lp, iv, fx) }; return nil }()
		if (b == nil) {
			return nil
		} else {
			return alCons(b, true)
		}
	} else {
		return nil
	}
}

// Checks that every header parameter of `lp` other than `pidx` and the allowed varying indices `ok-idxs` is loop
// invariant (passed back unchanged by the latch).
func xaAirOptLvOtherInvP(hps any, k int64, pidx any, okIdxs any, lp any, fx any) any {
	if (hps == nil) {
		return true
	} else if ((k == pidx) ||
		alTruthy(xaAirOptLvMemI64P(k, okIdxs)) ||
		alEqual(nth(k, alVecRef(lp, 6)), []any{alSym("var"), nth(0, alHead(hps))})) {
		return xaAirOptLvOtherInvP(alTail(hps), alWrap((k + 1)), pidx, okIdxs, lp, fx)
	} else {
		return nil
	}
}

// True when integer `x` appears in list `xs`.
func xaAirOptLvMemI64P(x int64, xs any) any {
	if (xs == nil) {
		return nil
	} else if (x == alHead(xs)) {
		return true
	} else {
		return xaAirOptLvMemI64P(x, alTail(xs))
	}
}

// Replaces element at index `idx` of list `xs` with `val`.
func xaAirOptLvSetNth(xs any, idx int64, val any, k int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLvSetNth(
			alTail(xs),
			idx,
			val,
			alWrap((k + 1)),
			alCons(func() any { if (k == idx) { return val }; return alHead(xs) }(), acc),
		)
	}
}

// True when `op` is a pure integer/unsigned/float comparison producing `b1`.
func xaAirOptLvCmpOpP(op any) any {
	return (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.fcmp"))
}

// True when a block contains no calls, allocs, stores, or region/sync ops (pure reads/ALU/comparisons only).
func xaAirOptLvPureBlkP(blk any) any {
	return xaAirOptLvPureInstsP(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)))
}

// Tail-recursive instruction scan for xa-air-opt-lv-pure-blk-p.
func xaAirOptLvPureInstsP(insts any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i)))
		if (alEq(xaAirOptLicmOpClass(op), alSym("pure")) ||
			alTruthy(xaAirOptLvCmpOpP(op)) ||
			alEqual(op, "l.load") ||
			alEqual(op, "l.loadx") ||
			alEqual(op, "l.mul.ovf")) {
			return xaAirOptLvPureInstsP(insts, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// True when every non-cold block in `bids` is pure (no calls, allocs, stores, or region/sync ops).
func xaAirOptLvNoncoldPureP(bids any, blocks any) any {
	if (bids == nil) {
		return true
	} else {
		blk := alVecRef(blocks, alHead(bids))
		if (alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")) || alTruthy(xaAirOptLvPureBlkP(blk))) {
			return xaAirOptLvNoncoldPureP(alTail(bids), blocks)
		} else {
			return nil
		}
	}
}

// Counts `l.loadx` and `l.storex` instructions in `blk`: returns `(nloads . nstores)`.
func xaAirOptLvMemCounts(insts any, i int64, n int64, nl int64, ns int64) any {
	if (i >= n) {
		return alCons(nl, ns)
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i)))
		return xaAirOptLvMemCounts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if alEqual(op, "l.loadx") { return alWrap((nl + 1)) }; return nl }(),
			func() any { if alEqual(op, "l.storex") { return alWrap((ns + 1)) }; return ns }(),
		)
	}
}

// Builds the common vector loop header block `vhdr`: params copied from `H` (plus `extra-ps`), tests `X <= lim_v`,
// branches to `vbody` or `exit-ref`. Returns `(vhdr-blk vhdr-name h-vars extra-vars xv taken)`.
func xaAirOptLvMkVhdr(lp any, iv any, fx any, limV any, extraPs any, vbodyName any, exitRefFn any, taken any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	vn := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vec", 0, alVecRef(fx, 1), taken)
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, alPut(taken, vn, true))
	vps := xaAirOptLoopRenParams(hps, alHead(r), nil)
	hvars := xaAirOptLoopParamVars(vps, nil)
	evars := xaAirOptLoopParamVars(extraPs, nil)
	ms0 := xaAirOptLoopMs(alTail(r))
	ivop := nth(alVecRef(iv, 0), hvars)
	xv := func() any { if alTruthy(alVecRef(iv, 2)) { return xaAirOptLoopEmit(ms0, "lv_vx", "i64", "l.val.bits", []any{ivop}, fx) }; return alCons(ivop, ms0) }()
	cv := xaAirOptLoopEmit(alTail(xv), "lv_vc", "b1", "l.le", []any{alHead(xv), limV}, fx)
	eref := func() any { if stringp(exitRefFn) { return []any{alSym("blk-ref"), exitRefFn, append(hvars, evars)} }; return []any{alSym("blk-ref"), alVecRef(lp, 5), hvars} }()
	term := xaAirMkTerm("br", []any{alHead(cv), []any{alSym("blk-ref"), vbodyName, nil}, eref}, nil, nil)
	blk := xaAirMkBlk(
		-1,
		vn,
		append(vps, extraPs),
		xaAirListToVec(reverse(alVecRef(alTail(cv), 0))),
		term,
		[]any{"loop-header"},
	)
	return []any{blk, vn, hvars, evars, alHead(xv), alVecRef(alTail(cv), 1)}
}

// Emits the common vector preheader range checks (`b0 >= 0`, `lim_v = L - W*step`, `lim_v < L`, `b0 <= lim_v`, `L +
// step > L`, and `u_hi = untag(L - 1)`): returns `#(conds lim_v ml uhi ms)` or nil.
func xaAirOptLvPreRange(lp any, iv any, fx any, dk any, w int64) any {
	am := alVecRef(dk, 2)
	pval := alVecRef(iv, 2)
	step := alVecRef(iv, 5)
	wstep := alWrap((w * step))
	b0 := xaAirOptLoopB0(iv, dk, xaAirOptLoopMs(alVecRef(dk, 3)), fx)
	ml := xaAirOptLoopMat(alVecRef(iv, 4), lp, fx, am, alTail(b0), 0)
	if (ml == nil) {
		return nil
	} else {
		c1 := xaAirOptLoopEmit(
			alTail(ml),
			"lv_nn",
			"b1",
			"l.ge",
			[]any{alHead(b0), []any{alSym("imm-i"), 0}},
			fx,
		)
		limv := xaAirOptLoopEmit(
			alTail(c1),
			"lv_vl",
			"i64",
			"l.sub",
			[]any{alHead(ml), []any{alSym("imm-i"), wstep}},
			fx,
		)
		c2 := xaAirOptLoopEmit(alTail(limv), "lv_vw", "b1", "l.lt", []any{alHead(limv), alHead(ml)}, fx)
		c3 := xaAirOptLoopEmit(alTail(c2), "lv_vt", "b1", "l.le", []any{alHead(b0), alHead(limv)}, fx)
		lc := xaAirOptLoopEmit(
			alTail(c3),
			"lv_lc",
			"i64",
			"l.add",
			[]any{alHead(ml), []any{alSym("imm-i"), step}},
			fx,
		)
		c4 := xaAirOptLoopEmit(alTail(lc), "lv_nw", "b1", "l.gt", []any{alHead(lc), alHead(ml)}, fx)
		lm1 := xaAirOptLoopEmit(
			alTail(c4),
			"lv_m1",
			"i64",
			"l.sub",
			[]any{alHead(ml), []any{alSym("imm-i"), 1}},
			fx,
		)
		uhi := func() any {
			if alTruthy(pval) {
				return xaAirOptLoopEmit(
					alTail(lm1),
					"lv_uh",
					"i64",
					"l.sar",
					[]any{alHead(lm1), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return lm1
			}
		}()
		return []any{
			[]any{alHead(c1), alHead(c2), alHead(c3), alHead(c4)},
			alHead(limv),
			alHead(ml),
			alHead(uhi),
			alTail(uhi),
		}
	}
}

// Emits a bounds check `uhi < len(v)` for vector/string `v` (length offset `loff`: 3 for pvec, 6 for string): returns
// `(cond . state)`.
func xaAirOptLvChkLen(v any, loff int64, uhi any, ms any, fx any) any {
	ln := xaAirOptLoopEmit(
		ms,
		"lv_ln",
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, v, []any{alSym("imm-i"), loff}},
		fx,
	)
	return xaAirOptLoopEmit(alTail(ln), "lv_bl", "b1", "l.lt", []any{uhi, alHead(ln)}, fx)
}

// Emits the vector IV advance `i_v + w*step` (re-tagged if `pval`): returns `(iv-next . state)`.
func xaAirOptLvStepIv(xv any, iv any, w int64, ms any, fx any) any {
	xn := xaAirOptLoopEmit(
		ms,
		"lv_vn",
		"i64",
		"l.add",
		[]any{xv, []any{alSym("imm-i"), alWrap((w * alVecRef(iv, 5)))}},
		fx,
	)
	if alTruthy(alVecRef(iv, 2)) {
		return xaAirOptLoopEmit(alTail(xn), "lv_vf", "val", "l.fix.word", []any{alHead(xn)}, fx)
	} else {
		return xn
	}
}

// Emits the byte offset `base_off + idx*sc` for vector load/store (`sc` in 1, 4, 8): returns `(off . state)`.
func xaAirOptLvByteOff(xv any, iv any, sc int64, boff int64, ms any, fx any) any {
	if (sc == 8) {
		if alTruthy(alVecRef(iv, 2)) {
			return xaAirOptLoopEmit(ms, "lv_of", "i64", "l.add", []any{xv, []any{alSym("imm-i"), boff}}, fx)
		} else {
			sh := xaAirOptLoopEmit(ms, "lv_sh", "i64", "l.shl", []any{xv, []any{alSym("imm-i"), 3}}, fx)
			return xaAirOptLoopEmit(
				alTail(sh),
				"lv_of",
				"i64",
				"l.add",
				[]any{alHead(sh), []any{alSym("imm-i"), boff}},
				fx,
			)
		}
	} else if (sc == 4) {
		s := func() any { if alTruthy(alVecRef(iv, 2)) { return xaAirOptLoopEmit(ms, "lv_s4", "i64", "l.sar", []any{xv, []any{alSym("imm-i"), 1}}, fx) }; return xaAirOptLoopEmit(ms, "lv_s4", "i64", "l.shl", []any{xv, []any{alSym("imm-i"), 2}}, fx) }()
		return xaAirOptLoopEmit(
			alTail(s),
			"lv_of",
			"i64",
			"l.add",
			[]any{alHead(s), []any{alSym("imm-i"), boff}},
			fx,
		)
	} else {
		u := func() any { if alTruthy(alVecRef(iv, 2)) { return xaAirOptLoopEmit(ms, "lv_vu", "i64", "l.sar", []any{xv, []any{alSym("imm-i"), 3}}, fx) }; return alCons(xv, ms) }()
		return xaAirOptLoopEmit(
			alTail(u),
			"lv_of",
			"i64",
			"l.add",
			[]any{alHead(u), []any{alSym("imm-i"), boff}},
			fx,
		)
	}
}

// Resolves a single-predecessor non-header block parameter `(var vn)` inside `lp` to its unique incoming argument.
func xaAirOptLvFollow1pred(op any, lp any, fx any) any {
	if (!alTruthy(xaAirOptLicmVarP(op))) {
		return op
	} else {
		vn := nth(1, op)
		blocks := alVecRef(fx, 0)
		hit := xaAirOptLvFindBparam(alVecRef(lp, 2), alVecRef(lp, 0), blocks, vn)
		if (hit == nil) {
			return op
		} else {
			arg := xaAirOptLvUniqEdgeArg(alVecRef(lp, 2), blocks, alHead(hit), alTail(hit), nil)
			if ((arg == nil) || alEq(arg, alSym("many"))) {
				return op
			} else {
				return arg
			}
		}
	}
}

// Finds non-header block `(bname . pidx)` defining block param `vn`, or nil.
func xaAirOptLvFindBparam(bids any, h any, blocks any, vn any) any {
	if (bids == nil) {
		return nil
	} else if (alHead(bids) == h) {
		return xaAirOptLvFindBparam(alTail(bids), h, blocks, vn)
	} else {
		blk := alVecRef(blocks, alHead(bids))
		idx := xaAirOptLoopParamIdx(xaAirBlkParams(blk), vn, 0)
		if (idx >= 0) {
			return alCons(xaAirBlkName(blk), idx)
		} else {
			return xaAirOptLvFindBparam(alTail(bids), h, blocks, vn)
		}
	}
}

// Scans block refs in `bids` targeting `bname` and returns the unique `pidx`-th arg, nil if none, or 'many.
func xaAirOptLvUniqEdgeArg(bids any, blocks any, bname any, pidx int64, found any) any {
	if (bids == nil) {
		return found
	} else {
		r := xaAirOptLvUniqRefsArg(xaAirOptLoopBlkRefs(alVecRef(blocks, alHead(bids))), bname, pidx, found)
		if alEq(r, alSym("many")) {
			return alSym("many")
		} else {
			return xaAirOptLvUniqEdgeArg(alTail(bids), blocks, bname, pidx, r)
		}
	}
}

// Scans block refs list for edges targeting `bname` and extracts `pidx`-th arg.
func xaAirOptLvUniqRefsArg(refs any, bname any, pidx int64, found any) any {
	if (refs == nil) {
		return found
	} else {
		rf := alHead(refs)
		if alEqual(nth(1, rf), bname) {
			if (!(found == nil)) {
				return alSym("many")
			} else {
				return xaAirOptLvUniqRefsArg(alTail(refs), bname, pidx, nth(pidx, nth(2, rf)))
			}
		} else {
			return xaAirOptLvUniqRefsArg(alTail(refs), bname, pidx, found)
		}
	}
}

// Matches an `i32-vec` load: untagged `(l.sext i64 (l.loadx i32 ...))` when `tag-p = nil`, or tagged `(l.shl ... 3)`
// when `tag-p = t`. Returns the base vector operand or nil.
func xaAirOptLvI32Load(a any, tagP any, lp any, iv any, fx any) any {
	s := func() any {
		if alTruthy(tagP) {
			if (alEqual(xaAirOptLoopDefOp(a, fx), "l.shl") &&
				alEqual(nth(1, xaAirOptLoopDefArgs(a, fx)), []any{alSym("imm-i"), 3})) {
				return nth(0, xaAirOptLoopDefArgs(a, fx))
			} else {
				return nil
			}
		} else {
			return a
		}
	}()
	if ((!(s == nil)) &&
		alEqual(xaAirOptLoopDefOp(s, fx), "l.sext") &&
		(xaListLen(xaAirOptLoopDefArgs(s, fx)) == 2)) {
		return xaAirOptLvLoadxOp(nth(1, xaAirOptLoopDefArgs(s, fx)), "i32", 4, 11, "i32-vec", lp, iv, fx)
	} else {
		return nil
	}
}

// Matches an `f32-vec` load: `(l.cvt.f64.f32 (l.loadx f32 ...))` or direct `(l.loadx f32 ...)`. Returns base or nil.
func xaAirOptLvF32Load(a any, lp any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(a, fx)
	args := xaAirOptLoopDefArgs(a, fx)
	if (alEqual(op, "l.cvt.f64.f32") && (xaListLen(args) == 1)) {
		return xaAirOptLvLoadxOp(alHead(args), "f32", 4, 11, "f32-vec", lp, iv, fx)
	} else {
		return xaAirOptLvLoadxOp(a, "f32", 4, 11, "f32-vec", lp, iv, fx)
	}
}

// Extracts lane `k` of a `(vec i32 4)` and sign-extends it to `i64`: returns `(i64-op . state)`.
func xaAirOptLvExtI32(vop any, k int64, ms any, fx any) any {
	e := xaAirOptLoopEmit(
		ms,
		"lv_e32",
		"i32",
		"v.extract",
		[]any{[]any{alSym("imm-type"), "i32"}, vop, []any{alSym("imm-i"), k}},
		fx,
	)
	return xaAirOptLoopEmit(
		alTail(e),
		"lv_sx",
		"i64",
		"l.sext",
		[]any{[]any{alSym("imm-type"), "i64"}, alHead(e)},
		fx,
	)
}

// Reduces all 4 lanes of a `(vec i32 4)` with `l.or` (or `l.add` when `rop = "l.add"`): returns `(i64-op . state)`.
func xaAirOptLvRed4I32(vop any, rop any, ms any, fx any) any {
	e0 := xaAirOptLvExtI32(vop, 0, ms, fx)
	e1 := xaAirOptLvExtI32(vop, 1, alTail(e0), fx)
	e2 := xaAirOptLvExtI32(vop, 2, alTail(e1), fx)
	e3 := xaAirOptLvExtI32(vop, 3, alTail(e2), fx)
	r0 := xaAirOptLoopEmit(alTail(e3), "lv_r0", "i64", rop, []any{alHead(e0), alHead(e1)}, fx)
	r1 := xaAirOptLoopEmit(alTail(r0), "lv_r1", "i64", rop, []any{alHead(e2), alHead(e3)}, fx)
	return xaAirOptLoopEmit(alTail(r1), "lv_r2", "i64", rop, []any{alHead(r0), alHead(r1)}, fx)
}

// Select block `sel-nm` of a dual-width rewrite: `(l.cpu.has (sym avx2-fma))` picks the 256-bit arm `t-nm` or the
// 128-bit arm `f-nm`; marked `lv-avx2` for xa-air-opt-lv-avx2-strip-fn. Returns (blk . taken).
func xaAirOptLvAvx2Sel(selNm any, tNm any, fNm any, taken any, fx any) any {
	e := xaAirOptLoopEmit(
		xaAirOptLoopMs(taken),
		"lv_hx",
		"b1",
		"l.cpu.has",
		[]any{[]any{alSym("imm-sym"), "avx2-fma"}},
		fx,
	)
	return alCons(xaAirMkBlk(
		-1,
		selNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(e), 0))),
		xaAirMkTerm(
			"br",
			[]any{alHead(e), []any{alSym("blk-ref"), tNm, nil}, []any{alSym("blk-ref"), fNm, nil}},
			nil,
			nil,
		),
		[]any{"lv-avx2"},
	), alVecRef(alTail(e), 1))
}

// Exit block `vz-nm` of a 256-bit arm: `v.zeroupper` (no YMM value is live past the loop), then the original loop
// header `href-nm` with the vector header's own parameters `hvars` (in scope: the header is the only predecessor), so
// any edge copies run after the upper halves are clean.
func xaAirOptLvAvx2Vz(vzNm any, hrefNm any, hvars any) any {
	return xaAirMkBlk(
		-1,
		vzNm,
		nil,
		[]any{xaAirMkInst(nil, "v.zeroupper", nil, nil, nil, nil)},
		xaAirOptLoopJump([]any{alSym("blk-ref"), hrefNm, hvars}),
		nil,
	)
}

// Vector header block `b` (a `br c body exit`) with its exit edge redirected to the argument-free block `vz-nm`.
func xaAirOptLvAvx2Hexit(b any, vzNm any) any {
	ta := xaAirTermArgs(xaAirBlkTerm(b))
	return xaAirMkBlk(
		xaAirBlkId(b),
		xaAirBlkName(b),
		xaAirBlkParams(b),
		xaAirBlkInsts(b),
		xaAirMkTerm("br", []any{nth(0, ta), nth(1, ta), []any{alSym("blk-ref"), vzNm, nil}}, nil, nil),
		xaAirBlkAttrs(b),
	)
}

// Function `fn` (just given a dual-width rewrite) with the `sync` effect bit (128) of its `v.zeroupper` exit added to
// its declared effects, which must cover every effect its instructions use.
func xaAirOptLvAvx2Eff(fn any) any {
	e := xaAirFnEffects(fn)
	return xaAirMkFn(
		xaAirFnName(fn),
		xaAirFnParams(fn),
		xaAirFnRets(fn),
		(func() any { if numberp(e) { return e }; return 0 }() | 128),
		xaAirFnCaps(fn),
		xaAirFnBlocks(fn),
		xaAirFnValtbl(fn),
		xaAirFnValord(fn),
		xaAirFnBlkidx(fn),
		xaAirFnAttrs(fn),
	)
}

// True when AIR-L function `fn` holds a dual-width `lv-avx2` select.
func xaAirOptLvAvx2P(fn any) any {
	blocks := xaAirFnBlocks(fn)
	return alAnd(
		vecp(blocks),
		func() any {
			return xaAirOptLoopAttrAnyP(blocks, 0, alLen(blocks), "lv-avx2")
		},
	)
}

// The blocks `b..nb-1` with every `lv-avx2` select `br c A F` replaced by an unmarked `jump F` (its 128-bit arm)
// keeping its instructions, as a list.
func xaAirOptLvAvx2Unsel(blocks any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		return xaAirOptLvAvx2Unsel(
			blocks,
			alWrap((b + 1)),
			nb,
			alCons(func() any {
				if (alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "lv-avx2")) &&
					(!(term == nil)) &&
					alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
					(xaListLen(targs) == 3)) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirBlkInsts(blk),
						xaAirOptLoopJump(nth(2, targs)),
						nil,
					)
				} else {
					return blk
				}
			}(), acc),
		)
	}
}

// Function `fn` with every dual-width select statically sent to its 128-bit arm: the 256-bit loops become unreachable
// and are removed, and so is the dead CPU test. Run by every backend without 256-bit vectors (AArch64, wasm32) before
// lowering, and by x86-64 when a 256-bit value would not stay in a register. A 256-bit arm still reachable afterwards
// is a compiler error (fail closed).
func xaAirOptLvAvx2StripFn(fn any) any {
	if (!alTruthy(xaAirOptLvAvx2P(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		rw := xaAirOptLvAvx2Names(blocks, 0, nb, map[any]any{})
		f1 := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirListToVec(xaAirOptLvAvx2Unsel(blocks, 0, nb, nil))))
		b1 := xaAirFnBlocks(f1)
		n1 := alLen(b1)
		if alTruthy(xaAirOptLoopAttrAnyP(b1, 0, n1, "lv-avx2")) {
			panic(alCat("loop-opt: AVX2 select not removable in ", alStr(xaAirFnName(fn))))
		} else {
			return xaAirOptRebuildFn(
				f1,
				xaAirListToVec(xaAirOptLoopDceBlks(b1, 0, n1, rw, xaAirPwfUses(b1, 0, n1, map[any]any{}), nil)),
			)
		}
	}
}

// Names of the `lv-avx2` blocks of `b..nb-1` as a set.
func xaAirOptLvAvx2Names(blocks any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, b)), "lv-avx2")) {
		return xaAirOptLvAvx2Names(
			blocks,
			alWrap((b + 1)),
			nb,
			alPut(m, xaAirBlkName(alVecRef(blocks, b)), true),
		)
	} else {
		return xaAirOptLvAvx2Names(blocks, alWrap((b + 1)), nb, m)
	}
}

// Matches an accumulator increment block `iblk`: computes `acc + step` (8 for tagged `val`, 1 for `i64`) and jumps to
// `jname` with that single result. Returns `acc-val-p` (t or nil) or 'no.
func xaAirOptLvBeqIncP(iblk any, jname any, accNm any, accVal any, fx any) any {
	term := xaAirBlkTerm(iblk)
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (!(alTruthy(xaAirOptLvPureBlkP(iblk)) &&
		(!(term == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump") &&
		(xaListLen(args) == 1) &&
		alEqual(nth(1, alHead(args)), jname) &&
		(xaListLen(nth(2, alHead(args))) == 1))) {
		return nil
	} else {
		v := alHead(nth(2, alHead(args)))
		st := xaAirOptLoopPlainStep(v, accNm, accVal, fx)
		return alEqual(st, func() any { if alTruthy(accVal) { return 8 }; return 1 }())
	}
}

// Recognizes a 16-wide byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
func xaAirOptLvMatchBeq(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	bids := alVecRef(lp, 2)
	tbid := alGet(blkidx, nth(1, alVecRef(iv, 6)))
	tblk := func() any { if numberp(tbid) { return alVecRef(blocks, tbid) }; return nil }()
	tterm := func() any { if (tblk == nil) { return nil }; return xaAirBlkTerm(tblk) }()
	targs := func() any { if (tterm == nil) { return nil }; return xaAirTermArgs(tterm) }()
	if ((xaListLen(bids) == 2) && numberp(tbid) && (tbid == alVecRef(lp, 3))) {
		return xaAirOptLvMatchBeqSel(lp, iv, fx, tblk, tterm)
	} else if (!((xaListLen(bids) == 4) &&
		(!(tblk == nil)) &&
		alTruthy(xaAirOptLvPureBlkP(tblk)) &&
		alEqual(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0), alCons(1, 0)) &&
		(!(tterm == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br") &&
		(xaListLen(targs) == 3) &&
		alEqual(xaAirOptLoopDefOp(nth(0, targs), fx), "l.eq"))) {
		return nil
	} else {
		eqa := xaAirOptLoopDefArgs(nth(0, targs), fx)
		b0 := xaAirOptLvByteOp(nth(0, eqa), "u8-vec", 11, lp, iv, fx)
		b1 := func() any { if (b0 == nil) { return xaAirOptLvByteOp(nth(0, eqa), "string", 14, lp, iv, fx) }; return nil }()
		b2 := func() any { if ((b0 == nil) && (b1 == nil)) { return xaAirOptLvByteOp(nth(1, eqa), "u8-vec", 11, lp, iv, fx) }; return nil }()
		b3 := func() any { if ((b0 == nil) && (b1 == nil) && (b2 == nil)) { return xaAirOptLvByteOp(nth(1, eqa), "string", 14, lp, iv, fx) }; return nil }()
		bt := func() any {
			if (!(b0 == nil)) {
				return b0
			} else if (!(b1 == nil)) {
				return b1
			} else if (!(b2 == nil)) {
				return b2
			} else {
				return b3
			}
		}()
		strP := ((!(b1 == nil)) || (!(b3 == nil)))
		tgt := func() any { if ((!(b0 == nil)) || (!(b1 == nil))) { return nth(1, eqa) }; return nth(0, eqa) }()
		inm := nth(1, nth(1, targs))
		jnm := nth(1, nth(2, targs))
		jargs := nth(2, nth(2, targs))
		ibid := alGet(blkidx, inm)
		jbid := alGet(blkidx, jnm)
		jblk := func() any { if numberp(jbid) { return alVecRef(blocks, jbid) }; return nil }()
		jps := func() any { if (jblk == nil) { return nil }; return xaAirBlkParams(jblk) }()
		hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
		if (!((!(bt == nil)) &&
			alTruthy(xaAirOptLoopInvI64P(tgt, lp, fx)) &&
			numberp(ibid) &&
			numberp(jbid) &&
			(jbid == alVecRef(lp, 3)) &&
			(xaListLen(jps) == 1) &&
			(alLen(xaAirBlkInsts(jblk)) == 0) &&
			(xaListLen(jargs) == 1) &&
			alTruthy(xaAirOptLicmVarP(alHead(jargs))))) {
			return nil
		} else {
			anm := nth(1, alHead(jargs))
			aidx := xaAirOptLoopParamIdx(hps, anm, 0)
			aty := func() any { if (aidx >= 0) { return nth(1, nth(aidx, hps)) }; return nil }()
			aval := alEqual(aty, "val")
			if ((aidx >= 0) &&
				(!(aidx == alVecRef(iv, 0))) &&
				(alEqual(aty, "i64") || (alTruthy(aval) && alTruthy(xaAirOptLoopFixParamP(anm, lp, fx)))) &&
				alEqual(nth(aidx, alVecRef(lp, 6)), []any{alSym("var"), nth(0, alHead(jps))}) &&
				alTruthy(xaAirOptLvOtherInvP(hps, 0, alVecRef(iv, 0), []any{aidx}, lp, fx)) &&
				alTruthy(xaAirOptLvBeqIncP(alVecRef(blocks, ibid), jnm, anm, aval, fx))) {
				return []any{
					alHead(bt),
					tgt,
					alTail(bt),
					func() any { if alTruthy(strP) { return 14 }; return 11 }(),
					func() any { if alTruthy(strP) { return 6 }; return 3 }(),
					aidx,
					aval,
				}
			} else {
				return nil
			}
		}
	}
}

// Emits the 16-wide `v16i8` byte-equal-count loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
func xaAirOptLvEmitBeq(fn any, fx any, lp any, iv any, spec any) any {
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	am := alVecRef(dk, 2)
	pr := xaAirOptLvPreRange(lp, iv, fx, dk, 16)
	msrc := func() any { if (pr == nil) { return nil }; return xaAirOptLoopMat(alVecRef(spec, 0), lp, fx, am, alVecRef(pr, 4), 0) }()
	mtgt := func() any { if (msrc == nil) { return nil }; return xaAirOptLoopMat(alVecRef(spec, 1), lp, fx, am, alTail(msrc), 0) }()
	if (mtgt == nil) {
		return nil
	} else {
		tlow := func() any {
			if alTruthy(alVecRef(spec, 2)) {
				return xaAirOptLoopEmit(
					alTail(mtgt),
					"lv_tl",
					"i64",
					"l.and",
					[]any{alHead(mtgt), []any{alSym("imm-i"), 7}},
					fx,
				)
			} else {
				return alCons(nil, alTail(mtgt))
			}
		}()
		ctag := func() any {
			if alTruthy(alVecRef(spec, 2)) {
				return xaAirOptLoopEmit(
					alTail(tlow),
					"lv_tf",
					"b1",
					"l.eq",
					[]any{alHead(tlow), []any{alSym("imm-i"), 0}},
					fx,
				)
			} else {
				return alCons(nil, alTail(tlow))
			}
		}()
		tgu := func() any {
			if alTruthy(alVecRef(spec, 2)) {
				return xaAirOptLoopEmit(
					alTail(ctag),
					"lv_tu",
					"i64",
					"l.sar",
					[]any{alHead(mtgt), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return mtgt
			}
		}()
		ct := xaAirOptLoopEmit(
			alTail(tgu),
			"lv_tb",
			"b1",
			"l.ult",
			[]any{alHead(tgu), []any{alSym("imm-i"), 256}},
			fx,
		)
		cl := xaAirOptLvChkLen(alHead(msrc), alVecRef(spec, 4), alVecRef(pr, 3), alTail(ct), fx)
		vt := xaAirOptLoopEmit(
			alTail(cl),
			"lv_vt",
			[]any{alSym("vec"), "i8", 16},
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), []any{alSym("vec"), "i8", 16}}, alHead(tgu)},
			fx,
		)
		cs0 := alCons(alHead(ct), alCons(alHead(cl), alVecRef(pr, 0)))
		cs := func() any { if alTruthy(alVecRef(spec, 2)) { return alCons(alHead(ctag), cs0) }; return cs0 }()
		all := xaAirOptLoopAll(cs, alTail(vt), fx)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), alVecRef(alTail(all), 1))
		vh := xaAirOptLvMkVhdr(
			lp,
			iv,
			fx,
			alVecRef(pr, 1),
			nil,
			vbNm,
			nil,
			alPut(alVecRef(alTail(all), 1), vbNm, true),
		)
		vbody := xaAirOptLvBeqBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(4, vh),
			alHead(msrc),
			alHead(vt),
			iv,
			spec,
			fx,
			nth(5, vh),
		)
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), dps},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		dblk := xaAirOptLoopDispBlk(dk, alTail(all), dterm)
		return alCons(xaAirOptLoopAssemble(fn, fx, lp, map[any]any{}, []any{dblk, nth(0, vh), vbody}, alVecRef(dk, 0)), nth(1, vh))
	}
}

// Builds the 16-wide `v16i8` loop body block for byte-equal-count.
func xaAirOptLvBeqBody(vbNm any, vhNm any, hvars any, xv any, msrc any, vt any, iv any, spec any, fx any, taken any) any {
	ms0 := xaAirOptLoopMs(taken)
	u := func() any { if alTruthy(alVecRef(iv, 2)) { return xaAirOptLoopEmit(ms0, "lv_vu", "i64", "l.sar", []any{xv, []any{alSym("imm-i"), 3}}, fx) }; return alCons(xv, ms0) }()
	off := xaAirOptLoopEmit(
		alTail(u),
		"lv_vo",
		"i64",
		"l.add",
		[]any{alHead(u), []any{alSym("imm-i"), alVecRef(spec, 3)}},
		fx,
	)
	ld := xaAirOptLoopEmit(
		alTail(off),
		"lv_vl",
		[]any{alSym("vec"), "i8", 16},
		"v.load",
		[]any{[]any{alSym("imm-type"), []any{alSym("vec"), "i8", 16}}, msrc, alHead(off)},
		fx,
	)
	eq := xaAirOptLoopEmit(
		alTail(ld),
		"lv_ve",
		[]any{alSym("vec"), "i8", 16},
		"v.cmpeq",
		[]any{alHead(ld), vt},
		fx,
	)
	mk := xaAirOptLoopEmit(
		alTail(eq),
		"lv_vm",
		"i64",
		"v.movemask",
		[]any{[]any{alSym("imm-type"), []any{alSym("vec"), "i8", 16}}, alHead(eq)},
		fx,
	)
	pc := xaAirOptLoopEmit(alTail(mk), "lv_vp", "i64", "l.popcnt", []any{alHead(mk)}, fx)
	aidx := alVecRef(spec, 5)
	av := nth(aidx, hvars)
	an := func() any {
		if alTruthy(alVecRef(spec, 6)) {
			p8 := xaAirOptLoopEmit(
				alTail(pc),
				"lv_p8",
				"i64",
				"l.shl",
				[]any{alHead(pc), []any{alSym("imm-i"), 3}},
				fx,
			)
			ab := xaAirOptLoopEmit(alTail(p8), "lv_ab", "i64", "l.val.bits", []any{av}, fx)
			as := xaAirOptLoopEmit(alTail(ab), "lv_as", "i64", "l.add", []any{alHead(ab), alHead(p8)}, fx)
			return xaAirOptLoopEmit(alTail(as), "lv_af", "val", "l.fix.word", []any{alHead(as)}, fx)
		} else {
			return xaAirOptLoopEmit(alTail(pc), "lv_as", "i64", "l.add", []any{av, alHead(pc)}, fx)
		}
	}()
	in := xaAirOptLvStepIv(xv, iv, 16, alTail(an), fx)
	args1 := xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil)
	args2 := xaAirOptLvSetNth(args1, aidx, alHead(an), 0, nil)
	return xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), vhNm, args2}),
		nil,
	)
}

// Maps scalar `i64` reduction op to its SIMD vector op, or nil.
func xaAirOptLvRedVop(op any) any {
	if alEqual(op, "l.add") {
		return "v.add"
	} else if alEqual(op, "l.xor") {
		return "v.xor"
	} else if alEqual(op, "l.and") {
		return "v.and"
	} else if alEqual(op, "l.or") {
		return "v.or"
	} else {
		return nil
	}
}

// Matches `acc OP elem` (or `elem OP acc`) for a direct reduction where `elem` is either `ld` (`i64`) or `(l.shl ld
// 3)` (tagged `val`): returns `(rop src acc-idx acc-val)` or nil.
func xaAirOptLvMatchRedDirect(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	bids := alVecRef(lp, 2)
	tbid := alGet(alVecRef(fx, 1), nth(1, alVecRef(iv, 6)))
	tblk := func() any { if numberp(tbid) { return alVecRef(blocks, tbid) }; return nil }()
	hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
	if (!((xaListLen(bids) == 2) &&
		numberp(tbid) &&
		(tbid == alVecRef(lp, 3)) &&
		alTruthy(xaAirOptLvPureBlkP(tblk)) &&
		alEqual(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0), alCons(1, 0)))) {
		return nil
	} else {
		return xaAirOptLvFindRedParam(hps, 0, lp, iv, fx, nil)
	}
}

// Finds the unique non-IV varying header parameter that reduces an `i64-vec` load via `add`/`xor`/`and`/`or`.
func xaAirOptLvFindRedParam(hps any, k int64, lp any, iv any, fx any, chk61Src any) any {
	if (hps == nil) {
		return nil
	} else {
		p := alHead(hps)
		pn := nth(0, p)
		pty := nth(1, p)
		la := nth(k, alVecRef(lp, 6))
		if ((k == alVecRef(iv, 0)) || alEqual(la, []any{alSym("var"), pn})) {
			return xaAirOptLvFindRedParam(alTail(hps), alWrap((k + 1)), lp, iv, fx, chk61Src)
		} else {
			aval := alEqual(pty, "val")
			w := func() any {
				if (alTruthy(aval) && alEqual(xaAirOptLoopDefOp(la, fx), "l.fix.word")) {
					return alHead(xaAirOptLoopDefArgs(la, fx))
				} else if alEqual(pty, "i64") {
					return la
				} else {
					return nil
				}
			}()
			rop := func() any { if (w == nil) { return nil }; return xaAirOptLoopDefOp(w, fx) }()
			wa := func() any { if (rop == nil) { return nil }; return xaAirOptLoopDefArgs(w, fx) }()
			hps0 := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
			if (!((!(xaAirOptLvRedVop(rop) == nil)) &&
				(xaListLen(wa) == 2) &&
				((!alTruthy(aval)) || alTruthy(xaAirOptLoopFixParamP(pn, lp, fx))) &&
				alTruthy(xaAirOptLvOtherInvP(hps0, 0, alVecRef(iv, 0), []any{k}, lp, fx)))) {
				return nil
			} else {
				a0 := nth(0, wa)
				a1 := nth(1, wa)
				o0 := xaAirOptLoopXP(a0, pn, aval, fx)
				o1 := xaAirOptLoopXP(a1, pn, aval, fx)
				eop := func() any {
					if alTruthy(o0) {
						return a1
					} else if alTruthy(o1) {
						return a0
					} else {
						return nil
					}
				}()
				if (eop == nil) {
					return nil
				} else if (!(chk61Src == nil)) {
					if (alTruthy(aval) && alEqual(eop, nth(1, chk61Src))) {
						return []any{nth(0, chk61Src), rop, k, aval, true}
					} else {
						return nil
					}
				} else {
					el := func() any {
						if alTruthy(aval) {
							if (alEqual(xaAirOptLoopDefOp(eop, fx), "l.shl") &&
								alEqual(nth(1, xaAirOptLoopDefArgs(eop, fx)), []any{alSym("imm-i"), 3})) {
								return nth(0, xaAirOptLoopDefArgs(eop, fx))
							} else {
								return nil
							}
						} else {
							return eop
						}
					}()
					src := func() any { if (el == nil) { return nil }; return xaAirOptLvLoadxOp(el, "i64", 8, 11, "i64-vec", lp, iv, fx) }()
					if (src == nil) {
						return nil
					} else {
						return []any{src, rop, k, aval, nil}
					}
				}
			}
		}
	}
}

// True when `cond-op` is `(l.eq (l.and rvar 7) 0)` (fixnum low-tag check).
func xaAirOptLvFixTagCondP(condOp any, rvar any, fx any) any {
	if (!(alEqual(xaAirOptLoopDefOp(condOp, fx), "l.eq"))) {
		return nil
	} else {
		ea := xaAirOptLoopDefArgs(condOp, fx)
		m := func() any {
			if alEqual(nth(1, ea), []any{alSym("imm-i"), 0}) {
				return nth(0, ea)
			} else if alEqual(nth(0, ea), []any{alSym("imm-i"), 0}) {
				return nth(1, ea)
			} else {
				return nil
			}
		}()
		ma := func() any { if ((!(m == nil)) && alEqual(xaAirOptLoopDefOp(m, fx), "l.and")) { return xaAirOptLoopDefArgs(m, fx) }; return nil }()
		return ((!(ma == nil)) &&
			((alEqual(nth(0, ma), rvar) && alEqual(nth(1, ma), []any{alSym("imm-i"), 7})) ||
				(alEqual(nth(1, ma), rvar) && alEqual(nth(0, ma), []any{alSym("imm-i"), 7}))))
	}
}

// Parses the 61-bit fixnum range branch `targs` of an `i64-vec-ref` load block: either the `l.mul.ovf ld 8` form
// (`(br ov cold ok)`) or the `l.eq (l.sar (l.shl ld 3) 3) ld` form (`(br ok ok cold)`). Returns `(src sh-op okb slb)`
// or nil.
func xaAirOptLvChk61Branch(targs any, lp any, iv any, fx any) any {
	blkidx := alVecRef(fx, 1)
	c := nth(0, targs)
	cop := xaAirOptLoopDefOp(c, fx)
	if alEqual(cop, "l.mul.ovf") {
		cins := xaAirOptLoopDef(nth(1, c), fx)
		ca := func() any { if (cins == nil) { return nil }; return xaAirInstArgs(cins) }()
		ds := func() any { if (cins == nil) { return nil }; return xaAirInstDsts(cins) }()
		ldOp := func() any {
			if ((xaListLen(ca) == 2) &&
				(xaListLen(ds) == 2) &&
				alEqual(nth(0, nth(1, ds)), nth(1, c)) &&
				alEqual(xaAirOptLoopImm(nth(1, ca)), 8)) {
				return nth(0, ca)
			} else {
				return nil
			}
		}()
		src := func() any { if (ldOp == nil) { return nil }; return xaAirOptLvLoadxOp(ldOp, "i64", 8, 11, "i64-vec", lp, iv, fx) }()
		if (src == nil) {
			return nil
		} else {
			return []any{
				src,
				[]any{alSym("var"), nth(0, nth(0, ds))},
				alGet(blkidx, nth(1, nth(2, targs))),
				alGet(blkidx, nth(1, nth(1, targs))),
			}
		}
	} else if alEqual(cop, "l.eq") {
		eqa := xaAirOptLoopDefArgs(c, fx)
		sarOp := nth(0, eqa)
		ldOp := nth(1, eqa)
		shOp := func() any {
			if (alEqual(xaAirOptLoopDefOp(sarOp, fx), "l.sar") &&
				alEqual(nth(1, xaAirOptLoopDefArgs(sarOp, fx)), []any{alSym("imm-i"), 3})) {
				return nth(0, xaAirOptLoopDefArgs(sarOp, fx))
			} else {
				return nil
			}
		}()
		src := func() any {
			if ((!(shOp == nil)) &&
				alEqual(xaAirOptLoopDefOp(shOp, fx), "l.shl") &&
				alEqual(nth(1, xaAirOptLoopDefArgs(shOp, fx)), []any{alSym("imm-i"), 3}) &&
				alEqual(nth(0, xaAirOptLoopDefArgs(shOp, fx)), ldOp)) {
				return xaAirOptLvLoadxOp(ldOp, "i64", 8, 11, "i64-vec", lp, iv, fx)
			} else {
				return nil
			}
		}()
		if (src == nil) {
			return nil
		} else {
			return []any{src, shOp, alGet(blkidx, nth(1, nth(1, targs))), alGet(blkidx, nth(1, nth(2, targs)))}
		}
	} else {
		return nil
	}
}

// Recognizes a user-level `i64-vec-ref` reduction with the 61-bit fixnum check (either the 6-block returning-call
// form `lb_3`/`lb_0`/`lb_1`/`lb_4`/`lb_5` or the 3-block direct-trap form): returns `#(src rop acc-idx t t)` or nil.
func xaAirOptLvMatchRedChk61(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	nb := xaListLen(alVecRef(lp, 2))
	tbid := alGet(blkidx, nth(1, alVecRef(iv, 6)))
	tblk := func() any { if numberp(tbid) { return alVecRef(blocks, tbid) }; return nil }()
	tterm := func() any { if (tblk == nil) { return nil }; return xaAirBlkTerm(tblk) }()
	targs := func() any { if (tterm == nil) { return nil }; return xaAirTermArgs(tterm) }()
	br61 := func() any {
		if (((nb == 6) || (nb == 3)) &&
			(!(tblk == nil)) &&
			alTruthy(xaAirOptLvNoncoldPureP(alVecRef(lp, 2), blocks)) &&
			alEqual(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0), alCons(1, 0)) &&
			(!(tterm == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br")) {
			return xaAirOptLvChk61Branch(targs, lp, iv, fx)
		} else {
			return nil
		}
	}()
	if (br61 == nil) {
		return nil
	} else {
		src := nth(0, br61)
		shOp := nth(1, br61)
		okb := nth(2, br61)
		slb := nth(3, br61)
		lbid := alVecRef(lp, 3)
		lblk := alVecRef(blocks, lbid)
		if (!((!(src == nil)) &&
			numberp(okb) &&
			numberp(slb) &&
			alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, slb)), "cold")))) {
			return nil
		} else if ((nb == 3) && (okb == lbid) && alTruthy(xaAirOptLvTrapBlkP(slb, blocks))) {
			return xaAirOptLvFindRedParam(
				xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0))),
				0,
				lp,
				iv,
				fx,
				[]any{src, shOp},
			)
		} else if (!(nb == 6)) {
			return nil
		} else {
			okt := xaAirBlkTerm(alVecRef(blocks, okb))
			okRef := func() any {
				if ((!(okt == nil)) &&
					alEqual(xaAirOptLicmOpstr(xaAirTermOp(okt)), "jump") &&
					(xaListLen(xaAirTermArgs(okt)) == 1)) {
					return alHead(xaAirTermArgs(okt))
				} else {
					return nil
				}
			}()
			okArg := func() any { if ((!(okRef == nil)) && (xaListLen(nth(2, okRef)) == 1)) { return alHead(nth(2, okRef)) }; return nil }()
			okBoxP := ((!(okArg == nil)) &&
				alEqual(xaAirOptLoopDefOp(okArg, fx), "l.fix.word") &&
				alEqual(xaAirOptLoopDefArgs(okArg, fx), []any{shOp}))
			jbid := func() any { if alTruthy(okBoxP) { return alGet(blkidx, nth(1, okRef)) }; return nil }()
			jblk := func() any { if numberp(jbid) { return alVecRef(blocks, jbid) }; return nil }()
			jps := func() any { if (jblk == nil) { return nil }; return xaAirBlkParams(jblk) }()
			jterm := func() any { if (jblk == nil) { return nil }; return xaAirBlkTerm(jblk) }()
			jargs := func() any { if (jterm == nil) { return nil }; return xaAirTermArgs(jterm) }()
			if (!((!(jblk == nil)) &&
				(xaListLen(jps) == 1) &&
				(!(jterm == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(jterm)), "br") &&
				alEqual(nth(1, nth(1, jargs)), xaAirBlkName(lblk)) &&
				alTruthy(xaAirOptLvTrapBlkP(alGet(blkidx, nth(1, nth(2, jargs))), blocks)))) {
				return nil
			} else {
				rvar := xaAirOptLvFindValBits(xaAirBlkInsts(jblk), 0, alLen(xaAirBlkInsts(jblk)), nth(0, alHead(jps)))
				if ((rvar == nil) || (!(alTruthy(xaAirOptLvFixTagCondP(nth(0, jargs), rvar, fx))))) {
					return nil
				} else {
					return xaAirOptLvFindRedParam(
						xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0))),
						0,
						lp,
						iv,
						fx,
						[]any{src, rvar},
					)
				}
			}
		}
	}
}

// True when block id `bid` is a cold trap block (single `trap` terminator, no instructions).
func xaAirOptLvTrapBlkP(bid any, blocks any) any {
	if (!numberp(bid)) {
		return nil
	} else {
		blk := alVecRef(blocks, bid)
		term := xaAirBlkTerm(blk)
		return ((alLen(xaAirBlkInsts(blk)) == 0) &&
			(!(term == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "trap"))
	}
}

// Finds `(l.val.bits vn)`.
func xaAirOptLvFindValBits(insts any, i int64, n int64, vn any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.val.bits") &&
			alEqual(alHead(xaAirInstArgs(ins)), []any{alSym("var"), vn})) {
			return []any{alSym("var"), nth(0, alHead(xaAirInstDsts(ins)))}
		} else {
			return xaAirOptLvFindValBits(insts, alWrap((i + 1)), n, vn)
		}
	}
}

// Emits the 2-wide `v2i64` integer reduction loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
func xaAirOptLvEmitI64Red(fn any, fx any, lp any, iv any, spec any) any {
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	am := alVecRef(dk, 2)
	pr := xaAirOptLvPreRange(lp, iv, fx, dk, 2)
	msrc := func() any { if (pr == nil) { return nil }; return xaAirOptLoopMat(alVecRef(spec, 0), lp, fx, am, alVecRef(pr, 4), 0) }()
	if (msrc == nil) {
		return nil
	} else {
		cl := xaAirOptLvChkLen(alHead(msrc), 3, alVecRef(pr, 3), alTail(msrc), fx)
		rop := alVecRef(spec, 1)
		chk61 := alVecRef(spec, 4)
		idv := func() any { if alEqual(rop, "l.and") { return -1 }; return 0 }()
		vid := xaAirOptLoopEmit(
			alTail(cl),
			"lv_vi",
			[]any{alSym("vec"), "i64", 2},
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), []any{alSym("vec"), "i64", 2}}, []any{alSym("imm-i"), idv}},
			fx,
		)
		vb := func() any {
			if alTruthy(chk61) {
				return xaAirOptLoopEmit(
					alTail(vid),
					"lv_vb",
					[]any{alSym("vec"), "i64", 2},
					"v.broadcast",
					[]any{
						[]any{alSym("imm-type"), []any{alSym("vec"), "i64", 2}},
						[]any{alSym("imm-i"), 1152921504606846976},
					},
					fx,
				)
			} else {
				return alCons(nil, alTail(vid))
			}
		}()
		vz := func() any {
			if alTruthy(chk61) {
				return xaAirOptLoopEmit(
					alTail(vb),
					"lv_vz",
					[]any{alSym("vec"), "i64", 2},
					"v.broadcast",
					[]any{[]any{alSym("imm-type"), []any{alSym("vec"), "i64", 2}}, []any{alSym("imm-i"), 0}},
					fx,
				)
			} else {
				return alCons(nil, alTail(vb))
			}
		}()
		all := xaAirOptLoopAll(alCons(alHead(cl), alVecRef(pr, 0)), alTail(vz), fx)
		tk0 := alVecRef(alTail(all), 1)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), tk0)
		veNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_ve", 0, alVecRef(fx, 1), alPut(tk0, vbNm, true))
		vaNm := xaAirOptLicmFresh("lv_va", "_", 0, alVecRef(fx, 2), alPut(alPut(tk0, vbNm, true), veNm, true))
		voNm := func() any {
			if alTruthy(chk61) {
				return xaAirOptLicmFresh(
					"lv_vo",
					"_",
					0,
					alVecRef(fx, 2),
					alPut(alPut(alPut(tk0, vbNm, true), veNm, true), vaNm, true),
				)
			} else {
				return nil
			}
		}()
		eps := func() any { if alTruthy(chk61) { return []any{[]any{vaNm, []any{alSym("vec"), "i64", 2}}, []any{voNm, []any{alSym("vec"), "i64", 2}}} }; return []any{[]any{vaNm, []any{alSym("vec"), "i64", 2}}} }()
		tk1 := func() any { if alTruthy(chk61) { return alPut(alPut(alPut(alPut(tk0, vbNm, true), veNm, true), vaNm, true), voNm, true) }; return alPut(alPut(alPut(tk0, vbNm, true), veNm, true), vaNm, true) }()
		vh := xaAirOptLvMkVhdr(lp, iv, fx, alVecRef(pr, 1), eps, vbNm, veNm, tk1)
		vbody := xaAirOptLvI64RedBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(3, vh),
			nth(4, vh),
			alHead(msrc),
			alHead(vb),
			iv,
			spec,
			fx,
			nth(5, vh),
		)
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		vexit := xaAirOptLvI64RedExit(veNm, lp, nth(2, vh), nth(3, vh), dps, iv, spec, fx, alTail(vbody))
		initE := func() any { if alTruthy(chk61) { return []any{alHead(vid), alHead(vz)} }; return []any{alHead(vid)} }()
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), append(dps, initE)},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		dblk := xaAirOptLoopDispBlk(dk, alTail(all), dterm)
		return alCons(xaAirOptLoopAssemble(
			fn,
			fx,
			lp,
			map[any]any{},
			[]any{dblk, nth(0, vh), alHead(vbody), vexit},
			alVecRef(dk, 0),
		), nth(1, vh))
	}
}

// Builds the 2-wide `v2i64` loop body block for `i64-vec` reduction: returns `(blk . taken)`.
func xaAirOptLvI64RedBody(vbNm any, vhNm any, hvars any, evars any, xv any, msrc any, vbias any, iv any, spec any, fx any, taken any) any {
	ms0 := xaAirOptLoopMs(taken)
	boff := func() any {
		if alTruthy(alVecRef(iv, 2)) {
			return xaAirOptLoopEmit(ms0, "lv_of", "i64", "l.add", []any{xv, []any{alSym("imm-i"), 11}}, fx)
		} else {
			sh := xaAirOptLoopEmit(ms0, "lv_sh", "i64", "l.shl", []any{xv, []any{alSym("imm-i"), 3}}, fx)
			return xaAirOptLoopEmit(
				alTail(sh),
				"lv_of",
				"i64",
				"l.add",
				[]any{alHead(sh), []any{alSym("imm-i"), 11}},
				fx,
			)
		}
	}()
	ld := xaAirOptLoopEmit(
		alTail(boff),
		"lv_ld",
		[]any{alSym("vec"), "i64", 2},
		"v.load",
		[]any{[]any{alSym("imm-type"), []any{alSym("vec"), "i64", 2}}, msrc, alHead(boff)},
		fx,
	)
	vop := xaAirOptLvRedVop(alVecRef(spec, 1))
	va2 := xaAirOptLoopEmit(
		alTail(ld),
		"lv_va",
		[]any{alSym("vec"), "i64", 2},
		vop,
		[]any{nth(0, evars), alHead(ld)},
		fx,
	)
	vo2 := func() any {
		if alTruthy(alVecRef(spec, 4)) {
			bt := xaAirOptLoopEmit(
				alTail(va2),
				"lv_bt",
				[]any{alSym("vec"), "i64", 2},
				"v.add",
				[]any{alHead(ld), vbias},
				fx,
			)
			return xaAirOptLoopEmit(
				alTail(bt),
				"lv_vo",
				[]any{alSym("vec"), "i64", 2},
				"v.or",
				[]any{nth(1, evars), alHead(bt)},
				fx,
			)
		} else {
			return alCons(nil, alTail(va2))
		}
	}()
	in := xaAirOptLvStepIv(xv, iv, 2, alTail(vo2), fx)
	args1 := xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil)
	eargs := func() any { if alTruthy(alVecRef(spec, 4)) { return []any{alHead(va2), alHead(vo2)} }; return []any{alHead(va2)} }()
	blk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), vhNm, append(args1, eargs)}),
		nil,
	)
	return alCons(blk, alVecRef(alTail(in), 1))
}

// Builds the `v2i64` horizontal reduction + optional 61-bit trap-check exit block jumping to scalar `H`.
func xaAirOptLvI64RedExit(veNm any, lp any, hvars any, evars any, dps any, iv any, spec any, fx any, taken any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, taken)
	eps0 := xaAirOptLoopRenParams(hps, alHead(r), nil)
	hvs := xaAirOptLoopParamVars(eps0, nil)
	vaN := xaAirOptLicmFresh("lv_ea", "_", 0, alVecRef(fx, 2), alTail(r))
	tk1 := alPut(alTail(r), vaN, true)
	voN := func() any { if alTruthy(alVecRef(spec, 4)) { return xaAirOptLicmFresh("lv_eo", "_", 0, alVecRef(fx, 2), tk1) }; return nil }()
	tk2 := func() any { if alTruthy(alVecRef(spec, 4)) { return alPut(tk1, voN, true) }; return tk1 }()
	epx := func() any { if alTruthy(alVecRef(spec, 4)) { return []any{[]any{vaN, []any{alSym("vec"), "i64", 2}}, []any{voN, []any{alSym("vec"), "i64", 2}}} }; return []any{[]any{vaN, []any{alSym("vec"), "i64", 2}}} }()
	ms0 := xaAirOptLoopMs(tk2)
	rop := alVecRef(spec, 1)
	e0 := xaAirOptLoopEmit(
		ms0,
		"lv_e0",
		"i64",
		"v.extract",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), vaN}, []any{alSym("imm-i"), 0}},
		fx,
	)
	e1 := xaAirOptLoopEmit(
		alTail(e0),
		"lv_e1",
		"i64",
		"v.extract",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), vaN}, []any{alSym("imm-i"), 1}},
		fx,
	)
	rd := xaAirOptLoopEmit(alTail(e1), "lv_rd", "i64", rop, []any{alHead(e0), alHead(e1)}, fx)
	aidx := alVecRef(spec, 2)
	av := nth(aidx, hvs)
	comb := func() any {
		if alTruthy(alVecRef(spec, 3)) {
			r8 := xaAirOptLoopEmit(
				alTail(rd),
				"lv_r8",
				"i64",
				"l.shl",
				[]any{alHead(rd), []any{alSym("imm-i"), 3}},
				fx,
			)
			ab := xaAirOptLoopEmit(alTail(r8), "lv_ab", "i64", "l.val.bits", []any{av}, fx)
			ac := xaAirOptLoopEmit(alTail(ab), "lv_ac", "i64", rop, []any{alHead(ab), alHead(r8)}, fx)
			return xaAirOptLoopEmit(alTail(ac), "lv_af", "val", "l.fix.word", []any{alHead(ac)}, fx)
		} else {
			return xaAirOptLoopEmit(alTail(rd), "lv_ac", "i64", rop, []any{av, alHead(rd)}, fx)
		}
	}()
	remArgs := xaAirOptLvSetNth(hvs, aidx, alHead(comb), 0, nil)
	if (!(alTruthy(alVecRef(spec, 4)))) {
		return xaAirMkBlk(
			-1,
			veNm,
			append(eps0, epx),
			xaAirListToVec(reverse(alVecRef(alTail(comb), 0))),
			xaAirOptLoopJump([]any{alSym("blk-ref"), alVecRef(lp, 5), remArgs}),
			nil,
		)
	} else {
		o0 := xaAirOptLoopEmit(
			alTail(comb),
			"lv_o0",
			"i64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), voN}, []any{alSym("imm-i"), 0}},
			fx,
		)
		o1 := xaAirOptLoopEmit(
			alTail(o0),
			"lv_o1",
			"i64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), voN}, []any{alSym("imm-i"), 1}},
			fx,
		)
		oo := xaAirOptLoopEmit(alTail(o1), "lv_oo", "i64", "l.or", []any{alHead(o0), alHead(o1)}, fx)
		om := xaAirOptLoopEmit(
			alTail(oo),
			"lv_om",
			"i64",
			"l.and",
			[]any{alHead(oo), []any{alSym("imm-i"), -2305843009213693952}},
			fx,
		)
		ok := xaAirOptLoopEmit(
			alTail(om),
			"lv_ok",
			"b1",
			"l.eq",
			[]any{alHead(om), []any{alSym("imm-i"), 0}},
			fx,
		)
		return xaAirMkBlk(
			-1,
			veNm,
			append(eps0, epx),
			xaAirListToVec(reverse(alVecRef(alTail(ok), 0))),
			xaAirMkTerm(
				"br",
				[]any{
					alHead(ok),
					[]any{alSym("blk-ref"), alVecRef(lp, 5), remArgs},
					[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
				},
				nil,
				nil,
			),
			nil,
		)
	}
}

// Maps scalar elementwise op to SIMD op for element type `ety`, or nil. `f64` lanes also map `l.fdiv` / `l.fsqrt` to
// `v.div` / `v.sqrt` (`divpd`/`sqrtpd`, `fdiv`/`fsqrt` .2d, `f64x2.div`/`.sqrt`), each lane exactly the scalar op.
func xaAirOptLvMapVop(op any, ety any) any {
	if (alEqual(ety, "f64") && alEqual(op, "l.fdiv")) {
		return "v.div"
	} else if (alEqual(ety, "f64") && alEqual(op, "l.fsqrt")) {
		return "v.sqrt"
	} else if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
		if alEqual(op, "l.fadd") {
			return "v.add"
		} else if alEqual(op, "l.fsub") {
			return "v.sub"
		} else if alEqual(op, "l.fmul") {
			return "v.mul"
		} else if alEqual(op, "l.fmin") {
			return "v.min"
		} else if alEqual(op, "l.fmax") {
			return "v.max"
		} else if alEqual(op, "l.fma") {
			return "v.fma"
		} else {
			return nil
		}
	} else if alEqual(ety, "i64") {
		if alEqual(op, "l.add") {
			return "v.add"
		} else if alEqual(op, "l.sub") {
			return "v.sub"
		} else if alEqual(op, "l.xor") {
			return "v.xor"
		} else if alEqual(op, "l.and") {
			return "v.and"
		} else if alEqual(op, "l.or") {
			return "v.or"
		} else {
			return nil
		}
	} else if alEqual(ety, "i32") {
		if alEqual(op, "l.add") {
			return "v.add"
		} else if alEqual(op, "l.sub") {
			return "v.sub"
		} else if alEqual(op, "l.mul") {
			return "v.mul"
		} else if alEqual(op, "l.xor") {
			return "v.xor"
		} else if alEqual(op, "l.and") {
			return "v.and"
		} else if alEqual(op, "l.or") {
			return "v.or"
		} else {
			return nil
		}
	} else if alEqual(ety, "i8") {
		if alEqual(op, "l.xor") {
			return "v.xor"
		} else if alEqual(op, "l.and") {
			return "v.and"
		} else if alEqual(op, "l.or") {
			return "v.or"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Matches one leaf of an elementwise map expression: `('vec base-op)` for a contiguous load or `('sc inv-op tag-p)`
// for a loop-invariant scalar, else nil.
func xaAirOptLvMapLeaf(a any, ety any, kind any, sc int64, tagP any, lp any, iv any, fx any) any {
	if alEqual(ety, "i8") {
		bo := xaAirOptLvByteOp(a, kind, 11, lp, iv, fx)
		if ((!(bo == nil)) && alEqual(alTail(bo), tagP)) {
			return []any{alSym("vec"), alHead(bo)}
		} else if alTruthy(xaAirOptLoopInvI64P(a, lp, fx)) {
			return []any{alSym("sc"), a, tagP}
		} else {
			return nil
		}
	} else if alEqual(ety, "f32") {
		b := xaAirOptLvF32Load(a, lp, iv, fx)
		if (!(b == nil)) {
			return []any{alSym("vec"), b}
		} else if (((!alTruthy(xaAirOptLicmVarP(a))) ||
				alEqual(xaAirOptLicmTypeOf(nth(1, a), alVecRef(fx, 2)), "f64")) &&
			alTruthy(xaAirOptLoopInvP(a, lp, fx))) {
			return []any{alSym("sc"), a, nil}
		} else {
			return nil
		}
	} else if alEqual(ety, "i32") {
		b := xaAirOptLvI32Load(a, tagP, lp, iv, fx)
		if (!(b == nil)) {
			return []any{alSym("vec"), b}
		} else if alTruthy(xaAirOptLoopInvI64P(a, lp, fx)) {
			return []any{alSym("sc"), a, tagP}
		} else {
			return nil
		}
	} else {
		b := xaAirOptLvLoadxOp(a, ety, sc, 11, kind, lp, iv, fx)
		if (!(b == nil)) {
			return []any{alSym("vec"), b}
		} else if (((!alTruthy(xaAirOptLicmVarP(a))) ||
				alEqual(xaAirOptLicmTypeOf(nth(1, a), alVecRef(fx, 2)), ety)) &&
			alTruthy(xaAirOptLoopInvP(a, lp, fx))) {
			return []any{alSym("sc"), a, nil}
		} else {
			return nil
		}
	}
}

// Sole argument of an exact typed conversion `a`, or nil; this checks the SSA destination type as well as the opcode.
func xaAirOptLvCvtArg(a any, op any, ty any, fx any) any {
	args := func() any {
		if (alTruthy(xaAirOptLicmVarP(a)) &&
			alEqual(xaAirOptLicmTypeOf(nth(1, a), alVecRef(fx, 2)), ty) &&
			alEqual(xaAirOptLoopDefOp(a, fx), op)) {
			return xaAirOptLoopDefArgs(a, fx)
		} else {
			return nil
		}
	}()
	if (pairp(args) && (xaListLen(args) == 1)) {
		return alHead(args)
	} else {
		return nil
	}
}

// Peel only the H2L store chain `f32(f64(f32 FMA/FMSUB))`, returning the fused value or nil. The widening is exact
// and the narrowing returns that f32 lane, with NaNs already quiet by the FMA. No instruction is changed or deleted.
func xaAirOptLvF32FusedRoot(a any, lp any, fx any) any {
	w0 := xaAirOptLvCvtArg(a, "l.cvt.f32.f64", "f32", fx)
	w := func() any { if alTruthy(w0) { return xaAirOptLvFollow1pred(w0, lp, fx) }; return nil }()
	f0 := func() any { if alTruthy(w) { return xaAirOptLvCvtArg(w, "l.cvt.f64.f32", "f64", fx) }; return nil }()
	f := func() any { if alTruthy(f0) { return xaAirOptLvFollow1pred(f0, lp, fx) }; return nil }()
	if (alTruthy(f) &&
		alTruthy(xaAirOptLicmVarP(f)) &&
		alEqual(xaAirOptLicmTypeOf(nth(1, f), alVecRef(fx, 2)), "f32") &&
		(alEqual(xaAirOptLoopDefOp(f, fx), "l.fma") || alEqual(xaAirOptLoopDefOp(f, fx), "l.fmsub"))) {
		return f
	} else {
		return nil
	}
}

// Matches a masked wrapping byte add `((a + b) & 255)` (or tagged `& 2040`) for `u8-vec` maps: returns `('bin "v.add" l0 l1)` or nil.
// local
func xaAirOptLvMatchU8Add(op any, args any, tagP any, lp any, iv any, fx any) any {
	mask := func() any { if alTruthy(tagP) { return 2040 }; return 255 }()
	m1 := (alEqual(op, "l.and") && (xaListLen(args) == 2) && alEqual(xaAirOptLoopImm(nth(1, args)), mask))
	m0 := ((!alTruthy(m1)) &&
		alEqual(op, "l.and") &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirOptLoopImm(nth(0, args)), mask))
	in := func() any {
		if alTruthy(m1) {
			return nth(0, args)
		} else if alTruthy(m0) {
			return nth(1, args)
		} else {
			return nil
		}
	}()
	ia := func() any { if ((!(in == nil)) && alEqual(xaAirOptLoopDefOp(in, fx), "l.add")) { return xaAirOptLoopDefArgs(in, fx) }; return nil }()
	if (!(xaListLen(ia) == 2)) {
		return nil
	} else {
		l0 := xaAirOptLvMapLeaf(nth(0, ia), "i8", "u8-vec", 1, tagP, lp, iv, fx)
		l1 := xaAirOptLvMapLeaf(nth(1, ia), "i8", "u8-vec", 1, tagP, lp, iv, fx)
		if ((!(l0 == nil)) &&
			(!(l1 == nil)) &&
			(alEq(alHead(l0), alSym("vec")) || alEq(alHead(l1), alSym("vec")))) {
			return []any{alSym("bin"), "v.add", l0, l1}
		} else {
			return nil
		}
	}
}

// Matches an elementwise map expression tree: a binary op, unfused axpy, or an already fused ternary op. A fused op
// comes from an explicit builtin or fast H2L contraction, never from an unfused vector expression.
func xaAirOptLvMapExpr(val any, ety any, kind any, sc int64, lp any, iv any, fx any) any {
	v1 := xaAirOptLvFollow1pred(val, lp, fx)
	cvP := (alEqual(ety, "f32") && alEqual(xaAirOptLoopDefOp(v1, fx), "l.cvt.f32.f64"))
	v2 := func() any { if alTruthy(cvP) { return xaAirOptLvFollow1pred(alHead(xaAirOptLoopDefArgs(v1, fx)), lp, fx) }; return v1 }()
	trP := ((alEqual(ety, "i8") || alEqual(ety, "i32")) && alEqual(xaAirOptLoopDefOp(v2, fx), "l.trunc"))
	ta := func() any { if alTruthy(trP) { return nth(1, xaAirOptLoopDefArgs(v2, fx)) }; return v2 }()
	tagP := alAnd(
		trP,
		func() any {
			return (alEqual(xaAirOptLoopDefOp(ta, fx), "l.sar") &&
				alEqual(nth(1, xaAirOptLoopDefArgs(ta, fx)), []any{alSym("imm-i"), 3}))
		},
	)
	fw := func() any { if alTruthy(cvP) { return xaAirOptLvF32FusedRoot(v1, lp, fx) }; return nil }()
	v0 := func() any {
		if alTruthy(fw) {
			return fw
		} else if alTruthy(tagP) {
			return nth(0, xaAirOptLoopDefArgs(ta, fx))
		} else {
			return ta
		}
	}()
	op := xaAirOptLoopDefOp(v0, fx)
	vop := xaAirOptLvMapVop(op, ety)
	args := xaAirOptLoopDefArgs(v0, fx)
	if ((alEqual(op, "l.fma") || alEqual(op, "l.fmsub")) &&
		(xaListLen(args) == 3) &&
		(alEqual(ety, "f64") || (alEqual(ety, "f32") && ((!alTruthy(cvP)) || alTruthy(fw)))) &&
		alTruthy(xaAirOptLicmVarP(v0)) &&
		alEqual(xaAirOptLicmTypeOf(nth(1, v0), alVecRef(fx, 2)), ety)) {
		return xaAirOptLvMapFused(op, args, ety, kind, sc, lp, iv, fx)
	} else if (alEqual(ety, "i8") &&
		alTruthy(trP) &&
		alEqual(op, "l.and") &&
		(!(xaAirOptLvMatchU8Add(op, args, tagP, lp, iv, fx) == nil))) {
		return xaAirOptLvMatchU8Add(op, args, tagP, lp, iv, fx)
	} else if ((vop == nil) || (!(xaListLen(args) == 2))) {
		return nil
	} else if (alEqual(ety, "i32") && alEqual(op, "l.mul") && alTruthy(tagP)) {
		return xaAirOptLvMatchI32Mul(nth(0, args), nth(1, args), lp, iv, fx)
	} else {
		l0 := xaAirOptLvMapLeaf(nth(0, args), ety, kind, sc, tagP, lp, iv, fx)
		l1 := xaAirOptLvMapLeaf(nth(1, args), ety, kind, sc, tagP, lp, iv, fx)
		if ((!(l0 == nil)) &&
			(!(l1 == nil)) &&
			(alEq(alHead(l0), alSym("vec")) || alEq(alHead(l1), alSym("vec")))) {
			return []any{alSym("bin"), vop, l0, l1}
		} else if (alEqual(ety, "f64") &&
			alEqual(op, "l.fadd") &&
			(!(l1 == nil)) &&
			alEq(alHead(l1), alSym("vec"))) {
			return xaAirOptLvMatchAxpy(nth(0, args), nth(1, l1), ety, kind, sc, nil, lp, iv, fx)
		} else if (alEqual(ety, "f64") &&
			alEqual(op, "l.fadd") &&
			(!(l0 == nil)) &&
			alEq(alHead(l0), alSym("vec"))) {
			return xaAirOptLvMatchAxpy(nth(1, args), nth(1, l0), ety, kind, sc, true, lp, iv, fx)
		} else {
			return nil
		}
	}
}

// Recognize three ordered scalar lanes, requiring at least one contiguous load.
func xaAirOptLvMapFused(op any, args any, ety any, kind any, sc int64, lp any, iv any, fx any) any {
	ls := xaAirOptLvMapFusedLeaves(args, ety, kind, sc, lp, iv, fx, nil)
	if (pairp(ls) && pairp(xaAirOptLvFusedBases(ls, nil))) {
		return []any{alSym("fused"), op, ls}
	} else {
		return nil
	}
}

// Load base under the exact H2L f32 operand chain `f32(f64(l.loadx f32))`, or nil. A peeled lane must still quiet a
// signaling NaN before FMA's operand selection.
func xaAirOptLvF32FusedLoad(a any, kind any, sc int64, lp any, iv any, fx any) any {
	w0 := xaAirOptLvCvtArg(a, "l.cvt.f32.f64", "f32", fx)
	w := func() any { if alTruthy(w0) { return xaAirOptLvFollow1pred(w0, lp, fx) }; return nil }()
	r0 := func() any { if alTruthy(w) { return xaAirOptLvCvtArg(w, "l.cvt.f64.f32", "f64", fx) }; return nil }()
	r := func() any { if alTruthy(r0) { return xaAirOptLvFollow1pred(r0, lp, fx) }; return nil }()
	if alTruthy(r) {
		return xaAirOptLvLoadxOp(r, "f32", sc, 11, kind, lp, iv, fx)
	} else {
		return nil
	}
}

// One f32 fused leaf: a raw or exact-chain load, or an invariant f32 value retained as is (so an invariant
// `l.cvt.f32.f64` keeps scalar rounding and NaN quieting, and is materialized only if its input is invariant).
func xaAirOptLvF32FusedLeaf(a any, kind any, sc int64, lp any, iv any, fx any) any {
	base := xaAirOptLvLoadxOp(a, "f32", sc, 11, kind, lp, iv, fx)
	quietBase := func() any { if alTruthy(base) { return nil }; return xaAirOptLvF32FusedLoad(a, kind, sc, lp, iv, fx) }()
	if alTruthy(base) {
		return []any{alSym("vec"), base}
	} else if alTruthy(quietBase) {
		return []any{alSym("vec"), quietBase, true}
	} else if (alTruthy(xaAirOptLicmVarP(a)) &&
		alEqual(xaAirOptLicmTypeOf(nth(1, a), alVecRef(fx, 2)), "f32") &&
		alTruthy(xaAirOptLoopInvP(a, lp, fx))) {
		return []any{alSym("sc"), a, nil}
	} else {
		return nil
	}
}

// Resolve the operands of an FMA map at its true lane width, preserving operand order.
func xaAirOptLvMapFusedLeaves(args any, ety any, kind any, sc int64, lp any, iv any, fx any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := xaAirOptLvFollow1pred(alHead(args), lp, fx)
		l := func() any { if alEqual(ety, "f32") { return xaAirOptLvF32FusedLeaf(a, kind, sc, lp, iv, fx) }; return xaAirOptLvMapLeaf(a, ety, kind, sc, nil, lp, iv, fx) }()
		if (l == nil) {
			return nil
		} else {
			return xaAirOptLvMapFusedLeaves(alTail(args), ety, kind, sc, lp, iv, fx, alCons(l, acc))
		}
	}
}

// Collect fused map load bases in operand order for the ordinary range and alias checks.
func xaAirOptLvFusedBases(ls any, acc any) any {
	if (ls == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLvFusedBases(
			alTail(ls),
			func() any { if alEq(alHead(alHead(ls)), alSym("vec")) { return alCons(nth(1, alHead(ls)), acc) }; return acc }(),
		)
	}
}

// Matches tagged `i32` `fx*` (`l.mul` with one untagged and one tagged operand): returns `('bin "v.mul" l0 l1)` or nil.
func xaAirOptLvMatchI32Mul(a0 any, a1 any, lp any, iv any, fx any) any {
	u0 := xaAirOptLvMapLeaf(a0, "i32", "i32-vec", 4, nil, lp, iv, fx)
	t1 := xaAirOptLvMapLeaf(a1, "i32", "i32-vec", 4, true, lp, iv, fx)
	if ((!(u0 == nil)) &&
		(!(t1 == nil)) &&
		(alEq(alHead(u0), alSym("vec")) || alEq(alHead(t1), alSym("vec")))) {
		return []any{alSym("bin"), "v.mul", u0, t1}
	} else {
		t0 := xaAirOptLvMapLeaf(a0, "i32", "i32-vec", 4, true, lp, iv, fx)
		u1 := xaAirOptLvMapLeaf(a1, "i32", "i32-vec", 4, nil, lp, iv, fx)
		if ((!(t0 == nil)) &&
			(!(u1 == nil)) &&
			(alEq(alHead(t0), alSym("vec")) || alEq(alHead(u1), alSym("vec")))) {
			return []any{alSym("bin"), "v.mul", t0, u1}
		} else {
			return nil
		}
	}
}

// Matches `fmul(alpha, a[i])` or `fmul(a[i], alpha)` inside `fadd(..., b[i])` for `f64` only (scalar `f32` saxpy
// widens to `f64` before adding and rounds once, whereas `mulps+addps` rounds the intermediate product), preserving
// scalar operand order for IEEE-754 NaN payload parity: returns `('axpy a b alpha mul-swap add-swap)` or nil.
func xaAirOptLvMatchAxpy(mulOp any, bVec any, ety any, kind any, sc int64, addSwap any, lp any, iv any, fx any) any {
	if ((!(alEqual(ety, "f64"))) || (!(alEqual(xaAirOptLoopDefOp(mulOp, fx), "l.fmul")))) {
		return nil
	} else {
		ma := xaAirOptLoopDefArgs(mulOp, fx)
		m0 := xaAirOptLvMapLeaf(nth(0, ma), ety, kind, sc, nil, lp, iv, fx)
		m1 := xaAirOptLvMapLeaf(nth(1, ma), ety, kind, sc, nil, lp, iv, fx)
		if ((!(m0 == nil)) &&
			(!(m1 == nil)) &&
			alEq(alHead(m0), alSym("vec")) &&
			alEq(alHead(m1), alSym("sc"))) {
			return []any{alSym("axpy"), nth(1, m0), bVec, nth(1, m1), nil, addSwap}
		} else if ((!(m0 == nil)) &&
			(!(m1 == nil)) &&
			alEq(alHead(m1), alSym("vec")) &&
			alEq(alHead(m0), alSym("sc"))) {
			return []any{alSym("axpy"), nth(1, m1), bVec, nth(1, m0), true, addSwap}
		} else {
			return nil
		}
	}
}

// Finds the unique `l.storex` instruction inside blocks `bids`: returns `(blk-id . inst)` or nil if != 1 storex.
func xaAirOptLvFindStorex(bids any, blocks any, found any) any {
	if (bids == nil) {
		return found
	} else {
		blk := alVecRef(blocks, alHead(bids))
		r := xaAirOptLvFindStorexInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), alHead(bids), found)
		if alEq(r, alSym("many")) {
			return nil
		} else {
			return xaAirOptLvFindStorex(alTail(bids), blocks, r)
		}
	}
}

// Scans insts[i..n) for `l.storex`, returning 'many if more than one is found.
func xaAirOptLvFindStorexInsts(insts any, i int64, n int64, bid any, found any) any {
	if (i >= n) {
		return found
	} else {
		ins := alVecRef(insts, i)
		if alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.storex") {
			if (found == nil) {
				return xaAirOptLvFindStorexInsts(insts, alWrap((i + 1)), n, bid, alCons(bid, ins))
			} else {
				return alSym("many")
			}
		} else {
			return xaAirOptLvFindStorexInsts(insts, alWrap((i + 1)), n, bid, found)
		}
	}
}

// Recognizes an elementwise map loop (`f64-vec`, `f32-vec`, `i64-vec`, `i32-vec`, or `u8-vec`, either 1-block pure
// store or `pwf`-guarded FBIP loop) whose single store runs on every iteration: returns `#(ety kind sc lanes dst-op
// dst-idx pwf-idx expr)` or nil.
func xaAirOptLvMatchMap(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	bids := alVecRef(lp, 2)
	st := xaAirOptLvFindStorex(bids, blocks, nil)
	if (st == nil) {
		return nil
	} else {
		sins := alTail(st)
		sargs := xaAirInstArgs(sins)
		ety := func() any {
			if ((xaListLen(sargs) == 6) &&
				pairp(nth(0, sargs)) &&
				alEq(alHead(nth(0, sargs)), alSym("imm-type"))) {
				return alStr(nth(1, nth(0, sargs)))
			} else {
				return nil
			}
		}()
		sc := func() any {
			if (alEqual(ety, "f64") || alEqual(ety, "i64")) {
				return 8
			} else if (alEqual(ety, "f32") || alEqual(ety, "i32")) {
				return 4
			} else if alEqual(ety, "i8") {
				return 1
			} else {
				return 0
			}
		}()
		kind := func() any {
			if alEqual(ety, "f64") {
				return "f64-vec"
			} else if alEqual(ety, "f32") {
				return "f32-vec"
			} else if alEqual(ety, "i64") {
				return "i64-vec"
			} else if alEqual(ety, "i32") {
				return "i32-vec"
			} else if alEqual(ety, "i8") {
				return "u8-vec"
			} else {
				return nil
			}
		}()
		lanes := func() any {
			if alEqual(ety, "i8") {
				return 16
			} else if (alEqual(ety, "f32") || alEqual(ety, "i32")) {
				return 4
			} else {
				return 2
			}
		}()
		dstop := func() any { if (sc > 0) { return nth(1, sargs) }; return nil }()
		hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
		if (!((sc > 0) &&
			alEqual(xaAirOptLoopImm(nth(4, sargs)), 11) &&
			alTruthy(xaAirOptLvIdxOkP(nth(2, sargs), xaAirOptLoopImm(nth(3, sargs)), sc, iv, fx)) &&
			alTruthy(xaAirOptLicmVarP(dstop)) &&
			alTruthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1, dstop), alVecRef(fx, 2)), kind)))) {
			return nil
		} else {
			didx := xaAirOptLoopParamIdx(hps, nth(1, dstop), 0)
			pwfIdx := xaAirOptLvFindPwfIdx(hps, 0, xaAirBlkAttrs(alVecRef(blocks, alVecRef(lp, 0))))
			okIdxs := func() any {
				if ((didx >= 0) && (pwfIdx >= 0)) {
					return []any{didx, pwfIdx}
				} else if (didx >= 0) {
					return []any{didx}
				} else {
					return nil
				}
			}()
			dead := func() any { if (didx >= 0) { return xaAirOptLvSlowBlks(bids, st, lp, fx, map[any]any{}) }; return map[any]any{} }()
			each := xaAirOptLvStoreEachIterP(alHead(st), dead, lp, fx)
			invOk := alAnd(
				each,
				func() any {
					return alAnd(
						xaAirOptLoopInvP(dstop, lp, fx),
						func() any {
							return xaAirOptLvBodySafeMapP(bids, blocks, map[any]any{})
						},
					)
				},
			)
			pwfOk := alAnd(
				each,
				func() any {
					return alAnd(
						(didx >= 0),
						func() any {
							return xaAirOptLvPwfStoreOkP(alHead(st), nth(1, dstop), didx, dead, lp, fx)
						},
					)
				},
			)
			oinv := alAnd(each, func() any { return xaAirOptLvOtherInvP(hps, 0, alVecRef(iv, 0), okIdxs, lp, fx) })
			e3 := func() any { if (alTruthy(oinv) && (alTruthy(pwfOk) || (alTruthy(invOk) && (xaListLen(bids) == 2)))) { return xaAirOptLvMapExpr(nth(5, sargs), ety, kind, sc, lp, iv, fx) }; return nil }()
			expr := func() any {
				if ((e3 == nil) &&
					alTruthy(oinv) &&
					(alTruthy(pwfOk) || (alTruthy(invOk) && (alHead(st) == alVecRef(lp, 3))))) {
					return xaAirOptLvMmtExpr(nth(5, sargs), ety, kind, sc, lp, iv, fx)
				} else {
					return e3
				}
			}()
			if ((expr == nil) || alTruthy(xaAirOptListHasEqP(xaAirOptLvExprVecs(expr), dstop))) {
				return nil
			} else {
				return []any{ety, kind, sc, lanes, dstop, didx, pwfIdx, expr}
			}
		}
	}
}

// Index of the `pwf` header parameter named by `(pwfc-<name>)` attribute, or -1.
func xaAirOptLvFindPwfIdx(hps any, k int64, attrs any) any {
	if (hps == nil) {
		return -1
	} else if alTruthy(xaAirOptLicmTagP(attrs, alCat("pwfc-", nth(0, alHead(hps))))) {
		return k
	} else {
		return xaAirOptLvFindPwfIdx(alTail(hps), alWrap((k + 1)), attrs)
	}
}

// Verifies that a `pwf`-guarded store block `sbid` jumps to the latch passing `(dst, 1)`, that the latch hands that
// value (or `dst` itself) back to header parameter `didx`, and that every body block outside `dead` (the proven-dead
// setter slow paths, xa-air-opt-lv-slow-blks) has no calls other than `rt_w1d_vec_writable`.
func xaAirOptLvPwfStoreOkP(sbid any, dnm any, didx int64, dead any, lp any, fx any) any {
	blocks := alVecRef(fx, 0)
	sblk := alVecRef(blocks, sbid)
	sterm := xaAirBlkTerm(sblk)
	sargs := func() any { if (sterm == nil) { return nil }; return xaAirTermArgs(sterm) }()
	lbid := alVecRef(lp, 3)
	lblk := alVecRef(blocks, lbid)
	lps := xaAirBlkParams(lblk)
	la := nth(didx, alVecRef(lp, 6))
	return alAnd(
		(!(sterm == nil)),
		func() any {
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(sterm)), "jump"),
				func() any {
					return alAnd(
						(xaListLen(sargs) == 1),
						func() any {
							return alAnd(
								alEqual(nth(1, alHead(sargs)), xaAirBlkName(lblk)),
								func() any {
									return alAnd(
										(alEqual(nth(2, alHead(sargs)), []any{[]any{alSym("var"), dnm}}) ||
											alEqual(nth(2, alHead(sargs)), []any{[]any{alSym("var"), dnm}, []any{alSym("imm-i"), 1}})),
										func() any {
											return alAnd(
												(alEqual(la, []any{alSym("var"), dnm}) ||
													(pairp(lps) && alEqual(la, []any{alSym("var"), nth(0, alHead(lps))}))),
												func() any {
													return xaAirOptLvBodySafeMapP(alVecRef(lp, 2), blocks, dead)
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

// True when every path from the header to the latch that avoids the proven-dead setter slow paths `dead` runs through
// store block `sbid`, so the store executes on every vector iteration and a conditional store such as `(if c
// (f64-vec-set v i x) v)` stays scalar. Any other cold block (a generic `vec-ref`, `at` or `vec-len` slow path that
// rejoins the body) is walked like a hot one, and xa-air-opt-lv-body-safe-map-p rejects its call.
func xaAirOptLvStoreEachIterP(sbid any, dead any, lp any, fx any) any {
	h := alVecRef(lp, 0)
	return xaAirOptLvNoBypassP(xaAirOptLvSuccIds(h, fx), alPut(dead, h, true), sbid, lp, fx)
}

// Worklist walk of the loop body from the header that never enters `sbid` or a block of `seen` (the visited and the
// proven-dead ones): nil as soon as it reaches the latch (a path that skips the store), t when the worklist drains.
func xaAirOptLvNoBypassP(wl any, seen any, sbid any, lp any, fx any) any {
	if (wl == nil) {
		return true
	} else {
		b := alHead(wl)
		if (alHas(seen, b) || (b == sbid) || (!(alHas(alVecRef(lp, 1), b)))) {
			return xaAirOptLvNoBypassP(alTail(wl), seen, sbid, lp, fx)
		} else if (b == alVecRef(lp, 3)) {
			return nil
		} else {
			return xaAirOptLvNoBypassP(
				append(xaAirOptLvSuccIds(b, fx), alTail(wl)),
				alPut(seen, b, true),
				sbid,
				lp,
				fx,
			)
		}
	}
}

// Block ids of the targets of block `b`'s terminator (names missing from the block index are dropped).
func xaAirOptLvSuccIds(b any, fx any) any {
	return xaAirOptLvRefIds(xaAirOptLoopBlkRefs(alVecRef(alVecRef(fx, 0), b)), alVecRef(fx, 1), nil)
}

// Tail-recursive block-reference to block-id mapping for xa-air-opt-lv-succ-ids.
func xaAirOptLvRefIds(refs any, blkidx any, acc any) any {
	if (refs == nil) {
		return acc
	} else {
		tid := alGet(blkidx, nth(1, alHead(refs)))
		return xaAirOptLvRefIds(
			alTail(refs),
			blkidx,
			func() any { if numberp(tid) { return alCons(tid, acc) }; return acc }(),
		)
	}
}

// True when every block in `bids` outside `dead` (the proven-dead setter slow paths, xa-air-opt-lv-slow-blks), cold
// ones included, has no calls other than `rt_w1d_vec_writable` and no allocations: the vector loop runs none of the
// scalar body's blocks, so a cold block that calls a raising runtime routine (a generic `vec-ref` slow path) must
// keep the loop scalar.
func xaAirOptLvBodySafeMapP(bids any, blocks any, dead any) any {
	if (bids == nil) {
		return true
	} else if (alHas(dead, alHead(bids)) ||
		alTruthy(xaAirOptLvSafeMapInstsP(
			xaAirBlkInsts(alVecRef(blocks, alHead(bids))),
			0,
			alLen(xaAirBlkInsts(alVecRef(blocks, alHead(bids)))),
		))) {
		return xaAirOptLvBodySafeMapP(alTail(bids), blocks, dead)
	} else {
		return nil
	}
}

// Map of the blocks among `bids` that are the in-place setter's own slow path for map store `st` (`(sbid . storex)`):
// a cold `rt_fbip_<k>_vec_set` / `rt_b_<k>_vec_set` call on the stored container, after at most a boxing of the
// value, that rejoins the store block's successor and is entered only on the failure arm of guards the vector loop
// proves (xa-air-opt-lv-slow-guard-p). Such a block never runs in the vector range; no other block is exempt.
func xaAirOptLvSlowBlks(bids any, st any, lp any, fx any, acc any) any {
	if (bids == nil) {
		return acc
	} else {
		return xaAirOptLvSlowBlks(
			alTail(bids),
			st,
			lp,
			fx,
			func() any { if alTruthy(xaAirOptLvSlowPathP(alHead(bids), st, lp, fx)) { return alPut(acc, alHead(bids), true) }; return acc }(),
		)
	}
}

// True when block id `b` is a setter slow path for map store `st` as described at xa-air-opt-lv-slow-blks.
func xaAirOptLvSlowPathP(b int64, st any, lp any, fx any) any {
	blocks := alVecRef(fx, 0)
	blk := alVecRef(blocks, b)
	ins := xaAirBlkInsts(blk)
	n := alLen(ins)
	term := xaAirBlkTerm(blk)
	sterm := xaAirBlkTerm(alVecRef(blocks, alHead(st)))
	call := func() any { if (n > 0) { return alVecRef(ins, alWrap((n - 1))) }; return nil }()
	cargs := func() any { if (call == nil) { return nil }; return xaAirInstArgs(call) }()
	return alAnd(
		(!(b == alHead(st))),
		func() any {
			return alAnd(
				xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"),
				func() any {
					return alAnd(
						(!(call == nil)),
						func() any {
							return alAnd(
								alEqual(xaAirOptLicmOpstr(xaAirInstOp(call)), "call.rt"),
								func() any {
									return alAnd(
										xaAirOptLvSetterRtP(xaAirVCalleeName(cargs)),
										func() any {
											return alAnd(
												alEqual(nth(1, cargs), nth(1, xaAirInstArgs(alTail(st)))),
												func() any {
													return alAnd(
														xaAirOptLvBoxInstsP(ins, 0, alWrap((n - 1))),
														func() any {
															return alAnd(
																(!(term == nil)),
																func() any {
																	return alAnd(
																		(!(sterm == nil)),
																		func() any {
																			return alAnd(
																				alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump"),
																				func() any {
																					return alAnd(
																						alEqual(xaAirOptLicmOpstr(xaAirTermOp(sterm)), "jump"),
																						func() any {
																							return alAnd(
																								alEqual(nth(1, alHead(xaAirTermArgs(term))), nth(1, alHead(xaAirTermArgs(sterm)))),
																								func() any {
																									return xaAirOptLvGuardedPredsP(alGet(alVecRef(fx, 3), b), xaAirBlkName(blk), st, lp, fx)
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

// True when runtime routine name `cn` is a packed-vector setter (`rt_fbip_<k>_vec_set` or `rt_b_<k>_vec_set`).
func xaAirOptLvSetterRtP(cn any) any {
	return (alEqual(cn, "rt_fbip_f64_vec_set") ||
		alEqual(cn, "rt_fbip_f32_vec_set") ||
		alEqual(cn, "rt_fbip_i64_vec_set") ||
		alEqual(cn, "rt_fbip_i32_vec_set") ||
		alEqual(cn, "rt_fbip_u8_vec_set") ||
		alEqual(cn, "rt_b_f64_vec_set") ||
		alEqual(cn, "rt_b_f32_vec_set") ||
		alEqual(cn, "rt_b_i64_vec_set") ||
		alEqual(cn, "rt_b_i32_vec_set") ||
		alEqual(cn, "rt_b_u8_vec_set"))
}

// True when insts[i..n) only box the stored value (`l.alloc`, `l.store`.
func xaAirOptLvBoxInstsP(insts any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i)))
		return (alEqual(op, "l.alloc") || alEqual(op, "l.store") || alEqual(op, "l.tag"))
	}()) {
		return xaAirOptLvBoxInstsP(insts, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True when every predecessor (ids `ps`) of the block named `bn` is a loop block ending in `(br c T bn)` with `bn`
// only on the failure arm (passing no values) of a guard `c` the vector loop proves for map store `st`.
func xaAirOptLvGuardedPredsP(ps any, bn any, st any, lp any, fx any) any {
	if (ps == nil) {
		return true
	} else {
		pt := xaAirBlkTerm(alVecRef(alVecRef(fx, 0), alHead(ps)))
		pa := func() any { if (pt == nil) { return nil }; return xaAirTermArgs(pt) }()
		if (alHas(alVecRef(lp, 1), alHead(ps)) &&
			(!(pt == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(pt)), "br") &&
			(xaListLen(pa) == 3) &&
			alTruthy(xaAirOptLoopRefP(nth(1, pa))) &&
			alTruthy(xaAirOptLoopRefP(nth(2, pa))) &&
			(!(alEqual(nth(1, nth(1, pa)), bn))) &&
			alEqual(nth(1, nth(2, pa)), bn) &&
			(nth(2, nth(2, pa)) == nil) &&
			alTruthy(xaAirOptLvSlowGuardP(nth(0, pa), st, fx))) {
			return xaAirOptLvGuardedPredsP(alTail(ps), bn, st, lp, fx)
		} else {
			return nil
		}
	}
}

// True when branch condition `c` is a setter guard the vector map loop proves for store `st` on every vector
// iteration: `sandbox != 2` and the stored container's `rt_w1d_vec_writable` probe (checked by the preheader, no call
// in between), `index <u len(dst)` on the store index (the preheader's length check), or the stored value's byte
// (`<=u 255`) or `i32` range test (byte xor/and/or is closed; `i32` maps replay the scalar loop on overflow and range
// check their scalars in the preheader).
func xaAirOptLvSlowGuardP(c any, st any, fx any) any {
	sargs := xaAirInstArgs(alTail(st))
	dst := nth(1, sargs)
	ety := alStr(nth(1, nth(0, sargs)))
	op := xaAirOptLoopDefOp(c, fx)
	ca := xaAirOptLoopDefArgs(c, fx)
	k := func() any { if (xaListLen(ca) == 2) { return xaAirOptLoopImm(nth(1, ca)) }; return nil }()
	vt := func() any { if alEqual(xaAirOptLoopDefOp(nth(5, sargs), fx), "l.trunc") { return nth(1, xaAirOptLoopDefArgs(nth(5, sargs), fx)) }; return nil }()
	w := func() any { if (xaListLen(ca) == 2) { return nth(0, ca) }; return nil }()
	wa := xaAirOptLoopDefArgs(w, fx)
	if (w == nil) {
		return nil
	} else if (alEqual(op, "l.ne") && alEqual(k, 2)) {
		return xaAirOptLicmSandboxTcP(xaAirOptLoopDefOp(w, fx), wa)
	} else if (alEqual(op, "l.ne") && alEqual(k, 0)) {
		return xaAirOptLvProbeOfP(w, dst, fx)
	} else if alEqual(op, "l.ult") {
		return (alEqual(w, nth(2, sargs)) &&
			alEqual(xaAirOptLoopDefOp(nth(1, ca), fx), "l.load") &&
			alEqual(nth(1, xaAirOptLoopDefArgs(nth(1, ca), fx)), dst) &&
			alEqual(xaAirOptLoopImm(nth(2, xaAirOptLoopDefArgs(nth(1, ca), fx))), 3))
	} else if (vt == nil) {
		return nil
	} else if alEqual(ety, "i8") {
		return (alEqual(op, "l.ule") && alEqual(k, 255) && alEqual(w, vt))
	} else if alEqual(ety, "i32") {
		return (alEqual(w, vt) &&
			((alEqual(op, "l.ge") && alEqual(k, -2147483648)) ||
				(alEqual(op, "l.le") && alEqual(k, 2147483647))))
	} else {
		return nil
	}
}

// True when `w` is `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits dst) 5))`, the ownership probe of container `dst`.
func xaAirOptLvProbeOfP(w any, dst any, fx any) any {
	wa := xaAirOptLoopDefArgs(w, fx)
	q := func() any { if (xaListLen(wa) == 2) { return nth(1, wa) }; return nil }()
	qa := xaAirOptLoopDefArgs(q, fx)
	return (alEqual(xaAirOptLoopDefOp(w, fx), "call.rt") &&
		alEqual(xaAirVCalleeName(wa), "rt_w1d_vec_writable") &&
		alEqual(xaAirOptLoopDefOp(q, fx), "l.sub") &&
		(xaListLen(qa) == 2) &&
		alEqual(xaAirOptLoopImm(nth(1, qa)), 5) &&
		alEqual(xaAirOptLoopDefOp(nth(0, qa), fx), "l.val.bits") &&
		alEqual(xaAirOptLoopDefArgs(nth(0, qa), fx), []any{dst}))
}

// Tail-recursive instruction check for xa-air-opt-lv-body-safe-map-p.
func xaAirOptLvSafeMapInstsP(insts any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		if (alEq(xaAirOptLicmOpClass(op), alSym("pure")) ||
			alTruthy(xaAirOptLvCmpOpP(op)) ||
			alEqual(op, "l.load") ||
			alEqual(op, "l.loadx") ||
			alEqual(op, "l.storex") ||
			alEqual(op, "l.tc.load") ||
			(alEqual(op, "call.rt") && alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_vec_writable"))) {
			return xaAirOptLvSafeMapInstsP(insts, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Collects all source vector operands referenced by a map expression `expr` (tree leaves in order for `'mmt`).
func xaAirOptLvExprVecs(expr any) any {
	if alEq(alHead(expr), alSym("axpy")) {
		return []any{nth(1, expr), nth(2, expr)}
	} else if alEq(alHead(expr), alSym("fused")) {
		return xaAirOptLvFusedBases(nth(2, expr), nil)
	} else if alEq(alHead(expr), alSym("mmt")) {
		return xaAirOptLvMmtBases(xaAirOptLvMmtLeaves(nth(1, expr), alSym("vec"), nil), nil)
	} else {
		l0 := nth(2, expr)
		l1 := nth(3, expr)
		return append(
			func() any { if alEq(alHead(l0), alSym("vec")) { return []any{nth(1, l0)} }; return nil }(),
			func() any { if alEq(alHead(l1), alSym("vec")) { return []any{nth(1, l1)} }; return nil }(),
		)
	}
}

// Base operands of `('vec base)` leaves vs (in reverse leaf order), prepended to acc so the result is in leaf order.
func xaAirOptLvMmtBases(vs any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		return xaAirOptLvMmtBases(alTail(vs), alCons(nth(1, alHead(vs)), acc))
	}
}

// Materializes all source vectors and emits bounds + pointer-disjointness (`dst != src`) checks: returns `(list
// mat-vecs conds state)` or nil.
func xaAirOptLvMatSrcs(srcs any, dstBits any, uhi any, lp any, fx any, am any, ms any, mvs any, conds any) any {
	if (srcs == nil) {
		return []any{reverse(mvs), conds, ms}
	} else {
		r := xaAirOptLoopMat(alHead(srcs), lp, fx, am, ms, 0)
		if (r == nil) {
			return nil
		} else {
			cl := xaAirOptLvChkLen(alHead(r), 3, uhi, alTail(r), fx)
			sb := xaAirOptLoopEmit(alTail(cl), "lv_sb", "i64", "l.val.bits", []any{alHead(r)}, fx)
			cd := xaAirOptLoopEmit(alTail(sb), "lv_dj", "b1", "l.ne", []any{dstBits, alHead(sb)}, fx)
			return xaAirOptLvMatSrcs(
				alTail(srcs),
				dstBits,
				uhi,
				lp,
				fx,
				am,
				alTail(cd),
				alCons(alHead(r), mvs),
				alCons(alHead(cl), alCons(alHead(cd), conds)),
			)
		}
	}
}

// Emits FBIP writability checks (`sandbox != 2` and `rt_w1d_vec_writable`) when `didx >= 0`: returns `(conds . state)`.
func xaAirOptLvMapWrChks(didx int64, mdst any, ms any, fx any, conds any) any {
	if (didx < 0) {
		return alCons(conds, ms)
	} else {
		sb := xaAirOptLoopEmit(
			ms,
			"lv_sb",
			"i64",
			"l.tc.load",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
			fx,
		)
		csb := xaAirOptLoopEmit(
			alTail(sb),
			"lv_ns",
			"b1",
			"l.ne",
			[]any{alHead(sb), []any{alSym("imm-i"), 2}},
			fx,
		)
		db0 := xaAirOptLoopEmit(alTail(csb), "lv_d0", "i64", "l.val.bits", []any{mdst}, fx)
		dp := xaAirOptLoopEmit(
			alTail(db0),
			"lv_dp",
			"i64",
			"l.sub",
			[]any{alHead(db0), []any{alSym("imm-i"), 5}},
			fx,
		)
		wr := xaAirOptLoopEmit(
			alTail(dp),
			"lv_wr",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_w1d_vec_writable"}, alHead(dp)},
			fx,
		)
		cwr := xaAirOptLoopEmit(
			alTail(wr),
			"lv_cw",
			"b1",
			"l.ne",
			[]any{alHead(wr), []any{alSym("imm-i"), 0}},
			fx,
		)
		return alCons(alCons(alHead(csb), alCons(alHead(cwr), conds)), alTail(cwr))
	}
}

// Emits the 128-bit SIMD elementwise map loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
func xaAirOptLvEmitMap(fn any, fx any, lp any, iv any, spec any) any {
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	am := alVecRef(dk, 2)
	lanes := alVecRef(spec, 3)
	pr := xaAirOptLvPreRange(lp, iv, fx, dk, lanes)
	didx := alVecRef(spec, 5)
	mdst := func() any {
		if (pr == nil) {
			return nil
		} else if (didx >= 0) {
			return alCons(alGet(am, nth(1, alVecRef(spec, 4))), alVecRef(pr, 4))
		} else {
			return xaAirOptLoopMat(alVecRef(spec, 4), lp, fx, am, alVecRef(pr, 4), 0)
		}
	}()
	if (mdst == nil) {
		return nil
	} else {
		wc := xaAirOptLvMapWrChks(didx, alHead(mdst), alTail(mdst), fx, alVecRef(pr, 0))
		cdl := xaAirOptLvChkLen(alHead(mdst), 3, alVecRef(pr, 3), alTail(wc), fx)
		db := xaAirOptLoopEmit(alTail(cdl), "lv_db", "i64", "l.val.bits", []any{alHead(mdst)}, fx)
		sr := xaAirOptLvMatSrcs(
			xaAirOptLvExprVecs(alVecRef(spec, 7)),
			alHead(db),
			alVecRef(pr, 3),
			lp,
			fx,
			am,
			alTail(db),
			nil,
			alCons(alHead(cdl), alHead(wc)),
		)
		if (sr == nil) {
			return nil
		} else if alEq(alHead(alVecRef(spec, 7)), alSym("mmt")) {
			return xaAirOptLvEmitMmtBuild(
				fn,
				fx,
				lp,
				iv,
				spec,
				dk,
				pr,
				alHead(mdst),
				nth(0, sr),
				nth(1, sr),
				nth(2, sr),
			)
		} else {
			return xaAirOptLvEmitMapBuild(
				fn,
				fx,
				lp,
				iv,
				spec,
				dk,
				pr,
				alHead(mdst),
				nth(0, sr),
				nth(1, sr),
				nth(2, sr),
			)
		}
	}
}

// Prepares and broadcasts a scalar operand for a map expression, adding exact-f32 or i32-range preheader guards:
// returns `(list vsc conds state)` or nil.
func xaAirOptLvMapPrepSc(ety any, vty any, expr any, lp any, fx any, am any, conds any, ms any) any {
	sv := xaAirOptLvMapScVal(ety, expr, lp, fx, am, conds, ms)
	if (sv == nil) {
		return nil
	} else if (nth(0, sv) == nil) {
		return sv
	} else {
		vsc := xaAirOptLoopEmit(
			nth(2, sv),
			"lv_vs",
			vty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, nth(0, sv)},
			fx,
		)
		return []any{alHead(vsc), nth(1, sv), alTail(vsc)}
	}
}

// The loop-invariant scalar operand of map expression `expr` (an axpy multiplier or a `('sc op tag-p)` leaf)
// materialized in the preheader as the lane value every width broadcasts: an `f32` lane takes the scalar narrowed to
// `f32` (guarded by an exact round trip, so the scalar op is the lane op), an `i32` lane the untagged scalar (guarded
// to the `i32` range, or to 16 bits for a multiply), any other lane the scalar itself. Returns `(list scalar-or-nil
// conds state)`, the guards consed onto `conds`, or nil when it cannot be materialized.
func xaAirOptLvMapScVal(ety any, expr any, lp any, fx any, am any, conds any, ms any) any {
	scInfo := func() any {
		if alEq(alHead(expr), alSym("axpy")) {
			return []any{nth(3, expr), nil}
		} else if alEq(alHead(nth(2, expr)), alSym("sc")) {
			return []any{nth(1, nth(2, expr)), nth(2, nth(2, expr))}
		} else if alEq(alHead(nth(3, expr)), alSym("sc")) {
			return []any{nth(1, nth(3, expr)), nth(2, nth(3, expr))}
		} else {
			return nil
		}
	}()
	msc := func() any { if (scInfo == nil) { return nil }; return xaAirOptLoopMat(nth(0, scInfo), lp, fx, am, ms, 0) }()
	if (scInfo == nil) {
		return []any{nil, conds, ms}
	} else if (msc == nil) {
		return nil
	} else if alEqual(ety, "f32") {
		f32s := xaAirOptLoopEmit(alTail(msc), "lv_sf", "f32", "l.cvt.f32.f64", []any{alHead(msc)}, fx)
		f64b := xaAirOptLoopEmit(alTail(f32s), "lv_sb", "f64", "l.cvt.f64.f32", []any{alHead(f32s)}, fx)
		ceq := xaAirOptLoopEmit(
			alTail(f64b),
			"lv_se",
			"b1",
			"l.fcmp",
			[]any{[]any{alSym("imm-sym"), "oeq"}, alHead(f64b), alHead(msc)},
			fx,
		)
		return []any{alHead(f32s), alCons(alHead(ceq), conds), alTail(ceq)}
	} else if alEqual(ety, "i32") {
		tagP := nth(1, scInfo)
		su := func() any {
			if alTruthy(tagP) {
				return xaAirOptLoopEmit(
					alTail(msc),
					"lv_su",
					"i64",
					"l.sar",
					[]any{alHead(msc), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return msc
			}
		}()
		mulP := (alEq(alHead(expr), alSym("bin")) && alEqual(nth(1, expr), "v.mul"))
		lo := func() any { if alTruthy(mulP) { return -32768 }; return -2147483648 }()
		hi := func() any { if alTruthy(mulP) { return 32767 }; return 2147483647 }()
		cge := xaAirOptLoopEmit(
			alTail(su),
			"lv_s1",
			"b1",
			"l.ge",
			[]any{alHead(su), []any{alSym("imm-i"), lo}},
			fx,
		)
		cle := xaAirOptLoopEmit(
			alTail(cge),
			"lv_s2",
			"b1",
			"l.le",
			[]any{alHead(su), []any{alSym("imm-i"), hi}},
			fx,
		)
		return []any{alHead(su), alCons(alHead(cge), alCons(alHead(cle), conds)), alTail(cle)}
	} else if alEqual(ety, "i8") {
		tagP := nth(1, scInfo)
		tl := func() any {
			if alTruthy(tagP) {
				return xaAirOptLoopEmit(
					alTail(msc),
					"lv_tl",
					"i64",
					"l.and",
					[]any{alHead(msc), []any{alSym("imm-i"), 7}},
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
					[]any{alHead(msc), []any{alSym("imm-i"), 3}},
					fx,
				)
			} else {
				return msc
			}
		}()
		cs0 := func() any { if alTruthy(tagP) { return alCons(alHead(ct), conds) }; return conds }()
		wrapP := (alEq(alHead(expr), alSym("bin")) && alEqual(nth(1, expr), "v.add"))
		if alTruthy(wrapP) {
			return []any{alHead(su), cs0, alTail(su)}
		} else {
			cu := xaAirOptLoopEmit(
				alTail(su),
				"lv_s8",
				"b1",
				"l.ult",
				[]any{alHead(su), []any{alSym("imm-i"), 256}},
				fx,
			)
			return []any{alHead(su), alCons(alHead(cu), cs0), alTail(cu)}
		}
	} else {
		return []any{alHead(msc), conds, alTail(msc)}
	}
}

// Returns the `i32` overflow tracking kind for a map (`'add`, `'sub`, `'mul`), or nil when no overflow check is needed.
func xaAirOptLvMapOvfKind(ety any, expr any) any {
	if (alEqual(ety, "i32") && alEq(alHead(expr), alSym("bin"))) {
		if alEqual(nth(1, expr), "v.add") {
			return alSym("add")
		} else if alEqual(nth(1, expr), "v.sub") {
			return alSym("sub")
		} else if alEqual(nth(1, expr), "v.mul") {
			return alSym("mul")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Builds the `v_ovf` exit check block for `i32-vec` add/sub/mul maps: jumps to scalar remainder `H(hvs)` on ok or
// replays scalar `H(dps)` if any lane overflowed (or exceeded 16-bit safe mul range).
func xaAirOptLvMapOvfExit(veNm any, lp any, dps any, ovfKind any, fx any, taken any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, taken)
	eps0 := xaAirOptLoopRenParams(hps, alHead(r), nil)
	hvs := xaAirOptLoopParamVars(eps0, nil)
	voN := xaAirOptLicmFresh("lv_eo", "_", 0, alVecRef(fx, 2), alTail(r))
	epx := []any{[]any{voN, []any{alSym("vec"), "i32", 4}}}
	ms0 := xaAirOptLoopMs(alPut(alTail(r), voN, true))
	oo := xaAirOptLvRed4I32([]any{alSym("var"), voN}, "l.or", ms0, fx)
	mask := func() any { if alEq(ovfKind, alSym("mul")) { return -65536 }; return -2147483648 }()
	om := xaAirOptLoopEmit(
		alTail(oo),
		"lv_om",
		"i64",
		"l.and",
		[]any{alHead(oo), []any{alSym("imm-i"), mask}},
		fx,
	)
	ok := xaAirOptLoopEmit(
		alTail(om),
		"lv_ok",
		"b1",
		"l.eq",
		[]any{alHead(om), []any{alSym("imm-i"), 0}},
		fx,
	)
	return xaAirMkBlk(
		-1,
		veNm,
		append(eps0, epx),
		xaAirListToVec(reverse(alVecRef(alTail(ok), 0))),
		xaAirMkTerm(
			"br",
			[]any{
				alHead(ok),
				[]any{alSym("blk-ref"), alVecRef(lp, 5), hvs},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		),
		nil,
	)
}

// Second half of xa-air-opt-lv-emit-map: a map that also runs on 256-bit vectors (xa-air-opt-lv-map-wide) goes to
// xa-air-opt-lv-emit-map-dual; otherwise broadcasts any scalar operand and builds `vhdr`, `vbody`, optional `vexit`,
// and `dblk`.
func xaAirOptLvEmitMapBuild(fn any, fx any, lp any, iv any, spec any, dk any, pr any, mdst any, msrcs any, conds any, ms any) any {
	if (xaAirOptLvMapWide(spec) > 0) {
		return xaAirOptLvEmitMapDual(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms)
	} else {
		return xaAirOptLvEmitMapW2(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms)
	}
}

// Lanes of the 256-bit arm of a family 3 map, or 0 for a 128-bit-only map: every lane of the vector op must be
// exactly the scalar op and have a register-resident AVX2 form (xa-be-x64-v-binop-opc). `f64` takes 4 lanes for an
// add, sub, mul, div, axpy or fused FMA (`l.fmsub` and `min`/`max` keep the 2-lane form), `f32` 8 lanes for an add or
// mul (vaddps / vmulps, each lane correctly rounded like the scalar op it replaces), `i64` 4 lanes for a wrapping
// add, xor or or, and `i32` 8 or `i8` 32 lanes for an xor or or. An `i32` add, sub or mul, whose overflow tracking
// needs per-lane AND and SUB forms, keeps the 128-bit loop.
func xaAirOptLvMapWide(spec any) any {
	ety := alVecRef(spec, 0)
	expr := alVecRef(spec, 7)
	vop := func() any { if alEq(alHead(expr), alSym("bin")) { return nth(1, expr) }; return "" }()
	bitsP := (alEqual(vop, "v.xor") || alEqual(vop, "v.or"))
	if alEqual(ety, "f64") {
		if (alEq(alHead(expr), alSym("axpy")) ||
			(alEq(alHead(expr), alSym("fused")) && alEqual(nth(1, expr), "l.fma")) ||
			alEqual(vop, "v.add") ||
			alEqual(vop, "v.sub") ||
			alEqual(vop, "v.mul") ||
			alEqual(vop, "v.div")) {
			return 4
		} else {
			return 0
		}
	} else if alEqual(ety, "f32") {
		if (alEqual(vop, "v.add") || alEqual(vop, "v.mul")) {
			return 8
		} else {
			return 0
		}
	} else if alEqual(ety, "i64") {
		if (alTruthy(bitsP) || alEqual(vop, "v.add")) {
			return 4
		} else {
			return 0
		}
	} else if alEqual(ety, "i32") {
		if alTruthy(bitsP) {
			return 8
		} else {
			return 0
		}
	} else if alEqual(ety, "i8") {
		if alTruthy(bitsP) {
			return 32
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Materialize each invariant scalar leaf of a fused FMA expression once in the dispatch block.
// local
func xaAirOptLvFusedMat(ls any, lp any, fx any, am any, ms any, acc any) any {
	if (ls == nil) {
		return alCons(reverse(acc), ms)
	} else if alEq(alHead(alHead(ls)), alSym("vec")) {
		return xaAirOptLvFusedMat(alTail(ls), lp, fx, am, ms, alCons(nil, acc))
	} else {
		r := xaAirOptLoopMat(nth(1, alHead(ls)), lp, fx, am, ms, 0)
		if (r == nil) {
			return nil
		} else {
			return xaAirOptLvFusedMat(alTail(ls), lp, fx, am, alTail(r), alCons(alHead(r), acc))
		}
	}
}

// Broadcast each materialized scalar of a fused FMA expression at width `vty` in an arm preheader.
// local
func xaAirOptLvFusedBcast(scs any, vty any, ms any, fx any, acc any) any {
	if (scs == nil) {
		return alCons(reverse(acc), ms)
	} else if (alHead(scs) == nil) {
		return xaAirOptLvFusedBcast(alTail(scs), vty, ms, fx, alCons(nil, acc))
	} else {
		b := xaAirOptLoopEmit(
			ms,
			"lv_vs",
			vty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, alHead(scs)},
			fx,
		)
		return xaAirOptLvFusedBcast(alTail(scs), vty, alTail(b), fx, alCons(alHead(b), acc))
	}
}

// One arm of a dual-width map at `w` lanes: the vector header `X <= lim` (exit redirected to the `v.zeroupper` block
// `vz-nm` when given), a preheader `pre-nm` broadcasting the prepared scalar `msc` (nil: none, see
// xa-air-opt-lv-map-sc-val) at that width, and the map body. Returns (list vhdr-blk pre-blk body-blk vh-name taken
// hvars).
func xaAirOptLvMapArm(fx any, lp any, iv any, spec any, w int64, lim any, msc any, mdst any, msrcs any, preNm any, vbNm any, vzNm any, vhArgs any, taken any) any {
	vty := []any{alSym("vec"), alVecRef(spec, 0), w}
	vh := xaAirOptLvMkVhdr(lp, iv, fx, lim, nil, vbNm, nil, taken)
	bc := func() any {
		if alEq(alHead(alVecRef(spec, 7)), alSym("fused")) {
			return xaAirOptLvFusedBcast(msc, vty, xaAirOptLoopMs(nth(5, vh)), fx, nil)
		} else if (msc == nil) {
			return alCons(nil, xaAirOptLoopMs(nth(5, vh)))
		} else {
			return xaAirOptLoopEmit(
				xaAirOptLoopMs(nth(5, vh)),
				"lv_vs",
				vty,
				"v.broadcast",
				[]any{[]any{alSym("imm-type"), vty}, msc},
				fx,
			)
		}
	}()
	spw := []any{
		alVecRef(spec, 0),
		alVecRef(spec, 1),
		alVecRef(spec, 2),
		w,
		alVecRef(spec, 4),
		alVecRef(spec, 5),
		alVecRef(spec, 6),
		alVecRef(spec, 7),
	}
	body := xaAirOptLvMapBody(
		vbNm,
		nth(1, vh),
		nth(2, vh),
		nth(3, vh),
		nth(4, vh),
		mdst,
		msrcs,
		alHead(bc),
		nil,
		nil,
		iv,
		spw,
		vty,
		fx,
		alVecRef(alTail(bc), 1),
	)
	return []any{
		func() any { if (vzNm == nil) { return nth(0, vh) }; return xaAirOptLvAvx2Hexit(nth(0, vh), vzNm) }(),
		xaAirMkBlk(
			-1,
			preNm,
			nil,
			xaAirListToVec(reverse(alVecRef(alTail(bc), 0))),
			xaAirOptLoopJump([]any{alSym("blk-ref"), nth(1, vh), vhArgs}),
			nil,
		),
		alHead(body),
		nth(1, vh),
		alTail(body),
		nth(2, vh),
	}
}

// Dual-width elementwise map: the dispatch of xa-air-opt-lv-emit-map (bounds, writability and disjointness) also
// prepares the scalar operand once (xa-air-opt-lv-map-sc-val, its guards joining the dispatch conditions) and the
// wide limit L - W step for the W = xa-air-opt-lv-map-wide lanes (exact: the 128-bit conditions give L >= W/2 step >=
// 0), then an `lv-avx2` select (xa-air-opt-lv-avx2-sel) picks the W-lane loop (its broadcast in its own preheader,
// exit through `v.zeroupper`) or the 128-bit loop; both leave fewer than one vector of iterations to the original
// scalar loop. Returns (new-fn . (vh2-name vh4-name)) or nil.
func xaAirOptLvEmitMapDual(fn any, fx any, lp any, iv any, spec any, dk any, pr any, mdst any, msrcs any, conds any, ms any) any {
	expr := alVecRef(spec, 7)
	scv := func() any {
		if alEq(alHead(expr), alSym("fused")) {
			fm := xaAirOptLvFusedMat(nth(2, expr), lp, fx, alVecRef(dk, 2), ms, nil)
			if (fm == nil) {
				return nil
			} else {
				return []any{alHead(fm), conds, alTail(fm)}
			}
		} else {
			return xaAirOptLvMapScVal(alVecRef(spec, 0), expr, lp, fx, alVecRef(dk, 2), conds, ms)
		}
	}()
	wide := xaAirOptLvMapWide(spec)
	if (scv == nil) {
		return nil
	} else {
		l4 := xaAirOptLoopEmit(
			nth(2, scv),
			"lv_v4",
			"i64",
			"l.sub",
			[]any{alVecRef(pr, 2), []any{alSym("imm-i"), alWrap((wide * alVecRef(iv, 5)))}},
			fx,
		)
		all := xaAirOptLoopAll(nth(1, scv), alTail(l4), fx)
		nm := xaAirOptLvUDualNames(lp, fx, alVecRef(alTail(all), 1))
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		pwfIdx := alVecRef(spec, 6)
		vhArgs := func() any { if (pwfIdx >= 0) { return xaAirOptLvSetNth(dps, pwfIdx, []any{alSym("imm-i"), 1}, 0, nil) }; return dps }()
		arm2 := xaAirOptLvMapArm(
			fx,
			lp,
			iv,
			spec,
			alVecRef(spec, 3),
			alVecRef(pr, 1),
			nth(0, scv),
			mdst,
			msrcs,
			alVecRef(nm, 3),
			alVecRef(nm, 5),
			nil,
			vhArgs,
			alVecRef(nm, 7),
		)
		arm4 := xaAirOptLvMapArm(
			fx,
			lp,
			iv,
			spec,
			wide,
			alHead(l4),
			nth(0, scv),
			mdst,
			msrcs,
			alVecRef(nm, 2),
			alVecRef(nm, 4),
			alVecRef(nm, 6),
			vhArgs,
			nth(4, arm2),
		)
		sel := xaAirOptLvAvx2Sel(alVecRef(nm, 1), alVecRef(nm, 2), alVecRef(nm, 3), nth(4, arm4), fx)
		dblk := xaAirOptLoopDispBlk(
			dk,
			alTail(all),
			xaAirMkTerm(
				"br",
				[]any{
					alHead(all),
					[]any{alSym("blk-ref"), alVecRef(nm, 1), nil},
					[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
				},
				nil,
				nil,
			),
		)
		vz := xaAirOptLvAvx2Vz(alVecRef(nm, 6), alVecRef(lp, 5), nth(5, arm4))
		return alCons(xaAirOptLvAvx2Eff(
			xaAirOptLoopAssemble(
				fn,
				fx,
				lp,
				map[any]any{},
				[]any{
					dblk,
					alHead(sel),
					nth(1, arm4),
					nth(0, arm4),
					nth(2, arm4),
					vz,
					nth(1, arm2),
					nth(0, arm2),
					nth(2, arm2),
				},
				alVecRef(dk, 0),
			),
		), []any{nth(3, arm2), nth(3, arm4)})
	}
}

// The 2-lane (or single-width) map build of xa-air-opt-lv-emit-map-build: broadcasts any scalar operand, builds
// `vhdr`, `vbody`, optional `vexit`, and `dblk`.
func xaAirOptLvEmitMapW2(fn any, fx any, lp any, iv any, spec any, dk any, pr any, mdst any, msrcs any, conds any, ms any) any {
	ety := alVecRef(spec, 0)
	lanes := alVecRef(spec, 3)
	vty := []any{alSym("vec"), ety, lanes}
	expr := alVecRef(spec, 7)
	ovfK := xaAirOptLvMapOvfKind(ety, expr)
	scp := func() any { if alEq(alHead(expr), alSym("fused")) { return xaAirOptLvFusedBroadcasts(nth(2, expr), vty, lp, fx, alVecRef(dk, 2), conds, ms, nil) }; return xaAirOptLvMapPrepSc(ety, vty, expr, lp, fx, alVecRef(dk, 2), conds, ms) }()
	if (scp == nil) {
		return nil
	} else {
		vsc := nth(0, scp)
		vz := func() any {
			if (!(ovfK == nil)) {
				return xaAirOptLoopEmit(
					nth(2, scp),
					"lv_vz",
					vty,
					"v.broadcast",
					[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 0}},
					fx,
				)
			} else {
				return alCons(nil, nth(2, scp))
			}
		}()
		vb := func() any {
			if alEq(ovfK, alSym("mul")) {
				return xaAirOptLoopEmit(
					alTail(vz),
					"lv_vm",
					vty,
					"v.broadcast",
					[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 32768}},
					fx,
				)
			} else {
				return alCons(nil, alTail(vz))
			}
		}()
		all := xaAirOptLoopAll(nth(1, scp), alTail(vb), fx)
		tk0 := alVecRef(alTail(all), 1)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), tk0)
		veNm := func() any { if (!(ovfK == nil)) { return xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_ve", 0, alVecRef(fx, 1), alPut(tk0, vbNm, true)) }; return nil }()
		tk1 := func() any { if (!(ovfK == nil)) { return alPut(alPut(tk0, vbNm, true), veNm, true) }; return alPut(tk0, vbNm, true) }()
		voNm := func() any { if (!(ovfK == nil)) { return xaAirOptLicmFresh("lv_vo", "_", 0, alVecRef(fx, 2), tk1) }; return nil }()
		eps := func() any { if (!(ovfK == nil)) { return []any{[]any{voNm, vty}} }; return nil }()
		tk2 := func() any { if (!(ovfK == nil)) { return alPut(tk1, voNm, true) }; return tk1 }()
		vh := xaAirOptLvMkVhdr(lp, iv, fx, alVecRef(pr, 1), eps, vbNm, veNm, tk2)
		vbodyR := xaAirOptLvMapBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(3, vh),
			nth(4, vh),
			mdst,
			msrcs,
			vsc,
			alHead(vb),
			ovfK,
			iv,
			spec,
			vty,
			fx,
			nth(5, vh),
		)
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		pwfIdx := alVecRef(spec, 6)
		vhArgs0 := func() any { if (pwfIdx >= 0) { return xaAirOptLvSetNth(dps, pwfIdx, []any{alSym("imm-i"), 1}, 0, nil) }; return dps }()
		vhArgs := func() any { if (!(ovfK == nil)) { return append(vhArgs0, []any{alHead(vz)}) }; return vhArgs0 }()
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), vhArgs},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		dblk := xaAirOptLoopDispBlk(dk, alTail(all), dterm)
		newBlks := func() any {
			if (!(ovfK == nil)) {
				return []any{
					dblk,
					nth(0, vh),
					alHead(vbodyR),
					xaAirOptLvMapOvfExit(veNm, lp, dps, ovfK, fx, alTail(vbodyR)),
				}
			} else {
				return []any{dblk, nth(0, vh), alHead(vbodyR)}
			}
		}()
		return alCons(xaAirOptLoopAssemble(fn, fx, lp, map[any]any{}, newBlks, alVecRef(dk, 0)), nth(1, vh))
	}
}

// Materialize each invariant fused operand once, leaving a nil slot for each vector load.
func xaAirOptLvFusedBroadcasts(ls any, vty any, lp any, fx any, am any, conds any, ms any, acc any) any {
	if (ls == nil) {
		return []any{reverse(acc), conds, ms}
	} else if alEq(alHead(alHead(ls)), alSym("vec")) {
		return xaAirOptLvFusedBroadcasts(alTail(ls), vty, lp, fx, am, conds, ms, alCons(nil, acc))
	} else {
		r := xaAirOptLoopMat(nth(1, alHead(ls)), lp, fx, am, ms, 0)
		if (r == nil) {
			return nil
		} else {
			b := xaAirOptLoopEmit(
				alTail(r),
				"lv_vs",
				vty,
				"v.broadcast",
				[]any{[]any{alSym("imm-type"), vty}, alHead(r)},
				fx,
			)
			return xaAirOptLvFusedBroadcasts(alTail(ls), vty, lp, fx, am, conds, alTail(b), alCons(alHead(b), acc))
		}
	}
}

// Multiply peeled lanes by +1 before fusion to preserve the scalar conversions' NaN quieting order.
// local
func xaAirOptLvFusedQuiet(r any, vty any, fx any) any {
	one := xaAirOptLoopEmit(
		alTail(r),
		"lv_f1",
		vty,
		"v.broadcast",
		[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-f"), "1.0"}},
		fx,
	)
	return xaAirOptLoopEmit(alTail(one), "lv_fq", vty, "v.mul", []any{alHead(r), alHead(one)}, fx)
}

// Assemble ordered FMA operands from vector loads and preheader broadcasts.
func xaAirOptLvFusedLoads(srcs any, scs any, leaves any, off any, vty any, ms any, fx any, acc any) any {
	if (scs == nil) {
		return alCons(reverse(acc), ms)
	} else if alTruthy(alHead(scs)) {
		return xaAirOptLvFusedLoads(
			srcs,
			alTail(scs),
			alTail(leaves),
			off,
			vty,
			ms,
			fx,
			alCons(alHead(scs), acc),
		)
	} else {
		r := xaAirOptLoopEmit(
			ms,
			"lv_fl",
			vty,
			"v.load",
			[]any{[]any{alSym("imm-type"), vty}, alHead(srcs), off},
			fx,
		)
		q := func() any { if alTruthy(nth(2, alHead(leaves))) { return xaAirOptLvFusedQuiet(r, vty, fx) }; return r }()
		return xaAirOptLvFusedLoads(
			alTail(srcs),
			alTail(scs),
			alTail(leaves),
			off,
			vty,
			alTail(q),
			fx,
			alCons(alHead(q), acc),
		)
	}
}

// Lower a fused negative product per lane: no portable vector FMSUB, and negating a multiplicand changes NaN bits.
func xaAirOptLvFmsubStores(args any, dst any, off any, vty any, k int64, ms any, fx any) any {
	if (k == nth(2, vty)) {
		return ms
	} else {
		ety := nth(1, vty)
		ty := []any{alSym("imm-type"), ety}
		ix := []any{alSym("imm-i"), k}
		a := xaAirOptLoopEmit(ms, "lv_fa", ety, "v.extract", []any{ty, nth(0, args), ix}, fx)
		b := xaAirOptLoopEmit(alTail(a), "lv_fb", ety, "v.extract", []any{ty, nth(1, args), ix}, fx)
		c := xaAirOptLoopEmit(alTail(b), "lv_fc", ety, "v.extract", []any{ty, nth(2, args), ix}, fx)
		r := xaAirOptLoopEmit(alTail(c), "lv_fs", ety, "l.fmsub", []any{alHead(a), alHead(b), alHead(c)}, fx)
		delta := alWrap((k * func() any { if alEqual(ety, "f64") { return 8 }; return 4 }()))
		st := xaAirMkInst(
			nil,
			"l.storex",
			[]any{ty, dst, off, []any{alSym("imm-i"), 1}, []any{alSym("imm-i"), delta}, alHead(r)},
			nil,
			nil,
			nil,
		)
		m := alTail(r)
		return xaAirOptLvFmsubStores(
			args,
			dst,
			off,
			vty,
			alWrap((k + 1)),
			[]any{alCons(st, alVecRef(m, 0)), alVecRef(m, 1), alVecRef(m, 2)},
			fx,
		)
	}
}

// Emit a fused map body after alias and bounds proofs, without changing the scalar epilogue.
func xaAirOptLvFusedMapStore(expr any, msrcs any, vsc any, mdst any, off any, vty any, fx any) any {
	r := xaAirOptLvFusedLoads(msrcs, vsc, nth(2, expr), alHead(off), vty, alTail(off), fx, nil)
	if alEqual(nth(1, expr), "l.fmsub") {
		return xaAirOptLvFmsubStores(alHead(r), mdst, alHead(off), vty, 0, alTail(r), fx)
	} else {
		v := xaAirOptLoopEmit(alTail(r), "lv_fm", vty, "v.fma", alHead(r), fx)
		st := xaAirMkInst(
			nil,
			"v.store",
			[]any{[]any{alSym("imm-type"), vty}, mdst, alHead(off), alHead(v)},
			nil,
			nil,
			nil,
		)
		m := alTail(v)
		return []any{alCons(st, alVecRef(m, 0)), alVecRef(m, 1), alVecRef(m, 2)}
	}
}

// Updates `v_ovf` in `i32-vec` add/sub/mul map bodies: returns `(vo2 . state)`.
func xaAirOptLvMapOvfStep(ovfK any, vo any, o0 any, o1 any, res any, v32k any, vty any, ms any, fx any) any {
	if alEq(ovfK, alSym("add")) {
		x0 := xaAirOptLoopEmit(ms, "lv_x0", vty, "v.xor", []any{o0, res}, fx)
		x1 := xaAirOptLoopEmit(alTail(x0), "lv_x1", vty, "v.xor", []any{o1, res}, fx)
		an := xaAirOptLoopEmit(alTail(x1), "lv_oa", vty, "v.and", []any{alHead(x0), alHead(x1)}, fx)
		return xaAirOptLoopEmit(alTail(an), "lv_vo", vty, "v.or", []any{vo, alHead(an)}, fx)
	} else if alEq(ovfK, alSym("sub")) {
		x0 := xaAirOptLoopEmit(ms, "lv_x0", vty, "v.xor", []any{o0, o1}, fx)
		x1 := xaAirOptLoopEmit(alTail(x0), "lv_x1", vty, "v.xor", []any{o0, res}, fx)
		an := xaAirOptLoopEmit(alTail(x1), "lv_oa", vty, "v.and", []any{alHead(x0), alHead(x1)}, fx)
		return xaAirOptLoopEmit(alTail(an), "lv_vo", vty, "v.or", []any{vo, alHead(an)}, fx)
	} else {
		b0 := xaAirOptLoopEmit(ms, "lv_b0", vty, "v.add", []any{o0, v32k}, fx)
		b1 := xaAirOptLoopEmit(alTail(b0), "lv_b1", vty, "v.add", []any{o1, v32k}, fx)
		or0 := xaAirOptLoopEmit(alTail(b1), "lv_or", vty, "v.or", []any{alHead(b0), alHead(b1)}, fx)
		return xaAirOptLoopEmit(alTail(or0), "lv_vo", vty, "v.or", []any{vo, alHead(or0)}, fx)
	}
}

// Builds the 128-bit SIMD elementwise map body block: returns `(blk . taken)`.
func xaAirOptLvMapBody(vbNm any, vhNm any, hvars any, evars any, xv any, mdst any, msrcs any, vsc any, v32k any, ovfK any, iv any, spec any, vty any, fx any, taken any) any {
	ms0 := xaAirOptLoopMs(taken)
	sc := alVecRef(spec, 2)
	lanes := alVecRef(spec, 3)
	off := xaAirOptLvByteOff(xv, iv, sc, 11, ms0, fx)
	expr := alVecRef(spec, 7)
	comp := func() any {
		if alEq(alHead(expr), alSym("fused")) {
			return nil
		} else if alEq(alHead(expr), alSym("axpy")) {
			la := xaAirOptLoopEmit(
				alTail(off),
				"lv_la",
				vty,
				"v.load",
				[]any{[]any{alSym("imm-type"), vty}, nth(0, msrcs), alHead(off)},
				fx,
			)
			lb := xaAirOptLoopEmit(
				alTail(la),
				"lv_lb",
				vty,
				"v.load",
				[]any{[]any{alSym("imm-type"), vty}, nth(1, msrcs), alHead(off)},
				fx,
			)
			margs := func() any { if alTruthy(nth(4, expr)) { return []any{vsc, alHead(la)} }; return []any{alHead(la), vsc} }()
			mp := xaAirOptLoopEmit(alTail(lb), "lv_mp", vty, "v.mul", margs, fx)
			aargs := func() any { if alTruthy(nth(5, expr)) { return []any{alHead(lb), alHead(mp)} }; return []any{alHead(mp), alHead(lb)} }()
			ad := xaAirOptLoopEmit(alTail(mp), "lv_ad", vty, "v.add", aargs, fx)
			return []any{alHead(ad), alHead(la), alHead(lb), alTail(ad)}
		} else {
			l0 := nth(2, expr)
			l1 := nth(3, expr)
			o0 := func() any {
				if alEq(alHead(l0), alSym("vec")) {
					return xaAirOptLoopEmit(
						alTail(off),
						"lv_la",
						vty,
						"v.load",
						[]any{[]any{alSym("imm-type"), vty}, nth(0, msrcs), alHead(off)},
						fx,
					)
				} else {
					return alCons(vsc, alTail(off))
				}
			}()
			s1 := func() any { if alEq(alHead(l0), alSym("vec")) { return nth(1, msrcs) }; return nth(0, msrcs) }()
			o1 := func() any {
				if alEq(alHead(l1), alSym("vec")) {
					return xaAirOptLoopEmit(
						alTail(o0),
						"lv_lb",
						vty,
						"v.load",
						[]any{[]any{alSym("imm-type"), vty}, s1, alHead(off)},
						fx,
					)
				} else {
					return alCons(vsc, alTail(o0))
				}
			}()
			vr := xaAirOptLoopEmit(alTail(o1), "lv_vr", vty, nth(1, expr), []any{alHead(o0), alHead(o1)}, fx)
			return []any{alHead(vr), alHead(o0), alHead(o1), alTail(vr)}
		}
	}()
	ms1 := func() any {
		if (comp == nil) {
			return xaAirOptLvFusedMapStore(expr, msrcs, vsc, mdst, off, vty, fx)
		} else {
			stIns := xaAirMkInst(
				nil,
				"v.store",
				[]any{[]any{alSym("imm-type"), vty}, mdst, alHead(off), nth(0, comp)},
				nil,
				nil,
				nil,
			)
			return []any{
				alCons(stIns, alVecRef(nth(3, comp), 0)),
				alVecRef(nth(3, comp), 1),
				alVecRef(nth(3, comp), 2),
			}
		}
	}()
	vo2 := func() any {
		if (!(ovfK == nil)) {
			return xaAirOptLvMapOvfStep(
				ovfK,
				nth(0, evars),
				nth(1, comp),
				nth(2, comp),
				nth(0, comp),
				v32k,
				vty,
				ms1,
				fx,
			)
		} else {
			return alCons(nil, ms1)
		}
	}()
	in := xaAirOptLvStepIv(xv, iv, lanes, alTail(vo2), fx)
	args1 := xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil)
	args2 := func() any { if (!(ovfK == nil)) { return append(args1, []any{alHead(vo2)}) }; return args1 }()
	blk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), vhNm, args2}),
		nil,
	)
	return alCons(blk, alVecRef(alTail(in), 1))
}

// Matches an `i32-vec` sum (1 load) or dot-product (2 loads) reduction loop: returns `#(kind srcA srcB aidx aval)` or nil.
func xaAirOptLvMatchI32Sumdot(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	bids := alVecRef(lp, 2)
	tbid := alGet(alVecRef(fx, 1), nth(1, alVecRef(iv, 6)))
	tblk := func() any { if numberp(tbid) { return alVecRef(blocks, tbid) }; return nil }()
	mc := func() any { if (tblk == nil) { return nil }; return xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0) }()
	if (!((xaListLen(bids) == 2) &&
		numberp(tbid) &&
		(tbid == alVecRef(lp, 3)) &&
		alTruthy(xaAirOptLvPureBlkP(tblk)) &&
		(alEqual(mc, alCons(1, 0)) || alEqual(mc, alCons(2, 0))))) {
		return nil
	} else {
		return xaAirOptLvFindI32SdParam(
			xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0))),
			0,
			alHead(mc),
			lp,
			iv,
			fx,
		)
	}
}

// Finds the unique non-IV varying header parameter that accumulates an `i32-vec` sum or dot-product.
func xaAirOptLvFindI32SdParam(hps any, k int64, nl int64, lp any, iv any, fx any) any {
	if (hps == nil) {
		return nil
	} else {
		p := alHead(hps)
		pn := nth(0, p)
		pty := nth(1, p)
		la := nth(k, alVecRef(lp, 6))
		if ((k == alVecRef(iv, 0)) || alEqual(la, []any{alSym("var"), pn})) {
			return xaAirOptLvFindI32SdParam(alTail(hps), alWrap((k + 1)), nl, lp, iv, fx)
		} else {
			aval := alEqual(pty, "val")
			w := func() any {
				if (alTruthy(aval) && alEqual(xaAirOptLoopDefOp(la, fx), "l.fix.word")) {
					return alHead(xaAirOptLoopDefArgs(la, fx))
				} else if alEqual(pty, "i64") {
					return la
				} else {
					return nil
				}
			}()
			wa := func() any { if ((!(w == nil)) && alEqual(xaAirOptLoopDefOp(w, fx), "l.add")) { return xaAirOptLoopDefArgs(w, fx) }; return nil }()
			hps0 := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
			if (!((!(wa == nil)) &&
				(xaListLen(wa) == 2) &&
				((!alTruthy(aval)) || alTruthy(xaAirOptLoopFixParamP(pn, lp, fx))) &&
				alTruthy(xaAirOptLvOtherInvP(hps0, 0, alVecRef(iv, 0), []any{k}, lp, fx)))) {
				return nil
			} else {
				o0 := xaAirOptLoopXP(nth(0, wa), pn, aval, fx)
				o1 := xaAirOptLoopXP(nth(1, wa), pn, aval, fx)
				eop := func() any {
					if alTruthy(o0) {
						return nth(1, wa)
					} else if alTruthy(o1) {
						return nth(0, wa)
					} else {
						return nil
					}
				}()
				if (eop == nil) {
					return nil
				} else if (nl == 1) {
					s := xaAirOptLvI32Load(eop, aval, lp, iv, fx)
					if (s == nil) {
						return nil
					} else {
						return []any{alSym("sum"), s, nil, k, aval}
					}
				} else if alEqual(xaAirOptLoopDefOp(eop, fx), "l.mul") {
					ma := xaAirOptLoopDefArgs(eop, fx)
					s0 := xaAirOptLvI32Load(nth(0, ma), nil, lp, iv, fx)
					s1 := xaAirOptLvI32Load(nth(1, ma), aval, lp, iv, fx)
					t0 := func() any { if (alTruthy(aval) && ((s0 == nil) || (s1 == nil))) { return xaAirOptLvI32Load(nth(0, ma), true, lp, iv, fx) }; return nil }()
					t1 := func() any { if (!(t0 == nil)) { return xaAirOptLvI32Load(nth(1, ma), nil, lp, iv, fx) }; return nil }()
					if ((!(s0 == nil)) && (!(s1 == nil))) {
						return []any{alSym("dot"), s0, s1, k, aval}
					} else if ((!(t0 == nil)) && (!(t1 == nil))) {
						return []any{alSym("dot"), t0, t1, k, aval}
					} else {
						return xaAirOptLvMatchU8Mul(ma, k, aval, lp, iv, fx)
					}
				} else {
					return nil
				}
			}
		}
	}
}

// Emits the 4-wide `v4i32` sum or dot-product loop with exact signed-32 overflow fallback to scalar `H(dps)`.
func xaAirOptLvEmitI32Sumdot(fn any, fx any, lp any, iv any, spec any) any {
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	am := alVecRef(dk, 2)
	dotP := alEq(alVecRef(spec, 0), alSym("dot"))
	pr := xaAirOptLvPreRange(lp, iv, fx, dk, 4)
	msa := func() any { if (pr == nil) { return nil }; return xaAirOptLoopMat(alVecRef(spec, 1), lp, fx, am, alVecRef(pr, 4), 0) }()
	msb := func() any {
		if (msa == nil) {
			return nil
		} else if alTruthy(dotP) {
			return xaAirOptLoopMat(alVecRef(spec, 2), lp, fx, am, alTail(msa), 0)
		} else {
			return alCons(nil, alTail(msa))
		}
	}()
	if (msb == nil) {
		return nil
	} else {
		vty := []any{alSym("vec"), "i32", 4}
		cla := xaAirOptLvChkLen(alHead(msa), 3, alVecRef(pr, 3), alTail(msb), fx)
		clb := func() any {
			if alTruthy(dotP) {
				return xaAirOptLvChkLen(alHead(msb), 3, alVecRef(pr, 3), alTail(cla), fx)
			} else {
				b0 := xaAirOptLoopB0(iv, dk, alTail(cla), fx)
				tc := xaAirOptLoopEmit(alTail(b0), "lv_tc", "i64", "l.sub", []any{alVecRef(pr, 2), alHead(b0)}, fx)
				return xaAirOptLoopEmit(
					alTail(tc),
					"lv_cm",
					"b1",
					"l.le",
					[]any{
						alHead(tc),
						[]any{
							alSym("imm-i"),
							func() any { if alTruthy(alVecRef(iv, 2)) { return 2097152 }; return 262144 }(),
						},
					},
					fx,
				)
			}
		}()
		vz := xaAirOptLoopEmit(
			alTail(clb),
			"lv_vz",
			vty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 0}},
			fx,
		)
		vb := xaAirOptLoopEmit(
			alTail(vz),
			"lv_vb",
			vty,
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 32768}},
			fx,
		)
		vg := func() any {
			if alTruthy(dotP) {
				return xaAirOptLoopEmit(
					alTail(vb),
					"lv_vg",
					vty,
					"v.broadcast",
					[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 1073741824}},
					fx,
				)
			} else {
				return alCons(nil, alTail(vb))
			}
		}()
		cs := alCons(alHead(clb), alCons(alHead(cla), alVecRef(pr, 0)))
		all := xaAirOptLoopAll(cs, alTail(vg), fx)
		tk0 := alVecRef(alTail(all), 1)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), tk0)
		veNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_ve", 0, alVecRef(fx, 1), alPut(tk0, vbNm, true))
		tk1 := alPut(alPut(tk0, vbNm, true), veNm, true)
		vaN := xaAirOptLicmFresh("lv_va", "_", 0, alVecRef(fx, 2), tk1)
		voN := xaAirOptLicmFresh("lv_vo", "_", 0, alVecRef(fx, 2), alPut(tk1, vaN, true))
		vrN := func() any { if alTruthy(dotP) { return xaAirOptLicmFresh("lv_vr", "_", 0, alVecRef(fx, 2), alPut(alPut(tk1, vaN, true), voN, true)) }; return nil }()
		eps := func() any { if alTruthy(dotP) { return []any{[]any{vaN, vty}, []any{voN, vty}, []any{vrN, vty}} }; return []any{[]any{vaN, vty}, []any{voN, vty}} }()
		tk2 := func() any { if alTruthy(dotP) { return alPut(alPut(alPut(tk1, vaN, true), voN, true), vrN, true) }; return alPut(alPut(tk1, vaN, true), voN, true) }()
		vh := xaAirOptLvMkVhdr(lp, iv, fx, alVecRef(pr, 1), eps, vbNm, veNm, tk2)
		vbody := xaAirOptLvI32SdBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(3, vh),
			nth(4, vh),
			alHead(msa),
			alHead(msb),
			alCons(alHead(vb), alHead(vg)),
			iv,
			dotP,
			fx,
			nth(5, vh),
		)
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		vexit := xaAirOptLvI32SdExit(veNm, lp, dps, spec, fx, alTail(vbody))
		initE := func() any { if alTruthy(dotP) { return []any{alHead(vz), alHead(vz), alHead(vz)} }; return []any{alHead(vz), alHead(vz)} }()
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), append(dps, initE)},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		dblk := xaAirOptLoopDispBlk(dk, alTail(all), dterm)
		return alCons(xaAirOptLoopAssemble(
			fn,
			fx,
			lp,
			map[any]any{},
			[]any{dblk, nth(0, vh), alHead(vbody), vexit},
			alVecRef(dk, 0),
		), nth(1, vh))
	}
}

// Builds the 4-wide `v4i32` sum/dot body block with overflow and range tracking.
func xaAirOptLvI32SdBody(vbNm any, vhNm any, hvars any, evars any, xv any, msa any, msb any, vk any, iv any, dotP any, fx any, taken any) any {
	vty := []any{alSym("vec"), "i32", 4}
	v32k := alHead(vk)
	ms0 := xaAirOptLoopMs(taken)
	off := xaAirOptLvByteOff(xv, iv, 4, 11, ms0, fx)
	la := xaAirOptLoopEmit(
		alTail(off),
		"lv_la",
		vty,
		"v.load",
		[]any{[]any{alSym("imm-type"), vty}, msa, alHead(off)},
		fx,
	)
	step := func() any {
		if alTruthy(dotP) {
			lb := xaAirOptLoopEmit(
				alTail(la),
				"lv_lb",
				vty,
				"v.load",
				[]any{[]any{alSym("imm-type"), vty}, msb, alHead(off)},
				fx,
			)
			pr := xaAirOptLoopEmit(alTail(lb), "lv_pr", vty, "v.mul", []any{alHead(la), alHead(lb)}, fx)
			rn := xaAirOptLvMapOvfStep(
				alSym("mul"),
				nth(2, evars),
				alHead(la),
				alHead(lb),
				alHead(pr),
				v32k,
				vty,
				alTail(pr),
				fx,
			)
			va2 := xaAirOptLoopEmit(alTail(rn), "lv_va", vty, "v.add", []any{nth(0, evars), alHead(pr)}, fx)
			ag := xaAirOptLoopEmit(alTail(va2), "lv_ag", vty, "v.add", []any{nth(0, evars), alTail(vk)}, fx)
			vo2 := xaAirOptLoopEmit(alTail(ag), "lv_vo", vty, "v.or", []any{nth(1, evars), alHead(ag)}, fx)
			return []any{[]any{alHead(va2), alHead(vo2), alHead(rn)}, alTail(vo2)}
		} else {
			va2 := xaAirOptLoopEmit(alTail(la), "lv_va", vty, "v.add", []any{nth(0, evars), alHead(la)}, fx)
			b0 := xaAirOptLoopEmit(alTail(va2), "lv_b0", vty, "v.add", []any{alHead(la), v32k}, fx)
			vo2 := xaAirOptLoopEmit(alTail(b0), "lv_vo", vty, "v.or", []any{nth(1, evars), alHead(b0)}, fx)
			return []any{[]any{alHead(va2), alHead(vo2)}, alTail(vo2)}
		}
	}()
	in := xaAirOptLvStepIv(xv, iv, 4, nth(1, step), fx)
	args1 := xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil)
	blk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), vhNm, append(args1, nth(0, step))}),
		nil,
	)
	return alCons(blk, alVecRef(alTail(in), 1))
}

// Adds an untagged `i64` horizontal sum `sm` into raw or tagged-fixnum accumulator `av`.
func xaAirOptLvAddAcc(sm any, av any, aval any, ms any, fx any) any {
	if alTruthy(aval) {
		r8 := xaAirOptLoopEmit(ms, "lv_r8", "i64", "l.shl", []any{sm, []any{alSym("imm-i"), 3}}, fx)
		ab := xaAirOptLoopEmit(alTail(r8), "lv_ab", "i64", "l.val.bits", []any{av}, fx)
		ac := xaAirOptLoopEmit(alTail(ab), "lv_ac", "i64", "l.add", []any{alHead(ab), alHead(r8)}, fx)
		return xaAirOptLoopEmit(alTail(ac), "lv_af", "val", "l.fix.word", []any{alHead(ac)}, fx)
	} else {
		return xaAirOptLoopEmit(ms, "lv_ac", "i64", "l.add", []any{av, sm}, fx)
	}
}

// Builds the `v4i32` sum/dot horizontal reduction + overflow/range check exit block.
func xaAirOptLvI32SdExit(veNm any, lp any, dps any, spec any, fx any, taken any) any {
	vty := []any{alSym("vec"), "i32", 4}
	dotP := alEq(alVecRef(spec, 0), alSym("dot"))
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, taken)
	eps0 := xaAirOptLoopRenParams(hps, alHead(r), nil)
	hvs := xaAirOptLoopParamVars(eps0, nil)
	vaN := xaAirOptLicmFresh("lv_ea", "_", 0, alVecRef(fx, 2), alTail(r))
	voN := xaAirOptLicmFresh("lv_eo", "_", 0, alVecRef(fx, 2), alPut(alTail(r), vaN, true))
	vrN := func() any {
		if alTruthy(dotP) {
			return xaAirOptLicmFresh(
				"lv_er",
				"_",
				0,
				alVecRef(fx, 2),
				alPut(alPut(alTail(r), vaN, true), voN, true),
			)
		} else {
			return nil
		}
	}()
	epx := func() any { if alTruthy(dotP) { return []any{[]any{vaN, vty}, []any{voN, vty}, []any{vrN, vty}} }; return []any{[]any{vaN, vty}, []any{voN, vty}} }()
	tk1 := func() any { if alTruthy(dotP) { return alPut(alPut(alPut(alTail(r), vaN, true), voN, true), vrN, true) }; return alPut(alPut(alTail(r), vaN, true), voN, true) }()
	ms0 := xaAirOptLoopMs(tk1)
	sm := xaAirOptLvRed4I32([]any{alSym("var"), vaN}, "l.add", ms0, fx)
	aidx := alVecRef(spec, 3)
	av := nth(aidx, hvs)
	comb := xaAirOptLvAddAcc(alHead(sm), av, alVecRef(spec, 4), alTail(sm), fx)
	remArgs := xaAirOptLvSetNth(hvs, aidx, alHead(comb), 0, nil)
	oo := xaAirOptLvRed4I32([]any{alSym("var"), voN}, "l.or", alTail(comb), fx)
	om := xaAirOptLoopEmit(
		alTail(oo),
		"lv_om",
		"i64",
		"l.and",
		[]any{
			alHead(oo),
			[]any{alSym("imm-i"), func() any { if alTruthy(dotP) { return -2147483648 }; return -65536 }()},
		},
		fx,
	)
	chk := func() any {
		if alTruthy(dotP) {
			ro := xaAirOptLvRed4I32([]any{alSym("var"), vrN}, "l.or", alTail(om), fx)
			rm := xaAirOptLoopEmit(
				alTail(ro),
				"lv_rm",
				"i64",
				"l.and",
				[]any{alHead(ro), []any{alSym("imm-i"), -65536}},
				fx,
			)
			return xaAirOptLoopEmit(alTail(rm), "lv_ob", "i64", "l.or", []any{alHead(om), alHead(rm)}, fx)
		} else {
			return om
		}
	}()
	ok := xaAirOptLoopEmit(
		alTail(chk),
		"lv_ok",
		"b1",
		"l.eq",
		[]any{alHead(chk), []any{alSym("imm-i"), 0}},
		fx,
	)
	return xaAirMkBlk(
		-1,
		veNm,
		append(eps0, epx),
		xaAirListToVec(reverse(alVecRef(alTail(ok), 0))),
		xaAirMkTerm(
			"br",
			[]any{
				alHead(ok),
				[]any{alSym("blk-ref"), alVecRef(lp, 5), remArgs},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		),
		nil,
	)
}

// Classifies `(br (cmp c0 c1) (J t-arg) (J f-arg))` as `("v.min" . acc-first-p)` or `("v.max" . acc-first-p)`, or nil.
func xaAirOptLvMmDir(cop any, c0 any, c1 any, xCmp any, aCmp any, tIsX any) any {
	ltP := (alEqual(cop, "l.lt") || alEqual(cop, "l.le") || alEqual(cop, "olt"))
	gtP := (alEqual(cop, "l.gt") || alEqual(cop, "l.ge") || alEqual(cop, "ogt"))
	if (alTruthy(tIsX) && alEqual(c0, xCmp) && alEqual(c1, aCmp)) {
		if alTruthy(ltP) {
			return alCons("v.min", nil)
		} else if alTruthy(gtP) {
			return alCons("v.max", nil)
		} else {
			return nil
		}
	} else if (alTruthy(tIsX) && alEqual(c0, aCmp) && alEqual(c1, xCmp)) {
		if alTruthy(gtP) {
			return alCons("v.min", nil)
		} else if alTruthy(ltP) {
			return alCons("v.max", nil)
		} else {
			return nil
		}
	} else if ((!alTruthy(tIsX)) && alEqual(c0, aCmp) && alEqual(c1, xCmp)) {
		if alTruthy(ltP) {
			return alCons("v.min", true)
		} else if alTruthy(gtP) {
			return alCons("v.max", true)
		} else {
			return nil
		}
	} else if ((!alTruthy(tIsX)) && alEqual(c0, xCmp) && alEqual(c1, aCmp)) {
		if alTruthy(gtP) {
			return alCons("v.min", true)
		} else if alTruthy(ltP) {
			return alCons("v.max", true)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from a `br` diamond or if-converted `l.select` latch.
func xaAirOptLvIntMmBr(cblk any, lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	cterm := xaAirBlkTerm(cblk)
	cargs := func() any { if (cterm == nil) { return nil }; return xaAirTermArgs(cterm) }()
	lbid := alVecRef(lp, 3)
	lblk := alVecRef(blocks, lbid)
	lps := xaAirBlkParams(lblk)
	if ((!(cterm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(cterm)), "jump")) {
		return xaAirOptLvIntMmSel(cblk, lp, iv, fx)
	} else if (!((!(cterm == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(cterm)), "br") &&
		(xaListLen(cargs) == 3) &&
		(xaListLen(lps) == 1) &&
		(alLen(xaAirBlkInsts(lblk)) == 0) &&
		alEqual(nth(1, nth(1, cargs)), xaAirBlkName(lblk)) &&
		alEqual(nth(1, nth(2, cargs)), xaAirBlkName(lblk)) &&
		(xaListLen(nth(2, nth(1, cargs))) == 1) &&
		(xaListLen(nth(2, nth(2, cargs))) == 1))) {
		return nil
	} else {
		cop := xaAirOptLoopDefOp(nth(0, cargs), fx)
		ca := xaAirOptLoopDefArgs(nth(0, cargs), fx)
		ta := alHead(nth(2, nth(1, cargs)))
		fa := alHead(nth(2, nth(2, cargs)))
		hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
		aidx := xaAirOptLvFindLatchParam(hps, 0, nth(0, alHead(lps)), lp)
		if ((aidx < 0) ||
			(aidx == alVecRef(iv, 0)) ||
			(!(xaListLen(ca) == 2)) ||
			(!(alTruthy(xaAirOptLvOtherInvP(hps, 0, alVecRef(iv, 0), []any{aidx}, lp, fx))))) {
			return nil
		} else {
			p := nth(aidx, hps)
			pn := nth(0, p)
			aval := alEqual(nth(1, p), "val")
			tIsA := alEqual(ta, []any{alSym("var"), pn})
			fIsA := alEqual(fa, []any{alSym("var"), pn})
			if (!((alEqual(nth(1, p), "i64") || (alTruthy(aval) && alTruthy(xaAirOptLoopFixParamP(pn, lp, fx)))) &&
				((alTruthy(tIsA) && (!alTruthy(fIsA))) || (alTruthy(fIsA) && (!alTruthy(tIsA)))))) {
				return nil
			} else {
				return []any{
					cop,
					nth(0, ca),
					nth(1, ca),
					func() any { if alTruthy(fIsA) { return ta }; return fa }(),
					fIsA,
					aidx,
					aval,
					pn,
				}
			}
		}
	}
}

// Finds the header parameter index whose latch arg is `(var vn)`, or -1.
func xaAirOptLvFindLatchParam(hps any, k int64, vn any, lp any) any {
	if (hps == nil) {
		return -1
	} else if alEqual(nth(k, alVecRef(lp, 6)), []any{alSym("var"), vn}) {
		return k
	} else {
		return xaAirOptLvFindLatchParam(alTail(hps), alWrap((k + 1)), vn, lp)
	}
}

// Recognizes an `i32-vec` or `i64-vec` `min`/`max` reduction (direct 2/3-block or `i64` `chk61` 3/4/6/7-block): returns
// `#(ety vop src aidx aval chk61)` or nil.
func xaAirOptLvMatchIntMm(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	bids := alVecRef(lp, 2)
	nb := xaListLen(bids)
	tbid := alGet(blkidx, nth(1, alVecRef(iv, 6)))
	tblk := func() any { if numberp(tbid) { return alVecRef(blocks, tbid) }; return nil }()
	dres := func() any {
		if (((nb == 2) || (nb == 3)) &&
			(!(tblk == nil)) &&
			alTruthy(xaAirOptLvPureBlkP(tblk)) &&
			alEq((nb == 2), (tbid == alVecRef(lp, 3))) &&
			alEqual(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0), alCons(1, 0))) {
			b := xaAirOptLvIntMmBr(tblk, lp, iv, fx)
			if (b == nil) {
				return nil
			} else {
				xv := nth(3, b)
				aval := nth(6, b)
				pn := nth(7, b)
				xb := func() any { if alTruthy(aval) { return func() any { if alEqual(xaAirOptLoopDefOp(xv, fx), "l.fix.word") { return alHead(xaAirOptLoopDefArgs(xv, fx)) }; return nil }() }; return xv }()
				aCmp := func() any {
					if alTruthy(xaAirOptLoopXP(nth(1, b), pn, aval, fx)) {
						return nth(1, b)
					} else if alTruthy(xaAirOptLoopXP(nth(2, b), pn, aval, fx)) {
						return nth(2, b)
					} else {
						return nil
					}
				}()
				dir := func() any { if ((xb == nil) || (aCmp == nil)) { return nil }; return xaAirOptLvMmDir(nth(0, b), nth(1, b), nth(2, b), xb, aCmp, nth(4, b)) }()
				s32 := func() any { if (dir == nil) { return nil }; return xaAirOptLvI32Load(xb, aval, lp, iv, fx) }()
				s64 := func() any {
					if ((dir == nil) || (!(s32 == nil))) {
						return nil
					} else {
						el := func() any {
							if alTruthy(aval) {
								if (alEqual(xaAirOptLoopDefOp(xb, fx), "l.shl") &&
									alEqual(nth(1, xaAirOptLoopDefArgs(xb, fx)), []any{alSym("imm-i"), 3})) {
									return nth(0, xaAirOptLoopDefArgs(xb, fx))
								} else {
									return nil
								}
							} else {
								return xb
							}
						}()
						if (el == nil) {
							return nil
						} else {
							return xaAirOptLvLoadxOp(el, "i64", 8, 11, "i64-vec", lp, iv, fx)
						}
					}
				}()
				if (!(s32 == nil)) {
					return []any{"i32", alHead(dir), s32, nth(5, b), aval, nil}
				} else if (!(s64 == nil)) {
					return []any{"i64", alHead(dir), s64, nth(5, b), aval, nil}
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}()
	if (!(dres == nil)) {
		return dres
	} else if (((nb == 3) || (nb == 4) || (nb == 6) || (nb == 7)) &&
		(!(tblk == nil)) &&
		alTruthy(xaAirOptLvNoncoldPureP(bids, blocks)) &&
		alEqual(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0), alCons(1, 0))) {
		return xaAirOptLvMatchI64MmChk61(tblk, lp, iv, fx)
	} else {
		return nil
	}
}

// Recognizes the 6/7-block (or 3/4-block direct-trap) user-level `i64-vec-ref` `min`/`max` reduction with 61-bit fixnum check.
func xaAirOptLvMatchI64MmChk61(tblk any, lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	nb := xaListLen(alVecRef(lp, 2))
	tterm := xaAirBlkTerm(tblk)
	br61 := func() any { if ((!(tterm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br")) { return xaAirOptLvChk61Branch(xaAirTermArgs(tterm), lp, iv, fx) }; return nil }()
	if (br61 == nil) {
		return nil
	} else {
		src := nth(0, br61)
		shOp := nth(1, br61)
		okb := nth(2, br61)
		slb := nth(3, br61)
		if (!((!(src == nil)) &&
			numberp(okb) &&
			numberp(slb) &&
			alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, slb)), "cold")))) {
			return nil
		} else if (((nb == 3) || (nb == 4)) &&
			alEq((nb == 3), (okb == alVecRef(lp, 3))) &&
			alTruthy(xaAirOptLvTrapBlkP(slb, blocks))) {
			b := xaAirOptLvIntMmBr(alVecRef(blocks, okb), lp, iv, fx)
			if ((b == nil) ||
				(!(alTruthy(nth(6, b)))) ||
				(!(alEqual(xaAirOptLoopDefOp(nth(3, b), fx), "l.fix.word") &&
					alEqual(xaAirOptLoopDefArgs(nth(3, b), fx), []any{shOp})))) {
				return nil
			} else {
				aCmp := func() any {
					if alTruthy(xaAirOptLoopXP(nth(1, b), nth(7, b), true, fx)) {
						return nth(1, b)
					} else if alTruthy(xaAirOptLoopXP(nth(2, b), nth(7, b), true, fx)) {
						return nth(2, b)
					} else {
						return nil
					}
				}()
				dir := func() any { if (aCmp == nil) { return nil }; return xaAirOptLvMmDir(nth(0, b), nth(1, b), nth(2, b), shOp, aCmp, nth(4, b)) }()
				if (dir == nil) {
					return nil
				} else {
					return []any{"i64", alHead(dir), src, nth(5, b), true, true}
				}
			}
		} else if (!((nb == 6) || (nb == 7))) {
			return nil
		} else {
			okt := xaAirBlkTerm(alVecRef(blocks, okb))
			okRef := func() any { if ((!(okt == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(okt)), "jump")) { return alHead(xaAirTermArgs(okt)) }; return nil }()
			okArg := func() any { if ((!(okRef == nil)) && (xaListLen(nth(2, okRef)) == 1)) { return alHead(nth(2, okRef)) }; return nil }()
			okBox := ((!(okArg == nil)) &&
				alEqual(xaAirOptLoopDefOp(okArg, fx), "l.fix.word") &&
				alEqual(xaAirOptLoopDefArgs(okArg, fx), []any{shOp}))
			jbid := func() any { if alTruthy(okBox) { return alGet(blkidx, nth(1, okRef)) }; return nil }()
			jblk := func() any { if numberp(jbid) { return alVecRef(blocks, jbid) }; return nil }()
			jps := func() any { if (jblk == nil) { return nil }; return xaAirBlkParams(jblk) }()
			jterm := func() any { if (jblk == nil) { return nil }; return xaAirBlkTerm(jblk) }()
			jargs := func() any { if (jterm == nil) { return nil }; return xaAirTermArgs(jterm) }()
			cbid := func() any {
				if ((!(jblk == nil)) &&
					(xaListLen(jps) == 1) &&
					(!(jterm == nil)) &&
					alEqual(xaAirOptLicmOpstr(xaAirTermOp(jterm)), "br") &&
					alTruthy(xaAirOptLvTrapBlkP(alGet(blkidx, nth(1, nth(2, jargs))), blocks))) {
					return alGet(blkidx, nth(1, nth(1, jargs)))
				} else {
					return nil
				}
			}()
			rvar := func() any { if (numberp(cbid) && alEq((nb == 6), (cbid == alVecRef(lp, 3)))) { return xaAirOptLvFindValBits(xaAirBlkInsts(jblk), 0, alLen(xaAirBlkInsts(jblk)), nth(0, alHead(jps))) }; return nil }()
			if ((rvar == nil) || (!(alTruthy(xaAirOptLvFixTagCondP(nth(0, jargs), rvar, fx))))) {
				return nil
			} else {
				b := xaAirOptLvIntMmBr(alVecRef(blocks, cbid), lp, iv, fx)
				if ((b == nil) ||
					(!(alTruthy(nth(6, b)))) ||
					(!(alEqual(nth(3, b), []any{alSym("var"), nth(0, alHead(jps))})))) {
					return nil
				} else {
					aCmp := func() any {
						if alTruthy(xaAirOptLoopXP(nth(1, b), nth(7, b), true, fx)) {
							return nth(1, b)
						} else if alTruthy(xaAirOptLoopXP(nth(2, b), nth(7, b), true, fx)) {
							return nth(2, b)
						} else {
							return nil
						}
					}()
					dir := func() any { if (aCmp == nil) { return nil }; return xaAirOptLvMmDir(nth(0, b), nth(1, b), nth(2, b), rvar, aCmp, nth(4, b)) }()
					if (dir == nil) {
						return nil
					} else {
						return []any{"i64", alHead(dir), src, nth(5, b), true, true}
					}
				}
			}
		}
	}
}

// Emits the 4-wide `v4i32` or 2-wide `v2i64` `min`/`max` reduction loop: returns `(new-fn . vhdr-name)` or nil.
func xaAirOptLvEmitIntMm(fn any, fx any, lp any, iv any, spec any) any {
	ety := alVecRef(spec, 0)
	vop := alVecRef(spec, 1)
	i32P := alEqual(ety, "i32")
	lanes := func() any { if alTruthy(i32P) { return 4 }; return 2 }()
	vty := []any{alSym("vec"), ety, lanes}
	chk61 := alVecRef(spec, 5)
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	am := alVecRef(dk, 2)
	pr := xaAirOptLvPreRange(lp, iv, fx, dk, lanes)
	msrc := func() any { if (pr == nil) { return nil }; return xaAirOptLoopMat(alVecRef(spec, 2), lp, fx, am, alVecRef(pr, 4), 0) }()
	if (msrc == nil) {
		return nil
	} else {
		cl := xaAirOptLvChkLen(alHead(msrc), 3, alVecRef(pr, 3), alTail(msrc), fx)
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		va0 := func() any {
			if alTruthy(i32P) {
				return xaAirOptLoopEmit(
					alTail(cl),
					"lv_vi",
					vty,
					"v.broadcast",
					[]any{
						[]any{alSym("imm-type"), vty},
						[]any{
							alSym("imm-i"),
							func() any { if alEqual(vop, "v.min") { return 2147483647 }; return -2147483648 }(),
						},
					},
					fx,
				)
			} else {
				a0 := nth(alVecRef(spec, 3), dps)
				au := func() any {
					if alTruthy(alVecRef(spec, 4)) {
						ab := xaAirOptLoopEmit(alTail(cl), "lv_ab", "i64", "l.val.bits", []any{a0}, fx)
						return xaAirOptLoopEmit(
							alTail(ab),
							"lv_au",
							"i64",
							"l.sar",
							[]any{alHead(ab), []any{alSym("imm-i"), 3}},
							fx,
						)
					} else {
						return alCons(a0, alTail(cl))
					}
				}()
				return xaAirOptLoopEmit(
					alTail(au),
					"lv_vi",
					vty,
					"v.broadcast",
					[]any{[]any{alSym("imm-type"), vty}, alHead(au)},
					fx,
				)
			}
		}()
		vb := func() any {
			if alTruthy(chk61) {
				return xaAirOptLoopEmit(
					alTail(va0),
					"lv_vb",
					vty,
					"v.broadcast",
					[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 1152921504606846976}},
					fx,
				)
			} else {
				return alCons(nil, alTail(va0))
			}
		}()
		vz := func() any {
			if alTruthy(chk61) {
				return xaAirOptLoopEmit(
					alTail(vb),
					"lv_vz",
					vty,
					"v.broadcast",
					[]any{[]any{alSym("imm-type"), vty}, []any{alSym("imm-i"), 0}},
					fx,
				)
			} else {
				return alCons(nil, alTail(vb))
			}
		}()
		all := xaAirOptLoopAll(alCons(alHead(cl), alVecRef(pr, 0)), alTail(vz), fx)
		tk0 := alVecRef(alTail(all), 1)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), tk0)
		veNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_ve", 0, alVecRef(fx, 1), alPut(tk0, vbNm, true))
		tk1 := alPut(alPut(tk0, vbNm, true), veNm, true)
		vaN := xaAirOptLicmFresh("lv_va", "_", 0, alVecRef(fx, 2), tk1)
		voN := func() any { if alTruthy(chk61) { return xaAirOptLicmFresh("lv_vo", "_", 0, alVecRef(fx, 2), alPut(tk1, vaN, true)) }; return nil }()
		eps := func() any { if alTruthy(chk61) { return []any{[]any{vaN, vty}, []any{voN, vty}} }; return []any{[]any{vaN, vty}} }()
		tk2 := func() any { if alTruthy(chk61) { return alPut(alPut(tk1, vaN, true), voN, true) }; return alPut(tk1, vaN, true) }()
		vh := xaAirOptLvMkVhdr(lp, iv, fx, alVecRef(pr, 1), eps, vbNm, veNm, tk2)
		vbody := xaAirOptLvIntMmBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(3, vh),
			nth(4, vh),
			alHead(msrc),
			alHead(vb),
			iv,
			spec,
			vty,
			lanes,
			fx,
			nth(5, vh),
		)
		vexit := xaAirOptLvIntMmExit(veNm, lp, dps, spec, vty, fx, alTail(vbody))
		initE := func() any { if alTruthy(chk61) { return []any{alHead(va0), alHead(vz)} }; return []any{alHead(va0)} }()
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), append(dps, initE)},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		dblk := xaAirOptLoopDispBlk(dk, alTail(all), dterm)
		return alCons(xaAirOptLoopAssemble(
			fn,
			fx,
			lp,
			map[any]any{},
			[]any{dblk, nth(0, vh), alHead(vbody), vexit},
			alVecRef(dk, 0),
		), nth(1, vh))
	}
}

// Builds the `i32`/`i64` `min`/`max` reduction loop body: returns `(blk . taken)`.
func xaAirOptLvIntMmBody(vbNm any, vhNm any, hvars any, evars any, xv any, msrc any, vbias any, iv any, spec any, vty any, lanes int64, fx any, taken any) any {
	sc := func() any { if (lanes == 4) { return 4 }; return 8 }()
	ms0 := xaAirOptLoopMs(taken)
	off := xaAirOptLvByteOff(xv, iv, sc, 11, ms0, fx)
	ld := xaAirOptLoopEmit(
		alTail(off),
		"lv_ld",
		vty,
		"v.load",
		[]any{[]any{alSym("imm-type"), vty}, msrc, alHead(off)},
		fx,
	)
	va2 := xaAirOptLoopEmit(
		alTail(ld),
		"lv_va",
		vty,
		alVecRef(spec, 1),
		[]any{nth(0, evars), alHead(ld)},
		fx,
	)
	vo2 := func() any {
		if alTruthy(alVecRef(spec, 5)) {
			bt := xaAirOptLoopEmit(alTail(va2), "lv_bt", vty, "v.add", []any{alHead(ld), vbias}, fx)
			return xaAirOptLoopEmit(alTail(bt), "lv_vo", vty, "v.or", []any{nth(1, evars), alHead(bt)}, fx)
		} else {
			return alCons(nil, alTail(va2))
		}
	}()
	in := xaAirOptLvStepIv(xv, iv, lanes, alTail(vo2), fx)
	args1 := xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil)
	eargs := func() any { if alTruthy(alVecRef(spec, 5)) { return []any{alHead(va2), alHead(vo2)} }; return []any{alHead(va2)} }()
	blk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), vhNm, append(args1, eargs)}),
		nil,
	)
	return alCons(blk, alVecRef(alTail(in), 1))
}

// Emits scalar `i64` min/max of `a` and `b` via `l.lt`/`l.gt` + `l.select`: returns `(res . state)`.
func xaAirOptLvScImm(minP any, a any, b any, ms any, fx any) any {
	c := xaAirOptLoopEmit(
		ms,
		"lv_mc",
		"b1",
		func() any { if alTruthy(minP) { return "l.lt" }; return "l.gt" }(),
		[]any{a, b},
		fx,
	)
	return xaAirOptLoopEmit(alTail(c), "lv_ms", "i64", "l.select", []any{alHead(c), a, b}, fx)
}

// Builds the `i32`/`i64` `min`/`max` horizontal reduction + optional `chk61` exit block.
func xaAirOptLvIntMmExit(veNm any, lp any, dps any, spec any, vty any, fx any, taken any) any {
	i32P := alEqual(alVecRef(spec, 0), "i32")
	minP := alEqual(alVecRef(spec, 1), "v.min")
	chk61 := alVecRef(spec, 5)
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, taken)
	eps0 := xaAirOptLoopRenParams(hps, alHead(r), nil)
	hvs := xaAirOptLoopParamVars(eps0, nil)
	vaN := xaAirOptLicmFresh("lv_ea", "_", 0, alVecRef(fx, 2), alTail(r))
	tk1 := alPut(alTail(r), vaN, true)
	voN := func() any { if alTruthy(chk61) { return xaAirOptLicmFresh("lv_eo", "_", 0, alVecRef(fx, 2), tk1) }; return nil }()
	epx := func() any { if alTruthy(chk61) { return []any{[]any{vaN, vty}, []any{voN, vty}} }; return []any{[]any{vaN, vty}} }()
	ms0 := xaAirOptLoopMs(func() any { if alTruthy(chk61) { return alPut(tk1, voN, true) }; return tk1 }())
	e0 := func() any {
		if alTruthy(i32P) {
			return xaAirOptLvExtI32([]any{alSym("var"), vaN}, 0, ms0, fx)
		} else {
			return xaAirOptLoopEmit(
				ms0,
				"lv_e0",
				"i64",
				"v.extract",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), vaN}, []any{alSym("imm-i"), 0}},
				fx,
			)
		}
	}()
	e1 := func() any {
		if alTruthy(i32P) {
			return xaAirOptLvExtI32([]any{alSym("var"), vaN}, 1, alTail(e0), fx)
		} else {
			return xaAirOptLoopEmit(
				alTail(e0),
				"lv_e1",
				"i64",
				"v.extract",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), vaN}, []any{alSym("imm-i"), 1}},
				fx,
			)
		}
	}()
	r01 := xaAirOptLvScImm(minP, alHead(e0), alHead(e1), alTail(e1), fx)
	rd := func() any {
		if alTruthy(i32P) {
			e2 := xaAirOptLvExtI32([]any{alSym("var"), vaN}, 2, alTail(r01), fx)
			e3 := xaAirOptLvExtI32([]any{alSym("var"), vaN}, 3, alTail(e2), fx)
			r23 := xaAirOptLvScImm(minP, alHead(e2), alHead(e3), alTail(e3), fx)
			return xaAirOptLvScImm(minP, alHead(r01), alHead(r23), alTail(r23), fx)
		} else {
			return r01
		}
	}()
	aidx := alVecRef(spec, 3)
	av := nth(aidx, hvs)
	comb := func() any {
		if alTruthy(alVecRef(spec, 4)) {
			r8 := xaAirOptLoopEmit(
				alTail(rd),
				"lv_r8",
				"i64",
				"l.shl",
				[]any{alHead(rd), []any{alSym("imm-i"), 3}},
				fx,
			)
			ab := xaAirOptLoopEmit(alTail(r8), "lv_ab", "i64", "l.val.bits", []any{av}, fx)
			ac := xaAirOptLvScImm(minP, alHead(r8), alHead(ab), alTail(ab), fx)
			return xaAirOptLoopEmit(alTail(ac), "lv_af", "val", "l.fix.word", []any{alHead(ac)}, fx)
		} else {
			return xaAirOptLvScImm(minP, alHead(rd), av, alTail(rd), fx)
		}
	}()
	remArgs := xaAirOptLvSetNth(hvs, aidx, alHead(comb), 0, nil)
	if (!alTruthy(chk61)) {
		return xaAirMkBlk(
			-1,
			veNm,
			append(eps0, epx),
			xaAirListToVec(reverse(alVecRef(alTail(comb), 0))),
			xaAirOptLoopJump([]any{alSym("blk-ref"), alVecRef(lp, 5), remArgs}),
			nil,
		)
	} else {
		o0 := xaAirOptLoopEmit(
			alTail(comb),
			"lv_o0",
			"i64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), voN}, []any{alSym("imm-i"), 0}},
			fx,
		)
		o1 := xaAirOptLoopEmit(
			alTail(o0),
			"lv_o1",
			"i64",
			"v.extract",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), voN}, []any{alSym("imm-i"), 1}},
			fx,
		)
		oo := xaAirOptLoopEmit(alTail(o1), "lv_oo", "i64", "l.or", []any{alHead(o0), alHead(o1)}, fx)
		om := xaAirOptLoopEmit(
			alTail(oo),
			"lv_om",
			"i64",
			"l.and",
			[]any{alHead(oo), []any{alSym("imm-i"), -2305843009213693952}},
			fx,
		)
		ok := xaAirOptLoopEmit(
			alTail(om),
			"lv_ok",
			"b1",
			"l.eq",
			[]any{alHead(om), []any{alSym("imm-i"), 0}},
			fx,
		)
		return xaAirMkBlk(
			-1,
			veNm,
			append(eps0, epx),
			xaAirListToVec(reverse(alVecRef(alTail(ok), 0))),
			xaAirMkTerm(
				"br",
				[]any{
					alHead(ok),
					[]any{alSym("blk-ref"), alVecRef(lp, 5), remArgs},
					[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
				},
				nil,
				nil,
			),
			nil,
		)
	}
}

// Match one element-first `f64`/`f32` `min`/`max` op on `(var pn)`: `(list vop xop)` for `l.fmin`/`l.fmax` or `l.select`.
// local
func xaAirOptLvFmm2Op(la any, pn any, fx any) any {
	op := xaAirOptLoopDefOp(la, fx)
	args := xaAirOptLoopDefArgs(la, fx)
	av := []any{alSym("var"), pn}
	if ((alEqual(op, "l.fmin") || alEqual(op, "l.fmax")) &&
		(xaListLen(args) == 2) &&
		alEqual(nth(1, args), av)) {
		return []any{
			func() any { if alEqual(op, "l.fmin") { return "v.min" }; return "v.max" }(),
			nth(0, args),
		}
	} else if (alEqual(op, "l.select") &&
		(xaListLen(args) == 3) &&
		alEqual(xaAirOptLoopDefOp(nth(0, args), fx), "l.fcmp")) {
		fa := xaAirOptLoopDefArgs(nth(0, args), fx)
		cc := func() any { if ((xaListLen(fa) == 3) && pairp(nth(0, fa)) && alEq(alHead(nth(0, fa)), alSym("imm-sym"))) { return alStr(nth(1, nth(0, fa))) }; return nil }()
		tIsA := alEqual(nth(1, args), av)
		fIsA := alEqual(nth(2, args), av)
		xop := func() any {
			if (alTruthy(fIsA) && (!alTruthy(tIsA))) {
				return nth(1, args)
			} else if (alTruthy(tIsA) && (!alTruthy(fIsA))) {
				return nth(2, args)
			} else {
				return nil
			}
		}()
		dir := func() any { if ((alEqual(cc, "olt") || alEqual(cc, "ogt")) && (!(xop == nil))) { return xaAirOptLvMmDir(cc, nth(1, fa), nth(2, fa), xop, av, fIsA) }; return nil }()
		if ((!(dir == nil)) && (!alTruthy(alTail(dir)))) {
			return []any{alHead(dir), xop}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Match `(l.loadx (type f64) base idx sc 11|19)` at lane `delta` (0 or 1) for unit-stride or 2x-unrolled `min`/`max`.
// local
func xaAirOptLvFmm2Ld(xop any, delta int64, lp any, iv any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(xop)) { return xaAirOptLoopDef(nth(1, xop), fx) }; return nil }()
	as := func() any { if ((!(ins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.loadx")) { return xaAirInstArgs(ins) }; return nil }()
	pval := alVecRef(iv, 2)
	unit := func() any { if alTruthy(pval) { return 8 }; return 1 }()
	sc := func() any { if (xaListLen(as) == 5) { return xaAirOptLoopImm(nth(3, as)) }; return nil }()
	disp := func() any { if (xaListLen(as) == 5) { return xaAirOptLoopImm(nth(4, as)) }; return nil }()
	idx := func() any { if (xaListLen(as) == 5) { return nth(2, as) }; return nil }()
	idxOk := func() any {
		if (delta == 0) {
			return alAnd(alEqual(disp, 11), func() any { return xaAirOptLvIdxOkP(idx, sc, 8, iv, fx) })
		} else if (alEqual(disp, 19) && alTruthy(xaAirOptLvIdxOkP(idx, sc, 8, iv, fx))) {
			return true
		} else if (alEqual(disp, 11) &&
			alEqual(sc, func() any { if alTruthy(pval) { return 1 }; return 8 }()) &&
			alEqual(xaAirOptLoopDefOp(idx, fx), "l.add")) {
			ia := xaAirOptLoopDefArgs(idx, fx)
			return alAnd(
				(xaListLen(ia) == 2),
				func() any {
					return alOr(
						alAnd(
							alEqual(xaAirOptLoopImm(nth(1, ia)), unit),
							func() any {
								return xaAirOptLvIdxOkP(nth(0, ia), sc, 8, iv, fx)
							},
						),
						func() any {
							return alAnd(
								alEqual(xaAirOptLoopImm(nth(0, ia)), unit),
								func() any {
									return xaAirOptLvIdxOkP(nth(1, ia), sc, 8, iv, fx)
								},
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	}()
	if (alTruthy(idxOk) &&
		pairp(nth(0, as)) &&
		alEq(alHead(nth(0, as)), alSym("imm-type")) &&
		alEqual(alStr(nth(1, nth(0, as))), "f64") &&
		alTruthy(xaAirOptLicmVarP(nth(1, as))) &&
		alTruthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1, nth(1, as)), alVecRef(fx, 2)), "f64-vec")) &&
		alTruthy(xaAirOptLoopInvP(nth(1, as), lp, fx))) {
		return nth(1, as)
	} else {
		return nil
	}
}

// Match 2x-unrolled same-acc `min(x[i+1], min(x[i], acc))` (or `max`) returning `(list "f64" vop src)` or nil.
// local
func xaAirOptLvFmm2S2(la any, pn any, lp any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(la, fx)
	args := xaAirOptLoopDefArgs(la, fx)
	vop := func() any {
		if alEqual(op, "l.fmin") {
			return "v.min"
		} else if alEqual(op, "l.fmax") {
			return "v.max"
		} else {
			return nil
		}
	}()
	s1 := func() any { if ((!(vop == nil)) && (xaListLen(args) == 2)) { return xaAirOptLvFmm2Ld(nth(0, args), 1, lp, iv, fx) }; return nil }()
	m0 := func() any { if (s1 == nil) { return nil }; return xaAirOptLvFmm2Op(nth(1, args), pn, fx) }()
	s0 := func() any { if ((!(m0 == nil)) && alEqual(alHead(m0), vop)) { return xaAirOptLvFmm2Ld(nth(1, m0), 0, lp, iv, fx) }; return nil }()
	if ((!(s0 == nil)) && alEqual(s0, s1)) {
		return []any{"f64", vop, s0}
	} else {
		return nil
	}
}

// Scan 2-block header params for 1..4 element-first `f64`/`f32` `min`/`max` accumulators (and proven caches): spec or nil.
// local
func xaAirOptLvFindFmm2All(hps any, k int64, step2P any, cmap any, lp any, iv any, fx any, ety any, items any, cidxs any) any {
	if (hps == nil) {
		if (pairp(items) && (xaListLen(items) <= 4) && alTruthy(xaAirOptLvFmmCidxsOkP(cidxs, items))) {
			return []any{
				ety,
				reverse(items),
				reverse(cidxs),
				func() any {
					if alTruthy(step2P) {
						return 1
					} else if alEqual(ety, "f32") {
						return 4
					} else {
						return 2
					}
				}(),
			}
		} else {
			return nil
		}
	} else {
		p := alHead(hps)
		pn := nth(0, p)
		la := nth(k, alVecRef(lp, 6))
		if ((k == alVecRef(iv, 0)) || alEqual(la, []any{alSym("var"), pn})) {
			return xaAirOptLvFindFmm2All(alTail(hps), alWrap((k + 1)), step2P, cmap, lp, iv, fx, ety, items, cidxs)
		} else if (alHas(cmap, k) && alTruthy(xaAirOptLvFmmCacheLaOkP(la, pn, alGet(cmap, k), lp, fx))) {
			return xaAirOptLvFindFmm2All(
				alTail(hps),
				alWrap((k + 1)),
				step2P,
				cmap,
				lp,
				iv,
				fx,
				ety,
				items,
				alCons(alCons(k, alGet(cmap, k)), cidxs),
			)
		} else if (!(alEqual(nth(1, p), "f64"))) {
			return nil
		} else if alTruthy(step2P) {
			m2 := xaAirOptLvFmm2S2(la, pn, lp, iv, fx)
			if ((m2 == nil) || ((!(ety == nil)) && (!(alEqual(ety, "f64"))))) {
				return nil
			} else {
				return xaAirOptLvFindFmm2All(
					alTail(hps),
					alWrap((k + 1)),
					step2P,
					cmap,
					lp,
					iv,
					fx,
					"f64",
					alCons([]any{nth(1, m2), nth(2, m2), k}, items),
					cidxs,
				)
			}
		} else {
			m1 := xaAirOptLvFmm2Op(la, pn, fx)
			s64 := func() any { if (m1 == nil) { return nil }; return xaAirOptLvLoadxOp(nth(1, m1), "f64", 8, 11, "f64-vec", lp, iv, fx) }()
			s32 := func() any { if ((m1 == nil) || (!(s64 == nil))) { return nil }; return xaAirOptLvF32Load(nth(1, m1), lp, iv, fx) }()
			nt := func() any {
				if (!(s64 == nil)) {
					return "f64"
				} else if (!(s32 == nil)) {
					return "f32"
				} else {
					return nil
				}
			}()
			src := func() any { if (!(s64 == nil)) { return s64 }; return s32 }()
			if ((nt == nil) || ((!(ety == nil)) && (!(alEqual(ety, nt))))) {
				return nil
			} else {
				return xaAirOptLvFindFmm2All(
					alTail(hps),
					alWrap((k + 1)),
					step2P,
					cmap,
					lp,
					iv,
					fx,
					nt,
					alCons([]any{alHead(m1), src, k}, items),
					cidxs,
				)
			}
		}
	}
}

// Recognizes 1..4 element-first `f64-vec`/`f32-vec` `min`/`max` reductions (2-block `l.fmin`/`l.fmax`/`l.select`,
// including 2x-unrolled `step=2` and multi-value `(values lo hi ...)`, or 3-block `br l.fcmp`): `#(ety items cidxs step-k)`.
func xaAirOptLvMatchFltMm(lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	bids := alVecRef(lp, 2)
	nb := xaListLen(bids)
	unit := func() any { if alTruthy(alVecRef(iv, 2)) { return 8 }; return 1 }()
	step2P := (alVecRef(iv, 5) == alWrap((2 * unit)))
	tbid := alGet(blkidx, nth(1, alVecRef(iv, 6)))
	tblk := func() any { if numberp(tbid) { return alVecRef(blocks, tbid) }; return nil }()
	mc := func() any { if ((!(tblk == nil)) && alTruthy(xaAirOptLvPureBlkP(tblk))) { return xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)), 0, 0) }; return nil }()
	if (!(((nb == 2) || ((nb == 3) && (!alTruthy(step2P)))) &&
		pairp(mc) &&
		(alHead(mc) >= 1) &&
		(alTail(mc) == 0))) {
		return nil
	} else if (nb == 2) {
		if (alHead(mc) > 4) {
			return nil
		} else {
			hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
			cmap := xaAirOptLvMvCacheMap(lp, iv, fx)
			return xaAirOptLvFindFmm2All(hps, 0, step2P, cmap, lp, iv, fx, nil, nil, nil)
		}
	} else if (alHead(mc) == 1) {
		return xaAirOptLvMatchFltMm3b(tblk, lp, iv, fx)
	} else {
		return nil
	}
}

// Matches a 3-block element-first `br (l.fcmp olt/ogt ...)` float reduction loop; a second latch value `cidx` is
// accepted only as the proven boxed-`f64` cache of the accumulator (xa-air-opt-lv-fmm-cache-p), never as an argmin
// index, flag or other loop-carried value the vector exit would clobber.
func xaAirOptLvMatchFltMm3b(tblk any, lp any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	lbid := alVecRef(lp, 3)
	lblk := alVecRef(blocks, lbid)
	lps := xaAirBlkParams(lblk)
	nlps := xaListLen(lps)
	tterm := xaAirBlkTerm(tblk)
	targs := func() any { if (tterm == nil) { return nil }; return xaAirTermArgs(tterm) }()
	if (!((!(tterm == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "br") &&
		(xaListLen(targs) == 3) &&
		(alLen(xaAirBlkInsts(lblk)) == 0) &&
		((nlps == 1) || (nlps == 2)) &&
		alEqual(nth(1, nth(1, targs)), xaAirBlkName(lblk)) &&
		alEqual(nth(1, nth(2, targs)), xaAirBlkName(lblk)) &&
		alEqual(xaAirOptLoopDefOp(nth(0, targs), fx), "l.fcmp"))) {
		return nil
	} else {
		fa := xaAirOptLoopDefArgs(nth(0, targs), fx)
		cc := func() any { if ((xaListLen(fa) == 3) && pairp(nth(0, fa)) && alEq(alHead(nth(0, fa)), alSym("imm-sym"))) { return alStr(nth(1, nth(0, fa))) }; return nil }()
		tAs := nth(2, nth(1, targs))
		fAs := nth(2, nth(2, targs))
		hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
		aidx := xaAirOptLvFindLatchParam(hps, 0, nth(0, nth(0, lps)), lp)
		cidx := func() any { if (nlps == 2) { return xaAirOptLvFindLatchParam(hps, 0, nth(0, nth(1, lps)), lp) }; return -1 }()
		okIs := func() any { if (cidx >= 0) { return []any{aidx, cidx} }; return []any{aidx} }()
		if (!((alEqual(cc, "olt") || alEqual(cc, "ogt")) &&
			(aidx >= 0) &&
			(!(aidx == alVecRef(iv, 0))) &&
			alEqual(nth(1, nth(aidx, hps)), "f64") &&
			((cidx < 0) || alEqual(nth(1, nth(cidx, hps)), "val")) &&
			alTruthy(xaAirOptLvOtherInvP(hps, 0, alVecRef(iv, 0), okIs, lp, fx)))) {
			return nil
		} else {
			anm := nth(0, nth(aidx, hps))
			tIsA := alEqual(nth(0, tAs), []any{alSym("var"), anm})
			fIsA := alEqual(nth(0, fAs), []any{alSym("var"), anm})
			xop := func() any {
				if (alTruthy(fIsA) && (!alTruthy(tIsA))) {
					return nth(0, tAs)
				} else if (alTruthy(tIsA) && (!alTruthy(fIsA))) {
					return nth(0, fAs)
				} else {
					return nil
				}
			}()
			dir := func() any { if (xop == nil) { return nil }; return xaAirOptLvMmDir(cc, nth(1, fa), nth(2, fa), xop, []any{alSym("var"), anm}, fIsA) }()
			s64 := func() any { if ((dir == nil) || alTruthy(alTail(dir))) { return nil }; return xaAirOptLvLoadxOp(xop, "f64", 8, 11, "f64-vec", lp, iv, fx) }()
			s32 := func() any { if ((dir == nil) || alTruthy(alTail(dir)) || (!(s64 == nil))) { return nil }; return xaAirOptLvF32Load(xop, lp, iv, fx) }()
			if ((s64 == nil) && (s32 == nil)) {
				return nil
			} else if ((cidx >= 0) && (!(alTruthy(xaAirOptLvFmmCacheP(cidx, aidx, fIsA, tAs, fAs, lp, iv, fx))))) {
				return nil
			} else if (!(s64 == nil)) {
				return []any{
					"f64",
					[]any{[]any{alHead(dir), s64, aidx}},
					func() any { if (cidx >= 0) { return []any{alCons(cidx, aidx)} }; return nil }(),
					2,
				}
			} else {
				return []any{
					"f32",
					[]any{[]any{alHead(dir), s32, aidx}},
					func() any { if (cidx >= 0) { return []any{alCons(cidx, aidx)} }; return nil }(),
					4,
				}
			}
		}
	}
}

// True when the second latch value (header parameter `cidx`) is the boxed-`f64` cache h2l keeps beside the unboxed
// accumulator `aidx`, the only value the vector exit may reset to nil: the loop enters with a box whose payload the
// accumulator loads, the winning edge passes nil and the other edge the cache unchanged (so the cache is nil or a box
// of the accumulator's bits), and the exit only re-boxes the accumulator when it is nil (xa-air-opt-lv-fmm-rebox-p).
func xaAirOptLvFmmCacheP(cidx int64, aidx int64, fIsA any, tAs any, fAs any, lp any, iv any, fx any) any {
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	cnm := nth(0, nth(cidx, hps))
	win := func() any { if alTruthy(fIsA) { return tAs }; return fAs }()
	keep := func() any { if alTruthy(fIsA) { return fAs }; return tAs }()
	pc := nth(cidx, alVecRef(lp, 7))
	pacc := nth(aidx, alVecRef(lp, 7))
	la := xaAirOptLoopDefArgs(pacc, fx)
	return alAnd(
		(xaListLen(win) == 2),
		func() any {
			return alAnd(
				(xaListLen(keep) == 2),
				func() any {
					return alAnd(
						alEqual(nth(1, keep), []any{alSym("var"), cnm}),
						func() any {
							return alAnd(
								alEqual(xaAirOptLoopDefOp(nth(1, win), fx), "h.const"),
								func() any {
									return alAnd(
										alEqual(xaAirOptLoopDefArgs(nth(1, win), fx), []any{[]any{alSym("imm-nil")}}),
										func() any {
											return alAnd(
												xaAirOptLicmVarP(pc),
												func() any {
													return alAnd(
														alEqual(xaAirOptLoopDefOp(pacc, fx), "l.load"),
														func() any {
															return alAnd(
																(xaListLen(la) == 3),
																func() any {
																	return alAnd(
																		pairp(nth(0, la)),
																		func() any {
																			return alAnd(
																				alEq(alHead(nth(0, la)), alSym("imm-type")),
																				func() any {
																					return alAnd(
																						alEqual(alStr(nth(1, nth(0, la))), "f64"),
																						func() any {
																							return alAnd(
																								alEqual(nth(1, la), pc),
																								func() any {
																									return alAnd(
																										alEqual(xaAirOptLoopImm(nth(2, la)), 3),
																										func() any {
																											return xaAirOptLvFmmReboxP(cnm, nth(0, nth(aidx, hps)), iv, fx)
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

// True when the loop exit E (the guard's exit edge, passing no values) is `(br (l.eq (l.val.bits C) 7) N R)` with R
// `(ret C)` and N returning a fresh box of accumulator `anm`, and the cache C (header parameter `cnm`) has no use in
// the function besides E, R and the keeping latch edge, so the result is the same `f64` whether C is nil or the box.
func xaAirOptLvFmmReboxP(cnm any, anm any, iv any, fx any) any {
	blocks := alVecRef(fx, 0)
	blkidx := alVecRef(fx, 1)
	eref := alVecRef(iv, 7)
	eb := alGet(blkidx, nth(1, eref))
	eblk := func() any { if numberp(eb) { return alVecRef(blocks, eb) }; return nil }()
	ins := func() any { if (eblk == nil) { return nil }; return xaAirBlkInsts(eblk) }()
	eterm := func() any { if (eblk == nil) { return nil }; return xaAirBlkTerm(eblk) }()
	ta := func() any { if (eterm == nil) { return nil }; return xaAirTermArgs(eterm) }()
	cv := []any{alSym("var"), cnm}
	return alAnd(
		(!(eblk == nil)),
		func() any {
			return alAnd(
				(nth(2, eref) == nil),
				func() any {
					return alAnd(
						(xaAirBlkParams(eblk) == nil),
						func() any {
							return alAnd(
								(alLen(ins) == 2),
								func() any {
									return alAnd(
										alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 0))), "l.val.bits"),
										func() any {
											return alAnd(
												alEqual(xaAirInstArgs(alVecRef(ins, 0)), []any{cv}),
												func() any {
													return alAnd(
														alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 1))), "l.eq"),
														func() any {
															return alAnd(
																alEqual(xaAirInstArgs(alVecRef(ins, 1)), []any{
																	[]any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 0))))},
																	[]any{alSym("imm-i"), 7},
																}),
																func() any {
																	return alAnd(
																		alEqual(xaAirOptLicmOpstr(xaAirTermOp(eterm)), "br"),
																		func() any {
																			return alAnd(
																				(xaListLen(ta) == 3),
																				func() any {
																					return alAnd(
																						alEqual(nth(0, ta), []any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 1))))}),
																						func() any {
																							return alAnd(
																								xaAirOptLoopRefP(nth(1, ta)),
																								func() any {
																									return alAnd(
																										xaAirOptLoopRefP(nth(2, ta)),
																										func() any {
																											return alAnd(
																												(nth(2, nth(1, ta)) == nil),
																												func() any {
																													return alAnd(
																														(nth(2, nth(2, ta)) == nil),
																														func() any {
																															return alAnd(
																																xaAirOptLvRetBlkP(alGet(blkidx, nth(1, nth(2, ta))), cv, blocks),
																																func() any {
																																	return alAnd(
																																		xaAirOptLvBoxBlkP(alGet(blkidx, nth(1, nth(1, ta))), anm, blocks),
																																		func() any {
																																			return (xaAirOptLvVarUses(blocks, 0, alLen(blocks), cv, 0) == 3)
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
}

// True when block id `bid` has no parameters or instructions and ends in `(ret v)` with `v` the operand `cv`.
func xaAirOptLvRetBlkP(bid any, cv any, blocks any) any {
	blk := func() any { if numberp(bid) { return alVecRef(blocks, bid) }; return nil }()
	term := func() any { if (blk == nil) { return nil }; return xaAirBlkTerm(blk) }()
	return ((!(term == nil)) &&
		(xaAirBlkParams(blk) == nil) &&
		(alLen(xaAirBlkInsts(blk)) == 0) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "ret") &&
		alEqual(xaAirTermArgs(term), []any{cv}))
}

// True when block id `bid` has no parameters and is exactly `p = alloc; store f64 p+8 <- anm; b = tag p 5; ret b`,
// the re-boxing of accumulator `anm`.
func xaAirOptLvBoxBlkP(bid any, anm any, blocks any) any {
	blk := func() any { if numberp(bid) { return alVecRef(blocks, bid) }; return nil }()
	ins := func() any { if (blk == nil) { return nil }; return xaAirBlkInsts(blk) }()
	term := func() any { if (blk == nil) { return nil }; return xaAirBlkTerm(blk) }()
	p := func() any { if ((!(ins == nil)) && (alLen(ins) == 3)) { return []any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 0))))} }; return nil }()
	sa := func() any { if (p == nil) { return nil }; return xaAirInstArgs(alVecRef(ins, 1)) }()
	return ((!(p == nil)) &&
		(!(term == nil)) &&
		(xaAirBlkParams(blk) == nil) &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 0))), "l.alloc") &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 1))), "l.store") &&
		(xaListLen(sa) == 4) &&
		pairp(nth(0, sa)) &&
		alEqual(alStr(nth(1, nth(0, sa))), "f64") &&
		alEqual(nth(1, sa), p) &&
		alEqual(xaAirOptLoopImm(nth(2, sa)), 8) &&
		alEqual(nth(3, sa), []any{alSym("var"), anm}) &&
		alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(ins, 2))), "l.tag") &&
		alEqual(xaAirInstArgs(alVecRef(ins, 2)), []any{p, []any{alSym("imm-i"), 5}}) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "ret") &&
		alEqual(xaAirTermArgs(term), []any{[]any{alSym("var"), nth(0, alHead(xaAirInstDsts(alVecRef(ins, 2))))}}))
}

// Number of operands equal to `cv` in the instructions and terminators (edge arguments included) of blocks b..nb-1.
func xaAirOptLvVarUses(blocks any, b int64, nb int64, cv any, acc int64) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		return xaAirOptLvVarUses(
			blocks,
			alWrap((b + 1)),
			nb,
			cv,
			xaAirOptLvTermUses(
				func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }(),
				cv,
				xaAirOptLvInstUses(insts, 0, alLen(insts), cv, acc),
			),
		)
	}
}

// Adds the operands equal to `cv` in the arguments.
func xaAirOptLvInstUses(insts any, i int64, n int64, cv any, acc int64) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptLvInstUses(
			insts,
			alWrap((i + 1)),
			n,
			cv,
			xaAirOptLvFlatUses(xaAirInstArgs(alVecRef(insts, i)), cv, acc),
		)
	}
}

// Adds the terminator operands equal to `cv` to a count, edge arguments of block references and switch arms included.
func xaAirOptLvTermUses(as any, cv any, acc int64) any {
	if (as == nil) {
		return acc
	} else if alTruthy(xaAirOptLoopRefP(alHead(as))) {
		return xaAirOptLvTermUses(alTail(as), cv, xaAirOptLvFlatUses(nth(2, alHead(as)), cv, acc))
	} else if (pairp(alHead(as)) &&
		alEq(alHead(alHead(as)), alSym("sw-arm")) &&
		alTruthy(xaAirOptLoopRefP(nth(2, alHead(as))))) {
		return xaAirOptLvTermUses(alTail(as), cv, xaAirOptLvFlatUses(nth(2, nth(2, alHead(as))), cv, acc))
	} else {
		return xaAirOptLvTermUses(
			alTail(as),
			cv,
			func() any { if alEqual(alHead(as), cv) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Adds the elements of the flat operand list `as` equal to `cv` to a count.
func xaAirOptLvFlatUses(as any, cv any, acc int64) any {
	if (as == nil) {
		return acc
	} else if alEqual(alHead(as), cv) {
		return xaAirOptLvFlatUses(alTail(as), cv, alWrap((acc + 1)))
	} else {
		return xaAirOptLvFlatUses(alTail(as), cv, acc)
	}
}

// Materialize & length-check each unique source vector of `items` into `smap` (`(str src) -> msrc`): `(list smap conds ms)` or nil.
// local
func xaAirOptLvFmmSrcs(items any, hi any, lp any, fx any, am any, smap any, conds any, ms any) any {
	if (items == nil) {
		return []any{smap, conds, ms}
	} else {
		src := nth(1, alHead(items))
		k := alStr(src)
		if alHas(smap, k) {
			return xaAirOptLvFmmSrcs(alTail(items), hi, lp, fx, am, smap, conds, ms)
		} else {
			msrc := xaAirOptLoopMat(src, lp, fx, am, ms, 0)
			if (msrc == nil) {
				return nil
			} else {
				cl := xaAirOptLvChkLen(alHead(msrc), 3, hi, alTail(msrc), fx)
				return xaAirOptLvFmmSrcs(
					alTail(items),
					hi,
					lp,
					fx,
					am,
					alPut(smap, k, alHead(msrc)),
					alCons(alHead(cl), conds),
					alTail(cl),
				)
			}
		}
	}
}

// Broadcast initial accumulators for `items` (with exact-`f32` guard when `f32-p`): `(list vinits conds ms)`.
// local
func xaAirOptLvFmmInits(items any, dps any, f32P any, vty any, fx any, vinits any, conds any, ms any) any {
	if (items == nil) {
		return []any{reverse(vinits), conds, ms}
	} else {
		a0 := nth(nth(2, alHead(items)), dps)
		if alTruthy(f32P) {
			sf := xaAirOptLoopEmit(ms, "lv_sf", "f32", "l.cvt.f32.f64", []any{a0}, fx)
			sb := xaAirOptLoopEmit(alTail(sf), "lv_sb", "f64", "l.cvt.f64.f32", []any{alHead(sf)}, fx)
			ce := xaAirOptLoopEmit(
				alTail(sb),
				"lv_se",
				"b1",
				"l.fcmp",
				[]any{[]any{alSym("imm-sym"), "oeq"}, alHead(sb), a0},
				fx,
			)
			va := xaAirOptLoopEmit(
				alTail(ce),
				"lv_vi",
				vty,
				"v.broadcast",
				[]any{[]any{alSym("imm-type"), vty}, alHead(sf)},
				fx,
			)
			return xaAirOptLvFmmInits(
				alTail(items),
				dps,
				f32P,
				vty,
				fx,
				alCons(alHead(va), vinits),
				alCons(alHead(ce), conds),
				alTail(va),
			)
		} else {
			va := xaAirOptLoopEmit(ms, "lv_vi", vty, "v.broadcast", []any{[]any{alSym("imm-type"), vty}, a0}, fx)
			return xaAirOptLvFmmInits(
				alTail(items),
				dps,
				f32P,
				vty,
				fx,
				alCons(alHead(va), vinits),
				conds,
				alTail(va),
			)
		}
	}
}

// Allocate fresh `(name vty)` params for `items`: `(eps . taken)`.
// local
func xaAirOptLvFmmEps(items any, vty any, fx any, taken any, acc any) any {
	if (items == nil) {
		return alCons(reverse(acc), taken)
	} else {
		nm := xaAirOptLicmFresh("lv_va", "_", 0, alVecRef(fx, 2), taken)
		return xaAirOptLvFmmEps(alTail(items), vty, fx, alPut(taken, nm, true), alCons([]any{nm, vty}, acc))
	}
}

// Emits the 2-wide `v2f64` or 4-wide `v4f32` `min`/`max` reduction loop for 1..4 accumulators with D1 trip filter and exact exit guard.
func xaAirOptLvEmitFltMm(fn any, fx any, lp any, iv any, spec any) any {
	ety := alVecRef(spec, 0)
	items := alVecRef(spec, 1)
	stepK := alVecRef(spec, 3)
	f32P := alEqual(ety, "f32")
	lanes := func() any { if alTruthy(f32P) { return 4 }; return 2 }()
	vty := []any{alSym("vec"), ety, lanes}
	dk := xaAirOptLoopDisp(lp, fx, map[any]any{})
	am := alVecRef(dk, 2)
	pr := xaAirOptLvPreRange(lp, iv, fx, dk, stepK)
	unit := func() any { if alTruthy(alVecRef(iv, 2)) { return 8 }; return 1 }()
	minD := alWrap((8 * unit))
	b0 := func() any { if (pr == nil) { return nil }; return xaAirOptLoopB0(iv, dk, alVecRef(pr, 4), fx) }()
	mt := func() any {
		if (b0 == nil) {
			return nil
		} else {
			return xaAirOptLoopEmit2(
				alTail(b0),
				"lv_mt",
				"i64",
				"lv_mo",
				"b1",
				"l.sub.ovf",
				[]any{alVecRef(pr, 2), []any{alSym("imm-i"), minD}},
				fx,
			)
		}
	}()
	mc := func() any { if (mt == nil) { return nil }; return xaAirOptLoopEmit(nth(2, mt), "lv_mc", "b1", "l.le", []any{alHead(b0), nth(0, mt)}, fx) }()
	nf := func() any { if (mc == nil) { return nil }; return xaAirOptLvUNoflags([]any{nth(1, mt)}, alTail(mc), fx, alCons(alHead(mc), alVecRef(pr, 0))) }()
	sr := func() any { if (nf == nil) { return nil }; return xaAirOptLvFmmSrcs(items, alVecRef(pr, 3), lp, fx, am, map[any]any{}, alHead(nf), alTail(nf)) }()
	if (sr == nil) {
		return nil
	} else {
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		prep := xaAirOptLvFmmInits(items, dps, f32P, vty, fx, nil, nth(1, sr), nth(2, sr))
		all := xaAirOptLoopAll(nth(1, prep), nth(2, prep), fx)
		tk0 := alVecRef(alTail(all), 1)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), tk0)
		veNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_ve", 0, alVecRef(fx, 1), alPut(tk0, vbNm, true))
		epr := xaAirOptLvFmmEps(items, vty, fx, alPut(alPut(tk0, vbNm, true), veNm, true), nil)
		vh := xaAirOptLvMkVhdr(lp, iv, fx, alVecRef(pr, 1), alHead(epr), vbNm, veNm, alTail(epr))
		vbody := xaAirOptLvFltMmBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(3, vh),
			nth(4, vh),
			nth(0, sr),
			iv,
			spec,
			vty,
			lanes,
			fx,
			nth(5, vh),
		)
		vexit := xaAirOptLvFltMmExit(veNm, lp, dps, spec, vty, fx, alTail(vbody))
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), append(dps, nth(0, prep))},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		dblk := xaAirOptLoopDispBlk(dk, alTail(all), dterm)
		return alCons(xaAirOptLoopAssemble(
			fn,
			fx,
			lp,
			map[any]any{},
			[]any{dblk, nth(0, vh), alHead(vbody), vexit},
			alVecRef(dk, 0),
		), nth(1, vh))
	}
}

// Emit shared `v.load`s and element-first `v.min`/`v.max` updates for `items`: `(new-vas . ms)`.
// local
func xaAirOptLvFmmSteps(items any, evars any, smap any, off any, vty any, ms any, fx any, acc any) any {
	if (items == nil) {
		return alCons(reverse(acc), ms)
	} else {
		it := alHead(items)
		k := alStr(nth(1, it))
		ld := func() any {
			if alHas(alVecRef(ms, 2), k) {
				return alCons(alGet(alVecRef(ms, 2), k), ms)
			} else {
				r := xaAirOptLoopEmit(
					ms,
					"lv_ld",
					vty,
					"v.load",
					[]any{[]any{alSym("imm-type"), vty}, alGet(smap, k), off},
					fx,
				)
				return alCons(alHead(r), []any{
					alVecRef(alTail(r), 0),
					alVecRef(alTail(r), 1),
					alPut(alVecRef(alTail(r), 2), k, alHead(r)),
				})
			}
		}()
		va2 := xaAirOptLoopEmit(alTail(ld), "lv_va", vty, nth(0, it), []any{alHead(ld), alHead(evars)}, fx)
		return xaAirOptLvFmmSteps(
			alTail(items),
			alTail(evars),
			smap,
			off,
			vty,
			alTail(va2),
			fx,
			alCons(alHead(va2), acc),
		)
	}
}

// Builds the element-first `f32`/`f64` `min`/`max` reduction loop body for 1..4 accumulators: returns `(blk . taken)`.
func xaAirOptLvFltMmBody(vbNm any, vhNm any, hvars any, evars any, xv any, smap any, iv any, spec any, vty any, lanes int64, fx any, taken any) any {
	sc := func() any { if (lanes == 4) { return 4 }; return 8 }()
	ms0 := xaAirOptLoopMs(taken)
	off := xaAirOptLvByteOff(xv, iv, sc, 11, ms0, fx)
	st := xaAirOptLvFmmSteps(alVecRef(spec, 1), evars, smap, alHead(off), vty, alTail(off), fx, nil)
	in := xaAirOptLvStepIv(xv, iv, alVecRef(spec, 3), alTail(st), fx)
	args1 := xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil)
	blk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), vhNm, append(args1, alHead(st))}),
		nil,
	)
	return alCons(blk, alVecRef(alTail(in), 1))
}

// Extracts lane `k` of `vop` (`f64` or `f32` widened to `f64`) and combines element-first with `acc` via `l.fmin`/`l.fmax`.
func xaAirOptLvFltMmLane(vop any, k int64, f32P any, sop any, acc any, ms any, fx any) any {
	e0 := xaAirOptLoopEmit(
		ms,
		"lv_el",
		func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
		"v.extract",
		[]any{
			[]any{alSym("imm-type"), func() any { if alTruthy(f32P) { return "f32" }; return "f64" }()},
			vop,
			[]any{alSym("imm-i"), k},
		},
		fx,
	)
	ef := func() any { if alTruthy(f32P) { return xaAirOptLoopEmit(alTail(e0), "lv_ew", "f64", "l.cvt.f64.f32", []any{alHead(e0)}, fx) }; return e0 }()
	return xaAirOptLoopEmit(alTail(ef), "lv_rd", "f64", sop, []any{alHead(ef), acc}, fx)
}

// Horizontally reduce each accumulator in `items` and collect reduced float results `rfs`: `(list hvs rfs ms)`.
// local
func xaAirOptLvFmmExAll(items any, evars any, f32P any, hvs any, rfs any, ms any, fx any) any {
	if (items == nil) {
		return []any{hvs, rfs, ms}
	} else {
		it := alHead(items)
		sop := func() any { if alEqual(nth(0, it), "v.min") { return "l.fmin" }; return "l.fmax" }()
		aidx := nth(2, it)
		vop := alHead(evars)
		r0 := xaAirOptLvFltMmLane(vop, 0, f32P, sop, nth(aidx, hvs), ms, fx)
		r1 := xaAirOptLvFltMmLane(vop, 1, f32P, sop, alHead(r0), alTail(r0), fx)
		rf := func() any {
			if alTruthy(f32P) {
				r2 := xaAirOptLvFltMmLane(vop, 2, true, sop, alHead(r1), alTail(r1), fx)
				return xaAirOptLvFltMmLane(vop, 3, true, sop, alHead(r2), alTail(r2), fx)
			} else {
				return r1
			}
		}()
		return xaAirOptLvFmmExAll(
			alTail(items),
			alTail(evars),
			f32P,
			xaAirOptLvSetNth(hvs, aidx, alHead(rf), 0, nil),
			alCons(alHead(rf), rfs),
			alTail(rf),
			fx,
		)
	}
}

// For each `(cidx . uidx)` pair in `cprs`, keep entry cache box when `uidx` is bit-identical to entry, else `nl`: `(hvs . ms)`.
// local
func xaAirOptLvFmmUpdCs(cprs any, hvs0 any, hvs1 any, nl any, ms any, fx any) any {
	if (cprs == nil) {
		return alCons(hvs1, ms)
	} else {
		ci := alHead(alHead(cprs))
		ui := alTail(alHead(cprs))
		b0 := xaAirOptLoopEmit(
			ms,
			"lv_c0",
			"i64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i64"}, nth(ui, hvs0)},
			fx,
		)
		b1 := xaAirOptLoopEmit(
			alTail(b0),
			"lv_c1",
			"i64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i64"}, nth(ui, hvs1)},
			fx,
		)
		eq := xaAirOptLoopEmit(alTail(b1), "lv_ce", "b1", "l.eq", []any{alHead(b0), alHead(b1)}, fx)
		sv := xaAirOptLoopEmit(
			alTail(eq),
			"lv_cs",
			"val",
			"l.select",
			[]any{alHead(eq), nth(ci, hvs0), nl},
			fx,
		)
		return xaAirOptLvFmmUpdCs(
			alTail(cprs),
			hvs0,
			xaAirOptLvSetNth(hvs1, ci, alHead(sv), 0, nil),
			nl,
			alTail(sv),
			fx,
		)
	}
}

// Builds the `f32`/`f64` `min`/`max` horizontal reduction + signed-zero fallback exit block for 1..4 accumulators.
func xaAirOptLvFltMmExit(veNm any, lp any, dps any, spec any, vty any, fx any, taken any) any {
	f32P := alEqual(alVecRef(spec, 0), "f32")
	items := alVecRef(spec, 1)
	cprs := alVecRef(spec, 2)
	hps := xaAirBlkParams(alVecRef(alVecRef(fx, 0), alVecRef(lp, 0)))
	r := xaAirOptLoopNameVals(hps, fx, map[any]any{}, taken)
	eps0 := xaAirOptLoopRenParams(hps, alHead(r), nil)
	hvs := xaAirOptLoopParamVars(eps0, nil)
	epr := xaAirOptLvFmmEps(items, vty, fx, alTail(r), nil)
	ex := xaAirOptLvFmmExAll(
		items,
		xaAirOptLoopParamVars(alHead(epr), nil),
		f32P,
		hvs,
		nil,
		xaAirOptLoopMs(alTail(epr)),
		fx,
	)
	cnil := func() any { if pairp(cprs) { return xaAirOptLoopEmit(nth(2, ex), "lv_nl", "val", "h.const", []any{[]any{alSym("imm-nil")}}, fx) }; return alCons(nil, nth(2, ex)) }()
	cu := func() any { if pairp(cprs) { return xaAirOptLvFmmUpdCs(cprs, hvs, nth(0, ex), alHead(cnil), alTail(cnil), fx) }; return alCons(nth(0, ex), alTail(cnil)) }()
	cz := func() any {
		if (alTail(nth(1, ex)) == nil) {
			return xaAirOptLoopEmit(
				alTail(cu),
				"lv_cz",
				"b1",
				"l.fcmp",
				[]any{[]any{alSym("imm-sym"), "oeq"}, alHead(nth(1, ex)), []any{alSym("imm-f"), "0.0"}},
				fx,
			)
		} else {
			zs := xaAirOptLvFmmCzAll(nth(1, ex), nil, alTail(cu), fx)
			o := xaAirOptLoopFold("l.or", alHead(zs), alTail(zs), fx)
			return xaAirOptLoopEmit(
				alTail(o),
				"lv_az",
				"b1",
				"l.ne",
				[]any{alHead(o), []any{alSym("imm-i"), 0}},
				fx,
			)
		}
	}()
	return xaAirMkBlk(
		-1,
		veNm,
		append(eps0, alHead(epr)),
		xaAirListToVec(reverse(alVecRef(alTail(cz), 0))),
		xaAirMkTerm(
			"br",
			[]any{
				alHead(cz),
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), alHead(cu)},
			},
			nil,
			nil,
		),
		nil,
	)
}

// Emit `(l.fcmp (sym oeq) rf 0.0)` for every reduced float value in `rfs`: `(czs . ms)`.
// local
func xaAirOptLvFmmCzAll(rfs any, acc any, ms any, fx any) any {
	if (rfs == nil) {
		return alCons(acc, ms)
	} else {
		cz := xaAirOptLoopEmit(
			ms,
			"lv_cz",
			"b1",
			"l.fcmp",
			[]any{[]any{alSym("imm-sym"), "oeq"}, alHead(rfs), []any{alSym("imm-f"), "0.0"}},
			fx,
		)
		return xaAirOptLvFmmCzAll(alTail(rfs), alCons(alHead(cz), acc), alTail(cz), fx)
	}
}

// Whether operand c is the compare-side form of phi argument arg: c itself (float diamonds), `(l.val.bits arg)`, the
// word of `(l.fix.word c)`, or the tagged immediate `8k` of a forwarded fixnum constant `('kconst k)`.
func xaAirOptLvMmtSameP(arg any, c any, fx any) any {
	if (pairp(arg) && alEq(alHead(arg), alSym("kconst"))) {
		return alEqual(c, []any{alSym("imm-i"), (8 * nth(1, arg))})
	} else if alEqual(arg, c) {
		return true
	} else if (alEqual(xaAirOptLoopDefOp(c, fx), "l.val.bits") &&
		alEqual(alHead(xaAirOptLoopDefArgs(c, fx)), arg)) {
		return true
	} else {
		return (alEqual(xaAirOptLoopDefOp(arg, fx), "l.fix.word") &&
			alEqual(alHead(xaAirOptLoopDefArgs(arg, fx)), c))
	}
}

// The compare operand (c0 or c1) standing for phi argument arg, or nil.
func xaAirOptLvMmtCorr(arg any, c0 any, c1 any, fx any) any {
	if alTruthy(xaAirOptLvMmtSameP(arg, c0, fx)) {
		return c0
	} else if alTruthy(xaAirOptLvMmtSameP(arg, c1, fx)) {
		return c1
	} else {
		return nil
	}
}

// Loop blocks among bids whose terminator references block name jn.
func xaAirOptLvMmtPreds(bids any, blocks any, jn any, acc any) any {
	if (bids == nil) {
		return acc
	} else {
		blk := alVecRef(blocks, alHead(bids))
		return xaAirOptLvMmtPreds(
			alTail(bids),
			blocks,
			jn,
			func() any { if alTruthy(xaAirOptLvMmtRefP(xaAirOptLoopBlkRefs(blk), jn)) { return alCons(blk, acc) }; return acc }(),
		)
	}
}

// Whether any block reference in refs targets block name jn.
func xaAirOptLvMmtRefP(refs any, jn any) any {
	if (refs == nil) {
		return nil
	} else if alEqual(nth(1, alHead(refs)), jn) {
		return true
	} else {
		return xaAirOptLvMmtRefP(alTail(refs), jn)
	}
}

// Phi argument that branch target ref delivers to join jn: its one argument when ref targets jn, `('kconst k)` when
// it targets a forwarding block holding only `(h.const (i k))` and a jump to jn with that value, else nil.
func xaAirOptLvMmtEdgeArg(ref any, jn any, fx any) any {
	if alEqual(nth(1, ref), jn) {
		if (xaListLen(nth(2, ref)) == 1) {
			return alHead(nth(2, ref))
		} else {
			return nil
		}
	} else {
		eb := alGet(alVecRef(fx, 1), nth(1, ref))
		blk := func() any { if (numberp(eb) && (nth(2, ref) == nil)) { return alVecRef(alVecRef(fx, 0), eb) }; return nil }()
		ins := func() any { if ((!(blk == nil)) && (alLen(xaAirBlkInsts(blk)) == 1)) { return alVecRef(xaAirBlkInsts(blk), 0) }; return nil }()
		term := func() any { if (ins == nil) { return nil }; return xaAirBlkTerm(blk) }()
		ja := func() any { if ((!(term == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump")) { return alHead(xaAirTermArgs(term)) }; return nil }()
		ia := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		dn := func() any { if (ins == nil) { return nil }; return xaAirInstDsts(ins) }()
		if ((!(ja == nil)) &&
			alEqual(nth(1, ja), jn) &&
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "h.const") &&
			(xaListLen(dn) == 1) &&
			alEqual(nth(2, ja), []any{[]any{alSym("var"), nth(0, alHead(dn))}}) &&
			(xaListLen(ia) == 1) &&
			alEq(alHead(alHead(ia)), alSym("imm-i")) &&
			numberp(nth(1, alHead(ia))) &&
			(nth(1, alHead(ia)) < 1073741824) &&
			(nth(1, alHead(ia)) > -1073741824)) {
			return []any{alSym("kconst"), nth(1, alHead(ia))}
		} else {
			return nil
		}
	}
}

// Compare `(cop c0 c1)` of branch condition operand c (integer compares, or `l.fcmp` with its `olt`/`ogt` predicate).
func xaAirOptLvMmtCmp(c any, fx any) any {
	op := xaAirOptLoopDefOp(c, fx)
	ca := xaAirOptLoopDefArgs(c, fx)
	if (alEqual(op, "l.fcmp") && (xaListLen(ca) == 3) && alEq(alHead(alHead(ca)), alSym("imm-sym"))) {
		pr := stringDowncase(alStr(nth(1, alHead(ca))))
		return []any{
			func() any {
				if alEqual(pr, "<") {
					return "olt"
				} else if alEqual(pr, ">") {
					return "ogt"
				} else {
					return pr
				}
			}(),
			nth(1, ca),
			nth(2, ca),
		}
	} else if (stringp(op) && (xaListLen(ca) == 2)) {
		return []any{op, nth(0, ca), nth(1, ca)}
	} else {
		return nil
	}
}

// The `(cop c0 c1 t-arg f-arg)` of join block jn (one parameter) whose loop predecessors are one block ending in `(br
// (cmp c0 c1) T F)` (T, F reaching jn directly or through a constant forwarding block), or nil.
func xaAirOptLvMmtDmd(jn any, lp any, fx any) any {
	blocks := alVecRef(fx, 0)
	jb := alGet(alVecRef(fx, 1), jn)
	ps := xaAirOptLvMmtPreds(alVecRef(lp, 2), blocks, jn, nil)
	br := func() any {
		if (!(numberp(jb) && (xaListLen(xaAirBlkParams(alVecRef(blocks, jb))) == 1))) {
			return nil
		} else if (xaListLen(ps) == 1) {
			return alHead(ps)
		} else if (xaListLen(ps) == 2) {
			if alEqual(xaAirOptLicmOpstr(xaAirTermOp(xaAirBlkTerm(alHead(ps)))), "br") {
				return alHead(ps)
			} else {
				return nth(1, ps)
			}
		} else {
			return nil
		}
	}()
	term := func() any { if (br == nil) { return nil }; return xaAirBlkTerm(br) }()
	ta := func() any { if ((!(term == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br")) { return xaAirTermArgs(term) }; return nil }()
	cm := func() any { if (xaListLen(ta) == 3) { return xaAirOptLvMmtCmp(nth(0, ta), fx) }; return nil }()
	tArg := func() any { if (cm == nil) { return nil }; return xaAirOptLvMmtEdgeArg(nth(1, ta), jn, fx) }()
	fArg := func() any { if (tArg == nil) { return nil }; return xaAirOptLvMmtEdgeArg(nth(2, ta), jn, fx) }()
	fwd := alWrap((2 - alWrap((func() any { if alEqual(nth(1, nth(1, ta)), jn) { return 1 }; return 0 }() + func() any { if alEqual(nth(1, nth(2, ta)), jn) { return 1 }; return 0 }()))))
	if ((!(fArg == nil)) &&
		(fwd < 2) &&
		(xaListLen(ps) == alWrap((1 + fwd))) &&
		((fwd == 0) || alTruthy(xaAirOptLvMmtFwdOkP(ta, jn, lp, fx)))) {
		return []any{nth(0, cm), nth(1, cm), nth(2, cm), tArg, fArg}
	} else {
		return nil
	}
}

// Whether every forwarding block of branch args ta (a target other than jn) has the branch block as its only loop
// predecessor.
func xaAirOptLvMmtFwdOkP(ta any, jn any, lp any, fx any) any {
	r1 := nth(1, ta)
	r2 := nth(2, ta)
	return ((alEqual(nth(1, r1), jn) ||
			(xaListLen(xaAirOptLvMmtPreds(alVecRef(lp, 2), alVecRef(fx, 0), nth(1, r1), nil)) == 1)) &&
		(alEqual(nth(1, r2), jn) ||
			(xaListLen(xaAirOptLvMmtPreds(alVecRef(lp, 2), alVecRef(fx, 0), nth(1, r2), nil)) == 1)))
}

// Resolves a float operand: `l.fmin`/`l.fmax`, or a diamond join on `olt`/`ogt` (`(T < F) ? T : F` is exactly `v.min
// T F`), becomes `('mm vop A B)` (depth d left), else a float map leaf. An `f32` node needs a load or node first and
// an (exact-f32, so non-NaN) scalar second, so no NaN lane is ever selected.
func xaAirOptLvMmtFlt(a any, ety any, kind any, sc int64, d int64, lp any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(a, fx)
	mmP := (alEqual(op, "l.fmin") || alEqual(op, "l.fmax"))
	hit := func() any { if ((d > 0) && (!alTruthy(mmP)) && alTruthy(xaAirOptLicmVarP(a))) { return xaAirOptLvFindBparam(alVecRef(lp, 2), alVecRef(lp, 0), alVecRef(fx, 0), nth(1, a)) }; return nil }()
	dm := func() any { if (hit == nil) { return nil }; return xaAirOptLvMmtDmd(alHead(hit), lp, fx) }()
	dir := func() any { if ((dm == nil) || (!(alTruthy(xaAirOptLicmVarP(nth(3, dm))))) || alEqual(nth(3, dm), nth(4, dm))) { return nil }; return xaAirOptLvMmDir(nth(0, dm), nth(1, dm), nth(2, dm), nth(3, dm), nth(4, dm), true) }()
	args := func() any {
		if ((d > 0) && alTruthy(mmP)) {
			return xaAirOptLoopDefArgs(a, fx)
		} else if (!(dir == nil)) {
			return []any{nth(3, dm), nth(4, dm)}
		} else {
			return nil
		}
	}()
	vop := func() any {
		if (!(dir == nil)) {
			return alHead(dir)
		} else if alEqual(op, "l.fmin") {
			return "v.min"
		} else {
			return "v.max"
		}
	}()
	if ((!(hit == nil)) && (dir == nil)) {
		return nil
	} else if (args == nil) {
		return xaAirOptLvMapLeaf(a, ety, kind, sc, nil, lp, iv, fx)
	} else {
		return xaAirOptLvMmtFltNode(vop, args, ety, kind, sc, d, lp, iv, fx)
	}
}

// `('mm vop A B)` over float operands args (resolved by xa-air-opt-lv-mmt-flt at depth d - 1, with the `f32`
// load-or-node-first, scalar-second rule), or nil.
func xaAirOptLvMmtFltNode(vop any, args any, ety any, kind any, sc int64, d int64, lp any, iv any, fx any) any {
	na := xaAirOptLvMmtFlt(nth(0, args), ety, kind, sc, alWrap((d - 1)), lp, iv, fx)
	nb := func() any { if (na == nil) { return nil }; return xaAirOptLvMmtFlt(nth(1, args), ety, kind, sc, alWrap((d - 1)), lp, iv, fx) }()
	if ((na == nil) || (nb == nil)) {
		return nil
	} else if (alEqual(ety, "f32") && (alEq(alHead(na), alSym("sc")) || (!(alEq(alHead(nb), alSym("sc")))))) {
		return nil
	} else {
		return []any{alSym("mm"), vop, na, nb}
	}
}

// Leaves of min/max tree node tagged k ('vec or 'sc) in reverse left-to-right order, prepended to acc.
func xaAirOptLvMmtLeaves(node any, k any, acc any) any {
	return xaAirOptLvMmtLeavesStk([]any{node}, k, acc)
}

// Explicit-stack walk of xa-air-opt-lv-mmt-leaves (left child popped first).
func xaAirOptLvMmtLeavesStk(stk any, k any, acc any) any {
	if (stk == nil) {
		return acc
	} else if alEq(alHead(alHead(stk)), alSym("mm")) {
		return xaAirOptLvMmtLeavesStk(
			alCons(nth(2, alHead(stk)), alCons(nth(3, alHead(stk)), alTail(stk))),
			k,
			acc,
		)
	} else if alEq(alHead(alHead(stk)), k) {
		return xaAirOptLvMmtLeavesStk(alTail(stk), k, alCons(alHead(stk), acc))
	} else {
		return xaAirOptLvMmtLeavesStk(alTail(stk), k, acc)
	}
}

// Recognizes a min/max tree map value (strips the `i32` store's `trunc`/`sar 3` and the `f32` store's conversion):
// returns `('mmt tree)` for a depth 1..2 tree with at least one load and at most 3 scalars, or nil.
func xaAirOptLvMmtExpr(val any, ety any, kind any, sc int64, lp any, iv any, fx any) any {
	v1 := xaAirOptLvFollow1pred(val, lp, fx)
	cvP := alEqual(xaAirOptLoopDefOp(v1, fx), "l.cvt.f32.f64")
	v2 := func() any { if alTruthy(cvP) { return xaAirOptLvFollow1pred(alHead(xaAirOptLoopDefArgs(v1, fx)), lp, fx) }; return v1 }()
	tr := func() any { if alEqual(xaAirOptLoopDefOp(v2, fx), "l.trunc") { return nth(1, xaAirOptLoopDefArgs(v2, fx)) }; return nil }()
	tb := func() any {
		if ((!(tr == nil)) &&
			alEqual(xaAirOptLoopDefOp(tr, fx), "l.sar") &&
			alEqual(nth(1, xaAirOptLoopDefArgs(tr, fx)), []any{alSym("imm-i"), 3})) {
			return nth(0, xaAirOptLoopDefArgs(tr, fx))
		} else {
			return nil
		}
	}()
	tree := func() any {
		if alEqual(ety, "i32") {
			if (!(tb == nil)) {
				return xaAirOptLvMmtI32(tb, 2, true, lp, iv, fx)
			} else if (!(tr == nil)) {
				return xaAirOptLvMmtI32(tr, 2, nil, lp, iv, fx)
			} else {
				return nil
			}
		} else if alEqual(ety, "f32") {
			if alTruthy(cvP) {
				return xaAirOptLvMmtFlt(v2, ety, kind, sc, 2, lp, iv, fx)
			} else {
				return nil
			}
		} else if alEqual(ety, "f64") {
			return xaAirOptLvMmtFlt(v2, ety, kind, sc, 2, lp, iv, fx)
		} else {
			return nil
		}
	}()
	if (pairp(tree) &&
		alEq(alHead(tree), alSym("mm")) &&
		pairp(xaAirOptLvMmtLeaves(tree, alSym("vec"), nil)) &&
		(xaListLen(xaAirOptLvMmtLeaves(tree, alSym("sc"), nil)) <= 3)) {
		return []any{alSym("mmt"), tree}
	} else {
		return nil
	}
}

// Broadcasts the scalar leaves scs (with their `i32` range / exact-`f32` guards): returns `(vscs conds state)` or nil.
func xaAirOptLvMmtBcast(scs any, ety any, vty any, lp any, fx any, am any, conds any, ms any, acc any) any {
	if (scs == nil) {
		return []any{reverse(acc), conds, ms}
	} else {
		p := xaAirOptLvMapPrepSc(
			ety,
			vty,
			[]any{alSym("bin"), "v.min", []any{alSym("vec"), nil}, alHead(scs)},
			lp,
			fx,
			am,
			conds,
			ms,
		)
		if (p == nil) {
			return nil
		} else {
			return xaAirOptLvMmtBcast(
				alTail(scs),
				ety,
				vty,
				lp,
				fx,
				am,
				nth(1, p),
				nth(2, p),
				alCons(nth(0, p), acc),
			)
		}
	}
}

// Emits tree node in the vector body (loads of `msrcs` and broadcasts `vscs` consumed in leaf order): returns `(list
// vec-op msrcs vscs state)`.
func xaAirOptLvMmtEmit(node any, vty any, msrcs any, vscs any, off any, ms any, fx any) any {
	if alEq(alHead(node), alSym("vec")) {
		l := xaAirOptLoopEmit(
			ms,
			"lv_la",
			vty,
			"v.load",
			[]any{[]any{alSym("imm-type"), vty}, alHead(msrcs), off},
			fx,
		)
		return []any{alHead(l), alTail(msrcs), vscs, alTail(l)}
	} else if alEq(alHead(node), alSym("sc")) {
		return []any{alHead(vscs), msrcs, alTail(vscs), ms}
	} else {
		return xaAirOptLvMmtEmitMm(node, vty, msrcs, vscs, off, ms, fx)
	}
}

// Emits a `('mm vop A B)` node of xa-air-opt-lv-mmt-emit: A, then B, then `vop A B` in AIR operand order.
func xaAirOptLvMmtEmitMm(node any, vty any, msrcs any, vscs any, off any, ms any, fx any) any {
	ra := xaAirOptLvMmtEmit(nth(2, node), vty, msrcs, vscs, off, ms, fx)
	rb := xaAirOptLvMmtEmit(nth(3, node), vty, nth(1, ra), nth(2, ra), off, nth(3, ra), fx)
	r := xaAirOptLoopEmit(nth(3, rb), "lv_vr", vty, nth(1, node), []any{nth(0, ra), nth(0, rb)}, fx)
	return []any{alHead(r), nth(1, rb), nth(2, rb), alTail(r)}
}

// Builds the min/max tree map body block (loads, tree, `v.store`, IV step): returns `(blk . taken)`.
func xaAirOptLvMmtBody(vbNm any, vhNm any, hvars any, xv any, mdst any, msrcs any, vscs any, iv any, spec any, vty any, fx any, taken any) any {
	ms0 := xaAirOptLoopMs(taken)
	off := xaAirOptLvByteOff(xv, iv, alVecRef(spec, 2), 11, ms0, fx)
	r := xaAirOptLvMmtEmit(nth(1, alVecRef(spec, 7)), vty, msrcs, vscs, alHead(off), alTail(off), fx)
	stIns := xaAirMkInst(
		nil,
		"v.store",
		[]any{[]any{alSym("imm-type"), vty}, mdst, alHead(off), nth(0, r)},
		nil,
		nil,
		nil,
	)
	ms1 := []any{alCons(stIns, alVecRef(nth(3, r), 0)), alVecRef(nth(3, r), 1), alVecRef(nth(3, r), 2)}
	in := xaAirOptLvStepIv(xv, iv, alVecRef(spec, 3), ms1, fx)
	blk := xaAirMkBlk(
		-1,
		vbNm,
		nil,
		xaAirListToVec(reverse(alVecRef(alTail(in), 0))),
		xaAirOptLoopJump([]any{alSym("blk-ref"), vhNm, xaAirOptLvSetNth(hvars, alVecRef(iv, 0), alHead(in), 0, nil)}),
		nil,
	)
	return alCons(blk, alVecRef(alTail(in), 1))
}

// Family 6 counterpart of xa-air-opt-lv-emit-map-build: broadcasts the tree's scalars, then builds `dblk`, `vhdr` and
// the body (no exit block: the vector header leaves to the untouched scalar loop).
func xaAirOptLvEmitMmtBuild(fn any, fx any, lp any, iv any, spec any, dk any, pr any, mdst any, msrcs any, conds any, ms any) any {
	ety := alVecRef(spec, 0)
	vty := []any{alSym("vec"), ety, alVecRef(spec, 3)}
	bp := xaAirOptLvMmtBcast(
		reverse(xaAirOptLvMmtLeaves(nth(1, alVecRef(spec, 7)), alSym("sc"), nil)),
		ety,
		vty,
		lp,
		fx,
		alVecRef(dk, 2),
		conds,
		ms,
		nil,
	)
	if (bp == nil) {
		return nil
	} else {
		all := xaAirOptLoopAll(nth(1, bp), nth(2, bp), fx)
		tk0 := alVecRef(alTail(all), 1)
		vbNm := xaAirOptLoopFreshBlk(alVecRef(lp, 5), "_vb", 0, alVecRef(fx, 1), tk0)
		vh := xaAirOptLvMkVhdr(lp, iv, fx, alVecRef(pr, 1), nil, vbNm, nil, alPut(tk0, vbNm, true))
		vbody := xaAirOptLvMmtBody(
			vbNm,
			nth(1, vh),
			nth(2, vh),
			nth(4, vh),
			mdst,
			msrcs,
			nth(0, bp),
			iv,
			spec,
			vty,
			fx,
			nth(5, vh),
		)
		dps := xaAirOptLoopParamVars(alVecRef(dk, 1), nil)
		pwfIdx := alVecRef(spec, 6)
		vhArgs := func() any { if (pwfIdx >= 0) { return xaAirOptLvSetNth(dps, pwfIdx, []any{alSym("imm-i"), 1}, 0, nil) }; return dps }()
		dterm := xaAirMkTerm(
			"br",
			[]any{
				alHead(all),
				[]any{alSym("blk-ref"), nth(1, vh), vhArgs},
				[]any{alSym("blk-ref"), alVecRef(lp, 5), dps},
			},
			nil,
			nil,
		)
		return alCons(xaAirOptLoopAssemble(
			fn,
			fx,
			lp,
			map[any]any{},
			[]any{xaAirOptLoopDispBlk(dk, alTail(all), dterm), nth(0, vh), alHead(vbody)},
			alVecRef(dk, 0),
		), nth(1, vh))
	}
}

// True when every non-header successor of body blocks `bids` is either in `body` or a terminal `trap` block.
func xaAirOptLvClosedOrTrapP(bids any, h any, body any, blocks any, blkidx any) any {
	if (bids == nil) {
		return true
	} else if (alHead(bids) == h) {
		return xaAirOptLvClosedOrTrapP(alTail(bids), h, body, blocks, blkidx)
	} else if alTruthy(xaAirOptLvRefsInOrTrapP(
		xaAirOptLoopBlkRefs(alVecRef(blocks, alHead(bids))),
		body,
		blocks,
		blkidx,
	)) {
		return xaAirOptLvClosedOrTrapP(alTail(bids), h, body, blocks, blkidx)
	} else {
		return nil
	}
}

// True when every block reference targets either a body block or a terminal `trap` block.
func xaAirOptLvRefsInOrTrapP(refs any, body any, blocks any, blkidx any) any {
	if (refs == nil) {
		return true
	} else {
		tid := alGet(blkidx, nth(1, alHead(refs)))
		if (numberp(tid) && (alHas(body, tid) || alTruthy(xaAirOptLvTrapBlkP(tid, blocks)))) {
			return xaAirOptLvRefsInOrTrapP(alTail(refs), body, blocks, blkidx)
		} else {
			return nil
		}
	}
}

// Attempts SIMD auto-vectorization on one canonical unit-stride or 2x-unrolled loop `lp`: `(new-fn . vhdr-name)` or nil.
func xaAirOptLvTryLoop(fn any, fx any, lp any, iv any) any {
	step := func() any { if alTruthy(alVecRef(iv, 2)) { return 8 }; return 1 }()
	s1P := (alVecRef(iv, 5) == step)
	s2P := (alVecRef(iv, 5) == alWrap((2 * step)))
	hblk := alVecRef(alVecRef(fx, 0), alVecRef(lp, 0))
	closed := xaAirOptLoopClosedP(
		alVecRef(lp, 2),
		alVecRef(lp, 0),
		alVecRef(lp, 1),
		alVecRef(fx, 0),
		alVecRef(fx, 1),
	)
	closedTrap := alOr(
		closed,
		func() any {
			return xaAirOptLvClosedOrTrapP(
				alVecRef(lp, 2),
				alVecRef(lp, 0),
				alVecRef(lp, 1),
				alVecRef(fx, 0),
				alVecRef(fx, 1),
			)
		},
	)
	noMap := xaAirOptLicmTagP(xaAirFnAttrs(fn), "acr-preempt")
	if (!(alEq(alVecRef(iv, 8), alSym("add")) &&
		(alTruthy(s1P) || alTruthy(s2P)) &&
		alTruthy(xaAirOptLvPureBlkP(hblk)))) {
		return nil
	} else if alTruthy(s2P) {
		mm2 := func() any { if alTruthy(closed) { return xaAirOptLvMatchFltMm(lp, iv, fx) }; return nil }()
		if (!(mm2 == nil)) {
			return xaAirOptLvEmitFltMm(fn, fx, lp, iv, mm2)
		} else {
			fr2 := func() any { if alTruthy(closed) { return xaAirOptLvTryF64Red(fn, fx, lp, iv) }; return nil }()
			if (!(fr2 == nil)) {
				return fr2
			} else if alTruthy(noMap) {
				return nil
			} else {
				return xaAirOptLvSTry(fn, fx, lp, iv)
			}
		}
	} else {
		s1 := func() any { if alTruthy(closed) { return xaAirOptLvMatchBeq(lp, iv, fx) }; return nil }()
		if (!(s1 == nil)) {
			return xaAirOptLvEmitBeq(fn, fx, lp, iv, s1)
		} else {
			s2 := func() any { if alTruthy(closed) { return xaAirOptLvMatchRedDirect(lp, iv, fx) }; return nil }()
			if (!(s2 == nil)) {
				return xaAirOptLvEmitI64Red(fn, fx, lp, iv, s2)
			} else {
				s3 := func() any { if alTruthy(closedTrap) { return xaAirOptLvMatchRedChk61(lp, iv, fx) }; return nil }()
				if (!(s3 == nil)) {
					return xaAirOptLvEmitI64Red(fn, fx, lp, iv, s3)
				} else {
					s4 := func() any { if alTruthy(closed) { return xaAirOptLvMatchI32Sumdot(lp, iv, fx) }; return nil }()
					if (!(s4 == nil)) {
						r4 := func() any { if alEq(alVecRef(s4, 0), alSym("u8sdot")) { return xaAirOptLvEmitU8Sdot(fn, fx, lp, iv, s4) }; return xaAirOptLvEmitI32Sumdot(fn, fx, lp, iv, s4) }()
						if (!(r4 == nil)) {
							return r4
						} else if alTruthy(noMap) {
							return nil
						} else {
							return xaAirOptLvSTry(fn, fx, lp, iv)
						}
					} else {
						s5 := func() any { if alTruthy(closedTrap) { return xaAirOptLvMatchIntMm(lp, iv, fx) }; return nil }()
						if (!(s5 == nil)) {
							return xaAirOptLvEmitIntMm(fn, fx, lp, iv, s5)
						} else {
							s6 := func() any { if alTruthy(closed) { return xaAirOptLvMatchFltMm(lp, iv, fx) }; return nil }()
							if (!(s6 == nil)) {
								return xaAirOptLvEmitFltMm(fn, fx, lp, iv, s6)
							} else {
								s6b := func() any { if alTruthy(closed) { return xaAirOptLvTryF64Red(fn, fx, lp, iv) }; return nil }()
								if (!(s6b == nil)) {
									return s6b
								} else {
									s7 := func() any { if (alTruthy(closed) && (!alTruthy(noMap))) { return xaAirOptLvMatchMap(lp, iv, fx) }; return nil }()
									if (!(s7 == nil)) {
										return xaAirOptLvEmitMap(fn, fx, lp, iv, s7)
									} else if alTruthy(noMap) {
										return nil
									} else {
										return xaAirOptLvSTry(fn, fx, lp, iv)
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

// Tries vectorization on the headers `hdrs` (inner loops first): returns `(fn done real-p)` or nil.
func xaAirOptLvTryHdrs(hdrs any, fn any, fx any, done any) any {
	if (hdrs == nil) {
		return nil
	} else {
		h := alHead(hdrs)
		hn := xaAirBlkName(alVecRef(alVecRef(fx, 0), h))
		bi := alVecRef(fx, 1)
		key := alCat("vec:", hn)
		skip := (alHas(done, key) ||
			alHas(bi, alCat(hn, "_lf0")) ||
			alHas(bi, alCat(hn, "_lvd0")) ||
			alHas(bi, alCat(hn, "_lve0")) ||
			alHas(bi, alCat(hn, "_vec0")))
		lp := func() any { if alTruthy(skip) { return nil }; return xaAirOptLoopRec(h, fx) }()
		iv := func() any { if (lp == nil) { return nil }; return xaAirOptLoopIv(lp, fx) }()
		if alTruthy(skip) {
			return xaAirOptLvTryHdrs(alTail(hdrs), fn, fx, alPut(done, key, true))
		} else if ((iv == nil) && (!(lp == nil))) {
			return xaAirOptLvTryHdrs(alTail(hdrs), fn, fx, alPut(done, key, true))
		} else if ((!(lp == nil)) && alEq(alVecRef(lp, 4), alSym("entry"))) {
			return []any{xaAirOptLoopCanonEntry(fn, fx), done, nil}
		} else {
			r := func() any { if (lp == nil) { return xaAirOptLvUTry(fn, fx, h) }; return xaAirOptLvTryLoop(fn, fx, lp, iv) }()
			if alEq(r, alSym("entry")) {
				return []any{xaAirOptLoopCanonEntry(fn, fx), done, nil}
			} else if ((r == nil) || (!alTruthy(xaAirOptLoopFnOkP(alHead(r))))) {
				return xaAirOptLvTryHdrs(alTail(hdrs), fn, fx, alPut(done, key, true))
			} else {
				return []any{
					alHead(r),
					xaAirOptLvDoneVhs(
						alPut(done, key, true),
						func() any { if pairp(alTail(r)) { return alTail(r) }; return []any{alTail(r)} }(),
					),
					true,
				}
			}
		}
	}
}

// `done` with the vectorization, strength-reduction and unrolling keys of every new vector header name of `vhs` set,
// so later phases leave the vector loops (both arms of a dual-width rewrite) alone.
func xaAirOptLvDoneVhs(done any, vhs any) any {
	if (vhs == nil) {
		return done
	} else {
		return xaAirOptLvDoneVhs(
			alPut(alPut(alPut(done, alCat("vec:", alHead(vhs)), true), alCat("lsr:", alHead(vhs)), true), alCat("unroll:", alHead(vhs)), true),
			alTail(vhs),
		)
	}
}

// Runs loop `f64` box unboxing once, then SIMD auto-vectorization until no candidate remains or `left` is spent.
func xaAirOptLoopVecPhase(fn0 any, done0 any, cnt int64, left int64) any {
	ubP := (!(alHas(done0, "ubx")))
	fn1 := func() any { if alTruthy(ubP) { return xaAirOptLvUnboxF64Fn(fn0, 8) }; return fn0 }()
	fn := func() any { if alEq(fn1, fn0) { return fn0 }; return xaAirOptLFnCore(fn1) }()
	cnt1 := func() any { if alEq(fn1, fn0) { return cnt }; return alWrap((cnt + 1)) }()
	done := func() any { if alTruthy(ubP) { return alPut(done0, "ubx", true) }; return done0 }()
	fx := func() any { if ((left <= 0) || (alLen(xaAirFnBlocks(fn)) > 600)) { return nil }; return xaAirOptLoopFcx(fn) }()
	if (fx == nil) {
		return []any{fn, done, cnt1}
	} else {
		r := xaAirOptLvTryHdrs(xaAirOptLicmHeaders(alVecRef(fx, 4), alVecRef(fx, 6), nil), fn, fx, done)
		if (r == nil) {
			return []any{fn, done, cnt1}
		} else {
			return xaAirOptLoopVecPhase(
				nth(0, r),
				nth(1, r),
				func() any { if alTruthy(nth(2, r)) { return alWrap((cnt1 + 1)) }; return cnt1 }(),
				alWrap((left - 1)),
			)
		}
	}
}

// Map fixtures over a loop-carried `dst`: `lp_fcarry` stores on every iteration (vectorized), `lp_fcond` skips the
// store on odd `i` and `lp_fswap` hands another vector back to the header (both must stay scalar).
func xaAirOptLvStSrc() any {
	return alCat(xaAirOptLvStFn("lp_fcarry", "      (jump st))\n", "(hdr mv i2)"), xaAirOptLvStFn(
		"lp_fcond",
		"      (= (bt i64) (l.and i (i 1)))\n      (= (on b1) (l.eq bt (i 0)))\n      (br on st (lat dv)))\n",
		"(hdr mv i2)",
	), xaAirOptLvStFn("lp_fswap", "      (jump st))\n", "(hdr a i2)"), xaAirOptLvStFn(
		"lp_fslow",
		alCat("      (= (el i64) (l.load (type i64) e (i 3)))\n      (= (ok b1) (l.ult i el))\n      (br ok st slow))\n", "    (block slow () (attrs cold)\n      (= (r val) (call.rt (sym rt_b_vec_ref) e e))\n      (jump st))\n"),
		"(hdr mv i2)",
	), xaAirOptLvStFmm("lp_amin", "(lat x a)", "      (ret cv)))\n"), xaAirOptLvStFmm(
		"lp_fcache",
		"(lat x nl)",
		alCat("      (= (cb i64) (l.val.bits cv))\n      (= (cn b1) (l.eq cb (i 7)))\n      (br cn rebox back))\n", "    (block rebox ()\n      (= (p ptr) (l.alloc (i 16) (i 4312)))\n      (l.store (type f64) p (i 8) acc)\n", "      (= (bx val) (l.tag p (i 5)))\n      (ret bx))\n    (block back ()\n      (ret cv)))\n"),
	))
}

// One 3-block `f64` minimum fixture named `name` whose winning edge is the block reference text `win` (the other edge
// keeps the accumulator and the second value `cv`, entered as the box `b` the accumulator loads) and whose exit block
// `done` holds the text `exit`.
func xaAirOptLvStFmm(name any, win any, exit any) any {
	return alCat("  (func ", name, " ((a val ((kind f64-vec))) (n i64) (b val ((kind f64)))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a val ((kind f64-vec))) (n i64) (b val ((kind f64))))\n", "      (= (b0 f64) (l.load (type f64) b (i 3)))\n", "      (jump (hdr (i 0) b0 b)))\n", "    (block hdr ((i i64) (acc f64) (cv val)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (= (lt b1) (l.fcmp (sym olt) x acc))\n", "      (= (nl val) (h.const nil))\n", "      (br lt ", win, " (lat acc cv)))\n", "    (block lat ((m f64) (cc val))\n", "      (jump (hdr i2 m cc)))\n", "    (block done ()\n", exit)
}

// One `dst[i] = a[i] * k` fixture named `name` (with a spare generic vector `e`): the `body` block text runs after
// the header guard, block `st` stores and jumps to the latch `lat`, whose back edge is the block reference text
// `back`.
func xaAirOptLvStFn(name any, body any, back any) any {
	return alCat("  (func ", name, " ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64))\n", "      (jump (hdr d (i 0))))\n", "    (block hdr ((dv val ((kind f64-vec))) (i i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", body, "    (block st ()\n", "      (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (xm f64) (l.fmul xa k))\n", "      (l.storex (type f64) dv i (i 8) (i 11) xm)\n", "      (jump (lat dv)))\n", "    (block lat ((mv val ((kind f64-vec))))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump ", back, "))\n", "    (block done ()\n", "      (ret dv)))\n")
}

// Carried-`dst` map (a dual-width `f64` map whose stripped form is the 2-lane loop), cold-call map, second-value
// min/max, and soundness guard checks over the transformed loop self-test module `m`: nil when all pass, else
// failures.
func xaAirOptLvStChecks(m any) any {
	return xaAirOptLicmStFails(
		[]any{
			xaAirOptLicmStCheck(
				alAnd(
					(xaAirOptLoopStN(m, "lp_fcarry", "v.mul") == 2),
					func() any {
						return xaAirOptLvStDualOk(m, "lp_fcarry", 2, 1)
					},
				),
				"loop-vec-carried-map",
			),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_fcond", "v.mul") == 0), "loop-vec-cond-store-kept"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_fswap", "v.mul") == 0), "loop-vec-swapped-dst-kept"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_fslow", "v.mul") == 0), "loop-vec-cold-call-kept"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_amin", "v.min") == 0), "loop-vec-fmm-carry-kept"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_fcache", "v.min") == 1), "loop-vec-fmm-cache"),
			xaAirOptLicmStCheck(xaAirOptLvStSarOvfOkP(), "loop-sar-u-ovf-kept"),
			xaAirOptLicmStCheck(xaAirOptLvStVsumDomOkP(), "vsum-jump-dom-kept"),
		},
		nil,
	)
}

// Verify `xa-air-opt-loop-fn` does not BCE-version `(l.sub (l.sar (l.add x 80) 3) base)` where `x + 80` can wrap.
// local
func xaAirOptLvStSarOvfOkP() any {
	s := "(air-module m (func f ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) -> (i64) (attrs loop-opt) (block entry ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) (= (ln i64) (l.load (type i64) v (i 3))) (jump hdr i0 (i 0))) (block hdr ((bi val (fix)) (acc i64)) (attrs loop-header) (= (x i64) (l.val.bits bi)) (= (lm i64) (l.val.bits lim)) (= (c b1) (l.lt x lm)) (br c bd done)) (block bd () (= (x1 i64) (l.add x (i 80))) (= (u1 i64) (l.sar x1 (i 3))) (= (idx i64) (l.sub u1 base)) (= (ok b1) (l.ult idx ln)) (br ok rd oob)) (block rd () (= (b i8) (l.loadx (type i8) v idx (i 1) (i 11))) (= (bu i64) (l.zext (type i64) b)) (= (nacc i64) (l.add acc bu)) (= (nx i64) (l.add x (i 8))) (= (nbi val) (l.fix.word nx) (attr tag0 t)) (jump hdr nbi nacc)) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret acc))))"
	m0 := alTail(xaAirParseMod(alHead(xaStdParseLisp(s))))
	f1 := xaAirOptLoopFn(alHead(xaAirModFuncs(m0)))
	return (xaAirOptLoopStCount(xaAirFnBlocks(f1), 0, alLen(xaAirFnBlocks(f1)), alSym("loop-header"), 0) == 1)
}

// Verify `xa-air-opt-licm-vsum-fn` does not clone a `jump` exit block when the post-loop block uses header/exit defs.
// local
func xaAirOptLvStVsumDomOkP() any {
	s := "(air-module m (func f ((v val ((kind u8-vec))) (n i64) (acc0 i64)) -> (i64) (attrs (effects read write alloc move hp trap div) loop-opt) (block entry ((v val ((kind u8-vec))) (n i64) (acc0 i64)) (jump hdr (i 0) acc0)) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n)) (br c ex bd)) (block ex () (= (ev i64) (l.add acc (i 7))) (jump after)) (block after () (= (out i64) (l.add ev i)) (ret out)) (block bd () (= (s val) (call.rt (sym rt_b_u8_vec_sum) v)) (= (sw i64) (l.val.bits s)) (= (su i64) (l.sar sw (i 3))) (= (nacc i64) (l.add acc su)) (= (ni i64) (l.add i (i 1))) (jump hdr ni nacc))))"
	m0 := alTail(xaAirParseMod(alHead(xaStdParseLisp(s))))
	f0 := alHead(xaAirModFuncs(m0))
	f1 := xaAirOptLicmVsumFn(f0)
	m1 := xaAirMkMod(xaAirModName(m0), xaAirModAttrs(m0), xaAirModData(m0), []any{f1})
	return alAnd(alEq(f1, f0), func() any { return alHead(xaAirVerifyMod(m1)) })
}

// Top-level `'u` linear form `(1 nil nil q+c)` for `(l.sar (l.add|l.sub X (8*q)) 3)` or that shift plus/minus a small
// constant `|c| <= 2^20` (no invariant terms or negative scale, so `0 <= u + q + c < len` guarantees `X + 8*q` never
// wraps).
func xaAirOptLoopIdxSarU(i any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(i, fx)
	as := xaAirOptLoopDefArgs(i, fx)
	if (!(xaListLen(as) == 2)) {
		return nil
	} else if (alEqual(op, "l.sar") && alEqual(xaAirOptLoopImm(nth(1, as)), 3)) {
		return xaAirOptLoopLinSarU(nth(0, as), iv, fx)
	} else if (alEqual(op, "l.add") || alEqual(op, "l.sub")) {
		subP := alEqual(op, "l.sub")
		a0 := nth(0, as)
		a1 := nth(1, as)
		k0 := xaAirOptLoopImm(a0)
		k1 := xaAirOptLoopImm(a1)
		sr := func() any {
			if (numberp(k1) && (k1 >= -1048576) && (k1 <= 1048576)) {
				return alCons(a0, func() any { if alTruthy(subP) { return (0 - k1) }; return k1 }())
			} else if ((!alTruthy(subP)) && numberp(k0) && (k0 >= -1048576) && (k0 <= 1048576)) {
				return alCons(a1, k0)
			} else {
				return nil
			}
		}()
		base := func() any { if (sr == nil) { return nil }; return xaAirOptLoopIdxSarUBase(alHead(sr), iv, fx) }()
		if (base == nil) {
			return nil
		} else {
			return []any{1, nil, nil, alWrap((nth(3, base) + alTail(sr)))}
		}
	} else {
		return nil
	}
}

// Unwrap `(l.sar x 3)` into `xa-air-opt-loop-lin-sar-u`, else nil.
// local
func xaAirOptLoopIdxSarUBase(a any, iv any, fx any) any {
	as := xaAirOptLoopDefArgs(a, fx)
	if (alEqual(xaAirOptLoopDefOp(a, fx), "l.sar") &&
		(xaListLen(as) == 2) &&
		alEqual(xaAirOptLoopImm(nth(1, as)), 3)) {
		return xaAirOptLoopLinSarU(nth(0, as), iv, fx)
	} else {
		return nil
	}
}

// Linear form `(1 nil nil q)` in `'u` for `(l.sar (l.add|l.sub X (8*q)) 3)` over a tagged IV `X` (`|q| <= 2^20`),
// unifying multi-word byte offsets (`bytes-u32-at s (+ i 4)` first & last-byte checks) into one BCE group.
func xaAirOptLoopLinSarU(x any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(x, fx)
	as := xaAirOptLoopDefArgs(x, fx)
	subP := alEqual(op, "l.sub")
	if (!((alEqual(op, "l.add") || alTruthy(subP)) && (xaListLen(as) == 2))) {
		return nil
	} else {
		a0 := nth(0, as)
		a1 := nth(1, as)
		k0 := xaAirOptLoopImm(a0)
		k1 := xaAirOptLoopImm(a1)
		pn := alVecRef(iv, 1)
		k := func() any {
			if (numberp(k1) && alTruthy(xaAirOptLoopXP(a0, pn, true, fx))) {
				if alTruthy(subP) {
					return (0 - k1)
				} else {
					return k1
				}
			} else if ((!alTruthy(subP)) && numberp(k0) && alTruthy(xaAirOptLoopXP(a1, pn, true, fx))) {
				return k0
			} else {
				return nil
			}
		}()
		if (numberp(k) && ((k & 7) == 0)) {
			q := alShr(k, 3)
			if ((q >= -1048576) && (q <= 1048576)) {
				return []any{1, nil, nil, q}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Collect all single-result `i64` SSA instruction defs across every block in the function (excluding block params).
func xaAirS3CollectDefs(blocks []any, b int64, nb int64, defM any) any {
	if (b >= nb) {
		return defM
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirS3CollectDefs(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirS3CollectInsts(insts, 0, alLen(insts), defM),
		)
	}
}

// local
func xaAirS3CollectInsts(insts []any, i int64, n int64, defM any) any {
	if (i >= n) {
		return defM
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		return xaAirS3CollectInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(ds) && (alTail(ds) == nil) && alEqual(alStr(xaAirVDstType(alHead(ds))), "i64")) { return alPut(defM, xaAirVDstName(alHead(ds)), ins) }; return defM }(),
		)
	}
}

// Bounded 3-round unsigned bit-width propagation over function-wide `def-m` (monotone, no phi cycles).
func xaAirS3PropUw(blocks []any, rounds int64, uwM any, valtbl any) any {
	if (rounds <= 0) {
		return uwM
	} else {
		return xaAirS3PropUw(
			blocks,
			alWrap((rounds - 1)),
			xaAirS3UwBlks(blocks, 0, alLen(blocks), uwM, valtbl),
			valtbl,
		)
	}
}

// local
func xaAirS3UwBlks(blocks []any, b int64, nb int64, uwM any, valtbl any) any {
	if (b >= nb) {
		return uwM
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirS3UwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirS3UwInsts(insts, 0, alLen(insts), uwM, valtbl),
			valtbl,
		)
	}
}

// local
func xaAirS3UwInsts(insts []any, i int64, n int64, uwM any, valtbl any) any {
	if (i >= n) {
		return uwM
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alEqual(alStr(xaAirVDstType(alHead(ds))), "i64")) {
			d0 := xaAirVDstName(alHead(ds))
			nw := xaAirS3InstUw(alStr(xaAirInstOp(ins)), xaAirInstArgs(ins), uwM, valtbl)
			cur := alGet(uwM, d0)
			return xaAirS3UwInsts(
				insts,
				alWrap((i + 1)),
				n,
				func() any { if ((nw >= 0) && (nw < 64) && ((cur == nil) || (nw < cur))) { return alPut(uwM, d0, nw) }; return uwM }(),
				valtbl,
			)
		} else {
			return xaAirS3UwInsts(insts, alWrap((i + 1)), n, uwM, valtbl)
		}
	}
}

// True when `op` is a signed/equality 64-bit integer comparison safe for `shl 3` cancellation under `fits60`.
func xaAirS3CmpOpP(op any) any {
	return (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge"))
}

// Match `(l.shl x (i 3))` with `fits60(x)` -> `x`, else nil.
func xaAirS3Shl3Fit(v any, defM any, uwM any, valtbl any) any {
	ins := alGet(defM, v)
	if (ins == nil) {
		return nil
	} else {
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.shl") &&
			pairp(as) &&
			pairp(alTail(as)) &&
			(alTail(alTail(as)) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
			alTruthy(xaAirS3Fits60P(xaAirVOpArg1(nth(0, as)), defM, uwM, valtbl))) {
			return xaAirVOpArg1(nth(0, as))
		} else {
			return nil
		}
	}
}

// Match `(l.and (l.shl x (i 3)) (i M))` (either order) with `M >= 0` and `(M & 7) == 0` -> `(cons x (fxshr M 3))`.
func xaAirS3AndShl3(v any, defM any) any {
	ins := alGet(defM, v)
	if (ins == nil) {
		return nil
	} else {
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (!(alEqual(op, "l.and") && pairp(as) && pairp(alTail(as)) && (alTail(alTail(as)) == nil))) {
			return nil
		} else {
			t0 := xaAirVOpTag(nth(0, as))
			t1 := xaAirVOpTag(nth(1, as))
			vp := func() any {
				if (alEq(t0, alSym("var")) && alEq(t1, alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))
				} else if (alEq(t1, alSym("var")) && alEq(t0, alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(0, as)))
				} else {
					return nil
				}
			}()
			if (vp == nil) {
				return nil
			} else {
				m := alTail(vp)
				sins := alGet(defM, alHead(vp))
				if (alTruthy(xaAirS3FixnumP(m)) &&
					(m >= 0) &&
					((m & 7) == 0) &&
					(!(sins == nil)) &&
					alEqual(alStr(xaAirInstOp(sins)), "l.shl") &&
					alTruthy(func() any {
						sas := xaAirInstArgs(sins)
						return (pairp(sas) &&
							pairp(alTail(sas)) &&
							(alTail(alTail(sas)) == nil) &&
							alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
							alEq(xaAirVOpTag(nth(1, sas)), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(nth(1, sas)), 3))
					}())) {
					return alCons(xaAirVOpArg1(nth(0, xaAirInstArgs(sins))), alShr(m, 3))
				} else {
					return nil
				}
			}
		}
	}
}

// Peel up to `d` invariant `l.add` addends and optional +1 lane step from `idx` down to the IV: `(invs . delta)` or nil.
func xaAirOptLvFrPeelIdx(idx any, iv any, lp any, fx any, invs any, delta int64, d int64) any {
	pn := alVecRef(iv, 1)
	pval := alVecRef(iv, 2)
	unit := func() any { if alTruthy(pval) { return 8 }; return 1 }()
	if ((alTruthy(pval) && alTruthy(xaAirOptLoopXP(idx, pn, true, fx))) ||
		((!alTruthy(pval)) && alTruthy(xaAirOptLoopUP(idx, pn, nil, fx)))) {
		if ((delta == 0) || (delta == 1)) {
			return alCons(reverse(invs), delta)
		} else {
			return nil
		}
	} else if (d <= 0) {
		return nil
	} else if (alEqual(xaAirOptLoopDefOp(idx, fx), "l.add") && (xaListLen(xaAirOptLoopDefArgs(idx, fx)) == 2)) {
		as := xaAirOptLoopDefArgs(idx, fx)
		a0 := nth(0, as)
		a1 := nth(1, as)
		k0 := xaAirOptLoopImm(a0)
		k1 := xaAirOptLoopImm(a1)
		if alEqual(k1, unit) {
			return xaAirOptLvFrPeelIdx(a0, iv, lp, fx, invs, alWrap((delta + 1)), alWrap((d - 1)))
		} else if alEqual(k0, unit) {
			return xaAirOptLvFrPeelIdx(a1, iv, lp, fx, invs, alWrap((delta + 1)), alWrap((d - 1)))
		} else if alTruthy(xaAirOptLoopInvI64P(a1, lp, fx)) {
			return xaAirOptLvFrPeelIdx(a0, iv, lp, fx, alCons(a1, invs), delta, alWrap((d - 1)))
		} else if alTruthy(xaAirOptLoopInvI64P(a0, lp, fx)) {
			return xaAirOptLvFrPeelIdx(a1, iv, lp, fx, alCons(a0, invs), delta, alWrap((d - 1)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Match `(l.loadx (type f64) base idx sc 11|19)` from invariant `f64-vec`: `(list base invs delta)` or nil.
func xaAirOptLvFrLd(op any, lp any, iv any, fx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(op)) { return xaAirOptLoopDef(nth(1, op), fx) }; return nil }()
	as := func() any { if ((!(ins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.loadx")) { return xaAirInstArgs(ins) }; return nil }()
	sc := func() any { if (xaListLen(as) == 5) { return xaAirOptLoopImm(nth(3, as)) }; return nil }()
	disp := func() any { if (xaListLen(as) == 5) { return xaAirOptLoopImm(nth(4, as)) }; return nil }()
	wantSc := func() any { if alTruthy(alVecRef(iv, 2)) { return 1 }; return 8 }()
	d0 := func() any {
		if alEqual(disp, 11) {
			return 0
		} else if alEqual(disp, 19) {
			return 1
		} else {
			return -1
		}
	}()
	if ((d0 >= 0) &&
		alEqual(sc, wantSc) &&
		pairp(nth(0, as)) &&
		alEq(alHead(nth(0, as)), alSym("imm-type")) &&
		alEqual(alStr(nth(1, nth(0, as))), "f64") &&
		alTruthy(xaAirOptLicmVarP(nth(1, as))) &&
		alTruthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1, nth(1, as)), alVecRef(fx, 2)), "f64-vec")) &&
		alTruthy(xaAirOptLoopInvP(nth(1, as), lp, fx))) {
		p := xaAirOptLvFrPeelIdx(nth(2, as), iv, lp, fx, nil, d0, 4)
		if (p == nil) {
			return nil
		} else {
			return []any{nth(1, as), alHead(p), alTail(p)}
		}
	} else {
		return nil
	}
}

// Match a pure `f64` per-lane expression tree at lane `delta` (depth <= 6): `'ld`, `'sc`, `'un`, `'bin`, or `'fma`.
func xaAirOptLvFrTree(op any, delta int64, lp any, iv any, fx any, d int64) any {
	if ((d > 6) ||
		(!alTruthy(xaAirOptLicmVarP(op))) ||
		(!(alEqual(xaAirOptLicmTypeOf(nth(1, op), alVecRef(fx, 2)), "f64")))) {
		return nil
	} else if alTruthy(func() any {
		ld := xaAirOptLvFrLd(op, lp, iv, fx)
		return ((!(ld == nil)) && (nth(2, ld) == delta))
	}()) {
		ld := xaAirOptLvFrLd(op, lp, iv, fx)
		return []any{alSym("ld"), nth(0, ld), nth(1, ld)}
	} else if (alTruthy(xaAirOptLoopInvP(op, lp, fx)) ||
		(alEqual(xaAirOptLoopDefOp(op, fx), "l.bitcast") &&
			(xaListLen(xaAirOptLoopDefArgs(op, fx)) == 2) &&
			numberp(xaAirOptLoopImm(nth(1, xaAirOptLoopDefArgs(op, fx)))))) {
		return []any{alSym("sc"), op}
	} else {
		return xaAirOptLvFrTreeOp(op, delta, lp, iv, fx, d)
	}
}

// Arithmetic node case of `xa-air-opt-lv-fr-tree` (mutual helper, zero non-tail self-recursion).
func xaAirOptLvFrTreeOp(op any, delta int64, lp any, iv any, fx any, d int64) any {
	iop := xaAirOptLoopDefOp(op, fx)
	as := xaAirOptLoopDefArgs(op, fx)
	vop := xaAirOptLvMapVop(iop, "f64")
	site := xaAirOptLicmSite(nth(1, op), alVecRef(fx, 2), alVecRef(fx, 0))
	if ((vop == nil) ||
		alEqual(vop, "v.min") ||
		alEqual(vop, "v.max") ||
		(site == nil) ||
		(!(alHas(alVecRef(lp, 1), nth(0, site))))) {
		return nil
	} else if (alEqual(vop, "v.sqrt") && (xaListLen(as) == 1)) {
		tx := xaAirOptLvFrTree(nth(0, as), delta, lp, iv, fx, alWrap((d + 1)))
		if alTruthy(tx) {
			return []any{alSym("un"), vop, tx}
		} else {
			return nil
		}
	} else if (alEqual(vop, "v.fma") && (xaListLen(as) == 3)) {
		tx := xaAirOptLvFrTree(nth(0, as), delta, lp, iv, fx, alWrap((d + 1)))
		ty := func() any { if alTruthy(tx) { return xaAirOptLvFrTree(nth(1, as), delta, lp, iv, fx, alWrap((d + 1))) }; return nil }()
		tz := func() any { if alTruthy(ty) { return xaAirOptLvFrTree(nth(2, as), delta, lp, iv, fx, alWrap((d + 1))) }; return nil }()
		if alTruthy(tz) {
			return []any{alSym("fma"), tx, ty, tz}
		} else {
			return nil
		}
	} else if (xaListLen(as) == 2) {
		tx := xaAirOptLvFrTree(nth(0, as), delta, lp, iv, fx, alWrap((d + 1)))
		ty := func() any { if alTruthy(tx) { return xaAirOptLvFrTree(nth(1, as), delta, lp, iv, fx, alWrap((d + 1))) }; return nil }()
		if alTruthy(ty) {
			return []any{alSym("bin"), vop, tx, ty}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Collect `(list lds scs has-ld nops)` from tree worklist `wl` (deduplicated).
func xaAirOptLvFrScan(wl any, lds any, scs any, hasLd any, nops int64) any {
	if (wl == nil) {
		return []any{lds, scs, hasLd, nops}
	} else {
		nd := alHead(wl)
		tg := func() any { if pairp(nd) { return alHead(nd) }; return nil }()
		if alEq(tg, alSym("ld")) {
			lk := alCons(nth(1, nd), nth(2, nd))
			return xaAirOptLvFrScan(
				alTail(wl),
				func() any { if alTruthy(xaAirOptLvMemOpP(lk, lds)) { return lds }; return alCons(lk, lds) }(),
				scs,
				true,
				nops,
			)
		} else if alEq(tg, alSym("sc")) {
			s := nth(1, nd)
			return xaAirOptLvFrScan(
				alTail(wl),
				lds,
				func() any { if alTruthy(xaAirOptLvMemOpP(s, scs)) { return scs }; return alCons(s, scs) }(),
				hasLd,
				nops,
			)
		} else if alEq(tg, alSym("un")) {
			return xaAirOptLvFrScan(alCons(nth(2, nd), alTail(wl)), lds, scs, hasLd, alWrap((nops + 1)))
		} else if alEq(tg, alSym("bin")) {
			return xaAirOptLvFrScan(
				alCons(nth(2, nd), alCons(nth(3, nd), alTail(wl))),
				lds,
				scs,
				hasLd,
				alWrap((nops + 1)),
			)
		} else if alEq(tg, alSym("fma")) {
			return xaAirOptLvFrScan(
				alCons(nth(1, nd), alCons(nth(2, nd), alCons(nth(3, nd), alTail(wl)))),
				lds,
				scs,
				hasLd,
				alWrap((nops + 1)),
			)
		} else {
			return xaAirOptLvFrScan(alTail(wl), lds, scs, hasLd, nops)
		}
	}
}

// True when latch arg `la` unconditionally resets cache param `cnm` to `nil` and `cnm` has no in-loop uses (2 exit uses).
func xaAirOptLvFrCacheLaOkP(la any, cnm any, fx any) any {
	blocks := alVecRef(fx, 0)
	return (alEqual(xaAirOptLoopDefOp(la, fx), "h.const") &&
		alEqual(xaAirOptLoopDefArgs(la, fx), []any{[]any{alSym("imm-nil")}}) &&
		(xaAirOptLvVarUses(blocks, 0, alLen(blocks), []any{alSym("var"), cnm}, 0) == 2))
}

// Classify header params `hps[k..]`: returns `(accs . cidxs)` when every param is IV, invariant, proven cache, or `f64` acc.
func xaAirOptLvFrParams(hps any, k int64, iv any, lp any, cmap any, fx any, accs any, cidxs any) any {
	if (hps == nil) {
		return alCons(reverse(accs), reverse(cidxs))
	} else {
		p := alHead(hps)
		pn := nth(0, p)
		la := nth(k, alVecRef(lp, 6))
		if ((k == alVecRef(iv, 0)) || alEqual(la, []any{alSym("var"), pn})) {
			return xaAirOptLvFrParams(alTail(hps), alWrap((k + 1)), iv, lp, cmap, fx, accs, cidxs)
		} else if (alHas(cmap, k) && alTruthy(xaAirOptLvFrCacheLaOkP(la, pn, fx))) {
			return xaAirOptLvFrParams(alTail(hps), alWrap((k + 1)), iv, lp, cmap, fx, accs, alCons(k, cidxs))
		} else if alEqual(nth(1, p), "f64") {
			return xaAirOptLvFrParams(alTail(hps), alWrap((k + 1)), iv, lp, cmap, fx, alCons(k, accs), cidxs)
		} else {
			return nil
		}
	}
}

// Match Mode A update of `f64` acc `(k, pn)` at lane `delta`: `('ufma tx ty)` or `('ubin vop af t)` or nil.
func xaAirOptLvFrUpdA(la any, pn any, delta int64, lp any, iv any, fx any) any {
	op := xaAirOptLoopDefOp(la, fx)
	as := xaAirOptLoopDefArgs(la, fx)
	av := []any{alSym("var"), pn}
	if (alEqual(op, "l.fma") && (xaListLen(as) == 3) && alEqual(nth(2, as), av)) {
		tx := xaAirOptLvFrTree(nth(0, as), delta, lp, iv, fx, 0)
		ty := func() any { if alTruthy(tx) { return xaAirOptLvFrTree(nth(1, as), delta, lp, iv, fx, 0) }; return nil }()
		if (alTruthy(tx) &&
			alTruthy(ty) &&
			alTruthy(nth(2, xaAirOptLvFrScan([]any{tx, ty}, nil, nil, nil, 0)))) {
			return []any{alSym("ufma"), tx, ty}
		} else {
			return nil
		}
	} else if ((xaListLen(as) == 2) &&
		(alEqual(op, "l.fadd") || alEqual(op, "l.fsub") || alEqual(op, "l.fmul"))) {
		vop := xaAirOptLvMapVop(op, "f64")
		af := alEqual(nth(0, as), av)
		bs := alEqual(nth(1, as), av)
		t0 := func() any {
			if (alTruthy(af) && (!alTruthy(bs))) {
				return xaAirOptLvFrTree(nth(1, as), delta, lp, iv, fx, 0)
			} else if (alTruthy(bs) && (!alTruthy(af))) {
				return xaAirOptLvFrTree(nth(0, as), delta, lp, iv, fx, 0)
			} else {
				return nil
			}
		}()
		if (alTruthy(t0) && alTruthy(nth(2, xaAirOptLvFrScan([]any{t0}, nil, nil, nil, 0)))) {
			return []any{alSym("ubin"), vop, af, t0}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Partition `accs` into `(d0-list . d1-list)` of `(k . upd)` for Mode A, or nil.
func xaAirOptLvFrSplitA(accs any, hps any, lp any, iv any, fx any, d0 any, d1 any) any {
	if (accs == nil) {
		return alCons(reverse(d0), reverse(d1))
	} else {
		k := alHead(accs)
		pn := nth(0, nth(k, hps))
		la := nth(k, alVecRef(lp, 6))
		u0 := xaAirOptLvFrUpdA(la, pn, 0, lp, iv, fx)
		u1 := func() any { if alTruthy(u0) { return nil }; return xaAirOptLvFrUpdA(la, pn, 1, lp, iv, fx) }()
		if (!(u0 == nil)) {
			return xaAirOptLvFrSplitA(alTail(accs), hps, lp, iv, fx, alCons(alCons(k, u0), d0), d1)
		} else if (!(u1 == nil)) {
			return xaAirOptLvFrSplitA(alTail(accs), hps, lp, iv, fx, d0, alCons(alCons(k, u1), d1))
		} else {
			return nil
		}
	}
}

// Pair every `(k0 . upd)` in `d0` with an unused matching `(k1 . upd)` in `d1`: list of `(list k0 k1 upd)` or nil.
func xaAirOptLvFrPairA(d0 any, d1 any, used any, acc any) any {
	if (d0 == nil) {
		if (alLen(used) == xaListLen(d1)) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		m := xaAirOptLvFrFindA(alTail(alHead(d0)), d1, used)
		if (m == nil) {
			return nil
		} else {
			return xaAirOptLvFrPairA(
				alTail(d0),
				d1,
				alPut(used, m, true),
				alCons([]any{alHead(alHead(d0)), m, alTail(alHead(d0))}, acc),
			)
		}
	}
}

// Find first unused `(k1 . u1)` in `d1` with `u1 == want`, returning `k1` or nil.
func xaAirOptLvFrFindA(want any, d1 any, used any) any {
	if (d1 == nil) {
		return nil
	} else if ((!(alHas(used, alHead(alHead(d1))))) && alEqual(alTail(alHead(d1)), want)) {
		return alHead(alHead(d1))
	} else {
		return xaAirOptLvFrFindA(want, alTail(d1), used)
	}
}

// Match Mode B updates for `accs` (`step = 1`, `2..4` accs): list of `(list k sop af tree)` or nil.
func xaAirOptLvFrMatchB(accs any, hps any, lp any, iv any, fx any, out any) any {
	if (accs == nil) {
		return reverse(out)
	} else {
		k := alHead(accs)
		pn := nth(0, nth(k, hps))
		av := []any{alSym("var"), pn}
		la := nth(k, alVecRef(lp, 6))
		op := xaAirOptLoopDefOp(la, fx)
		as := xaAirOptLoopDefArgs(la, fx)
		ok := ((xaListLen(as) == 2) && (alEqual(op, "l.fadd") || alEqual(op, "l.fsub")))
		af := alAnd(ok, func() any { return alEqual(nth(0, as), av) })
		bs := alAnd(ok, func() any { return (alEqual(op, "l.fadd") && alEqual(nth(1, as), av)) })
		t0 := func() any {
			if (alTruthy(af) && (!alTruthy(bs))) {
				return xaAirOptLvFrTree(nth(1, as), 0, lp, iv, fx, 0)
			} else if (alTruthy(bs) && (!alTruthy(af))) {
				return xaAirOptLvFrTree(nth(0, as), 0, lp, iv, fx, 0)
			} else {
				return nil
			}
		}()
		if (alTruthy(t0) && alTruthy(nth(2, xaAirOptLvFrScan([]any{t0}, nil, nil, nil, 0)))) {
			return xaAirOptLvFrMatchB(alTail(accs), hps, lp, iv, fx, alCons([]any{k, op, af, t0}, out))
		} else {
			return nil
		}
	}
}

