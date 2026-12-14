// [Alien pure view (go) | 157 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Straight-line proof that caller-saved GPR `r` (`0..7`) is overwritten before read at the start of `xs` (never crosses branches/calls/labels).
// local
func xaBeA64SwRegDeadBodyP(xs any, r any, fuel any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepKillsGprP(ins, r)) {
			return true
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("svc"), alSym("brk"):
				return true
			default:
				return nil
			}
		}()) {
			return nil
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, r)) {
			return xaBeA64SwRegDeadBodyP(alTail(xs), r, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Skip leading labels at a target tail and test whether caller-saved GPR `r` is overwritten before any read.
// local
func xaBeA64SwRegDeadAtP(xs any, r any) any {
	body := xaBeA64PeepFirstNonlblTail(xs)
	if (body == nil) {
		return nil
	} else {
		return xaBeA64SwRegDeadBodyP(body, r, 8)
	}
}

// Return true if any restore `(mov-rr _ s)` in `rs` reads GPR `r`.
// local
func xaBeA64SwRestoresReadP(rs any, r any) any {
	if (rs == nil) {
		return nil
	} else if (alEq(alHead(alHead(rs)), alSym("mov-rr")) && (nth(2, alHead(rs)) == r)) {
		return true
	} else {
		return xaBeA64SwRestoresReadP(alTail(rs), r)
	}
}

// Drop dead caller-saved (`x0..x7`) rename restores whose destination is proven overwritten before read at `target-xs`.
// local
func xaBeA64SwPruneRestores(rs any, targetXs any, acc any) any {
	if (rs == nil) {
		return reverse(acc)
	} else if (targetXs == nil) {
		return xaAppendFast(reverse(acc), rs)
	} else {
		ins := alHead(rs)
		r1 := alTail(rs)
		if (alEq(alHead(ins), alSym("mov-rr")) &&
			(nth(1, ins) >= 0) &&
			(nth(1, ins) <= 7) &&
			(!(alTruthy(xaBeA64SwRestoresReadP(r1, nth(1, ins))))) &&
			alTruthy(xaBeA64SwRegDeadAtP(targetXs, nth(1, ins)))) {
			return xaBeA64SwPruneRestores(r1, targetXs, acc)
		} else {
			return xaBeA64SwPruneRestores(r1, targetXs, alCons(ins, acc))
		}
	}
}

// Emit rewritten hoisted prefix, shared `.Lsw_*` / `.Lswp_*` direct, split, 2-way, inverted-split, and framed stubs.
// If a `'framed` branch targets `rem-lbl` (with identical `restores`), it jumps directly to shared `fall-lbl` on `pro`.
func xaBeA64SwRewritePfx(xs any, pro any, remLbl any, fallLbl any, fallRestores any, fullRest any, stubLblM any, hrefM any, cmod any, pfxAcc any, stubsAcc any) any {
	if (xs == nil) {
		return []any{reverse(pfxAcc), reverse(stubsAcc), hrefM, cmod}
	} else {
		it := alHead(xs)
		if alEq(alHead(it), alSym("sw-br")) {
			brIns := nth(1, it)
			tgt := nth(2, it)
			stub := nth(3, it)
			stag := func() any { if pairp(stub) { return alHead(stub) }; return nil }()
			hc := alGet(hrefM, tgt)
			href1 := func() any { if alEq(stag, alSym("framed")) { return hrefM }; return alPut(hrefM, tgt, func() any { if (hc == nil) { return 1 }; return alWrap((hc + 1)) }()) }()
			if alEq(stag, alSym("framed")) {
				if ((!(remLbl == nil)) &&
					(!(fallLbl == nil)) &&
					alEqual(nth(1, stub), remLbl) &&
					alEqual(nth(2, stub), fallRestores)) {
					return xaBeA64SwRewritePfx(
						alTail(xs),
						pro,
						remLbl,
						fallLbl,
						fallRestores,
						fullRest,
						stubLblM,
						href1,
						cmod,
						alCons(xaBeA64SwRetargetBr(brIns, fallLbl), pfxAcc),
						stubsAcc,
					)
				} else {
					lp := xaCmodLabel(".Lswp_", cmod)
					plbl := alHead(lp)
					cmod1 := alTail(lp)
					rm1 := xaBeA64SwPruneRestores(nth(2, stub), xaBeA64SwFindLblTail(fullRest, nth(1, stub)), nil)
					st1 := alCons([]any{alSym("b"), nth(1, stub)}, xaRevPrepend(rm1, xaRevPrepend(pro, alCons([]any{alSym("lbl"), plbl}, stubsAcc))))
					return xaBeA64SwRewritePfx(
						alTail(xs),
						pro,
						remLbl,
						fallLbl,
						fallRestores,
						fullRest,
						stubLblM,
						href1,
						cmod1,
						alCons(xaBeA64SwRetargetBr(brIns, plbl), pfxAcc),
						st1,
					)
				}
			} else if alEq(stag, alSym("split")) {
				lp := xaCmodLabel(".Lsw_", cmod)
				slbl := alHead(lp)
				cmod1 := alTail(lp)
				lp2 := xaCmodLabel(".Lswp_", cmod1)
				plbl := alHead(lp2)
				cmod2 := alTail(lp2)
				rm1 := xaBeA64SwPruneRestores(nth(5, stub), xaBeA64SwFindLblTail(fullRest, nth(3, stub)), nil)
				st1 := xaRevPrepend(
					nth(4, stub),
					alCons(xaBeA64SwRetargetBr(nth(2, stub), plbl), xaRevPrepend(nth(1, stub), alCons([]any{alSym("lbl"), slbl}, stubsAcc))),
				)
				st2 := alCons([]any{alSym("b"), nth(3, stub)}, xaRevPrepend(rm1, xaRevPrepend(pro, alCons([]any{alSym("lbl"), plbl}, st1))))
				return xaBeA64SwRewritePfx(
					alTail(xs),
					pro,
					remLbl,
					fallLbl,
					fallRestores,
					fullRest,
					stubLblM,
					href1,
					cmod2,
					alCons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc),
					st2,
				)
			} else if alEq(stag, alSym("exit2")) {
				lp := xaCmodLabel(".Lsw_", cmod)
				slbl := alHead(lp)
				cmod1 := alTail(lp)
				em := xaBeA64SwEmitSteps(
					nth(1, stub),
					pro,
					cmod1,
					map[any]any{},
					[]any{[]any{alSym("lbl"), slbl}},
					stubsAcc,
				)
				st1 := xaRevPrepend(nth(2, stub), nth(0, em))
				sa1 := xaAppendFast(st1, nth(1, em))
				return xaBeA64SwRewritePfx(
					alTail(xs),
					pro,
					remLbl,
					fallLbl,
					fallRestores,
					fullRest,
					stubLblM,
					href1,
					nth(2, em),
					alCons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc),
					sa1,
				)
			} else if alEq(stag, alSym("inv-split")) {
				lp := xaCmodLabel(".Lsw_", cmod)
				slbl := alHead(lp)
				cmod1 := alTail(lp)
				lp2 := xaCmodLabel(".Lswp_", cmod1)
				plbl := alHead(lp2)
				cmod2 := alTail(lp2)
				rm1 := xaBeA64SwPruneRestores(nth(3, stub), xaBeA64SwFindLblTail(fullRest, nth(1, stub)), nil)
				em := xaBeA64SwEmitSteps(
					nth(2, stub),
					pro,
					cmod2,
					map[any]any{},
					[]any{[]any{alSym("lbl"), slbl}},
					stubsAcc,
				)
				st1 := alCons([]any{alSym("b"), plbl}, nth(0, em))
				sa1 := xaAppendFast(st1, nth(1, em))
				sa2 := alCons([]any{alSym("b"), nth(1, stub)}, xaRevPrepend(rm1, xaRevPrepend(pro, alCons([]any{alSym("lbl"), plbl}, sa1))))
				return xaBeA64SwRewritePfx(
					alTail(xs),
					pro,
					remLbl,
					fallLbl,
					fallRestores,
					fullRest,
					stubLblM,
					href1,
					nth(2, em),
					alCons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc),
					sa2,
				)
			} else {
				key := alCons(tgt, stub)
				if alHas(stubLblM, key) {
					return xaBeA64SwRewritePfx(
						alTail(xs),
						pro,
						remLbl,
						fallLbl,
						fallRestores,
						fullRest,
						stubLblM,
						href1,
						cmod,
						alCons(xaBeA64SwRetargetBr(brIns, alGet(stubLblM, key)), pfxAcc),
						stubsAcc,
					)
				} else {
					lp := xaCmodLabel(".Lsw_", cmod)
					slbl := alHead(lp)
					cmod1 := alTail(lp)
					st1 := xaRevPrepend(stub, alCons([]any{alSym("lbl"), slbl}, stubsAcc))
					return xaBeA64SwRewritePfx(
						alTail(xs),
						pro,
						remLbl,
						fallLbl,
						fallRestores,
						fullRest,
						alPut(stubLblM, key, slbl),
						href1,
						cmod1,
						alCons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc),
						st1,
					)
				}
			}
		} else {
			return xaBeA64SwRewritePfx(
				alTail(xs),
				pro,
				remLbl,
				fallLbl,
				fallRestores,
				fullRest,
				stubLblM,
				hrefM,
				cmod,
				alCons(it, pfxAcc),
				stubsAcc,
			)
		}
	}
}

// Build the set of original exit labels rendered completely dead after hoisting (all refs hoisted, no fall-in, no inner lbl).
func xaBeA64SwDeadLbls(ks any, hrefM any, refM any, fallM any, cleanM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		l := alHead(ks)
		hc := alGet(hrefM, l)
		rc := alGet(refM, l)
		eb := alGet(cleanM, l)
		return xaBeA64SwDeadLbls(
			alTail(ks),
			hrefM,
			refM,
			fallM,
			cleanM,
			func() any {
				if (alTruthy(xaBeA64PeepLocalLblP(l)) &&
					(!(alHas(fallM, l))) &&
					(!(eb == nil)) &&
					(alEq(nth(0, eb), alSym("ret")) ||
						alEq(nth(0, eb), alSym("tail")) ||
						alEq(nth(0, eb), alSym("trap"))) &&
					(!(alTruthy(nth(4, eb)))) &&
					(!(hc == nil)) &&
					(!(rc == nil)) &&
					(hc == rc)) {
					return alPut(acc, l, true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Strip completely dead single-block exit bodies for labels in `dead-m` from `rem`, stopping before any other `(lbl ...)`.
func xaBeA64SwDropDeadExits(xs any, deadM any, skipping any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alTruthy(skipping) && alEq(op, alSym("lbl"))) {
			if alHas(deadM, nth(1, ins)) {
				return xaBeA64SwDropDeadExits(alTail(xs), deadM, true, acc)
			} else {
				return xaBeA64SwDropDeadExits(alTail(xs), deadM, nil, alCons(ins, acc))
			}
		} else if alTruthy(skipping) {
			isEnd := (alEq(op, alSym("ret")) ||
				alEq(op, alSym("b")) ||
				alEq(op, alSym("b-far")) ||
				alEq(op, alSym("brk")) ||
				alEq(op, alSym("br")))
			return xaBeA64SwDropDeadExits(alTail(xs), deadM, (!alTruthy(isEnd)), acc)
		} else if (alEq(op, alSym("lbl")) && alHas(deadM, nth(1, ins))) {
			return xaBeA64SwDropDeadExits(alTail(xs), deadM, true, acc)
		} else {
			return xaBeA64SwDropDeadExits(alTail(xs), deadM, nil, alCons(ins, acc))
		}
	}
}

// Scan a pure entry loop starting at `(lbl hdr)` up to `(b hdr)` (<= 32 pure ops, zero `x16`/`x17`/`x19..x28`),
// returning `(list loop-insns int-lbl-m br-tgts)` or nil.
func xaBeA64SwScanPureLoop(xs any, hdr any, k any, intM any, tgts any, acc any) any {
	if ((xs == nil) || (k > 32)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alEq(op, alSym("b")) && alEqual(nth(1, ins), hdr)) {
			return []any{reverse(alCons(ins, acc)), intM, tgts}
		} else if (alEq(op, alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			return xaBeA64SwScanPureLoop(
				alTail(xs),
				hdr,
				alWrap((k + 1)),
				alPut(intM, nth(1, ins), true),
				tgts,
				alCons(ins, acc),
			)
		} else if (!(xaBeA64SwBrInfo(ins) == nil)) {
			bi := xaBeA64SwBrInfo(ins)
			rr := nth(1, bi)
			tgt := nth(2, bi)
			if ((!alTruthy(xaBeA64PeepLocalLblP(tgt))) ||
				((rr >= 0) && (!((alWrap(alShl(1, rr)) & 536805376) == 0)))) {
				return nil
			} else {
				return xaBeA64SwScanPureLoop(
					alTail(xs),
					hdr,
					alWrap((k + 1)),
					intM,
					alCons(tgt, tgts),
					alCons(ins, acc),
				)
			}
		} else {
			pi := xaBeA64SwPureInfo(ins)
			if ((!(pi == nil)) && ((alHead(pi) & 536805376) == 0) && ((alTail(pi) & 536805376) == 0)) {
				return xaBeA64SwScanPureLoop(alTail(xs), hdr, alWrap((k + 1)), intM, tgts, alCons(ins, acc))
			} else {
				return nil
			}
		}
	}
}

// Find the instruction list immediately following `(lbl tgt)` in `xs`, or nil.
func xaBeA64SwFindLblTail(xs any, tgt any) any {
	if (xs == nil) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("lbl")) && alEqual(nth(1, alHead(xs)), tgt)) {
		return alTail(xs)
	} else {
		return xaBeA64SwFindLblTail(alTail(xs), tgt)
	}
}

// Classify every branch target of a pure entry loop into internal, frameless exit (direct, `'exit2`, or `'inv-split`),
// or framed target (`<= 2`); returns `(list ok-p exit-stubs-m framed-lbls)` or nil.
func xaBeA64SwClassifyLoopTgts(tgts any, intM any, ex2M any, fullRest any, x16Ok any, x17Ok any, exitM any, frM any, frCnt any) any {
	if (tgts == nil) {
		if ((alLen(exitM) >= 1) && (frCnt <= 2)) {
			return []any{true, exitM, frM}
		} else {
			return nil
		}
	} else {
		tgt := alHead(tgts)
		if (alHas(intM, tgt) || alHas(exitM, tgt) || alHas(frM, tgt)) {
			return xaBeA64SwClassifyLoopTgts(alTail(tgts), intM, ex2M, fullRest, x16Ok, x17Ok, exitM, frM, frCnt)
		} else if alHas(ex2M, tgt) {
			st := xaBeA64SwBuildStubR6(alGet(ex2M, tgt), map[any]any{}, nil, 536608768, nil, nil)
			if (st == nil) {
				return nil
			} else {
				return xaBeA64SwClassifyLoopTgts(
					alTail(tgts),
					intM,
					ex2M,
					fullRest,
					x16Ok,
					x17Ok,
					alPut(exitM, tgt, st),
					frM,
					frCnt,
				)
			}
		} else {
			ltail := func() any {
				if ((alTruthy(x16Ok) || alTruthy(xaBeA64SwLblScratchDeadP(fullRest, tgt, 16))) &&
					(alTruthy(x17Ok) || alTruthy(xaBeA64SwLblScratchDeadP(fullRest, tgt, 17)))) {
					return xaBeA64SwFindLblTail(fullRest, tgt)
				} else {
					return nil
				}
			}()
			inv := func() any { if (ltail == nil) { return nil }; return xaBeA64SwParseInvSplit(tgt, ltail, 0, nil, nil, 0, ex2M) }()
			invSt := func() any { if (inv == nil) { return nil }; return xaBeA64SwBuildStubR6(inv, map[any]any{}, nil, 536608768, nil, nil) }()
			if (!(invSt == nil)) {
				return xaBeA64SwClassifyLoopTgts(
					alTail(tgts),
					intM,
					ex2M,
					fullRest,
					x16Ok,
					x17Ok,
					alPut(exitM, tgt, invSt),
					frM,
					frCnt,
				)
			} else if ((frCnt < 2) && (!(ltail == nil))) {
				return xaBeA64SwClassifyLoopTgts(
					alTail(tgts),
					intM,
					ex2M,
					fullRest,
					x16Ok,
					x17Ok,
					exitM,
					alPut(frM, tgt, true),
					alWrap((frCnt + 1)),
				)
			} else {
				return nil
			}
		}
	}
}

// Allocate fresh `.Lswl_*`/`.Lsw_*`/`.Lswp_*` labels for a cloned pure entry loop.
func xaBeA64SwAllocLblMap(ks any, pfx any, cmod any, m any) any {
	if (ks == nil) {
		return alCons(m, cmod)
	} else {
		lp := xaCmodLabel(pfx, cmod)
		nl := alHead(lp)
		return xaBeA64SwAllocLblMap(alTail(ks), pfx, alTail(lp), alPut(m, alHead(ks), nl))
	}
}

// Rewrite labels and branch targets inside a cloned pure entry loop using `lmap`.
func xaBeA64SwCloneLoopInsns(xs any, lmap any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return xaBeA64SwCloneLoopInsns(
				alTail(xs),
				lmap,
				alCons([]any{alSym("lbl"), alGet(lmap, nth(1, ins))}, acc),
			)
		} else if alEq(op, alSym("b")) {
			return xaBeA64SwCloneLoopInsns(
				alTail(xs),
				lmap,
				alCons([]any{alSym("b"), alGet(lmap, nth(1, ins))}, acc),
			)
		} else if (!(xaBeA64SwBrInfo(ins) == nil)) {
			tgt := nth(2, xaBeA64SwBrInfo(ins))
			return xaBeA64SwCloneLoopInsns(
				alTail(xs),
				lmap,
				alCons(xaBeA64SwRetargetBr(ins, alGet(lmap, tgt)), acc),
			)
		} else {
			return xaBeA64SwCloneLoopInsns(alTail(xs), lmap, alCons(ins, acc))
		}
	}
}

// Emit frameless exit stubs (flat, `'exit2`, or `'inv-split`) for a cloned pure entry loop; returns `(cons insns cmod)`.
func xaBeA64SwEmitLoopExits(ks any, exitM any, lmap any, pro any, cmod any, acc any) any {
	if (ks == nil) {
		return alCons(reverse(acc), cmod)
	} else {
		k := alHead(ks)
		slbl := alGet(lmap, k)
		stub := alGet(exitM, k)
		stag := func() any { if pairp(stub) { return alHead(stub) }; return nil }()
		if alEq(stag, alSym("exit2")) {
			em := xaBeA64SwEmitSteps(
				nth(1, stub),
				pro,
				cmod,
				map[any]any{},
				[]any{[]any{alSym("lbl"), slbl}},
				acc,
			)
			st1 := xaRevPrepend(nth(2, stub), nth(0, em))
			sa1 := xaAppendFast(st1, nth(1, em))
			return xaBeA64SwEmitLoopExits(alTail(ks), exitM, lmap, pro, nth(2, em), sa1)
		} else if alEq(stag, alSym("inv-split")) {
			steps := nth(2, stub)
			s0 := alHead(steps)
			inv0 := func() any {
				if (pairp(s0) &&
					pairp(alTail(steps)) &&
					pairp(nth(2, s0)) &&
					(!(alEq(alHead(nth(2, s0)), alSym("exit2")))) &&
					(xaListLen(nth(2, s0)) <= 4)) {
					return xaBeA64PeepInvertBr(nth(1, s0), 0)
				} else {
					return nil
				}
			}()
			if (!(inv0 == nil)) {
				lp1 := xaCmodLabel(".Lsw_", cmod)
				rlbl := alHead(lp1)
				lp2 := xaCmodLabel(".Lswp_", alTail(lp1))
				plbl := alHead(lp2)
				em := xaBeA64SwEmitSteps(
					alTail(steps),
					pro,
					alTail(lp2),
					map[any]any{},
					[]any{[]any{alSym("lbl"), rlbl}},
					acc,
				)
				fast := xaRevPrepend(
					nth(2, s0),
					alCons(xaBeA64SwRetargetBr(inv0, rlbl), xaRevPrepend(nth(0, s0), []any{[]any{alSym("lbl"), slbl}})),
				)
				restB := alCons([]any{alSym("b"), plbl}, nth(0, em))
				sa1 := xaAppendFast(restB, xaAppendFast(fast, nth(1, em)))
				sa2 := alCons([]any{alSym("b"), nth(1, stub)}, xaRevPrepend(pro, alCons([]any{alSym("lbl"), plbl}, sa1)))
				return xaBeA64SwEmitLoopExits(alTail(ks), exitM, lmap, pro, nth(2, em), sa2)
			} else {
				lp2 := xaCmodLabel(".Lswp_", cmod)
				plbl := alHead(lp2)
				em := xaBeA64SwEmitSteps(
					steps,
					pro,
					alTail(lp2),
					map[any]any{},
					[]any{[]any{alSym("lbl"), slbl}},
					acc,
				)
				st1 := alCons([]any{alSym("b"), plbl}, nth(0, em))
				sa1 := xaAppendFast(st1, nth(1, em))
				sa2 := alCons([]any{alSym("b"), nth(1, stub)}, xaRevPrepend(pro, alCons([]any{alSym("lbl"), plbl}, sa1)))
				return xaBeA64SwEmitLoopExits(alTail(ks), exitM, lmap, pro, nth(2, em), sa2)
			}
		} else {
			return xaBeA64SwEmitLoopExits(
				alTail(ks),
				exitM,
				lmap,
				pro,
				cmod,
				xaRevPrepend(stub, alCons([]any{alSym("lbl"), slbl}, acc)),
			)
		}
	}
}

// Emit framed transition stubs `<pro>; (b L_fr)` for a cloned pure entry loop.
func xaBeA64SwEmitLoopFrs(ks any, pro any, lmap any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaBeA64SwEmitLoopFrs(
			alTail(ks),
			pro,
			lmap,
			alCons([]any{alSym("b"), k}, xaRevPrepend(pro, alCons([]any{alSym("lbl"), alGet(lmap, k)}, acc))),
		)
	}
}

// Pure entry-loop frameless shrink-wrap (for flat-list loops like `bm-count-list`): clones a pure caller-saved-only
// entry loop before `pro`, exiting framelessly on base cases and materializing `pro` lazily on the first framed branch.
func xaBeA64SwTryPureLoop(prePro any, pro any, rest any, ex2M any, x16Ok any, x17Ok any, cmod any) any {
	if ((rest == nil) ||
		(!(alEq(alHead(alHead(rest)), alSym("lbl")))) ||
		(!(alTruthy(xaBeA64PeepLocalLblP(nth(1, alHead(rest)))))) ||
		(xaListLen(pro) > 16)) {
		return nil
	} else {
		hdr := nth(1, alHead(rest))
		sc := xaBeA64SwScanPureLoop(
			alTail(rest),
			hdr,
			0,
			alPut(map[any]any{}, hdr, true),
			nil,
			[]any{alHead(rest)},
		)
		if (sc == nil) {
			return nil
		} else {
			cl := xaBeA64SwClassifyLoopTgts(
				nth(2, sc),
				nth(1, sc),
				ex2M,
				rest,
				x16Ok,
				x17Ok,
				map[any]any{},
				map[any]any{},
				0,
			)
			if (cl == nil) {
				return nil
			} else {
				exitM := nth(1, cl)
				frM := nth(2, cl)
				r1 := xaBeA64SwAllocLblMap(mapKeys(nth(1, sc)), ".Lswl_", cmod, map[any]any{})
				r2 := xaBeA64SwAllocLblMap(mapKeys(exitM), ".Lsw_", alTail(r1), alHead(r1))
				r3 := xaBeA64SwAllocLblMap(mapKeys(frM), ".Lswp_", alTail(r2), alHead(r2))
				lmap := alHead(r3)
				cloop := xaBeA64SwCloneLoopInsns(nth(0, sc), lmap, nil)
				exPr := xaBeA64SwEmitLoopExits(mapKeys(exitM), exitM, lmap, pro, alTail(r3), nil)
				frInsns := xaBeA64SwEmitLoopFrs(mapKeys(frM), pro, lmap, nil)
				ir1 := xaAppendFast(
					prePro,
					xaAppendFast(cloop, xaAppendFast(alHead(exPr), xaAppendFast(rest, frInsns))),
				)
				return alCons(ir1, alTail(exPr))
			}
		}
	}
}

// Verify a framed function has no escaping `x29` addresses, no `[sp, ...]` outgoing arg stores, and at least one SV `bl`
// candidate for sibling tail-call optimization.
func xaBeA64TcoFnOkP(xs any, svM any, hasCand any) any {
	if (xs == nil) {
		return hasCand
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("bl"):
			tgt := nth(1, ins)
			if (stringp(tgt) && alTruthy(xaBeA64StrPfxP(tgt, "rt_acr_"))) {
				return nil
			} else {
				cand := alAnd(
					stringp(tgt),
					func() any {
						return alAnd(
							(!alTruthy(xaBeA64PeepNoreturnTrapP(tgt))),
							func() any {
								return alOr(
									xaBeA64TcoRtOkP(tgt),
									func() any {
										return ((!(svM == nil)) && (!(alEq(svM, true))) && alHas(svM, tgt))
									},
								)
							},
						)
					},
				)
				return xaBeA64TcoFnOkP(alTail(xs), svM, alOr(hasCand, func() any { return cand }))
			}
		case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"):
			if alEqual(nth(2, ins), 29) {
				return nil
			} else {
				return xaBeA64TcoFnOkP(alTail(xs), svM, hasCand)
			}
		case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
			if (alEqual(nth(2, ins), 29) ||
				alEqual(nth(3, ins), 29) ||
				alEqual(nth(2, ins), 31) ||
				alEqual(nth(3, ins), 31)) {
				return nil
			} else {
				return xaBeA64TcoFnOkP(alTail(xs), svM, hasCand)
			}
		case alSym("mov-rr"):
			if (alEqual(nth(2, ins), 29) && (!(alEqual(nth(1, ins), 31)))) {
				return nil
			} else {
				return xaBeA64TcoFnOkP(alTail(xs), svM, hasCand)
			}
		case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"):
			if alEqual(nth(2, ins), 31) {
				return nil
			} else {
				return xaBeA64TcoFnOkP(alTail(xs), svM, hasCand)
			}
		case alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"):
			if alEqual(nth(3, ins), 31) {
				return nil
			} else {
				return xaBeA64TcoFnOkP(alTail(xs), svM, hasCand)
			}
		default:
			return xaBeA64TcoFnOkP(alTail(xs), svM, hasCand)
		}
	}
}

// Parse a canonical framed epilogue `[optional str xzr,[x28,#224]]; 0..8 cs restores; mov sp,x29; ldp x29,x30; ret`
// (or 1-hop `b L_epi` via `epi-m`), returning `(cons forward-epi-without-ret-or-mvclr tail)` or nil.
func xaBeA64TcoMatchEpi(xs any, nrest any, seenClr any, epiM any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((!alTruthy(seenClr)) && (nrest == 0) && alEqual(ins, []any{alSym("str-x"), 31, 28, 224})) {
			return xaBeA64TcoMatchEpi(alTail(xs), nrest, true, epiM, acc)
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldur-x")) &&
			alEqual(nth(2, ins), 29) &&
			(nth(3, ins) < 0) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25)) {
			return xaBeA64TcoMatchEpi(alTail(xs), alWrap((nrest + 1)), seenClr, epiM, alCons(ins, acc))
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldp-off")) &&
			alEqual(nth(3, ins), 29) &&
			(nth(4, ins) < 0) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25) &&
			(nth(2, ins) >= 19) &&
			(nth(2, ins) <= 25)) {
			return xaBeA64TcoMatchEpi(alTail(xs), alWrap((nrest + 1)), seenClr, epiM, alCons(ins, acc))
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldur-d")) &&
			alEqual(nth(2, ins), 29) &&
			(nth(3, ins) < 0) &&
			(nth(1, ins) >= 8) &&
			(nth(1, ins) <= 15)) {
			return xaBeA64TcoMatchEpi(alTail(xs), alWrap((nrest + 1)), seenClr, epiM, alCons(ins, acc))
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldp-d-off")) &&
			alEqual(nth(3, ins), 29) &&
			(nth(4, ins) < 0) &&
			(nth(1, ins) >= 8) &&
			(nth(1, ins) <= 15) &&
			(nth(2, ins) >= 8) &&
			(nth(2, ins) <= 15)) {
			return xaBeA64TcoMatchEpi(alTail(xs), alWrap((nrest + 1)), seenClr, epiM, alCons(ins, acc))
		} else if (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
			pairp(alTail(alTail(xs))) &&
			alEq(alHead(nth(2, xs)), alSym("ret"))) {
			return alCons(reverse(alCons([]any{alSym("ldp-post"), 29, 30, 31, 2}, alCons([]any{alSym("mov-rr"), 31, 29}, acc))), alTail(alTail(alTail(xs))))
		} else if ((nrest == 0) && alEq(op, alSym("b")) && (!(epiM == nil)) && alHas(epiM, nth(1, ins))) {
			return alCons(alGet(epiM, nth(1, ins)), alTail(xs))
		} else {
			return nil
		}
	}
}

// Collect local shared-epilogue labels (`L -> forward-epi-insns`) for sibling TCO.
func xaBeA64TcoCollectEpis(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			ep := xaBeA64TcoMatchEpi(alTail(xs), 0, nil, nil, nil)
			return xaBeA64TcoCollectEpis(
				alTail(xs),
				func() any { if (ep == nil) { return m }; return alPut(m, nth(1, ins), alHead(ep)) }(),
			)
		} else {
			return xaBeA64TcoCollectEpis(alTail(xs), m)
		}
	}
}

// Rewrite `bl sv-callee; [str xzr,[x28,#224]]; <epi>; ret` into `<epi>; b sv-callee`.
func xaBeA64TcoRewrite(xs any, svM any, epiM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("bl")) &&
			alTruthy(func() any {
				tgt := nth(1, ins)
				return alAnd(
					stringp(tgt),
					func() any {
						return alAnd(
							(!alTruthy(xaBeA64PeepNoreturnTrapP(tgt))),
							func() any {
								return alOr(
									xaBeA64TcoRtOkP(tgt),
									func() any {
										return ((!(svM == nil)) && (!(alEq(svM, true))) && alHas(svM, tgt))
									},
								)
							},
						)
					},
				)
			}())) {
			ep := xaBeA64TcoMatchEpi(alTail(xs), 0, nil, epiM, nil)
			if (ep == nil) {
				return xaBeA64TcoRewrite(alTail(xs), svM, epiM, alCons(ins, acc))
			} else {
				return xaBeA64TcoRewrite(
					alTail(ep),
					svM,
					epiM,
					alCons([]any{alSym("b"), nth(1, ins)}, xaRevPrepend(alHead(ep), acc)),
				)
			}
		} else {
			return xaBeA64TcoRewrite(alTail(xs), svM, epiM, alCons(ins, acc))
		}
	}
}

// Runtime helpers the sibling TCO may tail-jump to: single-value allocators (`xa-be-a64-peep-rt-sv-p`) whose only
// failure, out of memory, is a fatal exit. Every other helper can raise a catchable error (`vec-ref` out of bounds,
// `car` of a non-pair, a non-fixnum `+`), whose backtrace would lose the frame of the function that tail-jumped, the one
// whose operation failed; x86-64 keeps that call a call, so both targets print the same frames.
func xaBeA64TcoRtOkP(lbl any) any {
	return (stringp(lbl) &&
		(alEqual(lbl, "rt_alloc") || alEqual(lbl, "rt_alloc_slow") || alEqual(lbl, "rt_b_cons")))
}

// Sibling tail-call optimization for framed non-profiled functions without escaping `x29` or stack args:
// turns `bl sv-callee; [str xzr,[x28,#224]]; <canonical epilogue>; ret` into `<canonical epilogue>; b sv-callee`.
func xaBeA64PeepSiblingTco(ir any, fr any, hasFpGetP any, svM any) any {
	if ((ir == nil) ||
		alTruthy(xaBeA64FrFramelessP(fr)) ||
		(!(xaBeA64FrProfFid(fr) == nil)) ||
		(xaBeA64FrAllocaBase(fr) < 0) ||
		alTruthy(hasFpGetP)) {
		return ir
	} else if (!(alTruthy(xaBeA64TcoFnOkP(ir, svM, nil)))) {
		return ir
	} else {
		epiM := xaBeA64TcoCollectEpis(ir, map[any]any{})
		return xaBeA64TcoRewrite(ir, svM, epiM, nil)
	}
}

// Identify cold slow-path runtime helpers eligible for cold-call frameless hot-path shrink-wrapping.
func xaBeA64CcswColdCalleeP(lbl any) any {
	return (stringp(lbl) &&
		(alLen(lbl) >= 6) &&
		(alAt(lbl, 0) == 114) &&
		(alAt(lbl, 1) == 116) &&
		(alAt(lbl, 2) == 95) &&
		(alEqual(lbl, "rt_b_char_code_at") ||
			alEqual(lbl, "rt_b_vec_ref") ||
			alEqual(lbl, "rt_b_string_ref") ||
			alEqual(lbl, "rt_alloc") ||
			alEqual(lbl, "rt_alloc_slow") ||
			alEqual(lbl, "rt_alloc_big") ||
			alEqual(lbl, "rt_add2") ||
			alEqual(lbl, "rt_sub2") ||
			alEqual(lbl, "rt_mul2") ||
			alEqual(lbl, "rt_div2") ||
			alEqual(lbl, "rt_add2_fold") ||
			alEqual(lbl, "rt_sub2_fold") ||
			alEqual(lbl, "rt_mul2_fold") ||
			alEqual(lbl, "rt_mod2") ||
			alEqual(lbl, "rt_neg") ||
			alEqual(lbl, "rt_cmp") ||
			alEqual(lbl, "rt_b_lt") ||
			alEqual(lbl, "rt_b_gt") ||
			alEqual(lbl, "rt_b_le") ||
			alEqual(lbl, "rt_b_ge") ||
			alEqual(lbl, "rt_b_num_eq") ||
			alEqual(lbl, "rt_b_at") ||
			alEqual(lbl, "rt_rem_slot") ||
			alEqual(lbl, "rt_b_bytes_skip_ws") ||
			alEqual(lbl, "rt_b_bytes_scan_atom") ||
			alEqual(lbl, "rt_b_bytes_find_byte") ||
			alEqual(lbl, "rt_b_error")))
}

// True if `ins` reads NZCV flags.
func xaBeA64CcswReadsFlagsP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("bcond"), alSym("bcond-far"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ccmp-i"), alSym("fcsel-d"):
		return true
	default:
		return nil
	}
}

// Check whether straight-line `xs` reads `x16` or `x17` before defining it, or reads NZCV before defining it.
func xaBeA64CcswSetupOkP(xs any, d16 any, d17 any, df any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((!alTruthy(df)) && alTruthy(xaBeA64CcswReadsFlagsP(ins))) {
			return nil
		} else if ((!alTruthy(d16)) && (!(alTruthy(xaBeA64PeepNotReadsGprP(ins, 16))))) {
			return nil
		} else if ((!alTruthy(d17)) && (!(alTruthy(xaBeA64PeepNotReadsGprP(ins, 17))))) {
			return nil
		} else {
			return xaBeA64CcswSetupOkP(
				alTail(xs),
				alOr(d16, func() any { return xaBeA64PeepKillsGprP(ins, 16) }),
				alOr(d17, func() any { return xaBeA64PeepKillsGprP(ins, 17) }),
				alOr(df, func() any { return xaBeA64PeepFlagSinkP(op) }),
			)
		}
	}
}

// Split a cold block starting right after `(lbl L_cold)` into a cold-block spec:
// - `(list 'trap lbl setup callee rest-after bl-ins)` for noreturn trap blocks, or
// - `(list 'cold lbl setup callee post term-ins uses-fp-p rest-after bl-ins)` for single cold-call blocks, or nil
// (`bl-ins` the original call instruction, re-emitted as the same object; `callee` is it while parsing).
func xaBeA64CcswParseColdBlk(lbl any, xs any, seenBl any, setupRev any, callee any, postRev any, usesFp any, k any) any {
	if ((xs == nil) || (k > 26)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if alEq(op, alSym("lbl")) {
			return nil
		} else if ((!alTruthy(seenBl)) && alEq(op, alSym("bl"))) {
			tgt := nth(1, ins)
			if ((!alTruthy(usesFp)) &&
				alTruthy(xaBeA64PeepNoreturnTrapP(tgt)) &&
				pairp(r1) &&
				alEq(alHead(alHead(r1)), alSym("brk"))) {
				if alTruthy(xaBeA64CcswSetupOkP(reverse(setupRev), nil, nil, nil)) {
					return []any{alSym("trap"), lbl, reverse(setupRev), tgt, alTail(r1), ins}
				} else {
					return nil
				}
			} else if alTruthy(xaBeA64CcswColdCalleeP(tgt)) {
				setup := reverse(setupRev)
				if alTruthy(xaBeA64CcswSetupOkP(setup, nil, nil, nil)) {
					return xaBeA64CcswParseColdBlk(lbl, r1, true, setup, ins, nil, usesFp, alWrap((k + 1)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (alTruthy(seenBl) && alEq(op, alSym("b")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			return []any{alSym("cold"), lbl, setupRev, nth(1, callee), reverse(postRev), ins, usesFp, r1, callee}
		} else if (alTruthy(seenBl) &&
			alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
			pairp(alTail(r1)) &&
			(alEq(alHead(nth(1, r1)), alSym("ret")) ||
				(alEq(alHead(nth(1, r1)), alSym("b")) &&
					(!(alTruthy(xaBeA64PeepLocalLblP(nth(1, nth(1, r1))))))))) {
			return []any{
				alSym("cold"),
				lbl,
				setupRev,
				nth(1, callee),
				reverse(postRev),
				nth(1, r1),
				usesFp,
				alTail(alTail(r1)),
				callee,
			}
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("bl"), alSym("blr"), alSym("br"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("ret"), alSym("brk"), alSym("svc"), alSym("stp-pre"), alSym("ldp-post"):
				return true
			default:
				return nil
			}
		}()) {
			return nil
		} else if (!alTruthy(xaBeA64RcsKnownOpP(op))) {
			return nil
		} else if (alEq(op, alSym("adr-lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(2, ins)))) {
			return nil
		} else if (alTruthy(seenBl) &&
			alEq(op, alSym("ldur-x")) &&
			alEqual(nth(2, ins), 29) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25)) {
			return xaBeA64CcswParseColdBlk(lbl, r1, true, setupRev, callee, postRev, usesFp, alWrap((k + 1)))
		} else if (alTruthy(seenBl) &&
			alEq(op, alSym("ldp-off")) &&
			alEqual(nth(3, ins), 29) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25) &&
			(nth(2, ins) >= 19) &&
			(nth(2, ins) <= 25)) {
			return xaBeA64CcswParseColdBlk(lbl, r1, true, setupRev, callee, postRev, usesFp, alWrap((k + 1)))
		} else if alTruthy(xaBeA64RcsUsesFpSpLrP(ins)) {
			if (((alEq(op, alSym("stur-x")) || alEq(op, alSym("ldur-x"))) &&
					alEqual(nth(2, ins), 29) &&
					(nth(3, ins) < -8) &&
					(nth(1, ins) < 29)) ||
				((alEq(op, alSym("stp-off")) || alEq(op, alSym("ldp-off"))) &&
					alEqual(nth(3, ins), 29) &&
					(nth(4, ins) < -1) &&
					(nth(1, ins) < 29) &&
					(nth(2, ins) < 29))) {
				return xaBeA64CcswParseColdBlk(
					lbl,
					r1,
					seenBl,
					func() any { if alTruthy(seenBl) { return setupRev }; return alCons(ins, setupRev) }(),
					callee,
					func() any { if alTruthy(seenBl) { return alCons(ins, postRev) }; return postRev }(),
					true,
					alWrap((k + 1)),
				)
			} else {
				return nil
			}
		} else {
			if ((!alTruthy(seenBl)) && (!((alShr(xaBeA64PeepLiveUd(ins, 0, 0, nil), 29) & 66584576) == 0))) {
				return nil
			} else {
				return xaBeA64CcswParseColdBlk(
					lbl,
					r1,
					seenBl,
					func() any { if alTruthy(seenBl) { return setupRev }; return alCons(ins, setupRev) }(),
					callee,
					func() any { if alTruthy(seenBl) { return alCons(ins, postRev) }; return postRev }(),
					usesFp,
					alWrap((k + 1)),
				)
			}
		}
	}
}

// Skip a canonical framed hot epilogue `0..8 cs restores; mov sp,x29; ldp x29,x30; (ret | b ext)`,
// returning `(cons term-ins tail)` or nil.
func xaBeA64CcswMatchHotEpi(xs any, nrest any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((nrest < 8) &&
			alEq(op, alSym("ldur-x")) &&
			alEqual(nth(2, ins), 29) &&
			(nth(3, ins) < 0) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25)) {
			return xaBeA64CcswMatchHotEpi(alTail(xs), alWrap((nrest + 1)))
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldp-off")) &&
			alEqual(nth(3, ins), 29) &&
			(nth(4, ins) < 0) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25) &&
			(nth(2, ins) >= 19) &&
			(nth(2, ins) <= 25)) {
			return xaBeA64CcswMatchHotEpi(alTail(xs), alWrap((nrest + 1)))
		} else if (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
			pairp(alTail(alTail(xs))) &&
			alTruthy(func() any {
				tm := nth(2, xs)
				return (alEq(alHead(tm), alSym("ret")) ||
					(alEq(alHead(tm), alSym("b")) && (!(alTruthy(xaBeA64PeepLocalLblP(nth(1, tm)))))))
			}())) {
			return alCons(nth(2, xs), alTail(alTail(alTail(xs))))
		} else {
			return nil
		}
	}
}

// Partition `rest` into hot items (ordinary insns + `'epi-term` stripped epilogues + `'cold-blk` specs),
// returning `(list ok-p items-rev n-cold any-cold-fp)` or `(list nil nil 0 nil)`.
func xaBeA64CcswPartition(xs any, prevTerm any, nCold any, anyFp any, acc any) any {
	if (xs == nil) {
		return []any{((nCold >= 1) && (nCold <= 12)), reverse(acc), nCold, anyFp}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (!alTruthy(xaBeA64RcsKnownOpP(op))) {
			return []any{nil, nil, 0, nil}
		} else if (alEq(op, alSym("blr")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("svc")) ||
			alEq(op, alSym("stp-pre")) ||
			alEq(op, alSym("ldp-post"))) {
			return []any{nil, nil, 0, nil}
		} else if (alEq(op, alSym("adr-lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(2, ins)))) {
			return []any{nil, nil, 0, nil}
		} else if (alTruthy(prevTerm) && alEq(op, alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			cb := xaBeA64CcswParseColdBlk(nth(1, ins), r1, nil, nil, nil, nil, nil, 0)
			if (!(cb == nil)) {
				isTrap := alEq(nth(0, cb), alSym("trap"))
				return xaBeA64CcswPartition(
					func() any { if alTruthy(isTrap) { return nth(4, cb) }; return nth(7, cb) }(),
					true,
					func() any { if alTruthy(isTrap) { return nCold }; return alWrap((nCold + 1)) }(),
					alOr(anyFp, func() any { return alAnd((!alTruthy(isTrap)), func() any { return nth(6, cb) }) }),
					alCons(cb, acc),
				)
			} else {
				return xaBeA64CcswPartition(r1, nil, nCold, anyFp, alCons(ins, acc))
			}
		} else if alEq(op, alSym("bl")) {
			return []any{nil, nil, 0, nil}
		} else if alTruthy(xaBeA64RcsUsesFpSpLrP(ins)) {
			ep := xaBeA64CcswMatchHotEpi(xs, 0)
			if (ep == nil) {
				return []any{nil, nil, 0, nil}
			} else {
				return xaBeA64CcswPartition(alTail(ep), true, nCold, anyFp, alCons(alHead(ep), acc))
			}
		} else {
			pt := (alEq(op, alSym("b")) ||
				alEq(op, alSym("b-far")) ||
				alEq(op, alSym("ret")) ||
				alEq(op, alSym("brk")))
			return xaBeA64CcswPartition(r1, pt, nCold, anyFp, alCons(ins, acc))
		}
	}
}

// Return the exact argument GPR bitmask for known cold slow-path runtime helpers, defaulting conservatively to 255 (`x0..x7`).
func xaBeA64CcswRtArgMask(lbl any) any {
	if alEqual(lbl, "rt_neg") {
		return 1
	} else if (alEqual(lbl, "rt_b_char_code_at") ||
		alEqual(lbl, "rt_b_vec_ref") ||
		alEqual(lbl, "rt_b_string_ref") ||
		alEqual(lbl, "rt_add2") ||
		alEqual(lbl, "rt_sub2") ||
		alEqual(lbl, "rt_mul2") ||
		alEqual(lbl, "rt_div2") ||
		alEqual(lbl, "rt_mod2") ||
		alEqual(lbl, "rt_add2_fold") ||
		alEqual(lbl, "rt_sub2_fold") ||
		alEqual(lbl, "rt_mul2_fold") ||
		alEqual(lbl, "rt_cmp") ||
		alEqual(lbl, "rt_b_lt") ||
		alEqual(lbl, "rt_b_gt") ||
		alEqual(lbl, "rt_b_le") ||
		alEqual(lbl, "rt_b_ge") ||
		alEqual(lbl, "rt_b_num_eq") ||
		alEqual(lbl, "rt_b_at")) {
		return 3
	} else if (alEqual(lbl, "rt_b_bytes_skip_ws") || alEqual(lbl, "rt_b_bytes_scan_atom")) {
		return 7
	} else if alEqual(lbl, "rt_b_bytes_find_byte") {
		return 15
	} else {
		return 255
	}
}

// Collect the 29-bit mask of all GPRs touched across partitioned items (including call argument masks for cold `bl`s).
func xaBeA64CcswItemsMask(items any, callUseM any, mask any) any {
	if (items == nil) {
		return mask
	} else {
		it := alHead(items)
		tag := alHead(it)
		if alEq(tag, alSym("trap")) {
			m1 := xaBeA64CcswInsnsMask(nth(2, it), callUseM, mask)
			return xaBeA64CcswItemsMask(alTail(items), callUseM, (m1 | 1))
		} else if alEq(tag, alSym("cold")) {
			m1 := xaBeA64CcswInsnsMask(nth(2, it), callUseM, mask)
			cm := func() any {
				if ((!(callUseM == nil)) && alHas(callUseM, nth(3, it))) {
					v := alGet(callUseM, nth(3, it))
					if pairp(v) {
						return alHead(v)
					} else {
						return v
					}
				} else {
					return xaBeA64CcswRtArgMask(nth(3, it))
				}
			}()
			m2 := xaBeA64CcswInsnsMask(nth(4, it), callUseM, (m1 | (cm | 1)))
			return xaBeA64CcswItemsMask(alTail(items), callUseM, m2)
		} else {
			ud := xaBeA64PeepLiveUd(it, 0, 0, callUseM)
			m1 := (mask | ((ud & 536870911) | alShr(ud, 29)))
			return xaBeA64CcswItemsMask(alTail(items), callUseM, m1)
		}
	}
}

// Accumulate 29-bit touched GPR mask over a flat instruction list.
func xaBeA64CcswInsnsMask(xs any, callUseM any, mask any) any {
	if (xs == nil) {
		return mask
	} else {
		ud := xaBeA64PeepLiveUd(alHead(xs), 0, 0, callUseM)
		m1 := (mask | ((ud & 536870911) | alShr(ud, 29)))
		return xaBeA64CcswInsnsMask(alTail(xs), callUseM, m1)
	}
}

// Collect leading entry copies `(mov-rr cs arg_r)` (stopping on duplicate `cs`) at start of
// `items`, returning `(cons entry-copy-alist remaining-items)`.
func xaBeA64CcswEntryCopies(items any, acc any) any {
	if (items == nil) {
		return alCons(reverse(acc), nil)
	} else {
		it := alHead(items)
		if (alEq(alHead(it), alSym("mov-rr")) &&
			(nth(1, it) >= 19) &&
			(nth(1, it) <= 25) &&
			(nth(2, it) >= 0) &&
			(nth(2, it) <= 7) &&
			(xaBeA64PeepAlGet(nth(1, it), acc) == nil)) {
			return xaBeA64CcswEntryCopies(alTail(items), alCons(alCons(nth(1, it), nth(2, it)), acc))
		} else {
			return alCons(reverse(acc), items)
		}
	}
}

// Extract sorted list of callee-saved GPR ids `19..25` present in 29-bit mask `m`.
func xaBeA64CcswCsList(m any, r any, acc any) any {
	if (r > 25) {
		return reverse(acc)
	} else if (!((m & alWrap(alShl(1, r))) == 0)) {
		return xaBeA64CcswCsList(m, alWrap((r + 1)), alCons(r, acc))
	} else {
		return xaBeA64CcswCsList(m, alWrap((r + 1)), acc)
	}
}

// Bitmask of non-`x0` argument registers (`x1..x7`) read by leading entry copies in `ec-al`.
// local
func xaBeA64CcswEcSrcMask(ecAl any, m any) any {
	if (ecAl == nil) {
		return m
	} else {
		r := alTail(alHead(ecAl))
		return xaBeA64CcswEcSrcMask(
			alTail(ecAl),
			func() any { if (r >= 1) { return (m | alWrap(alShl(1, r))) }; return m }(),
		)
	}
}

// Pass 1 of register assignment: coalesce `cs -> ec` (`1 <= ec <= 7`, dropped as a NOP) when untouched in `rest-mask`.
// local
func xaBeA64CcswAssignPrefs(csList any, ecAl any, restMask any, usedM any, remapM any) any {
	if (csList == nil) {
		return alCons(usedM, remapM)
	} else {
		cs := alHead(csList)
		ec := xaBeA64PeepAlGet(cs, ecAl)
		ok := ((!(ec == nil)) && (ec >= 1) && (((restMask | usedM) & alWrap(alShl(1, ec))) == 0))
		return xaBeA64CcswAssignPrefs(
			alTail(csList),
			ecAl,
			restMask,
			func() any { if alTruthy(ok) { return (usedM | alWrap(alShl(1, ec))) }; return usedM }(),
			func() any { if alTruthy(ok) { return alPut(remapM, cs, ec) }; return remapM }(),
		)
	}
}

// Pass 2 of register assignment: allocate distinct caller-saved GPRs avoiding `forbid-m` (body + entry-copy sources).
// local
func xaBeA64CcswAssignRest(csList any, forbidM any, usedM any, remapM any) any {
	if (csList == nil) {
		return remapM
	} else if alHas(remapM, alHead(csList)) {
		return xaBeA64CcswAssignRest(alTail(csList), forbidM, usedM, remapM)
	} else {
		tr := xaBeA64RcsPickFree((forbidM | usedM), []any{9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1})
		if (tr < 0) {
			return nil
		} else {
			return xaBeA64CcswAssignRest(
				alTail(csList),
				forbidM,
				(usedM | alWrap(alShl(1, tr))),
				alPut(remapM, alHead(csList), tr),
			)
		}
	}
}

// Assign distinct unused caller-saved GPRs (`x9..x15, x8..x1`, never `x0`) to each `cs` in `cs-list`,
// coalescing self-moves first and keeping fallback targets disjoint from entry-copy source regs. Returns `remap-m` or nil.
func xaBeA64CcswAssign(csList any, ecAl any, restMask any, usedM any, remapM any) any {
	p1 := xaBeA64CcswAssignPrefs(csList, ecAl, restMask, usedM, remapM)
	return xaBeA64CcswAssignRest(
		csList,
		(restMask | xaBeA64CcswEcSrcMask(ecAl, 0)),
		alHead(p1),
		alTail(p1),
	)
}

// Compute `live_after_bl` for every cold block label in `rest` via exact 29-bit liveness; returns `cold-live-m` or nil
// if any callee-saved reg is live at entry or any caller-saved `x1..x17` is live across a cold `bl`.
func xaBeA64CcswSolveColdLives(rest any, csMask any, csOffM any, coldLblM any, callUseM any, rawMvP any) any {
	irM := xaBeA64RcsMaskSr(rest, csOffM, nil)
	sp := xaBeA64RcsSplitBlksEx(irM, 0, nil, nil, nil, 0, 0, csMask, callUseM, rawMvP, map[any]any{}, nil)
	revBlks := alHead(sp)
	lblM := alTail(sp)
	if (revBlks == nil) {
		return nil
	} else {
		linM := xaBeA64RcsLiveSolve(revBlks, lblM, map[any]any{}, csMask, callUseM, 12)
		if (linM == nil) {
			return nil
		} else {
			e0 := alGet(linM, 0)
			if (!((func() any { if (e0 == nil) { return 0 }; return e0 }() & csMask) == 0)) {
				return nil
			} else {
				return xaBeA64CcswExtractBlLives(revBlks, lblM, linM, csMask, coldLblM, callUseM, map[any]any{})
			}
		}
	}
}

// Walk one reversed cold block backward from `lout` to find the exact 29-bit mask live immediately after its `bl`.
func xaBeA64CcswFindBlLive(revInsns any, live any, callUseM any) any {
	if (revInsns == nil) {
		return nil
	} else {
		ins := alHead(revInsns)
		op := alHead(ins)
		if alEq(op, alSym("bl")) {
			return live
		} else if (alEq(op, alSym("ldp-post")) || alEqual(ins, []any{alSym("mov-rr"), 31, 29})) {
			return xaBeA64CcswFindBlLive(alTail(revInsns), live, callUseM)
		} else {
			ud := xaBeA64PeepLiveUd(ins, 469766143, 469762049, callUseM)
			nlive := ((live & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
			return xaBeA64CcswFindBlLive(alTail(revInsns), nlive, callUseM)
		}
	}
}

// Extract `L_cold -> live_after_bl` for all cold call blocks, failing closed if any `x1..x17` (`262142`) is live after `bl`.
func xaBeA64CcswExtractBlLives(revBlks any, lblM any, linM any, csMask any, coldLblM any, callUseM any, acc any) any {
	if (revBlks == nil) {
		return acc
	} else {
		blk := alHead(revBlks)
		rins := nth(1, blk)
		fwd0 := reverse(rins)
		lbl := func() any { if (pairp(fwd0) && alEq(alHead(alHead(fwd0)), alSym("lbl"))) { return nth(1, alHead(fwd0)) }; return nil }()
		if ((!(lbl == nil)) && alHas(coldLblM, lbl)) {
			bid := nth(0, blk)
			lout := xaBeA64RcsBlkLiveOut(
				nth(4, blk),
				nth(5, blk),
				nth(6, blk),
				alWrap((bid + 1)),
				lblM,
				linM,
				csMask,
				callUseM,
			)
			blLive := xaBeA64CcswFindBlLive(rins, lout, callUseM)
			if ((blLive == nil) || (!((blLive & 262142) == 0))) {
				return nil
			} else {
				return xaBeA64CcswExtractBlLives(
					alTail(revBlks),
					lblM,
					linM,
					csMask,
					coldLblM,
					callUseM,
					alPut(acc, lbl, blLive),
				)
			}
		} else {
			return xaBeA64CcswExtractBlLives(alTail(revBlks), lblM, linM, csMask, coldLblM, callUseM, acc)
		}
	}
}

// Collect local labels of all `'cold` specs into a lookup set.
func xaBeA64CcswColdLblSet(items any, m any) any {
	if (items == nil) {
		return m
	} else {
		it := alHead(items)
		return xaBeA64CcswColdLblSet(
			alTail(items),
			func() any { if alEq(alHead(it), alSym("cold")) { return alPut(m, nth(1, it), true) }; return m }(),
		)
	}
}

// Build a list of `(cons remapped-reg slot-off)` for live regs in `cs-list` starting at `off0` (stepping by -8).
func xaBeA64CcswSlotPairs(csList any, liveM any, remapM any, off any, acc any) any {
	if (csList == nil) {
		return alCons(reverse(acc), off)
	} else {
		r := alHead(csList)
		if (!((liveM & alWrap(alShl(1, r))) == 0)) {
			return xaBeA64CcswSlotPairs(
				alTail(csList),
				liveM,
				remapM,
				alWrap((off - 8)),
				alCons(alCons(alGet(remapM, r), off), acc),
			)
		} else {
			return xaBeA64CcswSlotPairs(alTail(csList), liveM, remapM, off, acc)
		}
	}
}

// Emit `(stur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
func xaBeA64CcswEmitSaves(pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		return xaBeA64CcswEmitSaves(
			alTail(pairs),
			alCons([]any{alSym("stur-x"), alHead(p), 29, alTail(p)}, acc),
		)
	}
}

// Emit `(ldur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
func xaBeA64CcswEmitLoads(pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		return xaBeA64CcswEmitLoads(
			alTail(pairs),
			alCons([]any{alSym("ldur-x"), alHead(p), 29, alTail(p)}, acc),
		)
	}
}

// Emit `k` nil initializations `(stur-x 16 29 off)` starting at `off` (stepping by -8) onto reversed `acc`.
func xaBeA64CcswEmitNils(k any, off any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeA64CcswEmitNils(
			alWrap((k - 1)),
			alWrap((off - 8)),
			alCons([]any{alSym("stur-x"), 16, 29, off}, acc),
		)
	}
}

// Substitute `remap-m` across a forward instruction list onto reversed accumulator `acc` (dropping self-moves).
func xaBeA64CcswSubstList(xs any, remapM any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		rw := xaBeA64RcsSubstIns(alHead(xs), remapM)
		return xaBeA64CcswSubstList(
			alTail(xs),
			remapM,
			func() any { if alEq(rw, alSym("drop")) { return acc }; return alCons(rw, acc) }(),
		)
	}
}

// Emit one Case-A cold-call bridge block (with counted GC header/nil-fills when `counted-p`) onto reversed `acc`.
func xaBeA64CcswEmitBridgeA(cb any, fr any, csGc any, csRaw any, remapM any, liveAfter any, acc any) any {
	lbl := nth(1, cb)
	setup := nth(2, cb)
	callee := nth(3, cb)
	post := nth(4, cb)
	term := nth(5, cb)
	countedP := xaBeA64FrCountedP(fr)
	nTot := func() any { if alTruthy(countedP) { return xaBeA64FrNTot(fr) }; return 0 }()
	gcPr := func() any { if alTruthy(countedP) { return xaBeA64CcswSlotPairs(csGc, liveAfter, remapM, -16, nil) }; return alCons(nil, -16) }()
	gcSaves := alHead(gcPr)
	nGcUsed := xaListLen(gcSaves)
	nNil := func() any { if alTruthy(countedP) { return alWrap((nTot - nGcUsed)) }; return 0 }()
	rawOff0 := alWrap((-16 - alWrap((8 * nTot))))
	rawPr := xaBeA64CcswSlotPairs(csRaw, liveAfter, remapM, rawOff0, nil)
	rawSaves := alHead(rawPr)
	totSlots := alWrap((nTot + xaListLen(rawSaves)))
	frameSz := xaBeA64AlignUp(alWrap((8 + alWrap((8 * totSlots)))), 16)
	a0 := alCons([]any{alSym("sub-i"), 31, 31, frameSz}, alCons([]any{alSym("mov-rr"), 29, 31}, alCons([]any{alSym("stp-pre"), 29, 30, 31, -2}, alCons([]any{alSym("lbl"), lbl}, acc))))
	a1 := func() any { if (nTot > 0) { return alCons([]any{alSym("stur-x"), 16, 29, -8}, alCons([]any{alSym("movz"), 16, nTot, 0}, a0)) }; return alCons([]any{alSym("stur-x"), 31, 29, -8}, a0) }()
	a2 := xaBeA64CcswEmitSaves(gcSaves, a1)
	__th_1 := func() any { if (nNil > 0) { return xaBeA64CcswEmitNils(nNil, alTail(gcPr), alCons([]any{alSym("movz"), 16, 7, 0}, a2)) }; return a2 }()
	__th_2 := xaBeA64CcswEmitSaves(rawSaves, __th_1)
	__th_3 := xaBeA64CcswSubstList(setup, remapM, __th_2)
	__th_4 := alCons(xaBeA64CcswBl(cb, 8), __th_3)
	__th_5 := xaBeA64CcswEmitLoads(gcSaves, __th_4)
	__th_6 := xaBeA64CcswEmitLoads(rawSaves, __th_5)
	__th_7 := xaBeA64CcswSubstList(post, remapM, __th_6)
	__th_8 := alCons([]any{alSym("mov-rr"), 31, 29}, __th_7)
	__th_9 := alCons([]any{alSym("ldp-post"), 29, 30, 31, 2}, __th_8)
	return alCons(term, __th_9)
}

// The call instruction of cold-block spec `cb`: its original object (element `k`) when kept, else a fresh
// `bl callee` (the dump evidence binds calls by object identity).
func xaBeA64CcswBl(cb any, k any) any {
	o := func() any { if (xaListLen(cb) > k) { return nth(k, cb) }; return nil }()
	if pairp(o) {
		return o
	} else {
		return []any{alSym("bl"), nth(3, cb)}
	}
}

// Emit all partitioned hot items and cold bridges onto reversed accumulator `acc`.
func xaBeA64CcswEmitItems(items any, fr any, pro any, anyFp any, csGc any, csRaw any, remapM any, coldLiveM any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		tag := alHead(it)
		if alEq(tag, alSym("trap")) {
			a0 := xaBeA64CcswSubstList(nth(2, it), remapM, alCons([]any{alSym("lbl"), nth(1, it)}, acc))
			a1 := alCons([]any{alSym("brk"), 0}, alCons(xaBeA64CcswBl(it, 5), alCons([]any{alSym("mov-rr"), 29, 31}, alCons([]any{alSym("stp-pre"), 29, 30, 31, -2}, a0))))
			return xaBeA64CcswEmitItems(alTail(items), fr, pro, anyFp, csGc, csRaw, remapM, coldLiveM, a1)
		} else if alEq(tag, alSym("cold")) {
			if alTruthy(anyFp) {
				a0 := xaRevPrepend(pro, alCons([]any{alSym("lbl"), nth(1, it)}, acc))
				a1 := xaRevPrepend(nth(2, it), a0)
				a2 := alCons(xaBeA64CcswBl(it, 8), a1)
				a3 := xaRevPrepend(nth(4, it), a2)
				a4 := alCons(nth(5, it), alCons([]any{alSym("ldp-post"), 29, 30, 31, 2}, alCons([]any{alSym("mov-rr"), 31, 29}, a3)))
				return xaBeA64CcswEmitItems(alTail(items), fr, pro, anyFp, csGc, csRaw, remapM, coldLiveM, a4)
			} else {
				a1 := xaBeA64CcswEmitBridgeA(it, fr, csGc, csRaw, remapM, alGet(coldLiveM, nth(1, it)), acc)
				return xaBeA64CcswEmitItems(alTail(items), fr, pro, anyFp, csGc, csRaw, remapM, coldLiveM, a1)
			}
		} else {
			rw := func() any { if (alLen(remapM) == 0) { return it }; return xaBeA64RcsSubstIns(it, remapM) }()
			return xaBeA64CcswEmitItems(
				alTail(items),
				fr,
				pro,
				anyFp,
				csGc,
				csRaw,
				remapM,
				coldLiveM,
				func() any { if alEq(rw, alSym("drop")) { return acc }; return alCons(rw, acc) }(),
			)
		}
	}
}

// Cold-call frameless hot-path shrink-wrapping: when a framed function's ONLY calls are cold slow-path runtime helpers
// (`rt_b_vec_ref`, `rt_b_char_code_at`, `rt_alloc`, `rt_add2`, etc.) or noreturn traps and its hot path uses zero
// stack slots, strip the function prologue/epilogue completely, remap callee-saved `x19..x25` into free caller-saved
// GPRs on the hot path, and materialize counted GC-safe bridge frames strictly inside each cold call block.
func xaBeA64ColdCallSwEx(ir any, fr any, cloSelfVids any, hasFpGetP any, callUseM any, rawMvP any, cmod any) any {
	if ((ir == nil) ||
		alTruthy(xaBeA64FrFramelessP(fr)) ||
		(!(xaBeA64FrProfFid(fr) == nil)) ||
		alTruthy(xaBeA64FrHasSimd(fr)) ||
		(!(xaBeA64FrSavedFpsave(fr) == nil)) ||
		(xaBeA64FrAllocaBase(fr) < 0) ||
		alTruthy(hasFpGetP) ||
		alTruthy(xaCmodSandboxP(cmod)) ||
		(xaBeA64FrTotBelow(fr) > 4095) ||
		(xaBeA64FrNTot(fr) > 24)) {
		return ir
	} else {
		sp := xaBeA64SwSplitPro(ir, 0, nil, nil, nil, nil, 0, 0)
		if ((sp == nil) || (!(nth(3, sp) == 0))) {
			return ir
		} else {
			prePro := nth(0, sp)
			pro := nth(1, sp)
			rest := nth(2, sp)
			part := xaBeA64CcswPartition(rest, nil, 0, nil, nil)
			ue1617 := func() any { if alTruthy(nth(0, part)) { return alOr(xaBeA64PeepRegUeP(rest, 16, true), func() any { return xaBeA64PeepRegUeP(rest, 17, true) }) }; return true }()
			if (alTruthy(ue1617) || (!(alTruthy(nth(0, part))))) {
				return ir
			} else {
				items := nth(1, part)
				anyFp := nth(3, part)
				allMask := xaBeA64CcswItemsMask(items, callUseM, 0)
				csUsed := xaBeA64CcswCsList(allMask, 19, nil)
				if (alTruthy(anyFp) && (!(csUsed == nil))) {
					return ir
				} else if (csUsed == nil) {
					return xaAppendFast(
						prePro,
						xaBeA64CcswEmitItems(items, fr, pro, anyFp, nil, nil, map[any]any{}, map[any]any{}, nil),
					)
				} else {
					countedP := xaBeA64FrCountedP(fr)
					csGc := func() any { if alTruthy(countedP) { return xaBeA64CcswCsList((allMask & 7864320), 19, nil) }; return nil }()
					csRaw := func() any { if alTruthy(countedP) { return xaBeA64CcswCsList((allMask & 58720256), 23, nil) }; return csUsed }()
					ecPr := xaBeA64CcswEntryCopies(items, nil)
					restMask := xaBeA64CcswItemsMask(
						alTail(ecPr),
						callUseM,
						func() any { if pairp(cloSelfVids) { return 512 }; return 0 }(),
					)
					remapM := func() any { if (alTruthy(countedP) && (xaListLen(csGc) > xaBeA64FrNTot(fr))) { return nil }; return xaBeA64CcswAssign(csUsed, alHead(ecPr), restMask, 0, map[any]any{}) }()
					if (remapM == nil) {
						return ir
					} else {
						rawOffs := xaAppendFast(xaBeA64FrSavedRawOffs(fr), xaBeA64FrSavedRawsave(fr))
						sb := xaBeA64RcsBuildSaved(rawOffs, nil, map[any]any{}, 0)
						csOffM := nth(1, sb)
						csMask := (allMask & 66584576)
						coldLblM := xaBeA64CcswColdLblSet(items, map[any]any{})
						coldLiveM := xaBeA64CcswSolveColdLives(rest, csMask, csOffM, coldLblM, callUseM, rawMvP)
						if (coldLiveM == nil) {
							return ir
						} else {
							return xaAppendFast(
								prePro,
								xaBeA64CcswEmitItems(items, fr, pro, nil, csGc, csRaw, remapM, coldLiveM, nil),
							)
						}
					}
				}
			}
		}
	}
}

// Legacy wrapper for `xa-be-a64-cold-call-sw-ex` (`raw-mv-p = nil`).
func xaBeA64ColdCallSw(ir any, fr any, cloSelfVids any, hasFpGetP any, callUseM any, cmod any) any {
	return xaBeA64ColdCallSwEx(ir, fr, cloSelfVids, hasFpGetP, callUseM, nil, cmod)
}

// Early-exit AArch64 prologue shrink-wrapping: hoists pure entry checks, temp-renamed checks (`x10..x15, x8`),
// framed-target prefix branches, direct/1-hop-split/2-way/inverted-split early exits, and pure entry loops above
// `stp x29, x30, [sp, #-16]!` while keeping exact 16-byte `sp` alignment and `BTBL` backtraces on trap stubs.
func xaBeA64ShrinkWrap(ir any, fr any, noguardP any, hasFpGetP any, cmod any) any {
	if ((ir == nil) ||
		alTruthy(xaBeA64FrFramelessP(fr)) ||
		(!(xaBeA64FrProfFid(fr) == nil)) ||
		(xaBeA64FrAllocaBase(fr) < 0) ||
		alTruthy(hasFpGetP) ||
		alTruthy(xaCmodSandboxP(cmod))) {
		return alCons(ir, cmod)
	} else {
		sp := xaBeA64SwSplitPro(ir, 0, nil, nil, nil, nil, 0, 0)
		if (sp == nil) {
			return alCons(ir, cmod)
		} else {
			prePro := nth(0, sp)
			pro := nth(1, sp)
			rest := nth(2, sp)
			spillM := nth(3, sp)
			forbidWm := (536608768 | spillM)
			proLen := xaListLen(pro)
			allowSplit := (proLen <= 16)
			mayPloop := alAnd(
				(spillM == 0),
				func() any {
					return alAnd(
						allowSplit,
						func() any {
							return alAnd(
								pairp(rest),
								func() any {
									return alAnd(
										alEq(alHead(alHead(rest)), alSym("lbl")),
										func() any {
											return xaBeA64PeepLocalLblP(alHead(alTail(alHead(rest))))
										},
									)
								},
							)
						},
					)
				},
			)
			ploopSc := func() any {
				if alTruthy(mayPloop) {
					hdr := alHead(alTail(alHead(rest)))
					return xaBeA64SwScanPureLoop(
						alTail(rest),
						hdr,
						0,
						alPut(map[any]any{}, hdr, true),
						nil,
						[]any{alHead(rest)},
					)
				} else {
					return nil
				}
			}()
			candM := func() any { if (!(ploopSc == nil)) { return nil }; return xaBeA64SwPrefixCands(rest, map[any]any{}, map[any]any{}, forbidWm, nil, nil, nil, nil) }()
			if ((ploopSc == nil) && (candM == nil)) {
				return alCons(ir, cmod)
			} else {
				epiLblM := xaBeA64SwCollectEpiLbls(rest, map[any]any{})
				allExitM := xaBeA64SwCollectAllExits(rest, epiLblM, map[any]any{})
				ex2M := func() any { if alTruthy(allowSplit) { return xaBeA64SwCollectExit2s(rest, allExitM, epiLblM, allExitM) }; return allExitM }()
				ue1617 := xaBeA64PeepRegs1617UeLoop(rest, nil, nil, 0)
				x16Ok := ((ue1617 & 1) == 0)
				x17Ok := ((ue1617 & 2) == 0)
				ploop := func() any { if (!(ploopSc == nil)) { return xaBeA64SwTryPureLoop(prePro, pro, rest, ex2M, x16Ok, x17Ok, cmod) }; return nil }()
				if (!(ploop == nil)) {
					return ploop
				} else {
					candM1 := func() any { if (candM == nil) { return xaBeA64SwPrefixCands(rest, map[any]any{}, map[any]any{}, forbidWm, nil, nil, nil, nil) }; return candM }()
					if (candM1 == nil) {
						return alCons(ir, cmod)
					} else {
						es := xaBeA64SwScanExits(
							rest,
							rest,
							candM1,
							epiLblM,
							ex2M,
							allowSplit,
							x16Ok,
							x17Ok,
							nil,
							map[any]any{},
							map[any]any{},
							map[any]any{},
						)
						cleanM := nth(0, es)
						refM := nth(1, es)
						fallM := nth(2, es)
						if (alLen(cleanM) == 0) {
							return alCons(ir, cmod)
						} else {
							st := []any{rest, cleanM, allowSplit, x16Ok, x17Ok, proLen}
							cut := xaBeA64SwScanPrefixR6(
								rest,
								st,
								map[any]any{},
								map[any]any{},
								nil,
								forbidWm,
								0,
								0,
								nil,
								0,
								nil,
								nil,
								nil,
								nil,
								nil,
							)
							if (cut == nil) {
								return alCons(ir, cmod)
							} else {
								restores := nth(1, cut)
								rem0 := nth(2, cut)
								joinLbl := nth(3, cut)
								joinOrig := nth(4, cut)
								remLbl := func() any { if (pairp(rem0) && alEq(alHead(alHead(rem0)), alSym("lbl"))) { return nth(1, alHead(rem0)) }; return nil }()
								flp := func() any { if (!(remLbl == nil)) { return xaCmodLabel(".Lswf_", cmod) }; return alCons(nil, cmod) }()
								fallLbl := alHead(flp)
								cmod0 := alTail(flp)
								rw := xaBeA64SwRewritePfx(
									reverse(nth(0, cut)),
									pro,
									remLbl,
									fallLbl,
									restores,
									rest,
									map[any]any{},
									map[any]any{},
									cmod0,
									nil,
									nil,
								)
								pfxRw := nth(0, rw)
								stubs := nth(1, rw)
								hrefM := nth(2, rw)
								cmod1 := nth(3, rw)
								proWithFl := func() any { if (fallLbl == nil) { return pro }; return alCons([]any{alSym("lbl"), fallLbl}, pro) }()
								restores1 := xaBeA64SwPruneRestores(restores, rem0, nil)
								if (!(joinLbl == nil)) {
									lp := xaCmodLabel(".Lswb_", cmod1)
									blbl := alHead(lp)
									cmod2 := alTail(lp)
									tail0 := func() any { if (stubs == nil) { return rem0 }; return xaAppendFast(rem0, stubs) }()
									afterPro := xaAppendFast(
										restores1,
										alCons([]any{alSym("b"), blbl}, xaAppendFast(joinOrig, alCons([]any{alSym("lbl"), blbl}, tail0))),
									)
									ir1 := xaAppendFast(prePro, xaAppendFast(pfxRw, xaAppendFast(proWithFl, afterPro)))
									return alCons(ir1, cmod2)
								} else {
									deadM := xaBeA64SwDeadLbls(mapKeys(hrefM), hrefM, refM, fallM, cleanM, map[any]any{})
									rem1 := func() any { if (alLen(deadM) > 0) { return xaBeA64SwDropDeadExits(rem0, deadM, nil, nil) }; return rem0 }()
									tail := func() any { if (stubs == nil) { return rem1 }; return xaAppendFast(rem1, stubs) }()
									body1 := func() any { if (restores1 == nil) { return tail }; return xaAppendFast(restores1, tail) }()
									ir1 := xaAppendFast(prePro, xaAppendFast(pfxRw, xaAppendFast(proWithFl, body1)))
									return alCons(ir1, cmod1)
								}
							}
						}
					}
				}
			}
		}
	}
}

// Allocate one direct string alias label (`xjtb_*`) for an edge-copy-free jump-table target block.
func xaBeA64JtblRegBref(bref0 any, airFn any, ctx0 any, jmap any, cmod any) any {
	bjoinM := alAt(ctx0, 9)
	bref := func() any { if (bjoinM == nil) { return bref0 }; return xaBeA64ResolveBref(bref0, bjoinM, 6) }()
	dstBid := alGet(alAt(ctx0, 7), xaAirVOpArg1(bref))
	if ((dstBid == nil) ||
		alHas(jmap, dstBid) ||
		alTruthy(xaBeA64EdgeHasConstP(xaAirVOpArg2(bref))) ||
		pairp(xaBeA64BrefEdgeMovs(bref, airFn, ctx0))) {
		return alCons(jmap, cmod)
	} else {
		lp := xaCmodNextId(cmod)
		cm1 := alTail(lp)
		lbl := xaObjSym("xjtb_", alHead(lp), cm1)
		return alCons(alPut(jmap, dstBid, lbl), cm1)
	}
}

// Register direct jump-table block labels for all arms of one dense switch.
func xaBeA64JtblRegArms(arms any, airFn any, ctx0 any, jmap any, cmod any) any {
	if (arms == nil) {
		return alCons(jmap, cmod)
	} else {
		r := xaBeA64JtblRegBref(xaAirVOpArg2(alHead(arms)), airFn, ctx0, jmap, cmod)
		return xaBeA64JtblRegArms(alTail(arms), airFn, ctx0, alHead(r), alTail(r))
	}
}

// Scan a function's blocks once to assign direct string labels to edge-copy-free jump-table target blocks.
func xaBeA64CollectJtblBlks(blks any, i any, n any, airFn any, ctx0 any, jmap any, cmod any) any {
	if (i >= n) {
		return alCons(jmap, cmod)
	} else {
		blk := xaAirVBlkAt(blks, i)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) && alEqual(xaBeA64OpStr(xaAirTermOp(tm)), "switch")) {
			jinfo := xaBeA64SwitchJtblInfoFn(airFn, xaAirTermArgs(tm), xaAirFnValtbl(airFn))
			if (jinfo == nil) {
				return xaBeA64CollectJtblBlks(blks, alWrap((i + 1)), n, airFn, ctx0, jmap, cmod)
			} else {
				r1 := xaBeA64JtblRegBref(nth(5, jinfo), airFn, ctx0, jmap, cmod)
				r2 := xaBeA64JtblRegArms(nth(4, jinfo), airFn, ctx0, alHead(r1), alTail(r1))
				return xaBeA64CollectJtblBlks(blks, alWrap((i + 1)), n, airFn, ctx0, alHead(r2), alTail(r2))
			}
		} else {
			return xaBeA64CollectJtblBlks(blks, alWrap((i + 1)), n, airFn, ctx0, jmap, cmod)
		}
	}
}

// Scan emitted block order for cold single-GPR 0-FP `ret` blocks that can share a framed epilogue
// without adding branches to any hot return path. Returns `(host-bid . cold-map)` or nil.
func xaBeA64FindSharedEpi(ord any, blks any, rets any, valtbl any, hotBid any, firstCold any, coldM any) any {
	if (ord == nil) {
		host := func() any { if (!(hotBid == nil)) { return hotBid }; return firstCold }()
		nc := alLen(coldM)
		if ((!(host == nil)) && (((!(hotBid == nil)) && (nc >= 1)) || (nc >= 2))) {
			return alCons(host, coldM)
		} else {
			return nil
		}
	} else {
		bid := alHead(ord)
		blk := xaAirVBlkAt(blks, bid)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) && alEqual(xaBeA64OpStr(xaAirTermOp(tm)), "ret")) {
			part := xaBeA64PartitionRetArgs(xaAirTermArgs(tm), rets, valtbl, nil, nil)
			if ((alTail(part) == nil) && (xaListLen(alHead(part)) <= 1)) {
				coldP := xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")
				if alTruthy(coldP) {
					return xaBeA64FindSharedEpi(
						alTail(ord),
						blks,
						rets,
						valtbl,
						hotBid,
						func() any { if (firstCold == nil) { return bid }; return firstCold }(),
						alPut(coldM, bid, true),
					)
				} else {
					return xaBeA64FindSharedEpi(
						alTail(ord),
						blks,
						rets,
						valtbl,
						func() any { if (hotBid == nil) { return bid }; return hotBid }(),
						firstCold,
						coldM,
					)
				}
			} else {
				return xaBeA64FindSharedEpi(alTail(ord), blks, rets, valtbl, hotBid, firstCold, coldM)
			}
		} else {
			return xaBeA64FindSharedEpi(alTail(ord), blks, rets, valtbl, hotBid, firstCold, coldM)
		}
	}
}

// Emit one function's prologue, entry parameter setup, lowered blocks, shared cold epilogue, and cold stubs.
func xaBeA64EmitFnBodyEx(airLFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, fnLblMap any, dataMap any, blkLblMap any, bmap any, useCntM any, bjoinM any, emitOrd any, hasSwP any, cmod1 any, evP any) any {
	fname := xaAirFnName(airLFn)
	fnLbl := xaBeA64FnLbl(fname, fnLblMap)
	fattrs := xaAirFnAttrs(airLFn)
	noguardP := xaAirVHasAttrP(fattrs, "noguard")
	entryAliases := xaBeA64FnEntryAliases(fattrs, nil)
	splanM := xaBeA64SavePlanMap(xaAirRaResSavePlan(raRes), map[any]any{})
	ctx0 := []any{fnLblMap, dataMap, locMap, vmap, fr, raRes, blkLblMap, bmap, useCntM, bjoinM, splanM}
	blks := xaAirFnBlocks(airLFn)
	jres := func() any { if alTruthy(hasSwP) { return xaBeA64CollectJtblBlks(blks, 0, xaAirVNblks(blks), airLFn, ctx0, map[any]any{}, cmod1) }; return alCons(nil, cmod1) }()
	cmod2 := alTail(jres)
	epiHit := func() any {
		if ((!alTruthy(xaBeA64FrFramelessP(fr))) && (xaBeA64FrProfFid(fr) == nil)) {
			return xaBeA64FindSharedEpi(
				emitOrd,
				blks,
				xaAirFnRets(airLFn),
				xaAirFnValtbl(airLFn),
				nil,
				nil,
				map[any]any{},
			)
		} else {
			return nil
		}
	}()
	epiR := func() any { if (epiHit == nil) { return alCons(nil, cmod2) }; return xaCmodLabel(".Lepi_", cmod2) }()
	epiInfo := func() any { if (epiHit == nil) { return nil }; return []any{alHead(epiHit), alHead(epiR), alTail(epiHit)} }()
	noTcP := xaBeA64FnNoTcP(airLFn)
	ctx := []any{
		fnLblMap,
		dataMap,
		locMap,
		vmap,
		fr,
		raRes,
		blkLblMap,
		bmap,
		useCntM,
		bjoinM,
		splanM,
		alHead(jres),
		epiInfo,
		cmod1,
		noTcP,
		evP,
	}
	st0 := []any{nil, nil, xaDwsX64Reset(alTail(epiR))}
	st1 := xaBeA64EmitPrologueOpts(fnLbl, entryAliases, noguardP, fr, st0)
	st2 := xaBeA64EmitEntryParamsDm(airLFn, raRes, locMap, vmap, fr, target, cloSelfVids, dataMap, st1)
	st3 := xaBeA64LowerBlksLoop(emitOrd, airLFn, ctx, st2)
	cold := reverse(nth(1, st3))
	irList := xaRevPrepend(
		nth(0, st3),
		func() any { if alTruthy(evP) { return alCons([]any{alSym("air-mark"), alSym("cold")}, cold) }; return cold }(),
	)
	return alCons(irList, xaDwsA64SaveMap(nth(2, st3), xaDwsX64Map(st3)))
}

// Emit one function's lowered AArch64 IR using default switch and bool-join settings.
func xaBeA64EmitFnBody(airLFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, fnLblMap any, dataMap any, blkLblMap any, bmap any, useCntM any, emitOrd any, cmod1 any) any {
	return xaBeA64EmitFnBodyEx(
		airLFn,
		raRes,
		locMap,
		vmap,
		fr,
		target,
		cloSelfVids,
		fnLblMap,
		dataMap,
		blkLblMap,
		bmap,
		useCntM,
		nil,
		emitOrd,
		true,
		cmod1,
		nil,
	)
}

// Scan one AIR-L function's block terminators to check single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
func xaBeA64SvScanBlks(blks any, i any, n any, fnLblMap any, deps any) any {
	if (i >= n) {
		return alCons(true, deps)
	} else {
		blk := xaAirVBlkAt(blks, i)
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaBeA64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
		} else {
			top := xaBeA64OpStr(xaAirTermOp(tm))
			targs := xaAirTermArgs(tm)
			if alEqual(top, "ret") {
				if (xaListLen(targs) > 1) {
					return alCons(nil, nil)
				} else {
					return xaBeA64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
				}
			} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) {
				flbl := xaBeA64FnLbl(xaAirVCalleeName(targs), fnLblMap)
				return xaBeA64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, alCons(flbl, deps))
			} else if alEqual(top, "tailcall.rt") {
				rnm := xaAirVCalleeName(targs)
				if alTruthy(xaBeA64PeepRtSvP(rnm)) {
					return xaBeA64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if (alEqual(top, "tailcall.clo") || alEqual(top, "h.catch-ret")) {
				return alCons(nil, nil)
			} else {
				return xaBeA64SvScanBlks(blks, alWrap((i + 1)), n, fnLblMap, deps)
			}
		}
	}
}

// True when `blks[i..n)` contains at least one `ret` or `tailcall*` exit (excludes 0-exit noreturn functions).
// local
func xaBeA64SvHasExitP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
		top := func() any { if (tm == nil) { return "" }; return xaBeA64OpStr(xaAirTermOp(tm)) }()
		if (alEqual(top, "ret") ||
			alEqual(top, "tailcall") ||
			alEqual(top, "tailcall.u") ||
			alEqual(top, "tailcall.rt")) {
			return true
		} else {
			return xaBeA64SvHasExitP(blks, alWrap((i + 1)), n)
		}
	}
}

// Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
// `raw-mv`, `sv-nomv*`, multi-value, `var-results`, and `noreturn`/0-exit functions never enter `sv-m`.
func xaBeA64SvInitLoop(funcs any, fnLblMap any, svM any, deps any) any {
	if (funcs == nil) {
		return alCons(svM, deps)
	} else {
		fn := alHead(funcs)
		blks := xaAirFnBlocks(fn)
		nb := xaAirVNblks(blks)
		attrs := xaAirFnAttrs(fn)
		flbl := xaBeA64FnLbl(xaAirFnName(fn), fnLblMap)
		sr := func() any {
			if (alTruthy(xaAirFnNoSvClearP(fn)) ||
				(xaListLen(xaAirFnRets(fn)) > 1) ||
				alTruthy(xaAirVHasAttrP(attrs, "var-results")) ||
				alTruthy(xaAirVHasAttrP(attrs, "noreturn")) ||
				(!(alTruthy(xaBeA64SvHasExitP(blks, 0, nb))))) {
				return alCons(nil, nil)
			} else {
				return xaBeA64SvScanBlks(blks, 0, nb, fnLblMap, nil)
			}
		}()
		if alTruthy(alHead(sr)) {
			return xaBeA64SvInitLoop(
				alTail(funcs),
				fnLblMap,
				alPut(svM, flbl, true),
				func() any { if (alTail(sr) == nil) { return deps }; return alCons(alCons(flbl, alTail(sr)), deps) }(),
			)
		} else {
			return xaBeA64SvInitLoop(alTail(funcs), fnLblMap, svM, deps)
		}
	}
}

// Check whether every tailcall dependency label in `ds` remains present in `sv-m`.
func xaBeA64SvDepsOkP(ds any, svM any) any {
	if (ds == nil) {
		return true
	} else if (!(alHas(svM, alHead(ds)))) {
		return nil
	} else {
		return xaBeA64SvDepsOkP(alTail(ds), svM)
	}
}

// One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
func xaBeA64SvPrunePass(deps any, svM any, keep any, chg any) any {
	if (deps == nil) {
		return []any{svM, keep, chg}
	} else {
		ent := alHead(deps)
		flbl := alHead(ent)
		if (!(alHas(svM, flbl))) {
			return xaBeA64SvPrunePass(alTail(deps), svM, keep, chg)
		} else if alTruthy(xaBeA64SvDepsOkP(alTail(ent), svM)) {
			return xaBeA64SvPrunePass(alTail(deps), svM, alCons(ent, keep), chg)
		} else {
			return xaBeA64SvPrunePass(alTail(deps), alDel(svM, flbl), keep, true)
		}
	}
}

// Iterate single-value tailcall pruning to a fixed point.
func xaBeA64SvFixpoint(deps any, svM any) any {
	pr := xaBeA64SvPrunePass(deps, svM, nil, nil)
	if alTruthy(nth(2, pr)) {
		return xaBeA64SvFixpoint(nth(1, pr), nth(0, pr))
	} else {
		return nth(0, pr)
	}
}

// Compute the exact set of module function labels guaranteed to return with `[x28 + 224] == 0`.
func xaBeA64ComputeSvLbls(funcs any, fnLblMap any) any {
	ir := xaBeA64SvInitLoop(funcs, fnLblMap, map[any]any{}, nil)
	if (alTail(ir) == nil) {
		return alHead(ir)
	} else {
		return xaBeA64SvFixpoint(alTail(ir), alHead(ir))
	}
}

// Zero-alloc prescan checking whether `xs` contains any fallthrough `(b L); (lbl L)` or adjacent same-reg reload.
// local
func xaBeA64PeepHasFinalReloadP(xs any, safeSlotMin any, prev any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alEq(op, alSym("b")) &&
			pairp(alTail(xs)) &&
			alEq(alHead(alHead(alTail(xs))), alSym("lbl")) &&
			alEqual(alHead(alTail(ins)), alHead(alTail(alHead(alTail(xs)))))) {
			return true
		} else if ((safeSlotMin < -8) &&
			alEq(op, alSym("ldur-x")) &&
			alEqual(nth(2, ins), 29) &&
			(alHead(alTail(ins)) < 29) &&
			(nth(3, ins) < -8) &&
			(nth(3, ins) >= safeSlotMin) &&
			(!(prev == nil)) &&
			alTruthy(func() any {
				__xar_case_k := alHead(prev)
				switch __xar_case_k {
				case alSym("stur-x"):
					return alEqual(alTail(prev), alTail(ins))
				case alSym("stp-off"):
					return alAnd(
						alEqual(nth(3, prev), 29),
						func() any {
							return func() any {
								off := alWrap((nth(4, prev) * 8))
								rt := alHead(alTail(ins))
								return ((alEqual(nth(3, ins), off) && alEqual(alHead(alTail(prev)), rt)) ||
									(alEqual(nth(3, ins), alWrap((off + 8))) && alEqual(nth(2, prev), rt)))
							}()
						},
					)
				default:
					return nil
				}
			}())) {
			return true
		} else {
			return xaBeA64PeepHasFinalReloadP(alTail(xs), safeSlotMin, ins)
		}
	}
}

// Scan IR once to gather saturated label reference counts, non-fallthrough local labels, and whether any sinkable `mov-rr` exists.
// local
func xaBeA64ScmScan(xs any, prevTerm any, refM any, nfM any, hasCand any) any {
	if (xs == nil) {
		return []any{refM, nfM, hasCand}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			l := alHead(alTail(ins))
			nf1 := func() any { if (alTruthy(prevTerm) && alTruthy(xaBeA64PeepLocalLblP(l))) { return alPut(nfM, l, true) }; return nfM }()
			return xaBeA64ScmScan(alTail(xs), nil, refM, nf1, hasCand)
		case alSym("b"), alSym("b-far"):
			return xaBeA64ScmScan(alTail(xs), true, xaBeA64PeepBumpRef(refM, alHead(alTail(ins))), nfM, hasCand)
		case alSym("br"), alSym("ret"), alSym("brk"):
			return xaBeA64ScmScan(alTail(xs), true, refM, nfM, hasCand)
		case alSym("u64-lbl"), alSym("addr"):
			return xaBeA64ScmScan(alTail(xs), nil, xaBeA64PeepBumpRef(refM, alHead(alTail(ins))), nfM, hasCand)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
			return xaBeA64ScmScan(alTail(xs), nil, xaBeA64PeepBumpRef(refM, nth(2, ins)), nfM, hasCand)
		case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("adr-str-x"):
			return xaBeA64ScmScan(alTail(xs), nil, xaBeA64PeepBumpRef(refM, nth(3, ins)), nfM, hasCand)
		case alSym("mov-rr"):
			d := alHead(alTail(ins))
			s := nth(2, ins)
			ok := alOr(
				hasCand,
				func() any {
					return ((d >= 0) &&
						(d <= 28) &&
						(s >= 0) &&
						(s <= 28) &&
						(!(d == s)) &&
						(!(d == 16)) &&
						(!(d == 17)) &&
						(!(s == 16)) &&
						(!(s == 17)))
				},
			)
			return xaBeA64ScmScan(alTail(xs), nil, refM, nfM, ok)
		default:
			return xaBeA64ScmScan(alTail(xs), nil, refM, nfM, hasCand)
		}
	}
}

// Prove GPR bit `dbit` is unconditionally overwritten before any read within `fuel` straight-line fallthrough ops.
// local
func xaBeA64ScmDeadFtP(xs any, dbit any, fuel any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("svc"), alSym("brk"):
			return nil
		default:
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			use := (ud & 536870911)
			def_2 := alShr(ud, 29)
			if (!((use & dbit) == 0)) {
				return nil
			} else if (!((def_2 & dbit) == 0)) {
				return true
			} else {
				return xaBeA64ScmDeadFtP(alTail(xs), dbit, alWrap((fuel - 1)))
			}
		}
	}
}

// Match `(mov-rr d s)` followed by 0..4 non-conflicting ops and a conditional branch to a single-pred non-fallthrough label
// where `d` is killed on the fallthrough path; returns the target label or nil.
// local
func xaBeA64ScmMatch(xs any, d any, dbit any, sbit any, refM any, nfM any, insM any, fuel any) any {
	if ((xs == nil) || (fuel < 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("svc"), alSym("brk"):
			return nil
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
			isTb := (alEq(op, alSym("tbz")) ||
				alEq(op, alSym("tbz-far")) ||
				alEq(op, alSym("tbnz")) ||
				alEq(op, alSym("tbnz-far")))
			isBc := (alEq(op, alSym("bcond")) || alEq(op, alSym("bcond-far")))
			tgt := func() any { if alTruthy(isTb) { return nth(3, ins) }; return nth(2, ins) }()
			if ((alTruthy(isBc) || (!(alHead(alTail(ins)) == d))) &&
				alTruthy(xaBeA64PeepLocalLblP(tgt)) &&
				alEqual(alGet(refM, tgt), 1) &&
				alHas(nfM, tgt) &&
				(!(alHas(insM, tgt))) &&
				alTruthy(xaBeA64ScmDeadFtP(alTail(xs), dbit, 5))) {
				return tgt
			} else {
				return nil
			}
		default:
			if (fuel == 0) {
				return nil
			} else {
				ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
				use := (ud & 536870911)
				def_2 := alShr(ud, 29)
				if ((((use | def_2) & dbit) == 0) && ((def_2 & sbit) == 0)) {
					return xaBeA64ScmMatch(alTail(xs), d, dbit, sbit, refM, nfM, insM, alWrap((fuel - 1)))
				} else {
					return nil
				}
			}
		}
	}
}

// Collect `(drop-m . ins-m)` maps of hot-path `mov-rr` instructions safe to sink into single-pred cold targets.
// local
func xaBeA64ScmCollect(xs any, idx any, refM any, nfM any, dropM any, insM any) any {
	if (xs == nil) {
		return alCons(dropM, insM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("mov-rr")) {
			d := alHead(alTail(ins))
			s := nth(2, ins)
			if ((d >= 0) &&
				(d <= 28) &&
				(s >= 0) &&
				(s <= 28) &&
				(!(d == s)) &&
				(!(d == 16)) &&
				(!(d == 17)) &&
				(!(s == 16)) &&
				(!(s == 17))) {
				tgt := xaBeA64ScmMatch(alTail(xs), d, xaBeA64PeepGbit(d), xaBeA64PeepGbit(s), refM, nfM, insM, 4)
				if (tgt == nil) {
					return xaBeA64ScmCollect(alTail(xs), alWrap((idx + 1)), refM, nfM, dropM, insM)
				} else {
					return xaBeA64ScmCollect(
						alTail(xs),
						alWrap((idx + 1)),
						refM,
						nfM,
						alPut(dropM, idx, true),
						alPut(insM, tgt, ins),
					)
				}
			} else {
				return xaBeA64ScmCollect(alTail(xs), alWrap((idx + 1)), refM, nfM, dropM, insM)
			}
		} else {
			return xaBeA64ScmCollect(alTail(xs), alWrap((idx + 1)), refM, nfM, dropM, insM)
		}
	}
}

// Rewrite `xs` by dropping sunk `mov-rr` instructions at their original indices and inserting them at their target labels.
// local
func xaBeA64ScmApply(xs any, idx any, dropM any, insM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if alHas(dropM, idx) {
			return xaBeA64ScmApply(alTail(xs), alWrap((idx + 1)), dropM, insM, acc)
		} else if (alEq(alHead(ins), alSym("lbl")) && alHas(insM, alHead(alTail(ins)))) {
			return xaBeA64ScmApply(
				alTail(xs),
				alWrap((idx + 1)),
				dropM,
				insM,
				alCons(alGet(insM, alHead(alTail(ins))), alCons(ins, acc)),
			)
		} else {
			return xaBeA64ScmApply(alTail(xs), alWrap((idx + 1)), dropM, insM, alCons(ins, acc))
		}
	}
}

// Zero-alloc lookahead checking whether a `mov-rr d s` is followed within 0..4 ops by a local conditional branch
// whose fallthrough kills `d`.
// local
func xaBeA64ScmQuickHitP(xs any, d any, dbit any, sbit any, fuel any) any {
	if ((xs == nil) || (fuel < 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("svc"), alSym("brk"):
			return nil
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
			isTb := (alEq(op, alSym("tbz")) ||
				alEq(op, alSym("tbz-far")) ||
				alEq(op, alSym("tbnz")) ||
				alEq(op, alSym("tbnz-far")))
			isBc := (alEq(op, alSym("bcond")) || alEq(op, alSym("bcond-far")))
			tgt := func() any { if alTruthy(isTb) { return nth(3, ins) }; return nth(2, ins) }()
			return alAnd(
				alOr(isBc, func() any { return (!(alHead(alTail(ins)) == d)) }),
				func() any {
					return alAnd(xaBeA64PeepLocalLblP(tgt), func() any { return xaBeA64ScmDeadFtP(alTail(xs), dbit, 5) })
				},
			)
		default:
			if (fuel == 0) {
				return nil
			} else {
				ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
				use := (ud & 536870911)
				def_2 := alShr(ud, 29)
				if ((((use | def_2) & dbit) == 0) && ((def_2 & sbit) == 0)) {
					return xaBeA64ScmQuickHitP(alTail(xs), d, dbit, sbit, alWrap((fuel - 1)))
				} else {
					return nil
				}
			}
		}
	}
}

// Zero-alloc prescan checking whether `ir` has any potential cold-branch `mov-rr` candidate before building label maps.
// local
func xaBeA64ScmQuickP(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("mov-rr")) &&
			alTruthy(func() any {
				d := alHead(alTail(ins))
				s := nth(2, ins)
				return alAnd(
					(d >= 0),
					func() any {
						return alAnd(
							(d <= 28),
							func() any {
								return alAnd(
									(s >= 0),
									func() any {
										return alAnd(
											(s <= 28),
											func() any {
												return alAnd(
													(!(d == s)),
													func() any {
														return alAnd(
															(!(d == 16)),
															func() any {
																return alAnd(
																	(!(d == 17)),
																	func() any {
																		return alAnd(
																			(!(s == 16)),
																			func() any {
																				return alAnd(
																					(!(s == 17)),
																					func() any {
																						return xaBeA64ScmQuickHitP(alTail(xs), d, xaBeA64PeepGbit(d), xaBeA64PeepGbit(s), 4)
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
			}())) {
			return true
		} else {
			return xaBeA64ScmQuickP(alTail(xs))
		}
	}
}

// Sink hot-path `mov-rr` instructions across 0..4 non-conflicting ops and a conditional branch into single-predecessor
// non-fallthrough target blocks whenever the destination register is killed on the fallthrough path.
func xaBeA64PeepSinkColdMov(ir any) any {
	if ((ir == nil) || (!alTruthy(xaBeA64ScmQuickP(ir)))) {
		return ir
	} else {
		sc := xaBeA64ScmScan(ir, nil, map[any]any{}, map[any]any{}, nil)
		refM := nth(0, sc)
		nfM := nth(1, sc)
		hasCand := nth(2, sc)
		if ((!alTruthy(hasCand)) || (alLen(nfM) == 0)) {
			return ir
		} else {
			cm := xaBeA64ScmCollect(ir, 0, refM, nfM, map[any]any{}, map[any]any{})
			if (alLen(alHead(cm)) == 0) {
				return ir
			} else {
				return xaBeA64ScmApply(ir, 0, alHead(cm), alTail(cm), nil)
			}
		}
	}
}

// Drop unreachable dead `(b L)` (and its preceding unreferenced local labels) after an unconditional control transfer.
// local
func xaBeA64PeepDropDeadJmps(xs any, refM any, dead any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			l := alHead(alTail(ins))
			if (alTruthy(xaBeA64PeepLocalLblP(l)) && (!(alHas(refM, l)))) {
				return xaBeA64PeepDropDeadJmps(alTail(xs), refM, dead, acc)
			} else {
				return xaBeA64PeepDropDeadJmps(alTail(xs), refM, nil, alCons(ins, acc))
			}
		} else if (alTruthy(dead) && alEq(op, alSym("b"))) {
			return xaBeA64PeepDropDeadJmps(alTail(xs), refM, true, acc)
		} else if (alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk"))) {
			return xaBeA64PeepDropDeadJmps(alTail(xs), refM, true, alCons(ins, acc))
		} else {
			return xaBeA64PeepDropDeadJmps(alTail(xs), refM, nil, alCons(ins, acc))
		}
	}
}

// Fast single-purpose scan collecting only local `L: b M` mappings (zero `cond-m` map allocation) and fallthrough `b L`.
// local
func xaBeA64PeepBuildJmpOnly(xs any, jmpM any, hasFt any) any {
	if (xs == nil) {
		return alCons(jmpM, hasFt)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if (alEq(op, alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(alHead(alTail(ins))))) {
			l := alHead(alTail(ins))
			tl := xaBeA64PeepFirstNonlblTail(r1)
			nxt := func() any { if (tl == nil) { return nil }; return alHead(tl) }()
			if ((!(nxt == nil)) &&
				alEq(alHead(nxt), alSym("b")) &&
				alTruthy(xaBeA64PeepLocalLblP(alHead(alTail(nxt)))) &&
				(!(alEqual(alHead(alTail(nxt)), l)))) {
				return xaBeA64PeepBuildJmpOnly(r1, alPut(jmpM, l, alHead(alTail(nxt))), hasFt)
			} else {
				return xaBeA64PeepBuildJmpOnly(r1, jmpM, hasFt)
			}
		} else if ((!alTruthy(hasFt)) &&
			alEq(op, alSym("b")) &&
			alTruthy(xaBeA64PeepLeadingLblP(r1, alHead(alTail(ins))))) {
			return xaBeA64PeepBuildJmpOnly(r1, jmpM, true)
		} else {
			return xaBeA64PeepBuildJmpOnly(r1, jmpM, hasFt)
		}
	}
}

// Fast late jump-threading pass after shrink-wrap/DCE: threads local `L: b M` chains (preserving `bp-lbls`) and drops orphaned `b M`.
// local
func xaBeA64PeepThreadJmpsLate(irList any, bpLbls any) any {
	r := xaBeA64PeepBuildJmpOnly(irList, map[any]any{}, nil)
	jm := xaBeA64PeepDropKeys(alHead(r), bpLbls)
	hasJm := (alLen(jm) > 0)
	if (!(alTruthy(hasJm) || alTruthy(alTail(r)))) {
		return irList
	} else {
		rw := xaBeA64PeepRewriteJmpsEx(
			irList,
			func() any { if alTruthy(hasJm) { return jm }; return nil }(),
			nil,
			nil,
		)
		refs := func() any { if alTruthy(hasJm) { return xaBeA64PeepCountRefs(rw, map[any]any{}) }; return nil }()
		if (refs == nil) {
			return rw
		} else {
			return xaBeA64PeepDropDeadJmps(rw, refs, nil, nil)
		}
	}
}

// Drop an adjacent same-register reload of a private frame slot or a fallthrough `(b L); (lbl L)` after late passes.
// Keep the store (including GC roots), and never cross a label, call, or other instruction.
func xaBeA64PeepFinalReloads(xs any, safeSlotMin any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeA64PeepHasFinalReloadP(xs, safeSlotMin, nil))))) {
		return xs
	} else {
		return xaBeA64PeepFinalReloadsLoop(xs, safeSlotMin, acc)
	}
}

// Rewriting loop for `xa-be-a64-peep-final-reloads` invoked only when at least one reload or fallthrough jump exists.
// local
func xaBeA64PeepFinalReloadsLoop(xs any, safeSlotMin any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		previous := func() any { if (acc == nil) { return nil }; return alHead(acc) }()
		if (alEq(alHead(ins), alSym("b")) &&
			pairp(alTail(xs)) &&
			alEq(alHead(alHead(alTail(xs))), alSym("lbl")) &&
			alEqual(alHead(alTail(ins)), alHead(alTail(alHead(alTail(xs)))))) {
			return xaBeA64PeepFinalReloadsLoop(alTail(xs), safeSlotMin, acc)
		} else if ((safeSlotMin < -8) &&
			alEq(alHead(ins), alSym("ldur-x")) &&
			alEqual(nth(2, ins), 29) &&
			(alHead(alTail(ins)) < 29) &&
			(nth(3, ins) < -8) &&
			(nth(3, ins) >= safeSlotMin) &&
			(!(previous == nil)) &&
			alTruthy(func() any {
				__xar_case_k := alHead(previous)
				switch __xar_case_k {
				case alSym("stur-x"):
					return alEqual(alTail(previous), alTail(ins))
				case alSym("stp-off"):
					return alAnd(
						alEqual(nth(3, previous), 29),
						func() any {
							return func() any {
								off := alWrap((nth(4, previous) * 8))
								rt := alHead(alTail(ins))
								return ((alEqual(nth(3, ins), off) && alEqual(alHead(alTail(previous)), rt)) ||
									(alEqual(nth(3, ins), alWrap((off + 8))) && alEqual(nth(2, previous), rt)))
							}()
						},
					)
				default:
					return nil
				}
			}())) {
			return xaBeA64PeepFinalReloadsLoop(alTail(xs), safeSlotMin, acc)
		} else {
			return xaBeA64PeepFinalReloadsLoop(alTail(xs), safeSlotMin, alCons(ins, acc))
		}
	}
}

// Check whether one block contains any volatile memory op (`l.load.vol` or `l.store.vol`).
// local
func xaBeA64BlkHasVolP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		op := xaAirInstOp(xaAirVInstAt(insts, i))
		return (alEq(op, alSym("l.load.vol")) ||
			alEqual(op, "l.load.vol") ||
			alEq(op, alSym("l.store.vol")) ||
			alEqual(op, "l.store.vol"))
	}()) {
		return true
	} else {
		return xaBeA64BlkHasVolP(insts, alWrap((i + 1)), n)
	}
}

// Check whether any block in `blks` contains a volatile load or store, so post-peephole LDP/STP pairing stays frame-only.
// local
func xaBeA64FnHasVolP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, i))
		if alTruthy(xaBeA64BlkHasVolP(insts, 0, xaAirVNinsts(insts))) {
			return true
		} else {
			return xaBeA64FnHasVolP(blks, alWrap((i + 1)), n)
		}
	}
}

// Bit `(1 << r)` for allocatable caller-saved AArch64 GPRs `x0..x15`, or 0 for callee-saved/reserved registers.
// local
func xaBeA64IpraRbit(r any) any {
	if (numberp(r) && (!f64p(r)) && (r >= 0) && (r < 16)) {
		return alWrap(alShl(1, r))
	} else {
		return 0
	}
}

// String labels defined in one AArch64 function IR list (its entry label and aliases).
// local
func xaBeA64IpraOwnLbls(ir any, m any) any {
	if (ir == nil) {
		return m
	} else if (alEq(alHead(alHead(ir)), alSym("lbl")) && stringp(nth(1, alHead(ir)))) {
		return xaBeA64IpraOwnLbls(alTail(ir), alPut(m, nth(1, alHead(ir)), true))
	} else {
		return xaBeA64IpraOwnLbls(alTail(ir), m)
	}
}

// Map every string label defined in `ir` to `mask`.
// local
func xaBeA64IpraPutLbls(ir any, mask any, m any) any {
	if (ir == nil) {
		return m
	} else if (alEq(alHead(alHead(ir)), alSym("lbl")) && stringp(nth(1, alHead(ir)))) {
		return xaBeA64IpraPutLbls(alTail(ir), mask, alPut(m, nth(1, alHead(ir)), mask))
	} else {
		return xaBeA64IpraPutLbls(alTail(ir), mask, m)
	}
}

// Caller-saved GPR clobber mask contributed by one AArch64 instruction, or -1 if outside the audited integer set.
// local
func xaBeA64IpraInsMask(ins any, own any, lblM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("align8"), alSym("align16"), alSym("align32"), alSym("nop"), alSym("ret"), alSym("brk"), alSym("dmb-ish"), alSym("dmb-ishld"), alSym("dmb-osh"), alSym("dmb-oshld"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("stp-off"):
		return 0
	case alSym("stp-pre"):
		if (nth(3, ins) == 31) {
			return 0
		} else {
			return -1
		}
	case alSym("b"), alSym("bl"):
		return xaBeX64IpraTgtMask(alHead(alTail(ins)), own, lblM)
	case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
		return xaBeX64IpraTgtMask(nth(2, ins), own, lblM)
	case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
		return xaBeX64IpraTgtMask(nth(3, ins), own, lblM)
	case alSym("ldp-off"):
		return (xaBeA64IpraRbit(nth(1, ins)) | xaBeA64IpraRbit(nth(2, ins)))
	case alSym("ldp-post"):
		if (nth(3, ins) == 31) {
			return (xaBeA64IpraRbit(nth(1, ins)) | xaBeA64IpraRbit(nth(2, ins)))
		} else {
			return -1
		}
	case alSym("mov-rr"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("neg-r"), alSym("mvn-r"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("madd"), alSym("msub"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("ror-i32"), alSym("ror-i64"), alSym("ubfm"), alSym("sbfm"), alSym("rbit"), alSym("clz"), alSym("rev"), alSym("rev32"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("mrs-cntvct"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"):
		return xaBeA64IpraRbit(nth(1, ins))
	case alSym("adr-str-x"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return xaBeA64IpraRbit(nth(2, ins))
	default:
		return -1
	}
}

// Union of caller-saved `x0..x15` clobber bits across `ir`, or -1 if any instruction is outside the audited set.
// local
func xaBeA64IpraIrMask(ir any, own any, lblM any, acc any) any {
	if (ir == nil) {
		return (acc & 65535)
	} else {
		m := xaBeA64IpraInsMask(alHead(ir), own, lblM)
		if (m < 0) {
			return -1
		} else {
			return xaBeA64IpraIrMask(alTail(ir), own, lblM, (acc | m))
		}
	}
}

// True when instruction slice i..n-1 of one AIR block has no calls, safepoints, or GC ops (true leaf check).
// local
func xaBeA64IpraInstsNogcP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		attrs := xaAirInstAttrs(ins)
		if (alTruthy(xaAirVHasAttrP(attrs, "safepoint")) ||
			alEqual(op, "l.gc.check") ||
			alEqual(op, "l.store.wb") ||
			alEqual(op, "h.case") ||
			alEqual(op, "h.catch.enter") ||
			alEqual(op, "call") ||
			alEqual(op, "call.u") ||
			alEqual(op, "call.ind") ||
			alEqual(op, "call.rt") ||
			alEqual(op, "call.clo") ||
			((alLen(op) >= 7) && alTruthy(stringEqAt(op, 0, "h.alloc")))) {
			return nil
		} else {
			return xaBeA64IpraInstsNogcP(insts, alWrap((i + 1)), n)
		}
	}
}

// True when every block in `blks` has no calls, tailcalls, safepoints, or GC ops (transitively GC-free leaf).
// local
func xaBeA64IpraBlksNogcP(blks any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if ((!(alEqual(top, "tailcall"))) &&
			(!(alEqual(top, "tailcall.u"))) &&
			(!(alEqual(top, "tailcall.rt"))) &&
			(!(alEqual(top, "tailcall.clo"))) &&
			(!(alEqual(top, "h.catch-ret"))) &&
			alTruthy(xaBeA64IpraInstsNogcP(insts, 0, xaAirVNinsts(insts)))) {
			return xaBeA64IpraBlksNogcP(blks, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Collect eligible GC-free `no-tc` integer/pointer leaf names in `funcs`.
// local
func xaBeA64IpraLeafSet(funcs any, m any) any {
	if (funcs == nil) {
		return m
	} else if alTruthy(func() any {
		fn := alHead(funcs)
		return alAnd(
			xaAirVHasAttrP(xaAirFnAttrs(fn), "no-tc"),
			func() any {
				return alAnd(
					xaBeX64IpraIntParamsP(xaAirFnParams(fn)),
					func() any {
						return alAnd(
							xaBeX64IpraIntTysP(xaAirFnRets(fn)),
							func() any {
								return func() any {
									blks := xaAirFnBlocks(fn)
									return xaBeA64IpraBlksNogcP(blks, 0, xaAirVNblks(blks))
								}()
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeA64IpraLeafSet(alTail(funcs), alPut(m, xaAirFnName(alHead(funcs)), true))
	} else {
		return xaBeA64IpraLeafSet(alTail(funcs), m)
	}
}

// Initialize module IPRA state `(vec leaf-m fn-mask-m lbl-mask-m called-m)` for AArch64 `no-tc` modules, or nil.
// local
func xaBeA64IpraInit(funcs any) any {
	leafM := xaBeA64IpraLeafSet(funcs, map[any]any{})
	if (alLen(leafM) == 0) {
		return nil
	} else {
		return []any{leafM, map[any]any{}, map[any]any{}, xaBeX64IpraCallees(funcs, leafM, map[any]any{})}
	}
}

// Record one compiled eligible leaf's exact `x0..x15` clobber mask under its name and entry labels.
// local
func xaBeA64IpraRecord(ipra any, fn any, ir any) any {
	if ((ipra == nil) || (!(alHas(alVecRef(ipra, 0), xaAirFnName(fn))))) {
		return ipra
	} else {
		mask := xaBeA64IpraIrMask(ir, xaBeA64IpraOwnLbls(ir, map[any]any{}), alVecRef(ipra, 2), 0)
		if (mask < 0) {
			return ipra
		} else {
			return []any{
				alVecRef(ipra, 0),
				alPut(alVecRef(ipra, 1), xaAirFnName(fn), mask),
				xaBeA64IpraPutLbls(ir, mask, alVecRef(ipra, 2)),
				alVecRef(ipra, 3),
			}
		}
	}
}

// Prepend `(align32)` before any raw leaf called by another function in the module.
// local
func xaBeA64IpraAlign(ir any, fn any, ipra any) any {
	if ((!(ipra == nil)) && alHas(alVecRef(ipra, 3), xaAirFnName(fn))) {
		return alCons([]any{alSym("align32")}, ir)
	} else {
		return ir
	}
}

// Map AArch64 caller-saved GPR number `0..15` to its RA register name.
// local
func xaBeA64IpraGprName(r any) any {
	__xar_case_k := r
	switch __xar_case_k {
	case 0:
		return "x0"
	case 1:
		return "x1"
	case 2:
		return "x2"
	case 3:
		return "x3"
	case 4:
		return "x4"
	case 5:
		return "x5"
	case 6:
		return "x6"
	case 7:
		return "x7"
	case 8:
		return "x8"
	case 9:
		return "x9"
	case 10:
		return "x10"
	case 11:
		return "x11"
	case 12:
		return "x12"
	case 13:
		return "x13"
	case 14:
		return "x14"
	case 15:
		return "x15"
	default:
		return nil
	}
}

// Build the RA clobber name list for bits set in `mask` across `0..15`.
// local
func xaBeA64IpraMaskNames(r any, mask any, acc any) any {
	if (r >= 16) {
		return reverse(acc)
	} else if ((mask & alWrap(alShl(1, r))) == 0) {
		return xaBeA64IpraMaskNames(alWrap((r + 1)), mask, acc)
	} else {
		return xaBeA64IpraMaskNames(alWrap((r + 1)), mask, alCons(xaBeA64IpraGprName(r), acc))
	}
}

// Eligible AArch64 IPRA call-site clobber mask (callee mask | arg regs | x0), or -1 if ineligible.
// local
func xaBeA64IpraSiteMask(ins any, mi any, ipraM any, valtbl any) any {
	args := xaAirInstArgs(ins)
	callee := func() any { if pairp(args) { return xaAirVCalleeName(args) }; return nil }()
	nargs := func() any { if pairp(args) { return xaListLen(alTail(args)) }; return 0 }()
	if (stringp(callee) &&
		alHas(ipraM, callee) &&
		(alVecRef(mi, 4) == 2) &&
		(nargs <= 8) &&
		alTruthy(xaBeX64IpraIntArgsP(alTail(args), valtbl)) &&
		alTruthy(xaBeX64IpraIntDstsP(xaAirInstDsts(ins))) &&
		alTruthy(xaBeX64LeafCallP(alStr(xaAirInstOp(ins)), callee, xaAirInstAttrs(ins), ipraM))) {
		return (alGet(ipraM, callee) | (1 | alWrap((alWrap(alShl(1, nargs)) - 1))))
	} else {
		return -1
	}
}

// Narrow clobbers on eligible leaf call minsts inside one block.
// local
func xaBeA64IpraApplyInsts(insts any, j any, n any, minsts any, ipraM any, valtbl any) any {
	if (j >= n) {
		return minsts
	} else {
		mi := alVecRef(minsts, j)
		mask := xaBeA64IpraSiteMask(xaAirVInstAt(insts, j), mi, ipraM, valtbl)
		return xaBeA64IpraApplyInsts(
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
							alCons("flags", xaBeA64IpraMaskNames(0, mask, nil)),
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

// Narrow clobbers across all MIR blocks for AArch64 IPRA.
// local
func xaBeA64IpraApplyBlks(blocks any, i any, n any, mblks any, ipraM any, valtbl any) any {
	if (i >= n) {
		return mblks
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blocks, i))
		mb := alVecRef(mblks, i)
		ms := xaAirRaMblkMinsts(mb)
		ms1 := xaBeA64IpraApplyInsts(insts, 0, xaAirVNinsts(insts), ms, ipraM, valtbl)
		return xaBeA64IpraApplyBlks(
			blocks,
			alWrap((i + 1)),
			n,
			func() any { if alEq(ms1, ms) { return mblks }; return vecSet(mblks, i, vecSet(mb, 4, ms1)) }(),
			ipraM,
			valtbl,
		)
	}
}

// Apply AArch64 IPRA narrowed call clobbers to a `xa-be-a64-build-mir-with-scan` result (skipped with catch handlers).
// local
func xaBeA64IpraApply(mir any, airFn any, ipraM any) any {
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
			xaBeA64IpraApplyBlks(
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

// Patch `call-use-m` entries for recorded IPRA callees into `(cons arg-use-mask clobber-def-mask)` pairs.
// local
func xaBeA64IpraPatchCuseLoop(ks any, cuse any, ipraLblM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		u := alGet(cuse, k)
		return xaBeA64IpraPatchCuseLoop(
			alTail(ks),
			cuse,
			ipraLblM,
			func() any { if ((!pairp(u)) && alHas(ipraLblM, k)) { return alPut(acc, k, alCons(u, ((alGet(ipraLblM, k) | 1) | 196608))) }; return acc }(),
		)
	}
}

// Return `call-use-m` enriched with exact IPRA clobber masks for downstream peephole/liveness passes.
// local
func xaBeA64IpraPatchCuse(cuse any, ipraLblM any) any {
	if ((cuse == nil) || (ipraLblM == nil) || (alLen(ipraLblM) == 0)) {
		return cuse
	} else {
		return xaBeA64IpraPatchCuseLoop(mapKeys(cuse), cuse, ipraLblM, cuse)
	}
}

// True when GPR `r` is dead at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map) from AArch64 liveness.
// local
func xaBeA64PpDeadAtLblP(r any, lbl any, lblM any, linM any) any {
	return alAnd(
		alHas(lblM, lbl),
		func() any {
			return func() any {
				bid := alGet(lblM, lbl)
				lm := func() any {
					if (!mapp(linM)) {
						if ((bid >= 0) && (bid < alLen(linM))) {
							return alVecRef(linM, bid)
						} else {
							return 536870911
						}
					} else if alHas(linM, bid) {
						return alGet(linM, bid)
					} else {
						return 536870911
					}
				}()
				return ((lm >= 0) && ((lm & alWrap(alShl(1, r))) == 0))
			}()
		},
	)
}

// True when GPR `r` (`0..25`) is provably dead immediately before `xs` using bounded forward scan + `lbl-m`/`lin-m`.
// At `ret`, only `x0` is live when `single-ret-p` or when `(str-x 31 28 224)` clears MV-return state (non-`raw-mv-p`).
func xaBeA64PpDeadAfterP(r any, xs any, lblM any, linM any, callUseM any, singleRetP any, origSr any, rawMvP any, fuel any) any {
	if ((xs == nil) || (fuel <= 0) || (r < 0) || (r > 25)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rb := alWrap(alShl(1, r))
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ret"):
			if alTruthy(singleRetP) {
				return (!(r == 0))
			} else {
				return (r > 7)
			}
		case alSym("brk"):
			return true
		case alSym("br"):
			return nil
		case alSym("b"), alSym("b-far"):
			return xaBeA64PpDeadAtLblP(r, alHead(alTail(ins)), lblM, linM)
		case alSym("lbl"):
			return xaBeA64PpDeadAfterP(
				r,
				alTail(xs),
				lblM,
				linM,
				callUseM,
				singleRetP,
				origSr,
				rawMvP,
				alWrap((fuel - 1)),
			)
		case alSym("bcond"), alSym("bcond-far"):
			return alAnd(
				xaBeA64PpDeadAtLblP(r, nth(2, ins), lblM, linM),
				func() any {
					return xaBeA64PpDeadAfterP(
						r,
						alTail(xs),
						lblM,
						linM,
						callUseM,
						singleRetP,
						origSr,
						rawMvP,
						alWrap((fuel - 1)),
					)
				},
			)
		case alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
			return alAnd(
				(!(alHead(alTail(ins)) == r)),
				func() any {
					return alAnd(
						xaBeA64PpDeadAtLblP(r, nth(2, ins), lblM, linM),
						func() any {
							return xaBeA64PpDeadAfterP(
								r,
								alTail(xs),
								lblM,
								linM,
								callUseM,
								singleRetP,
								origSr,
								rawMvP,
								alWrap((fuel - 1)),
							)
						},
					)
				},
			)
		case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
			return alAnd(
				(!(alHead(alTail(ins)) == r)),
				func() any {
					return alAnd(
						xaBeA64PpDeadAtLblP(r, nth(3, ins), lblM, linM),
						func() any {
							return xaBeA64PpDeadAfterP(
								r,
								alTail(xs),
								lblM,
								linM,
								callUseM,
								singleRetP,
								origSr,
								rawMvP,
								alWrap((fuel - 1)),
							)
						},
					)
				},
			)
		default:
			ud := xaBeA64PeepLiveUd(ins, 477630463, 477626369, callUseM)
			u := (ud & 536870911)
			d := alShr(ud, 29)
			sr1 := func() any {
				if ((!alTruthy(rawMvP)) && alEqual(ins, []any{alSym("str-x"), 31, 28, 224})) {
					return true
				} else if (alEq(op, alSym("bl")) ||
					alEq(op, alSym("blr")) ||
					((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) && alEqual(nth(2, ins), 28)) ||
					(alEq(op, alSym("stp-off")) && alEqual(nth(3, ins), 28))) {
					return origSr
				} else {
					return singleRetP
				}
			}()
			if (!((u & rb) == 0)) {
				return nil
			} else if (!((d & rb) == 0)) {
				return true
			} else {
				return xaBeA64PpDeadAfterP(
					r,
					alTail(xs),
					lblM,
					linM,
					callUseM,
					sr1,
					origSr,
					rawMvP,
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Bit width stored by a narrow/integer AArch64 store opcode (`8`, `16`, `32`, `64`), or `0` otherwise.
// local
func xaBeA64PpStoreBits(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stur-b"), alSym("str-b"), alSym("str-rb"):
		return 8
	case alSym("stur-h"), alSym("str-h"), alSym("str-rh"):
		return 16
	case alSym("stur-w"), alSym("str-w"), alSym("str-rw"):
		return 32
	case alSym("stur-x"), alSym("str-x"), alSym("str-rx"):
		return 64
	default:
		return 0
	}
}

// Rewrite the stored value register of an AArch64 store instruction from `old-r` to `new-r` (only if not an address reg).
// local
func xaBeA64PpRetgtStore(st any, oldR any, newR any) any {
	op := alHead(st)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stur-x"), alSym("str-x"), alSym("stur-w"), alSym("str-w"), alSym("stur-h"), alSym("str-h"), alSym("stur-b"), alSym("str-b"):
		if ((nth(1, st) == oldR) && (!(nth(2, st) == oldR))) {
			return []any{op, newR, nth(2, st), nth(3, st)}
		} else {
			return nil
		}
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
		if ((nth(1, st) == oldR) && (!(nth(2, st) == oldR)) && (!(nth(3, st) == oldR))) {
			return []any{op, newR, nth(2, st), nth(3, st), nth(4, st)}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Decode 64-bit signed constant from 1-insn `(movz/movn r imm 0)` with `0 <= r <= 28`, or nil.
// local
func xaBeA64PpMovw0Val(ins any) any {
	op := alHead(ins)
	if ((alEq(op, alSym("movz")) || alEq(op, alSym("movn"))) &&
		(nth(1, ins) >= 0) &&
		(nth(1, ins) < 29) &&
		(nth(3, ins) == 0)) {
		if alEq(op, alSym("movz")) {
			return nth(2, ins)
		} else {
			return alWrap((-1 - nth(2, ins)))
		}
	} else {
		return nil
	}
}

// True when `cmp-r`/`cmp-i` instruction `ins` reads GPR `r`.
// local
func xaBeA64PpCmpUsesP(ins any, r any) any {
	return ((nth(1, ins) == r) || (alEq(alHead(ins), alSym("cmp-r")) && (nth(2, ins) == r)))
}

// Try to fold `(movz/movn rA kA 0); (movz/movn rB kB 0); (cmp-r/cmp-i ...); (csel d rA rB cc)` into 3 insns
// (`movz/movn keep; cmp; csinc/csneg/csinv`) when the dropped constant reg is unused by `cmp` and dead after `csel`.
// local
func xaBeA64PpFoldMov2Csel(i0 any, i1 any, i2 any, i3 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	v0 := xaBeA64PpMovw0Val(i0)
	v1 := xaBeA64PpMovw0Val(i1)
	op2 := alHead(i2)
	if ((v0 == nil) ||
		(v1 == nil) ||
		(nth(1, i0) == nth(1, i1)) ||
		(!(alEq(op2, alSym("cmp-r")) || alEq(op2, alSym("cmp-i")))) ||
		(!(alEq(alHead(i3), alSym("csel")))) ||
		(nth(1, i3) < 0) ||
		(nth(1, i3) >= 29)) {
		return nil
	} else {
		r0 := nth(1, i0)
		r1 := nth(1, i1)
		d := nth(1, i3)
		a := nth(2, i3)
		b := nth(3, i3)
		cc := nth(4, i3)
		inv := func() any { if (xaBeA64CcCode(cc) < 14) { return xaBeA64InvertCc(cc) }; return nil }()
		if (inv == nil) {
			return nil
		} else if ((a == r0) && (b == r1)) {
			r1Ok := alAnd(
				(!(alTruthy(xaBeA64PpCmpUsesP(i2, r1)))),
				func() any {
					return alOr(
						(d == r1),
						func() any {
							return xaBeA64PpDeadAfterP(r1, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)
						},
					)
				},
			)
			r0Ok := alAnd(
				(!(alTruthy(xaBeA64PpCmpUsesP(i2, r0)))),
				func() any {
					return alOr(
						(d == r0),
						func() any {
							return xaBeA64PpDeadAfterP(r0, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)
						},
					)
				},
			)
			if (alTruthy(r1Ok) && (v1 == alWrap((0 - v0)))) {
				return []any{i0, i2, []any{alSym("csneg"), d, r0, r0, cc}}
			} else if (alTruthy(r1Ok) && (v1 == alWrap((-1 - v0)))) {
				return []any{i0, i2, []any{alSym("csinv"), d, r0, r0, cc}}
			} else if (alTruthy(r1Ok) && (v1 == alWrap((v0 + 1)))) {
				return []any{i0, i2, []any{alSym("csinc"), d, r0, r0, cc}}
			} else if (alTruthy(r0Ok) && (v0 == alWrap((0 - v1)))) {
				return []any{i1, i2, []any{alSym("csneg"), d, r1, r1, inv}}
			} else if (alTruthy(r0Ok) && (v0 == alWrap((-1 - v1)))) {
				return []any{i1, i2, []any{alSym("csinv"), d, r1, r1, inv}}
			} else if (alTruthy(r0Ok) && (v0 == alWrap((v1 + 1)))) {
				return []any{i1, i2, []any{alSym("csinc"), d, r1, r1, inv}}
			} else {
				return nil
			}
		} else if ((a == r1) && (b == r0)) {
			r0Ok := alAnd(
				(!(alTruthy(xaBeA64PpCmpUsesP(i2, r0)))),
				func() any {
					return alOr(
						(d == r0),
						func() any {
							return xaBeA64PpDeadAfterP(r0, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)
						},
					)
				},
			)
			r1Ok := alAnd(
				(!(alTruthy(xaBeA64PpCmpUsesP(i2, r1)))),
				func() any {
					return alOr(
						(d == r1),
						func() any {
							return xaBeA64PpDeadAfterP(r1, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)
						},
					)
				},
			)
			if (alTruthy(r0Ok) && (v0 == alWrap((0 - v1)))) {
				return []any{i1, i2, []any{alSym("csneg"), d, r1, r1, cc}}
			} else if (alTruthy(r0Ok) && (v0 == alWrap((-1 - v1)))) {
				return []any{i1, i2, []any{alSym("csinv"), d, r1, r1, cc}}
			} else if (alTruthy(r0Ok) && (v0 == alWrap((v1 + 1)))) {
				return []any{i1, i2, []any{alSym("csinc"), d, r1, r1, cc}}
			} else if (alTruthy(r1Ok) && (v1 == alWrap((0 - v0)))) {
				return []any{i0, i2, []any{alSym("csneg"), d, r0, r0, inv}}
			} else if (alTruthy(r1Ok) && (v1 == alWrap((-1 - v0)))) {
				return []any{i0, i2, []any{alSym("csinv"), d, r0, r0, inv}}
			} else if (alTruthy(r1Ok) && (v1 == alWrap((v0 + 1)))) {
				return []any{i0, i2, []any{alSym("csinc"), d, r0, r0, inv}}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Post-liveness AArch64 micro-peepholes (`mvn+and -> bic`, dead `sbfm`/`ubfm`/`movz 0` before narrow store, `cmp+bcond+sub -> subs+bcond`,
// `add1/neg/mvn + csel`, `cset+cmp0+csel*`, `cset+cbz/cbnz -> bcond/cbz/tbz`, `and+cmp0 -> tst/tbz`, and dead `add-i 16`).
// local
func xaBeA64PostPeepLoop(xs any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if (alEq(op, alSym("mvn-r")) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("and-r")) &&
			alTruthy(func() any {
				r := nth(1, ins)
				d := nth(1, alHead(r1))
				a := nth(2, alHead(r1))
				b := nth(3, alHead(r1))
				return alAnd(
					((a == r) || (b == r)),
					func() any {
						return alAnd(
							(!((a == r) && (b == r))),
							func() any {
								return alOr(
									(d == r),
									func() any {
										return xaBeA64PpDeadAfterP(r, alTail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)
									},
								)
							},
						)
					},
				)
			}())) {
			r := nth(1, ins)
			s := nth(2, ins)
			a2 := alHead(r1)
			other := func() any { if (nth(3, a2) == r) { return nth(2, a2) }; return nth(3, a2) }()
			return xaBeA64PostPeepLoop(
				alTail(r1),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				alCons([]any{alSym("bic-r"), nth(1, a2), other, s}, acc),
			)
		} else if ((alEq(op, alSym("sbfm")) || alEq(op, alSym("ubfm"))) &&
			(nth(3, ins) == 0) &&
			(nth(2, ins) < 31) &&
			((nth(4, ins) == 7) || (nth(4, ins) == 15) || (nth(4, ins) == 31)) &&
			pairp(r1) &&
			alTruthy(func() any {
				sb := xaBeA64PpStoreBits(alHead(alHead(r1)))
				return alAnd(
					(sb > 0),
					func() any {
						return alAnd(
							(sb <= alWrap((nth(4, ins) + 1))),
							func() any {
								return alAnd(
									(!(xaBeA64PpRetgtStore(alHead(r1), nth(1, ins), nth(2, ins)) == nil)),
									func() any {
										return xaBeA64PpDeadAfterP(
											nth(1, ins),
											alTail(r1),
											lblM,
											linM,
											callUseM,
											singleRetP,
											singleRetP,
											rawMvP,
											32,
										)
									},
								)
							},
						)
					},
				)
			}())) {
			nst := xaBeA64PpRetgtStore(alHead(r1), nth(1, ins), nth(2, ins))
			return xaBeA64PostPeepLoop(
				alTail(r1),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				alCons(nst, acc),
			)
		} else if (alEq(op, alSym("movz")) &&
			alEqual(nth(2, ins), 0) &&
			alEqual(nth(3, ins), 0) &&
			pairp(r1) &&
			(!(xaBeA64PpRetgtStore(alHead(r1), nth(1, ins), 31) == nil)) &&
			alTruthy(xaBeA64PpDeadAfterP(
				nth(1, ins),
				alTail(r1),
				lblM,
				linM,
				callUseM,
				singleRetP,
				singleRetP,
				rawMvP,
				32,
			))) {
			nst := xaBeA64PpRetgtStore(alHead(r1), nth(1, ins), 31)
			return xaBeA64PostPeepLoop(
				alTail(r1),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				alCons(nst, acc),
			)
		} else if (alEq(op, alSym("cmp-i")) &&
			(nth(1, ins) < 31) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("bcond")) &&
			pairp(alTail(r1)) &&
			alTruthy(func() any {
				sins := alHead(alTail(r1))
				r := nth(1, ins)
				k := nth(2, ins)
				return alAnd(
					alEq(alHead(sins), alSym("sub-i")),
					func() any {
						return alAnd(
							(nth(1, sins) == r),
							func() any {
								return alAnd(
									(nth(2, sins) == r),
									func() any {
										return alAnd(
											alEqual(nth(3, sins), k),
											func() any {
												return xaBeA64PpDeadAtLblP(r, nth(2, alHead(r1)), lblM, linM)
											},
										)
									},
								)
							},
						)
					},
				)
			}())) {
			r := nth(1, ins)
			k := nth(2, ins)
			br := alHead(r1)
			return xaBeA64PostPeepLoop(
				alTail(alTail(r1)),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				alCons(br, alCons([]any{alSym("subs-i"), r, r, k}, acc)),
			)
		} else if ((alEq(op, alSym("add-i")) || alEq(op, alSym("neg-r")) || alEq(op, alSym("mvn-r"))) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("csel")) &&
			(!(xaBeA64PeepFoldCselOp(ins, alHead(r1)) == nil)) &&
			(alEqual(nth(1, alHead(r1)), nth(1, ins)) ||
				alTruthy(xaBeA64PpDeadAfterP(
					nth(1, ins),
					alTail(r1),
					lblM,
					linM,
					callUseM,
					singleRetP,
					singleRetP,
					rawMvP,
					32,
				)))) {
			return xaBeA64PostPeepLoop(
				alTail(r1),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				alCons(xaBeA64PeepFoldCselOp(ins, alHead(r1)), acc),
			)
		} else if ((alEq(op, alSym("movz")) || alEq(op, alSym("movn"))) &&
			pairp(r1) &&
			pairp(alTail(r1)) &&
			pairp(alTail(alTail(r1))) &&
			(!(xaBeA64PpFoldMov2Csel(
				ins,
				alHead(r1),
				alHead(alTail(r1)),
				alHead(alTail(alTail(r1))),
				alTail(alTail(alTail(r1))),
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
			) == nil))) {
			rep := xaBeA64PpFoldMov2Csel(
				ins,
				alHead(r1),
				alHead(alTail(r1)),
				alHead(alTail(alTail(r1))),
				alTail(alTail(alTail(r1))),
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
			)
			return xaBeA64PostPeepLoop(
				alTail(alTail(alTail(r1))),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				xaRevPrepend(rep, acc),
			)
		} else if (alEq(op, alSym("add-i")) &&
			alEqual(nth(3, ins), 16) &&
			(nth(1, ins) < 26) &&
			alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), r1, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 48))) {
			return xaBeA64PostPeepLoop(r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP, acc)
		} else if (alEq(op, alSym("cset")) &&
			(nth(1, ins) < 31) &&
			(xaBeA64CcCode(nth(2, ins)) < 14) &&
			pairp(r1) &&
			(alEq(alHead(alHead(r1)), alSym("cbz")) || alEq(alHead(alHead(r1)), alSym("cbnz"))) &&
			alEqual(nth(1, alHead(r1)), nth(1, ins)) &&
			alTruthy(xaBeA64PpDeadAtLblP(nth(1, ins), nth(2, alHead(r1)), lblM, linM)) &&
			alTruthy(xaBeA64PpDeadAfterP(
				nth(1, ins),
				alTail(r1),
				lblM,
				linM,
				callUseM,
				singleRetP,
				singleRetP,
				rawMvP,
				32,
			))) {
			br := alHead(r1)
			tgt := nth(2, br)
			effCc := func() any { if alEq(alHead(br), alSym("cbnz")) { return nth(2, ins) }; return xaBeA64InvertCc(nth(2, ins)) }()
			c0Br := func() any { if (pairp(acc) && (!(flagM == nil)) && alTruthy(xaBeA64PeepFlagsDeadBothP(alTail(r1), tgt, flagM))) { return xaBeA64PpCmp0Br(alHead(acc), effCc, tgt) }; return nil }()
			if (!(c0Br == nil)) {
				return xaBeA64PostPeepLoop(
					alTail(r1),
					lblM,
					linM,
					flagM,
					callUseM,
					singleRetP,
					rawMvP,
					alCons(c0Br, alTail(acc)),
				)
			} else {
				return xaBeA64PostPeepLoop(
					alTail(r1),
					lblM,
					linM,
					flagM,
					callUseM,
					singleRetP,
					rawMvP,
					alCons([]any{alSym("bcond"), effCc, tgt}, acc),
				)
			}
		} else if (alEq(op, alSym("cset")) &&
			(!(xaBeA64PpFoldCsetCsel(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP) == nil))) {
			ch := xaBeA64PpFoldCsetCsel(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			outXs := alHead(ch)
			tail := alTail(ch)
			cs1 := alHead(outXs)
			cs2 := func() any {
				if ((alTail(outXs) == nil) &&
					pairp(acc) &&
					alEq(alHead(cs1), alSym("csel")) &&
					alTruthy(func() any {
						p := alHead(acc)
						return alAnd(
							(alEq(alHead(p), alSym("add-i")) ||
								alEq(alHead(p), alSym("neg-r")) ||
								alEq(alHead(p), alSym("mvn-r"))),
							func() any {
								return alAnd(
									(!(alEqual(nth(2, p), nth(1, ins)))),
									func() any {
										return alAnd(
											(!(xaBeA64PeepFoldCselOp(p, cs1) == nil)),
											func() any {
												return alOr(
													alEqual(nth(1, cs1), nth(1, p)),
													func() any {
														return xaBeA64PpDeadAfterP(nth(1, p), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)
													},
												)
											},
										)
									},
								)
							},
						)
					}())) {
					return xaBeA64PeepFoldCselOp(alHead(acc), cs1)
				} else {
					return nil
				}
			}()
			if (!(cs2 == nil)) {
				return xaBeA64PostPeepLoop(
					tail,
					lblM,
					linM,
					flagM,
					callUseM,
					singleRetP,
					rawMvP,
					alCons(cs2, alTail(acc)),
				)
			} else {
				return xaBeA64PostPeepLoop(
					tail,
					lblM,
					linM,
					flagM,
					callUseM,
					singleRetP,
					rawMvP,
					xaRevPrepend(outXs, acc),
				)
			}
		} else if ((alEq(op, alSym("and-bm")) || alEq(op, alSym("and-bm0")) || alEq(op, alSym("and-r"))) &&
			(!(xaBeA64PpFoldAndCmp0(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP) == nil))) {
			rw := xaBeA64PpFoldAndCmp0(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			return xaBeA64PostPeepLoop(
				alTail(rw),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				alCons(alHead(rw), acc),
			)
		} else if (alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("orr-bm"), alSym("orr-bm0"), alSym("movz"), alSym("movn"), alSym("add-i"), alSym("sub-i"), alSym("sbfm"), alSym("ubfm"):
					return true
				default:
					return nil
				}
			}()) &&
			(nth(1, ins) < 29) &&
			alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), r1, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 160))) {
			return xaBeA64PostPeepLoop(r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP, acc)
		} else if alTruthy(func() any {
			cg := xaBeA64PpTryCsetGap(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			return (!(cg == nil))
		}()) {
			cg := xaBeA64PpTryCsetGap(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			return xaBeA64PostPeepLoop(
				alTail(cg),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				xaRevPrepend(alHead(cg), acc),
			)
		} else if alTruthy(func() any {
			ex := xaBeA64PpExtRule(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			return (!(ex == nil))
		}()) {
			ex := xaBeA64PpExtRule(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			return xaBeA64PostPeepLoop(
				alCons(alHead(ex), alTail(ex)),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				acc,
			)
		} else if alTruthy(func() any {
			em := xaBeA64PpExtMulti(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			return (!(em == nil))
		}()) {
			em := xaBeA64PpExtMulti(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			return xaBeA64PostPeepLoop(
				alTail(em),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				xaRevPrepend(alHead(em), acc),
			)
		} else {
			return xaBeA64PostPeepLoop(r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP, alCons(ins, acc))
		}
	}
}

// True when `tgt` is a non-GC-walking immediate fatal exit trap (never scans `[x29, #-8]` or unwinds catch frames).
// local
func xaBeA64CompactExitTrapP(tgt any) any {
	return (stringp(tgt) &&
		(alEqual(tgt, "rt_prim_oob") ||
			alEqual(tgt, "rt_prim_oob_val") ||
			alEqual(tgt, "rt_div_zero") ||
			alEqual(tgt, "rt_fx_ovf") ||
			alEqual(tgt, "rt_err_i64raw_ovf") ||
			alEqual(tgt, "rt_err_type") ||
			alEqual(tgt, "rt_err_pair") ||
			alEqual(tgt, "rt_err_not_num") ||
			alEqual(tgt, "rt_err_i64_val") ||
			alEqual(tgt, "rt_err_arity") ||
			alEqual(tgt, "rt_sb_stack_err") ||
			alEqual(tgt, "rt_sb_cap_err") ||
			alEqual(tgt, "rt_sandbox_fuel_err") ||
			alEqual(tgt, "rt_gc_oom")))
}

// Validate a spill-free `no-tc` + `noguard` AArch64 IR list for empty 16B GC-header compaction:
// requires exactly one paired `(sub-i 31 31 16); (stur-x 31 29 -8)` prologue, zero other `sp`/`x29` uses,
// no `blr`/`svc`, and every `bl` targeting a proven call-free GC-free leaf in `ipra-lbl-m` or a non-walking exit trap.
// local
func xaBeA64CompactScan(xs any, ipraLblM any, proCnt any) any {
	if (xs == nil) {
		return (proCnt == 1)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if (alEqual(ins, []any{alSym("sub-i"), 31, 31, 16}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("stur-x"), 31, 29, -8})) {
			if (proCnt == 0) {
				return xaBeA64CompactScan(alTail(r1), ipraLblM, 1)
			} else {
				return nil
			}
		} else if (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
			if (proCnt == 1) {
				return xaBeA64CompactScan(alTail(r1), ipraLblM, proCnt)
			} else {
				return nil
			}
		} else if (alEqual(ins, []any{alSym("mov-rr"), 29, 31}) ||
			alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) ||
			alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2})) {
			return xaBeA64CompactScan(r1, ipraLblM, proCnt)
		} else if (alEq(op, alSym("blr")) || alEq(op, alSym("svc"))) {
			return nil
		} else if alEq(op, alSym("bl")) {
			tgt := alHead(alTail(ins))
			if (alTruthy(xaBeA64CompactExitTrapP(tgt)) || ((!(ipraLblM == nil)) && alHas(ipraLblM, tgt))) {
				return xaBeA64CompactScan(r1, ipraLblM, proCnt)
			} else {
				return nil
			}
		} else if alTruthy(xaBeA64ChkNegFpP(ins)) {
			return nil
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("sub-i"), alSym("add-i"), alSym("sub-i12"), alSym("add-i12"):
				return (alEqual(nth(1, ins), 31) ||
					alEqual(nth(2, ins), 31) ||
					alEqual(nth(1, ins), 29) ||
					alEqual(nth(2, ins), 29))
			case alSym("ldr-x"), alSym("ldur-x"), alSym("str-x"), alSym("stur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("str-w"), alSym("stur-w"), alSym("ldr-h"), alSym("ldur-h"), alSym("str-h"), alSym("stur-h"), alSym("ldr-b"), alSym("ldur-b"), alSym("str-b"), alSym("stur-b"), alSym("ldr-d"), alSym("ldur-d"), alSym("str-d"), alSym("stur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("str-s"), alSym("stur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("str-q"), alSym("stur-q"):
				return (alEqual(nth(2, ins), 31) || alEqual(nth(2, ins), 29))
			case alSym("stp-off"), alSym("ldp-off"), alSym("stp-pre"), alSym("ldp-post"), alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"):
				return (alEqual(nth(3, ins), 31) || alEqual(nth(3, ins), 29))
			case alSym("mov-rr"):
				return (alEqual(nth(1, ins), 31) ||
					alEqual(nth(2, ins), 31) ||
					alEqual(nth(1, ins), 29) ||
					alEqual(nth(2, ins), 29))
			default:
				return nil
			}
		}()) {
			return nil
		} else {
			return xaBeA64CompactScan(r1, ipraLblM, proCnt)
		}
	}
}

// Strip the validated paired prologue `(sub-i 31 31 16); (stur-x 31 29 -8)` and matching epilogue `(mov-rr 31 29)`
// before `(ldp-post 29 30 31 2)` only after the prologue has matched.
// local
func xaBeA64CompactStripLoop(xs any, proSeen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if ((!alTruthy(proSeen)) &&
			alEqual(ins, []any{alSym("sub-i"), 31, 31, 16}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("stur-x"), 31, 29, -8})) {
			return xaBeA64CompactStripLoop(alTail(r1), true, acc)
		} else if (alTruthy(proSeen) &&
			alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
			return xaBeA64CompactStripLoop(r1, proSeen, acc)
		} else {
			return xaBeA64CompactStripLoop(r1, proSeen, alCons(ins, acc))
		}
	}
}

// Compact empty 16-byte frames in spill-free GC-free `no-tc` + `noguard` leaves: elide the entire `x29`/`x30`
// frame for pure zero-call leaves, or strip the empty 16B slot down to bare `stp/mov x29,sp ... ldp/ret`.
// local
func xaBeA64CompactRawFrame(ir any, noTcP any, noguardP any, countedP any, hasFp any, ipraLblM any) any {
	ir0 := xaBeA64ElidePureLeafFrame(ir, noTcP, noguardP, countedP, hasFp)
	if (!(alEq(ir0, ir))) {
		return ir0
	} else if (alTruthy(noTcP) &&
		alTruthy(noguardP) &&
		(!alTruthy(countedP)) &&
		(!alTruthy(hasFp)) &&
		alTruthy(xaBeA64CompactScan(ir, ipraLblM, 0))) {
		return xaBeA64CompactStripLoop(ir, nil, nil)
	} else {
		return ir
	}
}

// True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
// local
func xaBeA64NoMvFwdBlksP(blks any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (alEqual(top, "tailcall") ||
			alEqual(top, "tailcall.u") ||
			alEqual(top, "tailcall.rt") ||
			alEqual(top, "tailcall.clo") ||
			alEqual(top, "h.catch-ret")) {
			return nil
		} else {
			return xaBeA64NoMvFwdBlksP(blks, alWrap((i + 1)), n)
		}
	}
}

// Narrow `ret` exit-live from `x0..x7` (`536346879`) to `x0` only (`536346625`) for single-return `no-tc` functions.
// local
func xaBeA64PpFixRetLive(rblks any, acc any) any {
	if (rblks == nil) {
		return reverse(acc)
	} else {
		b := alHead(rblks)
		return xaBeA64PpFixRetLive(
			alTail(rblks),
			alCons(func() any { if (nth(5, b) == 536346879) { return []any{nth(0, b), nth(1, b), nth(2, b), nth(3, b), nth(4, b), 536346625, nth(6, b)} }; return b }(), acc),
		)
	}
}

// Run AArch64 post-peepholes (`val-cse`, `bic-r`, narrow-store `sbfm`/`ubfm`/`movz 0` elision, `subs-i`, `cset+cmp0+csel`,
// `and+cmp0`, CFG bitmask/shift/madd/tbz/retarget extensions, fp reload forwarding, adjacent re-pairing, rotation, and loop base hoist).
// local
func xaBeA64PostPeepEx(ir any, callUseM any, singleRetP any, rawMvP any, safeMin any, fpOnly any) any {
	sp0 := xaBeA64PeepSplitBlksEx(
		ir,
		0,
		nil,
		nil,
		nil,
		0,
		0,
		477630463,
		477626369,
		callUseM,
		rawMvP,
		nil,
		map[any]any{},
		nil,
	)
	ladrP := nth(2, sp0)
	if alTruthy(ladrP) {
		return ir
	} else {
		ir0a := xaBeA64PpValCse(ir)
		ir0 := xaBeA64PpCleanRevMov(xaBeA64PpFwdFpReloads(ir0a, safeMin))
		sp := func() any {
			if alEq(ir0, ir) {
				return sp0
			} else {
				return xaBeA64PeepSplitBlksEx(
					ir0,
					0,
					nil,
					nil,
					nil,
					0,
					0,
					477630463,
					477626369,
					callUseM,
					rawMvP,
					nil,
					map[any]any{},
					nil,
				)
			}
		}()
		revBlks0 := nth(0, sp)
		revBlks := func() any { if alTruthy(singleRetP) { return xaBeA64PpFixRetLive(revBlks0, nil) }; return revBlks0 }()
		lblM := nth(1, sp)
		linM := xaBeA64PeepLiveSolve(revBlks, lblM, map[any]any{}, 477626369, callUseM, 8)
		flagM := nth(
			1,
			xaBeA64PeepLabelInfoEx(
				ir0,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
			),
		)
		ir1 := xaBeA64PostPeepLoop(ir0, lblM, linM, flagM, callUseM, singleRetP, rawMvP, nil)
		ir2 := xaBeA64PpCleanRevMov(xaBeA64PpFwdFpReloads(ir1, safeMin))
		ir3 := xaBeA64PpFoldDeadFpSt(xaBeA64PpRePair(ir2, fpOnly, safeMin), safeMin)
		ir4 := xaBeA64RotRun(ir3)
		sp2 := xaBeA64PeepSplitBlksEx(
			ir4,
			0,
			nil,
			nil,
			nil,
			0,
			0,
			477630463,
			477626369,
			callUseM,
			rawMvP,
			nil,
			map[any]any{},
			nil,
		)
		rb2 := func() any { if alTruthy(singleRetP) { return xaBeA64PpFixRetLive(nth(0, sp2), nil) }; return nth(0, sp2) }()
		lm2 := nth(1, sp2)
		li2 := xaBeA64PeepLiveSolve(rb2, lm2, map[any]any{}, 477626369, callUseM, 8)
		ir5 := xaBeA64PpHoistBaseOff(ir4, lm2, li2, callUseM, singleRetP, rawMvP)
		sp3 := func() any {
			if alEq(ir5, ir4) {
				return sp2
			} else {
				return xaBeA64PeepSplitBlksEx(
					ir5,
					0,
					nil,
					nil,
					nil,
					0,
					0,
					477630463,
					477626369,
					callUseM,
					rawMvP,
					nil,
					map[any]any{},
					nil,
				)
			}
		}()
		lm3 := func() any { if alEq(ir5, ir4) { return lm2 }; return nth(1, sp3) }()
		li3 := func() any {
			if alEq(ir5, ir4) {
				return li2
			} else {
				return xaBeA64PeepLiveSolve(
					func() any { if alTruthy(singleRetP) { return xaBeA64PpFixRetLive(nth(0, sp3), nil) }; return nth(0, sp3) }(),
					lm3,
					map[any]any{},
					477626369,
					callUseM,
					8,
				)
			}
		}()
		ir6 := xaBeA64PpHoistArgBase(ir5, lm3, li3, callUseM, singleRetP, rawMvP)
		sp4 := func() any {
			if alEq(ir6, ir5) {
				return sp3
			} else {
				return xaBeA64PeepSplitBlksEx(
					ir6,
					0,
					nil,
					nil,
					nil,
					0,
					0,
					477630463,
					477626369,
					callUseM,
					rawMvP,
					nil,
					map[any]any{},
					nil,
				)
			}
		}()
		lm4 := func() any { if alEq(ir6, ir5) { return lm3 }; return nth(1, sp4) }()
		li4 := func() any {
			if alEq(ir6, ir5) {
				return li3
			} else {
				return xaBeA64PeepLiveSolve(
					func() any { if alTruthy(singleRetP) { return xaBeA64PpFixRetLive(nth(0, sp4), nil) }; return nth(0, sp4) }(),
					lm4,
					map[any]any{},
					477626369,
					callUseM,
					8,
				)
			}
		}()
		return xaBeA64PpHoistSegBase(ir6, lm4, li4, callUseM, singleRetP, rawMvP)
	}
}

// Selftest-compatible 4-arg wrapper for `xa-be-a64-post-peep-ex`.
// local
func xaBeA64PostPeep(ir any, callUseM any, singleRetP any, rawMvP any) any {
	return xaBeA64PostPeepEx(ir, callUseM, singleRetP, rawMvP, 0, nil)
}

// Recover the ordered vector inputs of one scalarized fused-subtract lane. None of the erased SSA names may escape.
// local
func xaBeA64FmlsLane(is any, i any, k any, ety any, dst any, off any, baseD any, uses any) any {
	ia := alVecRef(is, i)
	ib := alVecRef(is, alWrap((i + 1)))
	ic := alVecRef(is, alWrap((i + 2)))
	f := alVecRef(is, alWrap((i + 3)))
	st := alVecRef(is, alWrap((i + 4)))
	a := xaBeA64FmlsExtract(ia, k, ety, uses)
	b := xaBeA64FmlsExtract(ib, k, ety, uses)
	c := xaBeA64FmlsExtract(ic, k, ety, uses)
	sd := xaBeA64FmlsSingleDst(f, ety, uses)
	delta := alWrap((baseD + alWrap((k * func() any { if alEqual(ety, "f64") { return 8 }; return 4 }()))))
	if (alTruthy(a) &&
		alTruthy(b) &&
		alTruthy(c) &&
		alTruthy(sd) &&
		alEqual(xaAirInstOp(f), "l.fmsub") &&
		alEqual(xaAirInstArgs(f), []any{alTail(a), alTail(b), alTail(c)}) &&
		alEqual(xaAirInstOp(st), "l.storex") &&
		(xaAirInstAttrs(st) == nil) &&
		alEqual(xaAirInstArgs(st), []any{
			[]any{alSym("imm-type"), ety},
			dst,
			off,
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), delta},
			sd,
		})) {
		return []any{alHead(a), alHead(b), alHead(c)}
	} else {
		return nil
	}
}

// Match one scalar destination consumed exactly once, so deleting or retyping it cannot affect another use.
// local
func xaBeA64FmlsSingleDst(ins any, ety any, uses any) any {
	ds := xaAirInstDsts(ins)
	nm := xaAirVDstName(alHead(ds))
	if (pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(xaAirVDstType(alHead(ds)), ety) &&
		alEqual(alGet(uses, nm), 1)) {
		return []any{alSym("var"), nm}
	} else {
		return nil
	}
}

// Match a lane extraction precisely; using bitcasts or a different lane number is not equivalent.
// local
func xaBeA64FmlsExtract(ins any, k any, ety any, uses any) any {
	if alEqual(xaAirInstOp(ins), "v.extract") {
		as := xaAirInstArgs(ins)
		v := nth(1, as)
		d := xaBeA64FmlsSingleDst(ins, ety, uses)
		if (alTruthy(d) &&
			alEq(xaAirVOpTag(v), alSym("var")) &&
			alEqual(as, []any{[]any{alSym("imm-type"), ety}, v, []any{alSym("imm-i"), k}})) {
			return alCons(v, d)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Require the same ordered inputs, base and offset for all contiguous lane stores.
// local
func xaBeA64FmlsLanesP(is any, i any, k any, n any, ety any, dst any, off any, baseD any, uses any, args any) any {
	return alOr(
		(k == n),
		func() any {
			return alAnd(
				alEqual(xaBeA64FmlsLane(is, i, k, ety, dst, off, baseD, uses), args),
				func() any {
					return xaBeA64FmlsLanesP(is, alWrap((i + 5)), alWrap((k + 1)), n, ety, dst, off, baseD, uses, args)
				},
			)
		},
	)
}

// Keep the portable AIR scalarized. AArch64 can combine exactly 16 bytes into FMLS + STR Q on an Alien vector,
// preserving non-zero folded `l.storex` base displacements (e.g. +11 header offset) via an `l.add` offset op.
// local
func xaBeA64FmlsGroup(is any, i any, vt any, uses any, tid any) any {
	f := alVecRef(is, alWrap((i + 3)))
	st := alVecRef(is, alWrap((i + 4)))
	sa := xaAirInstArgs(st)
	ety := xaAirVDstType(alHead(xaAirInstDsts(f)))
	n := func() any {
		if alEqual(ety, "f64") {
			return 2
		} else if alEqual(ety, "f32") {
			return 4
		} else {
			return 0
		}
	}()
	ty := []any{alSym("vec"), ety, n}
	hasSt := (alEqual(xaAirInstOp(st), "l.storex") &&
		(xaListLen(sa) == 6) &&
		alEq(xaAirVOpTag(nth(4, sa)), alSym("imm-i")))
	dst := func() any { if alTruthy(hasSt) { return nth(1, sa) }; return nil }()
	off := func() any { if alTruthy(hasSt) { return nth(2, sa) }; return nil }()
	baseD := func() any { if alTruthy(hasSt) { return xaAirVOpArg1(nth(4, sa)) }; return -1 }()
	as := func() any {
		if (alTruthy(hasSt) &&
			numberp(baseD) &&
			(!f64p(baseD)) &&
			alTruthy(xaAirLFixnumFits(baseD)) &&
			(baseD >= 0) &&
			(baseD <= 4095) &&
			(n > 0) &&
			(alWrap((i + alWrap((n * 5)))) <= alLen(is)) &&
			alTruthy(xaAirVTypeIsP(xaAirVOpType(dst, vt), "val")) &&
			alTruthy(xaAirVTypeIsP(xaAirVOpType(off, vt), "i64"))) {
			return xaBeA64FmlsLane(is, i, 0, ety, dst, off, baseD, uses)
		} else {
			return nil
		}
	}()
	if (alTruthy(as) &&
		alTruthy(xaAirTypeEqP(xaAirVOpType(nth(0, as), vt), ty)) &&
		alTruthy(xaAirTypeEqP(xaAirVOpType(nth(1, as), vt), ty)) &&
		alTruthy(xaAirTypeEqP(xaAirVOpType(nth(2, as), vt), ty)) &&
		alTruthy(xaBeA64FmlsLanesP(is, alWrap((i + 5)), 1, n, ety, dst, off, baseD, uses, as))) {
		nm := xaAirVDstName(alHead(xaAirInstDsts(f)))
		op := xaAirMkInst([]any{[]any{nm, ty}}, "v.a64.fmls", as, nil, xaAirInstSrc(f), nil)
		if (baseD == 0) {
			ss := xaAirMkInst(
				nil,
				"v.store",
				[]any{[]any{alSym("imm-type"), ty}, dst, off, []any{alSym("var"), nm}},
				nil,
				nil,
				nil,
			)
			return alCons(tid, []any{alWrap((n * 5)), op, ss})
		} else if alEq(xaAirVOpTag(off), alSym("imm-i")) {
			ss := xaAirMkInst(
				nil,
				"v.store",
				[]any{
					[]any{alSym("imm-type"), ty},
					dst,
					[]any{alSym("imm-i"), (xaAirVOpArg1(off) + baseD)},
					[]any{alSym("var"), nm},
				},
				nil,
				nil,
				nil,
			)
			return alCons(tid, []any{alWrap((n * 5)), op, ss})
		} else {
			fr := xaAirOptFreshVar("_a64_fmls_off_", tid, vt)
			onm := alHead(fr)
			oa := xaAirMkInst(
				[]any{[]any{onm, "i64"}},
				"l.add",
				[]any{off, []any{alSym("imm-i"), baseD}},
				nil,
				nil,
				nil,
			)
			ss := xaAirMkInst(
				nil,
				"v.store",
				[]any{[]any{alSym("imm-type"), ty}, dst, []any{alSym("var"), onm}, []any{alSym("var"), nm}},
				nil,
				nil,
				nil,
			)
			return alCons(alTail(fr), []any{alWrap((n * 5)), oa, op, ss})
		}
	} else {
		return nil
	}
}

// Cheap prefilter for the first lane; exact validation happens before the backend changes any instruction.
// local
func xaBeA64FmlsCandidateP(is any, i any) any {
	return ((alWrap((i + 10)) <= alLen(is)) &&
		alEqual(xaAirInstOp(alVecRef(is, i)), "v.extract") &&
		alEqual(xaAirInstOp(alVecRef(is, alWrap((i + 3)))), "l.fmsub"))
}

// Rebuild only changed blocks, and compute function-wide use counts lazily on the first candidate.
// local
func xaBeA64FmlsWalk(bs any, b any, i any, vt any, uses any, tid any, changed any) any {
	if (b == alLen(bs)) {
		if alTruthy(changed) {
			return bs
		} else {
			return nil
		}
	} else {
		blk := alVecRef(bs, b)
		is := xaAirBlkInsts(blk)
		if (i == alLen(is)) {
			return xaBeA64FmlsWalk(bs, alWrap((b + 1)), 0, vt, uses, tid, changed)
		} else if (!(alTruthy(xaBeA64FmlsCandidateP(is, i)))) {
			return xaBeA64FmlsWalk(bs, b, alWrap((i + 1)), vt, uses, tid, changed)
		} else {
			um := func() any { if alTruthy(uses) { return uses }; return xaAirOptCountUsesBlks(bs, 0, alLen(bs), map[any]any{}) }()
			gr := xaBeA64FmlsGroup(is, i, vt, um, tid)
			if (gr == nil) {
				return xaBeA64FmlsWalk(bs, b, alWrap((i + 1)), vt, um, tid, changed)
			} else {
				r := alTail(gr)
				out := xaBeA64FmlsReplace(is, i, r)
				bb := xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					out,
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
				return xaBeA64FmlsWalk(
					vecSet(bs, b, bb),
					b,
					alWrap((i + xaListLen(alTail(r)))),
					vt,
					um,
					alHead(gr),
					true,
				)
			}
		}
	}
}

// Replace the verified run and retain the surrounding instruction order.
// local
func xaBeA64FmlsReplace(is any, i any, r any) any {
	return xaAirListToVec(
		xaRevPrepend(
			xaAirOptVecToRevList(is, 0, i, nil),
			xaAppendFast(
				alTail(r),
				reverse(xaAirOptVecToRevList(is, alWrap((i + alHead(r))), alLen(is), nil)),
			),
		),
	)
}

// Run the combine before allocation so all three packed inputs and any spilled result get correct live ranges.
// local
func xaBeA64FmlsCombine(fn any) any {
	bs := xaAirFnBlocks(fn)
	out := xaBeA64FmlsWalk(bs, 0, 0, xaAirFnValtbl(fn), nil, 0, nil)
	if alTruthy(out) {
		return xaAirOptRebuildFnBi(fn, out, xaAirFnBlkidx(fn))
	} else {
		return fn
	}
}

// MIR build plus allocation `(air-fn mir-res ra-res)` with optional NHR non-safepoint map and AArch64 IPRA leaf clobbers,
// after every dual-width `lv-avx2` arm is legalized into paired 2x128-bit NEON ops (xa-be-a64-neon-w256-fn, falling back
// to xa-air-opt-lv-avx2-strip-fn on unsupported shapes) and the GC-root rule R1 product tag legalization (xa-air-l-r1w-fn).
func xaBeA64RaRematNhrIpra(airFn00 any, fastRaP any, checkP any, target any, fnLblMap any, nhrM any, ipraM any, cspOn any) any {
	airFn0 := xaBeA64NeonF32QuietFn(xaBeA64FmlsCombine(xaAirLR1wFn(xaBeA64NeonW256Fn(airFn00))))
	airFn := func() any { if alTruthy(fastRaP) { return airFn0 }; return xaAirRaRematPresplit(airFn0, target) }()
	mir0 := xaBeA64IpraApply(
		xaBeA64BuildMirWithScanNhrCsp(airFn, target, fnLblMap, nhrM, cspOn),
		airFn,
		ipraM,
	)
	ra0 := func() any { if alTruthy(fastRaP) { return xaAirRaAllocateFastOpts(nth(0, mir0), target, checkP) }; return xaAirRaAllocateOpts(nth(0, mir0), target, checkP) }()
	fn1 := func() any { if alTruthy(fastRaP) { return nil }; return xaAirRaRematFn(airFn, nth(0, mir0), ra0, target) }()
	if (fn1 == nil) {
		return []any{airFn, mir0, ra0}
	} else {
		mir1 := xaBeA64IpraApply(xaBeA64BuildMirWithScanNhrCsp(fn1, target, fnLblMap, nhrM, cspOn), fn1, ipraM)
		ra1 := xaAirRaAllocateOpts(nth(0, mir1), target, checkP)
		if alTruthy(xaAirRaRematBetterP(ra0, ra1)) {
			return []any{fn1, mir1, ra1}
		} else {
			return []any{airFn, mir0, ra0}
		}
	}
}

// `xa-be-a64-ra-remat` lowering direct calls to members of the NHR callee map `nhr-m` as non-safepoint calls.
func xaBeA64RaRematNhr(airFn0 any, fastRaP any, checkP any, target any, fnLblMap any, nhrM any) any {
	return xaBeA64RaRematNhrIpra(airFn0, fastRaP, checkP, target, fnLblMap, nhrM, nil, true)
}

// MIR build plus allocation `(air-fn mir-res ra-res)` with optional AArch64 IPRA narrowed leaf call clobbers.
func xaBeA64RaRematIpra(airFn0 any, fastRaP any, checkP any, target any, fnLblMap any, ipraM any) any {
	return xaBeA64RaRematNhrIpra(airFn0, fastRaP, checkP, target, fnLblMap, nil, ipraM, true)
}

// MIR build plus allocation `(air-fn mir-res ra-res)`: small constants live across a safepoint are first cloned at
// their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function is re-lowered once with the
// spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no larger. The O(N) fast
// allocator does neither.
func xaBeA64RaRemat(airFn0 any, fastRaP any, checkP any, target any, fnLblMap any) any {
	return xaBeA64RaRematIpra(airFn0, fastRaP, checkP, target, fnLblMap, nil)
}

// True when every RA remat fixture source rematerializes through both real backend MIR builders with a smaller frame.
func xaBeA64RematStLoop(srcs any, tx any, ta any) any {
	if (srcs == nil) {
		return true
	} else {
		f := alTail(xaAirParseFunc(alHead(xaStdParseLisp(alHead(srcs)))))
		if (alTruthy(xaAirRaBsRematOkP(f, xaBeX64BuildMir(f, tx), xaBeX64RaRemat(f, nil, true, tx, nil), tx)) &&
			alTruthy(xaAirRaBsRematOkP(
				f,
				xaBeA64BuildMirWithScan(f, ta, nil),
				xaBeA64RaRemat(f, nil, true, ta, nil),
				ta,
			))) {
			return xaBeA64RematStLoop(alTail(srcs), tx, ta)
		} else {
			return nil
		}
	}
}

// Backend-level remat gate (`--call xa-be-a64-remat-selftest`): `(t "remat" 2)` when both fixtures pass on both targets.
func xaBeA64RematSelftest() any {
	srcs := []any{xaAirRaBsRematSrc(), xaAirRaBsRematSrc2()}
	return []any{
		xaBeA64RematStLoop(srcs, xaAirRaTargetX64(), xaAirRaTargetA64()),
		"remat",
		xaListLen(srcs),
	}
}

// `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` and optional module IPRA state `ipra`.
func xaBeA64CompileFnWithTgtSvNhrIpra(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nhr any, ipra any) any {
	fattrs := xaAirFnAttrs(airLFn0)
	if alTruthy(xaAirVHasAttrP(fattrs, "a64-aead-hw")) {
		fname := xaAirFnName(airLFn0)
		return xaAirOk(
			[]any{
				xaA64AeadLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap)),
				cmod,
				[]any{0, 0, 0, alSym("fast")},
			},
		)
	} else if alTruthy(xaAirVHasAttrP(fattrs, "a64-media-hw")) {
		fname := xaAirFnName(airLFn0)
		return xaAirOk(
			[]any{
				xaA64MediaLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap)),
				cmod,
				[]any{0, 0, 0, alSym("fast")},
			},
		)
	} else if (alTruthy(xaAirVHasAttrP(fattrs, "hw-sha1")) &&
		alTruthy(xaAirVHasAttrP(fattrs, "noguard")) &&
		alEqual(xaAirFnName(airLFn0), "rt_sha1_blocks_shani")) {
		return xaAirOk(
			[]any{
				xaA64Sha1HwIr(xaBeA64FnLbl("rt_sha1_blocks_shani", fnLblMap)),
				cmod,
				[]any{0, 0, 0, alSym("fast")},
			},
		)
	} else {
		return xaBeA64CompileAirFnSvIpra(
			airLFn0,
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			target,
			svM,
			nhr,
			ipra,
			nil,
		)
	}
}

// Dump-evidence compile of one AIR-L function (checked, no IPRA): the payload of xa-be-a64-compile-fn-with-tgt-sv-nhr
// extended with the entry's ` (ev 1 ...)` text bound to the compiled AIR-L function (xa-be-a64-csp-bind-ev) and that
// function itself, which the dump prints as its AIR-L.
func xaBeA64CompileFnEv(airLFn0 any, fnLblMap any, dataMap any, cmod any, target any, svM any, nhr any) any {
	fattrs := xaAirFnAttrs(airLFn0)
	if alTruthy(xaAirVHasAttrP(fattrs, "a64-aead-hw")) {
		fname := xaAirFnName(airLFn0)
		ir := xaA64AeadLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap))
		return xaAirOk([]any{ir, cmod, []any{0, 0, 0, alSym("fast")}, xaBeA64MirDumpEv(airLFn0, ir), airLFn0})
	} else if alTruthy(xaAirVHasAttrP(fattrs, "a64-media-hw")) {
		fname := xaAirFnName(airLFn0)
		ir := xaA64MediaLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap))
		return xaAirOk([]any{ir, cmod, []any{0, 0, 0, alSym("fast")}, xaBeA64MirDumpEv(airLFn0, ir), airLFn0})
	} else if (alTruthy(xaAirVHasAttrP(fattrs, "hw-sha1")) &&
		alTruthy(xaAirVHasAttrP(fattrs, "noguard")) &&
		alEqual(xaAirFnName(airLFn0), "rt_sha1_blocks_shani")) {
		ir := xaA64Sha1HwIr(xaBeA64FnLbl("rt_sha1_blocks_shani", fnLblMap))
		return xaAirOk([]any{ir, cmod, []any{0, 0, 0, alSym("fast")}, xaBeA64MirDumpEv(airLFn0, ir), airLFn0})
	} else {
		return xaBeA64CompileAirFnSvIpra(
			airLFn0,
			fnLblMap,
			dataMap,
			cmod,
			nil,
			true,
			target,
			svM,
			nhr,
			nil,
			true,
		)
	}
}

// `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` (nil, `'local`, or a module NHR map).
func xaBeA64CompileFnWithTgtSvNhr(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nhr any) any {
	return xaBeA64CompileFnWithTgtSvNhrIpra(
		airLFn0,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		svM,
		nhr,
		nil,
	)
}

// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target, optional `sv-m`, and optional IPRA state.
func xaBeA64CompileFnWithTgtIpra(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, ipra any) any {
	return xaBeA64CompileFnWithTgtSvNhrIpra(
		airLFn0,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		svM,
		nil,
		ipra,
	)
}

// Compile one AIR-L function body to peephole-optimized AArch64 IR with resolved NHR call facts `nhr` and optional IPRA state.
// local
func xaBeA64CompileAirFnSvIpra(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any, nhr any, ipra any, evP any) any {
	airLFn0b := func() any { if alTruthy(fastRaP) { return airLFn0 }; return xaBeA64HoistLoopConsts(airLFn0) }()
	ipraM := func() any { if (ipra == nil) { return nil }; return alVecRef(ipra, 1) }()
	ipraLblM := func() any { if (ipra == nil) { return nil }; return alVecRef(ipra, 2) }()
	rm := xaBeA64RaRematNhrIpra(
		airLFn0b,
		fastRaP,
		checkP,
		target,
		fnLblMap,
		xaBeA64NhrResolve(nhr, airLFn0b, cmod, fastRaP),
		ipraM,
		xaBeA64CspModeOkP(cmod, fastRaP, fnLblMap),
	)
	airLFn := nth(0, rm)
	mirRes := nth(1, rm)
	mfn := nth(0, mirRes)
	vmap := nth(1, mirRes)
	bmap := nth(3, mirRes)
	cloSelfVids := nth(4, mirRes)
	fscan := nth(5, mirRes)
	callUseM := xaBeA64IpraPatchCuse(nth(6, mirRes), ipraLblM)
	raRes := nth(2, rm)
	raChk := func() any { if alTruthy(checkP) { return xaAirRaCheckResult(mfn, target, raRes) }; return []any{true, nil} }()
	if (nth(0, raChk) == nil) {
		return xaAirErr(alCat("Post-RA check failed in ", alCat(xaAirFnName(airLFn), alCat(": ", xaBeA64JoinErrs(nth(1, raChk))))))
	} else {
		fname := xaAirFnName(airLFn)
		noguardP := xaAirVHasAttrP(xaAirFnAttrs(airLFn), "noguard")
		blks := xaAirFnBlocks(airLFn)
		nblks := xaAirVNblks(blks)
		blRes := xaBeA64ReserveBlkLbls(nblks, cmod)
		blkLblMap := alHead(blRes)
		cmod1 := alTail(blRes)
		locMap := alOr(xaAirRaResLocVec(raRes), func() any { return xaAirRaResLocMap(raRes) })
		nVregs := alLen(xaAirRaMfnVregs(mfn))
		useCntM := alCons(vmap, xaBeA64CountFnUsesV(blks, nblks, vmap, nVregs))
		hasSw := nth(2, fscan)
		hasFp := nth(3, fscan)
		bjoinM0 := xaBeA64BuildBoolJoins(blks, 0, nblks, useCntM, map[any]any{})
		bjoinM := func() any { if (alLen(bjoinM0) == 0) { return nil }; return bjoinM0 }()
		emitOrd0 := xaBeA64PartitionColdOrderEx(xaAirRaResOrder(raRes), blks, bjoinM, nil, nil)
		emitOrd := alHead(xaAirOptLoopLayout(emitOrd0, blks, bmap, nil, nil))
		leafPlan := xaBeLeafCAbiPlan(dataMap)
		leafCabiP := (!(leafPlan == nil))
		fr0 := xaBeA64BuildFrameWithScan(airLFn, mfn, raRes, nth(2, mirRes), fscan, leafCabiP)
		em0r := xaBeA64EmitFnBodyEx(
			airLFn,
			raRes,
			locMap,
			vmap,
			fr0,
			target,
			cloSelfVids,
			fnLblMap,
			dataMap,
			blkLblMap,
			bmap,
			useCntM,
			bjoinM,
			emitOrd,
			hasSw,
			cmod1,
			evP,
		)
		em0 := xaBeA64EvStripEm(evP, em0r)
		needRetry := alAnd(xaBeA64FrFramelessP(fr0), func() any { return xaBeA64IrUsesNegFpP(alHead(em0)) })
		fr := func() any { if alTruthy(needRetry) { return xaBeA64BuildFrameWithScan(airLFn, mfn, raRes, nth(2, mirRes), fscan, true) }; return fr0 }()
		emr := func() any {
			if alTruthy(needRetry) {
				return xaBeA64EmitFnBodyEx(
					airLFn,
					raRes,
					locMap,
					vmap,
					fr,
					target,
					cloSelfVids,
					fnLblMap,
					dataMap,
					blkLblMap,
					bmap,
					useCntM,
					bjoinM,
					emitOrd,
					hasSw,
					cmod1,
					evP,
				)
			} else {
				return em0r
			}
		}()
		em := func() any { if alTruthy(needRetry) { return xaBeA64EvStripEm(evP, emr) }; return em0 }()
		safeSlotMin := func() any {
			if alTruthy(hasFp) {
				return 0
			} else if (xaBeA64FrAllocaBase(fr) < 0) {
				return xaBeA64FrTmp3(fr)
			} else {
				return -1000000000
			}
		}()
		isrP := xaAirVHasAttrP(xaAirFnAttrs(airLFn), "isr")
		rawMvP := xaAirIntFnRawMvP(airLFn)
		bpLbls := xaBeA64BpLblMap(blks, 0, nblks, blkLblMap, map[any]any{})
		irPre := func() any { if alTruthy(isrP) { return alHead(em) }; return xaBeA64PeepPre(alHead(em)) }()
		irPeep := func() any { if alTruthy(isrP) { return irPre }; return xaBeA64PeepholeCoreSvBp(irPre, safeSlotMin, hasSw, callUseM, svM, rawMvP, bpLbls) }()
		irTco := func() any { if (alTruthy(isrP) || alTruthy(rawMvP) || alTruthy(leafCabiP)) { return irPeep }; return xaBeA64PeepSiblingTco(irPeep, fr, hasFp, svM) }()
		irRcs := func() any { if (alTruthy(isrP) || alTruthy(leafCabiP)) { return irTco }; return xaBeA64RemapCalleeSavedEx(irTco, fr, cloSelfVids, hasFp, callUseM, rawMvP) }()
		irDss := func() any { if alTruthy(isrP) { return irRcs }; return xaBeA64DeadSlotStores(irRcs, fr, safeSlotMin, hasFp) }()
		irTrim := xaBeA64TrimFrame(irDss, fr)
		irCcsw := func() any { if (alTruthy(isrP) || alTruthy(leafCabiP)) { return irTrim }; return xaBeA64ColdCallSwEx(irTrim, fr, cloSelfVids, hasFp, callUseM, rawMvP, alTail(em)) }()
		swRes := func() any {
			if (alTruthy(isrP) ||
				alTruthy(leafCabiP) ||
				(alTruthy(rawMvP) && alTruthy(xaBeA64IrHasExactOpP(irCcsw, []any{alSym("str-x"), 31, 28, 224})))) {
				return alCons(irCcsw, alTail(em))
			} else {
				return xaBeA64ShrinkWrap(irCcsw, fr, noguardP, hasFp, alTail(em))
			}
		}()
		irScm := func() any { if alTruthy(isrP) { return alHead(swRes) }; return xaBeA64PeepSinkColdMov(alHead(swRes)) }()
		irThr := xaBeA64PeepThreadJmpsLate(irScm, bpLbls)
		hasVol := xaBeA64FnHasVolP(blks, 0, nblks)
		irPost := func() any { if alTruthy(isrP) { return irThr }; return xaBeA64PeepPost(irThr) }()
		irPair := func() any { if alTruthy(leafCabiP) { return irPost }; return xaBeA64PeepPairLdstBp(irPost, alOr(hasVol, func() any { return isrP }), bpLbls) }()
		irRelo := func() any { if alTruthy(isrP) { return irPair }; return xaBeA64PeepFinalReloads(irPair, safeSlotMin, nil) }()
		noTcP := xaAirVHasAttrP(xaAirFnAttrs(airLFn), "no-tc")
		singleRetP := alAnd(
			noTcP,
			func() any {
				return alAnd(
					(!alTruthy(rawMvP)),
					func() any {
						return alAnd(
							(xaListLen(xaAirFnRets(airLFn)) <= 1),
							func() any {
								return xaBeA64NoMvFwdBlksP(blks, 0, nblks)
							},
						)
					},
				)
			},
		)
		irPp := func() any {
			if (alTruthy(isrP) || alTruthy(leafCabiP)) {
				return irRelo
			} else {
				return xaBeA64StripSvNomv(
					xaBeA64PostPeepEx(
						irRelo,
						callUseM,
						singleRetP,
						rawMvP,
						safeSlotMin,
						alOr(hasVol, func() any { return isrP }),
					),
					airLFn,
				)
			}
		}()
		newCmod := alTail(swRes)
		nGcSlots := xaBeA64FrNTot(fr)
		totBytes := xaBeA64FrTotBelow(fr)
		irList := func() any { if (alTruthy(isrP) || alTruthy(leafCabiP)) { return irPp }; return xaBeA64CompactRawFrame(irPp, noTcP, noguardP, xaBeA64FrCountedP(fr), hasFp, ipraLblM) }()
		minGuard := func() any { if alTruthy(xaBeA64FrFramelessP(fr)) { return 0 }; return alWrap((totBytes + 16)) }()
		chk := func() any { if alTruthy(checkP) { return xaBeA64CheckIrFull(irList, xaBeA64FrCountedP(fr), nGcSlots, noguardP, minGuard) }; return alCons(true, nil) }()
		dfin := xaDwsA64FinishFn(
			irList,
			alTail(em),
			xaBeA64FnLbl(fname, fnLblMap),
			airLFn,
			locMap,
			vmap,
			fr,
			(!(alEq(irRcs, irTco))),
			(!(alEq(irList, irPp))),
			newCmod,
			evP,
		)
		if (alHead(chk) == nil) {
			return xaAirErr(alCat("Post-emission A64 IR check failed in ", alCat(fname, alCat(": ", xaBeA64JoinErrs(alTail(chk))))))
		} else {
			return xaAirOk(
				xaBeA64EvPayload(
					evP,
					alHead(dfin),
					alTail(dfin),
					[]any{
						nVregs,
						nGcSlots,
						totBytes,
						xaAirRaResMode(raRes),
						func() any { if alTruthy(leafCabiP) { return xaBeA64LeafParamHomes(airLFn, leafPlan, locMap, vmap, fr) }; return nil }(),
					},
					[]any{
						airLFn,
						mfn,
						raRes,
						emitOrd,
						fnLblMap,
						alHead(emr),
						alHead(em),
						vmap,
						locMap,
						blkLblMap,
						xaBeA64OwnChain(
							evP,
							func() any { if alTruthy(evP) { return alTail(xaBeA64EvSplit(alHead(emr), -1, -1, nil, nil, nil, nil)) }; return nil }(),
							[]any{
								alHead(em),
								irPre,
								irPeep,
								irTco,
								irRcs,
								irDss,
								irTrim,
								irCcsw,
								alHead(swRes),
								irScm,
								irThr,
								irPost,
								irPair,
								irRelo,
								irPp,
								irList,
							},
						),
						nil,
						fr,
					},
				),
			)
		}
	}
}

// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target and optional `sv-m`.
func xaBeA64CompileFnWithTgtSv(airLFn0 any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, svM any) any {
	return xaBeA64CompileFnWithTgtIpra(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nil)
}

// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target: MIR build,
// full or fast RA, optimistic frameless emission with automatic framed retry, and optional IR check.
func xaBeA64CompileFnWithTgt(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any) any {
	return xaBeA64CompileFnWithTgtSv(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, nil)
}

// Compile one AIR-L function to peephole-optimized AArch64 IR using a fresh AArch64 RA target.
func xaBeA64CompileFnOpts(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any) any {
	return xaBeA64CompileFnWithTgt(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, xaAirRaTargetA64())
}

// Compile one AIR-L function to AArch64 IR with post-RA and post-emission checks enabled.
func xaBeA64CompileFn(airLFn any, fnLblMap any, dataMap any, cmod any, fastRaP any) any {
	return xaBeA64CompileFnOpts(airLFn, fnLblMap, dataMap, cmod, fastRaP, true)
}

// Build a lookup map from AIR module `(data name kind payload)` declarations.
func xaBeA64BuildDataMapLoop(entries any, dm any) any {
	if (entries == nil) {
		return dm
	} else {
		d := alHead(entries)
		return xaBeA64BuildDataMapLoop(
			alTail(entries),
			alPut(dm, alStr(nth(0, d)), []any{alStr(nth(1, d)), nth(2, d)}),
		)
	}
}

// Compile a list of AIR-L functions sequentially with a hoisted RA target and optional module IPRA while threading `cmod`.
// local
func xaBeA64CompileModLoopIpra(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, ipra any, acc any) any {
	if (funcs == nil) {
		return xaAirOk([]any{reverse(acc), cmod})
	} else {
		fn := alHead(funcs)
		res := xaBeA64CompileFnWithTgtIpra(fn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, nil, ipra)
		if alTruthy(xaAirErrP(res)) {
			return res
		} else {
			payload := alTail(res)
			fnIr := nth(0, payload)
			cmod1 := nth(1, payload)
			ipra1 := xaBeA64IpraRecord(ipra, fn, fnIr)
			return xaBeA64CompileModLoopIpra(
				alTail(funcs),
				fnLblMap,
				dataMap,
				cmod1,
				fastRaP,
				checkP,
				target,
				ipra1,
				alCons(xaBeA64IpraAlign(fnIr, fn, ipra), acc),
			)
		}
	}
}

// Compile a list of AIR-L functions sequentially with a hoisted RA target while threading `cmod`.
func xaBeA64CompileModLoopWithTgt(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, acc any) any {
	return xaBeA64CompileModLoopIpra(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		xaBeA64IpraInit(funcs),
		acc,
	)
}

// Compile a list of AIR-L functions sequentially while hoisting the AArch64 RA target once.
func xaBeA64CompileModLoopOpts(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, acc any) any {
	return xaBeA64CompileModLoopWithTgt(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		xaAirRaTargetA64(),
		acc,
	)
}

// Compile a module's functions sequentially with post-RA and post-emission checks enabled.
func xaBeA64CompileModLoop(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, acc any) any {
	return xaBeA64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, fastRaP, true, acc)
}

// Fork a clean per-worker `cmod` with a disjoint label-id base and empty local intern logs for parallel compilation.
func xaBeA64CmodChunkInit(mod any, baseId any) any {
	v := alTail(alTail(alTail(mod)))
	nv := alPut(alPut(alPut(alPut(alPut(alPut(alPut(v, 5, nil), 7, nil), 9, nil), 11, nil), 12, nil), 13, nil), 23, xaDwsDbgWorker(alAt(v, 23), baseId))
	return alCons(nil, alCons(nil, alCons(baseId, nv)))
}

// Write merged symbol/string/bigint/quote/data intern tables and advanced id counter back into `cmod`.
func xaBeA64CmodMergeFinal(mod any, newId any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	v := alTail(alTail(alTail(mod)))
	v1 := alPut(alPut(alPut(alPut(v, 6, syms), 7, symord), 8, strs), 9, strord)
	v2 := alPut(alPut(alPut(alPut(v1, 10, bigs), 11, bigord), 12, quos), 13, data)
	return alCons(nil, alCons(nil, alCons(newId, alPut(v2, 5, nil))))
}

// Split the first `k` items off a work list to partition functions across parallel compiler workers.
func xaBeA64ParTakeDrop(xs any, k any, acc any) any {
	if ((k <= 0) || (xs == nil)) {
		return alCons(reverse(acc), xs)
	} else {
		return xaBeA64ParTakeDrop(alTail(xs), (k - 1), alCons(alHead(xs), acc))
	}
}

// Merge a worker's newly interned symbol, string, or bigint entries into the master lookup map.
func xaBeA64ParMergeIntern(ord any, tbl any) any {
	if (ord == nil) {
		return tbl
	} else {
		it := alHead(ord)
		t0 := func() any { if (tbl == nil) { return map[any]any{} }; return tbl }()
		if (!(alHas(t0, alTail(it)))) {
			return xaBeA64ParMergeIntern(alTail(ord), alPut(t0, alTail(it), alHead(it)))
		} else {
			return xaBeA64ParMergeIntern(alTail(ord), t0)
		}
	}
}

// Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges and optional `sv-m`.
func xaBeA64ParSplitTasksSv(funcs any, k any, nworkers any, q any, r any, id0 any, idStep any, cmod any, fnLblMap any, dataMap any, fastRaP any, checkP any, svM any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		ck := (q + func() any { if (k < r) { return 1 }; return 0 }())
		pr := xaBeA64ParTakeDrop(funcs, ck, nil)
		task := []any{(id0 + ((k + 1) * idStep)), alHead(pr), cmod, fnLblMap, dataMap, fastRaP, checkP, svM}
		return xaBeA64ParSplitTasksSv(
			alTail(pr),
			(k + 1),
			nworkers,
			q,
			r,
			id0,
			idStep,
			cmod,
			fnLblMap,
			dataMap,
			fastRaP,
			checkP,
			svM,
			alCons(task, acc),
		)
	}
}

// Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges.
func xaBeA64ParSplitTasks(funcs any, k any, nworkers any, q any, r any, id0 any, idStep any, cmod any, fnLblMap any, dataMap any, fastRaP any, checkP any, acc any) any {
	return xaBeA64ParSplitTasksSv(
		funcs,
		k,
		nworkers,
		q,
		r,
		id0,
		idStep,
		cmod,
		fnLblMap,
		dataMap,
		fastRaP,
		checkP,
		nil,
		acc,
	)
}

// Worker entry point compiling one chunk of AIR-L functions to AArch64 IR lists.
func xaBeA64ParCompileChunk(task any) any {
	baseId := nth(0, task)
	chunkFuncs := nth(1, task)
	cmod := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	fastRaP := nth(5, task)
	checkP := nth(6, task)
	m0 := xaBeA64CmodChunkInit(cmod, baseId)
	return xaBeA64CompileModLoopOpts(chunkFuncs, fnLblMap, dataMap, m0, fastRaP, checkP, nil)
}

// Merge parallel worker IR lists and intern tables back into deterministic order.
func xaBeA64ParMergeRes(resVec any, idx any, nchunks any, cmod any, newId any, irsRev any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	if (idx >= nchunks) {
		return xaAirOk(
			[]any{
				reverse(irsRev),
				xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data),
			},
		)
	} else {
		cr := alAt(resVec, idx)
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			pl := alTail(cr)
			cirs := nth(0, pl)
			cm := nth(1, pl)
			csymord := xaCmodXcmsymord(cm)
			cstrord := xaCmodXcmstrord(cm)
			cbigord := xaCmodXcmbigord(cm)
			cquos := xaCmodXcmquos(cm)
			cdata := xaCmodXcmdata(cm)
			return xaBeA64ParMergeRes(
				resVec,
				alWrap((idx + 1)),
				nchunks,
				xaDwsMergeDbgCm(cmod, cm),
				newId,
				xaRevPrepend(cirs, irsRev),
				xaBeA64ParMergeIntern(csymord, syms),
				xaAppendFast(csymord, symord),
				xaBeA64ParMergeIntern(cstrord, strs),
				xaAppendFast(cstrord, strord),
				xaBeA64ParMergeIntern(cbigord, bigs),
				xaAppendFast(cbigord, bigord),
				xaAppendFast(cquos, quos),
				xaAppendFast(cdata, data),
			)
		}
	}
}

// True when `iv[j, lim)` reaches `(lbl tgt)` after at least one non-label instruction (`seen`).
func xaBeA64EvHasBodyLblP(iv any, j any, lim any, tgt any, seen any) any {
	if (j >= lim) {
		return nil
	} else if alEq(alHead(alAt(iv, j)), alSym("lbl")) {
		if alEqual(nth(1, alAt(iv, j)), tgt) {
			return seen
		} else {
			return xaBeA64EvHasBodyLblP(iv, alWrap((j + 1)), lim, tgt, seen)
		}
	} else {
		return xaBeA64EvHasBodyLblP(iv, alWrap((j + 1)), lim, tgt, true)
	}
}

// Scan straight-line shrink-wrap prologue/restore instructions from `j` to `lim` for `(b blbl) (lbl lh) ... (lbl blbl)`.
func xaBeA64EvSwJoinScan(iv any, j any, lim any, n any) any {
	if (j >= lim) {
		return nil
	} else {
		ins := alAt(iv, j)
		op := alHead(ins)
		if alEq(op, alSym("b")) {
			return alAnd(
				(alWrap((j + 1)) < n),
				func() any {
					return alAnd(
						alEq(alHead(alAt(iv, alWrap((j + 1)))), alSym("lbl")),
						func() any {
							return xaBeA64EvHasBodyLblP(
								iv,
								alWrap((j + 2)),
								func() any { if (alWrap((j + 256)) < n) { return alWrap((j + 256)) }; return n }(),
								nth(1, ins),
								nil,
							)
						},
					)
				},
			)
		} else if (alTruthy(member(op, []any{alSym("bl"), alSym("blr"), alSym("brk"), alSym("ret"), alSym("lbl")})) ||
			alTruthy(xaBeA64EvBrP(ins))) {
			return nil
		} else {
			return xaBeA64EvSwJoinScan(iv, alWrap((j + 1)), lim, n)
		}
	}
}

// True when frame push at `p` opens a `join-lbl` shrink-wrap prologue (`pfx-rw + pro + restores + (b blbl) + join-orig + (lbl blbl)`).
func xaBeA64EvSwJoinP(iv any, p any, n any) any {
	return alAnd(
		(p > 4),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeA64EvStubAfterP(iv, alWrap((p + 1)), n)))),
				func() any {
					return xaBeA64EvSwJoinScan(
						iv,
						alWrap((p + 1)),
						func() any { if (alWrap((p + 100)) < n) { return alWrap((p + 100)) }; return n }(),
						n,
					)
				},
			)
		},
	)
}

// Tail-recursive scan for the last non-move register write in duplicate run `v[s, hi)`, falling back to `fb`.
func xaBeA64EvLastDupLoop(v any, s any, hi any, fb any) any {
	j := xaBeA64EvLastNonaddr(v, s, hi)
	if (j < 0) {
		return fb
	} else if alTruthy(member(alHead(alAt(v, j)), []any{alSym("mov-rr"), alSym("fmov-dd")})) {
		return xaBeA64EvLastDupLoop(v, s, j, func() any { if (fb < 0) { return j }; return fb }())
	} else {
		return j
	}
}

// Collect the set of hot `main` block IDs present in owner vector `ov[j, n)`.
func xaBeA64EvHotBlks(ov any, j any, n any, m any) any {
	if (j >= n) {
		return m
	} else {
		k := xaBeA64EvPosKey(alAt(ov, j))
		return xaBeA64EvHotBlks(
			ov,
			alWrap((j + 1)),
			n,
			func() any { if pairp(k) { return alPut(m, alHead(k), true) }; return m }(),
		)
	}
}

