// [Alien pure view (go) | 116 fns, 0 structs | 0 effectful]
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

// Identifies runtime builtins using the variadic ABI (arity = -1) in the function-label table.
func xaAirRtVariadicRtP(nm any) any {
	return (alEqual(nm, "rt_b_vec") ||
		alEqual(nm, "rt_b_list") ||
		alEqual(nm, "rt_b_append") ||
		alEqual(nm, "rt_b_string_append") ||
		alEqual(nm, "rt_b_print") ||
		alEqual(nm, "rt_b_print_err") ||
		alEqual(nm, "rt_b_error") ||
		alEqual(nm, "rt_b_add") ||
		alEqual(nm, "rt_b_sub") ||
		alEqual(nm, "rt_b_mul") ||
		alEqual(nm, "rt_b_funcall") ||
		alEqual(nm, "rt_b_apply") ||
		alEqual(nm, "rt_b_fx_sub_v") ||
		alEqual(nm, "rt_b_map_new") ||
		alEqual(nm, "rt_b_xa_jit_sandbox") ||
		alEqual(nm, "rt_b_xa_jit_sandbox_stats") ||
		alEqual(nm, "rt_b_xa_jit_sandbox_isolated"))
}

// Registers any extra (entry alias ...) labels from a routine's attributes into the label map.
func xaAirRtRegEntryAliases(aliases any, arity any, acc any) any {
	if (aliases == nil) {
		return acc
	} else {
		it := alHead(aliases)
		if (pairp(it) && alEqual(alStr(alHead(it)), "entry")) {
			return xaAirRtRegEntryAliases(alTail(aliases), arity, xaAirRtRegEntryNames(alTail(it), arity, acc))
		} else {
			return xaAirRtRegEntryAliases(alTail(aliases), arity, acc)
		}
	}
}

// Inserts each entry-alias symbol into the (label nil arity) dispatch map.
func xaAirRtRegEntryNames(names any, arity any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		s := alStr(alHead(names))
		return xaAirRtRegEntryNames(alTail(names), arity, xaSbPut(s, []any{s, nil, arity}, acc))
	}
}

// Builds the runtime function-label map (name -> (label nil arity)) from lowered AIR-L functions.
func xaAirRtBuildFnLblLoop(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		arity := func() any { if alTruthy(xaAirRtVariadicRtP(nm)) { return -1 }; return xaListLen(xaAirFnParams(fn)) }()
		__th_1 := acc
		__th_2 := xaSbPut(nm, []any{nm, nil, arity}, __th_1)
		__th_3 := xaAirRtRegEntryAliases(xaAirFnAttrs(fn), arity, __th_2)
		return xaAirRtBuildFnLblLoop(alTail(fns), __th_3)
	}
}

// Returns the function-label map for the M4a core runtime plus the hand-assembled rt_gc_entry trampoline.
func xaAirRtCoreFnLblMap() any {
	m0 := xaAirRtBuildFnLblLoop(xaAirModFuncs(xaAirRtCoreMod("x86-64")), map[any]any{})
	return xaSbPut("rt_gc_entry", []any{"rt_gc_entry", nil, 0}, m0)
}

// Flattens the static (data ...) forms of core, W1 (num/data/sys), W2 (sb/par), and PAL in merge order: the data
// prefix of `xa-air-rt-full-merged-forms`, built without touching any routine form.
func xaAirRtFullDataForms() any {
	return xaAirRtFullDataFormsPal(xaAirRtPalData())
}

// `xa-air-rt-full-data-forms` over an already computed PAL data list (callers that also index the PAL labels).
func xaAirRtFullDataFormsPal(pal any) any {
	return xaAirRtFlattenData(
		[]any{
			xaAirRtCoreData(),
			xaAirRtW1nData(),
			xaAirRtW1dData(),
			xaAirRtW1sData(),
			xaAirRtW1fData(),
			xaAirRtW1uData(),
			xaAirRtW2sData(),
			xaAirRtW2pData(),
			pal,
		},
		nil,
	)
}

// Assembles and merges all static data and layered routines across core, W1 (num/data/sys), W2 (sb/par), and PAL.
func xaAirRtFullMergedForms() any {
	dlist := xaAirRtFullDataForms()
	routineLists := []any{
		xaAirRtCoreRoutines(),
		xaAirRtW1nRoutines(),
		xaAirRtW1dRoutines(),
		xaAirRtW1sRoutines(),
		xaAirRtW1fRoutines(),
		xaAirRtW1uRoutines(),
		xaAirRtW2sRoutines(),
		xaAirRtW2pRoutines(),
		xaAirRtPalRoutines(),
	}
	routines := xaAirRtMergeRoutineGroups(routineLists, nil)
	return xaAppendFast(dlist, routines)
}

// Adds the arch-specific hand-assembled trampolines (GC, closure call, try/unwind, clone, JIT, longjmp) to a label map.
func xaAirRtAddTrampLbls(m any) any {
	__th_1 := m
	__th_2 := xaSbPut("rt_gc_entry", []any{"rt_gc_entry", nil, 0}, __th_1)
	__th_3 := xaSbPut("rt_call_clo", []any{"rt_call_clo", nil, 3}, __th_2)
	__th_4 := xaSbPut("rt_call_clo_vec", []any{"rt_call_clo_vec", nil, 2}, __th_3)
	__th_5 := xaSbPut("rt_b_xa_try", []any{"rt_b_xa_try", nil, 1}, __th_4)
	__th_6 := xaSbPut("rt_unwind_return", []any{"rt_unwind_return", nil, 1}, __th_5)
	__th_7 := xaSbPut("rt_clone_thread", []any{"rt_clone_thread", nil, 4}, __th_6)
	__th_8 := xaSbPut("rt_jit_invoke_tramp", []any{"rt_jit_invoke_tramp", nil, 7}, __th_7)
	__th_9 := xaSbPut("rt_sb_longjmp", []any{"rt_sb_longjmp", nil, 1}, __th_8)
	__th_10 := xaSbPut("rt_lib_run_init_on_tc", []any{"rt_lib_run_init_on_tc", nil, 1}, __th_9)
	__th_11 := xaSbPut("xa_init_program", []any{"xa_init_program", nil, 0}, __th_10)
	__th_12 := xaSbPut("rt_sha256_blocks_shani", []any{"rt_sha256_blocks_shani", nil, 3}, __th_11)
	__th_13 := xaSbPut("rt_crc32c_hw", []any{"rt_crc32c_hw", nil, 3}, __th_12)
	__th_14 := xaSbPut("rt_x64_detect_avx2_fma", []any{"rt_x64_detect_avx2_fma", nil, 0}, __th_13)
	__th_15 := xaSbPut("rt_x64_detect_avx512vl_dq", []any{"rt_x64_detect_avx512vl_dq", nil, 0}, __th_14)
	__th_16 := xaSbPut("rt_x64_detect_sse41", []any{"rt_x64_detect_sse41", nil, 0}, __th_15)
	__th_17 := xaSbPut("rt_x64_detect_sha_ni", []any{"rt_x64_detect_sha_ni", nil, 0}, __th_16)
	__th_18 := xaSbPut("rt_aead_hw_probe", []any{"rt_aead_hw_probe", nil, 1}, __th_17)
	__th_19 := xaSbPut("rt_aead_aes128_ecb_hw", []any{"rt_aead_aes128_ecb_hw", nil, 1}, __th_18)
	__th_20 := xaSbPut("rt_aead_aes_ecb_hw", []any{"rt_aead_aes_ecb_hw", nil, 1}, __th_19)
	__th_21 := xaSbPut("rt_aead_aes128_cbcmac_hw", []any{"rt_aead_aes128_cbcmac_hw", nil, 1}, __th_20)
	__th_22 := xaSbPut("rt_aead_aes128_ctr_hw", []any{"rt_aead_aes128_ctr_hw", nil, 1}, __th_21)
	__th_23 := xaSbPut("rt_aead_aes128_gcm_hw", []any{"rt_aead_aes128_gcm_hw", nil, 1}, __th_22)
	__th_24 := xaSbPut("rt_aead_aes256_gcm_hw", []any{"rt_aead_aes256_gcm_hw", nil, 1}, __th_23)
	__th_25 := xaSbPut("rt_aead_chacha20_avx2", []any{"rt_aead_chacha20_avx2", nil, 1}, __th_24)
	__th_26 := xaSbPut("rt_aead_chacha20_avx512", []any{"rt_aead_chacha20_avx512", nil, 1}, __th_25)
	__th_27 := xaSbPut("rt_aead_aes256_gcm_siv_hw", []any{"rt_aead_aes256_gcm_siv_hw", nil, 1}, __th_26)
	__th_28 := xaSbPut("rt_argon2_fill_block_avx512", []any{"rt_argon2_fill_block_avx512", nil, 4}, __th_27)
	__th_29 := xaSbPut("rt_argon2_fill_block_avx2", []any{"rt_argon2_fill_block_avx2", nil, 4}, __th_28)
	__th_30 := xaSbPut("rt_sha512_hw_probe", []any{"rt_sha512_hw_probe", nil, 1}, __th_29)
	__th_31 := xaSbPut("rt_sha512_blocks_hw", []any{"rt_sha512_blocks_hw", nil, 4}, __th_30)
	__th_32 := xaSbPut("rt_sha512_blocks_avx512", []any{"rt_sha512_blocks_avx512", nil, 4}, __th_31)
	__th_33 := xaSbPut("rt_pqc_hw_probe", []any{"rt_pqc_hw_probe", nil, 1}, __th_32)
	__th_34 := xaSbPut("rt_keccak4x_hw", []any{"rt_keccak4x_hw", nil, 2}, __th_33)
	__th_35 := xaSbPut("rt_keccak1x_hw", []any{"rt_keccak1x_hw", nil, 2}, __th_34)
	__th_36 := xaSbPut("rt_keccak1x_avx512", []any{"rt_keccak1x_avx512", nil, 2}, __th_35)
	__th_37 := xaSbPut("rt_keccak1x_absorb_avx512", []any{"rt_keccak1x_absorb_avx512", nil, 5}, __th_36)
	__th_38 := xaSbPut("rt_pqmul_avx2", []any{"rt_pqmul_avx2", nil, 6}, __th_37)
	__th_39 := xaSbPut("rt_ntt_avx2", []any{"rt_ntt_avx2", nil, 4}, __th_38)
	__th_40 := xaSbPut("rt_ecc_hw_probe", []any{"rt_ecc_hw_probe", nil, 1}, __th_39)
	__th_41 := xaSbPut("rt_fe25519_mul_hw", []any{"rt_fe25519_mul_hw", nil, 3}, __th_40)
	__th_42 := xaSbPut("rt_fe25519_sq_hw", []any{"rt_fe25519_sq_hw", nil, 3}, __th_41)
	__th_43 := xaSbPut("rt_p256_mont_mul_hw", []any{"rt_p256_mont_mul_hw", nil, 3}, __th_42)
	__th_44 := xaSbPut("rt_p256_mont_sq_hw", []any{"rt_p256_mont_sq_hw", nil, 3}, __th_43)
	__th_45 := xaSbPut("rt_fe25519_add_hw", []any{"rt_fe25519_add_hw", nil, 3}, __th_44)
	__th_46 := xaSbPut("rt_fe25519_sub_hw", []any{"rt_fe25519_sub_hw", nil, 3}, __th_45)
	__th_47 := xaSbPut("rt_p256_add_hw", []any{"rt_p256_add_hw", nil, 3}, __th_46)
	__th_48 := xaSbPut("rt_p256_sub_hw", []any{"rt_p256_sub_hw", nil, 3}, __th_47)
	__th_49 := xaSbPut("rt_p256_dbl_hw", []any{"rt_p256_dbl_hw", nil, 2}, __th_48)
	__th_50 := xaSbPut("rt_p256_madd_hw", []any{"rt_p256_madd_hw", nil, 4}, __th_49)
	__th_51 := xaSbPut("rt_fe25519_ed_dbl_hw", []any{"rt_fe25519_ed_dbl_hw", nil, 3}, __th_50)
	__th_52 := xaSbPut("rt_fe25519_ed_add_hw", []any{"rt_fe25519_ed_add_hw", nil, 4}, __th_51)
	__th_53 := xaSbPut("rt_ecc_lookup_hw", []any{"rt_ecc_lookup_hw", nil, 5}, __th_52)
	__th_54 := xaSbPut("rt_p384_mont_mul_hw", []any{"rt_p384_mont_mul_hw", nil, 3}, __th_53)
	__th_55 := xaSbPut("rt_p384_mont_sq_hw", []any{"rt_p384_mont_sq_hw", nil, 3}, __th_54)
	__th_56 := xaSbPut("rt_p384_add_hw", []any{"rt_p384_add_hw", nil, 3}, __th_55)
	__th_57 := xaSbPut("rt_p384_sub_hw", []any{"rt_p384_sub_hw", nil, 3}, __th_56)
	__th_58 := xaSbPut("rt_p384_lookup_hw", []any{"rt_p384_lookup_hw", nil, 4}, __th_57)
	__th_59 := xaSbPut("rt_modexp_hw_probe", []any{"rt_modexp_hw_probe", nil, 1}, __th_58)
	__th_60 := xaSbPut("rt_mont_mul_hw", []any{"rt_mont_mul_hw", nil, 6}, __th_59)
	__th_61 := xaSbPut("rt_mont_sqr_hw", []any{"rt_mont_sqr_hw", nil, 6}, __th_60)
	__th_62 := xaSbPut("rt_mont_gather_hw", []any{"rt_mont_gather_hw", nil, 4}, __th_61)
	__th_63 := xaSbPut("rt_mont_rmodn_hw", []any{"rt_mont_rmodn_hw", nil, 4}, __th_62)
	__th_64 := xaSbPut("rt_ffi_bmi2_probe", []any{"rt_ffi_bmi2_probe", nil, 1}, __th_63)
	__th_65 := xaSbPut("rt_ffi_leb128_dec_bmi2", []any{"rt_ffi_leb128_dec_bmi2", nil, 5}, __th_64)
	return xaSbPut("rt_ffi_leb128_enc_bmi2", []any{"rt_ffi_leb128_enc_bmi2", nil, 5}, __th_65)
}

// True when `target` (string or target descriptor) uses x86-64 SysV ABI (where hand-assembled AEAD/ECC/ModExp HW leaves are linked).
func xaAirRtTargetX64SysvP(target any) any {
	ch := xaAirRtTargetChain(target)
	return ((!(xaAirRtInListP("x86-64", ch) == nil)) && (xaAirRtInListP("windows", ch) == nil))
}

// True when `target` is a non-Apple, non-Windows AArch64 target whose backend substitutes the hand-written
// AESE/PMULL AEAD leaves (`xa_comp_aead_a64.aln`) for the `a64-aead-hw` stubs.
func xaAirRtTargetA64HwAeadP(target any) any {
	ch := xaAirRtTargetChain(target)
	return ((!(xaAirRtInListP("aarch64", ch) == nil)) &&
		(xaAirRtInListP("windows", ch) == nil) &&
		(!alTruthy(xaAirRtTargetAppleP(target))))
}

// True when `target` (string or target descriptor) uses x86-64 SysV ABI for BMI2 LEB128 HW leaves.
func xaAirRtTargetX64SysvBmi2P(target any) any {
	ch := xaAirRtTargetChain(target)
	return ((!(xaAirRtInListP("x86-64", ch) == nil)) && (xaAirRtInListP("windows", ch) == nil))
}

// Assembles merged runtime forms for a specific target, layering Win32 PAL overrides and non-x64 HW stubs.
func xaAirRtFullMergedFormsFor(target any) any {
	if alTruthy(xaAirRtTargetWindowsP(target)) {
		dataList := []any{
			xaAirRtCoreData(),
			xaAirRtW1nData(),
			xaAirRtW1dData(),
			xaAirRtW1sData(),
			xaAirRtW1fData(),
			xaAirRtW1uData(),
			xaAirRtW2sData(),
			xaAirRtW2pData(),
			xaAirRtPalData(),
			xaAirRtPalWinData(),
		}
		routineLists := []any{
			xaAirRtCoreRoutines(),
			xaAirRtW1nRoutines(),
			xaAirRtW1dRoutines(),
			xaAirRtW1dAeadNonx64Stubs(),
			xaAirRtW1dModexpNonx64Stubs(),
			xaAirRtW1sRoutines(),
			xaAirRtW1fRoutines(),
			xaAirRtW1uRoutines(),
			xaAirRtW2sRoutines(),
			xaAirRtW2pRoutines(),
			xaAirRtPalRoutines(),
			xaAirRtPalFfiBmi2Nonx64Stubs(),
			xaAirRtPalWinRoutines(),
		}
		dlist := xaAirRtFlattenData(dataList, nil)
		routines := xaAirRtMergeRoutineGroups(routineLists, nil)
		return xaAppendFast(dlist, routines)
	} else {
		f0 := xaAirRtFullMergedForms()
		f1 := func() any {
			if alTruthy(xaAirRtTargetX64SysvP(target)) {
				return f0
			} else if alTruthy(xaAirRtTargetA64HwAeadP(target)) {
				return xaAppendFast(xaAppendFast(f0, xaAirRtW1dAeadA64Stubs()), xaAirRtW1dModexpNonx64Stubs())
			} else {
				return xaAppendFast(xaAppendFast(f0, xaAirRtW1dAeadNonx64Stubs()), xaAirRtW1dModexpNonx64Stubs())
			}
		}()
		if alTruthy(xaAirRtTargetX64SysvBmi2P(target)) {
			return f1
		} else {
			return xaAppendFast(f1, xaAirRtPalFfiBmi2Nonx64Stubs())
		}
	}
}

// Lowers the complete merged portable runtime (xa_rt_full) with effect inference for the requested target.
func xaAirRtFullMod(target any) any {
	return xaAirRtLowerMod("xa_rt_full", xaAirRtFullMergedFormsFor(target), target)
}

// Lowers the full runtime without effect fixup and pairs it with its complete function-label map.
func xaAirRtFullModAndLblMap(target any) any {
	rtMod := xaAirRtLowerModOpts("xa_rt_full", xaAirRtFullMergedFormsFor(target), target, nil)
	lblMap := xaAirRtAddTrampLbls(xaAirRtBuildFnLblLoop(xaAirModFuncs(rtMod), map[any]any{}))
	return alCons(rtMod, lblMap)
}

// Builds the function-label map directly from raw routine headers without paying full lowering cost.
func xaAirRtHdrLblLoop(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			hdr := xaAirRtParseRoutineHdr(f)
			nm := nth(0, hdr)
			params := nth(1, hdr)
			attrs := nth(3, hdr)
			arity := func() any { if alTruthy(xaAirRtVariadicRtP(nm)) { return -1 }; return xaListLen(params) }()
			__th_1 := acc
			__th_2 := xaSbPut(nm, []any{nm, nil, arity}, __th_1)
			__th_3 := xaAirRtRegEntryAliases(attrs, arity, __th_2)
			return xaAirRtHdrLblLoop(alTail(forms), __th_3)
		} else {
			return xaAirRtHdrLblLoop(alTail(forms), acc)
		}
	}
}

// Returns the complete runtime + trampoline function-label map parsed directly from merged routine headers.
func xaAirRtFullFnLblMap() any {
	return xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(xaAirRtFullMergedForms(), map[any]any{}))
}

// Populates the builtin-closure table mapping rt_clo_* labels to (target-fn-label arity) descriptors.
func xaAirRtBcloAddSpecs(specs any, m any) any {
	if (specs == nil) {
		return m
	} else {
		sp := alHead(specs)
		sfx := nth(0, sp)
		arity := nth(1, sp)
		flbl := func() any { if (alTail(alTail(sp)) == nil) { return alCat("rt_b_", sfx) }; return nth(2, sp) }()
		clbl := alCat("rt_clo_", sfx)
		return xaAirRtBcloAddSpecs(alTail(specs), xaSbPut(clbl, []any{flbl, arity}, m))
	}
}

// First half of the builtin-closure descriptor map (core, collections, strings, packed vectors, concurrency).
// local
func xaAirRtBcloTableA() any {
	m0 := xaAirRtBcloAddSpecs(
		[]any{
			[]any{"cons", 2},
			[]any{"car", 1},
			[]any{"cdr", 1},
			[]any{"cadr", 1},
			[]any{"cddr", 1},
			[]any{"caar", 1},
			[]any{"cdar", 1},
			[]any{"list", -1},
			[]any{"null", 1},
			[]any{"not", 1},
			[]any{"pairp", 1},
			[]any{"symbolp", 1},
			[]any{"stringp", 1},
			[]any{"numberp", 1},
			[]any{"functionp", 1},
			[]any{"eq", 2},
			[]any{"equal", 2},
			[]any{"append", -1},
			[]any{"reverse", 1},
			[]any{"length", 1},
			[]any{"nth", 2},
			[]any{"elt", 2},
			[]any{"assoc", 2},
			[]any{"member", 2},
			[]any{"add", -1},
			[]any{"sub", -1},
			[]any{"mul", -1},
			[]any{"div", 2, "rt_div2"},
			[]any{"mod", 2, "rt_mod2"},
			[]any{"lt", 2},
			[]any{"gt", 2},
			[]any{"le", 2},
			[]any{"ge", 2},
			[]any{"num_eq", 2},
			[]any{"string_length", 1},
			[]any{"string_ref", 2},
			[]any{"substring", 3},
			[]any{"string_append", -1},
			[]any{"string_downcase", 1},
			[]any{"char_code", 1},
			[]any{"string_to_symbol", 1},
			[]any{"symbol_to_string", 1},
			[]any{"string_to_number", 1},
			[]any{"number_to_string", 1},
			[]any{"funcall", -1},
			[]any{"apply", -1},
			[]any{"read_file", 1},
			[]any{"write_file", 2},
			[]any{"write_stdout", 1},
			[]any{"read_line", 0},
			[]any{"cli_args", 0},
			[]any{"format_sexp", 1},
			[]any{"format_program", 1},
			[]any{"parse_lisp", 1},
			[]any{"print", -1},
			[]any{"print_err", -1},
			[]any{"xa_try", 1},
			[]any{"error", -1},
			[]any{"vec", -1},
			[]any{"vec_ref", 2},
			[]any{"vec_set", 3},
			[]any{"vec_len", 1},
			[]any{"vecp", 1},
			[]any{"make_map", 0},
			[]any{"map", -1, "rt_b_map_new"},
			[]any{"map_get", 2},
			[]any{"map_put", 3},
			[]any{"map_has", 2},
			[]any{"map_del", 2},
			[]any{"map_len", 1},
			[]any{"map_keys", 1},
			[]any{"mapp", 1},
			[]any{"bytes_byte", 1},
			[]any{"bytes_u32", 1},
			[]any{"bytes_u64", 1},
			[]any{"bytes_concat", 1},
			[]any{"bytes_patch_u32", 3},
			[]any{"bytes_write_file", 3},
			[]any{"spawn", 2},
			[]any{"self", 0},
			[]any{"pidp", 1},
			[]any{"send", 2},
			[]any{"recv", 0},
			[]any{"recv_timeout", 1},
			[]any{"recv_mbox_raw", 1},
			[]any{"recv_deadline", 1},
			[]any{"recv_stash_put", 1},
			[]any{"recv_stash_take", 0},
			[]any{"monitor", 1},
			[]any{"node_listen", 2},
			[]any{"node_connect", 3},
			[]any{"make_pid", 2},
			[]any{"char_code_at", 2},
			[]any{"string_eq_at", 3},
			[]any{"string_find", 3},
			[]any{"string_join", 2},
			[]any{"xa_jit_call", 3},
			[]any{"xa_jit_sandbox", -1},
			[]any{"fx_add", 2},
			[]any{"fx_sub", -1, "rt_b_fx_sub_v"},
			[]any{"fx_mul", 2},
			[]any{"fx_div", 2},
			[]any{"fx_mod", 2},
			[]any{"fx_lt", 2},
			[]any{"fx_gt", 2},
			[]any{"fx_le", 2},
			[]any{"fx_ge", 2},
			[]any{"fx_eq", 2},
			[]any{"fxand", 2},
			[]any{"fxor", 2},
			[]any{"fxxor", 2},
			[]any{"fxshl", 2},
			[]any{"fxshr", 2},
			[]any{"sys_argv", 0},
			[]any{"sys_stat", 1},
			[]any{"sys_lstat", 1},
			[]any{"sys_readlink", 1},
			[]any{"sys_getcwd", 0},
			[]any{"append_file", 2},
			[]any{"sys_mkdir", 1},
			[]any{"sys_rename", 2},
			[]any{"sys_unlink", 1},
			[]any{"sys_time_ns", 0},
			[]any{"sys_wall_seconds", 0},
			[]any{"sys_readdir", 1},
			[]any{"sys_exec", 2},
			[]any{"proc_spawn", 1},
			[]any{"proc_write", 2},
			[]any{"proc_read_line", 1},
			[]any{"proc_wait", 1},
			[]any{"bytes_u32_at", 2},
			[]any{"bytes_u64_at", 2},
			[]any{"mmap_file", 1},
			[]any{"f64_vec_axpy", 3},
			[]any{"xa_jit_sandbox_stats", -1},
			[]any{"unix_listen", 1},
			[]any{"unix_accept", 1},
			[]any{"unix_connect", 1},
			[]any{"unix_read_line_bounded", 3},
			[]any{"unix_read_line", 1},
			[]any{"unix_write_bounded", 3},
			[]any{"unix_write", 2},
			[]any{"unix_close", 1},
			[]any{"write_elf_raw", 2},
			[]any{"shm_ring_attach", 1},
			[]any{"shm_ring_call", 3},
			[]any{"shm_ring_close", 1},
		},
		map[any]any{},
	)
	return xaAirRtBcloAddSpecs(
		[]any{
			[]any{"bytes_skip_ws", 2},
			[]any{"bytes_scan_atom", 2},
			[]any{"bytes_find_byte", 3},
			[]any{"bytes_find_non_ascii", 2},
			[]any{"bytes_find_html_special", 2},
			[]any{"bytes_find_byte_in", 4},
			[]any{"bytes_find_json_special", 3},
			[]any{"bytes_skip_json_ws", 3},
			[]any{"strbuf_new", 1},
			[]any{"strbufp", 1},
			[]any{"strbuf_len", 1},
			[]any{"strbuf_to_str", 1},
			[]any{"strbuf_clear", 1},
			[]any{"strbuf_push_byte", 2},
			[]any{"strbuf_push_str", 2},
			[]any{"strbuf_push_i64", 2},
			[]any{"strbuf_push_slice", 4},
			[]any{"strbuf_push_backref", 3},
			[]any{"bytes_i64_at", 2},
			[]any{"slice", 3},
			[]any{"slicep", 1},
			[]any{"slice_len", 1},
			[]any{"slice_ref", 2},
			[]any{"slice_to_string", 1},
			[]any{"slice_to_symbol", 1},
			[]any{"slice_eq", 2},
			[]any{"map_from_pairs", 1},
			[]any{"map_merge", 2},
			[]any{"map_fold", 3},
			[]any{"f64_vec_from_list", 1},
			[]any{"f64_vec_len", 1},
			[]any{"f64_vec_ref", 2},
			[]any{"f64_vec_dot", 2},
			[]any{"f64", 1},
			[]any{"f64_to_int", 1},
			[]any{"f64_to_str", 1},
			[]any{"f64p", 1},
			[]any{"f64_add", 2},
			[]any{"f64_sub", 2},
			[]any{"f64_mul", 2},
			[]any{"f64_div", 2},
			[]any{"f64_sqrt", 1},
			[]any{"f64_floor", 1},
			[]any{"f64_ceil", 1},
			[]any{"f64_trunc", 1},
			[]any{"f64_lt", 2},
			[]any{"f64_gt", 2},
			[]any{"f64_eq", 2},
			[]any{"pmap", 2},
			[]any{"len", 1},
			[]any{"at", 2},
			[]any{"put", 3},
			[]any{"str", 1},
			[]any{"sym", 1},
			[]any{"int", 1},
			[]any{"i64_vecp", 1},
			[]any{"i64_vec_len", 1},
			[]any{"i64_vec_make", 2},
			[]any{"i64_vec_from_list", 1},
			[]any{"i64_vec_ref", 2},
			[]any{"i64_vec_set", 3},
			[]any{"i64_vec_sum", 1},
			[]any{"f64_vec_add", 2},
			[]any{"f64_vec_mul", 2},
			[]any{"f64_vec_scale", 2},
			[]any{"f64_vec_sum", 1},
			[]any{"f64_vec_set", 3},
			[]any{"f32_vec_make", 2},
			[]any{"f32_vec_from_list", 1},
			[]any{"f32_vecp", 1},
			[]any{"f64_vecp", 1},
			[]any{"f32_vec_len", 1},
			[]any{"f32_vec_ref", 2},
			[]any{"f32_vec_set", 3},
			[]any{"f32_vec_dot", 2},
			[]any{"f32_vec_add", 2},
			[]any{"f32_vec_scale", 2},
			[]any{"f32_vec_sum", 1},
			[]any{"i32_vec_make", 2},
			[]any{"i32_vec_from_list", 1},
			[]any{"i32_vecp", 1},
			[]any{"i32_vec_len", 1},
			[]any{"i32_vec_ref", 2},
			[]any{"i32_vec_set", 3},
			[]any{"i32_vec_add", 2},
			[]any{"i32_vec_dot", 2},
			[]any{"i32_vec_sum", 1},
			[]any{"i32_vec_argon2_fill_block", 7},
			[]any{"i32_vec_vp8l_xform", 6},
			[]any{"i32_vec_jpeg_idct8x8", 5},
			[]any{"i64_vec_jpeg_fdct8x8", 7},
			[]any{"u8_vec_make", 2},
			[]any{"u8_vec_from_list", 1},
			[]any{"u8_vecp", 1},
			[]any{"u8_vec_len", 1},
			[]any{"u8_vec_ref", 2},
			[]any{"u8_vec_set", 3},
			[]any{"u8_vec_find", 3},
			[]any{"u8_vec_copy_str", 3},
			[]any{"u8_vec_copy_str_2d", 5},
			[]any{"u8_vec_blit_2d", 8},
			[]any{"u8_vec_u16_at", 2},
			[]any{"u8_vec_u32_at", 2},
			[]any{"u8_vec_u56_at", 2},
			[]any{"u8_vec_set_u16", 3},
			[]any{"u8_vec_set_u32", 3},
			[]any{"u8_vec_set_u56", 3},
			[]any{"u8_vec_copy", 5},
			[]any{"u8_vec_fill", 4},
			[]any{"u8_vec_eq_range", 5},
			[]any{"u8_vec_byte_op", 8},
			[]any{"u8_vec_lut256", 6},
			[]any{"u8_vec_swizzle4", 6},
			[]any{"u8_vec_deinterleave", 7},
			[]any{"u8_vec_interleave", 7},
			[]any{"u8_vec_macc_u8", 8},
			[]any{"u8_vec_resample_h", 8},
			[]any{"u8_vec_resample_v16", 8},
			[]any{"u8_vec_png_unfilter_row", 9},
			[]any{"u8_vec_vp8_lpf", 6},
			[]any{"u8_vec_sum", 1},
			[]any{"pmap_vec", 2},
			[]any{"pfold", 4},
			[]any{"par_run", 1},
			[]any{"future", 1},
			[]any{"force", 1},
			[]any{"futurep", 1},
			[]any{"sha256", 1},
			[]any{"hmac_sha256", 2},
			[]any{"xa_jit_sandbox_isolated", -1},
		},
		m0,
	)
}

// Second half of the builtin-closure descriptor map (FFI, fd/uring, SIMD kernels, crypto, word and vecx builtins).
// local
func xaAirRtBcloTableB(m1 any) any {
	__th_1 := m1
	__th_2 := xaAirRtBcloAddSpecs(
		[]any{
			[]any{"ffi_ptr_add", 2, "rt_ffi_ptr_add"},
			[]any{"ffi_read_bytes", 2, "rt_ffi_read_bytes"},
			[]any{"ffi_write_bytes", 3, "rt_ffi_write_bytes"},
			[]any{"ffi_read_str", 2, "rt_ffi_read_str"},
			[]any{"ffi_read_cstr", 2, "rt_ffi_read_cstr"},
			[]any{"ffi_read_i64", 2, "rt_ffi_read_i64"},
			[]any{"ffi_read_i64_fx", 2, "rt_ffi_read_i64_fx"},
			[]any{"ffi_write_i64", 3, "rt_ffi_write_i64"},
			[]any{"ffi_read_i32", 2, "rt_ffi_read_i32"},
			[]any{"ffi_read_u32", 2, "rt_ffi_read_u32"},
			[]any{"ffi_write_i32", 3, "rt_ffi_write_i32"},
			[]any{"ffi_read_f64", 2, "rt_ffi_read_f64"},
			[]any{"ffi_read_f32", 2, "rt_ffi_read_f32"},
			[]any{"ffi_write_f64", 3, "rt_ffi_write_f64"},
			[]any{"ffi_write_f32", 3, "rt_ffi_write_f32"},
			[]any{"ffi_read_u32_be", 2, "rt_ffi_read_u32_be"},
			[]any{"ffi_write_u32_be", 3, "rt_ffi_write_u32_be"},
			[]any{"ffi_read_u64_be", 2, "rt_ffi_read_u64_be"},
			[]any{"ffi_write_u64_be", 3, "rt_ffi_write_u64_be"},
			[]any{"ffi_read_u8", 2, "rt_ffi_read_u8"},
			[]any{"ffi_write_u8", 3, "rt_ffi_write_u8"},
			[]any{"ffi_memcpy", 3, "rt_ffi_memcpy"},
			[]any{"ffi_memset", 3, "rt_ffi_memset"},
			[]any{"ffi_find_json_special", 3, "rt_ffi_find_json_special"},
			[]any{"ffi_skip_json_ws", 3, "rt_ffi_skip_json_ws"},
			[]any{"ffi_span_eq", 3, "rt_ffi_span_eq"},
			[]any{"ffi_copy_at", 5, "rt_ffi_copy_at"},
			[]any{"ffi_scan_copy_json_str", 6, "rt_ffi_scan_copy_json_str"},
			[]any{"ffi_parse_i64_to", 5, "rt_ffi_parse_i64_to"},
			[]any{"ffi_parse_f64_to", 5, "rt_ffi_parse_f64_to"},
			[]any{"ffi_memeq", 5, "rt_ffi_memeq"},
			[]any{"ffi_read_leb128_to", 5, "rt_ffi_read_leb128_to"},
			[]any{"ffi_read_zigzag_to", 5, "rt_ffi_read_zigzag_to"},
			[]any{"ffi_read_zigzag_array", 5, "rt_ffi_read_zigzag_array"},
			[]any{"ffi_write_leb128", 4, "rt_ffi_write_leb128"},
			[]any{"ffi_write_zigzag", 4, "rt_ffi_write_zigzag"},
			[]any{"ffi_write_zigzag_from", 5, "rt_ffi_write_zigzag_from"},
			[]any{"ffi_write_zigzag_array", 5, "rt_ffi_write_zigzag_array"},
			[]any{"ffi_write_i64_dec", 4, "rt_ffi_write_i64_dec"},
			[]any{"ffi_read_f64_vec", 2, "rt_ffi_read_f64_vec"},
			[]any{"ffi_read_f64_vec_into", 3, "rt_ffi_read_f64_vec_into"},
			[]any{"ffi_write_f64_vec", 3, "rt_ffi_write_f64_vec"},
			[]any{"ffi_read_i64_vec", 2, "rt_ffi_read_i64_vec"},
			[]any{"ffi_write_i64_vec", 3, "rt_ffi_write_i64_vec"},
			[]any{"ffi_f64_dot_ptr", 3, "rt_ffi_f64_dot_ptr"},
			[]any{"ffi_f64_dot_norm_ptr", 3, "rt_ffi_f64_dot_norm_ptr"},
			[]any{"ffi_alloc_buf", 1, "rt_ffi_alloc_buf"},
			[]any{"ffi_free_buf", 2, "rt_ffi_free_buf"},
			[]any{"ffi_state_get", 0, "rt_ffi_state_get"},
			[]any{"ffi_state_set", 1, "rt_ffi_state_set"},
			[]any{"ffi_handle_new", 1, "rt_ffi_handle_new"},
			[]any{"ffi_handle_get", 1, "rt_ffi_handle_get"},
			[]any{"ffi_handle_set", 2, "rt_ffi_handle_set"},
			[]any{"ffi_handle_take", 1, "rt_ffi_handle_take"},
			[]any{"ffi_handle_put", 2, "rt_ffi_handle_put"},
			[]any{"ffi_handle_poison", 1, "rt_ffi_handle_poison"},
			[]any{"ffi_handle_free", 1, "rt_ffi_handle_free"},
			[]any{"ffi_handle_valid_p", 1, "rt_ffi_handle_valid_p"},
			[]any{"ffi_ext_bytes_wrap", 1, "rt_ffi_ext_bytes_wrap"},
			[]any{"ext_bytes_p", 1, "rt_ext_bytes_p"},
			[]any{"ext_bytes_from_str", 1, "rt_ext_bytes_from_str"},
			[]any{"ext_bytes_len", 1, "rt_ext_bytes_len"},
			[]any{"mut_bytes_p", 1, "rt_mut_bytes_p"},
			[]any{"mut_bytes_len", 1, "rt_mut_bytes_len"},
			[]any{"mut_bytes_u8_at", 2, "rt_mut_bytes_u8_at"},
			[]any{"mut_bytes_u16_at", 2, "rt_mut_bytes_u16_at"},
			[]any{"mut_bytes_u32_at", 2, "rt_mut_bytes_u32_at"},
			[]any{"mut_bytes_i64_at", 2, "rt_mut_bytes_i64_at"},
			[]any{"mut_bytes_set_u8", 3, "rt_mut_bytes_set_u8"},
			[]any{"mut_bytes_set_u16", 3, "rt_mut_bytes_set_u16"},
			[]any{"mut_bytes_set_u32", 3, "rt_mut_bytes_set_u32"},
			[]any{"mut_bytes_set_i64", 3, "rt_mut_bytes_set_i64"},
			[]any{"mut_bytes_fill", 4, "rt_mut_bytes_fill"},
			[]any{"mut_bytes_copy_from", 5, "rt_mut_bytes_copy_from"},
			[]any{"mut_bytes_swizzle4", 6, "rt_mut_bytes_swizzle4"},
			[]any{"mut_bytes_color_conv", 9, "rt_mut_bytes_color_conv"},
			[]any{"mut_bytes_png_unfilter", 9, "rt_mut_bytes_png_unfilter"},
			[]any{"mut_bytes_yuv420_to_rgba", 9, "rt_mut_bytes_yuv420_to_rgba"},
			[]any{"ext_bytes_u8_at", 2, "rt_ext_bytes_u8_at"},
			[]any{"ext_bytes_u16_at", 2, "rt_ext_bytes_u16_at"},
			[]any{"ext_bytes_u32_at", 2, "rt_ext_bytes_u32_at"},
			[]any{"ext_bytes_i64_at", 2, "rt_ext_bytes_i64_at"},
			[]any{"ext_bytes_u64_at", 2, "rt_ext_bytes_u64_at"},
			[]any{"ext_bytes_slice", 3, "rt_ext_bytes_slice"},
			[]any{"ext_bytes_to_str", 3, "rt_ext_bytes_to_str"},
			[]any{"ext_bytes_crc32c", 4, "rt_ext_bytes_crc32c"},
			[]any{"ext_bytes_eq", 2, "rt_ext_bytes_eq"},
			[]any{"ext_bytes_eq_str_at", 3, "rt_ext_bytes_eq_str_at"},
			[]any{"ext_bytes_cmp_str_range", 4, "rt_ext_bytes_cmp_str_range"},
			[]any{"ext_bytes_f32_dot_at", 4, "rt_ext_bytes_f32_dot_at"},
			[]any{"ext_bytes_f32_l2_at", 4, "rt_ext_bytes_f32_l2_at"},
			[]any{"ext_bytes_f32_certify_slab", 5, "rt_b_ext_bytes_f32_certify_slab"},
			[]any{"ffi_secret_alloc", 1, "rt_ffi_secret_alloc"},
			[]any{"ffi_zeroize", 2, "rt_ffi_zeroize"},
			[]any{"sys_fd_read_ptr", 3},
			[]any{"sys_fd_read_exact_ptr", 3},
			[]any{"sys_fd_write_ptr", 3},
			[]any{"sys_fd_read_bytes", 2},
			[]any{"sys_fd_write_bytes", 4},
		},
		__th_1,
	)
	__th_3 := xaAirRtBcloAddSpecs(
		[]any{
			[]any{"fd_open", 3},
			[]any{"fd_close", 1},
			[]any{"fd_size", 1},
			[]any{"fd_pread", 3},
			[]any{"fd_pwrite", 3},
			[]any{"fd_write_append", 2},
			[]any{"fd_pread_u8", 3},
			[]any{"fd_pwrite_u8", 5},
			[]any{"fd_fdatasync", 1},
			[]any{"fd_ftruncate", 2},
			[]any{"fd_fallocate", 3},
			[]any{"fd_fallocate_keep_size", 3},
			[]any{"fd_pwrite_u8_slice", 5, "rt_b_fd_pwrite_u8"},
			[]any{"crc32c_u8_vec", 4},
			[]any{"crc32c_str", 4},
			[]any{"crc32_ieee_u8_vec", 4},
			[]any{"crc32_ieee_str", 4},
			[]any{"adler32_update", 4},
			[]any{"adler32_combine", 3},
			[]any{"fd_fsync_dir", 1},
			[]any{"fd_flock", 2},
			[]any{"fd_mmap_ro", 3},
			[]any{"fd_munmap", 1},
			[]any{"fd_mmap_len", 1},
			[]any{"fd_mmap_read_u8", 3},
			[]any{"fd_mmap_read_i64", 2},
			[]any{"fd_mmap_read_i64_vec", 3},
			[]any{"fd_mmap_read_f64_vec", 3},
			[]any{"fd_mmap_read_i32_vec", 3},
			[]any{"fd_mmap_read_f32_vec", 3},
			[]any{"bytes_crc32c", 3},
			[]any{"bytes_to_i64_vec", 3},
			[]any{"bytes_to_f64_vec", 3},
			[]any{"bytes_to_i32_vec", 3},
			[]any{"bytes_to_f32_vec", 3},
			[]any{"bytes_from_tvec", 3},
			[]any{"i32_vec_filter_range", 5},
			[]any{"f64_vec_filter_sel", 5},
			[]any{"i32_vec_hist", 4},
			[]any{"f64_vec_scatter_add", 5},
			[]any{"i64_vec_radix_part8", 4},
			[]any{"i32_vec_pack_cond", 7},
			[]any{"i64_vec_count_distinct_sel", 2},
			[]any{"i64_vec_hash_sum", 4},
			[]any{"f64_vec_mul_add1", 3},
			[]any{"f64_vec_scatter_add2", 6},
			[]any{"i32_vec_filter_sel", 4},
			[]any{"f64_vec_dot_sel", 3},
			[]any{"i32_vec_mask_range", 5},
			[]any{"f64_vec_mask_filter", 6},
			[]any{"f64_vec_mask_dot", 4},
			[]any{"f32_vec_dot_batch", 8},
			[]any{"f32_vec_dot_rows", 7},
			[]any{"f32_vec_dot_at", 5},
			[]any{"ext_bytes_f32_dot_batch", 9},
			[]any{"ext_bytes_f32_beam_search", 4},
			[]any{"f64_beam_reset", 4},
			[]any{"f64_beam_merge", 7},
			[]any{"f64_beam_pop", 2},
			[]any{"f64_beam_sort", 3},
			[]any{"f32_vec_rng_select", 10},
			[]any{"f32_beam_step", 10},
			[]any{"f32_beam_search", 10},
			[]any{"u8_vec_hamming_rows", 6},
			[]any{"u8_vec_adc_rows", 6},
			[]any{"uring_probe", 0},
			[]any{"uring_batch_pwrite_sync", 4},
			[]any{"uring_batch_pread_u8", 3},
			[]any{"uring_open", 1},
			[]any{"uring_close", 1},
			[]any{"uring_ring_pwrite_sync", 5},
			[]any{"uring_ring_pread_u8", 4},
		},
		__th_2,
	)
	__th_4 := xaAirRtBcloAddSpecs(
		[]any{
			[]any{"bytes_u16_at", 2},
			[]any{"bytes_u56_at", 2},
			[]any{"bytes_u16be_at", 2},
			[]any{"bytes_u32be_at", 2},
			[]any{"fxmulhi", 2},
			[]any{"strbuf_push_u16", 2},
			[]any{"strbuf_push_u32", 2},
			[]any{"strbuf_push_u56", 2},
			[]any{"strbuf_push_u64", 2},
			[]any{"bytes_f64_at", 2},
			[]any{"bytes_f32_at", 2},
			[]any{"bytes_f64be_at", 2},
			[]any{"f64_vec_make", 2},
			[]any{"vec_make", 2},
			[]any{"bytes_ascii_upcase", 1},
			[]any{"bytes_ascii_downcase", 1},
			[]any{"bytes_xxh32", 4},
			[]any{"bytes_xxh64", 4},
			[]any{"bytes_xxh64_low", 4},
			[]any{"bytes_aes128_ecb_block", 2},
			[]any{"bytes_aes256_ecb_block", 2},
			[]any{"bytes_aes128_ecb_decrypt_block", 2},
			[]any{"bytes_aes256_ecb_decrypt_block", 2},
			[]any{"bytes_aes128_cbc_mac", 3},
			[]any{"bytes_aes128_ctr32be", 3},
			[]any{"bytes_aes128_gcm_seal", 4},
			[]any{"bytes_aes128_gcm_open", 4},
			[]any{"bytes_aes256_gcm_seal", 4},
			[]any{"bytes_aes256_gcm_open", 4},
			[]any{"bytes_aes128_gcm_seal_iv", 4},
			[]any{"bytes_aes128_gcm_open_iv", 4},
			[]any{"bytes_aes256_gcm_seal_iv", 4},
			[]any{"bytes_aes256_gcm_open_iv", 4},
			[]any{"bytes_chacha20_poly1305_seal", 4},
			[]any{"bytes_chacha20_poly1305_open", 4},
			[]any{"secret_slot_from_ffi", 2},
			[]any{"secret_slot_aead_seal_into", 7},
			[]any{"secret_slot_aead_open_into", 7},
			[]any{"bytes_sha256_midstate", 1},
			[]any{"bytes_sha256_from_midstate", 5},
			[]any{"bytes_sha256_slice", 4},
			[]any{"bytes_sha512", 1},
			[]any{"bytes_sha384", 1},
			[]any{"bytes_sha1", 1},
			[]any{"bytes_hmac_sha1", 2},
			[]any{"bytes_hmac_sha256_init", 1},
			[]any{"bytes_hmac_sha256_mac", 2},
			[]any{"bytes_blake2b", 3},
			[]any{"bytes_blake2b_param", 5},
			[]any{"bytes_modexp_ct", 3},
			[]any{"bytes_keccak_f1600", 1},
			[]any{"bytes_keccak_absorb", 3},
			[]any{"bytes_keccak_sponge", 4},
			[]any{"i64_vec_ntt", 4},
			[]any{"bytes_keccak_f1600_4x", 1},
			[]any{"bytes_keccak_xof4x", 4},
			[]any{"i64_vec_pqmul", 4},
			[]any{"i64_vec_ecc", 4},
			[]any{"strbuf_push_f64", 2},
			[]any{"strbuf_push_f32", 2},
			[]any{"f64_to_bits", 1},
			[]any{"bits_to_f64", 1},
			[]any{"i64_popcnt", 1},
			[]any{"i64_ctz", 1},
			[]any{"i64_clz", 1},
			[]any{"f64_fma", 3},
			[]any{"f32_fma", 3},
			[]any{"f16_bits_to_f32", 1},
			[]any{"f32_to_f16_bits", 1},
			[]any{"vecx_append", 2},
			[]any{"vecx_push", 2},
			[]any{"vecx_sub", 3},
			[]any{"vecx_take", 2},
			[]any{"vecx_drop", 2},
			[]any{"vecx_tail", 1},
		},
		__th_3,
	)
	return xaAirRtBcloAddSpecs(xaWordU64BcloSpecs(), __th_4)
}

// Returns the complete map of first-class builtin closure descriptors (rt_clo_*) emitted on demand.
func xaAirRtBcloTable() any {
	return xaAirRtBcloTableB(xaAirRtBcloTableA())
}

// Proven result kind of the f32 gather-dot, f64 beam, beam-step and diversity-selection runtime builtins (copying
// and in-place forms), else nil.
func xaAirRtSimdFact(rtn any) any {
	if (alEqual(rtn, "rt_b_f32_vec_dot_at") ||
		alEqual(rtn, "rt_ext_bytes_f32_dot_at") ||
		alEqual(rtn, "rt_ext_bytes_f32_l2_at")) {
		return []any{"kind", "f64"}
	} else if (alEqual(rtn, "rt_b_f32_vec_rng_select") || alEqual(rtn, "rt_fbip_f32_vec_rng_select")) {
		return []any{"kind", "i32-vec"}
	} else if (alEqual(rtn, "rt_b_f32_vec_dot_batch") ||
		alEqual(rtn, "rt_fbip_f32_vec_dot_batch") ||
		alEqual(rtn, "rt_b_ext_bytes_f32_dot_batch") ||
		alEqual(rtn, "rt_fbip_ext_bytes_f32_dot_batch") ||
		alEqual(rtn, "rt_b_ext_bytes_f32_beam_search") ||
		alEqual(rtn, "rt_fbip_ext_bytes_f32_beam_search") ||
		alEqual(rtn, "rt_b_f32_vec_dot_rows") ||
		alEqual(rtn, "rt_fbip_f32_vec_dot_rows") ||
		alTruthy(stringEqAt(rtn, 0, "rt_b_f64_beam_")) ||
		alTruthy(stringEqAt(rtn, 0, "rt_fbip_f64_beam_")) ||
		alEqual(rtn, "rt_b_f32_beam_step") ||
		alEqual(rtn, "rt_fbip_f32_beam_step") ||
		alEqual(rtn, "rt_b_f32_beam_search") ||
		alEqual(rtn, "rt_fbip_f32_beam_search") ||
		alEqual(rtn, "rt_b_u8_vec_hamming_rows") ||
		alEqual(rtn, "rt_fbip_u8_vec_hamming_rows") ||
		alEqual(rtn, "rt_b_u8_vec_adc_rows") ||
		alEqual(rtn, "rt_fbip_u8_vec_adc_rows")) {
		return []any{"kind", "f64-vec"}
	} else {
		return nil
	}
}

// Checks whether a string label is a fresh rt_clo_* entry in tbl (rejecting non-'r' prefixes before hashing).
func xaAirRtNewBcloP(lbl any, tbl any, seen any) any {
	return alAnd(
		(alLen(lbl) >= 7),
		func() any {
			return alAnd(
				(alAt(lbl, 0) == 114),
				func() any {
					return alAnd(
						stringEqAt(lbl, 0, "rt_clo_"),
						func() any {
							return alAnd(xaSbHasP(lbl, tbl), func() any { return (!(alTruthy(xaSbHasP(lbl, seen)))) })
						},
					)
				},
			)
		},
	)
}

// Records a referenced builtin closure label once if present in the builtin-closure table. Every table key
// starts with "rt_clo_", so a non-allocating prefix test rejects all other strings before any hashing.
func xaAirRtAddBclo(lbl any, tbl any, seen any, acc any) any {
	if (stringp(lbl) && alTruthy(xaAirRtNewBcloP(lbl, tbl, seen))) {
		return alCons(xaSbPut(lbl, true, seen), alCons(lbl, acc))
	} else {
		return alCons(seen, acc)
	}
}

// Resolves a __xa_b_* or builtin name from h.clo.new to its canonical rt_clo_* label.
func xaAirRtResolveCloLbl(cname any) any {
	subnm := func() any { if ((alLen(cname) >= 7) && alEqual(alSub(cname, 0, 7), "__xa_b_")) { return alSub(cname, 7, alLen(cname)) }; return cname }()
	bi := xaBuiltinInfo(subnm)
	if (!(bi == nil)) {
		return nth(2, bi)
	} else {
		return cname
	}
}

// Pushes vector elements onto an iterative scan stack for S-expression builtin-closure discovery.
func xaAirRtPushVecElems(v any, i any, n any, stk any) any {
	if (i >= n) {
		return stk
	} else {
		return xaAirRtPushVecElems(v, alWrap((i + 1)), n, alCons(alAt(v, i), stk))
	}
}

// Fast-rejects the common AIR operand tag symbols so symbol-to-string is never called on them during scanning.
func xaAirRtAirTagSymP(x any) any {
	return (alEq(x, alSym("var")) ||
		alEq(x, alSym("imm-i")) ||
		alEq(x, alSym("imm-sym")) ||
		alEq(x, alSym("imm-f")) ||
		alEq(x, alSym("imm-b")) ||
		alEq(x, alSym("type")) ||
		alEq(x, alSym("blk")))
}

// Walks a list spine and deferred work stack without allocating cons cells for list traversal or 2-element AIR
// operands, preserving exact left-to-right pair order and right-to-left vector element order with compact code.
func xaAirRtScanListBclos(xs any, stk any, tbl any, seen any, acc any) any {
	if (xs == nil) {
		if (stk == nil) {
			return alCons(seen, acc)
		} else {
			return xaAirRtScanListBclos(alHead(stk), alTail(stk), tbl, seen, acc)
		}
	} else if pairp(xs) {
		hd := alHead(xs)
		tl := alTail(xs)
		if pairp(hd) {
			h1 := alHead(hd)
			h2 := alTail(hd)
			if (pairp(h2) && (alTail(h2) == nil) && symbolp(h1) && alTruthy(xaAirRtAirTagSymP(h1))) {
				v := alHead(h2)
				if stringp(v) {
					if alTruthy(xaAirRtNewBcloP(v, tbl, seen)) {
						return xaAirRtScanListBclos(tl, stk, tbl, xaSbPut(v, true, seen), alCons(v, acc))
					} else {
						return xaAirRtScanListBclos(tl, stk, tbl, seen, acc)
					}
				} else if (numberp(v) || (v == nil) || f64p(v)) {
					return xaAirRtScanListBclos(tl, stk, tbl, seen, acc)
				} else {
					return xaAirRtScanListBclos(
						h2,
						func() any { if (tl == nil) { return stk }; return alCons(tl, stk) }(),
						tbl,
						seen,
						acc,
					)
				}
			} else {
				return xaAirRtScanListBclos(
					hd,
					func() any { if (tl == nil) { return stk }; return alCons(tl, stk) }(),
					tbl,
					seen,
					acc,
				)
			}
		} else if stringp(hd) {
			if alTruthy(xaAirRtNewBcloP(hd, tbl, seen)) {
				return xaAirRtScanListBclos(tl, stk, tbl, xaSbPut(hd, true, seen), alCons(hd, acc))
			} else {
				return xaAirRtScanListBclos(tl, stk, tbl, seen, acc)
			}
		} else if symbolp(hd) {
			if alTruthy(xaAirRtAirTagSymP(hd)) {
				return xaAirRtScanListBclos(tl, stk, tbl, seen, acc)
			} else {
				s := alStr(hd)
				if alTruthy(xaAirRtNewBcloP(s, tbl, seen)) {
					return xaAirRtScanListBclos(tl, stk, tbl, xaSbPut(s, true, seen), alCons(s, acc))
				} else {
					return xaAirRtScanListBclos(tl, stk, tbl, seen, acc)
				}
			}
		} else if vecp(hd) {
			return xaAirRtScanListBclos(
				xaAirRtPushVecElems(hd, 0, alLen(hd), nil),
				func() any { if (tl == nil) { return stk }; return alCons(tl, stk) }(),
				tbl,
				seen,
				acc,
			)
		} else {
			return xaAirRtScanListBclos(tl, stk, tbl, seen, acc)
		}
	} else if (stringp(xs) || symbolp(xs) || vecp(xs)) {
		return xaAirRtScanListBclos([]any{xs}, stk, tbl, seen, acc)
	} else {
		return xaAirRtScanListBclos(nil, stk, tbl, seen, acc)
	}
}

// Iteratively walks AIR/compiler data structures to find all referenced rt_clo_* builtin closure labels.
func xaAirRtScanSexpBclos(stk any, tbl any, seen any, acc any) any {
	return xaAirRtScanListBclos(stk, nil, tbl, seen, acc)
}

// Scans one block's instructions (including h.clo.new callees) for referenced builtin closure labels.
func xaAirRtCollectInstsBclos(insts any, i any, n any, tbl any, seen any, acc any) any {
	if (i >= n) {
		return alCons(seen, acc)
	} else {
		ins := xaAirVInstAt(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		if ((alLen(op) == 9) && alEqual(op, "h.clo.new")) {
			lbl := xaAirRtResolveCloLbl(xaAirVCalleeName(args))
			res1 := func() any { if (stringp(lbl) && alTruthy(xaAirRtNewBcloP(lbl, tbl, seen))) { return xaAirRtScanListBclos(args, nil, tbl, xaSbPut(lbl, true, seen), alCons(lbl, acc)) }; return xaAirRtScanListBclos(args, nil, tbl, seen, acc) }()
			return xaAirRtCollectInstsBclos(insts, alWrap((i + 1)), n, tbl, alHead(res1), alTail(res1))
		} else {
			res1 := xaAirRtScanListBclos(args, nil, tbl, seen, acc)
			return xaAirRtCollectInstsBclos(insts, alWrap((i + 1)), n, tbl, alHead(res1), alTail(res1))
		}
	}
}

// Scans all basic blocks and terminators of a function for referenced builtin closure labels.
func xaAirRtCollectBlksBclos(blks any, b any, nb any, tbl any, seen any, acc any) any {
	if (b >= nb) {
		return alCons(seen, acc)
	} else {
		blk := xaAirVBlkAt(blks, b)
		insts := xaAirBlkInsts(blk)
		r0 := xaAirRtCollectInstsBclos(insts, 0, xaAirVNinsts(insts), tbl, seen, acc)
		tm := xaAirBlkTerm(blk)
		r1 := func() any { if (tm == nil) { return r0 }; return xaAirRtScanSexpBclos(xaAirTermArgs(tm), tbl, alHead(r0), alTail(r0)) }()
		return xaAirRtCollectBlksBclos(blks, alWrap((b + 1)), nb, tbl, alHead(r1), alTail(r1))
	}
}

// Scans all functions in a lowered module for referenced builtin closure labels.
func xaAirRtCollectFnsBclos(fns any, tbl any, seen any, acc any) any {
	if (fns == nil) {
		return alCons(seen, acc)
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		r := xaAirRtCollectBlksBclos(blks, 0, xaAirVNblks(blks), tbl, seen, acc)
		return xaAirRtCollectFnsBclos(alTail(fns), tbl, alHead(r), alTail(r))
	}
}

// Collects the deduplicated list of rt_clo_* builtin closures needed across lowered AIR and compiler data/quotes.
func xaAirRtCollectBcloRefs(lmod any, cmod any) any {
	tbl := xaAirRtBcloTable()
	r0 := func() any { if (lmod == nil) { return alCons(map[any]any{}, nil) }; return xaAirRtCollectFnsBclos(xaAirModFuncs(lmod), tbl, map[any]any{}, nil) }()
	r1 := func() any { if (lmod == nil) { return r0 }; return xaAirRtScanSexpBclos(xaAirModData(lmod), tbl, alHead(r0), alTail(r0)) }()
	r2 := func() any { if (cmod == nil) { return r1 }; return xaAirRtScanSexpBclos(xaCmodXcmdata(cmod), tbl, alHead(r1), alTail(r1)) }()
	r3 := func() any { if (cmod == nil) { return r2 }; return xaAirRtScanSexpBclos(xaCmodXcmquos(cmod), tbl, alHead(r2), alTail(r2)) }()
	return reverse(alTail(r3))
}

// Maps an AIR trap kind string (type, bounds, div0, fuel, stack, etc.) to its runtime trap routine label.
func xaAirRtTrapLabel(kind any) any {
	if alEqual(kind, "type") {
		return "rt_err_type"
	} else if alEqual(kind, "pair") {
		return "rt_err_pair"
	} else if alEqual(kind, "int") {
		return "rt_err_not_num"
	} else if alEqual(kind, "i64") {
		return "rt_err_i64_val"
	} else if alEqual(kind, "bounds") {
		return "rt_prim_oob"
	} else if alEqual(kind, "div0") {
		return "rt_div_zero"
	} else if alEqual(kind, "arity") {
		return "rt_err_arity"
	} else if alEqual(kind, "overflow") {
		return "rt_err_i64raw_ovf"
	} else if alEqual(kind, "cap") {
		return "rt_sb_cap_err"
	} else if alEqual(kind, "stack") {
		return "rt_sb_stack_err"
	} else if alEqual(kind, "fuel") {
		return "rt_sandbox_fuel_err"
	} else if alEqual(kind, "oom") {
		return "rt_gc_oom"
	} else {
		return "rt_err_type"
	}
}

// Adds both the underlying builtin function and rt_clo_* label referenced by an h.clo.new callee.
func xaAirRtShakeAddCloRef(cname any, acc any) any {
	subnm := func() any { if ((alLen(cname) >= 7) && alEqual(alSub(cname, 0, 7), "__xa_b_")) { return alSub(cname, 7, alLen(cname)) }; return cname }()
	bi := xaBuiltinInfo(subnm)
	if (bi == nil) {
		return alCons(cname, acc)
	} else {
		return alCons(nth(1, bi), alCons(nth(2, bi), acc))
	}
}

// Select the exact software fallback by opcode, floating-point lane type and lane count.
// Scalar operations use one lane; integer vectors and preconditioned 32-byte FMA need no helper.
func xaAirFpxSoftHelper(op any, lane any, lanes any) any {
	if alEqual(op, "l.f16.widen") {
		return "rt_f16_to_f32"
	} else if alEqual(op, "l.f16.narrow") {
		return "rt_f32_to_f16"
	} else if alEqual(op, "l.ffloor") {
		return "rt_soft_f64_floor"
	} else if alEqual(op, "l.fceil") {
		return "rt_soft_f64_ceil"
	} else if alEqual(op, "l.ftrunc") {
		return "rt_soft_f64_trunc"
	} else if alEqual(op, "v.f16.widen") {
		return "rt_f16_widen_v"
	} else if alEqual(op, "v.f16.narrow") {
		return "rt_f16_narrow_v"
	} else if alEqual(op, "l.fma") {
		if alEqual(lane, "f32") {
			return "rt_fma_soft_f32"
		} else {
			return "rt_fma_soft_f64"
		}
	} else if alEqual(op, "l.fmsub") {
		if alEqual(lane, "f32") {
			return "rt_fmsub_soft_f32"
		} else {
			return "rt_fmsub_soft_f64"
		}
	} else if alEqual(op, "v.fma") {
		if alEqual(lane, "f32") {
			if alEqual(lanes, 4) {
				return "rt_fma_soft_v4f32"
			} else if alEqual(lanes, 8) {
				return nil
			} else {
				return "rt_fma_soft_f32"
			}
		} else if alEqual(lane, "f64") {
			if alEqual(lanes, 2) {
				return "rt_fma_soft_v2f64"
			} else if alEqual(lanes, 4) {
				return nil
			} else {
				return "rt_fma_soft_f64"
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extracts extra subtype roots from inline `l.alloc`/`l.alloc.fill` header subtags so closed-world shaking
// never misses heap-allocated floats, raw structs, slices, maps, or typed vectors created without a runtime call.
// local
func xaAirRtShakeAllocRefs(args any, acc any) any {
	h := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
	if (pairp(h) && alEq(xaAirVOpTag(h), alSym("imm-i")) && numberp(xaAirVOpArg1(h))) {
		sub := (xaAirVOpArg1(h) & 248)
		__xar_case_k := sub
		switch __xar_case_k {
		case 216:
			return alCons("rt_f64_box", acc)
		case 120:
			return alCons("rt_f64_box", alCons("rt_w1d_raws_at", acc))
		case 152:
			return alCons("rt_w1d_raws_at", acc)
		case 56:
			return alCons("rt_b_f64_vec_len", acc)
		case 88:
			return alCons("rt_b_f32_vec_len", acc)
		case 136:
			return alCons("rt_b_i64_vec_len", acc)
		case 184:
			return alCons("rt_b_i32_vec_len", acc)
		case 248:
			return alCons("rt_b_u8_vec_len", acc)
		case 200:
			return alCons("rt_b_slice_ref", acc)
		case 168:
			return alCons("rt_w1d_hnode_eq", acc)
		default:
			return acc
		}
	} else {
		return alCons("rt_f64_box", alCons("rt_w1d_raws_at", alCons("rt_b_f64_vec_len", alCons("rt_b_f32_vec_len", alCons("rt_b_i64_vec_len", alCons("rt_b_i32_vec_len", alCons("rt_b_u8_vec_len", alCons("rt_b_slice_ref", alCons("rt_w1d_hnode_eq", acc)))))))))
	}
}

// Extracts all direct and implicit runtime routine dependencies from one lowered AIR instruction for tree shaking.
func xaAirRtShakeFnRefsInst(ins any, acc any) any {
	op0 := xaAirInstOp(ins)
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	args := xaAirInstArgs(ins)
	if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
		return alCons(xaAirVCalleeName(args), acc)
	} else if alEqual(op, "l.sym.addr") {
		return alCons(func() any {
			a0 := xaAirVOpArg1(nth(0, args))
			if stringp(a0) {
				return a0
			} else {
				return alStr(a0)
			}
		}(), acc)
	} else if alEqual(op, "h.clo.new") {
		acc1 := func() any { if (xaListLen(args) > 1) { return alCons("rt_alloc_clo", alCons("rt_rem_slot", acc)) }; return acc }()
		return xaAirRtShakeAddCloRef(xaAirVCalleeName(args), acc1)
	} else if (alEqual(op, "h.const") || alEqual(op, "l.const")) {
		if pairp(args) {
			tg := xaAirVOpTag(alHead(args))
			v := xaAirVOpArg1(alHead(args))
			if alEq(tg, alSym("imm-sym")) {
				s := func() any { if stringp(v) { return v }; return alStr(v) }()
				if (alEqual(s, "t") || alEqual(s, "nil") || alTruthy(stringEqAt(s, 0, "rt_"))) {
					return alCons(s, acc)
				} else {
					return alCons("rt_intern_buf", alCons(s, acc))
				}
			} else if alEq(tg, alSym("imm-f")) {
				return alCons("rt_f64_box", acc)
			} else if (alEq(tg, alSym("imm-i")) &&
				numberp(v) &&
				(!f64p(v)) &&
				(!alTruthy(xaAirRtFixnumFitsP(v))) &&
				(alEqual(op, "h.const") ||
					alTruthy(func() any {
						ds := xaAirInstDsts(ins)
						return (pairp(ds) && alEqual(nth(1, alHead(ds)), "val"))
					}()))) {
				return alCons("rt_cstr_to_num", acc)
			} else if alEq(tg, alSym("imm-data")) {
				ds := func() any { if stringp(v) { return v }; return alStr(v) }()
				if ((alLen(ds) >= 3) && alEqual(alSub(ds, 0, 3), "bi_")) {
					return alCons("rt_cstr_to_num", acc)
				} else if ((alLen(ds) >= 4) && alEqual(alSub(ds, 0, 4), "sym_")) {
					return alCons("rt_intern_buf", acc)
				} else if (((alLen(ds) >= 4) && alEqual(alSub(ds, 0, 4), "f64_")) ||
					((alLen(ds) >= 5) && alEqual(alSub(ds, 0, 5), "xf64_"))) {
					return alCons("rt_f64_box", acc)
				} else {
					return acc
				}
			} else {
				return acc
			}
		} else {
			return acc
		}
	} else if alEqual(op, "h.arena.enter") {
		return alCons("rt_arena_enter", acc)
	} else if alEqual(op, "h.arena.exit") {
		return alCons("rt_arena_exit", alCons("rt_arena_exit_mv", acc))
	} else if alEqual(op, "h.catch.enter") {
		return alCons("rt_catch_barrier", alCons("rt_err_catch_depth", acc))
	} else if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
		return alCons("rt_call_clo", acc)
	} else if (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill")) {
		return xaAirRtShakeAllocRefs(
			args,
			alCons("rt_alloc", alCons("rt_alloc_slow", alCons("rt_rem_slot", acc))),
		)
	} else if alEqual(op, "l.store.wb") {
		return alCons("rt_rem_slot", acc)
	} else if (alEqual(op, "l.sdiv") ||
		alEqual(op, "l.udiv") ||
		alEqual(op, "l.srem") ||
		alEqual(op, "l.urem")) {
		return alCons("rt_div_zero", acc)
	} else if (alEqual(op, "l.fma") ||
		alEqual(op, "l.fmsub") ||
		alEqual(op, "v.fma") ||
		alEqual(op, "l.f16.widen") ||
		alEqual(op, "l.f16.narrow") ||
		alEqual(op, "v.f16.widen") ||
		alEqual(op, "v.f16.narrow") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc")) {
		ty := nth(1, alHead(xaAirInstDsts(ins)))
		lane := func() any { if pairp(ty) { return alStr(nth(1, ty)) }; return ty }()
		lanes := func() any { if pairp(ty) { return nth(2, ty) }; return 1 }()
		rt := xaAirFpxSoftHelper(op, lane, lanes)
		if alEqual(op, "v.f16.widen") {
			return alCons(rt, alCons("rt_f16_to_f32", acc))
		} else if alEqual(op, "v.f16.narrow") {
			return alCons(rt, alCons("rt_f32_to_f16", acc))
		} else if alTruthy(rt) {
			return alCons(rt, acc)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Extracts direct and implicit runtime routine dependencies from a block terminator (tailcalls, catch-ret, traps).
func xaAirRtShakeFnRefsTerm(tm any, acc any) any {
	if (tm == nil) {
		return acc
	} else {
		op0 := xaAirTermOp(tm)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirTermArgs(tm)
		if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
			a1 := alCons(xaAirVCalleeName(args), acc)
			if (xaAirVGetAttr(xaAirTermAttrs(tm), "ret-guard") == nil) {
				return a1
			} else {
				return alCons("rt_tail_guard", alCons("rt_err_i64_val", a1))
			}
		} else if alEqual(op, "tailcall.clo") {
			a1 := alCons("rt_call_clo", acc)
			if (xaAirVGetAttr(xaAirTermAttrs(tm), "ret-guard") == nil) {
				return a1
			} else {
				return alCons("rt_tail_guard", alCons("rt_err_i64_val", a1))
			}
		} else if alEqual(op, "h.catch-ret") {
			return alCons("rt_arena_unwind_to", alCons("rt_unwind_return", acc))
		} else if alEqual(op, "trap") {
			if pairp(args) {
				k0 := xaAirVOpArg1(alHead(args))
				kind := func() any { if stringp(k0) { return k0 }; return alStr(k0) }()
				return alCons(func() any { if alEqual(kind, "user") { return "rt_b_error" }; return xaAirRtTrapLabel(kind) }(), acc)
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

// Collects runtime routine references across all instructions in a basic block.
func xaAirRtShakeScanInsts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirRtShakeScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaAirRtShakeFnRefsInst(xaAirVInstAt(insts, i), acc),
		)
	}
}

// Collects runtime routine references across all blocks and terminators of an AIR function.
func xaAirRtShakeScanBlks(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		__th_1 := acc
		__th_2 := xaAirRtShakeScanInsts(insts, 0, xaAirVNinsts(insts), __th_1)
		__th_3 := xaAirRtShakeFnRefsTerm(xaAirBlkTerm(blk), __th_2)
		return xaAirRtShakeScanBlks(blks, alWrap((i + 1)), n, __th_3)
	}
}

// Scans every function in a user AIR module to seed the runtime tree-shaker root set.
func xaAirRtShakeScanModFns(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaAirRtShakeScanModFns(alTail(fns), xaAirRtShakeScanBlks(blks, 0, xaAirVNblks(blks), acc))
	}
}

// True when integer `n` fits in a 61-bit tagged fixnum without needing a `xbig_*` / `rt_cstr_to_num` slot.
// local
func xaAirRtFixnumFitsP(n any) any {
	return (numberp(n) && (!f64p(n)) && (n >= -1152921504606846976) && (n <= 1152921504606846975))
}

// True when float literal string `s` lowers to static IEEE-754 bits (hex or special inf/nan) rather than `rt_b_f64`.
// local
func xaAirRtF64StaticStrP(s any) any {
	return alOr(
		xaAirHexImmP(s),
		func() any {
			return func() any {
				low := stringDowncase(s)
				return (alEqual(low, "inf") || alEqual(low, "+inf") || alEqual(low, "-inf") || alEqual(low, "nan"))
			}()
		},
	)
}

// Push elements of vector `v` onto quote-root worklist `stk` at init-frame slot `slot`.
// local
func xaAirRtQvalPushVec(v any, i any, slot any, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaAirRtQvalPushVec(v, alWrap((i - 1)), slot, alCons(alCons(slot, alVecRef(v, i)), stk))
	}
}

// Push every element of proper list `xs` onto quote-root worklist `stk` at `slot`.
// local
func xaAirRtQvalPushElems(xs any, slot any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaAirRtQvalPushElems(alTail(xs), slot, alCons(alCons(slot, alHead(xs)), stk))
	}
}

// Push every car and non-nil tail of proper or improper list `xs` onto quote-root worklist `stk` at `slot`,
// preserving dotted `__xa_vec_lit` / `__xa_map_lit` tails as single values (matching `xa-be-a64-q-list-split`).
// local
func xaAirRtQvalPushList(xs any, slot any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (pairp(xs) &&
		symbolp(alHead(xs)) &&
		alTruthy(func() any {
			hd := alStr(alHead(xs))
			return (alEqual(hd, "__xa_vec_lit") || alEqual(hd, "__xa_map_lit"))
		}())) {
		return alCons(alCons(slot, xs), stk)
	} else if pairp(xs) {
		return xaAirRtQvalPushList(alTail(xs), slot, alCons(alCons(slot, alHead(xs)), stk))
	} else {
		return alCons(alCons(slot, xs), stk)
	}
}

// Push every key and value of compile-time map `m` onto quote-root worklist `stk` at `slot`.
// local
func xaAirRtQvalPushMap(ks any, m any, slot any, stk any) any {
	if (ks == nil) {
		return stk
	} else {
		k := alHead(ks)
		return xaAirRtQvalPushMap(
			alTail(ks),
			m,
			slot,
			alCons(alCons(slot, k), alCons(alCons(slot, alGet(m, k)), stk)),
		)
	}
}

// Walk quote-root worklist `stk` of `(slot . datum)` pairs, accumulating a 5-bit requirement bitmask:
// 1=f64 (`rt_b_f64`), 2=bigint (`rt_cstr_to_num`), 4=map (`rt_b_map_from_pairs`),
// 8=wide-vec (`rt_w2p_alloc_vec_nil`), 16=cons (`rt_b_cons`).
// local
func xaAirRtScanQvalLoop(stk any, flags any) any {
	if (stk == nil) {
		return flags
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		slot := alHead(it)
		x := alTail(it)
		if (x == nil) {
			return xaAirRtScanQvalLoop(rem, flags)
		} else if f64p(x) {
			return xaAirRtScanQvalLoop(rem, (flags | 1))
		} else if numberp(x) {
			return xaAirRtScanQvalLoop(
				rem,
				func() any { if alTruthy(xaAirRtFixnumFitsP(x)) { return flags }; return (flags | 2) }(),
			)
		} else if stringp(x) {
			return xaAirRtScanQvalLoop(rem, flags)
		} else if symbolp(x) {
			return xaAirRtScanQvalLoop(
				rem,
				func() any { if alEqual(stringDowncase(alStr(x)), "t") { return flags }; return (flags | 128) }(),
			)
		} else if mapp(x) {
			return xaAirRtScanQvalLoop(xaAirRtQvalPushMap(mapKeys(x), x, slot, rem), (flags | 4))
		} else if vecp(x) {
			n := alLen(x)
			staged := alOr((n == 0), func() any { return xaInitQvecStagedP(slot, n) })
			slot1 := func() any {
				if (n == 0) {
					return slot
				} else if alTruthy(staged) {
					return alWrap((slot + n))
				} else {
					return alWrap((slot + 1))
				}
			}()
			f1 := (flags | func() any { if alTruthy(staged) { return 64 }; return 72 }())
			return xaAirRtScanQvalLoop(xaAirRtQvalPushVec(x, alWrap((n - 1)), slot1, rem), f1)
		} else if pairp(x) {
			hd := alHead(x)
			if (symbolp(hd) && alEqual(alStr(hd), "__xa_map_lit")) {
				return xaAirRtScanQvalLoop(alCons(alCons(slot, alTail(x)), rem), (flags | 4))
			} else if (symbolp(hd) && alEqual(alStr(hd), "__xa_vec_lit")) {
				elems := alTail(x)
				if (!alTruthy(xaAirProperListP(elems))) {
					panic("Malformed vector literal: improper argument list")
				} else {
					n := xaListLen(elems)
					staged := alOr((n == 0), func() any { return xaInitQvecStagedP(slot, n) })
					slot1 := func() any {
						if (n == 0) {
							return slot
						} else if alTruthy(staged) {
							return alWrap((slot + n))
						} else {
							return alWrap((slot + 1))
						}
					}()
					f1 := (flags | func() any { if alTruthy(staged) { return 64 }; return 72 }())
					return xaAirRtScanQvalLoop(xaAirRtQvalPushElems(elems, slot1, rem), f1)
				}
			} else {
				s1 := alWrap((slot + 1))
				return xaAirRtScanQvalLoop(
					xaAirRtQvalPushList(alTail(x), s1, alCons(alCons(s1, alHead(x)), rem)),
					(flags | 16),
				)
			}
		} else {
			return xaAirRtScanQvalLoop(rem, flags)
		}
	}
}

// Convert a quote-requirement bitmask `flags` into exact runtime initializer roots onto `acc`.
// Bit 1 records any float in quotes/data (`rt_f64_box` on both x86-64 and AArch64, or `rt_b_f64` when `f64-p` is
// explicitly requested); bit 32 records a static IEEE-754 float datum (`inf`/`nan`/hex); bit 64 records any vector literal.
func xaAirRtQflagsToRoots(flags any, f64P any, acc any) any {
	a00 := func() any { if (!((flags & 32) == 0)) { return alCons("rt_f64_box", acc) }; return acc }()
	a0 := func() any { if (!((flags & 1) == 0)) { return alCons(func() any { if alTruthy(f64P) { return "rt_b_f64" }; return "rt_f64_box" }(), a00) }; return a00 }()
	a1 := func() any { if (!((flags & 2) == 0)) { return alCons("rt_cstr_to_num", a0) }; return a0 }()
	a2 := func() any { if (!((flags & 4) == 0)) { return alCons("rt_b_map_from_pairs", a1) }; return a1 }()
	a3 := func() any { if (!((flags & 8) == 0)) { return alCons("rt_w2p_alloc_vec_nil", a2) }; return a2 }()
	a4 := func() any { if (!((flags & 64) == 0)) { return alCons("rt_b_vec", a3) }; return a3 }()
	a5 := func() any { if (!((flags & 128) == 0)) { return alCons("rt_intern_buf", a4) }; return a4 }()
	if (!((flags & 16) == 0)) {
		return alCons("rt_b_cons", a5)
	} else {
		return a5
	}
}

// Accumulate quote-requirement bitmask across `(qid . datum)` entries `quos`.
// local
func xaAirRtScanQuosFlags(quos any, flags any) any {
	if (quos == nil) {
		return flags
	} else {
		return xaAirRtScanQuosFlags(
			alTail(quos),
			xaAirRtScanQvalLoop([]any{alCons(0, alTail(alHead(quos)))}, flags),
		)
	}
}

// Scan `(qid . datum)` quote entries `quos` and prepend only the runtime initializer helpers they actually need.
func xaAirRtScanQuosRoots(quos any, f64P any, acc any) any {
	if (quos == nil) {
		return acc
	} else {
		return xaAirRtQflagsToRoots(xaAirRtScanQuosFlags(quos, 0), f64P, acc)
	}
}

// Accumulate quote-requirement bitmask across AIR module `(data name kind payload)` entries `ds`.
// local
func xaAirRtScanModDataFlags(ds any, flags any) any {
	if (ds == nil) {
		return flags
	} else {
		d := alHead(ds)
		kd := nth(1, d)
		pl := nth(2, d)
		if alEqual(kd, "bigint") {
			return xaAirRtScanModDataFlags(alTail(ds), (flags | 2))
		} else if alEqual(kd, "symbol") {
			return xaAirRtScanModDataFlags(
				alTail(ds),
				func() any { if alEqual(stringDowncase(alStr(pl)), "t") { return flags }; return (flags | 128) }(),
			)
		} else if alEqual(kd, "f64") {
			s := func() any { if f64p(pl) { return alStr(pl) }; return alStr(pl) }()
			return xaAirRtScanModDataFlags(
				alTail(ds),
				func() any { if alTruthy(xaAirRtF64StaticStrP(s)) { return (flags | 32) }; return (flags | 1) }(),
			)
		} else if alEqual(kd, "map") {
			return xaAirRtScanModDataFlags(alTail(ds), xaAirRtScanQvalLoop([]any{alCons(0, pl)}, (flags | 4)))
		} else if alEqual(kd, "pair") {
			return xaAirRtScanModDataFlags(alTail(ds), xaAirRtScanQvalLoop([]any{alCons(0, pl)}, (flags | 16)))
		} else if alEqual(kd, "vec") {
			return xaAirRtScanModDataFlags(alTail(ds), xaAirRtScanQvalLoop([]any{alCons(0, pl)}, (flags | 64)))
		} else {
			return xaAirRtScanModDataFlags(alTail(ds), flags)
		}
	}
}

// Scan AIR module data `ds` and prepend only the runtime initializer helpers required by bigint/f64/quote entries.
func xaAirRtScanModDataRoots(ds any, f64P any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		return xaAirRtQflagsToRoots(xaAirRtScanModDataFlags(ds, 0), f64P, acc)
	}
}

// True when any operand in `ops` is a non-static `imm-f` literal that x86-64 codegen lowers via `rt_b_f64`.
// local
func xaAirRtOpsHasImmfP(ops any) any {
	if (ops == nil) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(ops)
		return (alEq(xaAirVOpTag(op), alSym("imm-f")) &&
			(!alTruthy(xaAirRtF64StaticStrP(alStr(xaAirVOpArg1(op))))))
	}()) {
		return true
	} else {
		return xaAirRtOpsHasImmfP(alTail(ops))
	}
}

// True when any instruction in block `insts[i..n)` holds a non-static `imm-f` operand.
// local
func xaAirRtInstsHasImmfP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirRtOpsHasImmfP(xaAirInstArgs(xaAirVInstAt(insts, i)))) {
		return true
	} else {
		return xaAirRtInstsHasImmfP(insts, alWrap((i + 1)), n)
	}
}

// True when any block in `blks[i..n)` holds a non-static `imm-f` operand.
// local
func xaAirRtBlksHasImmfP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		return alOr(
			xaAirRtInstsHasImmfP(insts, 0, xaAirVNinsts(insts)),
			func() any {
				return alAnd((!(tm == nil)), func() any { return xaAirRtOpsHasImmfP(xaAirTermArgs(tm)) })
			},
		)
	}()) {
		return true
	} else {
		return xaAirRtBlksHasImmfP(blks, alWrap((i + 1)), n)
	}
}

// True when any AIR function in `fns` references a non-static inline `imm-f` operand (needing `rt_b_f64` on x86-64).
func xaAirRtScanFnsImmfP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(func() any {
		blks := xaAirFnBlocks(alHead(fns))
		return xaAirRtBlksHasImmfP(blks, 0, xaAirVNblks(blks))
	}()) {
		return true
	} else {
		return xaAirRtScanFnsImmfP(alTail(fns))
	}
}

// Maps each (entry ...) alias label back to its canonical defining routine name.
func xaAirRtShakeCollectEntryNames(names any, canon any, aliasM any) any {
	if (names == nil) {
		return aliasM
	} else {
		return xaAirRtShakeCollectEntryNames(
			alTail(names),
			canon,
			xaSbPut(alStr(alHead(names)), canon, aliasM),
		)
	}
}

// Extracts (entry ...) aliases from a routine's attribute list into the canonical-name alias map.
func xaAirRtShakeRegAttrAliases(attrs any, canon any, aliasM any) any {
	if (attrs == nil) {
		return aliasM
	} else {
		it := alHead(attrs)
		if (pairp(it) && alEqual(alStr(alHead(it)), "entry")) {
			return xaAirRtShakeRegAttrAliases(
				alTail(attrs),
				canon,
				xaAirRtShakeCollectEntryNames(alTail(it), canon, aliasM),
			)
		} else {
			return xaAirRtShakeRegAttrAliases(alTail(attrs), canon, aliasM)
		}
	}
}

// Builds function-lookup, alias-to-canonical, and always-kept rt_err_* maps for lowered runtime tree shaking.
func xaAirRtShakeBuildRtMaps(fns any, fnM any, aliasM any, alwaysAcc any) any {
	if (fns == nil) {
		return []any{fnM, aliasM, alwaysAcc}
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		fnM1 := xaSbPut(nm, fn, fnM)
		aliasM1 := xaAirRtShakeRegAttrAliases(xaAirFnAttrs(fn), nm, xaSbPut(nm, nm, aliasM))
		alw1 := func() any { if ((alLen(nm) >= 7) && alEqual(alSub(nm, 0, 7), "rt_err_")) { return alCons(nm, alwaysAcc) }; return alwaysAcc }()
		return xaAirRtShakeBuildRtMaps(alTail(fns), fnM1, aliasM1, alw1)
	}
}

// Computes transitive reachability over lowered AIR runtime functions from the root worklist.
func xaAirRtShakeWorklist(wl any, visited any, aliasM any, fnM any) any {
	if (wl == nil) {
		return visited
	} else {
		sym := alHead(wl)
		rest := alTail(wl)
		ch := func() any { if stringp(sym) { return xaSbGet(sym, aliasM) }; return nil }()
		if (ch == nil) {
			return xaAirRtShakeWorklist(rest, visited, aliasM, fnM)
		} else {
			cname := alTail(ch)
			if (!(xaSbGet(cname, visited) == nil)) {
				return xaAirRtShakeWorklist(rest, visited, aliasM, fnM)
			} else {
				visited1 := xaSbPut(cname, true, visited)
				fh := xaSbGet(cname, fnM)
				blks := func() any { if (fh == nil) { return nil }; return xaAirFnBlocks(alTail(fh)) }()
				refs := func() any { if (blks == nil) { return nil }; return xaAirRtShakeScanBlks(blks, 0, xaAirVNblks(blks), nil) }()
				return xaAirRtShakeWorklist(xaRevPrepend(refs, rest), visited1, aliasM, fnM)
			}
		}
	}
}

// Filters a runtime function list down to routines reached by the tree-shaker.
func xaAirRtShakeFilterFns(fns any, visited any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		return xaAirRtShakeFilterFns(
			alTail(fns),
			visited,
			func() any { if (xaSbGet(xaAirFnName(fn), visited) == nil) { return acc }; return alCons(fn, acc) }(),
		)
	}
}

// Tree-shakes an already-lowered AIR runtime module against user-module references, core GC/error roots, and extra roots.
func xaAirRtShakeMod(userMod any, rtMod any, extraRoots any) any {
	rtFns := xaAirModFuncs(rtMod)
	maps := xaAirRtShakeBuildRtMaps(rtFns, map[any]any{}, map[any]any{}, nil)
	fnM := nth(0, maps)
	aliasM := nth(1, maps)
	errRoots := nth(2, maps)
	coreRoots := xaAirRtShakeCoreRoots()
	uRefs := func() any { if (userMod == nil) { return nil }; return xaAirRtShakeScanModFns(xaAirModFuncs(userMod), nil) }()
	wl0 := xaRevPrepend(errRoots, xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs)))
	visited := xaAirRtShakeWorklist(wl0, map[any]any{}, aliasM, fnM)
	keptFns := xaAirRtShakeFilterFns(rtFns, visited, nil)
	return xaAirMkMod(xaAirModName(rtMod), xaAirModData(rtMod), keptFns, xaAirModAttrs(rtMod))
}

// Pushes a list of raw Alien-S v2 AST subforms onto the pre-lowering reachability scan stack.
func xaAirRtRawPushList(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaAirRtRawPushList(alTail(xs), alCons(alHead(xs), stk))
	}
}

// Enqueues only initializer expressions from let/let* bindings during raw AST dependency scanning.
func xaAirRtRawPushLetInits(bs any, stk any) any {
	if (bs == nil) {
		return stk
	} else {
		b := alHead(bs)
		if (pairp(b) && (xaListLen(b) >= 3)) {
			return xaAirRtRawPushLetInits(alTail(bs), alCons(nth(2, b), stk))
		} else {
			return xaAirRtRawPushLetInits(alTail(bs), stk)
		}
	}
}

// Include calls introduced after Alien-S lowering in the raw runtime and template reachability graphs.
// local
func xaAirRtRawFpxRefs(hd any, target any, acc any) any {
	refs := func() any {
		if alEqual(hd, "fma") {
			return []any{"rt_fma_soft_f64"}
		} else if alEqual(hd, "f32-fma") {
			return []any{"rt_fma_soft_f32"}
		} else if alEqual(hd, "fmsub") {
			return []any{"rt_fmsub_soft_f64"}
		} else if alEqual(hd, "f32-fmsub") {
			return []any{"rt_fmsub_soft_f32"}
		} else if alEqual(hd, "f16-widen") {
			return []any{"rt_f16_to_f32"}
		} else if alEqual(hd, "f16-narrow") {
			return []any{"rt_f32_to_f16"}
		} else if alEqual(hd, "ffloor") {
			return []any{"rt_soft_f64_floor"}
		} else if alEqual(hd, "fceil") {
			return []any{"rt_soft_f64_ceil"}
		} else if alEqual(hd, "ftrunc") {
			return []any{"rt_soft_f64_trunc"}
		} else if alEqual(hd, "vfma") {
			return []any{"rt_fma_soft_v2f64", "rt_fma_soft_v4f32"}
		} else {
			return nil
		}
	}()
	chain := func() any { if alTruthy(refs) { return xaAirRtTargetChain(target) }; return nil }()
	if (alTruthy(xaAirRtInListP("x86-64", chain)) || alTruthy(xaAirRtInListP("wasm32", chain))) {
		return xaRevPrepend(refs, acc)
	} else {
		return acc
	}
}

// Scans an unlowered Alien-S v2 routine body for callee, data, closure, div-zero, and trap dependencies.
func xaAirRtRawScanBody(stk any, target any, bcloTbl any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		form := alHead(stk)
		rem := alTail(stk)
		if stringp(form) {
			if ((alLen(form) >= 7) && alEqual(alSub(form, 0, 7), "rt_clo_")) {
				h := xaSbGet(form, bcloTbl)
				return xaAirRtRawScanBody(
					rem,
					target,
					bcloTbl,
					func() any { if (h == nil) { return alCons(form, acc) }; return alCons(alHead(alTail(h)), alCons(form, acc)) }(),
				)
			} else {
				return xaAirRtRawScanBody(rem, target, bcloTbl, acc)
			}
		} else if f64p(form) {
			return xaAirRtRawScanBody(rem, target, bcloTbl, acc)
		} else if (!pairp(form)) {
			return xaAirRtRawScanBody(rem, target, bcloTbl, acc)
		} else if (!alTruthy(xaAirProperListP(form))) {
			return xaAirRtRawScanBody(alCons(alHead(form), alCons(alTail(form), rem)), target, bcloTbl, acc)
		} else {
			hd := xaAirRtKwStr(alHead(form))
			acc_2 := xaAirRtRawFpxRefs(hd, target, acc)
			if alEqual(hd, "impl") {
				branch := xaAirRtPickImpl(alTail(form), target)
				return xaAirRtRawScanBody(
					func() any { if (branch == nil) { return rem }; return xaAirRtRawPushList(branch, rem) }(),
					target,
					bcloTbl,
					acc_2,
				)
			} else if (alEqual(hd, "let") || alEqual(hd, "let*")) {
				stk1 := xaAirRtRawPushList(alTail(alTail(form)), rem)
				stk2 := xaAirRtRawPushLetInits(nth(1, form), stk1)
				return xaAirRtRawScanBody(stk2, target, bcloTbl, acc_2)
			} else if alEqual(hd, "let-mv") {
				stk1 := xaAirRtRawPushList(alTail(alTail(alTail(form))), rem)
				stk2 := alCons(nth(2, form), stk1)
				return xaAirRtRawScanBody(stk2, target, bcloTbl, acc_2)
			} else if (alEqual(hd, "call") ||
				alEqual(hd, "call-void") ||
				alEqual(hd, "call-rt") ||
				alEqual(hd, "tailcall")) {
				nm := xaAirRtLblStr(nth(1, form))
				stk1 := xaAirRtRawPushList(alTail(alTail(form)), rem)
				return xaAirRtRawScanBody(
					stk1,
					target,
					bcloTbl,
					func() any { if stringp(nm) { return alCons(nm, acc_2) }; return acc_2 }(),
				)
			} else if (alEqual(hd, "call-ext") ||
				alEqual(hd, "call-ext-raw") ||
				alEqual(hd, "call-ext-void") ||
				alEqual(hd, "call-ext-raw-void")) {
				return xaAirRtRawScanBody(
					xaAirRtRawPushList(alTail(alTail(alTail(form))), rem),
					target,
					bcloTbl,
					acc_2,
				)
			} else if (alEqual(hd, "call-ext-ty") || alEqual(hd, "call-ext-raw-ty")) {
				return xaAirRtRawScanBody(
					xaAirRtRawPushList(alTail(alTail(alTail(alTail(form)))), rem),
					target,
					bcloTbl,
					acc_2,
				)
			} else if (alEqual(hd, "sys") || alEqual(hd, "sys-void")) {
				stk1 := xaAirRtRawPushList(alTail(alTail(form)), rem)
				if alTruthy(xaAirRtTargetPalSysP(target)) {
					return xaAirRtRawScanBody(
						stk1,
						target,
						bcloTbl,
						alCons(xaAirRtSysPalName(xaAirRtLblStr(nth(1, form))), acc_2),
					)
				} else {
					return xaAirRtRawScanBody(stk1, target, bcloTbl, acc_2)
				}
			} else if (alEqual(hd, "sym-addr") || alEqual(hd, "data") || alEqual(hd, "sym")) {
				nm := xaAirRtLblStr(nth(1, form))
				return xaAirRtRawScanBody(
					rem,
					target,
					bcloTbl,
					func() any { if stringp(nm) { return alCons(nm, acc_2) }; return acc_2 }(),
				)
			} else if (alEqual(hd, "call-clo") || alEqual(hd, "tailcall-clo")) {
				return xaAirRtRawScanBody(
					xaAirRtRawPushList(alTail(form), rem),
					target,
					bcloTbl,
					alCons("rt_call_clo", acc_2),
				)
			} else if (alEqual(hd, "sdiv") || alEqual(hd, "udiv") || alEqual(hd, "srem") || alEqual(hd, "urem")) {
				return xaAirRtRawScanBody(
					xaAirRtRawPushList(alTail(form), rem),
					target,
					bcloTbl,
					alCons("rt_div_zero", acc_2),
				)
			} else if (alEqual(hd, "xa-s-byte-at") ||
				alEqual(hd, "xa-s-load-u64") ||
				alEqual(hd, "xa-s-byte-put") ||
				alEqual(hd, "xa-s-mmio-load") ||
				alEqual(hd, "xa-s-mmio-put") ||
				alEqual(hd, "xa-s-atomic-load") ||
				alEqual(hd, "xa-s-atomic-store") ||
				alEqual(hd, "xa-s-atomic-cas") ||
				alEqual(hd, "xa-s-atomic-xadd")) {
				return xaAirRtRawScanBody(
					xaAirRtRawPushList(alTail(alTail(form)), rem),
					target,
					bcloTbl,
					alCons("rt_prim_oob", acc_2),
				)
			} else if (alEqual(hd, "xa-s-load-w") || alEqual(hd, "xa-s-put-w")) {
				mode := xaAirRtKwStr(nth(3, form))
				w := nth(1, form)
				argsRem := alTail(alTail(alTail(alTail(form))))
				return xaAirRtRawScanBody(
					xaAirRtRawPushList(argsRem, rem),
					target,
					bcloTbl,
					func() any { if (alEqual(mode, "none") && (alEqual(hd, "xa-s-load-w") || (w == 8))) { return acc_2 }; return alCons("rt_prim_oob", acc_2) }(),
				)
			} else if (alEqual(hd, "xa-s-call-leaf") || alEqual(hd, "xa-s-call-leaf-sync")) {
				nm := xaAirRtLblStr(nth(1, form))
				return xaAirRtRawScanBody(
					xaAirRtRawPushList(alTail(alTail(form)), rem),
					target,
					bcloTbl,
					func() any { if stringp(nm) { return alCons(nm, acc_2) }; return acc_2 }(),
				)
			} else if alEqual(hd, "f") {
				return xaAirRtRawScanBody(rem, target, bcloTbl, acc_2)
			} else if alEqual(hd, "trap") {
				kind := xaAirRtKwStr(nth(1, form))
				return xaAirRtRawScanBody(
					rem,
					target,
					bcloTbl,
					alCons(func() any { if alEqual(kind, "user") { return "rt_b_error" }; return xaAirRtTrapLabel(kind) }(), acc_2),
				)
			} else {
				return xaAirRtRawScanBody(xaAirRtRawPushList(alTail(form), rem), target, bcloTbl, acc_2)
			}
		}
	}
}

// Indexes raw merged runtime routines into body, alias, signature, error-root, and label maps in one pass.
func xaAirRtRawBuildMapsAndLbls(forms any, bodyM any, aliasM any, sigs any, errAcc any, lblM any) any {
	if (forms == nil) {
		return []any{bodyM, aliasM, sigs, errAcc, lblM}
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			hdr := xaAirRtParseRoutineHdr(f)
			nm := nth(0, hdr)
			params := nth(1, hdr)
			rets := nth(2, hdr)
			attrs := nth(3, hdr)
			body := nth(4, hdr)
			arity := func() any { if alTruthy(xaAirRtVariadicRtP(nm)) { return -1 }; return xaListLen(params) }()
			bodyM1 := xaSbPut(nm, body, bodyM)
			aliasM1 := xaAirRtShakeRegAttrAliases(attrs, nm, xaSbPut(nm, nm, aliasM))
			sigs1 := xaSbPut(nm, rets, sigs)
			err1 := func() any { if ((alLen(nm) >= 7) && alEqual(alSub(nm, 0, 7), "rt_err_")) { return alCons(nm, errAcc) }; return errAcc }()
			lblM1 := xaAirRtRegEntryAliases(attrs, arity, xaSbPut(nm, []any{nm, nil, arity}, lblM))
			return xaAirRtRawBuildMapsAndLbls(alTail(forms), bodyM1, aliasM1, sigs1, err1, lblM1)
		} else {
			return xaAirRtRawBuildMapsAndLbls(alTail(forms), bodyM, aliasM, sigs, errAcc, lblM)
		}
	}
}

// Convenience wrapper returning the body, alias, signature, and error-root maps for raw pre-lowering shaking.
func xaAirRtRawBuildMaps(forms any, bodyM any, aliasM any, sigs any, errAcc any) any {
	r := xaAirRtRawBuildMapsAndLbls(forms, bodyM, aliasM, sigs, errAcc, map[any]any{})
	return []any{nth(0, r), nth(1, r), nth(2, r), nth(3, r)}
}

// Computes transitive reachability directly on raw Alien-S v2 routine bodies before lowering.
func xaAirRtRawWorklist(wl any, visited any, aliasM any, bodyM any, target any, bcloTbl any) any {
	if (wl == nil) {
		return visited
	} else {
		sym := alHead(wl)
		rest := alTail(wl)
		ch := func() any { if stringp(sym) { return xaSbGet(sym, aliasM) }; return nil }()
		if (ch == nil) {
			return xaAirRtRawWorklist(rest, visited, aliasM, bodyM, target, bcloTbl)
		} else {
			cname := alTail(ch)
			if (!(xaSbGet(cname, visited) == nil)) {
				return xaAirRtRawWorklist(rest, visited, aliasM, bodyM, target, bcloTbl)
			} else {
				visited1 := xaSbPut(cname, true, visited)
				bh := xaSbGet(cname, bodyM)
				refs := func() any { if (bh == nil) { return nil }; return xaAirRtRawScanBody(alTail(bh), target, bcloTbl, nil) }()
				return xaAirRtRawWorklist(xaRevPrepend(refs, rest), visited1, aliasM, bodyM, target, bcloTbl)
			}
		}
	}
}

// Keeps all static data forms and only the reachable raw routine forms selected by pre-lowering tree shaking.
func xaAirRtRawFilterForms(forms any, visited any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			nm := xaAirRtRoutineName(f)
			return xaAirRtRawFilterForms(
				alTail(forms),
				visited,
				func() any { if (xaSbGet(nm, visited) == nil) { return acc }; return alCons(f, acc) }(),
			)
		} else {
			return xaAirRtRawFilterForms(alTail(forms), visited, alCons(f, acc))
		}
	}
}

// Reports whether target lowers runtime impl arms through the static zero-libc chain (legacy static ELF builds).
func xaAirRtStaticTargetP(target any) any {
	return (!(xaAirRtInListP("static", xaAirRtTargetChain(target)) == nil))
}

// Maps every label declared by a PAL data form list to t.
func xaAirRtPalDataLabelSet(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaAirRtPalDataLabelSet(alTail(ds), xaSbPut(nth(1, alHead(ds)), true, m))
	}
}

// Returns true when a PAL data label is an FFI diagnostic string (`rt_d_ffi_*`) or FFI table (`rt_d_pow10_16`).
func xaAirRtPalFfiStrP(nm any) any {
	return (((alLen(nm) >= 9) && alEqual(alSub(nm, 0, 9), "rt_d_ffi_")) || alEqual(nm, "rt_d_pow10_16"))
}

// Maps PAL data labels that static x86-64 ELFs drop unconditionally (excluding `rt_d_ffi_*`, gated by `rt_ffi_trap_msg`).
func xaAirRtPalNonffiLabelSet(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		nm := nth(1, alHead(ds))
		return xaAirRtPalNonffiLabelSet(
			alTail(ds),
			func() any { if alTruthy(xaAirRtPalFfiStrP(nm)) { return m }; return xaSbPut(nm, true, m) }(),
		)
	}
}

// Drops PAL-only data forms (--lib lifecycle, thread state, Darwin futex table, and unused FFI strings) on static
// targets; retains `rt_d_ffi_*` error strings when `keep-ffi` is non-nil (static binary uses `ffi-*`/`sys-fd-*-ptr`).
func xaAirRtDropPalData(forms any, palM any, keepFfi any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		return xaAirRtDropPalData(
			alTail(forms),
			palM,
			keepFfi,
			func() any {
				if (pairp(f) &&
					alEqual(xaAirRtKwStr(alHead(f)), "data") &&
					pairp(alTail(f)) &&
					stringp(nth(1, f)) &&
					alTruthy(xaSbHasP(nth(1, f), palM)) &&
					(!(alTruthy(keepFfi) && alTruthy(xaAirRtPalFfiStrP(nth(1, f)))))) {
					return acc
				} else {
					return alCons(f, acc)
				}
			}(),
		)
	}
}

// Returns the minimal GC, allocation, symbol and core trap routines every shaken raw runtime keeps.
// Non-core helpers (`rt_b_error`, `rt_arena_*`, `rt_b_string_to_symbol`, `rt_alloc_clo`, `rt_div_zero`,
// `rt_err_arity_clo`, and dead 1-gen GC helpers) stay reachable only when actually referenced.
func xaAirRtShakeCoreRoots() any {
	return []any{
		"rt_alloc",
		"rt_alloc_slow",
		"rt_rem_slot",
		"rt_gc_run",
		"rt_gc_grow_for",
		"rt_intern_buf",
		"rt_str_alloc",
		"rt_sb_stack_err",
		"rt_prim_oob",
		"rt_fatal_str",
		"rt_restore_heap_regs",
		"rt_err_notfn",
		"rt_err_arity",
		"rt_err_type",
		"rt_err_i64_val",
		"rt_err_catch_depth",
	}
}

// Minimal core roots for compact shaken builds: GC, allocation, and symbol interning stay live only when reached.
func xaAirRtCompactCoreRoots() any {
	return []any{
		"rt_restore_heap_regs",
		"rt_err_notfn",
		"rt_err_arity",
		"rt_err_type",
		"rt_sb_stack_err",
		"rt_prim_oob",
	}
}

// Compact core roots for non-JIT `--lib` objects: minimal core trap set.
func xaAirRtCompactLibCoreRoots() any {
	return xaAirRtCompactCoreRoots()
}

// Transitive runtime dependencies of hand-assembled native trampolines for exact reachability worklists.
func xaAirRtTrampDeps(key any, rest any) any {
	if alEqual(key, "rt_gc_entry") {
		return alCons("rt_gc_run", rest)
	} else if alEqual(key, "rt_b_xa_try") {
		return alCons("rt_intern_buf", alCons("rt_b_vec", alCons("rt_arena_unwind_to", alCons("rt_err_catch_depth", alCons("rt_fatal_str", alCons("rt_call_clo", rest))))))
	} else if (alEqual(key, "rt_unwind_return") || alEqual(key, "rt_bad_ret")) {
		return alCons("rt_err_catch_depth", alCons("rt_arena_unwind_to", alCons("rt_fatal_str", rest)))
	} else if alEqual(key, "rt_catch_barrier") {
		return alCons("rt_err_catch_depth", alCons("rt_arena_unwind_to", alCons("rt_fatal_str", rest)))
	} else if (alEqual(key, "rt_tail_guard") || alEqual(key, "rt_tail_guard_chk")) {
		return alCons("rt_err_i64_val", alCons("rt_err_type", rest))
	} else if alEqual(key, "rt_call_clo") {
		return alCons("rt_err_notfn", alCons("rt_err_arity_clo", alCons("rt_err_arity", rest)))
	} else if alEqual(key, "rt_call_clo_vec") {
		return alCons("rt_err_notfn", alCons("rt_err_type", alCons("rt_err_not_vec", alCons("rt_err_arity_clo", alCons("rt_prim_oob", alCons("rt_sb_stack_err", rest))))))
	} else if alEqual(key, "rt_jit_invoke_tramp") {
		return alCons("rt_err_arity", rest)
	} else {
		return rest
	}
}

// A stock static ELF without a JIT host cannot populate the JIT chain. Bind the same ABI names
// to the small diagnostic and no-op alternatives without retaining their unreachable JIT bodies.
func xaAirRtStandaloneJitAlts() any {
	return []any{
		alCons("rt_b_xa_jit_call", "rt_aot_jit_call"),
		alCons("rt_w2s_jit_cli_exec", "rt_aot_jit_cli_exec"),
		alCons("rt_w2s_unwind_try_jit", "rt_aot_jit_unwind"),
	}
}

// Unconditional non-JIT sandbox-mode-2 aliases: in any non-JIT binary TC[320] can never enter sandbox mode 1 or 2,
// so sandbox-only fuel charges, cap checks, JIT-eval memo cleanup and `*_sb` slow paths are provably unreachable.
func xaAirRtNonjitSbAlts() any {
	return []any{
		alCons("rt_w2s_jev_memo_end", "rt_aot_jit_unwind"),
		alCons("rt_w1d_sb_charge", "rt_aot_jit_unwind"),
		alCons("rt_w1n_sb_charge", "rt_aot_jit_unwind"),
		alCons("rt_sb_charge", "rt_aot_jit_unwind"),
		alCons("rt_w1d_sb_fuel_chk", "rt_aot_jit_unwind"),
		alCons("rt_w1s_chk_cap", "rt_aot_jit_unwind"),
		alCons("rt_w1d_key_cmp_charge", "rt_aot_jit_unwind"),
		alCons("rt_w1d_hnode_eq_sb", "rt_err_type"),
		alCons("rt_w1d_hnode_no_nan_sb", "rt_err_type"),
		alCons("rt_w1d_string_join_sb", "rt_err_type"),
		alCons("rt_w1d_substring_sb", "rt_err_type"),
		alCons("rt_w1d_str_append2_sb", "rt_err_type"),
		alCons("rt_w1d_nth_sb", "rt_err_type"),
		alCons("rt_w1d_length_sb", "rt_err_type"),
		alCons("rt_w1d_hash_bytes_sb", "rt_err_type"),
		alCons("rt_w2p_sb_sym_cap", "rt_err_type"),
		alCons("rt_w1s_fatal_sb_mem", "rt_err_type"),
		alCons("rt_w1n_fatal_sb_mem", "rt_err_type"),
		alCons("rt_sandbox_mem_err", "rt_err_type"),
		alCons("rt_sandbox_fuel_err", "rt_err_type"),
	}
}

// Compact no-par alternatives for `--lib` objects that never spawn actors, nodes, futures or work-steal pool jobs.
func xaAirRtCompactNoparAlts() any {
	return []any{
		alCons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
		alCons("rt_lib_stop_threads", "rt_lib_stop_threads_nopar"),
		alCons("rt_lib_actor_detach", "rt_lib_actor_detach_nopar"),
	}
}

// Closed-world static-ELF aliases for programs with no reachable floats (`!flt-p`), bound to exclusive static-only
// 3-6 B targets (`rt_lib_stop_threads_nopar` returning 0, `rt_lib_abi_version` returning 1) for AArch64 stub safety.
// local
func xaAirRtNoFltElfAlts() any {
	return []any{
		alCons("rt_w1d_has_nan", "rt_lib_stop_threads_nopar"),
		alCons("rt_w1d_eq_self_kind", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64_to_str", "rt_lib_stop_threads_nopar"),
		alCons("rt_f64_to_str_raw", "rt_lib_stop_threads_nopar"),
		alCons("rt_ryu_format", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64_add", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64_sub", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64_mul", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64_div", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64_to_int", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64", "rt_lib_stop_threads_nopar"),
		alCons("rt_b_f64_i64", "rt_lib_stop_threads_nopar"),
		alCons("rt_f64_from_i64_u", "rt_lib_stop_threads_nopar"),
		alCons("rt_f64_parse_str", "rt_lib_stop_threads_nopar"),
		alCons("rt_f64_box", "rt_lib_stop_threads_nopar"),
		alCons("rt_w1d_cmp_f64", "rt_lib_stop_threads_nopar"),
		alCons("rt_w1d_has_nan_eq", "rt_lib_abi_version"),
		alCons("rt_w1d_eq_self_fast", "rt_lib_abi_version"),
		alCons("rt_w1d_hnode_no_nan", "rt_lib_abi_version"),
	}
}

// Closed-world static-ELF aliases for programs with no reachable `future`/`force` (`!fut-p`).
// local
func xaAirRtNoFutElfAlts() any {
	return []any{
		alCons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"),
		alCons("rt_w1s_fut_weak_release_all", "rt_lib_actor_detach_nopar"),
		alCons("rt_w2p_fut_drain_dead", "rt_lib_actor_detach_nopar"),
		alCons("rt_w2p_fut_gc_pressure", "rt_lib_actor_detach_nopar"),
		alCons("rt_w2p_fut_release_blk", "rt_lib_actor_detach_nopar"),
		alCons("rt_w1s_fut_weak_unmap_tab", "rt_lib_actor_detach_nopar"),
		alCons("rt_pool_exec_future", "rt_lib_actor_detach_nopar"),
		alCons("rt_w1s_fut_weak_reg", "rt_lib_actor_detach_nopar"),
	}
}

// Closed-world static-ELF aliases for minimal programs with no arenas, vectors, or file writes.
// local
func xaAirRtCliMinElfAlts() any {
	return []any{
		alCons("rt_arena_unwind_to", "rt_pal_futex_table_destroy"),
		alCons("rt_arena_unwind_to_depth", "rt_pal_futex_table_destroy"),
		alCons("rt_w1s_sync_arenas", "rt_pal_futex_table_destroy"),
		alCons("rt_w1s_arena_grow", "rt_pal_futex_table_init"),
		alCons("rt_b_vec", "rt_pal_futex_table_init"),
		alCons("rt_w1s_file_str_storage", "rt_pal_futex_table_init"),
	}
}

// Closed-world static-ELF subtype and pool-kind aliases, each family bound to its own exclusive 3-6 B target.
// local
func xaAirRtSubElfAlts() any {
	return []any{
		alCons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"),
		alCons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"),
		alCons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"),
		alCons("rt_b_f32_vec_set", "rt_lib_release_msgs"),
		alCons("rt_b_f32_vec_ref", "rt_lib_release_msgs"),
		alCons("rt_b_f32_vec_len", "rt_lib_release_msgs"),
		alCons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"),
		alCons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"),
		alCons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"),
		alCons("rt_b_i32_vec_set", "rt_lib_wake_actors"),
		alCons("rt_b_i32_vec_ref", "rt_lib_wake_actors"),
		alCons("rt_b_i32_vec_len", "rt_lib_wake_actors"),
		alCons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"),
		alCons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"),
		alCons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"),
		alCons("rt_b_slice_ref", "rt_lib_reap_all"),
		alCons("rt_b_slice_to_string", "rt_lib_reap_all"),
		alCons("rt_b_slice_to_symbol", "rt_lib_reap_all"),
		alCons("rt_w1d_raws_at", "rt_lib_stop_pool"),
		alCons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"),
		alCons("rt_b_pvec_get", "rt_lib_thr_key_set"),
		alCons("rt_b_pvec_set", "rt_lib_thr_key_set"),
		alCons("rt_b_pvec_len", "rt_lib_thr_key_set"),
		alCons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"),
		alCons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"),
		alCons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"),
		alCons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"),
		alCons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach"),
	}
}

// Zero-stub standalone ELF aliases resolved directly to their alternative routine addresses on x86-64 (or via
// branch stubs on AArch64) when parallelism, compile-daemon hooks, `apply`, sandbox paths, or unused subtypes are absent.
func xaAirRtZeroStubAlts() any {
	return xaAppendFast(
		[]any{
			alCons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
			alCons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"),
			alCons("rt_apply_list", "rt_apply_list_zero"),
			alCons("rt_apply_list", "rt_apply_list_plain"),
			alCons("rt_fatal_str", "rt_fatal_str_plain"),
			alCons("rt_intern_buf", "rt_intern_t_only"),
			alCons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"),
			alCons("rt_freeze_const_globals", "rt_freeze_soft_init"),
			alCons("rt_freeze_const_globals", "rt_freeze_noop"),
			alCons("rt_print_profile", "rt_print_profile_empty"),
			alCons("rt_cli_emit_result", "rt_cli_emit_result_scalar"),
			alCons("rt_b_parse_lisp", "rt_cli_parse_zero_args"),
			alCons("rt_b_parse_lisp", "rt_cli_parse_zero_args_cstr"),
			alCons("rt_cli_args_list", "rt_cli_noop_id"),
			alCons("rt_b_reverse", "rt_cli_noop_id"),
			alCons("rt_w1s_str_from_cstr", "rt_cli_noop_id"),
			alCons("rt_cli_run_repl", "rt_err_arity"),
			alCons("rt_cli_file_arg", "rt_err_arity"),
			alCons("rt_cli_aln_file_arg", "rt_err_arity"),
			alCons("rt_cli_aln_manifest", "rt_err_arity"),
			alCons("rt_cstr_to_num", "rt_err_arity"),
			alCons("rt_b_string_to_number", "rt_err_arity"),
			alCons("rt_b_cons", "rt_err_arity"),
			alCons("rt_b_car", "rt_err_arity"),
			alCons("rt_b_cdr", "rt_err_arity"),
			alCons("rt_err_arity_clo", "rt_err_arity"),
		},
		xaAppendFast(
			xaAirRtNonjitSbAlts(),
			xaAppendFast(
				xaAirRtNoFltElfAlts(),
				xaAppendFast(xaAirRtNoFutElfAlts(), xaAppendFast(xaAirRtSubElfAlts(), xaAirRtCliMinElfAlts())),
			),
		),
	)
}

// True when any runtime symbol reference can invoke variadic `apply` (`rt_b_apply` / `rt_apply_tp`).
func xaAirRtRefsUseApplyP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alTruthy(func() any {
		nm := alHead(refs)
		return (stringp(nm) &&
			(alEqual(nm, "rt_b_apply") ||
				alEqual(nm, "rt_apply_tp") ||
				alEqual(nm, "rt_clo_apply") ||
				alEqual(nm, "rt_w1s_apply")))
	}()) {
		return true
	} else {
		return xaAirRtRefsUseApplyP(alTail(refs))
	}
}

// True when substring `pat` occurs anywhere in string `s`.
// local
func xaAirRtDietHasSubP(s any, pat any) any {
	return (stringFind(s, pat, 0) >= 0)
}

// Accumulate lower 8 capability bits (flt, fut, f64v, f32v, i64v, i32v, u8v, slice) for symbol `nm`.
// local
func xaAirRtDietRefBitsLo(nm any, bits any) any {
	b0 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "f64")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "f32")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "f16")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "ryu")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "parse_lisp")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "ffi_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "json")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "raws")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "adc_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "beam_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "rng_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "code_rows")) ||
			alEqual(nm, "rt_b_i64_vec_hash_sum") ||
			alEqual(nm, "rt_b_i64_vec_radix_part8")) {
			return (bits | 1)
		} else {
			return bits
		}
	}()
	b1 := func() any {
		if (alTruthy(stringEqAt(nm, 0, "rt_b_future")) ||
			alTruthy(stringEqAt(nm, 0, "rt_b_force")) ||
			alTruthy(stringEqAt(nm, 0, "rt_clo_future")) ||
			alTruthy(stringEqAt(nm, 0, "rt_clo_force")) ||
			alEqual(nm, "rt_acr_future") ||
			alEqual(nm, "rt_acr_force") ||
			alEqual(nm, "rt_pool_exec_future")) {
			return (b0 | 2)
		} else {
			return b0
		}
	}()
	b2 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "f64_vec")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "f64v")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "adc_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "beam_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "code_rows")) ||
			alEqual(nm, "rt_b_i64_vec_hash_sum") ||
			alEqual(nm, "rt_b_i64_vec_radix_part8")) {
			return (b1 | 4)
		} else {
			return b1
		}
	}()
	b3 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "f32_vec")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "f32v")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "beam_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "rng_"))) {
			return (b2 | 8)
		} else {
			return b2
		}
	}()
	b4 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "i64_vec")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "i64v")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "ecc_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "pq_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "pqmul")) ||
			alEqual(nm, "rt_b_i32_vec_hist")) {
			return (b3 | 16)
		} else {
			return b3
		}
	}()
	b5 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "i32_vec")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "i32v")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "beam_")) ||
			alEqual(nm, "rt_b_f64_vec_filter_sel")) {
			return (b4 | 32)
		} else {
			return b4
		}
	}()
	b6 := func() any {
		if (alTruthy(xaAirRtDietHasSubP(nm, "u8_vec")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "u8v")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "u8_copy")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "u8_fill")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "u8_set")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "beam_")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "code_rows")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "pread_u8")) ||
			alTruthy(xaAirRtDietHasSubP(nm, "mmap_read_u8")) ||
			alEqual(nm, "rt_b_f64_vec_mask_filter") ||
			alEqual(nm, "rt_b_i32_vec_mask_range") ||
			alEqual(nm, "rt_b_i64_vec_count_distinct_sel") ||
			alEqual(nm, "rt_b_i64_vec_hash_sum") ||
			alEqual(nm, "rt_b_sys_fd_read_bytes") ||
			alEqual(nm, "rt_ffi_read_bytes") ||
			alTruthy(stringEqAt(nm, 0, "rt_b_r5_")) ||
			alTruthy(stringEqAt(nm, 0, "rt_fbip_r5_"))) {
			return (b5 | 64)
		} else {
			return b5
		}
	}()
	if alTruthy(xaAirRtDietHasSubP(nm, "slice")) {
		return (b6 | 128)
	} else {
		return b6
	}
}

// True when `rtn` is the multiplexed R5 builtin entrypoint eligible for per-codec specialization.
// local
func xaAirR5spTargetP(rtn any) any {
	return (alEqual(rtn, "rt_b_u8_vec_png_unfilter_row") ||
		alEqual(rtn, "rt_fbip_u8_vec_png_unfilter_row"))
}

// Quick check whether any instruction or terminator in block `blk` calls the multiplexed R5 entrypoint.
// local
func xaAirR5spBlkHasP(insts any, i any, n any, tm any) any {
	if (i >= n) {
		top := xaAirTermOp(tm)
		targs := xaAirTermArgs(tm)
		return alAnd(
			alEqual(func() any { if stringp(top) { return top }; return alStr(top) }(), "tailcall.rt"),
			func() any {
				return alAnd(pairp(targs), func() any { return xaAirR5spTargetP(xaAirVCalleeName(targs)) })
			},
		)
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		args := xaAirInstArgs(ins)
		if (alEqual(func() any { if stringp(op) { return op }; return alStr(op) }(), "call.rt") &&
			pairp(args) &&
			alTruthy(xaAirR5spTargetP(xaAirVCalleeName(args)))) {
			return true
		} else {
			return xaAirR5spBlkHasP(insts, alWrap((i + 1)), n, tm)
		}
	}
}

// Quick check whether any block in `blocks` calls the multiplexed R5 entrypoint.
// local
func xaAirR5spBlksHasP(blocks any, i any, nb any) any {
	if (i >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, i)
		if alTruthy(xaAirR5spBlkHasP(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), xaAirBlkTerm(blk))) {
			return true
		} else {
			return xaAirR5spBlksHasP(blocks, alWrap((i + 1)), nb)
		}
	}
}

// Quick module-level check whether any function in `fns` calls the multiplexed R5 entrypoint.
// local
func xaAirR5spModHasP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(xaAirR5spBlksHasP(xaAirFnBlocks(alHead(fns)), 0, alLen(xaAirFnBlocks(alHead(fns))))) {
		return true
	} else {
		return xaAirR5spModHasP(alTail(fns))
	}
}

// Resolve an AIR-L i64 operand to a constant integer from `imm-i` or `ci64-m`, else nil.
// local
func xaAirR5spI64(opnd any, ci64M any) any {
	if (!pairp(opnd)) {
		return nil
	} else if alEq(alHead(opnd), alSym("imm-i")) {
		return alCons(true, nth(1, opnd))
	} else if alEq(alHead(opnd), alSym("var")) {
		return alGet(ci64M, nth(1, opnd))
	} else {
		return nil
	}
}

// Resolve an AIR-L val operand to a known constant fixnum `(t . K)` from `cfix-m`, else nil.
// local
func xaAirR5spCfix(opnd any, cfixM any) any {
	if (pairp(opnd) && alEq(alHead(opnd), alSym("var"))) {
		return alGet(cfixM, nth(1, opnd))
	} else {
		return nil
	}
}

// True when an AIR-L val operand is proven to be a fixnum in `0..6`.
// local
func xaAirR5spIn06P(opnd any, in06M any) any {
	return (pairp(opnd) && alEq(alHead(opnd), alSym("var")) && (!(alGet(in06M, nth(1, opnd)) == nil)))
}

// Propagate `ci64-m`, `cfix-m`, and `in06-m` across one block's instructions.
// local
func xaAirR5spScanInsts(insts any, i any, n any, ret06M any, ci64 any, cfix any, in06 any, chg any) any {
	if (i >= n) {
		return []any{ci64, cfix, in06, chg}
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		if ((dsts == nil) || (!(alTail(dsts) == nil))) {
			return xaAirR5spScanInsts(insts, alWrap((i + 1)), n, ret06M, ci64, cfix, in06, chg)
		} else {
			dn := alHead(alHead(dsts))
			op0 := xaAirInstOp(ins)
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			args := xaAirInstArgs(ins)
			r := func() any {
				if (alEqual(op, "h.const") && pairp(args)) {
					a0 := nth(0, args)
					if (pairp(a0) && alEq(alHead(a0), alSym("imm-i")) && alTruthy(xaAirLFixnumFits(nth(1, a0)))) {
						k := nth(1, a0)
						c2 := (alGet(cfix, dn) == nil)
						c3 := ((k >= 0) && (k <= 6) && (alGet(in06, dn) == nil))
						return []any{
							ci64,
							func() any { if alTruthy(c2) { return alPut(cfix, dn, alCons(true, k)) }; return cfix }(),
							func() any { if alTruthy(c3) { return alPut(in06, dn, true) }; return in06 }(),
							alOr(chg, func() any { return alOr(c2, func() any { return c3 }) }),
						}
					} else {
						return []any{ci64, cfix, in06, chg}
					}
				} else if (alEqual(op, "l.const") || alEqual(op, "l.mov")) {
					a0 := func() any { if pairp(args) { return nth(0, args) }; return nil }()
					iv := xaAirR5spI64(a0, ci64)
					fv := xaAirR5spCfix(a0, cfix)
					i06 := xaAirR5spIn06P(a0, in06)
					c1 := ((!(iv == nil)) && (alGet(ci64, dn) == nil))
					c2 := ((!(fv == nil)) && (alGet(cfix, dn) == nil))
					c3 := alAnd(i06, func() any { return (alGet(in06, dn) == nil) })
					return []any{
						func() any { if alTruthy(c1) { return alPut(ci64, dn, iv) }; return ci64 }(),
						func() any { if alTruthy(c2) { return alPut(cfix, dn, fv) }; return cfix }(),
						func() any { if alTruthy(c3) { return alPut(in06, dn, true) }; return in06 }(),
						alOr(
							chg,
							func() any {
								return alOr(c1, func() any { return alOr(c2, func() any { return c3 }) })
							},
						),
					}
				} else if (alEqual(op, "l.shl") && pairp(args) && pairp(alTail(args))) {
					av := xaAirR5spI64(nth(0, args), ci64)
					bv := xaAirR5spI64(nth(1, args), ci64)
					ok := ((!(av == nil)) &&
						(!(bv == nil)) &&
						(alTail(bv) == 3) &&
						(alTail(av) >= -1000000) &&
						(alTail(av) <= 1000000) &&
						(alGet(ci64, dn) == nil))
					return []any{
						func() any { if alTruthy(ok) { return alPut(ci64, dn, alCons(true, (alTail(av) * 8))) }; return ci64 }(),
						cfix,
						in06,
						alOr(chg, func() any { return ok }),
					}
				} else if (alEqual(op, "l.fix.word") && pairp(args)) {
					wv := xaAirR5spI64(nth(0, args), ci64)
					if ((!(wv == nil)) && alTruthy(xaAirLFixnumFits(alTail(wv))) && ((alTail(wv) & 7) == 0)) {
						k := alShr(alTail(wv), 3)
						c2 := (alGet(cfix, dn) == nil)
						c3 := ((k >= 0) && (k <= 6) && (alGet(in06, dn) == nil))
						return []any{
							ci64,
							func() any { if alTruthy(c2) { return alPut(cfix, dn, alCons(true, k)) }; return cfix }(),
							func() any { if alTruthy(c3) { return alPut(in06, dn, true) }; return in06 }(),
							alOr(chg, func() any { return alOr(c2, func() any { return c3 }) }),
						}
					} else {
						return []any{ci64, cfix, in06, chg}
					}
				} else if (alEqual(op, "select") && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
					a1 := nth(1, args)
					a2 := nth(2, args)
					f1 := xaAirR5spCfix(a1, cfix)
					f2 := xaAirR5spCfix(a2, cfix)
					c2 := ((!(f1 == nil)) && (!(f2 == nil)) && (alTail(f1) == alTail(f2)) && (alGet(cfix, dn) == nil))
					c3 := alAnd(
						xaAirR5spIn06P(a1, in06),
						func() any {
							return alAnd(xaAirR5spIn06P(a2, in06), func() any { return (alGet(in06, dn) == nil) })
						},
					)
					return []any{
						ci64,
						func() any { if alTruthy(c2) { return alPut(cfix, dn, f1) }; return cfix }(),
						func() any { if alTruthy(c3) { return alPut(in06, dn, true) }; return in06 }(),
						alOr(chg, func() any { return alOr(c2, func() any { return c3 }) }),
					}
				} else if (alEqual(op, "call") && pairp(args)) {
					cn := xaAirVCalleeName(args)
					c3 := ((!(alGet(ret06M, cn) == nil)) && (alGet(in06, dn) == nil))
					return []any{
						ci64,
						cfix,
						func() any { if alTruthy(c3) { return alPut(in06, dn, true) }; return in06 }(),
						alOr(chg, func() any { return c3 }),
					}
				} else {
					return []any{ci64, cfix, in06, chg}
				}
			}()
			return xaAirR5spScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				ret06M,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
			)
		}
	}
}

// Propagate `ci64-m`, `cfix-m`, and `in06-m` across all blocks in `blocks`.
// local
func xaAirR5spScanBlks(blocks any, i any, nb any, ret06M any, ci64 any, cfix any, in06 any, chg any) any {
	if (i >= nb) {
		return []any{ci64, cfix, in06, chg}
	} else {
		blk := alVecRef(blocks, i)
		insts := xaAirBlkInsts(blk)
		r := xaAirR5spScanInsts(insts, 0, alLen(insts), ret06M, ci64, cfix, in06, chg)
		return xaAirR5spScanBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			ret06M,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
		)
	}
}

// Record one `blk-ref`'s edge arguments into `edges-m` keyed by target block name.
// local
func xaAirR5spAddBref(bref any, edgesM any) any {
	if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
		tgt := nth(1, bref)
		eargs := nth(2, bref)
		return alPut(edgesM, tgt, alCons(eargs, alGet(edgesM, tgt)))
	} else {
		return edgesM
	}
}

// Collect all `blk-ref` and `sw-arm` edge argument lists from terminator operand list `args`.
// local
func xaAirR5spTermEdges(args any, edgesM any) any {
	if (args == nil) {
		return edgesM
	} else {
		op := alHead(args)
		if (pairp(op) && alEq(alHead(op), alSym("blk-ref"))) {
			return xaAirR5spTermEdges(alTail(args), xaAirR5spAddBref(op, edgesM))
		} else if (pairp(op) && alEq(alHead(op), alSym("sw-arm"))) {
			return xaAirR5spTermEdges(alTail(args), xaAirR5spAddBref(nth(2, op), edgesM))
		} else {
			return xaAirR5spTermEdges(alTail(args), edgesM)
		}
	}
}

// Build incoming-edge map `block-name -> list of arg-lists` over all blocks in `blocks`.
// local
func xaAirR5spCollectEdges(blocks any, i any, nb any, edgesM any) any {
	if (i >= nb) {
		return edgesM
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, i))
		return xaAirR5spCollectEdges(
			blocks,
			alWrap((i + 1)),
			nb,
			xaAirR5spTermEdges(xaAirTermArgs(tm), edgesM),
		)
	}
}

// Return `(cons all-in06? common-cfix-or-nil)` across every incoming edge at param index `pidx`.
// local
func xaAirR5spEdgeJoin(edges any, pidx any, cfix any, in06 any, all06 any, seenCf any, cfOk any, cfVal any) any {
	if (edges == nil) {
		return alCons(all06, func() any { if (alTruthy(seenCf) && alTruthy(cfOk)) { return cfVal }; return nil }())
	} else {
		ea := alHead(edges)
		opnd := func() any { if (pidx < xaListLen(ea)) { return nth(pidx, ea) }; return nil }()
		ok06 := alAnd(all06, func() any { return xaAirR5spIn06P(opnd, in06) })
		fv := func() any { if alTruthy(cfOk) { return xaAirR5spCfix(opnd, cfix) }; return nil }()
		if (fv == nil) {
			return xaAirR5spEdgeJoin(alTail(edges), pidx, cfix, in06, ok06, seenCf, nil, nil)
		} else if (!alTruthy(seenCf)) {
			return xaAirR5spEdgeJoin(alTail(edges), pidx, cfix, in06, ok06, true, true, fv)
		} else if (alTail(fv) == alTail(cfVal)) {
			return xaAirR5spEdgeJoin(alTail(edges), pidx, cfix, in06, ok06, true, true, cfVal)
		} else {
			return xaAirR5spEdgeJoin(alTail(edges), pidx, cfix, in06, ok06, true, nil, nil)
		}
	}
}

// Propagate `cfix` and `in06` into one non-entry, non-handler block's parameters.
// local
func xaAirR5spPropParams(ps any, pidx any, edges any, cfix any, in06 any, chg any) any {
	if (ps == nil) {
		return []any{cfix, in06, chg}
	} else {
		pn := alHead(alHead(ps))
		jr := xaAirR5spEdgeJoin(edges, pidx, cfix, in06, true, nil, true, nil)
		c3 := alAnd(alHead(jr), func() any { return (alGet(in06, pn) == nil) })
		c2 := ((!(alTail(jr) == nil)) && (alGet(cfix, pn) == nil))
		return xaAirR5spPropParams(
			alTail(ps),
			alWrap((pidx + 1)),
			edges,
			func() any { if alTruthy(c2) { return alPut(cfix, pn, alTail(jr)) }; return cfix }(),
			func() any { if alTruthy(c3) { return alPut(in06, pn, true) }; return in06 }(),
			alOr(chg, func() any { return alOr(c2, func() any { return c3 }) }),
		)
	}
}

// Propagate `cfix` and `in06` into all non-entry block params across `blocks`.
// local
func xaAirR5spPropBlks(blocks any, i any, nb any, edgesM any, cfix any, in06 any, chg any) any {
	if (i >= nb) {
		return []any{cfix, in06, chg}
	} else {
		blk := alVecRef(blocks, i)
		ps := xaAirBlkParams(blk)
		bn := xaAirBlkName(blk)
		edges := func() any { if (pairp(ps) && (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) { return alGet(edgesM, bn) }; return nil }()
		if (edges == nil) {
			return xaAirR5spPropBlks(blocks, alWrap((i + 1)), nb, edgesM, cfix, in06, chg)
		} else {
			r := xaAirR5spPropParams(ps, 0, edges, cfix, in06, chg)
			return xaAirR5spPropBlks(blocks, alWrap((i + 1)), nb, edgesM, nth(0, r), nth(1, r), nth(2, r))
		}
	}
}

// Run bounded fixpoint (up to 4 rounds) computing `(cons cfix-m in06-m)` for function `fn`.
// local
func xaAirR5spFixpt(blocks any, nb any, edgesM any, ret06M any, ci64 any, cfix any, in06 any, rem any) any {
	r1 := xaAirR5spScanBlks(blocks, 0, nb, ret06M, ci64, cfix, in06, nil)
	r2 := xaAirR5spPropBlks(blocks, 1, nb, edgesM, nth(1, r1), nth(2, r1), nth(3, r1))
	if ((rem <= 1) || (!(alTruthy(nth(2, r2))))) {
		return alCons(nth(0, r2), nth(1, r2))
	} else {
		return xaAirR5spFixpt(
			blocks,
			nb,
			edgesM,
			ret06M,
			nth(0, r1),
			nth(0, r2),
			nth(1, r2),
			alWrap((rem - 1)),
		)
	}
}

// Analyze one function returning `(cons cfix-m in06-m)`.
// local
func xaAirR5spAnalyzeFn(fn any, ret06M any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	edgesM := xaAirR5spCollectEdges(blocks, 0, nb, map[any]any{})
	return xaAirR5spFixpt(blocks, nb, edgesM, ret06M, map[any]any{}, map[any]any{}, map[any]any{}, 4)
}

// True when every return terminator in `blocks` returns a single value in `in06-m` and no `tailcall` exists.
// local
func xaAirR5spRetsIn06P(blocks any, i any, nb any, in06 any, seenRet any) any {
	if (i >= nb) {
		return seenRet
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, i))
		top0 := xaAirTermOp(tm)
		top := func() any { if stringp(top0) { return top0 }; return alStr(top0) }()
		targs := xaAirTermArgs(tm)
		if alEqual(top, "ret") {
			if (pairp(targs) && (alTail(targs) == nil) && alTruthy(xaAirR5spIn06P(alHead(targs), in06))) {
				return xaAirR5spRetsIn06P(blocks, alWrap((i + 1)), nb, in06, true)
			} else {
				return nil
			}
		} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.rt") || alEqual(top, "tailcall.clo")) {
			return nil
		} else {
			return xaAirR5spRetsIn06P(blocks, alWrap((i + 1)), nb, in06, seenRet)
		}
	}
}

// Collect module helper functions whose every return value is a proven fixnum in `0..6` (e.g. `png-r5-flt`).
// local
func xaAirR5spCollectRet06(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		ar := func() any { if (nb <= 16) { return xaAirR5spAnalyzeFn(fn, acc) }; return nil }()
		return xaAirR5spCollectRet06(
			alTail(fns),
			func() any { if ((!(ar == nil)) && alTruthy(xaAirR5spRetsIn06P(blocks, 0, nb, alTail(ar), nil))) { return alPut(acc, xaAirFnName(fn), true) }; return acc }(),
		)
	}
}

// Pick specialized R5 codec runtime suffix for call args `(sym flt bpp ...)`, or nil to keep general dispatcher.
// local
func xaAirR5spPickSfx(args any, cfix any, in06 any) any {
	if (!(pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args))))) {
		return nil
	} else {
		fltOp := nth(1, args)
		bppOp := nth(2, args)
		fv := xaAirR5spCfix(fltOp, cfix)
		bv := xaAirR5spCfix(bppOp, cfix)
		if alTruthy(xaAirR5spIn06P(fltOp, in06)) {
			return "png_core"
		} else if (fv == nil) {
			return nil
		} else {
			k := alTail(fv)
			hasB := (!(bv == nil))
			b := func() any { if (bv == nil) { return -1 }; return alTail(bv) }()
			if ((k == 7) && alTruthy(hasB) && (b == 11)) {
				return "pal8_rows"
			} else if ((k == 7) && alTruthy(hasB)) {
				return "media_row"
			} else if (k == 7) {
				return "media_ext"
			} else if ((k == 12) && alTruthy(hasB) && (b == 4)) {
				return "alpha_splice"
			} else if ((k == 8) || (k == 12)) {
				return "media_row"
			} else if ((k == 10) && alTruthy(hasB) && (b == 11)) {
				return "color_strip420"
			} else if ((k == 10) && alTruthy(hasB) && (b == 15)) {
				return "vp8_fancy_strip"
			} else if ((k == 11) && alTruthy(hasB) && (b == 11)) {
				return "color_strip_rgb420"
			} else if (((k == 9) || (k == 10) || (k == 11)) && alTruthy(hasB)) {
				return "color_row"
			} else if ((k == 9) || (k == 10) || (k == 11)) {
				return "color_ext"
			} else if (k == 13) {
				return "inflate_ext"
			} else if (k == 14) {
				return "jpeg_emit_ext"
			} else if (k == 15) {
				return "jpeg_enc_row_ext"
			} else if (k == 16) {
				return "jpeg_dec_ext"
			} else if (k == 17) {
				return "vp8l_dec_ext"
			} else if (k == 18) {
				return "vp8l_xform_u8_ext"
			} else if (k == 19) {
				return "jpeg_prog_ext"
			} else if (k == 20) {
				return "vp8_ext"
			} else {
				return nil
			}
		}
	}
}

// Rewrite matching `call.rt` instructions in one block to per-codec R5 entrypoints.
// local
func xaAirR5spRwInsts(insts any, i any, n any, cfix any, in06 any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		cn := func() any { if (alEqual(op, "call.rt") && pairp(args)) { return xaAirVCalleeName(args) }; return "" }()
		sfx := func() any { if alTruthy(xaAirR5spTargetP(cn)) { return xaAirR5spPickSfx(args, cfix, in06) }; return nil }()
		if (sfx == nil) {
			return xaAirR5spRwInsts(insts, alWrap((i + 1)), n, cfix, in06, alCons(ins, acc), chg)
		} else {
			pfx := func() any { if alEqual(cn, "rt_fbip_u8_vec_png_unfilter_row") { return "rt_fbip_r5_" }; return "rt_b_r5_" }()
			nargs := alCons([]any{alSym("imm-sym"), alCat(pfx, sfx)}, alTail(args))
			nins := xaAirMkInst(
				xaAirInstDsts(ins),
				op0,
				nargs,
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR5spRwInsts(insts, alWrap((i + 1)), n, cfix, in06, alCons(nins, acc), true)
		}
	}
}

// Rewrite matching `call.rt` and `tailcall.rt` sites across all blocks of one function.
// local
func xaAirR5spRwBlks(blocks any, i any, nb any, cfix any, in06 any, acc any, chg any) any {
	if (i >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, i)
		insts := xaAirBlkInsts(blk)
		ir := xaAirR5spRwInsts(insts, 0, alLen(insts), cfix, in06, nil, nil)
		tm := xaAirBlkTerm(blk)
		top0 := xaAirTermOp(tm)
		top := func() any { if stringp(top0) { return top0 }; return alStr(top0) }()
		targs := xaAirTermArgs(tm)
		cn := func() any { if (alEqual(top, "tailcall.rt") && pairp(targs)) { return xaAirVCalleeName(targs) }; return "" }()
		sfx := func() any { if alTruthy(xaAirR5spTargetP(cn)) { return xaAirR5spPickSfx(targs, cfix, in06) }; return nil }()
		ntm := func() any {
			if (sfx == nil) {
				return tm
			} else {
				pfx := func() any { if alEqual(cn, "rt_fbip_u8_vec_png_unfilter_row") { return "rt_fbip_r5_" }; return "rt_b_r5_" }()
				return xaAirMkTerm(
					top0,
					alCons([]any{alSym("imm-sym"), alCat(pfx, sfx)}, alTail(targs)),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		bchg := alOr(alTail(ir), func() any { return (!(sfx == nil)) })
		nblk := func() any {
			if alTruthy(bchg) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(ir),
					ntm,
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirR5spRwBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			cfix,
			in06,
			alCons(nblk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Rewrite all functions in `fns` that reference the multiplexed R5 entrypoint.
// local
func xaAirR5spRwFns(fns any, ret06M any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (!(alTruthy(xaAirR5spBlksHasP(blocks, 0, nb)))) {
			return xaAirR5spRwFns(alTail(fns), ret06M, alCons(fn, acc))
		} else {
			ar := xaAirR5spAnalyzeFn(fn, ret06M)
			rr := xaAirR5spRwBlks(blocks, 0, nb, alHead(ar), alTail(ar), nil, nil)
			nfn := func() any {
				if alTruthy(alTail(rr)) {
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						alHead(rr),
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						xaAirFnAttrs(fn),
					)
				} else {
					return fn
				}
			}()
			return xaAirR5spRwFns(alTail(fns), ret06M, alCons(nfn, acc))
		}
	}
}

// Specialize calls to `rt_{b,fbip}_u8_vec_png_unfilter_row` into per-codec `rt_{b,fbip}_r5_*` entrypoints
// so single-codec `--lib -Os` builds tree-shake all unrelated cross-codec R5 runtime code automatically.
func xaAirRtR5SplitFns(fns any) any {
	if (!alTruthy(xaAirR5spModHasP(fns))) {
		return fns
	} else {
		return xaAirR5spRwFns(fns, xaAirR5spCollectRet06(fns, map[any]any{}), nil)
	}
}

