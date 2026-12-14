// [Alien pure view (go) | 165 fns, 0 structs | 9 effectful]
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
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

// Concatenate all hand-written AArch64 startup, GC, closure, thread, try/catch, and sandbox trampolines.
func xaBeA64TrampolineIr() any {
	return xaBeA64TrampolineIrOpts(nil)
}

// Slice `xa-be-a64-tramp-core-ir` down to only the live trampoline sections (`rt_call_clo` always kept for `.La_cclo_regs`).
// local
func xaBeA64SliceCoreLoop(ir any, gcP any, tguardP any, cvecP any, cloneP any, stripCloneP any, keep any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else {
		ins := alHead(ir)
		if (pairp(ins) && alEq(alHead(ins), alSym("lbl"))) {
			nm := nth(1, ins)
			if alEqual(nm, "rt_gc_entry") {
				return xaBeA64SliceCoreLoop(
					alTail(ir),
					gcP,
					tguardP,
					cvecP,
					cloneP,
					stripCloneP,
					gcP,
					func() any { if alTruthy(gcP) { return alCons(ins, acc) }; return acc }(),
				)
			} else if alEqual(nm, "rt_call_clo") {
				return xaBeA64SliceCoreLoop(
					alTail(ir),
					gcP,
					tguardP,
					cvecP,
					cloneP,
					stripCloneP,
					true,
					alCons(ins, acc),
				)
			} else if alEqual(nm, "rt_tail_guard") {
				return xaBeA64SliceCoreLoop(
					alTail(ir),
					gcP,
					tguardP,
					cvecP,
					cloneP,
					stripCloneP,
					tguardP,
					func() any { if alTruthy(tguardP) { return alCons(ins, acc) }; return acc }(),
				)
			} else if alEqual(nm, "rt_call_clo_vec") {
				return xaBeA64SliceCoreLoop(
					alTail(ir),
					gcP,
					tguardP,
					cvecP,
					cloneP,
					stripCloneP,
					cvecP,
					func() any { if alTruthy(cvecP) { return alCons(ins, acc) }; return acc }(),
				)
			} else if alEqual(nm, "rt_clone_thread") {
				if (!alTruthy(cloneP)) {
					return reverse(acc)
				} else if alTruthy(stripCloneP) {
					return reverse(alCons([]any{alSym("ret")}, alCons([]any{alSym("movn"), 0, 0, 0}, alCons(ins, acc))))
				} else {
					return xaBeA64SliceCoreLoop(
						alTail(ir),
						gcP,
						tguardP,
						cvecP,
						cloneP,
						stripCloneP,
						true,
						alCons(ins, acc),
					)
				}
			} else {
				return xaBeA64SliceCoreLoop(
					alTail(ir),
					gcP,
					tguardP,
					cvecP,
					cloneP,
					stripCloneP,
					keep,
					func() any { if alTruthy(keep) { return alCons(ins, acc) }; return acc }(),
				)
			}
		} else {
			return xaBeA64SliceCoreLoop(
				alTail(ir),
				gcP,
				tguardP,
				cvecP,
				cloneP,
				stripCloneP,
				keep,
				func() any { if alTruthy(keep) { return alCons(ins, acc) }; return acc }(),
			)
		}
	}
}

// Drop leading AArch64 IR forms until `(lbl start-lbl)` is reached.
// local
func xaBeA64DropUntilLbl(ir any, startLbl any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		alEq(alHead(alHead(ir)), alSym("lbl")) &&
		alEqual(nth(1, alHead(ir)), startLbl)) {
		return ir
	} else {
		return xaBeA64DropUntilLbl(alTail(ir), startLbl)
	}
}

// Emit only AArch64 `rt_bad_ret` and `rt_unwind_return` (without `rt_b_xa_try`), saving ~1.2 KB on `--lib` objects.
func xaBeA64TrampCatchOnlyIr() any {
	return xaBeA64DropUntilLbl(xaBeA64TrampTryIrC(), "rt_bad_ret")
}

// Emit shaken AArch64 core trampolines (`rt_gc_entry`, `rt_call_clo`, `rt_tail_guard`, `rt_call_clo_vec`, `rt_clone_thread`).
func xaBeA64TrampCoreIrShaken(gcP any, tguardP any, cvecP any, cloneP any, stripCloneP any) any {
	return xaBeA64SliceCoreLoop(xaBeA64TrampCoreIr(), gcP, tguardP, cvecP, cloneP, stripCloneP, true, nil)
}

// Assemble shaken AArch64 static-ELF trampolines omitting dead GC, try/unwind, clone, tail-guard, dashdash, and sandbox paths.
func xaBeA64TrampolineIrShakenExt(cliMainP any, ddP any, gcP any, tryP any, catchP any, cloneP any, sbljP any, fullSbP any, tguardP any, cvecP any, shaniP any, crc32cP any) any {
	return xaAppendFast(
		xaBeA64TrampStartIrOptsDd(cliMainP, ddP),
		xaAppendFast(
			xaBeA64TrampCoreIrShaken(gcP, tguardP, cvecP, cloneP, nil),
			xaAppendFast(
				func() any {
					if alTruthy(tryP) {
						return xaBeA64TrampTryIr()
					} else if alTruthy(catchP) {
						return xaBeA64TrampCatchOnlyIr()
					} else {
						return nil
					}
				}(),
				func() any { if alTruthy(fullSbP) { return xaBeA64TrampSbIrOpts(shaniP, crc32cP) }; return xaBeA64TrampSbRawIr(sbljP, shaniP, crc32cP, true) }(),
			),
		),
	)
}

// Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher and optional HW leaves.
func xaBeA64TrampolineIrShaken(cliMainP any, shaniP any, crc32cP any) any {
	return xaBeA64TrampolineIrShakenExt(
		cliMainP,
		true,
		true,
		true,
		nil,
		true,
		true,
		true,
		true,
		true,
		shaniP,
		crc32cP,
	)
}

// Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher.
func xaBeA64TrampolineIrOpts(cliMainP any) any {
	return xaBeA64TrampolineIrShaken(cliMainP, true, true)
}

// Pure AArch64 initializer helpers (syms, bigs, quotes) without x86 codegen
// Emit startup code interning every static symbol literal via `rt_intern_buf` into its `xsym_*` global.
func xaBeA64InitSymsLoop(symord any, cmod any, acc any) any {
	if (symord == nil) {
		return acc
	} else {
		ent := alHead(symord)
		sid := alHead(ent)
		nm := alTail(ent)
		slbl := xaObjSym("xsym_", sid, cmod)
		nlbl := xaObjSym("xsymn_", sid, cmod)
		__th_1 := acc
		__th_2 := alCons([]any{alSym("adr-lbl"), 0, nlbl}, __th_1)
		__th_3 := xaBeA64EmitImm64Onto(1, alLen(nm), __th_2)
		__th_4 := alCons([]any{alSym("bl"), "rt_intern_buf"}, __th_3)
		__th_5 := alCons([]any{alSym("adr-str-x"), 0, 16, slbl}, __th_4)
		return xaBeA64InitSymsLoop(alTail(symord), cmod, __th_5)
	}
}

// Emit startup code parsing every static bigint decimal literal via `rt_cstr_to_num` into its `xbig_*` global.
func xaBeA64InitBigsLoop(bigord any, cmod any, acc any) any {
	if (bigord == nil) {
		return acc
	} else {
		ent := alHead(bigord)
		bid := alHead(ent)
		dec := alTail(ent)
		blbl := xaObjSym("xbig_", bid, cmod)
		nlbl := xaObjSym("xbign_", bid, cmod)
		__th_1 := acc
		__th_2 := alCons([]any{alSym("adr-lbl"), 0, nlbl}, __th_1)
		__th_3 := xaBeA64EmitImm64Onto(1, alLen(dec), __th_2)
		__th_4 := alCons([]any{alSym("bl"), "rt_cstr_to_num"}, __th_3)
		__th_5 := alCons([]any{alSym("adr-str-x"), 0, 16, blbl}, __th_4)
		return xaBeA64InitBigsLoop(alTail(bigord), cmod, __th_5)
	}
}

// Split a quoted list into reversed head elements and tail (stopping before `__xa_vec_lit`/`__xa_map_lit` markers).
func xaBeA64QListSplit(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return alCons(acc, xs)
	} else if (symbolp(alHead(xs)) &&
		(alEqual(alStr(alHead(xs)), "__xa_vec_lit") || alEqual(alStr(alHead(xs)), "__xa_map_lit"))) {
		return alCons(acc, xs)
	} else {
		return xaBeA64QListSplit(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Return `2^64` as an f64 constant for pure-Lisp IEEE-754 exponent scaling.
func xaBeA64F64Two64() any {
	return (f64(4294967296) * f64(4294967296))
}

// Multiply an f64 by `2^k` in 64-bit and 1-bit steps without relying on C `libm` `ldexp`.
func xaBeA64F64Ldexp(x any, k any) any {
	if (k == 0) {
		return x
	} else if (k >= 64) {
		return xaBeA64F64Ldexp((x * xaBeA64F64Two64()), alWrap((k - 64)))
	} else if (k >= 1) {
		return xaBeA64F64Ldexp((x * f64(2)), alWrap((k - 1)))
	} else if (k <= -64) {
		return xaBeA64F64Ldexp((x / xaBeA64F64Two64()), alWrap((k + 64)))
	} else {
		return xaBeA64F64Ldexp((x / f64(2)), alWrap((k + 1)))
	}
}

// Normalize a positive normal f64 into `[2^52, 2^53)` while tracking its biased IEEE-754 exponent.
func xaBeA64F64ScaleStep(ax any, e any, lo any, hi any) any {
	if (ax < lo) {
		return xaBeA64F64ScaleStep((ax * f64(2)), alWrap((e - 1)), lo, hi)
	} else if (!(ax < hi)) {
		return xaBeA64F64ScaleStep((ax / f64(2)), alWrap((e + 1)), lo, hi)
	} else {
		return alCons(ax, e)
	}
}

// Pure-Lisp IEEE-754 binary64 serializer converting an f64 (including NaN, ±inf, -0.0, subnormals) to signed i64 bits.
func xaBeA64F64ToBits(x any) any {
	if (!(x == x)) {
		return 9221120237041090560
	} else if (x == f64("inf")) {
		return 9218868437227405312
	} else if (x == f64("-inf")) {
		return -4503599627370496
	} else if (x == f64(0)) {
		if ((f64(1) / x) < f64(0)) {
			return xaBeA64U64ToI64(alBigInt("9223372036854775808"))
		} else {
			return 0
		}
	} else {
		sign := func() any { if (x < f64(0)) { return 1 }; return 0 }()
		ax := func() any { if (sign == 1) { return (x * f64(-1)) }; return x }()
		p52 := 4503599627370496
		minNorm := xaBeA64F64Ldexp(f64(1), -1022)
		signBit := func() any { if (sign == 1) { return alBigInt("9223372036854775808") }; return 0 }()
		if (ax < minNorm) {
			return xaBeA64U64ToI64((signBit + alInt(xaBeA64F64Ldexp(ax, 1074))))
		} else {
			lo := f64(p52)
			hi := f64((p52 * 2))
			sc := xaBeA64F64ScaleStep(ax, 1075, lo, hi)
			mant := alInt(alHead(sc))
			exp := alTail(sc)
			frac := (mant - p52)
			return xaBeA64U64ToI64((signBit + ((exp * p52) + frac)))
		}
	}
}

// Emit startup code evaluating each element of a quoted vector into reverse-ordered GC slots.
func xaBeA64QInitVecLoop(elems any, slot any, subSlot any, maxSlot any, cmod any, acc any) any {
	if (elems == nil) {
		return []any{maxSlot, cmod, acc}
	} else {
		r0 := xaBeA64InitQval(alHead(elems), subSlot, maxSlot, cmod, acc)
		m1 := nth(0, r0)
		cm1 := nth(1, r0)
		a1 := nth(2, r0)
		off := xaBeA64GcSlotOff(slot)
		a2 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, off, 17, a1)
		return xaBeA64QInitVecLoop(alTail(elems), alWrap((slot - 1)), subSlot, m1, cm1, a2)
	}
}

// Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
// place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into GC slot `next-slot`, then each element, built above
// that slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in x0.
func xaBeA64InitQvecHeap(elems any, n any, nextSlot any, maxSlot any, cmod any, acc any) any {
	voff := xaBeA64GcSlotOff(nextSlot)
	a1 := func() any {
		__th_1 := acc
		__th_2 := xaBeA64EmitImm64Onto(0, n, __th_1)
		__th_3 := alCons([]any{alSym("bl"), "rt_w2p_alloc_vec_nil"}, __th_2)
		return xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, voff, 17, __th_3)
	}()
	rv := xaBeA64QInitVecHeapLoop(
		elems,
		0,
		voff,
		alWrap((nextSlot + 1)),
		xaBeA64Max2(maxSlot, alWrap((nextSlot + 1))),
		cmod,
		a1,
	)
	return []any{nth(0, rv), nth(1, rv), xaBeA64EmitLoadOffOnto(alSym("x"), 0, 29, voff, 17, nth(2, rv))}
}

// Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[x29+voff]`: build the element
// into x0 (nested data uses slots from `sub-slot`), move it to x1, point x0 at element `i` of the reloaded vector
// (tagged address + 16 - 5 + 8i) and call `rt_rem_slot`, which stores it and records an old-to-young slot.
func xaBeA64QInitVecHeapLoop(elems any, i any, voff any, subSlot any, maxSlot any, cmod any, acc any) any {
	if (elems == nil) {
		return []any{maxSlot, cmod, acc}
	} else {
		r0 := xaBeA64InitQval(alHead(elems), subSlot, maxSlot, cmod, acc)
		a1 := func() any {
			__th_1 := nth(2, r0)
			__th_2 := alCons([]any{alSym("mov-rr"), 1, 0}, __th_1)
			__th_3 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 29, voff, 17, __th_2)
			__th_4 := xaBeA64EmitAddOffOnto(0, 0, alWrap((11 + alWrap((8 * i)))), 17, __th_3)
			return alCons([]any{alSym("bl"), "rt_rem_slot"}, __th_4)
		}()
		return xaBeA64QInitVecHeapLoop(
			alTail(elems),
			alWrap((i + 1)),
			voff,
			subSlot,
			nth(0, r0),
			nth(1, r0),
			a1,
		)
	}
}

// Emit startup code building a quoted cons list right-to-left via `rt_b_cons` with GC-rooted tail.
func xaBeA64QInitListLoop(revs any, stail any, slot any, maxSlot any, cmod any, acc any) any {
	if (revs == nil) {
		return []any{maxSlot, cmod, acc}
	} else {
		r0 := xaBeA64InitQval(alHead(revs), slot, maxSlot, cmod, acc)
		m1 := nth(0, r0)
		cm1 := nth(1, r0)
		a1 := nth(2, r0)
		toff := xaBeA64GcSlotOff(stail)
		a2 := xaBeA64EmitLoadOffOnto(alSym("x"), 1, 29, toff, 17, a1)
		a3 := alCons([]any{alSym("bl"), "rt_b_cons"}, a2)
		if (alTail(revs) == nil) {
			return []any{m1, cm1, a3}
		} else {
			a4 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, toff, 17, a3)
			return xaBeA64QInitListLoop(alTail(revs), stail, slot, m1, cm1, a4)
		}
	}
}

// Emit startup code constructing a quoted map literal from its pair alist via `rt_b_map_from_pairs`.
func xaBeA64InitQmap(qv any, nextSlot any, maxSlot any, cmod any, acc any) any {
	r0 := xaBeA64InitQval(alTail(qv), nextSlot, maxSlot, cmod, acc)
	return []any{nth(0, r0), nth(1, r0), alCons([]any{alSym("bl"), "rt_b_map_from_pairs"}, nth(2, r0))}
}

// Emit startup code constructing a quoted proper or dotted list in GC-rooted initializer slots.
func xaBeA64InitQlist(qv any, nextSlot any, maxSlot any, cmod any, acc any) any {
	sp := xaBeA64QListSplit(qv, nil)
	revs := alHead(sp)
	tail := alTail(sp)
	if ((tail == nil) && pairp(revs) && (!pairp(alHead(revs)))) {
		r0 := xaBeA64InitQval(alHead(revs), nextSlot, maxSlot, cmod, acc)
		m1 := nth(0, r0)
		cm1 := nth(1, r0)
		a1 := alCons([]any{alSym("bl"), "rt_b_cons"}, alCons([]any{alSym("movz"), 1, 7, 0}, nth(2, r0)))
		if (alTail(revs) == nil) {
			return []any{m1, cm1, a1}
		} else {
			m2 := xaBeA64Max2(m1, alWrap((nextSlot + 1)))
			toff := xaBeA64GcSlotOff(nextSlot)
			a2 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, toff, 17, a1)
			return xaBeA64QInitListLoop(alTail(revs), nextSlot, alWrap((nextSlot + 1)), m2, cm1, a2)
		}
	} else {
		m0 := xaBeA64Max2(maxSlot, alWrap((nextSlot + 1)))
		rt := xaBeA64InitQval(tail, alWrap((nextSlot + 1)), m0, cmod, acc)
		toff := xaBeA64GcSlotOff(nextSlot)
		a1 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, toff, 17, nth(2, rt))
		return xaBeA64QInitListLoop(revs, nextSlot, alWrap((nextSlot + 1)), nth(0, rt), nth(1, rt), a1)
	}
}

// Emit pure AArch64 startup IR materializing any quoted datum (nil, f64, fixnum/bigint, string, sym, vec, map, pair).
func xaBeA64InitQval(qv any, nextSlot any, maxSlot any, cmod any, acc any) any {
	if (qv == nil) {
		return []any{maxSlot, cmod, alCons([]any{alSym("movz"), 0, 7, 0}, acc)}
	} else if f64p(qv) {
		bits := xaBeA64F64ToBits(qv)
		lp := xaCmodNextId(cmod)
		cm0 := alTail(lp)
		lbl := xaObjSym("xba_df64_", alHead(lp), cm0)
		cm1 := func() any {
			__th_1 := cm0
			__th_2 := xaCmodEmitData([]any{50}, __th_1)
			__th_3 := xaCmodEmitData([]any{0, lbl}, __th_2)
			__th_4 := xaCmodEmitData([]any{46, 4312}, __th_3)
			return xaCmodEmitData([]any{46, bits}, __th_4)
		}()
		return []any{maxSlot, cm1, alCons([]any{alSym("adr-lbl-add"), 0, lbl, 5}, acc)}
	} else if numberp(qv) {
		if alTruthy(xaBeA64FixnumFits(qv)) {
			return []any{maxSlot, cmod, xaBeA64EmitImm64Onto(0, (qv * 8), acc)}
		} else {
			pr := xaCmodInternBig(alStr(qv), cmod)
			cm1 := alTail(pr)
			lbl := xaObjSym("xbig_", alHead(pr), cm1)
			return []any{maxSlot, cm1, alCons([]any{alSym("adr-ldr-x"), 0, lbl}, acc)}
		}
	} else if stringp(qv) {
		if (alLen(qv) == 0) {
			return []any{maxSlot, cmod, alCons([]any{alSym("adr-ldr-x"), 0, "rt_val_empty_str"}, acc)}
		} else {
			pr := xaCmodInternStr(qv, cmod)
			cm1 := alTail(pr)
			lbl := xaObjSym("xstr_", alHead(pr), cm1)
			return []any{maxSlot, cm1, alCons([]any{alSym("adr-lbl-add"), 0, lbl, 2}, acc)}
		}
	} else if symbolp(qv) {
		low := stringDowncase(alStr(qv))
		if alEqual(low, "t") {
			return []any{maxSlot, cmod, alCons([]any{alSym("adr-ldr-x"), 0, "rt_val_t"}, acc)}
		} else {
			pr := xaCmodInternSym(low, cmod)
			cm1 := alTail(pr)
			lbl := xaObjSym("xsym_", alHead(pr), cm1)
			return []any{maxSlot, cm1, alCons([]any{alSym("adr-ldr-x"), 0, lbl}, acc)}
		}
	} else if (!pairp(qv)) {
		panic(alCat("Unsupported A64 quoted literal: ", formatSexp(qv)))
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_vec_lit")) {
		elems := alTail(qv)
		n := xaListLen(elems)
		if (n == 0) {
			return []any{
				maxSlot,
				cmod,
				func() any {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_1)
					__th_3 := alCons([]any{alSym("movz"), 1, 0, 0}, __th_2)
					return alCons([]any{alSym("bl"), "rt_b_vec"}, __th_3)
				}(),
			}
		} else if (!(alTruthy(xaInitQvecStagedP(nextSlot, n)))) {
			return xaBeA64InitQvecHeap(elems, n, nextSlot, maxSlot, cmod, acc)
		} else {
			subSlot := alWrap((nextSlot + n))
			topsl := alWrap((subSlot - 1))
			m1 := xaBeA64Max2(maxSlot, subSlot)
			rv := xaBeA64QInitVecLoop(elems, topsl, subSlot, m1, cmod, acc)
			toff := xaBeA64GcSlotOff(topsl)
			__th_1 := rv
			__th_2 := nth(2, __th_1)
			__th_3 := xaBeA64EmitImm64Onto(0, n, __th_2)
			__th_4 := xaBeA64EmitAddOffOnto(1, 29, toff, 17, __th_3)
			__th_5 := alCons([]any{alSym("bl"), "rt_b_vec"}, __th_4)
			return []any{nth(0, rv), nth(1, rv), __th_5}
		}
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_map_lit")) {
		return xaBeA64InitQmap(qv, nextSlot, maxSlot, cmod, acc)
	} else {
		return xaBeA64InitQlist(qv, nextSlot, maxSlot, cmod, acc)
	}
}

// Emit startup code initializing every `xq_*` quoted constant global while tracking peak GC slot depth.
func xaBeA64InitQuotesLoop(quos any, maxSlot any, cmod any, acc any) any {
	if (quos == nil) {
		return []any{maxSlot, cmod, acc}
	} else {
		ent := alHead(quos)
		qid := alHead(ent)
		qv := alTail(ent)
		r0 := xaBeA64InitQval(qv, 0, maxSlot, cmod, acc)
		m1 := nth(0, r0)
		cm1 := nth(1, r0)
		qlbl := xaObjSym("xq_", qid, cm1)
		__th_1 := alCons([]any{alSym("adr-str-x"), 0, 16, qlbl}, nth(2, r0))
		return xaBeA64InitQuotesLoop(alTail(quos), m1, cm1, __th_1)
	}
}

// Synthesize module init IR under `initlbl` over emission-ordered eager quotes `rquos` (counted GC frame,
// symbol/bigint/quote init, optional sandbox guard, XAO top-split, or JIT/AOT constant freeze); callers pass
// all quotes via `xa-be-a64-init-program-ir-as` or eager-only quotes via `xa-be-a64-init-program-qs`.
func xaBeA64InitProgramCore(initlbl any, allowskip any, cmod any, rquos any, topFn any, fnLblMap any) any {
	qr := xaBeA64InitQuotesLoop(rquos, 0, cmod, nil)
	nq0 := nth(0, qr)
	cmod1 := nth(1, qr)
	quocodeRev := nth(2, qr)
	nslots := xaFrameSlotsCheck(func() any { if (alMod(alWrap((1 + nq0)), 2) == 1) { return alWrap((nq0 + 1)) }; return nq0 }())
	totBelow := alWrap((8 * alWrap((1 + nslots))))
	sbP := xaCmodSandboxP(cmod1)
	_sbFchk := func() any { if (alTruthy(sbP) && (totBelow > 32768)) { return func() any { panic("Sandbox frame size limit exceeded") }() }; return true }()
	symbigRev := func() any {
		__th_1 := nil
		__th_2 := xaBeA64InitSymsLoop(reverse(xaCmodXcmsymord(cmod1)), cmod1, __th_1)
		return xaBeA64InitBigsLoop(reverse(xaCmodXcmbigord(cmod1)), cmod1, __th_2)
	}()
	st0 := []any{nil, nil, cmod1}
	st0a := xaBeA64Emit([]any{alSym("lbl"), initlbl}, st0)
	st0b := func() any {
		if (alTruthy(sbP) || (allowskip == nil)) {
			stG := xaBeA64EmitStackGuard(alWrap((totBelow + 16)), st0a)
			if alTruthy(sbP) {
				return xaBeA64EmitSbFuel(stG)
			} else {
				return stG
			}
		} else {
			return st0a
		}
	}()
	st1 := func() any {
		__th_1 := st0b
		__th_2 := xaBeA64Emit([]any{alSym("stp-pre"), 29, 30, 31, -2}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("mov-rr"), 29, 31}, __th_2)
		__th_4 := xaBeA64SubSp(totBelow, __th_3)
		__th_5 := xaBeA64EmitImm64(16, nslots, __th_4)
		__th_6 := xaBeA64Emit([]any{alSym("stur-x"), 16, 29, -8}, __th_5)
		__th_7 := xaBeA64Emit([]any{alSym("movz"), 16, 7, 0}, __th_6)
		return xaBeA64InitNilSlotsLoop(0, nslots, __th_7)
	}()
	st2 := []any{
		xaRevPrepend(reverse(quocodeRev), xaRevPrepend(reverse(symbigRev), nth(0, st1))),
		nil,
		nth(2, st1),
	}
	splitXao := alAnd(
		allowskip,
		func() any {
			return ((sbP == nil) && (!(alEqual(initlbl, "xa_init_program"))))
		},
	)
	hasTop := ((!(xaCmodXcmtops(cmod1) == nil)) || ((!(fnLblMap == nil)) && alHas(fnLblMap, topFn)))
	skipLbl := func() any { if alEqual(alLen(xaCmodXcmobjpfx(cmod1)), 0) { return ".La_skip_top" }; return alCat(".La_skip_top_", xaCmodXcmobjpfx(cmod1)) }()
	st4 := func() any {
		if alTruthy(splitXao) {
			stEnd := func() any {
				__th_1 := st2
				__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), 31, 29}, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("ldp-post"), 29, 30, 31, 2}, __th_2)
				return xaBeA64Emit([]any{alSym("ret")}, __th_3)
			}()
			if alTruthy(hasTop) {
				__th_1 := stEnd
				__th_2 := xaBeA64Emit([]any{alSym("lbl"), alCat("xa_top_", xaCmodXcmobjpfx(cmod1))}, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("stp-pre"), 29, 30, 31, -2}, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("mov-rr"), 29, 31}, __th_3)
				__th_5 := xaBeA64Emit([]any{alSym("sub-i"), 31, 31, 16}, __th_4)
				__th_6 := xaBeA64Emit([]any{alSym("movz"), 16, 0, 0}, __th_5)
				__th_7 := xaBeA64Emit([]any{alSym("stur-x"), 16, 29, -8}, __th_6)
				__th_8 := xaBeA64Emit([]any{alSym("adr-lbl"), 16, "rt_opt_sbworker"}, __th_7)
				__th_9 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 16, 0}, __th_8)
				__th_10 := xaBeA64Emit([]any{alSym("cmp-i"), 16, 0}, __th_9)
				__th_11 := xaBeA64Emit([]any{alSym("bcond"), "ne", skipLbl}, __th_10)
				__th_12 := xaBeA64Emit([]any{alSym("bl"), xaBeA64FnLbl(topFn, fnLblMap)}, __th_11)
				__th_13 := xaBeA64Emit([]any{alSym("lbl"), skipLbl}, __th_12)
				__th_14 := xaBeA64Emit([]any{alSym("mov-rr"), 31, 29}, __th_13)
				__th_15 := xaBeA64Emit([]any{alSym("ldp-post"), 29, 30, 31, 2}, __th_14)
				return xaBeA64Emit([]any{alSym("ret")}, __th_15)
			} else {
				return stEnd
			}
		} else {
			st2b := func() any {
				if (alTruthy(allowskip) && (sbP == nil) && alEqual(initlbl, "xa_init_program")) {
					return xaBeA64Emit([]any{alSym("bl"), "rt_freeze_const_globals"}, st2)
				} else if ((allowskip == nil) && (sbP == nil)) {
					return xaBeA64Emit([]any{alSym("bl"), "rt_w2s_jit_init_freeze"}, st2)
				} else {
					return st2
				}
			}()
			st3 := func() any {
				if alTruthy(hasTop) {
					if (alTruthy(allowskip) && (sbP == nil)) {
						__th_1 := st2b
						__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), 16, "rt_opt_sbworker"}, __th_1)
						__th_3 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 16, 0}, __th_2)
						__th_4 := xaBeA64Emit([]any{alSym("cmp-i"), 16, 0}, __th_3)
						__th_5 := xaBeA64Emit([]any{alSym("bcond"), "ne", skipLbl}, __th_4)
						__th_6 := xaBeA64Emit([]any{alSym("bl"), xaBeA64FnLbl(topFn, fnLblMap)}, __th_5)
						return xaBeA64Emit([]any{alSym("lbl"), skipLbl}, __th_6)
					} else {
						return xaBeA64Emit([]any{alSym("bl"), xaBeA64FnLbl(topFn, fnLblMap)}, st2b)
					}
				} else {
					return st2b
				}
			}()
			__th_1 := st3
			__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), 31, 29}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("ldp-post"), 29, 30, 31, 2}, __th_2)
			return xaBeA64Emit([]any{alSym("ret")}, __th_3)
		}
	}()
	return alCons(nth(2, st4), reverse(nth(0, st4)))
}

// Synthesize the standard `xa_init_program` initializer (offloading static pair quotes into the lazy global DAG).
func xaBeA64InitProgramIr(cmod any, topFn any, fnLblMap any) any {
	return xaBeA64InitProgramQsDispatch(cmod, topFn, fnLblMap)
}

// Demand-driven runtime call-graph shaker: keeps only rt-mod functions reachable from
// user-lmod + extra-roots + core GC/error/string/symbol runtime routines.
// Resolve a `h.clo.new` target (including `__xa_b_*` builtins) into its runtime function and closure labels for shaking.
func xaBeA64ShakeAddCloRef(cname any, acc any) any {
	subnm := func() any { if ((alLen(cname) >= 7) && alEqual(alSub(cname, 0, 7), "__xa_b_")) { return alSub(cname, 7, alLen(cname)) }; return cname }()
	bi := xaBuiltinInfo(subnm)
	if (bi == nil) {
		return alCons(cname, acc)
	} else {
		return alCons(nth(1, bi), alCons(nth(2, bi), acc))
	}
}

// Extract all runtime symbol references implied by one AIR instruction (calls, closures, allocs, traps, ryu).
func xaBeA64ShakeFnRefsInst(ins any, acc any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
		cn := xaAirVCalleeName(args)
		if alEqual(cn, "rt_f64_to_str_raw") {
			return alCons("rt_ryu_format", alCons(cn, acc))
		} else {
			return alCons(cn, acc)
		}
	} else if alEqual(op, "l.sym.addr") {
		return alCons(alStr(xaAirVOpArg1(nth(0, args))), acc)
	} else if alEqual(op, "h.clo.new") {
		acc1 := func() any { if (xaListLen(args) > 1) { return alCons("rt_alloc_clo", alCons("rt_rem_slot", acc)) }; return acc }()
		return xaBeA64ShakeAddCloRef(xaAirVCalleeName(args), acc1)
	} else if alEqual(op, "h.const") {
		if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			return alCons(alStr(xaAirVOpArg1(alHead(args))), acc)
		} else {
			return acc
		}
	} else if alEqual(op, "h.arena.enter") {
		return alCons("rt_arena_enter", acc)
	} else if alEqual(op, "h.arena.exit") {
		return alCons("rt_arena_exit", alCons("rt_arena_exit_mv", acc))
	} else if alEqual(op, "h.catch.enter") {
		return alCons("rt_err_catch_depth", acc)
	} else if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
		return alCons("rt_call_clo", acc)
	} else if (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill")) {
		return alCons("rt_alloc", alCons("rt_alloc_slow", alCons("rt_rem_slot", acc)))
	} else if alEqual(op, "l.store.wb") {
		return alCons("rt_rem_slot", acc)
	} else if (alEqual(op, "l.sdiv") ||
		alEqual(op, "l.udiv") ||
		alEqual(op, "l.srem") ||
		alEqual(op, "l.urem")) {
		return alCons("rt_div_zero", acc)
	} else {
		return acc
	}
}

// Extract all runtime symbol references implied by one AIR terminator (tailcalls, catch-ret, traps, unreachable).
func xaBeA64ShakeFnRefsTerm(tm any, acc any) any {
	if (tm == nil) {
		return acc
	} else {
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
			cn := xaAirVCalleeName(args)
			if alEqual(cn, "rt_f64_to_str_raw") {
				return alCons("rt_ryu_format", alCons(cn, acc))
			} else {
				return alCons(cn, acc)
			}
		} else if alEqual(op, "tailcall.clo") {
			return alCons("rt_call_clo", acc)
		} else if alEqual(op, "h.catch-ret") {
			return alCons("rt_arena_unwind_to", alCons("rt_unwind_return", acc))
		} else if alEqual(op, "trap") {
			if pairp(args) {
				kind := alStr(xaAirVOpArg1(alHead(args)))
				return alCons(func() any { if alEqual(kind, "user") { return "rt_b_error" }; return xaBeA64TrapLabel(kind) }(), acc)
			} else {
				return acc
			}
		} else if alEqual(op, "unreachable") {
			return alCons("rt_err_type", acc)
		} else {
			return acc
		}
	}
}

// Scan all instructions in a block and accumulate referenced runtime symbols.
func xaBeA64ShakeScanInsts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeA64ShakeScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaBeA64ShakeFnRefsInst(xaAirVInstAt(insts, i), acc),
		)
	}
}

// Scan all blocks and terminators of a function to gather outgoing runtime symbol references.
func xaBeA64ShakeScanBlks(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		__th_1 := acc
		__th_2 := xaBeA64ShakeScanInsts(insts, 0, xaAirVNinsts(insts), __th_1)
		__th_3 := xaBeA64ShakeFnRefsTerm(xaAirBlkTerm(blk), __th_2)
		return xaBeA64ShakeScanBlks(blks, alWrap((i + 1)), n, __th_3)
	}
}

// Collect all runtime symbol references across every function in a module.
func xaBeA64ShakeScanModFns(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaBeA64ShakeScanModFns(
			alTail(fns),
			xaBeA64ShakeScanBlks(
				xaAirFnBlocks(alHead(fns)),
				0,
				xaAirVNblks(xaAirFnBlocks(alHead(fns))),
				acc,
			),
		)
	}
}

// Map each `(entry ...)` alias of a runtime function back to its canonical function name.
func xaBeA64ShakeRegAliases(aliases any, canon any, aliasM any) any {
	if (aliases == nil) {
		return aliasM
	} else {
		return xaBeA64ShakeRegAliases(alTail(aliases), canon, alPut(aliasM, alHead(aliases), canon))
	}
}

// Index runtime functions by name and entry alias, and collect all `rt_err_*` handlers as permanent roots.
func xaBeA64ShakeBuildRtMaps(fns any, fnM any, aliasM any, alwaysAcc any) any {
	if (fns == nil) {
		return []any{fnM, aliasM, alwaysAcc}
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		aliases := xaBeA64FnEntryAliases(xaAirFnAttrs(fn), nil)
		fnM1 := alPut(fnM, nm, fn)
		aliasM1 := xaBeA64ShakeRegAliases(aliases, nm, alPut(aliasM, nm, nm))
		alw1 := func() any { if ((alLen(nm) >= 7) && alEqual(alSub(nm, 0, 7), "rt_err_")) { return alCons(nm, alwaysAcc) }; return alwaysAcc }()
		return xaBeA64ShakeBuildRtMaps(alTail(fns), fnM1, aliasM1, alw1)
	}
}

// BFS/worklist reachability closure over runtime functions starting from user/core/extra roots.
func xaBeA64ShakeWorklist(wl any, visited any, aliasM any, fnM any) any {
	if (wl == nil) {
		return visited
	} else {
		sym := alHead(wl)
		rest := alTail(wl)
		cname := func() any { if stringp(sym) { return alGet(aliasM, sym) }; return nil }()
		if (cname == nil) {
			return xaBeA64ShakeWorklist(rest, visited, aliasM, fnM)
		} else if alHas(visited, cname) {
			return xaBeA64ShakeWorklist(rest, visited, aliasM, fnM)
		} else {
			visited1 := alPut(visited, cname, true)
			fn := alGet(fnM, cname)
			blks := func() any { if (fn == nil) { return nil }; return xaAirFnBlocks(fn) }()
			refs := func() any { if (blks == nil) { return nil }; return xaBeA64ShakeScanBlks(blks, 0, xaAirVNblks(blks), nil) }()
			return xaBeA64ShakeWorklist(xaRevPrepend(refs, rest), visited1, aliasM, fnM)
		}
	}
}

// Filter a runtime module's function list down to those marked reachable in `visited`.
func xaBeA64ShakeFilterFns(fns any, visited any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		return xaBeA64ShakeFilterFns(
			alTail(fns),
			visited,
			func() any { if alHas(visited, xaAirFnName(fn)) { return alCons(fn, acc) }; return acc }(),
		)
	}
}

// Tree-shake the AArch64 AIR runtime module, retaining only functions reachable from user code and core roots.
func xaBeA64ShakeRtFns(userLmod any, rtMod any, extraRoots any) any {
	rtFns := xaAirModFuncs(rtMod)
	maps := xaBeA64ShakeBuildRtMaps(rtFns, map[any]any{}, map[any]any{}, nil)
	fnM := nth(0, maps)
	aliasM := nth(1, maps)
	errRoots := nth(2, maps)
	coreRoots := []any{
		"rt_alloc_slow",
		"rt_gc_run",
		"rt_gc_copy",
		"rt_gc_scan_obj",
		"rt_gc_scan_range",
		"rt_gc_sweep_syms",
		"rt_gc_grow_for",
		"rt_intern_buf",
		"rt_b_string_to_symbol",
		"rt_str_alloc",
		"rt_sb_stack_err",
		"rt_div_zero",
		"rt_prim_oob",
		"rt_b_error",
		"rt_fatal_str",
		"rt_err_notfn",
		"rt_err_arity",
		"rt_err_arity_clo",
		"rt_err_type",
		"rt_err_i64_val",
		"rt_err_catch_depth",
	}
	uRefs := xaBeA64ShakeScanModFns(xaAirModFuncs(userLmod), nil)
	wl0 := xaRevPrepend(errRoots, xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs)))
	visited := xaBeA64ShakeWorklist(wl0, map[any]any{}, aliasM, fnM)
	keptFns := xaBeA64ShakeFilterFns(rtFns, visited, nil)
	return xaAirMkMod(xaAirModName(rtMod), xaAirModData(rtMod), keptFns, xaAirModAttrs(rtMod))
}

// Map referenced builtin closure labels to their underlying runtime implementation function labels.
func xaBeA64CollectBcloFlbls(refs any, bcloTbl any, acc any) any {
	if (refs == nil) {
		return acc
	} else {
		ent := alGet(bcloTbl, alHead(refs))
		if (ent == nil) {
			return xaBeA64CollectBcloFlbls(alTail(refs), bcloTbl, acc)
		} else {
			return xaBeA64CollectBcloFlbls(alTail(refs), bcloTbl, alCons(nth(0, ent), acc))
		}
	}
}

// Deduplicate a list of builtin closure labels while preserving first-seen order.
func xaBeA64MergeBclosLoop(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if (!(alHas(seen, x))) {
			return xaBeA64MergeBclosLoop(alTail(xs), alPut(seen, x, true), alCons(x, acc))
		} else {
			return xaBeA64MergeBclosLoop(alTail(xs), seen, acc)
		}
	}
}

// Union and deduplicate two lists of referenced builtin closure labels.
func xaBeA64MergeBclos(a any, b any) any {
	return xaBeA64MergeBclosLoop(xaAppendFast(a, b), map[any]any{}, nil)
}

// Insert every `'lbl` definition from an AArch64 code/data form list into a symbol set.
func xaBeA64CollectLblsInto(forms any, tbl any) any {
	if (forms == nil) {
		return tbl
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("lbl")) && (!(nth(1, f) == nil))) {
			return xaBeA64CollectLblsInto(alTail(forms), alPut(tbl, nth(1, f), true))
		} else {
			return xaBeA64CollectLblsInto(alTail(forms), tbl)
		}
	}
}

// Assemble the required runtime shaker roots for `_start`/trampolines, builtin closures, quotes/bigints, and optional JIT
// (`rt_w2p_alloc_vec_nil` and `rt_rem_slot` build a quoted vector too wide for init-frame staging in place).
func xaBeA64ExtraRoots(cmod0c any, bcloFlbls any, usesJitP any) any {
	return xaBeA64ExtraRootsOpts(cmod0c, bcloFlbls, usesJitP, nil)
}

// Remove only generic CLI roots, keeping the original order and preserving independent closure roots.
// local
func xaBeA64CustomCliRoots(roots any, generic any, acc any) any {
	if (roots == nil) {
		return reverse(acc)
	} else {
		root := alHead(roots)
		return xaBeA64CustomCliRoots(
			alTail(roots),
			generic,
			func() any { if alTruthy(xaBeA64InListP(root, generic)) { return acc }; return alCons(root, acc) }(),
		)
	}
}

// Keep generic CLI roots for general-purpose and ACR dispatchers, not for proven custom CLI ELFs.
// local
func xaBeA64ExtraRootsOpts(cmod0c any, bcloFlbls any, usesJitP any, cliMainP any) any {
	startup := []any{
		"rt_gc_run",
		"rt_intern_buf",
		"rt_err_notfn",
		"rt_err_arity",
		"rt_err_arity_clo",
		"rt_err_type",
		"rt_err_i64_val",
		"rt_err_catch_depth",
		"rt_err_not_vec",
		"rt_fatal_str",
		"rt_b_vec",
		"rt_rem_slot",
		"rt_arena_unwind_to",
		"rt_arena_unwind_to_depth",
		"rt_sigaction_ign_pipe",
		"rt_init_main_stk",
		"rt_w1s_init_heap",
		"rt_freeze_const_globals",
		"rt_find_export",
		"rt_b_format_sexp",
		"rt_write_cstr",
		"rt_b_string_to_number",
		"rt_w1s_str_from_cstr",
		"rt_b_cons",
		"rt_b_reverse",
		"rt_b_parse_lisp",
		"rt_cli_args_list",
		"rt_b_car",
		"rt_b_cdr",
		"rt_apply_list",
		"rt_sb_stack_err",
		"rt_cli_file_arg",
		"rt_cli_aln_file_arg",
		"rt_cli_aln_manifest",
		"rt_cli_env_telemetry",
		"rt_cli_validate_flags",
		"rt_cli_run_repl",
		"rt_cli_run_comp_daemon",
		"rt_cli_emit_result",
		"rt_print_profile",
	}
	baseRoots := func() any { if alTruthy(cliMainP) { return xaBeA64CustomCliRoots(startup, alCons("rt_b_cdr", xaAirM4bGenericCliRoots()), nil) }; return startup }()
	jitRoots := func() any { if alTruthy(usesJitP) { return alCons("rt_sandbox_worker_main", alCons("rt_w2s_jit_cli_exec", alCons("rt_w2s_jit_cli_cleanup", baseRoots))) }; return baseRoots }()
	r0 := xaRevPrepend(bcloFlbls, jitRoots)
	r1 := func() any { if (xaCmodXcmbigord(cmod0c) == nil) { return r0 }; return alCons("rt_cstr_to_num", r0) }()
	r2 := xaAirRtScanQuosRoots(xaCmodXcmquos(cmod0c), nil, r1)
	return r2
}

// Build compact AArch64 ELF shaker roots plus exact user+init+bclo list `u-all`, returning `(roots . u-all)`.
// local
func xaBeA64ExtraRootsCompact(cmod0c any, uRefs any, bcloRefs0 any, bcloFlbls any, usesJitP any, cliMainP any) any {
	ddP := alOr(
		xaAirRtInListP("rt_b_cli_args", uRefs),
		func() any {
			return xaAirRtInListP("rt_clo_cli_args", bcloRefs0)
		},
	)
	initQ := xaAirRtScanQuosRoots(
		xaCmodXcmquos(cmod0c),
		nil,
		func() any { if (xaCmodXcmbigord(cmod0c) == nil) { return nil }; return []any{"rt_cstr_to_num"} }(),
	)
	uAll := xaAppendFast(bcloFlbls, initQ)
	sb := xaAirM4bStaticRtRootsCompact(ddP)
	gen := alCons("rt_b_string_to_number", alCons("rt_b_car", alCons("rt_b_cdr", xaAirM4bGenericCliRoots())))
	r0 := func() any { if alTruthy(cliMainP) { return sb }; return xaRevPrepend(gen, sb) }()
	r1 := func() any { if alTruthy(usesJitP) { return alCons("rt_sandbox_worker_main", alCons("rt_w2s_jit_cli_exec", alCons("rt_w2s_jit_cli_cleanup", r0))) }; return r0 }()
	return alCons(xaRevPrepend(uAll, r1), uAll)
}

// Emit minimal exit/ret/branch stubs for shaken-out JIT/CLI/alias entries referenced in `ref-m` (nil = emit all).
// local
func xaBeA64UnusedJitCliStubsLive(rtMod any, refM any) any {
	fns := xaAirModFuncs(rtMod)
	s0 := func() any {
		if ((xaAirRtFindFn(fns, "rt_sandbox_worker_main") == nil) &&
			((refM == nil) || alTruthy(xaSbHasP("rt_sandbox_worker_main", refM)))) {
			return []any{
				[]any{alSym("lbl"), "rt_sandbox_worker_main"},
				[]any{alSym("movz"), 0, 1, 0},
				[]any{alSym("movz"), 8, 94, 0},
				[]any{alSym("svc"), 0},
			}
		} else {
			return nil
		}
	}()
	s1 := func() any {
		if ((xaAirRtFindFn(fns, "rt_w2s_jit_cli_exec") == nil) &&
			(xaAirRtFindFn(fns, "rt_aot_jit_cli_exec") == nil) &&
			((refM == nil) || alTruthy(xaSbHasP("rt_w2s_jit_cli_exec", refM)))) {
			return alCons([]any{alSym("lbl"), "rt_w2s_jit_cli_exec"}, alCons([]any{alSym("movz"), 0, 1, 0}, alCons([]any{alSym("movz"), 8, 94, 0}, alCons([]any{alSym("svc"), 0}, s0))))
		} else {
			return s0
		}
	}()
	s2 := func() any {
		if ((xaAirRtFindFn(fns, "rt_w2s_jit_cli_cleanup") == nil) &&
			((refM == nil) || alTruthy(xaSbHasP("rt_w2s_jit_cli_cleanup", refM)))) {
			return alCons([]any{alSym("lbl"), "rt_w2s_jit_cli_cleanup"}, alCons([]any{alSym("ret")}, s1))
		} else {
			return s1
		}
	}()
	alts := xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtZeroStubAlts())
	return xaBeA64StandaloneJitStubsLive(alts, fns, refM, map[any]any{}, s2)
}

// Emit minimal exit/ret stubs for `rt_sandbox_worker_main` / `rt_w2s_jit_cli_*` when JIT was shaken out.
func xaBeA64UnusedJitCliStubs(rtMod any) any {
	return xaBeA64UnusedJitCliStubsLive(rtMod, nil)
}

// Collect all string relocation target labels from one AArch64 chunk relocation list `rels` into `m`.
// local
func xaBeA64CollectRelsLbls(rels any, m any) any {
	if (rels == nil) {
		return m
	} else {
		lbl := nth(2, alHead(rels))
		return xaBeA64CollectRelsLbls(
			alTail(rels),
			func() any { if stringp(lbl) { return xaSbPut(lbl, true, m) }; return m }(),
		)
	}
}

// Collect all string relocation target labels across packed AArch64 code chunks `chunks` into `m`.
// local
func xaBeA64CollectChunksRelLbls(chunks any, m any) any {
	if (chunks == nil) {
		return m
	} else {
		return xaBeA64CollectChunksRelLbls(alTail(chunks), xaBeA64CollectRelsLbls(nth(2, alHead(chunks)), m))
	}
}

// Collect all string target labels referenced by `(addr lbl)` entries in AArch64 user data `udata` into `m`.
// local
func xaBeA64CollectUdataLbls(udata any, m any) any {
	if (udata == nil) {
		return m
	} else {
		it := alHead(udata)
		if (pairp(it) && alEq(alHead(it), alSym("addr")) && stringp(nth(1, it))) {
			return xaBeA64CollectUdataLbls(alTail(udata), xaSbPut(nth(1, it), true, m))
		} else {
			return xaBeA64CollectUdataLbls(alTail(udata), m)
		}
	}
}

// True when AArch64 runtime `.data` label `nm` must be retained for `live-lbls`.
// local
func xaBeA64RtDataKeepLblP(nm any, liveLbls any) any {
	return alOr(
		xaSbHasP(nm, liveLbls),
		func() any {
			return alOr(
				xaRtBssBufferP(nm),
				func() any {
					return (alEqual(nm, "rt_jit_symtab") || ((alLen(nm) >= 7) && alEqual(alSub(nm, 0, 7), "rt_clo_")))
				},
			)
		},
	)
}

// Merge an incoming AArch64 alignment directive `it` onto `pend-align`, keeping `'align16` over `'align8`.
// local
func xaBeA64MergeAlign(pendAlign any, it any) any {
	if ((!(pendAlign == nil)) && alEq(alHead(pendAlign), alSym("align16"))) {
		return pendAlign
	} else {
		return it
	}
}

// Shake canonical AArch64 runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
// the GC root range (`a64_static_roots_start`/`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size`
// anchor block (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
// local
func xaBeA64ShakeRtDataLoop(xs any, liveLbls any, pin any, keep any, pendAlign any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		op := func() any { if pairp(it) { return alHead(it) }; return nil }()
		if (alEq(op, alSym("align8")) || alEq(op, alSym("align16"))) {
			if (!(pin == nil)) {
				return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, pin, keep, nil, alCons(it, acc))
			} else {
				return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, keep, xaBeA64MergeAlign(pendAlign, it), acc)
			}
		} else if alEq(op, alSym("lbl")) {
			nm := nth(1, it)
			accA := func() any { if (pendAlign == nil) { return acc }; return alCons(pendAlign, acc) }()
			if alEq(pin, alSym("roots")) {
				if alEqual(nm, "rt_static_roots_end") {
					return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, nil, nil, alCons(it, accA))
				} else {
					return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("roots"), true, nil, alCons(it, accA))
				}
			} else if alEq(pin, alSym("semi")) {
				if alEqual(nm, "rt_peer_lock") {
					return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, true, nil, alCons(it, accA))
				} else {
					return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("semi"), true, nil, alCons(it, accA))
				}
			} else if (alEqual(nm, "a64_static_roots_start") || alEqual(nm, "rt_static_roots_start")) {
				return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("roots"), true, nil, alCons(it, accA))
			} else if alEqual(nm, "rt_cli_argc") {
				return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("semi"), true, nil, alCons(it, accA))
			} else if alTruthy(xaBeA64RtDataKeepLblP(nm, liveLbls)) {
				return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, true, nil, alCons(it, accA))
			} else {
				return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, nil, nil, acc)
			}
		} else if alTruthy(keep) {
			return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, pin, true, pendAlign, alCons(it, acc))
		} else {
			return xaBeA64ShakeRtDataLoop(alTail(xs), liveLbls, pin, nil, pendAlign, acc)
		}
	}
}

// Assemble AArch64 static runtime `.data` shaken directly by referenced label map `live-lbls` (full layout for JIT hosts).
// local
func xaBeA64RtDataShaken(bcloRefs any, jitSyms any, liveLbls any) any {
	base := xaBeA64RtDataForOpts(bcloRefs, jitSyms)
	if ((!(jitSyms == nil)) || (liveLbls == nil)) {
		return base
	} else {
		return xaBeA64ShakeRtDataLoop(base, liveLbls, nil, nil, nil, nil)
	}
}

// Route original ABI entries to retained standalone alternatives when absent from `fns` and referenced in `ref-m`.
// local
func xaBeA64StandaloneJitStubsLive(alts any, fns any, refM any, seen any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		edge := alHead(alts)
		orig := alHead(edge)
		alt := alTail(edge)
		emitP := alAnd(
			(!(alTruthy(xaSbHasP(orig, seen)))),
			func() any {
				return alAnd(
					alOr((refM == nil), func() any { return xaSbHasP(orig, refM) }),
					func() any {
						return alAnd(xaAirRtFindFn(fns, alt), func() any { return (!(alTruthy(xaAirRtFindFn(fns, orig)))) })
					},
				)
			},
		)
		next := func() any { if alTruthy(emitP) { return alCons([]any{alSym("lbl"), orig}, alCons([]any{alSym("b"), alt}, acc)) }; return acc }()
		seen1 := func() any { if alTruthy(emitP) { return xaSbPut(orig, true, seen) }; return seen }()
		return xaBeA64StandaloneJitStubsLive(alTail(alts), fns, refM, seen1, next)
	}
}

// Route the original ABI entries to retained standalone alternatives when the original entry is absent from `fns`.
// local
func xaBeA64StandaloneJitStubs(alts any, fns any, acc any) any {
	return xaBeA64StandaloneJitStubsLive(alts, fns, nil, map[any]any{}, acc)
}

// Insert a chunk's string symbol definitions into a defined-label lookup set.
func xaBeA64CollectSdefsInto(sdefs any, tbl any) any {
	if (sdefs == nil) {
		return tbl
	} else {
		return xaBeA64CollectSdefsInto(alTail(sdefs), alPut(tbl, alHead(alHead(sdefs)), true))
	}
}

// Gather all string symbol definitions across a list of packed code chunks.
func xaBeA64CollectChunksLbls(chunks any, tbl any) any {
	if (chunks == nil) {
		return tbl
	} else {
		return xaBeA64CollectChunksLbls(alTail(chunks), xaBeA64CollectSdefsInto(nth(3, alHead(chunks)), tbl))
	}
}

// Route original ABI entries to retained standalone alternatives using O(1) membership map `names-m` and `ref-m`.
// local
func xaBeA64StandaloneJitStubsLiveM(alts any, namesM any, refM any, seen any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		edge := alHead(alts)
		orig := alHead(edge)
		alt := alTail(edge)
		emitP := alAnd(
			(!(alTruthy(xaSbHasP(orig, seen)))),
			func() any {
				return alAnd(
					alOr((refM == nil), func() any { return xaSbHasP(orig, refM) }),
					func() any {
						return alAnd(xaSbHasP(alt, namesM), func() any { return (!(alTruthy(xaSbHasP(orig, namesM)))) })
					},
				)
			},
		)
		next := func() any { if alTruthy(emitP) { return alCons([]any{alSym("lbl"), orig}, alCons([]any{alSym("b"), alt}, acc)) }; return acc }()
		seen1 := func() any { if alTruthy(emitP) { return xaSbPut(orig, true, seen) }; return seen }()
		return xaBeA64StandaloneJitStubsLiveM(alTail(alts), namesM, refM, seen1, next)
	}
}

// Unused JIT CLI stubs and standalone forwarding stubs from O(1) kept-routine map `names-m`, filtered by `ref-m`.
// local
func xaBeA64UnusedJitCliStubsLiveM(namesM any, refM any) any {
	s0 := func() any {
		if ((!(alTruthy(xaSbHasP("rt_sandbox_worker_main", namesM)))) &&
			((refM == nil) || alTruthy(xaSbHasP("rt_sandbox_worker_main", refM)))) {
			return []any{
				[]any{alSym("lbl"), "rt_sandbox_worker_main"},
				[]any{alSym("movz"), 0, 1, 0},
				[]any{alSym("movz"), 8, 94, 0},
				[]any{alSym("svc"), 0},
			}
		} else {
			return nil
		}
	}()
	s1 := func() any {
		if ((!(alTruthy(xaSbHasP("rt_w2s_jit_cli_exec", namesM)))) &&
			(!(alTruthy(xaSbHasP("rt_aot_jit_cli_exec", namesM)))) &&
			((refM == nil) || alTruthy(xaSbHasP("rt_w2s_jit_cli_exec", refM)))) {
			return alCons([]any{alSym("lbl"), "rt_w2s_jit_cli_exec"}, alCons([]any{alSym("movz"), 0, 1, 0}, alCons([]any{alSym("movz"), 8, 94, 0}, alCons([]any{alSym("svc"), 0}, s0))))
		} else {
			return s0
		}
	}()
	s2 := func() any {
		if ((!(alTruthy(xaSbHasP("rt_w2s_jit_cli_cleanup", namesM)))) &&
			((refM == nil) || alTruthy(xaSbHasP("rt_w2s_jit_cli_cleanup", refM)))) {
			return alCons([]any{alSym("lbl"), "rt_w2s_jit_cli_cleanup"}, alCons([]any{alSym("ret")}, s1))
		} else {
			return s1
		}
	}()
	alts := xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtZeroStubAlts())
	return xaBeA64StandaloneJitStubsLiveM(alts, namesM, refM, map[any]any{}, s2)
}

// Filter label list `ks` to those registered in builtin closure table `bclo-tbl`.
// local
func xaBeA64BcloFilter(ks any, bcloTbl any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaBeA64BcloFilter(
			alTail(ks),
			bcloTbl,
			func() any { if alTruthy(xaSbHasP(alHead(ks), bcloTbl)) { return alCons(alHead(ks), acc) }; return acc }(),
		)
	}
}

// Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
// local
func xaBeA64AddBcloFlbls(bcloRefs any, bcloTbl any, m any) any {
	if (bcloRefs == nil) {
		return m
	} else {
		ent := xaSbGetVal(alHead(bcloRefs), bcloTbl)
		return xaBeA64AddBcloFlbls(
			alTail(bcloRefs),
			bcloTbl,
			func() any { if pairp(ent) { return xaSbPut(alHead(ent), true, m) }; return m }(),
		)
	}
}

// Compile the shaken runtime, synthesize `xa_init_program` and JIT symtab, and link user+runtime+top chunks into ELF64.
func xaBeA64FinishElfFromUserOpts(uChunks any, topChunks any, cmod0c any, usesJitP any, bcloRefs0 any, rtPr any, topFn any, fnLblMap0 any) any {
	bcloTbl := xaAirRtBcloTable()
	rawP := (pairp(rtPr) && pairp(alTail(rtPr)) && pairp(alTail(alTail(rtPr))))
	rtMod := func() any { if alTruthy(rawP) { return nil }; return alHead(rtPr) }()
	rtFnLblMap := func() any { if alTruthy(rawP) { return nth(3, rtPr) }; return alTail(rtPr) }()
	rtModData := func() any { if alTruthy(rawP) { return alHead(rtPr) }; return xaAirModData(rtMod) }()
	rtDm := xaBeA64BuildDataMapLoop(rtModData, map[any]any{})
	cmod0p := xaAirPreinternDataLoop(rtModData, cmod0c)
	rtRes := func() any { if alTruthy(rawP) { return xaBeA64CompileFullRtPacked(nth(1, rtPr), nth(2, rtPr), rtFnLblMap, rtDm, cmod0p) }; return xaBeA64CompileModPackedPar(xaAirModFuncs(rtMod), rtFnLblMap, rtDm, cmod0p, nil, nil) }()
	rtPl := func() any { if alTruthy(xaAirErrP(rtRes)) { return func() any { panic(alTail(rtRes)) }() }; return alTail(rtRes) }()
	rtChunks := nth(0, rtPl)
	cmod1 := xaBeA64CmodResetCode(nth(1, rtPl))
	ipr := xaBeA64InitProgramIr(cmod1, topFn, fnLblMap0)
	modf := alHead(ipr)
	initIr := alTail(ipr)
	udata := xaBeA64X86dataToA64Loop(xaBuildUserDataPooled(modf), nil)
	rtNamesM := func() any { if ((!alTruthy(usesJitP)) && alTruthy(rawP)) { return xaAirRtRformNamesMap(nth(1, rtPr), map[any]any{}) }; return nil }()
	cliMainP := alAnd((!alTruthy(usesJitP)), func() any { return xaAirM4bMainExportP(cmod0c) })
	rtRefs0 := func() any {
		if alTruthy(usesJitP) {
			return nil
		} else {
			__th_1 := xaBeA64CollectChunksRelLbls(uChunks, map[any]any{})
			__th_2 := xaBeA64CollectChunksRelLbls(topChunks, __th_1)
			__th_3 := xaBeA64CollectChunksRelLbls(rtChunks, __th_2)
			__th_4 := xaObjA64CollectRefLbls(initIr, __th_3)
			return xaBeA64CollectUdataLbls(udata, __th_4)
		}
	}()
	bcloRefsF := func() any {
		if alTruthy(usesJitP) {
			return mapKeys(bcloTbl)
		} else if alTruthy(rawP) {
			return xaBeA64MergeBclos(
				bcloRefs0,
				xaBeA64MergeBclos(
					xaBeA64BcloFilter(mapKeys(rtRefs0), bcloTbl, nil),
					xaAirRtBcloRefsFromFnLists(nil, rtModData, modf, bcloTbl),
				),
			)
		} else {
			return xaBeA64MergeBclos(
				xaBeA64MergeBclos(bcloRefs0, xaAirRtCollectBcloRefs(rtMod, cmod0c)),
				xaAirRtCollectBcloRefs(nil, modf),
			)
		}
	}()
	rtRefs := func() any { if alTruthy(usesJitP) { return nil }; return xaBeA64AddBcloFlbls(bcloRefsF, bcloTbl, rtRefs0) }()
	shaniP := alOr(usesJitP, func() any { return xaSbHasP("rt_sha256_blocks_shani", rtRefs) })
	crc32cP := alOr(usesJitP, func() any { return xaSbHasP("rt_crc32c_hw", rtRefs) })
	gcP := alOr(
		usesJitP,
		func() any {
			return alOr(
				xaSbHasP("rt_gc_entry", rtRefs),
				func() any {
					return func() any { if alTruthy(rawP) { return xaSbHasP("rt_gc_run", rtNamesM) }; return (!(xaAirRtFindFn(xaAirModFuncs(rtMod), "rt_gc_run") == nil)) }()
				},
			)
		},
	)
	tryP := alOr(
		usesJitP,
		func() any {
			return alOr(xaSbHasP("rt_b_xa_try", rtRefs), func() any { return xaSbHasP("rt_try_catch", rtRefs) })
		},
	)
	catchP := alAnd(
		(!alTruthy(tryP)),
		func() any {
			return alOr(
				xaSbHasP("rt_catch_barrier", rtRefs),
				func() any {
					return alOr(xaSbHasP("rt_unwind_return", rtRefs), func() any { return xaSbHasP("rt_bad_ret", rtRefs) })
				},
			)
		},
	)
	cloneP := alOr(usesJitP, func() any { return xaSbHasP("rt_clone_thread", rtRefs) })
	sbljP := alOr(
		usesJitP,
		func() any {
			return alOr(
				tryP,
				func() any {
					return alOr(
						xaSbHasP("rt_sb_longjmp", rtRefs),
						func() any {
							return xaSbHasP("rt_jit_invoke_tramp", rtRefs)
						},
					)
				},
			)
		},
	)
	tguardP := alOr(
		usesJitP,
		func() any {
			return alOr(
				xaSbHasP("rt_tail_guard", rtRefs),
				func() any {
					return xaSbHasP("rt_tail_guard_chk", rtRefs)
				},
			)
		},
	)
	cvecP := alOr(usesJitP, func() any { return xaSbHasP("rt_call_clo_vec", rtRefs) })
	ddP := alOr(
		usesJitP,
		func() any {
			return alOr(
				func() any { if alTruthy(rawP) { return xaSbHasP("rt_b_cli_args", rtNamesM) }; return (!(xaAirRtFindFn(xaAirModFuncs(rtMod), "rt_b_cli_args") == nil)) }(),
				func() any {
					return xaAirRtInListP("rt_clo_cli_args", bcloRefsF)
				},
			)
		},
	)
	trampOnly := xaBeA64TrampolineIrShakenExt(
		cliMainP,
		ddP,
		gcP,
		tryP,
		catchP,
		cloneP,
		sbljP,
		usesJitP,
		tguardP,
		cvecP,
		shaniP,
		crc32cP,
	)
	stubRefs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjA64CollectRefLbls(trampOnly, rtRefs) }()
	jitStubs := func() any {
		if alTruthy(usesJitP) {
			return nil
		} else if alTruthy(rawP) {
			return xaBeA64UnusedJitCliStubsLiveM(rtNamesM, stubRefs)
		} else {
			return xaBeA64UnusedJitCliStubsLive(rtMod, stubRefs)
		}
	}()
	pfxIr := xaAppendFast(trampOnly, jitStubs)
	pfxChunk := xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(pfxIr, 0, xaBeA64StreamNew(0, nil)))
	initChunk := xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(initIr, 0, xaBeA64StreamNew(0, nil)))
	jitSyms := func() any {
		if alTruthy(usesJitP) {
			rtData0 := xaBeA64RtDataForOpts(bcloRefsF, nil)
			defLbls := func() any {
				__th_1 := alPut(map[any]any{}, "xa_bss_base", true)
				__th_2 := xaBeA64CollectSdefsInto(nth(3, pfxChunk), __th_1)
				__th_3 := xaBeA64CollectChunksLbls(rtChunks, __th_2)
				return xaBeA64CollectLblsInto(rtData0, __th_3)
			}()
			return xaAirRtFilterDefinedSyms(xaAirRtJitSymsFrom(rtFnLblMap), defLbls, nil)
		} else {
			return nil
		}
	}()
	codeChunks := alCons(pfxChunk, xaAppendFast(rtChunks, xaAppendFast(uChunks, alCons(initChunk, topChunks))))
	liveLbls := func() any { if alTruthy(usesJitP) { return nil }; return xaBeA64CollectChunksRelLbls([]any{pfxChunk, initChunk}, rtRefs) }()
	rtData := xaBeA64RtDataShaken(bcloRefsF, jitSyms, liveLbls)
	jitNoteP := alAnd(usesJitP, func() any { return xaStrInListP("xa-jit-compile", xaExportNamesFor(modf)) })
	return xaDwarfA64Link(modf, codeChunks, rtData, udata, jitNoteP)
}

// Link compiled user chunks into an AArch64 ELF64 binary with no separate post-init top chunks.
func xaBeA64FinishElfFromUser(uChunks any, cmod0c any, usesJitP any, bcloRefs0 any, rtPr any, topFn any, fnLblMap0 any) any {
	return xaBeA64FinishElfFromUserOpts(uChunks, nil, cmod0c, usesJitP, bcloRefs0, rtPr, topFn, fnLblMap0)
}

// Merge the top-init fused worker result into the main AArch64 fused payload while keeping its code chunks separate.
func xaBeA64MergeTopFused(topRes any, mpl any, newId any) any {
	if (topRes == nil) {
		return []any{nil, nth(1, mpl), nth(2, mpl), nth(3, mpl), nth(4, mpl)}
	} else if alTruthy(xaAirErrP(topRes)) {
		panic(alTail(topRes))
	} else {
		cmod := nth(1, mpl)
		m2 := xaBeA64ParMergeFusedRes(
			[]any{topRes},
			0,
			1,
			cmod,
			newId,
			nil,
			reverse(nth(2, mpl)),
			nth(3, mpl),
			nth(4, mpl),
			xaCmodXcmsyms(cmod),
			xaCmodXcmsymord(cmod),
			xaCmodXcmstrs(cmod),
			xaCmodXcmstrord(cmod),
			xaCmodXcmbigs(cmod),
			xaCmodXcmbigord(cmod),
			xaCmodXcmquos(cmod),
			xaCmodXcmdata(cmod),
		)
		if alTruthy(xaAirErrP(m2)) {
			panic(alTail(m2))
		} else {
			return alTail(m2)
		}
	}
}

// Select the full raw runtime for JIT, or compactly shake with full module/export/profile context,
// returning raw `(rt-data rforms sigs lbl-map)` so workers lower and compile in one fused parallel wave.
// local
func xaBeA64ElfRtPlanExt(usesJitP any, refs any, uAll any, roots any, bcloRefs any, cmod any, cliMainP any, daemonP any) any {
	if alTruthy(usesJitP) {
		return xaAirRtFullRawAndLblMapFor("aarch64")
	} else {
		extraRoots := func() any { if alTruthy(cliMainP) { return roots }; return xaAirM4bUnbackedJitRoots(refs, bcloRefs, roots, true) }()
		allZeroP := alAnd((!alTruthy(cliMainP)), func() any { return xaAirM4bExportsAllZeroP(cmod) })
		hasReplP := alAnd((!alTruthy(cliMainP)), func() any { return xaAirM4bExportsHasReplStepP(cmod) })
		alts := xaAirRtCompactElfAltsExt(refs, uAll, extraRoots, daemonP, cmod, cliMainP, allZeroP, hasReplP)
		linkMode := alCons(alSym("compact"), alts)
		raw := xaAirRtShakenRawFromRefsOpts("aarch64", refs, extraRoots, linkMode, nil)
		names := xaAirRtRformNamesMap(nth(1, raw), map[any]any{})
		if (alTruthy(xaSbHasP("rt_b_xa_jit_sandbox_isolated", names)) &&
			(!(alTruthy(xaSbHasP("rt_sandbox_worker_main", names))))) {
			return xaAirRtShakenRawFromRefsOpts(
				"aarch64",
				refs,
				alCons("rt_sandbox_worker_main", extraRoots),
				linkMode,
				nil,
			)
		} else {
			return raw
		}
	}
}

// Select the full raw runtime for JIT. Otherwise trim routines and data, preserving the diagnostics
// of unbacked JIT calls and adding a worker entry only if its launching routine is reachable.
// local
func xaBeA64ElfRtPlan(usesJitP any, refs any, roots any, bcloRefs any, daemonP any) any {
	return xaBeA64ElfRtPlanExt(usesJitP, refs, nil, roots, bcloRefs, nil, nil, daemonP)
}

// End-to-end Linux AArch64 static ELF64 compiler from Alien AST forms (fused parallel pipeline for >=64 defs)
// honoring `--profile` (per-function fids, no inlining), `--check-contracts`, and `--trace`.
// !caps: (!jit !io !try)
func xaBeA64BuildElfFromAirOpts(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any) any {
	return xaBeA64BuildElfFromCmod(
		xaBeA64CmodWithDotprod(
			xaBeA64CmodWithLse(
				xaAirPrepCmodOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, true),
				xaBeA64CliLseP(),
			),
			xaBeA64CliDotprodP(),
		),
		prof,
	)
}

// Compile the prepared module `cmod` (profiling with `prof`) into a Linux AArch64 static ELF64 image, through the
// fused parallel pipeline for >=64 definitions.
// !caps: (!jit !io !try)
func xaBeA64BuildElfFromCmod(cmod any, prof any) any {
	return xaBeA64BuildElfFromCmodTgt(xaBeA64CmodWithTgt(cmod), prof)
}

// `cmod` naming the AArch64 Linux target when its options name none, so target checks made while lowering (such as
// the raw `f64` argument register budget of xa-air-l-rcc-fp-cap) see the ISA being compiled.
func xaBeA64CmodWithTgt(cmod any) any {
	mo := xaCmodMtOpts(cmod)
	if (pairp(mo) && (!(nth(0, mo) == nil))) {
		return cmod
	} else {
		return xaCmodSetCflags(
			cmod,
			xaCflagsWithMt(
				xaCmodCflags(cmod),
				alCons(xaTgtLookup("aarch64-linux"), func() any { if pairp(mo) { return alTail(mo) }; return []any{nil, nil, "", 0, 0} }()),
			),
		)
	}
}

// Worker of `xa-be-a64-build-elf-from-cmod` on a module that names its target.
// !caps: (!jit !io !try)
func xaBeA64BuildElfFromCmodTgt(cmod0 any, prof any) any {
	verifyIr := xaCliVerifyIrP()
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	nF0 := alWrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))))
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	sb := xaCmodSandboxP(cmod0)
	bcloTbl := xaAirRtBcloTable()
	if ((!(alEq(prof, alSym("o0")))) &&
		(verifyIr == nil) &&
		(sb == nil) &&
		(nF0 >= 64) &&
		(xaAirWproofModuleProposalsP(cmod0) == nil)) {
		sr := xaAirLScanCmod(cmod0, topFn, nil)
		if alTruthy(xaAirErrP(sr)) {
			panic(alTail(sr))
		} else {
			fnLblMapp := xaAirAddScanDefLbls(sr, fnLblMap0)
			fnSigs := nth(0, alTail(sr))
			dSp := xaAirSplitTopDefs(nth(1, alTail(sr)), topFn, nil, nil)
			defs := alHead(dSp)
			topDefs := alTail(dSp)
			nDefs := xaListLen(defs)
			nworkers := func() any { if (nF0 >= 160) { return 8 }; return 4 }()
			qd := alDiv(nDefs, nworkers)
			rd := alMod(nDefs, nworkers)
			cmodp := xaParPreinternLoop(xaCmodXcmtops(cmod0), xaParPreinternDefuns(xaCmodXcmfunord(cmod0), cmod0))
			cmodw := xaBeA64CmodChunkInit(cmodp, 0)
			id0 := xaCmodXcmid(cmodp)
			svM := xaBeA64ComputeAstSvLbls(defs, fnSigs, fnLblMapp)
			tasks := xaBeA64SplitFusedChunksLoop(
				defs,
				0,
				nworkers,
				qd,
				rd,
				id0,
				cmodw,
				fnSigs,
				fnLblMapp,
				topFn,
				prof,
				svM,
				nil,
			)
			resVec := pmapVec(xaBeA64ParFusedChunk, tasks)
			topRes := func() any {
				if (topDefs == nil) {
					return nil
				} else {
					return xaBeA64ParFusedChunk(
						[]any{
							nworkers,
							(id0 + ((nworkers + 1) * 10000000)),
							((nworkers + 1) * 1000000),
							topDefs,
							cmodw,
							fnSigs,
							fnLblMapp,
							topFn,
							prof,
							svM,
						},
					)
				}
			}()
			newId := (id0 + ((nworkers + 2) * 10000000))
			mres := xaBeA64ParMergeFusedRes(
				resVec,
				0,
				nworkers,
				cmodp,
				newId,
				nil,
				nil,
				nil,
				nil,
				xaCmodXcmsyms(cmodp),
				xaCmodXcmsymord(cmodp),
				xaCmodXcmstrs(cmodp),
				xaCmodXcmstrord(cmodp),
				xaCmodXcmbigs(cmodp),
				xaCmodXcmbigord(cmodp),
				xaCmodXcmquos(cmodp),
				xaCmodXcmdata(cmodp),
			)
			mpl0 := func() any { if alTruthy(xaAirErrP(mres)) { return func() any { panic(alTail(mres)) }() }; return alTail(mres) }()
			mpl := xaBeA64MergeTopFused(topRes, mpl0, newId)
			uChunks := nth(0, mpl0)
			topChunks := nth(0, mpl)
			cmod0c := nth(1, mpl)
			uRefs := nth(2, mpl)
			bcloRefs0 := nth(3, mpl)
			usesJitP := nth(4, mpl)
			bcloFlbls := xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, nil)
			cliMainP := xaAirM4bMainExportP(cmod0c)
			erPr := xaBeA64ExtraRootsCompact(cmod0c, uRefs, bcloRefs0, bcloFlbls, usesJitP, cliMainP)
			rtPr := xaBeA64ElfRtPlanExt(
				usesJitP,
				uRefs,
				alTail(erPr),
				alHead(erPr),
				bcloRefs0,
				cmod0c,
				cliMainP,
				xaAirM4bDaemonExportP(cmod0c),
			)
			return xaBeA64FinishElfFromUserOpts(
				uChunks,
				topChunks,
				cmod0c,
				usesJitP,
				bcloRefs0,
				rtPr,
				topFn,
				fnLblMapp,
			)
		}
	} else {
		lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
		hmod0 := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
		hmod := xaObjAddFnAttrMod(hmod0, "tgt-a64")
		modData := xaAirModData(hmod)
		dataMap := xaBeA64BuildDataMapLoop(modData, map[any]any{})
		o0P := alEq(prof, alSym("o0"))
		profReal := func() any { if alTruthy(o0P) { return nil }; return prof }()
		noInl := alOr(o0P, func() any { return ((!(profReal == nil)) || (!(xaCmodTraceFn(cmod0) == nil))) })
		lmod := xaAirOptCompileHmodOpts(o0P, hmod, noInl)
		_verify := func() any { if alTruthy(verifyIr) { return xaAirM4bVerifyUser(lmod) }; return true }()
		lfuncs0 := xaAirModFuncs(lmod)
		fnLblMap := xaAirRegLiftedLamsLoop(lfuncs0, fnLblMap0, 0)
		lamDacc := xaAirEmitLamClosLoop(lfuncs0, fnLblMap, topFn, xaCmodXcmfuns(cmod0), xaCmodXcmdata(cmod0))
		cmod0b := xaBeA64CmodSetData(cmod0, lamDacc)
		cmod0p := xaAirPreinternDataLoop(modData, cmod0b)
		lfuncs := func() any { if (profReal == nil) { return lfuncs0 }; return xaAirAttachProfFidsLoop(lfuncs0, xaCmodXcmfuns(cmod0p), topFn, nil) }()
		fSp := xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0p), nil, nil)
		uNhr := xaBeA64UserNhrFns(alHead(fSp), cmod0p)
		uRes := xaBeA64CompileModPackedParNhr(alHead(fSp), fnLblMap, dataMap, cmod0p, nil, verifyIr, uNhr)
		uPl := func() any { if alTruthy(xaAirErrP(uRes)) { return func() any { panic(alTail(uRes)) }() }; return alTail(uRes) }()
		uChunks := nth(0, uPl)
		cmod0c1 := nth(1, uPl)
		tRes := func() any { if (alTail(fSp) == nil) { return xaAirOk([]any{nil, cmod0c1}) }; return xaBeA64CompileModPackedParNhr(alTail(fSp), fnLblMap, dataMap, cmod0c1, nil, verifyIr, uNhr) }()
		tPl := func() any { if alTruthy(xaAirErrP(tRes)) { return func() any { panic(alTail(tRes)) }() }; return alTail(tRes) }()
		topChunks := nth(0, tPl)
		cmod0c := nth(1, tPl)
		bcloRefs0 := xaAirRtCollectBcloRefs(lmod, cmod0c)
		refs := xaAirRtShakeScanModFns(xaAirModFuncs(lmod), nil)
		usesJitP := alOr(
			xaAirRtAnyJitFnP(xaAirModFuncs(lmod)),
			func() any {
				return alOr(
					xaAirM4bAnyFullRuntimeRefP(refs),
					func() any {
						return xaAirM4bAnyFullRuntimeRefP(bcloRefs0)
					},
				)
			},
		)
		bcloFlbls := xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, nil)
		cliMainP := xaAirM4bMainExportP(cmod0c)
		erPr := xaBeA64ExtraRootsCompact(cmod0c, refs, bcloRefs0, bcloFlbls, usesJitP, cliMainP)
		rtPr := xaBeA64ElfRtPlanExt(
			usesJitP,
			refs,
			alTail(erPr),
			alHead(erPr),
			bcloRefs0,
			cmod0c,
			cliMainP,
			xaAirM4bDaemonExportP(cmod0c),
		)
		return xaBeA64FinishElfFromUserOpts(
			uChunks,
			topChunks,
			cmod0c,
			usesJitP,
			bcloRefs0,
			rtPr,
			topFn,
			fnLblMap,
		)
	}
}

// Default-option AArch64 AIR ELF64 build (no profiling, contracts, or tracing).
// !caps: (!jit !io !try)
func xaBeA64BuildElfFromAir(forms any, capsStr any, shk any, pure any, o2 any) any {
	return xaBeA64BuildElfFromAirOpts(forms, capsStr, shk, nil, pure, o2, nil, nil)
}

// Compile Alien AST forms to a packed Linux AArch64 ELF64 image with default full-caps, shaken, pure settings.
// !caps: (!jit !io !try)
func xaBeA64CompileElfPacked(forms any) any {
	return xaBeA64BuildElfFromAir(forms, "all", true, true, nil)
}

// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed Linux AArch64 ELF64 binary with the host actor
// stash ops (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
// !caps: (!jit !io !try)
func xaBeA64CompileElfEval(forms any) any {
	tcMode := func() any {
		if alTruthy(xaCliNoTypecheckP()) {
			return true
		} else if alTruthy(xaCliStrictTypesP()) {
			return alSym("strict")
		} else {
			return nil
		}
	}()
	return xaBeA64BuildElfFromCmod(
		xaBeA64CmodWithDotprod(
			xaBeA64CmodWithLse(
				xaAirPrepCmodCore(forms, "all", true, nil, true, nil, nil, nil, true, tcMode, nil, true, nil),
				xaBeA64CliLseP(),
			),
			xaBeA64CliDotprodP(),
		),
		nil,
	)
}

// Read an `.aln` source file, compile it to a standalone Linux AArch64 ELF64 binary, and write it to disk.
// !caps: (!jit !fs !io !try)
func xaBeA64CompileToElfFile(alnPath any, outElfPath any) any {
	src := readFile(alnPath)
	forms := xaStdParseLisp(src)
	packed := xaBeA64BuildElfFromAir(forms, "all", true, true, nil)
	return xaWriteElfRaw(outElfPath, packed)
}

// Build a fast lookup map from host runtime symbol names to absolute 64-bit addresses for JIT linking.
func xaBeA64JitExtTbl(symalist any, tbl any) any {
	if (symalist == nil) {
		return tbl
	} else {
		ent := alHead(symalist)
		return xaBeA64JitExtTbl(alTail(symalist), alPut(tbl, alHead(ent), alTail(ent)))
	}
}

// Look up an external host runtime symbol address in `ext-tbl`, erroring if unresolved.
func xaBeA64JitLookupExt(sym any, extTbl any) any {
	hit := alGet(extTbl, sym)
	if (hit == nil) {
		panic(alCat("Unknown AArch64 JIT symbol: ", alStr(sym)))
	} else {
		return hit
	}
}

// Emit a fixed `movz`/`movk` sequence materializing a 48/64-bit absolute host address into `rd`.
func xaBeA64JitEmitMov64Onto(rd any, addr any, acc any) any {
	w0 := (addr & 65535)
	w1 := (alShr(addr, 16) & 65535)
	w2 := (alShr(addr, 32) & 65535)
	w3 := (alShr(addr, 48) & 65535)
	a1 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("movz"), rd, w0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("movk"), rd, w1, 1}, __th_2)
		return alCons([]any{alSym("movk"), rd, w2, 2}, __th_3)
	}()
	if (w3 == 0) {
		return a1
	} else {
		return alCons([]any{alSym("movk"), rd, w3, 3}, a1)
	}
}

// Deduplicate and append a `movz/movk x16, #addr; br x16` trampoline veneer for out-of-range JIT calls/branches.
func xaBeA64JitAddVeneer(sym any, extTbl any, nextId any, venMap any, venRev any) any {
	hit := alGet(venMap, sym)
	if (!(hit == nil)) {
		return []any{hit, nextId, venMap, venRev}
	} else {
		addr := xaBeA64JitLookupExt(sym, extTbl)
		vlbl := alCat(".Ljit_ven_", alStr(nextId))
		vforms := xaBeA64JitEmitMov64Onto(16, addr, []any{[]any{alSym("lbl"), vlbl}})
		vforms2 := alCons([]any{alSym("br"), 16}, vforms)
		return []any{vlbl, alWrap((nextId + 1)), alPut(venMap, sym, vlbl), xaAppendFast(vforms2, venRev)}
	}
}

// Rewrite external branches in JIT code to target local veneers and external `adr-lbl` to absolute 64-bit loads.
func xaBeA64JitRewriteCode(forms any, localLbls any, extTbl any, nextId any, venMap any, venRev any, acc any) any {
	if (forms == nil) {
		return xaAppendFast(reverse(acc), reverse(venRev))
	} else {
		ins := alHead(forms)
		op := alHead(ins)
		if ((alEq(op, alSym("bl")) || alEq(op, alSym("b"))) && (!(alHas(localLbls, nth(1, ins))))) {
			vr := xaBeA64JitAddVeneer(nth(1, ins), extTbl, nextId, venMap, venRev)
			return xaBeA64JitRewriteCode(
				alTail(forms),
				localLbls,
				extTbl,
				nth(1, vr),
				nth(2, vr),
				nth(3, vr),
				alCons([]any{op, nth(0, vr)}, acc),
			)
		} else if ((alEq(op, alSym("bcond")) ||
				alEq(op, alSym("bcond-far")) ||
				alEq(op, alSym("cbz")) ||
				alEq(op, alSym("cbnz")) ||
				alEq(op, alSym("cbz-far")) ||
				alEq(op, alSym("cbnz-far"))) &&
			(!(alHas(localLbls, nth(2, ins))))) {
			vr := xaBeA64JitAddVeneer(nth(2, ins), extTbl, nextId, venMap, venRev)
			return xaBeA64JitRewriteCode(
				alTail(forms),
				localLbls,
				extTbl,
				nth(1, vr),
				nth(2, vr),
				nth(3, vr),
				alCons([]any{op, nth(1, ins), nth(0, vr)}, acc),
			)
		} else if ((alEq(op, alSym("tbz")) ||
				alEq(op, alSym("tbnz")) ||
				alEq(op, alSym("tbz-far")) ||
				alEq(op, alSym("tbnz-far"))) &&
			(!(alHas(localLbls, nth(3, ins))))) {
			vr := xaBeA64JitAddVeneer(nth(3, ins), extTbl, nextId, venMap, venRev)
			return xaBeA64JitRewriteCode(
				alTail(forms),
				localLbls,
				extTbl,
				nth(1, vr),
				nth(2, vr),
				nth(3, vr),
				alCons([]any{op, nth(1, ins), nth(2, ins), nth(0, vr)}, acc),
			)
		} else if (alEq(op, alSym("adr-lbl")) && (!(alHas(localLbls, nth(2, ins))))) {
			addr := xaBeA64JitLookupExt(nth(2, ins), extTbl)
			acc1 := xaBeA64JitEmitMov64Onto(nth(1, ins), addr, acc)
			return xaBeA64JitRewriteCode(alTail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1)
		} else if (alEq(op, alSym("adr-lbl-add")) && (!(alHas(localLbls, nth(2, ins))))) {
			addr := (xaBeA64JitLookupExt(nth(2, ins), extTbl) + nth(3, ins))
			acc1 := xaBeA64JitEmitMov64Onto(nth(1, ins), addr, acc)
			return xaBeA64JitRewriteCode(alTail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1)
		} else if (alEq(op, alSym("adr-ldr-x")) && (!(alHas(localLbls, nth(2, ins))))) {
			rt := nth(1, ins)
			addr := xaBeA64JitLookupExt(nth(2, ins), extTbl)
			acc1 := alCons([]any{alSym("ldr-x"), rt, rt, 0}, xaBeA64JitEmitMov64Onto(rt, addr, acc))
			return xaBeA64JitRewriteCode(alTail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1)
		} else if (alEq(op, alSym("adr-str-x")) && (!(alHas(localLbls, nth(3, ins))))) {
			rt := nth(1, ins)
			rd := nth(2, ins)
			addr := xaBeA64JitLookupExt(nth(3, ins), extTbl)
			acc1 := alCons([]any{alSym("str-x"), rt, rd, 0}, xaBeA64JitEmitMov64Onto(rd, addr, acc))
			return xaBeA64JitRewriteCode(alTail(forms), localLbls, extTbl, nextId, venMap, venRev, acc1)
		} else {
			return xaBeA64JitRewriteCode(
				alTail(forms),
				localLbls,
				extTbl,
				nextId,
				venMap,
				venRev,
				alCons(ins, acc),
			)
		}
	}
}

// Resolve external `addr`/`u64-lbl` relocations in JIT data forms to absolute `u64` host addresses.
func xaBeA64JitRewriteData(forms any, localLbls any, extTbl any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		form := alHead(forms)
		op := alHead(form)
		if ((alEq(op, alSym("addr")) || alEq(op, alSym("u64-lbl"))) && (!(alHas(localLbls, nth(1, form))))) {
			addr := xaBeA64JitLookupExt(nth(1, form), extTbl)
			addend := func() any { if (xaListLen(form) >= 3) { return nth(2, form) }; return 0 }()
			return xaBeA64JitRewriteData(
				alTail(forms),
				localLbls,
				extTbl,
				alCons([]any{alSym("u64"), (addr + addend)}, acc),
			)
		} else {
			return xaBeA64JitRewriteData(alTail(forms), localLbls, extTbl, alCons(form, acc))
		}
	}
}

// Assemble and relocate AArch64 code and data into an in-process W^X JIT image at `jitvbase`
// (64KiB-aligned RX code + RW data, returning entry/export/global addresses and packed bytes).
func xaBeA64EmitJit(codeForms any, dataForms any, extTbl any, jitvbase any) any {
	localLbls := xaBeA64CollectLblsInto(dataForms, xaBeA64CollectLblsInto(codeForms, map[any]any{}))
	codeForms2 := xaBeA64JitRewriteCode(codeForms, localLbls, extTbl, 0, map[any]any{}, nil, nil)
	dataForms2 := xaBeA64JitRewriteData(dataForms, localLbls, extTbl, nil)
	cinfo := xaBeA64LayoutCodeFixpoint(codeForms2, 0, jitvbase)
	codeend := nth(0, cinfo)
	tbl1 := nth(1, cinfo)
	wcode := nth(2, cinfo)
	dataoff := xaBeA64AlignUp(codeend, 65536)
	datavaddr := (jitvbase + dataoff)
	dlay := xaBeA64LayoutLoop(dataForms2, 0, datavaddr, nil, tbl1)
	datasz := alHead(dlay)
	tbl2 := alTail(dlay)
	initaddr := xaBeA64LookupLbl("xa_init_program", tbl2, true)
	expaddr := xaBeA64LookupLbl("xa_exports_table", tbl2, nil)
	gsaddr := xaBeA64LookupLbl("xa_user_globals_start", tbl2, nil)
	geaddr := xaBeA64LookupLbl("xa_user_globals_end", tbl2, nil)
	r1 := xaBeA64EncodeLoop(wcode, 0, jitvbase, tbl2, nil)
	padlen := (dataoff - codeend)
	r2 := xaPushZerosRaw(padlen, r1)
	r3 := xaBeA64EncodeLoopEx(dataForms2, 0, datavaddr, tbl2, nil, r2)
	chunks := reverse(r3)
	totbytes := (dataoff + datasz)
	return []any{totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks}
}

// `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
// and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
func xaBeA64DataQuote(kind any, lbl any, payload any, cm any) any {
	if (alEqual(kind, "vec") ||
		(alEqual(kind, "f64") && f64p(payload) && (xaBeA64FloatSpecialBits(alStr(payload)) == nil))) {
		hit := xaCmodQuoteLblGet(lbl, payload, cm)
		if (hit == nil) {
			return xaCmodAddQuoteLbl(lbl, payload, xaBeA64NormQval(payload), cm)
		} else {
			return alCons(hit, cm)
		}
	} else {
		return xaCmodAddQuote(xaBeA64NormQval(payload), cm)
	}
}

// Lower a prepared `cmod` through AIR to AArch64 IR and emit a relocated in-process W^X JIT image.
func xaBeA64CompileJitFromCmod(cmod0 any, symalist any, jitvbase any) any {
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"jit", true, nil})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	modData := xaAirModData(hmod)
	dataMap := xaBeA64BuildDataMapLoop(modData, map[any]any{})
	sb := xaCmodSandboxP(cmod0)
	lmod := func() any { if alTruthy(sb) { return xaAirOptVerifyHmod(true, hmod) }; return xaAirOptCompileHmod(nil, hmod) }()
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
	lamDacc := xaAirEmitLamClosLoop(lfuncs, fnLblMap, topFn, xaCmodXcmfuns(cmod0), xaCmodXcmdata(cmod0))
	cmod0b := xaBeA64CmodSetData(cmod0, lamDacc)
	fSp := xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), nil, nil)
	uRes := func() any { if alTruthy(sb) { return xaBeA64CompileModLoopOpts(alHead(fSp), fnLblMap, dataMap, cmod0b, nil, true, nil) }; return xaBeA64CompileModPar(alHead(fSp), fnLblMap, dataMap, cmod0b, nil, nil) }()
	uPl := func() any { if alTruthy(xaAirErrP(uRes)) { return func() any { panic(alTail(uRes)) }() }; return alTail(uRes) }()
	uIrs := nth(0, uPl)
	cmod0c1 := xaBeA64CmodResetCode(nth(1, uPl))
	tRes := func() any {
		if (alTail(fSp) == nil) {
			return xaAirOk([]any{nil, cmod0c1})
		} else if alTruthy(sb) {
			return xaBeA64CompileModLoopOpts(alTail(fSp), fnLblMap, dataMap, cmod0c1, nil, true, nil)
		} else {
			return xaBeA64CompileModPar(alTail(fSp), fnLblMap, dataMap, cmod0c1, nil, nil)
		}
	}()
	tPl := func() any { if alTruthy(xaAirErrP(tRes)) { return func() any { panic(alTail(tRes)) }() }; return alTail(tRes) }()
	topIrs := nth(0, tPl)
	cmod0c := xaBeA64CmodResetCode(nth(1, tPl))
	ipr := xaBeA64InitProgramIrAs("xa_init_program", nil, cmod0c, topFn, fnLblMap)
	modf := alHead(ipr)
	initIr := alTail(ipr)
	codeForms := reverse(xaBeA64FlattenIrs(topIrs, xaRevPrepend(initIr, xaBeA64FlattenIrs(uIrs, nil))))
	udata := xaBeA64X86dataToA64Loop(xaBuildUserData(modf), nil)
	extTbl := xaBeA64JitExtTbl(symalist, map[any]any{})
	return xaBeA64EmitJit(codeForms, udata, extTbl, jitvbase)
}

// Compile raw Alien AST forms (with macro/std expansion and type inference) into an in-process AArch64 JIT image.
// The scan takes the already expanded forms as is, like the x86-64 JIT (no second macro expansion).
// !caps: (!jit !io !try)
func xaBeA64CompileJit(forms any, symalist any, jitvbase any) any {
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
	return xaBeA64CompileJitFromCmod(mod1ty, symalist, jitvbase)
}

// Validate AST depth/purity/capabilities and compile untrusted forms into a fuel-checked AArch64 sandbox JIT image.
// Macros expand once, under the node budget, and the scan takes that output as is (as on x86-64); the defmacro
// expander's scratch unit compiles only the functions its walker and user macros reach (`xa-umac-scratch-shake`) and
// calls shadowed builtins from its generated code by their `__xa_b_` aliases (`xa-umac-shield-forms`).
// !caps: !io
func xaBeA64CompileJitSandbox(forms0 any, symalist any, jitvbase any, caps any) any {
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
	mod0 := xaCmodWithV(
		mod0a,
		alPut(alPut(alTail(alTail(alTail(mod0a))), 20, true), 21, []any{nil, nil, nil, cf}),
	)
	mod1 := xaRstlLowerCmod(xaScanTopLoopPre(pforms, mod0))
	mod1u := xaCheckUniqueMod(xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), true))
	mod1s := func() any { if alTruthy(mscratch) { return xaUmacScratchShake(mod1u, uforms, stdforms) }; return xaShakeMod(mod1u, nil) }()
	mod1c := xaCheckCapsMod(xaCheckFnCapsMod(mod1s, true))
	mod1f := xaInferFixparams(mod1c)
	mod1ty := xaInferTypesMod(mod1f)
	return xaBeA64CompileJitFromCmod(mod1ty, symalist, jitvbase)
}

// Pre-widen conditional branches targeting external symbols to `*-far` and expand fused `adr-*` ops
// so XAO1 only emits standard 26-bit branch and `TEXT_REL_A64_ADR21` relocations.
func xaBeA64XaoWidenExtBcond(forms any, localLbls any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		ins := alHead(forms)
		op := alHead(ins)
		if alEq(op, alSym("adr-lbl-add")) {
			return xaBeA64XaoWidenExtBcond(
				alTail(forms),
				localLbls,
				alCons([]any{alSym("add-i"), nth(1, ins), nth(1, ins), nth(3, ins)}, alCons([]any{alSym("adr-lbl"), nth(1, ins), nth(2, ins)}, acc)),
			)
		} else if alEq(op, alSym("adr-ldr-x")) {
			return xaBeA64XaoWidenExtBcond(
				alTail(forms),
				localLbls,
				alCons([]any{alSym("ldr-x"), nth(1, ins), nth(1, ins), 0}, alCons([]any{alSym("adr-lbl"), nth(1, ins), nth(2, ins)}, acc)),
			)
		} else if alEq(op, alSym("adr-str-x")) {
			return xaBeA64XaoWidenExtBcond(
				alTail(forms),
				localLbls,
				alCons([]any{alSym("str-x"), nth(1, ins), nth(2, ins), 0}, alCons([]any{alSym("adr-lbl"), nth(2, ins), nth(3, ins)}, acc)),
			)
		} else {
			nins := func() any {
				if ((alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) &&
					(!(alHas(localLbls, nth(2, ins))))) {
					return []any{
						func() any {
							__xar_case_k := op
							switch __xar_case_k {
							case alSym("bcond"):
								return alSym("bcond-far")
							case alSym("cbz"):
								return alSym("cbz-far")
							default:
								return alSym("cbnz-far")
							}
						}(),
						nth(1, ins),
						nth(2, ins),
					}
				} else if ((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) && (!(alHas(localLbls, nth(3, ins))))) {
					return []any{
						func() any { if alEq(op, alSym("tbz")) { return alSym("tbz-far") }; return alSym("tbnz-far") }(),
						nth(1, ins),
						nth(2, ins),
						nth(3, ins),
					}
				} else {
					return ins
				}
			}()
			return xaBeA64XaoWidenExtBcond(alTail(forms), localLbls, alCons(nins, acc))
		}
	}
}

// Encode `bcond-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when the target is external.
func xaBeA64EncTextXaoBcondFar(cc any, sym any, pos any, tbl any, chs any, rels any) any {
	if alHas(tbl, sym) {
		ws := xaBeA64BcondFarWords(cc, sym, pos, tbl)
		return []any{alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), chs)), rels}
	} else {
		c := xaBeA64CcCode(cc)
		if (c >= 14) {
			return []any{
				alCons(xaPkU32(3573751839), alCons(xaPkU32(335544320), chs)),
				alCons([]any{"TEXT_REL_A64_JUMP26", pos, sym}, rels),
			}
		} else {
			inv := xaBeA64CcCode(xaBeA64InvertCc(cc))
			w0 := xaBeA64U32((1409286144 | (alWrap(alShl(2, 5)) | inv)))
			return []any{
				alCons(xaPkU32(335544320), alCons(xaPkU32(w0), chs)),
				alCons([]any{"TEXT_REL_A64_JUMP26", (pos + 4), sym}, rels),
			}
		}
	}
}

// Encode `cbz-far`/`cbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
func xaBeA64EncTextXaoCbzFar(isNz any, rt any, sym any, pos any, tbl any, chs any, rels any) any {
	if alHas(tbl, sym) {
		ws := xaBeA64CbzFarWords(isNz, rt, sym, pos, tbl)
		return []any{alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), chs)), rels}
	} else {
		invBase := func() any { if alTruthy(isNz) { return 3019898880 }; return 3036676096 }()
		r := xaBeA64ChkReg31(rt, "cbz rt")
		w0 := xaBeA64U32((invBase | (alWrap(alShl(2, 5)) | r)))
		return []any{
			alCons(xaPkU32(335544320), alCons(xaPkU32(w0), chs)),
			alCons([]any{"TEXT_REL_A64_JUMP26", (pos + 4), sym}, rels),
		}
	}
}

// Encode `tbz-far`/`tbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
func xaBeA64EncTextXaoTbzFar(isNz any, rt any, bit any, sym any, pos any, tbl any, chs any, rels any) any {
	if alHas(tbl, sym) {
		ws := xaBeA64TbzFarWords(isNz, rt, bit, sym, pos, tbl)
		return []any{alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), chs)), rels}
	} else {
		invBase := func() any { if alTruthy(isNz) { return 905969664 }; return 922746880 }()
		b := xaBeA64ChkU(bit, 63, "tbz bit")
		b5 := alShr(b, 5)
		b40 := (b & 31)
		r := xaBeA64ChkReg31(rt, "tbz rt")
		w0 := xaBeA64U32((invBase | (alWrap(alShl(b5, 31)) | (alWrap(alShl(b40, 19)) | (alWrap(alShl(2, 5)) | r)))))
		return []any{
			alCons(xaPkU32(335544320), alCons(xaPkU32(w0), chs)),
			alCons([]any{"TEXT_REL_A64_JUMP26", (pos + 4), sym}, rels),
		}
	}
}

// Encode AArch64 code forms into XAO1 `.text` chunks, collecting string symbol defs and CALL26/JUMP26/ADR21 relocs.
func xaBeA64EncTextXaoLoop(forms any, pos any, tbl any, chs any, defs any, rels any) any {
	if (forms == nil) {
		return []any{pos, reverse(chs), reverse(defs), reverse(rels)}
	} else {
		ins := alHead(forms)
		op := alHead(ins)
		rem := alTail(forms)
		if alEq(op, alSym("lbl")) {
			nm := nth(1, ins)
			return xaBeA64EncTextXaoLoop(
				rem,
				pos,
				tbl,
				chs,
				func() any { if stringp(nm) { return alCons(alCons(nm, pos), defs) }; return defs }(),
				rels,
			)
		} else if (alEq(op, alSym("bl")) && (!(alHas(tbl, nth(1, ins))))) {
			return xaBeA64EncTextXaoLoop(
				rem,
				(pos + 4),
				tbl,
				alCons(xaPkU32(2483027968), chs),
				defs,
				alCons([]any{"TEXT_REL_A64_CALL26", pos, nth(1, ins)}, rels),
			)
		} else if (alEq(op, alSym("b")) && (!(alHas(tbl, nth(1, ins))))) {
			return xaBeA64EncTextXaoLoop(
				rem,
				(pos + 4),
				tbl,
				alCons(xaPkU32(335544320), chs),
				defs,
				alCons([]any{"TEXT_REL_A64_JUMP26", pos, nth(1, ins)}, rels),
			)
		} else if alEq(op, alSym("adr-lbl")) {
			rd := nth(1, ins)
			w0 := xaBeA64U32((2415919104 | xaBeA64ChkReg31(rd, "adrp rd")))
			w1 := xaBeA64Imm12Word(2432696320, rd, rd, 0)
			return xaBeA64EncTextXaoLoop(
				rem,
				(pos + 8),
				tbl,
				alCons(xaPkU32(w1), alCons(xaPkU32(w0), chs)),
				defs,
				alCons([]any{"TEXT_REL_A64_ADR21", pos, nth(2, ins)}, rels),
			)
		} else if alEq(op, alSym("bcond-far")) {
			r := xaBeA64EncTextXaoBcondFar(nth(1, ins), nth(2, ins), pos, tbl, chs, rels)
			return xaBeA64EncTextXaoLoop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
		} else if (alEq(op, alSym("cbz-far")) || alEq(op, alSym("cbnz-far"))) {
			r := xaBeA64EncTextXaoCbzFar(
				alEq(op, alSym("cbnz-far")),
				nth(1, ins),
				nth(2, ins),
				pos,
				tbl,
				chs,
				rels,
			)
			return xaBeA64EncTextXaoLoop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
		} else if (alEq(op, alSym("tbz-far")) || alEq(op, alSym("tbnz-far"))) {
			r := xaBeA64EncTextXaoTbzFar(
				alEq(op, alSym("tbnz-far")),
				nth(1, ins),
				nth(2, ins),
				nth(3, ins),
				pos,
				tbl,
				chs,
				rels,
			)
			return xaBeA64EncTextXaoLoop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
		} else if ((alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) &&
			(!(alHas(tbl, nth(2, ins))))) {
			panic(alCat("AArch64 XAO1 conditional branch to external symbol: ", alStr(nth(2, ins))))
		} else if ((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) && (!(alHas(tbl, nth(3, ins))))) {
			panic(alCat("AArch64 XAO1 tbz/tbnz branch to external symbol: ", alStr(nth(3, ins))))
		} else {
			w := xaBeA64InstWord(ins, pos, tbl)
			return xaBeA64EncTextXaoLoop(rem, (pos + 4), tbl, alCons(xaPkU32(w), chs), defs, rels)
		}
	}
}

// Lay out and encode an AArch64 code stream into raw XAO1 `.text` chunks, symbol defs, and relocations.
func xaBeA64EncTextXaoChs(codeForms any) any {
	localLbls := xaBeA64CollectLblsInto(codeForms, map[any]any{})
	forms0 := xaBeA64XaoWidenExtBcond(codeForms, localLbls, nil)
	cinfo := xaBeA64LayoutCodeFixpoint(forms0, 0, 0)
	tbl := nth(1, cinfo)
	wcode := nth(2, cinfo)
	return xaBeA64EncTextXaoLoop(wcode, 0, tbl, nil, nil, nil)
}

// Encode AArch64 code forms into a hex-string XAO1 `.text` payload for text-based object files.
func xaBeA64EncTextXao(codeForms any) any {
	r := xaBeA64EncTextXaoChs(codeForms)
	return []any{nth(0, r), xaChunksToHexLoop(nth(1, r), nil), nth(2, r), nth(3, r)}
}

// Encode AArch64 code forms into a binary-bytes XAO1 `.text` payload.
func xaBeA64EncTextXaoBin(codeForms any) any {
	r := xaBeA64EncTextXaoChs(codeForms)
	return []any{nth(0, r), xaChunksToBytes(nth(1, r)), nth(2, r), nth(3, r)}
}

// Encode AArch64 data forms into XAO1 `.data` chunks, emitting 64-bit `CDATA_REL64` relocations for symbol addresses.
func xaBeA64EncDataXaoLoop(forms any, pos any, chs any, defs any, rel64s any) any {
	if (forms == nil) {
		return []any{pos, reverse(chs), reverse(defs), reverse(rel64s)}
	} else {
		form := alHead(forms)
		op := alHead(form)
		rem := alTail(forms)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			nm := nth(1, form)
			return xaBeA64EncDataXaoLoop(
				rem,
				pos,
				chs,
				func() any { if stringp(nm) { return alCons(alCons(nm, pos), defs) }; return defs }(),
				rel64s,
			)
		case alSym("align8"), alSym("align16"), alSym("align32"):
			pad := xaBeA64AlignPad(
				pos,
				func() any {
					if alEq(op, alSym("align32")) {
						return 32
					} else if alEq(op, alSym("align16")) {
						return 16
					} else {
						return 8
					}
				}(),
			)
			return xaBeA64EncDataXaoLoop(rem, (pos + pad), xaPushZerosRaw(pad, chs), defs, rel64s)
		case alSym("zeros"):
			cnt := nth(1, form)
			if (cnt > 0) {
				return xaBeA64EncDataXaoLoop(rem, (pos + cnt), xaPushZerosRaw(cnt, chs), defs, rel64s)
			} else {
				return xaBeA64EncDataXaoLoop(rem, pos, chs, defs, rel64s)
			}
		case alSym("bytes"):
			s := nth(1, form)
			return xaBeA64EncDataXaoLoop(rem, (pos + alLen(s)), xaPushAsciiRaw(s, chs), defs, rel64s)
		case alSym("u64"):
			return xaBeA64EncDataXaoLoop(rem, (pos + 8), xaPushU64Raw(nth(1, form), chs), defs, rel64s)
		case alSym("addr"), alSym("u64-lbl"):
			if ((xaListLen(form) >= 3) && (!(alEqual(nth(2, form), 0)))) {
				panic(alCat("AArch64 XAO1 CDATA_REL64 does not support non-zero addend for: ", nth(1, form)))
			} else {
				return xaBeA64EncDataXaoLoop(
					rem,
					(pos + 8),
					xaPushZerosRaw(8, chs),
					defs,
					alCons(alCons(pos, nth(1, form)), rel64s),
				)
			}
		default:
			panic(alCat("Unsupported AArch64 XAO1 data form: ", alStr(op)))
		}
	}
}

// Encode AArch64 data forms into a hex-string XAO1 `.data` payload.
func xaBeA64EncDataXao(dataForms any) any {
	r := xaBeA64EncDataXaoLoop(dataForms, 0, nil, nil, nil)
	return []any{nth(0, r), xaChunksToHexLoop(nth(1, r), nil), nth(2, r), nth(3, r)}
}

// Encode AArch64 data forms into a binary-bytes XAO1 `.data` payload.
func xaBeA64EncDataXaoBin(dataForms any) any {
	r := xaBeA64EncDataXaoLoop(dataForms, 0, nil, nil, nil)
	return []any{nth(0, r), xaChunksToBytes(nth(1, r)), nth(2, r), nth(3, r)}
}

// Save a list of (reg . sp-off) pairs to the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `stp`.
func xaBeA64TrampSaveRegs(wk any, pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else if (pairp(alTail(pairs)) &&
		(alEq(wk, alSym("x")) || alEq(wk, alSym("d"))) &&
		alTruthy(func() any {
			p0 := alHead(pairs)
			p1 := alHead(alTail(pairs))
			o0 := alTail(p0)
			o1 := alTail(p1)
			return ((o1 == alWrap((o0 + 8))) && ((o0 & 7) == 0) && (o0 >= -512) && (o0 <= 504))
		}())) {
		p0 := alHead(pairs)
		p1 := alHead(alTail(pairs))
		op := func() any { if alEq(wk, alSym("x")) { return alSym("stp-off") }; return alSym("stp-d-off") }()
		return xaBeA64TrampSaveRegs(
			wk,
			alTail(alTail(pairs)),
			alCons([]any{op, alHead(p0), alHead(p1), 31, alShr(alTail(p0), 3)}, acc),
		)
	} else {
		p := alHead(pairs)
		return xaBeA64TrampSaveRegs(
			wk,
			alTail(pairs),
			xaBeA64EmitStoreOffOnto(wk, alHead(p), 31, alTail(p), 17, acc),
		)
	}
}

// Restore a list of (reg . sp-off) pairs from the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `ldp`.
func xaBeA64TrampLoadRegs(wk any, pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else if (pairp(alTail(pairs)) &&
		(alEq(wk, alSym("x")) || alEq(wk, alSym("d"))) &&
		alTruthy(func() any {
			p0 := alHead(pairs)
			p1 := alHead(alTail(pairs))
			o0 := alTail(p0)
			o1 := alTail(p1)
			return ((o1 == alWrap((o0 + 8))) &&
				((o0 & 7) == 0) &&
				(o0 >= -512) &&
				(o0 <= 504) &&
				(!(alHead(p0) == alHead(p1))))
		}())) {
		p0 := alHead(pairs)
		p1 := alHead(alTail(pairs))
		op := func() any { if alEq(wk, alSym("x")) { return alSym("ldp-off") }; return alSym("ldp-d-off") }()
		return xaBeA64TrampLoadRegs(
			wk,
			alTail(alTail(pairs)),
			alCons([]any{op, alHead(p0), alHead(p1), 31, alShr(alTail(p0), 3)}, acc),
		)
	} else {
		p := alHead(pairs)
		return xaBeA64TrampLoadRegs(
			wk,
			alTail(pairs),
			xaBeA64EmitLoadOffOnto(wk, alHead(p), 31, alTail(p), 17, acc),
		)
	}
}

// Build (reg . off) pairs for a contiguous range of registers starting at `base-off`.
func xaBeA64TrampRegPairs(rStart any, rEnd any, baseOff any, acc any) any {
	if (rStart > rEnd) {
		return reverse(acc)
	} else {
		return xaBeA64TrampRegPairs(
			alWrap((rStart + 1)),
			rEnd,
			alWrap((baseOff + 8)),
			alCons(alCons(rStart, baseOff), acc),
		)
	}
}

// Emit save of the 15 reentrant TC slots onto `[sp + base + 288..]`, leaving TC+368 (orig_hl) untouched.
func xaBeA64TrampSaveTcLoop(specs any, base any, acc any) any {
	if (specs == nil) {
		return acc
	} else {
		sp := alHead(specs)
		tcOff := nth(0, sp)
		stOff := alWrap((base + nth(1, sp)))
		resetVal := nth(2, sp)
		a1 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, tcOff, 17, acc)
		a2 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 31, stOff, 17, a1)
		a3 := func() any {
			if (resetVal == nil) {
				return a2
			} else {
				a2b := xaBeA64EmitImm64Onto(16, resetVal, a2)
				return xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, tcOff, 17, a2b)
			}
		}()
		return xaBeA64TrampSaveTcLoop(alTail(specs), base, a3)
	}
}

// Restore the 15 saved reentrant TC slots from `[sp + base + 288..]`.
func xaBeA64TrampRestoreTcLoop(specs any, base any, acc any) any {
	if (specs == nil) {
		return acc
	} else {
		sp := alHead(specs)
		tcOff := nth(0, sp)
		stOff := alWrap((base + nth(1, sp)))
		__th_1 := acc
		__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, stOff, 17, __th_1)
		__th_3 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, tcOff, 17, __th_2)
		return xaBeA64TrampRestoreTcLoop(alTail(specs), base, __th_3)
	}
}

// Return the canonical 15-entry reentrant TC save/restore specification (tc-off frame-rel-off reset-or-nil).
// catch-top (208) is saved but never zeroed: the trampoline pushes a barrier record above the outer records instead.
func xaBeA64TrampTcSpecs() any {
	return []any{
		[]any{208, 288, nil},
		[]any{63392, 296, 0},
		[]any{320, 304, 3},
		[]any{504, 312, nil},
		[]any{344, 320, nil},
		[]any{352, 328, nil},
		[]any{360, 336, nil},
		[]any{376, 344, nil},
		[]any{384, 352, nil},
		[]any{392, 360, nil},
		[]any{65496, 368, nil},
		[]any{200, 376, 0},
		[]any{216, 384, nil},
		[]any{224, 392, nil},
		[]any{70064, 400, nil},
	}
}

// Initialize `m` counted GC slots `[x29 - 16 - 8*i]` to tagged nil (7) before any safepoint.
func xaBeA64TrampInitGcSlots(i any, m any, acc any) any {
	if (i >= m) {
		return acc
	} else {
		off := alWrap((-16 - alWrap((i * 8))))
		return xaBeA64TrampInitGcSlots(
			alWrap((i + 1)),
			m,
			xaBeA64EmitStoreOffOnto(alSym("x"), 16, 29, off, 17, acc),
		)
	}
}

// Compute stack-relative source offset for one AArch64 classified sub-slot `(cls . slot)`.
// local
func xaBeA64TrampSubSrcOff(pair any, base any, frameSz any) any {
	if alEqual(alHead(pair), "gpr") {
		return alWrap((base + alWrap((160 + alWrap((alTail(pair) * 8))))))
	} else {
		return alWrap((frameSz + alTail(pair)))
	}
}

// Marshal incoming C arguments (0..16 params, registers + stack slots) into Alien `val`s in counted GC slots.
func xaBeA64TrampMarshalArgsCls(params any, clsList any, base any, frameSz any, acc any) any {
	if ((params == nil) || (clsList == nil)) {
		return acc
	} else {
		p := alHead(params)
		fty := xaBeA64FfiParamTy(p)
		e := alHead(clsList)
		idx := nth(0, e)
		cls := nth(1, e)
		slot := nth(2, e)
		slotOff := alWrap((-16 - alWrap((idx * 8))))
		srcOff := func() any {
			if alEqual(cls, "cbytes") {
				return 0
			} else if alEqual(cls, "gpr") {
				return alWrap((base + alWrap((160 + alWrap((slot * 8))))))
			} else if alEqual(cls, "fpr") {
				return alWrap((base + alWrap((224 + alWrap((slot * 8))))))
			} else {
				return alWrap((frameSz + slot))
			}
		}()
		if alEqual(fty, "i64") {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("bl"), "rt_ffi_i64_to_val"}, __th_2)
			__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_3)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_4)
		} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr") || alTruthy(xaFfiCFnTyP(fty))) {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("bl"), "rt_ffi_u64_to_val"}, __th_2)
			__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_3)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_4)
		} else if alEqual(fty, "i32") {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("sw"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 0, 0, 61, 60}, __th_2)
			__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_3)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_4)
		} else if alEqual(fty, "u32") {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("w"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 0, 0, 61, 60}, __th_2)
			__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_3)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_4)
		} else if alEqual(fty, "bool") {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("b"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("adr-ldr-x"), 16, "rt_val_t"}, __th_2)
			__th_4 := alCons([]any{alSym("movz"), 17, 7, 0}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_4)
			__th_6 := alCons([]any{alSym("csel"), 0, 16, 17, "ne"}, __th_5)
			__th_7 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_6)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_7)
		} else if alEqual(fty, "f64") {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("d"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("bl"), "rt_ffi_box_f64"}, __th_2)
			__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_3)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_4)
		} else if alEqual(fty, "f32") {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("s"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("fcvt-ds"), 0, 0}, __th_2)
			__th_4 := alCons([]any{alSym("bl"), "rt_ffi_box_f64"}, __th_3)
			__th_5 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_4)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_5)
		} else if alEqual(fty, "c-str") {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, srcOff, 17, __th_1)
			__th_3 := alCons([]any{alSym("bl"), "rt_ffi_cstr_to_val"}, __th_2)
			__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_3)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_4)
		} else if (alEqual(fty, "c-bytes") || alEqual(fty, "c-mut-bytes")) {
			pOff := xaBeA64TrampSubSrcOff(nth(2, e), base, frameSz)
			lOff := xaBeA64TrampSubSrcOff(nth(3, e), base, frameSz)
			rtFn := func() any { if alEqual(fty, "c-mut-bytes") { return "rt_ffi_cmutbytes_to_val" }; return "rt_ffi_cbytes_to_val" }()
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, pOff, 17, __th_1)
			__th_3 := xaBeA64EmitLoadOffOnto(alSym("x"), 1, 31, lOff, 17, __th_2)
			__th_4 := alCons([]any{alSym("bl"), rtFn}, __th_3)
			__th_5 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 29, slotOff, 17, __th_4)
			return xaBeA64TrampMarshalArgsCls(alTail(params), alTail(clsList), base, frameSz, __th_5)
		} else {
			panic(alCat("xa-be-a64-emit-export-c-tramp: unsupported FFI param type: ", alStr(fty)))
		}
	}
}

// Reload marshaled Alien `val`s from counted GC slots into `x0..x7` (and `[x28 + 512..]` if >8 args).
func xaBeA64TrampLoadAlienArgs(i any, m any, acc any) any {
	if (i >= m) {
		if (m > 8) {
			a1 := xaBeA64EmitImm64Onto(16, alWrap((m - 8)), acc)
			return xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 200, 17, a1)
		} else {
			return acc
		}
	} else {
		slotOff := alWrap((-16 - alWrap((i * 8))))
		if (i < 8) {
			return xaBeA64TrampLoadAlienArgs(
				alWrap((i + 1)),
				m,
				xaBeA64EmitLoadOffOnto(alSym("x"), i, 29, slotOff, 17, acc),
			)
		} else {
			exOff := alWrap((512 + alWrap((alWrap((i - 8)) * 8))))
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 29, slotOff, 17, __th_1)
			__th_3 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, exOff, 17, __th_2)
			return xaBeA64TrampLoadAlienArgs(alWrap((i + 1)), m, __th_3)
		}
	}
}

// Marshal an Alien return `val` in `x0` to C ABI (`x0`, `d0`, `s0`, or void) and save across cleanup.
func xaBeA64TrampMarshalRet(retTy any, retOff any, acc any) any {
	if alEqual(retTy, "void") {
		return acc
	} else if alEqual(retTy, "i64") {
		return xaBeA64EmitStoreOffOnto(
			alSym("x"),
			0,
			31,
			retOff,
			17,
			alCons([]any{alSym("bl"), "rt_ffi_val_to_i64"}, acc),
		)
	} else if (alEqual(retTy, "u64") || alEqual(retTy, "c-ptr")) {
		return xaBeA64EmitStoreOffOnto(
			alSym("x"),
			0,
			31,
			retOff,
			17,
			alCons([]any{alSym("bl"), "rt_ffi_val_to_u64"}, acc),
		)
	} else if alEqual(retTy, "i32") {
		return xaBeA64EmitStoreOffOnto(
			alSym("x"),
			0,
			31,
			retOff,
			17,
			alCons([]any{alSym("bl"), "rt_ffi_val_to_i32"}, acc),
		)
	} else if alEqual(retTy, "u32") {
		return xaBeA64EmitStoreOffOnto(
			alSym("x"),
			0,
			31,
			retOff,
			17,
			alCons([]any{alSym("bl"), "rt_ffi_val_to_u32"}, acc),
		)
	} else if alEqual(retTy, "bool") {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("cmp-i"), 0, 7}, __th_1)
		__th_3 := alCons([]any{alSym("cset"), 0, "ne"}, __th_2)
		return xaBeA64EmitStoreOffOnto(alSym("x"), 0, 31, retOff, 17, __th_3)
	} else if alEqual(retTy, "f64") {
		return xaBeA64EmitStoreOffOnto(
			alSym("d"),
			0,
			31,
			retOff,
			17,
			alCons([]any{alSym("bl"), "rt_ffi_val_to_f64"}, acc),
		)
	} else if alEqual(retTy, "f32") {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("bl"), "rt_ffi_val_to_f64"}, __th_1)
		__th_3 := alCons([]any{alSym("fcvt-sd"), 0, 0}, __th_2)
		return xaBeA64EmitStoreOffOnto(alSym("s"), 0, 31, retOff, 17, __th_3)
	} else {
		panic(alCat("xa-be-a64-emit-export-c-tramp: unsupported FFI return type: ", alStr(retTy)))
	}
}

// Emit the C-ABI error return sentinel in `x0` (or `d0` for `f32`/`f64`); `on-err=0` keeps `movz x0, #0` byte-identical.
func xaBeA64TrampErrRet(retTy any, onErr any, acc any) any {
	if alEqual(retTy, "void") {
		return acc
	} else if (alEqual(retTy, "f64") || alEqual(retTy, "f32")) {
		return alCons([]any{alSym("fmov-dx"), 0, 31}, acc)
	} else if ((onErr == nil) || alEqual(onErr, 0)) {
		return alCons([]any{alSym("movz"), 0, 0, 0}, acc)
	} else {
		return xaBeA64EmitImm64Onto(0, onErr, acc)
	}
}

// Emit zero/0.0 error sentinel in C ABI return register (`x0` or `d0`).
func xaBeA64TrampZeroRet(retTy any, acc any) any {
	return xaBeA64TrampErrRet(retTy, 0, acc)
}

// Standalone TC acquisition onto acc: x0 = rt_sa_main_tc only when sp lies inside the registered main-thread stack
// [TC[504] - 64 KiB, rt_sa_main_sp_hi), else branch to fail-lbl (never trusts the caller's callee-saved x28).
func xaBeA64TrampSaTcOnto(cSym any, failLbl any, acc any) any {
	okLbl := alCat(".Ltramp_saok_", cSym)
	__th_1 := acc
	__th_2 := alCons([]any{alSym("adr-ldr-x"), 0, "rt_sa_main_tc"}, __th_1)
	__th_3 := alCons([]any{alSym("cbz"), 0, failLbl}, __th_2)
	__th_4 := alCons([]any{alSym("adr-ldr-x"), 17, "rt_sa_main_sp_hi"}, __th_3)
	__th_5 := alCons([]any{alSym("add-i"), 16, 31, 0}, __th_4)
	__th_6 := alCons([]any{alSym("cmp-r"), 16, 17}, __th_5)
	__th_7 := alCons([]any{alSym("bcond"), "hs", failLbl}, __th_6)
	__th_8 := alCons([]any{alSym("ldr-x"), 17, 0, 504}, __th_7)
	__th_9 := alCons([]any{alSym("movz"), 9, 1, 1}, __th_8)
	__th_10 := alCons([]any{alSym("cmp-r"), 17, 9}, __th_9)
	__th_11 := alCons([]any{alSym("bcond"), "lo", okLbl}, __th_10)
	__th_12 := alCons([]any{alSym("sub-r"), 17, 17, 9}, __th_11)
	__th_13 := alCons([]any{alSym("cmp-r"), 16, 17}, __th_12)
	__th_14 := alCons([]any{alSym("bcond"), "lo", failLbl}, __th_13)
	return alCons([]any{alSym("lbl"), okLbl}, __th_14)
}

// Clear the TC's pending error and release-decrement the aggregate only on its 1 -> 0 transition.
// Uses ARMv8.1-A `ldaddal-x` when `lse-p` is set, else baseline ARMv8.0 exclusives.
func xaBeA64TrampClearErrOnto(libP any, lseP any, done any, retry any, acc any) any {
	if (!alTruthy(libP)) {
		return xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 70048, 17, acc)
	} else {
		a0 := func() any {
			__th_1 := acc
			__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 70048, 17, __th_1)
			__th_3 := alCons([]any{alSym("cbz"), 16, done}, __th_2)
			__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 70048, 17, __th_3)
			return alCons([]any{alSym("adr-lbl"), 17, "rt_lib_err_active"}, __th_4)
		}()
		if alTruthy(lseP) {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("movn"), 16, 0, 0}, __th_1)
			__th_3 := alCons([]any{alSym("ldaddal-x"), 16, 31, 17}, __th_2)
			return alCons([]any{alSym("lbl"), done}, __th_3)
		} else {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("lbl"), retry}, __th_1)
			__th_3 := alCons([]any{alSym("ldaxr-x"), 16, 17}, __th_2)
			__th_4 := alCons([]any{alSym("sub-i"), 16, 16, 1}, __th_3)
			__th_5 := alCons([]any{alSym("stlxr-x"), 9, 16, 17}, __th_4)
			__th_6 := alCons([]any{alSym("cbnz"), 9, retry}, __th_5)
			return alCons([]any{alSym("lbl"), done}, __th_6)
		}
	}
}

// Collect bitmasks `(gmask . fmask)` of incoming GPR (`x0..x7`) and FPR (`d0..d7`) register lanes used by `cls-list`.
// local
func xaBeA64TrampLaneMasks(clsList any, gm any, fm any) any {
	if (clsList == nil) {
		return alCons(gm, fm)
	} else {
		e := alHead(clsList)
		cls := nth(1, e)
		if alEqual(cls, "gpr") {
			return xaBeA64TrampLaneMasks(alTail(clsList), (gm | alWrap(alShl(1, nth(2, e)))), fm)
		} else if alEqual(cls, "fpr") {
			return xaBeA64TrampLaneMasks(alTail(clsList), gm, (fm | alWrap(alShl(1, nth(2, e)))))
		} else if alEqual(cls, "cbytes") {
			p0 := nth(2, e)
			p1 := nth(3, e)
			gm1 := func() any { if alEqual(alHead(p0), "gpr") { return (gm | alWrap(alShl(1, alTail(p0)))) }; return gm }()
			gm2 := func() any { if alEqual(alHead(p1), "gpr") { return (gm1 | alWrap(alShl(1, alTail(p1)))) }; return gm1 }()
			return xaBeA64TrampLaneMasks(alTail(clsList), gm2, fm)
		} else {
			return xaBeA64TrampLaneMasks(alTail(clsList), gm, fm)
		}
	}
}

// Expand register bitmask `mask` (bits 0..7) into ascending `(reg . base-off + reg*8)` staging pairs.
// local
func xaBeA64TrampMaskPairs(mask any, r any, baseOff any, acc any) any {
	if (r > 7) {
		return reverse(acc)
	} else {
		return xaBeA64TrampMaskPairs(
			mask,
			alWrap((r + 1)),
			baseOff,
			func() any { if (!((mask & alWrap(alShl(1, r))) == 0)) { return alCons(alCons(r, alWrap((baseOff + alWrap((r * 8))))), acc) }; return acc }(),
		)
	}
}

// Emit AArch64 fast (4-slot, TC[70040]==TC[70072]==TC[70064]==0) vs reentrant (15-slot) TC entry and catch barrier.
// local
func xaBeA64TrampEntryOnto(cSym any, tcSpecs any, base any, reentOff any, libP any, tgtDesc any, lseP any, outP any, acc any) any {
	reentIn := alCat(".Ltramp_rin_", cSym)
	bodyLbl := alCat(".Ltramp_body_", cSym)
	catchF := alCat(".Ltramp_catf_", cSym)
	catchR := alCat(".Ltramp_catr_", cSym)
	cbZero := alCat(".Ltramp_cbz_", cSym)
	cbNj := alCat(".Ltramp_cbn_", cSym)
	cbPush := alCat(".Ltramp_cbp_", cSym)
	aF := func() any {
		__th_1 := acc
		__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 9, 28, 70040, 17, __th_1)
		__th_3 := xaBeA64EmitLoadOffOnto(alSym("x"), 10, 28, 70072, 17, __th_2)
		__th_4 := alCons([]any{alSym("orr-r"), 9, 9, 10}, __th_3)
		__th_5 := xaBeA64EmitLoadOffOnto(alSym("x"), 10, 28, 70064, 17, __th_4)
		__th_6 := alCons([]any{alSym("orr-r"), 9, 9, 10}, __th_5)
		__th_7 := alCons([]any{alSym("cbnz"), 9, reentIn}, __th_6)
		__th_8 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 31, reentOff, 17, __th_7)
		__th_9 := alCons([]any{alSym("movz"), 16, 1, 0}, __th_8)
		__th_10 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 70040, 17, __th_9)
		__th_11 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 320, 17, __th_10)
		__th_12 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 31, alWrap((base + 304)), 17, __th_11)
		__th_13 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 504, 17, __th_12)
		__th_14 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 31, alWrap((base + 312)), 17, __th_13)
		__th_15 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 65496, 17, __th_14)
		__th_16 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 31, alWrap((base + 368)), 17, __th_15)
		__th_17 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 216, 17, __th_16)
		__th_18 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 31, alWrap((base + 384)), 17, __th_17)
		__th_19 := xaBeA64EmitStoreOffOnto(alSym("x"), 29, 28, 344, 17, __th_18)
		__th_20 := alCons([]any{alSym("add-i"), 16, 31, 0}, __th_19)
		__th_21 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 352, 17, __th_20)
		__th_22 := alCons([]any{alSym("adr-lbl"), 16, catchF}, __th_21)
		__th_23 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 360, 17, __th_22)
		__th_24 := alCons([]any{alSym("add-i12"), 10, 28, 2}, __th_23)
		__th_25 := alCons([]any{alSym("add-i"), 10, 10, 512}, __th_24)
		__th_26 := alCons([]any{alSym("str-x"), 31, 10, 0}, __th_25)
		__th_27 := alCons([]any{alSym("str-x"), 29, 10, 8}, __th_26)
		__th_28 := alCons([]any{alSym("add-i"), 16, 31, 0}, __th_27)
		__th_29 := alCons([]any{alSym("str-x"), 16, 10, 16}, __th_28)
		__th_30 := alCons([]any{alSym("adr-lbl"), 16, "rt_bad_ret"}, __th_29)
		__th_31 := alCons([]any{alSym("str-x"), 16, 10, 24}, __th_30)
		__th_32 := alCons([]any{alSym("str-x"), 10, 28, 208}, __th_31)
		__th_33 := alCons([]any{alSym("b"), bodyLbl}, __th_32)
		__th_34 := alCons([]any{alSym("lbl"), reentIn}, __th_33)
		__th_35 := alCons([]any{alSym("movz"), 16, 1, 0}, __th_34)
		__th_36 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 31, reentOff, 17, __th_35)
		__th_37 := xaBeA64TrampSaveTcOpt(tcSpecs, base, outP, __th_36)
		__th_38 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 70040, 17, __th_37)
		__th_39 := alCons([]any{alSym("add-i"), 16, 16, 1}, __th_38)
		return xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 70040, 17, __th_39)
	}()
	__th_1 := aF
	__th_2 := xaBeA64EmitStoreOffOnto(alSym("x"), 29, 28, 344, 17, __th_1)
	__th_3 := alCons([]any{alSym("add-i"), 16, 31, 0}, __th_2)
	__th_4 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 352, 17, __th_3)
	__th_5 := alCons([]any{alSym("adr-lbl"), 16, catchR}, __th_4)
	__th_6 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 360, 17, __th_5)
	__th_7 := alCons([]any{alSym("ldr-x"), 9, 28, 208}, __th_6)
	__th_8 := alCons([]any{alSym("cmp-i"), 9, 0}, __th_7)
	__th_9 := alCons([]any{alSym("bcond"), "eq", cbZero}, __th_8)
	__th_10 := alCons([]any{alSym("add-i"), 10, 9, 32}, __th_9)
	__th_11 := alCons([]any{alSym("add-i12"), 11, 28, 15}, __th_10)
	__th_12 := alCons([]any{alSym("add-i"), 11, 11, 1952}, __th_11)
	__th_13 := alCons([]any{alSym("cmp-r"), 10, 11}, __th_12)
	__th_14 := alCons([]any{alSym("bcond"), "ne", cbNj}, __th_13)
	__th_15 := alCons([]any{alSym("add-i12"), 10, 28, 16}, __th_14)
	__th_16 := alCons([]any{alSym("add-i"), 10, 10, 1088}, __th_15)
	__th_17 := alCons([]any{alSym("b"), cbPush}, __th_16)
	__th_18 := alCons([]any{alSym("lbl"), cbNj}, __th_17)
	__th_19 := alCons([]any{alSym("add-i12"), 11, 28, 17}, __th_18)
	__th_20 := alCons([]any{alSym("cmp-r"), 10, 11}, __th_19)
	__th_21 := alCons([]any{
		func() any { if (alTruthy(libP) && (!alTruthy(xaObjLeafShortCatchP(tgtDesc)))) { return alSym("bcond-far") }; return alSym("bcond") }(),
		"cs",
		"rt_err_catch_depth",
	}, __th_20)
	__th_22 := alCons([]any{alSym("b"), cbPush}, __th_21)
	__th_23 := alCons([]any{alSym("lbl"), cbZero}, __th_22)
	__th_24 := alCons([]any{alSym("add-i12"), 10, 28, 2}, __th_23)
	__th_25 := alCons([]any{alSym("add-i"), 10, 10, 512}, __th_24)
	__th_26 := alCons([]any{alSym("lbl"), cbPush}, __th_25)
	__th_27 := alCons([]any{alSym("str-x"), 9, 10, 0}, __th_26)
	__th_28 := alCons([]any{alSym("str-x"), 29, 10, 8}, __th_27)
	__th_29 := alCons([]any{alSym("add-i"), 16, 31, 0}, __th_28)
	__th_30 := alCons([]any{alSym("str-x"), 16, 10, 16}, __th_29)
	__th_31 := alCons([]any{alSym("adr-lbl"), 16, "rt_bad_ret"}, __th_30)
	__th_32 := alCons([]any{alSym("str-x"), 16, 10, 24}, __th_31)
	__th_33 := alCons([]any{alSym("str-x"), 10, 28, 208}, __th_32)
	__th_34 := alCons([]any{alSym("lbl"), bodyLbl}, __th_33)
	return xaBeA64TrampClearErrOnto(
		libP,
		lseP,
		alCat(".Ltramp_clre_", cSym),
		alCat(".Ltramp_retre_", cSym),
		__th_34,
	)
}

// Emit AArch64 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
// local
func xaBeA64TrampExitOnto(cSym any, tcSpecs any, base any, reentOff any, libP any, lseP any, outP any, acc any) any {
	reentEx := alCat(".Ltramp_rex_", cSym)
	clnF := alCat(".Ltramp_clnf_", cSym)
	clnR := alCat(".Ltramp_clnr_", cSym)
	epiOk := alCat(".Ltramp_epok_", cSym)
	__th_1 := acc
	__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, reentOff, 17, __th_1)
	__th_3 := alCons([]any{alSym("cbnz"), 16, reentEx}, __th_2)
	__th_4 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 70064, 17, __th_3)
	__th_5 := alCons([]any{alSym("cbz"), 16, clnF}, __th_4)
	__th_6 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_5)
	__th_7 := alCons([]any{alSym("bl"), "rt_ffi_cleanup_unwind"}, __th_6)
	__th_8 := alCons([]any{alSym("lbl"), clnF}, __th_7)
	__th_9 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 208, 17, __th_8)
	__th_10 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 200, 17, __th_9)
	__th_11 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 224, 17, __th_10)
	__th_12 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 304)), 17, __th_11)
	__th_13 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 320, 17, __th_12)
	__th_14 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 312)), 17, __th_13)
	__th_15 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 504, 17, __th_14)
	__th_16 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 368)), 17, __th_15)
	__th_17 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 65496, 17, __th_16)
	__th_18 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 384)), 17, __th_17)
	__th_19 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 216, 17, __th_18)
	__th_20 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 70040, 17, __th_19)
	__th_21 := alCons([]any{alSym("b"), epiOk}, __th_20)
	__th_22 := alCons([]any{alSym("lbl"), reentEx}, __th_21)
	__th_23 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, alWrap((base + 400)), 17, __th_22)
	__th_24 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 70064, 17, __th_23)
	__th_25 := alCons([]any{alSym("cmp-r"), 16, 0}, __th_24)
	__th_26 := alCons([]any{alSym("bcond"), "eq", clnR}, __th_25)
	__th_27 := alCons([]any{alSym("bl"), "rt_ffi_cleanup_unwind"}, __th_26)
	__th_28 := alCons([]any{alSym("lbl"), clnR}, __th_27)
	__th_29 := xaBeA64TrampRestTcOpt(tcSpecs, base, outP, __th_28)
	__th_30 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 70040, 17, __th_29)
	__th_31 := alCons([]any{alSym("sub-i"), 16, 16, 1}, __th_30)
	__th_32 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 70040, 17, __th_31)
	__th_33 := alCons([]any{alSym("lbl"), epiOk}, __th_32)
	__th_34 := xaBeA64TrampClearErrOnto(
		libP,
		lseP,
		alCat(".Ltramp_clrx_", cSym),
		alCat(".Ltramp_retrx_", cSym),
		__th_33,
	)
	__th_35 := xaBeA64EmitStoreOffOnto(alSym("x"), 27, 28, 70016, 17, __th_34)
	return xaBeA64EmitStoreOffOnto(alSym("x"), 26, 28, 70024, 17, __th_35)
}

// Emit AArch64 nogc fast and reentrant catch handlers (never restores staged incoming volatile lanes).
// local
func xaBeA64TrampCatchOnto(cSym any, tcSpecs any, base any, retTy any, onErr any, outP any, epiLbl any, acc any) any {
	catchF := alCat(".Ltramp_catf_", cSym)
	catchR := alCat(".Ltramp_catr_", cSym)
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), catchF}, __th_1)
	__th_3 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_2)
	__th_4 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_3)
	__th_5 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_4)
	__th_6 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_5)
	__th_7 := xaBeA64EmitLoadOffOnto(alSym("x"), 29, 28, 344, 17, __th_6)
	__th_8 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 352, 17, __th_7)
	__th_9 := alCons([]any{alSym("add-i"), 31, 16, 0}, __th_8)
	__th_10 := alCons([]any{alSym("bl"), "rt_ffi_set_last_err_val"}, __th_9)
	__th_11 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, alWrap((base + 368)), 17, __th_10)
	__th_12 := alCons([]any{alSym("movz"), 1, 1, 0}, __th_11)
	__th_13 := alCons([]any{alSym("bl"), "rt_arena_unwind_to_depth"}, __th_12)
	__th_14 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_13)
	__th_15 := alCons([]any{alSym("bl"), "rt_ffi_cleanup_unwind"}, __th_14)
	__th_16 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 208, 17, __th_15)
	__th_17 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 63392, 17, __th_16)
	__th_18 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 200, 17, __th_17)
	__th_19 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 224, 17, __th_18)
	__th_20 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 304)), 17, __th_19)
	__th_21 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 320, 17, __th_20)
	__th_22 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 312)), 17, __th_21)
	__th_23 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 504, 17, __th_22)
	__th_24 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 368)), 17, __th_23)
	__th_25 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 65496, 17, __th_24)
	__th_26 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 31, alWrap((base + 384)), 17, __th_25)
	__th_27 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 216, 17, __th_26)
	__th_28 := xaBeA64EmitStoreOffOnto(alSym("x"), 27, 28, 70016, 17, __th_27)
	__th_29 := xaBeA64EmitStoreOffOnto(alSym("x"), 26, 28, 70024, 17, __th_28)
	__th_30 := xaBeA64EmitStoreOffOnto(alSym("x"), 31, 28, 70040, 17, __th_29)
	__th_31 := xaBeA64TrampErrRet(retTy, onErr, __th_30)
	__th_32 := alCons([]any{alSym("b"), epiLbl}, __th_31)
	__th_33 := alCons([]any{alSym("lbl"), catchR}, __th_32)
	__th_34 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_33)
	__th_35 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_34)
	__th_36 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_35)
	__th_37 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_36)
	__th_38 := xaBeA64EmitLoadOffOnto(alSym("x"), 29, 28, 344, 17, __th_37)
	__th_39 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 352, 17, __th_38)
	__th_40 := alCons([]any{alSym("add-i"), 31, 16, 0}, __th_39)
	__th_41 := alCons([]any{alSym("bl"), "rt_ffi_set_last_err_val"}, __th_40)
	__th_42 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, alWrap((base + 368)), 17, __th_41)
	__th_43 := alCons([]any{alSym("movz"), 1, 1, 0}, __th_42)
	__th_44 := alCons([]any{alSym("bl"), "rt_arena_unwind_to_depth"}, __th_43)
	__th_45 := xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, alWrap((base + 400)), 17, __th_44)
	__th_46 := alCons([]any{alSym("bl"), "rt_ffi_cleanup_unwind"}, __th_45)
	__th_47 := xaBeA64TrampRestTcOpt(tcSpecs, base, outP, __th_46)
	__th_48 := alCons([]any{alSym("movz"), 16, 1, 0}, __th_47)
	__th_49 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 70048, 17, __th_48)
	__th_50 := xaBeA64EmitStoreOffOnto(alSym("x"), 27, 28, 70016, 17, __th_49)
	__th_51 := xaBeA64EmitStoreOffOnto(alSym("x"), 26, 28, 70024, 17, __th_50)
	__th_52 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 70040, 17, __th_51)
	__th_53 := alCons([]any{alSym("sub-i"), 16, 16, 1}, __th_52)
	__th_54 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 70040, 17, __th_53)
	__th_55 := xaBeA64TrampErrRet(retTy, onErr, __th_54)
	return alCons([]any{alSym("b"), epiLbl}, __th_55)
}

// Emit an AArch64 C-ABI entry trampoline (shared by export-c and static ffi-callback thunks) for 0..16 params,
// with explicit `lse-p`, `:on-error` sentinel `on-err`, optional outlined TC helpers (`out-p`), classified-lane
// incoming argument staging, 4-slot fast path (TC[70040]==TC[70072]==TC[70064]==0), and inline TC[70064] guards.
func xaBeA64EmitCTrampCoreLseErrOpt(cSym any, alienFn any, params any, retTy any, libP any, tgtDesc any, lseP any, onErr any, outP any) any {
	m := xaListLen(params)
	clsList := xaBeA64ClassifyArgs(params, tgtDesc, 0)
	gcBytes := xaBeA64AlignUp(alWrap((alWrap((m + 3)) * 8)), 16)
	trampFpOff := alWrap((gcBytes - 16))
	base := gcBytes
	frameSz := alWrap((base + 432))
	retOff := alWrap((base + 408))
	reentOff := alWrap((base + 416))
	failLbl := alCat(".Ltramp_fail_", cSym)
	epiLbl := alCat(".Ltramp_epi_", cSym)
	cGprs := xaAppendFast(
		[]any{alCons(29, base), alCons(30, alWrap((base + 8)))},
		xaBeA64TrampRegPairs(19, 28, alWrap((base + 16)), nil),
	)
	cFprs := xaBeA64TrampRegPairs(8, 15, alWrap((base + 96)), nil)
	lmasks := xaBeA64TrampLaneMasks(clsList, 0, 0)
	inGprs := xaBeA64TrampMaskPairs(alHead(lmasks), 0, alWrap((base + 160)), nil)
	inFprs := xaBeA64TrampMaskPairs(alTail(lmasks), 0, alWrap((base + 224)), nil)
	tcSpecs := xaBeA64TrampTcSpecs()
	a0 := []any{[]any{alSym("lbl"), cSym}}
	a1 := xaBeA64EmitAddOffOnto(31, 31, alWrap((0 - frameSz)), 17, a0)
	a2 := xaBeA64TrampSaveRegs(alSym("x"), cGprs, a1)
	a3 := xaBeA64TrampSaveRegs(alSym("d"), cFprs, a2)
	a4 := xaBeA64TrampSaveRegs(alSym("x"), inGprs, a3)
	a5 := xaBeA64TrampSaveRegs(alSym("d"), inFprs, a4)
	a5b := func() any { if alTruthy(libP) { return alCons([]any{alSym("bl"), "rt_lib_attach_tc"}, a5) }; return xaBeA64TrampSaTcOnto(cSym, failLbl, a5) }()
	a6 := func() any {
		__th_1 := a5b
		__th_2 := alCons([]any{alSym("cbz"), 0, failLbl}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 28, 0}, __th_2)
		__th_4 := xaBeA64EmitLoadOffOnto(alSym("x"), 27, 28, 70016, 17, __th_3)
		return xaBeA64EmitLoadOffOnto(alSym("x"), 26, 28, 70024, 17, __th_4)
	}()
	a8 := func() any {
		__th_1 := a6
		__th_2 := xaBeA64EmitAddOffOnto(29, 31, trampFpOff, 17, __th_1)
		__th_3 := alCons([]any{alSym("str-x"), 31, 29, 0}, __th_2)
		__th_4 := xaBeA64EmitImm64Onto(16, m, __th_3)
		__th_5 := alCons([]any{alSym("stur-x"), 16, 29, -8}, __th_4)
		__th_6 := alCons([]any{alSym("movz"), 16, 7, 0}, __th_5)
		__th_7 := xaBeA64TrampInitGcSlots(0, m, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_7)
		__th_9 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_8)
		__th_10 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_9)
		return alCons([]any{alSym("movz"), 22, 7, 0}, __th_10)
	}()
	a9 := xaBeA64TrampEntryOnto(cSym, tcSpecs, base, reentOff, libP, tgtDesc, lseP, outP, a8)
	a10 := func() any {
		__th_1 := a9
		__th_2 := xaBeA64TrampMarshalArgsCls(params, clsList, base, frameSz, __th_1)
		__th_3 := xaBeA64TrampLoadAlienArgs(0, m, __th_2)
		__th_4 := alCons([]any{alSym("bl"), alienFn}, __th_3)
		return xaBeA64TrampMarshalRet(retTy, retOff, __th_4)
	}()
	a11 := xaBeA64TrampExitOnto(cSym, tcSpecs, base, reentOff, libP, lseP, outP, a10)
	a12 := func() any {
		if alEqual(retTy, "void") {
			return a11
		} else if alEqual(retTy, "f64") {
			return xaBeA64EmitLoadOffOnto(alSym("d"), 0, 31, retOff, 17, a11)
		} else if alEqual(retTy, "f32") {
			return xaBeA64EmitLoadOffOnto(alSym("s"), 0, 31, retOff, 17, a11)
		} else {
			return xaBeA64EmitLoadOffOnto(alSym("x"), 0, 31, retOff, 17, a11)
		}
	}()
	a13 := alCons([]any{alSym("b"), epiLbl}, a12)
	a14 := xaBeA64TrampCatchOnto(cSym, tcSpecs, base, retTy, onErr, outP, epiLbl, a13)
	a15 := func() any {
		__th_1 := a14
		__th_2 := alCons([]any{alSym("lbl"), failLbl}, __th_1)
		__th_3 := xaBeA64TrampErrRet(retTy, onErr, __th_2)
		__th_4 := alCons([]any{alSym("lbl"), epiLbl}, __th_3)
		__th_5 := xaBeA64TrampLoadRegs(alSym("d"), cFprs, __th_4)
		__th_6 := xaBeA64TrampLoadRegs(alSym("x"), cGprs, __th_5)
		__th_7 := xaBeA64EmitAddOffOnto(31, 31, frameSz, 17, __th_6)
		return alCons([]any{alSym("ret")}, __th_7)
	}()
	return reverse(a15)
}

// Emit a self-contained AArch64 C-ABI entry trampoline with explicit `lse-p` and `:on-error` sentinel `on-err`.
func xaBeA64EmitCTrampCoreLseErr(cSym any, alienFn any, params any, retTy any, libP any, tgtDesc any, lseP any, onErr any) any {
	return xaBeA64EmitCTrampCoreLseErrOpt(cSym, alienFn, params, retTy, libP, tgtDesc, lseP, onErr, nil)
}

// Emit an AArch64 C-ABI entry trampoline with explicit `lse-p` and default zero error sentinel.
func xaBeA64EmitCTrampCoreLse(cSym any, alienFn any, params any, retTy any, libP any, tgtDesc any, lseP any) any {
	return xaBeA64EmitCTrampCoreLseErr(cSym, alienFn, params, retTy, libP, tgtDesc, lseP, 0)
}

// Qualify AAPCS64 register-only FFI signatures: <= 8 GPR (int/ptr/bool) and <= 8 FPR (`f64`) params,
// returning `i64`/`int`/`bool`/`void`/`f64`.
func xaBeA64LeafSigOk2(params any, retTy any, ng any, nf any) any {
	if (params == nil) {
		return xaBeA64InListP(retTy, []any{"i64", "int", "bool", "void", "f64"})
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return alAnd(
				(nf < 8),
				func() any {
					return xaBeA64LeafSigOk2(alTail(params), retTy, ng, alWrap((nf + 1)))
				},
			)
		} else if (alTruthy(xaBeX64LeafIntFtyP(fty)) || alEqual(fty, "bool")) {
			return alAnd(
				(ng < 8),
				func() any {
					return xaBeA64LeafSigOk2(alTail(params), retTy, alWrap((ng + 1)), nf)
				},
			)
		} else {
			return nil
		}
	}
}

// Qualify AAPCS64 register-only FFI signatures starting from GPR count `n` and 0 FPRs.
func xaBeA64LeafSigOkP(params any, retTy any, n any) any {
	return xaBeA64LeafSigOk2(params, retTy, n, 0)
}

// Share the architecture-independent AIR-L proof with x64: strict val/SSA
// shape, scalar allowlist, unique blocks and a greatest fixpoint for fixnum returns.
func xaBeA64LeafAirOkP(fn any, params any, retTy any) any {
	return alAnd(
		xaBeA64LeafSigOkP(params, retTy, 0),
		func() any {
			return xaBeX64LeafAirOkP(fn, params, retTy)
		},
	)
}

// Record which GPR argument registers the C entry will initialize to tagged fixnums (skipping `f64` params).
func xaBeA64LeafFixRegs(params any, i any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return xaBeA64LeafFixRegs(alTail(params), i, acc)
		} else if alTruthy(xaBeLeafTaggedFtyP(fty)) {
			return xaBeA64LeafFixRegs(alTail(params), alWrap((i + 1)), alCons(i, acc))
		} else {
			return xaBeA64LeafFixRegs(alTail(params), alWrap((i + 1)), acc)
		}
	}
}

// Identify the only removable stack check: the canonical frameless check, at
// entry. A sized guard, or this sequence anywhere else, remains a proof failure.
func xaBeA64LeafStackTail(xs any) any {
	if (alEqual(alHead(xs), []any{alSym("ldr-x"), 16, 28, 504}) &&
		alEqual(nth(1, xs), []any{alSym("cmp-sp"), 31, 16}) &&
		alEqual(nth(2, xs), []any{alSym("bcond"), "ls", "rt_sb_stack_err"})) {
		return alTail(alTail(alTail(xs)))
	} else {
		return xs
	}
}

// Remove only entry tag-check branches on proven fixnum arguments/copies.
// Do not carry facts beyond the straight-line prefix. The MIR walk below
// starts with *no* valid NZCV or scratch values, including any from a removed guard.
func xaBeA64LeafStripHead(xs any, fixr any, acc any) any {
	ins := alHead(xs)
	op := alHead(ins)
	r := nth(1, ins)
	next := nth(1, xs)
	if (alEq(op, alSym("tst-bm")) &&
		alEqual(ins, []any{alSym("tst-bm"), r, 0, 2}) &&
		alTruthy(xaBeA64InListP(r, fixr)) &&
		alEq(alHead(next), alSym("bcond")) &&
		alEqual(nth(1, next), "ne")) {
		return xaBeA64LeafStripHead(alTail(alTail(xs)), fixr, acc)
	} else if alEq(op, alSym("mov-rr")) {
		new_2 := xaBeX64LeafDropReg(r, fixr, nil)
		return xaBeA64LeafStripHead(
			alTail(xs),
			func() any { if alTruthy(xaBeA64InListP(nth(2, ins), fixr)) { return alCons(r, new_2) }; return new_2 }(),
			alCons(ins, acc),
		)
	} else {
		return xaRevPrepend(acc, xs)
	}
}

// Index actual branch targets and reject duplicate label spellings even when
// their underlying IR atoms differ. The removed function entry is never a target.
func xaBeA64LeafLabels(xs any, i any, lm any, spellings any) any {
	if (xs == nil) {
		return lm
	} else if alEq(alHead(alHead(xs)), alSym("lbl")) {
		l := nth(1, alHead(xs))
		s := alStr(l)
		if ((l == nil) || alHas(spellings, s) || (!(alEqual(alHead(xs), []any{alSym("lbl"), l})))) {
			return alSym("fail")
		} else {
			return xaBeA64LeafLabels(alTail(xs), alWrap((i + 1)), alPut(lm, l, i), alPut(spellings, s, true))
		}
	} else {
		return xaBeA64LeafLabels(alTail(xs), alWrap((i + 1)), lm, spellings)
	}
}

// Map A64 condition codes to the NZCV bits they can observe (bits 23..20).
// Treat unsupported conditions as proof failures, not as flag-preserving ops.
func xaBeA64LeafCcMask(cc any) any {
	if (alEqual(cc, "eq") || alEqual(cc, "ne")) {
		return 4194304
	} else if alTruthy(xaBeA64InListP(cc, []any{"cs", "hs", "cc", "lo"})) {
		return 2097152
	} else if (alEqual(cc, "mi") || alEqual(cc, "pl")) {
		return 8388608
	} else if (alEqual(cc, "vs") || alEqual(cc, "vc")) {
		return 1048576
	} else if (alEqual(cc, "hi") || alEqual(cc, "ls")) {
		return 6291456
	} else if (alEqual(cc, "ge") || alEqual(cc, "lt")) {
		return 9437184
	} else if (alEqual(cc, "gt") || alEqual(cc, "le")) {
		return 13631488
	} else {
		return -1
	}
}

// Prove a read uses an initialized x0..x17, or the zero register only in an
// encoding field that cannot denote SP. A64 position 31 is not uniformly XZR.
func xaBeA64LeafReadP(r any, defs any, zrP any) any {
	return alOr(
		alAnd(zrP, func() any { return alEqual(r, 31) }),
		func() any {
			return (numberp(r) && (r >= 0) && (r <= 17) && (!((defs & alWrap(alShl(1, r))) == 0)))
		},
	)
}

// Check the read operands of a whitelist entry, each identified by MIR position.
func xaBeA64LeafReadsP(ins any, positions any, defs any, zrP any) any {
	return alOr(
		(positions == nil),
		func() any {
			return alAnd(
				xaBeA64LeafReadP(nth(alHead(positions), ins), defs, zrP),
				func() any {
					return xaBeA64LeafReadsP(ins, alTail(positions), defs, zrP)
				},
			)
		},
	)
}

// Check one opcode's exact shape and operand positions, and generate its
// definite writes. Reading flags is checked before, never after, defining them.
func xaBeA64LeafTransfer(ins any, defs any, arity any, reads any, zrP any, writeP any, ccPos any, flagsDef any) any {
	dst := nth(1, ins)
	cc := func() any { if alTruthy(ccPos) { return xaBeA64LeafCcMask(nth(ccPos, ins)) }; return 0 }()
	if ((xaListLen(ins) == arity) &&
		((!alTruthy(writeP)) || (numberp(dst) && (dst >= 0) && (dst <= 17))) &&
		(cc >= 0) &&
		((cc & defs) == cc) &&
		alTruthy(xaBeA64LeafReadsP(ins, reads, defs, zrP))) {
		return (defs | alWrap((flagsDef + func() any { if alTruthy(writeP) { return alWrap(alShl(1, dst)) }; return 0 }())))
	} else {
		return alSym("fail")
	}
}

// True when `r` is an AAPCS64 caller-saved volatile FPR (`d0..d7` or `d16..d31`; `d8..d15` are callee-saved).
func xaBeA64LeafFprOkP(r any) any {
	return (numberp(r) && (((r >= 0) && (r <= 7)) || ((r >= 16) && (r <= 31))))
}

// Prove an FPR read uses an initialized volatile `d0..d7` or `d16..d31` (tracked in bits 24..55 of `defs`).
func xaBeA64LeafFreadP(r any, defs any) any {
	return alAnd(
		xaBeA64LeafFprOkP(r),
		func() any {
			return (!((defs & alWrap(alShl(1, alWrap((24 + r))))) == 0))
		},
	)
}

// Tail-recursively check FPR read operands at MIR positions `positions`.
func xaBeA64LeafFreadsP(ins any, positions any, defs any) any {
	if (positions == nil) {
		return true
	} else if alTruthy(xaBeA64LeafFreadP(nth(alHead(positions), ins), defs)) {
		return xaBeA64LeafFreadsP(ins, alTail(positions), defs)
	} else {
		return nil
	}
}

// Check one scalar FP MIR instruction's shape, GPR/FPR reads, condition code, and definite GPR/FPR/NZCV writes.
func xaBeA64LeafFtransfer(ins any, defs any, arity any, greads any, freads any, zrP any, wkind any, ccPos any, flagsDef any) any {
	dst := nth(1, ins)
	cc := func() any { if alTruthy(ccPos) { return xaBeA64LeafCcMask(nth(ccPos, ins)) }; return 0 }()
	wOk := func() any {
		if (wkind == nil) {
			return true
		} else if alEq(wkind, alSym("fpr")) {
			return xaBeA64LeafFprOkP(dst)
		} else {
			return (numberp(dst) && (dst >= 0) && (dst <= 17))
		}
	}()
	wBit := func() any {
		if (wkind == nil) {
			return 0
		} else if alEq(wkind, alSym("fpr")) {
			return alWrap(alShl(1, alWrap((24 + dst))))
		} else {
			return alWrap(alShl(1, dst))
		}
	}()
	if ((xaListLen(ins) == arity) &&
		alTruthy(wOk) &&
		(cc >= 0) &&
		((cc & defs) == cc) &&
		alTruthy(xaBeA64LeafReadsP(ins, greads, defs, zrP)) &&
		alTruthy(xaBeA64LeafFreadsP(ins, freads, defs))) {
		return (defs | alWrap((flagsDef + wBit)))
	} else {
		return alSym("fail")
	}
}

// MIR allowlist, with explicit architectural read/write fields. No framing,
// SP, platform register x18, TC, callee-saved GPR/FPR (`x19..x30`, `d8..d15`),
// memory (except `rt_val_t`), call, indirect control flow, division, or syscall.
func xaBeA64LeafMins(ins any, defs any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("lbl"):
		return defs
	case alSym("nop"), alSym("ret"):
		return xaBeA64LeafTransfer(ins, defs, 1, nil, nil, nil, nil, 0)
	case alSym("b"):
		return xaBeA64LeafTransfer(ins, defs, 2, nil, nil, nil, nil, 0)
	case alSym("bcond"), alSym("bcond-far"):
		return xaBeA64LeafTransfer(ins, defs, 3, nil, nil, nil, 1, 0)
	case alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"):
		return xaBeA64LeafTransfer(ins, defs, 3, []any{1}, nil, nil, nil, 0)
	case alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"):
		return xaBeA64LeafTransfer(ins, defs, 4, []any{1}, nil, nil, nil, 0)
	case alSym("movz"), alSym("movn"):
		return xaBeA64LeafTransfer(ins, defs, 4, nil, nil, true, nil, 0)
	case alSym("movk"):
		return xaBeA64LeafTransfer(ins, defs, 4, []any{1}, nil, true, nil, 0)
	case alSym("mov-rr"), alSym("neg-r"), alSym("mvn-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"):
		return xaBeA64LeafTransfer(ins, defs, 3, []any{2}, nil, true, nil, 0)
	case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("ror-i32"):
		return xaBeA64LeafTransfer(ins, defs, 4, []any{2}, nil, true, nil, 0)
	case alSym("ubfm"), alSym("sbfm"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"):
		return xaBeA64LeafTransfer(ins, defs, 5, []any{2}, nil, true, nil, 0)
	case alSym("add-r"), alSym("sub-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("orn-r"), alSym("eor-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"):
		return xaBeA64LeafTransfer(ins, defs, 4, []any{2, 3}, true, true, nil, 0)
	case alSym("madd"), alSym("msub"):
		return xaBeA64LeafTransfer(ins, defs, 5, []any{2, 3, 4}, true, true, nil, 0)
	case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"):
		return xaBeA64LeafTransfer(ins, defs, 5, []any{2, 3}, true, true, nil, 0)
	case alSym("adds-r"), alSym("subs-r"):
		return xaBeA64LeafTransfer(ins, defs, 4, []any{2, 3}, true, true, nil, 15728640)
	case alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"):
		return xaBeA64LeafTransfer(ins, defs, 4, []any{2}, nil, true, nil, 15728640)
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("tst-bm"), alSym("tst-bm0"):
		return xaBeA64LeafTransfer(
			ins,
			defs,
			func() any { if alTruthy(xaBeA64InListP(alHead(ins), []any{alSym("tst-bm"), alSym("tst-bm0")})) { return 4 }; return 3 }(),
			[]any{1},
			nil,
			nil,
			nil,
			15728640,
		)
	case alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("tst-r"):
		return xaBeA64LeafTransfer(ins, defs, 3, []any{1, 2}, true, nil, nil, 15728640)
	case alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return xaBeA64LeafTransfer(ins, defs, 4, []any{1, 2}, true, nil, nil, 15728640)
	case alSym("ccmp-i"):
		return xaBeA64LeafTransfer(ins, defs, 5, []any{1}, true, nil, 4, 15728640)
	case alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"):
		return xaBeA64LeafTransfer(ins, defs, 5, []any{2, 3}, true, true, 4, 0)
	case alSym("cset"):
		return xaBeA64LeafTransfer(ins, defs, 3, nil, nil, true, 2, 0)
	case alSym("adr-ldr-x"):
		if alEqual(nth(2, ins), "rt_val_t") {
			return xaBeA64LeafTransfer(ins, defs, 3, nil, nil, true, nil, 0)
		} else {
			return alSym("fail")
		}
	case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"):
		return xaBeA64LeafFtransfer(ins, defs, 4, nil, []any{2, 3}, nil, alSym("fpr"), nil, 0)
	case alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmov-dd"):
		return xaBeA64LeafFtransfer(ins, defs, 3, nil, []any{2}, nil, alSym("fpr"), nil, 0)
	case alSym("fmadd-d"), alSym("fmsub-d"):
		return xaBeA64LeafFtransfer(ins, defs, 5, nil, []any{2, 3, 4}, nil, alSym("fpr"), nil, 0)
	case alSym("fmov-dx"), alSym("scvtf-dx"):
		return xaBeA64LeafFtransfer(ins, defs, 3, []any{2}, nil, true, alSym("fpr"), nil, 0)
	case alSym("fmov-xd"):
		return xaBeA64LeafFtransfer(ins, defs, 3, nil, []any{2}, nil, alSym("gpr"), nil, 0)
	case alSym("fcmp-d"):
		return xaBeA64LeafFtransfer(ins, defs, 3, nil, []any{1, 2}, nil, nil, nil, 15728640)
	case alSym("fcsel-d"):
		return xaBeA64LeafFtransfer(ins, defs, 5, nil, []any{2, 3}, nil, alSym("fpr"), 4, 0)
	default:
		return alSym("fail")
	}
}

// Locate the direct branch label; all other instructions fall through or return.
func xaBeA64LeafBranchPos(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("b"):
		return 1
	case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"):
		return 2
	case alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"):
		return 3
	default:
		return nil
	}
}

// Prove reachable instructions and join their definitely initialized GPRs and
// individual NZCV bits by intersection. Flags and scratch cannot come from C,
// a removed check, or only one predecessor. Back edges must satisfy the same
// proof; a branch outside the clone or a reachable falloff fails closed.
func xaBeA64LeafMirOkP(code any, labels any, wl any, seen any, retTy any) any {
	if (wl == nil) {
		return seen
	} else {
		pc := alHead(alHead(wl))
		incoming := alTail(alHead(wl))
		old := alGet(seen, pc)
		defs := func() any { if (old == nil) { return incoming }; return (old & incoming) }()
		if ((pc == nil) || (pc >= alLen(code))) {
			return alSym("fail")
		} else if alEqual(defs, old) {
			return xaBeA64LeafMirOkP(code, labels, alTail(wl), seen, retTy)
		} else {
			ins := alAt(code, pc)
			op := alHead(ins)
			dst := xaBeA64LeafBranchPos(op)
			next := xaBeA64LeafMins(ins, defs)
			target := func() any { if alTruthy(dst) { return alGet(labels, nth(dst, ins)) }; return nil }()
			seen1 := alPut(seen, pc, defs)
			if (alEq(next, alSym("fail")) || (alTruthy(dst) && (target == nil))) {
				return alSym("fail")
			} else if alEq(op, alSym("ret")) {
				if alTruthy(func() any {
					if alEqual(retTy, "void") {
						return true
					} else if alEqual(retTy, "f64") {
						return xaBeA64LeafFreadP(0, defs)
					} else {
						return xaBeA64LeafReadP(0, defs, nil)
					}
				}()) {
					return xaBeA64LeafMirOkP(code, labels, alTail(wl), seen1, retTy)
				} else {
					return alSym("fail")
				}
			} else {
				return xaBeA64LeafMirOkP(
					code,
					labels,
					func() any {
						fall := func() any { if alEq(op, alSym("b")) { return alTail(wl) }; return alCons(alCons(alWrap((pc + 1)), next), alTail(wl)) }()
						if alTruthy(dst) {
							return alCons(alCons(target, next), fall)
						} else {
							return fall
						}
					}(),
					seen1,
					retTy,
				)
			}
		}
	}
}

// Allocate private labels by instruction index, independent of source spelling.
func xaBeA64LeafLabel(pfx any, pc any) any {
	return alCat(pfx, alStr(pc))
}

// Copy only verified instructions. Short local branches are in range by the
// clone size cap; no linker veneers or encoder scratch operands are needed.
func xaBeA64LeafEmit(code any, i any, labels any, seen any, pfx any, retTy any, acc any) any {
	if (i >= alLen(code)) {
		return reverse(acc)
	} else {
		ins := alAt(code, i)
		op := alHead(ins)
		pos := xaBeA64LeafBranchPos(op)
		l := func() any { if alTruthy(pos) { return xaBeA64LeafLabel(pfx, alGet(labels, nth(pos, ins))) }; return nil }()
		a := func() any {
			if (!(alHas(seen, i))) {
				return acc
			} else if alEq(op, alSym("lbl")) {
				return alCons([]any{alSym("lbl"), xaBeA64LeafLabel(pfx, i)}, acc)
			} else if alEq(op, alSym("b")) {
				return alCons([]any{alSym("b"), l}, acc)
			} else if alTruthy(xaBeA64InListP(
				op,
				[]any{
					alSym("bcond"),
					alSym("bcond-far"),
					alSym("cbz"),
					alSym("cbnz"),
					alSym("cbz-far"),
					alSym("cbnz-far"),
				},
			)) {
				return alCons([]any{
					func() any {
						__xar_case_k := op
						switch __xar_case_k {
						case alSym("bcond-far"):
							return alSym("bcond")
						case alSym("cbz-far"):
							return alSym("cbz")
						case alSym("cbnz-far"):
							return alSym("cbnz")
						default:
							return op
						}
					}(),
					nth(1, ins),
					l,
				}, acc)
			} else if (!(pos == nil)) {
				return alCons([]any{
					func() any { if alTruthy(xaBeA64InListP(op, []any{alSym("tbz"), alSym("tbz-far")})) { return alSym("tbz") }; return alSym("tbnz") }(),
					nth(1, ins),
					nth(2, ins),
					l,
				}, acc)
			} else if alEq(op, alSym("ret")) {
				return alCons(ins, func() any {
					if (alEqual(retTy, "i64") || alEqual(retTy, "int")) {
						return alCons([]any{alSym("sbfm"), 0, 0, 3, 63}, acc)
					} else if alEqual(retTy, "bool") {
						return alCons([]any{alSym("cset"), 0, "ne"}, alCons([]any{alSym("cmp-i"), 0, 7}, acc))
					} else {
						return acc
					}
				}())
			} else {
				return alCons(ins, acc)
			}
		}()
		return xaBeA64LeafEmit(code, alWrap((i + 1)), labels, seen, pfx, retTy, a)
	}
}

// Omit only the exact single-value return bookkeeping, which the C ABI cannot
// observe. Its reads and all other TC stores remain forbidden.
func xaBeA64LeafStripMv(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), []any{alSym("str-x"), 31, 28, 224}) {
		return xaBeA64LeafStripMv(alTail(xs), acc)
	} else {
		return xaBeA64LeafStripMv(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Drop zero-byte `-g` DWARF statement/marker labels (`xdbg_*`) before cloning so
// `-g` and non-`-g` builds produce byte-identical leaf clones (any branch to a
// stripped label fails closed in `xa-be-a64-leaf-mir-ok-p`).
func xaBeA64LeafStripDbg(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) &&
		alEq(alHead(alHead(xs)), alSym("lbl")) &&
		stringp(nth(1, alHead(xs))) &&
		alTruthy(xaDwPrefixP(nth(1, alHead(xs)), "xdbg_"))) {
		return xaBeA64LeafStripDbg(alTail(xs), acc)
	} else {
		return xaBeA64LeafStripDbg(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Verify and clone the compiled body with `ngpr` GPR and `nfpr` FPR inputs, or decline cleanly.
func xaBeA64LeafCloneFp(ir any, flbl any, cSym any, fixr any, ngpr any, nfpr any, retTy any) any {
	rest := func() any { if (pairp(ir) && alEqual(alHead(ir), []any{alSym("lbl"), flbl})) { return xaBeA64LeafStripDbg(alTail(ir), nil) }; return alSym("fail") }()
	if ((!(alEq(rest, alSym("fail")))) && (xaListLen(rest) <= 2048)) {
		body := xaBeA64LeafStripHead(xaBeA64LeafStripMv(xaBeA64LeafStackTail(rest), nil), fixr, nil)
		labels := xaBeA64LeafLabels(body, 0, map[any]any{}, alPut(map[any]any{}, alStr(flbl), true))
		code := xaAirListToVec(body)
		initDefs := (alWrap((alWrap(alShl(1, ngpr)) - 1)) | alWrap(alShl(alWrap((alWrap(alShl(1, nfpr)) - 1)), 24)))
		seen := func() any { if alEq(labels, alSym("fail")) { return alSym("fail") }; return xaBeA64LeafMirOkP(code, labels, []any{alCons(0, initDefs)}, map[any]any{}, retTy) }()
		if alEq(seen, alSym("fail")) {
			return nil
		} else {
			return xaBeA64LeafEmit(
				code,
				0,
				labels,
				seen,
				alCat(".Llf_a64_", alStr(alLen(cSym)), "_", cSym, "_"),
				retTy,
				[]any{[]any{alSym("lbl"), alCat(".Lleaf_a64_", cSym)}},
			)
		}
	} else {
		return nil
	}
}

// Verify and clone an integer/bool compiled body (zero FPR inputs) or decline without changing the export.
func xaBeA64LeafClone(ir any, flbl any, cSym any, fixr any, nargs any, retTy any) any {
	return xaBeA64LeafCloneFp(ir, flbl, cSym, fixr, nargs, 0, retTy)
}

// Reject out-of-range integer/pointer args before touching any incoming C
// register (`f64` params stay in `d0..d7` without advancing GPR index `i`).
func xaBeA64LeafCheckArgs(ps any, i any, slow any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(ps))
		if alEqual(fty, "f64") {
			return xaBeA64LeafCheckArgs(alTail(ps), i, slow, acc)
		} else {
			a := func() any {
				if (alEqual(fty, "i64") || alEqual(fty, "int")) {
					return alCons([]any{alSym("bcond"), "ne", slow}, alCons([]any{alSym("cmp-r"), i, 9}, alCons([]any{alSym("sbfm"), 9, i, 0, 60}, acc)))
				} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr") || alEqual(fty, "leaf-ptr56")) {
					return alCons([]any{alSym("cbnz"), 9, slow}, alCons([]any{
						alSym("ubfm"),
						9,
						i,
						func() any { if alEqual(fty, "leaf-ptr56") { return 56 }; return 60 }(),
						63,
					}, acc))
				} else {
					return acc
				}
			}()
			return xaBeA64LeafCheckArgs(alTail(ps), alWrap((i + 1)), slow, a)
		}
	}
}

// Tag the integer/bool scalars after the last possible fallback (`f64` params stay raw in `d0..d7`).
func xaBeA64LeafTagArgs(ps any, i any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(ps))
		if alEqual(fty, "f64") {
			return xaBeA64LeafTagArgs(alTail(ps), i, acc)
		} else {
			a := func() any {
				if alEqual(fty, "bool") {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("adr-ldr-x"), 9, "rt_val_t"}, __th_1)
					__th_3 := alCons([]any{alSym("movz"), 10, 7, 0}, __th_2)
					__th_4 := alCons([]any{alSym("tst-bm"), i, 0, 7}, __th_3)
					return alCons([]any{alSym("csel"), i, 9, 10, "ne"}, __th_4)
				} else if alEqual(fty, "i32") {
					return alCons([]any{alSym("ubfm"), i, i, 61, 60}, alCons([]any{alSym("sbfm"), i, i, 0, 31}, acc))
				} else if alEqual(fty, "u32") {
					return alCons([]any{alSym("ubfm"), i, i, 61, 31}, acc)
				} else if alEqual(fty, "leaf-raw64") {
					return acc
				} else if alEqual(fty, "leaf-rawbool") {
					return alCons([]any{alSym("cset"), i, "ne"}, alCons([]any{alSym("tst-bm"), i, 0, 7}, acc))
				} else {
					return alCons([]any{alSym("ubfm"), i, i, 61, 60}, acc)
				}
			}()
			return xaBeA64LeafTagArgs(alTail(ps), alWrap((i + 1)), a)
		}
	}
}

// Acquire publication of the lifecycle state before observing library globals.
// All fallback branches precede argument changes; the original C ABI frame and
// argument registers are untouched. Use direct page relocations to local data.
func xaBeA64LeafEntry(cSym any, params any, clone any, general any) any {
	return xaBeA64LeafEntryTags(cSym, params, clone, general, nil)
}

// Tag-aware AArch64 leaf entry: representation tags (nil for the int-only paths) pick each argument's check/packing.
func xaBeA64LeafEntryTags(cSym any, params0 any, clone any, general any, tags any) any {
	params := xaBeLeafEntryParams(params0, tags)
	slow := xaBeLeafSlowLbl(cSym)
	guards := func() any {
		__th_1 := []any{[]any{alSym("lbl"), cSym}}
		__th_2 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_init_state"}, __th_1)
		__th_3 := alCons([]any{alSym("ldar-x"), 9, 9}, __th_2)
		__th_4 := alCons([]any{alSym("cmp-i"), 9, 1}, __th_3)
		__th_5 := alCons([]any{alSym("bcond"), "ne", slow}, __th_4)
		__th_6 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_err_active"}, __th_5)
		__th_7 := alCons([]any{alSym("ldar-x"), 9, 9}, __th_6)
		__th_8 := alCons([]any{alSym("cbnz"), 9, slow}, __th_7)
		__th_9 := alCons([]any{alSym("adr-lbl"), 9, "rt_lib_init_errbuf"}, __th_8)
		__th_10 := alCons([]any{alSym("ldar-b"), 9, 9}, __th_9)
		return alCons([]any{alSym("cbnz"), 9, slow}, __th_10)
	}()
	entry := xaBeA64LeafTagArgs(params, 0, xaBeA64LeafCheckArgs(params, 0, slow, guards))
	return xaRevPrepend(
		entry,
		alCons([]any{alSym("lbl"), xaBeLeafFastLbl(cSym)}, xaAppendFast(clone, alCons([]any{alSym("lbl"), slow}, alTail(general)))),
	)
}

// Leading entry label of compiled AArch64 IR list `ir` (skipping any leading alignment directives before `('lbl l)`).
func xaBeA64LeafFirstLbl(ir any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), alSym("lbl")) && stringp(nth(1, alHead(ir)))) {
		return nth(1, alHead(ir))
	} else if (pairp(alHead(ir)) &&
		alTruthy(xaBeX64LeafInP(
			alHead(alHead(ir)),
			[]any{alSym("align"), alSym("align8"), alSym("align16"), alSym("align32"), alSym("p2align")},
		))) {
		return xaBeA64LeafFirstLbl(alTail(ir))
	} else {
		return nil
	}
}

// Pair each AIR function with its emitted AArch64 body, keyed by the backend
// entry label so the C declaration cannot pick a different implementation.
func xaBeA64LeafIndex(funcs any, irs any, idx any) any {
	if ((funcs == nil) || (irs == nil)) {
		return idx
	} else {
		ir := alHead(irs)
		l := xaBeA64LeafFirstLbl(ir)
		return xaBeA64LeafIndex(
			alTail(funcs),
			alTail(irs),
			func() any { if stringp(l) { return alPut(idx, l, func() any { if alHas(idx, l) { return nil }; return alCons(alHead(funcs), ir) }()) }; return idx }(),
		)
	}
}

// Build the verified AArch64 register-only leaf body clone of export d (target label flbl) from idx as
// `(clone . tags)` (tags nil for the int-only path), or nil. Unified clones holding a `(trap "leaf_bail")` decline:
// lowering it needs the explicit internal clone context of the framed Tier-2 codegen (Section 3.5).
func xaBeA64LeafCloneTryTags(d any, flbl any, idx any) any {
	hit := func() any { if (idx == nil) { return nil }; return alGet(idx, flbl) }()
	cSym := xaFfiExpCSym(d)
	ps := xaFfiExpParams(d)
	rt := alStr(xaFfiExpRet(d))
	hasF64 := alOr(alEqual(rt, "f64"), func() any { return xaBeLeafHasF64P(ps) })
	okHdr := alAnd(
		pairp(hit),
		func() any {
			return alAnd(
				xaBeA64LeafSigOkP(ps, rt, 0),
				func() any {
					return alEqual(stringDowncase(alStr(xaAirFnName(alHead(hit)))), stringDowncase(alStr(xaFfiExpAlienFn(d))))
				},
			)
		},
	)
	if (!alTruthy(okHdr)) {
		return nil
	} else if alTruthy(hasF64) {
		u := xaBeLeafUnboxAirTags(alHead(hit), ps, rt)
		cl := func() any { if ((u == nil) || alTruthy(xaBeLeafFnHasBailP(alHead(u)))) { return nil }; return xaBeA64LeafCompileCloneTags(alHead(u), flbl, cSym, ps, alTail(u)) }()
		if (cl == nil) {
			return nil
		} else {
			return alCons(cl, alTail(u))
		}
	} else if alTruthy(xaBeX64LeafAirOkP(alHead(hit), ps, rt)) {
		cl := xaBeA64LeafClone(alTail(hit), flbl, cSym, xaBeA64LeafFixRegs(ps, 0, nil), xaListLen(ps), rt)
		if (cl == nil) {
			return nil
		} else {
			return alCons(cl, nil)
		}
	} else {
		return nil
	}
}

// Legacy clone entry for the shared freestanding trampoline (packs arguments without representation tags).
func xaBeA64LeafCloneTry(d any, flbl any, idx any) any {
	r := xaBeA64LeafCloneTryTags(d, flbl, idx)
	if (pairp(r) && alTruthy(xaBeLeafLegacyTagsP(alTail(r)))) {
		return alHead(r)
	} else {
		return nil
	}
}

// Keep the ordinary trampoline unless both independent proofs pass (target-aware entry for Wave 4A-3).
func xaBeA64LeafTrampTd(d any, flbl any, idx any, general any, td any) any {
	return xaBeA64LeafTramp3TryTd(d, flbl, idx, general, td)
}

// Legacy 4-arg entry defaulting target descriptor to aarch64-linux.
func xaBeA64LeafTramp(d any, flbl any, idx any, general any) any {
	return xaBeA64LeafTrampTd(d, flbl, idx, general, nil)
}

// Common entry shape for MIR mutation cases, with a genuinely dead failure block.
func xaBeA64LeafStIr(mid any) any {
	return xaAppendFast(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("ldr-x"), 16, 28, 504},
			[]any{alSym("cmp-sp"), 31, 16},
			[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
			[]any{alSym("tst-bm"), 0, 0, 2},
			[]any{alSym("bcond"), "ne", 91},
		},
		xaAppendFast(
			mid,
			[]any{
				[]any{alSym("lbl"), 91},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("bl"), "rt_err_i64_val"},
				[]any{alSym("brk"), 0},
			},
		),
	)
}

// Assert a table of expected clone decisions without ever assembling illicit IR.
func xaBeA64LeafStMir(cases any, n any) any {
	if (cases == nil) {
		return n
	} else {
		row := alHead(cases)
		body := nth(2, row)
		ir := func() any { if alEq(alHead(alHead(body)), alSym("lbl")) { return body }; return xaBeA64LeafStIr(body) }()
		out := xaBeA64LeafClone(ir, "f", "test", []any{0}, 2, "i64")
		ok := (!(out == nil))
		if alEqual(ok, nth(1, row)) {
			return xaBeA64LeafStMir(alTail(cases), alWrap((n + 1)))
		} else {
			panic(alCat("A64 leaf MIR selftest: ", alStr(alHead(row)), " got ", alStr(out)))
		}
	}
}

// Parse an AIR-L mutation with the native reader and apply the A64 proof.
func xaBeA64LeafStAir(source any, params any, rt any) any {
	pr := xaAirParseStr(source)
	if alTruthy(xaAirErrP(pr)) {
		panic(alCat("A64 leaf AIR selftest parse failed: ", alStr(alTail(pr))))
	} else {
		return xaBeA64LeafAirOkP(alHead(xaAirModFuncs(alTail(pr))), params, rt)
	}
}

// Exercise invalid ABI reads, frame and memory effects, label collisions, and
// stale NZCV/scratch across branches, as well as the shared AIR fixnum proof.
func xaBeA64LeafSelftest() any {
	nm := xaBeA64LeafStMir(
		[]any{
			[]any{
				alSym("add"),
				true,
				[]any{[]any{alSym("add-i"), 0, 0, 8}, []any{alSym("str-x"), 31, 28, 224}, []any{alSym("ret")}},
			},
			[]any{alSym("ret"), true, []any{[]any{alSym("ret")}}},
			[]any{
				alSym("safe-t-load"),
				true,
				[]any{[]any{alSym("adr-ldr-x"), 0, "rt_val_t"}, []any{alSym("ret")}},
			},
			[]any{
				alSym("wrong-pc-load"),
				nil,
				[]any{[]any{alSym("adr-ldr-x"), 0, "some_data"}, []any{alSym("ret")}},
			},
			[]any{
				alSym("other-t-load"),
				nil,
				[]any{[]any{alSym("adrp-ldr-lbl"), 0, "rt_val_t", 64, 1}, []any{alSym("ret")}},
			},
			[]any{alSym("call"), nil, []any{[]any{alSym("bl"), "rt_f"}, []any{alSym("ret")}}},
			[]any{alSym("blr"), nil, []any{[]any{alSym("blr"), 0}, []any{alSym("ret")}}},
			[]any{alSym("indirect"), nil, []any{[]any{alSym("br"), 0}}},
			[]any{alSym("syscall"), nil, []any{[]any{alSym("svc"), 0}, []any{alSym("ret")}}},
			[]any{alSym("break"), nil, []any{[]any{alSym("brk"), 0}}},
			[]any{alSym("divide"), nil, []any{[]any{alSym("udiv"), 0, 0, 1}, []any{alSym("ret")}}},
			[]any{
				alSym("fp-ok"),
				true,
				[]any{
					[]any{alSym("fmov-dx"), 0, 1},
					[]any{alSym("fadd-d"), 0, 0, 0},
					[]any{alSym("fmov-xd"), 0, 0},
					[]any{alSym("ret")},
				},
			},
			[]any{alSym("fp-callee-save"), nil, []any{[]any{alSym("fmov-dx"), 8, 1}, []any{alSym("ret")}}},
			[]any{alSym("fp-uninit"), nil, []any{[]any{alSym("fadd-d"), 0, 0, 1}, []any{alSym("ret")}}},
			[]any{alSym("fp-mem"), nil, []any{[]any{alSym("ldr-d"), 0, 1, 0}, []any{alSym("ret")}}},
			[]any{alSym("tls"), nil, []any{[]any{alSym("mrs-tpidr"), 0}, []any{alSym("ret")}}},
			[]any{alSym("store"), nil, []any{[]any{alSym("str-x"), 0, 1, 0}, []any{alSym("ret")}}},
			[]any{alSym("load"), nil, []any{[]any{alSym("ldr-x"), 0, 1, 0}, []any{alSym("ret")}}},
			[]any{alSym("atomic"), nil, []any{[]any{alSym("ldar-x"), 0, 1}, []any{alSym("ret")}}},
			[]any{alSym("mv-load"), nil, []any{[]any{alSym("ldr-x"), 0, 28, 224}, []any{alSym("ret")}}},
			[]any{alSym("mv-write"), nil, []any{[]any{alSym("str-x"), 0, 28, 224}, []any{alSym("ret")}}},
			[]any{alSym("callee-save"), nil, []any{[]any{alSym("mov-rr"), 19, 0}, []any{alSym("ret")}}},
			[]any{alSym("callee-read"), nil, []any{[]any{alSym("mov-rr"), 0, 27}, []any{alSym("ret")}}},
			[]any{alSym("tc"), nil, []any{[]any{alSym("mov-rr"), 0, 28}, []any{alSym("ret")}}},
			[]any{alSym("x18"), nil, []any{[]any{alSym("mov-rr"), 0, 18}, []any{alSym("ret")}}},
			[]any{alSym("x18-write"), nil, []any{[]any{alSym("movz"), 18, 0, 0}, []any{alSym("ret")}}},
			[]any{alSym("x29"), nil, []any{[]any{alSym("mov-rr"), 0, 29}, []any{alSym("ret")}}},
			[]any{alSym("x30"), nil, []any{[]any{alSym("mov-rr"), 0, 30}, []any{alSym("ret")}}},
			[]any{alSym("sp-src"), nil, []any{[]any{alSym("add-i"), 0, 31, 0}, []any{alSym("ret")}}},
			[]any{alSym("sp-dst"), nil, []any{[]any{alSym("sub-i"), 31, 0, 0}, []any{alSym("ret")}}},
			[]any{alSym("sp-cmp"), nil, []any{[]any{alSym("cmp-i"), 31, 0}, []any{alSym("ret")}}},
			[]any{
				alSym("zr-select"),
				true,
				[]any{[]any{alSym("cmp-i"), 0, 0}, []any{alSym("csel"), 0, 1, 31, "ne"}, []any{alSym("ret")}},
			},
			[]any{
				alSym("stack-scratch-read"),
				nil,
				[]any{[]any{alSym("mov-rr"), 0, 16}, []any{alSym("ret")}},
			},
			[]any{alSym("ip1-read"), nil, []any{[]any{alSym("mov-rr"), 0, 17}, []any{alSym("ret")}}},
			[]any{
				alSym("ip0-defined"),
				true,
				[]any{
					[]any{alSym("adr-ldr-x"), 16, "rt_val_t"},
					[]any{alSym("mov-rr"), 0, 16},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("ip1-defined"),
				true,
				[]any{[]any{alSym("movz"), 17, 8, 0}, []any{alSym("add-r"), 0, 0, 17}, []any{alSym("ret")}},
			},
			[]any{
				alSym("caller-scratch-read"),
				nil,
				[]any{[]any{alSym("mov-rr"), 0, 9}, []any{alSym("ret")}},
			},
			[]any{
				alSym("partial-write"),
				nil,
				[]any{[]any{alSym("movk"), 2, 12, 0}, []any{alSym("mov-rr"), 0, 2}, []any{alSym("ret")}},
			},
			[]any{
				alSym("scratch-defined"),
				true,
				[]any{
					[]any{alSym("movz"), 9, 12, 0},
					[]any{alSym("movk"), 9, 4, 16},
					[]any{alSym("mov-rr"), 0, 9},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("scratch-join"),
				nil,
				[]any{
					[]any{alSym("cbz"), 0, 10},
					[]any{alSym("movz"), 9, 12, 0},
					[]any{alSym("lbl"), 10},
					[]any{alSym("mov-rr"), 0, 9},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("flags-label"),
				nil,
				[]any{
					[]any{alSym("mov-rr"), 1, 0},
					[]any{alSym("lbl"), 2},
					[]any{alSym("cset"), 0, "eq"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("flags-shift"),
				nil,
				[]any{[]any{alSym("ubfm"), 0, 0, 61, 60}, []any{alSym("cset"), 0, "cs"}, []any{alSym("ret")}},
			},
			[]any{
				alSym("flags-carry"),
				nil,
				[]any{[]any{alSym("add-i"), 1, 0, 8}, []any{alSym("csel"), 0, 0, 1, "cs"}, []any{alSym("ret")}},
			},
			[]any{alSym("flags-nv"), nil, []any{[]any{alSym("cset"), 0, "ge"}, []any{alSym("ret")}}},
			[]any{alSym("flags-v"), nil, []any{[]any{alSym("cset"), 0, "vs"}, []any{alSym("ret")}}},
			[]any{
				alSym("flags-jump"),
				nil,
				[]any{
					[]any{alSym("b"), 2},
					[]any{alSym("lbl"), 2},
					[]any{alSym("csinc"), 0, 0, 1, "le"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("flags-cbz-taken"),
				nil,
				[]any{
					[]any{alSym("cbz"), 0, 2},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 2},
					[]any{alSym("cset"), 0, "hi"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("flags-tbz-fallthrough"),
				nil,
				[]any{
					[]any{alSym("tbz"), 0, 0, 2},
					[]any{alSym("cset"), 0, "ls"},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 2},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("flags-join"),
				nil,
				[]any{
					[]any{alSym("cbnz"), 0, 2},
					[]any{alSym("cmp-i"), 0, 0},
					[]any{alSym("lbl"), 2},
					[]any{alSym("cset"), 0, "ne"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("flags-loop"),
				nil,
				[]any{
					[]any{alSym("nop")},
					[]any{alSym("lbl"), 2},
					[]any{alSym("cset"), 0, "mi"},
					[]any{alSym("cmp-i"), 0, 0},
					[]any{alSym("b"), 2},
				},
			},
			[]any{
				alSym("flags-branch"),
				nil,
				[]any{
					[]any{alSym("bcond"), "ne", 2},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 2},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("flags-ccmp"),
				nil,
				[]any{[]any{alSym("ccmp-i"), 0, 0, 4, "eq"}, []any{alSym("ret")}},
			},
			[]any{
				alSym("flags-new"),
				true,
				[]any{
					[]any{alSym("cmp-i"), 0, 0},
					[]any{alSym("b"), 2},
					[]any{alSym("lbl"), 2},
					[]any{alSym("ccmp-i"), 1, 0, 4, "eq"},
					[]any{alSym("cset"), 0, "vs"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("tst-defines-cv"),
				true,
				[]any{[]any{alSym("tst-bm"), 0, 0, 1}, []any{alSym("cset"), 0, "hs"}, []any{alSym("ret")}},
			},
			[]any{alSym("reach-trap"), nil, []any{[]any{alSym("cbz"), 0, 91}, []any{alSym("ret")}}},
			[]any{alSym("branch-ext"), nil, []any{[]any{alSym("b"), "elsewhere"}}},
			[]any{alSym("branch-entry"), nil, []any{[]any{alSym("b"), "f"}}},
			[]any{alSym("branch-entry-alias"), nil, []any{[]any{alSym("b"), alSym("f")}}},
			[]any{alSym("branch-missing"), nil, []any{[]any{alSym("tbz"), 0, 0, 77}, []any{alSym("ret")}}},
			[]any{
				alSym("branch-local"),
				true,
				[]any{
					[]any{alSym("tbnz-far"), 0, 63, 2},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 2},
					[]any{alSym("neg-r"), 0, 0},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("loop"),
				true,
				[]any{
					[]any{alSym("nop")},
					[]any{alSym("lbl"), "loop"},
					[]any{alSym("sub-i"), 0, 0, 1},
					[]any{alSym("cbnz"), 0, "loop"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("dup-label"),
				nil,
				[]any{[]any{alSym("ret")}, []any{alSym("lbl"), 91}, []any{alSym("ret")}},
			},
			[]any{
				alSym("dup-spelling"),
				nil,
				[]any{[]any{alSym("ret")}, []any{alSym("lbl"), "91"}, []any{alSym("ret")}},
			},
			[]any{
				alSym("dup-entry"),
				nil,
				[]any{[]any{alSym("ret")}, []any{alSym("lbl"), alSym("f")}, []any{alSym("ret")}},
			},
			[]any{alSym("wrong-entry"), nil, []any{[]any{alSym("lbl"), "g"}, []any{alSym("ret")}}},
			[]any{alSym("no-return"), nil, []any{[]any{alSym("lbl"), "f"}, []any{alSym("movz"), 0, 0, 0}}},
			[]any{
				alSym("flag-after-stack"),
				nil,
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("ldr-x"), 16, 28, 504},
					[]any{alSym("cmp-sp"), 31, 16},
					[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
					[]any{alSym("cset"), 0, "eq"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("stack-late"),
				nil,
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("mov-rr"), 0, 1},
					[]any{alSym("ldr-x"), 16, 28, 504},
					[]any{alSym("cmp-sp"), 31, 16},
					[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("tag-copy"),
				true,
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("mov-rr"), 1, 0},
					[]any{alSym("tst-bm"), 1, 0, 2},
					[]any{alSym("bcond"), "ne", 91},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 91},
					[]any{alSym("brk"), 0},
				},
			},
			[]any{
				alSym("tag-killed"),
				nil,
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("mov-rr"), 0, 1},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("bcond"), "ne", 91},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 91},
					[]any{alSym("brk"), 0},
				},
			},
			[]any{
				alSym("tag-late"),
				nil,
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("lbl"), 2},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("bcond"), "ne", 91},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 91},
					[]any{alSym("brk"), 0},
				},
			},
			[]any{
				alSym("tag-other-mask"),
				nil,
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("tst-bm"), 0, 0, 3},
					[]any{alSym("bcond"), "ne", 91},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 91},
					[]any{alSym("brk"), 0},
				},
			},
			[]any{
				alSym("dbg-labels-transparent"),
				true,
				[]any{
					[]any{alSym("lbl"), "f"},
					[]any{alSym("lbl"), "xdbg_f_0"},
					[]any{alSym("ldr-x"), 16, 28, 504},
					[]any{alSym("cmp-sp"), 31, 16},
					[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
					[]any{alSym("lbl"), "xdbg_f_1"},
					[]any{alSym("tst-bm"), 0, 0, 2},
					[]any{alSym("bcond"), "ne", 91},
					[]any{alSym("add-i"), 0, 0, 8},
					[]any{alSym("ret")},
					[]any{alSym("lbl"), 91},
					[]any{alSym("brk"), 0},
				},
			},
			[]any{
				alSym("dbg-branch-fails"),
				nil,
				[]any{[]any{alSym("lbl"), "f"}, []any{alSym("lbl"), "xdbg_f_0"}, []any{alSym("b"), "xdbg_f_0"}},
			},
		},
		0,
	)
	ip := []any{alCons("x", "i64")}
	bp := []any{alCons("x", "bool")}
	ii := []any{alCons("n", "i64"), alCons("a", "i64")}
	ib := []any{alCons("n", "i64"), alCons("a", "bool")}
	id := "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))"
	retnil := "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (h.const nil)) (ret v))))"
	loop := xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n a")
	na := xaBeX64LeafStLoop(
		[]any{
			[]any{"A-id", xaBeA64LeafStAir(id, ip, "i64"), true},
			[]any{"A-bool", xaBeA64LeafStAir(id, bp, "bool"), true},
			[]any{"A-bool-not-fix", xaBeA64LeafStAir(id, bp, "i64"), nil},
			[]any{"A-nil-not-fix", xaBeA64LeafStAir(retnil, ip, "i64"), nil},
			[]any{"A-nil-void", xaBeA64LeafStAir(retnil, ip, "void"), true},
			[]any{"A-loop-fix", xaBeA64LeafStAir(loop, ii, "i64"), true},
			[]any{"A-loop-unproven", xaBeA64LeafStAir(loop, ib, "i64"), nil},
			[]any{
				"A-unboxed",
				xaBeA64LeafStAir(
					"(air-module m (func f ((x i64)) -> (i64) (block entry ((x i64)) (ret x))))",
					ip,
					"i64",
				),
				nil,
			},
			[]any{"A-duplicate-block", xaBeA64LeafAirOkP(xaBeX64LeafStDupBlkFn(), ip, "i64"), nil},
			[]any{"A-duplicate-ssa", xaBeA64LeafAirOkP(xaBeX64LeafStRedefFn(), ip, "i64"), nil},
			[]any{
				"A-eight-parameters",
				xaBeA64LeafSigOkP(
					[]any{
						alHead(ip),
						alHead(ip),
						alHead(ip),
						alHead(ip),
						alHead(ip),
						alHead(ip),
						alHead(ip),
						alHead(ip),
					},
					"i64",
					0,
				),
				true,
			},
			[]any{"A-stack-parameter", xaBeA64LeafSigOkP(ip, "i64", 8), nil},
			[]any{"A-range-checked-return", xaBeA64LeafSigOkP(ip, "u32", 0), nil},
			[]any{"A-f64-parameter", xaBeA64LeafSigOkP([]any{alCons("x", "f64")}, "f64", 0), true},
			[]any{"A-f32-parameter", xaBeA64LeafSigOkP([]any{alCons("x", "f32")}, "void", 0), nil},
		},
		0,
	)
	return alCat("OK ", alStr(alWrap((nm + na))))
}

// Load a 128-bit constant `{lo, hi}` into vector register `vd` using scratch `x9`, `x10`, `v23`.
// local
func xaA64mdLoadQ(acc any, vd any, lo any, hi any) any {
	__th_1 := xaBeA64EmitImm64Onto(9, lo, acc)
	__th_2 := xaBeA64EmitImm64Onto(10, hi, __th_1)
	__th_3 := alCons([]any{alSym("fmov-dx"), vd, 9}, __th_2)
	__th_4 := alCons([]any{alSym("fmov-dx"), 23, 10}, __th_3)
	return alCons([]any{alSym("v-zip1-d"), vd, vd, 23}, __th_4)
}

// Store little-endian 32-bit words `ws` onto `[sp + off]` using scratch `x12`.
// local
func xaA64mdStackU32s(acc any, ws any, off any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaA64mdStackU32s(
			alCons([]any{alSym("str-w"), 12, 31, off}, xaBeA64EmitImm64Onto(12, alHead(ws), acc)),
			alTail(ws),
			(off + 4),
		)
	}
}

// Emit `rt_media_hw_probe(x0=envp) -> x0`: checks `ALIEN_NO_HW_MEDIA=1` and Linux `AT_HWCAP` bits 1 (ASIMD -> 5)
// and 4 (PMULL -> 7); returns 1 when envp is null or disabled.
// local
func xaA64mdProbeIr(lbl any) any {
	a0 := xaA64mdStackU32s(
		alCons([]any{alSym("sub-i"), 31, 31, 32}, []any{[]any{alSym("lbl"), lbl}}),
		[]any{1162431553, 1330536270, 1599555679, 1229210957, 3226945},
		0,
	)
	return reverse(
		func() any {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("mov-rr"), 9, 0}, __th_1)
			__th_3 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_2)
			__th_4 := alCons([]any{alSym("cbz"), 9, ".La_md_ret"}, __th_3)
			__th_5 := alCons([]any{alSym("lbl"), ".La_md_env"}, __th_4)
			__th_6 := alCons([]any{alSym("ldr-x"), 10, 9, 0}, __th_5)
			__th_7 := alCons([]any{alSym("add-i"), 9, 9, 8}, __th_6)
			__th_8 := alCons([]any{alSym("cbz"), 10, ".La_md_aux"}, __th_7)
			__th_9 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_8)
			__th_10 := alCons([]any{alSym("lbl"), ".La_md_cmp"}, __th_9)
			__th_11 := alCons([]any{alSym("ldr-b"), 12, 10, 0}, __th_10)
			__th_12 := alCons([]any{alSym("ldr-rb"), 13, 31, 11, 0}, __th_11)
			__th_13 := alCons([]any{alSym("cmp-r"), 12, 13}, __th_12)
			__th_14 := alCons([]any{alSym("bcond"), "ne", ".La_md_env"}, __th_13)
			__th_15 := alCons([]any{alSym("cbz"), 13, ".La_md_ret"}, __th_14)
			__th_16 := alCons([]any{alSym("add-i"), 10, 10, 1}, __th_15)
			__th_17 := alCons([]any{alSym("add-i"), 11, 11, 1}, __th_16)
			__th_18 := alCons([]any{alSym("cmp-i"), 11, 20}, __th_17)
			__th_19 := alCons([]any{alSym("bcond"), "lo", ".La_md_cmp"}, __th_18)
			__th_20 := alCons([]any{alSym("b"), ".La_md_ret"}, __th_19)
			__th_21 := alCons([]any{alSym("lbl"), ".La_md_aux"}, __th_20)
			__th_22 := alCons([]any{alSym("ldr-x"), 10, 9, 0}, __th_21)
			__th_23 := alCons([]any{alSym("ldr-x"), 11, 9, 8}, __th_22)
			__th_24 := alCons([]any{alSym("add-i"), 9, 9, 16}, __th_23)
			__th_25 := alCons([]any{alSym("cbz"), 10, ".La_md_ret"}, __th_24)
			__th_26 := alCons([]any{alSym("cmp-i"), 10, 16}, __th_25)
			__th_27 := alCons([]any{alSym("bcond"), "ne", ".La_md_aux"}, __th_26)
			__th_28 := alCons([]any{alSym("tbz"), 11, 1, ".La_md_ret"}, __th_27)
			__th_29 := alCons([]any{alSym("movz"), 0, 5, 0}, __th_28)
			__th_30 := alCons([]any{alSym("tbz"), 11, 4, ".La_md_ret"}, __th_29)
			__th_31 := alCons([]any{alSym("movz"), 0, 7, 0}, __th_30)
			__th_32 := alCons([]any{alSym("lbl"), ".La_md_ret"}, __th_31)
			__th_33 := alCons([]any{alSym("add-i"), 31, 31, 32}, __th_32)
			__th_34 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_33)
			return alCons([]any{alSym("ret")}, __th_34)
		}(),
	)
}

// Fold one 128-bit PMULL accumulator `v` by key `kv` (`{k_lo, k_hi}`) and XOR with `[x1 + off]`.
// local
func xaA64mdCrcFoldMem(acc any, v any, kv any, off any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-pmull"), 4, v, kv}, __th_1)
	__th_3 := alCons([]any{alSym("v-pmull2"), 6, v, kv}, __th_2)
	__th_4 := alCons([]any{alSym("ldr-q"), 7, 1, off}, __th_3)
	__th_5 := alCons([]any{alSym("v-eor"), v, 4, 6}, __th_4)
	return alCons([]any{alSym("v-eor"), v, v, 7}, __th_5)
}

// Fold 128-bit accumulator `src` into `dst` using key `kv` (`{rk3, rk4}`).
// local
func xaA64mdCrcFoldReg(acc any, src any, dst any, kv any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-pmull"), 4, src, kv}, __th_1)
	__th_3 := alCons([]any{alSym("v-pmull2"), 7, src, kv}, __th_2)
	__th_4 := alCons([]any{alSym("v-eor"), dst, dst, 4}, __th_3)
	return alCons([]any{alSym("v-eor"), dst, dst, 7}, __th_4)
}

// Emit `rt_crc32_ieee_hw(x0=seed_u32, x1=ptr, x2=len16, x3=mode) -> x0=crc_u32` (len16 >= 16, multiple of 16).
// 4-way 64-byte PMULL/PMULL2 folding (>= 64B) or short 16-byte fold (16..48B) + Barrett reduction for IEEE 0xEDB88320.
// local
func xaA64mdCrc32IeeeIr(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("cmp-i"), 2, 64}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "lo", ".La_crc_short"}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-q"), 0, 1, 0}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-q"), 1, 1, 16}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-q"), 2, 1, 32}, __th_5)
		__th_7 := alCons([]any{alSym("ldr-q"), 3, 1, 48}, __th_6)
		__th_8 := alCons([]any{alSym("mvn-r"), 0, 0}, __th_7)
		__th_9 := alCons([]any{alSym("ubfm"), 0, 0, 0, 31}, __th_8)
		__th_10 := alCons([]any{alSym("fmov-dx"), 4, 0}, __th_9)
		__th_11 := alCons([]any{alSym("v-eor"), 0, 0, 4}, __th_10)
		__th_12 := alCons([]any{alSym("add-i"), 1, 1, 64}, __th_11)
		__th_13 := alCons([]any{alSym("sub-i"), 2, 2, 64}, __th_12)
		__th_14 := alCons([]any{alSym("cmp-i"), 2, 64}, __th_13)
		return alCons([]any{alSym("bcond"), "lo", ".La_crc_f4"}, __th_14)
	}()
	a1 := alCons([]any{alSym("lbl"), ".La_crc_lp64"}, xaA64mdLoadQ(a0, 5, 5708721108, 7631803798))
	a2 := xaA64mdCrcFoldMem(
		xaA64mdCrcFoldMem(xaA64mdCrcFoldMem(xaA64mdCrcFoldMem(a1, 0, 5, 0), 1, 5, 16), 2, 5, 32),
		3,
		5,
		48,
	)
	a3 := xaA64mdLoadQ(
		func() any {
			__th_1 := a2
			__th_2 := alCons([]any{alSym("add-i"), 1, 1, 64}, __th_1)
			__th_3 := alCons([]any{alSym("sub-i"), 2, 2, 64}, __th_2)
			__th_4 := alCons([]any{alSym("cmp-i"), 2, 64}, __th_3)
			__th_5 := alCons([]any{alSym("bcond"), "hs", ".La_crc_lp64"}, __th_4)
			return alCons([]any{alSym("lbl"), ".La_crc_f4"}, __th_5)
		}(),
		6,
		6259578832,
		3433693342,
	)
	a4 := xaA64mdCrcFoldReg(xaA64mdCrcFoldReg(xaA64mdCrcFoldReg(a3, 0, 1, 6), 1, 2, 6), 2, 3, 6)
	a4s := xaA64mdLoadQ(
		func() any {
			__th_1 := a4
			__th_2 := alCons([]any{alSym("b"), ".La_crc_lp16"}, __th_1)
			__th_3 := alCons([]any{alSym("lbl"), ".La_crc_short"}, __th_2)
			__th_4 := alCons([]any{alSym("ldr-q"), 3, 1, 0}, __th_3)
			__th_5 := alCons([]any{alSym("mvn-r"), 0, 0}, __th_4)
			__th_6 := alCons([]any{alSym("ubfm"), 0, 0, 0, 31}, __th_5)
			__th_7 := alCons([]any{alSym("fmov-dx"), 4, 0}, __th_6)
			__th_8 := alCons([]any{alSym("v-eor"), 3, 3, 4}, __th_7)
			__th_9 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_8)
			return alCons([]any{alSym("sub-i"), 2, 2, 16}, __th_9)
		}(),
		6,
		6259578832,
		3433693342,
	)
	a5 := func() any {
		__th_1 := alCons([]any{alSym("lbl"), ".La_crc_lp16"}, a4s)
		__th_2 := alCons([]any{alSym("cmp-i"), 2, 16}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "lo", ".La_crc_red"}, __th_2)
		__th_4 := alCons([]any{alSym("v-pmull"), 4, 3, 6}, __th_3)
		__th_5 := alCons([]any{alSym("v-pmull2"), 7, 3, 6}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-q"), 16, 1, 0}, __th_5)
		__th_7 := alCons([]any{alSym("v-eor"), 3, 4, 7}, __th_6)
		__th_8 := alCons([]any{alSym("v-eor"), 3, 3, 16}, __th_7)
		__th_9 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_8)
		__th_10 := alCons([]any{alSym("sub-i"), 2, 2, 16}, __th_9)
		__th_11 := alCons([]any{alSym("b"), ".La_crc_lp16"}, __th_10)
		__th_12 := alCons([]any{alSym("lbl"), ".La_crc_red"}, __th_11)
		__th_13 := alCons([]any{alSym("v-movi0"), 17}, __th_12)
		__th_14 := alCons([]any{alSym("v-ext"), 4, 3, 17, 8}, __th_13)
		__th_15 := alCons([]any{alSym("v-ext"), 18, 6, 17, 8}, __th_14)
		__th_16 := alCons([]any{alSym("v-pmull"), 3, 3, 18}, __th_15)
		return alCons([]any{alSym("v-eor"), 3, 3, 4}, __th_16)
	}()
	a6 := xaA64mdLoadQ(xaA64mdLoadQ(a5, 5, 5969371428, 0), 19, 4294967295, 0)
	a7 := func() any {
		__th_1 := a6
		__th_2 := alCons([]any{alSym("v-ext"), 4, 3, 17, 4}, __th_1)
		__th_3 := alCons([]any{alSym("v-and"), alSym("b16"), 3, 3, 19}, __th_2)
		__th_4 := alCons([]any{alSym("v-pmull"), 3, 3, 5}, __th_3)
		return alCons([]any{alSym("v-eor"), 3, 3, 4}, __th_4)
	}()
	a8 := xaA64mdLoadQ(xaA64mdLoadQ(a7, 5, 8439010881, 0), 6, 7976584769, 0)
	return reverse(
		func() any {
			__th_1 := a8
			__th_2 := alCons([]any{alSym("v-mov"), 4, 3}, __th_1)
			__th_3 := alCons([]any{alSym("v-and"), alSym("b16"), 3, 3, 19}, __th_2)
			__th_4 := alCons([]any{alSym("v-pmull"), 3, 3, 5}, __th_3)
			__th_5 := alCons([]any{alSym("v-and"), alSym("b16"), 3, 3, 19}, __th_4)
			__th_6 := alCons([]any{alSym("v-pmull"), 3, 3, 6}, __th_5)
			__th_7 := alCons([]any{alSym("v-eor"), 3, 3, 4}, __th_6)
			__th_8 := alCons([]any{alSym("v-umov-d"), 0, 3, 0}, __th_7)
			__th_9 := alCons([]any{alSym("ubfm"), 0, 0, 32, 63}, __th_8)
			__th_10 := alCons([]any{alSym("mvn-r"), 0, 0}, __th_9)
			__th_11 := alCons([]any{alSym("ubfm"), 0, 0, 0, 31}, __th_10)
			__th_12 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_11)
			return alCons([]any{alSym("ret")}, __th_12)
		}(),
	)
}

// Emit `rt_adler32_hw(x0=state_u32, x1=ptr, x2=len16, x3=mode) -> x0=state_u32` (len16 >= 16, multiple of 16).
// Baseline ARMv8.0 NEON 16B/iter loop (caller-saved v0..v7, v16..v23 only; max chunk 128*16 = 2048 B).
// local
func xaA64mdAdler32Ir(lbl any) any {
	a0 := xaA64mdLoadQ([]any{[]any{alSym("lbl"), lbl}}, 4, 71777214294589695, 71777214294589695)
	a1 := xaA64mdLoadQ(a0, 5, 2814801307631632, 562967133683720)
	a2 := xaA64mdLoadQ(a1, 6, 2533322035888143, 281487861940231)
	return reverse(
		func() any {
			__th_1 := a2
			__th_2 := alCons([]any{alSym("ubfm"), 4, 0, 0, 15}, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 5, 0, 16, 31}, __th_2)
			__th_4 := alCons([]any{alSym("movz"), 8, 65521, 0}, __th_3)
			__th_5 := alCons([]any{alSym("lbl"), ".La_adl_out"}, __th_4)
			__th_6 := alCons([]any{alSym("ubfm"), 6, 2, 4, 63}, __th_5)
			__th_7 := alCons([]any{alSym("cmp-i"), 6, 128}, __th_6)
			__th_8 := alCons([]any{alSym("bcond"), "ls", ".La_adl_k"}, __th_7)
			__th_9 := alCons([]any{alSym("movz"), 6, 128, 0}, __th_8)
			__th_10 := alCons([]any{alSym("lbl"), ".La_adl_k"}, __th_9)
			__th_11 := alCons([]any{alSym("movz"), 7, 16, 0}, __th_10)
			__th_12 := alCons([]any{alSym("mul"), 7, 6, 7}, __th_11)
			__th_13 := alCons([]any{alSym("sub-r"), 2, 2, 7}, __th_12)
			__th_14 := alCons([]any{alSym("fmov-dx"), 0, 4}, __th_13)
			__th_15 := alCons([]any{alSym("fmov-dx"), 1, 5}, __th_14)
			__th_16 := alCons([]any{alSym("v-movi0"), 2}, __th_15)
			__th_17 := alCons([]any{alSym("lbl"), ".La_adl_in"}, __th_16)
			__th_18 := alCons([]any{alSym("ldr-q"), 3, 1, 0}, __th_17)
			__th_19 := alCons([]any{alSym("v-add"), alSym("s4"), 2, 2, 0}, __th_18)
			__th_20 := alCons([]any{alSym("v-and"), alSym("b16"), 7, 3, 4}, __th_19)
			__th_21 := alCons([]any{alSym("v-ushr"), alSym("h8"), 16, 3, 8}, __th_20)
			__th_22 := alCons([]any{alSym("v-add"), alSym("h8"), 17, 7, 16}, __th_21)
			__th_23 := alCons([]any{alSym("v-saddlp-s4"), 17, 17}, __th_22)
			__th_24 := alCons([]any{alSym("v-add"), alSym("s4"), 0, 0, 17}, __th_23)
			__th_25 := alCons([]any{alSym("v-mul"), alSym("h8"), 18, 7, 5}, __th_24)
			__th_26 := alCons([]any{alSym("v-mla"), alSym("h8"), 18, 16, 6}, __th_25)
			__th_27 := alCons([]any{alSym("v-saddlp-s4"), 18, 18}, __th_26)
			__th_28 := alCons([]any{alSym("v-add"), alSym("s4"), 1, 1, 18}, __th_27)
			__th_29 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_28)
			__th_30 := alCons([]any{alSym("sub-i"), 6, 6, 1}, __th_29)
			__th_31 := alCons([]any{alSym("cbnz"), 6, ".La_adl_in"}, __th_30)
			__th_32 := alCons([]any{alSym("v-shl-s4"), 2, 2, 4}, __th_31)
			__th_33 := alCons([]any{alSym("v-add"), alSym("s4"), 1, 1, 2}, __th_32)
			__th_34 := alCons([]any{alSym("v-addv"), alSym("s4"), 0, 0}, __th_33)
			__th_35 := alCons([]any{alSym("v-umov-s"), 4, 0, 0}, __th_34)
			__th_36 := alCons([]any{alSym("v-addv"), alSym("s4"), 1, 1}, __th_35)
			__th_37 := alCons([]any{alSym("v-umov-s"), 5, 1, 0}, __th_36)
			__th_38 := alCons([]any{alSym("udiv"), 9, 4, 8}, __th_37)
			__th_39 := alCons([]any{alSym("msub"), 4, 9, 8, 4}, __th_38)
			__th_40 := alCons([]any{alSym("udiv"), 9, 5, 8}, __th_39)
			__th_41 := alCons([]any{alSym("msub"), 5, 9, 8, 5}, __th_40)
			__th_42 := alCons([]any{alSym("cbnz"), 2, ".La_adl_out"}, __th_41)
			__th_43 := alCons([]any{alSym("movz"), 9, 1, 1}, __th_42)
			__th_44 := alCons([]any{alSym("madd"), 0, 5, 9, 4}, __th_43)
			__th_45 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_44)
			return alCons([]any{alSym("ret")}, __th_45)
		}(),
	)
}

// Dispatch hand-assembled AArch64 `a64-media-hw` checksum leaves by routine name.
func xaA64MediaLeafIr(fname any, lbl any) any {
	r4 := xaA64R4MediaLeafIr(fname, lbl)
	if (!(r4 == nil)) {
		return r4
	} else if alEqual(fname, "rt_media_hw_probe") {
		return xaA64mdProbeIr(lbl)
	} else if alEqual(fname, "rt_crc32_ieee_hw") {
		return xaA64mdCrc32IeeeIr(lbl)
	} else if alEqual(fname, "rt_adler32_hw") {
		return xaA64mdAdler32Ir(lbl)
	} else {
		panic(alCat("xa-a64-media-leaf-ir: unknown a64-media-hw leaf ", fname))
	}
}

