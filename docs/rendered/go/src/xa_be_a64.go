// [Alien pure view (go) | 133 fns, 0 structs | 0 effectful]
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

// List of AArch64 register names, labels, or symbol strings.
type XaBeA64StrList = []string

// List of 64-bit integer register IDs, offsets, or immediates for AArch64 codegen.
type XaBeA64I64List = []int64

// Pair of 64-bit integers representing AArch64 offsets, bounds, or register pairs.
type XaBeA64I64Pair = struct{ Head int64; Tail int64 }

// Map from integer vreg or slot indices to 64-bit stack frame offsets.
type XaBeA64SlotMap = map[int64]int64

// Association list pairing physical register names with saved stack offsets.
type XaBeA64RegOffList = []struct{ Head string; Tail int64 }

// List of integer register-ID pairs used for AArch64 `stp`/`ldp` pair grouping.
type XaBeA64RegPairList = []struct{ Head int64; Tail int64 }

// Generic association list mapping keys of type `k` to values of type `v`.
type XaBeA64Alist[K any, V any] = []struct{ Head K; Tail V }

// Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
// ([-2^60, 2^60 - 1]) so immediate constants avoid heap bigint boxing.
func xaBeA64FixnumFits(n any) any {
	return ((n >= -1152921504606846976) && (n <= 1152921504606846975))
}

// Check whether a signed integer fits in signed 32-bit range ([-2^31, 2^31 - 1]).
func xaBeA64I32Fits(n any) any {
	return ((n >= -2147483648) && (n <= 2147483647))
}

// Round a non-negative integer up to the next multiple of `align` (used for
// 16B stack frames, 64KiB ELF segments, and static data object alignment).
func xaBeA64AlignUp(n int64, align int64) int64 {
	if ((align <= 1) || (n <= 0)) {
		if (n < 0) {
			return 0
		} else {
			return n
		}
	} else {
		rem := alMod(n, align)
		if alEqual(rem, 0) {
			return n
		} else {
			return (n + (align - rem))
		}
	}
}

// Return the larger of two fixnums; used to compute peak frame staging slots.
func xaBeA64Max2(a int64, b int64) int64 {
	if (a >= b) {
		return a
	} else {
		return b
	}
}

// Fast O(1) AIR opcode symbol extractor avoiding string allocation when already a symbol.
func xaBeA64OpSym(op any) any {
	if symbolp(op) {
		return op
	} else if stringp(op) {
		return alSym(op)
	} else {
		return alSym(alStr(op))
	}
}

// Fast AIR opcode string extractor using zero-alloc `symbol-to-string` when already a symbol.
func xaBeA64OpStr(op any) any {
	if stringp(op) {
		return op
	} else if symbolp(op) {
		return alStr(op)
	} else {
		return alStr(op)
	}
}

// Structural list membership predicate used for forbidden-register filtering and selftests.
func xaBeA64InListP[A any](x A, xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaBeA64InListP(x, alTail(xs))
	}
}

// Tail-recursive helper concatenating diagnostic entries with "; " separators.
func xaBeA64JoinErrsLoop(errs any, acc any) any {
	if (errs == nil) {
		return acc
	} else if pairp(errs) {
		s := func() any { if stringp(alHead(errs)) { return alHead(errs) }; return formatSexp(alHead(errs)) }()
		return xaBeA64JoinErrsLoop(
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

// Format a list of verifier or IR-checker error values into a single message string.
func xaBeA64JoinErrs(errs any) any {
	return xaBeA64JoinErrsLoop(errs, "")
}

// Decode an ASCII hex character ('0'-'9', 'a'-'f', 'A'-'F') to 0..15, or -1.
func xaBeA64HexDigit(cc int64) int64 {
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
func xaBeA64ParseHexLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		d := xaBeA64HexDigit(alAt(s, i))
		if (d < 0) {
			return acc
		} else {
			return xaBeA64ParseHexLoop(s, alWrap((i + 1)), n, ((acc * 16) + d))
		}
	}
}

// Reinterpret an unsigned 64-bit value above INT64_MAX as a signed two's-complement i64.
func xaBeA64U64ToI64(u any) any {
	if (u > 9223372036854775807) {
		return (u - alBigInt("18446744073709551616"))
	} else {
		return u
	}
}

// Parse a "0x..." float bit-pattern literal into a signed 64-bit integer.
func xaBeA64ParseHexI64(s any) any {
	return xaBeA64U64ToI64(xaBeA64ParseHexLoop(s, 2, alLen(s), 0))
}

// Map symbolic IEEE-754 special literals (+inf, -inf, nan) to their signed 64-bit encodings.
func xaBeA64FloatSpecialBits(s any) any {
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
func xaBeA64NormQvalPushVec(v any, i any, n any, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaBeA64NormQvalPushVec(v, alWrap((i - 1)), n, alCons([]any{alSym("eval"), alVecRef(v, i)}, stk))
	}
}

// Convert a compile-time map literal into an association list for quote initialization.
func xaBeA64NormQvalMapAlist[Tk any, Tv any](ks []Tk, m map[Tk]Tv, acc XaBeA64Alist[Tk, Tv]) XaBeA64Alist[Tk, Tv] {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaBeA64NormQvalMapAlist(alTail(ks), m, alCons(alCons(k, m[k]), acc))
	}
}

// Iterative stack machine rewriting nested vectors and maps in quoted AIR data
// into tagged __xa_vec_lit / __xa_map_lit lists for module quote interning.
func xaBeA64NormQvalLoop(stk any, valstk any) any {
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
				alist := xaBeA64NormQvalMapAlist(mapKeys(x), x, nil)
				return xaBeA64NormQvalLoop(
					alCons([]any{alSym("eval"), alist}, alCons([]any{alSym("mkmap")}, rem)),
					valstk,
				)
			} else if vecp(x) {
				n := alLen(x)
				return xaBeA64NormQvalLoop(
					xaBeA64NormQvalPushVec(x, alWrap((n - 1)), n, alCons([]any{alSym("mkvec"), n}, rem)),
					valstk,
				)
			} else if pairp(x) {
				return xaBeA64NormQvalLoop(
					alCons([]any{alSym("eval"), alHead(x)}, alCons([]any{alSym("eval"), alTail(x)}, alCons([]any{alSym("mkcons")}, rem))),
					valstk,
				)
			} else {
				return xaBeA64NormQvalLoop(rem, alCons(x, valstk))
			}
		} else if alEq(tag, alSym("mkcons")) {
			d := alHead(valstk)
			a := alHead(alTail(valstk))
			return xaBeA64NormQvalLoop(rem, alCons(alCons(a, d), alTail(alTail(valstk))))
		} else if alEq(tag, alSym("mkmap")) {
			return xaBeA64NormQvalLoop(rem, alCons(alCons(alSym("__xa_map_lit"), alHead(valstk)), alTail(valstk)))
		} else if alEq(tag, alSym("mkvec")) {
			return xaBeA64NormQvalTake(nth(1, cmd), rem, valstk, nil)
		} else {
			return xaBeA64NormQvalLoop(rem, valstk)
		}
	}
}

// Pop k normalized elements from the value stack and wrap them in a __xa_vec_lit list.
func xaBeA64NormQvalTake(k any, rem any, valstk any, acc any) any {
	if (k <= 0) {
		return xaBeA64NormQvalLoop(rem, alCons(alCons(alSym("__xa_vec_lit"), acc), valstk))
	} else {
		return xaBeA64NormQvalTake(alWrap((k - 1)), rem, alTail(valstk), alCons(alHead(valstk), acc))
	}
}

// Normalize a quoted constant datum so xa-cmod-add-quote and init-qval can serialize it.
func xaBeA64NormQval(x any) any {
	return xaBeA64NormQvalLoop([]any{[]any{alSym("eval"), x}}, nil)
}

// Resolve an AIR function name to its AArch64 code label, defaulting to "xfn_<name>".
func xaBeA64FnLbl(fname any, fnLblMap any) any {
	h := func() any { if (fnLblMap == nil) { return nil }; return alGet(fnLblMap, fname) }()
	if (h == nil) {
		return alCat("xfn_", fname)
	} else {
		return nth(0, h)
	}
}

// Resolve a function or __xa_b_ builtin name to its static closure label, keeping
// builtin closures protected from user function-map overrides.
func xaBeA64CloLbl(fname any, fnLblMap any) any {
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

// Look up a compiled function's declared fixed arity in the label map, or -1.
func xaBeA64FnArity(fname any, fnLblMap any) any {
	h := func() any { if (fnLblMap == nil) { return nil }; return alGet(fnLblMap, fname) }()
	if (h == nil) {
		return -1
	} else {
		return nth(2, h)
	}
}

// Tail-recursively copy elements of a vector into a list.
func xaBeA64VecToListLoop[A any](v []A, i int64, n int64, acc []A) []A {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeA64VecToListLoop(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Convert a vector datum into a list (passing lists through unchanged) for data emission.
func xaBeA64VecToList(v any) any {
	if vecp(v) {
		return xaBeA64VecToListLoop(v, 0, alLen(v), nil)
	} else {
		return v
	}
}

// Map AArch64 (and x86-alias) condition code strings or 4-bit integers to ARMv8 cond nibble 0..15.
func xaBeA64CcCode(cc any) any {
	if (alEqual(cc, "eq") || alEqual(cc, "e")) {
		return 0
	} else if alEqual(cc, "ne") {
		return 1
	} else if (alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) {
		return 2
	} else if (alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) {
		return 3
	} else if (alEqual(cc, "mi") || alEqual(cc, "s")) {
		return 4
	} else if (alEqual(cc, "pl") || alEqual(cc, "ns")) {
		return 5
	} else if (alEqual(cc, "vs") || alEqual(cc, "o")) {
		return 6
	} else if (alEqual(cc, "vc") || alEqual(cc, "no")) {
		return 7
	} else if (alEqual(cc, "hi") || alEqual(cc, "a")) {
		return 8
	} else if (alEqual(cc, "ls") || alEqual(cc, "be")) {
		return 9
	} else if alEqual(cc, "ge") {
		return 10
	} else if (alEqual(cc, "lt") || alEqual(cc, "l")) {
		return 11
	} else if (alEqual(cc, "gt") || alEqual(cc, "g")) {
		return 12
	} else if alEqual(cc, "le") {
		return 13
	} else if alEqual(cc, "al") {
		return 14
	} else if alEqual(cc, "nv") {
		return 15
	} else if numberp(cc) {
		return (cc & 15)
	} else {
		panic(alCat("Unknown AArch64 cond: ", alStr(cc)))
	}
}

// Return the inverted ARMv8 condition mnemonic (used for fallthrough branches and far-branch widening).
func xaBeA64InvertCc(cc any) any {
	__xar_case_k := xaBeA64CcCode(cc)
	switch __xar_case_k {
	case 0:
		return "ne"
	case 1:
		return "eq"
	case 2:
		return "cc"
	case 3:
		return "cs"
	case 4:
		return "pl"
	case 5:
		return "mi"
	case 6:
		return "vc"
	case 7:
		return "vs"
	case 8:
		return "ls"
	case 9:
		return "hi"
	case 10:
		return "lt"
	case 11:
		return "ge"
	case 12:
		return "le"
	case 13:
		return "gt"
	case 14:
		return "nv"
	case 15:
		return "al"
	default:
		return "ne"
	}
}

// Raise a formatted AArch64 encoder bounds error out-of-line so hot `chk-*` validators stay small enough to inline.
// local
func xaBeA64ChkErr(pfx any, what any, v any) any {
	panic(alCat(pfx, alCat(what, alCat(": ", alStr(v)))))
}

// Validate that a hardware register index is an integer in 0..31 before bit-packing.
func xaBeA64ChkReg31(r any, what any) any {
	if (numberp(r) && (!f64p(r)) && (r >= 0) && (r <= 31)) {
		return r
	} else {
		return xaBeA64ChkErr("Invalid AArch64 register for ", what, r)
	}
}

// Bounds-check an unsigned immediate field against [0, max] during instruction encoding.
func xaBeA64ChkU(v any, max_2 any, what any) any {
	if (numberp(v) && (v >= 0) && (v <= max_2)) {
		return v
	} else {
		return xaBeA64ChkErr("Invalid AArch64 ", what, v)
	}
}

// Bounds-check a signed immediate field against [lo, hi] during instruction encoding.
func xaBeA64ChkS(v any, lo any, hi any, what any) any {
	if (numberp(v) && (v >= lo) && (v <= hi)) {
		return v
	} else {
		return xaBeA64ChkErr("Invalid AArch64 ", what, v)
	}
}

// Mask an encoded AArch64 instruction word to 32 unsigned bits.
func xaBeA64U32(w any) any {
	return (w & 4294967295)
}

// Encode a 64-bit move-wide instruction (MOVZ/MOVK/MOVN) with imm16 and 16-bit lane shift hw (0..3).
func xaBeA64MovwWord(base any, rd any, imm16 any, hw any) any {
	return xaBeA64U32((base | (alWrap(alShl(xaBeA64ChkU(hw, 3, "movw hw"), 21)) | (alWrap(alShl(xaBeA64ChkU(imm16, 65535, "movw imm16"), 5)) | xaBeA64ChkReg31(rd, "movw rd")))))
}

// Encode a standard 3-register ARMv8 data-processing/FP instruction word (rd, rn, rm).
func xaBeA64Dproc2Word(base any, rd any, rn any, rm any) any {
	return xaBeA64U32((base | (alWrap(alShl(xaBeA64ChkReg31(rm, "rm"), 16)) | (alWrap(alShl(xaBeA64ChkReg31(rn, "rn"), 5)) | xaBeA64ChkReg31(rd, "rd")))))
}

// Encode a shifted 3-register ARMv8 ALU/logical instruction word (rd, rn, rm, shift 0..63).
func xaBeA64Dproc2ShWord(base any, rd any, rn any, rm any, sh any) any {
	return xaBeA64U32((xaBeA64Dproc2Word(base, rd, rn, rm) | alWrap(alShl(xaBeA64ChkU(sh, 63, "shift"), 10))))
}

// Encode a 4-register ARMv8 multiply-accumulate instruction word (MADD/MSUB/FMADD: rd, rn, rm, ra).
func xaBeA64Dproc3Word(base any, rd any, rn any, rm any, ra any) any {
	return xaBeA64U32((base | (alWrap(alShl(xaBeA64ChkReg31(rm, "rm"), 16)) | (alWrap(alShl(xaBeA64ChkReg31(ra, "ra"), 10)) | (alWrap(alShl(xaBeA64ChkReg31(rn, "rn"), 5)) | xaBeA64ChkReg31(rd, "rd"))))))
}

// Encode an ARMv8 12-bit unsigned immediate ALU/load-store word (rd, rn, imm12).
func xaBeA64Imm12Word(base any, rd any, rn any, imm12 any) any {
	return xaBeA64U32((base | (alWrap(alShl(xaBeA64ChkU(imm12, 4095, "imm12"), 10)) | (alWrap(alShl(xaBeA64ChkReg31(rn, "rn"), 5)) | xaBeA64ChkReg31(rd, "rd")))))
}

// Encode an ARMv8 logical-immediate or bitfield instruction word (N, immr, imms, rn, rd).
func xaBeA64BitmWord(base any, rd any, rn any, n any, immr any, imms any) any {
	return xaBeA64U32((base | (alWrap(alShl((n & 1), 22)) | (alWrap(alShl(xaBeA64ChkU(immr, 63, "immr"), 16)) | (alWrap(alShl(xaBeA64ChkU(imms, 63, "imms"), 10)) | (alWrap(alShl(xaBeA64ChkReg31(rn, "rn"), 5)) | xaBeA64ChkReg31(rd, "rd")))))))
}

// Encode an ARMv8 unscaled load/store (LDUR*/STUR*) with 9-bit signed byte offset [-256, 255].
func xaBeA64LdstUnscaledWord(base any, rt any, rn any, simm9 any) any {
	s := xaBeA64ChkS(simm9, -256, 255, "simm9")
	return xaBeA64U32((base | (alWrap(alShl((s & 511), 12)) | (alWrap(alShl(xaBeA64ChkReg31(rn, "rn"), 5)) | xaBeA64ChkReg31(rt, "rt")))))
}

// Encode an ARMv8 register-offset load/store `[Xn, Xm, LSL #scale]` with S-bit scaling toggle (0 or 1, else raises).
func xaBeA64LdstRegWord(base any, rt any, rn any, rm any, sbit any) any {
	return xaBeA64U32((base | (alWrap(alShl(xaBeA64ChkReg31(rm, "rm"), 16)) | (alWrap(alShl(xaBeA64ChkU(sbit, 1, "ldst-reg S bit"), 12)) | (alWrap(alShl(xaBeA64ChkReg31(rn, "rn"), 5)) | xaBeA64ChkReg31(rt, "rt"))))))
}

// Encode an ARMv8 unsigned scaled-offset load/store (LDR*/STR*), verifying alignment and imm12 range via bit-shifts.
func xaBeA64LdstScaledWord(base any, rt any, rn any, off any, scale any) any {
	lg := func() any {
		__xar_case_k := scale
		switch __xar_case_k {
		case 1:
			return 0
		case 2:
			return 1
		case 4:
			return 2
		case 8:
			return 3
		case 16:
			return 4
		default:
			return -1
		}
	}()
	u := xaBeA64ChkU(
		off,
		func() any { if (lg >= 0) { return alWrap(alShl(4095, lg)) }; return (4095 * scale) }(),
		"scaled offset",
	)
	if (lg >= 0) {
		if (!((u & alWrap((scale - 1))) == 0)) {
			panic(alCat("Unaligned scaled offset: ", alStr(off)))
		} else {
			return xaBeA64Imm12Word(base, rt, rn, alShr(u, lg))
		}
	} else if (!(alMod(u, scale) == 0)) {
		panic(alCat("Unaligned scaled offset: ", alStr(off)))
	} else {
		return xaBeA64Imm12Word(base, rt, rn, alDiv(u, scale))
	}
}

// Encode an ARMv8 64-bit register-pair load/store (STP/LDP pre, post, or signed offset) with simm7.
func xaBeA64PairWord(base any, rt1 any, rt2 any, rn any, simm7 any) any {
	s := xaBeA64ChkS(simm7, -64, 63, "pair simm7")
	return xaBeA64U32((base | (alWrap(alShl((s & 127), 15)) | (alWrap(alShl(xaBeA64ChkReg31(rt2, "rt2"), 10)) | (alWrap(alShl(xaBeA64ChkReg31(rn, "rn"), 5)) | xaBeA64ChkReg31(rt1, "rt1"))))))
}

// NEON (AdvSIMD) integer arrangement bits Q<<30 | size<<22 for `b8 b16 h4 h8 s2 s4 d2`; `d2-ok` is nil for the
// ops that reserve 64-bit lanes (MUL, MLA). Raises on any other arrangement.
func xaBeA64VArrBits(arr any, d2Ok any) any {
	__xar_case_k := arr
	switch __xar_case_k {
	case alSym("b8"):
		return 0
	case alSym("b16"):
		return 1073741824
	case alSym("h4"):
		return 4194304
	case alSym("h8"):
		return 1077936128
	case alSym("s2"):
		return 8388608
	case alSym("s4"):
		return 1082130432
	case alSym("d2"):
		if alTruthy(d2Ok) {
			return 1086324736
		} else {
			panic("Invalid AArch64 NEON arrangement d2 for this op")
		}
	default:
		panic(alCat("Invalid AArch64 NEON arrangement: ", alStr(arr)))
	}
}

// NEON floating-point arrangement bits Q<<30 | sz<<22 for `s2 s4 d2` (bit 23 belongs to the FP opcode).
func xaBeA64VFpArrBits(arr any) any {
	__xar_case_k := arr
	switch __xar_case_k {
	case alSym("s2"):
		return 0
	case alSym("s4"):
		return 1073741824
	case alSym("d2"):
		return 1077936128
	default:
		panic(alCat("Invalid AArch64 NEON FP arrangement: ", alStr(arr)))
	}
}

// Element width in bits of a NEON arrangement symbol.
func xaBeA64VArrEbits(arr any) any {
	__xar_case_k := arr
	switch __xar_case_k {
	case alSym("b8"), alSym("b16"):
		return 8
	case alSym("h4"), alSym("h8"):
		return 16
	case alSym("s2"), alSym("s4"):
		return 32
	case alSym("d2"):
		return 64
	default:
		panic(alCat("Invalid AArch64 NEON arrangement: ", alStr(arr)))
	}
}

// NEON across-lanes (ADDV/SMINV/SMAXV) arrangement bits: as xa-be-a64-v-arr-bits minus the reserved s2 and d2.
func xaBeA64VAcrossBits(arr any) any {
	if alEq(arr, alSym("s2")) {
		panic("Invalid AArch64 NEON across-lanes arrangement s2")
	} else {
		return xaBeA64VArrBits(arr, nil)
	}
}

// Encode a NEON shift-by-immediate (USHR/USRA): immh:immb = 2*esize - shift for a shift of 1..esize bits; only
// the Q bit of the arrangement is used (immh carries the element size).
func xaBeA64VShrWord(base any, arr any, rd any, rn any, sh any) any {
	eb := xaBeA64VArrEbits(arr)
	s := xaBeA64ChkS(sh, 1, eb, "NEON shift")
	qbit := (xaBeA64VArrBits(arr, true) & 1073741824)
	return xaBeA64Dproc2Word(
		((base | qbit) | alWrap(alShl(alWrap((alWrap((2 * eb)) - s)), 16))),
		rd,
		rn,
		0,
	)
}

// imm5 field of a NEON element copy (DUP/UMOV/SMOV): index << (log2(bytes) + 1) | 1 << log2(bytes), the index
// ranging over one 128-bit register.
func xaBeA64VImm5(ebits any, idx any) any {
	lg := func() any {
		__xar_case_k := ebits
		switch __xar_case_k {
		case 8:
			return 0
		case 16:
			return 1
		case 32:
			return 2
		case 64:
			return 3
		default:
			panic("Invalid AArch64 NEON element width")
		}
	}()
	return (alWrap(alShl(xaBeA64ChkU(idx, alWrap((alShr(16, lg) - 1)), "NEON lane index"), alWrap((lg + 1)))) | alWrap(alShl(1, lg)))
}

// Encode a NEON element copy word: base | imm5<<16 | Rn<<5 | Rd (imm5 occupies the 3-register Rm field).
func xaBeA64VCopyWord(base any, ebits any, rd any, rn any, idx any) any {
	return xaBeA64Dproc2Word(base, rd, rn, xaBeA64VImm5(ebits, idx))
}

// Look up a label's resolved virtual address in the assembler symbol table, enforcing code-label checks.
func xaBeA64LookupLbl(name any, lbls any, codeP any) any {
	info := func() any { if (lbls == nil) { return nil }; return alGet(lbls, name) }()
	if (info == nil) {
		panic(alCat("Unknown AArch64 label: ", alStr(name)))
	} else if pairp(info) {
		if (alTruthy(codeP) && (alTail(info) == nil)) {
			panic(alCat("AArch64 code label required: ", alStr(name)))
		} else {
			return alHead(info)
		}
	} else {
		return info
	}
}

// Encode a 2-instruction `ADRP rd, page; ADD rd, rd, #pageoff` PC-relative address sequence (±4 GiB).
func xaBeA64AdrpWordsAddr(rd any, tgtVaddr any, pcVaddr any) any {
	pcPage := alShr(pcVaddr, 12)
	tgtPage := alShr(tgtVaddr, 12)
	imm21 := (tgtPage - pcPage)
	_chk := xaBeA64ChkS(imm21, -1048576, 1048575, "adrp imm21")
	immlo := (imm21 & 3)
	immhi := (alShr(imm21, 2) & 524287)
	w0 := xaBeA64U32((2415919104 | (alWrap(alShl(immlo, 29)) | (alWrap(alShl(immhi, 5)) | xaBeA64ChkReg31(rd, "adrp rd")))))
	__th_1 := (tgtVaddr & 4095)
	__th_2 := xaBeA64Imm12Word(2432696320, rd, rd, __th_1)
	return alCons(w0, __th_2)
}

// Resolve a label address and encode its 2-word ADRP+ADD sequence relative to pc-vaddr.
func xaBeA64AdrpWords(rd any, lbl any, pcVaddr any, lbls any) any {
	return xaBeA64AdrpWordsAddr(rd, xaBeA64LookupLbl(lbl, lbls, nil), pcVaddr)
}

// Encode a 2-word `ADRP rd, page; ADD rd, rd, #(pageoff + addend)` for an 8B-aligned label and tag addend in 0..7.
func xaBeA64AdrpAddWordsAddr(rd any, tgtVaddr any, addend any, pcVaddr any) any {
	_a := xaBeA64ChkU(addend, 7, "adrp addend")
	_al := func() any { if ((tgtVaddr & 7) == 0) { return true }; return func() any { panic("Unaligned AArch64 adr-lbl-add target") }() }()
	_r := func() any { if (numberp(rd) && (!f64p(rd)) && (rd >= 0) && (rd <= 30)) { return rd }; return func() any { panic(alCat("Invalid AArch64 adr-lbl-add rd: ", alStr(rd))) }() }()
	pcPage := alShr(pcVaddr, 12)
	tgtPage := alShr(tgtVaddr, 12)
	imm21 := (tgtPage - pcPage)
	_chk := xaBeA64ChkS(imm21, -1048576, 1048575, "adrp imm21")
	immlo := (imm21 & 3)
	immhi := (alShr(imm21, 2) & 524287)
	w0 := xaBeA64U32((2415919104 | (alWrap(alShl(immlo, 29)) | (alWrap(alShl(immhi, 5)) | rd))))
	w1 := xaBeA64Imm12Word(2432696320, rd, rd, alWrap(((tgtVaddr & 4095) + addend)))
	return alCons(w0, w1)
}

// Resolve a label and encode its 2-word `ADRP + ADD #(pageoff + addend)` tagged-address sequence.
func xaBeA64AdrpAddWords(rd any, lbl any, addend any, pcVaddr any, lbls any) any {
	return xaBeA64AdrpAddWordsAddr(rd, xaBeA64LookupLbl(lbl, lbls, nil), addend, pcVaddr)
}

// Encode a 2-word `ADRP rt, page; LDR rt, [rt, #pageoff]` for an 8B-aligned global label.
func xaBeA64AdrpLdrWordsAddr(rt any, tgtVaddr any, pcVaddr any) any {
	_al := func() any { if ((tgtVaddr & 7) == 0) { return true }; return func() any { panic("Unaligned AArch64 adr-ldr-x target") }() }()
	_r := func() any { if (numberp(rt) && (!f64p(rt)) && (rt >= 0) && (rt <= 30)) { return rt }; return func() any { panic(alCat("Invalid AArch64 adr-ldr-x rt: ", alStr(rt))) }() }()
	pcPage := alShr(pcVaddr, 12)
	tgtPage := alShr(tgtVaddr, 12)
	imm21 := (tgtPage - pcPage)
	_chk := xaBeA64ChkS(imm21, -1048576, 1048575, "adrp imm21")
	immlo := (imm21 & 3)
	immhi := (alShr(imm21, 2) & 524287)
	w0 := xaBeA64U32((2415919104 | (alWrap(alShl(immlo, 29)) | (alWrap(alShl(immhi, 5)) | rt))))
	w1 := xaBeA64LdstScaledWord(4181721088, rt, rt, (tgtVaddr & 4095), 8)
	return alCons(w0, w1)
}

// Resolve an 8B-aligned label and encode its 2-word `ADRP + LDR` global load sequence.
func xaBeA64AdrpLdrWords(rt any, lbl any, pcVaddr any, lbls any) any {
	return xaBeA64AdrpLdrWordsAddr(rt, xaBeA64LookupLbl(lbl, lbls, nil), pcVaddr)
}

// Encode a 2-word `ADRP rd, page; STR rt, [rd, #pageoff]` for an 8B-aligned global label (`rt != rd`).
func xaBeA64AdrpStrWordsAddr(rt any, rd any, tgtVaddr any, pcVaddr any) any {
	_al := func() any { if ((tgtVaddr & 7) == 0) { return true }; return func() any { panic("Unaligned AArch64 adr-str-x target") }() }()
	_r := func() any { if (numberp(rd) && (!f64p(rd)) && (rd >= 0) && (rd <= 30) && (!(alEqual(rt, rd)))) { return rd }; return func() any { panic(alCat("Invalid AArch64 adr-str-x rd: ", alStr(rd))) }() }()
	pcPage := alShr(pcVaddr, 12)
	tgtPage := alShr(tgtVaddr, 12)
	imm21 := (tgtPage - pcPage)
	_chk := xaBeA64ChkS(imm21, -1048576, 1048575, "adrp imm21")
	immlo := (imm21 & 3)
	immhi := (alShr(imm21, 2) & 524287)
	w0 := xaBeA64U32((2415919104 | (alWrap(alShl(immlo, 29)) | (alWrap(alShl(immhi, 5)) | rd))))
	w1 := xaBeA64LdstScaledWord(4177526784, rt, rd, (tgtVaddr & 4095), 8)
	return alCons(w0, w1)
}

// Resolve an 8B-aligned label and encode its 2-word `ADRP + STR` global store sequence.
func xaBeA64AdrpStrWords(rt any, rd any, lbl any, pcVaddr any, lbls any) any {
	return xaBeA64AdrpStrWordsAddr(rt, rd, xaBeA64LookupLbl(lbl, lbls, nil), pcVaddr)
}

// Encode an unconditional PC-relative branch (`B`/`BL`) from a 4-byte-aligned ±128 MiB byte delta.
func xaBeA64BranchDeltaWord(base any, delta any, lbl any) any {
	if ((delta >= -134217728) && (delta < 134217728) && ((delta & 3) == 0)) {
		return xaBeA64U32((base | (alShr(delta, 2) & 67108863)))
	} else {
		panic(alCat("AArch64 branch target out of ±128MiB range: ", alStr(lbl)))
	}
}

// Resolve a code label and encode a PC-relative `B` or `BL` instruction word.
func xaBeA64BranchWord(base any, lbl any, pcVaddr any, lbls any) any {
	tgt := xaBeA64LookupLbl(lbl, lbls, true)
	return xaBeA64BranchDeltaWord(base, (tgt - pcVaddr), lbl)
}

// Encode `B.<cond> label` within ARMv8's ±1 MiB signed imm19 branch range.
func xaBeA64BcondWord(cc any, lbl any, pcVaddr any, lbls any) any {
	tgt := xaBeA64LookupLbl(lbl, lbls, true)
	delta := (tgt - pcVaddr)
	code := xaBeA64CcCode(cc)
	if ((delta >= -1048576) && (delta < 1048576) && ((delta & 3) == 0)) {
		return xaBeA64U32((1409286144 | (alWrap(alShl((alShr(delta, 2) & 524287), 5)) | code)))
	} else {
		panic(alCat("AArch64 b.cond target out of ±1MiB range: ", alStr(lbl)))
	}
}

// Encode a widened 8-byte conditional branch (`B.!cond +8; B label`, or `B label; NOP` for AL/NV)
// to reach targets beyond ±1 MiB up to ±128 MiB.
func xaBeA64BcondFarWords(cc any, lbl any, pcVaddr any, lbls any) any {
	c := xaBeA64CcCode(cc)
	if (c >= 14) {
		return alCons(xaBeA64BranchWord(335544320, lbl, pcVaddr, lbls), 3573751839)
	} else {
		inv := xaBeA64CcCode(xaBeA64InvertCc(cc))
		w0 := xaBeA64U32((1409286144 | (alWrap(alShl(2, 5)) | inv)))
		w1 := xaBeA64BranchWord(335544320, lbl, (pcVaddr + 4), lbls)
		return alCons(w0, w1)
	}
}

// Encode `CBZ`/`CBNZ Xt, label` within ARMv8's ±1 MiB signed imm19 range.
func xaBeA64CbzWord(isNz any, rt any, lbl any, pcVaddr any, lbls any) any {
	tgt := xaBeA64LookupLbl(lbl, lbls, true)
	delta := (tgt - pcVaddr)
	base := func() any { if alTruthy(isNz) { return 3036676096 }; return 3019898880 }()
	r := xaBeA64ChkReg31(rt, "cbz rt")
	if ((delta >= -1048576) && (delta < 1048576) && ((delta & 3) == 0)) {
		return xaBeA64U32((base | (alWrap(alShl((alShr(delta, 2) & 524287), 5)) | r)))
	} else {
		panic(alCat("AArch64 cbz/cbnz target out of ±1MiB range: ", alStr(lbl)))
	}
}

// Encode a widened 8-byte `CB(N)Z Xt, +8; B label` branch for targets beyond ±1 MiB.
func xaBeA64CbzFarWords(isNz any, rt any, lbl any, pcVaddr any, lbls any) any {
	invBase := func() any { if alTruthy(isNz) { return 3019898880 }; return 3036676096 }()
	r := xaBeA64ChkReg31(rt, "cbz rt")
	w0 := xaBeA64U32((invBase | (alWrap(alShl(2, 5)) | r)))
	w1 := xaBeA64BranchWord(335544320, lbl, (pcVaddr + 4), lbls)
	return alCons(w0, w1)
}

// Encode `TBZ`/`TBNZ Xt, #bit, label` within ARMv8's ±32 KiB signed imm14 range.
func xaBeA64TbzWord(isNz any, rt any, bit any, lbl any, pcVaddr any, lbls any) any {
	tgt := xaBeA64LookupLbl(lbl, lbls, true)
	delta := (tgt - pcVaddr)
	base := func() any { if alTruthy(isNz) { return 922746880 }; return 905969664 }()
	b := xaBeA64ChkU(bit, 63, "tbz bit")
	b5 := alShr(b, 5)
	b40 := (b & 31)
	r := xaBeA64ChkReg31(rt, "tbz rt")
	if ((delta >= -32768) && (delta < 32768) && ((delta & 3) == 0)) {
		return xaBeA64U32((base | (alWrap(alShl(b5, 31)) | (alWrap(alShl(b40, 19)) | (alWrap(alShl((alShr(delta, 2) & 16383), 5)) | r)))))
	} else {
		panic(alCat("AArch64 tbz/tbnz target out of ±32KiB range: ", alStr(lbl)))
	}
}

// Encode a widened 8-byte `TB(N)Z Xt, #bit, +8; B label` branch for targets beyond ±32 KiB.
func xaBeA64TbzFarWords(isNz any, rt any, bit any, lbl any, pcVaddr any, lbls any) any {
	invBase := func() any { if alTruthy(isNz) { return 905969664 }; return 922746880 }()
	b := xaBeA64ChkU(bit, 63, "tbz bit")
	b5 := alShr(b, 5)
	b40 := (b & 31)
	r := xaBeA64ChkReg31(rt, "tbz rt")
	w0 := xaBeA64U32((invBase | (alWrap(alShl(b5, 31)) | (alWrap(alShl(b40, 19)) | (alWrap(alShl(2, 5)) | r)))))
	w1 := xaBeA64BranchWord(335544320, lbl, (pcVaddr + 4), lbls)
	return alCons(w0, w1)
}

// Assemble one symbolic AArch64 IR instruction into its 32-bit little-endian ARMv8-A machine word.
func xaBeA64InstWord(ins any, pcVaddr any, lbls any) any {
	op := alHead(ins)
	args := alTail(ins)
	a1 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	r1 := func() any { if pairp(args) { return alTail(args) }; return nil }()
	a2 := func() any { if pairp(r1) { return alHead(r1) }; return nil }()
	r2 := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
	a3 := func() any { if pairp(r2) { return alHead(r2) }; return nil }()
	r3 := func() any { if pairp(r2) { return alTail(r2) }; return nil }()
	a4 := func() any { if pairp(r3) { return alHead(r3) }; return nil }()
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"):
		return xaBeA64MovwWord(3531603968, a1, a2, a3)
	case alSym("movk"):
		return xaBeA64MovwWord(4068474880, a1, a2, a3)
	case alSym("movn"):
		return xaBeA64MovwWord(2457862144, a1, a2, a3)
	case alSym("mov-rr"):
		if ((a1 == 31) || (a2 == 31)) {
			return xaBeA64Imm12Word(2432696320, a1, a2, 0)
		} else {
			return xaBeA64Dproc2Word(2852126720, a1, 31, a2)
		}
	case alSym("add-r"):
		return xaBeA64Dproc2Word(2332033024, a1, a2, a3)
	case alSym("adds-r"):
		return xaBeA64Dproc2Word(2868903936, a1, a2, a3)
	case alSym("sub-r"):
		return xaBeA64Dproc2Word(3405774848, a1, a2, a3)
	case alSym("subs-r"):
		return xaBeA64Dproc2Word(3942645760, a1, a2, a3)
	case alSym("add-r-lsl"):
		return xaBeA64Dproc2ShWord(2332033024, a1, a2, a3, a4)
	case alSym("add-r-lsr"):
		return xaBeA64Dproc2ShWord(2336227328, a1, a2, a3, a4)
	case alSym("add-r-asr"):
		return xaBeA64Dproc2ShWord(2340421632, a1, a2, a3, a4)
	case alSym("sub-r-lsl"):
		return xaBeA64Dproc2ShWord(3405774848, a1, a2, a3, a4)
	case alSym("sub-r-lsr"):
		return xaBeA64Dproc2ShWord(3409969152, a1, a2, a3, a4)
	case alSym("sub-r-asr"):
		return xaBeA64Dproc2ShWord(3414163456, a1, a2, a3, a4)
	case alSym("and-r-lsl"):
		return xaBeA64Dproc2ShWord(2315255808, a1, a2, a3, a4)
	case alSym("and-r-lsr"):
		return xaBeA64Dproc2ShWord(2319450112, a1, a2, a3, a4)
	case alSym("and-r-asr"):
		return xaBeA64Dproc2ShWord(2323644416, a1, a2, a3, a4)
	case alSym("orr-r-lsl"):
		return xaBeA64Dproc2ShWord(2852126720, a1, a2, a3, a4)
	case alSym("orr-r-lsr"):
		return xaBeA64Dproc2ShWord(2856321024, a1, a2, a3, a4)
	case alSym("orr-r-asr"):
		return xaBeA64Dproc2ShWord(2860515328, a1, a2, a3, a4)
	case alSym("eor-r-lsl"):
		return xaBeA64Dproc2ShWord(3388997632, a1, a2, a3, a4)
	case alSym("eor-r-lsr"):
		return xaBeA64Dproc2ShWord(3393191936, a1, a2, a3, a4)
	case alSym("eor-r-asr"):
		return xaBeA64Dproc2ShWord(3397386240, a1, a2, a3, a4)
	case alSym("add-ext"):
		return xaBeA64Dproc2Word(2334154752, a1, a2, a3)
	case alSym("sub-ext"):
		return xaBeA64Dproc2Word(3407896576, a1, a2, a3)
	case alSym("cmp-sp"):
		return xaBeA64Dproc2Word(3944767488, 31, a1, a2)
	case alSym("add-i"):
		return xaBeA64Imm12Word(2432696320, a1, a2, a3)
	case alSym("add-i12"):
		return xaBeA64Imm12Word(2436890624, a1, a2, a3)
	case alSym("sub-i"):
		return xaBeA64Imm12Word(3506438144, a1, a2, a3)
	case alSym("sub-i12"):
		return xaBeA64Imm12Word(3510632448, a1, a2, a3)
	case alSym("adds-i"):
		return xaBeA64Imm12Word(2969567232, a1, a2, a3)
	case alSym("adds-i12"):
		return xaBeA64Imm12Word(2973761536, a1, a2, a3)
	case alSym("subs-i"):
		return xaBeA64Imm12Word(4043309056, a1, a2, a3)
	case alSym("subs-i12"):
		return xaBeA64Imm12Word(4047503360, a1, a2, a3)
	case alSym("cmp-r"):
		return xaBeA64Dproc2Word(3942645760, 31, a1, a2)
	case alSym("cmp-r-lsl"):
		return xaBeA64Dproc2ShWord(3942645760, 31, a1, a2, a3)
	case alSym("cmp-r-lsr"):
		return xaBeA64Dproc2ShWord(3946840064, 31, a1, a2, a3)
	case alSym("cmp-r-asr"):
		return xaBeA64Dproc2ShWord(3951034368, 31, a1, a2, a3)
	case alSym("cmp-i"):
		return xaBeA64Imm12Word(4043309056, 31, a1, a2)
	case alSym("ccmp-i"):
		rn := xaBeA64ChkReg31(a1, "ccmp rn")
		imm5 := xaBeA64ChkU(a2, 31, "ccmp imm5")
		nzcv := xaBeA64ChkU(a3, 15, "ccmp nzcv")
		cc := xaBeA64CcCode(a4)
		return xaBeA64U32((4198500352 | (alWrap(alShl(imm5, 16)) | (alWrap(alShl(cc, 12)) | (alWrap(alShl(rn, 5)) | nzcv)))))
	case alSym("cmp-i12"):
		return xaBeA64Imm12Word(4047503360, 31, a1, a2)
	case alSym("cmn-i"):
		return xaBeA64Imm12Word(2969567232, 31, a1, a2)
	case alSym("cmn-i12"):
		return xaBeA64Imm12Word(2973761536, 31, a1, a2)
	case alSym("cmp-r-asr63"):
		return xaBeA64Dproc2Word(3951098880, 31, a1, a2)
	case alSym("and-r"):
		return xaBeA64Dproc2Word(2315255808, a1, a2, a3)
	case alSym("bic-r"):
		return xaBeA64Dproc2Word(2317352960, a1, a2, a3)
	case alSym("orr-r"):
		return xaBeA64Dproc2Word(2852126720, a1, a2, a3)
	case alSym("eor-r"):
		return xaBeA64Dproc2Word(3388997632, a1, a2, a3)
	case alSym("orn-r"):
		return xaBeA64Dproc2Word(2854223872, a1, a2, a3)
	case alSym("mvn-r"):
		return xaBeA64Dproc2Word(2854223872, a1, 31, a2)
	case alSym("tst-r"):
		return xaBeA64Dproc2Word(3925868544, 31, a1, a2)
	case alSym("tst-r-lsl"):
		return xaBeA64Dproc2ShWord(3925868544, 31, a1, a2, a3)
	case alSym("tst-r-lsr"):
		return xaBeA64Dproc2ShWord(3930062848, 31, a1, a2, a3)
	case alSym("tst-r-asr"):
		return xaBeA64Dproc2ShWord(3934257152, 31, a1, a2, a3)
	case alSym("neg-r"):
		return xaBeA64Dproc2Word(3405774848, a1, 31, a2)
	case alSym("and-bm"):
		return xaBeA64BitmWord(2449473536, a1, a2, 1, a3, a4)
	case alSym("orr-bm"):
		return xaBeA64BitmWord(2986344448, a1, a2, 1, a3, a4)
	case alSym("eor-bm"):
		return xaBeA64BitmWord(3523215360, a1, a2, 1, a3, a4)
	case alSym("tst-bm"):
		return xaBeA64BitmWord(4060086272, 31, a1, 1, a2, a3)
	case alSym("and-bm0"):
		return xaBeA64BitmWord(2449473536, a1, a2, 0, a3, a4)
	case alSym("orr-bm0"):
		return xaBeA64BitmWord(2986344448, a1, a2, 0, a3, a4)
	case alSym("eor-bm0"):
		return xaBeA64BitmWord(3523215360, a1, a2, 0, a3, a4)
	case alSym("tst-bm0"):
		return xaBeA64BitmWord(4060086272, 31, a1, 0, a2, a3)
	case alSym("mul"):
		return xaBeA64Dproc2Word(2600500224, a1, a2, a3)
	case alSym("madd"):
		return xaBeA64Dproc3Word(2600468480, a1, a2, a3, a4)
	case alSym("msub"):
		return xaBeA64Dproc3Word(2600501248, a1, a2, a3, a4)
	case alSym("smulh"):
		return xaBeA64Dproc2Word(2604694528, a1, a2, a3)
	case alSym("umulh"):
		return xaBeA64Dproc2Word(2613083136, a1, a2, a3)
	case alSym("sdiv"):
		return xaBeA64Dproc2Word(2596277248, a1, a2, a3)
	case alSym("udiv"):
		return xaBeA64Dproc2Word(2596276224, a1, a2, a3)
	case alSym("udiv32"):
		return xaBeA64Dproc2Word(448792576, a1, a2, a3)
	case alSym("lslv"):
		return xaBeA64Dproc2Word(2596282368, a1, a2, a3)
	case alSym("lsrv"):
		return xaBeA64Dproc2Word(2596283392, a1, a2, a3)
	case alSym("asrv"):
		return xaBeA64Dproc2Word(2596284416, a1, a2, a3)
	case alSym("rorv"):
		return xaBeA64Dproc2Word(2596285440, a1, a2, a3)
	case alSym("rorv32"):
		return xaBeA64Dproc2Word(448801792, a1, a2, a3)
	case alSym("ror-i32"):
		sh := xaBeA64ChkU(a3, 31, "ror-i32")
		return xaBeA64U32((327155712 | (alWrap(alShl(xaBeA64ChkReg31(a2, "rn"), 16)) | (alWrap(alShl(sh, 10)) | (alWrap(alShl(a2, 5)) | xaBeA64ChkReg31(a1, "rd"))))))
	case alSym("ror-i64"):
		sh := xaBeA64ChkU(a3, 63, "ror-i64")
		return xaBeA64U32((2478833664 | (alWrap(alShl(xaBeA64ChkReg31(a2, "rn"), 16)) | (alWrap(alShl(sh, 10)) | (alWrap(alShl(a2, 5)) | xaBeA64ChkReg31(a1, "rd"))))))
	case alSym("ubfm"):
		return xaBeA64BitmWord(3544186880, a1, a2, 1, a3, a4)
	case alSym("sbfm"):
		return xaBeA64BitmWord(2470445056, a1, a2, 1, a3, a4)
	case alSym("clz"):
		return xaBeA64Dproc2Word(3670020096, a1, a2, 0)
	case alSym("rbit"):
		return xaBeA64Dproc2Word(3670016000, a1, a2, 0)
	case alSym("rev"):
		return xaBeA64Dproc2Word(3670019072, a1, a2, 0)
	case alSym("rev32"):
		return xaBeA64Dproc2Word(1522534400, a1, a2, 0)
	case alSym("csel"):
		return xaBeA64U32((xaBeA64Dproc2Word(2592079872, a1, a2, a3) | alWrap(alShl(xaBeA64CcCode(a4), 12))))
	case alSym("csinc"):
		return xaBeA64U32((xaBeA64Dproc2Word(2592080896, a1, a2, a3) | alWrap(alShl(xaBeA64CcCode(a4), 12))))
	case alSym("csinv"):
		return xaBeA64U32((xaBeA64Dproc2Word(3665821696, a1, a2, a3) | alWrap(alShl(xaBeA64CcCode(a4), 12))))
	case alSym("csneg"):
		return xaBeA64U32((xaBeA64Dproc2Word(3665822720, a1, a2, a3) | alWrap(alShl(xaBeA64CcCode(a4), 12))))
	case alSym("cset"):
		inv := (xaBeA64CcCode(a2) ^ 1)
		return xaBeA64U32((xaBeA64Dproc2Word(2592080896, a1, 31, 31) | alWrap(alShl(inv, 12))))
	case alSym("ldur-x"):
		return xaBeA64LdstUnscaledWord(4164943872, a1, a2, a3)
	case alSym("stur-x"):
		return xaBeA64LdstUnscaledWord(4160749568, a1, a2, a3)
	case alSym("ldur-w"):
		return xaBeA64LdstUnscaledWord(3091202048, a1, a2, a3)
	case alSym("stur-w"):
		return xaBeA64LdstUnscaledWord(3087007744, a1, a2, a3)
	case alSym("ldursw-x"):
		return xaBeA64LdstUnscaledWord(3095396352, a1, a2, a3)
	default:
		return xaBeA64InstWordG2(pcVaddr, lbls, op, a1, a2, a3, a4)
	}
}

// Encodes AArch64 system, exception, cache-maintenance, and sysreg instructions into 32-bit machine words.
// local
func xaBeA64SysWord(op any, a1 any, a2 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("svc"):
		return xaBeA64U32((3556769793 | alWrap(alShl(xaBeA64ChkU(a1, 65535, "svc"), 5))))
	case alSym("hvc"):
		return xaBeA64U32((3556769794 | alWrap(alShl(xaBeA64ChkU(a1, 65535, "hvc"), 5))))
	case alSym("smc"):
		return xaBeA64U32((3556769795 | alWrap(alShl(xaBeA64ChkU(a1, 65535, "smc"), 5))))
	case alSym("brk"):
		return xaBeA64U32((3558866944 | alWrap(alShl(xaBeA64ChkU(a1, 65535, "brk"), 5))))
	case alSym("dc-cvau"):
		return xaBeA64U32((3574299424 | xaBeA64ChkReg31(a1, "dc-cvau")))
	case alSym("dc-cvac"):
		return xaBeA64U32((3574299168 | xaBeA64ChkReg31(a1, "dc-cvac")))
	case alSym("dc-civac"):
		return xaBeA64U32((3574300192 | xaBeA64ChkReg31(a1, "dc-civac")))
	case alSym("dc-ivac"):
		return xaBeA64U32((3574101536 | xaBeA64ChkReg31(a1, "dc-ivac")))
	case alSym("ic-ivau"):
		return xaBeA64U32((3574297888 | xaBeA64ChkReg31(a1, "ic-ivau")))
	case alSym("mrs-ctr-el0"):
		return xaBeA64U32((3577413664 | xaBeA64ChkReg31(a1, "mrs-ctr-el0")))
	case alSym("msr-tpidr"):
		return xaBeA64U32((3575369792 | xaBeA64ChkReg31(a1, "msr")))
	case alSym("mrs-tpidr"):
		return xaBeA64U32((3577466944 | xaBeA64ChkReg31(a1, "mrs")))
	case alSym("mrs-cntvct"):
		return xaBeA64U32((3577471040 | xaBeA64ChkReg31(a1, "cntvct")))
	case alSym("mrs-sysreg"):
		return xaBeA64U32((3576692736 | (alWrap(alShl(xaBeA64ChkU(a2, 32767, "mrs-sysreg"), 5)) | xaBeA64ChkReg31(a1, "mrs-sysreg"))))
	default:
		return xaBeA64U32((3574595584 | (alWrap(alShl(xaBeA64ChkU(a2, 32767, "msr-sysreg"), 5)) | xaBeA64ChkReg31(a1, "msr-sysreg"))))
	}
}

// Dispatch group 2 of `xa-be-a64-inst-word` covering the `ldur-h` through `v-fmul` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-inst-word-g3`.
// local
func xaBeA64InstWordG2(pcVaddr any, lbls any, op any, a1 any, a2 any, a3 any, a4 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldur-h"):
		return xaBeA64LdstUnscaledWord(2017460224, a1, a2, a3)
	case alSym("stur-h"):
		return xaBeA64LdstUnscaledWord(2013265920, a1, a2, a3)
	case alSym("ldursh-x"):
		return xaBeA64LdstUnscaledWord(2021654528, a1, a2, a3)
	case alSym("ldur-b"):
		return xaBeA64LdstUnscaledWord(943718400, a1, a2, a3)
	case alSym("stur-b"):
		return xaBeA64LdstUnscaledWord(939524096, a1, a2, a3)
	case alSym("ldursb-x"):
		return xaBeA64LdstUnscaledWord(947912704, a1, a2, a3)
	case alSym("ldur-d"):
		return xaBeA64LdstUnscaledWord(4232052736, a1, a2, a3)
	case alSym("stur-d"):
		return xaBeA64LdstUnscaledWord(4227858432, a1, a2, a3)
	case alSym("ldur-s"):
		return xaBeA64LdstUnscaledWord(3158310912, a1, a2, a3)
	case alSym("stur-s"):
		return xaBeA64LdstUnscaledWord(3154116608, a1, a2, a3)
	case alSym("ldur-q"):
		return xaBeA64LdstUnscaledWord(1019215872, a1, a2, a3)
	case alSym("stur-q"):
		return xaBeA64LdstUnscaledWord(1015021568, a1, a2, a3)
	case alSym("ldr-x"):
		return xaBeA64LdstScaledWord(4181721088, a1, a2, a3, 8)
	case alSym("str-x"):
		return xaBeA64LdstScaledWord(4177526784, a1, a2, a3, 8)
	case alSym("ldr-w"):
		return xaBeA64LdstScaledWord(3107979264, a1, a2, a3, 4)
	case alSym("str-w"):
		return xaBeA64LdstScaledWord(3103784960, a1, a2, a3, 4)
	case alSym("ldrsw-x"):
		return xaBeA64LdstScaledWord(3112173568, a1, a2, a3, 4)
	case alSym("ldr-h"):
		return xaBeA64LdstScaledWord(2034237440, a1, a2, a3, 2)
	case alSym("str-h"):
		return xaBeA64LdstScaledWord(2030043136, a1, a2, a3, 2)
	case alSym("ldrsh-x"):
		return xaBeA64LdstScaledWord(2038431744, a1, a2, a3, 2)
	case alSym("ldr-b"):
		return xaBeA64LdstScaledWord(960495616, a1, a2, a3, 1)
	case alSym("str-b"):
		return xaBeA64LdstScaledWord(956301312, a1, a2, a3, 1)
	case alSym("ldrsb-x"):
		return xaBeA64LdstScaledWord(964689920, a1, a2, a3, 1)
	case alSym("ldr-d"):
		return xaBeA64LdstScaledWord(4248829952, a1, a2, a3, 8)
	case alSym("str-d"):
		return xaBeA64LdstScaledWord(4244635648, a1, a2, a3, 8)
	case alSym("ldr-s"):
		return xaBeA64LdstScaledWord(3175088128, a1, a2, a3, 4)
	case alSym("str-s"):
		return xaBeA64LdstScaledWord(3170893824, a1, a2, a3, 4)
	case alSym("ldr-q"):
		return xaBeA64LdstScaledWord(1035993088, a1, a2, a3, 16)
	case alSym("str-q"):
		return xaBeA64LdstScaledWord(1031798784, a1, a2, a3, 16)
	case alSym("ldr-rx"):
		return xaBeA64LdstRegWord(4167067648, a1, a2, a3, a4)
	case alSym("str-rx"):
		return xaBeA64LdstRegWord(4162873344, a1, a2, a3, a4)
	case alSym("ldr-rw"):
		return xaBeA64LdstRegWord(3093325824, a1, a2, a3, a4)
	case alSym("str-rw"):
		return xaBeA64LdstRegWord(3089131520, a1, a2, a3, a4)
	case alSym("ldrsw-rx"):
		return xaBeA64LdstRegWord(3097520128, a1, a2, a3, a4)
	case alSym("ldr-rh"):
		return xaBeA64LdstRegWord(2019584000, a1, a2, a3, a4)
	case alSym("str-rh"):
		return xaBeA64LdstRegWord(2015389696, a1, a2, a3, a4)
	case alSym("ldrsh-rx"):
		return xaBeA64LdstRegWord(2023778304, a1, a2, a3, a4)
	case alSym("ldr-rb"):
		return xaBeA64LdstRegWord(945842176, a1, a2, a3, a4)
	case alSym("str-rb"):
		return xaBeA64LdstRegWord(941647872, a1, a2, a3, a4)
	case alSym("ldrsb-rx"):
		return xaBeA64LdstRegWord(950036480, a1, a2, a3, a4)
	case alSym("ldr-rd"):
		return xaBeA64LdstRegWord(4234176512, a1, a2, a3, a4)
	case alSym("str-rd"):
		return xaBeA64LdstRegWord(4229982208, a1, a2, a3, a4)
	case alSym("ldr-rs"):
		return xaBeA64LdstRegWord(3160434688, a1, a2, a3, a4)
	case alSym("str-rs"):
		return xaBeA64LdstRegWord(3156240384, a1, a2, a3, a4)
	case alSym("stp-pre"):
		return xaBeA64PairWord(2843738112, a1, a2, a3, a4)
	case alSym("ldp-post"):
		return xaBeA64PairWord(2831155200, a1, a2, a3, a4)
	case alSym("stp-off"):
		return xaBeA64PairWord(2835349504, a1, a2, a3, a4)
	case alSym("ldp-off"):
		return xaBeA64PairWord(2839543808, a1, a2, a3, a4)
	case alSym("stp-d-off"):
		return xaBeA64PairWord(1828716544, a1, a2, a3, a4)
	case alSym("ldp-d-off"):
		return xaBeA64PairWord(1832910848, a1, a2, a3, a4)
	case alSym("stp-q-off"):
		return xaBeA64PairWord(2902458368, a1, a2, a3, a4)
	case alSym("ldp-q-off"):
		return xaBeA64PairWord(2906652672, a1, a2, a3, a4)
	case alSym("ldar-x"):
		return xaBeA64Dproc2Word(3370122240, a1, a2, 0)
	case alSym("stlr-x"):
		return xaBeA64Dproc2Word(3365927936, a1, a2, 0)
	case alSym("ldaxr-x"):
		return xaBeA64Dproc2Word(3361733632, a1, a2, 0)
	case alSym("stlxr-x"):
		return xaBeA64Dproc2Word(3355507712, a2, a3, a1)
	case alSym("ldar-w"):
		return xaBeA64Dproc2Word(2296380416, a1, a2, 0)
	case alSym("stlr-w"):
		return xaBeA64Dproc2Word(2292186112, a1, a2, 0)
	case alSym("ldaxr-w"):
		return xaBeA64Dproc2Word(2287991808, a1, a2, 0)
	case alSym("stlxr-w"):
		return xaBeA64Dproc2Word(2281765888, a2, a3, a1)
	case alSym("ldar-h"):
		return xaBeA64Dproc2Word(1222638592, a1, a2, 0)
	case alSym("stlr-h"):
		return xaBeA64Dproc2Word(1218444288, a1, a2, 0)
	case alSym("ldaxr-h"):
		return xaBeA64Dproc2Word(1214249984, a1, a2, 0)
	case alSym("stlxr-h"):
		return xaBeA64Dproc2Word(1208024064, a2, a3, a1)
	case alSym("ldar-b"):
		return xaBeA64Dproc2Word(148896768, a1, a2, 0)
	case alSym("stlr-b"):
		return xaBeA64Dproc2Word(144702464, a1, a2, 0)
	case alSym("ldaxr-b"):
		return xaBeA64Dproc2Word(140508160, a1, a2, 0)
	case alSym("stlxr-b"):
		return xaBeA64Dproc2Word(134282240, a2, a3, a1)
	case alSym("dmb-oshld"):
		return 3573756351
	case alSym("dmb-osh"):
		return 3573756863
	case alSym("dmb-ishld"):
		return 3573758399
	case alSym("dmb-ish"):
		return 3573758911
	case alSym("dsb-ish"):
		return 3573758879
	case alSym("dsb-ishst"):
		return 3573758623
	case alSym("dsb-sy"):
		return 3573759903
	case alSym("isb"):
		return 3573759967
	case alSym("wfi"):
		return 3573751935
	case alSym("yield"):
		return 3573751871
	case alSym("clrex"):
		return 3573759839
	case alSym("b"):
		return xaBeA64BranchWord(335544320, a1, pcVaddr, lbls)
	case alSym("bl"):
		return xaBeA64BranchWord(2483027968, a1, pcVaddr, lbls)
	case alSym("bcond"):
		return xaBeA64BcondWord(a1, a2, pcVaddr, lbls)
	case alSym("cbz"):
		return xaBeA64CbzWord(nil, a1, a2, pcVaddr, lbls)
	case alSym("cbnz"):
		return xaBeA64CbzWord(true, a1, a2, pcVaddr, lbls)
	case alSym("tbz"):
		return xaBeA64TbzWord(nil, a1, a2, a3, pcVaddr, lbls)
	case alSym("tbnz"):
		return xaBeA64TbzWord(true, a1, a2, a3, pcVaddr, lbls)
	case alSym("br"):
		return xaBeA64Dproc2Word(3592355840, 0, a1, 0)
	case alSym("blr"):
		return xaBeA64Dproc2Word(3594452992, 0, a1, 0)
	case alSym("ret"):
		return 3596551104
	case alSym("svc"), alSym("hvc"), alSym("smc"), alSym("brk"), alSym("dc-cvau"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("mrs-ctr-el0"), alSym("msr-tpidr"), alSym("mrs-tpidr"), alSym("mrs-cntvct"), alSym("mrs-sysreg"), alSym("msr-sysreg"):
		return xaBeA64SysWord(op, a1, a2)
	case alSym("nop"):
		return 3573751839
	case alSym("fadd-d"):
		return xaBeA64Dproc2Word(509618176, a1, a2, a3)
	case alSym("fsub-d"):
		return xaBeA64Dproc2Word(509622272, a1, a2, a3)
	case alSym("fmul-d"):
		return xaBeA64Dproc2Word(509609984, a1, a2, a3)
	case alSym("fdiv-d"):
		return xaBeA64Dproc2Word(509614080, a1, a2, a3)
	case alSym("fsqrt-d"):
		return xaBeA64Dproc2Word(509722624, a1, a2, 0)
	case alSym("frintm-d"):
		return xaBeA64Dproc2Word(509952000, a1, a2, 0)
	case alSym("frintp-d"):
		return xaBeA64Dproc2Word(509919232, a1, a2, 0)
	case alSym("frintz-d"):
		return xaBeA64Dproc2Word(509984768, a1, a2, 0)
	case alSym("fmadd-d"):
		return xaBeA64Dproc3Word(524288000, a1, a2, a3, a4)
	case alSym("fcmp-d"):
		return xaBeA64Dproc2Word(509616128, 0, a1, a2)
	case alSym("fcsel-d"):
		return xaBeA64U32((xaBeA64Dproc2Word(509611008, a1, a2, a3) | alWrap(alShl(xaBeA64CcCode(a4), 12))))
	case alSym("fmov-dd"):
		return xaBeA64Dproc2Word(509624320, a1, a2, 0)
	case alSym("fmov-dx"):
		return xaBeA64Dproc2Word(2657550336, a1, a2, 0)
	case alSym("fmov-xd"):
		return xaBeA64Dproc2Word(2657484800, a1, a2, 0)
	case alSym("scvtf-dx"):
		return xaBeA64Dproc2Word(2657222656, a1, a2, 0)
	case alSym("fcvtzs-xd"):
		return xaBeA64Dproc2Word(2658664448, a1, a2, 0)
	case alSym("fadd-s"):
		return xaBeA64Dproc2Word(505423872, a1, a2, a3)
	case alSym("fsub-s"):
		return xaBeA64Dproc2Word(505427968, a1, a2, a3)
	case alSym("fmul-s"):
		return xaBeA64Dproc2Word(505415680, a1, a2, a3)
	case alSym("fdiv-s"):
		return xaBeA64Dproc2Word(505419776, a1, a2, a3)
	case alSym("fsqrt-s"):
		return xaBeA64Dproc2Word(505528320, a1, a2, 0)
	case alSym("fmadd-s"):
		return xaBeA64Dproc3Word(520093696, a1, a2, a3, a4)
	case alSym("fcmp-s"):
		return xaBeA64Dproc2Word(505421824, 0, a1, a2)
	case alSym("fmov-ss"):
		return xaBeA64Dproc2Word(505430016, a1, a2, 0)
	case alSym("fmov-sx"):
		return xaBeA64Dproc2Word(505872384, a1, a2, 0)
	case alSym("fmov-xs"):
		return xaBeA64Dproc2Word(505806848, a1, a2, 0)
	case alSym("fcvt-ds"):
		return xaBeA64Dproc2Word(505593856, a1, a2, 0)
	case alSym("fcvt-sd"):
		return xaBeA64Dproc2Word(509755392, a1, a2, 0)
	case alSym("cnt-8b"):
		return xaBeA64Dproc2Word(237000704, a1, a2, 0)
	case alSym("addv-8b"):
		return xaBeA64Dproc2Word(238139392, a1, a2, 0)
	case alSym("v-add"):
		return xaBeA64Dproc2Word((237011968 | xaBeA64VArrBits(a1, true)), a2, a3, a4)
	case alSym("v-sub"):
		return xaBeA64Dproc2Word((773882880 | xaBeA64VArrBits(a1, true)), a2, a3, a4)
	case alSym("v-mul"):
		return xaBeA64Dproc2Word((237018112 | xaBeA64VArrBits(a1, nil)), a2, a3, a4)
	case alSym("v-mla"):
		return xaBeA64Dproc2Word((237016064 | xaBeA64VArrBits(a1, nil)), a2, a3, a4)
	case alSym("v-smin"):
		return xaBeA64Dproc2Word((237005824 | xaBeA64VArrBits(a1, nil)), a2, a3, a4)
	case alSym("v-smax"):
		return xaBeA64Dproc2Word((237003776 | xaBeA64VArrBits(a1, nil)), a2, a3, a4)
	case alSym("v-cmeq"):
		return xaBeA64Dproc2Word((773884928 | xaBeA64VArrBits(a1, true)), a2, a3, a4)
	case alSym("v-fadd"):
		return xaBeA64Dproc2Word((237032448 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	case alSym("v-fsub"):
		return xaBeA64Dproc2Word((245421056 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	case alSym("v-fmul"):
		return xaBeA64Dproc2Word((773905408 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	default:
		return xaBeA64InstWordG3(op, a1, a2, a3, a4)
	}
}

// Dispatch group 3 of `xa-be-a64-inst-word` covering the `v-fmla` through `str-rq` arms, split out to
// respect the function size cap; it also holds the original fallback.
// local
func xaBeA64InstWordG3(op any, a1 any, a2 any, a3 any, a4 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-fmla"):
		return xaBeA64Dproc2Word((237030400 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	case alSym("v-fmls"):
		return xaBeA64Dproc2Word((245419008 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	case alSym("v-fcmeq"):
		return xaBeA64Dproc2Word((237036544 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	case alSym("v-cmgt"):
		return xaBeA64Dproc2Word((236991488 | xaBeA64VArrBits(a1, true)), a2, a3, a4)
	case alSym("v-fcmgt"):
		return xaBeA64Dproc2Word((782296064 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	case alSym("v-fdiv"):
		return xaBeA64Dproc2Word((773913600 | xaBeA64VFpArrBits(a1)), a2, a3, a4)
	case alSym("v-fsqrt"):
		return xaBeA64Dproc2Word((782366720 | xaBeA64VFpArrBits(a1)), a2, a3, 0)
	case alSym("v-orr"):
		return xaBeA64Dproc2Word(
			(245373952 | func() any {
				__xar_case_k_2 := a1
				switch __xar_case_k_2 {
				case alSym("b8"):
					return 0
				case alSym("b16"):
					return 1073741824
				default:
					panic("Invalid AArch64 NEON orr arrangement")
				}
			}()),
			a2,
			a3,
			a4,
		)
	case alSym("v-and"):
		return xaBeA64Dproc2Word(
			(236985344 | func() any {
				__xar_case_k_2 := a1
				switch __xar_case_k_2 {
				case alSym("b8"):
					return 0
				case alSym("b16"):
					return 1073741824
				default:
					panic("Invalid AArch64 NEON and arrangement")
				}
			}()),
			a2,
			a3,
			a4,
		)
	case alSym("v-bsl"):
		return xaBeA64Dproc2Word(
			(778050560 | func() any {
				__xar_case_k_2 := a1
				switch __xar_case_k_2 {
				case alSym("b8"):
					return 0
				case alSym("b16"):
					return 1073741824
				default:
					panic("Invalid AArch64 NEON bsl arrangement")
				}
			}()),
			a2,
			a3,
			a4,
		)
	case alSym("v-eor"):
		if numberp(a1) {
			return xaBeA64Dproc2Word(1847598080, a1, a2, a3)
		} else {
			return xaBeA64Dproc2Word(
				(773856256 | func() any {
					__xar_case_k_2 := a1
					switch __xar_case_k_2 {
					case alSym("b8"):
						return 0
					case alSym("b16"):
						return 1073741824
					default:
						panic("Invalid AArch64 NEON eor arrangement")
					}
				}()),
				a2,
				a3,
				a4,
			)
		}
	case alSym("v-mov"):
		return xaBeA64Dproc2Word(1319115776, a1, a2, a2)
	case alSym("v-fcvtl"):
		return xaBeA64Dproc2Word(241268736, a1, a2, 0)
	case alSym("v-fcvtl2"):
		return xaBeA64Dproc2Word(1315010560, a1, a2, 0)
	case alSym("v-sxtl"):
		return xaBeA64Dproc2Word(253797376, a1, a2, 0)
	case alSym("v-ushr"):
		return xaBeA64VShrWord(788530176, a1, a2, a3, a4)
	case alSym("v-usra"):
		return xaBeA64VShrWord(788534272, a1, a2, a3, a4)
	case alSym("v-addv"):
		return xaBeA64Dproc2Word((238139392 | xaBeA64VAcrossBits(a1)), a2, a3, 0)
	case alSym("v-sminv"):
		return xaBeA64Dproc2Word((238135296 | xaBeA64VAcrossBits(a1)), a2, a3, 0)
	case alSym("v-smaxv"):
		return xaBeA64Dproc2Word((238069760 | xaBeA64VAcrossBits(a1)), a2, a3, 0)
	case alSym("v-addp-d"):
		return xaBeA64Dproc2Word(1592899584, a1, a2, 0)
	case alSym("v-faddp-d"):
		return xaBeA64Dproc2Word(2121324544, a1, a2, 0)
	case alSym("v-dup-gpr"):
		ab := xaBeA64VArrBits(a1, true)
		return xaBeA64VCopyWord((234884096 | (ab & 1073741824)), xaBeA64VArrEbits(a1), a2, a3, 0)
	case alSym("v-dup-elt"):
		ab := xaBeA64VArrBits(a1, true)
		return xaBeA64VCopyWord((234882048 | (ab & 1073741824)), xaBeA64VArrEbits(a1), a2, a3, a4)
	case alSym("v-dup-s"):
		return xaBeA64VCopyWord(1577059328, 32, a1, a2, a3)
	case alSym("v-dup-d"):
		return xaBeA64VCopyWord(1577059328, 64, a1, a2, a3)
	case alSym("v-umov-b"):
		return xaBeA64VCopyWord(234896384, 8, a1, a2, a3)
	case alSym("v-umov-h"):
		return xaBeA64VCopyWord(234896384, 16, a1, a2, a3)
	case alSym("v-umov-s"):
		return xaBeA64VCopyWord(234896384, 32, a1, a2, a3)
	case alSym("v-umov-d"):
		return xaBeA64VCopyWord(1308638208, 64, a1, a2, a3)
	case alSym("v-smov-b"):
		return xaBeA64VCopyWord(1308634112, 8, a1, a2, a3)
	case alSym("v-smov-h"):
		return xaBeA64VCopyWord(1308634112, 16, a1, a2, a3)
	case alSym("v-smov-s"):
		return xaBeA64VCopyWord(1308634112, 32, a1, a2, a3)
	case alSym("v-movi0"):
		return xaBeA64U32((1862329344 | xaBeA64ChkReg31(a1, "rd")))
	case alSym("fmov-di"):
		return xaBeA64U32((509612032 | (alWrap(alShl(xaBeA64ChkU(a2, 255, "fmov imm8"), 13)) | xaBeA64ChkReg31(a1, "rd"))))
	case alSym("ldr-rq"):
		return xaBeA64LdstRegWord(1021339648, a1, a2, a3, a4)
	case alSym("str-rq"):
		return xaBeA64LdstRegWord(1017145344, a1, a2, a3, a4)
	case alSym("casal-x"):
		return xaBeA64Dproc2Word(3370187776, a2, a3, a1)
	case alSym("casal-w"):
		return xaBeA64Dproc2Word(2296445952, a2, a3, a1)
	case alSym("casal-h"):
		return xaBeA64Dproc2Word(1222704128, a2, a3, a1)
	case alSym("casal-b"):
		return xaBeA64Dproc2Word(148962304, a2, a3, a1)
	case alSym("ldaddal-x"):
		return xaBeA64Dproc2Word(4175429632, a2, a3, a1)
	case alSym("ldaddal-w"):
		return xaBeA64Dproc2Word(3101687808, a2, a3, a1)
	case alSym("ldaddal-h"):
		return xaBeA64Dproc2Word(2027945984, a2, a3, a1)
	case alSym("ldaddal-b"):
		return xaBeA64Dproc2Word(954204160, a2, a3, a1)
	case alSym("swpal-x"):
		return xaBeA64Dproc2Word(4175462400, a2, a3, a1)
	case alSym("swpal-w"):
		return xaBeA64Dproc2Word(3101720576, a2, a3, a1)
	case alSym("swpal-h"):
		return xaBeA64Dproc2Word(2027978752, a2, a3, a1)
	case alSym("swpal-b"):
		return xaBeA64Dproc2Word(954236928, a2, a3, a1)
	case alSym("ldsetal-x"):
		return xaBeA64Dproc2Word(4175441920, a2, a3, a1)
	case alSym("ldsetal-w"):
		return xaBeA64Dproc2Word(3101700096, a2, a3, a1)
	case alSym("ldclral-x"):
		return xaBeA64Dproc2Word(4175433728, a2, a3, a1)
	case alSym("ldclral-w"):
		return xaBeA64Dproc2Word(3101691904, a2, a3, a1)
	case alSym("fmsub-d"):
		return xaBeA64Dproc3Word(524320768, a1, a2, a3, a4)
	case alSym("fmsub-s"):
		return xaBeA64Dproc3Word(520126464, a1, a2, a3, a4)
	case alSym("crc32cb"):
		return xaBeA64Dproc2Word(448811008, a1, a2, a3)
	case alSym("crc32ch"):
		return xaBeA64Dproc2Word(448812032, a1, a2, a3)
	case alSym("crc32cw"):
		return xaBeA64Dproc2Word(448813056, a1, a2, a3)
	case alSym("crc32cx"):
		return xaBeA64Dproc2Word(2596297728, a1, a2, a3)
	case alSym("v-rev32"):
		return xaBeA64Dproc2Word(1847592960, a1, a2, 0)
	case alSym("v-sha1c"):
		return xaBeA64Dproc2Word(1577058304, a1, a2, a3)
	case alSym("v-sha1p"):
		return xaBeA64Dproc2Word(1577062400, a1, a2, a3)
	case alSym("v-sha1m"):
		return xaBeA64Dproc2Word(1577066496, a1, a2, a3)
	case alSym("v-sha1su0"):
		return xaBeA64Dproc2Word(1577070592, a1, a2, a3)
	case alSym("v-sha1h"):
		return xaBeA64Dproc2Word(1579681792, a1, a2, 0)
	case alSym("v-sha1su1"):
		return xaBeA64Dproc2Word(1579685888, a1, a2, 0)
	case alSym("v-sha256h"):
		return xaBeA64Dproc2Word(1577074688, a1, a2, a3)
	case alSym("v-sha256h2"):
		return xaBeA64Dproc2Word(1577078784, a1, a2, a3)
	case alSym("v-sha256su0"):
		return xaBeA64Dproc2Word(1579689984, a1, a2, 0)
	case alSym("v-sha256su1"):
		return xaBeA64Dproc2Word(1577082880, a1, a2, a3)
	case alSym("v-aese"):
		return xaBeA64Dproc2Word(1311262720, a1, a2, 0)
	case alSym("v-aesd"):
		return xaBeA64Dproc2Word(1311266816, a1, a2, 0)
	case alSym("v-aesmc"):
		return xaBeA64Dproc2Word(1311270912, a1, a2, 0)
	case alSym("v-aesimc"):
		return xaBeA64Dproc2Word(1311275008, a1, a2, 0)
	case alSym("v-pmull"):
		return xaBeA64Dproc2Word(249618432, a1, a2, a3)
	case alSym("v-pmull2"):
		return xaBeA64Dproc2Word(1323360256, a1, a2, a3)
	case alSym("v-ext"):
		return xaBeA64Dproc2Word((1845493760 | alWrap(alShl(xaBeA64ChkU(a4, 15, "ext imm4"), 11))), a1, a2, a3)
	case alSym("v-rbit"):
		return xaBeA64Dproc2Word(1851807744, a1, a2, 0)
	case alSym("v-zip1-d"):
		return xaBeA64Dproc2Word(1321220096, a1, a2, a3)
	case alSym("v-ins-s"):
		return xaBeA64VCopyWord(1308630016, 32, a1, a2, a3)
	case alSym("v-sha512h"):
		return xaBeA64Dproc2Word(3462430720, a1, a2, a3)
	case alSym("v-sha512h2"):
		return xaBeA64Dproc2Word(3462431744, a1, a2, a3)
	case alSym("v-sha512su1"):
		return xaBeA64Dproc2Word(3462432768, a1, a2, a3)
	case alSym("v-sha512su0"):
		return xaBeA64Dproc2Word(3468722176, a1, a2, 0)
	case alSym("v-rev64"):
		return xaBeA64Dproc2Word(1310722048, a1, a2, 0)
	case alSym("v-eor3"):
		return xaBeA64Dproc3Word(3456106496, a1, a2, a3, a4)
	case alSym("v-bcax"):
		return xaBeA64Dproc3Word(3458203648, a1, a2, a3, a4)
	case alSym("v-rax1"):
		return xaBeA64Dproc2Word(3462433792, a1, a2, a3)
	case alSym("v-xar"):
		return xaBeA64Dproc2ShWord(3464495104, a1, a2, a3, a4)
	case alSym("v-rev32-h"):
		return xaBeA64Dproc2Word(1851787264, a1, a2, 0)
	case alSym("v-shl-s4"):
		return xaBeA64Dproc2Word(
			(1325421568 | alWrap(alShl((32 + xaBeA64ChkU(a3, 31, "shl imm")), 16))),
			a1,
			a2,
			0,
		)
	case alSym("v-sri-s4"):
		return xaBeA64Dproc2Word(
			(1862288384 | alWrap(alShl((64 - xaBeA64ChkU(a3, 32, "sri imm")), 16))),
			a1,
			a2,
			0,
		)
	case alSym("v-zip1-s4"):
		return xaBeA64Dproc2Word(1317025792, a1, a2, a3)
	case alSym("v-zip2-s4"):
		return xaBeA64Dproc2Word(1317042176, a1, a2, a3)
	case alSym("v-zip2-d"):
		return xaBeA64Dproc2Word(1321236480, a1, a2, a3)
	case alSym("adcs"):
		return xaBeA64Dproc2Word(3120562176, a1, a2, a3)
	case alSym("adc"):
		return xaBeA64Dproc2Word(2583691264, a1, a2, a3)
	default:
		return xaBeA64InstWordPq(op, a1, a2, a3, a4)
	}
}

// Extended integer NEON and binary16 conversion encodings.
// local
func xaBeA64InstWordPq(op any, a1 any, a2 any, a3 any, a4 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-uzp1-s4"):
		return xaBeA64Dproc2Word(1317017600, a1, a2, a3)
	case alSym("v-rev64-s4"):
		return xaBeA64Dproc2Word(1319110656, a1, a2, 0)
	case alSym("v-addp-s4"):
		return xaBeA64Dproc2Word(1319156736, a1, a2, a3)
	case alSym("v-sdot-s4"):
		return xaBeA64Dproc2Word(1317049344, a1, a2, a3)
	case alSym("v-umull-s2"):
		return xaBeA64Dproc2Word(782286848, a1, a2, a3)
	case alSym("v-smull-s2"):
		return xaBeA64Dproc2Word(245415936, a1, a2, a3)
	case alSym("v-smull-s4"):
		return xaBeA64Dproc2Word(241221632, a1, a2, a3)
	case alSym("v-smull2-s4"):
		return xaBeA64Dproc2Word(1314963456, a1, a2, a3)
	case alSym("v-smull-h8"):
		return xaBeA64Dproc2Word(237027328, a1, a2, a3)
	case alSym("v-smull2-h8"):
		return xaBeA64Dproc2Word(1310769152, a1, a2, a3)
	case alSym("v-saddlp-s4"):
		return xaBeA64Dproc2Word(1314924544, a1, a2, 0)
	case alSym("fcvt-sh"):
		return xaBeA64Dproc2Word(518144000, a1, a2, 0)
	case alSym("fcvt-hs"):
		return xaBeA64Dproc2Word(505659392, a1, a2, 0)
	case alSym("v-fcvtl-h"):
		return xaBeA64Dproc2Word(237074432, a1, a2, 0)
	case alSym("v-fcvtl2-h"):
		return xaBeA64Dproc2Word(1310816256, a1, a2, 0)
	case alSym("v-fcvtn-h"):
		return xaBeA64Dproc2Word(237070336, a1, a2, 0)
	case alSym("v-fcvtn2-h"):
		return xaBeA64Dproc2Word(1310812160, a1, a2, 0)
	case alSym("v-shll-s2"):
		return xaBeA64Dproc2Word(782317568, a1, a2, 0)
	case alSym("v-sshr"):
		return xaBeA64VShrWord(251659264, a1, a2, a3, a4)
	case alSym("v-shl-d2"):
		return xaBeA64Dproc2Word((1329615872 | alWrap(alShl(xaBeA64ChkU(a3, 63, "shl imm"), 16))), a1, a2, 0)
	case alSym("v-shl-s2"):
		return xaBeA64Dproc2Word((253776896 | alWrap(alShl(xaBeA64ChkU(a3, 31, "shl imm"), 16))), a1, a2, 0)
	case alSym("raw-u32"):
		return a1
	default:
		panic(alCat("Unknown AArch64 opcode: ", alStr(op)))
	}
}

// Split a 64-bit integer into its four 16-bit unsigned halfwords (hw0..hw3) for MOVZ/MOVN/MOVK synthesis.
func xaBeA64U64Chunks(n any) any {
	w0 := alMod(n, 65536)
	q0 := alDiv((n - w0), 65536)
	w1 := alMod(q0, 65536)
	q1 := alDiv((q0 - w1), 65536)
	w2 := alMod(q1, 65536)
	q2 := alDiv((q1 - w2), 65536)
	w3 := alMod(q2, 65536)
	return []any{w0, w1, w2, w3}
}

// Count how many 16-bit chunks equal 0 or 0xffff to choose the shorter MOVZ vs MOVN immediate sequence.
func xaBeA64CountEq(xs XaBeA64I64List, v int64, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return xaBeA64CountEq(
			alTail(xs),
			v,
			func() any { if (alHead(xs) == v) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Emit minimal MOVZ/MOVN + MOVK instructions skipping all-zero (or all-one) 16-bit halfwords.
func xaBeA64EmitImm64MovkLoop(rd any, chunks any, hw any, started any, invP any, acc any) any {
	if (chunks == nil) {
		return acc
	} else {
		w := alHead(chunks)
		skip := func() any { if alTruthy(invP) { return (w == 65535) }; return (w == 0) }()
		if alTruthy(skip) {
			return xaBeA64EmitImm64MovkLoop(rd, alTail(chunks), alWrap((hw + 1)), started, invP, acc)
		} else {
			ins := func() any {
				if alTruthy(started) {
					return []any{alSym("movk"), rd, w, hw}
				} else if alTruthy(invP) {
					return []any{alSym("movn"), rd, (w ^ 65535), hw}
				} else {
					return []any{alSym("movz"), rd, w, hw}
				}
			}()
			return xaBeA64EmitImm64MovkLoop(rd, alTail(chunks), alWrap((hw + 1)), true, invP, alCons(ins, acc))
		}
	}
}

// Materialize any 64-bit constant into `rd` using fast fixnum MOVZ/MOVN, 1-word logical-immediate ORR when encodable,
// else the shortest MOVZ/MOVN + MOVK sequence.
func xaBeA64EmitImm64Onto(rd any, val any, acc any) any {
	if ((val >= 0) && (val <= 65535)) {
		return alCons([]any{alSym("movz"), rd, val, 0}, acc)
	} else if ((val < 0) && (val >= -65536)) {
		return alCons([]any{alSym("movn"), rd, alWrap((-1 - val)), 0}, acc)
	} else {
		cs := xaBeA64U64Chunks(val)
		n0 := xaBeA64CountEq(cs, 0, 0)
		nf := xaBeA64CountEq(cs, 65535, 0)
		if (n0 == 4) {
			return alCons([]any{alSym("movz"), rd, 0, 0}, acc)
		} else if (nf == 4) {
			return alCons([]any{alSym("movn"), rd, 0, 0}, acc)
		} else if ((rd < 31) && (n0 < 3) && (nf < 3)) {
			bm := xaBeA64EncodeBitmask(val)
			if (!(bm == nil)) {
				return alCons([]any{
					func() any { if (nth(0, bm) == 1) { return alSym("orr-bm") }; return alSym("orr-bm0") }(),
					rd,
					31,
					nth(1, bm),
					nth(2, bm),
				}, acc)
			} else if (nf > n0) {
				return xaBeA64EmitImm64MovkLoop(rd, cs, 0, nil, true, acc)
			} else {
				return xaBeA64EmitImm64MovkLoop(rd, cs, 0, nil, nil, acc)
			}
		} else if (nf > n0) {
			return xaBeA64EmitImm64MovkLoop(rd, cs, 0, nil, true, acc)
		} else {
			return xaBeA64EmitImm64MovkLoop(rd, cs, 0, nil, nil, acc)
		}
	}
}

// Fast fixnum trailing-zero scanner for positive 32-bit masks (zero BigInt allocations).
func xaBeA64FxCtzShift(w any, r any) any {
	if ((w & 1) == 1) {
		return alCons(r, w)
	} else {
		return xaBeA64FxCtzShift(alShr(w, 1), alWrap((r + 1)))
	}
}

// Fast fixnum bit-length counter for all-ones positive fixnum `(1<<k)-1`.
func xaBeA64FxOnesLen(w any, acc any) any {
	if (w == 0) {
		return acc
	} else {
		return xaBeA64FxOnesLen(alShr(w, 1), alWrap((acc + 1)))
	}
}

// Fast N=1 bitmask encoder for positive 32-bit integers (`0 < u < 2^32`) using pure fixnum ops.
func xaBeA64EncodeBmU32(u any) any {
	p := xaBeA64FxCtzShift(u, 0)
	r := alHead(p)
	s := alTail(p)
	if ((s & alWrap((s + 1))) == 0) {
		return []any{1, (alWrap((64 - r)) & 63), alWrap((xaBeA64FxOnesLen(s, 0) - 1))}
	} else {
		return nil
	}
}

// Fast N=1 bitmask encoder for negative 32-bit integers (`-2^32 <= val <= -2`) via `inv = -1 - val`.
func xaBeA64EncodeBmNeg32(val any) any {
	inv := alWrap((-1 - val))
	p := xaBeA64FxCtzShift(inv, 0)
	r0 := alHead(p)
	s0 := alTail(p)
	if ((s0 & alWrap((s0 + 1))) == 0) {
		k0 := xaBeA64FxOnesLen(s0, 0)
		k := alWrap((64 - k0))
		r := (alWrap((r0 + k0)) & 63)
		return []any{1, (alWrap((64 - r)) & 63), alWrap((k - 1))}
	} else {
		return nil
	}
}

// Bitmask encoder: returns (list n immr imms) for N=1 (64b) and N=0 (32/16/8/4/2b) or nil
// Find the lowest set bit position `r` and shifted remainder of a candidate bitmask pattern.
func xaBeA64BitmaskMatchLoop(w any, r any) any {
	if (r >= 64) {
		return nil
	} else {
		lsb := alMod(w, 2)
		next := alDiv((w - lsb), 2)
		if (lsb == 1) {
			return alCons(r, w)
		} else {
			return xaBeA64BitmaskMatchLoop(next, alWrap((r + 1)))
		}
	}
}

// Verify that a shifted value consists solely of a contiguous run of 1-bits and return its length, or nil.
func xaBeA64CountOnesU64(w any, acc any) any {
	if alEqual(w, 0) {
		return acc
	} else {
		b := alMod(w, 2)
		if (b == 0) {
			return nil
		} else {
			return xaBeA64CountOnesU64(alDiv((w - 1), 2), alWrap((acc + 1)))
		}
	}
}

// Attempt ARMv8 N=0 repeating sub-element bitmask encoding (element width 2/4/8/16/32 bits).
func xaBeA64EncodeBitmaskSubOne(u any, esize any, mode any, mult any) any {
	pat := alMod(u, mode)
	if ((pat == 0) || (pat == alWrap((mode - 1))) || (!(alEqual(u, (pat * mult))))) {
		return nil
	} else {
		emask := alWrap((mode - 1))
		if ((pat & 1) == 0) {
			m := xaBeA64BitmaskMatchLoop(pat, 0)
			r := alHead(m)
			k := xaBeA64CountOnesU64(alTail(m), 0)
			if ((!(k == nil)) && (k >= 1) && (k < esize)) {
				return []any{
					0,
					(alWrap((esize - r)) & alWrap((esize - 1))),
					alWrap((alWrap((64 - alWrap((2 * esize)))) + alWrap((k - 1)))),
				}
			} else {
				return nil
			}
		} else {
			invP := alWrap((emask - pat))
			m := xaBeA64BitmaskMatchLoop(invP, 0)
			r0 := alHead(m)
			k0 := xaBeA64CountOnesU64(alTail(m), 0)
			if ((!(k0 == nil)) && (k0 >= 1) && (k0 < esize)) {
				k := alWrap((esize - k0))
				r := (alWrap((r0 + k0)) & alWrap((esize - 1)))
				return []any{
					0,
					(alWrap((esize - r)) & alWrap((esize - 1))),
					alWrap((alWrap((64 - alWrap((2 * esize)))) + alWrap((k - 1)))),
				}
			} else {
				return nil
			}
		}
	}
}

// Search ARMv8 sub-64-bit repeating element widths (32..2) for a valid N=0 logical immediate encoding.
func xaBeA64EncodeBitmaskSub(u any, esizes any) any {
	if (esizes == nil) {
		return nil
	} else {
		e := alHead(esizes)
		mode := func() any {
			__xar_case_k := e
			switch __xar_case_k {
			case 32:
				return 4294967296
			case 16:
				return 65536
			case 8:
				return 256
			case 4:
				return 16
			default:
				return 4
			}
		}()
		mult := func() any {
			__xar_case_k := e
			switch __xar_case_k {
			case 32:
				return 4294967297
			case 16:
				return 281479271743489
			case 8:
				return 72340172838076673
			case 4:
				return 1229782938247303441
			default:
				return 6148914691236517205
			}
		}()
		hit := xaBeA64EncodeBitmaskSubOne(u, e, mode, mult)
		if (!(hit == nil)) {
			return hit
		} else {
			return xaBeA64EncodeBitmaskSub(u, alTail(esizes))
		}
	}
}

// Encode a 64-bit integer as an ARMv8 logical bitmask immediate `(N immr imms)` for AND/ORR/EOR/TST, or nil.
func xaBeA64EncodeBitmask(val any) any {
	if alEqual(val, 7) {
		return []any{1, 0, 2}
	} else if alEqual(val, -8) {
		return []any{1, 61, 60}
	} else if alEqual(val, 248) {
		return []any{1, 61, 4}
	} else if alEqual(val, 255) {
		return []any{1, 0, 7}
	} else if alEqual(val, 1) {
		return []any{1, 0, 0}
	} else if alEqual(val, 3) {
		return []any{1, 0, 1}
	} else if alEqual(val, 15) {
		return []any{1, 0, 3}
	} else if alEqual(val, 31) {
		return []any{1, 0, 4}
	} else if alEqual(val, 63) {
		return []any{1, 0, 5}
	} else if alEqual(val, 127) {
		return []any{1, 0, 6}
	} else if alEqual(val, 65535) {
		return []any{1, 0, 15}
	} else if alEqual(val, 4294967295) {
		return []any{1, 0, 31}
	} else if alEqual(val, -16) {
		return []any{1, 60, 59}
	} else if alEqual(val, -4096) {
		return []any{1, 52, 51}
	} else if (alEqual(val, 0) || alEqual(val, -1)) {
		return nil
	} else if ((val > 0) && (val < 4294967296)) {
		return xaBeA64EncodeBmU32(val)
	} else if ((val < -1) && (val >= -4294967296)) {
		return xaBeA64EncodeBmNeg32(val)
	} else {
		u := alMod(val, alBigInt("18446744073709551616"))
		if (alEqual(u, 0) || alEqual(u, alBigInt("18446744073709551615"))) {
			return nil
		} else {
			invU := (alBigInt("18446744073709551615") - u)
			lo1 := alMod(u, 2)
			n1 := func() any {
				if (lo1 == 0) {
					m := xaBeA64BitmaskMatchLoop(u, 0)
					r := alHead(m)
					k := xaBeA64CountOnesU64(alTail(m), 0)
					if ((!(k == nil)) && (k >= 1) && (k <= 63)) {
						return []any{1, (alWrap((64 - r)) & 63), alWrap((k - 1))}
					} else {
						return nil
					}
				} else {
					m := xaBeA64BitmaskMatchLoop(invU, 0)
					r0 := alHead(m)
					k0 := xaBeA64CountOnesU64(alTail(m), 0)
					if ((!(k0 == nil)) && (k0 >= 1) && (k0 <= 63)) {
						k := alWrap((64 - k0))
						r := alMod(alWrap((r0 + k0)), 64)
						return []any{1, (alWrap((64 - r)) & 63), alWrap((k - 1))}
					} else {
						return nil
					}
				}
			}()
			if (!(n1 == nil)) {
				return n1
			} else {
				return xaBeA64EncodeBitmaskSub(u, []any{32, 16, 8, 4, 2})
			}
		}
	}
}

// Convert an N=1 bitmask opcode (`and-bm`/`orr-bm`/`eor-bm`/`tst-bm`) to its N=0 (`*-bm0`) variant.
func xaBeA64Bm0Op(bmOp any) any {
	__xar_case_k := bmOp
	switch __xar_case_k {
	case alSym("and-bm"):
		return alSym("and-bm0")
	case alSym("orr-bm"):
		return alSym("orr-bm0")
	case alSym("eor-bm"):
		return alSym("eor-bm0")
	case alSym("tst-bm"):
		return alSym("tst-bm0")
	default:
		return bmOp
	}
}

// Emit a single-instruction logical immediate when the mask encodes cleanly, else materialize via `tmp`.
func xaBeA64EmitBitmOpOnto(bmOp any, rrOp any, rd any, rn any, val any, tmp any, acc any) any {
	bm := xaBeA64EncodeBitmask(val)
	if (!(bm == nil)) {
		op := func() any { if (nth(0, bm) == 1) { return bmOp }; return xaBeA64Bm0Op(bmOp) }()
		return alCons([]any{op, rd, rn, nth(1, bm), nth(2, bm)}, acc)
	} else {
		__th_1 := acc
		__th_2 := xaBeA64EmitImm64Onto(tmp, val, __th_1)
		return alCons([]any{rrOp, rd, rn, tmp}, __th_2)
	}
}

// Emit `rd = rn + off` using ADD/SUB imm12, shifted imm12 (<<12), 2-step 24-bit imm, or imm64 + ADD/ADD-EXT.
func xaBeA64EmitAddOffOnto(rd any, rn any, off any, tmp any, acc any) any {
	if alEqual(off, 0) {
		if (rd == rn) {
			return acc
		} else {
			return alCons([]any{alSym("mov-rr"), rd, rn}, acc)
		}
	} else if ((off > 0) && (off <= 4095)) {
		return alCons([]any{alSym("add-i"), rd, rn, off}, acc)
	} else if ((off < 0) && (off >= -4095)) {
		return alCons([]any{alSym("sub-i"), rd, rn, (0 - off)}, acc)
	} else if ((off > 0) && (off <= 16773120) && (alMod(off, 4096) == 0)) {
		return alCons([]any{alSym("add-i12"), rd, rn, alDiv(off, 4096)}, acc)
	} else if ((off < 0) && (off >= -16773120) && (alMod((0 - off), 4096) == 0)) {
		return alCons([]any{alSym("sub-i12"), rd, rn, alDiv((0 - off), 4096)}, acc)
	} else if ((off > 0) && (off <= 16777215)) {
		hi := alDiv(off, 4096)
		lo := (off & 4095)
		__th_1 := acc
		__th_2 := alCons([]any{alSym("add-i12"), rd, rn, hi}, __th_1)
		return alCons([]any{alSym("add-i"), rd, rd, lo}, __th_2)
	} else if ((off < 0) && (off >= -16777215)) {
		a := (0 - off)
		hi := alDiv(a, 4096)
		lo := (a & 4095)
		__th_1 := acc
		__th_2 := alCons([]any{alSym("sub-i12"), rd, rn, hi}, __th_1)
		return alCons([]any{alSym("sub-i"), rd, rd, lo}, __th_2)
	} else {
		treg := func() any { if ((rd == rn) || (rd == 31)) { return tmp }; return rd }()
		__th_1 := acc
		__th_2 := xaBeA64EmitImm64Onto(treg, off, __th_1)
		return alCons([]any{
			func() any { if ((rd == 31) || (rn == 31)) { return alSym("add-ext") }; return alSym("add-r") }(),
			rd,
			rn,
			treg,
		}, __th_2)
	}
}

// Smart load/store with arbitrary offset:
// `width-kind`: 'x 'w 'sw 'h 'sh 'b 'sb 'd 's 'q
// Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its unscaled LDUR* mnemonic.
func xaBeA64LdUnscaledOp(wk any) any {
	__xar_case_k := wk
	switch __xar_case_k {
	case alSym("x"):
		return alSym("ldur-x")
	case alSym("w"):
		return alSym("ldur-w")
	case alSym("sw"):
		return alSym("ldursw-x")
	case alSym("h"):
		return alSym("ldur-h")
	case alSym("sh"):
		return alSym("ldursh-x")
	case alSym("b"):
		return alSym("ldur-b")
	case alSym("sb"):
		return alSym("ldursb-x")
	case alSym("d"):
		return alSym("ldur-d")
	case alSym("s"):
		return alSym("ldur-s")
	case alSym("q"):
		return alSym("ldur-q")
	default:
		return alSym("ldur-x")
	}
}

// Map a width-kind symbol (`x/w/h/b/d/s/q`) to its unscaled STUR* mnemonic.
func xaBeA64StUnscaledOp(wk any) any {
	__xar_case_k := wk
	switch __xar_case_k {
	case alSym("x"):
		return alSym("stur-x")
	case alSym("w"):
		return alSym("stur-w")
	case alSym("h"):
		return alSym("stur-h")
	case alSym("b"):
		return alSym("stur-b")
	case alSym("d"):
		return alSym("stur-d")
	case alSym("s"):
		return alSym("stur-s")
	case alSym("q"):
		return alSym("stur-q")
	default:
		return alSym("stur-x")
	}
}

// Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its scaled unsigned-offset LDR* mnemonic.
func xaBeA64LdScaledOp(wk any) any {
	__xar_case_k := wk
	switch __xar_case_k {
	case alSym("x"):
		return alSym("ldr-x")
	case alSym("w"):
		return alSym("ldr-w")
	case alSym("sw"):
		return alSym("ldrsw-x")
	case alSym("h"):
		return alSym("ldr-h")
	case alSym("sh"):
		return alSym("ldrsh-x")
	case alSym("b"):
		return alSym("ldr-b")
	case alSym("sb"):
		return alSym("ldrsb-x")
	case alSym("d"):
		return alSym("ldr-d")
	case alSym("s"):
		return alSym("ldr-s")
	case alSym("q"):
		return alSym("ldr-q")
	default:
		return alSym("ldr-x")
	}
}

// Map a width-kind symbol (`x/w/h/b/d/s/q`) to its scaled unsigned-offset STR* mnemonic.
func xaBeA64StScaledOp(wk any) any {
	__xar_case_k := wk
	switch __xar_case_k {
	case alSym("x"):
		return alSym("str-x")
	case alSym("w"):
		return alSym("str-w")
	case alSym("h"):
		return alSym("str-h")
	case alSym("b"):
		return alSym("str-b")
	case alSym("d"):
		return alSym("str-d")
	case alSym("s"):
		return alSym("str-s")
	case alSym("q"):
		return alSym("str-q")
	default:
		return alSym("str-x")
	}
}

// Return the natural byte alignment/scale (1, 2, 4, 8, or 16) for a load/store width-kind.
func xaBeA64WkScale(wk any) any {
	__xar_case_k := wk
	switch __xar_case_k {
	case alSym("x"), alSym("d"):
		return 8
	case alSym("w"), alSym("sw"), alSym("s"):
		return 4
	case alSym("h"), alSym("sh"):
		return 2
	case alSym("b"), alSym("sb"):
		return 1
	case alSym("q"):
		return 16
	default:
		return 8
	}
}

// Test whether an offset fits directly in either LDUR/STUR simm9 [-256, 255] or scaled imm12.
func xaBeA64OffDirectP(off any, scale any) any {
	return (((off >= -256) && (off <= 255)) ||
		((off >= 0) && (off <= (4095 * scale)) && alEqual(alMod(off, scale), 0)))
}

// Emit a load from `[rn + off]` using LDUR/LDR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + LDR.
func xaBeA64EmitLoadOffOnto(wk any, rt any, rn any, off any, tmpHint any, acc any) any {
	scale := xaBeA64WkScale(wk)
	if ((off >= -256) && (off <= 255)) {
		return alCons([]any{xaBeA64LdUnscaledOp(wk), rt, rn, off}, acc)
	} else if ((off >= 0) && (off <= (4095 * scale)) && alEqual(alMod(off, scale), 0)) {
		return alCons([]any{xaBeA64LdScaledOp(wk), rt, rn, off}, acc)
	} else {
		isFp := (alEq(wk, alSym("d")) || alEq(wk, alSym("s")) || alEq(wk, alSym("q")))
		areg := func() any {
			if (!alTruthy(isFp)) {
				if ((rt >= 0) && (rt <= 30) && (!(rt == rn))) {
					return rt
				} else {
					return tmpHint
				}
			} else {
				return tmpHint
			}
		}()
		if ((off > 0) && (off <= 16777215)) {
			hi := alDiv(off, 4096)
			lo := (off & 4095)
			if (alMod(lo, scale) == 0) {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("add-i12"), areg, rn, hi}, __th_1)
				return alCons([]any{xaBeA64LdScaledOp(wk), rt, areg, lo}, __th_2)
			} else if (lo <= 255) {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("add-i12"), areg, rn, hi}, __th_1)
				return alCons([]any{xaBeA64LdUnscaledOp(wk), rt, areg, lo}, __th_2)
			} else {
				acc1 := xaBeA64EmitAddOffOnto(
					areg,
					rn,
					off,
					func() any { if (areg == 17) { return 16 }; return 17 }(),
					acc,
				)
				return alCons([]any{xaBeA64LdScaledOp(wk), rt, areg, 0}, acc1)
			}
		} else if ((off < -256) &&
			(off >= -16777215) &&
			(alDiv((0 - off), 4096) > 0) &&
			(((0 - off) & 4095) <= 256)) {
			a := (0 - off)
			hi := alDiv(a, 4096)
			lo := (a & 4095)
			__th_1 := acc
			__th_2 := alCons([]any{alSym("sub-i12"), areg, rn, hi}, __th_1)
			return alCons([]any{xaBeA64LdUnscaledOp(wk), rt, areg, alWrap((0 - lo))}, __th_2)
		} else {
			acc1 := xaBeA64EmitAddOffOnto(
				areg,
				rn,
				off,
				func() any { if (areg == 17) { return 16 }; return 17 }(),
				acc,
			)
			return alCons([]any{xaBeA64LdScaledOp(wk), rt, areg, 0}, acc1)
		}
	}
}

// Emit a store to `[rn + off]` using STUR/STR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + STR
// (preserving live `rt`/`rn` and adjusting `off` by +16 if an emergency stack push is needed when `rn == sp`).
func xaBeA64EmitStoreOffOnto(wk any, rt any, rn any, off any, tmpHint any, acc any) any {
	scale := xaBeA64WkScale(wk)
	if ((off >= -256) && (off <= 255)) {
		return alCons([]any{xaBeA64StUnscaledOp(wk), rt, rn, off}, acc)
	} else if ((off >= 0) && (off <= (4095 * scale)) && alEqual(alMod(off, scale), 0)) {
		return alCons([]any{xaBeA64StScaledOp(wk), rt, rn, off}, acc)
	} else {
		isFp := (alEq(wk, alSym("d")) || alEq(wk, alSym("s")) || alEq(wk, alSym("q")))
		cand := func() any { if ((!alTruthy(isFp)) && (tmpHint == rt)) { return func() any { if (tmpHint == 17) { return 16 }; return 17 }() }; return tmpHint }()
		areg := func() any { if (cand == rn) { return func() any { if (cand == 17) { return 16 }; return 17 }() }; return cand }()
		if (((!alTruthy(isFp)) && (areg == rt)) || (areg == rn)) {
			sreg := func() any {
				if ((!(rt == 15)) && (!(rn == 15))) {
					return 15
				} else if ((!(rt == 14)) && (!(rn == 14))) {
					return 14
				} else {
					return 13
				}
			}()
			__th_1 := acc
			__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 16}, __th_1)
			__th_3 := alCons([]any{alSym("str-x"), sreg, 31, 0}, __th_2)
			__th_4 := xaBeA64EmitAddOffOnto(
				sreg,
				rn,
				func() any { if (rn == 31) { return alWrap((off + 16)) }; return off }(),
				sreg,
				__th_3,
			)
			__th_5 := alCons([]any{xaBeA64StScaledOp(wk), rt, sreg, 0}, __th_4)
			__th_6 := alCons([]any{alSym("ldr-x"), sreg, 31, 0}, __th_5)
			return alCons([]any{alSym("add-i"), 31, 31, 16}, __th_6)
		} else if ((off > 0) && (off <= 16777215)) {
			hi := alDiv(off, 4096)
			lo := (off & 4095)
			if (alMod(lo, scale) == 0) {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("add-i12"), areg, rn, hi}, __th_1)
				return alCons([]any{xaBeA64StScaledOp(wk), rt, areg, lo}, __th_2)
			} else if (lo <= 255) {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("add-i12"), areg, rn, hi}, __th_1)
				return alCons([]any{xaBeA64StUnscaledOp(wk), rt, areg, lo}, __th_2)
			} else {
				acc1 := xaBeA64EmitAddOffOnto(
					areg,
					rn,
					off,
					func() any { if (areg == 17) { return 16 }; return 17 }(),
					acc,
				)
				return alCons([]any{xaBeA64StScaledOp(wk), rt, areg, 0}, acc1)
			}
		} else if ((off < -256) &&
			(off >= -16777215) &&
			(alDiv((0 - off), 4096) > 0) &&
			(((0 - off) & 4095) <= 256)) {
			a := (0 - off)
			hi := alDiv(a, 4096)
			lo := (a & 4095)
			__th_1 := acc
			__th_2 := alCons([]any{alSym("sub-i12"), areg, rn, hi}, __th_1)
			return alCons([]any{xaBeA64StUnscaledOp(wk), rt, areg, alWrap((0 - lo))}, __th_2)
		} else {
			acc1 := xaBeA64EmitAddOffOnto(
				areg,
				rn,
				off,
				func() any { if (areg == 17) { return 16 }; return 17 }(),
				acc,
			)
			return alCons([]any{xaBeA64StScaledOp(wk), rt, areg, 0}, acc1)
		}
	}
}

// Compute the byte padding needed to advance `pos` to the next multiple of power-of-2 `align` (or general `align`).
func xaBeA64AlignPad(pos any, align any) any {
	rem := func() any { if ((align & alWrap((align - 1))) == 0) { return (pos & alWrap((align - 1))) }; return alMod(pos, align) }()
	if (rem == 0) {
		return 0
	} else {
		return alWrap((align - rem))
	}
}

// Test whether an assembler form is a data/directive item rather than an executable instruction.
func xaBeA64DataFormP(op any) any {
	return (alEq(op, alSym("lbl")) ||
		alEq(op, alSym("align8")) ||
		alEq(op, alSym("align16")) ||
		alEq(op, alSym("align32")) ||
		alEq(op, alSym("u64")) ||
		alEq(op, alSym("u64-lbl")) ||
		alEq(op, alSym("addr")) ||
		alEq(op, alSym("bytes")) ||
		alEq(op, alSym("zeros")))
}

// Push `n` AArch64 `nop` (`0xd503201f`) 4-byte chunks onto `acc` (in reverse order).
// local
func xaBeA64PushNopsEnc(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaBeA64PushNopsEnc(alWrap((n - 1)), alCons(xaPkU32(3573751839), acc))
	}
}

// Bind queued label names to a virtual address and code/data flag, rejecting duplicate definitions.
func xaBeA64BindPending(pending any, vaddr any, codeP any, lbls any) any {
	if (pending == nil) {
		return lbls
	} else {
		nm := alHead(pending)
		if alHas(lbls, nm) {
			panic(alCat("Duplicate AArch64 label: ", alStr(nm)))
		} else {
			return xaBeA64BindPending(alTail(pending), vaddr, codeP, alPut(lbls, nm, alCons(vaddr, codeP)))
		}
	}
}

// Return the encoded byte length of one AArch64 instruction, far-branch pair (8B), or data directive.
func xaBeA64FormSize(form any, pos any) any {
	op := alHead(form)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"):
		return 0
	case alSym("align8"):
		return xaBeA64AlignPad(pos, 8)
	case alSym("align16"):
		return xaBeA64AlignPad(pos, 16)
	case alSym("align32"):
		return xaBeA64AlignPad(pos, 32)
	case alSym("u64"), alSym("u64-lbl"), alSym("addr"):
		return 8
	case alSym("bytes"):
		return alLen(nth(1, form))
	case alSym("zeros"):
		cnt := nth(1, form)
		if (cnt > 0) {
			return cnt
		} else {
			return 0
		}
	case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"), alSym("adrp-lbl"), alSym("adrp-add-lbl"), alSym("adrp-ldr-lbl"), alSym("adrp-str-lbl"), alSym("adr-ldr-w"), alSym("adr-ldr-h"), alSym("adr-ldr-b"), alSym("adr-str-w"), alSym("adr-str-h"), alSym("adr-str-b"), alSym("bcond-far"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz-far"), alSym("tbnz-far"):
		return 8
	case alSym("qs-chk"):
		return 12
	default:
		return 4
	}
}

// Pass-1 layout walk assigning virtual addresses to all labels and checking 4-byte instruction alignment.
func xaBeA64LayoutLoop(forms any, pos any, vbase any, pending any, lbls any) any {
	if (forms == nil) {
		return alCons(pos, func() any { if (pending == nil) { return lbls }; return xaBeA64BindPending(pending, (vbase + pos), nil, lbls) }())
	} else {
		form := alHead(forms)
		op := alHead(form)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			return xaBeA64LayoutLoop(alTail(forms), pos, vbase, alCons(alHead(alTail(form)), pending), lbls)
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
			return xaBeA64LayoutLoop(alTail(forms), alWrap((pos + pad)), vbase, pending, lbls)
		case alSym("u64"), alSym("u64-lbl"), alSym("addr"), alSym("bytes"), alSym("zeros"):
			sz := xaBeA64FormSize(form, pos)
			return xaBeA64LayoutLoop(
				alTail(forms),
				alWrap((pos + sz)),
				vbase,
				nil,
				func() any { if (pending == nil) { return lbls }; return xaBeA64BindPending(pending, (vbase + pos), nil, lbls) }(),
			)
		default:
			if (!((pos & 3) == 0)) {
				panic(alCat("Unaligned AArch64 instruction at ", alStr(pos)))
			} else {
				sz := func() any {
					__xar_case_k_2 := op
					switch __xar_case_k_2 {
					case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"), alSym("adrp-lbl"), alSym("adrp-add-lbl"), alSym("adrp-ldr-lbl"), alSym("adrp-str-lbl"), alSym("adr-ldr-w"), alSym("adr-ldr-h"), alSym("adr-ldr-b"), alSym("adr-str-w"), alSym("adr-str-h"), alSym("adr-str-b"), alSym("bcond-far"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz-far"), alSym("tbnz-far"):
						return 8
					default:
						return 4
					}
				}()
				return xaBeA64LayoutLoop(
					alTail(forms),
					alWrap((pos + sz)),
					vbase,
					nil,
					func() any { if (pending == nil) { return lbls }; return xaBeA64BindPending(pending, (vbase + pos), true, lbls) }(),
				)
			}
		}
	}
}

// Rewrite out-of-range conditional branches (`bcond`/`cbz`/`cbnz` > ±1 MiB, `tbz`/`tbnz` > ±32 KiB) to `*-far`.
func xaBeA64WidenBcondLoop(forms any, pos any, vbase any, lbls any, changed any, acc any) any {
	if (forms == nil) {
		return alCons(changed, reverse(acc))
	} else {
		form := alHead(forms)
		op := alHead(form)
		sz := xaBeA64FormSize(form, pos)
		if (alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) {
			tgt := xaBeA64LookupLbl(nth(2, form), lbls, true)
			delta := (tgt - (vbase + pos))
			if ((delta < -1048576) || (delta >= 1048576)) {
				farOp := func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("bcond"):
						return alSym("bcond-far")
					case alSym("cbz"):
						return alSym("cbz-far")
					default:
						return alSym("cbnz-far")
					}
				}()
				return xaBeA64WidenBcondLoop(
					alTail(forms),
					(pos + sz),
					vbase,
					lbls,
					true,
					alCons([]any{farOp, nth(1, form), nth(2, form)}, acc),
				)
			} else {
				return xaBeA64WidenBcondLoop(alTail(forms), (pos + sz), vbase, lbls, changed, alCons(form, acc))
			}
		} else if (alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) {
			tgt := xaBeA64LookupLbl(nth(3, form), lbls, true)
			delta := (tgt - (vbase + pos))
			if ((delta < -32768) || (delta >= 32768)) {
				farOp := func() any { if alEq(op, alSym("tbz")) { return alSym("tbz-far") }; return alSym("tbnz-far") }()
				return xaBeA64WidenBcondLoop(
					alTail(forms),
					(pos + sz),
					vbase,
					lbls,
					true,
					alCons([]any{farOp, nth(1, form), nth(2, form), nth(3, form)}, acc),
				)
			} else {
				return xaBeA64WidenBcondLoop(alTail(forms), (pos + sz), vbase, lbls, changed, alCons(form, acc))
			}
		} else {
			return xaBeA64WidenBcondLoop(alTail(forms), (pos + sz), vbase, lbls, changed, alCons(form, acc))
		}
	}
}

// Fast check for any `tbz`/`tbnz` exceeding ±32 KiB when total code span is between 32 KiB and 1 MiB.
func xaBeA64HasOobTbzP(forms any, pos any, vbase any, lbls any) any {
	if (forms == nil) {
		return nil
	} else {
		form := alHead(forms)
		op := alHead(form)
		sz := xaBeA64FormSize(form, pos)
		if ((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) &&
			alTruthy(func() any {
				delta := (xaBeA64LookupLbl(nth(3, form), lbls, true) - (vbase + pos))
				return ((delta < -32768) || (delta >= 32768))
			}())) {
			return true
		} else {
			return xaBeA64HasOobTbzP(alTail(forms), (pos + sz), vbase, lbls)
		}
	}
}

// Iterate layout and conditional-branch widening until all branch displacements fit their instruction ranges.
func xaBeA64LayoutCodeFixpoint(forms any, startPos any, vbase any) any {
	lay := xaBeA64LayoutLoop(forms, startPos, vbase, nil, map[any]any{})
	span := (alHead(lay) - startPos)
	if (span < 32768) {
		return []any{alHead(lay), alTail(lay), forms}
	} else if ((span < 1048576) && (!(alTruthy(xaBeA64HasOobTbzP(forms, startPos, vbase, alTail(lay)))))) {
		return []any{alHead(lay), alTail(lay), forms}
	} else {
		wr := xaBeA64WidenBcondLoop(forms, startPos, vbase, alTail(lay), nil, nil)
		if alTruthy(alHead(wr)) {
			return xaBeA64LayoutCodeFixpoint(alTail(wr), startPos, vbase)
		} else {
			return []any{alHead(lay), alTail(lay), forms}
		}
	}
}

// Pass-2 encoder converting laid-out code (`code-p = t`) or data (`code-p = nil`) forms into little-endian chunks.
// Emits AArch64 `nop` (`0xd503201f`) padding for `align32` in code, and zero bytes in data.
func xaBeA64EncodeLoopEx(forms any, pos any, vbase any, lbls any, codeP any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		form := alHead(forms)
		op := alHead(form)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			return xaBeA64EncodeLoopEx(alTail(forms), pos, vbase, lbls, codeP, acc)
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
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + pad),
				vbase,
				lbls,
				codeP,
				func() any { if (alTruthy(codeP) && alEq(op, alSym("align32")) && ((pad & 3) == 0)) { return xaBeA64PushNopsEnc(alShr(pad, 2), acc) }; return xaPushZerosRaw(pad, acc) }(),
			)
		case alSym("zeros"):
			cnt := nth(1, form)
			if (cnt > 0) {
				return xaBeA64EncodeLoopEx(alTail(forms), (pos + cnt), vbase, lbls, codeP, xaPushZerosRaw(cnt, acc))
			} else {
				return xaBeA64EncodeLoopEx(alTail(forms), pos, vbase, lbls, codeP, acc)
			}
		case alSym("bytes"):
			s := nth(1, form)
			return xaBeA64EncodeLoopEx(alTail(forms), (pos + alLen(s)), vbase, lbls, codeP, xaPushAsciiRaw(s, acc))
		case alSym("u64"):
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				xaPushU64Raw(nth(1, form), acc),
			)
		case alSym("u64-lbl"), alSym("addr"):
			tgt := xaBeA64LookupLbl(nth(1, form), lbls, nil)
			addend := func() any { if (xaListLen(form) >= 3) { return nth(2, form) }; return 0 }()
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				xaPushU64Raw((tgt + addend), acc),
			)
		case alSym("adr-lbl"):
			ws := xaBeA64AdrpWords(nth(1, form), nth(2, form), (vbase + pos), lbls)
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), acc)),
			)
		case alSym("adr-lbl-add"):
			ws := xaBeA64AdrpAddWords(nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls)
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), acc)),
			)
		case alSym("adr-ldr-x"):
			ws := xaBeA64AdrpLdrWords(nth(1, form), nth(2, form), (vbase + pos), lbls)
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), acc)),
			)
		case alSym("adr-str-x"):
			ws := xaBeA64AdrpStrWords(nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls)
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), acc)),
			)
		case alSym("bcond-far"):
			ws := xaBeA64BcondFarWords(nth(1, form), nth(2, form), (vbase + pos), lbls)
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), acc)),
			)
		case alSym("cbz-far"), alSym("cbnz-far"):
			ws := xaBeA64CbzFarWords(alEq(op, alSym("cbnz-far")), nth(1, form), nth(2, form), (vbase + pos), lbls)
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), acc)),
			)
		case alSym("tbz-far"), alSym("tbnz-far"):
			ws := xaBeA64TbzFarWords(
				alEq(op, alSym("tbnz-far")),
				nth(1, form),
				nth(2, form),
				nth(3, form),
				(vbase + pos),
				lbls,
			)
			return xaBeA64EncodeLoopEx(
				alTail(forms),
				(pos + 8),
				vbase,
				lbls,
				codeP,
				alCons(xaPkU32(alTail(ws)), alCons(xaPkU32(alHead(ws)), acc)),
			)
		default:
			w := xaBeA64InstWord(form, (vbase + pos), lbls)
			return xaBeA64EncodeLoopEx(alTail(forms), (pos + 4), vbase, lbls, codeP, alCons(xaPkU32(w), acc))
		}
	}
}

// Pass-2 code encoder converting laid-out code forms into packed little-endian byte chunks.
func xaBeA64EncodeLoop(forms any, pos any, vbase any, lbls any, acc any) any {
	return xaBeA64EncodeLoopEx(forms, pos, vbase, lbls, true, acc)
}

// Emit the 64-byte ELF64 executable header for Linux AArch64 (`e_machine = EM_AARCH64 = 183`).
func xaBeA64PushEhdr(entry any, phnum any, acc any) any {
	__th_1 := acc
	__th_2 := alCons(xaPk4(127, 69, 76, 70), __th_1)
	__th_3 := alCons(xaPk4(2, 1, 1, 0), __th_2)
	__th_4 := alCons(-8, __th_3)
	__th_5 := alCons(xaPk4(2, 0, 183, 0), __th_4)
	__th_6 := alCons(xaPk4(1, 0, 0, 0), __th_5)
	__th_7 := xaPushU64Raw(entry, __th_6)
	__th_8 := xaPushU64Raw(64, __th_7)
	__th_9 := alCons(-12, __th_8)
	__th_10 := alCons(xaPk4(64, 0, 56, 0), __th_9)
	__th_11 := alCons(xaPkU32(phnum), __th_10)
	return alCons(-4, __th_11)
}

// Emit one 56-byte `PT_LOAD` ELF64 program header describing an RX code or RW data+bss segment.
func xaBeA64PushPhdr(flags any, off any, vaddr any, filesz any, memsz any, align any, acc any) any {
	__th_1 := acc
	__th_2 := alCons(xaPkU32(1), __th_1)
	__th_3 := alCons(xaPkU32(flags), __th_2)
	__th_4 := xaPushU64Raw(off, __th_3)
	__th_5 := xaPushU64Raw(vaddr, __th_4)
	__th_6 := xaPushU64Raw(vaddr, __th_5)
	__th_7 := xaPushU64Raw(filesz, __th_6)
	__th_8 := xaPushU64Raw(memsz, __th_7)
	return xaPushU64Raw(align, __th_8)
}

// File offset and virtual address of the RW data segment behind `code-end` code bytes, as (offset . vaddr). The
// offset is only 16-byte aligned, so no zero padding fills the file up to a 64 KiB boundary; the address keeps
// it congruent modulo the 64 KiB maximum page size and starts past the code segment's last 64 KiB page, so
// 4/16/64 KiB page kernels and qemu-aarch64 map the two segments without overlap.
func xaBeA64DataSegLayout(codeEnd int64, vbase int64) any {
	off := xaBeA64AlignUp(codeEnd, 16)
	return alCons(off, ((vbase + xaBeA64AlignUp(codeEnd, 65536)) + (off & 65535)))
}

// Two-segment static Linux AArch64 ELF64 writer:
// Segment 0 (RX): ELF header + 2 Phdrs (176B) + 16B zero pad (32B aligned, 0x4000c0) + code-forms
// Segment 1 (RW): data-forms + bss, unpadded in the file and 64 KiB page-congruent in memory
func xaBeA64EmitElf(codeForms any, dataForms any, bssSize any) any {
	vbase := 4194304
	codeOff := xaElfCodeOff()
	cinfo := xaBeA64LayoutCodeFixpoint(codeForms, codeOff, vbase)
	codeEnd := nth(0, cinfo)
	tbl1 := nth(1, cinfo)
	wcode := nth(2, cinfo)
	dseg := xaBeA64DataSegLayout(codeEnd, vbase)
	dataOff := alHead(dseg)
	dataVaddr := alTail(dseg)
	dlay := xaBeA64LayoutLoop(dataForms, 0, dataVaddr, nil, tbl1)
	dataSz := alHead(dlay)
	tbl2 := alTail(dlay)
	bssPad := xaBeA64AlignPad(dataSz, 8)
	bssVaddr := ((dataVaddr + dataSz) + bssPad)
	tbl3 := alPut(tbl2, "xa_bss_base", alCons(bssVaddr, nil))
	entry := xaBeA64LookupLbl("_start", tbl3, true)
	dmemsz := ((dataSz + bssPad) + bssSize)
	r0 := xaBeA64PushEhdr(entry, 2, nil)
	r1 := xaBeA64PushPhdr(5, 0, vbase, codeEnd, codeEnd, 65536, r0)
	r2 := xaBeA64PushPhdr(6, dataOff, dataVaddr, dataSz, dmemsz, 65536, r1)
	r2p := xaPushZerosRaw(xaElfHdrPad(codeOff, 176), r2)
	r3 := xaBeA64EncodeLoop(wcode, codeOff, vbase, tbl3, r2p)
	gap := (dataOff - codeEnd)
	r4 := xaPushZerosRaw(gap, r3)
	r5 := xaBeA64EncodeLoopEx(dataForms, 0, dataVaddr, tbl3, nil, r4)
	totBytes := (dataOff + dataSz)
	return alCons(totBytes, reverse(r5))
}

// Push one packed instruction word onto the reversed chunk list shared with the x86-64 encoder.
// local
func xaBeA64ObjPushU32(w any, acc any) any {
	return alCons(xaPkU32(w), acc)
}

// Keep the existing modulo-2^64 encoding of arbitrary integer data words.
// local
func xaBeA64ObjPushU64(v any, acc any) any {
	u := func() any { if (v < 0) { return (v + alBigInt("18446744073709551616")) }; return v }()
	lo := alMod(u, 4294967296)
	hi := alMod(alDiv(u, 4294967296), 4294967296)
	return xaBeA64ObjPushU32(hi, xaBeA64ObjPushU32(lo, acc))
}

// Query an option from an opts map or alist, returning `default` when absent.
func xaBeA64ObjOpt(opts any, key any, default_ any) any {
	if (opts == nil) {
		return default_
	} else if pairp(opts) {
		h := alHead(opts)
		if (pairp(h) && (alEqual(alHead(h), key) || alEqual(alStr(alHead(h)), alStr(key)))) {
			return alTail(h)
		} else {
			return xaBeA64ObjOpt(alTail(opts), key, default_)
		}
	} else {
		v := alGet(opts, key)
		if (v == nil) {
			return default_
		} else {
			return v
		}
	}
}

// Build a name -> t membership map from a list of external symbol name strings.
func xaBeA64ObjExtSet(exts any, m any) any {
	if (exts == nil) {
		return m
	} else {
		return xaBeA64ObjExtSet(alTail(exts), alPut(m, alHead(exts), true))
	}
}

// Build a name -> offset map for extra .bss labels supplied via opts.
func xaBeA64ObjBssMap(pairs any, m any) any {
	if (pairs == nil) {
		return m
	} else {
		p := alHead(pairs)
		return xaBeA64ObjBssMap(alTail(pairs), alPut(m, alHead(p), alTail(p)))
	}
}

// Classify a symbolic relocation target into its section/binding kind (text, data, bss, or ext).
func xaBeA64ObjSymKind(name any, textLbls any, dataLbls any, bssLbls any, extSet any) any {
	if ((!(textLbls == nil)) && alHas(textLbls, name)) {
		return alSym("text")
	} else if ((!(dataLbls == nil)) && alHas(dataLbls, name)) {
		return alSym("data")
	} else if ((!(bssLbls == nil)) && alHas(bssLbls, name)) {
		return alSym("bss")
	} else if ((!(extSet == nil)) && alHas(extSet, name)) {
		return alSym("ext")
	} else {
		panic(alCat("xa-be-a64-emit-obj-bundle: unresolved symbol: ", alStr(name)))
	}
}

// Select the AArch64 scaled LDR/STR base opcode and relocation kind for a bit width (8, 16, 32, or 64).
func xaBeA64ObjLdstInfo(isStore any, width any) any {
	__xar_case_k := width
	switch __xar_case_k {
	case 64:
		return alCons(func() any { if alTruthy(isStore) { return 4177526784 }; return 4181721088 }(), alSym("a64-ldst64-lo12"))
	case 32:
		return alCons(func() any { if alTruthy(isStore) { return 3103784960 }; return 3107979264 }(), alSym("a64-ldst32-lo12"))
	case 16:
		return alCons(func() any { if alTruthy(isStore) { return 2030043136 }; return 2034237440 }(), alSym("a64-ldst16-lo12"))
	case 8:
		return alCons(func() any { if alTruthy(isStore) { return 956301312 }; return 960495616 }(), alSym("a64-ldst8-lo12"))
	default:
		panic(alCat("xa-be-a64-emit-obj-bundle: unsupported ldst width: ", alStr(width)))
	}
}

// Collect ordered label definitions from a code or data form list into ObjBundle local-def records.
func xaBeA64ObjCollectDefs(forms any, sec any, lbls any, kind any, seen any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		form := alHead(forms)
		if (pairp(form) && alEq(alHead(form), alSym("lbl"))) {
			nm := nth(1, form)
			if ((!stringp(nm)) || alHas(seen, nm)) {
				return xaBeA64ObjCollectDefs(alTail(forms), sec, lbls, kind, seen, acc)
			} else {
				info := alGet(lbls, nm)
				off := func() any { if pairp(info) { return alHead(info) }; return info }()
				return xaBeA64ObjCollectDefs(
					alTail(forms),
					sec,
					lbls,
					kind,
					alPut(seen, nm, true),
					alCons(xaObjMkSym(nm, sec, off, 0, kind), acc),
				)
			}
		} else {
			return xaBeA64ObjCollectDefs(alTail(forms), sec, lbls, kind, seen, acc)
		}
	}
}

// Collect .bss local-def records from (name . off) pairs plus xa_bss_base.
func xaBeA64ObjCollectBssDefs(pairs any, seen any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		p := alHead(pairs)
		nm := alHead(p)
		off := alTail(p)
		if alHas(seen, nm) {
			return xaBeA64ObjCollectBssDefs(alTail(pairs), seen, acc)
		} else {
			return xaBeA64ObjCollectBssDefs(
				alTail(pairs),
				alPut(seen, nm, true),
				alCons(xaObjMkSym(nm, alSym("bss"), off, 0, alSym("obj")), acc),
			)
		}
	}
}

// Resolve user-supplied global-defs entries (5-tuple, (c-name . lbl-name), or string) to ObjBundle sym records.
func xaBeA64ObjResolveGlobals(gdefs any, textLbls any, dataLbls any, bssLbls any, acc any) any {
	if (gdefs == nil) {
		return reverse(acc)
	} else {
		g := alHead(gdefs)
		if (pairp(g) && (xaListLen(g) >= 5) && numberp(xaObjSymOff(g))) {
			return xaBeA64ObjResolveGlobals(alTail(gdefs), textLbls, dataLbls, bssLbls, alCons(g, acc))
		} else {
			cname := func() any {
				if stringp(g) {
					return g
				} else if (pairp(g) && (xaListLen(g) >= 5)) {
					return xaObjSymName(g)
				} else if pairp(g) {
					return alHead(g)
				} else {
					panic("xa-be-a64-emit-obj-bundle: invalid global-def")
				}
			}()
			lname := func() any {
				if stringp(g) {
					return g
				} else if (pairp(g) && (xaListLen(g) >= 5)) {
					if stringp(xaObjSymOff(g)) {
						return xaObjSymOff(g)
					} else {
						return cname
					}
				} else if pairp(g) {
					return alTail(g)
				} else {
					return cname
				}
			}()
			sym := func() any {
				if alHas(textLbls, lname) {
					return xaObjMkSym(cname, alSym("text"), alHead(alGet(textLbls, lname)), 0, alSym("func"))
				} else if alHas(dataLbls, lname) {
					return xaObjMkSym(cname, alSym("data"), alHead(alGet(dataLbls, lname)), 0, alSym("obj"))
				} else if alHas(bssLbls, lname) {
					return xaObjMkSym(cname, alSym("bss"), alGet(bssLbls, lname), 0, alSym("obj"))
				} else {
					panic(alCat("xa-be-a64-emit-obj-bundle: global symbol not defined: ", alStr(lname)))
				}
			}()
			return xaBeA64ObjResolveGlobals(alTail(gdefs), textLbls, dataLbls, bssLbls, alCons(sym, acc))
		}
	}
}

// Encode relocatable .text forms, resolving intra-.text branches directly and collecting relocations.
// Compact 6-arg inner loop encoding relocatable .text forms using packed `oenv = (vec text-lbls data-lbls bss-lbls apple-p)`
// and `ext-st = (cons ext-set exts-acc)` so loop state stays in registers on x86-64.
// local
func xaBeA64ObjEncodeCodeLoop(forms any, pos any, oenv any, bytesAcc any, trelsAcc any, extSt any) any {
	if (forms == nil) {
		return []any{xaObjChunksStr(bytesAcc), reverse(trelsAcc), reverse(alTail(extSt))}
	} else {
		form := alHead(forms)
		op := alHead(form)
		textLbls := alVecRef(oenv, 0)
		if (alTruthy(alVecRef(oenv, 3)) && alEq(op, alSym("svc"))) {
			panic("Apple targets forbid raw Linux svc instruction")
		} else {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"):
				return xaBeA64ObjEncodeCodeLoop(alTail(forms), pos, oenv, bytesAcc, trelsAcc, extSt)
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
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + pad)),
					oenv,
					func() any { if (alEq(op, alSym("align32")) && ((pad & 3) == 0)) { return xaBeA64PushNopsEnc(alShr(pad, 2), bytesAcc) }; return xaPushZerosRaw(pad, bytesAcc) }(),
					trelsAcc,
					extSt,
				)
			case alSym("zeros"):
				cnt := alHead(alTail(form))
				if (cnt > 0) {
					return xaBeA64ObjEncodeCodeLoop(
						alTail(forms),
						alWrap((pos + cnt)),
						oenv,
						xaPushZerosRaw(cnt, bytesAcc),
						trelsAcc,
						extSt,
					)
				} else {
					return xaBeA64ObjEncodeCodeLoop(alTail(forms), pos, oenv, bytesAcc, trelsAcc, extSt)
				}
			case alSym("bytes"):
				s := alHead(alTail(form))
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + alLen(s))),
					oenv,
					xaPushAsciiRaw(s, bytesAcc),
					trelsAcc,
					extSt,
				)
			case alSym("u64"):
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 8)),
					oenv,
					xaBeA64ObjPushU64(alHead(alTail(form)), bytesAcc),
					trelsAcc,
					extSt,
				)
			case alSym("bl"), alSym("b"):
				lbl := alHead(alTail(form))
				if alHas(textLbls, lbl) {
					w := xaBeA64InstWord(form, pos, textLbls)
					return xaBeA64ObjEncodeCodeLoop(
						alTail(forms),
						alWrap((pos + 4)),
						oenv,
						xaBeA64ObjPushU32(w, bytesAcc),
						trelsAcc,
						extSt,
					)
				} else {
					w := func() any { if alEq(op, alSym("bl")) { return 2483027968 }; return 335544320 }()
					rk := func() any { if alEq(op, alSym("bl")) { return alSym("a64-call26") }; return alSym("a64-jump26") }()
					tr := xaObjMkTreloc(pos, rk, alSym("ext"), lbl, 0, alWrap((pos + 4)))
					extSet := alHead(extSt)
					extsAcc := alTail(extSt)
					extSt1 := func() any { if alHas(extSet, lbl) { return extSt }; return alCons(alPut(extSet, lbl, true), alCons(lbl, extsAcc)) }()
					return xaBeA64ObjEncodeCodeLoop(
						alTail(forms),
						alWrap((pos + 4)),
						oenv,
						xaBeA64ObjPushU32(w, bytesAcc),
						alCons(tr, trelsAcc),
						extSt1,
					)
				}
			case alSym("adr-lbl"), alSym("adrp-lbl"), alSym("adr-lbl-add"), alSym("adrp-add-lbl"):
				rd := xaBeA64ChkReg31(alHead(alTail(form)), "adrp rd")
				lbl := nth(2, form)
				addend := func() any { if pairp(alTail(alTail(alTail(form)))) { return nth(3, form) }; return 0 }()
				sk := xaBeA64ObjSymKind(lbl, textLbls, alVecRef(oenv, 1), alVecRef(oenv, 2), alHead(extSt))
				w0 := xaBeA64U32((2415919104 | rd))
				w1 := xaBeA64Imm12Word(2432696320, rd, rd, 0)
				tr0 := xaObjMkTreloc(pos, alSym("a64-adrp"), sk, lbl, addend, alWrap((pos + 4)))
				tr1 := xaObjMkTreloc(alWrap((pos + 4)), alSym("a64-add-lo12"), sk, lbl, addend, alWrap((pos + 8)))
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 8)),
					oenv,
					xaBeA64ObjPushU32(w1, xaBeA64ObjPushU32(w0, bytesAcc)),
					alCons(tr1, alCons(tr0, trelsAcc)),
					extSt,
				)
			case alSym("adr-ldr-x"), alSym("adr-ldr-w"), alSym("adr-ldr-h"), alSym("adr-ldr-b"), alSym("adrp-ldr-lbl"):
				rt := xaBeA64ChkReg31(alHead(alTail(form)), "adrp-ldr rt")
				lbl := nth(2, form)
				width := func() any {
					if alEq(op, alSym("adr-ldr-x")) {
						return 64
					} else if alEq(op, alSym("adr-ldr-w")) {
						return 32
					} else if alEq(op, alSym("adr-ldr-h")) {
						return 16
					} else if alEq(op, alSym("adr-ldr-b")) {
						return 8
					} else if pairp(alTail(alTail(alTail(form)))) {
						return nth(3, form)
					} else {
						return 64
					}
				}()
				addend := func() any { if (alEq(op, alSym("adrp-ldr-lbl")) && (xaListLen(form) >= 5)) { return nth(4, form) }; return 0 }()
				li := xaBeA64ObjLdstInfo(nil, width)
				sk := xaBeA64ObjSymKind(lbl, textLbls, alVecRef(oenv, 1), alVecRef(oenv, 2), alHead(extSt))
				w0 := xaBeA64U32((2415919104 | rt))
				w1 := xaBeA64LdstScaledWord(alHead(li), rt, rt, 0, alShr(width, 3))
				tr0 := xaObjMkTreloc(pos, alSym("a64-adrp"), sk, lbl, addend, alWrap((pos + 4)))
				tr1 := xaObjMkTreloc(alWrap((pos + 4)), alTail(li), sk, lbl, addend, alWrap((pos + 8)))
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 8)),
					oenv,
					xaBeA64ObjPushU32(w1, xaBeA64ObjPushU32(w0, bytesAcc)),
					alCons(tr1, alCons(tr0, trelsAcc)),
					extSt,
				)
			case alSym("adr-str-x"), alSym("adr-str-w"), alSym("adr-str-h"), alSym("adr-str-b"), alSym("adrp-str-lbl"):
				rt := xaBeA64ChkReg31(alHead(alTail(form)), "adrp-str rt")
				rd := xaBeA64ChkReg31(nth(2, form), "adrp-str rd")
				lbl := nth(3, form)
				width := func() any {
					if alEq(op, alSym("adr-str-x")) {
						return 64
					} else if alEq(op, alSym("adr-str-w")) {
						return 32
					} else if alEq(op, alSym("adr-str-h")) {
						return 16
					} else if alEq(op, alSym("adr-str-b")) {
						return 8
					} else if (xaListLen(form) >= 5) {
						return nth(4, form)
					} else {
						return 64
					}
				}()
				addend := func() any { if (alEq(op, alSym("adrp-str-lbl")) && (xaListLen(form) >= 6)) { return nth(5, form) }; return 0 }()
				li := xaBeA64ObjLdstInfo(true, width)
				sk := xaBeA64ObjSymKind(lbl, textLbls, alVecRef(oenv, 1), alVecRef(oenv, 2), alHead(extSt))
				w0 := xaBeA64U32((2415919104 | rd))
				w1 := xaBeA64LdstScaledWord(alHead(li), rt, rd, 0, alShr(width, 3))
				tr0 := xaObjMkTreloc(pos, alSym("a64-adrp"), sk, lbl, addend, alWrap((pos + 4)))
				tr1 := xaObjMkTreloc(alWrap((pos + 4)), alTail(li), sk, lbl, addend, alWrap((pos + 8)))
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 8)),
					oenv,
					xaBeA64ObjPushU32(w1, xaBeA64ObjPushU32(w0, bytesAcc)),
					alCons(tr1, alCons(tr0, trelsAcc)),
					extSt,
				)
			case alSym("bcond-far"):
				ws := xaBeA64BcondFarWords(alHead(alTail(form)), nth(2, form), pos, textLbls)
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 8)),
					oenv,
					xaBeA64ObjPushU32(alTail(ws), xaBeA64ObjPushU32(alHead(ws), bytesAcc)),
					trelsAcc,
					extSt,
				)
			case alSym("cbz-far"), alSym("cbnz-far"):
				ws := xaBeA64CbzFarWords(
					alEq(op, alSym("cbnz-far")),
					alHead(alTail(form)),
					nth(2, form),
					pos,
					textLbls,
				)
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 8)),
					oenv,
					xaBeA64ObjPushU32(alTail(ws), xaBeA64ObjPushU32(alHead(ws), bytesAcc)),
					trelsAcc,
					extSt,
				)
			case alSym("tbz-far"), alSym("tbnz-far"):
				ws := xaBeA64TbzFarWords(
					alEq(op, alSym("tbnz-far")),
					alHead(alTail(form)),
					nth(2, form),
					nth(3, form),
					pos,
					textLbls,
				)
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 8)),
					oenv,
					xaBeA64ObjPushU32(alTail(ws), xaBeA64ObjPushU32(alHead(ws), bytesAcc)),
					trelsAcc,
					extSt,
				)
			default:
				w := xaBeA64InstWord(form, pos, textLbls)
				return xaBeA64ObjEncodeCodeLoop(
					alTail(forms),
					alWrap((pos + 4)),
					oenv,
					xaBeA64ObjPushU32(w, bytesAcc),
					trelsAcc,
					extSt,
				)
			}
		}
	}
}

// Encode relocatable .text forms into bytes, AArch64 relocations, and discovered external symbols (enforcing Apple zero-svc).
func xaBeA64ObjEncodeCode(forms any, pos any, textLbls any, dataLbls any, bssLbls any, extSet any, appleP any, bytesAcc any, trelsAcc any, extsAcc any) any {
	return xaBeA64ObjEncodeCodeLoop(
		forms,
		pos,
		[]any{textLbls, dataLbls, bssLbls, appleP},
		bytesAcc,
		trelsAcc,
		alCons(extSet, extsAcc),
	)
}

// Encode relocatable .data forms into bytes and collect 64-bit pointer relocations for u64-lbl/addr.
func xaBeA64ObjEncodeData(forms any, pos any, textLbls any, dataLbls any, bssLbls any, extSet any, bytesAcc any, drelsAcc any) any {
	if (forms == nil) {
		return alCons(xaObjChunksStr(bytesAcc), reverse(drelsAcc))
	} else {
		form := alHead(forms)
		op := alHead(form)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			return xaBeA64ObjEncodeData(
				alTail(forms),
				pos,
				textLbls,
				dataLbls,
				bssLbls,
				extSet,
				bytesAcc,
				drelsAcc,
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
			return xaBeA64ObjEncodeData(
				alTail(forms),
				alWrap((pos + pad)),
				textLbls,
				dataLbls,
				bssLbls,
				extSet,
				xaPushZerosRaw(pad, bytesAcc),
				drelsAcc,
			)
		case alSym("zeros"):
			cnt := nth(1, form)
			if (cnt > 0) {
				return xaBeA64ObjEncodeData(
					alTail(forms),
					alWrap((pos + cnt)),
					textLbls,
					dataLbls,
					bssLbls,
					extSet,
					xaPushZerosRaw(cnt, bytesAcc),
					drelsAcc,
				)
			} else {
				return xaBeA64ObjEncodeData(
					alTail(forms),
					pos,
					textLbls,
					dataLbls,
					bssLbls,
					extSet,
					bytesAcc,
					drelsAcc,
				)
			}
		case alSym("bytes"):
			s := nth(1, form)
			return xaBeA64ObjEncodeData(
				alTail(forms),
				alWrap((pos + alLen(s))),
				textLbls,
				dataLbls,
				bssLbls,
				extSet,
				xaPushAsciiRaw(s, bytesAcc),
				drelsAcc,
			)
		case alSym("u64"):
			v := nth(1, form)
			if stringp(v) {
				sk := xaBeA64ObjSymKind(v, textLbls, dataLbls, bssLbls, extSet)
				dr := xaObjMkDreloc(pos, sk, v, 0)
				return xaBeA64ObjEncodeData(
					alTail(forms),
					alWrap((pos + 8)),
					textLbls,
					dataLbls,
					bssLbls,
					extSet,
					xaPushZerosRaw(8, bytesAcc),
					alCons(dr, drelsAcc),
				)
			} else {
				return xaBeA64ObjEncodeData(
					alTail(forms),
					alWrap((pos + 8)),
					textLbls,
					dataLbls,
					bssLbls,
					extSet,
					xaBeA64ObjPushU64(v, bytesAcc),
					drelsAcc,
				)
			}
		case alSym("u64-lbl"), alSym("addr"):
			lbl := nth(1, form)
			addend := func() any { if (xaListLen(form) >= 3) { return nth(2, form) }; return 0 }()
			sk := xaBeA64ObjSymKind(lbl, textLbls, dataLbls, bssLbls, extSet)
			dr := xaObjMkDreloc(pos, sk, lbl, addend)
			return xaBeA64ObjEncodeData(
				alTail(forms),
				alWrap((pos + 8)),
				textLbls,
				dataLbls,
				bssLbls,
				extSet,
				xaPushZerosRaw(8, bytesAcc),
				alCons(dr, drelsAcc),
			)
		default:
			panic(alCat("xa-be-a64-emit-obj-bundle: unsupported .data form: ", alStr(op)))
		}
	}
}

// Build a map of static quote IDs from `(qid . datum)` list `sq` for O(1) filtering.
// local
func xaBeA64QsQidSet(sq any, m any) any {
	if (sq == nil) {
		return m
	} else {
		return xaBeA64QsQidSet(alTail(sq), alPut(m, alHead(alHead(sq)), true))
	}
}

// Append one field unpack of AArch64 `xa_qs_fix` onto reversed IR `acc`: load u32 `[x7+src-off]`,
// decode tag 1 (DAG cell), 2 (source slot deref), 4 (static string), or sign-extended small fixnum / nil (7),
// and store the 64-bit value at `[x2+dst-off]`.
// local
func xaBeA64QsFixFieldIr(srcOff any, dstOff any, sfx any, acc any) any {
	la := alCat(".Lxa_qs_fa", sfx)
	lb := alCat(".Lxa_qs_fb", sfx)
	lc := alCat(".Lxa_qs_fc", sfx)
	le := alCat(".Lxa_qs_fe", sfx)
	return xaRevPrepend(
		[]any{
			[]any{alSym("ldr-w"), 0, 7, srcOff},
			[]any{alSym("and-bm"), 9, 0, 0, 2},
			[]any{alSym("cmp-i"), 9, 1},
			[]any{alSym("bcond"), "ne", la},
			[]any{alSym("ubfm"), 0, 0, 3, 63},
			[]any{alSym("add-r-lsl"), 0, 0, 0, 1},
			[]any{alSym("add-r-lsl"), 0, 6, 0, 3},
			[]any{alSym("add-i"), 0, 0, 1},
			[]any{alSym("b"), le},
			[]any{alSym("lbl"), la},
			[]any{alSym("cmp-i"), 9, 2},
			[]any{alSym("bcond"), "ne", lb},
			[]any{alSym("ubfm"), 0, 0, 3, 63},
			[]any{alSym("ldr-rx"), 0, 8, 0, 1},
			[]any{alSym("ldr-x"), 0, 0, 0},
			[]any{alSym("b"), le},
			[]any{alSym("lbl"), lb},
			[]any{alSym("cmp-i"), 9, 4},
			[]any{alSym("bcond"), "ne", lc},
			[]any{alSym("ubfm"), 0, 0, 3, 63},
			[]any{alSym("ldr-rx"), 0, 8, 0, 1},
			[]any{alSym("add-i"), 0, 0, 2},
			[]any{alSym("b"), le},
			[]any{alSym("lbl"), lc},
			[]any{alSym("sbfm"), 0, 0, 0, 31},
			[]any{alSym("lbl"), le},
			[]any{alSym("str-x"), 0, 2, dstOff},
		},
		acc,
	)
}

// Self-contained AArch64 `xa_qs_chk` / `xa_qs_fix` routines (forward IR). Fast path uses acquire `ldar` on
// `[xa_qs_state]` without touching NZCV; slow path preserves x0..x10, x16..x17, x29..x30, and NZCV, takes the
// ARMv8.0 LL/SC spin lock at `[xa_qs_state+8]`, unpacks `xqp_all` into `.bss` `xa_qs_cells`, fills every `xq_*`
// root slot, and publishes `[xa_qs_state] = 1` with release `stlr`.
func xaBeA64QsRoutinesIr() any {
	__th_1 := nil
	__th_2 := xaRevPrepend(
		[]any{
			[]any{alSym("lbl"), "xa_qs_chk"},
			[]any{alSym("stp-pre"), 16, 17, 31, -2},
			[]any{alSym("adr-lbl"), 16, "xa_qs_state"},
			[]any{alSym("ldar-x"), 17, 16},
			[]any{alSym("cbz"), 17, ".Lxa_qs_slow"},
			[]any{alSym("ldp-post"), 16, 17, 31, 2},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), ".Lxa_qs_slow"},
			[]any{alSym("sub-i"), 31, 31, 112},
			[]any{alSym("stp-off"), 0, 1, 31, 0},
			[]any{alSym("stp-off"), 2, 3, 31, 2},
			[]any{alSym("stp-off"), 4, 5, 31, 4},
			[]any{alSym("stp-off"), 6, 7, 31, 6},
			[]any{alSym("stp-off"), 8, 9, 31, 8},
			[]any{alSym("mrs-sysreg"), 17, 23056},
			[]any{alSym("stp-off"), 10, 17, 31, 10},
			[]any{alSym("stp-off"), 29, 30, 31, 12},
			[]any{alSym("mov-rr"), 3, 16},
			[]any{alSym("add-i"), 4, 3, 8},
			[]any{alSym("movz"), 5, 1, 0},
			[]any{alSym("lbl"), ".Lxa_qs_retry"},
			[]any{alSym("ldar-x"), 0, 3},
			[]any{alSym("cbnz"), 0, ".Lxa_qs_out"},
			[]any{alSym("ldaxr-x"), 0, 4},
			[]any{alSym("cbnz"), 0, ".Lxa_qs_spin"},
			[]any{alSym("stlxr-x"), 1, 5, 4},
			[]any{alSym("cbnz"), 1, ".Lxa_qs_spin"},
			[]any{alSym("ldar-x"), 0, 3},
			[]any{alSym("cbnz"), 0, ".Lxa_qs_unlock"},
			[]any{alSym("bl"), "xa_qs_fix"},
			[]any{alSym("stlr-x"), 5, 3},
			[]any{alSym("lbl"), ".Lxa_qs_unlock"},
			[]any{alSym("movz"), 0, 0, 0},
			[]any{alSym("stlr-x"), 0, 4},
			[]any{alSym("b"), ".Lxa_qs_out"},
			[]any{alSym("lbl"), ".Lxa_qs_spin"},
			[]any{alSym("clrex")},
			[]any{alSym("yield")},
			[]any{alSym("b"), ".Lxa_qs_retry"},
			[]any{alSym("lbl"), ".Lxa_qs_out"},
			[]any{alSym("ldp-off"), 29, 30, 31, 12},
			[]any{alSym("ldp-off"), 10, 17, 31, 10},
			[]any{alSym("msr-sysreg"), 17, 23056},
			[]any{alSym("ldp-off"), 8, 9, 31, 8},
			[]any{alSym("ldp-off"), 6, 7, 31, 6},
			[]any{alSym("ldp-off"), 4, 5, 31, 4},
			[]any{alSym("ldp-off"), 2, 3, 31, 2},
			[]any{alSym("ldp-off"), 0, 1, 31, 0},
			[]any{alSym("add-i"), 31, 31, 112},
			[]any{alSym("ldp-post"), 16, 17, 31, 2},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), "xa_qs_fix"},
			[]any{alSym("adr-lbl"), 6, "xa_qs_cells"},
			[]any{alSym("mov-rr"), 2, 6},
			[]any{alSym("adr-lbl"), 7, "xqp_all"},
			[]any{alSym("ldr-x"), 1, 3, 24},
			[]any{alSym("adr-lbl"), 8, "xa_qs_src"},
			[]any{alSym("movz"), 10, 6152, 0},
			[]any{alSym("lbl"), ".Lxa_qs_cell"},
			[]any{alSym("cbz"), 1, ".Lxa_qs_roots"},
			[]any{alSym("str-x"), 10, 2, 0},
		},
		__th_1,
	)
	__th_3 := xaBeA64QsFixFieldIr(0, 8, "a", __th_2)
	__th_4 := xaBeA64QsFixFieldIr(4, 16, "d", __th_3)
	__th_5 := xaRevPrepend(
		[]any{
			[]any{alSym("add-i"), 7, 7, 8},
			[]any{alSym("add-i"), 2, 2, 24},
			[]any{alSym("sub-i"), 1, 1, 1},
			[]any{alSym("b"), ".Lxa_qs_cell"},
			[]any{alSym("lbl"), ".Lxa_qs_roots"},
			[]any{alSym("adr-lbl"), 7, "xa_qs_roots"},
			[]any{alSym("ldr-x"), 1, 3, 32},
			[]any{alSym("lbl"), ".Lxa_qs_rloop"},
			[]any{alSym("cbz"), 1, ".Lxa_qs_done"},
			[]any{alSym("ldr-x"), 0, 7, 0},
			[]any{alSym("add-r"), 0, 0, 6},
			[]any{alSym("ldr-x"), 9, 7, 8},
			[]any{alSym("str-x"), 0, 9, 0},
			[]any{alSym("add-i"), 7, 7, 16},
			[]any{alSym("sub-i"), 1, 1, 1},
			[]any{alSym("b"), ".Lxa_qs_rloop"},
			[]any{alSym("lbl"), ".Lxa_qs_done"},
			[]any{alSym("ret")},
		},
		__th_4,
	)
	return reverse(__th_5)
}

// Collect the set of static quote slot labels (`xq_<qid>`) listed in `xa_qs_roots` of AArch64 `data-forms`.
func xaBeA64QsRootsSet(dataForms any, inRoots any, m any) any {
	if (dataForms == nil) {
		return m
	} else {
		f := alHead(dataForms)
		op := func() any { if pairp(f) { return alHead(f) }; return nil }()
		if alEq(op, alSym("lbl")) {
			nm := nth(1, f)
			if alEqual(nm, "xa_qs_roots") {
				return xaBeA64QsRootsSet(alTail(dataForms), true, m)
			} else if alTruthy(inRoots) {
				return m
			} else {
				return xaBeA64QsRootsSet(alTail(dataForms), nil, m)
			}
		} else if (alTruthy(inRoots) &&
			(alEq(op, alSym("addr")) || alEq(op, alSym("u64-lbl"))) &&
			stringp(nth(1, f))) {
			return xaBeA64QsRootsSet(alTail(dataForms), true, alPut(m, nth(1, f), true))
		} else {
			return xaBeA64QsRootsSet(alTail(dataForms), inRoots, m)
		}
	}
}

// Shift `(label . offset)` BSS pairs by `base`, prepending onto `acc`.
func xaBeA64QsShiftBssPairs(pairs any, base any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		return xaBeA64QsShiftBssPairs(
			alTail(pairs),
			base,
			alCons(alCons(alHead(p), alWrap((base + alTail(p)))), acc),
		)
	}
}

// True when any string operand in `ops` is a static quote slot in `qs-set`.
// local
func xaBeA64QsOpsInSetP(ops any, qsSet any) any {
	if (!pairp(ops)) {
		return nil
	} else if (stringp(alHead(ops)) && alHas(qsSet, alHead(ops))) {
		return true
	} else {
		return xaBeA64QsOpsInSetP(alTail(ops), qsSet)
	}
}

// Guard every `(adr-ldr-x reg lbl)` targeting a static quote slot in `qs-set` with a register/flag-preserving
// `stp x29, x30; bl xa_qs_chk; ldp x29, x30` prefix for relocatable object bundles; fail closed on other refs.
// local
func xaBeA64QsRewriteObjCode(forms any, qsSet any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("adr-ldr-x")) && alHas(qsSet, nth(2, f))) {
			return xaBeA64QsRewriteObjCode(
				alTail(forms),
				qsSet,
				alCons(f, alCons([]any{alSym("ldp-post"), 29, 30, 31, 2}, alCons([]any{alSym("bl"), "xa_qs_chk"}, alCons([]any{alSym("stp-pre"), 29, 30, 31, -2}, acc)))),
			)
		} else if (pairp(f) &&
			(!(alEq(alHead(f), alSym("lbl")))) &&
			alTruthy(xaBeA64QsOpsInSetP(alTail(f), qsSet))) {
			panic(alCat("xa-be-a64-qs-rewrite-obj-code: unguarded static quote op: ", alStr(alHead(f))))
		} else {
			return xaBeA64QsRewriteObjCode(alTail(forms), qsSet, alCons(f, acc))
		}
	}
}

// Synthesize module init IR under `initlbl` building all quotes eagerly (used by XAO, JIT, and sandbox builds).
func xaBeA64InitProgramIrAs(initlbl any, allowskip any, cmod any, topFn any, fnLblMap any) any {
	return xaBeA64InitProgramCore(initlbl, allowskip, cmod, reverse(xaCmodXcmquos(cmod)), topFn, fnLblMap)
}

// Dispatch `xa_init_program` to the lazy global static-quote DAG builder when non-sandbox static quotes exist.
func xaBeA64InitProgramQsDispatch(cmod any, topFn any, fnLblMap any) any {
	sq := func() any { if alTruthy(xaCmodSandboxP(cmod)) { return nil }; return xaQsStaticQuos(reverse(xaCmodXcmquos(cmod)), nil) }()
	if (sq == nil) {
		return xaBeA64InitProgramIrAs("xa_init_program", true, cmod, topFn, fnLblMap)
	} else {
		return xaBeA64InitProgramQs(cmod, sq, topFn, fnLblMap)
	}
}

// Build `xa_init_program` plus lazy global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`) and AArch64
// unpack routines (`xa_qs_chk`, `xa_qs_fix`), keeping only eager quotes in `xa_init_program`.
func xaBeA64InitProgramQs(cmod any, sq any, topFn any, fnLblMap any) any {
	st0 := []any{cmod, map[any]any{}, nil, 0, map[any]any{}, nil, 0, map[any]any{}, map[any]any{}, nil, 0}
	ir := xaQsImagesLoop(sq, nil, st0)
	st1 := alAt(ir, 1)
	qmod1 := alAt(st1, 0)
	ncells := alAt(st1, 10)
	packed := bytesConcat(reverse(alAt(st1, 9)))
	eager := xaQsEagerQuos(reverse(xaCmodXcmquos(qmod1)), xaBeA64QsQidSet(sq, map[any]any{}), nil)
	ipr := xaBeA64InitProgramCore("xa_init_program", true, qmod1, eager, topFn, fnLblMap)
	mod1 := alHead(ipr)
	qsData := xaQsData(alAt(ir, 0), alAt(st1, 5), reverse(alAt(st1, 2)), packed, ncells, mod1)
	mod2 := xaBeA64CmodSetData(mod1, xaRevPrepend(qsData, xaCmodXcmdata(mod1)))
	return alCons(mod2, xaAppendFast(alTail(ipr), xaBeA64QsRoutinesIr()))
}

// Collect relocatable AArch64 code/data/bss forms into a unified ObjBundle feeding both ELF64 and Mach-O emitters.
func xaBeA64EmitObjBundle(codeForms0 any, dataForms0 any, bssSize0 any, globalDefs any, extSyms any, tgtDesc any, opts any) any {
	dsplit := xaRtBssSplit(dataForms0, alSym("lbl"), alSym("zeros"))
	dataForms := alHead(dsplit)
	ubssSz := alHead(alTail(dsplit))
	ubssBase := func() any { if (ubssSz > 0) { return xaBeA64AlignUp(bssSize0, 16) }; return bssSize0 }()
	bssSize := alWrap((ubssBase + ubssSz))
	qsSet := xaBeA64QsRootsSet(dataForms, nil, map[any]any{})
	codeForms := func() any { if (alLen(qsSet) > 0) { return xaBeA64QsRewriteObjCode(codeForms0, qsSet, nil) }; return codeForms0 }()
	cinfo := xaBeA64LayoutCodeFixpoint(codeForms, 0, 0)
	textLbls := nth(1, cinfo)
	wcode := nth(2, cinfo)
	dlay := xaBeA64LayoutLoop(dataForms, 0, 0, nil, map[any]any{})
	dataLbls := alTail(dlay)
	extraBss0 := xaBeA64ObjOpt(opts, alSym("bss-lbls"), nil)
	extraBss := func() any { if (ubssSz > 0) { return xaBeA64QsShiftBssPairs(alTail(alTail(dsplit)), ubssBase, extraBss0) }; return extraBss0 }()
	bssPairs := alCons(alCons("xa_bss_base", 0), extraBss)
	bssLbls := xaBeA64ObjBssMap(bssPairs, map[any]any{})
	extSet0 := xaBeA64ObjExtSet(extSyms, map[any]any{})
	appleP := alAnd((!(tgtDesc == nil)), func() any { return xaTgtAppleP(tgtDesc) })
	cres := xaBeA64ObjEncodeCode(wcode, 0, textLbls, dataLbls, bssLbls, extSet0, appleP, nil, nil, extSyms)
	textBytes := nth(0, cres)
	allExts := nth(2, cres)
	dres := xaBeA64ObjEncodeData(dataForms, 0, textLbls, dataLbls, bssLbls, extSet0, nil, nil)
	dataBytes := alHead(dres)
	tmap := xaObjMapNumTrelocs(nth(1, cres), textLbls, dataLbls, map[any]any{}, nil, nil)
	dmap := xaObjMapNumDrelocs(alTail(dres), textLbls, dataLbls, nth(2, tmap), nth(1, tmap), nil)
	textRelocs := nth(0, tmap)
	dataRelocs := nth(0, dmap)
	tDefs := xaBeA64ObjCollectDefs(wcode, alSym("text"), textLbls, alSym("func"), map[any]any{}, nil)
	dDefs := xaBeA64ObjCollectDefs(dataForms, alSym("data"), dataLbls, alSym("obj"), map[any]any{}, nil)
	bDefs := xaBeA64ObjCollectBssDefs(bssPairs, map[any]any{}, nil)
	localDefs := xaAppendFast(tDefs, xaAppendFast(dDefs, xaAppendFast(bDefs, reverse(nth(1, dmap)))))
	resolvedGlobals := xaBeA64ObjResolveGlobals(globalDefs, textLbls, dataLbls, bssLbls, nil)
	os := xaTgtOs(tgtDesc)
	objFmt := xaTgtObjFmt(tgtDesc)
	libP := xaBeA64ObjOpt(opts, alSym("lib-p"), nil)
	libPfx := xaBeA64ObjOpt(opts, alSym("lib-pfx"), "")
	minos := xaBeA64ObjOpt(opts, alSym("minos"), 0)
	sdk := xaBeA64ObjOpt(opts, alSym("sdk"), 0)
	return xaObjMkBundle(
		"aarch64",
		os,
		objFmt,
		libP,
		libPfx,
		minos,
		sdk,
		textBytes,
		dataBytes,
		bssSize,
		textRelocs,
		dataRelocs,
		localDefs,
		resolvedGlobals,
		allExts,
	)
}

