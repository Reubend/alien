// [Alien pure view (go) | 60 fns, 0 structs | 0 effectful]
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

// Emit prologue + entry parameter setup
// Push `cnt` tagged-nil (7) qwords in a counted prologue to zero-initialize GC spill/staging slots.
func xaBeX64PushNilSlots(cnt any, st any) any {
	if (cnt <= 0) {
		return st
	} else {
		return xaBeX64PushNilSlots(alWrap((cnt - 1)), xaBeX64Emit([]any{20, 7}, st))
	}
}

// Push callee-saved root GPRs directly into the counted GC frame area so GC scans and updates them.
func xaBeX64PushRoots(regs any, st any) any {
	if (regs == nil) {
		return st
	} else {
		return xaBeX64PushRoots(alTail(regs), xaBeX64Emit([]any{18, xaBeX64GprId(alHead(regs))}, st))
	}
}

// Save callee-saved GPRs to their raw rbp-relative slots in uncounted (non-GC) frames.
func xaBeX64SaveRawRoots(pairs any, st any) any {
	if (pairs == nil) {
		return st
	} else {
		p := alHead(pairs)
		rid := xaBeX64GprId(alHead(p))
		off := alTail(p)
		return xaBeX64SaveRawRoots(alTail(pairs), xaBeX64Emit([]any{3, 5, off, rid}, st))
	}
}

// Reload callee-saved root GPRs from the counted GC slots [rbp - 16 - 8*idx] during epilogue or catch entry.
func xaBeX64RestoreRootsCounted(regs any, idx any, st any) any {
	if (regs == nil) {
		return st
	} else {
		rid := xaBeX64GprId(alHead(regs))
		off := xaBeX64GcSlotOff(idx)
		return xaBeX64RestoreRootsCounted(
			alTail(regs),
			alWrap((idx + 1)),
			xaBeX64Emit([]any{2, rid, 5, off}, st),
		)
	}
}

// Reload callee-saved GPRs from their raw rbp-relative save slots in uncounted epilogues.
func xaBeX64RestoreRootsRaw(pairs any, st any) any {
	if (pairs == nil) {
		return st
	} else {
		p := alHead(pairs)
		rid := xaBeX64GprId(alHead(p))
		off := alTail(p)
		return xaBeX64RestoreRootsRaw(alTail(pairs), xaBeX64Emit([]any{2, rid, 5, off}, st))
	}
}

// When (prof-fid N) is set, increment call counter xpc_N_c and record entry RDTSC into the frame.
func xaBeX64EmitProfEntry(fr any, st any) any {
	fid := xaBeX64FrProfFid(fr)
	if (fid == nil) {
		return st
	} else {
		clbl := alCat("xpc_", alStr(fid), "_c")
		poff := xaBeX64FrProfOff(fr)
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{16, 11, clbl}, __th_1)
		__th_3 := xaBeX64Emit([]any{11, 11, 1}, __th_2)
		__th_4 := xaBeX64Emit([]any{17, clbl, 11}, __th_3)
		__th_5 := xaBeX64Emit([]any{18, 2}, __th_4)
		__th_6 := xaBeX64Emit([]any{18, 0}, __th_5)
		__th_7 := xaBeX64Emit([]any{68}, __th_6)
		__th_8 := xaBeX64Emit([]any{34, 2, 32}, __th_7)
		__th_9 := xaBeX64Emit([]any{25, 0, 2}, __th_8)
		__th_10 := xaBeX64Emit([]any{3, 5, poff, 0}, __th_9)
		__th_11 := xaBeX64Emit([]any{19, 0}, __th_10)
		return xaBeX64Emit([]any{19, 2}, __th_11)
	}
}

// When (prof-fid N) is set, add elapsed RDTSC cycles since entry into accumulator xpc_N_t.
func xaBeX64EmitProfExit(fr any, st any) any {
	fid := xaBeX64FrProfFid(fr)
	if (fid == nil) {
		return st
	} else {
		tlbl := alCat("xpc_", alStr(fid), "_t")
		poff := xaBeX64FrProfOff(fr)
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{18, 2}, __th_1)
		__th_3 := xaBeX64Emit([]any{18, 0}, __th_2)
		__th_4 := xaBeX64Emit([]any{68}, __th_3)
		__th_5 := xaBeX64Emit([]any{34, 2, 32}, __th_4)
		__th_6 := xaBeX64Emit([]any{25, 0, 2}, __th_5)
		__th_7 := xaBeX64Emit([]any{2, 11, 5, poff}, __th_6)
		__th_8 := xaBeX64Emit([]any{24, 0, 11}, __th_7)
		__th_9 := xaBeX64Emit([]any{16, 11, tlbl}, __th_8)
		__th_10 := xaBeX64Emit([]any{23, 11, 0}, __th_9)
		__th_11 := xaBeX64Emit([]any{17, tlbl, 11}, __th_10)
		__th_12 := xaBeX64Emit([]any{19, 0}, __th_11)
		return xaBeX64Emit([]any{19, 2}, __th_12)
	}
}

// Flatten string/symbol/list entry alias specifications into a list of assembly label names.
func xaBeX64CollectEntryNames(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		if stringp(x) {
			return xaBeX64CollectEntryNames(alTail(xs), alCons(x, acc))
		} else if symbolp(x) {
			return xaBeX64CollectEntryNames(alTail(xs), alCons(alStr(x), acc))
		} else if pairp(x) {
			if alTruthy(xaAirProperListP(x)) {
				return xaBeX64CollectEntryNames(xaAppendFast(x, alTail(xs)), acc)
			} else {
				return xaBeX64CollectEntryNames(alTail(xs), acc)
			}
		} else {
			return xaBeX64CollectEntryNames(alTail(xs), acc)
		}
	}
}

// Extract additional public entry labels declared via (entry ...) function attributes.
func xaBeX64FnEntryAliases(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		it := alHead(attrs)
		if (pairp(it) && alEqual(alStr(alHead(it)), "entry") && pairp(alTail(it))) {
			return xaBeX64FnEntryAliases(alTail(attrs), xaBeX64CollectEntryNames(alTail(it), acc))
		} else {
			return xaBeX64FnEntryAliases(alTail(attrs), acc)
		}
	}
}

// Emit label definitions for all extra function entry aliases at the function's start address.
func xaBeX64EmitEntryAliases(aliases any, st any) any {
	if (aliases == nil) {
		return st
	} else {
		return xaBeX64EmitEntryAliases(alTail(aliases), xaBeX64Emit([]any{0, alHead(aliases)}, st))
	}
}

// Emit the sandbox fuel tick: decrement the gs:[328] budget through r11 and `jl rt_sandbox_fuel_err` once it goes
// negative (direct jump: only valid where rsp == 8 mod 16, i.e. a function entry or a frameless body).
func xaBeX64EmitSbFuel(st any) any {
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{70, 11, 328}, __th_1)
	__th_3 := xaBeX64Emit([]any{12, 11, 1}, __th_2)
	__th_4 := xaBeX64Emit([]any{71, 328, 11}, __th_3)
	return xaBeX64Emit([]any{5, "l", "rt_sandbox_fuel_err"}, __th_4)
}

// Loop-header sandbox fuel tick: frameless functions keep rsp == 8 (mod 16) so the direct `jl` matches the callee
// ABI; framed bodies sit at rsp == 0 (mod 16), so branch to a cold stub that CALLs rt_sandbox_fuel_err instead.
func xaBeX64EmitSbFuelLoop(framelessP any, st any) any {
	if alTruthy(framelessP) {
		return xaBeX64EmitSbFuel(st)
	} else {
		lr := xaBeX64NewLbl(".Lsbf_", st)
		lsbf := alHead(lr)
		__th_1 := alTail(lr)
		__th_2 := xaBeX64Emit([]any{70, 11, 328}, __th_1)
		__th_3 := xaBeX64Emit([]any{12, 11, 1}, __th_2)
		__th_4 := xaBeX64Emit([]any{71, 328, 11}, __th_3)
		__th_5 := xaBeX64Emit([]any{5, "l", lsbf}, __th_4)
		__th_6 := xaBeX64EmitCold([]any{0, lsbf}, __th_5)
		__th_7 := xaBeX64EmitCold([]any{9, "rt_sandbox_fuel_err"}, __th_6)
		return xaBeX64EmitCold([]any{75}, __th_7)
	}
}

// Emit the `gs:[504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
// with unsigned-wrap trapping so a large `sub rsp` cannot jump into or past a guard page.
func xaBeX64EmitStackGuard(frameBytes any, st any) any {
	if (frameBytes <= 4096) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{70, 11, 504}, __th_1)
		__th_3 := xaBeX64Emit([]any{22, 4, 11}, __th_2)
		return xaBeX64Emit([]any{5, "be", "rt_sb_stack_err"}, __th_3)
	} else if alTruthy(xaBeX64I32Fits(frameBytes)) {
		lr := xaBeX64NewLbl(".Lsg_", st)
		lok := alHead(lr)
		__th_1 := alTail(lr)
		__th_2 := xaBeX64Emit([]any{70, 11, 504}, __th_1)
		__th_3 := xaBeX64Emit([]any{28, 11, 11}, __th_2)
		__th_4 := xaBeX64Emit([]any{5, "e", lok}, __th_3)
		__th_5 := xaBeX64Emit([]any{11, 11, frameBytes}, __th_4)
		__th_6 := xaBeX64Emit([]any{5, "b", "rt_sb_stack_err"}, __th_5)
		__th_7 := xaBeX64Emit([]any{22, 4, 11}, __th_6)
		__th_8 := xaBeX64Emit([]any{5, "be", "rt_sb_stack_err"}, __th_7)
		return xaBeX64Emit([]any{0, lok}, __th_8)
	} else {
		lr := xaBeX64NewLbl(".Lsg_", st)
		lok := alHead(lr)
		__th_1 := alTail(lr)
		__th_2 := xaBeX64Emit([]any{70, 11, 504}, __th_1)
		__th_3 := xaBeX64Emit([]any{28, 11, 11}, __th_2)
		__th_4 := xaBeX64Emit([]any{5, "e", lok}, __th_3)
		__th_5 := xaBeX64Emit([]any{7, "rt_sb_stack_err"}, __th_4)
		return xaBeX64Emit([]any{0, lok}, __th_5)
	}
}

// Emit the function entry label(s), gs:[504] stack overflow guard (unless noguard), the sandbox frame-size cap and
// fuel tick (sandbox JIT units), counted/uncounted/frameless frame setup, callee-root saves, and optional profiler hook.
// A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
func xaBeX64EmitPrologueOpts(fnLbl any, aliases any, noguardP any, fr any, st any) any {
	countedP := xaBeX64FrCountedP(fr)
	framelessP := xaBeX64FrFramelessP(fr)
	nTot := xaBeX64FrNTot(fr)
	savedRoots := xaBeX64FrSavedRoots(fr)
	kRoots := xaListLen(savedRoots)
	rawSub := xaBeX64FrRawSub(fr)
	totBytes := xaBeX64FrTotBytes(fr)
	sbP := alAnd((!alTruthy(noguardP)), func() any { return xaCmodSandboxP(nth(2, st)) })
	_sbFchk := func() any { if (alTruthy(sbP) && (totBytes > 32768)) { return func() any { panic("Sandbox frame size limit exceeded") }() }; return true }()
	_gcFchk := func() any { if alTruthy(countedP) { return xaFrameSlotsCheck(nTot) }; return 0 }()
	st0 := xaBeX64EmitEntryAliases(aliases, xaBeX64Emit([]any{0, fnLbl}, st))
	st1a := func() any {
		if alTruthy(noguardP) {
			return st0
		} else {
			return xaBeX64EmitStackGuard(
				func() any { if alTruthy(framelessP) { return 0 }; return alWrap((totBytes + 16)) }(),
				st0,
			)
		}
	}()
	st1 := func() any { if alTruthy(sbP) { return xaBeX64EmitSbFuel(st1a) }; return st1a }()
	if alTruthy(framelessP) {
		return st1
	} else if alTruthy(countedP) {
		st2 := func() any {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{18, 5}, __th_1)
			__th_3 := xaBeX64Emit([]any{1, 5, 4}, __th_2)
			return xaBeX64Emit([]any{20, nTot}, __th_3)
		}()
		st3 := xaBeX64PushRoots(savedRoots, st2)
		st4 := xaBeX64PushNilSlots(alWrap((nTot - kRoots)), st3)
		st5 := func() any { if (rawSub > 0) { return xaBeX64Emit([]any{12, 4, rawSub}, st4) }; return st4 }()
		return xaBeX64EmitProfEntry(fr, st5)
	} else {
		sraw := xaBeX64FrSavedRawOffs(fr)
		st2 := func() any {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{18, 5}, __th_1)
			__th_3 := xaBeX64Emit([]any{1, 5, 4}, __th_2)
			return xaBeX64Emit([]any{20, xaBeX64NhrHdrTag(sraw)}, __th_3)
		}()
		__th_1 := func() any { if (rawSub > 0) { return xaBeX64Emit([]any{12, 4, rawSub}, st2) }; return st2 }()
		__th_2 := xaBeX64SaveRawRoots(sraw, __th_1)
		return xaBeX64EmitProfEntry(fr, __th_2)
	}
}

// Emit the standard guarded prologue with no extra entry aliases.
func xaBeX64EmitPrologue(fnLbl any, fr any, st any) any {
	return xaBeX64EmitPrologueOpts(fnLbl, nil, nil, fr, st)
}

// Restore callee-saved roots and tear down the rbp/rsp stack frame (no-op for frameless leaves).
func xaBeX64EmitEpilogue(fr any, st any) any {
	if alTruthy(xaBeX64FrFramelessP(fr)) {
		return st
	} else if alTruthy(xaBeX64FrCountedP(fr)) {
		__th_1 := st
		__th_2 := xaBeX64RestoreRootsCounted(xaBeX64FrSavedRoots(fr), 0, __th_1)
		__th_3 := xaBeX64Emit([]any{1, 4, 5}, __th_2)
		return xaBeX64Emit([]any{19, 5}, __th_3)
	} else {
		__th_1 := st
		__th_2 := xaBeX64RestoreRootsRaw(xaBeX64FrSavedRawOffs(fr), __th_1)
		__th_3 := xaBeX64Emit([]any{1, 4, 5}, __th_2)
		return xaBeX64Emit([]any{19, 5}, __th_3)
	}
}

// Build a fast lookup set of vreg ids whose RA live interval has a valid start position.
func xaBeX64LiveVidsMap(ivs any, m any) any {
	if (ivs == nil) {
		return m
	} else {
		iv := alHead(ivs)
		s := xaAirRaIvStart(iv)
		return xaBeX64LiveVidsMap(
			alTail(ivs),
			func() any { if (s >= 0) { return alPut(m, xaAirRaIvVid(iv), true) }; return m }(),
		)
	}
}

// Largest vreg id a dense live-set bit table covers: 4000 slots (32000 bytes) stay below the 32 KiB young-generation
// object limit and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
func xaBeX64LiveVidsCap() int64 {
	return 4000
}

// Sets slot `vid` of an `nv`-slot dense live-set bit table for every interval with a valid start position, or nil
// for an interval whose vreg id falls outside the table (RA leaves ids equal to their vreg index except on its
// restart path), which sends the caller back to the hash set.
// local
// !unique: v: !i64-vec
func xaBeX64LiveVidsFill(ivs any, v []int64, nv int64) any {
	if (ivs == nil) {
		return v
	} else {
		iv := alHead(ivs)
		s := xaAirRaIvStart(iv)
		vid := xaAirRaIvVid(iv)
		if (s < 0) {
			return xaBeX64LiveVidsFill(alTail(ivs), v, nv)
		} else if (numberp(vid) && (vid >= 0) && (vid < nv)) {
			return xaBeX64LiveVidsFill(alTail(ivs), i64VecSet(v, vid, 1), nv)
		} else {
			return nil
		}
	}
}

// Live-vreg set of an RA interval list over `nv` vregs as a dense bit table, falling back to the hash set past the
// dense cap or for an out-of-range id. Read it only through xa-be-x64-live-vid-p: a function's hundreds of live
// vreg ids cost one vector slot each here instead of a hashed map insertion.
func xaBeX64LiveVids(ivs any, nv int64) any {
	if ((nv <= 0) || (nv > xaBeX64LiveVidsCap())) {
		return xaBeX64LiveVidsMap(ivs, map[any]any{})
	} else {
		v := xaBeX64LiveVidsFill(ivs, i64VecMake(nv, 0), nv)
		if (v == nil) {
			return xaBeX64LiveVidsMap(ivs, map[any]any{})
		} else {
			return v
		}
	}
}

// True when vreg id `vid` has a live RA interval in either live-set representation (a nil id is never live).
func xaBeX64LiveVidP(liveM any, vid any) any {
	if i64Vecp(liveM) {
		return (numberp(vid) && (vid >= 0) && (vid < alLen(liveM)) && (alVecRef(liveM, vid) == 1))
	} else {
		return alHas(liveM, vid)
	}
}

// Bounds-check an overflow argument slot against the 1024-qword gs:[512..] thread-context buffer.
func xaBeX64ExtraArgSlotOkP(eidx any, rk any) any {
	nq := func() any { if alEq(rk, alSym("simd")) { return 2 }; return 1 }()
	return (alWrap((eidx + nq)) <= 1024)
}

// Split incoming parameters into SysV register parcopy pairs (6 GPR, 8 XMM), gs:[512..]
// overflow loads (skipping dead parameters), and `has-extra-p` so stale gs:[200] is always cleared.
func xaBeX64EntryParamSplit(params any, gidx any, fidx any, eidx any, locMap any, vmap any, liveM any, target any, regPairs any, extras any) any {
	if (params == nil) {
		if (eidx > 1024) {
			panic(alCat("x64 entry extra-args overflow: max 1024 qwords, got ", alStr(eidx)))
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
		vid0 := xaAirRaVmapGet(vmap, pname)
		vid := func() any { if (vid0 == nil) { return -1 }; return vid0 }()
		liveP := alAnd((vid >= 0), func() any { return xaBeX64LiveVidP(liveM, vid) })
		locRaw := func() any { if (!alTruthy(liveP)) { return nil }; return alGet(locMap, vid) }()
		loc := func() any { if ((!(locRaw == nil)) && alTruthy(simdP) && alTruthy(xaAirRaRawSlotP(locRaw))) { return []any{alSym("simd-slot"), nth(1, locRaw)} }; return locRaw }()
		targs := xaAirRaTgtArgs(target)
		tfp := xaAirRaTgtFp(target)
		if alTruthy(fpOrSimd) {
			if alTruthy(xaAirIntFpArgRegP(nil, fidx)) {
				return xaBeX64EntryParamSplit(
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
				if (!(alTruthy(xaBeX64ExtraArgSlotOkP(eidx, rk)))) {
					panic(alCat("x64 entry extra-args overflow at slot ", alStr(eidx)))
				} else {
					return xaBeX64EntryParamSplit(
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
		} else if (gidx < 6) {
			return xaBeX64EntryParamSplit(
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
			if (!(alTruthy(xaBeX64ExtraArgSlotOkP(eidx, alSym("gpr"))))) {
				panic(alCat("x64 entry extra-args overflow at slot ", alStr(eidx)))
			} else {
				return xaBeX64EntryParamSplit(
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

// Load overflow parameters (>6 GPR / >8 XMM) from gs:[512..] and clear gs:[200] extra-argc whenever
// any overflow slot exists, even if all overflow parameters are dead.
func xaBeX64LoadExtraParams(hasExtraP any, extras any, fr any, st any) any {
	if (!alTruthy(hasExtraP)) {
		return st
	} else {
		__th_1 := st
		__th_2 := xaBeX64LoadExtraParamsLoop(extras, fr, __th_1)
		return xaBeX64Emit([]any{150, 200, 0}, __th_2)
	}
}

// Emit per-slot loads from the thread-context extra-args buffer into allocated GPR/XMM/stack locations.
func xaBeX64LoadExtraParamsLoop(extras any, fr any, st any) any {
	if (extras == nil) {
		return st
	} else {
		it := alHead(extras)
		eidx := nth(0, it)
		rk := nth(1, it)
		_chk := func() any { if alTruthy(xaBeX64ExtraArgSlotOkP(eidx, rk)) { return nil }; return func() any { panic(alCat("x64 callee extra-args overflow at slot ", alStr(eidx))) }() }()
		xloc := xaBeX64ResolveLocTyped(nth(2, it), alEq(rk, alSym("simd")), fr)
		off := alWrap((512 + alWrap((8 * eidx))))
		st1 := func() any {
			if alEq(rk, alSym("simd")) {
				if alEq(alHead(xloc), alSym("xmm")) {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{70, 11, 0}, __th_1)
					return xaBeX64Emit([]any{97, alTail(xloc), 11, off}, __th_2)
				} else {
					tx := xaBeX64PickXmmTemp(fr, nil)
					tmp0 := xaBeX64FrTmp0(fr)
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{98, 5, tmp0, tx}, __th_1)
					__th_3 := xaBeX64Emit([]any{70, 11, 0}, __th_2)
					__th_4 := xaBeX64Emit([]any{97, tx, 11, off}, __th_3)
					__th_5 := xaBeX64StoreXmm(xloc, tx, fr, __th_4)
					return xaBeX64Emit([]any{97, tx, 5, tmp0}, __th_5)
				}
			} else if alEq(rk, alSym("fp")) {
				if alEq(alHead(xloc), alSym("xmm")) {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{70, 11, off}, __th_1)
					return xaBeX64Emit([]any{79, alTail(xloc), 11}, __th_2)
				} else {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{70, 11, off}, __th_1)
					return xaBeX64StoreGpr(xloc, 11, __th_2)
				}
			} else if alEq(alHead(xloc), alSym("gpr")) {
				return xaBeX64Emit([]any{70, alTail(xloc), off}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{70, 11, off}, __th_1)
				return xaBeX64StoreGpr(xloc, 11, __th_2)
			}
		}()
		return xaBeX64LoadExtraParamsLoop(alTail(extras), fr, st1)
	}
}

// Build entry parallel-copy pairs capturing closure-self from r10 for live l.clo.self vregs.
func xaBeX64CloSelfPairs(vids any, locMap any, liveM any, acc any) any {
	if (vids == nil) {
		return reverse(acc)
	} else {
		vid := alHead(vids)
		liveP := xaBeX64LiveVidP(liveM, vid)
		loc := func() any { if alTruthy(liveP) { return alGet(locMap, vid) }; return nil }()
		return xaBeX64CloSelfPairs(
			alTail(vids),
			locMap,
			liveM,
			func() any { if (loc == nil) { return acc }; return alCons(alCons(loc, "r10"), acc) }(),
		)
	}
}

// Resolve and emit cycle-free entry parameter and r10 closure-self copies plus overflow arg loads.
func xaBeX64EmitEntryParams(airFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, st any) any {
	if alTruthy(xaAirIntFnV2P(airFn)) {
		return xaBeX64EmitEntryParamsV2(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, st)
	} else {
		params := xaAirFnParams(airFn)
		liveM := xaBeX64FrLiveM(fr)
		sp := xaBeX64EntryParamSplit(params, 0, 0, 0, locMap, vmap, liveM, target, nil, nil)
		cloPairs := xaBeX64CloSelfPairs(cloSelfVids, locMap, liveM, nil)
		regPairs := xaAppendFast(nth(0, sp), cloPairs)
		extras := nth(1, sp)
		hasExtraP := nth(2, sp)
		movs := func() any { if (regPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(regPairs, fr) }()
		if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
			panic(alCat("Entry parcopy error: ", nth(1, movs)))
		} else {
			st1 := xaBeX64EmitParcopyMovs(movs, fr, st)
			return xaBeX64LoadExtraParams(hasExtraP, extras, fr, st1)
		}
	}
}

// Dispatch entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
func xaBeX64EmitEntryParamsDm(airFn any, raRes any, locMap any, vmap any, fr any, target any, cloSelfVids any, dataMap any, st any) any {
	plan := xaBeLeafCAbiPlan(dataMap)
	if (!(plan == nil)) {
		return xaBeX64EmitEntryParamsLeafCAbi(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, plan, st)
	} else {
		return xaBeX64EmitEntryParams(airFn, raRes, locMap, vmap, fr, target, cloSelfVids, st)
	}
}

// Map immediate multipliers 3, 5, and 9 to LEA SIB scale shifts (1, 2, 3) for single-cycle multiply.
func xaBeX64MulLeaSc(imm any) any {
	if (imm == 3) {
		return 1
	} else if (imm == 5) {
		return 2
	} else if (imm == 9) {
		return 3
	} else {
		return 0
	}
}

// Count trailing zero bits of a positive integer to compute log2 for power-of-two shift lowering, or -1 if non-power-of-two.
func xaBeX64Pow2ShiftLoop(n any, sh any) any {
	if (n == 1) {
		return sh
	} else if ((n & 1) == 1) {
		return -1
	} else {
		return xaBeX64Pow2ShiftLoop(alShr(n, 1), alWrap((sh + 1)))
	}
}

// Return log2(imm) when `imm >= 2` is an exact power of two for shift strength reduction, or -1 otherwise.
func xaBeX64Pow2Shift(imm any) any {
	if ((imm >= 2) && ((imm & alWrap((imm - 1))) == 0)) {
		return xaBeX64Pow2ShiftLoop(imm, 0)
	} else {
		return -1
	}
}

// Return true if an AIR type string is a 64-bit GPR-wide value (`i64`, `val`, or `ptr`).
func xaBeX64W64P(dty any) any {
	return (alEqual(dty, "i64") || alEqual(dty, "val") || alEqual(dty, "ptr"))
}

// Helper for 2-operand ALU on GPRs (handles any combination of reg/mem/imm)
func xaBeX64EmitAluGpr(rrOp any, riOp any, dstXloc any, opA0 any, opB0 any, dty any, locMap any, vmap any, fr any, dataMap any, st any) any {
	commP := ((rrOp == 23) || (rrOp == 37) || (rrOp == 26) || (rrOp == 25) || (rrOp == 27))
	swapAb := alAnd(
		commP,
		func() any {
			return (alEq(xaAirVOpTag(opA0), alSym("imm-i")) && (!(alEq(xaAirVOpTag(opB0), alSym("imm-i")))))
		},
	)
	opA := func() any { if alTruthy(swapAb) { return opB0 }; return opA0 }()
	opB := func() any { if alTruthy(swapAb) { return opA0 }; return opB0 }()
	aVarP := alEq(xaAirVOpTag(opA), alSym("var"))
	bVarP := alEq(xaAirVOpTag(opB), alSym("var"))
	aXloc := func() any { if alTruthy(aVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }()
	bXloc := func() any { if alTruthy(bVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }()
	dg := xaBeX64OpGprId(dstXloc)
	ag := func() any { if alTruthy(aVarP) { return xaBeX64OpGprId(aXloc) }; return -1 }()
	bg := func() any { if alTruthy(bVarP) { return xaBeX64OpGprId(bXloc) }; return -1 }()
	bImmOk := alAnd(
		(!(riOp == nil)),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(opB), alSym("imm-i")),
				func() any {
					return xaBeX64I32Fits(xaAirVOpArg1(opB))
				},
			)
		},
	)
	if ((rrOp == 26) &&
		alTruthy(xaBeX64W64P(dty)) &&
		alEq(xaAirVOpTag(opB), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(opB), 4294967295)) {
		rD := func() any { if (dg >= 0) { return dg }; return 11 }()
		if (ag >= 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{56, rD, ag}, __th_1)
			return xaBeX64StoreGpr(dstXloc, rD, __th_2)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{56, rD, rD}, __th_2)
			return xaBeX64StoreGpr(dstXloc, rD, __th_3)
		}
	} else if ((rrOp == 24) &&
		alEq(xaAirVOpTag(opA), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(opA), 0) &&
		alTruthy(bVarP)) {
		rD := func() any { if (dg >= 0) { return dg }; return 11 }()
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(opB, rD, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{61, rD}, __th_2)
		__th_4 := xaBeX64WrapRegWidth(rD, dty, true, __th_3)
		return xaBeX64StoreGpr(dstXloc, rD, __th_4)
	} else if alTruthy(bImmOk) {
		rD := func() any { if (dg >= 0) { return dg }; return 11 }()
		imm := xaAirVOpArg1(opB)
		w64P := xaBeX64W64P(dty)
		mulSc := func() any { if ((riOp == 77) && (ag >= 0) && (!((ag & 7) == 4))) { return xaBeX64MulLeaSc(imm) }; return 0 }()
		mulSh := func() any { if (riOp == 77) { return xaBeX64Pow2Shift(imm) }; return -1 }()
		st1 := func() any {
			if (alTruthy(w64P) && (imm == 0) && ((riOp == 11) || (riOp == 12) || (riOp == 32) || (riOp == 33))) {
				return xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, st)
			} else if (alTruthy(w64P) && (((riOp == 31) && (imm == -1)) || ((riOp == 77) && (imm == 1)))) {
				return xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, st)
			} else if ((imm == 0) && ((riOp == 77) || (riOp == 31))) {
				return xaBeX64Emit([]any{4, rD, 0}, st)
			} else if ((riOp == 77) && (imm == 2) && (ag >= 0) && (!(rD == ag)) && (!((ag & 7) == 4))) {
				return xaBeX64Emit([]any{148, rD, ag, ag, 0, 0}, st)
			} else if ((riOp == 77) && (mulSh > 0) && (mulSh < 64)) {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{34, rD, mulSh}, __th_2)
			} else if (mulSc > 0) {
				return xaBeX64Emit([]any{148, rD, ag, ag, mulSc, 0}, st)
			} else if ((riOp == 11) && (ag >= 0) && (!(rD == ag))) {
				return xaBeX64Emit([]any{14, rD, ag, imm}, st)
			} else if ((riOp == 12) && (ag >= 0) && (!(rD == ag)) && alTruthy(xaBeX64I32Fits((0 - imm)))) {
				return xaBeX64Emit([]any{14, rD, ag, (0 - imm)}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit(
					func() any { if (riOp == 77) { return []any{77, rD, rD, imm} }; return []any{riOp, rD, imm} }(),
					__th_2,
				)
			}
		}()
		__th_1 := st1
		__th_2 := xaBeX64WrapRegWidth(rD, dty, true, __th_1)
		return xaBeX64StoreGpr(dstXloc, rD, __th_2)
	} else if (dg >= 0) {
		addSwap := ((bg & 7) == 4)
		addBase := func() any { if alTruthy(addSwap) { return bg }; return ag }()
		addIdx := func() any { if alTruthy(addSwap) { return ag }; return bg }()
		canLea3 := ((rrOp == 23) && (ag >= 0) && (bg >= 0) && (!(dg == ag)) && (!((addIdx & 7) == 4)))
		if alTruthy(canLea3) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{148, dg, addBase, addIdx, 0, 0}, __th_1)
			return xaBeX64WrapRegWidth(dg, dty, true, __th_2)
		} else if (alTruthy(commP) && (bg == dg) && (!(ag == dg))) {
			st1 := func() any { if (ag >= 0) { return st }; return xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, st) }()
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{rrOp, dg, func() any { if (ag >= 0) { return ag }; return 11 }()}, __th_1)
			return xaBeX64WrapRegWidth(dg, dty, true, __th_2)
		} else if (alTruthy(commP) && (ag >= 0) && (bg < 0) && (!(ag == dg))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opB, dg, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{rrOp, dg, ag}, __th_2)
			return xaBeX64WrapRegWidth(dg, dty, true, __th_3)
		} else if ((bg == dg) && (!(alEqual(aXloc, bXloc)))) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{1, 11, bg}, __th_1)
			__th_3 := xaBeX64LoadOpGpr(opA, dg, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeX64Emit([]any{rrOp, dg, 11}, __th_3)
			return xaBeX64WrapRegWidth(dg, dty, true, __th_4)
		} else {
			st1 := xaBeX64LoadOpGpr(opA, dg, locMap, vmap, fr, nil, dataMap, st)
			if (bg >= 0) {
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{rrOp, dg, bg}, __th_1)
				return xaBeX64WrapRegWidth(dg, dty, true, __th_2)
			} else {
				__th_1 := st1
				__th_2 := xaBeX64LoadOpGpr(opB, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeX64Emit([]any{rrOp, dg, 11}, __th_2)
				return xaBeX64WrapRegWidth(dg, dty, true, __th_3)
			}
		}
	} else if (bg >= 0) {
		addSwap := ((bg & 7) == 4)
		addBase := func() any { if alTruthy(addSwap) { return bg }; return ag }()
		addIdx := func() any { if alTruthy(addSwap) { return ag }; return bg }()
		canLea3 := ((rrOp == 23) && (ag >= 0) && (!((addIdx & 7) == 4)))
		st1 := func() any {
			if alTruthy(canLea3) {
				return xaBeX64Emit([]any{148, 11, addBase, addIdx, 0, 0}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{rrOp, 11, bg}, __th_2)
			}
		}()
		__th_1 := st1
		__th_2 := xaBeX64WrapRegWidth(11, dty, true, __th_1)
		return xaBeX64StoreGpr(dstXloc, 11, __th_2)
	} else {
		t0 := xaBeX64PickGprTemp(func() any { if (ag >= 0) { return []any{ag} }; return nil }())
		tmp0 := xaBeX64FrTmp0(fr)
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{3, 5, tmp0, t0}, __th_1)
		__th_3 := xaBeX64LoadOpGpr(opA, t0, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeX64LoadOpGpr(opB, 11, locMap, vmap, fr, nil, dataMap, __th_3)
		__th_5 := xaBeX64Emit([]any{rrOp, t0, 11}, __th_4)
		__th_6 := xaBeX64WrapRegWidth(t0, dty, true, __th_5)
		__th_7 := xaBeX64StoreGpr(dstXloc, t0, __th_6)
		return xaBeX64Emit([]any{2, t0, 5, tmp0}, __th_7)
	}
}

// Emit ovf/carry arithmetic: sets res_dst and RFLAGS; optionally materializes flag_dst
func xaBeX64EmitAluOvfCore(rrOp any, cc any, dRes any, dFlag any, matFlagP any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeX64OpGprId(dRes)
	fg := func() any { if alTruthy(matFlagP) { return xaBeX64OpGprId(dFlag) }; return 0 }()
	aVarP := alEq(xaAirVOpTag(opA), alSym("var"))
	bVarP := alEq(xaAirVOpTag(opB), alSym("var"))
	aXloc := func() any { if alTruthy(aVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }()
	bXloc := func() any { if alTruthy(bVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }()
	ag := func() any { if alTruthy(aVarP) { return xaBeX64OpGprId(aXloc) }; return -1 }()
	bg := func() any { if alTruthy(bVarP) { return xaBeX64OpGprId(bXloc) }; return -1 }()
	needT0 := alOr((dg < 0), func() any { return alAnd(matFlagP, func() any { return (fg < 0) }) })
	forb := func() any {
		f1 := func() any { if (dg >= 0) { return []any{dg} }; return nil }()
		f2 := func() any { if (alTruthy(matFlagP) && (fg >= 0)) { return alCons(fg, f1) }; return f1 }()
		f3 := func() any { if (ag >= 0) { return alCons(ag, f2) }; return f2 }()
		if (bg >= 0) {
			return alCons(bg, f3)
		} else {
			return f3
		}
	}()
	t0 := func() any { if alTruthy(needT0) { return xaBeX64PickGprTemp(forb) }; return -1 }()
	tmp0 := xaBeX64FrTmp0(fr)
	rRes := func() any { if (dg >= 0) { return dg }; return t0 }()
	rFlg := func() any { if (alTruthy(matFlagP) && (fg >= 0)) { return fg }; return t0 }()
	st0 := func() any { if alTruthy(needT0) { return xaBeX64Emit([]any{3, 5, tmp0, t0}, st) }; return st }()
	bImm := func() any {
		if ((rrOp == 37) &&
			alEq(xaAirVOpTag(opB), alSym("imm-i")) &&
			alTruthy(xaBeX64I32Fits(xaAirVOpArg1(opB)))) {
			return xaAirVOpArg1(opB)
		} else {
			return nil
		}
	}()
	st1 := func() any {
		if (!(bImm == nil)) {
			if (ag >= 0) {
				return xaBeX64Emit([]any{77, rRes, ag, bImm}, st0)
			} else {
				__th_1 := st0
				__th_2 := xaBeX64LoadOpGpr(opA, rRes, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{77, rRes, rRes, bImm}, __th_2)
			}
		} else if ((bg == rRes) && (!(alEqual(aXloc, bXloc)))) {
			__th_1 := st0
			__th_2 := xaBeX64Emit([]any{1, 11, bg}, __th_1)
			__th_3 := xaBeX64LoadOpGpr(opA, rRes, locMap, vmap, fr, nil, dataMap, __th_2)
			return xaBeX64Emit([]any{rrOp, rRes, 11}, __th_3)
		} else {
			s1 := xaBeX64LoadOpGpr(opA, rRes, locMap, vmap, fr, nil, dataMap, st0)
			if (bg >= 0) {
				return xaBeX64Emit([]any{rrOp, rRes, bg}, s1)
			} else {
				__th_1 := s1
				__th_2 := xaBeX64LoadOpGpr(opB, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{rrOp, rRes, 11}, __th_2)
			}
		}
	}()
	st2 := func() any { if (dg < 0) { return xaBeX64StoreGpr(dRes, rRes, st1) }; return st1 }()
	st4 := func() any {
		if (!alTruthy(matFlagP)) {
			return st2
		} else {
			st3 := func() any {
				__th_1 := st2
				__th_2 := xaBeX64Emit([]any{140, cc, rFlg}, __th_1)
				return xaBeX64Emit([]any{141, rFlg}, __th_2)
			}()
			if (fg < 0) {
				return xaBeX64StoreGpr(dFlag, rFlg, st3)
			} else {
				return st3
			}
		}
	}()
	if alTruthy(needT0) {
		return xaBeX64Emit([]any{2, t0, 5, tmp0}, st4)
	} else {
		return st4
	}
}

// Emit overflow- or carry-checked arithmetic that materializes both result and b1 flag.
func xaBeX64EmitAluOvf(rrOp any, cc any, dRes any, dFlag any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeX64EmitAluOvfCore(rrOp, cc, dRes, dFlag, true, opA, opB, locMap, vmap, fr, dataMap, st)
}

// Map zero-comparison condition codes to flag predicates valid after `test r, r` (identical ZF/SF/OF=0/CF=0 to `cmp r, 0`).
func xaBeX64Test0Cc(cc any) any {
	if (alEqual(cc, "e") || alEqual(cc, "ne") || alEqual(cc, "le") || alEqual(cc, "g")) {
		return cc
	} else if alEqual(cc, "l") {
		return "s"
	} else if alEqual(cc, "ge") {
		return "ns"
	} else if alEqual(cc, "a") {
		return "ne"
	} else if alEqual(cc, "be") {
		return "e"
	} else {
		return nil
	}
}

// Reverse an x86-64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
func xaBeX64SwapCc(cc any) any {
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

// Emit integer comparison into RFLAGS without clobbering any vreg; returns (cons eff-cc st1)
func xaBeX64EmitCmpFlagsCc(cc0 any, forbid any, opA0 any, opB0 any, locMap any, vmap any, fr any, dataMap any, st any) any {
	swapCc := func() any {
		if ((!(cc0 == nil)) &&
			alEq(xaAirVOpTag(opA0), alSym("imm-i")) &&
			alTruthy(xaBeX64I32Fits(xaAirVOpArg1(opA0))) &&
			alEq(xaAirVOpTag(opB0), alSym("var"))) {
			return xaBeX64SwapCc(cc0)
		} else {
			return nil
		}
	}()
	cc := func() any { if (swapCc == nil) { return cc0 }; return swapCc }()
	opA := func() any { if (swapCc == nil) { return opA0 }; return opB0 }()
	opB := func() any { if (swapCc == nil) { return opB0 }; return opA0 }()
	aVarP := alEq(xaAirVOpTag(opA), alSym("var"))
	bVarP := alEq(xaAirVOpTag(opB), alSym("var"))
	aXloc := func() any { if alTruthy(aVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }()
	bXloc := func() any { if alTruthy(bVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }()
	ag := func() any { if alTruthy(aVarP) { return xaBeX64OpGprId(aXloc) }; return -1 }()
	bg := func() any { if alTruthy(bVarP) { return xaBeX64OpGprId(bXloc) }; return -1 }()
	bImmOk := alAnd(
		alEq(xaAirVOpTag(opB), alSym("imm-i")),
		func() any {
			return xaBeX64I32Fits(xaAirVOpArg1(opB))
		},
	)
	t0cc := func() any { if (alTruthy(bImmOk) && (xaAirVOpArg1(opB) == 0)) { return xaBeX64Test0Cc(cc) }; return nil }()
	if ((ag >= 0) && (!(t0cc == nil))) {
		return alCons(t0cc, xaBeX64Emit([]any{28, ag, ag}, st))
	} else if ((ag >= 0) && alTruthy(bImmOk)) {
		return alCons(cc, xaBeX64Emit([]any{10, ag, xaAirVOpArg1(opB)}, st))
	} else if ((ag >= 0) && (bg >= 0)) {
		return alCons(cc, xaBeX64Emit([]any{22, ag, bg}, st))
	} else if (ag >= 0) {
		return alCons(cc, func() any {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opB, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{22, ag, 11}, __th_2)
		}())
	} else if (!(t0cc == nil)) {
		return alCons(t0cc, func() any {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{28, 11, 11}, __th_2)
		}())
	} else if alTruthy(bImmOk) {
		return alCons(cc, func() any {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{10, 11, xaAirVOpArg1(opB)}, __th_2)
		}())
	} else if (bg >= 0) {
		return alCons(cc, func() any {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{22, 11, bg}, __th_2)
		}())
	} else {
		t0 := xaBeX64PickGprTemp(forbid)
		tmp0 := xaBeX64FrTmp0(fr)
		return alCons(cc, func() any {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{3, 5, tmp0, t0}, __th_1)
			__th_3 := xaBeX64LoadOpGpr(opA, t0, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeX64LoadOpGpr(opB, 11, locMap, vmap, fr, nil, dataMap, __th_3)
			__th_5 := xaBeX64Emit([]any{22, t0, 11}, __th_4)
			return xaBeX64Emit([]any{2, t0, 5, tmp0}, __th_5)
		}())
	}
}

// Emit an integer comparison into RFLAGS discarding any `test r, r` condition-code remapping.
func xaBeX64EmitCmpFlags(forbid any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return alTail(xaBeX64EmitCmpFlagsCc(nil, forbid, opA, opB, locMap, vmap, fr, dataMap, st))
}

// Emit integer comparison -> 0/1 in d-xloc
func xaBeX64EmitCmpB1(cc any, dXloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeX64OpGprId(dXloc)
	cres := xaBeX64EmitCmpFlagsCc(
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
	if (dg >= 0) {
		__th_1 := st1
		__th_2 := xaBeX64Emit([]any{140, effCc, dg}, __th_1)
		return xaBeX64Emit([]any{141, dg}, __th_2)
	} else {
		__th_1 := st1
		__th_2 := xaBeX64Emit([]any{140, effCc, 11}, __th_1)
		__th_3 := xaBeX64Emit([]any{141, 11}, __th_2)
		return xaBeX64StoreGpr(dXloc, 11, __th_3)
	}
}

// Emit shifts (l.shl=34/57, l.shr=35/58, l.sar=36/67)
func xaBeX64EmitShift(riOp any, rclOp any, skind any, dty any, dstXloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeX64OpGprId(dstXloc)
	isShr := alEqual(skind, "shr")
	isSar := alEqual(skind, "sar")
	if alEq(xaAirVOpTag(opB), alSym("imm-i")) {
		cnt := alMod(xaAirVOpArg1(opB), 64)
		rD := func() any { if (dg >= 0) { return dg }; return 11 }()
		w64P := xaBeX64W64P(dty)
		ag := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
		if (alTruthy(w64P) && (cnt == 0)) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64StoreGpr(dstXloc, rD, __th_2)
		} else if (alTruthy(w64P) &&
			(riOp == 34) &&
			(cnt == 1) &&
			(ag >= 0) &&
			(!(rD == ag)) &&
			(!((ag & 7) == 4))) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{148, rD, ag, ag, 0, 0}, __th_1)
			return xaBeX64StoreGpr(dstXloc, rD, __th_2)
		} else {
			s0 := xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, st)
			s1 := func() any {
				if alTruthy(isShr) {
					return xaBeX64WrapRegWidth(rD, dty, nil, s0)
				} else if alTruthy(isSar) {
					return xaBeX64WrapRegWidth(rD, dty, true, s0)
				} else {
					return s0
				}
			}()
			__th_1 := s1
			__th_2 := xaBeX64Emit([]any{riOp, rD, cnt}, __th_1)
			__th_3 := xaBeX64WrapRegWidth(rD, dty, true, __th_2)
			return xaBeX64StoreGpr(dstXloc, rD, __th_3)
		}
	} else {
		aVarP := alEq(xaAirVOpTag(opA), alSym("var"))
		aXloc := func() any { if alTruthy(aVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }()
		bXloc := xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)
		ag := func() any { if alTruthy(aVarP) { return xaBeX64OpGprId(aXloc) }; return -1 }()
		bg := xaBeX64OpGprId(bXloc)
		if ((dg >= 0) && (!(dg == 1))) {
			st1 := func() any {
				if ((ag == 1) && (bg == dg)) {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{1, 11, dg}, __th_1)
					__th_3 := xaBeX64Emit([]any{1, dg, 1}, __th_2)
					return xaBeX64Emit([]any{1, 1, 11}, __th_3)
				} else if (ag == 1) {
					__th_1 := st
					__th_2 := xaBeX64LoadOpGpr(opA, dg, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeX64LoadGpr(bXloc, 1, __th_2)
				} else {
					__th_1 := st
					__th_2 := xaBeX64LoadGpr(bXloc, 1, __th_1)
					return xaBeX64LoadOpGpr(opA, dg, locMap, vmap, fr, nil, dataMap, __th_2)
				}
			}()
			st1b := func() any {
				if alTruthy(isShr) {
					return xaBeX64WrapRegWidth(dg, dty, nil, st1)
				} else if alTruthy(isSar) {
					return xaBeX64WrapRegWidth(dg, dty, true, st1)
				} else {
					return st1
				}
			}()
			__th_1 := st1b
			__th_2 := xaBeX64Emit([]any{rclOp, dg}, __th_1)
			return xaBeX64WrapRegWidth(dg, dty, true, __th_2)
		} else {
			st1 := func() any {
				if (ag == 1) {
					__th_1 := st
					__th_2 := xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeX64LoadGpr(bXloc, 1, __th_2)
				} else {
					__th_1 := st
					__th_2 := xaBeX64LoadGpr(bXloc, 1, __th_1)
					return xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, __th_2)
				}
			}()
			st1b := func() any {
				if alTruthy(isShr) {
					return xaBeX64WrapRegWidth(11, dty, nil, st1)
				} else if alTruthy(isSar) {
					return xaBeX64WrapRegWidth(11, dty, true, st1)
				} else {
					return st1
				}
			}()
			st2 := func() any {
				__th_1 := st1b
				__th_2 := xaBeX64Emit([]any{rclOp, 11}, __th_1)
				return xaBeX64WrapRegWidth(11, dty, true, __th_2)
			}()
			return xaBeX64StoreGpr(dstXloc, 11, st2)
		}
	}
}

// Emit signed/unsigned div/rem (opstr: l.sdiv/l.udiv/l.srem/l.urem)
// Narrow and sign- or zero-extend a GPR to match sub-64-bit AIR integer widths (i8, i16, i32).
func xaBeX64WrapRegWidth(reg any, wty any, signedP any, st any) any {
	if alEqual(wty, "i8") {
		if alTruthy(signedP) {
			return xaBeX64Emit([]any{145, 8, reg, reg}, st)
		} else {
			return xaBeX64Emit([]any{31, reg, 255}, st)
		}
	} else if alEqual(wty, "i16") {
		if alTruthy(signedP) {
			return xaBeX64Emit([]any{145, 16, reg, reg}, st)
		} else {
			return xaBeX64Emit([]any{31, reg, 65535}, st)
		}
	} else if alEqual(wty, "i32") {
		if alTruthy(signedP) {
			return xaBeX64Emit([]any{145, 32, reg, reg}, st)
		} else {
			return xaBeX64Emit([]any{56, reg, reg}, st)
		}
	} else {
		return st
	}
}

// Lower signed/unsigned division and remainder with explicit zero-divisor trap (rt_div_zero)
// and signed INT64_MIN / -1 overflow guard so x86-64 idiv never raises #DE.
// Signed/unsigned div/rem (`l.sdiv`/`l.udiv`/`l.srem`/`l.urem`) with div-by-zero trap (skipped when `(attr nz t)`),
// 32-bit `div r32` fast path when `(attr u32 t)` proves operands in `[0, 2^32-1]`, and INT64_MIN/-1 guard
// (skipped when numerator is a known non-INT64_MIN immediate).
func xaBeX64EmitDivrem(opstr any, d0Ty any, dstXloc any, opA any, opB any, attrs any, locMap any, vmap any, fr any, dataMap any, st any) any {
	signedP := (alEqual(opstr, "l.sdiv") || alEqual(opstr, "l.srem"))
	remP := (alEqual(opstr, "l.srem") || alEqual(opstr, "l.urem"))
	nzP := xaBeX64AttrFlagP(attrs, "nz")
	wty := alStr(d0Ty)
	u32P := alAnd(
		(!alTruthy(signedP)),
		func() any {
			return alAnd(
				(!alTruthy(remP)),
				func() any {
					return alAnd(alEqual(wty, "i64"), func() any { return xaBeX64AttrFlagP(attrs, "u32") })
				},
			)
		},
	)
	st0 := func() any {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(opB, 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64LoadOpGpr(opA, 0, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeX64WrapRegWidth(11, wty, signedP, __th_3)
		return xaBeX64WrapRegWidth(0, wty, signedP, __th_4)
	}()
	st1 := func() any {
		if alTruthy(nzP) {
			return st0
		} else {
			lzR := xaBeX64NewLbl(".Ldivz_", st0)
			ldivz := alHead(lzR)
			__th_1 := alTail(lzR)
			__th_2 := xaBeX64Emit([]any{28, 11, 11}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "e", ldivz}, __th_2)
			__th_4 := xaBeX64EmitCold([]any{0, ldivz}, __th_3)
			return xaBeX64EmitTrapCallCold("rt_div_zero", fr, __th_4)
		}
	}()
	if alTruthy(signedP) {
		return xaBeX64EmitDivremSigned(remP, wty, dstXloc, opA, st1)
	} else {
		resR := func() any { if alTruthy(remP) { return 2 }; return 0 }()
		st2 := func() any {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{163, 2, 2}, __th_1)
			__th_3 := xaBeX64Emit([]any{func() any { if alTruthy(u32P) { return 238 }; return 65 }(), 11}, __th_2)
			return xaBeX64WrapRegWidth(resR, wty, true, __th_3)
		}()
		return xaBeX64StoreGpr(dstXloc, resR, st2)
	}
}

// Compute byte address (base + off) into `addr-reg`
func xaBeX64EmitAddrAdd(addrReg any, opBase any, opOff any, locMap any, vmap any, fr any, dataMap any, st any) any {
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bXloc := func() any { if alTruthy(bVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) }; return nil }()
	bg := func() any { if alTruthy(bVarP) { return xaBeX64OpGprId(bXloc) }; return -1 }()
	offImmP := alAnd(
		alEq(xaAirVOpTag(opOff), alSym("imm-i")),
		func() any {
			return xaBeX64I32Fits(xaAirVOpArg1(opOff))
		},
	)
	if ((bg >= 0) && alTruthy(offImmP)) {
		imm := xaAirVOpArg1(opOff)
		if (imm == 0) {
			if (addrReg == bg) {
				return st
			} else {
				return xaBeX64Emit([]any{1, addrReg, bg}, st)
			}
		} else {
			return xaBeX64Emit([]any{14, addrReg, bg, imm}, st)
		}
	} else if alTruthy(offImmP) {
		imm := xaAirVOpArg1(opOff)
		if (imm == 0) {
			return xaBeX64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{11, addrReg, imm}, __th_2)
		}
	} else {
		oVarP := alEq(xaAirVOpTag(opOff), alSym("var"))
		oXloc := func() any { if alTruthy(oVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr) }; return nil }()
		og := func() any { if alTruthy(oVarP) { return xaBeX64OpGprId(oXloc) }; return -1 }()
		if ((bg >= 0) && (og >= 0) && ((!((og & 7) == 4)) || (!((bg & 7) == 4)))) {
			swapBo := ((og & 7) == 4)
			lb := func() any { if alTruthy(swapBo) { return og }; return bg }()
			li := func() any { if alTruthy(swapBo) { return bg }; return og }()
			return xaBeX64Emit([]any{148, addrReg, lb, li, 0, 0}, st)
		} else if (alTruthy(oVarP) && (og >= 0) && (!(og == addrReg))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{23, addrReg, og}, __th_2)
		} else if (alTruthy(bVarP) && (bg >= 0) && (!(bg == addrReg))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opOff, addrReg, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{23, addrReg, bg}, __th_2)
		} else {
			t0 := xaBeX64PickGprTemp(func() any { if (bg >= 0) { return []any{addrReg, bg} }; return []any{addrReg} }())
			tmp2 := xaBeX64FrTmp2(fr)
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{3, 5, tmp2, t0}, __th_1)
			__th_3 := xaBeX64LoadOpGpr(opOff, t0, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeX64LoadOpGpr(opBase, addrReg, locMap, vmap, fr, nil, dataMap, __th_3)
			__th_5 := xaBeX64Emit([]any{23, addrReg, t0}, __th_4)
			return xaBeX64Emit([]any{2, t0, 5, tmp2}, __th_5)
		}
	}
}

// Load width `ty` from `[base_reg + disp]` into `dst-xloc` (using `r11` or `t0` if needed)
func xaBeX64LoadFromMem(dstXloc any, ty any, baseReg any, disp any, fr any, st any) any {
	if alEqual(ty, "f64") {
		dx := xaBeX64OpXmmId(dstXloc)
		if (dx >= 0) {
			return xaBeX64Emit([]any{95, dx, baseReg, disp}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{2, 11, baseReg, disp}, __th_1)
			return xaBeX64StoreGpr(dstXloc, 11, __th_2)
		}
	} else if alEqual(ty, "f32") {
		dx := xaBeX64OpXmmId(dstXloc)
		if (dx >= 0) {
			return xaBeX64Emit([]any{114, dx, baseReg, disp}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{135, 11, baseReg, disp}, __th_1)
			return xaBeX64StoreGpr(dstXloc, 11, __th_2)
		}
	} else if alEqual(ty, "b1") {
		dg := xaBeX64OpGprId(dstXloc)
		if (dg >= 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{38, dg, baseReg, disp}, __th_1)
			__th_3 := xaBeX64Emit([]any{28, dg, dg}, __th_2)
			__th_4 := xaBeX64Emit([]any{140, "ne", dg}, __th_3)
			return xaBeX64Emit([]any{141, dg}, __th_4)
		} else {
			t0 := xaBeX64PickGprTemp(nil)
			tmp1 := xaBeX64FrTmp1(fr)
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
			__th_3 := xaBeX64Emit([]any{38, t0, baseReg, disp}, __th_2)
			__th_4 := xaBeX64Emit([]any{28, t0, t0}, __th_3)
			__th_5 := xaBeX64Emit([]any{140, "ne", t0}, __th_4)
			__th_6 := xaBeX64Emit([]any{141, t0}, __th_5)
			__th_7 := xaBeX64StoreGpr(dstXloc, t0, __th_6)
			return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_7)
		}
	} else if alEqual(ty, "i8") {
		dg := xaBeX64OpGprId(dstXloc)
		if (dg >= 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{38, dg, baseReg, disp}, __th_1)
			return xaBeX64WrapRegWidth(dg, "i8", true, __th_2)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{38, 11, baseReg, disp}, __th_1)
			__th_3 := xaBeX64WrapRegWidth(11, "i8", true, __th_2)
			return xaBeX64StoreGpr(dstXloc, 11, __th_3)
		}
	} else if alEqual(ty, "i16") {
		dg := xaBeX64OpGprId(dstXloc)
		if (dg >= 0) {
			return xaBeX64Emit([]any{143, dg, baseReg, disp}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{143, 11, baseReg, disp}, __th_1)
			return xaBeX64StoreGpr(dstXloc, 11, __th_2)
		}
	} else if alEqual(ty, "i32") {
		dg := xaBeX64OpGprId(dstXloc)
		if (dg >= 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{135, dg, baseReg, disp}, __th_1)
			return xaBeX64WrapRegWidth(dg, "i32", true, __th_2)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{135, 11, baseReg, disp}, __th_1)
			__th_3 := xaBeX64WrapRegWidth(11, "i32", true, __th_2)
			return xaBeX64StoreGpr(dstXloc, 11, __th_3)
		}
	} else {
		dg := xaBeX64OpGprId(dstXloc)
		if (dg >= 0) {
			return xaBeX64Emit([]any{2, dg, baseReg, disp}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{2, 11, baseReg, disp}, __th_1)
			return xaBeX64StoreGpr(dstXloc, 11, __th_2)
		}
	}
}

// Clean 16-bit load via movsx (Op 143) or movzx (Op 245, when `zext-p`) r64, word ptr [base+disp].
func xaBeX64LoadI16Safe(dstXloc any, baseReg any, disp any, zextP any, fr any, st any) any {
	dg := xaBeX64OpGprId(dstXloc)
	opc := func() any { if alTruthy(zextP) { return 245 }; return 143 }()
	if (dg >= 0) {
		return xaBeX64Emit([]any{opc, dg, baseReg, disp}, st)
	} else if (!(baseReg == 11)) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{opc, 11, baseReg, disp}, __th_1)
		return xaBeX64StoreGpr(dstXloc, 11, __th_2)
	} else {
		t0 := xaBeX64PickGprTemp([]any{baseReg})
		tmp1 := xaBeX64FrTmp1(fr)
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
		__th_3 := xaBeX64Emit([]any{opc, t0, baseReg, disp}, __th_2)
		__th_4 := xaBeX64StoreGpr(dstXloc, t0, __th_3)
		return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_4)
	}
}

// Single-copy atomic 16-bit load via 8B-aligned qword read (for l.load.acq / l.load.sc)
func xaBeX64LoadI16Atomic(dstXloc any, opBase any, opOff any, zextP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dg := xaBeX64OpGprId(dstXloc)
	needSaveRcx := (!(dg == 1))
	t0 := func() any { if ((dg >= 0) && (!(dg == 1))) { return dg }; return xaBeX64PickGprTemp([]any{1}) }()
	needSaveT0 := (!(dg == t0))
	tmp1 := xaBeX64FrTmp1(fr)
	tmp3 := xaBeX64FrTmp3(fr)
	s0 := func() any { if alTruthy(needSaveRcx) { return xaBeX64Emit([]any{3, 5, tmp1, 1}, st) }; return st }()
	s1 := func() any { if alTruthy(needSaveT0) { return xaBeX64Emit([]any{3, 5, tmp3, t0}, s0) }; return s0 }()
	s2a := func() any {
		__th_1 := s1
		__th_2 := xaBeX64EmitAddrAdd(11, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{1, 1, 11}, __th_2)
		__th_4 := xaBeX64Emit([]any{31, 1, 7}, __th_3)
		__th_5 := xaBeX64Emit([]any{34, 1, 3}, __th_4)
		__th_6 := xaBeX64Emit([]any{31, 11, -8}, __th_5)
		__th_7 := xaBeX64Emit([]any{2, t0, 11, 0}, __th_6)
		__th_8 := xaBeX64Emit([]any{58, t0}, __th_7)
		return xaBeX64Emit([]any{31, t0, 65535}, __th_8)
	}()
	s2 := func() any { if alTruthy(zextP) { return s2a }; return xaBeX64WrapRegWidth(t0, "i16", true, s2a) }()
	s3 := func() any { if alTruthy(needSaveRcx) { return xaBeX64Emit([]any{2, 1, 5, tmp1}, s2) }; return s2 }()
	s4 := xaBeX64StoreGpr(dstXloc, t0, s3)
	if alTruthy(needSaveT0) {
		return xaBeX64Emit([]any{2, t0, 5, tmp3}, s4)
	} else {
		return s4
	}
}

// Lower l.load / l.load.imm / l.load.vol / l.load.acq / l.load.sc, dispatching base+disp32
// direct loads, computed addresses, and single-copy atomic 16-bit loads.
func xaBeX64EmitLoadEx(dstXloc any, args any, dty any, atomP any, zextP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	mty := alStr(func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return dty }())
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opOff := nth(1, rem)
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bXloc := func() any { if alTruthy(bVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) }; return nil }()
	bg := func() any { if alTruthy(bVarP) { return xaBeX64OpGprId(bXloc) }; return -1 }()
	offImmP := alAnd(
		alEq(xaAirVOpTag(opOff), alSym("imm-i")),
		func() any {
			return xaBeX64I32Fits(xaAirVOpArg1(opOff))
		},
	)
	oVarP := alEq(xaAirVOpTag(opOff), alSym("var"))
	og := func() any { if alTruthy(oVarP) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) }; return -1 }()
	dg := xaBeX64OpGprId(dstXloc)
	if (alTruthy(atomP) && alEqual(mty, "i16")) {
		return xaBeX64LoadI16Atomic(dstXloc, opBase, opOff, zextP, locMap, vmap, fr, dataMap, st)
	} else if ((bg >= 0) && alTruthy(offImmP)) {
		disp := xaAirVOpArg1(opOff)
		if (alTruthy(zextP) && alEqual(mty, "i8")) {
			rd := func() any { if (dg >= 0) { return dg }; return 11 }()
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{38, rd, bg, disp}, __th_1)
			return xaBeX64StoreGpr(dstXloc, rd, __th_2)
		} else if (alTruthy(zextP) && alEqual(mty, "i32")) {
			rd := func() any { if (dg >= 0) { return dg }; return 11 }()
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{135, rd, bg, disp}, __th_1)
			return xaBeX64StoreGpr(dstXloc, rd, __th_2)
		} else if alEqual(mty, "i16") {
			return xaBeX64LoadI16Safe(dstXloc, bg, disp, zextP, fr, st)
		} else {
			return xaBeX64LoadFromMem(dstXloc, mty, bg, disp, fr, st)
		}
	} else if ((alEqual(mty, "i8") || alEqual(mty, "b1")) &&
		(alTruthy(xaBeX64SibRegsOkP(bg, og)) || alTruthy(xaBeX64SibRegsOkP(og, bg)))) {
		swapBo := (!(alTruthy(xaBeX64SibRegsOkP(bg, og))))
		sb := func() any { if alTruthy(swapBo) { return og }; return bg }()
		si := func() any { if alTruthy(swapBo) { return bg }; return og }()
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		if alEqual(mty, "b1") {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{40, rd, sb, si}, __th_1)
			__th_3 := xaBeX64Emit([]any{28, rd, rd}, __th_2)
			__th_4 := xaBeX64Emit([]any{140, "ne", rd}, __th_3)
			__th_5 := xaBeX64Emit([]any{141, rd}, __th_4)
			return xaBeX64StoreGpr(dstXloc, rd, __th_5)
		} else if alTruthy(zextP) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{40, rd, sb, si}, __th_1)
			return xaBeX64StoreGpr(dstXloc, rd, __th_2)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{40, rd, sb, si}, __th_1)
			__th_3 := xaBeX64WrapRegWidth(rd, "i8", true, __th_2)
			return xaBeX64StoreGpr(dstXloc, rd, __th_3)
		}
	} else if ((alTruthy(xaBeX64W64P(mty)) ||
			(alTruthy(zextP) && (alEqual(mty, "i16") || alEqual(mty, "i32")))) &&
		(alTruthy(xaBeX64SibRegsOkP(bg, og)) || alTruthy(xaBeX64SibRegsOkP(og, bg)))) {
		swapBo := (!(alTruthy(xaBeX64SibRegsOkP(bg, og))))
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		opc := func() any {
			if alEqual(mty, "i16") {
				return 246
			} else if alEqual(mty, "i32") {
				return 247
			} else {
				return 187
			}
		}()
		__th_1 := st
		__th_2 := xaBeX64Emit(
			[]any{
				opc,
				rd,
				func() any { if alTruthy(swapBo) { return og }; return bg }(),
				func() any { if alTruthy(swapBo) { return bg }; return og }(),
			},
			__th_1,
		)
		return xaBeX64StoreGpr(dstXloc, rd, __th_2)
	} else {
		useT0 := ((dg < 0) && (!(alEqual(mty, "f64"))) && (!(alEqual(mty, "f32"))))
		areg := func() any { if alTruthy(useT0) { return xaBeX64PickGprTemp(nil) }; return 11 }()
		tmp0 := xaBeX64FrTmp0(fr)
		disp := func() any { if alTruthy(offImmP) { return xaAirVOpArg1(opOff) }; return 0 }()
		st0 := func() any { if alTruthy(useT0) { return xaBeX64Emit([]any{3, 5, tmp0, areg}, st) }; return st }()
		st1 := func() any { if alTruthy(offImmP) { return xaBeX64LoadOpGpr(opBase, areg, locMap, vmap, fr, nil, dataMap, st0) }; return xaBeX64EmitAddrAdd(areg, opBase, opOff, locMap, vmap, fr, dataMap, st0) }()
		st2 := func() any {
			if (alTruthy(zextP) && alEqual(mty, "i8")) {
				rd := func() any { if (dg >= 0) { return dg }; return 11 }()
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{38, rd, areg, disp}, __th_1)
				return xaBeX64StoreGpr(dstXloc, rd, __th_2)
			} else if (alTruthy(zextP) && alEqual(mty, "i32")) {
				rd := func() any { if (dg >= 0) { return dg }; return 11 }()
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{135, rd, areg, disp}, __th_1)
				return xaBeX64StoreGpr(dstXloc, rd, __th_2)
			} else if alEqual(mty, "i16") {
				return xaBeX64LoadI16Safe(dstXloc, areg, disp, zextP, fr, st1)
			} else {
				return xaBeX64LoadFromMem(dstXloc, mty, areg, disp, fr, st1)
			}
		}()
		if alTruthy(useT0) {
			return xaBeX64Emit([]any{2, areg, 5, tmp0}, st2)
		} else {
			return st2
		}
	}
}

// Lower `l.load*` without forced zero-extension via `xa-be-x64-emit-load-ex`.
func xaBeX64EmitLoad(dstXloc any, args any, dty any, atomP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeX64EmitLoadEx(dstXloc, args, dty, atomP, nil, locMap, vmap, fr, dataMap, st)
}

// Emit a sequentially-consistent memory barrier via locked `xchg [rbp+tmp2], r11`.
func xaBeX64EmitScFence(fr any, st any) any {
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{4, 11, 0}, __th_1)
	return xaBeX64Emit([]any{73, 5, xaBeX64FrTmp2(fr), 11}, __th_2)
}

// Lower `l.fence`: emit hardware I/O fences via opcode 186 (0=lfence, 1=sfence, 2=mfence) for io-acq/io-rel/io-seq,
// preserving legacy `(ord ...)` lowering otherwise. On x86-64 sfence orders stores only (not a full release fence).
func xaBeX64EmitFence(ins any, args any, fr any, st any) any {
	ioOrd := xaAirVIoFenceOrd(args, xaAirInstAttrs(ins))
	if alEqual(ioOrd, "io-acq") {
		return xaBeX64Emit([]any{186, 0}, st)
	} else if alEqual(ioOrd, "io-rel") {
		return xaBeX64Emit([]any{186, 1}, st)
	} else if alEqual(ioOrd, "io-seq") {
		return xaBeX64Emit([]any{186, 2}, st)
	} else {
		ord := func() any {
			h := xaAirVGetAttr(xaAirInstAttrs(ins), "ord")
			if (h == nil) {
				return "sc"
			} else {
				return alStr(alTail(h))
			}
		}()
		if (alEqual(ord, "sc") || alEqual(ord, "acqrel")) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{4, 11, 0}, __th_1)
			return xaBeX64Emit([]any{73, 5, xaBeX64FrTmp2(fr), 11}, __th_2)
		} else {
			return st
		}
	}
}

// Emit a typed store (f64/f32/b1/i8/i16/i32/i64/val) to [base+disp], using xchg or a
// trailing SC fence when sequential consistency is required.
func xaBeX64StoreToMem(ty any, baseReg any, disp any, opVal any, scP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
	vXloc := func() any { if alTruthy(vVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) }; return nil }()
	vg := func() any { if alTruthy(vVarP) { return xaBeX64OpGprId(vXloc) }; return -1 }()
	vx := func() any { if alTruthy(vVarP) { return xaBeX64OpXmmId(vXloc) }; return -1 }()
	st1 := func() any {
		if alEqual(ty, "f64") {
			if (vx >= 0) {
				return xaBeX64Emit([]any{96, baseReg, disp, vx}, st)
			} else {
				t0 := xaBeX64PickXmmTemp(fr, nil)
				tmp1 := xaBeX64FrTmp1(fr)
				__th_1 := st
				__th_2 := xaBeX64EmitXmmTmpSave(fr, 5, tmp1, t0, __th_1)
				__th_3 := xaBeX64LoadOpXmm(opVal, t0, locMap, vmap, fr, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{96, baseReg, disp, t0}, __th_3)
				return xaBeX64EmitXmmTmpRest(fr, t0, 5, tmp1, __th_4)
			}
		} else if alEqual(ty, "f32") {
			needCvt := ((!alTruthy(vVarP)) && (!(alEq(xaAirVOpTag(opVal), alSym("imm-i")))))
			if ((vx >= 0) && (!alTruthy(needCvt))) {
				return xaBeX64Emit([]any{115, baseReg, disp, vx}, st)
			} else {
				t0 := xaBeX64PickXmmTemp(fr, nil)
				tmp1 := xaBeX64FrTmp1(fr)
				s0 := xaBeX64EmitXmmTmpSave(fr, 5, tmp1, t0, st)
				s1 := xaBeX64LoadOpXmm(opVal, t0, locMap, vmap, fr, dataMap, s0)
				s2 := func() any { if alTruthy(needCvt) { return xaBeX64Emit([]any{117, t0, t0}, s1) }; return s1 }()
				__th_1 := s2
				__th_2 := xaBeX64Emit([]any{115, baseReg, disp, t0}, __th_1)
				return xaBeX64EmitXmmTmpRest(fr, t0, 5, tmp1, __th_2)
			}
		} else if alEqual(ty, "b1") {
			if (!(baseReg == 11)) {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeX64Emit([]any{28, 11, 11}, __th_2)
				__th_4 := xaBeX64Emit([]any{140, "ne", 11}, __th_3)
				__th_5 := xaBeX64Emit([]any{141, 11}, __th_4)
				return xaBeX64Emit([]any{39, baseReg, disp, 11}, __th_5)
			} else {
				t0 := xaBeX64PickGprTemp([]any{baseReg})
				tmp1 := xaBeX64FrTmp1(fr)
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
				__th_3 := xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{28, t0, t0}, __th_3)
				__th_5 := xaBeX64Emit([]any{140, "ne", t0}, __th_4)
				__th_6 := xaBeX64Emit([]any{141, t0}, __th_5)
				__th_7 := xaBeX64Emit([]any{39, baseReg, disp, t0}, __th_6)
				return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_7)
			}
		} else if alEqual(ty, "i8") {
			if (vg >= 0) {
				return xaBeX64Emit([]any{39, baseReg, disp, vg}, st)
			} else if (!(baseReg == 11)) {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{39, baseReg, disp, 11}, __th_2)
			} else {
				t0 := xaBeX64PickGprTemp([]any{baseReg})
				tmp1 := xaBeX64FrTmp1(fr)
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
				__th_3 := xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{39, baseReg, disp, t0}, __th_3)
				return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_4)
			}
		} else if alEqual(ty, "i16") {
			if (vg >= 0) {
				return xaBeX64Emit([]any{144, baseReg, disp, vg}, st)
			} else if (!(baseReg == 11)) {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{144, baseReg, disp, 11}, __th_2)
			} else {
				t0 := xaBeX64PickGprTemp([]any{baseReg})
				tmp1 := xaBeX64FrTmp1(fr)
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
				__th_3 := xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{144, baseReg, disp, t0}, __th_3)
				return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_4)
			}
		} else if alEqual(ty, "i32") {
			if (vg >= 0) {
				return xaBeX64Emit([]any{136, baseReg, disp, vg}, st)
			} else if (!(baseReg == 11)) {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{136, baseReg, disp, 11}, __th_2)
			} else {
				t0 := xaBeX64PickGprTemp([]any{baseReg})
				tmp1 := xaBeX64FrTmp1(fr)
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
				__th_3 := xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{136, baseReg, disp, t0}, __th_3)
				return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_4)
			}
		} else if alTruthy(scP) {
			if (!(baseReg == 11)) {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{73, baseReg, disp, 11}, __th_2)
			} else {
				t0 := xaBeX64PickGprTemp([]any{baseReg})
				tmp1 := xaBeX64FrTmp1(fr)
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
				__th_3 := xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{73, baseReg, disp, t0}, __th_3)
				return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_4)
			}
		} else {
			if (vg >= 0) {
				return xaBeX64Emit([]any{3, baseReg, disp, vg}, st)
			} else {
				imm32 := xaBeX64ConstI32IfOk(opVal, nil, dataMap)
				if (!(imm32 == nil)) {
					return xaBeX64Emit([]any{142, baseReg, disp, imm32}, st)
				} else if (!(baseReg == 11)) {
					__th_1 := st
					__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeX64Emit([]any{3, baseReg, disp, 11}, __th_2)
				} else {
					t0 := xaBeX64PickGprTemp([]any{baseReg})
					tmp1 := xaBeX64FrTmp1(fr)
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{3, 5, tmp1, t0}, __th_1)
					__th_3 := xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
					__th_4 := xaBeX64Emit([]any{3, baseReg, disp, t0}, __th_3)
					return xaBeX64Emit([]any{2, t0, 5, tmp1}, __th_4)
				}
			}
		}
	}()
	if (alTruthy(scP) &&
		(alEqual(ty, "b1") ||
			alEqual(ty, "i8") ||
			alEqual(ty, "i16") ||
			alEqual(ty, "i32") ||
			alEqual(ty, "f32") ||
			alEqual(ty, "f64"))) {
		return xaBeX64EmitScFence(fr, st1)
	} else {
		return st1
	}
}

// Lower l.store / l.store.vol / l.store.rel / l.store.sc using direct [base+disp32] or an address temp.
func xaBeX64EmitStore(args any, scP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opOff := nth(1, rem)
	opVal := nth(2, rem)
	mty := alStr(func() any {
		if alTruthy(hasTy) {
			return xaAirVOpArg1(alHead(args))
		} else if alEq(xaAirVOpTag(opVal), alSym("var")) {
			if (xaAirRaVmapGet(vmap, xaAirVOpArg1(opVal)) == nil) {
				return "i64"
			} else {
				return "val"
			}
		} else {
			return "i64"
		}
	}())
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bXloc := func() any { if alTruthy(bVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr) }; return nil }()
	bg := func() any { if alTruthy(bVarP) { return xaBeX64OpGprId(bXloc) }; return -1 }()
	offImmP := alAnd(
		alEq(xaAirVOpTag(opOff), alSym("imm-i")),
		func() any {
			return xaBeX64I32Fits(xaAirVOpArg1(opOff))
		},
	)
	oVarP := alEq(xaAirVOpTag(opOff), alSym("var"))
	og := func() any { if alTruthy(oVarP) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) }; return -1 }()
	vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
	vXloc := func() any { if alTruthy(vVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) }; return nil }()
	vg := func() any { if alTruthy(vVarP) { return xaBeX64OpGprId(vXloc) }; return -1 }()
	if ((bg >= 0) && alTruthy(offImmP)) {
		return xaBeX64StoreToMem(mty, bg, xaAirVOpArg1(opOff), opVal, scP, locMap, vmap, fr, dataMap, st)
	} else if ((!alTruthy(scP)) &&
		alEqual(mty, "i8") &&
		(alTruthy(xaBeX64SibRegsOkP(bg, og)) || alTruthy(xaBeX64SibRegsOkP(og, bg)))) {
		swapBo := (!(alTruthy(xaBeX64SibRegsOkP(bg, og))))
		sb := func() any { if alTruthy(swapBo) { return og }; return bg }()
		si := func() any { if alTruthy(swapBo) { return bg }; return og }()
		if (vg >= 0) {
			return xaBeX64Emit([]any{41, sb, si, vg}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{41, sb, si, 11}, __th_2)
		}
	} else if ((!alTruthy(scP)) &&
		alTruthy(xaBeX64W64P(mty)) &&
		(alTruthy(xaBeX64SibRegsOkP(bg, og)) || alTruthy(xaBeX64SibRegsOkP(og, bg)))) {
		swapBo := (!(alTruthy(xaBeX64SibRegsOkP(bg, og))))
		sb := func() any { if alTruthy(swapBo) { return og }; return bg }()
		si := func() any { if alTruthy(swapBo) { return bg }; return og }()
		if (vg >= 0) {
			return xaBeX64Emit([]any{188, sb, si, vg}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{188, sb, si, 11}, __th_2)
		}
	} else if ((!alTruthy(scP)) &&
		(!(alEqual(mty, "b1"))) &&
		((vg >= 0) ||
			(alTruthy(xaBeX64W64P(mty)) && (!(xaBeX64ConstI32IfOk(opVal, nil, dataMap) == nil))))) {
		disp := func() any { if alTruthy(offImmP) { return xaAirVOpArg1(opOff) }; return 0 }()
		st1 := func() any { if alTruthy(offImmP) { return xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, st) }; return xaBeX64EmitAddrAdd(11, opBase, opOff, locMap, vmap, fr, dataMap, st) }()
		return xaBeX64StoreToMem(mty, 11, disp, opVal, nil, locMap, vmap, fr, dataMap, st1)
	} else {
		areg := xaBeX64PickGprTemp(func() any { if (vg >= 0) { return []any{vg} }; return nil }())
		tmp0 := xaBeX64FrTmp0(fr)
		disp := func() any { if alTruthy(offImmP) { return xaAirVOpArg1(opOff) }; return 0 }()
		st0 := xaBeX64Emit([]any{3, 5, tmp0, areg}, st)
		st1 := func() any { if alTruthy(offImmP) { return xaBeX64LoadOpGpr(opBase, areg, locMap, vmap, fr, nil, dataMap, st0) }; return xaBeX64EmitAddrAdd(areg, opBase, opOff, locMap, vmap, fr, dataMap, st0) }()
		__th_1 := st1
		__th_2 := xaBeX64StoreToMem(mty, areg, disp, opVal, scP, locMap, vmap, fr, dataMap, __th_1)
		return xaBeX64Emit([]any{2, areg, 5, tmp0}, __th_2)
	}
}

// Compute indexed byte address `base + idx * scale + disp` into areg without clobbering live vregs.
func xaBeX64EmitIdxAddrClean(areg any, opBase any, opIdx any, opSc any, opDisp any, locMap any, vmap any, fr any, dataMap any, st any) any {
	bVarP := alEq(xaAirVOpTag(opBase), alSym("var"))
	bg := func() any { if alTruthy(bVarP) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	scVarP := ((!(opSc == nil)) && alEq(xaAirVOpTag(opSc), alSym("var")))
	sg := func() any { if alTruthy(scVarP) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opSc), locMap, vmap, fr)) }; return -1 }()
	dispVarP := ((!(opDisp == nil)) && alEq(xaAirVOpTag(opDisp), alSym("var")))
	dg := func() any { if alTruthy(dispVarP) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opDisp), locMap, vmap, fr)) }; return -1 }()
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
	dispImmOk := alOr(
		(opDisp == nil),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(opDisp), alSym("imm-i")),
				func() any {
					return xaBeX64I32Fits(xaAirVOpArg1(opDisp))
				},
			)
		},
	)
	dispVal := func() any {
		if (opDisp == nil) {
			return 0
		} else if alTruthy(dispImmOk) {
			return xaAirVOpArg1(opDisp)
		} else {
			return 0
		}
	}()
	lsc := func() any {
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
	useR11T0 := alAnd(
		(!(areg == 11)),
		func() any {
			return alAnd(
				(!(bg == 11)),
				func() any {
					return alAnd(
						(scVal >= 0),
						func() any {
							return alAnd(xaBeX64I32Fits(scVal), func() any { return dispImmOk })
						},
					)
				},
			)
		},
	)
	if ((bg >= 0) && (!(bg == 11)) && (lsc >= 0) && alTruthy(dispImmOk)) {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, __th_1)
		return xaBeX64Emit([]any{148, areg, bg, 11, lsc, dispVal}, __th_2)
	} else {
		forb0 := func() any { if (bg >= 0) { return []any{areg, bg} }; return []any{areg} }()
		forb1 := func() any { if (sg >= 0) { return alCons(sg, forb0) }; return forb0 }()
		forb := func() any { if (dg >= 0) { return alCons(dg, forb1) }; return forb1 }()
		t0 := func() any { if alTruthy(useR11T0) { return 11 }; return xaBeX64PickGprTemp(forb) }()
		tmp1 := xaBeX64FrTmp1(fr)
		st0 := func() any { if alTruthy(useR11T0) { return st }; return xaBeX64Emit([]any{3, 5, tmp1, t0}, st) }()
		st1 := xaBeX64LoadOpGpr(opIdx, t0, locMap, vmap, fr, nil, dataMap, st0)
		st2 := func() any {
			if (scVal == 1) {
				return st1
			} else if (scVal == 2) {
				return xaBeX64Emit([]any{34, t0, 1}, st1)
			} else if (scVal == 4) {
				return xaBeX64Emit([]any{34, t0, 2}, st1)
			} else if (scVal == 8) {
				return xaBeX64Emit([]any{34, t0, 3}, st1)
			} else if ((scVal >= 0) && alTruthy(xaBeX64I32Fits(scVal))) {
				return xaBeX64Emit([]any{77, t0, t0, scVal}, st1)
			} else {
				__th_1 := st1
				__th_2 := xaBeX64LoadOpGpr(opSc, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{37, t0, 11}, __th_2)
			}
		}()
		st3 := func() any {
			if ((!(opDisp == nil)) && (!alTruthy(dispImmOk))) {
				__th_1 := st2
				__th_2 := xaBeX64LoadOpGpr(opDisp, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{23, t0, 11}, __th_2)
			} else {
				return st2
			}
		}()
		st4 := func() any {
			__th_1 := st3
			__th_2 := xaBeX64LoadOpGpr(opBase, areg, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{23, areg, t0}, __th_2)
		}()
		st5 := func() any { if (alTruthy(dispImmOk) && (!(dispVal == 0))) { return xaBeX64Emit([]any{11, areg, dispVal}, st4) }; return st4 }()
		if alTruthy(useR11T0) {
			return st5
		} else {
			return xaBeX64Emit([]any{2, t0, 5, tmp1}, st5)
		}
	}
}

// Extract an optional disp32 displacement for x86-64 SIB addressing, or nil if dynamic/out-of-range.
func xaBeX64SibDispVal(opDisp any) any {
	if (opDisp == nil) {
		return 0
	} else if (alEq(xaAirVOpTag(opDisp), alSym("imm-i")) && alTruthy(xaBeX64I32Fits(xaAirVOpArg1(opDisp)))) {
		return xaAirVOpArg1(opDisp)
	} else {
		return nil
	}
}

// Extract an immediate index scale factor (default 8 when omitted), or -1 if dynamic.
func xaBeX64ImmScale(opSc any) any {
	if (opSc == nil) {
		return 8
	} else if alEq(xaAirVOpTag(opSc), alSym("imm-i")) {
		return xaAirVOpArg1(opSc)
	} else {
		return -1
	}
}

// Verify base/index GPRs are valid for direct x86-64 SIB encoding (rejecting r11 scratch and an rsp index).
func xaBeX64SibRegsOkP(bg any, ig any) any {
	return ((bg >= 0) && (!(bg == 11)) && (ig >= 0) && (!(ig == 11)) && (!(ig == 4)))
}

// Whether an immediate index scale has a register-only address form in xa-be-x64-emit-lea-scaled.
func xaBeX64LeaScaleP(sc any) any {
	return ((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8) || (sc == 16))
}

// r11 = bg + ig * sc for register-resident base and index (one lea-sib; scale 16 doubles the index first), so an
// indexed f64/f32 access needs no saved temporary.
func xaBeX64EmitLeaScaled(bg any, ig any, sc any, st any) any {
	if (sc == 16) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{148, 11, ig, ig, 0, 0}, __th_1)
		return xaBeX64Emit([]any{148, 11, bg, 11, 3, 0}, __th_2)
	} else {
		return xaBeX64Emit(
			[]any{
				148,
				11,
				bg,
				ig,
				func() any {
					if (sc == 1) {
						return 0
					} else if (sc == 2) {
						return 1
					} else if (sc == 4) {
						return 2
					} else {
						return 3
					}
				}(),
				0,
			},
			st,
		)
	}
}

// Lower indexed l.loadx using direct x86-64 SIB loads (scales 1/4/8) when legal, else clean address calc.
func xaBeX64EmitLoadxEx(dstXloc any, args any, dty any, zextP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	mty := alStr(func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return dty }())
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opIdx := nth(1, rem)
	nrem := xaListLen(rem)
	opSc := func() any { if (nrem >= 3) { return nth(2, rem) }; return nil }()
	opDisp := func() any { if (nrem >= 4) { return nth(3, rem) }; return nil }()
	dg := xaBeX64OpGprId(dstXloc)
	bg := func() any { if alEq(xaAirVOpTag(opBase), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	ig := func() any { if alEq(xaAirVOpTag(opIdx), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr)) }; return -1 }()
	scVal := xaBeX64ImmScale(opSc)
	dispVal := xaBeX64SibDispVal(opDisp)
	sibBoth := xaBeX64SibRegsOkP(bg, ig)
	sibLoadIdx := ((!alTruthy(sibBoth)) && (bg >= 0) && (!(bg == 11)) && (ig < 0))
	sibLoadBase := ((!alTruthy(sibBoth)) && (bg < 0) && (ig >= 0) && (!(ig == 11)) && (!((ig & 7) == 4)))
	sibOk := alAnd(
		(!(dispVal == nil)),
		func() any {
			return alOr(sibBoth, func() any { return alOr(sibLoadIdx, func() any { return sibLoadBase }) })
		},
	)
	sibB := func() any { if alTruthy(sibLoadBase) { return 11 }; return bg }()
	sibI := func() any { if alTruthy(sibLoadIdx) { return 11 }; return ig }()
	if (alTruthy(sibOk) &&
		(scVal == 8) &&
		(alEqual(mty, "i64") || alEqual(mty, "val") || alEqual(mty, "ptr"))) {
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		st0 := func() any {
			if alTruthy(sibLoadIdx) {
				return xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, st)
			} else if alTruthy(sibLoadBase) {
				return xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, st)
			} else {
				return st
			}
		}()
		__th_1 := st0
		__th_2 := xaBeX64Emit(
			func() any { if (dispVal == 0) { return []any{44, rd, sibB, sibI} }; return []any{44, rd, sibB, sibI, dispVal} }(),
			__th_1,
		)
		return xaBeX64StoreGpr(dstXloc, rd, __th_2)
	} else if (alTruthy(sibOk) && (scVal == 1) && alTruthy(xaBeX64W64P(mty))) {
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		st0 := func() any {
			if alTruthy(sibLoadIdx) {
				return xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, st)
			} else if alTruthy(sibLoadBase) {
				return xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, st)
			} else {
				return st
			}
		}()
		__th_1 := st0
		__th_2 := xaBeX64Emit(
			func() any { if (dispVal == 0) { return []any{187, rd, sibB, sibI} }; return []any{187, rd, sibB, sibI, dispVal} }(),
			__th_1,
		)
		return xaBeX64StoreGpr(dstXloc, rd, __th_2)
	} else if (alTruthy(sibOk) && (scVal == 4) && alEqual(mty, "i32")) {
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		opc := func() any { if alTruthy(zextP) { return 42 }; return 120 }()
		st0 := func() any {
			if alTruthy(sibLoadIdx) {
				return xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, st)
			} else if alTruthy(sibLoadBase) {
				return xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, st)
			} else {
				return st
			}
		}()
		__th_1 := st0
		__th_2 := xaBeX64Emit(
			func() any { if (dispVal == 0) { return []any{opc, rd, sibB, sibI} }; return []any{opc, rd, sibB, sibI, dispVal} }(),
			__th_1,
		)
		return xaBeX64StoreGpr(dstXloc, rd, __th_2)
	} else if (alTruthy(sibOk) &&
		(scVal == 1) &&
		(alEqual(mty, "i32") || (alTruthy(zextP) && alEqual(mty, "i16")))) {
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		opc := func() any { if alEqual(mty, "i16") { return 246 }; return 247 }()
		st0 := func() any {
			if alTruthy(sibLoadIdx) {
				return xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, st)
			} else if alTruthy(sibLoadBase) {
				return xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, st)
			} else {
				return st
			}
		}()
		st1 := xaBeX64Emit(
			func() any { if (dispVal == 0) { return []any{opc, rd, sibB, sibI} }; return []any{opc, rd, sibB, sibI, dispVal} }(),
			st0,
		)
		st2 := func() any { if alTruthy(zextP) { return st1 }; return xaBeX64WrapRegWidth(rd, "i32", true, st1) }()
		return xaBeX64StoreGpr(dstXloc, rd, st2)
	} else if (alTruthy(sibOk) && (scVal == 1) && alEqual(mty, "i8")) {
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		st0 := func() any {
			if alTruthy(sibLoadIdx) {
				return xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, st)
			} else if alTruthy(sibLoadBase) {
				return xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, st)
			} else {
				return st
			}
		}()
		if alTruthy(zextP) {
			__th_1 := st0
			__th_2 := xaBeX64Emit(
				func() any { if (dispVal == 0) { return []any{40, rd, sibB, sibI} }; return []any{40, rd, sibB, sibI, dispVal} }(),
				__th_1,
			)
			return xaBeX64StoreGpr(dstXloc, rd, __th_2)
		} else {
			__th_1 := st0
			__th_2 := xaBeX64Emit(
				func() any { if (dispVal == 0) { return []any{40, rd, sibB, sibI} }; return []any{40, rd, sibB, sibI, dispVal} }(),
				__th_1,
			)
			__th_3 := xaBeX64WrapRegWidth(rd, "i8", true, __th_2)
			return xaBeX64StoreGpr(dstXloc, rd, __th_3)
		}
	} else if (alTruthy(sibOk) && (scVal == 1) && alEqual(mty, "b1") && (dg >= 0)) {
		st0 := func() any {
			if alTruthy(sibLoadIdx) {
				return xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, st)
			} else if alTruthy(sibLoadBase) {
				return xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, st)
			} else {
				return st
			}
		}()
		__th_1 := st0
		__th_2 := xaBeX64Emit(
			func() any { if (dispVal == 0) { return []any{40, dg, sibB, sibI} }; return []any{40, dg, sibB, sibI, dispVal} }(),
			__th_1,
		)
		__th_3 := xaBeX64Emit([]any{28, dg, dg}, __th_2)
		__th_4 := xaBeX64Emit([]any{140, "ne", dg}, __th_3)
		return xaBeX64Emit([]any{141, dg}, __th_4)
	} else if ((alEqual(mty, "f64") || alEqual(mty, "f32")) &&
		alTruthy(sibBoth) &&
		(!(dispVal == nil)) &&
		(xaBeX64OpXmmId(dstXloc) >= 0) &&
		((scVal == 1) || (scVal == 2) || (scVal == 4) || (scVal == 8))) {
		return xaBeX64Emit(
			[]any{
				func() any { if alEqual(mty, "f64") { return 196 }; return 197 }(),
				xaBeX64OpXmmId(dstXloc),
				bg,
				ig,
				dispVal,
				func() any {
					if (scVal == 1) {
						return 0
					} else if (scVal == 2) {
						return 1
					} else if (scVal == 4) {
						return 2
					} else {
						return 3
					}
				}(),
			},
			st,
		)
	} else if ((alEqual(mty, "f64") || alEqual(mty, "f32")) &&
		alTruthy(sibBoth) &&
		(!(dispVal == nil)) &&
		alTruthy(xaBeX64LeaScaleP(scVal))) {
		return xaBeX64LoadFromMem(dstXloc, mty, 11, dispVal, fr, xaBeX64EmitLeaScaled(bg, ig, scVal, st))
	} else {
		useT0 := ((dg < 0) && (!(alEqual(mty, "f64"))) && (!(alEqual(mty, "f32"))))
		areg := func() any { if alTruthy(useT0) { return xaBeX64PickGprTemp(nil) }; return 11 }()
		tmp0 := xaBeX64FrTmp0(fr)
		st0 := func() any { if alTruthy(useT0) { return xaBeX64Emit([]any{3, 5, tmp0, areg}, st) }; return st }()
		lsh := func() any {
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
		st1 := func() any { if ((!alTruthy(useT0)) && alTruthy(sibBoth) && (!(dispVal == nil)) && (lsh >= 0)) { return xaBeX64Emit([]any{148, 11, bg, ig, lsh, dispVal}, st0) }; return xaBeX64EmitIdxAddrClean(areg, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, st0) }()
		st2 := func() any {
			if (alTruthy(zextP) && alEqual(mty, "i8")) {
				rd := func() any { if (dg >= 0) { return dg }; return 11 }()
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{38, rd, areg, 0}, __th_1)
				return xaBeX64StoreGpr(dstXloc, rd, __th_2)
			} else if (alTruthy(zextP) && alEqual(mty, "i32")) {
				rd := func() any { if (dg >= 0) { return dg }; return 11 }()
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{135, rd, areg, 0}, __th_1)
				return xaBeX64StoreGpr(dstXloc, rd, __th_2)
			} else if alEqual(mty, "i16") {
				return xaBeX64LoadI16Safe(dstXloc, areg, 0, zextP, fr, st1)
			} else {
				return xaBeX64LoadFromMem(dstXloc, mty, areg, 0, fr, st1)
			}
		}()
		if alTruthy(useT0) {
			return xaBeX64Emit([]any{2, areg, 5, tmp0}, st2)
		} else {
			return st2
		}
	}
}

