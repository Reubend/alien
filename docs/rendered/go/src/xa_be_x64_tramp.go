// [Alien pure view (go) | 102 fns, 0 structs | 0 effectful]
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
			[]any{0, alCat(pfx, "alien_lib_thread_trim")},
			[]any{7, "rt_lib_thread_trim"},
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

// Shared outlined SysV catch-barrier helper body using `r9` as record pointer and `r8` as saved caller `rsp`
// (preserving `rdx`/`rsi`/`rdi` and storing exact caller `rsp` = `rsp + 8` inside `__xa_x64_tramp_sysv_entry`).
// local
func xaBeX64TrampShCatchBarrier(tcR15P any, acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{70, 1, 208}, __th_1)
		__th_3 := alCons([]any{10, 1, 0}, __th_2)
		__th_4 := alCons([]any{5, "e", ".Ltramp_sh_cbz"}, __th_3)
		return alCons([]any{14, 9, 1, 32}, __th_4)
	}()
	a1 := func() any {
		if alTruthy(tcR15P) {
			__th_1 := a0
			return alCons([]any{14, 0, 15, 63392}, __th_1)
		} else {
			__th_1 := a0
			__th_2 := alCons([]any{70, 0, 0}, __th_1)
			return alCons([]any{11, 0, 63392}, __th_2)
		}
	}()
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{22, 9, 0}, __th_1)
		return alCons([]any{5, "ne", ".Ltramp_sh_cbc"}, __th_2)
	}()
	a3 := func() any {
		if alTruthy(tcR15P) {
			__th_1 := a2
			__th_2 := alCons([]any{14, 9, 15, 66624}, __th_1)
			__th_3 := alCons([]any{7, ".Ltramp_sh_cbp"}, __th_2)
			__th_4 := alCons([]any{0, ".Ltramp_sh_cbc"}, __th_3)
			return alCons([]any{14, 0, 15, 69632}, __th_4)
		} else {
			__th_1 := a2
			__th_2 := alCons([]any{70, 9, 0}, __th_1)
			__th_3 := alCons([]any{11, 9, 66624}, __th_2)
			__th_4 := alCons([]any{7, ".Ltramp_sh_cbp"}, __th_3)
			__th_5 := alCons([]any{0, ".Ltramp_sh_cbc"}, __th_4)
			__th_6 := alCons([]any{70, 0, 0}, __th_5)
			return alCons([]any{11, 0, 69632}, __th_6)
		}
	}()
	a4 := func() any {
		__th_1 := a3
		__th_2 := alCons([]any{22, 9, 0}, __th_1)
		__th_3 := alCons([]any{5, "ae", "rt_err_catch_depth"}, __th_2)
		__th_4 := alCons([]any{7, ".Ltramp_sh_cbp"}, __th_3)
		return alCons([]any{0, ".Ltramp_sh_cbz"}, __th_4)
	}()
	a5 := func() any { if alTruthy(tcR15P) { return alCons([]any{14, 9, 15, 8704}, a4) }; return alCons([]any{11, 9, 8704}, alCons([]any{70, 9, 0}, a4)) }()
	__th_1 := a5
	__th_2 := alCons([]any{0, ".Ltramp_sh_cbp"}, __th_1)
	__th_3 := alCons([]any{3, 9, 0, 1}, __th_2)
	__th_4 := alCons([]any{3, 9, 8, 5}, __th_3)
	__th_5 := alCons([]any{3, 9, 16, 8}, __th_4)
	__th_6 := alCons([]any{15, 0, "rt_bad_ret"}, __th_5)
	__th_7 := alCons([]any{3, 9, 24, 0}, __th_6)
	return alCons([]any{71, 208, 9}, __th_7)
}

// Shared outlined SysV entry helper `__xa_x64_tramp_sysv_entry` (`rdi=&rbp[base-off]`, `rsi=l_catch_f`,
// `rdx=l_catch_r`, `r10=outer_rsp`, `rbp=tramp_rbp`, `rsp=tramp_rsp-8`).
// local
func xaBeX64TrampShEntry(tcR15P any, acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{0, "__xa_x64_tramp_sysv_entry"}, __th_1)
		__th_3 := alCons([]any{14, 8, 4, 8}, __th_2)
		__th_4 := alCons([]any{70, 0, 70040}, __th_3)
		__th_5 := alCons([]any{70, 11, 70072}, __th_4)
		__th_6 := alCons([]any{25, 11, 0}, __th_5)
		__th_7 := alCons([]any{70, 1, 70064}, __th_6)
		__th_8 := alCons([]any{25, 11, 1}, __th_7)
		__th_9 := alCons([]any{5, "ne", ".Ltramp_sh_rin"}, __th_8)
		__th_10 := alCons([]any{142, 10, 136, 0}, __th_9)
		return alCons([]any{150, 70040, 1}, __th_10)
	}()
	a1 := xaBeX64TrampClearErrOnto(".Ltramp_sh_clrf", a0)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{70, 11, 320}, __th_1)
		__th_3 := alCons([]any{3, 7, -16, 11}, __th_2)
		__th_4 := alCons([]any{70, 11, 504}, __th_3)
		__th_5 := alCons([]any{3, 7, -24, 11}, __th_4)
		__th_6 := alCons([]any{70, 11, 65496}, __th_5)
		__th_7 := alCons([]any{3, 7, -80, 11}, __th_6)
		__th_8 := alCons([]any{70, 11, 216}, __th_7)
		__th_9 := alCons([]any{3, 7, -96, 11}, __th_8)
		__th_10 := alCons([]any{71, 344, 5}, __th_9)
		__th_11 := alCons([]any{71, 352, 8}, __th_10)
		return alCons([]any{71, 360, 6}, __th_11)
	}()
	a3 := func() any { if alTruthy(tcR15P) { return alCons([]any{14, 9, 15, 8704}, a2) }; return alCons([]any{11, 9, 8704}, alCons([]any{70, 9, 0}, a2)) }()
	a4 := func() any {
		__th_1 := a3
		__th_2 := alCons([]any{142, 9, 0, 0}, __th_1)
		__th_3 := alCons([]any{3, 9, 8, 5}, __th_2)
		__th_4 := alCons([]any{3, 9, 16, 8}, __th_3)
		__th_5 := alCons([]any{15, 0, "rt_bad_ret"}, __th_4)
		__th_6 := alCons([]any{3, 9, 24, 0}, __th_5)
		__th_7 := alCons([]any{71, 208, 9}, __th_6)
		__th_8 := alCons([]any{21}, __th_7)
		__th_9 := alCons([]any{0, ".Ltramp_sh_rin"}, __th_8)
		__th_10 := alCons([]any{142, 10, 136, 1}, __th_9)
		__th_11 := alCons([]any{11, 0, 1}, __th_10)
		__th_12 := alCons([]any{71, 70040, 0}, __th_11)
		__th_13 := alCons([]any{9, "__xa_x64_tramp_tc_save"}, __th_12)
		__th_14 := alCons([]any{150, 63392, 0}, __th_13)
		__th_15 := alCons([]any{150, 320, 3}, __th_14)
		__th_16 := alCons([]any{150, 200, 0}, __th_15)
		__th_17 := alCons([]any{150, 224, 0}, __th_16)
		__th_18 := xaBeX64TrampClearErrOnto(".Ltramp_sh_clrr", __th_17)
		__th_19 := alCons([]any{71, 344, 5}, __th_18)
		__th_20 := alCons([]any{71, 352, 8}, __th_19)
		return alCons([]any{71, 360, 2}, __th_20)
	}()
	return alCons([]any{21}, xaBeX64TrampShCatchBarrier(tcR15P, a4))
}

// Shared outlined SysV normal-exit helper `__xa_x64_tramp_sysv_exit` (`rdi=&rbp[base-off]`, returns `r10=outer_rsp`).
// On outermost fast exit, clears `[rbp-8]=0` (dead marshaled args) and calls `rt_lib_exit_maybe_trim` so transient
// >8 MiB C-FFI allocations are reclaimed and `MADV_DONTNEED`-trimmed automatically with zero small-call overhead.
// local
func xaBeX64TrampShExit(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{0, "__xa_x64_tramp_sysv_exit"}, __th_1)
	__th_3 := alCons([]any{18, 7}, __th_2)
	__th_4 := alCons([]any{2, 10, 7, -120}, __th_3)
	__th_5 := alCons([]any{2, 11, 10, 136}, __th_4)
	__th_6 := alCons([]any{28, 11, 11}, __th_5)
	__th_7 := alCons([]any{5, "ne", ".Ltramp_sh_rex"}, __th_6)
	__th_8 := alCons([]any{70, 11, 70064}, __th_7)
	__th_9 := alCons([]any{28, 11, 11}, __th_8)
	__th_10 := alCons([]any{5, "e", ".Ltramp_sh_clnf"}, __th_9)
	__th_11 := alCons([]any{163, 7, 7}, __th_10)
	__th_12 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_11)
	__th_13 := alCons([]any{0, ".Ltramp_sh_clnf"}, __th_12)
	__th_14 := xaBeX64TrampClearErrOnto(".Ltramp_sh_cexf", __th_13)
	__th_15 := alCons([]any{142, 5, -8, 0}, __th_14)
	__th_16 := alCons([]any{9, "rt_lib_exit_maybe_trim"}, __th_15)
	__th_17 := alCons([]any{150, 208, 0}, __th_16)
	__th_18 := alCons([]any{150, 200, 0}, __th_17)
	__th_19 := alCons([]any{150, 224, 0}, __th_18)
	__th_20 := alCons([]any{2, 7, 4, 0}, __th_19)
	__th_21 := alCons([]any{2, 11, 7, -16}, __th_20)
	__th_22 := alCons([]any{71, 320, 11}, __th_21)
	__th_23 := alCons([]any{2, 11, 7, -24}, __th_22)
	__th_24 := alCons([]any{71, 504, 11}, __th_23)
	__th_25 := alCons([]any{2, 11, 7, -80}, __th_24)
	__th_26 := alCons([]any{71, 65496, 11}, __th_25)
	__th_27 := alCons([]any{2, 11, 7, -96}, __th_26)
	__th_28 := alCons([]any{71, 216, 11}, __th_27)
	__th_29 := alCons([]any{71, 70016, 12}, __th_28)
	__th_30 := alCons([]any{71, 70024, 13}, __th_29)
	__th_31 := alCons([]any{150, 70040, 0}, __th_30)
	__th_32 := alCons([]any{19, 7}, __th_31)
	__th_33 := alCons([]any{2, 10, 7, -120}, __th_32)
	__th_34 := alCons([]any{21}, __th_33)
	__th_35 := alCons([]any{0, ".Ltramp_sh_rex"}, __th_34)
	__th_36 := alCons([]any{2, 7, 7, -112}, __th_35)
	__th_37 := alCons([]any{70, 11, 70064}, __th_36)
	__th_38 := alCons([]any{22, 11, 7}, __th_37)
	__th_39 := alCons([]any{5, "e", ".Ltramp_sh_clnr"}, __th_38)
	__th_40 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_39)
	__th_41 := alCons([]any{0, ".Ltramp_sh_clnr"}, __th_40)
	__th_42 := alCons([]any{2, 7, 4, 0}, __th_41)
	__th_43 := alCons([]any{9, "__xa_x64_tramp_tc_rest"}, __th_42)
	__th_44 := xaBeX64TrampClearErrOnto(".Ltramp_sh_cexr", __th_43)
	__th_45 := alCons([]any{71, 70016, 12}, __th_44)
	__th_46 := alCons([]any{71, 70024, 13}, __th_45)
	__th_47 := alCons([]any{70, 11, 70040}, __th_46)
	__th_48 := alCons([]any{12, 11, 1}, __th_47)
	__th_49 := alCons([]any{71, 70040, 11}, __th_48)
	__th_50 := alCons([]any{19, 7}, __th_49)
	__th_51 := alCons([]any{2, 10, 7, -120}, __th_50)
	return alCons([]any{21}, __th_51)
}

// Shared outlined SysV fast & reentrant catch helpers `__xa_x64_tramp_sysv_catch_f` / `_catch_r`
// (`rdi=&rbp[base-off]`, `rax=err_val`, returns `r10=outer_rsp`).
// local
func xaBeX64TrampShCatch(tcR15P any, acc any) any {
	af0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{0, "__xa_x64_tramp_sysv_catch_f"}, __th_1)
		__th_3 := alCons([]any{18, 7}, __th_2)
		__th_4 := alCons([]any{4, 3, 7}, __th_3)
		return alCons([]any{4, 14, 7}, __th_4)
	}()
	af1 := func() any { if alTruthy(tcR15P) { return af0 }; return alCons([]any{4, 15, 7}, af0) }()
	af := func() any {
		__th_1 := af1
		__th_2 := alCons([]any{1, 7, 0}, __th_1)
		__th_3 := alCons([]any{9, "rt_ffi_set_last_err_val"}, __th_2)
		__th_4 := alCons([]any{2, 7, 4, 0}, __th_3)
		__th_5 := alCons([]any{2, 7, 7, -80}, __th_4)
		__th_6 := alCons([]any{4, 6, 1}, __th_5)
		__th_7 := alCons([]any{9, "rt_arena_unwind_to_depth"}, __th_6)
		__th_8 := alCons([]any{163, 7, 7}, __th_7)
		__th_9 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_8)
		__th_10 := alCons([]any{150, 208, 0}, __th_9)
		__th_11 := alCons([]any{150, 63392, 0}, __th_10)
		__th_12 := alCons([]any{150, 200, 0}, __th_11)
		__th_13 := alCons([]any{150, 224, 0}, __th_12)
		__th_14 := alCons([]any{2, 7, 4, 0}, __th_13)
		__th_15 := alCons([]any{2, 11, 7, -16}, __th_14)
		__th_16 := alCons([]any{71, 320, 11}, __th_15)
		__th_17 := alCons([]any{2, 11, 7, -24}, __th_16)
		__th_18 := alCons([]any{71, 504, 11}, __th_17)
		__th_19 := alCons([]any{2, 11, 7, -80}, __th_18)
		__th_20 := alCons([]any{71, 65496, 11}, __th_19)
		__th_21 := alCons([]any{2, 11, 7, -96}, __th_20)
		__th_22 := alCons([]any{71, 216, 11}, __th_21)
		__th_23 := alCons([]any{71, 70016, 12}, __th_22)
		__th_24 := alCons([]any{71, 70024, 13}, __th_23)
		__th_25 := alCons([]any{150, 70040, 0}, __th_24)
		__th_26 := alCons([]any{19, 7}, __th_25)
		__th_27 := alCons([]any{2, 10, 7, -120}, __th_26)
		return alCons([]any{21}, __th_27)
	}()
	ar0 := func() any {
		__th_1 := af
		__th_2 := alCons([]any{0, "__xa_x64_tramp_sysv_catch_r"}, __th_1)
		__th_3 := alCons([]any{18, 7}, __th_2)
		__th_4 := alCons([]any{4, 3, 7}, __th_3)
		return alCons([]any{4, 14, 7}, __th_4)
	}()
	ar1 := func() any { if alTruthy(tcR15P) { return ar0 }; return alCons([]any{4, 15, 7}, ar0) }()
	__th_1 := ar1
	__th_2 := alCons([]any{1, 7, 0}, __th_1)
	__th_3 := alCons([]any{9, "rt_ffi_set_last_err_val"}, __th_2)
	__th_4 := alCons([]any{2, 7, 4, 0}, __th_3)
	__th_5 := alCons([]any{2, 7, 7, -80}, __th_4)
	__th_6 := alCons([]any{4, 6, 1}, __th_5)
	__th_7 := alCons([]any{9, "rt_arena_unwind_to_depth"}, __th_6)
	__th_8 := alCons([]any{2, 7, 4, 0}, __th_7)
	__th_9 := alCons([]any{2, 7, 7, -112}, __th_8)
	__th_10 := alCons([]any{9, "rt_ffi_cleanup_unwind"}, __th_9)
	__th_11 := alCons([]any{2, 7, 4, 0}, __th_10)
	__th_12 := alCons([]any{9, "__xa_x64_tramp_tc_rest"}, __th_11)
	__th_13 := alCons([]any{150, 70048, 1}, __th_12)
	__th_14 := alCons([]any{71, 70016, 12}, __th_13)
	__th_15 := alCons([]any{71, 70024, 13}, __th_14)
	__th_16 := alCons([]any{70, 11, 70040}, __th_15)
	__th_17 := alCons([]any{12, 11, 1}, __th_16)
	__th_18 := alCons([]any{71, 70040, 11}, __th_17)
	__th_19 := alCons([]any{19, 7}, __th_18)
	__th_20 := alCons([]any{2, 10, 7, -120}, __th_19)
	return alCons([]any{21}, __th_20)
}

// Emit once-per-object shared SysV export-c TC save/restore, entry/exit/catch, and `gs:` restore helpers.
func xaBeX64TrampSharedHelpers(tcR15P any) any {
	tcOffs := []any{208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064}
	a1 := xaBeX64TrampSaveTcPtr(tcOffs, 0, []any{[]any{0, "__xa_x64_tramp_tc_save"}})
	a2 := xaBeX64TrampRestTcPtr(tcOffs, 0, alCons([]any{0, "__xa_x64_tramp_tc_rest"}, a1))
	__th_1 := func() any {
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
	__th_2 := xaBeX64TrampShEntry(tcR15P, __th_1)
	__th_3 := xaBeX64TrampShExit(__th_2)
	__th_4 := xaBeX64TrampShCatch(tcR15P, __th_3)
	return reverse(__th_4)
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

// Emit SysV FFI v2 TC entry setup with optional outlined shared helper (`out-p`). Both `gs:` and `tc-r15`
// admit the 4-slot fast path strictly when `TC[70040]==TC[70072]==TC[70064]==0` and clear ffi-last-err through
// `xa-be-x64-tramp-clear-err-onto`, keeping `rt_lib_err_active` balanced on every export and callback.
func xaBeX64TrampSysvEntryOntoOpt(cSym any, tcOffs any, baseOff any, tcR15P any, outP any, acc any) any {
	lCatchF := alCat(".Ltramp_catf_", cSym)
	lCatchR := alCat(".Ltramp_catr_", cSym)
	if alTruthy(outP) {
		__th_1 := acc
		__th_2 := alCons([]any{14, 7, 5, baseOff}, __th_1)
		__th_3 := alCons([]any{15, 6, lCatchF}, __th_2)
		__th_4 := alCons([]any{15, 2, lCatchR}, __th_3)
		return alCons([]any{9, "__xa_x64_tramp_sysv_entry"}, __th_4)
	} else {
		lReentIn := alCat(".Ltramp_rin_", cSym)
		lBody := alCat(".Ltramp_body_", cSym)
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
		aR1 := xaBeX64TrampSaveTcOpt(tcOffs, baseOff, nil, aR0)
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
}

// Emit SysV FFI v2 normal-return TC restoration with optional outlined shared helper (`out-p`).
func xaBeX64TrampSysvExitOntoOpt(cSym any, tcOffs any, baseOff any, outerOff any, nparams any, tcR15P any, outP any, acc any) any {
	if alTruthy(outP) {
		__th_1 := acc
		__th_2 := alCons([]any{14, 7, 5, baseOff}, __th_1)
		return alCons([]any{9, "__xa_x64_tramp_sysv_exit"}, __th_2)
	} else {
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
		__th_2 := xaBeX64TrampRestTcOpt(tcOffs, baseOff, nil, __th_1)
		__th_3 := xaBeX64TrampClearErrOnto(alCat(".Ltramp_cexr_", cSym), __th_2)
		__th_4 := alCons([]any{71, 70016, 12}, __th_3)
		__th_5 := alCons([]any{71, 70024, 13}, __th_4)
		__th_6 := alCons([]any{70, 11, 70040}, __th_5)
		__th_7 := alCons([]any{12, 11, 1}, __th_6)
		__th_8 := alCons([]any{71, 70040, 11}, __th_7)
		__th_9 := alCons([]any{2, 10, 5, outerOff}, __th_8)
		return alCons([]any{0, lEpiOk}, __th_9)
	}
}

// Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined shared helpers (`out-p`).
func xaBeX64TrampSysvCatchOntoOpt(cSym any, tcOffs any, baseOff any, outerOff any, tcR15P any, outP any, acc any) any {
	lCatchF := alCat(".Ltramp_catf_", cSym)
	lCatchR := alCat(".Ltramp_catr_", cSym)
	lEpiEr := alCat(".Ltramp_eper_", cSym)
	if alTruthy(outP) {
		__th_1 := acc
		__th_2 := alCons([]any{0, lCatchF}, __th_1)
		__th_3 := alCons([]any{14, 7, 5, baseOff}, __th_2)
		__th_4 := alCons([]any{9, "__xa_x64_tramp_sysv_catch_f"}, __th_3)
		__th_5 := alCons([]any{7, lEpiEr}, __th_4)
		__th_6 := alCons([]any{0, lCatchR}, __th_5)
		__th_7 := alCons([]any{14, 7, 5, baseOff}, __th_6)
		__th_8 := alCons([]any{9, "__xa_x64_tramp_sysv_catch_r"}, __th_7)
		return alCons([]any{0, lEpiEr}, __th_8)
	} else {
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
		__th_2 := xaBeX64TrampRestTcOpt(tcOffs, baseOff, nil, __th_1)
		__th_3 := alCons([]any{150, 70048, 1}, __th_2)
		__th_4 := alCons([]any{71, 70016, 12}, __th_3)
		__th_5 := alCons([]any{71, 70024, 13}, __th_4)
		__th_6 := alCons([]any{70, 11, 70040}, __th_5)
		__th_7 := alCons([]any{12, 11, 1}, __th_6)
		__th_8 := alCons([]any{71, 70040, 11}, __th_7)
		__th_9 := alCons([]any{2, 10, 5, outerOff}, __th_8)
		return alCons([]any{0, lEpiEr}, __th_9)
	}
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

// local
func xaBeX64PpSldHasCandP(xs any) bool {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		op := alHead(i0)
		r1 := alTail(xs)
		if (!((op == 42) || (op == 120))) {
			return xaBeX64PpSldHasCandP(r1)
		} else {
			d := nth(1, i0)
			rc := func() any { if ((alHead(alHead(r1)) == 0) && pairp(alTail(r1))) { return alTail(r1) }; return r1 }()
			i1 := alHead(rc)
			o1 := alHead(i1)
			if (pairp(alTail(rc)) &&
				alTruthy(func() any {
					o2 := alHead(alHead(alTail(rc)))
					return (((o2 == 5) || (o2 == 6)) &&
						((((o1 == 22) || (o1 == 28)) && (!(nth(1, i1) == d)) && (!(nth(2, i1) == d))) ||
							((o1 == 10) && (!(nth(1, i1) == d)))))
				}())) {
				return true
			} else {
				return xaBeX64PpSldHasCandP(r1)
			}
		}
	}
}

func xaBeX64PpSldLvCtx(ir any, noMvRetP any, lvCtx any) any {
	if (!(lvCtx == nil)) {
		return lvCtx
	} else {
		refM := xaBeX64CollectRefLbls(ir, map[any]any{})
		sp := xaBeX64LvSplit(ir, refM, nil, 0, nil, nil, nil, (!alTruthy(noMvRetP)), nil, map[any]any{})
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
		blks := func() any { if (blksRaw == nil) { return nil }; return xaBeX64LvPrepBlks(blksRaw, lblToBid, nil, retMask, nil) }()
		liveInM := func() any { if (blks == nil) { return nil }; return xaBeX64LvSolve(blks, alLen(blks)) }()
		if (liveInM == nil) {
			return nil
		} else {
			return []any{lblToBid, liveInM, retMask, -1}
		}
	}
}

// Explicit allowlist of strictly 0-argument non-returning runtime traps (excludes returning `rt_err_i64_msg`,
// `rt_err_user`, and all argument-taking `rt_err_*` routines).
// local
func xaBeX64PpSldTrapCallP(tgt any) bool {
	return (stringp(tgt) &&
		(alEqual(tgt, "rt_prim_oob") ||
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
			alEqual(tgt, "rt_err_str_big") ||
			alEqual(tgt, "rt_err_str_big_val") ||
			alEqual(tgt, "rt_err_arity") ||
			alEqual(tgt, "rt_err_notfn") ||
			alEqual(tgt, "rt_err_type") ||
			alEqual(tgt, "rt_err_type_val") ||
			alEqual(tgt, "rt_err_i64raw_ovf") ||
			alEqual(tgt, "rt_err_catch_depth") ||
			alEqual(tgt, "rt_err_not_map") ||
			alEqual(tgt, "rt_err_not_slice") ||
			alEqual(tgt, "rt_err_depth") ||
			alEqual(tgt, "rt_err_i32_rng") ||
			alEqual(tgt, "rt_err_u8_rng") ||
			alEqual(tgt, "rt_err_f32add_len") ||
			alEqual(tgt, "rt_err_i32add_len") ||
			alEqual(tgt, "rt_err_nul") ||
			alEqual(tgt, "rt_err_io") ||
			alEqual(tgt, "rt_err_f64_int") ||
			alEqual(tgt, "rt_err_arena_depth")))
}

// Stage-0 tail-recursive CFG deadness proof for non-pointer-proven `d` (treats strictly 0-arg noreturn runtime
// traps as dead exits; treats `op 75` (`pause`) as fallthrough; fails closed on all other calls or budget exhaustion).
// local
func xaBeX64PpSldDeadCfgP(d int64, xs any, ltM any, wl any, seen any, fuel int64, em any, ev any, retM int64) bool {
	if (fuel <= 0) {
		return nil
	} else if (xs == nil) {
		if (wl == nil) {
			return true
		} else {
			nx := alHead(wl)
			if alHas(seen, nx) {
				return xaBeX64PpSldDeadCfgP(d, nil, ltM, alTail(wl), seen, fuel, em, ev, retM)
			} else {
				tl := alGet(ltM, nx)
				if (tl == nil) {
					return nil
				} else {
					return xaBeX64PpSldDeadCfgP(d, tl, ltM, alTail(wl), alPut(seen, nx, true), fuel, em, ev, retM)
				}
			}
		}
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		bit := alWrap(alShl(1, d))
		if (op == 0) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				return xaBeX64PpSldDeadCfgP(d, nil, ltM, wl, seen, fuel, em, ev, retM)
			} else {
				return xaBeX64PpSldDeadCfgP(d, r1, ltM, wl, alPut(seen, lbl, true), alWrap((fuel - 1)), em, ev, retM)
			}
		} else if ((op == 51) || (op == 75) || (op == 191) || (op == 267)) {
			return xaBeX64PpSldDeadCfgP(d, r1, ltM, wl, seen, alWrap((fuel - 1)), em, ev, retM)
		} else if (op == 21) {
			if ((retM & bit) == 0) {
				return xaBeX64PpSldDeadCfgP(d, nil, ltM, wl, seen, alWrap((fuel - 1)), em, ev, retM)
			} else {
				panic("non-exhaustive")
			}
		} else if (op == 9) {
			if alTruthy(xaBeX64PpSldTrapCallP(nth(1, ins))) {
				return xaBeX64PpSldDeadCfgP(d, nil, ltM, wl, seen, alWrap((fuel - 1)), em, ev, retM)
			} else {
				panic("non-exhaustive")
			}
		} else if ((op == 7) || (op == 8)) {
			tgt := nth(1, ins)
			if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return xaBeX64PpSldDeadCfgP(d, nil, ltM, alCons(tgt, wl), seen, alWrap((fuel - 1)), em, ev, retM)
			} else {
				panic("non-exhaustive")
			}
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return xaBeX64PpSldDeadCfgP(d, r1, ltM, alCons(tgt, wl), seen, alWrap((fuel - 1)), em, ev, retM)
			} else {
				panic("non-exhaustive")
			}
		} else if ((op == 59) || (op == 60)) {
			return nil
		} else {
			u0 := xaBeX64LvStep(ins, 0, em, ev, nil, 0)
			if (!((u0 & bit) == 0)) {
				return nil
			} else {
				u1 := xaBeX64LvStep(ins, bit, em, ev, nil, 0)
				if ((u1 & bit) == 0) {
					return xaBeX64PpSldDeadCfgP(d, nil, ltM, wl, seen, alWrap((fuel - 1)), em, ev, retM)
				} else {
					return xaBeX64PpSldDeadCfgP(d, r1, ltM, wl, seen, alWrap((fuel - 1)), em, ev, retM)
				}
			}
		}
	}
}

// Exact deadness check for register `d` starting at `xs` (peephole bounded scan + exact CFG `lv-ctx`).
func xaBeX64PpSldDeadP(d int64, xs any, ltM any, noMvRetP any, lvCtx any) bool {
	return (alTruthy(xaBeX64PpR2DeadSrP(d, xs, ltM, noMvRetP, 96)) ||
		((!(lvCtx == nil)) &&
			(!(d == nth(3, lvCtx))) &&
			alTruthy(xaBeX64PpHbmRegDeadP(d, xs, nth(0, lvCtx), nth(1, lvCtx), nth(2, lvCtx)))))
}

// Deadness check for non-pointer-proven `d` (adds CFG traversal treating 0-arg noreturn traps as dead exits).
// local
func xaBeX64PpSldDeadNonptrP(d int64, xs any, ltM any, noMvRetP any, lvCtx any) bool {
	return (alTruthy(xaBeX64PpSldDeadP(d, xs, ltM, noMvRetP, lvCtx)) ||
		(((lvCtx == nil) || (!(d == nth(3, lvCtx)))) &&
			alTruthy(func() any {
				rm := func() any { if (lvCtx == nil) { return 61501 }; return nth(2, lvCtx) }()
				return xaBeX64PpSldDeadCfgP(d, xs, ltM, nil, map[any]any{}, 800, map[any]any{}, nil, rm)
			}())))
}

// Exact deadness check for register `d` at local branch target `lbl`.
func xaBeX64PpSldDeadLblP(d int64, lbl any, ltM any, noMvRetP any, lvCtx any, nonptrP bool) bool {
	return (((!(lvCtx == nil)) &&
			(!(d == nth(3, lvCtx))) &&
			alTruthy(func() any {
				bid := alGet(nth(0, lvCtx), lbl)
				return ((!(bid == nil)) && ((alVecRef(nth(1, lvCtx), bid) & alWrap(alShl(1, d))) == 0))
			}())) ||
		alTruthy(func() any {
			tl := alGet(ltM, lbl)
			return alAnd(
				(!(tl == nil)),
				func() any {
					return func() any { if alTruthy(nonptrP) { return xaBeX64PpSldDeadNonptrP(d, tl, ltM, noMvRetP, lvCtx) }; return xaBeX64PpSldDeadP(d, tl, ltM, noMvRetP, lvCtx) }()
				},
			)
		}()))
}

// O(1) check: `(120 d ...)` consumed only by `(test d, d | cmp d, K); je/jne` (`0 <= K <= 2^31 - 1`) with `d` dead after.
// local
func xaBeX64PpSldEqDeadP(d int64, xs0 any, ltM any, noMvRetP any, lvCtx any) bool {
	xs := func() any { if (pairp(xs0) && (alHead(alHead(xs0)) == 0)) { return alTail(xs0) }; return xs0 }()
	if ((!pairp(xs)) || (!pairp(alTail(xs)))) {
		return nil
	} else {
		c1 := alHead(xs)
		j1 := alHead(alTail(xs))
		rest := alTail(alTail(xs))
		oc := alHead(c1)
		oj := alHead(j1)
		return (((oj == 5) || (oj == 6)) &&
			(alEqual(nth(1, j1), "e") || alEqual(nth(1, j1), "ne")) &&
			(((oc == 28) && (nth(1, c1) == d) && (nth(2, c1) == d)) ||
				((oc == 10) &&
					(nth(1, c1) == d) &&
					numberp(nth(2, c1)) &&
					(!(f64p(nth(2, c1)))) &&
					(nth(2, c1) >= 0) &&
					(nth(2, c1) <= 2147483647))) &&
			alTruthy(func() any {
				lbl := nth(2, j1)
				tl := alGet(ltM, nth(2, j1))
				return alAnd(
					(!(tl == nil)),
					func() any {
						return alAnd(
							xaBeX64PpR2FlagsDeadLtP(rest, ltM, 16),
							func() any {
								return alAnd(
									xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16),
									func() any {
										return alAnd(
											xaBeX64PpSldDeadNonptrP(d, rest, ltM, noMvRetP, lvCtx),
											func() any {
												return xaBeX64PpSldDeadLblP(d, lbl, ltM, noMvRetP, lvCtx, true)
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

// O(1) check: `(120 d ...)` immediately followed by `[(0 L)] (145 32 d2 d)` with `d` dead after -> safe to demote to `op 42`.
// local
func xaBeX64PpSldSextDeadP(d int64, xs0 any, ltM any, noMvRetP any, lvCtx any) bool {
	xs := func() any { if (pairp(xs0) && (alHead(alHead(xs0)) == 0)) { return alTail(xs0) }; return xs0 }()
	return (pairp(xs) &&
		alTruthy(func() any {
			nx := alHead(xs)
			return alAnd(
				(alHead(nx) == 145),
				func() any {
					return alAnd(
						(nth(1, nx) == 32),
						func() any {
							return alAnd(
								(nth(3, nx) == d),
								func() any {
									return alOr(
										(nth(2, nx) == d),
										func() any {
											return xaBeX64PpSldDeadNonptrP(d, alTail(xs), ltM, noMvRetP, lvCtx)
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

// Extract length-prefixed bijective function tag `<len>_<name>` from entry label `(0 name)`.
// Because the leading decimal length uniquely delimits `<name>`, distinct functions never share prefixes.
// local
func xaBeX64PpFnTag(ir any) string {
	s := func() any { if (pairp(ir) && (alHead(alHead(ir)) == 0)) { return alStr(nth(1, alHead(ir))) }; return "fn" }()
	return alCat(alStr(alLen(s)), "_", s)
}

// Allocate a fresh local label `(cat pfx sid)` unused in `lt-m` and `ref-m`, returning `(cons lbl next-sid)`.
// local
func xaBeX64PpSldFreshLbl(pfx string, sid int64, ltM any, refM any) any {
	cand := alCat(pfx, alStr(sid))
	if (alHas(ltM, cand) || alHas(refM, cand)) {
		return xaBeX64PpSldFreshLbl(pfx, alWrap((sid + 1)), ltM, refM)
	} else {
		return alCons(cand, alWrap((sid + 1)))
	}
}

// Rewrite pass for `xa-be-x64-pp-sink-ld32-cmp-ex`: sink pure indexed 32-bit loads past independent compares/branches
// and apply exact-CFG `movsxd -> movl` demotion, prefixing any cold `(0 L_mid)` stubs with `fn-pfx`.
// local
func xaBeX64PpSldRw(xs any, ltM any, refM any, noMvRetP any, lvCtx any, stubOkP bool, fnPfx string, sid int64, chg bool, acc any, stubs any) any {
	if (xs == nil) {
		if (!alTruthy(chg)) {
			return nil
		} else {
			return xaRevPrepend(acc, reverse(stubs))
		}
	} else {
		i0 := alHead(xs)
		r1 := alTail(xs)
		op0 := alHead(i0)
		if (op0 == 6) {
			return xaBeX64PpSldRw(
				r1,
				ltM,
				refM,
				noMvRetP,
				lvCtx,
				stubOkP,
				fnPfx,
				sid,
				chg,
				alCons([]any{5, nth(1, i0), nth(2, i0)}, acc),
				stubs,
			)
		} else if (op0 == 8) {
			return xaBeX64PpSldRw(
				r1,
				ltM,
				refM,
				noMvRetP,
				lvCtx,
				stubOkP,
				fnPfx,
				sid,
				chg,
				alCons([]any{7, nth(1, i0)}, acc),
				stubs,
			)
		} else if (!((op0 == 42) || (op0 == 120))) {
			return xaBeX64PpSldRw(r1, ltM, refM, noMvRetP, lvCtx, stubOkP, fnPfx, sid, chg, alCons(i0, acc), stubs)
		} else {
			d := nth(1, i0)
			npP := ((61448 & alWrap(alShl(1, d))) == 0)
			midL := func() any { if (pairp(r1) && (alHead(alHead(r1)) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(r1))))) { return nth(1, alHead(r1)) }; return nil }()
			rc := func() any { if (midL == nil) { return r1 }; return alTail(r1) }()
			if (((midL == nil) || alTruthy(stubOkP)) &&
				(!(d == 4)) &&
				(!(d == 5)) &&
				pairp(rc) &&
				pairp(alTail(rc)) &&
				alTruthy(func() any {
					i1 := alHead(rc)
					i2 := alHead(alTail(rc))
					o1 := alHead(i1)
					o2 := alHead(i2)
					return alAnd(
						((o2 == 5) || (o2 == 6)),
						func() any {
							return alAnd(
								((((o1 == 22) || (o1 == 28)) && (!(nth(1, i1) == d)) && (!(nth(2, i1) == d))) ||
									((o1 == 10) && (!(nth(1, i1) == d)))),
								func() any {
									return xaBeX64PpSldDeadLblP(d, nth(2, i2), ltM, noMvRetP, lvCtx, npP)
								},
							)
						},
					)
				}())) {
				r2 := alTail(alTail(rc))
				i1 := alHead(rc)
				i2 := alHead(alTail(rc))
				j2 := func() any { if (alHead(i2) == 6) { return []any{5, nth(1, i2), nth(2, i2)} }; return i2 }()
				dem := alAnd(
					(op0 == 120),
					func() any {
						return alOr(
							xaBeX64PpSldEqDeadP(d, r2, ltM, noMvRetP, lvCtx),
							func() any {
								return xaBeX64PpSldSextDeadP(d, r2, ltM, noMvRetP, lvCtx)
							},
						)
					},
				)
				ld1 := func() any { if alTruthy(dem) { return alCons(42, alTail(i0)) }; return i0 }()
				if (midL == nil) {
					return xaBeX64PpSldRw(
						r2,
						ltM,
						refM,
						noMvRetP,
						lvCtx,
						stubOkP,
						fnPfx,
						sid,
						true,
						alCons(ld1, alCons(j2, alCons(i1, acc))),
						stubs,
					)
				} else {
					fr := xaBeX64PpSldFreshLbl(fnPfx, sid, ltM, refM)
					pl := alHead(fr)
					sb := []any{[]any{0, midL}, i1, j2, []any{7, pl}}
					return xaBeX64PpSldRw(
						r2,
						ltM,
						refM,
						noMvRetP,
						lvCtx,
						stubOkP,
						fnPfx,
						alTail(fr),
						true,
						alCons([]any{0, pl}, alCons(ld1, alCons(j2, alCons(i1, acc)))),
						xaRevPrepend(sb, stubs),
					)
				}
			} else if ((op0 == 120) &&
				(!(d == 4)) &&
				(!(d == 5)) &&
				pairp(r1) &&
				(alTruthy(xaBeX64PpSldEqDeadP(d, r1, ltM, noMvRetP, lvCtx)) ||
					alTruthy(xaBeX64PpSldSextDeadP(d, r1, ltM, noMvRetP, lvCtx)))) {
				return xaBeX64PpSldRw(
					r1,
					ltM,
					refM,
					noMvRetP,
					lvCtx,
					stubOkP,
					fnPfx,
					sid,
					true,
					alCons(alCons(42, alTail(i0)), acc),
					stubs,
				)
			} else {
				return xaBeX64PpSldRw(r1, ltM, refM, noMvRetP, lvCtx, stubOkP, fnPfx, sid, chg, alCons(i0, acc), stubs)
			}
		}
	}
}

// True when the last instruction of `xs` cannot fall through into appended cold stubs: `7`/`8`/`21`/`60`,
// or a strictly 0-arg noreturn runtime trap `(9 tgt)` optionally followed by trailing `(75)` (`pause`).
// local
func xaBeX64PpSldLastNftP(xs any, ok bool) bool {
	if (xs == nil) {
		return ok
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		ok1 := func() any {
			if ((op == 7) || (op == 8) || (op == 21) || (op == 60)) {
				return true
			} else if (op == 9) {
				return xaBeX64PpSldTrapCallP(nth(1, ins))
			} else if (op == 75) {
				return ok
			} else {
				return nil
			}
		}()
		return xaBeX64PpSldLastNftP(alTail(xs), ok1)
	}
}

// Public entry for R25-4: sink pure indexed 32-bit loads past independent branches + exact-CFG `movsxd -> movl` demotion.
func xaBeX64PpSinkLd32CmpEx(ir any, noMvRetP any, lvCtx any) any {
	if (!alTruthy(xaBeX64PpSldHasCandP(ir))) {
		return alCons(ir, lvCtx)
	} else {
		ltM := xaBeX64PpDm120LblMap(ir, map[any]any{})
		refM := xaBeX64CollectRefLbls(ir, map[any]any{})
		ctx := xaBeX64PpSldLvCtx(ir, noMvRetP, lvCtx)
		stubOkP := alAnd(
			xaBeX64PpSldLastNftP(ir, nil),
			func() any {
				return (!(alTruthy(xaBeX64PpCsfFrameSplitP(alTail(ir), nil))))
			},
		)
		fnPfx := alCat(".Lsld_", xaBeX64PpFnTag(ir), "_p_")
		rw := xaBeX64PpSldRw(ir, ltM, refM, noMvRetP, ctx, stubOkP, fnPfx, 0, nil, nil, nil)
		return alCons(func() any { if (rw == nil) { return ir }; return rw }(), ctx)
	}
}

// Store-free, label-free opcodes permitted in the straight-line loop prefix between `(0 H)` and the forwarded load.
// local
func xaBeX64LcNoStoreP(op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 2, 4, 5, 6, 10, 11, 12, 13, 14, 22, 23, 24, 25, 26, 27, 28, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 51, 56, 61, 62, 76, 120, 135, 140, 141, 143, 145, 148, 163, 187, 191, 245, 246, 247, 261, 263, 267:
		return true
	default:
		return nil
	}
}

// Return `(cons read-write-mask def-mask)` for known x86-64 MIR instruction `ins`, or `nil` on unknown/complex ops.
// local
func xaBeX64LcRwDef(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 51, 75, 191, 267:
		return alCons(0, 0)
	case 1, 2, 14, 38, 56, 77, 135, 143, 245, 261:
		d := alWrap(alShl(1, nth(1, ins)))
		return alCons((d | alWrap(alShl(1, nth(2, ins)))), d)
	case 4, 15, 16:
		d := alWrap(alShl(1, nth(1, ins)))
		return alCons(d, d)
	case 10, 13:
		return alCons(alWrap(alShl(1, nth(1, ins))), 0)
	case 11, 12, 31, 32, 33, 34, 35, 36, 61, 62, 141, 266:
		d := alWrap(alShl(1, nth(1, ins)))
		return alCons(d, d)
	case 22, 28, 263:
		return alCons((alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins)))), 0)
	case 23, 24, 25, 26, 27, 37, 163:
		d := alWrap(alShl(1, nth(1, ins)))
		return alCons((d | alWrap(alShl(1, nth(2, ins)))), d)
	case 40, 42, 44, 120, 148, 187, 246, 247:
		d := alWrap(alShl(1, nth(1, ins)))
		return alCons((d | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))), d)
	case 41, 43, 45, 188, 248:
		return alCons((alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))), 0)
	case 3, 39, 136, 144:
		return alCons((alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(3, ins)))), 0)
	case 52:
		return alCons(5, 4)
	case 63, 64, 65, 66, 238:
		return alCons((5 | alWrap(alShl(1, nth(1, ins)))), 5)
	case 19:
		d := alWrap(alShl(1, nth(1, ins)))
		return alCons((d | 16), (d | 16))
	case 21:
		return alCons(0, 0)
	case 76, 145:
		d := alWrap(alShl(1, nth(2, ins)))
		return alCons((d | alWrap(alShl(1, nth(3, ins)))), d)
	case 140:
		d := alWrap(alShl(1, nth(2, ins)))
		return alCons(d, d)
	default:
		return nil
	}
}

// Peel optional single leading local label `(0 L)` from `xs` -> `(cons opt-lbl rest)`.
// local
func xaBeX64LcPeelLbl(xs any) any {
	if (pairp(xs) && (alHead(alHead(xs)) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(xs))))) {
		return alCons(nth(1, alHead(xs)), alTail(xs))
	} else {
		return alCons(nil, xs)
	}
}

// Match `(22 ri lim) (5|6 "ae" Lt) [(0 L1)] [(34 ri K)] (42|120 rv A ri [disp])` -> `(list lop rv A ri lim shk disp Lt L1 rest)` or nil.
// local
func xaBeX64LcMatchLd(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil) || (alTail(alTail(xs)) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		p2 := xaBeX64LcPeelLbl(alTail(alTail(xs)))
		l1 := alHead(p2)
		r2 := alTail(p2)
		okC := (pairp(r2) &&
			(alHead(i0) == 22) &&
			((alHead(i1) == 5) || (alHead(i1) == 6)) &&
			alEqual(nth(1, i1), "ae"))
		if (!alTruthy(okC)) {
			return nil
		} else {
			ri := nth(1, i0)
			lim := nth(2, i0)
			lt := nth(2, i1)
			i2 := alHead(r2)
			hasS := ((alHead(i2) == 34) &&
				(nth(1, i2) == ri) &&
				numberp(nth(2, i2)) &&
				(nth(2, i2) >= 1) &&
				(nth(2, i2) <= 4) &&
				pairp(alTail(r2)))
			shk := func() any { if alTruthy(hasS) { return nth(2, i2) }; return 0 }()
			ld := func() any { if alTruthy(hasS) { return alHead(alTail(r2)) }; return i2 }()
			rest := func() any { if alTruthy(hasS) { return alTail(alTail(r2)) }; return alTail(r2) }()
			lop := alHead(ld)
			if (((lop == 42) || (lop == 120)) &&
				(nth(3, ld) == ri) &&
				alTruthy(func() any {
					rv := nth(1, ld)
					a := nth(2, ld)
					return ((!(rv == 4)) &&
						(!(rv == 5)) &&
						(!(ri == 4)) &&
						(!(ri == 5)) &&
						(!(a == 4)) &&
						(!(a == 5)) &&
						(!(lim == 4)) &&
						(!(lim == 5)) &&
						(!(rv == ri)) &&
						(!(rv == a)) &&
						(!(rv == lim)) &&
						(!(ri == a)) &&
						(!(ri == lim)))
				}())) {
				return []any{lop, nth(1, ld), nth(2, ld), ri, lim, shk, xaIdxDisp(ld), lt, l1, rest}
			} else {
				return nil
			}
		}
	}
}

// Match `[(0 Lgot)] (22 rw lim) (5|6 "ae" Lt2) [(0 L2)] [(34 rw K)] (43 A rw rv [disp]) (11 iv 1) (22 iv end) (5|6 cc H)`.
// When `(0 L2)` is present and referenced in `ref-m`, requires `after-be` to start with a local `(7|8 ex-l)` so the
// cold `(0 L2)` stub can invalidate `k1`, store `rv` without poisoning the cache, and execute the loop back-edge safely.
// local
func xaBeX64LcMatchSt(xs0 any, a any, lim any, rv any, shk int64, disp int64, hdr any, refM any) any {
	p0 := xaBeX64LcPeelLbl(xs0)
	lgot := alHead(p0)
	xs := alTail(p0)
	if ((xs == nil) || (alTail(xs) == nil) || (alTail(alTail(xs)) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		p2 := xaBeX64LcPeelLbl(alTail(alTail(xs)))
		l20 := alHead(p2)
		r2 := alTail(p2)
		l2 := func() any { if ((!(l20 == nil)) && alHas(refM, l20)) { return l20 }; return nil }()
		if (!(pairp(r2) &&
			(alHead(i0) == 22) &&
			(nth(2, i0) == lim) &&
			((alHead(i1) == 5) || (alHead(i1) == 6)) &&
			alEqual(nth(1, i1), "ae"))) {
			return nil
		} else {
			rw := nth(1, i0)
			lt2 := nth(2, i1)
			hasS := (shk > 0)
			shOk := ((!alTruthy(hasS)) ||
				(pairp(r2) && pairp(alTail(r2)) && alEqual(alHead(r2), []any{34, rw, shk})))
			st := func() any { if (alTruthy(shOk) && pairp(r2)) { return func() any { if alTruthy(hasS) { return alHead(alTail(r2)) }; return alHead(r2) }() }; return nil }()
			r3 := func() any { if (alTruthy(shOk) && pairp(r2)) { return func() any { if alTruthy(hasS) { return alTail(alTail(r2)) }; return alTail(r2) }() }; return nil }()
			if (!(alTruthy(shOk) &&
				pairp(st) &&
				(alHead(st) == 43) &&
				(nth(1, st) == a) &&
				(nth(2, st) == rw) &&
				(nth(3, st) == rv) &&
				alEqual(xaIdxDisp(st), disp) &&
				(!(rw == 4)) &&
				(!(rw == 5)) &&
				(!(rw == a)) &&
				(!(rw == lim)) &&
				(!(rw == rv)) &&
				pairp(r3) &&
				pairp(alTail(r3)) &&
				pairp(alTail(alTail(r3))))) {
				return nil
			} else {
				b0 := alHead(r3)
				b1 := alHead(alTail(r3))
				b2 := nth(2, r3)
				r4 := alTail(alTail(alTail(r3)))
				exOk := alOr(
					(l2 == nil),
					func() any {
						return alAnd(
							pairp(r4),
							func() any {
								return alAnd(
									((alHead(alHead(r4)) == 7) || (alHead(alHead(r4)) == 8)),
									func() any {
										return xaBeX64PeepLocalLblP(nth(1, alHead(r4)))
									},
								)
							},
						)
					},
				)
				if (alTruthy(exOk) &&
					(alHead(b0) == 11) &&
					(alHead(b1) == 22) &&
					((alHead(b2) == 5) || (alHead(b2) == 6)) &&
					alEqual(nth(2, b2), hdr) &&
					(!(nth(1, b0) == a)) &&
					(!(nth(1, b0) == lim))) {
					return []any{rw, lt2, []any{b0, b1, b2}, r4, lgot, l2}
				} else {
					return nil
				}
			}
		}
	}
}

// Walk straight-line store-free prefix from `(0 hdr)` looking for `match-ld` + `match-st`.
// Interior labels `(0 L)` are admitted strictly when `L` is local and unreferenced in `ref-m` (fallthrough-only).
// local
func xaBeX64LcScanPath(xs any, hdr any, fuel int64, refM any, revPfx any, prw int64, pfxExits any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		lm := xaBeX64LcMatchLd(xs)
		sm := func() any {
			if (lm == nil) {
				return nil
			} else {
				return xaBeX64LcMatchSt(
					nth(9, lm),
					nth(2, lm),
					nth(4, lm),
					nth(1, lm),
					nth(5, lm),
					nth(6, lm),
					hdr,
					refM,
				)
			}
		}()
		if (!(sm == nil)) {
			rw1 := (prw | (alWrap(alShl(1, nth(1, lm))) | (alWrap(alShl(1, nth(2, lm))) | (alWrap(alShl(1, nth(3, lm))) | (alWrap(alShl(1, nth(4, lm))) | alWrap(alShl(1, nth(0, sm))))))))
			b0 := nth(0, nth(2, sm))
			b1 := nth(1, nth(2, sm))
			rw2 := (rw1 | (alWrap(alShl(1, nth(1, b0))) | (alWrap(alShl(1, nth(1, b1))) | alWrap(alShl(1, nth(2, b1))))))
			return []any{revPfx, lm, sm, rw2, alCons(nth(7, lm), alCons(nth(1, sm), pfxExits)), pfxExits}
		} else {
			ins := alHead(xs)
			op := alHead(ins)
			rwd := xaBeX64LcRwDef(ins)
			if (op == 0) {
				if (alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) && (!(alHas(refM, nth(1, ins))))) {
					return xaBeX64LcScanPath(alTail(xs), hdr, alWrap((fuel - 1)), refM, alCons(ins, revPfx), prw, pfxExits)
				} else {
					return nil
				}
			} else if ((!alTruthy(xaBeX64LcNoStoreP(op))) || (rwd == nil)) {
				return nil
			} else {
				ex1 := func() any { if ((op == 5) || (op == 6)) { return alCons(nth(2, ins), pfxExits) }; return pfxExits }()
				return xaBeX64LcScanPath(
					alTail(xs),
					hdr,
					alWrap((fuel - 1)),
					refM,
					alCons(ins, revPfx),
					(prw | alHead(rwd)),
					ex1,
				)
			}
		}
	}
}

// True when straight-line block starting at `xs` ends in `(21)` (`ret`) with no branches/calls (an exit epilogue).
// local
func xaBeX64LcEpilogueP(xs any, k int64) bool {
	if ((xs == nil) || (k <= 0)) {
		return nil
	} else {
		op := alHead(alHead(xs))
		if (op == 21) {
			return true
		} else if ((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 59) || (op == 60)) {
			return nil
		} else {
			return xaBeX64LcEpilogueP(alTail(xs), alWrap((k - 1)))
		}
	}
}

// True when `xs` starts with a strictly 0-arg noreturn runtime trap call, which can never reach `hdr`.
// local
func xaBeX64LcTrapBlkP(xs any) bool {
	return (pairp(xs) && (alHead(alHead(xs)) == 9) && alTruthy(xaBeX64PpSldTrapCallP(nth(1, alHead(xs)))))
}

// Scan one straight-line block starting at `xs` until terminator (`7`/`8`/`21`/fallthrough `(0 L)`), pushing every
// reachable local target (including fallthrough `(0 L)`) onto `wl`. Returns `'bad` on any call/indirect-jmp or write to `a`/`lim`.
// local
func xaBeX64LcScanBlk(xs any, a int64, lim int64, wl any) any {
	if (xs == nil) {
		return wl
	} else if alTruthy(xaBeX64LcTrapBlkP(xs)) {
		return wl
	} else if alTruthy(xaBeX64LcEpilogueP(xs, 24)) {
		return wl
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rwd := xaBeX64LcRwDef(ins)
		if (op == 0) {
			if alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) {
				return alCons(nth(1, ins), wl)
			} else {
				return alSym("bad")
			}
		} else if ((op == 9) ||
			(op == 59) ||
			(op == 60) ||
			(op == 15) ||
			(op == 16) ||
			(op == 17) ||
			(op == 47) ||
			(op == 180) ||
			(rwd == nil)) {
			return alSym("bad")
		} else if (!((alTail(rwd) & (alWrap(alShl(1, a)) | alWrap(alShl(1, lim)))) == 0)) {
			return alSym("bad")
		} else if ((op == 7) || (op == 8)) {
			if alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) {
				return alCons(nth(1, ins), wl)
			} else {
				return alSym("bad")
			}
		} else if ((op == 5) || (op == 6)) {
			if alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))) {
				return xaBeX64LcScanBlk(alTail(xs), a, lim, alCons(nth(2, ins), wl))
			} else {
				return alSym("bad")
			}
		} else {
			return xaBeX64LcScanBlk(alTail(xs), a, lim, wl)
		}
	}
}

// BFS over all blocks reachable from `hdr` (excluding `ret` epilogues and 0-arg noreturn traps):
// verifies zero calls/indirect jumps and neither `a` nor `lim` is ever written on any path reachable from `hdr`.
// local
func xaBeX64LcReachOkP(wl any, seen any, a int64, lim int64, ltM any, fuel int64) bool {
	if (wl == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else if alHas(seen, alHead(wl)) {
		return xaBeX64LcReachOkP(alTail(wl), seen, a, lim, ltM, fuel)
	} else {
		lbl := alHead(wl)
		tl := alGet(ltM, lbl)
		if (tl == nil) {
			return nil
		} else {
			wl1 := xaBeX64LcScanBlk(tl, a, lim, alTail(wl))
			if alEq(wl1, alSym("bad")) {
				return nil
			} else {
				return xaBeX64LcReachOkP(wl1, alPut(seen, lbl, true), a, lim, ltM, alWrap((fuel - 1)))
			}
		}
	}
}

// True when register `r` is dead at every exit label in `exits`.
// local
func xaBeX64LcDeadExitsP(r int64, exits any, ltM any, noMvRetP any, lvCtx any) bool {
	if (exits == nil) {
		return true
	} else {
		tl := alGet(ltM, alHead(exits))
		return ((!(tl == nil)) &&
			alTruthy(xaBeX64PpSldDeadP(r, tl, ltM, noMvRetP, lvCtx)) &&
			alTruthy(xaBeX64LcDeadExitsP(r, alTail(exits), ltM, noMvRetP, lvCtx)))
	}
}

// Pick the first register in `cands` not in `forb`, dead at `hdr-tail`, `after-be`, and every exit in `exits`.
// local
func xaBeX64LcPickReg(cands any, forb int64, hdrTail any, afterBe any, exits any, ltM any, noMvRetP any, lvCtx any) int64 {
	if (cands == nil) {
		return -1
	} else {
		r := alHead(cands)
		if (((forb & alWrap(alShl(1, r))) == 0) &&
			(!(r == nth(3, lvCtx))) &&
			alTruthy(xaBeX64PpSldDeadP(r, hdrTail, ltM, noMvRetP, lvCtx)) &&
			alTruthy(xaBeX64PpSldDeadP(r, afterBe, ltM, noMvRetP, lvCtx)) &&
			alTruthy(xaBeX64LcDeadExitsP(r, exits, ltM, noMvRetP, lvCtx))) {
			return r
		} else {
			return xaBeX64LcPickReg(alTail(cands), forb, hdrTail, afterBe, exits, ltM, noMvRetP, lvCtx)
		}
	}
}

// Collect callee-saved GPRs (`rbx`, `r12..r15`) saved in the function prologue before the first branch/call.
// local
func xaBeX64LcProSaved(xs any, k int64, acc any) any {
	if ((xs == nil) || (k <= 0)) {
		return acc
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 3) &&
			(nth(1, ins) == 5) &&
			alTruthy(func() any {
				r := nth(3, ins)
				return ((r == 3) || ((r >= 12) && (r <= 15)))
			}())) {
			return xaBeX64LcProSaved(alTail(xs), alWrap((k - 1)), alCons(nth(3, ins), acc))
		} else if ((op == 5) && alEqual(nth(2, ins), "rt_sb_stack_err")) {
			return xaBeX64LcProSaved(alTail(xs), alWrap((k - 1)), acc)
		} else if ((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 21)) {
			return acc
		} else {
			return xaBeX64LcProSaved(alTail(xs), alWrap((k - 1)), acc)
		}
	}
}

// True when `ri` is provably a 32-bit sign/zero-extended value (`op 42`/`120`/`135`/`261`/`145 32`) in `rev-pfx`,
// guaranteeing `ri` can never equal the 64-bit sentinel `2^62 = 4611686018427387904`.
// local
func xaBeX64LcRi32P(ri int64, revPfx any) bool {
	if (revPfx == nil) {
		return nil
	} else {
		ins := alHead(revPfx)
		op := alHead(ins)
		rwd := xaBeX64LcRwDef(ins)
		if (rwd == nil) {
			return nil
		} else if ((alTail(rwd) & alWrap(alShl(1, ri))) == 0) {
			return xaBeX64LcRi32P(ri, alTail(revPfx))
		} else if ((op == 42) || (op == 120) || (op == 135) || (op == 261)) {
			return true
		} else if ((op == 145) && (nth(1, ins) == 32)) {
			return true
		} else {
			return nil
		}
	}
}

// Find the first back-edge loop header matching `lc-scan-path` with loop-invariant `a`/`lim`, proven 32-bit `ri`,
// and two dead cache registers `(k1, k2)`.
// local
func xaBeX64LcFind(xs any, bm any, cands any, ltM any, refM any, noMvRetP any, lvCtx any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if (!((alHead(ins) == 0) && alHas(bm, nth(1, ins)))) {
			return xaBeX64LcFind(r1, bm, cands, ltM, refM, noMvRetP, lvCtx)
		} else {
			hdr := nth(1, ins)
			hit := xaBeX64LcScanPath(r1, hdr, 24, refM, nil, 0, nil)
			if (hit == nil) {
				return xaBeX64LcFind(r1, bm, cands, ltM, refM, noMvRetP, lvCtx)
			} else {
				revPfx := nth(0, hit)
				lm := nth(1, hit)
				sm := nth(2, hit)
				rwm := nth(3, hit)
				exits := nth(4, hit)
				pfxExits := nth(5, hit)
				a := nth(2, lm)
				ri := nth(3, lm)
				lim := nth(4, lm)
				afterLd := nth(9, lm)
				afterBe := nth(3, sm)
				okRi := alAnd(
					xaBeX64LcRi32P(ri, revPfx),
					func() any {
						return xaBeX64PpSldDeadP(ri, afterLd, ltM, noMvRetP, lvCtx)
					},
				)
				okInv := alAnd(
					okRi,
					func() any {
						return xaBeX64LcReachOkP([]any{hdr}, map[any]any{}, a, lim, ltM, 512)
					},
				)
				k1 := func() any { if alTruthy(okInv) { return xaBeX64LcPickReg(cands, rwm, r1, afterBe, exits, ltM, noMvRetP, lvCtx) }; return -1 }()
				k2 := func() any { if (k1 >= 0) { return xaBeX64LcPickReg(cands, (rwm | alWrap(alShl(1, k1))), r1, afterBe, exits, ltM, noMvRetP, lvCtx) }; return -1 }()
				if (k2 >= 0) {
					return []any{hdr, k1, k2, lm, sm, reverse(revPfx), r1, pfxExits}
				} else {
					return xaBeX64LcFind(r1, bm, cands, ltM, refM, noMvRetP, lvCtx)
				}
			}
		}
	}
}

// True when `pfx` tail neither reads nor writes any register in `mask` (`iv`/`lim2`), and every branch target has dead RFLAGS.
// local
func xaBeX64LcU2PfxOkP(xs any, mask int64, ltM any) bool {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rwd := xaBeX64LcRwDef(ins)
		return ((!(rwd == nil)) &&
			((alHead(rwd) & mask) == 0) &&
			((!((op == 5) || (op == 6))) ||
				alTruthy(func() any {
					tl := alGet(ltM, nth(2, ins))
					return alAnd((!(tl == nil)), func() any { return xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16) })
				}())) &&
			alTruthy(xaBeX64LcU2PfxOkP(alTail(xs), mask, ltM)))
	}
}

// Rewrite `pfx` for unrolled lane `step` (`0..k-1`): strip unreferenced fallthrough labels `(0 L)` so zero duplicate
// labels are emitted across lanes, bump first load's disp by `4 * step`, and redirect every `(5|6 cc L)` to a cold bridge.
// local
func xaBeX64LcU2RwPfx(xs any, first bool, iv int64, lim2 int64, step int64, rAdj int64, tag any, bi int64, acc any, stubs any) any {
	if (xs == nil) {
		return []any{reverse(acc), stubs}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			return xaBeX64LcU2RwPfx(alTail(xs), first, iv, lim2, step, rAdj, tag, bi, acc, stubs)
		} else if (alTruthy(first) && (step > 0)) {
			d1 := alWrap((xaIdxDisp(ins) + alWrap((4 * step))))
			i1 := []any{op, nth(1, ins), nth(2, ins), nth(3, ins), d1}
			return xaBeX64LcU2RwPfx(alTail(xs), nil, iv, lim2, step, rAdj, tag, bi, alCons(i1, acc), stubs)
		} else if ((op == 5) || (op == 6)) {
			bl := alCat(tag, alStr(bi))
			br := func() any { if (step > 0) { return []any{[]any{0, bl}, []any{11, lim2, rAdj}, []any{11, iv, step}, []any{7, nth(2, ins)}} }; return []any{[]any{0, bl}, []any{11, lim2, rAdj}, []any{7, nth(2, ins)}} }()
			return xaBeX64LcU2RwPfx(
				alTail(xs),
				nil,
				iv,
				lim2,
				step,
				rAdj,
				tag,
				alWrap((bi + 1)),
				alCons([]any{5, nth(1, ins), bl}, acc),
				xaRevPrepend(br, stubs),
			)
		} else {
			return xaBeX64LcU2RwPfx(alTail(xs), nil, iv, lim2, step, rAdj, tag, bi, alCons(ins, acc), stubs)
		}
	}
}

// Build lanes `step .. n-1` of the `n`-way unrolled zero-copy fast loop using module-unique prefix `lp`.
// local
func xaBeX64LcU4Lanes(step int64, n int64, pfx any, iv int64, lim2 int64, k1 int64, k2 int64, lm any, sm any, ldIns any, stIns any, shRi any, shRw any, lp string, bacc any, stubs any) any {
	if (step >= n) {
		return []any{bacc, stubs}
	} else {
		rAdj := alWrap((n - 1))
		ss := alStr(step)
		rv := nth(1, lm)
		ri := nth(3, lm)
		lim := nth(4, lm)
		lt1 := nth(7, lm)
		rw := nth(0, sm)
		lt2 := nth(1, sm)
		ml := alCat(lp, "um", ss)
		gl := alCat(lp, "ug", ss)
		mtl := alCat(lp, "umt", ss)
		tl := alCat(lp, "ut", ss)
		rp := xaBeX64LcU2RwPfx(pfx, true, iv, lim2, step, rAdj, alCat(lp, "ub", ss, "_"), 0, nil, stubs)
		rIv := func() any { if (step > 0) { return []any{[]any{11, iv, step}} }; return nil }()
		ms := xaAppendFast(
			[]any{[]any{0, ml}, []any{22, ri, lim}, []any{5, "ae", mtl}},
			xaAppendFast(
				shRi,
				xaAppendFast(
					[]any{ldIns, []any{7, gl}, []any{0, mtl}, []any{11, lim2, rAdj}},
					xaAppendFast(
						rIv,
						xaAppendFast(
							[]any{[]any{7, lt1}, []any{0, tl}, []any{56, rv, k2}, []any{11, lim2, rAdj}},
							xaAppendFast(rIv, []any{[]any{7, lt2}}),
						),
					),
				),
			),
		)
		bdy := xaAppendFast(
			nth(0, rp),
			xaAppendFast(
				[]any{
					[]any{22, ri, k1},
					[]any{5, "ne", ml},
					[]any{0, gl},
					[]any{22, rw, lim},
					[]any{5, "ae", tl},
					[]any{1, k1, rw},
				},
				xaAppendFast(shRw, []any{stIns}),
			),
		)
		return xaBeX64LcU4Lanes(
			alWrap((step + 1)),
			n,
			pfx,
			iv,
			lim2,
			k1,
			k2,
			lm,
			sm,
			ldIns,
			stIns,
			shRi,
			shRw,
			lp,
			xaRevPrepend(bdy, bacc),
			xaRevPrepend(ms, nth(1, rp)),
		)
	}
}

// Build 4x unrolled zero-copy fast loop `<lp>u2` (entered from scalar `hot-seq` after `(11 iv 1) (22 iv lim2) (5 "l" <lp>u2_ent)`
// so `k1`/`k2` are already warm; checks `(11 lim2 -3) (5 "o" <lp>u2_fin)` for zero signed underflow on all 2^64 `lim2`).
// local
func xaBeX64LcU2Build(pfx any, hdr any, k1 int64, k2 int64, lm any, sm any, lp string, ltM any, noMvRetP any, lvCtx any, stubs any) any {
	lop := nth(0, lm)
	rv := nth(1, lm)
	a := nth(2, lm)
	ri := nth(3, lm)
	lim := nth(4, lm)
	shk := nth(5, lm)
	disp := nth(6, lm)
	lt1 := nth(7, lm)
	rw := nth(0, sm)
	lt2 := nth(1, sm)
	bt0 := nth(2, sm)
	afterBe := nth(3, sm)
	lgot0 := nth(4, sm)
	b0 := nth(0, bt0)
	b1 := nth(1, bt0)
	b2 := nth(2, bt0)
	iv := nth(1, b0)
	lim2 := nth(2, b1)
	exL := func() any { if (pairp(afterBe) && ((alHead(alHead(afterBe)) == 7) || (alHead(alHead(afterBe)) == 8))) { return nth(1, alHead(afterBe)) }; return nil }()
	p0 := func() any { if pairp(pfx) { return alHead(pfx) }; return nil }()
	p0Op := func() any { if (p0 == nil) { return -1 }; return alHead(p0) }()
	p0D := func() any { if ((p0Op == 42) || (p0Op == 120)) { return xaIdxDisp(p0) }; return 2147483647 }()
	forb := (alWrap(alShl(1, a)) | (alWrap(alShl(1, lim)) | (alWrap(alShl(1, ri)) | (alWrap(alShl(1, rw)) | (alWrap(alShl(1, rv)) | (alWrap(alShl(1, k1)) | alWrap(alShl(1, k2))))))))
	mIl := (alWrap(alShl(1, iv)) | alWrap(alShl(1, lim2)))
	if (!((lop == 42) &&
		(lgot0 == nil) &&
		(!(exL == nil)) &&
		alTruthy(xaBeX64PeepLocalLblP(exL)) &&
		(nth(2, b0) == 1) &&
		(nth(1, b1) == iv) &&
		(!(iv == lim2)) &&
		alEqual(nth(1, b2), "l") &&
		(!(iv == 4)) &&
		(!(iv == 5)) &&
		(!(lim2 == 4)) &&
		(!(lim2 == 5)) &&
		((forb & mIl) == 0) &&
		alTruthy(xaBeX64PpSldDeadP(rv, afterBe, ltM, noMvRetP, lvCtx)) &&
		((p0Op == 42) || (p0Op == 120)) &&
		(nth(3, p0) == iv) &&
		(!(nth(1, p0) == iv)) &&
		(!(nth(2, p0) == iv)) &&
		(!(nth(1, p0) == lim2)) &&
		(!(nth(2, p0) == lim2)) &&
		numberp(p0D) &&
		(p0D <= 2147483635) &&
		alTruthy(xaBeX64LcU2PfxOkP(alTail(pfx), mIl, ltM)) &&
		alTruthy(xaBeX64PpR2FlagsDeadLtP(alGet(ltM, lt1), ltM, 16)) &&
		alTruthy(xaBeX64PpR2FlagsDeadLtP(alGet(ltM, lt2), ltM, 16)))) {
		return nil
	} else {
		ldIns := func() any { if (disp == 0) { return []any{42, k2, a, ri} }; return []any{42, k2, a, ri, disp} }()
		stIns := func() any { if (disp == 0) { return []any{43, a, rw, k2} }; return []any{43, a, rw, k2, disp} }()
		shRi := func() any { if (shk > 0) { return []any{[]any{34, ri, shk}} }; return nil }()
		shRw := func() any { if (shk > 0) { return []any{[]any{34, rw, shk}} }; return nil }()
		u2Ent := alCat(lp, "u2_ent")
		u2Lbl := alCat(lp, "u2")
		u2Fin := alCat(lp, "u2_fin")
		ls := xaBeX64LcU4Lanes(0, 4, pfx, iv, lim2, k1, k2, lm, sm, ldIns, stIns, shRi, shRw, lp, nil, stubs)
		pre := []any{
			[]any{0, u2Ent},
			[]any{11, lim2, -3},
			[]any{5, "o", u2Fin},
			[]any{22, iv, lim2},
			[]any{5, "ge", u2Fin},
			[]any{267},
			[]any{0, u2Lbl},
		}
		post := []any{
			[]any{11, iv, 4},
			[]any{22, iv, lim2},
			[]any{5, "l", u2Lbl},
			[]any{0, u2Fin},
			[]any{11, lim2, 3},
			[]any{22, iv, lim2},
			[]any{5, "ge", exL},
			[]any{7, hdr},
		}
		seq := xaAppendFast(pre, xaAppendFast(reverse(nth(0, ls)), post))
		return xaRevPrepend(seq, nth(1, ls))
	}
}

// Collect `pfx` side-exit targets occurring BEFORE `pfx` unconditionally writes `rv` (any exit after `pfx`
// overwrites `rv` observes `pfx`'s fresh value, never the previous iteration's loaded `A[ri]`).
// local
func xaBeX64LcZcPfxExits(xs any, rv int64, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rwd := xaBeX64LcRwDef(ins)
		if ((op == 5) || (op == 6)) {
			return xaBeX64LcZcPfxExits(alTail(xs), rv, alCons(nth(2, ins), acc))
		} else if ((!(rwd == nil)) && (!((alTail(rwd) & alWrap(alShl(1, rv))) == 0))) {
			return acc
		} else {
			return xaBeX64LcZcPfxExits(alTail(xs), rv, acc)
		}
	}
}

// True when zero-copy `k2` mode is sound: `rv` is dead at `hdr-tail`, `after-be`, `lt1`, and every `pfx` side-exit
// reached before `pfx` overwrites `rv`, and `rv` is neither the loop counter `iv` nor the loop bound `lim2`.
// local
func xaBeX64LcZcOkP(rv int64, pfx any, hdrTail any, afterBe any, lt1 any, bt0 any, ltM any, noMvRetP any, lvCtx any) bool {
	b0 := nth(0, bt0)
	b1 := nth(1, bt0)
	ex := alCons(lt1, xaBeX64LcZcPfxExits(pfx, rv, nil))
	return ((!(rv == nth(1, b0))) &&
		(!(rv == nth(1, b1))) &&
		(!(rv == nth(2, b1))) &&
		alTruthy(xaBeX64PpSldDeadP(rv, hdrTail, ltM, noMvRetP, lvCtx)) &&
		alTruthy(xaBeX64PpSldDeadP(rv, afterBe, ltM, noMvRetP, lvCtx)) &&
		alTruthy(xaBeX64LcDeadExitsP(rv, ex, ltM, noMvRetP, lvCtx)))
}

// Emit rewritten scalar forwarding body (and optional 4x unrolled fast loop) for `xa-be-x64-pp-lc-stlf`.
// Any referenced `(0 L2)` is routed to a cold stub that resets `k1 = sentinel` and stores `rv` directly (never poisoning `k1`/`k2`).
// local
func xaBeX64LcRwBody(xs any, hdr any, k1 int64, k2 int64, lm any, sm any, pfx any, hdrTail any, pfxExits any, lp string, missL any, gotL any, stL any, t2L any, ltM any, noMvRetP any, lvCtx any, acc any, stubs any) any {
	lop := nth(0, lm)
	rv := nth(1, lm)
	a := nth(2, lm)
	ri := nth(3, lm)
	lim := nth(4, lm)
	shk := nth(5, lm)
	disp := nth(6, lm)
	lt1 := nth(7, lm)
	l1 := nth(8, lm)
	rw := nth(0, sm)
	lt2 := nth(1, sm)
	bt0 := nth(2, sm)
	afterBe := nth(3, sm)
	lgot0 := nth(4, sm)
	l2 := nth(5, sm)
	gl := func() any { if (lgot0 == nil) { return gotL }; return lgot0 }()
	b20 := nth(2, bt0)
	zcP := alAnd(
		(lop == 42),
		func() any {
			return alAnd(
				(lgot0 == nil),
				func() any {
					return xaBeX64LcZcOkP(rv, pfx, hdrTail, afterBe, lt1, bt0, ltM, noMvRetP, lvCtx)
				},
			)
		},
	)
	u2St := func() any { if alTruthy(zcP) { return xaBeX64LcU2Build(pfx, hdr, k1, k2, lm, sm, lp, ltM, noMvRetP, lvCtx, stubs) }; return nil }()
	beTgt := func() any { if (u2St == nil) { return nth(2, b20) }; return alCat(lp, "u2_ent") }()
	bt := []any{nth(0, bt0), nth(1, bt0), []any{5, nth(1, b20), beTgt}}
	ldDst := func() any { if alTruthy(zcP) { return k2 }; return rv }()
	stSrc := func() any { if alTruthy(zcP) { return k2 }; return rv }()
	ldIns := func() any { if (disp == 0) { return []any{lop, ldDst, a, ri} }; return []any{lop, ldDst, a, ri, disp} }()
	stIns := func() any { if (disp == 0) { return []any{43, a, rw, stSrc} }; return []any{43, a, rw, stSrc, disp} }()
	stRv := func() any { if (disp == 0) { return []any{43, a, rw, rv} }; return []any{43, a, rw, rv, disp} }()
	hitMv := func() any { if (lop == 42) { return []any{56, rv, k2} }; return []any{145, 32, rv, k2} }()
	missBlk := xaAppendFast(
		[]any{[]any{0, missL}, []any{22, ri, lim}, []any{5, "ae", lt1}},
		xaAppendFast(
			func() any { if (l1 == nil) { return nil }; return []any{[]any{0, l1}} }(),
			xaAppendFast(
				func() any { if (shk > 0) { return []any{[]any{34, ri, shk}} }; return nil }(),
				[]any{ldIns, []any{7, gl}},
			),
		),
	)
	l2Stub := func() any {
		if (l2 == nil) {
			return nil
		} else {
			exL := nth(1, alHead(afterBe))
			return xaAppendFast(
				[]any{[]any{0, l2}, []any{4, k1, 4611686018427387904}},
				xaAppendFast(
					func() any { if (shk > 0) { return []any{[]any{34, rw, shk}} }; return nil }(),
					[]any{stRv, nth(0, bt0), nth(1, bt0), []any{5, nth(1, b20), hdr}, []any{7, exL}},
				),
			)
		}
	}()
	zcStubs := xaAppendFast(
		func() any { if (!alTruthy(zcP)) { return nil }; return []any{[]any{0, t2L}, []any{56, rv, k2}, []any{7, lt2}} }(),
		l2Stub,
	)
	stubs1 := func() any { if (u2St == nil) { return stubs }; return u2St }()
	hotSeq := func() any {
		if alTruthy(zcP) {
			return xaAppendFast(
				[]any{
					[]any{22, ri, k1},
					[]any{5, "ne", missL},
					[]any{0, gl},
					[]any{22, rw, lim},
					[]any{5, "ae", t2L},
					[]any{0, stL},
					[]any{1, k1, rw},
				},
				xaAppendFast(
					func() any { if (shk > 0) { return []any{[]any{34, rw, shk}} }; return nil }(),
					alCons(stIns, bt),
				),
			)
		} else {
			return xaAppendFast(
				[]any{
					[]any{22, ri, k1},
					[]any{5, "ne", missL},
					hitMv,
					[]any{0, gl},
					[]any{22, rw, lim},
					[]any{5, "ae", lt2},
					[]any{1, k1, rw},
					[]any{56, k2, rv},
				},
				xaAppendFast(
					func() any { if (shk > 0) { return []any{[]any{34, rw, shk}} }; return nil }(),
					alCons(stIns, bt),
				),
			)
		}
	}()
	return []any{afterBe, xaRevPrepend(hotSeq, acc), xaRevPrepend(zcStubs, xaRevPrepend(missBlk, stubs1))}
}

// Rewrite function IR with sentinel initialization on every entry/back-edge to `hdr` and forwarded loop body.
// local
func xaBeX64LcRwFn(xs any, hdr any, k1 int64, k2 int64, lm any, sm any, pfx any, hdrTail any, pfxExits any, lp string, inHdr bool, done bool, prevOp int64, sid int64, ltM any, noMvRetP any, lvCtx any, acc any, stubs any) any {
	if (xs == nil) {
		return xaRevPrepend(acc, reverse(stubs))
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		sent := 4611686018427387904
		if (alTruthy(inHdr) && (!alTruthy(done)) && alEqual(xaBeX64LcMatchLd(xs), lm)) {
			ml := alCat(lp, "m_", alStr(sid))
			gl := alCat(lp, "g_", alStr(sid))
			sl := alCat(lp, "s_", alStr(sid))
			tl := alCat(lp, "t_", alStr(sid))
			rb := xaBeX64LcRwBody(
				xs,
				hdr,
				k1,
				k2,
				lm,
				sm,
				pfx,
				hdrTail,
				pfxExits,
				lp,
				ml,
				gl,
				sl,
				tl,
				ltM,
				noMvRetP,
				lvCtx,
				acc,
				stubs,
			)
			return xaBeX64LcRwFn(
				nth(0, rb),
				hdr,
				k1,
				k2,
				lm,
				sm,
				pfx,
				hdrTail,
				pfxExits,
				lp,
				nil,
				true,
				5,
				alWrap((sid + 1)),
				ltM,
				noMvRetP,
				lvCtx,
				nth(1, rb),
				nth(2, rb),
			)
		} else if ((op == 0) && alEqual(nth(1, ins), hdr)) {
			hasAln := (((prevOp == 51) || (prevOp == 191) || (prevOp == 267)) && pairp(acc))
			fallP := (!((prevOp == 7) ||
				(prevOp == 8) ||
				(prevOp == 21) ||
				(prevOp == 60) ||
				(alTruthy(hasAln) &&
					pairp(alTail(acc)) &&
					alTruthy(func() any {
						pp := alHead(alHead(alTail(acc)))
						return ((pp == 7) || (pp == 8) || (pp == 21) || (pp == 60))
					}()))))
			acc1 := func() any {
				if (!alTruthy(fallP)) {
					return alCons(ins, acc)
				} else if alTruthy(hasAln) {
					return alCons(ins, alCons(alHead(acc), alCons([]any{4, k1, sent}, alTail(acc))))
				} else {
					return alCons(ins, alCons([]any{4, k1, sent}, acc))
				}
			}()
			return xaBeX64LcRwFn(
				r1,
				hdr,
				k1,
				k2,
				lm,
				sm,
				pfx,
				hdrTail,
				pfxExits,
				lp,
				(!alTruthy(done)),
				done,
				0,
				sid,
				ltM,
				noMvRetP,
				lvCtx,
				acc1,
				stubs,
			)
		} else if (((op == 7) || (op == 8)) && alEqual(nth(1, ins), hdr)) {
			return xaBeX64LcRwFn(
				r1,
				hdr,
				k1,
				k2,
				lm,
				sm,
				pfx,
				hdrTail,
				pfxExits,
				lp,
				nil,
				done,
				7,
				sid,
				ltM,
				noMvRetP,
				lvCtx,
				alCons([]any{7, hdr}, alCons([]any{4, k1, sent}, acc)),
				stubs,
			)
		} else if (((op == 5) || (op == 6)) && alEqual(nth(2, ins), hdr)) {
			if alTruthy(xaBeX64PpSldDeadP(k1, r1, ltM, noMvRetP, lvCtx)) {
				p0 := func() any { if pairp(acc) { return alHead(acc) }; return nil }()
				po := func() any { if (p0 == nil) { return -1 }; return alHead(p0) }()
				fuseP := ((((po == 22) || (po == 28)) && (!(nth(1, p0) == k1)) && (!(nth(2, p0) == k1))) ||
					((po == 10) && (!(nth(1, p0) == k1))))
				acc1 := func() any { if alTruthy(fuseP) { return alCons([]any{5, nth(1, ins), hdr}, alCons(p0, alCons([]any{4, k1, sent}, alTail(acc)))) }; return alCons([]any{5, nth(1, ins), hdr}, alCons([]any{4, k1, sent}, acc)) }()
				return xaBeX64LcRwFn(
					r1,
					hdr,
					k1,
					k2,
					lm,
					sm,
					pfx,
					hdrTail,
					pfxExits,
					lp,
					inHdr,
					done,
					5,
					sid,
					ltM,
					noMvRetP,
					lvCtx,
					acc1,
					stubs,
				)
			} else {
				rl := alCat(lp, "r_", alStr(sid))
				return xaBeX64LcRwFn(
					r1,
					hdr,
					k1,
					k2,
					lm,
					sm,
					pfx,
					hdrTail,
					pfxExits,
					lp,
					inHdr,
					done,
					5,
					alWrap((sid + 1)),
					ltM,
					noMvRetP,
					lvCtx,
					alCons([]any{5, nth(1, ins), rl}, acc),
					alCons([]any{7, hdr}, alCons([]any{4, k1, sent}, alCons([]any{0, rl}, stubs))),
				)
			}
		} else if (op == 6) {
			return xaBeX64LcRwFn(
				r1,
				hdr,
				k1,
				k2,
				lm,
				sm,
				pfx,
				hdrTail,
				pfxExits,
				lp,
				inHdr,
				done,
				5,
				sid,
				ltM,
				noMvRetP,
				lvCtx,
				alCons([]any{5, nth(1, ins), nth(2, ins)}, acc),
				stubs,
			)
		} else if (op == 8) {
			return xaBeX64LcRwFn(
				r1,
				hdr,
				k1,
				k2,
				lm,
				sm,
				pfx,
				hdrTail,
				pfxExits,
				lp,
				nil,
				done,
				7,
				sid,
				ltM,
				noMvRetP,
				lvCtx,
				alCons([]any{7, nth(1, ins)}, acc),
				stubs,
			)
		} else {
			return xaBeX64LcRwFn(
				r1,
				hdr,
				k1,
				k2,
				lm,
				sm,
				pfx,
				hdrTail,
				pfxExits,
				lp,
				inHdr,
				done,
				op,
				sid,
				ltM,
				noMvRetP,
				lvCtx,
				alCons(ins, acc),
				stubs,
			)
		}
	}
}

// True when any key in `ks` starts with prefix `pfx`.
// local
func xaBeX64LcPfxUsedP(ks any, pfx string) bool {
	if (ks == nil) {
		return nil
	} else if (stringp(alHead(ks)) &&
		(alLen(alHead(ks)) >= alLen(pfx)) &&
		alTruthy(stringEqAt(alHead(ks), 0, pfx))) {
		return true
	} else {
		return xaBeX64LcPfxUsedP(alTail(ks), pfx)
	}
}

// Pick a module-unique bijective label prefix `.Llc_<len>_<fn>_<k>_` colliding with no label in `lt-m` or `ref-m`.
// local
func xaBeX64LcFreshPfx(tag string, ltM any, refM any, k int64) string {
	cand := alCat(".Llc_", tag, "_", alStr(k), "_")
	if (alTruthy(xaBeX64LcPfxUsedP(mapKeys(ltM), cand)) ||
		alTruthy(xaBeX64LcPfxUsedP(mapKeys(refM), cand))) {
		return xaBeX64LcFreshPfx(tag, ltM, refM, alWrap((k + 1)))
	} else {
		return cand
	}
}

// Fast O(N) pre-check: true only when `ir` contains both an indexed 32-bit load (`42`/`120`) and store (`43`).
// local
func xaBeX64LcHasLdstP(xs any, hasLd bool, hasSt bool) bool {
	if (alTruthy(hasLd) && alTruthy(hasSt)) {
		return true
	} else if (xs == nil) {
		return nil
	} else {
		op := alHead(alHead(xs))
		return xaBeX64LcHasLdstP(
			alTail(xs),
			alOr(hasLd, func() any { return ((op == 42) || (op == 120)) }),
			alOr(hasSt, func() any { return (op == 43) }),
		)
	}
}

// Fast O(N) pattern pre-check: true only when some back-edge header matches `lc-scan-path` (skips `lv-solve` on 99% of fns).
// local
func xaBeX64LcAnyPatP(xs any, bm any, refM any) bool {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if ((alHead(ins) == 0) &&
			alHas(bm, nth(1, ins)) &&
			(!(xaBeX64LcScanPath(r1, nth(1, ins), 24, refM, nil, 0, nil) == nil))) {
			return true
		} else {
			return xaBeX64LcAnyPatP(r1, bm, refM)
		}
	}
}

// Public entry for R25-5: loop-carried STLF register forwarding + zero-copy 4x fast-loop unroller.
func xaBeX64PpLcStlf(ir any, noMvRetP any, lvCtx any) any {
	if ((!(alTruthy(xaBeX64LcHasLdstP(ir, nil, nil)))) ||
		alTruthy(xaBeX64PpHasIndirectLblP(ir)) ||
		(!(alTruthy(xaBeX64PpSldLastNftP(ir, nil)))) ||
		alTruthy(xaBeX64PpCsfFrameSplitP(alTail(ir), nil))) {
		return ir
	} else {
		bm := xaBeX64PpAblScan(ir, 0, map[any]any{}, map[any]any{})
		if (alLen(bm) == 0) {
			return ir
		} else {
			refM := xaBeX64CollectRefLbls(ir, map[any]any{})
			if (!(alTruthy(xaBeX64LcAnyPatP(ir, bm, refM)))) {
				return ir
			} else {
				ltM := xaBeX64PpDm120LblMap(ir, map[any]any{})
				ctx := xaBeX64PpSldLvCtx(ir, noMvRetP, lvCtx)
				if (ctx == nil) {
					return ir
				} else {
					cands := xaAppendFast([]any{11, 10, 9, 8, 6, 2, 1, 0}, xaBeX64LcProSaved(ir, 20, nil))
					hit := xaBeX64LcFind(ir, bm, cands, ltM, refM, noMvRetP, ctx)
					if (hit == nil) {
						return ir
					} else {
						lp := xaBeX64LcFreshPfx(xaBeX64PpFnTag(ir), ltM, refM, 0)
						return xaBeX64LcRwFn(
							ir,
							nth(0, hit),
							nth(1, hit),
							nth(2, hit),
							nth(3, hit),
							nth(4, hit),
							nth(5, hit),
							nth(6, hit),
							nth(7, hit),
							lp,
							nil,
							nil,
							-1,
							0,
							ltM,
							noMvRetP,
							ctx,
							nil,
							nil,
						)
					}
				}
			}
		}
	}
}

