// [Alien pure view (go) | 213 fns, 0 structs | 24 effectful]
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

// Parse a dotted major.minor[.patch] Apple version string into packed Mach-O LC_BUILD_VERSION u32 (0 if nil/empty).
func xaObjParseVerParts(s any, i any, n any, cur any, parts any) any {
	if (i >= n) {
		return reverse(alCons(cur, parts))
	} else {
		c := alAt(s, i)
		if (c == 46) {
			return xaObjParseVerParts(s, alWrap((i + 1)), n, 0, alCons(cur, parts))
		} else {
			return xaObjParseVerParts(
				s,
				alWrap((i + 1)),
				n,
				alWrap((alWrap((cur * 10)) + alWrap((c - 48)))),
				parts,
			)
		}
	}
}

// Convert an optional version string ("14.0" / "17.2.1") or integer into Mach-O packed u32 version.
func xaObjParseVer(v any) any {
	if (v == nil) {
		return 0
	} else if numberp(v) {
		return v
	} else if ((!stringp(v)) || (alLen(v) == 0)) {
		return 0
	} else {
		ps := xaObjParseVerParts(v, 0, alLen(v), 0, nil)
		maj := func() any { if pairp(ps) { return alHead(ps) }; return 0 }()
		min_2 := func() any { if (pairp(ps) && pairp(alTail(ps))) { return alHead(alTail(ps)) }; return 0 }()
		pat := func() any { if (pairp(ps) && pairp(alTail(ps)) && pairp(alTail(alTail(ps)))) { return alHead(alTail(alTail(ps))) }; return 0 }()
		return xaMachoPackVer(maj, min_2, pat)
	}
}

// Extract lowercased alien-fn names from export-c declarations so tree-shaking retains all C-exported roots.
func xaObjExportFnNames(exps any, acc any) any {
	if (exps == nil) {
		return reverse(acc)
	} else {
		afn := stringDowncase(alStr(xaFfiExpAlienFn(alHead(exps))))
		return xaObjExportFnNames(alTail(exps), alCons(afn, acc))
	}
}

// Extract C symbol names from export-c declarations for object-file global symbol table export.
func xaObjExportCSyms(exps any, acc any) any {
	if (exps == nil) {
		return reverse(acc)
	} else {
		return xaObjExportCSyms(alTail(exps), alCons(xaFfiExpCSym(alHead(exps)), acc))
	}
}

// Extract lowercased Alien function names from static ffi-callback descriptors for tree-shaker rooting.
func xaObjCbFnNames(cbs any, acc any) any {
	if (cbs == nil) {
		return reverse(acc)
	} else {
		afn := stringDowncase(alStr(nth(1, alHead(cbs))))
		return xaObjCbFnNames(alTail(cbs), alCons(afn, acc))
	}
}

// Prepare a cmod for multi-target --out-obj compilation with mt-opts attached and export-c, callback, and
// standalone C-main entry (`xa-cli-main`/`main` outside --lib) roots preserved; `&rest` calls are normalized before the
// `-O2` arity precheck and the `apply` proper-list guard prelude is kept, exactly as in `xa-air-prep-cmod-head`.
// !caps: (!jit !try)
func xaAirPrepCmodMt(forms any, capsStr any, shk any, o2 any, contracts any, tcMode any, mtOpts any) any {
	return xaAirPrepCmodMtStash(forms, capsStr, shk, o2, contracts, tcMode, mtOpts, nil)
}

// `xa-air-prep-cmod-mt` with `allow-stash` admitting the host actor stash ops (`__xa_recv_stash_take` /
// `__xa_recv_stash_put`) like `xa-compile-air-m4b-elf-eval`, for the trusted `tools/xa_eval_ext.aln` evaluator object.
// !caps: (!jit !try)
func xaAirPrepCmodMtStash(forms any, capsStr any, shk any, o2 any, contracts any, tcMode any, mtOpts any, allowStash any) any {
	cspec := xaParseCapsSpec(capsStr)
	cflags0 := func() any { if (alTruthy(contracts) || (!(cspec == nil))) { return []any{contracts, cspec, nil, nil} }; return nil }()
	strictTc := alEq(tcMode, alSym("strict"))
	noTc := ((!alTruthy(strictTc)) && (!(tcMode == nil)))
	cflags1 := xaCflagsWithTc(cflags0, noTc, strictTc)
	cflags := xaCflagsWithMt(cflags1, mtOpts)
	upm := xaExpandUserMacrosPm(forms, allowStash, nil)
	uforms := alHead(upm)
	hasUserStd := (!(xaPrepUserStdDefs(uforms, nil) == nil))
	hmask := xaAirNeededHookMask(uforms, true, hasUserStd)
	needsPlp := xaAirRestApplyPlpP(uforms)
	needEmbed := alOr(
		hasUserStd,
		func() any {
			return alOr(needsPlp, func() any { return (!((hmask & 96) == 0)) })
		},
	)
	pforms := xaModLocalizeGenPrivs(xaPrepFormsOpts(uforms, needEmbed, allowStash), alTail(upm))
	stdRoots0a := xaAirStdRoots(true, func() any { if alTruthy(shk) { return 0 }; return hmask }(), nil)
	stdRoots0 := func() any { if alTruthy(needsPlp) { return alCons("xa-std-proper-list-p", stdRoots0a) }; return stdRoots0a }()
	mod0a := xaCmodNew()
	xcmo2 := []any{o2, nil, nil, cflags}
	mod0 := xaCmodUpd(mod0a, _prof, nil, _pure, true, _o2, xcmo2)
	mod1 := xaRstlLowerCmod(xaScanTopLoopPre(pforms, mod0))
	ffi := xaCmodFfi(mod1)
	exps := func() any { if pairp(ffi) { return alTail(ffi) }; return nil }()
	cbs := xaFfiCollectCallbacks(mod1)
	expRoots := xaObjExportFnNames(exps, nil)
	cbRoots := xaObjCbFnNames(cbs, nil)
	entRoots := func() any { if (pairp(mtOpts) && (nth(2, mtOpts) == nil)) { return []any{"xa-cli-main", "main"} }; return nil }()
	stdRoots := xaAppendFast(entRoots, xaAppendFast(cbRoots, xaAppendFast(expRoots, stdRoots0)))
	mod1u := xaCheckUniqueMod(xaCheckFnCapsMod(mod1, (shk == nil)))
	mod1s := xaAirShakeMod(mod1u, shk, stdRoots, hasUserStd)
	_dead := xaAirCheckDroppedUserFns(mod1u, mod1s)
	mod1c := xaCheckCapsMod(func() any { if ((shk == nil) || (xaCmodCaps(mod1s) == nil)) { return mod1s }; return xaCheckFnCapsMod(mod1s, true) }())
	mres0 := func() any { if alTruthy(o2) { return xaO2MresBuild(xaCmodXcmfunord(mod1c), xaCmodXcmfuns(mod1c), nil) }; return nil }()
	prety := func() any { if alTruthy(o2) { return xaO2PrecheckTypesWith(mod1c, mres0) }; return nil }()
	return xaTraceCacheRetcounts(alHead(xaNteStage(mod1c, mres0, o2, (!(prety == nil)), nil)))
}

// Build the extra runtime root list required by --out-obj (--lib lifecycle, FFI marshalers, PAL, and main init).
// BigInt literals and quoted constants (xa_init_program decodes them with rt_cstr_to_num / rt_w2p_alloc_vec_nil)
// add their roots in xa-obj-rt-roots-for. When `exact-ffi-p` is true (compact `--lib`), FFI marshalers are scanned
// directly from `exp-ir`/`cb-ir`/`u-irs` instead of rooting all 18 marshalers unconditionally.
func xaObjRtExtraRoots(libP any, hasFfiP any, bcloFlbls any) any {
	return xaObjRtExtraRootsOpts(libP, hasFfiP, nil, bcloFlbls)
}

// Option-taking core of `xa-obj-rt-extra-roots`: when `exact-ffi-p` is true, omits dead GC/intern/arena/error roots
// and the bulk 18-entry FFI marshaler list (the caller supplies exact `rt_*` symbols scanned from emitted IR).
func xaObjRtExtraRootsOpts(libP any, hasFfiP any, exactFfiP any, bcloFlbls any) any {
	base0 := func() any {
		if alTruthy(exactFfiP) {
			return []any{
				"rt_err_arity",
				"rt_err_notfn",
				"rt_sb_stack_err",
				"rt_freeze_const_globals",
				"rt_pal_init_fsgsbase",
				"rt_pal_mmap_anon_raw",
				"rt_pal_munmap_raw",
				"rt_pal_stack_limit_raw",
				"rt_pal_futex_table_init",
				"rt_pal_futex_table_destroy",
				"rt_pal_exit",
			}
		} else {
			return []any{
				"rt_gc_run",
				"rt_alloc_slow",
				"rt_cons_slow",
				"rt_err_arity_clo",
				"rt_err_arity",
				"rt_err_notfn",
				"rt_err_not_vec",
				"rt_sb_stack_err",
				"rt_err_catch_depth",
				"rt_bad_ret",
				"rt_arena_unwind_to",
				"rt_arena_unwind_to_depth",
				"rt_freeze_const_globals",
				"rt_intern_buf",
				"rt_b_vec",
				"rt_rem_slot",
				"rt_pal_init_fsgsbase",
				"rt_pal_mmap_anon_raw",
				"rt_pal_munmap_raw",
				"rt_pal_stack_limit_raw",
				"rt_pal_futex_table_init",
				"rt_pal_futex_table_destroy",
				"rt_pal_exit",
			}
		}
	}()
	ffiRoots := func() any {
		if (alTruthy(hasFfiP) && (!alTruthy(exactFfiP))) {
			return []any{
				"rt_ffi_i64_to_val",
				"rt_ffi_u64_to_val",
				"rt_ffi_val_to_i64",
				"rt_ffi_val_to_u64",
				"rt_ffi_val_to_i32",
				"rt_ffi_val_to_u32",
				"rt_ffi_box_f64",
				"rt_ffi_val_to_f64",
				"rt_ffi_val_to_f32",
				"rt_ffi_val_to_bool",
				"rt_ffi_bool_to_val",
				"rt_ffi_cstr_to_val",
				"rt_ffi_cbytes_to_val",
				"rt_ffi_cmutbytes_to_val",
				"rt_ffi_val_to_cstr_buf",
				"rt_ffi_cleanup_unwind",
				"rt_ffi_cleanup_pop_one",
				"rt_ffi_set_last_err",
				"rt_ffi_clear_last_err",
				"rt_ffi_set_last_err_val",
			}
		} else if alTruthy(hasFfiP) {
			return []any{"rt_ffi_cleanup_unwind"}
		} else {
			return nil
		}
	}()
	modeRoots := func() any {
		if alTruthy(libP) {
			return []any{
				"rt_lib_init",
				"rt_lib_attach_tc",
				"rt_lib_thread_detach",
				"rt_lib_shutdown",
				"rt_lib_last_error",
				"rt_lib_init_globals_on_tc",
				"rt_lib_tc_destroy",
				"rt_ffi_cleanup_unwind",
				"rt_ffi_set_last_err_val",
			}
		} else {
			return []any{"rt_init_main_tc"}
		}
	}()
	return xaAppendFast(bcloFlbls, xaAppendFast(modeRoots, xaAppendFast(ffiRoots, base0)))
}

// Extend the --out-obj runtime roots with the xa_init_program roots of xa-obj-init-rt-roots.
func xaObjRtRootsFor(cmod any, libP any, hasFfiP any, bcloFlbls any) any {
	return xaAppendFast(xaObjInitRtRoots(cmod), xaObjRtExtraRoots(libP, hasFfiP, bcloFlbls))
}

// Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs, `f64-p` (`t` on x86-64, `nil` on AArch64),
// and `qs-p` (when static pair quotes unpack lazily in `.bss` instead of calling `rt_b_cons` at startup).
// local
func xaObjRtRootsForOptsQs(cmod any, libP any, hasFfiP any, exactFfiP any, f64P any, qsP any, irRefs any, bcloFlbls any) any {
	return xaAppendFast(
		xaObjInitRtRootsQs(cmod, f64P, qsP),
		xaAppendFast(irRefs, xaObjRtExtraRootsOpts(libP, hasFfiP, exactFfiP, bcloFlbls)),
	)
}

// Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs and `f64-p` (`t` on x86-64, `nil` on AArch64).
// local
func xaObjRtRootsForOpts(cmod any, libP any, hasFfiP any, exactFfiP any, f64P any, irRefs any, bcloFlbls any) any {
	return xaObjRtRootsForOptsQs(cmod, libP, hasFfiP, exactFfiP, f64P, nil, irRefs, bcloFlbls)
}

// Build the set of legitimate external symbols of a relocatable object: every libc/libSystem symbol the runtime
// imports (PAL call-ext targets) plus the user's extern-c C symbols.
func xaObjAllowedExts(exts any) any {
	m0 := xaObjStrSetLoop(xaAirRtPalImportNames(), map[any]any{})
	return xaObjStrSetLoop(xaObjExternCSyms(exts, nil), m0)
}

// Target-aware xa-obj-allowed-exts: Windows objects also import the Win32 PAL symbols (kernel32 and friends) and the
// GetLastError/SetLastError pair the Win64 entry wrappers call to preserve the caller's last-error value.
func xaObjAllowedExtsTd(exts any, td any) any {
	m := xaObjAllowedExts(exts)
	if ((!(td == nil)) && alTruthy(xaAirRtTargetWindowsP(td))) {
		return xaObjStrSetLoop(alCons("GetLastError", alCons("SetLastError", xaAirRtPalWinImportNames())), m)
	} else {
		return m
	}
}

// Insert every string of xs into map m as a key mapped to t.
func xaObjStrSetLoop(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaObjStrSetLoop(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Collect the C symbols of extern-c declarations.
func xaObjExternCSyms(exts any, acc any) any {
	if (exts == nil) {
		return reverse(acc)
	} else {
		return xaObjExternCSyms(alTail(exts), alCons(xaFfiExtCSym(alHead(exts)), acc))
	}
}

// Fail closed at compile time when an undefined reference is not a runtime import or user extern-c symbol: a
// missing internal rt_*/xa_* routine or label must never become an undefined import resolved by the host link.
func xaObjCheckExts(extSyms any, allowed any) any {
	if (extSyms == nil) {
		return true
	} else if alHas(allowed, alHead(extSyms)) {
		return xaObjCheckExts(alTail(extSyms), allowed)
	} else {
		panic(alCat("xa-compile-air-obj: unresolved internal symbol ", alCat(alStr(alHead(extSyms)), " (not a runtime libc import or extern-c symbol)")))
	}
}

// Reject extern-c C symbols that name a label defined inside the object: the call would bind to the internal
// routine with the C ABI instead of the foreign function.
func xaObjCheckExternCollisions(exts any, defM any) any {
	if (exts == nil) {
		return true
	} else if alHas(defM, xaFfiExtCSym(alHead(exts))) {
		panic(alCat("FFI error: extern-c symbol ", alCat(xaFfiExtCSym(alHead(exts)), " collides with an internal symbol of the compiled object")))
	} else {
		return xaObjCheckExternCollisions(alTail(exts), defM)
	}
}

// Fail closed when an exported global name (export-c or lifecycle/main symbol, the keys of watch) is defined twice
// in a normalized x86-64 IR stream: an export colliding with an internal label would otherwise silently resolve to
// whichever definition the assembler saw last. Returns the updated seen map.
func xaObjX64CheckDupLabels(insts any, watch any, seen any) any {
	if (insts == nil) {
		return seen
	} else {
		ins := alHead(insts)
		if (pairp(ins) && (alHead(ins) == 0) && alHas(watch, nth(1, ins))) {
			lbl := nth(1, ins)
			if alHas(seen, lbl) {
				panic(alCat("FFI error: exported symbol ", alCat(alStr(lbl), " collides with an internal symbol")))
			} else {
				return xaObjX64CheckDupLabels(alTail(insts), watch, alPut(seen, lbl, true))
			}
		} else {
			return xaObjX64CheckDupLabels(alTail(insts), watch, seen)
		}
	}
}

// AArch64 twin of xa-obj-x64-check-dup-labels over `(lbl NAME)` code/data forms.
func xaObjA64CheckDupLabels(forms any, watch any, seen any) any {
	if (forms == nil) {
		return seen
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("lbl")) && alHas(watch, nth(1, f))) {
			lbl := nth(1, f)
			if alHas(seen, lbl) {
				panic(alCat("FFI error: exported symbol ", alCat(alStr(lbl), " collides with an internal symbol")))
			} else {
				return xaObjA64CheckDupLabels(alTail(forms), watch, alPut(seen, lbl, true))
			}
		} else {
			return xaObjA64CheckDupLabels(alTail(forms), watch, seen)
		}
	}
}

// Insert the car of every (label . offset) pair (relocated .bss buffers) into map m as a key mapped to t.
func xaObjPairKeySet(pairs any, m any) any {
	if (pairs == nil) {
		return m
	} else {
		return xaObjPairKeySet(alTail(pairs), alPut(m, alHead(alHead(pairs)), true))
	}
}

// Index every `(lbl NAME)` of an AArch64 code/data form list into map m.
func xaObjA64LabelSet(forms any, m any) any {
	if (forms == nil) {
		return m
	} else {
		f := alHead(forms)
		return xaObjA64LabelSet(
			alTail(forms),
			func() any { if (pairp(f) && alEq(alHead(f), alSym("lbl"))) { return alPut(m, nth(1, f), true) }; return m }(),
		)
	}
}

// Drop `"rt_b_cons"` from a quote root list: static-quote DAGs unpack cons cells in `.bss` via `xa_qs_fix` instead.
// local
func xaObjDropConsRoot(rs any, acc any) any {
	if (rs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(rs), "rt_b_cons") {
		return xaObjDropConsRoot(alTail(rs), acc)
	} else {
		return xaObjDropConsRoot(alTail(rs), alCons(alHead(rs), acc))
	}
}

// Partition `(qid . datum)` quotes into `(eager . static)` for lazy static-quote DAG root scanning.
// local
func xaObjSplitQsQuos(quos any, eager any, static any) any {
	if (quos == nil) {
		return alCons(eager, static)
	} else {
		ent := alHead(quos)
		if alTruthy(xaQsStaticP(alTail(ent))) {
			return xaObjSplitQsQuos(alTail(quos), eager, alCons(ent, static))
		} else {
			return xaObjSplitQsQuos(alTail(quos), alCons(ent, eager), static)
		}
	}
}

// Runtime roots `xa_init_program` needs beyond the user module when `qs-p` offloads static pair quotes to the `.bss`
// DAG: eager quotes keep all roots while static quotes keep only atom initializers (f64, BigInt, symbol).
// local
func xaObjInitRtRootsQs(cmod any, f64P any, qsP any) any {
	if (!alTruthy(qsP)) {
		return xaObjInitRtRootsFor(cmod, f64P)
	} else {
		r0 := func() any { if (xaCmodXcmbigord(cmod) == nil) { return nil }; return []any{"rt_cstr_to_num"} }()
		sp := xaObjSplitQsQuos(xaCmodXcmquos(cmod), nil, nil)
		r1 := xaAirRtScanQuosRoots(alHead(sp), f64P, r0)
		sr := xaObjDropConsRoot(xaAirRtScanQuosRoots(alTail(sp), f64P, nil), nil)
		return xaAppendFast(sr, r1)
	}
}

// Runtime roots `xa_init_program` needs beyond the user module: `rt_cstr_to_num` for BigInt literals plus only the
// exact initializer helpers required by quoted constants (`xa-air-rt-scan-quos-roots`).
func xaObjInitRtRootsFor(cmod any, f64P any) any {
	r0 := func() any { if (xaCmodXcmbigord(cmod) == nil) { return nil }; return []any{"rt_cstr_to_num"} }()
	return xaAirRtScanQuosRoots(xaCmodXcmquos(cmod), f64P, r0)
}

// Default x86-64 wrapper for `xa-obj-init-rt-roots-for`.
func xaObjInitRtRoots(cmod any) any {
	return xaObjInitRtRootsFor(cmod, true)
}

// Resolve an export-c alien-fn symbol to its mangled AIR function label from fn-lbl-map.
func xaObjResolveFnLbl(fname any, fnLblMap any) any {
	k := stringDowncase(alStr(fname))
	hit := xaSbGet(k, fnLblMap)
	if (hit == nil) {
		panic(alCat("xa-compile-air-obj: export-c function label not found: ", k))
	} else {
		return alHead(alTail(hit))
	}
}

// Pick standalone C main entry label ("xa-cli-main" or "main") from fn-lbl-map, or nil if none defined.
func xaObjPickEntryLbl(fnLblMap any) any {
	h1 := xaSbGet("xa-cli-main", fnLblMap)
	if (!(h1 == nil)) {
		return alHead(alTail(h1))
	} else {
		h2 := xaSbGet("main", fnLblMap)
		if (!(h2 == nil)) {
			return alHead(alTail(h2))
		} else {
			return nil
		}
	}
}

// Compile a list of AIR-L functions to x86-64 peepholed IR lists for target descriptor td, threading cmod; checked
// builds re-check each peepholed function, since the post-emission check inside the backend precedes the peephole.
// local
func xaObjX64CompileFnsTdLoop(funcs any, fnLblMap any, dataMap any, cmod any, raTgt any, td any, checkP any, nogc any, nhrCtx any, fpre any, qsP any, acc any) any {
	if (funcs == nil) {
		return alCons(cmod, reverse(acc))
	} else {
		res := func() any {
			if alTruthy(fpre) {
				return xaBeX64CompileFnLegalized(
					xaBeX64LegalizeFpx(alHead(funcs), fpre, true),
					fnLblMap,
					dataMap,
					cmod,
					nil,
					checkP,
					raTgt,
					nil,
					td,
					nogc,
					nhrCtx,
					nil,
				)
			} else {
				return xaBeX64CompileFnTdNhr(
					alHead(funcs),
					fnLblMap,
					dataMap,
					cmod,
					nil,
					checkP,
					raTgt,
					td,
					nogc,
					nhrCtx,
				)
			}
		}()
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			pl := alTail(res)
			newMod := nth(1, pl)
			ir0 := xaPeepholeForMod(nth(0, pl), newMod)
			e := func() any { if alTruthy(checkP) { return xaBeX64FinalIrErr(xaAirFnName(alHead(funcs)), ir0, nth(2, pl)) }; return nil }()
			qsl := func() any { if alTruthy(qsP) { return xaQsNewLbls(xaCmodXcmquos(newMod), xaCmodXcmquos(cmod), newMod, nil) }; return nil }()
			ir := func() any { if (qsl == nil) { return ir0 }; return xaQsRewriteIr(ir0, qsl, nil) }()
			if alTruthy(e) {
				panic(e)
			} else {
				return xaObjX64CompileFnsTdLoop(
					alTail(funcs),
					fnLblMap,
					dataMap,
					xaCmodUpd(newMod, _code, nil),
					raTgt,
					td,
					checkP,
					nogc,
					nhrCtx,
					fpre,
					qsP,
					alCons(ir, acc),
				)
			}
		}
	}
}

// Compile a list of AIR-L functions to x86-64 IR for td, threading module-wide nogc and no-heap-regs facts.
func xaObjX64CompileFnsTd(funcs any, fnLblMap any, dataMap any, cmod any, raTgt any, td any, acc any) any {
	return xaObjX64CompileFnsTdIr(funcs, fnLblMap, dataMap, cmod, raTgt, td, nil, acc)
}

// Compile x86-64 user functions with optional backend IR checks.
func xaObjX64CompileFnsTdIr(funcs any, fnLblMap any, dataMap any, cmod any, raTgt any, td any, checkP any, acc any) any {
	qsP := alAnd(
		(!(td == nil)),
		func() any {
			return alAnd(xaTgtCoffP(td), func() any { return (!alTruthy(xaCmodSandboxP(cmod))) })
		},
	)
	return xaObjX64CompileFnsTdLoop(
		funcs,
		xaBeX64FpxLabelMap(fnLblMap),
		dataMap,
		cmod,
		raTgt,
		td,
		checkP,
		xaBeX64ComputeNogcFns(funcs),
		xaBeX64MkNhrCtx(funcs, raTgt),
		nil,
		qsP,
		acc,
	)
}

// Runtime object bodies inherit checked whole-runtime FP feature preconditions from the template shards.
func xaObjX64CompileRtTd(funcs any, fnLblMap any, dataMap any, cmod any, raTgt any, td any) any {
	return xaObjX64CompileFnsTdLoop(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		raTgt,
		td,
		nil,
		xaBeX64ComputeNogcFns(funcs),
		xaBeX64MkNhrCtx(funcs, raTgt),
		xaBeX64FpxUserTable(),
		nil,
		nil,
	)
}

// Compile a list of AIR-L functions to x86-64 peepholed IR lists, threading cmod.
func xaObjX64CompileFns(funcs any, fnLblMap any, dataMap any, cmod any, acc any) any {
	return xaObjX64CompileFnsTd(funcs, fnLblMap, dataMap, cmod, xaAirRaTargetX64(), nil, acc)
}

// Flatten a list of IR instruction lists into one forward IR list tail-recursively.
func xaObjFlattenIrsRev(irs any, acc any) any {
	if (irs == nil) {
		return reverse(acc)
	} else {
		return xaObjFlattenIrsRev(alTail(irs), xaRevPrepend(alHead(irs), acc))
	}
}

// Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map and target td.
func xaObjX64EmitTrampsTd(exps any, libPfx any, td any, fnLblMap any, acc any) any {
	if (exps == nil) {
		return xaObjFlattenIrsRev(reverse(acc), nil)
	} else {
		d := alHead(exps)
		flbl := xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap)
		tir := xaBeX64EmitExportCTrampLblTd(d, libPfx, flbl, td)
		return xaObjX64EmitTrampsTd(alTail(exps), libPfx, td, fnLblMap, alCons(tir, acc))
	}
}

// Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
func xaObjX64EmitTramps(exps any, libPfx any, fnLblMap any, acc any) any {
	return xaObjX64EmitTrampsTd(exps, libPfx, nil, fnLblMap, acc)
}

// Emit a GC-scannable 2-root prologue for tc-r15 mode (pushing tagged nil in slot -32 to preserve -40-slot*8 offsets).
// A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
func xaObjX64ProR15(nslots any, acc any) any {
	_n := xaFrameSlotsCheck(nslots)
	buf := xaAsm(acc, push(5))
	buf_2 := xaAsm(buf, movRr(5, 4))
	buf_3 := xaAsm(buf_2, pushI(nslots))
	buf_4 := xaAsm(buf_3, push(3))
	buf_5 := xaAsm(buf_4, push(14))
	buf_6 := xaAsm(buf_5, pushI(7))
	return xaRtProSlots((nslots - 3), buf_6)
}

// Emit a 2-root epilogue for tc-r15 mode restoring r14/rbx/rsp/rbp without touching r15.
func xaObjX64EpiR15(acc any) any {
	return xaAsm(acc, movRm(14, 5, -24), movRm(3, 5, -16), movRr(4, 5), pop(5), ret())
}

// Emit x86-64 xa_init_program IR over explicit emission-ordered quotes `rquos` for relocatable object builds.
func xaObjX64InitProgramIrFor(qmod0 any, rquos any, topFn any, tcR15P any) any {
	initregs := func() any { if alTruthy(tcR15P) { return []any{3, 14} }; return []any{3, 14, 15} }()
	ctx0 := makeXaFnctx("", "", nil, nil, 0, 0, nil, nil, nil, nil, nil, initregs, 0, nil)
	rq := xaInitQuotesLoop(rquos, ctx0, qmod0)
	ctx2 := alHead(rq)
	qmod1 := alTail(rq)
	quocode := reverse(xaCmodXcmcode(qmod1))
	smod2 := xaCmodUpd(qmod1, _code, nil)
	objpfx := xaCmodXcmobjpfx(smod2)
	nslots0 := (3 + xaFnctxXfcmaxslot(ctx2))
	nslots := func() any { if ((nslots0 & 1) == 0) { return alWrap((nslots0 + 1)) }; return nslots0 }()
	buf := xaAsm(nil, label("xa_init_program"))
	buf_2 := func() any { if alTruthy(tcR15P) { return xaObjX64ProR15(nslots, buf) }; return xaRtProWith(nslots, 0, buf) }()
	buf_3 := xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, buf_2)
	buf_4 := xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, buf_3)
	buf_5 := xaRevPrepend(quocode, buf_4)
	buf_6 := xaAsm(buf_5, call("rt_freeze_const_globals"))
	topcode := func() any { if (xaCmodXcmtops(smod2) == nil) { return nil }; return xaAsm(nil, call(alCat("xfn_", topFn))) }()
	tpr := xaEmitInitTopcode(topcode, true, smod2, buf_6)
	smod2b := alTail(tpr)
	buf_7 := func() any { if alTruthy(tcR15P) { return xaObjX64EpiR15(alHead(tpr)) }; return xaRtEpiOnto(alHead(tpr)) }()
	opt := xaPeepholeForMod(reverse(buf_7), smod2b)
	return alCons(xaCmodUpd(smod2b, _code, nil), opt)
}

// Emit x86-64 xa_init_program IR list for relocatable object builds with optional tc-r15 2-root mode.
func xaObjX64InitProgramIrOpts(cmod any, topFn any, tcR15P any) any {
	qmod0 := xaCmodUpd(cmod, _code, nil, _cold, nil)
	return xaObjX64InitProgramIrFor(qmod0, reverse(xaCmodXcmquos(qmod0)), topFn, tcR15P)
}

// Emit x86-64 xa_init_program IR list for relocatable object builds, returning (cmod . ir-list).
func xaObjX64InitProgramIr(cmod any, topFn any) any {
	return xaObjX64InitProgramIrOpts(cmod, topFn, nil)
}

// Index all defined labels in normalized x86-64 IR into a map.
func xaObjX64CollectDefs(insts any, m any) any {
	if (insts == nil) {
		return m
	} else {
		ins := alHead(insts)
		if (pairp(ins) && (alHead(ins) == 0)) {
			return xaObjX64CollectDefs(alTail(insts), alPut(m, nth(1, ins), true))
		} else {
			return xaObjX64CollectDefs(alTail(insts), m)
		}
	}
}

// Scan normalized x86-64 code IR for external undefined symbol references not in def-m.
func xaObjX64CollectExts(insts any, defM any, seen any, acc any) any {
	if (insts == nil) {
		return reverse(acc)
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		lbl := func() any {
			if ((op == 7) || (op == 9)) {
				return nth(1, ins)
			} else if ((op == 15) || (op == 16)) {
				return nth(2, ins)
			} else if (op == 17) {
				return nth(1, ins)
			} else {
				return nil
			}
		}()
		if (stringp(lbl) && (alGet(defM, lbl) == nil) && (alGet(seen, lbl) == nil)) {
			return xaObjX64CollectExts(alTail(insts), defM, alPut(seen, lbl, true), alCons(lbl, acc))
		} else {
			return xaObjX64CollectExts(alTail(insts), defM, seen, acc)
		}
	}
}

// Compile a list of AIR-L functions to AArch64 IR lists for tgt-desc, threading cmod.
func xaObjA64CompileFns(funcs any, fnLblMap any, dataMap any, cmod any, raTgt any, acc any) any {
	return xaObjA64CompileFnsNhr(funcs, fnLblMap, dataMap, cmod, raTgt, nil, nil, acc)
}

// `xa-obj-a64-compile-fns` with AArch64 no-heap-regs facts `nhr` (a module map from `xa-be-a64-user-nhr-fns`, or nil).
func xaObjA64CompileFnsNhr(funcs any, fnLblMap any, dataMap any, cmod any, raTgt any, nhr any, checkP any, acc any) any {
	if (funcs == nil) {
		return alCons(cmod, reverse(acc))
	} else {
		res := xaBeA64CompileFnWithTgtSvNhr(
			alHead(funcs),
			fnLblMap,
			dataMap,
			cmod,
			nil,
			checkP,
			raTgt,
			nil,
			nhr,
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			pl := alTail(res)
			ir := nth(0, pl)
			ncmod := xaBeA64CmodResetCode(nth(1, pl))
			return xaObjA64CompileFnsNhr(
				alTail(funcs),
				fnLblMap,
				dataMap,
				ncmod,
				raTgt,
				nhr,
				checkP,
				alCons(ir, acc),
			)
		}
	}
}

// Emit AArch64 export-c trampolines with shared TC save/restore helpers, optionally adding a verified leaf entry.
func xaObjA64EmitTrampsIndexedLoop(exps any, libPfx any, tgtDesc any, fnLblMap any, libP any, idx any, lseP any, outP any, acc any) any {
	if (exps == nil) {
		base := xaObjFlattenIrsRev(reverse(acc), nil)
		if alTruthy(outP) {
			return xaAppendFast(base, xaBeA64TrampSharedHelpers())
		} else {
			return base
		}
	} else {
		d := alHead(exps)
		flbl := xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap)
		tir := xaBeA64EmitExportCTrampLblOptsLseOut(d, libPfx, tgtDesc, flbl, libP, lseP, outP)
		return xaObjA64EmitTrampsIndexedLoop(
			alTail(exps),
			libPfx,
			tgtDesc,
			fnLblMap,
			libP,
			idx,
			lseP,
			outP,
			alCons(xaBeA64LeafTrampTd(d, flbl, idx, tir, tgtDesc), acc),
		)
	}
}

// Emit AArch64 export-c trampolines, optionally replacing the entry with a verified leaf and outlining shared TC helpers.
func xaObjA64EmitTrampsIndexed(exps any, libPfx any, tgtDesc any, fnLblMap any, libP any, idx any, lseP any, acc any) any {
	return xaObjA64EmitTrampsIndexedLoop(
		exps,
		libPfx,
		tgtDesc,
		fnLblMap,
		libP,
		idx,
		lseP,
		pairp(exps),
		acc,
	)
}

// Preserve the general entry at call sites without matched AIR and MIR bodies.
func xaObjA64EmitTrampsOpts(exps any, libPfx any, tgtDesc any, fnLblMap any, libP any, acc any) any {
	return xaObjA64EmitTrampsIndexed(
		exps,
		libPfx,
		tgtDesc,
		fnLblMap,
		libP,
		nil,
		((!(tgtDesc == nil)) &&
			(alEqual(xaTgtOs(tgtDesc), "darwin") || alEqual(xaTgtOs(tgtDesc), "ios-sim"))),
		acc,
	)
}

// Emit AArch64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
func xaObjA64EmitTramps(exps any, libPfx any, tgtDesc any, fnLblMap any, acc any) any {
	return xaObjA64EmitTrampsOpts(exps, libPfx, tgtDesc, fnLblMap, true, acc)
}

// Report whether an AIR function list defines the routine named nm (used to detect the Apple pthread trampoline
// placeholder that the runtime shaker kept because rt_pal_thread_spawn_tc is reachable).
func xaObjA64HasFnP(fns any, nm any) any {
	if (fns == nil) {
		return nil
	} else if alEqual(xaAirFnName(alHead(fns)), nm) {
		return true
	} else {
		return xaObjA64HasFnP(alTail(fns), nm)
	}
}

// Apple and Android objects (pthread-p): replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
// machine-level trampoline (x28/x27/x26 setup, terminated frame chain, [tc+192] release store, zero TPIDR_EL0 writes).
// Returns (rt-fns . extra-tramp-ir); objects that never start a thread keep their runtime list and get no extra IR.
func xaObjA64ApplePthreadSwap(pthreadP any, fns any) any {
	if (alTruthy(pthreadP) && alTruthy(xaObjA64HasFnP(fns, "rt_pal_pthread_trampoline"))) {
		return alCons(xaAirRtPalDropFallbackTramp(fns, nil), xaAirRtPalA64PthreadTrampIr())
	} else {
		return alCons(fns, nil)
	}
}

// x86-64 Android (tc-r15) objects: replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
// machine-level tc-r15 trampoline (r15/r12/r13 setup, terminated frame, [tc+192] store, zero %gs/arch_prctl).
// Returns (rt-fns . extra-tramp-ir); other x86-64 objects keep their runtime list unchanged and get no extra IR.
func xaObjX64AndroidPthreadSwap(androidP any, fns any) any {
	if (alTruthy(androidP) && alTruthy(xaObjA64HasFnP(fns, "rt_pal_pthread_trampoline"))) {
		return alCons(xaAirRtPalDropFallbackTramp(fns, nil), xaAirRtPalX64PthreadTrampIr())
	} else {
		return alCons(fns, nil)
	}
}

// Add the runtime routines the Darwin C main (xa-be-a64-emit-darwin-main) calls beyond the stock --out-obj roots
// (rt_sigaction_ign_pipe) to roots for Apple executables; libraries and non-Apple objects keep roots unchanged.
func xaObjA64DarwinMainRoots(appleP any, libP any, roots any) any {
	if (alTruthy(appleP) && (!alTruthy(libP))) {
		return alCons("rt_sigaction_ign_pipe", roots)
	} else {
		return roots
	}
}

// Strip Linux-only rt_clone_thread (containing svc 0 and msr-tpidr) from xa-be-a64-tramp-core-ir on Apple targets.
func xaObjA64StripCloneLoop(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ir), []any{alSym("lbl"), "rt_clone_thread"}) {
		return reverse(alCons([]any{alSym("ret")}, alCons([]any{alSym("movn"), 0, 0, 0}, alCons([]any{alSym("lbl"), "rt_clone_thread"}, acc))))
	} else {
		return xaObjA64StripCloneLoop(alTail(ir), alCons(alHead(ir), acc))
	}
}

// Return shaken AArch64 object trampolines omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, and sandbox paths.
func xaObjA64RtTrampsShaken(stripCloneP any, ffiP any, usesJitP any, gcRtP any, refM any, shaniP any, crc32cP any, cpuDetP any) any {
	gcP := alOr(
		usesJitP,
		func() any {
			return alOr(gcRtP, func() any { return xaSbHasP("rt_gc_entry", refM) })
		},
	)
	tguardP := alOr(
		usesJitP,
		func() any {
			return alOr(xaSbHasP("rt_tail_guard", refM), func() any { return xaSbHasP("rt_tail_guard_chk", refM) })
		},
	)
	cvecP := alOr(usesJitP, func() any { return xaSbHasP("rt_call_clo_vec", refM) })
	cloneP := alOr(usesJitP, func() any { return xaSbHasP("rt_clone_thread", refM) })
	tryP := alOr(
		usesJitP,
		func() any {
			return alOr(xaSbHasP("rt_b_xa_try", refM), func() any { return xaSbHasP("rt_try_catch", refM) })
		},
	)
	catchP := alOr(
		xaSbHasP("rt_catch_barrier", refM),
		func() any {
			return alOr(xaSbHasP("rt_unwind_return", refM), func() any { return xaSbHasP("rt_bad_ret", refM) })
		},
	)
	sbljP := alOr(
		usesJitP,
		func() any {
			return alOr(
				tryP,
				func() any {
					return alOr(
						ffiP,
						func() any {
							return alOr(
								xaSbHasP("rt_sb_longjmp", refM),
								func() any {
									return xaSbHasP("rt_jit_invoke_tramp", refM)
								},
							)
						},
					)
				},
			)
		},
	)
	return xaAppendFast(
		xaBeA64TrampCoreIrShaken(gcP, tguardP, cvecP, cloneP, stripCloneP),
		xaAppendFast(
			func() any {
				if alTruthy(tryP) {
					return xaBeA64TrampTryIrOpts(ffiP)
				} else if alTruthy(catchP) {
					return xaBeA64TrampCatchOnlyIr()
				} else {
					return nil
				}
			}(),
			func() any { if alTruthy(usesJitP) { return xaBeA64TrampSbIrOptsCpu(shaniP, crc32cP, cpuDetP) }; return xaBeA64TrampSbRawIr(sbljP, shaniP, crc32cP, cpuDetP) }(),
		),
	)
}

// Return AArch64 runtime trampolines without Linux `_start`, omitting unused SHA-256, CRC32C, and CPU-detect leaves.
func xaObjA64RtTrampsOpts(stripCloneP any, ffiP any, shaniP any, crc32cP any, cpuDetP any) any {
	core := func() any { if alTruthy(stripCloneP) { return xaObjA64StripCloneLoop(xaBeA64TrampCoreIr(), nil) }; return xaBeA64TrampCoreIr() }()
	return xaAppendFast(
		core,
		xaAppendFast(xaBeA64TrampTryIrOpts(ffiP), xaBeA64TrampSbIrOptsCpu(shaniP, crc32cP, cpuDetP)),
	)
}

// Return AArch64 runtime trampolines without Linux _start; strip-clone-p (Apple, Android) replaces rt_clone_thread with
// a -1 stub (zero svc on Apple, no TPIDR_EL0 write on Android). ffi-p selects the try trampoline that also unwinds
// c-str FFI buffers when a try catches a trap.
func xaObjA64RtTramps(stripCloneP any, ffiP any) any {
	return xaObjA64RtTrampsOpts(stripCloneP, ffiP, true, true, true)
}

// Convert frozen callback param descriptors `(name ty)` to dotted `(name . ty)` pairs for x86-64 trampolines.
func xaObjNormCbParamsLoop(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pair := func() any {
			if (!pairp(p)) {
				return alCons("a", p)
			} else if (pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
				return alCons(alHead(p), alHead(alTail(p)))
			} else {
				return p
			}
		}()
		return xaObjNormCbParamsLoop(alTail(ps), alCons(pair, acc))
	}
}

// Normalize frozen `xa-ffi-collect-callbacks` descriptors so `xa-be-x64-emit-callback-tramps` receives `(name . ty)` params.
func xaObjNormCbsForX64Loop(cbs any, acc any) any {
	if (cbs == nil) {
		return reverse(acc)
	} else {
		cb := alHead(cbs)
		return xaObjNormCbsForX64Loop(
			alTail(cbs),
			alCons([]any{nth(0, cb), nth(1, cb), xaObjNormCbParamsLoop(nth(2, cb), nil), nth(3, cb)}, acc),
		)
	}
}

// Return t when a standalone (non --lib) object defines export-c or ffi-callback entries needing the main-TC anchor.
func xaObjSaAnchorP(libP any, exps any, cbs any) any {
	return ((!alTruthy(libP)) && (pairp(exps) || pairp(cbs)))
}

// Return ir with the instruction list ins spliced right after the first instruction equal to pat (error if absent).
func xaObjIrInsertAfter(ir any, pat any, ins any, acc any) any {
	if (ir == nil) {
		panic("xa-obj-ir-insert-after: anchor instruction not found")
	} else if alEqual(alHead(ir), pat) {
		return xaRevPrepend(alCons(alHead(ir), acc), xaAppendFast(ins, alTail(ir)))
	} else {
		return xaObjIrInsertAfter(alTail(ir), pat, ins, alCons(alHead(ir), acc))
	}
}

// Emit minimal standalone `rt_lib_enter` stub for x86-64 non-`--lib` objects that define export-c or callback entries.
// Delegates tc-r15/Win64 and SysV stubs to `xa_be_x64.aln` helpers.
func xaObjX64StandaloneCbEnterIr(tcR15P any) any {
	if alTruthy(tcR15P) {
		return xaBeX64StandaloneCbEnterTcr15Ir()
	} else {
		return xaBeX64StandaloneCbEnterSysvIr()
	}
}

// Zero-initialized 8-byte-aligned standalone main-TC anchor and live-thread list slots (x86-64 IR data forms).
func xaObjX64SaAnchorData() any {
	return []any{
		[]any{50},
		[]any{0, "rt_sa_main_tc"},
		[]any{46, 0},
		[]any{0, "rt_sa_main_sp_hi"},
		[]any{46, 0},
		[]any{0, "rt_sa_thr_lock"},
		[]any{46, 0},
		[]any{0, "rt_sa_thr_head"},
		[]any{46, 0},
	}
}

// Zero-initialized 8-byte-aligned standalone main-TC anchor slots (AArch64 data forms).
func xaObjA64SaAnchorData() any {
	return []any{
		[]any{alSym("align8")},
		[]any{alSym("lbl"), "rt_sa_main_tc"},
		[]any{alSym("u64"), 0},
		[]any{alSym("lbl"), "rt_sa_main_sp_hi"},
		[]any{alSym("u64"), 0},
	}
}

// Register the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and the C main frame rsp right after rt_init_main_tc.
func xaObjX64SaAnchorMain(mainIr any, tcR15P any) any {
	return xaObjIrInsertAfter(mainIr, []any{9, "rt_init_main_tc"}, xaBeX64SaAnchorIns(tcR15P), nil)
}

// Register the main TC (x28) and the C main frame sp as the standalone anchor right after rt_init_main_tc (AArch64).
func xaObjA64SaAnchorMain(mainIr any) any {
	return xaObjIrInsertAfter(
		mainIr,
		[]any{alSym("bl"), "rt_init_main_tc"},
		[]any{
			[]any{alSym("adr-str-x"), 28, 16, "rt_sa_main_tc"},
			[]any{alSym("add-i"), 17, 31, 0},
			[]any{alSym("adr-str-x"), 17, 16, "rt_sa_main_sp_hi"},
		},
		nil,
	)
}

// Collect distinct `rt_*` symbol references from an x86-64 IR list (call/jmp/jcc/rip-rel operands).
// local
func xaObjX64IrRtRefs(insts any, seen any, acc any) any {
	if (insts == nil) {
		return alCons(seen, acc)
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		lbl := func() any {
			if ((op == 7) || (op == 9) || (op == 17)) {
				return nth(1, ins)
			} else if ((op == 5) || (op == 15) || (op == 16)) {
				return nth(2, ins)
			} else {
				return nil
			}
		}()
		if (stringp(lbl) && alTruthy(stringEqAt(lbl, 0, "rt_")) && (alGet(seen, lbl) == nil)) {
			return xaObjX64IrRtRefs(alTail(insts), alPut(seen, lbl, true), alCons(lbl, acc))
		} else {
			return xaObjX64IrRtRefs(alTail(insts), seen, acc)
		}
	}
}

// Collect distinct `rt_*` symbol references across a list of x86-64 IR lists.
// local
func xaObjX64IrsRtRefs(irs any, seen any, acc any) any {
	if (irs == nil) {
		return acc
	} else {
		r := xaObjX64IrRtRefs(alHead(irs), seen, acc)
		return xaObjX64IrsRtRefs(alTail(irs), alHead(r), alTail(r))
	}
}

// Collect distinct `rt_*` symbol references from an AArch64 IR instruction list (inspecting every string operand).
// local
func xaObjA64FormRtRefs(xs any, seen any, acc any) any {
	if (xs == nil) {
		return alCons(seen, acc)
	} else {
		a := alHead(xs)
		if (stringp(a) && alTruthy(stringEqAt(a, 0, "rt_")) && (alGet(seen, a) == nil)) {
			return xaObjA64FormRtRefs(alTail(xs), alPut(seen, a, true), alCons(a, acc))
		} else {
			return xaObjA64FormRtRefs(alTail(xs), seen, acc)
		}
	}
}

// Scan one AArch64 IR list for `rt_*` symbol references, skipping `(lbl ...)` definitions.
// local
func xaObjA64IrRtRefs(forms any, seen any, acc any) any {
	if (forms == nil) {
		return alCons(seen, acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && (!(alEq(alHead(f), alSym("lbl"))))) {
			r := xaObjA64FormRtRefs(alTail(f), seen, acc)
			return xaObjA64IrRtRefs(alTail(forms), alHead(r), alTail(r))
		} else {
			return xaObjA64IrRtRefs(alTail(forms), seen, acc)
		}
	}
}

// Collect distinct `rt_*` symbol references across a list of AArch64 IR lists.
// local
func xaObjA64IrsRtRefs(irs any, seen any, acc any) any {
	if (irs == nil) {
		return acc
	} else {
		r := xaObjA64IrRtRefs(alHead(irs), seen, acc)
		return xaObjA64IrsRtRefs(alTail(irs), alHead(r), alTail(r))
	}
}

// Collect external runtime references from user and runtime modules for conditional x86-64 leaf emission.
// local
func xaObjX64RtRefs(lmod any, rtMod any) any {
	return xaAirRtShakeScanModFns(xaAirModFuncs(rtMod), xaAirRtShakeScanModFns(xaAirModFuncs(lmod), nil))
}

// Accumulate `(all-val-p . ffi-flt-p)` flags from one FFI type descriptor `ty`.
// local
func xaObjFfiTyStep(ty any, st any) any {
	s := func() any { if stringp(ty) { return ty }; return alStr(ty) }()
	if (alEqual(s, "val") || alEqual(s, "any")) {
		return alCons(true, true)
	} else if (alEqual(s, "f64") || alEqual(s, "f32")) {
		return alCons(alHead(st), true)
	} else {
		return st
	}
}

// Scan an FFI param list `((name . ty) ...)` or `((name ty) ...)` for raw `val` or float types.
// local
func xaObjFfiParamsFlags(ps any, st any) any {
	if (ps == nil) {
		return st
	} else {
		p := alHead(ps)
		ty := func() any {
			if (!pairp(p)) {
				return p
			} else if (pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
				return alHead(alTail(p))
			} else {
				return alTail(p)
			}
		}()
		return xaObjFfiParamsFlags(alTail(ps), xaObjFfiTyStep(ty, st))
	}
}

// Scan `export-c`, `extern-c`, and `ffi-callback` boundaries for raw `val` or float inputs entering Alien code.
// local
func xaObjFfiExpsFlags(exps any, st any) any {
	if (exps == nil) {
		return st
	} else {
		return xaObjFfiExpsFlags(alTail(exps), xaObjFfiParamsFlags(xaFfiExpParams(alHead(exps)), st))
	}
}

// Scan `extern-c` return types for raw `val` or float values produced by foreign C functions.
// local
func xaObjFfiExtsFlags(exts any, st any) any {
	if (exts == nil) {
		return st
	} else {
		return xaObjFfiExtsFlags(alTail(exts), xaObjFfiTyStep(xaFfiExtRet(alHead(exts)), st))
	}
}

// Scan `ffi-callback` parameter lists for raw `val` or float values passed in by foreign C callers.
// local
func xaObjFfiCbsFlags(cbs any, st any) any {
	if (cbs == nil) {
		return st
	} else {
		return xaObjFfiCbsFlags(alTail(cbs), xaObjFfiParamsFlags(nth(2, alHead(cbs)), st))
	}
}

// Return `(all-val-p . ffi-flt-p)` across all FFI entry boundaries (`exps`, `exts`, `cbs`).
// local
func xaObjFfiTyFlags(exps any, exts any, cbs any) any {
	return xaObjFfiCbsFlags(cbs, xaObjFfiExtsFlags(exts, xaObjFfiExpsFlags(exps, alCons(nil, nil))))
}

// Insert every string operand of list `xs` into reference map `m`.
// local
func xaObjAddStrOps(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		a := alHead(xs)
		return xaObjAddStrOps(
			alTail(xs),
			func() any { if stringp(a) { return xaSbPut(a, true, m) }; return m }(),
		)
	}
}

// Collect all string label references from normalized x86-64 IR `insts` (skipping label definitions and raw byte/data payloads).
// local
func xaObjX64CollectRefLbls(insts any, m any) any {
	if (insts == nil) {
		return m
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if (alEq(op, 0) ||
			alEq(op, alSym("label")) ||
			alEq(op, 46) ||
			alEq(op, 48) ||
			alEq(op, 49) ||
			alEq(op, 50) ||
			alEq(op, 51)) {
			return xaObjX64CollectRefLbls(alTail(insts), m)
		} else if pairp(ins) {
			return xaObjX64CollectRefLbls(alTail(insts), xaObjAddStrOps(alTail(ins), m))
		} else {
			return xaObjX64CollectRefLbls(alTail(insts), m)
		}
	}
}

// Collect all string label references across a list of x86-64 IR lists.
// local
func xaObjX64IrsCollectRefLbls(irs any, m any) any {
	if (irs == nil) {
		return m
	} else {
		return xaObjX64IrsCollectRefLbls(alTail(irs), xaObjX64CollectRefLbls(alHead(irs), m))
	}
}

// Collect all string label references from AArch64 IR or data forms (skipping `lbl`/`bytes`/`u64`/`zeros`/`align*`).
// local
func xaObjA64CollectRefLbls(forms any, m any) any {
	if (forms == nil) {
		return m
	} else {
		f := alHead(forms)
		op := func() any { if pairp(f) { return alHead(f) }; return nil }()
		if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("bytes")) ||
			alEq(op, alSym("u64")) ||
			alEq(op, alSym("zeros")) ||
			alEq(op, alSym("align8")) ||
			alEq(op, alSym("align16"))) {
			return xaObjA64CollectRefLbls(alTail(forms), m)
		} else if pairp(f) {
			return xaObjA64CollectRefLbls(alTail(forms), xaObjAddStrOps(alTail(f), m))
		} else {
			return xaObjA64CollectRefLbls(alTail(forms), m)
		}
	}
}

// Collect all string label references across a list of AArch64 IR lists.
// local
func xaObjA64IrsCollectRefLbls(irs any, m any) any {
	if (irs == nil) {
		return m
	} else {
		return xaObjA64IrsCollectRefLbls(alTail(irs), xaObjA64CollectRefLbls(alHead(irs), m))
	}
}

// Shake normalized x86-64 PAL `.data` directives down to blocks whose label is referenced in `live-lbls`.
// local
func xaObjX64ShakePalData(xs any, liveLbls any, keep any, pendAlign any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		op := func() any { if pairp(it) { return alHead(it) }; return -1 }()
		if (alEq(op, 50) || alEq(op, 51)) {
			return xaObjX64ShakePalData(alTail(xs), liveLbls, keep, it, acc)
		} else if (alEq(op, 0) || alEq(op, alSym("label"))) {
			if alTruthy(xaSbHasP(nth(1, it), liveLbls)) {
				a1 := func() any { if (pendAlign == nil) { return acc }; return alCons(pendAlign, acc) }()
				return xaObjX64ShakePalData(alTail(xs), liveLbls, true, nil, alCons(it, a1))
			} else {
				return xaObjX64ShakePalData(alTail(xs), liveLbls, nil, nil, acc)
			}
		} else if alTruthy(keep) {
			return xaObjX64ShakePalData(alTail(xs), liveLbls, true, pendAlign, alCons(it, acc))
		} else {
			return xaObjX64ShakePalData(alTail(xs), liveLbls, nil, pendAlign, acc)
		}
	}
}

// True when an AArch64 runtime `.data` label is pinned or referenced in `live-lbls`.
// local
func xaObjA64RtDataKeepP(nm any, liveLbls any) any {
	return alOr(
		xaSbHasP(nm, liveLbls),
		func() any {
			return alOr(
				stringEqAt(nm, 0, "rt_clo_"),
				func() any {
					return alOr(
						stringEqAt(nm, 0, "rt_jsym_"),
						func() any {
							return (alEqual(nm, "rt_jit_symtab") || alEqual(nm, "rt_jit_symtab_end"))
						},
					)
				},
			)
		},
	)
}

// Shake AArch64 runtime `.data` + PAL `.data` forms by `live-lbls`, preserving GC root and core scalar spans.
// local
func xaObjA64ShakeRtDataLoop(xs any, liveLbls any, pin any, keep any, pendAlign any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		op := func() any { if pairp(it) { return alHead(it) }; return nil }()
		if (alEq(op, alSym("align8")) || alEq(op, alSym("align16"))) {
			return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, pin, keep, it, acc)
		} else if alEq(op, alSym("lbl")) {
			nm := nth(1, it)
			accA := func() any { if (pendAlign == nil) { return acc }; return alCons(pendAlign, acc) }()
			if alEq(pin, alSym("roots")) {
				if alEqual(nm, "rt_static_roots_end") {
					return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, true, nil, alCons(it, accA))
				} else {
					return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("roots"), true, nil, alCons(it, accA))
				}
			} else if alEq(pin, alSym("semi")) {
				if alEqual(nm, "rt_semi_size") {
					return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, true, nil, alCons(it, accA))
				} else {
					return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("semi"), true, nil, alCons(it, accA))
				}
			} else if (alEqual(nm, "a64_static_roots_start") || alEqual(nm, "rt_static_roots_start")) {
				return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("roots"), true, nil, alCons(it, accA))
			} else if alEqual(nm, "rt_cli_argc") {
				return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, alSym("semi"), true, nil, alCons(it, accA))
			} else if alTruthy(xaObjA64RtDataKeepP(nm, liveLbls)) {
				return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, true, nil, alCons(it, accA))
			} else {
				return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, nil, nil, nil, acc)
			}
		} else if alTruthy(keep) {
			return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, pin, true, pendAlign, alCons(it, acc))
		} else {
			return xaObjA64ShakeRtDataLoop(alTail(xs), liveLbls, pin, nil, pendAlign, acc)
		}
	}
}

// Emit 1-instruction x86-64 jump stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
// local
func xaObjX64CompactStubsLive(alts any, rtFns any, refM any, seen any, acc any) any {
	if (alts == nil) {
		return reverse(acc)
	} else {
		edge := alHead(alts)
		orig := alHead(edge)
		alt := alTail(edge)
		emitP := alAnd(
			(!(alTruthy(xaSbHasP(orig, seen)))),
			func() any {
				return alAnd(
					xaSbHasP(orig, refM),
					func() any {
						return alAnd(
							xaObjA64HasFnP(rtFns, alt),
							func() any {
								return (!(alTruthy(xaObjA64HasFnP(rtFns, orig))))
							},
						)
					},
				)
			},
		)
		next := func() any { if alTruthy(emitP) { return xaAsm(acc, label(orig), jmp(alt)) }; return acc }()
		seen1 := func() any { if alTruthy(emitP) { return xaSbPut(orig, true, seen) }; return seen }()
		return xaObjX64CompactStubsLive(alTail(alts), rtFns, refM, seen1, next)
	}
}

// Emit 1-instruction AArch64 branch stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
// local
func xaObjA64CompactStubsLive(alts any, rtFns any, refM any, seen any, acc any) any {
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
					xaSbHasP(orig, refM),
					func() any {
						return alAnd(
							xaObjA64HasFnP(rtFns, alt),
							func() any {
								return (!(alTruthy(xaObjA64HasFnP(rtFns, orig))))
							},
						)
					},
				)
			},
		)
		next := func() any { if alTruthy(emitP) { return alCons([]any{alSym("lbl"), orig}, alCons([]any{alSym("b"), alt}, acc)) }; return acc }()
		seen1 := func() any { if alTruthy(emitP) { return xaSbPut(orig, true, seen) }; return seen }()
		return xaObjA64CompactStubsLive(alTail(alts), rtFns, refM, seen1, next)
	}
}

// True when any `(impl ...)` arm in `arms` names `"static"` (differs between static ELF and Linux .o).
// local
func xaObjX64ImplStaticArmP(arms any) any {
	if (arms == nil) {
		return nil
	} else if (pairp(alHead(arms)) &&
		symbolp(alHead(alHead(arms))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(arms)))), "static")) {
		return true
	} else {
		return xaObjX64ImplStaticArmP(alTail(arms))
	}
}

// True when raw routine S-expression stack `stk` contains any `(impl ... (static ...))` arm.
// local
func xaObjX64HasStaticImplP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaObjX64HasStaticImplP(rem)
		} else if (symbolp(alHead(x)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "impl") &&
			alTruthy(xaObjX64ImplStaticArmP(alTail(x)))) {
			return true
		} else {
			return xaObjX64HasStaticImplP(alCons(alHead(x), alCons(alTail(x), rem)))
		}
	}
}

// Partition shaken raw routines into template-linkable start offsets (no `(static ...)` impl arm) and live forms.
// local
func xaObjX64SplitTmplRforms(rforms any, tmpl any, cmod any, keptM any, tmplRev any, liveRev any) any {
	if (rforms == nil) {
		return []any{keptM, reverse(tmplRev), reverse(liveRev)}
	} else {
		f := alHead(rforms)
		nm := xaAirRtRoutineName(f)
		km1 := xaSbPut(nm, true, keptM)
		st := func() any { if alTruthy(xaObjX64HasStaticImplP([]any{f})) { return nil }; return xaAirM4bTmplFind(tmpl, nm, cmod) }()
		if (!(st == nil)) {
			return xaObjX64SplitTmplRforms(alTail(rforms), tmpl, cmod, km1, alCons(st, tmplRev), liveRev)
		} else {
			return xaObjX64SplitTmplRforms(alTail(rforms), tmpl, cmod, km1, tmplRev, alCons(f, liveRev))
		}
	}
}

// Collect all label strings referenced by deferred rel32 entries in a template code accumulator `cacc`.
// local
func xaObjX64CaccRefLbls(cacc any, m any) any {
	if (cacc == nil) {
		return m
	} else {
		el := alHead(cacc)
		return xaObjX64CaccRefLbls(
			alTail(cacc),
			func() any { if pairp(el) { return alPut(m, alHead(el), true) }; return m }(),
		)
	}
}

// Scan forward template code accumulator `cacc` for undefined external symbol references not in `def-m`.
// local
func xaObjX64CaccCollectExts(cacc any, defM any, seen any, acc any) any {
	if (cacc == nil) {
		return reverse(acc)
	} else {
		el := alHead(cacc)
		if (pairp(el) &&
			stringp(alHead(el)) &&
			(alGet(defM, alHead(el)) == nil) &&
			(alGet(seen, alHead(el)) == nil)) {
			return xaObjX64CaccCollectExts(
				alTail(cacc),
				defM,
				alPut(seen, alHead(el), true),
				alCons(alHead(el), acc),
			)
		} else {
			return xaObjX64CaccCollectExts(alTail(cacc), defM, seen, acc)
		}
	}
}

// Check template-defined labels `sdefs` (`(lbl . off)`) against exported symbol watch set `watch`.
// local
func xaObjX64SdefsCheckDup(sdefs any, watch any, seen any) any {
	if (sdefs == nil) {
		return seen
	} else {
		lbl := alHead(alHead(sdefs))
		if alHas(watch, lbl) {
			if alHas(seen, lbl) {
				panic(alCat("FFI error: exported symbol ", alCat(alStr(lbl), " collides with an internal symbol")))
			} else {
				return xaObjX64SdefsCheckDup(alTail(sdefs), watch, alPut(seen, lbl, true))
			}
		} else {
			return xaObjX64SdefsCheckDup(alTail(sdefs), watch, seen)
		}
	}
}

// Insert all labels defined in template `sdefs` (`(lbl . off)`) into defined-label map `m`.
// local
func xaObjX64SdefsAddDefs(sdefs any, m any) any {
	if (sdefs == nil) {
		return m
	} else {
		return xaObjX64SdefsAddDefs(alTail(sdefs), alPut(m, alHead(alHead(sdefs)), true))
	}
}

// Emit compact forwarding stubs using O(1) kept-name membership map `kept-m`.
// local
func xaObjX64CompactStubsLiveM(alts any, keptM any, refM any, seen any, acc any) any {
	if (alts == nil) {
		return reverse(acc)
	} else {
		edge := alHead(alts)
		orig := alHead(edge)
		alt := alTail(edge)
		emitP := alAnd(
			(!(alTruthy(xaSbHasP(orig, seen)))),
			func() any {
				return alAnd(
					xaSbHasP(orig, refM),
					func() any {
						return alAnd(xaSbHasP(alt, keptM), func() any { return (!(alTruthy(xaSbHasP(orig, keptM)))) })
					},
				)
			},
		)
		next := func() any { if alTruthy(emitP) { return alCons([]any{7, alt}, alCons([]any{0, orig}, acc)) }; return acc }()
		seen1 := func() any { if alTruthy(emitP) { return xaSbPut(orig, true, seen) }; return seen }()
		return xaObjX64CompactStubsLiveM(alTail(alts), keptM, refM, seen1, next)
	}
}

// Shift forward-ordered template definitions `sdefs` by `base`, checking duplicates in `text-m`.
// local
func xaObjX64ShiftSdefs(sdefs any, base any, textM any, ordRev any) any {
	if (sdefs == nil) {
		return alCons(textM, reverse(ordRev))
	} else {
		p := alHead(sdefs)
		lbl := alHead(p)
		off := alWrap((base + alTail(p)))
		if alHas(textM, lbl) {
			panic(alCat("xa-emit-x64-obj-bundle: duplicate label definition: ", alStr(lbl)))
		} else {
			return xaObjX64ShiftSdefs(
				alTail(sdefs),
				base,
				alPut(textM, lbl, off),
				alCons(alCons(lbl, off), ordRev),
			)
		}
	}
}

// Append forward-ordered template chunks `cacc` at `base`, patching intra-.text rel32s and recording cross-section relocs.
// local
func xaObjX64EmitTmplCacc(cacc any, base any, textM any, dataM any, bssM any, extM any, bytesAcc any, relsRev any) any {
	if (cacc == nil) {
		return alCons(bytesAcc, reverse(relsRev))
	} else {
		el := alHead(cacc)
		if pairp(el) {
			lbl := alHead(el)
			absNext := alWrap((base + alTail(el)))
			patchOff := alWrap((absNext - 4))
			if alHas(textM, lbl) {
				return xaObjX64EmitTmplCacc(
					alTail(cacc),
					base,
					textM,
					dataM,
					bssM,
					extM,
					alCons(xaPkU32(alWrap((alGet(textM, lbl) - absNext))), bytesAcc),
					relsRev,
				)
			} else {
				skind := xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM)
				rk := func() any { if alEq(skind, alSym("ext")) { return alSym("x64-plt32") }; return alSym("x64-pc32") }()
				return xaObjX64EmitTmplCacc(
					alTail(cacc),
					base,
					textM,
					dataM,
					bssM,
					extM,
					alCons(xaPkU32(0), bytesAcc),
					alCons([]any{patchOff, rk, skind, lbl, 0, absNext}, relsRev),
				)
			}
		} else {
			return xaObjX64EmitTmplCacc(
				alTail(cacc),
				base,
				textM,
				dataM,
				bssM,
				extM,
				alCons(el, bytesAcc),
				relsRev,
			)
		}
	}
}

// Assemble a Linux x86-64 ELF64 ObjBundle splicing preassembled runtime template chunks at the end of `.text`.
// local
func xaObjX64EmitBundleWithTmpl(codeInsts any, dataInsts any, bssSize any, globalDefs any, extSyms any, opts any, rtPos any, rtSdefs any, rtCacc any) any {
	ncode := nth(2, xaRelaxCodeChunk(xaNormInsts(codeInsts), 0, 0, nil))
	ndata := xaNormInsts(dataInsts)
	cp1 := xaObjX64Pass1(ncode, 0, map[any]any{}, nil)
	textSz0 := nth(0, cp1)
	rtPad := xaAlign32Pad(textSz0)
	rtBase := alWrap((textSz0 + rtPad))
	textSz := alWrap((rtBase + rtPos))
	shifted := xaObjX64ShiftSdefs(reverse(rtSdefs), rtBase, nth(1, cp1), nil)
	textM := alHead(shifted)
	textOrd := xaAppendFast(nth(2, cp1), alTail(shifted))
	dp1 := xaObjX64Pass1(ndata, 0, map[any]any{}, nil)
	dataSz := nth(0, dp1)
	dataM := nth(1, dp1)
	dataOrd := nth(2, dp1)
	bssPairs0 := xaObjX64OptGet(opts, alSym("bss-labels"), nil)
	bssPairs := func() any { if (assoc("xa_bss_base", bssPairs0) == nil) { return alCons(alCons("xa_bss_base", 0), bssPairs0) }; return bssPairs0 }()
	bssR := xaObjX64IndexBss(bssPairs, map[any]any{}, nil)
	rtBssLabels := xaObjX64OptGet(opts, alSym("rt-bss-labels"), nil)
	bssM := xaRtBssBindLabels(rtBssLabels, 0, alHead(bssR))
	bssSyms := xaAppendFast(
		alTail(bssR),
		xaObjX64MkSecSyms(rtBssLabels, alSym("bss"), bssSize, alSym("obj"), nil),
	)
	extM := xaObjX64StrSet(extSyms, map[any]any{})
	textSyms := xaObjX64MkSecSyms(textOrd, alSym("text"), textSz, alSym("func"), nil)
	dataSyms := xaObjX64MkSecSyms(dataOrd, alSym("data"), dataSz, alSym("obj"), nil)
	localDefs := append(textSyms, append(dataSyms, bssSyms))
	symM := xaObjX64SymMap(localDefs, map[any]any{})
	gdefsResolved := xaObjX64ResolveGlobals(globalDefs, symM, nil)
	cp2 := xaObjX64Pass2Code(ncode, 0, textM, dataM, bssM, extM, nil, nil)
	tp2 := xaObjX64EmitTmplCacc(
		reverse(rtCacc),
		rtBase,
		textM,
		dataM,
		bssM,
		extM,
		xaPushNops(rtPad, alHead(cp2)),
		nil,
	)
	textBytes := xaObjChunksStr(alHead(tp2))
	_tchk := func() any { if (alLen(textBytes) == textSz) { return true }; return func() any { panic(alCat("xa-obj-x64-emit-bundle-with-tmpl: text size mismatch: ", alCat(alStr(alLen(textBytes)), alCat(" vs ", alStr(textSz))))) }() }()
	dp2 := xaObjX64Pass2Data(ndata, 0, textM, dataM, bssM, extM, nil, nil)
	dataBytes := xaObjChunksStr(alHead(dp2))
	_dchk := func() any { if (alLen(dataBytes) == dataSz) { return true }; return func() any { panic(alCat("xa-obj-x64-emit-bundle-with-tmpl: data size mismatch: ", alCat(alStr(alLen(dataBytes)), alCat(" vs ", alStr(dataSz))))) }() }()
	tmap := xaObjMapNumTrelocs(
		xaAppendFast(alTail(cp2), alTail(tp2)),
		textM,
		dataM,
		map[any]any{},
		nil,
		nil,
	)
	dmap := xaObjMapNumDrelocs(alTail(dp2), textM, dataM, nth(2, tmap), nth(1, tmap), nil)
	localDefsAll := xaAppendFast(localDefs, reverse(nth(1, dmap)))
	libP := xaObjX64OptGet(opts, alSym("lib-p"), nil)
	libPfx := xaObjX64OptGet(opts, alSym("lib-pfx"), "")
	return []any{
		"x86-64",
		"linux",
		"elf64",
		libP,
		libPfx,
		0,
		0,
		textBytes,
		dataBytes,
		bssSize,
		nth(0, tmap),
		nth(0, dmap),
		localDefsAll,
		gdefsResolved,
		extSyms,
	}
}

// Hybrid template + live runtime compiler for Linux x86-64 `.o` builds: links all non-`(static ...)` routines
// directly from preassembled templates and lowers/compiles only the few target-divergent routines live.
// local
func xaObjX64CompileRtHybrid(tgtDesc any, uRefs0 any, extraRoots any, linkMode any, bcloRefs0 any, bcloTbl any, cmod0 any, cmod2 any, raTgt any) any {
	raw := xaAirRtShakenRawFromRefsOpts(tgtDesc, uRefs0, extraRoots, linkMode, nil)
	rtModData := nth(0, raw)
	keptRforms := nth(1, raw)
	sigs := nth(2, raw)
	rtLblMap := nth(3, raw)
	tmpl := xaCompTmplIndex(xaAirM4bTmplTexts())
	sp := xaObjX64SplitTmplRforms(keptRforms, tmpl, cmod2, map[any]any{}, nil, nil)
	keptM := nth(0, sp)
	tmplStarts := nth(1, sp)
	liveRforms := nth(2, sp)
	tres := xaCompRtTmplChunkLoop(tmplStarts, xaCmodXcmid(cmod2), cmod2, 0, nil, nil, true, nil, tmpl)
	cmod2b := nth(0, tres)
	tsst := nth(1, tres)
	rtPos := nth(0, tsst)
	rtCacc := nth(2, tsst)
	rtSdefs := nth(2, tres)
	rtBcloLists := nth(3, tres)
	liveFns := func() any { if (liveRforms == nil) { return nil }; return xaAirRtLowerRoutines(liveRforms, tgtDesc, sigs) }()
	rtDm := func() any { if (liveFns == nil) { return map[any]any{} }; return xaAirBuildDataMapLoop(rtModData, map[any]any{}) }()
	rr := func() any { if (liveFns == nil) { return alCons(cmod2b, nil) }; return xaObjX64CompileRtTd(liveFns, rtLblMap, rtDm, cmod2b, raTgt, tgtDesc) }()
	liveBclos := func() any { if (liveFns == nil) { return nil }; return xaAirRtCollectBcloRefs(xaAirMkMod("xa_rt_live", nil, liveFns, nil), nil) }()
	tmplBclos := xaAirRtBcloRefsFromFnLists(rtBcloLists, rtModData, cmod0, bcloTbl)
	bcloRefs1 := xaAirM4bMergeBclos(bcloRefs0, xaAirM4bMergeBclos(tmplBclos, liveBclos))
	return []any{alHead(rr), alTail(rr), bcloRefs1, keptM, rtPos, rtSdefs, rtCacc, liveFns}
}

// Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
// local
func xaObjAddBcloFlbls(bcloRefs any, bcloTbl any, m any) any {
	if (bcloRefs == nil) {
		return m
	} else {
		ent := xaSbGetVal(alHead(bcloRefs), bcloTbl)
		return xaObjAddBcloFlbls(
			alTail(bcloRefs),
			bcloTbl,
			func() any { if pairp(ent) { return xaSbPut(alHead(ent), true, m) }; return m }(),
		)
	}
}

// Build shaken x86-64 object trampolines (omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, sandbox, HW leaves).
// local
func xaObjX64TrampsShaken(tcR15P any, androidP any, win64P any, ffiP any, usesJitP any, gcRtP any, bmi2P any, refM any, pswapIr any) any {
	gcP := alOr(
		usesJitP,
		func() any {
			return alOr(gcRtP, func() any { return xaSbHasP("rt_gc_entry", refM) })
		},
	)
	tguardP := alOr(
		usesJitP,
		func() any {
			return alOr(xaSbHasP("rt_tail_guard", refM), func() any { return xaSbHasP("rt_tail_guard_chk", refM) })
		},
	)
	cvecP := alOr(usesJitP, func() any { return xaSbHasP("rt_call_clo_vec", refM) })
	tryP := alOr(
		usesJitP,
		func() any {
			return alOr(xaSbHasP("rt_b_xa_try", refM), func() any { return xaSbHasP("rt_try_catch", refM) })
		},
	)
	catchP := alOr(
		xaSbHasP("rt_catch_barrier", refM),
		func() any {
			return alOr(xaSbHasP("rt_unwind_return", refM), func() any { return xaSbHasP("rt_bad_ret", refM) })
		},
	)
	cloneP := alOr(usesJitP, func() any { return xaSbHasP("rt_clone_thread", refM) })
	sbljP := alOr(
		usesJitP,
		func() any {
			return alOr(
				tryP,
				func() any {
					return alOr(
						ffiP,
						func() any {
							return alOr(
								xaSbHasP("rt_sb_longjmp", refM),
								func() any {
									return xaSbHasP("rt_jit_invoke_tramp", refM)
								},
							)
						},
					)
				},
			)
		},
	)
	wrP := alOr(usesJitP, func() any { return xaSbHasP("rt_x64_wr_slow", refM) })
	t0 := xaAirM4bTrampCloIrShaken(nil, tcR15P, gcP, tguardP, cvecP, wrP)
	t1 := func() any {
		if alTruthy(tryP) {
			return xaAirM4bTrampTryUnwindIrTd(t0, tcR15P, ffiP)
		} else if alTruthy(catchP) {
			return xaAirM4bTrampCatchOnlyIrTd(t0, tcR15P)
		} else {
			return t0
		}
	}()
	t2 := xaAirM4bTrampParSbIrShaken(t1, tcR15P, androidP, cloneP, sbljP, usesJitP)
	t2b := func() any { if (alTruthy(usesJitP) || alTruthy(xaSbHasP("rt_crc32c_hw", refM))) { return xaRtCrc32cHwOnto(t2) }; return t2 }()
	t2c0 := func() any {
		if (alTruthy(usesJitP) ||
			alTruthy(xaSbHasP("rt_x64_detect_avx2_fma", refM)) ||
			alTruthy(xaSbHasP("rt_x64_detect_avx512vl_dq", refM))) {
			return xaRtX64DetectAvx2Onto(t2b)
		} else {
			return t2b
		}
	}()
	t2c := func() any {
		if (alTruthy(usesJitP) ||
			alTruthy(xaSbHasP("rt_x64_detect_sse41", refM)) ||
			alTruthy(xaSbHasP("rt_x64_detect_sha_ni", refM))) {
			return xaRtX64DetectSse41Onto(t2c0)
		} else {
			return t2c0
		}
	}()
	t3 := func() any {
		if (alTruthy(usesJitP) ||
			alTruthy(xaSbHasP("rt_sha256_blocks_shani", refM)) ||
			alTruthy(xaSbHasP("rt_sha1_blocks_shani", refM))) {
			return xaAirM4bTrampShaniOnlyIr(t2c)
		} else {
			return t2c
		}
	}()
	tb0 := xaAppendFast(reverse(t3), pswapIr)
	aeadP := alAnd(
		(!alTruthy(win64P)),
		func() any {
			return alOr(
				usesJitP,
				func() any {
					return alOr(
						xaSbHasP("rt_aead_hw_probe", refM),
						func() any {
							return alOr(
								xaSbHasP("rt_sha512_hw_probe", refM),
								func() any {
									return alOr(
										xaSbHasP("rt_pqc_hw_probe", refM),
										func() any {
											return alOr(
												xaSbHasP("rt_aead_aes128_ecb_hw", refM),
												func() any {
													return alOr(
														xaSbHasP("rt_aead_aes_ecb_hw", refM),
														func() any {
															return alOr(
																xaSbHasP("rt_aead_aes128_cbcmac_hw", refM),
																func() any {
																	return alOr(
																		xaSbHasP("rt_aead_aes128_ctr_hw", refM),
																		func() any {
																			return alOr(
																				xaSbHasP("rt_aead_aes128_gcm_hw", refM),
																				func() any {
																					return alOr(
																						xaSbHasP("rt_aead_aes256_gcm_hw", refM),
																						func() any {
																							return alOr(
																								xaSbHasP("rt_aead_chacha20_avx2", refM),
																								func() any {
																									return alOr(
																										xaSbHasP("rt_aead_aes256_gcm_siv_hw", refM),
																										func() any {
																											return xaSbHasP("rt_argon2_fill_block_avx2", refM)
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
	tb1 := func() any { if alTruthy(aeadP) { return xaAppendFast(tb0, xaRtAeadX64Ir()) }; return tb0 }()
	tb2 := func() any { if ((!alTruthy(win64P)) && (alTruthy(usesJitP) || alTruthy(xaSbHasP("rt_ecc_hw_probe", refM)))) { return xaAppendFast(tb1, xaRtEccX64Ir()) }; return tb1 }()
	tb3 := func() any { if ((!alTruthy(win64P)) && (alTruthy(usesJitP) || alTruthy(xaSbHasP("rt_modexp_hw_probe", refM)))) { return xaAppendFast(tb2, xaRtModexpX64Ir()) }; return tb2 }()
	if ((!alTruthy(win64P)) && alTruthy(bmi2P)) {
		return xaAppendFast(tb3, xaRtFfiBmi2X64Ir())
	} else {
		return tb3
	}
}

// Emit ELF64 object bytes from `bundle`, enriching with DWARF 4 debug info (locals, params, statement lines,
// inlined subroutines) when `td` carries a `-g` source description in slot 8.
// local
// !caps: (!fs-ro !try)
func xaObjEmitElfWithDbg(bundle any, cmod any, td any) any {
	dbg := func() any { if (pairp(td) && (!alTruthy(xaTgtWasmP(td)))) { return nth(8, td) }; return nil }()
	if (dbg == nil) {
		return xaObjElfEmit(bundle)
	} else {
		sp := xaDwoSplitXdbgBundle(bundle)
		obj := xaObjElfEmit(alHead(sp))
		tt := xaCmodTyptbl(cmod)
		extra := []any{
			alTail(sp),
			xaCmodXcmdbg(cmod),
			xaCmodXcmfuns(cmod),
			func() any { if pairp(tt) { return alHead(tt) }; return nil }(),
			xaObjBLeafUnw(alHead(sp)),
		}
		return xaDwarfObjAddExt(obj, dbg, extra)
	}
}

// True when any runtime symbol name in `refs` belongs to the `ext-bytes` subsystem.
// local
func xaObjRefsUseEbP(refs any) any {
	if (refs == nil) {
		return nil
	} else {
		s := alHead(refs)
		if (stringp(s) &&
			(((alLen(s) >= 13) && alEqual(alSub(s, 0, 13), "rt_ext_bytes_")) ||
				((alLen(s) >= 17) && alEqual(alSub(s, 0, 17), "rt_ffi_ext_bytes_")))) {
			return true
		} else {
			return xaObjRefsUseEbP(alTail(refs))
		}
	}
}

// True when `lmod` was compiled with `-Os` (`"opt-size"` stamped on its functions).
// local
func xaObjLmodOptSizeP(lmod any) any {
	fns := xaAirModFuncs(lmod)
	return alAnd(pairp(fns), func() any { return xaAirVHasAttrP(xaAirFnAttrs(alHead(fns)), "opt-size") })
}

// Return `--lib` lifecycle export names: all 18 (core + ext-bytes) when `eb-p`, else the 5 core lifecycle names.
// local
func xaObjLifeNamesOpt(libPfx any, ebP any) any {
	if alTruthy(ebP) {
		return xaFfiLifecycleNames(libPfx)
	} else {
		return xaFfiLifecycleNamesCore(libPfx)
	}
}

// Finish a Linux x86-64 ELF64 `.o` using preassembled runtime templates for all non-divergent routines.
// local
// !caps: (!fs-ro !try)
func xaObjFinishX64Tmpl(cmod0 any, topFn any, libP any, libPfx any, exps any, exts any, tgtDesc any, raTgt any, bcloTbl any, bcloRefs0 any, hasFfi any, cmod2 any, uIrs any, expIr any, cbIr any, saP any, cbEnterIr any, entryIr any, extraRoots any, uRefs0 any, objAlts any, linkMode any, keptFns any, keptFlbls any, ebP any) any {
	_chkChain := func() any { if alEqual(xaAirRtTargetChain("x86-64"), alCons("static", xaAirRtTargetChain("x86-64-linux"))) { return nil }; return func() any { panic("xa-obj-finish-x64-tmpl: x86-64 impl chain diverged") }() }()
	hyb := xaObjX64CompileRtHybrid(
		tgtDesc,
		uRefs0,
		extraRoots,
		linkMode,
		bcloRefs0,
		bcloTbl,
		cmod0,
		cmod2,
		raTgt,
	)
	cmod3 := nth(0, hyb)
	rtIrs := nth(1, hyb)
	bcloRefs1 := nth(2, hyb)
	keptM := nth(3, hyb)
	rtPos := nth(4, hyb)
	rtSdefs := nth(5, hyb)
	rtCacc := nth(6, hyb)
	ipr := xaObjX64InitProgramIrOpts(cmod3, topFn, nil)
	modf := alHead(ipr)
	initIr := alTail(ipr)
	bcloRefs := xaAirM4bMergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(nil, modf))
	tmplRefs := xaObjX64CaccRefLbls(rtCacc, map[any]any{})
	codeRefs := func() any {
		__th_1 := xaObjX64CollectRefLbls(xaFilterXcmdataLive(xaCmodXcmdata(modf), keptFlbls), tmplRefs)
		__th_2 := xaObjX64CollectRefLbls(entryIr, __th_1)
		__th_3 := xaObjX64CollectRefLbls(cbEnterIr, __th_2)
		__th_4 := xaObjX64CollectRefLbls(expIr, __th_3)
		__th_5 := xaObjX64CollectRefLbls(cbIr, __th_4)
		__th_6 := xaObjX64CollectRefLbls(initIr, __th_5)
		__th_7 := xaObjX64IrsCollectRefLbls(rtIrs, __th_6)
		__th_8 := xaObjX64IrsCollectRefLbls(uIrs, __th_7)
		return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_8)
	}()
	udata0 := xaBuildUserDataShakenFns(modf, codeRefs, keptFns, keptFlbls)
	udata := func() any { if alTruthy(saP) { return xaAppendFast(udata0, xaObjX64SaAnchorData()) }; return udata0 }()
	preRefs := xaObjX64CollectRefLbls(udata, codeRefs)
	trampBase := xaObjX64TrampsShaken(
		nil,
		nil,
		nil,
		alOr(libP, func() any { return hasFfi }),
		nil,
		xaSbHasP("rt_gc_run", keptM),
		xaRtFfiBmi2NeededP(keptM),
		preRefs,
		nil,
	)
	pthrIr := func() any { if (!(alTruthy(xaSbHasP("rt_thr_pthread_start", preRefs)))) { return nil }; return xaBeX64EmitPthreadStartTramp(saP) }()
	stubRefs := xaObjX64CollectRefLbls(pthrIr, xaObjX64CollectRefLbls(trampBase, preRefs))
	cstubs := xaObjX64CompactStubsLiveM(objAlts, keptM, stubRefs, map[any]any{}, nil)
	codeAll := xaObjFlattenIrsRev(
		[]any{
			entryIr,
			cbEnterIr,
			expIr,
			cbIr,
			xaAppendFast(trampBase, cstubs),
			pthrIr,
			xaObjFlattenIrsRev(rtIrs, nil),
			xaObjFlattenIrsRev(uIrs, nil),
			initIr,
		},
		nil,
	)
	ncode := xaNormInsts(codeAll)
	liveLbls := xaObjX64CollectRefLbls(ncode, xaObjX64CollectRefLbls(udata, tmplRefs))
	rtBase := xaAirM4bRtDataShaken(bcloRefs, nil, liveLbls)
	rtPal := xaObjX64ShakePalData(xaAirM4bRtDataPalFor(tgtDesc), liveLbls, nil, nil, nil)
	rtSplit := xaRtBssSplit(xaAppendFast(rtBase, rtPal), 0, 49)
	rtBssLabels := alTail(alTail(rtSplit))
	ndata := xaNormInsts(xaAppendFast(alHead(rtSplit), udata))
	watch := xaObjStrSetLoop(
		func() any { if alTruthy(libP) { return xaObjLifeNamesOpt(libPfx, ebP) }; return []any{"main"} }(),
		xaObjStrSetLoop(xaObjExportCSyms(exps, nil), map[any]any{}),
	)
	_dup := xaObjX64SdefsCheckDup(
		rtSdefs,
		watch,
		xaObjX64CheckDupLabels(ndata, watch, xaObjX64CheckDupLabels(ncode, watch, map[any]any{})),
	)
	defM := func() any {
		__th_1 := alPut(map[any]any{}, "xa_bss_base", true)
		__th_2 := xaRtBssBindLabels(rtBssLabels, 0, __th_1)
		__th_3 := xaObjX64CollectDefs(ncode, __th_2)
		__th_4 := xaObjX64CollectDefs(ndata, __th_3)
		return xaObjX64SdefsAddDefs(rtSdefs, __th_4)
	}()
	_xcol := xaObjCheckExternCollisions(exts, defM)
	extSyms0 := xaObjX64CollectExts(ncode, defM, map[any]any{}, nil)
	extSyms := xaAppendFast(
		extSyms0,
		xaObjX64CaccCollectExts(reverse(rtCacc), defM, xaObjStrSetLoop(extSyms0, map[any]any{}), nil),
	)
	_xchk := xaObjCheckExts(extSyms, xaObjAllowedExtsTd(exts, tgtDesc))
	expCsyms := xaObjExportCSyms(exps, nil)
	gdefs := func() any { if alTruthy(libP) { return xaAppendFast(xaObjLifeNamesOpt(libPfx, ebP), expCsyms) }; return alCons("main", expCsyms) }()
	bopts := []any{
		alCons(alSym("lib-p"), libP),
		alCons(alSym("lib-pfx"), func() any { if stringp(libPfx) { return libPfx }; return "" }()),
		alCons(alSym("rt-bss-labels"), rtBssLabels),
		alCons(alSym("target"), tgtDesc),
	}
	bundle := xaObjLeafAttach(
		xaObjX64EmitBundleWithTmpl(
			ncode,
			ndata,
			alHead(alTail(rtSplit)),
			gdefs,
			extSyms,
			bopts,
			rtPos,
			rtSdefs,
			rtCacc,
		),
		ncode,
		"x86-64",
		func() any { if alTruthy(libP) { return expCsyms }; return nil }(),
	)
	return xaObjEmitElfWithDbg(bundle, modf, tgtDesc)
}

// Emit x86-64 `rt_thr_pthread_start` trampoline when needed (tc-r15 clean on Linux `--lib-tc=r15`, else gs:).
// local
func xaObjX64PthrIr(win64P any, tcR15P any, usesJitP any, preRefs any, saP any) any {
	if (alTruthy(win64P) ||
		((!alTruthy(usesJitP)) && (!(alTruthy(xaSbHasP("rt_thr_pthread_start", preRefs)))))) {
		return nil
	} else if alTruthy(tcR15P) {
		return xaBeX64EmitPthreadStartTrampR15(saP)
	} else {
		return xaBeX64EmitPthreadStartTramp(saP)
	}
}

// Emit x86-64 relocatable ELF64 or PE/COFF .obj bytes from prepared cmod, user lmod, and target options.
// !caps: (!fs-ro !try)
func xaObjFinishX64(cmod0 any, lmod any, topFn any, fnLblMap any, dataMap any, libP any, libPfx any, exps any, exts any, tgtDesc any, nurseryBytes any, checkP any) any {
	tcR15P := alAnd((!(tgtDesc == nil)), func() any { return xaTgtTcR15P(tgtDesc) })
	win64P := alAnd((!(tgtDesc == nil)), func() any { return xaTgtWin64AbiP(tgtDesc) })
	androidP := alAnd((!(tgtDesc == nil)), func() any { return xaTgtAndroidP(tgtDesc) })
	raTgt := xaAirRaTargetForX64Td(tgtDesc)
	bcloTbl := xaAirRtBcloTable()
	bcloPre := xaAirRtCollectBcloRefs(lmod, cmod0)
	cbs := xaFfiCollectCallbacks(cmod0)
	hasFfi := ((!(exps == nil)) || (!(exts == nil)) || (!(cbs == nil)))
	usesJitP := xaAirM4bModUsesJitP(lmod, bcloPre)
	_jchk := func() any { if (alTruthy(tcR15P) && (!alTruthy(win64P)) && (!alTruthy(androidP)) && alTruthy(usesJitP)) { return func() any { panic("Target error: --lib-tc=r15 cannot be combined with !jit") }() }; return true }()
	coffP := alAnd((!(tgtDesc == nil)), func() any { return xaTgtCoffP(tgtDesc) })
	shakeP := alAnd(
		libP,
		func() any {
			return ((pairp(exps) || pairp(cbs)) &&
				(!alTruthy(usesJitP)) &&
				(!alTruthy(coffP)) &&
				(!alTruthy(xaCmodSandboxP(cmod0))) &&
				(xaCmodXcmprof(cmod0) == nil))
		},
	)
	shkPr := func() any { if alTruthy(shakeP) { return xaObjShakeUserLmodPair(lmod, cmod0, topFn, fnLblMap, libP, exps, cbs) }; return []any{lmod, nil, nil} }()
	lmod1 := nth(0, shkPr)
	keptFns := nth(1, shkPr)
	keptFlbls := nth(2, shkPr)
	bcloRefs0 := func() any { if alTruthy(shakeP) { return xaAirRtCollectBcloRefs(lmod1, cmod0) }; return bcloPre }()
	bcloFlbls := xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, nil)
	ur := xaObjX64CompileFnsTdIr(
		xaAirModFuncs(lmod1),
		fnLblMap,
		dataMap,
		cmod0,
		raTgt,
		tgtDesc,
		checkP,
		nil,
	)
	cmod2 := alHead(ur)
	uIrs := alTail(ur)
	if (alTruthy(libP) && alTruthy(xaAirVHasAttrP(xaAirModAttrs(lmod), "freestanding"))) {
		return xaObjEmitX64Freestanding(lmod1, cmod0, topFn, exps, exts, cbs, libPfx, tgtDesc, fnLblMap, uIrs)
	} else {
		skipLeaf := xaAirVHasAttrP(xaAirModAttrs(lmod), "opt-o0")
		expIr := xaBeX64EmitExportCTrampsTdData(
			exps,
			libPfx,
			tgtDesc,
			fnLblMap,
			libP,
			func() any { if alTruthy(skipLeaf) { return nil }; return xaAirModFuncs(lmod1) }(),
			func() any { if alTruthy(skipLeaf) { return nil }; return uIrs }(),
			func() any { if alTruthy(skipLeaf) { return nil }; return xaAirModData(lmod1) }(),
		)
		cbIr := xaBeX64EmitCallbackTramps(xaObjNormCbsForX64Loop(cbs, nil), tgtDesc, fnLblMap)
		saP := xaObjSaAnchorP(libP, exps, cbs)
		cbEnterIr := func() any { if alTruthy(saP) { return xaObjX64StandaloneCbEnterIr(alOr(tcR15P, func() any { return win64P })) }; return nil }()
		mainIr0 := func() any { if alTruthy(libP) { return nil }; return xaBeX64EmitX64CMainTd(xaObjPickEntryLbl(fnLblMap), tgtDesc, nurseryBytes) }()
		uRefs0 := func() any { if alTruthy(usesJitP) { return nil }; return xaAirRtShakeScanModFns(xaAirModFuncs(lmod1), nil) }()
		ebP := alAnd(
			libP,
			func() any {
				return alAnd(
					xaFfiTgtHasEbHostP(tgtDesc),
					func() any {
						return alOr((!alTruthy(xaObjLmodOptSizeP(lmod1))), func() any { return xaObjRefsUseEbP(uRefs0) })
					},
				)
			},
		)
		entryIr := func() any {
			if alTruthy(libP) {
				return xaBeX64EmitLibLifecycleWrappersTdOpt(libPfx, tgtDesc, ebP)
			} else if alTruthy(saP) {
				return xaObjX64SaAnchorMain(mainIr0, alOr(tcR15P, func() any { return win64P }))
			} else {
				return mainIr0
			}
		}()
		exactP := (!alTruthy(usesJitP))
		irRefs := func() any {
			if alTruthy(usesJitP) {
				return nil
			} else {
				return xaObjX64IrsRtRefs(
					alCons(entryIr, alCons(cbEnterIr, alCons(expIr, alCons(cbIr, uIrs)))),
					map[any]any{},
					nil,
				)
			}
		}()
		ebRoots := func() any { if alTruthy(ebP) { return xaFfiEbRtRoots() }; return nil }()
		qsP := alAnd(coffP, func() any { return (!alTruthy(xaCmodSandboxP(cmod2))) })
		extraRoots := xaAppendFast(
			ebRoots,
			xaObjRtRootsForOptsQs(cmod2, libP, hasFfi, exactP, nil, qsP, irRefs, bcloFlbls),
		)
		ffiFl := func() any { if alTruthy(usesJitP) { return alCons(true, true) }; return xaObjFfiTyFlags(exps, exts, cbs) }()
		objAlts := func() any { if alTruthy(usesJitP) { return nil }; return xaAirRtCompactObjAltsExt(uRefs0, extraRoots, libP, hasFfi, alHead(ffiFl), alTail(ffiFl), cmod2) }()
		linkMode := func() any { if alTruthy(usesJitP) { return nil }; return alCons(func() any { if alTruthy(libP) { return alSym("compact-lib") }; return alSym("compact") }(), objAlts) }()
		if ((!alTruthy(tcR15P)) &&
			(!alTruthy(win64P)) &&
			(!alTruthy(usesJitP)) &&
			((tgtDesc == nil) || alEqual(xaTgtName(tgtDesc), "x86-64-linux")) &&
			alTruthy(xaAirM4bTmplHaveP())) {
			return xaObjFinishX64Tmpl(
				cmod0,
				topFn,
				libP,
				libPfx,
				exps,
				exts,
				tgtDesc,
				raTgt,
				bcloTbl,
				bcloRefs0,
				hasFfi,
				cmod2,
				uIrs,
				expIr,
				cbIr,
				saP,
				cbEnterIr,
				entryIr,
				extraRoots,
				uRefs0,
				objAlts,
				linkMode,
				keptFns,
				keptFlbls,
				ebP,
			)
		} else {
			rtPr := xaAirRtShakenModAndLblMapMode(tgtDesc, lmod1, extraRoots, nil, linkMode)
			rtMod := alHead(rtPr)
			rtLblMap := alTail(rtPr)
			bcloRefs1 := xaAirM4bMergeBclos(bcloRefs0, xaAirRtCollectBcloRefs(rtMod, cmod0))
			rtModData := xaAirModData(rtMod)
			rtDm := xaAirBuildDataMapLoop(rtModData, map[any]any{})
			pswap := xaObjX64AndroidPthreadSwap(
				alAnd(tcR15P, func() any { return (!alTruthy(win64P)) }),
				xaAirModFuncs(rtMod),
			)
			rr := xaObjX64CompileRtTd(alHead(pswap), rtLblMap, rtDm, cmod2, raTgt, tgtDesc)
			cmod3 := alHead(rr)
			rtIrs := alTail(rr)
			ipr := func() any {
				if ((!(tgtDesc == nil)) && alTruthy(xaTgtCoffP(tgtDesc))) {
					return xaObjCoffInitProgramIrQs(cmod3, topFn, tcR15P)
				} else {
					p := xaObjX64InitProgramIrOpts(cmod3, topFn, tcR15P)
					return []any{alHead(p), alTail(p), nil}
				}
			}()
			modf := nth(0, ipr)
			initIr := nth(1, ipr)
			qsData := nth(2, ipr)
			bcloRefs := xaAirM4bMergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(nil, modf))
			codeRefsNt := func() any {
				if ((qsData == nil) && (!(keptFns == nil))) {
					__th_1 := xaObjX64CollectRefLbls(xaFilterXcmdataLive(xaCmodXcmdata(modf), keptFlbls), map[any]any{})
					__th_2 := xaObjX64CollectRefLbls(entryIr, __th_1)
					__th_3 := xaObjX64CollectRefLbls(cbEnterIr, __th_2)
					__th_4 := xaObjX64CollectRefLbls(expIr, __th_3)
					__th_5 := xaObjX64CollectRefLbls(cbIr, __th_4)
					__th_6 := xaObjX64CollectRefLbls(initIr, __th_5)
					__th_7 := xaObjX64IrsCollectRefLbls(rtIrs, __th_6)
					__th_8 := xaObjX64IrsCollectRefLbls(uIrs, __th_7)
					return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_8)
				} else {
					return nil
				}
			}()
			udata0 := func() any { if (!(codeRefsNt == nil)) { return xaBuildUserDataShakenFns(modf, codeRefsNt, keptFns, keptFlbls) }; return xaAirM4bUserDataQs(modf, qsData) }()
			udata := func() any { if alTruthy(saP) { return xaAppendFast(udata0, xaObjX64SaAnchorData()) }; return udata0 }()
			preRefs := func() any {
				__th_1 := xaObjX64CollectRefLbls(udata, map[any]any{})
				__th_2 := xaObjX64CollectRefLbls(entryIr, __th_1)
				__th_3 := xaObjX64CollectRefLbls(cbEnterIr, __th_2)
				__th_4 := xaObjX64CollectRefLbls(expIr, __th_3)
				__th_5 := xaObjX64CollectRefLbls(cbIr, __th_4)
				__th_6 := xaObjX64CollectRefLbls(initIr, __th_5)
				__th_7 := xaObjX64IrsCollectRefLbls(rtIrs, __th_6)
				__th_8 := xaObjX64IrsCollectRefLbls(uIrs, __th_7)
				return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_8)
			}()
			rtFns := xaAirModFuncs(rtMod)
			trampBase := xaObjX64TrampsShaken(
				tcR15P,
				androidP,
				win64P,
				alOr(libP, func() any { return hasFfi }),
				usesJitP,
				xaObjA64HasFnP(rtFns, "rt_gc_run"),
				xaRtFfiBmi2NeededPFns(rtFns),
				preRefs,
				alTail(pswap),
			)
			pthrIr := xaObjX64PthrIr(win64P, tcR15P, usesJitP, preRefs, saP)
			stubRefs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjX64CollectRefLbls(pthrIr, xaObjX64CollectRefLbls(trampBase, preRefs)) }()
			cstubs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjX64CompactStubsLive(objAlts, rtFns, stubRefs, map[any]any{}, nil) }()
			codeAll := xaObjFlattenIrsRev(
				[]any{
					entryIr,
					cbEnterIr,
					expIr,
					cbIr,
					xaAppendFast(trampBase, cstubs),
					pthrIr,
					xaObjFlattenIrsRev(rtIrs, nil),
					xaObjFlattenIrsRev(uIrs, nil),
					initIr,
				},
				nil,
			)
			ncode := xaNormInsts(codeAll)
			liveLbls := func() any { if alTruthy(usesJitP) { return nil }; return xaObjX64CollectRefLbls(ncode, xaObjX64CollectRefLbls(udata, map[any]any{})) }()
			rtBase := func() any { if alTruthy(usesJitP) { return xaAirM4bRtDataOpts(bcloRefs, nil) }; return xaAirM4bRtDataShaken(bcloRefs, nil, liveLbls) }()
			rtPal0 := xaAirM4bRtDataPalFor(tgtDesc)
			rtPal := func() any { if alTruthy(usesJitP) { return rtPal0 }; return xaObjX64ShakePalData(rtPal0, liveLbls, nil, nil, nil) }()
			rtSplit := xaRtBssSplit(xaAppendFast(xaAppendFast(rtBase, rtPal), udata), 0, 49)
			rtBssLabels := alTail(alTail(rtSplit))
			ndata := xaNormInsts(alHead(rtSplit))
			watch := xaObjStrSetLoop(
				func() any { if alTruthy(libP) { return xaObjLifeNamesOpt(libPfx, ebP) }; return []any{"main"} }(),
				xaObjStrSetLoop(xaObjExportCSyms(exps, nil), map[any]any{}),
			)
			_dup := xaObjX64CheckDupLabels(ndata, watch, xaObjX64CheckDupLabels(ncode, watch, map[any]any{}))
			defM := func() any {
				__th_1 := alPut(map[any]any{}, "xa_bss_base", true)
				__th_2 := xaRtBssBindLabels(rtBssLabels, 0, __th_1)
				__th_3 := xaObjX64CollectDefs(ncode, __th_2)
				return xaObjX64CollectDefs(ndata, __th_3)
			}()
			_xcol := xaObjCheckExternCollisions(exts, defM)
			extSyms := xaObjX64CollectExts(ncode, defM, map[any]any{}, nil)
			_xchk := xaObjCheckExts(extSyms, xaObjAllowedExtsTd(exts, tgtDesc))
			expCsyms := xaObjExportCSyms(exps, nil)
			gdefs := func() any { if alTruthy(libP) { return xaAppendFast(xaObjLifeNamesOpt(libPfx, ebP), expCsyms) }; return alCons("main", expCsyms) }()
			bopts := []any{
				alCons(alSym("lib-p"), libP),
				alCons(alSym("lib-pfx"), func() any { if stringp(libPfx) { return libPfx }; return "" }()),
				alCons(alSym("rt-bss-labels"), rtBssLabels),
				alCons(alSym("tc-r15"), tcR15P),
				alCons(alSym("win64"), win64P),
				alCons(alSym("target"), tgtDesc),
			}
			bundle := xaObjLeafAttach(
				xaEmitX64ObjBundleOpts(ncode, ndata, alHead(alTail(rtSplit)), gdefs, extSyms, bopts),
				ncode,
				"x86-64",
				func() any { if alTruthy(libP) { return expCsyms }; return nil }(),
			)
			if ((!(tgtDesc == nil)) && alTruthy(xaTgtCoffP(tgtDesc))) {
				dbg := func() any { if (xaListLen(tgtDesc) > 8) { return nth(8, tgtDesc) }; return nil }()
				if (dbg == nil) {
					return xaObjCoffEmit(bundle)
				} else {
					sp := xaDwoSplitXdbgBundle(bundle)
					tt := xaCmodTyptbl(modf)
					extra := []any{
						alTail(sp),
						xaCmodXcmdbg(modf),
						xaCmodXcmfuns(modf),
						func() any { if pairp(tt) { return alHead(tt) }; return nil }(),
					}
					return xaObjCoffEmitDbg(alHead(sp), dbg, extra)
				}
			} else {
				return xaObjEmitElfWithDbg(bundle, modf, tgtDesc)
			}
		}
	}
}

// Shaker roots for a JIT host object: the JIT CLI entry points, every `rt_jit_symtab` candidate and the target of
// every builtin closure (all `rt_clo_*` are emitted), so JIT-compiled units, which link against the host runtime by
// name, find the full runtime, matching the `--out-elf` JIT build.
func xaObjA64JitRoots(usesJitP any, roots any) any {
	if alTruthy(usesJitP) {
		bcloTbl := xaAirRtBcloTable()
		return alCons("rt_sandbox_worker_main", alCons("rt_w2s_jit_cli_exec", alCons("rt_w2s_jit_cli_cleanup", xaBeA64CollectBcloFlbls(mapKeys(bcloTbl), bcloTbl, xaRevPrepend(xaAirRtJitSyms(), roots)))))
	} else {
		return roots
	}
}

// Add the labels of every IR list in `irs` to a membership map.
func xaObjA64IrsLabelSet(irs any, m any) any {
	if (irs == nil) {
		return m
	} else {
		return xaObjA64IrsLabelSet(alTail(irs), xaObjA64LabelSet(alHead(irs), m))
	}
}

// `rt_jit_symtab` entries for a JIT host object: every JIT candidate symbol defined by the runtime trampolines, runtime
// code, runtime data or .bss (the `--out-elf` rule), or nil for non-JIT objects, which keep the empty `(0, 0)` table.
func xaObjA64JitSyms(usesJitP any, rtLblMap any, trampIr any, rtIrs any, rtData0 any) any {
	if alTruthy(usesJitP) {
		defLbls := func() any {
			__th_1 := alPut(map[any]any{}, "xa_bss_base", true)
			__th_2 := xaObjA64LabelSet(trampIr, __th_1)
			__th_3 := xaObjA64IrsLabelSet(rtIrs, __th_2)
			return xaObjA64LabelSet(rtData0, __th_3)
		}()
		return xaAirRtFilterDefinedSyms(xaAirRtJitSymsFrom(rtLblMap), defLbls, nil)
	} else {
		return nil
	}
}

// Drop the fallback `rt_pal_pthread_trampoline` raw routine form when Apple/Android substitutes the machine trampoline.
// local
func xaObjA64DropRform(rforms any, nm any, acc any) any {
	if (rforms == nil) {
		return reverse(acc)
	} else {
		f := alHead(rforms)
		return xaObjA64DropRform(
			alTail(rforms),
			nm,
			func() any { if alEqual(xaAirRtRoutineName(f), nm) { return acc }; return alCons(f, acc) }(),
		)
	}
}

// Raw-form twin of `xa-obj-a64-apple-pthread-swap`, returning `(rforms . extra-tramp-ir)`.
// local
func xaObjA64ApplePthreadSwapRforms(pthreadP any, rforms any, namesM any) any {
	if (alTruthy(pthreadP) && alTruthy(xaSbHasP("rt_pal_pthread_trampoline", namesM))) {
		return alCons(xaObjA64DropRform(rforms, "rt_pal_pthread_trampoline", nil), xaAirRtPalA64PthreadTrampIr())
	} else {
		return alCons(rforms, nil)
	}
}

// Fused parallel worker: lower one raw runtime slice for `tgt-desc` and compile it to AArch64 IR lists.
// local
func xaObjA64ParRtChunk(task any) any {
	baseId := nth(0, task)
	rforms := nth(1, task)
	tgtDesc := nth(2, task)
	sigs := nth(3, task)
	rtLblMap := nth(4, task)
	rtDm := nth(5, task)
	cmodw := xaBeA64CmodChunkInit(nth(6, task), baseId)
	fns := xaAirRtLowerRoutines(rforms, tgtDesc, sigs)
	rr := xaObjA64CompileFns(fns, rtLblMap, rtDm, cmodw, xaAirRaTargetA64(), nil)
	return []any{alTail(rr), alHead(rr)}
}

// Build vector of fused AArch64 runtime worker tasks from round-robin buckets `bmap`.
// local
func xaObjA64BuildRtTasks(bmap any, k any, nworkers any, id0 any, idStep any, tgtDesc any, sigs any, rtLblMap any, rtDm any, cmodw any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		task := []any{
			(id0 + ((k + 1) * idStep)),
			reverse(xaSbGetVal(k, bmap)),
			tgtDesc,
			sigs,
			rtLblMap,
			rtDm,
			cmodw,
		}
		return xaObjA64BuildRtTasks(
			bmap,
			alWrap((k + 1)),
			nworkers,
			id0,
			idStep,
			tgtDesc,
			sigs,
			rtLblMap,
			rtDm,
			cmodw,
			alCons(task, acc),
		)
	}
}

// Merge parallel AArch64 runtime IR chunks and cmod intern pools in deterministic worker order.
// local
func xaObjA64MergeRtRes(resVec any, idx any, n any, cmod any, newId any, irsAcc any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	if (idx >= n) {
		return alCons(xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data), irsAcc)
	} else {
		pl := alAt(resVec, idx)
		cm := nth(1, pl)
		csymord := xaCmodXcmsymord(cm)
		cstrord := xaCmodXcmstrord(cm)
		cbigord := xaCmodXcmbigord(cm)
		return xaObjA64MergeRtRes(
			resVec,
			alWrap((idx + 1)),
			n,
			cmod,
			newId,
			xaAppendFast(nth(0, pl), irsAcc),
			xaBeA64ParMergeIntern(csymord, syms),
			xaAppendFast(csymord, symord),
			xaBeA64ParMergeIntern(cstrord, strs),
			xaAppendFast(cstrord, strord),
			xaBeA64ParMergeIntern(cbigord, bigs),
			xaAppendFast(cbigord, bigord),
			xaAppendFast(xaCmodXcmquos(cm), quos),
			xaAppendFast(xaCmodXcmdata(cm), data),
		)
	}
}

// Lower and compile shaken AArch64 runtime `rforms` in fused parallel waves (4 workers for <120, 8 for >=120).
// local
func xaObjA64CompileRtRforms(rforms any, tgtDesc any, sigs any, rtLblMap any, rtDm any, cmod any, raTgt any) any {
	n := xaListLen(rforms)
	if ((n >= 48) && (xaCmodSandboxP(cmod) == nil)) {
		nworkers := func() any { if (n >= 120) { return 8 }; return 4 }()
		id0 := xaCmodXcmid(cmod)
		idStep := 10000000
		bmap := xaAirRrDealLoop(rforms, 0, nworkers, map[any]any{})
		tasks := xaObjA64BuildRtTasks(bmap, 0, nworkers, id0, idStep, tgtDesc, sigs, rtLblMap, rtDm, cmod, nil)
		resVec := pmapVec(xaObjA64ParRtChunk, tasks)
		newId := (id0 + ((nworkers + 1) * idStep))
		return xaObjA64MergeRtRes(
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
		return xaObjA64CompileFns(
			xaAirRtLowerRoutines(rforms, tgtDesc, sigs),
			rtLblMap,
			rtDm,
			cmod,
			raTgt,
			nil,
		)
	}
}

// Emit AArch64 compact forwarding stubs using O(1) kept-routine map `names-m`.
// local
func xaObjA64CompactStubsLiveM(alts any, namesM any, refM any, seen any, acc any) any {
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
					xaSbHasP(orig, refM),
					func() any {
						return alAnd(xaSbHasP(alt, namesM), func() any { return (!(alTruthy(xaSbHasP(orig, namesM)))) })
					},
				)
			},
		)
		next := func() any { if alTruthy(emitP) { return alCons([]any{alSym("lbl"), orig}, alCons([]any{alSym("b"), alt}, acc)) }; return acc }()
		seen1 := func() any { if alTruthy(emitP) { return xaSbPut(orig, true, seen) }; return seen }()
		return xaObjA64CompactStubsLiveM(alTail(alts), namesM, refM, seen1, next)
	}
}

// Filter label list `ks` to those registered in `bclo-tbl`.
// local
func xaObjA64BcloFilter(ks any, bcloTbl any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaObjA64BcloFilter(
			alTail(ks),
			bcloTbl,
			func() any { if alTruthy(xaSbHasP(alHead(ks), bcloTbl)) { return alCons(alHead(ks), acc) }; return acc }(),
		)
	}
}

// Compile AArch64 user/runtime IR and validate label/extern invariants, returning (code data bss-sz gdefs bss-lbls)
// so `lmod`, `cmod`, `u-irs`, and `rt-irs` become unreachable before object assembly and serialization.
func xaObjA64BuildIr(cmod0 any, lmod any, topFn any, fnLblMap any, dataMap any, libP any, libPfx any, minos any, exps any, exts any, tgtDesc any, nurseryBytes any, checkP any) any {
	appleP := xaTgtAppleP(tgtDesc)
	bcloTbl := xaAirRtBcloTable()
	bcloPre := xaAirRtCollectBcloRefs(lmod, cmod0)
	cbs := xaFfiCollectCallbacks(cmod0)
	hasFfi := ((!(exps == nil)) || (!(exts == nil)) || (!(cbs == nil)))
	usesJitP := xaAirM4bModUsesJitP(lmod, bcloPre)
	shakeP := alAnd(
		libP,
		func() any {
			return ((pairp(exps) || pairp(cbs)) &&
				(!alTruthy(usesJitP)) &&
				(!alTruthy(xaCmodSandboxP(cmod0))) &&
				(xaCmodXcmprof(cmod0) == nil))
		},
	)
	shkPr := func() any { if alTruthy(shakeP) { return xaObjShakeUserLmodPair(lmod, cmod0, topFn, fnLblMap, libP, exps, cbs) }; return []any{lmod, nil, nil} }()
	lmod1 := nth(0, shkPr)
	keptFns := nth(1, shkPr)
	keptFlbls := nth(2, shkPr)
	bcloRefs0 := func() any { if alTruthy(shakeP) { return xaAirRtCollectBcloRefs(lmod1, cmod0) }; return bcloPre }()
	bcloFlbls := xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, nil)
	raTgt := xaAirRaTargetA64()
	ur := xaObjA64CompileFnsNhr(
		xaAirModFuncs(lmod1),
		fnLblMap,
		dataMap,
		cmod0,
		raTgt,
		xaBeA64UserNhrFns(xaAirModFuncs(lmod1), cmod0),
		checkP,
		nil,
	)
	cmod2 := alHead(ur)
	uIrs := alTail(ur)
	if (alTruthy(libP) && alTruthy(xaAirVHasAttrP(xaAirModAttrs(lmod), "freestanding"))) {
		return xaObjBuildA64FreestandingIr(lmod1, cmod0, topFn, exps, exts, cbs, libPfx, fnLblMap, uIrs)
	} else {
		skipLeaf := xaAirVHasAttrP(xaAirModAttrs(lmod), "opt-o0")
		expIdx0 := func() any { if (alTruthy(libP) && pairp(exps) && (!alTruthy(skipLeaf))) { return xaBeA64LeafIndex(xaAirModFuncs(lmod1), uIrs, map[any]any{}) }; return nil }()
		expMd := func() any { if (alTruthy(expIdx0) && pairp(xaAirModData(lmod1))) { return xaBeLeafModDataPack(xaAirModData(lmod1)) }; return nil }()
		expIdx := func() any { if (alTruthy(expIdx0) && alTruthy(expMd)) { return alPut(expIdx0, alSym("xa-leaf-mod-data"), expMd) }; return expIdx0 }()
		expIr := xaObjA64EmitTrampsIndexed(
			exps,
			libPfx,
			tgtDesc,
			fnLblMap,
			libP,
			expIdx,
			xaBeA64UseLseP(cmod0),
			nil,
		)
		cbIr := xaBeA64EmitCallbackTrampsLse(cbs, libP, tgtDesc, fnLblMap, xaBeA64UseLseP(cmod0))
		saP := xaObjSaAnchorP(libP, exps, cbs)
		mainIr0 := func() any {
			if alTruthy(libP) {
				return nil
			} else if alTruthy(appleP) {
				return xaBeA64EmitDarwinMainSized(xaObjPickEntryLbl(fnLblMap), tgtDesc, nurseryBytes)
			} else {
				return xaBeA64EmitLinuxCMain(xaObjPickEntryLbl(fnLblMap), nurseryBytes)
			}
		}()
		uRefs0 := xaAirRtShakeScanModFns(xaAirModFuncs(lmod1), nil)
		ebP := alAnd(
			libP,
			func() any {
				return alAnd(
					xaFfiTgtHasEbHostP(tgtDesc),
					func() any {
						return alOr((!alTruthy(xaObjLmodOptSizeP(lmod1))), func() any { return xaObjRefsUseEbP(uRefs0) })
					},
				)
			},
		)
		entryIr := func() any {
			if alTruthy(libP) {
				return xaBeA64EmitLibLifecycleWrappersOpt(libPfx, ebP)
			} else if alTruthy(saP) {
				return xaObjA64SaAnchorMain(mainIr0)
			} else {
				return mainIr0
			}
		}()
		exactP := (!alTruthy(usesJitP))
		irRefs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjA64IrsRtRefs(alCons(entryIr, alCons(expIr, alCons(cbIr, uIrs))), map[any]any{}, nil) }()
		ebRoots := func() any { if alTruthy(ebP) { return xaFfiEbRtRoots() }; return nil }()
		extraRoots := xaAppendFast(
			ebRoots,
			xaObjA64JitRoots(
				usesJitP,
				xaObjA64DarwinMainRoots(
					appleP,
					libP,
					xaObjRtRootsForOpts(cmod2, libP, hasFfi, exactP, nil, irRefs, bcloFlbls),
				),
			),
		)
		ffiFl := func() any { if alTruthy(usesJitP) { return alCons(true, true) }; return xaObjFfiTyFlags(exps, exts, cbs) }()
		objAlts := func() any { if alTruthy(usesJitP) { return nil }; return xaAirRtCompactObjAltsExt(uRefs0, extraRoots, libP, hasFfi, alHead(ffiFl), alTail(ffiFl), cmod2) }()
		linkMode := func() any { if alTruthy(usesJitP) { return nil }; return alCons(func() any { if alTruthy(libP) { return alSym("compact-lib") }; return alSym("compact") }(), objAlts) }()
		raw := xaAirRtShakenRawFromRefsOpts(tgtDesc, uRefs0, extraRoots, linkMode, nil)
		rtModData := nth(0, raw)
		rtRforms0 := nth(1, raw)
		rtSigs := nth(2, raw)
		rtLblMap := nth(3, raw)
		rtNamesM := xaAirRtRformNamesMap(rtRforms0, map[any]any{})
		rtDm := xaBeA64BuildDataMapLoop(rtModData, map[any]any{})
		cmod2p := xaAirPreinternDataLoop(rtModData, cmod2)
		pswap := xaObjA64ApplePthreadSwapRforms(
			alOr(appleP, func() any { return xaTgtAndroidP(tgtDesc) }),
			rtRforms0,
			rtNamesM,
		)
		rr := xaObjA64CompileRtRforms(alHead(pswap), tgtDesc, rtSigs, rtLblMap, rtDm, cmod2p, raTgt)
		cmod3 := alHead(rr)
		rtIrs := alTail(rr)
		ipr := xaBeA64InitProgramIr(cmod3, topFn, fnLblMap)
		modf := alHead(ipr)
		initIr := alTail(ipr)
		tRefs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjA64IrsCollectRefLbls(rtIrs, xaObjA64IrsCollectRefLbls(uIrs, map[any]any{})) }()
		bcloRefs := func() any {
			if alTruthy(usesJitP) {
				return mapKeys(bcloTbl)
			} else {
				return xaBeA64MergeBclos(
					bcloRefs0,
					xaBeA64MergeBclos(
						xaObjA64BcloFilter(mapKeys(tRefs), bcloTbl, nil),
						xaAirRtBcloRefsFromFnLists(nil, rtModData, modf, bcloTbl),
					),
				)
			}
		}()
		codeRefs := func() any {
			if alTruthy(usesJitP) {
				return nil
			} else {
				__th_1 := xaObjX64CollectRefLbls(xaFilterXcmdataLive(xaCmodXcmdata(modf), keptFlbls), tRefs)
				__th_2 := xaObjA64CollectRefLbls(entryIr, __th_1)
				__th_3 := xaObjA64CollectRefLbls(expIr, __th_2)
				__th_4 := xaObjA64CollectRefLbls(cbIr, __th_3)
				__th_5 := xaObjA64CollectRefLbls(initIr, __th_4)
				return xaObjAddBcloFlbls(bcloRefs, bcloTbl, __th_5)
			}
		}()
		udata0 := xaBeA64X86dataToA64Loop(xaBuildUserDataShakenFns(modf, codeRefs, keptFns, keptFlbls), nil)
		udata := func() any { if alTruthy(saP) { return xaAppendFast(udata0, xaObjA64SaAnchorData()) }; return udata0 }()
		preRefs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjA64CollectRefLbls(udata, codeRefs) }()
		shaniP := alOr(usesJitP, func() any { return xaSbHasP("rt_sha256_blocks_shani", preRefs) })
		crc32cP := alOr(usesJitP, func() any { return xaSbHasP("rt_crc32c_hw", preRefs) })
		cpuDetP := alOr(
			usesJitP,
			func() any {
				return alAnd(
					(!alTruthy(appleP)),
					func() any {
						return alAnd((!alTruthy(libP)), func() any { return xaSbHasP("a64_detect_cpu_features", preRefs) })
					},
				)
			},
		)
		trampBase := xaAppendFast(
			xaObjA64RtTrampsShaken(
				alOr(appleP, func() any { return xaTgtAndroidP(tgtDesc) }),
				alOr(libP, func() any { return hasFfi }),
				usesJitP,
				xaSbHasP("rt_gc_run", rtNamesM),
				preRefs,
				shaniP,
				crc32cP,
				cpuDetP,
			),
			alTail(pswap),
		)
		pthrIr := func() any {
			if (alTruthy(appleP) ||
				((!alTruthy(usesJitP)) && (!(alTruthy(xaSbHasP("rt_thr_pthread_start", preRefs)))))) {
				return nil
			} else {
				return xaBeA64EmitPthreadStartTramp()
			}
		}()
		stubRefs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjA64CollectRefLbls(pthrIr, xaObjA64CollectRefLbls(trampBase, preRefs)) }()
		cstubs := func() any { if alTruthy(usesJitP) { return nil }; return xaObjA64CompactStubsLiveM(objAlts, rtNamesM, stubRefs, map[any]any{}, nil) }()
		trampIr := xaAppendFast(trampBase, cstubs)
		codeAll := xaObjFlattenIrsRev(
			[]any{
				entryIr,
				expIr,
				cbIr,
				trampIr,
				pthrIr,
				xaObjFlattenIrsRev(rtIrs, nil),
				xaObjFlattenIrsRev(uIrs, nil),
				initIr,
			},
			nil,
		)
		rtDataPal := xaBeA64RtDataPal(appleP)
		jitSyms := xaObjA64JitSyms(
			usesJitP,
			rtLblMap,
			trampIr,
			rtIrs,
			xaAppendFast(xaBeA64RtDataForOptsTgt(bcloRefs, nil, tgtDesc, minos), rtDataPal),
		)
		rtRaw0 := xaAppendFast(xaBeA64RtDataForOptsTgt(bcloRefs, jitSyms, tgtDesc, minos), rtDataPal)
		rtRaw := func() any { if alTruthy(usesJitP) { return rtRaw0 }; return xaObjA64ShakeRtDataLoop(rtRaw0, stubRefs, nil, nil, nil, nil) }()
		rtSplit := xaRtBssSplit(rtRaw, alSym("lbl"), alSym("zeros"))
		dataAll := xaAppendFast(alHead(rtSplit), udata)
		expCsyms := xaObjExportCSyms(exps, nil)
		gdefs := func() any { if alTruthy(libP) { return xaAppendFast(xaObjLifeNamesOpt(libPfx, ebP), expCsyms) }; return alCons("main", expCsyms) }()
		watch := xaObjStrSetLoop(gdefs, map[any]any{})
		_dup := xaObjA64CheckDupLabels(dataAll, watch, xaObjA64CheckDupLabels(codeAll, watch, map[any]any{}))
		_xcol := xaObjCheckExternCollisions(
			exts,
			xaObjA64LabelSet(
				dataAll,
				xaObjA64LabelSet(codeAll, xaObjPairKeySet(alTail(alTail(rtSplit)), map[any]any{})),
			),
		)
		return []any{
			codeAll,
			dataAll,
			alHead(alTail(rtSplit)),
			gdefs,
			alTail(alTail(rtSplit)),
			xaCmodXcmdbg(modf),
		}
	}
}

// Assemble an AArch64 ObjBundle from lowered IR in its own frame so `code-all`/`data-all` die before serialization.
func xaObjA64BuildBundle(ir any, libP any, libPfx any, minos any, sdk any, exts any, tgtDesc any) any {
	opts := []any{
		alCons(alSym("lib-p"), libP),
		alCons(alSym("lib-pfx"), func() any { if stringp(libPfx) { return libPfx }; return "" }()),
		alCons(alSym("minos"), xaObjParseVer(minos)),
		alCons(alSym("sdk"), xaObjParseVer(sdk)),
		alCons(alSym("bss-lbls"), nth(4, ir)),
	}
	bundle := xaObjLeafAttach(
		xaBeA64EmitObjBundle(nth(0, ir), nth(1, ir), nth(2, ir), nth(3, ir), nil, tgtDesc, opts),
		nth(0, ir),
		"aarch64",
		xaBeLeafGmExports(nth(3, ir), libP, libPfx),
	)
	_xchk := xaObjCheckExts(xaObjBExts(bundle), xaObjAllowedExtsTd(exts, tgtDesc))
	return bundle
}

// Emit AArch64 relocatable ELF64 or Apple Mach-O .o bytes from prepared cmod, user lmod, and target options.
// !caps: (!fs-ro !try)
func xaObjFinishA64(cmod0 any, lmod any, topFn any, fnLblMap any, dataMap any, libP any, libPfx any, minos any, sdk any, exps any, exts any, tgtDesc any, nurseryBytes any, checkP any) any {
	ir := xaObjA64BuildIr(
		cmod0,
		lmod,
		topFn,
		fnLblMap,
		dataMap,
		libP,
		libPfx,
		minos,
		exps,
		exts,
		tgtDesc,
		nurseryBytes,
		checkP,
	)
	dctx := nth(5, ir)
	bundle := xaObjA64BuildBundle(ir, libP, libPfx, minos, sdk, exts, tgtDesc)
	dbg := func() any { if (pairp(tgtDesc) && (!alTruthy(xaTgtWasmP(tgtDesc)))) { return nth(8, tgtDesc) }; return nil }()
	if alTruthy(xaTgtAppleP(tgtDesc)) {
		sp := func() any { if (dbg == nil) { return alCons(bundle, nil) }; return xaDwoSplitXdbgBundle(bundle) }()
		pb := xaObjPruneBssBundle(alHead(sp))
		obj := xaObjLeafAppleEmit(pb, tgtDesc)
		if (dbg == nil) {
			return obj
		} else {
			tt := xaCmodTyptbl(cmod0)
			extra := []any{
				alTail(sp),
				dctx,
				xaCmodXcmfuns(cmod0),
				func() any { if pairp(tt) { return alHead(tt) }; return nil }(),
				xaObjBLeafUnw(pb),
			}
			return xaDwarfObjMachoAddExt(obj, dbg, alCons(xaObjBLocals(pb), xaObjBGlobals(pb)), extra)
		}
	} else if (dbg == nil) {
		return xaObjElfEmit(bundle)
	} else {
		sp := xaDwoSplitXdbgBundle(bundle)
		obj := xaObjElfEmit(alHead(sp))
		tt := xaCmodTyptbl(cmod0)
		extra := []any{
			alTail(sp),
			dctx,
			xaCmodXcmfuns(cmod0),
			func() any { if pairp(tt) { return alHead(tt) }; return nil }(),
			xaObjBLeafUnw(alHead(sp)),
		}
		return xaDwarfObjAddExt(obj, dbg, extra)
	}
}

// Find the last '/' index in path string s, or -1 if none.
func xaObjLastSlashLoop(s any, i any, last any) any {
	if (i >= alLen(s)) {
		return last
	} else {
		return xaObjLastSlashLoop(
			s,
			alWrap((i + 1)),
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Return the filename basename component of a POSIX path.
func xaObjPathBasename(p any) any {
	idx := xaObjLastSlashLoop(p, 0, -1)
	if (idx < 0) {
		return p
	} else {
		return alSub(p, alWrap((idx + 1)), alLen(p))
	}
}

// Strip trailing underscores from an identifier string for Clang module naming.
func xaObjStripTrailUs(s any) any {
	n := alLen(s)
	if ((n > 0) && (alAt(s, alWrap((n - 1))) == 95)) {
		return xaObjStripTrailUs(alSub(s, 0, alWrap((n - 1))))
	} else {
		return s
	}
}

// Sanitize a filename stem into a valid Clang/Swift module identifier.
func xaObjSanitizeModnameLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if (c == 46) {
			return acc
		} else if (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 95)) {
			return xaObjSanitizeModnameLoop(s, alWrap((i + 1)), n, alCat(acc, alSub(s, i, alWrap((i + 1)))))
		} else {
			return xaObjSanitizeModnameLoop(s, alWrap((i + 1)), n, alCat(acc, "_"))
		}
	}
}

// Split a POSIX path into its non-empty, non-"." components (acc is the reversed component list so far).
func xaObjPathCompsLoop(p any, i any, seg any, acc any) any {
	if (i >= alLen(p)) {
		c := alSub(p, seg, i)
		return reverse(func() any { if ((alLen(c) == 0) || alEqual(c, ".")) { return acc }; return alCons(c, acc) }())
	} else if (alAt(p, i) == 47) {
		c := alSub(p, seg, i)
		return xaObjPathCompsLoop(
			p,
			alWrap((i + 1)),
			alWrap((i + 1)),
			func() any { if ((alLen(c) == 0) || alEqual(c, ".")) { return acc }; return alCons(c, acc) }(),
		)
	} else {
		return xaObjPathCompsLoop(p, alWrap((i + 1)), seg, acc)
	}
}

// Drop the common leading components of two component lists, returning (rest-a . rest-b).
func xaObjDropCommon(a any, b any) any {
	if (pairp(a) && pairp(b) && alEqual(alHead(a), alHead(b))) {
		return xaObjDropCommon(alTail(a), alTail(b))
	} else {
		return alCons(a, b)
	}
}

// Prepend one "../" per remaining modulemap-directory component onto the header suffix.
func xaObjDotdotLoop(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaObjDotdotLoop(alWrap((n - 1)), alCat("../", acc))
	}
}

// Join path components with "/".
func xaObjJoinComps(cs any, acc any) any {
	if (cs == nil) {
		return acc
	} else if (alLen(acc) == 0) {
		return xaObjJoinComps(alTail(cs), alHead(cs))
	} else {
		return xaObjJoinComps(alTail(cs), alCat(acc, alCat("/", alHead(cs))))
	}
}

// Return t when string s starts with "/".
func xaObjAbsPathP(s any) any {
	return ((alLen(s) > 0) && (alAt(s, 0) == 47))
}

// Resolve "." and ".." components lexically (".." above the root stays at the root); returns the normalized list.
func xaObjNormDotsLoop(cs any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(cs), "..") {
		return xaObjNormDotsLoop(alTail(cs), func() any { if pairp(acc) { return alTail(acc) }; return acc }())
	} else {
		return xaObjNormDotsLoop(alTail(cs), alCons(alHead(cs), acc))
	}
}

// Absolute normalized component list of path p, joining a relative p onto the absolute cwd first.
func xaObjAbsComps(p any, cwd any) any {
	return xaObjNormDotsLoop(
		func() any { if alTruthy(xaObjAbsPathP(p)) { return xaObjPathCompsLoop(p, 0, 0, nil) }; return xaAppendFast(xaObjPathCompsLoop(cwd, 0, 0, nil), xaObjPathCompsLoop(p, 0, 0, nil)) }(),
		nil,
	)
}

// Path of the header as written inside module.modulemap (clang resolves it against the modulemap's directory):
// both paths are made absolute against cwd and normalized, then the header is referenced relative to the
// modulemap directory, or by its absolute path when cwd is unknown for a relative input.
func xaObjModmapHdrRef(modmapPath any, hdrPath any, cwd any) any {
	cwdOk := alAnd(stringp(cwd), func() any { return xaObjAbsPathP(cwd) })
	if ((!alTruthy(cwdOk)) &&
		(!(alTruthy(xaObjAbsPathP(modmapPath)) && alTruthy(xaObjAbsPathP(hdrPath))))) {
		return hdrPath
	} else {
		mm := xaObjAbsComps(modmapPath, cwd)
		mmDir := func() any { if pairp(mm) { return reverse(alTail(reverse(mm))) }; return nil }()
		hc := xaObjAbsComps(hdrPath, cwd)
		pr := xaObjDropCommon(mmDir, hc)
		if pairp(alTail(pr)) {
			return xaObjDotdotLoop(xaListLen(alHead(pr)), xaObjJoinComps(alTail(pr), ""))
		} else {
			return alCat("/", xaObjJoinComps(hc, ""))
		}
	}
}

// Current working directory for modulemap header references, or nil when getcwd fails (or under the Stage-0 VM).
// !caps: (!fs-ro !try)
func xaObjSafeCwd() any {
	r := xaTry(
		func() any {
			return sysGetcwd()
		},
	)
	if (alEq(alVecRef(r, 0), alSym("ok")) && stringp(alVecRef(r, 1))) {
		return alVecRef(r, 1)
	} else {
		return nil
	}
}

// Return t when s is a valid Clang/Swift modulemap module identifier (C identifier, non-keyword).
func xaObjModnameOkP(s any) any {
	return xaFfiModulemapNameValidP(s)
}

// Derive the modulemap module name from the header file stem (Foo.h -> Foo), else lib-pfx, else AlienModule.
func xaObjModmapName(libPfx any, hdrPath any) any {
	b := xaObjPathBasename(hdrPath)
	s0 := xaObjSanitizeModnameLoop(b, 0, alLen(b), "")
	p0 := func() any { if stringp(libPfx) { return xaObjStripTrailUs(libPfx) }; return "" }()
	if alTruthy(xaObjModnameOkP(s0)) {
		return s0
	} else if alTruthy(xaObjModnameOkP(p0)) {
		return p0
	} else {
		return "AlienModule"
	}
}

// End-to-end multi-target object compiler with optional C99 header and Clang/Swift modulemap emission.
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObjOpts(forms any, tgtDesc any, outObjPath any, libP any, libPfx any, hdrPath any, modmapPath any, minos any, sdk any, capsStr any, shk any, o2 any, contracts any, tcMode any, nurseryBytes any) any {
	return xaCompileAirObjOptsStash(
		forms,
		tgtDesc,
		outObjPath,
		libP,
		libPfx,
		hdrPath,
		modmapPath,
		minos,
		sdk,
		capsStr,
		shk,
		o2,
		contracts,
		tcMode,
		nurseryBytes,
		nil,
	)
}

// Frontend, AIR-H lowering, and AIR-L optimization stage for object builds; returns only the minimized payload
// `(cmod0p lmod top-fn fn-lbl-map data-map exps exts)` so `forms` and `hmod` die before target codegen.
// !caps: (!io !fs-ro !try !jit)
func xaObjPrepLmod(forms any, td any, libP any, pfx any, minos any, sdk any, capsStr any, shk any, o2 any, contracts any, tcMode any, allowStash any) any {
	return xaObjPrepLmodFpc(
		forms,
		td,
		libP,
		pfx,
		minos,
		sdk,
		capsStr,
		shk,
		o2,
		contracts,
		tcMode,
		allowStash,
		nil,
	)
}

// Collect `xa-air-par-lower-chunk` results into `(funcs . data)`, propagating the first worker error in LPT bucket order if any.
// local
func xaObjCollectLowerRes(resVec any, i int64, n int64, faccRev any, daccRev any) any {
	if (i >= n) {
		return xaAirOk(alCons(reverse(faccRev), reverse(daccRev)))
	} else {
		cr := alVecRef(resVec, i)
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			pl := alTail(cr)
			return xaObjCollectLowerRes(
				resVec,
				alWrap((i + 1)),
				n,
				xaRevPrepend(alHead(pl), faccRev),
				xaRevPrepend(alTail(pl), daccRev),
			)
		}
	}
}

// Lower `cmod` to AIR-H using deterministic LPT `pmap-vec` when `>= 64` defs and no FFI callbacks.
// local
func xaObjLowerCmodPar(cmod any, topFn any) any {
	if (xaListLen(xaCmodXcmfunord(cmod)) < 64) {
		return xaAirLLowerModCmodOpts(cmod, topFn, []any{"module", true, nil})
	} else {
		cbMap := xaFfiCollectCallbackMap(cmod)
		hasCb := ((!(cbMap == nil)) && (alLen(cbMap) > 0))
		if alTruthy(hasCb) {
			return xaAirLLowerModCmodOpts(cmod, topFn, []any{"module", true, nil})
		} else {
			tfn := func() any {
				if (topFn == nil) {
					return "xa_main"
				} else if (stringp(topFn) && (alLen(topFn) > 0)) {
					return topFn
				} else {
					ts := xaAirIdentStr(topFn)
					if stringp(ts) {
						return ts
					} else {
						return "xa_main"
					}
				}
			}()
			sr := xaAirLScanCmod(cmod, tfn, nil)
			if alTruthy(xaAirErrP(sr)) {
				return sr
			} else {
				sigs := nth(0, alTail(sr))
				defs := nth(1, alTail(sr))
				n := xaListLen(defs)
				pureClo := xaAirLCmodPureCloP(cmod, true)
				hasExt := xaAirLHasExternCSigsP(sigs)
				mr := func() any {
					if (n < 64) {
						return xaAirParLowerChunk([]any{0, defs, sigs, tfn, pureClo})
					} else {
						chunks := xaAirLptPartition(xaAirWeightDefsLoop(defs, nil), xaAirChooseNchunks(n, nil))
						tasks := xaAirMkLowerTasks(chunks, 0, sigs, tfn, pureClo, nil)
						return xaObjCollectLowerRes(pmapVec(xaAirParLowerChunk, tasks), 0, alLen(tasks), nil, nil)
					}
				}()
				if alTruthy(xaAirErrP(mr)) {
					return mr
				} else {
					fns0 := alHead(alTail(mr))
					fns := xaAirLTagModLocals(xaAirLFixEffectsOpts(fns0, nil), cmod, tfn, cbMap)
					mattrs := []any{"target-independent"}
					return xaAirOk(xaAirMkMod("module", alTail(alTail(mr)), fns, mattrs))
				}
			}
		}
	}
}

// `xa-obj-prep-lmod` with explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for `--` CLI fallback).
// !caps: (!io !fs-ro !try !jit)
func xaObjPrepLmodFpc(forms any, td any, libP any, pfx any, minos any, sdk any, capsStr any, shk any, o2 any, contracts any, tcMode any, allowStash any, fpContract any) any {
	fsP := (pairp(o2) && alEq(alHead(o2), alSym("fs")))
	o2Real := func() any { if alTruthy(fsP) { return alTail(o2) }; return o2 }()
	o0P := alEq(o2Real, alSym("o0"))
	mtOpts := xaMtOptsMkCli(td, true, libP, pfx, minos, sdk, xaBeA64CliLseP())
	cmod0a := xaXaoCmodFpContractMode(
		xaAirPrepCmodMtStash(
			forms,
			capsStr,
			shk,
			func() any { if alTruthy(o0P) { return nil }; return o2Real }(),
			contracts,
			tcMode,
			mtOpts,
			allowStash,
		),
		fpContract,
	)
	wdbg := func() any { if (alTruthy(xaTgtWasmP(td)) && (!(nth(8, td) == nil))) { return alGet(nth(8, td), "dbg") }; return nil }()
	odbg := func() any { if (pairp(td) && (!alTruthy(xaTgtWasmP(td)))) { return nth(8, td) }; return nil }()
	dctx := func() any {
		if (!(wdbg == nil)) {
			return xaDwsCtx(nth(1, wdbg))
		} else if (pairp(odbg) && (xaListLen(odbg) > 5)) {
			return nth(5, odbg)
		} else {
			return nil
		}
	}()
	cmod0 := func() any { if (dctx == nil) { return cmod0a }; return xaCmodUpd(cmod0a, _dbg, dctx) }()
	ffi := xaCmodFfi(cmod0)
	exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
	exps := func() any { if pairp(ffi) { return alTail(ffi) }; return nil }()
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	lr := xaObjLowerCmodPar(cmod0, topFn)
	hmod0 := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	hmod1 := func() any { if alTruthy(xaObjWasmNoSimdP(td)) { return xaObjNoLoopVecMod(hmod0) }; return hmod0 }()
	hmod2 := func() any { if alTruthy(xaObjWasmCompactP(td)) { return xaObjAddFnAttrMod(hmod1, "wasm-compact") }; return hmod1 }()
	hmod2b := func() any {
		if alTruthy(xaTgtWasmP(td)) {
			return xaObjAddFnAttrMod(hmod2, "tgt-wasm")
		} else if alTruthy(xaTgtA64P(td)) {
			return xaObjAddFnAttrMod(hmod2, "tgt-a64")
		} else {
			return hmod2
		}
	}()
	hmod3 := func() any { if alEq(o2Real, alSym("size")) { return xaObjAddFnAttrMod(hmod2b, "opt-size") }; return hmod2b }()
	hmod4 := func() any {
		if alTruthy(o0P) {
			return xaAirMkMod(
				xaAirModName(hmod3),
				xaAirModData(hmod3),
				xaAirModFuncs(hmod3),
				alCons("opt-o0", xaAirModAttrs(hmod3)),
			)
		} else {
			return hmod3
		}
	}()
	hmod := func() any {
		if alTruthy(fsP) {
			return xaAirMkMod(
				xaAirModName(hmod4),
				xaAirModData(hmod4),
				xaAirModFuncs(hmod4),
				alCons("freestanding", xaAirModAttrs(hmod4)),
			)
		} else {
			return hmod4
		}
	}()
	modData := xaAirModData(hmod)
	dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
	lmod0 := xaAirOptCompileHmod(o0P, hmod)
	lmod := func() any { if alTruthy(xaTgtWasmP(td)) { return xaObjWasmUnspecPrintMod(lmod0) }; return lmod0 }()
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
	lamDacc := xaAirEmitLamClosLoop(lfuncs, fnLblMap, topFn, xaCmodXcmfuns(cmod0), xaCmodXcmdata(cmod0))
	cmod0b := xaCmodUpd(cmod0, _data, lamDacc)
	cmod0p := xaAirPreinternDataLoop(modData, cmod0b)
	return []any{cmod0p, lmod, topFn, fnLblMap, dataMap, exps, exts}
}

// Rewrite `rt_b_print_str` / `rt_b_print_err_str` calls back to `rt_b_print` / `rt_b_print_err` for wasm32
// so `xa-be-wasm-spec-print-mod` applies its inline Wasm string-print specialization.
// local
func xaObjWasmUnspecName(nm any) any {
	if alEqual(nm, "rt_b_print_str") {
		return "rt_b_print"
	} else if alEqual(nm, "rt_b_print_err_str") {
		return "rt_b_print_err"
	} else {
		return nil
	}
}

// Rewrite `call.rt` instructions `i..n-1` in block instruction vector `insts` for `xa-obj-wasm-unspec-print-mod`.
// local
func xaObjWasmUnspecInsts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		rep := func() any { if (alEqual(op, "call.rt") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return xaObjWasmUnspecName(alStr(xaAirVOpArg1(alHead(args)))) }; return nil }()
		return xaObjWasmUnspecInsts(
			insts,
			alWrap((i + 1)),
			n,
			alCons(func() any {
				if (rep == nil) {
					return ins
				} else {
					return xaAirMkInst(
						xaAirInstDsts(ins),
						op,
						alCons([]any{alSym("imm-sym"), rep}, alTail(args)),
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				}
			}(), acc),
		)
	}
}

// Rewrite `tailcall.rt` terminators and block instructions `bi..nb-1` in `blks` for `xa-obj-wasm-unspec-print-mod`.
// local
func xaObjWasmUnspecBlks(blks any, bi any, nb any, acc any) any {
	if (bi >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		t0 := xaAirBlkTerm(b)
		top := func() any { if (t0 == nil) { return "" }; return alStr(xaAirTermOp(t0)) }()
		targs := func() any { if (t0 == nil) { return nil }; return xaAirTermArgs(t0) }()
		trep := func() any {
			if (alEqual(top, "tailcall.rt") &&
				pairp(targs) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
				return xaObjWasmUnspecName(alStr(xaAirVOpArg1(alHead(targs))))
			} else {
				return nil
			}
		}()
		t1 := func() any {
			if (trep == nil) {
				return t0
			} else {
				return xaAirMkTerm(
					top,
					alCons([]any{alSym("imm-sym"), trep}, alTail(targs)),
					xaAirTermSrc(t0),
					xaAirTermAttrs(t0),
				)
			}
		}()
		return xaObjWasmUnspecBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			alCons(xaAirMkBlk(
				xaAirBlkId(b),
				xaAirBlkName(b),
				xaAirBlkParams(b),
				xaObjWasmUnspecInsts(insts, 0, xaAirVNinsts(insts), nil),
				t1,
				xaAirBlkAttrs(b),
			), acc),
		)
	}
}

// Apply `xa-obj-wasm-unspec-blks` across all functions in `fns`.
// local
func xaObjWasmUnspecFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		f := alHead(fns)
		blks := xaAirFnBlocks(f)
		return xaObjWasmUnspecFns(
			alTail(fns),
			alCons(xaAirMkFn(
				xaAirFnName(f),
				xaAirFnParams(f),
				xaAirFnRets(f),
				xaAirFnEffects(f),
				xaAirFnCaps(f),
				xaObjWasmUnspecBlks(blks, 0, xaAirVNblks(blks), nil),
				xaAirFnValtbl(f),
				xaAirFnValord(f),
				xaAirFnBlkidx(f),
				xaAirFnAttrs(f),
			), acc),
		)
	}
}

// Restore `rt_b_print`/`rt_b_print_err` names in lowered `lmod` for wasm32 so Wasm diet specializes them inline.
// local
func xaObjWasmUnspecPrintMod(lmod any) any {
	return xaAirMkMod(
		xaAirModName(lmod),
		xaAirModData(lmod),
		xaObjWasmUnspecFns(xaAirModFuncs(lmod), nil),
		xaAirModAttrs(lmod),
	)
}

// True when a wasm32 descriptor carries --wasm-no-simd (or the --wasm-embedded preset) in its slot-8 option map.
func xaObjWasmNoSimdP(td any) any {
	wo := nth(8, td)
	return alAnd(
		(!(wo == nil)),
		func() any {
			return alAnd(xaTgtWasmP(td), func() any { return (!(alGet(wo, "no-simd") == nil)) })
		},
	)
}

// True when a wasm32 descriptor carries --wasm-compact in its slot-8 option map.
func xaObjWasmCompactP(td any) any {
	wo := nth(8, td)
	return alAnd(
		(!(wo == nil)),
		func() any {
			return alAnd(xaTgtWasmP(td), func() any { return (!(alGet(wo, "compact") == nil)) })
		},
	)
}

// Prepend function attribute `attr` onto every user function of `hmod` (preserving order).
func xaObjAddFnAttrMod(hmod any, attr any) any {
	return xaAirMkMod(
		xaAirModName(hmod),
		xaAirModData(hmod),
		xaObjAddFnAttrFns(xaAirModFuncs(hmod), attr, nil),
		xaAirModAttrs(hmod),
	)
}

// `xa-obj-add-fn-attr-mod` over a function list, preserving order.
func xaObjAddFnAttrFns(fns any, attr any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		f := alHead(fns)
		return xaObjAddFnAttrFns(
			alTail(fns),
			attr,
			alCons(xaAirMkFn(
				xaAirFnName(f),
				xaAirFnParams(f),
				xaAirFnRets(f),
				xaAirFnEffects(f),
				xaAirFnCaps(f),
				xaAirFnBlocks(f),
				xaAirFnValtbl(f),
				xaAirFnValord(f),
				xaAirFnBlkidx(f),
				alCons(attr, xaAirFnAttrs(f)),
			), acc),
		)
	}
}

// Mark every user function `no-loop-vec` (the attribute of a `'no-vec` definition), so the AIR-L loop vectorizer
// keeps --wasm-no-simd loops scalar instead of emitting v.* ops the backend would reject.
func xaObjNoLoopVecMod(hmod any) any {
	return xaAirMkMod(
		xaAirModName(hmod),
		xaAirModData(hmod),
		xaObjNoLoopVecFns(xaAirModFuncs(hmod), nil),
		xaAirModAttrs(hmod),
	)
}

// xa-obj-no-loop-vec-mod over a function list, preserving order.
func xaObjNoLoopVecFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		f := alHead(fns)
		return xaObjNoLoopVecFns(
			alTail(fns),
			alCons(xaAirMkFn(
				xaAirFnName(f),
				xaAirFnParams(f),
				xaAirFnRets(f),
				xaAirFnEffects(f),
				xaAirFnCaps(f),
				xaAirFnBlocks(f),
				xaAirFnValtbl(f),
				xaAirFnValord(f),
				xaAirFnBlkidx(f),
				alCons("no-loop-vec", xaAirFnAttrs(f)),
			), acc),
		)
	}
}

// Test hook (`--call xa-obj-wasm-nosimd-check-cli -- IN.air`): compile every function of the AIR-L module in IN.air
// with the wasm32 backend under --wasm-no-simd, so an explicit SIMD op or a v128 value must fail closed.
// !caps: (!io !fs-ro)
func xaObjWasmNosimdCheckCli() any {
	pr := xaAirParseMod(alHead(xaStdParseLisp(readFile(alHead(xaObjCliAfterDd(sysArgv()))))))
	m := func() any { if alTruthy(xaAirErrP(pr)) { return func() any { panic(alTail(pr)) }() }; return alTail(pr) }()
	mc := alPut(alPut(alPut(map[any]any{}, "nogc", map[any]any{}), "fns", map[any]any{}), "wo", alPut(map[any]any{}, "no-simd", true))
	xaBeWasmCompileFns(xaAirModFuncs(m), nil, nil, true, mc, nil)
	print("wasm32 --wasm-no-simd: compiled without SIMD")
	return 0
}

// Dispatch object backend emission by ISA in tail position so `prep` drops before serialization completes.
// !caps: (!fs-ro !exec !try)
func xaObjFinishIsa(prep any, td any, libP any, pfx any, minos any, sdk any, nurseryBytes any, checkP any, shk any) any {
	isa := xaTgtIsa(td)
	if alEqual(isa, "x86-64") {
		return xaObjFinishX64(
			nth(0, prep),
			nth(1, prep),
			nth(2, prep),
			nth(3, prep),
			nth(4, prep),
			libP,
			pfx,
			nth(5, prep),
			nth(6, prep),
			td,
			nurseryBytes,
			checkP,
		)
	} else if alEqual(isa, "aarch64") {
		return xaObjFinishA64(
			nth(0, prep),
			nth(1, prep),
			nth(2, prep),
			nth(3, prep),
			nth(4, prep),
			libP,
			pfx,
			minos,
			sdk,
			nth(5, prep),
			nth(6, prep),
			td,
			nurseryBytes,
			checkP,
		)
	} else if alEqual(isa, "wasm32") {
		return xaBeWasmCompileModOptsV(
			nth(0, prep),
			nth(1, prep),
			nth(2, prep),
			nth(3, prep),
			nth(4, prep),
			libP,
			pfx,
			nth(5, prep),
			nth(6, prep),
			td,
			nurseryBytes,
			shk,
			checkP,
		)
	} else {
		panic(alCat("xa-compile-air-obj: unsupported target ISA: ", alStr(isa)))
	}
}

// `xa-compile-air-obj-opts` with `allow-stash` (`--eval-host`): admits the host actor stash ops for the trusted
// evaluator, the object-build twin of `xa-compile-air-m4b-elf-eval` (native macOS `build/alien-eval`).
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObjOptsStash(forms any, tgtDesc any, outObjPath any, libP any, libPfx any, hdrPath any, modmapPath any, minos any, sdk any, capsStr any, shk any, o2 any, contracts any, tcMode any, nurseryBytes any, allowStash any) any {
	return xaCompileAirObjOptsIr(
		forms,
		tgtDesc,
		outObjPath,
		libP,
		libPfx,
		hdrPath,
		modmapPath,
		minos,
		sdk,
		capsStr,
		shk,
		o2,
		contracts,
		tcMode,
		nurseryBytes,
		allowStash,
		nil,
	)
}

// Materialize and verify user AIR before dispatching to the checked native object backend.
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObjOptsIr(forms any, tgtDesc any, outObjPath any, libP any, libPfx any, hdrPath any, modmapPath any, minos any, sdk any, capsStr any, shk any, o2 any, contracts any, tcMode any, nurseryBytes any, allowStash any, checkP any) any {
	return xaCompileAirObjOptsIrFpc(
		forms,
		tgtDesc,
		outObjPath,
		libP,
		libPfx,
		hdrPath,
		modmapPath,
		minos,
		sdk,
		capsStr,
		shk,
		o2,
		contracts,
		tcMode,
		nurseryBytes,
		allowStash,
		checkP,
		nil,
	)
}

// Fail closed when an object, header, or modulemap output path already exists as a symlink, FIFO, directory, or device.
// local
// !caps: (!fs-ro !try)
func xaObjCheckOutPathSafe(path any, label any) any {
	r := xaTry(
		func() any {
			return sysLstat(path)
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) &&
		pairp(alAt(r, 1)) &&
		(!((nth(2, alAt(r, 1)) & 61440) == 32768))) {
		panic(alCat("Security error: refusing symlink or non-regular ", alCat(label, alCat(" path: ", path))))
	} else {
		return true
	}
}

// `xa-compile-air-obj-opts-ir` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil`).
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObjOptsIrFpc(forms any, tgtDesc any, outObjPath any, libP any, libPfx any, hdrPath any, modmapPath any, minos any, sdk any, capsStr any, shk any, o2 any, contracts any, tcMode any, nurseryBytes any, allowStash any, checkP any, fpContract any) any {
	td := func() any { if stringp(tgtDesc) { return xaTgtLookup(tgtDesc) }; return tgtDesc }()
	_tchk := func() any { if (td == nil) { return func() any { panic(alCat("Target error: unknown target: ", alStr(tgtDesc))) }() }; return true }()
	_ichk := func() any { if (alTruthy(xaTgtIosP(td)) && (!alTruthy(libP))) { return func() any { panic(alCat("Target error: ", alCat(xaTgtName(td), " requires --lib (iOS targets are library-only)"))) }() }; return true }()
	hasHdr := (stringp(hdrPath) && (alLen(hdrPath) > 0))
	hasMm := (stringp(modmapPath) && (alLen(modmapPath) > 0))
	_mchk := func() any { if (alTruthy(hasMm) && (!alTruthy(hasHdr))) { return func() any { panic("Target error: --emit-modulemap requires --emit-header <path>") }() }; return true }()
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	prep := xaObjPrepLmodFpc(
		forms,
		td,
		libP,
		pfx,
		minos,
		sdk,
		capsStr,
		shk,
		o2,
		contracts,
		tcMode,
		allowStash,
		fpContract,
	)
	ffi := func() any { if alTruthy(hasHdr) { return alCons(nth(5, prep), nth(6, prep)) }; return nil }()
	fsP := xaAirVHasAttrP(xaAirModAttrs(nth(1, prep)), "freestanding")
	hasEb := alAnd(xaFfiTgtHasEbHostP(td), func() any { return (!alTruthy(fsP)) })
	_verify := func() any { if alTruthy(checkP) { return xaAirM4bVerifyUser(nth(1, prep)) }; return true }()
	objBytes := xaObjFinishIsa(prep, td, libP, pfx, minos, sdk, nurseryBytes, checkP, shk)
	hdrText := func() any { if alTruthy(hasHdr) { return xaFfiEmitHeaderForTgtOpts(alHead(ffi), alTail(ffi), pfx, td, hasEb) }; return nil }()
	mmText := func() any {
		if alTruthy(hasMm) {
			return xaFfiEmitModulemap(
				xaObjModmapName(pfx, hdrPath),
				xaObjModmapHdrRef(modmapPath, hdrPath, xaObjSafeCwd()),
			)
		} else {
			return nil
		}
	}()
	if alTruthy(hasHdr) {
		xaObjCheckOutPathSafe(hdrPath, "--emit-header")
	} else {
		_ = true
	}
	if alTruthy(hasMm) {
		xaObjCheckOutPathSafe(modmapPath, "--emit-modulemap")
	} else {
		_ = true
	}
	xaObjCheckOutPathSafe(outObjPath, "--out-obj")
	if alTruthy(hasHdr) {
		writeFile(hdrPath, hdrText)
	}
	if alTruthy(hasMm) {
		writeFile(modmapPath, mmText)
	}
	xaObjWriteFile(outObjPath, objBytes)
	return outObjPath
}

// End-to-end multi-target object compiler: frontend -> FFI validation -> optional C99 header -> AIR-L -> live RT -> .o/.obj/.wasm.
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObj(forms any, tgtDesc any, outObjPath any, libP any, libPfx any, hdrPath any, minos any, sdk any, capsStr any, shk any, o2 any, contracts any, tcMode any) any {
	return xaCompileAirObjOpts(
		forms,
		tgtDesc,
		outObjPath,
		libP,
		libPfx,
		hdrPath,
		nil,
		minos,
		sdk,
		capsStr,
		shk,
		o2,
		contracts,
		tcMode,
		4194304,
	)
}

// Skip argv tokens up to and including the first "--" delimiter.
func xaObjCliAfterDd(av any) any {
	if (av == nil) {
		return nil
	} else if alEqual(alHead(av), "--") {
		return alTail(av)
	} else {
		return xaObjCliAfterDd(alTail(av))
	}
}

// Match the ELF/XAO verification flag only in the first slot after the real option delimiter.
// local
func xaCliVerifyIrLoop(av any) any {
	if (av == nil) {
		return nil
	} else {
		a := alHead(av)
		rest := alTail(av)
		if alEqual(a, "--") {
			return (pairp(rest) && alEqual(alHead(rest), "--verify-ir"))
		} else if alTruthy(xaCliValFlagP(a)) {
			if pairp(rest) {
				return xaCliVerifyIrLoop(alTail(rest))
			} else {
				return nil
			}
		} else {
			return xaCliVerifyIrLoop(rest)
		}
	}
}

// Read the opt-in driver flag, returning nil in Stage-0 where sys-argv is unavailable.
// Also serves as the CLI capability probe, so older compilers cannot silently skip verification.
// !caps: (!io !try)
func xaCliVerifyIrP() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) {
		return xaCliVerifyIrLoop(alTail(alAt(r, 1)))
	} else {
		return nil
	}
}

// Split a newline-delimited manifest string into trimmed non-empty file path lines.
func xaObjSplitLinesLoop(s any, i any, n any, cur any, acc any) any {
	if (i >= n) {
		return reverse(func() any { if (alLen(cur) > 0) { return alCons(cur, acc) }; return acc }())
	} else {
		c := alAt(s, i)
		if ((c == 10) || (c == 13)) {
			return xaObjSplitLinesLoop(
				s,
				alWrap((i + 1)),
				n,
				"",
				func() any { if (alLen(cur) > 0) { return alCons(cur, acc) }; return acc }(),
			)
		} else {
			return xaObjSplitLinesLoop(s, alWrap((i + 1)), n, alCat(cur, alSub(s, i, alWrap((i + 1)))), acc)
		}
	}
}

// Parse all .aln source files listed in paths and concatenate their S-expression forms in order.
// !caps: !fs-ro
func xaObjReadFormsLoop(paths any, acc any) any {
	if (paths == nil) {
		return reverse(acc)
	} else {
		src := readFile(alHead(paths))
		fs := xaStdParseLisp(src)
		return xaObjReadFormsLoop(alTail(paths), xaRevPrepend(fs, acc))
	}
}

// Parse --call xa-compile-air-obj-cli -- ... argv into an options map (accepts nil opts as an empty map).
func xaObjCliParse(av any, opts any) any {
	opts_2 := func() any { if (opts == nil) { return map[any]any{} }; return opts }()
	if (av == nil) {
		return opts_2
	} else {
		a := alHead(av)
		rest := alTail(av)
		if alEqual(a, "--target") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "target", alHead(rest)))
		} else if alEqual(a, "--out-obj") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "out-obj", alHead(rest)))
		} else if alEqual(a, "--gc-size") {
			if (rest == nil) {
				panic("xa-compile-air-obj-cli: missing --gc-size value")
			} else {
				return xaObjCliParse(alTail(rest), alPut(opts_2, "gc-size", alHead(rest)))
			}
		} else if alEqual(a, "--lib") {
			return xaObjCliParse(rest, alPut(opts_2, "lib", true))
		} else if alEqual(a, "--freestanding") {
			return xaObjCliParse(rest, alPut(opts_2, "freestanding", true))
		} else if alEqual(a, "--lib-prefix") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "lib-prefix", alHead(rest)))
		} else if alEqual(a, "--lib-tc") {
			v := func() any { if (rest == nil) { return "" }; return alHead(rest) }()
			if (alEqual(v, "gs") || alEqual(v, "r15")) {
				return xaObjCliParse(alTail(rest), alPut(opts_2, "lib-tc", v))
			} else {
				panic(alCat("xa-compile-air-obj-cli: invalid --lib-tc value: ", v, " (expected gs or r15)"))
			}
		} else if ((alLen(a) > 9) && alEqual(alSub(a, 0, 9), "--lib-tc=")) {
			v := alSub(a, 9, alLen(a))
			if (alEqual(v, "gs") || alEqual(v, "r15")) {
				return xaObjCliParse(rest, alPut(opts_2, "lib-tc", v))
			} else {
				panic(alCat("xa-compile-air-obj-cli: invalid --lib-tc value: ", v, " (expected gs or r15)"))
			}
		} else if alEqual(a, "--emit-header") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "emit-header", alHead(rest)))
		} else if alEqual(a, "--emit-modulemap") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "emit-modulemap", alHead(rest)))
		} else if alEqual(a, "--minos") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "minos", alHead(rest)))
		} else if alEqual(a, "--sdk-version") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "sdk-version", alHead(rest)))
		} else if alEqual(a, "-O0") {
			return xaObjCliParse(rest, alPut(opts_2, "o2", alSym("o0")))
		} else if alEqual(a, "-O1") {
			return xaObjCliParse(rest, alPut(opts_2, "o2", nil))
		} else if alEqual(a, "-O2") {
			return xaObjCliParse(rest, alPut(opts_2, "o2", true))
		} else if alEqual(a, "-Os") {
			return xaObjCliParse(rest, alPut(opts_2, "o2", alSym("size")))
		} else if alEqual(a, "--caps") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "caps", alHead(rest)))
		} else if alEqual(a, "--no-typecheck") {
			return xaObjCliParse(rest, alPut(opts_2, "tc", true))
		} else if alEqual(a, "--strict-types") {
			return xaObjCliParse(rest, alPut(opts_2, "tc", alSym("strict")))
		} else if alEqual(a, "--strict-c-abi") {
			return xaObjCliParse(rest, alPut(opts_2, "strict-c-abi", true))
		} else if alEqual(a, "--win64-leaf-tier2") {
			return xaObjCliParse(rest, alPut(opts_2, "win64-leaf-tier2", true))
		} else if alEqual(a, "--shake") {
			return xaObjCliParse(rest, alPut(opts_2, "shake", true))
		} else if alEqual(a, "--no-shake") {
			return xaObjCliParse(rest, alPut(opts_2, "shake", nil))
		} else if alEqual(a, "--check-contracts") {
			return xaObjCliParse(rest, alPut(opts_2, "contracts", true))
		} else if alEqual(a, "--verify-ir") {
			return xaObjCliParse(rest, alPut(opts_2, "verify-ir", true))
		} else if (alEqual(a, "--fp-contract=fast") || alEqual(a, "--fp-contract=off")) {
			return xaObjCliParse(rest, alPut(opts_2, "fp-contract", alSub(a, 14, alLen(a))))
		} else if alEqual(a, "--eval-host") {
			return xaObjCliParse(rest, alPut(opts_2, "eval-host", true))
		} else if (alEqual(a, "--a64-lse") || alEqual(a, "--no-a64-lse")) {
			return xaObjCliParse(rest, alPut(opts_2, "a64-lse", alEqual(a, "--a64-lse")))
		} else if (alEqual(a, "--a64-dotprod") || alEqual(a, "--no-a64-dotprod")) {
			return xaObjCliParse(rest, opts_2)
		} else if alEqual(a, "--file") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "file", alHead(rest)))
		} else if alEqual(a, "--aln-manifest") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "manifest", alHead(rest)))
		} else if alEqual(a, "--mod-cache") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "mod-cache", alHead(rest)))
		} else if alEqual(a, "--mod-cache-comp-fp") {
			return xaObjCliParse(alTail(rest), alPut(opts_2, "mod-cache-comp-fp", alHead(rest)))
		} else if ((alLen(a) > 7) && alEqual(alSub(a, 0, 7), "--wasm-")) {
			return xaObjCliWasmOpt(a, rest, opts_2)
		} else {
			return xaDwarfObjCliOpt(a, rest, opts_2)
		}
	}
}

// Return the value of option `k` parsed by `xa-obj-cli-parse` over argv list `av`.
func xaObjCliParseGet(av any, k any) any {
	return alGet(xaObjCliParse(av, nil), k)
}

// Parse a plain decimal wasm32 page count in 1..65536, failing closed on any non-digit or out-of-range value.
func xaObjCliWasmPages(raw any, flag any) any {
	n := func() any { if ((alLen(raw) == 0) || (alLen(raw) > 5) || (!(alEqual(stringFind(raw, ":", 0), -1)))) { return nil }; return xaParseUintUntil(alCat(raw, ":"), 0, alWrap((alLen(raw) + 1)), 58, 0, nil) }()
	if ((n == nil) || (n < 1) || (n > 65536)) {
		panic(alCat(flag, " expects a page count from 1 to 65536, got: ", raw))
	} else {
		return n
	}
}

// Parse a decimal KiB stack size in 128..16384 for `--wasm-stack-size`.
func xaObjCliWasmStackKib(raw any, flag any) any {
	n := func() any { if ((alLen(raw) == 0) || (alLen(raw) > 10) || (!(alEqual(stringFind(raw, ":", 0), -1)))) { return nil }; return xaParseUintUntil(alCat(raw, ":"), 0, alWrap((alLen(raw) + 1)), 58, 0, nil) }()
	if ((n == nil) || (n < 128) || (n > 16384)) {
		panic(alCat(flag, " expects a KiB stack size from 128 to 16384, got: ", raw))
	} else {
		return n
	}
}

// Parse one opt-in wasm32 flag into the "wasm" option map: --wasm-no-eh, --wasm-no-simd, --wasm-no-tail-call,
// --wasm-compact, --wasm-strip, --wasm-import-memory, --wasm-min-pages <1..65536>, --wasm-max-pages <1..65536>,
// --wasm-stack-size <128..16384>, and the --wasm-embedded preset (all five embedded flags, minimal pages unless set).
func xaObjCliWasmOpt(a any, rest any, opts any) any {
	wo := func() any {
		m := alGet(opts, "wasm")
		if (m == nil) {
			return map[any]any{}
		} else {
			return m
		}
	}()
	k := alSub(a, 7, alLen(a))
	if (alEqual(k, "min-pages") || alEqual(k, "max-pages")) {
		raw := func() any { if (rest == nil) { return "" }; return alHead(rest) }()
		n := xaObjCliWasmPages(raw, a)
		return xaObjCliParse(alTail(rest), alPut(opts, "wasm", alPut(wo, k, n)))
	} else if alEqual(k, "stack-size") {
		raw := func() any { if (rest == nil) { return "" }; return alHead(rest) }()
		n := xaObjCliWasmStackKib(raw, a)
		return xaObjCliParse(alTail(rest), alPut(opts, "wasm", alPut(wo, "stack-kib", n)))
	} else if alEqual(k, "embedded") {
		return xaObjCliParse(
			rest,
			alPut(opts, "wasm", alPut(alPut(alPut(alPut(alPut(alPut(wo, "min-pages", func() any {
				n := alGet(wo, "min-pages")
				if (n == nil) {
					return 1
				} else {
					return n
				}
			}()), "no-eh", true), "no-simd", true), "no-tail-call", true), "compact", true), "strip", true)),
		)
	} else if (alEqual(k, "no-eh") ||
		alEqual(k, "no-simd") ||
		alEqual(k, "no-tail-call") ||
		alEqual(k, "compact") ||
		alEqual(k, "strip") ||
		alEqual(k, "import-memory")) {
		return xaObjCliParse(rest, alPut(opts, "wasm", alPut(wo, k, true)))
	} else {
		panic(alCat("xa-compile-air-obj-cli: unknown option: ", a))
	}
}

// Validate the decimal size and apply the native startup minimum and page rounding.
func xaObjMainNurseryBytes(raw any) any {
	if (raw == nil) {
		return 4194304
	} else {
		n := alLen(raw)
		s := func() any { if (n <= 18) { return alCat(raw, ":") }; return ":" }()
		v := xaParseUintUntil(s, 0, alLen(s), 58, 0, nil)
		if ((v == nil) || (v > 4294967296) || (!(alEqual(stringFind(raw, ":", 0), -1)))) {
			panic("--gc-size expects a decimal integer from 0 to 4294967296")
		} else {
			bounded := func() any {
				if (v < 65536) {
					return 65536
				} else if (v > 1073741824) {
					return 1073741824
				} else {
					return v
				}
			}()
			return (alWrap((bounded + 4095)) & -4096)
		}
	}
}

// Target-aware --gc-size nursery for an object's process entry point: xa-obj-main-nursery-bytes, rounded up to the
// 16 KiB page of Apple Silicon (Darwin / iOS arm64) so the nursery ends on a page boundary there (the 1 GiB cap and
// the 4 MiB default are already 16 KiB multiples).
func xaObjMainNurseryBytesTd(raw any, td any) any {
	nb := xaObjMainNurseryBytes(raw)
	if (pairp(td) && alTruthy(xaTgtAppleP(td))) {
		return (alWrap((nb + 16383)) & -16384)
	} else {
		return nb
	}
}

// 0-arg CLI entrypoint invoked via `alien-compiler --call xa-compile-air-obj-cli -- ...`.
// Routes freestanding `*-none` targets directly to `xa-fs-compile-cli` before hosted `--out-obj` checks.
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObjCli() any {
	av := xaObjCliAfterDd(sysArgv())
	if alTruthy(xaFsArgvFreestandingP(av)) {
		return xaFsCompileCli(av)
	} else {
		return xaCompileAirObjCliHosted(av)
	}
}

// Return target descriptor td with decoupled tc-r15 enabled (denies !jit via bitwise OR `fxor`; preserves OS name and trailing slots).
func xaTgtWithTcR15(td any) any {
	if ((td == nil) || alTruthy(xaTgtTcR15P(td))) {
		return td
	} else {
		return xaAppendFast(
			[]any{
				nth(0, td),
				nth(1, td),
				nth(2, td),
				nth(3, td),
				nth(4, td),
				nth(5, td),
				(nth(6, td) | xaAirCapBit("jit")),
				alCons("tc-r15", nth(7, td)),
			},
			alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(td)))))))),
		)
	}
}

// Return target descriptor td with the Win64 Tier-2 leaf opt-in tag on its implementation chain (slot 7), keeping
// every other slot (Section 7.7 of docs/ALIEN-LEAF-CABI-DESIGN.md).
func xaTgtWithWin64LeafTier2(td any) any {
	if ((td == nil) || alTruthy(xaTgtImplHasP(nth(7, td), "win64-leaf-tier2"))) {
		return td
	} else {
		return xaAppendFast(
			[]any{
				nth(0, td),
				nth(1, td),
				nth(2, td),
				nth(3, td),
				nth(4, td),
				nth(5, td),
				nth(6, td),
				alCons("win64-leaf-tier2", nth(7, td)),
			},
			alTail(alTail(alTail(alTail(alTail(alTail(alTail(alTail(td)))))))),
		)
	}
}

// Hosted `xa-compile-air-obj-cli` driver body for non-freestanding targets.
// local
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObjCliHosted(av any) any {
	return xaCompileAirObjCliOpts(xaObjCliParse(av, xaObjCliHostedDefaults()))
}

func xaObjCliHostedDefaults() any {
	return alPut(alPut(alPut(alPut(map[any]any{}, "target", "x86-64-linux"), "caps", "all"), "shake", true), "lib-prefix", "")
}

// Hosted object CLI over a parsed options map (also run by the harness-only Test #12 Apple negative control).
// !caps: (!io !fs !exec !try !jit)
func xaCompileAirObjCliOpts(opts any) any {
	outObj := alGet(opts, "out-obj")
	_ochk := func() any { if (stringp(outObj) && (alLen(outObj) > 0)) { return true }; return func() any { panic("xa-compile-air-obj-cli: missing --out-obj <path.o>") }() }()
	man := alGet(opts, "manifest")
	fpath := alGet(opts, "file")
	paths := func() any {
		if (stringp(man) && (alLen(man) > 0)) {
			return xaObjSplitLinesLoop(readFile(man), 0, alLen(readFile(man)), "", nil)
		} else if (stringp(fpath) && (alLen(fpath) > 0)) {
			return []any{fpath}
		} else {
			panic("xa-compile-air-obj-cli: missing --file or --aln-manifest")
		}
	}()
	td0 := xaTgtLookup(alGet(opts, "target"))
	wo := alGet(opts, "wasm")
	_wchk := func() any { if ((wo == nil) || (pairp(td0) && alTruthy(xaTgtWasmP(td0)))) { return true }; return func() any { panic(alCat("Target error: --wasm-* flags require a wasm32 target, got ", alStr(alGet(opts, "target")))) }() }()
	_ichk := func() any { if ((!(wo == nil)) && alTruthy(alGet(wo, "import-memory")) && alTruthy(xaTgtWasiP(td0))) { return func() any { panic("Target error: --wasm-import-memory requires wasm32-web (wasm32-unknown-unknown), not wasm32-wasi") }() }; return true }()
	_mchk := func() any {
		if ((!(wo == nil)) && numberp(alGet(wo, "min-pages"))) {
			mn := alGet(wo, "min-pages")
			mx := func() any {
				m := alGet(wo, "max-pages")
				if numberp(m) {
					return m
				} else {
					return xaBeWasmMaxPages()
				}
			}()
			if (mn > mx) {
				panic(alCat("--wasm-min-pages (", alStr(mn), ") exceeds --wasm-max-pages (", alStr(mx), ")"))
			} else {
				return true
			}
		} else {
			return true
		}
	}()
	tname := xaTgtName(td0)
	libP := (!(alGet(opts, "lib") == nil))
	fsP := (!(alGet(opts, "freestanding") == nil))
	libTc := alGet(opts, "lib-tc")
	_ltchk := func() any {
		if (libTc == nil) {
			return true
		} else if (!alTruthy(libP)) {
			panic("Target error: --lib-tc requires --lib")
		} else if (!(alEqual(tname, "x86-64-linux"))) {
			panic(alCat("Target error: --lib-tc is only supported on x86-64-linux --lib, got ", alStr(tname)))
		} else if alTruthy(fsP) {
			panic("Target error: --lib-tc cannot be combined with --freestanding")
		} else {
			return true
		}
	}()
	w64t2 := alGet(opts, "win64-leaf-tier2")
	_w64chk := func() any { if (alTruthy(w64t2) && (!(alTruthy(libP) && alEqual(tname, "x86-64-pc-windows-msvc")))) { return func() any { panic("Target error: --win64-leaf-tier2 requires --lib on x86-64-pc-windows-msvc") }() }; return true }()
	td0b := func() any {
		if alEqual(libTc, "r15") {
			return xaTgtWithTcR15(td0)
		} else if alTruthy(w64t2) {
			return xaTgtWithWin64LeafTier2(td0)
		} else {
			return td0
		}
	}()
	adbg := func() any {
		if (alGet(opts, "debug-comp-dir") == nil) {
			return nil
		} else if (alTruthy(xaTgtAppleP(td0b)) ||
			alTruthy(xaTgtAndroidP(td0b)) ||
			alTruthy(xaTgtCoffP(td0b)) ||
			alEqual(tname, "x86-64-linux") ||
			alEqual(tname, "aarch64-linux")) {
			d0 := xaDwarfObjCliDbg(opts)
			return append(d0, []any{xaDwsCtx(nth(1, d0))})
		} else {
			return nil
		}
	}()
	wdbg := func() any { if (alTruthy(xaTgtWasmP(td0b)) && (!(alGet(opts, "debug-comp-dir") == nil))) { return xaDwarfObjCliDbg(opts) }; return nil }()
	wo1 := func() any { if (wdbg == nil) { return wo }; return alPut(func() any { if (wo == nil) { return map[any]any{} }; return wo }(), "dbg", wdbg) }()
	td := func() any {
		if (!(wo1 == nil)) {
			return xaAppendFast(td0b, []any{wo1})
		} else if (!(adbg == nil)) {
			return xaObjLeafTwinTd(xaAppendFast(td0b, []any{adbg}), opts)
		} else {
			return xaObjLeafTwinTd(td0b, opts)
		}
	}()
	_fchk := func() any {
		if ((!alTruthy(fsP)) ||
			(alTruthy(libP) &&
				(wo == nil) &&
				(alEqual(tname, "x86-64-linux") || alEqual(tname, "aarch64-linux")))) {
			return true
		} else {
			panic(alCat("Target error: --freestanding requires --lib on x86-64-linux or aarch64-linux, got ", alStr(tname)))
		}
	}()
	libPfx := alGet(opts, "lib-prefix")
	hdr := alGet(opts, "emit-header")
	modmap := alGet(opts, "emit-modulemap")
	minos := alGet(opts, "minos")
	sdk := alGet(opts, "sdk-version")
	caps := alGet(opts, "caps")
	shk := (!(alGet(opts, "shake") == nil))
	o2 := func() any { if alTruthy(fsP) { return alCons(alSym("fs"), alGet(opts, "o2")) }; return alGet(opts, "o2") }()
	contracts := (!(alGet(opts, "contracts") == nil))
	tcMode := alGet(opts, "tc")
	gcsz := func() any { if ((alGet(opts, "gc-size") == nil) && (!(wo == nil)) && alTruthy(alGet(wo, "compact"))) { return "65536" }; return alGet(opts, "gc-size") }()
	nurseryBytes := xaObjMainNurseryBytesTd(gcsz, td)
	mcDir := alGet(opts, "mod-cache")
	mcFp := alGet(opts, "mod-cache-comp-fp")
	forms := func() any {
		if (stringp(mcDir) &&
			(alLen(mcDir) > 0) &&
			alTruthy(xaMcValidFpP(mcFp)) &&
			alTruthy(xaMcDirSafeP(mcDir))) {
			return xaModcacheReadFormsLoop(mcDir, mcFp, paths, nil)
		} else {
			return xaObjReadFormsLoop(paths, nil)
		}
	}()
	xaCompileAirObjOptsIrFpc(
		forms,
		td,
		outObj,
		libP,
		libPfx,
		hdr,
		modmap,
		minos,
		sdk,
		caps,
		shk,
		o2,
		contracts,
		tcMode,
		nurseryBytes,
		alGet(opts, "eval-host"),
		alGet(opts, "verify-ir"),
		alGet(opts, "fp-contract"),
	)
	if (alTruthy(xaTgtCoffP(td0)) || alTruthy(xaTgtWasmP(td0))) {
		return 0
	} else {
		return xaDwarfObjCliPost(opts, outObj)
	}
}

// Lowercase names of the functions an embedded-stdlib form list defines (the `(__xa_std_begin)` region that
// `xa-prep-std-forms` prepends), so the macro scratch shake can tell stdlib definitions from user roots.
func xaUmacStdDefNames(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := alHead(forms)
		nm := func() any {
			if (pairp(f) &&
				symbolp(alHead(f)) &&
				pairp(alTail(f)) &&
				alTruthy(func() any {
					hn := stringDowncase(alStr(alHead(f)))
					return (alEqual(hn, "def") ||
						alEqual(hn, "defun") ||
						alEqual(hn, "def-") ||
						alEqual(hn, "defun-local"))
				}())) {
				return xaDefHdrName(nth(1, f))
			} else {
				return nil
			}
		}()
		return xaUmacStdDefNames(
			alTail(forms),
			func() any { if ((!(nm == nil)) && symbolp(nm)) { return xaSbPut(alStr(nm), true, acc) }; return acc }(),
		)
	}
}

// Reachability roots of a macro scratch module: every function not defined by the embedded stdlib, in order.
func xaUmacScratchRoots(names any, stdset any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaUmacScratchRoots(
			alTail(names),
			stdset,
			func() any { if alTruthy(xaSbHasP(alHead(names), stdset)) { return acc }; return alCons(alHead(names), acc) }(),
		)
	}
}

// The defmacro expander's one-shot scratch sandbox (`xa-macro-scratch-caps`) compiles only what the walker and the
// user macros reach: every non-stdlib function stays a root, plus the variadic `apply` guard and the AIR hook-mask
// roots. The host runtime serves the runtime-to-stdlib hooks (`format-sexp`, `parse-lisp`, ...) from its own copies,
// so unreferenced embedded-stdlib functions skip lowering, verification and codegen.
func xaUmacScratchShake(mod any, uforms any, stdforms any) any {
	stdset := xaUmacStdDefNames(stdforms, nil)
	hooks := alCons("xa-std-proper-list-p", xaAirStdRoots(true, xaAirNeededHookMask(uforms, nil, nil), xaCmodTraceFn(mod)))
	r0 := xaShakeSeedNames(hooks, xaCmodXcmfuns(mod), nil, nil)
	return xaShakeModFinish(mod, xaUmacScratchRoots(xaCmodXcmfunord(mod), stdset, nil), r0)
}

// Fail-closed rejection for `xa-expand-module-private-macros-source`: callers treat any error (a non-zero exit) as
// "fall back to whole-bundle expansion", so every unsupported or unprovable shape raises this one prefixed error.
func xaMpmReject(why any) any {
	panic(alCat("NOT_PRIVATE_MODULE: ", why))
}

// Lowercase head name of a list form, or "" for anything that is not a pair headed by a non-nil symbol.
func xaMpmHead(f any) any {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
		return stringDowncase(alStr(alHead(f)))
	} else {
		return ""
	}
}

// Split a module body into `(headers . rest)`: `(import ...)` / `(export ...)` clauses and every other form, both in
// source order; a nested `(module ...)` is rejected.
func xaMpmSplitBody(body any, hdrs any, rest any) any {
	if (body == nil) {
		return alCons(reverse(hdrs), reverse(rest))
	} else if (pairp(body) == nil) {
		return xaMpmReject("module body is not a proper list")
	} else {
		f := alHead(body)
		hn := xaMpmHead(f)
		if alEqual(hn, "module") {
			return xaMpmReject("nested (module ...) form")
		} else if (alEqual(hn, "import") || alEqual(hn, "export")) {
			return xaMpmSplitBody(alTail(body), alCons(f, hdrs), rest)
		} else {
			return xaMpmSplitBody(alTail(body), hdrs, alCons(f, rest))
		}
	}
}

// AVL set of the lowercase names of the top-level `(defmacro name ...)` forms of a module body.
func xaMpmMacroNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (alEqual(xaMpmHead(f), "defmacro") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			(!(nth(1, f) == nil))) {
			return xaMpmMacroNames(alTail(forms), xaAvlPut(stringDowncase(alStr(nth(1, f))), true, acc))
		} else {
			return xaMpmMacroNames(alTail(forms), acc)
		}
	}
}

// Check the symbols of one `(export ...)` clause: `*` or a defined macro name would export a macro (rejected).
func xaMpmChkExportSyms(syms any, mset any) any {
	if (syms == nil) {
		return true
	} else if (pairp(syms) == nil) {
		return xaMpmReject("malformed (export ...) clause")
	} else {
		s := alHead(syms)
		if (symbolp(s) && (!(s == nil)) && alEqual(alStr(s), "*")) {
			return xaMpmReject("(export *) may export a macro")
		} else if (symbolp(s) && (!(s == nil)) && (!(xaAvlGet(stringDowncase(alStr(s)), mset) == nil))) {
			return xaMpmReject(alCat("exported defmacro ", stringDowncase(alStr(s))))
		} else {
			return xaMpmChkExportSyms(alTail(syms), mset)
		}
	}
}

// Validate the header clauses: no export may name a macro and every clause is a proper list naming its target;
// imports are resolved (non-partially) against the supplied macro-free dependency modules.
func xaMpmChkHeaders(hdrs any, mset any) any {
	if (hdrs == nil) {
		return true
	} else {
		f := alHead(hdrs)
		hn := xaMpmHead(f)
		if (xaProperListP(f) == nil) {
			return xaMpmReject(alCat("malformed (", alCat(hn, " ...) clause")))
		} else if alEqual(hn, "export") {
			_c := xaMpmChkExportSyms(alTail(f), mset)
			return xaMpmChkHeaders(alTail(hdrs), mset)
		} else if (pairp(alTail(f)) == nil) {
			return xaMpmReject("malformed (import ...) clause")
		} else {
			return xaMpmChkHeaders(alTail(hdrs), mset)
		}
	}
}

// Exported names of the header `(export ...)` clauses, as an AVL set of lowercase strings.
func xaMpmExportSet(hdrs any, acc any) any {
	if (hdrs == nil) {
		return acc
	} else {
		f := alHead(hdrs)
		if alEqual(xaMpmHead(f), "export") {
			return xaMpmExportSet(alTail(hdrs), xaMpmPutSyms(alTail(f), acc))
		} else {
			return xaMpmExportSet(alTail(hdrs), acc)
		}
	}
}

// Add every non-nil symbol of a proper list to an AVL set of lowercase names.
func xaMpmPutSyms(syms any, acc any) any {
	if (pairp(syms) == nil) {
		return acc
	} else {
		return xaMpmPutSyms(
			alTail(syms),
			func() any { if (symbolp(alHead(syms)) && (!(alHead(syms) == nil))) { return xaAvlPut(stringDowncase(alStr(alHead(syms))), true, acc) }; return acc }(),
		)
	}
}

// AVL set of the lowercase names every top-level def form of `forms` defines.
func xaMpmDefNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		nm := xaUmacAnyDefName(alHead(forms))
		return xaMpmDefNames(
			alTail(forms),
			func() any { if (nm == nil) { return acc }; return xaAvlPut(nm, true, acc) }(),
		)
	}
}

// Exported names defined before expansion that are missing afterwards (an exported helper must never be pruned).
func xaMpmChkExportsKept(names any, before any, after any) any {
	if (names == nil) {
		return true
	} else if ((!(xaAvlGet(alHead(names), before) == nil)) && (xaAvlGet(alHead(names), after) == nil)) {
		return xaMpmReject(alCat("expansion dropped exported definition ", alHead(names)))
	} else {
		return xaMpmChkExportsKept(alTail(names), before, after)
	}
}

// Reject any `(module ...)`, `(import ...)` or `(export ...)` form a macro expansion spliced into the module body.
func xaMpmChkNoDecls(forms any) any {
	if (forms == nil) {
		return true
	} else {
		hn := xaMpmHead(alHead(forms))
		if (alEqual(hn, "module") || alEqual(hn, "import") || alEqual(hn, "export")) {
			return xaMpmReject(alCat("macro expansion emitted (", alCat(hn, " ...)")))
		} else {
			return xaMpmChkNoDecls(alTail(forms))
		}
	}
}

// Pre-expansion checks of an unflattened module body (the `xa-umac-prep-opts` checks minus flattening); returns
// the first free gensym id.
func xaMpmBodyPrep(body any) any {
	_chk := xaCheckNoInternalSymsOnlyOpts(body, nil)
	_chkx := xaUmacChkNoXamDefs(body)
	_clash := xaUmacChkFnMacroClash(body, xaUmacTopMacroNames(body, nil))
	_tmc := xaTrChkMacroCollide(body, nil)
	return (xaUmacMaxMgLoop([]any{body}, 0) + 1)
}

// Post-expansion checks of the expanded module body (no spliced declarations, no internal ops), then dead private
// macro-helper pruning.
func xaMpmBodyPost(out0 any, hset any) any {
	_dchk := xaMpmChkNoDecls(out0)
	_ichk := xaCheckNoInternalOpsOpts(out0, nil)
	return xaUmacPruneDeadHelpers(out0, hset)
}

// Reference prep: the standard frontend's checks and full (non-partial) module flattening, so every import must
// resolve to a supplied module; returns `(start-id . flattened-forms)`.
func xaMpmFlatPrep(forms any) any {
	_chk := xaCheckNoInternalSymsOnlyOpts(forms, nil)
	_chkx := xaUmacChkNoXamDefs(forms)
	_nchk := xaModChkNestedModimp(forms)
	mforms := xaExpandModulesIfOpt(forms, nil, nil)
	_pchk := xaModEnforcePrivs(mforms)
	_clash := xaUmacChkFnMacroClash(mforms, xaUmacTopMacroNames(mforms, nil))
	_tmc := xaTrChkMacroCollide(mforms, nil)
	return alCons((xaUmacMaxMgLoop([]any{mforms}, 0) + 1), mforms)
}

// Reference post: strip macro-time helper copies, enforce module privacy, check internal ops, prune dead helpers.
func xaMpmFlatPost(out0 any, hset any) any {
	out1 := xaModEnforcePrivs(xaMhStrip(out0))
	_ichk := xaCheckNoInternalOpsOpts(out1, nil)
	return xaUmacPruneDeadHelpers(out1, hset)
}

// Collect every lowercased symbol name appearing anywhere in `stk` into an AVL set.
func xaMpmSymSetLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			return xaMpmSymSetLoop(rem, xaAvlPut(stringDowncase(alStr(x)), true, acc))
		} else if pairp(x) {
			return xaMpmSymSetLoop(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else if vecp(x) {
			return xaMpmSymSetLoop(xaUmacPushVec(x, 0, alLen(x), rem), acc)
		} else {
			return xaMpmSymSetLoop(rem, acc)
		}
	}
}

// Verify every symbol in a Wave >= 1 form list already appeared in `allowed`, is a gensym, is module-qualified, or
// names an unshadowable syntax keyword; reject dynamically synthesized unqualified symbols before Wave >= 1 runs.
func xaMpmChkWaveSymsLoop(stk any, allowed any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			low := stringDowncase(alStr(x))
			if ((!(xaAvlGet(low, allowed) == nil)) ||
				(!(xaMpmMgSpan(low) == nil)) ||
				(stringFind(low, "/", 0) >= 0) ||
				alEqual(low, "__xa_vec_lit") ||
				alEqual(low, "__xa_mod_top") ||
				alEqual(low, "progn") ||
				alEqual(low, "quote") ||
				alEqual(low, "quasiquote") ||
				alEqual(low, "unquote") ||
				alEqual(low, "unquote-splicing")) {
				return xaMpmChkWaveSymsLoop(rem, allowed)
			} else {
				panic(alCat("multi-wave macro synthesized new symbol ", low))
			}
		} else if pairp(x) {
			return xaMpmChkWaveSymsLoop(alCons(alHead(x), alCons(alTail(x), rem)), allowed)
		} else if vecp(x) {
			return xaMpmChkWaveSymsLoop(xaUmacPushVec(x, 0, alLen(x), rem), allowed)
		} else {
			return xaMpmChkWaveSymsLoop(rem, allowed)
		}
	}
}

// Run the sandboxed macro waves over `forms` (sandbox batches cannot nest in `xa-try`, so the daemon-safe
// `xa-umac-run-pass-try-mpm` guards only the host-side steps and rejects multi-wave dynamic symbol synthesis);
// returns `(forms . hset)` or rejects.
// !caps: (!try !jit)
func xaMpmRunWaves(what any, forms any, startId any) any {
	allowed := xaMpmSymSetLoop([]any{forms}, nil)
	res := xaUmacRunPassTryMpm(forms, startId, 0, nil, xaUmacTotalFuel(), nil, nil, allowed)
	if alTruthy(alHead(res)) {
		return alTail(res)
	} else {
		return xaMpmReject(alCat(what, alCat(": ", func() any { if stringp(alTail(res)) { return alTail(res) }; return formatSexp(alTail(res)) }())))
	}
}

// Flatten an already macro-free program exactly as a downstream build would (full non-partial flattening).
func xaMpmFlatten(forms any) any {
	_chk := xaCheckNoInternalOps(forms)
	_nchk := xaModChkNestedModimp(forms)
	return xaModEnforcePrivs(xaExpandModulesIfOpt(forms, nil, nil))
}

// Gensym id span of a (lowercased) symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits),
// or nil when the name carries no gensym.
func xaMpmMgSpan(s any) any {
	i := stringFind(s, "__mg_", 0)
	if (i < 0) {
		return nil
	} else {
		j := xaMpmDigitsEnd(s, (i + 5), alLen(s))
		if ((j > (i + 5)) && (j < alLen(s)) && alEqual(alAt(s, j), 95)) {
			return alCons(i, j)
		} else {
			return nil
		}
	}
}

// Index of the first non-digit byte of `s` at or after `i`.
func xaMpmDigitsEnd(s any, i any, n any) any {
	if ((i < n) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xaMpmDigitsEnd(s, (i + 1), n)
	} else {
		return i
	}
}

// Flatten an S-expression into canonical tokens (reversed), renumbering gensym ids by first occurrence so two
// expansions that differ only in gensym numbering compare equal; `nid` counts the ids seen so far. Plain symbols
// keep their exact case (tag "s") and renumbered gensyms use their own tag "g" so they never alias a literal name.
func xaMpmCanonLoop(stk any, acc any, idmap any, nid any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaMpmCanonLoop(rem, alCons(alCons("n", nil), acc), idmap, nid)
		} else if symbolp(x) {
			s := alStr(x)
			sp := xaMpmMgSpan(stringDowncase(s))
			if (sp == nil) {
				return xaMpmCanonLoop(rem, alCons(alCons("s", s), acc), idmap, nid)
			} else {
				id := alSub(s, (alHead(sp) + 5), alTail(sp))
				hit := xaAvlGet(id, idmap)
				k := func() any { if (hit == nil) { return nid }; return alTail(hit) }()
				cs := alCat(alSub(s, 0, alHead(sp)), alCat("__mg_c", alCat(alStr(k), alSub(s, alTail(sp), alLen(s)))))
				return xaMpmCanonLoop(
					rem,
					alCons(alCons("g", cs), acc),
					func() any { if (hit == nil) { return xaAvlPut(id, k, idmap) }; return idmap }(),
					func() any { if (hit == nil) { return (nid + 1) }; return nid }(),
				)
			}
		} else if pairp(x) {
			return xaMpmCanonLoop(
				alCons(alHead(x), alCons(alTail(x), rem)),
				alCons(alCons("p", nil), acc),
				idmap,
				nid,
			)
		} else if vecp(x) {
			return xaMpmCanonLoop(
				xaUmacPushVec(x, 0, alLen(x), rem),
				alCons(alCons("v", alLen(x)), acc),
				idmap,
				nid,
			)
		} else {
			return xaMpmCanonLoop(rem, alCons(alCons("a", x), acc), idmap, nid)
		}
	}
}

// Compare two canonical token lists element by element (tag and payload `equal`).
func xaMpmTokensEq(as any, bs any) any {
	if ((as == nil) && (bs == nil)) {
		return true
	} else if ((as == nil) || (bs == nil)) {
		return nil
	} else if (alEqual(alHead(alHead(as)), alHead(alHead(bs))) &&
		alEqual(alTail(alHead(as)), alTail(alHead(bs)))) {
		return xaMpmTokensEq(alTail(as), alTail(bs))
	} else {
		return nil
	}
}

// True when two form lists are identical up to a consistent renumbering of gensym ids.
func xaMpmAlphaEq(a any, b any) any {
	return xaMpmTokensEq(xaMpmCanonLoop([]any{a}, nil, nil, 0), xaMpmCanonLoop([]any{b}, nil, nil, 0))
}

// Unwrap an `xa-try` result vector, turning any failure into a fail-closed `NOT_PRIVATE_MODULE:` rejection.
func xaMpmUnwrap(what any, r any) any {
	if alEqual(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return xaMpmReject(alCat(what, alCat(": ", func() any { if stringp(alAt(r, 1)) { return alAt(r, 1) }; return formatSexp(alAt(r, 1)) }())))
	}
}

// Validate one module form's shape (proper list, valid module name); `what` names it in the rejection.
func xaMpmChkModShape(f any, what any) any {
	if ((!(alEqual(xaMpmHead(f), "module"))) || (xaProperListP(f) == nil)) {
		return xaMpmReject(alCat(what, " must be a (module ...) form"))
	} else if ((pairp(alTail(f)) == nil) ||
		(symbolp(nth(1, f)) == nil) ||
		(nth(1, f) == nil) ||
		(xaModValidNameP(stringDowncase(alStr(nth(1, f)))) == nil)) {
		return xaMpmReject(alCat("invalid module name in ", what))
	} else {
		return true
	}
}

// Validate the dependency modules preceding the target: each is a well-formed `(module ...)` with no `defmacro`
// and no nested module, so it expands identically in the reference and the module-preserving pipelines.
func xaMpmChkDeps(deps any) any {
	if (alTail(deps) == nil) {
		return true
	} else {
		d := alHead(deps)
		_s := xaMpmChkModShape(d, "dependency")
		_m := func() any { if alTruthy(xaUmacHasDefmacroP([]any{d})) { return xaMpmReject(alCat("dependency module ", alCat(stringDowncase(alStr(nth(1, d))), " defines a defmacro"))) }; return true }()
		_n := xaMpmSplitBody(alTail(alTail(d)), nil, nil)
		return xaMpmChkDeps(alTail(deps))
	}
}

// All but the last element of a non-empty proper list, in order.
func xaMpmButlast(xs any, acc any) any {
	if (alTail(xs) == nil) {
		return reverse(acc)
	} else {
		return xaMpmButlast(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Last element of a non-empty proper list.
func xaMpmLast(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaMpmLast(alTail(xs))
	}
}

// Expand only the private `defmacro`s of the last module of `(dep_1 ... dep_k target)` while keeping its
// `(module M (import ...) (export ...) ...)` wrapper, so a library module can be pre-expanded and cached
// independently of its importers. The `dep_i` are macro-free modules the target may import; every import must
// resolve against them (full non-partial flattening). Fails closed with `NOT_PRIVATE_MODULE: <reason>` unless the
// target exports no macro and the printed target, read back, prefixed with the deps and flattened, matches the
// standard flatten-then-expand frontend over the whole program up to gensym numbering. Returns only the target text.
// !caps: (!try !jit)
func xaExpandModulePrivateMacrosSource(forms0 any) any {
	if ((pairp(forms0) == nil) || (xaProperListP(forms0) == nil)) {
		return xaMpmReject("input must be a non-empty list of (module ...) forms ending in exactly one target module")
	} else {
		_d := xaMpmChkDeps(forms0)
		_t := xaMpmChkModShape(xaMpmLast(forms0), "target")
		forms := xaMpmUnwrap(
			"reader",
			xaTry(
				func() any {
					return xaNormVecLits(forms0)
				},
			),
		)
		deps := xaMpmButlast(forms, nil)
		mf := xaMpmLast(forms)
		mname := nth(1, mf)
		sp := xaMpmSplitBody(alTail(alTail(mf)), nil, nil)
		hdrs := alHead(sp)
		body := alTail(sp)
		mset := xaMpmMacroNames(body, nil)
		if (mset == nil) {
			return xaMpmReject("module defines no defmacro")
		} else {
			_h := xaMpmChkHeaders(hdrs, mset)
			rprep := xaMpmUnwrap(
				"reference expansion",
				xaTry(
					func() any {
						return xaMpmFlatPrep(forms)
					},
				),
			)
			rres := xaMpmRunWaves("reference expansion", alTail(rprep), alHead(rprep))
			ref := xaMpmUnwrap(
				"reference expansion",
				xaTry(
					func() any {
						return xaMpmFlatPost(alHead(rres), alTail(rres))
					},
				),
			)
			bstart := xaMpmUnwrap(
				"private expansion",
				xaTry(
					func() any {
						return xaMpmBodyPrep(body)
					},
				),
			)
			bres := xaMpmRunWaves("private expansion", body, bstart)
			ebody := xaMpmUnwrap(
				"private expansion",
				xaTry(
					func() any {
						return xaMpmBodyPost(alHead(bres), alTail(bres))
					},
				),
			)
			exps := xaMpmExportSet(hdrs, nil)
			_k := xaMpmChkExportsKept(
				xaAvlKeysStk([]any{exps}, nil),
				xaMpmDefNames(body, nil),
				xaMpmDefNames(ebody, nil),
			)
			_sv := func() any { if (alTruthy(xaEsqLoop(ebody, map[any]any{})) || alTruthy(xaEsqLoop(ref, map[any]any{}))) { return xaMpmReject("macro expansion shares a vector literal") }; return true }()
			out := alCons(alSym("module"), alCons(mname, xaAppendFast(hdrs, ebody)))
			txt := xaMpmUnwrap(
				"format",
				xaTry(
					func() any {
						return xaFmtSrcProgLoop([]any{out}, nil, xaStdLparen(), xaStdRparen())
					},
				),
			)
			back := xaMpmUnwrap(
				"re-read",
				xaTry(
					func() any {
						return xaNormVecLits(xaStdParseLisp(txt))
					},
				),
			)
			_one := func() any { if (pairp(back) && (alTail(back) == nil)) { return true }; return xaMpmReject("re-read yielded more than one form") }()
			chk := xaMpmUnwrap(
				"re-flatten",
				xaTry(
					func() any {
						return xaMpmFlatten(xaAppendFast(deps, back))
					},
				),
			)
			if alTruthy(xaMpmAlphaEq(xaNormVecLits(ref), xaNormVecLits(chk))) {
				return txt
			} else {
				return xaMpmReject("module-preserving expansion differs from the flattened reference expansion")
			}
		}
	}
}

