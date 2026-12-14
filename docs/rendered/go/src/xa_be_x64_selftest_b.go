// [Alien pure view (go) | 107 fns, 0 structs | 0 effectful]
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

// Emit nil-fill (tagged 7) for all M counted GC slots [rbp-16 .. rbp-8*(M+1)] in one non-allocating block.
func xaBeX64TrampNilSlots(idx any, m any, acc any) any {
	if (idx >= m) {
		return acc
	} else {
		return xaBeX64TrampNilSlots(
			alWrap((idx + 1)),
			m,
			alCons([]any{142, 5, alWrap((-16 - alWrap((idx * 8)))), 7}, acc),
		)
	}
}

// Save a list of TC offsets into [rbp + base-off - idx*8] onto reversed IR accumulator.
func xaBeX64TrampSaveTc(offs any, idx any, baseOff any, acc any) any {
	if (offs == nil) {
		return acc
	} else {
		tcOff := alHead(offs)
		slotOff := alWrap((baseOff - alWrap((idx * 8))))
		__th_1 := acc
		__th_2 := alCons([]any{70, 11, tcOff}, __th_1)
		__th_3 := alCons([]any{3, 5, slotOff, 11}, __th_2)
		return xaBeX64TrampSaveTc(alTail(offs), alWrap((idx + 1)), baseOff, __th_3)
	}
}

// Restore a list of TC offsets from [rbp + base-off - idx*8] onto reversed IR accumulator.
func xaBeX64TrampRestoreTc(offs any, idx any, baseOff any, acc any) any {
	if (offs == nil) {
		return acc
	} else {
		tcOff := alHead(offs)
		slotOff := alWrap((baseOff - alWrap((idx * 8))))
		__th_1 := acc
		__th_2 := alCons([]any{2, 11, 5, slotOff}, __th_1)
		__th_3 := alCons([]any{71, tcOff, 11}, __th_2)
		return xaBeX64TrampRestoreTc(alTail(offs), alWrap((idx + 1)), baseOff, __th_3)
	}
}

// Emit host gs: restoration sequence (restoring previous TC[70032] and host old_gs) using r10 = outer_c_rsp;
// skips wrgsbase / arch_prctl when old_gs == tc (already installed).
func xaBeX64TrampEmitGsRestore(lprctl any, ldone any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{2, 11, 10, 128}, __th_1)
	__th_3 := alCons([]any{71, 70032, 11}, __th_2)
	__th_4 := alCons([]any{2, 6, 10, 112}, __th_3)
	__th_5 := alCons([]any{2, 11, 10, 120}, __th_4)
	__th_6 := alCons([]any{22, 6, 11}, __th_5)
	__th_7 := alCons([]any{5, "e", ldone}, __th_6)
	__th_8 := alCons([]any{16, 11, "rt_has_fsgsbase"}, __th_7)
	__th_9 := alCons([]any{10, 11, 0}, __th_8)
	__th_10 := alCons([]any{5, "e", lprctl}, __th_9)
	__th_11 := alCons([]any{178, 6}, __th_10)
	__th_12 := alCons([]any{7, ldone}, __th_11)
	__th_13 := alCons([]any{0, lprctl}, __th_12)
	__th_14 := alCons([]any{4, 0, 158}, __th_13)
	__th_15 := alCons([]any{4, 7, 4097}, __th_14)
	__th_16 := alCons([]any{53}, __th_15)
	return alCons([]any{0, ldone}, __th_16)
}

// Save only the incoming C GPR argument registers (0..ngpr-1) into [rsp + 0..40].
func xaBeX64TrampSaveGprs(i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		reg := nth(i, []any{7, 6, 2, 1, 8, 9})
		return xaBeX64TrampSaveGprs(alWrap((i + 1)), n, alCons([]any{3, 4, alWrap((i * 8)), reg}, acc))
	}
}

// Save only the incoming C XMM argument registers (0..nfpr-1) into [rsp + 48..104].
func xaBeX64TrampSaveFprs(i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeX64TrampSaveFprs(
			alWrap((i + 1)),
			n,
			alCons([]any{96, 4, alWrap((48 + alWrap((i * 8)))), i}, acc),
		)
	}
}

// Accumulate 61-bit fixnum range failures for i64/int/u64/c-ptr leaf-entry C arguments into r11 without
// branching per argument; all C argument registers remain intact until the single guard branch completes.
// local
func xaBeX64TrampLeafCntI64(params any, n any) any {
	if (params == nil) {
		return n
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		return xaBeX64TrampLeafCntI64(
			alTail(params),
			func() any { if (alEqual(fty, "i64") || alEqual(fty, "int")) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// local
func xaBeX64TrampLeafChkLoop(params any, gi any, useBias any, lslow any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		reg := nth(gi, []any{7, 6, 2, 1, 8, 9})
		if (alTruthy(useBias) && (alEqual(fty, "i64") || alEqual(fty, "int"))) {
			__th_1 := acc
			__th_2 := alCons([]any{148, 0, reg, 10, 0, 0}, __th_1)
			__th_3 := alCons([]any{35, 0, 61}, __th_2)
			__th_4 := alCons([]any{25, 11, 0}, __th_3)
			return xaBeX64TrampLeafChkLoop(alTail(params), alWrap((gi + 1)), useBias, lslow, __th_4)
		} else if (alEqual(fty, "i64") || alEqual(fty, "int")) {
			__th_1 := acc
			__th_2 := alCons([]any{1, 0, reg}, __th_1)
			__th_3 := alCons([]any{34, 0, 3}, __th_2)
			__th_4 := alCons([]any{36, 0, 3}, __th_3)
			__th_5 := alCons([]any{27, 0, reg}, __th_4)
			__th_6 := alCons([]any{25, 11, 0}, __th_5)
			return xaBeX64TrampLeafChkLoop(alTail(params), alWrap((gi + 1)), useBias, lslow, __th_6)
		} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr")) {
			__th_1 := acc
			__th_2 := alCons([]any{1, 0, reg}, __th_1)
			__th_3 := alCons([]any{35, 0, 60}, __th_2)
			__th_4 := alCons([]any{25, 11, 0}, __th_3)
			return xaBeX64TrampLeafChkLoop(alTail(params), alWrap((gi + 1)), useBias, lslow, __th_4)
		} else {
			return xaBeX64TrampLeafChkLoop(alTail(params), alWrap((gi + 1)), useBias, lslow, acc)
		}
	}
}

func xaBeX64TrampLeafChkArgs(params any, gi any, lslow any, acc any) any {
	useBias := ((gi == 0) && (xaBeX64TrampLeafCntI64(params, 0) >= 2))
	acc0 := func() any { if alTruthy(useBias) { return alCons([]any{4, 10, 1152921504606846976}, acc) }; return acc }()
	return xaBeX64TrampLeafChkLoop(params, gi, useBias, lslow, acc0)
}

// Tag range-checked leaf-entry C scalar arguments in place in the SysV GPRs (rdi..r9) exactly as the general
// trampoline marshals them: integers become x << 3 fixnums (i32 sign- and u32 zero-extended from the low 32 bits),
// a C _Bool becomes nil/t from its low byte only (r10/r11 scratch).
func xaBeX64TrampLeafTagArgs(params any, gi any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		reg := nth(gi, []any{7, 6, 2, 1, 8, 9})
		if (alEqual(fty, "i64") || alEqual(fty, "int") || alEqual(fty, "u64") || alEqual(fty, "c-ptr")) {
			return xaBeX64TrampLeafTagArgs(alTail(params), alWrap((gi + 1)), alCons([]any{34, reg, 3}, acc))
		} else if alEqual(fty, "i32") {
			__th_1 := acc
			__th_2 := alCons([]any{145, 32, reg, reg}, __th_1)
			__th_3 := alCons([]any{34, reg, 3}, __th_2)
			return xaBeX64TrampLeafTagArgs(alTail(params), alWrap((gi + 1)), __th_3)
		} else if alEqual(fty, "u32") {
			__th_1 := acc
			__th_2 := alCons([]any{56, reg, reg}, __th_1)
			__th_3 := alCons([]any{34, reg, 3}, __th_2)
			return xaBeX64TrampLeafTagArgs(alTail(params), alWrap((gi + 1)), __th_3)
		} else if alEqual(fty, "bool") {
			__th_1 := acc
			__th_2 := alCons([]any{141, reg}, __th_1)
			__th_3 := alCons([]any{28, reg, reg}, __th_2)
			__th_4 := alCons([]any{4, 11, 7}, __th_3)
			__th_5 := alCons([]any{16, 10, "rt_val_t"}, __th_4)
			__th_6 := alCons([]any{76, "ne", 11, 10}, __th_5)
			__th_7 := alCons([]any{1, reg, 11}, __th_6)
			return xaBeX64TrampLeafTagArgs(alTail(params), alWrap((gi + 1)), __th_7)
		} else {
			panic(alCat("xa-be-x64-tramp-leaf-tag-args: unsupported type: ", fty))
		}
	}
}

// Load marshaled Alien val arguments from GC slots [rbp - 16 - idx*8] into Alien SysV GPR arg registers (and gs:[512..] if >6 args).
func xaBeX64TrampLoadAlienArgs(idx any, n any, acc any) any {
	if (idx >= n) {
		if (n > 6) {
			return alCons([]any{150, 200, alWrap((n - 6))}, acc)
		} else {
			return acc
		}
	} else {
		slotOff := alWrap((-16 - alWrap((idx * 8))))
		if (idx < 6) {
			reg := nth(idx, []any{7, 6, 2, 1, 8, 9})
			return xaBeX64TrampLoadAlienArgs(alWrap((idx + 1)), n, alCons([]any{2, reg, 5, slotOff}, acc))
		} else {
			exOff := alWrap((512 + alWrap((alWrap((idx - 6)) * 8))))
			__th_1 := acc
			__th_2 := alCons([]any{2, 11, 5, slotOff}, __th_1)
			__th_3 := alCons([]any{71, exOff, 11}, __th_2)
			return xaBeX64TrampLoadAlienArgs(alWrap((idx + 1)), n, __th_3)
		}
	}
}

// Emit return-value unmarshaling from GC slot [rbp - 16] into C-side save slot [outer_c_rsp + 0],
// inlining the fixnum fast path for i64/int/u64/c-ptr returns.
func xaBeX64TrampUnmarshalRet(retTy any, outerOff any, cSym any, acc any) any {
	if alEqual(retTy, "void") {
		return acc
	} else if (alEqual(retTy, "i64") || alEqual(retTy, "int")) {
		lSl := alCat(".Ltramp_ri64s_", cSym)
		lDn := alCat(".Ltramp_ri64d_", cSym)
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{1, 11, 7}, __th_2)
		__th_4 := alCons([]any{4, 10, 7}, __th_3)
		__th_5 := alCons([]any{28, 11, 10}, __th_4)
		__th_6 := alCons([]any{5, "ne", lSl}, __th_5)
		__th_7 := alCons([]any{1, 0, 7}, __th_6)
		__th_8 := alCons([]any{36, 0, 3}, __th_7)
		__th_9 := alCons([]any{7, lDn}, __th_8)
		__th_10 := alCons([]any{0, lSl}, __th_9)
		__th_11 := alCons([]any{9, "rt_ffi_val_to_i64"}, __th_10)
		__th_12 := alCons([]any{0, lDn}, __th_11)
		__th_13 := alCons([]any{2, 10, 5, outerOff}, __th_12)
		return alCons([]any{3, 10, 0, 0}, __th_13)
	} else if (alEqual(retTy, "u64") || alEqual(retTy, "c-ptr")) {
		lSl := alCat(".Ltramp_ru64s_", cSym)
		lDn := alCat(".Ltramp_ru64d_", cSym)
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{1, 11, 7}, __th_2)
		__th_4 := alCons([]any{4, 10, 7}, __th_3)
		__th_5 := alCons([]any{28, 11, 10}, __th_4)
		__th_6 := alCons([]any{5, "ne", lSl}, __th_5)
		__th_7 := alCons([]any{10, 7, 0}, __th_6)
		__th_8 := alCons([]any{5, "l", lSl}, __th_7)
		__th_9 := alCons([]any{1, 0, 7}, __th_8)
		__th_10 := alCons([]any{36, 0, 3}, __th_9)
		__th_11 := alCons([]any{7, lDn}, __th_10)
		__th_12 := alCons([]any{0, lSl}, __th_11)
		__th_13 := alCons([]any{9, "rt_ffi_val_to_u64"}, __th_12)
		__th_14 := alCons([]any{0, lDn}, __th_13)
		__th_15 := alCons([]any{2, 10, 5, outerOff}, __th_14)
		return alCons([]any{3, 10, 0, 0}, __th_15)
	} else if alEqual(retTy, "i32") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_i32"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{3, 10, 0, 0}, __th_4)
	} else if alEqual(retTy, "u32") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_u32"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{3, 10, 0, 0}, __th_4)
	} else if alEqual(retTy, "bool") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 11, 5, -16}, __th_1)
		__th_3 := alCons([]any{10, 11, 7}, __th_2)
		__th_4 := alCons([]any{140, "ne", 0}, __th_3)
		__th_5 := alCons([]any{141, 0}, __th_4)
		__th_6 := alCons([]any{2, 10, 5, outerOff}, __th_5)
		return alCons([]any{3, 10, 0, 0}, __th_6)
	} else if alEqual(retTy, "f64") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_f64"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{96, 10, 0, 0}, __th_4)
	} else if alEqual(retTy, "f32") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_f64"}, __th_2)
		__th_4 := alCons([]any{117, 0, 0}, __th_3)
		__th_5 := alCons([]any{2, 10, 5, outerOff}, __th_4)
		return alCons([]any{115, 10, 0, 0}, __th_5)
	} else {
		panic(alCat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", retTy))
	}
}

// Emit SysV gs: x86-64 C-ABI export trampoline IR by delegating to the unified FFI v2 trampoline.
func xaBeX64EmitExportCTrampLblOpts(exportDecl any, libPfx any, alienFnLbl any) any {
	return xaBeX64EmitExportCTrampSysvV2Err(
		xaFfiExpCSym(exportDecl),
		func() any { if stringp(alienFnLbl) { return alienFnLbl }; return alStr(xaFfiExpAlienFn(exportDecl)) }(),
		xaFfiExpParams(exportDecl),
		alStr(xaFfiExpRet(exportDecl)),
		nil,
		xaFfiExpOnError(exportDecl),
	)
}

// Emit x86-64 C-ABI export trampoline IR for one export-c declaration targeting resolved AIR label alien-fn-lbl.
func xaBeX64EmitExportCTrampLbl(exportDecl any, libPfx any, alienFnLbl any) any {
	return xaBeX64EmitExportCTrampLblOpts(exportDecl, libPfx, alienFnLbl)
}

// Emit x86-64 C-ABI export trampoline IR for one export-c declaration per §§5.3-5.4.
func xaBeX64EmitExportCTramp(exportDecl any, libPfx any) any {
	return xaBeX64EmitExportCTrampLbl(exportDecl, libPfx, alStr(xaFfiExpAlienFn(exportDecl)))
}

// Emit the 13 R2 ext-bytes C-ABI tail-jump wrappers with `--lib-prefix` applied.
func xaBeX64EmitEbLifecycleWrappers(pfx any) any {
	return []any{
		[]any{0, alCat(pfx, "alien_ext_bytes_registry_init")},
		[]any{7, "rt_lib_ext_bytes_registry_init"},
		[]any{0, alCat(pfx, "alien_ext_bytes_bind_registry")},
		[]any{7, "rt_lib_ext_bytes_bind_registry"},
		[]any{0, alCat(pfx, "alien_ext_bytes_disable_host_reg")},
		[]any{7, "rt_lib_ext_bytes_disable_host_reg"},
		[]any{0, alCat(pfx, "alien_ext_bytes_set_va_cap")},
		[]any{7, "rt_lib_ext_bytes_set_va_cap"},
		[]any{0, alCat(pfx, "alien_ext_bytes_va_reserve")},
		[]any{7, "rt_lib_ext_bytes_va_reserve"},
		[]any{0, alCat(pfx, "alien_ext_bytes_va_release")},
		[]any{7, "rt_lib_ext_bytes_va_release"},
		[]any{0, alCat(pfx, "alien_ext_bytes_va_quarantine_raw")},
		[]any{7, "rt_lib_ext_bytes_va_quarantine_raw"},
		[]any{0, alCat(pfx, "alien_ext_bytes_register")},
		[]any{7, "rt_lib_ext_bytes_register"},
		[]any{0, alCat(pfx, "alien_ext_bytes_pin")},
		[]any{7, "rt_lib_ext_bytes_pin"},
		[]any{0, alCat(pfx, "alien_ext_bytes_unpin")},
		[]any{7, "rt_lib_ext_bytes_unpin"},
		[]any{0, alCat(pfx, "alien_ext_bytes_revoke")},
		[]any{7, "rt_lib_ext_bytes_revoke"},
		[]any{0, alCat(pfx, "alien_ext_bytes_force_revoke_tag")},
		[]any{7, "rt_lib_ext_bytes_force_revoke_tag"},
		[]any{0, alCat(pfx, "alien_ext_bytes_force_revoke_thread")},
		[]any{7, "rt_lib_ext_bytes_force_revoke_thread"},
	}
}

// Emit the 5 core C-ABI library lifecycle wrappers (plus 13 R2 ext-bytes wrappers when `eb-p`), `rt_lib_enter`, and `rt_lib_run_init_on_tc`.
func xaBeX64EmitLibLifecycleWrappersOpt(libPfx any, ebP any) any {
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	return xaAppendFast(
		func() any { if alTruthy(ebP) { return xaBeX64EmitEbLifecycleWrappers(pfx) }; return nil }(),
		[]any{
			[]any{0, alCat(pfx, "alien_abi_version")},
			[]any{4, 0, 1},
			[]any{21},
			[]any{0, alCat(pfx, "alien_lib_init")},
			[]any{7, "rt_lib_init"},
			[]any{0, alCat(pfx, "alien_lib_thread_detach")},
			[]any{7, "rt_lib_thread_detach"},
			[]any{0, alCat(pfx, "alien_lib_shutdown")},
			[]any{7, "rt_lib_shutdown"},
			[]any{0, alCat(pfx, "alien_last_error")},
			[]any{7, "rt_lib_last_error"},
			[]any{0, "rt_lib_enter"},
			[]any{12, 4, 8},
			[]any{16, 0, "rt_lib_init_state"},
			[]any{10, 0, 1},
			[]any{5, "ne", ".Lrt_lib_enter_slow"},
			[]any{16, 7, "rt_lib_tc_key"},
			[]any{9, "pthread_getspecific"},
			[]any{28, 0, 0},
			[]any{5, "e", ".Lrt_lib_enter_slow"},
			[]any{0, ".Lrt_lib_enter_got"},
			[]any{16, 11, "rt_has_fsgsbase"},
			[]any{28, 11, 11},
			[]any{5, "e", ".Lrt_lib_enter_prctl"},
			[]any{177, 2},
			[]any{22, 0, 2},
			[]any{5, "e", ".Lrt_lib_enter_gs_done"},
			[]any{178, 0},
			[]any{0, ".Lrt_lib_enter_gs_done"},
			[]any{11, 4, 8},
			[]any{21},
			[]any{0, ".Lrt_lib_enter_slow"},
			[]any{9, "rt_lib_attach_tc_slow"},
			[]any{28, 0, 0},
			[]any{5, "ne", ".Lrt_lib_enter_got"},
			[]any{163, 2, 2},
			[]any{11, 4, 8},
			[]any{21},
			[]any{0, ".Lrt_lib_enter_prctl"},
			[]any{1, 8, 0},
			[]any{12, 4, 16},
			[]any{4, 0, 158},
			[]any{4, 7, 4100},
			[]any{1, 6, 4},
			[]any{53},
			[]any{2, 2, 4, 0},
			[]any{22, 8, 2},
			[]any{5, "e", ".Lrt_lib_enter_prdone"},
			[]any{4, 0, 158},
			[]any{4, 7, 4097},
			[]any{1, 6, 8},
			[]any{53},
			[]any{2, 2, 4, 0},
			[]any{0, ".Lrt_lib_enter_prdone"},
			[]any{1, 0, 8},
			[]any{11, 4, 24},
			[]any{21},
			[]any{0, "rt_lib_run_init_on_tc"},
			[]any{18, 3},
			[]any{18, 5},
			[]any{18, 12},
			[]any{18, 13},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 24},
			[]any{3, 4, 8, 7},
			[]any{16, 11, "rt_has_fsgsbase"},
			[]any{10, 11, 0},
			[]any{5, "e", ".Lrt_init_gs_prctl"},
			[]any{177, 2},
			[]any{3, 4, 0, 2},
			[]any{178, 7},
			[]any{7, ".Lrt_init_gs_done"},
			[]any{0, ".Lrt_init_gs_prctl"},
			[]any{4, 0, 158},
			[]any{4, 7, 4100},
			[]any{1, 6, 4},
			[]any{53},
			[]any{4, 0, 158},
			[]any{4, 7, 4097},
			[]any{2, 6, 4, 8},
			[]any{53},
			[]any{0, ".Lrt_init_gs_done"},
			[]any{2, 2, 4, 0},
			[]any{71, 70032, 2},
			[]any{70, 12, 70016},
			[]any{70, 13, 70024},
			[]any{4, 3, 7},
			[]any{4, 14, 7},
			[]any{4, 15, 7},
			[]any{1, 10, 4},
			[]any{20, 0},
			[]any{1, 5, 4},
			[]any{20, 0},
			[]any{12, 4, 16},
			[]any{3, 5, -16, 10},
			[]any{71, 344, 5},
			[]any{71, 352, 4},
			[]any{15, 11, ".Lrt_init_catch"},
			[]any{71, 360, 11},
			[]any{150, 320, 3},
			[]any{9, "rt_lib_init_globals_on_tc"},
			[]any{71, 70016, 12},
			[]any{71, 70024, 13},
			[]any{2, 10, 5, -16},
			[]any{1, 4, 10},
			[]any{4, 3, 0},
			[]any{7, ".Lrt_init_restore_gs"},
			[]any{0, ".Lrt_init_catch"},
			[]any{4, 3, 7},
			[]any{4, 14, 7},
			[]any{4, 15, 7},
			[]any{1, 7, 0},
			[]any{9, "rt_ffi_set_last_err_val"},
			[]any{4, 7, 0},
			[]any{9, "rt_ffi_cleanup_unwind"},
			[]any{71, 70016, 12},
			[]any{71, 70024, 13},
			[]any{2, 10, 5, -16},
			[]any{1, 4, 10},
			[]any{4, 3, -1},
			[]any{0, ".Lrt_init_restore_gs"},
			[]any{2, 6, 4, 0},
			[]any{16, 11, "rt_has_fsgsbase"},
			[]any{10, 11, 0},
			[]any{5, "e", ".Lrt_init_rs_prctl"},
			[]any{178, 6},
			[]any{7, ".Lrt_init_done"},
			[]any{0, ".Lrt_init_rs_prctl"},
			[]any{4, 0, 158},
			[]any{4, 7, 4097},
			[]any{53},
			[]any{0, ".Lrt_init_done"},
			[]any{1, 0, 3},
			[]any{11, 4, 24},
			[]any{19, 15},
			[]any{19, 14},
			[]any{19, 13},
			[]any{19, 12},
			[]any{19, 5},
			[]any{19, 3},
			[]any{21},
		},
	)
}

// Compatibility wrapper emitting all 18 x86-64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
func xaBeX64EmitLibLifecycleWrappers(libPfx any) any {
	return xaBeX64EmitLibLifecycleWrappersOpt(libPfx, true)
}

// Link a newly started standalone pthread's TC (`rbx`) into `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
func xaBeX64PthreadSaLinkIr() any {
	return []any{
		[]any{3, 3, 70088, 4},
		[]any{15, 11, "rt_sa_thr_lock"},
		[]any{0, ".Lrt_thr_sa_lk1"},
		[]any{4, 0, 1},
		[]any{73, 11, 0, 0},
		[]any{28, 0, 0},
		[]any{5, "e", ".Lrt_thr_sa_in"},
		[]any{75},
		[]any{7, ".Lrt_thr_sa_lk1"},
		[]any{0, ".Lrt_thr_sa_in"},
		[]any{16, 10, "rt_sa_thr_head"},
		[]any{3, 3, 70096, 10},
		[]any{142, 3, 70104, 0},
		[]any{28, 10, 10},
		[]any{5, "e", ".Lrt_thr_sa_h1"},
		[]any{3, 10, 70104, 3},
		[]any{0, ".Lrt_thr_sa_h1"},
		[]any{17, "rt_sa_thr_head", 3},
		[]any{142, 11, 0, 0},
	}
}

// Unlink an exiting standalone pthread's TC (`rbx`) from `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
func xaBeX64PthreadSaUnlinkIr() any {
	return []any{
		[]any{15, 11, "rt_sa_thr_lock"},
		[]any{0, ".Lrt_thr_sa_lk2"},
		[]any{4, 0, 1},
		[]any{73, 11, 0, 0},
		[]any{28, 0, 0},
		[]any{5, "e", ".Lrt_thr_sa_out"},
		[]any{75},
		[]any{7, ".Lrt_thr_sa_lk2"},
		[]any{0, ".Lrt_thr_sa_out"},
		[]any{2, 10, 3, 70104},
		[]any{2, 9, 3, 70096},
		[]any{28, 10, 10},
		[]any{5, "e", ".Lrt_thr_sa_unh"},
		[]any{3, 10, 70096, 9},
		[]any{7, ".Lrt_thr_sa_unn"},
		[]any{0, ".Lrt_thr_sa_unh"},
		[]any{17, "rt_sa_thr_head", 9},
		[]any{0, ".Lrt_thr_sa_unn"},
		[]any{28, 9, 9},
		[]any{5, "e", ".Lrt_thr_sa_done"},
		[]any{3, 9, 70104, 10},
		[]any{0, ".Lrt_thr_sa_done"},
		[]any{142, 3, 70096, 0},
		[]any{142, 3, 70104, 0},
		[]any{142, 11, 0, 0},
	}
}

// Emit SysV x86-64 pthread start trampoline (`rt_thr_pthread_start(void *desc)`), registering/unlinking the thread in
// `rt_sa_thr_head` when `sa-p` (standalone object with export-c/ffi-callback) so standalone `rt_lib_enter` finds actors.
func xaBeX64EmitPthreadStartTramp(saP any) any {
	return xaAppendFast(
		[]any{
			[]any{0, "rt_thr_pthread_start"},
			[]any{18, 3},
			[]any{18, 5},
			[]any{18, 12},
			[]any{18, 13},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 24},
			[]any{3, 4, 8, 7},
			[]any{2, 3, 7, 16},
			[]any{3, 3, 0, 3},
			[]any{2, 0, 7, 24},
			[]any{3, 3, 70032, 0},
			[]any{16, 11, "rt_has_fsgsbase"},
			[]any{10, 11, 0},
			[]any{5, "e", ".Lrt_thr_start_prctl"},
			[]any{178, 3},
			[]any{7, ".Lrt_thr_start_gs"},
			[]any{0, ".Lrt_thr_start_prctl"},
			[]any{4, 0, 158},
			[]any{4, 7, 4097},
			[]any{1, 6, 3},
			[]any{53},
			[]any{0, ".Lrt_thr_start_gs"},
			[]any{70, 12, 16},
			[]any{70, 13, 24},
			[]any{70, 0, 504},
			[]any{10, 0, 0},
			[]any{5, "ne", ".Lrt_thr_start_slok"},
			[]any{1, 0, 4},
			[]any{12, 0, 262144},
			[]any{71, 504, 0},
			[]any{0, ".Lrt_thr_start_slok"},
		},
		xaAppendFast(
			func() any { if alTruthy(saP) { return xaBeX64PthreadSaLinkIr() }; return nil }(),
			xaAppendFast(
				[]any{
					[]any{2, 10, 4, 8},
					[]any{2, 0, 10, 0},
					[]any{2, 7, 10, 8},
					[]any{4, 5, 0},
					[]any{4, 3, 7},
					[]any{4, 14, 7},
					[]any{4, 15, 7},
					[]any{59, 0},
					[]any{70, 3, 0},
				},
				xaAppendFast(
					func() any { if alTruthy(saP) { return xaBeX64PthreadSaUnlinkIr() }; return nil }(),
					[]any{
						[]any{2, 6, 3, 70032},
						[]any{16, 11, "rt_has_fsgsbase"},
						[]any{10, 11, 0},
						[]any{5, "e", ".Lrt_thr_end_prctl"},
						[]any{178, 6},
						[]any{7, ".Lrt_thr_end_gs"},
						[]any{0, ".Lrt_thr_end_prctl"},
						[]any{4, 0, 158},
						[]any{4, 7, 4097},
						[]any{53},
						[]any{0, ".Lrt_thr_end_gs"},
						[]any{11, 4, 24},
						[]any{19, 15},
						[]any{19, 14},
						[]any{19, 13},
						[]any{19, 12},
						[]any{19, 5},
						[]any{19, 3},
						[]any{163, 0, 0},
						[]any{21},
					},
				),
			),
		),
	)
}

// Emit Linux tc-r15 pthread start trampoline (`rt_thr_pthread_start(void *desc)`): pins r15=tc with zero %gs,
// rdgsbase, wrgsbase, or arch_prctl touches and never scrubs r15=7.
func xaBeX64EmitPthreadStartTrampR15(saP any) any {
	return xaAppendFast(
		[]any{
			[]any{0, "rt_thr_pthread_start"},
			[]any{18, 3},
			[]any{18, 5},
			[]any{18, 12},
			[]any{18, 13},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 24},
			[]any{3, 4, 8, 7},
			[]any{2, 15, 7, 16},
			[]any{3, 15, 0, 15},
			[]any{2, 0, 7, 24},
			[]any{3, 15, 70032, 0},
			[]any{70, 12, 16},
			[]any{70, 13, 24},
			[]any{70, 0, 504},
			[]any{10, 0, 0},
			[]any{5, "ne", ".Lrt_thr_start_slok"},
			[]any{1, 0, 4},
			[]any{12, 0, 262144},
			[]any{71, 504, 0},
			[]any{0, ".Lrt_thr_start_slok"},
		},
		xaAppendFast(
			func() any { if alTruthy(saP) { return alCons([]any{1, 3, 15}, xaBeX64PthreadSaLinkIr()) }; return nil }(),
			xaAppendFast(
				[]any{
					[]any{2, 10, 4, 8},
					[]any{2, 0, 10, 0},
					[]any{2, 7, 10, 8},
					[]any{4, 5, 0},
					[]any{4, 3, 7},
					[]any{4, 14, 7},
					[]any{59, 0},
				},
				xaAppendFast(
					func() any { if alTruthy(saP) { return alCons([]any{1, 3, 15}, xaBeX64PthreadSaUnlinkIr()) }; return nil }(),
					[]any{
						[]any{11, 4, 24},
						[]any{19, 15},
						[]any{19, 14},
						[]any{19, 13},
						[]any{19, 12},
						[]any{19, 5},
						[]any{19, 3},
						[]any{163, 0, 0},
						[]any{21},
					},
				),
			),
		),
	)
}

// Emit tc-r15 internal `rt_lib_run_init_on_tc(rdi=tc) -> 0/-1` (shared by POSIX tc-r15 and Win64).
func xaBeX64EmitTcR15RunInit() any {
	return []any{
		[]any{0, "rt_lib_run_init_on_tc"},
		[]any{18, 3},
		[]any{18, 5},
		[]any{18, 12},
		[]any{18, 13},
		[]any{18, 14},
		[]any{18, 15},
		[]any{12, 4, 8},
		[]any{1, 5, 4},
		[]any{1, 15, 7},
		[]any{70, 12, 70016},
		[]any{70, 13, 70024},
		[]any{4, 3, 7},
		[]any{4, 14, 7},
		[]any{1, 10, 4},
		[]any{4, 11, 0},
		[]any{3, 4, 0, 11},
		[]any{20, 0},
		[]any{12, 4, 24},
		[]any{3, 5, -16, 10},
		[]any{71, 344, 5},
		[]any{71, 352, 4},
		[]any{15, 11, ".Lrt_init_catch"},
		[]any{71, 360, 11},
		[]any{150, 320, 3},
		[]any{9, "rt_lib_init_globals_on_tc"},
		[]any{71, 70016, 12},
		[]any{71, 70024, 13},
		[]any{2, 10, 5, -16},
		[]any{1, 4, 10},
		[]any{4, 0, 0},
		[]any{7, ".Lrt_init_done"},
		[]any{0, ".Lrt_init_catch"},
		[]any{4, 3, 7},
		[]any{4, 14, 7},
		[]any{1, 7, 0},
		[]any{9, "rt_ffi_set_last_err_val"},
		[]any{4, 7, 0},
		[]any{9, "rt_ffi_cleanup_unwind"},
		[]any{71, 70016, 12},
		[]any{71, 70024, 13},
		[]any{2, 10, 5, -16},
		[]any{1, 4, 10},
		[]any{4, 0, -1},
		[]any{0, ".Lrt_init_done"},
		[]any{11, 4, 8},
		[]any{19, 15},
		[]any{19, 14},
		[]any{19, 13},
		[]any{19, 12},
		[]any{19, 5},
		[]any{19, 3},
		[]any{21},
	}
}

// Emit POSIX tc-r15 internal `rt_lib_enter` (inline rt_lib_init_state==1 -> pthread_getspecific fast path,
// tail-jumping to rt_lib_attach_tc_slow on miss; zero %gs/FSGSBASE/arch_prctl) and `rt_lib_run_init_on_tc`.
func xaBeX64EmitPosixR15LibHelpers() any {
	return xaAppendFast(
		[]any{
			[]any{0, "rt_lib_enter"},
			[]any{12, 4, 8},
			[]any{16, 0, "rt_lib_init_state"},
			[]any{10, 0, 1},
			[]any{5, "ne", ".Lrt_lib_enter_slow"},
			[]any{16, 7, "rt_lib_tc_key"},
			[]any{9, "pthread_getspecific"},
			[]any{28, 0, 0},
			[]any{5, "e", ".Lrt_lib_enter_slow"},
			[]any{11, 4, 8},
			[]any{21},
			[]any{0, ".Lrt_lib_enter_slow"},
			[]any{11, 4, 8},
			[]any{7, "rt_lib_attach_tc_slow"},
		},
		xaBeX64EmitTcR15RunInit(),
	)
}

// Emit Win64 COFF internal `rt_lib_enter` (inline rt_lib_init_state==1 -> TlsGetValue(rcx) with 32B shadow space
// + 8B alignment, tail-jumping to rt_lib_attach_tc_slow on miss; called inside GetLastError/SetLastError) and
// `rt_lib_run_init_on_tc`.
func xaBeX64EmitWin64LibHelpers() any {
	return xaAppendFast(
		[]any{
			[]any{0, "rt_lib_enter"},
			[]any{12, 4, 40},
			[]any{16, 0, "rt_lib_init_state"},
			[]any{10, 0, 1},
			[]any{5, "ne", ".Lrt_lib_enter_slow"},
			[]any{16, 1, "rt_lib_tc_key"},
			[]any{9, "TlsGetValue"},
			[]any{28, 0, 0},
			[]any{5, "e", ".Lrt_lib_enter_slow"},
			[]any{11, 4, 40},
			[]any{21},
			[]any{0, ".Lrt_lib_enter_slow"},
			[]any{11, 4, 40},
			[]any{7, "rt_lib_attach_tc_slow"},
		},
		xaBeX64EmitTcR15RunInit(),
	)
}

// Emit SysV standalone `rt_lib_enter` stub: checks the main-thread stack anchor (`rt_sa_main_tc`/`rt_sa_main_sp_hi`)
// lock-free and falls back to live spawned threads in `rt_sa_thr_head` under `rt_sa_thr_lock`, returning `old_gs` in
// `rdx` and installing `gs: = tc` when needed (failing closed with 0 on foreign pthreads and before `main`).
func xaBeX64StandaloneCbEnterSysvIr() any {
	return []any{
		[]any{0, "rt_lib_enter"},
		[]any{16, 0, "rt_sa_main_tc"},
		[]any{10, 0, 0},
		[]any{5, "e", ".Lrt_sa_enter_fail"},
		[]any{16, 1, "rt_sa_main_sp_hi"},
		[]any{22, 4, 1},
		[]any{5, "ae", ".Lrt_sa_enter_thr"},
		[]any{2, 1, 0, 504},
		[]any{12, 1, 65536},
		[]any{5, "b", ".Lrt_sa_enter_ok"},
		[]any{22, 4, 1},
		[]any{5, "ae", ".Lrt_sa_enter_ok"},
		[]any{0, ".Lrt_sa_enter_thr"},
		[]any{16, 0, "rt_sa_thr_head"},
		[]any{28, 0, 0},
		[]any{5, "e", ".Lrt_sa_enter_fail"},
		[]any{15, 11, "rt_sa_thr_lock"},
		[]any{0, ".Lrt_sa_enter_lk"},
		[]any{4, 1, 1},
		[]any{73, 11, 0, 1},
		[]any{28, 1, 1},
		[]any{5, "e", ".Lrt_sa_enter_scan"},
		[]any{75},
		[]any{7, ".Lrt_sa_enter_lk"},
		[]any{0, ".Lrt_sa_enter_scan"},
		[]any{16, 0, "rt_sa_thr_head"},
		[]any{0, ".Lrt_sa_enter_lp"},
		[]any{28, 0, 0},
		[]any{5, "e", ".Lrt_sa_enter_unlk_fail"},
		[]any{2, 1, 0, 70088},
		[]any{22, 4, 1},
		[]any{5, "ae", ".Lrt_sa_enter_nxt"},
		[]any{2, 1, 0, 504},
		[]any{12, 1, 65536},
		[]any{5, "b", ".Lrt_sa_enter_found"},
		[]any{22, 4, 1},
		[]any{5, "ae", ".Lrt_sa_enter_found"},
		[]any{0, ".Lrt_sa_enter_nxt"},
		[]any{2, 0, 0, 70096},
		[]any{7, ".Lrt_sa_enter_lp"},
		[]any{0, ".Lrt_sa_enter_found"},
		[]any{142, 11, 0, 0},
		[]any{0, ".Lrt_sa_enter_ok"},
		[]any{16, 11, "rt_has_fsgsbase"},
		[]any{10, 11, 0},
		[]any{5, "e", ".Lrt_sa_enter_prctl"},
		[]any{177, 2},
		[]any{22, 2, 0},
		[]any{5, "e", ".Lrt_sa_enter_ret"},
		[]any{178, 0},
		[]any{0, ".Lrt_sa_enter_ret"},
		[]any{21},
		[]any{0, ".Lrt_sa_enter_prctl"},
		[]any{1, 8, 0},
		[]any{12, 4, 16},
		[]any{4, 0, 158},
		[]any{4, 7, 4100},
		[]any{1, 6, 4},
		[]any{53},
		[]any{2, 2, 4, 0},
		[]any{22, 2, 8},
		[]any{5, "e", ".Lrt_sa_enter_prdone"},
		[]any{4, 0, 158},
		[]any{4, 7, 4097},
		[]any{1, 6, 8},
		[]any{53},
		[]any{2, 2, 4, 0},
		[]any{0, ".Lrt_sa_enter_prdone"},
		[]any{1, 0, 8},
		[]any{11, 4, 16},
		[]any{21},
		[]any{0, ".Lrt_sa_enter_unlk_fail"},
		[]any{142, 11, 0, 0},
		[]any{0, ".Lrt_sa_enter_fail"},
		[]any{163, 0, 0},
		[]any{163, 2, 2},
		[]any{21},
	}
}

// Emit tc-r15/Win64 standalone `rt_lib_enter` stub checking the registered main-thread stack range lock-free.
func xaBeX64StandaloneCbEnterTcr15Ir() any {
	return []any{
		[]any{0, "rt_lib_enter"},
		[]any{16, 0, "rt_sa_main_tc"},
		[]any{10, 0, 0},
		[]any{5, "e", ".Lrt_sa_enter_fail"},
		[]any{16, 1, "rt_sa_main_sp_hi"},
		[]any{22, 4, 1},
		[]any{5, "ae", ".Lrt_sa_enter_fail"},
		[]any{2, 1, 0, 504},
		[]any{12, 1, 65536},
		[]any{5, "b", ".Lrt_sa_enter_ok"},
		[]any{22, 4, 1},
		[]any{5, "b", ".Lrt_sa_enter_fail"},
		[]any{0, ".Lrt_sa_enter_ok"},
		[]any{21},
		[]any{0, ".Lrt_sa_enter_fail"},
		[]any{4, 0, 0},
		[]any{21},
	}
}

// Return the x86-64 IR instructions that store the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and main rsp.
func xaBeX64SaAnchorIns(tcR15P any) any {
	if alTruthy(tcR15P) {
		return []any{[]any{17, "rt_sa_main_tc", 15}, []any{17, "rt_sa_main_sp_hi", 4}}
	} else {
		return []any{[]any{70, 0, 0}, []any{17, "rt_sa_main_tc", 0}, []any{17, "rt_sa_main_sp_hi", 4}}
	}
}

// Emit C-ABI main(argc, argv) wrapper for x86-64-linux --out-obj standalone (non---lib) executables.
func xaBeX64EmitX64CMain(entryFnLbl any, nurseryBytes any) any {
	a0 := []any{
		[]any{0, "main"},
		[]any{18, 3},
		[]any{18, 5},
		[]any{18, 12},
		[]any{18, 13},
		[]any{18, 14},
		[]any{18, 15},
		[]any{12, 4, 40},
		[]any{3, 4, 0, 7},
		[]any{3, 4, 8, 6},
		[]any{9, "rt_pal_init_fsgsbase"},
		[]any{4, 7, 131072},
		[]any{9, "rt_pal_mmap_anon_raw"},
		[]any{10, 0, 0},
		[]any{5, "le", ".Lx64_cmain_fail"},
		[]any{3, 4, 24, 0},
		[]any{3, 0, 0, 0},
		[]any{16, 11, "rt_has_fsgsbase"},
		[]any{10, 11, 0},
		[]any{5, "e", ".Lx64_cmain_prctl"},
		[]any{177, 2},
		[]any{3, 4, 16, 2},
		[]any{178, 0},
		[]any{7, ".Lx64_cmain_gs_ok"},
		[]any{0, ".Lx64_cmain_prctl"},
		[]any{4, 0, 158},
		[]any{4, 7, 4100},
		[]any{1, 6, 4},
		[]any{11, 6, 16},
		[]any{53},
		[]any{4, 0, 158},
		[]any{4, 7, 4097},
		[]any{2, 6, 4, 24},
		[]any{53},
		[]any{0, ".Lx64_cmain_gs_ok"},
		[]any{2, 2, 4, 16},
		[]any{71, 70032, 2},
		[]any{1, 0, 4},
		[]any{12, 0, 6291456},
		[]any{71, 504, 0},
		[]any{2, 7, 4, 0},
		[]any{2, 6, 4, 8},
		[]any{4, 2, nurseryBytes},
		[]any{9, "rt_init_main_tc"},
		[]any{70, 12, 70016},
		[]any{70, 13, 70024},
		[]any{4, 3, 7},
		[]any{4, 14, 7},
		[]any{4, 15, 7},
		[]any{20, 0},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{9, "xa_init_program"},
	}
	a1 := func() any { if (stringp(entryFnLbl) && (alLen(entryFnLbl) > 0)) { return xaAppendFast(a0, []any{[]any{9, "rt_freeze_const_globals"}, []any{9, entryFnLbl}}) }; return xaAppendFast(a0, []any{[]any{163, 0, 0}}) }()
	a2 := []any{
		[]any{1, 11, 0},
		[]any{31, 11, 7},
		[]any{10, 11, 0},
		[]any{5, "ne", ".Lx64_cmain_zret"},
		[]any{36, 0, 3},
		[]any{7, ".Lx64_cmain_ret"},
		[]any{0, ".Lx64_cmain_zret"},
		[]any{163, 0, 0},
		[]any{0, ".Lx64_cmain_ret"},
		[]any{1, 3, 0},
		[]any{11, 4, 16},
		[]any{2, 6, 4, 16},
		[]any{16, 11, "rt_has_fsgsbase"},
		[]any{10, 11, 0},
		[]any{5, "e", ".Lx64_cmain_rs_prctl"},
		[]any{178, 6},
		[]any{7, ".Lx64_cmain_done"},
		[]any{0, ".Lx64_cmain_rs_prctl"},
		[]any{4, 0, 158},
		[]any{4, 7, 4097},
		[]any{53},
		[]any{0, ".Lx64_cmain_done"},
		[]any{1, 0, 3},
		[]any{11, 4, 40},
		[]any{19, 15},
		[]any{19, 14},
		[]any{19, 13},
		[]any{19, 12},
		[]any{19, 5},
		[]any{19, 3},
		[]any{21},
		[]any{0, ".Lx64_cmain_fail"},
		[]any{4, 0, 1},
		[]any{11, 4, 40},
		[]any{19, 15},
		[]any{19, 14},
		[]any{19, 13},
		[]any{19, 12},
		[]any{19, 5},
		[]any{19, 3},
		[]any{21},
	}
	return xaAppendFast(a1, a2)
}

// Compile one AIR-L function to x86-64 IR with explicit RA target, target descriptor td, nogc set, and no-heap-regs context.
func xaBeX64CompileFnTdNhr(fn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, raTgt any, td any, nogcFns any, nhrCtx any) any {
	wideSite := xaBeX64WideAbiSite(fn)
	if (wideSite == nil) {
		return xaBeX64CompileFnRaSvTdNhr(
			fn,
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			raTgt,
			nil,
			td,
			nogcFns,
			nhrCtx,
		)
	} else {
		return xaAirErr(alCat("x64 SIMD: 256-bit vector crosses a function boundary as ", alCat(wideSite, alCat(" in ", alStr(xaAirFnName(fn))))))
	}
}

// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
func xaBeX64CompileFnTdNogc(fn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, raTgt any, td any, nogcFns any) any {
	return xaBeX64CompileFnTdNhr(
		fn,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		raTgt,
		td,
		nogcFns,
		alSym("local"),
	)
}

// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
func xaBeX64CompileFnTd(fn any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, raTgt any, td any) any {
	return xaBeX64CompileFnTdNogc(fn, fnLblMap, dataMap, cmod, fastRaP, checkP, raTgt, td, nil)
}

// Extract FFI type string from a parameter entry (supporting (name . ty), (name ty), or bare ty).
func xaBeX64ParamFty(p any) any {
	if (!pairp(p)) {
		return alStr(p)
	} else if pairp(alTail(p)) {
		return alStr(alHead(alTail(p)))
	} else {
		return alStr(alTail(p))
	}
}

// Emit SysV FFI v2 argument marshaling (0..16 params: GPR 0..5 at [r10+gi*8], FPR 0..7 at [r10+48+fi*8],
// stack at [r10+208+so]), inlining the 61-bit/60-bit fixnum fast path for i64/int/u64/c-ptr arguments.
func xaBeX64TrampMarshalArgsSysv(params any, idx any, gi any, fi any, so any, outerOff any, cSym any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		gcOff := alWrap((-16 - alWrap((idx * 8))))
		isFp := (alEqual(fty, "f64") || alEqual(fty, "f32"))
		inStack := func() any { if alTruthy(isFp) { return (fi >= 8) }; return (gi >= 6) }()
		srcOff := func() any {
			if alTruthy(inStack) {
				return alWrap((208 + so))
			} else if alTruthy(isFp) {
				return alWrap((48 + alWrap((fi * 8))))
			} else {
				return alWrap((gi * 8))
			}
		}()
		ngi := func() any { if (alTruthy(isFp) || alTruthy(inStack)) { return gi }; return alWrap((gi + 1)) }()
		nfi := func() any { if ((!alTruthy(isFp)) || alTruthy(inStack)) { return fi }; return alWrap((fi + 1)) }()
		nso := func() any { if alTruthy(inStack) { return alWrap((so + 8)) }; return so }()
		a0 := alCons([]any{2, 10, 5, outerOff}, acc)
		if (alEqual(fty, "i64") || alEqual(fty, "int")) {
			lDn := alCat(".Ltramp_ai64_", alCat(cSym, alCat("_", alStr(idx))))
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{1, 0, 7}, __th_2)
			__th_4 := alCons([]any{34, 0, 3}, __th_3)
			__th_5 := alCons([]any{1, 11, 0}, __th_4)
			__th_6 := alCons([]any{36, 11, 3}, __th_5)
			__th_7 := alCons([]any{22, 7, 11}, __th_6)
			__th_8 := alCons([]any{5, "e", lDn}, __th_7)
			__th_9 := alCons([]any{9, "rt_ffi_i64_to_val"}, __th_8)
			__th_10 := alCons([]any{0, lDn}, __th_9)
			__th_11 := alCons([]any{3, 5, gcOff, 0}, __th_10)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_11,
			)
		} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr")) {
			lDn := alCat(".Ltramp_au64_", alCat(cSym, alCat("_", alStr(idx))))
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{1, 11, 7}, __th_2)
			__th_4 := alCons([]any{35, 11, 60}, __th_3)
			__th_5 := alCons([]any{1, 0, 7}, __th_4)
			__th_6 := alCons([]any{34, 0, 3}, __th_5)
			__th_7 := alCons([]any{28, 11, 11}, __th_6)
			__th_8 := alCons([]any{5, "e", lDn}, __th_7)
			__th_9 := alCons([]any{9, "rt_ffi_u64_to_val"}, __th_8)
			__th_10 := alCons([]any{0, lDn}, __th_9)
			__th_11 := alCons([]any{3, 5, gcOff, 0}, __th_10)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_11,
			)
		} else if alEqual(fty, "i32") {
			__th_1 := a0
			__th_2 := alCons([]any{2, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{145, 32, 0, 0}, __th_2)
			__th_4 := alCons([]any{34, 0, 3}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_5,
			)
		} else if alEqual(fty, "u32") {
			__th_1 := a0
			__th_2 := alCons([]any{2, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{56, 0, 0}, __th_2)
			__th_4 := alCons([]any{34, 0, 3}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_5,
			)
		} else if alEqual(fty, "bool") {
			__th_1 := a0
			__th_2 := alCons([]any{38, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{141, 0}, __th_2)
			__th_4 := alCons([]any{10, 0, 0}, __th_3)
			__th_5 := alCons([]any{4, 11, 7}, __th_4)
			__th_6 := alCons([]any{16, 10, "rt_val_t"}, __th_5)
			__th_7 := alCons([]any{76, "ne", 11, 10}, __th_6)
			__th_8 := alCons([]any{3, 5, gcOff, 11}, __th_7)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_8,
			)
		} else if alEqual(fty, "f64") {
			__th_1 := a0
			__th_2 := alCons([]any{95, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{9, "rt_ffi_box_f64"}, __th_2)
			__th_4 := alCons([]any{3, 5, gcOff, 0}, __th_3)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_4,
			)
		} else if alEqual(fty, "f32") {
			__th_1 := a0
			__th_2 := alCons([]any{114, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{116, 0, 0}, __th_2)
			__th_4 := alCons([]any{9, "rt_ffi_box_f64"}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_5,
			)
		} else if alEqual(fty, "c-str") {
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{9, "rt_ffi_cstr_to_val"}, __th_2)
			__th_4 := alCons([]any{3, 5, gcOff, 0}, __th_3)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi,
				nfi,
				nso,
				outerOff,
				cSym,
				__th_4,
			)
		} else if (alEqual(fty, "c-bytes") || alEqual(fty, "c-mut-bytes")) {
			lenInStk := (ngi >= 6)
			lenOff := func() any { if alTruthy(lenInStk) { return alWrap((208 + nso)) }; return alWrap((ngi * 8)) }()
			ngi2 := func() any { if alTruthy(lenInStk) { return ngi }; return alWrap((ngi + 1)) }()
			nso2 := func() any { if alTruthy(lenInStk) { return alWrap((nso + 8)) }; return nso }()
			rtFn := func() any { if alEqual(fty, "c-mut-bytes") { return "rt_ffi_cmutbytes_to_val" }; return "rt_ffi_cbytes_to_val" }()
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{2, 6, 10, lenOff}, __th_2)
			__th_4 := alCons([]any{9, rtFn}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsSysv(
				alTail(params),
				alWrap((idx + 1)),
				ngi2,
				nfi,
				nso2,
				outerOff,
				cSym,
				__th_5,
			)
		} else {
			panic(alCat("xa-be-x64-emit-export-c-tramp: unsupported FFI param type: ", fty))
		}
	}
}

// Compute Win64 trampoline saved-arg / stack-arg offset from outer_c_rsp for positional slot `slot`.
// local
func xaBeX64Win64SlotOff(slot any, isFp any) any {
	if (slot < 4) {
		return alWrap((func() any { if alTruthy(isFp) { return 224 }; return 192 }() + alWrap((slot * 8))))
	} else {
		return alWrap((368 + alWrap((alWrap((slot - 4)) * 8))))
	}
}

// Emit Win64 FFI v2 argument marshaling tracking positional `slot` separately from GC slot `idx` (`c-bytes` uses 2 slots).
// local
func xaBeX64TrampMarshalArgsWin64At(params any, idx any, slot any, outerOff any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		gcOff := alWrap((-16 - alWrap((idx * 8))))
		isFp := (alEqual(fty, "f64") || alEqual(fty, "f32"))
		srcOff := xaBeX64Win64SlotOff(slot, isFp)
		a0 := alCons([]any{2, 10, 5, outerOff}, acc)
		if (alEqual(fty, "i64") || alEqual(fty, "int")) {
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{9, "rt_ffi_i64_to_val"}, __th_2)
			__th_4 := alCons([]any{3, 5, gcOff, 0}, __th_3)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_4,
			)
		} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr")) {
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{9, "rt_ffi_u64_to_val"}, __th_2)
			__th_4 := alCons([]any{3, 5, gcOff, 0}, __th_3)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_4,
			)
		} else if alEqual(fty, "i32") {
			__th_1 := a0
			__th_2 := alCons([]any{2, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{145, 32, 0, 0}, __th_2)
			__th_4 := alCons([]any{34, 0, 3}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_5,
			)
		} else if alEqual(fty, "u32") {
			__th_1 := a0
			__th_2 := alCons([]any{2, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{56, 0, 0}, __th_2)
			__th_4 := alCons([]any{34, 0, 3}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_5,
			)
		} else if alEqual(fty, "bool") {
			__th_1 := a0
			__th_2 := alCons([]any{38, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{141, 0}, __th_2)
			__th_4 := alCons([]any{10, 0, 0}, __th_3)
			__th_5 := alCons([]any{4, 11, 7}, __th_4)
			__th_6 := alCons([]any{16, 10, "rt_val_t"}, __th_5)
			__th_7 := alCons([]any{76, "ne", 11, 10}, __th_6)
			__th_8 := alCons([]any{3, 5, gcOff, 11}, __th_7)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_8,
			)
		} else if alEqual(fty, "f64") {
			__th_1 := a0
			__th_2 := alCons([]any{95, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{9, "rt_ffi_box_f64"}, __th_2)
			__th_4 := alCons([]any{3, 5, gcOff, 0}, __th_3)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_4,
			)
		} else if alEqual(fty, "f32") {
			__th_1 := a0
			__th_2 := alCons([]any{114, 0, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{116, 0, 0}, __th_2)
			__th_4 := alCons([]any{9, "rt_ffi_box_f64"}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_5,
			)
		} else if alEqual(fty, "c-str") {
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{9, "rt_ffi_cstr_to_val"}, __th_2)
			__th_4 := alCons([]any{3, 5, gcOff, 0}, __th_3)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 1)),
				outerOff,
				__th_4,
			)
		} else if (alEqual(fty, "c-bytes") || alEqual(fty, "c-mut-bytes")) {
			lenOff := xaBeX64Win64SlotOff(alWrap((slot + 1)), nil)
			rtFn := func() any { if alEqual(fty, "c-mut-bytes") { return "rt_ffi_cmutbytes_to_val" }; return "rt_ffi_cbytes_to_val" }()
			__th_1 := a0
			__th_2 := alCons([]any{2, 7, 10, srcOff}, __th_1)
			__th_3 := alCons([]any{2, 6, 10, lenOff}, __th_2)
			__th_4 := alCons([]any{9, rtFn}, __th_3)
			__th_5 := alCons([]any{3, 5, gcOff, 0}, __th_4)
			return xaBeX64TrampMarshalArgsWin64At(
				alTail(params),
				alWrap((idx + 1)),
				alWrap((slot + 2)),
				outerOff,
				__th_5,
			)
		} else {
			panic(alCat("xa-be-x64-emit-export-c-tramp-win64: unsupported FFI param type: ", fty))
		}
	}
}

// Emit Win64 FFI v2 argument marshaling (0..16 params: slots 0..3 from [r10+192/224+slot*8], 4..15 from [r10+368+(slot-4)*8]).
func xaBeX64TrampMarshalArgsWin64(params any, idx any, outerOff any, acc any) any {
	return xaBeX64TrampMarshalArgsWin64At(params, idx, idx, outerOff, acc)
}

// Emit Win64 return-value unmarshaling from GC slot [rbp - 16] into [outer_c_rsp + 192].
func xaBeX64TrampUnmarshalRetOff(retTy any, outerOff any, dstOff any, acc any) any {
	if alEqual(retTy, "void") {
		return acc
	} else if (alEqual(retTy, "i64") || alEqual(retTy, "int")) {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_i64"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{3, 10, dstOff, 0}, __th_4)
	} else if (alEqual(retTy, "u64") || alEqual(retTy, "c-ptr")) {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_u64"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{3, 10, dstOff, 0}, __th_4)
	} else if alEqual(retTy, "i32") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_i32"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{3, 10, dstOff, 0}, __th_4)
	} else if alEqual(retTy, "u32") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_u32"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{3, 10, dstOff, 0}, __th_4)
	} else if alEqual(retTy, "bool") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 11, 5, -16}, __th_1)
		__th_3 := alCons([]any{10, 11, 7}, __th_2)
		__th_4 := alCons([]any{140, "ne", 0}, __th_3)
		__th_5 := alCons([]any{141, 0}, __th_4)
		__th_6 := alCons([]any{2, 10, 5, outerOff}, __th_5)
		return alCons([]any{3, 10, dstOff, 0}, __th_6)
	} else if alEqual(retTy, "f64") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_f64"}, __th_2)
		__th_4 := alCons([]any{2, 10, 5, outerOff}, __th_3)
		return alCons([]any{96, 10, dstOff, 0}, __th_4)
	} else if alEqual(retTy, "f32") {
		__th_1 := acc
		__th_2 := alCons([]any{2, 7, 5, -16}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_val_to_f64"}, __th_2)
		__th_4 := alCons([]any{117, 0, 0}, __th_3)
		__th_5 := alCons([]any{2, 10, 5, outerOff}, __th_4)
		return alCons([]any{115, 10, dstOff, 0}, __th_5)
	} else {
		panic(alCat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", retTy))
	}
}

// Emit Win64 movdqu saves for xmm6..xmm15 into [rsp + 32..176] onto reversed accumulator.
func xaBeX64Win64SaveXmms(k any, acc any) any {
	if (k > 15) {
		return acc
	} else {
		return xaBeX64Win64SaveXmms(
			alWrap((k + 1)),
			alCons([]any{151, 4, alWrap((32 + alWrap((alWrap((k - 6)) * 16)))), k}, acc),
		)
	}
}

// Emit Win64 movdqu restores for xmm6..xmm15 from [rsp + 32..176] onto reversed accumulator.
func xaBeX64Win64RestoreXmms(k any, acc any) any {
	if (k > 15) {
		return acc
	} else {
		return xaBeX64Win64RestoreXmms(
			alWrap((k + 1)),
			alCons([]any{81, k, 4, alWrap((32 + alWrap((alWrap((k - 6)) * 16))))}, acc),
		)
	}
}

// Emit the C-ABI error return sentinel into rax (plus xmm0=0 for f32/f64); on-err=0 keeps xor eax, eax byte-identical.
func xaBeX64TrampErrRetOnto(retTy any, onErr any, acc any) any {
	fpRetP := (alEqual(retTy, "f64") || alEqual(retTy, "f32"))
	r0 := func() any { if ((onErr == nil) || alEqual(onErr, 0)) { return alCons([]any{163, 0, 0}, acc) }; return alCons([]any{4, 0, onErr}, acc) }()
	if alTruthy(fpRetP) {
		return alCons([]any{168, 0, 0}, r0)
	} else {
		return r0
	}
}

// Emit Win64 FFI v2 TC entry setup (4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0, else 15-slot
// reentrant path); reuses SEH-described [r10+256] strictly after SetLastError finishes as the fast/reentrant flag.
// local
func xaBeX64TrampWin64EntryOnto(cSym any, tcOffs any, baseOff any, acc any) any {
	lReentIn := alCat(".Ltramp_rin_", cSym)
	lBody := alCat(".Ltramp_body_", cSym)
	lCatchF := alCat(".Ltramp_catf_", cSym)
	lCatchR := alCat(".Ltramp_catr_", cSym)
	lClrIn := alCat(".Ltramp_clrin_", cSym)
	__th_1 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{70, 0, 70040}, __th_1)
		__th_3 := alCons([]any{70, 11, 70072}, __th_2)
		__th_4 := alCons([]any{25, 11, 0}, __th_3)
		__th_5 := alCons([]any{70, 1, 70064}, __th_4)
		__th_6 := alCons([]any{25, 11, 1}, __th_5)
		__th_7 := alCons([]any{5, "ne", lReentIn}, __th_6)
		__th_8 := alCons([]any{142, 10, 256, 0}, __th_7)
		__th_9 := alCons([]any{150, 70040, 1}, __th_8)
		__th_10 := alCons([]any{70, 11, 320}, __th_9)
		__th_11 := alCons([]any{3, 5, alWrap((baseOff - 16)), 11}, __th_10)
		__th_12 := alCons([]any{70, 11, 504}, __th_11)
		__th_13 := alCons([]any{3, 5, alWrap((baseOff - 24)), 11}, __th_12)
		__th_14 := alCons([]any{70, 11, 65496}, __th_13)
		__th_15 := alCons([]any{3, 5, alWrap((baseOff - 80)), 11}, __th_14)
		__th_16 := alCons([]any{70, 11, 216}, __th_15)
		__th_17 := alCons([]any{3, 5, alWrap((baseOff - 96)), 11}, __th_16)
		__th_18 := alCons([]any{71, 344, 5}, __th_17)
		__th_19 := alCons([]any{71, 352, 4}, __th_18)
		__th_20 := alCons([]any{15, 11, lCatchF}, __th_19)
		__th_21 := alCons([]any{71, 360, 11}, __th_20)
		__th_22 := alCons([]any{14, 2, 15, 8704}, __th_21)
		__th_23 := alCons([]any{142, 2, 0, 0}, __th_22)
		__th_24 := alCons([]any{3, 2, 8, 5}, __th_23)
		__th_25 := alCons([]any{3, 2, 16, 4}, __th_24)
		__th_26 := alCons([]any{15, 0, "rt_bad_ret"}, __th_25)
		__th_27 := alCons([]any{3, 2, 24, 0}, __th_26)
		__th_28 := alCons([]any{71, 208, 2}, __th_27)
		__th_29 := alCons([]any{7, lBody}, __th_28)
		__th_30 := alCons([]any{0, lReentIn}, __th_29)
		__th_31 := alCons([]any{142, 10, 256, 1}, __th_30)
		__th_32 := alCons([]any{11, 0, 1}, __th_31)
		return alCons([]any{71, 70040, 0}, __th_32)
	}()
	__th_2 := xaBeX64TrampSaveTc(tcOffs, 0, baseOff, __th_1)
	__th_3 := alCons([]any{150, 63392, 0}, __th_2)
	__th_4 := alCons([]any{150, 320, 3}, __th_3)
	__th_5 := alCons([]any{150, 200, 0}, __th_4)
	__th_6 := alCons([]any{150, 224, 0}, __th_5)
	__th_7 := alCons([]any{71, 344, 5}, __th_6)
	__th_8 := alCons([]any{71, 352, 4}, __th_7)
	__th_9 := alCons([]any{15, 11, lCatchR}, __th_8)
	__th_10 := alCons([]any{71, 360, 11}, __th_9)
	__th_11 := xaBeX64TrampCatchBarrierOnto(cSym, __th_10)
	__th_12 := alCons([]any{0, lBody}, __th_11)
	__th_13 := alCons([]any{70, 11, 70048}, __th_12)
	__th_14 := alCons([]any{28, 11, 11}, __th_13)
	__th_15 := alCons([]any{5, "e", lClrIn}, __th_14)
	__th_16 := alCons([]any{9, "rt_ffi_clear_last_err"}, __th_15)
	return alCons([]any{0, lClrIn}, __th_16)
}

// Emit Win64 FFI v2 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
// local
func xaBeX64TrampWin64ExitOnto(cSym any, tcOffs any, baseOff any, outerOff any, acc any) any {
	lReentEx := alCat(".Ltramp_rex_", cSym)
	lClnF := alCat(".Ltramp_clnf_", cSym)
	lClnR := alCat(".Ltramp_clnr_", cSym)
	lEpiOk := alCat(".Ltramp_epok_", cSym)
	lClrEx := alCat(".Ltramp_clrex_", cSym)
	__th_1 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{2, 10, 5, outerOff}, __th_1)
		__th_3 := alCons([]any{2, 11, 10, 256}, __th_2)
		__th_4 := alCons([]any{28, 11, 11}, __th_3)
		__th_5 := alCons([]any{5, "ne", lReentEx}, __th_4)
		__th_6 := alCons([]any{70, 11, 70064}, __th_5)
		__th_7 := alCons([]any{28, 11, 11}, __th_6)
		__th_8 := alCons([]any{5, "e", lClnF}, __th_7)
		__th_9 := alCons([]any{163, 7, 7}, __th_8)
		__th_10 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_9)
		__th_11 := alCons([]any{0, lClnF}, __th_10)
		__th_12 := alCons([]any{150, 208, 0}, __th_11)
		__th_13 := alCons([]any{150, 200, 0}, __th_12)
		__th_14 := alCons([]any{150, 224, 0}, __th_13)
		__th_15 := alCons([]any{2, 11, 5, alWrap((baseOff - 16))}, __th_14)
		__th_16 := alCons([]any{71, 320, 11}, __th_15)
		__th_17 := alCons([]any{2, 11, 5, alWrap((baseOff - 24))}, __th_16)
		__th_18 := alCons([]any{71, 504, 11}, __th_17)
		__th_19 := alCons([]any{2, 11, 5, alWrap((baseOff - 80))}, __th_18)
		__th_20 := alCons([]any{71, 65496, 11}, __th_19)
		__th_21 := alCons([]any{2, 11, 5, alWrap((baseOff - 96))}, __th_20)
		__th_22 := alCons([]any{71, 216, 11}, __th_21)
		__th_23 := alCons([]any{150, 70040, 0}, __th_22)
		__th_24 := alCons([]any{7, lEpiOk}, __th_23)
		__th_25 := alCons([]any{0, lReentEx}, __th_24)
		__th_26 := alCons([]any{2, 7, 5, alWrap((baseOff - 112))}, __th_25)
		__th_27 := alCons([]any{70, 11, 70064}, __th_26)
		__th_28 := alCons([]any{22, 11, 7}, __th_27)
		__th_29 := alCons([]any{5, "e", lClnR}, __th_28)
		__th_30 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_29)
		return alCons([]any{0, lClnR}, __th_30)
	}()
	__th_2 := xaBeX64TrampRestoreTc(tcOffs, 0, baseOff, __th_1)
	__th_3 := alCons([]any{70, 11, 70040}, __th_2)
	__th_4 := alCons([]any{12, 11, 1}, __th_3)
	__th_5 := alCons([]any{71, 70040, 11}, __th_4)
	__th_6 := alCons([]any{0, lEpiOk}, __th_5)
	__th_7 := alCons([]any{70, 11, 70048}, __th_6)
	__th_8 := alCons([]any{28, 11, 11}, __th_7)
	__th_9 := alCons([]any{5, "e", lClrEx}, __th_8)
	__th_10 := alCons([]any{9, "rt_ffi_clear_last_err"}, __th_9)
	__th_11 := alCons([]any{0, lClrEx}, __th_10)
	__th_12 := alCons([]any{71, 70016, 12}, __th_11)
	__th_13 := alCons([]any{71, 70024, 13}, __th_12)
	return alCons([]any{2, 10, 5, outerOff}, __th_13)
}

// Emit Win64 FFI v2 nogc fast and reentrant catch handlers (2-root: scrub rbx, r14; never touch r15).
// local
func xaBeX64TrampWin64CatchOnto(cSym any, tcOffs any, baseOff any, outerOff any, acc any) any {
	lCatchF := alCat(".Ltramp_catf_", cSym)
	lCatchR := alCat(".Ltramp_catr_", cSym)
	lEpiEr := alCat(".Ltramp_eper_", cSym)
	af := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{0, lCatchF}, __th_1)
		__th_3 := alCons([]any{4, 3, 7}, __th_2)
		__th_4 := alCons([]any{4, 14, 7}, __th_3)
		__th_5 := alCons([]any{1, 7, 0}, __th_4)
		__th_6 := alCons([]any{9, "rt_ffi_set_last_err_val"}, __th_5)
		__th_7 := alCons([]any{2, 7, 5, alWrap((baseOff - 80))}, __th_6)
		__th_8 := alCons([]any{4, 6, 1}, __th_7)
		__th_9 := alCons([]any{9, "rt_arena_unwind_to_depth"}, __th_8)
		__th_10 := alCons([]any{163, 7, 7}, __th_9)
		__th_11 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_10)
		__th_12 := alCons([]any{150, 208, 0}, __th_11)
		__th_13 := alCons([]any{150, 63392, 0}, __th_12)
		__th_14 := alCons([]any{150, 200, 0}, __th_13)
		__th_15 := alCons([]any{150, 224, 0}, __th_14)
		__th_16 := alCons([]any{2, 11, 5, alWrap((baseOff - 16))}, __th_15)
		__th_17 := alCons([]any{71, 320, 11}, __th_16)
		__th_18 := alCons([]any{2, 11, 5, alWrap((baseOff - 24))}, __th_17)
		__th_19 := alCons([]any{71, 504, 11}, __th_18)
		__th_20 := alCons([]any{2, 11, 5, alWrap((baseOff - 80))}, __th_19)
		__th_21 := alCons([]any{71, 65496, 11}, __th_20)
		__th_22 := alCons([]any{2, 11, 5, alWrap((baseOff - 96))}, __th_21)
		__th_23 := alCons([]any{71, 216, 11}, __th_22)
		__th_24 := alCons([]any{71, 70016, 12}, __th_23)
		__th_25 := alCons([]any{71, 70024, 13}, __th_24)
		__th_26 := alCons([]any{150, 70040, 0}, __th_25)
		__th_27 := alCons([]any{2, 10, 5, outerOff}, __th_26)
		return alCons([]any{7, lEpiEr}, __th_27)
	}()
	ar := func() any {
		__th_1 := af
		__th_2 := alCons([]any{0, lCatchR}, __th_1)
		__th_3 := alCons([]any{4, 3, 7}, __th_2)
		__th_4 := alCons([]any{4, 14, 7}, __th_3)
		__th_5 := alCons([]any{1, 7, 0}, __th_4)
		__th_6 := alCons([]any{9, "rt_ffi_set_last_err_val"}, __th_5)
		__th_7 := alCons([]any{2, 7, 5, alWrap((baseOff - 80))}, __th_6)
		__th_8 := alCons([]any{4, 6, 1}, __th_7)
		__th_9 := alCons([]any{9, "rt_arena_unwind_to_depth"}, __th_8)
		__th_10 := alCons([]any{2, 7, 5, alWrap((baseOff - 112))}, __th_9)
		return alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_10)
	}()
	__th_1 := xaBeX64TrampRestoreTc(tcOffs, 0, baseOff, ar)
	__th_2 := alCons([]any{150, 70048, 1}, __th_1)
	__th_3 := alCons([]any{71, 70016, 12}, __th_2)
	__th_4 := alCons([]any{71, 70024, 13}, __th_3)
	__th_5 := alCons([]any{70, 11, 70040}, __th_4)
	__th_6 := alCons([]any{12, 11, 1}, __th_5)
	__th_7 := alCons([]any{71, 70040, 11}, __th_6)
	__th_8 := alCons([]any{2, 10, 5, outerOff}, __th_7)
	return alCons([]any{0, lEpiEr}, __th_8)
}

// Emit Win64 C-ABI export-c / callback trampoline with explicit `:on-error` sentinel (saves nonvol GPRs + xmm6..15,
// preserves LastError, pins r15=tc, uses 4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0).
func xaBeX64EmitExportCTrampWin64Err(cSym any, alienFn any, params any, retTy any, onErr any) any {
	nparams := xaListLen(params)
	mSlots := func() any { if (nparams > 0) { return nparams }; return 1 }()
	baseOff := alWrap((-16 - alWrap((mSlots * 8))))
	outerOff := alWrap((baseOff - 120))
	rawFrame := alWrap((alWrap((mSlots * 8)) + 128))
	frameSz := func() any { if ((rawFrame & 15) == 0) { return rawFrame }; return alWrap((rawFrame + 8)) }()
	tcOffs := []any{208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064}
	lFail := alCat(".Ltramp_fail_", cSym)
	a0 := xaBeX64Win64SaveXmms(
		6,
		[]any{
			[]any{12, 4, 264},
			[]any{18, 15},
			[]any{18, 14},
			[]any{18, 13},
			[]any{18, 12},
			[]any{18, 6},
			[]any{18, 7},
			[]any{18, 5},
			[]any{18, 3},
			[]any{0, cSym},
		},
	)
	a1 := func() any {
		__th_1 := a0
		__th_2 := alCons([]any{1, 5, 4}, __th_1)
		__th_3 := alCons([]any{3, 4, 192, 1}, __th_2)
		__th_4 := alCons([]any{3, 4, 200, 2}, __th_3)
		__th_5 := alCons([]any{3, 4, 208, 8}, __th_4)
		__th_6 := alCons([]any{3, 4, 216, 9}, __th_5)
		__th_7 := alCons([]any{96, 4, 224, 0}, __th_6)
		__th_8 := alCons([]any{96, 4, 232, 1}, __th_7)
		__th_9 := alCons([]any{96, 4, 240, 2}, __th_8)
		__th_10 := alCons([]any{96, 4, 248, 3}, __th_9)
		__th_11 := alCons([]any{9, "GetLastError"}, __th_10)
		__th_12 := alCons([]any{3, 4, 256, 0}, __th_11)
		__th_13 := alCons([]any{9, "rt_lib_enter"}, __th_12)
		__th_14 := alCons([]any{1, 15, 0}, __th_13)
		__th_15 := alCons([]any{2, 1, 4, 256}, __th_14)
		__th_16 := alCons([]any{9, "SetLastError"}, __th_15)
		__th_17 := alCons([]any{10, 15, 0}, __th_16)
		__th_18 := alCons([]any{5, "e", lFail}, __th_17)
		__th_19 := alCons([]any{70, 12, 70016}, __th_18)
		__th_20 := alCons([]any{70, 13, 70024}, __th_19)
		__th_21 := alCons([]any{4, 3, 7}, __th_20)
		__th_22 := alCons([]any{4, 14, 7}, __th_21)
		__th_23 := alCons([]any{1, 10, 4}, __th_22)
		__th_24 := alCons([]any{4, 11, 0}, __th_23)
		__th_25 := alCons([]any{3, 4, 0, 11}, __th_24)
		__th_26 := alCons([]any{20, mSlots}, __th_25)
		__th_27 := alCons([]any{12, 4, alWrap((frameSz + 8))}, __th_26)
		return alCons([]any{3, 5, outerOff, 10}, __th_27)
	}()
	a2 := xaBeX64TrampNilSlots(0, mSlots, a1)
	a4 := xaBeX64TrampWin64EntryOnto(cSym, tcOffs, baseOff, a2)
	a5 := xaBeX64TrampMarshalArgsWin64(params, 0, outerOff, a4)
	a6 := xaBeX64TrampLoadAlienArgs(0, nparams, a5)
	a7 := func() any {
		__th_1 := a6
		__th_2 := alCons([]any{9, alienFn}, __th_1)
		return alCons([]any{3, 5, -16, 0}, __th_2)
	}()
	a8 := xaBeX64TrampUnmarshalRetOff(retTy, outerOff, 192, a7)
	a11 := xaBeX64TrampWin64ExitOnto(cSym, tcOffs, baseOff, outerOff, a8)
	a12 := func() any {
		if alEqual(retTy, "void") {
			return a11
		} else if alEqual(retTy, "f64") {
			return alCons([]any{95, 0, 10, 192}, a11)
		} else if alEqual(retTy, "f32") {
			return alCons([]any{114, 0, 10, 192}, a11)
		} else {
			return alCons([]any{2, 0, 10, 192}, a11)
		}
	}()
	a13 := xaBeX64Win64RestoreXmms(6, alCons([]any{1, 4, 10}, a12))
	a14 := func() any {
		__th_1 := a13
		__th_2 := alCons([]any{11, 4, 264}, __th_1)
		__th_3 := alCons([]any{19, 15}, __th_2)
		__th_4 := alCons([]any{19, 14}, __th_3)
		__th_5 := alCons([]any{19, 13}, __th_4)
		__th_6 := alCons([]any{19, 12}, __th_5)
		__th_7 := alCons([]any{19, 6}, __th_6)
		__th_8 := alCons([]any{19, 7}, __th_7)
		__th_9 := alCons([]any{19, 5}, __th_8)
		__th_10 := alCons([]any{19, 3}, __th_9)
		return alCons([]any{21}, __th_10)
	}()
	a17 := xaBeX64TrampWin64CatchOnto(cSym, tcOffs, baseOff, outerOff, a14)
	a18 := xaBeX64TrampErrRetOnto(retTy, onErr, a17)
	a19 := xaBeX64Win64RestoreXmms(6, alCons([]any{1, 4, 10}, a18))
	a20 := func() any {
		__th_1 := a19
		__th_2 := alCons([]any{11, 4, 264}, __th_1)
		__th_3 := alCons([]any{19, 15}, __th_2)
		__th_4 := alCons([]any{19, 14}, __th_3)
		__th_5 := alCons([]any{19, 13}, __th_4)
		__th_6 := alCons([]any{19, 12}, __th_5)
		__th_7 := alCons([]any{19, 6}, __th_6)
		__th_8 := alCons([]any{19, 7}, __th_7)
		__th_9 := alCons([]any{19, 5}, __th_8)
		__th_10 := alCons([]any{19, 3}, __th_9)
		return alCons([]any{21}, __th_10)
	}()
	a22 := xaBeX64TrampErrRetOnto(retTy, onErr, alCons([]any{0, lFail}, a20))
	a23 := xaBeX64Win64RestoreXmms(6, a22)
	a24 := func() any {
		__th_1 := a23
		__th_2 := alCons([]any{11, 4, 264}, __th_1)
		__th_3 := alCons([]any{19, 15}, __th_2)
		__th_4 := alCons([]any{19, 14}, __th_3)
		__th_5 := alCons([]any{19, 13}, __th_4)
		__th_6 := alCons([]any{19, 12}, __th_5)
		__th_7 := alCons([]any{19, 6}, __th_6)
		__th_8 := alCons([]any{19, 7}, __th_7)
		__th_9 := alCons([]any{19, 5}, __th_8)
		__th_10 := alCons([]any{19, 3}, __th_9)
		return alCons([]any{21}, __th_10)
	}()
	return reverse(a24)
}

// Emit Win64 C-ABI export-c / callback trampoline with default zero error sentinel.
func xaBeX64EmitExportCTrampWin64(cSym any, alienFn any, params any, retTy any) any {
	return xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, 0)
}

// Save 15 TC offsets into `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_save` helper.
// local
func xaBeX64TrampSaveTcPtr(offs any, idx any, acc any) any {
	if (offs == nil) {
		return alCons([]any{21}, acc)
	} else {
		__th_1 := acc
		__th_2 := alCons([]any{70, 11, alHead(offs)}, __th_1)
		__th_3 := alCons([]any{3, 7, alWrap((0 - alWrap((idx * 8)))), 11}, __th_2)
		return xaBeX64TrampSaveTcPtr(alTail(offs), alWrap((idx + 1)), __th_3)
	}
}

// Restore 15 TC offsets from `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_rest` helper.
// local
func xaBeX64TrampRestTcPtr(offs any, idx any, acc any) any {
	if (offs == nil) {
		return alCons([]any{21}, acc)
	} else {
		__th_1 := acc
		__th_2 := alCons([]any{2, 11, 7, alWrap((0 - alWrap((idx * 8))))}, __th_1)
		__th_3 := alCons([]any{71, alHead(offs), 11}, __th_2)
		return xaBeX64TrampRestTcPtr(alTail(offs), alWrap((idx + 1)), __th_3)
	}
}

// Emit once-per-object shared SysV export-c TC save/restore (and `gs:` restore) leaf helpers.
func xaBeX64TrampSharedHelpers(tcR15P any) any {
	tcOffs := []any{208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064}
	a1 := xaBeX64TrampSaveTcPtr(tcOffs, 0, []any{[]any{0, "__xa_x64_tramp_tc_save"}})
	a2 := xaBeX64TrampRestTcPtr(tcOffs, 0, alCons([]any{0, "__xa_x64_tramp_tc_rest"}, a1))
	a3 := func() any {
		if alTruthy(tcR15P) {
			return a2
		} else {
			return alCons([]any{21}, xaBeX64TrampEmitGsRestore(
				".Ltramp_sh_gsp",
				".Ltramp_sh_gsd",
				alCons([]any{0, "__xa_x64_tramp_gs_rest"}, a2),
			))
		}
	}()
	return reverse(a3)
}

// Emit inline or outlined 15-slot TC save onto reversed IR accumulator `acc`.
// local
func xaBeX64TrampSaveTcOpt(tcOffs any, baseOff any, outP any, acc any) any {
	if alTruthy(outP) {
		return alCons([]any{9, "__xa_x64_tramp_tc_save"}, alCons([]any{14, 7, 5, baseOff}, acc))
	} else {
		return xaBeX64TrampSaveTc(tcOffs, 0, baseOff, acc)
	}
}

// Emit inline or outlined 15-slot TC restore onto reversed IR accumulator `acc`.
// local
func xaBeX64TrampRestTcOpt(tcOffs any, baseOff any, outP any, acc any) any {
	if alTruthy(outP) {
		return alCons([]any{9, "__xa_x64_tramp_tc_rest"}, alCons([]any{14, 7, 5, baseOff}, acc))
	} else {
		return xaBeX64TrampRestoreTc(tcOffs, 0, baseOff, acc)
	}
}

// Emit SysV FFI v2 TC entry setup with optional outlined TC-save helper (`out-p`). Both `gs:` and `tc-r15`
// admit the 4-slot fast path strictly when TC[70040]==TC[70072]==TC[70064]==0 and clear ffi-last-err through
// `xa-be-x64-tramp-clear-err-onto`, keeping rt_lib_err_active balanced on every export and callback.
func xaBeX64TrampSysvEntryOntoOpt(cSym any, tcOffs any, baseOff any, tcR15P any, outP any, acc any) any {
	lCatchR := alCat(".Ltramp_catr_", cSym)
	lReentIn := alCat(".Ltramp_rin_", cSym)
	lBody := alCat(".Ltramp_body_", cSym)
	lCatchF := alCat(".Ltramp_catf_", cSym)
	aF0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{70, 0, 70040}, __th_1)
		__th_3 := alCons([]any{70, 11, 70072}, __th_2)
		__th_4 := alCons([]any{25, 11, 0}, __th_3)
		__th_5 := alCons([]any{70, 1, 70064}, __th_4)
		__th_6 := alCons([]any{25, 11, 1}, __th_5)
		__th_7 := alCons([]any{5, "ne", lReentIn}, __th_6)
		__th_8 := alCons([]any{142, 10, 136, 0}, __th_7)
		return alCons([]any{150, 70040, 1}, __th_8)
	}()
	aF1 := xaBeX64TrampClearErrOnto(alCat(".Ltramp_clrf_", cSym), aF0)
	aF2 := func() any {
		__th_1 := aF1
		__th_2 := alCons([]any{70, 11, 320}, __th_1)
		__th_3 := alCons([]any{3, 5, alWrap((baseOff - 16)), 11}, __th_2)
		__th_4 := alCons([]any{70, 11, 504}, __th_3)
		__th_5 := alCons([]any{3, 5, alWrap((baseOff - 24)), 11}, __th_4)
		__th_6 := alCons([]any{70, 11, 65496}, __th_5)
		__th_7 := alCons([]any{3, 5, alWrap((baseOff - 80)), 11}, __th_6)
		__th_8 := alCons([]any{70, 11, 216}, __th_7)
		__th_9 := alCons([]any{3, 5, alWrap((baseOff - 96)), 11}, __th_8)
		__th_10 := alCons([]any{71, 344, 5}, __th_9)
		__th_11 := alCons([]any{71, 352, 4}, __th_10)
		__th_12 := alCons([]any{15, 11, lCatchF}, __th_11)
		return alCons([]any{71, 360, 11}, __th_12)
	}()
	aF3 := func() any { if alTruthy(tcR15P) { return alCons([]any{14, 2, 15, 8704}, aF2) }; return alCons([]any{11, 2, 8704}, alCons([]any{70, 2, 0}, aF2)) }()
	aR0 := func() any {
		__th_1 := aF3
		__th_2 := alCons([]any{142, 2, 0, 0}, __th_1)
		__th_3 := alCons([]any{3, 2, 8, 5}, __th_2)
		__th_4 := alCons([]any{3, 2, 16, 4}, __th_3)
		__th_5 := alCons([]any{15, 0, "rt_bad_ret"}, __th_4)
		__th_6 := alCons([]any{3, 2, 24, 0}, __th_5)
		__th_7 := alCons([]any{71, 208, 2}, __th_6)
		__th_8 := alCons([]any{7, lBody}, __th_7)
		__th_9 := alCons([]any{0, lReentIn}, __th_8)
		__th_10 := alCons([]any{142, 10, 136, 1}, __th_9)
		__th_11 := alCons([]any{11, 0, 1}, __th_10)
		return alCons([]any{71, 70040, 0}, __th_11)
	}()
	aR1 := xaBeX64TrampSaveTcOpt(tcOffs, baseOff, outP, aR0)
	aR2 := func() any {
		__th_1 := aR1
		__th_2 := alCons([]any{150, 63392, 0}, __th_1)
		__th_3 := alCons([]any{150, 320, 3}, __th_2)
		__th_4 := alCons([]any{150, 200, 0}, __th_3)
		__th_5 := alCons([]any{150, 224, 0}, __th_4)
		return xaBeX64TrampClearErrOnto(alCat(".Ltramp_clrr_", cSym), __th_5)
	}()
	__th_1 := aR2
	__th_2 := alCons([]any{71, 344, 5}, __th_1)
	__th_3 := alCons([]any{71, 352, 4}, __th_2)
	__th_4 := alCons([]any{15, 11, lCatchR}, __th_3)
	__th_5 := alCons([]any{71, 360, 11}, __th_4)
	__th_6 := xaBeX64TrampCatchBarrierOnto(cSym, __th_5)
	return alCons([]any{0, lBody}, __th_6)
}

// Self-contained wrapper for `xa-be-x64-tramp-sysv-entry-onto-opt`.
func xaBeX64TrampSysvEntryOnto(cSym any, tcOffs any, baseOff any, tcR15P any, acc any) any {
	return xaBeX64TrampSysvEntryOntoOpt(cSym, tcOffs, baseOff, tcR15P, nil, acc)
}

// Emit SysV FFI v2 normal-return TC restoration with optional outlined TC-restore helper (`out-p`). Both `gs:` and
// `tc-r15` run the 4-slot fast exit (inline TC[70064]==0 guard) or 15-slot reentrant exit (inline TC[70064]==saved
// guard), clearing ffi-last-err through `xa-be-x64-tramp-clear-err-onto`.
func xaBeX64TrampSysvExitOntoOpt(cSym any, tcOffs any, baseOff any, outerOff any, nparams any, tcR15P any, outP any, acc any) any {
	lClnR := alCat(".Ltramp_clnr_", cSym)
	lReentEx := alCat(".Ltramp_rex_", cSym)
	lClnF := alCat(".Ltramp_clnf_", cSym)
	lEpiOk := alCat(".Ltramp_epok_", cSym)
	af0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{2, 10, 5, outerOff}, __th_1)
		__th_3 := alCons([]any{2, 11, 10, 136}, __th_2)
		__th_4 := alCons([]any{28, 11, 11}, __th_3)
		__th_5 := alCons([]any{5, "ne", lReentEx}, __th_4)
		__th_6 := alCons([]any{70, 11, 70064}, __th_5)
		__th_7 := alCons([]any{28, 11, 11}, __th_6)
		__th_8 := alCons([]any{5, "e", lClnF}, __th_7)
		__th_9 := alCons([]any{163, 7, 7}, __th_8)
		__th_10 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_9)
		__th_11 := alCons([]any{0, lClnF}, __th_10)
		__th_12 := xaBeX64TrampClearErrOnto(alCat(".Ltramp_cexf_", cSym), __th_11)
		__th_13 := alCons([]any{150, 208, 0}, __th_12)
		__th_14 := alCons([]any{150, 200, 0}, __th_13)
		return alCons([]any{150, 224, 0}, __th_14)
	}()
	__th_1 := func() any {
		__th_1 := af0
		__th_2 := alCons([]any{2, 11, 5, alWrap((baseOff - 16))}, __th_1)
		__th_3 := alCons([]any{71, 320, 11}, __th_2)
		__th_4 := alCons([]any{2, 11, 5, alWrap((baseOff - 24))}, __th_3)
		__th_5 := alCons([]any{71, 504, 11}, __th_4)
		__th_6 := alCons([]any{2, 11, 5, alWrap((baseOff - 80))}, __th_5)
		__th_7 := alCons([]any{71, 65496, 11}, __th_6)
		__th_8 := alCons([]any{2, 11, 5, alWrap((baseOff - 96))}, __th_7)
		__th_9 := alCons([]any{71, 216, 11}, __th_8)
		__th_10 := alCons([]any{71, 70016, 12}, __th_9)
		__th_11 := alCons([]any{71, 70024, 13}, __th_10)
		__th_12 := alCons([]any{150, 70040, 0}, __th_11)
		__th_13 := alCons([]any{2, 10, 5, outerOff}, __th_12)
		__th_14 := alCons([]any{7, lEpiOk}, __th_13)
		__th_15 := alCons([]any{0, lReentEx}, __th_14)
		__th_16 := alCons([]any{2, 7, 5, alWrap((baseOff - 112))}, __th_15)
		__th_17 := alCons([]any{70, 11, 70064}, __th_16)
		__th_18 := alCons([]any{22, 11, 7}, __th_17)
		__th_19 := alCons([]any{5, "e", lClnR}, __th_18)
		__th_20 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_19)
		return alCons([]any{0, lClnR}, __th_20)
	}()
	__th_2 := xaBeX64TrampRestTcOpt(tcOffs, baseOff, outP, __th_1)
	__th_3 := xaBeX64TrampClearErrOnto(alCat(".Ltramp_cexr_", cSym), __th_2)
	__th_4 := alCons([]any{71, 70016, 12}, __th_3)
	__th_5 := alCons([]any{71, 70024, 13}, __th_4)
	__th_6 := alCons([]any{70, 11, 70040}, __th_5)
	__th_7 := alCons([]any{12, 11, 1}, __th_6)
	__th_8 := alCons([]any{71, 70040, 11}, __th_7)
	__th_9 := alCons([]any{2, 10, 5, outerOff}, __th_8)
	return alCons([]any{0, lEpiOk}, __th_9)
}

// Self-contained wrapper for `xa-be-x64-tramp-sysv-exit-onto-opt`.
func xaBeX64TrampSysvExitOnto(cSym any, tcOffs any, baseOff any, outerOff any, nparams any, tcR15P any, acc any) any {
	return xaBeX64TrampSysvExitOntoOpt(cSym, tcOffs, baseOff, outerOff, nparams, tcR15P, nil, acc)
}

// Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined TC-restore helper (`out-p`);
// guards `mov r15, 7` on `(not tc-r15-p)` in BOTH fast and reentrant catch arms so r15=TC is never clobbered.
func xaBeX64TrampSysvCatchOntoOpt(cSym any, tcOffs any, baseOff any, outerOff any, tcR15P any, outP any, acc any) any {
	lCatchF := alCat(".Ltramp_catf_", cSym)
	lCatchR := alCat(".Ltramp_catr_", cSym)
	lEpiEr := alCat(".Ltramp_eper_", cSym)
	af0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{0, lCatchF}, __th_1)
		__th_3 := alCons([]any{4, 3, 7}, __th_2)
		return alCons([]any{4, 14, 7}, __th_3)
	}()
	af1 := func() any { if alTruthy(tcR15P) { return af0 }; return alCons([]any{4, 15, 7}, af0) }()
	af := func() any {
		__th_1 := af1
		__th_2 := alCons([]any{1, 7, 0}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_set_last_err_val"}, __th_2)
		__th_4 := alCons([]any{2, 7, 5, alWrap((baseOff - 80))}, __th_3)
		__th_5 := alCons([]any{4, 6, 1}, __th_4)
		__th_6 := alCons([]any{9, "rt_arena_unwind_to_depth"}, __th_5)
		__th_7 := alCons([]any{163, 7, 7}, __th_6)
		__th_8 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_7)
		__th_9 := alCons([]any{150, 208, 0}, __th_8)
		__th_10 := alCons([]any{150, 63392, 0}, __th_9)
		__th_11 := alCons([]any{150, 200, 0}, __th_10)
		__th_12 := alCons([]any{150, 224, 0}, __th_11)
		__th_13 := alCons([]any{2, 11, 5, alWrap((baseOff - 16))}, __th_12)
		__th_14 := alCons([]any{71, 320, 11}, __th_13)
		__th_15 := alCons([]any{2, 11, 5, alWrap((baseOff - 24))}, __th_14)
		__th_16 := alCons([]any{71, 504, 11}, __th_15)
		__th_17 := alCons([]any{2, 11, 5, alWrap((baseOff - 80))}, __th_16)
		__th_18 := alCons([]any{71, 65496, 11}, __th_17)
		__th_19 := alCons([]any{2, 11, 5, alWrap((baseOff - 96))}, __th_18)
		__th_20 := alCons([]any{71, 216, 11}, __th_19)
		__th_21 := alCons([]any{71, 70016, 12}, __th_20)
		__th_22 := alCons([]any{71, 70024, 13}, __th_21)
		__th_23 := alCons([]any{150, 70040, 0}, __th_22)
		__th_24 := alCons([]any{2, 10, 5, outerOff}, __th_23)
		return alCons([]any{7, lEpiEr}, __th_24)
	}()
	ar0 := func() any {
		__th_1 := af
		__th_2 := alCons([]any{0, lCatchR}, __th_1)
		__th_3 := alCons([]any{4, 3, 7}, __th_2)
		return alCons([]any{4, 14, 7}, __th_3)
	}()
	ar1 := func() any { if alTruthy(tcR15P) { return ar0 }; return alCons([]any{4, 15, 7}, ar0) }()
	__th_1 := func() any {
		__th_1 := ar1
		__th_2 := alCons([]any{1, 7, 0}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_set_last_err_val"}, __th_2)
		__th_4 := alCons([]any{2, 7, 5, alWrap((baseOff - 80))}, __th_3)
		__th_5 := alCons([]any{4, 6, 1}, __th_4)
		__th_6 := alCons([]any{9, "rt_arena_unwind_to_depth"}, __th_5)
		__th_7 := alCons([]any{2, 7, 5, alWrap((baseOff - 112))}, __th_6)
		return alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_7)
	}()
	__th_2 := xaBeX64TrampRestTcOpt(tcOffs, baseOff, outP, __th_1)
	__th_3 := alCons([]any{150, 70048, 1}, __th_2)
	__th_4 := alCons([]any{71, 70016, 12}, __th_3)
	__th_5 := alCons([]any{71, 70024, 13}, __th_4)
	__th_6 := alCons([]any{70, 11, 70040}, __th_5)
	__th_7 := alCons([]any{12, 11, 1}, __th_6)
	__th_8 := alCons([]any{71, 70040, 11}, __th_7)
	__th_9 := alCons([]any{2, 10, 5, outerOff}, __th_8)
	return alCons([]any{0, lEpiEr}, __th_9)
}

// Self-contained wrapper for `xa-be-x64-tramp-sysv-catch-onto-opt`.
func xaBeX64TrampSysvCatchOnto(cSym any, tcOffs any, baseOff any, outerOff any, tcR15P any, acc any) any {
	return xaBeX64TrampSysvCatchOntoOpt(cSym, tcOffs, baseOff, outerOff, tcR15P, nil, acc)
}

// Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with optional outlined cold helpers (`out-p`).
func xaBeX64EmitExportCTrampSysvV2Opt(cSym any, alienFn any, params any, retTy any, tcR15P any, onErr any, outP any) any {
	nparams := xaListLen(params)
	argCnts := xaBeX64CountParamTys(params, 0, 0)
	ngpr := alHead(argCnts)
	nfpr := alTail(argCnts)
	mSlots := func() any { if (nparams > 0) { return nparams }; return 1 }()
	baseOff := alWrap((-16 - alWrap((mSlots * 8))))
	outerOff := alWrap((baseOff - 120))
	rawFrame := alWrap((alWrap((mSlots * 8)) + 128))
	frameSz := func() any { if ((rawFrame & 15) == 0) { return rawFrame }; return alWrap((rawFrame + 8)) }()
	tcOffs := []any{208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064}
	lFail := alCat(".Ltramp_fail_", cSym)
	lPrOk := alCat(".Ltramp_prok_", cSym)
	lDnOk := alCat(".Ltramp_dnok_", cSym)
	lPrEr := alCat(".Ltramp_prer_", cSym)
	lDnEr := alCat(".Ltramp_dner_", cSym)
	lGsKeep := alCat(".Ltramp_gsk_", cSym)
	a0Pre := func() any {
		__th_1 := []any{[]any{0, cSym}}
		__th_2 := alCons([]any{18, 3}, __th_1)
		__th_3 := alCons([]any{18, 5}, __th_2)
		__th_4 := alCons([]any{18, 12}, __th_3)
		__th_5 := alCons([]any{18, 13}, __th_4)
		__th_6 := alCons([]any{18, 14}, __th_5)
		__th_7 := alCons([]any{18, 15}, __th_6)
		return alCons([]any{12, 4, 152}, __th_7)
	}()
	a0G := xaBeX64TrampSaveGprs(0, func() any { if (ngpr > 6) { return 6 }; return ngpr }(), a0Pre)
	a0F := xaBeX64TrampSaveFprs(0, func() any { if (nfpr > 8) { return 8 }; return nfpr }(), a0G)
	a0 := alCons([]any{9, "rt_lib_enter"}, a0F)
	a1a := func() any {
		__th_1 := a0
		__th_2 := alCons([]any{10, 0, 0}, __th_1)
		return alCons([]any{5, "e", lFail}, __th_2)
	}()
	a1b := func() any {
		if alTruthy(tcR15P) {
			__th_1 := a1a
			__th_2 := alCons([]any{1, 15, 0}, __th_1)
			__th_3 := alCons([]any{70, 12, 70016}, __th_2)
			__th_4 := alCons([]any{70, 13, 70024}, __th_3)
			__th_5 := alCons([]any{4, 3, 7}, __th_4)
			return alCons([]any{4, 14, 7}, __th_5)
		} else {
			__th_1 := a1a
			__th_2 := alCons([]any{3, 4, 112, 2}, __th_1)
			__th_3 := alCons([]any{3, 4, 120, 0}, __th_2)
			__th_4 := alCons([]any{70, 11, 70032}, __th_3)
			__th_5 := alCons([]any{3, 4, 128, 11}, __th_4)
			__th_6 := alCons([]any{22, 2, 0}, __th_5)
			__th_7 := alCons([]any{5, "e", lGsKeep}, __th_6)
			__th_8 := alCons([]any{71, 70032, 2}, __th_7)
			__th_9 := alCons([]any{0, lGsKeep}, __th_8)
			__th_10 := alCons([]any{70, 12, 70016}, __th_9)
			__th_11 := alCons([]any{70, 13, 70024}, __th_10)
			__th_12 := alCons([]any{4, 3, 7}, __th_11)
			__th_13 := alCons([]any{4, 14, 7}, __th_12)
			return alCons([]any{4, 15, 7}, __th_13)
		}
	}()
	a1 := func() any {
		__th_1 := a1b
		__th_2 := alCons([]any{1, 10, 4}, __th_1)
		__th_3 := alCons([]any{20, 0}, __th_2)
		__th_4 := alCons([]any{1, 5, 4}, __th_3)
		__th_5 := alCons([]any{20, mSlots}, __th_4)
		__th_6 := alCons([]any{12, 4, frameSz}, __th_5)
		return alCons([]any{3, 5, outerOff, 10}, __th_6)
	}()
	a2 := xaBeX64TrampNilSlots(0, mSlots, a1)
	a4 := xaBeX64TrampSysvEntryOntoOpt(cSym, tcOffs, baseOff, tcR15P, outP, a2)
	a5 := xaBeX64TrampMarshalArgsSysv(params, 0, 0, 0, 0, outerOff, cSym, a4)
	a6 := xaBeX64TrampLoadAlienArgs(0, nparams, a5)
	a7 := func() any {
		__th_1 := a6
		__th_2 := alCons([]any{9, alienFn}, __th_1)
		return alCons([]any{3, 5, -16, 0}, __th_2)
	}()
	a8 := xaBeX64TrampUnmarshalRet(retTy, outerOff, cSym, a7)
	a11 := xaBeX64TrampSysvExitOntoOpt(cSym, tcOffs, baseOff, outerOff, nparams, tcR15P, outP, a8)
	a12 := func() any {
		if alTruthy(tcR15P) {
			return a11
		} else if alTruthy(outP) {
			return alCons([]any{9, "__xa_x64_tramp_gs_rest"}, a11)
		} else {
			return xaBeX64TrampEmitGsRestore(lPrOk, lDnOk, a11)
		}
	}()
	a13 := func() any {
		if alEqual(retTy, "void") {
			return a12
		} else if alEqual(retTy, "f64") {
			return alCons([]any{95, 0, 10, 0}, a12)
		} else if alEqual(retTy, "f32") {
			return alCons([]any{114, 0, 10, 0}, a12)
		} else {
			return alCons([]any{2, 0, 10, 0}, a12)
		}
	}()
	a14 := func() any {
		__th_1 := a13
		__th_2 := alCons([]any{1, 4, 10}, __th_1)
		__th_3 := alCons([]any{11, 4, 152}, __th_2)
		__th_4 := alCons([]any{19, 15}, __th_3)
		__th_5 := alCons([]any{19, 14}, __th_4)
		__th_6 := alCons([]any{19, 13}, __th_5)
		__th_7 := alCons([]any{19, 12}, __th_6)
		__th_8 := alCons([]any{19, 5}, __th_7)
		__th_9 := alCons([]any{19, 3}, __th_8)
		return alCons([]any{21}, __th_9)
	}()
	a17 := xaBeX64TrampSysvCatchOntoOpt(cSym, tcOffs, baseOff, outerOff, tcR15P, outP, a14)
	a18 := func() any {
		if alTruthy(tcR15P) {
			return a17
		} else if alTruthy(outP) {
			return alCons([]any{9, "__xa_x64_tramp_gs_rest"}, a17)
		} else {
			return xaBeX64TrampEmitGsRestore(lPrEr, lDnEr, a17)
		}
	}()
	a19 := xaBeX64TrampErrRetOnto(retTy, onErr, a18)
	a20 := func() any {
		__th_1 := a19
		__th_2 := alCons([]any{1, 4, 10}, __th_1)
		__th_3 := alCons([]any{11, 4, 152}, __th_2)
		__th_4 := alCons([]any{19, 15}, __th_3)
		__th_5 := alCons([]any{19, 14}, __th_4)
		__th_6 := alCons([]any{19, 13}, __th_5)
		__th_7 := alCons([]any{19, 12}, __th_6)
		__th_8 := alCons([]any{19, 5}, __th_7)
		__th_9 := alCons([]any{19, 3}, __th_8)
		return alCons([]any{21}, __th_9)
	}()
	a22 := xaBeX64TrampErrRetOnto(retTy, onErr, alCons([]any{0, lFail}, a20))
	a23 := func() any {
		__th_1 := a22
		__th_2 := alCons([]any{11, 4, 152}, __th_1)
		__th_3 := alCons([]any{19, 15}, __th_2)
		__th_4 := alCons([]any{19, 14}, __th_3)
		__th_5 := alCons([]any{19, 13}, __th_4)
		__th_6 := alCons([]any{19, 12}, __th_5)
		__th_7 := alCons([]any{19, 5}, __th_6)
		__th_8 := alCons([]any{19, 3}, __th_7)
		return alCons([]any{21}, __th_8)
	}()
	return reverse(a23)
}

// Emit self-contained SysV x86-64 FFI v2 export-c / callback trampoline with explicit `:on-error` sentinel.
func xaBeX64EmitExportCTrampSysvV2Err(cSym any, alienFn any, params any, retTy any, tcR15P any, onErr any) any {
	return xaBeX64EmitExportCTrampSysvV2Opt(cSym, alienFn, params, retTy, tcR15P, onErr, nil)
}

// Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with default zero error sentinel.
func xaBeX64EmitExportCTrampSysvV2(cSym any, alienFn any, params any, retTy any, tcR15P any) any {
	return xaBeX64EmitExportCTrampSysvV2Err(cSym, alienFn, params, retTy, tcR15P, 0)
}

// Count GPR and FP parameters in an export-c parameter list (`c-bytes` consumes 2 GPR slots), returning (cons ng nf).
func xaBeX64CountParamTys(params any, ng any, nf any) any {
	if (params == nil) {
		return alCons(ng, nf)
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if (alEqual(fty, "f64") || alEqual(fty, "f32")) {
			return xaBeX64CountParamTys(alTail(params), ng, alWrap((nf + 1)))
		} else if (alEqual(fty, "c-bytes") || alEqual(fty, "c-mut-bytes")) {
			return xaBeX64CountParamTys(alTail(params), alWrap((ng + 2)), nf)
		} else {
			return xaBeX64CountParamTys(alTail(params), alWrap((ng + 1)), nf)
		}
	}
}

// Emit x86-64 export-c trampoline IR with optional shared-helper outlining (`out-p`).
func xaBeX64EmitExportCTrampLblTdOpt(exportDecl any, libPfx any, flbl any, td any, outP any) any {
	cSym := xaFfiExpCSym(exportDecl)
	alienFn := func() any { if stringp(flbl) { return flbl }; return alStr(xaFfiExpAlienFn(exportDecl)) }()
	params := xaFfiExpParams(exportDecl)
	retTy := alStr(xaFfiExpRet(exportDecl))
	onErr := xaFfiExpOnError(exportDecl)
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	tcR15P := alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })
	if alTruthy(win64P) {
		return xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, onErr)
	} else if alTruthy(tcR15P) {
		return xaBeX64EmitExportCTrampSysvV2Opt(cSym, alienFn, params, retTy, true, onErr, outP)
	} else {
		return xaBeX64EmitExportCTrampSysvV2Opt(cSym, alienFn, params, retTy, nil, onErr, outP)
	}
}

// Emit x86-64 export-c trampoline IR for target descriptor td (SysV 0..16, Android-x64 tc-r15, Win64).
func xaBeX64EmitExportCTrampLblTd(exportDecl any, libPfx any, flbl any, td any) any {
	return xaBeX64EmitExportCTrampLblTdOpt(exportDecl, libPfx, flbl, td, nil)
}

// Push a catch-return barrier record {prev, rbp, rsp, rt_bad_ret} above the outer frames' records onto the reversed
// trampoline IR (gs:[208] is saved and restored by the caller on both exits), matching the SysV v1 export-c trampoline:
// nested catch-return frames never overwrite outer records and an escaping return-val traps into the catch path.
func xaBeX64TrampCatchBarrierOnto(cSym any, acc any) any {
	lCbZero := alCat(".Ltramp_cbz_", cSym)
	lCbChk := alCat(".Ltramp_cbc_", cSym)
	lCbPush := alCat(".Ltramp_cbp_", cSym)
	__th_1 := acc
	__th_2 := alCons([]any{70, 1, 208}, __th_1)
	__th_3 := alCons([]any{10, 1, 0}, __th_2)
	__th_4 := alCons([]any{5, "e", lCbZero}, __th_3)
	__th_5 := alCons([]any{14, 2, 1, 32}, __th_4)
	__th_6 := alCons([]any{70, 0, 0}, __th_5)
	__th_7 := alCons([]any{11, 0, 63392}, __th_6)
	__th_8 := alCons([]any{22, 2, 0}, __th_7)
	__th_9 := alCons([]any{5, "ne", lCbChk}, __th_8)
	__th_10 := alCons([]any{70, 2, 0}, __th_9)
	__th_11 := alCons([]any{11, 2, 66624}, __th_10)
	__th_12 := alCons([]any{7, lCbPush}, __th_11)
	__th_13 := alCons([]any{0, lCbChk}, __th_12)
	__th_14 := alCons([]any{70, 0, 0}, __th_13)
	__th_15 := alCons([]any{11, 0, 69632}, __th_14)
	__th_16 := alCons([]any{22, 2, 0}, __th_15)
	__th_17 := alCons([]any{5, "ae", "rt_err_catch_depth"}, __th_16)
	__th_18 := alCons([]any{7, lCbPush}, __th_17)
	__th_19 := alCons([]any{0, lCbZero}, __th_18)
	__th_20 := alCons([]any{70, 2, 0}, __th_19)
	__th_21 := alCons([]any{11, 2, 8704}, __th_20)
	__th_22 := alCons([]any{0, lCbPush}, __th_21)
	__th_23 := alCons([]any{3, 2, 0, 1}, __th_22)
	__th_24 := alCons([]any{3, 2, 8, 5}, __th_23)
	__th_25 := alCons([]any{3, 2, 16, 4}, __th_24)
	__th_26 := alCons([]any{15, 0, "rt_bad_ret"}, __th_25)
	__th_27 := alCons([]any{3, 2, 24, 0}, __th_26)
	return alCons([]any{71, 208, 2}, __th_27)
}

// Clear this thread's ffi-last-err (TC[70048]) and, only on its 1 -> 0 transition, lock-decrement rt_lib_err_active
// inline (r10/r11 scratch, flags clobbered) as rt_ffi_clear_last_err does, with no call or extra runtime root: the
// count then equals the number of TCs holding an unread alien_last_error, which the TC-free leaf entry guard needs.
// Every SysV v2 entry and normal exit (`gs:` and `tc-r15`, exports and static callbacks) clears through it.
func xaBeX64TrampClearErrOnto(lSkip any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{70, 11, 70048}, __th_1)
	__th_3 := alCons([]any{28, 11, 11}, __th_2)
	__th_4 := alCons([]any{5, "e", lSkip}, __th_3)
	__th_5 := alCons([]any{150, 70048, 0}, __th_4)
	__th_6 := alCons([]any{15, 11, "rt_lib_err_active"}, __th_5)
	__th_7 := alCons([]any{4, 10, -1}, __th_6)
	__th_8 := alCons([]any{72, 11, 0, 10}, __th_7)
	return alCons([]any{0, lSkip}, __th_8)
}

// Helper: true if any instruction in `ir` has opcode `op`.
// local
func xaBeX64StHasOpP(ir any, op any) any {
	if (ir == nil) {
		return nil
	} else if (alHead(alHead(ir)) == op) {
		return true
	} else {
		return xaBeX64StHasOpP(alTail(ir), op)
	}
}

// Unit tests (positive and negative) for generalized dead in-place `movs{b,w,l}q` before equal/narrower stores.
func xaBeX64PeepSextSelftest() any {
	p1 := xaBeX64LivenessOpt(
		[]any{
			[]any{135, 2, 0, 0},
			[]any{145, 32, 2, 2},
			[]any{14, 6, 1, -4},
			[]any{148, 11, 0, 6, 1, 0},
			[]any{135, 0, 11, 0},
			[]any{136, 7, 0, 2},
			[]any{21},
		},
	)
	p2 := xaBeX64LivenessOpt([]any{[]any{143, 2, 0, 0}, []any{145, 16, 2, 2}, []any{144, 7, 0, 2}, []any{21}})
	p3 := xaBeX64LivenessOpt([]any{[]any{135, 2, 0, 0}, []any{145, 32, 2, 2}, []any{43, 7, 6, 2}, []any{21}})
	n1 := xaBeX64LivenessOpt(
		[]any{
			[]any{135, 2, 0, 0},
			[]any{145, 32, 2, 2},
			[]any{136, 7, 0, 2},
			[]any{23, 0, 2},
			[]any{21},
		},
	)
	n2 := xaBeX64LivenessOpt([]any{[]any{135, 2, 0, 0}, []any{145, 32, 2, 2}, []any{136, 2, 0, 2}, []any{21}})
	n3 := xaBeX64LivenessOpt([]any{[]any{135, 2, 0, 0}, []any{145, 32, 2, 2}, []any{3, 7, 0, 2}, []any{21}})
	n4 := xaBeX64LivenessOpt([]any{[]any{143, 2, 0, 0}, []any{145, 16, 2, 2}, []any{136, 7, 0, 2}, []any{21}})
	n5 := xaBeX64LivenessOpt([]any{[]any{135, 2, 0, 0}, []any{145, 32, 2, 2}, []any{43, 7, 2, 2}, []any{21}})
	if ((!(alTruthy(xaBeX64StHasOpP(p1, 145)))) &&
		(!(alTruthy(xaBeX64StHasOpP(p2, 145)))) &&
		(!(alTruthy(xaBeX64StHasOpP(p3, 145)))) &&
		alTruthy(xaBeX64StHasOpP(n1, 145)) &&
		alTruthy(xaBeX64StHasOpP(n2, 145)) &&
		alTruthy(xaBeX64StHasOpP(n3, 145)) &&
		alTruthy(xaBeX64StHasOpP(n4, 145)) &&
		alTruthy(xaBeX64StHasOpP(n5, 145))) {
		return true
	} else {
		panic("x64 selftest: dead movs{b,w,l}q peephole regression")
	}
}

// Unit tests (positive and negative) for non-zero guarded `bsf`/`bsr` `mov $imm, r11; cmove` elimination.
func xaBeX64PeepCtzSelftest() any {
	p1 := xaBeX64LivenessOpt(
		[]any{
			[]any{28, 2, 2},
			[]any{5, "e", ".Lz"},
			[]any{4, 11, 64},
			[]any{78, 0, 2},
			[]any{76, "e", 0, 11},
			[]any{21},
			[]any{0, ".Lz"},
			[]any{4, 0, 0},
			[]any{21},
		},
	)
	p2 := xaBeX64LivenessOpt(
		[]any{
			[]any{10, 2, 0},
			[]any{5, "e", ".Lz"},
			[]any{4, 11, 127},
			[]any{139, 0, 2},
			[]any{76, "e", 0, 11},
			[]any{33, 0, 63},
			[]any{21},
			[]any{0, ".Lz"},
			[]any{4, 0, 64},
			[]any{21},
		},
	)
	p3 := xaBeX64LivenessOpt(
		[]any{
			[]any{28, 1, 1},
			[]any{5, "ne", ".Lhit"},
			[]any{4, 0, 0},
			[]any{21},
			[]any{0, ".Lhit"},
			[]any{4, 11, 64},
			[]any{78, 0, 1},
			[]any{76, "e", 0, 11},
			[]any{21},
		},
	)
	n1 := xaBeX64LivenessOpt(
		[]any{
			[]any{28, 2, 2},
			[]any{5, "ne", ".Lz"},
			[]any{4, 11, 64},
			[]any{78, 0, 2},
			[]any{76, "e", 0, 11},
			[]any{21},
			[]any{0, ".Lz"},
			[]any{4, 0, 0},
			[]any{21},
		},
	)
	n2 := xaBeX64LivenessOpt(
		[]any{
			[]any{28, 6, 6},
			[]any{5, "e", ".Lmid"},
			[]any{28, 2, 2},
			[]any{5, "e", ".Lz"},
			[]any{0, ".Lmid"},
			[]any{4, 11, 64},
			[]any{78, 0, 2},
			[]any{76, "e", 0, 11},
			[]any{21},
			[]any{0, ".Lz"},
			[]any{4, 0, 0},
			[]any{21},
		},
	)
	n3 := xaBeX64LivenessOpt(
		[]any{
			[]any{28, 6, 6},
			[]any{5, "e", ".Lz"},
			[]any{4, 11, 64},
			[]any{78, 0, 2},
			[]any{76, "e", 0, 11},
			[]any{21},
			[]any{0, ".Lz"},
			[]any{4, 0, 0},
			[]any{21},
		},
	)
	n4 := xaBeX64LivenessOpt(
		[]any{
			[]any{28, 2, 2},
			[]any{5, "e", ".Lz"},
			[]any{4, 11, 64},
			[]any{78, 0, 2},
			[]any{76, "e", 0, 11},
			[]any{23, 0, 11},
			[]any{21},
			[]any{0, ".Lz"},
			[]any{4, 0, 0},
			[]any{21},
		},
	)
	n5 := xaBeX64LivenessOpt(
		[]any{
			[]any{28, 1, 1},
			[]any{5, "ne", ".Lhit"},
			[]any{7, ".Lhit"},
			[]any{0, ".Lhit"},
			[]any{4, 11, 64},
			[]any{78, 0, 1},
			[]any{76, "e", 0, 11},
			[]any{21},
		},
	)
	if ((!(alTruthy(xaBeX64StHasOpP(p1, 76)))) &&
		(!(alTruthy(xaBeX64StHasOpP(p2, 76)))) &&
		(!(alTruthy(xaBeX64StHasOpP(p3, 76)))) &&
		alTruthy(xaBeX64StHasOpP(n1, 76)) &&
		alTruthy(xaBeX64StHasOpP(n2, 76)) &&
		alTruthy(xaBeX64StHasOpP(n3, 76)) &&
		alTruthy(xaBeX64StHasOpP(n4, 76)) &&
		alTruthy(xaBeX64StHasOpP(n5, 76))) {
		return true
	} else {
		panic("x64 selftest: non-zero bsf/bsr cmove peephole regression")
	}
}

// AIR-L module for the 64-bit rotate idiom selftests (shared shape on both backends): three rotates (or, xor, add
// combines, both half orders) and seven near misses (counts not summing to 64, a half with a second use, two
// sources, an arithmetic shift, 32-bit operands, and BigInt `imm-i` counts past the fixnum range in either half,
// Neon 98cef53d MEDIUM-1) that must keep their shifts.
func xaBeX64RotSelftestSrc() any {
	return "(air-module rot_mod\n     (func rot_p1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_p2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (b i64) (l.shr x (i 1)))\n         (= (a i64) (l.shl x (i 63)))\n         (= (d i64) (l.xor b a))\n         (ret d)))\n     (func rot_p3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 7)))\n         (= (b i64) (l.shr x (i 57)))\n         (= (d i64) (l.add b a))\n         (= (e i64) (l.mul d y))\n         (ret e)))\n     (func rot_n1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 32)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (= (e i64) (l.add d a))\n         (ret e)))\n     (func rot_n3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr y (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n4 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.sar x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n5 ((x i32)) -> (i32)\n       (attrs (effects) (caps))\n       (block entry ((x i32))\n         (= (a i32) (l.shl x (i 31)))\n         (= (b i32) (l.shr x (i 1)))\n         (= (d i32) (l.or a b))\n         (ret d)))\n     (func rot_n6 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 4611686018427387904)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n7 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i -9223372036854775808)))\n         (= (d i64) (l.or a b))\n         (ret d))))"
}

// Counts of the 64-bit rotates `(183 r k)` in an x86-64 IR list, in order.
// local
func xaBeX64StRor64Cnts(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == 183)) {
		return xaBeX64StRor64Cnts(alTail(ir), alCons(nth(2, alHead(ir)), acc))
	} else {
		return xaBeX64StRor64Cnts(alTail(ir), acc)
	}
}

// The rotate idiom lowers to one `ror r64, 64-k` with no shift left over (full and fast RA), and every near miss
// keeps its shifts and gets no rotate. Op 183 sizes and encodes identically with the Win64 and tc-r15 (Android
// x86-64) object options, where op 182 is the 8-byte page-probe pseudo-op (Neon 98cef53d CRITICAL-1).
func xaBeX64RotateSelftest() any {
	pr := xaAirParseStr(xaBeX64RotSelftestSrc())
	full := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileMod(alTail(pr), map[any]any{}, xaCmodNew(), nil) }; return xaAirErr("rot parse") }()
	fast := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileMod(alTail(pr), map[any]any{}, xaCmodNew(), true) }; return xaAirErr("rot parse") }()
	fi := func() any { if alTruthy(xaAirErrP(full)) { return nil }; return nth(0, alTail(full)) }()
	ai := func() any { if alTruthy(xaAirErrP(fast)) { return nil }; return nth(0, alTail(fast)) }()
	r9 := []any{183, 9, 33}
	if ((!alTruthy(xaAirErrP(full))) &&
		(!alTruthy(xaAirErrP(fast))) &&
		alEqual(xaBeX64StRor64Cnts(nth(0, fi), nil), []any{33}) &&
		alEqual(xaBeX64StRor64Cnts(nth(1, fi), nil), []any{1}) &&
		alEqual(xaBeX64StRor64Cnts(nth(2, fi), nil), []any{57}) &&
		alEqual(xaBeX64StRor64Cnts(nth(0, ai), nil), []any{33}) &&
		alEqual(xaBeX64StRor64Cnts(nth(2, ai), nil), []any{57}) &&
		(!(alTruthy(xaBeX64StHasOpP(nth(0, fi), 34)))) &&
		(!(alTruthy(xaBeX64StHasOpP(nth(0, fi), 35)))) &&
		(!(alTruthy(xaBeX64StHasOpP(nth(1, fi), 34)))) &&
		(!(alTruthy(xaBeX64StHasOpP(nth(1, fi), 35)))) &&
		(xaBeX64StRor64Cnts(nth(3, fi), nil) == nil) &&
		alTruthy(xaBeX64StHasOpP(nth(3, fi), 35)) &&
		(xaBeX64StRor64Cnts(nth(4, fi), nil) == nil) &&
		alTruthy(xaBeX64StHasOpP(nth(4, fi), 35)) &&
		(xaBeX64StRor64Cnts(nth(5, fi), nil) == nil) &&
		alTruthy(xaBeX64StHasOpP(nth(5, fi), 35)) &&
		(xaBeX64StRor64Cnts(nth(6, fi), nil) == nil) &&
		alTruthy(xaBeX64StHasOpP(nth(6, fi), 36)) &&
		(xaBeX64StRor64Cnts(nth(7, fi), nil) == nil) &&
		(xaBeX64StRor64Cnts(nth(8, fi), nil) == nil) &&
		(xaBeX64StRor64Cnts(nth(9, fi), nil) == nil) &&
		(xaBeX64StRor64Cnts(nth(8, ai), nil) == nil) &&
		(xaBeX64StRor64Cnts(nth(9, ai), nil) == nil) &&
		(xaInstSize(r9, 0) == 4) &&
		(xaInstSizeOpts(r9, 0, true) == 4) &&
		alEqual(xaEncInstRawOpts(r9, 0, map[any]any{}, nil, true, true), xaEncRor64Raw(9, 33, nil)) &&
		alEqual(xaEncInstRawOpts(r9, 0, map[any]any{}, nil, nil, true), xaEncInstRaw(r9, 0, map[any]any{}, nil))) {
		return true
	} else {
		panic("x64 selftest: 64-bit rotate idiom (ror r64) regression")
	}
}

// Helper: build a stub AIR-L instruction with op and optional symbolic callee arg.
// local
func xaBeX64StNhrIns(op any, callee any) any {
	return xaAirMkInst(
		nil,
		op,
		func() any { if (callee == nil) { return nil }; return []any{[]any{alSym("imm-sym"), callee}} }(),
		nil,
		nil,
		nil,
	)
}

// Helper: build a minimal one-block AIR-L function from an explicit instruction list.
// local
func xaBeX64StNhrFn(name any, insts any) any {
	return xaAirMkFn(
		name,
		nil,
		nil,
		nil,
		nil,
		[]any{xaAirMkBlk(nil, nil, nil, insts, xaAirMkTerm(alSym("ret"), nil, nil, nil), nil)},
		nil,
		nil,
		nil,
		nil,
	)
}

// Selftest: no-heap-regs GFP rejects hp/hl-reading RT helpers, l.arena.*, and transitive non-tail callers.
func xaBeX64NhrHardenSelftest() any {
	fnPure := xaBeX64StNhrFn("nhr_pure", nil)
	fnOkcall := xaBeX64StNhrFn("nhr_okcall", []any{xaBeX64StNhrIns(alSym("call"), "nhr_pure")})
	fnSbuf := xaBeX64StNhrFn("nhr_sbuf", []any{xaBeX64StNhrIns(alSym("call.rt"), "rt_w1d_strbuf_writable")})
	fnEq := xaBeX64StNhrFn("nhr_eq", []any{xaBeX64StNhrIns(alSym("call.rt"), "rt_b_equal")})
	fnMap := xaBeX64StNhrFn("nhr_map", []any{xaBeX64StNhrIns(alSym("call.rt"), "rt_b_map_get")})
	fnAr := xaBeX64StNhrFn("nhr_ar", []any{xaBeX64StNhrIns(alSym("l.arena.enter"), nil)})
	fnBadcall := xaBeX64StNhrFn("nhr_badcall", []any{xaBeX64StNhrIns(alSym("call"), "nhr_eq")})
	fnDot := xaBeX64StNhrFn(
		"nhr_dot",
		[]any{
			xaBeX64StNhrIns(alSym("call.rt"), "rt_b_f64_vec_dot_u"),
			xaBeX64StNhrIns(alSym("call.rt"), "rt_b_f64_vec_sum_u"),
		},
	)
	fnAxpy := xaBeX64StNhrFn("nhr_axpy", []any{xaBeX64StNhrIns(alSym("call.rt"), "rt_fbip_f64_vec_axpy_u")})
	m := xaBeX64ComputeNhrFns([]any{fnPure, fnOkcall, fnSbuf, fnEq, fnMap, fnAr, fnBadcall, fnDot, fnAxpy})
	if (alTruthy(m) &&
		alHas(m, "nhr_pure") &&
		alHas(m, "nhr_okcall") &&
		(!(alHas(m, "nhr_sbuf"))) &&
		(!(alHas(m, "nhr_eq"))) &&
		(!(alHas(m, "nhr_map"))) &&
		(!(alHas(m, "nhr_ar"))) &&
		(!(alHas(m, "nhr_badcall"))) &&
		alHas(m, "nhr_dot") &&
		(!(alHas(m, "nhr_axpy")))) {
		return true
	} else {
		panic("x64 selftest: no-heap-regs hardening regression")
	}
}

// Shared AIR-L fixture exercising exact-width volatile load/store, hardware I/O fences, and legacy fences.
func xaBeX64MmioSelftestSrc() any {
	return "(air-module mmio_be_st\n     (func mmio_rw32 ((p ptr) (v i32)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v i32))\n         (l.store.vol (type i32) p (i 4) v)\n         (l.fence io-rel)\n         (= (r32 i32) (l.load.vol (type i32) p (i 0)))\n         (= (r64 i64) (l.zext (type i64) r32))\n         (l.fence (ord io-acq))\n         (ret r64)))\n     (func mmio_rw64 ((p ptr) (v0 i64) (v1 i64)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v0 i64) (v1 i64))\n         (l.store.vol (type i64) p (i 0) v0)\n         (l.store.vol (type i64) p (i 8) v1)\n         (l.fence (attr ordering \"io-seq\"))\n         (= (d0 i64) (l.load.vol (type i64) p (i 0)))\n         (= (d1 i64) (l.load.vol (type i64) p (i 0)))\n         (ret d1)))\n     (func mmio_pair64 ((p ptr)) -> (i64)\n       (attrs (effects read sync) (caps))\n       (block entry ((p ptr))\n         (= (a i64) (l.load.vol (type i64) p (i 0)))\n         (= (b i64) (l.load.vol (type i64) p (i 8)))\n         (= (s i64) (l.add a b))\n         (ret s)))\n     (func fence_legacy ((p ptr)) -> (i64)\n       (attrs (effects write sync) (caps))\n       (block entry ((p ptr))\n         (l.fence (ord sc))\n         (l.fence (ord acq))\n         (l.fence (ord rel))\n         (ret (i 0)))))"
}

// Count non-rbp x86-64 loads (`op 2`) or stores (`op 3`/`142`) in an IR list for MMIO preservation checks.
// local
func xaBeX64StNonfpMemCnt(ir any, storeP any, n any) any {
	if (ir == nil) {
		return n
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		hit := func() any { if alTruthy(storeP) { return (((op == 3) || (op == 142)) && (!(nth(1, ins) == 5))) }; return ((op == 2) && (!(nth(2, ins) == 5))) }()
		return xaBeX64StNonfpMemCnt(
			alTail(ir),
			storeP,
			func() any { if alTruthy(hit) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Collect opcode-186 fence kinds in order from an x86-64 IR list.
// local
func xaBeX64StFenceKinds(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if (pairp(alHead(ir)) && (alHead(alHead(ir)) == 186)) {
		return xaBeX64StFenceKinds(alTail(ir), alCons(nth(1, alHead(ir)), acc))
	} else {
		return xaBeX64StFenceKinds(alTail(ir), acc)
	}
}

// Verify x86-64 lowering, peephole preservation, encoding, and sanity checks for volatile MMIO ops and op 186 fences.
func xaBeX64MmioSelftest() any {
	pr := xaAirParseStr(xaBeX64MmioSelftestSrc())
	full := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileMod(alTail(pr), map[any]any{}, xaCmodNew(), nil) }; return xaAirErr("mmio parse") }()
	fast := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileMod(alTail(pr), map[any]any{}, xaCmodNew(), true) }; return xaAirErr("mmio parse") }()
	fi := func() any { if alTruthy(xaAirErrP(full)) { return nil }; return nth(0, alTail(full)) }()
	ai := func() any { if alTruthy(xaAirErrP(fast)) { return nil }; return nth(0, alTail(fast)) }()
	rw32 := func() any { if (fi == nil) { return nil }; return nth(0, fi) }()
	rw64 := func() any { if (fi == nil) { return nil }; return nth(1, fi) }()
	rw64P := func() any { if (rw64 == nil) { return nil }; return xaPeepholeO2(rw64) }()
	leg := func() any { if (fi == nil) { return nil }; return nth(3, fi) }()
	if ((!alTruthy(xaAirErrP(full))) &&
		(!alTruthy(xaAirErrP(fast))) &&
		alTruthy(xaBeX64StHasOpP(rw32, 136)) &&
		alTruthy(xaBeX64StHasOpP(rw32, 135)) &&
		(!(alTruthy(xaBeX64StHasOpP(rw32, 73)))) &&
		alEqual(xaBeX64StFenceKinds(rw32, nil), []any{1, 0}) &&
		alEqual(xaBeX64StFenceKinds(nth(0, ai), nil), []any{1, 0}) &&
		alEqual(xaBeX64StFenceKinds(rw64, nil), []any{2}) &&
		(xaBeX64StNonfpMemCnt(rw64, true, 0) == 2) &&
		(xaBeX64StNonfpMemCnt(rw64, nil, 0) == 2) &&
		(xaBeX64StNonfpMemCnt(rw64P, nil, 0) == 2) &&
		alTruthy(xaBeX64StHasOpP(leg, 73)) &&
		(xaBeX64StFenceKinds(leg, nil) == nil) &&
		(xaOpId("fence") == 186) &&
		(xaInstSize([]any{186, 0}, 0) == 3) &&
		(xaInstSizeOpts([]any{186, 2}, 0, true) == 3) &&
		alEqual(xaEncInstRaw([]any{186, 0}, 0, map[any]any{}, nil), []any{xaPk3(15, 174, 232)}) &&
		alEqual(xaEncInstRaw([]any{186, 1}, 0, map[any]any{}, nil), []any{xaPk3(15, 174, 248)}) &&
		alEqual(xaEncInstRaw([]any{186, 2}, 0, map[any]any{}, nil), []any{xaPk3(15, 174, 240)}) &&
		alEqual(xaGasInst([]any{186, 0}), "  lfence\n") &&
		alEqual(xaGasInst([]any{186, 1}), "  sfence\n") &&
		alEqual(xaGasInst([]any{186, 2}), "  mfence\n") &&
		(xaBeX64ChkOneInst([]any{186, 0}, 0, nil) == nil) &&
		(xaBeX64ChkOneInst([]any{186, 1}, 0, nil) == nil) &&
		(xaBeX64ChkOneInst([]any{186, 2}, 0, nil) == nil) &&
		(!(xaBeX64ChkOneInst([]any{186, 3}, 0, nil) == nil)) &&
		(xaBeX64ChkOneInst([]any{184, 0, 1}, 0, nil) == nil) &&
		(xaBeX64ChkOneInst([]any{185, 8, 1}, 0, nil) == nil) &&
		(xaInstSize([]any{184, 0, 1}, 0) == 4) &&
		(xaInstSize([]any{185, 8, 1}, 0) == 5)) {
		return true
	} else {
		panic("x64 selftest: MMIO volatile load/store and op 186 fence regression")
	}
}

// Verify exact CFG-sound CRF `cs -> r11` demotion across positive (loop, disjoint r11, dead-before-call)
// and negative (live-across-call, live-on-entry, r11 overlap, dead-write clobber, same-ins, mov-ripr) shapes.
func xaBeX64CrfDemoteSelftest() any {
	kept := []any{alCons(-16, 3)}
	pLoop := []any{
		[]any{0, "f1"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{1, 3, 7},
		[]any{0, 1},
		[]any{23, 0, 3},
		[]any{12, 6, 1},
		[]any{28, 6, 6},
		[]any{5, "g", 1},
		[]any{14, 11, 7, 8},
		[]any{2, 0, 11, 0},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	pCall := []any{
		[]any{0, "f2"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{148, 3, 7, 6, 0, 0},
		[]any{3, 3, 8, 0},
		[]any{9, "xfn_cal"},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nCall := []any{
		[]any{0, "f3"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{1, 3, 7},
		[]any{9, "xfn_cal"},
		[]any{23, 0, 3},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nEnt := []any{
		[]any{0, "f4"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{23, 0, 3},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nOvl := []any{
		[]any{0, "f5"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{1, 3, 7},
		[]any{1, 11, 6},
		[]any{23, 0, 3},
		[]any{23, 0, 11},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nDwcs := []any{
		[]any{0, "f6"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{1, 11, 6},
		[]any{4, 3, 9},
		[]any{1, 0, 11},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nDw11 := []any{
		[]any{0, "f7"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{1, 3, 7},
		[]any{4, 11, 9},
		[]any{1, 0, 3},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nBoth := []any{
		[]any{0, "f8"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{1, 11, 7},
		[]any{1, 3, 11},
		[]any{1, 0, 3},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	nRipr := []any{
		[]any{0, "f9"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{1, 3, 7},
		[]any{17, "xg", 3},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	r1 := xaBeX64CrfDemoteLoop(pLoop, kept, map[any]any{}, nil)
	r2 := xaBeX64CrfDemoteLoop(pCall, kept, map[any]any{}, nil)
	if ((alTail(r1) == nil) &&
		alEqual(nth(6, alHead(r1)), []any{1, 11, 7}) &&
		alEqual(nth(8, alHead(r1)), []any{23, 0, 11}) &&
		(alTail(r2) == nil) &&
		alEqual(nth(6, alHead(r2)), []any{148, 11, 7, 6, 0, 0}) &&
		alEqual(nth(7, alHead(r2)), []any{3, 11, 8, 0}) &&
		alEqual(alTail(xaBeX64CrfDemoteLoop(nCall, kept, map[any]any{}, nil)), kept) &&
		alEqual(alTail(xaBeX64CrfDemoteLoop(nEnt, kept, map[any]any{}, nil)), kept) &&
		alEqual(alTail(xaBeX64CrfDemoteLoop(nOvl, kept, map[any]any{}, nil)), kept) &&
		alEqual(alTail(xaBeX64CrfDemoteLoop(nDwcs, kept, map[any]any{}, nil)), kept) &&
		alEqual(alTail(xaBeX64CrfDemoteLoop(nDw11, kept, map[any]any{}, nil)), kept) &&
		alEqual(alTail(xaBeX64CrfDemoteLoop(nBoth, kept, map[any]any{}, nil)), kept) &&
		alEqual(alTail(xaBeX64CrfDemoteLoop(nRipr, kept, map[any]any{}, nil)), kept)) {
		return true
	} else {
		panic("x64 selftest: CRF cs->r11 demotion regression")
	}
}

// Fixture: a framed allocation-free leaf after the forward peephole folded its epilogue reloads of the never-written
// `r12`/`r13`, behind a prologue `push-i hdr`. It saves `rbx` (reloaded), `r12`, `r13` and a scratch `rbx` copy at
// `-56` (never read), then guard-traps to rt_err_i64_val.
// local
func xaBeX64StDssNhrIr(hdr any) any {
	return []any{
		[]any{0, "f_nhr"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, hdr},
		[]any{12, 4, 56},
		[]any{3, 5, -16, 3},
		[]any{3, 5, -40, 12},
		[]any{3, 5, -48, 13},
		[]any{3, 5, -56, 3},
		[]any{13, 6, 7},
		[]any{5, "ne", 1},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
		[]any{0, 1},
		[]any{1, 7, 6},
		[]any{9, "rt_err_i64_val"},
		[]any{75},
	}
}

// Dead-slot-store elimination over xa-be-x64-st-dss-nhr-ir `hdr`: the kept-store flags of slots -40, -48 and -56.
// local
func xaBeX64StDssNhrKept(hdr any) any {
	ir := xaBeX64StDssNhrIr(hdr)
	out := xaBeX64DssFilter(ir, -8, -1000000000, xaBeX64DssScan(ir, map[any]any{}), nil)
	return []any{
		xaBeX64IrHasExactOpP(out, []any{3, 5, -40, 12}),
		xaBeX64IrHasExactOpP(out, []any{3, 5, -48, 13}),
		xaBeX64IrHasExactOpP(out, []any{3, 5, -56, 3}),
	}
}

// Selftest: dead-slot-store elimination keeps the `r12`/`r13` save slots a no-heap-regs header declares (an error trap
// makes rt_restore_heap_regs reload them, so dropping a save leaves it loading stale stack bytes into r12/r13), drops
// them under a plain `push-i 0` header, drops dead local emergency scratch saves even with variadic GC-slot `lea` or
// another block's `movsd` scratch reuse, and still bails on `lea` into `[safe-slot-min, gc-floor)`.
func xaBeX64DssNhrSelftest() any {
	emgIr := []any{
		[]any{0, "f_emg"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 2},
		[]any{12, 4, 48},
		[]any{3, 5, -48, 1},
		[]any{1, 1, 7},
		[]any{3, 5, -40, 1},
		[]any{2, 1, 5, -48},
		[]any{3, 5, -48, 1},
		[]any{1, 1, 6},
		[]any{3, 5, -32, 1},
		[]any{2, 1, 5, -48},
		[]any{14, 6, 5, -24},
		[]any{4, 7, 1},
		[]any{9, "rt_b_string_append"},
		[]any{0, 9},
		[]any{96, 5, -48, 0},
		[]any{95, 0, 5, -48},
		[]any{2, 0, 5, -40},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	emgOut := xaBeX64LivenessOptR3(emgIr, nil, nil, nil, -1000000000, nil)
	dssGcLea := xaBeX64DssScanEx(
		[]any{[]any{14, 6, 5, -24}, []any{3, 5, -48, 1}, []any{21}},
		-24,
		-1000000000,
		map[any]any{},
	)
	dssRawLea := xaBeX64DssScanEx(
		[]any{[]any{14, 6, 5, -48}, []any{3, 5, -48, 1}, []any{21}},
		-24,
		-1000000000,
		map[any]any{},
	)
	dssFr := []any{
		alSym("x64-frame"),
		true,
		nil,
		4,
		0,
		5,
		0,
		nil,
		nil,
		map[any]any{},
		-80,
		-96,
		-112,
		-128,
		144,
		144,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
		nil,
		0,
		true,
	}
	dssCatchStr := xaBeX64DeadSlotStores(
		[]any{
			[]any{0, "f_dss_catch_s"},
			[]any{3, 5, -56, 3},
			[]any{15, 0, ".Lh"},
			[]any{9, "xfn_risky"},
			[]any{7, ".Lok"},
			[]any{0, ".Lok"},
			[]any{21},
			[]any{0, ".Lh"},
			[]any{2, 0, 5, -56},
			[]any{21},
		},
		dssFr,
		-1000000000,
		nil,
	)
	dssCatchInt := xaBeX64DeadSlotStores(
		[]any{
			[]any{0, "f_dss_catch_i"},
			[]any{3, 5, -56, 3},
			[]any{15, 0, 7},
			[]any{9, "xfn_risky"},
			[]any{7, 8},
			[]any{0, 8},
			[]any{21},
			[]any{0, 7},
			[]any{2, 0, 5, -56},
			[]any{21},
		},
		dssFr,
		-1000000000,
		nil,
	)
	dssCfgDead := xaBeX64DeadSlotStores(
		[]any{
			[]any{0, "f_dss_cfg_dead"},
			[]any{3, 5, -56, 3},
			[]any{7, ".Lb1"},
			[]any{0, ".Lb1"},
			[]any{3, 5, -56, 1},
			[]any{2, 0, 5, -56},
			[]any{21},
		},
		dssFr,
		-1000000000,
		nil,
	)
	dssUfr := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		[]any{"rbx", "r14", "r15"},
		[]any{alCons("rbx", -16), alCons("r14", -24), alCons("r15", -32)},
		map[any]any{},
		-48,
		-64,
		-80,
		-96,
		96,
		104,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		8,
		map[any]any{},
		nil,
		0,
		true,
	}
	dssTrap := xaBeX64DeadSlotStores(
		[]any{
			[]any{0, "f_dss_trap"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 0},
			[]any{12, 4, 96},
			[]any{3, 5, -16, 3},
			[]any{3, 5, -24, 14},
			[]any{3, 5, -32, 15},
			[]any{3, 5, -40, 1},
			[]any{70, 3, 528},
			[]any{9, "rt_err_type"},
			[]any{75},
		},
		dssUfr,
		-1000000000,
		nil,
	)
	if (alEqual(xaBeX64StDssNhrKept(1515870806), []any{true, true, nil}) &&
		alEqual(xaBeX64StDssNhrKept(1515870800), []any{true, nil, nil}) &&
		alEqual(xaBeX64StDssNhrKept(1515870726), []any{nil, true, nil}) &&
		alEqual(xaBeX64StDssNhrKept(0), []any{nil, nil, nil}) &&
		(!(alTruthy(xaBeX64IrHasExactOpP(emgOut, []any{3, 5, -48, 1})))) &&
		(!(alTruthy(xaBeX64IrHasExactOpP(emgOut, []any{2, 1, 5, -48})))) &&
		(!(alEq(dssGcLea, alSym("bail")))) &&
		alEq(dssRawLea, alSym("bail")) &&
		alTruthy(xaBeX64IrHasExactOpP(dssCatchStr, []any{3, 5, -56, 3})) &&
		alTruthy(xaBeX64IrHasExactOpP(dssCatchInt, []any{3, 5, -56, 3})) &&
		(!(alTruthy(xaBeX64IrHasExactOpP(dssCfgDead, []any{3, 5, -56, 3})))) &&
		alTruthy(xaBeX64IrHasExactOpP(dssCfgDead, []any{3, 5, -56, 1})) &&
		alTruthy(xaBeX64IrHasExactOpP(dssTrap, []any{3, 5, -16, 3})) &&
		alTruthy(xaBeX64IrHasExactOpP(dssTrap, []any{3, 5, -24, 14})) &&
		alTruthy(xaBeX64IrHasExactOpP(dssTrap, []any{3, 5, -32, 15})) &&
		(!(alTruthy(xaBeX64IrHasExactOpP(dssTrap, []any{3, 5, -40, 1}))))) {
		return true
	} else {
		panic("x64 selftest: dead-slot-store / emergency-scratch liveness regression failed")
	}
}

// Golden SIB vector move encodings `(ins . hex)` (xa-enc-vsib-raw): rbp / r13 bases at disp 0 keep a disp8 0, rsp /
// r12 bases and r12 / r13 indexes, REX.R/X/B and VEX ~R/~X/~B, disp8 and disp32, both SSE and both VEX.256 kinds.
// local
func xaBeX64StVsibGolden() any {
	return []any{
		alCons([]any{210, 0, 0, 1, 0, 0, 0}, "660f100408"),
		alCons([]any{210, 15, 5, 1, 0, 0, 0}, "66440f107c0d00"),
		alCons([]any{210, 0, 13, 0, 0, 0, 1}, "f3410f6f440500"),
		alCons([]any{210, 8, 13, 12, -129, 3, 1}, "f3470f6f84e57fffffff"),
		alCons([]any{211, 4, 0, 7, 127, 3, 0}, "660f117cc47f"),
		alCons([]any{211, 12, 13, 15, 128, 0, 3}, "c4017e7fbc2c80000000"),
		alCons([]any{210, 0, 0, 1, 0, 0, 2}, "c4e17d100408"),
	}
}

// True when every golden case of `gs` passes the MIR checker and encodes to its bytes at its size-table length.
// local
func xaBeX64StVsibGoldenOk(gs any) any {
	if (gs == nil) {
		return true
	} else if alTruthy(func() any {
		chs := xaEncInstRaw(alHead(alHead(gs)), 0, map[any]any{}, nil)
		return (alEqual(xaChunksToHexSafe(reverse(chs)), alTail(alHead(gs))) &&
			(xaInstSize(alHead(alHead(gs)), 0) == xaEncChunksLen(chs, 0)) &&
			(xaBeX64ChkOneInst(alHead(alHead(gs)), 0, nil) == nil))
	}()) {
		return xaBeX64StVsibGoldenOk(alTail(gs))
	} else {
		return nil
	}
}

// Size-table mismatches (from `bad`) over encodings n..16127 of the SIB vector move matrix: bases {rax, rbp, rsp, r8,
// r12, r13} x indexes {rax, rcx, rbp, r8, r12, r13} x xmm {0, 7, 8, 15} x scales {1, 8} x displacements {0, 8, 127,
// 128, -128, -129, 4096} x kinds 0..3 x load / store.
// local
func xaBeX64StVsibMatrix(n any, bad any) any {
	if (n >= 16128) {
		return bad
	} else {
		q1 := alWrap(alDiv(n, 6))
		q2 := alWrap(alDiv(q1, 6))
		q3 := alWrap(alDiv(q2, 4))
		q4 := alWrap(alDiv(q3, 2))
		q5 := alWrap(alDiv(q4, 7))
		b := nth(alMod(n, 6), []any{0, 5, 4, 8, 12, 13})
		i := nth(alMod(q1, 6), []any{0, 1, 5, 8, 12, 13})
		x := nth(alMod(q2, 4), []any{0, 7, 8, 15})
		sc := alWrap((3 * alMod(q3, 2)))
		d := nth(alMod(q4, 7), []any{0, 8, 127, 128, -128, -129, 4096})
		k := alMod(q5, 4)
		ins := func() any { if (alWrap(alDiv(q5, 4)) == 0) { return []any{210, x, b, i, d, sc, k} }; return []any{211, b, i, x, d, sc, k} }()
		return xaBeX64StVsibMatrix(
			alWrap((n + 1)),
			func() any { if (xaInstSize(ins, 0) == xaEncChunksLen(xaEncInstRaw(ins, 0, map[any]any{}, nil), 0)) { return bad }; return alWrap((bad + 1)) }(),
		)
	}
}

// Vector address selection (xa-be-x64-v-mem-addr) over vregs b (r13), i (r12), sp (rsp) and a spilled s: `(base idx
// disp sc)` with the scratch-r11 load it emits, or nil when the address needs the slow path.
// local
func xaBeX64StVsibAddr(ob any, oo any, ext any) any {
	fr := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		0,
		nil,
		nil,
		map[any]any{},
		-16,
		-24,
		-32,
		-40,
		48,
		48,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	vm := alPut(alPut(alPut(alPut(map[any]any{}, "s", 3), "sp", 2), "i", 1), "b", 0)
	lm := alPut(alPut(alPut(alPut(map[any]any{}, 3, []any{alSym("gc-slot"), 2}), 2, "rsp"), 1, "r12"), 0, "r13")
	ad := xaBeX64VMemAddr(ob, oo, ext, lm, vm, fr, []any{nil, nil, xaCmodNew()})
	if (ad == nil) {
		return nil
	} else {
		return []any{nth(0, ad), nth(1, ad), nth(2, ad), nth(3, ad), nth(0, nth(4, ad))}
	}
}

// AIR fixture for the vector offset fold (xa-be-x64-vsib-fold-fn): o and p fold into their vector uses, q keeps a
// non-vector use and r is returned, so both stay.
// local
func xaBeX64StVsibFoldSrc() any {
	return "(air-module vf\n     (func vf ((b val) (x i64) (y i64)) -> (i64)\n       (attrs (effects read write) (caps))\n       (block entry ((b val) (x i64) (y i64))\n         (= (o i64) (l.add x (i 24)))\n         (= (p i64) (l.sub x (i 8)))\n         (= (q i64) (l.add (i 16) y))\n         (= (r i64) (l.add y (i 8)))\n         (= (v (v f64 2)) (v.load (type (v f64 2)) b o))\n         (v.store (type (v f64 2)) b p v)\n         (= (w (v f64 2)) (v.load (type (v f64 2)) b q))\n         (= (z i64) (l.add r q))\n         (ret z))))"
}

// Selftest of the SIB vector moves 210 / 211: golden encodings, the size table over the whole encoding matrix, MIR
// checker rejections (rsp index, kind, scale), address selection (swap, spill, displacement limits) and the fold.
func xaBeX64VsibSelftest() any {
	pr := xaAirParseStr(xaBeX64StVsibFoldSrc())
	fn0 := func() any { if alTruthy(alHead(pr)) { return alHead(xaAirModFuncs(alTail(pr))) }; return nil }()
	fn1 := func() any { if (fn0 == nil) { return nil }; return xaBeX64VsibFoldFn(fn0) }()
	ins1 := func() any { if (fn1 == nil) { return nil }; return xaAirBlkInsts(alVecRef(xaAirFnBlocks(fn1), 0)) }()
	vt1 := func() any { if (fn1 == nil) { return nil }; return xaAirFnValtbl(fn1) }()
	if (alTruthy(xaBeX64StVsibGoldenOk(xaBeX64StVsibGolden())) &&
		(xaBeX64StVsibMatrix(0, 0) == 0) &&
		(!(xaBeX64ChkOneInst([]any{210, 0, 8, 4, 0, 0, 0}, 0, nil) == nil)) &&
		(!(xaBeX64ChkOneInst([]any{211, 8, 4, 0, 0, 0, 1}, 0, nil) == nil)) &&
		(!(xaBeX64ChkOneInst([]any{210, 0, 8, 1, 0, 0, 4}, 0, nil) == nil)) &&
		(!(xaBeX64ChkOneInst([]any{211, 8, 1, 0, 0, 4, 0}, 0, nil) == nil)) &&
		alEqual(xaBeX64StVsibAddr([]any{alSym("var"), "b"}, []any{alSym("var"), "i"}, nil), []any{13, 12, 0, 0, nil}) &&
		alEqual(xaBeX64StVsibAddr(
			[]any{alSym("var"), "b"},
			[]any{alSym("var"), "i"},
			[]any{[]any{alSym("imm-i"), -129}},
		), []any{13, 12, -129, 0, nil}) &&
		alEqual(xaBeX64StVsibAddr([]any{alSym("var"), "b"}, []any{alSym("var"), "sp"}, nil), []any{4, 13, 0, 0, nil}) &&
		alEqual(xaBeX64StVsibAddr(
			[]any{alSym("var"), "s"},
			[]any{alSym("var"), "i"},
			[]any{[]any{alSym("imm-i"), 8}},
		), []any{11, 12, 8, 0, []any{[]any{2, 11, 5, -32}}}) &&
		alEqual(xaBeX64StVsibAddr([]any{alSym("var"), "b"}, []any{alSym("imm-i"), 4096}, nil), []any{13, -1, 4096, 0, nil}) &&
		(xaBeX64StVsibAddr([]any{alSym("var"), "b"}, []any{alSym("imm-i"), 4294967296}, nil) == nil) &&
		(xaBeX64StVsibAddr(
			[]any{alSym("var"), "b"},
			[]any{alSym("var"), "i"},
			[]any{[]any{alSym("imm-i"), 2147483648}},
		) == nil) &&
		(xaBeX64StVsibAddr([]any{alSym("var"), "s"}, []any{alSym("var"), "s"}, nil) == nil) &&
		(!(ins1 == nil)) &&
		(alLen(ins1) == 6) &&
		alEqual(alTail(xaAirInstArgs(alVecRef(ins1, 2))), []any{[]any{alSym("var"), "b"}, []any{alSym("var"), "x"}, []any{alSym("imm-i"), 24}}) &&
		alEqual(alTail(xaAirInstArgs(alVecRef(ins1, 3))), []any{
			[]any{alSym("var"), "b"},
			[]any{alSym("var"), "x"},
			[]any{alSym("var"), "v"},
			[]any{alSym("imm-i"), -8},
		}) &&
		alEqual(alTail(xaAirInstArgs(alVecRef(ins1, 4))), []any{[]any{alSym("var"), "b"}, []any{alSym("var"), "q"}}) &&
		(xaAirVValEntry("o", vt1) == nil) &&
		alEqual(nth(4, xaAirVValEntry("z", vt1)), 5)) {
		return true
	} else {
		panic("x64 selftest: SIB vector move (210 / 211) encoding, selection or offset fold regression")
	}
}

// AIR fixture of the 256-bit `f64` lowerings the dual-width loop vectorizer emits: loads, broadcasts of a parameter and
// of an immediate, `v.sub`, `v.div`, `v.sqrt`, `v.mul`, a store, `v.zeroupper`, and the `avx2-fma` CPU select.
// local
func xaBeX64StAvx2Src() any {
	return "(air-module avx2_ops (attrs privileged)\n     (func t_v4 ((p ptr) (k f64)) -> (i64)\n       (attrs (effects read write sync) noguard)\n       (block b0 ((p ptr) (k f64))\n         (= (h b1) (l.cpu.has (sym avx2-fma)))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p (i 0)))\n         (= (b (vec f64 4)) (v.load (type (vec f64 4)) p (i 32)))\n         (= (c (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (d (vec f64 4)) (v.broadcast (type (vec f64 4)) (f 0.5)))\n         (= (e (vec f64 4)) (v.sub a b))\n         (= (f (vec f64 4)) (v.div e c))\n         (= (g (vec f64 4)) (v.sqrt f))\n         (= (q (vec f64 4)) (v.mul g d))\n         (v.store (type (vec f64 4)) p (i 64) q)\n         (v.zeroupper)\n         (= (r i64) (l.zext (type i64) h))\n         (ret r))))"
}

// True when some IR list of `irs` contains opcode `op`.
// local
func xaBeX64StIrsOpP(irs any, op int64) any {
	if (irs == nil) {
		return nil
	} else if alTruthy(xaBeX64IrHasOpP(alHead(irs), op)) {
		return true
	} else {
		return xaBeX64StIrsOpP(alTail(irs), op)
	}
}

// True when IR list `ir` loads the cached `rt_has_avx2_fma` flag into a GPR (`(16 r "rt_has_avx2_fma")`).
// local
func xaBeX64StAvx2FlagP(ir any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) &&
		(alHead(alHead(ir)) == 16) &&
		alEqual(nth(2, alHead(ir)), "rt_has_avx2_fma")) {
		return true
	} else {
		return xaBeX64StAvx2FlagP(alTail(ir))
	}
}

// Golden encodings `(ins . hex)` of the 256-bit `vsubpd` / `vdivpd` (VEX.256 66 0F 5C / 5E) and `vsqrtpd` (51) forms,
// low and high registers (VEX ~R / ~X / ~B), each equal to the GNU as encoding of the same instruction.
// local
func xaBeX64StAvx2Golden() any {
	return []any{
		alCons([]any{212, 0, 1, 2}, "c4e1755cc2"),
		alCons([]any{212, 8, 9, 10}, "c441355cc2"),
		alCons([]any{213, 15, 0, 15}, "c4417d5eff"),
		alCons([]any{213, 3, 12, 4}, "c4e11d5edc"),
		alCons([]any{214, 0, 1}, "c4e17d51c1"),
		alCons([]any{214, 12, 9}, "c4417d51e1"),
		alCons([]any{214, 2, 15}, "c4c17d51d7"),
	}
}

// The loop self-test fixtures of xa-air-opt-lv-st-ms-src after the loop pass (dual-width `f64` rewrites), or nil.
// local
func xaBeX64StAvx2LoopMod() any {
	pr := xaAirParseStr(alCat("(air-module lv_st (attrs privileged)\n", alCat(xaAirOptLvStMsSrc(), ")\n")))
	if alTruthy(alHead(pr)) {
		return xaAirOptLoopMod(alTail(pr))
	} else {
		return nil
	}
}

// Address forms (xa-be-x64-v-mem-form) of `(bg og b-var otag oimm d0)` cases and their expected forms: every form, a
// spilled base and offset (the dual-width compile crash), an rsp pair, a non-variable spilled base and displacements
// outside the signed 32-bit range.
// local
func xaBeX64StAvx2Forms() any {
	return []any{
		alCons([]any{0, -1, true, alSym("imm-i"), 8, 0}, alSym("imm")),
		alCons([]any{-1, -1, true, alSym("imm-i"), 8, 0}, alSym("imm-r11")),
		alCons([]any{-1, -1, nil, alSym("imm-i"), 8, 0}, nil),
		alCons([]any{0, 1, true, alSym("var"), nil, 0}, alSym("sib")),
		alCons([]any{0, 4, true, alSym("var"), nil, 0}, alSym("sib-swap")),
		alCons([]any{4, 4, true, alSym("var"), nil, 0}, nil),
		alCons([]any{-1, 1, true, alSym("var"), nil, 0}, alSym("b11")),
		alCons([]any{-1, 4, true, alSym("var"), nil, 0}, alSym("b11-swap")),
		alCons([]any{-1, 1, nil, alSym("var"), nil, 0}, nil),
		alCons([]any{0, -1, true, alSym("var"), nil, 0}, alSym("o11")),
		alCons([]any{-1, -1, true, alSym("var"), nil, 0}, nil),
		alCons([]any{0, 1, true, alSym("var"), nil, 2147483648}, nil),
		alCons([]any{0, -1, true, alSym("imm-i"), 2147483648, 0}, nil),
		alCons([]any{0, 1, true, alSym("imm-f"), nil, 0}, nil),
	}
}

// True when every case of `cs` (xa-be-x64-st-avx2-forms) gets its expected address form.
// local
func xaBeX64StAvx2FormsOk(cs any) any {
	if (cs == nil) {
		return true
	} else if alTruthy(func() any {
		a := alHead(alHead(cs))
		return alEq(xaBeX64VMemForm(nth(0, a), nth(1, a), nth(2, a), nth(3, a), nth(4, a), nth(5, a)), alTail(alHead(cs)))
	}()) {
		return xaBeX64StAvx2FormsOk(alTail(cs))
	} else {
		return nil
	}
}

// AIR fixture for the synthetic-allocation checks of xa-be-x64-st-avx2-unlowered: a 256-bit load, `f64` broadcast, add
// and store, a 128-bit load and a 256-bit `i64` broadcast.
// local
func xaBeX64StAvx2AllocSrc() any {
	return "(air-module avx2_alloc (attrs privileged)\n     (func t_al ((p ptr) (q ptr) (o i64) (k f64)) -> ()\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (q ptr) (o i64) (k f64))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p o))\n         (= (b (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (c (vec f64 4)) (v.add a b))\n         (v.store (type (vec f64 4)) q o c)\n         (= (h (vec f64 2)) (v.load (type (vec f64 2)) p o))\n         (= (n (vec f64 4)) (v.min a c))\n         (= (m (vec i64 4)) (v.broadcast (type (vec i64 4)) o))\n         (= (g (vec i8 32)) (v.broadcast (type (vec i8 32)) o))\n         (= (e (vec f32 8)) (v.broadcast (type (vec f32 8)) (f 1.5)))\n         (ret))))"
}

// Name -> vreg id map giving the names of `ns` the ids i, i + 1, ... in order.
// local
func xaBeX64StAvx2Vmap(ns any, i int64, m any) any {
	if (ns == nil) {
		return m
	} else {
		return xaBeX64StAvx2Vmap(alTail(ns), alWrap((i + 1)), alPut(m, alHead(ns), i))
	}
}

// Location map (vreg id -> location) of the fixture's values p q o k a b c h n m g e (ids 0..11) from `locs`, nil
// entries left unallocated.
// local
func xaBeX64StAvx2Locs(locs any, i int64, m any) any {
	if (locs == nil) {
		return m
	} else if (alHead(locs) == nil) {
		return xaBeX64StAvx2Locs(alTail(locs), alWrap((i + 1)), m)
	} else {
		return xaBeX64StAvx2Locs(alTail(locs), alWrap((i + 1)), alPut(m, i, alHead(locs)))
	}
}

// Which fixture instructions (indexes 0..8) xa-be-x64-wide-inst-bad-p reports under the locations `locs`, as a list
// of booleans.
// local
func xaBeX64StAvx2Bad(insts any, valtbl any, vmap any, locs any) any {
	return xaBeX64StAvx2BadGo(insts, valtbl, vmap, xaBeX64StAvx2Locs(locs, 0, map[any]any{}), 8, nil)
}

// Reports of fixture instructions 0..k under the location map `lm`, consed onto `acc` in index order.
// local
func xaBeX64StAvx2BadGo(insts any, valtbl any, vmap any, lm any, k int64, acc any) any {
	if (k < 0) {
		return acc
	} else {
		return xaBeX64StAvx2BadGo(
			insts,
			valtbl,
			vmap,
			lm,
			alWrap((k - 1)),
			alCons(xaBeX64WideInstBadP(alVecRef(insts, k), valtbl, vmap, lm), acc),
		)
	}
}

// Synthetic-allocation checks of the AVX2 dual-width fallback test (xa-be-x64-wide-inst-bad-p): with everything in
// registers only the 256-bit min (no dual-width arm emits one) and the `f32` splat of a literal are reported; a load
// whose base and offset both sit in stack slots is reported while one spilled address operand (loaded into r11) is
// not; an `i64` splat lowers from a register or a slot (through r11) but a `u8` splat only from a register; a spilled
// 256-bit result or operand and an unallocated stored value are reported; a 128-bit load never is. Returns the
// failure list.
// local
func xaBeX64StAvx2Unlowered() any {
	pr := xaAirParseStr(xaBeX64StAvx2AllocSrc())
	fn := func() any { if alTruthy(alHead(pr)) { return alHead(xaAirModFuncs(alTail(pr))) }; return nil }()
	insts := func() any { if (fn == nil) { return nil }; return xaAirBlkInsts(alVecRef(xaAirFnBlocks(fn), 0)) }()
	vt := func() any { if (fn == nil) { return nil }; return xaAirFnValtbl(fn) }()
	vm := xaBeX64StAvx2Vmap(
		[]any{"p", "q", "o", "k", "a", "b", "c", "h", "n", "m", "g", "e"},
		0,
		map[any]any{},
	)
	rs := []any{
		"rdi",
		"rsi",
		"rdx",
		"xmm0",
		"xmm1",
		"xmm2",
		"xmm3",
		"xmm4",
		"xmm5",
		"xmm6",
		"xmm7",
		"xmm8",
	}
	sl0 := []any{alSym("raw-slot"), 0}
	sl1 := []any{alSym("raw-slot"), 1}
	sl2 := []any{alSym("raw-slot"), 2, alSym("simd")}
	if (insts == nil) {
		return []any{alSym("avx2-alloc-parse")}
	} else {
		__th_1 := nil
		__th_2 := alCons(func() any { if alTruthy(xaBeX64StAvx2FormsOk(xaBeX64StAvx2Forms())) { return nil }; return []any{alSym("avx2-mem-forms")} }(), __th_1)
		__th_3 := alCons(func() any { if alEqual(xaBeX64StAvx2Bad(insts, vt, vm, rs), []any{nil, nil, nil, nil, nil, true, nil, nil, true}) { return nil }; return []any{alSym("avx2-alloc-regs")} }(), __th_2)
		__th_4 := alCons(func() any {
			if alEqual(xaBeX64StAvx2Bad(
				insts,
				vt,
				vm,
				[]any{sl0, "rsi", sl1, "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"},
			), []any{true, nil, nil, nil, nil, true, nil, true, true}) {
				return nil
			} else {
				return []any{alSym("avx2-alloc-both-spilled")}
			}
		}(), __th_3)
		__th_5 := alCons(func() any {
			if alEqual(xaBeX64StAvx2Bad(
				insts,
				vt,
				vm,
				[]any{sl0, "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"},
			), []any{nil, nil, nil, nil, nil, true, nil, nil, true}) {
				return nil
			} else {
				return []any{alSym("avx2-alloc-base-spilled")}
			}
		}(), __th_4)
		return alCons(func() any {
			if alEqual(xaBeX64StAvx2Bad(
				insts,
				vt,
				vm,
				[]any{"rdi", "rsi", "rdx", "xmm0", sl2, "xmm2", nil, "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"},
			), []any{true, nil, true, true, nil, true, nil, nil, true}) {
				return nil
			} else {
				return []any{alSym("avx2-alloc-vector-spilled")}
			}
		}(), __th_5)
	}
}

// AVX2 dual-width regression checks (part of xa-be-x64-simd-selftest): golden 212 / 213 / 214 encodings, the checked
// 256-bit lowering of every op the vectorizer emits (the `avx2-fma` select as one flag load), the fallback test on
// synthetic allocations (xa-be-x64-st-avx2-unlowered), and a vectorized dual-width loop module that keeps its 256-bit
// arm under the full allocator and, under the fast allocator (no spill-free proof), compiles with every select sent to
// its 128-bit arm. Returns the failure list (nil when all pass).
func xaBeX64Avx2DualSelftest() any {
	pr := xaAirParseStr(xaBeX64StAvx2Src())
	res := func() any { if alTruthy(alHead(pr)) { return xaBeX64CompileModFullOpts(alTail(pr), map[any]any{}, xaCmodNew(), nil, true, true, true) }; return xaAirErr("parse") }()
	ir := func() any { if alTruthy(xaAirErrP(res)) { return nil }; return nth(0, nth(0, alTail(res))) }()
	lm := xaBeX64StAvx2LoopMod()
	full := func() any { if (lm == nil) { return xaAirErr("loop") }; return xaBeX64CompileModFullOpts(lm, map[any]any{}, xaCmodNew(), nil, true, true, true) }()
	fast := func() any { if (lm == nil) { return xaAirErr("loop") }; return xaBeX64CompileModFullOpts(lm, map[any]any{}, xaCmodNew(), true, true, true, true) }()
	firs := func() any { if alTruthy(xaAirErrP(full)) { return nil }; return nth(0, alTail(full)) }()
	sirs := func() any { if alTruthy(xaAirErrP(fast)) { return nil }; return nth(0, alTail(fast)) }()
	__th_1 := xaBeX64StAvx2Unlowered()
	__th_2 := alCons(func() any { if alTruthy(xaBeX64StVsibGoldenOk(xaBeX64StAvx2Golden())) { return nil }; return []any{alSym("avx2-golden")} }(), __th_1)
	__th_3 := alCons(func() any { if alTruthy(xaAirErrP(res)) { return []any{alSym("avx2-ops"), alTail(res)} }; return nil }(), __th_2)
	__th_4 := alCons(func() any {
		if (alTruthy(xaBeX64IrHasOpP(ir, 212)) &&
			alTruthy(xaBeX64IrHasOpP(ir, 213)) &&
			alTruthy(xaBeX64IrHasOpP(ir, 214)) &&
			alTruthy(xaBeX64IrHasOpP(ir, 165)) &&
			alTruthy(xaBeX64IrHasOpP(ir, 109)) &&
			alTruthy(xaBeX64IrHasOpP(ir, 105)) &&
			alTruthy(xaBeX64StAvx2FlagP(ir))) {
			return nil
		} else {
			return []any{alSym("avx2-lowering"), ir}
		}
	}(), __th_3)
	__th_5 := alCons(func() any { if alTruthy(xaAirErrP(full)) { return []any{alSym("avx2-loop-full"), alTail(full)} }; return nil }(), __th_4)
	__th_6 := alCons(func() any { if alTruthy(xaAirErrP(fast)) { return []any{alSym("avx2-loop-fast"), alTail(fast)} }; return nil }(), __th_5)
	__th_7 := alCons(func() any {
		if (alTruthy(xaBeX64StIrsOpP(firs, 105)) &&
			alTruthy(xaBeX64StIrsOpP(firs, 108)) &&
			alTruthy(xaBeX64StIrsOpP(firs, 109))) {
			return nil
		} else {
			return []any{alSym("avx2-loop-ymm")}
		}
	}(), __th_6)
	return alCons(func() any {
		if ((sirs == nil) ||
			alTruthy(xaBeX64StIrsOpP(sirs, 105)) ||
			alTruthy(xaBeX64StIrsOpP(sirs, 108)) ||
			alTruthy(xaBeX64StIrsOpP(sirs, 109)) ||
			alTruthy(xaBeX64StIrsOpP(sirs, 212))) {
			return []any{alSym("avx2-loop-fast-strip")}
		} else {
			return nil
		}
	}(), __th_7)
}

// Verify x86-64 `raw-mv` / multi-return liveness and callee-saved remapping invariants: with `mv-ret-p = t` and zero
// TC ops, `liveness-opt-r3` preserves `rdx`/`rcx`/`r8` defs before `ret` and `remap-callee-saved-ex` refuses to remap
// `rbx` onto a live `r8` return value (while `mv-ret-p = nil` drops/remaps them, keeping the check non-vacuous).
func xaBeX64RawMvPeepSelftest() any {
	lvIr := []any{
		[]any{0, "xfn_rmv_lv"},
		[]any{4, 0, 8},
		[]any{4, 2, 16},
		[]any{4, 1, 24},
		[]any{4, 8, 32},
		[]any{21},
	}
	lvMv := xaBeX64LivenessOptR3(lvIr, nil, nil, nil, nil, true)
	lvSv := xaBeX64LivenessOptR3(lvIr, nil, nil, nil, nil, nil)
	frCs := []any{
		alSym("x64-frame"),
		nil,
		nil,
		0,
		0,
		0,
		1,
		nil,
		[]any{alCons("rbx", -16)},
		map[any]any{},
		-32,
		-48,
		-64,
		-80,
		96,
		96,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
	}
	rcsIr := []any{
		[]any{0, "xfn_rmv_rcs"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 8},
		[]any{3, 5, -16, 3},
		[]any{4, 8, 7},
		[]any{4, 10, 1},
		[]any{4, 9, 2},
		[]any{4, 0, 3},
		[]any{4, 1, 4},
		[]any{4, 2, 5},
		[]any{1, 3, 7},
		[]any{23, 0, 6},
		[]any{23, 0, 7},
		[]any{23, 0, 9},
		[]any{23, 0, 10},
		[]any{23, 1, 2},
		[]any{23, 0, 1},
		[]any{23, 0, 2},
		[]any{1, 2, 3},
		[]any{2, 3, 5, -16},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	rcsMv := xaBeX64RemapCalleeSavedEx(rcsIr, frCs, nil, nil, nil, true)
	rcsSv := xaBeX64RemapCalleeSavedEx(rcsIr, frCs, nil, nil, nil, nil)
	ppK63 := xaBeX64PostPeepRaw(
		[]any{
			[]any{0, "xfn_pp_k63"},
			[]any{4, 0, alBigInt("9223372036854775808")},
			[]any{28, 0, 0},
			[]any{5, "s", 1},
			[]any{4, 0, 222},
			[]any{21},
			[]any{0, 1},
			[]any{4, 0, 111},
			[]any{21},
		},
	)
	ppK64 := xaBeX64PostPeepRaw(
		[]any{
			[]any{0, "xfn_pp_k64"},
			[]any{4, 0, alBigInt("18446744073709551616")},
			[]any{28, 0, 0},
			[]any{5, "e", 1},
			[]any{4, 0, 222},
			[]any{21},
			[]any{0, 1},
			[]any{4, 0, 111},
			[]any{21},
		},
	)
	ppPos := xaBeX64PostPeepRaw(
		[]any{
			[]any{0, "xfn_pp_pos"},
			[]any{4, 0, 42},
			[]any{28, 0, 0},
			[]any{5, "s", 1},
			[]any{4, 0, 222},
			[]any{21},
			[]any{0, 1},
			[]any{4, 0, 111},
			[]any{21},
		},
	)
	ok := alAnd(
		xaBeX64IrHasExactOpP(lvMv, []any{4, 2, 16}),
		func() any {
			return alAnd(
				xaBeX64IrHasExactOpP(lvMv, []any{4, 1, 24}),
				func() any {
					return alAnd(
						xaBeX64IrHasExactOpP(lvMv, []any{4, 8, 32}),
						func() any {
							return alAnd(
								(!(alTruthy(xaBeX64IrHasExactOpP(lvSv, []any{4, 8, 32})))),
								func() any {
									return alAnd(
										xaBeX64IrHasExactOpP(rcsMv, []any{3, 5, -16, 3}),
										func() any {
											return alAnd(
												(!(alTruthy(xaBeX64IrHasExactOpP(rcsMv, []any{1, 8, 7})))),
												func() any {
													return alAnd(
														(!(alTruthy(xaBeX64IrHasExactOpP(rcsSv, []any{3, 5, -16, 3})))),
														func() any {
															return alAnd(
																xaBeX64IrHasExactOpP(rcsSv, []any{1, 8, 7}),
																func() any {
																	return alAnd(
																		xaBeX64IrHasExactOpP(ppK63, []any{5, "s", 1}),
																		func() any {
																			return alAnd(
																				xaBeX64IrHasExactOpP(ppK64, []any{5, "e", 1}),
																				func() any {
																					return ((!(alTruthy(xaBeX64IrHasExactOpP(ppPos, []any{5, "s", 1})))) &&
																						alEq(xaBeX64PeepStaticJcc(
																							"e",
																							[]any{alSym("test-rr"), 0, 0},
																							[]any{alCons(0, alBigInt("18446744073709551616"))},
																						), alSym("taken")) &&
																						(xaBeX64RtFixedArity1("rt_b_sys_random_bytes") == 1))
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
	if alTruthy(ok) {
		return true
	} else {
		panic("x64 raw-mv peephole/RCS selftest failed")
	}
}

// Verify `xa-be-x64-drop-noop-tmpsave` drops closed no-op scratch brackets for unwritten GPRs while keeping writes,
// post-bracket reads, upward-exposed block reads, below-gc-floor rbp escapes, and already-defined GPRs untouched.
func xaBeX64NoopTmpsaveSelftest() any {
	fr := []any{
		alSym("x64-frame"),
		true,
		nil,
		4,
		0,
		5,
		0,
		nil,
		nil,
		alPut(alPut(map[any]any{}, 1, -48), 0, -56),
		-80,
		-96,
		-112,
		-128,
		144,
		144,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		0,
		0,
		map[any]any{},
		0,
		0,
		map[any]any{},
		nil,
		0,
		true,
	}
	irPos := []any{
		[]any{0, "xfn_nts_pos"},
		[]any{14, 2, 5, -40},
		[]any{3, 5, -96, 1},
		[]any{148, 0, 2, 11, 0, 11},
		[]any{2, 1, 5, -96},
		[]any{21},
	}
	outPos := xaBeX64DropNoopTmpsave(irPos, fr, -1000000000, nil)
	irWr := []any{
		[]any{0, "xfn_nts_wr"},
		[]any{3, 5, -96, 1},
		[]any{4, 1, 7},
		[]any{2, 1, 5, -96},
		[]any{21},
	}
	outWr := xaBeX64DropNoopTmpsave(irWr, fr, -1000000000, nil)
	irRd := []any{
		[]any{0, "xfn_nts_rd"},
		[]any{3, 5, -96, 1},
		[]any{148, 0, 2, 11, 0, 11},
		[]any{2, 1, 5, -96},
		[]any{2, 6, 5, -96},
		[]any{21},
	}
	outRd := xaBeX64DropNoopTmpsave(irRd, fr, -1000000000, nil)
	irUe := []any{
		[]any{0, "xfn_nts_ue"},
		[]any{3, 5, -96, 1},
		[]any{148, 0, 2, 11, 0, 11},
		[]any{2, 1, 5, -96},
		[]any{0, 1},
		[]any{2, 6, 5, -96},
		[]any{21},
	}
	outUe := xaBeX64DropNoopTmpsave(irUe, fr, -1000000000, nil)
	irEsc := []any{
		[]any{0, "xfn_nts_esc"},
		[]any{14, 2, 5, -96},
		[]any{3, 5, -96, 1},
		[]any{148, 0, 2, 11, 0, 11},
		[]any{2, 1, 5, -96},
		[]any{21},
	}
	outEsc := xaBeX64DropNoopTmpsave(irEsc, fr, -1000000000, nil)
	irDef := []any{
		[]any{0, "xfn_nts_def"},
		[]any{4, 1, 9},
		[]any{3, 5, -96, 1},
		[]any{148, 0, 2, 11, 0, 11},
		[]any{2, 1, 5, -96},
		[]any{21},
	}
	outDef := xaBeX64DropNoopTmpsave(irDef, fr, -1000000000, nil)
	ok := alAnd(
		(!(alTruthy(xaBeX64IrHasExactOpP(outPos, []any{3, 5, -96, 1})))),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeX64IrHasExactOpP(outPos, []any{2, 1, 5, -96})))),
				func() any {
					return alAnd(
						xaBeX64IrHasExactOpP(outPos, []any{148, 0, 2, 11, 0, 11}),
						func() any {
							return alAnd(
								xaBeX64IrHasExactOpP(outWr, []any{3, 5, -96, 1}),
								func() any {
									return alAnd(
										xaBeX64IrHasExactOpP(outWr, []any{2, 1, 5, -96}),
										func() any {
											return alAnd(
												xaBeX64IrHasExactOpP(outRd, []any{3, 5, -96, 1}),
												func() any {
													return alAnd(
														xaBeX64IrHasExactOpP(outRd, []any{2, 1, 5, -96}),
														func() any {
															return alAnd(
																xaBeX64IrHasExactOpP(outUe, []any{3, 5, -96, 1}),
																func() any {
																	return alAnd(
																		xaBeX64IrHasExactOpP(outUe, []any{2, 1, 5, -96}),
																		func() any {
																			return alAnd(
																				xaBeX64IrHasExactOpP(outEsc, []any{3, 5, -96, 1}),
																				func() any {
																					return alAnd(
																						xaBeX64IrHasExactOpP(outEsc, []any{2, 1, 5, -96}),
																						func() any {
																							return alAnd(
																								xaBeX64IrHasExactOpP(outDef, []any{3, 5, -96, 1}),
																								func() any {
																									return xaBeX64IrHasExactOpP(outDef, []any{2, 1, 5, -96})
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
	if (alTruthy(ok) && alTruthy(xaBeX64LvSetccZtestSelftest()) && alTruthy(xaBeX64Nosb2ImmSelftest())) {
		return true
	} else {
		panic("x64 noop-tmpsave selftest failed")
	}
}

// Verify `xa-be-x64-lv-rw-setcc` skips non-invertible parity `setp`+`cmove` without crashing and
// `xa-be-x64-lv-ztest-scan` preserves `test r, r; je L` when target `L` reads RFLAGS.
func xaBeX64LvSetccZtestSelftest() any {
	irSetp := []any{
		[]any{0, "xfn_setp_cmove"},
		[]any{140, "p", 8},
		[]any{141, 8},
		[]any{28, 8, 8},
		[]any{76, "e", 0, 1},
		[]any{21},
	}
	outSetp := xaBeX64LivenessOpt(irSetp)
	irZfl := []any{
		[]any{0, "xfn_ztest_fl"},
		[]any{4, 8, 0},
		[]any{11, 0, 1},
		[]any{28, 8, 8},
		[]any{5, "e", 10},
		[]any{4, 0, 99},
		[]any{21},
		[]any{0, 10},
		[]any{76, "e", 0, 1},
		[]any{21},
	}
	outZfl := xaBeX64LivenessOpt(irZfl)
	irZok := []any{
		[]any{0, "xfn_ztest_ok"},
		[]any{4, 8, 0},
		[]any{11, 0, 1},
		[]any{28, 8, 8},
		[]any{5, "e", 10},
		[]any{4, 0, 99},
		[]any{21},
		[]any{0, 10},
		[]any{4, 0, 7},
		[]any{21},
	}
	outZok := xaBeX64LivenessOpt(irZok)
	if (alTruthy(xaBeX64IrHasExactOpP(outSetp, []any{140, "p", 8})) &&
		alTruthy(xaBeX64IrHasExactOpP(outSetp, []any{76, "e", 0, 1})) &&
		alTruthy(xaBeX64IrHasExactOpP(outZfl, []any{28, 8, 8})) &&
		alTruthy(xaBeX64IrHasExactOpP(outZfl, []any{5, "e", 10})) &&
		(!(alTruthy(xaBeX64IrHasExactOpP(outZok, []any{28, 8, 8})))) &&
		alTruthy(xaBeX64IrHasExactOpP(outZok, []any{7, 10}))) {
		return true
	} else {
		panic("x64 lv setcc-parity / ztest live-flags selftest failed")
	}
}

// Verify `xa-be-x64-avx-exit-live` steps to the exact first backedge in a multi-backedge block and fails closed on mismatch.
func xaBeX64AvxExitLiveSelftest() any {
	rev := []any{
		[]any{21},
		[]any{5, "g", 9},
		[]any{12, 7, 1},
		[]any{4, 6, 0},
		[]any{23, 0, 6},
		[]any{5, "l", 9},
		[]any{10, 3, 8000},
		[]any{11, 3, 8},
	}
	l2b := alPut(map[any]any{}, 9, 0)
	lim := i64VecMake(1, 1)
	el := xaBeX64AvxExitLive(rev, 5, 1, []any{5, "l", 9}, l2b, lim, 1)
	mis := xaBeX64AvxExitLive(rev, 1, 1, []any{5, "l", 9}, l2b, lim, 1)
	neg := xaBeX64AvxExitLive(rev, -1, 1, []any{5, "l", 9}, l2b, lim, 1)
	if ((!((el & 64) == 0)) && (!((el & 128) == 0)) && (mis == -1) && (neg == -1)) {
		return true
	} else {
		panic("x64 avx-exit-live selftest failed")
	}
}

// Verify `xa-air-opt-no-sb2-mod` preserves instruction `facts`/`attrs` order on non-branch `l.eq sb 2` rewrites
// (passing `xa-air-verify-str` round-trip) and `xa-be-x64-imm-op-p` rejects out-of-range BigInt `imm-i` literals.
func xaBeX64Nosb2ImmSelftest() any {
	src := alCat("(air-module m_nosb2_st\n", "  (func f ((a val) (b val)) -> (val)\n", "    (block entry ((a val) (b val))\n", "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n", "      (= (c b1) (l.eq sb (i 2)) (attr k0 \"fix\"))\n", "      (= (r val) (l.select c a b))\n", "      (ret r))))")
	pr := xaAirParseStr(src)
	m1 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return xaAirOptNoSb2Mod(alTail(pr)) }()
	v1 := func() any { if (m1 == nil) { return nil }; return xaAirVerifyModOpts(m1, nil) }()
	v2 := func() any { if (m1 == nil) { return nil }; return xaAirVerifyStr(xaAirPrintMod(m1)) }()
	ins0 := func() any { if (m1 == nil) { return nil }; return alVecRef(xaAirBlkInsts(alVecRef(xaAirFnBlocks(alHead(xaAirModFuncs(m1))), 0)), 0) }()
	okSb := alAnd(
		(!(ins0 == nil)),
		func() any {
			return alAnd(
				alHead(v1),
				func() any {
					return alAnd(
						alHead(v2),
						func() any {
							return alAnd(
								(xaAirInstFacts(ins0) == nil),
								func() any {
									return xaAirVHasAttrP(xaAirInstAttrs(ins0), "k0")
								},
							)
						},
					)
				},
			)
		},
	)
	okImm := alAnd(
		xaBeX64ImmOpP([]any{alSym("imm-i"), 42}, map[any]any{}),
		func() any {
			return alAnd(
				xaBeX64ImmOpP([]any{alSym("imm-bool"), true}, map[any]any{}),
				func() any {
					return alAnd(
						xaBeX64ImmOpP([]any{alSym("imm-nil")}, map[any]any{}),
						func() any {
							return (!(alTruthy(xaBeX64ImmOpP([]any{alSym("imm-i"), alBigInt("100000000000000000000")}, map[any]any{}))))
						},
					)
				},
			)
		},
	)
	if (alTruthy(okSb) && alTruthy(okImm)) {
		return true
	} else {
		panic("x64 nosb2 facts/attrs or imm-op bigint selftest failed")
	}
}

