// [Alien pure view (go) | 230 fns, 0 structs | 4 effectful]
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
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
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
func alApply(fn any, args any) any { _ = args; return fn }
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alValues(xs ...any) []any { return xs }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Register accessor (an absent register is fail-closed top).
func xcbReg(st any, r int64) any {
	v := alGet(alAt(st, 0), r)
	if (v == nil) {
		return xctTop()
	} else {
		return v
	}
}

// Pseudo-register key for the upper 128 bits ymm[255:128] of x86-64 vector register x (0..15).
func xcbYhKey(x int64) string {
	return alCat("yh", alStr(x))
}

// Upper 128-bit lane abstract value of x86-64 ymm register x (0..15), fail-closed top when absent.
func xcbYh(st any, x int64) any {
	v := alGet(alAt(st, 0), xcbYhKey(x))
	if (v == nil) {
		return xctTop()
	} else {
		return v
	}
}

// Full 256-bit x86-64 ymm register x (0..15): join of low 128 bits regs[16+x] and upper 128 bits yh[x].
func xcbYmm(st any, x int64) any {
	return xctJoin(xcbReg(st, alWrap((16 + x))), xcbYh(st, x))
}

// Write the upper 128-bit lane of x86-64 ymm register x (0..15).
func xcbSetYh(st any, x int64, av any) any {
	return []any{alPut(alAt(st, 0), xcbYhKey(x), av), alAt(st, 1), alAt(st, 2), alAt(st, 3)}
}

// Write both the low 128-bit lane regs[16+x] and the upper 128-bit lane yh[x] of ymm register x (0..15).
func xcbSetYmm(st any, x int64, lo any, hi any) any {
	return xcbSetYh(xcbSet(st, alWrap((16 + x)), lo), x, hi)
}

// Clear the upper 128-bit lanes of ymm0..ymm15 (x86-64 vzeroupper).
func xcbVzeroupper(st any, r int64) any {
	if (r >= 16) {
		return st
	} else {
		return xcbVzeroupper(xcbSetYh(st, r, xctConst(0)), alWrap((r + 1)))
	}
}

// True when lbl is the table label of an audited jump-table entry belonging to the current function.
func xcbFnHasJtblP(c XaiCfgMap, lbl any) bool {
	return (stringp(lbl) &&
		alTruthy(xavListAnyP(
			func(jt any) bool {
				return (pairp(jt) && alEqual(alHead(jt), lbl))
			},
			alGet(c, "jtbls"),
		)))
}

// Number of target slots in the function's jump table tlbl (0 when absent or empty).
func xcbJtblSpan(c XaiCfgMap, tlbl string) int64 {
	return xavListFold(
		func(acc int64, jt any) int64 {
			if (pairp(jt) && alEqual(alHead(jt), tlbl)) {
				return alWrap((acc + xavListLen(alTail(jt))))
			} else {
				return acc
			}
		},
		0,
		alGet(c, "jtbls"),
	)
}

// Jump-table label when [b + ix*8] loads an audited in-range (0 <=u ix < span) entry from a public jtb base, else nil.
func xcbJtblLoadLbl(c XaiCfgMap, st any, b int64, ix int64) any {
	tl := xcbJtbOf(st, b)
	span := func() any { if (tl == nil) { return 0 }; return xcbJtblSpan(c, tl) }()
	bv := xcbReg(st, b)
	ixv := xcbReg(st, ix)
	uub := xctUubOf(ixv)
	if ((!(tl == nil)) &&
		(span > 0) &&
		(!alTruthy(xctS(bv))) &&
		(!alTruthy(xctS(ixv))) &&
		alTruthy(xctScalarP(ixv)) &&
		(!(uub == nil)) &&
		(uub <= span)) {
		return tl
	} else {
		return nil
	}
}

// Record in block-local loc that register r's current VN holds the base address of jump table lbl.
func xcbMarkJtb(st any, r int64, lbl string) any {
	vn := xcbVn(st, r)
	if (vn == nil) {
		return st
	} else {
		return []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), alPut(alAt(st, 3), alCat("jtb:", vn), lbl)}
	}
}

// Record in block-local loc that register r's current VN holds a target loaded from jump table lbl.
func xcbMarkJtt(st any, r int64, lbl string) any {
	vn := xcbVn(st, r)
	if (vn == nil) {
		return st
	} else {
		return []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), alPut(alAt(st, 3), alCat("jtt:", vn), lbl)}
	}
}

// Jump-table label whose base address register r's current VN holds, or nil.
func xcbJtbOf(st any, r int64) any {
	vn := xcbVn(st, r)
	if (vn == nil) {
		return nil
	} else {
		return alGet(alAt(st, 3), alCat("jtb:", vn))
	}
}

// Jump-table label whose loaded target register r's current VN holds, or nil.
func xcbJttOf(st any, r int64) any {
	vn := xcbVn(st, r)
	if (vn == nil) {
		return nil
	} else {
		return alGet(alAt(st, 3), alCat("jtt:", vn))
	}
}

// Write register r, dropping its block-local identity.
func xcbSet(st any, r int64, av any) any {
	return []any{alPut(alAt(st, 0), r, av), alAt(st, 1), alAt(st, 2), alDel(alAt(st, 3), r)}
}

// Write register r with a known dynamic value number vn (nil = unknown).
func xcbSetVn(st any, r int64, av any, vn any) any {
	st2 := xcbSet(st, r, av)
	if (vn == nil) {
		return st2
	} else {
		return []any{alAt(st2, 0), alAt(st2, 1), alAt(st2, 2), alPut(alAt(st2, 3), r, vn)}
	}
}

// Dynamic value number of register r in the current block, or nil.
func xcbVn(st any, r int64) any {
	return alGet(alAt(st, 3), r)
}

// Record that value number vn is (shl orig 3) in the current block.
func xcbSetSh3(st any, vn any, orig any) any {
	if ((vn == nil) || (orig == nil)) {
		return st
	} else {
		return []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), alPut(alAt(st, 3), alCat("h", alStr(vn)), orig)}
	}
}

// Flags accessor: (vec s src).
func xcbFlags(st any) any {
	return alAt(st, 1)
}

// Replace the flags (the optional third flags element records (vn-of-left . right-non-negative) for compares).
func xcbSetFlags(st any, s any, src any) any {
	return []any{alAt(st, 0), []any{s, src, nil}, alAt(st, 2), alAt(st, 3)}
}

// Replace the flags, recording compare operand facts x.
func xcbSetFlagsX(st any, s any, src any, x any) any {
	return []any{alAt(st, 0), []any{s, src, x}, alAt(st, 2), alAt(st, 3)}
}

// Replace the flags, recording compare operand facts x and the right operand's known value k (see `xcb-small-k`).
func xcbSetFlagsXk(st any, s any, src any, x any, k any) any {
	return []any{alAt(st, 0), []any{s, src, x, k}, alAt(st, 2), alAt(st, 3)}
}

// Known right operand value recorded by the last compare, or nil.
func xcbFlagsK(fl any) any {
	if (alLen(fl) > 3) {
		return alAt(fl, 3)
	} else {
		return nil
	}
}

// Upper bound of b when it is a public scalar known to lie in [0, 2^16), else nil.
func xcbSmallK(b any) any {
	if ((!alTruthy(xctS(b))) && (xctRs(b) == nil) && (xctSo(b) == nil)) {
		if alTruthy(xctKnownP(b)) {
			return xctKo(b)
		} else if (alTruthy(xctNn(b)) && numberp(xctMaxOf(b)) && (xctMaxOf(b) <= 65535)) {
			return xctMaxOf(b)
		} else if alTruthy(xctHz(b)) {
			return 65535
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Signed upper-bound refinement for an edge on which the last public compare x < K or x <= K holds (K below 2^16):
// every non-negative public pure scalar register or active aligned stack slot holding x's VN lies in [0, 2^16), and
// when x = orig << 3 for a non-negative fixnum pure scalar orig (0 <= orig < 2^60, so orig << 3 cannot wrap), every
// public pure scalar register or active slot holding orig lies in [0, 2^16) too.
func xcbUbRefine(st any, sp any, fl any, holds bool) any {
	x := alAt(fl, 2)
	if ((!alTruthy(holds)) || alTruthy(alAt(fl, 0)) || (!pairp(x)) || (xcbFlagsK(fl) == nil)) {
		return st
	} else {
		st1 := xcbVnMap(
			st,
			sp,
			alHead(x),
			func(v any) any {
				if (alTruthy(xctNn(v)) && (!alTruthy(xctS(v)))) {
					return alPut(alPut(xctWithNn(v), 3, true), 4, true)
				} else {
					return v
				}
			},
		)
		orig := alGet(alAt(st1, 3), alCat("h", alStr(alHead(x))))
		if (orig == nil) {
			return st1
		} else {
			return xcbVnMap(
				st1,
				sp,
				orig,
				func(v any) any {
					if (alTruthy(xctNn(v)) && alTruthy(xctFx(v)) && (!alTruthy(xctS(v)))) {
						return alPut(alPut(xctWithNn(v), 3, true), 4, true)
					} else {
						return v
					}
				},
			)
		}
	}
}

// Current rsp offset relative to the entry rsp, or nil when untracked.
func xcbSp(st any) any {
	return xctSo(xcbReg(st, 4))
}

// Current stack pointer offset relative to function entry (rsp = 4 on x86-64, sp = 31 on AArch64), or nil.
func xcbCurSp(c XaiCfgMap, st any) any {
	return xctSo(xcbReg(st, alMapGetOr(c, "spreg", 4)))
}

// True when aligned 8-byte slot off lies fully within the currently allocated private frame [sp, 0).
func xcbActiveSlotP(sp any, off any) bool {
	return (alTruthy(fixnump(sp)) &&
		alTruthy(fixnump(off)) &&
		(off >= sp) &&
		(off < 0) &&
		((off & 7) == 0))
}

// Stack slot read (missing, caller-frame, untracked-sp, or below-sp slots are fail-closed top).
func xcbSlot(st any, sp any, off int64) any {
	v := alGet(alAt(st, 2), off)
	if ((v == nil) || (!(alTruthy(xcbActiveSlotP(sp, off))))) {
		return xctTop()
	} else {
		return v
	}
}

// Stack slot write, always invalidating any block-local value number attached to slot off; writes outside the
// active private frame [sp, 0) drop the slot instead of recording stale memory.
func xcbSetSlot(st any, sp any, off int64, av any) any {
	s := func() any { if alTruthy(xcbActiveSlotP(sp, off)) { return alPut(alAt(st, 2), off, av) }; return alDel(alAt(st, 2), off) }()
	return []any{alAt(st, 0), alAt(st, 1), s, alDel(alAt(st, 3), alCat("sv", alStr(off)))}
}

// Stack slot write recording a block-local value number only for an active aligned private slot holding a pure public scalar.
func xcbSetSlotVn(st any, sp any, off int64, av any, vn any) any {
	st2 := xcbSetSlot(st, sp, off, av)
	if (alTruthy(xcbActiveSlotP(sp, off)) &&
		(!(vn == nil)) &&
		(!alTruthy(xctS(av))) &&
		(xctRs(av) == nil) &&
		(xctSo(av) == nil)) {
		return []any{
			alAt(st2, 0),
			alAt(st2, 1),
			alAt(st2, 2),
			alPut(alAt(st2, 3), alCat("sv", alStr(off)), alCons(off, vn)),
		}
	} else {
		return st2
	}
}

// Drop every stack slot and block-local slot VN outside the active private frame [sp, 0) (all of them when sp is nil).
func xcbKillBelowSp(st any, sp any) any {
	slots := func() any {
		if (sp == nil) {
			return map[any]any{}
		} else {
			return xavListFold(
				func(acc XctAmap, k any) XctAmap {
					if (numberp(k) && alTruthy(xcbActiveSlotP(sp, k))) {
						return acc
					} else {
						return alNarrow[XctAmap](alDel(acc, k))
					}
				},
				alAt(st, 2),
				mapKeys(alAt(st, 2)),
			)
		}
	}()
	loc := xavListFold(
		func(acc XctAmap, k any) XctAmap {
			if (stringp(k) && alTruthy(xavStrStartsWithP(k, "sv"))) {
				e := alGet(acc, k)
				if (pairp(e) && numberp(alHead(e)) && alTruthy(xcbActiveSlotP(sp, alHead(e)))) {
					return acc
				} else {
					return alNarrow[XctAmap](alDel(acc, k))
				}
			} else {
				return acc
			}
		},
		alAt(st, 3),
		mapKeys(alAt(st, 3)),
	)
	return []any{alAt(st, 0), alAt(st, 1), slots, loc}
}

// Reconcile stack-slot lifetimes after one instruction stepped st0 -> st1: an untracked or discontinuous stack
// pointer drops all tracked slots and slot VNs, and any stack shrink drops released slots below the new sp.
func xcbSpNorm(c XaiCfgMap, st0 any, st1 any) any {
	if (st1 == nil) {
		return nil
	} else {
		sp0 := xcbCurSp(c, st0)
		sp1 := xcbCurSp(c, st1)
		if ((sp0 == nil) || (sp1 == nil)) {
			return xcbKillBelowSp(st1, nil)
		} else if (sp1 > sp0) {
			return xcbKillBelowSp(st1, sp1)
		} else {
			return st1
		}
	}
}

// Drop every block-local stack-slot value number (used across runtime calls, unattributed writes, and fail-closed stores).
func xcbDropSv(st any) any {
	return []any{
		alAt(st, 0),
		alAt(st, 1),
		alAt(st, 2),
		xavListFold(
			func(acc XctAmap, k any) XctAmap {
				if (stringp(k) && alTruthy(xavStrStartsWithP(k, "sv"))) {
					return alNarrow[XctAmap](alDel(acc, k))
				} else {
					return acc
				}
			},
			alAt(st, 3),
			mapKeys(alAt(st, 3)),
		),
	}
}

// Set rsp to offset off.
func xcbSetSp(st any, off any) any {
	return xcbSet(st, 4, xctMk(nil, 0, 0, nil, nil, nil, off))
}

// Join two register/slot maps pointwise; keys missing on one side become top (uninitialized on that path).
func xcbJoinMap(a XctAmap, b XctAmap) XctAmap {
	ks := mapKeys(xavMapUnion(xcbKeyset(a), xcbKeyset(b)))
	return xavListFold(
		func(acc XctAmap, k any) XctAmap {
			x := alGet(a, k)
			y := alGet(b, k)
			return alNarrow[XctAmap](alPut(acc, k, func() any { if ((x == nil) || (y == nil)) { return xctTop() }; return xctJoin(x, y) }()))
		},
		map[any]any{},
		ks,
	)
}

// The key set of a map as a set map.
func xcbKeyset(m XctAmap) XctAmap {
	return xavBuildSetLoop(mapKeys(m), map[any]any{})
}

// Join two machine states (nil = unreached), dropping tracked stack slots whenever the joined stack pointer is untracked.
func xcbJoin(a any, b any, spk int64) any {
	if (a == nil) {
		if (b == nil) {
			return nil
		} else {
			return xcbKillBelowSp(b, xctSo(xcbReg(b, spk)))
		}
	} else if (b == nil) {
		return xcbKillBelowSp(a, xctSo(xcbReg(a, spk)))
	} else {
		fa := alAt(a, 1)
		fb := alAt(b, 1)
		regs := xcbJoinMap(alAt(a, 0), alAt(b, 0))
		sp := func() any {
			v := alGet(regs, spk)
			if (v == nil) {
				return nil
			} else {
				return xctSo(v)
			}
		}()
		return []any{
			regs,
			[]any{
				alOr(alAt(fa, 0), func() any { return alAt(fb, 0) }),
				func() any { if alEqual(alAt(fa, 1), alAt(fb, 1)) { return alAt(fa, 1) }; return nil }(),
				nil,
			},
			func() any { if (sp == nil) { return map[any]any{} }; return xcbJoinMap(alAt(a, 2), alAt(b, 2)) }(),
			map[any]any{},
		}
	}
}

// Canonical string of a register map (for change detection and call keys).
func xcbSerMap(m XctAmap) string {
	return xavListFold(
		func(acc string, k any) string {
			return alCat(acc, " ", alStr(k), "=", xctSer(alGet(m, k)))
		},
		"",
		mapKeys(m),
	)
}

// Canonical string of a state.
func xcbSer(st any) string {
	if (st == nil) {
		return "_"
	} else {
		return alCat(xcbSerMap(alAt(st, 0)), "|", alStr(alAt(alAt(st, 1), 0)), alStr(alAt(alAt(st, 1), 1)), "|", xcbSerMap(alAt(st, 2)))
	}
}

// Location string for violation messages.
func xcbWhere(c XaiCfgMap, idx int64) string {
	iv := alGet(c, "iv")
	return alCat("[B] ", alGet(c, "fnname"), " (", alGet(c, "fn"), "): inst ", alStr(idx), func() any { if (vecp(iv) && (idx >= 0) && (idx < alLen(iv))) { return alCat(" ", alStr(alAt(iv, idx))) }; return "" }())
}

// True when cc is one of the 14 canonical x86-64 condition-code mnemonics accepted by xa-cc-code.
func xcbCcOkP(cc any) bool {
	return (stringp(cc) &&
		(alEqual(cc, "o") ||
			alEqual(cc, "no") ||
			alEqual(cc, "b") ||
			alEqual(cc, "ae") ||
			alEqual(cc, "e") ||
			alEqual(cc, "ne") ||
			alEqual(cc, "be") ||
			alEqual(cc, "a") ||
			alEqual(cc, "s") ||
			alEqual(cc, "ns") ||
			alEqual(cc, "l") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "le") ||
			alEqual(cc, "g")))
}

// Canonical x86-64 condition-code name (only the 14 names encoded by xa-cc-code are accepted; aliases fail closed).
func xcbCc(cc string) string {
	if alTruthy(xcbCcOkP(cc)) {
		return cc
	} else {
		return ""
	}
}

// Decide condition cc from a flags source: 1 always, 0 never, -1 data dependent. Sources: ("eq") ZF=1 CF=SF=OF=0,
// ("zf" z) only ZF known, ("vals" x y) a compare of two known small non-negative integers.
func xcbDecide(cc0 string, src any) int64 {
	cc := xcbCc(cc0)
	k := func() any { if pairp(src) { return alHead(src) }; return nil }()
	if (k == nil) {
		return -1
	} else if alEqual(k, "eq") {
		if (alEqual(cc, "e") ||
			alEqual(cc, "ae") ||
			alEqual(cc, "be") ||
			alEqual(cc, "ns") ||
			alEqual(cc, "no") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "le")) {
			return 1
		} else if (alEqual(cc, "ne") ||
			alEqual(cc, "b") ||
			alEqual(cc, "a") ||
			alEqual(cc, "s") ||
			alEqual(cc, "o") ||
			alEqual(cc, "l") ||
			alEqual(cc, "g")) {
			return 0
		} else {
			return -1
		}
	} else if alEqual(k, "zf") {
		if alEqual(cc, "e") {
			return nth(1, src)
		} else if alEqual(cc, "ne") {
			return alWrap((1 - nth(1, src)))
		} else {
			return -1
		}
	} else if alEqual(k, "no-ovf") {
		if alEqual(cc, "o") {
			return 0
		} else if alEqual(cc, "no") {
			return 1
		} else {
			return -1
		}
	} else if alEqual(k, "vals") {
		return xcbDecideVals(cc, nth(1, src), nth(2, src))
	} else {
		return -1
	}
}

// Decide cc for cmp x, y over small non-negative integers (signed and unsigned orders agree, no overflow).
func xcbDecideVals(cc string, x int64, y int64) int64 {
	r := func() any {
		if alEqual(cc, "e") {
			return (x == y)
		} else if alEqual(cc, "ne") {
			return (!(x == y))
		} else if (alEqual(cc, "b") || alEqual(cc, "l") || alEqual(cc, "s")) {
			return (x < y)
		} else if (alEqual(cc, "ae") || alEqual(cc, "ge") || alEqual(cc, "ns")) {
			return (x >= y)
		} else if (alEqual(cc, "be") || alEqual(cc, "le")) {
			return (x <= y)
		} else if (alEqual(cc, "a") || alEqual(cc, "g")) {
			return (x > y)
		} else if alEqual(cc, "o") {
			return nil
		} else if alEqual(cc, "no") {
			return true
		} else {
			return alSym("unk")
		}
	}()
	if alEq(r, alSym("unk")) {
		return -1
	} else if alTruthy(r) {
		return 1
	} else {
		return 0
	}
}

// Flags source for a compare of a and b (same-p = same dynamic value).
func xcbCmpSrc(a any, b any, sameP bool) any {
	if alTruthy(sameP) {
		return []any{"eq"}
	} else if ((!(xctSo(a) == nil)) && (!(xctSo(b) == nil)) && (xctSo(a) == xctSo(b))) {
		return []any{"eq"}
	} else if (alTruthy(xctKnownP(a)) && alTruthy(xctKnownP(b))) {
		return []any{"vals", xctKo(a), xctKo(b)}
	} else if (!(((xctKz(a) & xctKo(b)) | (xctKo(a) & xctKz(b))) == 0)) {
		return []any{"zf", 0}
	} else {
		return nil
	}
}

// Flags source for a logic result r (and/or/xor/test: CF=OF=0).
func xcbLogicSrc(r any) any {
	if (alTruthy(xctKnownP(r)) && (xctKo(r) == 0)) {
		return []any{"eq"}
	} else if (!(xctKo(r) == 0)) {
		return []any{"zf", 0}
	} else {
		return nil
	}
}

// Flags source for an arithmetic result r (only ZF can be known).
func xcbArithSrc(r any) any {
	if (alTruthy(xctKnownP(r)) && (xctKo(r) == 0)) {
		return []any{"zf", 1}
	} else if (!(xctKo(r) == 0)) {
		return []any{"zf", 0}
	} else {
		return nil
	}
}

// Sink checks for a memory operand [base + idx*scale + disp]: secret base or index registers leak the address.
func xcbAddrCheck(c XaiCfgMap, st any, b int64, ix int64, idx int64) XaiCfgMap {
	c1 := func() any { if alTruthy(xctS(xcbReg(st, b))) { return xctViol(c, alCat(xcbWhere(c, idx), ": secret base address register in memory operand")) }; return c }()
	if ((ix >= 0) && alTruthy(xctS(xcbReg(st, ix)))) {
		return xctViol(
			c1,
			alCat(xcbWhere(c, idx), ": secret index register in memory operand (secret table lookup)"),
		)
	} else {
		return c1
	}
}

// Abstract value loaded with width w bytes from taint s and range flag fx (signed-p: sign-extending load); raw-p
// means the bytes come from raw data or header words, never from a stored pointer. Any other load may carry a
// pointer's bytes back (a 16- or 32-byte load in a vector lane, or a sub-word load whose halves reassemble a pointer
// to public data that xor with another pointer would re-attribute), so it is unattributed.
func xcbLoadedAv(s any, fx_2 any, w int64, signedP bool, rawP bool) any {
	rs := func() any { if alTruthy(rawP) { return nil }; return xctUnkRs() }()
	if (w == 8) {
		return xctMk(s, 0, 0, nil, fx_2, rs, nil)
	} else if (w > 8) {
		return xctMk(s, 0, 0, nil, nil, rs, nil)
	} else if alTruthy(signedP) {
		return xctMk(s, 0, 0, nil, true, rs, nil)
	} else {
		return xctZext(xctMk(s, 0, 0, nil, nil, rs, nil), alWrap((w * 8)))
	}
}

// Narrow a stack or thread-context slot value to a w-byte load (signed-p: sign-extending). The low bytes of a
// pointer keep its region set (xct-mem-rs), so a pointer reassembled from partial loads still reaches its regions.
func xcbNarrow(v any, w int64, signedP bool) any {
	if (w >= 8) {
		return v
	} else if alTruthy(signedP) {
		return xctMk(xctS(v), 0, 0, nil, true, xctMemRs(v), nil)
	} else {
		return xctZext(xctWithRs(v, xctMemRs(v), nil), alWrap((w * 8)))
	}
}

// Width- and alignment-aware TCB load: (values c av). A load outside the 128 KiB block fails closed, and so does any
// load that overlaps the self-pointer word [0, 8) but the exact word, which reads the TCB address (xcb-tc-self-av).
// Otherwise an aligned access within one word narrows the path-tracked slot (or its "gs" fallback, xcb-tc-path-load)
// and any other access joins every overlapped aligned slot (xct-tc-load-span) and narrows a sub-word result; both
// join the "tcb" region taint.
func xcbTcLoadW(c XaiCfgMap, st any, off int64, w int64, signedP bool, where string) any {
	if (!(alTruthy(xctTcInBlockP(off, w)))) {
		return alValues(xctViol(c, alCat(where, ": thread-context load outside the 128 KiB block (fail closed)")), xcbNarrow(xctTop(), w, signedP))
	} else if ((off == 0) && (w == 8)) {
		return xcbTcSelfAv(c, st, where)
	} else if alTruthy(xctTcSelfOverlapP(off, w)) {
		return alValues(xctViol(
			c,
			alCat(where, ": partial or unaligned load of the TCB self-pointer word [0, 8) (fail closed)"),
		), xcbNarrow(xctTop(), w, signedP))
	} else if (((off & 7) == 0) && (w <= 8)) {
		c1, v0 := xcbTcPathLoad(c, st, off, where)
		return alValues(c1, xcbNarrow(xcaTcRegionJoin(c1, v0), w, signedP))
	} else {
		c1, v0 := xctTcLoadSpan(c, off, w, where)
		v1 := xcaTcRegionJoin(c1, v0)
		return alValues(c1, func() any { if (w < 8) { return xcbNarrow(v1, w, signedP) }; return v1 }())
	}
}

// The TCB address read from the self-pointer word [0, 8) (`mov r, gs:[0]`, or any exact load of the word through a
// TCB pointer on either ISA): (values c av), the TCB pointer while this path still holds "tcself" (the entry state
// seeds it; a store that may overwrite the word drops it, also in a callee whose exit state comes back), else a
// violation and top. A sticky secret unattributed store ("unkst") joins the "tcb" region taint, as for every TCB read.
func xcbTcSelfAv(c XaiCfgMap, st any, where string) (any, any) {
	sv := alGet(alAt(st, 0), "tcself")
	if ((sv == nil) || alTruthy(xctTopLikeP(sv))) {
		return xctViol(
			c,
			alCat(where, ": TCB self-pointer word [0, 8) read after a store that may have overwritten it (fail closed)"),
		), xctTop()
	} else {
		return c, func() any { if alTruthy(alGet(c, "unkst")) { return xcaTcRegionJoin(c, xcaTcAv()) }; return xcaTcAv() }()
	}
}

// Validate memory operand registers and displacement for the target architecture (x86-64 requires GPRs 0..15,
// SIB index != rsp, and signed i32 displacement; AArch64 requires base 0..31, index -1 or 0..30, and offset in
// [-1024, 65520]); returns nil when valid or a fail-closed diagnostic suffix.
func xcbMemOpErr(c XaiCfgMap, b any, ix any, disp any) *string {
	if alEqual(alGet(c, "arch"), "a64") {
		if (!(alTruthy(fixnump(b)) && (b >= 0) && (b <= 31))) {
			return "invalid AArch64 base register in memory operand (fail closed)"
		} else if (!(alEqual(ix, -1) || (alTruthy(fixnump(ix)) && (ix >= 0) && (ix <= 30)))) {
			return "invalid AArch64 index register in memory operand (fail closed)"
		} else if (!(alTruthy(fixnump(disp)) && (disp >= -1024) && (disp <= 65520))) {
			return "memory displacement out of AArch64 range (fail closed)"
		} else {
			return nil
		}
	} else if (!alTruthy(xavRegOkP(b))) {
		return "invalid base register in memory operand (fail closed)"
	} else if (!(alEqual(ix, -1) || (alTruthy(xavRegOkP(ix)) && (!(ix == 4))))) {
		return "invalid or rsp SIB index register in memory operand (fail closed)"
	} else if (!alTruthy(xavI32OkP(disp))) {
		return "memory displacement out of x86-64 i32 range (fail closed)"
	} else {
		return nil
	}
}

// Load w bytes from [b + ix + disp] with unscaled index (scale 1, ix = -1 for none): (values c av).
func xcbLoad(c XaiCfgMap, st any, b any, ix any, disp any, w int64, signedP bool, idx int64) any {
	return xcbLoadSc(c, st, b, ix, 1, disp, w, signedP, idx)
}

// Load w bytes from [b + ix*sc + disp] (ix = -1 for none): (values c av). A frame address in either register is a
// stack access (an indexed one is top), and the regions an index register may point into join the base's
// (xcb-access-base), so a pointer difference in ix cannot read another region's data as the base's. A load through a
// TCB pointer at an unknown offset (indexed, or a computed base) may read any word, inside the block or not (a
// secret stack slot, the self-pointer word, a partial word), so it is fail-closed top and never reads "tcb".
func xcbLoadSc(c XaiCfgMap, st any, b any, ix any, sc int64, disp any, w int64, signedP bool, idx int64) (any, any) {
	merr := xcbMemOpErr(c, b, ix, disp)
	if (!(merr == nil)) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": ", merr)), xcbNarrow(xctTop(), w, signedP)
	} else {
		c1 := xcbAddrCheck(c, st, b, ix, idx)
		base := xcbReg(st, b)
		ixv := func() any { if (ix >= 0) { return xcbReg(st, ix) }; return nil }()
		so := xctSo(base)
		tcP := alOr(xcaTcP(base), func() any { return alAnd((ix >= 0), func() any { return xcaTcP(ixv) }) })
		tco := func() any { if (alTruthy(tcP) && (ix < 0)) { return xcaTcOff(base, disp) }; return nil }()
		if ((!(so == nil)) && (ix < 0)) {
			off := xcbFxAdd(so, disp)
			end := func() any { if (off == nil) { return nil }; return xcbFxAdd(off, w) }()
			serr := func() any { if ((off == nil) || (end == nil)) { return nil }; return xcbAllocaSpillErr(c1, off, w) }()
			if ((off == nil) || (end == nil)) {
				return xctViol(c1, alCat(xcbWhere(c, idx), ": stack load offset overflow (fail closed)")), xcbNarrow(xctTop(), w, signedP)
			} else if (!(serr == nil)) {
				return xctViol(c1, alCat(xcbWhere(c, idx), ": ", serr)), xcbNarrow(xctTop(), w, signedP)
			} else {
				return c1, xcbStackLoad(st, xcbCurSp(c, st), off, w, signedP)
			}
		} else if ((!(so == nil)) || ((ix >= 0) && (!(xctSo(ixv) == nil)))) {
			return c1, xctTop()
		} else if (!(tco == nil)) {
			return xcbTcLoadW(c1, st, tco, w, signedP, xcbWhere(c, idx))
		} else if alTruthy(tcP) {
			return c1, func() any { if (w < 8) { return xcbNarrow(xctTop(), w, signedP) }; return xctTop() }()
		} else {
			ab := xcbAccessBase(base, ixv)
			ids0 := xctBaseIds(ab)
			rawOrel := xctObjrel(ab, disp, (ix >= 0), xcbScaledIdxNnP(st, ix, sc))
			orel := xctOrelW(rawOrel, w)
			oerr, alw := xcbAllocaAccessCheck(c1, ids0, ab, ix, ixv, sc, disp, rawOrel, w)
			c1b := func() any { if (oerr == nil) { return c1 }; return xctViol(c1, alCat(xcbWhere(c, idx), ": ", oerr)) }()
			rids := func() any { if alTruthy(alw) { return xcbAllocaAllIds(c1, ids0) }; return ids0 }()
			rorel := func() any { if alTruthy(alw) { return nil }; return orel }()
			s0, fx_2 := xctRgReadWord(
	c1b,
	rids,
	rorel,
	func() any { if ((ix < 0) && (!alTruthy(alw))) { return w }; return 0 }(),
)
			s := alOr(s0, func() any { return alAnd(alw, func() any { return xcbAnyStackSecP(st) }) })
			v := xcbLoadedAv(s, fx_2, w, signedP, xcbRawRegionsP(c1b, ab))
			fv := func() any { if ((ix < 0) && (!alTruthy(alw))) { return xctFldLoad(c1b, ids0, orel, w) }; return nil }()
			return c1b, func() any {
				if (!(fv == nil)) {
					return fv
				} else if ((ix < 0) &&
					(!alTruthy(alw)) &&
					(!alTruthy(signedP)) &&
					alTruthy(xctMetaLoadP(c1b, ab, orel, w))) {
					return xctMetaAv(v, orel)
				} else {
					return v
				}
			}()
		}
	}
}

// Region-lookup base of an access [b + ix*scale + disp]: the base value itself, or, when the index register may hold a
// pointer (a pointer difference in ix moves the address into its regions; a rewritten frame address adds "unk"), a
// copy whose region set also holds the index's and whose object position is unknown.
func xcbAccessBase(base any, ixv any) any {
	if ((ixv == nil) || (xctMemRs(ixv) == nil)) {
		return base
	} else {
		return xctWithPo(
			xctWithRs(
				base,
				xctRsUnion(
					func() any { if (xctRs(base) == nil) { return xctUnkRs() }; return xctRs(base) }(),
					xctMemRs(ixv),
				),
				nil,
			),
			nil,
		)
	}
}

// The 8-byte aligned stack slot offsets overlapping [off, off + w), in increasing order, or nil on invalid/overflow.
func xcbSpan(off any, w any) []any {
	end := xcbFxAdd(off, w)
	if ((end == nil) || (!alTruthy(fixnump(w))) || (w <= 0)) {
		return nil
	} else {
		return xcbSpanLoop(alWrap((off - (off & 7))), end, nil)
	}
}

// Aligned slot offsets from a below end (accumulated in reverse, returned in order), stopping before 61-bit wrap.
func xcbSpanLoop(a int64, end int64, acc []any) []any {
	if (a >= end) {
		return reverse(acc)
	} else {
		na := xcbFxAdd(a, 8)
		if (na == nil) {
			return reverse(alCons(a, acc))
		} else {
			return xcbSpanLoop(na, end, alCons(a, acc))
		}
	}
}

// Value of a w-byte stack load at frame offset off: an aligned load within one active slot narrows that slot; any
// other access joins the taint of every overlapped slot (inactive or caller-frame slots read as top). An unaligned
// 8-byte load is unattributed; any other keeps the overlapped slots' region sets (xct-span-rs), so a 16- or 32-byte
// reload of a spilled pointer to secret data still reaches it once a lane moves back to a general register.
func xcbStackLoad(st any, sp any, off any, w int64, signedP bool) any {
	span := xcbSpan(off, w)
	if (span == nil) {
		return xcbNarrow(xctTop(), w, signedP)
	} else if (((off & 7) == 0) && (w <= 8)) {
		return xcbNarrow(xcbSlot(st, sp, off), w, signedP)
	} else {
		s := xavListAnyP(
			func(a int64) bool {
				return (!(xctS(xcbSlot(st, sp, a)) == nil))
			},
			span,
		)
		rs := xavListFold(
			func(acc any, a int64) any {
				return xctRsUnion(acc, xctMemRs(xcbSlot(st, sp, a)))
			},
			nil,
			span,
		)
		if (w == 8) {
			return xctMk(s, 0, 0, nil, nil, xctUnkRs(), nil)
		} else {
			return xcbNarrow(xctMk(s, 0, 0, nil, nil, xctSpanRs(rs, off), nil), w, signedP)
		}
	}
}

// True when every region base may point into holds raw bytes/integers (strings, i64 vectors, string buffers).
func xcbRawRegionsP(c XaiCfgMap, base any) bool {
	return ((!(xctRs(base) == nil)) &&
		alTruthy(xavListAllP(
			func(id string) bool {
				return xctMetaKindP(alAt(xctRgGet(c, id), 3))
			},
			mapKeys(xctRs(base)),
		)))
}

// True when index register ix holds a value proven non-negative (by value or a dominating unsigned bounds check).
func xcbIdxNnP(st any, ix int64) bool {
	return ((ix >= 0) &&
		(alTruthy(xctNn(xcbReg(st, ix))) ||
			alTruthy(func() any {
				vn := xcbVn(st, ix)
				return ((!(vn == nil)) && alHas(alAt(st, 3), alCat("nn", vn)))
			}())))
}

// True when index register ix multiplied by byte scale sc provably stays non-negative without 64-bit signed wrap.
func xcbScaledIdxNnP(st any, ix int64, sc int64) bool {
	return ((ix >= 0) && alTruthy(xctScaledIdxNnP(xcbReg(st, ix), xcbIdxNnP(st, ix), sc)))
}

// Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1): (values c st).
func xcbStore(c XaiCfgMap, st any, b any, ix any, disp any, w int64, v any, idx int64) any {
	return xcbStoreVnSc(c, st, b, ix, 1, disp, w, v, nil, idx)
}

// Store value v with width w bytes to [b + ix*sc + disp] without a block-local VN: (values c st).
func xcbStoreSc(c XaiCfgMap, st any, b any, ix any, sc int64, disp any, w int64, v any, idx int64) any {
	return xcbStoreVnSc(c, st, b, ix, sc, disp, w, v, nil, idx)
}

// Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1) and optional VN: (values c st).
func xcbStoreVn(c XaiCfgMap, st any, b any, ix any, disp any, w int64, v any, vn any, idx int64) any {
	return xcbStoreVnSc(c, st, b, ix, 1, disp, w, v, vn, idx)
}

// Store value v with width w bytes to [b + ix*sc + disp], optionally recording block-local value number vn on an
// aligned 8-byte private stack store of a pure public scalar: (values c st). Stack slots are tracked exactly; heap
// stores join into every possibly aliased region, and unknown-offset TCB or unattributed stores widen every slot.
func xcbStoreVnSc(c XaiCfgMap, st any, b any, ix any, sc int64, disp any, w int64, v any, vn any, idx int64) (any, any) {
	merr := xcbMemOpErr(c, b, ix, disp)
	if (!(merr == nil)) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": ", merr)), xcbDropSv(st)
	} else {
		c1 := xcbAddrCheck(c, st, b, ix, idx)
		base := xcbReg(st, b)
		ixv := func() any { if (ix >= 0) { return xcbReg(st, ix) }; return nil }()
		so := xctSo(base)
		if ((!(so == nil)) && (ix < 0)) {
			off := xcbFxAdd(so, disp)
			end := func() any { if (off == nil) { return nil }; return xcbFxAdd(off, w) }()
			serr := func() any { if ((off == nil) || (end == nil)) { return nil }; return xcbAllocaSpillErr(c1, off, w) }()
			if ((off == nil) || (end == nil)) {
				return xctViol(c1, alCat(xcbWhere(c, idx), ": stack store offset overflow (fail closed)")), xcbDropSv(st)
			} else if (end > 0) {
				return xctViol(c1, alCat(xcbWhere(c, idx), ": store into the caller frame (unmodeled, fail closed)")), xcbDropSv(st)
			} else if (!(serr == nil)) {
				return xctViol(c1, alCat(xcbWhere(c, idx), ": ", serr)), xcbDropSv(st)
			} else {
				return c1, xcbStackStoreVn(st, xcbCurSp(c, st), off, w, v, vn)
			}
		} else if ((!(so == nil)) || ((ix >= 0) && (!(xctSo(ixv) == nil)))) {
			return xctViol(c1, alCat(xcbWhere(c, idx), ": indexed stack store (unmodeled, fail closed)")), xcbDropSv(st)
		} else {
			tcP := alOr(xcaTcP(base), func() any { return alAnd((ix >= 0), func() any { return xcaTcP(ixv) }) })
			tco := func() any { if (alTruthy(tcP) && (ix < 0)) { return xcaTcOff(base, disp) }; return nil }()
			c1b := func() any { if alTruthy(tcP) { return xcbTcStoreCheck(c1, tco, w, v, xcbWhere(c, idx)) }; return c1 }()
			ab := xcbAccessBase(base, ixv)
			ids0 := xctBaseIds(ab)
			rawOrel := xctObjrel(ab, disp, (ix >= 0), xcbScaledIdxNnP(st, ix, sc))
			orel := xctOrelW(rawOrel, w)
			oerr, alw := xcbAllocaAccessCheck(c1b, ids0, ab, ix, ixv, sc, disp, rawOrel, w)
			c1c := func() any { if (oerr == nil) { return c1b }; return xctViol(c1b, alCat(xcbWhere(c, idx), ": ", oerr)) }()
			unk0 := alOr(
				alw,
				func() any {
					return xavListAnyP(
						func(id string) bool {
							return alEqual(id, "unk")
						},
						ids0,
					)
				},
			)
			tcu := alAnd(tcP, func() any { return ((tco == nil) && (!alTruthy(unk0))) })
			ids1 := func() any { if alTruthy(alw) { return xcbAllocaAllIds(c1c, ids0) }; return ids0 }()
			ids := func() any { if (alTruthy(tcu) || alTruthy(alw)) { return alCons("unk", ids1) }; return ids1 }()
			sorel := func() any { if alTruthy(alw) { return nil }; return orel }()
			c2 := xctHeapStore(
				c1c,
				ids,
				sorel,
				func() any { if ((ix < 0) && (!alTruthy(alw))) { return w }; return 0 }(),
				v,
				xctStoreTaint(c1c, v),
				alAnd((w == 8), func() any { return xctFx(v) }),
			)
			c3 := func() any { if (!(tco == nil)) { return xcbTcGsStore(c2, tco, w, v) }; return c2 }()
			st1 := func() any { if alTruthy(tcP) { return xcbTcStorePath(st, tco, w, v) }; return st }()
			if (alTruthy(unk0) || alTruthy(tcu)) {
				return xcbUnkStore(c3, st1, v)
			} else {
				return c3, st1
			}
		}
	}
}

// A store through an unattributed pointer (which may be a stack pointer whose exact offset was lost) may alias
// any stack slot or thread-context word: join its taint into every tracked slot of this frame, forget the
// path-tracked thread-context words (xcb-drop-tc, "tcself" included), drop all block-local slot VNs, and record
// sticky flags that every caller mirrors after each module call (xcb-after-call): "unkwr", "unkptr", and "unkst".
func xcbUnkStore(c XaiCfgMap, st any, v any) (any, any) {
	s := xctStoreTaint(c, v)
	ptr := ((!(xctRs(v) == nil)) || (!(xctSo(v) == nil)))
	d := xctMk(
		s,
		0,
		0,
		nil,
		nil,
		func() any { if alTruthy(ptr) { return xctUnkRs() }; return nil }(),
		nil,
	)
	st2 := xcbDropSv(xcbDropTc(xcbTaintSlots(st, xcbCurSp(c, st), d)))
	return xcbSticky(xcbSticky(xcbSticky(c, "unkwr", true), "unkptr", ptr), "unkst", s), st2
}

// Set sticky context flag k when p holds, bumping "sver" the first time so the rounds rerun with it set.
func xcbSticky(c XaiCfgMap, k string, p any) XaiCfgMap {
	if (alTruthy(p) && (!(alTruthy(alGet(c, k))))) {
		return alNarrow[XaiCfgMap](alPut(alPut(c, k, true), "sver", alWrap((alMapGetOr(c, "sver", 0) + 1))))
	} else {
		return c
	}
}

// Join d into every tracked active stack slot of st.
func xcbTaintSlots(st any, sp any, d any) any {
	return xavListFold(
		func(acc any, a int64) any {
			return xcbSetSlot(acc, sp, a, xctJoin(xcbSlot(acc, sp, a), d))
		},
		st,
		mapKeys(alAt(st, 2)),
	)
}

// Store w bytes of v at frame offset off into every overlapped active slot without a block-local value number.
func xcbStackStore(st any, sp any, off any, w int64, v any) any {
	return xcbStackStoreVn(st, sp, off, w, v, nil)
}

// Store w bytes of v at frame offset off into every overlapped active slot: an aligned 8-byte store replaces its slot
// and records vn when pure/public, a wider full-slot store replaces with taint/regions, and a partial overwrite joins.
func xcbStackStoreVn(st any, sp any, off any, w int64, v any, vn any) any {
	end := xcbFxAdd(off, w)
	span := func() any { if (end == nil) { return nil }; return xcbSpan(off, w) }()
	if ((end == nil) || (span == nil)) {
		return xcbDropSv(xcbKillBelowSp(st, nil))
	} else if ((w == 8) && ((off & 7) == 0)) {
		return xcbSetSlotVn(st, sp, off, v, vn)
	} else {
		d := xctMk(xctS(v), 0, 0, nil, nil, xctSpanRs(xctMemRs(v), off), nil)
		return xavListFold(
			func(acc any, a int64) any {
				a8 := xcbFxAdd(a, 8)
				if ((!(a8 == nil)) && (a >= off) && (a8 <= end)) {
					return xcbSetSlot(acc, sp, a, d)
				} else {
					return xcbSetSlot(acc, sp, a, xctJoin(xcbSlot(acc, sp, a), d))
				}
			},
			st,
			span,
		)
	}
}

// Displacement operand of an indexed MIR form (optional trailing element).
func xcbIdxDisp(ins []any) any {
	if (xavListLen(ins) > 4) {
		return nth(4, ins)
	} else {
		return 0
	}
}

// Fresh dynamic value number for the value defined at instruction idx.
func xcbFresh(idx int64) string {
	return alCat("v", alStr(idx))
}

// Exact stack offset of a stack pointer a plus immediate k (any sign or magnitude), which the 16-bit known-bits
// domain alone cannot track; drops to unattributed on non-fixnum or 61-bit overflow, leaving non-stack values unchanged.
func xcbSoImm(r any, a any, k any) any {
	so := xctSo(a)
	if (so == nil) {
		return r
	} else {
		nso := xcbFxAdd(so, k)
		if (nso == nil) {
			return xctWithRs(r, xctRsAddUnk(xctRs(a)), nil)
		} else {
			return xctWithRs(r, xctRs(a), nso)
		}
	}
}

// Register-register / register-immediate ALU op result and flags source: (values av src).
func xcbAlu(op int64, a any, b any) any {
	if (op == 266) {
		return alValues(xctAnd(xctAddsub(a, b, nil), xctConst(4294967295)), nil)
	} else if ((op == 23) || (op == 11)) {
		r := xctAddsub(a, b, nil)
		return alValues(r, xcbArithSrc(r))
	} else if ((op == 24) || (op == 12)) {
		r := xctAddsub(a, b, true)
		return alValues(r, xcbArithSrc(r))
	} else if ((op == 26) || (op == 31)) {
		r := xctAnd(a, b)
		return alValues(r, xcbLogicSrc(r))
	} else if ((op == 25) || (op == 32)) {
		r := xctOr(a, b)
		return alValues(r, xcbLogicSrc(r))
	} else if ((op == 27) || (op == 33)) {
		r := xctXor(a, b)
		return alValues(r, xcbLogicSrc(r))
	} else {
		return alValues(xctMul(a, b), nil)
	}
}

// ALU rr/ri forms (add/sub/and/or/xor/imul): dst op= src; zeroing idioms are public constants.
// Enforces exact arity and x86-64 register/imm32 encodability and fails closed if add/sub rsp, reg overflows 61-bit stack coordinates.
func xcbStepAlu(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	d := nth(1, ins)
	ri := ((op == 11) || (op == 12) || (op == 31) || (op == 32) || (op == 33) || (op == 266))
	s2 := nth(2, ins)
	if (!(al == 3)) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed ALU operand arity (fail closed)")), st, 3, nil)
	} else if (!alTruthy(xavRegOkP(d))) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid destination register in ALU (fail closed)")), st, 3, nil)
	} else if (alTruthy(ri) && (!alTruthy(xavI32OkP(s2)))) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": ALU immediate out of x86-64 i32 range (fail closed)")), st, 3, nil)
	} else if ((!alTruthy(ri)) && (!alTruthy(xavRegOkP(s2)))) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid source register in ALU (fail closed)")), st, 3, nil)
	} else {
		same := ((!alTruthy(ri)) && (d == s2))
		a := xcbReg(st, d)
		b := func() any { if alTruthy(ri) { return xctConst(s2) }; return xcbReg(st, s2) }()
		if (alTruthy(same) && ((op == 27) || (op == 24))) {
			return alValues(c, xcbSetFlags(xcbSetVn(st, d, xctConst(0), xcbFresh(idx)), nil, []any{"eq"}), 0, nil)
		} else {
			r0, src := xcbAlu(op, a, b)
			k := func() any {
				if (op == 11) {
					return s2
				} else if (op == 12) {
					return xcbFxSub(0, s2)
				} else {
					return nil
				}
			}()
			r := func() any { if (k == nil) { return r0 }; return xcbSoImm(xcbImmAdd(a, k), a, k) }()
			rspOvf := alAnd(
				(d == 4),
				func() any {
					return alAnd(
						(xctSo(r) == nil),
						func() any {
							return alOr(
								alAnd(
									((op == 23) || (op == 24)),
									func() any {
										return alAnd((!(xctSo(a) == nil)), func() any { return xctKnownP(b) })
									},
								),
								func() any {
									return alAnd(
										(op == 23),
										func() any {
											return alAnd((!(xctSo(b) == nil)), func() any { return xctKnownP(a) })
										},
									)
								},
							)
						},
					)
				},
			)
			fs := func() any { if (op == 37) { return alOr(alAt(xcbFlags(st), 0), func() any { return alOr(xctS(a), func() any { return xctS(b) }) }) }; return alOr(xctS(a), func() any { return xctS(b) }) }()
			st2 := xcbSetFlags(xcbOffVn(xcbSetVn(st, d, r, xcbFresh(idx)), xcbVn(st, d), k, idx), fs, src)
			if alTruthy(rspOvf) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": rsp arithmetic offset overflow (fail closed)")), st, 3, nil)
			} else {
				return alValues(c, st2, 0, nil)
			}
		}
	}
}

// a + k for a constant k (subtracting -k when k is negative, so `xct-lb-sub` applies); guards non-fixnum and FX_MIN.
func xcbImmAdd(a any, k any) any {
	if (!alTruthy(fixnump(k))) {
		return xctAddsub(a, xctConst(k), nil)
	} else if (k < 0) {
		nk := xcbFxSub(0, k)
		if (nk == nil) {
			return xctAddsub(a, xctConst(k), nil)
		} else {
			return xctAddsub(a, xctConst(nk), true)
		}
	} else {
		return xctAddsub(a, xctConst(k), nil)
	}
}

// Record that the value number defined at instruction idx is src + k (block-local, for `xcb-sgn-refine`).
func xcbOffVn(st any, src any, k any, idx int64) any {
	if ((src == nil) || (k == nil)) {
		return st
	} else {
		return []any{
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			alPut(alAt(st, 3), alCat("o", xcbFresh(idx)), alCons(src, k)),
		}
	}
}

// Refinement of an edge on which the value with number vn is non-negative (sign bit clear): every scalar register
// or active pure-public slot holding it becomes non-negative, and when vn = x - k (k > 0) every non-negative fixnum
// holding x gets lower bound k (x < 2^60, so x - k cannot wrap and x - k >= 0 means x >= k).
func xcbSgnRefine(st any, sp any, vn any) any {
	o := alGet(alAt(st, 3), alCat("o", alStr(vn)))
	st1 := xcbVnMap(
		st,
		sp,
		vn,
		func(v any) any {
			return xctWithNn(v)
		},
	)
	if (pairp(o) && (alTail(o) < 0)) {
		return xcbVnMap(
			st1,
			sp,
			alHead(o),
			func(v any) any {
				if (alTruthy(xctNn(v)) &&
					alTruthy(xctFx(v)) &&
					((xctLb(v) == nil) || (xctLb(v) < alWrap((0 - alTail(o)))))) {
					return alPut(v, 11, alWrap((0 - alTail(o))))
				} else {
					return v
				}
			},
		)
	} else {
		return st1
	}
}

// Apply f to every scalar register and active block-local aligned pure-public-scalar stack slot holding value number vn.
func xcbVnMap(st any, sp any, vn any, f any) any {
	if (vn == nil) {
		return st
	} else {
		return xavListFold(
			func(acc any, k any) any {
				if (numberp(k) && alEqual(alGet(alAt(acc, 3), k), vn)) {
					v := xcbReg(acc, k)
					if ((!(xctRs(v) == nil)) || (!(xctSo(v) == nil))) {
						return acc
					} else {
						return xcbSetVn(acc, k, f(v), vn)
					}
				} else if (stringp(k) && alTruthy(xavStrStartsWithP(k, "sv"))) {
					e := alGet(alAt(acc, 3), k)
					if (pairp(e) &&
						alEqual(alTail(e), vn) &&
						numberp(alHead(e)) &&
						alTruthy(xcbActiveSlotP(sp, alHead(e)))) {
						v := xcbSlot(acc, sp, alHead(e))
						if (alTruthy(xctS(v)) || (!(xctRs(v) == nil)) || (!(xctSo(v) == nil))) {
							return acc
						} else {
							return xcbSetSlotVn(acc, sp, alHead(e), f(v), vn)
						}
					} else {
						return acc
					}
				} else {
					return acc
				}
			},
			st,
			mapKeys(alAt(st, 3)),
		)
	}
}

// Constant shifts (shl/shr/sar ri) with the block-local (sar (shl x 3) 3) == x identity.
func xcbStepShiftK(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := nth(0, ins)
	d := nth(1, ins)
	k0 := nth(2, ins)
	if ((!(xavListLen(ins) == 3)) ||
		(!alTruthy(xavRegOkP(d))) ||
		(!alTruthy(fixnump(k0))) ||
		(k0 < 0) ||
		(k0 > 63)) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid register or shift immediate out of 0..63 (fail closed)"),
		), st, 3, nil
	} else {
		k := (k0 & 63)
		a := xcbReg(st, d)
		vn := xcbVn(st, d)
		r := func() any {
			if (op == 34) {
				return xctShlK(a, k)
			} else if (op == 35) {
				return xctShrK(a, k, nil)
			} else {
				return xctShrK(a, k, true)
			}
		}()
		orig := func() any { if ((op == 36) && (k == 3) && (!(vn == nil))) { return alGet(alAt(st, 3), alCat("h", alStr(vn))) }; return nil }()
		nvn := func() any { if (orig == nil) { return xcbFresh(idx) }; return orig }()
		st1 := xcbSetVn(st, d, r, nvn)
		st2 := func() any { if ((op == 34) && (k == 3) && alTruthy(xctFx(a)) && (!(vn == nil))) { return xcbSetSh3(st1, nvn, vn) }; return st1 }()
		return c, func() any {
			if (k == 0) {
				return st2
			} else if (k > 1) {
				return xcbSetFlags(st2, alOr(alAt(xcbFlags(st), 0), func() any { return xctS(a) }), nil)
			} else {
				return xcbSetFlags(st2, xctS(a), xcbArithSrc(r))
			}
		}(), 0, nil
	}
}

// Variable shifts by cl: a secret count is a sink; enforces exact arity and GPR 0..15.
func xcbStepShiftCl(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	if (!((xavListLen(ins) == 2) && alTruthy(xavRegOkP(nth(1, ins))))) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in variable shift (fail closed)")), st, 3, nil
	} else {
		d := nth(1, ins)
		a := xcbReg(st, d)
		cnt := xcbReg(st, 1)
		c1 := func() any { if alTruthy(xctS(cnt)) { return xctViol(c, alCat(xcbWhere(c, idx), ": secret variable shift count in cl")) }; return c }()
		r0 := xctData([]any{a, cnt})
		r := func() any { if ((nth(0, ins) == 67) && alTruthy(xctFx(a))) { return alPut(r0, 4, true) }; return r0 }()
		return c1, xcbSetFlags(xcbSet(st, d, r), alOr(alAt(xcbFlags(st), 0), func() any { return xctS(r) }), nil), 0, nil
	}
}

// cmp/test (rr and ri): flags only; enforces exact arity and x86-64 register/imm32 encodability.
func xcbStepCmp(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	ri := ((op == 10) || (op == 13))
	cmpP := ((op == 10) || (op == 22))
	r1 := nth(1, ins)
	s2 := nth(2, ins)
	if (!(xavListLen(ins) == 3)) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed cmp/test operand arity (fail closed)")), st, 3, nil)
	} else if (!alTruthy(xavRegOkP(r1))) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in cmp/test (fail closed)")), st, 3, nil)
	} else if (alTruthy(ri) && (!alTruthy(xavI32OkP(s2)))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": cmp/test immediate out of x86-64 i32 range (fail closed)"),
		), st, 3, nil)
	} else if ((!alTruthy(ri)) && (!alTruthy(xavRegOkP(s2)))) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid second register in cmp/test (fail closed)")), st, 3, nil)
	} else {
		a := xcbReg(st, r1)
		b := func() any { if alTruthy(ri) { return xctConst(s2) }; return xcbReg(st, s2) }()
		va0 := xcbVn(st, r1)
		vb := func() any { if alTruthy(ri) { return nil }; return xcbVn(st, s2) }()
		same := (((!alTruthy(ri)) && (r1 == s2)) || ((!(va0 == nil)) && alEqual(va0, vb)))
		s := alOr(xctS(a), func() any { return xctS(b) })
		va := func() any { if (alTruthy(cmpP) && (va0 == nil)) { return xcbFresh(idx) }; return va0 }()
		st1 := func() any { if (alTruthy(cmpP) && (va0 == nil)) { return xcbSetVn(st, r1, a, va) }; return st }()
		if alTruthy(cmpP) {
			return alValues(c, xcbSetFlagsXk(st1, s, xcbCmpSrc(a, b, same), alCons(va, xcbBnd(b)), xcbSmallK(b)), 0, nil)
		} else if ((op == 28) && (r1 == s2) && (!(va0 == nil))) {
			return alValues(c, xcbSetFlagsX(st, s, xcbLogicSrc(a), alCons(va0, "sgn")), 0, nil)
		} else {
			return alValues(c, xcbSetFlags(
				st,
				s,
				xcbLogicSrc(func() any { if alTruthy(same) { return a }; return xctAnd(a, b) }()),
			), 0, nil)
		}
	}
}

// Flag consumers that are constant time: adc/sbb (carry into dst), cmovcc (select), setcc (byte from flags). adc/sbb
// and setcc keep their operands' region sets (xct-mem-rs); enforces exact arity, GPR 0..15 and canonical cc strings.
func xcbStepFlagUse(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	fl := xcbFlags(st)
	fs := alAt(fl, 0)
	if ((op == 29) || (op == 30)) {
		if (!((al == 3) && alTruthy(xavRegOkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in adc/sbb (fail closed)")), st, 3, nil)
		} else {
			d := nth(1, ins)
			same := (d == nth(2, ins))
			s := alOr(
				fs,
				func() any {
					return alAnd(
						(!(alTruthy(same) && (op == 30))),
						func() any {
							return alOr(xctS(xcbReg(st, d)), func() any { return xctS(xcbReg(st, nth(2, ins))) })
						},
					)
				},
			)
			rs := func() any { if (alTruthy(same) && (op == 30)) { return nil }; return xctRsUnion(xctMemRs(xcbReg(st, d)), xctMemRs(xcbReg(st, nth(2, ins)))) }()
			return alValues(c, xcbSetFlags(xcbSet(st, d, xctMk(s, 0, 0, nil, nil, rs, nil)), s, nil), 0, nil)
		}
	} else if (op == 76) {
		if (!((al == 4) &&
			alTruthy(xcbCcOkP(nth(1, ins))) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			alTruthy(xavRegOkP(nth(3, ins))))) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": invalid condition code or register in cmovcc (fail closed)"),
			), st, 3, nil)
		} else {
			d := nth(2, ins)
			dec := xcbDecide(nth(1, ins), alAt(fl, 1))
			a := xcbReg(st, d)
			b := xcbReg(st, nth(3, ins))
			return alValues(c, func() any {
				if (dec == 1) {
					return xcbSet(st, d, b)
				} else if (dec == 0) {
					return st
				} else {
					j := xctJoin(a, b)
					return xcbSet(st, d, xctWithS(j, alOr(xctS(j), func() any { return fs })))
				}
			}(), 0, nil)
		}
	} else if (!((al == 3) && alTruthy(xcbCcOkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins))))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid condition code or register in setcc (fail closed)"),
		), st, 3, nil)
	} else {
		d := nth(2, ins)
		dec := xcbDecide(nth(1, ins), alAt(fl, 1))
		old := xcbReg(st, d)
		bit := func() any { if (dec < 0) { return xctMk(fs, 0, 0, nil, nil, nil, nil) }; return xctConst(dec) }()
		vn := xcbFresh(idx)
		st1 := xcbSetVn(
			st,
			d,
			xctMk(
				alOr(xctS(old), func() any { return xctS(bit) }),
				(xctKz(old) & 65280),
				(xctKo(old) & 65280),
				nil,
				nil,
				xctMemRs(old),
				nil,
			),
			vn,
		)
		return alValues(c, []any{
			alAt(st1, 0),
			alAt(st1, 1),
			alAt(st1, 2),
			alPut(alAt(st1, 3), alCat("lb", alStr(d)), alCons(vn, bit)),
		}, 0, nil)
	}
}

// mov/lea/movzx/movsx register forms. Enforces exact arity, GPR 0..15, immediate bounds and op 145 width 8/16/32.
// A sign extension keeps its source's region set (xct-mem-rs), so a pointer reassembled from halves reaches its regions.
func xcbStepMov(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	if (op == 1) {
		if (!((al == 3) && alTruthy(xavRegOkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in mov (fail closed)")), st, 3, nil)
		} else if ((nth(2, ins) == 12) && alTruthy(xctHpRegP(xcbReg(st, 12)))) {
			c2, st2 := xcbHpCopy(c, st, nth(1, ins), 12, idx)
			return alValues(c2, st2, 0, nil)
		} else {
			d := nth(1, ins)
			s := nth(2, ins)
			v := xcbReg(st, s)
			vn0 := xcbVn(st, s)
			mint := alAnd(
				(vn0 == nil),
				func() any {
					return alAnd(
						(!(d == s)),
						func() any {
							return alAnd(
								(!(d == 4)),
								func() any {
									return alAnd(
										(!(s == 4)),
										func() any {
											return alAnd(
												(!alTruthy(xctHpRegP(v))),
												func() any {
													return alAnd((!alTruthy(xctS(v))), func() any { return xctScalarP(v) })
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
			vn := func() any { if alTruthy(mint) { return xcbFresh(idx) }; return vn0 }()
			st0 := func() any { if alTruthy(mint) { return xcbSetVn(st, s, v, vn) }; return st }()
			return alValues(c, xcbSetVn(st0, d, v, vn), 0, nil)
		}
	} else if (op == 4) {
		if (!((al == 3) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			numberp(nth(2, ins)) &&
			(!(f64p(nth(2, ins)))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register or immediate in mov-imm (fail closed)")), st, 3, nil)
		} else {
			return alValues(c, xcbSetVn(st, nth(1, ins), xctConst(nth(2, ins)), xcbFresh(idx)), 0, nil)
		}
	} else if (op == 56) {
		if (!((al == 3) && alTruthy(xavRegOkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in mov32 (fail closed)")), st, 3, nil)
		} else {
			return alValues(c, xcbSet(st, nth(1, ins), xctZext(xcbReg(st, nth(2, ins)), 32)), 0, nil)
		}
	} else if (op == 163) {
		if (!((al == 3) && alTruthy(xavRegOkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in xor32 (fail closed)")), st, 3, nil)
		} else {
			return alValues(c, xcbSetFlags(
				xcbSet(
					st,
					nth(1, ins),
					func() any { if (nth(1, ins) == nth(2, ins)) { return xctConst(0) }; return xctZext(xctXor(xcbReg(st, nth(1, ins)), xcbReg(st, nth(2, ins))), 32) }(),
				),
				alAnd(
					(!(nth(1, ins) == nth(2, ins))),
					func() any {
						return alOr(xctS(xcbReg(st, nth(1, ins))), func() any { return xctS(xcbReg(st, nth(2, ins))) })
					},
				),
				nil,
			), 0, nil)
		}
	} else if (op == 14) {
		d := nth(1, ins)
		b := nth(2, ins)
		disp := nth(3, ins)
		if ((!(al == 4)) || (!alTruthy(xavRegOkP(d))) || (!alTruthy(xavRegOkP(b)))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in lea (fail closed)")), st, 3, nil)
		} else if (!alTruthy(xavI32OkP(disp))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": lea displacement out of x86-64 i32 range (fail closed)")), st, 3, nil)
		} else {
			a := xcbReg(st, b)
			c2, alv := func() any { if (d == 4) { return alValues(c, nil) }; return xcbTryAllocaMat(c, a, disp) }()
			if (!(alv == nil)) {
				return alValues(c2, xcbSetVn(st, d, alv, xcbFresh(idx)), 0, nil)
			} else {
				r := xcbSoImm(xcbImmAdd(a, disp), a, disp)
				if ((d == 4) && (!(xctSo(a) == nil)) && (xctSo(r) == nil)) {
					return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": rsp lea offset overflow (fail closed)")), st, 3, nil)
				} else {
					return alValues(c, xcbOffVn(xcbSetVn(st, d, r, xcbFresh(idx)), xcbVn(st, b), disp, idx), 0, nil)
				}
			}
		}
	} else if (op == 148) {
		d := nth(1, ins)
		b := nth(2, ins)
		ix := nth(3, ins)
		sc := nth(4, ins)
		disp := nth(5, ins)
		if ((!(al == 6)) ||
			(!alTruthy(xavRegOkP(d))) ||
			(!alTruthy(xavRegOkP(b))) ||
			(!alTruthy(xavRegOkP(ix)))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in indexed lea (fail closed)")), st, 3, nil)
		} else if (ix == 4) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": rsp cannot be an x86-64 SIB index in lea (fail closed)")), st, 3, nil)
		} else if (!(alTruthy(fixnump(sc)) && (sc >= 0) && (sc <= 3))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid SIB scale in indexed lea (fail closed)")), st, 3, nil)
		} else if (!alTruthy(xavI32OkP(disp))) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": indexed lea displacement out of x86-64 i32 range (fail closed)"),
			), st, 3, nil)
		} else {
			bv := xcbReg(st, b)
			ixr0 := xcbReg(st, ix)
			ixr := func() any { if (alTruthy(xcbIdxNnP(st, ix)) && alTruthy(xctScalarP(ixr0))) { return xctWithNn(ixr0) }; return ixr0 }()
			ixv := xctShlK(ixr, sc)
			dv := xctConst(disp)
			s1 := xctAddsub(bv, ixv, nil)
			sum := xctAddsub(s1, dv, nil)
			rspOvf := alAnd(
				(d == 4),
				func() any {
					return alAnd(
						(xctSo(sum) == nil),
						func() any {
							return alAnd(
								xctKnownP(dv),
								func() any {
									return alOr(
										alAnd((!(xctSo(bv) == nil)), func() any { return xctKnownP(ixv) }),
										func() any {
											return alAnd((!(xctSo(ixv) == nil)), func() any { return xctKnownP(bv) })
										},
									)
								},
							)
						},
					)
				},
			)
			if alTruthy(rspOvf) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": rsp lea offset overflow (fail closed)")), st, 3, nil)
			} else {
				return alValues(c, xcbSet(st, d, xctWithRs(sum, xctRsUnion(xctRs(bv), xctRs(sum)), xctSo(sum))), 0, nil)
			}
		}
	} else if (op == 141) {
		if (!((al == 2) && alTruthy(xavRegOkP(nth(1, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in movzx8 (fail closed)")), st, 3, nil)
		} else {
			return alValues(c, xcbSet(st, nth(1, ins), xcbMovzx8(st, nth(1, ins))), 0, nil)
		}
	} else if (op == 145) {
		w := nth(1, ins)
		if (!((al == 4) &&
			alTruthy(fixnump(w)) &&
			((w == 8) || (w == 16) || (w == 32)) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			alTruthy(xavRegOkP(nth(3, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid width or register in movsx (fail closed)")), st, 3, nil)
		} else {
			a := xcbReg(st, nth(3, ins))
			return alValues(c, xcbSet(st, nth(2, ins), xctMk(xctS(a), 0, 0, nil, (w <= 32), xctMemRs(a), nil)), 0, nil)
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": unmodeled mov MIR opcode ", alStr(op), " (fail closed)")), st, 3, nil)
	}
}

// Copy of the pinned heap pointer hp into register d (x86-64 r12, AArch64 x27): (values c st). A copy of a fresh hp
// starts a field-tracked bump object (xct-hp-copy) and leaves hp stale, recording hp's value number under "hpc" for
// the bump that moves hp past the object (xcb-hp-fresh-norm); a copy of a stale hp is a plain untracked pointer into
// "hp", since a second copy of one value would otherwise become a second object over the same words. The copy's own
// value number is never recorded: anything derived from it lies in its own region, so it is never an hp value.
func xcbHpCopy(c XaiCfgMap, st any, d int64, hp int64, idx int64) (any, any) {
	v := xcbReg(st, hp)
	vn := xcbVn(st, hp)
	if (!alTruthy(xctHpFreshP(v))) {
		return c, xcbSetVn(st, d, xctWithPo(v, nil), vn)
	} else {
		c2, av := xctHpCopy(c, idx)
		st1 := xcbSetVn(xcbSetVn(st, d, av, xcbFresh(idx)), hp, xctWithPo(v, nil), vn)
		return c2, []any{alAt(st1, 0), alAt(st1, 1), alAt(st1, 2), alPut(alAt(st1, 3), "hpc", vn)}
	}
}

// Freshness of the pinned heap pointer after step `ins` at idx from st0 to st (nil when control left): a new hp value
// h + k (k > 0, an "o" value-number record) of the copied value "hpc" or of the previous fresh value is fresh again
// and retires "hpc", as every earlier object lies below it; any other new hp value is stale, so no later copy of it is
// field-tracked. A direct call keeps the callee's exit value, whose own steps were judged the same way; an hp value
// left without a value number (a call clears the block-local map) gets "c<idx>", so a later bump is still recognized.
func xcbHpFreshNorm(c XaiCfgMap, st0 any, st any, ins any, idx int64) any {
	a64P := alEqual(alGet(c, "arch"), "a64")
	hp := func() any { if alTruthy(a64P) { return 27 }; return 12 }()
	v0 := alGet(alAt(st0, 0), hp)
	v := func() any { if (st == nil) { return nil }; return alGet(alAt(st, 0), hp) }()
	if ((v == nil) || (!alTruthy(xctHpRegP(v)))) {
		return st
	} else if alTruthy(func() any { if alTruthy(a64P) { return alEq(alHead(ins), alSym("bl")) }; return alEqual(alHead(ins), 9) }()) {
		st2 := xcbSetVn(st, hp, v, alCat("c", alStr(idx)))
		return []any{alAt(st2, 0), alAt(st2, 1), alAt(st2, 2), alDel(alAt(st2, 3), "hpc")}
	} else if alEq(v, v0) {
		if (xcbVn(st, hp) == nil) {
			return xcbSetVn(st, hp, v, alCat("c", alStr(idx)))
		} else {
			return st
		}
	} else {
		vn := xcbVn(st, hp)
		o := func() any { if (vn == nil) { return nil }; return alGet(alAt(st, 3), alCat("o", alStr(vn))) }()
		src := func() any { if (pairp(o) && (alTail(o) > 0)) { return alHead(o) }; return nil }()
		fresh := alAnd(
			(!(src == nil)),
			func() any {
				return alOr(
					alEqual(src, alGet(alAt(st, 3), "hpc")),
					func() any {
						return alAnd(
							(!(v0 == nil)),
							func() any {
								return alAnd(xctHpFreshP(v0), func() any { return alEqual(src, xcbVn(st0, hp)) })
							},
						)
					},
				)
			},
		)
		st2 := xcbSetVn(
			st,
			hp,
			xctWithPo(v, func() any { if alTruthy(fresh) { return 0 }; return nil }()),
			func() any { if (vn == nil) { return alCat("c", alStr(idx)) }; return vn }(),
		)
		if alTruthy(fresh) {
			return []any{alAt(st2, 0), alAt(st2, 1), alAt(st2, 2), alDel(alAt(st2, 3), "hpc")}
		} else {
			return st2
		}
	}
}

// movzx r32, r8 of register d: when the low byte is still the setcc result recorded for d's current value number,
// the result is exactly that 0/1 bit (the stale upper bits and their taint are discarded), else a zero extension.
func xcbMovzx8(st any, d int64) any {
	e := alGet(alAt(st, 3), alCat("lb", alStr(d)))
	if (pairp(e) && (!(xcbVn(st, d) == nil)) && alEqual(alHead(e), xcbVn(st, d))) {
		return xctZext(alTail(e), 1)
	} else {
		return xctZext(xcbReg(st, d), 8)
	}
}

// Unary and multiply/divide forms: neg, not, mul, imul, div, idiv, div-r32, cqo, popcnt/bsf/bsr, ror32, bswap32, imul-rri.
// neg and not keep their operand's region set; enforces exact arity and GPR 0..15 fail closed.
func xcbStepUnary(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	if (op == 52) {
		if (!(al == 1)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed cqo arity (fail closed)")), st, 3, nil)
		} else {
			return alValues(c, xcbSet(st, 2, xctMk(xctS(xcbReg(st, 0)), 0, 0, nil, true, nil, nil)), 0, nil)
		}
	} else if ((op == 61) ||
		(op == 62) ||
		(op == 63) ||
		(op == 64) ||
		(op == 65) ||
		(op == 66) ||
		(op == 238)) {
		if (!((al == 2) && alTruthy(xavRegOkP(nth(1, ins))))) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": invalid register in unary/mul/div op ", alStr(op), " (fail closed)"),
			), st, 3, nil)
		} else if (op == 62) {
			return alValues(c, xcbSet(st, nth(1, ins), xctNot(xcbReg(st, nth(1, ins)))), 0, nil)
		} else if (op == 61) {
			a := xcbReg(st, nth(1, ins))
			return alValues(c, xcbSetFlags(
				xcbSet(st, nth(1, ins), xctMk(xctS(a), xctLomask(xctTz(a, 0)), 0, nil, nil, xctMemRs(a), nil)),
				xctS(a),
				nil,
			), 0, nil)
		} else if ((op == 63) || (op == 64)) {
			a := xcbReg(st, 0)
			b := xcbReg(st, nth(1, ins))
			lo := xctMul(a, b)
			hi := xctData([]any{a, b})
			return alValues(c, xcbSetFlags(
				xcbSet(xcbSet(st, 0, lo), 2, hi),
				alOr(alAt(xcbFlags(st), 0), func() any { return xctS(hi) }),
				nil,
			), 0, nil)
		} else {
			avs := []any{xcbReg(st, 0), xcbReg(st, 2), xcbReg(st, nth(1, ins))}
			r0 := xctData(avs)
			r := func() any { if (op == 238) { return xctZext(r0, 32) }; return r0 }()
			nm := func() any {
				if (op == 65) {
					return "div"
				} else if (op == 66) {
					return "idiv"
				} else {
					return "div-r32"
				}
			}()
			c1 := func() any { if alTruthy(xctS(r)) { return xctViol(c, alCat(xcbWhere(c, idx), ": secret operand to variable-latency ", nm)) }; return c }()
			return alValues(c1, xcbSetFlags(
				xcbSet(xcbSet(st, 0, r), 2, r),
				alOr(alAt(xcbFlags(st), 0), func() any { return xctS(r) }),
				nil,
			), 0, nil)
		}
	} else if (op == 77) {
		d := nth(1, ins)
		s := nth(2, ins)
		imm := nth(3, ins)
		if ((!(al == 4)) ||
			(!alTruthy(xavRegOkP(d))) ||
			(!alTruthy(xavRegOkP(s))) ||
			(!alTruthy(xavI32OkP(imm)))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": imul-rri operand out of x86-64 i32 range (fail closed)")), st, 3, nil)
		} else {
			a := xcbReg(st, s)
			noOvf := alAnd(xctFx(a), func() any { return ((imm >= 0) && (imm <= 8)) })
			res := func() any { if (imm == 8) { return xctShlK(a, 3) }; return xctMul(a, xctConst(imm)) }()
			return alValues(c, xcbSetFlags(
				xcbSet(st, d, res),
				alOr(alAt(xcbFlags(st), 0), func() any { return xctS(a) }),
				func() any {
					if alTruthy(noOvf) {
						return []any{"no-ovf"}
					} else if (!alTruthy(xctS(a))) {
						return []any{"pub-o"}
					} else {
						return nil
					}
				}(),
			), 0, nil)
		}
	} else if ((op == 69) || (op == 78) || (op == 189) || (op == 139)) {
		if (!((al == 3) && alTruthy(xavRegOkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins))))) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": invalid register in bit-scan/popcnt op ", alStr(op), " (fail closed)"),
			), st, 3, nil)
		} else {
			a := xcbReg(st, nth(2, ins))
			if (op == 69) {
				return alValues(c, xcbSetFlags(
					xcbSet(st, nth(1, ins), xctMk(xctS(a), 65408, 0, true, true, nil, nil)),
					xctS(a),
					nil,
				), 0, nil)
			} else {
				old := xcbReg(st, nth(1, ins))
				r := func() any { if (xctKo(a) == 0) { return xctJoin(old, xctMk(xctS(a), 65408, 0, true, true, nil, nil)) }; return xctMk(xctS(a), 65408, 0, true, true, nil, nil) }()
				return alValues(c, xcbSetFlags(
					xcbSet(st, nth(1, ins), xctWithS(r, alOr(xctS(r), func() any { return xctS(a) }))),
					alOr(alAt(xcbFlags(st), 0), func() any { return xctS(a) }),
					nil,
				), 0, nil)
			}
		}
	} else {
		return xcbStepRot(c, st, ins, idx)
	}
}

// ror r32, imm (137) changes only CF/OF (nothing when the count is 0), bswap32 (138) and bswap64 (207) change no flags;
// only 32-bit zero-extending forms (137/138) are guaranteed to stay in signed 61-bit fixnum range (fx = t). The result
// keeps the operand's region set (xct-mem-rs): two bswap64 are the pointer again.
func xcbStepRot(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := nth(0, ins)
	al := xavListLen(ins)
	d := nth(1, ins)
	bsw := ((op == 138) || (op == 207))
	cnt := func() any { if alTruthy(bsw) { return 0 }; return nth(2, ins) }()
	if ((!(al == func() any { if alTruthy(bsw) { return 2 }; return 3 }())) ||
		(!alTruthy(xavRegOkP(d))) ||
		(!alTruthy(fixnump(cnt))) ||
		(cnt < 0) ||
		(cnt > 31)) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid register or rotate immediate out of 0..31 (fail closed)"),
		), st, 3, nil
	} else {
		a := xcbReg(st, d)
		st1 := xcbSet(st, d, xctMk(xctS(a), 0, 0, nil, (!(op == 207)), xctMemRs(a), nil))
		if (alTruthy(bsw) || ((cnt & 31) == 0)) {
			return c, st1, 0, nil
		} else {
			return c, xcbSetFlags(st1, alOr(alAt(xcbFlags(st), 0), func() any { return xctS(a) }), nil), 0, nil
		}
	}
}

// Memory load/store forms (64/32/16/8-bit, indexed, XMM/YMM) and push/pop; enforces exact arity and GPR/XMM separation.
func xcbStepMem(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	if ((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) {
		if (!(al == 4)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed GPR load arity (fail closed)")), st, 3, nil)
		} else {
			w := func() any {
				if (op == 2) {
					return 8
				} else if (op == 38) {
					return 1
				} else if ((op == 135) || (op == 261)) {
					return 4
				} else {
					return 2
				}
			}()
			return xcbLdGpr(c, st, idx, nth(1, ins), nth(2, ins), -1, nth(3, ins), w, ((op == 143) || (op == 261)))
		}
	} else if ((op == 40) ||
		(op == 246) ||
		(op == 42) ||
		(op == 247) ||
		(op == 44) ||
		(op == 187) ||
		(op == 120)) {
		if (!((al == 4) || (al == 5))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed indexed GPR load arity (fail closed)")), st, 3, nil)
		} else {
			sc := func() any {
				if ((op == 42) || (op == 120)) {
					return 4
				} else if (op == 44) {
					return 8
				} else {
					return 1
				}
			}()
			w := func() any {
				if (op == 40) {
					return 1
				} else if (op == 246) {
					return 2
				} else if ((op == 44) || (op == 187)) {
					return 8
				} else {
					return 4
				}
			}()
			return xcbLdGprSc(
				c,
				st,
				idx,
				nth(1, ins),
				nth(2, ins),
				nth(3, ins),
				sc,
				xcbIdxDisp(ins),
				w,
				(op == 120),
			)
		}
	} else if ((op == 196) || (op == 197)) {
		sc := nth(5, ins)
		if (!(al == 6)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed SSE SIB load arity (fail closed)")), st, 3, nil)
		} else if (!(alTruthy(fixnump(sc)) && (sc >= 0) && (sc <= 3))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid SIB scale in SSE load (fail closed)")), st, 3, nil)
		} else {
			return xcbLdXmmSc(
				c,
				st,
				idx,
				nth(1, ins),
				nth(2, ins),
				nth(3, ins),
				alWrap(alShl(1, sc)),
				nth(4, ins),
				func() any { if (op == 196) { return 8 }; return 4 }(),
				nil,
				nil,
			)
		}
	} else if (op == 210) {
		sc := nth(5, ins)
		kd := nth(6, ins)
		if (!(al == 7)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed vector SIB load arity (fail closed)")), st, 3, nil)
		} else if (!(alTruthy(fixnump(sc)) &&
			(sc >= 0) &&
			(sc <= 3) &&
			alTruthy(fixnump(kd)) &&
			(kd >= 0) &&
			(kd <= 3))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid SIB scale or kind in vector load (fail closed)")), st, 3, nil)
		} else {
			return xcbLdXmmSc(
				c,
				st,
				idx,
				nth(1, ins),
				nth(2, ins),
				nth(3, ins),
				alWrap(alShl(1, sc)),
				nth(4, ins),
				xavVsibWidth(ins),
				nil,
				(kd >= 2),
			)
		}
	} else if (op == 211) {
		sc := nth(5, ins)
		kd := nth(6, ins)
		if (!((al == 7) &&
			alTruthy(fixnump(sc)) &&
			(sc >= 0) &&
			(sc <= 3) &&
			alTruthy(fixnump(kd)) &&
			(kd >= 0) &&
			(kd <= 3))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid SIB scale or kind in vector store (fail closed)")), xcbDropSv(st), 3, nil)
		} else {
			return xcbStXmmSc(
				c,
				st,
				idx,
				nth(1, ins),
				nth(2, ins),
				alWrap(alShl(1, sc)),
				nth(4, ins),
				xavVsibWidth(ins),
				nth(3, ins),
			)
		}
	} else if alTruthy(xcbXmmLoadW(op)) {
		return xcbLdX(c, st, ins, idx)
	} else if (op == 3) {
		if (!(al == 4)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed GPR store arity (fail closed)")), xcbDropSv(st), 3, nil)
		} else {
			return xcbStReg(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins))
		}
	} else if ((op == 39) || (op == 136) || (op == 144)) {
		if (!(al == 4)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed GPR store arity (fail closed)")), xcbDropSv(st), 3, nil)
		} else {
			return xcbStGpr(
				c,
				st,
				idx,
				nth(1, ins),
				-1,
				nth(2, ins),
				func() any {
					if (op == 39) {
						return 1
					} else if (op == 136) {
						return 4
					} else {
						return 2
					}
				}(),
				nth(3, ins),
			)
		}
	} else if (op == 142) {
		if ((!(al == 4)) || (!(alTruthy(xavI32OkP(nth(3, ins)))))) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": mov-mi64 immediate out of x86-64 i32 range (fail closed)"),
			), st, 3, nil)
		} else {
			return xcbSt(c, st, idx, nth(1, ins), -1, nth(2, ins), 8, xctConst(nth(3, ins)))
		}
	} else if ((op == 41) || (op == 43) || (op == 248) || (op == 45) || (op == 188)) {
		if (!((al == 4) || (al == 5))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed indexed GPR store arity (fail closed)")), xcbDropSv(st), 3, nil)
		} else {
			sc := func() any {
				if (op == 43) {
					return 4
				} else if (op == 45) {
					return 8
				} else {
					return 1
				}
			}()
			w := func() any {
				if (op == 41) {
					return 1
				} else if ((op == 43) || (op == 248)) {
					return 4
				} else {
					return 8
				}
			}()
			return xcbStGprSc(c, st, idx, nth(1, ins), nth(2, ins), sc, xcbIdxDisp(ins), w, nth(3, ins))
		}
	} else if alTruthy(xcbXmmStoreW(op)) {
		if (!(al == 4)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed XMM/YMM store arity (fail closed)")), xcbDropSv(st), 3, nil)
		} else {
			return xcbStXmm(c, st, idx, nth(1, ins), -1, nth(2, ins), xcbXmmStoreW(op), nth(3, ins))
		}
	} else if (op == 190) {
		return xcbStepRmw(c, st, ins, idx)
	} else {
		return xcbStepStack(c, st, ins, idx)
	}
}

// `alu qword [base+idx+disp], src` (190): the loaded word combined with src by the ALU op (nth 5, only the
// add/sub/or/and/xor arms 23..27 of xcb-alu, else fail closed) is stored back; the flags take both operands' taint.
func xcbStepRmw(c XaiCfgMap, st any, ins any, idx int64) any {
	if (!(xavListLen(ins) == 6)) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed read-modify-write arity (fail closed)")), st, 3, nil)
	} else if (!(alTruthy(fixnump(nth(5, ins))) && (nth(5, ins) >= 23) && (nth(5, ins) <= 27))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": read-modify-write ALU field outside add/sub/or/and/xor (fail closed)"),
		), st, 3, nil)
	} else if (!(alTruthy(xavRegOkP(nth(3, ins))))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid source register in read-modify-write (fail closed)"),
		), st, 3, nil)
	} else {
		c2, av := xcbLoad(c, st, nth(1, ins), nth(2, ins), nth(4, ins), 8, nil, idx)
		b := xcbReg(st, nth(3, ins))
		r, src := xcbAlu(nth(5, ins), av, b)
		c3, st3 := xcbStore(c2, st, nth(1, ins), nth(2, ins), nth(4, ins), 8, r, idx)
		return alValues(c3, xcbSetFlags(st3, alOr(xctS(av), func() any { return xctS(b) }), src), 0, nil)
	}
}

// Byte width of an XMM/YMM load opcode, or nil when op is not one.
func xcbXmmLoadW(op int64) any {
	if ((op == 81) || (op == 97) || (op == 134) || (op == 171)) {
		return 16
	} else if ((op == 106) || (op == 121) || (op == 127)) {
		return 32
	} else if ((op == 114) || (op == 126)) {
		return 4
	} else if ((op == 95) || (op == 111)) {
		return 8
	} else {
		return nil
	}
}

// True when XMM/YMM load opcode op is a VEX 256-bit load (writes full ymm; legacy non-VEX SSE loads preserve ymm[255:128]).
func xcbXmmLoadVex256P(op int64) bool {
	return ((op == 106) ||
		(op == 111) ||
		(op == 121) ||
		(op == 126) ||
		(op == 127) ||
		(op == 134) ||
		(op == 171))
}

// Byte width of an XMM/YMM store opcode, or nil when op is not one.
func xcbXmmStoreW(op int64) any {
	if (op == 96) {
		return 8
	} else if (op == 115) {
		return 4
	} else if ((op == 98) || (op == 151)) {
		return 16
	} else if ((op == 107) || (op == 122) || (op == 128)) {
		return 32
	} else {
		return nil
	}
}

// XMM/YMM load (dst xmm, base, disp) with its true width; vcvtps2pd from memory is a floating-point sink.
// Legacy non-VEX SSE loads (81, 95, 97, 114) preserve ymm[255:128]; VEX 256-bit loads overwrite both lanes.
func xcbLdX(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := nth(0, ins)
	if (!(xavListLen(ins) == 4)) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": malformed XMM/YMM load arity (fail closed)")), st, 3, nil
	} else {
		c2, st2, ctl, tgt := xcbLdXmmSc(
	c,
	st,
	idx,
	nth(1, ins),
	nth(2, ins),
	-1,
	1,
	nth(3, ins),
	xcbXmmLoadW(op),
	nil,
	xcbXmmLoadVex256P(op),
)
		if ((op == 134) && (!(ctl == 3)) && alTruthy(xctS(xcbReg(st2, alWrap((16 + nth(1, ins))))))) {
			return xctViol(c2, alCat(xcbWhere(c, idx), ": secret operand to floating-point MIR opcode 134")), st2, ctl, tgt
		} else {
			return c2, st2, ctl, tgt
		}
	}
}

// GPR load helper (scale 1): writes the loaded value into GPR dst (0..15).
func xcbLdGpr(c XaiCfgMap, st any, idx int64, dst any, b any, ix any, disp any, w int64, signedP bool) any {
	return xcbLdGprSc(c, st, idx, dst, b, ix, 1, disp, w, signedP)
}

// Bind `vn` (or an existing block-local VN) for an aligned 8-byte active stack-slot load into GPR `dst`, so
// subsequent `cmp dst, bound; jcc` refines BOTH `dst` and the spilled slot while keeping pair-load VNs distinct.
func xcbBindStackLdVn(c XaiCfgMap, st any, dst any, b any, ix any, disp any, w int64, av any, vn string) any {
	so := func() any { if ((w == 8) && (ix < 0)) { return xctSo(xcbReg(st, b)) }; return nil }()
	off := func() any { if (so == nil) { return nil }; return xcbFxAdd(so, disp) }()
	sp := func() any { if (off == nil) { return nil }; return xcbCurSp(c, st) }()
	if ((!(off == nil)) &&
		((off & 7) == 0) &&
		alTruthy(xcbActiveSlotP(sp, off)) &&
		(!alTruthy(xctS(av))) &&
		(xctRs(av) == nil) &&
		(xctSo(av) == nil)) {
		ex := alGet(alAt(st, 3), alCat("sv", alStr(off)))
		if (pairp(ex) && (!(alTail(ex) == nil))) {
			return xcbSetVn(st, dst, av, alTail(ex))
		} else {
			return xcbSetVn(xcbSetSlotVn(st, sp, off, av, vn), dst, av, vn)
		}
	} else {
		return xcbSetVn(st, dst, av, vn)
	}
}

// Scaled GPR load helper: writes the loaded value from [b + ix*sc + disp] into GPR dst (0..15).
// Marks jump-table target provenance when loading an 8-byte in-range entry with disp 0 from an audited xjtbl base.
func xcbLdGprSc(c XaiCfgMap, st any, idx int64, dst any, b any, ix any, sc int64, disp any, w int64, signedP bool) (any, any, any, any) {
	if (!alTruthy(xavRegOkP(dst))) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": invalid destination GPR register in load (fail closed)")), st, 3, nil
	} else {
		jtlbl := func() any {
			if ((sc == 8) &&
				(w == 8) &&
				(!alTruthy(signedP)) &&
				(ix >= 0) &&
				alEqual(disp, 0) &&
				alTruthy(xavRegOkP(b)) &&
				alTruthy(xavRegOkP(ix))) {
				return xcbJtblLoadLbl(c, st, b, ix)
			} else {
				return nil
			}
		}()
		c2, av := xcbLoadSc(c, st, b, ix, sc, disp, w, signedP, idx)
		st1 := xcbBindStackLdVn(c2, st, dst, b, ix, disp, w, av, xcbFresh(idx))
		return c2, func() any { if (jtlbl == nil) { return st1 }; return xcbMarkJtt(st1, dst, jtlbl) }(), 0, nil
	}
}

// Scaled XMM/YMM load helper: writes into regs[16+xdst] (xdst in 0..15); updates yh[xdst] on VEX.256 or preserves it on legacy SSE.
func xcbLdXmmSc(c XaiCfgMap, st any, idx int64, xdst any, b any, ix any, sc int64, disp any, w int64, signedP bool, vex256P bool) (any, any, any, any) {
	if (!alTruthy(xavRegOkP(xdst))) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": invalid destination XMM register in load (fail closed)")), st, 3, nil
	} else {
		c2, av := xcbLoadSc(c, st, b, ix, sc, disp, w, signedP, idx)
		st1 := xcbSetVn(st, alWrap((16 + xdst)), av, xcbFresh(idx))
		return c2, func() any { if alTruthy(vex256P) { return xcbSetYh(st1, xdst, av) }; return st1 }(), 0, nil
	}
}

// Store helper (scale 1).
func xcbSt(c XaiCfgMap, st any, idx int64, b any, ix any, disp any, w int64, v any) any {
	return xcbStSc(c, st, idx, b, ix, 1, disp, w, v)
}

// Scaled store helper writing v to [b + ix*sc + disp].
func xcbStSc(c XaiCfgMap, st any, idx int64, b any, ix any, sc int64, disp any, w int64, v any) (any, any, any, any) {
	c2, st2 := xcbStoreSc(c, st, b, ix, sc, disp, w, v, idx)
	return c2, st2, 0, nil
}

// GPR store helper (scale 1) validating the source register index before reading it.
func xcbStGpr(c XaiCfgMap, st any, idx int64, b any, ix any, disp any, w int64, src any) any {
	return xcbStGprSc(c, st, idx, b, ix, 1, disp, w, src)
}

// Scaled GPR store helper validating the source register index before reading it.
func xcbStGprSc(c XaiCfgMap, st any, idx int64, b any, ix any, sc int64, disp any, w int64, src any) (any, any, any, any) {
	if (!alTruthy(xavRegOkP(src))) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": invalid source register in store (fail closed)")), xcbDropSv(st), 3, nil
	} else {
		return xcbStSc(c, st, idx, b, ix, sc, disp, w, xcbReg(st, src))
	}
}

// XMM/YMM store helper (scale 1) validating the source vector register index before reading it.
func xcbStXmm(c XaiCfgMap, st any, idx int64, b any, ix any, disp any, w int64, xsrc any) any {
	return xcbStXmmSc(c, st, idx, b, ix, 1, disp, w, xsrc)
}

// Scaled XMM/YMM store helper validating the source vector register index; 32-byte stores read full ymm (low + upper 128).
func xcbStXmmSc(c XaiCfgMap, st any, idx int64, b any, ix any, sc int64, disp any, w int64, xsrc any) (any, any, any, any) {
	if (!alTruthy(xavRegOkP(xsrc))) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": invalid source XMM register in store (fail closed)")), xcbDropSv(st), 3, nil
	} else {
		return xcbStSc(
			c,
			st,
			idx,
			b,
			ix,
			sc,
			disp,
			w,
			func() any { if (w > 16) { return xcbYmm(st, xsrc) }; return xcbReg(st, alWrap((16 + xsrc))) }(),
		)
	}
}

// Aligned 64-bit GPR store helper (`op 3`): forwards src's block-local value number (minting one if absent) only
// when storing a pure public scalar to an active aligned private stack slot via a public base register.
func xcbStReg(c XaiCfgMap, st any, idx int64, b any, disp any, src any) (any, any, any, any) {
	if ((!alTruthy(xavRegOkP(src))) || (!alTruthy(xavRegOkP(b))) || (!alTruthy(xavI32OkP(disp)))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid register or memory displacement out of x86-64 i32 range (fail closed)"),
		), xcbDropSv(st), 3, nil
	} else {
		v := xcbReg(st, src)
		bv := xcbReg(st, b)
		so := xctSo(bv)
		sp := xcbSp(st)
		off := func() any { if (so == nil) { return nil }; return xcbFxAdd(so, disp) }()
		canVn := alAnd(
			(!(off == nil)),
			func() any {
				return alAnd(
					(!alTruthy(xctS(bv))),
					func() any {
						return alAnd(
							xcbActiveSlotP(sp, off),
							func() any {
								return ((!alTruthy(xctS(v))) && (xctRs(v) == nil) && (xctSo(v) == nil) && (src >= 0) && (src < 16))
							},
						)
					},
				)
			},
		)
		vn0 := func() any { if alTruthy(canVn) { return xcbVn(st, src) }; return nil }()
		vn := func() any { if (alTruthy(canVn) && (vn0 == nil)) { return xcbFresh(idx) }; return vn0 }()
		st0 := func() any { if (alTruthy(canVn) && (vn0 == nil)) { return xcbSetVn(st, src, v, vn) }; return st }()
		c2, st2 := xcbStoreVn(c, st0, b, -1, disp, 8, v, vn, idx)
		return c2, st2, 0, nil
	}
}

// push/pop/push-imm (pushes validate caller-frame and 61-bit offset bounds; pops validate offset bounds and drop released slots).
func xcbStepStack(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	sp := xcbSp(st)
	if (sp == nil) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": untracked stack pointer (fail closed)")), st, 3, nil)
	} else if ((op == 18) || (op == 20)) {
		if (!(al == 2)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed push arity (fail closed)")), st, 3, nil)
		} else if ((op == 18) && (!(alTruthy(xavRegOkP(nth(1, ins)))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in push (fail closed)")), st, 3, nil)
		} else if ((op == 20) && (!(alTruthy(xavI32OkP(nth(1, ins)))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": push immediate out of x86-64 i32 range (fail closed)")), st, 3, nil)
		} else {
			nsp := xcbFxSub(sp, 8)
			if (nsp == nil) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": push stack offset underflow (fail closed)")), st, 3, nil)
			} else {
				v := func() any { if (op == 18) { return xcbReg(st, nth(1, ins)) }; return xctConst(nth(1, ins)) }()
				st1 := xcbSetSp(st, nsp)
				serr := xcbAllocaSpillErr(c, nsp, 8)
				if (sp > 0) {
					return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": store into the caller frame (unmodeled, fail closed)")), xcbDropSv(st1), 0, nil)
				} else if (!(serr == nil)) {
					return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": ", serr)), xcbDropSv(st1), 0, nil)
				} else {
					return alValues(c, xcbStackStore(st1, nsp, nsp, 8, v), 0, nil)
				}
			}
		}
	} else if (op == 19) {
		r := nth(1, ins)
		if ((!(al == 2)) || (!alTruthy(xavRegOkP(r)))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid register in pop (fail closed)")), st, 3, nil)
		} else if (r == 4) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": pop rsp (unmodeled, fail closed)")), st, 3, nil)
		} else {
			nsp := xcbFxAdd(sp, 8)
			if (nsp == nil) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": pop stack offset overflow (fail closed)")), st, 3, nil)
			} else {
				v := xcbSlot(st, sp, sp)
				serr := xcbAllocaSpillErr(c, sp, 8)
				if (!(serr == nil)) {
					return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": ", serr)), xcbKillBelowSp(xcbSet(xcbSetSp(st, nsp), r, xctTop()), nsp), 0, nil)
				} else {
					return alValues(c, xcbKillBelowSp(xcbSet(xcbSetSp(st, nsp), r, v), nsp), 0, nil)
				}
			}
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": unmodeled MIR opcode ", alStr(op), " (fail closed)")), st, 3, nil)
	}
}

// Pseudo-register key under which a path tracks the last value it stored into thread-context word off: the
// multi-value count and marker (216, 224) and the GC-scanned value slots (multi-value roots, extra arguments), or nil.
// The key travels with the register map into callees (which read their extra arguments through it) and back with
// their exit state (multi-value results), is rebased like any frame address, joins to top when paths disagree on
// whether they wrote it, and is dropped at every runtime helper call.
func xcbTcKey(off int64) any {
	if ((off == 216) || (off == 224) || alTruthy(xctTcValSlotP(off))) {
		return alCat("tc", alStr(off))
	} else {
		return nil
	}
}

// Record a w=8 store of v to thread-context word off in the path-tracked pseudo registers.
func xcbTcPathStore(st any, off int64, v any) any {
	k := xcbTcKey(off)
	if (k == nil) {
		return st
	} else {
		return []any{alPut(alAt(st, 0), k, v), alAt(st, 1), alAt(st, 2), alAt(st, 3)}
	}
}

// Join a w-byte store of v at exact thread-context byte offset off into the flow-insensitive "gs" map. An aligned
// 8-byte store joins v into its slot; any other store rewrites a slot only in part or with another lane's bytes, so
// it joins just v's taint and region set (xct-span-rs) into every overlapped slot, never bits a reload would misread.
func xcbTcGsStore(c XaiCfgMap, off int64, w int64, v any) XaiCfgMap {
	d := func() any { if (((off & 7) == 0) && (w == 8)) { return v }; return xctMk(xctS(v), 0, 0, nil, nil, xctSpanRs(xctMemRs(v), off), nil) }()
	return xavListFold(
		func(acc XaiCfgMap, s int64) XaiCfgMap {
			return alNarrow[XaiCfgMap](alPut(acc, "gs", alPut(alGet(acc, "gs"), s, xctJoin(alGet(alGet(acc, "gs"), s), d))))
		},
		c,
		xcbSpan(off, w),
	)
}

// True when a w-byte thread-context store at byte offset off overlaps the self-pointer word [0, 8), from which x86-64
// code (`mov r, gs:[0]`) and the runtime read the TCB address back; no compiled code writes it.
func xctTcSelfOverlapP(off int64, w int64) bool {
	return ((off < 8) && (alWrap((off + w)) > 0))
}

// TCB sink check of a w-byte store of v at exact thread-context offset tco (nil when unknown, which xcb-store also
// treats as an unattributed store): no store may leave the 128 KiB block or overlap the self-pointer word; a stack
// address may only be the 8-byte multi-value marker at word 224 (the one frame address compiled code stores in the
// TCB: anywhere else a reload, or the runtime, would dereference it unseen); and a value that is secret or reaches
// secret data (xct-reach-taint) is a sink unless it is an exact 8-byte value-slot write of a tagged fixnum or of a
// public value, whose taint the slot keeps for every reader.
func xcbTcStoreCheck(c XaiCfgMap, tco any, w int64, v any, where string) XaiCfgMap {
	c0 := func() any { if ((!(tco == nil)) && (!(alTruthy(xctTcInBlockP(tco, w))))) { return xctViol(c, alCat(where, ": store outside the 128 KiB thread-context block (fail closed)")) }; return c }()
	c1 := func() any { if ((!(tco == nil)) && alTruthy(xctTcSelfOverlapP(tco, w))) { return xctViol(c0, alCat(where, ": store overlapping the TCB self-pointer word [0, 8) (fail closed)")) }; return c0 }()
	c2 := func() any {
		if ((!(xctSo(v) == nil)) && (!(alEqual(tco, 224) && (w == 8)))) {
			return xctViol(
				c1,
				alCat(where, ": stack address stored into the thread control block outside the multi-value marker word 224"),
			)
		} else {
			return c1
		}
	}()
	fixOk := alAnd(
		(!(tco == nil)),
		func() any {
			return alAnd(
				(w == 8),
				func() any {
					return alOr(
						xctTcFixSlotP(tco, v),
						func() any {
							return alAnd(xctTcValSlotP(tco), func() any { return (!alTruthy(xctS(v))) })
						},
					)
				},
			)
		},
	)
	if (alTruthy(xctReachTaint(c2, v)) && (!alTruthy(fixOk))) {
		return xctViol(c2, alCat(where, ": secret store into the thread control block"))
	} else {
		return c2
	}
}

// Path-tracked thread-context words after a w-byte store of v through a TCB pointer at exact offset tco (nil when
// unknown): an aligned 8-byte store records v, any other store forgets every tracked word (a partial store joins only
// into the flow-insensitive map), and a store that may overlap the self-pointer word (an unknown offset may) also
// forgets "tcself", so a later `mov r, gs:[0]` fails closed.
func xcbTcStorePath(st any, tco any, w int64, v any) any {
	if ((tco == nil) || alTruthy(xctTcSelfOverlapP(tco, w))) {
		return xcbDropTc(st)
	} else if (((tco & 7) == 0) && (w == 8)) {
		return xcbTcPathStore(st, tco, v)
	} else {
		return xcbDropTcWords(st)
	}
}

// Load thread-context word off: the path-tracked value when this path (or a caller or callee on it) stored it and
// the paths agree that it did, else the flow-insensitive "gs" map (xct-tc-load), which joins every store anywhere
// (including stores later in execution order, on sibling paths, before a runtime helper call or in another frame),
// so every word read from it, tracked or not, is widened (xct-tc-widen).
func xcbTcPathLoad(c XaiCfgMap, st any, off int64, where string) (any, any) {
	k := xcbTcKey(off)
	v := func() any { if (k == nil) { return nil }; return alGet(alAt(st, 0), k) }()
	if ((!(v == nil)) && (!alTruthy(xctTopLikeP(v)))) {
		return c, v
	} else {
		c1, gv := xctTcLoad(c, off, where)
		return c1, xctTcWiden(gv)
	}
}

// Flow-insensitive fallback value of a thread-context word: only v's taint and its region set as its bytes carry it
// (xct-mem-rs: a frame address stored in another frame is never rebased, so it becomes unattributed). The word may
// still hold whatever it held before any store the map joins, so every known bit (a value slot's fixnum tag too), the
// range flag, non-negativity and object position is dropped, and no reload of it can prune a reachable branch.
func xctTcWiden(v any) any {
	return xctMk(xctS(v), 0, 0, nil, nil, xctMemRs(v), nil)
}

// Seed the entry function's extra-argument words into the entry state's path-tracked pseudo registers as well, so
// its prologue reloads them exactly (the "gs" fallback is widened).
func xcbSeedTcArgs(st any, avs []any, i int64, nreg int64) any {
	if (avs == nil) {
		return st
	} else if (i < nreg) {
		return xcbSeedTcArgs(st, alTail(avs), alWrap((i + 1)), nreg)
	} else {
		return xcbSeedTcArgs(
			xcbTcPathStore(st, alWrap((512 + alWrap((8 * alWrap((i - nreg)))))), alHead(avs)),
			alTail(avs),
			alWrap((i + 1)),
			nreg,
		)
	}
}

// True when v carries no more information than fail-closed top (what a join with a path lacking the key yields).
func xctTopLikeP(v any) bool {
	return (alTruthy(xctS(v)) &&
		(xctKz(v) == 0) &&
		(xctKo(v) == 0) &&
		(!(xctRs(v) == nil)) &&
		alHas(xctRs(v), "unk"))
}

// Forget every path-tracked thread-context word, and the self-pointer flag "tcself" with them: the store that calls it
// (through an unattributed pointer or a TCB pointer of unknown offset) may rewrite any of them, gs:[0] included.
func xcbDropTc(st any) any {
	return []any{
		xavListFold(
			func(acc XctAmap, k any) XctAmap {
				if (stringp(k) && alTruthy(xavStrStartsWithP(k, "tc"))) {
					return alNarrow[XctAmap](alDel(acc, k))
				} else {
					return acc
				}
			},
			alAt(st, 0),
			mapKeys(alAt(st, 0)),
		),
		alAt(st, 1),
		alAt(st, 2),
		alAt(st, 3),
	}
}

// Forget every path-tracked thread-context word but "tcself": a runtime helper (or a TCB store at a known offset
// outside [0, 8)) may rewrite any word except the self-pointer word gs:[0].
func xcbDropTcWords(st any) any {
	sv := alGet(alAt(st, 0), "tcself")
	st2 := xcbDropTc(st)
	if (sv == nil) {
		return st2
	} else {
		return []any{alPut(alAt(st2, 0), "tcself", sv), alAt(st2, 1), alAt(st2, 2), alAt(st2, 3)}
	}
}

// GS (thread control block) and RIP-relative global accesses. Every `mov r, gs:[off]` (the self-pointer word
// gs:[0] included) is a TCB load at exact offset off (xcb-tc-load-w); enforces x86-64 reg/i32/label encodability.
func xcbStepGlobal(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	if (op == 70) {
		if ((!(al == 3)) || (!(alTruthy(xavRegOkP(nth(1, ins))))) || (!(alTruthy(xavI32OkP(nth(2, ins)))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": gs load operand out of x86-64 i32 range (fail closed)")), st, 3, nil)
		} else {
			c1, v := xcbTcLoadW(c, st, nth(2, ins), 8, nil, xcbWhere(c, idx))
			return alValues(c1, xcbSetVn(st, nth(1, ins), v, xcbFresh(idx)), 0, nil)
		}
	} else if ((op == 71) || (op == 150)) {
		off := nth(1, ins)
		s2 := nth(2, ins)
		if ((!(al == 3)) ||
			(!alTruthy(xavI32OkP(off))) ||
			alTruthy(func() any { if (op == 71) { return (!alTruthy(xavRegOkP(s2))) }; return (!alTruthy(xavI32OkP(s2))) }())) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": gs store operand out of x86-64 i32 range (fail closed)")), st, 3, nil)
		} else {
			v := func() any { if (op == 71) { return xcbReg(st, s2) }; return xctConst(s2) }()
			return alValues(xcbTcGsStore(xcbTcStoreCheck(c, off, 8, v, xcbWhere(c, idx)), off, 8, v), xcbTcStorePath(st, off, 8, v), 0, nil)
		}
	} else if ((op == 15) || (op == 16) || (op == 180)) {
		if (!((al == 3) && alTruthy(xavRegOkP(nth(1, ins))) && alTruthy(xavLblOperandOkP(nth(2, ins))))) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": invalid x86-64 global operand in op ", alStr(op), " (fail closed)"),
			), st, 3, nil)
		} else if (op == 15) {
			r := nth(1, ins)
			lbl := nth(2, ins)
			st1 := xcbSetVn(st, r, xctPtrAv(alCat("g:", alStr(lbl)), "obj"), xcbFresh(idx))
			return alValues(c, func() any { if alTruthy(xcbFnHasJtblP(c, lbl)) { return xcbMarkJtb(st1, r, lbl) }; return st1 }(), 0, nil)
		} else if (op == 16) {
			return alValues(c, xcbSetVn(st, nth(1, ins), xctCellLoadAv(c, nth(2, ins)), xcbFresh(idx)), 0, nil)
		} else {
			s, fx_2 := xctRgReadLoop(c, []any{alCat("g:", alStr(nth(2, ins)))}, nil, nil, true)
			return alValues(c, xcbSetVn(
				st,
				alWrap((nth(1, ins) + 16)),
				xctMk(s, 0, 0, nil, fx_2, xctUnkRs(), nil),
				xcbFresh(idx),
			), 0, nil)
		}
	} else if (!((al == 3) && alTruthy(xavLblOperandOkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins))))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid x86-64 global operand in op ", alStr(op), " (fail closed)"),
		), st, 3, nil)
	} else {
		return alValues(xctRgWriteLoop(
			c,
			[]any{alCat("g:", alStr(nth(1, ins)))},
			nil,
			xctStoreTaint(c, xcbReg(st, nth(2, ins))),
			nil,
		), st, 0, nil)
	}
}

// Validate exact arity, 0..15 register bounds, and immediate ranges for every x86-64 SIMD register opcode.
func xcbSimdOpErr(op int64, ins []any) *string {
	al := xavListLen(ins)
	r1 := nth(1, ins)
	r2 := nth(2, ins)
	r3 := nth(3, ins)
	ok := alAnd(
		xavRegOkP(r1),
		func() any {
			return func() any {
				if (op == 220) {
					return alAnd(
						(al == 3),
						func() any {
							return alAnd(fixnump(r2), func() any { return ((r2 >= 0) && (r2 <= 255)) })
						},
					)
				} else if (op == 226) {
					return alAnd(
						(al == 4),
						func() any {
							return alAnd(xavRegOkP(r2), func() any { return alAnd(fixnump(r3), func() any { return (r3 == 0) }) })
						},
					)
				} else if (op == 258) {
					return alAnd(
						(al == 4),
						func() any {
							return alAnd(
								xavRegOkP(r2),
								func() any {
									return alAnd(fixnump(r3), func() any { return ((r3 == 0) || (r3 == 1)) })
								},
							)
						},
					)
				} else if (op == 257) {
					return alAnd(
						(al == 5),
						func() any {
							return alAnd(
								xavRegOkP(r2),
								func() any {
									return alAnd(
										xavRegOkP(r3),
										func() any {
											return alAnd(fixnump(nth(4, ins)), func() any { return ((nth(4, ins) == 0) || (nth(4, ins) == 1)) })
										},
									)
								},
							)
						},
					)
				} else if ((op == 112) ||
					(op == 155) ||
					(op == 157) ||
					(op == 221) ||
					(op == 223) ||
					(op == 239) ||
					(op == 253) ||
					(op == 254) ||
					(op == 255) ||
					(op == 262) ||
					(op == 265)) {
					return alAnd(
						(al == 4),
						func() any {
							return alAnd(
								xavRegOkP(r2),
								func() any {
									return alAnd(fixnump(r3), func() any { return ((r3 >= 0) && (r3 <= 255)) })
								},
							)
						},
					)
				} else if ((op == 110) || (op == 125)) {
					return alAnd(
						((al == 4) || ((al == 5) && alEqual(nth(4, ins), 0))),
						func() any {
							return alAnd(xavRegOkP(r2), func() any { return xavRegOkP(r3) })
						},
					)
				} else if (alTruthy(xcbFmaP(op)) || alTruthy(xcbSimdThreeP(op))) {
					return alAnd(
						(al == 4),
						func() any {
							return alAnd(xavRegOkP(r2), func() any { return xavRegOkP(r3) })
						},
					)
				} else {
					return alAnd((al == 3), func() any { return xavRegOkP(r2) })
				}
			}()
		},
	)
	if alTruthy(ok) {
		return nil
	} else {
		return alCat("invalid x86-64 SIMD operand in op ", alStr(op), " (fail closed)")
	}
}

// True when SIMD register opcode ins is a 128-bit VEX write (clears ymm[255:128] to zero).
func xcbSimdVex128P(op int64, ins []any) bool {
	return ((op == 112) ||
		(op == 161) ||
		(op == 162) ||
		(op == 215) ||
		(op == 216) ||
		(op == 225) ||
		(op == 226) ||
		(op == 258) ||
		(op == 259) ||
		(((op == 110) || (op == 125)) && (xavListLen(ins) == 5) && alEqual(nth(4, ins), 0)))
}

// True when SIMD register opcode ins is a 256-bit VEX write (reads/writes full ymm).
func xcbSimdVex256P(op int64, ins []any) bool {
	return ((!(alTruthy(xcbSimdVex128P(op, ins)))) &&
		(alTruthy(xcbSimdThreeP(op)) ||
			alTruthy(xavListAnyP(
				func(x int64) bool {
					return (x == op)
				},
				[]any{133, 164, 165, 166, 167, 173, 214, 253, 254, 255, 256, 265},
			))))
}

// Read source abstract values of one validated x86-64 SIMD register op (reading full ymm for 256-bit VEX sources).
func xcbSimdRead(st any, op int64, ins []any) []any {
	x1 := nth(1, ins)
	d := alWrap((16 + nth(1, ins)))
	x2 := nth(2, ins)
	v256 := xcbSimdVex256P(op, ins)
	if ((op == 79) || (op == 259)) {
		return []any{xcbReg(st, x2)}
	} else if (op == 132) {
		return []any{xcbYmm(st, x2)}
	} else if ((op == 80) || (op == 84) || (op == 93) || (op == 260)) {
		return []any{xcbReg(st, alWrap((16 + x2)))}
	} else if ((op == 112) || (op == 258)) {
		return []any{func() any { if ((nth(3, ins) & 1) == 0) { return xcbReg(st, alWrap((16 + x2))) }; return xcbYh(st, x2) }()}
	} else if (op == 92) {
		return []any{xcbReg(st, d), xcbReg(st, x2)}
	} else if (op == 94) {
		return []any{xcbReg(st, alWrap((16 + x2))), xcbReg(st, d)}
	} else if ((op == 152) ||
		(op == 133) ||
		(op == 165) ||
		(op == 166) ||
		(op == 167) ||
		(op == 173) ||
		(op == 225) ||
		(op == 226) ||
		(op == 256)) {
		return []any{xcbReg(st, alWrap((16 + x2)))}
	} else if ((op == 164) || (op == 214) || (op == 253) || (op == 254) || (op == 255) || (op == 265)) {
		return []any{xcbYmm(st, x2)}
	} else if (op == 220) {
		return []any{xcbReg(st, d)}
	} else if (op == 257) {
		return []any{xcbYmm(st, x2), xcbReg(st, alWrap((16 + nth(3, ins))))}
	} else if alTruthy(xcbFmaP(op)) {
		if alTruthy(v256) {
			return []any{xcbYmm(st, x1), xcbYmm(st, x2), xcbYmm(st, nth(3, ins))}
		} else {
			return []any{xcbReg(st, d), xcbReg(st, alWrap((16 + x2))), xcbReg(st, alWrap((16 + nth(3, ins))))}
		}
	} else if alTruthy(xcbSimdThreeP(op)) {
		if alTruthy(v256) {
			return []any{xcbYmm(st, x2), xcbYmm(st, nth(3, ins))}
		} else {
			return []any{xcbReg(st, alWrap((16 + x2))), xcbReg(st, alWrap((16 + nth(3, ins))))}
		}
	} else if (op == 158) {
		return []any{xcbReg(st, d), xcbReg(st, alWrap((16 + x2))), xcbReg(st, 16)}
	} else {
		return []any{xcbReg(st, d), xcbReg(st, alWrap((16 + x2)))}
	}
}

// Write destination state for one validated x86-64 SIMD register op, tracking ymm[255:128] upper-lane preservation:
// legacy non-VEX SSE writes preserve yh[d], VEX.128 writes clear yh[d] to 0, and VEX.256 writes update both lanes.
func xcbSimdWrite(st any, op int64, ins []any, avs []any, r any) any {
	x1 := nth(1, ins)
	d := alWrap((16 + nth(1, ins)))
	if (op == 91) {
		return xcbSetFlags(st, xctS(r), nil)
	} else if ((op == 80) || (op == 260)) {
		return xcbSet(st, x1, alHead(avs))
	} else if ((op == 84) || (op == 93) || (op == 132)) {
		return xcbSet(st, x1, r)
	} else if (op == 94) {
		return xcbSet(st, d, xctJoin(alHead(avs), nth(1, avs)))
	} else if ((op == 79) || (op == 152)) {
		return xcbSet(st, d, alHead(avs))
	} else if (op == 259) {
		return xcbSetYmm(st, x1, alHead(avs), xctConst(0))
	} else if (op == 164) {
		return xcbSetYmm(st, x1, xcbReg(st, alWrap((16 + nth(2, ins)))), xcbYh(st, nth(2, ins)))
	} else if (op == 257) {
		if (nth(4, ins) == 0) {
			return xcbSetYmm(st, x1, xcbReg(st, alWrap((16 + nth(3, ins)))), xcbYh(st, nth(2, ins)))
		} else {
			return xcbSetYmm(
				st,
				x1,
				xcbReg(st, alWrap((16 + nth(2, ins)))),
				xcbReg(st, alWrap((16 + nth(3, ins)))),
			)
		}
	} else if ((op == 113) && (nth(2, ins) == nth(3, ins))) {
		return xcbSetYmm(st, x1, xctConst(0), xctConst(0))
	} else if alTruthy(xcbSimdVex128P(op, ins)) {
		return xcbSetYmm(st, x1, r, xctConst(0))
	} else if alTruthy(xcbSimdVex256P(op, ins)) {
		return xcbSetYmm(st, x1, r, r)
	} else {
		return xcbSet(st, d, r)
	}
}

// SSE/AVX register forms: integer SIMD is data flow; floating-point arithmetic on secrets is a sink.
func xcbStepSimd(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	op := nth(0, ins)
	serr := xcbSimdOpErr(op, ins)
	if (!(serr == nil)) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": ", serr)), st, 3, nil
	} else {
		fl := xcbSimdFloatP(op)
		avs := xcbSimdRead(st, op, ins)
		r := xctData(avs)
		c1 := func() any { if (alTruthy(fl) && alTruthy(xctS(r))) { return xctViol(c, alCat(xcbWhere(c, idx), ": secret operand to floating-point MIR opcode ", alStr(op))) }; return c }()
		return c1, xcbSimdWrite(st, op, ins, avs, r), 0, nil
	}
}

// Floating-point SIMD opcodes (variable latency on subnormals/division).
func xcbSimdFloatP(op int64) bool {
	return xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{
			86,
			87,
			88,
			89,
			90,
			91,
			92,
			93,
			99,
			100,
			108,
			109,
			110,
			116,
			117,
			118,
			119,
			123,
			124,
			125,
			161,
			162,
			167,
			169,
			170,
			175,
			176,
			194,
			198,
			200,
			201,
			202,
			203,
			208,
			209,
			212,
			213,
			214,
			215,
			216,
			223,
			225,
			226,
			184,
			185,
			262,
		},
	)
}

// Fused multiply-add forms, which also read their destination.
func xcbFmaP(op int64) bool {
	return xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{110, 125, 161, 162, 175, 176, 215, 216},
	)
}

// Three-operand AVX forms (dst, src1, src2).
func xcbSimdThreeP(op int64) bool {
	return xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{
			108,
			109,
			110,
			113,
			123,
			124,
			125,
			129,
			130,
			131,
			161,
			162,
			172,
			174,
			175,
			176,
			212,
			213,
			249,
			250,
			251,
			252,
			257,
			264,
		},
	)
}

// Modeled SIMD register opcodes.
func xcbSimdOpP(op int64) bool {
	return (alTruthy(xcbSimdFloatP(op)) ||
		alTruthy(xcbSimdThreeP(op)) ||
		alTruthy(xavListAnyP(
			func(x int64) bool {
				return (x == op)
			},
			[]any{
				79,
				80,
				82,
				83,
				84,
				85,
				94,
				101,
				102,
				112,
				132,
				133,
				152,
				153,
				154,
				155,
				156,
				157,
				158,
				159,
				160,
				164,
				165,
				166,
				168,
				173,
				179,
				181,
				192,
				193,
				195,
				199,
				204,
				205,
				206,
				217,
				218,
				219,
				220,
				221,
				222,
				224,
				239,
				240,
				241,
				242,
				253,
				254,
				255,
				256,
				258,
				259,
				260,
				265,
			},
		)))
}

// Argument registers of the runtime helper ABI (rdi, rsi, rdx, rcx, r8, r9).
func xcbArgAvs(st any) []any {
	return []any{xcbReg(st, 7), xcbReg(st, 6), xcbReg(st, 2), xcbReg(st, 1), xcbReg(st, 8), xcbReg(st, 9)}
}

// Set every register whose bit is in mask (offset by base: 0 GPR, 16 XMM/YMM) to fail-closed top.
func xcbClobber(st any, mask int64, base int64, r int64) any {
	if (r >= 16) {
		return st
	} else if ((alShr(mask, r) & 1) == 1) {
		st1 := xcbSet(st, alWrap((base + r)), xctTop())
		return xcbClobber(
			func() any { if (base == 16) { return xcbSetYh(st1, r, xctTop()) }; return st1 }(),
			mask,
			base,
			alWrap((r + 1)),
		)
	} else {
		return xcbClobber(st, mask, base, alWrap((r + 1)))
	}
}

// Check that every `gs:` TLS word read by `rt_x64_wr_slow` (gs:[65488/65496/320/40/56]) is public.
// local
func xcbWrSlowTcCheck(c XaiCfgMap, st any, offs []any, where string, sec bool) (any, any) {
	if (offs == nil) {
		return c, sec
	} else {
		c1, v := xcbTcLoadW(c, st, alHead(offs), 8, nil, where)
		s := (!(xctS(v) == nil))
		c2 := func() any {
			if alTruthy(s) {
				return xctViol(
					c1,
					alCat(where, ": secret thread-context word gs:[", alStr(alHead(offs)), "] read by rt_x64_wr_slow"),
				)
			} else {
				return c1
			}
		}()
		return xcbWrSlowTcCheck(c2, st, alTail(offs), where, alOr(sec, func() any { return s }))
	}
}

// True when dereferencing `[r10+0]` (and when bit 2 of the header is set, `[r10-8]` refcount and `[r10+([r10]>>8)]`
// freeze-memo word) on region `id` at object offset 0 may observe secret data or a forged header. Only three cases
// pass: (1) a field-tracked region whose `fld[0]` is public with bit 2 provably 0 (so `-8` and `+(hdr>>8)` are
// never reached), (2) an unmodified runtime metadata container (`str`/`i64vec`/`sbuf` with clean `dhdr` and public
// metadata: nursery objects keep header bit 2 clear and exit before `[r10-8]`, while LOS/xf-leaf slabs store public
// runtime-owned metadata at `-8` and `+(hdr>>8)`), or (3) immutable `.rodata` `"const"`. All other regions (including
// `"unk"`, `"tcb"`, dirty-header containers, and unverified `"obj"`/`"hp@..."`) fail closed.
// local
func xcbWrSlowIdSec(c XaiCfgMap, id string) bool {
	fv := xctFldLoad(c, []any{id}, 0, 8)
	if (!(fv == nil)) {
		return (!((!alTruthy(xctS(fv))) && (!((xctKz(fv) & 4) == 0))))
	} else if alEqual(id, "const") {
		return nil
	} else {
		r := xctRgGet(c, id)
		dm := alGet(c, "dhdr")
		if (alTruthy(xctMetaKindP(alAt(r, 3))) &&
			(!(alTruthy(alGet(c, "unkwr")))) &&
			(!(alTruthy(alGet(c, "unkdhdr")))) &&
			(!((!(dm == nil)) && alHas(dm, id)))) {
			return (!(alAt(r, 0) == nil))
		} else {
			return true
		}
	}
}

// Model the shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable`:
// requires public attributed `r10` at object offset 0, public TLS words gs:[65488/65496/320/40/56], and a verified
// public header (failing closed on unattributed `r10`, payload offsets, dirty headers, or unproven bit-2 slab reads at
// `[r10-8]` and `[r10+([r10]>>8)]`), writing `r10` to public `{0, 1}` and clobbering only `r11` and `RFLAGS`.
// Relies on the runtime header bit-2 gate (unmodified nursery headers keep bit 2 clear and never reach `[r10-8]`) and
// on the Level B heap-metadata-integrity boundary: object headers, slab refcounts, and freeze-memo words are written
// only by the runtime, and bounds-checked stores cannot reach them (the same assumption as Level A / AArch64 `meta0`).
// local
func xcbRtWrSlow(c XaiCfgMap, st any, idx int64) (any, any) {
	where := xcbWhere(c, idx)
	obj := xcbReg(st, 10)
	c1 := xctNeedPub(c, obj, "object pointer in r10 passed to rt_x64_wr_slow", where)
	c2 := func() any { if (xctSo(obj) == nil) { return c1 }; return xctViol(c1, alCat(where, ": stack address in r10 passed to rt_x64_wr_slow (fail closed)")) }()
	c3, tcSec := xcbWrSlowTcCheck(c2, st, []any{65488, 65496, 320, 40, 56}, where, nil)
	hdrSec := alOr(
		(!(alEqual(xctPo(obj), 0))),
		func() any {
			return xavListAnyP(
				func(id string) bool {
					return xcbWrSlowIdSec(c3, id)
				},
				xctBaseIds(obj),
			)
		},
	)
	c4 := func() any {
		if alTruthy(hdrSec) {
			return xctViol(
				c3,
				alCat(where, ": secret or unverified object header/slab read in r10 passed to rt_x64_wr_slow"),
			)
		} else {
			return c3
		}
	}()
	sec := alOr((!(xctS(obj) == nil)), func() any { return alOr(tcSec, func() any { return hdrSec }) })
	r10Out := xctMk(sec, 65534, 0, true, true, nil, nil)
	r11Out := xctMk(sec, 0, 0, nil, nil, xctMemRs(obj), nil)
	st1 := xcbSet(xcbSet(st, 10, r10Out), 11, r11Out)
	return c4, xcbSetFlags(st1, sec, nil)
}

// Apply an audited runtime helper call: (values c st-after-or-nil). Unaudited helpers always fail closed at
// Level B (no blind whitelist), whatever the apparent register taint.
func xcbRtCall(c XaiCfgMap, st any, name string, idx int64) any {
	if alEqual(name, "rt_x64_wr_slow") {
		return xcbRtWrSlow(c, st, idx)
	} else {
		where := xcbWhere(c, idx)
		c0 := xcbRtSelfCheck(c, st, name, idx)
		baseArgs := xcbArgAvs(st)
		site := alCat(alGet(c, "fn"), "@", alStr(idx))
		c1, args := func() any {
	nex := xcbRtExtraArgN(name, "x64")
	if (nex > 0) {
		return xcbRtLoadExtra(c0, st, 0, nex, where, baseArgs)
	} else {
		return alValues(c0, baseArgs)
	}
}()
		c2, r, handled := xctRtApply(c1, name, args, site, where)
		if (!alTruthy(handled)) {
			return alValues(xctViol(c2, alCat(where, ": call to unaudited runtime helper ", name, " (fail closed)")), nil)
		} else if (r == nil) {
			return alValues(c2, nil)
		} else {
			gset0, _, xset, _ := xavCallClobberMasks(name, alGet(c, "rt"), map[any]any{})
			kind := xctRtKind(name)
			gset := func() any { if (alEqual(kind, "unbox") || alEqual(kind, "box")) { return (gset0 | 4038) }; return gset0 }()
			st2 := xcbClobber(xcbClobber(xcbDropTcWords(st), gset, 0, 0), xset, 16, 0)
			c3, st3 := xcbRtUnkWrite(c2, st2, name, args, where)
			c4, st4, r4 := xcbRtConsume(c3, st3, name, args, r, site, where)
			return alValues(c4, xcbDropSv(xcbKillBelowSp(xcbSetFlags(xcbSet(st4, 0, r4), true, nil), xcbSp(st4))))
		}
	}
}

// x86-64 runtime helpers read the TCB address back from the self-pointer word gs:[0] for every indexed thread-context
// access (GC root scans included), so a helper called after a store that may have overwritten that word ("tcself"
// gone, xcb-tc-self-av) fails closed: it would read and write thread state at an address the model never sees.
func xcbRtSelfCheck(c XaiCfgMap, st any, name string, idx int64) XaiCfgMap {
	sv := alGet(alAt(st, 0), "tcself")
	if ((!(sv == nil)) && (!alTruthy(xctTopLikeP(sv)))) {
		return c
	} else {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": runtime helper ", name, " called after a store that may have overwritten the TCB self-pointer gs:[0] (fail closed)"),
		)
	}
}

// Value a runtime helper writes through its first argument (an element set, a strbuf push, an in-place vector
// transform or the in-place `strbuf-to-str` retag), or nil when it writes nothing through it.
func xcbRtWriteAv(name string, args []any) any {
	kind := xctRtKind(name)
	if alEqual(kind, "vset") {
		return xctArg(args, 2)
	} else if alEqual(kind, "sbpush") {
		return xctArg(args, 1)
	} else if (alTruthy(xavStrStartsWithP(name, "rt_fbip_")) &&
		(alEqual(kind, "vntt") ||
			alEqual(kind, "vpqmul") ||
			alEqual(kind, "vecc") ||
			alEqual(kind, "sbstr") ||
			alEqual(kind, "sbpush-str") ||
			alEqual(kind, "sbpush-slice") ||
			alEqual(kind, "argon2-fill") ||
			alEqual(kind, "sslot-seal-into") ||
			alEqual(kind, "sslot-open-into") ||
			alEqual(kind, "sslot-quic-seal") ||
			alEqual(kind, "sslot-quic-open"))) {
		return xctSec()
	} else {
		return nil
	}
}

// A runtime helper that writes through its first argument (xcb-rt-write-av) writes through a TCB pointer or an
// unattributed pointer when that argument may be one: (values c st). A TCB pointer makes it a TCB store at an unknown
// offset (the sink check), and since the helper picks that offset (an index past the block reaches a stack slot or
// any object) also an unattributed store: every region's field slots are dropped and its bits joined (the "unk"
// region write) and every stack slot and TCB word ("tcself" included) widened (xcb-unk-store). An unattributed
// pointer may alias any stack slot or TCB word as a store through it would (xcb-unk-store).
func xcbRtUnkWrite(c XaiCfgMap, st any, name string, args []any, where string) any {
	v := xcbRtWriteAv(name, args)
	a0 := xctArg(args, 0)
	if (v == nil) {
		return alValues(c, st)
	} else if alTruthy(xcaTcP(a0)) {
		c1 := xcbTcStoreCheck(c, nil, 8, v, where)
		return xcbUnkStore(xctRgWriteLoop(c1, []any{"unk"}, nil, xctStoreTaint(c1, v), nil), st, v)
	} else if alTruthy(xavListAnyP(
		func(id string) bool {
			return alEqual(id, "unk")
		},
		xctBaseIds(a0),
	)) {
		return xcbUnkStore(c, st, v)
	} else {
		return alValues(c, st)
	}
}

// After `rt_fbip_strbuf_to_str` consumed its builder's block in place (xct-rt-sbstr): (values c st r). The block is
// now the result string plus a tail the allocator may hand out again (and a collection may move or reuse it), so every
// pointer into the builder's regions this frame still holds is retired (xcb-dangle), and so is every one a field slot
// holds (xcb-dangle-fld: an object any frame reaches), the regions join "sbfree" so each caller retires its own frame's
// pointers too (xcb-user-call), and the result is the fresh string region alone. A builder that may be unattributed
// fails closed. Every other helper returns st and r unchanged.
func xcbRtConsume(c XaiCfgMap, st any, name string, args []any, r any, site string, where string) (any, any, any) {
	if (!(alEqual(name, "rt_fbip_strbuf_to_str"))) {
		return c, st, r
	} else {
		all := xctBaseIds(xctArg(args, 0))
		ids := xavListFold(
			func(acc []any, id string) []any {
				if (alEqual(id, "unk") || alEqual(id, "tcb")) {
					return acc
				} else {
					return alCons(id, acc)
				}
			},
			nil,
			all,
		)
		rs := xavListFold(
			func(acc any, id string) any {
				if alTruthy(xavListAnyP(
					func(d string) bool {
						return alEqual(d, id)
					},
					ids,
				)) {
					return acc
				} else {
					return alPut(acc, id, true)
				}
			},
			alPut(map[any]any{}, site, true),
			mapKeys(xctRs(r)),
		)
		return xcbDangleFld(
			func() any {
				if alTruthy(xavListAnyP(
					func(id string) bool {
						return alEqual(id, "unk")
					},
					all,
				)) {
					return xctViol(c, alCat(where, ": ", name, " consumes a builder of unattributed region (fail closed)"))
				} else {
					return c
				}
			}(),
			ids,
		), xcbSbfreeAdd(xcbDangle(st, ids), ids), xctWithRs(r, rs, nil)
	}
}

// Retire every pointer into regions ids that st holds (registers, path-tracked TCB words and frame slots): it gains
// the unattributed region, so a load through it reads secret and a store through it may reach anything.
func xcbDangle(st any, ids XaiStrList) any {
	if (ids == nil) {
		return st
	} else {
		return []any{xcbDangleMap(alAt(st, 0), ids), alAt(st, 1), xcbDangleMap(alAt(st, 2), ids), alAt(st, 3)}
	}
}

// Retire every pointer into regions ids that a live field slot holds (xcb-dangle-map over each tracked object of
// c["fld"]: rt_alloc, inline bump and entry struct objects), bumping "sver" when a slot changes so the rounds rerun
// every load that read it. The slots are flow-insensitive, so loads before the consumption see the retired value too.
func xcbDangleFld(c XaiCfgMap, ids XaiStrList) XaiCfgMap {
	if (ids == nil) {
		return c
	} else {
		return xavListFold(
			func(acc XaiCfgMap, id string) XaiCfgMap {
				if (!(alTruthy(xctFldLiveP(acc, id)))) {
					return acc
				} else {
					m := alGet(alGet(acc, "fld"), id)
					m2 := xcbDangleMap(m, ids)
					if alEqual(xcbSerMap(m), xcbSerMap(m2)) {
						return acc
					} else {
						return alNarrow[XaiCfgMap](alPut(alPut(acc, "fld", alPut(alGet(acc, "fld"), id, m2)), "sver", alWrap((alMapGetOr(acc, "sver", 0) + 1))))
					}
				}
			},
			c,
			mapKeys(alGet(c, "fld")),
		)
	}
}

// xcb-dangle over one register or slot map ("sbfree" itself is kept); "unk" among ids matches every pointer.
func xcbDangleMap(m XctAmap, ids XaiStrList) XctAmap {
	return xavListFold(
		func(acc XctAmap, k any) XctAmap {
			v := alGet(m, k)
			if ((!(alEqual(k, "sbfree"))) &&
				(!(xctRs(v) == nil)) &&
				alTruthy(xavListAnyP(
					func(id string) bool {
						return (alEqual(id, "unk") || alHas(xctRs(v), id))
					},
					ids,
				))) {
				return alNarrow[XctAmap](alPut(acc, k, xctWithRs(v, xctRsAddUnk(xctRs(v)), xctSo(v))))
			} else {
				return acc
			}
		},
		m,
		mapKeys(m),
	)
}

// Empty "sbfree" set (regions whose blocks this activation consumed): the dummy region "-" keeps it a pointer-like
// region set, so a join is the union.
func xcbSbfree0() any {
	return xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, "-", true), nil)
}

// The regions of st's "sbfree" set, "-" excluded.
func xcbSbfreeIds(st any) XaiStrList {
	v := alGet(alAt(st, 0), "sbfree")
	if (v == nil) {
		return nil
	} else {
		return xavListFold(
			func(acc []any, id string) []any {
				if alEqual(id, "-") {
					return acc
				} else {
					return alCons(id, acc)
				}
			},
			nil,
			mapKeys(xctRs(v)),
		)
	}
}

// Add regions ids to st's "sbfree" set.
func xcbSbfreeAdd(st any, ids XaiStrList) any {
	if (ids == nil) {
		return st
	} else {
		v := alMapGetOr(alAt(st, 0), "sbfree", xcbSbfree0())
		return []any{
			alPut(alAt(st, 0), "sbfree", xctWithRs(
				v,
				xavListFold(
					func(acc any, id string) any {
						return alPut(acc, id, true)
					},
					xctRs(v),
					ids,
				),
				nil,
			)),
			alAt(st, 1),
			alAt(st, 2),
			alAt(st, 3),
		}
	}
}

// Safe 61-bit fixnum sum a + b, returning nil if either operand is not a fixnum or the sum overflows/underflows.
func xcbFxAdd(a any, b any) *int64 {
	if ((!alTruthy(fixnump(a))) || (!alTruthy(fixnump(b)))) {
		return nil
	} else if (b >= 0) {
		if (a <= alWrap((1152921504606846975 - b))) {
			return alWrap((a + b))
		} else {
			panic("non-exhaustive")
		}
	} else {
		if (a >= alWrap((-1152921504606846976 - b))) {
			return alWrap((a + b))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Safe 61-bit fixnum difference a - b, returning nil if either operand is not a fixnum or the result overflows/underflows.
func xcbFxSub(a any, b any) *int64 {
	if ((!alTruthy(fixnump(a))) || (!alTruthy(fixnump(b)))) {
		return nil
	} else if (b >= 0) {
		if (a >= alWrap((-1152921504606846976 + b))) {
			return alWrap((a - b))
		} else {
			panic("non-exhaustive")
		}
	} else {
		if (a <= alWrap((1152921504606846975 + b))) {
			return alWrap((a - b))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Rebase stack-offset pointers in a register map by delta (-entry-off into a callee frame, or +entry-off back to the
// caller); pointers whose rebased offset overflows 61-bit fixnums or falls below floor become unattributed.
func xcbRebase(m XctAmap, delta any, floor any) XctAmap {
	return xavListFold(
		func(acc XctAmap, k any) XctAmap {
			v := alGet(m, k)
			so := xctSo(v)
			if (so == nil) {
				return alNarrow[XctAmap](alPut(acc, k, v))
			} else {
				nso := xcbFxAdd(so, delta)
				if ((nso == nil) || ((!(floor == nil)) && (nso < floor))) {
					return alNarrow[XctAmap](alPut(acc, k, xctWithRs(v, xctRsAddUnk(xctRs(v)), nil)))
				} else {
					return alNarrow[XctAmap](alPut(acc, k, xctWithRs(v, xctRs(v), nso)))
				}
			}
		},
		map[any]any{},
		mapKeys(m),
	)
}

// Call a module MIR function (direct call or tail jump) from state st with the callee entry stack pointer at caller
// offset entry-off: (values c caller-state-after-or-nil). The stack pointer register key is the context's "spreg"
// (rsp = 4 on x86-64, sp = 31 on AArch64); x86-64 also propagates relative entry rsp mod 16 into the callee key.
// The callee starts with an empty "sbfree" set; the builders it consumed (xcb-rt-consume) retire the pointers to
// them in this frame's slots (its registers come back retired) and join this activation's set.
func xcbUserCall(c XaiCfgMap, st any, lbl string, entryOff int64, tailP bool, idx int64) (any, any) {
	negOff := xcbFxSub(0, entryOff)
	if (negOff == nil) {
		return xctViol(c, alCat(xcbWhere(c, idx), ": call stack offset overflow (fail closed)")), nil
	} else {
		spk := alMapGetOr(c, "spreg", 4)
		sp := xctSo(xcbReg(st, spk))
		stLive := xcbKillBelowSp(st, sp)
		cregs := xcbRebase(alAt(st, 0), negOff, nil)
		cst := []any{
			alPut(alPut(cregs, spk, xctMk(nil, 0, 0, nil, nil, nil, 0)), "sbfree", xcbSbfree0()),
			[]any{true, nil, nil},
			map[any]any{},
			map[any]any{},
		}
		cmod := func() any {
			if alEqual(alGet(c, "arch"), "a64") {
				return nil
			} else {
				m := alGet(c, "spmod")
				if (m == nil) {
					return nil
				} else {
					return (alWrap((m + (entryOff & 15))) & 15)
				}
			}
		}()
		c2, ex := xcbCallFn(c, lbl, cst, cmod)
		if (ex == nil) {
			return c2, nil
		} else {
			back := xcbRebase(alAt(ex, 0), entryOff, func() any { if alTruthy(tailP) { return nil }; return sp }())
			regs := alPut(func() any { if alTruthy(tailP) { return back }; return alPut(back, spk, xcbReg(st, spk)) }(), "sbfree", alMapGetOr(alAt(st, 0), "sbfree", xcbSbfree0()))
			fr := xcbSbfreeIds(ex)
			return c2, xcbAfterCall(
				c2,
				xcbSbfreeAdd(
					[]any{regs, []any{true, nil, nil}, xcbDangleMap(alAt(stLive, 2), fr), map[any]any{}},
					fr,
				),
			)
		}
	}
}

// Caller slots after a module call: once any store went through an unattributed pointer ("unkwr"), a callee may have
// overwritten any caller slot, so each is joined with what xcb-unk-store joins into the storing frame: no known bits,
// secret taint once such a store was secret ("unkst"), the unattributed region once one stored a pointer ("unkptr").
func xcbAfterCall(c XaiCfgMap, st any) any {
	if (alTruthy(alGet(c, "unkwr")) || alTruthy(alGet(c, "unkst"))) {
		return xcbTaintSlots(
			st,
			xcbCurSp(c, st),
			xctMk(
				alGet(c, "unkst"),
				0,
				0,
				nil,
				nil,
				func() any { if alTruthy(alGet(c, "unkptr")) { return xctUnkRs() }; return nil }(),
				nil,
			),
		)
	} else {
		return st
	}
}

// Record a function exit state (ret or tail transfer).
func xcbAddExit(c XaiCfgMap, st any) XaiCfgMap {
	if (st == nil) {
		return c
	} else {
		old := alGet(c, "exit")
		nv := xcbJoin(old, st, alMapGetOr(c, "spreg", 4))
		if ((!(old == nil)) && alEqual(xcbSer(old), xcbSer(nv))) {
			return c
		} else {
			return alNarrow[XaiCfgMap](alPut(alPut(c, "exit", nv), "chg", true))
		}
	}
}

// True when a branch stays inside the current function, not when it targets a module function entry.
func xcbLocalTgtP(c XaiCfgMap, tgt any) bool {
	return (alHas(alGet(c, "lmap"), tgt) && (!(stringp(tgt) && alHas(alGet(c, "mfns"), tgt))))
}

// A runtime target must be external, not shadowed by a function entry or textual label in the dump.
func xcbRtTargetP(c XaiCfgMap, tgt string) bool {
	return (alTruthy(xavStrStartsWithP(tgt, "rt_")) &&
		(!(alHas(alGet(c, "mfns"), tgt))) &&
		(!(alHas(alGet(c, "lmap"), tgt))) &&
		(!(alHas(alGet(c, "mlbls"), tgt))))
}

// The relaxed frame rule is exclusive to external traps audited as non-returning.
func xcbRtAbortTgtP(c XaiCfgMap, tgt string) bool {
	return (alTruthy(xcbRtTargetP(c, tgt)) && alEqual(xctRtKind(tgt), "abort"))
}

// Direct call (9): module function, audited runtime helper, or fail closed.
func xcbStepCall(c XaiCfgMap, st any, ins any, idx int64) any {
	al := xavListLen(ins)
	tgt := nth(1, ins)
	sp := xcbSp(st)
	eoff := func() any { if (sp == nil) { return nil }; return xcbFxSub(sp, 8) }()
	if (!((al == 2) && stringp(tgt))) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid call target operand (fail closed)")), st, 3, nil)
	} else if (sp == nil) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": call with untracked stack pointer")), st, 3, nil)
	} else if (sp > 0) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": call with stack pointer above entry frame (fail closed)")), st, 3, nil)
	} else if (eoff == nil) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": call stack offset underflow (fail closed)")), st, 3, nil)
	} else if (stringp(tgt) && alHas(alGet(c, "mfns"), tgt)) {
		c2, st2 := xcbUserCall(c, st, tgt, eoff, nil, idx)
		if (st2 == nil) {
			return alValues(c2, st, 3, nil)
		} else {
			return alValues(c2, st2, 0, nil)
		}
	} else if (stringp(tgt) && alTruthy(xcbRtTargetP(c, tgt))) {
		c2, st2 := xcbRtCall(c, st, tgt, idx)
		if (st2 == nil) {
			return alValues(c2, st, 3, nil)
		} else {
			return alValues(c2, st2, 0, nil)
		}
	} else if (stringp(tgt) &&
		alTruthy(alGet(c, "rt-mode")) &&
		(alEqual(tgt, "getenv") || alEqual(tgt, "getauxval"))) {
		c2, st2 := xcbRtExtCall(c, st, tgt, idx, nil)
		if (st2 == nil) {
			return alValues(c2, st, 3, nil)
		} else {
			return alValues(c2, st2, 0, nil)
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": call to unknown target ", alStr(tgt), " (fail closed)")), st, 3, nil)
	}
}

// Tail transfer to an external label (jmp/jcc to "xfn_N" or "rt_x"): the callee's exit is this function's exit.
// Returning transfers require a public balanced stack pointer (sp == 0, matching ret); noreturn abort traps permit
// an active private frame (sp <= 0) while still rejecting an untracked, secret, or above-entry stack pointer.
func xcbTail(c XaiCfgMap, st any, tgt string, idx int64) any {
	spv := xcbReg(st, 4)
	sp := xctSo(spv)
	mfnP := alHas(alGet(c, "mfns"), tgt)
	abortP := xcbRtAbortTgtP(c, tgt)
	if alEqual(tgt, "rt_x64_wr_slow") {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": forbidden tail jump to call-only runtime leaf rt_x64_wr_slow (fail closed)"),
		)
	} else if ((sp == nil) || alTruthy(xctS(spv))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": tail transfer with untracked or secret stack pointer (fail closed)"),
		)
	} else if (sp > 0) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": tail transfer with stack pointer above entry frame (fail closed)"),
		)
	} else if ((!alTruthy(abortP)) && (!(sp == 0))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": tail transfer with unbalanced stack pointer (fail closed)"),
		)
	} else if alTruthy(mfnP) {
		c2, ex := xcbUserCall(c, st, tgt, sp, true, idx)
		return xcbAddExit(c2, ex)
	} else if alTruthy(xcbRtTargetP(c, tgt)) {
		c2, st2 := xcbRtCall(c, st, tgt, idx)
		return xcbAddExit(c2, st2)
	} else {
		return xctViol(c, alCat(xcbWhere(c, idx), ": jump to unknown target ", alStr(tgt), " (fail closed)"))
	}
}

// True when the instructions from i form a declassified result-selection tail: constant/stack moves, frame
// teardown and a ret (following local jumps), with no data-dependent memory access or call (depth-bounded).
func xcbPureTailP(c XaiCfgMap, i int64, n int64) bool {
	iv := alGet(c, "iv")
	ins := func() any { if (i < alLen(iv)) { return alAt(iv, i) }; return nil }()
	op := func() any { if (ins == nil) { return -1 }; return nth(0, ins) }()
	if ((ins == nil) || (n > 32) || (xavListLen(ins) < 1)) {
		return nil
	} else if (op == 21) {
		return true
	} else if ((op == 0) || (op == 4) || (op == 1) || (op == 16) || (op == 150) || (op == 19)) {
		return xcbPureTailP(c, alWrap((i + 1)), alWrap((n + 1)))
	} else if ((op == 2) && (xavListLen(ins) == 4) && (alEqual(nth(2, ins), 5) || alEqual(nth(2, ins), 4))) {
		return xcbPureTailP(c, alWrap((i + 1)), alWrap((n + 1)))
	} else if (((op == 7) || (op == 8)) && (xavListLen(ins) == 2) && alTruthy(xcbLocalTgtP(c, nth(1, ins)))) {
		return xcbPureTailP(c, alGet(alGet(c, "lmap"), nth(1, ins)), alWrap((n + 1)))
	} else {
		return nil
	}
}

// Conditional jump: decided conditions prune an edge; an undecided secret condition is a sink unless the function
// result is declassified and both successors are pure result-selection tails. Enforces canonical condition codes.
func xcbStepJcc(c XaiCfgMap, st any, ins any, idx int64) (any, any, any, any) {
	if (!((xavListLen(ins) == 3) &&
		alTruthy(xcbCcOkP(nth(1, ins))) &&
		alTruthy(xavLblOperandOkP(nth(2, ins))))) {
		return xctViol(
			c,
			alCat(xcbWhere(c, idx), ": invalid x86-64 jcc condition code or operand (fail closed)"),
		), st, 3, nil
	} else {
		fl := xcbFlags(st)
		dec := xcbDecide(nth(1, ins), alAt(fl, 1))
		tgt := nth(2, ins)
		local := xcbLocalTgtP(c, tgt)
		sel := alAnd(
			local,
			func() any {
				return alAnd(
					xctDeclassP(c, alGet(c, "fnname")),
					func() any {
						return alAnd(
							xcbPureTailP(c, alGet(alGet(c, "lmap"), tgt), 0),
							func() any {
								return xcbPureTailP(c, alWrap((idx + 1)), 0)
							},
						)
					},
				)
			},
		)
		cc := xcbCc(nth(1, ins))
		pubO := (pairp(alAt(fl, 1)) &&
			alEqual(alHead(alAt(fl, 1)), "pub-o") &&
			(alEqual(cc, "o") || alEqual(cc, "no")))
		c1 := func() any {
			if ((dec < 0) && alTruthy(alAt(fl, 0)) && (!alTruthy(pubO)) && (!alTruthy(sel))) {
				return xctViol(
					c,
					alCat(xcbWhere(c, idx), ": jcc ", alStr(nth(1, ins)), " on secret RFLAGS (secret branch)"),
				)
			} else {
				return c
			}
		}()
		return xcbJccOut(c, c1, xcbEdgeStates(st, xcbSp(st), cc, fl), ins, idx, dec, tgt, local)
	}
}

// Tighten exclusive unsigned upper bound (slot 12) on registers/slots holding the compared VN when an unsigned
// compare edge proves `0 <=u x < u`, or a signed compare edge proves `x <s u` on an already non-negative `x`.
func xcbUubRefine(st any, sp any, fl any, cc string, takenP bool) any {
	x := alAt(fl, 2)
	k := xcbFlagsK(fl)
	unsU := func() any {
		if (alTruthy(alAt(fl, 0)) || (!pairp(x)) || (k == nil)) {
			return nil
		} else if ((!alTruthy(takenP)) && alEqual(cc, "ae")) {
			return k
		} else if ((!alTruthy(takenP)) && alEqual(cc, "a")) {
			return alWrap((k + 1))
		} else if (alTruthy(takenP) && alEqual(cc, "b")) {
			return k
		} else if (alTruthy(takenP) && alEqual(cc, "be")) {
			return alWrap((k + 1))
		} else {
			return nil
		}
	}()
	sgnU := func() any {
		if ((!(unsU == nil)) || alTruthy(alAt(fl, 0)) || (!pairp(x)) || (k == nil)) {
			return nil
		} else if ((!alTruthy(takenP)) && alEqual(cc, "ge")) {
			return k
		} else if ((!alTruthy(takenP)) && alEqual(cc, "g")) {
			return alWrap((k + 1))
		} else if (alTruthy(takenP) && alEqual(cc, "l")) {
			return k
		} else if (alTruthy(takenP) && alEqual(cc, "le")) {
			return alWrap((k + 1))
		} else {
			return nil
		}
	}()
	u := func() any { if (!(unsU == nil)) { return unsU }; return sgnU }()
	needNn := (unsU == nil)
	if ((u == nil) || (u <= 0)) {
		return st
	} else {
		return xcbVnMap(
			st,
			sp,
			alHead(x),
			func(v any) any {
				if ((!alTruthy(xctS(v))) && alTruthy(xctScalarP(v)) && ((!alTruthy(needNn)) || alTruthy(xctNn(v)))) {
					old := xctUub(v)
					return alPut(xctWithNn(v), 12, func() any { if (numberp(old) && (old < u)) { return old }; return u }())
				} else {
					return v
				}
			},
		)
	}
}

// (fallthrough-state . taken-state) of a conditional branch on canonical cc: unsigned non-negativity and upper-bound
// facts on the edge where x <u n or x <=u n holds plus signed upper bounds (`xcb-ub-refine`) where x < K or x <= K holds.
func xcbEdgeStates(st any, sp any, cc string, fl any) any {
	sg := ((!(alTruthy(alAt(fl, 0)))) && pairp(alAt(fl, 2)) && alEqual(alTail(alAt(fl, 2)), "sgn"))
	return alCons(xcbUubRefine(
		xcbUbRefine(
			xcbFallFacts(
				func() any { if (alTruthy(sg) && alEqual(cc, "s")) { return xcbSgnRefine(st, sp, alHead(alAt(fl, 2))) }; return st }(),
				sp,
				(alEqual(cc, "ae") || alEqual(cc, "a")),
				fl,
			),
			sp,
			fl,
			(alEqual(cc, "ge") || alEqual(cc, "g")),
		),
		sp,
		fl,
		cc,
		nil,
	), xcbUubRefine(
		xcbUbRefine(
			xcbFallFacts(
				func() any { if (alTruthy(sg) && alEqual(cc, "ns")) { return xcbSgnRefine(st, sp, alHead(alAt(fl, 2))) }; return st }(),
				sp,
				(alEqual(cc, "b") || alEqual(cc, "be")),
				fl,
			),
			sp,
			fl,
			(alEqual(cc, "l") || alEqual(cc, "le")),
		),
		sp,
		fl,
		cc,
		true,
	))
}

// Compare right-operand bound recorded in the flags: 2 for a public non-negative fixnum scalar, t for a public
// non-negative scalar, else nil.
func xcbBnd(b any) any {
	if (alTruthy(xctS(b)) || (!(xctRs(b) == nil)) || (!(xctSo(b) == nil))) {
		return nil
	} else if (alTruthy(xctNn(b)) && alTruthy(xctFx(b))) {
		return 2
	} else if alTruthy(xctNn(b)) {
		return true
	} else {
		return nil
	}
}

// Refinement of an edge on which the last public compare x <u n or x <=u n holds (holds-p): x is non-negative when
// n is, and when n is a non-negative fixnum every scalar register or active pure-public slot holding x's VN is too.
func xcbFallFacts(st any, sp any, holdsP bool, fl any) any {
	x := alAt(fl, 2)
	if ((!(alTruthy(alAt(fl, 0)))) &&
		pairp(x) &&
		(alEq(alTail(x), true) || alEqual(alTail(x), 2)) &&
		alTruthy(holdsP)) {
		st1 := []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), alPut(alAt(st, 3), alCat("nn", alHead(x)), true)}
		if alEqual(alTail(x), 2) {
			return xcbVnMap(
				st1,
				sp,
				alHead(x),
				func(v any) any {
					return xctWithNn(alPut(v, 4, true))
				},
			)
		} else {
			return st1
		}
	} else {
		return st
	}
}

// Control result of a conditional jump given its decision and its (fallthrough . taken) edge states.
func xcbJccOut(c0 XaiCfgMap, c1 XaiCfgMap, sts any, ins any, idx int64, dec int64, tgt any, local any) any {
	c := c0
	st := alHead(sts)
	if (dec == 0) {
		return alValues(c1, st, 0, nil)
	} else if (alTruthy(local) && (dec == 1)) {
		return alValues(c1, alTail(sts), 2, alGet(alGet(c, "lmap"), tgt))
	} else if alTruthy(local) {
		return alValues(xcbPropagate(c1, alGet(alGet(c, "lmap"), tgt), alTail(sts)), st, 0, nil)
	} else if stringp(tgt) {
		c2 := xcbTail(c1, alTail(sts), tgt, idx)
		return alValues(c2, st, func() any { if (dec == 1) { return 3 }; return 0 }(), nil)
	} else {
		return alValues(xctViol(c1, alCat(xcbWhere(c, idx), ": jcc to unknown label ", alStr(tgt))), st, 3, nil)
	}
}

// Resolve a list of jump-table target labels to local instruction indices ('bad when any target is unresolved).
func xcbJtblResolve(c XaiCfgMap, tgts []any) any {
	return xavListFold(
		func(acc any, tg any) any {
			k := func() any {
				if numberp(tg) {
					return tg
				} else if (stringp(tg) && alHas(alGet(c, "lmap"), tg)) {
					return tg
				} else if (stringp(tg) && (alLen(tg) > 0) && alTruthy(xavAllDigitsP(tg, 0, alLen(tg)))) {
					return xcbDigits(tg, 0, 0)
				} else {
					return nil
				}
			}()
			if (alEq(acc, alSym("bad")) || (k == nil) || (!(alHas(alGet(c, "lmap"), k)))) {
				return alSym("bad")
			} else {
				return alCons(alGet(alGet(c, "lmap"), k), acc)
			}
		},
		nil,
		tgts,
	)
}

// Jump-table targets (local label names, numeric labels or digit strings) of the current function as instruction
// indices ('bad when any is unresolved).
func xcbJtblIdxs(c XaiCfgMap) any {
	tgts := xavListFold(
		func(acc []any, jt any) []any {
			return xavAppendFast(func() any { if pairp(jt) { return alTail(jt) }; return nil }(), acc)
		},
		nil,
		alGet(c, "jtbls"),
	)
	return xcbJtblResolve(c, tgts)
}

// Instruction indices of the specific jump table tlbl of the current function, or nil/'bad when absent or unresolved.
func xcbJtblIdxsFor(c XaiCfgMap, tlbl string) any {
	tgts := xavListFold(
		func(acc []any, jt any) []any {
			if (pairp(jt) && alEqual(alHead(jt), tlbl)) {
				return xavAppendFast(alTail(jt), acc)
			} else {
				return acc
			}
		},
		nil,
		alGet(c, "jtbls"),
	)
	if (tgts == nil) {
		return nil
	} else {
		return xcbJtblResolve(c, tgts)
	}
}

// Unconditional and indirect control transfers (jmp, jmp-r, call-r, ret). Indirect jmp (op 60) requires the target
// GPR (0..15) to hold a value loaded from an audited jump table of this function.
func xcbStepJmp(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	if (op == 21) {
		if (!(al == 1)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed ret arity (fail closed)")), st, 3, nil)
		} else if ((!(xcbSp(st) == nil)) && (xcbSp(st) == 0)) {
			return alValues(xcbAddExit(c, st), st, 3, nil)
		} else {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": ret with unbalanced or untracked stack (fail closed)")), st, 3, nil)
		}
	} else if ((op == 7) || (op == 8)) {
		if (!((al == 2) && alTruthy(xavLblOperandOkP(nth(1, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid jump target operand (fail closed)")), st, 3, nil)
		} else if alTruthy(xcbLocalTgtP(c, nth(1, ins))) {
			return alValues(c, st, 2, alGet(alGet(c, "lmap"), nth(1, ins)))
		} else if ((op == 7) && stringp(nth(1, ins))) {
			return alValues(xcbTail(c, st, nth(1, ins), idx), st, 3, nil)
		} else {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": jump to unknown target ", alStr(nth(1, ins)), " (fail closed)"),
			), st, 3, nil)
		}
	} else if (op == 59) {
		if (!((al == 2) && alTruthy(xavRegOkP(nth(1, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid target register in indirect call (fail closed)")), st, 3, nil)
		} else {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), func() any { if alTruthy(xctS(xcbReg(st, nth(1, ins)))) { return ": indirect call on secret target register" }; return ": indirect call (unaudited control transfer, fail closed)" }()),
			), st, 3, nil)
		}
	} else if (op == 60) {
		if (!((al == 2) && alTruthy(xavRegOkP(nth(1, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid target register in indirect jmp (fail closed)")), st, 3, nil)
		} else if alTruthy(xctS(xcbReg(st, nth(1, ins)))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": indirect jmp on secret target register")), st, 3, nil)
		} else {
			tlbl := xcbJttOf(st, nth(1, ins))
			js := func() any { if ((tlbl == nil) || alTruthy(alGet(c, "unkwr")) || alHas(alGet(c, "store"), alCat("g:", tlbl))) { return nil }; return xcbJtblIdxsFor(c, tlbl) }()
			if (alEq(js, alSym("bad")) || (js == nil)) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": indirect jmp without audited jump table (fail closed)")), st, 3, nil)
			} else {
				return alValues(xavListFold(
					func(acc XaiCfgMap, j int64) XaiCfgMap {
						return xcbPropagate(acc, j, st)
					},
					c,
					js,
				), st, 3, nil)
			}
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed jump")), st, 3, nil)
	}
}

// rsp-relative ALU forms (sub/add rsp, imm32; and rsp, -8/-16 using tracked entry rsp mod 16, fail closed on unknown/overflow).
func xcbStepRsp(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	sp := xcbSp(st)
	k := nth(2, ins)
	if (!(xavListLen(ins) == 3)) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed rsp arithmetic arity (fail closed)")), st, 3, nil)
	} else if (sp == nil) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": untracked stack pointer (fail closed)")), st, 3, nil)
	} else if (!alTruthy(xavI32OkP(k))) {
		return alValues(xctViol(
			c,
			alCat(xcbWhere(c, idx), ": unmodeled rsp arithmetic: immediate out of x86-64 i32 range (fail closed)"),
		), st, 3, nil)
	} else if ((op == 12) || (op == 11)) {
		nsp := func() any { if (op == 12) { return xcbFxSub(sp, k) }; return xcbFxAdd(sp, k) }()
		if (nsp == nil) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": rsp arithmetic offset overflow (fail closed)")), st, 3, nil)
		} else {
			return alValues(c, xcbSetFlags(xcbSetSp(st, nsp), nil, nil), 0, nil)
		}
	} else if ((op == 31) && ((k == -16) || (k == -8))) {
		m := alGet(c, "spmod")
		if (m == nil) {
			return alValues(xctViol(
				c,
				alCat(xcbWhere(c, idx), ": rsp alignment mask with unknown entry rsp mod 16 (fail closed)"),
			), st, 3, nil)
		} else {
			adj := (alWrap((m + (sp & 15))) & alWrap((0 - alWrap((k + 1)))))
			nsp := xcbFxSub(sp, adj)
			if (nsp == nil) {
				return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": rsp alignment offset underflow (fail closed)")), st, 3, nil)
			} else {
				return alValues(c, xcbSetFlags(xcbSetSp(st, nsp), nil, nil), 0, nil)
			}
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": unmodeled rsp arithmetic (fail closed)")), st, 3, nil)
	}
}

// Dispatch one MIR instruction: (values c st ctl tgt) with ctl 0 fallthrough, 1 conditional edge to tgt plus
// fallthrough, 2 jump to tgt, 3 stop. Unmodeled opcodes fail closed.
func xcbStep(c XaiCfgMap, st any, ins any, idx int64) any {
	op := func() any { if (xavListLen(ins) >= 1) { return alHead(ins) }; return nil }()
	if (!alTruthy(fixnump(op))) {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed or non-numeric MIR opcode")), st, 3, nil)
	} else if (op == 0) {
		return alValues(c, st, 0, nil)
	} else if (((op == 11) || (op == 12) || (op == 31)) && alEqual(nth(1, ins), 4)) {
		return xcbStepRsp(c, st, ins, idx)
	} else if alTruthy(xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 37, 266},
	)) {
		return xcbStepAlu(c, st, ins, idx)
	} else if ((op == 34) || (op == 35) || (op == 36)) {
		return xcbStepShiftK(c, st, ins, idx)
	} else if ((op == 57) || (op == 58) || (op == 67)) {
		return xcbStepShiftCl(c, st, ins, idx)
	} else if ((op == 10) || (op == 22) || (op == 13) || (op == 28) || (op == 263)) {
		return xcbStepCmp(c, st, ins, idx)
	} else if ((op == 29) || (op == 30) || (op == 76) || (op == 140)) {
		return xcbStepFlagUse(c, st, ins, idx)
	} else if alTruthy(xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{1, 4, 14, 56, 141, 145, 148, 163},
	)) {
		return xcbStepMov(c, st, ins, idx)
	} else if alTruthy(xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{52, 61, 62, 63, 64, 65, 66, 238, 69, 77, 78, 189, 137, 138, 207, 139},
	)) {
		return xcbStepUnary(c, st, ins, idx)
	} else if alTruthy(xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{
			2,
			3,
			18,
			19,
			20,
			38,
			39,
			40,
			41,
			42,
			43,
			44,
			187,
			45,
			188,
			190,
			196,
			197,
			210,
			211,
			245,
			246,
			247,
			248,
			81,
			95,
			96,
			97,
			98,
			106,
			107,
			111,
			114,
			115,
			120,
			121,
			122,
			126,
			127,
			128,
			134,
			135,
			136,
			142,
			143,
			144,
			151,
			171,
			261,
		},
	)) {
		return xcbStepMem(c, st, ins, idx)
	} else if alTruthy(xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{15, 16, 17, 70, 71, 150, 180},
	)) {
		return xcbStepGlobal(c, st, ins, idx)
	} else if ((op == 5) || (op == 6)) {
		return xcbStepJcc(c, st, ins, idx)
	} else if (op == 9) {
		return xcbStepCall(c, st, ins, idx)
	} else if alTruthy(xavListAnyP(
		func(x int64) bool {
			return (x == op)
		},
		[]any{7, 8, 21, 59, 60},
	)) {
		return xcbStepJmp(c, st, ins, idx)
	} else if (op == 105) {
		if (xavListLen(ins) == 1) {
			return alValues(c, xcbVzeroupper(st, 0), 0, nil)
		} else {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed vzeroupper arity (fail closed)")), st, 3, nil)
		}
	} else if ((op == 75) || (op == 51)) {
		if (xavListLen(ins) == 1) {
			return alValues(c, st, 0, nil)
		} else {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed nop/align arity (fail closed)")), st, 3, nil)
		}
	} else if ((op == 191) || (op == 267)) {
		al := xavListLen(ins)
		if ((al == 1) || ((al == 2) && alTruthy(fixnump(nth(1, ins))))) {
			return alValues(c, st, 0, nil)
		} else {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed align operand (fail closed)")), st, 3, nil)
		}
	} else if ((op == 54) || (op == 55) || (op == 73)) {
		return xcbStepZcOps(c, st, ins, idx)
	} else if alTruthy(xcbSimdOpP(op)) {
		return xcbStepSimd(c, st, ins, idx)
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": unmodeled MIR opcode ", alStr(op), " (fail closed)")), st, 3, nil)
	}
}

// Extract canonical cross-label GPR equality map from loc (mapping r -> smallest equal GPR rep < r), skipping sp and hp.
func xcbLocEq(loc XctAmap, n int64, sp int64, hp int64) XctAmap {
	return xcbLocEqLoop(loc, 0, n, sp, hp, map[any]any{}, map[any]any{})
}

// Tail loop for xcb-loc-eq: seen maps vn -> smallest GPR holding vn; out maps r -> rep for rep < r.
func xcbLocEqLoop(loc XctAmap, r int64, n int64, sp int64, hp int64, seen XctAmap, out XctAmap) XctAmap {
	if (r >= n) {
		return out
	} else if ((r == sp) || (r == hp)) {
		return xcbLocEqLoop(loc, alWrap((r + 1)), n, sp, hp, seen, out)
	} else {
		vn := alGet(loc, r)
		if (vn == nil) {
			return xcbLocEqLoop(loc, alWrap((r + 1)), n, sp, hp, seen, out)
		} else if alHas(seen, vn) {
			return xcbLocEqLoop(loc, alWrap((r + 1)), n, sp, hp, seen, alPut(out, r, alGet(seen, vn)))
		} else {
			return xcbLocEqLoop(loc, alWrap((r + 1)), n, sp, hp, alPut(seen, vn, r), out)
		}
	}
}

// Canonical representative of GPR r in equality map eq (r itself when absent).
func xcbEqRep(eq XctAmap, r int64) int64 {
	return alNarrow[int64](alMapGetOr(eq, r, r))
}

// Intersection of two canonical GPR equality maps: r1 == r2 holds iff it holds in both a and b.
func xcbEqInter(a XctAmap, b XctAmap, n int64) XctAmap {
	return xcbEqInterLoop(a, b, 0, n, map[any]any{}, map[any]any{})
}

// Tail loop for xcb-eq-inter: groups registers by (rep-in-a, rep-in-b) pair.
func xcbEqInterLoop(a XctAmap, b XctAmap, r int64, n int64, seen XctAmap, out XctAmap) XctAmap {
	if (r >= n) {
		return out
	} else {
		k := alCat(alStr(xcbEqRep(a, r)), ":", alStr(xcbEqRep(b, r)))
		if alHas(seen, k) {
			return xcbEqInterLoop(a, b, alWrap((r + 1)), n, seen, alPut(out, r, alGet(seen, k)))
		} else {
			return xcbEqInterLoop(a, b, alWrap((r + 1)), n, alPut(seen, k, r), out)
		}
	}
}

// Canonical string of a GPR equality map (for fixpoint change detection).
func xcbSerEq(eq XctAmap) string {
	return xavListFold(
		func(acc string, k any) string {
			return alCat(acc, " ", alStr(k), "=", alStr(alGet(eq, k)))
		},
		"",
		mapKeys(eq),
	)
}

// Join state st into the entry state of the label at instruction index j, queueing it when it changed.
func xcbPropagate(c XaiCfgMap, j int64, st any) XaiCfgMap {
	old := alGet(alGet(c, "states"), j)
	a64P := alEqual(alGet(c, "arch"), "a64")
	ngpr := func() any { if alTruthy(a64P) { return 31 }; return 16 }()
	eqIn := xcbLocEq(
		alAt(st, 3),
		ngpr,
		func() any { if alTruthy(a64P) { return 31 }; return 4 }(),
		func() any { if alTruthy(a64P) { return 27 }; return 12 }(),
	)
	oldEq := alMapGetOr(alGet(c, "leq"), j, map[any]any{})
	neq := func() any { if (old == nil) { return eqIn }; return xcbEqInter(oldEq, eqIn, ngpr) }()
	nst := xcbJoin(
		old,
		[]any{alAt(st, 0), alAt(st, 1), alAt(st, 2), map[any]any{}},
		alMapGetOr(c, "spreg", 4),
	)
	if ((!(old == nil)) &&
		alEqual(xcbSer(old), xcbSer(nst)) &&
		alEqual(xcbSerEq(oldEq), xcbSerEq(neq))) {
		return c
	} else {
		return alNarrow[XaiCfgMap](alPut(alPut(alPut(alPut(c, "states", alPut(alGet(c, "states"), j, nst)), "leq", alPut(alGet(c, "leq"), j, neq)), "work", alCons(j, alGet(c, "work"))), "chg", true))
	}
}

// Walk straight-line code from index i with state st until a stop, a jump, or fallthrough into a label.
func xcbWalk(c XaiCfgMap, st any, i int64, start int64) XaiCfgMap {
	iv := alGet(c, "iv")
	if (i >= alLen(iv)) {
		return xctViol(c, alCat("[B] ", alGet(c, "fnname"), ": control falls off the end of the function"))
	} else if ((i > start) && alTruthy(xcbLblP(alAt(iv, i)))) {
		return xcbPropagate(c, i, st)
	} else if ((i == start) && (xavListLen(mapKeys(alAt(st, 3))) == 0)) {
		return xcbWalk(
			c,
			[]any{
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				xcbEntryVns(
					start,
					0,
					alMapGetOr(c, "nregs", 32),
					alMapGetOr(alGet(c, "leq"), start, map[any]any{}),
					map[any]any{},
				),
			},
			i,
			start,
		)
	} else {
		c2, st1, ctl, tgt := func() any { if alEqual(alGet(c, "arch"), "a64") { return xcaStep(c, st, alAt(iv, i), i) }; return xcbStep(c, st, alAt(iv, i), i) }()
		st2 := xcbHpFreshNorm(c, st, xcbSpNorm(c, st, st1), alAt(iv, i), i)
		if (ctl == 0) {
			return xcbWalk(c2, st2, alWrap((i + 1)), start)
		} else if (ctl == 1) {
			return xcbWalk(xcbPropagate(c2, tgt, st2), st2, alWrap((i + 1)), start)
		} else if (ctl == 2) {
			return xcbPropagate(c2, tgt, st2)
		} else {
			return c2
		}
	}
}

// Block-entry value numbers: every register key below n gets a value number unique to this block execution,
// sharing the canonical representative's number for registers proven equal on all paths into start.
func xcbEntryVns(start int64, r int64, n int64, eq XctAmap, m XctAmap) XctAmap {
	if (r >= n) {
		return m
	} else {
		return xcbEntryVns(
			start,
			alWrap((r + 1)),
			n,
			eq,
			alPut(m, r, alCat("e", alStr(start), "r", alStr(xcbEqRep(eq, r)))),
		)
	}
}

// True for a local label instruction: (0 lbl) in x86-64 MIR, (lbl x) in AArch64 MIR.
func xcbLblP(ins any) bool {
	return (pairp(ins) &&
		((numberp(alHead(ins)) && (alHead(ins) == 0)) || alEq(alHead(ins), alSym("lbl"))))
}

// Drain the worklist (bounded; failing to converge is a violation).
func xcbWorkLoop(c XaiCfgMap, n int64) XaiCfgMap {
	w := alGet(c, "work")
	if (w == nil) {
		return c
	} else if (n > 20000) {
		return xctViol(
			alPut(c, "check", true),
			alCat("[B] ", alGet(c, "fnname"), ": taint fixpoint did not converge (fail closed)"),
		)
	} else {
		j := alHead(w)
		c1 := alPut(c, "work", alTail(w))
		return xcbWorkLoop(xcbWalk(c1, alGet(alGet(c1, "states"), j), j, j), alWrap((n + 1)))
	}
}

// Final checking pass: walk every reached label once with violations enabled.
func xcbCheckPass(c XaiCfgMap) XaiCfgMap {
	c1 := alPut(c, "check", true)
	return xavListFold(
		func(acc XaiCfgMap, j any) XaiCfgMap {
			return xcbWalk(acc, alGet(alGet(acc, "states"), j), j, j)
		},
		c1,
		mapKeys(alGet(c1, "states")),
	)
}

// Index local labels of an instruction vector: label -> instruction index.
func xcbIndexLabels(iv any, i int64, m XctAmap) XctAmap {
	if (i >= alLen(iv)) {
		return m
	} else if alTruthy(xcbLblP(alAt(iv, i))) {
		return xcbIndexLabels(iv, alWrap((i + 1)), alPut(m, nth(1, alAt(iv, i)), i))
	} else {
		return xcbIndexLabels(iv, alWrap((i + 1)), m)
	}
}

// Keys of the per-function Level B frame saved around nested calls.
func xcbFrameKeys() XaiStrList {
	return []any{
		"fn",
		"fnname",
		"iv",
		"lmap",
		"jtbls",
		"states",
		"leq",
		"work",
		"exit",
		"chg",
		"check",
		"spmod",
		"almap",
		"altop",
	}
}

// Analyze MIR function lbl from entry state st and entry rsp mod 16 spmod (nil on AArch64 or unknown): (values c exit-state).
func xcbRunFn(c XaiCfgMap, lbl string, st any, spmod any) (any, any) {
	ent := alGet(alGet(c, "mfns"), lbl)
	iv := alApply(vec, nth(4, ent))
	c0 := xctCopyKeys(map[any]any{}, c, xcbFrameKeys())
	almap, altop := xcbBuildAllocaMap(
	c,
	lbl,
	func() any { if numberp(nth(2, ent)) { return nth(2, ent) }; return 0 }(),
	iv,
)
	c1 := alPut(alPut(alPut(alPut(alPut(alPut(alPut(c, "fn", lbl), "fnname", alMapGetOr(alGet(c, "mnames"), lbl, lbl)), "iv", iv), "lmap", xcbIndexLabels(iv, 0, map[any]any{})), "spmod", spmod), "almap", almap), "altop", altop)
	c2 := alPut(alPut(alPut(alPut(alPut(alPut(c1, "jtbls", func() any { if (xavListLen(ent) > 5) { return nth(5, ent) }; return nil }()), "states", alPut(map[any]any{}, 0, st)), "leq", map[any]any{}), "work", []any{0}), "exit", nil), "check", nil)
	c3 := xcbWorkLoop(c2, 0)
	c4 := xcbCheckPass(c3)
	ex := alGet(c4, "exit")
	return xctCopyKeys(c4, c0, xcbFrameKeys()), ex
}

// Widen a register map for call contexts once a function has many contexts.
func xcbWidenMap(m XctAmap) XctAmap {
	return xavListFold(
		func(acc XctAmap, k any) XctAmap {
			return alNarrow[XctAmap](alPut(acc, k, xctWiden(alGet(m, k))))
		},
		map[any]any{},
		mapKeys(m),
	)
}

// Per-round memo/replay key for MIR function lbl, entry alignment spmod, and entry register map regs.
func xcbCallKey(lbl string, spmod any, regs XctAmap) string {
	return alCat(lbl, "|", func() any { if (spmod == nil) { return "u" }; return alStr(spmod) }(), "|", xcbSerMap(regs))
}

// Interprocedural call of MIR function lbl, memoized per round by entry rsp mod 16 and register context (see xct-call-fn).
// Checks exact replay keys in rdone/inprog before widening; once a function reaches 16 contexts, unseen non-ABI
// entry alignments widen to nil while ABI alignment 8 is preserved.
func xcbCallFn(c XaiCfgMap, lbl string, st0 any, spmod0 any) (any, any) {
	key0 := xcbCallKey(lbl, spmod0, alAt(st0, 0))
	if (alHas(alGet(c, "rdone"), key0) || alHas(alGet(c, "inprog"), key0)) {
		return c, alGet(alGet(c, "memo"), key0)
	} else {
		n := alMapGetOr(alGet(c, "nctx"), lbl, 0)
		widenP := (n >= func() any { if alTruthy(alGet(c, "rt-mode")) { return 128 }; return 16 }())
		st := func() any { if alTruthy(widenP) { return []any{xcbWidenMap(alAt(st0, 0)), alAt(st0, 1), alAt(st0, 2), map[any]any{}} }; return st0 }()
		spmod := func() any { if (alTruthy(widenP) && (!(alEqual(spmod0, 8)))) { return nil }; return spmod0 }()
		key := func() any { if alTruthy(widenP) { return xcbCallKey(lbl, spmod, alAt(st, 0)) }; return key0 }()
		if (alTruthy(widenP) && (alHas(alGet(c, "rdone"), key) || alHas(alGet(c, "inprog"), key))) {
			return c, alGet(alGet(c, "memo"), key)
		} else {
			c2, ex := xcbRunFn(
	alPut(alPut(c, "nctx", alPut(alGet(c, "nctx"), lbl, alWrap((n + 1)))), "inprog", alPut(alGet(c, "inprog"), key, true)),
	lbl,
	st,
	spmod,
)
			old := alGet(alGet(c2, "memo"), key)
			c3 := func() any { if (alHas(alGet(c2, "memo"), key) && alEqual(xcbSer(old), xcbSer(ex))) { return c2 }; return alPut(c2, "mchg", true) }()
			return alPut(alPut(alPut(c3, "memo", alPut(alGet(c3, "memo"), key, ex)), "rdone", alPut(alGet(c3, "rdone"), key, true)), "inprog", alDel(alGet(c3, "inprog"), key)), ex
		}
	}
}

// Direct 61-bit stack-coordinate boundary self-test (overflow/underflow/span/rebase/BigInt) wired into --self-test.
func xcbCoordSelftestOkP() bool {
	fmin := -1152921504606846976
	fmax := 1152921504606846975
	fmax7 := 1152921504606846968
	big := alBigInt("18446744073709551600")
	c0 := alPut(alPut(alPut(alPut(xcbArchCtx(xctNewCtx(nil), "x64"), "check", true), "fn", "xfn_u"), "fnname", "xfn_u"), "iv", []any{})
	stMin := xcbSetSp(xcbEntryState(nil, nil), fmin)
	stMax7 := xcbSetSp(xcbEntryState(nil, nil), fmax7)
	spMin := xctMk(nil, 0, 0, nil, nil, nil, fmin)
	spMax := xctMk(nil, 0, 0, nil, nil, nil, fmax)
	sp0_2 := xctMk(nil, 0, 0, nil, nil, nil, 0)
	vImmMin := xcbSoImm(xcbImmAdd(spMin, -16), spMin, -16)
	vImmBig := xcbSoImm(xcbImmAdd(sp0_2, big), sp0_2, big)
	vAsMin := xctAddsub(spMin, xctConst(16), true)
	vAsMax := xctAddsub(spMax, xctConst(1), nil)
	vAsRev := xctAddsub(xctConst(1), spMax, nil)
	rbOvf := alGet(xcbRebase(alPut(map[any]any{}, 3, xctMk(nil, 0, 0, nil, nil, nil, fmax7)), 16, nil), 3)
	rbUnf := alGet(xcbRebase(alPut(map[any]any{}, 3, spMin), -16, nil), 3)
	rbFlr := alGet(xcbRebase(alPut(map[any]any{}, 3, xctMk(nil, 0, 0, nil, nil, nil, -8)), -32, -32), 3)
	rbOk := alGet(xcbRebase(alPut(map[any]any{}, 3, sp0_2), -32, -32), 3)
	ldTop := xcbStackLoad(stMax7, fmax7, fmax7, 8, nil)
	return (alEqual(xcbFxAdd(fmin, 1), -1152921504606846975) &&
		(xcbFxAdd(fmax, 1) == nil) &&
		(xcbFxSub(fmin, 1) == nil) &&
		(xcbFxAdd(big, 1) == nil) &&
		(xcbSpan(fmax7, 8) == nil) &&
		alEqual(xcbSpan(fmax7, 4), []any{fmax7}) &&
		alEqual(xcbSpan(fmin, 8), []any{fmin}) &&
		(xcbSpan(big, 8) == nil) &&
		alTruthy(xctS(ldTop)) &&
		alHas(xctRs(ldTop), "unk") &&
		(xctSo(vImmMin) == nil) &&
		alHas(xctRs(vImmMin), "unk") &&
		(xctSo(vImmBig) == nil) &&
		alHas(xctRs(vImmBig), "unk") &&
		(xctSo(vAsMin) == nil) &&
		alHas(xctRs(vAsMin), "unk") &&
		(xctSo(vAsMax) == nil) &&
		alHas(xctRs(vAsMax), "unk") &&
		(xctSo(vAsRev) == nil) &&
		alHas(xctRs(vAsRev), "unk") &&
		(xctSo(rbOvf) == nil) &&
		alHas(xctRs(rbOvf), "unk") &&
		(xctSo(rbUnf) == nil) &&
		alHas(xctRs(rbUnf), "unk") &&
		(xctSo(rbFlr) == nil) &&
		alHas(xctRs(rbFlr), "unk") &&
		alEqual(xctSo(rbOk), -32) &&
		alTruthy(xcbCoordStepSelftestOkP(c0, stMin, stMax7, fmin)) &&
		alTruthy(xcbUnopSelftestOkP()))
}

// Direct unit checks for l.tag (unaligned secret pointer + invalid immediate 0/7/arity) and l.fix.word without tag0.
// local
func xcbUnopSelftestOkP() bool {
	rs := alPut(map[any]any{}, "r0", true)
	c0 := alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(xctNewCtx(nil), "check", true), "fn", "u"), "blk", "e"), "vals", alPut(alPut(alPut(map[any]any{}, "pu", xctMk(true, 0, 0, nil, nil, rs, nil)), "pa", xctWithPo(xctMk(nil, 7, 0, nil, nil, rs, nil), 0)), "ks", xctSec())), "loc", map[any]any{}), "cdefs", map[any]any{}), "facts", map[any]any{}), "tys", map[any]any{})
	c1 := xctEvalUnop(c0, "l.tag", "vu", []any{alSym("pu"), []any{alSym("i"), 1}}, nil)
	vu := alGet(alGet(c1, "vals"), "vu")
	c2 := xctEvalUnop(c0, "l.tag", "va", []any{alSym("pa"), []any{alSym("i"), 5}}, nil)
	va := alGet(alGet(c2, "vals"), "va")
	c3 := xctEvalUnop(c0, "l.tag", "vb0", []any{alSym("pa"), []any{alSym("i"), 0}}, nil)
	c4 := xctEvalUnop(c0, "l.tag", "vb7", []any{alSym("pa"), []any{alSym("i"), 7}}, nil)
	c5 := xctEvalUnop(c0, "l.tag", "vba", []any{alSym("pa")}, nil)
	c6 := xctEvalUnop(c0, "l.fix.word", "fw0", []any{alSym("ks")}, nil)
	fw0 := alGet(alGet(c6, "vals"), "fw0")
	c7 := xctEvalUnop(
		c0,
		"l.fix.word",
		"fw1",
		[]any{alSym("ks")},
		[]any{[]any{alSym("attr"), alSym("tag0"), true}},
	)
	return ((!(vu == nil)) &&
		alTruthy(xctS(vu)) &&
		(xctLow3(vu) == -1) &&
		alHas(xctRs(vu), "r0") &&
		(!(va == nil)) &&
		(!alTruthy(xctS(va))) &&
		(xctLow3(va) == 5) &&
		alEqual(xctPo(va), 5) &&
		pairp(alGet(c3, "viol")) &&
		pairp(alGet(c4, "viol")) &&
		pairp(alGet(c5, "viol")) &&
		(!(fw0 == nil)) &&
		alTruthy(xctS(fw0)) &&
		(xctLow3(fw0) == 0) &&
		(alGet(alGet(c6, "loc"), "fw0") == nil) &&
		alEqual(alGet(alGet(c7, "loc"), "fw1"), "ks"))
}

// Step-level 61-bit coordinate fail-closed unit checks for store, load, push/pop, rsp ALU/lea/align, and call/user-call.
// local
func xcbCoordStepSelftestOkP(c0 XaiCfgMap, stMin any, stMax7 any, fmin int64) bool {
	stMinR6 := xcbSet(stMin, 6, xctConst(16))
	stMax7R6 := xcbSet(stMax7, 6, xctConst(0))
	cs, _ := xcbStoreVn(c0, stMax7, 4, -1, 0, 8, xctSec(), nil, 0)
	cl, vl := xcbLoad(c0, stMax7, 4, -1, 8, 8, nil, 0)
	cp, _, _, _ := xcbStepStack(c0, stMin, []any{18, 0}, 0)
	co, _, _, _ := xcbStepStack(c0, stMax7, []any{19, 0}, 0)
	cr, _, _, _ := xcbStepRsp(c0, stMin, []any{12, 4, 16}, 0)
	ca, _, _, _ := xcbStepRsp(c0, stMin, []any{31, 4, -16}, 0)
	cm, _, _, _ := xcbStepMov(c0, stMin, []any{14, 4, 4, -16}, 0)
	cx, _, _, _ := xcbStepMov(c0, stMax7R6, []any{148, 4, 4, 6, 0, 16}, 0)
	cd, _, _, _ := xcbStepAlu(c0, stMinR6, []any{24, 4, 6}, 0)
	cc, _, _, _ := xcbStepCall(c0, stMin, []any{9, "xfn_u"}, 0)
	cu, _ := xcbUserCall(c0, stMin, "xfn_u", fmin, nil, 0)
	return (pairp(alGet(cs, "viol")) &&
		pairp(alGet(cl, "viol")) &&
		alTruthy(xctS(vl)) &&
		pairp(alGet(cp, "viol")) &&
		pairp(alGet(co, "viol")) &&
		pairp(alGet(cr, "viol")) &&
		pairp(alGet(ca, "viol")) &&
		pairp(alGet(cm, "viol")) &&
		pairp(alGet(cx, "viol")) &&
		pairp(alGet(cd, "viol")) &&
		pairp(alGet(cc, "viol")) &&
		pairp(alGet(cu, "viol")))
}

// Run Level B rounds until the region store, TCB map and call summaries are stable (bounded).
func xcbRounds(c XaiCfgMap, lbl string, st any, n int64) XaiCfgMap {
	sv := alMapGetOr(c, "sver", 0)
	gs0 := xcbSerMap(alGet(c, "gs"))
	c1 := alPut(alPut(alPut(alPut(alPut(alPut(c, "viol", nil), "vseen", map[any]any{}), "rdone", map[any]any{}), "mchg", nil), "inprog", map[any]any{}), "nctx", map[any]any{})
	c2, ex := xcbCallFn(c1, lbl, st, alGet(c1, "spmod"))
	if ((!(alTruthy(alGet(c2, "mchg")))) &&
		(sv == alMapGetOr(c2, "sver", 0)) &&
		alEqual(gs0, xcbSerMap(alGet(c2, "gs")))) {
		return xctNoretCheck(c2, alCat("[B] ", lbl), ex)
	} else if (n > 40) {
		return alNarrow[XaiCfgMap](alPut(c2, "viol", alCons(alCat("[B] ", lbl, ": interprocedural taint rounds did not converge (fail closed)"), alGet(c2, "viol"))))
	} else {
		return xcbRounds(c2, lbl, st, alWrap((n + 1)))
	}
}

// True when AIR-L parameter descriptor p has floating-point type f64 or f32 (passed in xmm/v registers).
func xcbFpParamP(p any) bool {
	ty := func() any { if (pairp(p) && pairp(alTail(p))) { return xavAirTypeStr(nth(1, p)) }; return "unknown" }()
	return (alEqual(ty, "f64") || alEqual(ty, "f32"))
}

// Bind argument values into GPRs (grs) and FP registers (frs) according to AIR-L parameter types ps
// (or positionally into grs when ps is nil, for raw MIR tests without AIR-L).
func xcbBindTypedArgs(regs XctAmap, grs []any, frs []any, ps any, avs []any) XctAmap {
	if (avs == nil) {
		return regs
	} else if (pairp(ps) && alTruthy(xcbFpParamP(alHead(ps)))) {
		if (frs == nil) {
			return regs
		} else {
			return xcbBindTypedArgs(
				alPut(regs, alHead(frs), alHead(avs)),
				grs,
				alTail(frs),
				alTail(ps),
				alTail(avs),
			)
		}
	} else if (grs == nil) {
		return regs
	} else {
		return xcbBindTypedArgs(
			alPut(regs, alHead(grs), alHead(avs)),
			alTail(grs),
			frs,
			func() any { if pairp(ps) { return alTail(ps) }; return nil }(),
			alTail(avs),
		)
	}
}

// True when any parameter in ps has type f64/f32 and exceeds the register-passed FP or GPR argument count.
func xcbMixedOverflowP(ps any, nreg int64, ng int64, nf int64) bool {
	if (ps == nil) {
		return ((nf > 8) || ((nf > 0) && (ng > nreg)))
	} else if alTruthy(xcbFpParamP(alHead(ps))) {
		return xcbMixedOverflowP(alTail(ps), nreg, ng, alWrap((nf + 1)))
	} else {
		return xcbMixedOverflowP(alTail(ps), nreg, alWrap((ng + 1)), nf)
	}
}

// Entry register file: integer arguments in rdi..r9 and FP arguments in xmm0..xmm7 (keys 16..23) according to AIR-L
// parameter types (positional GPRs when ps is nil), r12 pinned heap, every other register and ymm upper lane public,
// rsp at offset 0, caller-owned RFLAGS start secret/undefined, "tcself" (gs:[0] holds the TCB address) and empty "sbfree".
func xcbEntryState(avs []any, ps any) any {
	regs0 := xavListFold(
		func(acc XctAmap, r int64) XctAmap {
			return alNarrow[XctAmap](alPut(acc, r, xctPub()))
		},
		map[any]any{},
		[]any{
			0,
			1,
			2,
			3,
			5,
			6,
			7,
			8,
			9,
			10,
			11,
			12,
			13,
			14,
			15,
			16,
			17,
			18,
			19,
			20,
			21,
			22,
			23,
			24,
			25,
			26,
			27,
			28,
			29,
			30,
			31,
		},
	)
	regs := xcbEntryYhLoop(0, regs0)
	argr := []any{7, 6, 2, 1, 8, 9}
	fpr := []any{16, 17, 18, 19, 20, 21, 22, 23}
	regs2 := xcbBindTypedArgs(regs, argr, fpr, ps, avs)
	return []any{
		alPut(alPut(alPut(alPut(regs2, 12, xctHpEntryAv()), 4, xctMk(nil, 0, 0, nil, nil, nil, 0)), "tcself", xcaTcAv()), "sbfree", xcbSbfree0()),
		[]any{true, nil, nil},
		map[any]any{},
		map[any]any{},
	}
}

// Seed public upper 128-bit lanes "yh0".."yh15" for ymm0..ymm15 in the x86-64 entry register map.
func xcbEntryYhLoop(k int64, m XctAmap) XctAmap {
	if (k >= 16) {
		return m
	} else {
		return xcbEntryYhLoop(alWrap((k + 1)), alPut(m, xcbYhKey(k), xctPub()))
	}
}

// Place argument values into argument registers.
func xcbBindArgRegs(regs XctAmap, rs []any, avs []any) XctAmap {
	if ((rs == nil) || (avs == nil)) {
		return regs
	} else {
		return xcbBindArgRegs(alPut(regs, alHead(rs), alHead(avs)), alTail(rs), alTail(avs))
	}
}

// Index MIR entries by label and map labels to AIR-L function names by position: (values mfns mnames labels).
func xcbIndexMir(mir []any, lnames []any, m XaiCfgMap, nm XaiCfgMap, labels []any) (any, any, any) {
	if (mir == nil) {
		return m, nm, reverse(labels)
	} else {
		e := alHead(mir)
		lbl := func() any { if pairp(e) { return nth(0, e) }; return nil }()
		if (!stringp(lbl)) {
			return xcbIndexMir(
				alTail(mir),
				func() any { if pairp(lnames) { return alTail(lnames) }; return nil }(),
				m,
				nm,
				labels,
			)
		} else {
			return xcbIndexMir(
				alTail(mir),
				func() any { if pairp(lnames) { return alTail(lnames) }; return nil }(),
				alPut(m, lbl, e),
				func() any { if pairp(lnames) { return alPut(nm, lbl, alHead(lnames)) }; return nm }(),
				alCons(lbl, labels),
			)
		}
	}
}

// Validate one secondary (non-entry) instruction label against the structural verifier's local-label admission rules.
// local
func xcbAdmitSecLblErr(fn string, idx int64, l any, arch string) *string {
	if alTruthy(fixnump(l)) {
		return nil
	} else if (!(stringp(l) && (alLen(l) > 0))) {
		return alCat(fn, "@", alStr(idx), ": malformed MIR label definition")
	} else if alTruthy(xavStrStartsWithP(l, "rt_")) {
		return alCat(fn, "@", alStr(idx), ": forbidden rt_* label definition in MIR: ", l)
	} else if alTruthy(xavAmirRtReservedLblP(l)) {
		return alCat(fn, "@", alStr(idx), ": forbidden label definition in a runtime-reserved namespace: ", l)
	} else if alTruthy(xavStrContainsP(l, "#")) {
		return alCat(fn, "@", alStr(idx), ": forbidden label definition outside local code namespaces: ", l)
	} else if alEqual(arch, "a64") {
		if alTruthy(xavA64LocalLblP(l)) {
			return nil
		} else {
			return alCat(fn, "@", alStr(idx), ": forbidden label definition outside local code namespaces: ", l)
		}
	} else {
		if alTruthy(xavAmirTextLblOkP(l, nil)) {
			return nil
		} else {
			return alCat(fn, "@", alStr(idx), ": forbidden label definition outside local code namespaces: ", l)
		}
	}
}

// Validate all label definitions in one MIR function's instruction stream and record string labels into mlbls.
// Returns (values ok-p err owners mlbls).
// local
func xcbAdmitInstLbls(insts any, idx int64, entryIdx int64, fn string, arch string, fnSeen XaiStrSet, owners XaiStrStrMap, mlbls XaiStrSet) (any, any, any, any) {
	if (insts == nil) {
		return true, nil, owners, mlbls
	} else {
		ins := alHead(insts)
		x64Lbl := (pairp(ins) && numberp(alHead(ins)) && (alHead(ins) == 0))
		a64Lbl := (pairp(ins) && alEq(alHead(ins), alSym("lbl")))
		if (!(alTruthy(x64Lbl) || alTruthy(a64Lbl))) {
			return xcbAdmitInstLbls(alTail(insts), alWrap((idx + 1)), entryIdx, fn, arch, fnSeen, owners, mlbls)
		} else if alTruthy(func() any { if alEqual(arch, "a64") { return x64Lbl }; return a64Lbl }()) {
			return nil, alCat(fn, "@", alStr(idx), ": mismatched MIR label opcode for ", arch), owners, mlbls
		} else if (!((xavListLen(ins) == 2) && alTruthy(xavLblOperandOkP(nth(1, ins))))) {
			return nil, alCat(fn, "@", alStr(idx), ": malformed MIR label definition"), owners, mlbls
		} else {
			l := nth(1, ins)
			k := xavLblKey(l)
			if (idx == entryIdx) {
				return xcbAdmitInstLbls(
					alTail(insts),
					alWrap((idx + 1)),
					entryIdx,
					fn,
					arch,
					alPut(fnSeen, k, true),
					owners,
					mlbls,
				)
			} else {
				se := xcbAdmitSecLblErr(fn, idx, l, arch)
				if (!(se == nil)) {
					return nil, se, owners, mlbls
				} else if alHas(fnSeen, k) {
					return nil, alCat(fn, "@", alStr(idx), ": duplicate label definition ", alStr(l)), owners, mlbls
				} else if alHas(owners, k) {
					return nil, alCat(fn, "@", alStr(idx), ": duplicate MIR label definition ", alStr(l), " (already defined by ", alGet(owners, k), ")"), owners, mlbls
				} else {
					return xcbAdmitInstLbls(
						alTail(insts),
						alWrap((idx + 1)),
						entryIdx,
						fn,
						arch,
						alPut(fnSeen, k, true),
						alPut(owners, k, fn),
						func() any { if stringp(l) { return alPut(mlbls, l, true) }; return mlbls }(),
					)
				}
			}
		}
	}
}

// Validate optional jump-table metadata labels in a MIR function entry (must be unique xjtbl_* names, never rt_*).
// local
func xcbAdmitJtbls(jtbls any, fn string, owners XaiStrStrMap, mlbls XaiStrSet) any {
	if (jtbls == nil) {
		return alValues(true, nil, owners, mlbls)
	} else if (!pairp(jtbls)) {
		return alValues(nil, alCat(fn, ": malformed MIR jump-table metadata"), owners, mlbls)
	} else {
		jt := alHead(jtbls)
		if (!(pairp(jt) && (xavListLen(jt) >= 2) && stringp(alHead(jt)) && (alLen(alHead(jt)) > 0))) {
			return alValues(nil, alCat(fn, ": malformed MIR jump-table entry"), owners, mlbls)
		} else if alTruthy(xavStrStartsWithP(alHead(jt), "rt_")) {
			return alValues(nil, alCat(fn, ": forbidden rt_* jump-table label in MIR: ", alHead(jt)), owners, mlbls)
		} else if (!(alTruthy(xavStrStartsWithP(alHead(jt), "xjtbl_")))) {
			return alValues(nil, alCat(fn, ": forbidden MIR jump-table label outside xjtbl_ namespace: ", alHead(jt)), owners, mlbls)
		} else if alHas(owners, alHead(jt)) {
			return alValues(nil, alCat(fn, ": duplicate MIR label definition ", alHead(jt), " (already defined by ", alGet(owners, alHead(jt)), ")"), owners, mlbls)
		} else {
			return xcbAdmitJtbls(alTail(jtbls), fn, alPut(owners, alHead(jt), fn), alPut(mlbls, alHead(jt), true))
		}
	}
}

// Validate entry and secondary label definitions across every MIR function in mir: (values ok-p err mlbls).
// local
func xcbAdmitMirLoop(mir any, arch string, rtMode bool, owners XaiStrStrMap, mlbls XaiStrSet) (any, any, any) {
	if (mir == nil) {
		return true, nil, mlbls
	} else {
		e := alHead(mir)
		if (!(pairp(e) &&
			(xavListLen(e) >= 5) &&
			stringp(nth(0, e)) &&
			(alLen(nth(0, e)) > 0) &&
			pairp(nth(4, e)) &&
			(xavListLen(nth(4, e)) > 0))) {
			return nil, "malformed MIR function entry", mlbls
		} else {
			fn := nth(0, e)
			insts := nth(4, e)
			jtbls := func() any { if (xavListLen(e) > 5) { return nth(5, e) }; return nil }()
			i0 := alHead(insts)
			hasAlign := alAnd(
				pairp(i0),
				func() any {
					return alAnd(
						pairp(alTail(insts)),
						func() any {
							return func() any { if alEqual(arch, "a64") { return alEq(alHead(i0), alSym("align32")) }; return (numberp(alHead(i0)) && ((alHead(i0) == 191) || (alHead(i0) == 267))) }()
						},
					)
				},
			)
			entryIdx := func() any { if alTruthy(hasAlign) { return 1 }; return 0 }()
			entryIns := func() any { if alTruthy(hasAlign) { return alHead(alTail(insts)) }; return i0 }()
			entryOk := alAnd(
				pairp(entryIns),
				func() any {
					return alAnd(
						(xavListLen(entryIns) == 2),
						func() any {
							return alAnd(
								func() any { if alEqual(arch, "a64") { return alEq(alHead(entryIns), alSym("lbl")) }; return (numberp(alHead(entryIns)) && (alHead(entryIns) == 0)) }(),
								func() any {
									return alEqual(nth(1, entryIns), fn)
								},
							)
						},
					)
				},
			)
			if ((!alTruthy(rtMode)) && alTruthy(xavStrStartsWithP(fn, "rt_"))) {
				return nil, alCat("forbidden rt_* function label in MIR: ", fn), mlbls
			} else if (alTruthy(xavAmirRtReservedLblP(fn)) || alTruthy(xavAmirRtTrampCodeLblP(fn))) {
				return nil, alCat("forbidden reserved function label in MIR: ", fn), mlbls
			} else if ((!alTruthy(rtMode)) && (!(alTruthy(xavA64FnLblOkP(fn, nil))))) {
				return nil, alCat("forbidden MIR function label outside user code namespaces: ", fn), mlbls
			} else if (alTruthy(rtMode) &&
				(!(alTruthy(xavStrStartsWithP(fn, "rt_")))) &&
				(!(alTruthy(xavA64FnLblOkP(fn, nil))))) {
				return nil, alCat("forbidden MIR function label outside user/rt_ namespaces: ", fn), mlbls
			} else if alHas(owners, fn) {
				return nil, alCat("duplicate MIR function label: ", fn), mlbls
			} else if (!alTruthy(entryOk)) {
				return nil, alCat(fn, ": MIR function must start with its entry label"), mlbls
			} else {
				ok1, err1, owners1, mlbls1 := xcbAdmitInstLbls(
	insts,
	0,
	entryIdx,
	fn,
	arch,
	map[any]any{},
	alPut(owners, fn, fn),
	alPut(mlbls, fn, true),
)
				if (ok1 == nil) {
					return nil, err1, mlbls1
				} else {
					ok2, err2, owners2, mlbls2 := xcbAdmitJtbls(jtbls, fn, owners1, mlbls1)
					if (ok2 == nil) {
						return nil, err2, mlbls2
					} else {
						return xcbAdmitMirLoop(alTail(mir), arch, rtMode, owners2, mlbls2)
					}
				}
			}
		}
	}
}

// Structural-verifier-aligned MIR label admission pre-pass over all functions in mir (`rt-mode` allows `rt_*` entries).
func xcbAdmitMirLabelsOpts(mir any, arch string, rtMode bool) (any, any, any) {
	if ((!(mir == nil)) && (xavListLen(mir) < 0)) {
		return nil, "malformed MIR function list", map[any]any{}
	} else {
		return xcbAdmitMirLoop(mir, arch, rtMode, map[any]any{}, map[any]any{})
	}
}

// Structural-verifier-aligned MIR label admission pre-pass over all functions in mir: rejects rt_*, reserved,
// non-local secondary, and duplicate label definitions anywhere in the module, returning (values ok-p err mlbls).
func xcbAdmitMirLabels(mir any, arch string) any {
	return xcbAdmitMirLabelsOpts(mir, arch, nil)
}

// Level B entry point over a dump's MIR list with explicit `rt-mode`: (values ok-p message violations).
func xcbCheckMirOpts(lmod any, mir []any, want string, idxs []any, ovr XctAmap, declass []any, rtTbls []any, arch string, rtMode bool) (any, any, any) {
	okl, lerr, mlbls := xcbAdmitMirLabelsOpts(mir, arch, rtMode)
	if (okl == nil) {
		return nil, lerr, nil
	} else {
		okf, fns, lnames, _ := xctIndexFuncs(
	func() any { if pairp(lmod) { return alTail(lmod) }; return nil }(),
	map[any]any{},
	nil,
)
		mfns, mnames, labels := xcbIndexMir(
	mir,
	func() any { if alTruthy(okf) { return lnames }; return nil }(),
	map[any]any{},
	map[any]any{},
	nil,
)
		byAir, rerr := func() any { if (alTruthy(okf) && (!(lnames == nil))) { return xctResolveName(lnames, want) }; return alValues(nil, nil) }()
		lbl := func() any {
			if alHas(mfns, want) {
				return want
			} else if (byAir == nil) {
				return nil
			} else {
				return xavListFold(
					func(acc any, l any) any {
						if alEqual(alGet(mnames, l), byAir) {
							return l
						} else {
							return acc
						}
					},
					nil,
					labels,
				)
			}
		}()
		f := func() any { if (byAir == nil) { return nil }; return alGet(fns, byAir) }()
		kinds := func() any {
			if (f == nil) {
				return xcbRawKinds(idxs)
			} else {
				return reverse(
					xavListFold(
						func(acc []any, p any) []any {
							return alCons(xctParamKind(p), acc)
						},
						nil,
						nth(2, f),
					),
				)
			}
		}()
		if (lbl == nil) {
			return nil, func() any { if (rerr == nil) { return alCat("MIR function not found: ", want) }; return rerr }(), nil
		} else if ((!(byAir == nil)) && (!(xavListLen(labels) == xavListLen(lnames)))) {
			return nil, alCat("AIR-L/MIR function count mismatch (", alStr(xavListLen(lnames)), " vs ", alStr(xavListLen(labels)), "): cannot map ", want, " to its MIR label"), nil
		} else if ((!(f == nil)) && alTruthy(xcbMixedOverflowP(nth(2, f), xcbNreg(arch), 0, 0))) {
			return nil, alCat(want, ": mixed FP/GPR signature overflows register arguments (not modeled at Level B)"), nil
		} else if (alTruthy(xavListAnyP(
				func(i any) bool {
					return (i >= xcbNreg(arch))
				},
				idxs,
			)) &&
			((f == nil) || (!(alTruthy(xcbGprParamsP(nth(2, f))))))) {
			return nil, alCat(want, ": secret parameter index >= ", alStr(xcbNreg(arch)), " without integer-only AIR-L parameters (stack-passed arguments are not modeled at Level B)"), nil
		} else if alTruthy(xavListAnyP(
			func(i any) bool {
				return (i >= xavListLen(kinds))
			},
			idxs,
		)) {
			return nil, alCat(want, ": secret parameter index out of range"), nil
		} else {
			c0 := xctHpInit(
				xcbArchCtx(
					alPut(alPut(alPut(alPut(alPut(alPut(alPut(xctNewCtx(declass), "rt-mode", rtMode), "afns", func() any { if alTruthy(okf) { return fns }; return map[any]any{} }()), "mfns", mfns), "mnames", mnames), "mlbls", mlbls), "rt", rtTbls), "gs", map[any]any{}),
					arch,
				),
			)
			ps := func() any { if (f == nil) { return nil }; return nth(2, f) }()
			c1a, avs := xctEntryArgsLoop(c0, kinds, 0, idxs, ovr, nil)
			c1 := xcbSeedExtraArgs(c1a, avs, 0, xcbNreg(arch))
			est := func() any { if alEqual(arch, "a64") { return xcaEntryState(avs, ps) }; return xcbEntryState(avs, ps) }()
			viols := reverse(alGet(xcbRounds(c1, lbl, xcbSeedTcArgs(est, avs, 0, xcbNreg(arch)), 0), "viol"))
			return (viols == nil), func() any { if (viols == nil) { return "OK" }; return alHead(viols) }(), viols
		}
	}
}

// Level B entry point over a dump's MIR list: (values ok-p message violations).
func xcbCheckMir(lmod any, mir []any, want string, idxs []any, ovr XctAmap, declass []any, rtTbls []any, arch string) any {
	return xcbCheckMirOpts(lmod, mir, want, idxs, ovr, declass, rtTbls, arch, nil)
}

// Number of register-passed integer arguments: six on x86-64 (rdi..r9), eight on AArch64 (x0..x7).
func xcbNreg(arch string) int64 {
	if alEqual(arch, "a64") {
		return 8
	} else {
		return 6
	}
}

// True when every AIR-L parameter travels in a general-purpose register or extra-argument word (val, i64 or ptr),
// so argument i >= nreg sits at extra-argument index i - nreg (FP/SIMD parameters use their own registers).
func xcbGprParamsP(ps any) bool {
	return xavListAllP(
		func(p any) bool {
			ty := func() any { if (pairp(p) && pairp(alTail(p))) { return xavAirTypeStr(nth(1, p)) }; return "unknown" }()
			return (alEqual(ty, "val") || alEqual(ty, "i64") || alEqual(ty, "ptr"))
		},
		ps,
	)
}

// Seed the entry function's arguments past the register limit into the thread-context extra-argument words
// gs:[512 + 8 (i - nreg)], where the caller stores them (boxed) and the callee prologue reloads them.
func xcbSeedExtraArgs(c XaiCfgMap, avs []any, i int64, nreg int64) XaiCfgMap {
	if (avs == nil) {
		return c
	} else if (i < nreg) {
		return xcbSeedExtraArgs(c, alTail(avs), alWrap((i + 1)), nreg)
	} else {
		return xcbSeedExtraArgs(
			alPut(c, "gs", alPut(alGet(c, "gs"), alWrap((512 + alWrap((8 * alWrap((i - nreg)))))), alHead(avs))),
			alTail(avs),
			alWrap((i + 1)),
			nreg,
		)
	}
}

// Record the target architecture in a Level B context: AArch64 keys sp as register 31 and V0..V31 as 32..63;
// x86-64 seeds top-level SysV entry alignment rsp == 8 mod 16 in "spmod".
func xcbArchCtx(c XaiCfgMap, arch string) XaiCfgMap {
	if alEqual(arch, "a64") {
		return alNarrow[XaiCfgMap](alPut(alPut(alPut(c, "arch", "a64"), "spreg", 31), "nregs", 64))
	} else {
		return alNarrow[XaiCfgMap](alPut(alPut(c, "arch", "x64"), "spmod", 8))
	}
}

// Decimal value of the digit string s from i, returning nil on 61-bit fixnum overflow so callers fail closed.
func xcbDigits(s string, i int64, acc int64) *int64 {
	if (i >= alLen(s)) {
		return acc
	} else {
		d := alWrap((alAt(s, i) - 48))
		if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
			return nil
		} else {
			return xcbDigits(s, alWrap((i + 1)), alWrap((alWrap((acc * 10)) + d)))
		}
	}
}

// Parameter kinds for a MIR-only check: raw scalars up to the largest secret index.
func xcbRawKinds(idxs []any) XaiStrList {
	mx := xavListFold(
		func(acc int64, i int64) int64 {
			if (i > acc) {
				return i
			} else {
				return acc
			}
		},
		-1,
		idxs,
	)
	return xcbRawKindsLoop(alWrap((mx + 1)), nil)
}

// n copies of "raw".
func xcbRawKindsLoop(n int64, acc XaiStrList) XaiStrList {
	if (n <= 0) {
		return acc
	} else {
		return xcbRawKindsLoop(alWrap((n - 1)), alCons("raw", acc))
	}
}

// Read and parse a dump file into its single top-level form: (values ok form err).
// !caps: (!fs-ro !try)
func xcbReadDump(path string) (any, any, any) {
	if (!alTruthy(xavFileExistsP(path))) {
		return nil, nil, alCat("dump file not found: ", path)
	} else {
		rf := xaTry(
			func() string {
				return readFile(path)
			},
		)
		if (!(vecp(rf) && alEq(alAt(rf, 0), alSym("ok")))) {
			return nil, nil, alCat("cannot read ", path)
		} else {
			pr := xaTry(
				func() any {
					return parseLisp(alAt(rf, 1))
				},
			)
			if (!(vecp(pr) && alEq(alAt(pr, 0), alSym("ok")))) {
				return nil, nil, alCat("parse error in ", path, ": ", alStr(alAt(pr, 1)))
			} else if ((alAt(pr, 1) == nil) || (!(alTail(alAt(pr, 1)) == nil))) {
				return nil, nil, alCat("expected exactly one form in ", path)
			} else {
				return true, alHead(alAt(pr, 1)), nil
			}
		}
	}
}

// Split a dump form into (values ok lmod mir err arch): an x86-64 (xa-air-mir-dump ...), an AArch64
// (xa-air-a64-mir-dump ...) or a bare (air-module ...); arch is "x64" or "a64" and selects the Level B MIR model. A
// `-v2` root (xav-mir-dump-root-info) must carry the evidence element on every entry, which is then stripped.
func xcbSplitDump(form any) any {
	ri := func() any { if pairp(form) { return xavMirDumpRootInfo(alHead(form)) }; return nil }()
	if (!pairp(form)) {
		return alValues(nil, nil, nil, "dump root must be a list", "x64")
	} else if alEqual(xavAirId(alHead(form)), "air-module") {
		return alValues(true, form, nil, nil, "x64")
	} else if (pairp(ri) && alEqual(alHead(ri), "x64") && (xavListLen(form) == 6)) {
		return alValues(nil, nil, nil, "rt-air-v1 requires linked-image verification with --image", "x64")
	} else if (pairp(ri) && alTruthy(xavMirDumpLenOkP(ri, form))) {
		ee := xavMirDumpEvErr(nth(1, ri), nth(4, form))
		if (ee == nil) {
			return alValues(true, nth(3, form), xavMirDumpStripEvFns(nth(4, form)), nil, nth(0, ri))
		} else {
			return alValues(nil, nil, nil, ee, nth(0, ri))
		}
	} else {
		return alValues(nil, nil, nil, "unknown dump head (expected xa-air-mir-dump, xa-air-a64-mir-dump or air-module)", "x64")
	}
}

// Check one spec against one parsed dump at the requested levels: (values ok-p report-lines). Runs structural AIR
// type/dominance verification first whenever an AIR-L module is present (unless already verified by xcb-run-dump).
func xcbCheckForm(form any, spec string, tag string, level string, declass []any, rtTbls []any) any {
	return xcbCheckFormPre(form, spec, tag, level, declass, rtTbls, nil, nil, nil)
}

// Core implementation of xcb-check-form; air-verified-p/air-err reuse one xav-air-verify-mod-ex run across specs of one dump.
func xcbCheckFormPre(form any, spec string, tag string, level string, declass []any, rtTbls []any, airVerifiedP bool, airErr any, rtMode bool) any {
	oks, fname, idxs, ovr, serr := xctParseSpec(spec)
	okd, lmod, mir, derr, arch := xcbSplitDump(form)
	okv, verr, _ := func() any {
	if alTruthy(airVerifiedP) {
		return alValues((airErr == nil), func() any { if (airErr == nil) { return "OK" }; return airErr }(), 0)
	} else if (alTruthy(okd) && (!(lmod == nil))) {
		return xavAirVerifyModEx(lmod, nil, rtMode)
	} else {
		return alValues(true, "OK", 0)
	}
}()
	if (oks == nil) {
		return alValues(nil, []any{alCat("CT-CHECK FAIL [", tag, "] ", spec, " error: ", serr)})
	} else if (okd == nil) {
		return alValues(nil, []any{alCat("CT-CHECK FAIL [", tag, "] ", spec, " error: ", derr)})
	} else if (okv == nil) {
		return alValues(nil, []any{alCat("CT-CHECK FAIL [", tag, "] ", spec, " error: IR-VERIFY failed: ", verr)})
	} else if alTruthy(xcbLevelMissing(level, lmod, mir)) {
		return alValues(nil, []any{alCat("CT-CHECK FAIL [", tag, "] ", spec, " ", xcbLevelMissing(level, lmod, mir))})
	} else {
		oka, msga, va, namea := func() any { if ((!(alEqual(level, "b"))) && (!(lmod == nil))) { return xctCheckAirOpts(lmod, fname, idxs, ovr, declass, rtMode) }; return alValues(true, "skipped", nil, fname) }()
		okb, msgb, vb := func() any { if ((!(alEqual(level, "a"))) && (!(mir == nil))) { return xcbCheckMirOpts(lmod, mir, fname, idxs, ovr, declass, rtTbls, arch, rtMode) }; return alValues(true, "skipped", nil) }()
		ok := alAnd(oka, func() any { return okb })
		head := alCat("CT-CHECK ", func() any { if alTruthy(ok) { return "PASS" }; return "FAIL" }(), " [", tag, "] ", spec, " levelA=", func() any {
			if (!(alEqual(msga, "skipped"))) {
				if alTruthy(oka) {
					return "pass"
				} else {
					return "fail"
				}
			} else {
				return "skipped"
			}
		}(), " levelB=", func() any {
			if (!(alEqual(msgb, "skipped"))) {
				if alTruthy(okb) {
					return "pass"
				} else {
					return "fail"
				}
			} else {
				return "skipped"
			}
		}(), " isa=", func() any {
			if (mir == nil) {
				return "none"
			} else if alEqual(arch, "a64") {
				return "aarch64"
			} else {
				return "x86-64"
			}
		}(), " opt=", xcbOptOf(tag), " fn=", func() any { if stringp(namea) { return namea }; return fname }(), " secret=", xcbSecretDesc(idxs, ovr))
		return alValues(ok, alCons(head, xavAppendFast(
			xavAppendFast(
				func() any { if ((oka == nil) && (va == nil)) { return []any{alCat("  error: ", msga)} }; return xcbViolLines(va) }(),
				func() any { if ((okb == nil) && (vb == nil)) { return []any{alCat("  error: ", msgb)} }; return xcbViolLines(vb) }(),
			),
			func() any { if alTruthy(ok) { return nil }; return xcbKindNote(idxs, ovr) }(),
		)))
	}
}

// Optimization level named by a report tag: "O1" / "a64-O2" -> "-O1" / "-O2", anything else verbatim.
func xcbOptOf(tag string) string {
	if alTruthy(xavStrContainsP(tag, "O1")) {
		return "-O1"
	} else if alTruthy(xavStrContainsP(tag, "O2")) {
		return "-O2"
	} else {
		return tag
	}
}

// Secret parameter positions with their declared kinds, e.g. "#0:str,#2:fix" ("auto" = inferred, "struct" = field list).
func xcbSecretDesc(idxs []any, ovr XctAmap) string {
	if (idxs == nil) {
		return "none"
	} else {
		return stringJoin(
			reverse(
				xavListFold(
					func(acc XaiStrList, i int64) XaiStrList {
						k := alGet(ovr, i)
						return alCons(alCat("#", alStr(i), ":", func() any {
							if (k == nil) {
								return "auto"
							} else if stringp(k) {
								return k
							} else {
								return "struct"
							}
						}()), acc)
					},
					nil,
					idxs,
				),
			),
			",",
		)
	}
}

// Note for a failing report whose secret parameters carry no kind suffix: a dynamic type guard on such a parameter is
// itself checked as a secret branch.
func xcbKindNote(idxs []any, ovr XctAmap) XaiStrList {
	if alTruthy(xavListAnyP(
		func(i int64) bool {
			return (alGet(ovr, i) == nil)
		},
		idxs,
	)) {
		return []any{"  note: a secret index without a kind suffix keeps its dynamic type guard; declare x (fixnum), s (string), v/n (i64-vec) or [..] (struct) when the type is fixed"}
	} else {
		panic("non-exhaustive")
	}
}

// Fail-closed level guard: the error text when a requested level has no input in the dump (zero levels would run), else nil.
func xcbLevelMissing(level string, lmod any, mir any) any {
	if (alEqual(level, "a") && (lmod == nil)) {
		return "error: --ct-level a requested but the dump has no AIR-L module"
	} else if (alEqual(level, "b") && (mir == nil)) {
		return "error: --ct-level b requested but the dump has no MIR"
	} else if ((lmod == nil) && (mir == nil)) {
		return "error: the dump has neither AIR-L nor MIR, so no CT level can run"
	} else {
		return nil
	}
}

// Report lines of violations: each "  violation: <msg>" line is followed by its class and remediation hint.
func xcbViolLines(vs []any) XaiStrList {
	return reverse(
		xavListFold(
			func(acc []any, v any) []any {
				cls, hint := xcbViolClass(v)
				return alCons(alCat("    class: ", cls, "; hint: ", hint), alCons(alCat("  violation: ", v), acc))
			},
			nil,
			vs,
		),
	)
}

// True when msg contains any of the needles.
func xcbHasAny(msg string, needles XaiStrList) bool {
	return xavListAnyP(
		func(n string) bool {
			return xavStrContainsP(msg, n)
		},
		needles,
	)
}

// Violation class and one-line remediation hint of a violation message: (values class hint). Order matters: the
// more specific sinks are tested before the generic branch and memory patterns.
func xcbViolClass(m string) any {
	if alTruthy(xcbHasAny(m, []any{"floating-point"})) {
		return alValues("secret floating-point operand", "keep secrets in integer limbs; floating-point latency can depend on the data")
	} else if alTruthy(xcbHasAny(m, []any{"variable shift"})) {
		return alValues("secret variable shift", "shift by public amounts only, or compute every candidate shift and mask-select the result")
	} else if alTruthy(xcbHasAny(m, []any{"variable-latency"})) {
		return alValues("secret division", "avoid div/rem on secrets: use Barrett/Montgomery reduction or multiply by a public precomputed inverse")
	} else if alTruthy(xcbHasAny(m, []any{"allocation size", "capacity", "length passed to", "allocation length"})) {
		return alValues("secret alloc length", "allocate a public (maximum) length and mask the payload; lengths must not depend on secrets")
	} else if alTruthy(xcbHasAny(m, []any{"secret branch", "secret switch", "secret target register"})) {
		return alValues("secret branch", alCat("replace the secret branch with a masked select (fxand/fxxor with a 0/-1 mask) or compare with bytes-ct-eq / ct-eq;", " if it only builds the returned verdict, pass --ct-declassify <fn>"))
	} else if alTruthy(xcbHasAny(
		m,
		[]any{
			"secret index",
			"secret base address",
			"secret address offset",
			"table lookup",
			"secret pointer",
			"pointer passed to",
		},
	)) {
		return alValues("secret memory index", "scan the whole table and mask-select the entry instead of indexing memory with a secret")
	} else if alTruthy(xcbHasAny(m, []any{"passed to trap"})) {
		return alValues("secret type-guard trap", "declare the secret parameter's kind in the spec (x, s, v, n or [..]) so its type guard is proven")
	} else if alTruthy(xcbHasAny(m, []any{"unaudited runtime helper", "non-CT-summarized"})) {
		return alValues("unaudited call", "pass only public values to this builtin or helper, or use a constant-time alternative")
	} else if alTruthy(xcbHasAny(m, []any{"thread control block"})) {
		return alValues("secret runtime-state store", "keep secrets out of runtime thread state; return them as ordinary values")
	} else if alTruthy(xcbHasAny(
		m,
		[]any{"fail closed", "unmodeled", "malformed", "unknown", "mismatch", "not found", "converge"},
	)) {
		return alValues("unmodeled (fail closed)", "the verifier cannot model this code; simplify it or check a smaller function")
	} else {
		return alValues("constant-time violation", "remove the dependency of timing on secret data")
	}
}

// Run every spec against one dump file (`rt-mode` permits privileged runtime AIR/MIR); returns `(pair passed failed)`.
// !caps: (!io !fs-ro !try)
func xcbRunDumpOpts(path string, specs []any, tag string, level string, declass []any, rtTbls []any, rtMode bool) any {
	ok, form, err := xcbReadDump(path)
	if (ok == nil) {
		print(alCat("CT-CHECK FAIL [", tag, "] ", err))
		return alCons(0, 1)
	} else {
		okd, lmod, _, _, _ := xcbSplitDump(form)
		okv, verr, _ := func() any { if (alTruthy(okd) && (!(lmod == nil))) { return xavAirVerifyModEx(lmod, nil, rtMode) }; return alValues(true, "OK", 0) }()
		aerr := func() any { if alTruthy(okv) { return nil }; return verr }()
		return xavListFold(
			func(acc any, spec any) any {
				okc, lines := xcbCheckFormPre(form, spec, tag, level, declass, rtTbls, true, aerr, rtMode)
				xavListFold(
					func(a any, l any) any {
						print(l)
						return a
					},
					nil,
					lines,
				)
				if alTruthy(okc) {
					return alCons(alWrap((alHead(acc) + 1)), alTail(acc))
				} else {
					return alCons(alHead(acc), alWrap((alTail(acc) + 1)))
				}
			},
			alCons(0, 0),
			specs,
		)
	}
}

// Run every spec against one unprivileged dump file; returns (pair passed failed) report counts.
// !caps: (!io !fs-ro !try)
func xcbRunDump(path string, specs []any, tag string, level string, declass []any, rtTbls []any) any {
	return xcbRunDumpOpts(path, specs, tag, level, declass, rtTbls, nil)
}

// CT mode over a source file: dump -O1 and -O2 AIR-L/MIR with the compiler, then check both: (pair passed failed).
// With a64-p the dumps carry post-RA AArch64 MIR and the report tags are a64-O1 / a64-O2.
// !caps: (!io !fs-ro !exec !try)
func xcbRunFile(comp string, src string, td string, specs []any, level string, declass []any, a64P bool) any {
	rtTbls := xavMakeRtTables()
	pre := func() any { if alTruthy(a64P) { return "a64-" }; return "" }()
	t1 := alCat(pre, "O1")
	t2 := alCat(pre, "O2")
	p1 := xavPathJoin(td, alCat(pre, "ct_o1.airdump"))
	p2 := xavPathJoin(td, alCat(pre, "ct_o2.airdump"))
	ok1, m1 := xavRunCmd(
	[]any{
		comp,
		"--call",
		func() any { if alTruthy(a64P) { return "xa-dump-air-a64-mir-to" }; return "xa-dump-air-mir-to" }(),
		"--aln-file-arg",
		src,
		"--arg",
		p1,
	},
	alCat("dump-air ", t1),
)
	if (ok1 == nil) {
		print(alCat("CT-CHECK FAIL [", t1, "] ", m1))
		return alCons(0, 1)
	} else {
		ok2, m2 := xavRunCmd(
	[]any{
		comp,
		"--call",
		func() any { if alTruthy(a64P) { return "xa-dump-air-a64-mir-o2-to" }; return "xa-dump-air-mir-o2-to" }(),
		"--aln-file-arg",
		src,
		"--arg",
		p2,
	},
	alCat("dump-air ", t2),
)
		if (ok2 == nil) {
			print(alCat("CT-CHECK FAIL [", t2, "] ", m2))
			return alCons(0, 1)
		} else {
			r1 := xcbRunDump(p1, specs, t1, level, declass, rtTbls)
			r2 := xcbRunDump(p2, specs, t2, level, declass, rtTbls)
			return alCons(alWrap((alHead(r1) + alHead(r2))), alWrap((alTail(r1) + alTail(r2))))
		}
	}
}

