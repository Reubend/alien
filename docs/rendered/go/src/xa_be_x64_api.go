// [Alien pure view (go) | 194 fns, 0 structs | 0 effectful]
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

// Classify a hoistable stub move as `(list kind dst read-key)`: kind 'reg (GPR destination) or 'slot (8-byte
// `[rbp + off]` destination below the GC count header), read-key the GPR id or slot offset it reads (nil for an
// immediate). Only non-faulting, flag-free moves qualify; anything else is nil.
func xaBeX64ShMovInfo(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		d := nth(1, ins)
		s := nth(2, ins)
		if ((d == 4) || (d == 5) || (d == 12) || (d == 13) || (d == s) || (s == 4) || (s == 5)) {
			return nil
		} else {
			return []any{alSym("reg"), d, s}
		}
	case 2:
		d := nth(1, ins)
		off := nth(3, ins)
		if ((nth(2, ins) == 5) &&
			(off < -8) &&
			((off & 7) == 0) &&
			(!(d == 4)) &&
			(!(d == 5)) &&
			(!(d == 12)) &&
			(!(d == 13))) {
			return []any{alSym("reg"), d, off}
		} else {
			return nil
		}
	case 3:
		off := nth(2, ins)
		s := nth(3, ins)
		if ((nth(1, ins) == 5) && (off < -8) && ((off & 7) == 0) && (!(s == 4)) && (!(s == 5))) {
			return []any{alSym("slot"), off, s}
		} else {
			return nil
		}
	case 4:
		d := nth(1, ins)
		if ((d == 4) || (d == 5) || (d == 12) || (d == 13)) {
			return nil
		} else {
			return []any{alSym("reg"), d, nil}
		}
	case 142:
		off := nth(2, ins)
		if ((nth(1, ins) == 5) && (off < -8) && ((off & 7) == 0)) {
			return []any{alSym("slot"), off, nil}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Return `(cons moves lt)` when the instructions from index `i` are 1..2 hoistable moves then `(7 lt)` to a local
// label, else nil.
func xaBeX64ShStub(iv any, i any, n any, k any, acc any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alHead(ins)
		if (op == 7) {
			lt := nth(1, ins)
			if ((k > 0) && alTruthy(xaBeX64PeepLocalLblP(lt))) {
				return alCons(reverse(acc), lt)
			} else {
				return nil
			}
		} else if (k >= 2) {
			return nil
		} else if (xaBeX64ShMovInfo(ins) == nil) {
			return nil
		} else {
			return xaBeX64ShStub(iv, alWrap((i + 1)), n, alWrap((k + 1)), alCons(ins, acc))
		}
	}
}

// True when the access `[disp, disp + w)` overlaps the 8-byte slot at `off`.
func xaBeX64ShOverlapP(disp any, w any, off any) any {
	return ((disp < alWrap((off + 8))) && (alWrap((disp + w)) > off))
}

// Classify how `ins` touches the 8-byte frame slot `[rbp + off]`: 'kill (exact full overwrite, or the frame teardown
// `mov rsp, rbp` after which no slot is read), 'use (any read, partial or wide overlap, rbp-based address escape or
// copy, rbp as a SIB base or index, indirect call, arena call, or, when `groot` marks a counted GC-root slot, any
// call: every call is a GC safepoint that scans counted slots), or nil (no interaction).
func xaBeX64ShSlotTouch(ins any, off any, groot any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		if (!(nth(2, ins) == 5)) {
			return nil
		} else if (nth(1, ins) == 4) {
			return alSym("kill")
		} else {
			return alSym("use")
		}
	case 3, 142:
		if (nth(1, ins) == 5) {
			d := nth(2, ins)
			if (d == off) {
				return alSym("kill")
			} else if alTruthy(xaBeX64ShOverlapP(d, 8, off)) {
				return alSym("use")
			} else {
				return nil
			}
		} else {
			return nil
		}
	case 39, 136, 144, 96, 115, 98, 151, 107, 122, 128:
		if ((nth(1, ins) == 5) && alTruthy(xaBeX64ShOverlapP(nth(2, ins), 32, off))) {
			return alSym("use")
		} else {
			return nil
		}
	case 2, 38, 135, 143, 245, 261, 95, 114, 81, 97, 111, 126, 134, 171, 106, 121, 127:
		if ((nth(2, ins) == 5) && alTruthy(xaBeX64ShOverlapP(nth(3, ins), 32, off))) {
			return alSym("use")
		} else {
			return nil
		}
	case 14:
		if (nth(2, ins) == 5) {
			return alSym("use")
		} else {
			return nil
		}
	case 148, 40, 42, 44, 187, 196, 197, 210, 120, 246, 247:
		if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
			return alSym("use")
		} else {
			return nil
		}
	case 41, 43, 45, 188, 190, 211, 248:
		if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
			return alSym("use")
		} else {
			return nil
		}
	case 72, 73, 74:
		if (nth(1, ins) == 5) {
			return alSym("use")
		} else {
			return nil
		}
	case 9:
		tgt := nth(1, ins)
		if (alTruthy(groot) || (!stringp(tgt)) || (stringFind(tgt, "arena", 0) >= 0)) {
			return alSym("use")
		} else {
			return nil
		}
	case 54, 55, 59, 243, 244:
		return alSym("use")
	default:
		return nil
	}
}

// True when the `pause` at index `i` is the unreachable tail of a noreturn trap call (any other `pause`, such as a
// spin-wait hint, falls through like an ordinary instruction).
func xaBeX64ShPauseExitP(iv any, i any) any {
	return alAnd(
		(i > 0),
		func() any {
			return func() any {
				p := alVecRef(iv, alWrap((i - 1)))
				return alAnd((alHead(p) == 9), func() any { return xaBeX64GcdNoreturnLblP(nth(1, p)) })
			}()
		},
	)
}

// At a function exit or noreturn transfer reading GPR mask `mask`, a raw slot is dead and a register is dead unless
// read; a counted GC-root slot ('groot) is not, since the frame may still be scanned (only the teardown kills it).
func xaBeX64ShExitOkP(kind any, dst any, mask any) any {
	if alEq(kind, alSym("slot")) {
		return true
	} else if alEq(kind, alSym("groot")) {
		return nil
	} else {
		return ((mask & alWrap(alShl(1, dst))) == 0)
	}
}

// Pop the next unvisited path start from `wl` and walk it, or succeed when every path is proven.
// local
// !unique: seen: !map
func xaBeX64ShDeadP(iv any, n any, lblPos any, kind any, dst any, callArityM any, wl any, seen map[any]any, budget any) any {
	if (wl == nil) {
		return true
	} else if alHas(seen, alHead(wl)) {
		return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, alTail(wl), seen, budget)
	} else {
		return xaBeX64ShDeadWalk(
			iv,
			n,
			lblPos,
			kind,
			dst,
			callArityM,
			xaBeX64ShPathBody(iv, n, alHead(wl)),
			alTail(wl),
			alPut(seen, alHead(wl), true),
			budget,
		)
	}
}

// First instruction index of a path starting at `s`: a path start at a label (already marked covered) begins at the
// instruction after it.
func xaBeX64ShPathBody(iv any, n any, s any) any {
	if ((s < n) && (alHead(alVecRef(iv, s)) == 0)) {
		return alWrap((s + 1))
	} else {
		return s
	}
}

// Forward walk from index `i` proving that location `dst` ('reg GPR id or 'slot rbp offset) is overwritten before any
// read on every path or the function exits; local branch targets join the worklist `wl`. The shared instruction
// budget, unknown transfers and missing labels fail closed (nil).
// local
// !unique: seen: !map
func xaBeX64ShDeadWalk(iv any, n any, lblPos any, kind any, dst any, callArityM any, i any, wl any, seen map[any]any, budget any) any {
	if ((budget <= 0) || (i >= n)) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alHead(ins)
		b1 := alWrap((budget - 1))
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			if alHas(seen, i) {
				return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1)
			} else {
				return xaBeX64ShDeadWalk(
					iv,
					n,
					lblPos,
					kind,
					dst,
					callArityM,
					alWrap((i + 1)),
					wl,
					alPut(seen, i, true),
					b1,
				)
			}
		case 51, 191, 267:
			return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, alWrap((i + 1)), wl, seen, b1)
		case 5, 6:
			tgt := nth(2, ins)
			ti := alGet(lblPos, tgt)
			if (!(ti == nil)) {
				return xaBeX64ShDeadWalk(
					iv,
					n,
					lblPos,
					kind,
					dst,
					callArityM,
					alWrap((i + 1)),
					alCons(ti, wl),
					seen,
					b1,
				)
			} else if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return nil
			} else if ((alEq(kind, alSym("slot")) || alEq(kind, alSym("groot"))) &&
				(!(alEqual(tgt, "rt_sb_stack_err")))) {
				return nil
			} else if alTruthy(xaBeX64ShExitOkP(
				kind,
				dst,
				func() any { if alEqual(tgt, "rt_sb_stack_err") { return 12336 }; return 65535 }(),
			)) {
				return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, alWrap((i + 1)), wl, seen, b1)
			} else {
				return nil
			}
		case 7, 8:
			tgt := nth(1, ins)
			ti := alGet(lblPos, tgt)
			if (!(ti == nil)) {
				return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, alCons(ti, wl), seen, b1)
			} else if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return nil
			} else if alTruthy(xaBeX64ShExitOkP(kind, dst, (49160 | xaBeX64LvCallUseMask(tgt, callArityM)))) {
				return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1)
			} else {
				return nil
			}
		case 21:
			if (alEq(kind, alSym("groot")) || alTruthy(xaBeX64ShExitOkP(kind, dst, 61759))) {
				return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1)
			} else {
				return nil
			}
		case 60:
			return nil
		case 75:
			if alTruthy(xaBeX64ShPauseExitP(iv, i)) {
				return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1)
			} else {
				return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, alWrap((i + 1)), wl, seen, b1)
			}
		default:
			if (alEq(kind, alSym("slot")) || alEq(kind, alSym("groot"))) {
				tc := xaBeX64ShSlotTouch(ins, dst, alEq(kind, alSym("groot")))
				if alEq(tc, alSym("use")) {
					return nil
				} else if alEq(tc, alSym("kill")) {
					return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1)
				} else {
					return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, alWrap((i + 1)), wl, seen, b1)
				}
			} else {
				bit := alWrap(alShl(1, dst))
				u := xaBeX64LvStep(ins, 0, nil, nil, callArityM, 61759)
				a := xaBeX64LvStep(ins, 131071, nil, nil, callArityM, 61759)
				if (!((u & bit) == 0)) {
					return nil
				} else if ((a & bit) == 0) {
					return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1)
				} else {
					return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, alWrap((i + 1)), wl, seen, b1)
				}
			}
		}
	}
}

// True when every destination of `moves` is dead at instruction index `start`; slot destinations at or above `gc-lo`
// (the counted GC-root region) are walked as 'groot.
func xaBeX64ShMovesDeadP(moves any, iv any, n any, lblPos any, start any, callArityM any, gcLo any) any {
	if (moves == nil) {
		return true
	} else {
		mi := xaBeX64ShMovInfo(alHead(moves))
		k0 := alHead(mi)
		k := func() any { if (alEq(k0, alSym("slot")) && (nth(1, mi) >= gcLo)) { return alSym("groot") }; return k0 }()
		return alAnd(
			xaBeX64ShDeadP(iv, n, lblPos, k, nth(1, mi), callArityM, []any{start}, map[any]any{}, 96),
			func() any {
				return xaBeX64ShMovesDeadP(alTail(moves), iv, n, lblPos, start, callArityM, gcLo)
			},
		)
	}
}

// Lowest offset of the counted GC-root slot region `[rbp - 8 * (count + 1), rbp - 16]` of a framed function, read from
// its prologue `push rbp; mov rbp, rsp; push count`; fail-closed (every slot counted) when no such prologue is found or
// the count header `[rbp - 8]` is ever written.
func xaBeX64ShGcLo(iv any, n any) any {
	pidx := xaBeX64ShFindPush(iv, 0, func() any { if (n < 16) { return n }; return 16 }())
	if ((pidx < 0) ||
		(alWrap((pidx + 2)) >= n) ||
		(!(alTruthy(xaBeX64RtcIns3P(alVecRef(iv, alWrap((pidx + 1))), 1, 5, 4)))) ||
		(!(alHead(alVecRef(iv, alWrap((pidx + 2)))) == 20)) ||
		(!(numberp(nth(1, alVecRef(iv, alWrap((pidx + 2))))))) ||
		(nth(1, alVecRef(iv, alWrap((pidx + 2)))) < 0) ||
		alTruthy(xaBeX64ShHdrWrittenP(iv, alWrap((pidx + 3)), n))) {
		return -1000000000
	} else {
		return alWrap((-8 - alWrap((8 * nth(1, alVecRef(iv, alWrap((pidx + 2))))))))
	}
}

// Index of the first frame push `push rbp` in `iv` before index `lim`, or -1.
func xaBeX64ShFindPush(iv any, i any, lim any) any {
	if (i >= lim) {
		return -1
	} else if alTruthy(xaBeX64GsPushRbpP(alVecRef(iv, i))) {
		return i
	} else {
		return xaBeX64ShFindPush(iv, alWrap((i + 1)), lim)
	}
}

// True when some instruction from index `i` stores to (any byte of) the count header `[rbp - 8]`.
func xaBeX64ShHdrWrittenP(iv any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		ins := alVecRef(iv, i)
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case 3, 142, 39, 136, 144, 96, 115, 98, 151, 107, 122, 128:
			return alAnd((nth(1, ins) == 5), func() any { return xaBeX64ShOverlapP(nth(2, ins), 32, -8) })
		default:
			return nil
		}
	}()) {
		return true
	} else {
		return xaBeX64ShHdrWrittenP(iv, alWrap((i + 1)), n)
	}
}

// GPR read mask of a cmp/test flag setter (ops 10/13 read one register, 22/28 two), or -1 for any other op.
func xaBeX64ShFlagSrcMask(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 10, 13:
		return alWrap(alShl(1, nth(1, ins)))
	case 22, 28:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	default:
		return -1
	}
}

// Static branch prediction for hoisting: true when the `jcc cc` after flag setter `fs` is predicted taken. Against a
// constant (`cmp-ri`) or zero (`test r, r`), equality is predicted false (`ne` taken) and signed orderings taken; a
// tag/bit-mask test is predicted clean (`e` taken, `ne` not); sign/overflow traps are predicted clear. Register
// pair equality/ordering and unsigned range checks have no prior and are never hoisted.
func xaBeX64ShHotArmP(fs any, cc any) any {
	op := alHead(fs)
	zeroTest := ((op == 28) && (nth(1, fs) == nth(2, fs)))
	maskTest := ((op == 13) || ((op == 28) && (!alTruthy(zeroTest))))
	vsConst := alOr((op == 10), func() any { return zeroTest })
	k := xaBeX64ShCcClass(cc)
	if (k == 4) {
		return true
	} else if alTruthy(maskTest) {
		return (k == 1)
	} else if (!alTruthy(vsConst)) {
		return nil
	} else {
		return ((k == 2) || (k == 3))
	}
}

// Classify a condition-code string by its bytes: 1 `e`, 2 `ne`, 3 signed ordering (`g`/`ge`/`l`/`le`), 4 `ns`/`no`,
// 0 anything else.
func xaBeX64ShCcClass(cc any) any {
	n := alLen(cc)
	if (n == 1) {
		c0 := alAt(cc, 0)
		if (c0 == 101) {
			return 1
		} else if ((c0 == 103) || (c0 == 108)) {
			return 3
		} else {
			return 0
		}
	} else if (n == 2) {
		c0 := alAt(cc, 0)
		c1 := alAt(cc, 1)
		if ((c0 == 110) && (c1 == 101)) {
			return 2
		} else if (((c0 == 103) || (c0 == 108)) && (c1 == 101)) {
			return 3
		} else if ((c0 == 110) && ((c1 == 115) || (c1 == 111))) {
			return 4
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// GPR write mask of hoistable `moves`.
func xaBeX64ShMovesWmask(moves any, acc any) any {
	if (moves == nil) {
		return acc
	} else {
		mi := xaBeX64ShMovInfo(alHead(moves))
		return xaBeX64ShMovesWmask(
			alTail(moves),
			func() any { if alEq(alHead(mi), alSym("reg")) { return (acc | alWrap(alShl(1, nth(1, mi)))) }; return acc }(),
		)
	}
}

// Location keys (GPR ids 0..15 and negative slot offsets) that `moves` read or write, prepended onto `acc`.
func xaBeX64ShLocs(moves any, acc any) any {
	if (moves == nil) {
		return acc
	} else {
		mi := xaBeX64ShMovInfo(alHead(moves))
		a1 := alCons(nth(1, mi), acc)
		return xaBeX64ShLocs(
			alTail(moves),
			func() any { if (nth(2, mi) == nil) { return a1 }; return alCons(nth(2, mi), a1) }(),
		)
	}
}

// Map each local label to its instruction index.
// local
// !unique: m: !map
func xaBeX64ShLblPos(iv any, i any, n any, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		return xaBeX64ShLblPos(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if ((alHead(ins) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) { return alPut(m, nth(1, ins), i) }; return m }(),
		)
	}
}

// Map every label defined in `iv` from index `i` onward (both local labels and non-local intra-function labels such as
// switch `xjta_*` / `xjtd_*` blocks) so CFG walks never mistake an internal target for an external exit.
// local
// !unique: m: !map
func xaBeX64ShBodyLblPos(iv any, i any, n any, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		return xaBeX64ShBodyLblPos(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if (alHead(ins) == 0) { return alPut(m, nth(1, ins), i) }; return m }(),
		)
	}
}

// True when `iv` from index `i` contains `(140 "e" _)` (`sete`), the idiom that can seed fixnum-flag implications.
func xaBeX64ShHasSeteP(iv any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		ins := alVecRef(iv, i)
		return ((alHead(ins) == 140) && alEqual(nth(1, ins), "e"))
	}()) {
		return true
	} else {
		return xaBeX64ShHasSeteP(iv, alWrap((i + 1)), n)
	}
}

// True when any move in `moves` stores a register into a frame slot (`mov [rbp + off], r`): alien-ir-verify carries
// fixnum provenance ('fx) through every aligned rbp slot, counted GC root or raw area alike, and a reload restores
// it, so such a store must stay below the fixnum-proving `test r, 7`.
func xaBeX64ShMovesRegStoreP(moves any) any {
	if (moves == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(moves)
		return ((alHead(ins) == 3) && (nth(1, ins) == 5))
	}()) {
		return true
	} else {
		return xaBeX64ShMovesRegStoreP(alTail(moves))
	}
}

// True when any move in `moves` copies or stores a register (`mov-rr` / `mov-mr`): only those can read the witness
// register an implied `test f, f` guard proves, since a slot load or an immediate never reads a register.
func xaBeX64ShMovesReadRegP(moves any) any {
	if (moves == nil) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(alHead(moves))
		return ((op == 1) || (op == 3))
	}()) {
		return true
	} else {
		return xaBeX64ShMovesReadRegP(alTail(moves))
	}
}

// True when the straight-line code from index `i` back toward the block start definitely writes register `r` (a
// plain move, load, lea, cmov or ALU write) or calls out before reaching any `(141 f)` that could complete a `sete`
// idiom for flag `f`: alien-ir-verify kills an implication `(f . w)` on every write of `f` or `w` and on every call,
// so with `r` = `f`, or `r` = a would-be witness `w`, no implied proof through it reaches the following `test f, f`.
// A label, a transfer or `(141 f)` ends the scan with nil (an implication may reach the test).
func xaBeX64ShRegKilledP(iv any, i any, r any, f any) any {
	if (i < 0) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alHead(ins)
		if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 21) || (op == 60)) {
			return nil
		} else if (op == 141) {
			if (nth(1, ins) == f) {
				return nil
			} else {
				return xaBeX64ShRegKilledP(iv, alWrap((i - 1)), r, f)
			}
		} else if ((op == 9) || (op == 59)) {
			return true
		} else if ((op == 76) && (nth(2, ins) == r)) {
			return true
		} else if (((op == 1) ||
				(op == 2) ||
				(op == 4) ||
				(op == 14) ||
				(op == 11) ||
				(op == 12) ||
				(op == 23) ||
				(op == 24) ||
				(op == 25) ||
				(op == 26) ||
				(op == 27) ||
				(op == 31) ||
				(op == 32) ||
				(op == 33) ||
				(op == 34) ||
				(op == 35) ||
				(op == 36) ||
				(op == 37)) &&
			(nth(1, ins) == r)) {
			return true
		} else {
			return xaBeX64ShRegKilledP(iv, alWrap((i - 1)), r, f)
		}
	}
}

// True when every register a `mov-rr` / `mov-mr` in `moves` reads is killed before the flag test at `fi`
// (xa-be-x64-sh-reg-killed-p), so none of them can be the witness of an implied proof on flag `f`.
func xaBeX64ShSrcsKilledP(moves any, iv any, fi any, f any) any {
	if (moves == nil) {
		return true
	} else if alTruthy(func() any {
		ins := alHead(moves)
		op := alHead(ins)
		return (((op == 1) || (op == 3)) &&
			(!(alTruthy(xaBeX64ShRegKilledP(
				iv,
				alWrap((fi - 1)),
				func() any { if (op == 1) { return nth(2, ins) }; return nth(3, ins) }(),
				f,
			)))))
	}()) {
		return nil
	} else {
		return xaBeX64ShSrcsKilledP(alTail(moves), iv, fi, f)
	}
}

// True when inserting `moves` before flag setter `iv[fi]` would split a multi-instruction fixnum guard (`or + test 7`,
// `mov-rm + test 7`, `and 7 + test/cmp 0`), move a register store above a fixnum-proving `test r, 7`, or move a
// register copy/store above the `test f, f; jne` of a function holding the `sete` idiom when an implied fixnum proof
// may reach it through a register the move reads: only the `ne` edge carries one (alien-ir-verify
// xav-impl-guard-edge; `je` is never a hot arm of `test f, f`), and none survives an in-block write of `f` or of the
// witness (xa-be-x64-sh-reg-killed-p).
func xaBeX64ShGuardHazardP(iv any, fi any, moves any, hasSeteP any) any {
	fs := alVecRef(iv, fi)
	op := alHead(fs)
	prev := func() any { if (fi > 0) { return alVecRef(iv, alWrap((fi - 1))) }; return nil }()
	pop := func() any { if (prev == nil) { return -1 }; return alHead(prev) }()
	if ((op == 13) && alEqual(nth(2, fs), 7)) {
		return alOr(
			((pop == 25) && (nth(1, prev) == nth(1, fs))),
			func() any {
				return alOr(
					((pop == 2) && (nth(1, prev) == nth(1, fs)) && (nth(2, prev) == 5)),
					func() any {
						return xaBeX64ShMovesRegStoreP(moves)
					},
				)
			},
		)
	} else if (((op == 28) && (nth(1, fs) == nth(2, fs))) || ((op == 10) && alEqual(nth(2, fs), 0))) {
		return alOr(
			((pop == 31) && (nth(1, prev) == nth(1, fs)) && alEqual(nth(2, prev), 7)),
			func() any {
				return alAnd(
					hasSeteP,
					func() any {
						return alAnd(
							(op == 28),
							func() any {
								return alAnd(
									alEqual(nth(1, alVecRef(iv, alWrap((fi + 1)))), "ne"),
									func() any {
										return alAnd(
											xaBeX64ShMovesReadRegP(moves),
											func() any {
												return ((!(alTruthy(xaBeX64ShRegKilledP(iv, alWrap((fi - 1)), nth(1, fs), nth(1, fs))))) &&
													(!(alTruthy(xaBeX64ShSrcsKilledP(moves, iv, fi, nth(1, fs))))))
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

// Index of the first local label after the entry label (the end of the straight-line entry prefix), or `n`.
func xaBeX64ShFirstLbl(iv any, i any, n any) any {
	if (i >= n) {
		return n
	} else if ((alHead(alVecRef(iv, i)) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, alVecRef(iv, i))))) {
		return i
	} else {
		return xaBeX64ShFirstLbl(iv, alWrap((i + 1)), n)
	}
}

// Collect rewrites `(list flag-idx jcc-idx moves lt)` for every `cmp/test; (5 cc Ls)` past the entry prefix whose
// stub moves leave the flag setter's inputs intact, preserve fixnum-guard R1 patterns, and are dead on fall-through.
// A candidate touching a location an earlier accepted candidate touches is skipped, so rewrites stay independent.
func xaBeX64ShCollect(iv any, i any, n any, lblPos any, callArityM any, safeMin any, gcLo any, hasSeteP any, touched any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(iv, i)
		if ((alHead(ins) == 5) && alTruthy(xaBeX64PeepLocalLblP(nth(2, ins)))) {
			fs := alVecRef(iv, alWrap((i - 1)))
			fm := func() any { if alTruthy(xaBeX64ShHotArmP(fs, nth(1, ins))) { return xaBeX64ShFlagSrcMask(fs) }; return -1 }()
			si := func() any { if (fm < 0) { return nil }; return alGet(lblPos, nth(2, ins)) }()
			sb := func() any { if (si == nil) { return nil }; return xaBeX64ShStub(iv, alWrap((si + 1)), n, 0, nil) }()
			ks := func() any { if (sb == nil) { return nil }; return xaBeX64ShLocs(alHead(sb), nil) }()
			if ((!(sb == nil)) &&
				(!(alEqual(alTail(sb), nth(2, ins)))) &&
				(!(alGet(lblPos, alTail(sb)) == nil)) &&
				((fm & xaBeX64ShMovesWmask(alHead(sb), 0)) == 0) &&
				alTruthy(xaBeX64ShMovesSafeP(alHead(sb), safeMin)) &&
				(!(alTruthy(xaBeX64ShGuardHazardP(iv, alWrap((i - 1)), alHead(sb), hasSeteP)))) &&
				(!(alTruthy(xaAirSroaAnyInP(ks, touched)))) &&
				alTruthy(xaBeX64ShMovesDeadP(alHead(sb), iv, n, lblPos, alWrap((i + 1)), callArityM, gcLo))) {
				return xaBeX64ShCollect(
					iv,
					alWrap((i + 1)),
					n,
					lblPos,
					callArityM,
					safeMin,
					gcLo,
					hasSeteP,
					xaObjX64StrSet(ks, touched),
					alCons([]any{alWrap((i - 1)), i, alHead(sb), alTail(sb)}, acc),
				)
			} else {
				return xaBeX64ShCollect(
					iv,
					alWrap((i + 1)),
					n,
					lblPos,
					callArityM,
					safeMin,
					gcLo,
					hasSeteP,
					touched,
					acc,
				)
			}
		} else {
			return xaBeX64ShCollect(
				iv,
				alWrap((i + 1)),
				n,
				lblPos,
				callArityM,
				safeMin,
				gcLo,
				hasSeteP,
				touched,
				acc,
			)
		}
	}
}

// Rebuild the IR inserting each candidate's moves before its flag setter (`ins-m`) and retargeting its branch (`tgt-m`).
func xaBeX64ShApply(iv any, i any, n any, insM any, tgtM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(iv, i)
		pre := alGet(insM, i)
		acc1 := func() any { if (pre == nil) { return acc }; return xaRevPrepend(pre, acc) }()
		nt := alGet(tgtM, i)
		return xaBeX64ShApply(
			iv,
			alWrap((i + 1)),
			n,
			insM,
			tgtM,
			alCons(func() any { if (nt == nil) { return ins }; return []any{5, nth(1, ins), nt} }(), acc1),
		)
	}
}

// Index candidate rewrites as `(cons flag-idx -> moves, jcc-idx -> lt)` maps.
func xaBeX64ShMaps(cands any, insM any, tgtM any) any {
	if (cands == nil) {
		return alCons(insM, tgtM)
	} else {
		c := alHead(cands)
		return xaBeX64ShMaps(
			alTail(cands),
			alPut(insM, nth(0, c), nth(2, c)),
			alPut(tgtM, nth(1, c), nth(3, c)),
		)
	}
}

// True when every slot destination among `moves` lies at or above `safe-min` (slots below it may be aliased).
func xaBeX64ShMovesSafeP(moves any, safeMin any) any {
	if (moves == nil) {
		return true
	} else if alTruthy(func() any {
		mi := xaBeX64ShMovInfo(alHead(moves))
		return (alEq(alHead(mi), alSym("slot")) && (nth(1, mi) < safeMin))
	}()) {
		return nil
	} else {
		return xaBeX64ShMovesSafeP(alTail(moves), safeMin)
	}
}

// True when the stub starting after a label at `xs` is 1..2 hoistable moves then a jump to a local label.
func xaBeX64ShStubListP(xs any, k any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 7) {
		return alAnd((k > 0), func() any { return xaBeX64PeepLocalLblP(nth(1, alHead(xs))) })
	} else if (k >= 2) {
		return nil
	} else if (xaBeX64ShMovInfo(alHead(xs)) == nil) {
		return nil
	} else {
		return xaBeX64ShStubListP(alTail(xs), alWrap((k + 1)))
	}
}

// Branch-site edge-stub hoisting over one function's IR; declined when the frame pointer escapes (`l.fp.get`), when
// the function exits an arena or installs a catch handler, and for slot stores below `safe-min` (alloca region).
func xaBeX64StubHoist(ir any, hasFpGetP any, callArityM any, safeMin any) any {
	if ((ir == nil) || alTruthy(hasFpGetP)) {
		return ir
	} else {
		pf := xaBeX64SteadyPrescan(ir, nil, nil, nil, 0)
		if (((pf & 1) == 1) && ((pf & 4) == 0)) {
			return xaBeX64StubHoistRun(ir, callArityM, safeMin)
		} else {
			return ir
		}
	}
}

// Stub-hoisting machinery for a function whose prechecks passed: label map, candidate collection, rewrite and
// join-reload forwarding.
func xaBeX64StubHoistRun(ir any, callArityM any, safeMin any) any {
	if (ir == nil) {
		return ir
	} else {
		iv := xaAirListToVec(ir)
		n := alLen(iv)
		body0 := xaBeX64GsSkipLbls(iv, 0, n)
		lblPos := xaBeX64ShBodyLblPos(iv, body0, n, map[any]any{})
		start := xaBeX64ShFirstLbl(iv, 1, n)
		cands := func() any {
			if (start >= n) {
				return nil
			} else {
				return xaBeX64ShCollect(
					iv,
					alWrap((start + 1)),
					n,
					lblPos,
					callArityM,
					safeMin,
					xaBeX64ShGcLo(iv, n),
					xaBeX64ShHasSeteP(iv, body0, n),
					map[any]any{},
					nil,
				)
			}
		}()
		if (cands == nil) {
			return ir
		} else {
			ms := xaBeX64ShMaps(cands, map[any]any{}, map[any]any{})
			return xaBeX64JoinReloadFwd(xaBeX64ShApply(iv, 0, n, alHead(ms), alTail(ms), nil))
		}
	}
}

// The register `r` with `[rbp + off] == r` guaranteed on the edge leaving index `j` (a store at `j`, or a store at
// `j - 1` followed by a register-only cmp/test at `j`), or nil.
func xaBeX64JrfFact(iv any, j any, off any) any {
	if (j < 0) {
		return nil
	} else {
		ins := alVecRef(iv, j)
		if ((alHead(ins) == 3) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
			return nth(3, ins)
		} else if ((xaBeX64ShFlagSrcMask(ins) >= 0) && (j > 0)) {
			p := alVecRef(iv, alWrap((j - 1)))
			if ((alHead(p) == 3) && (nth(1, p) == 5) && (nth(2, p) == off)) {
				return nth(3, p)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Collect, per local label, the list of predecessor facts for jumps (`r`, or 'bad), and mark labels whose address
// escapes (RIP-relative use or data reference) as 'bad.
// local
// !unique: m: !map
func xaBeX64JrfPreds(iv any, i any, n any, lblPos any, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alHead(ins)
		l := func() any {
			if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) {
				return nth(2, ins)
			} else if ((op == 7) || (op == 8) || (op == 17) || (op == 47)) {
				return nth(1, ins)
			} else {
				return nil
			}
		}()
		if ((l == nil) || (!(alHas(lblPos, l)))) {
			return xaBeX64JrfPreds(iv, alWrap((i + 1)), n, lblPos, m)
		} else {
			tgt := alGet(lblPos, l)
			first := xaBeX64GsSkipLbls(iv, tgt, n)
			ld := func() any { if (first < n) { return alVecRef(iv, first) }; return nil }()
			off := func() any { if (pairp(ld) && (alHead(ld) == 2) && (nth(2, ld) == 5)) { return nth(3, ld) }; return nil }()
			f := func() any {
				if (off == nil) {
					return alSym("bad")
				} else if ((op == 5) || (op == 6) || (op == 7) || (op == 8)) {
					return xaBeX64JrfFact(iv, alWrap((i - 1)), off)
				} else {
					return alSym("bad")
				}
			}()
			old := alGet(m, l)
			return xaBeX64JrfPreds(
				iv,
				alWrap((i + 1)),
				n,
				lblPos,
				alPut(m, l, alCons(func() any { if (f == nil) { return alSym("bad") }; return f }(), func() any { if (old == nil) { return nil }; return old }())),
			)
		}
	}
}

// True when every element of `fs` is the register `r`.
func xaBeX64JrfAllP(fs any, r any) any {
	if (fs == nil) {
		return true
	} else if alEqual(alHead(fs), r) {
		return xaBeX64JrfAllP(alTail(fs), r)
	} else {
		return nil
	}
}

// Rewrite pass: for each label run starting a reload `(2 d 5 off)`, forward the agreed register when the fall-through
// predecessor (if any) and every jump predecessor store the same register to the slot.
func xaBeX64JrfRw(iv any, i any, n any, pm any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(iv, i)
		if ((alHead(ins) == 2) &&
			(nth(2, ins) == 5) &&
			(i > 0) &&
			(alHead(alVecRef(iv, alWrap((i - 1)))) == 0)) {
			ls := xaBeX64JrfRunLbls(iv, alWrap((i - 1)), nil)
			lstart := alWrap((i - xaListLen(ls)))
			prev := func() any { if (lstart > 0) { return alVecRef(iv, alWrap((lstart - 1))) }; return nil }()
			falls := (pairp(prev) && (!alTruthy(xaBeX64JrfTermP(prev))))
			ff := func() any { if alTruthy(falls) { return xaBeX64JrfFact(iv, alWrap((lstart - 1)), nth(3, ins)) }; return nil }()
			jf := xaBeX64JrfLabelFacts(ls, pm, nil)
			r := func() any {
				if alEq(jf, alSym("bad")) {
					return nil
				} else if alTruthy(falls) {
					return ff
				} else if pairp(jf) {
					return alHead(jf)
				} else {
					return nil
				}
			}()
			if ((!(r == nil)) &&
				(!(alEq(jf, alSym("bad")))) &&
				alTruthy(xaBeX64JrfAllP(jf, r)) &&
				(!(r == 4)) &&
				(!(r == 5)) &&
				(!(r == 11))) {
				return xaBeX64JrfRw(
					iv,
					alWrap((i + 1)),
					n,
					pm,
					func() any { if (r == nth(1, ins)) { return acc }; return alCons([]any{1, nth(1, ins), r}, acc) }(),
				)
			} else {
				return xaBeX64JrfRw(iv, alWrap((i + 1)), n, pm, alCons(ins, acc))
			}
		} else {
			return xaBeX64JrfRw(iv, alWrap((i + 1)), n, pm, alCons(ins, acc))
		}
	}
}

// Labels of the run of consecutive label instructions ending at index `j` (scanning backwards).
func xaBeX64JrfRunLbls(iv any, j any, acc any) any {
	if ((j >= 0) && (alHead(alVecRef(iv, j)) == 0)) {
		return xaBeX64JrfRunLbls(iv, alWrap((j - 1)), alCons(nth(1, alVecRef(iv, j)), acc))
	} else {
		return acc
	}
}

// True when `ins` never falls through (unconditional jump, return or indirect jump). A `pause` is treated as
// falling through, which only forgoes forwarding after an unreachable trap tail.
func xaBeX64JrfTermP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 7, 8, 21, 60:
		return true
	default:
		return nil
	}
}

// Concatenate the jump-predecessor facts of labels `ls`; 'bad when any label is non-local or has a bad fact.
func xaBeX64JrfLabelFacts(ls any, pm any, acc any) any {
	if (ls == nil) {
		return acc
	} else if (!alTruthy(xaBeX64PeepLocalLblP(alHead(ls)))) {
		return alSym("bad")
	} else {
		fs := alGet(pm, alHead(ls))
		if alTruthy(xaBeX64JrfAnyBadP(fs)) {
			return alSym("bad")
		} else {
			return xaBeX64JrfLabelFacts(alTail(ls), pm, xaAppendFast(fs, acc))
		}
	}
}

// True when the fact list `fs` contains 'bad.
func xaBeX64JrfAnyBadP(fs any) any {
	if (fs == nil) {
		return nil
	} else if alEq(alHead(fs), alSym("bad")) {
		return true
	} else {
		return xaBeX64JrfAnyBadP(alTail(fs))
	}
}

// Join-reload forwarding over a function's IR.
func xaBeX64JoinReloadFwd(ir any) any {
	iv := xaAirListToVec(ir)
	n := alLen(iv)
	lblPos := xaBeX64ShLblPos(iv, 0, n, map[any]any{})
	pm := xaBeX64JrfPreds(iv, 0, n, lblPos, map[any]any{})
	return xaBeX64JrfRw(iv, 0, n, pm, nil)
}

// True when `ins` is the 3-field instruction `(op a b)` over fixnum operands (no generic list equality).
func xaBeX64RtcIns3P(ins any, op any, a any, b any) any {
	return ((alHead(ins) == op) && (nth(1, ins) == a) && (nth(2, ins) == b))
}

// True for the MV-marker clear `mov qword gs:[224], 0`.
func xaBeX64RtcMvClearP(ins any) any {
	return ((alHead(ins) == 150) && (nth(1, ins) == 224) && alEqual(nth(2, ins), 0))
}

// Return the epilogue instructions starting `xs` (callee-saved restores from rbp slots, `mov rsp, rbp; pop rbp`)
// when they end in `ret`, as `(cons epi-list rest-after-ret)`, else nil.
func xaBeX64RtcEpi(xs any, k any, acc any) any {
	if (xs == nil) {
		return nil
	} else if ((k < 5) &&
		(alHead(alHead(xs)) == 2) &&
		(nth(2, alHead(xs)) == 5) &&
		(nth(3, alHead(xs)) < 0) &&
		alTruthy(func() any {
			r := nth(1, alHead(xs))
			return ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15))
		}())) {
		return xaBeX64RtcEpi(alTail(xs), alWrap((k + 1)), alCons(alHead(xs), acc))
	} else if (alTruthy(xaBeX64RtcIns3P(alHead(xs), 1, 4, 5)) &&
		pairp(alTail(xs)) &&
		(alHead(nth(1, xs)) == 19) &&
		(nth(1, nth(1, xs)) == 5) &&
		pairp(alTail(alTail(xs))) &&
		(alHead(nth(2, xs)) == 21)) {
		return alCons(reverse(alCons([]any{19, 5}, alCons([]any{1, 4, 5}, acc))), alTail(alTail(alTail(xs))))
	} else {
		return nil
	}
}

// One combined list scan deciding the steady-state peephole passes for a function, returned as a bit mask:
// 1 a stub-hoisting candidate (a predicted-taken `cmp/test; jcc` targets a hoistable stub), 2 a convertible runtime
// call-then-return, 4 an arena call or catch-frame push (stub hoisting declined), 8 a frame-address escape (rbp-based
// `lea`) or catch-frame push (tail-call conversion declined).
func xaBeX64SteadyPrescan(xs any, prev any, stubs any, jccs any, flags any) any {
	if (xs == nil) {
		if (pairp(jccs) &&
			pairp(stubs) &&
			alTruthy(xaAirSroaAnyInP(jccs, xaObjX64StrSet(stubs, map[any]any{})))) {
			return (flags | 1)
		} else {
			return flags
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			return xaBeX64SteadyPrescan(
				alTail(xs),
				ins,
				func() any { if (alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) && alTruthy(xaBeX64ShStubListP(alTail(xs), 0))) { return alCons(nth(1, ins), stubs) }; return stubs }(),
				jccs,
				flags,
			)
		} else if (op == 5) {
			return xaBeX64SteadyPrescan(
				alTail(xs),
				ins,
				stubs,
				func() any {
					if (pairp(prev) &&
						(xaBeX64ShFlagSrcMask(prev) >= 0) &&
						alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))) &&
						alTruthy(xaBeX64ShHotArmP(prev, nth(1, ins)))) {
						return alCons(nth(2, ins), jccs)
					} else {
						return jccs
					}
				}(),
				flags,
			)
		} else if (op == 9) {
			tgt := nth(1, ins)
			f1 := func() any { if ((!stringp(tgt)) || (!(stringFind(tgt, "arena", 0) < 0))) { return (flags | 4) }; return flags }()
			f2 := func() any {
				if (((f1 & 2) == 0) &&
					alTruthy(xaBeX64TcoRtOkP(tgt)) &&
					(!(xaBeX64RtcEpi(
						func() any { if (pairp(alTail(xs)) && alTruthy(xaBeX64RtcMvClearP(nth(1, xs)))) { return alTail(alTail(xs)) }; return alTail(xs) }(),
						0,
						nil,
					) == nil))) {
					return (f1 | 2)
				} else {
					return f1
				}
			}()
			return xaBeX64SteadyPrescan(alTail(xs), ins, stubs, jccs, f2)
		} else if ((op == 71) && (nth(1, ins) == 208)) {
			return xaBeX64SteadyPrescan(alTail(xs), ins, stubs, jccs, (flags | 12))
		} else if alTruthy(xaBeX64ShRbpEscapeP(ins)) {
			return xaBeX64SteadyPrescan(alTail(xs), ins, stubs, jccs, (flags | 12))
		} else {
			return xaBeX64SteadyPrescan(alTail(xs), ins, stubs, jccs, flags)
		}
	}
}

// True when `ins` lets the frame address escape: an rbp-based `lea` (base or SIB index), a register copy of rbp other
// than the teardown `mov rsp, rbp`, or rbp stored to memory or thread context.
func xaBeX64ShRbpEscapeP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 14:
		return (nth(2, ins) == 5)
	case 148:
		return ((nth(2, ins) == 5) || (nth(3, ins) == 5))
	case 1:
		return ((nth(2, ins) == 5) && (!(nth(1, ins) == 4)))
	case 3, 39, 41, 43, 45, 188, 190, 248, 72, 73, 74, 76, 136, 144, 145:
		return (nth(3, ins) == 5)
	case 17, 56, 71, 79:
		return (nth(2, ins) == 5)
	default:
		return nil
	}
}

// Run the steady-state peephole passes a prescan mask selected: stub hoisting (with join-reload forwarding), then
// the runtime tail-call conversion. Declined wholesale when the frame pointer escapes (`l.fp.get`) and in sandbox or
// module-less builds.
func xaBeX64SteadyPeep(ir any, fr any, hasFpGetP any, callArityM any, safeMin any, cmodOut any) any {
	if ((ir == nil) || alTruthy(hasFpGetP) || (cmodOut == nil) || alTruthy(xaCmodSandboxP(cmodOut))) {
		return ir
	} else {
		pf := xaBeX64SteadyPrescan(ir, nil, nil, nil, 0)
		ir1 := func() any { if (((pf & 1) == 1) && ((pf & 4) == 0)) { return xaBeX64StubHoistRun(ir, callArityM, safeMin) }; return ir }()
		if (((pf & 2) == 2) &&
			((pf & 8) == 0) &&
			(!(xaBeX64FrAllocaBase(fr) < 0)) &&
			alTruthy(xaBeX64RtTailcallAnyP(ir1))) {
			return xaBeX64RtTailcall(ir1, nil)
		} else {
			return ir1
		}
	}
}

// Runtime helpers `xa-be-x64-rt-tailcall` may tail-jump to: single-value allocators whose only failure, out of
// memory, is a fatal exit (shared with AArch64 TCO). Raising helpers (`rt_b_vec_ref`, `rt_add2`, ...)
// stay calls so runtime backtraces preserve the calling frame.
func xaBeX64TcoRtOkP(lbl any) any {
	return (stringp(lbl) &&
		(alEqual(lbl, "rt_alloc") || alEqual(lbl, "rt_alloc_slow") || alEqual(lbl, "rt_b_cons")))
}

// True when `xa-be-x64-rt-tailcall` would rewrite some call of `xs` (its first rewrite site is the first position
// passing the same test), so a list without one is kept as is.
func xaBeX64RtTailcallAnyP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		return alAnd(
			(alHead(ins) == 9),
			func() any {
				return alAnd(
					xaBeX64TcoRtOkP(nth(1, ins)),
					func() any {
						return func() any {
							r1 := func() any { if (pairp(alTail(xs)) && alTruthy(xaBeX64RtcMvClearP(nth(1, xs)))) { return alTail(alTail(xs)) }; return alTail(xs) }()
							return (!(xaBeX64RtcEpi(r1, 0, nil) == nil))
						}()
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaBeX64RtTailcallAnyP(alTail(xs))
	}
}

// Rewrite every eligible runtime call-then-return into a tail jump.
func xaBeX64RtTailcall(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 9) && alTruthy(xaBeX64TcoRtOkP(nth(1, ins)))) {
			r1 := func() any { if (pairp(alTail(xs)) && alTruthy(xaBeX64RtcMvClearP(nth(1, xs)))) { return alTail(alTail(xs)) }; return alTail(xs) }()
			ep := xaBeX64RtcEpi(r1, 0, nil)
			if (ep == nil) {
				return xaBeX64RtTailcall(alTail(xs), alCons(ins, acc))
			} else {
				return xaBeX64RtTailcall(alTail(ep), alCons([]any{7, nth(1, ins)}, xaRevPrepend(alHead(ep), acc)))
			}
		} else {
			return xaBeX64RtTailcall(alTail(xs), alCons(ins, acc))
		}
	}
}

// True when `ins` may grow the stack: a call, push, push-imm, `sub rsp`, `add rsp` with a negative or unknown
// immediate, or any other instruction writing rsp (fail closed).
func xaBeX64GsGrowP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 9, 59, 18, 20:
		return true
	case 12:
		return (nth(1, ins) == 4)
	case 11:
		return ((nth(1, ins) == 4) && (!(numberp(nth(2, ins)) && (nth(2, ins) >= 0))))
	case 72, 73:
		return (nth(3, ins) == 4)
	case 76, 140, 145:
		return (nth(2, ins) == 4)
	case 1, 2, 4, 14, 15, 16, 19, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 187, 245, 246, 247, 56, 57, 58, 61, 62, 67, 69, 70, 77, 78, 189, 80, 84, 93, 120, 132, 135, 137, 183, 138, 207, 139, 141, 143, 148, 163, 177, 260, 261, 266, 271, 272:
		return (nth(1, ins) == 4)
	default:
		return nil
	}
}

// Worklist walk over instruction indices reachable from the entry without crossing a frame push `(18 5)`: true when
// none of them grows the stack and every transfer is understood (body labels, external error/tail exits, returns).
// local
// !unique: seen: !map
func xaBeX64GsReachOkP(iv any, n any, lblPos any, wl any, seen map[any]any, budget any) any {
	if (wl == nil) {
		return true
	} else if alHas(seen, alHead(wl)) {
		return xaBeX64GsReachOkP(iv, n, lblPos, alTail(wl), seen, budget)
	} else {
		return xaBeX64GsReachWalk(
			iv,
			n,
			lblPos,
			xaBeX64ShPathBody(iv, n, alHead(wl)),
			alTail(wl),
			alPut(seen, alHead(wl), true),
			budget,
		)
	}
}

// Straight-line part of `xa-be-x64-gs-reach-ok-p` from index `i`; a label already covered ends the path.
// local
// !unique: seen: !map
func xaBeX64GsReachWalk(iv any, n any, lblPos any, i any, wl any, seen map[any]any, budget any) any {
	if ((budget <= 0) || (i >= n)) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alHead(ins)
		b1 := alWrap((budget - 1))
		if (op == 0) {
			if alHas(seen, i) {
				return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1)
			} else {
				return xaBeX64GsReachWalk(iv, n, lblPos, alWrap((i + 1)), wl, alPut(seen, i, true), b1)
			}
		} else if alTruthy(xaBeX64GsPushRbpP(ins)) {
			return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1)
		} else if alTruthy(xaBeX64GsGrowP(ins)) {
			return nil
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			ti := alGet(lblPos, tgt)
			if (!(ti == nil)) {
				return xaBeX64GsReachWalk(iv, n, lblPos, alWrap((i + 1)), alCons(ti, wl), seen, b1)
			} else if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return nil
			} else {
				return xaBeX64GsReachWalk(iv, n, lblPos, alWrap((i + 1)), wl, seen, b1)
			}
		} else if ((op == 7) || (op == 8)) {
			tgt := nth(1, ins)
			ti := alGet(lblPos, tgt)
			if (!(ti == nil)) {
				return xaBeX64GsReachOkP(iv, n, lblPos, alCons(ti, wl), seen, b1)
			} else if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return nil
			} else {
				return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1)
			}
		} else if ((op == 21) || ((op == 75) && alTruthy(xaBeX64ShPauseExitP(iv, i)))) {
			return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1)
		} else if (op == 60) {
			return nil
		} else {
			return xaBeX64GsReachWalk(iv, n, lblPos, alWrap((i + 1)), wl, seen, b1)
		}
	}
}

// Collect the indices of every frame push `(18 5)` in `iv`, requiring each to be followed by `mov rbp, rsp`;
// returns -1 on a malformed frame push.
func xaBeX64GsPushes(iv any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else if alTruthy(xaBeX64GsPushRbpP(alVecRef(iv, i))) {
		if ((alWrap((i + 1)) < n) && alTruthy(xaBeX64RtcIns3P(alVecRef(iv, alWrap((i + 1))), 1, 5, 4))) {
			return xaBeX64GsPushes(iv, alWrap((i + 1)), n, alCons(i, acc))
		} else {
			return -1
		}
	} else {
		return xaBeX64GsPushes(iv, alWrap((i + 1)), n, acc)
	}
}

// True when the flags register is dead at index `i`: every forward path rewrites RFLAGS before a conditional
// branch, cmov, setcc or carry use reads them (bounded; unknown transfers fail closed).
// local
// !unique: seen: !map
func xaBeX64GsFlagsDeadP(iv any, n any, lblPos any, wl any, seen map[any]any, budget any) any {
	if (wl == nil) {
		return true
	} else if alHas(seen, alHead(wl)) {
		return xaBeX64GsFlagsDeadP(iv, n, lblPos, alTail(wl), seen, budget)
	} else {
		return xaBeX64GsFlagsWalk(
			iv,
			n,
			lblPos,
			xaBeX64ShPathBody(iv, n, alHead(wl)),
			alTail(wl),
			alPut(seen, alHead(wl), true),
			budget,
		)
	}
}

// Straight-line part of `xa-be-x64-gs-flags-dead-p` from index `i`; a label already covered ends the path.
// local
// !unique: seen: !map
func xaBeX64GsFlagsWalk(iv any, n any, lblPos any, i any, wl any, seen map[any]any, budget any) any {
	if ((budget <= 0) || (i >= n)) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := alHead(ins)
		b1 := alWrap((budget - 1))
		if (op == 0) {
			if alHas(seen, i) {
				return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1)
			} else {
				return xaBeX64GsFlagsWalk(iv, n, lblPos, alWrap((i + 1)), wl, alPut(seen, i, true), b1)
			}
		} else if ((op == 51) || (op == 191) || (op == 267)) {
			return xaBeX64GsFlagsWalk(iv, n, lblPos, alWrap((i + 1)), wl, seen, b1)
		} else if ((op == 5) || (op == 6) || (op == 60)) {
			return nil
		} else if ((op == 7) || (op == 8)) {
			tgt := nth(1, ins)
			ti := alGet(lblPos, tgt)
			if (!(ti == nil)) {
				return xaBeX64GsFlagsDeadP(iv, n, lblPos, alCons(ti, wl), seen, b1)
			} else if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return nil
			} else {
				return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1)
			}
		} else if ((op == 21) || ((op == 75) && alTruthy(xaBeX64ShPauseExitP(iv, i)))) {
			return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1)
		} else {
			u := xaBeX64LvStep(ins, 0, nil, nil, nil, 61759)
			a := xaBeX64LvStep(ins, 131071, nil, nil, nil, 61759)
			if (!((u & 65536) == 0)) {
				return nil
			} else if ((a & 65536) == 0) {
				return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1)
			} else {
				return xaBeX64GsFlagsWalk(iv, n, lblPos, alWrap((i + 1)), wl, seen, b1)
			}
		}
	}
}

// True when r11 and RFLAGS are dead at every frame-push index in `ps`.
func xaBeX64GsClobberOkP(ps any, iv any, n any, lblPos any) any {
	if (ps == nil) {
		return true
	} else {
		lc := xaBeX64GsLocalClobber(iv, alHead(ps), n, nil, nil, 24)
		if alEq(lc, alSym("live")) {
			return nil
		} else if ((!(alEq(lc, alSym("dead")))) &&
			(!(alTruthy(xaBeX64ShDeadP(iv, n, lblPos, alSym("reg"), 11, nil, []any{alHead(ps)}, map[any]any{}, 512))))) {
			return nil
		} else if ((!(alEq(lc, alSym("dead")))) &&
			(!(alTruthy(xaBeX64GsFlagsDeadP(iv, n, lblPos, []any{alHead(ps)}, map[any]any{}, 512))))) {
			return nil
		} else {
			return xaBeX64GsClobberOkP(alTail(ps), iv, n, lblPos)
		}
	}
}

// Straight-line r11/RFLAGS check from frame push index `i`: 'dead once both are written before any read, 'live on a
// read first, 'unknown at control flow, a label or after `k` instructions (the caller then runs the CFG walks).
func xaBeX64GsLocalClobber(iv any, i any, n any, r11Done any, flDone any, k any) any {
	if ((i >= n) || (k <= 0)) {
		return alSym("unknown")
	} else {
		ins := alVecRef(iv, i)
		op := alHead(ins)
		if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 0, 5, 6, 7, 8, 21, 51, 191, 267, 60, 75:
				return true
			default:
				return nil
			}
		}()) {
			return alSym("unknown")
		} else {
			u := xaBeX64LvStep(ins, 0, nil, nil, nil, 61759)
			a := xaBeX64LvStep(ins, 131071, nil, nil, nil, 61759)
			if ((!alTruthy(r11Done)) && (!((u & 2048) == 0))) {
				return alSym("live")
			} else if ((!alTruthy(flDone)) && (!((u & 65536) == 0))) {
				return alSym("live")
			} else {
				r1 := alOr(r11Done, func() any { return ((a & 2048) == 0) })
				f1 := alOr(flDone, func() any { return ((a & 65536) == 0) })
				if (alTruthy(r1) && alTruthy(f1)) {
					return alSym("dead")
				} else {
					return xaBeX64GsLocalClobber(iv, alWrap((i + 1)), n, r1, f1, alWrap((k - 1)))
				}
			}
		}
	}
}

// Rebuild `iv` from index `i` (dropping the entry guard at `g0 .. g0 + 2`) with the fast guard before each frame push.
func xaBeX64GsRebuild(iv any, i any, n any, g0 any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else if ((i >= g0) && (i < alWrap((g0 + 3)))) {
		return xaBeX64GsRebuild(iv, alWrap((i + 1)), n, g0, acc)
	} else if alTruthy(xaBeX64GsPushRbpP(alVecRef(iv, i))) {
		return xaBeX64GsRebuild(
			iv,
			alWrap((i + 1)),
			n,
			g0,
			alCons(alVecRef(iv, i), alCons([]any{5, "be", "rt_sb_stack_err"}, alCons([]any{22, 4, 11}, alCons([]any{70, 11, 504}, acc)))),
		)
	} else {
		return xaBeX64GsRebuild(iv, alWrap((i + 1)), n, g0, alCons(alVecRef(iv, i), acc))
	}
}

// Cheap list precheck for guard sinking: the entry labels are followed by the fast guard, something other than the
// frame push comes next, and some frame push exists later.
func xaBeX64GsPrecheck(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 0) {
		return xaBeX64GsPrecheck(alTail(xs))
	} else {
		return alAnd(
			pairp(alTail(xs)),
			func() any {
				return alAnd(
					pairp(alTail(alTail(xs))),
					func() any {
						return alAnd(
							pairp(alTail(alTail(alTail(xs)))),
							func() any {
								return alAnd(
									xaBeX64GsFastGuardP(alHead(xs), nth(1, xs), nth(2, xs)),
									func() any {
										return alAnd(
											(!(alTruthy(xaBeX64GsPushRbpP(nth(3, xs))))),
											func() any {
												return xaBeX64GsHasPushP(alTail(alTail(alTail(xs))))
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
}

// True when `xs` contains a frame push `(18 5)`.
func xaBeX64GsHasPushP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaBeX64GsPushRbpP(alHead(xs))) {
		return true
	} else {
		return xaBeX64GsHasPushP(alTail(xs))
	}
}

// True for a frame push `push rbp` `(18 5)`.
func xaBeX64GsPushRbpP(ins any) any {
	return ((alHead(ins) == 18) && (nth(1, ins) == 5))
}

// True when `a b c` are the 3-instruction fast stack guard `mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err`.
func xaBeX64GsFastGuardP(a any, b any, c any) any {
	return alAnd(
		xaBeX64RtcIns3P(a, 70, 11, 504),
		func() any {
			return alAnd(
				xaBeX64RtcIns3P(b, 22, 4, 11),
				func() any {
					return ((alHead(c) == 5) && alEqual(nth(2, c), "rt_sb_stack_err") && alEqual(nth(1, c), "be"))
				},
			)
		},
	)
}

// Index of the first non-label instruction of `iv` from `i`.
func xaBeX64GsSkipLbls(iv any, i any, n any) any {
	if ((i < n) && (alHead(alVecRef(iv, i)) == 0)) {
		return xaBeX64GsSkipLbls(iv, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Sink a function's entry fast guard onto its frame pushes when that leaves some path guard-free (outside sandbox
// builds); otherwise return `ir` unchanged.
func xaBeX64GuardSink(ir any, cmod any) any {
	if ((ir == nil) ||
		(cmod == nil) ||
		alTruthy(xaCmodSandboxP(cmod)) ||
		(!alTruthy(xaBeX64GsPrecheck(ir)))) {
		return ir
	} else if alTruthy(xaBeX64GsTrapsOnlyP(ir)) {
		return xaBeX64GsSinkList(ir, nil, nil)
	} else {
		return xaBeX64GuardSinkCfg(ir)
	}
}

// True when every stack-growing instruction of `xs` sits inside a trap frame `push rbp; mov rbp, rsp; call trap;
// pause` (a frameless function whose only growth is its noreturn trap paths): there r11 and RFLAGS are dead at the
// frame push (the trap call clobbers both and never returns), so the guard moves without any CFG walk.
func xaBeX64GsTrapsOnlyP(xs any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaBeX64GsPushRbpP(alHead(xs))) {
		return alAnd(
			xaBeX64FgsTrapFrameP(xs),
			func() any {
				return xaBeX64GsTrapsOnlyP(alTail(alTail(alTail(alTail(xs)))))
			},
		)
	} else if alTruthy(xaBeX64GsGrowP(alHead(xs))) {
		return nil
	} else {
		return xaBeX64GsTrapsOnlyP(alTail(xs))
	}
}

// True when `xs` starts with a trap frame `(18 5) (1 5 4) (9 trap) (75)` calling a noreturn runtime trap.
func xaBeX64FgsTrapFrameP(xs any) any {
	return alAnd(
		pairp(alTail(xs)),
		func() any {
			return alAnd(
				xaBeX64RtcIns3P(nth(1, xs), 1, 5, 4),
				func() any {
					return alAnd(
						pairp(alTail(alTail(xs))),
						func() any {
							return alAnd(
								(alHead(nth(2, xs)) == 9),
								func() any {
									return alAnd(
										xaBeX64GcdNoreturnLblP(nth(1, nth(2, xs))),
										func() any {
											return (pairp(alTail(alTail(alTail(xs)))) && (alHead(nth(3, xs)) == 75))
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

// Rebuild list `xs` without its entry guard (the first one seen, after the entry labels) and with the fast guard in
// front of every frame push, onto reversed `acc`.
func xaBeX64GsSinkList(xs any, dropped any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if ((!alTruthy(dropped)) && (alHead(alHead(xs)) == 70)) {
		return xaBeX64GsSinkList(alTail(alTail(alTail(xs))), true, acc)
	} else if alTruthy(xaBeX64GsPushRbpP(alHead(xs))) {
		return xaBeX64GsSinkList(
			alTail(xs),
			dropped,
			alCons(alHead(xs), alCons([]any{5, "be", "rt_sb_stack_err"}, alCons([]any{22, 4, 11}, alCons([]any{70, 11, 504}, acc)))),
		)
	} else {
		return xaBeX64GsSinkList(alTail(xs), dropped, alCons(alHead(xs), acc))
	}
}

// Guard sinking for functions with framed regions: CFG walks prove that no stack growth is reachable before a frame
// push and that r11 and RFLAGS are dead at every frame push.
func xaBeX64GuardSinkCfg(ir any) any {
	if (ir == nil) {
		return ir
	} else {
		iv := xaAirListToVec(ir)
		n := alLen(iv)
		g0 := xaBeX64GsSkipLbls(iv, 0, n)
		if (!((alWrap((g0 + 3)) < n) &&
			alTruthy(xaBeX64GsFastGuardP(
				alVecRef(iv, g0),
				alVecRef(iv, alWrap((g0 + 1))),
				alVecRef(iv, alWrap((g0 + 2))),
			)) &&
			(!(alTruthy(xaBeX64GsPushRbpP(alVecRef(iv, alWrap((g0 + 3))))))))) {
			return ir
		} else {
			ps := xaBeX64GsPushes(iv, alWrap((g0 + 3)), n, nil)
			if ((!pairp(ps)) || (xaListLen(ps) > 64)) {
				return ir
			} else {
				lblPos := xaBeX64ShBodyLblPos(iv, alWrap((g0 + 3)), n, map[any]any{})
				if (alTruthy(xaBeX64GsReachOkP(iv, n, lblPos, []any{alWrap((g0 + 3))}, map[any]any{}, 4096)) &&
					alTruthy(xaBeX64GsClobberOkP(ps, iv, n, lblPos))) {
					return xaBeX64GsRebuild(iv, 0, n, g0, nil)
				} else {
					return ir
				}
			}
		}
	}
}

// Counts the `(blk-ref name ...)` operands naming each block anywhere in the worklist of operand trees, so a block
// reached by any branch, switch arm or handler edge other than the one being examined is never treated as single-entry.
// local
func xaBeX64NzcRefs(stk any, m any) any {
	if (stk == nil) {
		return m
	} else if (!pairp(alHead(stk))) {
		return xaBeX64NzcRefs(alTail(stk), m)
	} else if (alEq(alHead(alHead(stk)), alSym("blk-ref")) && pairp(alTail(alHead(stk)))) {
		nm := nth(1, alHead(stk))
		return xaBeX64NzcRefs(
			alCons(alTail(alTail(alHead(stk))), alTail(stk)),
			alPut(m, nm, alWrap((func() any { if alHas(m, nm) { return alGet(m, nm) }; return 0 }() + 1))),
		)
	} else {
		return xaBeX64NzcRefs(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), m)
	}
}

// Pushes every instruction's and terminator's args of blocks i..n-1 onto acc, the worklist xa-be-x64-nzc-refs scans.
// local
func xaBeX64NzcAllForms(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		tm := xaAirBlkTerm(b)
		return xaBeX64NzcAllForms(
			blks,
			alWrap((i + 1)),
			n,
			xaBeX64NzcInstsForms(
				insts,
				0,
				xaAirVNinsts(insts),
				func() any { if (tm == nil) { return acc }; return alCons(xaAirTermArgs(tm), acc) }(),
			),
		)
	}
}

// Pushes the operand lists of instructions i..n-1 of one block onto acc.
// local
func xaBeX64NzcInstsForms(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeX64NzcInstsForms(
			insts,
			alWrap((i + 1)),
			n,
			alCons(xaAirInstArgs(xaAirVInstAt(insts, i)), acc),
		)
	}
}

// Maps every single-destination instruction's SSA name to that instruction (AIR-L defines each name once).
// local
func xaBeX64NzcDefs(blks any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, i))
		return xaBeX64NzcDefs(blks, alWrap((i + 1)), n, xaBeX64NzcDefsInsts(insts, 0, xaAirVNinsts(insts), m))
	}
}

// Adds the single-destination definitions of instructions i..n-1 to m.
// local
func xaBeX64NzcDefsInsts(insts any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		return xaBeX64NzcDefsInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alPut(m, xaAirVDstName(alHead(ds)), ins) }; return m }(),
		)
	}
}

// Splits an `l.ne`/`l.eq` of an i64 variable and an integer immediate (either order) into (var-name . k), else nil.
// local
func xaBeX64NzcVarImm(args any, valtbl any) any {
	a := nth(0, args)
	b := nth(1, args)
	if (alEq(xaAirVOpTag(a), alSym("var")) &&
		alEq(xaAirVOpTag(b), alSym("imm-i")) &&
		alEqual(alStr(xaAirVOpType(a, valtbl)), "i64")) {
		return alCons(xaAirVOpArg1(a), xaAirVOpArg1(b))
	} else if (alEq(xaAirVOpTag(b), alSym("var")) &&
		alEq(xaAirVOpTag(a), alSym("imm-i")) &&
		alEqual(alStr(xaAirVOpType(b, valtbl)), "i64")) {
		return alCons(xaAirVOpArg1(b), xaAirVOpArg1(a))
	} else {
		return nil
	}
}

// True when `v` is `(l.val.bits p)` of a proven fixnum `p` (low 3 bits zero, so `v != 0` iff `(v >> 3) != 0`).
// local
func xaBeX64NzcFixBitsP(v any, defs any, valtbl any) any {
	vd := alGet(defs, v)
	vargs := func() any { if ((!(vd == nil)) && alEqual(alStr(xaAirInstOp(vd)), "l.val.bits")) { return xaAirInstArgs(vd) }; return nil }()
	p := func() any { if (pairp(vargs) && alEq(xaAirVOpTag(alHead(vargs)), alSym("var"))) { return xaAirVOpArg1(alHead(vargs)) }; return nil }()
	vt := func() any { if (p == nil) { return nil }; return alGet(valtbl, p) }()
	fs := func() any { if pairp(vt) { return nth(2, vt) }; return nil }()
	pd := func() any { if (p == nil) { return nil }; return alGet(defs, p) }()
	return alAnd(
		(!(p == nil)),
		func() any {
			return alOr(
				xaAirVHasFactP(fs, "fix"),
				func() any {
					return ((!(pd == nil)) && alEqual(alStr(xaAirInstOp(pd)), "l.fix.word"))
				},
			)
		},
	)
}

// True when i64 instruction `ins` computes zero exactly when var v equals k: `v ^ k`, `v - k`, `v + (-k)`,
// `~v` for k = -1, or `(l.sar v 3)` when `v-fix-p` proves low 3 bits of `v` zero (`k = 0`).
// local
func xaBeX64NzcDiffP(ins any, v any, k any, vFixP any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	a := nth(0, args)
	b := nth(1, args)
	aV := (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), v))
	bV := (alEq(xaAirVOpTag(b), alSym("var")) && alEqual(xaAirVOpArg1(b), v))
	aK := (alEq(xaAirVOpTag(a), alSym("imm-i")) && (xaAirVOpArg1(a) == k))
	bK := (alEq(xaAirVOpTag(b), alSym("imm-i")) && (xaAirVOpArg1(b) == k))
	if (!(alEqual(alStr(xaAirVParamType(alHead(xaAirInstDsts(ins)))), "i64"))) {
		return nil
	} else if alEqual(op, "l.xor") {
		return alOr(
			alAnd(aV, func() any { return bK }),
			func() any {
				return alAnd(bV, func() any { return aK })
			},
		)
	} else if alEqual(op, "l.sub") {
		return alAnd(aV, func() any { return bK })
	} else if alEqual(op, "l.add") {
		return alOr(
			alAnd(
				aV,
				func() any {
					return (alEq(xaAirVOpTag(b), alSym("imm-i")) && ((xaAirVOpArg1(b) + k) == 0))
				},
			),
			func() any {
				return alAnd(
					bV,
					func() any {
						return (alEq(xaAirVOpTag(a), alSym("imm-i")) && ((xaAirVOpArg1(a) + k) == 0))
					},
				)
			},
		)
	} else if alEqual(op, "l.not") {
		return alAnd(aV, func() any { return (k == -1) })
	} else if alEqual(op, "l.sar") {
		return alAnd(
			vFixP,
			func() any {
				return alAnd(
					aV,
					func() any {
						return (alEq(xaAirVOpTag(b), alSym("imm-i")) && (xaAirVOpArg1(b) == 3))
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Scans the instructions of a single-entry block in which v != k holds, adding to res the destination of each i64
// `l.ctz` whose operand is v (k = 0) or an earlier value of the block that is zero only when v = k.
// local
func xaBeX64NzcScan(insts any, i any, n any, v any, k any, vFixP any, nzs any, res any) any {
	if (i >= n) {
		return res
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		d := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alHead(ds) }; return nil }()
		args := xaAirInstArgs(ins)
		a := func() any { if pairp(args) { return alHead(args) }; return nil }()
		if (d == nil) {
			return xaBeX64NzcScan(insts, alWrap((i + 1)), n, v, k, vFixP, nzs, res)
		} else if (alEqual(alStr(xaAirInstOp(ins)), "l.ctz") &&
			alEq(xaAirVOpTag(a), alSym("var")) &&
			alEqual(alStr(xaAirVParamType(d)), "i64") &&
			alHas(nzs, xaAirVOpArg1(a))) {
			return xaBeX64NzcScan(insts, alWrap((i + 1)), n, v, k, vFixP, nzs, alPut(res, xaAirVDstName(d), true))
		} else if alTruthy(xaBeX64NzcDiffP(ins, v, k, vFixP)) {
			return xaBeX64NzcScan(insts, alWrap((i + 1)), n, v, k, vFixP, alPut(nzs, xaAirVDstName(d), true), res)
		} else {
			return xaBeX64NzcScan(insts, alWrap((i + 1)), n, v, k, vFixP, nzs, res)
		}
	}
}

// For block i ending in `br c T F` with c = `v != k` (or `v == k`), scans the arm where v != k when that arm is not
// the entry block, is not the other arm too, and has exactly one incoming reference (this branch).
// local
func xaBeX64NzcBlk(blks any, i any, defs any, refs any, valtbl any, entry any, res any) any {
	tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
	targs := func() any { if (!(tm == nil)) { return xaAirTermArgs(tm) }; return nil }()
	c := func() any { if pairp(targs) { return alHead(targs) }; return nil }()
	cdef := func() any {
		if ((!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			alEq(xaAirVOpTag(c), alSym("var")) &&
			alHas(defs, xaAirVOpArg1(c))) {
			return alGet(defs, xaAirVOpArg1(c))
		} else {
			return nil
		}
	}()
	cop := func() any { if (cdef == nil) { return "" }; return alStr(xaAirInstOp(cdef)) }()
	vk := func() any { if (alEqual(cop, "l.ne") || alEqual(cop, "l.eq")) { return xaBeX64NzcVarImm(xaAirInstArgs(cdef), valtbl) }; return nil }()
	tn := func() any { if (vk == nil) { return nil }; return xaAirVOpArg1(nth(1, targs)) }()
	fn := func() any { if (vk == nil) { return nil }; return xaAirVOpArg1(nth(2, targs)) }()
	sn := func() any { if alEqual(cop, "l.ne") { return tn }; return fn }()
	if ((vk == nil) ||
		(!stringp(tn)) ||
		(!stringp(fn)) ||
		alEqual(tn, fn) ||
		alEqual(sn, entry) ||
		(!(alHas(refs, sn))) ||
		(!(alGet(refs, sn) == 1))) {
		return res
	} else {
		return xaBeX64NzcTarget(
			blks,
			0,
			xaAirVNblks(blks),
			sn,
			alHead(vk),
			alTail(vk),
			alAnd((alTail(vk) == 0), func() any { return xaBeX64NzcFixBitsP(alHead(vk), defs, valtbl) }),
			res,
		)
	}
}

// Finds block sn and scans it with v != k known (an initial nonzero set {v} when k = 0).
// local
func xaBeX64NzcTarget(blks any, j any, n any, sn any, v any, k any, vFixP any, res any) any {
	if (j >= n) {
		return res
	} else if alEqual(xaAirBlkName(xaAirVBlkAt(blks, j)), sn) {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, j))
		return xaBeX64NzcScan(
			insts,
			0,
			xaAirVNinsts(insts),
			v,
			k,
			vFixP,
			func() any { if (k == 0) { return alPut(map[any]any{}, v, true) }; return map[any]any{} }(),
			res,
		)
	} else {
		return xaBeX64NzcTarget(blks, alWrap((j + 1)), n, sn, v, k, vFixP, res)
	}
}

// Applies xa-be-x64-nzc-blk to blocks i..n-1.
// local
func xaBeX64NzcBlks(blks any, i any, n any, defs any, refs any, valtbl any, entry any, res any) any {
	if (i >= n) {
		return res
	} else {
		return xaBeX64NzcBlks(
			blks,
			alWrap((i + 1)),
			n,
			defs,
			refs,
			valtbl,
			entry,
			xaBeX64NzcBlk(blks, i, defs, refs, valtbl, entry, res),
		)
	}
}

// True when some instruction of blocks i..n-1 is an `l.ctz` (so functions without one skip the analysis).
// local
func xaBeX64NzcHasCtzP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaBeX64NzcInstsCtzP(
		xaAirBlkInsts(xaAirVBlkAt(blks, i)),
		0,
		xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blks, i))),
	)) {
		return true
	} else {
		return xaBeX64NzcHasCtzP(blks, alWrap((i + 1)), n)
	}
}

// True when one of instructions i..n-1 is an `l.ctz`.
// local
func xaBeX64NzcInstsCtzP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(xaAirVInstAt(insts, i))), "l.ctz") {
		return true
	} else {
		return xaBeX64NzcInstsCtzP(insts, alWrap((i + 1)), n)
	}
}

// Map of the `l.ctz` destinations whose i64 operand is nonzero on every path: the ctz sits in the sole successor
// reached when a dominating `v != k` branch holds, and its operand is v (k = 0) or a value zero only at v = k.
// Returns nil for functions without l.ctz. The x86-64 backend then emits a bare tzcnt (op 189).
func xaBeX64NzCtzMap(airFn any) any {
	blks := xaAirFnBlocks(airFn)
	n := xaAirVNblks(blks)
	if ((n == 0) || (!(alTruthy(xaBeX64NzcHasCtzP(blks, 0, n))))) {
		return nil
	} else {
		refs := xaBeX64NzcRefs(xaBeX64NzcAllForms(blks, 0, n, nil), map[any]any{})
		defs := xaBeX64NzcDefs(blks, 0, n, map[any]any{})
		return xaBeX64NzcBlks(
			blks,
			0,
			n,
			defs,
			refs,
			xaAirFnValtbl(airFn),
			xaAirBlkName(xaAirVBlkAt(blks, 0)),
			map[any]any{},
		)
	}
}

// True when ctx (slot 14, xa-be-x64-nz-ctz-map) proves the source of the `l.ctz` with destination d0 nonzero.
func xaBeX64NzCtzP(ctx any, d0 any) any {
	m := func() any { if (alLen(ctx) > 14) { return alAt(ctx, 14) }; return nil }()
	return ((!(m == nil)) && alHas(m, xaAirVDstName(d0)))
}

// MIR ALU opcode (23 add, 24 sub, 25 or, 26 and, 27 xor) of an i64 combine whose one operand is var w (the left
// one for sub), or 0.
// local
func xaBeX64RmwOp(ins any, w any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	a := nth(0, args)
	b := nth(1, args)
	aW := (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), w))
	bW := (alEq(xaAirVOpTag(b), alSym("var")) && alEqual(xaAirVOpArg1(b), w))
	code := func() any {
		if alEqual(op, "l.add") {
			return 23
		} else if alEqual(op, "l.sub") {
			return 24
		} else if alEqual(op, "l.or") {
			return 25
		} else if alEqual(op, "l.and") {
			return 26
		} else if alEqual(op, "l.xor") {
			return 27
		} else {
			return 0
		}
	}()
	if ((code == 0) || (alTruthy(aW) && alTruthy(bW))) {
		return 0
	} else if (code == 24) {
		if alTruthy(aW) {
			return 24
		} else {
			return 0
		}
	} else if (alTruthy(aW) || alTruthy(bW)) {
		return code
	} else {
		return 0
	}
}

// True for the AIR-L ops that may sit between the fused load and its combine: register-only and unable to trap,
// store or call, so delaying the load past them changes nothing.
// local
func xaBeX64RmwPureP(ins any) any {
	return xaAirRtInListP(
		alStr(xaAirInstOp(ins)),
		[]any{
			"l.add",
			"l.sub",
			"l.mul",
			"l.and",
			"l.or",
			"l.xor",
			"l.shl",
			"l.shr",
			"l.sar",
			"l.not",
			"l.neg",
			"l.ctz",
			"l.clz",
			"l.popcnt",
			"l.eq",
			"l.ne",
			"l.lt",
			"l.le",
			"l.gt",
			"l.ge",
			"l.ult",
			"l.ule",
			"l.ugt",
			"l.uge",
			"l.zext",
			"l.sext",
			"l.trunc",
		},
	)
}

// Index of the combine using w within the next `fuel` instructions after i (all pure until then), or -1.
// local
func xaBeX64RmwFindOp(insts any, k any, n any, w any, fuel any) any {
	if ((k >= n) || (fuel <= 0)) {
		return -1
	} else if (xaBeX64RmwOp(xaAirVInstAt(insts, k), w) > 0) {
		return k
	} else if alTruthy(xaBeX64RmwPureP(xaAirVInstAt(insts, k))) {
		return xaBeX64RmwFindOp(insts, alWrap((k + 1)), n, w, alWrap((fuel - 1)))
	} else {
		return -1
	}
}

// GPR of var operand o under the function's allocation, or -1 when it is not a register-resident var.
// local
func xaBeX64RmwGpr(o any, ctx any) any {
	if alEq(xaAirVOpTag(o), alSym("var")) {
		return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(o), alAt(ctx, 2), alAt(ctx, 3), alAt(ctx, 4)))
	} else {
		return -1
	}
}

// True when `ins` is a plain i64 `l.load`/`l.store` whose first two non-type operands are vars named p and o.
// local
func xaBeX64RmwMemP(ins any, opname any, p any, o any) any {
	args := xaAirInstArgs(ins)
	return (alEqual(alStr(xaAirInstOp(ins)), opname) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(args))), "i64") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("var")) &&
		((p == nil) ||
			(alEqual(xaAirVOpArg1(nth(1, args)), p) && alEqual(xaAirVOpArg1(nth(2, args)), o))))
}

// Records one fusible triple starting at load index i of a block in m: the load and combine are skipped and the
// store becomes `(op [b+i], x)`. Requires single-use i64 results, the combine directly before the store, the same
// register-resident base/offset vars on both memory ops, and only pure ops between load and combine.
// local
func xaBeX64RmwAt(insts any, i any, n any, ctx any, m any) any {
	ld := xaAirVInstAt(insts, i)
	ds := xaAirInstDsts(ld)
	if (!(pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(alStr(xaAirVParamType(alHead(ds))), "i64") &&
		alTruthy(xaBeX64RmwMemP(ld, "l.load", nil, nil)))) {
		return m
	} else {
		w := xaAirVDstName(alHead(ds))
		args := xaAirInstArgs(ld)
		p := xaAirVOpArg1(nth(1, args))
		o := xaAirVOpArg1(nth(2, args))
		k := func() any { if alEqual(xaBeX64UseCnt(alAt(ctx, 8), w), 1) { return xaBeX64RmwFindOp(insts, alWrap((i + 1)), n, w, 8) }; return -1 }()
		a := func() any { if (k >= 0) { return xaAirVInstAt(insts, k) }; return nil }()
		ads := func() any { if (a == nil) { return nil }; return xaAirInstDsts(a) }()
		nw := func() any { if (pairp(ads) && (alTail(ads) == nil) && alEqual(alStr(xaAirVParamType(alHead(ads))), "i64")) { return xaAirVDstName(alHead(ads)) }; return nil }()
		s := func() any { if ((!(nw == nil)) && (alWrap((k + 1)) < n)) { return xaAirVInstAt(insts, alWrap((k + 1))) }; return nil }()
		sv := func() any { if (s == nil) { return nil }; return nth(3, xaAirInstArgs(s)) }()
		bg := xaBeX64RmwGpr(nth(1, args), ctx)
		ig := xaBeX64RmwGpr(nth(2, args), ctx)
		if (!((!(s == nil)) &&
			alTruthy(xaBeX64RmwMemP(s, "l.store", p, o)) &&
			alEq(xaAirVOpTag(sv), alSym("var")) &&
			alEqual(xaAirVOpArg1(sv), nw) &&
			alEqual(xaBeX64UseCnt(alAt(ctx, 8), nw), 1) &&
			(alTruthy(xaBeX64SibRegsOkP(bg, ig)) || alTruthy(xaBeX64SibRegsOkP(ig, bg))))) {
			return m
		} else {
			aargs := xaAirInstArgs(a)
			x := func() any { if (alEq(xaAirVOpTag(alHead(aargs)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(aargs)), w)) { return nth(1, aargs) }; return alHead(aargs) }()
			swap := (!(alTruthy(xaBeX64SibRegsOkP(bg, ig))))
			if (!(alEq(xaAirVOpTag(x), alSym("var")) ||
				(alEq(xaAirVOpTag(x), alSym("imm-i")) && alTruthy(xaBeX64I32Fits(xaAirVOpArg1(x)))))) {
				return m
			} else {
				return alPut(alPut(alPut(m, alCat("s:", w), true), alCat("s:", nw), true), alCat("r:", nw), []any{
					func() any { if alTruthy(swap) { return ig }; return bg }(),
					func() any { if alTruthy(swap) { return bg }; return ig }(),
					x,
					xaBeX64RmwOp(a, w),
				})
			}
		}
	}
}

// Scans instructions i..n-1 of one block for fusible read-modify-write triples.
// local
func xaBeX64RmwInsts(insts any, i any, n any, ctx any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaBeX64RmwInsts(insts, alWrap((i + 1)), n, ctx, xaBeX64RmwAt(insts, i, n, ctx, m))
	}
}

// Scans blocks i..n-1.
// local
func xaBeX64RmwBlks(blks any, i any, n any, ctx any, m any) any {
	if (i >= n) {
		return m
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, i))
		return xaBeX64RmwBlks(
			blks,
			alWrap((i + 1)),
			n,
			ctx,
			xaBeX64RmwInsts(insts, 0, xaAirVNinsts(insts), ctx, m),
		)
	}
}

// Map of the fused read-modify-write triples of a function (keys "s:<load or combine dst>" are skipped,
// "r:<combine dst>" gives the store's `(base-gpr idx-gpr x-operand alu-op)`), or nil when there is none.
func xaBeX64RmwMap(airFn any, ctx any) any {
	blks := xaAirFnBlocks(airFn)
	m := xaBeX64RmwBlks(blks, 0, xaAirVNblks(blks), ctx, map[any]any{})
	if (alLen(m) == 0) {
		return nil
	} else {
		return m
	}
}

// True for the ALU opcodes a read-modify-write (190) may name.
func xaBeX64RmwAluP(op any) any {
	return (numberp(op) && (!f64p(op)) && (op >= 23) && (op <= 27))
}

// The fusion entry of AIR instruction ins (ctx slot 15): 'skip for a fused load or combine, the store's entry for a
// fused store, else nil.
func xaBeX64RmwEntry(ctx any, ins any) any {
	m := func() any { if (alLen(ctx) > 15) { return alAt(ctx, 15) }; return nil }()
	if (m == nil) {
		return nil
	} else {
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alHas(m, alCat("s:", xaAirVDstName(alHead(ds))))) {
			return alSym("skip")
		} else if ((ds == nil) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.store") &&
			pairp(alTail(alTail(alTail(xaAirInstArgs(ins))))) &&
			alEq(xaAirVOpTag(nth(3, xaAirInstArgs(ins))), alSym("var"))) {
			return alGet(m, alCat("r:", xaAirVOpArg1(nth(3, xaAirInstArgs(ins)))))
		} else {
			return nil
		}
	}
}

// True when one of instructions i..j-1 (below n) belongs to a fused read-modify-write triple, so no lookahead
// fusion may consume it (its load or combine is skipped and its store reads the operands' registers).
func xaBeX64RmwNearP(ctx any, insts any, i any, j any, n any) any {
	if ((i >= j) || (i >= n) || (!(alLen(ctx) > 15)) || (alAt(ctx, 15) == nil)) {
		return nil
	} else if (!(xaBeX64RmwEntry(ctx, xaAirVInstAt(insts, i)) == nil)) {
		return true
	} else {
		return xaBeX64RmwNearP(ctx, insts, alWrap((i + 1)), j, n)
	}
}

// Emits a fused store `(190 b i x 0 op)`, loading an immediate or spilled combine operand into r11 first.
func xaBeX64EmitRmw(e any, ctx any, st any) any {
	x := nth(2, e)
	xg := xaBeX64RmwGpr(x, ctx)
	if (xg >= 0) {
		return xaBeX64Emit([]any{190, nth(0, e), nth(1, e), xg, 0, nth(3, e)}, st)
	} else {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(x, 11, alAt(ctx, 2), alAt(ctx, 3), alAt(ctx, 4), nil, alAt(ctx, 1), __th_1)
		return xaBeX64Emit([]any{190, nth(0, e), nth(1, e), 11, 0, nth(3, e)}, __th_2)
	}
}

// Map each block id to the ids of its distinct CFG predecessors (terminator and `h.catch.enter` successors).
// !unique: acc: !map, -> !map
func xaBeX64PredSets(blks any, b any, nb any, bmap any, acc map[any]any) map[any]any {
	if (b >= nb) {
		return acc
	} else {
		return xaBeX64PredSets(
			blks,
			alWrap((b + 1)),
			nb,
			bmap,
			xaBeX64PredAdd(b, xaAirOptBlkSuccs(xaAirVBlkAt(blks, b), bmap), acc),
		)
	}
}

// Record block `b` as a predecessor of every successor id in `ss`.
// !unique: acc: !map, -> !map
func xaBeX64PredAdd(b any, ss any, acc map[any]any) map[any]any {
	if (ss == nil) {
		return acc
	} else {
		return xaBeX64PredAdd(b, alTail(ss), alPut(acc, alHead(ss), alCons(b, alGet(acc, alHead(ss)))))
	}
}

// Layout align map with fallthrough-only blocks marked `'ft`; skipped when no non-entry block is a loop header.
func xaBeX64FtAlignM(ord any, blks any, bmap any, alignM any) any {
	nb := xaAirVNblks(blks)
	if ((nb <= 1) || (!(alTruthy(xaBeX64BlksHasLhP(blks, 1, nb))))) {
		return alignM
	} else {
		return xaBeX64FtAlignLoop(ord, nil, xaBeX64PredSets(blks, 0, nb, bmap, map[any]any{}), alignM)
	}
}

// Walk the layout order `ord` (previous block id `prev`) marking fallthrough-only blocks with no align record.
func xaBeX64FtAlignLoop(ord any, prev any, pc any, alignM any) any {
	if (ord == nil) {
		return alignM
	} else {
		bid := alHead(ord)
		ps := func() any { if alHas(pc, bid) { return alGet(pc, bid) }; return nil }()
		ft := ((!(prev == nil)) &&
			pairp(ps) &&
			(alTail(ps) == nil) &&
			alEqual(alHead(ps), prev) &&
			((alignM == nil) || (!(alHas(alignM, bid)))))
		return xaBeX64FtAlignLoop(
			alTail(ord),
			bid,
			pc,
			func() any { if alTruthy(ft) { return alPut(func() any { if (alignM == nil) { return map[any]any{} }; return alignM }(), bid, alSym("ft")) }; return alignM }(),
		)
	}
}

// Emit prologue, entry parameter setup, and lowered hot+cold blocks into one x86-64 IR instruction list with optional
// `sv-m` and `td`, finishing with stack-guard sinking onto the function's frame pushes.
func xaBeX64EmitFnBodySvTd(airLFn any, raRes any, locMap any, vmap any, fr any, fnLblMap any, dataMap any, fnLbl any, entryAliases any, noguardP any, blkLblMap any, bmap any, useCntM any, bjoinM any, emitOrd any, target any, cloSelfVids any, cmod1 any, svM any, td any) any {
	blks := xaAirFnBlocks(airLFn)
	fscanFl := func() any { if (alLen(fr) > 26) { return alAt(fr, 26) }; return nil }()
	hasSw := func() any { if (fscanFl == nil) { return alHead(xaBeX64FnHasJtblOrFpP(blks, 0, xaAirVNblks(blks), nil, nil)) }; return (!((fscanFl & 8) == 0)) }()
	hasFpGet := func() any { if (fscanFl == nil) { return alTail(xaBeX64FnHasJtblOrFpP(blks, 0, xaAirVNblks(blks), nil, nil)) }; return (!((fscanFl & 4) == 0)) }()
	jblRes := func() any {
		if alTruthy(hasSw) {
			return xaBeX64AllocJtblBlkLbls(
				airLFn,
				emitOrd,
				bmap,
				bjoinM,
				[]any{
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
					nil,
					nil,
					nil,
					td,
				},
				cmod1,
			)
		} else {
			return alCons(nil, cmod1)
		}
	}()
	jtblBlkM := alHead(jblRes)
	cmod2 := alTail(jblRes)
	layout := xaAirOptLoopLayout(emitOrd, blks, bmap, nil, nil)
	ctx0 := []any{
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
		xaBeX64FtAlignM(alHead(layout), blks, bmap, alTail(layout)),
		xaBeLeafUtAlMap(xaAirRaResSavePlan(raRes), map[any]any{}),
		jtblBlkM,
		td,
		xaBeX64NzCtzMap(airLFn),
		nil,
	}
	ctx := vecSet(ctx0, 15, xaBeX64RmwMap(airLFn, ctx0))
	st0 := []any{nil, nil, xaDwsX64Reset(cmod2)}
	st1 := xaBeX64EmitPrologueOpts(fnLbl, entryAliases, noguardP, fr, st0)
	st2 := xaBeX64EmitEntryParamsDm(airLFn, raRes, locMap, vmap, fr, target, cloSelfVids, dataMap, st1)
	st3 := xaBeX64LowerBlksLoop(alHead(layout), airLFn, ctx, st2)
	dbgM := xaDwsX64Map(st3)
	coldIr := reverse(nth(1, st3))
	irRaw := xaRevPrepend(nth(0, st3), coldIr)
	coldFirst := func() any { if (coldIr == nil) { return nil }; return alHead(coldIr) }()
	coldSet0 := xaBeX64ColdLblSet(alHead(layout), blks, bjoinM, blkLblMap, nil)
	gcdColdM := func() any { if (pairp(coldFirst) && (alHead(coldFirst) == 0)) { return alPut(func() any { if (coldSet0 == nil) { return map[any]any{} }; return coldSet0 }(), nth(1, coldFirst), true) }; return coldSet0 }()
	callArM := func() any { if ((func() any { if (fscanFl == nil) { return 17 }; return fscanFl }() & 17) == 0) { return nil }; return xaBeX64CollectFnArities(blks, 0, xaAirVNblks(blks), fnLblMap, map[any]any{}) }()
	isrP := xaAirVHasAttrP(xaAirFnAttrs(airLFn), "isr")
	leafCabiP := (!(xaBeLeafCtxOf(dataMap) == nil))
	mvRetP := (xaBeX64RetGprCount(xaAirFnRets(airLFn), 0) >= 2)
	irPeep := func() any {
		if alTruthy(isrP) {
			return irRaw
		} else {
			return xaBeX64PeepholeSvEx(
				irRaw,
				fr,
				hasSw,
				hasFpGet,
				cmod1,
				nth(2, st3),
				coldFirst,
				callArM,
				svM,
				mvRetP,
			)
		}
	}()
	irRcs := func() any { if (alTruthy(isrP) || alTruthy(leafCabiP)) { return irPeep }; return xaBeX64RemapCalleeSavedEx(irPeep, fr, cloSelfVids, hasFpGet, callArM, mvRetP) }()
	irGcd := func() any { if alTruthy(isrP) { return xaBeX64TrimFrame(irRcs, fr) }; return xaBeX64Gcd(xaBeX64TrimFrame(irRcs, fr), fr, cmod1, nth(2, st3), gcdColdM) }()
	ccwRes := func() any {
		if (alTruthy(isrP) || alTruthy(leafCabiP)) {
			return alCons(irGcd, nth(2, st3))
		} else {
			return xaBeX64ColdCallWrap(
				irGcd,
				airLFn,
				fr,
				gcdColdM,
				cloSelfVids,
				hasSw,
				hasFpGet,
				callArM,
				nth(2, st3),
			)
		}
	}()
	swRes := func() any { if (alTruthy(isrP) || alTruthy(leafCabiP)) { return ccwRes }; return xaBeX64ShrinkWrapEx(alHead(ccwRes), airLFn, fr, fnLbl, noguardP, svM, useCntM, alTail(ccwRes)) }()
	fxRes := xaBeX64FixExtJcc(alHead(swRes), fr, alTail(swRes), (!(alEq(irRcs, irPeep))))
	irDead0 := xaBeX64DropDeadBlks(alHead(fxRes), nil)
	irDead := func() any { if (alTruthy(isrP) || alTruthy(leafCabiP)) { return irDead0 }; return xaBeX64GuardSink(irDead0, alTail(fxRes)) }()
	irClean0 := func() any {
		if (alTruthy(isrP) || alTruthy(leafCabiP)) {
			return irDead
		} else {
			return xaBeX64CompactRawFrameEx(
				irDead,
				airLFn,
				fr,
				noguardP,
				hasFpGet,
				((!alTruthy(xaTgtWin64AbiP(target))) && (!alTruthy(xaCmodSandboxP(alTail(fxRes))))),
			)
		}
	}()
	irClean := func() any {
		if (alTruthy(isrP) ||
			alTruthy(xaCmodSandboxP(alTail(fxRes))) ||
			alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn), "ffi-export")) ||
			(stringp(fnLbl) && (alLen(fnLbl) >= 3) && alTruthy(stringEqAt(fnLbl, 0, "rt_")))) {
			return irClean0
		} else {
			noEh := (!(alTruthy(xaAirRaBlocksHaveHandlerP(blks, 0, xaAirVNblks(blks)))))
			o2Reloc := func() any { if (alTruthy(noEh) && alTruthy(xaCmodO2P(cmod1)) && (!alTruthy(leafCabiP))) { return alSym("o2") }; return noEh }()
			rets := xaAirFnRets(airLFn)
			sr0 := alAnd(
				(!alTruthy(mvRetP)),
				func() any {
					return alAnd(
						(xaListLen(rets) <= 1),
						func() any {
							return xaAirVHasAttrP(xaAirFnAttrs(airLFn), "sv-nomv")
						},
					)
				},
			)
			sr := func() any {
				if (alTruthy(sr0) &&
					((rets == nil) ||
						((!(alEqual(alStr(alHead(rets)), "i128"))) && (!(alEqual(alStr(alHead(rets)), "u128")))))) {
					return alSym("sr1")
				} else {
					return sr0
				}
			}()
			return xaBeX64PpR2PassEx4(irClean0, sr, alAnd((!alTruthy(hasSw)), func() any { return noEh }), o2Reloc)
		}
	}()
	return xaDwsX64FinishFn(
		xaBeX64GuardSink(irClean, alTail(fxRes)),
		dbgM,
		fnLbl,
		airLFn,
		locMap,
		vmap,
		fr,
		(!(alEq(irRcs, irPeep))),
		((!alTruthy(xaBeX64FrCountedP(fr))) &&
			(!alTruthy(xaBeX64FrFramelessP(fr))) &&
			(!(alEq(irClean0, irDead)))),
		alTail(fxRes),
	)
}

// Split a counted frame's IR at the end of its prologue: entry labels, optional stack guard, push rbp,
// mov rbp, rsp, push-i N-TOT, the saved-root pushes ROOTS, exactly N-TOT - |ROOTS| nil pushes, then an optional
// sub rsp. Returns (reversed-prefix-with-push-i-of-|ROOTS| raw-sub rest), or nil for any other shape.
func xaBeX64GcdSplit(xs any, nTot any, roots any, k any, phase any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		__xar_case_k := phase
		switch __xar_case_k {
		case 0:
			if (alHead(ins) == 0) {
				return xaBeX64GcdSplit(alTail(xs), nTot, roots, k, 0, alCons(ins, acc))
			} else if alEqual(ins, []any{70, 11, 504}) {
				return xaBeX64GcdSplit(alTail(xs), nTot, roots, k, 0, alCons(ins, acc))
			} else if alEqual(ins, []any{22, 4, 11}) {
				return xaBeX64GcdSplit(alTail(xs), nTot, roots, k, 0, alCons(ins, acc))
			} else if alEqual(ins, []any{5, "be", "rt_sb_stack_err"}) {
				return xaBeX64GcdSplit(alTail(xs), nTot, roots, k, 0, alCons(ins, acc))
			} else if alEqual(ins, []any{18, 5}) {
				return xaBeX64GcdSplit(alTail(xs), nTot, roots, k, 1, alCons(ins, acc))
			} else {
				return nil
			}
		case 1:
			if alEqual(ins, []any{1, 5, 4}) {
				return xaBeX64GcdSplit(alTail(xs), nTot, roots, k, 2, alCons(ins, acc))
			} else {
				return nil
			}
		case 2:
			if alEqual(ins, []any{20, nTot}) {
				return xaBeX64GcdSplit(alTail(xs), nTot, roots, k, 3, alCons([]any{20, k}, acc))
			} else {
				return nil
			}
		case 3:
			if (!(roots == nil)) {
				if alEqual(ins, []any{18, xaBeX64GprId(alHead(roots))}) {
					return xaBeX64GcdSplit(alTail(xs), nTot, alTail(roots), k, 3, alCons(ins, acc))
				} else {
					return nil
				}
			} else {
				return xaBeX64GcdSkipNils(xs, alWrap((nTot - k)), acc)
			}
		default:
			return nil
		}
	}
}

// Drop exactly n nil pushes (push-i 7) and an optional following sub rsp (see xa-be-x64-gcd-split).
func xaBeX64GcdSkipNils(xs any, n any, acc any) any {
	if (n > 0) {
		if ((!(xs == nil)) && alEqual(alHead(xs), []any{20, 7})) {
			return xaBeX64GcdSkipNils(alTail(xs), alWrap((n - 1)), acc)
		} else {
			return nil
		}
	} else if ((!(xs == nil)) &&
		(alHead(alHead(xs)) == 12) &&
		alEqual(nth(1, alHead(xs)), 4) &&
		numberp(nth(2, alHead(xs)))) {
		return []any{acc, nth(2, alHead(xs)), alTail(xs)}
	} else {
		return []any{acc, 0, xs}
	}
}

// True when `lbl` is a machine-checked fatal runtime trap emitted by `xa-be-x64-emit-trap-call*` or fuel tick
// that never returns to the instruction after `call` (so the trailing `pause` is an unreachable exit for `xa-gcd-run`).
func xaBeX64GcdNoreturnLblP(lbl any) any {
	return (stringp(lbl) &&
		(!(alEqual(lbl, "rt_err_i64_msg"))) &&
		(((alLen(lbl) > 7) && alEqual(alSub(lbl, 0, 7), "rt_err_")) ||
			alEqual(lbl, "rt_prim_oob") ||
			alEqual(lbl, "rt_prim_oob_val") ||
			alEqual(lbl, "rt_div_zero") ||
			alEqual(lbl, "rt_sb_cap_err") ||
			alEqual(lbl, "rt_sb_stack_err") ||
			alEqual(lbl, "rt_sandbox_fuel_err") ||
			alEqual(lbl, "rt_gc_oom") ||
			alEqual(lbl, "rt_fatal_str") ||
			alEqual(lbl, "rt_b_error")))
}

// Produce a 1-to-1 same-index shadow instruction list for `xa-gcd-run` where any `(75)` (`pause`) immediately after
// a fatal trap call becomes `(46 0)` (an unreachable exit event in `xa-gcd-fwd`), preventing GC-slot liveness from
// bleeding backward from unrelated cold blocks through `pause` to function entry.
func xaBeX64GcdMarkTraps(xs any, prevTrapP any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alTruthy(prevTrapP) && (op == 75)) {
			return xaBeX64GcdMarkTraps(alTail(xs), nil, alCons([]any{46, 0}, acc))
		} else {
			return xaBeX64GcdMarkTraps(
				alTail(xs),
				alAnd((op == 9), func() any { return xaBeX64GcdNoreturnLblP(nth(1, ins)) }),
				alCons(ins, acc),
			)
		}
	}
}

// True when any planned dynamic GC count store falls inside hot code (`idx < cold-idx`).
func xaBeX64GcdHasHotPlanP(plan any, coldIdx any) any {
	if (plan == nil) {
		return nil
	} else if (alHead(alHead(plan)) < coldIdx) {
		return true
	} else {
		return xaBeX64GcdHasHotPlanP(alTail(plan), coldIdx)
	}
}

// Split the hot prefix `0 .. cold-idx - 1` into basic blocks `(vec bid max-plan succs ft-p has-ind)`
// and `lbl -> bid` map, recording the largest planned GC count store inside each hot block.
func xaBeX64GcdHotBlks(xs any, i any, coldIdx any, plan any, bid any, curMp any, curSucc any, curInd any, hasIns any, lblM any, acc any) any {
	if ((xs == nil) || (i >= coldIdx)) {
		acc1 := func() any { if alTruthy(hasIns) { return alCons([]any{bid, curMp, curSucc, nil, curInd}, acc) }; return acc }()
		return alCons(xaAirListToVec(reverse(acc1)), lblM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		pHit := (pairp(plan) && (alHead(alHead(plan)) == i))
		mp1 := func() any { if alTruthy(pHit) { return xaBeX64Max2(curMp, nth(2, alHead(plan))) }; return curMp }()
		plan1 := func() any { if alTruthy(pHit) { return alTail(plan) }; return plan }()
		if (op == 0) {
			if (!alTruthy(hasIns)) {
				return xaBeX64GcdHotBlks(
					alTail(xs),
					alWrap((i + 1)),
					coldIdx,
					plan1,
					bid,
					mp1,
					curSucc,
					curInd,
					nil,
					alPut(lblM, nth(1, ins), bid),
					acc,
				)
			} else {
				nbid := alWrap((bid + 1))
				return xaBeX64GcdHotBlks(
					alTail(xs),
					alWrap((i + 1)),
					coldIdx,
					plan1,
					nbid,
					0,
					nil,
					nil,
					nil,
					alPut(lblM, nth(1, ins), nbid),
					alCons([]any{bid, curMp, curSucc, true, curInd}, acc),
				)
			}
		} else if ((op == 5) || (op == 6)) {
			return xaBeX64GcdHotBlks(
				alTail(xs),
				alWrap((i + 1)),
				coldIdx,
				plan1,
				bid,
				mp1,
				alCons(nth(2, ins), curSucc),
				curInd,
				true,
				lblM,
				acc,
			)
		} else if ((op == 7) || (op == 8)) {
			return xaBeX64GcdHotBlks(
				alTail(xs),
				alWrap((i + 1)),
				coldIdx,
				plan1,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				nil,
				lblM,
				alCons([]any{bid, mp1, alCons(nth(1, ins), curSucc), nil, curInd}, acc),
			)
		} else if ((op == 21) || (op == 46)) {
			return xaBeX64GcdHotBlks(
				alTail(xs),
				alWrap((i + 1)),
				coldIdx,
				plan1,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				nil,
				lblM,
				alCons([]any{bid, mp1, curSucc, nil, curInd}, acc),
			)
		} else if (op == 60) {
			return xaBeX64GcdHotBlks(
				alTail(xs),
				alWrap((i + 1)),
				coldIdx,
				plan1,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				nil,
				lblM,
				alCons([]any{bid, mp1, curSucc, nil, true}, acc),
			)
		} else {
			return xaBeX64GcdHotBlks(
				alTail(xs),
				alWrap((i + 1)),
				coldIdx,
				plan1,
				bid,
				mp1,
				curSucc,
				curInd,
				true,
				lblM,
				acc,
			)
		}
	}
}

// Return true if any label in `succs` resolves in `lbl-m` to a hot block id `<= bid` (a hot back-edge).
func xaBeX64GcdHasBackP(succs any, bid any, lblM any) any {
	if (succs == nil) {
		return nil
	} else if alTruthy(func() any {
		tbid := alGet(lblM, alHead(succs))
		return ((!(tbid == nil)) && (tbid <= bid))
	}()) {
		return true
	} else {
		return xaBeX64GcdHasBackP(alTail(succs), bid, lblM)
	}
}

// Seed `in-loop` with every hot block containing a direct hot back-edge (`tbid <= bid`).
func xaBeX64GcdSeedBack(blks any, i any, nb any, lblM any, m any) any {
	if (i >= nb) {
		return m
	} else {
		b := alVecRef(blks, i)
		return xaBeX64GcdSeedBack(
			blks,
			alWrap((i + 1)),
			nb,
			lblM,
			func() any { if alTruthy(xaBeX64GcdHasBackP(alAt(b, 2), i, lblM)) { return alPut(m, i, true) }; return m }(),
		)
	}
}

// Return true if any label in `succs` targets a block marked in `in-loop`.
func xaBeX64GcdSuccInLoopP(succs any, lblM any, inLoop any) any {
	if (succs == nil) {
		return nil
	} else if alTruthy(func() any {
		tbid := alGet(lblM, alHead(succs))
		return ((!(tbid == nil)) && alHas(inLoop, tbid))
	}()) {
		return true
	} else {
		return xaBeX64GcdSuccInLoopP(alTail(succs), lblM, inLoop)
	}
}

// One backward sweep marking every hot block that can reach a hot back-edge (excluding indirect jump-table
// dispatch targets whose arms exit without looping).
func xaBeX64GcdLoopSweep(blks any, i any, nb any, lblM any, inLoop any, chg any) any {
	if (i < 0) {
		return alCons(inLoop, chg)
	} else if alHas(inLoop, i) {
		return xaBeX64GcdLoopSweep(blks, alWrap((i - 1)), nb, lblM, inLoop, chg)
	} else {
		b := alVecRef(blks, i)
		reach := alOr(
			alAnd(
				alAt(b, 3),
				func() any {
					return ((alWrap((i + 1)) < nb) && alHas(inLoop, alWrap((i + 1))))
				},
			),
			func() any {
				return xaBeX64GcdSuccInLoopP(alAt(b, 2), lblM, inLoop)
			},
		)
		if alTruthy(reach) {
			return xaBeX64GcdLoopSweep(blks, alWrap((i - 1)), nb, lblM, alPut(inLoop, i, true), true)
		} else {
			return xaBeX64GcdLoopSweep(blks, alWrap((i - 1)), nb, lblM, inLoop, chg)
		}
	}
}

// Iterate backward hot-loop reachability to a fixed point (capped at 24 sweeps; returns nil on non-convergence).
func xaBeX64GcdLoopFix(blks any, nb any, lblM any, inLoop any, iter any) any {
	if (iter >= 24) {
		return nil
	} else {
		r := xaBeX64GcdLoopSweep(blks, alWrap((nb - 1)), nb, lblM, inLoop, nil)
		if alTruthy(alTail(r)) {
			return xaBeX64GcdLoopFix(blks, nb, lblM, alHead(r), alWrap((iter + 1)))
		} else {
			return alHead(r)
		}
	}
}

// Raise floor `fl` to cover every planned GC count store that sits in a block reaching a hot loop back-edge.
func xaBeX64GcdMaxLoopPlan(blks any, i any, nb any, inLoop any, fl any) any {
	if (i >= nb) {
		return fl
	} else {
		b := alVecRef(blks, i)
		mp := alAt(b, 1)
		return xaBeX64GcdMaxLoopPlan(
			blks,
			alWrap((i + 1)),
			nb,
			inLoop,
			func() any { if ((mp > fl) && alHas(inLoop, i)) { return mp }; return fl }(),
		)
	}
}

// Compute a loop-safe prologue GC count floor so hot loops never execute per-iteration `[rbp-8]` count stores.
func xaBeX64GcdSafeFloor(bodyGcd any, coldIdx any, plan any, fl any, nTot any) any {
	if (!(alTruthy(xaBeX64GcdHasHotPlanP(plan, coldIdx)))) {
		return fl
	} else {
		hb := xaBeX64GcdHotBlks(bodyGcd, 0, coldIdx, plan, 0, 0, nil, nil, nil, map[any]any{}, nil)
		blks := alHead(hb)
		lblM := alTail(hb)
		nb := alLen(blks)
		seed := xaBeX64GcdSeedBack(blks, 0, nb, lblM, map[any]any{})
		if (alLen(seed) == 0) {
			return fl
		} else {
			inLoop := xaBeX64GcdLoopFix(blks, nb, lblM, seed, 0)
			if (inLoop == nil) {
				return nTot
			} else {
				return xaBeX64GcdMaxLoopPlan(blks, 0, nb, inLoop, fl)
			}
		}
	}
}

// Filter a dynamic GC count plan for a raised prologue floor `fl2`, dropping entries already covered by `fl2`
// and clearing fill bits for slots `< fl2` already nil-filled in the prologue.
func xaBeX64GcdFilterPlan(plan any, fl2 any, clearM any, acc any) any {
	if (plan == nil) {
		return reverse(acc)
	} else {
		p := alHead(plan)
		cnt := nth(2, p)
		if (cnt <= fl2) {
			return xaBeX64GcdFilterPlan(alTail(plan), fl2, clearM, acc)
		} else {
			return xaBeX64GcdFilterPlan(
				alTail(plan),
				fl2,
				clearM,
				alCons([]any{nth(0, p), (nth(1, p) & clearM), cnt}, acc),
			)
		}
	}
}

// Running GC slot counts for a counted -O2 frame (see xa-gcd-run): the prologue pushes the saved-root count instead
// of n-tot and reserves the remaining GC slots without nil-filling them; count stores and nil fills precede the
// safepoints that need them. Returns IR unchanged when the prologue has another shape or the pass declines.
func xaBeX64Gcd(ir any, fr any, cmodIn any, cmodOut any, coldFirst any) any {
	if ((!alTruthy(xaBeX64FrCountedP(fr))) ||
		alTruthy(xaBeX64FrFramelessP(fr)) ||
		(!alTruthy(xaCmodO2P(cmodOut)))) {
		return ir
	} else {
		nTot := xaBeX64FrNTot(fr)
		roots := xaBeX64FrSavedRoots(fr)
		k := xaListLen(roots)
		sp := func() any { if (k < nTot) { return xaBeX64GcdSplit(ir, nTot, roots, k, 0, nil) }; return nil }()
		bodyGcd := func() any { if (sp == nil) { return nil }; return xaBeX64GcdMarkTraps(nth(2, sp), nil, nil) }()
		coldIdx := func() any { if (sp == nil) { return 1073741824 }; return xaBeX64GcdColdIdx(nth(2, sp), coldFirst, 0) }()
		dyn := func() any {
			if (sp == nil) {
				return nil
			} else {
				return xaGcdRunEx(
					[]any{bodyGcd},
					nTot,
					k,
					xaCmodXcmdata(cmodOut),
					xaCmodXcmdata(cmodIn),
					map[any]any{},
					coldIdx,
				)
			}
		}()
		if (dyn == nil) {
			return ir
		} else {
			fl0 := nth(2, dyn)
			plan0 := nth(1, dyn)
			ekill := nth(3, dyn)
			fl := xaBeX64GcdSafeFloor(bodyGcd, coldIdx, plan0, fl0, nTot)
			init0 := alHead(dyn)
			initm := func() any { if (fl == fl0) { return init0 }; return (((xaGcdLowmask(fl) & (ekill ^ -1)) | init0) & (xaGcdLowmask(k) ^ -1)) }()
			fullm := (xaGcdLowmask(nTot) & (xaGcdLowmask(k) ^ -1))
			if ((fl >= nTot) && (initm == fullm)) {
				return ir
			} else {
				plan := func() any {
					if (fl >= nTot) {
						return nil
					} else if (fl == fl0) {
						return plan0
					} else {
						return xaBeX64GcdFilterPlan(plan0, fl, (xaGcdLowmask(fl) ^ -1), nil)
					}
				}()
				sub := alWrap((alWrap((8 * alWrap((nTot - k)))) + nth(1, sp)))
				pre := xaBeX64GcdSetCount(nth(0, sp), k, fl, nil)
				acc := func() any { if (sub > 0) { return alCons([]any{12, 4, sub}, pre) }; return pre }()
				return reverse(xaGcdRewrite(nth(2, sp), nil, 0, plan, xaGcdEmitFills(initm, 0, acc)))
			}
		}
	}
}

// Index in XS of the first label instruction matching COLD-SPEC (a single `(0 lbl)` instruction or a map of cold
// label names -> t) that starts the out-of-line cold code, or a huge index when absent.
func xaBeX64GcdColdIdx(xs any, coldSpec any, i any) any {
	if ((xs == nil) || (coldSpec == nil)) {
		return 1073741824
	} else if pairp(coldSpec) {
		if (!(alEq(alHead(coldSpec), 0))) {
			return 1073741824
		} else if (alEq(alHead(alHead(xs)), 0) && alEqual(alHead(xs), coldSpec)) {
			return i
		} else {
			return xaBeX64GcdColdIdx(alTail(xs), coldSpec, alWrap((i + 1)))
		}
	} else if (alLen(coldSpec) == 0) {
		return 1073741824
	} else if (alEq(alHead(alHead(xs)), 0) && alHas(coldSpec, nth(1, alHead(xs)))) {
		return i
	} else {
		return xaBeX64GcdColdIdx(alTail(xs), coldSpec, alWrap((i + 1)))
	}
}

// Replace the prologue header push-i of the split prefix (a reversed list holding exactly one (20 k)) by the count
// xa-gcd-run chose (k in running mode, the largest needed count in static mode).
func xaBeX64GcdSetCount(xs any, k any, c any, acc any) any {
	if (k == c) {
		return xs
	} else if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), []any{20, k}) {
		return xaRevPrepend(acc, alCons([]any{20, c}, alTail(xs)))
	} else {
		return xaBeX64GcdSetCount(alTail(xs), k, c, alCons(alHead(xs), acc))
	}
}

// local
func xaBeX64PpHbmPro(xs any, st int64, refM any, pfx any, sm any, cm any, pwM int64) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (st == 0) {
			if (op == 18) {
				if ((nth(1, ins) == 5) && pairp(alTail(xs)) && alEqual(alHead(alTail(xs)), []any{1, 5, 4})) {
					return xaBeX64PpHbmPro(
						alTail(alTail(xs)),
						1,
						refM,
						alCons([]any{1, 5, 4}, alCons(ins, pfx)),
						sm,
						cm,
						pwM,
					)
				} else {
					return nil
				}
			} else if ((op == 0) ||
				(op == 51) ||
				(op == 191) ||
				(op == 267) ||
				(op == 70) ||
				(op == 22) ||
				(((op == 5) || (op == 6)) && (!(alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))))))) {
				return xaBeX64PpHbmPro(alTail(xs), 0, refM, alCons(ins, pfx), sm, cm, pwM)
			} else {
				return nil
			}
		} else if (st == 1) {
			if (((op == 20) &&
					alTruthy(func() any {
						v := nth(1, ins)
						return (alEqual(v, 0) || (numberp(v) && (v >= 1515870800) && (v <= 1515870815)))
					}())) ||
				((op == 12) && (nth(1, ins) == 4))) {
				return xaBeX64PpHbmPro(alTail(xs), 1, refM, alCons(ins, pfx), sm, cm, pwM)
			} else if ((op == 3) &&
				(nth(1, ins) == 5) &&
				(nth(2, ins) < 0) &&
				((nth(3, ins) == 3) ||
					(nth(3, ins) == 12) ||
					(nth(3, ins) == 13) ||
					(nth(3, ins) == 14) ||
					(nth(3, ins) == 15))) {
				return xaBeX64PpHbmPro(
					alTail(xs),
					2,
					refM,
					alCons(ins, pfx),
					alPut(sm, nth(3, ins), nth(2, ins)),
					cm,
					pwM,
				)
			} else {
				return nil
			}
		} else if (st == 2) {
			if ((op == 3) &&
				(nth(1, ins) == 5) &&
				(nth(2, ins) < 0) &&
				((nth(3, ins) == 3) ||
					(nth(3, ins) == 12) ||
					(nth(3, ins) == 13) ||
					(nth(3, ins) == 14) ||
					(nth(3, ins) == 15))) {
				return xaBeX64PpHbmPro(
					alTail(xs),
					2,
					refM,
					alCons(ins, pfx),
					alPut(sm, nth(3, ins), nth(2, ins)),
					cm,
					pwM,
				)
			} else if ((op == 51) || (op == 191) || (op == 267) || ((op == 0) && (!(alHas(refM, nth(1, ins)))))) {
				return xaBeX64PpHbmPro(alTail(xs), 2, refM, alCons(ins, pfx), sm, cm, pwM)
			} else if ((op == 1) &&
				(!(alHas(sm, nth(1, ins)))) &&
				(!(alHas(cm, nth(1, ins)))) &&
				(!(nth(1, ins) == 4)) &&
				(!(nth(1, ins) == 5))) {
				return xaBeX64PpHbmPro(
					alTail(xs),
					2,
					refM,
					alCons(ins, pfx),
					sm,
					cm,
					(pwM | alWrap(alShl(1, nth(1, ins)))),
				)
			} else if ((op == 4) &&
				alTruthy(func() any {
					r := nth(1, ins)
					return ((alHas(sm, r) || (r == 0) || (r == 1) || (r == 2) || (r == 8) || (r == 9) || (r == 10)) &&
						(!(alHas(cm, r))) &&
						((pwM & alWrap(alShl(1, r))) == 0))
				}()) &&
				numberp(nth(2, ins)) &&
				(!(alEqual(nth(2, ins), 0))) &&
				alTruthy(xaBeX64I32Fits(nth(2, ins)))) {
				return xaBeX64PpHbmPro(
					alTail(xs),
					3,
					refM,
					alCons(ins, pfx),
					sm,
					alPut(cm, nth(1, ins), nth(2, ins)),
					pwM,
				)
			} else {
				return []any{pfx, sm, xs, cm, pwM}
			}
		} else {
			return []any{pfx, sm, xs, cm, pwM}
		}
	}
}

// Verified zero-arg `() -> ()` `(attrs noguard noreturn)` Alien runtime trap stubs in `src/xa_air_rt_core.aln` &
// `src/xa_air_rt_w1_data.aln` (every one is `(tailcall "rt_fatal_str" (data "..."))` and never reads `%rax`!).
// local
func xaBeX64PpHbmTrapSymP(sym any) bool {
	return (stringp(sym) &&
		(alEqual(sym, "rt_err_i32_rng") ||
			alEqual(sym, "rt_err_u8_rng") ||
			alEqual(sym, "rt_prim_oob") ||
			alEqual(sym, "rt_div_zero") ||
			alEqual(sym, "rt_err_type") ||
			alEqual(sym, "rt_err_pair") ||
			alEqual(sym, "rt_err_not_num") ||
			alEqual(sym, "rt_err_arity") ||
			alEqual(sym, "rt_err_i64raw_ovf") ||
			alEqual(sym, "rt_sb_cap_err") ||
			alEqual(sym, "rt_sb_stack_err") ||
			alEqual(sym, "rt_sandbox_fuel_err") ||
			alEqual(sym, "rt_gc_oom") ||
			alEqual(sym, "rt_err_catch_depth")))
}

// True ONLY when `ins` is a verified zero-arg noreturn runtime trap call followed immediately by `op 75` (pause)
// + label/end, OR by `(9 trap-sym) (75)` + label/end (`(unreachable)` after `rt_err_i32_rng`), ensuring a returning
// user call can NEVER be exempted from `%rax` blocking!
// local
func xaBeX64PpHbmTrapTailP(ins any, r1 any) bool {
	return (alTruthy(xaBeX64PpHbmTrapSymP(nth(1, ins))) &&
		pairp(r1) &&
		(((alHead(alHead(r1)) == 75) && ((alTail(r1) == nil) || (alHead(alHead(alTail(r1))) == 0))) ||
			((alHead(alHead(r1)) == 9) &&
				alTruthy(xaBeX64PpHbmTrapSymP(nth(1, alHead(r1)))) &&
				pairp(alTail(r1)) &&
				(alHead(alHead(alTail(r1))) == 75) &&
				((alTail(alTail(r1)) == nil) || (alHead(nth(2, r1)) == 0)))))
}

// Advance past a verified canonical terminal epilogue ending in `(1 4 5) (19 5) (21)`.
// local
func xaBeX64PpHbmSkipEpi(xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), []any{21}) {
		return alTail(xs)
	} else {
		return xaBeX64PpHbmSkipEpi(alTail(xs))
	}
}

// Verify `xs` starting at a callee-saved restore `(2 r 5 sm[r])` is a genuine canonical terminal epilogue ending in `(21)`.
// local
func xaBeX64PpHbmEpiP(xs any, sm any, k int64) bool {
	if ((xs == nil) || (k > 8)) {
		return nil
	} else if (alEqual(alHead(xs), []any{1, 4, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(alTail(xs)), []any{19, 5}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(nth(2, xs), []any{21})) {
		return true
	} else if alTruthy(func() any {
		ins := alHead(xs)
		return ((alHead(ins) == 2) &&
			(nth(2, ins) == 5) &&
			alHas(sm, nth(1, ins)) &&
			(nth(3, ins) == alGet(sm, nth(1, ins))))
	}()) {
		return xaBeX64PpHbmEpiP(alTail(xs), sm, alWrap((k + 1)))
	} else {
		return nil
	}
}

// Exact intra-block backward liveness at the start of `xs` using precomputed exact CFG `live-in-m` (stops at first
// label `(0 L)` or block terminator `5/6/7/8/21`, reading exact `live-in-m` at branch targets!). Returns live-in mask or -1.
// local
func xaBeX64PpHbmBlkRev(xs any, lblToBid any, acc any, k int64) any {
	if ((xs == nil) || (k <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) && alHas(lblToBid, nth(1, ins))) {
			return alCons(nth(1, ins), acc)
		} else if (op == 0) {
			return xaBeX64PpHbmBlkRev(alTail(xs), lblToBid, acc, alWrap((k - 1)))
		} else if ((op == 7) || (op == 8) || (op == 21)) {
			return alCons(nil, alCons(ins, acc))
		} else {
			return xaBeX64PpHbmBlkRev(alTail(xs), lblToBid, alCons(ins, acc), alWrap((k - 1)))
		}
	}
}

// local
func xaBeX64PpHbmStepRev(rev any, live int64, lblToBid any, liveInM any, retMask int64) int64 {
	if ((rev == nil) || (live < 0)) {
		return live
	} else {
		return xaBeX64PpHbmStepRev(
			alTail(rev),
			xaBeX64LvStep(alHead(rev), live, lblToBid, liveInM, nil, retMask),
			lblToBid,
			liveInM,
			retMask,
		)
	}
}

// Exact live-in bitmask at the head of `xs` (returns -1 on bailout).
// local
func xaBeX64PpHbmLiveAt(xs any, lblToBid any, liveInM any, retMask int64) int64 {
	br := xaBeX64PpHbmBlkRev(xs, lblToBid, nil, 256)
	if (br == nil) {
		return -1
	} else {
		nlbl := alHead(br)
		rev := alTail(br)
		seed := func() any { if (nlbl == nil) { return 0 }; return xaBeX64LvTgtIn(nlbl, lblToBid, liveInM) }()
		if (seed < 0) {
			return -1
		} else {
			return xaBeX64PpHbmStepRev(rev, seed, lblToBid, liveInM, retMask)
		}
	}
}

// local
func xaBeX64PpHbmRegDeadP(r int64, xs any, lblToBid any, liveInM any, retMask int64) bool {
	lv := xaBeX64PpHbmLiveAt(xs, lblToBid, liveInM, retMask)
	return ((lv >= 0) && ((lv & alWrap(alShl(1, r))) == 0))
}

// local
func xaBeX64PpHbmCreadP(ins any, r1 any, r int64, lblToBid any, liveInM any, retMask int64) int64 {
	op := alHead(ins)
	if ((op == 1) && (nth(2, ins) == r) && (!(nth(1, ins) == r))) {
		return 0
	} else if ((op == 145) && (nth(1, ins) == 32) && (nth(3, ins) == r) && (!(nth(2, ins) == r))) {
		return 0
	} else if ((op == 136) &&
		(nth(3, ins) == r) &&
		(!(nth(1, ins) == r)) &&
		(!(nth(1, ins) == 11)) &&
		alTruthy(xaBeX64PpHbmRegDeadP(11, r1, lblToBid, liveInM, retMask))) {
		return 1
	} else if ((op == 43) &&
		(nth(3, ins) == r) &&
		(!(nth(1, ins) == r)) &&
		(!(nth(2, ins) == r)) &&
		(!(nth(1, ins) == 11)) &&
		(!(nth(2, ins) == 11)) &&
		alTruthy(xaBeX64PpHbmRegDeadP(11, r1, lblToBid, liveInM, retMask))) {
		return 1
	} else {
		return -1
	}
}

// Check EVERY `cm` register touched by `gm` (never stopping at the first!) so multi-`cm` instructions update `bcm` & `rc` completely.
// local
func xaBeX64PpHbmChkCm(rs any, ins any, r1 any, gm int64, cm any, lblToBid any, liveInM any, retMask int64, bcm int64, rc int64) any {
	if (rs == nil) {
		return alCons(bcm, rc)
	} else {
		r := alHead(rs)
		if ((!(alHas(cm, r))) || ((gm & alWrap(alShl(1, r))) == 0)) {
			return xaBeX64PpHbmChkCm(alTail(rs), ins, r1, gm, cm, lblToBid, liveInM, retMask, bcm, rc)
		} else {
			ccost := xaBeX64PpHbmCreadP(ins, r1, r, lblToBid, liveInM, retMask)
			return xaBeX64PpHbmChkCm(
				alTail(rs),
				ins,
				r1,
				gm,
				cm,
				lblToBid,
				liveInM,
				retMask,
				func() any { if (ccost < 0) { return (bcm | alWrap(alShl(1, r))) }; return bcm }(),
				func() any { if (ccost > 0) { return alWrap((rc + ccost)) }; return rc }(),
			)
		}
	}
}

// local
func xaBeX64PpHbmScan(xs any, sm any, cm any, lblToBid any, liveInM any, retMask int64, um int64, bcm int64, rc int64, km any) any {
	if (xs == nil) {
		return []any{um, km, bcm, rc}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 59) || (op == 60) || (op == 53) || (op == 180)) {
			return nil
		} else if ((op == 1) &&
			(nth(1, ins) == 0) &&
			(!(nth(2, ins) == 0)) &&
			alTruthy(xaBeX64PpHbmEpiP(r1, sm, 0))) {
			smask := alWrap(alShl(1, nth(2, ins)))
			return xaBeX64PpHbmScan(
				xaBeX64PpHbmSkipEpi(r1),
				sm,
				cm,
				lblToBid,
				liveInM,
				retMask,
				(um | smask),
				(bcm | smask),
				rc,
				km,
			)
		} else if ((op == 8) ||
			((op == 7) && (!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))))) ||
			(((op == 5) || (op == 6)) &&
				(!(alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))))) &&
				(!(alTruthy(xaBeX64PpHbmTrapSymP(nth(2, ins)))))) ||
			(((op == 71) || (op == 150)) &&
				numberp(nth(1, ins)) &&
				((nth(1, ins) == 208) || (nth(1, ins) == 70016) || (nth(1, ins) == 70024))) ||
			((op == 9) && (!(alTruthy(xaBeX64PpHbmTrapTailP(ins, r1)))))) {
			rm := (1991 | func() any { if (op == 71) { return alWrap(alShl(1, nth(2, ins))) }; return 0 }())
			return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, (um | rm), (bcm | rm), rc, km)
		} else if (op == 21) {
			return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, (um | 1), (bcm | 1), rc, km)
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 9) ||
			(op == 51) ||
			(op == 75) ||
			(op == 191) ||
			(op == 267) ||
			((op == 19) && (nth(1, ins) == 5))) {
			return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, um, bcm, rc, km)
		} else if ((op == 2) &&
			(nth(2, ins) == 5) &&
			alHas(sm, nth(1, ins)) &&
			(nth(3, ins) == alGet(sm, nth(1, ins))) &&
			alTruthy(xaBeX64PpHbmEpiP(xs, sm, 0))) {
			return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, um, bcm, rc, km)
		} else {
			gm := xaBeX64CcwInsGprMask(ins)
			if (gm < 0) {
				return nil
			} else {
				um1 := (um | gm)
				cr := xaBeX64PpHbmChkCm(
					[]any{3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10},
					ins,
					r1,
					gm,
					cm,
					lblToBid,
					liveInM,
					retMask,
					bcm,
					rc,
				)
				km1 := func() any {
					if ((op == 4) &&
						numberp(nth(2, ins)) &&
						(!(alTruthy(xaBeX64I32Fits(nth(2, ins))))) &&
						pairp(r1) &&
						(alHead(alHead(r1)) == 263) &&
						(nth(1, alHead(r1)) == nth(1, ins)) &&
						(!(nth(2, alHead(r1)) == nth(1, ins))) &&
						alTruthy(xaBeX64PpHbmRegDeadP(nth(1, ins), alTail(r1), lblToBid, liveInM, retMask))) {
						k := nth(2, ins)
						return alPut(km, k, alWrap((func() any { if alHas(km, k) { return alGet(km, k) }; return 0 }() + 1)))
					} else {
						return km
					}
				}()
				return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, um1, alHead(cr), alTail(cr), km1)
			}
		}
	}
}

// local
func xaBeX64PpHbmBestK(ks any, km any, bestK any, bestC int64) any {
	if (ks == nil) {
		if (bestC >= 3) {
			return alCons(bestK, bestC)
		} else {
			return nil
		}
	} else {
		k := alHead(ks)
		c := alGet(km, k)
		if (c > bestC) {
			return xaBeX64PpHbmBestK(alTail(ks), km, k, c)
		} else {
			return xaBeX64PpHbmBestK(alTail(ks), km, bestK, bestC)
		}
	}
}

// local
func xaBeX64PpHbmPickReg(cands any, sm any, um int64) int64 {
	if (cands == nil) {
		return -1
	} else if (alHas(sm, alHead(cands)) && ((um & alWrap(alShl(1, alHead(cands)))) == 0)) {
		return alHead(cands)
	} else {
		return xaBeX64PpHbmPickReg(alTail(cands), sm, um)
	}
}

// local
func xaBeX64PpHbmRw(xs any, kreg int64, kv any, cval any, lblToBid any, liveInM any, retMask int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((!(cval == nil)) && (op == 1) && (nth(2, ins) == kreg) && (!(nth(1, ins) == kreg))) {
			return xaBeX64PpHbmRw(
				r1,
				kreg,
				kv,
				cval,
				lblToBid,
				liveInM,
				retMask,
				alCons([]any{4, nth(1, ins), cval}, acc),
			)
		} else if ((!(cval == nil)) &&
			(op == 145) &&
			(nth(1, ins) == 32) &&
			(nth(3, ins) == kreg) &&
			(!(nth(2, ins) == kreg))) {
			return xaBeX64PpHbmRw(
				r1,
				kreg,
				kv,
				cval,
				lblToBid,
				liveInM,
				retMask,
				alCons([]any{4, nth(2, ins), cval}, acc),
			)
		} else if ((!(cval == nil)) && (op == 136) && (nth(3, ins) == kreg)) {
			return xaBeX64PpHbmRw(
				r1,
				kreg,
				kv,
				cval,
				lblToBid,
				liveInM,
				retMask,
				alCons([]any{136, nth(1, ins), nth(2, ins), 11}, alCons([]any{4, 11, cval}, acc)),
			)
		} else if ((!(cval == nil)) && (op == 43) && (nth(3, ins) == kreg)) {
			st43 := func() any { if (xaListLen(ins) == 5) { return []any{43, nth(1, ins), nth(2, ins), 11, nth(4, ins)} }; return []any{43, nth(1, ins), nth(2, ins), 11} }()
			return xaBeX64PpHbmRw(
				r1,
				kreg,
				kv,
				cval,
				lblToBid,
				liveInM,
				retMask,
				alCons(st43, alCons([]any{4, 11, cval}, acc)),
			)
		} else if ((op == 4) &&
			alEqual(nth(2, ins), kv) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 263) &&
			(nth(1, alHead(r1)) == nth(1, ins)) &&
			(!(nth(2, alHead(r1)) == nth(1, ins))) &&
			alTruthy(xaBeX64PpHbmRegDeadP(nth(1, ins), alTail(r1), lblToBid, liveInM, retMask))) {
			return xaBeX64PpHbmRw(
				alTail(r1),
				kreg,
				kv,
				cval,
				lblToBid,
				liveInM,
				retMask,
				alCons([]any{263, kreg, nth(2, alHead(r1))}, acc),
			)
		} else {
			return xaBeX64PpHbmRw(r1, kreg, kv, cval, lblToBid, liveInM, retMask, alCons(ins, acc))
		}
	}
}

// local
func xaBeX64PpHbmReplaceInit(pfx any, kreg int64, kv any, cval any) any {
	if ((!(cval == nil)) && pairp(pfx) && alEqual(alHead(pfx), []any{4, kreg, cval})) {
		return alCons([]any{4, kreg, kv}, alTail(pfx))
	} else {
		return alCons([]any{4, kreg, kv}, pfx)
	}
}

// local
func xaBeX64PpHbmHasBtP(xs any) bool {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 263) {
		return true
	} else {
		return xaBeX64PpHbmHasBtP(alTail(xs))
	}
}

// Strict `mir-nhr`-aligned non-returning fatal trap allowlist (exact subset of `xav-amir-nhr-fatal-trap-p` and
// `xa-be-x64-noreturn-rt-p`; excludes `rt_b_error`, `rt_err_user`, `rt_fatal_str`, and returning `rt_err_i64_msg`).
// local
func xaBeX64CrfNhrFatalTrapP(tgt string) bool {
	return (alEqual(tgt, "rt_prim_oob") ||
		alEqual(tgt, "rt_prim_oob_val") ||
		alEqual(tgt, "rt_div_zero") ||
		alEqual(tgt, "rt_gc_oom") ||
		alEqual(tgt, "rt_sb_stack_err") ||
		alEqual(tgt, "rt_sandbox_fuel_err") ||
		alEqual(tgt, "rt_err_pair") ||
		alEqual(tgt, "rt_err_pair_val") ||
		alEqual(tgt, "rt_err_not_num") ||
		alEqual(tgt, "rt_err_not_num_val") ||
		alEqual(tgt, "rt_err_not_str") ||
		alEqual(tgt, "rt_err_not_str_val") ||
		alEqual(tgt, "rt_err_not_vec") ||
		alEqual(tgt, "rt_err_arity") ||
		alEqual(tgt, "rt_err_notfn") ||
		alEqual(tgt, "rt_err_type") ||
		alEqual(tgt, "rt_err_type_val") ||
		alEqual(tgt, "rt_err_i64raw_ovf") ||
		alEqual(tgt, "rt_err_not_map") ||
		alEqual(tgt, "rt_err_not_slice") ||
		alEqual(tgt, "rt_err_i32_rng") ||
		alEqual(tgt, "rt_err_u8_rng") ||
		alEqual(tgt, "rt_err_depth") ||
		alEqual(tgt, "rt_err_str_big") ||
		alEqual(tgt, "rt_err_str_big_val") ||
		alEqual(tgt, "rt_err_i64_val") ||
		alEqual(tgt, "rt_err_expects") ||
		alEqual(tgt, "rt_err_arity_clo") ||
		alEqual(tgt, "rt_err_len_type") ||
		alEqual(tgt, "rt_err_vsz") ||
		alEqual(tgt, "rt_err_not_f64") ||
		alEqual(tgt, "rt_err_not_i64v") ||
		alEqual(tgt, "rt_err_not_f64v") ||
		alEqual(tgt, "rt_err_not_f32v") ||
		alEqual(tgt, "rt_err_not_i32v") ||
		alEqual(tgt, "rt_err_not_u8v") ||
		alEqual(tgt, "rt_err_f32add_len") ||
		alEqual(tgt, "rt_err_i32add_len") ||
		alEqual(tgt, "rt_err_nul") ||
		alEqual(tgt, "rt_err_io") ||
		alEqual(tgt, "rt_err_f64_int") ||
		alEqual(tgt, "rt_err_arena_depth") ||
		alEqual(tgt, "rt_err_catch_depth"))
}

// True when `ir` satisfies `mir-nhr` self-recursive non-allocating rules: zero TC alloc/catch writes, zero `r12`/`r13`,
// and every `(9 tgt)` call strictly targets `fn-lbl` or an audited `mir-nhr` fatal trap.
// local
func xaBeX64CrfSelfNogcScan(xs any, fnLbl string) bool {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 53) ||
			(op == 54) ||
			(op == 55) ||
			(op == 243) ||
			(op == 244) ||
			(op == 59) ||
			(op == 60) ||
			(op == 177) ||
			(op == 178)) {
			return nil
		} else if (((op == 71) || (op == 150)) &&
			numberp(nth(1, ins)) &&
			((nth(1, ins) == 208) || (nth(1, ins) == 70016) || (nth(1, ins) == 70024))) {
			return nil
		} else if (op == 9) {
			tgt := nth(1, ins)
			if (stringp(tgt) && (alEqual(tgt, fnLbl) || alTruthy(xaBeX64CrfNhrFatalTrapP(tgt)))) {
				return xaBeX64CrfSelfNogcScan(alTail(xs), fnLbl)
			} else {
				panic("non-exhaustive")
			}
		} else {
			return xaBeX64CrfSelfNogcScan(alTail(xs), fnLbl)
		}
	}
}

// Reachability walk checking that `want-epi` (`t` = post-prologue body, `nil` = pre-prologue shrink-wrap prefix)
// reaches ONLY matching exits (matched epilogues iff `want-epi`, bare `(21)` iff `not want-epi`), never calls `(9 ...)`
// before `(18 5)` (preserving 16-byte stack alignment), and never re-enters `(18 5)`.
// local
func xaBeX64CrfExitsWl(xs any, wl any, seen any, tails any, saves any, wantEpi bool, fuel int64) bool {
	if (fuel <= 0) {
		return nil
	} else if (xs == nil) {
		if (wl == nil) {
			return true
		} else {
			return xaBeX64CrfExitsWl(alHead(wl), alTail(wl), seen, tails, saves, wantEpi, alWrap((fuel - 1)))
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEqual(ins, []any{18, 5}) {
			if alTruthy(wantEpi) {
				return nil
			} else if (wl == nil) {
				return true
			} else {
				return xaBeX64CrfExitsWl(alHead(wl), alTail(wl), seen, tails, saves, wantEpi, alWrap((fuel - 1)))
			}
		} else if ((!alTruthy(wantEpi)) && (op == 9)) {
			return nil
		} else if alTruthy(func() any {
			em := xaBeX64CrfMatchEpi(xs, saves)
			return (!(em == nil))
		}()) {
			if (!alTruthy(wantEpi)) {
				return nil
			} else if (wl == nil) {
				return true
			} else {
				return xaBeX64CrfExitsWl(alHead(wl), alTail(wl), seen, tails, saves, wantEpi, alWrap((fuel - 1)))
			}
		} else if (op == 21) {
			if alTruthy(wantEpi) {
				return nil
			} else if (wl == nil) {
				return true
			} else {
				return xaBeX64CrfExitsWl(alHead(wl), alTail(wl), seen, tails, saves, wantEpi, alWrap((fuel - 1)))
			}
		} else if (((op == 7) || (op == 8)) && alHas(tails, nth(1, ins))) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64CrfExitsWl(alHead(wl), alTail(wl), seen, tails, saves, wantEpi, alWrap((fuel - 1)))
				}
			} else {
				return xaBeX64CrfExitsWl(
					alGet(tails, lbl),
					wl,
					alPut(seen, lbl, true),
					tails,
					saves,
					wantEpi,
					alWrap((fuel - 1)),
				)
			}
		} else if ((op == 7) || (op == 8) || (op == 75)) {
			if (wl == nil) {
				return true
			} else {
				return xaBeX64CrfExitsWl(alHead(wl), alTail(wl), seen, tails, saves, wantEpi, alWrap((fuel - 1)))
			}
		} else if (((op == 5) || (op == 6)) && alHas(tails, nth(2, ins))) {
			lbl := nth(2, ins)
			if alHas(seen, lbl) {
				return xaBeX64CrfExitsWl(alTail(xs), wl, seen, tails, saves, wantEpi, alWrap((fuel - 1)))
			} else {
				return xaBeX64CrfExitsWl(
					alTail(xs),
					alCons(alGet(tails, lbl), wl),
					alPut(seen, lbl, true),
					tails,
					saves,
					wantEpi,
					alWrap((fuel - 1)),
				)
			}
		} else if (op == 0) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				if (wl == nil) {
					return true
				} else {
					return xaBeX64CrfExitsWl(alHead(wl), alTail(wl), seen, tails, saves, wantEpi, alWrap((fuel - 1)))
				}
			} else {
				return xaBeX64CrfExitsWl(
					alTail(xs),
					wl,
					alPut(seen, lbl, true),
					tails,
					saves,
					wantEpi,
					alWrap((fuel - 1)),
				)
			}
		} else {
			return xaBeX64CrfExitsWl(alTail(xs), wl, seen, tails, saves, wantEpi, alWrap((fuel - 1)))
		}
	}
}

// Find the instruction tail immediately after the matched prologue `(18 5) ...`, or nil.
// local
func xaBeX64CrfAfterPro(xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), []any{18, 5}) {
		pm := xaBeX64CrfMatchPro(xs)
		if (pm == nil) {
			return nil
		} else {
			return alTail(pm)
		}
	} else {
		return xaBeX64CrfAfterPro(alTail(xs))
	}
}

// True when `ir` is eligible for SysV self-recursive zero-alloc push/pop compaction (disjoint pre/post exits, no r12/r13).
func xaBeX64CrfSelfNogcOkP(ir any, saves any, usedCs int64, hasTrapJmp any) bool {
	return ((!alTruthy(hasTrapJmp)) &&
		((usedCs & 12288) == 0) &&
		(!alTruthy(xaBeX64CrfHasHeapP(saves))) &&
		pairp(ir) &&
		(alHead(alHead(ir)) == 0) &&
		stringp(nth(1, alHead(ir))) &&
		alTruthy(xaBeX64CrfSelfNogcScan(ir, nth(1, alHead(ir)))) &&
		alTruthy(func() any {
			after := xaBeX64CrfAfterPro(ir)
			tails := xaBeX64PpLblTails(ir, map[any]any{})
			return alAnd(
				(!(after == nil)),
				func() any {
					return alAnd(
						xaBeX64CrfExitsWl(ir, nil, map[any]any{}, tails, saves, nil, 2048),
						func() any {
							return xaBeX64CrfExitsWl(after, nil, map[any]any{}, tails, saves, true, 2048)
						},
					)
				},
			)
		}()))
}

// Run final x86-64 MIR polish passes (`inv-br` -> `hoist-bt-mask` -> `demote-movsxd-rx32` -> `reloc-bridge` -> `thread-cmp-jmp` -> `align-back-loops`).
func xaBeX64PpHoistBtMaskEx(ir any, noMvRetP any, relocOkP any) any {
	ir0 := xaBeX64PpInvBrRw(ir, nil)
	hbm := func() any {
		if (!alTruthy(xaBeX64PpHbmHasBtP(ir0))) {
			return alCons(ir0, nil)
		} else {
			refM := xaBeX64CollectRefLbls(ir0, map[any]any{})
			pro := xaBeX64PpHbmPro(ir0, 0, refM, nil, map[any]any{}, map[any]any{}, 0)
			if (pro == nil) {
				return alCons(ir0, nil)
			} else {
				pfx := nth(0, pro)
				sm := nth(1, pro)
				rest := nth(2, pro)
				cm := nth(3, pro)
				pwM := nth(4, pro)
				sp := xaBeX64LvSplit(ir0, refM, nil, 0, nil, nil, nil, (!alTruthy(noMvRetP)), nil, map[any]any{})
				blksRaw := nth(0, sp)
				lblToBid := nth(1, sp)
				retMask := func() any {
					if alTruthy(nth(2, sp)) {
						return 61759
					} else if alEq(noMvRetP, alSym("sr1")) {
						return 61497
					} else {
						return 61501
					}
				}()
				retBlk := func() any {
					if alTruthy(nth(2, sp)) {
						return 263
					} else if alEq(noMvRetP, alSym("sr1")) {
						return 0
					} else {
						return 4
					}
				}()
				blks := func() any { if (blksRaw == nil) { return nil }; return xaBeX64LvPrepBlks(blksRaw, lblToBid, nil, retMask, nil) }()
				liveInM := func() any { if (blks == nil) { return nil }; return xaBeX64LvSolve(blks, alLen(blks)) }()
				if (liveInM == nil) {
					return alCons(ir0, nil)
				} else {
					sc := xaBeX64PpHbmScan(
						rest,
						sm,
						cm,
						lblToBid,
						liveInM,
						retMask,
						(pwM | retBlk),
						retBlk,
						0,
						map[any]any{},
					)
					if ((sc == nil) || (alLen(nth(1, sc)) == 0)) {
						return alCons(ir0, []any{lblToBid, liveInM, retMask, -1})
					} else {
						bk := xaBeX64PpHbmBestK(mapKeys(nth(1, sc)), nth(1, sc), nil, 0)
						kv := func() any { if (bk == nil) { return nil }; return alHead(bk) }()
						bc := func() any { if (bk == nil) { return 0 }; return alTail(bk) }()
						fr := func() any { if (kv == nil) { return -1 }; return xaBeX64PpHbmPickReg([]any{14, 15, 3, 12, 13}, sm, nth(0, sc)) }()
						cr := func() any { if ((fr < 0) && (!(kv == nil)) && (bc >= 5) && (alWrap((2 * bc)) > nth(3, sc))) { return xaBeX64PpHbmPickReg([]any{3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10}, cm, nth(2, sc)) }; return -1 }()
						kreg := func() any { if (fr >= 0) { return fr }; return cr }()
						cval := func() any { if ((fr < 0) && (cr >= 0)) { return alGet(cm, cr) }; return nil }()
						if (kreg < 0) {
							return alCons(ir0, []any{lblToBid, liveInM, retMask, -1})
						} else {
							return alCons(xaRevPrepend(
								xaBeX64PpHbmReplaceInit(pfx, kreg, kv, cval),
								xaBeX64PpHbmRw(rest, kreg, kv, cval, lblToBid, liveInM, retMask, nil),
							), []any{lblToBid, liveInM, retMask, kreg})
						}
					}
				}
			}
		}
	}()
	irDm0 := xaBeX64PpDemoteMovsxdRx32Ex(alHead(hbm), noMvRetP, alTail(hbm))
	sldR := func() any { if alEq(relocOkP, alSym("o2")) { return xaBeX64PpSinkLd32CmpEx(irDm0, noMvRetP, alTail(hbm)) }; return alCons(irDm0, alTail(hbm)) }()
	irSld := alHead(sldR)
	irLc := func() any {
		if alEq(relocOkP, alSym("o2")) {
			return xaBeX64PpLcStlf(
				irSld,
				noMvRetP,
				func() any { if alEq(irSld, irDm0) { return alTail(sldR) }; return nil }(),
			)
		} else {
			return irSld
		}
	}()
	irDm1 := func() any {
		if alTruthy(relocOkP) {
			return xaBeX64PpCmovStlfFwd(
				irLc,
				noMvRetP,
				func() any { if (alEq(irLc, irSld) && alEq(irSld, irDm0)) { return alTail(hbm) }; return nil }(),
			)
		} else {
			return irLc
		}
	}()
	irDm := xaBeX64PpThreadCmpJmp(irDm1)
	irRb := func() any { if alTruthy(relocOkP) { return xaBeX64PpRelocBridge(irDm) }; return irDm }()
	return xaBeX64PpAlignBackLoopsEx(irRb, alEq(relocOkP, alSym("o2")))
}

func xaBeX64PpHoistBtMask(ir any, noMvRetP any) any {
	return xaBeX64PpHoistBtMaskEx(ir, noMvRetP, nil)
}

func xaBeX64PpDm120LblMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaBeX64PpDm120LblMap(
			alTail(xs),
			func() any { if ((alHead(ins) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) { return alPut(m, nth(1, ins), alTail(xs)) }; return m }(),
		)
	}
}

// True when `d` is dead at `xs`: either proven dead by `xa-be-x64-pp-r2-dead-sr-p`, or `d == 0` (`%rax`)
// immediately before a direct Alien `xfn_` call (never varargs; never reads `%rax` on entry; overwrites `%rax`).
// local
func xaBeX64PpDm120DeadP(d int64, xs any, ltM any, noMvRetP any) bool {
	return (alTruthy(xaBeX64PpR2DeadSrP(d, xs, ltM, noMvRetP, 96)) ||
		((d == 0) &&
			pairp(xs) &&
			alTruthy(func() any {
				i0 := alHead(xs)
				o0 := alHead(i0)
				cIns := func() any {
					if (o0 == 9) {
						return i0
					} else if ((o0 == 1) && (!(nth(2, i0) == 0)) && pairp(alTail(xs)) && (alHead(alHead(alTail(xs))) == 9)) {
						return alHead(alTail(xs))
					} else {
						return nil
					}
				}()
				return alAnd(
					(!(cIns == nil)),
					func() any {
						return alAnd(
							stringp(nth(1, cIns)),
							func() any {
								return alAnd((alLen(nth(1, cIns)) >= 4), func() any { return stringEqAt(nth(1, cIns), 0, "xfn_") })
							},
						)
					},
				)
			}())))
}

// True when `d` is only read in low-32-bit positions (`43`/`136` value operand) across a straight-line window `k`
// of non-clobbering 32-bit loads/stores and is dead afterwards (demotes interleaved 2-load/2-store swaps!).
// local
func xaBeX64PpDm120Low32WinP(d int64, xs any, k int64, ltM any, noMvRetP any, seen any) bool {
	if (alTruthy(seen) && alTruthy(xaBeX64PpDm120DeadP(d, xs, ltM, noMvRetP))) {
		return true
	} else if ((xs == nil) || (k <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 43) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
			return xaBeX64PpDm120Low32WinP(
				d,
				alTail(xs),
				alWrap((k - 1)),
				ltM,
				noMvRetP,
				alOr(seen, func() any { return (nth(3, ins) == d) }),
			)
		} else if ((op == 136) && (!(nth(1, ins) == d))) {
			return xaBeX64PpDm120Low32WinP(
				d,
				alTail(xs),
				alWrap((k - 1)),
				ltM,
				noMvRetP,
				alOr(seen, func() any { return (nth(3, ins) == d) }),
			)
		} else if (((op == 120) || (op == 42)) &&
			(!(nth(1, ins) == d)) &&
			(!(nth(2, ins) == d)) &&
			(!(nth(3, ins) == d))) {
			return xaBeX64PpDm120Low32WinP(d, alTail(xs), alWrap((k - 1)), ltM, noMvRetP, seen)
		} else if ((op == 135) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
			return xaBeX64PpDm120Low32WinP(d, alTail(xs), alWrap((k - 1)), ltM, noMvRetP, seen)
		} else {
			return nil
		}
	}
}

// True when `d` is consumed solely by a zero-testing `or` chain (`(25 a b)` -> `[(25 ...)]` -> `[(28 a a)]` -> `(5|6 "e"|"ne" L)`)
// across up to `k` non-clobbering 32-bit loads, with every `or`-accumulated reg & RFLAGS dead on both exits.
// Bit-exact: `(sext32(x) | y) == 0 <=> (zext32(x) | y) == 0` when `y`'s high 32 bits match `0` iff `y == 0` (true for all zext32/sext32)!
// local
func xaBeX64PpDm120Or0P(d int64, xs any, k int64, ltM any, noMvRetP any, orDone bool) bool {
	if ((xs == nil) || (k <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if (alTruthy(orDone) &&
			((op == 5) || (op == 6)) &&
			(alEqual(nth(1, ins), "e") || alEqual(nth(1, ins), "ne"))) {
			tl := alGet(ltM, nth(2, ins))
			return ((!(tl == nil)) &&
				alTruthy(xaBeX64PpR2DeadSrP(d, alCons(ins, r1), ltM, noMvRetP, 96)) &&
				alTruthy(xaBeX64PpR2FlagsDeadLtP(r1, ltM, 16)) &&
				alTruthy(xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16)))
		} else if (alTruthy(orDone) && (op == 28) && (nth(1, ins) == d) && (nth(2, ins) == d)) {
			return xaBeX64PpDm120Or0P(d, r1, alWrap((k - 1)), ltM, noMvRetP, true)
		} else if ((op == 25) &&
			((nth(1, ins) == d) || (nth(2, ins) == d)) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5))) {
			dst := nth(1, ins)
			return (((dst == d) || alTruthy(xaBeX64PpR2DeadSrP(d, r1, ltM, noMvRetP, 96))) &&
				alTruthy(xaBeX64PpDm120Or0P(dst, r1, alWrap((k - 1)), ltM, noMvRetP, true)))
		} else if (((op == 120) || (op == 42)) &&
			(!(nth(1, ins) == d)) &&
			(!(nth(2, ins) == d)) &&
			(!(nth(3, ins) == d))) {
			return xaBeX64PpDm120Or0P(d, r1, alWrap((k - 1)), ltM, noMvRetP, orDone)
		} else if (((op == 135) || (op == 261)) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
			return xaBeX64PpDm120Or0P(d, r1, alWrap((k - 1)), ltM, noMvRetP, orDone)
		} else {
			return nil
		}
	}
}

// Helper for `dm120` Case (C): true when `xs` starts with `(28 d d | 10 d K)` (`0 <= K <= 2^31-1`) + `(5 "e"|"ne" L)`
// with flags dead and `d` dead (or low-32-store-only) on both exits.
// local
func xaBeX64PpDm120CP(d int64, xs any, ltM any, noMvRetP any) bool {
	if ((!pairp(xs)) || (!pairp(alTail(xs)))) {
		return nil
	} else {
		i1 := alHead(xs)
		i2 := alHead(alTail(xs))
		r2 := alTail(alTail(xs))
		o1 := alHead(i1)
		o2 := alHead(i2)
		return ((o2 == 5) &&
			(alEqual(nth(1, i2), "e") || alEqual(nth(1, i2), "ne")) &&
			(((o1 == 28) && (nth(1, i1) == d) && (nth(2, i1) == d)) ||
				((o1 == 10) &&
					(nth(1, i1) == d) &&
					numberp(nth(2, i1)) &&
					(!(f64p(nth(2, i1)))) &&
					(nth(2, i1) >= 0) &&
					(nth(2, i1) <= 2147483647))) &&
			alTruthy(func() any {
				tl := alGet(ltM, nth(2, i2))
				return alAnd(
					(!(tl == nil)),
					func() any {
						return alAnd(
							xaBeX64PpR2FlagsDeadLtP(r2, ltM, 16),
							func() any {
								return alAnd(
									xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16),
									func() any {
										return alOr(
											xaBeX64PpR2DeadSrP(d, alCons(i2, r2), ltM, noMvRetP, 96),
											func() any {
												return alAnd(
													xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96),
													func() any {
														return xaBeX64PpDm120Low32WinP(d, r2, 2, ltM, noMvRetP, nil)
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
			}()))
	}
}

// Helper for `dm120` Case (C2): skip one independent `(22|10|28) + (5 cc L0)` (with `d` untouched and dead at `L0`)
// before a Case (C) test/cmp on `d`, plus Case (F): optional `(0 L)` followed by `(145 32 d2 d)` (`sext32`, reads only low 32b).
// local
func xaBeX64PpDm120ExtP(d int64, r1 any, ltM any, noMvRetP any) bool {
	i1 := alHead(r1)
	i2 := alHead(alTail(r1))
	r2 := alTail(alTail(r1))
	o1 := alHead(i1)
	o2 := alHead(i2)
	return (((o2 == 5) &&
			((((o1 == 22) || (o1 == 28)) && (!(nth(1, i1) == d)) && (!(nth(2, i1) == d))) ||
				((o1 == 10) && (!(nth(1, i1) == d)))) &&
			alTruthy(func() any {
				tl0 := alGet(ltM, nth(2, i2))
				return alAnd(
					(!(tl0 == nil)),
					func() any {
						return alAnd(
							xaBeX64PpR2DeadSrP(d, tl0, ltM, noMvRetP, 96),
							func() any {
								return xaBeX64PpDm120CP(d, r2, ltM, noMvRetP)
							},
						)
					},
				)
			}())) ||
		alTruthy(func() any {
			nx := func() any { if (o1 == 0) { return i2 }; return i1 }()
			rn := func() any { if (o1 == 0) { return r2 }; return alTail(r1) }()
			return alAnd(
				(alHead(nx) == 145),
				func() any {
					return alAnd(
						(nth(1, nx) == 32),
						func() any {
							return alAnd(
								(nth(3, nx) == d),
								func() any {
									return alOr((nth(2, nx) == d), func() any { return xaBeX64PpR2DeadSrP(d, rn, ltM, noMvRetP, 96) })
								},
							)
						},
					)
				},
			)
		}()))
}

// local
func xaBeX64PpDm120OkP(d int64, r1 any, ltM any, noMvRetP any) bool {
	if ((d == 4) || (d == 5) || (!pairp(r1)) || (!pairp(alTail(r1)))) {
		return nil
	} else {
		i1 := alHead(r1)
		i2 := alHead(alTail(r1))
		r2 := alTail(alTail(r1))
		o1 := alHead(i1)
		o2 := alHead(i2)
		if ((o1 == 263) &&
			(nth(2, i1) == d) &&
			(!(nth(1, i1) == d)) &&
			(o2 == 5) &&
			(alEqual(nth(1, i2), "b") || alEqual(nth(1, i2), "ae"))) {
			tl1 := alGet(ltM, nth(2, i2))
			return ((!(tl1 == nil)) &&
				alTruthy(xaBeX64PpR2DeadSrP(d, tl1, ltM, noMvRetP, 96)) &&
				(alTruthy(xaBeX64PpR2DeadSrP(d, r2, ltM, noMvRetP, 96)) ||
					(pairp(r2) &&
						pairp(alTail(r2)) &&
						alTruthy(func() any {
							c3 := alHead(r2)
							j3 := alHead(alTail(r2))
							r3 := alTail(alTail(r2))
							tl2 := func() any { if (alHead(j3) == 5) { return alGet(ltM, nth(2, j3)) }; return nil }()
							return alAnd(
								(alHead(c3) == 10),
								func() any {
									return alAnd(
										(nth(1, c3) == d),
										func() any {
											return alAnd(
												numberp(nth(2, c3)),
												func() any {
													return alAnd(
														(!(f64p(nth(2, c3)))),
														func() any {
															return alAnd(
																(nth(2, c3) >= 0),
																func() any {
																	return alAnd(
																		(nth(2, c3) <= 2147483647),
																		func() any {
																			return alAnd(
																				(alHead(j3) == 5),
																				func() any {
																					return alAnd(
																						(alEqual(nth(1, j3), "e") || alEqual(nth(1, j3), "ne")),
																						func() any {
																							return alAnd(
																								(!(tl2 == nil)),
																								func() any {
																									return alAnd(
																										xaBeX64PpR2DeadSrP(d, alCons(j3, r3), ltM, noMvRetP, 96),
																										func() any {
																											return alAnd(
																												xaBeX64PpR2FlagsDeadLtP(r3, ltM, 16),
																												func() any {
																													return xaBeX64PpR2FlagsDeadLtP(tl2, ltM, 16)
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
						}()))))
		} else if (((o1 == 31) || (o1 == 32) || (o1 == 33)) &&
			(nth(1, i1) == d) &&
			(((o2 == 43) && (nth(3, i2) == d) && (!(nth(1, i2) == d)) && (!(nth(2, i2) == d))) ||
				((o2 == 136) && (nth(3, i2) == d) && (!(nth(1, i2) == d)))) &&
			alTruthy(xaBeX64PpR2DeadSrP(d, r2, ltM, noMvRetP, 96)) &&
			alTruthy(xaBeX64PpR2FlagsDeadLtP(r2, ltM, 16))) {
			return true
		} else if alTruthy(xaBeX64PpDm120CP(d, r1, ltM, noMvRetP)) {
			return true
		} else if alTruthy(xaBeX64PpDm120ExtP(d, r1, ltM, noMvRetP)) {
			return true
		} else if alTruthy(xaBeX64PpDm120Low32WinP(d, r1, 4, ltM, noMvRetP, nil)) {
			return true
		} else if alTruthy(xaBeX64PpDm120Or0P(d, r1, 5, ltM, noMvRetP, nil)) {
			return true
		} else {
			return nil
		}
	}
}

// Demote `op 120` (`movsxd r64, dword [b+i*4+d]`) -> zero-extending `op 42` (`mov r32, dword [b+i*4+d]`)
// whenever `d`'s upper 32 bits are provably unobservable (Patterns A/B/C/D), eliminating Zen 4's ~12-cycle
// 32->64 sign-extending STLF replay stall with ZERO extra instructions!
// R21-2: Parallelize 32-bit in-place `+1` overflow checks & break serial copy chains:
//   (1) `(135 d b o) (145 32 d d) (11 d 1) (10 d 2147483647) (5 "g" L) [(0 Lmid-unref)] (136 b o d)` with `d` & flags
//       dead at `L` and after `(136 b o d)` -> `(135 d b o) (10 d 2147483647) (5 "e" L) (11 d 1) (136 b o d)`.
//   (2) `(1 b a) (1 c b)` -> `(1 b a) (1 c a)`, and `(1 b a) (10 b K)` -> `(1 b a) (10 a K)` (breaks serial chains!).
// R24-3: Exact 32-bit `add32-ri` (`op 266`) + `jo` overflow-check fusion for in-place `i32` `+K` (`1 <= K <= 127`)
// increments on `[b+o]` (eliminates `movslq` + 7-byte `cmp $0x7fffffff` while preserving exact `INT32_MAX` trap).
// local
func xaBeX64PpI32IncTry(xs any, ltM any, refM any, hasInd bool, noMvRetP any) any {
	if ((xs == nil) ||
		(alTail(xs) == nil) ||
		(alTail(alTail(xs)) == nil) ||
		(alTail(alTail(alTail(xs))) == nil) ||
		(alTail(alTail(alTail(alTail(xs)))) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		i4 := nth(4, xs)
		t5 := alTail(alTail(alTail(alTail(alTail(xs)))))
		if ((alHead(i0) == 135) &&
			pairp(t5) &&
			alTruthy(func() any {
				skipL := alAnd(
					(!alTruthy(hasInd)),
					func() any {
						return alAnd(
							pairp(alTail(t5)),
							func() any {
								return alAnd(
									(alHead(alHead(t5)) == 0),
									func() any {
										return alAnd(
											xaBeX64PeepLocalLblP(nth(1, alHead(t5))),
											func() any {
												return (!(alHas(refM, nth(1, alHead(t5)))))
											},
										)
									},
								)
							},
						)
					},
				)
				i5 := func() any { if alTruthy(skipL) { return alHead(alTail(t5)) }; return alHead(t5) }()
				rest := func() any { if alTruthy(skipL) { return alTail(alTail(t5)) }; return alTail(t5) }()
				d := nth(1, i0)
				b := nth(2, i0)
				o := nth(3, i0)
				return alAnd(
					(!(d == 4)),
					func() any {
						return alAnd(
							(!(d == 5)),
							func() any {
								return alAnd(
									(!(d == b)),
									func() any {
										return alAnd(
											alEqual(i1, []any{145, 32, d, d}),
											func() any {
												return alAnd(
													(alHead(i2) == 11),
													func() any {
														return alAnd(
															(nth(1, i2) == d),
															func() any {
																return alAnd(
																	numberp(nth(2, i2)),
																	func() any {
																		return alAnd(
																			(!(f64p(nth(2, i2)))),
																			func() any {
																				return alAnd(
																					(nth(2, i2) >= 1),
																					func() any {
																						return alAnd(
																							(nth(2, i2) <= 127),
																							func() any {
																								return alAnd(
																									alEqual(i3, []any{10, d, 2147483647}),
																									func() any {
																										return alAnd(
																											(alHead(i4) == 5),
																											func() any {
																												return alAnd(
																													alEqual(nth(1, i4), "g"),
																													func() any {
																														return alAnd(
																															alEqual(i5, []any{136, b, o, d}),
																															func() any {
																																return func() any {
																																	tl := alGet(ltM, nth(2, i4))
																																	return alAnd(
																																		(!(tl == nil)),
																																		func() any {
																																			return alAnd(
																																				xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96),
																																				func() any {
																																					return alAnd(
																																						xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16),
																																						func() any {
																																							return alAnd(
																																								xaBeX64PpR2DeadSrP(d, rest, ltM, noMvRetP, 96),
																																								func() any {
																																									return xaBeX64PpR2FlagsDeadLtP(rest, ltM, 16)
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
			skipL := alAnd(
				(!alTruthy(hasInd)),
				func() any {
					return alAnd(
						pairp(alTail(t5)),
						func() any {
							return alAnd(
								(alHead(alHead(t5)) == 0),
								func() any {
									return alAnd(
										xaBeX64PeepLocalLblP(nth(1, alHead(t5))),
										func() any {
											return (!(alHas(refM, nth(1, alHead(t5)))))
										},
									)
								},
							)
						},
					)
				},
			)
			i5 := func() any { if alTruthy(skipL) { return alHead(alTail(t5)) }; return alHead(t5) }()
			rest := func() any { if alTruthy(skipL) { return alTail(alTail(t5)) }; return alTail(t5) }()
			return alCons([]any{i0, []any{266, nth(1, i0), nth(2, i2)}, []any{5, "o", nth(2, i4)}, i5}, rest)
		} else if ((alHead(i0) == 135) &&
			alTruthy(func() any {
				d := nth(1, i0)
				b := nth(2, i0)
				o := nth(3, i0)
				return alAnd(
					(!(d == 4)),
					func() any {
						return alAnd(
							(!(d == 5)),
							func() any {
								return alAnd(
									(!(d == b)),
									func() any {
										return alAnd(
											alEqual(i1, []any{10, d, 2147483647}),
											func() any {
												return alAnd(
													(alHead(i2) == 5),
													func() any {
														return alAnd(
															alEqual(nth(1, i2), "e"),
															func() any {
																return alAnd(
																	alEqual(i3, []any{11, d, 1}),
																	func() any {
																		return alAnd(
																			alEqual(i4, []any{136, b, o, d}),
																			func() any {
																				return func() any {
																					tl := alGet(ltM, nth(2, i2))
																					return alAnd(
																						(!(tl == nil)),
																						func() any {
																							return alAnd(
																								xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96),
																								func() any {
																									return alAnd(
																										xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16),
																										func() any {
																											return alAnd(
																												xaBeX64PpR2DeadSrP(d, t5, ltM, noMvRetP, 96),
																												func() any {
																													return xaBeX64PpR2FlagsDeadLtP(t5, ltM, 16)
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
			}())) {
			return alCons([]any{i0, []any{266, nth(1, i0), 1}, []any{5, "o", nth(2, i2)}, i4}, t5)
		} else {
			return nil
		}
	}
}

// R24-3B: Exact 32-bit `add32-ri` (`op 266`) + `jo` fusion for indexed `i32` `-1` decrements (also folding trailing
// `cmp d, 1; je/jne L2` into the zero flag already set by `addl $-1, d32`, preserved across `jo` and `movl`!).
// local
func xaBeX64PpI32DecTry(xs any, ltM any, noMvRetP any) any {
	if ((xs == nil) ||
		(alTail(xs) == nil) ||
		(alTail(alTail(xs)) == nil) ||
		(alTail(alTail(alTail(xs))) == nil) ||
		(alTail(alTail(alTail(alTail(xs)))) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		i4 := nth(4, xs)
		r5 := alTail(alTail(alTail(alTail(alTail(xs)))))
		if ((alHead(i0) == 120) &&
			(alHead(i1) == 14) &&
			(alHead(i2) == 10) &&
			(alHead(i3) == 5) &&
			(alHead(i4) == 43) &&
			alTruthy(func() any {
				d := nth(1, i0)
				b := nth(2, i0)
				ix := nth(3, i0)
				disp := xaIdxDisp(i0)
				r := nth(1, i1)
				return ((!(d == 4)) &&
					(!(d == 5)) &&
					(!(r == 4)) &&
					(!(r == 5)) &&
					(!(d == b)) &&
					(!(d == ix)) &&
					(!(r == d)) &&
					(!(r == b)) &&
					(!(r == ix)) &&
					(nth(2, i1) == d) &&
					alEqual(nth(3, i1), -1) &&
					(nth(1, i2) == r) &&
					alEqual(nth(2, i2), -2147483648) &&
					alEqual(nth(1, i3), "l") &&
					(nth(1, i4) == b) &&
					(nth(2, i4) == ix) &&
					(nth(3, i4) == r) &&
					(xaIdxDisp(i4) == disp))
			}())) {
			d := nth(1, i0)
			b := nth(2, i0)
			ix := nth(3, i0)
			disp := xaIdxDisp(i0)
			r := nth(1, i1)
			tl := alGet(ltM, nth(2, i3))
			stD := func() any { if (xaListLen(i4) == 5) { return []any{43, b, ix, d, nth(4, i4)} }; return []any{43, b, ix, d} }()
			trOk := alAnd(
				(!(tl == nil)),
				func() any {
					return alAnd(
						xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96),
						func() any {
							return alAnd(
								xaBeX64PpR2DeadSrP(r, tl, ltM, noMvRetP, 96),
								func() any {
									return xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16)
								},
							)
						},
					)
				},
			)
			if (!alTruthy(trOk)) {
				return nil
			} else {
				if (pairp(r5) &&
					pairp(alTail(r5)) &&
					alEqual(alHead(r5), []any{10, d, 1}) &&
					(alHead(alHead(alTail(r5))) == 5) &&
					(alEqual(nth(1, alHead(alTail(r5))), "e") || alEqual(nth(1, alHead(alTail(r5))), "ne")) &&
					alTruthy(func() any {
						j2 := alHead(alTail(r5))
						r7 := alTail(alTail(r5))
						tl2 := alGet(ltM, nth(2, j2))
						return alAnd(
							(!(tl2 == nil)),
							func() any {
								return alAnd(
									xaBeX64PpR2DeadSrP(d, tl2, ltM, noMvRetP, 96),
									func() any {
										return alAnd(
											xaBeX64PpR2DeadSrP(r, tl2, ltM, noMvRetP, 96),
											func() any {
												return alAnd(
													xaBeX64PpR2FlagsDeadLtP(tl2, ltM, 16),
													func() any {
														return alAnd(
															xaBeX64PpR2DeadSrP(d, r7, ltM, noMvRetP, 96),
															func() any {
																return alAnd(
																	xaBeX64PpR2DeadSrP(r, r7, ltM, noMvRetP, 96),
																	func() any {
																		return xaBeX64PpR2FlagsDeadLtP(r7, ltM, 16)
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
					return alCons([]any{
						[]any{42, d, b, ix, disp},
						[]any{266, d, -1},
						[]any{5, "o", nth(2, i3)},
						stD,
						alHead(alTail(r5)),
					}, alTail(alTail(r5)))
				} else if (alTruthy(xaBeX64PpR2DeadSrP(d, r5, ltM, noMvRetP, 96)) &&
					alTruthy(xaBeX64PpR2DeadSrP(r, r5, ltM, noMvRetP, 96)) &&
					alTruthy(xaBeX64PpR2FlagsDeadLtP(r5, ltM, 16))) {
					return alCons([]any{[]any{42, d, b, ix, disp}, []any{266, d, -1}, []any{5, "o", nth(2, i3)}, stD}, r5)
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Forward copy `(1 b a)` through up to `k` straight-line instructions that do not modify `a` or `b`,
// replacing reads of `b` in `(1 c b)`, `(10 b K)`, `(28 b b)`, `(34|35|36)`-transparent ops with `a`;
// returns updated suffix `(cons chg new-r1)`. If `b` is dead in `new-r1`, the caller drops `(1 b a)`!
// local
func xaBeX64PpCpRwWin(b int64, a int64, xs any, k int64, acc any, chg any) any {
	if ((xs == nil) || (k <= 0)) {
		return alCons(chg, xaRevPrepend(acc, xs))
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 1) &&
			(nth(2, ins) == b) &&
			(!(nth(1, ins) == a)) &&
			(!(nth(1, ins) == b)) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5))) {
			return xaBeX64PpCpRwWin(b, a, alTail(xs), alWrap((k - 1)), alCons([]any{1, nth(1, ins), a}, acc), true)
		} else if ((op == 10) && (nth(1, ins) == b)) {
			return xaBeX64PpCpRwWin(
				b,
				a,
				alTail(xs),
				alWrap((k - 1)),
				alCons([]any{10, a, nth(2, ins)}, acc),
				true,
			)
		} else if ((op == 22) && ((nth(1, ins) == b) || (nth(2, ins) == b))) {
			return xaBeX64PpCpRwWin(
				b,
				a,
				alTail(xs),
				alWrap((k - 1)),
				alCons([]any{
					22,
					func() any { if (nth(1, ins) == b) { return a }; return nth(1, ins) }(),
					func() any { if (nth(2, ins) == b) { return a }; return nth(2, ins) }(),
				}, acc),
				true,
			)
		} else if ((op == 28) && (nth(1, ins) == b) && (nth(2, ins) == b)) {
			return xaBeX64PpCpRwWin(b, a, alTail(xs), alWrap((k - 1)), alCons([]any{28, a, a}, acc), true)
		} else if (((op == 34) ||
				(op == 35) ||
				(op == 36) ||
				(op == 11) ||
				(op == 12) ||
				(op == 31) ||
				(op == 32) ||
				(op == 33)) &&
			(!(nth(1, ins) == a)) &&
			(!(nth(1, ins) == b))) {
			return xaBeX64PpCpRwWin(b, a, alTail(xs), alWrap((k - 1)), alCons(ins, acc), chg)
		} else if (((op == 1) || (op == 4) || (op == 14)) &&
			(!(nth(1, ins) == a)) &&
			(!(nth(1, ins) == b)) &&
			((op == 4) || (!(nth(2, ins) == b)))) {
			return xaBeX64PpCpRwWin(b, a, alTail(xs), alWrap((k - 1)), alCons(ins, acc), chg)
		} else if ((op == 43) && (!(nth(1, ins) == b)) && (!(nth(2, ins) == b))) {
			if (nth(3, ins) == b) {
				return xaBeX64PpCpRwWin(
					b,
					a,
					alTail(xs),
					alWrap((k - 1)),
					alCons(func() any { if (xaListLen(ins) == 5) { return []any{43, nth(1, ins), nth(2, ins), a, nth(4, ins)} }; return []any{43, nth(1, ins), nth(2, ins), a} }(), acc),
					true,
				)
			} else {
				return xaBeX64PpCpRwWin(b, a, alTail(xs), alWrap((k - 1)), alCons(ins, acc), chg)
			}
		} else if ((op == 136) && (!(nth(1, ins) == b))) {
			if (nth(3, ins) == b) {
				return xaBeX64PpCpRwWin(
					b,
					a,
					alTail(xs),
					alWrap((k - 1)),
					alCons([]any{136, nth(1, ins), nth(2, ins), a}, acc),
					true,
				)
			} else {
				return xaBeX64PpCpRwWin(b, a, alTail(xs), alWrap((k - 1)), alCons(ins, acc), chg)
			}
		} else {
			return alCons(chg, xaRevPrepend(acc, xs))
		}
	}
}

// True when `lbl` appears in the leading run of `(0 Lx)` labels of `xs` (never crosses `(51)`/`(191)` align NOPs).
// local
func xaBeX64PpInvLeadLblP(xs any, lbl any) bool {
	if (xs == nil) {
		return nil
	} else {
		op := alHead(alHead(xs))
		if (op == 0) {
			if alEqual(nth(1, alHead(xs)), lbl) {
				return true
			} else {
				return xaBeX64PpInvLeadLblP(alTail(xs), lbl)
			}
		} else {
			panic("non-exhaustive")
		}
	}
}

// Invert conditional-over-unconditional jump `(5|6 cc L1) (7|8 L2) (0 Lx)* (0 L1)` -> `(5 inv(cc) L2) ...`
// for local targets `L2` (preserves `fix-ext-jcc` invariant; always emits rel32 `op 5`; zero change to RFLAGS).
// local
func xaBeX64PpInvBrRw(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		i0 := alHead(xs)
		r1 := alTail(xs)
		o0 := alHead(i0)
		if (((o0 == 5) || (o0 == 6)) &&
			alTruthy(xaBeX64InvertibleCcP(nth(1, i0))) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 7) || (alHead(alHead(r1)) == 8)) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(r1)))) &&
			(!(alEqual(nth(2, i0), nth(1, alHead(r1))))) &&
			alTruthy(xaBeX64PpInvLeadLblP(alTail(r1), nth(2, i0)))) {
			return xaBeX64PpInvBrRw(
				alTail(r1),
				alCons([]any{5, xaBeX64InvertCc(nth(1, i0)), nth(1, alHead(r1))}, acc),
			)
		} else {
			return xaBeX64PpInvBrRw(r1, alCons(i0, acc))
		}
	}
}

// Pick a caller-saved scratch register dead at `xs` (all rewritten sites kill `tr` before reading it, preserving `live_in`).
// local
func xaBeX64PpPickDeadCs(cands any, forbM int64, xs any, ltM any, noMvRetP any, lvCtx any) int64 {
	if (cands == nil) {
		return -1
	} else {
		r := alHead(cands)
		if (((forbM & alWrap(alShl(1, r))) == 0) &&
			(alTruthy(xaBeX64PpR2DeadSrP(r, xs, ltM, noMvRetP, 96)) ||
				((!(lvCtx == nil)) &&
					(!(r == nth(3, lvCtx))) &&
					alTruthy(xaBeX64PpHbmRegDeadP(r, xs, nth(0, lvCtx), nth(1, lvCtx), nth(2, lvCtx)))))) {
			return r
		} else {
			return xaBeX64PpPickDeadCs(alTail(cands), forbM, xs, ltM, noMvRetP, lvCtx)
		}
	}
}

// Replace `(10|22 cmp) (140 cc d) (141 d)` with zero-latency `(163 d d) (10|22 cmp) (140 cc d)` (dropping `movzbl`).
// When `d` aliases a `cmp` operand and is immediately stored by `(43|136 ... d)` then dead, uses a dead caller-saved reg `t`.
// local
func xaBeX64PpSetccZTry(xs any, ltM any, noMvRetP any, lvCtx any) any {
	if ((xs == nil) || (alTail(xs) == nil) || (alTail(alTail(xs)) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		i2 := nth(2, xs)
		r3 := alTail(alTail(alTail(xs)))
		o0 := alHead(i0)
		if (((o0 == 10) || (o0 == 22)) &&
			(alHead(i1) == 140) &&
			(alHead(i2) == 141) &&
			alTruthy(func() any {
				d := nth(2, i1)
				return ((nth(1, i2) == d) && (!(d == 4)) && (!(d == 5)))
			}())) {
			d := nth(2, i1)
			a := nth(1, i0)
			b := func() any { if (o0 == 22) { return nth(2, i0) }; return -1 }()
			if ((!(d == a)) && (!(d == b))) {
				return alCons([]any{[]any{163, d, d}, i0, i1}, r3)
			} else if pairp(r3) {
				i3 := alHead(r3)
				r4 := alTail(r3)
				o3 := alHead(i3)
				stOk := (((o3 == 43) && (nth(3, i3) == d) && (!(nth(1, i3) == d)) && (!(nth(2, i3) == d))) ||
					((o3 == 136) && (nth(3, i3) == d) && (!(nth(1, i3) == d))))
				if (alTruthy(stOk) &&
					(alTruthy(xaBeX64PpR2DeadSrP(d, r4, ltM, noMvRetP, 96)) ||
						((!(lvCtx == nil)) &&
							(!(d == nth(3, lvCtx))) &&
							(!(d == 11)) &&
							alTruthy(xaBeX64PpHbmRegDeadP(d, r4, nth(0, lvCtx), nth(1, lvCtx), nth(2, lvCtx)))))) {
					fm0 := (alWrap(alShl(1, d)) | alWrap(alShl(1, a)))
					fm1 := func() any { if (b >= 0) { return (fm0 | alWrap(alShl(1, b))) }; return fm0 }()
					fm2 := (fm1 | alWrap(alShl(1, nth(1, i3))))
					fm3 := func() any { if (o3 == 43) { return (fm2 | alWrap(alShl(1, nth(2, i3)))) }; return fm2 }()
					fm4 := func() any { if ((!(lvCtx == nil)) && (nth(3, lvCtx) >= 0)) { return (fm3 | alWrap(alShl(1, nth(3, lvCtx)))) }; return fm3 }()
					tr := xaBeX64PpPickDeadCs([]any{11, 10, 9, 8, 7, 6, 2, 1, 0}, fm4, xs, ltM, noMvRetP, lvCtx)
					if (tr < 0) {
						return nil
					} else {
						ni3 := func() any { if (o3 == 43) { return func() any { if (xaListLen(i3) == 5) { return []any{43, nth(1, i3), nth(2, i3), tr, nth(4, i3)} }; return []any{43, nth(1, i3), nth(2, i3), tr} }() }; return []any{136, nth(1, i3), nth(2, i3), tr} }()
						return alCons([]any{[]any{163, tr, tr}, i0, []any{140, nth(1, i1), tr}, ni3}, r4)
					}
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

// R24-4a: Sink `(1 t s) (34 t k)` past `(10 s c) (5 "e"|"ne" L) (1 d t)` when `t` is dead at `L` & after `(1 d t)`
// and flags are dead after `(1 d t)`, eliminating speculative shift on loop exit and one copy on every iteration.
// Drops an intervening unreferenced local label (only when the fn has no indirect labels) so `lv-ctx` stays exact.
// local
func xaBeX64PpSinkShlTry(xs any, ltM any, refM any, hasInd bool, noMvRetP any, lvCtx any) any {
	if ((xs == nil) ||
		(alTail(xs) == nil) ||
		(alTail(alTail(xs)) == nil) ||
		(alTail(alTail(alTail(xs))) == nil) ||
		(alTail(alTail(alTail(alTail(xs)))) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		t4 := alTail(alTail(alTail(alTail(xs))))
		ulbl := alAnd(
			(!alTruthy(hasInd)),
			func() any {
				return alAnd(
					pairp(t4),
					func() any {
						return alAnd(
							pairp(alTail(t4)),
							func() any {
								return alAnd(
									(alHead(alHead(t4)) == 0),
									func() any {
										return alAnd(
											xaBeX64PeepLocalLblP(nth(1, alHead(t4))),
											func() any {
												return (!(alHas(refM, nth(1, alHead(t4)))))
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
		i4 := func() any { if alTruthy(ulbl) { return alHead(alTail(t4)) }; return alHead(t4) }()
		r5 := func() any { if alTruthy(ulbl) { return alTail(alTail(t4)) }; return alTail(t4) }()
		if ((alHead(i0) == 1) &&
			(alHead(i1) == 34) &&
			(alHead(i2) == 10) &&
			(alHead(i3) == 5) &&
			(alHead(i4) == 1) &&
			alTruthy(func() any {
				treg := nth(1, i0)
				s := nth(2, i0)
				d := nth(1, i4)
				return alAnd(
					(!(treg == s)),
					func() any {
						return alAnd(
							(!(treg == 4)),
							func() any {
								return alAnd(
									(!(treg == 5)),
									func() any {
										return alAnd(
											(!(s == 4)),
											func() any {
												return alAnd(
													(!(s == 5)),
													func() any {
														return alAnd(
															(!(d == 4)),
															func() any {
																return alAnd(
																	(!(d == 5)),
																	func() any {
																		return alAnd(
																			(!(d == treg)),
																			func() any {
																				return alAnd(
																					(nth(1, i1) == treg),
																					func() any {
																						return alAnd(
																							(nth(1, i2) == s),
																							func() any {
																								return alAnd(
																									(nth(2, i4) == treg),
																									func() any {
																										return alAnd(
																											(alEqual(nth(1, i3), "e") || alEqual(nth(1, i3), "ne")),
																											func() any {
																												return func() any {
																													tl := alGet(ltM, nth(2, i3))
																													return alAnd(
																														(!(tl == nil)),
																														func() any {
																															return alAnd(
																																xaBeX64PpR2FlagsDeadLtP(r5, ltM, 16),
																																func() any {
																																	return alAnd(
																																		alOr(
																																			xaBeX64PpR2DeadSrP(treg, tl, ltM, noMvRetP, 96),
																																			func() any {
																																				return alAnd(
																																					(!(lvCtx == nil)),
																																					func() any {
																																						return alAnd(
																																							(!(treg == nth(3, lvCtx))),
																																							func() any {
																																								return alAnd(
																																									(!(treg == 11)),
																																									func() any {
																																										return xaBeX64PpHbmRegDeadP(treg, tl, nth(0, lvCtx), nth(1, lvCtx), nth(2, lvCtx))
																																									},
																																								)
																																							},
																																						)
																																					},
																																				)
																																			},
																																		),
																																		func() any {
																																			return alOr(
																																				xaBeX64PpR2DeadSrP(treg, r5, ltM, noMvRetP, 96),
																																				func() any {
																																					return alAnd(
																																						(!(lvCtx == nil)),
																																						func() any {
																																							return alAnd(
																																								(!(treg == nth(3, lvCtx))),
																																								func() any {
																																									return alAnd(
																																										(!(treg == 11)),
																																										func() any {
																																											return xaBeX64PpHbmRegDeadP(treg, r5, nth(0, lvCtx), nth(1, lvCtx), nth(2, lvCtx))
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
									},
								)
							},
						)
					},
				)
			}())) {
			s := nth(2, i0)
			d := nth(1, i4)
			sh := []any{34, d, nth(2, i1)}
			tail := func() any { if (d == s) { return []any{sh} }; return []any{[]any{1, d, s}, sh} }()
			return alCons(alCons(i2, alCons(i3, tail)), r5)
		} else {
			return nil
		}
	}
}

// local
func xaBeX64PpDm120Rw(xs any, ltM any, refM any, hasInd bool, noMvRetP any, lvCtx any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		incHit := xaBeX64PpI32IncTry(xs, ltM, refM, hasInd, noMvRetP)
		decHit := func() any { if (incHit == nil) { return xaBeX64PpI32DecTry(xs, ltM, noMvRetP) }; return nil }()
		scHit := func() any { if ((incHit == nil) && (decHit == nil)) { return xaBeX64PpSetccZTry(xs, ltM, noMvRetP, lvCtx) }; return nil }()
		shHit := func() any { if ((incHit == nil) && (decHit == nil) && (scHit == nil)) { return xaBeX64PpSinkShlTry(xs, ltM, refM, hasInd, noMvRetP, lvCtx) }; return nil }()
		if (!(incHit == nil)) {
			return xaBeX64PpDm120Rw(
				alTail(incHit),
				ltM,
				refM,
				hasInd,
				noMvRetP,
				lvCtx,
				xaRevPrepend(alHead(incHit), acc),
			)
		} else if (!(decHit == nil)) {
			return xaBeX64PpDm120Rw(
				alTail(decHit),
				ltM,
				refM,
				hasInd,
				noMvRetP,
				lvCtx,
				xaRevPrepend(alHead(decHit), acc),
			)
		} else if (!(scHit == nil)) {
			return xaBeX64PpDm120Rw(
				alTail(scHit),
				ltM,
				refM,
				hasInd,
				noMvRetP,
				lvCtx,
				xaRevPrepend(alHead(scHit), acc),
			)
		} else if (!(shHit == nil)) {
			return xaBeX64PpDm120Rw(
				alTail(shHit),
				ltM,
				refM,
				hasInd,
				noMvRetP,
				lvCtx,
				xaRevPrepend(alHead(shHit), acc),
			)
		} else if ((alHead(ins) == 145) &&
			(nth(1, ins) == 32) &&
			(nth(2, ins) == nth(3, ins)) &&
			pairp(r1) &&
			pairp(alTail(r1)) &&
			((alHead(alHead(r1)) == 43) || (alHead(alHead(r1)) == 136)) &&
			alEqual(alHead(alTail(r1)), ins)) {
			return xaBeX64PpDm120Rw(
				alTail(alTail(r1)),
				ltM,
				refM,
				hasInd,
				noMvRetP,
				lvCtx,
				alCons(alHead(r1), alCons(ins, acc)),
			)
		} else if ((alHead(ins) == 145) &&
			(nth(1, ins) == 32) &&
			(nth(2, ins) == nth(3, ins)) &&
			(!(nth(2, ins) == 4)) &&
			(!(nth(2, ins) == 5)) &&
			alTruthy(xaBeX64PpDm120Low32WinP(nth(2, ins), r1, 4, ltM, noMvRetP, nil))) {
			return xaBeX64PpDm120Rw(r1, ltM, refM, hasInd, noMvRetP, lvCtx, acc)
		} else if ((alHead(ins) == 135) &&
			pairp(r1) &&
			pairp(alTail(r1)) &&
			pairp(alTail(alTail(r1))) &&
			alTruthy(func() any {
				d := nth(1, ins)
				i1 := alHead(r1)
				i2 := alHead(alTail(r1))
				i3 := nth(2, r1)
				r3 := alTail(alTail(alTail(r1)))
				tl := func() any { if (alHead(i3) == 5) { return alGet(ltM, nth(2, i3)) }; return nil }()
				return alAnd(
					(!(d == 4)),
					func() any {
						return alAnd(
							(!(d == 5)),
							func() any {
								return alAnd(
									alEqual(i1, []any{145, 32, d, d}),
									func() any {
										return alAnd(
											alEqual(i2, []any{28, d, d}),
											func() any {
												return alAnd(
													(alHead(i3) == 5),
													func() any {
														return alAnd(
															(alEqual(nth(1, i3), "e") || alEqual(nth(1, i3), "ne")),
															func() any {
																return alAnd(
																	(!(tl == nil)),
																	func() any {
																		return alAnd(
																			xaBeX64PpR2DeadSrP(d, alCons(i3, r3), ltM, noMvRetP, 96),
																			func() any {
																				return alAnd(
																					xaBeX64PpR2FlagsDeadLtP(r3, ltM, 16),
																					func() any {
																						return xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16)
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
			return xaBeX64PpDm120Rw(alTail(r1), ltM, refM, hasInd, noMvRetP, lvCtx, alCons(ins, acc))
		} else if ((alHead(ins) == 1) &&
			pairp(r1) &&
			(!(nth(1, ins) == nth(2, ins))) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(2, ins) == 4)) &&
			(!(nth(1, ins) == 5)) &&
			(!(nth(2, ins) == 5))) {
			b := nth(1, ins)
			a := nth(2, ins)
			cw := xaBeX64PpCpRwWin(b, a, r1, 4, nil, nil)
			nr1 := func() any { if alTruthy(alHead(cw)) { return alTail(cw) }; return r1 }()
			csSafe := ((!(b == 3)) && (b < 12))
			deadB := alAnd(
				csSafe,
				func() any {
					return alOr(
						alAnd(
							(!(lvCtx == nil)),
							func() any {
								return alAnd(
									(!(b == nth(3, lvCtx))),
									func() any {
										return alAnd(
											(!(b == 11)),
											func() any {
												return xaBeX64PpHbmRegDeadP(b, nr1, nth(0, lvCtx), nth(1, lvCtx), nth(2, lvCtx))
											},
										)
									},
								)
							},
						),
						func() any {
							return alOr(
								alAnd(alHead(cw), func() any { return xaBeX64PpR2DeadSrP(b, nr1, ltM, noMvRetP, 96) }),
								func() any {
									return alAnd((lvCtx == nil), func() any { return xaBeX64PpR2DeadSrP(b, nr1, ltM, noMvRetP, 12) })
								},
							)
						},
					)
				},
			)
			return xaBeX64PpDm120Rw(
				nr1,
				ltM,
				refM,
				hasInd,
				noMvRetP,
				lvCtx,
				func() any { if alTruthy(deadB) { return acc }; return alCons(ins, acc) }(),
			)
		} else if ((alHead(ins) == 120) && alTruthy(xaBeX64PpDm120OkP(nth(1, ins), r1, ltM, noMvRetP))) {
			return xaBeX64PpDm120Rw(
				r1,
				ltM,
				refM,
				hasInd,
				noMvRetP,
				lvCtx,
				alCons([]any{42, nth(1, ins), nth(2, ins), nth(3, ins), xaIdxDisp(ins)}, acc),
			)
		} else {
			return xaBeX64PpDm120Rw(r1, ltM, refM, hasInd, noMvRetP, lvCtx, alCons(ins, acc))
		}
	}
}

// R24-1: Zero-duplication tiny fallthrough-bridge block relocation (`xa-be-x64-pp-reloc-bridge`).
// Relocates a short local block `(0 H1)..(0 Hk) B... (7 F)` (`1 <= |B| <= 10`) into a `(7 Hi) (0 Lx)* (0 F)` site
// (dropping both `(7 Hi)` and `(7 F)` and leaving `(7 H1)` at the old site only if fallen into), collapsing split
// cross-page dispatch loops into single tight fallthrough loops with zero code duplication.
// local
func xaBeX64PpRbOpOkP(ins any) bool {
	op := alHead(ins)
	if (op == 5) {
		return xaBeX64PeepLocalLblP(nth(2, ins))
	} else if ((op == 10) || (op == 13) || (op == 22) || (op == 28) || (op == 263)) {
		return true
	} else if ((op == 3) ||
		(op == 39) ||
		(op == 41) ||
		(op == 43) ||
		(op == 45) ||
		(op == 136) ||
		(op == 142) ||
		(op == 144) ||
		(op == 188) ||
		(op == 248)) {
		return true
	} else if ((op == 1) ||
		(op == 2) ||
		(op == 4) ||
		(op == 11) ||
		(op == 12) ||
		(op == 14) ||
		(op == 23) ||
		(op == 24) ||
		(op == 25) ||
		(op == 26) ||
		(op == 27) ||
		(op == 31) ||
		(op == 32) ||
		(op == 33) ||
		(op == 34) ||
		(op == 35) ||
		(op == 36) ||
		(op == 37) ||
		(op == 38) ||
		(op == 40) ||
		(op == 42) ||
		(op == 44) ||
		(op == 56) ||
		(op == 61) ||
		(op == 62) ||
		(op == 69) ||
		(op == 76) ||
		(op == 77) ||
		(op == 78) ||
		(op == 120) ||
		(op == 135) ||
		(op == 137) ||
		(op == 138) ||
		(op == 139) ||
		(op == 140) ||
		(op == 141) ||
		(op == 143) ||
		(op == 145) ||
		(op == 148) ||
		(op == 163) ||
		(op == 183) ||
		(op == 187) ||
		(op == 189) ||
		(op == 207) ||
		(op == 245) ||
		(op == 246) ||
		(op == 247) ||
		(op == 261) ||
		(op == 266)) {
		d := func() any { if ((op == 76) || (op == 140) || (op == 145)) { return nth(2, ins) }; return nth(1, ins) }()
		return (numberp(d) && (!(d == 4)) && (!(d == 5)))
	} else {
		return nil
	}
}

// local
func xaBeX64PpRbInLblsP(lbls any, x any) bool {
	if (lbls == nil) {
		return nil
	} else if alEqual(nth(1, alHead(lbls)), x) {
		return true
	} else {
		return xaBeX64PpRbInLblsP(alTail(lbls), x)
	}
}

// local
func xaBeX64PpRbLblRun(xs any, idx int64, acc any) any {
	if (pairp(xs) && (alHead(alHead(xs)) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs))))) {
		return xaBeX64PpRbLblRun(alTail(xs), alWrap((idx + 1)), alCons(alHead(xs), acc))
	} else {
		return []any{reverse(acc), xs, idx}
	}
}

// local
func xaBeX64PpRbBody(xs any, idx int64, lim int64, refM any, acc any) any {
	if ((xs == nil) || (lim < 0)) {
		return nil
	} else if ((alHead(alHead(xs)) == 7) && alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs)))) && pairp(acc)) {
		return []any{reverse(acc), nth(1, alHead(xs)), alTail(xs), alWrap((idx + 1))}
	} else if ((alHead(alHead(xs)) == 0) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs)))) &&
		(!(alHas(refM, nth(1, alHead(xs)))))) {
		return xaBeX64PpRbBody(alTail(xs), alWrap((idx + 1)), lim, refM, acc)
	} else if ((lim > 0) && alTruthy(xaBeX64PpRbOpOkP(alHead(xs)))) {
		return xaBeX64PpRbBody(alTail(xs), alWrap((idx + 1)), alWrap((lim - 1)), refM, alCons(alHead(xs), acc))
	} else {
		return nil
	}
}

// local
func xaBeX64PpRbPutLbls(lbls any, val any, m any) any {
	if (lbls == nil) {
		return m
	} else {
		return xaBeX64PpRbPutLbls(alTail(lbls), val, alPut(m, nth(1, alHead(lbls)), val))
	}
}

// local
func xaBeX64PpRbScan(xs any, idx int64, prevOp int64, refM any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((idx > 0) && (op == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) {
			lr := xaBeX64PpRbLblRun(xs, idx, nil)
			lbls := nth(0, lr)
			afterL := nth(1, lr)
			idx1 := nth(2, lr)
			bd := xaBeX64PpRbBody(afterL, idx1, 10, refM, nil)
			if ((!(bd == nil)) &&
				(!(alTruthy(xaBeX64PpRbInLblsP(lbls, nth(1, bd))))) &&
				(!(alTruthy(xaBeX64PpRbLeadLblP(nth(2, bd), nth(1, bd)))))) {
				ft := (!((prevOp == 7) || (prevOp == 8) || (prevOp == 21) || (prevOp == 60)))
				ent := []any{idx, nth(3, bd), lbls, nth(0, bd), nth(1, bd), ft}
				return xaBeX64PpRbScan(nth(2, bd), nth(3, bd), 7, refM, xaBeX64PpRbPutLbls(lbls, ent, m))
			} else {
				return xaBeX64PpRbScan(afterL, idx1, 0, refM, m)
			}
		} else {
			return xaBeX64PpRbScan(alTail(xs), alWrap((idx + 1)), op, refM, m)
		}
	}
}

// True when `lbl` appears in the leading run of `(0 Lx)` / `(51)` / `(191)` immediately after an unconditional `(7 H)`.
// local
func xaBeX64PpRbLeadLblP(xs any, lbl any) bool {
	if (xs == nil) {
		return nil
	} else {
		op := alHead(alHead(xs))
		if (op == 0) {
			if alEqual(nth(1, alHead(xs)), lbl) {
				return true
			} else {
				return xaBeX64PpRbLeadLblP(alTail(xs), lbl)
			}
		} else if ((op == 51) || (op == 191) || (op == 267)) {
			return xaBeX64PpRbLeadLblP(alTail(xs), lbl)
		} else {
			return nil
		}
	}
}

// local
func xaBeX64PpRbSkipAlnCnt(xs any, k int64) any {
	if (pairp(xs) &&
		((alHead(alHead(xs)) == 51) || (alHead(alHead(xs)) == 191) || (alHead(alHead(xs)) == 267))) {
		return xaBeX64PpRbSkipAlnCnt(alTail(xs), alWrap((k + 1)))
	} else {
		return alCons(xs, k)
	}
}

// local
func xaBeX64PpRbFindSite(xs any, idx int64, cm any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if ((alHead(ins) == 7) && alHas(cm, nth(1, ins))) {
			ent := alGet(cm, nth(1, ins))
			s := nth(0, ent)
			e := nth(1, ent)
			f := nth(4, ent)
			if (((idx < s) || (idx >= e)) &&
				alTruthy(xaBeX64PpRbLeadLblP(r1, f)) &&
				(!(alTruthy(xaBeX64PpRbLeadLblP(r1, nth(1, ins)))))) {
				return alCons(idx, ent)
			} else {
				return xaBeX64PpRbFindSite(r1, alWrap((idx + 1)), cm)
			}
		} else {
			return xaBeX64PpRbFindSite(r1, alWrap((idx + 1)), cm)
		}
	}
}

// local
func xaBeX64PpRbApply(xs any, idx int64, site int64, s int64, e int64, lbls any, body any, ft bool, hasS int64, acc any) any {
	if (xs == nil) {
		if (hasS == 0) {
			return reverse(acc)
		} else {
			return xaBeX64PpAblWidenRev(acc, nil)
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		hs1 := func() any { if ((op == 6) || (op == 8)) { return 1 }; return hasS }()
		if (idx == site) {
			sr := xaBeX64PpRbSkipAlnCnt(alTail(xs), 0)
			return xaBeX64PpRbApply(
				alHead(sr),
				alWrap((idx + alWrap((1 + alTail(sr))))),
				site,
				s,
				e,
				lbls,
				body,
				ft,
				hs1,
				xaRevPrepend(body, xaRevPrepend(lbls, acc)),
			)
		} else if (idx == s) {
			return xaBeX64PpRbApply(
				alTail(xs),
				alWrap((idx + 1)),
				site,
				s,
				e,
				lbls,
				body,
				ft,
				hs1,
				func() any { if alTruthy(ft) { return alCons([]any{7, nth(1, alHead(lbls))}, acc) }; return acc }(),
			)
		} else if ((idx > s) && (idx < e)) {
			return xaBeX64PpRbApply(alTail(xs), alWrap((idx + 1)), site, s, e, lbls, body, ft, hs1, acc)
		} else {
			return xaBeX64PpRbApply(
				alTail(xs),
				alWrap((idx + 1)),
				site,
				s,
				e,
				lbls,
				body,
				ft,
				hs1,
				alCons(ins, acc),
			)
		}
	}
}

// local
func xaBeX64PpRbRounds(ir any, rem int64) any {
	if (rem <= 0) {
		return ir
	} else {
		refM := xaBeX64CollectRefLbls(ir, map[any]any{})
		cm := xaBeX64PpRbScan(ir, 0, -1, refM, map[any]any{})
		hit := func() any { if (alLen(cm) == 0) { return nil }; return xaBeX64PpRbFindSite(ir, 0, cm) }()
		if (hit == nil) {
			return ir
		} else {
			ent := alTail(hit)
			return xaBeX64PpRbRounds(
				xaBeX64PpRbApply(
					ir,
					0,
					alHead(hit),
					nth(0, ent),
					nth(1, ent),
					nth(2, ent),
					nth(3, ent),
					nth(5, ent),
					0,
					nil,
				),
				alWrap((rem - 1)),
			)
		}
	}
}

// R24-5: Non-speculative STLF-breaking forwarding across `store -> cmp/cmov -> store(disjoint) -> shl -> load`
//   (Variant 1: constant-offset store `[b+o1]` matching `d_ld + 4*(K<<sh) == o1` on the `cmov` arm;
//    Variant 2: dynamic strided store `[b+(r_tid<<sh)*4+d_ld]` modularly disjoint from `[b+o2]` on the `cmov` arm).
//   Splits the `cmov` into an inline fast path (forwarding `nb` straight from register, zero STLF & zero `shl`/`sar`
//   chain) and an out-of-line slow fallback appended past the function's non-fallthrough tail (100% bit-exact!).
// local
func xaBeX64PpCsfFlagsDeadP(xs any, ltM any) bool {
	return (alTruthy(xaBeX64PpR2FlagsDeadLtP(xs, ltM, 16)) ||
		(pairp(xs) &&
			pairp(alTail(xs)) &&
			(alHead(alHead(xs)) == 263) &&
			(alHead(alHead(alTail(xs))) == 5) &&
			(alEqual(nth(1, alHead(alTail(xs))), "b") || alEqual(nth(1, alHead(alTail(xs))), "ae")) &&
			alTruthy(func() any {
				tl := alGet(ltM, nth(2, alHead(alTail(xs))))
				return alAnd(
					(!(tl == nil)),
					func() any {
						return alAnd(
							xaBeX64PpR2FlagsDeadLtP(alTail(alTail(xs)), ltM, 16),
							func() any {
								return xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16)
							},
						)
					},
				)
			}())))
}

// local
func xaBeX64PpCsfLastNftP(xs any, lastOp int64) bool {
	if (xs == nil) {
		return ((lastOp == 7) || (lastOp == 8) || (lastOp == 21) || (lastOp == 60))
	} else {
		return xaBeX64PpCsfLastNftP(alTail(xs), alHead(alHead(xs)))
	}
}

// Reject split-frame / shrink-wrapped functions (where `push rbp` appears after any interior label, local branch,
// or return), while allowing the normal entry stack-guard `(5 "be" "rt_sb_stack_err")` before the main prologue;
// this guarantees every CSF site and its appended slow stub share one uniform frame state for ELF CFI & Win64 unwind.
func xaBeX64PpCsfFrameSplitP(xs any, seen bool) bool {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alTruthy(seen) && (op == 18) && (nth(1, ins) == 5)) {
			return true
		} else if ((op == 0) ||
			(op == 21) ||
			(op == 60) ||
			(((op == 5) || (op == 6)) && alTruthy(xaBeX64PeepLocalLblP(nth(2, ins)))) ||
			(((op == 7) || (op == 8)) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))))) {
			return xaBeX64PpCsfFrameSplitP(alTail(xs), true)
		} else {
			return xaBeX64PpCsfFrameSplitP(alTail(xs), seen)
		}
	}
}

// local
func xaBeX64PpCsfFreshPair(pfx string, k int64, ltM any, refM any) any {
	ls := alCat(".Lr24cs_", pfx, "_", alStr(k))
	lj := alCat(".Lr24cj_", pfx, "_", alStr(k))
	if (alHas(ltM, ls) || alHas(refM, ls) || alHas(ltM, lj) || alHas(refM, lj)) {
		return xaBeX64PpCsfFreshPair(pfx, alWrap((k + 1)), ltM, refM)
	} else {
		return []any{ls, lj, alWrap((k + 1))}
	}
}

// local
func xaBeX64PpCsfUpdShl(ins any, pshl any) any {
	op := alHead(ins)
	if ((op == 1) &&
		(!(nth(1, ins) == nth(2, ins))) &&
		(!(nth(1, ins) == 4)) &&
		(!(nth(1, ins) == 5)) &&
		(!(nth(2, ins) == 4)) &&
		(!(nth(2, ins) == 5))) {
		return []any{alSym("pend"), nth(1, ins), nth(2, ins)}
	} else if ((op == 34) &&
		pairp(pshl) &&
		alEq(alHead(pshl), alSym("pend")) &&
		(nth(1, ins) == nth(1, pshl)) &&
		numberp(nth(2, ins)) &&
		(!(f64p(nth(2, ins)))) &&
		(nth(2, ins) >= 1) &&
		(nth(2, ins) <= 4)) {
		return []any{nth(1, pshl), nth(2, pshl), nth(2, ins)}
	} else if ((pshl == nil) || alEq(alHead(pshl), alSym("pend"))) {
		return nil
	} else if ((op == 5) ||
		(op == 6) ||
		(op == 10) ||
		(op == 13) ||
		(op == 22) ||
		(op == 28) ||
		(op == 263) ||
		(op == 3) ||
		(op == 39) ||
		(op == 41) ||
		(op == 43) ||
		(op == 45) ||
		(op == 136)) {
		return pshl
	} else if (((op == 2) ||
			(op == 4) ||
			(op == 14) ||
			(op == 40) ||
			(op == 42) ||
			(op == 44) ||
			(op == 120) ||
			(op == 135) ||
			(op == 261)) &&
		(!(nth(1, ins) == nth(0, pshl))) &&
		(!(nth(1, ins) == nth(1, pshl)))) {
		return pshl
	} else {
		return nil
	}
}

// local
func xaBeX64PpHasNP(xs any, n int64) bool {
	if (n <= 0) {
		return true
	} else if (xs == nil) {
		return nil
	} else {
		return xaBeX64PpHasNP(alTail(xs), alWrap((n - 1)))
	}
}

// local
func xaBeX64PpCsfV1Try(xs any, pfx string, ltM any, refM any, noMvRetP any, lvCtx any, kid int64) any {
	if (!(alTruthy(xaBeX64PpHasNP(xs, 12)))) {
		return nil
	} else {
		i0 := nth(0, xs)
		i1 := nth(1, xs)
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		i4 := nth(4, xs)
		i5 := nth(5, xs)
		i6 := nth(6, xs)
		i7 := nth(7, xs)
		i8 := nth(8, xs)
		i9 := nth(9, xs)
		i10 := nth(10, xs)
		i11 := nth(11, xs)
		r12 := alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(xs))))))))))))
		if ((alHead(i0) == 135) &&
			((alHead(i1) == 31) || (alHead(i1) == 32) || (alHead(i1) == 33)) &&
			(alHead(i2) == 136) &&
			(alHead(i3) == 261) &&
			(alHead(i4) == 120) &&
			(alHead(i5) == 36) &&
			(alHead(i6) == 22) &&
			(alHead(i7) == 4) &&
			(alHead(i8) == 76) &&
			(alHead(i9) == 136) &&
			(alHead(i10) == 34) &&
			(alHead(i11) == 42)) {
			d := nth(1, i0)
			b := nth(2, i0)
			o1 := nth(3, i0)
			m := nth(2, i1)
			r2 := nth(1, i4)
			idx := nth(3, i4)
			sh := nth(2, i5)
			cc := nth(1, i8)
			tk := nth(1, i7)
			kv := nth(2, i7)
			o2 := nth(2, i9)
			vd := nth(1, i11)
			dLd := xaIdxDisp(i11)
			if ((!(d == 4)) &&
				(!(d == 5)) &&
				(!(b == 4)) &&
				(!(b == 5)) &&
				(!(idx == 4)) &&
				(!(idx == 5)) &&
				(!(idx == b)) &&
				(!(r2 == 4)) &&
				(!(r2 == 5)) &&
				(!(tk == 4)) &&
				(!(tk == 5)) &&
				(!(vd == 4)) &&
				(!(vd == 5)) &&
				(!(d == b)) &&
				(!(d == idx)) &&
				(!(r2 == b)) &&
				(!(r2 == idx)) &&
				(!(r2 == d)) &&
				(!(tk == b)) &&
				(!(tk == idx)) &&
				(!(tk == d)) &&
				(!(tk == r2)) &&
				(!(vd == b)) &&
				(!(vd == idx)) &&
				(nth(1, i1) == d) &&
				numberp(m) &&
				(!f64p(m)) &&
				(m >= 0) &&
				(m <= 2147483647) &&
				(nth(1, i2) == b) &&
				(nth(2, i2) == o1) &&
				(nth(3, i2) == d) &&
				(nth(1, i3) == d) &&
				(nth(2, i3) == b) &&
				(nth(2, i4) == b) &&
				(nth(1, i5) == idx) &&
				numberp(sh) &&
				(!f64p(sh)) &&
				(sh >= 1) &&
				(sh <= 4) &&
				(nth(1, i6) == d) &&
				(nth(2, i6) == r2) &&
				numberp(kv) &&
				(!f64p(kv)) &&
				(kv >= 0) &&
				(kv <= 1048576) &&
				alTruthy(xaBeX64InvertibleCcP(cc)) &&
				(nth(2, i8) == idx) &&
				(nth(3, i8) == tk) &&
				(nth(1, i9) == b) &&
				(nth(3, i9) == idx) &&
				(o1 >= 0) &&
				(o1 <= 1073741824) &&
				(o2 >= 0) &&
				(o2 <= 1073741824) &&
				alTruthy(func() any { if (o1 <= o2) { return (alWrap((o2 - o1)) >= 4) }; return (alWrap((o1 - o2)) >= 4) }()) &&
				(nth(1, i10) == idx) &&
				(nth(2, i10) == sh) &&
				(nth(2, i11) == b) &&
				(nth(3, i11) == idx) &&
				(dLd >= 0) &&
				(dLd <= 1073741824) &&
				(alWrap((dLd + alWrap((4 * alWrap(alShl(kv, sh)))))) == o1) &&
				alTruthy(xaBeX64PpCsfFlagsDeadP(r12, ltM))) {
				fm0 := (alWrap(alShl(1, b)) | (alWrap(alShl(1, d)) | (alWrap(alShl(1, idx)) | (alWrap(alShl(1, r2)) | (alWrap(alShl(1, tk)) | alWrap(alShl(1, vd)))))))
				fm1 := func() any { if ((!(lvCtx == nil)) && (nth(3, lvCtx) >= 0)) { return (fm0 | alWrap(alShl(1, nth(3, lvCtx)))) }; return fm0 }()
				tr := xaBeX64PpPickDeadCs([]any{10, 9, 8, 7, 6, 2, 1, 0}, fm1, xs, ltM, noMvRetP, lvCtx)
				if (tr < 0) {
					return nil
				} else {
					fp := xaBeX64PpCsfFreshPair(pfx, kid, ltM, refM)
					ls := nth(0, fp)
					lj := nth(1, fp)
					nk := nth(2, fp)
					fast := []any{
						[]any{135, tr, b, o1},
						[]any{alHead(i1), tr, m},
						[]any{136, b, o1, tr},
						i3,
						i4,
						i6,
						i7,
						[]any{5, xaBeX64InvertCc(cc), ls},
						[]any{136, b, o2, tk},
						[]any{4, idx, alWrap(alShl(kv, sh))},
						[]any{1, vd, tr},
						[]any{0, lj},
					}
					slow := []any{[]any{0, ls}, i5, i9, i10, i11, []any{7, lj}}
					return []any{fast, slow, r12, nk}
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// local
func xaBeX64PpCsfV2Try(xs any, pfx string, pshl any, ltM any, refM any, noMvRetP any, lvCtx any, kid int64) any {
	if ((pshl == nil) || (!(alTruthy(xaBeX64PpHasNP(xs, 11))))) {
		return nil
	} else {
		i0 := nth(0, xs)
		i1 := nth(1, xs)
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		i4 := nth(4, xs)
		i5 := nth(5, xs)
		i6 := nth(6, xs)
		i7 := nth(7, xs)
		i8 := nth(8, xs)
		i9 := nth(9, xs)
		i10 := nth(10, xs)
		r11 := alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(xs)))))))))))
		if ((alHead(i0) == 42) &&
			((alHead(i1) == 31) || (alHead(i1) == 32) || (alHead(i1) == 33)) &&
			(alHead(i2) == 43) &&
			(alHead(i3) == 120) &&
			(alHead(i4) == 120) &&
			(alHead(i5) == 22) &&
			(alHead(i6) == 1) &&
			(alHead(i7) == 76) &&
			(alHead(i8) == 136) &&
			(alHead(i9) == 34) &&
			(alHead(i10) == 42)) {
			d := nth(1, i0)
			b := nth(2, i0)
			rtb := nth(3, i0)
			dLd := xaIdxDisp(i0)
			m := nth(2, i1)
			r1 := nth(1, i3)
			r2 := nth(1, i4)
			idx := nth(3, i4)
			rcur := nth(2, i6)
			cc := nth(1, i7)
			rtid := nth(3, i7)
			o2 := nth(2, i8)
			sh := nth(2, i9)
			vd := nth(1, i10)
			s := alWrap(alShl(4, sh))
			remM := (alWrap((dLd - o2)) & alWrap((s - 1)))
			needT := ((d == r1) || (d == r2))
			if ((rtb == nth(0, pshl)) &&
				(rtid == nth(1, pshl)) &&
				(sh == nth(2, pshl)) &&
				(!(d == 4)) &&
				(!(d == 5)) &&
				(!(b == 4)) &&
				(!(b == 5)) &&
				(!(idx == 4)) &&
				(!(idx == 5)) &&
				(!(idx == b)) &&
				(!(vd == 4)) &&
				(!(vd == 5)) &&
				(!(r1 == 4)) &&
				(!(r1 == 5)) &&
				(!(r2 == 4)) &&
				(!(r2 == 5)) &&
				(!(rcur == 4)) &&
				(!(rcur == 5)) &&
				(!(d == b)) &&
				(!(d == rtb)) &&
				(!(d == idx)) &&
				(!(d == rcur)) &&
				(!(d == rtid)) &&
				(!(rtid == r1)) &&
				(!(rtid == r2)) &&
				(!(rtid == b)) &&
				(!(rtid == idx)) &&
				(!(rcur == r1)) &&
				(!(rcur == r2)) &&
				(!(rcur == b)) &&
				(!(rcur == idx)) &&
				(!(r1 == r2)) &&
				(!(r1 == b)) &&
				(!(r2 == b)) &&
				(!(vd == b)) &&
				(!(vd == idx)) &&
				(nth(1, i1) == d) &&
				numberp(m) &&
				(!f64p(m)) &&
				(m >= 0) &&
				(m <= 2147483647) &&
				(nth(1, i2) == b) &&
				(nth(2, i2) == rtb) &&
				(nth(3, i2) == d) &&
				(xaIdxDisp(i2) == dLd) &&
				(nth(2, i3) == b) &&
				(nth(3, i3) == rtb) &&
				(nth(2, i4) == b) &&
				(nth(1, i5) == r1) &&
				(nth(2, i5) == r2) &&
				(nth(1, i6) == idx) &&
				alTruthy(xaBeX64InvertibleCcP(cc)) &&
				(nth(2, i7) == idx) &&
				(nth(1, i8) == b) &&
				(nth(3, i8) == idx) &&
				(nth(1, i9) == idx) &&
				(nth(2, i10) == b) &&
				(nth(3, i10) == idx) &&
				(xaIdxDisp(i10) == dLd) &&
				(dLd >= 0) &&
				(dLd <= 1073741824) &&
				(o2 >= 0) &&
				(o2 <= 1073741824) &&
				(s >= 8) &&
				(remM >= 4) &&
				(remM <= alWrap((s - 4))) &&
				alTruthy(xaBeX64PpCsfFlagsDeadP(r11, ltM))) {
				fm0 := (alWrap(alShl(1, b)) | (alWrap(alShl(1, d)) | (alWrap(alShl(1, rtb)) | (alWrap(alShl(1, idx)) | (alWrap(alShl(1, r1)) | (alWrap(alShl(1, r2)) | (alWrap(alShl(1, rcur)) | (alWrap(alShl(1, rtid)) | alWrap(alShl(1, vd))))))))))
				fm1 := func() any { if ((!(lvCtx == nil)) && (nth(3, lvCtx) >= 0)) { return (fm0 | alWrap(alShl(1, nth(3, lvCtx)))) }; return fm0 }()
				tr := func() any { if (!alTruthy(needT)) { return d }; return xaBeX64PpPickDeadCs([]any{11, 10, 9, 8, 7, 6, 2, 1, 0}, fm1, xs, ltM, noMvRetP, lvCtx) }()
				if (tr < 0) {
					return nil
				} else {
					fp := xaBeX64PpCsfFreshPair(pfx, kid, ltM, refM)
					ls := nth(0, fp)
					lj := nth(1, fp)
					nk := nth(2, fp)
					ni0 := func() any { if alTruthy(needT) { return []any{42, tr, b, rtb, dLd} }; return i0 }()
					ni1 := func() any { if alTruthy(needT) { return []any{alHead(i1), tr, m} }; return i1 }()
					ni2 := func() any { if alTruthy(needT) { return func() any { if (xaListLen(i2) == 5) { return []any{43, b, rtb, tr, nth(4, i2)} }; return []any{43, b, rtb, tr} }() }; return i2 }()
					setIdx := func() any { if ((!(rtb == r1)) && (!(rtb == r2))) { return func() any { if (idx == rtb) { return nil }; return []any{[]any{1, idx, rtb}} }() }; return []any{[]any{1, idx, rtid}, []any{34, idx, sh}} }()
					mvVd := func() any { if (vd == tr) { return []any{[]any{0, lj}} }; return []any{[]any{1, vd, tr}, []any{0, lj}} }()
					fast := xaAppendFast(
						[]any{ni0, ni1, ni2, i3, i4, i5, []any{5, xaBeX64InvertCc(cc), ls}, []any{136, b, o2, rtid}},
						xaAppendFast(setIdx, mvVd),
					)
					slow := []any{[]any{0, ls}, i6, i8, i9, i10, []any{7, lj}}
					return []any{fast, slow, r11, nk}
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// local
func xaBeX64PpCsfRw(xs any, pfx string, pshl any, ltM any, refM any, noMvRetP any, lvCtx any, kid int64, hasS int64, acc any, stubs any) any {
	if (xs == nil) {
		if (stubs == nil) {
			return nil
		} else {
			revAll := xaRevPrepend(reverse(stubs), acc)
			if (hasS == 0) {
				return reverse(revAll)
			} else {
				return xaBeX64PpAblWidenRev(revAll, nil)
			}
		}
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		hs1 := func() any { if ((op == 6) || (op == 8)) { return 1 }; return hasS }()
		h1 := func() any { if (op == 135) { return xaBeX64PpCsfV1Try(xs, pfx, ltM, refM, noMvRetP, lvCtx, kid) }; return nil }()
		h2 := func() any { if ((h1 == nil) && (op == 42) && pairp(pshl) && (!(alEq(alHead(pshl), alSym("pend"))))) { return xaBeX64PpCsfV2Try(xs, pfx, pshl, ltM, refM, noMvRetP, lvCtx, kid) }; return nil }()
		hit := func() any { if (h1 == nil) { return h2 }; return h1 }()
		if (!(hit == nil)) {
			return xaBeX64PpCsfRw(
				nth(2, hit),
				pfx,
				nil,
				ltM,
				refM,
				noMvRetP,
				lvCtx,
				nth(3, hit),
				hs1,
				xaRevPrepend(nth(0, hit), acc),
				xaRevPrepend(nth(1, hit), stubs),
			)
		} else {
			return xaBeX64PpCsfRw(
				r1,
				pfx,
				xaBeX64PpCsfUpdShl(ins, pshl),
				ltM,
				refM,
				noMvRetP,
				lvCtx,
				kid,
				hs1,
				alCons(ins, acc),
				stubs,
			)
		}
	}
}

func xaBeX64PpCmovStlfFwd(ir any, noMvRetP any, lvCtx any) any {
	if ((ir == nil) ||
		alTruthy(xaBeX64PpHasIndirectLblP(ir)) ||
		(!(alTruthy(xaBeX64PpCsfLastNftP(ir, -1)))) ||
		alTruthy(xaBeX64PpCsfFrameSplitP(alTail(ir), nil))) {
		return ir
	} else {
		pfx := func() any { if ((alHead(alHead(ir)) == 0) && stringp(nth(1, alHead(ir)))) { return nth(1, alHead(ir)) }; return "fn" }()
		ltM := xaBeX64PpDm120LblMap(ir, map[any]any{})
		refM := xaBeX64CollectRefLbls(ir, map[any]any{})
		r := xaBeX64PpCsfRw(ir, pfx, nil, ltM, refM, noMvRetP, lvCtx, 0, 0, nil, nil)
		if (r == nil) {
			return ir
		} else {
			return r
		}
	}
}

func xaBeX64PpRelocBridge(ir any) any {
	if ((ir == nil) || alTruthy(xaBeX64PpHasIndirectLblP(ir))) {
		return ir
	} else {
		return xaBeX64PpRbRounds(ir, 4)
	}
}

// local
func xaBeX64PpDemoteMovsxdRx32Ex(ir0 any, noMvRetP any, lvCtx any) any {
	ltM := xaBeX64PpDm120LblMap(ir0, map[any]any{})
	return xaBeX64PpDm120Rw(
		ir0,
		ltM,
		xaBeX64CollectRefLbls(ir0, map[any]any{}),
		xaBeX64PpHasIndirectLblP(ir0),
		noMvRetP,
		lvCtx,
		nil,
	)
}

func xaBeX64PpDemoteMovsxdRx32(ir any, noMvRetP any) any {
	return xaBeX64PpDemoteMovsxdRx32Ex(xaBeX64PpInvBrRw(ir, nil), noMvRetP, nil)
}

// General-purpose 1-test dispatch block jump-threading (`xa-be-x64-pp-thread-cmp-jmp`):
// When local label `(0 H)` is immediately `(cmp/test ins) (5 cc T) (7 F)` (`T != H`, `F != H`),
// replace unconditional `(7 H)` jumps with `(cmp/test ins) (5 cc T) (7 F)` (up to 32 sites per fn),
// eliminating the extra unconditional taken branch on every loop backedge (100% semantically identical!).
// local
func xaBeX64PpTcjScan(xs any, m any) any {
	if ((xs == nil) ||
		(alTail(xs) == nil) ||
		(alTail(alTail(xs)) == nil) ||
		(alTail(alTail(alTail(xs))) == nil)) {
		return m
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		i2 := nth(2, xs)
		i3 := nth(3, xs)
		if ((alHead(i0) == 0) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, i0))) &&
			((alHead(i1) == 10) || (alHead(i1) == 22) || (alHead(i1) == 28) || (alHead(i1) == 263)) &&
			(alHead(i2) == 5) &&
			(alHead(i3) == 7) &&
			(!(alEqual(nth(2, i2), nth(1, i0)))) &&
			(!(alEqual(nth(1, i3), nth(1, i0))))) {
			return xaBeX64PpTcjScan(alTail(xs), alPut(m, nth(1, i0), []any{i1, i2, i3}))
		} else {
			return xaBeX64PpTcjScan(alTail(xs), m)
		}
	}
}

// local
func xaBeX64PpTcjRw(xs any, m any, rem int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((rem > 0) && (op == 7) && alHas(m, nth(1, ins))) {
			tri := alGet(m, nth(1, ins))
			return xaBeX64PpTcjRw(
				alTail(xs),
				m,
				alWrap((rem - 1)),
				alCons(nth(2, tri), alCons(nth(1, tri), alCons(nth(0, tri), acc))),
			)
		} else {
			return xaBeX64PpTcjRw(alTail(xs), m, rem, alCons(ins, acc))
		}
	}
}

func xaBeX64PpThreadCmpJmp(ir any) any {
	m := xaBeX64PpTcjScan(ir, map[any]any{})
	if (alLen(m) == 0) {
		return ir
	} else {
		return xaBeX64PpTcjRw(ir, m, 32, nil)
	}
}

// General-purpose backward-branch loop alignment (`xa-be-x64-pp-align-back-loops`):
// Insert `.p2align 4` (`(51)`) immediately before any local label `L` targeted by a backward conditional
// branch `(5 cc L)` when the preceding instruction is an unconditional non-fallthrough transfer (`7`/`8`/`21`/`60`),
// so rotated bottom-tested hot loops align cleanly to 16-byte fetch boundaries with ZERO dynamically executed NOPs!
func xaBeX64PpAblScan(xs any, idx int64, posM any, backM any) any {
	if (xs == nil) {
		return backM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) {
			return xaBeX64PpAblScan(alTail(xs), alWrap((idx + 1)), alPut(posM, nth(1, ins), idx), backM)
		} else if (((op == 5) || (op == 6)) && alHas(posM, nth(2, ins))) {
			return xaBeX64PpAblScan(alTail(xs), alWrap((idx + 1)), posM, alPut(backM, nth(2, ins), true))
		} else {
			return xaBeX64PpAblScan(alTail(xs), alWrap((idx + 1)), posM, backM)
		}
	}
}

// local
func xaBeX64PpAblWidenRev(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		return xaBeX64PpAblWidenRev(
			alTail(xs),
			alCons(func() any {
				if (op == 6) {
					return []any{5, nth(1, ins), nth(2, ins)}
				} else if (op == 8) {
					return []any{7, nth(1, ins)}
				} else {
					return ins
				}
			}(), acc),
		)
	}
}

// local
func xaBeX64PpAblRw(xs any, backM any, prevOp int64, chg int64, hasS int64, tightAln any, acc any) any {
	if (xs == nil) {
		if (chg == 0) {
			return nil
		} else if (hasS == 0) {
			return reverse(acc)
		} else {
			return xaBeX64PpAblWidenRev(acc, nil)
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		hs1 := func() any { if ((op == 6) || (op == 8)) { return 1 }; return hasS }()
		if ((op == 0) &&
			alHas(backM, nth(1, ins)) &&
			((prevOp == 7) || (prevOp == 8) || (prevOp == 21) || (prevOp == 60))) {
			aln := func() any { if alTruthy(xaBeX64PpTightLoopP(nth(1, ins), alTail(xs), 42)) { return tightAln }; return []any{51} }()
			return xaBeX64PpAblRw(alTail(xs), backM, 0, 1, hs1, tightAln, alCons(ins, alCons(aln, acc)))
		} else if ((op == 0) &&
			alHas(backM, nth(1, ins)) &&
			((prevOp == 51) || ((alHead(tightAln) == 267) && (prevOp == 191))) &&
			pairp(acc) &&
			pairp(alTail(acc)) &&
			alTruthy(func() any {
				pop := alHead(alHead(alTail(acc)))
				return ((pop == 7) || (pop == 8) || (pop == 21) || (pop == 60))
			}()) &&
			alTruthy(xaBeX64PpTightLoopP(nth(1, ins), alTail(xs), 42))) {
			return xaBeX64PpAblRw(
				alTail(xs),
				backM,
				0,
				1,
				hs1,
				tightAln,
				alCons(ins, alCons(tightAln, alTail(acc))),
			)
		} else {
			return xaBeX64PpAblRw(alTail(xs), backM, op, chg, hs1, tightAln, alCons(ins, acc))
		}
	}
}

func xaBeX64PpAlignBackLoopsEx(ir any, align64P any) any {
	bm := xaBeX64PpAblScan(ir, 0, map[any]any{}, map[any]any{})
	if (alLen(bm) == 0) {
		return ir
	} else {
		r := xaBeX64PpAblRw(
			ir,
			bm,
			-1,
			0,
			0,
			func() any { if alTruthy(align64P) { return []any{267} }; return []any{191} }(),
			nil,
		)
		if (r == nil) {
			return ir
		} else {
			return r
		}
	}
}

func xaBeX64PpAlignBackLoops(ir any) any {
	return xaBeX64PpAlignBackLoopsEx(ir, nil)
}

