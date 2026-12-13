// [Alien pure view (go) | 146 fns, 0 structs | 0 effectful]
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

// Chase the `h.refine`/`h.check` substitution map up to 64 hops to find the underlying SSA value name.
func xaAirH2lResolveVar(vn any, subst any, steps any) any {
	if (steps >= 64) {
		return vn
	} else {
		nv := xaSbGetVal(vn, subst)
		if (nv == nil) {
			return vn
		} else {
			return xaAirH2lResolveVar(nv, subst, alWrap((steps + 1)))
		}
	}
}

// Rewrite SSA variable arguments inside a `blk-ref` operand through the substitution map.
func xaAirH2lSubstBlkref(opnd any, subst any) any {
	if (pairp(opnd) && alEq(alHead(opnd), alSym("blk-ref"))) {
		args := nth(2, opnd)
		next := xaAirH2lSubstOps(args, subst)
		if alEq(args, next) {
			return opnd
		} else {
			return []any{alSym("blk-ref"), nth(1, opnd), next}
		}
	} else {
		return opnd
	}
}

// Rewrite a single AIR operand, keeping the original record when an alias does not change it.
func xaAirH2lSubstOp(opnd any, subst any) any {
	if (!pairp(opnd)) {
		return opnd
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("var")) {
			v := alHead(alTail(opnd))
			root := xaAirH2lResolveVar(v, subst, 0)
			if alEq(v, root) {
				return opnd
			} else {
				return []any{alSym("var"), root}
			}
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirH2lSubstBlkref(opnd, subst)
		} else if alEq(tag, alSym("sw-arm")) {
			ref := nth(2, opnd)
			next := xaAirH2lSubstBlkref(ref, subst)
			if alEq(ref, next) {
				return opnd
			} else {
				return []any{alSym("sw-arm"), nth(1, opnd), next}
			}
		} else {
			return opnd
		}
	}
}

// Copy the checked prefix only after finding a changed operand.
// local
func xaAirH2lSubstPrefix(ops any, stop any, acc any) any {
	if alEq(ops, stop) {
		return acc
	} else {
		return xaAirH2lSubstPrefix(alTail(ops), stop, alCons(alHead(ops), acc))
	}
}

// Rewrite the suffix once the first alias is found.
// local
func xaAirH2lSubstTail(ops any, subst any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirH2lSubstTail(alTail(ops), subst, alCons(xaAirH2lSubstOp(alHead(ops), subst), acc))
	}
}

// Find the first changed operand, returning the input list without allocation if nothing changes.
// local
func xaAirH2lSubstScan(ops any, orig any, subst any) any {
	if (ops == nil) {
		return orig
	} else {
		next := xaAirH2lSubstOp(alHead(ops), subst)
		if alEq(next, alHead(ops)) {
			return xaAirH2lSubstScan(alTail(ops), orig, subst)
		} else {
			return xaAirH2lSubstTail(alTail(ops), subst, alCons(next, xaAirH2lSubstPrefix(orig, ops, nil)))
		}
	}
}

// Reuse the original operand list unless the refine/check map actually rewrites it.
func xaAirH2lSubstOps(ops any, subst any) any {
	if ((ops == nil) || (alLen(subst) == 0)) {
		return ops
	} else {
		return xaAirH2lSubstScan(ops, ops, subst)
	}
}

// Direct runtime-mapped H ops (fallback for larger vec.new or ops without inline fast paths)
func xaAirH2lRtOpName(op any, args any) any {
	if alEqual(op, "h.div") {
		return "rt_div2"
	} else if alEqual(op, "h.mod") {
		return "rt_mod2"
	} else if alEqual(op, "h.vec.len") {
		return "rt_b_vec_len"
	} else if alEqual(op, "h.vec.new") {
		return "rt_b_vec"
	} else if alEqual(op, "h.vec.ref") {
		return "rt_b_vec_ref"
	} else if alEqual(op, "h.vec.set") {
		return "rt_b_vec_set"
	} else if alEqual(op, "h.vec.set.reuse") {
		return "rt_fbip_vec_set"
	} else if alEqual(op, "h.str.len") {
		return "rt_b_string_length"
	} else if alEqual(op, "h.str.byte") {
		return "rt_b_char_code_at"
	} else if alEqual(op, "h.str.cat") {
		if (xaListLen(args) == 2) {
			return "rt_str_append2"
		} else {
			return "rt_b_string_append"
		}
	} else if alEqual(op, "h.map.get") {
		return "rt_b_map_get"
	} else if alEqual(op, "h.map.put") {
		return "rt_b_map_put"
	} else if alEqual(op, "h.map.put.reuse") {
		return "rt_fbip_map_put"
	} else if alEqual(op, "h.rev.reuse") {
		return "rt_fbip_reverse"
	} else if alEqual(op, "h.f64.box") {
		return "rt_f64_box"
	} else if alEqual(op, "h.f64.unbox") {
		return "rt_f64_unbox"
	} else if alEqual(op, "h.fuel") {
		return "rt_sandbox_tick"
	} else {
		return nil
	}
}

// Pair alloc / car / cdr
// Lower `h.cons` into a 24-byte `l.alloc` (header 6152), car/cdr stores at offsets 8 and 16, and tag-1
// pointer tagging.
func xaAirH2lEmitCons(aOp any, bOp any, dst any, facts any, attrs any, st any) any {
	pr := xaAirH2lEmitFresh(
		"ptr",
		"l.alloc",
		[]any{[]any{alSym("imm-i"), 24}, []any{alSym("imm-i"), 6152}},
		st,
	)
	p := alHead(pr)
	__th_1 := xaAirH2lEmit(
		nil,
		"l.store",
		[]any{[]any{alSym("imm-type"), "val"}, []any{alSym("var"), p}, []any{alSym("imm-i"), 8}, aOp},
		nil,
		alTail(pr),
	)
	__th_2 := xaAirH2lEmit(
		nil,
		"l.store",
		[]any{[]any{alSym("imm-type"), "val"}, []any{alSym("var"), p}, []any{alSym("imm-i"), 16}, bOp},
		nil,
		__th_1,
	)
	return xaAirH2lEmitFacts(
		[]any{[]any{dst, "val"}},
		"l.tag",
		[]any{[]any{alSym("var"), p}, []any{alSym("imm-i"), 1}},
		facts,
		attrs,
		__th_2,
	)
}

// Lower `h.car`/`h.cdr` into a direct `l.load` when known-pair, a tag-1 trap-pair check when proven
// non-nil, otherwise check tag 1, return `nil` on `nil` (word 7), or trap `pair`.
func xaAirH2lEmitCarCdr(off any, xOp any, dst any, knownPair any, nonNilP any, st any) any {
	if alTruthy(knownPair) {
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.load",
			[]any{[]any{alSym("imm-type"), "val"}, xOp, []any{alSym("imm-i"), off}},
			nil,
			st,
		)
	} else if alTruthy(nonNilP) {
		src := xaAirH2lStSrc(st)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
		tgr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		ipr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 1}},
			alTail(tgr),
		)
		brp := xaAirH2lFreshBlk(alTail(ipr))
		pblk := alHead(brp)
		brt := xaAirH2lEnsureTypeTrapBlk("pair", src, alTail(brp))
		tblk := alHead(brt)
		__th_1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ipr), pblk, nil, tblk, nil, src), alTail(brt))
		__th_2 := xaAirH2lFinishLocalTrapBlk("pair", tblk, src, __th_1)
		__th_3 := xaAirH2lOpenBlk(pblk, nil, nil, __th_2)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.load",
			[]any{[]any{alSym("imm-type"), "val"}, xOp, []any{alSym("imm-i"), off}},
			nil,
			__th_3,
		)
	} else {
		src := xaAirH2lStSrc(st)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
		w := alHead(wr)
		tgr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		ipr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 1}},
			alTail(tgr),
		)
		brp := xaAirH2lFreshBlk(alTail(ipr))
		pblk := alHead(brp)
		brc := xaAirH2lFreshBlk(alTail(brp))
		cblk := alHead(brc)
		brn := xaAirH2lFreshBlk(alTail(brc))
		nblk := alHead(brn)
		brt := xaAirH2lEnsureTypeTrapBlk("pair", src, alTail(brn))
		tblk := alHead(brt)
		brj := xaAirH2lFreshBlk(alTail(brt))
		jblk := alHead(brj)
		st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ipr), pblk, nil, cblk, nil, src), alTail(brj))
		st2 := xaAirH2lOpenBlk(pblk, nil, nil, st1)
		lr := xaAirH2lEmitFresh(
			"val",
			"l.load",
			[]any{[]any{alSym("imm-type"), "val"}, xOp, []any{alSym("imm-i"), off}},
			st2,
		)
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(lr)}, src), alTail(lr))
		st4 := xaAirH2lOpenBlk(cblk, nil, []any{"cold"}, st3)
		inr := xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 7}}, st4)
		st5 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(inr), nblk, nil, tblk, nil, src), alTail(inr))
		st5b := xaAirH2lFinishLocalTrapBlk("pair", tblk, src, st5)
		st6 := xaAirH2lOpenBlk(nblk, nil, []any{"cold"}, st5b)
		rnr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, st6)
		__th_1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(rnr)}, src), alTail(rnr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, __th_1)
	}
}

// For a proven pair-or-nil, branch on nil alone and retain the nil result without touching memory.
func xaAirH2lEmitListField(off any, xOp any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
	nr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	p := xaAirH2lFreshBlk(alTail(nr))
	n := xaAirH2lFreshBlk(alTail(p))
	j := xaAirH2lFreshBlk(alTail(n))
	ps := func() any {
		__th_1 := alTail(j)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(nr), alHead(n), nil, alHead(p), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(p), nil, nil, __th_2)
	}()
	lr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, xOp, []any{alSym("imm-i"), off}},
		ps,
	)
	ns := func() any {
		__th_1 := alTail(lr)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(j), []any{alHead(lr)}, src), __th_1)
		return xaAirH2lOpenBlk(alHead(n), nil, []any{"cold"}, __th_2)
	}()
	nv := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, ns)
	__th_1 := alTail(nv)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(j), []any{alHead(nv)}, src), __th_1)
	return xaAirH2lOpenBlk(alHead(j), []any{[]any{dst, "val", nil}}, nil, __th_2)
}

// Lower pair access without computing arithmetic metadata, selecting the weakest check needed by the operand facts.
func xaAirH2lLowerCarCdr(op any, dsts any, origArgs any, args any, attrs any, valtbl any, blocks any, st any) any {
	x := alHead(args)
	o := alHead(origArgs)
	kmap := xaAirH2lStKmap(st)
	k := xaAirVGetAttr(attrs, "k0")
	nn := (!(xaAirVGetAttr(attrs, "non-nil") == nil))
	dst := func() any { if pairp(dsts) { return alHead(alHead(dsts)) }; return nil }()
	off := func() any { if alEqual(op, "h.car") { return 7 }; return 15 }()
	xk := xaAirH2lOpKnownKind(x, kmap, valtbl, blocks)
	kp := alOr(
		alEqual(alTail(k), "pair"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(o, kmap, "pair"),
				func() any {
					return xaAirH2lOpIsKindP(x, kmap, "pair")
				},
			)
		},
	)
	kl := alAnd(
		(!alTruthy(kp)),
		func() any {
			return alOr(
				alEqual(alTail(k), "list"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(o, kmap, "list"),
						func() any {
							return xaAirH2lOpIsKindP(x, kmap, "list")
						},
					)
				},
			)
		},
	)
	if ((!alTruthy(kp)) && (!alTruthy(kl)) && (!(alTruthy(xaAirH2lKindMayBeP(xk, "pair"))))) {
		if alEqual(xk, "nil") {
			return xaAirH2lEmitDst(dst, "val", "h.const", []any{[]any{alSym("imm-nil")}}, nil, st)
		} else {
			return xaAirH2lEmitFacts(
				dsts,
				"call.rt",
				[]any{
					[]any{
						alSym("imm-sym"),
						func() any { if alEqual(op, "h.car") { return "rt_b_car" }; return "rt_b_cdr" }(),
					},
					x,
				},
				nil,
				attrs,
				st,
			)
		}
	} else if (alTruthy(kl) && (!alTruthy(nn))) {
		return xaAirH2lEmitListField(off, x, dst, st)
	} else {
		return xaAirH2lEmitCarCdr(
			off,
			x,
			dst,
			alOr(kp, func() any { return alAnd(kl, func() any { return nn }) }),
			nn,
			st,
		)
	}
}

// Lower `(at x i)` of unknown kind: a plain vector (tag 5, subtag 104) with a fixnum 0 <= i < len loads inline; any
// other value or index takes a cold `rt_b_at` call, so results and errors are unchanged.
func xaAirH2lEmitAtFast(xOp any, iOp any, constK any, knownFix any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	brs := xaAirH2lFreshBlk(st)
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, alTail(brj))
	tgr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	i5r := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 5}},
		alTail(tgr),
	)
	brh := xaAirH2lFreshBlk(alTail(i5r))
	st1 := func() any {
		__th_1 := alTail(brh)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i5r), alHead(brh), nil, sblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brh), nil, nil, __th_2)
	}()
	hdrr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), -5}},
		st1,
	)
	subr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 248}},
		alTail(hdrr),
	)
	isr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 104}},
		alTail(subr),
	)
	brl := xaAirH2lFreshBlk(alTail(isr))
	st2 := func() any {
		__th_1 := alTail(brl)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), alHead(brl), nil, sblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brl), nil, nil, __th_2)
	}()
	st3 := func() any {
		if ((!(constK == nil)) || alTruthy(knownFix)) {
			return st2
		} else {
			wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{iOp}, st2)
			itr := xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 7}},
				alTail(wir),
			)
			ifr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(itr)}, []any{alSym("imm-i"), 0}},
				alTail(itr),
			)
			bri := xaAirH2lFreshBlk(alTail(ifr))
			__th_1 := alTail(bri)
			__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), alHead(bri), nil, sblk, nil, src), __th_1)
			return xaAirH2lOpenBlk(alHead(bri), nil, nil, __th_2)
		}
	}()
	uir := func() any {
		if (!(constK == nil)) {
			return alCons([]any{alSym("imm-i"), constK}, st3)
		} else {
			wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{iOp}, st3)
			sr := xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 3}},
				alTail(wir),
			)
			return alCons([]any{alSym("var"), alHead(sr)}, alTail(sr))
		}
	}()
	uiOp := alHead(uir)
	lr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 3}},
		alTail(uir),
	)
	bndr := xaAirH2lEmitFresh("b1", "l.ult", []any{uiOp, []any{alSym("var"), alHead(lr)}}, alTail(lr))
	brf := xaAirH2lFreshBlk(alTail(bndr))
	st4 := func() any {
		__th_1 := alTail(brf)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(bndr), alHead(brf), nil, sblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brf), nil, nil, __th_2)
	}()
	er := func() any {
		if (!(constK == nil)) {
			return xaAirH2lEmitFresh(
				"val",
				"l.load",
				[]any{[]any{alSym("imm-type"), "val"}, xOp, []any{alSym("imm-i"), (11 + (8 * constK))}},
				st4,
			)
		} else {
			return xaAirH2lEmitFresh(
				"val",
				"l.loadx",
				[]any{
					[]any{alSym("imm-type"), "val"},
					xOp,
					uiOp,
					[]any{alSym("imm-i"), 8},
					[]any{alSym("imm-i"), 11},
				},
				st4,
			)
		}
	}()
	st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(er)}, src), alTail(er))
	st6 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st5)
	svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), "rt_b_at"}, xOp, iOp}, st6)
	st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st7)
}

// Emit the tag-5 and header-subtag `sub` checks on `x-op`, branching to `fail-blk` on a mismatch; returns the state
// positioned in the block where both checks passed.
func xaAirH2lEmitSubtagGuard(xOp any, sub any, failBlk any, src any, st any) any {
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
	tgr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	i5r := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 5}},
		alTail(tgr),
	)
	brh := xaAirH2lFreshBlk(alTail(i5r))
	st1 := func() any {
		__th_1 := alTail(brh)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i5r), alHead(brh), nil, failBlk, nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brh), nil, nil, __th_2)
	}()
	hdrr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), -5}},
		st1,
	)
	subr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 248}},
		alTail(hdrr),
	)
	isr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), sub}},
		alTail(subr),
	)
	brl := xaAirH2lFreshBlk(alTail(isr))
	__th_1 := alTail(brl)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), alHead(brl), nil, failBlk, nil, src), __th_1)
	return xaAirH2lOpenBlk(alHead(brl), nil, nil, __th_2)
}

// Emit the fixnum-tag check on `i-op`, branching to `fail-blk` otherwise; returns the state positioned in the block
// where it passed.
func xaAirH2lEmitFixGuard(iOp any, failBlk any, src any, st any) any {
	wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{iOp}, st)
	itr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 7}},
		alTail(wir),
	)
	ifr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(itr)}, []any{alSym("imm-i"), 0}},
		alTail(itr),
	)
	bri := xaAirH2lFreshBlk(alTail(ifr))
	__th_1 := alTail(bri)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), alHead(bri), nil, failBlk, nil, src), __th_1)
	return xaAirH2lOpenBlk(alHead(bri), nil, nil, __th_2)
}

// Continue in a fresh block after a successful runtime guard, or branch to the shared fallback.
func xaAirH2lGuard(cmp any, args any, fail any, src any, st any) any {
	test := xaAirH2lEmitFresh("b1", cmp, args, st)
	next := xaAirH2lFreshBlk(alTail(test))
	__th_1 := alTail(next)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(test), alHead(next), nil, fail, nil, src), __th_1)
	return xaAirH2lOpenBlk(alHead(next), nil, nil, __th_2)
}

// Guard an inline FFI base pointer (and optional byte offset) as fixnums with `wp > 0` (and `wp + wo > 0`),
// branching to `fail` on any edge case and returning `(cons ptr-var st)` in the open fast block.
// local
func xaAirH2lEmitFfiPtrGuard(pOp any, offOp any, kp any, koff any, fail any, src any, st any) any {
	s0 := func() any { if alTruthy(kp) { return st }; return xaAirH2lEmitFixGuard(pOp, fail, src, st) }()
	wpr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{pOp}, s0)
	s1 := xaAirH2lGuard(
		"l.gt",
		[]any{[]any{alSym("var"), alHead(wpr)}, []any{alSym("imm-i"), 0}},
		fail,
		src,
		alTail(wpr),
	)
	if (offOp == nil) {
		sr := xaAirH2lEmitFresh(
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), alHead(wpr)}, []any{alSym("imm-i"), 3}},
			s1,
		)
		return xaAirH2lEmitFreshAttrs(
			"ptr",
			"l.i64.to.ptr",
			[]any{[]any{alSym("var"), alHead(sr)}},
			[]any{[]any{"cap", "ffi"}},
			alTail(sr),
		)
	} else {
		s2 := func() any { if alTruthy(koff) { return s1 }; return xaAirH2lEmitFixGuard(offOp, fail, src, s1) }()
		wor := xaAirH2lEmitFresh("i64", "l.val.bits", []any{offOp}, s2)
		sumr := xaAirH2lEmitFresh(
			"i64",
			"l.add",
			[]any{[]any{alSym("var"), alHead(wpr)}, []any{alSym("var"), alHead(wor)}},
			alTail(wor),
		)
		s3 := xaAirH2lGuard(
			"l.gt",
			[]any{[]any{alSym("var"), alHead(sumr)}, []any{alSym("imm-i"), 0}},
			fail,
			src,
			alTail(sumr),
		)
		sr := xaAirH2lEmitFresh(
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), alHead(sumr)}, []any{alSym("imm-i"), 3}},
			s3,
		)
		return xaAirH2lEmitFreshAttrs(
			"ptr",
			"l.i64.to.ptr",
			[]any{[]any{alSym("var"), alHead(sr)}},
			[]any{[]any{"cap", "ffi"}},
			alTail(sr),
		)
	}
}

// Guard inline FFI base pointer and byte offset as fixnums with `wp > 0` and `wp + wo > 0`, returning
// `(list base-ptr off-i64 st)` in the open fast block so LICM hoists `base-ptr` and `l.loadx`/`l.storex` fold constants.
// local
func xaAirH2lEmitFfiBaseOff(pOp any, offOp any, kp any, koff any, fail any, src any, st any) any {
	s0 := func() any { if alTruthy(kp) { return st }; return xaAirH2lEmitFixGuard(pOp, fail, src, st) }()
	wpr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{pOp}, s0)
	s1 := xaAirH2lGuard(
		"l.gt",
		[]any{[]any{alSym("var"), alHead(wpr)}, []any{alSym("imm-i"), 0}},
		fail,
		src,
		alTail(wpr),
	)
	s2 := func() any { if alTruthy(koff) { return s1 }; return xaAirH2lEmitFixGuard(offOp, fail, src, s1) }()
	wor := xaAirH2lEmitFresh("i64", "l.val.bits", []any{offOp}, s2)
	sumr := xaAirH2lEmitFresh(
		"i64",
		"l.add",
		[]any{[]any{alSym("var"), alHead(wpr)}, []any{alSym("var"), alHead(wor)}},
		alTail(wor),
	)
	s3 := xaAirH2lGuard(
		"l.gt",
		[]any{[]any{alSym("var"), alHead(sumr)}, []any{alSym("imm-i"), 0}},
		fail,
		src,
		alTail(sumr),
	)
	br := xaAirH2lEmitFresh(
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(wpr)}, []any{alSym("imm-i"), 3}},
		s3,
	)
	pr := xaAirH2lEmitFreshAttrs(
		"ptr",
		"l.i64.to.ptr",
		[]any{[]any{alSym("var"), alHead(br)}},
		[]any{[]any{"cap", "ffi"}},
		alTail(br),
	)
	or1 := xaAirH2lEmitFresh(
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(wor)}, []any{alSym("imm-i"), 3}},
		alTail(pr),
	)
	return []any{alHead(pr), alHead(or1), alTail(or1)}
}

// True for an `ffi-read-f64` / `ffi-read-f32` call lowered inline to an unboxed `f64` join.
func xaAirH2lFfiF64ReadP(cname any, args any, valtbl any) any {
	return ((alEqual(cname, "rt_ffi_read_f64") || alEqual(cname, "rt_ffi_read_f32")) &&
		(xaListLen(args) == 3) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val"))
}

// True for an `ffi-write-f64` / `ffi-write-f32` call lowered inline as an unboxed `f64` consumer.
func xaAirH2lFfiF64WriteP(cname any, args any, valtbl any) any {
	return ((alEqual(cname, "rt_ffi_write_f64") || alEqual(cname, "rt_ffi_write_f32")) &&
		(xaListLen(args) == 4) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(3, args), valtbl), "val"))
}

// True for an `ffi-f64-dot-ptr` call lowered through `rt_ffi_f64_dot_ptr_u` to an unboxed `f64`.
func xaAirH2lFfiF64DotP(cname any, args any, dst any, valtbl any) any {
	return ((!(dst == nil)) &&
		alEqual(cname, "rt_ffi_f64_dot_ptr") &&
		(xaListLen(args) == 4) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(3, args), valtbl), "val"))
}

// Lower `(ffi-read-f64 p off)` / `(ffi-read-f32 p off)` inline with canonical sandbox/address guards into an
// unboxed `f64` join (`cvtss2sd`/`fcvt` widens f32), eliding heap boxing for f64 consumers.
// local
func xaAirH2lEmitFfiF64Read(f32P any, args any, origArgs any, valtbl any, blocks any, kmap any, dst any, facts any, attrs any, st0 any) any {
	src := xaAirH2lStSrc(st0)
	slow := xaAirH2lFreshBlk(st0)
	fail := alHead(slow)
	join := xaAirH2lFreshBlk(alTail(slow))
	sbm := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		alTail(join),
	)
	sbc := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(sbm)}, []any{alSym("imm-i"), 2}},
		alTail(sbm),
	)
	sbo := xaAirH2lFreshBlk(alTail(sbc))
	s0 := func() any {
		__th_1 := alTail(sbo)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(sbc), fail, nil, alHead(sbo), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(sbo), nil, nil, __th_2)
	}()
	kp := xaAirH2lArgFixP(1, nil, origArgs, args, kmap, valtbl, blocks)
	koff := xaAirH2lArgFixP(2, nil, origArgs, args, kmap, valtbl, blocks)
	bo := xaAirH2lEmitFfiBaseOff(nth(1, args), nth(2, args), kp, koff, fail, src, s0)
	mty := func() any { if alTruthy(f32P) { return "f32" }; return "f64" }()
	lr := xaAirH2lEmitFresh(
		mty,
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), mty},
			[]any{alSym("var"), nth(0, bo)},
			[]any{alSym("var"), nth(1, bo)},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 0},
		},
		nth(2, bo),
	)
	fr := func() any { if alTruthy(f32P) { return xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), alHead(lr)}}, alTail(lr)) }; return lr }()
	s1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(fr)}, src), alTail(fr))
	s2 := xaAirH2lOpenBlk(fail, nil, []any{"cold"}, s1)
	cattrs := func() any { if (attrs == nil) { return []any{[]any{"cap", "ffi"}} }; return attrs }()
	cv := xaAirH2lEmitFreshAttrs("val", "call.rt", args, cattrs, s2)
	uv := xaAirH2lEmitFresh(
		"f64",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_f64_unbox"}, []any{alSym("var"), alHead(cv)}},
		alTail(cv),
	)
	s3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(uv)}, src), alTail(uv))
	fvr := xaAirH2lFreshVal(s3)
	s4 := xaAirH2lOpenBlk(alHead(join), []any{[]any{alHead(fvr), "f64", nil}}, nil, alTail(fvr))
	return alTail(xaAirH2lBoxF64To(alHead(fvr), dst, facts, nil, s4))
}

// Lower `(ffi-write-f64 p off v)` / `(ffi-write-f32 p off v)` inline, reading unboxed `f64` directly from
// `f64-unbox-map` (re-boxing only on the cold fallback for sandbox/OOB/BigInt/non-f64 values).
// local
func xaAirH2lEmitFfiF64Write(f32P any, args any, origArgs any, valtbl any, blocks any, kmap any, dst any, attrs any, st0 any) any {
	xOp := nth(3, args)
	uvX := xaAirH2lLookupUnboxedF64(xOp, st0)
	src := xaAirH2lStSrc(st0)
	slow := xaAirH2lFreshBlk(st0)
	fail := alHead(slow)
	join := xaAirH2lFreshBlk(alTail(slow))
	sbm := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		alTail(join),
	)
	sbc := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(sbm)}, []any{alSym("imm-i"), 2}},
		alTail(sbm),
	)
	sbo := xaAirH2lFreshBlk(alTail(sbc))
	s0 := func() any {
		__th_1 := alTail(sbo)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(sbc), fail, nil, alHead(sbo), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(sbo), nil, nil, __th_2)
	}()
	kp := xaAirH2lArgFixP(1, nil, origArgs, args, kmap, valtbl, blocks)
	koff := xaAirH2lArgFixP(2, nil, origArgs, args, kmap, valtbl, blocks)
	bo := xaAirH2lEmitFfiBaseOff(nth(1, args), nth(2, args), kp, koff, fail, src, s0)
	kx := alOr(
		(!(uvX == nil)),
		func() any {
			return xaAirH2lArgKindP(3, nil, origArgs, args, kmap, "f64")
		},
	)
	fr := xaAirH2lUnboxF64Chk(xOp, kx, fail, src, nth(2, bo))
	lane := func() any { if alTruthy(f32P) { return xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", []any{[]any{alSym("var"), alHead(fr)}}, alTail(fr)) }; return fr }()
	mty := func() any { if alTruthy(f32P) { return "f32" }; return "f64" }()
	s1 := xaAirH2lEmitFacts(
		nil,
		"l.storex",
		[]any{
			[]any{alSym("imm-type"), mty},
			[]any{alSym("var"), nth(0, bo)},
			[]any{alSym("var"), nth(1, bo)},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 0},
			[]any{alSym("var"), alHead(lane)},
		},
		nil,
		nil,
		alTail(lane),
	)
	nr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, s1)
	s2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(nr)}, src), alTail(nr))
	s3 := xaAirH2lOpenBlk(fail, nil, []any{"cold"}, s2)
	cattrs := func() any { if (attrs == nil) { return []any{[]any{"cap", "ffi"}} }; return attrs }()
	ret := func() any {
		if (!(uvX == nil)) {
			bx := xaAirH2lBoxF64To(uvX, nil, nil, nil, s3)
			return xaAirH2lEmitFreshAttrs(
				"val",
				"call.rt",
				[]any{nth(0, args), nth(1, args), nth(2, args), []any{alSym("var"), alHead(bx)}},
				cattrs,
				alTail(bx),
			)
		} else {
			return xaAirH2lEmitFreshAttrs("val", "call.rt", args, cattrs, s3)
		}
	}()
	s4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(ret)}, src), alTail(ret))
	return xaAirH2lOpenBlk(alHead(join), []any{[]any{dst, "val", nil}}, nil, s4)
}

// Lower `(ffi-f64-dot-ptr a b n)` through its zero-alloc raw-f64 entry `rt_ffi_f64_dot_ptr_u`.
// local
func xaAirH2lEmitFfiF64Dot(args any, dst any, facts any, attrs any, st any) any {
	cattrs := func() any { if (attrs == nil) { return []any{[]any{"cap", "ffi"}} }; return attrs }()
	ur := xaAirH2lEmitFreshAttrs(
		"f64",
		"call.rt",
		alCons([]any{alSym("imm-sym"), "rt_ffi_f64_dot_ptr_u"}, alTail(args)),
		cattrs,
		st,
	)
	return alTail(xaAirH2lBoxF64To(alHead(ur), dst, facts, nil, alTail(ur)))
}

// Inline constant-length (`0 <= klen <= 64`) `ffi-memcpy` / `ffi-copy-at` into `l.memcpy` with canonical
// `(tc.load sandbox == 2)` and address guards, falling back to the cold runtime routine on edge cases.
// local
func xaAirH2lEmitFfiCopy(copyAtP any, args any, origArgs any, klen any, valtbl any, blocks any, kmap any, dst any, attrs any, st0 any) any {
	src := xaAirH2lStSrc(st0)
	slow := xaAirH2lFreshBlk(st0)
	fail := alHead(slow)
	join := xaAirH2lFreshBlk(alTail(slow))
	sbm := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		alTail(join),
	)
	sbc := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(sbm)}, []any{alSym("imm-i"), 2}},
		alTail(sbm),
	)
	sbo := xaAirH2lFreshBlk(alTail(sbc))
	s0 := func() any {
		__th_1 := alTail(sbo)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(sbc), fail, nil, alHead(sbo), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(sbo), nil, nil, __th_2)
	}()
	kd := xaAirH2lArgFixP(1, nil, origArgs, args, kmap, valtbl, blocks)
	kdo := func() any { if alTruthy(copyAtP) { return xaAirH2lArgFixP(2, nil, origArgs, args, kmap, valtbl, blocks) }; return nil }()
	ks := xaAirH2lArgFixP(
		func() any { if alTruthy(copyAtP) { return 3 }; return 2 }(),
		nil,
		origArgs,
		args,
		kmap,
		valtbl,
		blocks,
	)
	kso := func() any { if alTruthy(copyAtP) { return xaAirH2lArgFixP(4, nil, origArgs, args, kmap, valtbl, blocks) }; return nil }()
	dr := xaAirH2lEmitFfiPtrGuard(
		nth(1, args),
		func() any { if alTruthy(copyAtP) { return nth(2, args) }; return nil }(),
		kd,
		kdo,
		fail,
		src,
		s0,
	)
	sr := xaAirH2lEmitFfiPtrGuard(
		nth(func() any { if alTruthy(copyAtP) { return 3 }; return 2 }(), args),
		func() any { if alTruthy(copyAtP) { return nth(4, args) }; return nil }(),
		ks,
		kso,
		fail,
		src,
		alTail(dr),
	)
	s1 := func() any {
		if (klen > 0) {
			return xaAirH2lEmitFacts(
				nil,
				"l.memcpy",
				[]any{
					[]any{alSym("var"), alHead(dr)},
					[]any{alSym("var"), alHead(sr)},
					[]any{alSym("imm-i"), klen},
				},
				nil,
				nil,
				alTail(sr),
			)
		} else {
			return alTail(sr)
		}
	}()
	res := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-i"), klen}}, s1)
	s2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(res)}, src), alTail(res))
	s3 := xaAirH2lOpenBlk(fail, nil, []any{"cold"}, s2)
	ret := xaAirH2lEmitFreshAttrs(
		"val",
		"call.rt",
		args,
		func() any { if (attrs == nil) { return []any{[]any{"cap", "ffi"}} }; return attrs }(),
		s3,
	)
	s4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(ret)}, src), alTail(ret))
	return xaAirH2lOpenBlk(alHead(join), []any{[]any{dst, "val", nil}}, nil, s4)
}

// Inline certified affine `strbuf-push-byte!` updates for writable builders with spare capacity (the nursery or
// current arena, or old space outside arenas: `xa-air-h2l-word-owner-guard`, the test the runtime appends apply).
// Frozen, full, sandboxed, and ill-typed calls branch to the cold `rt_fbip_strbuf_push_byte` slow path. The byte's
// fixnum check (skipped when `kf` proves it) comes first and the builder's tag and subtag guards are skipped when
// `ksb` proves it a builder, so the sandbox check heads the checks the writable-flag pass (xa-air-opt-pwf-fn) elides.
// local
func xaAirH2lEmitStrbufPushByte(args any, kf any, ksb any, dst any, st any) any {
	sbOp := nth(1, args)
	bOp := nth(2, args)
	src := xaAirH2lStSrc(st)
	slow := xaAirH2lFreshBlk(st)
	fail := alHead(slow)
	join := xaAirH2lFreshBlk(alTail(slow))
	sf := func() any { if alTruthy(kf) { return alTail(join) }; return xaAirH2lEmitFixGuard(bOp, fail, src, alTail(join)) }()
	sbm := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		sf,
	)
	s0 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(sbm)}, []any{alSym("imm-i"), 2}},
		fail,
		src,
		alTail(sbm),
	)
	s2 := func() any { if alTruthy(ksb) { return s0 }; return xaAirH2lEmitSubtagGuard(sbOp, 208, fail, src, s0) }()
	s3 := xaAirH2lWordOwnerGuard(sbOp, fail, src, s2)
	nr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, sbOp, []any{alSym("imm-i"), 3}},
		s3,
	)
	capr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, sbOp, []any{alSym("imm-i"), 11}},
		alTail(nr),
	)
	s4 := xaAirH2lGuard(
		"l.ult",
		[]any{[]any{alSym("var"), alHead(nr)}, []any{alSym("var"), alHead(capr)}},
		fail,
		src,
		alTail(capr),
	)
	bw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{bOp}, s4)
	raw := xaAirH2lEmitFresh(
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(bw)}, []any{alSym("imm-i"), 3}},
		alTail(bw),
	)
	b8 := xaAirH2lEmitFresh(
		"i8",
		"l.trunc",
		[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), alHead(raw)}},
		alTail(raw),
	)
	s5 := xaAirH2lEmitFacts(
		nil,
		"l.storex",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			sbOp,
			[]any{alSym("var"), alHead(nr)},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 19},
			[]any{alSym("var"), alHead(b8)},
		},
		nil,
		nil,
		alTail(b8),
	)
	n1 := xaAirH2lEmitFresh(
		"i64",
		"l.add",
		[]any{[]any{alSym("var"), alHead(nr)}, []any{alSym("imm-i"), 1}},
		s5,
	)
	s6 := xaAirH2lEmitFacts(
		nil,
		"l.store",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			sbOp,
			[]any{alSym("imm-i"), 3},
			[]any{alSym("var"), alHead(n1)},
		},
		nil,
		nil,
		alTail(n1),
	)
	s7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{xaAirVOpArg1(sbOp)}, src), s6)
	s8 := xaAirH2lOpenBlk(fail, nil, []any{"cold"}, s7)
	ret := xaAirH2lEmitFresh("val", "call.rt", args, s8)
	s9 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(ret)}, src), alTail(ret))
	return xaAirH2lOpenBlk(alHead(join), []any{[]any{dst, "val", nil}}, nil, s9)
}

// Lower a length read whose exact value a dominating fact proved (a `len == N` guard edge, or an
// `h.vec.new` of `N` elements) as that fixnum constant: no header load at all. Alien vectors never change
// length, so the fact holds for every later read of the same value.
func xaAirH2lEmitConstLen(nlen any, dst any, st any) any {
	return xaAirH2lEmitDst(dst, "val", "h.const", []any{[]any{alSym("imm-i"), nlen}}, nil, st)
}

// Lower the length of a typed vector or map (`rt_b_len` on a known one, `rt_b_i64_vec_len`, `rt_b_f64_vec_len`) inline
// as the element count at +3, the runtime's own formula. Unless `known`, the tag-5/subtag-`sub` check comes first and a
// mismatch calls `rtn` (cold) for its result or error.
func xaAirH2lEmitTvecLen(xOp any, sub any, known any, rtn any, dst any, st any) any {
	if alTruthy(known) {
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 3}},
			st,
		)
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
			alTail(lr),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
	} else {
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		st1 := xaAirH2lEmitSubtagGuard(xOp, sub, sblk, src, alTail(brj))
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 3}},
			st1,
		)
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
			alTail(lr),
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
		st2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st3 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st2)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, xOp}, st3)
		st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st4)
	}
}

// True when argument `j` of an instruction is known to have `kind`: its `kJ` attribute value `ak`, or the kind map
// entry of the operand before or after substitution.
func xaAirH2lArgKindP(j any, ak any, origArgs any, args any, kmap any, kind any) any {
	return alOr(
		alEqual(ak, kind),
		func() any {
			return alOr(
				alAnd(
					(j < xaListLen(origArgs)),
					func() any {
						return xaAirH2lOpIsKindP(nth(j, origArgs), kmap, kind)
					},
				),
				func() any {
					return alAnd((j < xaListLen(args)), func() any { return xaAirH2lOpIsKindP(nth(j, args), kmap, kind) })
				},
			)
		},
	)
}

// Header subtag of a typed vector or map kind whose length `rt_b_len` reads at +3, else nil.
func xaAirH2lTlenSubtag(k any) any {
	if alEqual(k, "i64-vec") {
		return 136
	} else if alEqual(k, "f64-vec") {
		return 56
	} else if alEqual(k, "f32-vec") {
		return 88
	} else if alEqual(k, "i32-vec") {
		return 184
	} else if alEqual(k, "u8-vec") {
		return 248
	} else if alEqual(k, "map") {
		return 168
	} else {
		return nil
	}
}

// Proven typed vector or map kind (`xa-air-h2l-tlen-subtag`) of argument `j`, else nil.
func xaAirH2lArgTlenKind(j any, ak any, origArgs any, args any, kmap any) any {
	oa := func() any { if (j < xaListLen(origArgs)) { return nth(j, origArgs) }; return nil }()
	a := func() any { if (j < xaListLen(args)) { return nth(j, args) }; return nil }()
	ko := func() any { if ((!(oa == nil)) && alEq(xaAirVOpTag(oa), alSym("var"))) { return xaSbGetVal(xaAirVOpArg1(oa), kmap) }; return nil }()
	ka := func() any { if ((!(a == nil)) && alEq(xaAirVOpTag(a), alSym("var"))) { return xaSbGetVal(xaAirVOpArg1(a), kmap) }; return nil }()
	if (!(xaAirH2lTlenSubtag(ak) == nil)) {
		return ak
	} else if (!(xaAirH2lTlenSubtag(ko) == nil)) {
		return ko
	} else if (!(xaAirH2lTlenSubtag(ka) == nil)) {
		return ka
	} else {
		return nil
	}
}

// Lower `(nth k lst)` for a constant 0 <= k <= 3 inline: k pair-guarded cdr steps then a pair-guarded car, any
// non-pair yielding nil, exactly rt_b_nth's walk for a non-negative fixnum index; no allocation or call.
func xaAirH2lEmitNth(k any, lstOp any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	brn := xaAirH2lFreshBlk(st)
	nblk := alHead(brn)
	brj := xaAirH2lFreshBlk(alTail(brn))
	jblk := alHead(brj)
	r := xaAirH2lNthSteps(k, lstOp, nblk, src, alTail(brj))
	lr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, alHead(r), []any{alSym("imm-i"), 7}},
		alTail(r),
	)
	st1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(lr)}, src), alTail(lr))
	st2 := xaAirH2lOpenBlk(nblk, nil, nil, st1)
	rnr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, st2)
	__th_1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(rnr)}, src), alTail(rnr))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, __th_1)
}

// Emit the pair guard on `cur-op` (a non-pair jumps to `nblk`) and, while `k` > 0, a cdr step; returns the operand
// known to be a pair, with the state positioned after its guard.
func xaAirH2lNthSteps(k any, curOp any, nblk any, src any, st any) any {
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{curOp}, st)
	tgr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	ipr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 1}},
		alTail(tgr),
	)
	brp := xaAirH2lFreshBlk(alTail(ipr))
	st1 := func() any {
		__th_1 := alTail(brp)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ipr), alHead(brp), nil, nblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brp), nil, nil, __th_2)
	}()
	if (k == 0) {
		return alCons(curOp, st1)
	} else {
		dr := xaAirH2lEmitFresh(
			"val",
			"l.load",
			[]any{[]any{alSym("imm-type"), "val"}, curOp, []any{alSym("imm-i"), 15}},
			st1,
		)
		return xaAirH2lNthSteps(alWrap((k - 1)), []any{alSym("var"), alHead(dr)}, nblk, src, alTail(dr))
	}
}

// Inline vec.new / vec.len / vec.ref / str.len / str.byte
// Emit sequential `l.store` instructions writing vector element operands at byte offsets `16 + 8*i`.
func xaAirH2lStoreVecElems(p any, elems any, idx any, st any) any {
	if (elems == nil) {
		return st
	} else {
		st1 := xaAirH2lEmit(
			nil,
			"l.store",
			[]any{
				[]any{alSym("imm-type"), "val"},
				[]any{alSym("var"), p},
				[]any{alSym("imm-i"), alWrap((16 + alWrap((idx * 8))))},
				alHead(elems),
			},
			nil,
			st,
		)
		return xaAirH2lStoreVecElems(p, alTail(elems), alWrap((idx + 1)), st1)
	}
}

// Lower small `h.vec.new` (<= 12 elems) inline via `l.alloc` (subtag 104), length store at offset 8,
// element stores, and tag 5.
func xaAirH2lEmitVecNew(args any, dst any, facts any, attrs any, st any) any {
	n := xaListLen(args)
	totb := alWrap((16 + alWrap((n * 8))))
	hdr := alWrap((alWrap((totb * 256)) + 104))
	pr := xaAirH2lEmitFresh(
		"ptr",
		"l.alloc",
		[]any{[]any{alSym("imm-i"), totb}, []any{alSym("imm-i"), hdr}},
		st,
	)
	p := alHead(pr)
	__th_1 := xaAirH2lEmit(
		nil,
		"l.store",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), p},
			[]any{alSym("imm-i"), 8},
			[]any{alSym("imm-i"), n},
		},
		nil,
		alTail(pr),
	)
	__th_2 := xaAirH2lStoreVecElems(p, args, 0, __th_1)
	return xaAirH2lEmitFacts(
		[]any{[]any{dst, "val"}},
		"l.tag",
		[]any{[]any{alSym("var"), p}, []any{alSym("imm-i"), 5}},
		facts,
		attrs,
		__th_2,
	)
}

// Lower `rt_b_numberp` inline as `(tag == 0 || tag == 6)` (fixnum or bigint, excluding f64) into a
// boolean `val` via `l.select` so AIR-L jump-threading eliminates the select in branch positions.
func xaAirH2lEmitNumberp(xOp any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
	tr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	tg := alHead(tr)
	f0r := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), tg}, []any{alSym("imm-i"), 0}},
		alTail(tr),
	)
	is0 := alHead(f0r)
	br6 := xaAirH2lFreshBlk(alTail(f0r))
	b6 := alHead(br6)
	brj := xaAirH2lFreshBlk(alTail(br6))
	jblk := alHead(brj)
	st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(is0, jblk, []any{is0}, b6, nil, src), alTail(brj))
	st2 := xaAirH2lOpenBlk(b6, nil, nil, st1)
	f6r := xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("var"), tg}, []any{alSym("imm-i"), 6}}, st2)
	st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(f6r)}, src), alTail(f6r))
	vr := xaAirH2lFreshVal(st3)
	rv := alHead(vr)
	st4 := xaAirH2lOpenBlk(jblk, []any{[]any{rv, "b1", nil}}, nil, alTail(vr))
	tvr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-t")}}, st4)
	nvr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, alTail(tvr))
	return xaAirH2lEmitDst(
		dst,
		"val",
		"l.select",
		[]any{
			[]any{alSym("var"), rv},
			[]any{alSym("var"), alHead(tvr)},
			[]any{alSym("var"), alHead(nvr)},
		},
		nil,
		alTail(nvr),
	)
}

// Lower `h.vec.len` inline for known `h.vec.new` (direct load), known `vec` (subtag 104 vs raw-struct
// 120/152 with zero runtime fallback), or general values falling back to `rt_b_vec_len`. A raw struct's length is its
// header size minus 8 (a multiple of 8, so already the tagged fixnum), but only the backend's `and -8` of an untagged
// `l.fix.word` shows that to the MIR verifier (no `tag0`): kept in a callee-saved GC root across a call, a
// `tag0`-trusted size fails R1 there (a newtype over a vector reaches these paths).
func xaAirH2lEmitVecLen(vOp any, dst any, knownVecNew any, knownVec any, st any) any {
	if alTruthy(knownVecNew) {
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
			st,
		)
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
			alTail(lr),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
	} else if alTruthy(knownVec) {
		src := xaAirH2lStSrc(st)
		hr := xaAirH2lVsHdr(vOp, st)
		isr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(hr)}, []any{alSym("imm-i"), 104}},
			alTail(hr),
		)
		brf := xaAirH2lFreshBlk(alTail(isr))
		fblk := alHead(brf)
		brrb := xaAirH2lFreshBlk(alTail(brf))
		rblk := alHead(brrb)
		brj := xaAirH2lFreshBlk(alTail(brrb))
		jblk := alHead(brj)
		st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), fblk, nil, rblk, nil, src), alTail(brj))
		st2 := xaAirH2lOpenBlk(fblk, nil, nil, st1)
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
			st2,
		)
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
			alTail(lr),
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st4 := xaAirH2lOpenBlk(rblk, nil, []any{"cold"}, st3)
		hdrr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), -5}},
			st4,
		)
		szr := xaAirH2lEmitFresh(
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 8}},
			alTail(hdrr),
		)
		sub8 := xaAirH2lEmitFresh(
			"i64",
			"l.sub",
			[]any{[]any{alSym("var"), alHead(szr)}, []any{alSym("imm-i"), 8}},
			alTail(szr),
		)
		fwr0 := xaAirH2lEmitFresh("val", "l.fix.word", []any{[]any{alSym("var"), alHead(sub8)}}, alTail(sub8))
		st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr0)}, src), alTail(fwr0))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st5)
	} else {
		src := xaAirH2lStSrc(st)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{vOp}, st)
		tgr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		i5r := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 5}},
			alTail(tgr),
		)
		brh := xaAirH2lFreshBlk(alTail(i5r))
		hblk := alHead(brh)
		brr := xaAirH2lFreshBlk(alTail(brh))
		rcblk := alHead(brr)
		brr2 := xaAirH2lFreshBlk(alTail(brr))
		rc2blk := alHead(brr2)
		brrb := xaAirH2lFreshBlk(alTail(brr2))
		rblk := alHead(brrb)
		brf := xaAirH2lFreshBlk(alTail(brrb))
		fblk := alHead(brf)
		brs := xaAirH2lFreshBlk(alTail(brf))
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i5r), hblk, nil, sblk, nil, src), alTail(brj))
		st2 := xaAirH2lOpenBlk(hblk, nil, nil, st1)
		hdrr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), -5}},
			st2,
		)
		subr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 248}},
			alTail(hdrr),
		)
		isr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 104}},
			alTail(subr),
		)
		st2a := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), fblk, nil, rcblk, nil, src), alTail(isr))
		st2b := xaAirH2lOpenBlk(rcblk, nil, nil, st2a)
		i120r := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 120}},
			st2b,
		)
		st2b2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i120r), rblk, nil, rc2blk, nil, src), alTail(i120r))
		st2b3 := xaAirH2lOpenBlk(rc2blk, nil, nil, st2b2)
		i152r := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 152}},
			st2b3,
		)
		st2c := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i152r), rblk, nil, sblk, nil, src), alTail(i152r))
		st2d := xaAirH2lOpenBlk(rblk, nil, nil, st2c)
		szr := xaAirH2lEmitFresh(
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 8}},
			st2d,
		)
		sub8 := xaAirH2lEmitFresh(
			"i64",
			"l.sub",
			[]any{[]any{alSym("var"), alHead(szr)}, []any{alSym("imm-i"), 8}},
			alTail(szr),
		)
		fwr0 := xaAirH2lEmitFresh("val", "l.fix.word", []any{[]any{alSym("var"), alHead(sub8)}}, alTail(sub8))
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr0)}, src), alTail(fwr0))
		st4 := xaAirH2lOpenBlk(fblk, nil, nil, st3)
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
			st4,
		)
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
			alTail(lr),
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
		st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st6 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st5)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), "rt_b_vec_len"}, vOp}, st6)
		st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st7)
	}
}

// Re-box an unboxed `i64` index operand as a tagged fixnum `val` for slow-path runtime calls, clamping
// overflowing indices out of bounds.
func xaAirH2lBoxI64Idx(idxOp any, st any) any {
	if alEq(xaAirVOpTag(idxOp), alSym("imm-i")) {
		n := xaAirVOpArg1(idxOp)
		sn := func() any { if (numberp(n) && (!f64p(n)) && alTruthy(xaAirLFixnumFits(n))) { return n }; return 1152921504606846975 }()
		cr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-i"), sn}}, st)
		return alCons([]any{alSym("var"), alHead(cr)}, alTail(cr))
	} else {
		shvr := xaAirH2lFreshVal(st)
		ovvr := xaAirH2lFreshVal(alTail(shvr))
		st1 := xaAirH2lEmit(
			[]any{[]any{alHead(shvr), "i64"}, []any{alHead(ovvr), "b1"}},
			"l.mul.ovf",
			[]any{idxOp, []any{alSym("imm-i"), 8}},
			nil,
			alTail(ovvr),
		)
		selr := xaAirH2lEmitFresh(
			"i64",
			"l.select",
			[]any{
				[]any{alSym("var"), alHead(ovvr)},
				[]any{alSym("imm-i"), 9223372036854775800},
				[]any{alSym("var"), alHead(shvr)},
			},
			st1,
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(selr)}},
			[]any{[]any{"tag0", true}},
			alTail(selr),
		)
		return alCons([]any{alSym("var"), alHead(fwr)}, alTail(fwr))
	}
}

// True when `idx-op` is a proven non-negative fixnum (constant `>= 0` or `(range lo hi)` fact with `lo >= 0`),
// so any OOB `vec-ref` on plain subtag-104 `vec` is always a fatal `bounds` trap with zero `rt_b_vec_ref` call.
// local
func xaAirH2lFactsNonnegP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		pairp(alTail(alHead(fs))) &&
		numberp(nth(1, alHead(fs))) &&
		(!(f64p(nth(1, alHead(fs))))) &&
		(nth(1, alHead(fs)) >= 0)) {
		return true
	} else {
		return xaAirH2lFactsNonnegP(alTail(fs))
	}
}

// If `v-op` is defined by `(h.const (data NAME))` referencing a static subtag-104 `vec` literal in `data-map`,
// returns `(cons vlen all-fix-p)`, else nil.
// local
func xaAirH2lConstVecInfo(vOp any, valtbl any, blocks any, st any) any {
	if (!(alEq(xaAirVOpTag(vOp), alSym("var")))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(vOp), valtbl)
		if ((ve == nil) || (!(alEqual(alStr(nth(5, ve)), "h.const")))) {
			return nil
		} else {
			ins := xaAirVInstAt(xaAirBlkInsts(alVecRef(blocks, nth(3, ve))), nth(4, ve))
			args := xaAirInstArgs(ins)
			if (!(pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")))) {
				return nil
			} else {
				dn := alStr(xaAirVOpArg1(alHead(args)))
				dm := xaAirH2lStDkmap(st)
				vl := xaSbGetVal(alCat("$vl:", dn), dm)
				if (vl == nil) {
					return nil
				} else {
					return alCons(vl, (!(xaSbGetVal(alCat("$vf:", dn), dm) == nil)))
				}
			}
		}
	}
}

// True when `idx-op` is produced by `h.str.byte` (always a fixnum byte in `0..255`).
// local
func xaAirH2lStrByteIdxP(idxOp any, valtbl any) any {
	return alAnd(
		alEq(xaAirVOpTag(idxOp), alSym("var")),
		func() any {
			return func() any {
				ve := xaAirVValEntry(xaAirVOpArg1(idxOp), valtbl)
				return ((!(ve == nil)) && alEqual(alStr(nth(5, ve)), "h.str.byte"))
			}()
		},
	)
}

// True when `idx-op` carries a proven non-negative range fact, is produced by `h.str.byte`, or is a non-negative const.
// local
func xaAirH2lIdxNonnegP(idxOp any, constK any, valtbl any) any {
	return alOr(
		(!(constK == nil)),
		func() any {
			return alOr(
				xaAirH2lStrByteIdxP(idxOp, valtbl),
				func() any {
					return alAnd(
						alEq(xaAirVOpTag(idxOp), alSym("var")),
						func() any {
							return xaAirH2lFactsNonnegP(xaAirVValFacts(xaAirVOpArg1(idxOp), valtbl))
						},
					)
				},
			)
		},
	)
}

// Lower `h.vec.ref` into inline tag/subtag/bounds checks and `l.load`/`l.loadx` (emitting a single `l.load`/`l.loadx`
// with zero extra blocks when known plain subtag-104 vec + proven in-bounds index, skipping tag-5 checks when
// `known-vec`, trapping `bounds` directly for proven non-negative OOB, and omitting cold `rt_b_vec_ref` when unreachable).
func xaAirH2lEmitVecRef(vOp any, idxOp any, isI64Idx any, knownFixIdx any, nonnegIdx any, knownVecNew any, knownVec any, constK any, cviInb any, cviFix any, dst any, st any) any {
	inb := alOr(
		cviInb,
		func() any {
			return alAnd(
				((!(constK == nil)) || (!alTruthy(isI64Idx))),
				func() any {
					return xaAirH2lVsInbP(dst, st)
				},
			)
		},
	)
	efacts := func() any { if alTruthy(cviFix) { return []any{"fix"} }; return nil }()
	if (alTruthy(knownVecNew) && alTruthy(inb) && (!(constK == nil))) {
		return xaAirH2lEmitFacts(
			[]any{[]any{dst, "val"}},
			"l.load",
			[]any{[]any{alSym("imm-type"), "val"}, vOp, []any{alSym("imm-i"), (11 + (8 * constK))}},
			efacts,
			nil,
			st,
		)
	} else if (alTruthy(knownVecNew) && alTruthy(inb) && (alTruthy(isI64Idx) || alTruthy(knownFixIdx))) {
		uir := func() any {
			if alTruthy(isI64Idx) {
				return alCons(idxOp, st)
			} else {
				wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, st)
				return alCons([]any{alSym("var"), alHead(wir)}, alTail(wir))
			}
		}()
		return xaAirH2lEmitFacts(
			[]any{[]any{dst, "val"}},
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "val"},
				vOp,
				alHead(uir),
				[]any{alSym("imm-i"), func() any { if alTruthy(isI64Idx) { return 8 }; return 1 }()},
				[]any{alSym("imm-i"), 11},
			},
			efacts,
			nil,
			alTail(uir),
		)
	} else {
		src := xaAirH2lStSrc(st)
		hasConstK := (!(constK == nil))
		idxKnown := alOr(isI64Idx, func() any { return alOr(knownFixIdx, func() any { return hasConstK }) })
		nnTrap := alAnd(nonnegIdx, func() any { return idxKnown })
		noSblk := alOr(
			alAnd(knownVecNew, func() any { return nnTrap }),
			func() any {
				return alAnd(knownVec, func() any { return alAnd(hasConstK, func() any { return (constK == 0) }) })
			},
		)
		brf := xaAirH2lFreshBlk(st)
		fblk := alHead(brf)
		brs := func() any { if alTruthy(noSblk) { return alCons(nil, alTail(brf)) }; return xaAirH2lFreshBlk(alTail(brf)) }()
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		st1 := alTail(brj)
		st4 := func() any {
			if alTruthy(knownVecNew) {
				if alTruthy(idxKnown) {
					return st1
				} else {
					brl := xaAirH2lFreshBlk(st1)
					lblk := alHead(brl)
					wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, alTail(brl))
					itr := xaAirH2lEmitFresh(
						"i64",
						"l.and",
						[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 7}},
						alTail(wir),
					)
					ifr := xaAirH2lEmitFresh(
						"b1",
						"l.eq",
						[]any{[]any{alSym("var"), alHead(itr)}, []any{alSym("imm-i"), 0}},
						alTail(itr),
					)
					s0 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), lblk, nil, sblk, nil, src), alTail(ifr))
					return xaAirH2lOpenBlk(lblk, nil, nil, s0)
				}
			} else if alTruthy(knownVec) {
				brl := xaAirH2lFreshBlk(st1)
				lblk := alHead(brl)
				hr := xaAirH2lVsHdr(vOp, alTail(brl))
				isr := xaAirH2lEmitFresh(
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), alHead(hr)}, []any{alSym("imm-i"), 104}},
					alTail(hr),
				)
				s2 := func() any {
					if (alTruthy(hasConstK) && (constK == 0)) {
						br0 := xaAirH2lFreshBlk(alTail(isr))
						r0blk := alHead(br0)
						s2a := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), lblk, nil, r0blk, nil, src), alTail(br0))
						s2d := xaAirH2lOpenBlk(r0blk, nil, []any{"cold"}, s2a)
						er0 := xaAirH2lEmitFresh(
							"val",
							"l.load",
							[]any{[]any{alSym("imm-type"), "val"}, vOp, []any{alSym("imm-i"), 3}},
							s2d,
						)
						return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(er0)}, src), alTail(er0))
					} else if alTruthy(idxKnown) {
						return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), lblk, nil, sblk, nil, src), alTail(isr))
					} else {
						brix := xaAirH2lFreshBlk(alTail(isr))
						ixblk := alHead(brix)
						s2a := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), ixblk, nil, sblk, nil, src), alTail(brix))
						s2b := xaAirH2lOpenBlk(ixblk, nil, nil, s2a)
						wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, s2b)
						itr := xaAirH2lEmitFresh(
							"i64",
							"l.and",
							[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 7}},
							alTail(wir),
						)
						ifr := xaAirH2lEmitFresh(
							"b1",
							"l.eq",
							[]any{[]any{alSym("var"), alHead(itr)}, []any{alSym("imm-i"), 0}},
							alTail(itr),
						)
						return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), lblk, nil, sblk, nil, src), alTail(ifr))
					}
				}()
				return xaAirH2lOpenBlk(lblk, nil, nil, s2)
			} else {
				wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{vOp}, st1)
				tgr := xaAirH2lEmitFresh(
					"i64",
					"l.and",
					[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
					alTail(wr),
				)
				i5r := xaAirH2lEmitFresh(
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 5}},
					alTail(tgr),
				)
				brh := xaAirH2lFreshBlk(alTail(i5r))
				hblk := alHead(brh)
				brl := xaAirH2lFreshBlk(alTail(brh))
				lblk := alHead(brl)
				s0 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i5r), hblk, nil, sblk, nil, src), alTail(brl))
				s1 := xaAirH2lOpenBlk(hblk, nil, nil, s0)
				hdrr := xaAirH2lEmitFresh(
					"i64",
					"l.load",
					[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), -5}},
					s1,
				)
				subr := xaAirH2lEmitFresh(
					"i64",
					"l.and",
					[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 248}},
					alTail(hdrr),
				)
				isr := xaAirH2lEmitFresh(
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 104}},
					alTail(subr),
				)
				s2 := func() any {
					if (alTruthy(hasConstK) && (constK == 0)) {
						brr := xaAirH2lFreshBlk(alTail(isr))
						rchkBlk := alHead(brr)
						brr2 := xaAirH2lFreshBlk(alTail(brr))
						rchk2Blk := alHead(brr2)
						br0 := xaAirH2lFreshBlk(alTail(brr2))
						r0blk := alHead(br0)
						s2a := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), lblk, nil, rchkBlk, nil, src), alTail(br0))
						s2b := xaAirH2lOpenBlk(rchkBlk, nil, nil, s2a)
						i120r := xaAirH2lEmitFresh(
							"b1",
							"l.eq",
							[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 120}},
							s2b,
						)
						s2b2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i120r), r0blk, nil, rchk2Blk, nil, src), alTail(i120r))
						s2b3 := xaAirH2lOpenBlk(rchk2Blk, nil, nil, s2b2)
						i152r := xaAirH2lEmitFresh(
							"b1",
							"l.eq",
							[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 152}},
							s2b3,
						)
						s2c := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i152r), r0blk, nil, sblk, nil, src), alTail(i152r))
						s2d := xaAirH2lOpenBlk(r0blk, nil, nil, s2c)
						er0 := xaAirH2lEmitFresh(
							"val",
							"l.load",
							[]any{[]any{alSym("imm-type"), "val"}, vOp, []any{alSym("imm-i"), 3}},
							s2d,
						)
						return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(er0)}, src), alTail(er0))
					} else if alTruthy(idxKnown) {
						return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), lblk, nil, sblk, nil, src), alTail(isr))
					} else {
						brix := xaAirH2lFreshBlk(alTail(isr))
						ixblk := alHead(brix)
						s2a := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), ixblk, nil, sblk, nil, src), alTail(brix))
						s2b := xaAirH2lOpenBlk(ixblk, nil, nil, s2a)
						wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, s2b)
						itr := xaAirH2lEmitFresh(
							"i64",
							"l.and",
							[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 7}},
							alTail(wir),
						)
						ifr := xaAirH2lEmitFresh(
							"b1",
							"l.eq",
							[]any{[]any{alSym("var"), alHead(itr)}, []any{alSym("imm-i"), 0}},
							alTail(itr),
						)
						return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), lblk, nil, sblk, nil, src), alTail(ifr))
					}
				}()
				return xaAirH2lOpenBlk(lblk, nil, nil, s2)
			}
		}()
		uir := func() any {
			if alTruthy(hasConstK) {
				return alCons([]any{alSym("imm-i"), constK}, st4)
			} else if alTruthy(isI64Idx) {
				return alCons(idxOp, st4)
			} else {
				wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, st4)
				return alCons([]any{alSym("var"), alHead(wir)}, alTail(wir))
			}
		}()
		uiOp := alHead(uir)
		bitsP := (!(alTruthy(hasConstK) || alTruthy(isI64Idx)))
		st6 := func() any {
			if alTruthy(inb) {
				return alTail(uir)
			} else {
				lr0 := xaAirH2lEmitFresh(
					"i64",
					"l.load",
					[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
					alTail(uir),
				)
				lr := func() any {
					if alTruthy(bitsP) {
						return xaAirH2lEmitFresh(
							"i64",
							"l.shl",
							[]any{[]any{alSym("var"), alHead(lr0)}, []any{alSym("imm-i"), 3}},
							alTail(lr0),
						)
					} else {
						return lr0
					}
				}()
				bndr := xaAirH2lEmitFresh("b1", "l.ult", []any{uiOp, []any{alSym("var"), alHead(lr)}}, alTail(lr))
				st5 := func() any {
					if alTruthy(nnTrap) {
						brt := xaAirH2lEnsureTypeTrapBlk("bounds", src, alTail(bndr))
						tblk := alHead(brt)
						__th_1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(bndr), fblk, nil, tblk, nil, src), alTail(brt))
						return xaAirH2lFinishLocalTrapBlk("bounds", tblk, src, __th_1)
					} else {
						return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(bndr), fblk, nil, sblk, nil, src), alTail(bndr))
					}
				}()
				return xaAirH2lOpenBlk(fblk, nil, nil, st5)
			}
		}()
		er := func() any {
			if alTruthy(hasConstK) {
				return xaAirH2lEmitFresh(
					"val",
					"l.load",
					[]any{[]any{alSym("imm-type"), "val"}, vOp, []any{alSym("imm-i"), (11 + (8 * constK))}},
					st6,
				)
			} else {
				return xaAirH2lEmitFresh(
					"val",
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), "val"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), func() any { if alTruthy(bitsP) { return 1 }; return 8 }()},
						[]any{alSym("imm-i"), 11},
					},
					st6,
				)
			}
		}()
		st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(er)}, src), alTail(er))
		st9 := func() any {
			if alTruthy(noSblk) {
				return st7
			} else {
				st8 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st7)
				boxr := func() any { if alTruthy(isI64Idx) { return xaAirH2lBoxI64Idx(idxOp, st8) }; return alCons(idxOp, st8) }()
				svr := xaAirH2lEmitFresh(
					"val",
					"call.rt",
					[]any{[]any{alSym("imm-sym"), "rt_b_vec_ref"}, vOp, alHead(boxr)},
					alTail(boxr),
				)
				return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
			}
		}()
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", efacts}}, nil, st9)
	}
}

// Lower `h.str.len` into a direct offset-6 length load shifted to fixnum when known-string, or tag-2
// check with cold `rt_b_string_length` fallback.
func xaAirH2lEmitStrLen(sOp any, dst any, knownStr any, st any) any {
	if alTruthy(knownStr) {
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, sOp, []any{alSym("imm-i"), 6}},
			st,
		)
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
			alTail(lr),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
	} else {
		src := xaAirH2lStSrc(st)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{sOp}, st)
		tgr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		i2r := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 2}},
			alTail(tgr),
		)
		brf := xaAirH2lFreshBlk(alTail(i2r))
		fblk := alHead(brf)
		brs := xaAirH2lFreshBlk(alTail(brf))
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i2r), fblk, nil, sblk, nil, src), alTail(brj))
		st2 := xaAirH2lOpenBlk(fblk, nil, nil, st1)
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, sOp, []any{alSym("imm-i"), 6}},
			st2,
		)
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), 3}},
			alTail(lr),
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st4 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st3)
		svr := xaAirH2lEmitFresh(
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_b_string_length"}, sOp},
			st4,
		)
		st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st5)
	}
}

// Inline a checked byte read, preserving char-code-at as the cold fallback.
func xaAirH2lEmitStrByte(sOp any, idxOp any, isI64Idx any, knownStr any, knownFixIdx any, constK any, dst any, st any) any {
	return xaAirH2lEmitStrWord(
		sOp,
		idxOp,
		isI64Idx,
		knownStr,
		knownFixIdx,
		constK,
		"i8",
		"rt_b_char_code_at",
		dst,
		st,
	)
}

// Tagged bits of an `h.const` fixnum or nil operand, or nil: `equal` against such a value is word identity, since
// rt_equal_bool treats equal words as equal for these kinds and differing words (any tag) as unequal.
func xaAirH2lEqvImmBits(opnd any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		c := xaAirH2lConstFixnum(opnd, valtbl, blocks)
		if pairp(c) {
			return (alTail(c) * 8)
		} else {
			ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
			if ((ve == nil) ||
				(!(alEqual(alStr(nth(5, ve)), "h.const"))) ||
				(!(numberp(nth(3, ve)))) ||
				(!(numberp(nth(4, ve)))) ||
				(nth(3, ve) < 0) ||
				(nth(4, ve) < 0)) {
				return nil
			} else {
				iargs := xaAirInstArgs(xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3, ve))), nth(4, ve)))
				if (pairp(iargs) && alEq(xaAirVOpTag(alHead(iargs)), alSym("imm-nil"))) {
					return 7
				} else {
					return nil
				}
			}
		}
	}
}

// The payload of a short ASCII string constant operand (a var defined by `h.const` of string data kept in the
// data-kind map, see xa-air-h2l-build-data-kinds), or nil.
func xaAirH2lShortStrConst(opnd any, valtbl any, blocks any, dkmap any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
		if ((ve == nil) ||
			(!(alEqual(alStr(nth(5, ve)), "h.const"))) ||
			(!(numberp(nth(3, ve)))) ||
			(!(numberp(nth(4, ve)))) ||
			(nth(3, ve) < 0) ||
			(nth(4, ve) < 0)) {
			return nil
		} else {
			inst := xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3, ve))), nth(4, ve))
			iargs := xaAirInstArgs(inst)
			s := func() any { if (pairp(iargs) && alEq(xaAirVOpTag(alHead(iargs)), alSym("imm-data"))) { return xaSbGetVal(alCat("$s:", alStr(xaAirVOpArg1(alHead(iargs)))), dkmap) }; return nil }()
			if (stringp(s) && alTruthy(xaAirH2lAsciiP(s, 0, alLen(s)))) {
				return s
			} else {
				return nil
			}
		}
	}
}

// True when every byte of `s` from index `i` is 7-bit ASCII.
func xaAirH2lAsciiP(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if (alAt(s, i) >= 128) {
		return nil
	} else {
		return xaAirH2lAsciiP(s, alWrap((i + 1)), n)
	}
}

// Little-endian word of the bytes of `s` from `off` (at most 8, fewer at the end; `mul` = 256^k); ASCII keeps it
// below 2^63.
func xaAirH2lStrWord(s any, off any, k any, n any, mul any, acc any) any {
	if ((k >= 8) || (alWrap((off + k)) >= n)) {
		return acc
	} else {
		return xaAirH2lStrWord(
			s,
			off,
			alWrap((k + 1)),
			n,
			(mul * 256),
			(acc + (alAt(s, alWrap((off + k))) * mul)),
		)
	}
}

// Lower `(equal x "lit")` (short ASCII literal) inline as rt_equal_bool's string case: tag 2, equal length, equal data
// words (last one masked); each failing check passes its false condition to the join. No allocation or call.
func xaAirH2lEmitEqualStr(xOp any, s any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	brj := xaAirH2lFreshBlk(st)
	jblk := alHead(brj)
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, alTail(brj))
	tr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	cr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 2}},
		alTail(tr),
	)
	brl := xaAirH2lFreshBlk(alTail(cr))
	st1 := func() any {
		__th_1 := alTail(brl)
		__th_2 := xaAirH2lCloseBlk(
			xaAirH2lBrTerm(alHead(cr), alHead(brl), nil, jblk, []any{alHead(cr)}, src),
			__th_1,
		)
		return xaAirH2lOpenBlk(alHead(brl), nil, nil, __th_2)
	}()
	lr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 6}},
		st1,
	)
	n := alLen(s)
	er := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(lr)}, []any{alSym("imm-i"), n}},
		alTail(lr),
	)
	st2 := xaAirH2lEqualStrWords(xOp, s, 0, n, alHead(er), jblk, src, alTail(er))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "b1", nil}}, nil, st2)
}

// Emit the word compares of xa-air-h2l-emit-equal-str from byte `off`; `cv` is the previous check's condition.
func xaAirH2lEqualStrWords(xOp any, s any, off any, n any, cv any, jblk any, src any, st any) any {
	if (off >= n) {
		return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{cv}, src), st)
	} else {
		brw := xaAirH2lFreshBlk(st)
		st1 := func() any {
			__th_1 := alTail(brw)
			__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(cv, alHead(brw), nil, jblk, []any{cv}, src), __th_1)
			return xaAirH2lOpenBlk(alHead(brw), nil, nil, __th_2)
		}()
		rem := alWrap((n - off))
		wr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), alWrap((14 + off))}},
			st1,
		)
		mr := func() any {
			if (rem >= 8) {
				return wr
			} else {
				return xaAirH2lEmitFresh(
					"i64",
					"l.and",
					[]any{
						[]any{alSym("var"), alHead(wr)},
						[]any{alSym("imm-i"), alWrap((alWrap(alShl(1, alWrap((8 * rem)))) - 1))},
					},
					alTail(wr),
				)
			}
		}()
		er := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{
				[]any{alSym("var"), alHead(mr)},
				[]any{alSym("imm-i"), xaAirH2lStrWord(s, off, 0, n, 1, 0)},
			},
			alTail(mr),
		)
		return xaAirH2lEqualStrWords(xOp, s, alWrap((off + 8)), n, alHead(er), jblk, src, alTail(er))
	}
}

// Lower `bytes-skip-ws` inline for token boundaries (byte at idx > 32 -> idx; one space then > 32 -> idx + 1).
// In sandbox mode 2 use the cold runtime call even at a token boundary; it accounts for fuel as well as scanning.
func xaAirH2lEmitSkipWs(sOp any, iOp any, knownStr any, knownFix any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	iNm := xaAirVOpArg1(iOp)
	brs := xaAirH2lFreshBlk(st)
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	brf := xaAirH2lFreshBlk(alTail(brj))
	fblk := alHead(brf)
	sbr := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		alTail(brf),
	)
	scr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(sbr)}, []any{alSym("imm-i"), 2}},
		alTail(sbr),
	)
	stf := func() any {
		__th_1 := alTail(scr)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(scr), sblk, nil, fblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(fblk, nil, nil, __th_2)
	}()
	st1 := func() any {
		if alTruthy(knownStr) {
			return stf
		} else {
			brn := xaAirH2lFreshBlk(stf)
			wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{sOp}, alTail(brn))
			tr := xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
				alTail(wr),
			)
			cr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 2}},
				alTail(tr),
			)
			__th_1 := alTail(cr)
			__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(cr), alHead(brn), nil, sblk, nil, src), __th_1)
			return xaAirH2lOpenBlk(alHead(brn), nil, nil, __th_2)
		}
	}()
	wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{iOp}, st1)
	wiOp := []any{alSym("var"), alHead(wir)}
	st2 := func() any {
		if alTruthy(knownFix) {
			return alTail(wir)
		} else {
			brn := xaAirH2lFreshBlk(alTail(wir))
			tr := xaAirH2lEmitFresh("i64", "l.and", []any{wiOp, []any{alSym("imm-i"), 7}}, alTail(brn))
			cr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 0}},
				alTail(tr),
			)
			__th_1 := alTail(cr)
			__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(cr), alHead(brn), nil, sblk, nil, src), __th_1)
			return xaAirH2lOpenBlk(alHead(brn), nil, nil, __th_2)
		}
	}()
	posr := xaAirH2lEmitFresh("i64", "l.sar", []any{wiOp, []any{alSym("imm-i"), 3}}, st2)
	posOp := []any{alSym("var"), alHead(posr)}
	lenr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, sOp, []any{alSym("imm-i"), 6}},
		alTail(posr),
	)
	lenOp := []any{alSym("var"), alHead(lenr)}
	in0r := xaAirH2lEmitFresh("b1", "l.ult", []any{posOp, lenOp}, alTail(lenr))
	br0 := xaAirH2lFreshBlk(alTail(in0r))
	b0blk := alHead(br0)
	st3 := func() any {
		__th_1 := alTail(br0)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(in0r), b0blk, nil, sblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(b0blk, nil, nil, __th_2)
	}()
	c0r := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			sOp,
			posOp,
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 14},
		},
		st3,
	)
	z0r := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(c0r)}},
		alTail(c0r),
	)
	z0Op := []any{alSym("var"), alHead(z0r)}
	g0r := xaAirH2lEmitFresh("b1", "l.gt", []any{z0Op, []any{alSym("imm-i"), 32}}, alTail(z0r))
	brsp := xaAirH2lFreshBlk(alTail(g0r))
	spblk := alHead(brsp)
	st4 := func() any {
		__th_1 := alTail(brsp)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(g0r), jblk, []any{iNm}, spblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(spblk, nil, nil, __th_2)
	}()
	e0r := xaAirH2lEmitFresh("b1", "l.eq", []any{z0Op, []any{alSym("imm-i"), 32}}, st4)
	brn1 := xaAirH2lFreshBlk(alTail(e0r))
	n1blk := alHead(brn1)
	st5 := func() any {
		__th_1 := alTail(brn1)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(e0r), n1blk, nil, sblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(n1blk, nil, nil, __th_2)
	}()
	p1r := xaAirH2lEmitFresh("i64", "l.add", []any{posOp, []any{alSym("imm-i"), 1}}, st5)
	p1Op := []any{alSym("var"), alHead(p1r)}
	in1r := xaAirH2lEmitFresh("b1", "l.ult", []any{p1Op, lenOp}, alTail(p1r))
	br1 := xaAirH2lFreshBlk(alTail(in1r))
	b1blk := alHead(br1)
	st6 := func() any {
		__th_1 := alTail(br1)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(in1r), b1blk, nil, sblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(b1blk, nil, nil, __th_2)
	}()
	c1r := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			sOp,
			p1Op,
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 14},
		},
		st6,
	)
	z1r := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(c1r)}},
		alTail(c1r),
	)
	g1r := xaAirH2lEmitFresh(
		"b1",
		"l.gt",
		[]any{[]any{alSym("var"), alHead(z1r)}, []any{alSym("imm-i"), 32}},
		alTail(z1r),
	)
	bra := xaAirH2lFreshBlk(alTail(g1r))
	ablk := alHead(bra)
	st7 := func() any {
		__th_1 := alTail(bra)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(g1r), ablk, nil, sblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(ablk, nil, nil, __th_2)
	}()
	w8r := xaAirH2lEmitFresh("i64", "l.add", []any{wiOp, []any{alSym("imm-i"), 8}}, st7)
	fwr := xaAirH2lEmitFreshAttrs(
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), alHead(w8r)}},
		[]any{[]any{"tag0", true}},
		alTail(w8r),
	)
	st8 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
	st9 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st8)
	svr := xaAirH2lEmitFresh(
		"val",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_b_bytes_skip_ws"}, sOp, iOp},
		st9,
	)
	st10 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st10)
}

// Inline empty-root fast path for h.map.get when map kind is known and key is statically known non-symbol.
func xaAirH2lEmitMapGetRaw(mOp any, kOp any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	bre := xaAirH2lFreshBlk(st)
	eblk := alHead(bre)
	brs := xaAirH2lFreshBlk(alTail(bre))
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	rootr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, mOp, []any{alSym("imm-i"), 11}},
		alTail(brj),
	)
	rwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(rootr)}}, alTail(rootr))
	ier := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(rwr)}, []any{alSym("imm-i"), 7}},
		alTail(rwr),
	)
	st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ier), eblk, nil, sblk, nil, src), alTail(ier))
	st2 := xaAirH2lOpenBlk(eblk, nil, nil, st1)
	nilr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, st2)
	st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(nilr)}, src), alTail(nilr))
	st4 := xaAirH2lOpenBlk(sblk, nil, nil, st3)
	rvr := xaAirH2lEmitFresh(
		"val",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_b_map_get_raw"}, mOp, kOp},
		st4,
	)
	st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(rvr)}, src), alTail(rvr))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st5)
}

// Keyed splitmix64 hash of tagged immediate/fixnum key `k-op` matching `rt_w1d_mix_i64`: `(h-var . st)`.
// local
func xaAirH2lEmitFixHash(kOp any, st any) any {
	kwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{kOp}, st)
	sr := xaAirH2lEmitFresh(
		"i64",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_w1d_hash_seed"}},
		alTail(kwr),
	)
	xr := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(kwr)}, []any{alSym("var"), alHead(sr)}},
		alTail(sr),
	)
	x1 := xaAirH2lEmitFresh(
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(xr)}, []any{alSym("imm-i"), 30}},
		alTail(xr),
	)
	x2 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(xr)}, []any{alSym("var"), alHead(x1)}},
		alTail(x1),
	)
	yr := xaAirH2lEmitFresh(
		"i64",
		"l.mul",
		[]any{[]any{alSym("var"), alHead(x2)}, []any{alSym("imm-i"), -4658895280553007687}},
		alTail(x2),
	)
	y1 := xaAirH2lEmitFresh(
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(yr)}, []any{alSym("imm-i"), 27}},
		alTail(yr),
	)
	y2 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(yr)}, []any{alSym("var"), alHead(y1)}},
		alTail(y1),
	)
	zr := xaAirH2lEmitFresh(
		"i64",
		"l.mul",
		[]any{[]any{alSym("var"), alHead(y2)}, []any{alSym("imm-i"), -7723592293110705685}},
		alTail(y2),
	)
	z1 := xaAirH2lEmitFresh(
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(zr)}, []any{alSym("imm-i"), 31}},
		alTail(zr),
	)
	return xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(zr)}, []any{alSym("var"), alHead(z1)}},
		alTail(z1),
	)
}

// 128-bit wymix step `(a * b) ^ umulh(a, b)` matching `rt_w1d_map_get_str`: `(h-var . st)`.
// local
func xaAirH2lEmitWymix(aOp any, bOp any, st any) any {
	lo := xaAirH2lEmitFresh("i64", "l.mul", []any{aOp, bOp}, st)
	hi := xaAirH2lEmitFresh("i64", "l.umulh", []any{aOp, bOp}, alTail(lo))
	return xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(lo)}, []any{alSym("var"), alHead(hi)}},
		alTail(hi),
	)
}

// Keyed wymix hash of string key `k-op` of length `slen` in `0..16` (matching `rt_w1d_map_get_str`), opening a join
// block carrying `(h-var i64)` and returning `(h-var . st)`.
// local
func xaAirH2lEmitStrHash16(kOp any, slen any, src any, st any) any {
	br8 := xaAirH2lFreshBlk(st)
	brlt8 := xaAirH2lFreshBlk(alTail(br8))
	br4 := xaAirH2lFreshBlk(alTail(brlt8))
	brlt4 := xaAirH2lFreshBlk(alTail(br4))
	br1 := xaAirH2lFreshBlk(alTail(brlt4))
	br0 := xaAirH2lFreshBlk(alTail(br1))
	brhj := xaAirH2lFreshBlk(alTail(br0))
	hvr := xaAirH2lFreshVal(alTail(brhj))
	hj := alHead(brhj)
	sdr := xaAirH2lEmitFresh(
		"i64",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_w1d_hash_seed"}},
		alTail(hvr),
	)
	sd := []any{alSym("var"), alHead(sdr)}
	sx := xaAirH2lEmitFresh("i64", "l.xor", []any{sd, []any{alSym("var"), slen}}, alTail(sdr))
	snr := xaAirH2lEmitFresh(
		"i64",
		"l.mul",
		[]any{[]any{alSym("var"), alHead(sx)}, []any{alSym("imm-i"), -1800455987208640293}},
		alTail(sx),
	)
	sn := []any{alSym("var"), alHead(snr)}
	c8 := xaAirH2lEmitFresh(
		"b1",
		"l.ge",
		[]any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 8}},
		alTail(snr),
	)
	s0 := func() any {
		__th_1 := alTail(c8)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c8), alHead(br8), nil, alHead(brlt8), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(br8), nil, nil, __th_2)
	}()
	l8a := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, kOp, []any{alSym("imm-i"), 14}},
		s0,
	)
	a8 := xaAirH2lEmitFresh("i64", "l.xor", []any{[]any{alSym("var"), alHead(l8a)}, sd}, alTail(l8a))
	l8b := xaAirH2lEmitFresh(
		"i64",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			kOp,
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 6},
		},
		alTail(a8),
	)
	b8 := xaAirH2lEmitFresh("i64", "l.xor", []any{[]any{alSym("var"), alHead(l8b)}, sn}, alTail(l8b))
	h8 := xaAirH2lEmitWymix([]any{alSym("var"), alHead(a8)}, []any{alSym("var"), alHead(b8)}, alTail(b8))
	s1 := func() any {
		__th_1 := alTail(h8)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, []any{alHead(h8)}, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brlt8), nil, nil, __th_2)
	}()
	c4 := xaAirH2lEmitFresh("b1", "l.ge", []any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 4}}, s1)
	s2 := func() any {
		__th_1 := alTail(c4)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c4), alHead(br4), nil, alHead(brlt4), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(br4), nil, nil, __th_2)
	}()
	l4a := xaAirH2lEmitFresh(
		"i32",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i32"}, kOp, []any{alSym("imm-i"), 14}},
		s2,
	)
	z4a := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(l4a)}},
		alTail(l4a),
	)
	a4 := xaAirH2lEmitFresh("i64", "l.xor", []any{[]any{alSym("var"), alHead(z4a)}, sd}, alTail(z4a))
	l4b := xaAirH2lEmitFresh(
		"i32",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i32"},
			kOp,
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 10},
		},
		alTail(a4),
	)
	z4b := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(l4b)}},
		alTail(l4b),
	)
	b4 := xaAirH2lEmitFresh("i64", "l.xor", []any{[]any{alSym("var"), alHead(z4b)}, sn}, alTail(z4b))
	h4 := xaAirH2lEmitWymix([]any{alSym("var"), alHead(a4)}, []any{alSym("var"), alHead(b4)}, alTail(b4))
	s3 := func() any {
		__th_1 := alTail(h4)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, []any{alHead(h4)}, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brlt4), nil, nil, __th_2)
	}()
	c1 := xaAirH2lEmitFresh("b1", "l.gt", []any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 0}}, s3)
	s4 := func() any {
		__th_1 := alTail(c1)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c1), alHead(br1), nil, alHead(br0), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(br1), nil, nil, __th_2)
	}()
	b0r := xaAirH2lEmitFresh(
		"i8",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i8"}, kOp, []any{alSym("imm-i"), 14}},
		s4,
	)
	z0r := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(b0r)}},
		alTail(b0r),
	)
	mdr := xaAirH2lEmitFresh(
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 1}},
		alTail(z0r),
	)
	bmr := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			kOp,
			[]any{alSym("var"), alHead(mdr)},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 14},
		},
		alTail(mdr),
	)
	zmr := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(bmr)}},
		alTail(bmr),
	)
	smr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), alHead(zmr)}, []any{alSym("imm-i"), 8}},
		alTail(zmr),
	)
	blr := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			kOp,
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 13},
		},
		alTail(smr),
	)
	zlr := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(blr)}},
		alTail(blr),
	)
	slr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), alHead(zlr)}, []any{alSym("imm-i"), 16}},
		alTail(zlr),
	)
	w1r := xaAirH2lEmitFresh(
		"i64",
		"l.or",
		[]any{[]any{alSym("var"), alHead(smr)}, []any{alSym("var"), alHead(slr)}},
		alTail(slr),
	)
	w2r := xaAirH2lEmitFresh(
		"i64",
		"l.or",
		[]any{[]any{alSym("var"), alHead(z0r)}, []any{alSym("var"), alHead(w1r)}},
		alTail(w1r),
	)
	a1 := xaAirH2lEmitFresh("i64", "l.xor", []any{[]any{alSym("var"), alHead(w2r)}, sd}, alTail(w2r))
	h1 := xaAirH2lEmitWymix([]any{alSym("var"), alHead(a1)}, sn, alTail(a1))
	s5 := func() any {
		__th_1 := alTail(h1)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, []any{alHead(h1)}, src), __th_1)
		return xaAirH2lOpenBlk(alHead(br0), nil, nil, __th_2)
	}()
	h0 := xaAirH2lEmitWymix(sd, sn, s5)
	s6 := func() any {
		__th_1 := alTail(h0)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(hj, []any{alHead(h0)}, src), __th_1)
		return xaAirH2lOpenBlk(hj, []any{[]any{alHead(hvr), "i64", nil}}, nil, __th_2)
	}()
	return alCons(alHead(hvr), s6)
}

// Compare leaf key `ek` against string `k-op` of length `slen` (0..16), branching to `hit` or `miss`.
// local
func xaAirH2lEmitStrEq16(ek any, kOp any, slen any, hit any, miss any, src any, st any) any {
	brt := xaAirH2lFreshBlk(st)
	br8 := xaAirH2lFreshBlk(alTail(brt))
	brlt8 := xaAirH2lFreshBlk(alTail(br8))
	br4 := xaAirH2lFreshBlk(alTail(brlt8))
	brlt4 := xaAirH2lFreshBlk(alTail(br4))
	br1 := xaAirH2lFreshBlk(alTail(brlt4))
	ekwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), ek}}, alTail(br1))
	kwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{kOp}, alTail(ekwr))
	peq := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(ekwr)}, []any{alSym("var"), alHead(kwr)}},
		alTail(kwr),
	)
	s0 := func() any {
		__th_1 := alTail(peq)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(peq), hit, nil, alHead(brt), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brt), nil, nil, __th_2)
	}()
	etg := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(ekwr)}, []any{alSym("imm-i"), 7}},
		s0,
	)
	s1 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(etg)}, []any{alSym("imm-i"), 2}},
		miss,
		src,
		alTail(etg),
	)
	elr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), ek}, []any{alSym("imm-i"), 6}},
		s1,
	)
	s2 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(elr)}, []any{alSym("var"), slen}},
		miss,
		src,
		alTail(elr),
	)
	c8 := xaAirH2lEmitFresh("b1", "l.ge", []any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 8}}, s2)
	s3 := func() any {
		__th_1 := alTail(c8)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c8), alHead(br8), nil, alHead(brlt8), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(br8), nil, nil, __th_2)
	}()
	a0 := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), ek}, []any{alSym("imm-i"), 14}},
		s3,
	)
	b0 := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, kOp, []any{alSym("imm-i"), 14}},
		alTail(a0),
	)
	x0 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(a0)}, []any{alSym("var"), alHead(b0)}},
		alTail(b0),
	)
	a1 := xaAirH2lEmitFresh(
		"i64",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), ek},
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 6},
		},
		alTail(x0),
	)
	b1 := xaAirH2lEmitFresh(
		"i64",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			kOp,
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 6},
		},
		alTail(a1),
	)
	x1 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(a1)}, []any{alSym("var"), alHead(b1)}},
		alTail(b1),
	)
	d8 := xaAirH2lEmitFresh(
		"i64",
		"l.or",
		[]any{[]any{alSym("var"), alHead(x0)}, []any{alSym("var"), alHead(x1)}},
		alTail(x1),
	)
	q8 := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(d8)}, []any{alSym("imm-i"), 0}},
		alTail(d8),
	)
	s4 := func() any {
		__th_1 := alTail(q8)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(q8), hit, nil, miss, nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brlt8), nil, nil, __th_2)
	}()
	c4 := xaAirH2lEmitFresh("b1", "l.ge", []any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 4}}, s4)
	s5 := func() any {
		__th_1 := alTail(c4)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c4), alHead(br4), nil, alHead(brlt4), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(br4), nil, nil, __th_2)
	}()
	p0 := xaAirH2lEmitFresh(
		"i32",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), ek}, []any{alSym("imm-i"), 14}},
		s5,
	)
	p0z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(p0)}},
		alTail(p0),
	)
	q0 := xaAirH2lEmitFresh(
		"i32",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i32"}, kOp, []any{alSym("imm-i"), 14}},
		alTail(p0z),
	)
	q0z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(q0)}},
		alTail(q0),
	)
	y0 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(p0z)}, []any{alSym("var"), alHead(q0z)}},
		alTail(q0z),
	)
	p1 := xaAirH2lEmitFresh(
		"i32",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i32"},
			[]any{alSym("var"), ek},
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 10},
		},
		alTail(y0),
	)
	p1z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(p1)}},
		alTail(p1),
	)
	q1 := xaAirH2lEmitFresh(
		"i32",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i32"},
			kOp,
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 10},
		},
		alTail(p1z),
	)
	q1z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(q1)}},
		alTail(q1),
	)
	y1 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(p1z)}, []any{alSym("var"), alHead(q1z)}},
		alTail(q1z),
	)
	d4 := xaAirH2lEmitFresh(
		"i64",
		"l.or",
		[]any{[]any{alSym("var"), alHead(y0)}, []any{alSym("var"), alHead(y1)}},
		alTail(y1),
	)
	eq4 := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(d4)}, []any{alSym("imm-i"), 0}},
		alTail(d4),
	)
	s6 := func() any {
		__th_1 := alTail(eq4)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(eq4), hit, nil, miss, nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(brlt4), nil, nil, __th_2)
	}()
	c0 := xaAirH2lEmitFresh("b1", "l.eq", []any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 0}}, s6)
	s7 := func() any {
		__th_1 := alTail(c0)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c0), hit, nil, alHead(br1), nil, src), __th_1)
		return xaAirH2lOpenBlk(alHead(br1), nil, nil, __th_2)
	}()
	e0 := xaAirH2lEmitFresh(
		"i8",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), ek}, []any{alSym("imm-i"), 14}},
		s7,
	)
	e0z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(e0)}},
		alTail(e0),
	)
	k0 := xaAirH2lEmitFresh(
		"i8",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i8"}, kOp, []any{alSym("imm-i"), 14}},
		alTail(e0z),
	)
	k0z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(k0)}},
		alTail(k0),
	)
	u0 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(e0z)}, []any{alSym("var"), alHead(k0z)}},
		alTail(k0z),
	)
	e1 := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			[]any{alSym("var"), ek},
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 13},
		},
		alTail(u0),
	)
	e1z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(e1)}},
		alTail(e1),
	)
	k1 := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			kOp,
			[]any{alSym("var"), slen},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 13},
		},
		alTail(e1z),
	)
	k1z := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(k1)}},
		alTail(k1),
	)
	u1 := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(e1z)}, []any{alSym("var"), alHead(k1z)}},
		alTail(k1z),
	)
	mr := xaAirH2lEmitFresh(
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), slen}, []any{alSym("imm-i"), 1}},
		alTail(u1),
	)
	em := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			[]any{alSym("var"), ek},
			[]any{alSym("var"), alHead(mr)},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 14},
		},
		alTail(mr),
	)
	emz := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(em)}},
		alTail(em),
	)
	km := xaAirH2lEmitFresh(
		"i8",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "i8"},
			kOp,
			[]any{alSym("var"), alHead(mr)},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 14},
		},
		alTail(emz),
	)
	kmz := xaAirH2lEmitFresh(
		"i64",
		"l.zext",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(km)}},
		alTail(km),
	)
	um := xaAirH2lEmitFresh(
		"i64",
		"l.xor",
		[]any{[]any{alSym("var"), alHead(emz)}, []any{alSym("var"), alHead(kmz)}},
		alTail(kmz),
	)
	d1a := xaAirH2lEmitFresh(
		"i64",
		"l.or",
		[]any{[]any{alSym("var"), alHead(u0)}, []any{alSym("var"), alHead(u1)}},
		alTail(um),
	)
	d1b := xaAirH2lEmitFresh(
		"i64",
		"l.or",
		[]any{[]any{alSym("var"), alHead(d1a)}, []any{alSym("var"), alHead(um)}},
		alTail(d1a),
	)
	eq1 := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(d1b)}, []any{alSym("imm-i"), 0}},
		alTail(d1b),
	)
	return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(eq1), hit, nil, miss, nil, src), alTail(eq1))
}

// Probe one HAMT root slot for hash `h-var` in `root`, with a direct full-node fast path (`bm == 0xffffffff`):
// branches to `miss` on absent bit, `cold` on root collision, and `sub` (carrying `(subnode val)`) directly from
// both full and sparse arms when bit 2 is set; returns `(leaf-entry-var . st)` in an open leaf block (tag-1 pair).
// local
func xaAirH2lHamtProbeSlot(root any, hVar any, miss any, sub any, cold any, src any, st any) any {
	brfl := xaAirH2lFreshBlk(st)
	brsp := xaAirH2lFreshBlk(alTail(brfl))
	brlf := xaAirH2lFreshBlk(alTail(brsp))
	evr := xaAirH2lFreshVal(alTail(brlf))
	flblk := alHead(brfl)
	spblk := alHead(brsp)
	lfblk := alHead(brlf)
	ev := alHead(evr)
	bmr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), root}, []any{alSym("imm-i"), 3}},
		alTail(evr),
	)
	idx5 := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), hVar}, []any{alSym("imm-i"), 31}},
		alTail(bmr),
	)
	fulp := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(bmr)}, []any{alSym("imm-i"), 4294967295}},
		alTail(idx5),
	)
	s0 := func() any {
		__th_1 := alTail(fulp)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(fulp), flblk, nil, spblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(flblk, nil, nil, __th_2)
	}()
	fent := xaAirH2lEmitFresh(
		"val",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), root},
			[]any{alSym("var"), alHead(idx5)},
			[]any{alSym("imm-i"), 8},
			[]any{alSym("imm-i"), 11},
		},
		s0,
	)
	few := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(fent)}}, alTail(fent))
	fsub := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(few)}, []any{alSym("imm-i"), 4}},
		alTail(few),
	)
	fiss := xaAirH2lEmitFresh(
		"b1",
		"l.ne",
		[]any{[]any{alSym("var"), alHead(fsub)}, []any{alSym("imm-i"), 0}},
		alTail(fsub),
	)
	s1 := func() any {
		__th_1 := alTail(fiss)
		__th_2 := xaAirH2lCloseBlk(
			xaAirH2lBrTerm(alHead(fiss), sub, []any{alHead(fent)}, lfblk, []any{alHead(fent)}, src),
			__th_1,
		)
		return xaAirH2lOpenBlk(spblk, nil, nil, __th_2)
	}()
	colr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(bmr)}, []any{alSym("imm-i"), 4294967296}},
		s1,
	)
	s2 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(colr)}, []any{alSym("imm-i"), 0}},
		cold,
		src,
		alTail(colr),
	)
	bitr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("imm-i"), 1}, []any{alSym("var"), alHead(idx5)}},
		s2,
	)
	pres := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(bmr)}, []any{alSym("var"), alHead(bitr)}},
		alTail(bitr),
	)
	s3 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(pres)}, []any{alSym("imm-i"), 0}},
		miss,
		src,
		alTail(pres),
	)
	msk := xaAirH2lEmitFresh(
		"i64",
		"l.sub",
		[]any{[]any{alSym("var"), alHead(bitr)}, []any{alSym("imm-i"), 1}},
		s3,
	)
	msd := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(bmr)}, []any{alSym("var"), alHead(msk)}},
		alTail(msk),
	)
	slr := xaAirH2lEmitFresh("i64", "l.popcnt", []any{[]any{alSym("var"), alHead(msd)}}, alTail(msd))
	sent := xaAirH2lEmitFresh(
		"val",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), root},
			[]any{alSym("var"), alHead(slr)},
			[]any{alSym("imm-i"), 8},
			[]any{alSym("imm-i"), 11},
		},
		alTail(slr),
	)
	sew := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(sent)}}, alTail(sent))
	ssub := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(sew)}, []any{alSym("imm-i"), 4}},
		alTail(sew),
	)
	sislf := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(ssub)}, []any{alSym("imm-i"), 0}},
		alTail(ssub),
	)
	s4 := func() any {
		__th_1 := alTail(sislf)
		__th_2 := xaAirH2lCloseBlk(
			xaAirH2lBrTerm(alHead(sislf), lfblk, []any{alHead(sent)}, sub, []any{alHead(sent)}, src),
			__th_1,
		)
		return xaAirH2lOpenBlk(lfblk, []any{[]any{ev, "val", nil}}, nil, __th_2)
	}()
	return alCons(ev, s4)
}

// Close block `blk` with a runtime call `rtn args...` (cold when `cold-p`) rejoining `jblk` with its result.
// local
func xaAirH2lCallJoin(blk any, rtn any, args any, coldP any, jblk any, src any, st any) any {
	cr := xaAirH2lEmitFresh(
		"val",
		"call.rt",
		alCons([]any{alSym("imm-sym"), rtn}, args),
		xaAirH2lOpenBlk(
			blk,
			nil,
			func() any { if alTruthy(coldP) { return []any{"cold"} }; return nil }(),
			st,
		),
	)
	return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
}

// Close a non-cold sub-node continuation block `blk` (taking one `val` sub-node parameter) calling `rtn` with
// `(subnode k-op h-var)` and jumping to `jblk` with its result.
// local
func xaAirH2lSubCallJoin(blk any, rtn any, kOp any, hVar any, jblk any, src any, st any) any {
	nvr := xaAirH2lFreshVal(st)
	nv := alHead(nvr)
	s0 := xaAirH2lOpenBlk(blk, []any{[]any{nv, "val", nil}}, nil, alTail(nvr))
	cr := xaAirH2lEmitFresh(
		"val",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), rtn}, []any{alSym("var"), nv}, kOp, []any{alSym("var"), hVar}},
		s0,
	)
	return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
}

// Inline 1-level HAMT root lookup for `h.map.get` with statically proven fixnum (`i64`) key, handing sub-nodes
// directly to non-cold `rt_b_map_get_id_sub` with the already-computed hash.
func xaAirH2lEmitMapGetFix(mOp any, kOp any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	bre := xaAirH2lFreshBlk(st)
	brsub := xaAirH2lFreshBlk(alTail(bre))
	brs := xaAirH2lFreshBlk(alTail(brsub))
	brj := xaAirH2lFreshBlk(alTail(brs))
	eblk := alHead(bre)
	subblk := alHead(brsub)
	sblk := alHead(brs)
	jblk := alHead(brj)
	rootr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, mOp, []any{alSym("imm-i"), 11}},
		alTail(brj),
	)
	rwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(rootr)}}, alTail(rootr))
	s0 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(rwr)}, []any{alSym("imm-i"), 7}},
		eblk,
		src,
		alTail(rwr),
	)
	hr := xaAirH2lEmitFixHash(kOp, s0)
	pr := xaAirH2lHamtProbeSlot(alHead(rootr), alHead(hr), eblk, subblk, sblk, src, alTail(hr))
	ekr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(pr)},
			[]any{alSym("imm-i"), 7},
		},
		alTail(pr),
	)
	ekwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(ekr)}}, alTail(ekr))
	kwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{kOp}, alTail(ekwr))
	s1 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(ekwr)}, []any{alSym("var"), alHead(kwr)}},
		eblk,
		src,
		alTail(kwr),
	)
	vr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(pr)},
			[]any{alSym("imm-i"), 15},
		},
		s1,
	)
	s2 := func() any {
		__th_1 := alTail(vr)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(vr)}, src), __th_1)
		__th_3 := xaAirH2lConstJoin(eblk, []any{alSym("imm-nil")}, jblk, src, __th_2)
		__th_4 := xaAirH2lSubCallJoin(subblk, "rt_b_map_get_id_sub", kOp, alHead(hr), jblk, src, __th_3)
		return xaAirH2lColdCallJoin(sblk, "rt_b_map_get_raw", []any{mOp, kOp}, jblk, src, __th_4)
	}()
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, s2)
}

// Inline 1-level HAMT root lookup for `h.map.get` with statically proven string key (short strings `<= 16B`,
// unsandboxed); sub-nodes continue non-cold via `rt_b_map_get_str_sub` reusing the computed hash, while `> 16B`,
// sandbox mode 2 and root collisions delegate cold to `rt_b_map_get_raw`.
func xaAirH2lEmitMapGetStr(mOp any, kOp any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	bre := xaAirH2lFreshBlk(st)
	brsub := xaAirH2lFreshBlk(alTail(bre))
	brs := xaAirH2lFreshBlk(alTail(brsub))
	brv := xaAirH2lFreshBlk(alTail(brs))
	brj := xaAirH2lFreshBlk(alTail(brv))
	eblk := alHead(bre)
	subblk := alHead(brsub)
	sblk := alHead(brs)
	vblk := alHead(brv)
	jblk := alHead(brj)
	rootr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, mOp, []any{alSym("imm-i"), 11}},
		alTail(brj),
	)
	rwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(rootr)}}, alTail(rootr))
	s0 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(rwr)}, []any{alSym("imm-i"), 7}},
		eblk,
		src,
		alTail(rwr),
	)
	sbm := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		s0,
	)
	s1 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(sbm)}, []any{alSym("imm-i"), 2}},
		sblk,
		src,
		alTail(sbm),
	)
	slr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, kOp, []any{alSym("imm-i"), 6}},
		s1,
	)
	s2 := xaAirH2lGuard(
		"l.ule",
		[]any{[]any{alSym("var"), alHead(slr)}, []any{alSym("imm-i"), 16}},
		sblk,
		src,
		alTail(slr),
	)
	hr := xaAirH2lEmitStrHash16(kOp, alHead(slr), src, s2)
	pr := xaAirH2lHamtProbeSlot(alHead(rootr), alHead(hr), eblk, subblk, sblk, src, alTail(hr))
	ekr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(pr)},
			[]any{alSym("imm-i"), 7},
		},
		alTail(pr),
	)
	s3 := xaAirH2lEmitStrEq16(alHead(ekr), kOp, alHead(slr), vblk, eblk, src, alTail(ekr))
	s4 := xaAirH2lOpenBlk(vblk, nil, nil, s3)
	vr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(pr)},
			[]any{alSym("imm-i"), 15},
		},
		s4,
	)
	s5 := func() any {
		__th_1 := alTail(vr)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(vr)}, src), __th_1)
		__th_3 := xaAirH2lConstJoin(eblk, []any{alSym("imm-nil")}, jblk, src, __th_2)
		__th_4 := xaAirH2lSubCallJoin(subblk, "rt_b_map_get_str_sub", kOp, alHead(hr), jblk, src, __th_3)
		return xaAirH2lColdCallJoin(sblk, "rt_b_map_get_raw", []any{mOp, kOp}, jblk, src, __th_4)
	}()
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, s5)
}

// Inline 1-level HAMT root lookup for `h.map.get` when map kind is known: symbol-only when `known-sym`, else
// dispatches both tag-3 symbol and tag-0 fixnum keys into the shared 1-level probe; sub-nodes continue non-cold
// via `rt_b_map_get_id_sub` reusing the computed hash.
func xaAirH2lEmitMapGet(mOp any, kOp any, knownSym any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	bre := xaAirH2lFreshBlk(st)
	brh := xaAirH2lFreshBlk(alTail(bre))
	brsub := xaAirH2lFreshBlk(alTail(brh))
	brs := xaAirH2lFreshBlk(alTail(brsub))
	brj := xaAirH2lFreshBlk(alTail(brs))
	eblk := alHead(bre)
	hblk := alHead(brh)
	subblk := alHead(brsub)
	sblk := alHead(brs)
	jblk := alHead(brj)
	hvr := func() any { if alTruthy(knownSym) { return alCons(nil, alTail(brj)) }; return xaAirH2lFreshVal(alTail(brj)) }()
	rootr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, mOp, []any{alSym("imm-i"), 11}},
		alTail(hvr),
	)
	root := alHead(rootr)
	rwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), root}}, alTail(rootr))
	ier := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(rwr)}, []any{alSym("imm-i"), 7}},
		alTail(rwr),
	)
	st1 := func() any {
		if alTruthy(knownSym) {
			return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ier), eblk, nil, hblk, nil, src), alTail(ier))
		} else {
			brc := xaAirH2lFreshBlk(alTail(ier))
			brsy := xaAirH2lFreshBlk(alTail(brc))
			brf := xaAirH2lFreshBlk(alTail(brsy))
			brf2 := xaAirH2lFreshBlk(alTail(brf))
			s0 := func() any {
				__th_1 := alTail(brf2)
				__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ier), eblk, nil, alHead(brc), nil, src), __th_1)
				return xaAirH2lOpenBlk(alHead(brc), nil, nil, __th_2)
			}()
			kwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{kOp}, s0)
			ktg := xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(kwr)}, []any{alSym("imm-i"), 7}},
				alTail(kwr),
			)
			isr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(ktg)}, []any{alSym("imm-i"), 3}},
				alTail(ktg),
			)
			s1 := func() any {
				__th_1 := alTail(isr)
				__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), alHead(brsy), nil, alHead(brf), nil, src), __th_1)
				return xaAirH2lOpenBlk(alHead(brsy), nil, nil, __th_2)
			}()
			sh := xaAirH2lEmitFresh(
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, kOp, []any{alSym("imm-i"), 13}},
				s1,
			)
			s2 := func() any {
				__th_1 := alTail(sh)
				__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(hblk, []any{alHead(sh)}, src), __th_1)
				return xaAirH2lOpenBlk(alHead(brf), nil, nil, __th_2)
			}()
			ifr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(ktg)}, []any{alSym("imm-i"), 0}},
				s2,
			)
			s3 := func() any {
				__th_1 := alTail(ifr)
				__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), alHead(brf2), nil, sblk, nil, src), __th_1)
				return xaAirH2lOpenBlk(alHead(brf2), nil, nil, __th_2)
			}()
			fh := xaAirH2lEmitFixHash(kOp, s3)
			return xaAirH2lCloseBlk(xaAirH2lJumpTerm(hblk, []any{alHead(fh)}, src), alTail(fh))
		}
	}()
	st2 := xaAirH2lOpenBlk(
		hblk,
		func() any { if alTruthy(knownSym) { return nil }; return []any{[]any{alHead(hvr), "i64", nil}} }(),
		nil,
		st1,
	)
	hr := func() any {
		if alTruthy(knownSym) {
			return xaAirH2lEmitFresh(
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, kOp, []any{alSym("imm-i"), 13}},
				st2,
			)
		} else {
			return alCons(alHead(hvr), st2)
		}
	}()
	pr := xaAirH2lHamtProbeSlot(root, alHead(hr), eblk, subblk, sblk, src, alTail(hr))
	ekr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(pr)},
			[]any{alSym("imm-i"), 7},
		},
		alTail(pr),
	)
	ekwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(ekr)}}, alTail(ekr))
	kwr2 := xaAirH2lEmitFresh("i64", "l.val.bits", []any{kOp}, alTail(ekwr))
	st3 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(ekwr)}, []any{alSym("var"), alHead(kwr2)}},
		eblk,
		src,
		alTail(kwr2),
	)
	vr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(pr)},
			[]any{alSym("imm-i"), 15},
		},
		st3,
	)
	st4 := func() any {
		__th_1 := alTail(vr)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(vr)}, src), __th_1)
		__th_3 := xaAirH2lConstJoin(eblk, []any{alSym("imm-nil")}, jblk, src, __th_2)
		__th_4 := xaAirH2lSubCallJoin(subblk, "rt_b_map_get_id_sub", kOp, alHead(hr), jblk, src, __th_3)
		return xaAirH2lCallJoin(
			sblk,
			func() any { if alTruthy(knownSym) { return "rt_b_map_get_sym_raw" }; return "rt_b_map_get_raw" }(),
			[]any{mOp, kOp},
			knownSym,
			jblk,
			src,
			__th_4,
		)
	}()
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st4)
}

// Probe one HAMT level inline for symbol key `k-op` in the non-empty root node `root` (the `h.map.get` fast path): a
// collision node or a sub-node entry branches to `cold`, an absent bitmap bit or a different leaf key to `miss`. On a
// hit the block stays open and the result is `(leaf-entry-var . st)`.
// local
func xaAirH2lHamtProbe1(root any, kOp any, miss any, cold any, src any, st any) any {
	hr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, kOp, []any{alSym("imm-i"), 13}},
		st,
	)
	bmr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), root}, []any{alSym("imm-i"), 3}},
		alTail(hr),
	)
	colr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(bmr)}, []any{alSym("imm-i"), 4294967296}},
		alTail(bmr),
	)
	s1 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(colr)}, []any{alSym("imm-i"), 0}},
		cold,
		src,
		alTail(colr),
	)
	idx5r := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(hr)}, []any{alSym("imm-i"), 31}},
		s1,
	)
	bitr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("imm-i"), 1}, []any{alSym("var"), alHead(idx5r)}},
		alTail(idx5r),
	)
	presr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(bmr)}, []any{alSym("var"), alHead(bitr)}},
		alTail(bitr),
	)
	s2 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(presr)}, []any{alSym("imm-i"), 0}},
		miss,
		src,
		alTail(presr),
	)
	maskr := xaAirH2lEmitFresh(
		"i64",
		"l.sub",
		[]any{[]any{alSym("var"), alHead(bitr)}, []any{alSym("imm-i"), 1}},
		s2,
	)
	maskedr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(bmr)}, []any{alSym("var"), alHead(maskr)}},
		alTail(maskr),
	)
	slotr := xaAirH2lEmitFresh(
		"i64",
		"l.popcnt",
		[]any{[]any{alSym("var"), alHead(maskedr)}},
		alTail(maskedr),
	)
	entr := xaAirH2lEmitFresh(
		"val",
		"l.loadx",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), root},
			[]any{alSym("var"), alHead(slotr)},
			[]any{alSym("imm-i"), 8},
			[]any{alSym("imm-i"), 11},
		},
		alTail(slotr),
	)
	ewr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(entr)}}, alTail(entr))
	etgr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(ewr)}, []any{alSym("imm-i"), 7}},
		alTail(ewr),
	)
	s3 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(etgr)}, []any{alSym("imm-i"), 1}},
		cold,
		src,
		alTail(etgr),
	)
	ekr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(entr)},
			[]any{alSym("imm-i"), 7},
		},
		s3,
	)
	ekwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(ekr)}}, alTail(ekr))
	kwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{kOp}, alTail(ekwr))
	s4 := xaAirH2lGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(ekwr)}, []any{alSym("var"), alHead(kwr)}},
		miss,
		src,
		alTail(kwr),
	)
	return alCons(alHead(entr), s4)
}

// Enter the inline map probe: unless proven, guard the map receiver (tag 5, subtag 168) and the symbol key (tag 3)
// into `full`; an empty root goes to `miss`. Returns `(root-var . st)` with the probe block open.
// local
func xaAirH2lHamtEnter(mOp any, kOp any, knownMap any, knownSym any, miss any, full any, src any, st any) any {
	s1 := func() any { if alTruthy(knownMap) { return st }; return xaAirH2lEmitSubtagGuard(mOp, 168, full, src, st) }()
	s2 := func() any {
		if alTruthy(knownSym) {
			return s1
		} else {
			kwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{kOp}, s1)
			ktr := xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(kwr)}, []any{alSym("imm-i"), 7}},
				alTail(kwr),
			)
			return xaAirH2lGuard(
				"l.eq",
				[]any{[]any{alSym("var"), alHead(ktr)}, []any{alSym("imm-i"), 3}},
				full,
				src,
				alTail(ktr),
			)
		}
	}()
	rootr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, mOp, []any{alSym("imm-i"), 11}},
		s2,
	)
	rwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(rootr)}}, alTail(rootr))
	s3 := xaAirH2lGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(rwr)}, []any{alSym("imm-i"), 7}},
		miss,
		src,
		alTail(rwr),
	)
	return alCons(alHead(rootr), s3)
}

// Close the open block with a cold runtime call `rtn args...` that rejoins `jblk` with its result.
// local
func xaAirH2lColdCallJoin(blk any, rtn any, args any, jblk any, src any, st any) any {
	cr := xaAirH2lEmitFresh(
		"val",
		"call.rt",
		alCons([]any{alSym("imm-sym"), rtn}, args),
		xaAirH2lOpenBlk(blk, nil, []any{"cold"}, st),
	)
	return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
}

// Open `blk`, emit `h.const` operand `cop` and jump to `jblk` with it.
// local
func xaAirH2lConstJoin(blk any, cop any, jblk any, src any, st any) any {
	cr := xaAirH2lEmitFresh("val", "h.const", []any{cop}, xaAirH2lOpenBlk(blk, nil, nil, st))
	return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
}

// Lower `has`/`map-has` (`call.rt rt_b_map_has m k`) inline with the one-level HAMT probe of `h.map.get`: t on a leaf
// hit, nil for an empty map, an absent bit or another leaf key. An unproven non-map receiver or non-symbol key re-runs
// `rt_b_map_has` cold (its exact result or error); a collision node or deeper level takes `rt_b_map_has_sym_raw`.
func xaAirH2lEmitMapHas(mOp any, kOp any, knownMap any, knownSym any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	brn := xaAirH2lFreshBlk(st)
	brc := xaAirH2lFreshBlk(alTail(brn))
	brf := func() any { if (alTruthy(knownMap) && alTruthy(knownSym)) { return alCons(nil, alTail(brc)) }; return xaAirH2lFreshBlk(alTail(brc)) }()
	brj := xaAirH2lFreshBlk(alTail(brf))
	jblk := alHead(brj)
	er := xaAirH2lHamtEnter(mOp, kOp, knownMap, knownSym, alHead(brn), alHead(brf), src, alTail(brj))
	pr := xaAirH2lHamtProbe1(alHead(er), kOp, alHead(brn), alHead(brc), src, alTail(er))
	tr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-t")}}, alTail(pr))
	st1 := func() any {
		__th_1 := alTail(tr)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(tr)}, src), __th_1)
		__th_3 := xaAirH2lConstJoin(alHead(brn), []any{alSym("imm-nil")}, jblk, src, __th_2)
		return xaAirH2lColdCallJoin(alHead(brc), "rt_b_map_has_sym_raw", []any{mOp, kOp}, jblk, src, __th_3)
	}()
	st2 := func() any { if (alHead(brf) == nil) { return st1 }; return xaAirH2lColdCallJoin(alHead(brf), "rt_b_map_has", []any{mOp, kOp}, jblk, src, st1) }()
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st2)
}

// Lower a call to the embedded stdlib `get-or`/`map-get-or` (marked `std-getor` by `xa-air-l-std-getor-p`) inline: the
// default is already evaluated, a one-level leaf hit returns its stored value (a present nil stays nil) and an empty
// map, absent bit or other leaf key returns the default. A collision node or deeper level takes the cold
// `rt_b_map_get_sym_raw` and keeps a non-nil result; an unproven receiver or key, or a nil deep result (absent or
// present-nil), re-runs the original call, so errors keep the callee's exact behavior.
func xaAirH2lEmitGetOr(callee any, mOp any, kOp any, dOp any, knownMap any, knownSym any, dst any, attrs any, st any) any {
	src := xaAirH2lStSrc(st)
	brm := xaAirH2lFreshBlk(st)
	brd := xaAirH2lFreshBlk(alTail(brm))
	brc := xaAirH2lFreshBlk(alTail(brd))
	brj := xaAirH2lFreshBlk(alTail(brc))
	jblk := alHead(brj)
	er := xaAirH2lHamtEnter(mOp, kOp, knownMap, knownSym, alHead(brm), alHead(brc), src, alTail(brj))
	pr := xaAirH2lHamtProbe1(alHead(er), kOp, alHead(brm), alHead(brd), src, alTail(er))
	vr := xaAirH2lEmitFresh(
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(pr)},
			[]any{alSym("imm-i"), 15},
		},
		alTail(pr),
	)
	st1 := func() any {
		__th_1 := alTail(vr)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(vr)}, src), __th_1)
		__th_3 := xaAirH2lOpenBlk(alHead(brm), nil, nil, __th_2)
		__th_4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{xaAirVOpArg1(dOp)}, src), __th_3)
		return xaAirH2lOpenBlk(alHead(brd), nil, []any{"cold"}, __th_4)
	}()
	dr := xaAirH2lEmitFresh(
		"val",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_b_map_get_sym_raw"}, mOp, kOp},
		st1,
	)
	dwr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(dr)}}, alTail(dr))
	dnr := xaAirH2lEmitFresh(
		"b1",
		"l.ne",
		[]any{[]any{alSym("var"), alHead(dwr)}, []any{alSym("imm-i"), 7}},
		alTail(dwr),
	)
	st2 := func() any {
		__th_1 := alTail(dnr)
		__th_2 := xaAirH2lCloseBlk(
			xaAirH2lBrTerm(alHead(dnr), jblk, []any{alHead(dr)}, alHead(brc), nil, src),
			__th_1,
		)
		return xaAirH2lOpenBlk(alHead(brc), nil, []any{"cold"}, __th_2)
	}()
	cv := xaAirH2lFreshVal(st2)
	__th_1 := xaAirH2lEmit(
		[]any{[]any{alHead(cv), "val"}},
		"call",
		[]any{[]any{alSym("imm-sym"), callee}, mOp, kOp, dOp},
		xaAirH2lDropAttr(attrs, "std-getor"),
		alTail(cv),
	)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cv)}, src), __th_1)
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, __th_2)
}

// `attrs` without the entries keyed `k` (order kept).
func xaAirH2lDropAttr(attrs any, k any) any {
	return xaAirH2lDropAttrLoop(attrs, k, nil)
}

// Tail-recursive worker of `xa-air-h2l-drop-attr`, accumulating kept entries in reverse.
func xaAirH2lDropAttrLoop(attrs any, k any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(attrs)) && alEqual(alHead(alHead(attrs)), k)) {
		return xaAirH2lDropAttrLoop(alTail(attrs), k, acc)
	} else {
		return xaAirH2lDropAttrLoop(alTail(attrs), k, alCons(alHead(attrs), acc))
	}
}

// Callee name of a `call` the stdlib `get-or` fast path can lower (three variable `val` arguments, one `val` result,
// the `std-getor` attribute AST lowering puts on calls to the unshadowed stdlib body, a receiver/key that may be a
// map/symbol), else nil.
func xaAirH2lGetorCallee(args any, dsts any, attrs any, valtbl any, blocks any, st any) any {
	cn := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
	if ((alEqual(cn, "get-or") || alEqual(cn, "map-get-or")) &&
		(xaListLen(args) == 4) &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		((xaAirVDstType(alHead(dsts)) == nil) || alEqual(xaAirVDstType(alHead(dsts)), "val")) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(3, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(3, args), valtbl), "val") &&
		(!(xaAirVGetAttr(attrs, "std-getor") == nil)) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), xaAirH2lStKmap(st), valtbl, blocks, "map")) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(2, args), xaAirH2lStKmap(st), valtbl, blocks, "symbol"))) {
		return cn
	} else {
		return nil
	}
}

// Resolve receiver/key facts for a stdlib `get-or` call and lower it with `xa-air-h2l-emit-get-or`.
func xaAirH2lLowerGetOr(cn any, dsts any, args any, attrs any, st any) any {
	kmap := xaAirH2lStKmap(st)
	km := xaAirH2lOpIsKindP(nth(1, args), kmap, "map")
	ks := alOr(
		xaAirH2lOpIsKindP(nth(2, args), kmap, "symbol"),
		func() any {
			return xaAirH2lOpIsKindP(nth(2, args), kmap, "sym")
		},
	)
	return xaAirH2lEmitGetOr(
		cn,
		nth(1, args),
		nth(2, args),
		nth(3, args),
		km,
		ks,
		nth(0, alHead(dsts)),
		attrs,
		st,
	)
}

// Inline f64 math, comparisons & box/unbox
// Map binary f64 runtime builtin names (`rt_b_f64_{add,sub,mul,div}`) to their AIR-L floating-point opcodes.
func xaAirH2lF64BinLop(rtn any) any {
	if alEqual(rtn, "rt_b_f64_add") {
		return "l.fadd"
	} else if alEqual(rtn, "rt_b_f64_sub") {
		return "l.fsub"
	} else if alEqual(rtn, "rt_b_f64_mul") {
		return "l.fmul"
	} else if alEqual(rtn, "rt_b_f64_div") {
		return "l.fdiv"
	} else {
		return nil
	}
}

// Find a contractible product used exactly once, counting edge arguments and terminators too.
func xaAirH2lContractMul(a any, uses any, fn any) any {
	if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(alGet(uses, nth(1, a)), 1)) {
		site := xaAirOptLicmSite(nth(1, a), xaAirFnValtbl(fn), xaAirFnBlocks(fn))
		ins := nth(1, site)
		if (alTruthy(ins) && alEqual(alStr(xaAirInstOp(ins)), "l.fmul")) {
			return xaAirInstArgs(ins)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Replace only add or subtract of a single-use product. FMSUB is c - a*b, never a*b - c.
func xaAirH2lContractInst(ins any, uses any, fn any) any {
	op := alStr(xaAirInstOp(ins))
	if (alEqual(op, "l.fadd") || alEqual(op, "l.fsub")) {
		as := xaAirInstArgs(ins)
		a := alHead(as)
		b := nth(1, as)
		left := func() any { if alEqual(op, "l.fadd") { return xaAirH2lContractMul(a, uses, fn) }; return nil }()
		right := func() any { if alTruthy(left) { return nil }; return xaAirH2lContractMul(b, uses, fn) }()
		mp := func() any { if alTruthy(left) { return left }; return right }()
		if alTruthy(mp) {
			return xaAirMkInst(
				xaAirInstDsts(ins),
				func() any { if alEqual(op, "l.fadd") { return "l.fma" }; return "l.fmsub" }(),
				[]any{nth(0, mp), nth(1, mp), func() any { if alTruthy(left) { return b }; return a }()},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
		} else {
			return ins
		}
	} else {
		return ins
	}
}

// Rewrite arithmetic sites in one block using the original SSA graph and use counts.
func xaAirH2lContractInsts(is any, i int64, n int64, uses any, fn any, acc any) any {
	if (i == n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirH2lContractInsts(
			is,
			alWrap((i + 1)),
			n,
			uses,
			fn,
			alCons(xaAirH2lContractInst(alVecRef(is, i), uses, fn), acc),
		)
	}
}

// Keep CFG and block parameters unchanged while contracting arithmetic sites.
func xaAirH2lContractBlks(bs any, i int64, n int64, uses any, fn any, acc any) any {
	if (i == n) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := alVecRef(bs, i)
		is := xaAirBlkInsts(b)
		return xaAirH2lContractBlks(
			bs,
			alWrap((i + 1)),
			n,
			uses,
			fn,
			alCons(xaAirMkBlk(
				i,
				xaAirBlkName(b),
				xaAirBlkParams(b),
				xaAirH2lContractInsts(is, 0, alLen(is), uses, fn, nil),
				xaAirBlkTerm(b),
				xaAirBlkAttrs(b),
			), acc),
		)
	}
}

// Contract before AIR-L optimization, so the scalar remainder and optimized vector lanes agree.
func xaAirH2lContractFn(fn any) any {
	if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "fp-contract-fast")) {
		bs := xaAirFnBlocks(fn)
		n := alLen(bs)
		uses := xaAirOptCountUsesBlks(bs, 0, n, map[any]any{})
		return xaAirOptRebuildFnBi(fn, xaAirH2lContractBlks(bs, 0, n, uses, fn, nil), xaAirFnBlkidx(fn))
	} else {
		return fn
	}
}

// A typed FMA call can inline without changing runtime coercions or type errors.
func xaAirH2lFmaInlineP(cname any, args any, orig any, kmap any) any {
	return alAnd(
		(alEqual(cname, "rt_b_f64_fma") || alEqual(cname, "rt_b_f32_fma")),
		func() any {
			return alAnd(
				(xaListLen(args) == 4),
				func() any {
					return xaAirH2lFmaKnownP(alTail(args), alTail(orig), kmap)
				},
			)
		},
	)
}

// Check both the original and substituted names for the f64 proofs used by the raw FMA path.
func xaAirH2lFmaKnownP(args any, orig any, kmap any) any {
	return alOr(
		(args == nil),
		func() any {
			return alAnd(
				alOr(
					xaAirH2lOpIsKindP(alHead(orig), kmap, "f64"),
					func() any {
						return xaAirH2lOpIsKindP(alHead(args), kmap, "f64")
					},
				),
				func() any {
					return xaAirH2lFmaKnownP(alTail(args), alTail(orig), kmap)
				},
			)
		},
	)
}

// Let each proven float input reach an inline FMA unboxed where its raw definition dominates.
func xaAirH2lMarkFmaArgs(args any, orig any, b any, defBlk any, kmap any, pbox any, mustBox any) any {
	if (args == nil) {
		return mustBox
	} else {
		return xaAirH2lMarkFmaArgs(
			alTail(args),
			alTail(orig),
			b,
			defBlk,
			kmap,
			pbox,
			xaAirH2lMarkF64Arg(alHead(args), alHead(orig), b, nil, nil, nil, defBlk, kmap, pbox, mustBox),
		)
	}
}

// Map f64 comparison runtime builtin names (`rt_b_f64_{lt,gt,eq}`) to ordered `l.fcmp` predicates
// (`olt`/`ogt`/`oeq`).
func xaAirH2lF64CmpPred(rtn any) any {
	if alEqual(rtn, "rt_b_f64_lt") {
		return "olt"
	} else if alEqual(rtn, "rt_b_f64_gt") {
		return "ogt"
	} else if alEqual(rtn, "rt_b_f64_eq") {
		return "oeq"
	} else {
		return nil
	}
}

// Look up whether a boxed `val` operand has an already-live unboxed `f64` SSA register in the current
// block's `f64-unbox-map`.
func xaAirH2lLookupUnboxedF64(xOp any, st any) any {
	if alEq(xaAirVOpTag(xOp), alSym("var")) {
		return xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStF64map(st))
	} else {
		return nil
	}
}

// Obtain an unboxed `f64` SSA value by reusing `f64-unbox-map`, directly loading offset 3 if known-f64,
// or checking tag 5 / subtag 216 before loading.
func xaAirH2lUnboxF64Chk(xOp any, knownF64 any, failBlk any, src any, st any) any {
	uv := xaAirH2lLookupUnboxedF64(xOp, st)
	if (!(uv == nil)) {
		return alCons(uv, st)
	} else if alTruthy(knownF64) {
		return xaAirH2lEmitFresh(
			"f64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "f64"}, xOp, []any{alSym("imm-i"), 3}},
			st,
		)
	} else {
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
		tgr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		i5r := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 5}},
			alTail(tgr),
		)
		brh := xaAirH2lFreshBlk(alTail(i5r))
		hblk := alHead(brh)
		bro := xaAirH2lFreshBlk(alTail(brh))
		oblk := alHead(bro)
		st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i5r), hblk, nil, failBlk, nil, src), alTail(bro))
		st2 := xaAirH2lOpenBlk(hblk, nil, nil, st1)
		hdrr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), -5}},
			st2,
		)
		subr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 248}},
			alTail(hdrr),
		)
		isr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 216}},
			alTail(subr),
		)
		__th_1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(isr), oblk, nil, failBlk, nil, src), alTail(isr))
		__th_2 := xaAirH2lOpenBlk(oblk, nil, nil, __th_1)
		return xaAirH2lEmitFresh(
			"f64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "f64"}, xOp, []any{alSym("imm-i"), 3}},
			__th_2,
		)
	}
}

// Box an `f64` SSA value into a 16-byte tag-5/header-4312 heap object, recording it in `f64-unbox-map`
// and skipping allocation when in `elide-box-set`.
func xaAirH2lBoxF64To(fvar any, dst any, facts any, attrs any, st any) any {
	if (dst == nil) {
		pr := xaAirH2lEmitFresh(
			"ptr",
			"l.alloc",
			[]any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}},
			st,
		)
		p := alHead(pr)
		st1 := xaAirH2lEmit(
			nil,
			"l.store",
			[]any{
				[]any{alSym("imm-type"), "f64"},
				[]any{alSym("var"), p},
				[]any{alSym("imm-i"), 8},
				[]any{alSym("var"), fvar},
			},
			nil,
			alTail(pr),
		)
		return xaAirH2lEmitFresh("val", "l.tag", []any{[]any{alSym("var"), p}, []any{alSym("imm-i"), 5}}, st1)
	} else {
		stRec := xaAirH2lStSetF64map(st, xaSbPut(dst, fvar, xaAirH2lStF64map(st)))
		if alTruthy(xaSbHasP(dst, xaAirH2lStElidebox(stRec))) {
			return alCons(dst, stRec)
		} else {
			pr := xaAirH2lEmitFresh(
				"ptr",
				"l.alloc",
				[]any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}},
				stRec,
			)
			p := alHead(pr)
			st1 := xaAirH2lEmit(
				nil,
				"l.store",
				[]any{
					[]any{alSym("imm-type"), "f64"},
					[]any{alSym("var"), p},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("var"), fvar},
				},
				nil,
				alTail(pr),
			)
			return alCons(dst, xaAirH2lEmitFacts(
				[]any{[]any{dst, "val"}},
				"l.tag",
				[]any{[]any{alSym("var"), p}, []any{alSym("imm-i"), 5}},
				facts,
				attrs,
				st1,
			))
		}
	}
}

// Lower `(f64 x)` on a known fixnum via `l.cvt.f64.i64` followed by (potentially elided) f64 boxing.
func xaAirH2lEmitF64FromFix(xOp any, aConst any, dst any, facts any, attrs any, st any) any {
	fr := func() any {
		if (!(aConst == nil)) {
			return xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", []any{[]any{alSym("imm-i"), alTail(aConst)}}, st)
		} else {
			wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
			sr := xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
				alTail(wr),
			)
			return xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", []any{[]any{alSym("var"), alHead(sr)}}, alTail(sr))
		}
	}()
	return alTail(xaAirH2lBoxF64To(alHead(fr), dst, facts, attrs, alTail(fr)))
}

// Selects the `f64->int` (`rt_b_f64_to_int`) and `int` (`rt_b_int`) sites the H-to-L lowering may take inline (one
// tagged operand and a destination). The box-elision scan applies the same test, so such a site reads its operand
// from `f64-unbox-map` when the producer's box was elided (`int` inlines only a proven or unboxed f64 operand).
func xaAirH2lF2iP(cname any, args any, valtbl any, dst any) any {
	return ((alEqual(cname, "rt_b_f64_to_int") || alEqual(cname, "rt_b_int")) &&
		(xaListLen(args) == 2) &&
		(!(dst == nil)) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val"))
}

// Lowers `(f64->int x)` (or `(int x)` on an f64) inline with no allocation: the unboxed f64 (an elided box's value,
// a proven f64's payload or a checked box) truncated by `l.cvt.i64.f64` and tagged in place when it round-trips the
// 3-bit tag shift (|x| < 2^60; NaN, infinities and |x| >= 2^63 truncate to INT64_MIN, which never does). Anything
// else joins from a cold `rtn` call on the original operand or a re-box of an elided one, so a BigInt from 2^60 up,
// the range error and a non-f64 operand stay exactly the runtime's.
func xaAirH2lEmitF64ToInt(rtn any, xOp any, kf any, dst any, st any) any {
	uv := xaAirH2lLookupUnboxedF64(xOp, st)
	src := xaAirH2lStSrc(st)
	brs := xaAirH2lFreshBlk(st)
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	fr := xaAirH2lUnboxF64Chk(xOp, kf, sblk, src, alTail(brj))
	ir := xaAirH2lEmitFresh("i64", "l.cvt.i64.f64", []any{[]any{alSym("var"), alHead(fr)}}, alTail(fr))
	shr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), alHead(ir)}, []any{alSym("imm-i"), 3}},
		alTail(ir),
	)
	bkr := xaAirH2lEmitFresh(
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(shr)}, []any{alSym("imm-i"), 3}},
		alTail(shr),
	)
	st1 := xaAirH2lWordGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(bkr)}, []any{alSym("var"), alHead(ir)}},
		sblk,
		src,
		alTail(bkr),
	)
	wr := xaAirH2lEmitFreshAttrs(
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), alHead(shr)}},
		[]any{[]any{"tag0", true}},
		st1,
	)
	st2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(wr)}, src), alTail(wr))
	st3 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st2)
	ar := func() any {
		if (uv == nil) {
			return alCons(xOp, st3)
		} else {
			bx := xaAirH2lBoxF64To(uv, nil, nil, nil, st3)
			return alCons([]any{alSym("var"), alHead(bx)}, alTail(bx))
		}
	}()
	cr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, alHead(ar)}, alTail(ar))
	st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st4)
}

// Lower `(f64 x)` on a value proven non-string (`int`, `bigint`, `f64`, `number`, etc.) via inline fixnum
// conversion + cold `rt_b_f64_i64` (preserving `eq` on existing `f64` boxes with zero string-parser pull-in),
// delegating to unboxed lowering when `elidebox` hits.
func xaAirH2lEmitF64Num(numOp any, dst any, facts any, attrs any, st any) any {
	if ((!(dst == nil)) && alTruthy(xaSbHasP(dst, xaAirH2lStElidebox(st)))) {
		return xaAirH2lEmitF64DynUnboxedEx(numOp, dst, true, st)
	} else {
		src := xaAirH2lStSrc(st)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{numOp}, st)
		w := alHead(wr)
		tgr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		ifr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 0}},
			alTail(tgr),
		)
		brf := xaAirH2lFreshBlk(alTail(ifr))
		fblk := alHead(brf)
		brs := xaAirH2lFreshBlk(alTail(brf))
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		rvr := func() any { if (dst == nil) { return xaAirH2lFreshVal(alTail(brj)) }; return alCons(dst, alTail(brj)) }()
		r_dst := alHead(rvr)
		st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), fblk, nil, sblk, nil, src), alTail(rvr))
		st2 := xaAirH2lOpenBlk(fblk, nil, nil, st1)
		sr := xaAirH2lEmitFresh("i64", "l.sar", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 3}}, st2)
		cvr := xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", []any{[]any{alSym("var"), alHead(sr)}}, alTail(sr))
		bxr := xaAirH2lBoxF64To(alHead(cvr), nil, nil, nil, alTail(cvr))
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(bxr)}, src), alTail(bxr))
		st4 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st3)
		cr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), "rt_b_f64_i64"}, numOp}, st4)
		st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{r_dst, "val", nil}}, nil, st5)
	}
}

// Lower an elided-box `(f64 x)` on a dynamic value directly into an unboxed `f64` join value (inline
// fixnum convert or cold `rt_f64_from_i64_u` when `num-only-p`, else cold `rt_b_f64` + `rt_f64_unbox`).
func xaAirH2lEmitF64DynUnboxedEx(numOp any, dst any, numOnlyP any, st any) any {
	src := xaAirH2lStSrc(st)
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{numOp}, st)
	w := alHead(wr)
	tgr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	ifr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 0}},
		alTail(tgr),
	)
	brf := xaAirH2lFreshBlk(alTail(ifr))
	fblk := alHead(brf)
	brs := xaAirH2lFreshBlk(alTail(brf))
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	fvr := xaAirH2lFreshVal(alTail(brj))
	f_res := alHead(fvr)
	st1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), fblk, nil, sblk, nil, src), alTail(fvr))
	st2 := xaAirH2lOpenBlk(fblk, nil, nil, st1)
	sr := xaAirH2lEmitFresh("i64", "l.sar", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 3}}, st2)
	cvr := xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", []any{[]any{alSym("var"), alHead(sr)}}, alTail(sr))
	st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cvr)}, src), alTail(cvr))
	st4 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st3)
	uvr := func() any {
		if alTruthy(numOnlyP) {
			return xaAirH2lEmitFresh(
				"f64",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_f64_from_i64_u"}, numOp},
				st4,
			)
		} else {
			bvr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), "rt_b_f64"}, numOp}, st4)
			return xaAirH2lEmitFresh(
				"f64",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_f64_unbox"}, []any{alSym("var"), alHead(bvr)}},
				alTail(bvr),
			)
		}
	}()
	st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(uvr)}, src), alTail(uvr))
	st6 := xaAirH2lOpenBlk(jblk, []any{[]any{f_res, "f64", nil}}, nil, st5)
	return xaAirH2lStSetF64map(st6, xaSbPut(dst, f_res, xaAirH2lStF64map(st6)))
}

// Legacy wrapper for `xa-air-h2l-emit-f64-dyn-unboxed-ex` using general `rt_b_f64`.
func xaAirH2lEmitF64DynUnboxed(numOp any, dst any, st any) any {
	return xaAirH2lEmitF64DynUnboxedEx(numOp, dst, nil, st)
}

// True when `call.rt` target `rtn` always produces an integer or f64 value (never a string), so `(f64 x)` can use
// `rt_b_f64_i64` / `rt_f64_from_i64_u` without pulling `rt_f64_parse_str` into the binary.
// local
func xaAirH2lRtNumRetP(rtn any) any {
	return alOr(
		alEqual(rtn, "rt_add2"),
		func() any {
			return alOr(
				alEqual(rtn, "rt_sub2"),
				func() any {
					return alOr(
						alEqual(rtn, "rt_mul2"),
						func() any {
							return alOr(
								alEqual(rtn, "rt_div2"),
								func() any {
									return alOr(
										alEqual(rtn, "rt_mod2"),
										func() any {
											return alOr(
												alEqual(rtn, "rt_neg"),
												func() any {
													return alOr(
														alEqual(rtn, "rt_i64_to_val"),
														func() any {
															return alOr(
																alEqual(rtn, "rt_u64_to_val"),
																func() any {
																	return alOr(
																		alEqual(rtn, "rt_w1d_i64_to_val"),
																		func() any {
																			return alOr(
																				alEqual(rtn, "rt_w1d_u64_to_val"),
																				func() any {
																					return alOr(
																						alEqual(rtn, "rt_b_i64_vec_ref"),
																						func() any {
																							return alOr(
																								alEqual(rtn, "rt_b_i32_vec_ref"),
																								func() any {
																									return alOr(
																										alEqual(rtn, "rt_b_u8_vec_ref"),
																										func() any {
																											return alOr(
																												alEqual(rtn, "rt_b_f64_vec_ref"),
																												func() any {
																													return alOr(
																														alEqual(rtn, "rt_b_f32_vec_ref"),
																														func() any {
																															return alOr(
																																alEqual(rtn, "rt_b_int"),
																																func() any {
																																	return alOr(
																																		alEqual(rtn, "rt_b_f64_to_int"),
																																		func() any {
																																			return alOr(
																																				alEqual(rtn, "rt_b_f64"),
																																				func() any {
																																					return alOr(
																																						alEqual(rtn, "rt_b_f64_i64"),
																																						func() any {
																																							return alOr(
																																								alEqual(rtn, "rt_b_f64_add"),
																																								func() any {
																																									return alOr(
																																										alEqual(rtn, "rt_b_f64_sub"),
																																										func() any {
																																											return alOr(
																																												alEqual(rtn, "rt_b_f64_mul"),
																																												func() any {
																																													return alOr(
																																														alEqual(rtn, "rt_b_f64_div"),
																																														func() any {
																																															return alOr(
																																																alEqual(rtn, "rt_b_f64_sqrt"),
																																																func() any {
																																																	return alOr(
																																																		alEqual(rtn, "rt_b_f64_floor"),
																																																		func() any {
																																																			return alOr(
																																																				alEqual(rtn, "rt_b_f64_ceil"),
																																																				func() any {
																																																					return alOr(
																																																						alEqual(rtn, "rt_b_f64_trunc"),
																																																						func() any {
																																																							return alOr(
																																																								alEqual(rtn, "rt_b_f64_vec_sum"),
																																																								func() any {
																																																									return alOr(
																																																										alEqual(rtn, "rt_b_f64_vec_dot"),
																																																										func() any {
																																																											return alOr(
																																																												alEqual(rtn, "rt_b_i64_vec_sum"),
																																																												func() any {
																																																													return alOr(
																																																														alEqual(rtn, "rt_b_i32_vec_sum"),
																																																														func() any {
																																																															return alOr(
																																																																alEqual(rtn, "rt_b_u8_vec_sum"),
																																																																func() any {
																																																																	return alOr(
																																																																		alEqual(rtn, "rt_b_bytes_byte"),
																																																																		func() any {
																																																																			return alOr(
																																																																				alEqual(rtn, "rt_b_bytes_u16_at"),
																																																																				func() any {
																																																																					return alOr(
																																																																						alEqual(rtn, "rt_b_bytes_u32_at"),
																																																																						func() any {
																																																																							return alOr(
																																																																								alEqual(rtn, "rt_b_bytes_u56_at"),
																																																																								func() any {
																																																																									return alOr(
																																																																										alEqual(rtn, "rt_b_bytes_u64_at"),
																																																																										func() any {
																																																																											return alOr(
																																																																												alEqual(rtn, "rt_b_bytes_i64_at"),
																																																																												func() any {
																																																																													return alOr(
																																																																														alEqual(rtn, "rt_b_length"),
																																																																														func() any {
																																																																															return alOr(
																																																																																alEqual(rtn, "rt_b_len"),
																																																																																func() any {
																																																																																	return alOr(
																																																																																		alEqual(rtn, "rt_b_string_length"),
																																																																																		func() any {
																																																																																			return alOr(
																																																																																				alEqual(rtn, "rt_b_vec_len"),
																																																																																				func() any {
																																																																																					return alOr(
																																																																																						alEqual(rtn, "rt_b_map_len"),
																																																																																						func() any {
																																																																																							return alOr(
																																																																																								alEqual(rtn, "rt_b_slice_len"),
																																																																																								func() any {
																																																																																									return alOr(
																																																																																										alEqual(rtn, "rt_b_char_code"),
																																																																																										func() any {
																																																																																											return alOr(
																																																																																												alEqual(rtn, "rt_b_char_code_at"),
																																																																																												func() any {
																																																																																													return alOr(
																																																																																														alEqual(rtn, "rt_b_i64_popcnt"),
																																																																																														func() any {
																																																																																															return alOr(
																																																																																																alEqual(rtn, "rt_b_i64_ctz"),
																																																																																																func() any {
																																																																																																	return alOr(
																																																																																																		alEqual(rtn, "rt_b_i64_clz"),
																																																																																																		func() any {
																																																																																																			return alOr(stringEqAt(rtn, 0, "rt_b_fx"), func() any { return stringEqAt(rtn, 0, "rt_b_u64") })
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

// Check whether every incoming edge argument at parameter index `pos` of block `bname` is numeric (`xa-air-h2l-op-is-num-p`).
// local
func xaAirH2lPhiEdgesNumP(ops any, bname any, pos any, valtbl any, blocks any, kmap any, fuel any, seenAny any) any {
	if (ops == nil) {
		return seenAny
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) && alEqual(xaAirVOpArg1(alHead(ops)), bname)) {
		ea := xaAirVOpArg2(alHead(ops))
		if ((pos < xaListLen(ea)) && alTruthy(xaAirH2lOpIsNumP(nth(pos, ea), valtbl, blocks, kmap, fuel))) {
			return xaAirH2lPhiEdgesNumP(alTail(ops), bname, pos, valtbl, blocks, kmap, fuel, true)
		} else {
			return alSym("fail")
		}
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) {
		return xaAirH2lPhiEdgesNumP(
			alCons(nth(2, alHead(ops)), alTail(ops)),
			bname,
			pos,
			valtbl,
			blocks,
			kmap,
			fuel,
			seenAny,
		)
	} else {
		return xaAirH2lPhiEdgesNumP(alTail(ops), bname, pos, valtbl, blocks, kmap, fuel, seenAny)
	}
}

// Scan blocks `b..nb-1` checking that every incoming edge to block `bname` passes a numeric arg at `pos`.
// local
func xaAirH2lPhiBlksNumP(blocks any, b any, nb any, bname any, pos any, valtbl any, kmap any, fuel any, seenAny any) any {
	if (b >= nb) {
		return seenAny
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		r := func() any { if (tm == nil) { return seenAny }; return xaAirH2lPhiEdgesNumP(xaAirTermArgs(tm), bname, pos, valtbl, blocks, kmap, fuel, seenAny) }()
		if alEq(r, alSym("fail")) {
			return nil
		} else {
			return xaAirH2lPhiBlksNumP(blocks, alWrap((b + 1)), nb, bname, pos, valtbl, kmap, fuel, r)
		}
	}
}

// Return 0-based index of parameter `vn` in `bparams`, or -1 if absent.
// local
func xaAirH2lBparamPos(bparams any, vn any, i any) any {
	if (bparams == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(bparams)), vn) {
		return i
	} else {
		return xaAirH2lBparamPos(alTail(bparams), vn, alWrap((i + 1)))
	}
}

// True when AIR-H operand `opnd` is statically guaranteed to be an integer or f64 (never a string).
// local
func xaAirH2lOpIsNumP(opnd any, valtbl any, blocks any, kmap any, fuel any) any {
	tg := xaAirVOpTag(opnd)
	if (alEq(tg, alSym("imm-i")) || alEq(tg, alSym("imm-f"))) {
		return true
	} else if (!(alEq(tg, alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(opnd)
		km := func() any { if (kmap == nil) { return nil }; return alGet(kmap, vn) }()
		ve := xaAirVValEntry(vn, valtbl)
		if (alEqual(km, "fix") || alEqual(km, "f64") || alEqual(km, "bigint")) {
			return true
		} else if (ve == nil) {
			return nil
		} else if alTruthy(func() any {
			kk := xaAirH2lOpKnownKind(opnd, kmap, valtbl, blocks)
			return alOr(
				alEqual(kk, "fix"),
				func() any {
					return alOr(
						alEqual(kk, "f64"),
						func() any {
							return alOr(alEqual(kk, "bigint"), func() any { return xaAirVHasFactP(nth(2, ve), "fix") })
						},
					)
				},
			)
		}()) {
			return true
		} else if (numberp(nth(3, ve)) &&
			(nth(3, ve) >= 0) &&
			numberp(nth(4, ve)) &&
			(nth(4, ve) >= 0) &&
			(!(blocks == nil)) &&
			(nth(3, ve) < alLen(blocks))) {
			ins := alVecRef(xaAirBlkInsts(alVecRef(blocks, nth(3, ve))), nth(4, ve))
			op := alStr(xaAirInstOp(ins))
			ias := xaAirInstArgs(ins)
			if (alEqual(op, "h.add") ||
				alEqual(op, "h.sub") ||
				alEqual(op, "h.mul") ||
				alEqual(op, "h.div") ||
				alEqual(op, "h.mod") ||
				alEqual(op, "h.f64.box") ||
				alEqual(op, "l.fix.word") ||
				alTruthy(stringEqAt(op, 0, "h.fx."))) {
				return true
			} else if (alEqual(op, "h.const") &&
				pairp(ias) &&
				(alEq(xaAirVOpTag(alHead(ias)), alSym("imm-i")) ||
					alEq(xaAirVOpTag(alHead(ias)), alSym("imm-f")))) {
				return true
			} else if (alEqual(op, "call.rt") && pairp(ias) && alEq(xaAirVOpTag(alHead(ias)), alSym("imm-sym"))) {
				return xaAirH2lRtNumRetP(alStr(xaAirVOpArg1(alHead(ias))))
			} else if (alEqual(op, "l.select") && (fuel > 0) && (xaListLen(ias) == 3)) {
				return xaAirH2lSelectNumP(nth(1, ias), nth(2, ias), valtbl, blocks, kmap, alWrap((fuel - 1)))
			} else if ((alEqual(op, "h.refine") || alEqual(op, "h.check")) && (fuel > 0) && pairp(ias)) {
				return xaAirH2lOpIsNumP(
					func() any { if alEqual(op, "h.check") { return nth(1, ias) }; return nth(0, ias) }(),
					valtbl,
					blocks,
					kmap,
					alWrap((fuel - 1)),
				)
			} else {
				return nil
			}
		} else if ((fuel > 0) &&
			numberp(nth(3, ve)) &&
			(nth(3, ve) > 0) &&
			(nth(4, ve) < 0) &&
			(!(blocks == nil)) &&
			(nth(3, ve) < alLen(blocks))) {
			blk := alVecRef(blocks, nth(3, ve))
			pos := xaAirH2lBparamPos(xaAirBlkParams(blk), vn, 0)
			return alAnd(
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))),
				func() any {
					return alAnd(
						(pos >= 0),
						func() any {
							return xaAirH2lPhiBlksNumP(
								blocks,
								0,
								alLen(blocks),
								xaAirBlkName(blk),
								pos,
								valtbl,
								kmap,
								alWrap((fuel - 1)),
								nil,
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

// Non-self-recursive helper checking both arms of `l.select` are numeric (keeps `xa-air-h2l-op-is-num-p` Stage-0 tail-only).
// local
func xaAirH2lSelectNumP(a any, b any, valtbl any, blocks any, kmap any, fuel any) any {
	return alAnd(
		xaAirH2lOpIsNumP(a, valtbl, blocks, kmap, fuel),
		func() any {
			return xaAirH2lOpIsNumP(b, valtbl, blocks, kmap, fuel)
		},
	)
}

// Lower `rt_b_f64_{add,sub,mul,div}` into inline unbox + `l.fadd/fsub/fmul/fdiv` + box (eliding
// guards/boxing when proven safe), with cold runtime fallback.
func xaAirH2lEmitF64Bin(lop any, rtn any, aOp any, bOp any, ka any, kb any, dst any, facts any, attrs any, st any) any {
	ka1 := alOr(ka, func() any { return (!(xaAirH2lLookupUnboxedF64(aOp, st) == nil)) })
	kb1 := alOr(kb, func() any { return (!(xaAirH2lLookupUnboxedF64(bOp, st) == nil)) })
	if (alTruthy(ka1) && alTruthy(kb1)) {
		src := xaAirH2lStSrc(st)
		ar := xaAirH2lUnboxF64Chk(aOp, true, nil, src, st)
		br := xaAirH2lUnboxF64Chk(bOp, true, nil, src, alTail(ar))
		vr := xaAirH2lEmitFresh(
			"f64",
			lop,
			[]any{[]any{alSym("var"), alHead(ar)}, []any{alSym("var"), alHead(br)}},
			alTail(br),
		)
		return alTail(xaAirH2lBoxF64To(alHead(vr), dst, facts, attrs, alTail(vr)))
	} else {
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		ar := xaAirH2lUnboxF64Chk(aOp, ka1, sblk, src, alTail(brj))
		br := xaAirH2lUnboxF64Chk(bOp, kb1, sblk, src, alTail(ar))
		vr := xaAirH2lEmitFresh(
			"f64",
			lop,
			[]any{[]any{alSym("var"), alHead(ar)}, []any{alSym("var"), alHead(br)}},
			alTail(br),
		)
		bxr := xaAirH2lBoxF64To(alHead(vr), nil, nil, nil, alTail(vr))
		st1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(bxr)}, src), alTail(bxr))
		st2 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st1)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, aOp, bOp}, st2)
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st3)
	}
}

// Map unary boxed f64 runtime builtin name to its AIR-L opcode, or nil.
func xaAirH2lF64UnLop(rtn any) any {
	if alEqual(rtn, "rt_b_f64_sqrt") {
		return "l.fsqrt"
	} else if alEqual(rtn, "rt_b_f64_floor") {
		return "l.ffloor"
	} else if alEqual(rtn, "rt_b_f64_ceil") {
		return "l.fceil"
	} else if alEqual(rtn, "rt_b_f64_trunc") {
		return "l.ftrunc"
	} else {
		return nil
	}
}

// Lower unary f64 builtins (`rt_b_f64_{sqrt,floor,ceil,trunc}`) into inline unbox + AIR-L op + box with fallback.
func xaAirH2lEmitF64Unop(lop any, rtn any, aOp any, ka any, dst any, facts any, attrs any, st any) any {
	ka1 := alOr(ka, func() any { return (!(xaAirH2lLookupUnboxedF64(aOp, st) == nil)) })
	if alTruthy(ka1) {
		ar := xaAirH2lUnboxF64Chk(aOp, true, nil, xaAirH2lStSrc(st), st)
		vr := xaAirH2lEmitFresh("f64", lop, []any{[]any{alSym("var"), alHead(ar)}}, alTail(ar))
		return alTail(xaAirH2lBoxF64To(alHead(vr), dst, facts, attrs, alTail(vr)))
	} else {
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		ar := xaAirH2lUnboxF64Chk(aOp, nil, sblk, src, alTail(brj))
		vr := xaAirH2lEmitFresh("f64", lop, []any{[]any{alSym("var"), alHead(ar)}}, alTail(ar))
		bxr := xaAirH2lBoxF64To(alHead(vr), nil, nil, nil, alTail(vr))
		st1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(bxr)}, src), alTail(bxr))
		st2 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st1)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, aOp}, st2)
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st3)
	}
}

// Lower `rt_b_f64_{lt,gt,eq}` into inline unbox + `l.fcmp` + `l.select` of `t`/`nil`, with cold runtime
// fallback on non-f64 inputs.
func xaAirH2lEmitF64Cmp(pred any, rtn any, aOp any, bOp any, ka any, kb any, dst any, st any) any {
	ka1 := alOr(ka, func() any { return (!(xaAirH2lLookupUnboxedF64(aOp, st) == nil)) })
	kb1 := alOr(kb, func() any { return (!(xaAirH2lLookupUnboxedF64(bOp, st) == nil)) })
	if (alTruthy(ka1) && alTruthy(kb1)) {
		src := xaAirH2lStSrc(st)
		ar := xaAirH2lUnboxF64Chk(aOp, true, nil, src, st)
		br := xaAirH2lUnboxF64Chk(bOp, true, nil, src, alTail(ar))
		cr := xaAirH2lEmitFresh(
			"b1",
			"l.fcmp",
			[]any{
				[]any{alSym("imm-sym"), pred},
				[]any{alSym("var"), alHead(ar)},
				[]any{alSym("var"), alHead(br)},
			},
			alTail(br),
		)
		tvr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-t")}}, alTail(cr))
		nvr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, alTail(tvr))
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.select",
			[]any{
				[]any{alSym("var"), alHead(cr)},
				[]any{alSym("var"), alHead(tvr)},
				[]any{alSym("var"), alHead(nvr)},
			},
			nil,
			alTail(nvr),
		)
	} else {
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		ar := xaAirH2lUnboxF64Chk(aOp, ka1, sblk, src, alTail(brj))
		br := xaAirH2lUnboxF64Chk(bOp, kb1, sblk, src, alTail(ar))
		cr := xaAirH2lEmitFresh(
			"b1",
			"l.fcmp",
			[]any{
				[]any{alSym("imm-sym"), pred},
				[]any{alSym("var"), alHead(ar)},
				[]any{alSym("var"), alHead(br)},
			},
			alTail(br),
		)
		tvr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-t")}}, alTail(cr))
		nvr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, alTail(tvr))
		selr := xaAirH2lEmitFresh(
			"val",
			"l.select",
			[]any{
				[]any{alSym("var"), alHead(cr)},
				[]any{alSym("var"), alHead(tvr)},
				[]any{alSym("var"), alHead(nvr)},
			},
			alTail(nvr),
		)
		st1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(selr)}, src), alTail(selr))
		st2 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st1)
		svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), rtn}, aOp, bOp}, st2)
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st3)
	}
}

// Lower `h.f64.unbox` by forwarding a cached unboxed `f64`, loading offset 3 for known f64, or guarding
// with cold `rt_f64_unbox` fallback.
func xaAirH2lEmitF64Unbox(xOp any, knownF64 any, dst any, st any) any {
	uv := xaAirH2lLookupUnboxedF64(xOp, st)
	if ((!(uv == nil)) && (!(dst == nil)) && alTruthy(xaSbHasP(dst, xaAirH2lStLocalf(st)))) {
		return xaAirH2lStSetSubst(st, xaSbPut(dst, uv, xaAirH2lStSubst(st)))
	} else if (!(uv == nil)) {
		return xaAirH2lEmitDst(
			dst,
			"f64",
			"l.fsub",
			[]any{[]any{alSym("var"), uv}, []any{alSym("imm-f"), "0.0"}},
			nil,
			st,
		)
	} else if alTruthy(knownF64) {
		return xaAirH2lEmitDst(
			dst,
			"f64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "f64"}, xOp, []any{alSym("imm-i"), 3}},
			nil,
			st,
		)
	} else {
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		fr := xaAirH2lUnboxF64Chk(xOp, nil, sblk, src, alTail(brj))
		st1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fr)}, src), alTail(fr))
		st2 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st1)
		svr := xaAirH2lEmitFresh("f64", "call.rt", []any{[]any{alSym("imm-sym"), "rt_f64_unbox"}, xOp}, st2)
		st3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "f64", nil}}, nil, st3)
	}
}

// Re-box an `i64` index operand back to `val` before lowering container ops (`h.vec.ref`/`set`,
// `h.str.byte`) to runtime fallback calls.
func xaAirH2lBoxI64IdxOp(op any, args any, valtbl any, st any) any {
	if ((alEqual(op, "h.vec.ref") ||
			alEqual(op, "h.vec.set") ||
			alEqual(op, "h.vec.set.reuse") ||
			alEqual(op, "h.str.byte")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "i64")) {
		br := xaAirH2lBoxI64Idx(nth(1, args), st)
		vop := alHead(br)
		nargs := func() any { if pairp(alTail(alTail(args))) { return alCons(nth(0, args), alCons(vop, alTail(alTail(args)))) }; return []any{nth(0, args), vop} }()
		return alCons(nargs, alTail(br))
	} else {
		return alCons(args, st)
	}
}

// Ensure FBIP in-place reuse ops (`*.reuse`) retain a `("reuse" t)` attribute when lowered to `call.rt`.
func xaAirH2lReuseAttrs(op any, attrs any) any {
	if ((alEqual(op, "h.vec.set.reuse") || alEqual(op, "h.map.put.reuse") || alEqual(op, "h.rev.reuse")) &&
		(xaAirVGetAttr(attrs, "reuse") == nil) &&
		(!(alTruthy(xaAirVInListP("reuse", attrs))))) {
		return alCons([]any{"reuse", true}, attrs)
	} else {
		return attrs
	}
}

// Extract a compile-time non-negative index within `[0, max-k]` from an `i64` immediate or constant
// fixnum for direct-offset loads.
func xaAirH2lConstNonnegIdx(idxOp any, isI64 any, bConst any, maxK any) any {
	if alTruthy(isI64) {
		if alEq(xaAirVOpTag(idxOp), alSym("imm-i")) {
			k := xaAirVOpArg1(idxOp)
			if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= maxK)) {
				return k
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if ((!(bConst == nil)) && (alTail(bConst) >= 0) && (alTail(bConst) <= maxK)) {
		return alTail(bConst)
	} else {
		return nil
	}
}

// Lower `rt_b_f64_to_str` to `rt_f64_to_str_raw` when the input is an unboxed/known f64 or known fixnum,
// avoiding intermediate boxing.
func xaAirH2lEmitF64ToStr(ins any, args any, origArgs any, dsts any, facts any, attrs any, kmap any, kfix1 any, bConst any, src any, st any) any {
	a0 := nth(1, args)
	oa0 := func() any { if (pairp(origArgs) && pairp(alTail(origArgs))) { return nth(1, origArgs) }; return a0 }()
	uv := xaAirH2lLookupUnboxedF64(a0, st)
	kf := alOr(
		xaAirH2lOpIsKindP(oa0, kmap, "f64"),
		func() any {
			return xaAirH2lOpIsKindP(a0, kmap, "f64")
		},
	)
	if (!(uv == nil)) {
		return xaAirH2lEmitFacts(
			dsts,
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_f64_to_str_raw"}, []any{alSym("var"), uv}},
			facts,
			attrs,
			st,
		)
	} else if alTruthy(kf) {
		fr := xaAirH2lEmitFresh(
			"f64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "f64"}, a0, []any{alSym("imm-i"), 3}},
			st,
		)
		return xaAirH2lEmitFacts(
			dsts,
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_f64_to_str_raw"}, []any{alSym("var"), alHead(fr)}},
			facts,
			attrs,
			alTail(fr),
		)
	} else if alTruthy(kfix1) {
		fr := func() any {
			if (!(bConst == nil)) {
				return xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", []any{[]any{alSym("imm-i"), alTail(bConst)}}, st)
			} else {
				wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{a0}, st)
				sr := xaAirH2lEmitFresh(
					"i64",
					"l.sar",
					[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
					alTail(wr),
				)
				return xaAirH2lEmitFresh("f64", "l.cvt.f64.i64", []any{[]any{alSym("var"), alHead(sr)}}, alTail(sr))
			}
		}()
		return xaAirH2lEmitFacts(
			dsts,
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_f64_to_str_raw"}, []any{alSym("var"), alHead(fr)}},
			facts,
			attrs,
			alTail(fr),
		)
	} else {
		return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st)
	}
}

// True when the H->L kind map proves variable `x-op` is an `f64` or a fixnum, the exact kinds a `h.check` of that kind
// tests (its result is already substituted by its source): the same map licenses every consumer's unchecked fast path,
// and an inlined `f64` helper's parameter guard on a typed-vector element read is the case AIR-H facts cannot see.
func xaAirH2lCheckKnownP(kind any, xOp any, kmap any) any {
	return (alEq(xaAirVOpTag(xOp), alSym("var")) &&
		(alEqual(kind, "f64") || alEqual(kind, "fix")) &&
		alEqual(xaSbGetVal(xaAirVOpArg1(xOp), kmap), kind))
}

// Dispatch one AIR-H instruction via O(1) flat-vector field reads; forward unchanged instructions verbatim.
func xaAirH2lInst(ins any, valtbl any, blocks any, st any) any {
	isv := vecp(ins)
	dsts := func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }()
	op0 := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	src := func() any { if alTruthy(isv) { return alVecRef(ins, 5) }; return xaAirInstSrc(ins) }()
	c0st := alVecRef(st, 5)
	st0 := func() any { if alEq(alVecRef(c0st, 3), src) { return st }; return xaAirH2lStSetSrc(st, src) }()
	vs := xaAirH2lStVs(st0)
	action := func() any { if (vs == nil) { return nil }; return xaAirH2lVsAction(dsts, vs) }()
	if alEq(action, alSym("skip")) {
		return st0
	} else if (!(action == nil)) {
		return xaAirH2lEmitDst(
			alHead(alHead(dsts)),
			"b1",
			"l.eq",
			[]any{
				[]any{alSym("imm-i"), 0},
				[]any{alSym("imm-i"), func() any { if alEq(action, true) { return 0 }; return 1 }()},
			},
			nil,
			st0,
		)
	} else {
		origArgs := func() any { if alTruthy(isv) { return alVecRef(ins, 3) }; return xaAirInstArgs(ins) }()
		subst := alVecRef(alVecRef(st0, 5), 2)
		args := func() any { if ((origArgs == nil) || (alLen(subst) == 0)) { return origArgs }; return xaAirH2lSubstScan(origArgs, origArgs, subst) }()
		c0 := func() any { if (alLen(op) > 0) { return alAt(op, 0) }; return 0 }()
		if ((c0 == 104) && alEqual(op, "h.const")) {
			st1 := xaAirH2lEmitInst(ins, st0)
			if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-data"))) {
				return xaAirH2lF64ConstRaw(dsts, args, st1)
			} else {
				return st1
			}
		} else if ((c0 == 99) && alEqual(op, "call")) {
			a0 := func() any { if alTruthy(isv) { return alVecRef(ins, 6) }; return xaAirInstAttrs(ins) }()
			gc := xaAirH2lGetorCallee(args, dsts, a0, valtbl, blocks, st0)
			if (!(gc == nil)) {
				return xaAirH2lLowerGetOr(gc, dsts, args, a0, st0)
			} else {
				a1 := func() any { if ((!(a0 == nil)) && (!(xaAirVGetAttr(a0, "bmask") == nil))) { return xaAirH2lDropAttr(a0, "bmask") }; return a0 }()
				return xaAirH2lEmitInst(
					func() any {
						if (alEq(args, origArgs) && alEq(a1, a0)) {
							return ins
						} else {
							return xaAirMkInst(
								dsts,
								op0,
								args,
								func() any { if alTruthy(isv) { return alVecRef(ins, 4) }; return xaAirInstFacts(ins) }(),
								src,
								a1,
							)
						}
					}(),
					st0,
				)
			}
		} else if (((c0 == 108) && alTruthy(stringEqAt(op, 0, "l."))) || ((c0 == 99) && alEqual(op, "call.clo"))) {
			return xaAirH2lEmitInst(
				func() any {
					if alEq(args, origArgs) {
						return ins
					} else {
						return xaAirMkInst(
							dsts,
							op0,
							args,
							func() any { if alTruthy(isv) { return alVecRef(ins, 4) }; return xaAirInstFacts(ins) }(),
							src,
							func() any { if alTruthy(isv) { return alVecRef(ins, 6) }; return xaAirInstAttrs(ins) }(),
						)
					}
				}(),
				st0,
			)
		} else {
			return xaAirH2lInstH(
				ins,
				op0,
				op,
				dsts,
				origArgs,
				args,
				func() any { if alTruthy(isv) { return alVecRef(ins, 4) }; return xaAirInstFacts(ins) }(),
				src,
				func() any { if alTruthy(isv) { return alVecRef(ins, 6) }; return xaAirInstAttrs(ins) }(),
				subst,
				valtbl,
				blocks,
				st0,
			)
		}
	}
}

// After an `h.const` of an interned `f64` datum, materialize its raw IEEE-754 bits once with an `l.bitcast` of the
// exact pattern (`-0.0` keeps its sign bit; a NaN keeps the load) and record them in `f64-unbox-map`: every inline f64
// consumer the definition dominates uses that register instead of loading through the boxed constant, which DCE then
// drops when nothing needs the box.
func xaAirH2lF64ConstRaw(dsts any, args any, st any) any {
	a := func() any { if pairp(args) { return alHead(args) }; return nil }()
	fv := func() any { if (alEq(xaAirVOpTag(a), alSym("imm-data")) && pairp(dsts) && (alTail(dsts) == nil)) { return xaSbGetVal(alCat("$f:", alStr(xaAirVOpArg1(a))), xaAirH2lStDkmap(st)) }; return nil }()
	if ((!f64p(fv)) || (!(fv == fv))) {
		return st
	} else {
		r := xaAirH2lEmitFresh(
			"f64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("imm-i"), xaBeA64F64ToBits(fv)}},
			st,
		)
		return xaAirH2lStSetF64map(
			alTail(r),
			xaSbPut(alHead(alHead(dsts)), alHead(r), xaAirH2lStF64map(alTail(r))),
		)
	}
}

// Lower simple H-ops before handing arithmetic and runtime specializations to the slow dispatch.
// local
func xaAirH2lInstH(ins any, op0 any, op any, dsts any, origArgs any, args any, facts any, src any, attrs any, subst any, valtbl any, blocks any, st0 any) any {
	if alEqual(op, "h.refine") {
		a0 := nth(0, args)
		if (alEq(xaAirVOpTag(a0), alSym("var")) &&
			pairp(dsts) &&
			(xaSbGetVal(alHead(alHead(dsts)), subst) == nil)) {
			return xaAirH2lEmitInst(
				func() any { if alEq(args, origArgs) { return ins }; return xaAirMkInst(dsts, op0, args, facts, src, attrs) }(),
				st0,
			)
		} else if alEq(xaAirVOpTag(a0), alSym("var")) {
			return st0
		} else {
			d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
			ty := func() any { if (d0ty == nil) { return "val" }; return d0ty }()
			if alEqual(ty, "i64") {
				return xaAirH2lEmitFacts(dsts, "l.add", []any{a0, []any{alSym("imm-i"), 0}}, facts, attrs, st0)
			} else {
				return xaAirH2lEmitFacts(dsts, "h.const", []any{a0}, facts, attrs, st0)
			}
		}
	} else if (alEqual(op, "h.check") &&
		alTruthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0, args)), nth(1, args), xaAirH2lStKmap(st0)))) {
		return st0
	} else if alEqual(op, "h.check") {
		kind := xaAirVOpArg1(nth(0, args))
		xOp := nth(1, args)
		isVar := alEq(xaAirVOpTag(xOp), alSym("var"))
		imr := func() any { if alTruthy(isVar) { return alCons(nil, st0) }; return xaAirH2lEmitFresh("val", "h.const", []any{xOp}, st0) }()
		chkOp := func() any { if alTruthy(isVar) { return xOp }; return []any{alSym("var"), alHead(imr)} }()
		ir := xaAirH2lEmitIs(kind, chkOp, nil, alTail(imr))
		cvar := alHead(ir)
		bro := xaAirH2lFreshBlk(alTail(ir))
		oblk := alHead(bro)
		i64P := alEqual(kind, "fix")
		brt := func() any { if alTruthy(i64P) { return xaAirH2lFreshBlk(alTail(bro)) }; return xaAirH2lEnsureTypeTrapBlk("type", src, alTail(bro)) }()
		tblk := alHead(brt)
		st1 := func() any {
			if alTruthy(i64P) {
				__th_1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(cvar, oblk, nil, tblk, nil, src), alTail(brt))
				__th_2 := xaAirH2lEmitTrapBlkVal(tblk, "i64", chkOp, src, __th_1)
				return xaAirH2lOpenBlk(oblk, nil, nil, __th_2)
			} else {
				__th_1 := xaAirH2lCloseBlk(xaAirH2lBrTerm(cvar, oblk, nil, tblk, nil, src), alTail(brt))
				__th_2 := xaAirH2lFinishLocalTrapBlk("type", tblk, src, __th_1)
				return xaAirH2lOpenBlk(oblk, nil, nil, __th_2)
			}
		}()
		if alTruthy(isVar) {
			return st1
		} else {
			return xaAirH2lEmitFacts(dsts, "h.const", []any{xOp}, facts, attrs, st1)
		}
	} else if alEqual(op, "h.null?") {
		dst := func() any { if pairp(dsts) { return nth(0, alHead(dsts)) }; return nil }()
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{nth(0, args)}, st0)
		return xaAirH2lEmitDst(
			dst,
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			attrs,
			alTail(wr),
		)
	} else if (alEqual(op, "h.eq") || alEqual(op, "h.ne")) {
		dst := func() any { if pairp(dsts) { return nth(0, alHead(dsts)) }; return nil }()
		lcmp := func() any { if alEqual(op, "h.eq") { return "l.eq" }; return "l.ne" }()
		ar := xaAirH2lEmitFresh("i64", "l.val.bits", []any{nth(0, args)}, st0)
		br := xaAirH2lEmitFresh("i64", "l.val.bits", []any{nth(1, args)}, alTail(ar))
		return xaAirH2lEmitDst(
			dst,
			"b1",
			lcmp,
			[]any{[]any{alSym("var"), alHead(ar)}, []any{alSym("var"), alHead(br)}},
			attrs,
			alTail(br),
		)
	} else if alEqual(op, "h.is") {
		dst := func() any { if pairp(dsts) { return nth(0, alHead(dsts)) }; return nil }()
		kind := xaAirVOpArg1(nth(0, args))
		xOp := nth(1, args)
		return alTail(xaAirH2lEmitIs(kind, xOp, dst, st0))
	} else if alEqual(op, "h.cons") {
		return xaAirH2lEmitCons(
			nth(0, args),
			nth(1, args),
			func() any { if pairp(dsts) { return nth(0, alHead(dsts)) }; return nil }(),
			facts,
			attrs,
			st0,
		)
	} else if alEqual(op, "h.equal") {
		dst := func() any { if pairp(dsts) { return nth(0, alHead(dsts)) }; return nil }()
		hasA0 := pairp(args)
		hasA1 := alAnd(hasA0, func() any { return pairp(alTail(args)) })
		dkm := xaAirH2lStDkmap(st0)
		kb1 := func() any { if alTruthy(hasA1) { return xaAirH2lEqvImmBits(nth(1, args), valtbl, blocks) }; return nil }()
		kb0 := func() any { if ((kb1 == nil) && alTruthy(hasA0)) { return xaAirH2lEqvImmBits(nth(0, args), valtbl, blocks) }; return nil }()
		s1 := func() any { if alTruthy(hasA1) { return xaAirH2lShortStrConst(nth(1, args), valtbl, blocks, dkm) }; return nil }()
		s0 := func() any { if ((s1 == nil) && alTruthy(hasA0)) { return xaAirH2lShortStrConst(nth(0, args), valtbl, blocks, dkm) }; return nil }()
		if ((!(kb1 == nil)) && alTruthy(hasA0) && alEq(xaAirVOpTag(nth(0, args)), alSym("var"))) {
			wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{nth(0, args)}, st0)
			return xaAirH2lEmitDst(
				dst,
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), kb1}},
				attrs,
				alTail(wr),
			)
		} else if ((!(kb0 == nil)) && alTruthy(hasA1) && alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
			wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{nth(1, args)}, st0)
			return xaAirH2lEmitDst(
				dst,
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), kb0}},
				attrs,
				alTail(wr),
			)
		} else if ((!(s1 == nil)) &&
			alTruthy(hasA0) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
			alTruthy(xaAirH2lOpMayBeKindP(nth(0, args), xaAirH2lStKmap(st0), valtbl, blocks, "string"))) {
			return xaAirH2lEmitEqualStr(nth(0, args), s1, dst, st0)
		} else if ((!(s0 == nil)) &&
			alTruthy(hasA1) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), xaAirH2lStKmap(st0), valtbl, blocks, "string"))) {
			return xaAirH2lEmitEqualStr(nth(1, args), s0, dst, st0)
		} else {
			srr := xaAirH2lEmitFresh("val", "call.rt", alCons([]any{alSym("imm-sym"), "rt_b_equal"}, args), st0)
			swr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alHead(srr)}}, alTail(srr))
			return xaAirH2lEmitDst(
				dst,
				"b1",
				"l.ne",
				[]any{[]any{alSym("var"), alHead(swr)}, []any{alSym("imm-i"), 7}},
				attrs,
				alTail(swr),
			)
		}
	} else if (alEqual(op, "h.car") || alEqual(op, "h.cdr")) {
		return xaAirH2lLowerCarCdr(op, dsts, origArgs, args, attrs, valtbl, blocks, st0)
	} else if (alEqual(op, "h.vec.new") && (xaListLen(args) <= 12)) {
		return xaAirH2lEmitVecNew(
			args,
			func() any { if pairp(dsts) { return nth(0, alHead(dsts)) }; return nil }(),
			facts,
			attrs,
			st0,
		)
	} else {
		return xaAirH2lInstSlow(ins, op, dsts, origArgs, args, facts, src, attrs, valtbl, blocks, st0)
	}
}

// Check the kind attribute and the operand's aliases before looking up its defining AIR instruction.
func xaAirH2lArgFixP(j any, ak any, origArgs any, args any, kmap any, valtbl any, blocks any) any {
	return alOr(
		alEqual(ak, "fix"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(nth(j, origArgs), kmap, "fix"),
				func() any {
					return func() any {
						a := nth(j, args)
						return alOr(
							xaAirH2lOpIsKindP(a, kmap, "fix"),
							func() any {
								return xaAirH2lOpKnownFixP(a, valtbl, blocks)
							},
						)
					}()
				},
			)
		},
	)
}

// Choose the vector length fast path from known allocation, kind, or a published header.
// local
func xaAirH2lLowerVecLenOp(origArgs any, args any, valtbl any, st0 any, kmap any, dst any, hasA0 any, ak0 any) any {
	kvn := alOr(
		xaAirH2lKnownVecNewP(nth(0, args), valtbl),
		func() any {
			return xaAirH2lVsPlainP(dst, st0)
		},
	)
	kv := alOr(
		kvn,
		func() any {
			return alOr(
				alEqual(ak0, "vec"),
				func() any {
					return alOr(
						alAnd(pairp(origArgs), func() any { return xaAirH2lOpIsKindP(nth(0, origArgs), kmap, "vec") }),
						func() any {
							return alOr(
								alAnd(hasA0, func() any { return xaAirH2lOpIsKindP(nth(0, args), kmap, "vec") }),
								func() any {
									return alAnd(hasA0, func() any { return (!(xaAirH2lVsHdrGet(nth(0, args), st0) == nil)) })
								},
							)
						},
					)
				},
			)
		},
	)
	return xaAirH2lEmitVecLen(nth(0, args), dst, kvn, kv, st0)
}

// Resolve the vector and index facts, including normalized negative constant indices.
// local
func xaAirH2lLowerVecRefOp(origArgs any, args any, valtbl any, blocks any, st0 any, kmap any, dst any, hasA0 any, ak0 any, ak1 any) any {
	isI64 := alEqual(xaAirVOpType(nth(1, args), valtbl), "i64")
	bConst := func() any { if alTruthy(isI64) { return nil }; return xaAirH2lConstFixnum(nth(1, args), valtbl, blocks) }()
	kfix1 := alOr(
		(!(bConst == nil)),
		func() any {
			return xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)
		},
	)
	cvi := xaAirH2lConstVecInfo(nth(0, args), valtbl, blocks, st0)
	kvn := alOr(
		(!(cvi == nil)),
		func() any {
			return alOr(
				xaAirH2lKnownVecNewP(nth(0, args), valtbl),
				func() any {
					return xaAirH2lVsPlainP(dst, st0)
				},
			)
		},
	)
	kv := alOr(
		kvn,
		func() any {
			return alOr(
				alEqual(ak0, "vec"),
				func() any {
					return alOr(
						alAnd(pairp(origArgs), func() any { return xaAirH2lOpIsKindP(nth(0, origArgs), kmap, "vec") }),
						func() any {
							return alOr(
								alAnd(hasA0, func() any { return xaAirH2lOpIsKindP(nth(0, args), kmap, "vec") }),
								func() any {
									return alAnd(hasA0, func() any { return (!(xaAirH2lVsHdrGet(nth(0, args), st0) == nil)) })
								},
							)
						},
					)
				},
			)
		},
	)
	ck0 := xaAirH2lConstNonnegIdx(nth(1, args), isI64, bConst, 268435454)
	ck := func() any { if (ck0 == nil) { return xaAirH2lVsNegk(dst, st0) }; return ck0 }()
	nn := xaAirH2lIdxNonnegP(nth(1, args), ck, valtbl)
	cviInb := alAnd(
		(!(cvi == nil)),
		func() any {
			return alOr(
				((!(ck == nil)) && (ck < alHead(cvi))),
				func() any {
					return alAnd(xaAirH2lStrByteIdxP(nth(1, args), valtbl), func() any { return (alHead(cvi) >= 256) })
				},
			)
		},
	)
	cviFix := alAnd((!(cvi == nil)), func() any { return alTail(cvi) })
	return xaAirH2lEmitVecRef(
		nth(0, args),
		nth(1, args),
		isI64,
		kfix1,
		nn,
		kvn,
		kv,
		ck,
		cviInb,
		cviFix,
		dst,
		st0,
	)
}

// Use a known string kind to omit the redundant length guard.
// local
func xaAirH2lLowerStrLenOp(origArgs any, args any, st0 any, kmap any, dst any, hasA0 any, ak0 any) any {
	ks := alOr(
		alEqual(ak0, "string"),
		func() any {
			return alOr(
				alAnd(
					pairp(origArgs),
					func() any {
						return xaAirH2lOpIsKindP(nth(0, origArgs), kmap, "string")
					},
				),
				func() any {
					return alAnd(hasA0, func() any { return xaAirH2lOpIsKindP(nth(0, args), kmap, "string") })
				},
			)
		},
	)
	return xaAirH2lEmitStrLen(nth(0, args), dst, ks, st0)
}

// Resolve string and byte-index facts before emitting the guarded byte load.
// local
func xaAirH2lLowerStrByteOp(origArgs any, args any, valtbl any, blocks any, st0 any, kmap any, dst any, hasA0 any, ak0 any, ak1 any) any {
	ks := alOr(
		alEqual(ak0, "string"),
		func() any {
			return alOr(
				alAnd(
					pairp(origArgs),
					func() any {
						return xaAirH2lOpIsKindP(nth(0, origArgs), kmap, "string")
					},
				),
				func() any {
					return alAnd(hasA0, func() any { return xaAirH2lOpIsKindP(nth(0, args), kmap, "string") })
				},
			)
		},
	)
	isI64 := alEqual(xaAirVOpType(nth(1, args), valtbl), "i64")
	bConst := func() any { if alTruthy(isI64) { return nil }; return xaAirH2lConstFixnum(nth(1, args), valtbl, blocks) }()
	kfix1 := alOr(
		(!(bConst == nil)),
		func() any {
			return xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)
		},
	)
	ck := xaAirH2lConstNonnegIdx(nth(1, args), isI64, bConst, 2147483600)
	return xaAirH2lEmitStrByte(nth(0, args), nth(1, args), isI64, ks, kfix1, ck, dst, st0)
}

// Dispatch `h.map.get` to its specialized 1-level inline HAMT fast path (`-O2` non-compact: symbol, fixnum,
// short-string, or dynamic; `-O1`/`--wasm-compact`: symbol-only inline, delegating other keys to `rt_b_map_get_raw`).
// local
func xaAirH2lLowerMapGetOp(origArgs any, args any, valtbl any, blocks any, st0 any, kmap any, dst any, hasA1 any, ak1 any) any {
	a1 := func() any { if alTruthy(hasA1) { return nth(1, args) }; return nil }()
	oa1 := func() any { if (pairp(origArgs) && pairp(alTail(origArgs))) { return nth(1, origArgs) }; return nil }()
	o2P := xaAirH2lStO2P(st0)
	ksym := alOr(
		alEqual(ak1, "symbol"),
		func() any {
			return alOr(
				alEqual(ak1, "sym"),
				func() any {
					return alOr(
						alAnd(
							(!(oa1 == nil)),
							func() any {
								return alOr(
									xaAirH2lOpIsKindP(oa1, kmap, "symbol"),
									func() any {
										return xaAirH2lOpIsKindP(oa1, kmap, "sym")
									},
								)
							},
						),
						func() any {
							return alAnd(
								hasA1,
								func() any {
									return alOr(
										xaAirH2lOpIsKindP(a1, kmap, "symbol"),
										func() any {
											return xaAirH2lOpIsKindP(a1, kmap, "sym")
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
	kfix := alAnd(
		o2P,
		func() any {
			return alAnd(
				(!alTruthy(ksym)),
				func() any {
					return alAnd(
						hasA1,
						func() any {
							return alOr(
								alEqual(ak1, "fix"),
								func() any {
									return alOr(
										(!(xaAirH2lConstFixnum(a1, valtbl, blocks) == nil)),
										func() any {
											return xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)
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
	kstr := alAnd(
		o2P,
		func() any {
			return alAnd(
				(!alTruthy(ksym)),
				func() any {
					return alAnd(
						(!alTruthy(kfix)),
						func() any {
							return alAnd(
								hasA1,
								func() any {
									return alOr(
										alEqual(ak1, "string"),
										func() any {
											return alOr(
												alEqual(ak1, "str"),
												func() any {
													return alOr(
														alAnd(
															(!(oa1 == nil)),
															func() any {
																return alOr(
																	xaAirH2lOpIsKindP(oa1, kmap, "string"),
																	func() any {
																		return xaAirH2lOpIsKindP(oa1, kmap, "str")
																	},
																)
															},
														),
														func() any {
															return alOr(
																xaAirH2lOpIsKindP(a1, kmap, "string"),
																func() any {
																	return xaAirH2lOpIsKindP(a1, kmap, "str")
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
	mayId := alAnd(
		o2P,
		func() any {
			return alOr(
				(!alTruthy(hasA1)),
				func() any {
					return alOr(
						xaAirH2lOpMayBeKindP(a1, kmap, valtbl, blocks, "symbol"),
						func() any {
							return xaAirH2lOpMayBeKindP(a1, kmap, valtbl, blocks, "fix")
						},
					)
				},
			)
		},
	)
	if alTruthy(ksym) {
		return xaAirH2lEmitMapGet(nth(0, args), a1, true, dst, st0)
	} else if alTruthy(kfix) {
		return xaAirH2lEmitMapGetFix(nth(0, args), a1, dst, st0)
	} else if alTruthy(kstr) {
		return xaAirH2lEmitMapGetStr(nth(0, args), a1, dst, st0)
	} else if alTruthy(mayId) {
		return xaAirH2lEmitMapGet(nth(0, args), a1, nil, dst, st0)
	} else {
		return xaAirH2lEmitMapGetRaw(nth(0, args), a1, dst, st0)
	}
}

// Resolve the map receiver and symbol key facts of a runtime `has` call and lower it inline.
// local
func xaAirH2lLowerMapHasOp(origArgs any, args any, st0 any, kmap any, dst any, ak1 any, ak2 any) any {
	oa := func() any { if (pairp(origArgs) && (xaListLen(origArgs) == 3)) { return origArgs }; return args }()
	km := alOr(
		alEqual(ak1, "map"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(nth(1, oa), kmap, "map"),
				func() any {
					return xaAirH2lOpIsKindP(nth(1, args), kmap, "map")
				},
			)
		},
	)
	ks := alOr(
		alEqual(ak2, "symbol"),
		func() any {
			return alOr(
				alEqual(ak2, "sym"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(nth(2, oa), kmap, "symbol"),
						func() any {
							return alOr(
								xaAirH2lOpIsKindP(nth(2, oa), kmap, "sym"),
								func() any {
									return alOr(
										xaAirH2lOpIsKindP(nth(2, args), kmap, "symbol"),
										func() any {
											return xaAirH2lOpIsKindP(nth(2, args), kmap, "sym")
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
	return xaAirH2lEmitMapHas(nth(1, args), nth(2, args), km, ks, dst, st0)
}

// Reuse the raw f64 SSA value when it is a variable, otherwise call the boxer.
// local
func xaAirH2lLowerF64BoxOp(dsts any, args any, facts any, attrs any, st0 any, dst any) any {
	fv := func() any { if alEq(xaAirVOpTag(nth(0, args)), alSym("var")) { return xaAirVOpArg1(nth(0, args)) }; return nil }()
	if (fv == nil) {
		return xaAirH2lEmitFacts(
			dsts,
			"call.rt",
			alCons([]any{alSym("imm-sym"), "rt_f64_box"}, args),
			facts,
			attrs,
			st0,
		)
	} else {
		return alTail(xaAirH2lBoxF64To(fv, dst, facts, attrs, st0))
	}
}

// Pass the proven f64 kind to the unbox emitter when a redundant check can be skipped.
// local
func xaAirH2lLowerF64UnboxOp(origArgs any, args any, st0 any, kmap any, dst any, hasA0 any, ak0 any) any {
	kf := alOr(
		alEqual(ak0, "f64"),
		func() any {
			return alOr(
				alAnd(pairp(origArgs), func() any { return xaAirH2lOpIsKindP(nth(0, origArgs), kmap, "f64") }),
				func() any {
					return alAnd(hasA0, func() any { return xaAirH2lOpIsKindP(nth(0, args), kmap, "f64") })
				},
			)
		},
	)
	return xaAirH2lEmitF64Unbox(nth(0, args), kf, dst, st0)
}

// Resolve an exact typed vector kind and lower its runtime length call.
// local
func xaAirH2lLowerRtTvecLen(origArgs any, args any, st0 any, kmap any, dst any, ak1 any, cname any) any {
	kd := xaAirH2lTvecLenKind(cname)
	return xaAirH2lEmitTvecLen(
		nth(1, args),
		xaAirH2lTlenSubtag(kd),
		xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, kd),
		cname,
		dst,
		st0,
	)
}

// Use kind, index, and bounds facts to lower a runtime typed vector read.
// local
func xaAirH2lLowerRtTvecRef(origArgs any, args any, facts any, attrs any, valtbl any, blocks any, st0 any, kmap any, dst any, ak1 any, ak2 any, cname any, tvk any, tvk0 any) any {
	a1 := nth(2, args)
	c2 := xaAirH2lConstFixnum(a1, valtbl, blocks)
	kf2 := alOr(
		alEqual(ak2, "fix"),
		func() any {
			return alOr(
				(!(c2 == nil)),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(a1, kmap, "fix"),
						func() any {
							return xaAirH2lOpKnownFixP(a1, valtbl, blocks)
						},
					)
				},
			)
		},
	)
	ck1 := xaAirH2lConstNonnegIdx(a1, nil, c2, 268435454)
	ck := func() any { if (ck1 == nil) { return xaAirH2lVsNegk(dst, st0) }; return ck1 }()
	known := func() any { if alEqual(cname, "rt_b_at") { return (!(tvk0 == nil)) }; return xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, xaAirH2lTvecKindStr(tvk)) }()
	vinb := xaAirH2lVsInbP(dst, st0)
	inb := func() any {
		if (!(ck == nil)) {
			return vinb
		} else if alTruthy(vinb) {
			return alSym("var")
		} else {
			return nil
		}
	}()
	return xaAirH2lEmitTvecRef(tvk, cname, nth(1, args), a1, known, ck, kf2, inb, dst, facts, attrs, st0)
}

// Dispatch polymorphic len using known string, vector, or typed-vector facts.
// local
func xaAirH2lLowerRtLen(ins any, dsts any, origArgs any, args any, facts any, src any, attrs any, valtbl any, st0 any, kmap any, dst any, ak1 any, cname any) any {
	a0 := nth(1, args)
	oa0 := func() any { if (pairp(origArgs) && pairp(alTail(origArgs))) { return nth(1, origArgs) }; return a0 }()
	ks := alOr(
		alEqual(ak1, "string"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(oa0, kmap, "string"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(oa0, kmap, "str"),
						func() any {
							return alOr(
								xaAirH2lOpIsKindP(a0, kmap, "string"),
								func() any {
									return xaAirH2lOpIsKindP(a0, kmap, "str")
								},
							)
						},
					)
				},
			)
		},
	)
	kvn := alOr(xaAirH2lKnownVecNewP(a0, valtbl), func() any { return xaAirH2lVsPlainP(dst, st0) })
	kv := alOr(
		kvn,
		func() any {
			return alOr(
				alEqual(ak1, "vec"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(oa0, kmap, "vec"),
						func() any {
							return alOr(
								xaAirH2lOpIsKindP(a0, kmap, "vec"),
								func() any {
									return (!(xaAirH2lVsHdrGet(a0, st0) == nil))
								},
							)
						},
					)
				},
			)
		},
	)
	tl := xaAirH2lArgTlenKind(1, ak1, origArgs, args, kmap)
	if alTruthy(ks) {
		return xaAirH2lEmitStrLen(a0, dst, true, st0)
	} else if alTruthy(kv) {
		return xaAirH2lEmitVecLen(a0, dst, kvn, true, st0)
	} else if ((!(tl == nil)) && (!(dst == nil))) {
		return xaAirH2lEmitTvecLen(a0, xaAirH2lTlenSubtag(tl), true, cname, dst, st0)
	} else {
		return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0)
	}
}

// Dispatch polymorphic at to the best known string or vector path, or keep the call.
// local
func xaAirH2lLowerRtAt(ins any, dsts any, origArgs any, args any, facts any, src any, attrs any, valtbl any, blocks any, st0 any, kmap any, dst any, ak1 any, ak2 any) any {
	a0 := nth(1, args)
	a1 := nth(2, args)
	oa0 := func() any { if (pairp(origArgs) && pairp(alTail(origArgs))) { return nth(1, origArgs) }; return a0 }()
	ks := alOr(
		alEqual(ak1, "string"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(oa0, kmap, "string"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(oa0, kmap, "str"),
						func() any {
							return alOr(
								xaAirH2lOpIsKindP(a0, kmap, "string"),
								func() any {
									return xaAirH2lOpIsKindP(a0, kmap, "str")
								},
							)
						},
					)
				},
			)
		},
	)
	kvn := alOr(xaAirH2lKnownVecNewP(a0, valtbl), func() any { return xaAirH2lVsPlainP(dst, st0) })
	kv := alOr(
		kvn,
		func() any {
			return alOr(
				alEqual(ak1, "vec"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(oa0, kmap, "vec"),
						func() any {
							return alOr(
								xaAirH2lOpIsKindP(a0, kmap, "vec"),
								func() any {
									return (!(xaAirH2lVsHdrGet(a0, st0) == nil))
								},
							)
						},
					)
				},
			)
		},
	)
	c2 := xaAirH2lConstFixnum(a1, valtbl, blocks)
	kf2 := alOr(
		alEqual(ak2, "fix"),
		func() any {
			return alOr(
				(!(c2 == nil)),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(a1, kmap, "fix"),
						func() any {
							return xaAirH2lOpKnownFixP(a1, valtbl, blocks)
						},
					)
				},
			)
		},
	)
	ck := xaAirH2lConstNonnegIdx(a1, nil, c2, 268435454)
	if alTruthy(ks) {
		return xaAirH2lEmitStrByte(a0, a1, nil, true, kf2, ck, dst, st0)
	} else if alTruthy(kv) {
		cvi := xaAirH2lConstVecInfo(a0, valtbl, blocks, st0)
		kvn1 := alOr(kvn, func() any { return (!(cvi == nil)) })
		cviInb := alAnd(
			(!(cvi == nil)),
			func() any {
				return alOr(
					((!(ck == nil)) && (ck < alHead(cvi))),
					func() any {
						return alAnd(xaAirH2lStrByteIdxP(a1, valtbl), func() any { return (alHead(cvi) >= 256) })
					},
				)
			},
		)
		cviFix := alAnd((!(cvi == nil)), func() any { return alTail(cvi) })
		return xaAirH2lEmitVecRef(
			a0,
			a1,
			nil,
			kf2,
			xaAirH2lIdxNonnegP(a1, ck, valtbl),
			kvn1,
			true,
			ck,
			cviInb,
			cviFix,
			dst,
			st0,
		)
	} else if (alEq(xaAirVOpTag(a0), alSym("var")) &&
		alEq(xaAirVOpTag(a1), alSym("var")) &&
		(!(dst == nil)) &&
		alTruthy(xaAirH2lOpMayBeKindP(a0, kmap, valtbl, blocks, "vec"))) {
		return xaAirH2lEmitAtFast(a0, a1, ck, kf2, dst, st0)
	} else {
		return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0)
	}
}

// Skip integer validation for the buffer mutation when the byte is a known fixnum, and the builder guards when a
// dominating fact proves the builder.
// local
func xaAirH2lLowerRtPushByte(origArgs any, args any, valtbl any, blocks any, st0 any, kmap any, dst any, ak1 any, ak2 any) any {
	bOp := nth(2, args)
	kf := alOr(
		alEqual(ak2, "fix"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(bOp, kmap, "fix"),
				func() any {
					return xaAirH2lOpKnownFixP(bOp, valtbl, blocks)
				},
			)
		},
	)
	return xaAirH2lEmitStrbufPushByte(
		args,
		kf,
		xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "strbuf"),
		dst,
		st0,
	)
}

// Resolve string and fixnum kind facts before entering the inline whitespace scan.
// local
func xaAirH2lLowerRtSkipWs(origArgs any, args any, valtbl any, blocks any, st0 any, kmap any, dst any, ak1 any, ak2 any) any {
	a0 := nth(1, args)
	a1 := nth(2, args)
	oa0 := func() any { if (pairp(origArgs) && pairp(alTail(origArgs))) { return nth(1, origArgs) }; return a0 }()
	oa1 := func() any { if (pairp(origArgs) && pairp(alTail(origArgs)) && pairp(alTail(alTail(origArgs)))) { return nth(2, origArgs) }; return a1 }()
	ks := alOr(
		alEqual(ak1, "string"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(oa0, kmap, "string"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(oa0, kmap, "str"),
						func() any {
							return alOr(
								xaAirH2lOpIsKindP(a0, kmap, "string"),
								func() any {
									return xaAirH2lOpIsKindP(a0, kmap, "str")
								},
							)
						},
					)
				},
			)
		},
	)
	kf := alOr(
		alEqual(ak2, "fix"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(oa1, kmap, "fix"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(a1, kmap, "fix"),
						func() any {
							return xaAirH2lOpKnownFixP(a1, valtbl, blocks)
						},
					)
				},
			)
		},
	)
	return xaAirH2lEmitSkipWs(a0, a1, ks, kf, dst, st0)
}

// Unbox an explicit FP operation's operand, retaining the checked runtime conversion for unknown numeric values.
// local
func xaAirH2lFpxArg(op any, single any, orig any, kmap any, st any) any {
	known := alOr(
		xaAirH2lOpIsKindP(op, kmap, "f64"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(orig, kmap, "f64"),
				func() any {
					return (!(xaAirH2lLookupUnboxedF64(op, st) == nil))
				},
			)
		},
	)
	raw := func() any { if alTruthy(known) { return xaAirH2lUnboxF64Chk(op, true, nil, xaAirH2lStSrc(st), st) }; return xaAirH2lEmitFresh("f64", "call.rt", []any{[]any{alSym("imm-sym"), "rt_f64_unbox"}, op}, st) }()
	if alTruthy(single) {
		return xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", []any{[]any{alSym("var"), alHead(raw)}}, alTail(raw))
	} else {
		return raw
	}
}

// Emit one explicitly fused operation; binary32 rounds operands first and widens only the result for boxing.
// local
func xaAirH2lFpxFma(single any, args any, orig any, kmap any, dst any, facts any, attrs any, st any) any {
	a := xaAirH2lFpxArg(nth(1, args), single, nth(1, orig), kmap, st)
	b := xaAirH2lFpxArg(nth(2, args), single, nth(2, orig), kmap, alTail(a))
	c := xaAirH2lFpxArg(nth(3, args), single, nth(3, orig), kmap, alTail(b))
	f := xaAirH2lEmitFresh(
		func() any { if alTruthy(single) { return "f32" }; return "f64" }(),
		"l.fma",
		[]any{
			[]any{alSym("var"), alHead(a)},
			[]any{alSym("var"), alHead(b)},
			[]any{alSym("var"), alHead(c)},
		},
		alTail(c),
	)
	r := func() any { if alTruthy(single) { return xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), alHead(f)}}, alTail(f)) }; return f }()
	return alTail(xaAirH2lBoxF64To(alHead(r), dst, facts, attrs, alTail(r)))
}

// Convert a checked integer's low 16 bits and box the widened result without intervening arithmetic.
// local
func xaAirH2lFpxWiden(op any, known any, dst any, facts any, attrs any, st any) any {
	w := func() any { if alTruthy(known) { return xaAirH2lEmitFresh("i64", "l.val.bits", []any{op}, st) }; return xaAirH2lEmitFresh("i64", "call.rt", []any{[]any{alSym("imm-sym"), "rt_val_to_i64"}, op}, st) }()
	i := func() any {
		if alTruthy(known) {
			return xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(w)}, []any{alSym("imm-i"), 3}},
				alTail(w),
			)
		} else {
			return w
		}
	}()
	f := xaAirH2lEmitFresh("f32", "l.f16.widen", []any{[]any{alSym("var"), alHead(i)}}, alTail(i))
	r := xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), alHead(f)}}, alTail(f))
	return alTail(xaAirH2lBoxF64To(alHead(r), dst, facts, attrs, alTail(r)))
}

// The narrowed unsigned 16-bit pattern always fits in a fixnum, so no integer allocation is needed.
// local
func xaAirH2lFpxNarrow(op any, orig any, kmap any, dst any, st any) any {
	f := xaAirH2lFpxArg(op, true, orig, kmap, st)
	h := xaAirH2lEmitFresh("i64", "l.f16.narrow", []any{[]any{alSym("var"), alHead(f)}}, alTail(f))
	w := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), alHead(h)}, []any{alSym("imm-i"), 3}},
		alTail(h),
	)
	return xaAirH2lEmitDst(
		dst,
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), alHead(w)}},
		[]any{[]any{"tag0", true}},
		alTail(w),
	)
}

// Specialize numeric runtime calls when operand facts justify a fast path.
// Otherwise preserve the original call with its rewritten operands.
// local
func xaAirH2lLowerRtNumber(ins any, dsts any, origArgs any, args any, facts any, src any, attrs any, valtbl any, blocks any, st0 any, kmap any, dst any, ak1 any, cname any, blop any, cpred any) any {
	if (alTruthy(dst) &&
		(alEqual(cname, "rt_b_f64_fma") || alEqual(cname, "rt_b_f32_fma")) &&
		(xaListLen(args) == 4)) {
		return xaAirH2lFpxFma(alEqual(cname, "rt_b_f32_fma"), args, origArgs, kmap, dst, facts, attrs, st0)
	} else if (alTruthy(dst) && alEqual(cname, "rt_b_f16_bits_to_f32") && (xaListLen(args) == 2)) {
		return xaAirH2lFpxWiden(
			nth(1, args),
			xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks),
			dst,
			facts,
			attrs,
			st0,
		)
	} else if (alTruthy(dst) && alEqual(cname, "rt_b_f32_to_f16_bits") && (xaListLen(args) == 2)) {
		return xaAirH2lFpxNarrow(nth(1, args), nth(1, origArgs), kmap, dst, st0)
	} else if (alTruthy(xaAirH2lF2iP(cname, args, valtbl, dst)) &&
		(alEqual(cname, "rt_b_f64_to_int") ||
			(!(xaAirH2lLookupUnboxedF64(nth(1, args), st0) == nil)) ||
			alTruthy(xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "f64")))) {
		return xaAirH2lEmitF64ToInt(
			cname,
			nth(1, args),
			xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "f64"),
			dst,
			st0,
		)
	} else if ((alEqual(cname, "rt_b_f64") || alEqual(cname, "rt_b_f64_i64")) &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
		bConst := xaAirH2lConstFixnum(nth(1, args), valtbl, blocks)
		kfix1 := alOr(
			(!(bConst == nil)),
			func() any {
				return xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)
			},
		)
		uvf := xaAirH2lLookupUnboxedF64(nth(1, args), st0)
		kf64 := alOr(
			(!(uvf == nil)),
			func() any {
				return xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "f64")
			},
		)
		nonStr := ((!(alTruthy(xaAirH2lOpMayBeKindP(nth(1, origArgs), kmap, valtbl, blocks, "string")))) ||
			(!(alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, "string")))))
		numP := alOr(
			alEqual(cname, "rt_b_f64_i64"),
			func() any {
				return alOr(
					nonStr,
					func() any {
						return alOr(
							xaAirH2lOpIsNumP(nth(1, origArgs), valtbl, blocks, kmap, 3),
							func() any {
								return xaAirH2lOpIsNumP(nth(1, args), valtbl, blocks, kmap, 3)
							},
						)
					},
				)
			},
		)
		if alTruthy(kfix1) {
			return xaAirH2lEmitF64FromFix(nth(1, args), bConst, dst, facts, attrs, st0)
		} else if alTruthy(kf64) {
			a1 := nth(1, args)
			elideD := alAnd((!(dst == nil)), func() any { return xaSbHasP(dst, xaAirH2lStElidebox(st0)) })
			isVar := alEq(xaAirVOpTag(a1), alSym("var"))
			elideS := alAnd(isVar, func() any { return xaSbHasP(xaAirVOpArg1(a1), xaAirH2lStElidebox(st0)) })
			if (dst == nil) {
				return st0
			} else if (alTruthy(isVar) && (!alTruthy(elideD)) && (!alTruthy(elideS))) {
				brj := xaAirH2lFreshBlk(st0)
				jblk := alHead(brj)
				st1 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{xaAirVOpArg1(a1)}, src), alTail(brj))
				st2 := xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st1)
				if (uvf == nil) {
					return st2
				} else {
					return xaAirH2lStSetF64map(st2, xaSbPut(dst, uvf, xaAirH2lStF64map(st2)))
				}
			} else {
				fr := xaAirH2lUnboxF64Chk(a1, true, nil, src, st0)
				return alTail(xaAirH2lBoxF64To(alHead(fr), dst, facts, attrs, alTail(fr)))
			}
		} else if ((!(dst == nil)) && alTruthy(xaSbHasP(dst, xaAirH2lStElidebox(st0)))) {
			return xaAirH2lEmitF64DynUnboxedEx(nth(1, args), dst, numP, st0)
		} else if alTruthy(numP) {
			return xaAirH2lEmitF64Num(nth(1, args), dst, facts, attrs, st0)
		} else {
			return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0)
		}
	} else if (alEqual(cname, "rt_b_f64_to_str") &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
		bConst := xaAirH2lConstFixnum(nth(1, args), valtbl, blocks)
		kfix1 := alOr(
			(!(bConst == nil)),
			func() any {
				return xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)
			},
		)
		return xaAirH2lEmitF64ToStr(ins, args, origArgs, dsts, facts, attrs, kmap, kfix1, bConst, src, st0)
	} else if ((!(blop == nil)) &&
		(xaListLen(args) == 3) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, "f64")) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(2, args), kmap, valtbl, blocks, "f64"))) {
		ka := alOr(
			xaAirH2lOpIsKindP(nth(1, origArgs), kmap, "f64"),
			func() any {
				return xaAirH2lOpIsKindP(nth(1, args), kmap, "f64")
			},
		)
		kb := alOr(
			xaAirH2lOpIsKindP(nth(2, origArgs), kmap, "f64"),
			func() any {
				return xaAirH2lOpIsKindP(nth(2, args), kmap, "f64")
			},
		)
		return xaAirH2lEmitF64Bin(blop, cname, nth(1, args), nth(2, args), ka, kb, dst, facts, attrs, st0)
	} else if ((!(xaAirH2lF64UnLop(cname) == nil)) &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, "f64"))) {
		ka := alOr(
			xaAirH2lOpIsKindP(nth(1, origArgs), kmap, "f64"),
			func() any {
				return xaAirH2lOpIsKindP(nth(1, args), kmap, "f64")
			},
		)
		return xaAirH2lEmitF64Unop(xaAirH2lF64UnLop(cname), cname, nth(1, args), ka, dst, facts, attrs, st0)
	} else if ((!(cpred == nil)) &&
		(xaListLen(args) == 3) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, "f64")) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(2, args), kmap, valtbl, blocks, "f64"))) {
		ka := alOr(
			xaAirH2lOpIsKindP(nth(1, origArgs), kmap, "f64"),
			func() any {
				return xaAirH2lOpIsKindP(nth(1, args), kmap, "f64")
			},
		)
		kb := alOr(
			xaAirH2lOpIsKindP(nth(2, origArgs), kmap, "f64"),
			func() any {
				return xaAirH2lOpIsKindP(nth(2, args), kmap, "f64")
			},
		)
		return xaAirH2lEmitF64Cmp(cpred, cname, nth(1, args), nth(2, args), ka, kb, dst, st0)
	} else {
		return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st0)
	}
}

// True for an `f64-vec-sum` / `f64-vec-dot` runtime call with a destination and val operands: it lowers through the
// raw-f64 entry (`xa-air-h2l-emit-f64v-red`), and the box-elision scan treats its result as an f64 box candidate.
func xaAirH2lF64vRedP(cname any, args any, dst any, valtbl any) any {
	return alAnd(
		(!(dst == nil)),
		func() any {
			return alOr(
				(alEqual(cname, "rt_b_f64_vec_sum") &&
					(xaListLen(args) == 2) &&
					alEqual(xaAirVOpType(nth(1, args), valtbl), "val")),
				func() any {
					return alOr(
						(alEqual(cname, "rt_b_f64_vec_dot") &&
							(xaListLen(args) == 3) &&
							alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
							alEqual(xaAirVOpType(nth(2, args), valtbl), "val")),
						func() any {
							return alAnd(
								(alEqual(cname, "rt_ext_bytes_f32_dot_at") || alEqual(cname, "rt_ext_bytes_f32_l2_at")),
								func() any {
									return alAnd((xaListLen(args) == 5), func() any { return xaAirH2lAllValOpsP(alTail(args), valtbl) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Lower `f64-vec-sum` / `f64-vec-dot` through its raw-f64 runtime entry (`rt_b_f64_vec_sum_u` / `_dot_u`, the same
// checks and charges): the result joins `f64-unbox-map`, and its box is built only when a boxed use remains.
func xaAirH2lEmitF64vRed(cname any, args any, dst any, facts any, attrs any, st any) any {
	ur := xaAirH2lEmitFresh(
		"f64",
		"call.rt",
		alCons([]any{alSym("imm-sym"), alCat(cname, "_u")}, alTail(args)),
		st,
	)
	return alTail(xaAirH2lBoxF64To(alHead(ur), dst, facts, attrs, alTail(ur)))
}

// `(kind . entry)` for an `f64-vec-axpy` (allocating or in-place) or `f64-vec-scale` runtime call with a destination
// and val operands: kind 'f64-sc1 (the scalar is operand 1, axpy) or 'f64-sc2 (operand 2, scale) and the raw-scalar
// runtime entry `xa-air-h2l-emit-f64v-sc` lowers it through, else nil. The box-elision scans treat the scalar
// operand as an unboxed f64 consumer and the vector operands as boxed uses.
func xaAirH2lF64vScSite(cname any, args any, dst any, valtbl any) any {
	n := xaListLen(args)
	if ((dst == nil) || (n < 3) || (n > 4) || (!(alTruthy(xaAirH2lAllValOpsP(alTail(args), valtbl))))) {
		return nil
	} else if ((n == 4) && alEqual(cname, "rt_b_f64_vec_axpy")) {
		return alCons(alSym("f64-sc1"), "rt_b_f64_vec_axpy_u")
	} else if ((n == 4) && alEqual(cname, "rt_fbip_f64_vec_axpy")) {
		return alCons(alSym("f64-sc1"), "rt_fbip_f64_vec_axpy_u")
	} else if ((n == 3) && alEqual(cname, "rt_b_f64_vec_scale")) {
		return alCons(alSym("f64-sc2"), "rt_b_f64_vec_scale_u")
	} else {
		return nil
	}
}

// True when every operand in `ops` has type `val`.
func xaAirH2lAllValOpsP(ops any, valtbl any) any {
	if (ops == nil) {
		return true
	} else if (!(alEqual(xaAirVOpType(alHead(ops), valtbl), "val"))) {
		return nil
	} else {
		return xaAirH2lAllValOpsP(alTail(ops), valtbl)
	}
}

// Operand index of the f64 scalar of an `xa-air-h2l-f64v-sc-site` kind.
func xaAirH2lF64vScIdx(kind any) any {
	if alEq(kind, alSym("f64-sc1")) {
		return 1
	} else {
		return 2
	}
}

// The vector operands (all but the callee symbol and the scalar) of an `xa-air-h2l-f64v-sc-site` call.
func xaAirH2lF64vScRest(kind any, args any) any {
	if alEq(kind, alSym("f64-sc1")) {
		return []any{nth(2, args), nth(3, args)}
	} else {
		return []any{nth(1, args)}
	}
}

// Lower an `xa-air-h2l-f64v-sc-site` call through its raw-scalar entry when the scalar is unboxed in `f64-unbox-map`
// (its box may be elided) or proven `f64` (its payload is read directly), so neither the caller nor the runtime boxes
// or re-checks it; any other scalar keeps the boxed call, whose scalar check raises "expected an f64 value".
func xaAirH2lEmitF64vSc(site any, ins any, dsts any, origArgs any, args any, facts any, src any, attrs any, kmap any, st any) any {
	si := xaAirH2lF64vScIdx(alHead(site))
	scOp := nth(si, args)
	uv := xaAirH2lLookupUnboxedF64(scOp, st)
	if ((uv == nil) && (!(alTruthy(xaAirH2lArgKindP(si, nil, origArgs, args, kmap, "f64"))))) {
		return xaAirH2lEmitInst(xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs), st)
	} else {
		fr := func() any {
			if (uv == nil) {
				return xaAirH2lEmitFresh(
					"f64",
					"l.load",
					[]any{[]any{alSym("imm-type"), "f64"}, scOp, []any{alSym("imm-i"), 3}},
					st,
				)
			} else {
				return alCons(uv, st)
			}
		}()
		rv := []any{alSym("var"), alHead(fr)}
		uargs := func() any { if (si == 1) { return []any{[]any{alSym("imm-sym"), alTail(site)}, rv, nth(2, args), nth(3, args)} }; return []any{[]any{alSym("imm-sym"), alTail(site)}, nth(1, args), rv} }()
		return xaAirH2lEmitInst(xaAirMkInst(dsts, "call.rt", uargs, facts, src, attrs), alTail(fr))
	}
}

// Specialize runtime container and byte operations before trying the numeric paths.
// local
func xaAirH2lLowerRtAccess(ins any, dsts any, origArgs any, args any, facts any, src any, attrs any, valtbl any, blocks any, st0 any, kmap any, dst any, ak1 any, ak2 any, cname any, tvk any, tvk0 any, blop any, cpred any) any {
	if alTruthy(xaAirH2lF64vRedP(cname, args, dst, valtbl)) {
		return xaAirH2lEmitF64vRed(cname, args, dst, facts, attrs, st0)
	} else if (!(xaAirH2lF64vScSite(cname, args, dst, valtbl) == nil)) {
		return xaAirH2lEmitF64vSc(
			xaAirH2lF64vScSite(cname, args, dst, valtbl),
			ins,
			dsts,
			origArgs,
			args,
			facts,
			src,
			attrs,
			kmap,
			st0,
		)
	} else if (alEqual(cname, "rt_b_map_has") &&
		(xaListLen(args) == 3) &&
		(!(dst == nil)) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, "map")) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(2, args), kmap, valtbl, blocks, "symbol"))) {
		return xaAirH2lLowerMapHasOp(origArgs, args, st0, kmap, dst, ak1, ak2)
	} else if (alEqual(cname, "rt_b_numberp") &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
		if alTruthy(xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)) {
			return xaAirH2lEmitDst(dst, "val", "h.const", []any{[]any{alSym("imm-t")}}, nil, st0)
		} else {
			return xaAirH2lEmitNumberp(nth(1, args), dst, st0)
		}
	} else if ((!(dst == nil)) &&
		(!(xaAirH2lVsLenKnown(dst, st0) == nil)) &&
		(alTruthy(xaAirH2lVsTlenRtP(cname)) || alEqual(cname, "rt_b_len")) &&
		(xaListLen(args) == 2)) {
		return xaAirH2lEmitConstLen(xaAirH2lVsLenKnown(dst, st0), dst, st0)
	} else if ((!(xaAirH2lTvecLenKind(cname) == nil)) &&
		(xaListLen(args) == 2) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		(!(dst == nil)) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, xaAirH2lTvecLenKind(cname)))) {
		return xaAirH2lLowerRtTvecLen(origArgs, args, st0, kmap, dst, ak1, cname)
	} else if ((!(tvk == nil)) &&
		(((!(dst == nil)) && alTruthy(xaSbHasP(dst, xaAirH2lStElidebox(st0)))) ||
			alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, xaAirH2lTvecKindStr(tvk))))) {
		return xaAirH2lLowerRtTvecRef(
			origArgs,
			args,
			facts,
			attrs,
			valtbl,
			blocks,
			st0,
			kmap,
			dst,
			ak1,
			ak2,
			cname,
			tvk,
			tvk0,
		)
	} else if (alEqual(cname, "rt_b_len") &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
		return xaAirH2lLowerRtLen(
			ins,
			dsts,
			origArgs,
			args,
			facts,
			src,
			attrs,
			valtbl,
			st0,
			kmap,
			dst,
			ak1,
			cname,
		)
	} else if (alEqual(cname, "rt_b_nth") &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(2, args), kmap, valtbl, blocks, "pair")) &&
		alTruthy(func() any {
			c := xaAirH2lConstFixnum(nth(1, args), valtbl, blocks)
			return (pairp(c) && (alTail(c) >= 0) && (alTail(c) <= 3))
		}())) {
		return xaAirH2lEmitNth(
			alTail(xaAirH2lConstFixnum(nth(1, args), valtbl, blocks)),
			nth(2, args),
			dst,
			st0,
		)
	} else if (alEqual(cname, "rt_b_at") &&
		(xaListLen(args) == 3) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val")) {
		return xaAirH2lLowerRtAt(
			ins,
			dsts,
			origArgs,
			args,
			facts,
			src,
			attrs,
			valtbl,
			blocks,
			st0,
			kmap,
			dst,
			ak1,
			ak2,
		)
	} else if ((!(dst == nil)) &&
		(!(xaAirH2lPackedSetKind(cname) == nil)) &&
		(xaListLen(args) == 4) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(3, args), valtbl), "val")) {
		ek := xaAirH2lPackedSetKind(cname)
		kv := xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, xaAirH2lTvecKindStr(ek))
		ki := xaAirH2lArgFixP(2, ak2, origArgs, args, kmap, valtbl, blocks)
		kx := func() any { if alTruthy(xaAirH2lTvecFloatP(ek)) { return xaAirH2lArgKindP(3, nil, origArgs, args, kmap, "f64") }; return xaAirH2lArgFixP(3, nil, origArgs, args, kmap, valtbl, blocks) }()
		return xaAirH2lEmitPackedSet(ek, args, kv, ki, kx, dst, st0)
	} else if ((!(dst == nil)) &&
		(xaWordU8setWidth(cname) > 0) &&
		(xaListLen(args) == 4) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(3, args), valtbl), "val")) {
		w := xaWordU8setWidth(cname)
		kv := xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "u8-vec")
		ck := xaAirH2lConstNonnegIdx(
			nth(2, args),
			nil,
			xaAirH2lConstFixnum(nth(2, args), valtbl, blocks),
			268435450,
		)
		ki := alOr(
			(!(ck == nil)),
			func() any {
				return xaAirH2lArgFixP(2, ak2, origArgs, args, kmap, valtbl, blocks)
			},
		)
		kx := xaAirH2lArgFixP(3, nil, origArgs, args, kmap, valtbl, blocks)
		return xaAirH2lWordEmitU8set(w, args, kv, ki, kx, ck, dst, st0)
	} else if (alEqual(cname, "rt_fbip_strbuf_push_byte") &&
		(!(dst == nil)) &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val")) {
		return xaAirH2lLowerRtPushByte(origArgs, args, valtbl, blocks, st0, kmap, dst, ak1, ak2)
	} else if alTruthy(xaAirH2lWordF2bP(cname, args, valtbl, dst)) {
		return xaAirH2lWordEmitF2b(
			nth(1, args),
			xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "f64"),
			dst,
			st0,
		)
	} else if alTruthy(xaAirH2lWordBitopP(cname, args, valtbl, dst)) {
		return xaAirH2lWordEmitBitop(
			cname,
			nth(1, args),
			xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks),
			dst,
			st0,
		)
	} else if alTruthy(xaAirH2lWordB2fP(cname, args, valtbl)) {
		return xaAirH2lWordEmitB2f(
			nth(1, args),
			xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks),
			dst,
			facts,
			attrs,
			st0,
		)
	} else if alTruthy(xaAirH2lWordF64P(cname, args, valtbl)) {
		return xaAirH2lWordEmitF64(
			cname,
			args,
			origArgs,
			ak1,
			ak2,
			kmap,
			valtbl,
			blocks,
			dst,
			facts,
			attrs,
			st0,
		)
	} else if alTruthy(xaAirH2lWordP(cname, args, origArgs, ak1, kmap, valtbl, dst)) {
		return xaAirH2lWordEmit(cname, args, origArgs, ak1, ak2, kmap, valtbl, blocks, dst, st0)
	} else if alTruthy(xaWordU64CallP(cname, args, dst, valtbl)) {
		return xaWordU64Emit(cname, args, origArgs, kmap, valtbl, blocks, dst, st0)
	} else if (alEqual(cname, "rt_b_bytes_skip_ws") &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(1, args), kmap, valtbl, blocks, "string"))) {
		return xaAirH2lLowerRtSkipWs(origArgs, args, valtbl, blocks, st0, kmap, dst, ak1, ak2)
	} else {
		return xaAirH2lLowerRtNumber(
			ins,
			dsts,
			origArgs,
			args,
			facts,
			src,
			attrs,
			valtbl,
			blocks,
			st0,
			kmap,
			dst,
			ak1,
			cname,
			blop,
			cpred,
		)
	}
}

// Resolve the eligible runtime callee and carry its kind and unboxed-f64 hints into specialization.
// local
func xaAirH2lLowerRtCall(ins any, dsts any, origArgs any, args any, facts any, src any, attrs any, valtbl any, blocks any, st0 any, kmap any, dst any, ak1 any, ak2 any) any {
	cname := alStr(xaAirVOpArg1(nth(0, args)))
	f64Name := stringEqAt(cname, 0, "rt_b_f64_")
	blop := func() any { if alTruthy(f64Name) { return xaAirH2lF64BinLop(cname) }; return nil }()
	cpred := func() any { if alTruthy(f64Name) { return xaAirH2lF64CmpPred(cname) }; return nil }()
	tvk0 := xaAirH2lTvecRefKind(cname, args, origArgs, dsts, attrs, kmap, valtbl)
	tvk := func() any {
		if ((tvk0 == nil) &&
			(!(dst == nil)) &&
			(xaListLen(args) == 3) &&
			(alEqual(cname, "rt_b_at") || alEqual(cname, "rt_b_f64_vec_ref")) &&
			alTruthy(xaSbHasP(dst, xaAirH2lStElidebox(st0)))) {
			return alSym("f64")
		} else {
			return tvk0
		}
	}()
	return xaAirH2lLowerRtAccess(
		ins,
		dsts,
		origArgs,
		args,
		facts,
		src,
		attrs,
		valtbl,
		blocks,
		st0,
		kmap,
		dst,
		ak1,
		ak2,
		cname,
		tvk,
		tvk0,
		blop,
		cpred,
	)
}

// Specialize arithmetic and comparisons, or emit the runtime or unchanged instruction fallback.
// local
func xaAirH2lLowerArithOrRt(ins any, op any, dsts any, origArgs any, args any, facts any, src any, attrs any, valtbl any, blocks any, st0 any, kmap any, dst any, hasA0 any, hasA1 any, ak0 any, ak1 any) any {
	fxP := stringEqAt(op, 0, "h.fx.")
	gai := func() any { if alTruthy(fxP) { return nil }; return xaAirH2lGenArithInfoAttrs(op, attrs) }()
	gci := func() any { if alTruthy(fxP) { return nil }; return xaAirH2lGenCmpInfo(op) }()
	if ((alTruthy(fxP) &&
			((!(xaAirH2lFxBinLOp(op) == nil)) ||
				(!(xaAirH2lFxCmpLOp(op) == nil)) ||
				alEqual(op, "h.fx.mul") ||
				alEqual(op, "h.fx.shl") ||
				alEqual(op, "h.fx.shr") ||
				alEqual(op, "h.fx.div") ||
				alEqual(op, "h.fx.mod"))) ||
		(!(gai == nil)) ||
		(!(gci == nil)) ||
		alEqual(op, "h.div") ||
		alEqual(op, "h.mod")) {
		aConst := func() any { if alTruthy(hasA0) { return xaAirH2lConstFixnum(nth(0, args), valtbl, blocks) }; return nil }()
		bConst := func() any { if alTruthy(hasA1) { return xaAirH2lConstFixnum(nth(1, args), valtbl, blocks) }; return nil }()
		kfix0 := alOr(
			(!(aConst == nil)),
			func() any {
				return xaAirH2lArgFixP(0, ak0, origArgs, args, kmap, valtbl, blocks)
			},
		)
		kfix1 := alOr(
			(!(bConst == nil)),
			func() any {
				return xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)
			},
		)
		dvp := func() any { if (alEqual(op, "h.fx.eq") && (!(dst == nil))) { return xaAirH2lFxEq0Mod(origArgs, args, aConst, bConst, valtbl, blocks, xaAirH2lStSubst(st0)) }; return nil }()
		if (!(dvp == nil)) {
			return xaAirH2lEmitFxDivisible(alHead(dvp), alTail(dvp), dst, st0)
		} else if (!(gai == nil)) {
			return xaAirH2lEmitGenArith(gai, nth(0, args), nth(1, args), dst, kfix0, kfix1, aConst, bConst, st0)
		} else if (!(gci == nil)) {
			return xaAirH2lEmitGenCmp(gci, nth(0, args), nth(1, args), dst, kfix0, kfix1, aConst, bConst, st0)
		} else if (alEqual(op, "h.div") || alEqual(op, "h.mod")) {
			return xaAirH2lEmitGenDivmod(
				alEqual(op, "h.div"),
				nth(0, args),
				nth(1, args),
				dst,
				kfix0,
				kfix1,
				aConst,
				bConst,
				st0,
			)
		} else {
			return xaAirH2lEmitFx(op, nth(0, args), nth(1, args), dst, attrs, kfix0, kfix1, aConst, bConst, st0)
		}
	} else {
		rtn := xaAirH2lRtOpName(op, args)
		if (rtn == nil) {
			return xaAirH2lEmitInst(
				func() any { if alEq(args, origArgs) { return ins }; return xaAirMkInst(dsts, xaAirInstOp(ins), args, facts, src, attrs) }(),
				st0,
			)
		} else {
			br := xaAirH2lBoxI64IdxOp(op, args, valtbl, st0)
			rargs := alHead(br)
			st1 := alTail(br)
			rattrs := xaAirH2lReuseAttrs(op, attrs)
			return xaAirH2lEmitFacts(
				dsts,
				"call.rt",
				alCons([]any{alSym("imm-sym"), rtn}, rargs),
				facts,
				rattrs,
				st1,
			)
		}
	}
}

// Legalize container reads and f64 boxing, then dispatch runtime calls and arithmetic.
func xaAirH2lInstSlow(ins any, op any, dsts any, origArgs any, args any, facts any, src any, attrs any, valtbl any, blocks any, st0 any) any {
	kmap := xaAirH2lStKmap(st0)
	dst := func() any { if pairp(dsts) { return nth(0, alHead(dsts)) }; return nil }()
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	hasA0 := pairp(args)
	hasA1 := alAnd(hasA0, func() any { return pairp(alTail(args)) })
	ak0 := func() any { if (attrs == nil) { return nil }; return alTail(xaAirVGetAttr(attrs, "k0")) }()
	ak1 := func() any { if (attrs == nil) { return nil }; return alTail(xaAirVGetAttr(attrs, "k1")) }()
	ak2 := func() any { if (attrs == nil) { return nil }; return alTail(xaAirVGetAttr(attrs, "k2")) }()
	if (alEqual(op, "h.vec.len") && (!(xaAirH2lVsLenKnown(dst, st0) == nil))) {
		return xaAirH2lEmitConstLen(xaAirH2lVsLenKnown(dst, st0), dst, st0)
	} else if (alEqual(op, "h.vec.len") &&
		alTruthy(hasA0) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(0, args), kmap, valtbl, blocks, "vec"))) {
		return xaAirH2lLowerVecLenOp(origArgs, args, valtbl, st0, kmap, dst, hasA0, ak0)
	} else if (alEqual(op, "h.vec.ref") &&
		alTruthy(hasA0) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(0, args), kmap, valtbl, blocks, "vec"))) {
		return xaAirH2lLowerVecRefOp(origArgs, args, valtbl, blocks, st0, kmap, dst, hasA0, ak0, ak1)
	} else if (alEqual(op, "h.str.len") &&
		alTruthy(hasA0) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(0, args), kmap, valtbl, blocks, "string"))) {
		return xaAirH2lLowerStrLenOp(origArgs, args, st0, kmap, dst, hasA0, ak0)
	} else if (alEqual(op, "h.str.byte") &&
		alTruthy(hasA0) &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(0, args), kmap, valtbl, blocks, "string"))) {
		return xaAirH2lLowerStrByteOp(origArgs, args, valtbl, blocks, st0, kmap, dst, hasA0, ak0, ak1)
	} else if (alEqual(op, "h.map.get") &&
		(alEqual(ak0, "map") ||
			(pairp(origArgs) && alTruthy(xaAirH2lOpIsKindP(nth(0, origArgs), kmap, "map"))) ||
			(alTruthy(hasA0) && alTruthy(xaAirH2lOpIsKindP(nth(0, args), kmap, "map"))))) {
		return xaAirH2lLowerMapGetOp(origArgs, args, valtbl, blocks, st0, kmap, dst, hasA1, ak1)
	} else if (alEqual(op, "h.f64.box") &&
		(xaListLen(args) == 1) &&
		alEqual(xaAirVOpType(nth(0, args), valtbl), "f64") &&
		((d0ty == nil) || alEqual(d0ty, "val"))) {
		return xaAirH2lLowerF64BoxOp(dsts, args, facts, attrs, st0, dst)
	} else if (alEqual(op, "h.f64.unbox") &&
		(xaListLen(args) == 1) &&
		alEqual(xaAirVOpType(nth(0, args), valtbl), "val") &&
		alEqual(d0ty, "f64") &&
		alTruthy(xaAirH2lOpMayBeKindP(nth(0, args), kmap, valtbl, blocks, "f64"))) {
		return xaAirH2lLowerF64UnboxOp(origArgs, args, st0, kmap, dst, hasA0, ak0)
	} else if (alEqual(op, "call.rt") &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		((d0ty == nil) || alEqual(d0ty, "val")) &&
		pairp(args) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym")) &&
		alTruthy(func() any {
			cn := alStr(xaAirVOpArg1(nth(0, args)))
			ca := xaAirVGetAttr(attrs, "cap")
			return alAnd(
				((ca == nil) || alEqual(alStr(alTail(ca)), "ffi")),
				func() any {
					return alOr(
						xaAirH2lFfiF64ReadP(cn, args, valtbl),
						func() any {
							return alOr(
								xaAirH2lFfiF64WriteP(cn, args, valtbl),
								func() any {
									return xaAirH2lFfiF64DotP(cn, args, dst, valtbl)
								},
							)
						},
					)
				},
			)
		}())) {
		cn := alStr(xaAirVOpArg1(nth(0, args)))
		if alTruthy(xaAirH2lFfiF64ReadP(cn, args, valtbl)) {
			return xaAirH2lEmitFfiF64Read(
				alEqual(cn, "rt_ffi_read_f32"),
				args,
				origArgs,
				valtbl,
				blocks,
				kmap,
				dst,
				facts,
				attrs,
				st0,
			)
		} else if alTruthy(xaAirH2lFfiF64WriteP(cn, args, valtbl)) {
			return xaAirH2lEmitFfiF64Write(
				alEqual(cn, "rt_ffi_write_f32"),
				args,
				origArgs,
				valtbl,
				blocks,
				kmap,
				dst,
				attrs,
				st0,
			)
		} else {
			return xaAirH2lEmitFfiF64Dot(args, dst, facts, attrs, st0)
		}
	} else if (alEqual(op, "call.rt") &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		((d0ty == nil) || alEqual(d0ty, "val")) &&
		pairp(args) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym")) &&
		alTruthy(func() any {
			cn := alStr(xaAirVOpArg1(nth(0, args)))
			return alOr(
				alAnd(
					alEqual(cn, "rt_ffi_memcpy"),
					func() any {
						return alAnd(
							(xaListLen(args) == 4),
							func() any {
								return func() any {
									kc := xaAirH2lConstFixnum(nth(3, args), valtbl, blocks)
									return ((!(kc == nil)) && (alTail(kc) >= 0) && (alTail(kc) <= 64))
								}()
							},
						)
					},
				),
				func() any {
					return alAnd(
						alEqual(cn, "rt_ffi_copy_at"),
						func() any {
							return alAnd(
								(xaListLen(args) == 6),
								func() any {
									return func() any {
										kc := xaAirH2lConstFixnum(nth(5, args), valtbl, blocks)
										return ((!(kc == nil)) && (alTail(kc) >= 0) && (alTail(kc) <= 64))
									}()
								},
							)
						},
					)
				},
			)
		}())) {
		catP := alEqual(alStr(xaAirVOpArg1(nth(0, args))), "rt_ffi_copy_at")
		return xaAirH2lEmitFfiCopy(
			catP,
			args,
			origArgs,
			alTail(xaAirH2lConstFixnum(
				nth(func() any { if alTruthy(catP) { return 5 }; return 3 }(), args),
				valtbl,
				blocks,
			)),
			valtbl,
			blocks,
			kmap,
			dst,
			attrs,
			st0,
		)
	} else if (alEqual(op, "call.rt") &&
		((dsts == nil) || ((alTail(dsts) == nil) && ((d0ty == nil) || alEqual(d0ty, "val")))) &&
		pairp(args) &&
		(xaListLen(args) == 2) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym")) &&
		alTruthy(func() any {
			cn := alStr(xaAirVOpArg1(nth(0, args)))
			return (alEqual(cn, "rt_b_print") || alEqual(cn, "rt_b_print_err"))
		}()) &&
		alTruthy(xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "string"))) {
		cn := func() any { if alEqual(alStr(xaAirVOpArg1(nth(0, args))), "rt_b_print") { return "rt_b_print_str" }; return "rt_b_print_err_str" }()
		return xaAirH2lEmitInst(
			xaAirMkInst(
				dsts,
				"call.rt",
				[]any{[]any{alSym("imm-sym"), cn}, nth(1, args)},
				facts,
				src,
				attrs,
			),
			st0,
		)
	} else if (alEqual(op, "call.rt") &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		((d0ty == nil) || alEqual(d0ty, "val")) &&
		(xaAirVGetAttr(attrs, "cap") == nil) &&
		pairp(args) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym"))) {
		return xaAirH2lLowerRtCall(
			ins,
			dsts,
			origArgs,
			args,
			facts,
			src,
			attrs,
			valtbl,
			blocks,
			st0,
			kmap,
			dst,
			ak1,
			ak2,
		)
	} else {
		return xaAirH2lLowerArithOrRt(
			ins,
			op,
			dsts,
			origArgs,
			args,
			facts,
			src,
			attrs,
			valtbl,
			blocks,
			st0,
			kmap,
			dst,
			hasA0,
			hasA1,
			ak0,
			ak1,
		)
	}
}

// Skip a read replaced by a dominating one, fold a decided length comparison ('t / 'f), or lower normally (nil).
// local
func xaAirH2lVsAction(dsts any, vs any) any {
	if ((!(vs == nil)) && pairp(dsts) && (alTail(dsts) == nil)) {
		dst := alHead(alHead(dsts))
		if alTruthy(xaSbHasP(dst, alVecRef(vs, 0))) {
			return alSym("skip")
		} else {
			return xaSbGetVal(dst, alVecRef(vs, 5))
		}
	} else {
		return nil
	}
}

// True when operand list `args` references SSA variable `vn`.
// local
func xaAirH2lArgsHasVarP(args any, vn any) any {
	if (args == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), vn)) {
		return true
	} else {
		return xaAirH2lArgsHasVarP(alTail(args), vn)
	}
}

// True when `insts[j..lim)` reaches an `h.fx.*` instruction consuming `dst` after only pure non-trapping `h.const`/`copy` ops.
// local
func xaAirH2lFxNextP(insts any, j any, lim any, dst any) any {
	if (j >= lim) {
		return nil
	} else {
		ni := alVecRef(insts, j)
		nop := alStr(xaAirInstOp(ni))
		if (alEqual(nop, "h.const") || alEqual(nop, "h.copy") || alEqual(nop, "l.copy")) {
			return xaAirH2lFxNextP(insts, alWrap((j + 1)), lim, dst)
		} else if (alTruthy(stringEqAt(nop, 0, "h.fx.")) &&
			((!(xaAirH2lFxBinLOp(nop) == nil)) ||
				(!(xaAirH2lFxCmpLOp(nop) == nil)) ||
				alEqual(nop, "h.fx.mul") ||
				alEqual(nop, "h.fx.shl") ||
				alEqual(nop, "h.fx.shr") ||
				alEqual(nop, "h.fx.div") ||
				alEqual(nop, "h.fx.mod")) &&
			alTruthy(xaAirH2lArgsHasVarP(xaAirInstArgs(ni), dst))) {
			return true
		} else {
			return nil
		}
	}
}

// Tag an `rt_b_i64_vec_ref` call with transient `fxuse` when its result is immediately consumed by `h.fx.*`
// (after only pure constants/copies) and the receiver may be an `i64-vec`, so out-of-range lanes trap `int` directly.
func xaAirH2lMaybeFxuseInst(ins any, insts any, i any, n any, valtbl any, blocks any, st any) any {
	op := alStr(xaAirInstOp(ins))
	dsts := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	if (alEqual(op, "call.rt") &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		(!(nth(0, alHead(dsts)) == nil)) &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, args))), "rt_b_i64_vec_ref") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
		alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
		alTruthy(xaAirH2lOpMayBeKindP(
			xaAirH2lSubstOp(nth(1, args), xaAirH2lStSubst(st)),
			xaAirH2lStKmap(st),
			valtbl,
			blocks,
			"i64-vec",
		)) &&
		alTruthy(xaAirH2lFxNextP(
			insts,
			alWrap((i + 1)),
			func() any { if (alWrap((i + 6)) < n) { return alWrap((i + 6)) }; return n }(),
			nth(0, alHead(dsts)),
		))) {
		return xaAirMkInst(
			dsts,
			xaAirInstOp(ins),
			args,
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			alCons([]any{"fxuse", true}, xaAirInstAttrs(ins)),
		)
	} else {
		return ins
	}
}

