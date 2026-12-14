// [Alien pure view (go) | 49 fns, 0 structs | 0 effectful]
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

// Selftest helper: check whether an AArch64 IR list contains an instruction matching an exact tuple.
func xaBeA64IrHasExactOpP(ir any, pat any) any {
	if (ir == nil) {
		return nil
	} else if alEqual(alHead(ir), pat) {
		return true
	} else {
		return xaBeA64IrHasExactOpP(alTail(ir), pat)
	}
}

// Selftest helper: count occurrences of a given mnemonic in an AArch64 IR list.
func xaBeA64IrCountOpLoop(ir any, op any, acc any) any {
	if (ir == nil) {
		return acc
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), op)) {
		return xaBeA64IrCountOpLoop(alTail(ir), op, alWrap((acc + 1)))
	} else {
		return xaBeA64IrCountOpLoop(alTail(ir), op, acc)
	}
}

// Concatenate a module's per-function IR lists.
func xaBeA64NeonCatIrs(irs any, acc any) any {
	if (irs == nil) {
		return acc
	} else {
		return xaBeA64NeonCatIrs(alTail(irs), xaAppendFast(acc, alHead(irs)))
	}
}

// Emit an AArch64 C-ABI entry trampoline using target-default LSE (Darwin/iOS-sim on, else LL/SC).
func xaBeA64EmitCTrampCore(cSym any, alienFn any, params any, retTy any, libP any, tgtDesc any) any {
	lseP := ((!(tgtDesc == nil)) &&
		(alEqual(xaTgtOs(tgtDesc), "darwin") || alEqual(xaTgtOs(tgtDesc), "ios-sim")))
	return xaBeA64EmitCTrampCoreLse(cSym, alienFn, params, retTy, libP, tgtDesc, lseP)
}

// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR label, LSE toggle, and outlining toggle.
func xaBeA64EmitExportCTrampLblOptsLseOut(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any, libP any, lseP any, outP any) any {
	cSym := xaFfiExpCSym(exportDecl)
	alienFn := func() any { if stringp(alienFnLbl) { return alienFnLbl }; return alStr(xaFfiExpAlienFn(exportDecl)) }()
	params := xaFfiExpParams(exportDecl)
	retTy := xaFfiExpRet(exportDecl)
	onErr := xaFfiExpOnError(exportDecl)
	return xaBeA64EmitCTrampCoreLseErrOpt(cSym, alienFn, params, retTy, libP, tgtDesc, lseP, onErr, outP)
}

// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR function label, and LSE toggle.
func xaBeA64EmitExportCTrampLblOptsLse(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any, libP any, lseP any) any {
	return xaBeA64EmitExportCTrampLblOptsLseOut(exportDecl, libPfx, tgtDesc, alienFnLbl, libP, lseP, nil)
}

// Emit an AArch64 C-ABI export trampoline with explicit lib-p mode and resolved AIR function label.
func xaBeA64EmitExportCTrampLblOpts(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any, libP any) any {
	lseP := ((!(tgtDesc == nil)) &&
		(alEqual(xaTgtOs(tgtDesc), "darwin") || alEqual(xaTgtOs(tgtDesc), "ios-sim")))
	return xaBeA64EmitExportCTrampLblOptsLse(exportDecl, libPfx, tgtDesc, alienFnLbl, libP, lseP)
}

// Emit an AArch64 C-ABI export trampoline targeting resolved AIR label alien-fn-lbl (defaults to --lib mode).
func xaBeA64EmitExportCTrampLbl(exportDecl any, libPfx any, tgtDesc any, alienFnLbl any) any {
	return xaBeA64EmitExportCTrampLblOpts(exportDecl, libPfx, tgtDesc, alienFnLbl, true)
}

// Tail-recursively emit AArch64 internal-linkage C-ABI trampolines for static ffi-callback descriptors.
func xaBeA64EmitCallbackTrampsLoop(cbs any, libP any, tgtDesc any, fnLblMap any, lseP any, acc any) any {
	if (cbs == nil) {
		return reverse(acc)
	} else {
		cb := alHead(cbs)
		cbLbl := nth(0, cb)
		afn := nth(1, cb)
		params := nth(2, cb)
		retTy := nth(3, cb)
		k := stringDowncase(alStr(afn))
		hit := func() any { if (fnLblMap == nil) { return nil }; return xaSbGet(k, fnLblMap) }()
		flbl := func() any { if (hit == nil) { return xaBeA64FnLbl(k, fnLblMap) }; return alHead(alTail(hit)) }()
		tir := xaBeA64EmitCTrampCoreLse(cbLbl, flbl, params, retTy, libP, tgtDesc, lseP)
		return xaBeA64EmitCallbackTrampsLoop(
			alTail(cbs),
			libP,
			tgtDesc,
			fnLblMap,
			lseP,
			xaRevPrepend(tir, acc),
		)
	}
}

// Emit AArch64 static internal-linkage C-ABI callback trampolines with explicit LSE toggle.
func xaBeA64EmitCallbackTrampsLse(cbs any, libP any, tgtDesc any, fnLblMap any, lseP any) any {
	return xaBeA64EmitCallbackTrampsLoop(cbs, libP, tgtDesc, fnLblMap, lseP, nil)
}

// Emit AArch64 static internal-linkage C-ABI callback trampolines for all ffi-callback descriptors.
func xaBeA64EmitCallbackTramps(cbs any, libP any, tgtDesc any, fnLblMap any) any {
	lseP := ((!(tgtDesc == nil)) &&
		(alEqual(xaTgtOs(tgtDesc), "darwin") || alEqual(xaTgtOs(tgtDesc), "ios-sim")))
	return xaBeA64EmitCallbackTrampsLoop(cbs, libP, tgtDesc, fnLblMap, lseP, nil)
}

// Emit an AArch64 C-ABI export trampoline using the export-decl's alien-fn name directly.
func xaBeA64EmitExportCTramp(exportDecl any, libPfx any, tgtDesc any) any {
	return xaBeA64EmitExportCTrampLbl(exportDecl, libPfx, tgtDesc, alStr(xaFfiExpAlienFn(exportDecl)))
}

// Emit the 5 core C-ABI library lifecycle wrapper symbols (plus 13 R2 ext-bytes wrappers when `eb-p`) plus rt_lib_run_init_on_tc.
func xaBeA64EmitLibLifecycleWrappersOpt(libPfx any, ebP any) any {
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	savedRegs := xaAppendFast([]any{alCons(29, 32), alCons(30, 40)}, xaBeA64TrampRegPairs(19, 28, 48, nil))
	frameSz := 128
	a0 := []any{[]any{alSym("lbl"), "rt_lib_run_init_on_tc"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, alWrap((0 - frameSz)), 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), savedRegs, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 28, 0}, __th_3)
		__th_5 := xaBeA64EmitLoadOffOnto(alSym("x"), 27, 28, 70016, 17, __th_4)
		__th_6 := xaBeA64EmitLoadOffOnto(alSym("x"), 26, 28, 70024, 17, __th_5)
		__th_7 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_7)
		__th_9 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_8)
		__th_10 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_9)
		__th_11 := xaBeA64EmitAddOffOnto(29, 31, 16, 17, __th_10)
		__th_12 := alCons([]any{alSym("str-x"), 31, 29, 0}, __th_11)
		__th_13 := alCons([]any{alSym("stur-x"), 31, 29, -8}, __th_12)
		__th_14 := xaBeA64EmitStoreOffOnto(alSym("x"), 29, 28, 344, 17, __th_13)
		__th_15 := alCons([]any{alSym("add-i"), 16, 31, 0}, __th_14)
		__th_16 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 352, 17, __th_15)
		__th_17 := alCons([]any{alSym("adr-lbl"), 16, ".Lrt_a64_init_catch"}, __th_16)
		__th_18 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 360, 17, __th_17)
		__th_19 := alCons([]any{alSym("movz"), 16, 3, 0}, __th_18)
		__th_20 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, 320, 17, __th_19)
		__th_21 := alCons([]any{alSym("bl"), "rt_lib_init_globals_on_tc"}, __th_20)
		__th_22 := xaBeA64EmitStoreOffOnto(alSym("x"), 27, 28, 70016, 17, __th_21)
		__th_23 := xaBeA64EmitStoreOffOnto(alSym("x"), 26, 28, 70024, 17, __th_22)
		__th_24 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_23)
		__th_25 := alCons([]any{alSym("b"), ".Lrt_a64_init_done"}, __th_24)
		__th_26 := alCons([]any{alSym("lbl"), ".Lrt_a64_init_catch"}, __th_25)
		__th_27 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_26)
		__th_28 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_27)
		__th_29 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_28)
		__th_30 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_29)
		__th_31 := xaBeA64EmitLoadOffOnto(alSym("x"), 29, 28, 344, 17, __th_30)
		__th_32 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, 352, 17, __th_31)
		__th_33 := alCons([]any{alSym("add-i"), 31, 16, 0}, __th_32)
		__th_34 := alCons([]any{alSym("bl"), "rt_ffi_set_last_err_val"}, __th_33)
		__th_35 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_34)
		__th_36 := alCons([]any{alSym("bl"), "rt_ffi_cleanup_unwind"}, __th_35)
		__th_37 := xaBeA64EmitStoreOffOnto(alSym("x"), 27, 28, 70016, 17, __th_36)
		__th_38 := xaBeA64EmitStoreOffOnto(alSym("x"), 26, 28, 70024, 17, __th_37)
		__th_39 := alCons([]any{alSym("movn"), 0, 0, 0}, __th_38)
		__th_40 := alCons([]any{alSym("lbl"), ".Lrt_a64_init_done"}, __th_39)
		__th_41 := xaBeA64TrampLoadRegs(alSym("x"), savedRegs, __th_40)
		__th_42 := xaBeA64EmitAddOffOnto(31, 31, frameSz, 17, __th_41)
		return alCons([]any{alSym("ret")}, __th_42)
	}()
	return xaAppendFast(
		[]any{
			[]any{alSym("lbl"), alCat(pfx, "alien_abi_version")},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), alCat(pfx, "alien_lib_init")},
			[]any{alSym("b"), "rt_lib_init"},
			[]any{alSym("lbl"), alCat(pfx, "alien_lib_thread_detach")},
			[]any{alSym("b"), "rt_lib_thread_detach"},
			[]any{alSym("lbl"), alCat(pfx, "alien_lib_shutdown")},
			[]any{alSym("b"), "rt_lib_shutdown"},
			[]any{alSym("lbl"), alCat(pfx, "alien_last_error")},
			[]any{alSym("b"), "rt_lib_last_error"},
		},
		xaAppendFast(
			func() any {
				if alTruthy(ebP) {
					return []any{
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_registry_init")},
						[]any{alSym("b"), "rt_lib_ext_bytes_registry_init"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_bind_registry")},
						[]any{alSym("b"), "rt_lib_ext_bytes_bind_registry"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_disable_host_reg")},
						[]any{alSym("b"), "rt_lib_ext_bytes_disable_host_reg"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_set_va_cap")},
						[]any{alSym("b"), "rt_lib_ext_bytes_set_va_cap"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_va_reserve")},
						[]any{alSym("b"), "rt_lib_ext_bytes_va_reserve"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_va_release")},
						[]any{alSym("b"), "rt_lib_ext_bytes_va_release"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_va_quarantine_raw")},
						[]any{alSym("b"), "rt_lib_ext_bytes_va_quarantine_raw"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_register")},
						[]any{alSym("b"), "rt_lib_ext_bytes_register"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_pin")},
						[]any{alSym("b"), "rt_lib_ext_bytes_pin"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_unpin")},
						[]any{alSym("b"), "rt_lib_ext_bytes_unpin"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_revoke")},
						[]any{alSym("b"), "rt_lib_ext_bytes_revoke"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_force_revoke_tag")},
						[]any{alSym("b"), "rt_lib_ext_bytes_force_revoke_tag"},
						[]any{alSym("lbl"), alCat(pfx, "alien_ext_bytes_force_revoke_thread")},
						[]any{alSym("b"), "rt_lib_ext_bytes_force_revoke_thread"},
					}
				} else {
					return nil
				}
			}(),
			reverse(a1),
		),
	)
}

// Compatibility wrapper emitting all 18 AArch64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
func xaBeA64EmitLibLifecycleWrappers(libPfx any) any {
	return xaBeA64EmitLibLifecycleWrappersOpt(libPfx, true)
}

// Emit the C-ABI `rt_thr_pthread_start(desc)` start routine for Linux --lib/.o runtime threads created with
// pthread_create: desc is the {entry, arg, tc, 0} block from rt_pal_spawn_thread. Saves x19..x30 and d8..d15, installs
// x28 = tc (TPIDR_EL0 stays glibc's thread pointer), loads hp/hl, defaults the stack guard, scrubs the root registers,
// runs entry(arg) with x29 = 0, restores, and returns NULL so the thread exits through glibc and stays joinable.
func xaBeA64EmitPthreadStartTramp() any {
	gprs := xaAppendFast([]any{alCons(29, 0), alCons(30, 8)}, xaBeA64TrampRegPairs(19, 28, 16, nil))
	fprs := xaBeA64TrampRegPairs(8, 15, 96, nil)
	a0 := []any{[]any{alSym("lbl"), "rt_thr_pthread_start"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, -176, 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), gprs, __th_2)
		__th_4 := xaBeA64TrampSaveRegs(alSym("d"), fprs, __th_3)
		__th_5 := alCons([]any{alSym("str-x"), 0, 31, 160}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-x"), 28, 0, 16}, __th_5)
		__th_7 := alCons([]any{alSym("str-x"), 28, 28, 0}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-x"), 27, 28, 16}, __th_7)
		__th_9 := alCons([]any{alSym("ldr-x"), 26, 28, 24}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-x"), 16, 28, 504}, __th_9)
		__th_11 := alCons([]any{alSym("cmp-i"), 16, 0}, __th_10)
		__th_12 := alCons([]any{alSym("bcond"), "ne", ".La_thr_start_sg_ok"}, __th_11)
		__th_13 := alCons([]any{alSym("sub-i12"), 16, 31, 64}, __th_12)
		__th_14 := alCons([]any{alSym("str-x"), 16, 28, 504}, __th_13)
		__th_15 := alCons([]any{alSym("lbl"), ".La_thr_start_sg_ok"}, __th_14)
		__th_16 := alCons([]any{alSym("ldr-x"), 9, 0, 0}, __th_15)
		__th_17 := alCons([]any{alSym("ldr-x"), 0, 0, 8}, __th_16)
		__th_18 := alCons([]any{alSym("movz"), 29, 0, 0}, __th_17)
		__th_19 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_18)
		__th_20 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_19)
		__th_21 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_20)
		__th_22 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_21)
		__th_23 := alCons([]any{alSym("blr"), 9}, __th_22)
		__th_24 := xaBeA64TrampLoadRegs(alSym("d"), fprs, __th_23)
		__th_25 := xaBeA64TrampLoadRegs(alSym("x"), gprs, __th_24)
		__th_26 := xaBeA64EmitAddOffOnto(31, 31, 176, 17, __th_25)
		__th_27 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_26)
		return alCons([]any{alSym("ret")}, __th_27)
	}()
	return reverse(a1)
}

// Emit the Darwin standalone C-ABI `_main(argc, argv)` entrypoint using public libSystem APIs (zero `svc`, x18 preserved).
func xaBeA64EmitDarwinMainSized(entryFnLbl any, tgtDesc any, nurseryBytes any) any {
	_chk := func() any { if ((!(tgtDesc == nil)) && alTruthy(xaTgtDarwinP(tgtDesc))) { return true }; return func() any { panic("xa-be-a64-emit-darwin-main requires aarch64-apple-darwin target") }() }()
	savedRegs := xaAppendFast([]any{alCons(29, 32), alCons(30, 40)}, xaBeA64TrampRegPairs(19, 28, 48, nil))
	frameSz := 128
	failLbl := ".Ldarwin_main_fail"
	doneLbl := ".Ldarwin_main_done"
	a0 := []any{[]any{alSym("lbl"), "main"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, alWrap((0 - frameSz)), 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), savedRegs, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 19, 0}, __th_3)
		return alCons([]any{alSym("mov-rr"), 20, 1}, __th_4)
	}()
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("bl"), "rt_pal_futex_table_init"}, __th_1)
		__th_3 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_2)
		return alCons([]any{alSym("bcond"), "lt", failLbl}, __th_3)
	}()
	a3 := func() any {
		__th_1 := a2
		__th_2 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_1)
		__th_3 := xaBeA64EmitImm64Onto(1, 131072, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 2, 3, 0}, __th_3)
		__th_5 := alCons([]any{alSym("movz"), 3, 4098, 0}, __th_4)
		__th_6 := alCons([]any{alSym("movn"), 4, 0, 0}, __th_5)
		__th_7 := alCons([]any{alSym("movz"), 5, 0, 0}, __th_6)
		__th_8 := alCons([]any{alSym("bl"), "mmap"}, __th_7)
		__th_9 := alCons([]any{alSym("cmn-i"), 0, 1}, __th_8)
		__th_10 := alCons([]any{alSym("bcond"), "eq", failLbl}, __th_9)
		__th_11 := alCons([]any{alSym("mov-rr"), 28, 0}, __th_10)
		return alCons([]any{alSym("str-x"), 28, 28, 0}, __th_11)
	}()
	a4 := func() any {
		__th_1 := a3
		__th_2 := alCons([]any{alSym("bl"), "pthread_self"}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 21, 0}, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 0, 21}, __th_3)
		__th_5 := alCons([]any{alSym("bl"), "pthread_get_stackaddr_np"}, __th_4)
		__th_6 := alCons([]any{alSym("mov-rr"), 22, 0}, __th_5)
		__th_7 := alCons([]any{alSym("mov-rr"), 0, 21}, __th_6)
		__th_8 := alCons([]any{alSym("bl"), "pthread_get_stacksize_np"}, __th_7)
		__th_9 := alCons([]any{alSym("sub-r"), 22, 22, 0}, __th_8)
		__th_10 := xaBeA64EmitAddOffOnto(22, 22, 65536, 17, __th_9)
		return xaBeA64EmitStoreOffOnto(alSym("x"), 22, 28, 504, 17, __th_10)
	}()
	a5 := func() any {
		__th_1 := a4
		__th_2 := alCons([]any{alSym("mov-rr"), 0, 19}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 1, 20}, __th_2)
		__th_4 := xaBeA64EmitImm64Onto(2, nurseryBytes, __th_3)
		__th_5 := alCons([]any{alSym("bl"), "rt_init_main_tc"}, __th_4)
		__th_6 := xaBeA64EmitLoadOffOnto(alSym("x"), 27, 28, 70016, 17, __th_5)
		__th_7 := xaBeA64EmitLoadOffOnto(alSym("x"), 26, 28, 70024, 17, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_7)
		__th_9 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_8)
		__th_10 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_9)
		__th_11 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_10)
		__th_12 := xaBeA64EmitAddOffOnto(29, 31, 16, 17, __th_11)
		__th_13 := alCons([]any{alSym("str-x"), 31, 29, 0}, __th_12)
		__th_14 := alCons([]any{alSym("stur-x"), 31, 29, -8}, __th_13)
		__th_15 := alCons([]any{alSym("bl"), "rt_sigaction_ign_pipe"}, __th_14)
		__th_16 := alCons([]any{alSym("bl"), "xa_init_program"}, __th_15)
		return alCons([]any{alSym("bl"), "rt_freeze_const_globals"}, __th_16)
	}()
	a5b := func() any { if (stringp(entryFnLbl) && (alLen(entryFnLbl) > 0)) { return alCons([]any{alSym("bl"), entryFnLbl}, a5) }; return alCons([]any{alSym("movz"), 0, 0, 0}, a5) }()
	a5c := func() any {
		__th_1 := a5b
		__th_2 := alCons([]any{alSym("tst-bm"), 0, 0, 2}, __th_1)
		__th_3 := alCons([]any{alSym("sbfm"), 16, 0, 3, 63}, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 17, 0, 0}, __th_3)
		__th_5 := alCons([]any{alSym("csel"), 0, 16, 17, "eq"}, __th_4)
		return alCons([]any{alSym("b"), doneLbl}, __th_5)
	}()
	a6 := func() any {
		__th_1 := a5c
		__th_2 := alCons([]any{alSym("lbl"), failLbl}, __th_1)
		__th_3 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_2)
		__th_4 := alCons([]any{alSym("lbl"), doneLbl}, __th_3)
		__th_5 := xaBeA64TrampLoadRegs(alSym("x"), savedRegs, __th_4)
		__th_6 := xaBeA64EmitAddOffOnto(31, 31, frameSz, 17, __th_5)
		return alCons([]any{alSym("ret")}, __th_6)
	}()
	return reverse(a6)
}

// Preserve the default nursery size for callers that emit a Darwin entrypoint directly.
func xaBeA64EmitDarwinMain(entryFnLbl any, tgtDesc any) any {
	return xaBeA64EmitDarwinMainSized(entryFnLbl, tgtDesc, 4194304)
}

// Emit C-ABI main(argc, argv) wrapper for aarch64-linux --out-obj standalone (non---lib) executables.
func xaBeA64EmitLinuxCMain(entryFnLbl any, nurseryBytes any) any {
	savedRegs := xaAppendFast([]any{alCons(29, 32), alCons(30, 40)}, xaBeA64TrampRegPairs(19, 28, 48, nil))
	frameSz := 128
	failLbl := ".La64_cmain_fail"
	doneLbl := ".La64_cmain_done"
	a0 := []any{[]any{alSym("lbl"), "main"}}
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaBeA64EmitAddOffOnto(31, 31, alWrap((0 - frameSz)), 17, __th_1)
		__th_3 := xaBeA64TrampSaveRegs(alSym("x"), savedRegs, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 19, 0}, __th_3)
		__th_5 := alCons([]any{alSym("mov-rr"), 20, 1}, __th_4)
		__th_6 := alCons([]any{alSym("mov-rr"), 0, 2}, __th_5)
		__th_7 := alCons([]any{alSym("bl"), "a64_detect_cpu_features"}, __th_6)
		__th_8 := xaBeA64EmitImm64Onto(0, 131072, __th_7)
		__th_9 := alCons([]any{alSym("bl"), "rt_pal_mmap_anon_raw"}, __th_8)
		__th_10 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_9)
		__th_11 := alCons([]any{alSym("bcond"), "le", failLbl}, __th_10)
		__th_12 := alCons([]any{alSym("mov-rr"), 28, 0}, __th_11)
		__th_13 := alCons([]any{alSym("str-x"), 28, 28, 0}, __th_12)
		__th_14 := alCons([]any{alSym("bl"), "rt_pal_stack_limit_raw"}, __th_13)
		__th_15 := xaBeA64EmitStoreOffOnto(alSym("x"), 0, 28, 504, 17, __th_14)
		__th_16 := alCons([]any{alSym("mov-rr"), 0, 19}, __th_15)
		__th_17 := alCons([]any{alSym("mov-rr"), 1, 20}, __th_16)
		__th_18 := xaBeA64EmitImm64Onto(2, nurseryBytes, __th_17)
		__th_19 := alCons([]any{alSym("bl"), "rt_init_main_tc"}, __th_18)
		__th_20 := xaBeA64EmitLoadOffOnto(alSym("x"), 27, 28, 70016, 17, __th_19)
		__th_21 := xaBeA64EmitLoadOffOnto(alSym("x"), 26, 28, 70024, 17, __th_20)
		__th_22 := alCons([]any{alSym("movz"), 19, 7, 0}, __th_21)
		__th_23 := alCons([]any{alSym("movz"), 20, 7, 0}, __th_22)
		__th_24 := alCons([]any{alSym("movz"), 21, 7, 0}, __th_23)
		__th_25 := alCons([]any{alSym("movz"), 22, 7, 0}, __th_24)
		__th_26 := xaBeA64EmitAddOffOnto(29, 31, 16, 17, __th_25)
		__th_27 := alCons([]any{alSym("str-x"), 31, 29, 0}, __th_26)
		__th_28 := alCons([]any{alSym("stur-x"), 31, 29, -8}, __th_27)
		__th_29 := alCons([]any{alSym("bl"), "xa_init_program"}, __th_28)
		return alCons([]any{alSym("bl"), "rt_freeze_const_globals"}, __th_29)
	}()
	a2 := func() any { if (stringp(entryFnLbl) && (alLen(entryFnLbl) > 0)) { return alCons([]any{alSym("bl"), entryFnLbl}, a1) }; return alCons([]any{alSym("movz"), 0, 0, 0}, a1) }()
	a3 := func() any {
		__th_1 := a2
		__th_2 := alCons([]any{alSym("tst-bm"), 0, 0, 2}, __th_1)
		__th_3 := alCons([]any{alSym("sbfm"), 16, 0, 3, 63}, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 17, 0, 0}, __th_3)
		__th_5 := alCons([]any{alSym("csel"), 0, 16, 17, "eq"}, __th_4)
		__th_6 := alCons([]any{alSym("b"), doneLbl}, __th_5)
		__th_7 := alCons([]any{alSym("lbl"), failLbl}, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_7)
		__th_9 := alCons([]any{alSym("lbl"), doneLbl}, __th_8)
		__th_10 := xaBeA64TrampLoadRegs(alSym("x"), savedRegs, __th_9)
		__th_11 := xaBeA64EmitAddOffOnto(31, 31, frameSz, 17, __th_10)
		return alCons([]any{alSym("ret")}, __th_11)
	}()
	return reverse(a3)
}

// Compile AIR-L functions on 8 `pmap-vec` workers when `nfuncs >= 32` (quote labels pre-registered), else sequentially.
func xaBeA64CompileModPar(funcs any, fnLblMap any, dataMap any, cmod0 any, fastRaP any, checkP any) any {
	nfuncs := xaListLen(funcs)
	cmod := func() any { if (nfuncs < 32) { return cmod0 }; return xaCmodPreregQuoteDm(dataMap, cmod0) }()
	if (nfuncs < 32) {
		return xaBeA64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, nil)
	} else {
		nworkers := 8
		q := alDiv(nfuncs, nworkers)
		r := alMod(nfuncs, nworkers)
		id0 := xaCmodXcmid(cmod)
		idStep := 10000000
		tasks := xaBeA64ParSplitTasks(
			funcs,
			0,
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
		)
		resVec := pmapVec(xaBeA64ParCompileChunk, tasks)
		newId := (id0 + ((nworkers + 1) * idStep))
		return xaBeA64ParMergeRes(
			resVec,
			0,
			nworkers,
			cmod,
			newId,
			nil,
			xaCmodXcmsyms(cmod),
			xaCmodXcmsymord(cmod),
			xaCmodXcmstrs(cmod),
			xaCmodXcmstrord(cmod),
			xaCmodXcmbigs(cmod),
			xaCmodXcmbigord(cmod),
			xaCmodXcmquos(cmod),
			xaCmodXcmdata(cmod),
		)
	}
}

// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk using optional module `sv-m`.
func xaBeA64CompileFnsPackedLoopSv(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, sst any, svM any) any {
	return xaBeA64CompileFnsPackedLoopNhr(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		checkP,
		target,
		sst,
		svM,
		nil,
	)
}

// `xa-be-a64-compile-fns-packed-loop-sv` threading no-heap-regs facts `nhr` (see `xa-be-a64-nhr-resolve`).
func xaBeA64CompileFnsPackedLoopNhr(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, sst any, svM any, nhr any) any {
	if (funcs == nil) {
		return xaAirOk([]any{xaBeA64StreamFinishChunk(sst), cmod})
	} else {
		res := xaBeA64CompileFnWithTgtSvNhr(
			alHead(funcs),
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			target,
			svM,
			nhr,
		)
		if alTruthy(xaAirErrP(res)) {
			return res
		} else {
			payload := alTail(res)
			cmod1 := nth(1, payload)
			fnIr := xaBeA64QsGuardFnIr(nth(0, payload), cmod1, cmod)
			sst1 := xaBeA64StreamAddFnIr(fnIr, 0, sst)
			return xaBeA64CompileFnsPackedLoopNhr(
				alTail(funcs),
				fnLblMap,
				dataMap,
				cmod1,
				fastRaP,
				checkP,
				target,
				sst1,
				svM,
				nhr,
			)
		}
	}
}

// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk to bound peak memory.
func xaBeA64CompileFnsPackedLoop(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, target any, sst any) any {
	return xaBeA64CompileFnsPackedLoopSv(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, target, sst, nil)
}

// Worker entry point compiling and stream-assembling a chunk of functions into a packed code chunk.
func xaBeA64ParCompilePackedChunk(task any) any {
	baseId := nth(0, task)
	chunkFuncs := nth(1, task)
	cmod := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	fastRaP := nth(5, task)
	checkP := nth(6, task)
	svM := func() any { if (xaListLen(task) > 7) { return nth(7, task) }; return nil }()
	nhr := func() any { if (xaListLen(task) > 8) { return nth(8, task) }; return nil }()
	m0 := xaBeA64CmodChunkInit(cmod, baseId)
	return xaBeA64CompileFnsPackedLoopNhr(
		chunkFuncs,
		fnLblMap,
		dataMap,
		m0,
		fastRaP,
		checkP,
		xaAirRaTargetA64(),
		xaBeA64StreamNew(0, nil),
		svM,
		nhr,
	)
}

// Merge parallel-assembled packed code chunks and intern tables in deterministic worker order.
func xaBeA64ParMergePackedRes(resVec any, idx any, nchunks any, cmod any, newId any, chunksRev any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	if (idx >= nchunks) {
		return xaAirOk(
			[]any{
				reverse(chunksRev),
				xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data),
			},
		)
	} else {
		cr := alAt(resVec, idx)
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			pl := alTail(cr)
			ch := nth(0, pl)
			cm := nth(1, pl)
			csymord := xaCmodXcmsymord(cm)
			cstrord := xaCmodXcmstrord(cm)
			cbigord := xaCmodXcmbigord(cm)
			cquos := xaCmodXcmquos(cm)
			cdata := xaCmodXcmdata(cm)
			return xaBeA64ParMergePackedRes(
				resVec,
				alWrap((idx + 1)),
				nchunks,
				xaDwsMergeDbgCm(cmod, cm),
				newId,
				alCons(ch, chunksRev),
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

// Compile and stream-assemble a module into packed code chunks using 8 parallel workers for `nfuncs >= 32`.
func xaBeA64CompileModPackedPar(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any) any {
	return xaBeA64CompileModPackedParNhr(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, nil)
}

// `xa-be-a64-compile-mod-packed-par` with no-heap-regs facts `nhr` (nil for runtime modules, a module map for user code).
func xaBeA64CompileModPackedParNhr(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, checkP any, nhr any) any {
	nfuncs := xaListLen(funcs)
	svM := xaBeA64ComputeSvLbls(funcs, fnLblMap)
	if ((nfuncs < 32) || (!(xaCmodSandboxP(cmod) == nil))) {
		r := xaBeA64CompileFnsPackedLoopNhr(
			funcs,
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			checkP,
			xaAirRaTargetA64(),
			xaBeA64StreamNew(0, nil),
			svM,
			nhr,
		)
		if alTruthy(xaAirErrP(r)) {
			return r
		} else {
			return xaAirOk([]any{[]any{nth(0, alTail(r))}, nth(1, alTail(r))})
		}
	} else {
		nworkers := 8
		q := alDiv(nfuncs, nworkers)
		r := alMod(nfuncs, nworkers)
		id0 := xaCmodXcmid(cmod)
		idStep := 10000000
		tasks := xaBeA64ParTasksAddNhr(
			xaBeA64ParSplitTasksSv(
				funcs,
				0,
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
				nil,
			),
			0,
			nworkers,
			nhr,
		)
		resVec := pmapVec(xaBeA64ParCompilePackedChunk, tasks)
		newId := (id0 + ((nworkers + 1) * idStep))
		return xaBeA64ParMergePackedRes(
			resVec,
			0,
			nworkers,
			cmod,
			newId,
			nil,
			xaCmodXcmsyms(cmod),
			xaCmodXcmsymord(cmod),
			xaCmodXcmstrs(cmod),
			xaCmodXcmstrord(cmod),
			xaCmodXcmbigs(cmod),
			xaCmodXcmbigord(cmod),
			xaCmodXcmquos(cmod),
			xaCmodXcmdata(cmod),
		)
	}
}

// Analyze only the raw forms that can affect the single-value return summary. The lowered worker audit
// below makes this prediction safe even if a future Alien-S construct is not recognized here.
// local
func xaBeA64RtSvBody(xs any, next any, deps any, fnLblMap any) any {
	if (xs == nil) {
		if (next == nil) {
			return alCons(true, deps)
		} else {
			return xaBeA64RtSvBody(alHead(next), alTail(next), deps, fnLblMap)
		}
	} else if (!pairp(alHead(xs))) {
		return xaBeA64RtSvBody(alTail(xs), next, deps, fnLblMap)
	} else {
		f := alHead(xs)
		op := alHead(f)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ret"):
			if pairp(alTail(alTail(f))) {
				return nil
			} else {
				return xaBeA64RtSvBody(alTail(xs), next, deps, fnLblMap)
			}
		case alSym("tailcall-clo"):
			return nil
		case alSym("tailcall"):
			nm := xaAirRtLblStr(alHead(alTail(f)))
			if alTruthy(xaAirRtNogcExtP(nm)) {
				if alTruthy(xaBeA64PeepRtSvP(nm)) {
					return xaBeA64RtSvBody(alTail(xs), next, deps, fnLblMap)
				} else {
					return nil
				}
			} else {
				return xaBeA64RtSvBody(alTail(xs), next, alCons(xaBeA64FnLbl(nm, fnLblMap), deps), fnLblMap)
			}
		case alSym("impl"):
			return xaBeA64RtSvBody(xaAirRtPickImpl(alTail(f), "aarch64"), alCons(alTail(xs), next), deps, fnLblMap)
		default:
			return xaBeA64RtSvBody(f, alCons(alTail(xs), next), deps, fnLblMap)
		}
	}
}

// Seed the shared return map and tail dependencies with the original (not lowered) runtime form order.
// local
func xaBeA64RtSvInit(rforms any, fnLblMap any, svM any, deps any) any {
	if (rforms == nil) {
		return xaBeA64SvFixpoint(deps, svM)
	} else {
		hdr := xaAirRtParseRoutineHdr(alHead(rforms))
		nm := xaBeA64FnLbl(alHead(hdr), fnLblMap)
		r := xaBeA64RtSvBody(nth(4, hdr), nil, nil, fnLblMap)
		if (r == nil) {
			return xaBeA64RtSvInit(alTail(rforms), fnLblMap, svM, deps)
		} else {
			return xaBeA64RtSvInit(
				alTail(rforms),
				fnLblMap,
				alPut(svM, nm, true),
				func() any { if (alTail(r) == nil) { return deps }; return alCons(alCons(nm, alTail(r)), deps) }(),
			)
		}
	}
}

// Confirm global predictions against each lowered AIR-L function and the same tail dependency relation.
// local
func xaBeA64RtSvMatchesP(fns any, fnLblMap any, svM any) any {
	if (fns == nil) {
		return true
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nm := xaBeA64FnLbl(xaAirFnName(fn), fnLblMap)
		r := xaBeA64SvScanBlks(blks, 0, xaAirVNblks(blks), fnLblMap, nil)
		ok := alAnd(alHead(r), func() any { return xaBeA64SvDepsOkP(alTail(r), svM) })
		return alAnd(
			alEqual((!(ok == nil)), alHas(svM, nm)),
			func() any {
				return xaBeA64RtSvMatchesP(alTail(fns), fnLblMap, svM)
			},
		)
	}
}

// Build round-robin balanced AArch64 runtime worker tasks from bucket map `bmap`.
// local
func xaBeA64RrRtTasks(bmap any, k any, nworkers any, id0 any, idStep any, cmod any, fnLblMap any, dataMap any, fastP any, shared any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaBeA64RrRtTasks(
			bmap,
			alWrap((k + 1)),
			nworkers,
			id0,
			idStep,
			cmod,
			fnLblMap,
			dataMap,
			fastP,
			shared,
			alCons([]any{
				(id0 + ((k + 1) * idStep)),
				reverse(xaSbGetVal(k, bmap)),
				cmod,
				fnLblMap,
				dataMap,
				fastP,
				nil,
				shared,
			}, acc),
		)
	}
}

// Lower and assemble one trusted runtime slice on the same worker, keeping AIR-L off the handoff path.
// local
func xaBeA64FullRtChunk(task any) any {
	rtLbls := nth(3, task)
	shared := nth(7, task)
	fns := xaAirRtLowerRoutines(nth(1, task), "aarch64", alHead(shared))
	svM := alTail(shared)
	cm := xaBeA64CmodChunkInit(nth(2, task), alHead(task))
	if alTruthy(xaBeA64RtSvMatchesP(fns, rtLbls, svM)) {
		return xaBeA64CompileFnsPackedLoopSv(
			fns,
			rtLbls,
			nth(4, task),
			cm,
			nth(5, task),
			nil,
			xaAirRaTargetA64(),
			xaBeA64StreamNew(0, nil),
			svM,
		)
	} else {
		return nil
	}
}

// A prediction mismatch discards every packed worker result before linking.
// local
func xaBeA64FullRtLoweredP(chunks any, i any, n any) any {
	return alOr(
		(i >= n),
		func() any {
			return alAnd(
				(!(alAt(chunks, i) == nil)),
				func() any {
					return xaBeA64FullRtLoweredP(chunks, alWrap((i + 1)), n)
				},
			)
		},
	)
}

// Partition runtime forms round-robin across workers, exchanging packed code instead of lowered AIR-L.
func xaBeA64CompileFullRtPacked(rforms any, sigs any, fnLblMap any, dataMap any, cmod any) any {
	n := xaListLen(rforms)
	nworkers := func() any { if (n >= 120) { return 8 }; return 4 }()
	id0 := xaCmodXcmid(cmod)
	idStep := 10000000
	svM := xaBeA64RtSvInit(rforms, fnLblMap, map[any]any{}, nil)
	if ((n < 48) || (!(xaCmodSandboxP(cmod) == nil))) {
		return xaBeA64CompileModPackedPar(
			xaAirRtLowerRoutines(rforms, "aarch64", sigs),
			fnLblMap,
			dataMap,
			cmod,
			nil,
			nil,
		)
	} else {
		bmap := xaAirRrDealLoop(rforms, 0, nworkers, map[any]any{})
		tasks := xaBeA64RrRtTasks(
			bmap,
			0,
			nworkers,
			id0,
			idStep,
			cmod,
			fnLblMap,
			dataMap,
			nil,
			alCons(sigs, svM),
			nil,
		)
		resVec := pmapVec(xaBeA64FullRtChunk, tasks)
		newId := alWrap((id0 + alWrap((alWrap((nworkers + 1)) * idStep))))
		if alTruthy(xaBeA64FullRtLoweredP(resVec, 0, nworkers)) {
			return xaBeA64ParMergePackedRes(
				resVec,
				0,
				nworkers,
				cmod,
				newId,
				nil,
				xaCmodXcmsyms(cmod),
				xaCmodXcmsymord(cmod),
				xaCmodXcmstrs(cmod),
				xaCmodXcmstrord(cmod),
				xaCmodXcmbigs(cmod),
				xaCmodXcmbigord(cmod),
				xaCmodXcmquos(cmod),
				xaCmodXcmdata(cmod),
			)
		} else {
			return xaBeA64CompileModPackedPar(
				xaAirRtLowerRoutines(rforms, "aarch64", sigs),
				fnLblMap,
				dataMap,
				cmod,
				nil,
				nil,
			)
		}
	}
}

// Return true for known single-value Alien builtins guaranteed to return 1 value with `[x28+224] == 0`.
func xaBeA64AstSvBuiltinP(bn any) any {
	return (stringp(bn) &&
		(alLen(bn) >= 1) &&
		(alEqual(bn, "+") ||
			alEqual(bn, "-") ||
			alEqual(bn, "*") ||
			alEqual(bn, "/") ||
			alEqual(bn, "mod") ||
			alEqual(bn, "fx+") ||
			alEqual(bn, "fx-") ||
			alEqual(bn, "fx*") ||
			alEqual(bn, "fx/") ||
			alEqual(bn, "fxmod") ||
			alEqual(bn, "fxand") ||
			alEqual(bn, "fxor") ||
			alEqual(bn, "fxxor") ||
			alEqual(bn, "fxshl") ||
			alEqual(bn, "fxshr") ||
			alEqual(bn, "fx=") ||
			alEqual(bn, "fx<") ||
			alEqual(bn, "fx<=") ||
			alEqual(bn, "fx>") ||
			alEqual(bn, "fx>=") ||
			alEqual(bn, "=") ||
			alEqual(bn, "<") ||
			alEqual(bn, "<=") ||
			alEqual(bn, ">") ||
			alEqual(bn, ">=") ||
			alEqual(bn, "eq") ||
			alEqual(bn, "equal") ||
			alEqual(bn, "null") ||
			alEqual(bn, "not") ||
			alEqual(bn, "pairp") ||
			alEqual(bn, "symbolp") ||
			alEqual(bn, "stringp") ||
			alEqual(bn, "numberp") ||
			alEqual(bn, "f64p") ||
			alEqual(bn, "vecp") ||
			alEqual(bn, "mapp") ||
			alEqual(bn, "car") ||
			alEqual(bn, "cdr") ||
			alEqual(bn, "cadr") ||
			alEqual(bn, "cddr") ||
			alEqual(bn, "caar") ||
			alEqual(bn, "cdar") ||
			alEqual(bn, "cons") ||
			alEqual(bn, "list") ||
			alEqual(bn, "vec") ||
			alEqual(bn, "len") ||
			alEqual(bn, "length") ||
			alEqual(bn, "at") ||
			alEqual(bn, "put") ||
			alEqual(bn, "get") ||
			alEqual(bn, "get-or") ||
			alEqual(bn, "has") ||
			alEqual(bn, "del") ||
			alEqual(bn, "cat") ||
			alEqual(bn, "sub") ||
			alEqual(bn, "byte") ||
			alEqual(bn, "char-code") ||
			alEqual(bn, "char-code-at") ||
			alEqual(bn, "substring") ||
			alEqual(bn, "reverse") ||
			alEqual(bn, "string-append") ||
			alEqual(bn, "string-downcase") ||
			alEqual(bn, "bytes-concat") ||
			alEqual(bn, "bytes-skip-ws") ||
			alEqual(bn, "bytes-scan-atom") ||
			alEqual(bn, "bytes-find-byte") ||
			alEqual(bn, "bytes-find-html-special") ||
			alEqual(bn, "str-range-to-sym") ||
			alEqual(bn, "str-range-to-str") ||
			alEqual(bn, "slice") ||
			alEqual(bn, "vec-ref") ||
			alEqual(bn, "vec-len") ||
			alEqual(bn, "map") ||
			alEqual(bn, "make-map") ||
			alEqual(bn, "map-get") ||
			alEqual(bn, "map-put") ||
			alEqual(bn, "map-get-or") ||
			alEqual(bn, "map-has") ||
			alEqual(bn, "map-del") ||
			alEqual(bn, "map-keys") ||
			alEqual(bn, "map-len") ||
			alEqual(bn, "int") ||
			alEqual(bn, "str") ||
			alEqual(bn, "sym") ||
			alEqual(bn, "format-sexp") ||
			alEqual(bn, "string-to-symbol") ||
			alEqual(bn, "symbol-to-string") ||
			alEqual(bn, "string-to-number") ||
			alEqual(bn, "number-to-string") ||
			alEqual(bn, "error") ||
			alEqual(bn, "string-ref") ||
			alEqual(bn, "append") ||
			alEqual(bn, "assoc") ||
			alEqual(bn, "nth") ||
			alEqual(bn, "elt") ||
			alEqual(bn, "member")))
}

// Push tail expression of every `cond` clause onto the AST single-value scan stack.
func xaBeA64AstSvPushCond(cls any, env any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaAirProperListP(cl))) {
			tl := func() any { if pairp(alTail(cl)) { return alHead(reverse(alTail(cl))) }; return alHead(cl) }()
			return xaBeA64AstSvPushCond(alTail(cls), env, alCons(alCons(tl, env), stk))
		} else {
			return xaBeA64AstSvPushCond(alTail(cls), env, stk)
		}
	}
}

// Push tail expression of every `case` clause onto the AST single-value scan stack.
func xaBeA64AstSvPushCase(cls any, env any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaAirProperListP(cl)) && pairp(alTail(cl))) {
			return xaBeA64AstSvPushCase(alTail(cls), env, alCons(alCons(alHead(reverse(alTail(cl))), env), stk))
		} else {
			return xaBeA64AstSvPushCase(alTail(cls), env, stk)
		}
	}
}

// Push every expression in `es` onto the AST single-value scan stack (used for `or`, where any arm may return).
func xaBeA64AstSvPushAll(es any, env any, stk any) any {
	if (es == nil) {
		return stk
	} else {
		return xaBeA64AstSvPushAll(alTail(es), env, alCons(alCons(alHead(es), env), stk))
	}
}

// Iteratively scan tail AST expressions of one function to verify single-value return; returns `(cons ok-p dep-lbls)`.
func xaBeA64AstSvExprLoop(stk any, fnSigs any, fnLblMap any, deps any) any {
	if (stk == nil) {
		return alCons(true, deps)
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		env := alTail(it)
		if ((!pairp(e)) || (!alTruthy(xaAirProperListP(e)))) {
			return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
		} else if (!symbolp(alHead(e))) {
			return alCons(nil, nil)
		} else {
			hn0 := alStr(alHead(e))
			isAli := xaBiAliasP(hn0)
			hn := func() any { if alTruthy(isAli) { return xaBiName(hn0) }; return hn0 }()
			args := alTail(e)
			if (alEqual(hn, "quote") ||
				alEqual(hn, "lambda") ||
				alEqual(hn, "__xa_vec_lit") ||
				alEqual(hn, "__xa_while") ||
				alEqual(hn, "__xa_setq") ||
				alEqual(hn, "__xa_raw_f64_struct") ||
				alEqual(hn, "__xa_raw_f64_ref") ||
				alEqual(hn, "__xa_raw_i64_struct") ||
				alEqual(hn, "__xa_raw_i64_ref") ||
				alEqual(hn, "__xa_plain_vec_p") ||
				alEqual(hn, "__xa_raw_f64_struct_p") ||
				alEqual(hn, "__xa_raw_i64_struct_p")) {
				return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
			} else if alEqual(hn, "values") {
				if (xaListLen(args) == 1) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if alEqual(hn, "__xa_uniq") {
				return xaBeA64AstSvExprLoop(
					func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), env), rem) }; return rem }(),
					fnSigs,
					fnLblMap,
					deps,
				)
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "and")) {
				return xaBeA64AstSvExprLoop(
					func() any { if (args == nil) { return rem }; return alCons(alCons(alHead(reverse(args)), env), rem) }(),
					fnSigs,
					fnLblMap,
					deps,
				)
			} else if alEqual(hn, "or") {
				return xaBeA64AstSvExprLoop(xaBeA64AstSvPushAll(args, env, rem), fnSigs, fnLblMap, deps)
			} else if alEqual(hn, "if") {
				if (alTail(args) == nil) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					s1 := alCons(alCons(nth(1, args), env), rem)
					s2 := func() any { if pairp(alTail(alTail(args))) { return alCons(alCons(nth(2, args), env), s1) }; return s1 }()
					return xaBeA64AstSvExprLoop(s2, fnSigs, fnLblMap, deps)
				}
			} else if alEqual(hn, "cond") {
				return xaBeA64AstSvExprLoop(xaBeA64AstSvPushCond(args, env, rem), fnSigs, fnLblMap, deps)
			} else if alEqual(hn, "case") {
				if (args == nil) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return xaBeA64AstSvExprLoop(xaBeA64AstSvPushCase(alTail(args), env, rem), fnSigs, fnLblMap, deps)
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return alCons(nil, nil)
				} else {
					nenv := xaAirLBindLetNames(alHead(args), env)
					bdy := alTail(args)
					return xaBeA64AstSvExprLoop(
						func() any { if (bdy == nil) { return rem }; return alCons(alCons(alHead(reverse(bdy)), nenv), rem) }(),
						fnSigs,
						fnLblMap,
						deps,
					)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((args == nil) || (alTail(args) == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return alCons(nil, nil)
				} else {
					nenv := xaAirLBindSymNames(alHead(args), env)
					bdy := alTail(alTail(args))
					return xaBeA64AstSvExprLoop(
						func() any { if (bdy == nil) { return rem }; return alCons(alCons(alHead(reverse(bdy)), nenv), rem) }(),
						fnSigs,
						fnLblMap,
						deps,
					)
				}
			} else if alEqual(hn, "apply") {
				if (pairp(args) &&
					symbolp(alHead(args)) &&
					alTruthy(func() any {
						an0 := alStr(alHead(args))
						aAli := xaBiAliasP(an0)
						an := func() any { if alTruthy(aAli) { return xaBiName(an0) }; return an0 }()
						return alAnd(
							alOr(aAli, func() any { return (!(alTruthy(xaSbHasP(an0, env)))) }),
							func() any {
								return (alEqual(an, "+") ||
									alEqual(an, "*") ||
									alEqual(an, "list") ||
									alEqual(an, "vec") ||
									alEqual(an, "append") ||
									alEqual(an, "string-append"))
							},
						)
					}())) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if (alEqual(hn, "catch-return") || alEqual(hn, "return-val") || alEqual(hn, "->>")) {
				return alCons(nil, nil)
			} else if alTruthy(isAli) {
				if alTruthy(xaBeA64AstSvBuiltinP(hn)) {
					return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
				} else {
					return alCons(nil, nil)
				}
			} else if alTruthy(xaSbHasP(hn, env)) {
				return alCons(nil, nil)
			} else if alTruthy(xaSbHasP(hn, fnSigs)) {
				return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, alCons(xaBeA64FnLbl(hn, fnLblMap), deps))
			} else if alTruthy(xaBeA64AstSvBuiltinP(hn)) {
				return xaBeA64AstSvExprLoop(rem, fnSigs, fnLblMap, deps)
			} else {
				return alCons(nil, nil)
			}
		}
	}
}

// Initial scan of parsed top-level AST defs for single-value return eligibility in the fused parallel pipeline.
func xaBeA64AstSvInit(defs any, fnSigs any, fnLblMap any, svM any, deps any) any {
	if (defs == nil) {
		return alCons(svM, deps)
	} else {
		d := alHead(defs)
		fname := nth(0, d)
		sig := xaSbGetVal(fname, fnSigs)
		body := nth(4, d)
		isMain := nth(5, d)
		if ((!alTruthy(isMain)) && (!(sig == nil)) && (!(nth(1, sig) > 1)) && pairp(body)) {
			flbl := xaBeA64FnLbl(fname, fnLblMap)
			env0 := xaAirLSeedParamNamesSet(nth(9, d), map[any]any{})
			sr := xaBeA64AstSvExprLoop([]any{alCons(alHead(reverse(body)), env0)}, fnSigs, fnLblMap, nil)
			if alTruthy(alHead(sr)) {
				return xaBeA64AstSvInit(
					alTail(defs),
					fnSigs,
					fnLblMap,
					alPut(svM, flbl, true),
					func() any { if (alTail(sr) == nil) { return deps }; return alCons(alCons(flbl, alTail(sr)), deps) }(),
				)
			} else {
				return xaBeA64AstSvInit(alTail(defs), fnSigs, fnLblMap, svM, deps)
			}
		} else {
			return xaBeA64AstSvInit(alTail(defs), fnSigs, fnLblMap, svM, deps)
		}
	}
}

// Compute the conservative set of top-level user function labels guaranteed to return with `[x28+224] == 0`
// for the fused parallel AArch64 pipeline (`>=64` defs).
func xaBeA64ComputeAstSvLbls(defs any, fnSigs any, fnLblMap any) any {
	ir := xaBeA64AstSvInit(defs, fnSigs, fnLblMap, map[any]any{}, nil)
	if (alTail(ir) == nil) {
		return alHead(ir)
	} else {
		return xaBeA64SvFixpoint(alTail(ir), alHead(ir))
	}
}

// Partition top-level AST definitions into parallel tasks with disjoint label-id and data-id ranges
// for the fused AST -> AIR-H -> AIR-L -> AArch64 packed pipeline (`prof` and `sv-m` ride along).
func xaBeA64SplitFusedChunksLoop(items any, k any, nworkers any, q any, r any, id0 any, cmodp any, fnSigs any, fnLblMap0 any, topFn any, prof any, svM any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		ck := (q + func() any { if (k < r) { return 1 }; return 0 }())
		pr := xaBeA64ParTakeDrop(items, ck, nil)
		task := []any{
			k,
			(id0 + ((k + 1) * 10000000)),
			((k + 1) * 1000000),
			alHead(pr),
			cmodp,
			fnSigs,
			fnLblMap0,
			topFn,
			prof,
			svM,
		}
		return xaBeA64SplitFusedChunksLoop(
			alTail(pr),
			(k + 1),
			nworkers,
			q,
			r,
			id0,
			cmodp,
			fnSigs,
			fnLblMap0,
			topFn,
			prof,
			svM,
			alCons(task, acc),
		)
	}
}

// Deduplicate string runtime references incrementally into `(seen . acc)` while streaming fused chunks.
func xaBeA64DedupRefsLoop(xs any, seen any, acc any) any {
	if (xs == nil) {
		return alCons(seen, acc)
	} else {
		x := alHead(xs)
		if (stringp(x) && (!(alHas(seen, x)))) {
			return xaBeA64DedupRefsLoop(alTail(xs), alPut(seen, x, true), alCons(x, acc))
		} else {
			return xaBeA64DedupRefsLoop(alTail(xs), seen, acc)
		}
	}
}

// Run per-function AIR-H opt, H2L lowering, AIR-L opt, optional `--profile` fid tagging, incremental ref/bclo/JIT
// scanning, AArch64 codegen (with module `sv-m`), and streaming assembly in one fused pass.
func xaBeA64ParFusedChunkLoop(hfuncs any, dataKinds any, funs any, topFn any, prof any, svM any, fnLblMap any, dataMap any, bcloTbl any, mod any, sst any, target any, jitP any, bcloSeen any, bcloAcc any, rtSeen any, rtAcc any) any {
	if (hfuncs == nil) {
		return []any{mod, sst, jitP, bcloSeen, bcloAcc, rtAcc}
	} else {
		afn1 := xaAirOptHFnDk(alHead(hfuncs), dataKinds)
		afn2 := xaAirH2lFnWithData(afn1, dataKinds)
		afn3 := xaAirOptLFn(afn2)
		afn4 := func() any { if (prof == nil) { return afn3 }; return xaAirAttachProfFidOne(afn3, funs, topFn) }()
		blks := xaAirFnBlocks(afn4)
		nb := xaAirVNblks(blks)
		fnRefs := func() any { if alTruthy(jitP) { return nil }; return xaAirRtShakeScanBlks(blks, 0, nb, nil) }()
		br := func() any { if alTruthy(jitP) { return alCons(bcloSeen, bcloAcc) }; return xaAirRtCollectBlksBclos(blks, 0, nb, bcloTbl, bcloSeen, bcloAcc) }()
		nbSeen := alHead(br)
		nbAcc := alTail(br)
		jit1 := alOr(
			jitP,
			func() any {
				return alOr(
					xaAirRtJitFnNameP(xaAirFnName(afn4)),
					func() any {
						return alOr(
							xaAirM4bAnyFullRuntimeRefP(fnRefs),
							func() any {
								return alAnd((!(alEq(nbAcc, bcloAcc))), func() any { return xaAirM4bAnyFullRuntimeRefP(nbAcc) })
							},
						)
					},
				)
			},
		)
		rr := func() any { if alTruthy(jit1) { return alCons(rtSeen, rtAcc) }; return xaBeA64DedupRefsLoop(fnRefs, rtSeen, rtAcc) }()
		res := xaBeA64CompileFnWithTgtSvNhr(
			afn4,
			fnLblMap,
			dataMap,
			mod,
			nil,
			nil,
			target,
			svM,
			alSym("local"),
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			newMod := nth(1, payload)
			fnIr := xaBeA64QsGuardFnIr(nth(0, payload), newMod, mod)
			nsst := xaBeA64StreamAddFnIr(fnIr, 0, sst)
			return xaBeA64ParFusedChunkLoop(
				alTail(hfuncs),
				dataKinds,
				funs,
				topFn,
				prof,
				svM,
				fnLblMap,
				dataMap,
				bcloTbl,
				xaBeA64CmodResetCode(newMod),
				nsst,
				target,
				jit1,
				nbSeen,
				nbAcc,
				alHead(rr),
				alTail(rr),
			)
		}
	}
}

// Worker entry point for large programs (>=64 defs): lowers AST defs through AIR to a packed AArch64 chunk
// and streams runtime shaker references, builtin closure refs, and JIT usage flags incrementally.
func xaBeA64ParFusedChunk(task any) any {
	k := nth(0, task)
	baseId := nth(1, task)
	baseDid := nth(2, task)
	chunkDefs := nth(3, task)
	cmodp := nth(4, task)
	fnSigs := nth(5, task)
	fnLblMap0 := nth(6, task)
	topFn := nth(7, task)
	prof := nth(8, task)
	svM := func() any { if (xaListLen(task) > 9) { return nth(9, task) }; return nil }()
	st0 := xaAirLMkSt(fnSigs, map[any]any{}, nil, baseDid)
	st0a := xaAirLStSetOpts(st0, true, nil, nil, topFn)
	lr := xaAirLLowerDefsLoop(chunkDefs, st0a, nil)
	if alTruthy(xaAirErrP(lr)) {
		panic(alTail(lr))
	} else {
		hfuncs := alHead(alTail(lr))
		chunkData := alTail(alTail(lr))
		dataMap := xaAirBuildDataMapLoop(chunkData, map[any]any{})
		dataKinds := xaAirH2lBuildDataKinds(chunkData, map[any]any{})
		objpfx := alCat("_c", alCat(alStr(k), "_"))
		fnLblMap := xaAirRegLiftedLamsPfxLoop(hfuncs, fnLblMap0, objpfx, 0)
		m0a := xaBeA64CmodChunkInit(cmodp, baseId)
		m0 := xaBeA64CmodSetData(
			m0a,
			xaAirEmitLamClosLoop(hfuncs, fnLblMap, topFn, fnLblMap0, xaCmodXcmdata(m0a)),
		)
		bcloTbl := xaAirRtBcloTable()
		target := xaAirRaTargetA64()
		res := xaBeA64ParFusedChunkLoop(
			hfuncs,
			dataKinds,
			xaCmodXcmfuns(m0),
			topFn,
			prof,
			svM,
			fnLblMap,
			dataMap,
			bcloTbl,
			m0,
			xaBeA64StreamNew(0, nil),
			target,
			nil,
			map[any]any{},
			nil,
			map[any]any{},
			nil,
		)
		mf := nth(0, res)
		csst := nth(1, res)
		jit0 := nth(2, res)
		bseen0 := nth(3, res)
		bacc0 := nth(4, res)
		rtRefs := nth(5, res)
		chunk := xaBeA64StreamFinishChunk(csst)
		b1 := func() any { if alTruthy(jit0) { return alCons(bseen0, bacc0) }; return xaAirRtScanSexpBclos(chunkData, bcloTbl, bseen0, bacc0) }()
		b2 := func() any { if alTruthy(jit0) { return b1 }; return xaAirRtScanSexpBclos(xaCmodXcmdata(mf), bcloTbl, alHead(b1), alTail(b1)) }()
		b3 := func() any { if alTruthy(jit0) { return b2 }; return xaAirRtScanSexpBclos(xaCmodXcmquos(mf), bcloTbl, alHead(b2), alTail(b2)) }()
		bcloRefs := func() any { if alTruthy(jit0) { return nil }; return reverse(alTail(b3)) }()
		usesJitP := alOr(jit0, func() any { return xaAirM4bAnyFullRuntimeRefP(bcloRefs) })
		uRefs := func() any { if alTruthy(usesJitP) { return nil }; return rtRefs }()
		return xaAirOk([]any{chunk, mf, uRefs, bcloRefs, usesJitP})
	}
}

// Merge results of fused parallel workers (packed chunks, cmod interns, runtime refs, bclo refs, JIT flag).
func xaBeA64ParMergeFusedRes(resVec any, idx any, nchunks any, cmod any, newId any, chunksRev any, urefsRev any, bcloRefs any, usesJitP any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	if (idx >= nchunks) {
		return xaAirOk(
			[]any{
				reverse(chunksRev),
				xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data),
				reverse(urefsRev),
				bcloRefs,
				usesJitP,
			},
		)
	} else {
		cr := alAt(resVec, idx)
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			pl := alTail(cr)
			ch := nth(0, pl)
			cm := nth(1, pl)
			curefs := nth(2, pl)
			cbclos := nth(3, pl)
			cjit := nth(4, pl)
			csymord := xaCmodXcmsymord(cm)
			cstrord := xaCmodXcmstrord(cm)
			cbigord := xaCmodXcmbigord(cm)
			cquos := xaCmodXcmquos(cm)
			cdata := xaCmodXcmdata(cm)
			return xaBeA64ParMergeFusedRes(
				resVec,
				alWrap((idx + 1)),
				nchunks,
				xaDwsMergeDbgCm(cmod, cm),
				newId,
				alCons(ch, chunksRev),
				xaRevPrepend(curefs, urefsRev),
				xaBeA64MergeBclos(bcloRefs, cbclos),
				alOr(usesJitP, func() any { return cjit }),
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

// Verify and parallel-compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
func xaBeA64CompileModParOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any, verifyP any, checkP any) any {
	vres := func() any { if alTruthy(verifyP) { return xaAirVerifyModOpts(airLMod, allowPrivP) }; return []any{true, nil} }()
	if (nth(0, vres) == nil) {
		return xaAirErr(alCat("AIR module verification failed: ", xaBeA64JoinErrs(nth(1, vres))))
	} else {
		dm := xaBeA64BuildDataMapLoop(xaAirModData(airLMod), map[any]any{})
		return xaBeA64CompileModPar(xaAirModFuncs(airLMod), fnLblMap, dm, cmod, fastRaP, checkP)
	}
}

// Verify and sequentially compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
func xaBeA64CompileModFullOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any, verifyP any, checkP any) any {
	vres := func() any { if alTruthy(verifyP) { return xaAirVerifyModOpts(airLMod, allowPrivP) }; return []any{true, nil} }()
	if (nth(0, vres) == nil) {
		return xaAirErr(alCat("AIR module verification failed: ", xaBeA64JoinErrs(nth(1, vres))))
	} else {
		dm := xaBeA64BuildDataMapLoop(xaAirModData(airLMod), map[any]any{})
		return xaBeA64CompileModLoopOpts(xaAirModFuncs(airLMod), fnLblMap, dm, cmod, fastRaP, checkP, nil)
	}
}

// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
func xaBeA64CompileModOpts(airLMod any, fnLblMap any, cmod any, fastRaP any, allowPrivP any) any {
	return xaBeA64CompileModFullOpts(airLMod, fnLblMap, cmod, fastRaP, allowPrivP, true, true)
}

// Public entry point to verify and compile a standard AIR-L module to AArch64 IR lists.
func xaBeA64CompileMod(airLMod any, fnLblMap any, cmod any, fastRaP any) any {
	return xaBeA64CompileModOpts(airLMod, fnLblMap, cmod, fastRaP, nil)
}

