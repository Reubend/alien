// [Alien pure view (go) | 64 fns, 0 structs | 12 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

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
func alValues(xs ...any) []any { return xs }

// Format a single raw IR instruction as S-expression text (tail-recursive, zero-overhead)
// Escape quotes, backslashes, and newlines when serializing IR string operands.
func xavEscStrLoop(s string, i int64, n int64, acc XaiStrList) string {
	if (i >= n) {
		return bytesConcat(alCons("\"", reverse(alCons("\"", acc))))
	} else {
		cc := alAt(s, i)
		if (cc == 34) {
			return xavEscStrLoop(s, alWrap((i + 1)), n, alCons("\\\"", acc))
		} else if (cc == 92) {
			return xavEscStrLoop(s, alWrap((i + 1)), n, alCons("\\\\", acc))
		} else if (cc == 10) {
			return xavEscStrLoop(s, alWrap((i + 1)), n, alCons("\\n", acc))
		} else {
			return xavEscStrLoop(s, alWrap((i + 1)), n, alCons(bytesByte(cc), acc))
		}
	}
}

// Format a single IR operand atom as S-expression text.
func xavFmtAtom(x any) string {
	if stringp(x) {
		return xavEscStrLoop(x, 0, alLen(x), nil)
	} else if numberp(x) {
		return alStr(x)
	} else if (x == nil) {
		return "nil"
	} else if alEq(x, true) {
		return "t"
	} else {
		return alStr(x)
	}
}

// Format one raw IR instruction list as a parenthesized S-expression line.
func xavFmtInstArgs(xs []any, acc XaiStrList) string {
	if (xs == nil) {
		return bytesConcat(alCons("(", reverse(alCons(")\n", acc))))
	} else {
		acc1 := func() any { if (acc == nil) { return acc }; return alCons(" ", acc) }()
		return xavFmtInstArgs(alTail(xs), alCons(xavFmtAtom(alHead(xs)), acc1))
	}
}

// Serialize a list of raw IR instructions into S-expression text for encoder testing.
func xavFmtIrLoop(insts []any, acc XaiStrList) string {
	if (insts == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xavFmtIrLoop(alTail(insts), alCons(xavFmtInstArgs(alHead(insts), nil), acc))
	}
}

// Exhaustive generator helpers (all 177 active opcodes in 0..179, tricky REX/ModRM/SIB/VEX edge cases!)
// Emit mov-rm, mov-mr, and lea-rm test cases across displacements for one base register.
func xavGenMovRmMrDisps(base int64, disps XaiIntList, acc []any) []any {
	if (disps == nil) {
		return acc
	} else {
		d := alHead(disps)
		__th_1 := acc
		__th_2 := alCons([]any{2, 0, base, d}, __th_1)
		__th_3 := alCons([]any{2, 15, base, d}, __th_2)
		__th_4 := alCons([]any{3, base, d, 0}, __th_3)
		__th_5 := alCons([]any{3, base, d, 15}, __th_4)
		__th_6 := alCons([]any{14, 8, base, d}, __th_5)
		return xavGenMovRmMrDisps(base, alTail(disps), __th_6)
	}
}

// Sweep mov/lea memory encodings across all tricky base registers (rsp/rbp/r12/r13) and displacements.
func xavGenMovMemBases(bases XaiIntList, disps XaiIntList, acc []any) []any {
	if (bases == nil) {
		return acc
	} else {
		return xavGenMovMemBases(alTail(bases), disps, xavGenMovRmMrDisps(alHead(bases), disps, acc))
	}
}

// Generate mov-ri encoding tests across registers and 8/32/64-bit signed/unsigned immediate classes.
func xavGenMovRiImms(regs XaiIntList, imms []any, acc []any) []any {
	if (regs == nil) {
		return acc
	} else {
		return xavGenMovRiImms(alTail(regs), imms, xavGenMovRiForReg(alHead(regs), imms, acc))
	}
}

// Emit mov-ri test instructions for one destination register over all immediate values.
func xavGenMovRiForReg(r int64, imms []any, acc []any) []any {
	if (imms == nil) {
		return acc
	} else {
		return xavGenMovRiForReg(r, alTail(imms), alCons([]any{4, r, alHead(imms)}, acc))
	}
}

// Emit conditional jump instructions (short or near) across all 14 x86-64 condition codes.
func xavGenJccAll(op int64, ccs XaiStrList, lbl string, acc []any) []any {
	if (ccs == nil) {
		return acc
	} else {
		return xavGenJccAll(op, alTail(ccs), lbl, alCons([]any{op, alHead(ccs), lbl}, acc))
	}
}

// Emit low- and high-register cmovcc instructions across all 14 condition codes.
func xavGenCmovAll(ccs XaiStrList, acc []any) []any {
	if (ccs == nil) {
		return acc
	} else {
		cc := alHead(ccs)
		__th_1 := acc
		__th_2 := alCons([]any{76, cc, 0, 3}, __th_1)
		__th_3 := alCons([]any{76, cc, 15, 8}, __th_2)
		return xavGenCmovAll(alTail(ccs), __th_3)
	}
}

// Emit 1/4/8-byte SIB indexed load and store tests for one base register across valid index registers.
func xavGenSibForBase(base int64, idxs XaiIntList, acc []any) []any {
	if (idxs == nil) {
		return acc
	} else {
		idx := alHead(idxs)
		__th_1 := acc
		__th_2 := alCons([]any{40, 0, base, idx}, __th_1)
		__th_3 := alCons([]any{40, 15, base, idx}, __th_2)
		__th_4 := alCons([]any{41, base, idx, 7}, __th_3)
		__th_5 := alCons([]any{41, base, idx, 15}, __th_4)
		__th_6 := alCons([]any{42, 0, base, idx}, __th_5)
		__th_7 := alCons([]any{42, 12, base, idx}, __th_6)
		__th_8 := alCons([]any{43, base, idx, 1}, __th_7)
		__th_9 := alCons([]any{43, base, idx, 14}, __th_8)
		__th_10 := alCons([]any{44, 0, base, idx}, __th_9)
		__th_11 := alCons([]any{44, 13, base, idx}, __th_10)
		__th_12 := alCons([]any{45, base, idx, 2}, __th_11)
		__th_13 := alCons([]any{45, base, idx, 15}, __th_12)
		__th_14 := alCons([]any{187, 0, base, idx}, __th_13)
		__th_15 := alCons([]any{187, 13, base, idx}, __th_14)
		__th_16 := alCons([]any{188, base, idx, 2}, __th_15)
		__th_17 := alCons([]any{188, base, idx, 15}, __th_16)
		__th_18 := alCons([]any{246, 0, base, idx}, __th_17)
		__th_19 := alCons([]any{246, 15, base, idx}, __th_18)
		__th_20 := alCons([]any{247, 0, base, idx}, __th_19)
		__th_21 := alCons([]any{247, 12, base, idx}, __th_20)
		__th_22 := alCons([]any{248, base, idx, 1}, __th_21)
		__th_23 := alCons([]any{248, base, idx, 14}, __th_22)
		__th_24 := alCons([]any{190, base, idx, 3, 0, 26}, __th_23)
		__th_25 := alCons([]any{190, base, idx, 14, 0, 23}, __th_24)
		__th_26 := alCons([]any{196, 0, base, idx, 0, 0}, __th_25)
		__th_27 := alCons([]any{196, 15, base, idx, 0, 3}, __th_26)
		__th_28 := alCons([]any{197, 8, base, idx, 0, 2}, __th_27)
		__th_29 := alCons([]any{197, 7, base, idx, 0, 1}, __th_28)
		return xavGenSibForBase(base, alTail(idxs), __th_29)
	}
}

// Sweep all SIB indexed load/store opcodes (40..45, 187, 188, 190, 196, 197) across tricky bases and non-rsp indices.
func xavGenSibAll(bases XaiIntList, idxs XaiIntList, acc []any) []any {
	if (bases == nil) {
		return acc
	} else {
		return xavGenSibAll(alTail(bases), idxs, xavGenSibForBase(alHead(bases), idxs, acc))
	}
}

// Generate register-immediate ALU/shift encoder tests across opcodes, registers, and immediates.
func xavGenAluriOps(ops XaiIntList, regs XaiIntList, imms XaiIntList, acc []any) []any {
	if (ops == nil) {
		return acc
	} else {
		return xavGenAluriOps(alTail(ops), regs, imms, xavGenAluriRegs(alHead(ops), regs, imms, acc))
	}
}

// The integers lo, lo+1, ..., hi-1 in increasing order (operand sweeps for the encoder cross-check).
func xavIntRange(lo int64, hi int64, acc XaiIntList) XaiIntList {
	if (lo >= hi) {
		return reverse(acc)
	} else {
		return xavIntRange(alWrap((lo + 1)), hi, alCons(lo, acc))
	}
}

// Emit register-immediate tests for one ALU opcode across a list of target registers.
func xavGenAluriRegs(op int64, regs XaiIntList, imms XaiIntList, acc []any) []any {
	if (regs == nil) {
		return acc
	} else {
		return xavGenAluriRegs(op, alTail(regs), imms, xavGenAluriImms(op, alHead(regs), imms, acc))
	}
}

// Emit register-immediate tests for one opcode/register pair over all immediate classes.
func xavGenAluriImms(op int64, r int64, imms XaiIntList, acc []any) []any {
	if (imms == nil) {
		return acc
	} else {
		return xavGenAluriImms(op, r, alTail(imms), alCons([]any{op, r, alHead(imms)}, acc))
	}
}

// Generate register-register encoder tests across a list of opcodes and register pairs.
func xavGenRrOps(ops XaiIntList, pairs XaiIntPairList, acc []any) []any {
	if (ops == nil) {
		return acc
	} else {
		return xavGenRrOps(alTail(ops), pairs, xavGenRrPairs(alHead(ops), pairs, acc))
	}
}

// Emit one register-register opcode across low/high REX-boundary register pairs.
func xavGenRrPairs(op int64, pairs XaiIntPairList, acc []any) []any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		return xavGenRrPairs(op, alTail(pairs), alCons([]any{op, alHead(p), alTail(p)}, acc))
	}
}

// Generate SSE2/AVX2/32-bit memory-operand encoder tests across registers, bases, and displacements.
func xavGenSseMem(op int64, xregs XaiIntList, bases XaiIntList, disps XaiIntList, acc []any) []any {
	if (xregs == nil) {
		return acc
	} else {
		return xavGenSseMem(
			op,
			alTail(xregs),
			bases,
			disps,
			xavGenSseMemBases(op, alHead(xregs), bases, disps, acc),
		)
	}
}

// Sweep one SSE/AVX memory opcode for a fixed vector/GPR register across tricky base registers.
func xavGenSseMemBases(op int64, xr int64, bases XaiIntList, disps XaiIntList, acc []any) []any {
	if (bases == nil) {
		return acc
	} else {
		return xavGenSseMemBases(
			op,
			xr,
			alTail(bases),
			disps,
			xavGenSseMemDisps(op, xr, alHead(bases), disps, acc),
		)
	}
}

// Emit load or store memory-operand test instructions across displacements for one reg/base pair.
func xavGenSseMemDisps(op int64, xr int64, base int64, disps XaiIntList, acc []any) []any {
	if (disps == nil) {
		return acc
	} else {
		d := alHead(disps)
		ins := func() any {
			if ((op == 96) ||
				(op == 98) ||
				(op == 107) ||
				(op == 136) ||
				(op == 115) ||
				(op == 122) ||
				(op == 128) ||
				(op == 151)) {
				return []any{op, base, d, xr}
			} else {
				return []any{op, xr, base, d}
			}
		}()
		return xavGenSseMemDisps(op, xr, base, alTail(disps), alCons(ins, acc))
	}
}

// Emit k 1-byte push-rax instructions to step alignment offset before testing align16 padding.
func xavPushRaxN(k int64, acc []any) []any {
	if (k <= 0) {
		return acc
	} else {
		return xavPushRaxN(alWrap((k - 1)), alCons([]any{18, 0}, acc))
	}
}

// Loop over alignment shifts 1..15 to cover every multi-byte NOP length emitted by align16.
func xavGenAlign16ShiftsLoop(k int64, acc []any) []any {
	if (k > 15) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xavPushRaxN(k, __th_1)
		__th_3 := alCons([]any{51}, __th_2)
		return xavGenAlign16ShiftsLoop(alWrap((k + 1)), __th_3)
	}
}

// Exercise all 15 16-byte alignment residues (testing all 7 NOP lengths 1..7 in xa-push-nops-raw!)
func xavGenAlign16Shifts(acc []any) []any {
	return xavGenAlign16ShiftsLoop(1, alCons([]any{51}, acc))
}

// Exercise all 31 32-byte alignment residues of align32 (191), covering pads of 1..31 bytes.
func xavGenAlign32ShiftsLoop(k int64, acc []any) []any {
	if (k > 31) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xavPushRaxN(k, __th_1)
		__th_3 := alCons([]any{191}, __th_2)
		return xavGenAlign32ShiftsLoop(alWrap((k + 1)), __th_3)
	}
}

// Exercise all 63 64-byte alignment residues of align64 (267), covering pads of 1..63 bytes.
func xavGenAlign64ShiftsLoop(k int64, acc []any) []any {
	if (k > 63) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xavPushRaxN(k, __th_1)
		__th_3 := alCons([]any{267}, __th_2)
		return xavGenAlign64ShiftsLoop(alWrap((k + 1)), __th_3)
	}
}

// Cross product helpers for the R5 opcodes 140..150 and indexed-with-displacement forms:
// (xav-gen-cross op (list vals1 vals2 ...) acc) conses (op v1 v2 ...) for every combination.
// Extend every accumulated operand prefix tuple with each candidate value for Cartesian test generation.
func xavCrossExt(prefixes [][]any, vals []any, acc [][]any) [][]any {
	if (prefixes == nil) {
		return acc
	} else {
		return xavCrossExt(alTail(prefixes), vals, xavCrossExtVals(alHead(prefixes), vals, acc))
	}
}

// Append each value in a domain list onto a single operand prefix tuple.
func xavCrossExtVals(p []any, vals []any, acc [][]any) [][]any {
	if (vals == nil) {
		return acc
	} else {
		return xavCrossExtVals(p, alTail(vals), alCons(alCons(alHead(vals), p), acc))
	}
}

// Build the full Cartesian product of operand value lists for exhaustive encoder matrix tests.
func xavCrossLoop(prefixes [][]any, lists []any) [][]any {
	if (lists == nil) {
		return prefixes
	} else {
		return xavCrossLoop(xavCrossExt(prefixes, alHead(lists), nil), alTail(lists))
	}
}

// Prepend an opcode onto each generated operand tuple and push onto the IR accumulator.
func xavCrossEmit(op int64, tuples [][]any, acc []any) []any {
	if (tuples == nil) {
		return acc
	} else {
		return xavCrossEmit(op, alTail(tuples), alCons(alCons(op, reverse(alHead(tuples))), acc))
	}
}

// Emit instructions for the Cartesian product of operand lists under one opcode.
func xavGenCross(op int64, lists []any, acc []any) []any {
	return xavCrossEmit(op, xavCrossLoop([]any{nil}, lists), acc)
}

// Sweep extended encodings over their register, displacement, and immediate boundaries.
func xavGenR5Ops(ccs XaiStrList, a0 []any) []any {
	regs16 := []any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}
	dst := []any{0, 15}
	tb := []any{0, 3, 4, 5, 8, 12, 13, 15}
	ti := []any{0, 1, 5, 12, 13, 15}
	ds := []any{0, 1, -1, 127, -128, 128, -129, 65536, -65536}
	ids := []any{0, -128, 127, 128, -129, 70000}
	vds := []any{0, 8, 127, 128, -128, -129, 4096}
	__th_1 := a0
	__th_2 := xavGenCross(140, []any{ccs, regs16}, __th_1)
	__th_3 := xavGenCross(141, []any{regs16}, __th_2)
	__th_4 := xavGenCross(142, []any{tb, ds, []any{-1, -2147483648, 0, 127, 2147483647}}, __th_3)
	__th_5 := xavGenCross(143, []any{[]any{0, 8, 15}, tb, ds}, __th_4)
	__th_6 := xavGenCross(245, []any{[]any{0, 8, 15}, tb, ds}, __th_5)
	__th_7 := xavGenCross(144, []any{tb, ds, []any{0, 3, 4, 5, 8, 12, 15}}, __th_6)
	__th_8 := xavGenCross(145, []any{[]any{8, 16, 32}, []any{0, 5, 8, 15}, regs16}, __th_7)
	__th_9 := xavGenCross(148, []any{dst, []any{0, 3, 4, 5, 12, 13}, ti, []any{0, 1, 2, 3}, ids}, __th_8)
	__th_10 := xavGenCross(
		150,
		[]any{[]any{0, 8, 4096, 65496, 63424, 2147483647}, []any{-1, -2147483648, 0, 2147483647, 7}},
		__th_9,
	)
	__th_11 := xavGenCross(40, []any{dst, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids}, __th_10)
	__th_12 := xavGenCross(41, []any{[]any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, dst, ids}, __th_11)
	__th_13 := xavGenCross(42, []any{dst, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids}, __th_12)
	__th_14 := xavGenCross(43, []any{[]any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, dst, ids}, __th_13)
	__th_15 := xavGenCross(44, []any{dst, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids}, __th_14)
	__th_16 := xavGenCross(45, []any{[]any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, dst, ids}, __th_15)
	__th_17 := xavGenCross(187, []any{dst, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids}, __th_16)
	__th_18 := xavGenCross(188, []any{[]any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, dst, ids}, __th_17)
	__th_19 := xavGenCross(246, []any{dst, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids}, __th_18)
	__th_20 := xavGenCross(247, []any{dst, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids}, __th_19)
	__th_21 := xavGenCross(248, []any{[]any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, dst, ids}, __th_20)
	__th_22 := xavGenCross(
		190,
		[]any{[]any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, dst, ids, []any{23, 24, 25, 26, 27}},
		__th_21,
	)
	__th_23 := xavGenCross(120, []any{dst, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids}, __th_22)
	__th_24 := xavGenCross(
		196,
		[]any{[]any{0, 7, 8, 15}, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids, []any{0, 1, 2, 3}},
		__th_23,
	)
	__th_25 := xavGenCross(
		197,
		[]any{[]any{0, 7, 8, 15}, []any{0, 4, 5, 12, 13}, []any{1, 5, 12, 15}, ids, []any{0, 1, 2, 3}},
		__th_24,
	)
	__th_26 := xavGenCross(
		210,
		[]any{
			[]any{0, 7, 8, 15},
			[]any{0, 4, 5, 8, 12, 13},
			[]any{0, 1, 5, 8, 12, 13},
			vds,
			[]any{0, 3},
			[]any{0, 1, 2, 3},
		},
		__th_25,
	)
	__th_27 := xavGenCross(
		211,
		[]any{
			[]any{0, 4, 5, 8, 12, 13},
			[]any{0, 1, 5, 8, 12, 13},
			[]any{0, 7, 8, 15},
			vds,
			[]any{0, 3},
			[]any{0, 1, 2, 3},
		},
		__th_26,
	)
	__th_28 := xavGenSseMem(
		151,
		[]any{0, 7, 8, 12, 15},
		[]any{0, 4, 5, 12, 13},
		[]any{0, 16, -16, 256},
		__th_27,
	)
	__th_29 := xavGenRrOps(
		[]any{
			152,
			153,
			154,
			156,
			158,
			159,
			160,
			179,
			181,
			184,
			185,
			192,
			193,
			194,
			195,
			198,
			199,
			200,
			201,
			202,
			203,
			204,
			205,
			206,
			208,
			209,
			240,
			241,
			242,
		},
		[]any{alCons(0, 1), alCons(0, 7), alCons(7, 8), alCons(8, 12), alCons(12, 15), alCons(15, 0)},
		__th_28,
	)
	__th_30 := xavGenCross(239, []any{[]any{0, 7, 8, 15}, []any{0, 7, 8, 15}, []any{0, 1, 2, 3}}, __th_29)
	__th_31 := xavGenCross(
		155,
		[]any{[]any{0, 7, 8, 15}, []any{0, 7, 8, 15}, []any{0, 14, 27, 177, 255}},
		__th_30,
	)
	__th_32 := xavGenCross(
		157,
		[]any{[]any{0, 7, 8, 15}, []any{0, 7, 8, 15}, []any{0, 4, 8, 12, 16, 255}},
		__th_31,
	)
	__th_33 := xavGenCross(161, []any{[]any{0, 7, 8, 15}, []any{0, 7, 8, 15}, []any{0, 7, 8, 15}}, __th_32)
	__th_34 := xavGenCross(162, []any{[]any{0, 7, 8, 15}, []any{0, 7, 8, 15}, []any{0, 7, 8, 15}}, __th_33)
	__th_35 := xavGenCross(163, []any{regs16, regs16}, __th_34)
	__th_36 := xavGenRrOps(
		[]any{164, 165, 166, 167, 168, 169, 170, 173},
		[]any{alCons(0, 1), alCons(0, 7), alCons(7, 8), alCons(8, 12), alCons(12, 15), alCons(15, 0)},
		__th_35,
	)
	__th_37 := xavGenSseMem(
		171,
		[]any{0, 7, 8, 12, 15},
		[]any{0, 4, 5, 12, 13},
		[]any{0, 16, -16, 256},
		__th_36,
	)
	__th_38 := xavGenCross(172, []any{[]any{0, 8, 15}, []any{0, 7, 12}, []any{0, 8, 15}}, __th_37)
	__th_39 := xavGenCross(174, []any{[]any{0, 8, 15}, []any{0, 7, 12}, []any{0, 8, 15}}, __th_38)
	__th_40 := xavGenCross(175, []any{[]any{0, 8, 15}, []any{0, 7, 12}, []any{0, 8, 15}}, __th_39)
	__th_41 := xavGenCross(176, []any{[]any{0, 8, 15}, []any{0, 7, 12}, []any{0, 8, 15}}, __th_40)
	__th_42 := xavGenCross(212, []any{[]any{0, 7, 8, 15}, []any{0, 7, 8, 15}, []any{0, 7, 8, 15}}, __th_41)
	__th_43 := xavGenCross(213, []any{[]any{0, 7, 8, 15}, []any{0, 7, 8, 15}, []any{0, 7, 8, 15}}, __th_42)
	__th_44 := xavGenRrOps(
		[]any{214},
		[]any{
			alCons(0, 1),
			alCons(0, 7),
			alCons(7, 8),
			alCons(8, 12),
			alCons(12, 15),
			alCons(15, 0),
			alCons(9, 9),
		},
		__th_43,
	)
	__th_45 := xavGenFpxOps(__th_44)
	__th_46 := xavGenCross(177, []any{regs16}, __th_45)
	return xavGenCross(178, []any{regs16}, __th_46)
}

// Exercise both REX/VEX extension bits and each VEX.vvvv extension independently.
// local
func xavGenFpxOps(acc []any) []any {
	r := []any{0, 7, 8, 15}
	rr := []any{r, r}
	rrr := []any{r, r, r}
	__th_1 := acc
	__th_2 := xavGenCross(215, rrr, __th_1)
	__th_3 := xavGenCross(216, rrr, __th_2)
	__th_4 := xavGenCross(217, rr, __th_3)
	__th_5 := xavGenCross(218, rr, __th_4)
	__th_6 := xavGenCross(219, rr, __th_5)
	__th_7 := xavGenCross(220, []any{r, []any{0, 8, 15}}, __th_6)
	__th_8 := xavGenCross(221, []any{r, r, []any{0, 136, 221, 255}}, __th_7)
	__th_9 := xavGenCross(222, rr, __th_8)
	__th_10 := xavGenCross(223, []any{r, r, []any{0, 3, 7}}, __th_9)
	__th_11 := xavGenCross(224, rr, __th_10)
	__th_12 := xavGenCross(225, rr, __th_11)
	__th_13 := xavGenCross(226, []any{r, r, []any{0}}, __th_12)
	__th_14 := xavGenCross(235, []any{[]any{0, 3, 7, 8, 11, 15}}, __th_13)
	__th_15 := xavGenCross(236, []any{[]any{0, 3, 7, 8, 11, 15}}, __th_14)
	__th_16 := xavGenCross(238, []any{[]any{0, 3, 6, 7, 8, 11, 15}}, __th_15)
	__th_17 := xavGenCross(249, rrr, __th_16)
	__th_18 := xavGenCross(250, rrr, __th_17)
	__th_19 := xavGenCross(251, rrr, __th_18)
	__th_20 := xavGenCross(252, rrr, __th_19)
	__th_21 := xavGenCross(253, []any{r, r, []any{0, 1, 27, 30, 31, 32, 63, 255}}, __th_20)
	__th_22 := xavGenCross(254, []any{r, r, []any{0, 1, 27, 30, 31, 32, 63, 255}}, __th_21)
	__th_23 := xavGenCross(255, []any{r, r, []any{0, 177, 238, 255}}, __th_22)
	__th_24 := xavGenCross(256, rr, __th_23)
	__th_25 := xavGenCross(257, []any{r, r, r, []any{0, 1}}, __th_24)
	__th_26 := xavGenCross(258, []any{r, r, []any{0, 1}}, __th_25)
	__th_27 := xavGenCross(259, rr, __th_26)
	__th_28 := xavGenCross(260, rr, __th_27)
	__th_29 := xavGenCross(262, []any{r, r, []any{0, 1, 2, 3, 8, 9, 10, 11}}, __th_28)
	__th_30 := xavGenCross(264, rrr, __th_29)
	__th_31 := xavGenCross(265, []any{r, r, []any{0, 1, 7, 31, 63, 128, 255}}, __th_30)
	__th_32 := xavGenCross(268, rrr, __th_31)
	__th_33 := xavGenCross(269, rrr, __th_32)
	__th_34 := xavGenCross(270, []any{r, r, r, []any{0, 1, 2, 14, 17, 30, 31}}, __th_33)
	__th_35 := xavGenCross(271, []any{[]any{0, 4, 5, 7, 8, 12, 13, 15}, r}, __th_34)
	__th_36 := xavGenCross(272, []any{[]any{0, 4, 5, 7, 8, 12, 13, 15}, r}, __th_35)
	return append(
		[]any{
			[]any{227},
			[]any{228},
			[]any{229},
			[]any{230},
			[]any{231},
			[]any{232},
			[]any{233},
			[]any{234},
			[]any{237},
			[]any{243},
			[]any{244},
		},
		__th_36,
	)
}

// Build exhaustive executable IR covering all 172 executable opcodes in 0..179 (excluding data pseudos 46..50 and
// reserved 146, 147, 149) plus indexed-with-displacement forms (40..45, 120, 148).
func xavBuildEncCodeIr() []any {
	ccs := []any{"e", "ne", "l", "le", "g", "ge", "b", "be", "a", "ae", "o", "no", "s", "ns"}
	trickyBases := []any{0, 3, 4, 5, 8, 12, 13, 15}
	trickyIdxs := []any{0, 1, 5, 12, 13, 15}
	disps := []any{0, 1, -1, 127, -128, 128, -129, 65536, -65536}
	movriImms := []any{
		0,
		1,
		-1,
		127,
		-128,
		128,
		2147483647,
		-2147483648,
		4294967295,
		-4294967296,
		1152921504606846975,
		-1152921504606846976,
		-9223372036854775808,
	}
	rrPairs := []any{alCons(0, 1), alCons(3, 4), alCons(5, 12), alCons(8, 13), alCons(14, 15), alCons(15, 0)}
	xPairs := []any{alCons(0, 1), alCons(0, 7), alCons(7, 8), alCons(8, 12), alCons(12, 15), alCons(15, 0)}
	xregs := []any{0, 7, 8, 12, 15}
	mBases := []any{0, 4, 5, 12, 13}
	mDisps := []any{0, 16, -16, 256}
	a := xavPushInsts(nil, 0(".Lstart"), 0("_start"))
	a_2 := xavGenRrPairs(1, rrPairs, a)
	a_3 := xavGenMovMemBases(trickyBases, disps, a_2)
	a_4 := xavGenMovRiImms([]any{0, 3, 4, 5, 8, 12, 13, 15}, movriImms, a_3)
	a_5 := xavGenJccAll(5, ccs, ".Lfar", a_4)
	a_6 := xavPushInsts(a_5, 7(".Lfar"))
	a_7 := xavPushInsts(a_6, 9(".Lfar"))
	a_8 := xavPushInsts(a_7, 0(".Lsh_bwd"))
	a_9 := xavGenJccAll(6, ccs, ".Lsh_fwd", a_8)
	a_10 := xavPushInsts(a_9, 8(".Lsh_fwd"))
	a_11 := xavPushInsts(a_10, 6("e", ".Lsh_bwd"))
	a_12 := xavPushInsts(a_11, 8(".Lsh_bwd"))
	a_13 := xavPushInsts(a_12, 0(".Lsh_fwd"))
	a_14 := xavGenAluriOps(
		[]any{10, 11, 12, 31, 32, 33},
		[]any{0, 4, 5, 8, 12, 15},
		[]any{0, 1, -1, 127, -128, 128, -1000, 100000},
		a_13,
	)
	a_15 := xavGenAluriRegs(13, []any{0, 1, 3, 4, 5, 7, 8, 12, 15}, []any{0, 7, 127, 128, 65535, -1}, a_14)
	a_16 := xavPushInsts(a_15, 15(0, ".Lfar"), 15(12, ".Lfar"), 15(15, ".Lstart"))
	a_17 := xavPushInsts(a_16, 16(0, ".Lfar"), 16(13, ".Lfar"), 16(15, ".Lstart"))
	a_18 := xavPushInsts(a_17, 17(".Lfar", 0), 17(".Lfar", 12), 17(".Lstart", 15))
	a_19 := xavPushInsts(a_18, 180(0, ".Lfar"), 180(7, ".Lfar"), 180(8, ".Lfar"), 180(15, ".Lstart"))
	a_20 := xavPushInsts(a_19, 18(0), 18(5), 18(8), 18(15))
	a_21 := xavPushInsts(a_20, 19(15), 19(8), 19(5), 19(0))
	a_22 := xavPushInsts(a_21, 20(0), 20(7), 20(-128), 20(127), 20(128), 20(100000), 20(-100000))
	a_23 := xavGenRrOps([]any{22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 263}, rrPairs, a_22)
	a_24 := xavGenAluriOps([]any{34, 35, 36}, []any{0, 1, 8, 12, 15}, []any{1, 3, 7, 31, 63}, a_23)
	a_25 := xavPushInsts(a_24, 57(0), 57(12), 58(1), 58(15), 67(8), 67(13))
	a_26 := xavPushInsts(a_25, 38(0, 0, 0), 38(15, 4, 0), 38(8, 5, 0), 38(12, 12, 16), 38(13, 13, 128))
	a_27 := xavPushInsts(a_26, 39(0, 0, 0), 39(4, 0, 4), 39(5, 0, 7), 39(12, 16, 12), 39(13, 128, 15))
	a_28 := xavGenSibAll([]any{0, 4, 5, 12, 13}, trickyIdxs, a_27)
	a_29 := xavGenAlign16Shifts(a_28)
	a_30 := xavGenAlign32ShiftsLoop(1, alCons([]any{191}, a_29))
	a_31 := xavGenAlign64ShiftsLoop(1, alCons([]any{267}, a_30))
	a_32 := xavPushInsts(a_31, 52(), 53(), 54(), 55())
	a_33 := xavGenRrPairs(56, rrPairs, a_32)
	a_34 := xavPushInsts(a_33, 59(0), 59(11), 59(15), 60(2), 60(11), 60(12))
	a_35 := xavPushInsts(
		a_34,
		61(0),
		61(12),
		62(3),
		62(15),
		63(1),
		63(13),
		64(2),
		64(14),
		65(6),
		65(11),
		66(7),
		66(15),
		238(6),
		238(11),
	)
	a_36 := xavPushInsts(a_35, 68(), 75())
	a_37 := xavGenRrOps([]any{69, 78, 139, 189}, rrPairs, a_36)
	a_38 := xavPushInsts(a_37, 70(0, 0), 70(9, 224), 70(15, 65496), 71(0, 0), 71(216, 9), 71(65496, 15))
	a_39 := xavPushInsts(
		a_38,
		72(3, 0, 0),
		72(4, 8, 12),
		72(13, 0, 15),
		73(0, 0, 1),
		73(12, 16, 14),
		73(5, 0, 9),
		74(3, 0, 2),
		74(12, 128, 15),
		74(13, 0, 8),
	)
	a_40 := xavGenCmovAll(ccs, a_39)
	a_41 := xavPushInsts(a_40, 77(0, 3, 8), 77(8, 15, -128), 77(12, 13, 100000))
	a_42 := xavGenRrOps([]any{79, 80, 84, 92, 93}, xPairs, a_41)
	a_43 := xavGenSseMem(81, xregs, mBases, mDisps, a_42)
	a_44 := xavGenRrOps([]any{82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102}, xPairs, a_43)
	a_45 := xavGenSseMem(95, xregs, mBases, mDisps, a_44)
	a_46 := xavGenSseMem(96, xregs, mBases, mDisps, a_45)
	a_47 := xavGenSseMem(97, xregs, mBases, mDisps, a_46)
	a_48 := xavGenSseMem(98, xregs, mBases, mDisps, a_47)
	a_49 := xavPushInsts(a_48, 103(), 104(), 105())
	a_50 := xavGenSseMem(106, xregs, mBases, mDisps, a_49)
	a_51 := xavGenSseMem(107, xregs, mBases, mDisps, a_50)
	a_52 := xavPushInsts(a_51, 108(0, 7, 8), 108(8, 12, 15), 108(15, 0, 12))
	a_53 := xavPushInsts(a_52, 109(0, 7, 8), 109(12, 15, 0), 109(8, 8, 15))
	a_54 := xavPushInsts(a_53, 110(0, 7, 8), 110(8, 12, 15), 110(15, 8, 0), 110(15, 8, 12, 0))
	a_55 := xavGenSseMem(111, xregs, mBases, mDisps, a_54)
	a_56 := xavPushInsts(a_55, 112(0, 7, 0), 112(0, 7, 1), 112(8, 15, 0), 112(15, 12, 1))
	a_57 := xavPushInsts(a_56, 113(0, 0, 0), 113(8, 12, 15), 113(15, 15, 15))
	a_58 := xavGenSseMem(114, xregs, mBases, mDisps, a_57)
	a_59 := xavGenSseMem(115, xregs, mBases, mDisps, a_58)
	a_60 := xavGenRrOps([]any{116, 117, 118, 119, 132, 133}, xPairs, a_59)
	a_61 := xavPushInsts(a_60, 132(4, 0), 132(5, 8), 132(13, 15))
	a_62 := xavPushInsts(a_61, 120(0, 0, 1), 120(15, 4, 5), 120(8, 5, 12), 120(12, 12, 13), 120(14, 13, 15))
	a_63 := xavGenSseMem(121, xregs, mBases, mDisps, a_62)
	a_64 := xavGenSseMem(134, xregs, mBases, mDisps, a_63)
	a_65 := xavGenSseMem(135, xregs, mBases, mDisps, a_64)
	a_66 := xavGenSseMem(261, xregs, mBases, mDisps, a_65)
	a_67 := xavGenSseMem(136, xregs, mBases, mDisps, a_66)
	a_68 := xavGenAluriOps([]any{137}, []any{0, 1, 3, 8, 12, 15}, []any{0, 1, 7, 13, 16, 31}, a_67)
	a_69 := xavGenAluriOps(
		[]any{266},
		[]any{0, 1, 3, 8, 12, 15},
		[]any{-128, -1, 0, 1, 127, 1000, -1000},
		a_68,
	)
	a_70 := xavGenAluriOps([]any{183}, xavIntRange(0, 16, nil), xavIntRange(1, 64, nil), a_69)
	a_71 := xavPushInsts(a_70, 186(0), 186(1), 186(2))
	a_72 := xavPushInsts(a_71, 138(0), 138(1), 138(3), 138(7), 138(8), 138(12), 138(15))
	a_73 := xavPushInsts(
		a_72,
		207(0),
		207(1),
		207(3),
		207(4),
		207(5),
		207(7),
		207(8),
		207(12),
		207(13),
		207(15),
	)
	a_74 := xavGenSseMem(122, xregs, mBases, mDisps, a_73)
	a_75 := xavPushInsts(a_74, 123(0, 7, 8), 123(8, 12, 15), 123(15, 0, 12))
	a_76 := xavPushInsts(a_75, 124(0, 7, 8), 124(12, 15, 0), 124(8, 8, 15))
	a_77 := xavPushInsts(a_76, 125(0, 7, 8), 125(8, 12, 15), 125(15, 8, 0), 125(0, 15, 8, 0))
	a_78 := xavGenSseMem(126, xregs, mBases, mDisps, a_77)
	a_79 := xavGenSseMem(127, xregs, mBases, mDisps, a_78)
	a_80 := xavGenSseMem(128, xregs, mBases, mDisps, a_79)
	a_81 := xavPushInsts(a_80, 129(0, 7, 8), 129(8, 12, 15), 129(15, 0, 12))
	a_82 := xavPushInsts(a_81, 130(0, 7, 8), 130(12, 15, 0), 130(8, 8, 15))
	a_83 := xavPushInsts(a_82, 131(0, 7, 8), 131(8, 12, 15), 131(15, 8, 0))
	a_84 := xavGenR5Ops(ccs, a_83)
	a_85 := xavPushInsts(a_84, 21(), 0(".Lfar"))
	return reverse(a_85)
}

// Build IR for xa-check-enc-sizes covering all 177 active opcodes in 0..179 (adds data pseudos 46..50).
func xavBuildEncAll114Ir() []any {
	var tail []any = []any{
		[]any{50},
		[]any{46, 123456789},
		[]any{47, "_start"},
		[]any{48, "hello_alien"},
		[]any{49, 13},
		[]any{50},
		[]any{51},
	}
	return xavAppendFast(xavBuildEncCodeIr(), tail)
}

// Skip one horizontal whitespace run without constructing a list of individual bytes.
// local
func xavSkipHws(s string, i int64, n int64) int64 {
	if ((i < n) &&
		alTruthy(func() any {
			b := alAt(s, i)
			return ((b == 32) || (b == 9))
		}())) {
		return xavSkipHws(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Preserve existing single spaces and slice only at tabs or runs that actually need normalizing.
// local
func xavCollapseWsLoop(s string, i int64, n int64, start int64, acc XaiStrList) string {
	if (i >= n) {
		if (acc == nil) {
			return s
		} else {
			return bytesConcat(reverse(alCons(alSub(s, start, n), acc)))
		}
	} else {
		b := alAt(s, i)
		if ((b == 32) || (b == 9)) {
			end := xavSkipHws(s, alWrap((i + 1)), n)
			if ((b == 32) && (end == alWrap((i + 1)))) {
				return xavCollapseWsLoop(s, end, n, start, acc)
			} else {
				return xavCollapseWsLoop(s, end, n, end, alCons(" ", alCons(alSub(s, start, i), acc)))
			}
		} else {
			return xavCollapseWsLoop(s, alWrap((i + 1)), n, start, acc)
		}
	}
}

// Trim and normalize horizontal whitespace without changing instruction boundaries or operands.
func xavCollapseWs(s string) string {
	t1 := xavTrim(s)
	return xavCollapseWsLoop(t1, 0, alLen(t1), 0, nil)
}

// Truncate a disassembly line at the first occurrence of a delimiter byte (e.g. '#' or '<').
func xavStripFromChar(s string, chByte int64) string {
	p := bytesFindByte(s, 0, chByte)
	if (p < 0) {
		return s
	} else {
		return alSub(s, 0, p)
	}
}

// Extract the resolved hex target address from an objdump '# <hex>' RIP-relative comment.
func xavExtractCommentAddr(raw string) any {
	h := bytesFindByte(raw, 0, 35)
	if (h < 0) {
		return nil
	} else {
		after := xavTrim(alSub(raw, alWrap((h + 1)), alLen(raw)))
		sp := bytesFindByte(after, 0, 32)
		tok := func() any { if (sp < 0) { return after }; return alSub(after, 0, sp) }()
		return xavParseHex(tok)
	}
}

// Strip objdump comments, symbol tags, extra whitespace, and redundant bare 'rex ' prefixes.
func xavPreCleanDisasm(raw string) string {
	s0 := xavStripFromChar(raw, 35)
	s1 := xavStripFromChar(s0, 60)
	s2 := xavCollapseWs(s1)
	if alTruthy(xavStrStartsWithP(s2, "rex ")) {
		return alSub(s2, 4, alLen(s2))
	} else {
		return s2
	}
}

// Replace [rip+...] / [rip-...] with exact resolved target index TGT#<idx> or offset OFF#<off>!
func xavNormRipExpr(s string, ripTgt any, a2i XaiIntIntMap, baseAddr any) (any, any, any) {
	p0 := stringFind(s, "[rip+", 0)
	p := func() any { if (p0 >= 0) { return p0 }; return stringFind(s, "[rip-", 0) }()
	if (p < 0) {
		return true, s, nil
	} else {
		rb := bytesFindByte(s, p, 93)
		if (rb < 0) {
			return nil, s, "malformed [rip...] operand"
		} else if (ripTgt == nil) {
			return nil, s, alCat("missing resolved target address for RIP-relative insn: ", s)
		} else {
			rep := func() any { if alHas(a2i, ripTgt) { return alCat("[rip->TGT#", alStr(alGet(a2i, ripTgt)), "]") }; return alCat("[rip->OFF#", alStr((ripTgt - baseAddr)), "]") }()
			return true, alCat(alSub(s, 0, p), rep, alSub(s, alWrap((rb + 1)), alLen(s))), nil
		}
	}
}

// Canonicalize 32-bit GPR names to 64-bit names when comparing zero-extending mov-u32 encodings.
func xavReg32To64(r string) string {
	if alEqual(r, "eax") {
		return "rax"
	} else if alEqual(r, "ecx") {
		return "rcx"
	} else if alEqual(r, "edx") {
		return "rdx"
	} else if alEqual(r, "ebx") {
		return "rbx"
	} else if alEqual(r, "esp") {
		return "rsp"
	} else if alEqual(r, "ebp") {
		return "rbp"
	} else if alEqual(r, "esi") {
		return "rsi"
	} else if alEqual(r, "edi") {
		return "rdi"
	} else if alEqual(r, "r8d") {
		return "r8"
	} else if alEqual(r, "r9d") {
		return "r9"
	} else if alEqual(r, "r10d") {
		return "r10"
	} else if alEqual(r, "r11d") {
		return "r11"
	} else if alEqual(r, "r12d") {
		return "r12"
	} else if alEqual(r, "r13d") {
		return "r13"
	} else if alEqual(r, "r14d") {
		return "r14"
	} else if alEqual(r, "r15d") {
		return "r15"
	} else {
		return r
	}
}

// Canonicalize 8-bit GPR names to 64-bit names when comparing short test-imm7 encodings.
func xavReg8To64(r string) string {
	if alEqual(r, "al") {
		return "rax"
	} else if alEqual(r, "cl") {
		return "rcx"
	} else if alEqual(r, "dl") {
		return "rdx"
	} else if alEqual(r, "bl") {
		return "rbx"
	} else if alEqual(r, "spl") {
		return "rsp"
	} else if alEqual(r, "bpl") {
		return "rbp"
	} else if alEqual(r, "sil") {
		return "rsi"
	} else if alEqual(r, "dil") {
		return "rdi"
	} else if alEqual(r, "r8b") {
		return "r8"
	} else if alEqual(r, "r9b") {
		return "r9"
	} else if alEqual(r, "r10b") {
		return "r10"
	} else if alEqual(r, "r11b") {
		return "r11"
	} else if alEqual(r, "r12b") {
		return "r12"
	} else if alEqual(r, "r13b") {
		return "r13"
	} else if alEqual(r, "r14b") {
		return "r14"
	} else if alEqual(r, "r15b") {
		return "r15"
	} else {
		return r
	}
}

// Return true if a disassembled mnemonic is an x86-64 direct jump, call, or conditional branch.
func xavIsBranchMnemP(m string) bool {
	return (alEqual(m, "jmp") ||
		alEqual(m, "call") ||
		alEqual(m, "je") ||
		alEqual(m, "jne") ||
		alEqual(m, "jl") ||
		alEqual(m, "jle") ||
		alEqual(m, "jg") ||
		alEqual(m, "jge") ||
		alEqual(m, "jb") ||
		alEqual(m, "jbe") ||
		alEqual(m, "ja") ||
		alEqual(m, "jae") ||
		alEqual(m, "jo") ||
		alEqual(m, "jno") ||
		alEqual(m, "js") ||
		alEqual(m, "jns"))
}

// Tight NOP filter: match ONLY genuine NOP encodings (never arbitrary "data16 ..." instructions!)
func xavIsNopLineP(s string) bool {
	return (alEqual(s, "nop") ||
		alTruthy(xavStrStartsWithP(s, "nop ")) ||
		alTruthy(xavStrStartsWithP(s, "cs nop")) ||
		alTruthy(xavStrStartsWithP(s, "data16 cs nop")) ||
		alTruthy(xavStrStartsWithP(s, "data16 nop")) ||
		alEqual(s, "data16 xchg ax,ax") ||
		alEqual(s, "xchg ax,ax"))
}

// Canonicalize one objdump Intel-syntax instruction, resolving exact branch and RIP targets to indices.
func xavNormDisasmInsn(raw string, a2i XaiIntIntMap, baseAddr any) (any, any, any) {
	ripTgt := xavExtractCommentAddr(raw)
	s3 := xavPreCleanDisasm(raw)
	s4 := func() any { if alTruthy(xavStrStartsWithP(s3, "movabs ")) { return alCat("mov ", alSub(s3, 7, alLen(s3))) }; return s3 }()
	okR, s5, errR := xavNormRipExpr(s4, ripTgt, a2i, baseAddr)
	if (okR == nil) {
		return nil, s5, errR
	} else {
		sp := bytesFindByte(s5, 0, 32)
		if (sp < 0) {
			return true, s5, nil
		} else {
			mnem := alSub(s5, 0, sp)
			ops := alSub(s5, alWrap((sp + 1)), alLen(s5))
			cm := bytesFindByte(ops, 0, 44)
			if (alTruthy(xavIsBranchMnemP(mnem)) &&
				alTruthy(xavAllHexP(func() any { if alTruthy(xavStrStartsWithP(ops, "0x")) { return alSub(ops, 2, alLen(ops)) }; return ops }()))) {
				btgt := xavParseHex(ops)
				if ((!(btgt == nil)) && alHas(a2i, btgt)) {
					return true, alCat(mnem, " TGT#", alStr(alGet(a2i, btgt))), nil
				} else {
					return nil, s5, alCat("branch/call target address ", ops, " does not land on an instruction boundary")
				}
			} else if ((alEqual(mnem, "shl") || alEqual(mnem, "shr") || alEqual(mnem, "sar") || alEqual(mnem, "ror")) &&
				alTruthy(xavStrEndsWithP(ops, ",1"))) {
				return true, alCat(mnem, " ", alSub(ops, 0, alWrap((alLen(ops) - 2))), ",0x1"), nil
			} else if (alEqual(mnem, "mov") && (cm > 0)) {
				lhs := alSub(ops, 0, cm)
				rhs := alSub(ops, alWrap((cm + 1)), alLen(ops))
				if (alTruthy(xavStrStartsWithP(rhs, "0x")) && (alLen(rhs) <= 10)) {
					return true, alCat("mov ", xavReg32To64(lhs), ",", rhs), nil
				} else {
					return true, s5, nil
				}
			} else if (alEqual(mnem, "test") && (cm > 0)) {
				lhs := alSub(ops, 0, cm)
				rhs := alSub(ops, alWrap((cm + 1)), alLen(ops))
				if alTruthy(xavStrStartsWithP(rhs, "0x")) {
					v := xavParseHex(rhs)
					if ((!(v == nil)) && (v >= 0) && (v <= 127)) {
						return true, alCat("test ", xavReg8To64(lhs), ",", rhs), nil
					} else {
						return true, s5, nil
					}
				} else {
					return true, s5, nil
				}
			} else {
				return true, s5, nil
			}
		}
	}
}

// Pass 1: collect (addr . body) for non-NOP insns, build addr->next-real-idx map, reject "(bad)"!
func xavParseObjdumpP1(lines XaiStrList, curIdx int64, baseAddr any, a2i XaiIntIntMap, acc []struct{ Head int64; Tail string }) (any, any, any, any, any) {
	if (lines == nil) {
		return true, reverse(acc), a2i, baseAddr, nil
	} else {
		ln := alHead(lines)
		tab := bytesFindByte(ln, 0, 9)
		if (tab < 0) {
			return xavParseObjdumpP1(alTail(lines), curIdx, baseAddr, a2i, acc)
		} else {
			pfx := xavTrim(alSub(ln, 0, tab))
			plen := alLen(pfx)
			if ((plen == 0) || (!(alAt(pfx, alWrap((plen - 1))) == 58))) {
				return xavParseObjdumpP1(alTail(lines), curIdx, baseAddr, a2i, acc)
			} else {
				addr := xavParseHex(alSub(pfx, 0, alWrap((plen - 1))))
				body := xavTrim(alSub(ln, alWrap((tab + 1)), alLen(ln)))
				if ((addr == nil) || (alLen(body) == 0)) {
					return xavParseObjdumpP1(alTail(lines), curIdx, baseAddr, a2i, acc)
				} else if alTruthy(xavStrContainsP(body, "(bad)")) {
					return nil, nil, a2i, baseAddr, alCat("illegal/bad x86-64 encoding at ", pfx, " ", body)
				} else {
					base2 := func() any { if (baseAddr == nil) { return addr }; return baseAddr }()
					a2i2 := alPut(a2i, addr, curIdx)
					clean := xavPreCleanDisasm(body)
					if alTruthy(xavIsNopLineP(clean)) {
						return xavParseObjdumpP1(alTail(lines), curIdx, base2, a2i2, acc)
					} else {
						return xavParseObjdumpP1(
							alTail(lines),
							alWrap((curIdx + 1)),
							base2,
							a2i2,
							alCons(alCons(addr, body), acc),
						)
					}
				}
			}
		}
	}
}

// Pass 2: normalize every instruction resolving exact branch & RIP target indices!
func xavParseObjdumpP2(rawList []struct{ Head int64; Tail string }, a2i XaiIntIntMap, baseAddr any, acc XaiStrList) (any, any, any) {
	if (rawList == nil) {
		return true, reverse(acc), nil
	} else {
		body := alTail(alHead(rawList))
		ok, norm, err := xavNormDisasmInsn(body, a2i, baseAddr)
		if (ok == nil) {
			return nil, nil, err
		} else {
			return xavParseObjdumpP2(alTail(rawList), a2i, baseAddr, alCons(norm, acc))
		}
	}
}

// Parse objdump output into normalized instruction list with exact branch/RIP target verification!
// Returns (values ok-p norm-insts err-msg)
func xavParseObjdump(lines XaiStrList) (any, any, any) {
	ok1, rawList, a2i, baseAddr, err1 := xavParseObjdumpP1(lines, 0, nil, map[any]any{}, nil)
	if (ok1 == nil) {
		return nil, nil, err1
	} else {
		return xavParseObjdumpP2(rawList, a2i, baseAddr, nil)
	}
}

// Compare normalized direct-ELF64 and GNU-as disassembly streams 1-to-1 and report the first divergence.
func xavCmpDisasmLoop(xs XaiStrList, ys XaiStrList, idx int64) any {
	if ((xs == nil) && (ys == nil)) {
		return alValues(true, idx, nil)
	} else if ((xs == nil) || (ys == nil)) {
		return alValues(nil, idx, alCat("instruction count mismatch at #", alStr(idx), " (ELF=", func() any { if (xs == nil) { return "<EOF>" }; return alHead(xs) }(), ", GAS=", func() any { if (ys == nil) { return "<EOF>" }; return alHead(ys) }(), ")"))
	} else if (!(alEqual(alHead(xs), alHead(ys)))) {
		return alValues(nil, idx, alCat("disassembly mismatch at #", alStr(idx), ": ELF='", alHead(xs), "' vs GAS='", alHead(ys), "'"))
	} else {
		return xavCmpDisasmLoop(alTail(xs), alTail(ys), alWrap((idx + 1)))
	}
}

// Disassemble an ELF64 binary (handles sectionless Alien ELF64 via PT_LOAD[0] p_filesz!)
// !caps: (!fs-ro !exec)
func xavDisasmElf(objdump string, elfPath string) any {
	return xavBindOk(
		xavFail3,
		(ok1(out1)(
			xavRunCmd([]any{objdump, "-d", "-M", "intel", "--no-show-raw-insn", elfPath}, "objdump ELF"),
			out1,
		))((pok1(ins1, err1))(xavParseObjdump(xavSplitLines(out1)))),
		func() any {
			if (!(ins1 == nil)) {
				return alValues(true, ins1, nil)
			} else {
				raw := readFile(elfPath)
				rlen := alLen(raw)
				if (rlen < 192) {
					return alValues(nil, nil, "ELF binary smaller than 192 bytes")
				} else {
					entry := bytesU64At(raw, 24)
					codeOff := (entry - 4194304)
					codeEnd := bytesU64At(raw, 96)
					if ((codeOff < 176) || (!((codeOff & 31) == 0)) || (codeEnd < codeOff) || (codeEnd > rlen)) {
						return alValues(nil, nil, alCat("invalid ELF entry/PT_LOAD[0] code-off=", alStr(codeOff), " filesz=", alStr(codeEnd)))
					} else {
						return xavBindOk(
							xavFail3,
							(ok2(out2)(
								xavRunCmd(
									[]any{
										objdump,
										"-D",
										"-b",
										"binary",
										"-m",
										"i386:x86-64",
										"-M",
										"intel",
										"--no-show-raw-insn",
										alCat("--start-address=", alStr(codeOff)),
										alCat("--stop-address=", alStr(codeEnd)),
										elfPath,
									},
									"objdump binary ELF",
								),
								out2,
							))(),
							xavParseObjdump(xavSplitLines(out2)),
						)
					}
				}
			}
		}(),
	)
}

// Full Part B encoder cross-checker
// Returns (values ok-p summary-msg)
// Fallback encoder gate returning (values ok msg skip-line) without stdout I/O so workers never interleave output.
// !caps: (!fs !exec)
func xavRunCheckSizesOnlyQuiet(comp string, td string) (any, any, any) {
	pAll := xavPathJoin(td, "enc_all114.ir")
	skipMsg := "[SKIP] encoder ELF64-vs-objdump (and GAS) cross-check: objdump not found"
	writeFile(pAll, xavFmtIrLoop(xavBuildEncAll114Ir(), nil))
	okSz, outSz := xavRunCmd(
	[]any{comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", pAll},
	"xa-check-enc-sizes",
)
	if (okSz == nil) {
		return nil, outSz, skipMsg
	} else {
		sSz := xavTrim(outSz)
		if (!(alTruthy(xavStrContainsP(sSz, "OK:")))) {
			return nil, alCat("xa-check-enc-sizes did not report OK:<N>: ", sSz), skipMsg
		} else {
			return true, alCat("sizes=", sSz, " elf_vs_gas=SKIPPED(objdump not found)"), skipMsg
		}
	}
}

// Compare exact bytes at a fixed ELF offset without depending on a host disassembler.
// local
func xavEncHexAtP(raw string, off int64, hex string, i int64) bool {
	return ((i == alLen(hex)) ||
		alTruthy(func() any {
			want := alWrap((alWrap(alShl(xavHexVal(alAt(hex, i)), 4)) + xavHexVal(alAt(hex, alWrap((i + 1))))))
			return alAnd(
				(alAt(raw, off) == want),
				func() any {
					return xavEncHexAtP(raw, alWrap((off + 1)), hex, alWrap((i + 2)))
				},
			)
		}()))
}

// Pin the compact encodings, including the rel8 cutoffs and the label that blocks TC-store reuse.
// local
// !caps: (!fs !exec)
func xavCheckCompactEncoding(comp string, td string) (bool, string) {
	path := xavPathJoin(td, "enc_compact.elf")
	args := alCat("(((0 \"_start\") (10 0 127) (10 0 128) (34 13 1) (163 0 0) (150 224 0) (0 42) (150 224 0) ", "(7 1) (49 127) (0 1) (5 \"e\" 2) (49 128) (0 2) (49 126) (7 2) ", "(0 3) (49 127) (5 \"ne\" 3) (21)) ((46 1)) 0)")
	ok, msg := xavRunCmd(
	[]any{comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path},
	"compact x86 encoder fixture",
)
	if (ok == nil) {
		return nil, msg
	} else {
		raw := readFile(path)
		if ((alLen(raw) >= 754) &&
			(bytesU64At(raw, 24) == 4194496) &&
			(bytesU64At(raw, 96) == 754) &&
			alTruthy(xavEncHexAtP(raw, 176, "00000000000000000000000000000000", 0)) &&
			alTruthy(xavEncHexAtP(
				raw,
				192,
				alCat("4883f87f483d8000000049d1e531c0", "6548890425e0000000", "6548c70425e000000000000000eb7f"),
				0,
			)) &&
			alTruthy(xavEncHexAtP(raw, 358, "0f8480000000", 0)) &&
			alTruthy(xavEncHexAtP(raw, 618, "eb80", 0)) &&
			alTruthy(xavEncHexAtP(raw, 747, "0f857bffffffc3", 0))) {
			return true, "compact_bytes=OK"
		} else {
			return nil, "compact x86 encoding fixture: text bytes or rel8 cutoffs differ"
		}
	}
}

// Part B encoder cross-checker returning (values ok msg skip-line) for race-free worker execution.
// local
// !caps: (!fs !exec !try)
func xavRunCheckEncVsGasQuiet(comp string, td string) (any, any, any) {
	objdump := xavResolveTool("objdump")
	gas := xavResolveTool("as")
	if (objdump == nil) {
		return xavRunCheckSizesOnlyQuiet(comp, td)
	} else {
		ir114 := xavBuildEncAll114Ir()
		ircode := xavBuildEncCodeIr()
		pAll := xavPathJoin(td, "enc_all114.ir")
		pCode := xavPathJoin(td, "enc_code.ir")
		pElf := xavPathJoin(td, "enc_direct.elf")
		pGas := xavPathJoin(td, "enc_gas.s")
		pObj := xavPathJoin(td, "enc_gas.o")
		writeFile(pAll, xavFmtIrLoop(ir114, nil))
		writeFile(pCode, xavFmtIrLoop(ircode, nil))
		okSz, outSz := xavRunCmd(
	[]any{comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", pAll},
	"xa-check-enc-sizes",
)
		if (okSz == nil) {
			return nil, outSz, nil
		} else {
			sSz := xavTrim(outSz)
			if (!(alTruthy(xavStrContainsP(sSz, "OK:")))) {
				return nil, alCat("xa-check-enc-sizes did not report OK:<N>: ", sSz), nil
			} else {
				okElf, outElf := xavRunCmd(
	[]any{comp, "--call", "xa-assemble-raw-ir-elf", "--aln-file-arg", pCode, "--out-elf", pElf},
	"xa-assemble-raw-ir-elf",
)
				if (okElf == nil) {
					return nil, outElf, nil
				} else {
					okDe, elfIns, errDe := xavDisasmElf(objdump, pElf)
					if (okDe == nil) {
						return nil, errDe, nil
					} else {
						nElf := xavListLen(elfIns)
						if (nElf == 0) {
							return nil, "ELF disassembly produced 0 instructions", nil
						} else if (gas == nil) {
							return true, alCat("sizes=", sSz, " elf_insns=", alStr(nElf), " elf_vs_gas=SKIPPED(as not found)"), "[SKIP] encoder ELF64-vs-GAS cross-check: as not found"
						} else {
							okG, outG := xavRunCmd(
	[]any{comp, "--call", "xa-emit-raw-ir-gas-to", "--aln-file-arg", pCode, "--arg", pGas},
	"xa-emit-raw-ir-gas-to",
)
							if (okG == nil) {
								return nil, outG, nil
							} else {
								okAs, outAs := xavRunCmd([]any{gas, "--64", pGas, "-o", pObj}, "gnu-as")
								if (okAs == nil) {
									return nil, outAs, nil
								} else {
									okDg, outDg := xavRunCmd([]any{objdump, "-d", "-M", "intel", "--no-show-raw-insn", pObj}, "objdump GAS .o")
									if (okDg == nil) {
										return nil, outDg, nil
									} else {
										pokG, gasIns, errG := xavParseObjdump(xavSplitLines(outDg))
										if (pokG == nil) {
											return nil, errG, nil
										} else {
											okCmp, cnt, cerr := xavCmpDisasmLoop(elfIns, gasIns, 0)
											if (okCmp == nil) {
												return nil, cerr, nil
											} else {
												return true, alCat("sizes=", sSz, " elf_vs_gas=", alStr(cnt), "/", alStr(cnt), " exact_match=100%"), nil
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

// Pin every W13-D opcode against independently assembled bytes, including reversed F16C narrow ModRM operands.
// local
// !caps: (!fs !exec)
func xavCheckFpxEncoding(comp string, td string) (bool, string) {
	path := xavPathJoin(td, "enc_fpx.elf")
	args := alCat("(((0 \"_start\") (215 15 8 12) (216 0 15 8) (217 15 8) (218 0 15) (219 8 0) (220 15 8) ", "(221 8 15 136) (222 12 0) (223 15 8 3) (224 0 8) (225 15 8) (226 15 0 0) ", "(110 15 8 12 0) (125 0 15 8 0) (21)) ((46 1)) 0)")
	hex := alCat("c442b9bdfcc4c201bdc066450ff5f866410f60c766440f68c066410f71e708", "450fc6c78866440f6be0450fc2f80366410fdfc0c4427913f8c4c3791dc700c442b9b8fcc4c201b8c0c3")
	ok, msg := xavRunCmd(
	[]any{comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path},
	"numeric SIMD x86 encoder fixture",
)
	if (ok == nil) {
		return nil, msg
	} else {
		raw := readFile(path)
		if ((alLen(raw) >= 255) && alTruthy(xavEncHexAtP(raw, 192, hex, 0))) {
			return true, "fpx_bytes=OK"
		} else {
			return nil, "numeric SIMD x86 fixture: text bytes differ"
		}
	}
}

// Pin every 256-bit AVX/AVX2 integer/compare/movemask & VEX.128 vmovq opcode 249..260, 268..272 against exact VEX bytes.
// local
// !caps: (!fs !exec)
func xavCheckAvx2IntEncoding(comp string, td string) (bool, string) {
	path := xavPathJoin(td, "enc_avx2_int.elf")
	args := alCat("(((0 \"_start\") (249 15 8 12) (250 0 15 8) (251 8 15 0) (252 15 0 8) ", "(253 15 8 30) (254 0 15 32) (255 8 15 177) (256 15 8) ", "(257 15 8 7 1) (258 8 15 1) (259 15 8) (260 8 15) ", "(268 15 8 12) (269 0 15 8) (270 10 4 10 1) (271 13 10) (272 13 10) (21)) ((46 1)) 0)")
	hex := alCat("c4413dfbfcc4c105dbc0c46105f4c0c4417d6cf8c4c10573d01ec4c17d73f720", "c4417d70c7b1c4427d59f8c4633d38ff01c4437d39f801c441f96ef8c441f97ef8", "c4413d64fcc4c10566c0c4415dc2d201c4417c50eac4417d50eac3")
	ok, msg := xavRunCmd(
	[]any{comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path},
	"AVX2 integer x86 encoder fixture",
)
	if (ok == nil) {
		return nil, msg
	} else {
		raw := readFile(path)
		if ((alLen(raw) >= 284) && alTruthy(xavEncHexAtP(raw, 192, hex, 0))) {
			return true, "avx2_int_bytes=OK"
		} else {
			return nil, "AVX2 integer x86 fixture: text bytes differ"
		}
	}
}

// Check exact bytes and code size before disassembly comparison, even on hosts without assembler tools.
// !caps: (!fs !exec !try)
func xavRunCheckEncoderQuiet(comp string, td string) (any, any, any) {
	ok, msg := xavCheckCompactEncoding(comp, td)
	if (ok == nil) {
		return nil, msg, nil
	} else {
		okF, fpxMsg := xavCheckFpxEncoding(comp, td)
		if (okF == nil) {
			return nil, fpxMsg, nil
		} else {
			okA, avxMsg := xavCheckAvx2IntEncoding(comp, td)
			if (okA == nil) {
				return nil, avxMsg, nil
			} else {
				okG, gasMsg, skipMsg := xavRunCheckEncVsGasQuiet(comp, td)
				if alTruthy(okG) {
					return true, alCat(msg, " ", fpxMsg, " ", avxMsg, " ", gasMsg), skipMsg
				} else {
					return nil, gasMsg, skipMsg
				}
			}
		}
	}
}

// Part B driver: verify opcode size predictions, direct ELF64 disassembly, and 1-to-1 ELF64 vs GNU-as parity.
// !caps: (!io !fs !exec !try)
func xavRunCheckEncoder(comp string, td string) (any, any) {
	ok, msg, skipMsg := xavRunCheckEncoderQuiet(comp, td)
	if (!(skipMsg == nil)) {
		print(skipMsg)
	}
	return ok, msg
}

// Print a list of buffered diagnostic lines in canonical order.
// !caps: !io
func xavPrintLines(lines XaiStrList) any {
	if (lines == nil) {
		return nil
	} else {
		print(alHead(lines))
		return xavPrintLines(alTail(lines))
	}
}

// Write the N-22 AIR multi-value `(return-val (values ...))` regression source file into `td` and return its path.
// !caps: !fs
func xavWriteN22Reg(td string) string {
	lp := alCat(td, "/reg_n22.aln")
	_w := writeFile(
		lp,
		alCat("(def throw2 () (return-val (values 10 20)))\n", "(def throw3 () (return-val (values 10 20 30)))\n", "(def throw8 () (return-val (values 1 2 3 4 5 6 7 8)))\n", "(def throw-loop ((i i64) (n i64))\n", "  (if (>= i n)\n", "    (return-val (values i (+ i 1) (+ i 2)))\n", "    (if (= i 3)\n", "      (return-val (values 100 200))\n", "      (throw-loop (+ i 1) n))))\n", "(def throw-arena ((x i64))\n", "  (with-arena\n", "    (let ((xs (list x (+ x 1))))\n", "      (return-val (values (car xs) (car (cdr xs)))))))\n", "(def main ()\n", "  (list\n", "    (mv-let (a b) (catch-return (throw2)) (list a b))\n", "    (mv-let (a b c) (catch-return (throw3)) (list a b c))\n", "    (mv-let (a b c d e f g h) (catch-return (throw8)) (list a b c d e f g h))\n", "    (mv-let (a b) (catch-return (throw-loop 0 5)) (list a b))\n", "    (mv-let (a b c) (catch-return (throw-loop 4 6)) (list a b c))\n", "    (mv-let (a b) (catch-return (throw-arena 41)) (list a b))))\n"),
	)
	return lp
}

// Write the Opus-3 R3 AIR MIR false-positive regression source into `td` and return its path: two case jump tables in
// one loop whose edge-copy trampolines see different register state (one table also has an `xjtd_` default and the
// outer join has no direct arm), and fixnum lengths scaled by non-multiple-of-8 immediates live across allocations.
// Each was reported as an R1 violation before per-table .data jump-table targets, referenced-only `xjta_b_` aliases,
// and immediate-multiplier imul kinds.
// !caps: !fs
func xavWriteR3Reg(td string) string {
	lp := alCat(td, "/reg_r3.aln")
	_w := writeFile(
		lp,
		alCat("(def lp0 (i acc a b)\n", "  (if (<= i 0) acc\n", "    (lp0 (- i 1) (case acc ((2 7) i) (1 (len (list 0 (case b (2 b) (10 a) (5 a) (11 b) (8 a) (6 a) (else b)))))\n", "                   (10 i) (else 0)) a b)))\n", "(def g (y) (cons y y))\n", "(def scaled (x y) (let ((n (* (len x) 3))) (list n (g y))))\n", "(def scaled-neg (x y) (let ((n (* (len x) -7))) (vec n (g y) (g n))))\n", "(def main () (list (lp0 5 1 2 3) (lp0 7 1 6 8) (scaled \"abc\" 2) (scaled-neg (list 1 2) 3)))\n"),
	)
	return lp
}

// Write the tail-call regression source into `td` and return its path: adjacent mutually recursive typed functions,
// an AIR tail call that the x64 backend folds into a conditional tail jcc to another function's entry, MV values
// returned through rt_b_funcall inside with-arena (re-tagged only by the gs:[224]/gs:[216] cmovle clamp), and a
// first-class `xa-try` builtin closure reference (`h.clo.new (sym xa-try)`).
// !caps: !fs
func xavWriteTailfallReg(td string) string {
	lp := alCat(td, "/reg_tailfall.aln")
	_w := writeFile(
		lp,
		alCat("(def tf-even ((n i64)) -> i64 (if (fx= n 0) 1 (tf-odd (fx- n 1))))\n", "(def tf-odd ((n i64)) -> i64 (if (fx= n 0) 0 (tf-even (fx- n 1))))\n", "(def tf-ping ((n i64)) -> i64 (if (= n 0) 0 (tf-pong (- n 1))))\n", "(def tf-pong ((n i64)) -> i64 (tf-ping n))\n", "(def tf-arena (x) (with-arena (funcall (lambda (y) (values (list y) (list y y))) x)))\n", "(def tf-try-clo () (!try !dyn) (let ((f xa-try)) (funcall f (lambda () 42))))\n", "(def main () (!try !dyn) (list (tf-even 10) (tf-odd 7) (tf-ping 5) (mv-let (a b) (tf-arena 3) (list a b)) (tf-try-clo)))\n"),
	)
	return lp
}

