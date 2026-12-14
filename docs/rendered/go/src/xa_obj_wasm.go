// [Alien pure view (go) | 209 fns, 0 structs | 3 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// Valtype byte for i32 values.
func xaObjWasmI32() any {
	return 127
}

// Valtype byte for i64 values.
func xaObjWasmI64() any {
	return 126
}

// Valtype byte for f32 values.
func xaObjWasmF32() any {
	return 125
}

// Valtype byte for f64 values.
func xaObjWasmF64() any {
	return 124
}

// Block type byte for an empty (void) structured block.
func xaObjWasmBtVoid() any {
	return 64
}

// Prepend one byte (masked to 0..255) onto a reversed accumulator.
func xaObjWasmB(x any, acc any) any {
	return alCons((x & 255), acc)
}

// Prepend a list of literal bytes (in forward order) onto a reversed accumulator.
func xaObjWasmBs(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaObjWasmBs(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Prepend an unsigned LEB128 integer (any non-negative magnitude, BigInt-safe) onto a reversed accumulator.
func xaObjWasmUleb(v any, acc any) any {
	if (v < 0) {
		panic("xa-obj-wasm: negative unsigned LEB128 immediate")
	} else {
		return xaObjWasmUlebLoop(v, acc)
	}
}

// Emit the remaining groups after checking the unsigned LEB128 input.
func xaObjWasmUlebLoop(v any, acc any) any {
	byte_2 := alMod(v, 128)
	rest := alDiv((v - byte_2), 128)
	if (rest == 0) {
		return alCons(byte_2, acc)
	} else {
		return xaObjWasmUlebLoop(rest, alCons((byte_2 + 128), acc))
	}
}

// Prepend a signed LEB128 integer (BigInt-safe, floored arithmetic) onto a reversed accumulator.
func xaObjWasmSleb(v any, acc any) any {
	byte_2 := alMod(v, 128)
	rest := alDiv((v - byte_2), 128)
	sign := (byte_2 & 64)
	if (((rest == 0) && (sign == 0)) || ((rest == -1) && (sign == 64))) {
		return alCons(byte_2, acc)
	} else {
		return xaObjWasmSleb(rest, alCons((byte_2 + 128), acc))
	}
}

// Normalize a raw 64-bit bit pattern for the signed LEB128 representation.
func xaObjWasmNormI64(v any) any {
	if ((v >= -9223372036854775808) && (v < alBigInt("9223372036854775808"))) {
		return v
	} else {
		m := alMod(v, alBigInt("18446744073709551616"))
		if (m >= alBigInt("9223372036854775808")) {
			return (m - alBigInt("18446744073709551616"))
		} else {
			return m
		}
	}
}

// Normalize an integer into the signed 32-bit range.
func xaObjWasmNormI32(v any) any {
	m := alMod(v, 4294967296)
	if (m >= 2147483648) {
		return (m - 4294967296)
	} else {
		return m
	}
}

// Prepend a little-endian fixed-width unsigned integer of `n` bytes onto a reversed accumulator.
func xaObjWasmLe(v any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		byte_2 := alMod(v, 256)
		return xaObjWasmLe(alDiv((v - byte_2), 256), alWrap((n - 1)), alCons(byte_2, acc))
	}
}

// Prepend the raw bytes of a string (length-prefixed as a wasm `name`) onto a reversed accumulator.
func xaObjWasmName(s any, acc any) any {
	return xaObjWasmStrBytes(s, 0, alLen(s), xaObjWasmUleb(alLen(s), acc))
}

// Prepend the bytes of `s[i..n)` onto a reversed accumulator.
func xaObjWasmStrBytes(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaObjWasmStrBytes(s, alWrap((i + 1)), n, alCons(alAt(s, i), acc))
	}
}

// Prepend a forward byte list onto a reversed accumulator (alias of xa-obj-wasm-bs for clarity at call sites).
func xaObjWasmFwd(xs any, acc any) any {
	return xaObjWasmBs(xs, acc)
}

// Return the length of a list without Stage-0 recursion.
func xaObjWasmLen(xs any) any {
	return xaObjWasmLenLoop(xs, 0)
}

// Tail-recursive list length counter.
func xaObjWasmLenLoop(xs any, n any) any {
	if (xs == nil) {
		return n
	} else {
		return xaObjWasmLenLoop(alTail(xs), alWrap((n + 1)))
	}
}

// Reverse a list (forward bytes from a reversed accumulator).
func xaObjWasmRev(xs any) any {
	return reverse(xs)
}

// Emit a one-byte opcode.
func xaObjWasmOp(code any, acc any) any {
	return alCons(code, acc)
}

// Emit an opcode followed by one unsigned LEB immediate (local/global/func/label indices).
func xaObjWasmOpU(code any, x any, acc any) any {
	return xaObjWasmUleb(x, alCons(code, acc))
}

// Emit an opcode followed by two unsigned LEB immediates (call_indirect, memarg).
func xaObjWasmOpUu(code any, x any, y any, acc any) any {
	return xaObjWasmUleb(y, xaObjWasmUleb(x, alCons(code, acc)))
}

// Emit `i32.const v`.
func xaObjWasmI32Const(v any, acc any) any {
	return xaObjWasmSleb(xaObjWasmNormI32(v), alCons(65, acc))
}

// Emit `i64.const v`.
func xaObjWasmI64Const(v any, acc any) any {
	return xaObjWasmSleb(xaObjWasmNormI64(v), alCons(66, acc))
}

// Emit `f64.const` from a raw 64-bit IEEE bit pattern (any integer; normalized to u64 little-endian).
func xaObjWasmF64ConstBits(bits any, acc any) any {
	return xaObjWasmLe(alMod(bits, alBigInt("18446744073709551616")), 8, alCons(68, acc))
}

// Emit `f32.const` from a raw 32-bit IEEE bit pattern.
func xaObjWasmF32ConstBits(bits any, acc any) any {
	return xaObjWasmLe(alMod(bits, 4294967296), 4, alCons(67, acc))
}

// Emit `local.get i`.
func xaObjWasmLocalGet(i any, acc any) any {
	return xaObjWasmUleb(i, alCons(32, acc))
}

// Emit `local.set i`.
func xaObjWasmLocalSet(i any, acc any) any {
	return xaObjWasmUleb(i, alCons(33, acc))
}

// Emit `local.tee i`.
func xaObjWasmLocalTee(i any, acc any) any {
	return xaObjWasmUleb(i, alCons(34, acc))
}

// Emit `global.get i`.
func xaObjWasmGlobalGet(i any, acc any) any {
	return xaObjWasmUleb(i, alCons(35, acc))
}

// Emit `global.set i`.
func xaObjWasmGlobalSet(i any, acc any) any {
	return xaObjWasmUleb(i, alCons(36, acc))
}

// Emit `call f`.
func xaObjWasmCall(f any, acc any) any {
	return xaObjWasmUleb(f, alCons(16, acc))
}

// Emit `return_call f` (tail-call proposal).
func xaObjWasmReturnCall(f any, acc any) any {
	return xaObjWasmUleb(f, alCons(18, acc))
}

// Emit `call_indirect type table0`.
func xaObjWasmCallIndirect(ty any, acc any) any {
	return alCons(0, xaObjWasmUleb(ty, alCons(17, acc)))
}

// Emit `return_call_indirect type table0` (tail-call proposal).
func xaObjWasmReturnCallIndirect(ty any, acc any) any {
	return alCons(0, xaObjWasmUleb(ty, alCons(19, acc)))
}

// Emit `br depth`.
func xaObjWasmBr(d any, acc any) any {
	return xaObjWasmUleb(d, alCons(12, acc))
}

// Emit `br_if depth`.
func xaObjWasmBrIf(d any, acc any) any {
	return xaObjWasmUleb(d, alCons(13, acc))
}

// Emit `br_table` with a forward list of label depths and a default depth.
func xaObjWasmBrTable(depths any, dflt any, acc any) any {
	return xaObjWasmUleb(
		dflt,
		xaObjWasmBrTableLoop(depths, xaObjWasmUleb(xaObjWasmLen(depths), alCons(14, acc))),
	)
}

// Emit each br_table target depth.
func xaObjWasmBrTableLoop(ds any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		return xaObjWasmBrTableLoop(alTail(ds), xaObjWasmUleb(alHead(ds), acc))
	}
}

// Emit `block` with a block type byte (64 = void, or a valtype byte).
func xaObjWasmBlock(bt any, acc any) any {
	return alCons(bt, alCons(2, acc))
}

// Emit `loop` with a block type byte.
func xaObjWasmLoop(bt any, acc any) any {
	return alCons(bt, alCons(3, acc))
}

// Emit `if` with a block type byte.
func xaObjWasmIf(bt any, acc any) any {
	return alCons(bt, alCons(4, acc))
}

// Emit `else`.
func xaObjWasmElse(acc any) any {
	return alCons(5, acc)
}

// Emit `end`.
func xaObjWasmEnd(acc any) any {
	return alCons(11, acc)
}

// Emit `return`.
func xaObjWasmReturn(acc any) any {
	return alCons(15, acc)
}

// Emit `unreachable`.
func xaObjWasmUnreachable(acc any) any {
	return alCons(0, acc)
}

// Emit `drop`.
func xaObjWasmDrop(acc any) any {
	return alCons(26, acc)
}

// Emit `select` (numeric operands).
func xaObjWasmSelect(acc any) any {
	return alCons(27, acc)
}

// Emit a load/store opcode with memarg (align log2, offset).
func xaObjWasmMem(code any, align any, off any, acc any) any {
	return xaObjWasmUleb(off, xaObjWasmUleb(align, alCons(code, acc)))
}

// Emit `memory.size 0`.
func xaObjWasmMemorySize(acc any) any {
	return alCons(0, alCons(63, acc))
}

// Emit `memory.grow 0`.
func xaObjWasmMemoryGrow(acc any) any {
	return alCons(0, alCons(64, acc))
}

// Emit a 0xFC-prefixed opcode (saturating truncation and bulk memory) with sub-opcode `sub`.
func xaObjWasmFc(sub any, acc any) any {
	return xaObjWasmUleb(sub, alCons(252, acc))
}

// Emit a 0xFD-prefixed SIMD128 opcode with sub-opcode `sub` (ULEB-encoded, so sub-opcodes >= 128 take two bytes).
func xaObjWasmSimd(sub any, acc any) any {
	return xaObjWasmUleb(sub, alCons(253, acc))
}

// Emit a SIMD128 lane instruction (`extract_lane` / `replace_lane`) with its one-byte lane index.
func xaObjWasmSimdLane(sub any, lane any, acc any) any {
	return alCons((lane & 255), xaObjWasmSimd(sub, acc))
}

// Emit `v128.const` (or `i8x16.shuffle` when sub is 13) followed by the 16 raw immediate bytes of list bs.
func xaObjWasmSimdBytes(sub any, bs any, acc any) any {
	return xaObjWasmBs(bs, xaObjWasmSimd(sub, acc))
}

// Emit `memory.copy 0 0`.
func xaObjWasmMemoryCopy(acc any) any {
	return alCons(0, alCons(0, xaObjWasmFc(10, acc)))
}

// Emit `memory.fill 0`.
func xaObjWasmMemoryFill(acc any) any {
	return alCons(0, xaObjWasmFc(11, acc))
}

// Emit legacy-EH `try` with a block type.
func xaObjWasmTry(bt any, acc any) any {
	return alCons(bt, alCons(6, acc))
}

// Emit legacy-EH `catch tag`.
func xaObjWasmCatch(tag any, acc any) any {
	return xaObjWasmUleb(tag, alCons(7, acc))
}

// Emit legacy-EH `catch_all`.
func xaObjWasmCatchAll(acc any) any {
	return alCons(25, acc)
}

// Emit legacy-EH `throw tag`.
func xaObjWasmThrow(tag any, acc any) any {
	return xaObjWasmUleb(tag, alCons(8, acc))
}

// Emit legacy-EH `rethrow depth`.
func xaObjWasmRethrow(d any, acc any) any {
	return xaObjWasmUleb(d, alCons(9, acc))
}

// Fetch an alist entry value from a module spec, or nil.
func xaObjWasmSpecGet(spec any, k any) any {
	if (spec == nil) {
		return nil
	} else if alEq(alHead(alHead(spec)), k) {
		return alTail(alHead(spec))
	} else {
		return xaObjWasmSpecGet(alTail(spec), k)
	}
}

// Prepend a vector of valtypes (length-prefixed) onto a reversed accumulator.
func xaObjWasmValtypes(vs any, acc any) any {
	return xaObjWasmBs(vs, xaObjWasmUleb(xaObjWasmLen(vs), acc))
}

// Encode the type section entries.
func xaObjWasmEncTypes(ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		t0 := alHead(ts)
		return xaObjWasmEncTypes(
			alTail(ts),
			xaObjWasmValtypes(nth(1, t0), xaObjWasmValtypes(nth(0, t0), alCons(96, acc))),
		)
	}
}

// Encode function import entries.
func xaObjWasmEncImports(is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		i0 := alHead(is)
		return xaObjWasmEncImports(
			alTail(is),
			xaObjWasmUleb(nth(2, i0), alCons(0, xaObjWasmName(nth(1, i0), xaObjWasmName(nth(0, i0), acc)))),
		)
	}
}

// Validate non-shared linear memory limits (1 <= mn <= mx <= 65536).
func xaObjWasmCheckMemLimits(mn any, mx any) any {
	if ((!numberp(mn)) || (mn < 1)) {
		panic(alCat("xa-obj-wasm: invalid memory min pages ", alStr(mn)))
	} else if ((!numberp(mx)) || (mx < mn) || (mx > 65536)) {
		panic(alCat("xa-obj-wasm: invalid memory max pages ", alStr(mx), " (min ", alStr(mn), ")"))
	} else {
		return true
	}
}

// Encode one non-shared linear memory import `(module field min max)` (kind 0x02, limits flag 0x01 = min+max).
func xaObjWasmEncMemImport(mi any, acc any) any {
	md := nth(0, mi)
	fl := nth(1, mi)
	mn := nth(2, mi)
	mx := nth(3, mi)
	if ((!stringp(md)) || (alLen(md) == 0)) {
		panic("xa-obj-wasm: mem-import module must be a non-empty string")
	} else if ((!stringp(fl)) || (alLen(fl) == 0)) {
		panic("xa-obj-wasm: mem-import field must be a non-empty string")
	} else {
		xaObjWasmCheckMemLimits(mn, mx)
		return xaObjWasmLimits(mn, mx, alCons(2, xaObjWasmName(fl, xaObjWasmName(md, acc))))
	}
}

// Encode the function section (type index per defined function).
func xaObjWasmEncFuncsec(fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		return xaObjWasmEncFuncsec(alTail(fs), xaObjWasmUleb(nth(0, alHead(fs)), acc))
	}
}

// Encode resizable limits (min, optional max).
func xaObjWasmLimits(mn any, mx any, acc any) any {
	if (mx == nil) {
		return xaObjWasmUleb(mn, alCons(0, acc))
	} else {
		return xaObjWasmUleb(mx, xaObjWasmUleb(mn, alCons(1, acc)))
	}
}

// Encode global entries.
func xaObjWasmEncGlobals(gs any, acc any) any {
	if (gs == nil) {
		return acc
	} else {
		g := alHead(gs)
		return xaObjWasmEncGlobals(
			alTail(gs),
			alCons(11, xaObjWasmBs(
				nth(2, g),
				alCons(func() any { if alTruthy(nth(1, g)) { return 1 }; return 0 }(), alCons(nth(0, g), acc)),
			)),
		)
	}
}

// Reject duplicate names across all export kinds before producing an invalid module.
func xaObjWasmCheckExports(es any, seen any) any {
	if (es == nil) {
		return true
	} else {
		name := nth(0, alHead(es))
		if alHas(seen, name) {
			panic(alCat("unsupported on wasm32: duplicate export name ", name))
		} else {
			return xaObjWasmCheckExports(alTail(es), alPut(seen, name, true))
		}
	}
}

// Encode export entries.
func xaObjWasmEncExports(es any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		e := alHead(es)
		return xaObjWasmEncExports(
			alTail(es),
			xaObjWasmUleb(nth(2, e), alCons(nth(1, e), xaObjWasmName(nth(0, e), acc))),
		)
	}
}

// Encode a list of unsigned indices (length-prefixed).
func xaObjWasmIdxVec(xs any, acc any) any {
	return xaObjWasmIdxLoop(xs, xaObjWasmUleb(xaObjWasmLen(xs), acc))
}

// Encode each index of an index vector.
func xaObjWasmIdxLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaObjWasmIdxLoop(alTail(xs), xaObjWasmUleb(alHead(xs), acc))
	}
}

// Encode active element segments for table 0 (flags 0, i32.const offset).
func xaObjWasmEncElems(es any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		e := alHead(es)
		return xaObjWasmEncElems(
			alTail(es),
			xaObjWasmIdxVec(nth(1, e), alCons(11, xaObjWasmI32Const(nth(0, e), alCons(0, acc)))),
		)
	}
}

// Encode active data segments for memory 0 (flags 0, i32.const offset).
func xaObjWasmEncDatas(ds any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		d := alHead(ds)
		bs := nth(1, d)
		return xaObjWasmEncDatas(
			alTail(ds),
			xaObjWasmBs(
				bs,
				xaObjWasmUleb(xaObjWasmLen(bs), alCons(11, xaObjWasmI32Const(nth(0, d), alCons(0, acc)))),
			),
		)
	}
}

// Compress a list of local valtypes into (count type) runs (reversed run list).
func xaObjWasmLocalRuns(ls any, cur any, cnt any, acc any) any {
	if (ls == nil) {
		if (cnt > 0) {
			return alCons([]any{cnt, cur}, acc)
		} else {
			return acc
		}
	} else if ((cnt > 0) && alEqual(alHead(ls), cur)) {
		return xaObjWasmLocalRuns(alTail(ls), cur, alWrap((cnt + 1)), acc)
	} else {
		return xaObjWasmLocalRuns(
			alTail(ls),
			alHead(ls),
			1,
			func() any { if (cnt > 0) { return alCons([]any{cnt, cur}, acc) }; return acc }(),
		)
	}
}

// Encode local declaration runs (already in forward order).
func xaObjWasmEncLocalRuns(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaObjWasmEncLocalRuns(
			alTail(rs),
			alCons(nth(1, alHead(rs)), xaObjWasmUleb(nth(0, alHead(rs)), acc)),
		)
	}
}

// Encode one function body (locals + instructions + end) as a size-prefixed entry.
func xaObjWasmEncBody(f any, acc any) any {
	runs := reverse(xaObjWasmLocalRuns(nth(1, f), 0, 0, nil))
	hdr := xaObjWasmEncLocalRuns(runs, xaObjWasmUleb(xaObjWasmLen(runs), nil))
	body := nth(2, f)
	sz := alWrap((alWrap((xaObjWasmLen(hdr) + xaObjWasmLen(body))) + 1))
	return alCons(11, xaObjWasmBs(body, xaObjWasmBs(reverse(hdr), xaObjWasmUleb(sz, acc))))
}

// Encode all function bodies of the code section.
func xaObjWasmEncCode(fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		return xaObjWasmEncCode(alTail(fs), xaObjWasmEncBody(alHead(fs), acc))
	}
}

// Compute exact Code-section-relative `(code-start . code-len)` byte spans for each function body in `fs`.
func xaObjWasmCodeSpansLoop(fs any, off any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		runs := reverse(xaObjWasmLocalRuns(nth(1, f), 0, 0, nil))
		hdr := xaObjWasmEncLocalRuns(runs, xaObjWasmUleb(xaObjWasmLen(runs), nil))
		hlen := xaObjWasmLen(hdr)
		blen := xaObjWasmLen(nth(2, f))
		sz := alWrap((alWrap((hlen + blen)) + 1))
		suleb := xaObjWasmLen(xaObjWasmUleb(sz, nil))
		cstart := alWrap((alWrap((off + suleb)) + hlen))
		clen := alWrap((blen + 1))
		return xaObjWasmCodeSpansLoop(
			alTail(fs),
			alWrap((alWrap((off + suleb)) + sz)),
			alCons(alCons(cstart, clen), acc),
		)
	}
}

// Return Code-section-relative `(code-start . code-len)` byte spans for all function bodies `fs` (WebAssembly DWARF PCs).
func xaObjWasmCodeSpans(fs any) any {
	return xaObjWasmCodeSpansLoop(fs, xaObjWasmLen(xaObjWasmUleb(xaObjWasmLen(fs), nil)), nil)
}

// Encode the function-name subsection entries (index, name); a nil name leaves that function unnamed.
func xaObjWasmEncFnames(ns any, i any, acc any) any {
	if (ns == nil) {
		return acc
	} else if (alHead(ns) == nil) {
		return xaObjWasmEncFnames(alTail(ns), alWrap((i + 1)), acc)
	} else {
		return xaObjWasmEncFnames(
			alTail(ns),
			alWrap((i + 1)),
			xaObjWasmName(alHead(ns), xaObjWasmUleb(i, acc)),
		)
	}
}

// Number of non-nil names in ns.
func xaObjWasmNamedCount(ns any, n any) any {
	if (ns == nil) {
		return n
	} else if (alHead(ns) == nil) {
		return xaObjWasmNamedCount(alTail(ns), n)
	} else {
		return xaObjWasmNamedCount(alTail(ns), alWrap((n + 1)))
	}
}

// Append a section `(id size content)` given its REVERSED content accumulator; skipped when `emit-p` is nil.
func xaObjWasmSection(id any, contentRev any, emitP any, acc any) any {
	if (!alTruthy(emitP)) {
		return acc
	} else {
		return xaObjWasmBs(reverse(contentRev), xaObjWasmUleb(xaObjWasmLen(contentRev), alCons(id, acc)))
	}
}

// Encode a module spec alist into the forward byte list of a binary .wasm module.
func xaObjWasmEmit(spec any) any {
	types := xaObjWasmSpecGet(spec, alSym("types"))
	imports := xaObjWasmSpecGet(spec, alSym("imports"))
	funcs := xaObjWasmSpecGet(spec, alSym("funcs"))
	table := xaObjWasmSpecGet(spec, alSym("table"))
	memory := xaObjWasmSpecGet(spec, alSym("memory"))
	memImport := xaObjWasmSpecGet(spec, alSym("mem-import"))
	_ = func() any { if ((!(memory == nil)) && (!(memImport == nil))) { return func() any { panic("xa-obj-wasm: cannot both import and define linear memory") }() }; return true }()
	_ = func() any { if (memory == nil) { return true }; return xaObjWasmCheckMemLimits(nth(0, memory), nth(1, memory)) }()
	impCnt := alWrap((xaObjWasmLen(imports) + func() any { if (memImport == nil) { return 0 }; return 1 }()))
	impBody := func() any {
		if (impCnt == 0) {
			return nil
		} else {
			b0 := xaObjWasmEncImports(imports, xaObjWasmUleb(impCnt, nil))
			if (memImport == nil) {
				return b0
			} else {
				return xaObjWasmEncMemImport(memImport, b0)
			}
		}
	}()
	tags := xaObjWasmSpecGet(spec, alSym("tags"))
	globals := xaObjWasmSpecGet(spec, alSym("globals"))
	exports := xaObjWasmSpecGet(spec, alSym("exports"))
	_ = xaObjWasmCheckExports(exports, map[any]any{})
	start := xaObjWasmSpecGet(spec, alSym("start"))
	elems := xaObjWasmSpecGet(spec, alSym("elems"))
	datas := xaObjWasmSpecGet(spec, alSym("datas"))
	names := xaObjWasmSpecGet(spec, alSym("names"))
	_ = func() any { if (xaObjWasmLen(names) > alWrap((xaObjWasmLen(imports) + xaObjWasmLen(funcs)))) { return func() any { panic("wasm name section: function index out of range") }() }; return true }()
	customs := xaObjWasmSpecGet(spec, alSym("customs"))
	a0 := xaObjWasmBs([]any{0, 97, 115, 109, 1, 0, 0, 0}, nil)
	a1 := xaObjWasmSection(
		1,
		xaObjWasmEncTypes(types, xaObjWasmUleb(xaObjWasmLen(types), nil)),
		(!(types == nil)),
		a0,
	)
	a2 := xaObjWasmSection(2, impBody, (impCnt > 0), a1)
	a3 := xaObjWasmSection(
		3,
		xaObjWasmEncFuncsec(funcs, xaObjWasmUleb(xaObjWasmLen(funcs), nil)),
		(!(funcs == nil)),
		a2,
	)
	a4 := xaObjWasmSection(
		4,
		func() any { if (table == nil) { return nil }; return xaObjWasmLimits(nth(0, table), nth(1, table), []any{112, 1}) }(),
		(!(table == nil)),
		a3,
	)
	a5 := xaObjWasmSection(
		5,
		func() any { if (memory == nil) { return nil }; return xaObjWasmLimits(nth(0, memory), nth(1, memory), []any{1}) }(),
		(!(memory == nil)),
		a4,
	)
	a5t := xaObjWasmSection(
		13,
		xaObjWasmEncTags(tags, xaObjWasmUleb(xaObjWasmLen(tags), nil)),
		(!(tags == nil)),
		a5,
	)
	a6 := xaObjWasmSection(
		6,
		xaObjWasmEncGlobals(globals, xaObjWasmUleb(xaObjWasmLen(globals), nil)),
		(!(globals == nil)),
		a5t,
	)
	a7 := xaObjWasmSection(
		7,
		xaObjWasmEncExports(exports, xaObjWasmUleb(xaObjWasmLen(exports), nil)),
		(!(exports == nil)),
		a6,
	)
	a8 := xaObjWasmSection(
		8,
		func() any { if (start == nil) { return nil }; return xaObjWasmUleb(start, nil) }(),
		(!(start == nil)),
		a7,
	)
	a9 := xaObjWasmSection(
		9,
		xaObjWasmEncElems(elems, xaObjWasmUleb(xaObjWasmLen(elems), nil)),
		(!(elems == nil)),
		a8,
	)
	a10 := xaObjWasmSection(
		10,
		xaObjWasmEncCode(funcs, xaObjWasmUleb(xaObjWasmLen(funcs), nil)),
		(!(funcs == nil)),
		a9,
	)
	a11 := xaObjWasmSection(
		11,
		xaObjWasmEncDatas(datas, xaObjWasmUleb(xaObjWasmLen(datas), nil)),
		(!(datas == nil)),
		a10,
	)
	__th_1 := func() any {
		if (names == nil) {
			return a11
		} else {
			sub := xaObjWasmEncFnames(names, 0, xaObjWasmUleb(xaObjWasmNamedCount(names, 0), nil))
			sub1 := xaObjWasmBs(reverse(sub), xaObjWasmUleb(xaObjWasmLen(sub), []any{1}))
			content := xaObjWasmName("name", nil)
			return xaObjWasmSection(0, xaObjWasmBs(reverse(sub1), content), true, a11)
		}
	}()
	__th_2 := xaObjWasmEncCustoms(customs, __th_1)
	return reverse(__th_2)
}

// Append custom sections (name, raw string payload).
func xaObjWasmEncCustoms(cs any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		c := alHead(cs)
		return xaObjWasmEncCustoms(
			alTail(cs),
			xaObjWasmSection(
				0,
				xaObjWasmStrBytes(nth(1, c), 0, alLen(nth(1, c)), xaObjWasmName(nth(0, c), nil)),
				true,
				acc,
			),
		)
	}
}

// Encode exception tag entries (attribute 0 = exception, function type index).
func xaObjWasmEncTags(ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xaObjWasmEncTags(alTail(ts), xaObjWasmUleb(alHead(ts), alCons(0, acc)))
	}
}

// Immediate shape of an opcode: 0 none, 1 one LEB, 2 two LEBs, 3 one raw byte, 4 and 8 raw bytes, 9 br_table,
// 10 the 0xFC prefix, 11 the 0xFD prefix, -1 unknown.
func xaObjWasmPpShape(op any) any {
	if ((op <= 1) || (op == 5) || (op == 11) || (op == 15) || (op == 25) || (op == 26) || (op == 27)) {
		return 0
	} else if (((op >= 2) && (op <= 4)) || (op == 6)) {
		return 1
	} else if (((op >= 7) && (op <= 9)) || (op == 12) || (op == 13) || (op == 16) || (op == 18)) {
		return 1
	} else if (op == 14) {
		return 9
	} else if ((op == 17) || (op == 19)) {
		return 2
	} else if ((op >= 32) && (op <= 38)) {
		return 1
	} else if ((op >= 40) && (op <= 62)) {
		return 2
	} else if ((op == 63) || (op == 64)) {
		return 3
	} else if ((op == 65) || (op == 66)) {
		return 1
	} else if (op == 67) {
		return 4
	} else if (op == 68) {
		return 8
	} else if ((op >= 69) && (op <= 196)) {
		return 0
	} else if (op == 208) {
		return 3
	} else if (op == 209) {
		return 0
	} else if (op == 210) {
		return 1
	} else if (op == 252) {
		return 10
	} else if (op == 253) {
		return 11
	} else {
		return -1
	}
}

// Read one unsigned LEB128 from a forward byte list, returning (value . rest).
func xaObjWasmPpUleb(xs any, v any, sh any) any {
	b := alHead(xs)
	if ((b & 128) == 0) {
		return alCons((v + (b * sh)), alTail(xs))
	} else {
		return xaObjWasmPpUleb(alTail(xs), (v + ((b & 127) * sh)), (sh * 128))
	}
}

// Copy one LEB128 (signed or unsigned) from xs onto the reversed accumulator, returning (rest . acc).
func xaObjWasmPpCopyLeb(xs any, acc any) any {
	if ((alHead(xs) & 128) == 0) {
		return alCons(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return xaObjWasmPpCopyLeb(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Copy n raw bytes from xs onto the reversed accumulator, returning (rest . acc).
func xaObjWasmPpCopyN(xs any, n any, acc any) any {
	if (n <= 0) {
		return alCons(xs, acc)
	} else {
		return xaObjWasmPpCopyN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Copy k LEB128 values from xs onto the reversed accumulator, returning (rest . acc).
func xaObjWasmPpCopyLebs(xs any, k any, acc any) any {
	if (k <= 0) {
		return alCons(xs, acc)
	} else {
		r := xaObjWasmPpCopyLeb(xs, acc)
		return xaObjWasmPpCopyLebs(alHead(r), alWrap((k - 1)), alTail(r))
	}
}

// Copy the immediates after the sub-opcode of a 0xFD SIMD128 instruction: a memarg (2 LEBs) for the loads and
// stores 0..11 and 92..93, a memarg plus a lane byte for the lane loads/stores 84..91, 16 raw bytes for `v128.const`
// (12) and `i8x16.shuffle` (13), a lane byte for `extract_lane`/`replace_lane` (21..34), and none for the rest.
func xaObjWasmPpCopySimd(sub any, xs any, acc any) any {
	if ((sub <= 11) || (sub == 92) || (sub == 93)) {
		return xaObjWasmPpCopyLebs(xs, 2, acc)
	} else if ((sub == 12) || (sub == 13)) {
		return xaObjWasmPpCopyN(xs, 16, acc)
	} else if ((sub >= 21) && (sub <= 34)) {
		return xaObjWasmPpCopyN(xs, 1, acc)
	} else if ((sub >= 84) && (sub <= 91)) {
		r := xaObjWasmPpCopyLebs(xs, 2, acc)
		return xaObjWasmPpCopyN(alHead(r), 1, alTail(r))
	} else if (sub <= 255) {
		return alCons(xs, acc)
	} else {
		panic(alCat("xa-obj-wasm: undecodable SIMD128 opcode ", alStr(sub)))
	}
}

// Copy the immediates of a 0xFC (bulk memory, saturating truncation) or 0xFD (SIMD128) instruction.
func xaObjWasmPpCopyPrefixed(op any, xs any, acc any) any {
	sv := xaObjWasmPpUleb(xs, 0, 1)
	sub := alHead(sv)
	r := xaObjWasmPpCopyLeb(xs, acc)
	if ((op == 252) && (sub <= 7)) {
		return r
	} else if ((op == 252) && (sub == 8)) {
		r2 := xaObjWasmPpCopyLeb(alHead(r), alTail(r))
		return xaObjWasmPpCopyN(alHead(r2), 1, alTail(r2))
	} else if ((op == 252) && (sub == 9)) {
		return xaObjWasmPpCopyLeb(alHead(r), alTail(r))
	} else if ((op == 252) && (sub == 10)) {
		return xaObjWasmPpCopyN(alHead(r), 2, alTail(r))
	} else if ((op == 252) && (sub == 11)) {
		return xaObjWasmPpCopyN(alHead(r), 1, alTail(r))
	} else if (op == 253) {
		return xaObjWasmPpCopySimd(sub, alHead(r), alTail(r))
	} else {
		panic(alCat("xa-obj-wasm: undecodable prefixed opcode ", alStr(op), " ", alStr(sub)))
	}
}

// Copy the immediates of opcode op (already consumed) from xs onto acc by its shape, returning (rest . acc).
func xaObjWasmPpCopyImm(op any, xs any, acc any) any {
	sh := xaObjWasmPpShape(op)
	if (sh == 0) {
		return alCons(xs, acc)
	} else if (sh == 1) {
		return xaObjWasmPpCopyLeb(xs, acc)
	} else if (sh == 2) {
		return xaObjWasmPpCopyLebs(xs, 2, acc)
	} else if (sh == 3) {
		return xaObjWasmPpCopyN(xs, 1, acc)
	} else if ((sh == 4) || (sh == 8)) {
		return xaObjWasmPpCopyN(xs, sh, acc)
	} else if (sh == 9) {
		return xaObjWasmPpCopyLebs(xs, alWrap((alHead(xaObjWasmPpUleb(xs, 0, 1)) + 2)), acc)
	} else if (sh >= 10) {
		return xaObjWasmPpCopyPrefixed(op, xs, acc)
	} else {
		panic(alCat("xa-obj-wasm: undecodable opcode ", alStr(op)))
	}
}

// Increment the integer count of key k in map m.
func xaObjWasmPpInc(m any, k any) any {
	c := alGet(m, k)
	return alPut(m, k, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }())
}

// True when body stream item `x` is a zero-width `(dbg src)` marker.
func xaObjWasmPpDbgP(x any) any {
	return (pairp(x) && alEq(alHead(x), alSym("dbg")))
}

// Strip leading `(dbg src)` markers from forward stream `xs` onto `acc`, returning `(rest . acc)`.
func xaObjWasmPpSkipDbg(xs any, acc any) any {
	if (pairp(xs) && alTruthy(xaObjWasmPpDbgP(alHead(xs)))) {
		return xaObjWasmPpSkipDbg(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return alCons(xs, acc)
	}
}

// Invert the top non-debug comparison opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
func xaObjWasmPpInvTop(acc any) any {
	return xaObjWasmPpInvTopLoop(acc, nil)
}

// Inner loop of `xa-obj-wasm-pp-inv-top` collecting skipped `(dbg src)` markers in `ds`.
func xaObjWasmPpInvTopLoop(acc any, ds any) any {
	if (pairp(acc) && alTruthy(xaObjWasmPpDbgP(alHead(acc)))) {
		return xaObjWasmPpInvTopLoop(alTail(acc), alCons(alHead(acc), ds))
	} else {
		return xaObjWasmPpRevcat(ds, alCons(xaObjWasmPpInvCmp(alHead(acc)), alTail(acc)))
	}
}

// Drop the top non-debug opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
func xaObjWasmPpDropTop(acc any) any {
	return xaObjWasmPpDropTopLoop(acc, nil)
}

// Inner loop of `xa-obj-wasm-pp-drop-top` collecting skipped `(dbg src)` markers in `ds`.
func xaObjWasmPpDropTopLoop(acc any, ds any) any {
	if (pairp(acc) && alTruthy(xaObjWasmPpDbgP(alHead(acc)))) {
		return xaObjWasmPpDropTopLoop(alTail(acc), alCons(alHead(acc), ds))
	} else {
		return xaObjWasmPpRevcat(ds, alTail(acc))
	}
}

// Scan local reads and writes, trap branches, and the last opcode before rewriting a forward body.
func xaObjWasmPpScan(xs any, gets any, writes any, ntbr any, last any) any {
	if (xs == nil) {
		return []any{gets, writes, ntbr, last}
	} else if pairp(alHead(xs)) {
		if alEq(alHead(alHead(xs)), alSym("tbr")) {
			return xaObjWasmPpScan(alTail(xs), gets, writes, alWrap((ntbr + 1)), -1)
		} else if alEq(alHead(alHead(xs)), alSym("dbg")) {
			return xaObjWasmPpScan(alTail(xs), gets, writes, ntbr, last)
		} else {
			panic(alCat("xa-obj-wasm: unexpected body placeholder ", alStr(alHead(xs))))
		}
	} else if ((alHead(xs) >= 32) && (alHead(xs) <= 34)) {
		r := xaObjWasmPpUleb(alTail(xs), 0, 1)
		if (alHead(xs) == 32) {
			return xaObjWasmPpScan(alTail(r), xaObjWasmPpInc(gets, alHead(r)), writes, ntbr, 32)
		} else {
			return xaObjWasmPpScan(alTail(r), gets, xaObjWasmPpInc(writes, alHead(r)), ntbr, alHead(xs))
		}
	} else {
		return xaObjWasmPpScan(
			alHead(xaObjWasmPpCopyImm(alHead(xs), alTail(xs), nil)),
			gets,
			writes,
			ntbr,
			alHead(xs),
		)
	}
}

// End of a straight-line region. Trap placeholders only side-exit; they cannot enter another region in this body.
func xaObjWasmPpCopyBarrierP(op any) any {
	return ((op == 0) || ((op >= 2) && (op <= 15)) || (op == 18) || (op == 19) || (op == 25))
}

// Recognize the second instruction of a local copy (skipping `(dbg src)` markers), keeping immediates out of the stream.
func xaObjWasmPpCopyDst(xs any) any {
	s := alHead(xaObjWasmPpSkipDbg(xs, nil))
	if (pairp(s) && (!pairp(alHead(s))) && (alHead(s) == 33)) {
		return xaObjWasmPpUleb(alTail(s), 0, 1)
	} else {
		return nil
	}
}

// Find single-read, single-write copies whose use is in the same region and sees the original source version.
// A write token changes even for a GC reload. This deliberately does not coalesce overlapping copy chains.
func xaObjWasmPpCopies(xs any, np any, gets any, writes any, versions any, pending any, copies any) any {
	if (xs == nil) {
		return copies
	} else if pairp(alHead(xs)) {
		return xaObjWasmPpCopies(alTail(xs), np, gets, writes, versions, pending, copies)
	} else if (alHead(xs) == 32) {
		r := xaObjWasmPpUleb(alTail(xs), 0, 1)
		v := alHead(r)
		p := alGet(pending, v)
		dst := func() any { if (p == nil) { return xaObjWasmPpCopyDst(alTail(r)) }; return nil }()
		if ((!(p == nil)) && alEq(alTail(p), alGet(versions, alHead(p)))) {
			return xaObjWasmPpCopies(alTail(r), np, gets, writes, versions, pending, alPut(copies, v, alHead(p)))
		} else if ((!(dst == nil)) &&
			(alHead(dst) >= np) &&
			(!(v == alHead(dst))) &&
			alEq(alGet(gets, alHead(dst)), 1) &&
			alEq(alGet(writes, alHead(dst)), 1)) {
			return xaObjWasmPpCopies(
				alTail(dst),
				np,
				gets,
				writes,
				xaObjWasmPpInc(versions, alHead(dst)),
				alPut(pending, alHead(dst), alCons(v, alGet(versions, v))),
				copies,
			)
		} else {
			return xaObjWasmPpCopies(alTail(r), np, gets, writes, versions, pending, copies)
		}
	} else if ((alHead(xs) == 33) || (alHead(xs) == 34)) {
		r := xaObjWasmPpUleb(alTail(xs), 0, 1)
		return xaObjWasmPpCopies(
			alTail(r),
			np,
			gets,
			writes,
			xaObjWasmPpInc(versions, alHead(r)),
			pending,
			copies,
		)
	} else {
		rest := alHead(xaObjWasmPpCopyImm(alHead(xs), alTail(xs), nil))
		if alTruthy(xaObjWasmPpCopyBarrierP(alHead(xs))) {
			return xaObjWasmPpCopies(rest, np, gets, writes, map[any]any{}, map[any]any{}, copies)
		} else {
			return xaObjWasmPpCopies(rest, np, gets, writes, versions, pending, copies)
		}
	}
}

// Emit a pending `local.set` (pend >= 0) onto the reversed accumulator.
func xaObjWasmPpFlush(pend any, acc any) any {
	if (pend < 0) {
		return acc
	} else {
		return xaObjWasmPpLop(33, pend, acc)
	}
}

// Push a local.get/set/tee (op 32/33/34) of local v as a (loc op v) placeholder, renumbered by xa-obj-wasm-pp-fix.
func xaObjWasmPpLop(op any, v any, acc any) any {
	return alCons([]any{alSym("loc"), op, v}, acc)
}

// Shift a branch label that leaves the body (label >= depth d) past the w wrapper blocks.
func xaObjWasmPpLbl(v any, d any, w any) any {
	if (v >= d) {
		return alWrap((v + w))
	} else {
		return v
	}
}

// Copy br_table's k remaining labels, shifted by xa-obj-wasm-pp-lbl, returning (rest . acc).
func xaObjWasmPpBrt(xs any, k any, d any, w any, acc any) any {
	if (k <= 0) {
		return alCons(xs, acc)
	} else {
		r := xaObjWasmPpUleb(xs, 0, 1)
		return xaObjWasmPpBrt(
			alTail(r),
			alWrap((k - 1)),
			d,
			w,
			xaObjWasmUleb(xaObjWasmPpLbl(alHead(r), d, w), acc),
		)
	}
}

// Inverse of an integer comparison opcode (i32 and i64 eq/ne/lt/gt/le/ge, signed and unsigned), or -1.
func xaObjWasmPpInvCmp(op any) any {
	if ((op == 70) || (op == 81)) {
		return alWrap((op + 1))
	} else if ((op == 71) || (op == 82)) {
		return alWrap((op - 1))
	} else if (((op >= 72) && (op <= 75)) || ((op >= 83) && (op <= 86))) {
		return xaObjWasmPpInvCmpLo(op)
	} else if (((op >= 76) && (op <= 79)) || ((op >= 87) && (op <= 90))) {
		return xaObjWasmPpInvCmpHi(op)
	} else {
		return -1
	}
}

// lt_s lt_u gt_s gt_u -> ge_s ge_u le_s le_u (i32 72..75 -> 78 79 76 77, i64 83..86 -> 89 90 87 88).
func xaObjWasmPpInvCmpLo(op any) any {
	k := func() any { if (op < 80) { return alWrap((op - 72)) }; return alWrap((op - 83)) }()
	base := func() any { if (op < 80) { return 76 }; return 87 }()
	return alWrap((base + func() any {
		if (k == 0) {
			return 2
		} else if (k == 1) {
			return 3
		} else if (k == 2) {
			return 0
		} else {
			return 1
		}
	}()))
}

// le_s le_u ge_s ge_u -> gt_s gt_u lt_s lt_u (i32 76..79 -> 74 75 72 73, i64 87..90 -> 85 86 83 84).
func xaObjWasmPpInvCmpHi(op any) any {
	k := func() any { if (op < 80) { return alWrap((op - 76)) }; return alWrap((op - 87)) }()
	base := func() any { if (op < 80) { return 72 }; return 83 }()
	return alWrap((base + func() any {
		if (k == 0) {
			return 2
		} else if (k == 1) {
			return 3
		} else if (k == 2) {
			return 0
		} else {
			return 1
		}
	}()))
}

// Swapped-operand equivalent of a commutative or flippable integer binary opcode (`op(b, a) == swap(op)(a, b)`), or -1.
func xaObjWasmPpSwapBinop(op any) any {
	if ((op == 70) ||
		(op == 71) ||
		(op == 81) ||
		(op == 82) ||
		(op == 106) ||
		(op == 108) ||
		(op == 113) ||
		(op == 114) ||
		(op == 115) ||
		(op == 124) ||
		(op == 126) ||
		(op == 131) ||
		(op == 132) ||
		(op == 133)) {
		return op
	} else if ((op == 72) ||
		(op == 73) ||
		(op == 76) ||
		(op == 77) ||
		(op == 83) ||
		(op == 84) ||
		(op == 87) ||
		(op == 88)) {
		return alWrap((op + 2))
	} else if ((op == 74) ||
		(op == 75) ||
		(op == 78) ||
		(op == 79) ||
		(op == 85) ||
		(op == 86) ||
		(op == 89) ||
		(op == 90)) {
		return alWrap((op - 2))
	} else {
		return -1
	}
}

// Collect the set of copy-source locals that have at least one copy alias in `copies`.
func xaObjWasmPpAliasedSrcs(ks any, copies any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaObjWasmPpAliasedSrcs(alTail(ks), copies, alPut(m, alGet(copies, alHead(ks)), true))
	}
}

// Parse one pure push instruction (`i32.const`, `i64.const`, `global.get`, or `local.get != pend`) for set-push-get fusion.
// Returns `(rest-after-push . emitted-rev-bytes)` or nil.
func xaObjWasmPpSimplePush(xs any, pend any, lp any) any {
	if ((xs == nil) || pairp(alHead(xs))) {
		return nil
	} else {
		op := alHead(xs)
		if ((op == 65) || (op == 66) || (op == 35)) {
			r := xaObjWasmPpCopyImm(op, alTail(xs), alCons(op, nil))
			return alCons(alHead(r), alTail(r))
		} else if (op == 32) {
			r := xaObjWasmPpUleb(alTail(xs), 0, 1)
			src := alGet(nth(1, lp), alHead(r))
			u := func() any { if (src == nil) { return alHead(r) }; return src }()
			if ((alHead(r) == pend) || (u == pend) || (!(xaObjWasmPpCopyDst(alTail(r)) == nil))) {
				return nil
			} else {
				return alCons(alTail(r), xaObjWasmPpLop(32, u, nil))
			}
		} else {
			return nil
		}
	}
}

// Match `pend` (unaliased 1-use `local.set pend`) followed by `simple-push; local.get pend; comm/flip-binop`.
// Rejects any `pend` with copy aliases (`nth 2 lp`) so eliding `local.set pend` can never break alias reads.
func xaObjWasmPpMatchSpg(xs any, pend any, lp any) any {
	if ((pend < 0) || (!(alEq(alGet(nth(0, lp), pend), 1))) || (!(alGet(nth(2, lp), pend) == nil))) {
		return nil
	} else {
		p := xaObjWasmPpSimplePush(xs, pend, lp)
		if (p == nil) {
			return nil
		} else {
			sk1 := xaObjWasmPpSkipDbg(alHead(p), nil)
			r1 := alHead(sk1)
			if (pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 32)) {
				g := xaObjWasmPpUleb(alTail(r1), 0, 1)
				sk2 := xaObjWasmPpSkipDbg(alTail(g), alTail(sk1))
				r2 := alHead(sk2)
				if ((alHead(g) == pend) && pairp(r2) && (!pairp(alHead(r2)))) {
					sw := xaObjWasmPpSwapBinop(alHead(r2))
					if (sw >= 0) {
						return []any{alTail(r2), sw, xaObjWasmPpRevcat(reverse(alTail(sk2)), alTail(p))}
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Rewrite a forward body into (body-rev . call-targets). `lp` holds `(gets copies aliased-srcs)`;
// `lc` is 0 (none), 1 (last op was an invertible comparison), or 2 (last op was i64.extend_i32_{s,u}).
func xaObjWasmPpRw(xs any, lp any, d any, w any, pend any, lc any, cs any, acc any) any {
	if (xs == nil) {
		return alCons(xaObjWasmPpFlush(pend, acc), cs)
	} else if pairp(alHead(xs)) {
		if alEq(alHead(alHead(xs)), alSym("dbg")) {
			return xaObjWasmPpRw(alTail(xs), lp, d, w, pend, lc, cs, alCons(alHead(xs), acc))
		} else {
			return xaObjWasmPpRw(
				alTail(xs),
				lp,
				d,
				w,
				-1,
				0,
				cs,
				xaObjWasmBrIf(alWrap((d + alWrap((w - 1)))), xaObjWasmPpFlush(pend, acc)),
			)
		}
	} else {
		spg := xaObjWasmPpMatchSpg(xs, pend, lp)
		if (!(spg == nil)) {
			sw := nth(1, spg)
			return xaObjWasmPpRw(
				nth(0, spg),
				lp,
				d,
				w,
				-1,
				func() any { if (xaObjWasmPpInvCmp(sw) >= 0) { return 1 }; return 0 }(),
				cs,
				alCons(sw, xaObjWasmPpRevcat(reverse(nth(2, spg)), acc)),
			)
		} else {
			op := alHead(xs)
			if (op == 32) {
				r := xaObjWasmPpUleb(alTail(xs), 0, 1)
				dst := xaObjWasmPpCopyDst(alTail(r))
				src := alGet(nth(1, lp), alHead(r))
				if ((!(dst == nil)) && alEq(alGet(nth(1, lp), alHead(dst)), alHead(r))) {
					return xaObjWasmPpRw(alTail(dst), lp, d, w, pend, lc, cs, alTail(xaObjWasmPpSkipDbg(alTail(r), acc)))
				} else {
					return xaObjWasmPpRwGet(
						alTail(r),
						func() any { if (src == nil) { return alHead(r) }; return src }(),
						lp,
						d,
						w,
						pend,
						lc,
						cs,
						acc,
					)
				}
			} else if ((op == 33) || (op == 34)) {
				return xaObjWasmPpRwSet(op, xaObjWasmPpUleb(alTail(xs), 0, 1), lp, d, w, pend, lc, cs, acc)
			} else if ((op == 69) && (lc == 1) && (pend < 0)) {
				return xaObjWasmPpRw(alTail(xs), lp, d, w, -1, 0, cs, xaObjWasmPpInvTop(acc))
			} else if ((op == 167) && (lc == 2) && (pend < 0)) {
				return xaObjWasmPpRw(alTail(xs), lp, d, w, -1, 0, cs, xaObjWasmPpDropTop(acc))
			} else {
				return xaObjWasmPpRwOp(op, alTail(xs), lp, d, w, cs, xaObjWasmPpFlush(pend, acc))
			}
		}
	}
}

// Elide write-only locals while preserving the producer and its stack effect.
func xaObjWasmPpRwSet(op any, r any, lp any, d any, w any, pend any, lc any, cs any, acc any) any {
	v := alHead(r)
	a := xaObjWasmPpFlush(pend, acc)
	if ((alGet(nth(0, lp), v) == nil) && (alGet(nth(2, lp), v) == nil)) {
		return xaObjWasmPpRw(
			alTail(r),
			lp,
			d,
			w,
			-1,
			0,
			cs,
			func() any { if (op == 33) { return xaObjWasmDrop(a) }; return a }(),
		)
	} else if (op == 33) {
		return xaObjWasmPpRw(
			alTail(r),
			lp,
			d,
			w,
			v,
			func() any { if (pend < 0) { return lc }; return 0 }(),
			cs,
			a,
		)
	} else {
		return xaObjWasmPpRw(alTail(r), lp, d, w, -1, 0, cs, xaObjWasmPpLop(34, v, a))
	}
}

// Fuse adjacent set/get of the same local, or elide both when no other read (direct or alias) can observe the store.
func xaObjWasmPpRwGet(xs any, v any, lp any, d any, w any, pend any, lc any, cs any, acc any) any {
	if (!(v == pend)) {
		return xaObjWasmPpRw(xs, lp, d, w, -1, 0, cs, xaObjWasmPpLop(32, v, xaObjWasmPpFlush(pend, acc)))
	} else if (alEq(alGet(nth(0, lp), v), 1) && (alGet(nth(2, lp), v) == nil)) {
		return xaObjWasmPpRw(xs, lp, d, w, -1, lc, cs, acc)
	} else {
		return xaObjWasmPpRw(xs, lp, d, w, -1, 0, cs, xaObjWasmPpLop(34, v, acc))
	}
}

// Rewrite one non-local instruction op (immediates in xs) for xa-obj-wasm-pp-rw.
func xaObjWasmPpRwOp(op any, xs any, lp any, d any, w any, cs any, acc any) any {
	if ((op == 12) || (op == 13)) {
		r := xaObjWasmPpUleb(xs, 0, 1)
		return xaObjWasmPpRw(
			alTail(r),
			lp,
			d,
			w,
			-1,
			0,
			cs,
			xaObjWasmUleb(xaObjWasmPpLbl(alHead(r), d, w), alCons(op, acc)),
		)
	} else if (op == 14) {
		r := xaObjWasmPpUleb(xs, 0, 1)
		b := xaObjWasmPpBrt(
			alTail(r),
			alWrap((alHead(r) + 1)),
			d,
			w,
			xaObjWasmUleb(alHead(r), alCons(op, acc)),
		)
		return xaObjWasmPpRw(alHead(b), lp, d, w, -1, 0, cs, alTail(b))
	} else if ((op == 16) || (op == 18) || (op == 210)) {
		r := xaObjWasmPpUleb(xs, 0, 1)
		return xaObjWasmPpRw(
			alTail(r),
			lp,
			d,
			w,
			-1,
			0,
			alCons(alHead(r), cs),
			alCons([]any{alSym("call"), op, alHead(r)}, acc),
		)
	} else {
		r := xaObjWasmPpCopyImm(op, xs, alCons(op, acc))
		d2 := func() any {
			if (((op >= 2) && (op <= 4)) || (op == 6)) {
				return alWrap((d + 1))
			} else if (op == 11) {
				return alWrap((d - 1))
			} else {
				return d
			}
		}()
		lc2 := func() any {
			if (xaObjWasmPpInvCmp(op) >= 0) {
				return 1
			} else if ((op == 172) || (op == 173)) {
				return 2
			} else {
				return 0
			}
		}()
		return xaObjWasmPpRw(alHead(r), lp, d2, w, -1, lc2, cs, alTail(r))
	}
}

// Opcodes after which the operand stack is polymorphic (unreachable, br, br_table, return, the tail calls, throw).
func xaObjWasmPpNoreturnP(op any) any {
	return ((op == 0) ||
		(op == 8) ||
		(op == 9) ||
		(op == 12) ||
		(op == 14) ||
		(op == 15) ||
		(op == 18) ||
		(op == 19))
}

// Post-process one forward body of a function with np parameters, declared locals (valtypes of indices np, np+1,
// ...), result valtypes rv and trap function index trap-fn. Returns (list body-rev call-targets locals local-remap):
// unused locals are dropped and the most used ones take the indices below 128 (one-byte LEB). A body that ends
// reachable gets an inner result block plus `return` inside the trap block.
func xaObjWasmPpBody(body any, np any, locals any, rv any, trapFn any) any {
	r := xaObjWasmPpBodyRw(body, np, locals, rv, trapFn)
	lr := xaObjWasmPpRelocal(alHead(r), np, locals)
	return []any{alHead(r), alTail(r), alHead(lr), alTail(lr)}
}

// Rewrite pass plus trap block wrapper of xa-obj-wasm-pp-body, returning (body-rev . call-targets).
func xaObjWasmPpBodyRw(body any, np any, locals any, rv any, trapFn any) any {
	sc := xaObjWasmPpScan(body, map[any]any{}, map[any]any{}, 0, -1)
	copies := func() any { if (locals == nil) { return map[any]any{} }; return xaObjWasmPpCopies(body, np, nth(0, sc), nth(1, sc), map[any]any{}, map[any]any{}, map[any]any{}) }()
	ntbr := nth(2, sc)
	w := func() any {
		if (ntbr == 0) {
			return 0
		} else if alTruthy(xaObjWasmPpNoreturnP(nth(3, sc))) {
			return 1
		} else {
			return 2
		}
	}()
	mvChk := func() any { if ((w == 2) && (!(rv == nil)) && (!(alTail(rv) == nil))) { return func() any { panic("wasm-pp: multi-value return unsupported in trap wrapper") }() }; return true }()
	pre := func() any {
		if (w == 0) {
			return nil
		} else if (w == 1) {
			return xaObjWasmBlock(64, nil)
		} else {
			return xaObjWasmBlock(
				func() any { if (rv == nil) { return 64 }; return alHead(rv) }(),
				xaObjWasmBlock(64, nil),
			)
		}
	}()
	aliased := xaObjWasmPpAliasedSrcs(mapKeys(copies), copies, map[any]any{})
	r := xaObjWasmPpRw(body, []any{nth(0, sc), copies, aliased}, 0, w, -1, 0, nil, pre)
	if (w == 0) {
		return r
	} else {
		tail := func() any { if (w == 2) { return xaObjWasmEnd(xaObjWasmReturn(xaObjWasmEnd(alHead(r)))) }; return xaObjWasmEnd(alHead(r)) }()
		return alCons(xaObjWasmUnreachable(alCons([]any{alSym("call"), 16, trapFn}, tail)), alCons(trapFn, alTail(r)))
	}
}

// Use counts of the (loc op v) placeholders of a reversed body.
func xaObjWasmPpLcount(rev any, m any) any {
	if (rev == nil) {
		return m
	} else if (pairp(alHead(rev)) && alEq(alHead(alHead(rev)), alSym("loc"))) {
		return xaObjWasmPpLcount(alTail(rev), xaObjWasmPpInc(m, nth(2, alHead(rev))))
	} else {
		return xaObjWasmPpLcount(alTail(rev), m)
	}
}

// Sort entries (negated-count index valtype) of the used declared locals from index i.
func xaObjWasmPpLents(ls any, i any, cnt any, acc any) any {
	if (ls == nil) {
		return reverse(acc)
	} else {
		c := alGet(cnt, i)
		return xaObjWasmPpLents(
			alTail(ls),
			alWrap((i + 1)),
			cnt,
			func() any { if (c == nil) { return acc }; return alCons([]any{alWrap((0 - c)), i, alHead(ls)}, acc) }(),
		)
	}
}

// Re-key entries (k index valtype) by valtype for grouping same-typed locals into one declaration run.
func xaObjWasmPpBytype(es any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaObjWasmPpBytype(alTail(es), alCons(alCons(nth(2, alHead(es)), alHead(es)), acc))
	}
}

// Split a list after its first n elements: (prefix . rest).
func xaObjWasmPpSplit(xs any, n any, acc any) any {
	if ((xs == nil) || (n <= 0)) {
		return alCons(reverse(acc), xs)
	} else {
		return xaObjWasmPpSplit(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Assign indices from next to (type . (k index valtype)) entries: (locals-rev . remap).
func xaObjWasmPpLassign(es any, next any, lacc any, m any) any {
	if (es == nil) {
		return alCons(lacc, m)
	} else {
		e := alTail(alHead(es))
		return xaObjWasmPpLassign(
			alTail(es),
			alWrap((next + 1)),
			alCons(nth(2, e), lacc),
			alPut(m, nth(1, e), next),
		)
	}
}

// New local declarations and old -> new local index map: used locals only, the (128 - np) most used first (each
// group sorted by valtype so declarations stay a few runs), parameters unchanged.
func xaObjWasmPpRelocal(rev any, np any, locals any) any {
	es := xaAirRaSortCar(xaObjWasmPpLents(locals, np, xaObjWasmPpLcount(rev, map[any]any{}), nil))
	sp := xaObjWasmPpSplit(es, alWrap((128 - np)), nil)
	hot := xaAirRaSortCar(xaObjWasmPpBytype(alHead(sp), nil))
	cold := xaAirRaSortCar(xaObjWasmPpBytype(alTail(sp), nil))
	a1 := xaObjWasmPpLassign(hot, np, nil, map[any]any{})
	a2 := xaObjWasmPpLassign(cold, alWrap((np + xaObjWasmLen(hot))), alHead(a1), alTail(a1))
	return alCons(reverse(alHead(a2)), alTail(a2))
}

// Turn a post-processed reversed body into forward bytes, renumbering (call op idx) placeholders through remap and
// (loc op idx) placeholders through the local map lmap (indices it does not hold, the parameters, stay).
func xaObjWasmPpFix(rev any, remap any, lmap any, out any) any {
	if (rev == nil) {
		return out
	} else if pairp(alHead(rev)) {
		x := alHead(rev)
		if alEq(alHead(x), alSym("dbg")) {
			return xaObjWasmPpFix(alTail(rev), remap, lmap, out)
		} else {
			v := nth(2, x)
			n := func() any {
				if alEq(alHead(x), alSym("loc")) {
					l := alGet(lmap, v)
					if (l == nil) {
						return v
					} else {
						return l
					}
				} else {
					return alGet(remap, v)
				}
			}()
			return xaObjWasmPpFix(
				alTail(rev),
				remap,
				lmap,
				alCons(nth(1, x), xaObjWasmPpRevcat(xaObjWasmUleb(n, nil), out)),
			)
		}
	} else {
		return xaObjWasmPpFix(alTail(rev), remap, lmap, alCons(alHead(rev), out))
	}
}

// Convert `(tail-len . src)` markers recorded from end-of-body into exact forward `(rel-off . src)` offsets.
func xaObjWasmPpDbgOffs(ds any, total any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		return xaObjWasmPpDbgOffs(
			alTail(ds),
			total,
			alCons(alCons(alWrap((total - alHead(alHead(ds)))), alTail(alHead(ds))), acc),
		)
	}
}

// Like `xa-obj-wasm-pp-fix`, returning `(list forward-bytes exact-dbg-rows (cons total-bytes local-uses-map))`
// with zero `(dbg src)` markers left in bytes and exact `(op tlen-start tlen-end)` access spans per final local.
func xaObjWasmPpFixDbg(rev any, remap any, lmap any, out any, tlen any, ds any, luse any) any {
	if (rev == nil) {
		return []any{out, xaObjWasmPpDbgOffs(ds, tlen, nil), alCons(tlen, luse)}
	} else if pairp(alHead(rev)) {
		x := alHead(rev)
		if alEq(alHead(x), alSym("dbg")) {
			return xaObjWasmPpFixDbg(
				alTail(rev),
				remap,
				lmap,
				out,
				tlen,
				alCons(alCons(tlen, nth(1, x)), ds),
				luse,
			)
		} else {
			isLoc := alEq(alHead(x), alSym("loc"))
			v := nth(2, x)
			n := func() any {
				if alTruthy(isLoc) {
					l := alGet(lmap, v)
					if (l == nil) {
						return v
					} else {
						return l
					}
				} else {
					return alGet(remap, v)
				}
			}()
			ub := xaObjWasmUleb(n, nil)
			tlen1 := alWrap((tlen + alWrap((1 + xaObjWasmLen(ub)))))
			luse1 := func() any { if alTruthy(isLoc) { return alPut(luse, n, alCons([]any{nth(1, x), tlen1, tlen}, alGet(luse, n))) }; return luse }()
			return xaObjWasmPpFixDbg(
				alTail(rev),
				remap,
				lmap,
				alCons(nth(1, x), xaObjWasmPpRevcat(ub, out)),
				tlen1,
				ds,
				luse1,
			)
		}
	} else {
		return xaObjWasmPpFixDbg(
			alTail(rev),
			remap,
			lmap,
			alCons(alHead(rev), out),
			alWrap((tlen + 1)),
			ds,
			luse,
		)
	}
}

// Prepend the reverse of xs onto acc.
func xaObjWasmPpRevcat(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaObjWasmPpRevcat(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Map function index -> call targets of post-processed funcs (typeidx locals body-rev targets) starting at nimp.
func xaObjWasmPpCallmap(fs any, i any, m any) any {
	if (fs == nil) {
		return m
	} else {
		return xaObjWasmPpCallmap(alTail(fs), alWrap((i + 1)), alPut(m, i, nth(3, alHead(fs))))
	}
}

// Mark every function index reachable from the worklist through the call map.
func xaObjWasmPpReach(work any, cm any, seen any) any {
	if (work == nil) {
		return seen
	} else if (!(alGet(seen, alHead(work)) == nil)) {
		return xaObjWasmPpReach(alTail(work), cm, seen)
	} else {
		return xaObjWasmPpReach(
			xaAppendFast(alGet(cm, alHead(work)), alTail(work)),
			cm,
			alPut(seen, alHead(work), true),
		)
	}
}

// Identity index map for the nimp imported functions.
func xaObjWasmPpImpMap(i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaObjWasmPpImpMap(alWrap((i + 1)), n, alPut(m, i, i))
	}
}

// Assign consecutive new indices (from next) to the reachable functions, returning the old -> new map.
func xaObjWasmPpRenum(fs any, i any, next any, seen any, m any) any {
	if (fs == nil) {
		return m
	} else if (alGet(seen, i) == nil) {
		return xaObjWasmPpRenum(alTail(fs), alWrap((i + 1)), next, seen, m)
	} else {
		return xaObjWasmPpRenum(alTail(fs), alWrap((i + 1)), alWrap((next + 1)), seen, alPut(m, i, next))
	}
}

// Final encoder funcs (typeidx locals body) of the reachable functions (typeidx locals body-rev targets local-map),
// in index order.
func xaObjWasmPpKeep(fs any, i any, seen any, remap any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (alGet(seen, i) == nil) {
		return xaObjWasmPpKeep(alTail(fs), alWrap((i + 1)), seen, remap, acc)
	} else {
		f := alHead(fs)
		return xaObjWasmPpKeep(
			alTail(fs),
			alWrap((i + 1)),
			seen,
			remap,
			alCons([]any{nth(0, f), nth(1, f), xaObjWasmPpFix(nth(2, f), remap, nth(4, f), nil)}, acc),
		)
	}
}

// Accumulate call-site counts of targets `ts` into `m`.
func xaObjWasmPpAddCalls(ts any, m any) any {
	if (ts == nil) {
		return m
	} else {
		return xaObjWasmPpAddCalls(alTail(ts), xaObjWasmPpInc(m, alHead(ts)))
	}
}

// Count total call occurrences to every function across all reachable bodies in `fs`.
func xaObjWasmPpCallCounts(fs any, i any, seen any, m any) any {
	if (fs == nil) {
		return m
	} else if (alGet(seen, i) == nil) {
		return xaObjWasmPpCallCounts(alTail(fs), alWrap((i + 1)), seen, m)
	} else {
		return xaObjWasmPpCallCounts(
			alTail(fs),
			alWrap((i + 1)),
			seen,
			xaObjWasmPpAddCalls(nth(3, alHead(fs)), m),
		)
	}
}

// Collect `(neg-call-count . (old-idx . fn-rec))` pairs for reachable functions so hot callees get 1-byte indices.
func xaObjWasmPpHotEnts(fs any, i any, seen any, cnts any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (alGet(seen, i) == nil) {
		return xaObjWasmPpHotEnts(alTail(fs), alWrap((i + 1)), seen, cnts, acc)
	} else {
		c := func() any {
			v := alGet(cnts, i)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		return xaObjWasmPpHotEnts(
			alTail(fs),
			alWrap((i + 1)),
			seen,
			cnts,
			alCons(alCons(alWrap((0 - c)), alCons(i, alHead(fs))), acc),
		)
	}
}

// Assign consecutive new indices from `next` to sorted `(neg-cnt . (old-idx . fn-rec))` entries.
func xaObjWasmPpHotRenum(es any, next any, m any) any {
	if (es == nil) {
		return m
	} else {
		return xaObjWasmPpHotRenum(alTail(es), alWrap((next + 1)), alPut(m, alHead(alTail(alHead(es))), next))
	}
}

// Materialize sorted surviving functions in their final index order, renumbering calls and locals.
func xaObjWasmPpHotKeep(es any, remap any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		f := alTail(alTail(alHead(es)))
		return xaObjWasmPpHotKeep(
			alTail(es),
			remap,
			alCons([]any{nth(0, f), nth(1, f), xaObjWasmPpFix(nth(2, f), remap, nth(4, f), nil)}, acc),
		)
	}
}

// Compare two `(neg-cnt . (old-idx . fn-rec))` entries deterministically by `(neg-cnt, old-idx)` ascending.
func xaObjWasmPpHotLt(a any, b any) any {
	return ((alHead(a) < alHead(b)) ||
		((alHead(a) == alHead(b)) && (alHead(alTail(a)) < alHead(alTail(b)))))
}

// Merge two sorted hot-entry lists preserving `(neg-cnt, old-idx)` order.
func xaObjWasmPpHotMerge(a any, b any, acc any) any {
	if (a == nil) {
		return xaObjWasmPpRevcat(b, acc)
	} else if (b == nil) {
		return xaObjWasmPpRevcat(a, acc)
	} else if alTruthy(xaObjWasmPpHotLt(alHead(a), alHead(b))) {
		return xaObjWasmPpHotMerge(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaObjWasmPpHotMerge(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Wrap each entry as a 1-element sorted run for tail-recursive bottom-up merge sort.
func xaObjWasmPpHotRuns(es any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		return xaObjWasmPpHotRuns(alTail(es), alCons([]any{alHead(es)}, acc))
	}
}

// Merge adjacent sorted run pairs in one tail-recursive pass.
func xaObjWasmPpHotPass(runs any, acc any) any {
	if (runs == nil) {
		return acc
	} else if (alTail(runs) == nil) {
		return alCons(alHead(runs), acc)
	} else {
		return xaObjWasmPpHotPass(
			alTail(alTail(runs)),
			alCons(reverse(xaObjWasmPpHotMerge(alHead(runs), alHead(alTail(runs)), nil)), acc),
		)
	}
}

// Repeatedly merge sorted runs until one sorted list remains (100% tail-recursive, Stage-0 safe).
func xaObjWasmPpHotFold(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaObjWasmPpHotFold(xaObjWasmPpHotPass(runs, nil))
	}
}

// Deterministic tail-recursive merge sort of `(neg-cnt . (old-idx . fn-rec))` by `(neg-cnt, old-idx)` ascending.
func xaObjWasmPpSortHot(es any) any {
	return xaObjWasmPpHotFold(xaObjWasmPpHotRuns(es, nil))
}

// Drop every defined function that the roots (exported, table and start function indices) cannot reach. Returns
// (funcs . remap): encoder funcs plus the old -> new function index map (imports keep their indices). When more
// than 128 functions survive, sort by `(neg-call-count, old-index)` so hot callees take 1-byte LEB indices.
func xaObjWasmPpShake(fs any, nimp any, roots any) any {
	seen := xaObjWasmPpReach(roots, xaObjWasmPpCallmap(fs, nimp, map[any]any{}), map[any]any{})
	impM := xaObjWasmPpImpMap(0, nimp, map[any]any{})
	if (alWrap((nimp + alLen(seen))) <= 128) {
		remap := xaObjWasmPpRenum(fs, nimp, nimp, seen, impM)
		return alCons(xaObjWasmPpKeep(fs, nimp, seen, remap, nil), remap)
	} else {
		cnts := xaObjWasmPpCallCounts(fs, nimp, seen, map[any]any{})
		sorted := xaObjWasmPpSortHot(xaObjWasmPpHotEnts(fs, nimp, seen, cnts, nil))
		remap := xaObjWasmPpHotRenum(sorted, nimp, impM)
		return alCons(xaObjWasmPpHotKeep(sorted, remap, nil), remap)
	}
}

// Like `xa-obj-wasm-pp-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
func xaObjWasmPpKeepDbg(fs any, i any, seen any, remap any, acc any, dacc any, lacc any) any {
	if (fs == nil) {
		return []any{reverse(acc), reverse(dacc), reverse(lacc)}
	} else if (alGet(seen, i) == nil) {
		return xaObjWasmPpKeepDbg(alTail(fs), alWrap((i + 1)), seen, remap, acc, dacc, lacc)
	} else {
		f := alHead(fs)
		fxr := xaObjWasmPpFixDbg(nth(2, f), remap, nth(4, f), nil, 0, nil, map[any]any{})
		return xaObjWasmPpKeepDbg(
			alTail(fs),
			alWrap((i + 1)),
			seen,
			remap,
			alCons([]any{nth(0, f), nth(1, f), nth(0, fxr)}, acc),
			alCons(nth(1, fxr), dacc),
			alCons(alCons(nth(4, f), nth(2, fxr)), lacc),
		)
	}
}

// Like `xa-obj-wasm-pp-hot-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
func xaObjWasmPpHotKeepDbg(es any, remap any, acc any, dacc any, lacc any) any {
	if (es == nil) {
		return []any{reverse(acc), reverse(dacc), reverse(lacc)}
	} else {
		f := alTail(alTail(alHead(es)))
		fxr := xaObjWasmPpFixDbg(nth(2, f), remap, nth(4, f), nil, 0, nil, map[any]any{})
		return xaObjWasmPpHotKeepDbg(
			alTail(es),
			remap,
			alCons([]any{nth(0, f), nth(1, f), nth(0, fxr)}, acc),
			alCons(nth(1, fxr), dacc),
			alCons(alCons(nth(4, f), nth(2, fxr)), lacc),
		)
	}
}

// Like `xa-obj-wasm-pp-shake`, returning `(list funcs remap exact-dbg-rows lmaps)` with exact post-shake byte offsets.
func xaObjWasmPpShakeDbg(fs any, nimp any, roots any) any {
	seen := xaObjWasmPpReach(roots, xaObjWasmPpCallmap(fs, nimp, map[any]any{}), map[any]any{})
	impM := xaObjWasmPpImpMap(0, nimp, map[any]any{})
	if (alWrap((nimp + alLen(seen))) <= 128) {
		remap := xaObjWasmPpRenum(fs, nimp, nimp, seen, impM)
		kr := xaObjWasmPpKeepDbg(fs, nimp, seen, remap, nil, nil, nil)
		return []any{nth(0, kr), remap, nth(1, kr), nth(2, kr)}
	} else {
		cnts := xaObjWasmPpCallCounts(fs, nimp, seen, map[any]any{})
		sorted := xaObjWasmPpSortHot(xaObjWasmPpHotEnts(fs, nimp, seen, cnts, nil))
		remap := xaObjWasmPpHotRenum(sorted, nimp, impM)
		kr := xaObjWasmPpHotKeepDbg(sorted, remap, nil, nil, nil)
		return []any{nth(0, kr), remap, nth(1, kr), nth(2, kr)}
	}
}

// Record per-user-function Wasm local map, local types, param types, `dbg-locals`, and `ipa-owner` on `mc` under `-g`.
func xaObjWasmRecDbgVmap(mc any, rtP any, nm any, fn any, fx_2 any, pv any) any {
	if (alTruthy(rtP) || (xaBeWasmO(mc, "dbg") == nil)) {
		return mc
	} else {
		vm0 := alGet(mc, "dbg-vmaps")
		attrs := xaAirFnAttrs(fn)
		dl := xaAirVGetAttr(attrs, "dbg-locals")
		ioa := xaAirVGetAttr(attrs, "ipa-owner")
		__th_1 := func() any { if (pairp(ioa) && stringp(alTail(ioa))) { return alTail(ioa) }; return nil }()
		__th_2 := []any{
			alGet(fx_2, "loc"),
			alGet(fx_2, "lvt"),
			pv,
			func() any { if pairp(dl) { return alTail(dl) }; return nil }(),
			__th_1,
		}
		__th_3 := alPut(func() any { if mapp(vm0) { return vm0 }; return map[any]any{} }(), alStr(nm), __th_2)
		return alPut(mc, "dbg-vmaps", __th_3)
	}
}

// Map final user function index -> t for original user range `[i, end)` through `remap`.
// local
func xaObjWasmDwUserSet(i any, end any, remap any, m any) any {
	if (i >= end) {
		return m
	} else {
		ni := alGet(remap, i)
		return xaObjWasmDwUserSet(
			alWrap((i + 1)),
			end,
			remap,
			func() any { if (ni == nil) { return m }; return alPut(m, ni, true) }(),
		)
	}
}

// Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`.
// local
func xaObjWasmDwFl(nm any, lmap any) any {
	k := xaDwLineKey(nm)
	h := alGet(lmap, nm)
	if (h == nil) {
		return alGet(lmap, k)
	} else {
		return h
	}
}

// Build DWARF subprogram records `(list name file line low sz stmts lmap luse disp-name)` for resolved user functions.
// local
func xaObjWasmDwSubs(spans any, names any, drows any, lmaps any, userSet any, lmap any, dbgVmaps any, idx any, acc any) any {
	if (spans == nil) {
		return reverse(acc)
	} else {
		sp := alHead(spans)
		low := alHead(sp)
		sz := alTail(sp)
		nm := func() any { if pairp(names) { return alHead(names) }; return nil }()
		stmts := func() any { if pairp(drows) { return alHead(drows) }; return nil }()
		lmRec := func() any { if pairp(lmaps) { return alHead(lmaps) }; return nil }()
		lm := func() any { if pairp(lmRec) { return alHead(lmRec) }; return nil }()
		luse := func() any { if pairp(lmRec) { return alTail(lmRec) }; return nil }()
		vmr := func() any { if (stringp(nm) && mapp(dbgVmaps)) { return alGet(dbgVmaps, nm) }; return nil }()
		own := func() any { if (vecp(vmr) && (alLen(vmr) > 4) && stringp(alAt(vmr, 4))) { return alAt(vmr, 4) }; return nil }()
		dnm := func() any {
			if stringp(own) {
				return own
			} else if stringp(nm) {
				return xaDwStripTwin(nm)
			} else {
				return nm
			}
		}()
		fl := func() any { if ((!(alGet(userSet, idx) == nil)) && stringp(dnm) && (sz > 0)) { return xaObjWasmDwFl(dnm, lmap) }; return nil }()
		return xaObjWasmDwSubs(
			alTail(spans),
			func() any { if pairp(names) { return alTail(names) }; return nil }(),
			func() any { if pairp(drows) { return alTail(drows) }; return nil }(),
			func() any { if pairp(lmaps) { return alTail(lmaps) }; return nil }(),
			userSet,
			lmap,
			dbgVmaps,
			alWrap((idx + 1)),
			func() any { if (fl == nil) { return acc }; return alCons([]any{nm, alHead(fl), alTail(fl), low, sz, stmts, lm, luse, dnm}, acc) }(),
		)
	}
}

// Compute `(cons min-low max-end)` across subprogram records `subs`.
// local
func xaObjWasmDwBounds(subs any, lo any, hi any) any {
	if (subs == nil) {
		return alCons(lo, hi)
	} else {
		s := alHead(subs)
		a := nth(3, s)
		b := alWrap((a + nth(4, s)))
		return xaObjWasmDwBounds(
			alTail(subs),
			func() any { if (a < lo) { return a }; return lo }(),
			func() any { if (b > hi) { return b }; return hi }(),
		)
	}
}

// DWARF v4 `.debug_abbrev` for WebAssembly (`addr_size = 4`, params/locals via `DW_OP_WASM_location`, inlines, structs).
// local
func xaObjWasmDwAbbrev() any {
	return xaDwcBytes(
		reverse(
			[]any{
				1,
				17,
				1,
				37,
				14,
				19,
				5,
				3,
				14,
				27,
				14,
				16,
				23,
				17,
				1,
				18,
				6,
				0,
				0,
				2,
				46,
				0,
				3,
				14,
				58,
				6,
				59,
				6,
				17,
				1,
				18,
				6,
				0,
				0,
				3,
				46,
				1,
				3,
				14,
				58,
				6,
				59,
				6,
				17,
				1,
				18,
				6,
				0,
				0,
				4,
				36,
				0,
				3,
				14,
				62,
				11,
				11,
				11,
				0,
				0,
				5,
				5,
				0,
				3,
				14,
				73,
				19,
				2,
				24,
				0,
				0,
				6,
				52,
				0,
				3,
				14,
				58,
				15,
				59,
				15,
				73,
				19,
				2,
				24,
				0,
				0,
				7,
				46,
				0,
				3,
				14,
				58,
				15,
				59,
				15,
				32,
				11,
				0,
				0,
				8,
				29,
				0,
				49,
				19,
				17,
				1,
				18,
				6,
				88,
				15,
				89,
				15,
				0,
				0,
				9,
				29,
				1,
				49,
				19,
				17,
				1,
				18,
				6,
				88,
				15,
				89,
				15,
				0,
				0,
				10,
				19,
				1,
				3,
				14,
				11,
				15,
				0,
				0,
				11,
				13,
				0,
				3,
				14,
				73,
				19,
				56,
				15,
				0,
				0,
				12,
				15,
				0,
				11,
				11,
				73,
				19,
				0,
				0,
				13,
				11,
				1,
				17,
				1,
				18,
				6,
				0,
				0,
				0,
			},
		),
	)
}

// Encode `DW_OP_WASM_location 0x00 <uleb128 idx>, DW_OP_stack_value` as a `DW_FORM_exprloc` byte string.
// local
func xaObjWasmDwLocExpr(idx any) any {
	e := xaDwJoin([]any{xaDwU8(237), xaDwU8(0), xaDwUleb(idx), xaDwU8(159)})
	return alCat(xaDwUleb(alLen(e)), e)
}

// Emit one Wasm DWARF base type (abbrev 4) into `st`, returning `(bytes . st1)`.
// local
func xaObjWasmDwOneBt(name any, enc any, sz any, st any) any {
	sr := xaDwStrtabAdd(name, st)
	return alCons(xaDwJoin([]any{xaDwU8(4), xaDwU32(alHead(sr)), xaDwU8(enc), xaDwU8(sz)}), alTail(sr))
}

// Emit the four Wasm base types (`aln_value`, `i64`, `f64`, `b1`) from CU offset `off`: `#(bytes ty-map st1)`.
// local
func xaObjWasmDwBaseTypes(off any, st any) any {
	r0 := xaObjWasmDwOneBt("aln_value", 5, 8, st)
	o1 := alWrap((off + 7))
	r1 := xaObjWasmDwOneBt("i64", 5, 8, alTail(r0))
	o2 := alWrap((o1 + 7))
	r2 := xaObjWasmDwOneBt("f64", 4, 8, alTail(r1))
	o3 := alWrap((o2 + 7))
	r3 := xaObjWasmDwOneBt("b1", 2, 1, alTail(r2))
	tm := alPut(alPut(alPut(alPut(map[any]any{}, "val", off), "i64", o1), "f64", o2), "b1", o3)
	return []any{xaDwJoin([]any{alHead(r0), alHead(r1), alHead(r2), alHead(r3)}), tm, alTail(r3)}
}

// Emit Wasm `DW_TAG_member` DIEs (abbrev 11) for struct fields `fs`: `(bytes . st1)`.
// local
func xaObjWasmDwMembers(fs any, tyMap any, st any, parts any) any {
	if (fs == nil) {
		return alCons(xaDwJoin(reverse(parts)), st)
	} else {
		f := alHead(fs)
		sr := xaDwStrtabAdd(alAt(f, 0), st)
		t0 := alGet(tyMap, alAt(f, 1))
		ty := func() any { if numberp(t0) { return t0 }; return alGet(tyMap, "val") }()
		die := xaDwJoin([]any{xaDwU8(11), xaDwU32(alHead(sr)), xaDwU32(ty), xaDwUleb(alAt(f, 2))})
		return xaObjWasmDwMembers(alTail(fs), tyMap, alTail(sr), alCons(die, parts))
	}
}

// Emit Wasm `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs: `#(bytes ty-map1 st1)`.
// local
func xaObjWasmDwStructs(specs any, tyMap any, off any, st any, parts any) any {
	if (specs == nil) {
		return []any{xaDwJoin(reverse(parts)), tyMap, st}
	} else {
		sp := alHead(specs)
		sr := xaDwStrtabAdd(alAt(sp, 0), st)
		head := xaDwJoin([]any{xaDwU8(10), xaDwU32(alHead(sr)), xaDwUleb(alAt(sp, 2))})
		mr := xaObjWasmDwMembers(alAt(sp, 3), tyMap, alTail(sr), nil)
		sdie := xaDwJoin([]any{head, alHead(mr), xaDwU8(0)})
		slen := alLen(sdie)
		poff := alWrap((off + slen))
		pdie := xaDwJoin([]any{xaDwU8(12), xaDwU8(4), xaDwU32(off)})
		tlen := alWrap((slen + alLen(pdie)))
		return xaObjWasmDwStructs(
			alTail(specs),
			alPut(tyMap, alAt(sp, 1), poff),
			alWrap((off + tlen)),
			alTail(mr),
			alCons(pdie, alCons(sdie, parts)),
		)
	}
}

// Emit Wasm abstract `DW_TAG_subprogram` DIEs (abbrev 7) for inlined `callees`: `#(bytes abs-map st1)`.
// local
func xaObjWasmDwAbsSubs(callees any, lmap any, off any, st any, parts any, m any) any {
	if (callees == nil) {
		return []any{xaDwJoin(reverse(parts)), m, st}
	} else {
		nm := alHead(callees)
		fl := func() any { if mapp(lmap) { return xaDwGet2(lmap, nm, xaDwLineKey(nm)) }; return nil }()
		file := func() any { if pairp(fl) { return alHead(fl) }; return 1 }()
		line := func() any { if pairp(fl) { return alTail(fl) }; return 1 }()
		sr := xaDwStrtabAdd(nm, st)
		die := xaDwJoin([]any{xaDwU8(7), xaDwU32(alHead(sr)), xaDwUleb(file), xaDwUleb(line), xaDwU8(1)})
		return xaObjWasmDwAbsSubs(
			alTail(callees),
			lmap,
			alWrap((off + alLen(die))),
			alTail(sr),
			alCons(die, parts),
			alPut(m, nm, off),
		)
	}
}

// Build `#(abs-lo abs-hi chain)` segments for inline tree construction from one Wasm function's `(rel-off . src)` rows.
// local
func xaObjWasmDwInlSegs(stmts any, low any, sz any, acc any) any {
	if (stmts == nil) {
		return reverse(acc)
	} else {
		r := alHead(stmts)
		rest := alTail(stmts)
		ro := alHead(r)
		ch := xaDwsSrcChain(alTail(r))
		nxt := func() any { if (pairp(rest) && (alHead(alHead(rest)) < sz)) { return alHead(alHead(rest)) }; return sz }()
		return xaObjWasmDwInlSegs(
			rest,
			low,
			sz,
			func() any { if ((ro >= 0) && (ro < nxt)) { return alCons([]any{alWrap((low + ro)), alWrap((low + nxt)), ch}, acc) }; return acc }(),
		)
	}
}

// Build map `sub-low -> inline-tree-nodes` across all Wasm user subprograms `subs`.
// local
func xaObjWasmDwInlm(subs any, m any) any {
	if (subs == nil) {
		return m
	} else {
		s := alHead(subs)
		low := nth(3, s)
		segs := xaObjWasmDwInlSegs(nth(5, s), low, nth(4, s), nil)
		nodes := func() any { if (segs == nil) { return nil }; return xaDwsInlBuildLevel(segs, 0, nil) }()
		return xaObjWasmDwInlm(
			alTail(subs),
			func() any { if (nodes == nil) { return m }; return alPut(m, low, nodes) }(),
		)
	}
}

// Mutual helper for nested Wasm `DW_TAG_inlined_subroutine` DIEs (32-bit `low_pc` / `high_pc`).
// local
func xaObjWasmDwInlDiesKids(kids any, absMap any) any {
	return xaObjWasmDwInlDies(kids, absMap, nil)
}

// Encode Wasm `DW_TAG_inlined_subroutine` DIEs (abbrevs 8/9, 32-bit PCs) for inline tree `nodes`.
// local
func xaObjWasmDwInlDies(nodes any, absMap any, acc any) any {
	if (nodes == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		nd := alHead(nodes)
		aoff := alGet(absMap, alAt(nd, 0))
		kids := alAt(nd, 5)
		cf := func() any { if (alAt(nd, 1) > 0) { return alAt(nd, 1) }; return 1 }()
		cl := func() any { if (alAt(nd, 2) > 0) { return alAt(nd, 2) }; return 1 }()
		lo := alAt(nd, 3)
		hi := alAt(nd, 4)
		if ((!numberp(aoff)) || (lo >= hi)) {
			return xaObjWasmDwInlDies(alTail(nodes), absMap, acc)
		} else {
			return xaObjWasmDwInlDies(
				alTail(nodes),
				absMap,
				alCons(func() any {
					if (kids == nil) {
						return xaDwJoin(
							[]any{
								xaDwU8(8),
								xaDwU32(aoff),
								xaDwU32(lo),
								xaDwU32(alWrap((hi - lo))),
								xaDwUleb(cf),
								xaDwUleb(cl),
							},
						)
					} else {
						return xaDwJoin(
							[]any{
								xaDwU8(9),
								xaDwU32(aoff),
								xaDwU32(lo),
								xaDwU32(alWrap((hi - lo))),
								xaDwUleb(cf),
								xaDwUleb(cl),
								xaObjWasmDwInlDiesKids(kids, absMap),
								xaDwU8(0),
							},
						)
					}
				}(), acc),
			)
		}
	}
}

// Emit Wasm `DW_TAG_formal_parameter` DIEs (abbrev 5) for parameter names `pnames` at Wasm locals `k..`: `(bytes . st1)`.
// Wasm32 Alien values are 64-bit tagged `i64` words (or unboxed `f64`), so parameters stay typed `aln_value`/`f64`
// to match the Wasm local's exact width while compound `DW_TAG_structure_type` DIEs live in the CU.
// local
func xaObjWasmDwParamDies(pnames any, pv any, k any, tyMap any, st any, acc any) any {
	if ((pnames == nil) || (pv == nil)) {
		return alCons(xaDwJoin(reverse(acc)), st)
	} else {
		sr := xaDwStrtabAdd(alHead(pnames), st)
		tk := func() any { if (alHead(pv) == 124) { return "f64" }; return "val" }()
		t0 := alGet(tyMap, tk)
		ty := func() any { if numberp(t0) { return t0 }; return alGet(tyMap, "val") }()
		die := xaDwJoin([]any{xaDwU8(5), xaDwU32(alHead(sr)), xaDwU32(ty), xaObjWasmDwLocExpr(k)})
		return xaObjWasmDwParamDies(
			alTail(pnames),
			alTail(pv),
			alWrap((k + 1)),
			tyMap,
			alTail(sr),
			alCons(die, acc),
		)
	}
}

// Map AIR/Wasm local type `vty` and Wasm value type `lvt` to a DWARF type-map key.
// local
func xaObjWasmDwVty(vty any, lvt any) any {
	if (alEqual(vty, "f64") || alEqual(lvt, "f64")) {
		return "f64"
	} else if (alEqual(vty, "i64") || alEqual(lvt, "i64")) {
		return "i64"
	} else if (alEqual(vty, "b1") || alEqual(lvt, "b1")) {
		return "b1"
	} else {
		return "val"
	}
}

// Earliest statement relative offset `ro` in `stmts` matching `(f . l)` within `[0, sz)`, or nil.
// local
func xaObjWasmDwDeclRel(stmts any, f any, l any, sz any) any {
	if (stmts == nil) {
		return nil
	} else {
		r := alHead(stmts)
		ro := alHead(r)
		src := alTail(r)
		if ((ro >= 0) && (ro < sz) && (xaDwsSrcFile(src) == f) && (xaDwsSrcLine(src) == l)) {
			return ro
		} else {
			return xaObjWasmDwDeclRel(alTail(stmts), f, l, sz)
		}
	}
}

// Count defining `local.set` (33) / `local.tee` (34) records in `recs`.
// local
func xaObjWasmDwDefCount(recs any, cnt any) any {
	if (recs == nil) {
		return cnt
	} else {
		op := nth(0, alHead(recs))
		return xaObjWasmDwDefCount(
			alTail(recs),
			func() any { if ((op == 33) || (op == 34)) { return alWrap((cnt + 1)) }; return cnt }(),
		)
	}
}

// Extract `(list def-end last-end next-redef-start-or-nil)` for the first definition of a Wasm local at/after
// `min-rel` in ascending `(op tlen1 tlen)` records `recs`, stopping before any subsequent redefinition (slot reuse).
// local
func xaObjWasmDwLspanFrom(recs any, total any, minRel any, defEnd any, lastEnd any) any {
	if (recs == nil) {
		if numberp(defEnd) {
			return []any{defEnd, lastEnd, nil}
		} else {
			return nil
		}
	} else {
		r := alHead(recs)
		op := nth(0, r)
		ost := alWrap((total - nth(1, r)))
		oend := alWrap((total - nth(2, r)))
		isDef := ((op == 33) || (op == 34))
		if (defEnd == nil) {
			if (alTruthy(isDef) && (ost >= minRel)) {
				return xaObjWasmDwLspanFrom(alTail(recs), total, minRel, oend, oend)
			} else {
				return xaObjWasmDwLspanFrom(alTail(recs), total, minRel, nil, nil)
			}
		} else if alTruthy(isDef) {
			return []any{defEnd, lastEnd, ost}
		} else {
			return xaObjWasmDwLspanFrom(alTail(recs), total, minRel, defEnd, oend)
		}
	}
}

// Earliest statement offset `ro` in `stmts` at/after `bound` (strictly after when `strict`) within `sz`, else `sz`.
// local
func xaObjWasmDwNextStmt(stmts any, bound any, strict any, sz any) any {
	if (stmts == nil) {
		return sz
	} else {
		ro := alHead(alHead(stmts))
		if ((ro <= sz) &&
			alTruthy(func() any { if alTruthy(strict) { return (ro > bound) }; return (ro >= bound) }())) {
			return ro
		} else {
			return xaObjWasmDwNextStmt(alTail(stmts), bound, strict, sz)
		}
	}
}

// Clamp upper relative bound `hi` before any instruction in `recs` starting at/after `bound`.
// local
func xaObjWasmDwClampRecs(recs any, total any, bound any, strict any, hi any) any {
	if (recs == nil) {
		return hi
	} else {
		ost := alWrap((total - nth(1, alHead(recs))))
		if ((ost < hi) &&
			alTruthy(func() any { if alTruthy(strict) { return (ost > bound) }; return (ost >= bound) }())) {
			return xaObjWasmDwClampRecs(alTail(recs), total, bound, strict, ost)
		} else {
			return xaObjWasmDwClampRecs(alTail(recs), total, bound, strict, hi)
		}
	}
}

// Clamp `hi` before any post-inner access to another local (outer or sibling) sharing the same source name.
// local
func xaObjWasmDwClampOthers(fins any, fin any, luseM any, total any, bound any, strict any, hi any) any {
	if (fins == nil) {
		return hi
	} else {
		ofin := alHead(fins)
		hi1 := func() any { if (ofin == fin) { return hi }; return xaObjWasmDwClampRecs(alGet(luseM, ofin), total, bound, strict, hi) }()
		return xaObjWasmDwClampOthers(alTail(fins), fin, luseM, total, bound, strict, hi1)
	}
}

// Compute exact non-overlapping `[lo-rel, hi-rel)` lexical-block span for shadowed local `fin` declared at `(f . l)`,
// handling Wasm local-slot reuse across siblings and failing closed (nil) when unanchorable.
// local
func xaObjWasmDwShadowSpan(fin any, f any, l any, sameFins any, luse any, stmts any, sz any) any {
	if ((!pairp(luse)) || (!mapp(alTail(luse)))) {
		return nil
	} else {
		total := alHead(luse)
		luseM := alTail(luse)
		recs := alGet(luseM, fin)
		drel := xaObjWasmDwDeclRel(stmts, f, l, sz)
		minRel := func() any {
			if numberp(drel) {
				return drel
			} else if (xaObjWasmDwDefCount(recs, 0) == 1) {
				return 0
			} else {
				return -1
			}
		}()
		if (minRel < 0) {
			return nil
		} else {
			sp := xaObjWasmDwLspanFrom(recs, total, minRel, nil, nil)
			if (sp == nil) {
				return nil
			} else {
				defEnd := nth(0, sp)
				lastEnd := nth(1, sp)
				redef := nth(2, sp)
				strict := (lastEnd == defEnd)
				hi0 := xaObjWasmDwNextStmt(stmts, lastEnd, strict, sz)
				hi1 := func() any { if (numberp(redef) && (redef < hi0)) { return redef }; return hi0 }()
				hi := xaObjWasmDwClampOthers(sameFins, fin, luseM, total, lastEnd, strict, hi1)
				if ((defEnd >= 0) && (hi > defEnd) && (hi <= sz)) {
					return alCons(defEnd, hi)
				} else {
					return nil
				}
			}
		}
	}
}

// Look up final Wasm local index for `dbg-locals` entry `d`, falling back to its slot-4 unboxed/alias SSA var.
// local
func xaObjWasmDwResolveFin(d any, vmap any, lmap any, np any) any {
	s0 := alAt(d, 2)
	p0 := func() any { if mapp(vmap) { return alGet(vmap, s0) }; return nil }()
	f0 := func() any {
		if (!numberp(p0)) {
			return nil
		} else if (p0 < np) {
			return p0
		} else if mapp(lmap) {
			return alGet(lmap, p0)
		} else {
			return nil
		}
	}()
	if (!(f0 == nil)) {
		return alCons(f0, s0)
	} else if (alLen(d) > 4) {
		s1 := alAt(d, 4)
		p1 := func() any { if (stringp(s1) && mapp(vmap)) { return alGet(vmap, s1) }; return nil }()
		f1 := func() any {
			if (!numberp(p1)) {
				return nil
			} else if (p1 < np) {
				return p1
			} else if mapp(lmap) {
				return alGet(lmap, p1)
			} else {
				return nil
			}
		}()
		if (f1 == nil) {
			return nil
		} else {
			return alCons(f1, s1)
		}
	} else {
		return nil
	}
}

// Collect `var-name -> list-of-final-local-indices` across all live entries of `dlocs`.
// local
func xaObjWasmDwNameFins(dlocs any, vmap any, lmap any, np any, m any) any {
	if (dlocs == nil) {
		return m
	} else {
		d := alHead(dlocs)
		vnm := alAt(d, 0)
		rf := xaObjWasmDwResolveFin(d, vmap, lmap, np)
		return xaObjWasmDwNameFins(
			alTail(dlocs),
			vmap,
			lmap,
			np,
			func() any { if (rf == nil) { return m }; return alPut(m, vnm, alCons(alHead(rf), alGet(m, vnm))) }(),
		)
	}
}

// Collect `(lo . hi)` PC ranges of all emitted top-level `DW_TAG_inlined_subroutine` sibling DIEs in `nodes`.
// local
func xaObjWasmDwInlRanges(nodes any, absMap any, acc any) any {
	if (nodes == nil) {
		return acc
	} else {
		nd := alHead(nodes)
		aoff := alGet(absMap, alAt(nd, 0))
		lo := alAt(nd, 3)
		hi := alAt(nd, 4)
		return xaObjWasmDwInlRanges(
			alTail(nodes),
			absMap,
			func() any { if (numberp(aoff) && (lo < hi)) { return alCons(alCons(lo, hi), acc) }; return acc }(),
		)
	}
}

// True when `[lo, hi)` overlaps any `(rlo . rhi)` interval in `ranges`.
// local
func xaObjWasmDwOverlapsP(lo any, hi any, ranges any) any {
	if (ranges == nil) {
		return nil
	} else if ((lo < alTail(alHead(ranges))) && (alHead(alHead(ranges)) < hi)) {
		return true
	} else {
		return xaObjWasmDwOverlapsP(lo, hi, alTail(ranges))
	}
}

// Insert `(lo hi vdie)` into lexical-block groups `blks` (list of `(lo hi . rev-vdies)`): merge on exact `(lo, hi)`
// match, fail closed (drop) if `[lo, hi)` overlaps `inl-ranges` or any distinct group in `blks`.
// local
func xaObjWasmDwBlkAddEq(lo any, hi any, vdie any, blks any, acc any) any {
	if (blks == nil) {
		return nil
	} else if ((nth(0, alHead(blks)) == lo) && (nth(1, alHead(blks)) == hi)) {
		return xaRevPrepend(
			acc,
			alCons(alCons(lo, alCons(hi, alCons(vdie, alTail(alTail(alHead(blks)))))), alTail(blks)),
		)
	} else {
		return xaObjWasmDwBlkAddEq(lo, hi, vdie, alTail(blks), alCons(alHead(blks), acc))
	}
}

// True when `[lo, hi)` overlaps any group `(glo ghi . _)` in `blks`.
// local
func xaObjWasmDwBlkOverlapsP(lo any, hi any, blks any) any {
	if (blks == nil) {
		return nil
	} else if ((lo < nth(1, alHead(blks))) && (nth(0, alHead(blks)) < hi)) {
		return true
	} else {
		return xaObjWasmDwBlkOverlapsP(lo, hi, alTail(blks))
	}
}

// Encode grouped `DW_TAG_lexical_block` DIEs (abbrev 13) in `blks` into bytes.
// local
func xaObjWasmDwEmitBlks(blks any, acc any) any {
	if (blks == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		b := alHead(blks)
		lo := nth(0, b)
		hi := nth(1, b)
		vs := xaDwJoin(reverse(alTail(alTail(b))))
		return xaObjWasmDwEmitBlks(
			alTail(blks),
			alCons(xaDwJoin([]any{xaDwU8(13), xaDwU32(lo), xaDwU32(alWrap((hi - lo))), vs, xaDwU8(0)}), acc),
		)
	}
}

// Emit Wasm `DW_TAG_variable` DIEs (abbrev 6) for live `dbg-locals` entries `dlocs`, grouping shadowed inner
// bindings into disjoint PC-scoped `DW_TAG_lexical_block` DIEs (abbrev 13) that never overlap sibling blocks
// or `DW_TAG_inlined_subroutine` ranges `inl-ranges`: `(bytes . st1)`.
// local
func xaObjWasmDwVarDies(dlocs any, vmap any, lvt any, lmap any, luse any, np any, tyMap any, stmts any, low any, sz any, nameFins any, inlRanges any, seen any, st any, acc any, blks any) any {
	if (dlocs == nil) {
		return alCons(xaDwJoin([]any{xaDwJoin(reverse(acc)), xaObjWasmDwEmitBlks(reverse(blks), nil)}), st)
	} else {
		d := alHead(dlocs)
		vnm := alAt(d, 0)
		dsrc := alAt(d, 1)
		rf := xaObjWasmDwResolveFin(d, vmap, lmap, np)
		fin := func() any { if (rf == nil) { return nil }; return alHead(rf) }()
		ssa := func() any { if (rf == nil) { return alAt(d, 2) }; return alTail(rf) }()
		vty := func() any { if ((!(rf == nil)) && (!(alEqual(ssa, alAt(d, 2)))) && (alLen(d) > 5)) { return alAt(d, 5) }; return alAt(d, 3) }()
		if (fin == nil) {
			return xaObjWasmDwVarDies(
				alTail(dlocs),
				vmap,
				lvt,
				lmap,
				luse,
				np,
				tyMap,
				stmts,
				low,
				sz,
				nameFins,
				inlRanges,
				seen,
				st,
				acc,
				blks,
			)
		} else {
			f0 := func() any { if numberp(dsrc) { return xaDwsSrcFile(dsrc) }; return 1 }()
			l0 := func() any { if numberp(dsrc) { return xaDwsSrcLine(dsrc) }; return 1 }()
			f := func() any { if (f0 > 0) { return f0 }; return 1 }()
			l := func() any { if (l0 > 0) { return l0 }; return 1 }()
			shadP := alHas(seen, vnm)
			sp := func() any { if (alTruthy(shadP) && (sz > 0)) { return xaObjWasmDwShadowSpan(fin, f, l, alGet(nameFins, vnm), luse, stmts, sz) }; return nil }()
			absLo := func() any { if (sp == nil) { return 0 }; return alWrap((low + alHead(sp))) }()
			absHi := func() any { if (sp == nil) { return 0 }; return alWrap((low + alTail(sp))) }()
			if (alTruthy(shadP) && ((sp == nil) || alTruthy(xaObjWasmDwOverlapsP(absLo, absHi, inlRanges)))) {
				return xaObjWasmDwVarDies(
					alTail(dlocs),
					vmap,
					lvt,
					lmap,
					luse,
					np,
					tyMap,
					stmts,
					low,
					sz,
					nameFins,
					inlRanges,
					seen,
					st,
					acc,
					blks,
				)
			} else {
				sr := xaDwStrtabAdd(vnm, st)
				tk := xaObjWasmDwVty(vty, func() any { if mapp(lvt) { return alGet(lvt, ssa) }; return nil }())
				t0 := alGet(tyMap, tk)
				ty := func() any { if numberp(t0) { return t0 }; return alGet(tyMap, "val") }()
				vdie := xaDwJoin(
					[]any{
						xaDwU8(6),
						xaDwU32(alHead(sr)),
						xaDwUleb(f),
						xaDwUleb(l),
						xaDwU32(ty),
						xaObjWasmDwLocExpr(fin),
					},
				)
				if (!alTruthy(shadP)) {
					return xaObjWasmDwVarDies(
						alTail(dlocs),
						vmap,
						lvt,
						lmap,
						luse,
						np,
						tyMap,
						stmts,
						low,
						sz,
						nameFins,
						inlRanges,
						alPut(seen, vnm, true),
						alTail(sr),
						alCons(vdie, acc),
						blks,
					)
				} else {
					merged := xaObjWasmDwBlkAddEq(absLo, absHi, vdie, blks, nil)
					if (!(merged == nil)) {
						return xaObjWasmDwVarDies(
							alTail(dlocs),
							vmap,
							lvt,
							lmap,
							luse,
							np,
							tyMap,
							stmts,
							low,
							sz,
							nameFins,
							inlRanges,
							seen,
							alTail(sr),
							acc,
							merged,
						)
					} else if alTruthy(xaObjWasmDwBlkOverlapsP(absLo, absHi, blks)) {
						return xaObjWasmDwVarDies(
							alTail(dlocs),
							vmap,
							lvt,
							lmap,
							luse,
							np,
							tyMap,
							stmts,
							low,
							sz,
							nameFins,
							inlRanges,
							seen,
							st,
							acc,
							blks,
						)
					} else {
						return xaObjWasmDwVarDies(
							alTail(dlocs),
							vmap,
							lvt,
							lmap,
							luse,
							np,
							tyMap,
							stmts,
							low,
							sz,
							nameFins,
							inlRanges,
							seen,
							alTail(sr),
							acc,
							alCons([]any{absLo, absHi, vdie}, blks),
						)
					}
				}
			}
		}
	}
}

// Encode all Wasm `DW_TAG_subprogram` DIEs (with params, locals and inlined children): `(bytes-list . st1)`.
// local
func xaObjWasmDwSubDies(subs any, funs any, ftypes any, dbgVmaps any, inlm any, tyMap any, absMap any, st any, acc any) any {
	if (subs == nil) {
		return alCons(reverse(acc), st)
	} else {
		s := alHead(subs)
		nm := nth(0, s)
		low := nth(3, s)
		sz := nth(4, s)
		stmts := nth(5, s)
		lmap := nth(6, s)
		luse := nth(7, s)
		dnm := func() any { if stringp(nth(8, s)) { return nth(8, s) }; return nm }()
		sr := xaDwStrtabAdd(dnm, st)
		vmr := func() any { if mapp(dbgVmaps) { return alGet(dbgVmaps, nm) }; return nil }()
		pv := func() any { if vecp(vmr) { return alAt(vmr, 2) }; return nil }()
		np := xaListLen(pv)
		pnames := func() any { if ((!(funs == nil)) && (np > 0)) { return xaDwlParams(xaSbGetVal(dnm, funs)) }; return nil }()
		pr := func() any { if (pnames == nil) { return alCons("", alTail(sr)) }; return xaObjWasmDwParamDies(pnames, pv, 0, tyMap, alTail(sr), nil) }()
		inls := func() any { if mapp(inlm) { return alGet(inlm, low) }; return nil }()
		inlRanges := func() any { if (inls == nil) { return nil }; return xaObjWasmDwInlRanges(inls, absMap, nil) }()
		dlocs := func() any { if (vecp(vmr) && (alLen(vmr) > 3)) { return alAt(vmr, 3) }; return nil }()
		nfins := func() any { if (dlocs == nil) { return nil }; return xaObjWasmDwNameFins(dlocs, alAt(vmr, 0), lmap, np, map[any]any{}) }()
		vr := func() any {
			if (dlocs == nil) {
				return alCons("", alTail(pr))
			} else {
				return xaObjWasmDwVarDies(
					dlocs,
					alAt(vmr, 0),
					alAt(vmr, 1),
					lmap,
					luse,
					np,
					tyMap,
					stmts,
					low,
					sz,
					nfins,
					inlRanges,
					map[any]any{},
					alTail(pr),
					nil,
					nil,
				)
			}
		}()
		ib := func() any { if (inls == nil) { return "" }; return xaObjWasmDwInlDies(inls, absMap, nil) }()
		kids := xaDwJoin([]any{alHead(pr), alHead(vr), ib})
		hasKids := (alLen(kids) > 0)
		die := func() any {
			if alTruthy(hasKids) {
				return xaDwJoin(
					[]any{
						xaDwU8(3),
						xaDwU32(alHead(sr)),
						xaDwU32(nth(1, s)),
						xaDwU32(nth(2, s)),
						xaDwU32(low),
						xaDwU32(sz),
						kids,
						xaDwU8(0),
					},
				)
			} else {
				return xaDwJoin(
					[]any{
						xaDwU8(2),
						xaDwU32(alHead(sr)),
						xaDwU32(nth(1, s)),
						xaDwU32(nth(2, s)),
						xaDwU32(low),
						xaDwU32(sz),
					},
				)
			}
		}()
		return xaObjWasmDwSubDies(
			alTail(subs),
			funs,
			ftypes,
			dbgVmaps,
			inlm,
			tyMap,
			absMap,
			alTail(vr),
			alCons(die, acc),
		)
	}
}

// Emit statement-level `.debug_line` opcodes for one Wasm subprogram's exact `(rel-off . src)` list.
// local
func xaObjWasmDwLineStmts(stmts any, sz any, curRel any, curFile any, curLine any, acc any) any {
	if (stmts == nil) {
		return alCons(curRel, acc)
	} else {
		r := alHead(stmts)
		ro := alHead(r)
		src := alTail(r)
		f := xaDwsSrcFile(src)
		l := xaDwsSrcLine(src)
		if ((ro <= curRel) || (ro >= sz) || (f <= 0) || (l <= 0) || ((f == curFile) && (l == curLine))) {
			return xaObjWasmDwLineStmts(alTail(stmts), sz, curRel, curFile, curLine, acc)
		} else {
			a1 := func() any { if (f == curFile) { return acc }; return alCons(xaDwUleb(f), alCons(xaDwU8(4), acc)) }()
			a2 := func() any { if (l == curLine) { return a1 }; return alCons(xaDwSleb(alWrap((l - curLine))), alCons(xaDwU8(3), a1)) }()
			a3 := alCons(xaDwU8(1), alCons(xaDwUleb(alWrap((ro - curRel))), alCons(xaDwU8(2), a2)))
			return xaObjWasmDwLineStmts(alTail(stmts), sz, ro, f, l, a3)
		}
	}
}

// Emit `.debug_line` sequences for all Wasm user subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
// local
func xaObjWasmDwLineSeqs(subs any, acc any) any {
	if (subs == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		s := alHead(subs)
		f := nth(1, s)
		l := nth(2, s)
		low := nth(3, s)
		sz := nth(4, s)
		stmts := nth(5, s)
		a0 := alCons(xaDwU8(1), alCons(xaDwSleb(alWrap((l - 1))), alCons(xaDwU8(3), alCons(xaDwUleb(f), alCons(xaDwU8(4), alCons(xaDwU32(low), alCons(xaDwU8(2), alCons(xaDwU8(5), alCons(xaDwU8(0), acc)))))))))
		sr := xaObjWasmDwLineStmts(stmts, sz, 0, f, l, a0)
		a1 := alCons(xaDwU8(1), alCons(xaDwU8(1), alCons(xaDwU8(0), alCons(xaDwUleb(alWrap((sz - alHead(sr)))), alCons(xaDwU8(2), alTail(sr))))))
		return xaObjWasmDwLineSeqs(alTail(subs), a1)
	}
}

// Build DWARF v4 `.debug_line` payload for Wasm user subprograms `subs` and source file list `usrcs`.
// local
func xaObjWasmDwLine(subs any, usrcs any) any {
	files := func() any { if (usrcs == nil) { return []any{"<alien>"} }; return usrcs }()
	pro := xaDwJoin(
		[]any{
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(251),
			xaDwU8(14),
			xaDwU8(13),
			xaDwU8(0),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(1),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(1),
			xaDwU8(0),
			xaDwLineFiles(files, nil),
		},
	)
	prog := xaObjWasmDwLineSeqs(subs, nil)
	ulen := alWrap((alWrap((6 + alLen(pro))) + alLen(prog)))
	return xaDwJoin([]any{xaDwU32(ulen), xaDwU16(4), xaDwU32(alLen(pro)), pro, prog})
}

// Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
// with formal parameters, locals (`DW_OP_WASM_location`), inlined subroutines, and struct/ADT DIEs.
// !caps: (!fs-ro !try)
func xaObjWasmDwarfCustoms(funcs any, allNames any, dbgRows any, dbgLmaps any, nimp any, uStart any, uEnd any, remap any, dbg any, cmod any, dbgVmaps any) any {
	if (dbg == nil) {
		return nil
	} else {
		disp := xaDwDisplay(dbg)
		cdir := alAt(disp, 0)
		usrcs := alAt(disp, 1)
		scan := xaDwScanSources(nth(1, dbg))
		lmap := alAt(scan, 0)
		structs := xaDwScanStructs(nth(1, dbg))
		spans := xaObjWasmCodeSpans(funcs)
		kept := xaBeWasmKeepNames(allNames, 0, remap, nil)
		fnames := xaBeWasmDropN(kept, nimp)
		uset := xaObjWasmDwUserSet(uStart, uEnd, remap, map[any]any{})
		subs := xaObjWasmDwSubs(spans, fnames, dbgRows, dbgLmaps, uset, lmap, dbgVmaps, nimp, nil)
		bnds := func() any { if (subs == nil) { return alCons(0, 0) }; return xaObjWasmDwBounds(subs, nth(3, alHead(subs)), 0) }()
		cuLo := alHead(bnds)
		cuSz := alWrap((alTail(bnds) - cuLo))
		p0 := xaDwStrtabAdd(xaDwProducer(), xaDwStrtabNew())
		p1 := xaDwStrtabAdd(
			func() any { if pairp(usrcs) { return alHead(usrcs) }; return "<alien>" }(),
			alTail(p0),
		)
		p2 := xaDwStrtabAdd(cdir, alTail(p1))
		cuDie := xaDwJoin(
			[]any{
				xaDwU8(1),
				xaDwU32(alHead(p0)),
				xaDwU16(xaDwLang()),
				xaDwU32(alHead(p1)),
				xaDwU32(alHead(p2)),
				xaDwU32(0),
				xaDwU32(cuLo),
				xaDwU32(cuSz),
			},
		)
		off0 := alWrap((11 + alLen(cuDie)))
		bt := xaObjWasmDwBaseTypes(off0, alTail(p2))
		off1 := alWrap((off0 + alLen(alAt(bt, 0))))
		stTy := func() any { if (structs == nil) { return []any{"", alAt(bt, 1), alAt(bt, 2)} }; return xaObjWasmDwStructs(structs, alAt(bt, 1), off1, alAt(bt, 2), nil) }()
		off2 := alWrap((off1 + alLen(alAt(stTy, 0))))
		inlm := xaObjWasmDwInlm(subs, map[any]any{})
		callees := func() any { if (alLen(inlm) > 0) { return xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, map[any]any{}, nil) }; return nil }()
		ab := func() any { if (callees == nil) { return []any{"", map[any]any{}, alAt(stTy, 2)} }; return xaObjWasmDwAbsSubs(callees, lmap, off2, alAt(stTy, 2), nil, map[any]any{}) }()
		funs := func() any { if (cmod == nil) { return nil }; return xaCmodXcmfuns(cmod) }()
		tt := func() any { if (cmod == nil) { return nil }; return xaCmodTyptbl(cmod) }()
		ftypes := func() any { if pairp(tt) { return alHead(tt) }; return nil }()
		sd := xaObjWasmDwSubDies(
			subs,
			funs,
			ftypes,
			dbgVmaps,
			inlm,
			alAt(stTy, 1),
			alAt(ab, 1),
			alAt(ab, 2),
			nil,
		)
		body := xaDwJoin(alCons(cuDie, alCons(alAt(bt, 0), alCons(alAt(stTy, 0), alCons(alAt(ab, 0), xaAppendFast(alHead(sd), []any{xaDwU8(0)}))))))
		info := xaDwJoin([]any{xaDwU32(alWrap((7 + alLen(body)))), xaDwU16(4), xaDwU32(0), xaDwU8(4), body})
		abbrev := xaObjWasmDwAbbrev()
		line := xaObjWasmDwLine(subs, usrcs)
		dstr := xaDwStrtabBytes(alTail(sd))
		return []any{
			[]any{".debug_abbrev", abbrev},
			[]any{".debug_info", info},
			[]any{".debug_line", line},
			[]any{".debug_str", dstr},
		}
	}
}

// Mark signature indices referenced by surviving functions or imports.
func xaObjWasmPpTypeUses(recs any, col any, m any) any {
	if (recs == nil) {
		return m
	} else {
		return xaObjWasmPpTypeUses(alTail(recs), col, alPut(m, nth(col, alHead(recs)), true))
	}
}

// Retain live signatures, recording the old-to-new index map in declaration order.
func xaObjWasmPpTypePlan(types any, uses any, i any, j any, m any, acc any) any {
	if (types == nil) {
		return alCons(reverse(acc), m)
	} else if (!(alHas(uses, i))) {
		return xaObjWasmPpTypePlan(alTail(types), uses, alWrap((i + 1)), j, m, acc)
	} else {
		return xaObjWasmPpTypePlan(
			alTail(types),
			uses,
			alWrap((i + 1)),
			alWrap((j + 1)),
			alPut(m, i, j),
			alCons(alHead(types), acc),
		)
	}
}

// Rewrite imports or defined functions, preserving all non-signature fields.
func xaObjWasmPpTypeRecs(recs any, importsP any, m any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		return xaObjWasmPpTypeRecs(
			alTail(recs),
			importsP,
			m,
			alCons(func() any { if alTruthy(importsP) { return []any{alHead(r), nth(1, r), alGet(m, nth(2, r))} }; return alCons(alGet(m, alHead(r)), alTail(r)) }(), acc),
		)
	}
}

// Compact backend signatures after shaking; call_indirect and tags reserve indices 0 and 1.
func xaObjWasmPpTypes(types any, imports any, funcs any) any {
	uses := xaObjWasmPpTypeUses(
		imports,
		2,
		xaObjWasmPpTypeUses(funcs, 0, alPut(alPut(map[any]any{}, 0, true), 1, true)),
	)
	plan := xaObjWasmPpTypePlan(types, uses, 0, 0, map[any]any{}, nil)
	return []any{
		alHead(plan),
		xaObjWasmPpTypeRecs(imports, true, alTail(plan), nil),
		xaObjWasmPpTypeRecs(funcs, nil, alTail(plan), nil),
	}
}

// Forward bytes of one post-processed body (all locals parameters) with identity call numbering (trap function 7).
func xaObjWasmPpRun(body any, rv any) any {
	r := xaObjWasmPpBody(body, 64, nil, rv, 7)
	return xaObjWasmPpFix(nth(0, r), xaObjWasmPpImpMap(0, 16, map[any]any{}), nth(3, r), nil)
}

// Post-processed (typeidx locals body-rev targets local-map) record of a parameterless body for the shake cases.
func xaObjWasmPpRec(body any) any {
	r := xaObjWasmPpBody(body, 0, nil, nil, 0)
	return []any{0, nil, nth(0, r), nth(1, r), nth(3, r)}
}

// Name of each failing post-pass case among (name got want) triples.
func xaObjWasmPpCheck(cases any, acc any) any {
	if (cases == nil) {
		return reverse(acc)
	} else if alEqual(nth(1, alHead(cases)), nth(2, alHead(cases))) {
		return xaObjWasmPpCheck(alTail(cases), acc)
	} else {
		return xaObjWasmPpCheck(alTail(cases), alCons(nth(0, alHead(cases)), acc))
	}
}

// Post-pass regression cases: tee/elision, immediates that look like local ops, compare inversion, trap branch
// depths with label shifting (one and two wrapper blocks) and dead-function shaking with call renumbering.
func xaObjWasmPpSelftest() any {
	tbr := []any{alSym("tbr")}
	sh := xaObjWasmPpShake(
		[]any{xaObjWasmPpRec([]any{16, 3}), xaObjWasmPpRec([]any{16, 1}), xaObjWasmPpRec([]any{16, 0})},
		1,
		[]any{1},
	)
	rl := xaObjWasmPpBody(
		[]any{32, 3, 32, 3, 124, 32, 2, 26, 34, 0, 26},
		1,
		[]any{126, 127, 126, 126},
		nil,
		0,
	)
	ts := xaObjWasmPpTypes(
		[]any{alSym("closure"), alSym("tag"), alSym("dead"), alSym("live")},
		[]any{[]any{"env", "f", 3}},
		[]any{[]any{3, nil, nil}},
	)
	return xaObjWasmPpCheck(
		[]any{
			[]any{
				"tee-and-elide",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 32, 1, 32, 1, 124, 33, 2, 32, 2, 26}, nil),
				[]any{32, 0, 34, 1, 32, 1, 124, 26},
			},
			[]any{
				"immediates",
				xaObjWasmPpRun([]any{66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26}, nil),
				[]any{66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26},
			},
			[]any{
				"cmp-invert",
				xaObjWasmPpRun([]any{32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 13, 0}, nil),
				[]any{32, 0, 32, 1, 82, 13, 0},
			},
			[]any{
				"cmp-keep",
				xaObjWasmPpRun([]any{32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 32, 2, 26}, nil),
				[]any{32, 0, 32, 1, 81, 34, 2, 69, 32, 2, 26},
			},
			[]any{
				"trap-depth",
				xaObjWasmPpRun([]any{2, 64, 65, 1, tbr, 12, 1, 65, 0, 14, 1, 0, 1, 11, 0}, nil),
				[]any{2, 64, 2, 64, 65, 1, 13, 1, 12, 2, 65, 0, 14, 1, 0, 2, 11, 0, 11, 16, 7, 0},
			},
			[]any{
				"trap-result",
				xaObjWasmPpRun([]any{65, 1, tbr, 66, 5}, []any{126}),
				[]any{2, 64, 2, 126, 65, 1, 13, 1, 66, 5, 11, 15, 11, 16, 7, 0},
			},
			[]any{"shake-funcs", xaListLen(alHead(sh)), 2},
			[]any{"shake-calls", nth(2, alHead(alHead(sh))), []any{16, 2}},
			[]any{"shake-import", nth(2, nth(1, alHead(sh))), []any{16, 0}},
			[]any{"shake-dead", alGet(alTail(sh), 2), nil},
			[]any{
				"compact-types-keeps-implicit-indices",
				ts,
				[]any{
					[]any{alSym("closure"), alSym("tag"), alSym("live")},
					[]any{[]any{"env", "f", 2}},
					[]any{[]any{2, nil, nil}},
				},
			},
			[]any{"relocal-decls", nth(2, rl), []any{126, 127}},
			[]any{
				"relocal-body",
				xaObjWasmPpFix(nth(0, rl), map[any]any{}, nth(3, rl), nil),
				[]any{32, 1, 32, 1, 124, 32, 2, 26, 26},
			},
			[]any{
				"spg-add",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 66, 5, 32, 1, 124, 26}, nil),
				[]any{32, 0, 66, 5, 124, 26},
			},
			[]any{
				"spg-lt-flip",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 32, 2, 32, 1, 83, 69, 26}, nil),
				[]any{32, 0, 32, 2, 87, 26},
			},
			[]any{
				"spg-i32-add",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 65, 5, 32, 1, 106, 26}, nil),
				[]any{32, 0, 65, 5, 106, 26},
			},
			[]any{
				"spg-i32-lt-flip",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 32, 2, 32, 1, 72, 69, 26}, nil),
				[]any{32, 0, 32, 2, 76, 26},
			},
			[]any{
				"spg-neg-two-reads",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26}, nil),
				[]any{32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26},
			},
			[]any{
				"spg-neg-push-pend",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 32, 1, 32, 1, 124, 26}, nil),
				[]any{32, 0, 34, 1, 32, 1, 124, 26},
			},
			[]any{
				"spg-neg-sub",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 66, 5, 32, 1, 125, 26}, nil),
				[]any{32, 0, 33, 1, 66, 5, 32, 1, 125, 26},
			},
			[]any{
				"spg-neg-tee",
				xaObjWasmPpRun([]any{32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26}, nil),
				[]any{32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26},
			},
			[]any{
				"simd-const",
				xaObjWasmPpRun([]any{253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26}, nil),
				[]any{253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26},
			},
			[]any{
				"simd-lane",
				xaObjWasmPpRun([]any{32, 0, 253, 27, 32, 33, 1, 32, 1, 26}, nil),
				[]any{32, 0, 253, 27, 32, 26},
			},
			[]any{
				"simd-wide-sub",
				xaObjWasmPpRun([]any{32, 0, 32, 1, 253, 174, 1, 33, 2, 32, 2, 26}, nil),
				[]any{32, 0, 32, 1, 253, 174, 1, 26},
			},
			[]any{
				"simd-memarg",
				xaObjWasmPpRun([]any{32, 0, 253, 0, 4, 33, 33, 1, 32, 1, 26}, nil),
				[]any{32, 0, 253, 0, 4, 33, 26},
			},
			[]any{
				"simd-load-lane",
				xaObjWasmPpRun([]any{32, 0, 32, 1, 253, 84, 0, 0, 32, 33, 2, 32, 2, 26}, nil),
				[]any{32, 0, 32, 1, 253, 84, 0, 0, 32, 26},
			},
			[]any{
				"shake-ref-func",
				nth(
					2,
					alHead(alHead(xaObjWasmPpShake(
						[]any{
							xaObjWasmPpRec([]any{210, 3, 26}),
							xaObjWasmPpRec([]any{16, 1}),
							xaObjWasmPpRec([]any{16, 0}),
						},
						1,
						[]any{1},
					))),
				),
				[]any{210, 2, 26},
			},
		},
		nil,
	)
}

// Inspect copy rewrites before local renumbering so test bodies can refer to stable local indices.
func xaObjWasmPpCopyTest(body any) any {
	r := xaObjWasmPpBodyRw(body, 1, []any{126, 126}, nil, 7)
	return xaObjWasmPpFix(alHead(r), xaObjWasmPpImpMap(0, 16, map[any]any{}), map[any]any{}, nil)
}

// Pin the single-use optimization and its guards against changed sources, branch joins, GC reloads and chains.
func xaObjWasmPpCopySelftest() any {
	modified := []any{32, 0, 33, 1, 66, 5, 34, 0, 26, 32, 1, 26}
	branch := []any{32, 0, 33, 1, 65, 1, 4, 64, 66, 5, 33, 0, 11, 32, 1, 26}
	reload := []any{32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 33, 1, 32, 1, 26}
	twice := []any{32, 0, 33, 1, 1, 32, 1, 32, 1, 124, 26}
	spgAlias := []any{32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 26}
	spgAlias2 := []any{32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 32, 1, 124, 26}
	return xaObjWasmPpCheck(
		[]any{
			[]any{
				"copy-single",
				xaObjWasmPpCopyTest([]any{32, 0, 33, 1, 1, 32, 1, 26}),
				[]any{1, 32, 0, 26},
			},
			[]any{"copy-tee-modified", xaObjWasmPpCopyTest(modified), modified},
			[]any{"copy-branch-boundary", xaObjWasmPpCopyTest(branch), branch},
			[]any{
				"copy-gc-reload",
				xaObjWasmPpCopyTest(reload),
				[]any{32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 26},
			},
			[]any{"copy-two-reads", xaObjWasmPpCopyTest(twice), twice},
			[]any{
				"copy-chain",
				xaObjWasmPpCopyTest([]any{32, 0, 33, 1, 1, 32, 1, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26}),
				[]any{1, 32, 0, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26},
			},
			[]any{
				"spg-neg-aliased",
				xaObjWasmPpCopyTest(spgAlias),
				[]any{32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 26},
			},
			[]any{
				"spg-neg-aliased-extra",
				xaObjWasmPpCopyTest(spgAlias2),
				[]any{32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26},
			},
		},
		nil,
	)
}

// Verify memory-import binary encoding (alone, alongside function imports, and >256 MiB max pages).
func xaObjWasmMemImportSelftest() any {
	onlyMem := xaObjWasmEmit([]any{alCons(alSym("mem-import"), []any{"env", "memory", 16, 4096})})
	withFn := xaObjWasmEmit(
		[]any{
			alCons(alSym("types"), []any{[]any{nil, nil}}),
			alCons(alSym("imports"), []any{[]any{"env", "p", 0}}),
			alCons(alSym("mem-import"), []any{"env", "memory", 64, 32768}),
		},
	)
	bigDef := xaObjWasmEmit([]any{alCons(alSym("memory"), []any{16, 65536})})
	return xaObjWasmPpCheck(
		[]any{
			[]any{
				"mem-import-only",
				onlyMem,
				[]any{
					0,
					97,
					115,
					109,
					1,
					0,
					0,
					0,
					2,
					17,
					1,
					3,
					101,
					110,
					118,
					6,
					109,
					101,
					109,
					111,
					114,
					121,
					2,
					1,
					16,
					128,
					32,
				},
			},
			[]any{
				"mem-import-with-fn",
				withFn,
				[]any{
					0,
					97,
					115,
					109,
					1,
					0,
					0,
					0,
					1,
					4,
					1,
					96,
					0,
					0,
					2,
					26,
					2,
					3,
					101,
					110,
					118,
					1,
					112,
					0,
					0,
					3,
					101,
					110,
					118,
					6,
					109,
					101,
					109,
					111,
					114,
					121,
					2,
					1,
					64,
					128,
					128,
					2,
				},
			},
			[]any{"mem-def-65536", bigDef, []any{0, 97, 115, 109, 1, 0, 0, 0, 5, 6, 1, 1, 16, 128, 128, 4}},
		},
		nil,
	)
}

// CLI entry (`alien-compiler --call xa-obj-wasm-pp-selftest-cli`) failing unless every post-pass case passes.
// !caps: !io
func xaObjWasmPpSelftestCli() any {
	bad := xaAppendFast(
		xaObjWasmPpSelftest(),
		xaAppendFast(xaObjWasmPpCopySelftest(), xaObjWasmMemImportSelftest()),
	)
	if (bad == nil) {
		print("[PASS] wasm body post-pass self-test (38 cases)")
		return 0
	} else {
		panic(alCat("wasm body post-pass self-test failed: ", formatSexp(bad)))
	}
}

// Build a small module exercising every section and the tail-call, br_table, memory and EH encoders.
func xaObjWasmSelftestSpec() any {
	i64 := xaObjWasmI64()
	i32 := xaObjWasmI32()
	b0 := func() any {
		__th_1 := nil
		__th_2 := xaObjWasmI64Const(0, __th_1)
		__th_3 := xaObjWasmLocalSet(1, __th_2)
		__th_4 := xaObjWasmBlock(64, __th_3)
		__th_5 := xaObjWasmLoop(64, __th_4)
		__th_6 := xaObjWasmLocalGet(0, __th_5)
		__th_7 := xaObjWasmOp(80, __th_6)
		__th_8 := xaObjWasmBrIf(1, __th_7)
		__th_9 := xaObjWasmBlock(64, __th_8)
		__th_10 := xaObjWasmI32Const(0, __th_9)
		__th_11 := xaObjWasmBrTable([]any{0, 0}, 0, __th_10)
		__th_12 := xaObjWasmEnd(__th_11)
		__th_13 := xaObjWasmLocalGet(1, __th_12)
		__th_14 := xaObjWasmLocalGet(0, __th_13)
		__th_15 := xaObjWasmOp(124, __th_14)
		__th_16 := xaObjWasmLocalSet(1, __th_15)
		__th_17 := xaObjWasmLocalGet(0, __th_16)
		__th_18 := xaObjWasmI64Const(1, __th_17)
		__th_19 := xaObjWasmOp(125, __th_18)
		__th_20 := xaObjWasmLocalSet(0, __th_19)
		__th_21 := xaObjWasmBr(0, __th_20)
		__th_22 := xaObjWasmEnd(__th_21)
		__th_23 := xaObjWasmEnd(__th_22)
		__th_24 := xaObjWasmLocalGet(1, __th_23)
		return xaObjWasmReturnCall(2, __th_24)
	}()
	b1 := func() any {
		__th_1 := nil
		__th_2 := xaObjWasmI32Const(4096, __th_1)
		__th_3 := xaObjWasmLocalGet(0, __th_2)
		__th_4 := xaObjWasmMem(55, 3, 0, __th_3)
		__th_5 := xaObjWasmI32Const(4096, __th_4)
		__th_6 := xaObjWasmMem(41, 3, 0, __th_5)
		__th_7 := xaObjWasmMemorySize(__th_6)
		return xaObjWasmDrop(__th_7)
	}()
	b2 := func() any {
		__th_1 := nil
		__th_2 := xaObjWasmTry(64, __th_1)
		__th_3 := xaObjWasmThrow(0, __th_2)
		__th_4 := xaObjWasmCatch(0, __th_3)
		__th_5 := xaObjWasmEnd(__th_4)
		__th_6 := xaObjWasmI64Const(-7046029254386353131, __th_5)
		__th_7 := xaObjWasmDrop(__th_6)
		__th_8 := xaObjWasmI64Const(5, __th_7)
		__th_9 := xaObjWasmI32Const(0, __th_8)
		return xaObjWasmReturnCallIndirect(0, __th_9)
	}()
	b3 := func() any {
		__th_1 := nil
		__th_2 := xaObjWasmCall(0, __th_1)
		__th_3 := xaObjWasmI64Const(alBigInt("9223372036854775808"), __th_2)
		__th_4 := xaObjWasmOp(133, __th_3)
		__th_5 := xaObjWasmGlobalSet(0, __th_4)
		__th_6 := xaObjWasmI32Const(1, __th_5)
		__th_7 := xaObjWasmMemoryGrow(__th_6)
		return xaObjWasmDrop(__th_7)
	}()
	return []any{
		alCons(alSym("types"), []any{[]any{[]any{i64}, []any{i64}}, []any{nil, []any{i64}}, []any{nil, nil}}),
		alCons(alSym("imports"), []any{[]any{"fixture", "init", 1}}),
		alCons(alSym("funcs"), []any{
			[]any{0, []any{i64}, reverse(b0)},
			[]any{0, nil, reverse(b1)},
			[]any{1, nil, reverse(b2)},
			[]any{2, nil, reverse(b3)},
		}),
		alCons(alSym("table"), []any{1, 1}),
		alCons(alSym("memory"), []any{1, 16}),
		alCons(alSym("tags"), []any{2}),
		alCons(alSym("globals"), []any{[]any{i64, true, reverse(xaObjWasmI64Const(0, nil))}}),
		alCons(alSym("exports"), []any{[]any{"sum", 0, 1}, []any{"eh", 0, 3}, []any{"memory", 2, 0}, []any{"g0", 3, 0}}),
		alCons(alSym("start"), 4),
		alCons(alSym("elems"), []any{[]any{0, []any{2}}}),
		alCons(alSym("datas"), []any{[]any{8192, []any{104, 105}}}),
		alCons(alSym("names"), []any{"fixture_init", "sum", "mem_rt", "eh", "fixture_start"}),
		alCons(alSym("customs"), []any{[]any{"alien.fixture", "encoder"}}),
	}
}

// Encode the self-test module (validated live by tests/multi_target/wasm32_e2e_test.aln under node/bun).
func xaObjWasmSelftestBytes() any {
	return xaObjWasmEmit(xaObjWasmSelftestSpec())
}

// CLI entry (`alien-compiler --call xa-obj-wasm-selftest-cli -- <out.wasm>`) writing the encoder self-test module.
// !caps: (!io !fs)
func xaObjWasmSelftestCli() any {
	av := xaObjCliAfterDd(sysArgv())
	out := func() any { if pairp(av) { return alHead(av) }; return "selftest.wasm" }()
	xaObjWriteFile(out, xaObjWasmSelftestBytes())
	return 0
}

