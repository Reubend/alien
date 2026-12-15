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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Read-only presence check for `r` in copy alist to avoid allocating when absent.
func xaBeA64PeepAlHasCopyP(r int64, al XaBeA64RegPairList) bool {
	if (al == nil) {
		return nil
	} else if ((alHead(alHead(al)) == r) || (alTail(alHead(al)) == r)) {
		return true
	} else {
		return xaBeA64PeepAlHasCopyP(r, alTail(al))
	}
}

// Remove all register-copy entries mentioning `r`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
func xaBeA64PeepAlDelCopyLoop(r int64, al XaBeA64RegPairList, peer int64, acc XaBeA64RegPairList) XaBeA64RegPairList {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		if ((alHead(p) == r) || (alTail(p) == r)) {
			other := func() any { if (alHead(p) == r) { return alTail(p) }; return alHead(p) }()
			if (other == r) {
				return xaBeA64PeepAlDelCopyLoop(r, alTail(al), peer, acc)
			} else if (peer < 0) {
				return xaBeA64PeepAlDelCopyLoop(r, alTail(al), other, acc)
			} else if (other == peer) {
				return xaBeA64PeepAlDelCopyLoop(r, alTail(al), peer, acc)
			} else {
				return xaBeA64PeepAlDelCopyLoop(r, alTail(al), peer, alCons(alCons(other, peer), acc))
			}
		} else {
			return xaBeA64PeepAlDelCopyLoop(r, alTail(al), peer, alCons(p, acc))
		}
	}
}

// Remove register-copy entries mentioning `r`, returning `al` unchanged without allocation when absent.
func xaBeA64PeepAlDelCopy(r int64, al XaBeA64RegPairList, acc XaBeA64RegPairList) XaBeA64RegPairList {
	if ((acc == nil) && (!(alTruthy(xaBeA64PeepAlHasCopyP(r, al))))) {
		return al
	} else {
		return xaBeA64PeepAlDelCopyLoop(r, al, -1, acc)
	}
}

// Read-only presence check for `r` in CSE alist (including 2-reg `orr-r` entries) to avoid allocating when absent.
func xaBeA64PeepAlHasAndP(r int64, al any) bool {
	if (al == nil) {
		return nil
	} else if alTruthy(func() any {
		p := alHead(al)
		return ((alHead(p) == r) ||
			(alHead(alTail(p)) == r) ||
			(alEq(nth(1, alTail(p)), alSym("orr-r")) && (nth(2, alTail(p)) == r)))
	}()) {
		return true
	} else {
		return xaBeA64PeepAlHasAndP(r, alTail(al))
	}
}

// Tail-recursive filter removing CSE entries mentioning `r` (including 2-reg `orr-r` entries).
func xaBeA64PeepAlDelAndLoop(r int64, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		if ((alHead(p) == r) ||
			(alHead(alTail(p)) == r) ||
			(alEq(nth(1, alTail(p)), alSym("orr-r")) && (nth(2, alTail(p)) == r))) {
			return xaBeA64PeepAlDelAndLoop(r, alTail(al), acc)
		} else {
			return xaBeA64PeepAlDelAndLoop(r, alTail(al), alCons(p, acc))
		}
	}
}

// Remove all bitmask-AND/CSE cache entries whose target or source register equals `r` (zero-alloc when absent).
func xaBeA64PeepAlDelAnd(r int64, al any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeA64PeepAlHasAndP(r, al))))) {
		return al
	} else {
		return xaBeA64PeepAlDelAndLoop(r, al, acc)
	}
}

// Read-only presence check for register `r` in slot cache alist.
func xaBeA64PeepAlHasSlotRegP(r int64, al XaBeA64RegPairList) bool {
	if (al == nil) {
		return nil
	} else if (alTail(alHead(al)) == r) {
		return true
	} else {
		return xaBeA64PeepAlHasSlotRegP(r, alTail(al))
	}
}

// Tail-recursive filter removing slot-cache entries holding register `r`.
func xaBeA64PeepAlDelSlotRegLoop(r int64, al XaBeA64RegPairList, acc XaBeA64RegPairList) XaBeA64RegPairList {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		if (alTail(p) == r) {
			return xaBeA64PeepAlDelSlotRegLoop(r, alTail(al), acc)
		} else {
			return xaBeA64PeepAlDelSlotRegLoop(r, alTail(al), alCons(p, acc))
		}
	}
}

// Invalidate cached stack-slot entries holding register `r` (zero-alloc when absent).
func xaBeA64PeepAlDelSlotReg(r int64, al XaBeA64RegPairList, acc XaBeA64RegPairList) XaBeA64RegPairList {
	if ((acc == nil) && (!(alTruthy(xaBeA64PeepAlHasSlotRegP(r, al))))) {
		return al
	} else {
		return xaBeA64PeepAlDelSlotRegLoop(r, al, acc)
	}
}

// Read-only presence check for offset `off` in slot cache alist.
func xaBeA64PeepAlHasSlotOffP[V any](off int64, al XaBeA64Alist[int64, V]) bool {
	if (al == nil) {
		return nil
	} else if (alHead(alHead(al)) == off) {
		return true
	} else {
		return xaBeA64PeepAlHasSlotOffP(off, alTail(al))
	}
}

// Tail-recursive filter removing slot-cache entries for frame offset `off`.
func xaBeA64PeepAlDelSlotOffLoop[V any](off int64, al XaBeA64Alist[int64, V], acc XaBeA64Alist[int64, V]) XaBeA64Alist[int64, V] {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		if (alHead(p) == off) {
			return xaBeA64PeepAlDelSlotOffLoop(off, alTail(al), acc)
		} else {
			return xaBeA64PeepAlDelSlotOffLoop(off, alTail(al), alCons(p, acc))
		}
	}
}

// Invalidate cached stack-slot entries for frame offset `off` (zero-alloc when absent).
func xaBeA64PeepAlDelSlotOff[V any](off int64, al XaBeA64Alist[int64, V], acc XaBeA64Alist[int64, V]) XaBeA64Alist[int64, V] {
	if ((acc == nil) && (!(alTruthy(xaBeA64PeepAlHasSlotOffP(off, al))))) {
		return al
	} else {
		return xaBeA64PeepAlDelSlotOffLoop(off, al, acc)
	}
}

// Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
func xaBeA64PeepAlDelSlotOverlap[V any](off int64, w int64, al XaBeA64Alist[int64, V], acc XaBeA64Alist[int64, V]) XaBeA64Alist[int64, V] {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		k := alHead(p)
		if ((alWrap((k + w)) > off) && (k < alWrap((off + w)))) {
			return xaBeA64PeepAlDelSlotOverlap(off, w, alTail(al), acc)
		} else {
			return xaBeA64PeepAlDelSlotOverlap(off, w, alTail(al), alCons(p, acc))
		}
	}
}

// Collect the set of all labels referenced by branches, address loads, or jump-table entries in an AArch64 IR list.
func xaBeA64PeepCountRefs(xs any, refM any) any {
	if (xs == nil) {
		return refM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("b"), alSym("b-far"), alSym("u64-lbl"), alSym("addr"):
			l := nth(1, ins)
			return xaBeA64PeepCountRefs(
				alTail(xs),
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
			)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
			l := nth(2, ins)
			return xaBeA64PeepCountRefs(
				alTail(xs),
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
			)
		case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("adr-str-x"):
			l := nth(3, ins)
			return xaBeA64PeepCountRefs(
				alTail(xs),
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
			)
		default:
			return xaBeA64PeepCountRefs(alTail(xs), refM)
		}
	}
}

// Return the first non-label tail `(ins . after)` at or after the front of `xs`, or nil.
func xaBeA64PeepFirstNonlblTail(xs any) any {
	if (xs == nil) {
		return nil
	} else if alEq(alHead(alHead(xs)), alSym("lbl")) {
		return xaBeA64PeepFirstNonlblTail(alTail(xs))
	} else {
		return xs
	}
}

// Map local labels whose first non-label instruction is `(b M)` to `M` in `jmp-m`, and local labels starting with
// `cbz`/`cbnz`/`tbz`/`tbnz` to `(op r bit-or-nil tgt fall-lbl)` in `cond-m`, while tracking fallthrough `(b L)` in one pass.
func xaBeA64PeepBuildJmpMapEx(xs any, jmpM any, condM any, hasFt any) any {
	if (xs == nil) {
		return []any{jmpM, condM, hasFt}
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if (alEq(op, alSym("lbl")) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) {
			l := nth(1, ins)
			tl := xaBeA64PeepFirstNonlblTail(r1)
			nxt := func() any { if (tl == nil) { return nil }; return alHead(tl) }()
			nop := func() any { if (nxt == nil) { return nil }; return alHead(nxt) }()
			if (pairp(r1) &&
				alEq(alHead(alHead(r1)), alSym("lbl")) &&
				alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(r1)))) &&
				(!(alEqual(nth(1, alHead(r1)), l)))) {
				return xaBeA64PeepBuildJmpMapEx(r1, alPut(jmpM, l, nth(1, alHead(r1))), condM, hasFt)
			} else if (alEq(nop, alSym("b")) &&
				alTruthy(xaBeX64PeepLocalLblP(nth(1, nxt))) &&
				(!(alEqual(nth(1, nxt), l)))) {
				return xaBeA64PeepBuildJmpMapEx(r1, alPut(jmpM, l, nth(1, nxt)), condM, hasFt)
			} else if (alEq(nop, alSym("cbz")) || alEq(nop, alSym("cbnz"))) {
				aft := alTail(tl)
				fl := func() any {
					if (pairp(aft) &&
						alEq(alHead(alHead(aft)), alSym("lbl")) &&
						alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(aft))))) {
						return nth(1, alHead(aft))
					} else {
						return nil
					}
				}()
				return xaBeA64PeepBuildJmpMapEx(
					r1,
					jmpM,
					alPut(condM, l, []any{nop, nth(1, nxt), nil, nth(2, nxt), fl}),
					hasFt,
				)
			} else if (alEq(nop, alSym("tbz")) || alEq(nop, alSym("tbnz"))) {
				aft := alTail(tl)
				fl := func() any {
					if (pairp(aft) &&
						alEq(alHead(alHead(aft)), alSym("lbl")) &&
						alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(aft))))) {
						return nth(1, alHead(aft))
					} else {
						return nil
					}
				}()
				return xaBeA64PeepBuildJmpMapEx(
					r1,
					jmpM,
					alPut(condM, l, []any{nop, nth(1, nxt), nth(2, nxt), nth(3, nxt), fl}),
					hasFt,
				)
			} else {
				return xaBeA64PeepBuildJmpMapEx(r1, jmpM, condM, hasFt)
			}
		} else if ((!alTruthy(hasFt)) &&
			alEq(op, alSym("b")) &&
			alTruthy(xaBeA64PeepLeadingLblP(r1, nth(1, ins)))) {
			return xaBeA64PeepBuildJmpMapEx(r1, jmpM, condM, true)
		} else {
			return xaBeA64PeepBuildJmpMapEx(r1, jmpM, condM, hasFt)
		}
	}
}

// Follow a local jump-threading chain up to `fuel` hops, stopping on cycles or non-threaded targets.
func xaBeA64PeepResolveJmp(lbl any, jmpM any, fuel any) any {
	if (fuel <= 0) {
		return lbl
	} else {
		nxt := alGet(jmpM, lbl)
		if ((nxt == nil) || alEqual(nxt, lbl)) {
			return lbl
		} else {
			return xaBeA64PeepResolveJmp(nxt, jmpM, alWrap((fuel - 1)))
		}
	}
}

// Thread a `cbz`/`cbnz`/`tbz`/`tbnz` target past a known-condition branch at `l` using `cond-m` and `jmp-m`.
// local
func xaBeA64PeepThreadCondTgt(op any, r any, bit any, l any, jmpM any, condM any, fuel any) any {
	if ((fuel <= 0) || (condM == nil) || (!(alHas(condM, l)))) {
		return l
	} else {
		ci := alGet(condM, l)
		cop := nth(0, ci)
		cr := nth(1, ci)
		cbit := nth(2, ci)
		ctgt := nth(3, ci)
		cfl := nth(4, ci)
		if ((!(alEqual(cr, r))) || (!(alEqual(cbit, bit)))) {
			return l
		} else if (alEq(op, cop) && alTruthy(xaBeX64PeepLocalLblP(ctgt)) && (!(alEqual(ctgt, l)))) {
			nl := func() any { if ((!(jmpM == nil)) && alHas(jmpM, ctgt)) { return xaBeA64PeepResolveJmp(ctgt, jmpM, 8) }; return ctgt }()
			if alEqual(nl, l) {
				return l
			} else {
				return xaBeA64PeepThreadCondTgt(op, r, bit, nl, jmpM, condM, alWrap((fuel - 1)))
			}
		} else if ((!(cfl == nil)) &&
			(!(alEqual(cfl, l))) &&
			((alEq(op, alSym("cbz")) && alEq(cop, alSym("cbnz"))) ||
				(alEq(op, alSym("cbnz")) && alEq(cop, alSym("cbz"))) ||
				(alEq(op, alSym("tbz")) && alEq(cop, alSym("tbnz"))) ||
				(alEq(op, alSym("tbnz")) && alEq(cop, alSym("tbz"))))) {
			nl := func() any { if ((!(jmpM == nil)) && alHas(jmpM, cfl)) { return xaBeA64PeepResolveJmp(cfl, jmpM, 8) }; return cfl }()
			if alEqual(nl, l) {
				return l
			} else {
				return xaBeA64PeepThreadCondTgt(op, r, bit, nl, jmpM, condM, alWrap((fuel - 1)))
			}
		} else {
			return l
		}
	}
}

// Rewrite local branch targets through `jmp-m` and `cond-m` and drop fallthrough `(b L)` right before `(lbl L)`.
func xaBeA64PeepRewriteJmpsEx(xs any, jmpM any, condM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("b"):
			l := nth(1, ins)
			nl := func() any { if ((!(jmpM == nil)) && alHas(jmpM, l)) { return xaBeA64PeepResolveJmp(l, jmpM, 8) }; return l }()
			if alTruthy(xaBeA64PeepLeadingLblP(r1, nl)) {
				return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, acc)
			} else {
				return xaBeA64PeepRewriteJmpsEx(
					r1,
					jmpM,
					condM,
					alCons(func() any { if alEqual(nl, l) { return ins }; return []any{alSym("b"), nl} }(), acc),
				)
			}
		case alSym("bcond"):
			l := nth(2, ins)
			nl := func() any { if ((!(jmpM == nil)) && alHas(jmpM, l)) { return xaBeA64PeepResolveJmp(l, jmpM, 8) }; return l }()
			nins := func() any { if alEqual(nl, l) { return ins }; return []any{alSym("bcond"), nth(1, ins), nl} }()
			return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, alCons(nins, acc))
		case alSym("cbz"), alSym("cbnz"):
			r := nth(1, ins)
			l := nth(2, ins)
			l1 := func() any { if ((!(jmpM == nil)) && alHas(jmpM, l)) { return xaBeA64PeepResolveJmp(l, jmpM, 8) }; return l }()
			nl := xaBeA64PeepThreadCondTgt(op, r, nil, l1, jmpM, condM, 4)
			nins := func() any { if alEqual(nl, l) { return ins }; return []any{op, r, nl} }()
			return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, alCons(nins, acc))
		case alSym("tbz"), alSym("tbnz"):
			r := nth(1, ins)
			bit := nth(2, ins)
			l := nth(3, ins)
			l1 := func() any { if ((!(jmpM == nil)) && alHas(jmpM, l)) { return xaBeA64PeepResolveJmp(l, jmpM, 8) }; return l }()
			nl := xaBeA64PeepThreadCondTgt(op, r, bit, l1, jmpM, condM, 4)
			nins := func() any { if alEqual(nl, l) { return ins }; return []any{op, r, bit, nl} }()
			return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, alCons(nins, acc))
		default:
			return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, alCons(ins, acc))
		}
	}
}

// Thread local `L: b M` chains, known-condition `cbz`/`cbnz`/`tbz`/`tbnz` targets, and prune fallthrough `(b L)`.
func xaBeA64PeepThreadJmps(irList any) any {
	r := xaBeA64PeepBuildJmpMapEx(irList, map[any]any{}, map[any]any{}, nil)
	jm := nth(0, r)
	cm := nth(1, r)
	hasJm := (alLen(jm) > 0)
	hasCm := (alLen(cm) > 0)
	if (alTruthy(hasJm) || alTruthy(hasCm) || alTruthy(nth(2, r))) {
		return xaBeA64PeepRewriteJmpsEx(
			irList,
			func() any { if alTruthy(hasJm) { return jm }; return nil }(),
			func() any { if alTruthy(hasCm) { return cm }; return nil }(),
			nil,
		)
	} else {
		return irList
	}
}

// Remove unreferenced local `(lbl L)` definitions so adjacent instructions across fallthrough boundaries fuse.
func xaBeA64PeepStripUnrefLblsLoop(xs any, refM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("lbl")) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
			(!(alHas(refM, nth(1, ins))))) {
			return xaBeA64PeepStripUnrefLblsLoop(alTail(xs), refM, acc)
		} else {
			return xaBeA64PeepStripUnrefLblsLoop(alTail(xs), refM, alCons(ins, acc))
		}
	}
}

// Check whether `xs` contains any unreferenced local `(lbl L)` entry.
func xaBeA64PeepHasUnrefLblP(xs any, refM any) any {
	if (xs == nil) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("lbl")) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs)))) &&
		(!(alHas(refM, nth(1, alHead(xs)))))) {
		return true
	} else {
		return xaBeA64PeepHasUnrefLblP(alTail(xs), refM)
	}
}

// Strip unreferenced local labels from `xs` only when at least one exists (zero-alloc fast path).
func xaBeA64PeepStripUnrefLbls(xs any, refM any) any {
	if alTruthy(xaBeA64PeepHasUnrefLblP(xs, refM)) {
		return xaBeA64PeepStripUnrefLblsLoop(xs, refM, nil)
	} else {
		return xs
	}
}

// Skip consecutive unreferenced local `(lbl ...)` entries at the front of `xs`.
func xaBeA64PeepSkipUnrefLbls(xs any, refM any) any {
	if (xs == nil) {
		return xs
	} else if (alEq(alHead(alHead(xs)), alSym("lbl")) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs)))) &&
		(!(alHas(refM, nth(1, alHead(xs)))))) {
		return xaBeA64PeepSkipUnrefLbls(alTail(xs), refM)
	} else {
		return xs
	}
}

// Identify instructions that unconditionally overwrite NZCV flags or transfer across a flag-clobbering ABI boundary.
func xaBeA64PeepFlagSinkP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("adds-r"), alSym("subs-r"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("bl"), alSym("blr"), alSym("ret"), alSym("svc"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// Identify instructions that read NZCV condition flags (including `mrs-sysreg` which can read `NZCV`).
func xaBeA64PeepFlagReaderP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bcond"), alSym("bcond-far"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ccmp-i"), alSym("fcsel-d"), alSym("mrs-sysreg"), alSym("hvc"), alSym("smc"):
		return true
	default:
		return nil
	}
}

// Look up to `fuel` flag-transparent instructions ahead (and across known-dead `b` targets) to prove NZCV flags dead.
func xaBeA64PeepFlagsDeadNextP(rest any, flagM any, fuel any) any {
	if (rest == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepFlagSinkP(op)) {
			return true
		} else if alTruthy(xaBeA64PeepFlagReaderP(op)) {
			return nil
		} else if alEq(op, alSym("b")) {
			return ((!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))))) ||
				((!(flagM == nil)) && alHas(flagM, nth(1, ins))))
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far"))) {
			if ((!(alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))))) ||
				((!(flagM == nil)) && alHas(flagM, nth(2, ins)))) {
				return xaBeA64PeepFlagsDeadNextP(alTail(rest), flagM, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far"))) {
			if ((!(alTruthy(xaBeX64PeepLocalLblP(nth(3, ins))))) ||
				((!(flagM == nil)) && alHas(flagM, nth(3, ins)))) {
				return xaBeA64PeepFlagsDeadNextP(alTail(rest), flagM, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("b-far")) || alEq(op, alSym("br"))) {
			return nil
		} else {
			return xaBeA64PeepFlagsDeadNextP(alTail(rest), flagM, alWrap((fuel - 1)))
		}
	}
}

// Single-block lookahead (up to `fuel` steps) proving NZCV flags dead BEFORE falling out of the current block.
// Unlike `flags-dead-next-p`, reaching `(null rest)` returns `nil` because a basic block may fall through to a flag reader.
func xaBeA64PeepFlagsDeadBlkP(rest any, flagM any, fuel any) any {
	if ((rest == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepFlagSinkP(op)) {
			return true
		} else if alTruthy(xaBeA64PeepFlagReaderP(op)) {
			return nil
		} else if alEq(op, alSym("b")) {
			return ((!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))))) ||
				((!(flagM == nil)) && alHas(flagM, nth(1, ins))))
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("br"))) {
			return nil
		} else {
			return xaBeA64PeepFlagsDeadBlkP(alTail(rest), flagM, alWrap((fuel - 1)))
		}
	}
}

// Scan up to `fuel` straight-line flag-transparent ops at a label entry; return `'dead`, `'live`, or `(cons 'jmp tgt)`.
// local
func xaBeA64PeepFlagsDeadOrJmp(rest any, fuel any) any {
	if (rest == nil) {
		return alSym("dead")
	} else if (fuel <= 0) {
		return alSym("live")
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepFlagSinkP(op)) {
			return alSym("dead")
		} else if alTruthy(xaBeA64PeepFlagReaderP(op)) {
			return alSym("live")
		} else if alEq(op, alSym("b")) {
			tgt := nth(1, ins)
			if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return alCons(alSym("jmp"), tgt)
			} else {
				return alSym("dead")
			}
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("br"))) {
			return alSym("live")
		} else {
			return xaBeA64PeepFlagsDeadOrJmp(alTail(rest), alWrap((fuel - 1)))
		}
	}
}

// Propagate `flag-m` across local unconditional jump stubs `(l . tgt)` until convergence (bounded at 3 passes).
// local
func xaBeA64PeepFlagJmpPass(fjmps any, flagM any, rem any, changed any) any {
	if (fjmps == nil) {
		return alCons(changed, alCons(flagM, rem))
	} else {
		pr := alHead(fjmps)
		l := alHead(pr)
		tgt := alTail(pr)
		if alHas(flagM, tgt) {
			return xaBeA64PeepFlagJmpPass(alTail(fjmps), alPut(flagM, l, true), rem, true)
		} else {
			return xaBeA64PeepFlagJmpPass(alTail(fjmps), flagM, alCons(pr, rem), changed)
		}
	}
}

// Resolve collected `(lbl . tgt)` flag-forwarding stubs against `flag-m` with up to `iters` fixed-point sweeps.
// local
func xaBeA64PeepFlagJmpResolve(fjmps any, flagM any, iters any) any {
	if ((fjmps == nil) || (iters <= 0)) {
		return flagM
	} else {
		r := xaBeA64PeepFlagJmpPass(fjmps, flagM, nil, nil)
		if alTruthy(alHead(r)) {
			return xaBeA64PeepFlagJmpResolve(alTail(alTail(r)), alHead(alTail(r)), alWrap((iters - 1)))
		} else {
			return alHead(alTail(r))
		}
	}
}

// Prove NZCV flags are dead on both the fallthrough path and the branch target `tgt`.
func xaBeA64PeepFlagsDeadBothP(rest any, tgt any, flagM any) any {
	return alAnd(
		xaBeA64PeepFlagsDeadNextP(rest, flagM, 16),
		func() any {
			return ((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || alHas(flagM, tgt))
		},
	)
}

// Return true when a straight-line label body reaches single-GPR `ret` (`str-x 31 28 224` + epilogue + `ret`)
// without reading any caller-saved GPR `x1..x17`.
func xaBeA64PeepRet1BodyP(xs any, seenClr any, fuel any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ret"):
			return seenClr
		case alSym("lbl"):
			return xaBeA64PeepRet1BodyP(alTail(xs), seenClr, alWrap((fuel - 1)))
		case alSym("str-x"):
			if (alEqual(nth(1, ins), 31) && alEqual(nth(2, ins), 28) && alEqual(nth(3, ins), 224)) {
				return xaBeA64PeepRet1BodyP(alTail(xs), true, alWrap((fuel - 1)))
			} else {
				return nil
			}
		case alSym("movz"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
			if alEqual(nth(1, ins), 0) {
				return xaBeA64PeepRet1BodyP(alTail(xs), seenClr, alWrap((fuel - 1)))
			} else {
				return nil
			}
		case alSym("add-i"), alSym("sub-i"), alSym("ldr-x"), alSym("ldur-x"):
			if ((alEqual(nth(1, ins), 0) && alEqual(nth(2, ins), 0)) ||
				(alEqual(nth(2, ins), 29) && (nth(1, ins) >= 19) && (nth(1, ins) <= 28))) {
				return xaBeA64PeepRet1BodyP(alTail(xs), seenClr, alWrap((fuel - 1)))
			} else {
				return nil
			}
		case alSym("ldp-off"):
			if (alEqual(nth(3, ins), 29) &&
				(nth(1, ins) >= 19) &&
				(nth(1, ins) <= 28) &&
				(nth(2, ins) >= 19) &&
				(nth(2, ins) <= 28)) {
				return xaBeA64PeepRet1BodyP(alTail(xs), seenClr, alWrap((fuel - 1)))
			} else {
				return nil
			}
		case alSym("ldur-d"), alSym("ldp-d-off"):
			if alEqual(nth(func() any { if alEq(op, alSym("ldp-d-off")) { return 3 }; return 2 }(), ins), 29) {
				return xaBeA64PeepRet1BodyP(alTail(xs), seenClr, alWrap((fuel - 1)))
			} else {
				return nil
			}
		case alSym("mov-rr"):
			if ((alEqual(nth(1, ins), 31) && alEqual(nth(2, ins), 29)) ||
				(alEqual(nth(1, ins), 0) && (nth(2, ins) >= 19) && (nth(2, ins) <= 28))) {
				return xaBeA64PeepRet1BodyP(alTail(xs), seenClr, alWrap((fuel - 1)))
			} else {
				return nil
			}
		case alSym("ldp-post"):
			if (alEqual(nth(1, ins), 29) && alEqual(nth(2, ins), 30) && alEqual(nth(3, ins), 31)) {
				return xaBeA64PeepRet1BodyP(alTail(xs), seenClr, alWrap((fuel - 1)))
			} else {
				return nil
			}
		default:
			return nil
		}
	}
}

// Increment a label reference count in `ref-m`, saturating at 2 since consumers only distinguish 0, 1, or >=2.
func xaBeA64PeepBumpRef(refM any, l any) any {
	c := alGet(refM, l)
	if (c == nil) {
		return alPut(refM, l, 1)
	} else if (c == 1) {
		return alPut(refM, l, 2)
	} else {
		return refM
	}
}

// Internal loop collecting label refs, flag-dead labels (+ forwarding jump stubs), single-return labels, and back-edge labels.
// local
func xaBeA64PeepLabelInfoLoop(xs any, refM any, flagM any, fjmps any, ret1M any, seen any, backM any) any {
	if (xs == nil) {
		return []any{refM, xaBeA64PeepFlagJmpResolve(fjmps, flagM, 3), ret1M, backM}
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			l := alHead(alTail(ins))
			fd := xaBeA64PeepFlagsDeadOrJmp(rest, 16)
			fm1 := func() any { if alEq(fd, alSym("dead")) { return alPut(flagM, l, true) }; return flagM }()
			fj1 := func() any { if pairp(fd) { return alCons(alCons(l, alTail(fd)), fjmps) }; return fjmps }()
			r1m := func() any { if alTruthy(xaBeA64PeepRet1BodyP(rest, nil, 14)) { return alPut(ret1M, l, true) }; return ret1M }()
			return xaBeA64PeepLabelInfoLoop(rest, refM, fm1, fj1, r1m, alPut(seen, l, true), backM)
		case alSym("b"), alSym("b-far"):
			l := alHead(alTail(ins))
			return xaBeA64PeepLabelInfoLoop(
				rest,
				xaBeA64PeepBumpRef(refM, l),
				flagM,
				fjmps,
				ret1M,
				seen,
				func() any { if (alHas(seen, l) && (!(alHas(backM, l)))) { return alPut(backM, l, true) }; return backM }(),
			)
		case alSym("u64-lbl"), alSym("addr"):
			l := alHead(alTail(ins))
			return xaBeA64PeepLabelInfoLoop(
				rest,
				xaBeA64PeepBumpRef(refM, l),
				flagM,
				fjmps,
				ret1M,
				seen,
				func() any { if alHas(backM, l) { return backM }; return alPut(backM, l, true) }(),
			)
		case alSym("bl"):
			l := alHead(alTail(ins))
			if alTruthy(xaBeX64PeepLocalLblP(l)) {
				return xaBeA64PeepLabelInfoLoop(
					rest,
					xaBeA64PeepBumpRef(refM, l),
					flagM,
					fjmps,
					ret1M,
					seen,
					func() any { if alHas(backM, l) { return backM }; return alPut(backM, l, true) }(),
				)
			} else {
				return xaBeA64PeepLabelInfoLoop(rest, refM, flagM, fjmps, ret1M, seen, backM)
			}
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
			l := nth(2, ins)
			return xaBeA64PeepLabelInfoLoop(
				rest,
				xaBeA64PeepBumpRef(refM, l),
				flagM,
				fjmps,
				ret1M,
				seen,
				func() any { if (alHas(seen, l) && (!(alHas(backM, l)))) { return alPut(backM, l, true) }; return backM }(),
			)
		case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
			l := nth(2, ins)
			return xaBeA64PeepLabelInfoLoop(
				rest,
				xaBeA64PeepBumpRef(refM, l),
				flagM,
				fjmps,
				ret1M,
				seen,
				func() any { if alHas(backM, l) { return backM }; return alPut(backM, l, true) }(),
			)
		case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
			l := nth(3, ins)
			return xaBeA64PeepLabelInfoLoop(
				rest,
				xaBeA64PeepBumpRef(refM, l),
				flagM,
				fjmps,
				ret1M,
				seen,
				func() any { if (alHas(seen, l) && (!(alHas(backM, l)))) { return alPut(backM, l, true) }; return backM }(),
			)
		case alSym("adr-str-x"):
			l := nth(3, ins)
			return xaBeA64PeepLabelInfoLoop(
				rest,
				xaBeA64PeepBumpRef(refM, l),
				flagM,
				fjmps,
				ret1M,
				seen,
				func() any { if alHas(backM, l) { return backM }; return alPut(backM, l, true) }(),
			)
		default:
			return xaBeA64PeepLabelInfoLoop(rest, refM, flagM, fjmps, ret1M, seen, backM)
		}
	}
}

// Collect label reference counts (`ref-m`, saturated at 2), labels discarding NZCV flags (`flag-m`),
// single-return labels (`ret1-m`), and back-edge/address-taken labels (`back-m`) in one linear pass.
func xaBeA64PeepLabelInfoEx(xs any, refM any, flagM any, ret1M any, seen any, backM any) any {
	return xaBeA64PeepLabelInfoLoop(xs, refM, flagM, nil, ret1M, seen, backM)
}

// Map an unscaled/scaled GPR or FP/SIMD load opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
func xaBeA64PeepLoadRxInfo(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldur-x"), alSym("ldr-x"):
		return alCons(alSym("ldr-rx"), 3)
	case alSym("ldur-w"), alSym("ldr-w"):
		return alCons(alSym("ldr-rw"), 2)
	case alSym("ldursw-x"), alSym("ldrsw-x"):
		return alCons(alSym("ldrsw-rx"), 2)
	case alSym("ldur-h"), alSym("ldr-h"):
		return alCons(alSym("ldr-rh"), 1)
	case alSym("ldursh-x"), alSym("ldrsh-x"):
		return alCons(alSym("ldrsh-rx"), 1)
	case alSym("ldur-b"), alSym("ldr-b"):
		return alCons(alSym("ldr-rb"), 0)
	case alSym("ldursb-x"), alSym("ldrsb-x"):
		return alCons(alSym("ldrsb-rx"), 0)
	case alSym("ldur-d"), alSym("ldr-d"):
		return alCons(alSym("ldr-rd"), 3)
	case alSym("ldur-s"), alSym("ldr-s"):
		return alCons(alSym("ldr-rs"), 2)
	case alSym("ldur-q"), alSym("ldr-q"):
		return alCons(alSym("ldr-rq"), 4)
	default:
		return nil
	}
}

// Map an unscaled/scaled GPR or FP/SIMD store opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
func xaBeA64PeepStoreRxInfo(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stur-x"), alSym("str-x"):
		return alCons(alSym("str-rx"), 3)
	case alSym("stur-w"), alSym("str-w"):
		return alCons(alSym("str-rw"), 2)
	case alSym("stur-h"), alSym("str-h"):
		return alCons(alSym("str-rh"), 1)
	case alSym("stur-b"), alSym("str-b"):
		return alCons(alSym("str-rb"), 0)
	case alSym("stur-d"), alSym("str-d"):
		return alCons(alSym("str-rd"), 3)
	case alSym("stur-s"), alSym("str-s"):
		return alCons(alSym("str-rs"), 2)
	case alSym("stur-q"), alSym("str-q"):
		return alCons(alSym("str-rq"), 4)
	default:
		return nil
	}
}

// Return true when a register-offset load/store targets an FP/SIMD register (destination/value is not a GPR).
func xaBeA64PeepFpRxOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return true
	default:
		return nil
	}
}

// Map an AArch64 integer load opcode to its width/signedness kind symbol (`x`/`w`/`sw`/`h`/`sh`/`b`/`sb`), or nil.
func xaBeA64PeepLoadWk(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldur-x"):
		return alSym("x")
	case alSym("ldr-w"), alSym("ldur-w"):
		return alSym("w")
	case alSym("ldrsw-x"), alSym("ldursw-x"):
		return alSym("sw")
	case alSym("ldr-h"), alSym("ldur-h"):
		return alSym("h")
	case alSym("ldrsh-x"), alSym("ldursh-x"):
		return alSym("sh")
	case alSym("ldr-b"), alSym("ldur-b"):
		return alSym("b")
	case alSym("ldrsb-x"), alSym("ldursb-x"):
		return alSym("sb")
	default:
		return nil
	}
}

// Fold `add-i`/`sub-i rd, base, imm` into an immediately following load from `[rd + off]` into `rd`, or nil.
func xaBeA64PeepFoldAddLoad(ins any, ins1 any) any {
	op := alHead(ins)
	rd := nth(1, ins)
	base := nth(2, ins)
	imm := nth(3, ins)
	wk := xaBeA64PeepLoadWk(alHead(ins1))
	if ((wk == nil) ||
		(!(rd < 31)) ||
		(!(base < 31)) ||
		(!(alEqual(nth(1, ins1), rd))) ||
		(!(alEqual(nth(2, ins1), rd)))) {
		return nil
	} else {
		delta := func() any { if alEq(op, alSym("sub-i")) { return (0 - imm) }; return imm }()
		sum := (delta + nth(3, ins1))
		sc := xaBeA64WkScale(wk)
		if ((sum >= 0) && (sum <= alWrap((4095 * sc))) && (alMod(sum, sc) == 0)) {
			return []any{xaBeA64LdScaledOp(wk), rd, base, sum}
		} else if ((sum >= -256) && (sum <= 255)) {
			return []any{xaBeA64LdUnscaledOp(wk), rd, base, sum}
		} else {
			return nil
		}
	}
}

// Invert a conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`) to jump to `tgt`, or nil for unconditional `al`/`nv`.
func xaBeA64PeepInvertBr(ins any, tgt any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bcond"):
		cc := nth(1, ins)
		if (xaBeA64CcCode(cc) >= 14) {
			return nil
		} else {
			return []any{alSym("bcond"), xaBeA64InvertCc(cc), tgt}
		}
	case alSym("cbz"):
		return []any{alSym("cbnz"), nth(1, ins), tgt}
	case alSym("cbnz"):
		return []any{alSym("cbz"), nth(1, ins), tgt}
	case alSym("tbz"):
		return []any{alSym("tbnz"), nth(1, ins), nth(2, ins), tgt}
	case alSym("tbnz"):
		return []any{alSym("tbz"), nth(1, ins), nth(2, ins), tgt}
	default:
		return nil
	}
}

// Extract the target label of a conditional branch instruction, or nil.
func xaBeA64PeepBrTgt(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("bcond"), alSym("cbz"), alSym("cbnz"):
		return nth(2, ins)
	case alSym("tbz"), alSym("tbnz"):
		return nth(3, ins)
	default:
		return nil
	}
}

// Test whether `target-lbl` appears among consecutive leading `(lbl ...)` forms at the front of `xs`.
func xaBeA64PeepLeadingLblP(xs any, targetLbl any) any {
	if (xs == nil) {
		return nil
	} else if (!(alEq(alHead(alHead(xs)), alSym("lbl")))) {
		return nil
	} else if alEqual(nth(1, alHead(xs)), targetLbl) {
		return true
	} else {
		return xaBeA64PeepLeadingLblP(alTail(xs), targetLbl)
	}
}

// Test whether `ins` unconditionally overwrites all 64 bits of GPR `d` without reading `d`.
func xaBeA64PeepKillsGprP(ins any, d any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-ldr-w"), alSym("adr-ldr-h"), alSym("adr-ldr-b"), alSym("adrp-lbl"), alSym("adrp-add-lbl"), alSym("adrp-ldr-lbl"), alSym("cset"), alSym("mrs-cntvct"), alSym("mrs-tpidr"), alSym("mrs-ctr-el0"), alSym("mrs-sysreg"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return (nth(1, ins) == d)
	case alSym("mov-fp-sp"):
		return (d == 29)
	case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-w"), alSym("ldr-w"), alSym("ldursw-x"), alSym("ldrsw-x"), alSym("ldur-h"), alSym("ldr-h"), alSym("ldursh-x"), alSym("ldrsh-x"), alSym("ldur-b"), alSym("ldr-b"), alSym("ldursb-x"), alSym("ldrsb-x"):
		return ((nth(1, ins) == d) && (!(nth(2, ins) == d)))
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		return ((nth(1, ins) == d) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d)))
	case alSym("madd"), alSym("msub"):
		return ((nth(1, ins) == d) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d)) && (!(nth(4, ins) == d)))
	case alSym("ldp-off"), alSym("ldp-post"):
		return (((nth(1, ins) == d) || (nth(2, ins) == d)) && (!(nth(3, ins) == d)))
	case alSym("adr-str-x"), alSym("adr-str-w"), alSym("adr-str-h"), alSym("adr-str-b"), alSym("adrp-str-lbl"):
		return ((nth(2, ins) == d) && (!(nth(1, ins) == d)))
	default:
		return nil
	}
}

// Fold `(mov-rr d s)` directly into a following instruction that unconditionally overwrites all 64 bits of `d`.
func xaBeA64PeepFoldMovOp(d any, s any, ins1 any) any {
	op1 := alHead(ins1)
	__xar_case_k := op1
	switch __xar_case_k {
	case alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"):
		if ((nth(1, ins1) == d) && (nth(2, ins1) == d)) {
			return []any{op1, d, s}
		} else {
			return nil
		}
	case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("ror-i32"), alSym("ror-i64"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-w"), alSym("ldr-w"), alSym("ldursw-x"), alSym("ldrsw-x"), alSym("ldur-h"), alSym("ldr-h"), alSym("ldursh-x"), alSym("ldrsh-x"), alSym("ldur-b"), alSym("ldr-b"), alSym("ldursb-x"), alSym("ldrsb-x"):
		if ((nth(1, ins1) == d) && (nth(2, ins1) == d)) {
			return []any{op1, d, s, nth(3, ins1)}
		} else {
			return nil
		}
	case alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"):
		if ((nth(1, ins1) == d) && (nth(2, ins1) == d)) {
			return []any{op1, d, s, nth(3, ins1), nth(4, ins1)}
		} else {
			return nil
		}
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"):
		if ((nth(1, ins1) == d) && ((nth(2, ins1) == d) || (nth(3, ins1) == d))) {
			return xaBeLeafKeepDivTag(
				ins1,
				[]any{
					op1,
					d,
					func() any { if (nth(2, ins1) == d) { return s }; return nth(2, ins1) }(),
					func() any { if (nth(3, ins1) == d) { return s }; return nth(3, ins1) }(),
				},
			)
		} else {
			return nil
		}
	case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		if ((nth(1, ins1) == d) && ((nth(2, ins1) == d) || (nth(3, ins1) == d))) {
			return []any{
				op1,
				d,
				func() any { if (nth(2, ins1) == d) { return s }; return nth(2, ins1) }(),
				func() any { if (nth(3, ins1) == d) { return s }; return nth(3, ins1) }(),
				nth(4, ins1),
			}
		} else {
			return nil
		}
	case alSym("madd"), alSym("msub"):
		if ((nth(1, ins1) == d) && ((nth(2, ins1) == d) || (nth(3, ins1) == d) || (nth(4, ins1) == d))) {
			return []any{
				op1,
				d,
				func() any { if (nth(2, ins1) == d) { return s }; return nth(2, ins1) }(),
				func() any { if (nth(3, ins1) == d) { return s }; return nth(3, ins1) }(),
				func() any { if (nth(4, ins1) == d) { return s }; return nth(4, ins1) }(),
			}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Return true when straight-line instruction `ins` definitely does not read GPR `d`.
func xaBeA64PeepNotReadsGprP(ins any, d any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("movz"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-ldr-w"), alSym("adr-ldr-h"), alSym("adr-ldr-b"), alSym("adrp-lbl"), alSym("adrp-add-lbl"), alSym("adrp-ldr-lbl"), alSym("cset"), alSym("nop"), alSym("yield"), alSym("clrex"), alSym("dmb-ish"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-oshld"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("mrs-cntvct"), alSym("mrs-tpidr"), alSym("mrs-ctr-el0"), alSym("mrs-sysreg"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fmov-di"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-mov"), alSym("v-movi0"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-elt"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-rev32"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"):
		return true
	case alSym("mov-fp-sp"), alSym("sub-sp"), alSym("add-sp"):
		return (!(d == 31))
	case alSym("mov-sp-fp"):
		return (!(d == 29))
	case alSym("sub-sp-r"):
		return ((!(d == 31)) && (!(nth(1, ins) == d)))
	case alSym("movk"):
		return (!(nth(1, ins) == d))
	case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-w"), alSym("ldr-w"), alSym("ldursw-x"), alSym("ldrsw-x"), alSym("ldur-h"), alSym("ldr-h"), alSym("ldursh-x"), alSym("ldrsh-x"), alSym("ldur-b"), alSym("ldr-b"), alSym("ldursb-x"), alSym("ldrsb-x"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"):
		return (!(nth(2, ins) == d))
	case alSym("v-dup-gpr"):
		return (!(nth(3, ins) == d))
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
		return ((!(nth(2, ins) == d)) && (!(nth(3, ins) == d)))
	case alSym("madd"), alSym("msub"):
		return ((!(nth(2, ins) == d)) && (!(nth(3, ins) == d)) && (!(nth(4, ins) == d)))
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("adr-str-x"), alSym("adr-str-w"), alSym("adr-str-h"), alSym("adr-str-b"), alSym("adrp-str-lbl"):
		return (!(nth(1, ins) == d))
	case alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return ((!(nth(1, ins) == d)) && (!(nth(2, ins) == d)))
	case alSym("stur-x"), alSym("str-x"), alSym("stur-w"), alSym("str-w"), alSym("stur-h"), alSym("str-h"), alSym("stur-b"), alSym("str-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
		return ((!(nth(1, ins) == d)) && (!(nth(2, ins) == d)))
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
		return ((!(nth(1, ins) == d)) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d)))
	case alSym("ldur-d"), alSym("ldr-d"), alSym("ldur-s"), alSym("ldr-s"), alSym("ldur-q"), alSym("ldr-q"), alSym("stur-d"), alSym("str-d"), alSym("stur-s"), alSym("str-s"), alSym("stur-q"), alSym("str-q"):
		return (!(nth(2, ins) == d))
	case alSym("stp-off"), alSym("stp-pre"):
		return ((!(nth(1, ins) == d)) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d)))
	case alSym("ldp-off"), alSym("ldp-post"), alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"):
		return (!(nth(3, ins) == d))
	default:
		return nil
	}
}

// Prove GPR `d` is dead before being read within `fuel` steps (overwritten, or caller-saved temp x12..x17 reaching bl/ret/tail-b).
func xaBeA64PeepGprDeadInP(xs any, d any, fuel any) any {
	tmpP := ((d >= 12) && (d <= 17))
	if (xs == nil) {
		return ((d == 16) || (d == 17))
	} else if (fuel <= 0) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepKillsGprP(ins, d)) {
			return true
		} else if (alTruthy(tmpP) &&
			(alEq(op, alSym("bl")) ||
				alEq(op, alSym("ret")) ||
				(alEq(op, alSym("b")) && (!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))))))) {
			return true
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, d)) {
			return xaBeA64PeepGprDeadInP(alTail(xs), d, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Fold `(mov-rr d s)` on scratch `x16`/`x17` into a following load/store mentioning `d` when `d` is proven dead.
func xaBeA64PeepFoldMovMem(d any, s any, ins1 any, rest any) any {
	if (!((d == 16) || (d == 17))) {
		return nil
	} else {
		op1 := alHead(ins1)
		__xar_case_k := op1
		switch __xar_case_k {
		case alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-w"), alSym("ldr-w"), alSym("ldursw-x"), alSym("ldrsw-x"), alSym("ldur-h"), alSym("ldr-h"), alSym("ldursh-x"), alSym("ldrsh-x"), alSym("ldur-b"), alSym("ldr-b"), alSym("ldursb-x"), alSym("ldrsb-x"), alSym("ldur-d"), alSym("ldr-d"), alSym("ldur-s"), alSym("ldr-s"), alSym("ldur-q"), alSym("ldr-q"), alSym("stur-d"), alSym("str-d"), alSym("stur-s"), alSym("str-s"), alSym("stur-q"), alSym("str-q"):
			if (alEqual(nth(2, ins1), d) && alTruthy(xaBeA64PeepGprDeadInP(rest, d, 4))) {
				return []any{op1, nth(1, ins1), s, nth(3, ins1)}
			} else {
				return nil
			}
		case alSym("stur-x"), alSym("str-x"), alSym("stur-w"), alSym("str-w"), alSym("stur-h"), alSym("str-h"), alSym("stur-b"), alSym("str-b"):
			if ((alEqual(nth(1, ins1), d) || alEqual(nth(2, ins1), d)) &&
				alTruthy(xaBeA64PeepGprDeadInP(rest, d, 4))) {
				return []any{
					op1,
					func() any { if alEqual(nth(1, ins1), d) { return s }; return nth(1, ins1) }(),
					func() any { if alEqual(nth(2, ins1), d) { return s }; return nth(2, ins1) }(),
					nth(3, ins1),
				}
			} else {
				return nil
			}
		default:
			return nil
		}
	}
}

// Retarget a 3-address GPR-defining instruction directly to `rd2` when followed by `mov-rr rd2 rd; <kills rd>`.
func xaBeA64PeepTryRetarget(ins any, r1 any) any {
	if (!(pairp(r1) && alEq(alHead(alHead(r1)), alSym("mov-rr")) && pairp(alTail(r1)))) {
		return nil
	} else {
		rd := nth(1, ins)
		mv := alHead(r1)
		rd2 := nth(1, mv)
		ms := nth(2, mv)
		if ((rd < 31) &&
			(!(rd == 29)) &&
			alEqual(ms, rd) &&
			(rd2 < 31) &&
			(!(rd2 == 29)) &&
			(!(rd2 == rd)) &&
			(!(alTruthy(xaBeA64InListP(
					alHead(ins),
					[]any{alSym("ldr-x"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-b")},
				)) &&
				alEqual(nth(2, ins), 29) &&
				numberp(nth(3, ins)) &&
				(nth(3, ins) >= 16))) &&
			alTruthy(xaBeA64PeepKillsGprP(alHead(alTail(r1)), rd))) {
			return alCons(alHead(ins), alCons(rd2, alTail(alTail(ins))))
		} else {
			return nil
		}
	}
}

// True when `ins` unconditionally overwrites scalar FP register `d` without reading it.
func xaBeA64PeepKillsFprP(ins any, d any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fmov-di"), alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"):
		return alEqual(nth(1, ins), d)
	case alSym("fmov-dd"), alSym("fmov-ss"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fsqrt-s"), alSym("fcvt-ds"), alSym("fcvt-sd"):
		return (alEqual(nth(1, ins), d) && (!(alEqual(nth(2, ins), d))))
	case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"):
		return (alEqual(nth(1, ins), d) && (!(alEqual(nth(2, ins), d))) && (!(alEqual(nth(3, ins), d))))
	case alSym("fmadd-d"), alSym("fmsub-d"), alSym("fmadd-s"), alSym("fmsub-s"):
		return (alEqual(nth(1, ins), d) &&
			(!(alEqual(nth(2, ins), d))) &&
			(!(alEqual(nth(3, ins), d))) &&
			(!(alEqual(nth(4, ins), d))))
	default:
		return nil
	}
}

// Retarget pure FP producer `(fop rd ...)` directly into `rd2` when followed by `(fmov-dd/ss rd2 rd)` and `rd` is immediately killed.
func xaBeA64PeepTryFpRetarget(ins any, r1 any) any {
	if (!(pairp(r1) && pairp(alTail(r1)))) {
		return nil
	} else {
		op := alHead(ins)
		mv := alHead(r1)
		mop := alHead(mv)
		isD := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcvt-ds"):
				return true
			default:
				return nil
			}
		}()
		isS := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcvt-sd"):
				return true
			default:
				return nil
			}
		}()
		okMv := alOr(
			alAnd(isD, func() any { return alEq(mop, alSym("fmov-dd")) }),
			func() any {
				return alAnd(isS, func() any { return alEq(mop, alSym("fmov-ss")) })
			},
		)
		if (!alTruthy(okMv)) {
			return nil
		} else {
			rd := nth(1, ins)
			rd2 := nth(1, mv)
			ms := nth(2, mv)
			if (alEqual(ms, rd) &&
				(!(alEqual(rd2, rd))) &&
				alTruthy(xaBeA64PeepKillsFprP(alHead(alTail(r1)), rd))) {
				return alCons(op, alCons(rd2, alTail(alTail(ins))))
			} else {
				return nil
			}
		}
	}
}

// Fold two consecutive `add-i`/`sub-i` instructions writing GPR `d < 29` when their combined delta fits in `[-4095, 4095]`.
func xaBeA64PeepFoldAddAdd(ins any, ins1 any) any {
	op2 := alHead(ins1)
	if (!(alEq(op2, alSym("add-i")) || alEq(op2, alSym("sub-i")))) {
		return nil
	} else {
		d := nth(1, ins)
		base := nth(2, ins)
		if ((!(d < 29)) ||
			(!(base < 29)) ||
			(!(alEqual(nth(1, ins1), d))) ||
			(!(alEqual(nth(2, ins1), d)))) {
			return nil
		} else {
			d1 := func() any { if alEq(alHead(ins), alSym("sub-i")) { return alWrap((0 - nth(3, ins))) }; return nth(3, ins) }()
			d2 := func() any { if alEq(op2, alSym("sub-i")) { return alWrap((0 - nth(3, ins1))) }; return nth(3, ins1) }()
			tot := alWrap((d1 + d2))
			if (tot == 0) {
				if (d == base) {
					return alSym("nop")
				} else {
					return []any{alSym("mov-rr"), d, base}
				}
			} else if ((tot > 0) && (tot <= 4095)) {
				return []any{alSym("add-i"), d, base, tot}
			} else if ((tot < 0) && (tot >= -4095)) {
				return []any{alSym("sub-i"), d, base, alWrap((0 - tot))}
			} else {
				return nil
			}
		}
	}
}

// Fold `(mul d rn rm)` + `(add-r/sub-r xd ...)` into single-instruction `madd`/`msub` when `d` is overwritten or dead in `rest`.
func xaBeA64PeepFoldMulAddEx(ins any, ins1 any, rest any) any {
	d := nth(1, ins)
	op1 := alHead(ins1)
	if ((!(d < 31)) || (d == 29) || (!(alEq(op1, alSym("add-r")) || alEq(op1, alSym("sub-r"))))) {
		return nil
	} else {
		xd := nth(1, ins1)
		a := nth(2, ins1)
		b := nth(3, ins1)
		if ((!(xd < 31)) ||
			(xd == 29) ||
			(!(alEqual(xd, d) || alTruthy(xaBeA64PeepGprDeadInP(rest, d, 16))))) {
			return nil
		} else if alEq(op1, alSym("add-r")) {
			if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
				return []any{alSym("madd"), xd, nth(2, ins), nth(3, ins), b}
			} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
				return []any{alSym("madd"), xd, nth(2, ins), nth(3, ins), a}
			} else {
				return nil
			}
		} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
			return []any{alSym("msub"), xd, nth(2, ins), nth(3, ins), a}
		} else {
			return nil
		}
	}
}

// Map unshifted 3-reg ALU/logical op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
func xaBeA64PeepShOp(op1 any, sk any) any {
	__xar_case_k := op1
	switch __xar_case_k {
	case alSym("add-r"):
		__xar_case_k_2 := sk
		switch __xar_case_k_2 {
		case alSym("lsl"):
			return alSym("add-r-lsl")
		case alSym("lsr"):
			return alSym("add-r-lsr")
		default:
			return alSym("add-r-asr")
		}
	case alSym("sub-r"):
		__xar_case_k_2 := sk
		switch __xar_case_k_2 {
		case alSym("lsl"):
			return alSym("sub-r-lsl")
		case alSym("lsr"):
			return alSym("sub-r-lsr")
		default:
			return alSym("sub-r-asr")
		}
	case alSym("and-r"):
		__xar_case_k_2 := sk
		switch __xar_case_k_2 {
		case alSym("lsl"):
			return alSym("and-r-lsl")
		case alSym("lsr"):
			return alSym("and-r-lsr")
		default:
			return alSym("and-r-asr")
		}
	case alSym("orr-r"):
		__xar_case_k_2 := sk
		switch __xar_case_k_2 {
		case alSym("lsl"):
			return alSym("orr-r-lsl")
		case alSym("lsr"):
			return alSym("orr-r-lsr")
		default:
			return alSym("orr-r-asr")
		}
	case alSym("eor-r"):
		__xar_case_k_2 := sk
		switch __xar_case_k_2 {
		case alSym("lsl"):
			return alSym("eor-r-lsl")
		case alSym("lsr"):
			return alSym("eor-r-lsr")
		default:
			return alSym("eor-r-asr")
		}
	default:
		return nil
	}
}

// Map unshifted 2-reg compare/test op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
func xaBeA64PeepShCmpOp(op1 any, sk any) any {
	__xar_case_k := op1
	switch __xar_case_k {
	case alSym("cmp-r"):
		__xar_case_k_2 := sk
		switch __xar_case_k_2 {
		case alSym("lsl"):
			return alSym("cmp-r-lsl")
		case alSym("lsr"):
			return alSym("cmp-r-lsr")
		default:
			return alSym("cmp-r-asr")
		}
	case alSym("tst-r"):
		__xar_case_k_2 := sk
		switch __xar_case_k_2 {
		case alSym("lsl"):
			return alSym("tst-r-lsl")
		case alSym("lsr"):
			return alSym("tst-r-lsr")
		default:
			return alSym("tst-r-asr")
		}
	default:
		return nil
	}
}

// Core shift + ALU/compare fusion when `d-dead-p` proves the shifted temp `d` is dead after `ins1` (or overwritten).
func xaBeA64PeepFoldShiftAluCore(ins any, ins1 any, dDeadP any) any {
	op0 := alHead(ins)
	d := nth(1, ins)
	rn := nth(2, ins)
	immr := nth(3, ins)
	imms := nth(4, ins)
	op1 := alHead(ins1)
	shInfo := func() any {
		if (alEq(op0, alSym("ubfm")) && (imms == 63)) {
			return alCons(alSym("lsr"), immr)
		} else if (alEq(op0, alSym("sbfm")) && (imms == 63)) {
			return alCons(alSym("asr"), immr)
		} else if (alEq(op0, alSym("ubfm")) && (immr >= 1) && (imms == alWrap((immr - 1)))) {
			return alCons(alSym("lsl"), alWrap((64 - immr)))
		} else {
			return nil
		}
	}()
	if ((shInfo == nil) || (!(d < 31)) || (d == 29) || (!(rn < 31))) {
		return nil
	} else {
		mop := xaBeA64PeepShOp(op1, alHead(shInfo))
		if (!(mop == nil)) {
			xd := nth(1, ins1)
			a := nth(2, ins1)
			b := nth(3, ins1)
			if ((xd < 31) && (!(xd == 29)) && (alEqual(xd, d) || alTruthy(dDeadP))) {
				if (alEq(op1, alSym("sub-r")) &&
					alEq(alHead(shInfo), alSym("lsl")) &&
					(alTail(shInfo) == 2) &&
					alEqual(a, d) &&
					alEqual(b, rn) &&
					(!(alEqual(d, rn)))) {
					return []any{alSym("add-r-lsl"), xd, rn, rn, 1}
				} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
					return []any{mop, xd, a, rn, alTail(shInfo)}
				} else if ((!(alEq(op1, alSym("sub-r")))) && alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
					return []any{mop, xd, b, rn, alTail(shInfo)}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			cop := xaBeA64PeepShCmpOp(op1, alHead(shInfo))
			if ((!(cop == nil)) && alTruthy(dDeadP)) {
				a := nth(1, ins1)
				b := nth(2, ins1)
				if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
					return []any{cop, a, rn, alTail(shInfo)}
				} else if (alEq(op1, alSym("tst-r")) && alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
					return []any{cop, b, rn, alTail(shInfo)}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Fold constant shift (`ubfm`/`sbfm`) + 3-reg ALU/logical or `cmp-r`/`tst-r` into one shifted-register instruction
// when the shifted temp `d` is overwritten by `ins1` or proven dead in `rest`, respecting SP/XZR operand rules.
func xaBeA64PeepFoldShiftAluEx(ins any, ins1 any, rest any) any {
	d := nth(1, ins)
	op1 := alHead(ins1)
	ov := ((!(alEq(op1, alSym("cmp-r")))) && (!(alEq(op1, alSym("tst-r")))) && alEqual(nth(1, ins1), d))
	deadP := alOr(
		ov,
		func() any {
			return alAnd((d < 31), func() any { return xaBeA64PeepGprDeadInP(rest, d, 16) })
		},
	)
	if alTruthy(deadP) {
		return xaBeA64PeepFoldShiftAluCore(ins, ins1, deadP)
	} else {
		return nil
	}
}

// Tail-recursive filter removing extension-knowledge entries for register `r`.
func xaBeA64PeepAlDelExtLoop(r any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		if (alHead(p) == r) {
			return xaBeA64PeepAlDelExtLoop(r, alTail(al), acc)
		} else {
			return xaBeA64PeepAlDelExtLoop(r, alTail(al), alCons(p, acc))
		}
	}
}

// Remove any extension-knowledge entry for register `r` from `ext-m` (zero-alloc when absent).
func xaBeA64PeepAlDelExt(r any, al any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeX64PeepAlHasSlotOffP(r, al))))) {
		return al
	} else {
		return xaBeA64PeepAlDelExtLoop(r, al, acc)
	}
}

// Return known sign/zero-extension tag for `(movz _ imm hw)` when `hw = 0`, or nil.
func xaBeA64PeepMovzExt(imm any, hw any) any {
	if (!(hw == 0)) {
		return nil
	} else if (imm <= 1) {
		return alCons(alSym("zext"), 0)
	} else if (imm <= 127) {
		return alCons(alSym("zext"), 6)
	} else if (imm <= 255) {
		return alCons(alSym("zext"), 7)
	} else if (imm <= 32767) {
		return alCons(alSym("zext"), 14)
	} else {
		return alCons(alSym("zext"), 15)
	}
}

// Return known sign-extension tag for `(movn _ imm hw)` when `hw = 0`, or nil.
func xaBeA64PeepMovnExt(imm any, hw any) any {
	if (!(hw == 0)) {
		return nil
	} else if (imm <= 127) {
		return alCons(alSym("sext"), 7)
	} else if (imm <= 32767) {
		return alCons(alSym("sext"), 15)
	} else {
		return alCons(alSym("sext"), 31)
	}
}

// Resolve a read GPR operand through `copy-m`, substituting an active canonical source `0..28` without extending scratch
// lifetimes or rewriting the closure-environment register `x9` away from its inline `call.clo` tag/arity guard.
func xaBeA64PeepCpReg(r any, copyM any) any {
	if ((copyM == nil) || (!(r < 31)) || (r == 29) || (r == 9)) {
		return r
	} else {
		s := xaAirRaAlistGetInt(r, copyM)
		if ((!(s == nil)) &&
			(s >= 0) &&
			(s <= 28) &&
			((r == 16) || (r == 17) || ((!(s == 16)) && (!(s == 17))))) {
			return s
		} else {
			return r
		}
	}
}

// Forward-propagate active register copies from `copy-m` into read-only GPR operands of `ins`, preserving stored value
// registers of frame stores (through `x29`, `x17` far-frame addresses, or any `fpd` x29-derived base) so cold-safepoint
// save/reload plans keep exact register identity.
func xaBeA64PeepCopyPropFpd(ins any, copyM any, fpd any) any {
	if (copyM == nil) {
		return ins
	} else {
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("mov-rr"):
			s := nth(2, ins)
			ns := xaBeA64PeepCpReg(s, copyM)
			if (ns == s) {
				return ins
			} else {
				return []any{alSym("mov-rr"), nth(1, ins), ns}
			}
		case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("cbz"), alSym("cbnz"):
			a := nth(1, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			if (na == a) {
				return ins
			} else {
				return []any{op, na, nth(2, ins)}
			}
		case alSym("ccmp-i"):
			a := nth(1, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			if (na == a) {
				return ins
			} else {
				return []any{alSym("ccmp-i"), na, nth(2, ins), nth(3, ins), nth(4, ins)}
			}
		case alSym("tst-bm"), alSym("tst-bm0"), alSym("tbz"), alSym("tbnz"):
			a := nth(1, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			if (na == a) {
				return ins
			} else {
				return []any{op, na, nth(2, ins), nth(3, ins)}
			}
		case alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("tst-r"):
			a := nth(1, ins)
			b := nth(2, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			nb := xaBeA64PeepCpReg(b, copyM)
			if ((na == a) && (nb == b)) {
				return ins
			} else {
				return []any{op, na, nb}
			}
		case alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
			a := nth(1, ins)
			b := nth(2, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			nb := xaBeA64PeepCpReg(b, copyM)
			if ((na == a) && (nb == b)) {
				return ins
			} else {
				return []any{op, na, nb, nth(3, ins)}
			}
		case alSym("cmp-sp"):
			b := nth(2, ins)
			nb := xaBeA64PeepCpReg(b, copyM)
			if (nb == b) {
				return ins
			} else {
				return []any{alSym("cmp-sp"), nth(1, ins), nb}
			}
		case alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
			a := nth(2, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			if (na == a) {
				return ins
			} else {
				return []any{op, nth(1, ins), na}
			}
		case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("ror-i32"), alSym("ror-i64"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-w"), alSym("ldr-w"), alSym("ldursw-x"), alSym("ldrsw-x"), alSym("ldur-h"), alSym("ldr-h"), alSym("ldursh-x"), alSym("ldrsh-x"), alSym("ldur-b"), alSym("ldr-b"), alSym("ldursb-x"), alSym("ldrsb-x"), alSym("ldur-d"), alSym("ldr-d"), alSym("ldur-s"), alSym("ldr-s"), alSym("ldur-q"), alSym("ldr-q"), alSym("stur-d"), alSym("str-d"), alSym("stur-s"), alSym("str-s"), alSym("stur-q"), alSym("str-q"):
			a := nth(2, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			if (na == a) {
				return ins
			} else {
				return []any{op, nth(1, ins), na, nth(3, ins)}
			}
		case alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"):
			a := nth(2, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			if (na == a) {
				return ins
			} else {
				return []any{op, nth(1, ins), na, nth(3, ins), nth(4, ins)}
			}
		case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"):
			a := nth(2, ins)
			b := nth(3, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			nb := xaBeA64PeepCpReg(b, copyM)
			if ((na == a) && (nb == b)) {
				return ins
			} else {
				return xaBeLeafKeepDivTag(ins, []any{op, nth(1, ins), na, nb})
			}
		case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
			a := nth(2, ins)
			b := nth(3, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			nb := xaBeA64PeepCpReg(b, copyM)
			if ((na == a) && (nb == b)) {
				return ins
			} else {
				return []any{op, nth(1, ins), na, nb, nth(4, ins)}
			}
		case alSym("madd"), alSym("msub"):
			a := nth(2, ins)
			b := nth(3, ins)
			c := nth(4, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			nb := xaBeA64PeepCpReg(b, copyM)
			nc := xaBeA64PeepCpReg(c, copyM)
			if ((na == a) && (nb == b) && (nc == c)) {
				return ins
			} else {
				return []any{op, nth(1, ins), na, nb, nc}
			}
		case alSym("stur-x"), alSym("str-x"), alSym("stur-w"), alSym("str-w"), alSym("stur-h"), alSym("str-h"), alSym("stur-b"), alSym("str-b"):
			a := nth(1, ins)
			b := nth(2, ins)
			fpBase := alOr(xaBeA64PeepFpdSrcP(b, fpd), func() any { return (b == 17) })
			na := func() any { if (alTruthy(fpBase) && (!(a == 17))) { return a }; return xaBeA64PeepCpReg(a, copyM) }()
			nb := xaBeA64PeepCpReg(b, copyM)
			if ((na == a) && (nb == b)) {
				return ins
			} else {
				return []any{op, na, nb, nth(3, ins)}
			}
		case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
			a := nth(1, ins)
			b := nth(2, ins)
			c := nth(3, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			nb := xaBeA64PeepCpReg(b, copyM)
			nc := xaBeA64PeepCpReg(c, copyM)
			if ((na == a) && (nb == b) && (nc == c)) {
				return ins
			} else {
				return []any{op, na, nb, nc, nth(4, ins)}
			}
		case alSym("adr-str-x"):
			a := nth(1, ins)
			rd := nth(2, ins)
			na := xaBeA64PeepCpReg(a, copyM)
			if ((na == a) || (na == rd)) {
				return ins
			} else {
				return []any{alSym("adr-str-x"), na, rd, nth(3, ins)}
			}
		case alSym("stp-off"):
			a := nth(1, ins)
			b := nth(2, ins)
			c := nth(3, ins)
			fpBase := alOr(xaBeA64PeepFpdSrcP(c, fpd), func() any { return (c == 17) })
			na := func() any { if (alTruthy(fpBase) && (!(a == 17))) { return a }; return xaBeA64PeepCpReg(a, copyM) }()
			nb := func() any { if (alTruthy(fpBase) && (!(b == 17))) { return b }; return xaBeA64PeepCpReg(b, copyM) }()
			nc := xaBeA64PeepCpReg(c, copyM)
			if ((na == a) && (nb == b) && (nc == c)) {
				return ins
			} else {
				return []any{alSym("stp-off"), na, nb, nc, nth(4, ins)}
			}
		case alSym("ldp-off"), alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"):
			c := nth(3, ins)
			nc := xaBeA64PeepCpReg(c, copyM)
			if (nc == c) {
				return ins
			} else {
				return []any{op, nth(1, ins), nth(2, ins), nc, nth(4, ins)}
			}
		default:
			return ins
		}
	}
}

// Join two `ext-m` extension tags `(sext|zext . top-bit)` for both arms of `csel`, or nil if unknown.
func xaBeA64PeepJoinExt(ea any, eb any) any {
	if ((ea == nil) || (eb == nil)) {
		return nil
	} else {
		ka := alHead(ea)
		ba := alTail(ea)
		kb := alHead(eb)
		bb := alTail(eb)
		if (alEq(ka, alSym("zext")) && alEq(kb, alSym("zext"))) {
			return alCons(alSym("zext"), func() any { if (ba >= bb) { return ba }; return bb }())
		} else if (alEq(ka, alSym("sext")) && alEq(kb, alSym("sext"))) {
			return alCons(alSym("sext"), func() any { if (ba >= bb) { return ba }; return bb }())
		} else {
			bz := func() any { if alEq(ka, alSym("zext")) { return ba }; return bb }()
			bs := func() any { if alEq(ka, alSym("sext")) { return ba }; return bb }()
			b1 := alWrap((bz + 1))
			if (b1 <= 63) {
				return alCons(alSym("sext"), func() any { if (b1 >= bs) { return b1 }; return bs }())
			} else {
				return nil
			}
		}
	}
}

// Look up extension tag for GPR `r` (treating `xzr=31` as `(zext . 0)`).
func xaBeA64PeepRegExt(r any, extM any) any {
	if (r == 31) {
		return alCons(alSym("zext"), 0)
	} else if (extM == nil) {
		return nil
	} else {
		return xaAirRaAlistGetInt(r, extM)
	}
}

// Return the known sign/zero-extension tag `(sext|zext . top-bit)` produced by a single-GPR-def opcode, or nil.
func xaBeA64PeepOpExt(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-smov-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldrsb-rx"):
		return alCons(alSym("sext"), 7)
	case alSym("v-smov-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldrsh-rx"):
		return alCons(alSym("sext"), 15)
	case alSym("v-smov-s"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldrsw-rx"):
		return alCons(alSym("sext"), 31)
	case alSym("v-umov-b"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-rb"):
		return alCons(alSym("zext"), 7)
	case alSym("v-umov-h"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rh"):
		return alCons(alSym("zext"), 15)
	case alSym("v-umov-s"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-rw"), alSym("udiv32"):
		return alCons(alSym("zext"), 31)
	case alSym("clz"):
		return alCons(alSym("zext"), 6)
	case alSym("cset"):
		return alCons(alSym("zext"), 0)
	default:
		return nil
	}
}

// Return true when `ext-entry` proves `(sbfm/ubfm _ rn 0 imms)` is a no-op (`sxt-p` selects sign- vs zero-extension).
func xaBeA64PeepExtRedundantP(extEntry any, sxtP any, imms any) any {
	if (extEntry == nil) {
		return nil
	} else {
		ek := alHead(extEntry)
		eb := alTail(extEntry)
		if alTruthy(sxtP) {
			return ((alEq(ek, alSym("sext")) && (eb <= imms)) || (alEq(ek, alSym("zext")) && (eb < imms)))
		} else {
			return (alEq(ek, alSym("zext")) && (eb <= imms))
		}
	}
}

// Extract `(kind is-ld rt rn off sz)` for a single 64-bit GPR, 64-bit FP, or 128-bit SIMD load/store, else nil.
func xaBeA64PeepMemInfo(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldur-x"):
		return []any{alSym("x"), true, nth(1, ins), nth(2, ins), nth(3, ins), 8}
	case alSym("str-x"), alSym("stur-x"):
		return []any{alSym("x"), nil, nth(1, ins), nth(2, ins), nth(3, ins), 8}
	case alSym("ldr-d"), alSym("ldur-d"):
		return []any{alSym("d"), true, nth(1, ins), nth(2, ins), nth(3, ins), 8}
	case alSym("str-d"), alSym("stur-d"):
		return []any{alSym("d"), nil, nth(1, ins), nth(2, ins), nth(3, ins), 8}
	case alSym("ldr-q"), alSym("ldur-q"):
		return []any{alSym("q"), true, nth(1, ins), nth(2, ins), nth(3, ins), 16}
	case alSym("str-q"), alSym("stur-q"):
		return []any{alSym("q"), nil, nth(1, ins), nth(2, ins), nth(3, ins), 16}
	default:
		return nil
	}
}

// Attempt to merge two adjacent loads or two adjacent stores into one `ldp-*`/`stp-*` pair instruction, or nil.
func xaBeA64PeepTryPairLdst(ins0 any, ins1 any) any {
	m0 := xaBeA64PeepMemInfo(ins0)
	if (m0 == nil) {
		return nil
	} else {
		m1 := xaBeA64PeepMemInfo(ins1)
		if (m1 == nil) {
			return nil
		} else {
			k0 := nth(0, m0)
			ld0 := nth(1, m0)
			rt0 := nth(2, m0)
			rn0 := nth(3, m0)
			o0 := nth(4, m0)
			sz := nth(5, m0)
			k1 := nth(0, m1)
			ld1 := nth(1, m1)
			rt1 := nth(2, m1)
			rn1 := nth(3, m1)
			o1 := nth(4, m1)
			if (!(alEq(k0, k1) && alEq(ld0, ld1) && (rn0 == rn1))) {
				return nil
			} else {
				fwd := (o1 == alWrap((o0 + sz)))
				rev := ((!alTruthy(fwd)) && (o0 == alWrap((o1 + sz))))
				if (!(alTruthy(fwd) || alTruthy(rev))) {
					return nil
				} else {
					lo := func() any { if alTruthy(fwd) { return o0 }; return o1 }()
					rlo := func() any { if alTruthy(fwd) { return rt0 }; return rt1 }()
					rhi := func() any { if alTruthy(fwd) { return rt1 }; return rt0 }()
					okAlign := (alMod(lo, sz) == 0)
					q := func() any { if alTruthy(okAlign) { return alDiv(lo, sz) }; return 999 }()
					okRange := alAnd(
						okAlign,
						func() any {
							return alAnd(
								(q >= -64),
								func() any {
									return alAnd(
										(q <= 63),
										func() any {
											return alOr(ld0, func() any { return ((!(rn0 == 28)) || (lo >= 232)) })
										},
									)
								},
							)
						},
					)
					okRegs := func() any {
						if alTruthy(ld0) {
							return ((!(rt0 == rt1)) &&
								((!(alEq(k0, alSym("x")))) || ((rt0 < 31) && (rt1 < 31) && (!(rt0 == rn0)))))
						} else {
							return true
						}
					}()
					if (alTruthy(okRange) && alTruthy(okRegs)) {
						pop := func() any {
							__xar_case_k := k0
							switch __xar_case_k {
							case alSym("x"):
								if alTruthy(ld0) {
									return alSym("ldp-off")
								} else {
									return alSym("stp-off")
								}
							case alSym("d"):
								if alTruthy(ld0) {
									return alSym("ldp-d-off")
								} else {
									return alSym("stp-d-off")
								}
							default:
								if alTruthy(ld0) {
									return alSym("ldp-q-off")
								} else {
									return alSym("stp-q-off")
								}
							}
						}()
						return []any{pop, rlo, rhi, rn0, q}
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Check whether `mid` is a pure GPR-only non-branch non-flag non-memory instruction safe to slide across a load/store.
func xaBeA64PeepPureRegMidP(mid any) any {
	op := alHead(mid)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mov-rr"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("mul"), alSym("madd"), alSym("msub"), alSym("neg-r"), alSym("mvn-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("adr-lbl"), alSym("adr-lbl-add"):
		return ((nth(1, mid) < 31) && (!(nth(1, mid) == 29)))
	default:
		return nil
	}
}

// Check whether pure register op `mid` reads GPR `r`.
func xaBeA64PeepMidReadsP(mid any, r any) any {
	op := alHead(mid)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"):
		return nil
	case alSym("movk"):
		return alEqual(nth(1, mid), r)
	case alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("neg-r"), alSym("mvn-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"):
		return alEqual(nth(2, mid), r)
	case alSym("madd"), alSym("msub"):
		return (alEqual(nth(2, mid), r) || alEqual(nth(3, mid), r) || alEqual(nth(4, mid), r))
	default:
		return (alEqual(nth(2, mid), r) || alEqual(nth(3, mid), r))
	}
}

// A pure register instruction can cross a load/store only if it preserves the base and transferred value.
// local
func xaBeA64PeepMemCrossP(mem any, mid any) any {
	d := alHead(alTail(mid))
	r := nth(2, mem)
	return ((!(alEqual(d, nth(3, mem)))) &&
		((!(alEq(alHead(mem), alSym("x")))) ||
			((!(alEqual(d, r))) &&
				((!(alTruthy(nth(1, mem)))) || (!(alTruthy(xaBeA64PeepMidReadsP(mid, r))))))))
}

// Describe an `x29`-based private frame load/store as `(is-ld off width r1 r2 rcls)`, or nil for other ops.
// local
func xaBeA64PeepFpMidInfo(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldur-x"):
		if alEqual(nth(2, ins), 29) {
			return []any{true, nth(3, ins), 8, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("str-x"), alSym("stur-x"):
		if alEqual(nth(2, ins), 29) {
			return []any{nil, nth(3, ins), 8, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"):
		if alEqual(nth(2, ins), 29) {
			return []any{true, nth(3, ins), 4, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("str-w"), alSym("stur-w"):
		if alEqual(nth(2, ins), 29) {
			return []any{nil, nth(3, ins), 4, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"):
		if alEqual(nth(2, ins), 29) {
			return []any{true, nth(3, ins), 2, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("str-h"), alSym("stur-h"):
		if alEqual(nth(2, ins), 29) {
			return []any{nil, nth(3, ins), 2, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"):
		if alEqual(nth(2, ins), 29) {
			return []any{true, nth(3, ins), 1, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("str-b"), alSym("stur-b"):
		if alEqual(nth(2, ins), 29) {
			return []any{nil, nth(3, ins), 1, nth(1, ins), -1, alSym("x")}
		} else {
			return nil
		}
	case alSym("ldr-d"), alSym("ldur-d"):
		if alEqual(nth(2, ins), 29) {
			return []any{true, nth(3, ins), 8, nth(1, ins), -1, alSym("f")}
		} else {
			return nil
		}
	case alSym("str-d"), alSym("stur-d"):
		if alEqual(nth(2, ins), 29) {
			return []any{nil, nth(3, ins), 8, nth(1, ins), -1, alSym("f")}
		} else {
			return nil
		}
	case alSym("ldr-s"), alSym("ldur-s"):
		if alEqual(nth(2, ins), 29) {
			return []any{true, nth(3, ins), 4, nth(1, ins), -1, alSym("f")}
		} else {
			return nil
		}
	case alSym("str-s"), alSym("stur-s"):
		if alEqual(nth(2, ins), 29) {
			return []any{nil, nth(3, ins), 4, nth(1, ins), -1, alSym("f")}
		} else {
			return nil
		}
	case alSym("ldr-q"), alSym("ldur-q"):
		if alEqual(nth(2, ins), 29) {
			return []any{true, nth(3, ins), 16, nth(1, ins), -1, alSym("f")}
		} else {
			return nil
		}
	case alSym("str-q"), alSym("stur-q"):
		if alEqual(nth(2, ins), 29) {
			return []any{nil, nth(3, ins), 16, nth(1, ins), -1, alSym("f")}
		} else {
			return nil
		}
	case alSym("ldp-off"):
		if alEqual(nth(3, ins), 29) {
			return []any{true, alWrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), alSym("x")}
		} else {
			return nil
		}
	case alSym("stp-off"):
		if alEqual(nth(3, ins), 29) {
			return []any{nil, alWrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), alSym("x")}
		} else {
			return nil
		}
	case alSym("ldp-d-off"):
		if alEqual(nth(3, ins), 29) {
			return []any{true, alWrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), alSym("f")}
		} else {
			return nil
		}
	case alSym("stp-d-off"):
		if alEqual(nth(3, ins), 29) {
			return []any{nil, alWrap((nth(4, ins) * 8)), 16, nth(1, ins), nth(2, ins), alSym("f")}
		} else {
			return nil
		}
	case alSym("ldp-q-off"):
		if alEqual(nth(3, ins), 29) {
			return []any{true, alWrap((nth(4, ins) * 16)), 32, nth(1, ins), nth(2, ins), alSym("f")}
		} else {
			return nil
		}
	case alSym("stp-q-off"):
		if alEqual(nth(3, ins), 29) {
			return []any{nil, alWrap((nth(4, ins) * 16)), 32, nth(1, ins), nth(2, ins), alSym("f")}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// True when `mid` is safe to slide across a load/store in `mem` (either a pure reg op or a strictly disjoint `[x29]` access).
// local
func xaBeA64PeepMidCanCrossP(mem any, mid any) any {
	if alTruthy(xaBeA64PeepPureRegMidP(mid)) {
		return xaBeA64PeepMemCrossP(mem, mid)
	} else if (nth(3, mem) == 29) {
		fi := xaBeA64PeepFpMidInfo(mid)
		if (fi == nil) {
			return nil
		} else {
			o0 := nth(4, mem)
			sz0 := nth(5, mem)
			mld := nth(0, fi)
			mo := nth(1, fi)
			mw := nth(2, fi)
			mr1 := nth(3, fi)
			mr2 := nth(4, fi)
			mk := nth(5, fi)
			k0 := func() any { if alEq(nth(0, mem), alSym("x")) { return alSym("x") }; return alSym("f") }()
			ld0 := nth(1, mem)
			rt0 := nth(2, mem)
			return alAnd(
				((alWrap((o0 + sz0)) <= mo) || (alWrap((mo + mw)) <= o0)),
				func() any {
					return alAnd(
						((!alTruthy(ld0)) || (!(alEq(k0, alSym("x")))) || (!(rt0 == 29))),
						func() any {
							return alAnd(
								((!alTruthy(mld)) || (!(alEq(mk, alSym("x")))) || ((!(mr1 == 29)) && (!(mr2 == 29)))),
								func() any {
									return alOr(
										(!(alEq(k0, mk))),
										func() any {
											return func() any { if alTruthy(ld0) { return ((!(rt0 == mr1)) && (!(rt0 == mr2))) }; return ((!alTruthy(mld)) || ((!(rt0 == mr1)) && (!(rt0 == mr2)))) }()
										},
									)
								},
							)
						},
					)
				},
			)
		}
	} else {
		return nil
	}
}

// True when `mid` can potentially be crossed by `m0` (pure GPR op or disjoint `[x29]` access when `m0` is `[x29]`).
// local
func xaBeA64PeepMidCandP(m0 any, mid any) any {
	return alOr(
		xaBeA64PeepPureRegMidP(mid),
		func() any {
			return ((nth(3, m0) == 29) && (!(xaBeA64PeepFpMidInfo(mid) == nil)))
		},
	)
}

// Pair across one middle instruction, sinking the first op if possible. Return (suffix . replacement).
// local
func xaBeA64PeepPairOverOne(i0 any, m0 any, r1 any) any {
	mid := alHead(r1)
	i2 := alHead(alTail(r1))
	p := xaBeA64PeepTryPairLdst(i0, i2)
	if (p == nil) {
		return nil
	} else if alTruthy(xaBeA64PeepMidCanCrossP(m0, mid)) {
		return alCons(alTail(alTail(r1)), []any{mid, p})
	} else if alTruthy(xaBeA64PeepMidCanCrossP(xaBeA64PeepMemInfo(i2), mid)) {
		return alCons(alTail(alTail(r1)), []any{p, mid})
	} else {
		return nil
	}
}

// Pair across two middle instructions without swapping the two middle instructions.
// local
func xaBeA64PeepPairOverTwo(i0 any, m0 any, mid0 any, r2 any) any {
	mid1 := alHead(r2)
	i3 := alHead(alTail(r2))
	p := xaBeA64PeepTryPairLdst(i0, i3)
	if (p == nil) {
		return nil
	} else {
		sink0 := xaBeA64PeepMidCanCrossP(m0, mid0)
		m3 := xaBeA64PeepMemInfo(i3)
		if (alTruthy(sink0) && alTruthy(xaBeA64PeepMidCanCrossP(m0, mid1))) {
			return alCons(alTail(alTail(r2)), []any{mid0, mid1, p})
		} else if (alTruthy(sink0) && alTruthy(xaBeA64PeepMidCanCrossP(m3, mid1))) {
			return alCons(alTail(alTail(r2)), []any{mid0, p, mid1})
		} else if (alTruthy(xaBeA64PeepMidCanCrossP(m3, mid0)) && alTruthy(xaBeA64PeepMidCanCrossP(m3, mid1))) {
			return alCons(alTail(alTail(r2)), []any{p, mid0, mid1})
		} else {
			return nil
		}
	}
}

// Pair across three middle instructions without reordering the middle instructions.
// local
func xaBeA64PeepPairOverThree(i0 any, m0 any, mid0 any, mid1 any, r3 any) any {
	mid2 := alHead(r3)
	i4 := alHead(alTail(r3))
	p := xaBeA64PeepTryPairLdst(i0, i4)
	if (p == nil) {
		return nil
	} else {
		s0 := xaBeA64PeepMidCanCrossP(m0, mid0)
		s1 := alAnd(s0, func() any { return xaBeA64PeepMidCanCrossP(m0, mid1) })
		s2 := alAnd(s1, func() any { return xaBeA64PeepMidCanCrossP(m0, mid2) })
		m4 := xaBeA64PeepMemInfo(i4)
		h2 := xaBeA64PeepMidCanCrossP(m4, mid2)
		h1 := alAnd(h2, func() any { return xaBeA64PeepMidCanCrossP(m4, mid1) })
		h0 := alAnd(h1, func() any { return xaBeA64PeepMidCanCrossP(m4, mid0) })
		if alTruthy(s2) {
			return alCons(alTail(alTail(r3)), []any{mid0, mid1, mid2, p})
		} else if (alTruthy(s1) && alTruthy(h2)) {
			return alCons(alTail(alTail(r3)), []any{mid0, mid1, p, mid2})
		} else if (alTruthy(s0) && alTruthy(h1)) {
			return alCons(alTail(alTail(r3)), []any{mid0, p, mid1, mid2})
		} else if alTruthy(h0) {
			return alCons(alTail(alTail(r3)), []any{p, mid0, mid1, mid2})
		} else {
			return nil
		}
	}
}

// Detect a 4-instruction `x16`/`x17` 16-byte copy between disjoint `x28`/`x29` bases (`ldr/ldur t; str/stur t` x2)
// and fuse it into `ldp-off` + `stp-off` (adjacent sources) or `ld; ld; stp-off` (non-adjacent `x29` sources) when
// both `x16` and `x17` are proven dead in the suffix and `[x28 + < 232]` control slots are never paired.
// local
func xaBeA64PeepPairCopy16(xs any, x16Ok any, x17Ok any) any {
	if (!(pairp(xs) &&
		pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		pairp(alTail(alTail(alTail(xs)))))) {
		return nil
	} else {
		i0 := nth(0, xs)
		i1 := nth(1, xs)
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		m0 := xaBeA64PeepMemInfo(i0)
		m1 := xaBeA64PeepMemInfo(i1)
		m2 := xaBeA64PeepMemInfo(i2)
		m3 := xaBeA64PeepMemInfo(i3)
		treg := func() any { if (!(m0 == nil)) { return nth(2, m0) }; return -1 }()
		otreg := func() any { if (treg == 16) { return 17 }; return 16 }()
		otOk := func() any { if (otreg == 17) { return x17Ok }; return x16Ok }()
		if (alTruthy(otOk) &&
			((treg == 16) || (treg == 17)) &&
			(!(m0 == nil)) &&
			(!(m1 == nil)) &&
			(!(m2 == nil)) &&
			(!(m3 == nil)) &&
			alEq(nth(0, m0), alSym("x")) &&
			alTruthy(nth(1, m0)) &&
			(nth(2, m0) == treg) &&
			alEq(nth(0, m1), alSym("x")) &&
			(!(alTruthy(nth(1, m1)))) &&
			(nth(2, m1) == treg) &&
			alEq(nth(0, m2), alSym("x")) &&
			alTruthy(nth(1, m2)) &&
			(nth(2, m2) == treg) &&
			alEq(nth(0, m3), alSym("x")) &&
			(!(alTruthy(nth(1, m3)))) &&
			(nth(2, m3) == treg) &&
			(nth(3, m0) == nth(3, m2)) &&
			(nth(3, m1) == nth(3, m3)) &&
			(((nth(3, m0) == 28) && (nth(3, m1) == 29)) ||
				((nth(3, m0) == 29) && (nth(3, m1) == 28)) ||
				((nth(3, m0) == 29) &&
					(nth(3, m1) == 29) &&
					alTruthy(func() any {
						s0 := nth(4, m0)
						s1 := nth(4, m2)
						d0 := nth(4, m1)
						d1 := nth(4, m3)
						return (((alWrap((s0 + 8)) <= d0) || (alWrap((d0 + 8)) <= s0)) &&
							((alWrap((s0 + 8)) <= d1) || (alWrap((d1 + 8)) <= s0)) &&
							((alWrap((s1 + 8)) <= d0) || (alWrap((d0 + 8)) <= s1)) &&
							((alWrap((s1 + 8)) <= d1) || (alWrap((d1 + 8)) <= s1)))
					}())))) {
			s0 := nth(4, m0)
			s1 := nth(4, m2)
			d0 := nth(4, m1)
			d1 := nth(4, m3)
			sfwd := (s1 == alWrap((s0 + 8)))
			srev := ((!alTruthy(sfwd)) && (s0 == alWrap((s1 + 8))))
			dfwd := (d1 == alWrap((d0 + 8)))
			drev := ((!alTruthy(dfwd)) && (d0 == alWrap((d1 + 8))))
			tail := alTail(alTail(alTail(alTail(xs))))
			if ((alTruthy(dfwd) || alTruthy(drev)) &&
				alTruthy(xaBeA64PeepGprDeadInP(tail, 16, 8)) &&
				alTruthy(xaBeA64PeepGprDeadInP(tail, 17, 8))) {
				dlo := func() any { if alTruthy(dfwd) { return d0 }; return d1 }()
				dq := func() any { if (alMod(dlo, 8) == 0) { return alDiv(dlo, 8) }; return 999 }()
				dqOk := ((dq >= -64) &&
					(dq <= 63) &&
					((!(nth(3, m1) == 28)) || (dlo >= 232)) &&
					(!((nth(3, m1) == 29) && (dlo >= -16) && (dlo <= 8))))
				if (!alTruthy(dqOk)) {
					return nil
				} else if (alTruthy(sfwd) || alTruthy(srev)) {
					slo := func() any { if alTruthy(sfwd) { return s0 }; return s1 }()
					sq := func() any { if (alMod(slo, 8) == 0) { return alDiv(slo, 8) }; return 999 }()
					if ((sq >= -64) && (sq <= 63)) {
						lr0 := func() any { if alTruthy(sfwd) { return 16 }; return 17 }()
						lr1 := func() any { if alTruthy(sfwd) { return 17 }; return 16 }()
						sr0 := func() any { if alTruthy(dfwd) { return 16 }; return 17 }()
						sr1 := func() any { if alTruthy(dfwd) { return 17 }; return 16 }()
						return alCons(tail, []any{
							[]any{alSym("ldp-off"), lr0, lr1, nth(3, m0), sq},
							[]any{alSym("stp-off"), sr0, sr1, nth(3, m1), dq},
						})
					} else {
						return nil
					}
				} else if ((nth(3, m0) == 29) && (nth(3, m1) == 29)) {
					sr0 := func() any { if alTruthy(dfwd) { return treg }; return otreg }()
					sr1 := func() any { if alTruthy(dfwd) { return otreg }; return treg }()
					ld1 := []any{alHead(i2), otreg, 29, s1}
					return alCons(tail, []any{i0, ld1, []any{alSym("stp-off"), sr0, sr1, 29, dq}})
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Pair `(movz/movn 16 c0 hw0); (str/stur 16 b o0); (movz/movn 16 c1 hw1); (str/stur 16 b o1)` into 2 or 3 insns
// using `stp-off`, preserving `x16 = c1` and refusing `[x28 + < 232]` TC control slots and `[x29 - 8]` GC headers.
// local
func xaBeA64PeepPairSt2imm(xs any, x17Ok any) any {
	if (!(pairp(xs) &&
		pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		pairp(alTail(alTail(alTail(xs)))))) {
		return nil
	} else {
		i0 := nth(0, xs)
		i1 := nth(1, xs)
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		op0 := alHead(i0)
		op2 := alHead(i2)
		if ((alEq(op0, alSym("movz")) || alEq(op0, alSym("movn"))) &&
			alEqual(nth(1, i0), 16) &&
			(alEq(op2, alSym("movz")) || alEq(op2, alSym("movn"))) &&
			alEqual(nth(1, i2), 16) &&
			(alEq(alHead(i1), alSym("str-x")) || alEq(alHead(i1), alSym("stur-x"))) &&
			alEqual(nth(1, i1), 16) &&
			(alEq(alHead(i3), alSym("str-x")) || alEq(alHead(i3), alSym("stur-x"))) &&
			alEqual(nth(1, i3), 16)) {
			b := nth(2, i1)
			o0 := nth(3, i1)
			o1 := nth(3, i3)
			fwd := (o1 == alWrap((o0 + 8)))
			rev := ((!alTruthy(fwd)) && (o0 == alWrap((o1 + 8))))
			lo := func() any { if alTruthy(fwd) { return o0 }; return o1 }()
			q := func() any { if ((alTruthy(fwd) || alTruthy(rev)) && (alMod(lo, 8) == 0)) { return alDiv(lo, 8) }; return 999 }()
			tail := alTail(alTail(alTail(alTail(xs))))
			if ((b == nth(2, i3)) &&
				(b < 31) &&
				(!(b == 16)) &&
				(!(b == 17)) &&
				(alTruthy(fwd) || alTruthy(rev)) &&
				(q >= -64) &&
				(q <= 63) &&
				((!(b == 28)) || (lo >= 232)) &&
				(!((b == 29) && (lo >= -16) && (lo <= 8)))) {
				if alEqual(i0, i2) {
					return alCons(tail, []any{i0, []any{alSym("stp-off"), 16, 16, b, q}})
				} else if (alTruthy(x17Ok) && alTruthy(xaBeA64PeepGprDeadInP(tail, 17, 8))) {
					rlo := func() any { if alTruthy(fwd) { return 17 }; return 16 }()
					rhi := func() any { if alTruthy(fwd) { return 16 }; return 17 }()
					return alCons(tail, []any{[]any{op0, 17, nth(2, i0), nth(3, i0)}, i2, []any{alSym("stp-off"), rlo, rhi, b, q}})
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Prefer the nearest pair; never cross a label, branch, flag op, or potentially aliasing memory access.
// When `fp-only` is true (functions with volatile ops), pair only `x29` frame accesses so MMIO ops never merge.
// local
func xaBeA64PeepPairAt(xs any, fpOnly any, x16Ok any, x17Ok any) any {
	i0 := alHead(xs)
	st2 := func() any { if alTruthy(fpOnly) { return nil }; return xaBeA64PeepPairSt2imm(xs, x17Ok) }()
	if (!(st2 == nil)) {
		return st2
	} else {
		m0 := xaBeA64PeepMemInfo(i0)
		r1 := alTail(xs)
		if ((m0 == nil) || (r1 == nil) || (alTruthy(fpOnly) && (!(nth(3, m0) == 29)))) {
			return nil
		} else {
			i1 := alHead(r1)
			r2 := alTail(r1)
			p := xaBeA64PeepTryPairLdst(i0, i1)
			if alTruthy(p) {
				return alCons(r2, []any{p})
			} else if ((!alTruthy(fpOnly)) && alTruthy(xaBeA64PeepPairCopy16(xs, x16Ok, x17Ok))) {
				return xaBeA64PeepPairCopy16(xs, x16Ok, x17Ok)
			} else if ((!alTruthy(fpOnly)) && alTruthy(xaBeA64PairGap1Store(xs, x17Ok))) {
				return xaBeA64PairGap1Store(xs, x17Ok)
			} else if (pairp(r2) && alTruthy(xaBeA64PeepMidCandP(m0, i1))) {
				return alOr(
					xaBeA64PeepPairOverOne(i0, m0, r1),
					func() any {
						return alAnd(
							pairp(alTail(r2)),
							func() any {
								return alAnd(
									xaBeA64PeepMidCandP(m0, alHead(r2)),
									func() any {
										return alOr(
											xaBeA64PeepPairOverTwo(i0, m0, i1, r2),
											func() any {
												return alAnd(
													pairp(alTail(alTail(r2))),
													func() any {
														return alAnd(
															xaBeA64PeepMidCandP(m0, alHead(alTail(r2))),
															func() any {
																return xaBeA64PeepPairOverThree(i0, m0, i1, alHead(r2), alTail(r2))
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
			} else {
				return nil
			}
		}
	}
}

// Scan for the first pair so pair-free functions can retain their original list.
// local
func xaBeA64PeepHasPairP(xs any, fpOnly any, x16Ok any, x17Ok any) any {
	return alAnd(
		pairp(xs),
		func() any {
			return alAnd(
				pairp(alTail(xs)),
				func() any {
					return alOr(
						xaBeA64PeepPairAt(xs, fpOnly, x16Ok, x17Ok),
						func() any {
							return xaBeA64PeepHasPairP(alTail(xs), fpOnly, x16Ok, x17Ok)
						},
					)
				},
			)
		},
	)
}

// True when `xs` holds any register-offset 128-bit NEON load or store (`ldr-rq` / `str-rq`).
// local
func xaBeA64PeepHasRqP(xs any) any {
	return alAnd(
		pairp(xs),
		func() any {
			return alOr(
				alEq(alHead(alHead(xs)), alSym("ldr-rq")),
				func() any {
					return alOr(
						alEq(alHead(alHead(xs)), alSym("str-rq")),
						func() any {
							return xaBeA64PeepHasRqP(alTail(xs))
						},
					)
				},
			)
		},
	)
}

// Remove all entries of `add16-m` whose key or value equals overwritten GPR `r`.
// local
func xaBeA64PeepA16Kill(ks any, r any, m any) any {
	if (ks == nil) {
		return m
	} else if (alEqual(alHead(ks), r) || alEqual(alGet(m, alHead(ks)), r)) {
		return xaBeA64PeepA16Kill(alTail(ks), r, alDel(m, alHead(ks)))
	} else {
		return xaBeA64PeepA16Kill(alTail(ks), r, m)
	}
}

// Advance the per-block `rd -> rn` (`rd == rn + 16`) map across one instruction `ins`.
// local
func xaBeA64PeepA16Step(ins any, m any) any {
	op := alHead(ins)
	if (alEq(op, alSym("add-i")) && alEqual(nth(3, ins), 16)) {
		rd := nth(1, ins)
		rn := nth(2, ins)
		m1 := xaBeA64PeepA16Kill(mapKeys(m), rd, m)
		if ((rd < 28) &&
			(rn < 28) &&
			(!(rd == rn)) &&
			(!(rd == 16)) &&
			(!(rn == 16)) &&
			(!(rd == 17)) &&
			(!(rn == 17))) {
			return alPut(m1, rd, rn)
		} else {
			return m1
		}
	} else if alTruthy(xaBeA64PeepSingleGprDefP(op)) {
		return xaBeA64PeepA16Kill(mapKeys(m), nth(1, ins), m)
	} else if alEq(op, alSym("ldp-off")) {
		m1 := xaBeA64PeepA16Kill(mapKeys(m), nth(1, ins), m)
		return xaBeA64PeepA16Kill(mapKeys(m1), nth(2, ins), m1)
	} else if alEq(op, alSym("ldp-post")) {
		m1 := xaBeA64PeepA16Kill(mapKeys(m), nth(1, ins), m)
		m2 := xaBeA64PeepA16Kill(mapKeys(m1), nth(2, ins), m1)
		return xaBeA64PeepA16Kill(mapKeys(m2), nth(3, ins), m2)
	} else if alEq(op, alSym("stp-pre")) {
		return xaBeA64PeepA16Kill(mapKeys(m), nth(3, ins), m)
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-mov"), alSym("v-movi0"), alSym("v-dup-elt"), alSym("v-dup-gpr"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmov-dd"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("cmp-r"), alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("tst-r"), alSym("tst-bm"), alSym("fcmp-d"), alSym("fcmp-s"):
			return true
		default:
			return nil
		}
	}()) {
		return m
	} else {
		return map[any]any{}
	}
}

// Pair adjacent `ldr-rq`/`str-rq` at `[rn, rm0]` and `[rn, rm0 + 16]` into `add-r x16, rn, rm0` + `ldp-q-off`/`stp-q-off`.
// local
func xaBeA64PeepTryPairRq(i0 any, i1 any, a16 any) any {
	op0 := alHead(i0)
	op1 := alHead(i1)
	if (!(alEq(op0, op1) &&
		(alEq(op0, alSym("ldr-rq")) || alEq(op0, alSym("str-rq"))) &&
		(nth(4, i0) == 0) &&
		(nth(4, i1) == 0))) {
		return nil
	} else {
		ldP := alEq(op0, alSym("ldr-rq"))
		rt0 := nth(1, i0)
		rn0 := nth(2, i0)
		rm0 := nth(3, i0)
		rt1 := nth(1, i1)
		rn1 := nth(2, i1)
		rm1 := nth(3, i1)
		fwd := (alHas(a16, rm1) && alEqual(alGet(a16, rm1), rm0))
		rev := ((!alTruthy(fwd)) && alHas(a16, rm0) && alEqual(alGet(a16, rm0), rm1))
		boff := func() any { if alTruthy(fwd) { return rm0 }; return rm1 }()
		rlo := func() any { if alTruthy(fwd) { return rt0 }; return rt1 }()
		rhi := func() any { if alTruthy(fwd) { return rt1 }; return rt0 }()
		if ((alTruthy(fwd) || alTruthy(rev)) &&
			(rn0 == rn1) &&
			(rn0 < 28) &&
			(!(rn0 == 16)) &&
			(!(rn0 == 17)) &&
			(boff < 28) &&
			(!(boff == 16)) &&
			(!(boff == 17)) &&
			((!alTruthy(ldP)) || (!(rt0 == rt1)))) {
			return []any{
				[]any{alSym("add-r"), 16, rn0, boff},
				[]any{
					func() any { if alTruthy(ldP) { return alSym("ldp-q-off") }; return alSym("stp-q-off") }(),
					rlo,
					rhi,
					16,
					0,
				},
			}
		} else {
			return nil
		}
	}
}

// Linear peephole loop pairing contiguous `ldr-rq`/`str-rq` pairs via `a16` (`rd -> rn` for `rd = rn + 16`),
// only when scratch `x16` is proven dead in the suffix (never clobbering live `x16`).
// local
func xaBeA64PeepPairRqLoop(xs any, a16 any, x16Ok any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		i0 := alHead(xs)
		r1 := alTail(xs)
		tail := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
		pr := func() any {
			if (pairp(r1) &&
				(alTruthy(xaBeA64PeepGprDeadInP(tail, 16, 16)) ||
					alTruthy(xaBeA64PeepX16DeadTailP(tail, x16Ok, 16)))) {
				return xaBeA64PeepTryPairRq(i0, alHead(r1), a16)
			} else {
				return nil
			}
		}()
		if (!(pr == nil)) {
			return xaBeA64PeepPairRqLoop(tail, a16, x16Ok, xaRevPrepend(pr, acc))
		} else {
			return xaBeA64PeepPairRqLoop(r1, xaBeA64PeepA16Step(i0, a16), x16Ok, alCons(i0, acc))
		}
	}
}

// True when `ins` is safe to cross while scanning straight-line prologue stores for a dead-init `[x29, off]` overwrite.
// local
func xaBeA64PeepFpinitCrossP(ins any, off any) any {
	op := alHead(ins)
	if (alEq(op, alSym("lbl")) ||
		alEq(op, alSym("b")) ||
		alEq(op, alSym("b-far")) ||
		alEq(op, alSym("bcond")) ||
		alEq(op, alSym("bcond-far")) ||
		alEq(op, alSym("cbz")) ||
		alEq(op, alSym("cbnz")) ||
		alEq(op, alSym("cbz-far")) ||
		alEq(op, alSym("cbnz-far")) ||
		alEq(op, alSym("tbz")) ||
		alEq(op, alSym("tbnz")) ||
		alEq(op, alSym("tbz-far")) ||
		alEq(op, alSym("tbnz-far")) ||
		alEq(op, alSym("bl")) ||
		alEq(op, alSym("blr")) ||
		alEq(op, alSym("br")) ||
		alEq(op, alSym("ret")) ||
		alEq(op, alSym("brk")) ||
		alEq(op, alSym("svc"))) {
		return nil
	} else if alEq(op, alSym("stp-off")) {
		return alAnd(
			(nth(3, ins) == 29),
			func() any {
				return func() any {
					o := alWrap((nth(4, ins) * 8))
					return ((alWrap((o + 16)) <= off) || (alWrap((off + 8)) <= o))
				}()
			},
		)
	} else if (alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) {
		return alAnd(
			(nth(2, ins) == 29),
			func() any {
				return func() any {
					o := nth(3, ins)
					return ((alWrap((o + 8)) <= off) || (alWrap((off + 8)) <= o))
				}()
			},
		)
	} else if (alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) {
		return alAnd(
			(nth(2, ins) == 29),
			func() any {
				return alAnd(
					(!(nth(1, ins) == 29)),
					func() any {
						return func() any {
							o := nth(3, ins)
							return ((alWrap((o + 8)) <= off) || (alWrap((off + 8)) <= o))
						}()
					},
				)
			},
		)
	} else if alEq(op, alSym("ldp-off")) {
		return alAnd(
			(nth(3, ins) == 29),
			func() any {
				return alAnd(
					(!(nth(1, ins) == 29)),
					func() any {
						return alAnd(
							(!(nth(2, ins) == 29)),
							func() any {
								return func() any {
									o := alWrap((nth(4, ins) * 8))
									return ((alWrap((o + 16)) <= off) || (alWrap((off + 8)) <= o))
								}()
							},
						)
					},
				)
			},
		)
	} else if alTruthy(xaBeA64PeepPureRegMidP(ins)) {
		return (!(alEqual(nth(1, ins), 29)))
	} else {
		return nil
	}
}

// Scan up to `fuel` straight-line instructions after a prologue `stp-off` for an overwriting `stur-x`/`str-x` at `[x29, off]`
// whose stored reg `rv` was not written along the way; returns `(rv . rest-without-store)` or nil.
// local
func xaBeA64PeepFpinitFind(xs any, off any, fuel any, writtenM any, prefRev any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
			(nth(2, ins) == 29) &&
			(nth(3, ins) == off) &&
			alTruthy(func() any {
				rv := nth(1, ins)
				return ((rv >= 0) && (rv <= 31) && (!(rv == 29)) && (!(alHas(writtenM, rv))))
			}())) {
			return alCons(nth(1, ins), xaRevPrepend(prefRev, alTail(xs)))
		} else if alTruthy(xaBeA64PeepFpinitCrossP(ins, off)) {
			wm1 := func() any {
				if alEq(op, alSym("ldp-off")) {
					return alPut(alPut(writtenM, nth(1, ins), true), nth(2, ins), true)
				} else if (alEq(op, alSym("ldur-x")) ||
					alEq(op, alSym("ldr-x")) ||
					alTruthy(xaBeA64PeepSingleGprDefP(op))) {
					return alPut(writtenM, nth(1, ins), true)
				} else {
					return writtenM
				}
			}()
			return xaBeA64PeepFpinitFind(alTail(xs), off, alWrap((fuel - 1)), wm1, alCons(ins, prefRev))
		} else {
			return nil
		}
	}
}

// Fold straight-line dead nil-init `stp-off` halves (`x16` at `[x29, off]`, `off < -8`) directly with a subsequent
// `stur-x`/`str-x rv, [x29, off]`, eliminating redundant prologue argument-spill stores before the first branch/call.
// local
func xaBeA64PeepFoldDeadFpInit(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (((!(acc == nil)) && alEq(op, alSym("lbl"))) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk")) ||
			alEq(op, alSym("svc"))) {
			return xaRevPrepend(acc, xs)
		} else if (alEq(op, alSym("stp-off")) &&
			(nth(3, ins) == 29) &&
			((nth(1, ins) == 16) || (nth(2, ins) == 16))) {
			rt1 := nth(1, ins)
			rt2 := nth(2, ins)
			q := nth(4, ins)
			o1 := alWrap((q * 8))
			o2 := alWrap((o1 + 8))
			h1 := func() any { if ((rt1 == 16) && (o1 < -8)) { return xaBeA64PeepFpinitFind(r1, o1, 16, map[any]any{}, nil) }; return nil }()
			rt1n := func() any { if (h1 == nil) { return rt1 }; return alHead(h1) }()
			r1a := func() any { if (h1 == nil) { return r1 }; return alTail(h1) }()
			h2 := func() any { if ((rt2 == 16) && (o2 < -8)) { return xaBeA64PeepFpinitFind(r1a, o2, 16, map[any]any{}, nil) }; return nil }()
			rt2n := func() any { if (h2 == nil) { return rt2 }; return alHead(h2) }()
			r1b := func() any { if (h2 == nil) { return r1a }; return alTail(h2) }()
			if ((h1 == nil) && (h2 == nil)) {
				return xaBeA64PeepFoldDeadFpInit(r1, alCons(ins, acc))
			} else {
				return xaBeA64PeepFoldDeadFpInit(r1b, alCons([]any{alSym("stp-off"), rt1n, rt2n, 29, q}, acc))
			}
		} else {
			return xaBeA64PeepFoldDeadFpInit(r1, alCons(ins, acc))
		}
	}
}

// True when `ins` is a pure framed-epilogue restore/teardown instruction (callee-saved GPR/FP restores,
// `mov sp, x29`, `ldp x29, x30, [sp], #16`, or `add sp, sp, #imm`) eligible for suffix-aware tail-merging.
// local
func xaBeA64PeepEpiOpP(ins any) any {
	op := alHead(ins)
	return (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) ||
		alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}) ||
		(alEq(op, alSym("ldp-off")) &&
			(nth(3, ins) == 29) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 28) &&
			(nth(2, ins) >= 19) &&
			(nth(2, ins) <= 28)) ||
		((alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) &&
			(nth(2, ins) == 29) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 28)) ||
		(alEq(op, alSym("ldp-d-off")) &&
			(nth(3, ins) == 29) &&
			(nth(1, ins) >= 8) &&
			(nth(1, ins) <= 15) &&
			(nth(2, ins) >= 8) &&
			(nth(2, ins) <= 15)) ||
		((alEq(op, alSym("ldur-d")) || alEq(op, alSym("ldr-d"))) &&
			(nth(2, ins) == 29) &&
			(nth(1, ins) >= 8) &&
			(nth(1, ins) <= 15)) ||
		(alEq(op, alSym("add-i")) && (nth(1, ins) == 31) && (nth(2, ins) == 31)))
}

// Extract pure framed-epilogue core immediately before `term` from reversed prefix `rev-pref`.
// local
func xaBeA64PeepEpiTake(revPref any, acc any, n any) any {
	if ((revPref == nil) || (n >= 12) || (!alTruthy(xaBeA64PeepEpiOpP(alHead(revPref))))) {
		return []any{n, acc, revPref}
	} else {
		return xaBeA64PeepEpiTake(alTail(revPref), alCons(alHead(revPref), acc), alWrap((n + 1)))
	}
}

// True when `ins` is a tail-mergeable return or external tail-call terminator.
// local
func xaBeA64PeepEpiTermP(ins any) any {
	op := alHead(ins)
	return (alEq(op, alSym("ret")) ||
		(alEq(op, alSym("b")) &&
			stringp(nth(1, ins)) &&
			(!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))))))
}

// True when `lbl` names an immutable non-quote `.data` constant safe for `(adr-ldr-x 0 lbl) (ret)` tail merging (excludes `xq_`).
// local
func xaBeA64PeepEpiConstLblP(lbl any) any {
	return alAnd(
		stringp(lbl),
		func() any {
			return alOr(
				alEqual(lbl, "rt_val_t"),
				func() any {
					return alOr(
						alEqual(lbl, "rt_val_empty_str"),
						func() any {
							return alAnd(
								(alLen(lbl) >= 5),
								func() any {
									return func() any {
										p5 := alSub(lbl, 0, 5)
										return (alEqual(p5, "xsym_") || alEqual(p5, "xstr_") || alEqual(p5, "xbig_"))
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

// True when instruction list `xs` publishes a multi-value return count to `[x28 + 216]`.
// local
func xaBeA64PeepHasMvStoreP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		return (pairp(ins) &&
			(alEq(alHead(ins), alSym("str-x")) || alEq(alHead(ins), alSym("stur-x"))) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 216))
	}()) {
		return true
	} else {
		return xaBeA64PeepHasMvStoreP(alTail(xs))
	}
}

// Collect a multi-value return publish prefix from reversed `rem` starting at `(str-x r 28 224)` (`r != 31`).
// Returns `(cons count fwd-seq)` covering optional preceding `(movz 16 k 0) (str-x 16 28 216) (ldr-x 16 29 0)`.
// local
func xaBeA64PeepEpiMvPref(rem any) any {
	s0 := alHead(rem)
	r := nth(1, s0)
	r1 := alTail(rem)
	hasLdr := (alEqual(r, 16) &&
		pairp(r1) &&
		(alEqual(alHead(r1), []any{alSym("ldr-x"), 16, 29, 0}) ||
			alEqual(alHead(r1), []any{alSym("ldur-x"), 16, 29, 0})))
	r2 := func() any { if alTruthy(hasLdr) { return alTail(r1) }; return r1 }()
	hasCnt := (pairp(r2) &&
		(alEqual(alHead(r2), []any{alSym("str-x"), 16, 28, 216}) ||
			alEqual(alHead(r2), []any{alSym("stur-x"), 16, 28, 216})))
	r3 := func() any { if alTruthy(hasCnt) { return alTail(r2) }; return r2 }()
	hasMov := alAnd(
		hasCnt,
		func() any {
			return (pairp(r3) &&
				alEq(alHead(alHead(r3)), alSym("movz")) &&
				alEqual(nth(1, alHead(r3)), 16) &&
				alEqual(nth(3, alHead(r3)), 0))
		},
	)
	p0 := []any{s0}
	p1 := func() any { if alTruthy(hasLdr) { return alCons(alHead(r1), p0) }; return p0 }()
	p2 := func() any { if alTruthy(hasCnt) { return alCons(alHead(r2), p1) }; return p1 }()
	p3 := func() any { if alTruthy(hasMov) { return alCons(alHead(r3), p2) }; return p2 }()
	n := alWrap((1 + alWrap((func() any { if alTruthy(hasLdr) { return 1 }; return 0 }() + alWrap((func() any { if alTruthy(hasCnt) { return 1 }; return 0 }() + func() any { if alTruthy(hasMov) { return 1 }; return 0 }()))))))
	return alCons(n, p3)
}

// Match a mergeable epilogue prefix immediately before `term` from reversed prefix `rev-pref`:
// returns `(list n has-clr key)` where `key` is `(cons term core-seq)`. Multi-value publish epilogues include
// their publish prefix in `core-seq` (whose first op is never in `epi-op-p`), keeping MV keys disjoint from SV keys.
// local
func xaBeA64PeepEpiMatch(term any, revPref any, hasMv any) any {
	if (pairp(revPref) && alEqual(alHead(revPref), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
		tk := xaBeA64PeepEpiTake(revPref, nil, 0)
		n := nth(0, tk)
		core := nth(1, tk)
		rem := nth(2, tk)
		hasClr := (pairp(rem) && alEqual(alHead(rem), []any{alSym("str-x"), 31, 28, 224}))
		isMvPub := alAnd(
			hasMv,
			func() any {
				return (pairp(rem) &&
					alEq(alHead(alHead(rem)), alSym("str-x")) &&
					alEqual(nth(2, alHead(rem)), 28) &&
					alEqual(nth(3, alHead(rem)), 224) &&
					(!(alEqual(nth(1, alHead(rem)), 31))))
			},
		)
		if (n < 2) {
			return nil
		} else if alTruthy(isMvPub) {
			mv := xaBeA64PeepEpiMvPref(rem)
			return []any{alWrap((n + alHead(mv))), nil, alCons(term, xaAppendFast(alTail(mv), core))}
		} else {
			return []any{n, hasClr, alCons(term, core)}
		}
	} else if (alEq(alHead(term), alSym("ret")) &&
		pairp(revPref) &&
		alEqual(alHead(revPref), []any{alSym("str-x"), 31, 28, 224}) &&
		pairp(alTail(revPref)) &&
		alEq(alHead(alHead(alTail(revPref))), alSym("adr-ldr-x")) &&
		alEqual(nth(1, alHead(alTail(revPref))), 0) &&
		alTruthy(xaBeA64PeepEpiConstLblP(nth(2, alHead(alTail(revPref)))))) {
		return []any{2, nil, []any{term, alHead(alTail(revPref)), []any{alSym("str-x"), 31, 28, 224}}}
	} else if (alEq(alHead(term), alSym("ret")) &&
		pairp(revPref) &&
		alEq(alHead(alHead(revPref)), alSym("adr-ldr-x")) &&
		alEqual(nth(1, alHead(revPref)), 0) &&
		alTruthy(xaBeA64PeepEpiConstLblP(nth(2, alHead(revPref))))) {
		return []any{1, nil, []any{term, alHead(revPref)}}
	} else {
		return nil
	}
}

// Scan `xs` to collect existing label names, per-core `(tot . clr)` occurrence counts, and deterministic key order.
// local
func xaBeA64PeepEpiScan(xs any, revPref any, lblsM any, cntM any, order any, hasMv any) any {
	if (xs == nil) {
		return []any{lblsM, cntM, reverse(order)}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return xaBeA64PeepEpiScan(alTail(xs), nil, alPut(lblsM, nth(1, ins), true), cntM, order, hasMv)
		} else if alTruthy(xaBeA64PeepEpiTermP(ins)) {
			mt := xaBeA64PeepEpiMatch(ins, revPref, hasMv)
			if (mt == nil) {
				return xaBeA64PeepEpiScan(alTail(xs), nil, lblsM, cntM, order, hasMv)
			} else {
				hasClr := nth(1, mt)
				key := nth(2, mt)
				prev := alGet(cntM, key)
				tot := alWrap((func() any { if (prev == nil) { return 0 }; return alHead(prev) }() + 1))
				clr := alWrap((func() any { if (prev == nil) { return 0 }; return alTail(prev) }() + func() any { if alTruthy(hasClr) { return 1 }; return 0 }()))
				ord1 := func() any { if (prev == nil) { return alCons(key, order) }; return order }()
				return xaBeA64PeepEpiScan(alTail(xs), nil, lblsM, alPut(cntM, key, alCons(tot, clr)), ord1, hasMv)
			}
		} else {
			return xaBeA64PeepEpiScan(alTail(xs), alCons(ins, revPref), lblsM, cntM, order, hasMv)
		}
	}
}

// Pick a collision-free module-unique local `.Ltm_<fn>_<n>` label name absent from `lbls-m`.
// local
func xaBeA64PeepEpiFreshLbl(pfx any, lblsM any, idx any) any {
	cand := alCat(pfx, alStr(idx))
	if alHas(lblsM, cand) {
		return xaBeA64PeepEpiFreshLbl(pfx, lblsM, alWrap((idx + 1)))
	} else {
		return alCons(cand, alWrap((idx + 1)))
	}
}

// Pre-assign tail-merge plans (`clr-only`, `core-only`, `one-clr`, or `dual`) for every core epilogue with `tot >= 2`.
// local
func xaBeA64PeepEpiPlan(order any, cntM any, pfx any, lblsM any, idx any, planM any) any {
	if (order == nil) {
		return planM
	} else {
		key := alHead(order)
		cc := alGet(cntM, key)
		tot := alHead(cc)
		clr := alTail(cc)
		if (tot < 2) {
			return xaBeA64PeepEpiPlan(alTail(order), cntM, pfx, lblsM, idx, planM)
		} else {
			f0 := xaBeA64PeepEpiFreshLbl(pfx, lblsM, idx)
			l0 := alHead(f0)
			lm1 := alPut(lblsM, l0, true)
			idx1 := alTail(f0)
			if (clr == tot) {
				return xaBeA64PeepEpiPlan(
					alTail(order),
					cntM,
					pfx,
					lm1,
					idx1,
					alPut(planM, key, []any{alSym("clr-only"), l0}),
				)
			} else if (clr == 0) {
				return xaBeA64PeepEpiPlan(
					alTail(order),
					cntM,
					pfx,
					lm1,
					idx1,
					alPut(planM, key, []any{alSym("core-only"), l0}),
				)
			} else if (clr == 1) {
				return xaBeA64PeepEpiPlan(
					alTail(order),
					cntM,
					pfx,
					lm1,
					idx1,
					alPut(planM, key, []any{alSym("one-clr"), l0}),
				)
			} else {
				f1 := xaBeA64PeepEpiFreshLbl(pfx, lm1, idx1)
				l1 := alHead(f1)
				return xaBeA64PeepEpiPlan(
					alTail(order),
					cntM,
					pfx,
					alPut(lm1, l1, true),
					alTail(f1),
					alPut(planM, key, []any{alSym("dual"), l0, l1}),
				)
			}
		}
	}
}

// Rewrite duplicate framed/MV return & tail-call epilogues and `rt_val_t` return tails using pre-assigned `plan-m`.
// local
func xaBeA64PeepEpiRw(xs any, planM any, emittedM any, acc any, chg any, hasMv any) any {
	if (xs == nil) {
		return alCons(chg, reverse(acc))
	} else {
		ins := alHead(xs)
		if alTruthy(xaBeA64PeepEpiTermP(ins)) {
			mt := xaBeA64PeepEpiMatch(ins, acc, hasMv)
			plan := func() any { if (mt == nil) { return nil }; return alGet(planM, nth(2, mt)) }()
			if (plan == nil) {
				return xaBeA64PeepEpiRw(alTail(xs), planM, emittedM, alCons(ins, acc), chg, hasMv)
			} else {
				n := nth(0, mt)
				hasClr := nth(1, mt)
				key := nth(2, mt)
				seq := alTail(key)
				baseCore := xaObjBssDrop(acc, n)
				baseClr := func() any { if alTruthy(hasClr) { return alTail(baseCore) }; return baseCore }()
				pk := nth(0, plan)
				l0 := nth(1, plan)
				done := alHas(emittedM, key)
				if alEq(pk, alSym("clr-only")) {
					if alTruthy(done) {
						return xaBeA64PeepEpiRw(
							alTail(xs),
							planM,
							emittedM,
							alCons([]any{alSym("b"), l0}, baseClr),
							true,
							hasMv,
						)
					} else {
						acc1 := alCons(ins, xaRevPrepend(
							seq,
							alCons([]any{alSym("str-x"), 31, 28, 224}, alCons([]any{alSym("lbl"), l0}, baseClr)),
						))
						return xaBeA64PeepEpiRw(alTail(xs), planM, alPut(emittedM, key, true), acc1, true, hasMv)
					}
				} else if alEq(pk, alSym("core-only")) {
					if alTruthy(done) {
						return xaBeA64PeepEpiRw(
							alTail(xs),
							planM,
							emittedM,
							alCons([]any{alSym("b"), l0}, baseCore),
							true,
							hasMv,
						)
					} else {
						acc1 := alCons(ins, xaRevPrepend(seq, alCons([]any{alSym("lbl"), l0}, baseCore)))
						return xaBeA64PeepEpiRw(alTail(xs), planM, alPut(emittedM, key, true), acc1, true, hasMv)
					}
				} else if alEq(pk, alSym("one-clr")) {
					if alTruthy(hasClr) {
						acc1 := alCons(ins, xaRevPrepend(seq, alCons([]any{alSym("lbl"), l0}, baseCore)))
						return xaBeA64PeepEpiRw(alTail(xs), planM, emittedM, acc1, true, hasMv)
					} else {
						return xaBeA64PeepEpiRw(
							alTail(xs),
							planM,
							emittedM,
							alCons([]any{alSym("b"), l0}, baseCore),
							true,
							hasMv,
						)
					}
				} else {
					l1 := nth(2, plan)
					if (!alTruthy(hasClr)) {
						return xaBeA64PeepEpiRw(
							alTail(xs),
							planM,
							emittedM,
							alCons([]any{alSym("b"), l1}, baseCore),
							true,
							hasMv,
						)
					} else if alTruthy(done) {
						return xaBeA64PeepEpiRw(
							alTail(xs),
							planM,
							emittedM,
							alCons([]any{alSym("b"), l0}, baseClr),
							true,
							hasMv,
						)
					} else {
						acc1 := alCons(ins, xaRevPrepend(
							seq,
							alCons([]any{alSym("lbl"), l1}, alCons([]any{alSym("str-x"), 31, 28, 224}, alCons([]any{alSym("lbl"), l0}, baseClr))),
						))
						return xaBeA64PeepEpiRw(alTail(xs), planM, alPut(emittedM, key, true), acc1, true, hasMv)
					}
				}
			}
		} else {
			return xaBeA64PeepEpiRw(alTail(xs), planM, emittedM, alCons(ins, acc), chg, hasMv)
		}
	}
}

// Take a straight-line 2..12-insn block ending in `(ret)` (no labels, calls, branches, or directives), or nil.
// local
func xaBeA64PeepRetblkTake(xs any, acc any, n any) any {
	if ((xs == nil) || (n >= 12)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("ret")) {
			if (n >= 1) {
				return alCons(reverse(alCons(ins, acc)), alTail(xs))
			} else {
				return nil
			}
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("brk"), alSym("svc"), alSym("nop"), alSym("dmb-ish"), alSym("dmb-ishld"), alSym("dmb-osh"), alSym("dmb-oshld"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("align8"), alSym("align16"), alSym("align32"), alSym("bytes"), alSym("zeros"), alSym("u32"), alSym("u64"), alSym("u64-lbl"), alSym("addr"), alSym("air-mark"):
				return true
			default:
				return nil
			}
		}()) {
			return nil
		} else {
			return xaBeA64PeepRetblkTake(alTail(xs), alCons(ins, acc), alWrap((n + 1)))
		}
	}
}

// Scan `xs` for identical unreachable-by-fallthrough local-labeled `ret` blocks, building `dup-m` (`L_dup -> L_first`).
// local
func xaBeA64PeepRetblkScan(xs any, deadFt any, nonbrM any, seenM any, dupM any) any {
	if (xs == nil) {
		return dupM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alTruthy(deadFt) &&
			alEq(op, alSym("lbl")) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
			(!(alHas(nonbrM, nth(1, ins))))) {
			tk := xaBeA64PeepRetblkTake(r1, nil, 0)
			if (tk == nil) {
				return xaBeA64PeepRetblkScan(r1, nil, nonbrM, seenM, dupM)
			} else {
				l := nth(1, ins)
				body := alHead(tk)
				first := alGet(seenM, body)
				if (first == nil) {
					return xaBeA64PeepRetblkScan(alTail(tk), true, nonbrM, alPut(seenM, body, l), dupM)
				} else {
					return xaBeA64PeepRetblkScan(alTail(tk), true, nonbrM, seenM, alPut(dupM, l, first))
				}
			}
		} else {
			dft1 := (alEq(op, alSym("b")) ||
				alEq(op, alSym("b-far")) ||
				alEq(op, alSym("ret")) ||
				alEq(op, alSym("brk")) ||
				alEq(op, alSym("br")))
			return xaBeA64PeepRetblkScan(r1, dft1, nonbrM, seenM, dupM)
		}
	}
}

// Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (ret)` blocks.
// local
func xaBeA64PeepRetblkRw(xs any, dupM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alEq(op, alSym("lbl")) && alHas(dupM, nth(1, ins))) {
			tk := xaBeA64PeepRetblkTake(r1, nil, 0)
			if (tk == nil) {
				return xaBeA64PeepRetblkRw(r1, dupM, alCons(ins, acc))
			} else {
				return xaBeA64PeepRetblkRw(alTail(tk), dupM, acc)
			}
		} else if (alEq(op, alSym("b")) || alEq(op, alSym("b-far"))) {
			hit := alGet(dupM, nth(1, ins))
			return xaBeA64PeepRetblkRw(
				r1,
				dupM,
				alCons(func() any { if (hit == nil) { return ins }; return []any{op, hit} }(), acc),
			)
		} else if (alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbnz-far"))) {
			hit := alGet(dupM, nth(2, ins))
			return xaBeA64PeepRetblkRw(
				r1,
				dupM,
				alCons(func() any { if (hit == nil) { return ins }; return []any{op, nth(1, ins), hit} }(), acc),
			)
		} else if (alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbnz-far"))) {
			hit := alGet(dupM, nth(3, ins))
			return xaBeA64PeepRetblkRw(
				r1,
				dupM,
				alCons(func() any { if (hit == nil) { return ins }; return []any{op, nth(1, ins), nth(2, ins), hit} }(), acc),
			)
		} else {
			return xaBeA64PeepRetblkRw(r1, dupM, alCons(ins, acc))
		}
	}
}

// Deduplicate identical unreachable-by-fallthrough local-labeled `ret` blocks (preserving `bp-lbls`; zero extra dynamic insns).
// local
func xaBeA64PeepDedupRetBlks(xs any, bpLbls any) any {
	if ((xaBeA64IrCountOpLoop(xs, alSym("ret"), 0) < 2) ||
		alTruthy(xaBeA64PeepHasOpP(xs, alSym("br")))) {
		return xs
	} else {
		nonbr0 := func() any { if (bpLbls == nil) { return map[any]any{} }; return bpLbls }()
		nonbrM := xaBeA64PeepTrapNonbrRefs(xs, nonbr0)
		dupM := xaBeA64PeepRetblkScan(xs, nil, nonbrM, map[any]any{}, map[any]any{})
		if (alLen(dupM) == 0) {
			return xs
		} else {
			return xaBeA64PeepRetblkRw(xs, dupM, nil)
		}
	}
}

// Tail-merge identical framed/MV return & tail-call epilogues, `rt_val_t` return tails,
// and identical unreachable-by-fallthrough `ret` blocks inside functions (preserving `bp-lbls`).
// local
func xaBeA64PeepMergeEpiloguesBp(xs any, bpLbls any) any {
	if ((!(pairp(xs) && alEq(alHead(alHead(xs)), alSym("lbl")) && stringp(alHead(alTail(alHead(xs)))))) ||
		alTruthy(xaBeA64StrPfxP(alHead(alTail(alHead(xs))), "__xat_"))) {
		return xs
	} else {
		hasMv := xaBeA64PeepHasMvStoreP(xs)
		sc := xaBeA64PeepEpiScan(xs, nil, map[any]any{}, map[any]any{}, nil, hasMv)
		lblsM := nth(0, sc)
		cntM := nth(1, sc)
		order := nth(2, sc)
		xs1 := func() any {
			if (alLen(cntM) == 0) {
				return xs
			} else {
				pfx := alCat(".Ltm_", alCat(alHead(alTail(alHead(xs))), "_"))
				planM := xaBeA64PeepEpiPlan(order, cntM, pfx, lblsM, 0, map[any]any{})
				if (alLen(planM) == 0) {
					return xs
				} else {
					rw := xaBeA64PeepEpiRw(xs, planM, map[any]any{}, nil, nil, hasMv)
					if alTruthy(alHead(rw)) {
						return xaBeA64PeepStripDeadBlks(xaBeA64PeepThreadJmpsBp(alTail(rw), bpLbls))
					} else {
						return xs
					}
				}
			}
		}()
		return xaBeA64PeepDedupRetBlks(xs1, bpLbls)
	}
}

// Linear post-peephole X/D/Q pairing across up to three pure-reg or disjoint `[x29]` ops (restricted to `x29` when `fp-only` is true).
// Runs a second pass when pass 1 makes progress, folds dead prologue nil-init stores, and merges duplicate epilogues preserving `bp-lbls`.
func xaBeA64PeepPairLdstExBp(xs any, acc any, fpOnly any, bpLbls any) any {
	ue := func() any { if alTruthy(fpOnly) { return 3 }; return xaBeA64PeepRegs1617UeLoop(xs, nil, nil, 0) }()
	x16Ok := ((ue & 1) == 0)
	x17Ok := ((ue & 2) == 0)
	xs1 := func() any { if ((acc == nil) && (!(alTruthy(xaBeA64PeepHasPairP(xs, fpOnly, x16Ok, x17Ok))))) { return xs }; return xaBeA64PeepPairLdstLoop(xs, acc, fpOnly, x16Ok, x17Ok) }()
	xs2 := func() any { if ((!(alEq(xs1, xs))) && alTruthy(xaBeA64PeepHasPairP(xs1, fpOnly, x16Ok, x17Ok))) { return xaBeA64PeepPairLdstLoop(xs1, nil, fpOnly, x16Ok, x17Ok) }; return xs1 }()
	xs3 := func() any { if ((!alTruthy(fpOnly)) && alTruthy(xaBeA64PeepHasRqP(xs2))) { return xaBeA64PeepPairRqLoop(xs2, map[any]any{}, (!(alTruthy(xaBeA64PeepX16UeP(xs2, nil)))), nil) }; return xs2 }()
	xs4 := func() any { if ((!alTruthy(fpOnly)) && (acc == nil)) { return xaBeA64PeepFoldDeadFpInit(xs3, nil) }; return xs3 }()
	if ((!alTruthy(fpOnly)) && (acc == nil)) {
		return xaBeA64PeepMergeEpiloguesBp(xs4, bpLbls)
	} else {
		return xs4
	}
}

func xaBeA64PeepPairLdstEx(xs any, acc any, fpOnly any) any {
	return xaBeA64PeepPairLdstExBp(xs, acc, fpOnly, nil)
}

// Emit each replacement in order and advance past its consumed instructions.
// local
func xaBeA64PeepPairLdstLoop(xs any, acc any, fpOnly any, x16Ok any, x17Ok any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		paired := xaBeA64PeepPairAt(xs, fpOnly, x16Ok, x17Ok)
		if (paired == nil) {
			return xaBeA64PeepPairLdstLoop(alTail(xs), alCons(alHead(xs), acc), fpOnly, x16Ok, x17Ok)
		} else {
			return xaBeA64PeepPairLdstLoop(alHead(paired), xaRevPrepend(alTail(paired), acc), fpOnly, x16Ok, x17Ok)
		}
	}
}

// Return true when opcode `op` defines a single GPR in operand slot 1.
func xaBeA64PeepSingleGprDefP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mov-rr"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("madd"), alSym("msub"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("ror-i32"), alSym("ror-i64"), alSym("ubfm"), alSym("sbfm"), alSym("rbit"), alSym("clz"), alSym("rev"), alSym("rev32"), alSym("neg-r"), alSym("mvn-r"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		return true
	default:
		return nil
	}
}

// Clean up fallthrough b/cond-br or cond-br-over-b at the tail of acc immediately before label lbl.
func xaBeA64PeepTrimAccLbl(acc any, lbl any) any {
	if (acc == nil) {
		return acc
	} else {
		p0 := alHead(acc)
		op0 := alHead(p0)
		if (alEq(op0, alSym("b")) && alEqual(nth(1, p0), lbl)) {
			return xaBeA64PeepTrimAccLbl(alTail(acc), lbl)
		} else if ((alEq(op0, alSym("bcond")) ||
				alEq(op0, alSym("cbz")) ||
				alEq(op0, alSym("cbnz")) ||
				alEq(op0, alSym("tbz")) ||
				alEq(op0, alSym("tbnz"))) &&
			alEqual(xaBeA64PeepBrTgt(p0), lbl)) {
			return xaBeA64PeepTrimAccLbl(alTail(acc), lbl)
		} else if (alEq(op0, alSym("b")) &&
			pairp(alTail(acc)) &&
			alTruthy(func() any {
				p1 := alHead(alTail(acc))
				op1 := alHead(p1)
				return ((alEq(op1, alSym("bcond")) ||
						alEq(op1, alSym("cbz")) ||
						alEq(op1, alSym("cbnz")) ||
						alEq(op1, alSym("tbz")) ||
						alEq(op1, alSym("tbnz"))) &&
					alEqual(xaBeA64PeepBrTgt(p1), lbl))
			}())) {
			inv := xaBeA64PeepInvertBr(alHead(alTail(acc)), nth(1, p0))
			if (!(inv == nil)) {
				return alCons(inv, alTail(alTail(acc)))
			} else {
				return acc
			}
		} else {
			return acc
		}
	}
}

// Fold `(add-r rd rn rm)` or `(add-r-lsl rd rn rm sh)` into a following `[rd, #0]` load (overwriting `rd`, or with `rd` dead for FP/SIMD)
// or store (when `rd` is proven dead afterwards) using register-offset `ldr-r*` / `str-r*`.
func xaBeA64PeepFoldAddrRx(ins any, ins1 any, rest any) any {
	op := alHead(ins)
	rd := nth(1, ins)
	rn := nth(2, ins)
	rm := nth(3, ins)
	sh := func() any { if alEq(op, alSym("add-r-lsl")) { return nth(4, ins) }; return 0 }()
	if (!((rd < 31) &&
		(rn < 31) &&
		(rm < 31) &&
		(!(rd == 29)) &&
		alEqual(nth(2, ins1), rd) &&
		alEqual(nth(3, ins1), 0))) {
		return nil
	} else {
		li := xaBeA64PeepLoadRxInfo(alHead(ins1))
		if ((!(li == nil)) &&
			alTruthy(func() any { if alTruthy(xaBeA64PeepFpRxOpP(alHead(li))) { return xaBeA64PeepGprDeadInP(rest, rd, 4) }; return alOr(alEqual(nth(1, ins1), rd), func() any { return xaBeA64PeepGprDeadInP(rest, rd, 4) }) }())) {
			if (sh == 0) {
				return []any{alHead(li), nth(1, ins1), rn, rm, 0}
			} else if ((alTail(li) > 0) && (sh == alTail(li))) {
				return []any{alHead(li), nth(1, ins1), rn, rm, 1}
			} else {
				return nil
			}
		} else {
			si := xaBeA64PeepStoreRxInfo(alHead(ins1))
			if ((!(si == nil)) &&
				(alTruthy(xaBeA64PeepFpRxOpP(alHead(si))) || (!(alEqual(nth(1, ins1), rd)))) &&
				alTruthy(xaBeA64PeepGprDeadInP(rest, rd, 4))) {
				if (sh == 0) {
					return []any{alHead(si), nth(1, ins1), rn, rm, 0}
				} else if ((alTail(si) > 0) && (sh == alTail(si))) {
					return []any{alHead(si), nth(1, ins1), rn, rm, 1}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Fold `(mov-rr d s) (cmp-i/tst-bm d ...) (bcond cc tgt) <op overwriting d>` when `1 <= d <= 17` and `tgt` is in `ret1-m`.
func xaBeA64PeepFoldMovCmpBr(d any, s any, r1 any, ret1M any) any {
	if (!((d >= 1) && (d <= 17) && pairp(r1) && pairp(alTail(r1)) && pairp(alTail(alTail(r1))))) {
		return nil
	} else {
		ins1 := alHead(r1)
		op1 := alHead(ins1)
		ins2 := alHead(alTail(r1))
		ins3 := alHead(alTail(alTail(r1)))
		if ((alEq(op1, alSym("cmp-i")) || alEq(op1, alSym("tst-bm")) || alEq(op1, alSym("tst-bm0"))) &&
			alEqual(nth(1, ins1), d) &&
			alEq(alHead(ins2), alSym("bcond")) &&
			alHas(ret1M, nth(2, ins2))) {
			f3 := xaBeA64PeepFoldMovOp(d, s, ins3)
			if (f3 == nil) {
				return nil
			} else {
				i1p := func() any { if alEq(op1, alSym("cmp-i")) { return []any{alSym("cmp-i"), s, nth(2, ins1)} }; return []any{op1, s, nth(2, ins1), nth(3, ins1)} }()
				return alCons(i1p, alCons(ins2, alCons(f3, alTail(alTail(alTail(r1))))))
			}
		} else {
			return nil
		}
	}
}

// Return true for single-value AIR runtime helpers guaranteed to return with `[x28 + 224] == 0`.
func xaBeA64PeepRtSvP(lbl any) any {
	return alAnd(
		stringp(lbl),
		func() any {
			return alAnd(
				(alLen(lbl) >= 6),
				func() any {
					return alAnd(
						(alAt(lbl, 0) == 114),
						func() any {
							return alAnd(
								(alAt(lbl, 1) == 116),
								func() any {
									return alAnd(
										(alAt(lbl, 2) == 95),
										func() any {
											return func() any {
												__xar_case_k := alAt(lbl, 3)
												switch __xar_case_k {
												case 97:
													return (alEqual(lbl, "rt_add2") ||
														alEqual(lbl, "rt_add2_fold") ||
														alEqual(lbl, "rt_alloc") ||
														alEqual(lbl, "rt_alloc_slow"))
												case 98:
													return (alEqual(lbl, "rt_b_vec_ref") ||
														alEqual(lbl, "rt_b_at") ||
														alEqual(lbl, "rt_b_cons") ||
														alEqual(lbl, "rt_b_equal") ||
														alEqual(lbl, "rt_b_bytes_skip_ws") ||
														alEqual(lbl, "rt_b_bytes_find_html_special") ||
														alEqual(lbl, "rt_b_bytes_scan_atom") ||
														alEqual(lbl, "rt_b_bytes_find_byte") ||
														alEqual(lbl, "rt_b_map_get") ||
														alEqual(lbl, "rt_b_map_put") ||
														alEqual(lbl, "rt_b_map_get_raw") ||
														alEqual(lbl, "rt_b_map_get_sym_raw") ||
														alEqual(lbl, "rt_b_map_get_id_sub") ||
														alEqual(lbl, "rt_b_map_get_str_sub") ||
														alEqual(lbl, "rt_b_map_has") ||
														alEqual(lbl, "rt_b_map_del") ||
														alEqual(lbl, "rt_b_map_keys") ||
														alEqual(lbl, "rt_b_make_map") ||
														alEqual(lbl, "rt_b_reverse") ||
														alEqual(lbl, "rt_b_substring") ||
														alEqual(lbl, "rt_b_lt") ||
														alEqual(lbl, "rt_b_gt") ||
														alEqual(lbl, "rt_b_le") ||
														alEqual(lbl, "rt_b_ge") ||
														alEqual(lbl, "rt_b_num_eq") ||
														alEqual(lbl, "rt_b_char_code_at") ||
														alEqual(lbl, "rt_b_char_code") ||
														alEqual(lbl, "rt_b_int") ||
														alEqual(lbl, "rt_b_string_ref") ||
														alEqual(lbl, "rt_b_car") ||
														alEqual(lbl, "rt_b_cdr") ||
														alEqual(lbl, "rt_b_bytes_concat") ||
														alEqual(lbl, "rt_b_string_append") ||
														alEqual(lbl, "rt_b_string_downcase") ||
														alEqual(lbl, "rt_b_format_sexp") ||
														alEqual(lbl, "rt_b_str") ||
														alEqual(lbl, "rt_b_sym") ||
														alEqual(lbl, "rt_b_len") ||
														alEqual(lbl, "rt_b_length") ||
														alEqual(lbl, "rt_b_nth") ||
														alEqual(lbl, "rt_b_elt") ||
														alEqual(lbl, "rt_b_member") ||
														alEqual(lbl, "rt_b_append") ||
														alEqual(lbl, "rt_b_assoc") ||
														alEqual(lbl, "rt_b_put"))
												case 99:
													return alEqual(lbl, "rt_cmp")
												case 100:
													return alEqual(lbl, "rt_div2")
												case 101:
													return alEqual(lbl, "rt_equal_bool")
												case 102:
													return (alEqual(lbl, "rt_fbip_reverse") || alEqual(lbl, "rt_fbip_map_put"))
												case 109:
													return (alEqual(lbl, "rt_mul2") || alEqual(lbl, "rt_mod2") || alEqual(lbl, "rt_mul2_fold"))
												case 110:
													return alEqual(lbl, "rt_neg")
												case 115:
													return (alEqual(lbl, "rt_sub2") ||
														alEqual(lbl, "rt_str_append2") ||
														alEqual(lbl, "rt_sub2_fold") ||
														alEqual(lbl, "rt_str_range_to_sym") ||
														alEqual(lbl, "rt_str_range_to_str"))
												default:
													return nil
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
		},
	)
}

// Clear cached `cmp-sig` when GPR `d` is overwritten (returning `cmp-sig` unchanged when unaffected).
func xaBeA64PeepCsigKill(d any, cmpSig any) any {
	if ((cmpSig == nil) || ((!(d == nth(1, cmpSig))) && (!(d == nth(2, cmpSig))))) {
		return cmpSig
	} else {
		return nil
	}
}

// Sets (when `derived-p`) or clears GPR `d` in the mask `fpd` (x29, x30, SP and XZR are never tracked).
func xaBeA64PeepFpdSet(d any, derivedP any, fpd any) any {
	bit := xaBeA64PeepGbit(d)
	if alTruthy(derivedP) {
		return (fpd | bit)
	} else {
		return (fpd ^ (fpd & bit))
	}
}

// True when GPR operand `r` is x29 itself or may hold an x29-derived frame address per `fpd`.
func xaBeA64PeepFpdSrcP(r any, fpd any) any {
	return ((r == 29) || (!((fpd & xaBeA64PeepGbit(r)) == 0)))
}

// True when the single-source ALU result of `ins` may be a frame address: its source is derived, or it is x29 and
// the result is not provably `x29 + k` with `k < ssm` (an `l.alloca` buffer, outside the forwarded slot range).
func xaBeA64PeepFpdAlu1P(ins any, op any, fpd any, ssm any) any {
	s := nth(2, ins)
	if (!(s == 29)) {
		return (!((fpd & xaBeA64PeepGbit(s)) == 0))
	} else if alEq(op, alSym("mov-rr")) {
		return (0 >= ssm)
	} else if (alEq(op, alSym("add-i")) || alEq(op, alSym("adds-i"))) {
		return (nth(3, ins) >= ssm)
	} else if (alEq(op, alSym("sub-i")) || alEq(op, alSym("subs-i"))) {
		return (alWrap((0 - nth(3, ins))) >= ssm)
	} else if (alEq(op, alSym("add-i12")) || alEq(op, alSym("adds-i12"))) {
		return (alWrap((nth(3, ins) * 4096)) >= ssm)
	} else if (alEq(op, alSym("sub-i12")) || alEq(op, alSym("subs-i12"))) {
		return (alWrap((0 - alWrap((nth(3, ins) * 4096)))) >= ssm)
	} else {
		return true
	}
}

// Mask entering label `l` per tracker env `(vec in-m gbr gcall addr-m entry esc)`: direct-branch sources, `br` sources
// at non-entry non-local or address-taken labels, and call sources (catch-handler entries) at address-taken labels.
func xaBeA64PeepFpdLblIn(env any, l any) any {
	in0 := alGet(alVecRef(env, 0), l)
	in := func() any { if (in0 == nil) { return 0 }; return in0 }()
	addrP := alHas(alVecRef(env, 3), l)
	in1 := func() any { if (alTruthy(addrP) || ((!alTruthy(xaBeX64PeepLocalLblP(l))) && (!(alEqual(l, alVecRef(env, 4)))))) { return (in | alVecRef(env, 1)) }; return in }()
	if alTruthy(addrP) {
		return (in1 | alVecRef(env, 2))
	} else {
		return in1
	}
}

// Advances `fpd` over one IR instruction: results computed from x29 or a derived register become derived, loads clear
// theirs (unless `env` escaped), labels merge their entry mask, transfers end fallthrough, calls clobber x0..x17.
func xaBeA64PeepFpdStep(ins any, fpd any, env any, ssm any) any {
	op := alHead(ins)
	esc := alVecRef(env, 5)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"):
		if alTruthy(esc) {
			return 536870911
		} else {
			return (fpd | xaBeA64PeepFpdLblIn(env, nth(1, ins)))
		}
	case alSym("b"), alSym("b-far"), alSym("br"), alSym("ret"), alSym("brk"):
		return 0
	case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"):
		return xaBeA64PeepFpdSet(nth(1, ins), xaBeA64PeepFpdAlu1P(ins, op, fpd, ssm), fpd)
	case alSym("movk"):
		return xaBeA64PeepFpdSet(nth(1, ins), xaBeA64PeepFpdSrcP(nth(1, ins), fpd), fpd)
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"):
		return xaBeA64PeepFpdSet(
			nth(1, ins),
			alOr(
				xaBeA64PeepFpdSrcP(nth(2, ins), fpd),
				func() any {
					return xaBeA64PeepFpdSrcP(nth(3, ins), fpd)
				},
			),
			fpd,
		)
	case alSym("madd"), alSym("msub"):
		return xaBeA64PeepFpdSet(
			nth(1, ins),
			alOr(
				xaBeA64PeepFpdSrcP(nth(2, ins), fpd),
				func() any {
					return alOr(
						xaBeA64PeepFpdSrcP(nth(3, ins), fpd),
						func() any {
							return xaBeA64PeepFpdSrcP(nth(4, ins), fpd)
						},
					)
				},
			),
			fpd,
		)
	case alSym("movz"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("cset"), alSym("mrs-cntvct"), alSym("mrs-tpidr"), alSym("mrs-ctr-el0"), alSym("mrs-sysreg"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
		return xaBeA64PeepFpdSet(nth(1, ins), nil, fpd)
	case alSym("adr-str-x"):
		return xaBeA64PeepFpdSet(nth(2, ins), nil, fpd)
	case alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("adr-ldr-x"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return xaBeA64PeepFpdSet(nth(1, ins), esc, fpd)
	case alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return xaBeA64PeepFpdSet(nth(2, ins), esc, fpd)
	case alSym("ldp-off"), alSym("ldp-post"):
		return xaBeA64PeepFpdSet(nth(2, ins), esc, xaBeA64PeepFpdSet(nth(1, ins), esc, fpd))
	case alSym("bl"), alSym("blr"), alSym("hvc"), alSym("smc"):
		if alTruthy(esc) {
			return (fpd | 262143)
		} else {
			return (fpd ^ (fpd & 262143))
		}
	case alSym("svc"):
		return xaBeA64PeepFpdSet(0, esc, fpd)
	case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stp-off"), alSym("stp-pre"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("nop"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("dc-cvau"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("msr-tpidr"), alSym("msr-sysreg"), alSym("cmp-r"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("cmp-r-asr63"), alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("cmp-sp"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fmov-dx"), alSym("scvtf-dx"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-gpr"), alSym("v-dup-elt"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("align8"), alSym("align16"), alSym("align32"), alSym("zeros"), alSym("bytes"), alSym("u64"), alSym("u64-lbl"), alSym("addr"):
		return fpd
	default:
		return 536870911
	}
}

// True when store `ins` addresses memory through a base or index register that may hold an x29-derived address.
func xaBeA64PeepFpdStoreHitP(ins any, fpd any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
		return (!((fpd & xaBeA64PeepGbit(nth(2, ins))) == 0))
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return (!((fpd & (xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins)))) == 0))
	case alSym("stp-off"), alSym("stp-pre"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return (!((fpd & xaBeA64PeepGbit(nth(3, ins))) == 0))
	default:
		return nil
	}
}

// True when storing data register `r` through base `b` may let a frame address escape: a derived register anywhere, or
// x29 itself into this frame (via x29, SP or a derived base). The runtime alone reloads x29 kept in TC/catch records.
func xaBeA64PeepFpdEscDataP(r any, b any, fpd any) any {
	if (!((fpd & xaBeA64PeepGbit(r)) == 0)) {
		return true
	} else if (!(r == 29)) {
		return nil
	} else {
		return ((b == 29) || (b == 31) || (!((fpd & xaBeA64PeepGbit(b)) == 0)))
	}
}

// True when `ins` lets a frame address escape to memory, FP/SIMD or TPIDR where a later load could return it; the
// `stp x29, x30, [sp]` frame-record save is exempt (it holds the caller's frame pointer).
func xaBeA64PeepFpdEscapeP(ins any, fpd any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
		return xaBeA64PeepFpdEscDataP(nth(1, ins), nth(2, ins), fpd)
	case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"):
		return xaBeA64PeepFpdEscDataP(nth(2, ins), nth(3, ins), fpd)
	case alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return xaBeA64PeepFpdEscDataP(nth(1, ins), nth(3, ins), fpd)
	case alSym("stp-off"), alSym("stp-pre"):
		return alAnd(
			(!((nth(1, ins) == 29) && (nth(2, ins) == 30) && (nth(3, ins) == 31))),
			func() any {
				return alOr(
					xaBeA64PeepFpdEscDataP(nth(1, ins), nth(3, ins), fpd),
					func() any {
						return xaBeA64PeepFpdEscDataP(nth(2, ins), nth(3, ins), fpd)
					},
				)
			},
		)
	case alSym("adr-str-x"), alSym("msr-tpidr"), alSym("msr-sysreg"):
		return xaBeA64PeepFpdSrcP(nth(1, ins), fpd)
	case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
		return xaBeA64PeepFpdSrcP(nth(2, ins), fpd)
	case alSym("v-dup-gpr"):
		return xaBeA64PeepFpdSrcP(nth(3, ins), fpd)
	default:
		return nil
	}
}

// Collects the labels whose address is taken (`adr-lbl`, `adr-lbl-add`, `u64-lbl`, `addr`): indirect-entry points.
func xaBeA64PeepFpdAddrLbls(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		return xaBeA64PeepFpdAddrLbls(
			alTail(xs),
			func() any {
				__xar_case_k := alHead(ins)
				switch __xar_case_k {
				case alSym("adr-lbl"), alSym("adr-lbl-add"):
					return alPut(acc, nth(2, ins), true)
				case alSym("u64-lbl"), alSym("addr"):
					return alPut(acc, nth(1, ins), true)
				default:
					return acc
				}
			}(),
		)
	}
}

// Joins `fpd` into the entry mask of label `l` in `r` = `(vec in-m gbr gcall changed)`, flagging growth.
func xaBeA64PeepFpdJoin(r any, l any, fpd any) any {
	inM := alVecRef(r, 0)
	old0 := alGet(inM, l)
	old := func() any { if (old0 == nil) { return 0 }; return old0 }()
	new_2 := (old | fpd)
	if (new_2 == old) {
		return r
	} else {
		return []any{alPut(inM, l, new_2), alVecRef(r, 1), alVecRef(r, 2), true}
	}
}

// One linear pass of the tracker over `xs` under `env`: joins the mask at every branch into its target label (`br`
// and calls into the indirect-entry masks); returns `(vec in-m gbr gcall changed)`, or nil when an address escapes.
func xaBeA64PeepFpdScan(xs any, fpd any, env any, ssm any, r any) any {
	if (xs == nil) {
		return r
	} else {
		ins := alHead(xs)
		if alTruthy(xaBeA64PeepFpdEscapeP(ins, fpd)) {
			return nil
		} else {
			return xaBeA64PeepFpdScan(
				alTail(xs),
				xaBeA64PeepFpdStep(ins, fpd, env, ssm),
				env,
				ssm,
				func() any {
					if (fpd == 0) {
						return r
					} else {
						__xar_case_k := alHead(ins)
						switch __xar_case_k {
						case alSym("b"), alSym("b-far"):
							return xaBeA64PeepFpdJoin(r, nth(1, ins), fpd)
						case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
							return xaBeA64PeepFpdJoin(r, nth(2, ins), fpd)
						case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
							return xaBeA64PeepFpdJoin(r, nth(3, ins), fpd)
						case alSym("br"):
							if ((alVecRef(r, 1) | fpd) == alVecRef(r, 1)) {
								return r
							} else {
								return []any{alVecRef(r, 0), (alVecRef(r, 1) | fpd), alVecRef(r, 2), true}
							}
						case alSym("bl"), alSym("blr"):
							if ((alVecRef(r, 2) | fpd) == alVecRef(r, 2)) {
								return r
							} else {
								return []any{alVecRef(r, 0), alVecRef(r, 1), (alVecRef(r, 2) | fpd), true}
							}
						default:
							return r
						}
					}
				}(),
			)
		}
	}
}

// Iterates the pre-scan until every label's entry mask is stable (masks only grow over 29 bits), returning the env
// for `xa-be-a64-peep-run-loop`; an escape or the bound yields the escape env, where every register counts as derived.
func xaBeA64PeepFpdFix(xs any, env any, ssm any, iters any) any {
	r := xaBeA64PeepFpdScan(
		xs,
		0,
		env,
		ssm,
		[]any{alVecRef(env, 0), alVecRef(env, 1), alVecRef(env, 2), nil},
	)
	if ((r == nil) || (alTruthy(alVecRef(r, 3)) && (iters <= 0))) {
		return []any{map[any]any{}, 536870911, 536870911, alVecRef(env, 3), alVecRef(env, 4), true}
	} else if (!(alTruthy(alVecRef(r, 3)))) {
		return env
	} else {
		return xaBeA64PeepFpdFix(
			xs,
			[]any{alVecRef(r, 0), alVecRef(r, 1), alVecRef(r, 2), alVecRef(env, 3), alVecRef(env, 4), nil},
			ssm,
			alWrap((iters - 1)),
		)
	}
}

// Zero-alloc prescan checking whether any instruction in `xs` can derive or escape an `x29` frame address from `fpd == 0`.
// local
func xaBeA64PeepFpdMayDeriveP(xs any, ssm any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("br"), alSym("ret"), alSym("brk"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("cset"), alSym("mrs-cntvct"), alSym("mrs-tpidr"), alSym("mrs-ctr-el0"), alSym("mrs-sysreg"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("adr-ldr-x"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("ldp-off"), alSym("ldp-post"), alSym("bl"), alSym("blr"), alSym("svc"), alSym("hvc"), alSym("smc"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("nop"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("dc-cvau"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("cmp-r"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("cmp-r-asr63"), alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("cmp-sp"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-elt"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("align8"), alSym("align16"), alSym("align32"), alSym("zeros"), alSym("bytes"), alSym("u64"), alSym("u64-lbl"), alSym("addr"):
			return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
		case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"):
			if ((nth(2, ins) == 29) &&
				(alHead(alTail(ins)) < 29) &&
				alTruthy(xaBeA64PeepFpdAlu1P(ins, op, 0, ssm))) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"):
			if ((alHead(alTail(ins)) < 29) && ((nth(2, ins) == 29) || (nth(3, ins) == 29))) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("madd"), alSym("msub"):
			if ((alHead(alTail(ins)) < 29) &&
				((nth(2, ins) == 29) || (nth(3, ins) == 29) || (nth(4, ins) == 29))) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
			if ((alHead(alTail(ins)) == 29) && ((nth(2, ins) == 29) || (nth(2, ins) == 31))) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"):
			if ((nth(2, ins) == 29) && ((nth(3, ins) == 29) || (nth(3, ins) == 31))) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
			if ((nth(1, ins) == 29) && ((nth(3, ins) == 29) || (nth(3, ins) == 31))) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("stp-off"), alSym("stp-pre"):
			if ((!((alHead(alTail(ins)) == 29) && (nth(2, ins) == 30) && (nth(3, ins) == 31))) &&
				((alHead(alTail(ins)) == 29) || (nth(2, ins) == 29)) &&
				((nth(3, ins) == 29) || (nth(3, ins) == 31))) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("adr-str-x"), alSym("msr-tpidr"), alSym("msr-sysreg"):
			if (alHead(alTail(ins)) == 29) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
			if (nth(2, ins) == 29) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		case alSym("v-dup-gpr"):
			if (nth(3, ins) == 29) {
				return true
			} else {
				return xaBeA64PeepFpdMayDeriveP(alTail(xs), ssm)
			}
		default:
			return true
		}
	}
}

// Builds the frame-address tracker env for `xs` (nil when slot forwarding is off or no instruction can derive from `x29`).
func xaBeA64PeepFpdEnv(xs any, ssm any) any {
	if ((ssm >= 0) || (!(alTruthy(xaBeA64PeepFpdMayDeriveP(xs, ssm))))) {
		return nil
	} else {
		return xaBeA64PeepFpdFix(
			xs,
			[]any{
				map[any]any{},
				0,
				0,
				xaBeA64PeepFpdAddrLbls(xs, map[any]any{}),
				func() any { if (pairp(xs) && alEq(alHead(alHead(xs)), alSym("lbl"))) { return nth(1, alHead(xs)) }; return nil }(),
				nil,
			},
			ssm,
			64,
		)
	}
}

// Fold `(cset d cc); (and-r/orr-r xd a b)` into 1-insn `(csel xd other 31 cc)` / `(csinc xd other 31 (inv cc))`
// when `other` is proven boolean (`(zext . 0)` in `ext-m`) and `d` is overwritten or dead in `tail`.
func xaBeA64PeepFoldCsetBitop(ins any, ins1 any, tail any, extM any) any {
	op1 := alHead(ins1)
	if (!(alEq(alHead(ins), alSym("cset")) &&
		(alEq(op1, alSym("and-r")) || alEq(op1, alSym("orr-r"))) &&
		(xaBeA64CcCode(nth(2, ins)) < 14))) {
		return nil
	} else {
		d := nth(1, ins)
		cc := nth(2, ins)
		xd := nth(1, ins1)
		a := nth(2, ins1)
		b := nth(3, ins1)
		other := func() any {
			if (alEqual(a, d) && (!(alEqual(b, d)))) {
				return b
			} else if (alEqual(b, d) && (!(alEqual(a, d)))) {
				return a
			} else {
				return -1
			}
		}()
		if ((d >= 0) &&
			(d <= 28) &&
			(xd >= 0) &&
			(xd <= 28) &&
			(other >= 0) &&
			(other <= 28) &&
			alEqual(xaBeA64PeepRegExt(other, extM), alCons(alSym("zext"), 0)) &&
			((xd == d) || alTruthy(xaBeA64PeepGprDeadInP(tail, d, 16)))) {
			if alEq(op1, alSym("and-r")) {
				return []any{alSym("csel"), xd, other, 31, cc}
			} else {
				return []any{alSym("csinc"), xd, other, 31, xaBeA64InvertCc(cc)}
			}
		} else {
			return nil
		}
	}
}

// Fold two equality compares against constants differing in exactly one bit `(A ^ B == 1 << k)`:
// 1) `cmp r, A; b.eq L; cmp r, B; b.eq L`       -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.eq L`
// 2) `cmp r, A; b.eq L_in; cmp r, B; b.ne L_out; L_in:` -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.ne L_out`
func xaBeA64PeepFoldCmp1bit(r any, a any, r1 any, flagM any, x16OkP any, copyM any) any {
	if ((!alTruthy(x16OkP)) ||
		(flagM == nil) ||
		(r < 0) ||
		(r > 28) ||
		(r == 16) ||
		(a < 0) ||
		(a > 4095) ||
		(!(pairp(r1) && pairp(alTail(r1)) && pairp(alTail(alTail(r1)))))) {
		return nil
	} else {
		b1 := nth(0, r1)
		c2 := nth(1, r1)
		b2 := nth(2, r1)
		tail := alTail(alTail(alTail(r1)))
		if (!(alEq(alHead(b1), alSym("bcond")) &&
			(alEqual(nth(1, b1), "eq") || alEqual(nth(1, b1), "e")) &&
			alEq(alHead(c2), alSym("cmp-i")) &&
			(xaBeA64PeepCpReg(nth(1, c2), copyM) == r) &&
			(nth(2, c2) >= 0) &&
			(nth(2, c2) <= 4095) &&
			alEq(alHead(b2), alSym("bcond")))) {
			return nil
		} else {
			b := nth(2, c2)
			diff := (a ^ b)
			k := func() any { if (diff == 1) { return 0 }; return xaBeA64ImmPow2K(diff) }()
			hi := (a | b)
			l1 := nth(2, b1)
			cc2 := nth(1, b2)
			l2 := nth(2, b2)
			if ((k < 0) || (k > 11) || (hi > 4095)) {
				return nil
			} else {
				orrIns := []any{alSym("orr-bm"), 16, r, (alWrap((64 - k)) & 63), 0}
				cmpIns := []any{alSym("cmp-i"), 16, hi}
				if ((alEqual(cc2, "eq") || alEqual(cc2, "e")) &&
					alEqual(l1, l2) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail, l1, flagM)) &&
					alTruthy(xaBeA64PeepX16DeadTailP(tail, x16OkP, 12))) {
					return alCons(orrIns, alCons(cmpIns, alCons([]any{alSym("bcond"), "eq", l1}, tail)))
				} else if (alEqual(cc2, "ne") &&
					alTruthy(xaBeA64PeepLeadingLblP(tail, l1)) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail, l2, flagM)) &&
					alTruthy(xaBeA64PeepX16DeadTailP(tail, x16OkP, 12))) {
					return alCons(orrIns, alCons(cmpIns, alCons([]any{alSym("bcond"), "ne", l2}, tail)))
				} else {
					return nil
				}
			}
		}
	}
}

// True when `ins` is a straight-line non-flag-touching op safe to factor out of an identical-tail branch diamond.
// local
func xaBeA64PeepTdSOkP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("mov-rr"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("neg-r"), alSym("mvn-r"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("ldr-x"), alSym("ldur-x"), alSym("str-x"), alSym("stur-x"), alSym("fmov-dd"), alSym("fmov-di"), alSym("v-movi0"), alSym("v-mov"):
		return true
	default:
		return nil
	}
}

// True when `ins` is safe inside the hoisted test block `T` of a tail-diamond (no labels, calls, far branches, or frame/TC stores).
// local
func xaBeA64PeepTdTOkP(ins any, tgt any) any {
	op := alHead(ins)
	if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("brk"), alSym("svc"), alSym("hvc"), alSym("smc"), alSym("stp-pre"), alSym("ldp-post"), alSym("bcond-far"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz-far"), alSym("tbnz-far"):
			return true
		default:
			return nil
		}
	}()) {
		return nil
	} else if (alEq(op, alSym("bcond")) ||
		alEq(op, alSym("cbz")) ||
		alEq(op, alSym("cbnz")) ||
		alEq(op, alSym("tbz")) ||
		alEq(op, alSym("tbnz"))) {
		return (!(alEqual(xaBeA64PeepBrTgt(ins), tgt)))
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"):
			return (alEqual(nth(2, ins), 29) || alEqual(nth(2, ins), 28) || alEqual(nth(2, ins), 31))
		case alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"):
			return (alEqual(nth(3, ins), 29) || alEqual(nth(3, ins), 28) || alEqual(nth(3, ins), 31))
		default:
			return nil
		}
	}()) {
		return nil
	} else {
		return true
	}
}

// Extract `(list seq-s ljoin after-mid)` from `r1` matching `S(0..4); (b ljoin); (lbl tgt)`.
// local
func xaBeA64PeepTdTakeS(xs any, tgt any, rem any, acc any) any {
	if (xs == nil) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("b")) &&
		pairp(alTail(xs)) &&
		alEq(alHead(alHead(alTail(xs))), alSym("lbl")) &&
		alEqual(nth(1, alHead(alTail(xs))), tgt) &&
		(!(alEqual(nth(1, alHead(xs)), tgt)))) {
		return []any{reverse(acc), nth(1, alHead(xs)), alTail(alTail(xs))}
	} else if ((rem <= 0) || (!alTruthy(xaBeA64PeepTdSOkP(alHead(xs))))) {
		return nil
	} else {
		return xaBeA64PeepTdTakeS(alTail(xs), tgt, alWrap((rem - 1)), alCons(alHead(xs), acc))
	}
}

// Match exact prefix `seq` at the front of `xs`, returning the suffix after `seq`, or `'no`.
// local
func xaBeA64PeepTdMatchSeq(xs any, seq any) any {
	if (seq == nil) {
		return xs
	} else if ((xs == nil) || (!(alEqual(alHead(xs), alHead(seq))))) {
		return alSym("no")
	} else {
		return xaBeA64PeepTdMatchSeq(alTail(xs), alTail(seq))
	}
}

// Scan `1..6` test insns `T` at `after-mid` for a duplicate `seq-s` followed by `(b ljoin)` or `(lbl ljoin)`.
// local
func xaBeA64PeepTdScanT(xs any, br any, tgt any, seqS any, ljoin any, rem any, tAcc any) any {
	if ((xs == nil) || (rem <= 0) || (!(alTruthy(xaBeA64PeepTdTOkP(alHead(xs), tgt))))) {
		return nil
	} else {
		t1 := alCons(alHead(xs), tAcc)
		nxt := alTail(xs)
		aft := xaBeA64PeepTdMatchSeq(nxt, seqS)
		if ((!(alEq(aft, alSym("no")))) &&
			((pairp(aft) && alEq(alHead(alHead(aft)), alSym("b")) && alEqual(nth(1, alHead(aft)), ljoin)) ||
				alTruthy(xaBeA64PeepLeadingLblP(aft, ljoin)))) {
			if (!(seqS == nil)) {
				return alCons(xaBeA64PeepInvertBr(br, tgt), xaAppendFast(reverse(t1), alCons([]any{alSym("lbl"), tgt}, nxt)))
			} else if alTruthy(xaBeX64PeepLocalLblP(ljoin)) {
				return alCons(xaBeA64PeepInvertBr(br, ljoin), xaAppendFast(reverse(t1), aft))
			} else {
				return nil
			}
		} else {
			return xaBeA64PeepTdScanT(nxt, br, tgt, seqS, ljoin, alWrap((rem - 1)), t1)
		}
	}
}

// True when `xs` (`seq-s` of a tail-diamond) has no upward-exposed read of AArch64 IP0/IP1 scratch `x16`/`x17`
// (mask `196608`), treating `movk` as read+write so factoring `seq-s` below `(lbl tgt)` never leaves `x16`/`x17` live across a label.
// local
func xaBeA64PeepTdSNoX1617UeP(xs any, defd any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		ud := xaBeA64PeepLiveUd(ins, 477630463, 477626369, nil)
		u := (ud & 536870911)
		d := func() any { if alEq(op, alSym("movk")) { return xaBeA64PeepGbit(nth(1, ins)) }; return alShr(ud, 29) }()
		if ((ud == 536870911) || (!(((u & (defd ^ 536870911)) & 196608) == 0))) {
			return nil
		} else {
			return xaBeA64PeepTdSNoX1617UeP(alTail(xs), (defd | d))
		}
	}
}

// Hoist an identical-tail branch diamond (`br L_mid; S; b L_j; L_mid: T; S; (b|lbl) L_j`) into
// `(inv br) L_mid; T; L_mid: S; (b|lbl) L_j`, eliminating duplicate edge copies and an unconditional branch.
func xaBeA64PeepFoldTailDiamond(br any, r1 any, tgt any, refM any, backM any) any {
	if ((refM == nil) ||
		(!alTruthy(xaBeX64PeepLocalLblP(tgt))) ||
		(!(alEqual(alGet(refM, tgt), 1))) ||
		alHas(backM, tgt) ||
		(xaBeA64PeepInvertBr(br, tgt) == nil)) {
		return nil
	} else {
		sp := xaBeA64PeepTdTakeS(r1, tgt, 4, nil)
		if ((sp == nil) || (!(alTruthy(xaBeA64PeepTdSNoX1617UeP(nth(0, sp), 0))))) {
			return nil
		} else {
			return xaBeA64PeepTdScanT(nth(2, sp), br, tgt, nth(0, sp), nth(1, sp), 6, nil)
		}
	}
}

// True when `op` is a vector/word reg-indexed load/store safe for `(idx, 11)` payload-offset sharing (excludes byte `xstr` loads).
// local
func xaBeA64PostIdx11OpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-rd"), alSym("str-rd"), alSym("ldr-rs"), alSym("str-rs"), alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rq"), alSym("str-rq"):
		return true
	default:
		return nil
	}
}

// True when `(add-i 16 base 11); (op rt 16 idx 0)` is an unscaled vector-payload indexed access with non-`x16` base/idx/dest.
// local
func xaBeA64PostIdx11PairP(i0 any, i1 any) any {
	return alAnd(
		alEq(alHead(i0), alSym("add-i")),
		func() any {
			return alAnd(
				alEqual(nth(1, i0), 16),
				func() any {
					return alAnd(
						alEqual(nth(3, i0), 11),
						func() any {
							return alAnd(
								func() any {
									b := nth(2, i0)
									return ((b >= 0) && (b <= 28) && (!(b == 16)))
								}(),
								func() any {
									return alAnd(
										xaBeA64PostIdx11OpP(alHead(i1)),
										func() any {
											return alAnd(
												alEqual(nth(2, i1), 16),
												func() any {
													return alAnd(
														alEqual(nth(4, i1), 0),
														func() any {
															return alAnd(
																func() any {
																	idx := nth(3, i1)
																	return ((idx >= 0) && (idx <= 28) && (!(idx == 16)))
																}(),
																func() any {
																	return ((!(alTruthy(func() any {
																			__xar_case_k := alHead(i1)
																			switch __xar_case_k {
																			case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("str-rx"), alSym("str-rw"):
																				return true
																			default:
																				return nil
																			}
																		}()))) ||
																		(!(alEqual(nth(1, i1), 16))))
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

// Collect a straight-line run of instructions sharing `(add-i 16 idx 11)` across `>= 2` `(add-i 16 base 11); (op rt 16 idx 0)` pairs.
// Returns `(list cnt rev-out tail)` where `rev-out` holds rewritten instructions (after the leading `(add-i 16 idx 11)`).
// local
func xaBeA64PostIdx11Run(xs any, idx any, cnt any, revOut any) any {
	if (xs == nil) {
		return []any{cnt, revOut, nil}
	} else if (pairp(alTail(xs)) &&
		alTruthy(xaBeA64PostIdx11PairP(alHead(xs), alHead(alTail(xs)))) &&
		alEqual(nth(3, alHead(alTail(xs))), idx)) {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		ni1 := []any{alHead(i1), nth(1, i1), nth(2, i0), 16, 0}
		tail := alTail(alTail(xs))
		killsIdx := alAnd(
			func() any {
				__xar_case_k := alHead(i1)
				switch __xar_case_k {
				case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"):
					return true
				default:
					return nil
				}
			}(),
			func() any {
				return alEqual(nth(1, i1), idx)
			},
		)
		if alTruthy(killsIdx) {
			return []any{alWrap((cnt + 1)), alCons(ni1, revOut), tail}
		} else {
			return xaBeA64PostIdx11Run(tail, idx, alWrap((cnt + 1)), alCons(ni1, revOut))
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		ud := xaBeA64PeepLiveUd(ins, 477630463, 477626369, nil)
		u := (ud & 536870911)
		d := func() any { if alEq(op, alSym("movk")) { return xaBeA64PeepGbit(nth(1, ins)) }; return alShr(ud, 29) }()
		if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk")) ||
			alEq(op, alSym("svc")) ||
			(!(((u | d) & 65536) == 0)) ||
			(!((d & xaBeA64PeepGbit(idx)) == 0))) {
			return []any{cnt, revOut, xs}
		} else {
			return xaBeA64PostIdx11Run(alTail(xs), idx, cnt, alCons(ins, revOut))
		}
	}
}

// Share `(add-i 16 idx 11)` across multi-array indexed vector loads/stores within one basic block `fwd` (live-out `lout`).
func xaBeA64PostShareIdx11Blk(fwd any, lout any, acc any, chg any) any {
	if (fwd == nil) {
		return alCons(chg, reverse(acc))
	} else if (pairp(alTail(fwd)) && alTruthy(xaBeA64PostIdx11PairP(alHead(fwd), alHead(alTail(fwd))))) {
		idx := nth(3, alHead(alTail(fwd)))
		run := xaBeA64PostIdx11Run(fwd, idx, 0, nil)
		cnt := nth(0, run)
		revOut := nth(1, run)
		tail := nth(2, run)
		if ((cnt >= 2) && alTruthy(xaBeA64PostX16DeadBlkP(tail, lout))) {
			return xaBeA64PostShareIdx11Blk(
				tail,
				lout,
				xaAppendFast(revOut, alCons([]any{alSym("add-i"), 16, idx, 11}, acc)),
				true,
			)
		} else {
			return xaBeA64PostShareIdx11Blk(alTail(fwd), lout, alCons(alHead(fwd), acc), chg)
		}
	} else {
		return xaBeA64PostShareIdx11Blk(alTail(fwd), lout, alCons(alHead(fwd), acc), chg)
	}
}

// True when `mid` is flag-neutral, straight-line, and neither reads nor writes GPR bit `rbit` (and never writes `extra-wbit`).
// local
func xaBeA64PostCsetMidOkP(mid any, rbit any, extraWbit any) any {
	op := alHead(mid)
	if (alTruthy(xaBeA64PeepFlagSinkP(op)) ||
		alTruthy(xaBeA64PeepFlagReaderP(op)) ||
		alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("br"), alSym("ret"), alSym("brk"), alSym("svc"), alSym("hvc"), alSym("smc"), alSym("adcs"), alSym("adc"), alSym("msr-sysreg"):
				return true
			default:
				return nil
			}
		}())) {
		return nil
	} else {
		ud := xaBeA64PeepLiveUd(mid, 477630463, 477626369, nil)
		u := (ud & 536870911)
		d := alShr(ud, 29)
		return ((((u | d) & rbit) == 0) && ((extraWbit == 0) || ((d & extraWbit) == 0)))
	}
}

// Scan backward up to `fuel` neutral instructions in `rev-tail` for `(cset r cc)` or 1-bit `(and-bm r rn immr 0)`.
// Returns `(cons new-br-op remaining-rev-without-def)` or nil.
// local
func xaBeA64PostFindCsetDef(revTail any, bop any, r any, rbit any, tgt any, fuel any, midsFwd any) any {
	if ((revTail == nil) || (fuel < 0)) {
		return nil
	} else {
		ins := alHead(revTail)
		op := alHead(ins)
		if (alEq(op, alSym("cset")) && alEqual(nth(1, ins), r) && (xaBeA64CcCode(nth(2, ins)) < 14)) {
			cc := func() any { if alEq(bop, alSym("cbz")) { return xaBeA64InvertCc(nth(2, ins)) }; return nth(2, ins) }()
			return alCons([]any{alSym("bcond"), cc, tgt}, xaRevPrepend(midsFwd, alTail(revTail)))
		} else if (alEq(op, alSym("and-bm")) &&
			alEqual(nth(1, ins), r) &&
			alEqual(nth(4, ins), 0) &&
			(nth(2, ins) < 31) &&
			((midsFwd == nil) ||
				((nth(2, ins) >= 0) &&
					(nth(2, ins) <= 28) &&
					alTruthy(xaBeA64PostMidsNoWriteP(midsFwd, xaBeA64PeepGbit(nth(2, ins))))))) {
			bit := (alWrap((64 - nth(3, ins))) & 63)
			return alCons([]any{
				func() any { if alEq(bop, alSym("cbz")) { return alSym("tbz") }; return alSym("tbnz") }(),
				nth(2, ins),
				bit,
				tgt,
			}, xaRevPrepend(midsFwd, alTail(revTail)))
		} else if ((fuel > 0) && alTruthy(xaBeA64PostCsetMidOkP(ins, rbit, 0))) {
			return xaBeA64PostFindCsetDef(
				alTail(revTail),
				bop,
				r,
				rbit,
				tgt,
				alWrap((fuel - 1)),
				alCons(ins, midsFwd),
			)
		} else {
			return nil
		}
	}
}

// True when no instruction in `mids` writes any GPR in bitmask `wbit`.
// local
func xaBeA64PostMidsNoWriteP(mids any, wbit any) any {
	if ((mids == nil) || (wbit == 0)) {
		return true
	} else if alTruthy(func() any {
		m := alHead(mids)
		ud := xaBeA64PeepLiveUd(m, 477630463, 477626369, nil)
		d := func() any {
			if alEq(alHead(m), alSym("movk")) {
				return xaBeA64PeepGbit(nth(1, m))
			} else if (ud == 536870911) {
				return 536870911
			} else {
				return alShr(ud, 29)
			}
		}()
		return (!((d & wbit) == 0))
	}()) {
		return nil
	} else {
		return xaBeA64PostMidsNoWriteP(alTail(mids), wbit)
	}
}

// True when NZCV flags are proven dead entering the fallthrough block `next-fwd` (`nil` = end of function).
// local
func xaBeA64PostFlagsDeadFtP(nextFwd any, flagM any) any {
	if (nextFwd == nil) {
		return true
	} else if alEq(alHead(alHead(nextFwd)), alSym("lbl")) {
		l := nth(1, alHead(nextFwd))
		return alOr(
			((!(flagM == nil)) && alHas(flagM, l)),
			func() any {
				return xaBeA64PeepFlagsDeadBlkP(xaBeA64PeepFirstNonlblTail(nextFwd), flagM, 16)
			},
		)
	} else {
		return xaBeA64PeepFlagsDeadBlkP(nextFwd, flagM, 16)
	}
}

// Advance 29-bit `b1` (`{0, 1}` boolean) GPR bitmask across one AArch64 IR instruction `ins`.
// local
func xaBeA64PostB1Step(ins any, b1m any) any {
	op := alHead(ins)
	ud := xaBeA64PeepLiveUd(ins, 477630463, 477626369, nil)
	d := func() any {
		if alEq(op, alSym("movk")) {
			return xaBeA64PeepGbit(nth(1, ins))
		} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
			return (alShr(ud, 29) | 262144)
		} else if (ud == 536870911) {
			return 536870911
		} else {
			return alShr(ud, 29)
		}
	}()
	b1a := (b1m & (536870911 ^ d))
	if (alEq(op, alSym("cset")) && (nth(1, ins) < 29)) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if (alEq(op, alSym("movz")) &&
		(nth(1, ins) < 29) &&
		(nth(3, ins) == 0) &&
		(nth(2, ins) >= 0) &&
		(nth(2, ins) <= 1)) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if (alEq(op, alSym("and-bm")) && (nth(1, ins) < 29) && (nth(3, ins) == 0) && (nth(4, ins) == 0)) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if (alEq(op, alSym("eor-bm")) &&
		(nth(1, ins) < 29) &&
		(nth(3, ins) == 0) &&
		(nth(4, ins) == 0) &&
		(nth(2, ins) < 29) &&
		(!((b1m & xaBeA64PeepGbit(nth(2, ins))) == 0))) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if (alEq(op, alSym("mov-rr")) &&
		(nth(1, ins) < 29) &&
		(nth(2, ins) < 29) &&
		(!((b1m & xaBeA64PeepGbit(nth(2, ins))) == 0))) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if (alEq(op, alSym("and-r")) &&
		(nth(1, ins) < 29) &&
		(((nth(2, ins) < 29) && (!((b1m & xaBeA64PeepGbit(nth(2, ins))) == 0))) ||
			((nth(3, ins) < 29) && (!((b1m & xaBeA64PeepGbit(nth(3, ins))) == 0))))) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if ((alEq(op, alSym("orr-r")) || alEq(op, alSym("eor-r"))) &&
		(nth(1, ins) < 29) &&
		(nth(2, ins) < 29) &&
		(nth(3, ins) < 29) &&
		(!((b1m & xaBeA64PeepGbit(nth(2, ins))) == 0)) &&
		(!((b1m & xaBeA64PeepGbit(nth(3, ins))) == 0))) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if (alEq(op, alSym("csel")) &&
		(nth(1, ins) < 29) &&
		((nth(2, ins) == 31) || ((nth(2, ins) < 29) && (!((b1m & xaBeA64PeepGbit(nth(2, ins))) == 0)))) &&
		((nth(3, ins) == 31) || ((nth(3, ins) < 29) && (!((b1m & xaBeA64PeepGbit(nth(3, ins))) == 0))))) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else if (alEq(op, alSym("csinc")) &&
		(nth(1, ins) < 29) &&
		(nth(3, ins) == 31) &&
		((nth(2, ins) == 31) || ((nth(2, ins) < 29) && (!((b1m & xaBeA64PeepGbit(nth(2, ins))) == 0))))) {
		return (b1a | xaBeA64PeepGbit(nth(1, ins)))
	} else {
		return b1a
	}
}

// Track `b1` (`{0, 1}`) GPR bitmask forward over `n` instructions of `fwd`.
// local
func xaBeA64PostB1Mask(fwd any, n any, b1m any) any {
	if ((fwd == nil) || (n <= 0)) {
		return b1m
	} else {
		return xaBeA64PostB1Mask(alTail(fwd), alWrap((n - 1)), xaBeA64PostB1Step(alHead(fwd), b1m))
	}
}

// Meet outgoing `b1` mask `out` into successor block `sid` of map `bm` (first visit sets `out`, else bitwise AND).
// local
func xaBeA64PostB1Meet(bm any, sid any, out any, chg any) any {
	if ((sid == nil) || (sid < 0)) {
		return alCons(chg, bm)
	} else {
		prev := alGet(bm, sid)
		if (prev == nil) {
			return alCons(true, alPut(bm, sid, out))
		} else if ((prev & out) == prev) {
			return alCons(chg, bm)
		} else {
			return alCons(true, alPut(bm, sid, (prev & out)))
		}
	}
}

// Meet `out` into all local branch targets `tgts` via `lbl-m`.
// local
func xaBeA64PostB1MeetTgts(tgts any, lblM any, out any, bm any, chg any) any {
	if (tgts == nil) {
		return alCons(chg, bm)
	} else {
		sid := alGet(lblM, alHead(tgts))
		r := xaBeA64PostB1Meet(bm, sid, out, chg)
		return xaBeA64PostB1MeetTgts(alTail(tgts), lblM, out, alTail(r), alHead(r))
	}
}

// One forward sweep of cross-block `b1` dataflow across `bvec[i..n)`.
// local
func xaBeA64PostB1Sweep(bvec any, i any, n any, lblM any, bm any, chg any) any {
	if (i >= n) {
		return alCons(chg, bm)
	} else {
		cur := alGet(bm, i)
		if (cur == nil) {
			return xaBeA64PostB1Sweep(bvec, alWrap((i + 1)), n, lblM, bm, chg)
		} else {
			blk := alVecRef(bvec, i)
			fwd := reverse(nth(1, blk))
			out := xaBeA64PostB1Mask(fwd, xaListLen(fwd), cur)
			r1 := func() any { if (alTruthy(nth(6, blk)) && (alWrap((i + 1)) < n)) { return xaBeA64PostB1Meet(bm, alWrap((i + 1)), out, chg) }; return alCons(chg, bm) }()
			r2 := xaBeA64PostB1MeetTgts(nth(4, blk), lblM, out, alTail(r1), alHead(r1))
			return xaBeA64PostB1Sweep(bvec, alWrap((i + 1)), n, lblM, alTail(r2), alHead(r2))
		}
	}
}

// Bounded forward fixpoint solving per-block entry `b1` (`{0, 1}`) GPR bitmasks (`bm[0] = 0`);
// fails closed to `nil` (empty masks) if the iteration bound expires before convergence.
func xaBeA64PostB1Solve(bvec any, lblM any, bm any, rem any) any {
	if (rem <= 0) {
		return nil
	} else {
		r := xaBeA64PostB1Sweep(bvec, 0, alLen(bvec), lblM, bm, nil)
		if alTruthy(alHead(r)) {
			return xaBeA64PostB1Solve(bvec, lblM, alTail(r), alWrap((rem - 1)))
		} else {
			return alTail(r)
		}
	}
}

// Compute forward list of per-instruction `live-after` GPR bitmasks from reversed block instructions `rev-ins` and `lout`.
// local
func xaBeA64PostLiveAfter(revIns any, live any, callUseM any, acc any) any {
	if (revIns == nil) {
		return acc
	} else {
		ins := alHead(revIns)
		ud := xaBeA64PeepLiveUd(ins, 477630463, 477626369, callUseM)
		u := (ud & 536870911)
		d := alShr(ud, 29)
		lprev := (u | (live & (536870911 ^ d)))
		return xaBeA64PostLiveAfter(alTail(revIns), lprev, callUseM, alCons(live, acc))
	}
}

// Try exact-liveness `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`.
// local
func xaBeA64PostTryAsr63Neg(i0 any, i1 any, i2 any, la2 any) any {
	if (!(alEq(alHead(i0), alSym("sbfm")) &&
		alEqual(nth(3, i0), 63) &&
		alEqual(nth(4, i0), 63) &&
		alEq(alHead(i1), alSym("eor-r")) &&
		alEq(alHead(i2), alSym("sub-r")))) {
		return nil
	} else {
		d := nth(1, i0)
		s := nth(2, i0)
		xd := nth(1, i1)
		a := nth(2, i1)
		b := nth(3, i1)
		x := func() any {
			if (alEqual(a, d) && (!(alEqual(b, d)))) {
				return b
			} else if (alEqual(b, d) && (!(alEqual(a, d)))) {
				return a
			} else {
				return -1
			}
		}()
		if ((d >= 0) &&
			(d <= 28) &&
			(s >= 0) &&
			(s <= 28) &&
			(xd >= 0) &&
			(xd <= 28) &&
			(x >= 0) &&
			(x <= 28) &&
			(!(xd == d)) &&
			(!(xd == s)) &&
			alEqual(nth(1, i2), xd) &&
			alEqual(nth(2, i2), xd) &&
			alEqual(nth(3, i2), d) &&
			((la2 & xaBeA64PeepGbit(d)) == 0)) {
			return []any{[]any{alSym("eor-r-asr"), xd, x, s, 63}, []any{alSym("sub-r-asr"), xd, xd, s, 63}}
		} else {
			return nil
		}
	}
}

// Intra-block exact-liveness fold of:
// 1) `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
// 2) `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`;
// 3) `(ubfm/sbfm d s ...); (alu/cmp/tst ...)` -> shifted-reg op when `d` is dead in `live-after`.
// local
func xaBeA64PostCsetBitopLoop(fwd any, lafts any, b1m any, acc any, chg any) any {
	if (fwd == nil) {
		return alCons(chg, reverse(acc))
	} else if (pairp(alTail(fwd)) &&
		alEq(alHead(alHead(fwd)), alSym("cset")) &&
		alTruthy(func() any {
			op1 := alHead(alHead(alTail(fwd)))
			return (alEq(op1, alSym("and-r")) || alEq(op1, alSym("orr-r")))
		}())) {
		i0 := alHead(fwd)
		i1 := alHead(alTail(fwd))
		d := nth(1, i0)
		cc := nth(2, i0)
		op1 := alHead(i1)
		xd := nth(1, i1)
		a := nth(2, i1)
		b := nth(3, i1)
		other := func() any {
			if (alEqual(a, d) && (!(alEqual(b, d)))) {
				return b
			} else if (alEqual(b, d) && (!(alEqual(a, d)))) {
				return a
			} else {
				return -1
			}
		}()
		la1 := alHead(alTail(lafts))
		if ((d >= 0) &&
			(d <= 28) &&
			(xd >= 0) &&
			(xd <= 28) &&
			(other >= 0) &&
			(other <= 28) &&
			(xaBeA64CcCode(cc) < 14) &&
			(!((b1m & xaBeA64PeepGbit(other)) == 0)) &&
			((xd == d) || ((la1 & xaBeA64PeepGbit(d)) == 0))) {
			ni := func() any { if alEq(op1, alSym("and-r")) { return []any{alSym("csel"), xd, other, 31, cc} }; return []any{alSym("csinc"), xd, other, 31, xaBeA64InvertCc(cc)} }()
			b1n := xaBeA64PostB1Step(ni, b1m)
			return xaBeA64PostCsetBitopLoop(alTail(alTail(fwd)), alTail(alTail(lafts)), b1n, alCons(ni, acc), true)
		} else {
			return xaBeA64PostCsetBitopLoop(
				alTail(fwd),
				alTail(lafts),
				xaBeA64PostB1Step(i0, b1m),
				alCons(i0, acc),
				chg,
			)
		}
	} else if (pairp(alTail(fwd)) &&
		pairp(alTail(alTail(fwd))) &&
		alEq(alHead(alHead(fwd)), alSym("sbfm")) &&
		alTruthy(func() any {
			an := xaBeA64PostTryAsr63Neg(
				alHead(fwd),
				alHead(alTail(fwd)),
				alHead(alTail(alTail(fwd))),
				alHead(alTail(alTail(lafts))),
			)
			return (!(an == nil))
		}())) {
		an := xaBeA64PostTryAsr63Neg(
			alHead(fwd),
			alHead(alTail(fwd)),
			alHead(alTail(alTail(fwd))),
			alHead(alTail(alTail(lafts))),
		)
		b1a := xaBeA64PostB1Step(nth(0, an), b1m)
		b1b := xaBeA64PostB1Step(nth(1, an), b1a)
		return xaBeA64PostCsetBitopLoop(
			alTail(alTail(alTail(fwd))),
			alTail(alTail(alTail(lafts))),
			b1b,
			alCons(nth(1, an), alCons(nth(0, an), acc)),
			true,
		)
	} else if (pairp(alTail(fwd)) &&
		(alEq(alHead(alHead(fwd)), alSym("ubfm")) || alEq(alHead(alHead(fwd)), alSym("sbfm"))) &&
		(nth(1, alHead(fwd)) >= 0) &&
		(nth(1, alHead(fwd)) <= 28) &&
		alTruthy(func() any {
			d := nth(1, alHead(fwd))
			la1 := alHead(alTail(lafts))
			deadP := ((la1 & xaBeA64PeepGbit(d)) == 0)
			return (!(xaBeA64PeepFoldShiftAluCore(alHead(fwd), alHead(alTail(fwd)), deadP) == nil))
		}())) {
		d := nth(1, alHead(fwd))
		deadP := ((alHead(alTail(lafts)) & xaBeA64PeepGbit(d)) == 0)
		ni := xaBeA64PeepFoldShiftAluCore(alHead(fwd), alHead(alTail(fwd)), deadP)
		return xaBeA64PostCsetBitopLoop(
			alTail(alTail(fwd)),
			alTail(alTail(lafts)),
			xaBeA64PostB1Step(ni, b1m),
			alCons(ni, acc),
			true,
		)
	} else {
		return xaBeA64PostCsetBitopLoop(
			alTail(fwd),
			alTail(lafts),
			xaBeA64PostB1Step(alHead(fwd), b1m),
			alCons(alHead(fwd), acc),
			chg,
		)
	}
}

// Rewrite one basic block's `cset` idioms using exact CFG liveness `lout` and cross-block `b1-in`:
// 1) intra-block `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
// 2) tail `(cset r cc)` / 1-bit `(and-bm r ...)` + 0..4 neutral insns + `(cbz/cbnz r tgt)` -> `bcond`/`tbz`/`tbnz`;
// 3) tail `(cset d cc); (tst-r other d); (bcond eq/ne tgt)` -> `(ccmp-i other 0 4 cc); (bcond eq/ne tgt)`.
func xaBeA64PostRwBlkTailEx(revIns any, lout any, b1In any, nextFwd any, flagM any, callUseM any) any {
	if (!(pairp(revIns) && pairp(alTail(revIns)))) {
		return alCons(nil, revIns)
	} else {
		fwd0 := reverse(revIns)
		lafts := xaBeA64PostLiveAfter(revIns, lout, callUseM, nil)
		cr := xaBeA64PostCsetBitopLoop(fwd0, lafts, b1In, nil, nil)
		chg0 := alHead(cr)
		rev1 := func() any { if alTruthy(chg0) { return reverse(alTail(cr)) }; return revIns }()
		br := alHead(rev1)
		bop := alHead(br)
		if (!pairp(alTail(rev1))) {
			return alCons(chg0, rev1)
		} else if (alEq(bop, alSym("cbz")) || alEq(bop, alSym("cbnz"))) {
			r := nth(1, br)
			tgt := nth(2, br)
			rbit := xaBeA64PeepGbit(r)
			if ((r >= 0) && (r <= 28) && ((lout & rbit) == 0)) {
				hit := xaBeA64PostFindCsetDef(alTail(rev1), bop, r, rbit, tgt, 4, nil)
				if (hit == nil) {
					return alCons(chg0, rev1)
				} else {
					return alCons(true, alCons(alHead(hit), alTail(hit)))
				}
			} else {
				return alCons(chg0, rev1)
			}
		} else if (alEq(bop, alSym("bcond")) &&
			(alEqual(nth(1, br), "eq") || alEqual(nth(1, br), "e") || alEqual(nth(1, br), "ne")) &&
			(!(flagM == nil)) &&
			pairp(alTail(alTail(rev1))) &&
			alEq(alHead(alHead(alTail(rev1))), alSym("tst-r")) &&
			alEq(alHead(alHead(alTail(alTail(rev1)))), alSym("cset"))) {
			tst := alHead(alTail(rev1))
			cs := alHead(alTail(alTail(rev1)))
			d := nth(1, cs)
			cc := nth(2, cs)
			a := nth(1, tst)
			b := nth(2, tst)
			other := func() any {
				if (alEqual(a, d) && (!(alEqual(b, d)))) {
					return b
				} else if (alEqual(b, d) && (!(alEqual(a, d)))) {
					return a
				} else {
					return -1
				}
			}()
			tgt := nth(2, br)
			if ((d >= 0) &&
				(d <= 28) &&
				(other >= 0) &&
				(other <= 28) &&
				(xaBeA64CcCode(cc) < 14) &&
				((lout & xaBeA64PeepGbit(d)) == 0) &&
				((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || alHas(flagM, tgt)) &&
				alTruthy(xaBeA64PostFlagsDeadFtP(nextFwd, flagM)) &&
				alTruthy(func() any {
					fwd1 := func() any { if alTruthy(chg0) { return alTail(cr) }; return fwd0 }()
					b1m := xaBeA64PostB1Mask(fwd1, alWrap((xaListLen(fwd1) - 3)), b1In)
					return (!((b1m & xaBeA64PeepGbit(other)) == 0))
				}())) {
				return alCons(true, alCons(br, alCons([]any{alSym("ccmp-i"), other, 0, 4, cc}, alTail(alTail(alTail(rev1))))))
			} else {
				return alCons(chg0, rev1)
			}
		} else {
			return alCons(chg0, rev1)
		}
	}
}

