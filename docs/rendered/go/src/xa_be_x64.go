// [Alien pure view (go) | 196 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// List of x86-64 register names, labels, or symbol strings.
type XaBeX64StrList = []string

// List of 64-bit integer register IDs, offsets, or immediates for x86-64 codegen.
type XaBeX64I64List = []int64

// Pair of 64-bit integers representing x86-64 offsets, bounds, or register pairs.
type XaBeX64I64Pair = struct{ Head int64; Tail int64 }

// Map from integer vreg or slot indices to 64-bit stack frame offsets.
type XaBeX64SlotMap = map[int64]int64

// Association list pairing physical register names with saved stack offsets.
type XaBeX64RegOffList = []struct{ Head string; Tail int64 }

// Generic association list mapping keys of type `k` to values of type `v`.
type XaBeX64Alist[K any, V any] = []struct{ Head K; Tail V }

// Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
// ([-2^60, 2^60 - 1]) so immediate constants can avoid heap bigint boxing.
func xaBeX64FixnumFits(n any) any {
	return ((n >= -1152921504606846976) && (n <= 1152921504606846975))
}

// Check whether a signed integer fits in x86-64's sign-extended imm32/disp32
// encoding window ([-2^31, 2^31 - 1]) for compact ALU and memory forms.
func xaBeX64I32Fits(n any) any {
	return ((n >= -2147483648) && (n <= 2147483647))
}

// Round a non-negative byte size up to the next multiple of the alignment
// boundary for stack frames, SIMD spill slots, and static data objects.
func xaBeX64AlignUp(n int64, align int64) int64 {
	if ((align <= 1) || (n <= 0)) {
		if (n < 0) {
			return 0
		} else {
			return n
		}
	} else {
		rem := alMod(n, align)
		if (rem == 0) {
			return n
		} else {
			return alWrap((n + alWrap((align - rem))))
		}
	}
}

// Return the larger of two fixnums; used when sizing per-function staging slots.
func xaBeX64Max2(a int64, b int64) int64 {
	if (a >= b) {
		return a
	} else {
		return b
	}
}

// Structural membership predicate over a list; used to avoid forbidden scratch
// registers when picking temporary GPRs or XMM registers.
func xaBeX64InListP[A any](x A, xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaBeX64InListP(x, alTail(xs))
	}
}

// Tail-recursive accumulator that joins diagnostic items with "; " separators.
func xaBeX64JoinErrsLoop(errs any, acc any) any {
	if (errs == nil) {
		return acc
	} else if pairp(errs) {
		s := func() any { if stringp(alHead(errs)) { return alHead(errs) }; return formatSexp(alHead(errs)) }()
		return xaBeX64JoinErrsLoop(
			alTail(errs),
			func() any { if alEqual(acc, "") { return s }; return xaCat3(acc, "; ", s) }(),
		)
	} else {
		if stringp(errs) {
			return errs
		} else {
			return formatSexp(errs)
		}
	}
}

// Format a list of verification or checker error objects into one diagnostic string.
func xaBeX64JoinErrs(errs any) any {
	return xaBeX64JoinErrsLoop(errs, "")
}

// Convert an ASCII code point for '0'-'9', 'a'-'f', or 'A'-'F' to 0..15, or -1.
func xaBeX64HexDigit(cc int64) int64 {
	if ((cc >= 48) && (cc <= 57)) {
		return alWrap((cc - 48))
	} else if ((cc >= 97) && (cc <= 102)) {
		return alWrap((10 + alWrap((cc - 97))))
	} else if ((cc >= 65) && (cc <= 70)) {
		return alWrap((10 + alWrap((cc - 65))))
	} else {
		return -1
	}
}

// Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
func xaBeX64ParseHexLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		d := xaBeX64HexDigit(alAt(s, i))
		if (d < 0) {
			return acc
		} else {
			return xaBeX64ParseHexLoop(s, alWrap((i + 1)), n, ((acc * 16) + d))
		}
	}
}

// Reinterpret an unsigned 64-bit integer above INT64_MAX as a signed two's-complement i64.
func xaBeX64U64ToI64(u any) any {
	if (u > 9223372036854775807) {
		return (u - alBigInt("18446744073709551616"))
	} else {
		return u
	}
}

// Parse a "0x..." hex float bit-pattern literal into a signed 64-bit bit pattern.
func xaBeX64ParseHexI64(s any) any {
	return xaBeX64U64ToI64(xaBeX64ParseHexLoop(s, 2, alLen(s), 0))
}

// Map symbolic IEEE-754 special float literals (+inf, -inf, nan) to their
// signed 64-bit bit patterns for static f64 boxing and immediate loads.
func xaBeX64FloatSpecialBits(s any) any {
	low := stringDowncase(s)
	if (alEqual(low, "inf") || alEqual(low, "+inf")) {
		return 9218868437227405312
	} else if alEqual(low, "-inf") {
		return -4503599627370496
	} else if alEqual(low, "nan") {
		return 9221120237041090560
	} else {
		return nil
	}
}

// Push vector elements in reverse index order onto the quote-normalizer work stack.
func xaBeX64NormQvalPushVec(v any, i any, n any, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaBeX64NormQvalPushVec(v, alWrap((i - 1)), n, alCons([]any{alSym("eval"), alVecRef(v, i)}, stk))
	}
}

// Convert a compile-time map literal into an association list for quote serialization.
func xaBeX64NormQvalMapAlist[Tk any, Tv any](ks []Tk, m map[Tk]Tv, acc XaBeX64Alist[Tk, Tv]) XaBeX64Alist[Tk, Tv] {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaBeX64NormQvalMapAlist(alTail(ks), m, alCons(alCons(k, m[k]), acc))
	}
}

// Iterative stack machine that rewrites maps and vectors inside quoted AIR data
// into tagged __xa_map_lit / __xa_vec_lit lists consumable by xa-cmod-add-quote.
func xaBeX64NormQvalLoop(stk any, valstk any) any {
	if (stk == nil) {
		if pairp(valstk) {
			return alHead(valstk)
		} else {
			return nil
		}
	} else {
		cmd := alHead(stk)
		rem := alTail(stk)
		tag := alHead(cmd)
		if alEq(tag, alSym("eval")) {
			x := nth(1, cmd)
			if mapp(x) {
				alist := xaBeX64NormQvalMapAlist(mapKeys(x), x, nil)
				return xaBeX64NormQvalLoop(
					alCons([]any{alSym("eval"), alist}, alCons([]any{alSym("mkmap")}, rem)),
					valstk,
				)
			} else if vecp(x) {
				n := alLen(x)
				return xaBeX64NormQvalLoop(
					xaBeX64NormQvalPushVec(x, alWrap((n - 1)), n, alCons([]any{alSym("mkvec"), n}, rem)),
					valstk,
				)
			} else if pairp(x) {
				return xaBeX64NormQvalLoop(
					alCons([]any{alSym("eval"), alHead(x)}, alCons([]any{alSym("eval"), alTail(x)}, alCons([]any{alSym("mkcons")}, rem))),
					valstk,
				)
			} else {
				return xaBeX64NormQvalLoop(rem, alCons(x, valstk))
			}
		} else if alEq(tag, alSym("mkcons")) {
			d := alHead(valstk)
			a := alHead(alTail(valstk))
			return xaBeX64NormQvalLoop(rem, alCons(alCons(a, d), alTail(alTail(valstk))))
		} else if alEq(tag, alSym("mkmap")) {
			return xaBeX64NormQvalLoop(rem, alCons(alCons(alSym("__xa_map_lit"), alHead(valstk)), alTail(valstk)))
		} else if alEq(tag, alSym("mkvec")) {
			return xaBeX64NormQvalTake(nth(1, cmd), rem, valstk, nil)
		} else {
			return xaBeX64NormQvalLoop(rem, valstk)
		}
	}
}

// Pop k normalized elements off the value stack and wrap them in a __xa_vec_lit form.
func xaBeX64NormQvalTake(k any, rem any, valstk any, acc any) any {
	if (k <= 0) {
		return xaBeX64NormQvalLoop(rem, alCons(alCons(alSym("__xa_vec_lit"), acc), valstk))
	} else {
		return xaBeX64NormQvalTake(alWrap((k - 1)), rem, alTail(valstk), alCons(alHead(valstk), acc))
	}
}

// Normalize a quoted constant datum (pairs, vectors, maps) for module quote interning.
func xaBeX64NormQval(x any) any {
	return xaBeX64NormQvalLoop([]any{[]any{alSym("eval"), x}}, nil)
}

// Resolve an AIR function name to its x86-64 code label, defaulting to "xfn_<name>".
func xaBeX64FnLbl(fname any, fnLblMap any) any {
	h := func() any { if (fnLblMap == nil) { return nil }; return alGet(fnLblMap, fname) }()
	if (h == nil) {
		return alCat("xfn_", fname)
	} else {
		return nth(0, h)
	}
}

// Resolve a function or __xa_b_ builtin name to its static closure label, keeping
// builtin closure lookup immune to user-function label map hijacking.
func xaBeX64CloLbl(fname any, fnLblMap any) any {
	if ((alLen(fname) >= 7) && alEqual(alSub(fname, 0, 7), "__xa_b_")) {
		bi := xaBuiltinInfo(alSub(fname, 7, alLen(fname)))
		if (!(bi == nil)) {
			return nth(2, bi)
		} else {
			return nil
		}
	} else {
		h := func() any { if (fnLblMap == nil) { return nil }; return alGet(fnLblMap, fname) }()
		if (!(h == nil)) {
			return nth(1, h)
		} else {
			bi := xaBuiltinInfo(fname)
			if (!(bi == nil)) {
				return nth(2, bi)
			} else {
				return alCat("xclo_", fname)
			}
		}
	}
}

// Look up a compiled function's declared fixed arity in the function label table, or -1.
func xaBeX64FnArity(fname any, fnLblMap any) any {
	h := func() any { if (fnLblMap == nil) { return nil }; return alGet(fnLblMap, fname) }()
	if (h == nil) {
		return -1
	} else {
		return nth(2, h)
	}
}

// Return all 25 caller-saved x86-64 registers (9 GPRs + 16 XMMs) clobbered
// across C/runtime ABI calls.
func xaBeX64CClobbers() XaBeX64StrList {
	return []any{
		"rax",
		"rcx",
		"rdx",
		"rsi",
		"rdi",
		"r8",
		"r9",
		"r10",
		"r11",
		"xmm0",
		"xmm1",
		"xmm2",
		"xmm3",
		"xmm4",
		"xmm5",
		"xmm6",
		"xmm7",
		"xmm8",
		"xmm9",
		"xmm10",
		"xmm11",
		"xmm12",
		"xmm13",
		"xmm14",
		"xmm15",
	}
}

// Identify runtime entry points that use the variadic (argc, argv_ptr) ABI
// instead of fixed SysV argument registers (O(1) char-bucketed dispatch).
func xaBeX64RtVariadicP(rtName string) bool {
	if ((alLen(rtName) < 8) || (!(alAt(rtName, 3) == 98)) || (!(alAt(rtName, 4) == 95))) {
		return nil
	} else {
		__xar_case_k := alAt(rtName, 5)
		switch __xar_case_k {
		case 97:
			return (alEqual(rtName, "rt_b_append") || alEqual(rtName, "rt_b_apply") || alEqual(rtName, "rt_b_add"))
		case 101:
			return alEqual(rtName, "rt_b_error")
		case 102:
			return (alEqual(rtName, "rt_b_funcall") || alEqual(rtName, "rt_b_fx_sub_v"))
		case 108:
			return alEqual(rtName, "rt_b_list")
		case 109:
			return (alEqual(rtName, "rt_b_mul") || alEqual(rtName, "rt_b_map_new"))
		case 112:
			return (alEqual(rtName, "rt_b_print") || alEqual(rtName, "rt_b_print_err"))
		case 115:
			return (alEqual(rtName, "rt_b_string_append") || alEqual(rtName, "rt_b_sub"))
		case 118:
			return alEqual(rtName, "rt_b_vec")
		case 120:
			return (alEqual(rtName, "rt_b_xa_jit_sandbox") ||
				alEqual(rtName, "rt_b_xa_jit_sandbox_stats") ||
				alEqual(rtName, "rt_b_xa_jit_sandbox_isolated"))
		default:
			return nil
		}
	}
}

// Classify x86-64 non-allocating FFI runtime helpers: shared portable FFI nogc leaves plus the 3 x86-64 BMI2 leaves.
// local
func xaBeX64FfiNogcP(nm any) any {
	return alOr(
		xaAirFfiNogcP(nm),
		func() any {
			return (alEqual(nm, "rt_ffi_bmi2_probe") ||
				alEqual(nm, "rt_ffi_leb128_dec_bmi2") ||
				alEqual(nm, "rt_ffi_leb128_enc_bmi2"))
		},
	)
}

// Whitelist runtime routines proven not to trigger GC so call.rt sites can omit
// safepoint flags and avoid forcing a counted GC frame (O(1) char-bucketed dispatch).
func xaBeX64RtNogcP(rtName string) bool {
	if (alLen(rtName) < 6) {
		return nil
	} else if (alEqual(rtName, "rt_w1d_in_nursery") ||
		alEqual(rtName, "rt_w1d_vec_writable") ||
		alEqual(rtName, "rt_w1d_hash_seed") ||
		alEqual(rtName, "rt_err_i32_rng") ||
		alEqual(rtName, "rt_err_u8_rng")) {
		return true
	} else if alTruthy(xaBeX64FpxSoftNogcP(rtName)) {
		return true
	} else if alTruthy(xaWordRtNogcP(rtName)) {
		return true
	} else if ((alAt(rtName, 3) == 98) && (alAt(rtName, 4) == 95)) {
		__xar_case_k := alAt(rtName, 5)
		switch __xar_case_k {
		case 98:
			return (alEqual(rtName, "rt_b_bytes_byte") ||
				alEqual(rtName, "rt_b_bytes_u32_at") ||
				alEqual(rtName, "rt_b_bytes_find_byte") ||
				alEqual(rtName, "rt_b_bytes_find_non_ascii") ||
				alEqual(rtName, "rt_b_bytes_skip_ws") ||
				alEqual(rtName, "rt_b_bytes_find_html_special") ||
				alEqual(rtName, "rt_b_bytes_find_byte_in") ||
				alEqual(rtName, "rt_b_bytes_scan_atom") ||
				alEqual(rtName, "rt_b_bytes_find_json_special") ||
				alEqual(rtName, "rt_b_bytes_skip_json_ws"))
		case 99:
			return (alEqual(rtName, "rt_b_char_code") || alEqual(rtName, "rt_b_char_code_at"))
		case 101:
			return (alEqual(rtName, "rt_b_eq") || alEqual(rtName, "rt_b_equal"))
		case 102:
			return (alEqual(rtName, "rt_b_fx_add") ||
				alEqual(rtName, "rt_b_fx_sub") ||
				alEqual(rtName, "rt_b_fx_mul") ||
				alEqual(rtName, "rt_b_fx_div") ||
				alEqual(rtName, "rt_b_fx_mod") ||
				alEqual(rtName, "rt_b_fx_lt") ||
				alEqual(rtName, "rt_b_fx_gt") ||
				alEqual(rtName, "rt_b_fx_le") ||
				alEqual(rtName, "rt_b_fx_ge") ||
				alEqual(rtName, "rt_b_fx_eq") ||
				alEqual(rtName, "rt_b_fxand") ||
				alEqual(rtName, "rt_b_fxor") ||
				alEqual(rtName, "rt_b_fxxor") ||
				alEqual(rtName, "rt_b_fxshl") ||
				alEqual(rtName, "rt_b_fxshr") ||
				alEqual(rtName, "rt_b_fx_sub_v") ||
				alEqual(rtName, "rt_b_functionp") ||
				alEqual(rtName, "rt_b_futurep") ||
				alEqual(rtName, "rt_b_f64p") ||
				alEqual(rtName, "rt_b_f64_vecp") ||
				alEqual(rtName, "rt_b_f32_vecp") ||
				alEqual(rtName, "rt_b_f64_vec_len") ||
				alEqual(rtName, "rt_b_f32_vec_len") ||
				alEqual(rtName, "rt_b_f64_lt") ||
				alEqual(rtName, "rt_b_f64_gt") ||
				alEqual(rtName, "rt_b_f64_eq") ||
				alEqual(rtName, "rt_b_f64_vec_sum_u") ||
				alEqual(rtName, "rt_b_f64_vec_dot_u"))
		case 103:
			return (alEqual(rtName, "rt_b_gt") || alEqual(rtName, "rt_b_ge"))
		case 105:
			return (alEqual(rtName, "rt_b_i64_vecp") ||
				alEqual(rtName, "rt_b_i32_vecp") ||
				alEqual(rtName, "rt_b_i64_vec_len") ||
				alEqual(rtName, "rt_b_i32_vec_len") ||
				alEqual(rtName, "rt_b_i32_vec_ref"))
		case 108:
			return (alEqual(rtName, "rt_b_len") ||
				alEqual(rtName, "rt_b_length") ||
				alEqual(rtName, "rt_b_lt") ||
				alEqual(rtName, "rt_b_le"))
		case 109:
			return (alEqual(rtName, "rt_b_map_get") ||
				alEqual(rtName, "rt_b_map_has") ||
				alEqual(rtName, "rt_b_map_len") ||
				alEqual(rtName, "rt_b_mapp") ||
				alEqual(rtName, "rt_b_map_get_raw") ||
				alEqual(rtName, "rt_b_map_has_raw") ||
				alEqual(rtName, "rt_b_map_get_sym_raw") ||
				alEqual(rtName, "rt_b_map_has_sym_raw") ||
				alEqual(rtName, "rt_b_map_get_id_sub") ||
				alEqual(rtName, "rt_b_map_get_str_sub"))
		case 110:
			return (alEqual(rtName, "rt_b_null") ||
				alEqual(rtName, "rt_b_not") ||
				alEqual(rtName, "rt_b_numberp") ||
				alEqual(rtName, "rt_b_num_eq") ||
				alEqual(rtName, "rt_b_nth"))
		case 112:
			return (alEqual(rtName, "rt_b_pairp") || alEqual(rtName, "rt_b_pidp"))
		case 114:
			return (alEqual(rtName, "rt_b_recv_stash_take") ||
				alEqual(rtName, "rt_b_recv_stash_put") ||
				alEqual(rtName, "rt_b_recv_deadline"))
		case 115:
			return (alEqual(rtName, "rt_b_symbolp") ||
				alEqual(rtName, "rt_b_stringp") ||
				alEqual(rtName, "rt_b_slicep") ||
				alEqual(rtName, "rt_b_string_length") ||
				alEqual(rtName, "rt_b_slice_len") ||
				alEqual(rtName, "rt_b_string_eq_at") ||
				alEqual(rtName, "rt_b_string_find") ||
				alEqual(rtName, "rt_b_slice_ref") ||
				alEqual(rtName, "rt_b_slice_eq") ||
				alEqual(rtName, "rt_b_shm_ring_attach") ||
				alEqual(rtName, "rt_b_shm_ring_close"))
		case 117:
			return (alEqual(rtName, "rt_b_u8_vecp") ||
				alEqual(rtName, "rt_b_u8_vec_len") ||
				alEqual(rtName, "rt_b_u8_vec_ref") ||
				alEqual(rtName, "rt_b_u8_vec_find") ||
				alEqual(rtName, "rt_b_u8_vec_sum") ||
				alEqual(rtName, "rt_b_unix_close"))
		case 118:
			return (alEqual(rtName, "rt_b_vecp") || alEqual(rtName, "rt_b_vec_len"))
		default:
			return nil
		}
	} else {
		__xar_case_k := alAt(rtName, 3)
		switch __xar_case_k {
		case 97:
			return (alEqual(rtName, "rt_arena_enter") ||
				alEqual(rtName, "rt_arena_exit_mv") ||
				alEqual(rtName, "rt_arena_unwind_to") ||
				alEqual(rtName, "rt_arena_unwind_to_depth"))
		case 98:
			return alEqual(rtName, "rt_big_cmp_abs")
		case 99:
			return (alEqual(rtName, "rt_cmp") || alEqual(rtName, "rt_cmp_i") || alEqual(rtName, "rt_crc32c_hw"))
		case 101:
			return (alEqual(rtName, "rt_equal_bool") || alEqual(rtName, "rt_el_core"))
		case 102:
			return (alEqual(rtName, "rt_f64_unbox") ||
				alEqual(rtName, "rt_f64_from_i64_u") ||
				alEqual(rtName, "rt_f64_both") ||
				alEqual(rtName, "rt_fatal_str") ||
				alTruthy(xaBeX64FfiNogcP(rtName)))
		case 109:
			return alEqual(rtName, "rt_map_get_str_range")
		case 114:
			return (alEqual(rtName, "rt_rem_slot") || alEqual(rtName, "rt_ryu_ent_mv"))
		case 115:
			return (alEqual(rtName, "rt_slice_chk") ||
				alEqual(rtName, "rt_str_range_eq") ||
				alEqual(rtName, "rt_sha256_blocks_shani") ||
				alEqual(rtName, "rt_sha1_blocks_shani"))
		case 118:
			return (alEqual(rtName, "rt_val_to_i64") || alEqual(rtName, "rt_val_to_raw_i64"))
		case 120:
			return (alEqual(rtName, "rt_x64_detect_avx2_fma") ||
				alEqual(rtName, "rt_x64_detect_avx512vl_dq") ||
				alEqual(rtName, "rt_x64_detect_sse41") ||
				alEqual(rtName, "rt_x64_detect_sha_ni"))
		default:
			return nil
		}
	}
}

// `rt_b_*` arity-lookup helper for the low char buckets 'a'..'i' (handles 'a','b','c','e','f','g','h','i').
func xaBeX64RtFixedArityBLo(rtName any, c5 any) any {
	__xar_case_k := c5
	switch __xar_case_k {
	case 97:
		if (alEqual(rtName, "rt_b_at") ||
			alEqual(rtName, "rt_b_assoc") ||
			alEqual(rtName, "rt_b_append_file")) {
			return 2
		} else {
			return -1
		}
	case 98:
		if (alEqual(rtName, "rt_b_bytes_byte") ||
			alEqual(rtName, "rt_b_bytes_u32") ||
			alEqual(rtName, "rt_b_bytes_u64") ||
			alEqual(rtName, "rt_b_bytes_concat")) {
			return 1
		} else if (alEqual(rtName, "rt_b_bytes_u32_at") ||
			alEqual(rtName, "rt_b_bytes_u64_at") ||
			alEqual(rtName, "rt_b_bytes_i64_at") ||
			alEqual(rtName, "rt_b_bytes_skip_ws") ||
			alEqual(rtName, "rt_b_bytes_find_non_ascii") ||
			alEqual(rtName, "rt_b_bytes_find_html_special") ||
			alEqual(rtName, "rt_b_bytes_scan_atom")) {
			return 2
		} else if (alEqual(rtName, "rt_b_bytes_patch_u32") ||
			alEqual(rtName, "rt_b_bytes_write_file") ||
			alEqual(rtName, "rt_b_bytes_find_byte")) {
			return 3
		} else {
			return -1
		}
	case 99:
		if alEqual(rtName, "rt_b_cons") {
			return 2
		} else if (alEqual(rtName, "rt_b_car") ||
			alEqual(rtName, "rt_b_cdr") ||
			alEqual(rtName, "rt_b_cadr") ||
			alEqual(rtName, "rt_b_cddr") ||
			alEqual(rtName, "rt_b_caar") ||
			alEqual(rtName, "rt_b_cdar") ||
			alEqual(rtName, "rt_b_char_code")) {
			return 1
		} else if alEqual(rtName, "rt_b_char_code_at") {
			return 2
		} else if alEqual(rtName, "rt_b_cli_args") {
			return 0
		} else {
			return -1
		}
	case 101:
		if (alEqual(rtName, "rt_b_eq") || alEqual(rtName, "rt_b_equal") || alEqual(rtName, "rt_b_elt")) {
			return 2
		} else {
			return -1
		}
	case 102:
		if (alEqual(rtName, "rt_b_fx_add") ||
			alEqual(rtName, "rt_b_fx_sub") ||
			alEqual(rtName, "rt_b_fx_mul") ||
			alEqual(rtName, "rt_b_fx_div") ||
			alEqual(rtName, "rt_b_fx_mod") ||
			alEqual(rtName, "rt_b_fx_lt") ||
			alEqual(rtName, "rt_b_fx_gt") ||
			alEqual(rtName, "rt_b_fx_le") ||
			alEqual(rtName, "rt_b_fx_ge") ||
			alEqual(rtName, "rt_b_fx_eq") ||
			alEqual(rtName, "rt_b_fxand") ||
			alEqual(rtName, "rt_b_fxor") ||
			alEqual(rtName, "rt_b_fxxor") ||
			alEqual(rtName, "rt_b_fxshl") ||
			alEqual(rtName, "rt_b_fxshr") ||
			alEqual(rtName, "rt_b_f64_add") ||
			alEqual(rtName, "rt_b_f64_sub") ||
			alEqual(rtName, "rt_b_f64_mul") ||
			alEqual(rtName, "rt_b_f64_div") ||
			alEqual(rtName, "rt_b_f64_lt") ||
			alEqual(rtName, "rt_b_f64_gt") ||
			alEqual(rtName, "rt_b_f64_eq") ||
			alEqual(rtName, "rt_b_f64_vec_ref") ||
			alEqual(rtName, "rt_b_f64_vec_dot") ||
			alEqual(rtName, "rt_b_f64_vec_dot_u") ||
			alEqual(rtName, "rt_b_f64_vec_add") ||
			alEqual(rtName, "rt_b_f64_vec_mul") ||
			alEqual(rtName, "rt_b_f64_vec_scale") ||
			alEqual(rtName, "rt_b_f32_vec_make") ||
			alEqual(rtName, "rt_b_f32_vec_ref") ||
			alEqual(rtName, "rt_b_f32_vec_dot") ||
			alEqual(rtName, "rt_b_f32_vec_add") ||
			alEqual(rtName, "rt_b_f32_vec_scale")) {
			return 2
		} else if (alEqual(rtName, "rt_b_functionp") ||
			alEqual(rtName, "rt_b_futurep") ||
			alEqual(rtName, "rt_b_f64p") ||
			alEqual(rtName, "rt_b_f64_vecp") ||
			alEqual(rtName, "rt_b_f32_vecp") ||
			alEqual(rtName, "rt_b_f64") ||
			alEqual(rtName, "rt_b_f64_i64") ||
			alEqual(rtName, "rt_b_f64_to_int") ||
			alEqual(rtName, "rt_b_f64_to_str") ||
			alEqual(rtName, "rt_b_f64_sqrt") ||
			alEqual(rtName, "rt_b_f64_floor") ||
			alEqual(rtName, "rt_b_f64_ceil") ||
			alEqual(rtName, "rt_b_f64_trunc") ||
			alEqual(rtName, "rt_b_format_sexp") ||
			alEqual(rtName, "rt_b_format_program") ||
			alEqual(rtName, "rt_b_force") ||
			alEqual(rtName, "rt_b_future") ||
			alEqual(rtName, "rt_b_f64_vec_from_list") ||
			alEqual(rtName, "rt_b_f64_vec_len") ||
			alEqual(rtName, "rt_b_f64_vec_sum") ||
			alEqual(rtName, "rt_b_f64_vec_sum_u") ||
			alEqual(rtName, "rt_b_f64_vec_scale_u") ||
			alEqual(rtName, "rt_b_f32_vec_from_list") ||
			alEqual(rtName, "rt_b_f32_vec_len") ||
			alEqual(rtName, "rt_b_f32_vec_sum")) {
			return 1
		} else if alEqual(rtName, "rt_b_f64_vec_axpy_u") {
			return 2
		} else if (alEqual(rtName, "rt_b_f64_vec_axpy") ||
			alEqual(rtName, "rt_b_f64_vec_set") ||
			alEqual(rtName, "rt_b_f32_vec_set")) {
			return 3
		} else {
			return -1
		}
	case 103:
		if (alEqual(rtName, "rt_b_gt") || alEqual(rtName, "rt_b_ge")) {
			return 2
		} else {
			return -1
		}
	case 104:
		if alEqual(rtName, "rt_b_hmac_sha256") {
			return 2
		} else {
			return -1
		}
	case 105:
		if (alEqual(rtName, "rt_b_int") ||
			alEqual(rtName, "rt_b_i64_vecp") ||
			alEqual(rtName, "rt_b_i32_vecp") ||
			alEqual(rtName, "rt_b_i64_vec_from_list") ||
			alEqual(rtName, "rt_b_i64_vec_len") ||
			alEqual(rtName, "rt_b_i64_vec_sum") ||
			alEqual(rtName, "rt_b_i32_vec_from_list") ||
			alEqual(rtName, "rt_b_i32_vec_len") ||
			alEqual(rtName, "rt_b_i32_vec_sum")) {
			return 1
		} else if (alEqual(rtName, "rt_b_i64_vec_make") ||
			alEqual(rtName, "rt_b_i64_vec_ref") ||
			alEqual(rtName, "rt_b_i32_vec_make") ||
			alEqual(rtName, "rt_b_i32_vec_ref") ||
			alEqual(rtName, "rt_b_i32_vec_add") ||
			alEqual(rtName, "rt_b_i32_vec_dot")) {
			return 2
		} else if (alEqual(rtName, "rt_b_i64_vec_set") || alEqual(rtName, "rt_b_i32_vec_set")) {
			return 3
		} else {
			return -1
		}
	default:
		return -1
	}
}

// `rt_b_*` arity-lookup helper for the high char buckets 'l'..'x' (handles 'l','m','n','p','r','s','u','v','w','x').
func xaBeX64RtFixedArityBHi(rtName any, c5 any) any {
	__xar_case_k := c5
	switch __xar_case_k {
	case 108:
		if (alEqual(rtName, "rt_b_len") || alEqual(rtName, "rt_b_length")) {
			return 1
		} else if (alEqual(rtName, "rt_b_lt") || alEqual(rtName, "rt_b_le")) {
			return 2
		} else {
			return -1
		}
	case 109:
		if (alEqual(rtName, "rt_b_map_get") ||
			alEqual(rtName, "rt_b_map_has") ||
			alEqual(rtName, "rt_b_map_del") ||
			alEqual(rtName, "rt_b_map_get_raw") ||
			alEqual(rtName, "rt_b_map_has_raw") ||
			alEqual(rtName, "rt_b_map_get_sym_raw") ||
			alEqual(rtName, "rt_b_map_has_sym_raw") ||
			alEqual(rtName, "rt_b_map_merge") ||
			alEqual(rtName, "rt_b_member") ||
			alEqual(rtName, "rt_b_make_pid")) {
			return 2
		} else if (alEqual(rtName, "rt_b_map_put") ||
			alEqual(rtName, "rt_b_map_fold") ||
			alEqual(rtName, "rt_b_map_get_id_sub") ||
			alEqual(rtName, "rt_b_map_get_str_sub")) {
			return 3
		} else if (alEqual(rtName, "rt_b_mapp") ||
			alEqual(rtName, "rt_b_map_len") ||
			alEqual(rtName, "rt_b_map_keys") ||
			alEqual(rtName, "rt_b_map_from_pairs") ||
			alEqual(rtName, "rt_b_mmap_file") ||
			alEqual(rtName, "rt_b_monitor")) {
			return 1
		} else if alEqual(rtName, "rt_b_make_map") {
			return 0
		} else {
			return -1
		}
	case 110:
		if alEqual(rtName, "rt_b_nth") {
			return 2
		} else if (alEqual(rtName, "rt_b_null") ||
			alEqual(rtName, "rt_b_not") ||
			alEqual(rtName, "rt_b_numberp") ||
			alEqual(rtName, "rt_b_number_to_string")) {
			return 1
		} else if (alEqual(rtName, "rt_b_num_eq") || alEqual(rtName, "rt_b_node_listen")) {
			return 2
		} else if alEqual(rtName, "rt_b_node_connect") {
			return 3
		} else {
			return -1
		}
	case 112:
		if (alEqual(rtName, "rt_b_pairp") ||
			alEqual(rtName, "rt_b_pidp") ||
			alEqual(rtName, "rt_b_parse_lisp") ||
			alEqual(rtName, "rt_b_par_run") ||
			alEqual(rtName, "rt_b_print_str") ||
			alEqual(rtName, "rt_b_print_err_str") ||
			alEqual(rtName, "rt_b_proc_spawn") ||
			alEqual(rtName, "rt_b_proc_read_line") ||
			alEqual(rtName, "rt_b_proc_wait")) {
			return 1
		} else if (alEqual(rtName, "rt_b_pmap") ||
			alEqual(rtName, "rt_b_pmap_vec") ||
			alEqual(rtName, "rt_b_proc_write")) {
			return 2
		} else if alEqual(rtName, "rt_b_put") {
			return 3
		} else if alEqual(rtName, "rt_b_pfold") {
			return 4
		} else {
			return -1
		}
	case 114:
		if (alEqual(rtName, "rt_b_reverse") ||
			alEqual(rtName, "rt_b_read_file") ||
			alEqual(rtName, "rt_b_recv_timeout") ||
			alEqual(rtName, "rt_b_recv_deadline") ||
			alEqual(rtName, "rt_b_recv_mbox_raw") ||
			alEqual(rtName, "rt_b_recv_stash_put")) {
			return 1
		} else if (alEqual(rtName, "rt_b_read_line") ||
			alEqual(rtName, "rt_b_recv") ||
			alEqual(rtName, "rt_b_recv_stash_take")) {
			return 0
		} else {
			return -1
		}
	case 115:
		if (alEqual(rtName, "rt_b_symbolp") ||
			alEqual(rtName, "rt_b_stringp") ||
			alEqual(rtName, "rt_b_slicep") ||
			alEqual(rtName, "rt_b_string_length") ||
			alEqual(rtName, "rt_b_slice_len") ||
			alEqual(rtName, "rt_b_str") ||
			alEqual(rtName, "rt_b_sym") ||
			alEqual(rtName, "rt_b_string_downcase") ||
			alEqual(rtName, "rt_b_string_to_symbol") ||
			alEqual(rtName, "rt_b_symbol_to_string") ||
			alEqual(rtName, "rt_b_string_to_number") ||
			alEqual(rtName, "rt_b_sha256") ||
			alEqual(rtName, "rt_b_sys_stat") ||
			alEqual(rtName, "rt_b_sys_lstat") ||
			alEqual(rtName, "rt_b_sys_readlink") ||
			alEqual(rtName, "rt_b_sys_mkdir") ||
			alEqual(rtName, "rt_b_sys_unlink") ||
			alEqual(rtName, "rt_b_sys_readdir") ||
			alEqual(rtName, "rt_b_sys_random_bytes") ||
			alEqual(rtName, "rt_b_slice_to_string") ||
			alEqual(rtName, "rt_b_slice_to_symbol") ||
			alEqual(rtName, "rt_b_shm_ring_attach") ||
			alEqual(rtName, "rt_b_shm_ring_close")) {
			return 1
		} else if (alEqual(rtName, "rt_b_string_ref") ||
			alEqual(rtName, "rt_b_string_join") ||
			alEqual(rtName, "rt_b_spawn") ||
			alEqual(rtName, "rt_b_send") ||
			alEqual(rtName, "rt_b_sys_rename") ||
			alEqual(rtName, "rt_b_sys_exec") ||
			alEqual(rtName, "rt_b_sys_fd_read_bytes") ||
			alEqual(rtName, "rt_b_slice_ref") ||
			alEqual(rtName, "rt_b_slice_eq")) {
			return 2
		} else if (alEqual(rtName, "rt_b_substring") ||
			alEqual(rtName, "rt_b_string_eq_at") ||
			alEqual(rtName, "rt_b_string_find") ||
			alEqual(rtName, "rt_b_slice") ||
			alEqual(rtName, "rt_b_shm_ring_call") ||
			alEqual(rtName, "rt_b_sys_fd_read_ptr") ||
			alEqual(rtName, "rt_b_sys_fd_read_exact_ptr") ||
			alEqual(rtName, "rt_b_sys_fd_write_ptr")) {
			return 3
		} else if alEqual(rtName, "rt_b_sys_fd_write_bytes") {
			return 4
		} else if (alEqual(rtName, "rt_b_sys_argv") ||
			alEqual(rtName, "rt_b_sys_time_ns") ||
			alEqual(rtName, "rt_b_sys_wall_seconds") ||
			alEqual(rtName, "rt_b_sys_getcwd") ||
			alEqual(rtName, "rt_b_self")) {
			return 0
		} else {
			return -1
		}
	case 117:
		if (alEqual(rtName, "rt_b_unix_listen") ||
			alEqual(rtName, "rt_b_unix_accept") ||
			alEqual(rtName, "rt_b_unix_connect") ||
			alEqual(rtName, "rt_b_unix_read_line") ||
			alEqual(rtName, "rt_b_unix_close") ||
			alEqual(rtName, "rt_b_u8_vecp") ||
			alEqual(rtName, "rt_b_u8_vec_from_list") ||
			alEqual(rtName, "rt_b_u8_vec_len") ||
			alEqual(rtName, "rt_b_u8_vec_sum")) {
			return 1
		} else if (alEqual(rtName, "rt_b_unix_write") ||
			alEqual(rtName, "rt_b_u8_vec_make") ||
			alEqual(rtName, "rt_b_u8_vec_ref")) {
			return 2
		} else if (alEqual(rtName, "rt_b_unix_read_line_bounded") ||
			alEqual(rtName, "rt_b_unix_write_bounded") ||
			alEqual(rtName, "rt_b_u8_vec_set") ||
			alEqual(rtName, "rt_b_u8_vec_find")) {
			return 3
		} else {
			return -1
		}
	case 118:
		if alEqual(rtName, "rt_b_vec_ref") {
			return 2
		} else if (alEqual(rtName, "rt_b_vecp") || alEqual(rtName, "rt_b_vec_len")) {
			return 1
		} else if alEqual(rtName, "rt_b_vec_set") {
			return 3
		} else {
			return -1
		}
	case 119:
		if alEqual(rtName, "rt_b_write_stdout") {
			return 1
		} else if (alEqual(rtName, "rt_b_write_file") || alEqual(rtName, "rt_b_write_elf_raw")) {
			return 2
		} else {
			return -1
		}
	case 120:
		if alEqual(rtName, "rt_b_xa_try") {
			return 1
		} else if alEqual(rtName, "rt_b_xa_jit_call") {
			return 3
		} else {
			return -1
		}
	default:
		return -1
	}
}

// Fast O(1) char-bucketed arity lookup for `rt_b_*` fixed-arity runtime helpers (returns -1 if unknown).
// Dispatches to -lo (buckets 'a'..'i') or -hi (buckets 'l'..'x') to stay under the 150-LOC fn cap.
func xaBeX64RtFixedArityB(rtName any) any {
	c5 := alAt(rtName, 5)
	if (c5 < 108) {
		return xaBeX64RtFixedArityBLo(rtName, c5)
	} else {
		return xaBeX64RtFixedArityBHi(rtName, c5)
	}
}

// Lookup table for fixed-arity runtime helpers (O(1) char-bucketed dispatch; returns -1 if unknown).
func xaBeX64RtFixedArity1(rtName any) any {
	if (alLen(rtName) < 6) {
		return -1
	} else if alTruthy(xaWordRtArity2P(rtName)) {
		return 2
	} else if alTruthy(xaWordRtArity1P(rtName)) {
		return 1
	} else if alTruthy(xaWordRtArity4P(rtName)) {
		return 4
	} else if alTruthy(xaWordRtArity3P(rtName)) {
		return 3
	} else if alTruthy(xaWordRtArity5P(rtName)) {
		return 5
	} else if alTruthy(xaWordRtArity6P(rtName)) {
		return 6
	} else if alTruthy(xaWordRtArity7P(rtName)) {
		return 7
	} else if alTruthy(xaWordRtArity8P(rtName)) {
		return 8
	} else if alTruthy(xaWordRtArity9P(rtName)) {
		return 9
	} else if ((alAt(rtName, 3) == 98) && (alAt(rtName, 4) == 95)) {
		return xaBeX64RtFixedArityB(rtName)
	} else {
		return xaBeX64RtFixedArity2(rtName)
	}
}

// Lookup table for non-`rt_b_*` fixed-arity runtime helpers, or -1 if unknown.
func xaBeX64RtFixedArity2(rtName any) any {
	__xar_case_k := alAt(rtName, 3)
	switch __xar_case_k {
	case 97:
		if alEqual(rtName, "rt_alloc") {
			return 1
		} else if (alEqual(rtName, "rt_add2") || alEqual(rtName, "rt_add2_fold")) {
			return 2
		} else if alEqual(rtName, "rt_alloc_clo") {
			return 4
		} else if (alEqual(rtName, "rt_arena_enter") || alEqual(rtName, "rt_arena_exit_mv")) {
			return 0
		} else if alEqual(rtName, "rt_arena_exit") {
			return 1
		} else if (alEqual(rtName, "rt_arena_unwind_to") || alEqual(rtName, "rt_arena_unwind_to_depth")) {
			return 2
		} else {
			return -1
		}
	case 99:
		if (alEqual(rtName, "rt_cmp") ||
			alEqual(rtName, "rt_cmp_i") ||
			alEqual(rtName, "rt_cstr_to_num") ||
			alEqual(rtName, "rt_call_clo_vec")) {
			return 2
		} else if (alEqual(rtName, "rt_call_clo") || alEqual(rtName, "rt_crc32c_hw")) {
			return 3
		} else if alEqual(rtName, "rt_clone_thread") {
			return 4
		} else {
			return -1
		}
	case 100:
		if alEqual(rtName, "rt_div2") {
			return 2
		} else {
			return -1
		}
	case 101:
		if alEqual(rtName, "rt_equal_bool") {
			return 2
		} else if (alEqual(rtName, "rt_err_i32_rng") || alEqual(rtName, "rt_err_u8_rng")) {
			return 0
		} else {
			return -1
		}
	case 102:
		if alEqual(rtName, "rt_ffi_state_get") {
			return 0
		} else if (alEqual(rtName, "rt_f64_unbox") ||
			alEqual(rtName, "rt_f64_from_i64_u") ||
			alEqual(rtName, "rt_f64_box") ||
			alEqual(rtName, "rt_f64_box_slow") ||
			alEqual(rtName, "rt_f64_to_str_raw") ||
			alEqual(rtName, "rt_fbip_reverse") ||
			alEqual(rtName, "rt_ffi_alloc_buf") ||
			alEqual(rtName, "rt_ffi_state_set") ||
			alEqual(rtName, "rt_ffi_secret_alloc") ||
			alEqual(rtName, "rt_ffi_handle_new") ||
			alEqual(rtName, "rt_ffi_handle_get") ||
			alEqual(rtName, "rt_ffi_handle_take") ||
			alEqual(rtName, "rt_ffi_handle_poison") ||
			alEqual(rtName, "rt_ffi_handle_free") ||
			alEqual(rtName, "rt_ffi_handle_valid_p") ||
			alEqual(rtName, "rt_ffi_bmi2_probe")) {
			return 1
		} else if (alEqual(rtName, "rt_ffi_free_buf") ||
			alEqual(rtName, "rt_ffi_zeroize") ||
			alEqual(rtName, "rt_ffi_cbytes_to_val") ||
			alEqual(rtName, "rt_ffi_cmutbytes_to_val") ||
			alEqual(rtName, "rt_ffi_handle_set") ||
			alEqual(rtName, "rt_ffi_handle_put")) {
			return 2
		} else if (alEqual(rtName, "rt_fbip_vec_set") ||
			alEqual(rtName, "rt_fbip_map_put") ||
			alEqual(rtName, "rt_fbip_ffi_read_f64_vec_into") ||
			alEqual(rtName, "rt_ffi_f64_dot_ptr_u")) {
			return 3
		} else if alEqual(rtName, "rt_fbip_f64_vec_axpy_u") {
			return 2
		} else if (alEqual(rtName, "rt_ffi_leb128_dec_bmi2") || alEqual(rtName, "rt_ffi_leb128_enc_bmi2")) {
			return 5
		} else {
			return -1
		}
	case 105:
		if alEqual(rtName, "rt_i64_to_val") {
			return 1
		} else {
			return -1
		}
	case 106:
		if alEqual(rtName, "rt_jit_invoke_tramp") {
			return 7
		} else {
			return -1
		}
	case 109:
		if (alEqual(rtName, "rt_mul2") || alEqual(rtName, "rt_mod2") || alEqual(rtName, "rt_mul2_fold")) {
			return 2
		} else if alEqual(rtName, "rt_map_get_str_range") {
			return 4
		} else {
			return -1
		}
	case 110:
		if alEqual(rtName, "rt_neg") {
			return 1
		} else {
			return -1
		}
	case 112:
		if (alEqual(rtName, "rt_prim_oob") || alEqual(rtName, "rt_prim_oob_val")) {
			return 0
		} else {
			return -1
		}
	case 114:
		if alEqual(rtName, "rt_rem_slot") {
			return 2
		} else {
			return -1
		}
	case 115:
		if (alEqual(rtName, "rt_sub2") ||
			alEqual(rtName, "rt_str_append2") ||
			alEqual(rtName, "rt_sub2_fold")) {
			return 2
		} else if alEqual(rtName, "rt_sb_longjmp") {
			return 1
		} else if (alEqual(rtName, "rt_slice_chk") ||
			alEqual(rtName, "rt_str_range_to_str") ||
			alEqual(rtName, "rt_str_range_to_sym") ||
			alEqual(rtName, "rt_sha256_blocks_shani") ||
			alEqual(rtName, "rt_sha1_blocks_shani")) {
			return 3
		} else if alEqual(rtName, "rt_str_range_eq") {
			return 4
		} else {
			return -1
		}
	case 117:
		if (alEqual(rtName, "rt_unwind_return") || alEqual(rtName, "rt_u64_to_val")) {
			return 1
		} else {
			return -1
		}
	case 118:
		if (alEqual(rtName, "rt_val_to_i64") || alEqual(rtName, "rt_val_to_raw_i64")) {
			return 1
		} else if (alEqual(rtName, "rt_vref_f64s") || alEqual(rtName, "rt_vref_i64s")) {
			return 2
		} else {
			return -1
		}
	case 120:
		if (alEqual(rtName, "rt_x64_detect_avx2_fma") ||
			alEqual(rtName, "rt_x64_detect_avx512vl_dq") ||
			alEqual(rtName, "rt_x64_detect_sse41") ||
			alEqual(rtName, "rt_x64_detect_sha_ni")) {
			return 0
		} else {
			return -1
		}
	default:
		return -1
	}
}

// Build the runtime ABI descriptor (name, arity, variadic-p, gc-p, clobbers, kind)
// driving MIR safepoint flags and call.rt / tailcall.rt lowering.
func xaBeX64RtAbi(rtName any) any {
	varP := xaBeX64RtVariadicP(rtName)
	arity := func() any { if alTruthy(varP) { return -1 }; return xaBeX64RtFixedArity1(rtName) }()
	gcP := (!alTruthy(xaBeX64RtNogcP(rtName)))
	clobs := xaBeX64CClobbers()
	kind := func() any { if alTruthy(varP) { return alSym("variadic") }; return alSym("fixed") }()
	return []any{rtName, arity, varP, gcP, clobs, kind}
}

// Map an x86-64 GPR name ("rax".."r15") to its hardware encoding index 0..15, or -1.
func xaBeX64GprId(rname any) any {
	if (!stringp(rname)) {
		return -1
	} else {
		n := alLen(rname)
		if (n == 3) {
			if (!(alAt(rname, 0) == 114)) {
				return -1
			} else {
				__xar_case_k := alAt(rname, 1)
				switch __xar_case_k {
				case 97:
					if (alAt(rname, 2) == 120) {
						return 0
					} else {
						return -1
					}
				case 99:
					if (alAt(rname, 2) == 120) {
						return 1
					} else {
						return -1
					}
				case 100:
					__xar_case_k_2 := alAt(rname, 2)
					switch __xar_case_k_2 {
					case 120:
						return 2
					case 105:
						return 7
					default:
						return -1
					}
				case 98:
					__xar_case_k_2 := alAt(rname, 2)
					switch __xar_case_k_2 {
					case 120:
						return 3
					case 112:
						return 5
					default:
						return -1
					}
				case 115:
					__xar_case_k_2 := alAt(rname, 2)
					switch __xar_case_k_2 {
					case 112:
						return 4
					case 105:
						return 6
					default:
						return -1
					}
				case 49:
					c2 := alAt(rname, 2)
					if ((c2 >= 48) && (c2 <= 53)) {
						return alWrap((10 + alWrap((c2 - 48))))
					} else {
						return -1
					}
				default:
					return -1
				}
			}
		} else if (n == 2) {
			if (!(alAt(rname, 0) == 114)) {
				return -1
			} else {
				__xar_case_k := alAt(rname, 1)
				switch __xar_case_k {
				case 56:
					return 8
				case 57:
					return 9
				default:
					return -1
				}
			}
		} else {
			return -1
		}
	}
}

// Map an x86-64 XMM register name ("xmm0".."xmm15") to its index 0..15, or -1.
func xaBeX64XmmId(rname any) any {
	if (!stringp(rname)) {
		return -1
	} else {
		n := alLen(rname)
		if ((n == 4) && (alAt(rname, 0) == 120) && (alAt(rname, 1) == 109) && (alAt(rname, 2) == 109)) {
			c3 := alAt(rname, 3)
			if ((c3 >= 48) && (c3 <= 57)) {
				return alWrap((c3 - 48))
			} else {
				return -1
			}
		} else if ((n == 5) &&
			(alAt(rname, 0) == 120) &&
			(alAt(rname, 1) == 109) &&
			(alAt(rname, 2) == 109) &&
			(alAt(rname, 3) == 49)) {
			c4 := alAt(rname, 4)
			if ((c4 >= 48) && (c4 <= 53)) {
				return alWrap((10 + alWrap((c4 - 48))))
			} else {
				return -1
			}
		} else {
			return -1
		}
	}
}

// Parse a 256-bit "ymmN" edge-copy location name (tagged by `xa-be-x64-ymm-loc` for 32-byte vector vregs) to its
// register id, or -1.
func xaBeX64YmmId(rname any) any {
	if (!stringp(rname)) {
		return -1
	} else {
		n := alLen(rname)
		if ((n == 4) && (alAt(rname, 0) == 121) && (alAt(rname, 1) == 109) && (alAt(rname, 2) == 109)) {
			c3 := alAt(rname, 3)
			if ((c3 >= 48) && (c3 <= 57)) {
				return alWrap((c3 - 48))
			} else {
				return -1
			}
		} else if ((n == 5) &&
			(alAt(rname, 0) == 121) &&
			(alAt(rname, 1) == 109) &&
			(alAt(rname, 2) == 109) &&
			(alAt(rname, 3) == 49)) {
			c4 := alAt(rname, 4)
			if ((c4 >= 48) && (c4 <= 53)) {
				return alWrap((10 + alWrap((c4 - 48))))
			} else {
				return -1
			}
		} else {
			return -1
		}
	}
}

// Retag an XMM register location of a 32-byte vector vreg as "ymmN" so parallel copies move all 256 bits; a
// 256-bit vector is never spilled (its 16-byte slots cannot hold it), so any other location fails closed.
func xaBeX64YmmLoc(loc any) any {
	xid := xaBeX64XmmId(loc)
	if (xid >= 0) {
		return alCat("ymm", alStr(xid))
	} else {
		panic(alCat("x64 SIMD: 256-bit vector not register-resident at a block edge: ", formatSexp(loc)))
	}
}

// Frame descriptor:
// (vec 'x64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
//      stage-start saved-roots-regs saved-raw-offs raw-off-map
//      tmp0-off tmp1-off tmp2-off tmp3-off raw-sub total-frame-bytes vrep-m has-simd live-m
//      prof-fid prof-off alloca-base alloca-map
//      pos-after-prof top-used xloc-map fscan-fl tier2-out-bytes [xmm15-scratch-p])
// Frame accessor: whether the prologue emits a GC-scanned counted slot header.
func xaBeX64FrCountedP(fr any) any {
	return alVecRef(fr, 1)
}

// Frame accessor: whether the function omits push rbp / mov rbp, rsp completely.
func xaBeX64FrFramelessP(fr any) any {
	return alVecRef(fr, 2)
}

// Frame accessor: count of RA-assigned GC spill slots plus saved callee-root slots.
func xaBeX64FrNGcRa(fr any) any {
	return alVecRef(fr, 3)
}

// Frame accessor: peak GC-rooted call/closure/arena staging slots needed in this function.
func xaBeX64FrMaxStage(fr any) any {
	return alVecRef(fr, 4)
}

// Frame accessor: total GC-scanned qwords pushed below rbp (RA GC slots + staging slots).
func xaBeX64FrNTot(fr any) any {
	return alVecRef(fr, 5)
}

// Frame accessor: starting GC-slot index of the reusable call/closure staging area.
func xaBeX64FrStageStart(fr any) any {
	return alVecRef(fr, 6)
}

// Frame accessor: ordered list of callee-saved root GPR names preserved across the call.
func xaBeX64FrSavedRoots(fr any) any {
	return alVecRef(fr, 7)
}

// Frame accessor: (reg . rbp-disp) pairs for saving callee-saved roots in uncounted frames.
func xaBeX64FrSavedRawOffs(fr any) any {
	return alVecRef(fr, 8)
}

// Frame accessor: map from RA raw/SIMD spill slot index to negative rbp byte displacement.
func xaBeX64FrRawMap(fr any) any {
	return alVecRef(fr, 9)
}

// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp0.
func xaBeX64FrTmp0(fr any) any {
	return alVecRef(fr, 10)
}

// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp1.
func xaBeX64FrTmp1(fr any) any {
	return alVecRef(fr, 11)
}

// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp2.
func xaBeX64FrTmp2(fr any) any {
	return alVecRef(fr, 12)
}

// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp3.
func xaBeX64FrTmp3(fr any) any {
	return alVecRef(fr, 13)
}

// Frame accessor: bytes to subtract from rsp below the pushed GC header+slots.
func xaBeX64FrRawSub(fr any) any {
	return alVecRef(fr, 14)
}

// Frame accessor: total 16B-aligned frame bytes allocated below saved rbp.
func xaBeX64FrTotBytes(fr any) any {
	return alVecRef(fr, 15)
}

// Frame accessor: vreg id -> normalized representation (e.g. "simd", "f64", "val"), the MIR bridge's vector indexed by
// vreg id or a map; read it through xa-air-ra-vrep-get.
func xaBeX64FrVrepM(fr any) any {
	return alVecRef(fr, 16)
}

// Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte XMM save/restore.
func xaBeX64FrHasSimd(fr any) any {
	return alVecRef(fr, 17)
}

// Frame accessor: set of vreg ids with non-negative live intervals (filters dead defs/params).
func xaBeX64FrLiveM(fr any) any {
	return alVecRef(fr, 18)
}

// Frame accessor: numeric profiler function id from (prof-fid N), or nil when unprofiled.
func xaBeX64FrProfFid(fr any) any {
	return alVecRef(fr, 19)
}

// Frame accessor: rbp offset of the 8-byte RDTSC entry timestamp slot when profiling is enabled.
func xaBeX64FrProfOff(fr any) any {
	return alVecRef(fr, 20)
}

// Frame accessor: lowest negative rbp displacement anchoring l.alloca raw stack buffers.
func xaBeX64FrAllocaBase(fr any) any {
	return alVecRef(fr, 21)
}

// Frame accessor: map from l.alloca destination vreg name to byte offset from alloca-base.
func xaBeX64FrAllocaMap(fr any) any {
	return alVecRef(fr, 22)
}

// Frame accessor: frame byte offset immediately after the optional profiler timestamp slot.
func xaBeX64FrPosAfterProf(fr any) any {
	return alVecRef(fr, 23)
}

// Frame accessor: total bytes occupied by GC header and slots above the raw frame area.
func xaBeX64FrTopUsed(fr any) any {
	return alVecRef(fr, 24)
}

// Frame accessor: pre-resolved concrete x86-64 operands, a vector indexed by vreg id (xa-be-x64-build-xloc-vec) or an
// AIR vreg name -> operand map; read them through xa-be-x64-vreg-loc.
func xaBeX64FrXlocMap(fr any) any {
	return alVecRef(fr, 25)
}

// Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
// frame trimming and compaction never shrink it.
func xaBeX64FrTier2OutBytes(fr any) any {
	if (alLen(fr) > 27) {
		return alVecRef(fr, 27)
	} else {
		return 0
	}
}

// Test whether an AIR attribute list carries a truthy boolean flag (bare or (key val)).
func xaBeX64AttrFlagP(attrs any, key any) any {
	h := xaAirVGetAttr(attrs, key)
	if (h == nil) {
		return xaAirVHasAttrP(attrs, key)
	} else {
		return (!(alTail(h) == nil))
	}
}

// True when operand `op` is a vreg defined by `l.shl x k` with a constant 3 <= k < 64: its low three bits are
// already zero, so an `l.fix.word` tag mask on it is a no-op.
func xaBeX64OpShl3P(op any, airFn any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		ve := xaAirVValEntry(xaAirVOpArg1(op), xaAirFnValtbl(airFn))
		if ((ve == nil) ||
			(!(alEqual(alStr(nth(5, ve)), "l.shl"))) ||
			(!(numberp(nth(3, ve)))) ||
			(!(numberp(nth(4, ve)))) ||
			(nth(3, ve) < 0) ||
			(nth(4, ve) < 0) ||
			(nth(3, ve) >= xaAirVNblks(xaAirFnBlocks(airFn)))) {
			return nil
		} else {
			blk := xaAirVBlkAt(xaAirFnBlocks(airFn), nth(3, ve))
			insts := xaAirBlkInsts(blk)
			dins := func() any { if (nth(4, ve) < xaAirVNinsts(insts)) { return xaAirVInstAt(insts, nth(4, ve)) }; return nil }()
			dds := func() any { if (dins == nil) { return nil }; return xaAirInstDsts(dins) }()
			a := func() any { if (dins == nil) { return nil }; return xaAirInstArgs(dins) }()
			return ((!(dins == nil)) &&
				alEqual(alStr(xaAirInstOp(dins)), "l.shl") &&
				pairp(dds) &&
				(alTail(dds) == nil) &&
				alEqual(xaAirVDstName(alHead(dds)), xaAirVOpArg1(op)) &&
				alEqual(alStr(xaAirVDstType(alHead(dds))), "i64") &&
				pairp(a) &&
				pairp(alTail(a)) &&
				alEq(xaAirVOpTag(nth(1, a)), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(nth(1, a))) &&
				(xaAirVOpArg1(nth(1, a)) >= 3) &&
				(xaAirVOpArg1(nth(1, a)) < 64))
		}
	}
}

// Verify all switch arm keys are fixnum-sized integers and find their [min, max] bounds.
func xaBeX64SwitchJtblScan(arms any, scrutValP any, mn any, mx any, n any) any {
	if (arms == nil) {
		return []any{n, mn, mx}
	} else {
		key := xaAirVOpArg1(alHead(arms))
		if ((!numberp(key)) || f64p(key) || (!alTruthy(xaBeX64FixnumFits(key)))) {
			return nil
		} else {
			nmn := func() any { if ((mn == nil) || (key < mn)) { return key }; return mn }()
			nmx := func() any { if ((mx == nil) || (key > mx)) { return key }; return mx }()
			return xaBeX64SwitchJtblScan(alTail(arms), scrutValP, nmn, nmx, alWrap((n + 1)))
		}
	}
}

// Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
func xaBeX64SwitchJtblInfoFn(airFn any, args any, valtbl any) any {
	return xaBeLeafNojtJinfo(xaBeLeafNojtP(airFn), xaBeX64SwitchJtblInfo(args, valtbl))
}

// Decide whether a switch terminator qualifies for dense jump-table lowering
// (>=4 integer arms, span <= 256, density <= 2*n + 8) and extract its dispatch descriptor.
func xaBeX64SwitchJtblInfo(args any, valtbl any) any {
	if (!pairp(args)) {
		return nil
	} else {
		opScrut := alHead(args)
		sty := xaAirVOpType(opScrut, valtbl)
		scrutValP := xaAirVTypeIsP(sty, "val")
		revRest := reverse(alTail(args))
		defBref := alHead(revRest)
		arms := reverse(alTail(revRest))
		sc := xaBeX64SwitchJtblScan(arms, scrutValP, nil, nil, 0)
		if (sc == nil) {
			return nil
		} else {
			n := nth(0, sc)
			mn := nth(1, sc)
			mx := nth(2, sc)
			span := ((mx - mn) + 1)
			if ((n >= 4) && (span > 0) && (span <= 256) && (span <= (alWrap((2 * n)) + 8))) {
				return []any{opScrut, scrutValP, mn, span, arms, defBref}
			} else {
				return nil
			}
		}
	}
}

// Survey raw spill slots and SIMD reps together. Cache each assigned location in reverse vreg order,
// using RA's dense allocation when available and its id-keyed map for the unchecked/legacy path.
// local
func xaBeX64ScanRawSlots(vregs any, i any, n any, locMap any, locVec any, simdM any, maxIdx any, hasSimd any, locs any) any {
	if (i >= n) {
		return []any{simdM, maxIdx, locs, hasSimd}
	} else {
		vr := alVecRef(vregs, i)
		simdP := alEqual(xaAirRaVregRep(vr), "simd")
		loc := func() any { if alTruthy(locVec) { return alVecRef(locVec, i) }; return alGet(locMap, xaAirRaVregId(vr)) }()
		if alTruthy(xaAirRaRawSlotP(loc)) {
			sidx := nth(1, loc)
			nmax := func() any { if (sidx > maxIdx) { return sidx }; return maxIdx }()
			nsm := func() any { if alTruthy(simdP) { return alPut(simdM, sidx, true) }; return simdM }()
			return xaBeX64ScanRawSlots(
				vregs,
				alWrap((i + 1)),
				n,
				locMap,
				locVec,
				nsm,
				nmax,
				alOr(hasSimd, func() any { return simdP }),
				alCons(loc, locs),
			)
		} else {
			return xaBeX64ScanRawSlots(
				vregs,
				alWrap((i + 1)),
				n,
				locMap,
				locVec,
				simdM,
				maxIdx,
				alOr(hasSimd, func() any { return simdP }),
				alCons(loc, locs),
			)
		}
	}
}

// Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
func xaBeX64SplitRawSlots(i int64, maxIdx int64, simdM any, s16Acc XaBeX64I64List, s8Acc XaBeX64I64List) struct{ Head XaBeX64I64List; Tail XaBeX64I64List } {
	if (i > maxIdx) {
		return struct{ Head XaBeX64I64List; Tail XaBeX64I64List }{Head: reverse(s16Acc), Tail: reverse(s8Acc)}
	} else if alHas(simdM, i) {
		return xaBeX64SplitRawSlots(alWrap((i + 1)), maxIdx, simdM, alCons(i, s16Acc), s8Acc)
	} else {
		return xaBeX64SplitRawSlots(alWrap((i + 1)), maxIdx, simdM, s16Acc, alCons(i, s8Acc))
	}
}

// Assign 16-byte-aligned negative rbp offsets to each SIMD raw spill slot.
func xaBeX64Map16bSlots(slots XaBeX64I64List, basePos int64, m XaBeX64SlotMap) XaBeX64SlotMap {
	if (slots == nil) {
		return m
	} else {
		npos := alWrap((basePos + 16))
		return xaBeX64Map16bSlots(alTail(slots), npos, alPut(m, alHead(slots), alWrap((0 - npos))))
	}
}

// Assign 8-byte negative rbp offsets to each scalar raw spill slot.
func xaBeX64Map8bSlots(slots XaBeX64I64List, basePos int64, m XaBeX64SlotMap) XaBeX64SlotMap {
	if (slots == nil) {
		return m
	} else {
		npos := alWrap((basePos + 8))
		return xaBeX64Map8bSlots(alTail(slots), npos, alPut(m, alHead(slots), alWrap((0 - npos))))
	}
}

// Unwrap RA saved-root entries into a plain list of callee-saved GPR names.
func xaBeX64ExtractRootRegs(savedRoots any, acc XaBeX64StrList) XaBeX64StrList {
	if (savedRoots == nil) {
		return reverse(acc)
	} else {
		it := alHead(savedRoots)
		r := func() any { if pairp(it) { return alTail(it) }; return it }()
		return xaBeX64ExtractRootRegs(alTail(savedRoots), alCons(r, acc))
	}
}

// Assign 8-byte negative rbp save offsets for callee-saved roots in uncounted frames.
func xaBeX64MapSavedRegs(regs XaBeX64StrList, basePos int64, acc XaBeX64RegOffList) XaBeX64RegOffList {
	if (regs == nil) {
		return reverse(acc)
	} else {
		npos := alWrap((basePos + 8))
		return xaBeX64MapSavedRegs(alTail(regs), npos, alCons(alCons(alHead(regs), alWrap((0 - npos))), acc))
	}
}

// Scan uncounted `(reg-name . rbp-off)` pairs to collect qword slot indices `q12`/`q13` (`(-off)/8` in 2..6).
// local
func xaBeX64NhrHdrScan(pairs any, q12 any, q13 any) any {
	if (pairs == nil) {
		if ((q12 == 0) && (q13 == 0)) {
			return 0
		} else {
			return (1515870720 | (alWrap(alShl(q12, 4)) | q13))
		}
	} else {
		p := alHead(pairs)
		rn := alHead(p)
		q := alShr(alWrap((0 - alTail(p))), 3)
		if alEqual(rn, "r12") {
			if ((q >= 2) && (q <= 6)) {
				return xaBeX64NhrHdrScan(alTail(pairs), q, q13)
			} else {
				panic("x64: r12 save slot out of compact no-heap-regs range")
			}
		} else if alEqual(rn, "r13") {
			if ((q >= 2) && (q <= 6)) {
				return xaBeX64NhrHdrScan(alTail(pairs), q12, q)
			} else {
				panic("x64: r13 save slot out of compact no-heap-regs range")
			}
		} else {
			return xaBeX64NhrHdrScan(alTail(pairs), q12, q13)
		}
	}
}

// Compute the uncounted `[rbp - 8]` header immediate: `0` normally, or `0x5A5A5A00 | (q12 << 4) | q13` when `r12`/`r13`
// are saved (skipped by GC since `>= 65536`; walked and cleared by `rt_restore_heap_regs` on error traps).
func xaBeX64NhrHdrTag(savedRawOffs any) any {
	return xaBeX64NhrHdrScan(savedRawOffs, 0, 0)
}

// True when a register name list contains either nursery heap register (`r12` or `r13`).
// local
func xaBeX64HasHeapRegP(regs any) any {
	if (regs == nil) {
		return nil
	} else if (alEqual(alHead(regs), "r12") || alEqual(alHead(regs), "r13")) {
		return true
	} else {
		return xaBeX64HasHeapRegP(alTail(regs))
	}
}

// Count GPR versus FP/SIMD function parameters to detect SysV register overflow (>6 GPR or >8 XMM).
func xaBeX64CountParamsKinds(params any, gcnt int64, fcnt int64) XaBeX64I64Pair {
	if (params == nil) {
		return alCons(gcnt, fcnt)
	} else {
		pty := xaAirVParamType(alHead(params))
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (pty == nil) { return "val" }; return pty }()))
		if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
			return xaBeX64CountParamsKinds(alTail(params), gcnt, alWrap((fcnt + 1)))
		} else {
			return xaBeX64CountParamsKinds(alTail(params), alWrap((gcnt + 1)), fcnt)
		}
	}
}

// Count GPR versus FP/SIMD call arguments to detect extra-arg staging needs.
func xaBeX64CountArgsKinds(args any, gcnt int64, fcnt int64, valtbl any) XaBeX64I64Pair {
	if (args == nil) {
		return alCons(gcnt, fcnt)
	} else {
		oty := xaAirVOpType(alHead(args), valtbl)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (oty == nil) { return "val" }; return oty }()))
		if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
			return xaBeX64CountArgsKinds(alTail(args), gcnt, alWrap((fcnt + 1)), valtbl)
		} else {
			return xaBeX64CountArgsKinds(alTail(args), alWrap((gcnt + 1)), fcnt, valtbl)
		}
	}
}

// Return true if a call's arguments exceed x86-64's 6 GPR or 8 XMM argument registers.
func xaBeX64ExtraArgsNeedP(args any, valtbl any) any {
	kc := xaBeX64CountArgsKinds(args, 0, 0, valtbl)
	return ((alHead(kc) > 6) || (alTail(kc) > 8))
}

// Check whether a resolved parallel-copy sequence touches frame-relative scratch slots.
func xaBeX64MovsNeedTmpP(movs any) any {
	if (movs == nil) {
		return nil
	} else if alTruthy(func() any {
		d := nth(1, alHead(movs))
		s := nth(2, alHead(movs))
		return ((pairp(d) &&
				(alEq(alHead(d), alSym("scratch-slot")) ||
					alEq(alHead(d), alSym("fp-tmp")) ||
					alEq(alHead(d), alSym("fp-tmp2")) ||
					alEq(alHead(d), alSym("simd-tmp")) ||
					alEq(alHead(d), alSym("simd-tmp2")) ||
					alEq(alHead(d), alSym("ymm-tmp")))) ||
			(pairp(s) &&
				(alEq(alHead(s), alSym("scratch-slot")) ||
					alEq(alHead(s), alSym("fp-tmp")) ||
					alEq(alHead(s), alSym("fp-tmp2")) ||
					alEq(alHead(s), alSym("simd-tmp")) ||
					alEq(alHead(s), alSym("simd-tmp2")) ||
					alEq(alHead(s), alSym("ymm-tmp")))))
	}()) {
		return true
	} else {
		return xaBeX64MovsNeedTmpP(alTail(movs))
	}
}

// Check whether any RA-generated parallel copy in the function requires frame scratch slots.
func xaBeX64ParcopiesNeedTmpP(pcs any) any {
	if (pcs == nil) {
		return nil
	} else if alTruthy(xaBeX64MovsNeedTmpP(nth(2, alHead(pcs)))) {
		return true
	} else {
		return xaBeX64ParcopiesNeedTmpP(alTail(pcs))
	}
}

// Scan all blocks to determine if any instruction or terminator can invoke a runtime/callee
// (disqualifying frameless leaf emission).
func xaBeX64FnHasAnyCallP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		ni := xaAirVNinsts(insts)
		term := xaAirBlkTerm(blk)
		tmOp := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		if (alTruthy(xaBeX64InstsHaveCallP(insts, 0, ni)) ||
			alEqual(tmOp, "tailcall.clo") ||
			alEqual(tmOp, "tailcall.rt") ||
			alEqual(tmOp, "h.catch-ret") ||
			(alEqual(tmOp, "trap") &&
				pairp(xaAirTermArgs(term)) &&
				alEqual(alStr(xaAirVOpArg1(alHead(xaAirTermArgs(term)))), "user"))) {
			return true
		} else {
			return xaBeX64FnHasAnyCallP(blks, alWrap((i + 1)), n)
		}
	}
}

// Check whether a block's instruction vector contains any call, allocation, WB, arena, catch, or memset op.
func xaBeX64InstsHaveCallP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call") ||
			alEqual(op, "call.u") ||
			alEqual(op, "call.clo") ||
			alEqual(op, "call.rt") ||
			alEqual(op, "call.ext") ||
			alEqual(op, "call.ext.raw") ||
			alEqual(op, "h.mv.call") ||
			alEqual(op, "l.alloc") ||
			alEqual(op, "l.alloc.fill") ||
			alEqual(op, "l.store.wb") ||
			alEqual(op, "h.arena.enter") ||
			alEqual(op, "h.arena.exit") ||
			alEqual(op, "h.catch.enter") ||
			alEqual(op, "l.memset") ||
			(alEqual(op, "h.clo.new") && (xaListLen(args) > 1))) {
			return true
		} else {
			return xaBeX64InstsHaveCallP(insts, alWrap((i + 1)), n)
		}
	}
}

// Compute how many GC-rooted staging qwords one instruction needs across a safepoint
// (closure/variadic argv, multi-value arena exit, closure env capture, or alloc.fill).
func xaBeX64InstStageNeed(ins any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
		return xaBeX64Max2(0, alWrap((xaListLen(args) - 1)))
	} else if alEqual(op, "call.rt") {
		rtName := xaAirVCalleeName(args)
		if (stringp(rtName) && alTruthy(xaBeX64RtVariadicP(rtName))) {
			return xaBeX64Max2(0, alWrap((xaListLen(args) - 1)))
		} else {
			return 0
		}
	} else if alEqual(op, "h.arena.exit") {
		if (xaListLen(dsts) > 1) {
			return xaListLen(args)
		} else {
			return 0
		}
	} else if (alEqual(op, "h.clo.new") && (xaListLen(args) > 1)) {
		return xaListLen(args)
	} else if alEqual(op, "l.alloc.fill") {
		return 1
	} else {
		return 0
	}
}

// Compute GC-rooted staging qwords required by tailcall.clo, variadic tailcall.rt, or user trap.
func xaBeX64TermStageNeed(term any) any {
	if (term == nil) {
		return 0
	} else {
		op := alStr(xaAirTermOp(term))
		args := xaAirTermArgs(term)
		if alEqual(op, "tailcall.clo") {
			return xaBeX64Max2(0, alWrap((xaListLen(args) - 1)))
		} else if alEqual(op, "tailcall.rt") {
			rtName := xaAirVCalleeName(args)
			if (stringp(rtName) && alTruthy(xaBeX64RtVariadicP(rtName))) {
				return xaBeX64Max2(0, alWrap((xaListLen(args) - 1)))
			} else {
				return 0
			}
		} else if alEqual(op, "trap") {
			if (pairp(args) && alEqual(alStr(xaAirVOpArg1(alHead(args))), "user")) {
				return xaBeX64Max2(0, alWrap((xaListLen(args) - 1)))
			} else {
				return 0
			}
		} else {
			return 0
		}
	}
}

// Compute the maximum staging slot requirement across a single block's instructions.
func xaBeX64BlkMaxStage(insts any, i any, n any, mx any) any {
	if (i >= n) {
		return mx
	} else {
		need := xaBeX64InstStageNeed(xaAirVInstAt(insts, i))
		return xaBeX64BlkMaxStage(insts, alWrap((i + 1)), n, xaBeX64Max2(mx, need))
	}
}

// True when `l.cpu.has` arguments `args` name `avx2-fma`, which lowers to one load of a cached runtime flag (no CPUID,
// so no fixed-register clobbers and no rbx save slot).
func xaBeX64CpuHasFlagP(args any) any {
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				pairp(alHead(args)),
				func() any {
					return alAnd(
						stringp(xaAirVOpArg1(alHead(args))),
						func() any {
							return func() any {
								f := stringDowncase(xaAirVOpArg1(alHead(args)))
								return (alEqual(f, "avx2-fma") || alEqual(f, "f16c") || alEqual(f, "sse41"))
							}()
						},
					)
				},
			)
		},
	)
}

// Conservatively detect instructions whose lowering may spill a register to [rbp+tmp0..tmp3].
func xaBeX64InstMayUseTmpP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	return (alEqual(op, "l.bswap") ||
		alEqual(op, "l.rotr32") ||
		(alEqual(op, "l.cpu.has") && (!alTruthy(xaBeX64CpuHasFlagP(xaAirInstArgs(ins))))) ||
		alEqual(op, "l.fence") ||
		alEqual(op, "l.sys") ||
		alEqual(op, "l.xchg") ||
		alEqual(op, "l.xadd") ||
		alEqual(op, "l.cas") ||
		alEqual(op, "l.fma") ||
		alEqual(op, "l.fmsub") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc") ||
		alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fmin") ||
		alEqual(op, "l.fmax") ||
		alEqual(op, "l.fcmp") ||
		alEqual(op, "l.cvt.i64.f64") ||
		alEqual(op, "l.cvt.f64.i64") ||
		alEqual(op, "l.cvt.f32.f64") ||
		alEqual(op, "l.cvt.f64.f32") ||
		alEqual(op, "l.add.ovf") ||
		alEqual(op, "l.sub.ovf") ||
		alEqual(op, "l.mul.ovf") ||
		alEqual(op, "l.add.c") ||
		alEqual(op, "l.sub.c") ||
		alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.tc.load") ||
		alEqual(op, "l.tc.store") ||
		alEqual(op, "v.load") ||
		alEqual(op, "v.store") ||
		alEqual(op, "v.add") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.min") ||
		alEqual(op, "v.max") ||
		alEqual(op, "v.div") ||
		alEqual(op, "v.sqrt") ||
		alEqual(op, "v.fma") ||
		alEqual(op, "v.cmpeq") ||
		alEqual(op, "v.cmpgt") ||
		alEqual(op, "v.movemask") ||
		alEqual(op, "v.broadcast") ||
		alEqual(op, "v.pack") ||
		alEqual(op, "v.packh") ||
		alEqual(op, "v.reduce") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge"))
}

// Conservatively detect terminators (multi-arg tailcalls, jump-table switches, MV ret)
// that may require rbp-relative scratch slots.
func xaBeX64TermMayUseTmpP(tm any, valtbl any, nojt any) any {
	if (tm == nil) {
		return nil
	} else {
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		return alOr(
			alAnd(
				(alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return func() any {
								kc := xaBeX64CountArgsKinds(alTail(args), 0, 0, valtbl)
								return ((alHead(kc) > 6) || (alTail(kc) >= 2))
							}()
						},
					)
				},
			),
			func() any {
				return ((alEqual(op, "switch") &&
						pairp(args) &&
						((!(alEq(xaAirVOpTag(alHead(args)), alSym("var")))) ||
							(!(xaBeLeafNojtJinfo(nojt, xaBeX64SwitchJtblInfo(args, valtbl)) == nil)))) ||
					(alEqual(op, "ret") && (xaListLen(args) > 1)))
			},
		)
	}
}

// Check whether any instruction in a block may use frame scratch slots.
func xaBeX64BlkUsesTmpP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaBeX64InstMayUseTmpP(xaAirVInstAt(insts, i))) {
		return true
	} else {
		return xaBeX64BlkUsesTmpP(insts, alWrap((i + 1)), n)
	}
}

// Check whether any block or terminator in a function may require rbp-relative scratch slots (nojt: a `leaf-nojt` fn,
// whose small switches lower without jump tables; see xa-be-x64-switch-jtbl-info-fn).
func xaBeX64FnUsesTmpP(blks any, i any, n any, valtbl any, nojt any) any {
	if (i >= n) {
		return nil
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		if (alTruthy(xaBeX64BlkUsesTmpP(insts, 0, xaAirVNinsts(insts))) ||
			alTruthy(xaBeX64TermMayUseTmpP(xaAirBlkTerm(blk), valtbl, nojt))) {
			return true
		} else {
			return xaBeX64FnUsesTmpP(blks, alWrap((i + 1)), n, valtbl, nojt)
		}
	}
}

// Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
func xaBeX64FnMaxStage(blks any, i any, n any, mx any) any {
	if (i >= n) {
		return mx
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		m1 := xaBeX64BlkMaxStage(insts, 0, xaAirVNinsts(insts), mx)
		m2 := xaBeX64TermStageNeed(xaAirBlkTerm(blk))
		return xaBeX64FnMaxStage(blks, alWrap((i + 1)), n, xaBeX64Max2(m1, m2))
	}
}

// Single-pass scan for (cons max-stage flags) over a block's instructions;
// flags bits: 1=has-call, 2=has-alloca, 4=has-fp-get, 8=has-switch.
func xaBeX64ScanBlkFrame(insts any, i any, n any, mx any, fl any) any {
	if (i >= n) {
		return alCons(mx, fl)
	} else {
		ins := xaAirVInstAt(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any {
			if stringp(op0) {
				return op0
			} else if symbolp(op0) {
				return alStr(op0)
			} else {
				return alStr(op0)
			}
		}()
		c0 := func() any { if (alLen(op) > 0) { return alAt(op, 0) }; return 0 }()
		if (c0 == 108) {
			c2 := func() any { if (alLen(op) > 2) { return alAt(op, 2) }; return 0 }()
			if (c2 == 97) {
				if alEqual(op, "l.alloc.fill") {
					return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, xaBeX64Max2(mx, 1), (fl | 1))
				} else if alEqual(op, "l.alloc") {
					return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, (fl | 1))
				} else if alEqual(op, "l.alloca") {
					return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, (fl | 2))
				} else {
					return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, fl)
				}
			} else if ((c2 == 115) && alEqual(op, "l.store.wb")) {
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, (fl | 1))
			} else if ((c2 == 109) && alEqual(op, "l.memset")) {
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, (fl | 1))
			} else if ((c2 == 102) && alEqual(op, "l.fp.get")) {
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, (fl | 4))
			} else {
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, fl)
			}
		} else if (c0 == 99) {
			need := func() any {
				if alEqual(op, "call.clo") {
					return xaBeX64Max2(0, alWrap((xaListLen(xaAirInstArgs(ins)) - 1)))
				} else if alEqual(op, "call.rt") {
					args := xaAirInstArgs(ins)
					rtName := xaAirVCalleeName(args)
					if (stringp(rtName) && alTruthy(xaBeX64RtVariadicP(rtName))) {
						return xaBeX64Max2(0, alWrap((xaListLen(args) - 1)))
					} else {
						return 0
					}
				} else {
					return 0
				}
			}()
			return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, xaBeX64Max2(mx, need), (fl | 1))
		} else if (c0 == 104) {
			if alEqual(op, "h.mv.call") {
				need := xaBeX64Max2(0, alWrap((xaListLen(xaAirInstArgs(ins)) - 1)))
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, xaBeX64Max2(mx, need), (fl | 1))
			} else if alEqual(op, "h.arena.exit") {
				need := func() any { if (xaListLen(xaAirInstDsts(ins)) > 1) { return xaListLen(xaAirInstArgs(ins)) }; return 0 }()
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, xaBeX64Max2(mx, need), (fl | 1))
			} else if alEqual(op, "h.clo.new") {
				na := xaListLen(xaAirInstArgs(ins))
				if (na > 1) {
					return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, xaBeX64Max2(mx, na), (fl | 1))
				} else {
					return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, fl)
				}
			} else if (alEqual(op, "h.arena.enter") || alEqual(op, "h.catch.enter")) {
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, (fl | 1))
			} else {
				return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, fl)
			}
		} else {
			return xaBeX64ScanBlkFrame(insts, alWrap((i + 1)), n, mx, fl)
		}
	}
}

// Single-pass function scan returning (cons max-stage flags) with bits 1=call, 2=alloca, 4=fp.get, 8=switch.
func xaBeX64ScanFnFrame(blks any, i any, n any, mx any, fl any) any {
	if (i >= n) {
		return alCons(mx, fl)
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		r1 := xaBeX64ScanBlkFrame(insts, 0, xaAirVNinsts(insts), mx, fl)
		mx1 := alHead(r1)
		fl1 := alTail(r1)
		term := xaAirBlkTerm(blk)
		if (term == nil) {
			return xaBeX64ScanFnFrame(blks, alWrap((i + 1)), n, mx1, fl1)
		} else {
			tmOp0 := xaAirTermOp(term)
			tmOp := func() any {
				if stringp(tmOp0) {
					return tmOp0
				} else if symbolp(tmOp0) {
					return alStr(tmOp0)
				} else {
					return alStr(tmOp0)
				}
			}()
			c0 := func() any { if (alLen(tmOp) > 0) { return alAt(tmOp, 0) }; return 0 }()
			if (c0 == 116) {
				targs := xaAirTermArgs(term)
				tneed := xaBeX64TermStageNeed(term)
				thc := (alEqual(tmOp, "tailcall.clo") ||
					alEqual(tmOp, "tailcall.rt") ||
					(alEqual(tmOp, "trap") && pairp(targs) && alEqual(alStr(xaAirVOpArg1(alHead(targs))), "user")))
				tdtc := (alEqual(tmOp, "tailcall") || alEqual(tmOp, "tailcall.u"))
				fl2 := func() any { if alTruthy(thc) { return (fl1 | 1) }; return fl1 }()
				fl3 := func() any { if alTruthy(tdtc) { return (fl2 | 16) }; return fl2 }()
				return xaBeX64ScanFnFrame(blks, alWrap((i + 1)), n, xaBeX64Max2(mx1, tneed), fl3)
			} else if ((c0 == 115) && alEqual(tmOp, "switch")) {
				return xaBeX64ScanFnFrame(blks, alWrap((i + 1)), n, mx1, (fl1 | 8))
			} else if ((c0 == 104) && alEqual(tmOp, "h.catch-ret")) {
				return xaBeX64ScanFnFrame(blks, alWrap((i + 1)), n, mx1, (fl1 | 1))
			} else {
				return xaBeX64ScanFnFrame(blks, alWrap((i + 1)), n, mx1, fl1)
			}
		}
	}
}

// Concrete x86-64 operand of RA location `loc` for vreg record `vr` (nil when it has none here, so
// `xa-be-x64-vreg-loc` falls back to its checked slow path).
func xaBeX64XlocOfLoc(loc any, vr any, rmap1 any, tmp0 any, tmp1 any) any {
	if stringp(loc) {
		gid := xaBeX64GprId(loc)
		if (gid >= 0) {
			return alCons(alSym("gpr"), gid)
		} else {
			xid := xaBeX64XmmId(loc)
			if (xid >= 0) {
				return alCons(alSym("xmm"), xid)
			} else {
				return nil
			}
		}
	} else if pairp(loc) {
		tag := alHead(loc)
		if alEq(tag, alSym("gc-slot")) {
			return alCons(alSym("mem"), alWrap((-16 - alWrap((8 * nth(1, loc))))))
		} else if alEq(tag, alSym("raw-slot")) {
			off := alGet(rmap1, nth(1, loc))
			if (off == nil) {
				return nil
			} else {
				return alCons(func() any { if alEqual(xaAirRaVregRep(vr), "simd") { return alSym("mem-simd") }; return alSym("mem") }(), off)
			}
		} else if alEq(tag, alSym("simd-slot")) {
			off := alGet(rmap1, nth(1, loc))
			if (off == nil) {
				return nil
			} else {
				return alCons(alSym("mem-simd"), off)
			}
		} else if alEq(tag, alSym("scratch-slot")) {
			return alCons(alSym("mem"), tmp0)
		} else if alEq(tag, alSym("fp-tmp")) {
			return alCons(alSym("mem-16tmp"), tmp0)
		} else if alEq(tag, alSym("fp-tmp2")) {
			return alCons(alSym("mem-16tmp"), tmp1)
		} else if alEq(tag, alSym("simd-tmp")) {
			return alCons(alSym("mem-simd"), tmp0)
		} else if alEq(tag, alSym("simd-tmp2")) {
			return alCons(alSym("mem-simd"), tmp1)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pre-resolve every allocated vreg's concrete x86-64 operand into a single `vname -> xloc` map once per function
// (the fallback form of `xa-be-x64-build-xloc-vec` for vreg tables whose ids are not their indices).
func xaBeX64BuildXlocMap(vregs any, i any, n any, locMap any, rmap1 any, tmp0 any, tmp1 any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		vr := alVecRef(vregs, i)
		vid := xaAirRaVregId(vr)
		loc := alGet(locMap, vid)
		if (loc == nil) {
			return xaBeX64BuildXlocMap(vregs, alWrap((i + 1)), n, locMap, rmap1, tmp0, tmp1, acc)
		} else {
			xloc := xaBeX64XlocOfLoc(loc, vr, rmap1, tmp0, tmp1)
			nacc := func() any { if (xloc == nil) { return acc }; return alPut(acc, xaAirRaVregName(vr), xloc) }()
			return xaBeX64BuildXlocMap(vregs, alWrap((i + 1)), n, locMap, rmap1, tmp0, tmp1, nacc)
		}
	}
}

// Resolve the reverse-order allocation list into forward vreg order without a list reversal.
// Sparse vreg ids keep the existing name-keyed fallback.
// local
func xaBeX64BuildXlocVec(vregs any, i any, locs any, rmap1 any, tmp0 any, tmp1 any, acc any) any {
	if (i < 0) {
		return xaAirListToVec(acc)
	} else {
		vr := alVecRef(vregs, i)
		vid := xaAirRaVregId(vr)
		if (!(numberp(vid) && (vid == i))) {
			return nil
		} else {
			loc := alHead(locs)
			return xaBeX64BuildXlocVec(
				vregs,
				alWrap((i - 1)),
				alTail(locs),
				rmap1,
				tmp0,
				tmp1,
				alCons(func() any { if (loc == nil) { return nil }; return xaBeX64XlocOfLoc(loc, vr, rmap1, tmp0, tmp1) }(), acc),
			)
		}
	}
}

// Compute the complete x86-64 stack frame layout (counted vs uncounted vs frameless,
// GC header/slots, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area).
func xaBeX64BuildFrameOpts(airFn any, mfn any, raRes any, vrepM any, framelessMode any) any {
	blks := xaAirFnBlocks(airFn)
	nb := xaAirVNblks(blks)
	valtbl := xaAirFnValtbl(airFn)
	vregs := xaAirRaMfnVregs(mfn)
	nv := alLen(vregs)
	locMap := xaAirRaResLocMap(raRes)
	raCounted := xaAirRaResCountedP(raRes)
	raNgc := xaAirRaResNGcSlots(raRes)
	fscan := xaBeX64ScanFnFrame(blks, 0, nb, 0, 0)
	maxStage := alHead(fscan)
	fscanFl := alTail(fscan)
	hasCall := (!((fscanFl & 1) == 0))
	liveM := xaBeX64LiveVids(xaAirRaIvinfoIvs(xaAirRaResIvinfo(raRes)), nv)
	pcTmp := xaBeX64ParcopiesNeedTmpP(xaAirRaResParcopies(raRes))
	savedRoots := xaBeX64ExtractRootRegs(xaAirRaResSavedRoots(raRes), nil)
	kRoots := xaListLen(savedRoots)
	effCounted := alOr(raCounted, func() any { return (maxStage > 0) })
	_nhrChk := func() any { if (alTruthy(effCounted) && alTruthy(xaBeX64HasHeapRegP(savedRoots))) { return func() any { panic("x64: r12/r13 cannot be allocated in a counted GC frame") }() }; return nil }()
	effNgcRa := func() any { if alTruthy(effCounted) { return func() any { if alTruthy(raCounted) { return raNgc }; return kRoots }() }; return 0 }()
	nTot := func() any { if alTruthy(effCounted) { return alWrap((effNgcRa + maxStage)) }; return 0 }()
	stageStart := effNgcRa
	rscan := xaBeX64ScanRawSlots(vregs, 0, nv, locMap, xaAirRaResLocVec(raRes), map[any]any{}, -1, nil, nil)
	hasSimd := alVecRef(rscan, 3)
	simdM := alVecRef(rscan, 0)
	maxRawIdx := xaBeX64PlanMaxRaw(xaAirRaResSavePlan(raRes), alVecRef(rscan, 1))
	hasRaw := (maxRawIdx >= 0)
	profH := xaAirVGetAttr(xaAirFnAttrs(airFn), "prof-fid")
	profFid := func() any { if ((!(profH == nil)) && numberp(alTail(profH))) { return alTail(profH) }; return nil }()
	allocaScan := func() any { if ((fscanFl & 2) == 0) { return alCons(0, map[any]any{}) }; return xaAirRaScanAllocas(airFn) }()
	totalAllocaBytes := alHead(allocaScan)
	allocaOffsMap := alTail(allocaScan)
	hasAlloca := (totalAllocaBytes > 0)
	hasMvExtras := (xaListLen(xaAirFnRets(airFn)) > 4)
	isrP := xaAirVHasAttrP(xaAirFnAttrs(airFn), "isr")
	t2Out := xaBeX64Tier2OutBytes(airFn)
	canFramelessBase := ((!alTruthy(effCounted)) &&
		(t2Out == 0) &&
		(!alTruthy(xaBeX64Tier2InP(airFn))) &&
		(!alTruthy(isrP)) &&
		(!alTruthy(hasCall)) &&
		(savedRoots == nil) &&
		(!alTruthy(hasRaw)) &&
		(profFid == nil) &&
		(!alTruthy(hasAlloca)) &&
		(!alTruthy(hasMvExtras)))
	framelessP := func() any {
		if alEq(framelessMode, alSym("force-frame")) {
			return nil
		} else if alEq(framelessMode, alSym("try-frameless")) {
			return alAnd(canFramelessBase, func() any { return (!alTruthy(pcTmp)) })
		} else {
			return alAnd(
				canFramelessBase,
				func() any {
					return alAnd(
						(!alTruthy(pcTmp)),
						func() any {
							return alAnd(
								(!alTruthy(hasSimd)),
								func() any {
									return alAnd(
										func() any {
											pk := xaBeX64CountParamsKinds(xaAirFnParams(airFn), 0, 0)
											return ((alHead(pk) <= 6) && (alTail(pk) < 2))
										}(),
										func() any {
											return (!(alTruthy(xaBeX64FnUsesTmpP(blks, 0, nb, valtbl, xaBeLeafNojtP(airFn)))))
										},
									)
								},
							)
						},
					)
				},
			)
		}
	}()
	rsplit := func() any { if alTruthy(hasRaw) { return xaBeX64SplitRawSlots(0, maxRawIdx, simdM, nil, nil) }; return alCons(nil, nil) }()
	s16 := alHead(rsplit)
	s8 := alTail(rsplit)
	n16 := xaListLen(s16)
	n8 := xaListLen(s8)
	topUsed := alWrap((8 * alWrap((1 + nTot))))
	savedRawRegs := func() any {
		if alTruthy(effCounted) {
			return nil
		} else if alTruthy(isrP) {
			return xaAppendFast(savedRoots, []any{"rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11"})
		} else {
			return savedRoots
		}
	}()
	nSavedRaw := xaListLen(savedRawRegs)
	savedRawOffs := xaBeX64MapSavedRegs(savedRawRegs, topUsed, nil)
	posAfterSaved := alWrap((topUsed + alWrap((8 * nSavedRaw))))
	posAfter16 := func() any {
		if (n16 > 0) {
			first16 := xaBeX64AlignUp(posAfterSaved, 16)
			return alWrap((first16 + alWrap((16 * n16))))
		} else {
			return posAfterSaved
		}
	}()
	rmap0 := func() any { if (n16 > 0) { return xaBeX64Map16bSlots(s16, xaBeX64AlignUp(posAfterSaved, 16), map[any]any{}) }; return map[any]any{} }()
	rmap1 := xaBeX64Map8bSlots(s8, posAfter16, rmap0)
	posAfter8 := alWrap((posAfter16 + alWrap((8 * n8))))
	profOff := func() any { if (profFid == nil) { return 0 }; return alWrap((0 - alWrap((posAfter8 + 8)))) }()
	posAfterProf := func() any { if (profFid == nil) { return posAfter8 }; return alWrap((posAfter8 + 8)) }()
	tmpBase := xaBeX64AlignUp(posAfterProf, 16)
	tmp0Off := alWrap((0 - alWrap((tmpBase + 16))))
	tmp1Off := alWrap((0 - alWrap((tmpBase + 32))))
	tmp2Off := alWrap((0 - alWrap((tmpBase + 48))))
	tmp3Off := alWrap((0 - alWrap((tmpBase + 64))))
	allocaStartPos := xaBeX64AlignUp(alWrap((tmpBase + 64)), 16)
	allocaEndPos := xaBeX64AlignUp(alWrap((allocaStartPos + totalAllocaBytes)), 16)
	allocaBaseRbpOff := func() any { if alTruthy(hasAlloca) { return alWrap((0 - allocaEndPos)) }; return 0 }()
	totalBelow := func() any {
		if alTruthy(framelessP) {
			return 0
		} else if alTruthy(hasAlloca) {
			return alWrap((allocaEndPos + t2Out))
		} else {
			return alWrap((xaBeX64AlignUp(alWrap((tmpBase + 64)), 16) + t2Out))
		}
	}()
	rawSub := func() any { if alTruthy(framelessP) { return 0 }; return alWrap((totalBelow - topUsed)) }()
	xlocV := xaBeX64BuildXlocVec(vregs, alWrap((nv - 1)), alVecRef(rscan, 2), rmap1, tmp0Off, tmp1Off, nil)
	xlocMap := func() any { if (xlocV == nil) { return xaBeX64BuildXlocMap(vregs, 0, nv, locMap, rmap1, tmp0Off, tmp1Off, map[any]any{}) }; return xlocV }()
	return []any{
		alSym("x64-frame"),
		effCounted,
		framelessP,
		effNgcRa,
		maxStage,
		nTot,
		stageStart,
		savedRoots,
		savedRawOffs,
		rmap1,
		tmp0Off,
		tmp1Off,
		tmp2Off,
		tmp3Off,
		rawSub,
		totalBelow,
		vrepM,
		hasSimd,
		liveM,
		profFid,
		profOff,
		allocaBaseRbpOff,
		allocaOffsMap,
		posAfterProf,
		topUsed,
		xlocMap,
		fscanFl,
		t2Out,
	}
}

// Build the default x86-64 frame descriptor using conservative frameless eligibility.
func xaBeX64BuildFrame(airFn any, mfn any, raRes any, vrepM any) any {
	return xaBeX64BuildFrameOpts(airFn, mfn, raRes, vrepM, nil)
}

// Convert RA loc -> concrete x64 operand:
// (cons 'gpr id) | (cons 'xmm id) | (cons 'mem off) | (cons 'mem-simd off) | (cons 'mem-16tmp off)
func xaBeX64ResolveLocTyped(loc any, simdP any, fr any) any {
	if stringp(loc) {
		gid := xaBeX64GprId(loc)
		if (gid >= 0) {
			return alCons(alSym("gpr"), gid)
		} else {
			xid := xaBeX64XmmId(loc)
			if (xid >= 0) {
				return alCons(alSym("xmm"), xid)
			} else {
				yid := xaBeX64YmmId(loc)
				if (yid >= 0) {
					return alCons(alSym("ymm"), yid)
				} else {
					panic(alCat("Unknown x64 register: ", loc))
				}
			}
		}
	} else if pairp(loc) {
		tag := alHead(loc)
		if alEq(tag, alSym("gc-slot")) {
			return alCons(alSym("mem"), alWrap((-16 - alWrap((8 * nth(1, loc))))))
		} else if alEq(tag, alSym("raw-slot")) {
			off := alGet(xaBeX64FrRawMap(fr), nth(1, loc))
			if (off == nil) {
				panic(alCat("Missing raw-slot offset: ", alStr(nth(1, loc))))
			} else {
				return alCons(func() any { if alTruthy(simdP) { return alSym("mem-simd") }; return alSym("mem") }(), off)
			}
		} else if alEq(tag, alSym("simd-slot")) {
			off := alGet(xaBeX64FrRawMap(fr), nth(1, loc))
			if (off == nil) {
				panic(alCat("Missing simd-slot offset: ", alStr(nth(1, loc))))
			} else {
				return alCons(alSym("mem-simd"), off)
			}
		} else if alEq(tag, alSym("scratch-slot")) {
			return alCons(alSym("mem"), xaBeX64FrTmp0(fr))
		} else if alEq(tag, alSym("fp-tmp")) {
			return alCons(alSym("mem-16tmp"), xaBeX64FrTmp0(fr))
		} else if alEq(tag, alSym("fp-tmp2")) {
			return alCons(alSym("mem-16tmp"), xaBeX64FrTmp1(fr))
		} else if alEq(tag, alSym("simd-tmp")) {
			return alCons(alSym("mem-simd"), xaBeX64FrTmp0(fr))
		} else if alEq(tag, alSym("simd-tmp2")) {
			return alCons(alSym("mem-simd"), xaBeX64FrTmp1(fr))
		} else if alEq(tag, alSym("ymm-tmp")) {
			return alCons(alSym("mem-ymm"), xaBeX64FrTmp3(fr))
		} else {
			panic(alCat("Unsupported loc: ", formatSexp(loc)))
		}
	} else {
		panic(alCat("Invalid loc: ", formatSexp(loc)))
	}
}

// Resolve an RA location to a non-SIMD concrete x86-64 operand (gpr, xmm, or rbp-relative mem).
func xaBeX64ResolveLoc(loc any, fr any) any {
	return xaBeX64ResolveLocTyped(loc, nil, fr)
}

// Compute the rbp displacement for counted GC slot s: -16 - 8*s (below saved rbp and slot-count header).
func xaBeX64GcSlotOff(s any) any {
	return alWrap((-16 - alWrap((8 * s))))
}

// Compute the rbp displacement for reusable GC staging slot idx.
func xaBeX64StageSlotOff(fr any, idx any) any {
	return xaBeX64GcSlotOff(alWrap((xaBeX64FrStageStart(fr) + idx)))
}

// Return the lowest rbp displacement of a reversed-order staged argv array so [argv + 8*j] ascends.
func xaBeX64StageArgvOff(fr any, argc any) any {
	return xaBeX64GcSlotOff(alWrap((xaBeX64FrStageStart(fr) + alWrap((argc - 1)))))
}

// State threaded through codegen:
// (list acc cold-acc cmod)
// Prepend one x86-64 IR instruction onto the hot code accumulator in codegen state.
func xaBeX64Emit(ins any, st any) any {
	return alCons(alCons(ins, alHead(st)), alTail(st))
}

// Prepend `ins` onto the hot code accumulator only when `p` holds (an optional step of an `->>` emission chain).
func xaBeX64EmitIf(p any, ins any, st any) any {
	if alTruthy(p) {
		return xaBeX64Emit(ins, st)
	} else {
		return st
	}
}

// Prepend one x86-64 IR instruction onto the out-of-line cold code accumulator.
func xaBeX64EmitCold(ins any, st any) any {
	return []any{nth(0, st), alCons(ins, nth(1, st)), nth(2, st)}
}

// Allocate a fresh local code label from the module state while preserving accumulators.
func xaBeX64NewLbl(pfx any, st any) any {
	lp := xaCmodLabel(pfx, nth(2, st))
	return alCons(alHead(lp), []any{nth(0, st), nth(1, st), alTail(lp)})
}

// Extract the hardware GPR id (0..15) from a resolved operand, or -1 if memory/XMM.
func xaBeX64OpGprId(xloc any) any {
	if (pairp(xloc) && alEq(alHead(xloc), alSym("gpr"))) {
		return alTail(xloc)
	} else {
		return -1
	}
}

// Extract the hardware XMM id (0..15) from a resolved operand, or -1 if memory/GPR.
func xaBeX64OpXmmId(xloc any) any {
	if (pairp(xloc) && alEq(alHead(xloc), alSym("xmm"))) {
		return alTail(xloc)
	} else {
		return -1
	}
}

// Return the first candidate register id not present in the forbidden set.
func xaBeX64PickTempLoop(cands XaBeX64I64List, forbid XaBeX64I64List) int64 {
	if (cands == nil) {
		return 0
	} else if alTruthy(xaBeX64InListP(alHead(cands), forbid)) {
		return xaBeX64PickTempLoop(alTail(cands), forbid)
	} else {
		return alHead(cands)
	}
}

// Pick a temporary GPR outside the forbidden list (preferring caller-saved regs) for save/restore use.
func xaBeX64PickGprTemp(forbid XaBeX64I64List) int64 {
	return xaBeX64PickTempLoop([]any{0, 1, 2, 6, 7, 8, 9, 10}, forbid)
}

// Pick a temporary XMM register outside the forbidden list from frame fr's candidate list: `(15 14 0 1 2 3)` for every
// frame except a Win64 leaf frame, whose list `(5 4 3 2 1 0)` (frame slot 29) keeps every pick volatile, so no Win64 leaf
// lowering ever names xmm6..xmm15 (docs/ALIEN-LEAF-CABI-DESIGN.md Section 3.6).
func xaBeX64PickXmmTemp(fr any, forbid XaBeX64I64List) int64 {
	return xaBeX64PickTempLoop(xaBeX64FrXmmCands(fr), forbid)
}

// XMM temporary candidate list of frame fr (slot 29 when present, else the shared `(15 14 0 1 2 3)`).
func xaBeX64FrXmmCands(fr any) XaBeX64I64List {
	if (vecp(fr) && (alLen(fr) > 29) && pairp(alVecRef(fr, 29))) {
		return alVecRef(fr, 29)
	} else {
		return []any{15, 14, 0, 1, 2, 3}
	}
}

// Frame fr with slot 29 set to the XMM temporary candidate list cands (fr unchanged when cands is nil).
func xaBeX64FrWithXmmCands(fr any, cands any) any {
	if ((cands == nil) || (!(alLen(fr) == 29))) {
		return fr
	} else {
		return xaAirListToVec(append(xaBeX64VecToList(fr), []any{cands}))
	}
}

// Emit a move loading a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand into a target GPR; a dead
// (nil) location is a no-op and any other location fails closed.
func xaBeX64LoadGpr(xloc any, reg any, st any) any {
	tag := func() any { if pairp(xloc) { return alHead(xloc) }; return nil }()
	val := func() any { if pairp(xloc) { return alTail(xloc) }; return nil }()
	if alEq(tag, alSym("gpr")) {
		if (val == reg) {
			return st
		} else {
			return xaBeX64Emit([]any{1, reg, val}, st)
		}
	} else if (alEq(tag, alSym("mem")) ||
		alEq(tag, alSym("mem-simd")) ||
		alEq(tag, alSym("mem-16tmp")) ||
		alEq(tag, alSym("mem-ymm"))) {
		return xaBeX64Emit([]any{2, reg, 5, val}, st)
	} else if alEq(tag, alSym("xmm")) {
		return xaBeX64Emit([]any{80, reg, val}, st)
	} else if (tag == nil) {
		return st
	} else {
		panic(alCat("x64: GPR load from unsupported location ", formatSexp(xloc)))
	}
}

// Emit a move storing a GPR value into a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand; a dead
// (nil) location is a no-op and any other location fails closed.
func xaBeX64StoreGpr(xloc any, reg any, st any) any {
	tag := func() any { if pairp(xloc) { return alHead(xloc) }; return nil }()
	val := func() any { if pairp(xloc) { return alTail(xloc) }; return nil }()
	if alEq(tag, alSym("gpr")) {
		if (val == reg) {
			return st
		} else {
			return xaBeX64Emit([]any{1, val, reg}, st)
		}
	} else if (alEq(tag, alSym("mem")) ||
		alEq(tag, alSym("mem-simd")) ||
		alEq(tag, alSym("mem-16tmp")) ||
		alEq(tag, alSym("mem-ymm"))) {
		return xaBeX64Emit([]any{3, 5, val, reg}, st)
	} else if alEq(tag, alSym("xmm")) {
		return xaBeX64Emit([]any{79, val, reg}, st)
	} else if (tag == nil) {
		return st
	} else {
		panic(alCat("x64: GPR store to unsupported location ", formatSexp(xloc)))
	}
}

// Load a resolved operand into an XMM register, copying all 128 bits with a register `movdqa` when the function
// uses SIMD (movsd only copies the low 64 bits; a stack round trip would sit on every loop-carried vector).
func xaBeX64LoadXmm(xloc any, xreg any, fr any, st any) any {
	tag := alHead(xloc)
	val := alTail(xloc)
	if alEq(tag, alSym("xmm")) {
		if (val == xreg) {
			return st
		} else if alTruthy(xaBeX64FrHasSimd(fr)) {
			return xaBeX64Emit([]any{152, xreg, val}, st)
		} else {
			return xaBeX64Emit([]any{94, xreg, val}, st)
		}
	} else if alEq(tag, alSym("mem")) {
		return xaBeX64Emit([]any{95, xreg, 5, val}, st)
	} else if (alEq(tag, alSym("mem-simd")) || alEq(tag, alSym("mem-16tmp"))) {
		return xaBeX64Emit([]any{97, xreg, 5, val}, st)
	} else if alEq(tag, alSym("gpr")) {
		return xaBeX64Emit([]any{79, xreg, val}, st)
	} else if (alEq(tag, alSym("ymm")) || alEq(tag, alSym("mem-ymm"))) {
		panic(alCat("x64 SIMD: 128-bit load from a 256-bit location ", formatSexp(xloc)))
	} else {
		return st
	}
}

// Construct a width-appropriate XMM save instruction (movups if SIMD is active, else movsd).
func xaBeX64XmmSaveIns(fr any, base any, disp any, xreg any) any {
	return []any{
		func() any { if alTruthy(xaBeX64FrHasSimd(fr)) { return 98 }; return 96 }(),
		base,
		disp,
		xreg,
	}
}

// Construct a width-appropriate XMM restore instruction (movups if SIMD is active, else movsd).
func xaBeX64XmmRestIns(fr any, xreg any, base any, disp any) any {
	return []any{
		func() any { if alTruthy(xaBeX64FrHasSimd(fr)) { return 97 }; return 95 }(),
		xreg,
		base,
		disp,
	}
}

// True when XMM `x` is the target's reserved FP scratch (`xmm15` on SysV and Android x86-64: the allocator never
// assigns it and no caller expects it preserved), so a lowering temporary there needs no save or restore.
func xaBeX64XmmFreeP(fr any, x any) any {
	return ((x == 15) && (alLen(fr) > 28) && (!(alVecRef(fr, 28) == nil)))
}

// Save XMM temporary `x` to `[base + disp]` before a lowering clobbers it, unless it is the free FP scratch.
func xaBeX64EmitXmmTmpSave(fr any, base any, disp any, x any, st any) any {
	if alTruthy(xaBeX64XmmFreeP(fr, x)) {
		return st
	} else {
		return xaBeX64Emit(xaBeX64XmmSaveIns(fr, base, disp, x), st)
	}
}

// Restore XMM temporary `x` from `[base + disp]` after a lowering clobbered it, unless it is the free FP scratch.
func xaBeX64EmitXmmTmpRest(fr any, x any, base any, disp any, st any) any {
	if alTruthy(xaBeX64XmmFreeP(fr, x)) {
		return st
	} else {
		return xaBeX64Emit(xaBeX64XmmRestIns(fr, x, base, disp), st)
	}
}

// Save XMM temporary `x` with explicit store opcode `op` (96 movsd, 98 movupd) unless it is the free FP scratch.
func xaBeX64EmitXmmTmpSaveOp(fr any, op any, disp any, x any, st any) any {
	if alTruthy(xaBeX64XmmFreeP(fr, x)) {
		return st
	} else {
		return xaBeX64Emit([]any{op, 5, disp, x}, st)
	}
}

// Restore XMM temporary `x` with explicit load opcode `op` (95 movsd, 97 movupd) unless it is the free FP scratch.
func xaBeX64EmitXmmTmpRestOp(fr any, op any, x any, disp any, st any) any {
	if alTruthy(xaBeX64XmmFreeP(fr, x)) {
		return st
	} else {
		return xaBeX64Emit([]any{op, x, 5, disp}, st)
	}
}

// Frame `fr` extended with slot 28: whether the RA target reserves `xmm15` as the free FP scratch (shorter
// hand-built frames are first padded with a nil `fscan-fl` and a 0 Tier-2 outgoing area).
func xaBeX64FrWithScratch(fr any, target any) any {
	if (alLen(fr) > 28) {
		return fr
	} else {
		pad := func() any {
			if (alLen(fr) == 26) {
				return []any{nil, 0}
			} else if (alLen(fr) == 27) {
				return []any{0}
			} else {
				return nil
			}
		}()
		return xaAirListToVec(append(xaBeX64VecToList(fr), append(pad, []any{xaAirRaTgtIsReservedP(target, "xmm15")})))
	}
}

// Store an XMM register into a resolved destination, preserving 128-bit SIMD lanes when active.
func xaBeX64StoreXmm(xloc any, xreg any, fr any, st any) any {
	tag := alHead(xloc)
	val := alTail(xloc)
	if alEq(tag, alSym("xmm")) {
		if (val == xreg) {
			return st
		} else if alTruthy(xaBeX64FrHasSimd(fr)) {
			tmp3 := xaBeX64FrTmp3(fr)
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{98, 5, tmp3, xreg}, __th_1)
			return xaBeX64Emit([]any{97, val, 5, tmp3}, __th_2)
		} else {
			return xaBeX64Emit([]any{94, val, xreg}, st)
		}
	} else if alEq(tag, alSym("mem")) {
		return xaBeX64Emit([]any{96, 5, val, xreg}, st)
	} else if (alEq(tag, alSym("mem-simd")) || alEq(tag, alSym("mem-16tmp"))) {
		return xaBeX64Emit([]any{98, 5, val, xreg}, st)
	} else if alEq(tag, alSym("gpr")) {
		return xaBeX64Emit([]any{80, val, xreg}, st)
	} else if (alEq(tag, alSym("ymm")) || alEq(tag, alSym("mem-ymm"))) {
		panic(alCat("x64 SIMD: 128-bit store to a 256-bit location ", formatSexp(xloc)))
	} else {
		return st
	}
}

// Narrow a widened 256-bit location to its 128-bit view: `ymm` -> `xmm` register, `mem-ymm` temp -> `mem-simd`.
func xaBeX64NarrowXloc(xloc any) any {
	if alEq(alHead(xloc), alSym("ymm")) {
		return alCons(alSym("xmm"), alTail(xloc))
	} else if alEq(alHead(xloc), alSym("mem-ymm")) {
		return alCons(alSym("mem-simd"), alTail(xloc))
	} else {
		return xloc
	}
}

// Emit a move between any two resolved x86-64 locations, routing mem-to-mem copies through
// unallocated scratch r11 (two 8-byte moves for 16-byte SIMD slots). 256-bit `ymm` registers move to each other
// (`vmovapd`) and to the 32-byte `mem-ymm` cycle temp (`vmovupd`); any other `ymm`/`mem-ymm` move is narrowed.
func xaBeX64MovXloc(dstXloc any, srcXloc any, fr any, st any) any {
	if alEqual(dstXloc, srcXloc) {
		return st
	} else {
		dt := alHead(dstXloc)
		dv := alTail(dstXloc)
		sT := alHead(srcXloc)
		sv := alTail(srcXloc)
		if (alEq(dt, alSym("ymm")) ||
			alEq(sT, alSym("ymm")) ||
			alEq(dt, alSym("mem-ymm")) ||
			alEq(sT, alSym("mem-ymm"))) {
			if (alEq(dt, alSym("ymm")) && alEq(sT, alSym("ymm"))) {
				return xaBeX64Emit([]any{164, dv, sv}, st)
			} else if (alEq(dt, alSym("ymm")) && alEq(sT, alSym("mem-ymm"))) {
				return xaBeX64Emit([]any{106, dv, 5, sv}, st)
			} else if (alEq(dt, alSym("mem-ymm")) && alEq(sT, alSym("ymm"))) {
				return xaBeX64Emit([]any{107, 5, dv, sv}, st)
			} else if (alEq(dt, alSym("mem-ymm")) && alEq(sT, alSym("mem-ymm"))) {
				panic("x64 SIMD: 256-bit cycle temp copied onto itself")
			} else {
				return xaBeX64MovXloc(xaBeX64NarrowXloc(dstXloc), xaBeX64NarrowXloc(srcXloc), fr, st)
			}
		} else if alEq(dt, alSym("gpr")) {
			return xaBeX64LoadGpr(srcXloc, dv, st)
		} else if alEq(sT, alSym("gpr")) {
			return xaBeX64StoreGpr(dstXloc, sv, st)
		} else if alEq(dt, alSym("xmm")) {
			return xaBeX64LoadXmm(srcXloc, dv, fr, st)
		} else if alEq(sT, alSym("xmm")) {
			return xaBeX64StoreXmm(dstXloc, sv, fr, st)
		} else if ((alEq(dt, alSym("mem-simd")) || alEq(dt, alSym("mem-16tmp"))) &&
			(alEq(sT, alSym("mem-simd")) || alEq(sT, alSym("mem-16tmp")))) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{2, 11, 5, sv}, __th_1)
			__th_3 := xaBeX64Emit([]any{3, 5, dv, 11}, __th_2)
			__th_4 := xaBeX64Emit([]any{2, 11, 5, alWrap((sv + 8))}, __th_3)
			return xaBeX64Emit([]any{3, 5, alWrap((dv + 8)), 11}, __th_4)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{2, 11, 5, sv}, __th_1)
			return xaBeX64Emit([]any{3, 5, dv, 11}, __th_2)
		}
	}
}

// Lower a cycle-free sequence of RA parallel-copy moves into concrete x86-64 instructions.
func xaBeX64EmitParcopyMovs(movs any, fr any, st any) any {
	if (movs == nil) {
		return st
	} else {
		m := alHead(movs)
		dloc := xaBeX64ResolveLoc(nth(1, m), fr)
		sloc := xaBeX64ResolveLoc(nth(2, m), fr)
		return xaBeX64EmitParcopyMovs(alTail(movs), fr, xaBeX64MovXloc(dloc, sloc, fr, st))
	}
}

// Allocate a parallel-safe, unique static data label prefixed with the module's object prefix.
func xaBeX64NewDataLbl(pfx any, st any) any {
	lp := xaCmodNextId(nth(2, st))
	cm1 := alTail(lp)
	return alCons(xaObjSym(pfx, alHead(lp), cm1), []any{nth(0, st), nth(1, st), cm1})
}

// Emit an 8B-aligned immutable static f64 heap box (header 4312 + raw bits) in .data
// and load its tag-5 pointer into reg.
func xaBeX64EmitStaticF64Box(bits any, reg any, st any) any {
	lp := xaBeX64NewDataLbl("xbx_df64_", st)
	lbl := alHead(lp)
	st1 := alTail(lp)
	__th_1 := func() any {
		__th_1 := nth(2, st1)
		__th_2 := xaCmodEmitData([]any{50}, __th_1)
		__th_3 := xaCmodEmitData([]any{0, lbl}, __th_2)
		__th_4 := xaCmodEmitData([]any{46, 4312}, __th_3)
		return xaCmodEmitData([]any{46, bits}, __th_4)
	}()
	__th_2 := []any{nth(0, st1), nth(1, st1), __th_1}
	__th_3 := xaBeX64Emit([]any{15, reg, lbl}, __th_2)
	return xaBeX64Emit([]any{11, reg, 5}, __th_3)
}

// Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
// 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
func xaBeX64EmitRawStrData(lbl any, payload any, cm any) any {
	n := alLen(payload)
	__th_1 := cm
	__th_2 := xaCmodEmitData([]any{50}, __th_1)
	__th_3 := xaCmodEmitData([]any{0, lbl}, __th_2)
	__th_4 := xaCmodEmitData([]any{48, payload}, __th_3)
	return xaCmodEmitData([]any{49, alWrap((xaBeX64AlignUp(alWrap((n + 1)), 8) - n))}, __th_4)
}

// Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-x64-load-const-reg and laid
// out from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
func xaBeX64RawStrAlignOkP(n any) any {
	if (n < 0) {
		return true
	} else {
		dm := alPut(map[any]any{}, "rs", []any{"raw", alSub("0123456789abcdefghijklmnopqrstuvwxyz", 0, n)})
		st := xaBeX64LoadConstReg([]any{alSym("imm-data"), "rs"}, 0, nil, dm, []any{nil, nil, xaCmodNew()})
		items := reverse(xaCmodXcmdata(nth(2, st)))
		p1 := xaPass1Loop(items, 3, 0, nil)
		li := nth(1, items)
		if ((alHead(li) == 0) &&
			(xaLookupLabel(nth(1, li), alTail(p1)) == 8) &&
			(alHead(p1) == alWrap((8 + xaBeX64AlignUp(alWrap((n + 1)), 8))))) {
			return xaBeX64RawStrAlignOkP(alWrap((n - 1)))
		} else {
			return nil
		}
	}
}

// Self-test helper: an xa-rt-data-bclo static closure record laid out from an odd offset must self-align to 8 (its
// tagged value is address + 4) and span exactly 40 bytes.
func xaBeX64BcloAlignOkP() any {
	p1 := xaPass1Loop(reverse(xaRtDataBclo("c", "f", 1, nil)), 3, 0, nil)
	return ((xaLookupLabel("c", alTail(p1)) == 8) && (alHead(p1) == 48))
}

// Pack a list of byte values little-endian into 64-bit data words in the module data section.
func xaBeX64EmitByteListData(xs any, cm any) any {
	if (xs == nil) {
		return cm
	} else {
		b0 := (alHead(xs) & 255)
		r1 := alTail(xs)
		b1 := func() any { if pairp(r1) { return (alHead(r1) & 255) }; return 0 }()
		r2 := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
		b2 := func() any { if pairp(r2) { return (alHead(r2) & 255) }; return 0 }()
		r3 := func() any { if pairp(r2) { return alTail(r2) }; return nil }()
		b3 := func() any { if pairp(r3) { return (alHead(r3) & 255) }; return 0 }()
		r4 := func() any { if pairp(r3) { return alTail(r3) }; return nil }()
		b4 := func() any { if pairp(r4) { return (alHead(r4) & 255) }; return 0 }()
		r5 := func() any { if pairp(r4) { return alTail(r4) }; return nil }()
		b5 := func() any { if pairp(r5) { return (alHead(r5) & 255) }; return 0 }()
		r6 := func() any { if pairp(r5) { return alTail(r5) }; return nil }()
		b6 := func() any { if pairp(r6) { return (alHead(r6) & 255) }; return 0 }()
		r7 := func() any { if pairp(r6) { return alTail(r6) }; return nil }()
		b7 := func() any { if pairp(r7) { return (alHead(r7) & 255) }; return 0 }()
		rest := func() any { if pairp(r7) { return alTail(r7) }; return nil }()
		lo32 := (b0 + ((b1 * 256) + ((b2 * 65536) + (b3 * 16777216))))
		hi32 := (b4 + ((b5 * 256) + ((b6 * 65536) + (b7 * 16777216))))
		qw := xaBeX64U64ToI64((lo32 + (hi32 * 4294967296)))
		return xaBeX64EmitByteListData(rest, xaCmodEmitData([]any{46, qw}, cm))
	}
}

// Emit a sequence of 64-bit integer words into the module data section.
func xaBeX64EmitI64ListData(xs any, cm any) any {
	if (xs == nil) {
		return cm
	} else {
		return xaBeX64EmitI64ListData(alTail(xs), xaCmodEmitData([]any{46, alHead(xs)}, cm))
	}
}

// Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
func xaBeX64EmitI32ListData(xs any, cm any) any {
	if (xs == nil) {
		return cm
	} else {
		w0 := alMod((alHead(xs) + 4294967296), 4294967296)
		w1 := func() any { if pairp(alTail(xs)) { return alMod((alHead(alTail(xs)) + 4294967296), 4294967296) }; return 0 }()
		rest := func() any { if pairp(alTail(xs)) { return alTail(alTail(xs)) }; return nil }()
		qw := xaBeX64U64ToI64((w0 + (w1 * 4294967296)))
		return xaBeX64EmitI32ListData(rest, xaCmodEmitData([]any{46, qw}, cm))
	}
}

// Tail-recursively convert a vector slice to a list.
func xaBeX64VecToListLoop[A any](v []A, i int64, n int64, acc []A) []A {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeX64VecToListLoop(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Normalize a compile-time vector or list datum into a plain list for static data emission.
func xaBeX64VecToList(v any) any {
	if vecp(v) {
		return xaBeX64VecToListLoop(v, 0, alLen(v), nil)
	} else {
		return v
	}
}

// Load constant operand into GPR `reg`, updating `cmod` in `st`
func xaBeX64LoadConstReg(op any, reg any, boxIntP any, dataMap any, st any) any {
	tag := xaAirVOpTag(op)
	a1 := xaAirVOpArg1(op)
	if alEq(tag, alSym("imm-nil")) {
		return xaBeX64Emit([]any{4, reg, 7}, st)
	} else if alEq(tag, alSym("imm-t")) {
		return xaBeX64Emit([]any{16, reg, "rt_val_t"}, st)
	} else if alEq(tag, alSym("imm-i")) {
		if alTruthy(boxIntP) {
			if alTruthy(xaBeX64FixnumFits(a1)) {
				return xaBeX64Emit([]any{4, reg, (a1 * 8)}, st)
			} else {
				pair := xaCmodInternBig(alStr(a1), nth(2, st))
				lbl := xaObjSym("xbig_", alHead(pair), alTail(pair))
				st1 := []any{nth(0, st), nth(1, st), alTail(pair)}
				return xaBeX64Emit([]any{16, reg, lbl}, st1)
			}
		} else {
			return xaBeX64Emit([]any{4, reg, a1}, st)
		}
	} else if alEq(tag, alSym("imm-sym")) {
		low := stringDowncase(a1)
		if alEqual(low, "t") {
			return xaBeX64Emit([]any{16, reg, "rt_val_t"}, st)
		} else {
			pair := xaCmodInternSym(low, nth(2, st))
			lbl := xaObjSym("xsym_", alHead(pair), alTail(pair))
			st1 := []any{nth(0, st), nth(1, st), alTail(pair)}
			return xaBeX64Emit([]any{16, reg, lbl}, st1)
		}
	} else if alEq(tag, alSym("imm-str")) {
		if (alLen(a1) == 0) {
			return xaBeX64Emit([]any{16, reg, "rt_val_empty_str"}, st)
		} else {
			pair := xaCmodInternStr(a1, nth(2, st))
			lbl := xaObjSym("xstr_", alHead(pair), alTail(pair))
			st1 := []any{nth(0, st), nth(1, st), alTail(pair)}
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{15, reg, lbl}, __th_1)
			return xaBeX64Emit([]any{11, reg, 2}, __th_2)
		}
	} else if alEq(tag, alSym("imm-f")) {
		spbits := xaBeX64FloatSpecialBits(a1)
		if (!(spbits == nil)) {
			if alTruthy(boxIntP) {
				return xaBeX64EmitStaticF64Box(spbits, reg, st)
			} else {
				return xaBeX64Emit([]any{4, reg, spbits}, st)
			}
		} else if alTruthy(xaAirHexImmP(a1)) {
			hbits := xaBeX64ParseHexI64(a1)
			if alTruthy(boxIntP) {
				return xaBeX64EmitStaticF64Box(hbits, reg, st)
			} else {
				return xaBeX64Emit([]any{4, reg, hbits}, st)
			}
		} else {
			fv := f64(a1)
			pair := xaCmodAddQuote(fv, nth(2, st))
			lbl := xaObjSym("xq_", alHead(pair), alTail(pair))
			st1 := []any{nth(0, st), nth(1, st), alTail(pair)}
			if alTruthy(boxIntP) {
				return xaBeX64Emit([]any{16, reg, lbl}, st1)
			} else {
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{16, reg, lbl}, __th_1)
				return xaBeX64Emit([]any{2, reg, reg, 3}, __th_2)
			}
		}
	} else if alEq(tag, alSym("imm-data")) {
		entry := func() any { if (dataMap == nil) { return nil }; return alGet(dataMap, a1) }()
		if (entry == nil) {
			return xaBeX64Emit([]any{4, reg, 7}, st)
		} else {
			kind := nth(0, entry)
			payload := nth(1, entry)
			if alEqual(kind, "string") {
				return xaBeX64LoadConstReg([]any{alSym("imm-str"), payload}, reg, boxIntP, dataMap, st)
			} else if alEqual(kind, "bytes") {
				if stringp(payload) {
					return xaBeX64LoadConstReg([]any{alSym("imm-str"), payload}, reg, boxIntP, dataMap, st)
				} else {
					lp := xaBeX64NewDataLbl("xbx_db_", st)
					lbl := alHead(lp)
					st1 := alTail(lp)
					bs := xaBeX64VecToList(payload)
					n := xaListLen(bs)
					aligned := xaBeX64AlignUp((17 + n), 8)
					hdr := (16 + (aligned * 256))
					cm0 := func() any {
						__th_1 := nth(2, st1)
						__th_2 := xaCmodEmitData([]any{50}, __th_1)
						__th_3 := xaCmodEmitData([]any{0, lbl}, __th_2)
						__th_4 := xaCmodEmitData([]any{46, hdr}, __th_3)
						__th_5 := xaCmodEmitData([]any{46, n}, __th_4)
						return xaBeX64EmitByteListData(bs, __th_5)
					}()
					cm1 := func() any { if (alMod(n, 8) == 0) { return xaCmodEmitData([]any{46, 0}, cm0) }; return cm0 }()
					__th_1 := []any{nth(0, st1), nth(1, st1), cm1}
					__th_2 := xaBeX64Emit([]any{15, reg, lbl}, __th_1)
					return xaBeX64Emit([]any{11, reg, 2}, __th_2)
				}
			} else if alEqual(kind, "raw") {
				if numberp(payload) {
					return xaBeX64Emit([]any{4, reg, payload}, st)
				} else if stringp(payload) {
					lp := xaBeX64NewDataLbl("xbx_dr_", st)
					lbl := alHead(lp)
					st1 := alTail(lp)
					cm1 := xaBeX64EmitRawStrData(lbl, payload, nth(2, st1))
					return xaBeX64Emit([]any{15, reg, lbl}, []any{nth(0, st1), nth(1, st1), cm1})
				} else if (pairp(payload) || vecp(payload)) {
					lp := xaBeX64NewDataLbl("xbx_dr_", st)
					lbl := alHead(lp)
					st1 := alTail(lp)
					bs := xaBeX64VecToList(payload)
					cm1 := xaBeX64EmitByteListData(
						bs,
						xaCmodEmitData([]any{0, lbl}, xaCmodEmitData([]any{50}, nth(2, st1))),
					)
					return xaBeX64Emit([]any{15, reg, lbl}, []any{nth(0, st1), nth(1, st1), cm1})
				} else {
					return xaBeX64Emit([]any{4, reg, 0}, st)
				}
			} else if alEqual(kind, "symbol") {
				return xaBeX64LoadConstReg([]any{alSym("imm-sym"), alStr(payload)}, reg, boxIntP, dataMap, st)
			} else if alEqual(kind, "bigint") {
				dec := func() any { if stringp(payload) { return payload }; return alStr(payload) }()
				pair := xaCmodInternBig(dec, nth(2, st))
				lbl := xaObjSym("xbig_", alHead(pair), alTail(pair))
				st1 := []any{nth(0, st), nth(1, st), alTail(pair)}
				return xaBeX64Emit([]any{16, reg, lbl}, st1)
			} else if alEqual(kind, "f64") {
				s := func() any { if f64p(payload) { return alStr(payload) }; return alStr(payload) }()
				if (f64p(payload) && (xaBeX64FloatSpecialBits(s) == nil)) {
					pair := xaBeX64DataQuote(kind, a1, payload, nth(2, st))
					lbl := xaObjSym("xq_", alHead(pair), alTail(pair))
					st1 := []any{nth(0, st), nth(1, st), alTail(pair)}
					if alTruthy(boxIntP) {
						return xaBeX64Emit([]any{16, reg, lbl}, st1)
					} else {
						__th_1 := st1
						__th_2 := xaBeX64Emit([]any{16, reg, lbl}, __th_1)
						return xaBeX64Emit([]any{2, reg, reg, 3}, __th_2)
					}
				} else {
					return xaBeX64LoadConstReg([]any{alSym("imm-f"), s}, reg, boxIntP, dataMap, st)
				}
			} else if (alEqual(kind, "u8-vec") || alEqual(kind, "i32-vec") || alEqual(kind, "i64-vec")) {
				lp := xaBeX64NewDataLbl("xbx_dtv_", st)
				lbl := alHead(lp)
				st1 := alTail(lp)
				xs := func() any { if (payload == nil) { return nil }; return xaBeX64VecToList(payload) }()
				n := xaListLen(xs)
				knum := func() any {
					if alEqual(kind, "u8-vec") {
						return 248
					} else if alEqual(kind, "i32-vec") {
						return 184
					} else {
						return 136
					}
				}()
				eb := func() any {
					if alEqual(kind, "u8-vec") {
						return 1
					} else if alEqual(kind, "i32-vec") {
						return 4
					} else {
						return 8
					}
				}()
				aligned := xaBeX64AlignUp((16 + (n * eb)), 8)
				hdr := (knum + (aligned * 256))
				cm1 := func() any {
					__th_1 := nth(2, st1)
					__th_2 := xaCmodEmitData([]any{50}, __th_1)
					__th_3 := xaCmodEmitData([]any{0, lbl}, __th_2)
					__th_4 := xaCmodEmitData([]any{46, hdr}, __th_3)
					return xaCmodEmitData([]any{46, n}, __th_4)
				}()
				__th_1 := func() any {
					if alEqual(kind, "u8-vec") {
						return xaBeX64EmitByteListData(xs, cm1)
					} else if alEqual(kind, "i32-vec") {
						return xaBeX64EmitI32ListData(xs, cm1)
					} else {
						return xaBeX64EmitI64ListData(xs, cm1)
					}
				}()
				__th_2 := []any{nth(0, st1), nth(1, st1), __th_1}
				__th_3 := xaBeX64Emit([]any{15, reg, lbl}, __th_2)
				return xaBeX64Emit([]any{11, reg, 5}, __th_3)
			} else if (alEqual(kind, "pair") || alEqual(kind, "vec") || alEqual(kind, "map")) {
				cm := nth(2, st)
				pair := xaBeX64DataQuote(kind, a1, payload, cm)
				lbl := xaObjSym("xq_", alHead(pair), alTail(pair))
				st1 := []any{nth(0, st), nth(1, st), alTail(pair)}
				return xaBeX64Emit([]any{16, reg, lbl}, st1)
			} else {
				return xaBeX64Emit([]any{4, reg, 7}, st)
			}
		}
	} else {
		return xaBeX64Emit([]any{4, reg, 7}, st)
	}
}

// Look up an AIR vreg's pre-resolved concrete x86-64 operand in O(1) (frame slot 25: the vreg-id-indexed vector of
// `xa-be-x64-build-xloc-vec`, or a `vname -> xloc` map), falling back to exact error diagnostics on a miss.
func xaBeX64VregLoc(vname any, locMap any, vmap any, fr any) any {
	xm := alAt(fr, 25)
	if vecp(xm) {
		vid := xaAirRaVmapGet(vmap, vname)
		xloc := func() any { if (numberp(vid) && (vid >= 0) && (vid < alLen(xm))) { return alVecRef(xm, vid) }; return nil }()
		if (xloc == nil) {
			return xaBeX64VregLocSlow(vname, vid, locMap, fr)
		} else {
			return xloc
		}
	} else {
		xloc := alGet(xm, vname)
		if (xloc == nil) {
			return xaBeX64VregLocSlow(vname, xaAirRaVmapGet(vmap, vname), locMap, fr)
		} else {
			return xloc
		}
	}
}

// Checked resolution of a vreg (`vid`: its id, nil when unknown) with no pre-resolved operand.
func xaBeX64VregLocSlow(vname any, vid any, locMap any, fr any) any {
	if (vid == nil) {
		panic(alCat("Unknown AIR vreg: ", vname))
	} else {
		loc := alGet(locMap, vid)
		if (loc == nil) {
			panic(alCat("Unallocated AIR vreg: ", vname))
		} else if stringp(loc) {
			gid := xaBeX64GprId(loc)
			if (gid >= 0) {
				return alCons(alSym("gpr"), gid)
			} else {
				xid := xaBeX64XmmId(loc)
				if (xid >= 0) {
					return alCons(alSym("xmm"), xid)
				} else {
					panic(alCat("Unknown x64 register: ", loc))
				}
			}
		} else {
			rep := xaAirRaVrepGet(xaBeX64FrVrepM(fr), vid)
			simdP := ((!(rep == nil)) && alEqual(rep, "simd"))
			return xaBeX64ResolveLocTyped(loc, simdP, fr)
		}
	}
}

// Load either a vreg or a constant AIR operand into a target GPR.
func xaBeX64LoadOpGpr(op any, reg any, locMap any, vmap any, fr any, boxIntP any, dataMap any, st any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaBeX64LoadGpr(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr), reg, st)
	} else {
		return xaBeX64LoadConstReg(op, reg, boxIntP, dataMap, st)
	}
}

// Load a vreg or constant AIR operand into an XMM register (routing immediates via r11 + movq).
func xaBeX64LoadOpXmm(op any, xreg any, locMap any, vmap any, fr any, dataMap any, st any) any {
	tag := xaAirVOpTag(op)
	if alEq(tag, alSym("var")) {
		return xaBeX64LoadXmm(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr), xreg, fr, st)
	} else {
		__th_1 := st
		__th_2 := xaBeX64LoadConstReg(op, 11, nil, dataMap, __th_1)
		return xaBeX64Emit([]any{79, xreg, 11}, __th_2)
	}
}

// Extract a sign-extended imm32 value for direct mov qword [mem], imm32 stores, or nil if unencodable.
func xaBeX64ConstI32IfOk(op any, boxIntP any, dataMap any) any {
	tag := xaAirVOpTag(op)
	a1 := xaAirVOpArg1(op)
	if alEq(tag, alSym("imm-nil")) {
		return 7
	} else if alEq(tag, alSym("imm-i")) {
		if alTruthy(boxIntP) {
			if alTruthy(xaBeX64FixnumFits(a1)) {
				v := (a1 * 8)
				if alTruthy(xaBeX64I32Fits(v)) {
					return v
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if alTruthy(xaBeX64I32Fits(a1)) {
			return a1
		} else {
			return nil
		}
	} else if alEq(tag, alSym("imm-data")) {
		entry := func() any { if (dataMap == nil) { return nil }; return alGet(dataMap, a1) }()
		if ((!(entry == nil)) &&
			alEqual(nth(0, entry), "raw") &&
			numberp(nth(1, entry)) &&
			alTruthy(xaBeX64I32Fits(nth(1, entry)))) {
			return nth(1, entry)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Materialize a constant AIR operand directly into a GPR or memory slot (using mov-mi64 when imm32 fits).
func xaBeX64StoreConstXloc(dstXloc any, op any, boxIntP any, dataMap any, st any) any {
	if alEq(alHead(dstXloc), alSym("gpr")) {
		return xaBeX64LoadConstReg(op, alTail(dstXloc), boxIntP, dataMap, st)
	} else {
		imm32 := func() any { if alEq(alHead(dstXloc), alSym("mem")) { return xaBeX64ConstI32IfOk(op, boxIntP, dataMap) }; return nil }()
		if (!(imm32 == nil)) {
			return xaBeX64Emit([]any{142, 5, alTail(dstXloc), imm32}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadConstReg(op, 11, boxIntP, dataMap, __th_1)
			return xaBeX64StoreGpr(dstXloc, 11, __th_2)
		}
	}
}

// Move any AIR operand (vreg or constant) into any resolved destination (GPR, XMM, or memory).
func xaBeX64MoveOpToXloc(dstXloc any, op any, locMap any, vmap any, fr any, boxIntP any, dataMap any, st any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		sloc := xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr)
		return xaBeX64MovXloc(dstXloc, sloc, fr, st)
	} else if alEq(alHead(dstXloc), alSym("xmm")) {
		return xaBeX64LoadOpXmm(op, alTail(dstXloc), locMap, vmap, fr, dataMap, st)
	} else {
		return xaBeX64StoreConstXloc(dstXloc, op, boxIntP, dataMap, st)
	}
}

// Decode low-level MIR constraints once: low 3 bits are the fixed-use family,
// 8 prefers tying the result to input zero, and 16/32 fix result zero to rax/rdx.
// local
func xaBeX64MirLConstraints(op any, c2 any) any {
	__xar_case_k := c2
	switch __xar_case_k {
	case 97:
		if (alEqual(op, "l.add") ||
			alEqual(op, "l.and") ||
			alEqual(op, "l.add.ovf") ||
			alEqual(op, "l.add.c")) {
			return 8
		} else {
			return 0
		}
	case 115:
		if alEqual(op, "l.sdiv") {
			return 17
		} else if alEqual(op, "l.srem") {
			return 33
		} else if alEqual(op, "l.sys") {
			return 21
		} else if (alEqual(op, "l.shl") || alEqual(op, "l.shr") || alEqual(op, "l.sar")) {
			return 10
		} else if (alEqual(op, "l.sub") || alEqual(op, "l.sub.ovf") || alEqual(op, "l.sub.c")) {
			return 8
		} else {
			return 0
		}
	case 117:
		if alEqual(op, "l.udiv") {
			return 17
		} else if (alEqual(op, "l.urem") || alEqual(op, "l.umulh")) {
			return 33
		} else {
			return 0
		}
	case 109:
		if alEqual(op, "l.mulh") {
			return 33
		} else if alEqual(op, "l.memcpy") {
			return 4
		} else {
			return 0
		}
	case 99:
		if alEqual(op, "l.cas") {
			return 19
		} else if alEqual(op, "l.cycles") {
			return 16
		} else {
			return 0
		}
	case 111:
		if alEqual(op, "l.or") {
			return 8
		} else {
			return 0
		}
	case 120:
		if alEqual(op, "l.xor") {
			return 8
		} else {
			return 0
		}
	case 102:
		if (alEqual(op, "l.fadd") ||
			alEqual(op, "l.fsub") ||
			alEqual(op, "l.fmul") ||
			alEqual(op, "l.fdiv") ||
			alEqual(op, "l.fmin") ||
			alEqual(op, "l.fmax")) {
			return 8
		} else {
			return 0
		}
	case 112:
		if alEqual(op, "l.ptr.add") {
			return 8
		} else {
			return 0
		}
	default:
		return 0
	}
}

// Cache the ABI register lists and GPR count for a fixed call or return's operand walk, plus the layout `lay` (call
// or function layout, nil for today's convention) at element 6 and `ret-p` (read FP results, not arguments) at 7.
// local
func xaBeX64MirCallUseCfg(target any, retP any, lay any) any {
	regs := func() any { if alTruthy(retP) { return xaAirRaTgtRets(target) }; return xaAirRaTgtArgs(target) }()
	return []any{0, regs, xaAirRaTgtFp(target), true, 2, xaListLen(regs), lay, retP}
}

// Fast path when an instruction has NO fixed-register operand constraints (90%+ of MIR instructions).
// When `has-fp-p` is nil, skips `vrep-m` lookup and 3 string comparisons per operand.
func xaBeX64MirAddUsesNofixedInt(rawArgs any, vmap any, acc any) any {
	if (rawArgs == nil) {
		return reverse(acc)
	} else {
		a := alHead(rawArgs)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return xaBeX64MirAddUsesNofixedInt(alTail(rawArgs), vmap, acc)
		} else {
			vid := xaAirRaVmapGet(vmap, xaAirVOpArg1(a))
			if (vid == nil) {
				return xaBeX64MirAddUsesNofixedInt(alTail(rawArgs), vmap, acc)
			} else {
				return xaBeX64MirAddUsesNofixedInt(alTail(rawArgs), vmap, alCons(xaAirRaMkUse(vid, alSym("any")), acc))
			}
		}
	}
}

// Fast path when an instruction has NO fixed-register operand constraints in a function with FP/SIMD vregs.
func xaBeX64MirAddUsesNofixed(rawArgs any, vmap any, vrepM any, acc any) any {
	if (rawArgs == nil) {
		return reverse(acc)
	} else {
		a := alHead(rawArgs)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return xaBeX64MirAddUsesNofixed(alTail(rawArgs), vmap, vrepM, acc)
		} else {
			vid := xaAirRaVmapGet(vmap, xaAirVOpArg1(a))
			if (vid == nil) {
				return xaBeX64MirAddUsesNofixed(alTail(rawArgs), vmap, vrepM, acc)
			} else {
				rep0 := xaAirRaVrepGet(vrepM, vid)
				con := func() any { if ((!(rep0 == nil)) && (alEqual(rep0, "f64") || alEqual(rep0, "f32") || alEqual(rep0, "simd"))) { return alSym("fp") }; return alSym("any") }()
				return xaBeX64MirAddUsesNofixed(alTail(rawArgs), vmap, vrepM, alCons(xaAirRaMkUse(vid, con), acc))
			}
		}
	}
}

// Detect whether any vreg in the function has FP or SIMD representation so integer-only functions skip vrep-m lookups.
func xaBeX64VregsHasFpP(vregs any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		rep := xaAirRaVregRep(alVecRef(vregs, i))
		if (alEqual(rep, "f64") || alEqual(rep, "f32") || alEqual(rep, "simd")) {
			return true
		} else {
			return xaBeX64VregsHasFpP(vregs, alWrap((i + 1)), n)
		}
	}
}

// Translate AIR operand uses into MIR RA use constraints (SysV call/ret regs, rax for div/mulh/cas,
// rcx for shifts, rdi/rsi/rdx for memcpy, Linux syscall regs), relaxing duplicate fixed uses of one vreg.
func xaBeX64MirAddUsesRaw(rawArgs any, rawIdx any, vmap any, vrepM any, ucfg any, gidx any, fidx any, fixedSeen any, acc any) any {
	if (rawArgs == nil) {
		return reverse(acc)
	} else {
		a := alHead(rawArgs)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return xaBeX64MirAddUsesRaw(
				alTail(rawArgs),
				alWrap((rawIdx + 1)),
				vmap,
				vrepM,
				ucfg,
				gidx,
				fidx,
				fixedSeen,
				acc,
			)
		} else {
			vid := xaAirRaVmapGet(vmap, xaAirVOpArg1(a))
			if (vid == nil) {
				return xaBeX64MirAddUsesRaw(
					alTail(rawArgs),
					alWrap((rawIdx + 1)),
					vmap,
					vrepM,
					ucfg,
					gidx,
					fidx,
					fixedSeen,
					acc,
				)
			} else {
				rep0 := func() any { if (vrepM == nil) { return nil }; return xaAirRaVrepGet(vrepM, vid) }()
				fpOrSimd := ((!(rep0 == nil)) && (alEqual(rep0, "f64") || alEqual(rep0, "f32") || alEqual(rep0, "simd")))
				ukind := nth(0, ucfg)
				targs := nth(1, ucfg)
				tfp := nth(2, ucfg)
				fixedCallP := nth(3, ucfg)
				casOldIdx := nth(4, ucfg)
				nTargs := nth(5, ucfg)
				conRaw := func() any {
					if alTruthy(fixedCallP) {
						if alTruthy(fpOrSimd) {
							if alTruthy(func() any { if alTruthy(nth(7, ucfg)) { return xaAirIntFpRetRegP(nth(6, ucfg), fidx) }; return xaAirIntFpArgRegP(nth(6, ucfg), fidx) }()) {
								return []any{alSym("fixed"), nth(fidx, tfp)}
							} else {
								return alSym("fp")
							}
						} else {
							if (gidx < nTargs) {
								return []any{alSym("fixed"), nth(gidx, targs)}
							} else {
								return alSym("any")
							}
						}
					} else if ((ukind == 1) && (rawIdx == 0)) {
						return []any{alSym("fixed"), "rax"}
					} else if ((ukind == 2) && (rawIdx == 1)) {
						return []any{alSym("fixed"), "rcx"}
					} else if ((ukind == 3) && (rawIdx == casOldIdx)) {
						return []any{alSym("fixed"), "rax"}
					} else if ((ukind == 4) && (rawIdx == 0)) {
						return []any{alSym("fixed"), "rdi"}
					} else if ((ukind == 4) && (rawIdx == 1)) {
						return []any{alSym("fixed"), "rsi"}
					} else if ((ukind == 4) && (rawIdx == 2)) {
						return []any{alSym("fixed"), "rdx"}
					} else if ((ukind == 5) && (rawIdx < 7)) {
						return []any{alSym("fixed"), nth(rawIdx, []any{"rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"})}
					} else if alTruthy(fpOrSimd) {
						return alSym("fp")
					} else {
						return alSym("any")
					}
				}()
				isFixed := (pairp(conRaw) && alEq(alHead(conRaw), alSym("fixed")))
				dupFixed := alAnd(isFixed, func() any { return ((!(fixedSeen == nil)) && alHas(fixedSeen, vid)) })
				con := func() any { if alTruthy(dupFixed) { return func() any { if alTruthy(fpOrSimd) { return alSym("fp") }; return alSym("any") }() }; return conRaw }()
				fseen1 := func() any { if (alTruthy(isFixed) && (!alTruthy(dupFixed))) { return alPut(func() any { if (fixedSeen == nil) { return map[any]any{} }; return fixedSeen }(), vid, true) }; return fixedSeen }()
				gidx1 := func() any { if (alTruthy(fixedCallP) && (!alTruthy(fpOrSimd))) { return alWrap((gidx + 1)) }; return gidx }()
				fidx1 := func() any { if (alTruthy(fixedCallP) && alTruthy(fpOrSimd)) { return alWrap((fidx + 1)) }; return fidx }()
				return xaBeX64MirAddUsesRaw(
					alTail(rawArgs),
					alWrap((rawIdx + 1)),
					vmap,
					vrepM,
					ucfg,
					gidx1,
					fidx1,
					fseen1,
					alCons(xaAirRaMkUse(vid, con), acc),
				)
			}
		}
	}
}

// Use index the destination of a SIMD op prefers to share (RA `tied` hint), or nil: `v.fma` accumulates into its
// addend (vfmadd231 dst = a*b + dst), 128-bit `v.add`/`v.mul`/`v.div`/`v.cmpeq` are 2-address SSE (dst op= src),
// and a `v.extract`/`v.widen`/`v.sqrt` reusing its dying source register needs no copy.
func xaBeX64MirVTieIdx(opstr any, rawArgs any, dsts any) any {
	if alEqual(opstr, "v.fma") {
		if ((xaListLen(rawArgs) == 3) &&
			alEq(xaAirVOpTag(nth(0, rawArgs)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, rawArgs)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, rawArgs)), alSym("var"))) {
			return 2
		} else {
			return nil
		}
	} else if (alEqual(opstr, "v.add") ||
		alEqual(opstr, "v.sub") ||
		alEqual(opstr, "v.mul") ||
		alEqual(opstr, "v.min") ||
		alEqual(opstr, "v.max") ||
		alEqual(opstr, "v.cmpeq") ||
		alEqual(opstr, "v.cmpgt") ||
		alEqual(opstr, "v.or") ||
		alEqual(opstr, "v.and") ||
		alEqual(opstr, "v.xor") ||
		alEqual(opstr, "v.div")) {
		if (pairp(rawArgs) &&
			alEq(xaAirVOpTag(alHead(rawArgs)), alSym("var")) &&
			pairp(dsts) &&
			(xaAirTypeBytes(xaAirVDstType(alHead(dsts))) <= 16)) {
			return 0
		} else {
			return nil
		}
	} else if (alEqual(opstr, "v.extract") ||
		alEqual(opstr, "v.widen") ||
		alEqual(opstr, "v.sqrt") ||
		alEqual(opstr, "v.pack") ||
		alEqual(opstr, "v.packh")) {
		src := func() any { if (pairp(rawArgs) && alEq(xaAirVOpTag(alHead(rawArgs)), alSym("imm-type"))) { return alTail(rawArgs) }; return rawArgs }()
		if (pairp(src) && alEq(xaAirVOpTag(alHead(src)), alSym("var"))) {
			return 0
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Fast-path def list builder for integer/val-only functions (no FP/SIMD vregs, skips vrep-m lookups).
func xaBeX64MirBuildDefsInt(dvids any, idx any, fixed0 any, trets any, nTrets any, callOrRet any, tied0Ok any, gidx any, acc any) any {
	if (dvids == nil) {
		return reverse(acc)
	} else {
		vid := alHead(dvids)
		con := func() any {
			if ((idx == 0) && (!(fixed0 == nil))) {
				return []any{alSym("fixed"), fixed0}
			} else if ((idx == 0) && alTruthy(tied0Ok)) {
				return []any{alSym("tied"), func() any { if numberp(tied0Ok) { return tied0Ok }; return 0 }()}
			} else if alTruthy(callOrRet) {
				if (gidx < nTrets) {
					return []any{alSym("fixed"), nth(gidx, trets)}
				} else {
					return alSym("any")
				}
			} else {
				return alSym("any")
			}
		}()
		gidx1 := func() any { if alTruthy(callOrRet) { return alWrap((gidx + 1)) }; return gidx }()
		return xaBeX64MirBuildDefsInt(
			alTail(dvids),
			alWrap((idx + 1)),
			fixed0,
			trets,
			nTrets,
			callOrRet,
			tied0Ok,
			gidx1,
			alCons(xaAirRaMkDef(vid, con), acc),
		)
	}
}

// Attach x86-64 RA definition constraints across both GPR and FP/SIMD vregs.
func xaBeX64MirBuildDefsLoop(dvids any, idx any, vrepM any, fixed0 any, trets any, nTrets any, tfp any, callOrRet any, tied0Ok any, gidx any, fidx any, acc any, lay any) any {
	if (vrepM == nil) {
		return xaBeX64MirBuildDefsInt(dvids, idx, fixed0, trets, nTrets, callOrRet, tied0Ok, gidx, acc)
	} else if (dvids == nil) {
		return reverse(acc)
	} else {
		vid := alHead(dvids)
		rep0 := xaAirRaVrepGet(vrepM, vid)
		fpOrSimd := ((!(rep0 == nil)) && (alEqual(rep0, "f64") || alEqual(rep0, "f32") || alEqual(rep0, "simd")))
		con := func() any {
			if ((idx == 0) && (!(fixed0 == nil))) {
				return []any{alSym("fixed"), fixed0}
			} else if ((idx == 0) && alTruthy(tied0Ok)) {
				return []any{alSym("tied"), func() any { if numberp(tied0Ok) { return tied0Ok }; return 0 }()}
			} else if alTruthy(callOrRet) {
				if alTruthy(fpOrSimd) {
					if alTruthy(xaAirIntFpRetRegP(lay, fidx)) {
						return []any{alSym("fixed"), nth(fidx, tfp)}
					} else {
						return alSym("fp")
					}
				} else {
					if (gidx < nTrets) {
						return []any{alSym("fixed"), nth(gidx, trets)}
					} else {
						return alSym("any")
					}
				}
			} else if alTruthy(fpOrSimd) {
				return alSym("fp")
			} else {
				return alSym("any")
			}
		}()
		gidx1 := func() any { if (alTruthy(callOrRet) && (!alTruthy(fpOrSimd))) { return alWrap((gidx + 1)) }; return gidx }()
		fidx1 := func() any { if (alTruthy(callOrRet) && alTruthy(fpOrSimd)) { return alWrap((fidx + 1)) }; return fidx }()
		return xaBeX64MirBuildDefsLoop(
			alTail(dvids),
			alWrap((idx + 1)),
			vrepM,
			fixed0,
			trets,
			nTrets,
			tfp,
			callOrRet,
			tied0Ok,
			gidx1,
			fidx1,
			alCons(xaAirRaMkDef(vid, con), acc),
			lay,
		)
	}
}

// Attach result ABI constraints for calls (from the result half of the call's layout `lay`, nil for today's
// convention), or default constraints for other non-l instructions.
// local
func xaBeX64MirBuildCallDefs(dvids any, vrepM any, target any, callP any, lay any) any {
	trets := func() any { if alTruthy(callP) { return xaAirRaTgtRets(target) }; return nil }()
	return xaBeX64MirBuildDefsLoop(
		dvids,
		0,
		vrepM,
		nil,
		trets,
		xaListLen(trets),
		func() any { if alTruthy(callP) { return xaAirRaTgtFp(target) }; return nil }(),
		callP,
		nil,
		0,
		0,
		nil,
		lay,
	)
}

// Lower one AIR instruction to an RA MIR instruction with exact safepoint/call/arena/catch
// flags, hardware clobber sets, and fixed/tied operand constraints.
func xaBeX64MirInst(ins any, vmap any, vrepM any, target any, allCallerClobs any) any {
	op0 := xaAirInstOp(ins)
	opstr := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	c0 := func() any { if (alLen(opstr) > 0) { return alAt(opstr, 0) }; return 0 }()
	return xaBeX64MirInstOp(ins, opstr, c0, vmap, vrepM, target, allCallerClobs, nil)
}

// Returns the x86-64 register clobber list for an `l.*` op with decoded constraint mask `con` (shared by MIR lowering and LSR).
func xaBeX64MirLClobbersCon(opstr any, c2 int64, con int64, rawArgs any, allCallerClobs any) any {
	ukind := (con & 7)
	if ((c2 == 97) && alEqual(opstr, "l.alloc")) {
		return []any{"rax", "rcx"}
	} else if (((c2 == 97) && alEqual(opstr, "l.alloc.fill")) ||
		((c2 == 115) && alEqual(opstr, "l.store.wb")) ||
		((c2 == 109) && alEqual(opstr, "l.memset"))) {
		return allCallerClobs
	} else if ((c2 == 105) && alEqual(opstr, "l.isa")) {
		return []any{"rax", "rcx", "rdx", "flags"}
	} else if ((c2 == 99) && alEqual(opstr, "l.cpu.has") && (!alTruthy(xaBeX64CpuHasFlagP(rawArgs)))) {
		return []any{"rax", "rcx", "rdx"}
	} else if ((ukind == 1) || (con == 16)) {
		return []any{"rax", "rdx"}
	} else if ((ukind == 2) &&
		pairp(alTail(rawArgs)) &&
		(!(alEq(xaAirVOpTag(alHead(alTail(rawArgs))), alSym("imm-i"))))) {
		return []any{"rcx"}
	} else if (ukind == 3) {
		return []any{"rax"}
	} else if (ukind == 4) {
		return []any{"rdi", "rsi", "rdx", "rcx"}
	} else if (ukind == 5) {
		return []any{"rax", "rcx", "r11", "rdi", "rsi", "rdx", "r10", "r8", "r9"}
	} else {
		return nil
	}
}

// Returns the x86-64 register clobber list for an `l.*` AIR-L instruction (delegates to `xa-be-x64-mir-l-clobbers-con`).
func xaBeX64MirLClobbers(opstr any, c2 int64, rawArgs any, allCallerClobs any) any {
	return xaBeX64MirLClobbersCon(opstr, c2, xaBeX64MirLConstraints(opstr, c2), rawArgs, allCallerClobs)
}

// Lower an instruction using the opcode already decoded by the MIR block walk.
// local
func xaBeX64MirInstOp(ins any, opstr any, c0 any, vmap any, vrepM any, target any, allCallerClobs any, nogcFns any) any {
	rawArgs := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	defVids := func() any {
		if (dsts == nil) {
			return nil
		} else if (alTail(dsts) == nil) {
			dv := xaAirRaVmapGet(vmap, xaAirVDstName(alHead(dsts)))
			if (dv == nil) {
				return nil
			} else {
				return []any{dv}
			}
		} else {
			return xaAirRaBridgeDstVids(dsts, vmap, nil)
		}
	}()
	if (c0 == 108) {
		c2 := func() any { if (alLen(opstr) > 2) { return alAt(opstr, 2) }; return 0 }()
		allocP := ((c2 == 97) && (alEqual(opstr, "l.alloc") || alEqual(opstr, "l.alloc.fill")))
		coldAllocP := alAnd(allocP, func() any { return alEqual(opstr, "l.alloc") })
		flags := func() any {
			if alTruthy(coldAllocP) {
				return 257
			} else if alTruthy(allocP) {
				return 1
			} else {
				return 0
			}
		}()
		con := xaBeX64MirLConstraints(opstr, c2)
		ukind := (con & 7)
		clobbers := xaBeX64MirLClobbersCon(opstr, c2, con, rawArgs, allCallerClobs)
		uses := func() any {
			if (ukind == 0) {
				if (vrepM == nil) {
					return xaBeX64MirAddUsesNofixedInt(rawArgs, vmap, nil)
				} else {
					return xaBeX64MirAddUsesNofixed(rawArgs, vmap, vrepM, nil)
				}
			} else {
				casOldIdx := func() any { if ((ukind == 3) && pairp(rawArgs) && alEq(xaAirVOpTag(alHead(rawArgs)), alSym("imm-type"))) { return 3 }; return 2 }()
				return xaBeX64MirAddUsesRaw(
					rawArgs,
					0,
					vmap,
					vrepM,
					[]any{ukind, nil, nil, nil, casOldIdx, 0},
					0,
					0,
					nil,
					nil,
				)
			}
		}()
		tied0Ok := alAnd(
			((con & 8) == 8),
			func() any {
				return alAnd(pairp(uses), func() any { return xaAirRaBridgeRawArg0VarP(rawArgs) })
			},
		)
		fixed0 := func() any {
			__xar_case_k := (con & 48)
			switch __xar_case_k {
			case 16:
				return "rax"
			case 32:
				return "rdx"
			default:
				return nil
			}
		}()
		defs := func() any {
			if (defVids == nil) {
				return nil
			} else if ((c2 == 99) && alEqual(opstr, "l.clo.self")) {
				return nil
			} else if ((vrepM == nil) && (alTail(defVids) == nil)) {
				return []any{
					xaAirRaMkDef(
						alHead(defVids),
						func() any {
							if (!(fixed0 == nil)) {
								return []any{alSym("fixed"), fixed0}
							} else if alTruthy(tied0Ok) {
								return []any{alSym("tied"), 0}
							} else {
								return alSym("any")
							}
						}(),
					),
				}
			} else {
				return xaBeX64MirBuildDefsLoop(defVids, 0, vrepM, fixed0, nil, 0, nil, nil, tied0Ok, 0, 0, nil, nil)
			}
		}()
		return xaAirRaMkMinst(opstr, uses, defs, clobbers, flags)
	} else if (c0 == 118) {
		uses := xaBeX64MirAddUsesNofixed(rawArgs, vmap, vrepM, nil)
		tie := func() any { if (pairp(uses) && pairp(defVids)) { return xaBeX64MirVTieIdx(opstr, rawArgs, xaAirInstDsts(ins)) }; return nil }()
		defs := func() any { if (defVids == nil) { return nil }; return xaBeX64MirBuildDefsLoop(defVids, 0, vrepM, nil, nil, 0, nil, nil, tie, 0, 0, nil, nil) }()
		return xaAirRaMkMinst(opstr, uses, defs, nil, 0)
	} else {
		attrs := xaAirInstAttrs(ins)
		rtCallP := ((c0 == 99) && alEqual(opstr, "call.rt"))
		extCallP := ((c0 == 99) && alEqual(opstr, "call.ext"))
		extRawP := ((c0 == 99) && alEqual(opstr, "call.ext.raw"))
		rtCallee := func() any { if (alTruthy(rtCallP) && pairp(rawArgs)) { return xaAirVCalleeName(rawArgs) }; return nil }()
		seedP := alAnd(
			rtCallP,
			func() any {
				return (alEqual(rtCallee, "rt_w1d_hash_seed") &&
					(xaListLen(rawArgs) == 1) &&
					(xaListLen(defVids) == 1))
			},
		)
		inNursP := alAnd(
			rtCallP,
			func() any {
				return ((alEqual(rtCallee, "rt_w1d_in_nursery") || alEqual(rtCallee, "rt_w1d_vec_writable")) &&
					(xaListLen(rawArgs) == 2) &&
					(xaListLen(defVids) == 1))
			},
		)
		callP := func() any {
			if (alTruthy(inNursP) || alTruthy(seedP)) {
				return nil
			} else if (c0 == 99) {
				return (alEqual(opstr, "call") ||
					alEqual(opstr, "call.u") ||
					alEqual(opstr, "call.clo") ||
					alEqual(opstr, "call.rt") ||
					alEqual(opstr, "call.ext") ||
					alEqual(opstr, "call.ext.raw"))
			} else {
				return alEqual(opstr, "h.mv.call")
			}
		}()
		cloCallP := (alEqual(opstr, "call.clo") || alEqual(opstr, "h.mv.call"))
		rtGcP := func() any { if (rtCallee == nil) { return true }; return (!alTruthy(xaBeX64RtNogcP(rtCallee))) }()
		nogcCallP := alOr(
			extRawP,
			func() any {
				return alOr(
					alAnd(
						rtCallP,
						func() any {
							return alAnd(
								alOr(
									(!alTruthy(rtGcP)),
									func() any {
										return alAnd(
											pairp(attrs),
											func() any {
												return func() any {
													ngAttr := xaAirVGetAttr(attrs, "nogc")
													return ((!(ngAttr == nil)) &&
														(!(alTail(ngAttr) == nil)) &&
														((alTail(xaAirVAttrEffMask(attrs, 0, nil)) & 28) == 0))
												}()
											},
										)
									},
								),
								func() any {
									return ((attrs == nil) || (xaAirVHasAttrP(attrs, "safepoint") == nil))
								},
							)
						},
					),
					func() any {
						return alAnd(
							nogcFns,
							func() any {
								return alAnd(
									callP,
									func() any {
										return alAnd(
											xaAirVCallOpP(opstr),
											func() any {
												return alAnd(
													(!(alTruthy(xaAirVHasAttrP(attrs, "safepoint")))),
													func() any {
														return func() any {
															callee := xaAirVCalleeName(rawArgs)
															return alAnd(callee, func() any { return alHas(nogcFns, callee) })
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
		arenaEnterP := ((c0 == 104) && alEqual(opstr, "h.arena.enter"))
		arenaExitP := ((c0 == 104) && alEqual(opstr, "h.arena.exit"))
		catchEnterP := ((c0 == 104) && alEqual(opstr, "h.catch.enter"))
		catchExitP := ((c0 == 104) && alEqual(opstr, "h.catch.exit"))
		cloNewSpP := ((c0 == 104) && alEqual(opstr, "h.clo.new") && (xaListLen(rawArgs) > 1))
		safepointP := alOr(
			alAnd(callP, func() any { return (!alTruthy(nogcCallP)) }),
			func() any {
				return alOr(
					arenaExitP,
					func() any {
						return alOr(
							catchEnterP,
							func() any {
								return alOr(
									cloNewSpP,
									func() any {
										return alAnd((c0 == 104), func() any { return xaAirRaBridgeIsHGcOpP(opstr) })
									},
								)
							},
						)
					},
				)
			},
		)
		f0 := func() any { if alTruthy(safepointP) { return 1 }; return 0 }()
		f1 := func() any { if alTruthy(callP) { return (f0 | 2) }; return f0 }()
		f4 := func() any { if alTruthy(arenaEnterP) { return (f1 | 16) }; return f1 }()
		f5 := func() any { if alTruthy(arenaExitP) { return (f4 | 32) }; return f4 }()
		f6 := func() any { if alTruthy(catchEnterP) { return (f5 | 64) }; return f5 }()
		flags := func() any { if alTruthy(catchExitP) { return (f6 | 128) }; return f6 }()
		clobbers := func() any {
			if alTruthy(extCallP) {
				return append(allCallerClobs, xaAirRaTgtRoot(target))
			} else if (alTruthy(callP) || alTruthy(arenaExitP) || alTruthy(safepointP) || alTruthy(arenaEnterP)) {
				return allCallerClobs
			} else if alTruthy(inNursP) {
				return []any{"r10", "flags"}
			} else {
				return nil
			}
		}()
		varRtP := alAnd(
			rtCallP,
			func() any {
				return alAnd((!(rtCallee == nil)), func() any { return xaBeX64RtVariadicP(rtCallee) })
			},
		)
		lay := func() any { if alTruthy(callP) { return xaAirIntCallLayout(ins, target) }; return nil }()
		fixedCallP := alAnd(callP, func() any { return ((!alTruthy(cloCallP)) && (!alTruthy(varRtP))) })
		useArgs := func() any { if (alTruthy(extCallP) || alTruthy(extRawP)) { return func() any { if (pairp(rawArgs) && pairp(alTail(rawArgs))) { return alTail(alTail(rawArgs)) }; return nil }() }; return rawArgs }()
		uses := func() any {
			if alTruthy(fixedCallP) {
				ucfg := xaBeX64MirCallUseCfg(target, nil, lay)
				return xaBeX64MirAddUsesRaw(useArgs, 0, vmap, vrepM, ucfg, 0, 0, nil, nil)
			} else if (vrepM == nil) {
				return xaBeX64MirAddUsesNofixedInt(useArgs, vmap, nil)
			} else {
				return xaBeX64MirAddUsesNofixed(useArgs, vmap, vrepM, nil)
			}
		}()
		defs := func() any { if (defVids == nil) { return nil }; return xaBeX64MirBuildCallDefs(defVids, vrepM, target, callP, lay) }()
		return xaAirRaMkMinst(opstr, uses, defs, clobbers, flags)
	}
}

// Convert a block's AIR instructions into a list of RA MIR instructions.
func xaBeX64MirInstsLoop(insts any, i any, n any, vmap any, vrepM any, target any, allCallerClobs any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeX64MirInstsLoop(
			insts,
			alWrap((i + 1)),
			n,
			vmap,
			vrepM,
			target,
			allCallerClobs,
			alCons(xaBeX64MirInst(xaAirVInstAt(insts, i), vmap, vrepM, target, allCallerClobs), acc),
		)
	}
}

// Match adjacent fusible `(l.mul a b)` + `(l.umulh|l.mulh a b)` (same condition as `xa-be-x64-try-mul-mulh`) and
// emit a 1-to-1 two-instruction MIR pair: `i` uses `(a, b)` and clobbers `rax`/`rdx` while `i+1` defines both
// `lo` (any -> `%rax`) and `hi` (`fixed "rdx"`) with zero clobbers, so `lo` never steals a non-clobbered GPR.
// local
func xaBeX64MirTryMulMulh(ins0 any, op0 any, ins1 any, vmap any) any {
	op1Raw := xaAirInstOp(ins1)
	op1 := func() any { if stringp(op1Raw) { return op1Raw }; return alStr(op1Raw) }()
	fwdP := (alEqual(op0, "l.mul") && (alEqual(op1, "l.umulh") || alEqual(op1, "l.mulh")))
	revP := ((!alTruthy(fwdP)) &&
		alEqual(op1, "l.mul") &&
		(alEqual(op0, "l.umulh") || alEqual(op0, "l.mulh")))
	if (!(alTruthy(fwdP) || alTruthy(revP))) {
		return nil
	} else {
		d0s := xaAirInstDsts(ins0)
		d1s := xaAirInstDsts(ins1)
		if (!(pairp(d0s) &&
			(alTail(d0s) == nil) &&
			pairp(d1s) &&
			(alTail(d1s) == nil) &&
			alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(d0s))))) &&
			alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(d1s))))))) {
			return nil
		} else {
			a0s := xaAirInstArgs(ins0)
			a1s := xaAirInstArgs(ins1)
			x0 := nth(0, a0s)
			y0 := nth(1, a0s)
			x1 := nth(0, a1s)
			y1 := nth(1, a1s)
			if (!((alEqual(x0, x1) && alEqual(y0, y1)) || (alEqual(x0, y1) && alEqual(y0, x1)))) {
				return nil
			} else {
				loD := func() any { if alTruthy(fwdP) { return alHead(d0s) }; return alHead(d1s) }()
				hiD := func() any { if alTruthy(fwdP) { return alHead(d1s) }; return alHead(d0s) }()
				loV := xaAirRaVmapGet(vmap, xaAirVDstName(loD))
				hiV := xaAirRaVmapGet(vmap, xaAirVDstName(hiD))
				if ((loV == nil) || (hiV == nil) || (loV == hiV)) {
					return nil
				} else {
					u0 := func() any {
						if alEq(xaAirVOpTag(x0), alSym("var")) {
							v := xaAirRaVmapGet(vmap, xaAirVOpArg1(x0))
							if (v == nil) {
								return nil
							} else {
								return []any{xaAirRaMkUse(v, []any{alSym("fixed"), "rax"})}
							}
						} else {
							return nil
						}
					}()
					u1 := func() any {
						if alEq(xaAirVOpTag(y0), alSym("var")) {
							v := xaAirRaVmapGet(vmap, xaAirVOpArg1(y0))
							if (v == nil) {
								return u0
							} else {
								return xaAppendFast(u0, []any{xaAirRaMkUse(v, alSym("any"))})
							}
						} else {
							return u0
						}
					}()
					mi0 := xaAirRaMkMinst(op0, u1, nil, []any{"rax", "rdx"}, 0)
					mi1 := xaAirRaMkMinst(
						op1,
						nil,
						[]any{xaAirRaMkDef(loV, alSym("any")), xaAirRaMkDef(hiV, []any{alSym("fixed"), "rdx"})},
						nil,
						0,
					)
					return alCons(mi0, mi1)
				}
			}
		}
	}
}

// Collect closure-self vregs and per-block facts in the MIR walk, without rescanning AIR.
// Bits 512 and 1024 flag h.case and cold blocks; bit 2048 suppresses cold-call inference at entry; bit 4096 keeps a
// cold block's calls ordinary calls (xa-be-x64-cold-csp-ok-p); bit 8192 (a no-heap-regs target) makes only its nogc
// calls cold safepoints: their saves use raw slots, so the frame stays uncounted for the `r12`/`r13` unlock.
// local
func xaBeX64MirInstsRev(insts any, i any, n any, vmap any, vrepM any, target any, allCallerClobs any, nogcFns any, acc any, fmask any, cloRev any) any {
	if (i >= n) {
		return []any{acc, fmask, cloRev}
	} else {
		ins := xaAirVInstAt(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		c0 := func() any { if (alLen(op) > 0) { return alAt(op, 0) }; return 0 }()
		mm := func() any {
			if ((c0 == 108) &&
				(alWrap((i + 1)) < n) &&
				(alEqual(op, "l.mul") || alEqual(op, "l.umulh") || alEqual(op, "l.mulh"))) {
				return xaBeX64MirTryMulMulh(ins, op, xaAirVInstAt(insts, alWrap((i + 1))), vmap)
			} else {
				return nil
			}
		}()
		if (!(mm == nil)) {
			return xaBeX64MirInstsRev(
				insts,
				alWrap((i + 2)),
				n,
				vmap,
				vrepM,
				target,
				allCallerClobs,
				nogcFns,
				alCons(alTail(mm), alCons(alHead(mm), acc)),
				fmask,
				cloRev,
			)
		} else {
			mi0 := xaBeX64MirInstOp(ins, op, c0, vmap, vrepM, target, allCallerClobs, nogcFns)
			mi := func() any {
				if ((fmask & 13312) == 1024) {
					return xaBeX64MirColdCall(op, mi0, nil)
				} else if ((fmask & 13312) == 9216) {
					return xaBeX64MirColdCall(op, mi0, true)
				} else {
					return mi0
				}
			}()
			extra := func() any {
				if ((c0 == 104) && alEqual(op, "h.case")) {
					return 512
				} else if ((c0 == 99) &&
					((fmask & 3072) == 0) &&
					(alEqual(op, "call.rt") || alEqual(op, "call") || alEqual(op, "call.u")) &&
					alTruthy(xaBeX64NoreturnRtP(xaAirVCalleeName(xaAirInstArgs(ins))))) {
					return 1024
				} else {
					return 0
				}
			}()
			clo1 := func() any { if ((c0 == 108) && alEqual(op, "l.clo.self")) { return xaRevPrepend(xaAirRaBridgeDstVids(xaAirInstDsts(ins), vmap, nil), cloRev) }; return cloRev }()
			return xaBeX64MirInstsRev(
				insts,
				alWrap((i + 1)),
				n,
				vmap,
				vrepM,
				target,
				allCallerClobs,
				nogcFns,
				alCons(mi, acc),
				(fmask | (xaAirRaMinstFlags(mi) | extra)),
				clo1,
			)
		}
	}
}

// True when no block opens a catch region or an arena (`handler` block, `h.catch.enter`, `h.arena.enter`), so a
// cold block's call may become a cold safepoint: an unwind into this frame would skip the reload after the call, and
// the arena scrub plan does not cover the save slots.
func xaBeX64ColdCspOkP(blocks any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blocks, i)), "handler")) {
		return nil
	} else if alTruthy(xaBeX64InstsOpenRegionP(
		xaAirBlkInsts(xaAirVBlkAt(blocks, i)),
		0,
		xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blocks, i))),
	)) {
		return nil
	} else {
		return xaBeX64ColdCspOkP(blocks, alWrap((i + 1)), n)
	}
}

// True when insts[i..n) holds an `h.catch.enter` or `h.arena.enter`.
func xaBeX64InstsOpenRegionP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		op := alStr(xaAirInstOp(xaAirVInstAt(insts, i)))
		return (alEqual(op, "h.catch.enter") || alEqual(op, "h.arena.enter"))
	}()) {
		return true
	} else {
		return xaBeX64InstsOpenRegionP(insts, alWrap((i + 1)), n)
	}
}

// A call inside a cold block (a slow path) becomes a cold safepoint (MIR flag 256) without caller-saved clobbers: values
// live across it keep their registers through the hot path, and the backend saves and reloads the caller-saved ones
// around the call itself (RA save plan), instead of the allocator spilling them for their whole lifetime.
func xaBeX64MirColdCall(op any, mi any, nogcOnlyP any) any {
	fl := xaAirRaMinstFlags(mi)
	if ((!((fl & 2) == 0)) &&
		((fl & 256) == 0) &&
		((!alTruthy(nogcOnlyP)) || ((fl & 1) == 0)) &&
		(alEqual(op, "call.rt") ||
			alEqual(op, "call") ||
			alEqual(op, "call.u") ||
			alEqual(op, "call.clo"))) {
		return xaAirRaMkMinst(alVecRef(mi, 0), alVecRef(mi, 1), alVecRef(mi, 2), nil, (fl | 256))
	} else {
		return mi
	}
}

// True for verified noreturn runtime error routines (`rt_err_*` except returning `rt_err_i64_msg`, plus fatal/OOB traps);
// used by both cold-block layout and post-RA deadness/peephole passes, so returning helpers must never match.
func xaBeX64NoreturnRtP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alAnd(
				(!(alEqual(nm, "rt_err_i64_msg"))),
				func() any {
					return alOr(
						alAnd((alLen(nm) > 7), func() any { return stringEqAt(nm, 0, "rt_err_") }),
						func() any {
							return (alEqual(nm, "rt_prim_oob") ||
								alEqual(nm, "rt_prim_oob_val") ||
								alEqual(nm, "rt_div_zero") ||
								alEqual(nm, "rt_fatal_str") ||
								alEqual(nm, "rt_gc_oom") ||
								alEqual(nm, "rt_sb_stack_err") ||
								alEqual(nm, "rt_b_error") ||
								alEqual(nm, "rt_sandbox_fuel_err"))
						},
					)
				},
			)
		},
	)
}

// Lower blocks and wire abnormal catch edges, then append all closure-self vregs to the entry parameters.
// Frame-retaining tailcalls stay safepoints, even when no outgoing argument slots are required.
// local
func xaBeX64MirBlocksLoop(blocks any, i any, n any, bmap any, bpvids any, vmap any, vrepM any, abnEdgesM any, target any, allCallerClobs any, nogcFns any, cloRev any, blkAcc any, spP any, catchP any, cspOff any, fnLay any) any {
	if (i >= n) {
		cloVids := reverse(cloRev)
		blks := xaAirListToVec(reverse(blkAcc))
		bs := func() any {
			if (cloVids == nil) {
				return blks
			} else {
				entry := alVecRef(blks, 0)
				return vecSet(blks, 0, vecSet(entry, 3, xaAppendFast(xaAirRaMblkParams(entry), cloVids)))
			}
		}()
		return []any{bs, spP, catchP, cloVids}
	} else {
		blk := xaAirVBlkAt(blocks, i)
		bname := xaAirBlkName(blk)
		battrs := xaAirBlkAttrs(blk)
		insts := xaAirBlkInsts(blk)
		ni := xaAirVNinsts(insts)
		coldSeed := (cspOff | func() any {
			if (pairp(battrs) &&
				(alTruthy(xaAirVHasAttrP(battrs, "cold")) || alTruthy(xaAirVHasAttrP(battrs, "pwf-cold")))) {
				return 1024
			} else if (i == 0) {
				return 2048
			} else {
				return 0
			}
		}())
		handlerP := alAnd(pairp(battrs), func() any { return xaAirVHasAttrP(battrs, "handler") })
		params := alVecRef(bpvids, i)
		miRes := xaBeX64MirInstsRev(
			insts,
			0,
			ni,
			vmap,
			vrepM,
			target,
			allCallerClobs,
			nogcFns,
			nil,
			coldSeed,
			cloRev,
		)
		minstsRev := alVecRef(miRes, 0)
		bodyFmask := alVecRef(miRes, 1)
		coldP := (!((bodyFmask & 1024) == 0))
		tm := xaAirBlkTerm(blk)
		tmOp0 := xaAirTermOp(tm)
		tmOp := func() any { if stringp(tmOp0) { return tmOp0 }; return alStr(tmOp0) }()
		tmArgs := xaAirTermArgs(tm)
		tcallP := xaAirVTailcallOpP(tmOp)
		cloTcallP := alEqual(tmOp, "tailcall.clo")
		retP := alEqual(tmOp, "ret")
		cretP := alEqual(tmOp, "h.catch-ret")
		userTrapP := (alEqual(tmOp, "trap") && pairp(tmArgs) && alEqual(alStr(xaAirVOpArg1(alHead(tmArgs))), "user"))
		varTrtP := alAnd(
			alEqual(tmOp, "tailcall.rt"),
			func() any {
				return alAnd(pairp(tmArgs), func() any { return xaBeX64RtVariadicP(xaAirVCalleeName(tmArgs)) })
			},
		)
		tmFixedCallP := alAnd(
			alOr(retP, func() any { return tcallP }),
			func() any {
				return ((!alTruthy(cloTcallP)) && (!alTruthy(varTrtP)))
			},
		)
		tmUses := func() any {
			if alTruthy(tmFixedCallP) {
				tmUcfg := xaBeX64MirCallUseCfg(target, retP, xaAirIntTermLayout(tm, tmOp, fnLay, target))
				return xaBeX64MirAddUsesRaw(tmArgs, 0, vmap, vrepM, tmUcfg, 0, 0, nil, nil)
			} else if (vrepM == nil) {
				return xaBeX64MirAddUsesNofixedInt(tmArgs, vmap, nil)
			} else {
				return xaBeX64MirAddUsesNofixed(tmArgs, vmap, vrepM, nil)
			}
		}()
		retainingCallP := alOr(cloTcallP, func() any { return varTrtP })
		tmFlags := (func() any { if alTruthy(retainingCallP) { return 2 }; return 0 }() | func() any { if (alTruthy(retainingCallP) || alTruthy(cretP) || alTruthy(userTrapP)) { return 1 }; return 0 }())
		tmMinst := xaAirRaMkMinst(tmOp, tmUses, nil, nil, tmFlags)
		minsts := reverse(alCons(tmMinst, minstsRev))
		allFmask := (bodyFmask | tmFlags)
		hcaseRefs := func() any { if ((bodyFmask & 512) == 0) { return alCons(nil, nil) }; return xaAirRaBridgeHcaseRefsInsts(insts, 0, ni, bmap, bpvids, vmap, nil, nil) }()
		trefs := xaAirRaBridgeBlkRefsLoop(tmArgs, bmap, bpvids, vmap, nil, nil)
		abnSuccs := alGet(abnEdgesM, i)
		normSuccs := xaAirRaIsetFromList(xaAppendFast(alHead(hcaseRefs), alHead(trefs)))
		succs := func() any { if (abnSuccs == nil) { return normSuccs }; return xaAirRaIsetUnion(abnSuccs, normSuccs) }()
		ecs := xaAppendFast(alTail(hcaseRefs), alTail(trefs))
		ceTargets := func() any { if (!((bodyFmask & 64) == 0)) { return xaAirRaBridgeCatchEntersInsts(insts, 0, ni, bmap, nil) }; return nil }()
		blkCatch := alOr(
			handlerP,
			func() any {
				return alOr((!((allFmask & 192) == 0)), func() any { return cretP })
			},
		)
		blkSp := alOr(blkCatch, func() any { return (!((allFmask & 1) == 0)) })
		mblk := func() any { if (abnSuccs == nil) { return xaAirRaMkMblkHc(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets) }; return xaAirRaMkMblkHca(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets, normSuccs) }()
		return xaBeX64MirBlocksLoop(
			blocks,
			alWrap((i + 1)),
			n,
			bmap,
			bpvids,
			vmap,
			vrepM,
			abnEdgesM,
			target,
			allCallerClobs,
			nogcFns,
			alVecRef(miRes, 2),
			alCons(mblk, blkAcc),
			alOr(spP, func() any { return blkSp }),
			alOr(catchP, func() any { return blkCatch }),
			cspOff,
			fnLay,
		)
	}
}

// Build the x86-64 MIR function, vreg/block maps, representation map, and closure-self
// vreg list needed to drive register allocation.
func xaBeX64BuildMirNogc(airFn any, target any, nogcFns any) any {
	blocks := xaAirFnBlocks(airFn)
	nblks := xaAirVNblks(blocks)
	valtbl := xaAirFnValtbl(airFn)
	vars := xaAirVOrderedVars(airFn)
	vr := xaAirRaBridgeVregsV(vars, valtbl)
	vmap := nth(0, vr)
	vrepM := nth(1, vr)
	vregs := nth(2, vr)
	bi0 := xaAirFnBlkidx(airFn)
	bmap := func() any { if (mapp(bi0) && (alLen(bi0) == nblks)) { return bi0 }; return xaAirRaBridgeBlkMapLoop(blocks, 0, nblks, map[any]any{}) }()
	bpvids := xaAirRaBridgeBlkParamVidsLoop(blocks, 0, nblks, vmap, nil)
	allCallerClobs := xaAirRaTgtAllCaller(target)
	abnEdgesM := func() any {
		if ((nblks == 0) || (!(alTruthy(xaAirRaBlocksHaveHandlerP(blocks, 0, nblks))))) {
			return map[any]any{}
		} else {
			return xaAirRaBridgeCatchWl(
				xaAirRaQPush(0, alCons(nil, nil)),
				alPut(map[any]any{}, 0, true),
				blocks,
				bmap,
				alPut(map[any]any{}, 0, nil),
				map[any]any{},
			)
		}
	}()
	mirVrepM := func() any { if alTruthy(xaBeX64VregsHasFpP(vregs, 0, alLen(vregs))) { return vrepM }; return nil }()
	cspOff := func() any {
		if (!(alTruthy(xaBeX64ColdCspOkP(blocks, 0, nblks)))) {
			return 4096
		} else if alTruthy(xaAirRaTgtIsPinnedP(target, "r12")) {
			return 0
		} else {
			return 8192
		}
	}()
	bres := xaBeX64MirBlocksLoop(
		blocks,
		0,
		nblks,
		bmap,
		bpvids,
		vmap,
		mirVrepM,
		abnEdgesM,
		target,
		allCallerClobs,
		nogcFns,
		nil,
		nil,
		nil,
		nil,
		cspOff,
		xaAirIntFnLayout(airFn, target),
	)
	return []any{
		xaAirRaMkMfn(
			xaAirFnName(airFn),
			vregs,
			nth(0, bres),
			nth(1, bres),
			nth(2, bres),
			xaAirFnAttrs(airFn),
		),
		vmap,
		vrepM,
		bmap,
		nth(3, bres),
	}
}

// Build MIR for a single function without assuming anything about direct callees.
func xaBeX64BuildMir(airFn any, target any) any {
	return xaBeX64BuildMirNogc(airFn, target, nil)
}

// Map the only two reserved feature words to their cached-flag selectors.
// local
func xaBeX64FpxFeature(label any) any {
	if alEqual(label, "rt_has_avx2_fma") {
		return "avx2-fma"
	} else if alEqual(label, "rt_has_f16c") {
		return "f16c"
	} else if alEqual(label, "rt_has_sse41") {
		return "sse41"
	} else if alEqual(label, "rt_has_avx512vl_dq") {
		return "avx512vl-dq"
	} else {
		return nil
	}
}

// Recover the SSA name of an operand, without mistaking a symbolic immediate for a use.
func xaBeX64FpxVar(op any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaAirVOpArg1(op)
	} else {
		return nil
	}
}

// Index the two permitted intermediates in separate passes, allowing shared casts and loads after CSE.
// local
func xaBeX64FpxChain(ins any, phase any, addrs any, acc any) any {
	op := xaAirInstOp(ins)
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	d := alHead(ds)
	one := (pairp(ds) && (alTail(ds) == nil) && pairp(args) && (alTail(args) == nil))
	feature := func() any {
		if (phase == 0) {
			if (alTruthy(one) &&
				alEqual(op, "l.sym.addr") &&
				alEqual(xaAirVDstType(d), "i64") &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				return xaBeX64FpxFeature(xaAirVOpArg1(alHead(args)))
			} else {
				return nil
			}
		} else if (alTruthy(one) && alEqual(op, "l.i64.to.ptr") && alEqual(xaAirVDstType(d), "ptr")) {
			return xaSbGetVal(xaBeX64FpxVar(alHead(args)), addrs)
		} else {
			return nil
		}
	}()
	if alTruthy(feature) {
		return xaSbPut(xaAirVDstName(d), feature, acc)
	} else {
		return acc
	}
}

// Walk all definitions, including cold and unreachable blocks, so an invalid address use cannot survive selection.
// local
func xaBeX64FpxChainWalk(bs any, b any, i any, phase any, addrs any, acc any) any {
	if (b >= xaAirVNblks(bs)) {
		return acc
	} else {
		is := xaAirBlkInsts(xaAirVBlkAt(bs, b))
		if (i >= xaAirVNinsts(is)) {
			return xaBeX64FpxChainWalk(bs, alWrap((b + 1)), 0, phase, addrs, acc)
		} else {
			return xaBeX64FpxChainWalk(
				bs,
				b,
				alWrap((i + 1)),
				phase,
				addrs,
				xaBeX64FpxChain(xaAirVInstAt(is, i), phase, addrs, acc),
			)
		}
	}
}

// Reject any address/cast use outside the matching chain, including nested block arguments.
// local
func xaBeX64FpxCheckUses(vars any, except any, addrs any, casts any) any {
	if (vars == nil) {
		return true
	} else if ((!(alEqual(alHead(vars), except))) &&
		(alTruthy(xaSbGetVal(alHead(vars), addrs)) || alTruthy(xaSbGetVal(alHead(vars), casts)))) {
		panic("x64 FP feature flag address escapes its offset-zero i64 load")
	} else {
		return xaBeX64FpxCheckUses(alTail(vars), except, addrs, casts)
	}
}

// Reserved words may not be materialized by alternate symbolic address operands either.
// local
func xaBeX64FpxCheckSymbols(args any) any {
	if (args == nil) {
		return true
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		if ((alEq(tag, alSym("imm-data")) || alEq(tag, alSym("imm-sym"))) &&
			alTruthy(xaBeX64FpxFeature(xaAirVOpArg1(a)))) {
			panic("x64 FP feature word must be read through l.sym.addr / l.i64.to.ptr / l.load")
		} else if alEq(tag, alSym("blk-ref")) {
			return xaBeX64FpxCheckSymbols(xaAppendFast(xaAirVOpArg2(a), alTail(args)))
		} else if alEq(tag, alSym("sw-arm")) {
			return xaBeX64FpxCheckSymbols(alCons(xaAirVOpArg2(a), alTail(args)))
		} else {
			return xaBeX64FpxCheckSymbols(alTail(args))
		}
	}
}

// Fold every checked read to the existing cached RIP-load selector and discard its address definitions.
// local
func xaBeX64FpxFoldInst(ins any, addrs any, casts any) any {
	op := xaAirInstOp(ins)
	a := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	dn := func() any { if pairp(ds) { return xaAirVDstName(alHead(ds)) }; return nil }()
	addr := alAnd(dn, func() any { return xaSbGetVal(dn, addrs) })
	cast := alAnd(dn, func() any { return xaSbGetVal(dn, casts) })
	base := xaBeX64FpxVar(nth(1, a))
	load := alAnd(
		alEqual(op, "l.load"),
		func() any {
			return alAnd(
				base,
				func() any {
					return alAnd(
						alEqual(nth(0, a), []any{alSym("imm-type"), "i64"}),
						func() any {
							return alAnd(
								(xaListLen(a) == 3),
								func() any {
									return alAnd(
										alEqual(nth(2, a), []any{alSym("imm-i"), 0}),
										func() any {
											return alAnd(
												(alTail(ds) == nil),
												func() any {
													return alAnd(alEqual(xaAirVDstType(alHead(ds)), "i64"), func() any { return xaSbGetVal(base, casts) })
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
	_sym := func() any { if alTruthy(addr) { return true }; return xaBeX64FpxCheckSymbols(a) }()
	_use := func() any {
		if alTruthy(addrs) {
			return xaBeX64FpxCheckUses(
				xaAirVInstVars(ins),
				func() any {
					if alTruthy(cast) {
						return xaBeX64FpxVar(alHead(a))
					} else if alTruthy(load) {
						return base
					} else {
						return nil
					}
				}(),
				addrs,
				casts,
			)
		} else {
			return true
		}
	}()
	if (alTruthy(addr) || alTruthy(cast)) {
		return nil
	} else if alTruthy(load) {
		return xaAirMkInst(ds, "l.cpu.has", []any{[]any{alSym("imm-sym"), load}}, nil, xaAirInstSrc(ins), nil)
	} else {
		return ins
	}
}

// Rewrite one instruction vector without retaining dead flag address vregs.
// local
func xaBeX64FpxFoldInsts(is any, i any, addrs any, casts any, rev any, changed any) any {
	if (i >= xaAirVNinsts(is)) {
		if alTruthy(changed) {
			return xaAirListToVec(reverse(rev))
		} else {
			return is
		}
	} else {
		old := xaAirVInstAt(is, i)
		new_2 := xaBeX64FpxFoldInst(old, addrs, casts)
		return xaBeX64FpxFoldInsts(
			is,
			alWrap((i + 1)),
			addrs,
			casts,
			func() any { if (alTruthy(addrs) && alTruthy(new_2)) { return alCons(new_2, rev) }; return rev }(),
			alOr(changed, func() any { return (!(alEq(old, new_2))) }),
		)
	}
}

// Preserve block identity when nothing folded, but validate every terminator's value and symbolic operands.
// local
func xaBeX64FpxFoldBlocks(bs any, b any, addrs any, casts any, rev any, changed any) any {
	if (b >= xaAirVNblks(bs)) {
		if alTruthy(changed) {
			return xaAirListToVec(reverse(rev))
		} else {
			return nil
		}
	} else {
		blk := xaAirVBlkAt(bs, b)
		tm := xaAirBlkTerm(blk)
		is := xaAirBlkInsts(blk)
		_sym := xaBeX64FpxCheckSymbols(xaAirTermArgs(tm))
		_use := func() any { if alTruthy(addrs) { return xaBeX64FpxCheckUses(xaAirVTermVars(tm), nil, addrs, casts) }; return true }()
		out := xaBeX64FpxFoldInsts(is, 0, addrs, casts, nil, nil)
		same := alEq(is, out)
		return xaBeX64FpxFoldBlocks(
			bs,
			alWrap((b + 1)),
			addrs,
			casts,
			func() any { if alTruthy(addrs) { return alCons(func() any { if alTruthy(same) { return blk }; return xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), out, tm, xaAirBlkAttrs(blk)) }(), rev) }; return nil }(),
			alOr(changed, func() any { return (!alTruthy(same)) }),
		)
	}
}

// Share the same canonical interpretation of cached feature reads between analysis and code generation.
func xaBeX64FpxFold(fn any) any {
	bs := xaAirFnBlocks(fn)
	a := xaBeX64FpxChainWalk(bs, 0, 0, 0, nil, nil)
	c := func() any { if alTruthy(a) { return xaBeX64FpxChainWalk(bs, 0, 0, 1, a, nil) }; return nil }()
	out := xaBeX64FpxFoldBlocks(bs, 0, a, c, nil, nil)
	if alTruthy(out) {
		return xaAirOptRebuildFn(fn, out)
	} else {
		return fn
	}
}

// Zero-alloc scan: true iff any non-entry block in `blks[i..n)` has the `"loop-header"` attribute.
func xaBeX64BlksHasLhP(blks any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		attrs := xaAirBlkAttrs(xaAirVBlkAt(blks, i))
		return alAnd(pairp(attrs), func() any { return xaAirVHasAttrP(attrs, "loop-header") })
	}()) {
		return true
	} else {
		return xaBeX64BlksHasLhP(blks, alWrap((i + 1)), n)
	}
}

// Classify FP v.fma by result width; check opcode first so non-v.fma instructions skip destination unpacking.
func xaBeX64FpxWidth(ins any) any {
	if (!(alEqual(xaAirInstOp(ins), "v.fma"))) {
		return 0
	} else {
		ty := xaAirVDstType(alHead(xaAirInstDsts(ins)))
		if (alTruthy(xaAirVVecTypeP(ty)) && alTruthy(xaAirVFloatTypeP(nth(1, ty)))) {
			return alWrap((func() any { if alEqual(alStr(nth(1, ty)), "f32") { return 4 }; return 8 }() * nth(2, ty)))
		} else {
			return 0
		}
	}
}

// Identify native operations that require a backend-generated dispatch diamond.
func xaBeX64FpxMarker(op any, width any) any {
	if (alEqual(op, "l.fma") || alEqual(op, "l.fmsub") || (width == 16)) {
		return "fma3"
	} else if (alEqual(op, "l.f16.widen") ||
		alEqual(op, "l.f16.narrow") ||
		alEqual(op, "v.f16.widen") ||
		alEqual(op, "v.f16.narrow")) {
		return "f16c"
	} else if (alEqual(op, "l.ffloor") || alEqual(op, "l.fceil") || alEqual(op, "l.ftrunc")) {
		return "sse41"
	} else {
		return nil
	}
}

// Allocate a name guaranteed not to collide with original SSA or block names.
func xaBeX64FpxFresh(prefix any, n any, fn any) any {
	s := alCat(prefix, alStr(n))
	if (alTruthy(xaSbGetVal(s, xaAirFnValtbl(fn))) || alTruthy(xaSbGetVal(s, xaAirFnBlkidx(fn)))) {
		return xaBeX64FpxFresh(prefix, alWrap((n + 1)), fn)
	} else {
		return alCons(s, alWrap((n + 1)))
	}
}

// Emit a cold vector scratch sequence; wrappers overwrite the first 16 bytes, with the half selector kept immediate.
// The result reloads through the buffer address the wrapper returns (`ret`), so no frame address lives across the call.
func xaBeX64FpxScratch(ins any, ds any, ptr any, raw any, ret any, nm any) any {
	op := xaAirInstOp(ins)
	args := xaAirInstArgs(ins)
	w := alEqual(op, "v.f16.widen")
	f := alEqual(op, "v.fma")
	size := func() any {
		if alTruthy(w) {
			return 16
		} else if alTruthy(f) {
			return 48
		} else {
			return 32
		}
	}()
	ty := xaAirVDstType(alHead(ds))
	stype := func() any {
		if alTruthy(f) {
			return ty
		} else if alTruthy(w) {
			return []any{alSym("vec"), "i16", 8}
		} else {
			return []any{alSym("vec"), "f32", 4}
		}
	}()
	p := []any{alSym("var"), ptr}
	r := []any{alSym("var"), raw}
	mt := []any{alSym("imm-type"), stype}
	return append(
		[]any{
			xaAirMkInst(
				[]any{[]any{ptr, "ptr"}},
				"l.alloca",
				[]any{[]any{alSym("imm-i"), size}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(nil, "v.store", []any{mt, p, []any{alSym("imm-i"), 0}, alHead(args)}, nil, nil, nil),
		},
		func() any {
			if alTruthy(w) {
				return nil
			} else {
				return []any{
					xaAirMkInst(
						nil,
						"v.store",
						[]any{mt, p, []any{alSym("imm-i"), 16}, nth(1, args)},
						nil,
						nil,
						nil,
					),
				}
			}
		}(),
		func() any {
			if alTruthy(f) {
				return []any{
					xaAirMkInst(
						nil,
						"v.store",
						[]any{mt, p, []any{alSym("imm-i"), 32}, nth(2, args)},
						nil,
						nil,
						nil,
					),
				}
			} else {
				return nil
			}
		}(),
		[]any{
			xaAirMkInst([]any{[]any{raw, "i64"}}, "l.ptr.to.i64", []any{p}, nil, nil, nil),
			xaAirMkInst(
				[]any{[]any{alHead(ret), "i64"}},
				"call.rt",
				alCons([]any{alSym("imm-sym"), nm}, func() any { if alTruthy(w) { return []any{r, nth(1, args)} }; return []any{r} }()),
				nil,
				xaAirInstSrc(ins),
				[]any{[]any{"nogc", true}},
			),
			xaAirMkInst(
				[]any{[]any{alTail(ret), "ptr"}},
				"l.i64.to.ptr",
				[]any{[]any{alSym("var"), alHead(ret)}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				ds,
				"v.load",
				[]any{[]any{alSym("imm-type"), ty}, []any{alSym("var"), alTail(ret)}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			),
		},
	)
}

// Exact software helpers neither allocate nor use the moving heap.
// local
func xaBeX64FpxSoftNogcP(nm any) any {
	return (alEqual(nm, "rt_fma_soft_f64") ||
		alEqual(nm, "rt_fma_soft_f32") ||
		alEqual(nm, "rt_fmsub_soft_f64") ||
		alEqual(nm, "rt_fmsub_soft_f32") ||
		alEqual(nm, "rt_fma_soft_v2f64") ||
		alEqual(nm, "rt_fma_soft_v4f32") ||
		alEqual(nm, "rt_f16_to_f32") ||
		alEqual(nm, "rt_f32_to_f16") ||
		alEqual(nm, "rt_f16_widen_v") ||
		alEqual(nm, "rt_f16_narrow_v") ||
		alEqual(nm, "rt_soft_f64_floor") ||
		alEqual(nm, "rt_soft_f64_ceil") ||
		alEqual(nm, "rt_soft_f64_trunc") ||
		alEqual(nm, "rt_soft_f64_round"))
}

// Classify a redundant in-place `movsx-rr` `(145 w d d)` after a zero-extending producer or before a narrow
// consumer (`bswap32`, `mov-rr32`, `and` mask, or dead-dst 32-bit SIB store): returns 'drop2 (drop `145` and the
// redundant next zero-extend), 'drop1 (drop `145` alone), or nil.
func xaBeX64Peep145Skip(w any, d any, s any, r1 any, acc any, refM any) any {
	if ((!(d == s)) || (r1 == nil)) {
		return nil
	} else {
		nx := alHead(r1)
		nop := alHead(nx)
		prev := func() any { if pairp(acc) { return alHead(acc) }; return nil }()
		pop := func() any { if pairp(prev) { return alHead(prev) }; return -1 }()
		if ((w == 32) &&
			(nop == 56) &&
			(nth(1, nx) == d) &&
			(nth(2, nx) == d) &&
			((pop == 138) || (pop == 135) || (pop == 42) || (pop == 247)) &&
			(nth(1, prev) == d)) {
			return alSym("drop2")
		} else if ((w == 16) &&
			(nop == 31) &&
			(nth(1, nx) == d) &&
			(nth(2, nx) == 65535) &&
			(pop == 35) &&
			(nth(1, prev) == d) &&
			(nth(2, prev) == 16) &&
			pairp(alTail(acc)) &&
			alEqual(alHead(alTail(acc)), []any{138, d}) &&
			alTruthy(xaBeX64PeepFlagsDeadNextP(alTail(r1), alTail(refM), 16))) {
			return alSym("drop2")
		} else if (((w == 8) && (nop == 31) && (nth(1, nx) == d) && (nth(2, nx) == 255)) ||
			((w == 16) && (nop == 31) && (nth(1, nx) == d) && (nth(2, nx) == 65535)) ||
			((w == 32) && (nop == 138) && (nth(1, nx) == d)) ||
			((w == 32) && (nop == 56) && (nth(1, nx) == d) && (nth(2, nx) == d)) ||
			((w == 32) &&
				((nop == 43) || (nop == 248)) &&
				(nth(3, nx) == d) &&
				(!(nth(1, nx) == d)) &&
				(!(nth(2, nx) == d)) &&
				alTruthy(xaBeX64PeepDeadAfterP(d, alTail(r1), 4)))) {
			return alSym("drop1")
		} else {
			return nil
		}
	}
}

// Emit flag-preserving `h2 = hi + phi + CF` via `adc-rr` (opcode 29) after `add` left CF live; returns updated state
// or nil when both operands and destination are memory slots (falling back to regular lowering).
// local
func xaBeX64EmitAdcPair(h2Xloc any, hiXloc any, phiXloc any, st any) any {
	dg := xaBeX64OpGprId(h2Xloc)
	hg := xaBeX64OpGprId(hiXloc)
	pg := xaBeX64OpGprId(phiXloc)
	if ((dg >= 0) && (dg == hg) && (pg >= 0)) {
		return xaBeX64Emit([]any{29, dg, pg}, st)
	} else if ((dg >= 0) && (dg == hg)) {
		__th_1 := st
		__th_2 := xaBeX64LoadGpr(phiXloc, 11, __th_1)
		return xaBeX64Emit([]any{29, dg, 11}, __th_2)
	} else if ((dg >= 0) && (dg == pg) && (hg >= 0)) {
		return xaBeX64Emit([]any{29, dg, hg}, st)
	} else if ((dg >= 0) && (dg == pg)) {
		__th_1 := st
		__th_2 := xaBeX64LoadGpr(hiXloc, 11, __th_1)
		return xaBeX64Emit([]any{29, dg, 11}, __th_2)
	} else if ((dg >= 0) && (pg >= 0)) {
		__th_1 := st
		__th_2 := xaBeX64LoadGpr(hiXloc, dg, __th_1)
		return xaBeX64Emit([]any{29, dg, pg}, __th_2)
	} else if (dg >= 0) {
		__th_1 := st
		__th_2 := xaBeX64LoadGpr(hiXloc, dg, __th_1)
		__th_3 := xaBeX64LoadGpr(phiXloc, 11, __th_2)
		return xaBeX64Emit([]any{29, dg, 11}, __th_3)
	} else if (pg >= 0) {
		__th_1 := st
		__th_2 := xaBeX64LoadGpr(hiXloc, 11, __th_1)
		__th_3 := xaBeX64Emit([]any{29, 11, pg}, __th_2)
		return xaBeX64StoreGpr(h2Xloc, 11, __th_3)
	} else if (hg >= 0) {
		__th_1 := st
		__th_2 := xaBeX64LoadGpr(phiXloc, 11, __th_1)
		__th_3 := xaBeX64Emit([]any{29, 11, hg}, __th_2)
		return xaBeX64StoreGpr(h2Xloc, 11, __th_3)
	} else {
		return nil
	}
}

// True when `xloc` is a resolved GPR or i32-displacement rbp-relative memory slot (mov-only, preserves RFLAGS).
// local
func xaBeX64AddcXlocOkP(xloc any) any {
	return alAnd(
		pairp(xloc),
		func() any {
			return alOr(
				alEq(alHead(xloc), alSym("gpr")),
				func() any {
					return alAnd(alEq(alHead(xloc), alSym("mem")), func() any { return xaBeX64I32Fits(alTail(xloc)) })
				},
			)
		},
	)
}

// Fuse the 4-instruction 128-bit carry-add idiom (`l.add.c` + `l.zext` + `l.add hi phi` + `l.add h1 cz`) at `i..i+3`
// into `add` + `adc` directly on CF without `setb`/`movzx`/`and`. Returns updated state or nil.
func xaBeX64TryAddcAdc(insts any, i any, n any, ctx any, st any) any {
	if (alWrap((i + 3)) >= n) {
		return nil
	} else {
		ins0 := xaAirVInstAt(insts, i)
		ins1 := xaAirVInstAt(insts, alWrap((i + 1)))
		ins2 := xaAirVInstAt(insts, alWrap((i + 2)))
		ins3 := xaAirVInstAt(insts, alWrap((i + 3)))
		if (!(alEqual(alStr(xaAirInstOp(ins0)), "l.add.c") &&
			alEqual(alStr(xaAirInstOp(ins1)), "l.zext") &&
			alEqual(alStr(xaAirInstOp(ins2)), "l.add") &&
			alEqual(alStr(xaAirInstOp(ins3)), "l.add"))) {
			return nil
		} else {
			d0s := xaAirInstDsts(ins0)
			d1s := xaAirInstDsts(ins1)
			d2s := xaAirInstDsts(ins2)
			d3s := xaAirInstDsts(ins3)
			a0s := xaAirInstArgs(ins0)
			a1s := xaAirInstArgs(ins1)
			a2s := xaAirInstArgs(ins2)
			a3s := xaAirInstArgs(ins3)
			if (!(pairp(d0s) &&
				pairp(alTail(d0s)) &&
				(alTail(alTail(d0s)) == nil) &&
				pairp(d1s) &&
				(alTail(d1s) == nil) &&
				pairp(d2s) &&
				(alTail(d2s) == nil) &&
				pairp(d3s) &&
				(alTail(d3s) == nil) &&
				alEqual(alStr(xaAirVDstType(nth(0, d0s))), "i64") &&
				alEqual(alStr(xaAirVDstType(nth(0, d1s))), "i64") &&
				alEqual(alStr(xaAirVDstType(nth(0, d2s))), "i64") &&
				alEqual(alStr(xaAirVDstType(nth(0, d3s))), "i64") &&
				(xaListLen(a0s) == 2) &&
				(xaListLen(a1s) == 2) &&
				(xaListLen(a2s) == 2) &&
				(xaListLen(a3s) == 2))) {
				return nil
			} else {
				sn := xaAirVDstName(nth(0, d0s))
				cfn := xaAirVDstName(nth(1, d0s))
				czn := xaAirVDstName(nth(0, d1s))
				h1n := xaAirVDstName(nth(0, d2s))
				h2n := xaAirVDstName(nth(0, d3s))
				uc := alAt(ctx, 8)
				hi := nth(0, a2s)
				phi := nth(1, a2s)
				u30 := nth(0, a3s)
				u31 := nth(1, a3s)
				if (!(alEq(xaAirVOpTag(nth(1, a1s)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a1s)), cfn) &&
					(xaBeX64UseCnt(uc, cfn) == 1) &&
					(xaBeX64UseCnt(uc, h1n) == 1) &&
					(xaBeX64UseCnt(uc, czn) == 1) &&
					alEq(xaAirVOpTag(hi), alSym("var")) &&
					alEq(xaAirVOpTag(phi), alSym("var")) &&
					(!(alEqual(xaAirVOpArg1(hi), sn))) &&
					(!(alEqual(xaAirVOpArg1(phi), sn))) &&
					(!(alEqual(xaAirVOpArg1(hi), czn))) &&
					(!(alEqual(xaAirVOpArg1(phi), czn))) &&
					((alEq(xaAirVOpTag(u30), alSym("var")) &&
							alEqual(xaAirVOpArg1(u30), h1n) &&
							alEq(xaAirVOpTag(u31), alSym("var")) &&
							alEqual(xaAirVOpArg1(u31), czn)) ||
						(alEq(xaAirVOpTag(u30), alSym("var")) &&
							alEqual(xaAirVOpArg1(u30), czn) &&
							alEq(xaAirVOpTag(u31), alSym("var")) &&
							alEqual(xaAirVOpArg1(u31), h1n))))) {
					return nil
				} else {
					dataMap := alAt(ctx, 1)
					locMap := alAt(ctx, 2)
					vmap := alAt(ctx, 3)
					fr := alAt(ctx, 4)
					sXloc := xaBeX64VregLoc(sn, locMap, vmap, fr)
					hiXloc := xaBeX64VregLoc(xaAirVOpArg1(hi), locMap, vmap, fr)
					phiXloc := xaBeX64VregLoc(xaAirVOpArg1(phi), locMap, vmap, fr)
					h2Xloc := xaBeX64VregLoc(h2n, locMap, vmap, fr)
					dg := xaBeX64OpGprId(sXloc)
					hg := xaBeX64OpGprId(hiXloc)
					pg := xaBeX64OpGprId(phiXloc)
					dg2 := xaBeX64OpGprId(h2Xloc)
					if ((!alTruthy(xaBeX64AddcXlocOkP(sXloc))) ||
						(!alTruthy(xaBeX64AddcXlocOkP(hiXloc))) ||
						(!alTruthy(xaBeX64AddcXlocOkP(phiXloc))) ||
						(!alTruthy(xaBeX64AddcXlocOkP(h2Xloc))) ||
						alEqual(sXloc, hiXloc) ||
						alEqual(sXloc, phiXloc) ||
						((dg2 < 0) && (hg < 0) && (pg < 0))) {
						return nil
					} else {
						opA0 := nth(0, a0s)
						opB0 := nth(1, a0s)
						ag := func() any { if alEq(xaAirVOpTag(opA0), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA0), locMap, vmap, fr)) }; return -1 }()
						bg := func() any { if alEq(xaAirVOpTag(opB0), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opB0), locMap, vmap, fr)) }; return -1 }()
						sw := ((dg >= 0) && (bg == dg) && (!(ag == dg)))
						st1 := xaBeX64EmitAluOvfCore(
							23,
							"b",
							sXloc,
							nil,
							nil,
							func() any { if alTruthy(sw) { return opB0 }; return opA0 }(),
							func() any { if alTruthy(sw) { return opA0 }; return opB0 }(),
							locMap,
							vmap,
							fr,
							dataMap,
							st,
						)
						return xaBeX64EmitAdcPair(h2Xloc, hiXloc, phiXloc, st1)
					}
				}
			}
		}
	}
}

// Straight-line GPR liveness proof supporting `add`/`sub`/`adc`/`sbb`/`and`/`or`/`xor`/`imul` and unreferenced labels.
// local
func xaBeX64PeepDeadRrP(d any, xs any, refM any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			if ((!(refM == nil)) && (!(alHas(alHead(refM), nth(1, ins))))) {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, fuel)
			} else {
				return nil
			}
		} else if ((op == 51) || (op == 191)) {
			return xaBeX64PeepDeadRrP(d, alTail(xs), refM, fuel)
		} else if (op == 21) {
			return xaBeX64PeepDeadAtRetP(d)
		} else if (op == 4) {
			if (alHead(alTail(ins)) == d) {
				return true
			} else {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, alWrap((fuel - 1)))
			}
		} else if (((op == 27) || (op == 163)) && (alHead(alTail(ins)) == nth(2, ins))) {
			if (alHead(alTail(ins)) == d) {
				return true
			} else {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, alWrap((fuel - 1)))
			}
		} else if ((op == 1) ||
			(op == 2) ||
			(op == 14) ||
			(op == 38) ||
			(op == 135) ||
			(op == 143) ||
			(op == 245) ||
			(op == 261)) {
			if ((alHead(alTail(ins)) == d) && (!(nth(2, ins) == d))) {
				return true
			} else if (nth(2, ins) == d) {
				return nil
			} else {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, alWrap((fuel - 1)))
			}
		} else if ((op == 40) ||
			(op == 42) ||
			(op == 44) ||
			(op == 148) ||
			(op == 187) ||
			(op == 246) ||
			(op == 247)) {
			if ((alHead(alTail(ins)) == d) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d))) {
				return true
			} else if ((nth(2, ins) == d) || (nth(3, ins) == d)) {
				return nil
			} else {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, alWrap((fuel - 1)))
			}
		} else if ((op == 22) ||
			(op == 23) ||
			(op == 24) ||
			(op == 25) ||
			(op == 26) ||
			(op == 27) ||
			(op == 28) ||
			(op == 29) ||
			(op == 30) ||
			(op == 37) ||
			(op == 263)) {
			if ((alHead(alTail(ins)) == d) || (nth(2, ins) == d)) {
				return nil
			} else {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, alWrap((fuel - 1)))
			}
		} else if ((op == 10) ||
			(op == 11) ||
			(op == 12) ||
			(op == 13) ||
			(op == 31) ||
			(op == 32) ||
			(op == 33) ||
			(op == 34) ||
			(op == 35) ||
			(op == 36)) {
			if ((alHead(alTail(ins)) == d) || (!(numberp(nth(2, ins))))) {
				return nil
			} else {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, alWrap((fuel - 1)))
			}
		} else if ((op == 39) || (op == 136) || (op == 144) || (op == 3)) {
			if ((alHead(alTail(ins)) == d) || (nth(3, ins) == d)) {
				return nil
			} else {
				return xaBeX64PeepDeadRrP(d, alTail(xs), refM, alWrap((fuel - 1)))
			}
		} else {
			return nil
		}
	}
}

// Fold `(1 tmp dst) (1 dst src) (23/25/26/27/37 dst tmp)` -> `(op dst src)` when `tmp` is dead after the ALU op
// (exact value and RFLAGS identity by commutativity of add/or/and/xor/imul). Returns rewritten instruction or nil.
func xaBeX64PeepTryCommSwap(tmp any, dst any, r1 any, refM any) any {
	if ((tmp == 4) ||
		(tmp == 5) ||
		(dst == 4) ||
		(dst == 5) ||
		(tmp == dst) ||
		(!pairp(r1)) ||
		(!pairp(alTail(r1)))) {
		return nil
	} else {
		i1 := alHead(r1)
		i2 := alHead(alTail(r1))
		if ((alHead(i1) == 1) &&
			(alHead(alTail(i1)) == dst) &&
			alTruthy(func() any {
				src := nth(2, i1)
				return ((!(src == dst)) && (!(src == tmp)))
			}()) &&
			alTruthy(func() any {
				op2 := alHead(i2)
				return ((op2 == 23) || (op2 == 25) || (op2 == 26) || (op2 == 27) || (op2 == 37))
			}()) &&
			(alHead(alTail(i2)) == dst) &&
			(nth(2, i2) == tmp) &&
			alTruthy(xaBeX64PeepDeadRrP(tmp, alTail(alTail(r1)), refM, 12))) {
			return []any{alHead(i2), dst, nth(2, i1)}
		} else {
			return nil
		}
	}
}

// True when conditional-jump code `cc` reads only SF or ZF (never OF or CF), matching `add`/`sub` identically to `test r, r`.
// local
func xaBeX64PpSfZfCcP(cc any) any {
	return (alEqual(cc, "s") || alEqual(cc, "ns") || alEqual(cc, "e") || alEqual(cc, "ne"))
}

// Like `xa-be-x64-pp-flags-dead-p`, also counting `mul`/`imul` (`63`/`64`) as flag-clobbering and following `jmp` (`7`).
// local
func xaBeX64PpFlagsDeadJmpP(xs any, ltM any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 63) || (op == 64)) {
			return true
		} else if (op == 7) {
			return xaBeX64PpFlagsDeadJmpP(alGet(ltM, alHead(alTail(ins))), ltM, alWrap((fuel - 1)))
		} else if alTruthy(xaBeX64PpFlagsDeadP([]any{ins}, 2)) {
			return true
		} else if ((op == 0) ||
			(op == 1) ||
			(op == 2) ||
			(op == 3) ||
			(op == 4) ||
			(op == 14) ||
			(op == 38) ||
			(op == 39) ||
			(op == 51) ||
			(op == 186) ||
			(op == 191) ||
			(op == 148)) {
			return xaBeX64PpFlagsDeadJmpP(alTail(xs), ltM, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Fuse `(lea/add/sub d d k) (test d d) (jcc s|ns|e|ne tgt)` into `(add/sub d k) (jcc tgt)` when flags die after `jcc`.
// local
func xaBeX64PpAddJccLoop(xs any, ltM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (((op == 11) ||
				(op == 12) ||
				((op == 14) &&
					(alHead(alTail(ins)) == nth(2, ins)) &&
					(!(nth(3, ins) == 0)) &&
					alTruthy(xaBeX64I32Fits(nth(3, ins))))) &&
			alTruthy(func() any {
				d := alHead(alTail(ins))
				return alAnd(
					(!(d == 4)),
					func() any {
						return alAnd(
							(!(d == 5)),
							func() any {
								return alAnd(
									pairp(r1),
									func() any {
										return alAnd(
											pairp(alTail(r1)),
											func() any {
												return func() any {
													i1 := alHead(r1)
													i2 := alHead(alTail(r1))
													return alAnd(
														(alHead(i1) == 28),
														func() any {
															return alAnd(
																(alHead(alTail(i1)) == d),
																func() any {
																	return alAnd(
																		(nth(2, i1) == d),
																		func() any {
																			return alAnd(
																				((alHead(i2) == 5) || (alHead(i2) == 6)),
																				func() any {
																					return alAnd(
																						xaBeX64PpSfZfCcP(alHead(alTail(i2))),
																						func() any {
																							return alAnd(
																								xaBeX64PpFlagsDeadJmpP(alTail(alTail(r1)), ltM, 16),
																								func() any {
																									return xaBeX64PpFlagsDeadJmpP(alGet(ltM, nth(2, i2)), ltM, 16)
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
			}())) {
			d := alHead(alTail(ins))
			nins := func() any { if (op == 14) { return []any{11, d, nth(3, ins)} }; return ins }()
			return xaBeX64PpAddJccLoop(alTail(alTail(r1)), ltM, alCons(alHead(alTail(r1)), alCons(nins, acc)))
		} else {
			return xaBeX64PpAddJccLoop(r1, ltM, alCons(ins, acc))
		}
	}
}

// Run the `lea/add/sub + test + js/jns/je/jne` flag-fusion pass over x86-64 MIR `ir`.
func xaBeX64PpAddJccPass(ir any) any {
	if (ir == nil) {
		return ir
	} else {
		return xaBeX64PpAddJccLoop(ir, xaBeX64PpLblTails(ir, map[any]any{}), nil)
	}
}

