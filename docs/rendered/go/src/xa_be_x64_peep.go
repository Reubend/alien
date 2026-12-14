// [Alien pure view (go) | 156 fns, 0 structs | 0 effectful]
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

// Lookup integer key `k` in peephole alist `al`, returning its cdr or nil.
func xaBeX64PeepAlGet(k any, al any) any {
	if (al == nil) {
		return nil
	} else if (alHead(alHead(al)) == k) {
		return alTail(alHead(al))
	} else {
		return xaBeX64PeepAlGet(k, alTail(al))
	}
}

// Return true if GPR `r` appears as destination or source in register-copy alist `al`.
func xaBeX64PeepAlHasCopyP(r any, al any) any {
	if (al == nil) {
		return nil
	} else if ((alHead(alHead(al)) == r) || (alTail(alHead(al)) == r)) {
		return true
	} else {
		return xaBeX64PeepAlHasCopyP(r, alTail(al))
	}
}

// Tail-recursively remove GPR `r` from copy alist `al`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
func xaBeX64PeepAlDelCopyLoop(r any, al any, peer any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		if ((alHead(p) == r) || (alTail(p) == r)) {
			other := func() any { if (alHead(p) == r) { return alTail(p) }; return alHead(p) }()
			if (other == r) {
				return xaBeX64PeepAlDelCopyLoop(r, alTail(al), peer, acc)
			} else if (peer < 0) {
				return xaBeX64PeepAlDelCopyLoop(r, alTail(al), other, acc)
			} else if (other == peer) {
				return xaBeX64PeepAlDelCopyLoop(r, alTail(al), peer, acc)
			} else {
				return xaBeX64PeepAlDelCopyLoop(r, alTail(al), peer, alCons(alCons(other, peer), acc))
			}
		} else {
			return xaBeX64PeepAlDelCopyLoop(r, alTail(al), peer, alCons(p, acc))
		}
	}
}

// Remove all register-copy cache entries involving GPR `r` (zero-alloc when absent), preserving transitive peer links.
func xaBeX64PeepAlDelCopy(r any, al any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeX64PeepAlHasCopyP(r, al))))) {
		return al
	} else {
		return xaBeX64PeepAlDelCopyLoop(r, al, -1, acc)
	}
}

// Return true if GPR `r` appears as result or input in cached `and`-mask alist `al`.
func xaBeX64PeepAlHasAndP(r any, al any) any {
	if (al == nil) {
		return nil
	} else if ((alHead(alHead(al)) == r) || (alHead(alTail(alHead(al))) == r)) {
		return true
	} else {
		return xaBeX64PeepAlHasAndP(r, alTail(al))
	}
}

// Tail-recursively filter cached `and`-mask facts involving GPR `r`.
func xaBeX64PeepAlDelAndLoop(r any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		return xaBeX64PeepAlDelAndLoop(
			r,
			alTail(al),
			func() any { if ((alHead(p) == r) || (alHead(alTail(p)) == r)) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Remove all cached `and`-mask facts involving GPR `r` (zero-alloc when absent).
func xaBeX64PeepAlDelAnd(r any, al any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeX64PeepAlHasAndP(r, al))))) {
		return al
	} else {
		return xaBeX64PeepAlDelAndLoop(r, al, acc)
	}
}

// Return true if any stack-slot cache entry currently maps to GPR `r`.
func xaBeX64PeepAlHasSlotRegP(r any, al any) any {
	if (al == nil) {
		return nil
	} else if (alTail(alHead(al)) == r) {
		return true
	} else {
		return xaBeX64PeepAlHasSlotRegP(r, alTail(al))
	}
}

// Tail-recursively filter stack-slot cache entries whose cached value resides in GPR `r`.
func xaBeX64PeepAlDelSlotRegLoop(r any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		return xaBeX64PeepAlDelSlotRegLoop(
			r,
			alTail(al),
			func() any { if (alTail(p) == r) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Find another live GPR aliased to `r` in copy alist `cm`, or -1.
// local
func xaBeX64PeepCopyPeer(r any, cm any) any {
	if (cm == nil) {
		return -1
	} else if (alHead(alHead(cm)) == r) {
		return alTail(alHead(cm))
	} else if (alTail(alHead(cm)) == r) {
		return alHead(alHead(cm))
	} else {
		return xaBeX64PeepCopyPeer(r, alTail(cm))
	}
}

// Rewrite stack-slot entries cached in `r` to peer GPR `p`.
// local
func xaBeX64PeepAlXferSlotLoop(r any, p any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		e := alHead(al)
		return xaBeX64PeepAlXferSlotLoop(
			r,
			p,
			alTail(al),
			alCons(func() any { if (alTail(e) == r) { return alCons(alHead(e), p) }; return e }(), acc),
		)
	}
}

// Transfer stack-slot entries cached in `r` to a live copy peer in `cm`, else drop them (zero-alloc when absent).
// local
func xaBeX64PeepAlXferSlotReg(r any, cm any, sm any) any {
	if ((sm == nil) || (!(alTruthy(xaBeX64PeepAlHasSlotRegP(r, sm))))) {
		return sm
	} else {
		p := func() any { if (cm == nil) { return -1 }; return xaBeX64PeepCopyPeer(r, cm) }()
		if ((p >= 0) && (!(p == 4)) && (!(p == 5))) {
			return xaBeX64PeepAlXferSlotLoop(r, p, sm, nil)
		} else {
			return xaBeX64PeepAlDelSlotRegLoop(r, sm, nil)
		}
	}
}

// Invalidate stack-slot cache entries whose cached value resides in GPR `r` (zero-alloc when absent).
func xaBeX64PeepAlDelSlotReg(r any, al any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeX64PeepAlHasSlotRegP(r, al))))) {
		return al
	} else {
		return xaBeX64PeepAlDelSlotRegLoop(r, al, acc)
	}
}

// Return true if frame offset `off` is present in stack-slot cache `al`.
func xaBeX64PeepAlHasSlotOffP(off any, al any) any {
	if (al == nil) {
		return nil
	} else if (alHead(alHead(al)) == off) {
		return true
	} else {
		return xaBeX64PeepAlHasSlotOffP(off, alTail(al))
	}
}

// Tail-recursively filter the stack-slot cache entry for frame offset `off`.
func xaBeX64PeepAlDelSlotOffLoop(off any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		return xaBeX64PeepAlDelSlotOffLoop(
			off,
			alTail(al),
			func() any { if (alHead(p) == off) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Invalidate the stack-slot cache entry for frame offset `off` (zero-alloc when absent).
func xaBeX64PeepAlDelSlotOff(off any, al any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeX64PeepAlHasSlotOffP(off, al))))) {
		return al
	} else {
		return xaBeX64PeepAlDelSlotOffLoop(off, al, acc)
	}
}

// Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
func xaBeX64PeepAlDelSlotOverlap(off any, w any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		k := alHead(p)
		if ((alWrap((k + w)) > off) && (k < alWrap((off + w)))) {
			return xaBeX64PeepAlDelSlotOverlap(off, w, alTail(al), acc)
		} else {
			return xaBeX64PeepAlDelSlotOverlap(off, w, alTail(al), alCons(p, acc))
		}
	}
}

// Drops leading local labels that no jump references (fallthrough-only block entries) from an IR suffix
// (`ref-m` is the `(referenced-labels . flag-users)` pair of `xa-be-x64-peep-label-info`).
func xaBeX64PeepSkipUnrefLbls(xs any, refM any) any {
	if (pairp(xs) &&
		(alHead(alHead(xs)) == 0) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs)))) &&
		(!(alHas(alHead(refM), nth(1, alHead(xs)))))) {
		return xaBeX64PeepSkipUnrefLbls(alTail(xs), refM)
	} else {
		return xs
	}
}

// Return true if `lbl` is a function-local label (numeric ID or `.L`-prefixed string).
func xaBeX64PeepLocalLblP(lbl any) any {
	return (numberp(lbl) ||
		(stringp(lbl) && (alLen(lbl) >= 2) && (alAt(lbl, 0) == 46) && (alAt(lbl, 1) == 76)))
}

// Record a predecessor fact once. Any disagreement (including an unknown input) is absorbing.
// local
func xaBeX64PeepNotePred(m any, lbl any, fact any) any {
	old := alGet(m, lbl)
	if alEq(old, alSym("bad")) {
		return m
	} else if (old == nil) {
		return alPut(m, lbl, fact)
	} else if alEqual(old, fact) {
		return m
	} else {
		return alPut(m, lbl, alSym("bad"))
	}
}

// A single predecessor can supply either a slot store or a register copy, never both.
// local
func xaBeX64PeepPredFact(ins any) any {
	if (ins == nil) {
		return alSym("bad")
	} else if ((alHead(ins) == 3) && (alHead(alTail(ins)) == 5) && (nth(2, ins) < 0) && (!(nth(3, ins) == 5))) {
		return alCons(alSym("slot"), alCons(nth(2, ins), nth(3, ins)))
	} else if (alHead(ins) == 1) {
		d := alHead(alTail(ins))
		src := nth(2, ins)
		if ((d == src) || (d == 4) || (d == 5) || (src == 4) || (src == 5)) {
			return alSym("bad")
		} else {
			return alCons(alSym("copy"), alCons(d, src))
		}
	} else {
		return alSym("bad")
	}
}

// Collect refs, flags, back edges, and a uniform predecessor fact for each local target.
// A target with mixed or unknown inputs gets no fact, just as with separate store/copy tables.
// The labels already passed live in a bit table over the span of the fixnum labels `xs` defines when `seen` starts
// empty and the span is at most 65536 (`xa-be-x64-peep-label-info-bs`), else in the `seen` map.
func xaBeX64PeepLabelInfoR2(xs any, refM any, flagM any, seen any, backM any, predM any, prevIns any) any {
	rg := func() any { if (alLen(seen) == 0) { return xaBeX64PeepDefLblSpan(xs, 0, 0, nil) }; return nil }()
	res := func() any {
		if ((rg == nil) || (alWrap((alTail(rg) - alHead(rg))) > 65535)) {
			return xaBeX64PeepLabelInfoM(xs, refM, flagM, seen, backM, predM, prevIns)
		} else {
			return xaBeX64PeepLabelInfoBs(
				xs,
				refM,
				flagM,
				i64VecMake(alWrap((alWrap((alTail(rg) - alHead(rg))) + 1)), 0),
				alHead(rg),
				alTail(rg),
				seen,
				backM,
				predM,
				prevIns,
			)
		}
	}()
	return []any{nth(0, res), nth(1, res), nth(2, res), xaBeX64PeepColdClobs(xs, refM, nth(3, res))}
}

// `(lo . hi)` of the fixnum labels that label instructions of `xs` define, or nil when there are none.
func xaBeX64PeepDefLblSpan(xs any, lo any, hi any, found any) any {
	if (xs == nil) {
		if alTruthy(found) {
			return alCons(lo, hi)
		} else {
			return nil
		}
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 0) && numberp(alHead(alTail(ins)))) {
			l := alHead(alTail(ins))
			if alTruthy(found) {
				return xaBeX64PeepDefLblSpan(
					alTail(xs),
					func() any { if (l < lo) { return l }; return lo }(),
					func() any { if (l > hi) { return l }; return hi }(),
					true,
				)
			} else {
				return xaBeX64PeepDefLblSpan(alTail(xs), l, l, true)
			}
		} else {
			return xaBeX64PeepDefLblSpan(alTail(xs), lo, hi, found)
		}
	}
}

// xa-be-x64-peep-label-info-m with the passed fixnum labels `lo..hi` marked in slot `l - lo` of `sb`, filled in place
// (other labels go to the `seen` map).
// local
// !unique: sb: !i64-vec
func xaBeX64PeepLabelInfoBs(xs any, refM any, flagM any, sb []int64, lo int64, hi int64, seen any, backM any, predM any, prevIns any) any {
	if (xs == nil) {
		return []any{refM, flagM, backM, predM}
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			l := alHead(alTail(ins))
			inP := (numberp(l) && (l >= lo) && (l <= hi))
			return xaBeX64PeepLabelInfoBs(
				rest,
				refM,
				func() any { if alTruthy(xaBeX64PeepFlagsDeadNextP(rest, nil, 8)) { return alPut(flagM, l, true) }; return flagM }(),
				func() any { if alTruthy(inP) { return i64VecSet(sb, alWrap((l - lo)), 1) }; return sb }(),
				lo,
				hi,
				func() any { if alTruthy(inP) { return seen }; return alPut(seen, l, true) }(),
				backM,
				predM,
				nil,
			)
		case 51, 191:
			return xaBeX64PeepLabelInfoBs(rest, refM, flagM, sb, lo, hi, seen, backM, predM, prevIns)
		case 5, 6, 7, 8:
			jcc := (op <= 6)
			l := func() any { if alTruthy(jcc) { return nth(2, ins) }; return alHead(alTail(ins)) }()
			pred1 := func() any {
				if alTruthy(xaBeX64PeepLocalLblP(l)) {
					return xaBeX64PeepNotePred(
						predM,
						l,
						func() any { if alTruthy(jcc) { return alSym("bad") }; return xaBeX64PeepPredFact(prevIns) }(),
					)
				} else {
					return predM
				}
			}()
			seenP := func() any { if (numberp(l) && (l >= lo) && (l <= hi)) { return (alVecRef(sb, alWrap((l - lo))) == 1) }; return alHas(seen, l) }()
			return xaBeX64PeepLabelInfoBs(
				rest,
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
				flagM,
				sb,
				lo,
				hi,
				seen,
				func() any { if alTruthy(seenP) { return alPut(backM, l, true) }; return backM }(),
				pred1,
				nil,
			)
		case 15, 16, 17, 47:
			l := func() any { if (op <= 16) { return nth(2, ins) }; return alHead(alTail(ins)) }()
			pred1 := func() any { if alTruthy(xaBeX64PeepLocalLblP(l)) { return xaBeX64PeepNotePred(predM, l, alSym("bad")) }; return predM }()
			return xaBeX64PeepLabelInfoBs(
				rest,
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
				flagM,
				sb,
				lo,
				hi,
				seen,
				alPut(backM, l, true),
				pred1,
				nil,
			)
		default:
			return xaBeX64PeepLabelInfoBs(rest, refM, flagM, sb, lo, hi, seen, backM, predM, ins)
		}
	}
}

// xa-be-x64-peep-label-info-r2 with every passed label in the `seen` map.
// local
func xaBeX64PeepLabelInfoM(xs any, refM any, flagM any, seen any, backM any, predM any, prevIns any) any {
	if (xs == nil) {
		return []any{refM, flagM, backM, predM}
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			l := alHead(alTail(ins))
			return xaBeX64PeepLabelInfoM(
				rest,
				refM,
				func() any { if alTruthy(xaBeX64PeepFlagsDeadNextP(rest, nil, 8)) { return alPut(flagM, l, true) }; return flagM }(),
				alPut(seen, l, true),
				backM,
				predM,
				nil,
			)
		case 51, 191:
			return xaBeX64PeepLabelInfoM(rest, refM, flagM, seen, backM, predM, prevIns)
		case 5, 6, 7, 8:
			jcc := (op <= 6)
			l := func() any { if alTruthy(jcc) { return nth(2, ins) }; return alHead(alTail(ins)) }()
			pred1 := func() any {
				if alTruthy(xaBeX64PeepLocalLblP(l)) {
					return xaBeX64PeepNotePred(
						predM,
						l,
						func() any { if alTruthy(jcc) { return alSym("bad") }; return xaBeX64PeepPredFact(prevIns) }(),
					)
				} else {
					return predM
				}
			}()
			return xaBeX64PeepLabelInfoM(
				rest,
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
				flagM,
				seen,
				func() any { if alHas(seen, l) { return alPut(backM, l, true) }; return backM }(),
				pred1,
				nil,
			)
		case 15, 16, 17, 47:
			l := func() any { if (op <= 16) { return nth(2, ins) }; return alHead(alTail(ins)) }()
			pred1 := func() any { if alTruthy(xaBeX64PeepLocalLblP(l)) { return xaBeX64PeepNotePred(predM, l, alSym("bad")) }; return predM }()
			return xaBeX64PeepLabelInfoM(
				rest,
				func() any { if alHas(refM, l) { return refM }; return alPut(refM, l, true) }(),
				flagM,
				seen,
				alPut(backM, l, true),
				pred1,
				nil,
			)
		default:
			return xaBeX64PeepLabelInfoM(rest, refM, flagM, seen, backM, predM, ins)
		}
	}
}

// Single-pass IR label scan collecting referenced labels, flag-discarding label entries, and backward/indirect
// targets (`back-m`), returning `(list ref-m flag-m back-m)` so forward-only labels can safely intersect `copy-m`.
func xaBeX64PeepLabelInfoEx(xs any, refM any, flagM any, seen any, backM any) any {
	r := xaBeX64PeepLabelInfoR2(xs, refM, flagM, seen, backM, map[any]any{}, nil)
	return []any{nth(0, r), nth(1, r), nth(2, r)}
}

// Collect referenced labels and independently prove which label entries discard incoming flags.
func xaBeX64PeepLabelInfo(xs any, refM any, flagM any) any {
	r := xaBeX64PeepLabelInfoEx(xs, refM, flagM, map[any]any{}, map[any]any{})
	return alCons(nth(0, r), nth(1, r))
}

// Follow copy-m chains (max 4 hops) to find the canonical GPR holding the same value as r.
func xaBeX64PeepCopyRoot(r any, copyM any, fuel any) any {
	if ((copyM == nil) || (fuel <= 0)) {
		return r
	} else {
		hit := xaBeX64PeepAlGet(r, copyM)
		if (hit == nil) {
			return r
		} else {
			return xaBeX64PeepCopyRoot(hit, copyM, alWrap((fuel - 1)))
		}
	}
}

// Substitute READ-ONLY GPR source operands of `ins` using `copy-m` so redundant copies become dead.
// Never substitutes into destination/RMW operands, never places rsp/r12 in a SIB index, never substitutes rbp
// (copy-m excludes rsp/rbp), and never rewrites `mov-ripr` to source r11 (far JIT invariant).
func xaBeX64PeepSubstIns(ins any, copyM any) any {
	if (copyM == nil) {
		return ins
	} else {
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 1:
			d := nth(1, ins)
			s := nth(2, ins)
			s1 := xaBeX64PeepCopyRoot(s, copyM, 4)
			if (s1 == s) {
				return ins
			} else {
				return []any{1, d, s1}
			}
		case 10, 13:
			r := nth(1, ins)
			r1 := xaBeX64PeepCopyRoot(r, copyM, 4)
			if (r1 == r) {
				return ins
			} else {
				return []any{op, r1, nth(2, ins)}
			}
		case 22, 28, 263:
			a := nth(1, ins)
			b := nth(2, ins)
			a1 := xaBeX64PeepCopyRoot(a, copyM, 4)
			b1 := xaBeX64PeepCopyRoot(b, copyM, 4)
			if ((a1 == a) && (b1 == b)) {
				return ins
			} else {
				return []any{op, a1, b1}
			}
		case 2, 14, 38, 135, 143, 245, 261:
			b := nth(2, ins)
			b1 := func() any { if (b == 5) { return 5 }; return xaBeX64PeepCopyRoot(b, copyM, 4) }()
			if (b1 == b) {
				return ins
			} else {
				return []any{op, nth(1, ins), b1, nth(3, ins)}
			}
		case 3, 39, 136, 144:
			b := nth(1, ins)
			v := nth(3, ins)
			b1 := func() any { if (b == 5) { return 5 }; return xaBeX64PeepCopyRoot(b, copyM, 4) }()
			v1 := xaBeX64PeepCopyRoot(v, copyM, 4)
			if ((b1 == b) && (v1 == v)) {
				return ins
			} else {
				return []any{op, b1, nth(2, ins), v1}
			}
		case 148:
			b := nth(2, ins)
			idx := nth(3, ins)
			b1 := func() any { if (b == 5) { return 5 }; return xaBeX64PeepCopyRoot(b, copyM, 4) }()
			i0 := xaBeX64PeepCopyRoot(idx, copyM, 4)
			i1 := func() any { if ((i0 & 7) == 4) { return idx }; return i0 }()
			if ((b1 == b) && (i1 == idx)) {
				return ins
			} else {
				return []any{148, nth(1, ins), b1, i1, nth(4, ins), nth(5, ins)}
			}
		case 40, 42, 44, 187, 120, 246, 247:
			b := nth(2, ins)
			idx := nth(3, ins)
			b1 := func() any { if (b == 5) { return 5 }; return xaBeX64PeepCopyRoot(b, copyM, 4) }()
			i0 := xaBeX64PeepCopyRoot(idx, copyM, 4)
			i1 := func() any { if ((i0 & 7) == 4) { return idx }; return i0 }()
			if ((b1 == b) && (i1 == idx)) {
				return ins
			} else {
				t4 := alTail(alTail(alTail(alTail(ins))))
				if pairp(t4) {
					return []any{op, nth(1, ins), b1, i1, alHead(t4)}
				} else {
					return []any{op, nth(1, ins), b1, i1}
				}
			}
		case 41, 43, 45, 188, 248:
			b := nth(1, ins)
			idx := nth(2, ins)
			v := nth(3, ins)
			b1 := func() any { if (b == 5) { return 5 }; return xaBeX64PeepCopyRoot(b, copyM, 4) }()
			i0 := xaBeX64PeepCopyRoot(idx, copyM, 4)
			i1 := func() any { if ((i0 & 7) == 4) { return idx }; return i0 }()
			v1 := xaBeX64PeepCopyRoot(v, copyM, 4)
			if ((b1 == b) && (i1 == idx) && (v1 == v)) {
				return ins
			} else {
				t4 := alTail(alTail(alTail(alTail(ins))))
				if pairp(t4) {
					return []any{op, b1, i1, v1, alHead(t4)}
				} else {
					return []any{op, b1, i1, v1}
				}
			}
		case 23, 24, 25, 26, 27, 37, 56, 69, 78, 189, 79, 92, 139:
			d := nth(1, ins)
			s := nth(2, ins)
			if ((op == 27) && (d == s)) {
				return ins
			} else {
				s1 := xaBeX64PeepCopyRoot(s, copyM, 4)
				if (s1 == s) {
					return ins
				} else {
					return []any{op, d, s1}
				}
			}
		case 77:
			s := nth(2, ins)
			s1 := xaBeX64PeepCopyRoot(s, copyM, 4)
			if (s1 == s) {
				return ins
			} else {
				return []any{77, nth(1, ins), s1, nth(3, ins)}
			}
		case 76:
			s := nth(3, ins)
			s1 := xaBeX64PeepCopyRoot(s, copyM, 4)
			if (s1 == s) {
				return ins
			} else {
				return []any{76, nth(1, ins), nth(2, ins), s1}
			}
		case 145:
			s := nth(3, ins)
			s1 := xaBeX64PeepCopyRoot(s, copyM, 4)
			if (s1 == s) {
				return ins
			} else {
				return []any{145, nth(1, ins), nth(2, ins), s1}
			}
		case 71:
			v := nth(2, ins)
			v1 := xaBeX64PeepCopyRoot(v, copyM, 4)
			if (v1 == v) {
				return ins
			} else {
				return []any{71, nth(1, ins), v1}
			}
		case 17:
			v := nth(2, ins)
			v0 := xaBeX64PeepCopyRoot(v, copyM, 4)
			v1 := func() any { if (v0 == 11) { return v }; return v0 }()
			if (v1 == v) {
				return ins
			} else {
				return []any{17, nth(1, ins), v1}
			}
		default:
			return ins
		}
	}
}

// Preserve a non-nested base flag fact (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`) across a flag-free def of GPR `d`.
func xaBeX64PeepBaseFlagsOnDef(lf any, d any) any {
	if ((lf == nil) || alEq(alHead(lf), alSym("logic"))) {
		return nil
	} else {
		__xar_case_k := alHead(lf)
		switch __xar_case_k {
		case alSym("cmp-ri"), alSym("test-ri"):
			if (nth(1, lf) == d) {
				return nil
			} else {
				return lf
			}
		case alSym("cmp-rr"), alSym("test-rr"):
			if ((nth(1, lf) == d) || (nth(2, lf) == d)) {
				return nil
			} else {
				return lf
			}
		default:
			return nil
		}
	}
}

// Preserve non-logic `last-flags` (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`/`setcc`) across flag-free defs that do not
// modify any compared register; `'logic` is invalidated to preserve existing `test`-after-`mov` expectations.
func xaBeX64PeepFlagsOnDef(lastFlags any, d any) any {
	if ((lastFlags == nil) || alEq(alHead(lastFlags), alSym("logic"))) {
		return nil
	} else if alEq(alHead(lastFlags), alSym("setcc")) {
		b1 := xaBeX64PeepBaseFlagsOnDef(nth(1, lastFlags), d)
		if (nth(2, lastFlags) == d) {
			return b1
		} else {
			return []any{alSym("setcc"), b1, nth(2, lastFlags), nth(3, lastFlags)}
		}
	} else {
		return xaBeX64PeepBaseFlagsOnDef(lastFlags, d)
	}
}

// Upsert `(r . v)` into `const-m`, removing any prior binding for `r` (and skipping rsp/rbp).
func xaBeX64PeepConstSet(r any, v any, constM any) any {
	if ((r == 4) || (r == 5)) {
		return constM
	} else {
		return alCons(alCons(r, v), func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(r, constM, nil) }())
	}
}

// Statically evaluate `(5 cc tgt)` against `last-flags` and `const-m`; returns `'taken`, `'not-taken`, or nil.
func xaBeX64PeepStaticJcc(cc any, lastFlags any, constM any) any {
	lf := func() any {
		if ((lastFlags == nil) || (constM == nil)) {
			return nil
		} else if alEq(alHead(lastFlags), alSym("setcc")) {
			return nth(1, lastFlags)
		} else {
			return lastFlags
		}
	}()
	if (lf == nil) {
		return nil
	} else {
		tag := alHead(lf)
		if ((alEq(tag, alSym("test-rr")) && (nth(1, lf) == nth(2, lf))) || alEq(tag, alSym("logic"))) {
			k := xaBeX64PeepAlGet(
				func() any { if alEq(tag, alSym("logic")) { return alTail(lf) }; return nth(1, lf) }(),
				constM,
			)
			k64 := func() any { if numberp(k) { return alMod(k, alBigInt("18446744073709551616")) }; return k }()
			if (k64 == nil) {
				return nil
			} else if alEqual(k64, 0) {
				__xar_case_k := cc
				switch __xar_case_k {
				case "e":
					return alSym("taken")
				case "ne":
					return alSym("not-taken")
				default:
					return nil
				}
			} else if (alEq(k64, alSym("nz")) || (numberp(k64) && (!(alEqual(k64, 0))))) {
				__xar_case_k := cc
				switch __xar_case_k {
				case "e":
					return alSym("not-taken")
				case "ne":
					return alSym("taken")
				default:
					return nil
				}
			} else {
				return nil
			}
		} else if alEq(tag, alSym("cmp-ri")) {
			imm := nth(2, lf)
			k := xaBeX64PeepAlGet(nth(1, lf), constM)
			if (alEq(k, alSym("nz")) && alEqual(imm, 0)) {
				__xar_case_k := cc
				switch __xar_case_k {
				case "e":
					return alSym("not-taken")
				case "ne":
					return alSym("taken")
				default:
					return nil
				}
			} else if (numberp(k) && alTruthy(xaBeX64I32Fits(k)) && alTruthy(xaBeX64I32Fits(imm))) {
				__xar_case_k := cc
				switch __xar_case_k {
				case "e":
					if alEqual(k, imm) {
						return alSym("taken")
					} else {
						return alSym("not-taken")
					}
				case "ne":
					if alEqual(k, imm) {
						return alSym("not-taken")
					} else {
						return alSym("taken")
					}
				case "l":
					if (k < imm) {
						return alSym("taken")
					} else {
						return alSym("not-taken")
					}
				case "le":
					if (k <= imm) {
						return alSym("taken")
					} else {
						return alSym("not-taken")
					}
				case "g":
					if (k > imm) {
						return alSym("taken")
					} else {
						return alSym("not-taken")
					}
				case "ge":
					if (k >= imm) {
						return alSym("taken")
					} else {
						return alSym("not-taken")
					}
				default:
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

// Refine `const-m` along the taken and fallthrough edges of `(5 cc tgt)` using `last-flags` (`cmp-ri`, `test-rr`,
// `logic`, and `setcc+movzx` boolean flags); returns `(cons taken-const-m fall-const-m)`.
func xaBeX64PeepBranchConsts(cc any, lastFlags any, constM any) any {
	if (lastFlags == nil) {
		return alCons(constM, constM)
	} else {
		isSc := alEq(alHead(lastFlags), alSym("setcc"))
		baseLf := func() any { if alTruthy(isSc) { return nth(1, lastFlags) }; return lastFlags }()
		inv := xaBeX64InvertCc(cc)
		tk0 := func() any {
			if alTruthy(isSc) {
				sr := nth(2, lastFlags)
				scc := nth(3, lastFlags)
				if alEqual(cc, scc) {
					return xaBeX64PeepConstSet(sr, 1, constM)
				} else if alEqual(inv, scc) {
					return xaBeX64PeepConstSet(sr, 0, constM)
				} else {
					return constM
				}
			} else {
				return constM
			}
		}()
		fl0 := func() any {
			if alTruthy(isSc) {
				sr := nth(2, lastFlags)
				scc := nth(3, lastFlags)
				if alEqual(cc, scc) {
					return xaBeX64PeepConstSet(sr, 0, constM)
				} else if alEqual(inv, scc) {
					return xaBeX64PeepConstSet(sr, 1, constM)
				} else {
					return constM
				}
			} else {
				return constM
			}
		}()
		if (baseLf == nil) {
			return alCons(tk0, fl0)
		} else {
			tag := alHead(baseLf)
			if alEq(tag, alSym("cmp-ri")) {
				r := nth(1, baseLf)
				imm := nth(2, baseLf)
				if alEqual(cc, "e") {
					return alCons(xaBeX64PeepConstSet(r, imm, tk0), func() any { if alEqual(imm, 0) { return xaBeX64PeepConstSet(r, alSym("nz"), fl0) }; return fl0 }())
				} else if alEqual(cc, "ne") {
					return alCons(func() any { if alEqual(imm, 0) { return xaBeX64PeepConstSet(r, alSym("nz"), tk0) }; return tk0 }(), xaBeX64PeepConstSet(r, imm, fl0))
				} else {
					return alCons(tk0, fl0)
				}
			} else if ((alEq(tag, alSym("test-rr")) && (nth(1, baseLf) == nth(2, baseLf))) ||
				alEq(tag, alSym("logic"))) {
				r := func() any { if alEq(tag, alSym("logic")) { return alTail(baseLf) }; return nth(1, baseLf) }()
				if alEqual(cc, "e") {
					return alCons(xaBeX64PeepConstSet(r, 0, tk0), xaBeX64PeepConstSet(r, alSym("nz"), fl0))
				} else if alEqual(cc, "ne") {
					return alCons(xaBeX64PeepConstSet(r, alSym("nz"), tk0), xaBeX64PeepConstSet(r, 0, fl0))
				} else {
					return alCons(tk0, fl0)
				}
			} else {
				return alCons(tk0, fl0)
			}
		}
	}
}

// Drop a dead `cmp`/`test` immediately at the head of reversed `acc` after folding a statically not-taken `jcc`,
// provided RFLAGS is dead in `r1`.
func xaBeX64PeepTrimDeadCmp(acc any, r1 any, flagM any) any {
	if (pairp(acc) &&
		alTruthy(func() any {
			op0 := alHead(alHead(acc))
			return ((op0 == 10) || (op0 == 13) || (op0 == 22) || (op0 == 28))
		}()) &&
		alTruthy(xaBeX64PeepFlagsDeadNextP(r1, flagM, 12))) {
		return alTail(acc)
	} else {
		return acc
	}
}

// Skip unreachable straight-line non-label instructions immediately following a statically folded unconditional jump.
func xaBeX64PeepSkipDeadToLbl(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 0) {
		return xs
	} else {
		return xaBeX64PeepSkipDeadToLbl(alTail(xs))
	}
}

// Recognize complete arithmetic flag overwrites and AIR ABI calls/returns/indirect tailcalls, which pass no flags.
// Return true if `op` overwrites RFLAGS without reading it (O(1) jump-table dispatch).
func xaBeX64PeepFlagSinkP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 9, 10, 11, 12, 13, 21, 22, 23, 24, 25, 26, 27, 28, 31, 32, 33, 59, 60, 69, 91, 163:
		return true
	default:
		return nil
	}
}

// Allow straight-line copies and address calculations between a zero and its flag overwrite.
func xaBeX64PeepFlagTranspP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 1, 2, 3, 4, 14, 15, 16, 17, 18, 19, 20, 34, 35, 36, 38, 39, 40, 41, 42, 43, 44, 187, 45, 188, 51, 191, 56, 70, 71, 245, 246, 247, 248, 79, 80, 81, 92, 93, 94, 95, 96, 97, 98, 114, 115, 120, 135, 136, 141, 142, 143, 144, 145, 148, 150, 151, 152, 168, 180, 181, 192, 193, 194, 195, 196, 197, 261, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226:
		return true
	default:
		return nil
	}
}

// Look through a bounded run of transparent instructions or to a separately proven jump target or non-local tailcall.
func xaBeX64PeepFlagsDeadNextP(rest any, flagM any, fuel any) any {
	if ((rest == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if alTruthy(xaBeX64PeepFlagSinkP(op)) {
			return (!alTruthy(xaPeepNopP(ins)))
		} else if ((op == 7) || (op == 8)) {
			tgt := nth(1, ins)
			return ((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || ((!(flagM == nil)) && alHas(flagM, tgt)))
		} else if alTruthy(xaBeX64PeepFlagTranspP(op)) {
			return xaBeX64PeepFlagsDeadNextP(alTail(rest), flagM, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Check whether target-lbl appears among consecutive leading labels or align16 NOPs of xs.
func xaBeX64PeepLeadingLblP(xs any, targetLbl any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			if alEqual(nth(1, ins), targetLbl) {
				return true
			} else {
				return xaBeX64PeepLeadingLblP(alTail(xs), targetLbl)
			}
		} else if ((op == 51) || (op == 191)) {
			return xaBeX64PeepLeadingLblP(alTail(xs), targetLbl)
		} else {
			return nil
		}
	}
}

// Strictly check whether ins1 unconditionally overwrites GPR d without reading d.
func xaBeX64PeepOverwritesGprP(ins1 any, d any) any {
	op1 := alHead(ins1)
	if (op1 == 1) {
		return ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)))
	} else if (op1 == 4) {
		return (nth(1, ins1) == d)
	} else if (op1 == 2) {
		return ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)))
	} else if (op1 == 14) {
		return ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)))
	} else if ((op1 == 27) || (op1 == 163)) {
		return ((nth(1, ins1) == d) && (nth(2, ins1) == d))
	} else {
		return nil
	}
}

// Clean up fallthrough jmp/jcc or jcc-over-jmp at the tail of acc immediately before label lbl.
func xaBeX64PeepTrimAccLbl(acc any, lbl any) any {
	if (acc == nil) {
		return acc
	} else {
		p0 := alHead(acc)
		op0 := alHead(p0)
		if ((op0 == 7) && alEqual(nth(1, p0), lbl)) {
			return xaBeX64PeepTrimAccLbl(alTail(acc), lbl)
		} else if ((op0 == 5) && alEqual(nth(2, p0), lbl)) {
			return xaBeX64PeepTrimAccLbl(alTail(acc), lbl)
		} else if ((op0 == 7) &&
			pairp(alTail(acc)) &&
			(alHead(alHead(alTail(acc))) == 5) &&
			alEqual(nth(2, alHead(alTail(acc))), lbl) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, p0)))) {
			return alCons([]any{5, xaBeX64InvertCc(nth(1, alHead(alTail(acc)))), nth(1, p0)}, alTail(alTail(acc)))
		} else {
			return acc
		}
	}
}

// Return true if `op` defines a single destination GPR in operand slot 1 (O(1) jump-table dispatch).
func xaBeX64PeepSingleGprDefP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 2, 4, 11, 12, 14, 15, 16, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 187, 245, 246, 247, 56, 57, 58, 61, 62, 67, 69, 70, 77, 78, 189, 80, 84, 93, 120, 132, 135, 137, 183, 138, 207, 139, 141, 143, 148, 261:
		return true
	default:
		return nil
	}
}

// Return true if an x86-64 IR opcode is a bitwise logic op (`and`/`or`/`xor` reg or imm) that sets ZF/SF on its result.
func xaBeX64PeepLogicOpP(op any) any {
	return ((op == 25) || (op == 26) || (op == 27) || (op == 31) || (op == 32) || (op == 33))
}

// Return true if an x86-64 IR opcode is an `add`/`sub` reg or imm op that sets flags on its result.
func xaBeX64PeepAddsubOpP(op any) any {
	return ((op == 11) || (op == 12) || (op == 23) || (op == 24))
}

// Fold `(14 r base disp)` + load OR scale-0 `lea-sib` consuming `r` and overwriting `r`.
func xaBeX64PeepFoldLeaLoad(ins any, ins1 any) any {
	r := nth(1, ins)
	base := nth(2, ins)
	disp := nth(3, ins)
	op1 := alHead(ins1)
	if (((op1 == 40) ||
			(op1 == 42) ||
			(op1 == 44) ||
			(op1 == 187) ||
			(op1 == 120) ||
			(op1 == 246) ||
			(op1 == 247)) &&
		(nth(1, ins1) == r) &&
		(nth(2, ins1) == r) &&
		(!(nth(3, ins1) == r)) &&
		alTruthy(xaBeX64SibRegsOkP(base, nth(3, ins1)))) {
		t4 := alTail(alTail(alTail(alTail(ins1))))
		disp2 := func() any { if pairp(t4) { return alHead(t4) }; return 0 }()
		sum := (disp + disp2)
		if (alTruthy(xaBeX64I32Fits(sum)) && (!((base == 5) && (sum < 0)))) {
			if (sum == 0) {
				return []any{op1, r, base, nth(3, ins1)}
			} else {
				return []any{op1, r, base, nth(3, ins1), sum}
			}
		} else {
			return nil
		}
	} else if (((op1 == 2) || (op1 == 38) || (op1 == 135) || (op1 == 143) || (op1 == 245) || (op1 == 261)) &&
		(nth(1, ins1) == r) &&
		(nth(2, ins1) == r)) {
		sum := (disp + nth(3, ins1))
		if (alTruthy(xaBeX64I32Fits(sum)) && (!((base == 5) && (sum < 0)))) {
			return []any{op1, r, base, sum}
		} else {
			return nil
		}
	} else if ((op1 == 148) && (nth(1, ins1) == r) && (nth(4, ins1) == 0)) {
		b2 := nth(2, ins1)
		i2 := nth(3, ins1)
		sum := (disp + nth(5, ins1))
		if (!alTruthy(xaBeX64I32Fits(sum))) {
			return nil
		} else if ((i2 == r) &&
			(!(b2 == r)) &&
			(!((base & 7) == 4)) &&
			(!(((b2 == 5) || (base == 5)) && (sum < 0)))) {
			return []any{148, r, b2, base, 0, sum}
		} else if ((b2 == r) &&
			(!(i2 == r)) &&
			(!((i2 & 7) == 4)) &&
			(!(((base == 5) || (i2 == 5)) && (sum < 0)))) {
			return []any{148, r, base, i2, 0, sum}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Retarget an address calculation copied back to its base when the next instruction kills the temporary.
func xaBeX64PeepFoldLeaCopy(ins any, rest any) any {
	mv := alHead(rest)
	tmp := nth(1, ins)
	base := nth(2, ins)
	if ((alHead(mv) == 1) &&
		(nth(1, mv) == base) &&
		(nth(2, mv) == tmp) &&
		(!(base == tmp)) &&
		(!((base == 4) || (base == 5) || (tmp == 4) || (tmp == 5))) &&
		pairp(alTail(rest))) {
		kill := alHead(alTail(rest))
		kOp := alHead(kill)
		if (((kOp == 1) || (kOp == 4) || (kOp == 14)) &&
			(nth(1, kill) == tmp) &&
			((kOp == 4) || (!(nth(2, kill) == tmp)))) {
			return []any{14, base, base, nth(3, ins)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Intersect two alists keyed by integer, keeping only exact `(k . v)` pairs equal in both (`copy-m`/`slot-m`/`const-m`).
func xaBeX64PeepAlIsect(a1 any, a2 any, acc any) any {
	if ((a1 == nil) || (a2 == nil)) {
		return acc
	} else {
		p := alHead(a1)
		hit := xaBeX64PeepAlGet(alHead(p), a2)
		if ((!(hit == nil)) && alEqual(hit, alTail(p))) {
			return xaBeX64PeepAlIsect(alTail(a1), a2, alCons(p, acc))
		} else {
			return xaBeX64PeepAlIsect(alTail(a1), a2, acc)
		}
	}
}

// Intersect two `copy-m` alists, keeping only exact `(dst . src)` register equalities present in both.
func xaBeX64PeepCopyIsect(cm1 any, cm2 any, acc any) any {
	return xaBeX64PeepAlIsect(cm1, cm2, acc)
}

// Extract the back-edge map from a bare map/nil or the peephole configuration vector.
func xaBeX64PeepCfgBm(cfg any) any {
	if vecp(cfg) {
		return alVecRef(cfg, 0)
	} else {
		return cfg
	}
}

// Record `(list copy-m slot-m const-m)` along a forward local edge to `tgt` into `edge-cm` (intersecting on join).
func xaBeX64PeepRecordEdgeEx(tgt any, copyM any, slotM any, constM any, backM any, edgeCm any) any {
	bm := xaBeX64PeepCfgBm(backM)
	if ((bm == nil) || (!alTruthy(xaBeX64PeepLocalLblP(tgt))) || alHas(bm, tgt)) {
		return edgeCm
	} else {
		prev := alGet(edgeCm, tgt)
		if (prev == nil) {
			return alPut(edgeCm, tgt, []any{copyM, slotM, constM})
		} else if ((alHead(prev) == nil) && (alHead(alTail(prev)) == nil) && (nth(2, prev) == nil)) {
			return edgeCm
		} else {
			return alPut(edgeCm, tgt, []any{
				xaBeX64PeepAlIsect(alHead(prev), copyM, nil),
				xaBeX64PeepAlIsect(alHead(alTail(prev)), slotM, nil),
				xaBeX64PeepAlIsect(nth(2, prev), constM, nil),
			})
		}
	}
}

// Backwards-compatible forward-edge recorder carrying `copy-m` only.
func xaBeX64PeepRecordEdge(tgt any, copyM any, backM any, edgeCm any) any {
	return xaBeX64PeepRecordEdgeEx(tgt, copyM, nil, nil, backM, edgeCm)
}

// Return true if key `r` is bound in constant-reg alist `al`.
func xaBeX64PeepAlHasConstP(r any, al any) any {
	if (al == nil) {
		return nil
	} else if (alHead(alHead(al)) == r) {
		return true
	} else {
		return xaBeX64PeepAlHasConstP(r, alTail(al))
	}
}

// Tail-recursively filter constant-reg binding `r` from `const-m`.
func xaBeX64PeepAlDelConstLoop(r any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		return xaBeX64PeepAlDelConstLoop(
			r,
			alTail(al),
			func() any { if (alHead(p) == r) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Return a GPR in `const-m` (excluding `rsp`/`rbp`/`forbid`) already holding `imm`, or -1.
// local
func xaBeX64PeepFindConstReg(imm any, constM any, forbid any) any {
	if (constM == nil) {
		return -1
	} else if alTruthy(func() any {
		r := alHead(alHead(constM))
		return ((r >= 0) &&
			(!(r == 4)) &&
			(!(r == 5)) &&
			(!(r == forbid)) &&
			alEqual(alTail(alHead(constM)), imm))
	}()) {
		return alHead(alHead(constM))
	} else {
		return xaBeX64PeepFindConstReg(imm, alTail(constM), forbid)
	}
}

// Swap condition code `cc` for reversed operand order (`cmp b, a` -> `cmp a, b`), or nil if unswappable.
// local
func xaBeX64PeepSwapCc(cc any) any {
	if alEqual(cc, "e") {
		return "e"
	} else if alEqual(cc, "ne") {
		return "ne"
	} else if alEqual(cc, "l") {
		return "g"
	} else if alEqual(cc, "g") {
		return "l"
	} else if alEqual(cc, "le") {
		return "ge"
	} else if alEqual(cc, "ge") {
		return "le"
	} else if alEqual(cc, "b") {
		return "a"
	} else if alEqual(cc, "a") {
		return "b"
	} else if alEqual(cc, "be") {
		return "ae"
	} else if alEqual(cc, "ae") {
		return "be"
	} else {
		return nil
	}
}

// Rewrite swapped `(22 a b)` when `last-flags` is `('cmp-rr b a)` and next op is `setcc`/`jcc` with dead post-flags; else nil.
// local
func xaBeX64PeepTrySwapCmp(a any, b any, r1 any, refM any, lastFlags any) any {
	if (!((!(lastFlags == nil)) &&
		alEq(alHead(lastFlags), alSym("cmp-rr")) &&
		(nth(1, lastFlags) == b) &&
		(nth(2, lastFlags) == a) &&
		pairp(r1))) {
		return nil
	} else {
		nx := alHead(r1)
		nop := alHead(nx)
		scc := func() any { if ((nop == 140) || (nop == 5) || (nop == 6)) { return xaBeX64PeepSwapCc(nth(1, nx)) }; return nil }()
		if (scc == nil) {
			return nil
		} else if ((nop == 140) && alTruthy(xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 8))) {
			return alCons([]any{140, scc, nth(2, nx)}, alTail(r1))
		} else if (((nop == 5) || (nop == 6)) &&
			alTruthy(xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 8)) &&
			alHas(alTail(refM), nth(2, nx))) {
			return alCons([]any{nop, scc, nth(2, nx)}, alTail(r1))
		} else {
			return nil
		}
	}
}

// Remove any constant-reg binding for `r` from `const-m` (zero-alloc when absent).
func xaBeX64PeepAlDelConst(r any, al any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeX64PeepAlHasConstP(r, al))))) {
		return al
	} else {
		return xaBeX64PeepAlDelConstLoop(r, al, acc)
	}
}

// Return true for single-value AIR runtime helpers guaranteed to return with `gs:[224] == 0`.
func xaBeX64PeepRtSvP(lbl any) any {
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
													return (alEqual(lbl, "rt_add2") || alEqual(lbl, "rt_add2_fold"))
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
														alEqual(lbl, "rt_b_map_get_id_sub") ||
														alEqual(lbl, "rt_b_map_get_sym_raw") ||
														alEqual(lbl, "rt_b_map_has_sym_raw") ||
														alEqual(lbl, "rt_b_map_get_str_sub") ||
														alEqual(lbl, "rt_b_reverse") ||
														alEqual(lbl, "rt_b_substring"))
												case 99:
													return alEqual(lbl, "rt_cmp")
												case 100:
													return alEqual(lbl, "rt_div2")
												case 101:
													return alEqual(lbl, "rt_equal_bool")
												case 102:
													return alEqual(lbl, "rt_fbip_reverse")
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

// Fold `(148 r base idx sc disp)` (`lea-sib`) + following load `(2/38/135 r r disp2)` into one direct SIB load.
func xaBeX64PeepFoldLeasibLoad(ins any, ins1 any) any {
	r := nth(1, ins)
	base := nth(2, ins)
	idx := nth(3, ins)
	sc := nth(4, ins)
	op1 := alHead(ins1)
	sop := func() any {
		if ((op1 == 2) && (sc == 3)) {
			return 44
		} else if ((op1 == 2) && (sc == 0)) {
			return 187
		} else if ((op1 == 135) && (sc == 2)) {
			return 42
		} else if ((op1 == 135) && (sc == 0)) {
			return 247
		} else if ((op1 == 261) && (sc == 2)) {
			return 120
		} else if ((op1 == 245) && (sc == 0)) {
			return 246
		} else if ((op1 == 38) && (sc == 0)) {
			return 40
		} else {
			return 0
		}
	}()
	if ((!(sop == 0)) &&
		(nth(1, ins1) == r) &&
		(nth(2, ins1) == r) &&
		alTruthy(xaBeX64SibRegsOkP(base, idx))) {
		sum := (nth(5, ins) + nth(3, ins1))
		if (alTruthy(xaBeX64I32Fits(sum)) && (!(((base == 5) || (idx == 5)) && (sum < 0)))) {
			if (sum == 0) {
				return []any{sop, r, base, idx}
			} else {
				return []any{sop, r, base, idx, sum}
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return true when `(1 d s)` immediately precedes `(7 tgt)`, `(8 tgt)`, or `(0 tgt)` (past markers) whose
// precomputed `pred-m` entry relies on that copy edge (including post-`subst-ins` `copy-root` sources), so
// rewriting `(1 d s)` to `(4 d sc)` would break R1 copy tracking.
// local
func xaBeX64PeepPredCopyP(d int64, s int64, xs any, copyM any, backM any) any {
	if ((xs == nil) || (!vecp(backM)) || (alLen(backM) <= 1)) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 51) || (op == 191))
	}()) {
		return xaBeX64PeepPredCopyP(d, s, alTail(xs), copyM, backM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		pm := alVecRef(backM, 1)
		return alAnd(
			(!(pm == nil)),
			func() any {
				return alAnd(
					((op == 7) || (op == 8) || (op == 0)),
					func() any {
						return func() any {
							fact := alGet(pm, alHead(alTail(ins)))
							return alAnd(
								pairp(fact),
								func() any {
									return alAnd(
										alEq(alHead(fact), alSym("copy")),
										func() any {
											return func() any {
												fd := alHead(alTail(fact))
												fs := alTail(alTail(fact))
												return (((fd == d) && ((fs == s) || (xaBeX64PeepCopyRoot(fs, copyM, 4) == s))) ||
													((op == 0) && (fs == d) && ((fd == s) || (xaBeX64PeepCopyRoot(fd, copyM, 4) == s))))
											}()
										},
									)
								},
							)
						}()
					},
				)
			},
		)
	}
}

// Return true when register `d` feeds a nearby fixnum tag guard (`or`/`test`/`and` with 7) before being
// overwritten or crossing control flow, so `(1 d s)` keeps its copy link for R1 verification.
// local
func xaBeX64PeepFeedsFxGuardP(d int64, xs any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 25) && ((nth(1, ins) == d) || (nth(2, ins) == d))) {
			return true
		} else if (((op == 13) || (op == 31)) && (nth(1, ins) == d) && alEqual(nth(2, ins), 7)) {
			return true
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 21) ||
			(op == 75) ||
			(op == 186)) {
			return nil
		} else if alTruthy(xaBeX64PeepOverwritesGprP(ins, d)) {
			return nil
		} else {
			return xaBeX64PeepFeedsFxGuardP(d, alTail(xs), alWrap((fuel - 1)))
		}
	}
}

// Forward streaming x86-64 peephole with constant-reg propagation (`const-m`), copy propagation (including
// exact intersection across forward-only local CFG edges via `back-m`/`edge-cm`), redundant cmp/test/mov/reload/store
// elimination, 3-op mov+add/lea+add -> lea/lea-sib, lea-sib+load -> SIB load, lea-rip+mov-rm -> mov-rrip, and branch cleanup.
// True when `r11` was just loaded from a positive caller-stack slot `[rbp + >=16]` within the last `steps` emitted ops
// AND the private spill slot `[rbp + off]` has >= 2 loads in `rem` (so the store stays alive and `r11` must stay dead
// after the store for Wave 4A-3 spilled-home verification, while single-use slots still promote cleanly to `r11`).
// local
func xaBeX64PeepSlotMultiLoadP(xs any, off any, cnt any) any {
	if (cnt >= 2) {
		return true
	} else if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		op := alHead(x)
		if ((op == 2) && alEqual(nth(2, x), 5) && alEqual(nth(3, x), off)) {
			return xaBeX64PeepSlotMultiLoadP(alTail(xs), off, alWrap((cnt + 1)))
		} else {
			return xaBeX64PeepSlotMultiLoadP(alTail(xs), off, cnt)
		}
	}
}

// local
func xaBeX64PeepStkR11P(xs any, steps any, rem any, off any) any {
	if ((xs == nil) || (steps <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		op := alHead(x)
		if (op == 50) {
			return xaBeX64PeepStkR11P(alTail(xs), steps, rem, off)
		} else if (((op == 2) || (op == 38) || (op == 135)) &&
			alEqual(nth(1, x), 11) &&
			alEqual(nth(2, x), 5) &&
			numberp(nth(3, x)) &&
			(nth(3, x) >= 16)) {
			return xaBeX64PeepSlotMultiLoadP(rem, off, 0)
		} else if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8)) {
			return nil
		} else {
			return xaBeX64PeepStkR11P(alTail(xs), alWrap((steps - 1)), rem, off)
		}
	}
}

func xaBeX64PeepRunEx(xs any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins0 := alHead(xs)
		ins := xaBeX64PeepSubstIns(ins0, copyM)
		r1 := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			return xaBeX64PeepArm0(
				ins,
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		case 51, 191:
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		case 1:
			return xaBeX64PeepArm1(
				ins,
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		case 2:
			return xaBeX64PeepArm2(
				ins,
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		default:
			return xaBeX64PeepRunExTail(
				ins,
				op,
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		}
	}
}

// Dispatch remaining (less-common) opcode arms of `xa-be-x64-peep-run-ex` to keep the main dispatcher under 150 LOC.
func xaBeX64PeepRunExTail(ins any, op any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 3:
		base := alHead(alTail(ins))
		off := nth(2, ins)
		r := nth(3, ins)
		if (!(base == 5)) {
			rc := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlGet(r, constM) }()
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(-1, constM, nil) }()
			if (numberp(rc) && alTruthy(xaBeX64I32Fits(rc))) {
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					copyM,
					andM,
					slotM,
					km1,
					lastFlags,
					backM,
					edgeCm,
					alCons([]any{142, base, off, rc}, acc),
				)
			} else {
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					copyM,
					andM,
					slotM,
					km1,
					lastFlags,
					backM,
					edgeCm,
					alCons(ins, acc),
				)
			}
		} else if ((off < 0) && (off >= safeSlotMin)) {
			cached := func() any { if (slotM == nil) { return nil }; return xaBeX64PeepAlGet(off, slotM) }()
			if ((!(cached == nil)) && (cached == r)) {
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					copyM,
					andM,
					slotM,
					constM,
					lastFlags,
					backM,
					edgeCm,
					acc,
				)
			} else {
				sm0 := func() any { if (slotM == nil) { return nil }; return xaBeX64PeepAlDelSlotOverlap(off, 8, slotM, nil) }()
				sm1 := func() any { if ((r == 5) || ((r == 11) && alTruthy(xaBeX64PeepStkR11P(acc, 6, r1, off)))) { return sm0 }; return alCons(alCons(off, r), sm0) }()
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					copyM,
					andM,
					sm1,
					constM,
					lastFlags,
					backM,
					edgeCm,
					alCons(ins, acc),
				)
			}
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				nil,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 4:
		r := alHead(alTail(ins))
		imm := nth(2, ins)
		curK := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlGet(r, constM) }()
		cmovK := func() any {
			if ((r == 11) &&
				pairp(r1) &&
				(alHead(alHead(r1)) == 76) &&
				(nth(3, alHead(r1)) == 11) &&
				(!(constM == nil))) {
				kr := xaBeX64PeepFindConstReg(imm, constM, 11)
				if ((kr >= 0) &&
					(!(kr == nth(2, alHead(r1)))) &&
					alTruthy(xaBeX64PeepDeadAfterP(11, alTail(r1), 8))) {
					return kr
				} else {
					return -1
				}
			} else {
				return -1
			}
		}()
		if ((!(curK == nil)) && alEqual(curK, imm)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else if (cmovK >= 0) {
			cins := alHead(r1)
			return xaBeX64PeepRunEx(
				alCons([]any{76, nth(1, cins), nth(2, cins), cmovK}, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(r, copyM, nil) }()
			am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(r, andM, nil) }()
			sm1 := xaBeX64PeepAlXferSlotReg(r, copyM, slotM)
			km0 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(r, constM, nil) }()
			km1 := func() any { if ((r == 4) || (r == 5)) { return km0 }; return alCons(alCons(r, imm), km0) }()
			if (alEqual(imm, 0) && alTruthy(xaBeX64PeepFlagsDeadNextP(r1, alTail(refM), 8))) {
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					cm1,
					am1,
					sm1,
					km1,
					alCons(alSym("logic"), r),
					backM,
					edgeCm,
					alCons([]any{163, r, r}, acc),
				)
			} else {
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					cm1,
					am1,
					sm1,
					km1,
					xaBeX64PeepFlagsOnDef(lastFlags, r),
					backM,
					edgeCm,
					alCons(ins, acc),
				)
			}
		}
	case 5:
		return xaBeX64PeepArm5(
			ins,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	case 6:
		ecm1 := xaBeX64PeepRecordEdgeEx(nth(2, ins), copyM, slotM, constM, backM, edgeCm)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			ecm1,
			alCons(ins, acc),
		)
	case 7:
		if alTruthy(xaBeX64PeepLeadingLblP(r1, alHead(alTail(ins)))) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else if (pairp(acc) &&
			(alHead(alHead(acc)) == 5) &&
			alTruthy(xaBeX64PeepLocalLblP(alHead(alTail(ins)))) &&
			alTruthy(xaBeX64PeepLeadingLblP(r1, nth(2, alHead(acc))))) {
			inv := []any{5, xaBeX64InvertCc(nth(1, alHead(acc))), alHead(alTail(ins))}
			ecm1 := xaBeX64PeepRecordEdgeEx(alHead(alTail(ins)), copyM, slotM, constM, backM, edgeCm)
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				nil,
				nil,
				nil,
				nil,
				nil,
				backM,
				ecm1,
				alCons(inv, alTail(acc)),
			)
		} else {
			ecm1 := xaBeX64PeepRecordEdgeEx(alHead(alTail(ins)), copyM, slotM, constM, backM, edgeCm)
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				nil,
				nil,
				nil,
				nil,
				nil,
				backM,
				ecm1,
				alCons(ins, acc),
			)
		}
	case 8:
		ecm1 := xaBeX64PeepRecordEdgeEx(alHead(alTail(ins)), copyM, slotM, constM, backM, edgeCm)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			nil,
			nil,
			nil,
			nil,
			nil,
			backM,
			ecm1,
			alCons(ins, acc),
		)
	case 10:
		r := alHead(alTail(ins))
		imm := nth(2, ins)
		if ((!(lastFlags == nil)) &&
			alEq(alHead(lastFlags), alSym("cmp-ri")) &&
			(nth(1, lastFlags) == r) &&
			alEqual(nth(2, lastFlags), imm)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				[]any{alSym("cmp-ri"), r, imm},
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 13:
		r := alHead(alTail(ins))
		imm := nth(2, ins)
		if ((!(lastFlags == nil)) &&
			alEq(alHead(lastFlags), alSym("test-ri")) &&
			(nth(1, lastFlags) == r) &&
			alEqual(nth(2, lastFlags), imm)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				[]any{alSym("test-ri"), r, imm},
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 22:
		a := alHead(alTail(ins))
		b := nth(2, ins)
		bc := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlGet(b, constM) }()
		sw := func() any { if (numberp(bc) && alTruthy(xaBeX64I32Fits(bc))) { return nil }; return xaBeX64PeepTrySwapCmp(a, b, r1, refM, lastFlags) }()
		if (numberp(bc) && alTruthy(xaBeX64I32Fits(bc))) {
			return xaBeX64PeepRunEx(
				alCons([]any{10, a, bc}, r1),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else if ((!(lastFlags == nil)) &&
			alEq(alHead(lastFlags), alSym("cmp-rr")) &&
			(nth(1, lastFlags) == a) &&
			(nth(2, lastFlags) == b)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else if (!(sw == nil)) {
			return xaBeX64PeepRunEx(
				alCons(alHead(sw), alTail(sw)),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				[]any{alSym("cmp-rr"), a, b},
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 28:
		a := alHead(alTail(ins))
		b := nth(2, ins)
		if ((!(lastFlags == nil)) &&
			(a == b) &&
			alEq(alHead(lastFlags), alSym("logic")) &&
			(alTail(lastFlags) == a)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else if ((!(lastFlags == nil)) &&
			alEq(alHead(lastFlags), alSym("test-rr")) &&
			(((nth(1, lastFlags) == a) && (nth(2, lastFlags) == b)) ||
				((nth(1, lastFlags) == b) && (nth(2, lastFlags) == a)))) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				[]any{alSym("test-rr"), a, b},
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 15:
		r := alHead(alTail(ins))
		lbl := nth(2, ins)
		fold := (pairp(r1) &&
			(alHead(alHead(r1)) == 2) &&
			(nth(1, alHead(r1)) == r) &&
			(nth(2, alHead(r1)) == r) &&
			(nth(3, alHead(r1)) == 0))
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(r, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(r, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(r, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(r, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, r)
		return xaBeX64PeepRunEx(
			func() any { if alTruthy(fold) { return alTail(r1) }; return r1 }(),
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(func() any { if alTruthy(fold) { return []any{16, r, lbl} }; return ins }(), acc),
		)
	case 14:
		return xaBeX64PeepArm14(
			ins,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	case 148:
		fls := func() any { if pairp(r1) { return xaBeX64PeepFoldLeasibLoad(ins, alHead(r1)) }; return nil }()
		d := func() any { if (fls == nil) { return alHead(alTail(ins)) }; return nth(1, fls) }()
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := func() any { if ((fls == nil) && ((nth(2, ins) == 5) || (nth(3, ins) == 5))) { return nil }; return xaBeX64PeepAlXferSlotReg(d, copyM, slotM) }()
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
		return xaBeX64PeepRunEx(
			func() any { if (fls == nil) { return r1 }; return alTail(r1) }(),
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(func() any { if (fls == nil) { return ins }; return fls }(), acc),
		)
	case 145:
		return xaBeX64PeepArm145(
			ins,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	default:
		return xaBeX64PeepRunExTailB(
			ins,
			op,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	}
}

// Sign-extend an integer immediate `v` to sub-64-bit AIR width `wty` ("i8"/"i16"/"i32"), matching `movsx`
// (normalizes negative `mod` remainders so negative fixnums and BigInts match 2's-complement bit truncation).
func xaBeX64FoldTruncImm(v any, wty any) any {
	if alEqual(wty, "i8") {
		b := alMod(v, 256)
		u := func() any { if (b < 0) { return (b + 256) }; return b }()
		if (u >= 128) {
			return (u - 256)
		} else {
			return u
		}
	} else if alEqual(wty, "i16") {
		b := alMod(v, 65536)
		u := func() any { if (b < 0) { return (b + 65536) }; return b }()
		if (u >= 32768) {
			return (u - 65536)
		} else {
			return u
		}
	} else if alEqual(wty, "i32") {
		b := alMod(v, 4294967296)
		u := func() any { if (b < 0) { return (b + 4294967296) }; return b }()
		if (u >= 2147483648) {
			return (u - 4294967296)
		} else {
			return u
		}
	} else {
		return v
	}
}

// True when `op` is a narrow memory store whose width (8/16/32) is at most `w`, so it only reads the low bits.
// local
func xaBeX64PeepNarrowStoreP(op any, w any) any {
	return (((op == 39) && (w >= 8)) || ((op == 144) && (w >= 16)) || ((op == 136) && (w >= 32)))
}

// True when GPR `d` is neither a multi-value return register (rax/rcx/rdx/r8) nor callee-saved/frame/stack reg.
// local
func xaBeX64PeepDeadAtRetP(d any) any {
	return ((!(d == 0)) &&
		(!(d == 1)) &&
		(!(d == 2)) &&
		(!(d == 8)) &&
		(!(d == 3)) &&
		(!(d == 4)) &&
		(!(d == 5)) &&
		(!(d == 12)) &&
		(!(d == 13)) &&
		(!(d == 14)) &&
		(!(d == 15)))
}

// True when GPR `d` is immediately dead (overwritten without being read, or function returns with d dead) in `xs`.
// local
func xaBeX64PeepDeadAfterP(d any, xs any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 21) {
			return xaBeX64PeepDeadAtRetP(d)
		} else if (op == 4) {
			if (alHead(alTail(ins)) == d) {
				return true
			} else {
				return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
			}
		} else if (((op == 27) || (op == 163)) && (alHead(alTail(ins)) == nth(2, ins))) {
			if (alHead(alTail(ins)) == d) {
				return true
			} else {
				return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
			}
		} else if ((op == 1) ||
			(op == 2) ||
			(op == 14) ||
			(op == 38) ||
			(op == 135) ||
			(op == 143) ||
			(op == 245) ||
			(op == 261)) {
			if ((alHead(alTail(ins)) == d) && (!(nth(2, ins) == d))) {
				return true
			} else if (nth(2, ins) == d) {
				return nil
			} else {
				return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
			}
		} else if ((op == 40) ||
			(op == 42) ||
			(op == 44) ||
			(op == 148) ||
			(op == 187) ||
			(op == 246) ||
			(op == 247)) {
			if ((alHead(alTail(ins)) == d) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d))) {
				return true
			} else if ((nth(2, ins) == d) || (nth(3, ins) == d)) {
				return nil
			} else {
				return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
			}
		} else if ((op == 10) ||
			(op == 11) ||
			(op == 12) ||
			(op == 13) ||
			(op == 31) ||
			(op == 32) ||
			(op == 33) ||
			(op == 34) ||
			(op == 35) ||
			(op == 36)) {
			if ((alHead(alTail(ins)) == d) || (!(numberp(nth(2, ins))))) {
				return nil
			} else {
				return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
			}
		} else if ((op == 39) || (op == 136) || (op == 144) || (op == 3)) {
			if ((alHead(alTail(ins)) == d) || (nth(3, ins) == d)) {
				return nil
			} else {
				return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
			}
		} else if (op == 150) {
			return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
		} else if (op == 142) {
			if (alHead(alTail(ins)) == d) {
				return nil
			} else {
				return xaBeX64PeepDeadAfterP(d, alTail(xs), alWrap((fuel - 1)))
			}
		} else {
			return nil
		}
	}
}

// Try to eliminate `(189 d s)` + `(1 r d)` (e.g. `tzcnt rsi, rcx; mov rcx, rsi`) by targeting `r` directly and
// substituting straight-line uses of `d` -> `r` until `d` dies (ret/overwrite) before `r` is modified.
// Returns the rewritten tail `(cons (list 189 r s) rest')` or nil.
// local
func xaBeX64PeepTzcntCoal(d any, s any, r any, rest any, fuel int64, acc any) any {
	if ((rest == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if ((op == 21) && alTruthy(xaBeX64PeepDeadAtRetP(d))) {
			return xaRevPrepend(alCons(ins, acc), alTail(rest))
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 59) ||
			(op == 60)) {
			return nil
		} else if ((op == 4) && (!(alHead(alTail(ins)) == r))) {
			if (alHead(alTail(ins)) == d) {
				return xaRevPrepend(acc, rest)
			} else {
				return xaBeX64PeepTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), alCons(ins, acc))
			}
		} else if (((op == 57) || (op == 58) || (op == 67)) &&
			(!(d == 1)) &&
			(!(r == 1)) &&
			(!(alHead(alTail(ins)) == r)) &&
			(!(alHead(alTail(ins)) == d))) {
			return xaBeX64PeepTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), alCons(ins, acc))
		} else if (((op == 34) || (op == 35) || (op == 36) || (op == 11) || (op == 12)) &&
			(!(alHead(alTail(ins)) == r)) &&
			(!(alHead(alTail(ins)) == d))) {
			return xaBeX64PeepTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), alCons(ins, acc))
		} else if ((op == 1) && (!(alHead(alTail(ins)) == r)) && (!(alHead(alTail(ins)) == d))) {
			s2 := func() any { if (nth(2, ins) == d) { return r }; return nth(2, ins) }()
			return xaBeX64PeepTzcntCoal(
				d,
				s,
				r,
				alTail(rest),
				alWrap((fuel - 1)),
				alCons([]any{1, alHead(alTail(ins)), s2}, acc),
			)
		} else if (((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27)) &&
			(!(alHead(alTail(ins)) == r)) &&
			(!(alHead(alTail(ins)) == d))) {
			s2 := func() any { if (nth(2, ins) == d) { return r }; return nth(2, ins) }()
			return xaBeX64PeepTzcntCoal(
				d,
				s,
				r,
				alTail(rest),
				alWrap((fuel - 1)),
				alCons([]any{op, alHead(alTail(ins)), s2}, acc),
			)
		} else if (((op == 188) || (op == 45)) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
			sv := func() any { if (nth(3, ins) == d) { return r }; return nth(3, ins) }()
			nins := func() any { if pairp(alTail(alTail(alTail(alTail(ins))))) { return []any{op, nth(1, ins), nth(2, ins), sv, nth(4, ins)} }; return []any{op, nth(1, ins), nth(2, ins), sv} }()
			return xaBeX64PeepTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), alCons(nins, acc))
		} else if ((op == 148) && (!(alHead(alTail(ins)) == r)) && (!(alHead(alTail(ins)) == d))) {
			b := func() any { if (nth(2, ins) == d) { return r }; return nth(2, ins) }()
			ix := func() any { if (nth(3, ins) == d) { return r }; return nth(3, ins) }()
			if (ix == 4) {
				return nil
			} else {
				return xaBeX64PeepTzcntCoal(
					d,
					s,
					r,
					alTail(rest),
					alWrap((fuel - 1)),
					alCons([]any{148, alHead(alTail(ins)), b, ix, nth(4, ins), nth(5, ins)}, acc),
				)
			}
		} else {
			return nil
		}
	}
}

// `(145 w d s)` arm: drop redundant movsx before narrow stores (or 8-bit `and 255`) by forwarding `s` directly.
func xaBeX64PeepArm145(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	w := alHead(alTail(ins))
	d := nth(2, ins)
	s := nth(3, ins)
	sk := xaBeX64Peep145Skip(w, d, s, r1, acc, refM)
	if (!(sk == nil)) {
		return xaBeX64PeepRunEx(
			func() any { if alEq(sk, alSym("drop2")) { return alTail(r1) }; return r1 }(),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if (pairp(r1) &&
		(!(s == 4)) &&
		(!(s == 5)) &&
		alTruthy(xaBeX64PeepNarrowStoreP(alHead(alHead(r1)), w)) &&
		(nth(3, alHead(r1)) == d) &&
		(!(nth(1, alHead(r1)) == d))) {
		stIns := alHead(r1)
		nst := []any{alHead(stIns), nth(1, stIns), nth(2, stIns), s}
		if alTruthy(xaBeX64PeepDeadAfterP(d, alTail(r1), 4)) {
			return xaBeX64PeepRunEx(
				alCons(nst, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
			sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
			lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
			return xaBeX64PeepRunEx(
				alCons(nst, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				cm1,
				am1,
				sm1,
				km1,
				lf1,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	} else {
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// `(189 d s)` arm: coalesce `(189 d s)` + `(1 r d)` into `(189 r s)` when `d` dies before `r` changes.
func xaBeX64PeepArm189(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	d := alHead(alTail(ins))
	s := nth(2, ins)
	coal := func() any {
		if (pairp(r1) &&
			(alHead(alHead(r1)) == 1) &&
			(nth(2, alHead(r1)) == d) &&
			alTruthy(func() any {
				r := alHead(alTail(alHead(r1)))
				return ((!(r == d)) && (!(r == 4)) && (!(r == 5)))
			}())) {
			return xaBeX64PeepTzcntCoal(d, s, alHead(alTail(alHead(r1))), alTail(r1), 12, nil)
		} else {
			return nil
		}
	}()
	if (!(coal == nil)) {
		r := alHead(alTail(alHead(r1)))
		acc0 := func() any {
			if ((!(d == s)) &&
				pairp(acc) &&
				(alHead(alHead(acc)) == 163) &&
				(alHead(alTail(alHead(acc))) == d) &&
				(nth(2, alHead(acc)) == d)) {
				return alTail(acc)
			} else {
				return acc
			}
		}()
		acc1 := func() any { if (r == s) { return acc0 }; return alCons([]any{163, r, r}, acc0) }()
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(r, xaBeX64PeepAlDelCopy(d, copyM, nil), nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(r, xaBeX64PeepAlDelAnd(d, andM, nil), nil) }()
		sm1 := func() any { if (slotM == nil) { return nil }; return xaBeX64PeepAlDelSlotReg(r, xaBeX64PeepAlDelSlotReg(d, slotM, nil), nil) }()
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(r, xaBeX64PeepAlDelConst(d, constM, nil), nil) }()
		return xaBeX64PeepRunEx(
			coal,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			nil,
			backM,
			edgeCm,
			alCons([]any{189, r, s}, acc1),
		)
	} else {
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := func() any { if (slotM == nil) { return nil }; return xaBeX64PeepAlDelSlotReg(d, slotM, nil) }()
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// Fold `(34 d k)` (`shl d, k`, k in 1..3) + optional `(11 d imm)` / `(14 t d imm)` + optional independent
// stack reload `(2 tmp 5 off)` + `(148 dst b idx 0 disp2)` into one scaled `lea-sib` `(148 dst b d k disp)`
// when `d` (and `t`) and flags are dead after the `lea-sib`. Returns `(cons emitted-list rest)` or nil.
// local
func xaBeX64PeepFoldShlLeasib(ins any, r1 any, refM any) any {
	d := alHead(alTail(ins))
	k := nth(2, ins)
	if ((r1 == nil) || (!numberp(k)) || (k < 1) || (k > 3) || (d == 4) || (d == 5)) {
		return nil
	} else {
		ins1 := alHead(r1)
		op1 := alHead(ins1)
		if ((op1 == 148) && (nth(4, ins1) == 0)) {
			dst := nth(1, ins1)
			b := nth(2, ins1)
			i := nth(3, ins1)
			disp := nth(5, ins1)
			other := func() any {
				if ((i == d) && (!(b == d))) {
					return b
				} else if ((b == d) && (!(i == d))) {
					return i
				} else {
					return -1
				}
			}()
			r2 := alTail(r1)
			if ((other >= 0) &&
				(!((other == 5) && (disp < 0))) &&
				((dst == d) || alTruthy(xaBeX64PeepDeadAfterP(d, r2, 8))) &&
				alTruthy(xaBeX64PeepFlagsDeadNextP(r2, alTail(refM), 16))) {
				return alCons([]any{[]any{148, dst, other, d, k, disp}}, r2)
			} else {
				return nil
			}
		} else if (pairp(alTail(r1)) &&
			(((op1 == 11) && (alHead(alTail(ins1)) == d)) ||
				((op1 == 14) &&
					(nth(2, ins1) == d) &&
					(!(alHead(alTail(ins1)) == 4)) &&
					(!(alHead(alTail(ins1)) == 5))))) {
			treg := alHead(alTail(ins1))
			imm := func() any { if (op1 == 11) { return nth(2, ins1) }; return nth(3, ins1) }()
			m1 := alHead(alTail(r1))
			skipLd := ((alHead(m1) == 2) &&
				(nth(2, m1) == 5) &&
				(!(alHead(alTail(m1)) == d)) &&
				(!(alHead(alTail(m1)) == treg)) &&
				pairp(alTail(alTail(r1))) &&
				(alHead(alHead(alTail(alTail(r1)))) == 148))
			ins2 := func() any { if alTruthy(skipLd) { return alHead(alTail(alTail(r1))) }; return m1 }()
			r3 := func() any { if alTruthy(skipLd) { return alTail(alTail(alTail(r1))) }; return alTail(alTail(r1)) }()
			if (!((alHead(ins2) == 148) && (nth(4, ins2) == 0))) {
				return nil
			} else {
				dst := nth(1, ins2)
				b := nth(2, ins2)
				i := nth(3, ins2)
				sum := (imm + nth(5, ins2))
				other := func() any {
					if ((i == treg) && (!(b == treg)) && (!(b == d))) {
						return b
					} else if ((b == treg) && (!(i == treg)) && (!(i == d))) {
						return i
					} else {
						return -1
					}
				}()
				if ((other >= 0) &&
					alTruthy(xaBeX64I32Fits(sum)) &&
					(!((other == 5) && (sum < 0))) &&
					((!alTruthy(skipLd)) || ((!(alHead(alTail(m1)) == other)) && (!(alHead(alTail(m1)) == dst)))) &&
					((dst == d) || alTruthy(xaBeX64PeepDeadAfterP(d, r3, 8))) &&
					((treg == d) || (dst == treg) || alTruthy(xaBeX64PeepDeadAfterP(treg, r3, 8))) &&
					alTruthy(xaBeX64PeepFlagsDeadNextP(r3, alTail(refM), 16))) {
					return alCons(func() any { if alTruthy(skipLd) { return []any{m1, []any{148, dst, other, d, k, sum}} }; return []any{[]any{148, dst, other, d, k, sum}} }(), r3)
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// True when `(31 d 65535)` immediately after `(143 d base disp)` is dead because `d` only feeds a 16-bit/8-bit
// store `(144/39 sb sd d)` (with `sb != d`) across up to 2 pure address instructions, then `d` and flags are dead.
// local
func xaBeX64PeepU16StoreDeadMaskP(d any, xs any, refM any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 144) || (op == 39)) && (nth(3, ins) == d) && (!(nth(1, ins) == d))) {
			return alAnd(
				xaBeX64PeepDeadAfterP(d, alTail(xs), 10),
				func() any {
					return xaBeX64PeepFlagsDeadNextP(alTail(xs), alTail(refM), 32)
				},
			)
		} else if (((op == 14) || (op == 148)) &&
			(!(nth(1, ins) == d)) &&
			(!(nth(2, ins) == d)) &&
			((op == 14) || (!(nth(3, ins) == d)))) {
			return xaBeX64PeepU16StoreDeadMaskP(d, alTail(xs), refM, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// `(24 d s)` sub-rr arm: record `('cmp-rr a s)` flags when `d` was copied from an unmodified peer `a != d`.
// local
func xaBeX64PeepArm24(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, backM any, edgeCm any, acc any) any {
	d := alHead(alTail(ins))
	s := nth(2, ins)
	a := func() any { if ((copyM == nil) || (d == 4) || (d == 5)) { return d }; return xaBeX64PeepCopyRoot(d, copyM, 4) }()
	lf1 := func() any { if ((!(a == d)) && (!(a == 4)) && (!(a == 5)) && (!(s == d))) { return []any{alSym("cmp-rr"), a, s} }; return nil }()
	cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
	am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
	sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
	km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
	return xaBeX64PeepRunEx(
		r1,
		refM,
		safeSlotMin,
		hasJtblP,
		cm1,
		am1,
		sm1,
		km1,
		lf1,
		backM,
		edgeCm,
		alCons(ins, acc),
	)
}

// `(143 d base disp)` arm: drop dead `(31 d 65535)` mask when `d` only feeds a 16-bit/8-bit store.
// local
func xaBeX64PeepArm143(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	d := alHead(alTail(ins))
	dropMask := alAnd(
		(!(d == 4)),
		func() any {
			return alAnd(
				(!(d == 5)),
				func() any {
					return alAnd(
						pairp(r1),
						func() any {
							return alAnd(
								(alHead(alHead(r1)) == 31),
								func() any {
									return alAnd(
										(alHead(alTail(alHead(r1))) == d),
										func() any {
											return alAnd(
												alEqual(nth(2, alHead(r1)), 65535),
												func() any {
													return xaBeX64PeepU16StoreDeadMaskP(d, alTail(r1), refM, 3)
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
	cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
	am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
	sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
	km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
	lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
	return xaBeX64PeepRunEx(
		func() any { if alTruthy(dropMask) { return alTail(r1) }; return r1 }(),
		refM,
		safeSlotMin,
		hasJtblP,
		cm1,
		am1,
		sm1,
		km1,
		lf1,
		backM,
		edgeCm,
		alCons(ins, acc),
	)
}

// `(34 d k)` arm: fold shift + optional add/lea + optional stack reload + scale-0 `lea-sib` into one scaled `lea-sib`.
// local
func xaBeX64PeepArm34(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	fl := xaBeX64PeepFoldShlLeasib(ins, r1, refM)
	if (!(fl == nil)) {
		return xaBeX64PeepRunEx(
			xaAppendFast(alHead(fl), alTail(fl)),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else {
		d := alHead(alTail(ins))
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// Continuation of `xa-be-x64-peep-run-ex-tail`: remaining opcode arms.
func xaBeX64PeepRunExTailB(ins any, op any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 76:
		d := nth(2, ins)
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	case 140:
		d := nth(2, ins)
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		lf0 := xaBeX64PeepFlagsOnDef(lastFlags, d)
		if (pairp(r1) &&
			(alHead(alHead(r1)) == 141) &&
			(nth(1, alHead(r1)) == d) &&
			(!(d == 4)) &&
			(!(d == 5))) {
			return xaBeX64PeepRunEx(
				alTail(r1),
				refM,
				safeSlotMin,
				hasJtblP,
				cm1,
				am1,
				sm1,
				km1,
				[]any{alSym("setcc"), lf0, d, alHead(alTail(ins))},
				backM,
				edgeCm,
				alCons(alHead(r1), alCons(ins, acc)),
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				cm1,
				am1,
				sm1,
				km1,
				lf0,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 150:
		off := alHead(alTail(ins))
		imm := nth(2, ins)
		if ((off == 224) && alEqual(imm, 0)) {
			if (!(xaBeX64PeepAlGet(-1, constM) == nil)) {
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					copyM,
					andM,
					slotM,
					constM,
					lastFlags,
					backM,
					edgeCm,
					acc,
				)
			} else {
				return xaBeX64PeepRunEx(
					r1,
					refM,
					safeSlotMin,
					hasJtblP,
					copyM,
					andM,
					slotM,
					alCons(alCons(-1, true), constM),
					lastFlags,
					backM,
					edgeCm,
					alCons(ins, acc),
				)
			}
		} else if ((off >= 217) && (off <= 231)) {
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(-1, constM, nil) }()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				km1,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 71:
		off := alHead(alTail(ins))
		r := nth(2, ins)
		if ((off == 216) &&
			(r == 11) &&
			(!(constM == nil)) &&
			(!(pairp(acc) && (alHead(alHead(acc)) == 4) && alEqual(alHead(alTail(alHead(acc))), 11))) &&
			alTruthy(func() any {
				kv := xaBeX64PeepAlGet(11, constM)
				return (numberp(kv) && (!f64p(kv)) && (kv >= 2) && (kv <= 8))
			}())) {
			kv := xaBeX64PeepAlGet(11, constM)
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons([]any{150, 216, kv}, acc),
			)
		} else if ((off == 224) && (!(constM == nil)) && alEqual(xaBeX64PeepAlGet(r, constM), 0)) {
			km1 := func() any { if (!(xaBeX64PeepAlGet(-1, constM) == nil)) { return constM }; return alCons(alCons(-1, true), constM) }()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				km1,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		} else if ((off >= 217) && (off <= 231)) {
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(-1, constM, nil) }()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				km1,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 17:
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(11, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(11, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(11, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(11, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, 11)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	case 79, 94, 95, 97, 114, 168, 196, 197, 210:
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	case 41, 43, 45, 188, 211, 248:
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(-1, constM, nil) }()
		if ((alHead(alTail(ins)) == 5) || (nth(2, ins) == 5)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				nil,
				km1,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				km1,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 142:
		base := alHead(alTail(ins))
		off := nth(2, ins)
		if (!(base == 5)) {
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(-1, constM, nil) }()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				km1,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		} else if ((off < 0) && (off >= safeSlotMin)) {
			sm1 := func() any { if (slotM == nil) { return nil }; return xaBeX64PeepAlDelSlotOverlap(off, 8, slotM, nil) }()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				sm1,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				nil,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 39, 136, 144, 96, 98, 115:
		if (!(alHead(alTail(ins)) == 5)) {
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(-1, constM, nil) }()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				km1,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		} else {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				nil,
				constM,
				lastFlags,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 25, 26, 27, 31, 32, 33:
		d := alHead(alTail(ins))
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		zself := ((op == 27) && (d == nth(2, ins)))
		km0 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		km1 := func() any { if (alTruthy(zself) && (!(d == 4)) && (!(d == 5))) { return alCons(alCons(d, 0), km0) }; return km0 }()
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			func() any { if alTruthy(xaPeepNopP(ins)) { return nil }; return alCons(alSym("logic"), d) }(),
			backM,
			edgeCm,
			alCons(func() any { if alTruthy(zself) { return []any{163, d, d} }; return ins }(), acc),
		)
	case 11, 12:
		return xaBeX64PeepArm1112(
			ins,
			op,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	case 143:
		return xaBeX64PeepArm143(
			ins,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	case 16, 38, 40, 42, 44, 187, 245, 246, 247, 56, 70, 80, 84, 93, 120, 132, 135, 141, 261:
		d := alHead(alTail(ins))
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	case 77:
		d := alHead(alTail(ins))
		s := nth(2, ins)
		imm := nth(3, ins)
		sc := func() any {
			if ((!(d == 4)) &&
				(!(d == 5)) &&
				(!(s == 4)) &&
				(!(s == 5)) &&
				(!((s & 7) == 4)) &&
				alTruthy(xaBeX64PeepFlagsDeadNextP(r1, alTail(refM), 8))) {
				return xaBeX64MulLeaSc(imm)
			} else {
				return 0
			}
		}()
		if (sc > 0) {
			return xaBeX64PeepRunEx(
				alCons([]any{148, d, s, s, sc, 0}, r1),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
			sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				cm1,
				am1,
				sm1,
				km1,
				nil,
				backM,
				edgeCm,
				alCons(ins, acc),
			)
		}
	case 189:
		return xaBeX64PeepArm189(
			ins,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	case 34:
		return xaBeX64PeepArm34(
			ins,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	case 24:
		return xaBeX64PeepArm24(
			ins,
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			backM,
			edgeCm,
			acc,
		)
	case 23, 29, 30, 35, 36, 37, 57, 58, 61, 62, 67, 69, 78, 137, 183, 138, 207, 139, 163:
		d := alHead(alTail(ins))
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km0 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		km1 := func() any { if ((op == 163) && (d == nth(2, ins)) && (!(d == 4)) && (!(d == 5))) { return alCons(alCons(d, 0), km0) }; return km0 }()
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	case 9:
		tgt := alHead(alTail(ins))
		svHit := alOr(
			xaBeX64PeepRtSvP(tgt),
			func() any {
				return alAnd(
					vecp(backM),
					func() any {
						return alAnd(
							(alLen(backM) > 3),
							func() any {
								return func() any {
									svm := alVecRef(backM, 3)
									return ((!(svm == nil)) && alHas(svm, tgt))
								}()
							},
						)
					},
				)
			},
		)
		km1 := func() any { if alTruthy(svHit) { return []any{alCons(-1, true)} }; return nil }()
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			nil,
			nil,
			nil,
			km1,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	default:
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			nil,
			nil,
			nil,
			nil,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// `(0 lbl)` arm: drop unreferenced local labels and refresh alias/const/slot state at join points from edge records.
func xaBeX64PeepArm0(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	lbl := alHead(alTail(ins))
	fallP := alAnd(
		pairp(acc),
		func() any {
			return func() any {
				pop := alHead(alHead(acc))
				return (!((pop == 7) || (pop == 8) || (pop == 21) || (pop == 60)))
			}()
		},
	)
	acc1 := xaBeX64PeepTrimAccLbl(acc, lbl)
	bm := xaBeX64PeepCfgBm(backM)
	if ((!alTruthy(hasJtblP)) && alTruthy(xaBeX64PeepLocalLblP(lbl)) && (!(alHas(alHead(refM), lbl)))) {
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			alCons(ins, acc1),
		)
	} else if ((!(bm == nil)) &&
		(!(alHas(bm, lbl))) &&
		alTruthy(xaBeX64PeepLocalLblP(lbl)) &&
		alHas(edgeCm, lbl)) {
		ec := alGet(edgeCm, lbl)
		ecCm := nth(0, ec)
		ecSm := nth(1, ec)
		ecKm := nth(2, ec)
		cmIn := func() any { if alTruthy(fallP) { return xaBeX64PeepAlIsect(copyM, ecCm, nil) }; return ecCm }()
		smIn := func() any { if alTruthy(fallP) { return xaBeX64PeepAlIsect(slotM, ecSm, nil) }; return ecSm }()
		kmIn := func() any { if alTruthy(fallP) { return xaBeX64PeepAlIsect(constM, ecKm, nil) }; return ecKm }()
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cmIn,
			nil,
			smIn,
			kmIn,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc1),
		)
	} else if (vecp(backM) && alTruthy(xaBeX64PeepLocalLblP(lbl)) && (!(alHas(alVecRef(backM, 2), lbl)))) {
		fact := alGet(alVecRef(backM, 1), lbl)
		if (alTruthy(fallP) && pairp(fact) && alEq(alHead(fact), alSym("cold-clob"))) {
			k := xaBeX64PeepKillMask(alTail(fact), copyM, slotM)
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				alHead(k),
				nil,
				alTail(k),
				nil,
				nil,
				backM,
				edgeCm,
				alCons(ins, acc1),
			)
		} else {
			ps := func() any { if (pairp(fact) && alEq(alHead(fact), alSym("slot"))) { return alTail(fact) }; return nil }()
			smIn := func() any {
				if (pairp(ps) &&
					(alHead(ps) >= safeSlotMin) &&
					((!alTruthy(fallP)) ||
						alTruthy(func() any {
							h := xaBeX64PeepAlGet(alHead(ps), slotM)
							return ((!(h == nil)) && (h == alTail(ps)))
						}()))) {
					return []any{ps}
				} else {
					return nil
				}
			}()
			pc := func() any { if (pairp(fact) && alEq(alHead(fact), alSym("copy"))) { return alTail(fact) }; return nil }()
			cmIn := func() any {
				if (pairp(pc) &&
					((!alTruthy(fallP)) ||
						alTruthy(func() any {
							h1 := xaBeX64PeepAlGet(alHead(pc), copyM)
							h2 := xaBeX64PeepAlGet(alTail(pc), copyM)
							return (((!(h1 == nil)) && (h1 == alTail(pc))) || ((!(h2 == nil)) && (h2 == alHead(pc))))
						}()))) {
					return []any{pc}
				} else {
					return nil
				}
			}()
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				cmIn,
				nil,
				smIn,
				nil,
				nil,
				backM,
				edgeCm,
				alCons(ins, acc1),
			)
		}
	} else {
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			nil,
			nil,
			nil,
			nil,
			nil,
			backM,
			edgeCm,
			alCons(ins, acc1),
		)
	}
}

// `(1 d s)` mov-rr arm: see earlier commit for full behavior comment.
func xaBeX64PeepArm1(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	d := alHead(alTail(ins))
	s := nth(2, ins)
	sc := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlGet(s, constM) }()
	fcl := func() any { if (pairp(r1) && (!(d == 4)) && (!(d == 5)) && (!(d == s))) { return xaBeX64PeepFoldLeaLoad([]any{14, d, s, 0}, alHead(r1)) }; return nil }()
	cs := func() any { if (fcl == nil) { return xaBeX64PeepTryCommSwap(d, s, r1, refM) }; return nil }()
	if (d == s) {
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if (!(fcl == nil)) {
		return xaBeX64PeepRunEx(
			alCons(fcl, alTail(r1)),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if (!(cs == nil)) {
		return xaBeX64PeepRunEx(
			alCons(cs, alTail(alTail(r1))),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if ((!(d == 4)) &&
		(!(d == 5)) &&
		(!(d == 11)) &&
		(!(s == 4)) &&
		(!(s == 5)) &&
		(!(s == 11)) &&
		(!(d == s)) &&
		pairp(r1) &&
		(alHead(alHead(r1)) == 2) &&
		(alHead(alTail(alHead(r1))) == 11) &&
		(nth(2, alHead(r1)) == 5) &&
		numberp(nth(3, alHead(r1))) &&
		(nth(3, alHead(r1)) < 0) &&
		pairp(alTail(r1)) &&
		alTruthy(func() any {
			i2 := alHead(alTail(r1))
			return alAnd(
				((alHead(i2) == 23) ||
					(alHead(i2) == 25) ||
					(alHead(i2) == 26) ||
					(alHead(i2) == 27) ||
					(alHead(i2) == 37)),
				func() any {
					return alAnd(
						(alHead(alTail(i2)) == d),
						func() any {
							return alAnd(
								(nth(2, i2) == 11),
								func() any {
									return xaBeX64PeepDeadAfterP(11, alTail(alTail(r1)), 10)
								},
							)
						},
					)
				},
			)
		}())) {
		ld := alHead(r1)
		alu := alHead(alTail(r1))
		r3 := alTail(alTail(r1))
		return xaBeX64PeepRunEx(
			alCons([]any{2, d, 5, nth(3, ld)}, alCons([]any{alHead(alu), d, s}, r3)),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if ((s == 11) &&
		(!(d == 4)) &&
		(!(d == 5)) &&
		(!(d == 11)) &&
		pairp(r1) &&
		(alHead(alHead(r1)) == 33) &&
		(nth(1, alHead(r1)) == d) &&
		pairp(alTail(r1)) &&
		(alHead(alHead(alTail(r1))) == 190) &&
		alTruthy(func() any {
			rmw := alHead(alTail(r1))
			return alAnd(
				(nth(3, rmw) == d),
				func() any {
					return alAnd(
						(!(nth(1, rmw) == d)),
						func() any {
							return alAnd(
								(!(nth(2, rmw) == d)),
								func() any {
									return alAnd(
										(!(nth(1, rmw) == 11)),
										func() any {
											return alAnd(
												(!(nth(2, rmw) == 11)),
												func() any {
													return alAnd(
														xaBeX64PeepDeadAfterP(d, alTail(alTail(r1)), 6),
														func() any {
															return xaBeX64PeepDeadAfterP(11, alTail(alTail(r1)), 6)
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
		xorI := alHead(r1)
		rmw := alHead(alTail(r1))
		nxor := []any{33, 11, nth(2, xorI)}
		nrmw := []any{190, nth(1, rmw), nth(2, rmw), 11, nth(4, rmw), nth(5, rmw)}
		return xaBeX64PeepRunEx(
			alCons(nxor, alCons(nrmw, alTail(alTail(r1)))),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if ((!(d == 4)) && (!(d == 5)) && pairp(r1) && alTruthy(xaBeX64PeepOverwritesGprP(alHead(r1), d))) {
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if (pairp(r1) && (alHead(alHead(r1)) == 31) && (nth(1, alHead(r1)) == d)) {
		ins1 := alHead(r1)
		imm := nth(2, ins1)
		r2 := alTail(r1)
		curAnd := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlGet(d, andM) }()
		nextCmpP := alAnd(
			(!(curAnd == nil)),
			func() any {
				return alAnd(
					(alHead(curAnd) == s),
					func() any {
						return alAnd(
							(alTail(curAnd) == imm),
							func() any {
								return alAnd(
									pairp(r2),
									func() any {
										return func() any {
											op2 := alHead(alHead(r2))
											return (((op2 == 10) && (nth(1, alHead(r2)) == d)) ||
												((op2 == 22) && ((nth(1, alHead(r2)) == d) || (nth(2, alHead(r2)) == d))))
										}()
									},
								)
							},
						)
					},
				)
			},
		)
		if alTruthy(nextCmpP) {
			return xaBeX64PeepRunEx(
				r2,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				nil,
				backM,
				edgeCm,
				acc,
			)
		} else {
			cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			am1 := alCons(alCons(d, alCons(s, imm)), func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }())
			sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
			km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
			return xaBeX64PeepRunEx(
				r2,
				refM,
				safeSlotMin,
				hasJtblP,
				cm1,
				am1,
				sm1,
				km1,
				alCons(alSym("logic"), d),
				backM,
				edgeCm,
				alCons(ins1, alCons(ins, acc)),
			)
		}
	} else if ((!(copyM == nil)) &&
		alTruthy(func() any {
			c1 := xaBeX64PeepAlGet(d, copyM)
			c2 := xaBeX64PeepAlGet(s, copyM)
			return (((!(c1 == nil)) && (c1 == s)) || ((!(c2 == nil)) && (c2 == d)))
		}())) {
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if ((!(d == 4)) &&
		(!(d == 5)) &&
		numberp(sc) &&
		alTruthy(xaBeX64I32Fits(sc)) &&
		(!(alTruthy(xaBeX64PeepFeedsFxGuardP(d, r1, 4)))) &&
		(!(alTruthy(xaBeX64PeepPredCopyP(d, s, r1, copyM, backM))))) {
		return xaBeX64PeepRunEx(
			alCons([]any{4, d, sc}, r1),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if ((!(d == 4)) &&
		(!(s == 4)) &&
		(!(d == 5)) &&
		(!(s == 5)) &&
		pairp(r1) &&
		((alHead(alHead(r1)) == 11) || (alHead(alHead(r1)) == 12)) &&
		(nth(1, alHead(r1)) == d) &&
		alTruthy(func() any {
			disp := func() any { if (alHead(alHead(r1)) == 11) { return nth(2, alHead(r1)) }; return alWrap((0 - nth(2, alHead(r1)))) }()
			return alAnd(
				xaBeX64I32Fits(disp),
				func() any {
					return xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 16)
				},
			)
		}())) {
		disp := func() any { if (alHead(alHead(r1)) == 11) { return nth(2, alHead(r1)) }; return alWrap((0 - nth(2, alHead(r1)))) }()
		if (disp == 0) {
			return xaBeX64PeepRunEx(
				alCons(ins, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			cmPost := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			return xaBeX64PeepRunEx(
				alCons([]any{14, d, s, disp}, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				cmPost,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		}
	} else if ((!(d == 4)) &&
		(!(s == 4)) &&
		(!(d == 5)) &&
		(!(s == 5)) &&
		pairp(r1) &&
		(alHead(alHead(r1)) == 23) &&
		(nth(1, alHead(r1)) == d) &&
		alTruthy(func() any {
			rawR2 := nth(2, alHead(r1))
			cmD := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			r2 := xaBeX64PeepCopyRoot(rawR2, cmD, 4)
			return alAnd(
				(!(rawR2 == d)),
				func() any {
					return alAnd(
						(!(r2 == d)),
						func() any {
							return alAnd(
								(!(r2 == 4)),
								func() any {
									return alAnd(
										(!(r2 == 5)),
										func() any {
											return alAnd(
												((!((r2 & 7) == 4)) || (!((s & 7) == 4))),
												func() any {
													return xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 8)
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
		cmD := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		r2 := xaBeX64PeepCopyRoot(nth(2, alHead(r1)), cmD, 4)
		swp := ((r2 & 7) == 4)
		lb := func() any { if alTruthy(swp) { return r2 }; return s }()
		li := func() any { if alTruthy(swp) { return s }; return r2 }()
		return xaBeX64PeepRunEx(
			alCons([]any{148, d, lb, li, 0, 0}, alTail(r1)),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if ((!(d == 4)) &&
		(!(s == 4)) &&
		(!(d == 5)) &&
		(!(s == 5)) &&
		(!((s & 7) == 4)) &&
		pairp(r1) &&
		(alHead(alHead(r1)) == 34) &&
		(nth(1, alHead(r1)) == d) &&
		(nth(2, alHead(r1)) == 1) &&
		alTruthy(xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 8))) {
		return xaBeX64PeepRunEx(
			alCons([]any{148, d, s, s, 0, 0}, alTail(r1)),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else {
		cm0 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		cm1 := func() any { if ((d == 4) || (d == 5) || (s == 4) || (s == 5)) { return cm0 }; return alCons(alCons(d, s), cm0) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// `(2 r base off)` load arm.
func xaBeX64PeepArm2(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	r := alHead(alTail(ins))
	base := nth(2, ins)
	off := nth(3, ins)
	spP := ((base == 5) && (off < 0) && (off >= safeSlotMin))
	cached := func() any { if (alTruthy(spP) && (!(slotM == nil))) { return xaBeX64PeepAlGet(off, slotM) }; return nil }()
	if ((!(cached == nil)) && (cached == r)) {
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else if (!(cached == nil)) {
		return xaBeX64PeepRunEx(
			alCons([]any{1, r, cached}, r1),
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			lastFlags,
			backM,
			edgeCm,
			acc,
		)
	} else {
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(r, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(r, andM, nil) }()
		sm0 := xaBeX64PeepAlXferSlotReg(
			r,
			copyM,
			func() any { if (alTruthy(spP) && (!(slotM == nil))) { return xaBeX64PeepAlDelSlotOff(off, slotM, nil) }; return slotM }(),
		)
		sm1 := func() any { if (alTruthy(spP) && (!(r == 5))) { return alCons(alCons(off, r), sm0) }; return sm0 }()
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(r, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, r)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// `(5 cc tgt)` jcc arm.
func xaBeX64PeepArm5(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	cc := alHead(alTail(ins))
	tgt := nth(2, ins)
	jtblFnP := alOr(
		hasJtblP,
		func() any {
			return alOr(
				alAnd(
					vecp(backM),
					func() any {
						return alAnd(
							(alLen(backM) > 2),
							func() any {
								return func() any {
									r0 := alVecRef(backM, 2)
									return ((!(r0 == nil)) && (alLen(r0) > 0))
								}()
							},
						)
					},
				),
				func() any {
					return (vecp(backM) && (alLen(backM) > 4) && (!(alVecRef(backM, 4) == nil)))
				},
			)
		},
	)
	stJcc := func() any { if ((!alTruthy(jtblFnP)) && alTruthy(xaBeX64PeepLocalLblP(tgt))) { return xaBeX64PeepStaticJcc(cc, lastFlags, constM) }; return nil }()
	if alEq(stJcc, alSym("not-taken")) {
		acc1 := xaBeX64PeepTrimDeadCmp(acc, r1, alTail(refM))
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			copyM,
			andM,
			slotM,
			constM,
			func() any { if alEq(acc1, acc) { return lastFlags }; return nil }(),
			backM,
			edgeCm,
			acc1,
		)
	} else if alEq(stJcc, alSym("taken")) {
		if alTruthy(xaBeX64PeepLeadingLblP(r1, tgt)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else {
			ecm1 := xaBeX64PeepRecordEdgeEx(tgt, copyM, slotM, constM, backM, edgeCm)
			return xaBeX64PeepRunEx(
				xaBeX64PeepSkipDeadToLbl(r1),
				refM,
				safeSlotMin,
				hasJtblP,
				nil,
				nil,
				nil,
				nil,
				nil,
				backM,
				ecm1,
				alCons([]any{7, tgt}, acc),
			)
		}
	} else {
		r1s := func() any { if alTruthy(hasJtblP) { return r1 }; return xaBeX64PeepSkipUnrefLbls(r1, refM) }()
		if alTruthy(xaBeX64PeepLeadingLblP(r1, tgt)) {
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				lastFlags,
				backM,
				edgeCm,
				acc,
			)
		} else if (pairp(r1s) &&
			(alHead(alHead(r1s)) == 7) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(r1s)))) &&
			alTruthy(xaBeX64PeepLeadingLblP(alTail(r1s), tgt))) {
			bc := xaBeX64PeepBranchConsts(cc, lastFlags, constM)
			tkKm := alHead(bc)
			flKm := alTail(bc)
			tgt2 := nth(1, alHead(r1s))
			inv := []any{5, xaBeX64InvertCc(cc), tgt2}
			dropInv := xaBeX64PeepLeadingLblP(alTail(r1s), tgt2)
			ecm1 := func() any { if alTruthy(dropInv) { return edgeCm }; return xaBeX64PeepRecordEdgeEx(tgt2, copyM, slotM, flKm, backM, edgeCm) }()
			return xaBeX64PeepRunEx(
				alTail(r1s),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				func() any { if alTruthy(dropInv) { return constM }; return tkKm }(),
				lastFlags,
				backM,
				ecm1,
				func() any { if alTruthy(dropInv) { return acc }; return alCons(inv, acc) }(),
			)
		} else {
			bc := xaBeX64PeepBranchConsts(cc, lastFlags, constM)
			tkKm := alHead(bc)
			flKm := alTail(bc)
			ecm1 := xaBeX64PeepRecordEdgeEx(tgt, copyM, slotM, tkKm, backM, edgeCm)
			return xaBeX64PeepRunEx(
				r1,
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				flKm,
				lastFlags,
				backM,
				ecm1,
				alCons(ins, acc),
			)
		}
	}
}

// `(14 d base disp)` lea-disp arm.
func xaBeX64PeepArm14(ins any, r1 any, refM any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, constM any, lastFlags any, backM any, edgeCm any, acc any) any {
	folded := func() any {
		if pairp(r1) {
			return alOr(
				xaBeX64PeepFoldLeaCopy(ins, r1),
				func() any {
					return xaBeX64PeepFoldLeaLoad(ins, alHead(r1))
				},
			)
		} else {
			return nil
		}
	}()
	if (!(folded == nil)) {
		r := nth(1, folded)
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(r, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(r, andM, nil) }()
		fpEsc := ((alHead(folded) == 148) && ((nth(2, folded) == 5) || (nth(3, folded) == 5)))
		sm1 := func() any { if alTruthy(fpEsc) { return nil }; return xaBeX64PeepAlXferSlotReg(r, copyM, slotM) }()
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(r, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, r)
		return xaBeX64PeepRunEx(
			alTail(r1),
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(folded, acc),
		)
	} else if (pairp(r1) &&
		alTruthy(func() any {
			d := alHead(alTail(ins))
			base := nth(2, ins)
			ins1 := alHead(r1)
			return alAnd(
				(!(d == 4)),
				func() any {
					return alAnd(
						(!(d == 5)),
						func() any {
							return alAnd(
								(!(base == 4)),
								func() any {
									return alAnd(
										(!(base == 5)),
										func() any {
											return alAnd(
												((alHead(ins1) == 11) || (alHead(ins1) == 12)),
												func() any {
													return alAnd(
														(nth(1, ins1) == d),
														func() any {
															return func() any {
																sum := (nth(3, ins) + func() any { if (alHead(ins1) == 11) { return nth(2, ins1) }; return alWrap((0 - nth(2, ins1))) }())
																return alAnd(
																	xaBeX64I32Fits(sum),
																	func() any {
																		return xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 8)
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
		}())) {
		d := alHead(alTail(ins))
		base := nth(2, ins)
		ins1 := alHead(r1)
		sum := (nth(3, ins) + func() any { if (alHead(ins1) == 11) { return nth(2, ins1) }; return alWrap((0 - nth(2, ins1))) }())
		if ((sum == 0) && (d == base)) {
			return xaBeX64PeepRunEx(
				alTail(r1),
				refM,
				safeSlotMin,
				hasJtblP,
				copyM,
				andM,
				slotM,
				constM,
				nil,
				backM,
				edgeCm,
				acc,
			)
		} else if (sum == 0) {
			cmPost := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			return xaBeX64PeepRunEx(
				alCons([]any{1, d, base}, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				cmPost,
				andM,
				slotM,
				constM,
				nil,
				backM,
				edgeCm,
				acc,
			)
		} else {
			cmPost := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			return xaBeX64PeepRunEx(
				alCons([]any{14, d, base, sum}, alTail(r1)),
				refM,
				safeSlotMin,
				hasJtblP,
				cmPost,
				andM,
				slotM,
				constM,
				nil,
				backM,
				edgeCm,
				acc,
			)
		}
	} else if (pairp(r1) &&
		(alHead(alHead(r1)) == 23) &&
		(nth(1, alHead(r1)) == alHead(alTail(ins))) &&
		alTruthy(func() any {
			d := alHead(alTail(ins))
			base := nth(2, ins)
			rawR2 := nth(2, alHead(r1))
			cmD := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
			r2 := xaBeX64PeepCopyRoot(rawR2, cmD, 4)
			return alAnd(
				(!(d == 4)),
				func() any {
					return alAnd(
						(!(d == 5)),
						func() any {
							return alAnd(
								(!(base == 4)),
								func() any {
									return alAnd(
										(!(base == 5)),
										func() any {
											return alAnd(
												(!(rawR2 == d)),
												func() any {
													return alAnd(
														(!(r2 == d)),
														func() any {
															return alAnd(
																(!(r2 == 4)),
																func() any {
																	return alAnd(
																		(!(r2 == 5)),
																		func() any {
																			return alAnd(
																				((!((r2 & 7) == 4)) || (!((base & 7) == 4))),
																				func() any {
																					return xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 8)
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
		d := alHead(alTail(ins))
		base := nth(2, ins)
		cmD := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		r2 := xaBeX64PeepCopyRoot(nth(2, alHead(r1)), cmD, 4)
		swp := ((r2 & 7) == 4)
		lb := func() any { if alTruthy(swp) { return r2 }; return base }()
		li := func() any { if alTruthy(swp) { return base }; return r2 }()
		return xaBeX64PeepRunEx(
			alCons([]any{148, d, lb, li, 0, nth(3, ins)}, alTail(r1)),
			refM,
			safeSlotMin,
			hasJtblP,
			cmD,
			andM,
			slotM,
			constM,
			nil,
			backM,
			edgeCm,
			acc,
		)
	} else {
		d := alHead(alTail(ins))
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeX64PeepAlDelCopy(d, copyM, nil) }()
		am1 := func() any { if (andM == nil) { return nil }; return xaBeX64PeepAlDelAnd(d, andM, nil) }()
		sm1 := func() any { if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) { return nil }; return xaBeX64PeepAlXferSlotReg(d, copyM, slotM) }()
		km1 := func() any { if (constM == nil) { return nil }; return xaBeX64PeepAlDelConst(d, constM, nil) }()
		lf1 := xaBeX64PeepFlagsOnDef(lastFlags, d)
		return xaBeX64PeepRunEx(
			r1,
			refM,
			safeSlotMin,
			hasJtblP,
			cm1,
			am1,
			sm1,
			km1,
			lf1,
			backM,
			edgeCm,
			alCons(ins, acc),
		)
	}
}

// R2/R3 post-liveness micro-peepholes (relocated from xa_be_x64_opts_b.aln to keep < 3000 LOC).
// True when `tgt` appears at the head of `xs` separated only by labels/alignment/NOP metadata.
// local
func xaBeX64PpLeadLblP(xs any, tgt any) any {
	if (xs == nil) {
		return nil
	} else if ((alHead(alHead(xs)) == 0) && alEqual(nth(1, alHead(xs)), tgt)) {
		return true
	} else if ((alHead(alHead(xs)) == 0) ||
		(alHead(alHead(xs)) == 50) ||
		(alHead(alHead(xs)) == 51) ||
		(alHead(alHead(xs)) == 191)) {
		return xaBeX64PpLeadLblP(alTail(xs), tgt)
	} else {
		return nil
	}
}

// Collect referenced label keys across `ir` so `pp-try-r2` can safely skip unreferenced `(0 lbl)` labels between `jcc` and `jmp`.
// local
func xaBeX64PpRefLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		m1 := func() any {
			if ((op == 5) || (op == 6)) {
				return alPut(m, nth(2, ins), true)
			} else if ((op == 7) || (op == 8) || (op == 9) || (op == 47)) {
				return alPut(m, nth(1, ins), true)
			} else if ((op == 15) || (op == 16) || (op == 180)) {
				return alPut(m, nth(2, ins), true)
			} else if (op == 17) {
				return alPut(m, nth(1, ins), true)
			} else {
				return m
			}
		}()
		return xaBeX64PpRefLbls(alTail(xs), m1)
	}
}

// Bail out of unref-label skipping whenever `ir` contains any jump table (47), RIP-relative/address-taken label
// reference (15/16/17/180), or debug location anchor (50).
// local
func xaBeX64PpHasIndirectLblP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 47) || (op == 15) || (op == 16) || (op == 17) || (op == 180) || (op == 50))
	}()) {
		return true
	} else {
		return xaBeX64PpHasIndirectLblP(alTail(xs))
	}
}

// local
func xaBeX64PpSkipUnref(xs any, refM any) any {
	if ((xs == nil) || (refM == nil)) {
		return xs
	} else if ((alHead(alHead(xs)) == 0) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs)))) &&
		(!(alHas(refM, nth(1, alHead(xs)))))) {
		return xaBeX64PpSkipUnref(alTail(xs), refM)
	} else {
		return xs
	}
}

// R2 post-liveness micro-peepholes: returns `(cons rev-emitted rest)` or nil.
// Rules (15)-(16) strictly require full 128-bit `op 97` (`movupd-xm` load) and `op 152` (`movapd` move) for EVERY matched
// copy, preserving exact IEEE-754 operand order and 128-bit exit states.
// Rule (14) is restricted strictly to scalar `op 94` (`movsd`, never `152` `movapd`) so upper 64-bit lanes are never disturbed.
// `no-mv-ret-p` ONLY marks `rcx/r8` dead at `ret` inside `xa-be-x64-pp-r2-dead-wl` (`rax` and `rdx` stay live at `ret`);
// legacy helpers (`dead-at-lbl-p` / `overwrites-soon-sr-p`) always receive `nil`.
// Collect local label positions `lbl -> idx` and set of loop-header labels targeted by any backward jump
// so Rule 26 inverts `(5|6 cc L_out) (7|8 L_back)` whenever `L_back` is a backward loop edge (`pos(L_back) < cur`)
// and `L_out` is either forward (`pos(L_out) > cur`), an outer loop (`pos(L_out) < pos(L_back)`), or NOT a loop header!
// local
func xaBeX64PpLblPos(xs any, i int64, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaBeX64PpLblPos(
			alTail(xs),
			alWrap((i + 1)),
			func() any {
				if ((alHead(ins) == 0) &&
					alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
					(!(alHas(m, nth(1, ins))))) {
					return alPut(m, nth(1, ins), i)
				} else {
					return m
				}
			}(),
		)
	}
}

// local
func xaBeX64PpBkHdrs(xs any, i int64, lposM any, bm any) any {
	if (xs == nil) {
		return bm
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		tgt := func() any {
			if ((op == 5) || (op == 6)) {
				return nth(2, ins)
			} else if ((op == 7) || (op == 8)) {
				return nth(1, ins)
			} else {
				return nil
			}
		}()
		p := func() any { if (tgt == nil) { return nil }; return alGet(lposM, tgt) }()
		return xaBeX64PpBkHdrs(
			alTail(xs),
			alWrap((i + 1)),
			lposM,
			func() any { if (numberp(p) && (p < i)) { return alPut(bm, tgt, true) }; return bm }(),
		)
	}
}

// R17-4: Pure Leaf Sub-CFG Shrink-Wrap Parser (called from `xa-be-x64-sw-collect-exits` in `xa_be_x64_opts_b.aln`).
// Validates a self-contained frameless leaf sub-CFG (0 calls, 0 traps, 0 rsp/rbp/callee-saved touches, only caller-saved
// pure ops, non-frame heap stores, internal local branches, and clean `(21)` epilogues) up to 48 blocks / 360 insns.
// local
func xaBeX64SwLeafRegOkP(r int64, forbidM int64) bool {
	return ((r >= 0) && (r <= 15) && ((alWrap(alShl(1, r)) & forbidM) == 0))
}

// Return the GPR read|write mask of a pure leaf-CFG op (GPR-only, zero SIMD/calls/traps/forbid-m), or -1.
// local
func xaBeX64SwLeafInsRw(ins any, forbidM int64) int64 {
	op := alHead(ins)
	if ((op == 3) || (op == 39) || (op == 136) || (op == 144)) {
		r1 := nth(1, ins)
		r3 := nth(3, ins)
		if (alTruthy(xaBeX64SwLeafRegOkP(r1, forbidM)) && alTruthy(xaBeX64SwLeafRegOkP(r3, forbidM))) {
			return (alWrap(alShl(1, r1)) | alWrap(alShl(1, r3)))
		} else {
			return -1
		}
	} else if ((op == 41) || (op == 43) || (op == 45) || (op == 188) || (op == 248)) {
		r1 := nth(1, ins)
		r2 := nth(2, ins)
		r3 := nth(3, ins)
		if (alTruthy(xaBeX64SwLeafRegOkP(r1, forbidM)) &&
			alTruthy(xaBeX64SwLeafRegOkP(r2, forbidM)) &&
			alTruthy(xaBeX64SwLeafRegOkP(r3, forbidM))) {
			return (alWrap(alShl(1, r1)) | (alWrap(alShl(1, r2)) | alWrap(alShl(1, r3))))
		} else {
			return -1
		}
	} else {
		pi := xaBeX64SwPureInfo(ins, true)
		if ((!(pi == nil)) && ((alHead(pi) & forbidM) == 0) && ((alTail(pi) & forbidM) == 0)) {
			return (alHead(pi) | alTail(pi))
		} else {
			return -1
		}
	}
}

// local
func xaBeX64SwLeafBlk(xs any, rem int64, forbidM int64, rwm int64, acc any, succs any) any {
	epi := xaBeX64SwParseEpi(xs, 0)
	if ((!(epi == nil)) && (alHead(epi) == 21)) {
		return []any{reverse(alCons([]any{21}, acc)), succs, rem, rwm}
	} else if ((xs == nil) || (rem <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			if alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) {
				return []any{reverse(alCons([]any{7, nth(1, ins)}, acc)), alCons(nth(1, ins), succs), rem, rwm}
			} else {
				return nil
			}
		} else if ((op == 7) || (op == 8)) {
			if alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) {
				return []any{
					reverse(alCons([]any{7, nth(1, ins)}, acc)),
					alCons(nth(1, ins), succs),
					alWrap((rem - 1)),
					rwm,
				}
			} else {
				return nil
			}
		} else if ((op == 5) || (op == 6)) {
			if alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))) {
				return xaBeX64SwLeafBlk(
					alTail(xs),
					alWrap((rem - 1)),
					forbidM,
					rwm,
					alCons([]any{5, nth(1, ins), nth(2, ins)}, acc),
					alCons(nth(2, ins), succs),
				)
			} else {
				return nil
			}
		} else if ((op == 51) || (op == 191)) {
			return xaBeX64SwLeafBlk(alTail(xs), alWrap((rem - 1)), forbidM, rwm, acc, succs)
		} else {
			irw := xaBeX64SwLeafInsRw(ins, forbidM)
			if (irw >= 0) {
				return xaBeX64SwLeafBlk(alTail(xs), alWrap((rem - 1)), forbidM, (rwm | irw), alCons(ins, acc), succs)
			} else {
				return nil
			}
		}
	}
}

// local
func xaBeX64SwLeafWl(wl any, tails any, brem int64, irem int64, forbidM int64, rwm int64, ord any, bm any) any {
	if (wl == nil) {
		return []any{alSym("leaf-cfg"), reverse(ord), bm, rwm}
	} else if alHas(bm, alHead(wl)) {
		return xaBeX64SwLeafWl(alTail(wl), tails, brem, irem, forbidM, rwm, ord, bm)
	} else if (brem <= 0) {
		return nil
	} else {
		lbl := alHead(wl)
		tl := alGet(tails, lbl)
		if (tl == nil) {
			return nil
		} else {
			br := xaBeX64SwLeafBlk(tl, irem, forbidM, rwm, nil, nil)
			if (br == nil) {
				return nil
			} else {
				return xaBeX64SwLeafWl(
					xaRevPrepend(nth(1, br), alTail(wl)),
					tails,
					alWrap((brem - 1)),
					nth(2, br),
					forbidM,
					nth(3, br),
					alCons(lbl, ord),
					alPut(bm, lbl, nth(0, br)),
				)
			}
		}
	}
}

// Parse a SysV-only pure leaf sub-CFG (disabled on Win64 where rsi/rdi/xmm6..15 are callee-saved; GPR-only).
func xaBeX64SwParseLeafCfg(rootLbl any, tails any, forbidM int64, win64P any) any {
	if (alTruthy(win64P) || (tails == nil) || (!(alHas(tails, rootLbl)))) {
		return nil
	} else {
		return xaBeX64SwLeafWl([]any{rootLbl}, tails, 48, 360, (61496 | forbidM), 0, nil, map[any]any{})
	}
}

// Convenience entry point indexing `ir` via `xa-be-x64-sw-local-tails` before `xa-be-x64-sw-parse-leaf-cfg`.
func xaBeX64SwParseLeafCfgIr(rootLbl any, ir any, forbidM int64, win64P any) any {
	return xaBeX64SwParseLeafCfg(rootLbl, xaBeX64SwLocalTails(ir, map[any]any{}), forbidM, win64P)
}

// local
func xaBeX64SwLeafRmap(ord any, cmod any, m any) any {
	if (ord == nil) {
		return alCons(m, cmod)
	} else {
		lp := xaCmodLabel(".Lsw_", cmod)
		return xaBeX64SwLeafRmap(alTail(ord), alTail(lp), alPut(m, alHead(ord), alHead(lp)))
	}
}

// local
func xaBeX64SwLeafRwBlk(xs any, rm any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		ni := func() any {
			if ((op == 5) && alHas(rm, nth(2, ins))) {
				return []any{5, nth(1, ins), alGet(rm, nth(2, ins))}
			} else if ((op == 7) && alHas(rm, nth(1, ins))) {
				return []any{7, alGet(rm, nth(1, ins))}
			} else {
				return ins
			}
		}()
		return xaBeX64SwLeafRwBlk(alTail(xs), rm, alCons(ni, acc))
	}
}

// local
func xaBeX64SwLeafEmitLoop(ord any, bm any, rm any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		lbl := alHead(ord)
		nlbl := alGet(rm, lbl)
		return xaBeX64SwLeafEmitLoop(
			alTail(ord),
			bm,
			rm,
			xaBeX64SwLeafRwBlk(alGet(bm, lbl), rm, alCons([]any{0, nlbl}, acc)),
		)
	}
}

func xaBeX64SwEmitLeafCfg(spec any, slbl any, cmod any, stubsAcc any) any {
	ord := nth(1, spec)
	bm := nth(2, spec)
	rr := xaBeX64SwLeafRmap(alTail(ord), cmod, alPut(map[any]any{}, alHead(ord), slbl))
	return alCons(xaBeX64SwLeafEmitLoop(ord, bm, alHead(rr), stubsAcc), alTail(rr))
}

// Collect 32-bit store displacements `(136 base disp val)` and `(43 base idx val [disp])` so Rule 24 skips
// `movsxd-rm32` (`op 261`) on fields written in the same function (preventing Zen 4 STLF replay stalls on
// sign-extending loads forwarding from 32-bit stores while preserving `op 261` on read-only fields).
// local
func xaBeX64PpSt32Disps(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		return xaBeX64PpSt32Disps(
			alTail(xs),
			func() any {
				if (op == 136) {
					return alPut(m, nth(2, ins), true)
				} else if (op == 43) {
					return alPut(m, xaIdxDisp(ins), true)
				} else {
					return m
				}
			}(),
		)
	}
}

// Rule 24 helper: fuse `(135 t base disp)` + `(145 32 d t)` -> `(261 d base disp)` (`movsxd r64, dword [base+disp]`)
// when `disp` is not written by a 32-bit store in the function (avoids store-to-load forwarding replay stalls) and
// `base != 5` (`%rbp`), preserving Wave 4A-3 C-stack `raw-i32` `(135 t 5 disp) + (145 32 d t)` load pairs.
// local
func xaBeX64PpTryMovsxdRm32(ins any, r1 any, ltM any, st32M any, noMvRetP any) any {
	if ((!pairp(r1)) || (nth(2, ins) == 5) || ((!(st32M == nil)) && alHas(st32M, nth(3, ins)))) {
		return nil
	} else {
		nx := alHead(r1)
		t0 := nth(1, ins)
		if ((alHead(nx) == 145) &&
			(nth(1, nx) == 32) &&
			(nth(3, nx) == t0) &&
			(!(t0 == 4)) &&
			(!(t0 == 5)) &&
			(!(nth(2, nx) == 4)) &&
			(!(nth(2, nx) == 5)) &&
			((nth(2, nx) == t0) || alTruthy(xaBeX64PpR2DeadSrP(t0, alTail(r1), ltM, noMvRetP, 96)))) {
			return alCons([]any{[]any{261, nth(2, nx), nth(2, ins), nth(3, ins)}}, alTail(r1))
		} else {
			return nil
		}
	}
}

// Compute `(M+1)`-bit membership mask for `{v in 0..M : (v ^ k) < c}` (`M in {7, 15}`).
// local
func xaBeX64PpBtLowmask(v int64, m int64, k int64, c int64, acc int64) int64 {
	if (v > m) {
		return acc
	} else {
		return xaBeX64PpBtLowmask(
			alWrap((v + 1)),
			m,
			k,
			c,
			func() any { if ((v ^ k) < c) { return (acc | alWrap(alShl(1, v))) }; return acc }(),
		)
	}
}

// Rule (28) helper: collapse small-modulus bitset membership test
//   `(1 t s); (31 t M); [(33 t K)]; (10 t C); (5|6 "b"|"ae" L)` (`M in {7, 15}`, `t != s`, `t` dead on both edges,
//   flags dead on both edges!) -> `(4 t mask64); (263 t s); (5 cc' L)` (`bt r64, r64` wraps mod 64, so replicating
//   the `(M+1)`-bit mask across all 64 bits is bit-exact for ALL 2^64 signed/unsigned values of `s`, eliminates
//   the 3-cycle serial `mov -> and -> xor -> cmp` chain, and never modifies `s`!).
// local
func xaBeX64PpTryBtMask(ins any, r1 any, ltM any, noMvRetP any) any {
	t0 := nth(1, ins)
	s0 := nth(2, ins)
	if ((t0 == s0) || (t0 == 4) || (t0 == 5) || (s0 == 4) || (s0 == 5) || (!pairp(r1))) {
		return nil
	} else {
		i1 := alHead(r1)
		r2 := alTail(r1)
		if (!((alHead(i1) == 31) &&
			(nth(1, i1) == t0) &&
			(alEqual(nth(2, i1), 7) || alEqual(nth(2, i1), 15)) &&
			pairp(r2))) {
			return nil
		} else {
			m := nth(2, i1)
			hasX := ((alHead(alHead(r2)) == 33) &&
				(nth(1, alHead(r2)) == t0) &&
				numberp(nth(2, alHead(r2))) &&
				(nth(2, alHead(r2)) >= 0) &&
				(nth(2, alHead(r2)) <= m))
			k := func() any { if alTruthy(hasX) { return nth(2, alHead(r2)) }; return 0 }()
			r3 := func() any { if alTruthy(hasX) { return alTail(r2) }; return r2 }()
			if (!(pairp(r3) && pairp(alTail(r3)))) {
				return nil
			} else {
				ci := alHead(r3)
				ji := alHead(alTail(r3))
				rest := alTail(alTail(r3))
				if (!((alHead(ci) == 10) &&
					(nth(1, ci) == t0) &&
					numberp(nth(2, ci)) &&
					(nth(2, ci) >= 1) &&
					(nth(2, ci) <= m) &&
					((alHead(ji) == 5) || (alHead(ji) == 6)) &&
					(alEqual(nth(1, ji), "b") || alEqual(nth(1, ji), "ae")) &&
					alTruthy(xaBeX64PeepLocalLblP(nth(2, ji))))) {
					return nil
				} else {
					tgt := nth(2, ji)
					tl := alGet(ltM, tgt)
					cc := nth(1, ji)
					ml := xaBeX64PpBtLowmask(0, m, k, nth(2, ci), 0)
					full := func() any { if (m == 7) { return 255 }; return 65535 }()
					lim := func() any { if (m == 7) { return 16 }; return 4096 }()
					mul := func() any { if (m == 7) { return 72340172838076673 }; return 281479271743489 }()
					inv := (ml ^ full)
					useInv := ((ml >= lim) && (inv < lim))
					fits := alOr((ml < lim), func() any { return useInv })
					if (alTruthy(fits) &&
						(!(tl == nil)) &&
						alTruthy(xaBeX64PpR2FlagsDeadLtP(rest, ltM, 16)) &&
						alTruthy(xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16)) &&
						alTruthy(xaBeX64PpR2DeadSrP(t0, rest, ltM, noMvRetP, 64)) &&
						alTruthy(xaBeX64PpR2DeadSrP(t0, tl, ltM, noMvRetP, 64))) {
						mask64 := alWrap((func() any { if alTruthy(useInv) { return inv }; return ml }() * mul))
						ncc := func() any { if alTruthy(useInv) { return xaBeX64InvertCc(cc) }; return cc }()
						return alCons([]any{[]any{5, ncc, tgt}, []any{263, t0, s0}, []any{4, t0, mask64}}, rest)
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Rule (29) helper: fold `(1 r s); [optional store reading s, not touching r]; (10|22|28 cmp using r)` when `r` is dead
// after `cmp` -> drop `(1 r s)` and substitute `s` into `cmp` (kills `mov %r13,%r14; cmp %r9,%r14` and `mov; store; cmp`!).
// local
func xaBeX64PpTryMovStCmp(ins any, r1 any, ltM any, noMvRetP any) any {
	r := nth(1, ins)
	s := nth(2, ins)
	if ((r == s) || (r == 4) || (r == 5) || (s == 4) || (s == 5) || (!pairp(r1))) {
		return nil
	} else {
		i1 := alHead(r1)
		op1 := alHead(i1)
		if ((((op1 == 10) && (nth(1, i1) == r)) ||
				(((op1 == 22) || (op1 == 28)) && ((nth(1, i1) == r) || (nth(2, i1) == r)))) &&
			alTruthy(xaBeX64PpR2DeadSrP(r, alTail(r1), ltM, noMvRetP, 64))) {
			nci := func() any {
				if (op1 == 10) {
					return []any{10, s, nth(2, i1)}
				} else {
					return []any{
						op1,
						func() any { if (nth(1, i1) == r) { return s }; return nth(1, i1) }(),
						func() any { if (nth(2, i1) == r) { return s }; return nth(2, i1) }(),
					}
				}
			}()
			return alCons([]any{nci}, alTail(r1))
		} else if (!pairp(alTail(r1))) {
			return nil
		} else {
			st := i1
			sop := op1
			ci := alHead(alTail(r1))
			cop := alHead(ci)
			rest := alTail(alTail(r1))
			if ((((sop == 43) && (!(nth(1, st) == r)) && (!(nth(2, st) == r)) && (!(nth(3, st) == r))) ||
					((sop == 136) && (!(nth(1, st) == r)) && (!(nth(3, st) == r)))) &&
				(((cop == 10) && (nth(1, ci) == r)) ||
					(((cop == 22) || (cop == 28)) && ((nth(1, ci) == r) || (nth(2, ci) == r)))) &&
				alTruthy(xaBeX64PpR2DeadSrP(r, rest, ltM, noMvRetP, 64))) {
				nci := func() any {
					if (cop == 10) {
						return []any{10, s, nth(2, ci)}
					} else {
						return []any{
							cop,
							func() any { if (nth(1, ci) == r) { return s }; return nth(1, ci) }(),
							func() any { if (nth(2, ci) == r) { return s }; return nth(2, ci) }(),
						}
					}
				}()
				return alCons([]any{nci, st}, rest)
			} else {
				return nil
			}
		}
	}
}

// Rule (30) helper: same-address 32-bit store-to-load forwarding `(43 b i s [d]); (42|120 dst b i [d])` ->
// `(43 b i s [d]); (56 dst s) | (145 32 dst s)` (and constant-offset `(136 b d s); (135|261 dst b d)`),
// eliminating 5-cycle Zen 4 STLF stalls (including post-`dup-back-edges` header reloads) with bit-exact 32-bit ext!
// local
func xaBeX64PpTrySt32Fwd(ins any, op int64, r1 any, ltM any, noMvRetP any) any {
	if (!pairp(r1)) {
		return nil
	} else {
		nx := alHead(r1)
		nop := alHead(nx)
		if ((op == 43) &&
			((nop == 42) || (nop == 120)) &&
			(nth(2, nx) == nth(1, ins)) &&
			(nth(3, nx) == nth(2, ins)) &&
			alEqual(xaIdxDisp(nx), xaIdxDisp(ins)) &&
			(!(nth(1, nx) == 4)) &&
			(!(nth(1, nx) == 5))) {
			fwd := func() any {
				if ((nop == 42) ||
					alTruthy(xaBeX64PpHi32DeadWl(nth(1, nx), alTail(r1), nil, map[any]any{}, ltM, noMvRetP, 128))) {
					return []any{56, nth(1, nx), nth(3, ins)}
				} else {
					return []any{145, 32, nth(1, nx), nth(3, ins)}
				}
			}()
			return alCons([]any{fwd, ins}, alTail(r1))
		} else if ((op == 136) &&
			((nop == 135) || (nop == 261)) &&
			(nth(2, nx) == nth(1, ins)) &&
			alEqual(nth(3, nx), nth(2, ins)) &&
			(!(nth(1, nx) == 4)) &&
			(!(nth(1, nx) == 5))) {
			fwd := func() any {
				if ((nop == 135) ||
					alTruthy(xaBeX64PpHi32DeadWl(nth(1, nx), alTail(r1), nil, map[any]any{}, ltM, noMvRetP, 128))) {
					return []any{56, nth(1, nx), nth(3, ins)}
				} else {
					return []any{145, 32, nth(1, nx), nth(3, ins)}
				}
			}()
			return alCons([]any{fwd, ins}, alTail(r1))
		} else {
			return nil
		}
	}
}

// Rules (25), (26), (27), (28), (29), & (30) helper:
//   (25) Fold self-compare dead branch `(22 r r) (5|6 cc L)`.
//   (26) Invert loop-backedge branch `(5|6 cc L_out) (7|8 L_back)` to favor inner backward loop edge.
//   (27) Fold `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` where `{k1,k2}=={0,1}`, `cmp` does not touch `d`,
//        and `t` & flags are dead after `cmovcc` -> `cmp; (140 cc' d); (141 d)` (`setcc` + `movzx`, freeing `t`!).
//   (30) Same-address 32-bit store-to-load forwarding across `(43)->(42|120)` and `(136)->(135|261)`.
// local
func xaBeX64PpTryR2526(ins any, op int64, r1 any, ltM any, lposM any, curI int64, noMvRetP any) any {
	if ((op == 43) || (op == 136)) {
		return xaBeX64PpTrySt32Fwd(ins, op, r1, ltM, noMvRetP)
	} else if ((op == 1) && pairp(r1) && (alHead(alHead(r1)) == 31)) {
		return xaBeX64PpTryBtMask(ins, r1, ltM, noMvRetP)
	} else if ((op == 1) &&
		pairp(r1) &&
		alTruthy(func() any {
			o1 := alHead(alHead(r1))
			return ((o1 == 10) || (o1 == 22) || (o1 == 28) || (o1 == 43) || (o1 == 136))
		}())) {
		return xaBeX64PpTryMovStCmp(ins, r1, ltM, noMvRetP)
	} else if ((op == 4) &&
		(alEqual(nth(2, ins), 0) || alEqual(nth(2, ins), 1)) &&
		(!(nth(1, ins) == 4)) &&
		(!(nth(1, ins) == 5)) &&
		pairp(r1) &&
		pairp(alTail(r1)) &&
		pairp(alTail(alTail(r1))) &&
		alTruthy(func() any {
			d := nth(1, ins)
			k1 := nth(2, ins)
			ci := nth(0, r1)
			cop := alHead(ci)
			ti := nth(1, r1)
			mi := nth(2, r1)
			return alAnd(
				((cop == 10) || (cop == 22) || (cop == 28)),
				func() any {
					return alAnd(
						(!(nth(1, ci) == d)),
						func() any {
							return alAnd(
								((cop == 10) || (!(nth(2, ci) == d))),
								func() any {
									return alAnd(
										(alHead(ti) == 4),
										func() any {
											return alAnd(
												(!(nth(1, ti) == d)),
												func() any {
													return alAnd(
														(!(nth(1, ti) == 4)),
														func() any {
															return alAnd(
																(!(nth(1, ti) == 5)),
																func() any {
																	return alAnd(
																		alEqual(nth(2, ti), func() any { if (k1 == 0) { return 1 }; return 0 }()),
																		func() any {
																			return alAnd(
																				(alHead(mi) == 76),
																				func() any {
																					return alAnd(
																						(nth(2, mi) == d),
																						func() any {
																							return alAnd(
																								(nth(3, mi) == nth(1, ti)),
																								func() any {
																									return alAnd(
																										xaBeX64InvertibleCcP(nth(1, mi)),
																										func() any {
																											return alAnd(
																												xaBeX64PpR2FlagsDeadP(alTail(alTail(alTail(r1))), 16),
																												func() any {
																													return xaBeX64PpR2DeadSrP(nth(1, ti), alTail(alTail(alTail(r1))), ltM, noMvRetP, 64)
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
		}())) {
		d := nth(1, ins)
		k1 := nth(2, ins)
		ci := nth(0, r1)
		cc := nth(1, nth(2, r1))
		ncc := func() any { if (k1 == 0) { return cc }; return xaBeX64InvertCc(cc) }()
		return alCons([]any{[]any{141, d}, []any{140, ncc, d}, ci}, alTail(alTail(alTail(r1))))
	} else if (((op == 5) || (op == 6)) &&
		pairp(r1) &&
		alEqual(alHead(r1), []any{51}) &&
		pairp(alTail(r1)) &&
		(alHead(alHead(alTail(r1))) == 0)) {
		return alCons([]any{ins}, alTail(r1))
	} else if ((op == 22) &&
		(nth(1, ins) == nth(2, ins)) &&
		pairp(r1) &&
		alTruthy(func() any {
			nx := alHead(r1)
			return alAnd(
				((alHead(nx) == 5) || (alHead(nx) == 6)),
				func() any {
					return alAnd(
						xaBeX64PeepLocalLblP(nth(2, nx)),
						func() any {
							return alAnd(
								xaBeX64PpR2FlagsDeadP(alTail(r1), 16),
								func() any {
									return func() any {
										tl := alGet(ltM, nth(2, nx))
										return alAnd((!(tl == nil)), func() any { return xaBeX64PpR2FlagsDeadP(tl, 16) })
									}()
								},
							)
						},
					)
				},
			)
		}())) {
		cc := nth(1, alHead(r1))
		tgt := nth(2, alHead(r1))
		if (alEqual(cc, "ne") ||
			alEqual(cc, "l") ||
			alEqual(cc, "g") ||
			alEqual(cc, "b") ||
			alEqual(cc, "a")) {
			return alCons(nil, alTail(r1))
		} else if (alEqual(cc, "e") ||
			alEqual(cc, "le") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "be") ||
			alEqual(cc, "ae")) {
			return alCons([]any{[]any{7, tgt}}, alTail(r1))
		} else {
			return nil
		}
	} else if ((!(lposM == nil)) &&
		((op == 5) || (op == 6)) &&
		alTruthy(xaBeX64InvertibleCcP(nth(1, ins))) &&
		pairp(r1) &&
		((alHead(alHead(r1)) == 7) || (alHead(alHead(r1)) == 8)) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(r1)))) &&
		alTruthy(func() any {
			pm := alHead(lposM)
			bm := alTail(lposM)
			pOut := alGet(pm, nth(2, ins))
			pBk := alGet(pm, nth(1, alHead(r1)))
			return alAnd(
				numberp(pOut),
				func() any {
					return alAnd(
						numberp(pBk),
						func() any {
							return alAnd(
								(pBk < curI),
								func() any {
									return alOr(
										(pOut > curI),
										func() any {
											return alOr(
												(pOut < pBk),
												func() any {
													return alOr(
														(!(alHas(bm, nth(2, ins)))),
														func() any {
															return alAnd(
																(pBk < pOut),
																func() any {
																	return func() any {
																		ot := alGet(ltM, nth(2, ins))
																		return alAnd(
																			pairp(ot),
																			func() any {
																				return alAnd(
																					pairp(alTail(ot)),
																					func() any {
																						return alAnd(
																							((alHead(alHead(alTail(ot))) == 7) || (alHead(alHead(alTail(ot))) == 8)),
																							func() any {
																								return func() any {
																									po2 := alGet(pm, nth(1, alHead(alTail(ot))))
																									return (numberp(po2) && (po2 < pBk))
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
		return alCons([]any{[]any{7, nth(2, ins)}, []any{5, xaBeX64InvertCc(nth(1, ins)), nth(1, alHead(r1))}}, alTail(r1))
	} else {
		return nil
	}
}

func xaBeX64PpTryR2Ex3(ins any, r1 any, ltM any, refM any, st32M any, lposM any, curI int64, noMvRetP any) any {
	op := alHead(ins)
	m25 := xaBeX64PpTryR2526(ins, op, r1, ltM, lposM, curI, noMvRetP)
	if (!(m25 == nil)) {
		return m25
	} else if (((op == 5) || (op == 6)) &&
		alTruthy(xaBeX64InvertibleCcP(nth(1, ins))) &&
		alTruthy(func() any {
			r1s := xaBeX64PpSkipUnref(r1, refM)
			return alAnd(
				pairp(r1s),
				func() any {
					return alAnd(
						((alHead(alHead(r1s)) == 7) || (alHead(alHead(r1s)) == 8)),
						func() any {
							return alAnd(
								xaBeX64PeepLocalLblP(nth(1, alHead(r1s))),
								func() any {
									return xaBeX64PpLeadLblP(alTail(r1s), nth(2, ins))
								},
							)
						},
					)
				},
			)
		}())) {
		r1s := xaBeX64PpSkipUnref(r1, refM)
		return alCons([]any{[]any{5, xaBeX64InvertCc(nth(1, ins)), nth(1, alHead(r1s))}}, alTail(r1s))
	} else if ((op == 94) &&
		pairp(r1) &&
		((alHead(alHead(r1)) == 90) || (alHead(alHead(r1)) == 262)) &&
		(nth(1, alHead(r1)) == nth(1, ins)) &&
		(nth(2, alHead(r1)) == nth(1, ins))) {
		return alCons([]any{func() any { if (alHead(alHead(r1)) == 262) { return []any{262, nth(1, ins), nth(2, ins), nth(3, alHead(r1))} }; return []any{90, nth(1, ins), nth(2, ins)} }()}, alTail(r1))
	} else if ((op == 152) &&
		(!(nth(1, ins) == nth(2, ins))) &&
		pairp(r1) &&
		((alHead(alHead(r1)) == 90) || (alHead(alHead(r1)) == 262)) &&
		(nth(1, alHead(r1)) == nth(1, ins)) &&
		(nth(2, alHead(r1)) == nth(1, ins)) &&
		alTruthy(xaBeX64PpXmmHiDeadM(alWrap(alShl(1, nth(1, ins))), alTail(r1), 32))) {
		return alCons([]any{func() any { if (alHead(alHead(r1)) == 262) { return []any{262, nth(1, ins), nth(2, ins), nth(3, alHead(r1))} }; return []any{90, nth(1, ins), nth(2, ins)} }()}, alTail(r1))
	} else if (((op == 97) || (op == 95)) &&
		(!(nth(1, ins) == 15)) &&
		(!((nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) >= 16))) &&
		pairp(r1) &&
		(alHead(alHead(r1)) == 152) &&
		(nth(1, alHead(r1)) == 15) &&
		(nth(2, alHead(r1)) == nth(1, ins)) &&
		pairp(alTail(r1)) &&
		(alHead(alHead(alTail(r1))) == 152) &&
		(nth(1, alHead(alTail(r1))) == nth(1, ins)) &&
		(!(nth(2, alHead(alTail(r1))) == 15)) &&
		(!(nth(2, alHead(alTail(r1))) == nth(1, ins))) &&
		pairp(alTail(alTail(r1))) &&
		(nth(1, alHead(alTail(alTail(r1)))) == nth(1, ins)) &&
		(nth(2, alHead(alTail(alTail(r1)))) == 15) &&
		alTruthy(func() any {
			xo := alHead(alHead(alTail(alTail(r1))))
			if (op == 97) {
				return ((xo == 86) ||
					(xo == 87) ||
					(xo == 88) ||
					(xo == 89) ||
					(xo == 99) ||
					(xo == 100) ||
					(xo == 194) ||
					(xo == 208))
			} else {
				return ((xo == 86) || (xo == 87) || (xo == 88) || (xo == 89))
			}
		}())) {
		return alCons([]any{[]any{op, 15, nth(2, ins), nth(3, ins)}}, alTail(r1))
	} else if ((op == 152) &&
		(nth(1, ins) == 15) &&
		(!(nth(2, ins) == 15)) &&
		pairp(r1) &&
		alEqual(alHead(r1), []any{101, 15, 15}) &&
		(!(xaBeX64PpDropDupX15(nth(2, ins), alTail(r1), 6, nil) == nil))) {
		m := xaBeX64PpDropDupX15(nth(2, ins), alTail(r1), 6, nil)
		return alCons(xaAppendFast(alHead(m), []any{[]any{101, 15, 15}, ins}), alTail(m))
	} else if ((op == 152) &&
		(!(nth(1, ins) == 15)) &&
		(!(nth(2, ins) == 15)) &&
		pairp(r1) &&
		(alHead(alHead(r1)) == 101) &&
		(nth(1, alHead(r1)) == nth(1, ins)) &&
		(nth(2, alHead(r1)) == nth(1, ins)) &&
		pairp(alTail(r1)) &&
		(alHead(alHead(alTail(r1))) == 152) &&
		(nth(1, alHead(alTail(r1))) == 15) &&
		(nth(2, alHead(alTail(r1))) == nth(1, ins)) &&
		pairp(alTail(alTail(r1))) &&
		(alHead(alHead(alTail(alTail(r1)))) == 152) &&
		(nth(1, alHead(alTail(alTail(r1)))) == nth(1, ins)) &&
		(!(nth(2, alHead(alTail(alTail(r1)))) == 15)) &&
		(!(nth(2, alHead(alTail(alTail(r1)))) == nth(1, ins))) &&
		pairp(alTail(alTail(alTail(r1)))) &&
		(alHead(alHead(alTail(alTail(alTail(r1))))) == 100) &&
		(nth(1, alHead(alTail(alTail(alTail(r1))))) == nth(1, ins)) &&
		(nth(2, alHead(alTail(alTail(alTail(r1))))) == 15)) {
		return alCons([]any{[]any{101, 15, 15}, []any{152, 15, nth(2, ins)}}, alTail(alTail(r1)))
	} else if ((op == 145) &&
		(nth(1, ins) == 32) &&
		pairp(r1) &&
		alEqual(alHead(r1), []any{145, 32, nth(2, ins), nth(2, ins)})) {
		return alCons([]any{ins}, alTail(r1))
	} else if (((op == 120) || ((op == 145) && (nth(1, ins) == 32))) &&
		pairp(r1) &&
		alTruthy(func() any {
			d := func() any { if (op == 120) { return nth(1, ins) }; return nth(2, ins) }()
			return (((alHead(alHead(r1)) == 145) && (nth(1, alHead(r1)) == 32) && (nth(3, alHead(r1)) == d)) ||
				(((alHead(alHead(r1)) == 3) || (alHead(alHead(r1)) == 136)) &&
					pairp(alTail(r1)) &&
					(alHead(alHead(alTail(r1))) == 145) &&
					(nth(1, alHead(alTail(r1))) == 32) &&
					(nth(3, alHead(alTail(r1))) == d)))
		}())) {
		d := func() any { if (op == 120) { return nth(1, ins) }; return nth(2, ins) }()
		if (alHead(alHead(r1)) == 145) {
			return xaBeX64PpTryFoldSext32After(ins, alHead(r1), alTail(r1), ltM, noMvRetP)
		} else {
			st := alHead(r1)
			nx := alHead(alTail(r1))
			d2 := nth(2, nx)
			r3 := alTail(alTail(r1))
			if (d2 == d) {
				return alCons([]any{st, ins}, r3)
			} else {
				return alCons([]any{[]any{1, d2, d}, st, ins}, r3)
			}
		}
	} else if ((op == 135) &&
		(!((nth(2, ins) == 5) && (nth(3, ins) >= 16))) &&
		pairp(r1) &&
		alEqual(alHead(r1), []any{145, 32, nth(1, ins), nth(1, ins)}) &&
		pairp(alTail(r1))) {
		return alOr(
			xaBeX64PpTryDropSext32(ins, alTail(r1), ltM, noMvRetP),
			func() any {
				return xaBeX64PpTryMovsxdRm32(ins, r1, ltM, st32M, noMvRetP)
			},
		)
	} else if ((op == 1) &&
		(!(nth(1, ins) == nth(2, ins))) &&
		pairp(r1) &&
		alEqual(alHead(r1), []any{61, nth(1, ins)}) &&
		pairp(alTail(r1)) &&
		alEqual(alHead(alTail(r1)), []any{28, nth(2, ins), nth(2, ins)}) &&
		pairp(alTail(alTail(r1))) &&
		(alHead(alHead(alTail(alTail(r1)))) == 140) &&
		(alEqual(nth(1, alHead(alTail(alTail(r1)))), "s") ||
			alEqual(nth(1, alHead(alTail(alTail(r1)))), "l")) &&
		alTruthy(func() any {
			neg := nth(1, ins)
			x := nth(2, ins)
			c := nth(2, alHead(alTail(alTail(r1))))
			r4 := alTail(alTail(alTail(r1)))
			return alAnd(
				(!(c == x)),
				func() any {
					return alAnd(
						(!(c == neg)),
						func() any {
							return alAnd(
								pairp(r4),
								func() any {
									return alAnd(
										alEqual(alHead(r4), []any{141, c}),
										func() any {
											return alAnd(
												pairp(alTail(r4)),
												func() any {
													return alAnd(
														alEqual(alHead(alTail(r4)), []any{28, c, c}),
														func() any {
															return alAnd(
																pairp(alTail(alTail(r4))),
																func() any {
																	return alAnd(
																		(alHead(alHead(alTail(alTail(r4)))) == 1),
																		func() any {
																			return alAnd(
																				(nth(2, alHead(alTail(alTail(r4)))) == x),
																				func() any {
																					return func() any {
																						dst := nth(1, alHead(alTail(alTail(r4))))
																						r7 := alTail(alTail(alTail(r4)))
																						return alAnd(
																							(!(dst == x)),
																							func() any {
																								return alAnd(
																									(!(dst == neg)),
																									func() any {
																										return alAnd(
																											(!(dst == c)),
																											func() any {
																												return alAnd(
																													pairp(r7),
																													func() any {
																														return alAnd(
																															alEqual(alHead(r7), []any{76, "ne", dst, neg}),
																															func() any {
																																return alAnd(
																																	xaBeX64PpR2FlagsDeadP(alTail(r7), 16),
																																	func() any {
																																		return alAnd(
																																			xaBeX64PpR2DeadP(c, alTail(r7), ltM, 40),
																																			func() any {
																																				return xaBeX64PpR2DeadP(neg, alTail(r7), ltM, 40)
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
		}())) {
		x := nth(2, ins)
		r4 := alTail(alTail(alTail(r1)))
		dst := nth(1, alHead(alTail(alTail(r4))))
		r8 := alTail(alTail(alTail(alTail(r4))))
		return alCons([]any{[]any{76, "s", dst, x}, []any{61, dst}, []any{1, dst, x}}, r8)
	} else if ((op == 14) &&
		(!(nth(1, ins) == nth(2, ins))) &&
		(!(nth(2, ins) == 4)) &&
		(nth(3, ins) >= -268435456) &&
		(nth(3, ins) <= 268435455)) {
		return xaBeX64PpTryLeaSib(ins, r1)
	} else if ((op == 1) &&
		(!(nth(1, ins) == nth(2, ins))) &&
		pairp(r1) &&
		alTruthy(func() any {
			nx := alHead(r1)
			nop := alHead(alHead(r1))
			d := nth(1, ins)
			return alAnd(
				(((nop == 22) && ((nth(1, nx) == d) || (nth(2, nx) == d))) ||
					((nop == 10) && (nth(1, nx) == d))),
				func() any {
					return xaBeX64PpR2DeadSrP(d, alTail(r1), ltM, noMvRetP, 96)
				},
			)
		}())) {
		d := nth(1, ins)
		s := nth(2, ins)
		nx := alHead(r1)
		nop := alHead(nx)
		if (nop == 10) {
			return alCons([]any{[]any{10, s, nth(2, nx)}}, alTail(r1))
		} else {
			return alCons([]any{
				[]any{
					22,
					func() any { if (nth(1, nx) == d) { return s }; return nth(1, nx) }(),
					func() any { if (nth(2, nx) == d) { return s }; return nth(2, nx) }(),
				},
			}, alTail(r1))
		}
	} else if ((op == 120) &&
		alTruthy(xaBeX64PpHi32DeadWl(nth(1, ins), r1, nil, map[any]any{}, ltM, noMvRetP, 128))) {
		return alCons([]any{[]any{42, nth(1, ins), nth(2, ins), nth(3, ins), xaIdxDisp(ins)}}, r1)
	} else if ((op == 145) &&
		(nth(1, ins) == 32) &&
		pairp(r1) &&
		alTruthy(func() any {
			d := nth(2, ins)
			s := nth(3, ins)
			st := alHead(r1)
			sop := alHead(st)
			return alAnd(
				(!(d == 4)),
				func() any {
					return alAnd(
						(!(d == 5)),
						func() any {
							return alAnd(
								(!(s == 4)),
								func() any {
									return alAnd(
										(!(s == 5)),
										func() any {
											return alAnd(
												(((sop == 43) && (nth(3, st) == d) && (!(nth(1, st) == d)) && (!(nth(2, st) == d))) ||
													((sop == 136) && (nth(3, st) == d) && (!(nth(1, st) == d)))),
												func() any {
													return xaBeX64PpR2DeadSrP(d, alTail(r1), ltM, noMvRetP, 96)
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
		s := nth(3, ins)
		st := alHead(r1)
		sop := alHead(st)
		return alCons([]any{func() any { if (sop == 43) { return []any{43, nth(1, st), nth(2, st), s, xaIdxDisp(st)} }; return []any{136, nth(1, st), nth(2, st), s} }()}, alTail(r1))
	} else if ((op == 135) && pairp(r1) && (alHead(alHead(r1)) == 145) && (nth(1, alHead(r1)) == 32)) {
		return xaBeX64PpTryMovsxdRm32(ins, r1, ltM, st32M, noMvRetP)
	} else if ((op == 1) && (!(xaBeX64PpTryMul2k1(ins, r1, ltM, noMvRetP) == nil))) {
		return xaBeX64PpTryMul2k1(ins, r1, ltM, noMvRetP)
	} else if ((op == 140) &&
		alTruthy(xaBeX64InvertibleCcP(nth(1, ins))) &&
		pairp(r1) &&
		alEqual(alHead(r1), []any{141, nth(2, ins)}) &&
		pairp(alTail(r1)) &&
		alEqual(alHead(alTail(r1)), []any{28, nth(2, ins), nth(2, ins)})) {
		return xaBeX64PpTrySetccCmov(nth(1, ins), nth(2, ins), alTail(alTail(r1)), ltM, noMvRetP)
	} else {
		return nil
	}
}

func xaBeX64PpTryR2Ex2(ins any, r1 any, ltM any, refM any, st32M any, noMvRetP any) any {
	return xaBeX64PpTryR2Ex3(ins, r1, ltM, refM, st32M, nil, 0, noMvRetP)
}

func xaBeX64PpTryR2Ex(ins any, r1 any, ltM any, refM any, noMvRetP any) any {
	return xaBeX64PpTryR2Ex3(ins, r1, ltM, refM, nil, nil, 0, noMvRetP)
}

func xaBeX64PpTryR2(ins any, r1 any, ltM any, noMvRetP any) any {
	return xaBeX64PpTryR2Ex(ins, r1, ltM, nil, noMvRetP)
}

// Flags-dead check extending `xa-be-x64-pp-flags-dead-p` with flag-clobbering `9=call, 21=ret, 61=neg` and verified
// flag-preserving moves/loads/stores/lea/pops (`0=lbl, 1=mov-rr, 2=mov-rm, 3=mov-mr, 4=mov-ri, 14=lea-disp, 19=pop,
// 51=align, 120=movsxd-rx32, 135=mov-rm32, 136=mov-mr32, 141=movzx-rb, 145=movsx-rr, 148=lea-idx, 191=align32`).
func xaBeX64PpR2FlagsDeadLtP(xs any, ltM any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 61) ||
			(op == 21) ||
			(op == 9) ||
			(((op == 34) || (op == 35) || (op == 36)) &&
				numberp(nth(2, alHead(xs))) &&
				(nth(2, alHead(xs)) >= 1) &&
				(nth(2, alHead(xs)) <= 63)))
	}()) {
		return true
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 7) || (op == 8))
	}()) {
		tl := func() any { if (ltM == nil) { return nil }; return alGet(ltM, nth(1, alHead(xs))) }()
		if (tl == nil) {
			return nil
		} else {
			return xaBeX64PpR2FlagsDeadLtP(tl, ltM, alWrap((fuel - 1)))
		}
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 0) ||
			(op == 1) ||
			(op == 2) ||
			(op == 3) ||
			(op == 4) ||
			(op == 14) ||
			(op == 19) ||
			(op == 34) ||
			(op == 35) ||
			(op == 36) ||
			(op == 40) ||
			(op == 41) ||
			(op == 42) ||
			(op == 43) ||
			(op == 44) ||
			(op == 45) ||
			(op == 51) ||
			(op == 120) ||
			(op == 135) ||
			(op == 136) ||
			(op == 141) ||
			(op == 143) ||
			(op == 145) ||
			(op == 148) ||
			(op == 187) ||
			(op == 188) ||
			(op == 191) ||
			(op == 245) ||
			(op == 246) ||
			(op == 247) ||
			(op == 248) ||
			(op == 261))
	}()) {
		return xaBeX64PpR2FlagsDeadLtP(alTail(xs), ltM, alWrap((fuel - 1)))
	} else {
		return xaBeX64PpFlagsDeadP(xs, fuel)
	}
}

// local
func xaBeX64PpR2FlagsDeadP(xs any, fuel int64) any {
	return xaBeX64PpR2FlagsDeadLtP(xs, nil, fuel)
}

// Strictly 0-argument `() -> ()` / `() -> (val)` `(attrs noguard noreturn)` runtime trap routines
// (verified in `src/xa_air_rt_core.aln` and `src/xa_air_rt_w1_data.aln`; excludes 1-arg `rt_fatal_str`,
// `rt_err_vsz`, `rt_err_i64_val`, `rt_b_error`, `rt_w1d_err_len_type_val`). Never read any SysV GPR arg!
// local
func xaBeX64NoreturnRt0P(nm any) any {
	return (stringp(nm) &&
		(alEqual(nm, "rt_err_i32_rng") ||
			alEqual(nm, "rt_err_u8_rng") ||
			alEqual(nm, "rt_prim_oob") ||
			alEqual(nm, "rt_prim_oob_val") ||
			alEqual(nm, "rt_div_zero") ||
			alEqual(nm, "rt_sb_stack_err") ||
			alEqual(nm, "rt_gc_oom") ||
			alEqual(nm, "rt_err_i64raw_ovf") ||
			alEqual(nm, "rt_err_type") ||
			alEqual(nm, "rt_err_type_val") ||
			alEqual(nm, "rt_err_not_num") ||
			alEqual(nm, "rt_err_not_num_val") ||
			alEqual(nm, "rt_err_pair") ||
			alEqual(nm, "rt_err_pair_val") ||
			alEqual(nm, "rt_err_not_str") ||
			alEqual(nm, "rt_err_not_str_val") ||
			alEqual(nm, "rt_err_not_vec") ||
			alEqual(nm, "rt_err_arity") ||
			alEqual(nm, "rt_err_notfn") ||
			alEqual(nm, "rt_err_str_big") ||
			alEqual(nm, "rt_err_str_big_val") ||
			alEqual(nm, "rt_sb_cap_err") ||
			alEqual(nm, "rt_sandbox_fuel_err")))
}

// Strictly tail-recursive worklist dead-GPR check (handles callee-saved GPRs + CFG cycles via `seen` label map).
// local
func xaBeX64PpR2DeadWl(r int64, xs any, wl any, seen any, ltM any, singleRetP any, fuel int64) any {
	if (fuel <= 0) {
		return nil
	} else if (xs == nil) {
		if (wl == nil) {
			return true
		} else {
			return xaBeX64PpR2DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, fuel)
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 2) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			((op == 4) && (nth(1, ins) == r)) ||
			((op == 1) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			((op == 14) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			(((op == 135) || (op == 261)) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			(((op == 40) || (op == 42) || (op == 44) || (op == 120) || (op == 148)) &&
				(nth(1, ins) == r) &&
				(!(nth(2, ins) == r)) &&
				(!(nth(3, ins) == r))) ||
			((op == 19) && (nth(1, ins) == r) && (!(r == 4))) ||
			(((op == 27) || (op == 163)) && (nth(1, ins) == r) && (nth(2, ins) == r)) ||
			((op == 140) &&
				(nth(2, ins) == r) &&
				pairp(alTail(xs)) &&
				alEqual(alHead(alTail(xs)), []any{141, r}))) {
			if (wl == nil) {
				return true
			} else {
				return xaBeX64PpR2DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
			}
		} else if ((op == 19) && (!(nth(1, ins) == r)) && (!(r == 4))) {
			return xaBeX64PpR2DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if (((op == 7) || (op == 9)) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
			if ((r == 4) || (r == 5)) {
				return nil
			} else if ((!(alTruthy(xaBeX64NoreturnRt0P(nth(1, ins))))) &&
				((r == 1) || (r == 2) || (r == 6) || (r == 7) || (r == 8) || (r == 9))) {
				return nil
			} else if (wl == nil) {
				return true
			} else {
				return xaBeX64PpR2DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
			}
		} else if ((op == 7) || (op == 8)) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64PpR2DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
				}
			} else {
				t1 := alGet(ltM, lbl)
				if (t1 == nil) {
					return nil
				} else {
					return xaBeX64PpR2DeadWl(r, t1, wl, alPut(seen, lbl, true), ltM, singleRetP, alWrap((fuel - 1)))
				}
			}
		} else if (op == 0) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64PpR2DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
				}
			} else {
				return xaBeX64PpR2DeadWl(
					r,
					alTail(xs),
					wl,
					alPut(seen, lbl, true),
					ltM,
					singleRetP,
					alWrap((fuel - 1)),
				)
			}
		} else if ((op == 50) || (op == 51) || (op == 191)) {
			return xaBeX64PpR2DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if (op == 21) {
			if ((r == 6) ||
				(r == 7) ||
				(r == 9) ||
				(r == 10) ||
				(r == 11) ||
				(alTruthy(singleRetP) && ((r == 1) || (r == 8) || (alEq(singleRetP, alSym("sr1")) && (r == 2))))) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64PpR2DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
				}
			} else {
				return nil
			}
		} else if (((op == 5) || (op == 6)) && (xaListLen(wl) < 24)) {
			lbl := nth(2, ins)
			if alHas(seen, lbl) {
				return xaBeX64PpR2DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
			} else {
				t1 := alGet(ltM, lbl)
				if (t1 == nil) {
					return nil
				} else {
					return xaBeX64PpR2DeadWl(
						r,
						alTail(xs),
						alCons(t1, wl),
						alPut(seen, lbl, true),
						ltM,
						singleRetP,
						alWrap((fuel - 1)),
					)
				}
			}
		} else if ((op == 5) || (op == 6) || (op == 9)) {
			return nil
		} else {
			m := xaBeX64CcwInsGprMask(ins)
			if ((m >= 0) && ((m & alWrap(alShl(1, r))) == 0)) {
				return xaBeX64PpR2DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
			} else {
				return nil
			}
		}
	}
}

// local
func xaBeX64PpR2DeadP(r int64, xs any, ltM any, fuel int64) any {
	return xaBeX64PpR2DeadWl(r, xs, nil, map[any]any{}, ltM, nil, alWrap((fuel * 3)))
}

func xaBeX64PpR2DeadSrP(r int64, xs any, ltM any, singleRetP any, fuel int64) any {
	return xaBeX64PpR2DeadWl(r, xs, nil, map[any]any{}, ltM, singleRetP, alWrap((fuel * 3)))
}

// Scan up to `fuel` non-clobbering XMM ops after `(152 15 s) (101 15 15)` for a redundant `(152 15 s)` with `xmm15` hi-dead.
// local
func xaBeX64PpDropDupX15(s int64, xs any, fuel int64, mid any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 152) &&
			(nth(1, ins) == 15) &&
			(nth(2, ins) == s) &&
			alTruthy(xaBeX64PpXmmHiDeadM(32768, alTail(xs), 16))) {
			return alCons(mid, alTail(xs))
		} else if (((op == 95) || (op == 97)) && (!(nth(1, ins) == 15)) && (!(nth(1, ins) == s))) {
			return xaBeX64PpDropDupX15(s, alTail(xs), alWrap((fuel - 1)), alCons(ins, mid))
		} else if (((op == 86) ||
				(op == 87) ||
				(op == 88) ||
				(op == 89) ||
				(op == 90) ||
				(op == 94) ||
				(op == 99) ||
				(op == 100) ||
				(op == 101) ||
				(op == 102) ||
				(op == 152) ||
				(op == 194) ||
				(op == 208) ||
				(op == 209) ||
				(op == 262)) &&
			(!(nth(1, ins) == 15)) &&
			(!(nth(1, ins) == s))) {
			return xaBeX64PpDropDupX15(s, alTail(xs), alWrap((fuel - 1)), alCons(ins, mid))
		} else if ((op == 96) || (op == 98)) {
			return xaBeX64PpDropDupX15(s, alTail(xs), alWrap((fuel - 1)), alCons(ins, mid))
		} else {
			return nil
		}
	}
}

// Exact 16-bit bitmask straight-line XMM upper-lane dead check (tracks every `(152 d s)` copy into bitmask `mk`;
// succeeds ONLY when every bit in `mk` is fully overwritten before any packed/upper-lane read!).
// local
func xaBeX64PpXmmHiDeadM(mk int64, xs any, fuel int64) any {
	if (mk == 0) {
		return true
	} else if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 95) || (op == 97)) {
			return xaBeX64PpXmmHiDeadM(
				(mk & (65535 ^ alWrap(alShl(1, nth(1, ins))))),
				alTail(xs),
				alWrap((fuel - 1)),
			)
		} else if (op == 152) {
			d := nth(1, ins)
			s := nth(2, ins)
			db := alWrap(alShl(1, d))
			sb := alWrap(alShl(1, s))
			mk1 := func() any { if (!((mk & sb) == 0)) { return (mk | db) }; return (mk & (65535 ^ db)) }()
			return xaBeX64PpXmmHiDeadM(mk1, alTail(xs), alWrap((fuel - 1)))
		} else if ((op == 86) ||
			(op == 87) ||
			(op == 88) ||
			(op == 89) ||
			(op == 90) ||
			(op == 94) ||
			(op == 96) ||
			(op == 262)) {
			return xaBeX64PpXmmHiDeadM(mk, alTail(xs), alWrap((fuel - 1)))
		} else if (op == 101) {
			db := alWrap(alShl(1, nth(1, ins)))
			return xaBeX64PpXmmHiDeadM((mk & (65535 ^ db)), alTail(xs), alWrap((fuel - 1)))
		} else if ((op == 99) || (op == 100) || (op == 102) || (op == 194) || (op == 208) || (op == 209)) {
			if (!((mk & (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))) == 0)) {
				return nil
			} else {
				return xaBeX64PpXmmHiDeadM(mk, alTail(xs), alWrap((fuel - 1)))
			}
		} else if (op == 98) {
			if (!((mk & alWrap(alShl(1, nth(3, ins)))) == 0)) {
				return nil
			} else {
				return xaBeX64PpXmmHiDeadM(mk, alTail(xs), alWrap((fuel - 1)))
			}
		} else if ((op == 0) || (op == 50) || (op == 51) || (op == 191)) {
			return xaBeX64PpXmmHiDeadM(mk, alTail(xs), alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Standalone R2 post-liveness micro-peephole loop; tracks `chg` so `xa-be-x64-pp-r2-pass` preserves pointer identity when unchanged.
func xaBeX64PpR2LoopEx3(xs any, ltM any, refM any, st32M any, lposM any, curI int64, singleRetP any, acc any, chg any) any {
	if (xs == nil) {
		return alCons(func() any { if alTruthy(chg) { return reverse(acc) }; return nil }(), chg)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		deadSc := alAnd(
			(alHead(ins) == 140),
			func() any {
				return alAnd(
					pairp(r1),
					func() any {
						return alAnd(
							(alHead(alHead(r1)) == 141),
							func() any {
								return alAnd(
									(nth(2, ins) == nth(1, alHead(r1))),
									func() any {
										return xaBeX64PpR2DeadSrP(nth(2, ins), alTail(r1), ltM, singleRetP, 40)
									},
								)
							},
						)
					},
				)
			},
		)
		if alTruthy(deadSc) {
			return xaBeX64PpR2LoopEx3(
				alTail(r1),
				ltM,
				refM,
				st32M,
				lposM,
				alWrap((curI + 2)),
				singleRetP,
				acc,
				true,
			)
		} else {
			m := xaBeX64PpTryR2Ex3(ins, r1, ltM, refM, st32M, lposM, curI, singleRetP)
			if (!(m == nil)) {
				return xaBeX64PpR2LoopEx3(
					alTail(m),
					ltM,
					refM,
					st32M,
					lposM,
					alWrap((curI + xaBeX64PpR2AdvCnt(xs, alTail(m), 0))),
					singleRetP,
					append(alHead(m), acc),
					true,
				)
			} else {
				return xaBeX64PpR2LoopEx3(
					r1,
					ltM,
					refM,
					st32M,
					lposM,
					alWrap((curI + 1)),
					singleRetP,
					alCons(ins, acc),
					chg,
				)
			}
		}
	}
}

// local
func xaBeX64PpR2AdvCnt(xs any, tail any, k int64) int64 {
	if ((xs == nil) || alEq(xs, tail)) {
		return k
	} else {
		return xaBeX64PpR2AdvCnt(alTail(xs), tail, alWrap((k + 1)))
	}
}

func xaBeX64PpR2LoopEx2(xs any, ltM any, refM any, st32M any, singleRetP any, acc any, chg any) any {
	return xaBeX64PpR2LoopEx3(xs, ltM, refM, st32M, nil, 0, singleRetP, acc, chg)
}

func xaBeX64PpR2LoopEx(xs any, ltM any, refM any, singleRetP any, acc any, chg any) any {
	return xaBeX64PpR2LoopEx2(xs, ltM, refM, nil, singleRetP, acc, chg)
}

func xaBeX64PpR2Loop(xs any, ltM any, acc any, chg any) any {
	return xaBeX64PpR2LoopEx(xs, ltM, nil, nil, acc, chg)
}

// local
func xaBeX64HbPureOpP(op int64) any {
	return ((op == 1) ||
		(op == 2) ||
		(op == 4) ||
		(op == 10) ||
		(op == 11) ||
		(op == 12) ||
		(op == 13) ||
		(op == 14) ||
		(op == 22) ||
		(op == 23) ||
		(op == 24) ||
		(op == 25) ||
		(op == 26) ||
		(op == 27) ||
		(op == 28) ||
		(op == 263) ||
		(op == 34) ||
		(op == 35) ||
		(op == 36) ||
		(op == 38) ||
		(op == 40) ||
		(op == 42) ||
		(op == 44) ||
		(op == 61) ||
		(op == 62) ||
		(op == 120) ||
		(op == 135) ||
		(op == 140) ||
		(op == 141) ||
		(op == 143) ||
		(op == 261) ||
		(op == 145) ||
		(op == 148))
}

// Collect labels referenced indirectly (`15/16/17/47/180`) so `R15-C` never crosses them.
// local
func xaBeX64HbIndLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		m1 := func() any {
			if ((op == 47) || (op == 17)) {
				return alPut(m, nth(1, ins), true)
			} else if ((op == 15) || (op == 16) || (op == 180)) {
				return alPut(m, nth(2, ins), true)
			} else {
				return m
			}
		}()
		return xaBeX64HbIndLbls(alTail(xs), m1)
	}
}

// Scan up to `rem` ops after `(0 L)` for `(1 d s)` preceded by pure ops / side-exit branches / unref local labels `P`.
// Returns `(list d s rev-P post-copy)` or nil.
// local
func xaBeX64HbMatchHdr(lbl any, xs any, rem int64, revP any, ltM any, refM any, indM any, noMvRetP any, unrefOkP any) any {
	if ((xs == nil) || (rem < 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 1) &&
			(!(nth(1, ins) == nth(2, ins))) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5)) &&
			(!(nth(2, ins) == 4)) &&
			(!(nth(2, ins) == 5)) &&
			alTruthy(xaBeX64HbPOk(revP, nth(1, ins), nth(2, ins), lbl, ltM, refM, indM, noMvRetP, unrefOkP)) &&
			alTruthy(xaBeX64PpR2DeadSrP(nth(2, ins), alTail(xs), ltM, noMvRetP, 96))) {
			return []any{nth(1, ins), nth(2, ins), revP, alTail(xs)}
		} else if ((rem > 0) &&
			(alTruthy(xaBeX64HbPureOpP(op)) ||
				(op == 5) ||
				(op == 6) ||
				(op == 51) ||
				(op == 191) ||
				(alTruthy(unrefOkP) &&
					(op == 0) &&
					alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
					(!(alHas(refM, nth(1, ins)))) &&
					(!(alHas(indM, nth(1, ins))))))) {
			return xaBeX64HbMatchHdr(
				lbl,
				alTail(xs),
				alWrap((rem - 1)),
				alCons(ins, revP),
				ltM,
				refM,
				indM,
				noMvRetP,
				unrefOkP,
			)
		} else {
			return nil
		}
	}
}

// local
func xaBeX64HbPOk(revP any, d int64, s int64, lbl any, ltM any, refM any, indM any, noMvRetP any, unrefOkP any) any {
	if (revP == nil) {
		return true
	} else {
		ins := alHead(revP)
		op := alHead(ins)
		dsm := (alWrap(alShl(1, d)) | alWrap(alShl(1, s)))
		if ((op == 51) || (op == 191)) {
			return xaBeX64HbPOk(alTail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP)
		} else if (alTruthy(unrefOkP) &&
			(op == 0) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
			(!(alHas(refM, nth(1, ins)))) &&
			(!(alHas(indM, nth(1, ins))))) {
			return xaBeX64HbPOk(alTail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP)
		} else if ((op == 5) || (op == 6)) {
			t0 := nth(2, ins)
			txs := alGet(ltM, t0)
			if ((!(alEqual(t0, lbl))) &&
				(!(txs == nil)) &&
				alTruthy(xaBeX64PpR2DeadSrP(d, txs, ltM, noMvRetP, 64))) {
				return xaBeX64HbPOk(alTail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP)
			} else {
				return nil
			}
		} else if alTruthy(xaBeX64HbPureOpP(op)) {
			m := xaBeX64CcwInsGprMask(ins)
			if ((m >= 0) && ((m & dsm) == 0)) {
				return xaBeX64HbPOk(alTail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Match `0..2` pure ops not touching `d`/`s` followed by `(5|6 cc lbl)` or `(7|8 lbl)`; returns `(list rev-Q j-ins rest)` or nil.
// local
func xaBeX64HbMatchBounce(xs any, d int64, s int64, lbl any, rem int64, revQ any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) && alEqual(nth(2, ins), lbl)) {
			return []any{revQ, ins, alTail(xs)}
		} else if (((op == 7) || (op == 8)) && alEqual(nth(1, ins), lbl)) {
			return []any{revQ, ins, alTail(xs)}
		} else if ((rem > 0) &&
			alTruthy(xaBeX64HbPureOpP(op)) &&
			alTruthy(func() any {
				m := xaBeX64CcwInsGprMask(ins)
				return ((m >= 0) && ((m & (alWrap(alShl(1, d)) | alWrap(alShl(1, s)))) == 0))
			}())) {
			return xaBeX64HbMatchBounce(alTail(xs), d, s, lbl, alWrap((rem - 1)), alCons(ins, revQ))
		} else {
			return nil
		}
	}
}

// True when `ir` contains at least one `(1 s d); Q; (jcc|jmp lbl)` bounce site.
// local
func xaBeX64HbHasBounceP(xs any, d int64, s int64, lbl any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 1) &&
			(nth(1, ins) == s) &&
			(nth(2, ins) == d) &&
			(!(xaBeX64HbMatchBounce(alTail(xs), d, s, lbl, 2, nil) == nil))) {
			return true
		} else {
			return xaBeX64HbHasBounceP(alTail(xs), d, s, lbl)
		}
	}
}

// Find first non-entry local label `(0 lbl)` with matching header `(1 d s)` and >= 1 bounce site.
// local
func xaBeX64HbFind(xs any, fullIr any, seenAny int64, ltM any, refM any, indM any, doneM any, noMvRetP any, unrefOkP any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 0) &&
			(seenAny > 0) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
			(!(alHas(indM, nth(1, ins)))) &&
			(!(alHas(doneM, nth(1, ins))))) {
			lbl := nth(1, ins)
			hm := xaBeX64HbMatchHdr(lbl, alTail(xs), 5, nil, ltM, refM, indM, noMvRetP, unrefOkP)
			if ((!(hm == nil)) && alTruthy(xaBeX64HbHasBounceP(fullIr, nth(0, hm), nth(1, hm), lbl))) {
				return alCons(lbl, hm)
			} else {
				return xaBeX64HbFind(alTail(xs), fullIr, 1, ltM, refM, indM, doneM, noMvRetP, unrefOkP)
			}
		} else {
			return xaBeX64HbFind(alTail(xs), fullIr, 1, ltM, refM, indM, doneM, noMvRetP, unrefOkP)
		}
	}
}

// Rewrite side-exit branches in `P` (forward order) where `s` is live at `T`, accumulating cold stubs `(0 T_fix) (1 s d) (7 T)`.
// Always emit near rel32 `jcc` (`op 5`) for appended stubs so `op 6` (`jcc-s`) never overflows `rel8`.
// local
func xaBeX64HbRwP(ps any, d int64, s int64, lbl any, k int64, ltM any, noMvRetP any, pAcc any, stubsAcc any) any {
	if (ps == nil) {
		return alCons(reverse(pAcc), reverse(stubsAcc))
	} else {
		ins := alHead(ps)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) &&
			(!(alTruthy(xaBeX64PpR2DeadSrP(s, alGet(ltM, nth(2, ins)), ltM, noMvRetP, 64))))) {
			flbl := alCat(".L", alStr(lbl), "_r15hbf", alStr(k))
			if alHas(ltM, flbl) {
				return nil
			} else {
				nins := []any{5, nth(1, ins), flbl}
				st := []any{[]any{7, nth(2, ins)}, []any{1, s, d}, []any{0, flbl}}
				return xaBeX64HbRwP(
					alTail(ps),
					d,
					s,
					lbl,
					alWrap((k + 1)),
					ltM,
					noMvRetP,
					alCons(nins, pAcc),
					xaAppendFast(st, stubsAcc),
				)
			}
		} else {
			return xaBeX64HbRwP(alTail(ps), d, s, lbl, k, ltM, noMvRetP, alCons(ins, pAcc), stubsAcc)
		}
	}
}

// Pass 1: hoist `(1 d s)` between `(0 lbl)` and 16B-aligned `(0 lbl_in)`, emitting rewritten `P'`.
// local
func xaBeX64HbRwHdr(xs any, lbl any, lblIn any, d int64, s int64, plen int64, newP any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 0) && alEqual(nth(1, ins), lbl)) {
			after := xaBeX64HbDropN(alTail(xs), alWrap((plen + 1)))
			hdr := xaAppendFast([]any{ins, []any{1, d, s}, []any{51}, []any{0, lblIn}}, newP)
			return xaAppendFast(reverse(acc), xaAppendFast(hdr, after))
		} else {
			return xaBeX64HbRwHdr(alTail(xs), lbl, lblIn, d, s, plen, newP, alCons(ins, acc))
		}
	}
}

// local
func xaBeX64HbDropN(xs any, n int64) any {
	if ((n <= 0) || (xs == nil)) {
		return xs
	} else {
		return xaBeX64HbDropN(alTail(xs), alWrap((n - 1)))
	}
}

// Widen short `rel8` branches (`6 -> 5`, `8 -> 7`) so inserted header/alignment/sunk bytes never overflow `rel8`.
// local
func xaBeX64HbWidenIns(ins any) any {
	op := alHead(ins)
	if (op == 6) {
		return []any{5, nth(1, ins), nth(2, ins)}
	} else if (op == 8) {
		return []any{7, nth(1, ins)}
	} else {
		return ins
	}
}

// Pass 2: rewrite all `(1 s d); Q; (5|6|7|8 ... lbl)` bounce sites to `Q; (5|7 ... lbl_in) [sunk (1 s d)]` and widen short branches.
// local
func xaBeX64HbRwBounces(xs any, d int64, s int64, lbl any, lblIn any, ltM any, noMvRetP any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 1) && (nth(1, ins) == s) && (nth(2, ins) == d)) {
			bm := xaBeX64HbMatchBounce(alTail(xs), d, s, lbl, 2, nil)
			if (bm == nil) {
				return xaBeX64HbRwBounces(alTail(xs), d, s, lbl, lblIn, ltM, noMvRetP, alCons(ins, acc))
			} else {
				revQ := nth(0, bm)
				jins := nth(1, bm)
				rest := nth(2, bm)
				jop := alHead(jins)
				nj := func() any { if ((jop == 5) || (jop == 6)) { return []any{5, nth(1, jins), lblIn} }; return []any{7, lblIn} }()
				needSink := (((jop == 5) || (jop == 6)) && (!(alTruthy(xaBeX64PpR2DeadSrP(s, rest, ltM, noMvRetP, 64)))))
				a1 := xaAppendFast(revQ, acc)
				a2 := alCons(nj, a1)
				a3 := func() any { if alTruthy(needSink) { return alCons([]any{1, s, d}, a2) }; return a2 }()
				return xaBeX64HbRwBounces(rest, d, s, lbl, lblIn, ltM, noMvRetP, a3)
			}
		} else {
			return xaBeX64HbRwBounces(
				alTail(xs),
				d,
				s,
				lbl,
				lblIn,
				ltM,
				noMvRetP,
				alCons(xaBeX64HbWidenIns(ins), acc),
			)
		}
	}
}

// True when `ir` ends in an unconditional terminator (`ret`/`jmp`/`noreturn call`) with no trailing label so appended cold stubs cannot be fallen into.
// local
func xaBeX64HbEndsTermP(xs any, lastOp any, lastArg any) any {
	if (xs == nil) {
		return alOr(
			(lastOp == 21),
			func() any {
				return alOr(
					(lastOp == 7),
					func() any {
						return alOr(
							(lastOp == 8),
							func() any {
								return alAnd((lastOp == 9), func() any { return xaBeX64NoreturnRtP(lastArg) })
							},
						)
					},
				)
			},
		)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 50) ||
			(op == 51) ||
			(op == 191) ||
			((op == 75) && (lastOp == 9) && alTruthy(xaBeX64NoreturnRtP(lastArg)))) {
			return xaBeX64HbEndsTermP(alTail(xs), lastOp, lastArg)
		} else {
			return xaBeX64HbEndsTermP(
				alTail(xs),
				op,
				func() any { if pairp(alTail(ins)) { return nth(1, ins) }; return nil }(),
			)
		}
	}
}

// local
func xaBeX64PpR2HdrBounceLoop(ir any, noMvRetP any, unrefOkP any, doneM any, rem int64) any {
	if ((rem <= 0) || (ir == nil)) {
		return ir
	} else {
		ltM := xaBeX64PpLblTails(ir, map[any]any{})
		refM := xaBeX64PpRefLbls(ir, map[any]any{})
		indM := xaBeX64HbIndLbls(ir, map[any]any{})
		hit := xaBeX64HbFind(ir, ir, 0, ltM, refM, indM, doneM, noMvRetP, unrefOkP)
		if (hit == nil) {
			return ir
		} else {
			lbl := nth(0, hit)
			d := nth(1, hit)
			s := nth(2, hit)
			revP := nth(3, hit)
			lblIn := alCat(".L", alStr(lbl), "_r15hb")
			if alHas(ltM, lblIn) {
				return xaBeX64PpR2HdrBounceLoop(ir, noMvRetP, unrefOkP, alPut(doneM, lbl, true), alWrap((rem - 1)))
			} else {
				pr := xaBeX64HbRwP(reverse(revP), d, s, lbl, 0, ltM, noMvRetP, nil, nil)
				if ((pr == nil) || (pairp(alTail(pr)) && (!(alTruthy(xaBeX64HbEndsTermP(ir, -1, nil)))))) {
					return xaBeX64PpR2HdrBounceLoop(ir, noMvRetP, unrefOkP, alPut(doneM, lbl, true), alWrap((rem - 1)))
				} else {
					ir1 := xaBeX64HbRwHdr(ir, lbl, lblIn, d, s, xaListLen(revP), alHead(pr), nil)
					ir1b := func() any { if (alTail(pr) == nil) { return ir1 }; return xaAppendFast(ir1, alTail(pr)) }()
					lt1 := xaBeX64PpLblTails(ir1b, map[any]any{})
					ir2 := xaBeX64HbRwBounces(ir1b, d, s, lbl, lblIn, lt1, noMvRetP, nil)
					return xaBeX64PpR2HdrBounceLoop(
						ir2,
						noMvRetP,
						unrefOkP,
						alPut(alPut(doneM, lbl, true), lblIn, true),
						alWrap((rem - 1)),
					)
				}
			}
		}
	}
}

// Fold `(1 tmp x) (34 tmp k) (23 x tmp)` (`k in 4..16`) into 1-insn `(77 x x (2^k+1))` when `tmp` and post-add flags are dead.
// local
func xaBeX64PpTryMul2k1(ins any, r1 any, ltM any, noMvRetP any) any {
	if ((!(nth(1, ins) == nth(2, ins))) &&
		(!(nth(1, ins) == 4)) &&
		(!(nth(1, ins) == 5)) &&
		pairp(r1) &&
		(alHead(alHead(r1)) == 34) &&
		(nth(1, alHead(r1)) == nth(1, ins)) &&
		numberp(nth(2, alHead(r1))) &&
		(nth(2, alHead(r1)) >= 4) &&
		(nth(2, alHead(r1)) <= 16) &&
		pairp(alTail(r1)) &&
		(alHead(alHead(alTail(r1))) == 23) &&
		(nth(1, alHead(alTail(r1))) == nth(2, ins)) &&
		(nth(2, alHead(alTail(r1))) == nth(1, ins)) &&
		alTruthy(xaBeX64PpR2FlagsDeadP(alTail(alTail(r1)), 16)) &&
		alTruthy(xaBeX64PpR2DeadSrP(nth(1, ins), alTail(alTail(r1)), ltM, noMvRetP, 40))) {
		return alCons([]any{[]any{77, nth(2, ins), nth(2, ins), alWrap((alWrap(alShl(1, nth(2, alHead(r1)))) + 1))}}, alTail(alTail(r1)))
	} else {
		return nil
	}
}

// Scan a single-block straight-line MIR body for `(used-mask . kcount-map)` of repeated `(4 11 K); (76 cc d 11)` pairs.
// local
func xaBeX64PpCmovScan(xs any, um any, cm any, noMvRetP any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		if ((op == 21) && (rest == nil)) {
			return alCons(um, cm)
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 18) ||
			(op == 19) ||
			(op == 21)) {
			return nil
		} else {
			m := xaBeX64CcwInsGprMask(ins)
			if (m < 0) {
				return nil
			} else {
				um1 := (um | m)
				cm1 := func() any {
					if ((op == 4) &&
						(nth(1, ins) == 11) &&
						numberp(nth(2, ins)) &&
						alTruthy(xaBeX64I32Fits(nth(2, ins))) &&
						pairp(rest) &&
						(alHead(alHead(rest)) == 76) &&
						(nth(3, alHead(rest)) == 11) &&
						(!(nth(2, alHead(rest)) == 11)) &&
						alTruthy(xaBeX64PpR2DeadSrP(11, alTail(rest), map[any]any{}, noMvRetP, 48))) {
						k := nth(2, ins)
						return alPut(cm, k, alWrap((func() any { if alHas(cm, k) { return alGet(cm, k) }; return 0 }() + 1)))
					} else {
						return cm
					}
				}()
				return xaBeX64PpCmovScan(rest, um1, cm1, noMvRetP)
			}
		}
	}
}

// Assign unused scratch GPRs from `cands` to constants with count >= 2 in `cm`; returns `(cons kreg-map init-rev)`.
// local
func xaBeX64PpCmovAssign(ks any, cm any, um any, cands any, fdP any, krm any, inits any) any {
	if ((ks == nil) || (cands == nil)) {
		return alCons(krm, inits)
	} else {
		k := alHead(ks)
		if (alGet(cm, k) < 2) {
			return xaBeX64PpCmovAssign(alTail(ks), cm, um, cands, fdP, krm, inits)
		} else {
			u := alHead(cands)
			if (!((um & alWrap(alShl(1, u))) == 0)) {
				return xaBeX64PpCmovAssign(ks, cm, um, alTail(cands), fdP, krm, inits)
			} else {
				initI := func() any { if (alEqual(k, 0) && alTruthy(fdP)) { return []any{163, u, u} }; return []any{4, u, k} }()
				return xaBeX64PpCmovAssign(
					alTail(ks),
					cm,
					um,
					alTail(cands),
					fdP,
					alPut(krm, k, u),
					alCons(initI, inits),
				)
			}
		}
	}
}

// Rewrite `(4 11 K); (76 cc d 11)` to `(76 cc d kreg)` across a single-block body using `krm`.
// local
func xaBeX64PpCmovRw(xs any, krm any, noMvRetP any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		if ((op == 4) &&
			(nth(1, ins) == 11) &&
			alHas(krm, nth(2, ins)) &&
			pairp(rest) &&
			(alHead(alHead(rest)) == 76) &&
			(nth(3, alHead(rest)) == 11) &&
			(!(nth(2, alHead(rest)) == 11)) &&
			alTruthy(xaBeX64PpR2DeadSrP(11, alTail(rest), map[any]any{}, noMvRetP, 48))) {
			ci := alHead(rest)
			u := alGet(krm, nth(2, ins))
			return xaBeX64PpCmovRw(alTail(rest), krm, noMvRetP, alCons([]any{76, nth(1, ci), nth(2, ci), u}, acc))
		} else {
			return xaBeX64PpCmovRw(rest, krm, noMvRetP, alCons(ins, acc))
		}
	}
}

// Hoist repeated `cmovcc` immediate loads (`>= 2` uses of `mov $K, %r11; cmovcc %r11, dst`) into free volatile GPRs.
// local
func xaBeX64PpHoistCmovConsts(ir any, noMvRetP any) any {
	if ((ir == nil) || (!(alHead(alHead(ir)) == 0)) || (alTail(ir) == nil)) {
		return ir
	} else {
		hdr := alHead(ir)
		body := alTail(ir)
		sc := xaBeX64PpCmovScan(body, 0, map[any]any{}, noMvRetP)
		if ((sc == nil) || (alLen(alTail(sc)) == 0)) {
			return ir
		} else {
			cands := func() any { if alTruthy(noMvRetP) { return []any{9, 8, 10} }; return []any{9, 10} }()
			fdP := xaBeX64PpR2FlagsDeadP(body, 16)
			asg := xaBeX64PpCmovAssign(mapKeys(alTail(sc)), alTail(sc), alHead(sc), cands, fdP, map[any]any{}, nil)
			if (alLen(alHead(asg)) == 0) {
				return ir
			} else {
				return alCons(hdr, xaRevPrepend(alTail(asg), xaBeX64PpCmovRw(body, alHead(asg), noMvRetP, nil)))
			}
		}
	}
}

// R17-6: Exact-liveness `select(cmp, 0|1, 1|0) -> cmp; setcc d; movzx d` (called from `xa-be-x64-lv-rw-extra` in `opts_a2`).
// Matches `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` with `{k1,k2}=={0,1}`, `cmp` not touching `d`,
// flag-preserving `op 4` (`mov-ri`, NEVER flag-clobbering `op 163`!), and both `t` and RFLAGS provably dead in `l_mi`.
func xaBeX64LvFoldCmovBool(ins any, rem any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	d := nth(1, ins)
	k1 := nth(2, ins)
	if ((d == 4) ||
		(d == 5) ||
		(!(alEqual(k1, 0) || alEqual(k1, 1))) ||
		(out == nil) ||
		(alTail(out) == nil) ||
		(alTail(alTail(out)) == nil)) {
		return nil
	} else {
		ci := nth(0, out)
		cop := alHead(ci)
		ti := nth(1, out)
		top := alHead(ti)
		mi := nth(2, out)
		lmi := nth(2, outLives)
		treg := func() any { if (top == 4) { return nth(1, ti) }; return -1 }()
		k2 := func() any { if (top == 4) { return nth(2, ti) }; return -1 }()
		if (((cop == 10) || (cop == 22) || (cop == 28)) &&
			(!(nth(1, ci) == d)) &&
			((cop == 10) || (!(nth(2, ci) == d))) &&
			(treg >= 0) &&
			(!(treg == d)) &&
			(!(treg == 4)) &&
			(!(treg == 5)) &&
			alEqual(k2, func() any { if (k1 == 0) { return 1 }; return 0 }()) &&
			(alHead(mi) == 76) &&
			(nth(2, mi) == d) &&
			(nth(3, mi) == treg) &&
			alTruthy(xaBeX64InvertibleCcP(nth(1, mi))) &&
			((lmi & 65536) == 0) &&
			((lmi & alWrap(alShl(1, treg))) == 0)) {
			cc := nth(1, mi)
			ncc := func() any { if (k1 == 0) { return cc }; return xaBeX64InvertCc(cc) }()
			tailO0 := alTail(alTail(alTail(out)))
			tailL0 := alTail(alTail(alTail(outLives)))
			dropSx := (pairp(tailO0) && alEqual(alHead(tailO0), []any{145, 32, d, d}))
			tailO := func() any { if alTruthy(dropSx) { return alTail(tailO0) }; return tailO0 }()
			tailL := func() any { if alTruthy(dropSx) { return alTail(tailL0) }; return tailL0 }()
			lEnd := func() any { if alTruthy(dropSx) { return alHead(tailL0) }; return lmi }()
			i3 := []any{141, d}
			l3 := xaBeX64LvStep(i3, lEnd, lblToBid, liveInM, callArityM, retMask)
			i2 := []any{140, ncc, d}
			l2 := xaBeX64LvStep(i2, l3, lblToBid, liveInM, callArityM, retMask)
			l1 := xaBeX64LvStep(ci, l2, lblToBid, liveInM, callArityM, retMask)
			return []any{
				rem,
				l1,
				alCons(ci, alCons(i2, alCons(i3, tailO))),
				alCons(l2, alCons(l3, alCons(lEnd, tailL))),
			}
		} else {
			return nil
		}
	}
}

// R18-2: Exact-liveness `(1 t s)` folds (called from `xa-be-x64-lv-rw-extra`):
//   (A) Dead-copy cmp fold: `(1 t s); (10|22|28 cmp using t)` with `t` dead in `out-lives[0]` -> substitute `s`!
//   (B) Rule 28 (`bt-rr`, op 263) bitset membership collapse: `(1 t s); (31 t M); [(33 t K);] (10 t lim); (5 cc tgt)`.
func xaBeX64LvFoldBtMask(ins any, rem any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	treg := nth(1, ins)
	sreg := nth(2, ins)
	if ((treg == sreg) || (treg == 4) || (treg == 5) || (sreg == 4) || (sreg == 5) || (out == nil)) {
		return nil
	} else {
		i0 := nth(0, out)
		o0 := alHead(i0)
		l0 := nth(0, outLives)
		if ((((o0 == 10) && (nth(1, i0) == treg)) ||
				(((o0 == 22) || (o0 == 28)) && ((nth(1, i0) == treg) || (nth(2, i0) == treg)))) &&
			((l0 & alWrap(alShl(1, treg))) == 0)) {
			nci := func() any {
				if (o0 == 10) {
					return []any{10, sreg, nth(2, i0)}
				} else {
					return []any{
						o0,
						func() any { if (nth(1, i0) == treg) { return sreg }; return nth(1, i0) }(),
						func() any { if (nth(2, i0) == treg) { return sreg }; return nth(2, i0) }(),
					}
				}
			}()
			nl := xaBeX64LvStep(nci, l0, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nl, alCons(nci, alTail(out)), outLives}
		} else if ((alTail(out) == nil) || (alTail(alTail(out)) == nil)) {
			return nil
		} else {
			i1 := i0
			hasXor := ((alHead(nth(1, out)) == 33) &&
				(nth(1, nth(1, out)) == treg) &&
				numberp(nth(2, nth(1, out))) &&
				pairp(alTail(alTail(alTail(out)))))
			kval := func() any { if alTruthy(hasXor) { return nth(2, nth(1, out)) }; return 0 }()
			iCmp := func() any { if alTruthy(hasXor) { return nth(2, out) }; return nth(1, out) }()
			iJcc := func() any { if alTruthy(hasXor) { return nth(3, out) }; return nth(2, out) }()
			lJcc := func() any { if alTruthy(hasXor) { return nth(3, outLives) }; return nth(2, outLives) }()
			mval := func() any { if ((alHead(i1) == 31) && (nth(1, i1) == treg) && numberp(nth(2, i1))) { return nth(2, i1) }; return -1 }()
			cval := func() any { if ((alHead(iCmp) == 10) && (nth(1, iCmp) == treg) && numberp(nth(2, iCmp))) { return nth(2, iCmp) }; return -1 }()
			cc := func() any { if (alHead(iJcc) == 5) { return nth(1, iJcc) }; return "" }()
			lTgt := func() any { if (alHead(iJcc) == 5) { return xaBeX64LvTgtIn(nth(2, iJcc), lblToBid, liveInM) }; return -1 }()
			lBoth := func() any { if (lTgt >= 0) { return (lJcc | lTgt) }; return -1 }()
			if (!(((mval == 7) || (mval == 15)) &&
				(kval >= 0) &&
				(kval <= mval) &&
				(cval >= 1) &&
				(cval <= mval) &&
				(alEqual(cc, "b") || alEqual(cc, "ae")) &&
				(lBoth >= 0) &&
				((lBoth & 65536) == 0) &&
				((lBoth & alWrap(alShl(1, treg))) == 0))) {
				return nil
			} else {
				ml := xaBeX64PpBtLowmask(0, mval, kval, cval, 0)
				full := func() any { if (mval == 7) { return 255 }; return 65535 }()
				lim := func() any { if (mval == 7) { return 16 }; return 4096 }()
				mul := func() any { if (mval == 7) { return 72340172838076673 }; return 281479271743489 }()
				inv := (ml ^ full)
				useInv := ((ml >= lim) && (inv < lim))
				fits := alOr((ml < lim), func() any { return useInv })
				if (!alTruthy(fits)) {
					return nil
				} else {
					mask := alWrap((func() any { if alTruthy(useInv) { return inv }; return ml }() * mul))
					ncc := func() any { if alTruthy(useInv) { return xaBeX64InvertCc(cc) }; return cc }()
					tailO := func() any { if alTruthy(hasXor) { return alTail(alTail(alTail(alTail(out)))) }; return alTail(alTail(alTail(out))) }()
					tailL := func() any { if alTruthy(hasXor) { return alTail(alTail(alTail(alTail(outLives)))) }; return alTail(alTail(alTail(outLives))) }()
					jnew := []any{5, ncc, nth(2, iJcc)}
					lj := xaBeX64LvStep(jnew, lJcc, lblToBid, liveInM, callArityM, retMask)
					ibt := []any{263, treg, sreg}
					lbt := xaBeX64LvStep(ibt, lj, lblToBid, liveInM, callArityM, retMask)
					imv := []any{4, treg, mask}
					lmv := xaBeX64LvStep(imv, lbt, lblToBid, liveInM, callArityM, retMask)
					return []any{
						rem,
						lmv,
						alCons(imv, alCons(ibt, alCons(jnew, tailO))),
						alCons(lbt, alCons(lj, alCons(lJcc, tailL))),
					}
				}
			}
		}
	}
}

func xaBeX64PpR2PassEx4(ir any, noMvRetP any, unrefOkP any, hbLblOkP any) any {
	if (ir == nil) {
		return ir
	} else {
		lt1 := xaBeX64PpLblTails(ir, map[any]any{})
		rf1 := func() any { if ((!alTruthy(unrefOkP)) || alTruthy(xaBeX64PpHasIndirectLblP(ir))) { return nil }; return xaBeX64PpRefLbls(ir, map[any]any{}) }()
		st1 := xaBeX64PpSt32Disps(ir, map[any]any{})
		pm1 := xaBeX64PpLblPos(ir, 0, map[any]any{})
		lp1 := alCons(pm1, xaBeX64PpBkHdrs(ir, 0, pm1, map[any]any{}))
		r1 := xaBeX64PpR2LoopEx3(ir, lt1, rf1, st1, lp1, 0, noMvRetP, nil, nil)
		irMid := func() any {
			if (!alTruthy(alTail(r1))) {
				return ir
			} else {
				ir1 := alHead(r1)
				rf2 := func() any { if ((!alTruthy(unrefOkP)) || alTruthy(xaBeX64PpHasIndirectLblP(ir1))) { return nil }; return xaBeX64PpRefLbls(ir1, map[any]any{}) }()
				st2 := xaBeX64PpSt32Disps(ir1, map[any]any{})
				pm2 := xaBeX64PpLblPos(ir1, 0, map[any]any{})
				lp2 := alCons(pm2, xaBeX64PpBkHdrs(ir1, 0, pm2, map[any]any{}))
				r2 := xaBeX64PpR2LoopEx3(
					ir1,
					xaBeX64PpLblTails(ir1, map[any]any{}),
					rf2,
					st2,
					lp2,
					0,
					noMvRetP,
					nil,
					nil,
				)
				if alTruthy(alTail(r2)) {
					return alHead(r2)
				} else {
					return ir1
				}
			}
		}()
		irHb := xaBeX64PpR2HdrBounceLoop(irMid, noMvRetP, hbLblOkP, map[any]any{}, 4)
		irHc := xaBeX64PpHoistCmovConsts(irHb, noMvRetP)
		return xaBeX64PpHoistBtMask(irHc, noMvRetP)
	}
}

func xaBeX64PpR2PassEx3(ir any, noMvRetP any, unrefOkP any) any {
	return xaBeX64PpR2PassEx4(ir, noMvRetP, unrefOkP, unrefOkP)
}

// Legacy wrappers default `unref-ok-p` to `nil` (fail-closed when EH/debug side-tables are unknown to caller).
func xaBeX64PpR2PassEx(ir any, noMvRetP any) any {
	return xaBeX64PpR2PassEx3(ir, noMvRetP, nil)
}

func xaBeX64PpR2Pass(ir any) any {
	return xaBeX64PpR2PassEx3(ir, nil, nil)
}

// Match `[0..2 non-flag mov-rr/mov-ri] + (76 "ne"|"e" dst src)` after `(140 cc c) (141 c) (28 c c)` when post-cmov
// flags are dead; returns `(cons rev-emitted rest)` or nil.
// local
func xaBeX64PpTrySetccCmov(cc any, c int64, xs any, ltM any, noMvRetP any) any {
	return xaBeX64PpScmLoop(cc, c, xs, 0, nil, ltM, noMvRetP)
}

// Inner scanner for `xa-be-x64-pp-try-setcc-cmov` (excludes `(4 r 0)` in case zero-imm mov lowers to `xor` clobbering RFLAGS).
// local
func xaBeX64PpScmLoop(cc any, c int64, xs any, k int64, mid any, ltM any, noMvRetP any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 76) &&
			(alEqual(nth(1, ins), "ne") || alEqual(nth(1, ins), "e")) &&
			(!(nth(2, ins) == c)) &&
			(!(nth(3, ins) == c)) &&
			alTruthy(xaBeX64PpR2FlagsDeadP(alTail(xs), 16))) {
			ecc := func() any { if alEqual(nth(1, ins), "ne") { return cc }; return xaBeX64InvertCc(cc) }()
			cDead := alOr(
				xaBeX64PpOverwritesSoonSrP(c, alTail(xs), ltM, 28, nil),
				func() any {
					return xaBeX64PpR2DeadSrP(c, alTail(xs), ltM, noMvRetP, 40)
				},
			)
			if alTruthy(cDead) {
				return alCons(alCons([]any{76, ecc, nth(2, ins), nth(3, ins)}, mid), alTail(xs))
			} else {
				return alCons(alCons([]any{76, ecc, nth(2, ins), nth(3, ins)}, xaAppendFast(mid, []any{[]any{141, c}, []any{140, cc, c}})), alTail(xs))
			}
		} else if ((k < 2) &&
			(((op == 1) && (!(nth(1, ins) == c)) && (!(nth(2, ins) == c))) ||
				((op == 4) && (!(nth(1, ins) == c))))) {
			return xaBeX64PpScmLoop(cc, c, alTail(xs), alWrap((k + 1)), alCons(ins, mid), ltM, noMvRetP)
		} else {
			return nil
		}
	}
}

// Drop redundant `(145 32 r r)` (`movslq r32, r64`) after zero-extending `(135 r base off)` (`movl mem, r32`) when
// the following instruction(s) produce bit-identical results & flags:
//   (a) `(31 r mask)` (`and-ri`) with `0 <= mask <= 2^31-1` (bits 63..31 of mask are 0 -> identical 64-bit result & flags),
//   (b) `(28 r r)` + `(5|6 "e"|"ne" tgt)` (R2 Rule 18) or `(28 r r)` + `(140 "e"|"ne" r)` + `(141 r)` with flags dead after,
//   (c) `(10 r imm)` (`0 <= imm <= 2^31-1`) + `(5|6 "e"|"ne" tgt)` with `r` & flags dead on both taken and fallthrough edges.
// local
func xaBeX64PpTryDropSext32(ins any, r2 any, ltM any, noMvRetP any) any {
	r := nth(1, ins)
	nx := alHead(r2)
	nop := alHead(nx)
	r3 := alTail(r2)
	if ((nop == 31) && (nth(1, nx) == r) && (nth(2, nx) >= 0) && (nth(2, nx) <= 2147483647)) {
		return alCons([]any{ins}, r2)
	} else if (alEqual(nx, []any{28, r, r}) && pairp(r3)) {
		b := alHead(r3)
		bop := alHead(alHead(r3))
		if (((bop == 5) || (bop == 6)) &&
			alTruthy(func() any {
				cc := nth(1, b)
				tgt := nth(2, b)
				tl := alGet(ltM, nth(2, b))
				return alOr(
					alAnd(
						alEqual(cc, "ne"),
						func() any {
							return alAnd(
								(!(tl == nil)),
								func() any {
									return alAnd(
										xaBeX64PpR2FlagsDeadP(tl, 16),
										func() any {
											return alAnd(
												xaBeX64PpR2FlagsDeadP(alTail(r3), 16),
												func() any {
													return alOr(
														xaBeX64PpDeadAtLblP(r, tgt, ltM, nil),
														func() any {
															return alOr(
																xaBeX64PpLblOverwritesP(r, tgt, ltM),
																func() any {
																	return xaBeX64PpR2DeadSrP(r, tl, ltM, noMvRetP, 120)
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
					),
					func() any {
						return alAnd(
							alEqual(cc, "e"),
							func() any {
								return alAnd(
									(!(tl == nil)),
									func() any {
										return alAnd(
											xaBeX64PpR2FlagsDeadP(tl, 16),
											func() any {
												return alAnd(
													xaBeX64PpFlagsDeadP(alTail(r3), 16),
													func() any {
														return xaBeX64PpOverwritesSoonSrP(r, alTail(r3), ltM, 8, nil)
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
			return alCons([]any{ins}, r2)
		} else if ((bop == 140) &&
			(alEqual(nth(1, b), "e") || alEqual(nth(1, b), "ne")) &&
			(nth(2, b) == r) &&
			pairp(alTail(r3)) &&
			alEqual(alHead(alTail(r3)), []any{141, r}) &&
			alTruthy(xaBeX64PpR2FlagsDeadP(alTail(alTail(r3)), 16))) {
			return alCons([]any{ins}, r2)
		} else {
			return nil
		}
	} else if ((nop == 10) &&
		(nth(1, nx) == r) &&
		(nth(2, nx) >= 0) &&
		(nth(2, nx) <= 2147483647) &&
		pairp(r3) &&
		((alHead(alHead(r3)) == 5) || (alHead(alHead(r3)) == 6)) &&
		(alEqual(nth(1, alHead(r3)), "e") || alEqual(nth(1, alHead(r3)), "ne"))) {
		tgt := nth(2, alHead(r3))
		tl := alGet(ltM, tgt)
		if ((!(tl == nil)) &&
			alTruthy(xaBeX64PpR2DeadSrP(r, r3, ltM, noMvRetP, 40)) &&
			alTruthy(xaBeX64PpR2FlagsDeadP(alTail(r3), 16)) &&
			alTruthy(xaBeX64PpR2FlagsDeadP(tl, 16))) {
			return alCons([]any{ins}, r2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Rule (18c) helper: eliminate/fold/downgrade redundant `(145 32 d2 d)` after `(120 d base idx disp)` or `(145 32 d s)`.
// local
func xaBeX64PpTryFoldSext32After(ins any, nx any, r2 any, ltM any, noMvRetP any) any {
	op := alHead(ins)
	d := func() any { if (op == 120) { return nth(1, ins) }; return nth(2, ins) }()
	d2 := nth(2, nx)
	if (d2 == d) {
		return alCons([]any{ins}, r2)
	} else if alTruthy(xaBeX64PpR2DeadSrP(d, r2, ltM, noMvRetP, 40)) {
		if (op == 120) {
			dp := xaIdxDisp(ins)
			return alCons([]any{func() any { if (dp == 0) { return []any{120, d2, nth(2, ins), nth(3, ins)} }; return []any{120, d2, nth(2, ins), nth(3, ins), dp} }()}, r2)
		} else {
			return alCons([]any{[]any{145, 32, d2, nth(3, ins)}}, r2)
		}
	} else if (pairp(r2) &&
		(alHead(alHead(r2)) == 10) &&
		(nth(1, alHead(r2)) == d2) &&
		alTruthy(xaBeX64PpR2DeadSrP(d2, alTail(r2), ltM, noMvRetP, 40))) {
		return alCons([]any{[]any{10, d, nth(2, alHead(r2))}, ins}, alTail(r2))
	} else if (pairp(r2) &&
		(alHead(alHead(r2)) == 22) &&
		((nth(1, alHead(r2)) == d2) || (nth(2, alHead(r2)) == d2)) &&
		alTruthy(xaBeX64PpR2DeadSrP(d2, alTail(r2), ltM, noMvRetP, 96))) {
		c1 := func() any { if (nth(1, alHead(r2)) == d2) { return d }; return nth(1, alHead(r2)) }()
		c2 := func() any { if (nth(2, alHead(r2)) == d2) { return d }; return nth(2, alHead(r2)) }()
		return alCons([]any{[]any{22, c1, c2}, ins}, alTail(r2))
	} else {
		return alCons([]any{[]any{1, d2, d}, ins}, r2)
	}
}

// Rule (20) helper: rewrite SIB load/store `m` replacing index `idx` with `base` and displacement `disp + K*S` when
// `disp2` fits in signed 32-bit `[-2147483648, 2147483647]`. Returns rewritten instruction or `nil`.
// local
func xaBeX64PpLeaSibRw(idx int64, base int64, k int64, m any) any {
	op := alHead(m)
	if (((op == 40) || (op == 42) || (op == 44) || (op == 120)) && (nth(3, m) == idx)) {
		sc := func() any {
			if (op == 40) {
				return 1
			} else if (op == 44) {
				return 8
			} else {
				return 4
			}
		}()
		d2 := alWrap((xaIdxDisp(m) + alWrap((k * sc))))
		if ((d2 >= -2147483648) && (d2 <= 2147483647)) {
			return []any{op, nth(1, m), nth(2, m), base, d2}
		} else {
			return nil
		}
	} else if (((op == 41) || (op == 43) || (op == 45)) && (nth(2, m) == idx)) {
		sc := func() any {
			if (op == 41) {
				return 1
			} else if (op == 45) {
				return 8
			} else {
				return 4
			}
		}()
		d2 := alWrap((xaIdxDisp(m) + alWrap((k * sc))))
		if ((d2 >= -2147483648) && (d2 <= 2147483647)) {
			return []any{op, nth(1, m), base, nth(3, m), d2}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// local
func xaBeX64PpTryLeaSib(ins any, r1 any) any {
	if (r1 == nil) {
		return nil
	} else {
		idx := nth(1, ins)
		base := nth(2, ins)
		k := nth(3, ins)
		rw0 := xaBeX64PpLeaSibRw(idx, base, k, alHead(r1))
		if (!(rw0 == nil)) {
			return alCons([]any{rw0, ins}, alTail(r1))
		} else if (alTruthy(func() any {
				c0 := alHead(alHead(r1))
				return ((c0 == 10) || (c0 == 22) || (c0 == 13) || (c0 == 28))
			}()) &&
			pairp(alTail(r1)) &&
			alTruthy(func() any {
				b0 := alHead(alHead(alTail(r1)))
				return ((b0 == 5) || (b0 == 6))
			}()) &&
			pairp(alTail(alTail(r1)))) {
			rw2 := xaBeX64PpLeaSibRw(idx, base, k, alHead(alTail(alTail(r1))))
			if (!(rw2 == nil)) {
				return alCons([]any{rw2, alHead(alTail(r1)), alHead(r1), ins}, alTail(alTail(alTail(r1))))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Rule (22) worklist proof: returns `t` iff register `r` has ZERO reachable uses sensitive to bits 63..32
// (i.e. `zext32(v)` is 100% observationally indistinguishable from `sext32(v)` on every reachable path).
// local
func xaBeX64PpHi32DeadWl(r int64, xs any, wl any, seen any, ltM any, singleRetP any, fuel int64) any {
	if (fuel <= 0) {
		return nil
	} else if (xs == nil) {
		if (wl == nil) {
			return true
		} else {
			return xaBeX64PpHi32DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, fuel)
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 2) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			((op == 4) && (nth(1, ins) == r)) ||
			((op == 1) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			((op == 14) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			(((op == 135) || (op == 261)) && (nth(1, ins) == r) && (!(nth(2, ins) == r))) ||
			(((op == 40) || (op == 42) || (op == 44) || (op == 120) || (op == 148)) &&
				(nth(1, ins) == r) &&
				(!(nth(2, ins) == r)) &&
				(!(nth(3, ins) == r))) ||
			((op == 19) && (nth(1, ins) == r) && (!(r == 4))) ||
			(((op == 27) || (op == 163)) && (nth(1, ins) == r) && (nth(2, ins) == r))) {
			if (wl == nil) {
				return true
			} else {
				return xaBeX64PpHi32DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
			}
		} else if ((op == 19) && (!(nth(1, ins) == r))) {
			return xaBeX64PpHi32DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if ((op == 31) && (nth(1, ins) == r) && (nth(2, ins) >= 0) && (nth(2, ins) <= 2147483647)) {
			if (wl == nil) {
				return true
			} else {
				return xaBeX64PpHi32DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
			}
		} else if ((op == 1) &&
			(nth(2, ins) == r) &&
			(!(nth(1, ins) == r)) &&
			pairp(alTail(xs)) &&
			alTruthy(func() any {
				nx := alHead(alTail(xs))
				return ((alHead(nx) == 31) &&
					(nth(1, nx) == nth(1, ins)) &&
					(nth(2, nx) >= 0) &&
					(nth(2, nx) <= 2147483647))
			}())) {
			return xaBeX64PpHi32DeadWl(r, alTail(alTail(xs)), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if (((op == 32) || (op == 33)) &&
			(nth(1, ins) == r) &&
			(nth(2, ins) >= 0) &&
			(nth(2, ins) <= 2147483647) &&
			alTruthy(xaBeX64PpR2FlagsDeadP(alTail(xs), 16))) {
			return xaBeX64PpHi32DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if ((op == 263) && (nth(2, ins) == r) && (!(nth(1, ins) == r))) {
			return xaBeX64PpHi32DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if (((op == 43) && (nth(3, ins) == r) && (!(nth(1, ins) == r)) && (!(nth(2, ins) == r))) ||
			((op == 136) && (nth(3, ins) == r) && (!(nth(1, ins) == r)))) {
			return xaBeX64PpHi32DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if ((((op == 10) && (nth(1, ins) == r) && (nth(2, ins) >= 0) && (nth(2, ins) <= 2147483647)) ||
				alEqual(ins, []any{28, r, r})) &&
			pairp(alTail(xs)) &&
			alTruthy(func() any {
				jc := alHead(alTail(xs))
				return alAnd(
					((alHead(jc) == 5) || (alHead(jc) == 6)),
					func() any {
						return alAnd(
							(alEqual(nth(1, jc), "e") || alEqual(nth(1, jc), "ne")),
							func() any {
								return alAnd(
									(xaListLen(wl) < 10),
									func() any {
										return func() any {
											tl := alGet(ltM, nth(2, jc))
											return alAnd(
												(!(tl == nil)),
												func() any {
													return alAnd(
														xaBeX64PpR2FlagsDeadP(alTail(alTail(xs)), 16),
														func() any {
															return xaBeX64PpR2FlagsDeadP(tl, 16)
														},
													)
												},
											)
										}()
									},
								)
							},
						)
					},
				)
			}())) {
			lbl := nth(2, alHead(alTail(xs)))
			t1 := alGet(ltM, lbl)
			if alHas(seen, lbl) {
				return xaBeX64PpHi32DeadWl(r, alTail(alTail(xs)), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
			} else {
				return xaBeX64PpHi32DeadWl(
					r,
					alTail(alTail(xs)),
					alCons(t1, wl),
					alPut(seen, lbl, true),
					ltM,
					singleRetP,
					alWrap((fuel - 1)),
				)
			}
		} else if (((op == 7) || (op == 9)) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
			if ((r == 4) || (r == 5)) {
				return nil
			} else if ((!(alTruthy(xaBeX64NoreturnRt0P(nth(1, ins))))) &&
				((r == 1) || (r == 2) || (r == 6) || (r == 7) || (r == 8) || (r == 9))) {
				return nil
			} else if (wl == nil) {
				return true
			} else {
				return xaBeX64PpHi32DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
			}
		} else if ((op == 7) || (op == 8)) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64PpHi32DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
				}
			} else {
				t1 := alGet(ltM, lbl)
				if (t1 == nil) {
					return nil
				} else {
					return xaBeX64PpHi32DeadWl(r, t1, wl, alPut(seen, lbl, true), ltM, singleRetP, alWrap((fuel - 1)))
				}
			}
		} else if (op == 0) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64PpHi32DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
				}
			} else {
				return xaBeX64PpHi32DeadWl(
					r,
					alTail(xs),
					wl,
					alPut(seen, lbl, true),
					ltM,
					singleRetP,
					alWrap((fuel - 1)),
				)
			}
		} else if ((op == 50) || (op == 51) || (op == 191)) {
			return xaBeX64PpHi32DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
		} else if (op == 21) {
			if ((r == 6) ||
				(r == 7) ||
				(r == 9) ||
				(r == 10) ||
				(r == 11) ||
				(alTruthy(singleRetP) && ((r == 1) || (r == 8) || (alEq(singleRetP, alSym("sr1")) && (r == 2))))) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64PpHi32DeadWl(r, alHead(wl), alTail(wl), seen, ltM, singleRetP, alWrap((fuel - 1)))
				}
			} else {
				return nil
			}
		} else if (((op == 5) || (op == 6)) && (xaListLen(wl) < 10)) {
			lbl := nth(2, ins)
			if alHas(seen, lbl) {
				return xaBeX64PpHi32DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
			} else {
				t1 := alGet(ltM, lbl)
				if (t1 == nil) {
					return nil
				} else {
					return xaBeX64PpHi32DeadWl(
						r,
						alTail(xs),
						alCons(t1, wl),
						alPut(seen, lbl, true),
						ltM,
						singleRetP,
						alWrap((fuel - 1)),
					)
				}
			}
		} else if ((op == 5) || (op == 6) || (op == 9)) {
			return nil
		} else {
			m := xaBeX64CcwInsGprMask(ins)
			if ((m >= 0) && ((m & alWrap(alShl(1, r))) == 0)) {
				return xaBeX64PpHi32DeadWl(r, alTail(xs), wl, seen, ltM, singleRetP, alWrap((fuel - 1)))
			} else {
				return nil
			}
		}
	}
}

