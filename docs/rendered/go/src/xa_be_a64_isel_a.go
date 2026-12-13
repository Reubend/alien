// [Alien pure view (go) | 134 fns, 0 structs | 0 effectful]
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

// Save callee-saved root GPRs into counted GC slots, pairing adjacent slots into `stp-off` when in simm7 range.
func xaBeA64SaveRegsOntoGc(regs any, idx any, st any) any {
	if (regs == nil) {
		return st
	} else {
		rid0 := xaBeA64GprId(alHead(regs))
		off0 := xaBeA64GcSlotOff(idx)
		if pairp(alTail(regs)) {
			rid1 := xaBeA64GprId(alHead(alTail(regs)))
			off1 := xaBeA64GcSlotOff(alWrap((idx + 1)))
			if ((off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
				return xaBeA64SaveRegsOntoGc(
					alTail(alTail(regs)),
					alWrap((idx + 2)),
					xaBeA64Emit([]any{alSym("stp-off"), rid1, rid0, 29, alDiv(off1, 8)}, st),
				)
			} else {
				return xaBeA64SaveRegsOntoGc(
					alTail(regs),
					alWrap((idx + 1)),
					xaBeA64EmitStoreOff(alSym("x"), rid0, 29, off0, 17, st),
				)
			}
		} else {
			return xaBeA64SaveRegsOntoGc(
				alTail(regs),
				alWrap((idx + 1)),
				xaBeA64EmitStoreOff(alSym("x"), rid0, 29, off0, 17, st),
			)
		}
	}
}

// Zero-initialize remaining counted GC slots with tagged nil in `nreg` (`16` or `17`), pairing adjacent stores via `stp-off`.
// local
func xaBeA64InitNilSlotsLoopReg(nreg any, idx any, lim any, st any) any {
	if (idx >= lim) {
		return st
	} else if (alWrap((idx + 1)) < lim) {
		off1 := xaBeA64GcSlotOff(alWrap((idx + 1)))
		if ((off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
			return xaBeA64InitNilSlotsLoopReg(
				nreg,
				alWrap((idx + 2)),
				lim,
				xaBeA64Emit([]any{alSym("stp-off"), nreg, nreg, 29, alShr(off1, 3)}, st),
			)
		} else {
			return xaBeA64InitNilSlotsLoopReg(
				nreg,
				alWrap((idx + 1)),
				lim,
				xaBeA64EmitStoreOff(
					alSym("x"),
					nreg,
					29,
					xaBeA64GcSlotOff(idx),
					func() any { if (nreg == 17) { return 16 }; return 17 }(),
					st,
				),
			)
		}
	} else {
		return xaBeA64InitNilSlotsLoopReg(
			nreg,
			alWrap((idx + 1)),
			lim,
			xaBeA64EmitStoreOff(
				alSym("x"),
				nreg,
				29,
				xaBeA64GcSlotOff(idx),
				func() any { if (nreg == 17) { return 16 }; return 17 }(),
				st,
			),
		)
	}
}

// Zero-initialize remaining counted GC slots with tagged nil (`x16 = 7`), pairing adjacent stores via `stp-off`.
func xaBeA64InitNilSlotsLoop(idx any, lim any, st any) any {
	return xaBeA64InitNilSlotsLoopReg(16, idx, lim, st)
}

// Fill aligned runs of four counted root slots with one pair of 128-bit nil vectors.
func xaBeA64InitNilQuads(idx any, end any, st any) any {
	if (idx >= end) {
		return st
	} else {
		off := xaBeA64GcSlotOff(alWrap((idx + 3)))
		return xaBeA64InitNilQuads(
			alWrap((idx + 4)),
			end,
			xaBeA64Emit([]any{alSym("stp-q-off"), 31, 31, 29, alShr(off, 4)}, st),
		)
	}
}

// Fill counted GC slots `idx..lim-1` from tagged-nil GPR `nreg` (`16` or `17`), using 128-bit `stp-q` for >=8 aligned slots.
func xaBeA64InitNilSlotsReg(nreg any, idx any, lim any, st any) any {
	start := func() any { if ((idx & 1) == 0) { return alWrap((idx + 1)) }; return idx }()
	bound := func() any { if (lim < 127) { return lim }; return 127 }()
	n := alWrap((bound - start))
	if (n < 8) {
		return xaBeA64InitNilSlotsLoopReg(nreg, idx, lim, st)
	} else {
		end := alWrap((start + (n & -4)))
		__th_1 := st
		__th_2 := xaBeA64InitNilSlotsLoopReg(nreg, idx, start, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("v-dup-gpr"), alSym("d2"), 31, nreg}, __th_2)
		__th_4 := xaBeA64InitNilQuads(start, end, __th_3)
		return xaBeA64InitNilSlotsLoopReg(nreg, end, lim, __th_4)
	}
}

// Use the reserved v31 scratch only in entry initialization, where no SIMD operands are live in it.
// Retain the scalar path unless at least two aligned quads fit the pair store's signed imm7.
func xaBeA64InitNilSlots(idx any, lim any, st any) any {
	return xaBeA64InitNilSlotsReg(16, idx, lim, st)
}

// Pair each callee-saved root GPR with its counted GC slot offset (`-16, -24, ...`).
func xaBeA64RootRegOffs(regs any, idx any, acc any) any {
	if (regs == nil) {
		return reverse(acc)
	} else {
		return xaBeA64RootRegOffs(
			alTail(regs),
			alWrap((idx + 1)),
			alCons(alCons(alHead(regs), xaBeA64GcSlotOff(idx)), acc),
		)
	}
}

// Save raw callee-saved GPRs or FPRs to their frame slots, pairing adjacent GPR/FP slots into `stp-off`/`stp-d-off`.
func xaBeA64SaveRawPairs(wk any, pairs any, st any) any {
	if (pairs == nil) {
		return st
	} else {
		p0 := alHead(pairs)
		r0 := func() any { if alEq(wk, alSym("d")) { return xaBeA64FprId(alHead(p0)) }; return xaBeA64GprId(alHead(p0)) }()
		off0 := alTail(p0)
		if ((alEq(wk, alSym("x")) || alEq(wk, alSym("d"))) && pairp(alTail(pairs))) {
			p1 := alHead(alTail(pairs))
			r1 := func() any { if alEq(wk, alSym("d")) { return xaBeA64FprId(alHead(p1)) }; return xaBeA64GprId(alHead(p1)) }()
			off1 := alTail(p1)
			pop := func() any { if alEq(wk, alSym("d")) { return alSym("stp-d-off") }; return alSym("stp-off") }()
			if ((off1 == alWrap((off0 - 8))) && (off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
				return xaBeA64SaveRawPairs(
					wk,
					alTail(alTail(pairs)),
					xaBeA64Emit([]any{pop, r1, r0, 29, alDiv(off1, 8)}, st),
				)
			} else {
				return xaBeA64SaveRawPairs(wk, alTail(pairs), xaBeA64EmitStoreOff(wk, r0, 29, off0, 17, st))
			}
		} else {
			return xaBeA64SaveRawPairs(wk, alTail(pairs), xaBeA64EmitStoreOff(wk, r0, 29, off0, 17, st))
		}
	}
}

// Restore callee-saved root GPRs from counted GC slots, pairing adjacent loads into `ldp-off` when safe.
func xaBeA64RestoreRootsCounted(regs any, idx any, st any) any {
	if (regs == nil) {
		return st
	} else {
		rid0 := xaBeA64GprId(alHead(regs))
		off0 := xaBeA64GcSlotOff(idx)
		if pairp(alTail(regs)) {
			rid1 := xaBeA64GprId(alHead(alTail(regs)))
			off1 := xaBeA64GcSlotOff(alWrap((idx + 1)))
			if ((!(rid0 == rid1)) && (off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
				return xaBeA64RestoreRootsCounted(
					alTail(alTail(regs)),
					alWrap((idx + 2)),
					xaBeA64Emit([]any{alSym("ldp-off"), rid1, rid0, 29, alDiv(off1, 8)}, st),
				)
			} else {
				return xaBeA64RestoreRootsCounted(
					alTail(regs),
					alWrap((idx + 1)),
					xaBeA64EmitLoadOff(alSym("x"), rid0, 29, off0, 17, st),
				)
			}
		} else {
			return xaBeA64RestoreRootsCounted(
				alTail(regs),
				alWrap((idx + 1)),
				xaBeA64EmitLoadOff(alSym("x"), rid0, 29, off0, 17, st),
			)
		}
	}
}

// Restore raw callee-saved GPRs or FPRs from their frame slots, pairing adjacent GPR/FP loads via `ldp-off`/`ldp-d-off`.
func xaBeA64RestoreRawPairs(wk any, pairs any, st any) any {
	if (pairs == nil) {
		return st
	} else {
		p0 := alHead(pairs)
		r0 := func() any { if alEq(wk, alSym("d")) { return xaBeA64FprId(alHead(p0)) }; return xaBeA64GprId(alHead(p0)) }()
		off0 := alTail(p0)
		if ((alEq(wk, alSym("x")) || alEq(wk, alSym("d"))) && pairp(alTail(pairs))) {
			p1 := alHead(alTail(pairs))
			r1 := func() any { if alEq(wk, alSym("d")) { return xaBeA64FprId(alHead(p1)) }; return xaBeA64GprId(alHead(p1)) }()
			off1 := alTail(p1)
			pop := func() any { if alEq(wk, alSym("d")) { return alSym("ldp-d-off") }; return alSym("ldp-off") }()
			if ((!(r0 == r1)) &&
				(off1 == alWrap((off0 - 8))) &&
				(off1 >= -512) &&
				(off1 <= 504) &&
				((off1 & 7) == 0)) {
				return xaBeA64RestoreRawPairs(
					wk,
					alTail(alTail(pairs)),
					xaBeA64Emit([]any{pop, r1, r0, 29, alDiv(off1, 8)}, st),
				)
			} else {
				return xaBeA64RestoreRawPairs(wk, alTail(pairs), xaBeA64EmitLoadOff(wk, r0, 29, off0, 17, st))
			}
		} else {
			return xaBeA64RestoreRawPairs(wk, alTail(pairs), xaBeA64EmitLoadOff(wk, r0, 29, off0, 17, st))
		}
	}
}

// When `(prof-fid N)` is set, increment `xpc_N_c` and record entry `CNTVCT_EL0` counter in the frame.
func xaBeA64EmitProfEntry(fr any, st any) any {
	fid := xaBeA64FrProfFid(fr)
	if (fid == nil) {
		return st
	} else {
		clbl := alCat("xpc_", alStr(fid), "_c")
		poff := xaBeA64FrProfOff(fr)
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), 16, clbl}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("ldr-x"), 17, 16, 0}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("add-i"), 17, 17, 1}, __th_3)
		__th_5 := xaBeA64Emit([]any{alSym("str-x"), 17, 16, 0}, __th_4)
		__th_6 := xaBeA64Emit([]any{alSym("mrs-cntvct"), 16}, __th_5)
		return xaBeA64EmitStoreOff(alSym("x"), 16, 29, poff, 17, __th_6)
	}
}

// When `(prof-fid N)` is set, add elapsed `CNTVCT_EL0` ticks since entry into `xpc_N_t`.
func xaBeA64EmitProfExit(fr any, st any) any {
	fid := xaBeA64FrProfFid(fr)
	if (fid == nil) {
		return st
	} else {
		tlbl := alCat("xpc_", alStr(fid), "_t")
		poff := xaBeA64FrProfOff(fr)
		t0 := xaBeA64PickGprTemp(nil)
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("sub-i"), 31, 31, 16}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("str-x"), t0, 31, 0}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("mrs-cntvct"), 16}, __th_3)
		__th_5 := xaBeA64EmitLoadOff(alSym("x"), t0, 29, poff, 17, __th_4)
		__th_6 := xaBeA64Emit([]any{alSym("sub-r"), 16, 16, t0}, __th_5)
		__th_7 := xaBeA64Emit([]any{alSym("adr-lbl"), t0, tlbl}, __th_6)
		__th_8 := xaBeA64Emit([]any{alSym("ldr-x"), 17, t0, 0}, __th_7)
		__th_9 := xaBeA64Emit([]any{alSym("add-r"), 16, 16, 17}, __th_8)
		__th_10 := xaBeA64Emit([]any{alSym("str-x"), 16, t0, 0}, __th_9)
		__th_11 := xaBeA64Emit([]any{alSym("ldr-x"), t0, 31, 0}, __th_10)
		return xaBeA64Emit([]any{alSym("add-i"), 31, 31, 16}, __th_11)
	}
}

// Flatten string/symbol/list entry alias specs into assembly label names.
func xaBeA64CollectEntryNames(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		if stringp(x) {
			return xaBeA64CollectEntryNames(alTail(xs), alCons(x, acc))
		} else if symbolp(x) {
			return xaBeA64CollectEntryNames(alTail(xs), alCons(alStr(x), acc))
		} else if pairp(x) {
			if alTruthy(xaAirProperListP(x)) {
				return xaBeA64CollectEntryNames(xaAppendFast(x, alTail(xs)), acc)
			} else {
				return xaBeA64CollectEntryNames(alTail(xs), acc)
			}
		} else {
			return xaBeA64CollectEntryNames(alTail(xs), acc)
		}
	}
}

// Extract additional public entry labels declared via `(entry ...)` function attributes.
func xaBeA64FnEntryAliases(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		it := alHead(attrs)
		if (pairp(it) && alEqual(alStr(alHead(it)), "entry") && pairp(alTail(it))) {
			return xaBeA64FnEntryAliases(alTail(attrs), xaBeA64CollectEntryNames(alTail(it), acc))
		} else {
			return xaBeA64FnEntryAliases(alTail(attrs), acc)
		}
	}
}

// Emit label definitions for all extra function entry aliases.
func xaBeA64EmitEntryAliases(aliases any, st any) any {
	if (aliases == nil) {
		return st
	} else {
		return xaBeA64EmitEntryAliases(alTail(aliases), xaBeA64Emit([]any{alSym("lbl"), alHead(aliases)}, st))
	}
}

// Emit `sp -= nbytes` using imm12, shifted imm12 (`sub-i12`), 2-step 24-bit imm, or `imm64 + sub-ext` for large frames.
func xaBeA64SubSp(nbytes any, st any) any {
	if (nbytes <= 0) {
		return st
	} else if (nbytes <= 4095) {
		return xaBeA64Emit([]any{alSym("sub-i"), 31, 31, nbytes}, st)
	} else if ((nbytes <= 16773120) && (alMod(nbytes, 4096) == 0)) {
		return xaBeA64Emit([]any{alSym("sub-i12"), 31, 31, alDiv(nbytes, 4096)}, st)
	} else if (nbytes <= 16777215) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("sub-i12"), 31, 31, alDiv(nbytes, 4096)}, __th_1)
		return xaBeA64Emit([]any{alSym("sub-i"), 31, 31, (nbytes & 4095)}, __th_2)
	} else {
		__th_1 := st
		__th_2 := xaBeA64EmitImm64(16, nbytes, __th_1)
		return xaBeA64Emit([]any{alSym("sub-ext"), 31, 31, 16}, __th_2)
	}
}

// Emit a sandbox fuel decrement on `[x28 + 328]`, trapping to `rt_sandbox_fuel_err` when negative.
func xaBeA64EmitSbFuel(st any) any {
	__th_1 := st
	__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 28, 328}, __th_1)
	__th_3 := xaBeA64Emit([]any{alSym("subs-i"), 16, 16, 1}, __th_2)
	__th_4 := xaBeA64Emit([]any{alSym("str-x"), 16, 28, 328}, __th_3)
	return xaBeA64Emit([]any{alSym("bcond"), "lt", "rt_sandbox_fuel_err"}, __th_4)
}

// Emit the `[x28 + 504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
// with unsigned-wrap trapping so a large `sub sp` cannot jump into or past a guard page.
func xaBeA64EmitStackGuard(frameBytes any, st any) any {
	if (frameBytes <= 4096) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 28, 504}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("cmp-sp"), 31, 16}, __th_2)
		return xaBeA64Emit([]any{alSym("bcond"), "ls", "rt_sb_stack_err"}, __th_3)
	} else {
		lr := xaBeA64NewLbl(".Lsg_", st)
		lok := alHead(lr)
		__th_1 := alTail(lr)
		__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 28, 504}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("cbz"), 16, lok}, __th_2)
		__th_4 := xaBeA64EmitImm64(17, frameBytes, __th_3)
		__th_5 := xaBeA64Emit([]any{alSym("adds-r"), 16, 16, 17}, __th_4)
		__th_6 := xaBeA64Emit([]any{alSym("bcond"), "cs", "rt_sb_stack_err"}, __th_5)
		__th_7 := xaBeA64Emit([]any{alSym("cmp-sp"), 31, 16}, __th_6)
		__th_8 := xaBeA64Emit([]any{alSym("bcond"), "ls", "rt_sb_stack_err"}, __th_7)
		return xaBeA64Emit([]any{alSym("lbl"), lok}, __th_8)
	}
}

// Emit counted-frame `[x29 - 8]` GC header, saved callee-saved root registers, and nil-initialized GC slots
// using 16-byte-aligned `stp` pairs so `[x29 - 8]` pairs with slot 0 and any odd trailing root pairs with nil.
// local
func xaBeA64SaveCountedGc(savedRoots any, kRoots any, nTot any, st any) any {
	if (kRoots == 0) {
		if (nTot == 7) {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("stp-off"), 16, 16, 29, -2}, __th_2)
			return xaBeA64InitNilSlots(1, 7, __th_3)
		} else {
			__th_1 := st
			__th_2 := xaBeA64EmitImm64(16, nTot, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("movz"), 17, 7, 0}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("stp-off"), 17, 16, 29, -2}, __th_3)
			return xaBeA64InitNilSlotsReg(17, 1, nTot, __th_4)
		}
	} else {
		rid0 := xaBeA64GprId(alHead(savedRoots))
		s0 := func() any {
			__th_1 := st
			__th_2 := xaBeA64EmitImm64(16, nTot, __th_1)
			return xaBeA64Emit([]any{alSym("stp-off"), rid0, 16, 29, -2}, __th_2)
		}()
		rem := alTail(savedRoots)
		if ((kRoots & 1) == 1) {
			s1 := xaBeA64SaveRegsOntoGc(rem, 1, s0)
			if (nTot == kRoots) {
				return s1
			} else {
				s2 := func() any { if (nTot == 7) { return s1 }; return xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, s1) }()
				return xaBeA64InitNilSlots(kRoots, nTot, s2)
			}
		} else {
			s1 := func() any {
				if (kRoots == 4) {
					return xaBeA64Emit(
						[]any{alSym("stp-off"), xaBeA64GprId(alHead(alTail(rem))), xaBeA64GprId(alHead(rem)), 29, -4},
						s0,
					)
				} else {
					return s0
				}
			}()
			rlast := func() any { if (kRoots == 4) { return nth(2, rem) }; return alHead(rem) }()
			__th_1 := func() any { if (nTot == 7) { return s1 }; return xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, s1) }()
			__th_2 := xaBeA64Emit([]any{alSym("stp-off"), 16, xaBeA64GprId(rlast), 29, alWrap((-2 - kRoots))}, __th_1)
			return xaBeA64InitNilSlots(alWrap((kRoots + 1)), nTot, __th_2)
		}
	}
}

// Emit AArch64 function prologue: entry label(s), `[x28 + 504]` stack guard, optional sandbox fuel check,
// counted/uncounted/frameless `stp x29, x30` setup, `[x29 - 8]` GC header, callee saves, and profiler hook.
// A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
func xaBeA64EmitPrologueOpts(fnLbl any, aliases any, noguardP any, fr any, st any) any {
	countedP := xaBeA64FrCountedP(fr)
	framelessP := xaBeA64FrFramelessP(fr)
	nTot := xaBeA64FrNTot(fr)
	savedRoots := xaBeA64FrSavedRoots(fr)
	kRoots := xaListLen(savedRoots)
	totBelow := xaBeA64FrTotBelow(fr)
	sbP := alAnd((!alTruthy(noguardP)), func() any { return xaCmodSandboxP(nth(2, st)) })
	_sbFchk := func() any { if (alTruthy(sbP) && (totBelow > 32768)) { return func() any { panic("Sandbox frame size limit exceeded") }() }; return true }()
	_gcFchk := func() any { if alTruthy(countedP) { return xaFrameSlotsCheck(nTot) }; return 0 }()
	st0 := xaBeA64EmitEntryAliases(aliases, xaBeA64Emit([]any{alSym("lbl"), fnLbl}, st))
	st1a := func() any {
		if alTruthy(noguardP) {
			return st0
		} else {
			return xaBeA64EmitStackGuard(
				func() any { if alTruthy(framelessP) { return 0 }; return alWrap((totBelow + 16)) }(),
				st0,
			)
		}
	}()
	st1 := func() any { if alTruthy(sbP) { return xaBeA64EmitSbFuel(st1a) }; return st1a }()
	if alTruthy(framelessP) {
		return st1
	} else {
		st2a := func() any {
			__th_1 := st1
			__th_2 := xaBeA64Emit([]any{alSym("stp-pre"), 29, 30, 31, -2}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("mov-rr"), 29, 31}, __th_2)
			return xaBeA64SubSp(totBelow, __th_3)
		}()
		st3 := func() any {
			if alTruthy(countedP) {
				__th_1 := st2a
				__th_2 := xaBeA64SaveCountedGc(savedRoots, kRoots, nTot, __th_1)
				return xaBeA64SaveRawPairs(alSym("x"), xaBeA64FrSavedRawsave(fr), __th_2)
			} else {
				allX := xaAppendFast(xaBeA64FrSavedRawOffs(fr), xaBeA64FrSavedRawsave(fr))
				if (pairp(allX) && (alTail(alHead(allX)) == -16) && ((xaListLen(allX) & 1) == 1)) {
					s2 := xaBeA64Emit([]any{alSym("stp-off"), xaBeA64GprId(alHead(alHead(allX))), 31, 29, -2}, st2a)
					return xaBeA64SaveRawPairs(alSym("x"), alTail(allX), s2)
				} else {
					return xaBeA64SaveRawPairs(alSym("x"), allX, xaBeA64Emit([]any{alSym("stur-x"), 31, 29, -8}, st2a))
				}
			}
		}()
		__th_1 := st3
		__th_2 := xaBeA64SaveRawPairs(alSym("d"), xaBeA64FrSavedFpsave(fr), __th_1)
		return xaBeA64EmitProfEntry(fr, __th_2)
	}
}

// Restore callee-saved GC/raw/FP registers and tear down the AArch64 frame (`mov sp, x29; ldp x29, x30`).
func xaBeA64EmitEpilogue(fr any, st any) any {
	if alTruthy(xaBeA64FrFramelessP(fr)) {
		return st
	} else {
		gprPairs := xaAppendFast(
			func() any { if alTruthy(xaBeA64FrCountedP(fr)) { return xaBeA64RootRegOffs(xaBeA64FrSavedRoots(fr), 0, nil) }; return xaBeA64FrSavedRawOffs(fr) }(),
			xaBeA64FrSavedRawsave(fr),
		)
		__th_1 := st
		__th_2 := xaBeA64RestoreRawPairs(alSym("x"), gprPairs, __th_1)
		__th_3 := xaBeA64RestoreRawPairs(alSym("d"), xaBeA64FrSavedFpsave(fr), __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("mov-rr"), 31, 29}, __th_3)
		return xaBeA64Emit([]any{alSym("ldp-post"), 29, 30, 31, 2}, __th_4)
	}
}

// Bounds-check an overflow parameter/argument slot against the 1024-qword `[x28 + 512..]` buffer.
func xaBeA64ExtraArgSlotOkP(eidx any, rk any) any {
	nq := func() any { if alEq(rk, alSym("simd")) { return 2 }; return 1 }()
	return (alWrap((eidx + nq)) <= 1024)
}

// Split incoming parameters into AAPCS64 register parcopy pairs (8 GPR, 8 FPR) and `[x28 + 512..]` overflow loads.
func xaBeA64EntryParamSplit(params any, gidx any, fidx any, eidx any, locMap any, vmap any, liveM any, target any, regPairs any, extras any) any {
	if (params == nil) {
		if (eidx > 1024) {
			panic(alCat("A64 entry extra-args overflow: max 1024 qwords, got ", alStr(eidx)))
		} else {
			return []any{reverse(regPairs), reverse(extras), (eidx > 0)}
		}
	} else {
		p := alHead(params)
		pname := xaAirVParamName(p)
		pty := xaAirVParamType(p)
		rk := xaAirRaRepKind(xaAirRaNormRep(pty))
		fpOrSimd := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		simdP := alEq(rk, alSym("simd"))
		vh := xaAirRaVmapGet(vmap, pname)
		vid := func() any { if (vh == nil) { return -1 }; return vh }()
		liveP := ((vid >= 0) && alHas(liveM, vid))
		locRaw := func() any { if (!alTruthy(liveP)) { return nil }; return xaBeA64RaLoc(locMap, vid) }()
		loc := func() any { if ((!(locRaw == nil)) && alTruthy(simdP) && alTruthy(xaAirRaRawSlotP(locRaw))) { return []any{alSym("simd-slot"), nth(1, locRaw)} }; return locRaw }()
		targs := xaAirRaTgtArgs(target)
		tfp := xaAirRaTgtFp(target)
		if alTruthy(fpOrSimd) {
			if alTruthy(xaAirIntFpArgRegP(nil, fidx)) {
				return xaBeA64EntryParamSplit(
					alTail(params),
					gidx,
					alWrap((fidx + 1)),
					eidx,
					locMap,
					vmap,
					liveM,
					target,
					func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(fidx, tfp)), regPairs) }(),
					extras,
				)
			} else {
				nextEidx := alWrap((eidx + func() any { if alTruthy(simdP) { return 2 }; return 1 }()))
				if (!(alTruthy(xaBeA64ExtraArgSlotOkP(eidx, rk)))) {
					panic(alCat("A64 entry extra-args overflow at slot ", alStr(eidx)))
				} else {
					return xaBeA64EntryParamSplit(
						alTail(params),
						gidx,
						alWrap((fidx + 1)),
						nextEidx,
						locMap,
						vmap,
						liveM,
						target,
						regPairs,
						func() any { if (loc == nil) { return extras }; return alCons([]any{eidx, rk, loc}, extras) }(),
					)
				}
			}
		} else if (gidx < 8) {
			return xaBeA64EntryParamSplit(
				alTail(params),
				alWrap((gidx + 1)),
				fidx,
				eidx,
				locMap,
				vmap,
				liveM,
				target,
				func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(gidx, targs)), regPairs) }(),
				extras,
			)
		} else {
			if (!(alTruthy(xaBeA64ExtraArgSlotOkP(eidx, alSym("gpr"))))) {
				panic(alCat("A64 entry extra-args overflow at slot ", alStr(eidx)))
			} else {
				return xaBeA64EntryParamSplit(
					alTail(params),
					alWrap((gidx + 1)),
					fidx,
					alWrap((eidx + 1)),
					locMap,
					vmap,
					liveM,
					target,
					regPairs,
					func() any { if (loc == nil) { return extras }; return alCons([]any{eidx, rk, loc}, extras) }(),
				)
			}
		}
	}
}

// Load each overflow parameter from `[x28 + 512 + 8*eidx]` into its allocated GPR, FPR, or stack slot.
func xaBeA64LoadExtraParamsLoop(extras any, fr any, st any) any {
	if (extras == nil) {
		return st
	} else {
		it := alHead(extras)
		eidx := nth(0, it)
		rk := nth(1, it)
		_chk := func() any { if alTruthy(xaBeA64ExtraArgSlotOkP(eidx, rk)) { return nil }; return func() any { panic(alCat("A64 callee extra-args overflow at slot ", alStr(eidx))) }() }()
		xloc := xaBeA64ResolveLocTyped(nth(2, it), alEq(rk, alSym("simd")), fr)
		off := alWrap((512 + alWrap((8 * eidx))))
		st1 := func() any {
			if alEq(rk, alSym("simd")) {
				if alEq(alHead(xloc), alSym("fpr")) {
					return xaBeA64EmitLoadOff(alSym("q"), alTail(xloc), 28, off, 17, st)
				} else {
					__th_1 := st
					__th_2 := xaBeA64EmitLoadOff(alSym("q"), 30, 28, off, 17, __th_1)
					return xaBeA64StoreFpr(xloc, 30, fr, __th_2)
				}
			} else if alEq(rk, alSym("fp")) {
				if alEq(alHead(xloc), alSym("fpr")) {
					return xaBeA64EmitLoadOff(alSym("d"), alTail(xloc), 28, off, 17, st)
				} else {
					__th_1 := st
					__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 28, off, 17, __th_1)
					return xaBeA64StoreGpr(xloc, 16, __th_2)
				}
			} else if alEq(alHead(xloc), alSym("gpr")) {
				return xaBeA64EmitLoadOff(alSym("x"), alTail(xloc), 28, off, 17, st)
			} else {
				__th_1 := st
				__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 28, off, 17, __th_1)
				return xaBeA64StoreGpr(xloc, 16, __th_2)
			}
		}()
		return xaBeA64LoadExtraParamsLoop(alTail(extras), fr, st1)
	}
}

// Load overflow parameters (>8 GPR / >8 FPR) and clear `[x28 + 200]` (`extra-argc`) via XZR store.
func xaBeA64LoadExtraParams(hasExtraP any, extras any, fr any, st any) any {
	if (!alTruthy(hasExtraP)) {
		return st
	} else {
		__th_1 := st
		__th_2 := xaBeA64LoadExtraParamsLoop(extras, fr, __th_1)
		return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 200}, __th_2)
	}
}

// Build entry parcopy pairs capturing closure-self from `x9` for live `l.clo.self` vregs.
func xaBeA64CloSelfPairs(vids any, locMap any, liveM any, acc any) any {
	if (vids == nil) {
		return reverse(acc)
	} else {
		vid := alHead(vids)
		liveP := alHas(liveM, vid)
		lh := func() any { if alTruthy(liveP) { return xaBeA64RaLoc(locMap, vid) }; return nil }()
		return xaBeA64CloSelfPairs(
			alTail(vids),
			locMap,
			liveM,
			func() any { if (lh == nil) { return acc }; return alCons(alCons(lh, "x9"), acc) }(),
		)
	}
}

// Resolve and emit cycle-free entry parameter and `x9` closure-self copies plus overflow parameter loads.
func xaBeA64EmitEntryParams(airFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, st any) any {
	if alTruthy(xaAirIntFnV2P(airFn)) {
		return xaBeA64EmitEntryParamsV2(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, st)
	} else {
		params := xaAirFnParams(airFn)
		liveM := xaBeA64FrLiveM(fr)
		sp := xaBeA64EntryParamSplit(params, 0, 0, 0, locMap, vmap, liveM, target, nil, nil)
		cloPairs := xaBeA64CloSelfPairs(cloSelfVids, locMap, liveM, nil)
		regPairs := xaAppendFast(nth(0, sp), cloPairs)
		extras := nth(1, sp)
		hasExtraP := nth(2, sp)
		movs := xaBeA64ResolveParcopyFast(regPairs)
		if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
			panic(alCat("A64 entry parcopy error: ", nth(1, movs)))
		} else {
			st1 := xaBeA64EmitParcopyMovs(movs, fr, st)
			return xaBeA64LoadExtraParams(hasExtraP, extras, fr, st1)
		}
	}
}

// Dispatch AArch64 entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
func xaBeA64EmitEntryParamsDm(airFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, dataMap any, st any) any {
	plan := xaBeLeafCAbiPlan(dataMap)
	if (!(plan == nil)) {
		return xaBeA64EmitEntryParamsLeafCAbi(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, plan, st)
	} else {
		return xaBeA64EmitEntryParams(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, st)
	}
}

// Width wrapping on GPR
// Narrow and sign- or zero-extend a GPR via `sbfm`/`ubfm`/`and-bm` for i8, i16, i32, and b1 widths.
func xaBeA64WrapRegWidth(reg any, wty any, signedP any, st any) any {
	if alEqual(wty, "i8") {
		return xaBeA64Emit(
			[]any{
				func() any { if alTruthy(signedP) { return alSym("sbfm") }; return alSym("ubfm") }(),
				reg,
				reg,
				0,
				7,
			},
			st,
		)
	} else if alEqual(wty, "i16") {
		return xaBeA64Emit(
			[]any{
				func() any { if alTruthy(signedP) { return alSym("sbfm") }; return alSym("ubfm") }(),
				reg,
				reg,
				0,
				15,
			},
			st,
		)
	} else if alEqual(wty, "i32") {
		return xaBeA64Emit(
			[]any{
				func() any { if alTruthy(signedP) { return alSym("sbfm") }; return alSym("ubfm") }(),
				reg,
				reg,
				0,
				31,
			},
			st,
		)
	} else if alEqual(wty, "b1") {
		return xaBeA64Emit([]any{alSym("and-bm"), reg, reg, 0, 0}, st)
	} else {
		return st
	}
}

// Return `k` in `1..59` when fixnum `v` equals `2^k`, else `-1`.
// local
func xaBeA64Pow2ShiftLoop(v int64, k int64) int64 {
	if (v == 1) {
		return k
	} else if (k >= 59) {
		return -1
	} else {
		return xaBeA64Pow2ShiftLoop(alShr(v, 1), alWrap((k + 1)))
	}
}

// Return exact shift count `k` in `1..59` when integer `c` is an exact power of two `2^k`, else `-1`.
func xaBeA64ImmPow2K(c any) int64 {
	if (numberp(c) &&
		(!f64p(c)) &&
		(c >= 2) &&
		(c <= 576460752303423488) &&
		((c & alWrap((c - 1))) == 0)) {
		return xaBeA64Pow2ShiftLoop(c, 0)
	} else {
		return -1
	}
}

// Emit a single-instruction ARMv8 strength-reduced multiply by `imm` (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`), or return nil.
// local
func xaBeA64TryMulImm(rD any, ra any, imm any, st any) any {
	if alEqual(imm, 0) {
		return xaBeA64Emit([]any{alSym("movz"), rD, 0, 0}, st)
	} else if alEqual(imm, 1) {
		if (rD == ra) {
			return st
		} else {
			return xaBeA64Emit([]any{alSym("mov-rr"), rD, ra}, st)
		}
	} else if alEqual(imm, -1) {
		return xaBeA64Emit([]any{alSym("neg-r"), rD, ra}, st)
	} else {
		k0 := xaBeA64ImmPow2K(imm)
		if (k0 > 0) {
			return xaBeA64Emit([]any{alSym("ubfm"), rD, ra, alWrap((64 - k0)), alWrap((63 - k0))}, st)
		} else {
			k1 := func() any { if (imm > 2) { return xaBeA64ImmPow2K((imm - 1)) }; return -1 }()
			if (k1 > 0) {
				return xaBeA64Emit([]any{alSym("add-r-lsl"), rD, ra, ra, k1}, st)
			} else {
				k2 := func() any { if (imm < -1) { return xaBeA64ImmPow2K((1 - imm)) }; return -1 }()
				if (k2 > 0) {
					return xaBeA64Emit([]any{alSym("sub-r-lsl"), rD, ra, ra, k2}, st)
				} else {
					return nil
				}
			}
		}
	}
}

// Emit 2-instruction 24-bit `add-i12 + add-i` / `sub-i12 + sub-i` when `|imm|` in `(65535, 16777215]` avoids 3-insn `movz+movk+add`.
// local
func xaBeA64TryAddsub24(kind any, rD any, ra any, imm any, st any) any {
	negP := (imm < 0)
	mag := func() any { if alTruthy(negP) { return (0 - imm) }; return imm }()
	if ((mag > 65535) && (mag <= 16777215) && (!(alMod(mag, 4096) == 0))) {
		subP := func() any { if alEq(kind, alSym("add")) { return negP }; return (!alTruthy(negP)) }()
		hi := alDiv(mag, 4096)
		lo := alMod(mag, 4096)
		__th_1 := st
		__th_2 := xaBeA64Emit(
			[]any{
				func() any { if alTruthy(subP) { return alSym("sub-i12") }; return alSym("add-i12") }(),
				rD,
				ra,
				hi,
			},
			__th_1,
		)
		return xaBeA64Emit(
			[]any{
				func() any { if alTruthy(subP) { return alSym("sub-i") }; return alSym("add-i") }(),
				rD,
				rD,
				lo,
			},
			__th_2,
		)
	} else {
		return nil
	}
}

// Helper for 3-address GPR ALU
// Lower 3-address GPR ALU ops (`l.add/sub/mul/and/or/xor`), exploiting commuted immediates,
// 12-bit/shifted/24-bit ADD/SUB immediates, 1-insn MUL strength reduction, and ARMv8 bitmask encodings.
func xaBeA64EmitAluGpr(rrOp any, kind any, dstXloc any, opA any, opB any, dty any, locMap any, vmap any, fr any, dataMap any, st any) any {
	swapP := (alEq(xaAirVOpTag(opA), alSym("imm-i")) &&
		(!(alEq(xaAirVOpTag(opB), alSym("imm-i")))) &&
		(alEq(kind, alSym("add")) ||
			alEq(kind, alSym("mul")) ||
			alEq(kind, alSym("and")) ||
			alEq(kind, alSym("or")) ||
			alEq(kind, alSym("xor"))))
	lhs := func() any { if alTruthy(swapP) { return opB }; return opA }()
	rhs := func() any { if alTruthy(swapP) { return opA }; return opB }()
	lVarP := alEq(xaAirVOpTag(lhs), alSym("var"))
	rVarP := alEq(xaAirVOpTag(rhs), alSym("var"))
	lXloc := func() any { if alTruthy(lVarP) { return xaBeA64VregLoc(xaAirVOpArg1(lhs), locMap, vmap, fr) }; return nil }()
	rXloc := func() any { if alTruthy(rVarP) { return xaBeA64VregLoc(xaAirVOpArg1(rhs), locMap, vmap, fr) }; return nil }()
	dg := xaBeA64OpGprId(dstXloc)
	lg := func() any { if alTruthy(lVarP) { return xaBeA64OpGprId(lXloc) }; return -1 }()
	rg := func() any { if alTruthy(rVarP) { return xaBeA64OpGprId(rXloc) }; return -1 }()
	rImmP := alEq(xaAirVOpTag(rhs), alSym("imm-i"))
	rImm := func() any { if alTruthy(rImmP) { return xaAirVOpArg1(rhs) }; return 0 }()
	isAddsub := (alEq(kind, alSym("add")) || alEq(kind, alSym("sub")))
	asImm := func() any {
		if (!(alTruthy(rImmP) && alTruthy(isAddsub))) {
			return nil
		} else if ((rImm >= 0) && (rImm <= 4095)) {
			return alCons(func() any { if alEq(kind, alSym("add")) { return alSym("add-i") }; return alSym("sub-i") }(), rImm)
		} else if ((rImm < 0) && (rImm >= -4095)) {
			return alCons(func() any { if alEq(kind, alSym("add")) { return alSym("sub-i") }; return alSym("add-i") }(), (0 - rImm))
		} else if ((rImm > 0) && (rImm <= 16773120) && (alMod(rImm, 4096) == 0)) {
			return alCons(func() any { if alEq(kind, alSym("add")) { return alSym("add-i12") }; return alSym("sub-i12") }(), alDiv(rImm, 4096))
		} else if ((rImm < 0) && (rImm >= -16773120) && (alMod((0 - rImm), 4096) == 0)) {
			return alCons(func() any { if alEq(kind, alSym("add")) { return alSym("sub-i12") }; return alSym("add-i12") }(), alDiv((0 - rImm), 4096))
		} else {
			return nil
		}
	}()
	bm := func() any {
		if (alTruthy(rImmP) &&
			(alEq(kind, alSym("and")) || alEq(kind, alSym("or")) || alEq(kind, alSym("xor")))) {
			return xaBeA64EncodeBitmask(rImm)
		} else {
			return nil
		}
	}()
	rD := func() any { if (dg >= 0) { return dg }; return 16 }()
	if (alEq(kind, alSym("sub")) &&
		alEq(xaAirVOpTag(lhs), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(lhs), 0)) {
		rb := func() any { if (rg >= 0) { return rg }; return rD }()
		__th_1 := func() any { if (rg >= 0) { return st }; return xaBeA64LoadOpGpr(rhs, rD, locMap, vmap, fr, nil, dataMap, st) }()
		__th_2 := xaBeA64Emit([]any{alSym("neg-r"), rD, rb}, __th_1)
		__th_3 := xaBeA64WrapRegWidth(rD, dty, true, __th_2)
		return xaBeA64StoreGpr(dstXloc, rD, __th_3)
	} else if (alEq(kind, alSym("xor")) && alTruthy(rImmP) && alEqual(rImm, -1)) {
		ra := func() any { if (lg >= 0) { return lg }; return 16 }()
		__th_1 := func() any { if (lg >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, nil, dataMap, st) }()
		__th_2 := xaBeA64Emit([]any{alSym("mvn-r"), rD, ra}, __th_1)
		__th_3 := xaBeA64WrapRegWidth(rD, dty, true, __th_2)
		return xaBeA64StoreGpr(dstXloc, rD, __th_3)
	} else if (alTruthy(isAddsub) &&
		alTruthy(rImmP) &&
		alEqual(rImm, 0) &&
		(!(alEqual(dty, "i8") || alEqual(dty, "i16") || alEqual(dty, "i32") || alEqual(dty, "b1")))) {
		return xaBeA64MoveOpToXloc(dstXloc, lhs, locMap, vmap, fr, nil, dataMap, st)
	} else if (!(asImm == nil)) {
		ra := func() any { if (lg >= 0) { return lg }; return 16 }()
		__th_1 := func() any { if (lg >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, nil, dataMap, st) }()
		__th_2 := xaBeA64Emit([]any{alHead(asImm), rD, ra, alTail(asImm)}, __th_1)
		__th_3 := xaBeA64WrapRegWidth(rD, dty, true, __th_2)
		return xaBeA64StoreGpr(dstXloc, rD, __th_3)
	} else if (alTruthy(isAddsub) &&
		alTruthy(rImmP) &&
		alTruthy(func() any {
			mag := func() any { if (rImm < 0) { return (0 - rImm) }; return rImm }()
			return ((mag >= 65536) && (mag <= 16777215) && (!(alMod(mag, 4096) == 0)))
		}())) {
		ra := func() any { if (lg >= 0) { return lg }; return 16 }()
		s0 := func() any { if (lg >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, nil, dataMap, st) }()
		__th_1 := xaBeA64TryAddsub24(kind, rD, ra, rImm, s0)
		__th_2 := xaBeA64WrapRegWidth(rD, dty, true, __th_1)
		return xaBeA64StoreGpr(dstXloc, rD, __th_2)
	} else if (alEq(kind, alSym("mul")) && alTruthy(rImmP) && alEqual(rImm, 0)) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("movz"), rD, 0, 0}, __th_1)
		__th_3 := xaBeA64WrapRegWidth(rD, dty, true, __th_2)
		return xaBeA64StoreGpr(dstXloc, rD, __th_3)
	} else if (alEq(kind, alSym("mul")) &&
		alTruthy(rImmP) &&
		alTruthy(func() any {
			ra := func() any { if (lg >= 0) { return lg }; return 16 }()
			__th_1 := func() any { if (lg >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, nil, dataMap, st) }()
			__th_2 := xaBeA64TryMulImm(rD, ra, rImm, __th_1)
			__th_3 := (__th_2 == nil)
			return (!alTruthy(__th_3))
		}())) {
		ra := func() any { if (lg >= 0) { return lg }; return 16 }()
		s0 := func() any { if (lg >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, nil, dataMap, st) }()
		__th_1 := xaBeA64TryMulImm(rD, ra, rImm, s0)
		__th_2 := xaBeA64WrapRegWidth(rD, dty, true, __th_1)
		return xaBeA64StoreGpr(dstXloc, rD, __th_2)
	} else if (!(bm == nil)) {
		ra := func() any { if (lg >= 0) { return lg }; return 16 }()
		baseBm := func() any {
			__xar_case_k := kind
			switch __xar_case_k {
			case alSym("and"):
				return alSym("and-bm")
			case alSym("or"):
				return alSym("orr-bm")
			default:
				return alSym("eor-bm")
			}
		}()
		bmOp := func() any { if (nth(0, bm) == 1) { return baseBm }; return xaBeA64Bm0Op(baseBm) }()
		__th_1 := func() any { if (lg >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, nil, dataMap, st) }()
		__th_2 := xaBeA64Emit([]any{bmOp, rD, ra, nth(1, bm), nth(2, bm)}, __th_1)
		__th_3 := xaBeA64WrapRegWidth(rD, dty, true, __th_2)
		return xaBeA64StoreGpr(dstXloc, rD, __th_3)
	} else if ((lg >= 0) && (rg >= 0)) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{rrOp, rD, lg, rg}, __th_1)
		__th_3 := xaBeA64WrapRegWidth(rD, dty, true, __th_2)
		return xaBeA64StoreGpr(dstXloc, rD, __th_3)
	} else if (lg >= 0) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(rhs, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeA64Emit([]any{rrOp, rD, lg, 16}, __th_2)
		__th_4 := xaBeA64WrapRegWidth(rD, dty, true, __th_3)
		return xaBeA64StoreGpr(dstXloc, rD, __th_4)
	} else if (rg >= 0) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(lhs, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeA64Emit([]any{rrOp, rD, 16, rg}, __th_2)
		__th_4 := xaBeA64WrapRegWidth(rD, dty, true, __th_3)
		return xaBeA64StoreGpr(dstXloc, rD, __th_4)
	} else {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(lhs, 17, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeA64LoadOpGpr(rhs, 16, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeA64Emit([]any{rrOp, rD, 17, 16}, __th_3)
		__th_5 := xaBeA64WrapRegWidth(rD, dty, true, __th_4)
		return xaBeA64StoreGpr(dstXloc, rD, __th_5)
	}
}

// Overflow & Carry arithmetic: sets res_dst and NZCV; optionally materializes flag_dst
func xaBeA64EmitAluOvfCore(opKind any, dRes any, dFlag any, matFlagP any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeA64OpGprId(dRes)
	fg := func() any { if alTruthy(matFlagP) { return xaBeA64OpGprId(dFlag) }; return 0 }()
	isMul := alEq(opKind, alSym("mul-ovf"))
	commP := alAnd(
		alOr(
			isMul,
			func() any {
				return (alEq(opKind, alSym("add-ovf")) || alEq(opKind, alSym("add-c")))
			},
		),
		func() any {
			return (alEq(xaAirVOpTag(opA), alSym("imm-i")) && (!(alEq(xaAirVOpTag(opB), alSym("imm-i")))))
		},
	)
	lhs := func() any { if alTruthy(commP) { return opB }; return opA }()
	rhs := func() any { if alTruthy(commP) { return opA }; return opB }()
	aVarP := alEq(xaAirVOpTag(lhs), alSym("var"))
	bVarP := alEq(xaAirVOpTag(rhs), alSym("var"))
	aXloc := func() any { if alTruthy(aVarP) { return xaBeA64VregLoc(xaAirVOpArg1(lhs), locMap, vmap, fr) }; return nil }()
	bXloc := func() any { if alTruthy(bVarP) { return xaBeA64VregLoc(xaAirVOpArg1(rhs), locMap, vmap, fr) }; return nil }()
	ag := func() any { if alTruthy(aVarP) { return xaBeA64OpGprId(aXloc) }; return -1 }()
	bg := func() any { if alTruthy(bVarP) { return xaBeA64OpGprId(bXloc) }; return -1 }()
	cc := func() any {
		__xar_case_k := opKind
		switch __xar_case_k {
		case alSym("add-ovf"), alSym("sub-ovf"):
			return "vs"
		case alSym("add-c"):
			return "cs"
		case alSym("sub-c"):
			return "cc"
		default:
			return "ne"
		}
	}()
	if (!alTruthy(isMul)) {
		isAdd := (alEq(opKind, alSym("add-ovf")) || alEq(opKind, alSym("add-c")))
		isOvf := (alEq(opKind, alSym("add-ovf")) || alEq(opKind, alSym("sub-ovf")))
		bImmP := alEq(xaAirVOpTag(rhs), alSym("imm-i"))
		bImm := func() any { if alTruthy(bImmP) { return xaAirVOpArg1(rhs) }; return 0 }()
		immPair := func() any {
			if (!alTruthy(bImmP)) {
				return nil
			} else if ((bImm >= 0) && (bImm <= 4095)) {
				return alCons(func() any { if alTruthy(isAdd) { return alSym("adds-i") }; return alSym("subs-i") }(), bImm)
			} else if (alTruthy(isOvf) && (bImm < 0) && (bImm >= -4095)) {
				return alCons(func() any { if alEq(opKind, alSym("add-ovf")) { return alSym("subs-i") }; return alSym("adds-i") }(), (0 - bImm))
			} else if ((bImm > 0) && (bImm <= 16773120) && (alMod(bImm, 4096) == 0)) {
				return alCons(func() any { if alTruthy(isAdd) { return alSym("adds-i12") }; return alSym("subs-i12") }(), alDiv(bImm, 4096))
			} else if (alTruthy(isOvf) && (bImm < 0) && (bImm >= -16773120) && (alMod((0 - bImm), 4096) == 0)) {
				return alCons(func() any { if alEq(opKind, alSym("add-ovf")) { return alSym("subs-i12") }; return alSym("adds-i12") }(), alDiv((0 - bImm), 4096))
			} else {
				return nil
			}
		}()
		rrOp := func() any { if alTruthy(isAdd) { return alSym("adds-r") }; return alSym("subs-r") }()
		rRes := func() any { if (dg >= 0) { return dg }; return 16 }()
		st1 := func() any {
			if (!(immPair == nil)) {
				ra := func() any { if (ag >= 0) { return ag }; return 16 }()
				__th_1 := func() any { if (ag >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, ra, locMap, vmap, fr, nil, dataMap, st) }()
				return xaBeA64Emit([]any{alHead(immPair), rRes, ra, alTail(immPair)}, __th_1)
			} else if ((ag >= 0) && (bg >= 0)) {
				return xaBeA64Emit([]any{rrOp, rRes, ag, bg}, st)
			} else if (ag >= 0) {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(rhs, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64Emit([]any{rrOp, rRes, ag, 16}, __th_2)
			} else if (bg >= 0) {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(lhs, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64Emit([]any{rrOp, rRes, 16, bg}, __th_2)
			} else {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(lhs, 17, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64LoadOpGpr(rhs, 16, locMap, vmap, fr, nil, dataMap, __th_2)
				return xaBeA64Emit([]any{rrOp, rRes, 17, 16}, __th_3)
			}
		}()
		st2 := func() any { if (dg < 0) { return xaBeA64StoreGpr(dRes, rRes, st1) }; return st1 }()
		st3 := func() any {
			if (!alTruthy(matFlagP)) {
				return st2
			} else {
				rFlg := func() any { if (fg >= 0) { return fg }; return 16 }()
				__th_1 := st2
				__th_2 := xaBeA64Emit([]any{alSym("cset"), rFlg, cc}, __th_1)
				return xaBeA64StoreGpr(dFlag, rFlg, __th_2)
			}
		}()
		return alCons(cc, st3)
	} else {
		return xaBeA64EmitMulOvfCore(
			dRes,
			dFlag,
			matFlagP,
			dg,
			fg,
			lhs,
			rhs,
			ag,
			bg,
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	}
}

// Reverse an AArch64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
func xaBeA64SwapCc(cc any) any {
	if alEqual(cc, "eq") {
		return "eq"
	} else if alEqual(cc, "ne") {
		return "ne"
	} else if alEqual(cc, "lt") {
		return "gt"
	} else if alEqual(cc, "gt") {
		return "lt"
	} else if alEqual(cc, "le") {
		return "ge"
	} else if alEqual(cc, "ge") {
		return "le"
	} else if (alEqual(cc, "lo") || alEqual(cc, "cc")) {
		return "hi"
	} else if alEqual(cc, "hi") {
		return "lo"
	} else if alEqual(cc, "ls") {
		return "hs"
	} else if (alEqual(cc, "hs") || alEqual(cc, "cs")) {
		return "ls"
	} else {
		return nil
	}
}

// Check whether an integer immediate encodes directly in a single `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` instruction.
func xaBeA64CmpImmFitsP(v any) any {
	return (numberp(v) &&
		(!f64p(v)) &&
		(((v >= -4095) && (v <= 4095)) ||
			((v >= -16773120) &&
				(v <= 16773120) &&
				(alMod(func() any { if (v < 0) { return (0 - v) }; return v }(), 4096) == 0))))
}

// Emit a single-instruction `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` comparing GPR `rn` with immediate `v`, or nil.
func xaBeA64MkCmpImm(rn any, v any) any {
	if ((v >= 0) && (v <= 4095)) {
		return []any{alSym("cmp-i"), rn, v}
	} else if ((v < 0) && (v >= -4095)) {
		return []any{alSym("cmn-i"), rn, (0 - v)}
	} else if ((v > 0) && (v <= 16773120) && (alMod(v, 4096) == 0)) {
		return []any{alSym("cmp-i12"), rn, alDiv(v, 4096)}
	} else if ((v < 0) && (v >= -16773120) && (alMod((0 - v), 4096) == 0)) {
		return []any{alSym("cmn-i12"), rn, alDiv((0 - v), 4096)}
	} else {
		return nil
	}
}

// Emit comparison flags for `op-a0` vs `op-b0`, commuting an immediate LHS with swapped condition `cc0`.
func xaBeA64EmitCmpFlagsCc(cc0 any, forbid any, opA0 any, opB0 any, locMap any, vmap any, fr any, dataMap any, st any) any {
	aImm0 := func() any { if alEq(xaAirVOpTag(opA0), alSym("imm-i")) { return xaAirVOpArg1(opA0) }; return nil }()
	swapCc := func() any {
		if ((!(cc0 == nil)) &&
			(!(aImm0 == nil)) &&
			alTruthy(xaBeA64CmpImmFitsP(aImm0)) &&
			alEq(xaAirVOpTag(opB0), alSym("var"))) {
			return xaBeA64SwapCc(cc0)
		} else {
			return nil
		}
	}()
	cc := func() any { if (swapCc == nil) { return cc0 }; return swapCc }()
	opA := func() any { if (swapCc == nil) { return opA0 }; return opB0 }()
	opB := func() any { if (swapCc == nil) { return opB0 }; return opA0 }()
	st1 := xaBeA64EmitCmpFlags(forbid, opA, opB, locMap, vmap, fr, dataMap, st)
	return alCons(cc, st1)
}

// Emit an integer comparison (`cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12`, or `cmp-r`) into NZCV flags without clobbering live vregs.
func xaBeA64EmitCmpFlags(forbid any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	aVarP := alEq(xaAirVOpTag(opA), alSym("var"))
	bVarP := alEq(xaAirVOpTag(opB), alSym("var"))
	aXloc := func() any { if alTruthy(aVarP) { return xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }()
	bXloc := func() any { if alTruthy(bVarP) { return xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }()
	ag := func() any { if alTruthy(aVarP) { return xaBeA64OpGprId(aXloc) }; return -1 }()
	bg := func() any { if alTruthy(bVarP) { return xaBeA64OpGprId(bXloc) }; return -1 }()
	bImmP := alEq(xaAirVOpTag(opB), alSym("imm-i"))
	bImm := func() any { if alTruthy(bImmP) { return xaAirVOpArg1(opB) }; return 0 }()
	cImm := func() any { if (alTruthy(bImmP) && numberp(bImm) && (!f64p(bImm))) { return xaBeA64MkCmpImm(func() any { if (ag >= 0) { return ag }; return 16 }(), bImm) }; return nil }()
	if ((ag >= 0) && (!(cImm == nil))) {
		return xaBeA64Emit(cImm, st)
	} else if ((ag >= 0) && (bg >= 0)) {
		return xaBeA64Emit([]any{alSym("cmp-r"), ag, bg}, st)
	} else if (ag >= 0) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opB, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64Emit([]any{alSym("cmp-r"), ag, 16}, __th_2)
	} else if (!(cImm == nil)) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opA, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64Emit(cImm, __th_2)
	} else if (bg >= 0) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opA, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64Emit([]any{alSym("cmp-r"), 16, bg}, __th_2)
	} else {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opA, 17, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeA64LoadOpGpr(opB, 16, locMap, vmap, fr, nil, dataMap, __th_2)
		return xaBeA64Emit([]any{alSym("cmp-r"), 17, 16}, __th_3)
	}
}

// Emit an integer comparison and materialize a 0/1 boolean via `cset`.
func xaBeA64EmitCmpB1(cc any, dXloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeA64OpGprId(dXloc)
	cres := xaBeA64EmitCmpFlagsCc(
		cc,
		func() any { if (dg >= 0) { return []any{dg} }; return nil }(),
		opA,
		opB,
		locMap,
		vmap,
		fr,
		dataMap,
		st,
	)
	effCc := alHead(cres)
	st1 := alTail(cres)
	rD := func() any { if (dg >= 0) { return dg }; return 16 }()
	__th_1 := st1
	__th_2 := xaBeA64Emit([]any{alSym("cset"), rD, effCc}, __th_1)
	return xaBeA64StoreGpr(dXloc, rD, __th_2)
}

// Lower shifts with direct GPR sources when no input width normalization is needed.
func xaBeA64EmitShift(skind any, dty any, dstXloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeA64OpGprId(dstXloc)
	rD := func() any { if (dg >= 0) { return dg }; return 16 }()
	isShr := alEqual(skind, "shr")
	isSar := alEqual(skind, "sar")
	sub64Rshift := alAnd(
		alOr(isShr, func() any { return isSar }),
		func() any {
			return (alEqual(dty, "i8") || alEqual(dty, "i16") || alEqual(dty, "i32"))
		},
	)
	aVarP := alEq(xaAirVOpTag(opA), alSym("var"))
	bVarP := alEq(xaAirVOpTag(opB), alSym("var"))
	ag := func() any { if alTruthy(aVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
	bg := func() any { if alTruthy(bVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)) }; return -1 }()
	if alEq(xaAirVOpTag(opB), alSym("imm-i")) {
		cnt := alMod(xaAirVOpArg1(opB), 64)
		direct := ((ag >= 0) && (!alTruthy(sub64Rshift)) && (cnt > 0))
		ra := func() any { if alTruthy(direct) { return ag }; return rD }()
		s0 := func() any { if alTruthy(direct) { return st }; return xaBeA64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, st) }()
		s1 := func() any { if alTruthy(sub64Rshift) { return xaBeA64WrapRegWidth(rD, dty, isSar, s0) }; return s0 }()
		s2 := func() any {
			if (cnt == 0) {
				return s1
			} else if alEqual(skind, "shl") {
				return xaBeA64Emit([]any{alSym("ubfm"), rD, ra, alWrap((64 - cnt)), alWrap((63 - cnt))}, s1)
			} else if alTruthy(isShr) {
				return xaBeA64Emit([]any{alSym("ubfm"), rD, ra, cnt, 63}, s1)
			} else {
				return xaBeA64Emit([]any{alSym("sbfm"), rD, ra, cnt, 63}, s1)
			}
		}()
		__th_1 := s2
		__th_2 := xaBeA64WrapRegWidth(rD, dty, true, __th_1)
		return xaBeA64StoreGpr(dstXloc, rD, __th_2)
	} else {
		vop := func() any {
			if alEqual(skind, "shl") {
				return alSym("lslv")
			} else if alTruthy(isShr) {
				return alSym("lsrv")
			} else {
				return alSym("asrv")
			}
		}()
		rb := func() any { if (bg >= 0) { return bg }; return 17 }()
		s0 := func() any { if (bg < 0) { return xaBeA64LoadOpGpr(opB, 17, locMap, vmap, fr, nil, dataMap, st) }; return st }()
		ra := func() any {
			if alTruthy(sub64Rshift) {
				return 16
			} else if (ag >= 0) {
				return ag
			} else {
				return 16
			}
		}()
		s1 := func() any {
			if alTruthy(sub64Rshift) {
				__th_1 := s0
				__th_2 := xaBeA64LoadOpGpr(opA, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64WrapRegWidth(16, dty, isSar, __th_2)
			} else if (ag < 0) {
				return xaBeA64LoadOpGpr(opA, 16, locMap, vmap, fr, nil, dataMap, s0)
			} else {
				return s0
			}
		}()
		s2 := func() any {
			__th_1 := s1
			__th_2 := xaBeA64Emit([]any{vop, rD, ra, rb}, __th_1)
			return xaBeA64WrapRegWidth(rD, dty, true, __th_2)
		}()
		return xaBeA64StoreGpr(dstXloc, rD, s2)
	}
}

// Signed/unsigned div/rem (AArch64 sdiv handles INT64_MIN/-1 -> INT64_MIN directly; guards div0 unless `(attr nz t)`).
// Uses 32-bit `udiv32` when `(attr u32 t)` proves both operands fit in [0, 2^32-1], and stages constant operands
// in scratch `x16`/`x17` when `not rem-p` to avoid spilling live allocated GPRs.
func xaBeA64EmitDivrem(opstr any, d0Ty any, dstXloc any, opA any, opB any, attrs any, locMap any, vmap any, fr any, dataMap any, st any) any {
	signedP := (alEqual(opstr, "l.sdiv") || alEqual(opstr, "l.srem"))
	remP := (alEqual(opstr, "l.srem") || alEqual(opstr, "l.urem"))
	nzP := xaBeA64AttrFlagP(attrs, "nz")
	u32P := alAnd(
		(!alTruthy(signedP)),
		func() any {
			return alAnd(
				(!alTruthy(remP)),
				func() any {
					return alAnd(alEqual(alStr(d0Ty), "i64"), func() any { return xaBeA64AttrFlagP(attrs, "u32") })
				},
			)
		},
	)
	wty := alStr(d0Ty)
	sub64P := (alEqual(wty, "i8") || alEqual(wty, "i16") || alEqual(wty, "i32"))
	dg := xaBeA64OpGprId(dstXloc)
	ag := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
	bg := func() any { if alEq(xaAirVOpTag(opB), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)) }; return -1 }()
	aConstP := alEq(xaAirVOpTag(opA), alSym("imm-i"))
	bConstP := alEq(xaAirVOpTag(opB), alSym("imm-i"))
	forb := func() any {
		f0 := func() any { if (dg >= 0) { return []any{dg} }; return nil }()
		f1 := func() any { if (ag >= 0) { return alCons(ag, f0) }; return f0 }()
		if (bg >= 0) {
			return alCons(bg, f1)
		} else {
			return f1
		}
	}()
	t0 := xaBeA64PickGprTemp(forb)
	t1 := xaBeA64PickGprTemp(alCons(t0, forb))
	tmp0 := xaBeA64FrTmp0(fr)
	tmp1 := xaBeA64FrTmp1(fr)
	useS16A := alAnd(
		(!alTruthy(remP)),
		func() any {
			return alAnd((!alTruthy(sub64P)), func() any { return alAnd((ag < 0), func() any { return aConstP }) })
		},
	)
	useS17B := alAnd(
		(!alTruthy(remP)),
		func() any {
			return alAnd((!alTruthy(sub64P)), func() any { return alAnd((bg < 0), func() any { return bConstP }) })
		},
	)
	ra := func() any {
		if ((ag >= 0) && (!alTruthy(sub64P))) {
			return ag
		} else if alTruthy(useS16A) {
			return 16
		} else {
			return t0
		}
	}()
	rb := func() any {
		if ((bg >= 0) && (!alTruthy(sub64P))) {
			return bg
		} else if alTruthy(useS17B) {
			return 17
		} else {
			return t1
		}
	}()
	saveT0 := ((!(ra == ag)) && (!alTruthy(useS16A)))
	saveT1 := ((!(rb == bg)) && (!alTruthy(useS17B)))
	loadA := (!(ra == ag))
	loadB := (!(rb == bg))
	rD := func() any { if (dg >= 0) { return dg }; return 16 }()
	s0 := func() any { if alTruthy(saveT0) { return xaBeA64EmitStoreOff(alSym("x"), ra, 29, tmp0, 17, st) }; return st }()
	s1 := func() any { if alTruthy(saveT1) { return xaBeA64EmitStoreOff(alSym("x"), rb, 29, tmp1, 17, s0) }; return s0 }()
	s2 := func() any {
		if alTruthy(loadA) {
			__th_1 := s1
			__th_2 := xaBeA64LoadOpGpr(opA, ra, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64WrapRegWidth(ra, wty, signedP, __th_2)
		} else {
			return s1
		}
	}()
	s3 := func() any {
		if alTruthy(loadB) {
			__th_1 := s2
			__th_2 := xaBeA64LoadOpGpr(opB, rb, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64WrapRegWidth(rb, wty, signedP, __th_2)
		} else {
			return s2
		}
	}()
	divOp := func() any {
		if alTruthy(signedP) {
			return alSym("sdiv")
		} else if alTruthy(u32P) {
			return alSym("udiv32")
		} else {
			return alSym("udiv")
		}
	}()
	s4 := func() any {
		if alTruthy(nzP) {
			return s3
		} else {
			lzR := xaBeA64NewLbl(".La_divz_", s3)
			ldivz := alHead(lzR)
			__th_1 := alTail(lzR)
			__th_2 := xaBeA64Emit([]any{alSym("cbz"), rb, ldivz}, __th_1)
			__th_3 := xaBeA64EmitCold([]any{alSym("lbl"), ldivz}, __th_2)
			return xaBeA64EmitTrapCallCold("rt_div_zero", fr, __th_3)
		}
	}()
	s5 := func() any {
		if alTruthy(remP) {
			__th_1 := s4
			__th_2 := xaBeA64Emit([]any{divOp, 16, ra, rb}, __th_1)
			return xaBeA64Emit([]any{alSym("msub"), rD, 16, rb, ra}, __th_2)
		} else {
			return xaBeA64Emit([]any{divOp, rD, ra, rb}, s4)
		}
	}()
	s6 := xaBeA64WrapRegWidth(rD, wty, true, s5)
	s7 := func() any { if (alTruthy(saveT1) && (!(rb == rD))) { return xaBeA64EmitLoadOff(alSym("x"), rb, 29, tmp1, 17, s6) }; return s6 }()
	s8 := func() any { if (alTruthy(saveT0) && (!(ra == rD))) { return xaBeA64EmitLoadOff(alSym("x"), ra, 29, tmp0, 17, s7) }; return s7 }()
	return xaBeA64StoreGpr(dstXloc, rD, s8)
}

// Compute effective address (base + off) into `addr-reg` (never clobbers addr-reg before reading base/off)
func xaBeA64EmitAddrAdd(addrReg any, opBase any, opOff any, locMap any, vmap any, fr any, dataMap any, st any) any {
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bXloc := func() any { if alTruthy(bVarP) { return xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) }; return nil }()
	bg := func() any { if alTruthy(bVarP) { return xaBeA64OpGprId(bXloc) }; return -1 }()
	offImmP := alEq(xaAirVOpTag(opOff), alSym("imm-i"))
	immOff := func() any { if alTruthy(offImmP) { return xaAirVOpArg1(opOff) }; return 0 }()
	if ((bg >= 0) && alTruthy(offImmP)) {
		return xaBeA64EmitAddOff(
			addrReg,
			bg,
			immOff,
			func() any { if (addrReg == 17) { return 16 }; return 17 }(),
			st,
		)
	} else if alTruthy(offImmP) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64EmitAddOff(
			addrReg,
			addrReg,
			immOff,
			func() any { if (addrReg == 17) { return 16 }; return 17 }(),
			__th_2,
		)
	} else {
		oVarP := alEq(xaAirVOpTag(opOff), alSym("var"))
		og := func() any { if alTruthy(oVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) }; return -1 }()
		if (alTruthy(oVarP) && (og >= 0) && (!(og == addrReg))) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64Emit([]any{alSym("add-r"), addrReg, addrReg, og}, __th_2)
		} else if (!(addrReg == 17)) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opOff, 17, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, __th_2)
			return xaBeA64Emit([]any{alSym("add-r"), addrReg, addrReg, 17}, __th_3)
		} else {
			t0 := xaBeA64PickGprTemp(func() any { if (bg >= 0) { return []any{addrReg, bg} }; return []any{addrReg} }())
			tmp2 := xaBeA64FrTmp2(fr)
			__th_1 := st
			__th_2 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp2, 17, __th_1)
			__th_3 := xaBeA64LoadOpGpr(opOff, t0, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeA64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("add-r"), addrReg, addrReg, t0}, __th_4)
			return xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp2, 17, __th_5)
		}
	}
}

// Load a typed value (f64/f32/b1/i8/i16/i32/i64/val) from `[base + disp]` with sign extension or b1 normalization.
func xaBeA64LoadFromMem(dstXloc any, ty any, baseReg any, disp any, fr any, st any) any {
	if alEqual(ty, "f64") {
		dx := xaBeA64OpFprId(dstXloc)
		if (dx >= 0) {
			return xaBeA64EmitLoadOff(alSym("d"), dx, baseReg, disp, 17, st)
		} else {
			__th_1 := st
			__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, baseReg, disp, 17, __th_1)
			return xaBeA64StoreGpr(dstXloc, 16, __th_2)
		}
	} else if alEqual(ty, "f32") {
		dx := xaBeA64OpFprId(dstXloc)
		if (dx >= 0) {
			return xaBeA64EmitLoadOff(alSym("s"), dx, baseReg, disp, 17, st)
		} else {
			__th_1 := st
			__th_2 := xaBeA64EmitLoadOff(alSym("w"), 16, baseReg, disp, 17, __th_1)
			return xaBeA64StoreGpr(dstXloc, 16, __th_2)
		}
	} else if alEqual(ty, "b1") {
		dg := xaBeA64OpGprId(dstXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		__th_1 := st
		__th_2 := xaBeA64EmitLoadOff(alSym("b"), rd, baseReg, disp, 17, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), rd, 0}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("cset"), rd, "ne"}, __th_3)
		return xaBeA64StoreGpr(dstXloc, rd, __th_4)
	} else if (alEqual(ty, "i8") || alEqual(ty, "i16") || alEqual(ty, "i32")) {
		dg := xaBeA64OpGprId(dstXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		wk := func() any {
			if alEqual(ty, "i8") {
				return alSym("sb")
			} else if alEqual(ty, "i16") {
				return alSym("sh")
			} else {
				return alSym("sw")
			}
		}()
		__th_1 := st
		__th_2 := xaBeA64EmitLoadOff(wk, rd, baseReg, disp, 17, __th_1)
		return xaBeA64StoreGpr(dstXloc, rd, __th_2)
	} else {
		dg := xaBeA64OpGprId(dstXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		__th_1 := st
		__th_2 := xaBeA64EmitLoadOff(alSym("x"), rd, baseReg, disp, 17, __th_1)
		return xaBeA64StoreGpr(dstXloc, rd, __th_2)
	}
}

// Verify one GPR id is a valid non-scratch register (`0..30` excluding `x16`/`x17`) for register-offset loads/stores.
func xaBeA64RegOkP(r any) any {
	return ((r >= 0) && (r <= 30) && (!(r == 16)) && (!(r == 17)))
}

// Emit one register-offset load `[base, idx, LSL #scale]` into `dst-xloc` (supporting GPR, FP, b1, and signed/unsigned widths).
func xaBeA64EmitRegoffLoad(dstXloc any, mty any, zextP any, base any, idx any, sbit any, fr any, st any) any {
	if (alEqual(mty, "f64") || alEqual(mty, "f32")) {
		dx := xaBeA64OpFprId(dstXloc)
		fop := func() any { if alEqual(mty, "f64") { return alSym("ldr-rd") }; return alSym("ldr-rs") }()
		gop := func() any { if alEqual(mty, "f64") { return alSym("ldr-rx") }; return alSym("ldr-rw") }()
		if (dx >= 0) {
			return xaBeA64Emit([]any{fop, dx, base, idx, sbit}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{gop, 16, base, idx, sbit}, __th_1)
			return xaBeA64StoreGpr(dstXloc, 16, __th_2)
		}
	} else if alEqual(mty, "b1") {
		dg := xaBeA64OpGprId(dstXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldr-rb"), rd, base, idx, 0}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), rd, 0}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("cset"), rd, "ne"}, __th_3)
		return xaBeA64StoreGpr(dstXloc, rd, __th_4)
	} else {
		dg := xaBeA64OpGprId(dstXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		lop := func() any {
			if alEqual(mty, "i8") {
				if alTruthy(zextP) {
					return alSym("ldr-rb")
				} else {
					return alSym("ldrsb-rx")
				}
			} else if alEqual(mty, "i16") {
				if alTruthy(zextP) {
					return alSym("ldr-rh")
				} else {
					return alSym("ldrsh-rx")
				}
			} else if alEqual(mty, "i32") {
				if alTruthy(zextP) {
					return alSym("ldr-rw")
				} else {
					return alSym("ldrsw-rx")
				}
			} else {
				return alSym("ldr-rx")
			}
		}()
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{lop, rd, base, idx, sbit}, __th_1)
		return xaBeA64StoreGpr(dstXloc, rd, __th_2)
	}
}

// Lower `l.load*`: emits zero-offset `ldar-*` for acquire/SC atomics, direct `[base + disp]`, register-offset `[base, off]`
// (even when one of `base`/`off` is spilled, loading into `x16`), or general computed address.
func xaBeA64EmitLoadEx(dstXloc any, args any, dty any, atomP any, zextP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	mty := alStr(func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return dty }())
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opOff := nth(1, rem)
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bXloc := func() any { if alTruthy(bVarP) { return xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) }; return nil }()
	bg := func() any { if alTruthy(bVarP) { return xaBeA64OpGprId(bXloc) }; return -1 }()
	offImmP := alEq(xaAirVOpTag(opOff), alSym("imm-i"))
	oVarP := alEq(xaAirVOpTag(opOff), alSym("var"))
	og := func() any { if alTruthy(oVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) }; return -1 }()
	if alTruthy(atomP) {
		dg := xaBeA64OpGprId(dstXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		ldarOp := func() any {
			if (alEqual(mty, "b1") || alEqual(mty, "i8")) {
				return alSym("ldar-b")
			} else if alEqual(mty, "i16") {
				return alSym("ldar-h")
			} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
				return alSym("ldar-w")
			} else {
				return alSym("ldar-x")
			}
		}()
		s1 := func() any {
			__th_1 := st
			__th_2 := xaBeA64EmitAddrAdd(16, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64Emit([]any{ldarOp, rd, 16}, __th_2)
		}()
		s2 := func() any {
			if alEqual(mty, "b1") {
				__th_1 := s1
				__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), rd, 0}, __th_1)
				return xaBeA64Emit([]any{alSym("cset"), rd, "ne"}, __th_2)
			} else if ((!alTruthy(zextP)) && (alEqual(mty, "i8") || alEqual(mty, "i16") || alEqual(mty, "i32"))) {
				return xaBeA64WrapRegWidth(rd, mty, true, s1)
			} else {
				return s1
			}
		}()
		return xaBeA64StoreGpr(dstXloc, rd, s2)
	} else if ((bg >= 0) && alTruthy(offImmP)) {
		disp := xaAirVOpArg1(opOff)
		if (alTruthy(zextP) && (alEqual(mty, "i8") || alEqual(mty, "i16") || alEqual(mty, "i32"))) {
			dg := xaBeA64OpGprId(dstXloc)
			rd := func() any { if (dg >= 0) { return dg }; return 16 }()
			wk := func() any {
				if alEqual(mty, "i8") {
					return alSym("b")
				} else if alEqual(mty, "i16") {
					return alSym("h")
				} else {
					return alSym("w")
				}
			}()
			__th_1 := st
			__th_2 := xaBeA64EmitLoadOff(wk, rd, bg, disp, 17, __th_1)
			return xaBeA64StoreGpr(dstXloc, rd, __th_2)
		} else {
			return xaBeA64LoadFromMem(dstXloc, mty, bg, disp, fr, st)
		}
	} else if alTruthy(offImmP) {
		disp := xaAirVOpArg1(opOff)
		s1 := xaBeA64LoadOpGpr(opBase, 16, locMap, vmap, fr, nil, dataMap, st)
		if (alTruthy(zextP) && (alEqual(mty, "i8") || alEqual(mty, "i16") || alEqual(mty, "i32"))) {
			dg := xaBeA64OpGprId(dstXloc)
			rd := func() any { if (dg >= 0) { return dg }; return 16 }()
			wk := func() any {
				if alEqual(mty, "i8") {
					return alSym("b")
				} else if alEqual(mty, "i16") {
					return alSym("h")
				} else {
					return alSym("w")
				}
			}()
			__th_1 := s1
			__th_2 := xaBeA64EmitLoadOff(wk, rd, 16, disp, 17, __th_1)
			return xaBeA64StoreGpr(dstXloc, rd, __th_2)
		} else {
			return xaBeA64LoadFromMem(dstXloc, mty, 16, disp, fr, s1)
		}
	} else if alTruthy(xaBeA64RegOffRegsOkP(bg, og)) {
		return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, bg, og, 0, fr, st)
	} else if alTruthy(xaBeA64RegOkP(og)) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opBase, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, 16, og, 0, fr, __th_2)
	} else if alTruthy(xaBeA64RegOkP(bg)) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opOff, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, bg, 16, 0, fr, __th_2)
	} else {
		s1 := xaBeA64EmitAddrAdd(16, opBase, opOff, locMap, vmap, fr, dataMap, st)
		if (alTruthy(zextP) && (alEqual(mty, "i8") || alEqual(mty, "i16") || alEqual(mty, "i32"))) {
			dg := xaBeA64OpGprId(dstXloc)
			rd := func() any { if (dg >= 0) { return dg }; return 16 }()
			wk := func() any {
				if alEqual(mty, "i8") {
					return alSym("b")
				} else if alEqual(mty, "i16") {
					return alSym("h")
				} else {
					return alSym("w")
				}
			}()
			__th_1 := s1
			__th_2 := xaBeA64EmitLoadOff(wk, rd, 16, 0, 17, __th_1)
			return xaBeA64StoreGpr(dstXloc, rd, __th_2)
		} else {
			return xaBeA64LoadFromMem(dstXloc, mty, 16, 0, fr, s1)
		}
	}
}

// Lower `l.load*` without forced zero-extension via `xa-be-a64-emit-load-ex`.
func xaBeA64EmitLoad(dstXloc any, args any, dty any, atomP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeA64EmitLoadEx(dstXloc, args, dty, atomP, nil, locMap, vmap, fr, dataMap, st)
}

// Load an operand into an FPR using `tmp-gpr` for constants, narrowing f64 immediates via `fcvt-sd` for f32.
func xaBeA64LoadOpFprTypedWithTmp(op any, ety any, freg any, tmpGpr any, locMap any, vmap any, fr any, dataMap any, st any) any {
	st1 := xaBeA64LoadOpFprWithTmp(op, freg, tmpGpr, locMap, vmap, fr, dataMap, st)
	if (alEqual(ety, "f32") && (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return xaBeA64Emit([]any{alSym("fcvt-sd"), freg, freg}, st1)
	} else {
		return st1
	}
}

// Load an operand into an FPR with f32 immediate narrowing, using default scratch `x16`.
func xaBeA64LoadOpFprTyped(op any, ety any, freg any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeA64LoadOpFprTypedWithTmp(op, ety, freg, 16, locMap, vmap, fr, dataMap, st)
}

// Store a typed value to `[base + disp]`, emitting `stlr-*` for release/SC atomics without clobbering `base`.
func xaBeA64StoreToMem(ty any, baseReg any, disp any, opVal any, atomP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
	vXloc := func() any { if alTruthy(vVarP) { return xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) }; return nil }()
	vg := func() any { if alTruthy(vVarP) { return xaBeA64OpGprId(vXloc) }; return -1 }()
	vx := func() any { if alTruthy(vVarP) { return xaBeA64OpFprId(vXloc) }; return -1 }()
	ctmp := func() any { if (baseReg == 16) { return 17 }; return 16 }()
	if alTruthy(atomP) {
		areg := func() any { if (baseReg == 17) { return 16 }; return 17 }()
		stlrOp := func() any {
			if (alEqual(ty, "b1") || alEqual(ty, "i8")) {
				return alSym("stlr-b")
			} else if alEqual(ty, "i16") {
				return alSym("stlr-h")
			} else if (alEqual(ty, "i32") || alEqual(ty, "f32")) {
				return alSym("stlr-w")
			} else {
				return alSym("stlr-x")
			}
		}()
		plainIntP := ((!(alEqual(ty, "b1"))) && (!(alEqual(ty, "f32"))) && (!(alEqual(ty, "f64"))))
		imm0P := alAnd(
			plainIntP,
			func() any {
				return (alEq(xaAirVOpTag(opVal), alSym("imm-i")) && alEqual(xaAirVOpArg1(opVal), 0))
			},
		)
		if (alTruthy(plainIntP) && ((vg >= 0) || alTruthy(imm0P))) {
			vreg := func() any { if (vg >= 0) { return vg }; return 31 }()
			if alEqual(disp, 0) {
				return xaBeA64Emit([]any{stlrOp, vreg, baseReg}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeA64EmitAddOff(
					areg,
					baseReg,
					disp,
					func() any { if (areg == 17) { return 16 }; return 17 }(),
					__th_1,
				)
				return xaBeA64Emit([]any{stlrOp, vreg, areg}, __th_2)
			}
		} else if (alTruthy(plainIntP) && alEqual(disp, 0)) {
			vreg := func() any { if (baseReg == 16) { return 17 }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opVal, vreg, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64Emit([]any{stlrOp, vreg, baseReg}, __th_2)
		} else if (alTruthy(plainIntP) &&
			(!(baseReg == 16)) &&
			(!(baseReg == 17)) &&
			(disp >= -4095) &&
			(disp <= 4095)) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opVal, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64EmitAddOff(17, baseReg, disp, 17, __th_2)
			return xaBeA64Emit([]any{stlrOp, 16, 17}, __th_3)
		} else {
			t0 := xaBeA64PickGprTemp([]any{baseReg})
			tmp1 := xaBeA64FrTmp1(fr)
			s0 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp1, 17, st)
			s1 := func() any {
				if alEqual(ty, "f32") {
					__th_1 := s0
					__th_2 := xaBeA64LoadOpFprTypedWithTmp(opVal, "f32", 30, ctmp, locMap, vmap, fr, dataMap, __th_1)
					return xaBeA64Emit([]any{alSym("fmov-xs"), t0, 30}, __th_2)
				} else if alEqual(ty, "f64") {
					__th_1 := s0
					__th_2 := xaBeA64LoadOpFprWithTmp(opVal, 30, ctmp, locMap, vmap, fr, dataMap, __th_1)
					return xaBeA64Emit([]any{alSym("fmov-xd"), t0, 30}, __th_2)
				} else {
					return xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, s0)
				}
			}()
			s2 := func() any {
				if alEqual(ty, "b1") {
					__th_1 := s1
					__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), t0, 0}, __th_1)
					return xaBeA64Emit([]any{alSym("cset"), t0, "ne"}, __th_2)
				} else {
					return s1
				}
			}()
			__th_1 := s2
			__th_2 := xaBeA64EmitAddOff(
				areg,
				baseReg,
				disp,
				func() any { if (areg == 17) { return 16 }; return 17 }(),
				__th_1,
			)
			__th_3 := xaBeA64Emit([]any{stlrOp, t0, areg}, __th_2)
			return xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp1, 17, __th_3)
		}
	} else if alEqual(ty, "f64") {
		if (vx >= 0) {
			return xaBeA64EmitStoreOff(
				alSym("d"),
				vx,
				baseReg,
				disp,
				func() any { if (baseReg == 17) { return 16 }; return 17 }(),
				st,
			)
		} else {
			__th_1 := st
			__th_2 := xaBeA64LoadOpFprWithTmp(opVal, 30, ctmp, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64EmitStoreOff(
				alSym("d"),
				30,
				baseReg,
				disp,
				func() any { if (baseReg == 17) { return 16 }; return 17 }(),
				__th_2,
			)
		}
	} else if alEqual(ty, "f32") {
		if (vx >= 0) {
			return xaBeA64EmitStoreOff(
				alSym("s"),
				vx,
				baseReg,
				disp,
				func() any { if (baseReg == 17) { return 16 }; return 17 }(),
				st,
			)
		} else {
			__th_1 := st
			__th_2 := xaBeA64LoadOpFprTypedWithTmp(opVal, "f32", 30, ctmp, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64EmitStoreOff(
				alSym("s"),
				30,
				baseReg,
				disp,
				func() any { if (baseReg == 17) { return 16 }; return 17 }(),
				__th_2,
			)
		}
	} else if alEqual(ty, "b1") {
		th := func() any { if (baseReg == 17) { return 16 }; return 17 }()
		if (!(baseReg == 16)) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opVal, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), 16, 0}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("cset"), 16, "ne"}, __th_3)
			return xaBeA64EmitStoreOff(alSym("b"), 16, baseReg, disp, 17, __th_4)
		} else if alTruthy(xaBeA64OffDirectP(disp, 1)) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opVal, 17, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), 17, 0}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("cset"), 17, "ne"}, __th_3)
			return xaBeA64EmitStoreOff(alSym("b"), 17, baseReg, disp, 17, __th_4)
		} else {
			t0 := xaBeA64PickGprTemp([]any{baseReg})
			tmp1 := xaBeA64FrTmp1(fr)
			__th_1 := st
			__th_2 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp1, 17, __th_1)
			__th_3 := xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("cmp-i"), t0, 0}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("cset"), t0, "ne"}, __th_4)
			__th_6 := xaBeA64EmitStoreOff(alSym("b"), t0, baseReg, disp, th, __th_5)
			return xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp1, 17, __th_6)
		}
	} else {
		wk := func() any {
			if alEqual(ty, "i8") {
				return alSym("b")
			} else if alEqual(ty, "i16") {
				return alSym("h")
			} else if alEqual(ty, "i32") {
				return alSym("w")
			} else {
				return alSym("x")
			}
		}()
		th := func() any { if (baseReg == 17) { return 16 }; return 17 }()
		if (vg >= 0) {
			return xaBeA64EmitStoreOff(wk, vg, baseReg, disp, th, st)
		} else if (alEq(xaAirVOpTag(opVal), alSym("imm-i")) && alEqual(xaAirVOpArg1(opVal), 0)) {
			return xaBeA64EmitStoreOff(wk, 31, baseReg, disp, th, st)
		} else if (!(baseReg == 16)) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opVal, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64EmitStoreOff(wk, 16, baseReg, disp, 17, __th_2)
		} else if alTruthy(xaBeA64OffDirectP(disp, xaBeA64WkScale(wk))) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opVal, 17, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64EmitStoreOff(wk, 17, baseReg, disp, 17, __th_2)
		} else {
			t0 := xaBeA64PickGprTemp([]any{baseReg})
			tmp1 := xaBeA64FrTmp1(fr)
			__th_1 := st
			__th_2 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp1, 17, __th_1)
			__th_3 := xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeA64EmitStoreOff(wk, t0, baseReg, disp, th, __th_3)
			return xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp1, 17, __th_4)
		}
	}
}

// Lower `l.store` / `l.store.vol` / `l.store.rel` / `l.store.sc` via direct `[base + disp]` or computed address in `x16`.
func xaBeA64EmitStore(args any, atomP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opOff := nth(1, rem)
	opVal := nth(2, rem)
	mty := alStr(func() any {
		if alTruthy(hasTy) {
			return xaAirVOpArg1(alHead(args))
		} else if alEq(xaAirVOpTag(opVal), alSym("var")) {
			if alHas(vmap, xaAirVOpArg1(opVal)) {
				return "val"
			} else {
				return "i64"
			}
		} else {
			return "i64"
		}
	}())
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bXloc := func() any { if alTruthy(bVarP) { return xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) }; return nil }()
	bg := func() any { if alTruthy(bVarP) { return xaBeA64OpGprId(bXloc) }; return -1 }()
	offImmP := alEq(xaAirVOpTag(opOff), alSym("imm-i"))
	oVarP := alEq(xaAirVOpTag(opOff), alSym("var"))
	og := func() any { if alTruthy(oVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) }; return -1 }()
	if ((bg >= 0) && alTruthy(offImmP) && (!alTruthy(atomP))) {
		return xaBeA64StoreToMem(mty, bg, xaAirVOpArg1(opOff), opVal, nil, locMap, vmap, fr, dataMap, st)
	} else if (alTruthy(offImmP) && (!alTruthy(atomP))) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opBase, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64StoreToMem(mty, 16, xaAirVOpArg1(opOff), opVal, nil, locMap, vmap, fr, dataMap, __th_2)
	} else if ((!alTruthy(atomP)) &&
		(!(alEqual(mty, "b1"))) &&
		(!(alEqual(mty, "f64"))) &&
		(!(alEqual(mty, "f32"))) &&
		(alTruthy(xaBeA64RegOkP(bg)) || alTruthy(xaBeA64RegOkP(og)))) {
		vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
		vg := func() any { if alTruthy(vVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) }; return -1 }()
		zP := (alEq(xaAirVOpTag(opVal), alSym("imm-i")) && alEqual(xaAirVOpArg1(opVal), 0))
		sop := func() any {
			if alEqual(mty, "i8") {
				return alSym("str-rb")
			} else if alEqual(mty, "i16") {
				return alSym("str-rh")
			} else if alEqual(mty, "i32") {
				return alSym("str-rw")
			} else {
				return alSym("str-rx")
			}
		}()
		if alTruthy(xaBeA64RegOffRegsOkP(bg, og)) {
			if (vg >= 0) {
				return xaBeA64Emit([]any{sop, vg, bg, og, 0}, st)
			} else if alTruthy(zP) {
				return xaBeA64Emit([]any{sop, 31, bg, og, 0}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(opVal, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64Emit([]any{sop, 16, bg, og, 0}, __th_2)
			}
		} else if (alTruthy(xaBeA64RegOkP(og)) && (alTruthy(xaBeA64RegOkP(vg)) || alTruthy(zP))) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opBase, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64Emit(
				[]any{sop, func() any { if alTruthy(zP) { return 31 }; return vg }(), 16, og, 0},
				__th_2,
			)
		} else if (alTruthy(xaBeA64RegOkP(bg)) && (alTruthy(xaBeA64RegOkP(vg)) || alTruthy(zP))) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(opOff, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64Emit(
				[]any{sop, func() any { if alTruthy(zP) { return 31 }; return vg }(), bg, 16, 0},
				__th_2,
			)
		} else {
			__th_1 := st
			__th_2 := xaBeA64EmitAddrAdd(16, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64StoreToMem(mty, 16, 0, opVal, nil, locMap, vmap, fr, dataMap, __th_2)
		}
	} else {
		__th_1 := st
		__th_2 := xaBeA64EmitAddrAdd(16, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
		return xaBeA64StoreToMem(mty, 16, 0, opVal, atomP, locMap, vmap, fr, dataMap, __th_2)
	}
}

// Compute indexed byte address `base + idx * scale + disp` into `areg` without clobbering live vregs.
func xaBeA64EmitIdxAddr(areg any, opBase any, opIdx any, opSc any, opDisp any, locMap any, vmap any, fr any, dataMap any, st any) any {
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bg := func() any { if alTruthy(bVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	ig := func() any { if alEq(xaAirVOpTag(opIdx), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr)) }; return -1 }()
	scVarP := ((!(opSc == nil)) && alEq(xaAirVOpTag(opSc), alSym("var")))
	sg := func() any { if alTruthy(scVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opSc), locMap, vmap, fr)) }; return -1 }()
	dispVarP := ((!(opDisp == nil)) && alEq(xaAirVOpTag(opDisp), alSym("var")))
	dg := func() any { if alTruthy(dispVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opDisp), locMap, vmap, fr)) }; return -1 }()
	scImmP := ((!(opSc == nil)) && alEq(xaAirVOpTag(opSc), alSym("imm-i")))
	scVal := func() any {
		if (opSc == nil) {
			return 8
		} else if alTruthy(scImmP) {
			return xaAirVOpArg1(opSc)
		} else {
			return -1
		}
	}()
	dispImmP := ((opDisp == nil) || alEq(xaAirVOpTag(opDisp), alSym("imm-i")))
	dispVal := func() any { if ((!(opDisp == nil)) && alTruthy(dispImmP)) { return xaAirVOpArg1(opDisp) }; return 0 }()
	sh := func() any {
		if (scVal == 1) {
			return 0
		} else if (scVal == 2) {
			return 1
		} else if (scVal == 4) {
			return 2
		} else if (scVal == 8) {
			return 3
		} else {
			return -1
		}
	}()
	if ((!(areg == 17)) && alTruthy(dispImmP) && (sh >= 0)) {
		ri := func() any { if ((ig >= 0) && (!(ig == areg))) { return ig }; return 17 }()
		s0 := func() any { if (ri == 17) { return xaBeA64LoadOpGpr(opIdx, 17, locMap, vmap, fr, nil, dataMap, st) }; return st }()
		rb := func() any { if ((bg >= 0) && (!(bg == areg))) { return bg }; return areg }()
		s1 := func() any { if (rb == areg) { return xaBeA64LoadOpGpr(opBase, areg, locMap, vmap, fr, nil, dataMap, s0) }; return s0 }()
		s2 := func() any { if (sh == 0) { return xaBeA64Emit([]any{alSym("add-r"), areg, rb, ri}, s1) }; return xaBeA64Emit([]any{alSym("add-r-lsl"), areg, rb, ri, sh}, s1) }()
		if (!(alEqual(dispVal, 0))) {
			return xaBeA64EmitAddOff(areg, areg, dispVal, 17, s2)
		} else {
			return s2
		}
	} else {
		forb0 := func() any { if (bg >= 0) { return []any{areg, bg} }; return []any{areg} }()
		forb1 := func() any { if (sg >= 0) { return alCons(sg, forb0) }; return forb0 }()
		forb := func() any { if (dg >= 0) { return alCons(dg, forb1) }; return forb1 }()
		t0 := xaBeA64PickGprTemp(forb)
		tmp1 := xaBeA64FrTmp1(fr)
		s0 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp1, 17, st)
		s1 := xaBeA64LoadOpGpr(opIdx, t0, locMap, vmap, fr, nil, dataMap, s0)
		s2 := func() any {
			if (scVal == 1) {
				return s1
			} else if (scVal == 2) {
				return xaBeA64Emit([]any{alSym("ubfm"), t0, t0, 63, 62}, s1)
			} else if (scVal == 4) {
				return xaBeA64Emit([]any{alSym("ubfm"), t0, t0, 62, 61}, s1)
			} else if (scVal == 8) {
				return xaBeA64Emit([]any{alSym("ubfm"), t0, t0, 61, 60}, s1)
			} else if (scVal >= 0) {
				__th_1 := s1
				__th_2 := xaBeA64EmitImm64(17, scVal, __th_1)
				return xaBeA64Emit([]any{alSym("mul"), t0, t0, 17}, __th_2)
			} else {
				__th_1 := s1
				__th_2 := xaBeA64LoadOpGpr(opSc, 17, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64Emit([]any{alSym("mul"), t0, t0, 17}, __th_2)
			}
		}()
		s3 := func() any {
			if ((!(opDisp == nil)) && (!alTruthy(dispImmP))) {
				__th_1 := s2
				__th_2 := xaBeA64LoadOpGpr(opDisp, 17, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64Emit([]any{alSym("add-r"), t0, t0, 17}, __th_2)
			} else {
				return s2
			}
		}()
		s4 := func() any {
			__th_1 := s3
			__th_2 := xaBeA64LoadOpGpr(opBase, areg, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64Emit([]any{alSym("add-r"), areg, areg, t0}, __th_2)
		}()
		s5 := func() any { if (alTruthy(dispImmP) && (!(alEqual(dispVal, 0)))) { return xaBeA64EmitAddOff(areg, areg, dispVal, 17, s4) }; return s4 }()
		return xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp1, 17, s5)
	}
}

// Test whether an optional indexed-memory displacement operand is absent or immediate zero.
func xaBeA64ZeroDispP(opDisp any) any {
	return ((opDisp == nil) || (alEq(xaAirVOpTag(opDisp), alSym("imm-i")) && (xaAirVOpArg1(opDisp) == 0)))
}

// Extract an i32-bounded immediate displacement for indexed addressing, or nil if dynamic.
func xaBeA64DispImm(opDisp any) any {
	if (opDisp == nil) {
		return 0
	} else if (alEq(xaAirVOpTag(opDisp), alSym("imm-i")) && alTruthy(xaBeA64I32Fits(xaAirVOpArg1(opDisp)))) {
		return xaAirVOpArg1(opDisp)
	} else {
		return nil
	}
}

// Extract an immediate index scale factor (defaulting to 8 when omitted), or -1 if dynamic.
func xaBeA64ImmScale(opSc any) any {
	if (opSc == nil) {
		return 8
	} else if alEq(xaAirVOpTag(opSc), alSym("imm-i")) {
		return xaAirVOpArg1(opSc)
	} else {
		return -1
	}
}

// Verify base and index GPRs are valid non-scratch registers (0..30 excluding x16/x17) for register-offset loads/stores.
func xaBeA64RegOffRegsOkP(bg any, ig any) any {
	return ((bg >= 0) &&
		(bg <= 30) &&
		(!(bg == 16)) &&
		(!(bg == 17)) &&
		(ig >= 0) &&
		(ig <= 30) &&
		(!(ig == 16)) &&
		(!(ig == 17)))
}

// Return the natural byte width (1, 2, 4, or 8) of an AIR scalar memory type.
func xaBeA64MtyAccessSize(mty any) any {
	if (alEqual(mty, "f64") || alEqual(mty, "i64") || alEqual(mty, "val") || alEqual(mty, "ptr")) {
		return 8
	} else if (alEqual(mty, "f32") || alEqual(mty, "i32")) {
		return 4
	} else if alEqual(mty, "i16") {
		return 2
	} else if (alEqual(mty, "i8") || alEqual(mty, "b1")) {
		return 1
	} else {
		return 8
	}
}

// Lower `l.loadx` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset loads when scale is 1 or access-size,
// including when either `base` or `idx` is spilled (loaded into `x16` without `tmp1` spill/reload).
func xaBeA64EmitLoadxEx(dstXloc any, args any, dty any, zextP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	mty := alStr(func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return dty }())
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opIdx := nth(1, rem)
	nrem := xaListLen(rem)
	opSc := func() any { if (nrem >= 3) { return nth(2, rem) }; return nil }()
	opDisp := func() any { if (nrem >= 4) { return nth(3, rem) }; return nil }()
	bg := func() any { if alEq(xaAirVOpTag(opBase), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	ig := func() any { if alEq(xaAirVOpTag(opIdx), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr)) }; return -1 }()
	scVal := xaBeA64ImmScale(opSc)
	asz := xaBeA64MtyAccessSize(mty)
	dispVal := xaBeA64DispImm(opDisp)
	scOk := ((!(dispVal == nil)) && ((scVal == 1) || (scVal == asz)))
	sbit := func() any { if (scVal == 1) { return 0 }; return 1 }()
	if (alTruthy(scOk) && alTruthy(xaBeA64RegOffRegsOkP(bg, ig))) {
		hasDisp := (!(dispVal == 0))
		base := func() any { if alTruthy(hasDisp) { return 16 }; return bg }()
		st0 := func() any { if alTruthy(hasDisp) { return xaBeA64EmitAddOff(16, bg, dispVal, 17, st) }; return st }()
		return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, base, ig, sbit, fr, st0)
	} else if (alTruthy(scOk) && alTruthy(xaBeA64RegOkP(ig))) {
		st0 := xaBeA64LoadOpGpr(opBase, 16, locMap, vmap, fr, nil, dataMap, st)
		st1 := func() any { if (!(dispVal == 0)) { return xaBeA64EmitAddOff(16, 16, dispVal, 17, st0) }; return st0 }()
		return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, 16, ig, sbit, fr, st1)
	} else if (alTruthy(scOk) && (dispVal == 0) && alTruthy(xaBeA64RegOkP(bg))) {
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(opIdx, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64EmitRegoffLoad(dstXloc, mty, zextP, bg, 16, sbit, fr, __th_2)
	} else {
		s1 := xaBeA64EmitIdxAddr(16, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, st)
		if (alTruthy(zextP) && (alEqual(mty, "i8") || alEqual(mty, "i16") || alEqual(mty, "i32"))) {
			dg := xaBeA64OpGprId(dstXloc)
			rd := func() any { if (dg >= 0) { return dg }; return 16 }()
			wk := func() any {
				if alEqual(mty, "i8") {
					return alSym("b")
				} else if alEqual(mty, "i16") {
					return alSym("h")
				} else {
					return alSym("w")
				}
			}()
			__th_1 := s1
			__th_2 := xaBeA64EmitLoadOff(wk, rd, 16, 0, 17, __th_1)
			return xaBeA64StoreGpr(dstXloc, rd, __th_2)
		} else {
			return xaBeA64LoadFromMem(dstXloc, mty, 16, 0, fr, s1)
		}
	}
}

// Lower indexed `l.loadx` without forced zero-extension via `xa-be-a64-emit-loadx-ex`.
func xaBeA64EmitLoadx(dstXloc any, args any, dty any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeA64EmitLoadxEx(dstXloc, args, dty, nil, locMap, vmap, fr, dataMap, st)
}

// Lower `l.storex` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset stores when scale is 1 or access-size,
// including when either `base` or `idx` is spilled and the stored value is already in a register or zero.
func xaBeA64EmitStorex(args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opIdx := nth(1, rem)
	nrem := xaListLen(rem)
	opVal := alHead(reverse(rem))
	vty := xaAirVOpType(opVal, valtbl)
	mty := alStr(func() any {
		if alTruthy(hasTy) {
			return xaAirVOpArg1(alHead(args))
		} else if (!(vty == nil)) {
			return vty
		} else {
			return "i64"
		}
	}())
	opSc := func() any { if (nrem >= 4) { return nth(2, rem) }; return nil }()
	opDisp := func() any { if (nrem >= 5) { return nth(3, rem) }; return nil }()
	bg := func() any { if alEq(xaAirVOpTag(opBase), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	ig := func() any { if alEq(xaAirVOpTag(opIdx), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr)) }; return -1 }()
	scVal := xaBeA64ImmScale(opSc)
	asz := xaBeA64MtyAccessSize(mty)
	dispVal := xaBeA64DispImm(opDisp)
	scOk := ((!(dispVal == nil)) && ((scVal == 1) || (scVal == asz)))
	sbit := func() any { if (scVal == 1) { return 0 }; return 1 }()
	vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
	vXloc := func() any { if alTruthy(vVarP) { return xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) }; return nil }()
	vg := func() any { if alTruthy(vVarP) { return xaBeA64OpGprId(vXloc) }; return -1 }()
	vx := func() any { if alTruthy(vVarP) { return xaBeA64OpFprId(vXloc) }; return -1 }()
	zP := (alEq(xaAirVOpTag(opVal), alSym("imm-i")) && alEqual(xaAirVOpArg1(opVal), 0))
	if (alTruthy(scOk) && alTruthy(xaBeA64RegOffRegsOkP(bg, ig))) {
		hasDisp := (!(dispVal == 0))
		base := func() any { if alTruthy(hasDisp) { return 16 }; return bg }()
		vtmp := func() any { if alTruthy(hasDisp) { return 17 }; return 16 }()
		if (alEqual(mty, "f64") || alEqual(mty, "f32")) {
			fop := func() any { if alEqual(mty, "f64") { return alSym("str-rd") }; return alSym("str-rs") }()
			if (vx >= 0) {
				st0 := func() any { if alTruthy(hasDisp) { return xaBeA64EmitAddOff(16, bg, dispVal, 17, st) }; return st }()
				return xaBeA64Emit([]any{fop, vx, base, ig, sbit}, st0)
			} else {
				st0 := xaBeA64LoadOpFprTypedWithTmp(opVal, mty, 30, 16, locMap, vmap, fr, dataMap, st)
				__th_1 := func() any { if alTruthy(hasDisp) { return xaBeA64EmitAddOff(16, bg, dispVal, 17, st0) }; return st0 }()
				return xaBeA64Emit([]any{fop, 30, base, ig, sbit}, __th_1)
			}
		} else if alEqual(mty, "b1") {
			st0 := func() any {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(opVal, vtmp, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), vtmp, 0}, __th_2)
				return xaBeA64Emit([]any{alSym("cset"), vtmp, "ne"}, __th_3)
			}()
			__th_1 := func() any { if alTruthy(hasDisp) { return xaBeA64EmitAddOff(16, bg, dispVal, 17, st0) }; return st0 }()
			return xaBeA64Emit([]any{alSym("str-rb"), vtmp, base, ig, 0}, __th_1)
		} else {
			sop := func() any {
				if alEqual(mty, "i8") {
					return alSym("str-rb")
				} else if alEqual(mty, "i16") {
					return alSym("str-rh")
				} else if alEqual(mty, "i32") {
					return alSym("str-rw")
				} else {
					return alSym("str-rx")
				}
			}()
			if (vg >= 0) {
				st0 := func() any { if alTruthy(hasDisp) { return xaBeA64EmitAddOff(16, bg, dispVal, 17, st) }; return st }()
				return xaBeA64Emit([]any{sop, vg, base, ig, sbit}, st0)
			} else if alTruthy(zP) {
				st0 := func() any { if alTruthy(hasDisp) { return xaBeA64EmitAddOff(16, bg, dispVal, 17, st) }; return st }()
				return xaBeA64Emit([]any{sop, 31, base, ig, sbit}, st0)
			} else {
				st0 := xaBeA64LoadOpGpr(opVal, vtmp, locMap, vmap, fr, nil, dataMap, st)
				__th_1 := func() any { if alTruthy(hasDisp) { return xaBeA64EmitAddOff(16, bg, dispVal, 17, st0) }; return st0 }()
				return xaBeA64Emit([]any{sop, vtmp, base, ig, sbit}, __th_1)
			}
		}
	} else if (alTruthy(scOk) &&
		alTruthy(xaBeA64RegOkP(ig)) &&
		(((alEqual(mty, "f64") || alEqual(mty, "f32")) && (vx >= 0)) ||
			((!(alEqual(mty, "b1"))) &&
				(!(alEqual(mty, "f64"))) &&
				(!(alEqual(mty, "f32"))) &&
				(alTruthy(xaBeA64RegOkP(vg)) || alTruthy(zP))))) {
		st0 := xaBeA64LoadOpGpr(opBase, 16, locMap, vmap, fr, nil, dataMap, st)
		st1 := func() any { if (!(dispVal == 0)) { return xaBeA64EmitAddOff(16, 16, dispVal, 17, st0) }; return st0 }()
		if (alEqual(mty, "f64") || alEqual(mty, "f32")) {
			return xaBeA64Emit(
				[]any{
					func() any { if alEqual(mty, "f64") { return alSym("str-rd") }; return alSym("str-rs") }(),
					vx,
					16,
					ig,
					sbit,
				},
				st1,
			)
		} else {
			sop := func() any {
				if alEqual(mty, "i8") {
					return alSym("str-rb")
				} else if alEqual(mty, "i16") {
					return alSym("str-rh")
				} else if alEqual(mty, "i32") {
					return alSym("str-rw")
				} else {
					return alSym("str-rx")
				}
			}()
			return xaBeA64Emit(
				[]any{sop, func() any { if alTruthy(zP) { return 31 }; return vg }(), 16, ig, sbit},
				st1,
			)
		}
	} else if (alTruthy(scOk) &&
		(dispVal == 0) &&
		alTruthy(xaBeA64RegOkP(bg)) &&
		(((alEqual(mty, "f64") || alEqual(mty, "f32")) && (vx >= 0)) ||
			((!(alEqual(mty, "b1"))) &&
				(!(alEqual(mty, "f64"))) &&
				(!(alEqual(mty, "f32"))) &&
				(alTruthy(xaBeA64RegOkP(vg)) || alTruthy(zP))))) {
		st0 := xaBeA64LoadOpGpr(opIdx, 16, locMap, vmap, fr, nil, dataMap, st)
		if (alEqual(mty, "f64") || alEqual(mty, "f32")) {
			return xaBeA64Emit(
				[]any{
					func() any { if alEqual(mty, "f64") { return alSym("str-rd") }; return alSym("str-rs") }(),
					vx,
					bg,
					16,
					sbit,
				},
				st0,
			)
		} else {
			sop := func() any {
				if alEqual(mty, "i8") {
					return alSym("str-rb")
				} else if alEqual(mty, "i16") {
					return alSym("str-rh")
				} else if alEqual(mty, "i32") {
					return alSym("str-rw")
				} else {
					return alSym("str-rx")
				}
			}()
			return xaBeA64Emit(
				[]any{sop, func() any { if alTruthy(zP) { return 31 }; return vg }(), bg, 16, sbit},
				st0,
			)
		}
	} else {
		__th_1 := st
		__th_2 := xaBeA64EmitIdxAddr(16, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, __th_1)
		return xaBeA64StoreToMem(mty, 16, 0, opVal, nil, locMap, vmap, fr, dataMap, __th_2)
	}
}

// Lower `l.store.wb`: write slot, fast-skip fixnums/nil and nursery-only writes when no arena is active,
// and call `rt_rem_slot` only for old-gen or arena-active pointer writes.
func xaBeA64EmitStoreWb(args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opOff := nth(1, rem)
	opVal := nth(2, rem)
	vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
	vg := func() any { if alTruthy(vVarP) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) }; return -1 }()
	tmp0 := xaBeA64FrTmp0(fr)
	lskipR := xaBeA64NewLbl(".Lwbs_", st)
	lskip := alHead(lskipR)
	lcallR := xaBeA64NewLbl(".Lwbc_", alTail(lskipR))
	lcall := alHead(lcallR)
	st1 := func() any {
		if (vg == 0) {
			__th_1 := alTail(lcallR)
			__th_2 := xaBeA64EmitStoreOff(alSym("x"), 0, 29, tmp0, 17, __th_1)
			__th_3 := xaBeA64EmitAddrAdd(0, opBase, opOff, locMap, vmap, fr, dataMap, __th_2)
			return xaBeA64EmitLoadOff(alSym("x"), 1, 29, tmp0, 17, __th_3)
		} else {
			__th_1 := alTail(lcallR)
			__th_2 := xaBeA64EmitAddrAdd(0, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64LoadOpGpr(opVal, 1, locMap, vmap, fr, nil, dataMap, __th_2)
		}
	}()
	__th_1 := st1
	__th_2 := xaBeA64Emit([]any{alSym("str-x"), 1, 0, 0}, __th_1)
	__th_3 := xaBeA64Emit([]any{alSym("tst-bm"), 1, 0, 2}, __th_2)
	__th_4 := xaBeA64Emit([]any{alSym("bcond"), "eq", lskip}, __th_3)
	__th_5 := xaBeA64Emit([]any{alSym("cmp-i"), 1, 7}, __th_4)
	__th_6 := xaBeA64Emit([]any{alSym("bcond"), "eq", lskip}, __th_5)
	__th_7 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 28, 16}, __th_6)
	__th_8 := xaBeA64Emit([]any{alSym("sub-r"), 16, 0, 16}, __th_7)
	__th_9 := xaBeA64Emit([]any{alSym("ldr-x"), 17, 28, 32}, __th_8)
	__th_10 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 17}, __th_9)
	__th_11 := xaBeA64Emit([]any{alSym("bcond"), "cs", lcall}, __th_10)
	__th_12 := xaBeA64EmitLoadOff(alSym("x"), 16, 28, 65496, 17, __th_11)
	__th_13 := xaBeA64Emit([]any{alSym("cbnz"), 16, lcall}, __th_12)
	__th_14 := xaBeA64Emit([]any{alSym("lbl"), lskip}, __th_13)
	__th_15 := xaBeA64EmitCold([]any{alSym("lbl"), lcall}, __th_14)
	__th_16 := xaBeA64EmitCold([]any{alSym("bl"), "rt_rem_slot"}, __th_15)
	return xaBeA64EmitCold([]any{alSym("b"), lskip}, __th_16)
}

// Index the RA cold-safepoint save plan by linear instruction position.
func xaBeA64SavePlanMap(plan any, m any) any {
	if (plan == nil) {
		return m
	} else {
		return xaBeA64SavePlanMap(alTail(plan), alPut(m, alHead(alHead(plan)), alTail(alHead(plan))))
	}
}

// Look up RA cold-safepoint save entries `((reg save-loc rk) ...)` for linear position `ipos`, or nil.
func xaBeA64CspSaves(ctx any, ipos any) any {
	if (alLen(ctx) > 10) {
		return alGet(alAt(ctx, 10), ipos)
	} else {
		return nil
	}
}

// Find the highest raw save slot index across one cold-safepoint position's save entries, at least `mx`.
func xaBeA64PairsMaxRaw(pairs any, mx any) any {
	if (pairs == nil) {
		return mx
	} else if alTruthy(xaAirRaRawSlotP(nth(1, alHead(pairs)))) {
		return xaBeA64PairsMaxRaw(alTail(pairs), xaBeA64Max2(mx, nth(1, nth(1, alHead(pairs)))))
	} else {
		return xaBeA64PairsMaxRaw(alTail(pairs), mx)
	}
}

// Find the highest raw save slot index in a cold-safepoint save plan, at least `mx`.
func xaBeA64PlanMaxRaw(plan any, mx any) any {
	if (plan == nil) {
		return mx
	} else {
		return xaBeA64PlanMaxRaw(alTail(plan), xaBeA64PairsMaxRaw(alTail(alHead(plan)), mx))
	}
}

// Emit cold-path stores saving every caller-saved register live across a cold safepoint into its save slot.
func xaBeA64EmitCspSavesColdOnto(saves any, fr any, coldAcc any) any {
	if (saves == nil) {
		return coldAcc
	} else {
		sv := alHead(saves)
		rx := xaBeA64ResolveLoc(nth(0, sv), fr)
		sx := xaBeA64ResolveLoc(nth(1, sv), fr)
		wk := func() any { if alEq(alHead(rx), alSym("fpr")) { return alSym("d") }; return alSym("x") }()
		return xaBeA64EmitCspSavesColdOnto(
			alTail(saves),
			fr,
			xaBeA64EmitStoreOffOnto(wk, alTail(rx), 29, alTail(sx), 17, coldAcc),
		)
	}
}

// Emit cold-path reloads restoring every caller-saved register after a cold-safepoint slow call.
func xaBeA64EmitCspReloadsColdOnto(saves any, fr any, coldAcc any) any {
	if (saves == nil) {
		return coldAcc
	} else {
		sv := alHead(saves)
		rx := xaBeA64ResolveLoc(nth(0, sv), fr)
		sx := xaBeA64ResolveLoc(nth(1, sv), fr)
		wk := func() any { if alEq(alHead(rx), alSym("fpr")) { return alSym("d") }; return alSym("x") }()
		return xaBeA64EmitCspReloadsColdOnto(
			alTail(saves),
			fr,
			xaBeA64EmitLoadOffOnto(wk, alTail(rx), 29, alTail(sx), 17, coldAcc),
		)
	}
}

// Reset every counted GC save slot in `saves` to tagged nil (7) on the cold path so no stale root outlives the call.
func xaBeA64EmitCspScrubGcColdOnto(saves any, fr any, nilLoaded any, coldAcc any) any {
	if (saves == nil) {
		return coldAcc
	} else {
		sv := alHead(saves)
		sl := nth(1, sv)
		if (!alTruthy(xaAirRaGcSlotP(sl))) {
			return xaBeA64EmitCspScrubGcColdOnto(alTail(saves), fr, nilLoaded, coldAcc)
		} else {
			off := alTail(xaBeA64ResolveLoc(sl, fr))
			c0 := func() any { if alTruthy(nilLoaded) { return coldAcc }; return alCons([]any{alSym("movz"), 16, 7, 0}, coldAcc) }()
			c1 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 29, off, 17, c0)
			keepNil := ((off >= -16777215) && (off <= 16777215))
			return xaBeA64EmitCspScrubGcColdOnto(alTail(saves), fr, keepNil, c1)
		}
	}
}

// Emit cold-path saves for a cold safepoint onto codegen state.
func xaBeA64EmitCspSavesCold(saves any, fr any, st any) any {
	if (saves == nil) {
		return st
	} else {
		return []any{nth(0, st), xaBeA64EmitCspSavesColdOnto(saves, fr, nth(1, st)), nth(2, st)}
	}
}

// Emit cold-path reloads followed by GC-save-slot nil scrubbing onto codegen state.
func xaBeA64EmitCspRestoresCold(saves any, fr any, st any) any {
	if (saves == nil) {
		return st
	} else {
		c1 := xaBeA64EmitCspReloadsColdOnto(saves, fr, nth(1, st))
		c2 := xaBeA64EmitCspScrubGcColdOnto(saves, fr, nil, c1)
		return []any{nth(0, st), c2, nth(2, st)}
	}
}

// Emit fast bump-pointer allocation (`x27`/`x26`) for constant 8B-aligned sizes, supporting batched
// nursery checks (`alloc-batch-total` / `alloc-batch-member`) and cold-safepoint `rt_alloc` fallback.
func xaBeA64EmitAllocConstFast(dstXloc any, n any, ntot any, hdr any, batchMemberP any, saves any, fr any, st any) any {
	dg := xaBeA64OpGprId(dstXloc)
	rDst := func() any { if (dg >= 0) { return dg }; return 17 }()
	if alTruthy(batchMemberP) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), rDst, 27}, __th_1)
		__th_3 := xaBeA64EmitAddOff(27, 27, n, 16, __th_2)
		__th_4 := xaBeA64EmitImm64(16, hdr, __th_3)
		__th_5 := xaBeA64Emit([]any{alSym("str-x"), 16, rDst, 0}, __th_4)
		return xaBeA64StoreGpr(dstXloc, rDst, __th_5)
	} else {
		lslowR := xaBeA64NewLbl(".Lalslow_", st)
		lslow := alHead(lslowR)
		ldoneR := xaBeA64NewLbl(".Laldon_", alTail(lslowR))
		ldone := alHead(ldoneR)
		st1a := func() any {
			__th_1 := alTail(ldoneR)
			__th_2 := xaBeA64EmitAddOff(16, 27, ntot, 17, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 26}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("bcond"), "hi", lslow}, __th_3)
			return xaBeA64Emit([]any{alSym("mov-rr"), rDst, 27}, __th_4)
		}()
		st1 := func() any { if (ntot == n) { return xaBeA64Emit([]any{alSym("mov-rr"), 27, 16}, st1a) }; return xaBeA64EmitAddOff(27, 27, n, 16, st1a) }()
		st2 := func() any {
			__th_1 := st1
			__th_2 := xaBeA64EmitCold([]any{alSym("lbl"), lslow}, __th_1)
			return xaBeA64EmitCspSavesCold(saves, fr, __th_2)
		}()
		st2b := []any{nth(0, st2), xaBeA64EmitImm64Onto(0, ntot, nth(1, st2)), nth(2, st2)}
		st2c := xaBeA64EmitCold([]any{alSym("bl"), "rt_alloc"}, st2b)
		st3 := func() any {
			if (ntot > n) {
				c3 := xaBeA64EmitAddOffOnto(27, 0, n, 17, nth(1, st2c))
				return []any{nth(0, st2c), c3, nth(2, st2c)}
			} else {
				return st2c
			}
		}()
		if (dg >= 0) {
			st4 := func() any { if (dg == 0) { return st3 }; return xaBeA64EmitCold([]any{alSym("mov-rr"), dg, 0}, st3) }()
			st5 := func() any {
				__th_1 := st4
				__th_2 := xaBeA64EmitCspRestoresCold(saves, fr, __th_1)
				__th_3 := xaBeA64EmitCold([]any{alSym("b"), ldone}, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("lbl"), ldone}, __th_3)
				__th_5 := xaBeA64EmitImm64(16, hdr, __th_4)
				return xaBeA64Emit([]any{alSym("str-x"), 16, dg, 0}, __th_5)
			}()
			return st5
		} else {
			cHdr := func() any {
				__th_1 := nth(1, st3)
				__th_2 := xaBeA64EmitImm64Onto(16, hdr, __th_1)
				return alCons([]any{alSym("str-x"), 16, 0, 0}, __th_2)
			}()
			cSt := func() any {
				if (dstXloc == nil) {
					return cHdr
				} else if alEq(alHead(dstXloc), alSym("mem")) {
					return xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, alTail(dstXloc), 17, cHdr)
				} else if alEq(alHead(dstXloc), alSym("fpr")) {
					return alCons([]any{alSym("fmov-dx"), alTail(dstXloc), 0}, cHdr)
				} else {
					return cHdr
				}
			}()
			st4 := func() any {
				__th_1 := []any{nth(0, st3), cSt, nth(2, st3)}
				__th_2 := xaBeA64EmitCspRestoresCold(saves, fr, __th_1)
				return xaBeA64EmitCold([]any{alSym("b"), ldone}, __th_2)
			}()
			__th_1 := st4
			__th_2 := xaBeA64EmitImm64(16, hdr, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("str-x"), 16, 17, 0}, __th_2)
			__th_4 := xaBeA64StoreGpr(dstXloc, 17, __th_3)
			return xaBeA64Emit([]any{alSym("lbl"), ldone}, __th_4)
		}
	}
}

// Lower `l.alloc` and `l.alloc.fill`: const bump fast path or dynamic bounds/alignment check,
// cold `rt_alloc` slow path (with cold-safepoint saves/restores for `l.alloc`), fill loop, and write barrier.
func xaBeA64EmitAlloc(dstXloc any, args any, attrs any, fillP any, valtbl any, locMap any, vmap any, fr any, dataMap any, saves any, st any) any {
	opSz := nth(0, args)
	opHdr := nth(1, args)
	szImmP := alAnd(
		alEq(xaAirVOpTag(opSz), alSym("imm-i")),
		func() any {
			return xaBeA64I32Fits(xaAirVOpArg1(opSz))
		},
	)
	immRawSz := func() any { if alTruthy(szImmP) { return xaAirVOpArg1(opSz) }; return 0 }()
	immOob := alAnd(szImmP, func() any { return ((immRawSz < 0) || (immRawSz > 536870912)) })
	immEffSz := func() any {
		if (alTruthy(szImmP) && (!alTruthy(immOob))) {
			a := xaBeA64AlignUp(immRawSz, 8)
			if (a < 8) {
				return 8
			} else {
				return a
			}
		} else {
			return 0
		}
	}()
	constFastP := alAnd((!alTruthy(fillP)), func() any { return xaBeA64AllocConstFastP(args) })
	if alTruthy(constFastP) {
		return xaBeA64EmitAllocConst(dstXloc, attrs, fr, saves, st, opHdr, immEffSz)
	} else {
		return xaBeA64EmitAllocDyn(
			dstXloc,
			args,
			fillP,
			valtbl,
			locMap,
			vmap,
			fr,
			dataMap,
			saves,
			st,
			opSz,
			opHdr,
			szImmP,
			immOob,
			immEffSz,
		)
	}
}

// Lower an `l.alloc` whose constant size takes the bump fast path, honoring `alloc-batch-total` batching hints.
// local
func xaBeA64EmitAllocConst(dstXloc any, attrs any, fr any, saves any, st any, opHdr any, immEffSz any) any {
	batchMemberP := xaBeA64AttrFlagP(attrs, "alloc-batch-member")
	btH := xaAirVGetAttr(attrs, "alloc-batch-total")
	ntot := func() any { if ((!(btH == nil)) && numberp(alTail(btH)) && (alTail(btH) >= immEffSz) && (alTail(btH) <= 32768)) { return alTail(btH) }; return immEffSz }()
	return xaBeA64EmitAllocConstFast(
		dstXloc,
		immEffSz,
		ntot,
		xaAirVOpArg1(opHdr),
		batchMemberP,
		saves,
		fr,
		st,
	)
}

// Lower a dynamic or `l.alloc.fill` allocation: bounds/alignment check, cold `rt_alloc` slow path with cold-safepoint
// saves/restores, then the fill loop (via `xa-be-a64-emit-alloc-fill-loop`) or the plain result store.
// local
func xaBeA64EmitAllocDyn(dstXloc any, args any, fillP any, valtbl any, locMap any, vmap any, fr any, dataMap any, saves any, st any, opSz any, opHdr any, szImmP any, immOob any, immEffSz any) any {
	opFill := func() any { if alTruthy(fillP) { return nth(2, args) }; return nil }()
	valFillP := alAnd(
		fillP,
		func() any {
			return func() any {
				ft := xaAirVOpTag(opFill)
				if alEq(ft, alSym("var")) {
					fty := xaAirVOpType(opFill, valtbl)
					return ((fty == nil) || alEqual(alStr(fty), "val"))
				} else {
					return (alEq(ft, alSym("imm-nil")) ||
						alEq(ft, alSym("imm-t")) ||
						alEq(ft, alSym("imm-sym")) ||
						alEq(ft, alSym("imm-str")) ||
						alEq(ft, alSym("imm-data")) ||
						alEq(ft, alSym("imm-quote")))
				}
			}()
		},
	)
	lslowR := xaBeA64NewLbl(".Lalslow_", st)
	lslow := alHead(lslowR)
	ldoneR := xaBeA64NewLbl(".Laldon_", alTail(lslowR))
	ldone := alHead(ldoneR)
	tmp0 := xaBeA64FrTmp0(fr)
	tmp1 := xaBeA64FrTmp1(fr)
	tmp2 := xaBeA64FrTmp2(fr)
	tmp3 := xaBeA64FrTmp3(fr)
	fillStageOff := xaBeA64StageSlotOff(fr, 0)
	fillSlot := func() any { if alTruthy(valFillP) { return fillStageOff }; return tmp2 }()
	st1 := func() any {
		__th_1 := alTail(ldoneR)
		__th_2 := xaBeA64LoadOpGpr(opSz, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeA64EmitStoreOff(alSym("x"), 16, 29, tmp0, 17, __th_2)
		__th_4 := xaBeA64LoadOpGpr(opHdr, 16, locMap, vmap, fr, nil, dataMap, __th_3)
		return xaBeA64EmitStoreOff(alSym("x"), 16, 29, tmp1, 17, __th_4)
	}()
	st2a := func() any {
		if alTruthy(fillP) {
			__th_1 := st1
			__th_2 := xaBeA64LoadOpGpr(opFill, 16, locMap, vmap, fr, valFillP, dataMap, __th_1)
			return xaBeA64EmitStoreOff(alSym("x"), 16, 29, fillSlot, 17, __th_2)
		} else {
			return st1
		}
	}()
	st2 := func() any {
		__th_1 := st2a
		__th_2 := xaBeA64EmitLoadOff(alSym("x"), 0, 29, tmp0, 17, __th_1)
		return xaBeA64EmitLoadOff(alSym("x"), 1, 29, tmp1, 17, __th_2)
	}()
	st3 := func() any {
		if alTruthy(immOob) {
			return xaBeA64Emit([]any{alSym("b"), lslow}, st2)
		} else if alTruthy(szImmP) {
			__th_1 := st2
			__th_2 := xaBeA64EmitImm64(16, immEffSz, __th_1)
			__th_3 := xaBeA64EmitStoreOff(alSym("x"), 16, 29, tmp0, 17, __th_2)
			return xaBeA64EmitAddOff(16, 27, immEffSz, 17, __th_3)
		} else {
			lnzR := xaBeA64NewLbl(".Laln0_", st2)
			lnz := alHead(lnzR)
			__th_1 := alTail(lnzR)
			__th_2 := xaBeA64EmitImm64(16, 536870912, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-r"), 0, 16}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("bcond"), "hi", lslow}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("cmp-i"), 0, 0}, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("bcond"), "gt", lnz}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("movz"), 0, 8, 0}, __th_6)
			__th_8 := xaBeA64Emit([]any{alSym("lbl"), lnz}, __th_7)
			__th_9 := xaBeA64Emit([]any{alSym("add-i"), 0, 0, 7}, __th_8)
			__th_10 := xaBeA64EmitBitm(alSym("and-bm"), alSym("and-r"), 0, 0, -8, 16, __th_9)
			__th_11 := xaBeA64EmitStoreOff(alSym("x"), 0, 29, tmp0, 17, __th_10)
			return xaBeA64Emit([]any{alSym("add-r"), 16, 27, 0}, __th_11)
		}
	}()
	st4 := func() any {
		if alTruthy(immOob) {
			return st3
		} else {
			__th_1 := st3
			__th_2 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 26}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("bcond"), "hi", lslow}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("mov-rr"), 0, 27}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("mov-rr"), 27, 16}, __th_4)
			return xaBeA64Emit([]any{alSym("str-x"), 1, 0, 0}, __th_5)
		}
	}()
	st5a := func() any {
		__th_1 := st4
		__th_2 := xaBeA64EmitCold([]any{alSym("lbl"), lslow}, __th_1)
		return xaBeA64EmitCspSavesCold(saves, fr, __th_2)
	}()
	st5b := func() any {
		__th_1 := []any{
			nth(0, st5a),
			xaBeA64EmitLoadOffOnto(alSym("x"), 0, 29, tmp0, 17, nth(1, st5a)),
			nth(2, st5a),
		}
		__th_2 := xaBeA64EmitCold([]any{alSym("bl"), "rt_alloc"}, __th_1)
		return xaBeA64EmitCspRestoresCold(saves, fr, __th_2)
	}()
	cBody2 := func() any {
		l1 := xaBeA64EmitLoadOffOnto(alSym("x"), 1, 29, tmp1, 17, nth(1, st5b))
		l2 := alCons([]any{alSym("str-x"), 1, 0, 0}, l1)
		l3 := alCons([]any{alSym("b"), ldone}, l2)
		return l3
	}()
	st5 := []any{nth(0, st5b), cBody2, nth(2, st5b)}
	st6 := xaBeA64Emit([]any{alSym("lbl"), ldone}, st5)
	if (!alTruthy(fillP)) {
		return xaBeA64StoreGpr(dstXloc, 0, st6)
	} else {
		return xaBeA64EmitAllocFillLoop(
			dstXloc,
			opHdr,
			valFillP,
			tmp0,
			tmp1,
			tmp2,
			tmp3,
			fillStageOff,
			fillSlot,
			st6,
		)
	}
}

// Emit the `l.alloc.fill` loop that stores the fill value into every payload word, plus the write-barrier pass
// for heap-valued fills, then store the result.
// local
func xaBeA64EmitAllocFillLoop(dstXloc any, opHdr any, valFillP any, tmp0 any, tmp1 any, tmp2 any, tmp3 any, fillStageOff any, fillSlot any, st6 any) any {
	lloopR := xaBeA64NewLbl(".Lalfill_", st6)
	lloop := alHead(lloopR)
	lfendR := xaBeA64NewLbl(".Lalfdn_", alTail(lloopR))
	lfend := alHead(lfendR)
	st7 := func() any {
		__th_1 := alTail(lfendR)
		__th_2 := xaBeA64EmitLoadOff(alSym("x"), 1, 29, tmp0, 17, __th_1)
		__th_3 := xaBeA64EmitLoadOff(alSym("x"), 2, 29, fillSlot, 17, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("add-i"), 3, 0, 8}, __th_3)
		__th_5 := xaBeA64Emit([]any{alSym("add-r"), 4, 0, 1}, __th_4)
		__th_6 := xaBeA64Emit([]any{alSym("lbl"), lloop}, __th_5)
		__th_7 := xaBeA64Emit([]any{alSym("cmp-r"), 3, 4}, __th_6)
		__th_8 := xaBeA64Emit([]any{alSym("bcond"), "cs", lfend}, __th_7)
		__th_9 := xaBeA64Emit([]any{alSym("str-x"), 2, 3, 0}, __th_8)
		__th_10 := xaBeA64Emit([]any{alSym("add-i"), 3, 3, 8}, __th_9)
		__th_11 := xaBeA64Emit([]any{alSym("b"), lloop}, __th_10)
		return xaBeA64Emit([]any{alSym("lbl"), lfend}, __th_11)
	}()
	if ((!alTruthy(valFillP)) ||
		(alEq(xaAirVOpTag(opHdr), alSym("imm-i")) &&
			(!(alTruthy(xaAirVHdrKindHasValP(alMod(xaAirVOpArg1(opHdr), 256))))))) {
		return xaBeA64StoreGpr(dstXloc, 0, st7)
	} else {
		lwbR := xaBeA64NewLbl(".Lalwb_", st7)
		lwb := alHead(lwbR)
		lwbnR := xaBeA64NewLbl(".Lalwbn_", alTail(lwbR))
		lwbn := alHead(lwbnR)
		lwbdnR := xaBeA64NewLbl(".Lalwbdn_", alTail(lwbnR))
		lwbdn := alHead(lwbdnR)
		lskipR := xaBeA64NewLbl(".Lalwbsk_", alTail(lwbdnR))
		lskip := alHead(lskipR)
		wbStart := func() any { if (alEq(xaAirVOpTag(opHdr), alSym("imm-i")) && (alMod(xaAirVOpArg1(opHdr), 256) == 104)) { return 16 }; return 8 }()
		st8 := func() any {
			__th_1 := alTail(lskipR)
			__th_2 := xaBeA64Emit([]any{alSym("tst-bm"), 2, 0, 2}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("bcond"), "eq", lskip}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("cmp-i"), 2, 7}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("bcond"), "eq", lskip}, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("ldr-x"), 5, 28, 16}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("sub-r"), 16, 0, 5}, __th_6)
			__th_8 := xaBeA64Emit([]any{alSym("ldr-x"), 5, 28, 32}, __th_7)
			__th_9 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 5}, __th_8)
			__th_10 := xaBeA64Emit([]any{alSym("bcond"), "cs", lwb}, __th_9)
			__th_11 := xaBeA64EmitLoadOff(alSym("x"), 16, 28, 65496, 17, __th_10)
			__th_12 := xaBeA64Emit([]any{alSym("cbnz"), 16, lwb}, __th_11)
			__th_13 := xaBeA64Emit([]any{alSym("b"), lskip}, __th_12)
			__th_14 := xaBeA64Emit([]any{alSym("lbl"), lwb}, __th_13)
			__th_15 := xaBeA64EmitStoreOff(alSym("x"), 0, 29, tmp1, 17, __th_14)
			__th_16 := xaBeA64Emit([]any{alSym("add-i"), 3, 0, wbStart}, __th_15)
			__th_17 := xaBeA64EmitStoreOff(alSym("x"), 3, 29, tmp2, 17, __th_16)
			__th_18 := xaBeA64EmitStoreOff(alSym("x"), 4, 29, tmp3, 17, __th_17)
			__th_19 := xaBeA64Emit([]any{alSym("lbl"), lwbn}, __th_18)
			__th_20 := xaBeA64EmitLoadOff(alSym("x"), 3, 29, tmp2, 17, __th_19)
			__th_21 := xaBeA64EmitLoadOff(alSym("x"), 4, 29, tmp3, 17, __th_20)
			__th_22 := xaBeA64Emit([]any{alSym("cmp-r"), 3, 4}, __th_21)
			__th_23 := xaBeA64Emit([]any{alSym("bcond"), "cs", lwbdn}, __th_22)
			__th_24 := xaBeA64Emit([]any{alSym("mov-rr"), 0, 3}, __th_23)
			__th_25 := xaBeA64EmitLoadOff(alSym("x"), 1, 29, fillStageOff, 17, __th_24)
			__th_26 := xaBeA64Emit([]any{alSym("bl"), "rt_rem_slot"}, __th_25)
			__th_27 := xaBeA64EmitLoadOff(alSym("x"), 3, 29, tmp2, 17, __th_26)
			__th_28 := xaBeA64Emit([]any{alSym("add-i"), 3, 3, 8}, __th_27)
			__th_29 := xaBeA64EmitStoreOff(alSym("x"), 3, 29, tmp2, 17, __th_28)
			__th_30 := xaBeA64Emit([]any{alSym("b"), lwbn}, __th_29)
			__th_31 := xaBeA64Emit([]any{alSym("lbl"), lwbdn}, __th_30)
			__th_32 := xaBeA64EmitLoadOff(alSym("x"), 0, 29, tmp1, 17, __th_31)
			__th_33 := xaBeA64Emit([]any{alSym("lbl"), lskip}, __th_32)
			__th_34 := xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, __th_33)
			return xaBeA64EmitStoreOff(alSym("x"), 16, 29, fillStageOff, 17, __th_34)
		}()
		return xaBeA64StoreGpr(dstXloc, 0, st8)
	}
}

// Initialize captured environment slots of a newly allocated closure via `rt_rem_slot` write barriers.
func xaBeA64EmitFillCloEnv(envs any, idx any, fr any, st any) any {
	if (envs == nil) {
		return st
	} else {
		cloOff := xaBeA64StageSlotOff(fr, 0)
		envOff := xaBeA64StageSlotOff(fr, alWrap((idx + 1)))
		slotOff := alWrap((36 + alWrap((8 * idx))))
		return xaBeA64EmitFillCloEnv(
			alTail(envs),
			alWrap((idx + 1)),
			fr,
			func() any {
				__th_1 := st
				__th_2 := xaBeA64EmitLoadOff(alSym("x"), 0, 29, cloOff, 17, __th_1)
				__th_3 := xaBeA64EmitAddOff(0, 0, slotOff, 17, __th_2)
				__th_4 := xaBeA64EmitLoadOff(alSym("x"), 1, 29, envOff, 17, __th_3)
				return xaBeA64Emit([]any{alSym("bl"), "rt_rem_slot"}, __th_4)
			}(),
		)
	}
}

// Store operands sequentially into GC-rooted staging slots across a safepoint.
func xaBeA64StageArgsLoop(args any, idx any, baseSlot any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (args == nil) {
		return st
	} else {
		off := xaBeA64GcSlotOff(alWrap((baseSlot + idx)))
		return xaBeA64StageArgsLoop(
			alTail(args),
			alWrap((idx + 1)),
			baseSlot,
			locMap,
			vmap,
			fr,
			dataMap,
			xaBeA64MoveOpToXloc(alCons(alSym("mem"), off), alHead(args), locMap, vmap, fr, nil, dataMap, st),
		)
	}
}

// Stage variadic/closure arguments in reverse GC-slot order so `[argv_ptr + 8*j]` ascends with `j`.
func xaBeA64StageArgvLoop(args any, j any, argc any, fr any, locMap any, vmap any, dataMap any, st any) any {
	if (args == nil) {
		return st
	} else {
		off := xaBeA64GcSlotOff(alWrap((xaBeA64FrStageStart(fr) + alWrap((alWrap((argc - 1)) - j)))))
		return xaBeA64StageArgvLoop(
			alTail(args),
			alWrap((j + 1)),
			argc,
			fr,
			locMap,
			vmap,
			dataMap,
			xaBeA64MoveOpToXloc(alCons(alSym("mem"), off), alHead(args), locMap, vmap, fr, nil, dataMap, st),
		)
	}
}

// Tail-recursively overwrite staged GC slots with tagged nil (`x16 = 7`), pairing adjacent slots into `stp-off` when in range.
func xaBeA64ScrubStageSlotsLoop(idx any, cnt any, fr any, st any) any {
	if (idx >= cnt) {
		return st
	} else {
		off := xaBeA64StageSlotOff(fr, idx)
		if ((alWrap((idx + 1)) < cnt) &&
			(alWrap((off - 8)) >= -512) &&
			(alWrap((off - 8)) <= 504) &&
			(alMod(off, 8) == 0)) {
			return xaBeA64ScrubStageSlotsLoop(
				alWrap((idx + 2)),
				cnt,
				fr,
				xaBeA64Emit([]any{alSym("stp-off"), 16, 16, 29, alDiv(alWrap((off - 8)), 8)}, st),
			)
		} else {
			return xaBeA64ScrubStageSlotsLoop(
				alWrap((idx + 1)),
				cnt,
				fr,
				xaBeA64EmitStoreOff(alSym("x"), 16, 29, off, 17, st),
			)
		}
	}
}

// Scrub used GC staging slots back to tagged nil after a call so dead pointers are not retained.
func xaBeA64ScrubStageSlots(cnt any, fr any, st any) any {
	if (cnt <= 0) {
		return st
	} else {
		st1 := xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, st)
		return xaBeA64ScrubStageSlotsLoop(0, cnt, fr, st1)
	}
}

// Lower `h.clo.new`: load static tag-4 closure pointer when 0 captures, else stage captures,
// call `rt_alloc_clo`, populate env slots with write barriers, and scrub staging slots.
func xaBeA64EmitCloNew(dstXloc any, args any, fnLblMap any, locMap any, vmap any, fr any, dataMap any, st any) any {
	fname := xaAirVCalleeName(args)
	envs := alTail(args)
	nenv := xaListLen(envs)
	if (nenv == 0) {
		clbl := xaBeA64CloLbl(fname, fnLblMap)
		if (clbl == nil) {
			panic(alCat("Unknown builtin closure: ", fname))
		} else {
			rD := func() any { if (xaBeA64OpGprId(dstXloc) >= 0) { return xaBeA64OpGprId(dstXloc) }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("adr-lbl-add"), rD, clbl, 4}, __th_1)
			return xaBeA64StoreGpr(dstXloc, rD, __th_2)
		}
	} else {
		flbl := xaBeA64FnLbl(fname, fnLblMap)
		fh := func() any { if (fnLblMap == nil) { return nil }; return alGet(fnLblMap, fname) }()
		arity := func() any { if (fh == nil) { return 0 }; return nth(2, fh) }()
		cloOff := xaBeA64StageSlotOff(fr, 0)
		st1 := xaBeA64StageArgsLoop(envs, 1, xaBeA64FrStageStart(fr), locMap, vmap, fr, dataMap, st)
		__th_1 := func() any {
			__th_1 := st1
			__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), 0, flbl}, __th_1)
			__th_3 := xaBeA64EmitImm64(1, arity, __th_2)
			__th_4 := xaBeA64EmitImm64(2, nenv, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("movz"), 3, 7, 0}, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("bl"), "rt_alloc_clo"}, __th_5)
			return xaBeA64EmitStoreOff(alSym("x"), 0, 29, cloOff, 17, __th_6)
		}()
		__th_2 := xaBeA64EmitFillCloEnv(envs, 0, fr, __th_1)
		__th_3 := xaBeA64LoadGpr(alCons(alSym("mem"), cloOff), 0, __th_2)
		__th_4 := xaBeA64ScrubStageSlots(alWrap((1 + nenv)), fr, __th_3)
		return xaBeA64StoreGpr(dstXloc, 0, __th_4)
	}
}

// Direct fixed-arg call setup (a0..a7 -> x0..x7, d0..d7, overflow -> [x28 + 512..])
func xaBeA64SplitCallArgs(args any, gidx any, fidx any, eidx any, vmap any, valtbl any, locMap any, regPairs any, immRegs any, extras any) any {
	if (args == nil) {
		if (eidx > 1024) {
			panic(alCat("A64 call extra-args overflow: max 1024 qwords, got ", alStr(eidx)))
		} else {
			return []any{reverse(regPairs), reverse(immRegs), reverse(extras), eidx}
		}
	} else {
		op := alHead(args)
		tag := xaAirVOpTag(op)
		oty := xaAirVOpType(op, valtbl)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (oty == nil) { return "val" }; return oty }()))
		fpOrSimd := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		simdP := alEq(rk, alSym("simd"))
		targs := []any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"}
		tfp := []any{"d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"}
		if alTruthy(fpOrSimd) {
			if alTruthy(xaAirIntFpArgRegP(nil, fidx)) {
				dstReg := nth(fidx, tfp)
				if alEq(tag, alSym("var")) {
					loc0 := xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
					loc := func() any { if (alTruthy(simdP) && alTruthy(xaAirRaRawSlotP(loc0))) { return []any{alSym("simd-slot"), nth(1, loc0)} }; return loc0 }()
					return xaBeA64SplitCallArgs(
						alTail(args),
						gidx,
						alWrap((fidx + 1)),
						eidx,
						vmap,
						valtbl,
						locMap,
						alCons(alCons(dstReg, loc), regPairs),
						immRegs,
						extras,
					)
				} else {
					return xaBeA64SplitCallArgs(
						alTail(args),
						gidx,
						alWrap((fidx + 1)),
						eidx,
						vmap,
						valtbl,
						locMap,
						regPairs,
						alCons(alCons(dstReg, op), immRegs),
						extras,
					)
				}
			} else if (!(alTruthy(xaBeA64ExtraArgSlotOkP(eidx, rk)))) {
				panic(alCat("A64 call extra-args overflow at slot ", alStr(eidx)))
			} else {
				return xaBeA64SplitCallArgs(
					alTail(args),
					gidx,
					alWrap((fidx + 1)),
					alWrap((eidx + func() any { if alTruthy(simdP) { return 2 }; return 1 }())),
					vmap,
					valtbl,
					locMap,
					regPairs,
					immRegs,
					alCons([]any{eidx, rk, op}, extras),
				)
			}
		} else if (gidx < 8) {
			dstReg := nth(gidx, targs)
			if alEq(tag, alSym("var")) {
				loc := xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
				return xaBeA64SplitCallArgs(
					alTail(args),
					alWrap((gidx + 1)),
					fidx,
					eidx,
					vmap,
					valtbl,
					locMap,
					alCons(alCons(dstReg, loc), regPairs),
					immRegs,
					extras,
				)
			} else {
				return xaBeA64SplitCallArgs(
					alTail(args),
					alWrap((gidx + 1)),
					fidx,
					eidx,
					vmap,
					valtbl,
					locMap,
					regPairs,
					alCons(alCons(dstReg, op), immRegs),
					extras,
				)
			}
		} else {
			if (!(alTruthy(xaBeA64ExtraArgSlotOkP(eidx, alSym("gpr"))))) {
				panic(alCat("A64 call extra-args overflow at slot ", alStr(eidx)))
			} else {
				return xaBeA64SplitCallArgs(
					alTail(args),
					alWrap((gidx + 1)),
					fidx,
					alWrap((eidx + 1)),
					vmap,
					valtbl,
					locMap,
					regPairs,
					immRegs,
					alCons([]any{eidx, alSym("gpr"), op}, extras),
				)
			}
		}
	}
}

// Store each overflow call argument (>8 GPR / >8 FPR) directly into `[x28 + 512 + 8*eidx]` via `xzr`, live regs, or `x16`.
func xaBeA64StoreExtraCallArgsLoop(extras any, lastC any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (extras == nil) {
		return st
	} else {
		it := alHead(extras)
		eidx := nth(0, it)
		rk := nth(1, it)
		_chk := func() any { if alTruthy(xaBeA64ExtraArgSlotOkP(eidx, rk)) { return nil }; return func() any { panic(alCat("A64 call extra-args overflow at slot ", alStr(eidx))) }() }()
		op := nth(2, it)
		off := alWrap((512 + alWrap((8 * eidx))))
		tag := xaAirVOpTag(op)
		if (alEq(rk, alSym("simd")) || alEq(rk, alSym("fp"))) {
			wk := func() any { if alEq(rk, alSym("simd")) { return alSym("q") }; return alSym("d") }()
			xl := func() any { if alEq(tag, alSym("var")) { return xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) }; return nil }()
			fid := func() any { if (pairp(xl) && alEq(alHead(xl), alSym("fpr"))) { return alTail(xl) }; return -1 }()
			st1 := func() any {
				if (fid >= 0) {
					return xaBeA64EmitStoreOff(wk, fid, 28, off, 17, st)
				} else {
					__th_1 := st
					__th_2 := xaBeA64LoadOpFpr(op, 30, locMap, vmap, fr, dataMap, __th_1)
					return xaBeA64EmitStoreOff(wk, 30, 28, off, 17, __th_2)
				}
			}()
			return xaBeA64StoreExtraCallArgsLoop(
				alTail(extras),
				func() any { if (fid >= 0) { return lastC }; return nil }(),
				locMap,
				vmap,
				fr,
				dataMap,
				st1,
			)
		} else if (alEq(tag, alSym("imm-i")) && alEqual(xaAirVOpArg1(op), 0)) {
			return xaBeA64StoreExtraCallArgsLoop(
				alTail(extras),
				lastC,
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeA64EmitStoreOff(alSym("x"), 31, 28, off, 17, st),
			)
		} else if alEq(tag, alSym("imm-i")) {
			iv := xaAirVOpArg1(op)
			__th_1 := func() any { if alEqual(lastC, iv) { return st }; return xaBeA64LoadConstReg(op, 16, nil, dataMap, st) }()
			__th_2 := xaBeA64EmitStoreOff(alSym("x"), 16, 28, off, 17, __th_1)
			return xaBeA64StoreExtraCallArgsLoop(alTail(extras), iv, locMap, vmap, fr, dataMap, __th_2)
		} else if alEq(tag, alSym("var")) {
			xl := xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr)
			gid := func() any { if (pairp(xl) && alEq(alHead(xl), alSym("gpr")) && (!(alTail(xl) == 16)) && (!(alTail(xl) == 17))) { return alTail(xl) }; return -1 }()
			st1 := func() any {
				if (gid >= 0) {
					return xaBeA64EmitStoreOff(alSym("x"), gid, 28, off, 17, st)
				} else {
					__th_1 := st
					__th_2 := xaBeA64LoadGpr(xl, 16, __th_1)
					return xaBeA64EmitStoreOff(alSym("x"), 16, 28, off, 17, __th_2)
				}
			}()
			return xaBeA64StoreExtraCallArgsLoop(
				alTail(extras),
				func() any { if (gid >= 0) { return lastC }; return nil }(),
				locMap,
				vmap,
				fr,
				dataMap,
				st1,
			)
		} else {
			st1 := func() any {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(op, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64EmitStoreOff(alSym("x"), 16, 28, off, 17, __th_2)
			}()
			return xaBeA64StoreExtraCallArgsLoop(alTail(extras), nil, locMap, vmap, fr, dataMap, st1)
		}
	}
}

// Spill overflow call arguments into `[x28 + 512..]` and store the qword count in `[x28 + 200]`.
func xaBeA64StoreExtraCallArgs(extras any, nQwords any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (extras == nil) {
		return st
	} else {
		__th_1 := st
		__th_2 := xaBeA64StoreExtraCallArgsLoop(extras, nil, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeA64EmitImm64(16, nQwords, __th_2)
		return xaBeA64Emit([]any{alSym("str-x"), 16, 28, 200}, __th_3)
	}
}

// Load immediate GPR and FPR call arguments after register-to-register parcopies finish.
func xaBeA64LoadImmCallArgs(immRegs any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (immRegs == nil) {
		return st
	} else {
		it := alHead(immRegs)
		rname := alHead(it)
		op := alTail(it)
		gid := xaBeA64GprId(rname)
		if (gid >= 0) {
			return xaBeA64LoadImmCallArgs(
				alTail(immRegs),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeA64LoadConstReg(op, gid, nil, dataMap, st),
			)
		} else {
			fid := xaBeA64FprId(rname)
			return xaBeA64LoadImmCallArgs(
				alTail(immRegs),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeA64LoadOpFpr(op, fid, locMap, vmap, fr, dataMap, st),
			)
		}
	}
}

// Prepare arguments for a fixed-arity direct call: overflow args to `[x28 + 512..]`,
// cycle-free parcopy into `x0..x7` / `d0..d7`, then immediate loads.
func xaBeA64EmitFixedArgsSetup(args any, extraPairs any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	sp := xaBeA64SplitCallArgs(args, 0, 0, 0, vmap, valtbl, locMap, nil, nil, nil)
	regPairs := xaAppendFast(nth(0, sp), extraPairs)
	immRegs := nth(1, sp)
	extras := nth(2, sp)
	nQwords := nth(3, sp)
	st1 := xaBeA64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, st)
	movs := xaBeA64ResolveParcopyFast(regPairs)
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("A64 call parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st1
		__th_2 := xaBeA64EmitParcopyMovs(movs, fr, __th_1)
		return xaBeA64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2)
	}
}

// MV Return / Receive (MV_REG_COUNT = 8 -> x0..x7; overflow 8+ in [x28 + 232..])
// Map multi-value return index 0..7 to its AAPCS64 return GPR (`"x0"`..`"x7"`).
func xaBeA64MvRegForIdx(i any) any {
	__xar_case_k := i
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
	default:
		return nil
	}
}

// Fill live secondary multi-value destinations with tagged nil when the callee returned a single value.
func xaBeA64EmitRecvFillNilXlocs(xlocs any, lives any, st any) any {
	if ((xlocs == nil) || (lives == nil)) {
		return st
	} else {
		return xaBeA64EmitRecvFillNilXlocs(
			alTail(xlocs),
			alTail(lives),
			func() any { if alTruthy(alHead(lives)) { return xaBeA64StoreConstXloc(alHead(xlocs), []any{alSym("imm-nil")}, nil, nil, st) }; return st }(),
		)
	}
}

// Build parcopy pairs moving secondary return values (`x1..x7`) into live destination locations.
func xaBeA64MvBuildParcopy1to7(rawLocs any, lives any, idx any, acc any) any {
	if ((rawLocs == nil) || (lives == nil) || (idx >= 8)) {
		return reverse(acc)
	} else if alTruthy(alHead(lives)) {
		return xaBeA64MvBuildParcopy1to7(
			alTail(rawLocs),
			alTail(lives),
			alWrap((idx + 1)),
			alCons(alCons(alHead(rawLocs), xaBeA64MvRegForIdx(idx)), acc),
		)
	} else {
		return xaBeA64MvBuildParcopy1to7(alTail(rawLocs), alTail(lives), alWrap((idx + 1)), acc)
	}
}

// Check whether any live flag in `lives` is truthy within the first `cnt` entries.
func xaBeA64AnyLiveInNP(lives any, cnt any) any {
	if ((lives == nil) || (cnt <= 0)) {
		return nil
	} else if alTruthy(alHead(lives)) {
		return true
	} else {
		return xaBeA64AnyLiveInNP(alTail(lives), alWrap((cnt - 1)))
	}
}

// Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using `csel` against `mv-count`.
func xaBeA64ClampMvRegsLoop(idx any, maxReg any, lives any, st any) any {
	if ((idx > maxReg) || (lives == nil)) {
		return st
	} else {
		return xaBeA64ClampMvRegsLoop(
			alWrap((idx + 1)),
			maxReg,
			alTail(lives),
			func() any {
				if alTruthy(alHead(lives)) {
					__th_1 := st
					__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), 17, idx}, __th_1)
					return xaBeA64Emit([]any{alSym("csel"), idx, idx, 16, "gt"}, __th_2)
				} else {
					return st
				}
			}(),
		)
	}
}

// Bounds-check multi-value return index >=8 against the 4-qword thread-context mv-roots area (TC 232..263).
func xaBeA64MvOffOkP(idx any) any {
	return (alWrap((232 + alWrap((8 * alWrap((idx - 8)))))) < 264)
}

// Verify FP/SIMD return count fits within `d0..d7` (max 8 registers).
func xaBeA64FpRetCountOkP(n any) any {
	return (n <= 8)
}

// Receive multi-value return slots 8..11 from `[x28 + 232..256]`, clamping missing values to nil via `mv-count`.
func xaBeA64EmitRecvMvExtra8plus(xlocs any, lives any, idx any, fr any, st any) any {
	if ((xlocs == nil) || (lives == nil)) {
		return st
	} else if (!alTruthy(xaBeA64MvOffOkP(idx))) {
		panic(alCat("A64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", alStr(idx)))
	} else if (!alTruthy(alHead(lives))) {
		return xaBeA64EmitRecvMvExtra8plus(alTail(xlocs), alTail(lives), alWrap((idx + 1)), fr, st)
	} else {
		xloc := alHead(xlocs)
		tmp1 := xaBeA64FrTmp1(fr)
		tcOff := alWrap((232 + alWrap((8 * alWrap((idx - 8))))))
		lnilR := xaBeA64NewLbl(".Lmv8n_", st)
		lnil := alHead(lnilR)
		ldoneR := xaBeA64NewLbl(".Lmv8d_", alTail(lnilR))
		ldone := alHead(ldoneR)
		st1 := func() any {
			__th_1 := alTail(ldoneR)
			__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, tmp1, 17, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), 16, idx}, __th_2)
			return xaBeA64Emit([]any{alSym("bcond"), "le", lnil}, __th_3)
		}()
		st2 := func() any {
			if alEq(alHead(xloc), alSym("gpr")) {
				return xaBeA64EmitLoadOff(alSym("x"), alTail(xloc), 28, tcOff, 17, st1)
			} else {
				__th_1 := st1
				__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 28, tcOff, 17, __th_1)
				return xaBeA64StoreGpr(xloc, 16, __th_2)
			}
		}()
		st3 := func() any {
			__th_1 := st2
			__th_2 := xaBeA64Emit([]any{alSym("b"), ldone}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("lbl"), lnil}, __th_2)
			__th_4 := xaBeA64StoreConstXloc(xloc, []any{alSym("imm-nil")}, nil, nil, __th_3)
			return xaBeA64Emit([]any{alSym("lbl"), ldone}, __th_4)
		}()
		return xaBeA64EmitRecvMvExtra8plus(alTail(xlocs), alTail(lives), alWrap((idx + 1)), fr, st3)
	}
}

// Skip the first `n` elements of a list (used to slice return destinations 8+).
func xaBeA64DropFirstN(xs any, n any) any {
	if ((xs == nil) || (n <= 0)) {
		return xs
	} else {
		return xaBeA64DropFirstN(alTail(xs), alWrap((n - 1)))
	}
}

// Return true when `dsts` has any used GPR destination beyond the first GPR return lane (requiring full MV receive).
func xaBeA64DstsNeedMvP(dsts any, useCntM any, seenG0 any) any {
	if (dsts == nil) {
		return nil
	} else {
		d := alHead(dsts)
		rk := xaAirRaRepKind(xaAirRaNormRep(xaAirVDstType(d)))
		if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
			return xaBeA64DstsNeedMvP(alTail(dsts), useCntM, seenG0)
		} else if (!alTruthy(seenG0)) {
			return xaBeA64DstsNeedMvP(alTail(dsts), useCntM, true)
		} else if ((useCntM == nil) || alTruthy(xaBeA64UseCntHas(useCntM, xaAirVDstName(d)))) {
			return true
		} else {
			return xaBeA64DstsNeedMvP(alTail(dsts), useCntM, true)
		}
	}
}

// Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using a monotonic
// `ccmp-i`/`csel` cascade: the first live lane tests `eq` (`mv_marker == x29`), and each later lane chains `gt`.
// local
func xaBeA64ClampMvCcmpLoop(idx any, maxReg any, lives any, cc any, st any) any {
	if ((idx > maxReg) || (lives == nil)) {
		return st
	} else if alTruthy(alHead(lives)) {
		return xaBeA64ClampMvCcmpLoop(
			alWrap((idx + 1)),
			maxReg,
			alTail(lives),
			"gt",
			func() any {
				__th_1 := st
				__th_2 := xaBeA64Emit([]any{alSym("ccmp-i"), 17, idx, 4, cc}, __th_1)
				return xaBeA64Emit([]any{alSym("csel"), idx, idx, 16, "gt"}, __th_2)
			}(),
		)
	} else {
		return xaBeA64ClampMvCcmpLoop(alWrap((idx + 1)), maxReg, alTail(lives), cc, st)
	}
}

// Cycle-free multi-value GPR receiver shared by calls and catch handlers: checks `[x28+224] == x29`,
// nil-clamps only live `x1..x{min(n-1,7)}` branchlessly via `ldp`+`ccmp-i`+`csel` (for `n <= 8`), runs unified
// `x0..x7` parcopy (zero tmp0 spill), loads 8..11 if present, and clears marker.
// When no lane beyond lane 0 is live and n <= 12 (so >12 lanes still hit the overflow error), emits only the lane-0 store + marker clear.
func xaBeA64EmitMvGprRecvCore(raLocs any, xlocs any, liveFlags any, fr any, skipClearMarkerP any, st any) any {
	n := xaListLen(xlocs)
	xloc0 := alHead(xlocs)
	live0 := alHead(liveFlags)
	maxReg := func() any { if (n > 8) { return 7 }; return alWrap((n - 1)) }()
	rest8 := xaBeA64DropFirstN(xlocs, 8)
	rest8L := xaBeA64DropFirstN(liveFlags, 8)
	need8plus := alOr((xaListLen(rest8) > 4), func() any { return xaBeA64AnyLiveInNP(rest8L, 4) })
	needClamp := xaBeA64AnyLiveInNP(alTail(liveFlags), maxReg)
	if ((!alTruthy(needClamp)) && (!alTruthy(need8plus))) {
		st1 := func() any { if alTruthy(live0) { return xaBeA64StoreGpr(xloc0, 0, st) }; return st }()
		if alTruthy(skipClearMarkerP) {
			return st1
		} else {
			return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, st1)
		}
	} else if (!alTruthy(need8plus)) {
		pairs07 := xaBeA64MvBuildParcopy1to7(raLocs, liveFlags, 0, nil)
		movs07 := xaBeA64ResolveParcopyFast(pairs07)
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("ldp-off"), 17, 16, 28, 27}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 29}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, __th_3)
			return xaBeA64ClampMvCcmpLoop(1, maxReg, alTail(liveFlags), "eq", __th_4)
		}()
		st2 := func() any { if (pairp(movs07) && alEq(alHead(movs07), alSym("err"))) { return func() any { panic(alCat("A64 MV recv parcopy error: ", nth(1, movs07))) }() }; return xaBeA64EmitParcopyMovs(movs07, fr, st1) }()
		if alTruthy(skipClearMarkerP) {
			return st2
		} else {
			return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, st2)
		}
	} else {
		lsngR := xaBeA64NewLbl(".Lmvsng_", st)
		lsng := alHead(lsngR)
		ldoneR := xaBeA64NewLbl(".Lmvdon_", alTail(lsngR))
		ldone := alHead(ldoneR)
		tmp1 := xaBeA64FrTmp1(fr)
		pairs07 := xaBeA64MvBuildParcopy1to7(raLocs, liveFlags, 0, nil)
		movs07 := xaBeA64ResolveParcopyFast(pairs07)
		st1a := func() any {
			__th_1 := alTail(ldoneR)
			__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 28, 224}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 29}, __th_2)
			return xaBeA64Emit([]any{alSym("bcond"), "ne", lsng}, __th_3)
		}()
		st1b := xaBeA64Emit([]any{alSym("ldr-x"), 17, 28, 216}, st1a)
		st1c := xaBeA64EmitStoreOff(alSym("x"), 17, 29, tmp1, 17, st1b)
		st1 := func() any {
			if alTruthy(needClamp) {
				__th_1 := st1c
				__th_2 := xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, __th_1)
				return xaBeA64ClampMvRegsLoop(1, maxReg, alTail(liveFlags), __th_2)
			} else {
				return st1c
			}
		}()
		st2 := func() any { if (pairp(movs07) && alEq(alHead(movs07), alSym("err"))) { return func() any { panic(alCat("A64 MV recv parcopy error: ", nth(1, movs07))) }() }; return xaBeA64EmitParcopyMovs(movs07, fr, st1) }()
		st3 := xaBeA64EmitRecvMvExtra8plus(rest8, rest8L, 8, fr, st2)
		st5 := func() any {
			__th_1 := st3
			__th_2 := xaBeA64Emit([]any{alSym("b"), ldone}, __th_1)
			return xaBeA64Emit([]any{alSym("lbl"), lsng}, __th_2)
		}()
		st6 := func() any { if alTruthy(live0) { return xaBeA64StoreGpr(xloc0, 0, st5) }; return st5 }()
		st7 := func() any {
			__th_1 := st6
			__th_2 := xaBeA64EmitRecvFillNilXlocs(alTail(xlocs), alTail(liveFlags), __th_1)
			return xaBeA64Emit([]any{alSym("lbl"), ldone}, __th_2)
		}()
		if alTruthy(skipClearMarkerP) {
			return st7
		} else {
			return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, st7)
		}
	}
}

// Check whether a named vreg is live according to RA intervals.
func xaBeA64VnameLiveP(vname any, vmap any, liveM any) any {
	vid := xaAirRaVmapGet(vmap, vname)
	return ((!(vid == nil)) && alHas(liveM, vid))
}

// Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs,
// marking zero-use destinations dead when `use-cnt-m` is supplied.
func xaBeA64SplitRecvDstsEx(dsts any, locMap any, vmap any, fr any, useCntM any, fidx any, gprRa any, gprXl any, gprLive any, fpPairs any) any {
	if (dsts == nil) {
		return []any{reverse(gprRa), reverse(gprXl), reverse(gprLive), reverse(fpPairs)}
	} else {
		d := alHead(dsts)
		dname := xaAirVDstName(d)
		dty := xaAirVDstType(d)
		rk := xaAirRaRepKind(xaAirRaNormRep(dty))
		fpOrSimd := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		vid := xaAirRaVmapGet(vmap, dname)
		liveP := alAnd(
			alHas(xaBeA64FrLiveM(fr), vid),
			func() any {
				return alOr((useCntM == nil), func() any { return xaBeA64UseCntHas(useCntM, dname) })
			},
		)
		loc0 := xaBeA64RaLoc(locMap, vid)
		loc := func() any { if (alEq(rk, alSym("simd")) && alTruthy(xaAirRaRawSlotP(loc0))) { return []any{alSym("simd-slot"), nth(1, loc0)} }; return loc0 }()
		tfp := []any{"d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"}
		if alTruthy(fpOrSimd) {
			if (!(alTruthy(xaBeA64FpRetCountOkP(alWrap((fidx + 1)))))) {
				panic(alCat("A64 recv FP overflow: max 8 FP/SIMD return regs, got idx ", alStr(fidx)))
			} else {
				np := func() any { if alTruthy(liveP) { return alCons(alCons(loc, nth(fidx, tfp)), fpPairs) }; return fpPairs }()
				return xaBeA64SplitRecvDstsEx(
					alTail(dsts),
					locMap,
					vmap,
					fr,
					useCntM,
					alWrap((fidx + 1)),
					gprRa,
					gprXl,
					gprLive,
					np,
				)
			}
		} else {
			return xaBeA64SplitRecvDstsEx(
				alTail(dsts),
				locMap,
				vmap,
				fr,
				useCntM,
				fidx,
				alCons(loc, gprRa),
				alCons(xaBeA64ResolveLoc(loc, fr), gprXl),
				alCons(liveP, gprLive),
				fpPairs,
			)
		}
	}
}

// Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs.
func xaBeA64SplitRecvDsts(dsts any, locMap any, vmap any, fr any, fidx any, gprRa any, gprXl any, gprLive any, fpPairs any) any {
	return xaBeA64SplitRecvDstsEx(dsts, locMap, vmap, fr, nil, fidx, gprRa, gprXl, gprLive, fpPairs)
}

// `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the select xa-air-opt-l-fminmax-fn fuses) as
// `fcmp a, b` + `fcsel d, a, b, mi|gt`: an unordered compare sets NZCV to 0011, so `mi` (N) is the ordered less-than
// and `gt` (Z=0 and N=V) the ordered greater-than, each picking `b` on NaN and on equal (signed-zero) operands
// exactly as x86-64 minsd/maxsd. Operands outside an FPR use the d30/d31 scratch pair.
func xaBeA64EmitFminmax(opstr any, dstXloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dx := xaBeA64OpFprId(dstXloc)
	ax := xaBeA64OpFprReg(opA, locMap, vmap, fr)
	bx := xaBeA64OpFprReg(opB, locMap, vmap, fr)
	rD := func() any { if (dx >= 0) { return dx }; return 30 }()
	ra := func() any { if (ax >= 0) { return ax }; return 30 }()
	rb := func() any { if (bx >= 0) { return bx }; return 31 }()
	s0 := func() any { if (ax >= 0) { return st }; return xaBeA64LoadOpFprTyped(opA, "f64", ra, locMap, vmap, fr, dataMap, st) }()
	s1 := func() any { if (bx >= 0) { return s0 }; return xaBeA64LoadOpFprTyped(opB, "f64", rb, locMap, vmap, fr, dataMap, s0) }()
	__th_1 := s1
	__th_2 := xaBeA64Emit([]any{alSym("fcmp-d"), ra, rb}, __th_1)
	__th_3 := xaBeA64Emit(
		[]any{
			alSym("fcsel-d"),
			rD,
			ra,
			rb,
			func() any { if alEqual(opstr, "l.fmin") { return "mi" }; return "gt" }(),
		},
		__th_2,
	)
	return xaBeA64StoreFpr(dstXloc, rD, fr, __th_3)
}

// Lower single- or multi-value call return reception across FPR and GPR/TC lanes, skipping unused MV lanes.
func xaBeA64EmitRecvResultsEx(dsts any, locMap any, vmap any, fr any, useCntM any, st any) any {
	if (dsts == nil) {
		return st
	} else {
		sp := xaBeA64SplitRecvDstsEx(dsts, locMap, vmap, fr, useCntM, 0, nil, nil, nil, nil)
		gprRa := nth(0, sp)
		gprXl := nth(1, sp)
		gprLive := nth(2, sp)
		fpPairs := nth(3, sp)
		fpMovs := xaBeA64ResolveParcopyFast(fpPairs)
		st1 := func() any { if (pairp(fpMovs) && alEq(alHead(fpMovs), alSym("err"))) { return func() any { panic(alCat("A64 recv FP parcopy error: ", nth(1, fpMovs))) }() }; return xaBeA64EmitParcopyMovs(fpMovs, fr, st) }()
		ng := xaListLen(gprXl)
		if (ng == 0) {
			return st1
		} else if (ng == 1) {
			if alTruthy(alHead(gprLive)) {
				return xaBeA64StoreGpr(alHead(gprXl), 0, st1)
			} else {
				return st1
			}
		} else {
			return xaBeA64EmitMvGprRecvCore(gprRa, gprXl, gprLive, fr, nil, st1)
		}
	}
}

// Lower single- or multi-value call return reception across both FPR and GPR/TC return lanes.
func xaBeA64EmitRecvResults(dsts any, locMap any, vmap any, fr any, st any) any {
	return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, nil, st)
}

// Compute the base pointer to GC-staged argv slots (or 0 when `argc == 0`) into `reg`.
func xaBeA64EmitArgvPtr(reg any, argc any, fr any, st any) any {
	if (argc == 0) {
		return xaBeA64Emit([]any{alSym("movz"), reg, 0, 0}, st)
	} else {
		return xaBeA64EmitAddOff(reg, 29, xaBeA64StageArgvOff(fr, argc), 17, st)
	}
}

// Check whether all closure-call arguments are GPR/val (eligible for the inline direct `blr` fast path).
func xaBeA64ArgsAllGprP(args any, valtbl any) any {
	if (args == nil) {
		return true
	} else {
		oty := xaAirVOpType(alHead(args), valtbl)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (oty == nil) { return "val" }; return oty }()))
		if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
			return nil
		} else {
			return xaBeA64ArgsAllGprP(alTail(args), valtbl)
		}
	}
}

// Stage already-materialized AAPCS64 argument registers `x0..x(argc-1)` into GC staging slots for the `call.clo` slow path.
// local
func xaBeA64StageArgvRegsLoop(j any, argc any, fr any, st any) any {
	if (j >= argc) {
		return st
	} else {
		off := xaBeA64GcSlotOff(alWrap((xaBeA64FrStageStart(fr) + alWrap((alWrap((argc - 1)) - j)))))
		return xaBeA64StageArgvRegsLoop(
			alWrap((j + 1)),
			argc,
			fr,
			xaBeA64EmitStoreOff(alSym("x"), j, 29, off, 17, st),
		)
	}
}

// Lower `call.clo` / `h.mv.call`: inline tag-4 + arity check with direct `blr` for <=8 GPR args,
// falling back to GC-staged argv + `rt_call_clo` for variadic, mismatched, or multi-value calls.
func xaBeA64EmitCallCloEx(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, useCntM any, st any) any {
	opClo := alHead(args)
	cargs := alTail(args)
	argc := xaListLen(cargs)
	if ((argc <= 8) && (xaListLen(dsts) <= 1) && alTruthy(xaBeA64ArgsAllGprP(cargs, valtbl))) {
		lslowR := xaBeA64NewLbl(".Lccslw_", st)
		lslow := alHead(lslowR)
		ldoneR := xaBeA64NewLbl(".Lccdn_", alTail(lslowR))
		ldone := alHead(ldoneR)
		st0 := alTail(ldoneR)
		cloPair := func() any { if alEq(xaAirVOpTag(opClo), alSym("var")) { return []any{alCons("x9", xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(opClo))))} }; return nil }()
		st1 := xaBeA64EmitFixedArgsSetup(cargs, cloPair, valtbl, locMap, vmap, fr, dataMap, st0)
		st2 := func() any { if alEq(xaAirVOpTag(opClo), alSym("var")) { return st1 }; return xaBeA64LoadOpGpr(opClo, 9, locMap, vmap, fr, nil, dataMap, st1) }()
		st3a := func() any {
			__th_1 := st2
			__th_2 := xaBeA64Emit([]any{alSym("and-bm"), 17, 9, 0, 2}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), 17, 4}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("bcond"), "ne", lslow}, __th_3)
			return xaBeA64Emit([]any{alSym("ldur-x"), 17, 9, 12}, __th_4)
		}()
		st3 := func() any {
			if (argc == 0) {
				return xaBeA64Emit([]any{alSym("cbnz"), 17, lslow}, st3a)
			} else {
				__th_1 := st3a
				__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), 17, argc}, __th_1)
				return xaBeA64Emit([]any{alSym("bcond"), "ne", lslow}, __th_2)
			}
		}()
		st4 := func() any {
			__th_1 := st3
			__th_2 := xaBeA64Emit([]any{alSym("ldur-x"), 16, 9, 4}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("blr"), 16}, __th_2)
			return xaBeA64Emit([]any{alSym("lbl"), ldone}, __th_3)
		}()
		st5a := xaBeA64StageArgvRegsLoop(
			0,
			argc,
			fr,
			[]any{alCons([]any{alSym("lbl"), lslow}, nth(1, st4)), nth(0, st4), nth(2, st4)},
		)
		st5b := func() any {
			__th_1 := st5a
			__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), 0, 9}, __th_1)
			__th_3 := xaBeA64EmitImm64(1, argc, __th_2)
			__th_4 := xaBeA64EmitArgvPtr(2, argc, fr, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("bl"), "rt_call_clo"}, __th_4)
			__th_6 := xaBeA64ScrubStageSlots(argc, fr, __th_5)
			return xaBeA64Emit([]any{alSym("b"), ldone}, __th_6)
		}()
		st5 := []any{nth(1, st5b), nth(0, st5b), nth(2, st5b)}
		return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, st5)
	} else {
		st0 := func() any { if alTruthy(xaBeA64DstsNeedMvP(dsts, useCntM, nil)) { return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, st) }; return st }()
		st1 := xaBeA64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, st0)
		st2 := xaBeA64LoadOpGpr(opClo, 0, locMap, vmap, fr, nil, dataMap, st1)
		__th_1 := func() any {
			__th_1 := st2
			__th_2 := xaBeA64EmitImm64(1, argc, __th_1)
			__th_3 := xaBeA64EmitArgvPtr(2, argc, fr, __th_2)
			return xaBeA64Emit([]any{alSym("bl"), "rt_call_clo"}, __th_3)
		}()
		__th_2 := xaBeA64ScrubStageSlots(argc, fr, __th_1)
		return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, __th_2)
	}
}

// Lower `call.clo` / `h.mv.call` using conservative full-MV reception when use counts are absent.
func xaBeA64EmitCallClo(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, st any) any {
	return xaBeA64EmitCallCloEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, nil, st)
}

// Lower `call.rt` via GC-staged `(argc, argv)` for variadic runtime entries or fixed AAPCS64 register setup.
func xaBeA64EmitCallRtEx(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, useCntM any, st any) any {
	rtName := xaAirVCalleeName(args)
	cargs := alTail(args)
	varP := xaBeA64RtVariadicP(rtName)
	st0 := func() any { if alTruthy(xaBeA64DstsNeedMvP(dsts, useCntM, nil)) { return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, st) }; return st }()
	if alTruthy(varP) {
		argc := xaListLen(cargs)
		st1 := xaBeA64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, st0)
		__th_1 := func() any {
			__th_1 := st1
			__th_2 := xaBeA64EmitImm64(0, argc, __th_1)
			__th_3 := xaBeA64EmitArgvPtr(1, argc, fr, __th_2)
			return xaBeA64Emit([]any{alSym("bl"), rtName}, __th_3)
		}()
		__th_2 := xaBeA64ScrubStageSlots(argc, fr, __th_1)
		return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, __th_2)
	} else {
		st1 := func() any {
			__th_1 := st0
			__th_2 := xaBeA64EmitFixedArgsSetup(cargs, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64Emit([]any{alSym("bl"), rtName}, __th_2)
		}()
		return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, st1)
	}
}

// Lower `call.rt` using conservative full-MV reception when use counts are absent.
func xaBeA64EmitCallRt(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, st any) any {
	return xaBeA64EmitCallRtEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, nil, st)
}

// Stage the arguments of a direct `call` / `call.u` instruction `ins` (operands `args`, callee first) into
// `x0..x7` / `d0..d7` (+ Tier-1 `d16..d23` / Tier-2 `[sp + 8*j]` when `ins` carries `(attr abi ...)`).
func xaBeA64CallStageArgs(ins any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	lay := xaAirIntCallLayout(ins, xaAirRaTargetA64())
	if (lay == nil) {
		return xaBeA64EmitFixedArgsSetup(alTail(args), nil, valtbl, locMap, vmap, fr, dataMap, st)
	} else {
		return xaBeA64EmitAbiArgsSetup(lay, alTail(args), nil, valtbl, locMap, vmap, fr, dataMap, nil, st)
	}
}

// Receive the results `dsts` of a direct call instruction `ins` from their ABI registers (direct parcopy for `raw-mv`).
func xaBeA64CallRecv(ins any, dsts any, locMap any, vmap any, fr any, useCntM any, st any) any {
	if alTruthy(xaAirIntCallRawMvP(ins)) {
		return xaBeA64EmitRecvRawMv(dsts, locMap, vmap, fr, useCntM, st)
	} else {
		return xaBeA64EmitRecvResultsEx(dsts, locMap, vmap, fr, useCntM, st)
	}
}

// Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
func xaBeA64Tier2MaxInsts(insts any, i any, n any, tgt any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		m := func() any { if (alEqual(op, "call") || alEqual(op, "call.u")) { return xaAirIntTier2Count(xaAirIntCallLayout(ins, tgt)) }; return 0 }()
		return xaBeA64Tier2MaxInsts(
			insts,
			alWrap((i + 1)),
			n,
			tgt,
			func() any { if (m > acc) { return m }; return acc }(),
		)
	}
}

// Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
func xaBeA64Tier2MaxBlks(blks any, b any, nb any, tgt any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		acc1 := xaBeA64Tier2MaxInsts(insts, 0, alLen(insts), tgt, acc)
		return xaBeA64Tier2MaxBlks(blks, alWrap((b + 1)), nb, tgt, acc1)
	}
}

// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
// rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
func xaBeA64Tier2OutBytes(x any) any {
	if (!(pairp(x) && alEq(alHead(x), alSym("air-fn")))) {
		return 0
	} else {
		blks := xaAirFnBlocks(x)
		return xaAirIntTier2Bytes(xaBeA64Tier2MaxBlks(blks, 0, alLen(blks), xaAirRaTargetA64(), 0))
	}
}

// True when AArch64 MIR list `xs` loads any incoming Tier-2 parameter from `[x29 + disp]` (`disp >= 16`).
func xaBeA64IrHasTier2InP(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if ((alEq(op, alSym("ldr-d")) || alEq(op, alSym("ldr-x"))) &&
			pairp(alTail(alTail(alTail(ins)))) &&
			(nth(2, ins) == 29) &&
			(nth(3, ins) >= 16)) {
			return true
		} else if ((alEq(op, alSym("ldp-d-off")) || alEq(op, alSym("ldp-off"))) &&
			pairp(alTail(alTail(alTail(alTail(ins))))) &&
			(nth(3, ins) == 29) &&
			(nth(4, ins) >= 2)) {
			return true
		} else {
			return xaBeA64IrHasTier2InP(alTail(xs))
		}
	}
}

// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
func xaBeA64Tier2InP(x any) any {
	if (pairp(x) && alEq(alHead(x), alSym("air-fn"))) {
		return (xaAirIntTier2Count(xaAirIntFnLayout(x, xaAirRaTargetA64())) > 0)
	} else if pairp(x) {
		return xaBeA64IrHasTier2InP(x)
	} else {
		return nil
	}
}

// Split AArch64 entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
func xaBeA64EntrySplitV2(params any, pos any, lay any, locMap any, vmap any, liveM any, target any, regPairs any, extras any, t2Loads any, hasEx any) any {
	if (params == nil) {
		return []any{reverse(regPairs), reverse(extras), hasEx, reverse(t2Loads)}
	} else {
		p := alHead(params)
		pname := xaAirVParamName(p)
		vid0 := xaAirRaVmapGet(vmap, pname)
		vid := func() any { if (vid0 == nil) { return -1 }; return vid0 }()
		liveP := ((vid >= 0) && alHas(liveM, vid))
		loc := func() any { if alTruthy(liveP) { return xaBeA64RaLoc(locMap, vid) }; return nil }()
		slot := xaAirIntArgSlot(lay, pos)
		kind := alHead(slot)
		targs := xaAirRaTgtArgs(target)
		if alEq(kind, alSym("gpr")) {
			return xaBeA64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(nth(1, slot), targs)), regPairs) }(),
				extras,
				t2Loads,
				hasEx,
			)
		} else if alEq(kind, alSym("fp")) {
			return xaBeA64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				func() any { if (loc == nil) { return regPairs }; return alCons(alCons(loc, nth(1, slot)), regPairs) }(),
				extras,
				t2Loads,
				hasEx,
			)
		} else if alEq(kind, alSym("tier2")) {
			return xaBeA64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				regPairs,
				extras,
				func() any { if (loc == nil) { return t2Loads }; return alCons(alCons(nth(1, slot), loc), t2Loads) }(),
				hasEx,
			)
		} else if alEq(kind, alSym("extra")) {
			return xaBeA64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				regPairs,
				func() any { if (loc == nil) { return extras }; return alCons([]any{nth(1, slot), nth(2, slot), loc}, extras) }(),
				t2Loads,
				true,
			)
		} else {
			return xaBeA64EntrySplitV2(
				alTail(params),
				alWrap((pos + 1)),
				lay,
				locMap,
				vmap,
				liveM,
				target,
				regPairs,
				extras,
				t2Loads,
				hasEx,
			)
		}
	}
}

// Emit loads for incoming Tier-2 stack parameters from `[x29 + 16 + 8*j]` into their AArch64 RA locations.
func xaBeA64LoadTier2Params(t2Loads any, fr any, st any) any {
	if (t2Loads == nil) {
		return st
	} else {
		it := alHead(t2Loads)
		j := alHead(it)
		xloc := xaBeA64ResolveLoc(alTail(it), fr)
		disp := alWrap((16 + alWrap((8 * j))))
		st1 := func() any {
			if alEq(alHead(xloc), alSym("fpr")) {
				return xaBeA64Emit([]any{alSym("ldr-d"), alTail(xloc), 29, disp}, st)
			} else if alEq(alHead(xloc), alSym("gpr")) {
				return xaBeA64Emit([]any{alSym("ldr-x"), alTail(xloc), 29, disp}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 29, disp}, __th_1)
				return xaBeA64StoreGpr(xloc, 16, __th_2)
			}
		}()
		return xaBeA64LoadTier2Params(alTail(t2Loads), fr, st1)
	}
}

// Emit entry parameter copies for an AArch64 `raw-f64-v2` function (Tier-1 `d16..d23` + Tier-2 `[x29 + 16 + 8*j]`).
func xaBeA64EmitEntryParamsV2(airFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, st any) any {
	params := xaAirFnParams(airFn)
	liveM := xaBeA64FrLiveM(fr)
	lay := xaAirIntFnLayout(airFn, target)
	sp := xaBeA64EntrySplitV2(params, 0, lay, locMap, vmap, liveM, target, nil, nil, nil, nil)
	cloPairs := xaBeA64CloSelfPairs(cloSelfVids, locMap, liveM, nil)
	regPairs := xaAppendFast(nth(0, sp), cloPairs)
	extras := nth(1, sp)
	hasExtraP := nth(2, sp)
	t2Loads := nth(3, sp)
	movs := xaBeA64ResolveParcopyFast(regPairs)
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("A64 entry v2 parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st
		__th_2 := xaBeA64EmitParcopyMovs(movs, fr, __th_1)
		__th_3 := xaBeA64LoadExtraParams(hasExtraP, extras, fr, __th_2)
		return xaBeA64LoadTier2Params(t2Loads, fr, __th_3)
	}
}

// Split AArch64 call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras max-e t2-stores)`.
func xaBeA64SplitCallArgsLay(args any, pos any, lay any, vmap any, locMap any, target any, regPairs any, immRegs any, extras any, maxE any, t2Stores any) any {
	if (args == nil) {
		return []any{reverse(regPairs), reverse(immRegs), reverse(extras), maxE, reverse(t2Stores)}
	} else {
		op := alHead(args)
		tag := xaAirVOpTag(op)
		slot := xaAirIntArgSlot(lay, pos)
		kind := alHead(slot)
		targs := xaAirRaTgtArgs(target)
		if (alEq(kind, alSym("gpr")) || alEq(kind, alSym("fp"))) {
			dstReg := func() any { if alEq(kind, alSym("gpr")) { return nth(nth(1, slot), targs) }; return nth(1, slot) }()
			if alEq(tag, alSym("var")) {
				loc := xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
				return xaBeA64SplitCallArgsLay(
					alTail(args),
					alWrap((pos + 1)),
					lay,
					vmap,
					locMap,
					target,
					alCons(alCons(dstReg, loc), regPairs),
					immRegs,
					extras,
					maxE,
					t2Stores,
				)
			} else {
				return xaBeA64SplitCallArgsLay(
					alTail(args),
					alWrap((pos + 1)),
					lay,
					vmap,
					locMap,
					target,
					regPairs,
					alCons(alCons(dstReg, op), immRegs),
					extras,
					maxE,
					t2Stores,
				)
			}
		} else if alEq(kind, alSym("tier2")) {
			return xaBeA64SplitCallArgsLay(
				alTail(args),
				alWrap((pos + 1)),
				lay,
				vmap,
				locMap,
				target,
				regPairs,
				immRegs,
				extras,
				maxE,
				alCons(alCons(nth(1, slot), op), t2Stores),
			)
		} else if alEq(kind, alSym("extra")) {
			ei := nth(1, slot)
			rk := nth(2, slot)
			ne := alWrap((ei + func() any { if alEq(rk, alSym("simd")) { return 2 }; return 1 }()))
			return xaBeA64SplitCallArgsLay(
				alTail(args),
				alWrap((pos + 1)),
				lay,
				vmap,
				locMap,
				target,
				regPairs,
				immRegs,
				alCons([]any{ei, rk, op}, extras),
				func() any { if (ne > maxE) { return ne }; return maxE }(),
				t2Stores,
			)
		} else {
			return xaBeA64SplitCallArgsLay(
				alTail(args),
				alWrap((pos + 1)),
				lay,
				vmap,
				locMap,
				target,
				regPairs,
				immRegs,
				extras,
				maxE,
				t2Stores,
			)
		}
	}
}

// Store AArch64 Tier-2 call arguments into `[sp + 8*j]` using only `x16` (before Tier-1/ABI register parcopy).
func xaBeA64StoreTier2Args(t2Stores any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (t2Stores == nil) {
		return st
	} else {
		it := alHead(t2Stores)
		j := alHead(it)
		op := alTail(it)
		disp := alWrap((8 * j))
		varP := alEq(xaAirVOpTag(op), alSym("var"))
		xloc := func() any { if alTruthy(varP) { return xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) }; return nil }()
		st1 := func() any {
			if (alTruthy(varP) && alEq(alHead(xloc), alSym("fpr"))) {
				return xaBeA64Emit([]any{alSym("str-d"), alTail(xloc), 31, disp}, st)
			} else if (alTruthy(varP) && alEq(alHead(xloc), alSym("mem"))) {
				__th_1 := st
				__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, alTail(xloc), 17, __th_1)
				return xaBeA64Emit([]any{alSym("str-x"), 16, 31, disp}, __th_2)
			} else if (alTruthy(varP) && alEq(alHead(xloc), alSym("gpr"))) {
				return xaBeA64Emit([]any{alSym("str-x"), alTail(xloc), 31, disp}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(op, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeA64Emit([]any{alSym("str-x"), 16, 31, disp}, __th_2)
			}
		}()
		return xaBeA64StoreTier2Args(alTail(t2Stores), locMap, vmap, fr, dataMap, st1)
	}
}

// Set up AArch64 arguments under layout `lay`: extras -> Tier-2 `[sp + 8*j]` -> register parcopy -> immediates.
func xaBeA64EmitAbiArgsSetup(lay any, args any, extraPairs any, valtbl any, locMap any, vmap any, fr any, dataMap any, isTailP any, st any) any {
	_chk := func() any { if (alTruthy(isTailP) && (xaAirIntTier2Count(lay) > 0)) { return func() any { panic("A64 Tier-2 tailcall is forbidden (must demote)") }() }; return nil }()
	target := xaAirRaTargetA64()
	sp := xaBeA64SplitCallArgsLay(args, 0, lay, vmap, locMap, target, nil, nil, nil, 0, nil)
	regPairs := xaAppendFast(nth(0, sp), extraPairs)
	immRegs := nth(1, sp)
	extras := nth(2, sp)
	nQwords := nth(3, sp)
	t2Stores := nth(4, sp)
	st1 := func() any {
		__th_1 := st
		__th_2 := xaBeA64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, __th_1)
		return xaBeA64StoreTier2Args(t2Stores, locMap, vmap, fr, dataMap, __th_2)
	}()
	movs := xaBeA64ResolveParcopyFast(regPairs)
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("A64 ABI call parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st1
		__th_2 := xaBeA64EmitParcopyMovs(movs, fr, __th_1)
		return xaBeA64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2)
	}
}

// Build parcopy pairs for direct `raw-mv` GPR results (`x0..x7`, no marker check, no nil clamp, no mv-roots).
func xaBeA64RawMvGprPairs(raLocs any, lives any, idx any, acc any) any {
	if ((raLocs == nil) || (lives == nil)) {
		return reverse(acc)
	} else if (idx >= 8) {
		panic(alCat("A64 raw-mv GPR recv overflow: max 8 regs, got idx ", alStr(idx)))
	} else if alTruthy(alHead(lives)) {
		return xaBeA64RawMvGprPairs(
			alTail(raLocs),
			alTail(lives),
			alWrap((idx + 1)),
			alCons(alCons(alHead(raLocs), alCat("x", alStr(idx))), acc),
		)
	} else {
		return xaBeA64RawMvGprPairs(alTail(raLocs), alTail(lives), alWrap((idx + 1)), acc)
	}
}

// Receive `raw-mv` call results directly from `d0..d7` and `x0..x7` via parallel copies (zero TC access).
func xaBeA64EmitRecvRawMv(dsts any, locMap any, vmap any, fr any, useCntM any, st any) any {
	if (dsts == nil) {
		return st
	} else {
		sp := xaBeA64SplitRecvDstsEx(dsts, locMap, vmap, fr, useCntM, 0, nil, nil, nil, nil)
		gprRa := nth(0, sp)
		gprLive := nth(2, sp)
		fpPairs := nth(3, sp)
		fpMovs := xaBeA64ResolveParcopyFast(fpPairs)
		st1 := func() any { if (pairp(fpMovs) && alEq(alHead(fpMovs), alSym("err"))) { return func() any { panic(alCat("A64 raw-mv recv FP parcopy error: ", nth(1, fpMovs))) }() }; return xaBeA64EmitParcopyMovs(fpMovs, fr, st) }()
		gprPairs := xaBeA64RawMvGprPairs(gprRa, gprLive, 0, nil)
		gprMovs := xaBeA64ResolveParcopyFast(gprPairs)
		if (pairp(gprMovs) && alEq(alHead(gprMovs), alSym("err"))) {
			panic(alCat("A64 raw-mv recv GPR parcopy error: ", nth(1, gprMovs)))
		} else {
			return xaBeA64EmitParcopyMovs(gprMovs, fr, st1)
		}
	}
}

// Scan AArch64 MIR `ir-list` before the first call for `[x29 + 16 + 8*j]` Tier-2 entry loads (single or paired).
func xaBeA64T2ScanEntry(xs any, idx any, start any, end any, acc any) any {
	if (xs == nil) {
		return []any{start, end, reverse(acc)}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
			return []any{start, end, reverse(acc)}
		} else if ((alEq(op, alSym("ldr-d")) || alEq(op, alSym("ldr-x"))) &&
			pairp(alTail(alTail(alTail(ins)))) &&
			(nth(2, ins) == 29) &&
			(nth(3, ins) >= 16) &&
			(alMod(alWrap((nth(3, ins) - 16)), 8) == 0)) {
			j := alWrap(alDiv(alWrap((nth(3, ins) - 16)), 8))
			return xaBeA64T2ScanEntry(
				alTail(xs),
				alWrap((idx + 1)),
				func() any { if (start < 0) { return idx }; return start }(),
				alWrap((idx + 1)),
				alCons([]any{j, idx, nth(1, ins)}, acc),
			)
		} else if ((alEq(op, alSym("ldp-d-off")) || alEq(op, alSym("ldp-off"))) &&
			pairp(alTail(alTail(alTail(alTail(ins))))) &&
			(nth(3, ins) == 29) &&
			(nth(4, ins) >= 2)) {
			j := alWrap((nth(4, ins) - 2))
			return xaBeA64T2ScanEntry(
				alTail(xs),
				alWrap((idx + 1)),
				func() any { if (start < 0) { return idx }; return start }(),
				alWrap((idx + 1)),
				alCons([]any{alWrap((j + 1)), idx, nth(2, ins)}, alCons([]any{j, idx, nth(1, ins)}, acc)),
			)
		} else {
			return xaBeA64T2ScanEntry(alTail(xs), alWrap((idx + 1)), start, end, acc)
		}
	}
}

// Scan AArch64 MIR `ir-list` for Tier-2 call sites: `(bl-idx callee (j store-idx) ...)` (single or paired stores).
func xaBeA64T2ScanCalls(xs any, idx any, curStores any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if ((alEq(op, alSym("str-d")) || alEq(op, alSym("str-x"))) &&
			pairp(alTail(alTail(alTail(ins)))) &&
			(nth(2, ins) == 31) &&
			(nth(3, ins) >= 0) &&
			(alMod(nth(3, ins), 8) == 0)) {
			j := alWrap(alDiv(nth(3, ins), 8))
			return xaBeA64T2ScanCalls(alTail(xs), alWrap((idx + 1)), alCons(alCons(j, idx), curStores), acc)
		} else if ((alEq(op, alSym("stp-d-off")) || alEq(op, alSym("stp-off"))) &&
			pairp(alTail(alTail(alTail(alTail(ins))))) &&
			(nth(3, ins) == 31) &&
			(nth(4, ins) >= 0)) {
			j := nth(4, ins)
			return xaBeA64T2ScanCalls(
				alTail(xs),
				alWrap((idx + 1)),
				alCons(alCons(alWrap((j + 1)), idx), alCons(alCons(j, idx), curStores)),
				acc,
			)
		} else if (alEq(op, alSym("bl")) && pairp(alTail(ins))) {
			return xaBeA64T2ScanCalls(
				alTail(xs),
				alWrap((idx + 1)),
				nil,
				func() any { if (curStores == nil) { return acc }; return alCons([]any{idx, alStr(nth(1, ins)), reverse(curStores)}, acc) }(),
			)
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("ret")) ||
			((alEq(op, alSym("sub-i")) ||
					alEq(op, alSym("add-i")) ||
					alEq(op, alSym("sub-r")) ||
					alEq(op, alSym("add-r")) ||
					alEq(op, alSym("mov-rr"))) &&
				pairp(alTail(ins)) &&
				(nth(1, ins) == 31))) {
			return xaBeA64T2ScanCalls(alTail(xs), alWrap((idx + 1)), nil, acc)
		} else {
			return xaBeA64T2ScanCalls(alTail(xs), alWrap((idx + 1)), curStores, acc)
		}
	}
}

// Text of the `(air-fn ...) (tier2-v1 ...)` sections of one AArch64 dump entry for AIR function `afn` and `ir-list`.
func xaBeA64Tier2DumpEv(afn any, irList any) any {
	tgt := xaAirRaTargetA64()
	ob := xaBeA64Tier2OutBytes(afn)
	mIn := xaAirIntTier2Count(xaAirIntFnLayout(afn, tgt))
	ec := func() any { if (mIn > 0) { return xaBeA64T2ScanEntry(irList, 0, -1, 0, nil) }; return []any{0, 0, nil} }()
	cs := func() any { if (ob > 0) { return xaBeA64T2ScanCalls(irList, 0, nil, nil) }; return nil }()
	afnSec := alCat("(air-fn ", alCat(xaIrSexpEsc(xaAirFnName(afn)), ") "))
	return alCat(afnSec, xaBeT2FmtSection(afn, tgt, ob, ec, cs))
}

// Resolves the `i`-th destination `xloc` of a multi-dst AArch64 `l.isa` instruction.
// local
func xaBeA64IsaDstXloc(dsts any, i any, locMap any, vmap any, fr any) any {
	return xaBeA64VregLoc(xaAirVDstName(nth(i, dsts)), locMap, vmap, fr)
}

// Lowers AArch64 `hvc #0` / `smc #0` (SMCCC `x0..x3` -> `x0..x3`) using frame temp slots to avoid overlaps.
// local
func xaBeA64LowerIsaSmccc(op any, dsts any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	d0 := xaBeA64IsaDstXloc(dsts, 0, locMap, vmap, fr)
	d1 := xaBeA64IsaDstXloc(dsts, 1, locMap, vmap, fr)
	d2 := xaBeA64IsaDstXloc(dsts, 2, locMap, vmap, fr)
	d3 := xaBeA64IsaDstXloc(dsts, 3, locMap, vmap, fr)
	t0 := xaBeA64FrTmp0(fr)
	t1 := xaBeA64FrTmp1(fr)
	t2 := xaBeA64FrTmp2(fr)
	t3 := xaBeA64FrTmp3(fr)
	__th_1 := st
	__th_2 := xaBeA64LoadOpGpr(nth(0, args), 16, locMap, vmap, fr, nil, dataMap, __th_1)
	__th_3 := xaBeA64EmitStoreOff(alSym("x"), 16, 29, t0, 17, __th_2)
	__th_4 := xaBeA64LoadOpGpr(nth(1, args), 16, locMap, vmap, fr, nil, dataMap, __th_3)
	__th_5 := xaBeA64EmitStoreOff(alSym("x"), 16, 29, t1, 17, __th_4)
	__th_6 := xaBeA64LoadOpGpr(nth(2, args), 16, locMap, vmap, fr, nil, dataMap, __th_5)
	__th_7 := xaBeA64EmitStoreOff(alSym("x"), 16, 29, t2, 17, __th_6)
	__th_8 := xaBeA64LoadOpGpr(nth(3, args), 16, locMap, vmap, fr, nil, dataMap, __th_7)
	__th_9 := xaBeA64EmitStoreOff(alSym("x"), 16, 29, t3, 17, __th_8)
	__th_10 := xaBeA64EmitLoadOff(alSym("x"), 0, 29, t0, 17, __th_9)
	__th_11 := xaBeA64EmitLoadOff(alSym("x"), 1, 29, t1, 17, __th_10)
	__th_12 := xaBeA64EmitLoadOff(alSym("x"), 2, 29, t2, 17, __th_11)
	__th_13 := xaBeA64EmitLoadOff(alSym("x"), 3, 29, t3, 17, __th_12)
	__th_14 := xaBeA64Emit([]any{op, 0}, __th_13)
	__th_15 := xaBeA64EmitStoreOff(alSym("x"), 0, 29, t0, 17, __th_14)
	__th_16 := xaBeA64EmitStoreOff(alSym("x"), 1, 29, t1, 17, __th_15)
	__th_17 := xaBeA64EmitStoreOff(alSym("x"), 2, 29, t2, 17, __th_16)
	__th_18 := xaBeA64EmitStoreOff(alSym("x"), 3, 29, t3, 17, __th_17)
	__th_19 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, t0, 17, __th_18)
	__th_20 := xaBeA64StoreGpr(d0, 16, __th_19)
	__th_21 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, t1, 17, __th_20)
	__th_22 := xaBeA64StoreGpr(d1, 16, __th_21)
	__th_23 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, t2, 17, __th_22)
	__th_24 := xaBeA64StoreGpr(d2, 16, __th_23)
	__th_25 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, t3, 17, __th_24)
	return xaBeA64StoreGpr(d3, 16, __th_25)
}

// Lowers privileged & ISA AArch64 `l.isa` instructions (`mrs`/`msr`, `rndr`/`rndrrs`, `hvc0`/`smc0`, `wfi`,
// cache maintenance by VA, and explicit barriers); fails closed on non-AArch64 or disallowed sysregs.
func xaBeA64LowerIsa(ins any, dsts any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	attrs := xaAirInstAttrs(ins)
	ka := xaAirVGetAttr(attrs, "isa")
	kind := func() any { if ((!(ka == nil)) && stringp(alTail(ka))) { return alTail(ka) }; return "" }()
	if alEqual(kind, "a64-mrs") {
		sa := xaAirVGetAttr(attrs, "sysreg")
		sname := func() any { if ((!(sa == nil)) && stringp(alTail(sa))) { return alTail(sa) }; return "" }()
		sinfo := xaAirA64SysregInfo(sname)
		_ok := func() any { if ((!(sinfo == nil)) && (!(alEqual(nth(1, sinfo), "wo")))) { return true }; return func() any { panic(alCat("xa_be_a64: disallowed mrs sysreg ", sname)) }() }()
		d0 := xaBeA64IsaDstXloc(dsts, 0, locMap, vmap, fr)
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("mrs-sysreg"), 16, nth(0, sinfo)}, __th_1)
		return xaBeA64StoreGpr(d0, 16, __th_2)
	} else if alEqual(kind, "a64-msr") {
		sa := xaAirVGetAttr(attrs, "sysreg")
		sname := func() any { if ((!(sa == nil)) && stringp(alTail(sa))) { return alTail(sa) }; return "" }()
		sinfo := xaAirA64SysregInfo(sname)
		_ok := func() any { if ((!(sinfo == nil)) && (!(alEqual(nth(1, sinfo), "ro")))) { return true }; return func() any { panic(alCat("xa_be_a64: disallowed msr sysreg ", sname)) }() }()
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(nth(0, args), 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64Emit([]any{alSym("msr-sysreg"), 16, nth(0, sinfo)}, __th_2)
	} else if (alEqual(kind, "a64-rndr") || alEqual(kind, "a64-rndrrs")) {
		d0 := xaBeA64IsaDstXloc(dsts, 0, locMap, vmap, fr)
		d1 := xaBeA64IsaDstXloc(dsts, 1, locMap, vmap, fr)
		enc := func() any { if alEqual(kind, "a64-rndr") { return 22816 }; return 22817 }()
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("mrs-sysreg"), 16, enc}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("cset"), 17, "ne"}, __th_2)
		__th_4 := xaBeA64StoreGpr(d1, 17, __th_3)
		return xaBeA64StoreGpr(d0, 16, __th_4)
	} else if alEqual(kind, "a64-hvc0") {
		return xaBeA64LowerIsaSmccc(alSym("hvc"), dsts, args, locMap, vmap, fr, dataMap, st)
	} else if alEqual(kind, "a64-smc0") {
		return xaBeA64LowerIsaSmccc(alSym("smc"), dsts, args, locMap, vmap, fr, dataMap, st)
	} else if alEqual(kind, "a64-wfi") {
		return xaBeA64Emit([]any{alSym("wfi")}, st)
	} else if alEqual(kind, "a64-dsb-sy") {
		return xaBeA64Emit([]any{alSym("dsb-sy")}, st)
	} else if alEqual(kind, "a64-dsb-ish") {
		return xaBeA64Emit([]any{alSym("dsb-ish")}, st)
	} else if alEqual(kind, "a64-dsb-ishst") {
		return xaBeA64Emit([]any{alSym("dsb-ishst")}, st)
	} else if alEqual(kind, "a64-isb") {
		return xaBeA64Emit([]any{alSym("isb")}, st)
	} else if (alEqual(kind, "a64-dc-cvac") ||
		alEqual(kind, "a64-dc-civac") ||
		alEqual(kind, "a64-dc-ivac") ||
		alEqual(kind, "a64-ic-ivau")) {
		mop := func() any {
			if alEqual(kind, "a64-dc-cvac") {
				return alSym("dc-cvac")
			} else if alEqual(kind, "a64-dc-civac") {
				return alSym("dc-civac")
			} else if alEqual(kind, "a64-dc-ivac") {
				return alSym("dc-ivac")
			} else {
				return alSym("ic-ivau")
			}
		}()
		__th_1 := st
		__th_2 := xaBeA64LoadOpGpr(nth(0, args), 16, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeA64Emit([]any{mop, 16}, __th_2)
	} else {
		panic(alCat("xa_be_a64: unsupported or wrong-arch l.isa kind: ", kind))
	}
}

