// [Alien pure view (go) | 226 fns, 0 structs | 0 effectful]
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
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
}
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alApply(fn any, args any) any { _ = args; return fn }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// SysV GPR argument mask for a fixed arity `n` (rdi, rsi, rdx, rcx, r8, r9 in order; 6 or more means all six).
// local
func xavAmirArityMask(n int64) int64 {
	__xar_case_k := n
	switch __xar_case_k {
	case 0:
		return 0
	case 1:
		return 128
	case 2:
		return 192
	case 3:
		return 196
	case 4:
		return 198
	case 5:
		return 454
	default:
		return 966
	}
}

// GPRs a direct `rt_*` call or jump reads as arguments (the registers xav-amir-call-prov-err checks), or 0 for a trap.
// rt_tail_guard reads all nine it forwards (xav-amir-check-tg-regs): rdi..r9, the closure environment r10, the guard
// code rax and the target address r11.
// local
func xavAmirRtUseMask(tgt string) int64 {
	if alEqual(tgt, "rt_call_clo") {
		return 196
	} else if alTruthy(xavRtVariadicNameP(tgt)) {
		return 192
	} else if alEqual(tgt, "rt_unwind_return") {
		return 128
	} else if alTruthy(xavTrapLabelP(tgt)) {
		return 0
	} else if alEqual(tgt, "rt_tail_guard") {
		return 4039
	} else if alEqual(tgt, "rt_tail_guard_chk") {
		return 2049
	} else if alEqual(tgt, "rt_x64_wr_slow") {
		return 1024
	} else if alEqual(tgt, "rt_alloc_clo") {
		return 198
	} else {
		return xavAmirArityMask(xavAmirRtArity(tgt))
	}
}

// Locate the `lea-rip r11, lbl` target of a `rt_tail_guard` transfer within the preceding `rem` instructions of
// the same straight-line code, or nil.
// local
func xavAmirTgTarget(imap XaiInstVec, i int64, rem int64) any {
	if ((i < 0) || (rem < 0)) {
		return nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if ((op == 15) && alEqual(xavI1(ins), 11) && stringp(xavI2(ins))) {
			return xavI2(ins)
		} else if ((op == 0) || (op == 9) || (op == 59)) {
			return nil
		} else if (!((xavGprWriteSuperset(ins) & 2048) == 0)) {
			return nil
		} else {
			return xavAmirTgTarget(imap, alWrap((i - 1)), alWrap((rem - 1)))
		}
	}
}

// Proven SysV argument mask of the dynamic closure dispatch through `treg` at `i + 1`: scanning backward within
// straight-line code, `treg` must be last written by the code-pointer load `(2 treg clo 4)`, and `clo` (followed back
// through plain `mov` copies, never otherwise rewritten) must have passed the exact arity guard
// `(2 r clo 12) (10 r K) (5|6 "ne" ...)` whose fallthrough reaches the dispatch, proving `K` (0..6) arguments. The
// guard may also test a register copied to or from `clo` before it (xav-amir-clo-chk-scan), across a label the scanned
// path alone enters (xav-amir-lbl-pred-idx), or via the frame slot `clo` was reloaded from (xav-amir-clo-slot-scan).
// Anything else (no guard, no branch, another register, a call, or a label another path may enter on the way) fails
// closed to all six (966).
// local
func xavAmirCloArityMask(imap XaiInstVec, i int64, treg int64) int64 {
	return xavAmirCloTgtScan(imap, i, 24, treg)
}

// Find the code-pointer load `(2 treg clo 4)` that last wrote `treg`, then look for `clo`'s arity guard.
// local
func xavAmirCloTgtScan(imap XaiInstVec, i int64, rem int64, treg int64) int64 {
	if ((i < 0) || (rem < 0)) {
		return 966
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if ((op == 0) || (op == 9) || (op == 59)) {
			return 966
		} else if ((xavGprWriteSuperset(ins) & xavBitm(treg)) == 0) {
			return xavAmirCloTgtScan(imap, alWrap((i - 1)), alWrap((rem - 1)), treg)
		} else if ((op == 2) &&
			alEqual(xavI1(ins), treg) &&
			alEqual(xavI3(ins), 4) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(!(xavI2(ins) == treg))) {
			return xavAmirCloChkScan(imap, alWrap((i - 1)), alWrap((rem - 1)), 2, xavI2(ins), -1, 0)
		} else {
			return 966
		}
	}
}

// The exact arity guard `(2 r x 12) (10 r K) (5|6 "ne" ...)` ending at `i`: `(x . K)`, `x` the closure register whose
// arity field is tested and `K` its proven argument count (0..6), or nil. Callers check the loaded `r` themselves.
// local
func xavAmirCloGuardAt(imap XaiInstVec, i int64) any {
	ins := alAt(imap, i)
	if ((i >= 2) && ((alHead(ins) == 5) || (alHead(ins) == 6)) && alEqual(xavI1(ins), "ne")) {
		cmp := alAt(imap, alWrap((i - 1)))
		ld := alAt(imap, alWrap((i - 2)))
		if ((alHead(cmp) == 10) &&
			(alHead(ld) == 2) &&
			alEqual(xavI1(cmp), xavI1(ld)) &&
			alEqual(xavI3(ld), 12) &&
			alTruthy(fixnump(xavI2(ld))) &&
			alTruthy(fixnump(xavI2(cmp))) &&
			(xavI2(cmp) >= 0) &&
			(xavI2(cmp) <= 6)) {
			return alCons(xavI2(ld), xavI2(cmp))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when `ins` never continues at the next instruction: a jmp, ret, jmp-r or call of a non-returning trap (the
// transfers xav-block-succs gives no fallthrough edge).
// local
func xavAmirNoFallP(ins []any) bool {
	op := alHead(ins)
	return ((op == 7) ||
		(op == 8) ||
		(op == 21) ||
		(op == 60) ||
		((op == 9) && alTruthy(xavTrapLabelP(xavI1(ins)))))
}

// Number of operands in `xs` that may name the numeric label `lbl`: a number equal to it, its key string `key` (which
// xav-lbl-key resolves to the same label), or a nested list.
// local
func xavAmirLblOpndRefs(xs []any, lbl int64, key string, acc int64) int64 {
	if (!pairp(xs)) {
		return acc
	} else if (pairp(alHead(xs)) || (numberp(alHead(xs)) && (alHead(xs) == lbl)) || alEqual(alHead(xs), key)) {
		return xavAmirLblOpndRefs(alTail(xs), lbl, key, alWrap((acc + 1)))
	} else {
		return xavAmirLblOpndRefs(alTail(xs), lbl, key, acc)
	}
}

// References to the numeric label `lbl` (key `key`, defined at `def-i`) in `imap[j..n)`: `(values count branch-idx
// jmp-r-p)`, with every operand outside the definition that may name it counted (xav-amir-lbl-opnd-refs), `branch-idx`
// a direct jcc or jmp targeting the number itself (-1 when none), and `jmp-r-p` true once the function has an
// indirect jump (whose jump-table metadata may name `lbl`). It stops early at a second reference or an indirect jump.
// local
func xavAmirLblRefs(imap XaiInstVec, j int64, n int64, defI int64, lbl int64, key string, cnt int64, bi int64, jr bool) (int64, int64, bool) {
	if ((j >= n) || alTruthy(jr) || (cnt > 1)) {
		return cnt, bi, jr
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		k := func() any { if (j == defI) { return 0 }; return xavAmirLblOpndRefs(alTail(ins), lbl, key, 0) }()
		tgt := func() any {
			if ((op == 5) || (op == 6)) {
				return xavI2(ins)
			} else if ((op == 7) || (op == 8)) {
				return xavI1(ins)
			} else {
				return nil
			}
		}()
		return xavAmirLblRefs(
			imap,
			alWrap((j + 1)),
			n,
			defI,
			lbl,
			key,
			alWrap((cnt + k)),
			func() any { if ((k == 1) && alEqual(tgt, lbl)) { return j }; return bi }(),
			(op == 60),
		)
	}
}

// Largest function, in MIR instructions, whose labels a closure scan may cross: each crossing rescans the whole
// function (xav-amir-lbl-refs), so larger functions keep the fail-closed mask instead of a quadratic cost.
// local
func xavAmirLblCrossMax() int64 {
	return 4096
}

// Index a backward closure scan continues at from the numeric label `(0 L)` at `i`, when the scanned path is the only
// one into it: `i - 1` when nothing names L and the previous instruction falls into it, or `p - 1` when the only
// reference is the direct jcc or jmp at `p` (its taken edge reaches L, so a guard ending at `p` proves nothing) and the
// previous instruction never falls through (xav-amir-no-fall-p). Any other reference (a second branch, a catch
// handler's lea-rip, a data word), an indirect jump anywhere in the function, a string label or a function longer
// than xav-amir-lbl-cross-max gives -1.
// local
func xavAmirLblPredIdx(imap XaiInstVec, i int64) int64 {
	lbl := xavI1(alAt(imap, i))
	if ((i < 1) || (!alTruthy(fixnump(lbl))) || (alLen(imap) > xavAmirLblCrossMax())) {
		return -1
	} else {
		cnt, bi, jr := xavAmirLblRefs(imap, 0, alLen(imap), i, lbl, xavLblKey(lbl), 0, -1, nil)
		nofall := xavAmirNoFallP(alAt(imap, alWrap((i - 1))))
		if alTruthy(jr) {
			return -1
		} else if ((cnt == 0) && (!alTruthy(nofall))) {
			return alWrap((i - 1))
		} else if ((cnt == 1) && (bi >= 1) && alTruthy(nofall)) {
			return alWrap((bi - 1))
		} else {
			return -1
		}
	}
}

// Look backward for the arity guard of closure register `clo`, following plain `mov clo, src` copies to `src`; any
// other write to `clo` or a call fails closed (966), and so does a label unless the scanned path is the only one into
// it (xav-amir-lbl-pred-idx; at most `nx` more labels). A guard on another register `x` stays pending (`px` with
// arity `pk`; `px` -1 when none) and proves `pk` when the nearest earlier write to `clo` or `x` is the copy
// `mov clo, x` or `mov x, clo`, so `x` held the closure at the guard (any other write to `x` drops it). A reload
// `(2 clo 5 off)` from a frame slot continues with that slot's guards (xav-amir-clo-slot-scan).
// local
func xavAmirCloChkScan(imap XaiInstVec, i int64, rem int64, nx int64, clo int64, px int64, pk int64) int64 {
	if ((i < 2) || (rem < 0)) {
		return 966
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		w := xavGprWriteSuperset(ins)
		g := xavAmirCloGuardAt(imap, i)
		if (op == 0) {
			p := func() any { if (nx > 0) { return xavAmirLblPredIdx(imap, i) }; return -1 }()
			if (p < 0) {
				return 966
			} else {
				return xavAmirCloChkScan(imap, p, alWrap((rem - 1)), alWrap((nx - 1)), clo, px, pk)
			}
		} else if ((op == 9) || (op == 59)) {
			return 966
		} else if ((px >= 0) &&
			(op == 1) &&
			((alEqual(xavI1(ins), clo) && alEqual(xavI2(ins), px)) ||
				(alEqual(xavI1(ins), px) && alEqual(xavI2(ins), clo)))) {
			return xavAmirArityMask(pk)
		} else if (pairp(g) && alEqual(alHead(g), clo) && (!(alEqual(xavI1(alAt(imap, alWrap((i - 2)))), clo)))) {
			return xavAmirArityMask(alTail(g))
		} else if (pairp(g) &&
			(!(alEqual(alHead(g), clo))) &&
			(!(alEqual(xavI1(alAt(imap, alWrap((i - 2)))), clo)))) {
			return xavAmirCloChkScan(imap, alWrap((i - 3)), alWrap((rem - 3)), nx, clo, alHead(g), alTail(g))
		} else if ((w & xavBitm(clo)) == 0) {
			return xavAmirCloChkScan(
				imap,
				alWrap((i - 1)),
				alWrap((rem - 1)),
				nx,
				clo,
				func() any { if ((px >= 0) && (!((w & xavBitm(px)) == 0))) { return -1 }; return px }(),
				pk,
			)
		} else if ((op == 1) && alEqual(xavI1(ins), clo) && alTruthy(fixnump(xavI2(ins)))) {
			return xavAmirCloChkScan(
				imap,
				alWrap((i - 1)),
				alWrap((rem - 1)),
				nx,
				xavI2(ins),
				func() any { if alEqual(xavI2(ins), px) { return -1 }; return px }(),
				pk,
			)
		} else if ((op == 2) &&
			alEqual(xavI1(ins), clo) &&
			alEqual(xavI2(ins), 5) &&
			alTruthy(fixnump(xavI3(ins)))) {
			return xavAmirCloSlotScan(imap, alWrap((i - 1)), alWrap((rem - 1)), xavI3(ins), -1, 0)
		} else {
			return 966
		}
	}
}

// True when `ins` may write the 8-byte frame slot `[rbp + off]`: a store to an overlapping rbp offset, any store
// through another base or a SIB address (a frame address can escape into a register), a `push r` or `push imm`
// (xav-amir-mem-info classes neither as a store, and after a `pop` or an rsp adjustment `[rsp - 8]` may be the slot),
// a string move or syscall, or any write to rbp, which moves the slot (MIR rejects such writes on its own). A call
// writes its return address below rsp: it writes every GPR in xav-gpr-write-superset, rbp included.
// local
func xavAmirMayWriteSlotP(ins []any, off int64) bool {
	op := alHead(ins)
	return ((op == 18) ||
		(op == 20) ||
		(op == 53) ||
		(op == 54) ||
		(op == 55) ||
		(op == 243) ||
		(op == 244) ||
		(op == 72) ||
		(op == 73) ||
		(op == 74) ||
		(!((xavGprWriteSuperset(ins) & 32) == 0)) ||
		alTruthy(func() any {
			mk, b, d, w := xavAmirMemInfo(ins)
			return ((mk == 7) ||
				(((mk == 3) || (mk == 4) || (mk == 5)) &&
					((!(alEqual(b, 5))) ||
						(!alTruthy(fixnump(d))) ||
						(!alTruthy(fixnump(w))) ||
						((d < alWrap((off + 8))) && (off < alWrap((d + w)))))))
		}()))
}

// Look backward for the arity guard of the closure held in frame slot `[rbp + off]` while nothing between the guard
// or save and the dispatch's reload may write the slot (xav-amir-may-write-slot-p); a call, label or non-fallthrough
// transfer fails closed (966). Accepts a guard on a reload `(2 y 5 off)` of the same slot (directly or with
// intervening non-clobbering instructions), a save-then-check pattern where `(3 5 off x)` saved `x` before an arity
// guard on `x` (tracked as pending `px`/`pk`, killed on any write to `px`, and followed back through plain `mov`
// copies), or a guard-then-save where `(3 5 off y)` is reached with no pending guard (handing off straight-line to
// xav-amir-clo-chk-scan on `y`).
// local
func xavAmirCloSlotScan(imap XaiInstVec, i int64, rem int64, off int64, px int64, pk int64) int64 {
	if ((i < 0) || (rem < 0) || ((px < 0) && (i < 2))) {
		return 966
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		w := xavGprWriteSuperset(ins)
		g := xavAmirCloGuardAt(imap, i)
		if ((op == 0) || (op == 9) || (op == 59) || alTruthy(xavAmirNoFallP(ins))) {
			return 966
		} else if ((px >= 0) &&
			(((op == 3) && alEqual(xavI1(ins), 5) && alEqual(xavI2(ins), off) && alEqual(xavI3(ins), px)) ||
				((op == 2) && alEqual(xavI1(ins), px) && alEqual(xavI2(ins), 5) && alEqual(xavI3(ins), off)))) {
			return xavAmirArityMask(pk)
		} else if (pairp(g) &&
			(!(alEqual(alHead(g), 5))) &&
			(!(alTruthy(xavAmirMayWriteSlotP(alAt(imap, alWrap((i - 2))), off))))) {
			if ((i >= 3) &&
				(alHead(alAt(imap, alWrap((i - 3)))) == 2) &&
				alEqual(xavI1(alAt(imap, alWrap((i - 3)))), alHead(g)) &&
				alEqual(xavI2(alAt(imap, alWrap((i - 3)))), 5) &&
				alEqual(xavI3(alAt(imap, alWrap((i - 3)))), off)) {
				return xavAmirArityMask(alTail(g))
			} else {
				return xavAmirCloSlotScan(imap, alWrap((i - 3)), alWrap((rem - 3)), off, alHead(g), alTail(g))
			}
		} else if ((px < 0) &&
			(op == 3) &&
			alEqual(xavI1(ins), 5) &&
			alEqual(xavI2(ins), off) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(!(alEqual(xavI3(ins), 5)))) {
			return xavAmirCloChkScan(imap, alWrap((i - 1)), alWrap((rem - 1)), 0, xavI3(ins), -1, 0)
		} else if alTruthy(xavAmirMayWriteSlotP(ins, off)) {
			return 966
		} else if ((px >= 0) &&
			(op == 1) &&
			alEqual(xavI1(ins), px) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(!(alEqual(xavI2(ins), 5)))) {
			return xavAmirCloSlotScan(imap, alWrap((i - 1)), alWrap((rem - 1)), off, xavI2(ins), pk)
		} else {
			return xavAmirCloSlotScan(
				imap,
				alWrap((i - 1)),
				alWrap((rem - 1)),
				off,
				func() any { if ((px >= 0) && (!((w & xavBitm(px)) == 0))) { return -1 }; return px }(),
				pk,
			)
		}
	}
}

// True when block `[idx, end)` is a trap-only leaf: it touches no memory and no stack (no load, store, lea, push,
// pop or string move) and ends in a non-returning trap transfer, so frame spills feeding only it are dead.
// local
func xavAmirTrapLeafBlkP(imap XaiInstVec, idx int64, end int64, sawTrap bool) bool {
	if (idx >= end) {
		return sawTrap
	} else {
		ins := alAt(imap, idx)
		op := alHead(ins)
		if (((op == 9) || (op == 7) || (op == 8)) && alTruthy(xavTrapLabelP(xavI1(ins)))) {
			return xavAmirTrapLeafBlkP(imap, alWrap((idx + 1)), end, true)
		} else if ((op == 9) ||
			(op == 59) ||
			(op == 60) ||
			(op == 21) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 14) ||
			(op == 18) ||
			(op == 19) ||
			(op == 20) ||
			(op == 53) ||
			(op == 54) ||
			(op == 55) ||
			(op == 243) ||
			(op == 244) ||
			(op == 148)) {
			return nil
		} else if ((op == 1) && (alEqual(xavI2(ins), 4) || alEqual(xavI2(ins), 5))) {
			return nil
		} else if alTruthy(func() any {
			mk, _, _, _ := xavAmirMemInfo(ins)
			return (!(mk == 0))
		}()) {
			return nil
		} else {
			return xavAmirTrapLeafBlkP(imap, alWrap((idx + 1)), end, sawTrap)
		}
	}
}

// Scan backward before a `ret` at `i + 1` within straight-line code for the explicit publication `(4 11 K)
// (71 216 11)` or `(150 216 K)` plus a `(71 224 r)` marker with no intervening call, label, branch, syscall or
// `(150 224 0)`: the proven count 2..4, or 1 when unproven. The count must come from the gs:[216] write closest to
// the `ret`, so any other gs:[216] or gs:[224] immediate write, a second gs:[216] write, or an r11 rewrite between
// `(4 11 K)` and `(71 216 11)` fails closed to 1.
// local
func xavAmirRetMvKLoop(imap XaiInstVec, i int64, rem int64, has224 bool, saw216 bool, k int64) int64 {
	if ((i < 0) || (rem < 0) || (alTruthy(has224) && (k >= 2))) {
		if (alTruthy(has224) && (k >= 2)) {
			if (k > 4) {
				return 4
			} else {
				return k
			}
		} else {
			return 1
		}
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		gsOff := func() any { if ((op == 71) || (op == 150)) { return xavI1(ins) }; return -1 }()
		if ((op == 0) ||
			(op == 9) ||
			(op == 59) ||
			(op == 53) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 21) ||
			(op == 60)) {
			return 1
		} else if ((op == 71) && alEqual(gsOff, 224)) {
			return xavAmirRetMvKLoop(imap, alWrap((i - 1)), alWrap((rem - 1)), true, saw216, k)
		} else if (((op == 150) && alEqual(gsOff, 224)) ||
			(alEqual(gsOff, 216) && (alTruthy(saw216) || (k >= 2)))) {
			return 1
		} else if ((op == 71) && alEqual(gsOff, 216)) {
			if alEqual(xavI2(ins), 11) {
				return xavAmirRetMvKLoop(imap, alWrap((i - 1)), alWrap((rem - 1)), has224, true, k)
			} else {
				return 1
			}
		} else if ((op == 150) && alEqual(gsOff, 216)) {
			iv := xavI2(ins)
			if (alTruthy(fixnump(iv)) && (iv >= 2) && (iv <= 8)) {
				return xavAmirRetMvKLoop(imap, alWrap((i - 1)), alWrap((rem - 1)), has224, nil, iv)
			} else {
				return 1
			}
		} else if (alTruthy(saw216) && (op == 4) && alEqual(xavI1(ins), 11)) {
			iv := xavI2(ins)
			if (alTruthy(fixnump(iv)) && (iv >= 2) && (iv <= 8)) {
				return xavAmirRetMvKLoop(imap, alWrap((i - 1)), alWrap((rem - 1)), has224, nil, iv)
			} else {
				return 1
			}
		} else if (alTruthy(saw216) && (!((xavGprWriteSuperset(ins) & 2048) == 0))) {
			return 1
		} else {
			return xavAmirRetMvKLoop(imap, alWrap((i - 1)), alWrap((rem - 1)), has224, saw216, k)
		}
	}
}

// Uses of a direct, conditional or indirect transfer `ins` at `idx` for xav-amir-blk-arg-sum:
// `(values use-mask def-mask callee)`, `callee` a user target string whose live-on-entry mask also flows in, or nil.
// local
func xavAmirXferArgUse(imap XaiInstVec, ins []any, idx int64, isJtbl bool) (int64, int64, any) {
	op := alHead(ins)
	tgt := func() any { if ((op == 5) || (op == 6)) { return xavI2(ins) }; return xavI1(ins) }()
	callP := ((op == 9) || (op == 59))
	if ((op == 59) || (op == 60)) {
		return (xavBitm(tgt) | func() any { if ((op == 60) && alTruthy(isJtbl)) { return 0 }; return (1024 | xavAmirCloArityMask(imap, alWrap((idx - 1)), tgt)) }()), func() any { if alTruthy(callP) { return 263 }; return 0 }(), nil
	} else if alEqual(tgt, "rt_tail_guard") {
		rtgt := xavAmirTgTarget(imap, alWrap((idx - 1)), 12)
		if (alEqual(rtgt, "rt_b_apply") || alEqual(rtgt, "rt_b_funcall")) {
			return 2241, 0, nil
		} else if (stringp(rtgt) && (!(alTruthy(stringEqAt(rtgt, 0, "rt_"))))) {
			return 2049, 0, rtgt
		} else {
			return (3073 | xavAmirCloArityMask(imap, alWrap((idx - 1)), 11)), 0, nil
		}
	} else if (stringp(tgt) && alTruthy(stringEqAt(tgt, 0, "rt_"))) {
		return func() any { if ((!alTruthy(callP)) && alEqual(tgt, "rt_x64_wr_slow")) { return (1024 | 263) }; return xavAmirRtUseMask(tgt) }(), func() any {
			if (!alTruthy(callP)) {
				return 0
			} else if alEqual(tgt, "rt_x64_wr_slow") {
				return 1024
			} else if (alEqual(tgt, "rt_b_funcall") || alEqual(tgt, "rt_b_apply") || alEqual(tgt, "rt_call_clo")) {
				return 263
			} else {
				return 1
			}
		}(), nil
	} else if stringp(tgt) {
		return 0, func() any { if alTruthy(callP) { return 263 }; return 0 }(), tgt
	} else {
		return 966, func() any { if alTruthy(callP) { return 263 }; return 0 }(), nil
	}
}

// True when `imap[i..n)` is a pure x86-64 epilogue restore tail ending in `mov rsp, rbp; pop rbp; ret`.
// local
func xavAmirIsrEpiTailP(imap XaiInstVec, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alEqual(ins, []any{1, 4, 5}) &&
			(alWrap((i + 2)) < n) &&
			alEqual(alAt(imap, alWrap((i + 1))), []any{19, 5}) &&
			alEqual(alAt(imap, alWrap((i + 2))), []any{21})) {
			return true
		} else if ((op == 2) && alEqual(xavI2(ins), 5)) {
			return xavAmirIsrEpiTailP(imap, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// True when `imap[i..save-idx)` consists solely of contiguous prologue saves `(3 5 off r)` to negative slots distinct
// from `slot`.
// local
func xavAmirIsrProSavesP(imap XaiInstVec, i int64, saveIdx int64, slot int64) bool {
	if (i >= saveIdx) {
		return true
	} else {
		ins := alAt(imap, i)
		return ((alHead(ins) == 3) &&
			alEqual(xavI1(ins), 5) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) <= -16) &&
			(!(xavI2(ins) == slot)) &&
			alTruthy(xavAmirIsrProSavesP(imap, alWrap((i + 1)), saveIdx, slot)))
	}
}

// True when `imap[0..save-idx)` matches the exact uncounted ISR prologue: entry label(s) `(0 lbl)`, `push rbp`,
// `mov rbp, rsp`, `push tag`, `sub rsp, frame` covering `[rbp + slot]`, and contiguous prologue saves.
// local
func xavAmirIsrProOkP(imap XaiInstVec, i int64, saveIdx int64, slot int64) bool {
	if ((slot > -16) || (!((slot & 7) == 0))) {
		return nil
	} else if ((i < saveIdx) && (alHead(alAt(imap, i)) == 0)) {
		return xavAmirIsrProOkP(imap, alWrap((i + 1)), saveIdx, slot)
	} else if ((i == 0) || (alWrap((saveIdx - i)) < 4)) {
		return nil
	} else {
		i0 := alAt(imap, i)
		i1 := alAt(imap, alWrap((i + 1)))
		i2 := alAt(imap, alWrap((i + 2)))
		i3 := alAt(imap, alWrap((i + 3)))
		return (alEqual(i0, []any{18, 5}) &&
			alEqual(i1, []any{1, 5, 4}) &&
			(alHead(i2) == 20) &&
			alTruthy(fixnump(xavI1(i2))) &&
			(alHead(i3) == 12) &&
			alEqual(xavI1(i3), 4) &&
			alTruthy(fixnump(xavI2(i3))) &&
			(xavI2(i3) >= alWrap((alWrap((0 - slot)) - 8))) &&
			alTruthy(xavAmirIsrProSavesP(imap, alWrap((i + 4)), saveIdx, slot)))
	}
}

// True when `op` is a modelled zero-GPR-mask x86-64 MIR op that touches neither `rsp`/`rbp` nor stack memory.
// local
func xavAmirIsrZeroRwOkP(op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 9, 21, 46, 47, 48, 49, 50, 51, 75, 105, 186, 191:
		return true
	default:
		return nil
	}
}

// True when `imap[i..n)` after an exact ISR prologue save at `save-idx` never escapes `rbp` or aliases `[rbp + slot]`
// via `rsp`, never runs stack/TLS/string/syscall/indirect/unmodelled ops, only accesses `[rbp + slot]` via epilogue
// reloads into `reg`, and sees at least one such epilogue reload (`seen-reload`). Only sound for the 8 caller-saved
// GPRs (mask 4038), never `rax`.
// local
func xavAmirIsrSlotOkP(imap XaiInstVec, i int64, n int64, saveIdx int64, slot int64, reg int64, seenReload bool) bool {
	if (i >= n) {
		return seenReload
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if ((op == 70) ||
			(op == 71) ||
			(op == 150) ||
			(op == 18) ||
			(op == 20) ||
			(op == 53) ||
			(op == 54) ||
			(op == 55) ||
			(op == 243) ||
			(op == 244) ||
			(op == 59) ||
			(op == 60) ||
			(op == 103) ||
			(op == 104)) {
			return nil
		} else if (op == 19) {
			return (alEqual(ins, []any{19, 5}) &&
				(i > 0) &&
				alEqual(alAt(imap, alWrap((i - 1))), []any{1, 4, 5}) &&
				(alWrap((i + 1)) < n) &&
				alEqual(alAt(imap, alWrap((i + 1))), []any{21}) &&
				alTruthy(xavAmirIsrSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload)))
		} else if alEqual(ins, []any{1, 4, 5}) {
			return ((alWrap((i + 2)) < n) &&
				alEqual(alAt(imap, alWrap((i + 1))), []any{19, 5}) &&
				alEqual(alAt(imap, alWrap((i + 2))), []any{21}) &&
				alTruthy(xavAmirIsrSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload)))
		} else if ((op == 2) && alEqual(xavI2(ins), 5) && alTruthy(fixnump(xavI3(ins)))) {
			o := xavI3(ins)
			if ((o < alWrap((slot + 8))) && (alWrap((o + 8)) > slot)) {
				return ((o == slot) &&
					alEqual(xavI1(ins), reg) &&
					alTruthy(xavAmirIsrEpiTailP(imap, alWrap((i + 1)), n)) &&
					alTruthy(xavAmirIsrSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, true)))
			} else {
				return xavAmirIsrSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload)
			}
		} else if ((op == 3) && alEqual(xavI1(ins), 5) && alTruthy(fixnump(xavI2(ins)))) {
			o := xavI2(ins)
			if ((o < alWrap((slot + 8))) && (alWrap((o + 8)) > slot)) {
				return nil
			} else {
				return xavAmirIsrSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload)
			}
		} else if alTruthy(xavAmirIsrZeroRwOkP(op)) {
			return xavAmirIsrSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload)
		} else {
			rm, wm, xr, xw := xavAmirRwMasks(ins)
			if ((!(((rm | wm) & 48) == 0)) || ((rm == 0) && (wm == 0) && (xr == 0) && (xw == 0))) {
				return nil
			} else {
				return xavAmirIsrSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload)
			}
		}
	}
}

// True when `imap[i]` (not the save at `si`) cannot observe the frame slot `[rbp + off]` that the save parks register
// `r` in: it reads no rsp/rbp, or is an exact reload `(2 r 5 off)`, an 8-byte rbp load or store missing the slot whose
// stored value is no frame register, a frame setup before the save, the epilogue pair `mov rsp, rbp; pop rbp` directly
// followed by an exit (xav-amir-tsv-exit-p, so no instruction of the function runs on the caller's rbp), a push of
// another register or an immediate, `sub rsp, imm` with `imm >= 0`, or the stack-guard compare. A lea or copy of
// rsp/rbp, an rsp-based or other rbp access, any other pop or `mov rsp, rbp` (which may read the frame or let a push
// land on the frame header), `add rsp` and string or system ops fail closed. So no frame address escapes, rsp never
// climbs back into the frame, and an access through any other register (SIB forms included) misses the frame.
// local
func xavAmirTsvInsOkP(imap XaiInstVec, i int64, si int64, off int64, r int64, lmap XaiStrIntMap) bool {
	ins := alAt(imap, i)
	op := alHead(ins)
	n := alLen(imap)
	if ((op == 53) ||
		(op == 54) ||
		(op == 55) ||
		(op == 243) ||
		(op == 244) ||
		(op == 72) ||
		(op == 73) ||
		(op == 74)) {
		return nil
	} else if alEqual(ins, []any{1, 4, 5}) {
		return ((alWrap((i + 2)) < n) &&
			alEqual(alAt(imap, alWrap((i + 1))), []any{19, 5}) &&
			alTruthy(xavAmirTsvExitP(alAt(imap, alWrap((i + 2))), lmap)))
	} else if alEqual(ins, []any{19, 5}) {
		return ((i > 0) &&
			(alWrap((i + 1)) < n) &&
			alEqual(alAt(imap, alWrap((i - 1))), []any{1, 4, 5}) &&
			alTruthy(xavAmirTsvExitP(alAt(imap, alWrap((i + 1))), lmap)))
	} else if (op == 19) {
		return nil
	} else if (alEqual(ins, []any{18, 5}) || alEqual(ins, []any{1, 5, 4})) {
		return (i < si)
	} else if (op == 18) {
		return (alTruthy(fixnump(xavI1(ins))) && (!(xavI1(ins) == 4)) && (!(xavI1(ins) == 5)))
	} else if (op == 20) {
		return true
	} else if ((op == 12) && alEqual(xavI1(ins), 4) && alTruthy(fixnump(xavI2(ins)))) {
		return (xavI2(ins) >= 0)
	} else if ((op == 22) &&
		alEqual(xavI1(ins), 4) &&
		alTruthy(fixnump(xavI2(ins))) &&
		(!(xavI2(ins) == 4)) &&
		(!(xavI2(ins) == 5))) {
		return true
	} else if (((op == 2) || (op == 3) || (op == 142)) &&
		alEqual(xavAmirTsvMop(op, 2, ins), 5) &&
		alTruthy(fixnump(xavAmirTsvMop(op, 3, ins)))) {
		o := xavAmirTsvMop(op, 3, ins)
		if ((op == 2) && alEqual(xavI1(ins), r) && (o == off)) {
			return true
		} else if ((o < alWrap((off + 8))) && (off < alWrap((o + 8)))) {
			return nil
		} else if (op == 2) {
			return (alTruthy(fixnump(xavI1(ins))) && (!(xavI1(ins) == 4)) && (!(xavI1(ins) == 5)))
		} else if (op == 3) {
			return (alTruthy(fixnump(xavI3(ins))) && (!(xavI3(ins) == 4)) && (!(xavI3(ins) == 5)))
		} else {
			return true
		}
	} else {
		rm, wm, _, _ := xavAmirRwMasks(ins)
		return (((rm | wm) & 48) == 0)
	}
}

// The base (`k = 2`) or offset (`k = 3`) operand of a load `(2 dst base off)` or a store `(3 base off src)` or
// `(142 base off imm)`.
// local
func xavAmirTsvMop(op int64, k int64, ins []any) any {
	if (op == 2) {
		if (k == 2) {
			return xavI2(ins)
		} else {
			return xavI3(ins)
		}
	} else if (k == 2) {
		return xavI1(ins)
	} else {
		return xavI2(ins)
	}
}

// True when every instruction of `imap[i..n)` but the save at `si` passes xav-amir-tsv-ins-ok-p.
// local
func xavAmirTsvSlotOkP(imap XaiInstVec, i int64, n int64, si int64, off int64, r int64, lmap XaiStrIntMap) bool {
	if (i >= n) {
		return true
	} else if ((i == si) || alTruthy(xavAmirTsvInsOkP(imap, i, si, off, r, lmap))) {
		return xavAmirTsvSlotOkP(imap, alWrap((i + 1)), n, si, off, r, lmap)
	} else {
		return nil
	}
}

// True when `ins` leaves the function at once: `ret`, or a direct jump to a label this function does not define
// (`lmap`, xav-amir-tsv-lbl-idx): a tail call, a runtime tail transfer or a trap.
// local
func xavAmirTsvExitP(ins []any, lmap XaiStrIntMap) bool {
	return (alEqual(ins, []any{21}) ||
		((alHead(ins) == 7) && stringp(xavI1(ins)) && (!(alHas(lmap, xavLblKey(xavI1(ins)))))))
}

// True when transfer `ins` may continue inside this function: a direct jump, conditional jump or call to one of its
// own labels (`lmap`; a target that is no label name fails closed too), an indirect call or jump, or a jump table.
// local
func xavAmirTsvLocalXferP(ins []any, lmap XaiStrIntMap) bool {
	op := alHead(ins)
	tgt := func() any {
		if ((op == 5) || (op == 6)) {
			return xavI2(ins)
		} else if ((op == 7) || (op == 8) || (op == 9)) {
			return xavI1(ins)
		} else {
			return nil
		}
	}()
	if ((op == 59) || (op == 60)) {
		return true
	} else if (!((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9))) {
		return nil
	} else if (!(stringp(tgt) || alTruthy(fixnump(tgt)))) {
		return true
	} else {
		return alHas(lmap, xavLblKey(tgt))
	}
}

// Index of the frame setup `mov rbp, rsp` that a temporary save at `si` relies on, or -1: the only `(1 5 4)` before
// `si`, directly after `push rbp`, with no label between the entry and it and no transfer before it that may continue
// inside the function (xav-amir-tsv-local-xfer-p). Every path then runs that setup before any later instruction, and
// xav-amir-tsv-ins-ok-p keeps rbp fixed until an epilogue that leaves at once, so every instruction after it reads the
// function's own frame; an exact reload counts only there (an unframed path would read the caller's frame instead).
// local
func xavAmirTsvFrameIdx(imap XaiInstVec, i int64, si int64, lmap XaiStrIntMap, fs int64) int64 {
	if (i >= si) {
		return fs
	} else {
		ins := alAt(imap, i)
		if alEqual(ins, []any{1, 5, 4}) {
			if ((fs < 0) && (i >= 2) && alEqual(alAt(imap, alWrap((i - 1))), []any{18, 5})) {
				return xavAmirTsvFrameIdx(imap, alWrap((i + 1)), si, lmap, i)
			} else {
				return -1
			}
		} else if (fs >= 0) {
			return xavAmirTsvFrameIdx(imap, alWrap((i + 1)), si, lmap, fs)
		} else if ((alHead(ins) == 0) || alTruthy(xavAmirTsvLocalXferP(ins, lmap))) {
			return -1
		} else {
			return xavAmirTsvFrameIdx(imap, alWrap((i + 1)), si, lmap, fs)
		}
	}
}

// The GC slot count a frame header value `v` (a push-i or `(142 5 -8 v)` immediate) makes a collection scan, folded into
// `hi`: `v` itself in 1..65535 (rt_gc_run scans `[rbp - 8*(v+1), rbp - 8)`), 6 for a no-heap-regs header (its save
// slots `[rbp - 8q]`, q 2..6, are what rt_restore_heap_regs reloads r12/r13 from), `hi` for any other value (no scan),
// and -1 for an operand that is no fixnum.
// local
func xavAmirTsvHdrHi(v any, hi int64) int64 {
	if (!alTruthy(fixnump(v))) {
		return -1
	} else if (alShr(v, 8) == 5921370) {
		if (hi > 6) {
			return hi
		} else {
			return 6
		}
	} else if ((v > 0) && (v < 65536) && (v > hi)) {
		return v
	} else {
		return hi
	}
}

// True when the push-i at `i` may be a frame header push: no push lies between it and the nearest earlier label or
// `mov rbp, rsp`. A framed path has rsp <= rbp, so after any push this push-i writes at or below `[rbp-16]`: the
// per-function check takes only a push-i made with rsp = rbp as the header, refuses a register push there, and refuses
// any later push onto `[rbp-8, rbp)`.
// local
func xavAmirTsvHdrPosP(imap XaiInstVec, i int64) bool {
	if (i < 1) {
		return true
	} else {
		ins := alAt(imap, alWrap((i - 1)))
		op := alHead(ins)
		if ((op == 0) || alEqual(ins, []any{1, 5, 4})) {
			return true
		} else if ((op == 18) || (op == 20)) {
			return nil
		} else {
			return xavAmirTsvHdrPosP(imap, alWrap((i - 1)))
		}
	}
}

// Largest GC slot count the frame header `[rbp-8]` of `imap[i..n)` may hold while a collection scans the frame, from
// `hi` (the declared meta-ngc) up: every push-i that may be a header push (xav-amir-tsv-hdr-pos-p) and every
// running-count store `(142 5 -8 c)` (xav-amir-tsv-hdr-hi). Any other store that may write the header bytes
// `[rbp-8, rbp)` (a register store, a misaligned or partial count store) gives -1, so the scanned window is unbounded.
// local
func xavAmirTsvGcHi(imap XaiInstVec, i int64, n int64, hi int64) int64 {
	if ((i >= n) || (hi < 0)) {
		return hi
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		return xavAmirTsvGcHi(
			imap,
			alWrap((i + 1)),
			n,
			func() any {
				if (op == 20) {
					if alTruthy(xavAmirTsvHdrPosP(imap, i)) {
						return xavAmirTsvHdrHi(xavI1(ins), hi)
					} else {
						return hi
					}
				} else if (!(((op == 3) || (op == 142)) && alEqual(xavI1(ins), 5))) {
					return hi
				} else if (!alTruthy(fixnump(xavI2(ins)))) {
					return -1
				} else if ((xavI2(ins) <= -16) || (xavI2(ins) >= 0)) {
					return hi
				} else if ((op == 142) && (xavI2(ins) == -8)) {
					return xavAmirTsvHdrHi(xavI3(ins), hi)
				} else {
					return -1
				}
			}(),
		)
	}
}

// True when direct `gs:` store `ins` (op 71 or 150) may write the multi-value count gs:[216] or marker gs:[224]: its
// 8 bytes overlap gs:[216..232) or its offset is no fixnum, but the marker clear `(150 224 0)`.
// local
func xavAmirTsvGsMvP(ins []any) bool {
	return (((alHead(ins) == 71) || (alHead(ins) == 150)) &&
		(!(alEqual(ins, []any{150, 224, 0}))) &&
		alTruthy(func() any {
			o := xavI1(ins)
			return ((!alTruthy(fixnump(o))) || ((o < 232) && (alWrap((o + 8)) > 216)))
		}()))
}

// True when `ins` loads the thread-context base gs:[0] (op 70 at offset 0, or at an offset that is no fixnum): the only
// source of the exact TC pointer through which unprivileged code may store into gs:[216..264) (xav-tc-writable-p).
// local
func xavAmirTsvTcbP(ins []any) bool {
	return ((alHead(ins) == 70) &&
		alTruthy(func() any {
			o := xavI2(ins)
			return ((!alTruthy(fixnump(o))) || (o == 0))
		}()))
}

// Multi-value exposure of `imap[i..n)` for xav-amir-tsv-dead-p, folded into `acc`: bits 0..15 the registers besides
// rax a `ret` may return, rdx/rcx/r8 (mask 262) when the function may write the multi-value count gs:[216] or marker
// gs:[224] (a direct `gs:` store there, xav-amir-tsv-gs-mv-p, or a load of the TC base, xav-amir-tsv-tcb-p, through
// which any store may reach `[tcb+216]`), since the per-function check of a published return (xav-amir-ret-prov-err)
// trusts those registers as the values its caller reads; bit 16 (65536) when the function loads the TC base.
// local
func xavAmirTsvRetMask(imap XaiInstVec, i int64, n int64, acc int64) int64 {
	if ((i >= n) || (acc == 65798)) {
		return acc
	} else {
		ins := alAt(imap, i)
		return xavAmirTsvRetMask(
			imap,
			alWrap((i + 1)),
			n,
			func() any {
				if alTruthy(xavAmirTsvTcbP(ins)) {
					return 65798
				} else if alTruthy(xavAmirTsvGsMvP(ins)) {
					return (acc | 262)
				} else {
					return acc
				}
			}(),
		)
	}
}

// True when `ins` may store into the multi-value words gs:[216..232) of a function of multi-value exposure `rret`
// (xav-amir-tsv-ret-mask): a direct `gs:` store there, or, when the function loads the TC base (bit 16), any memory
// store whose base is not rsp or rbp (a TC pointer reaches `[tcb+216]` through a copy, an `add` or any register).
// local
func xavAmirTsvMvStoreP(ins []any, rret int64) bool {
	return (alTruthy(xavAmirTsvGsMvP(ins)) ||
		((!((rret & 65536) == 0)) &&
			alTruthy(func() any {
				mk, base, _, _ := xavAmirMemInfo(ins)
				return (((mk == 3) || (mk == 4) || (mk == 5) || (mk == 7)) &&
					(!(alEqual(base, 4))) &&
					(!(alEqual(base, 5))))
			}())))
}

// Map of every local label key of `imap[i..n)` to its instruction index.
// local
func xavAmirTsvLblIdx(imap XaiInstVec, i int64, n int64, m XaiStrIntMap) XaiStrIntMap {
	if (i >= n) {
		return m
	} else {
		ins := alAt(imap, i)
		return xavAmirTsvLblIdx(
			imap,
			alWrap((i + 1)),
			n,
			func() any { if (alHead(ins) == 0) { return alPut(m, xavLblKey(xavI1(ins)), i) }; return m }(),
		)
	}
}

// True when GPR bit `rb` is dead on every path from `i`: each path fully rewrites it (never cmov, setcc or another
// partial write) or ends in `ud2`, a `ret` that returns no register of `rret` (xav-amir-tsv-ret-mask), or a runtime
// tail transfer whose xav-amir-rt-use-mask omits it, before any read. A store that may write the multi-value count or
// marker (xav-amir-tsv-mv-store-p) reads rdx/rcx/r8, a runtime call its argument mask and leaves `rb` as it was; a user
// call or transfer, an indirect one, a jump table, any transfer to rt_unwind_return (which hands the unwind target the
// multi-value registers too), an unknown label or running out of `fuel` fails closed. Labels already walked (`seen`)
// count as covered, which closes loops. Returns `(values dead seen fuel)`.
// local
func xavAmirTsvDeadP(imap XaiInstVec, n int64, lmap XaiStrIntMap, rb int64, rret int64, i int64, seen XaiIntSet, fuel int64) (bool, XaiIntSet, int64) {
	if ((i >= n) || (fuel <= 0)) {
		return nil, seen, 0
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (op == 0) {
			if alHas(seen, i) {
				return true, seen, fuel
			} else {
				return xavAmirTsvDeadP(
					imap,
					n,
					lmap,
					rb,
					rret,
					alWrap((i + 1)),
					alPut(seen, i, true),
					alWrap((fuel - 1)),
				)
			}
		} else if (op == 21) {
			return (((rret & 65535) & rb) == 0), seen, fuel
		} else if (op == 75) {
			return true, seen, fuel
		} else if ((op == 5) || (op == 7) || (op == 9)) {
			return xavAmirTsvDeadXfer(imap, n, lmap, rb, rret, i, ins, op, seen, fuel)
		} else if ((op == 6) || (op == 8) || (op == 59) || (op == 60)) {
			return nil, seen, fuel
		} else {
			rm, wm, _, _ := xavAmirRwMasks(ins)
			rm1 := func() any { if alTruthy(xavAmirTsvMvStoreP(ins, rret)) { return (rm | 262) }; return rm }()
			if (!((rm1 & rb) == 0)) {
				return nil, seen, fuel
			} else if ((!((wm & rb) == 0)) &&
				(!((op == 76) || (op == 140) || (op == 78) || (op == 139) || (op == 53)))) {
				return true, seen, fuel
			} else {
				return xavAmirTsvDeadP(imap, n, lmap, rb, rret, alWrap((i + 1)), seen, alWrap((fuel - 1)))
			}
		}
	}
}

// xav-amir-tsv-dead-p step for a direct call `(9 tgt)`, jump `(7 tgt)` or conditional jump `(5 cc tgt)` at `i`.
// local
func xavAmirTsvDeadXfer(imap XaiInstVec, n int64, lmap XaiStrIntMap, rb int64, rret int64, i int64, ins []any, op int64, seen XaiIntSet, fuel int64) (bool, XaiIntSet, int64) {
	tgt := func() any { if (op == 5) { return xavI2(ins) }; return xavI1(ins) }()
	li := func() any { if ((!(op == 9)) && (stringp(tgt) || alTruthy(fixnump(tgt)))) { return alMapGetOr(lmap, xavLblKey(tgt), -1) }; return -1 }()
	if ((li >= 0) && (op == 7)) {
		return xavAmirTsvDeadP(imap, n, lmap, rb, rret, li, seen, alWrap((fuel - 1)))
	} else if (li >= 0) {
		ok, s2, f2 := xavAmirTsvDeadP(imap, n, lmap, rb, rret, li, seen, alWrap((fuel - 1)))
		if alTruthy(ok) {
			return xavAmirTsvDeadP(imap, n, lmap, rb, rret, alWrap((i + 1)), s2, f2)
		} else {
			return nil, s2, f2
		}
	} else if (!(stringp(tgt) && alTruthy(stringEqAt(tgt, 0, "rt_")))) {
		return nil, seen, fuel
	} else if alEqual(tgt, "rt_unwind_return") {
		return nil, seen, fuel
	} else if (!((xavAmirRtUseMask(tgt) & rb) == 0)) {
		return nil, seen, fuel
	} else if ((op == 7) && alEqual(tgt, "rt_x64_wr_slow")) {
		return nil, seen, fuel
	} else if (op == 7) {
		return true, seen, fuel
	} else {
		return xavAmirTsvDeadP(imap, n, lmap, rb, rret, alWrap((i + 1)), seen, alWrap((fuel - 1)))
	}
}

// True when `imap[i..n)` has an exact reload `(2 r 5 off)` (or `seen` one already) and every one leaves `r` dead
// (xav-amir-tsv-dead-p, `ret` returning the registers of `rret`).
// local
func xavAmirTsvReloadsDeadP(imap XaiInstVec, i int64, n int64, off int64, r int64, lmap XaiStrIntMap, rret int64, seen bool) bool {
	if (i >= n) {
		return seen
	} else if alTruthy(func() any {
		ins := alAt(imap, i)
		return ((alHead(ins) == 2) &&
			alEqual(xavI1(ins), r) &&
			alEqual(xavI2(ins), 5) &&
			alEqual(xavI3(ins), off))
	}()) {
		ok, _, _ := xavAmirTsvDeadP(imap, n, lmap, xavBitm(r), rret, alWrap((i + 1)), map[any]any{}, 16384)
		return (alTruthy(ok) &&
			alTruthy(xavAmirTsvReloadsDeadP(imap, alWrap((i + 1)), n, off, r, lmap, rret, true)))
	} else {
		return xavAmirTsvReloadsDeadP(imap, alWrap((i + 1)), n, off, r, lmap, rret, seen)
	}
}

// True when the spill `(3 5 off r)` at `si` of caller-saved `r` only parks r for reloads that leave r dead: the slot is
// an aligned frame word below every GC slot a collection may scan (xav-amir-tsv-gc-hi from the declared `ngc`, so the
// parked word, which may be any caller's dead, frame or thread-context value, is never a root), nothing else can
// observe `[rbp + off]` (xav-amir-tsv-slot-ok-p), at least one exact reload exists after the frame setup
// (xav-amir-tsv-frame-idx, so it reads the function's own slot), and r is dead after every such reload, so the parked
// value reaches no use and the spill reads nothing that matters, in whichever block it sits. The x86-64 RA emits such a
// temporary save around a hoisted computation (the `lib/sat_gen.aln` `shuffle` loop preheader parks rcx in `[rbp-80]`
// below its 5 GC slots, just after the stack-guard block), and counting it as a read made a tail caller's dead,
// clobbered rcx an argument.
// local
func xavAmirTsvSaveP(imap XaiInstVec, si int64, off int64, r int64, ngc int64) bool {
	n := alLen(imap)
	hi := xavAmirTsvGcHi(imap, 0, n, ngc)
	return ((hi >= 0) &&
		((off & 7) == 0) &&
		(off <= alWrap((-8 * alWrap((hi + 2))))) &&
		alTruthy(func() any {
			lmap := xavAmirTsvLblIdx(imap, 0, n, map[any]any{})
			fs := xavAmirTsvFrameIdx(imap, 1, si, lmap, -1)
			return alAnd(
				(fs >= 0),
				func() any {
					return alAnd(
						xavAmirTsvSlotOkP(imap, 0, n, si, off, r, lmap),
						func() any {
							return xavAmirTsvReloadsDeadP(
								imap,
								alWrap((fs + 1)),
								n,
								off,
								r,
								lmap,
								xavAmirTsvRetMask(imap, 0, n, 0),
								nil,
							)
						},
					)
				},
			)
		}()))
}

// Summarize block `[idx, end)` for conservative live-on-entry GPR reads (mask 53199: every GPR but rsp/rbp/r12/r13):
// `(values use-mask def-mask user-callees)` where each user callee is `(tgt . avail)`, `avail` the registers the
// block has not yet defined at the transfer. Only full writes define a register (cmov, setcc, bsf/bsr, partial and
// implicit writes never do), and so do the two pairs that never read their destination: setcc + movzx and bsf/bsr +
// cmove (xav-amir-bsx-cmove-p); a frame spill feeding a trap-only leaf successor (`trap-succ`), a pure ISR prologue
// callee-save restored only in epilogue tails, or a spill whose reloads all leave the register dead
// (xav-amir-tsv-save-p) is no use. A multi-value count store `(71 216 r)` or `(150 216 K)` uses the
// rdx/rcx/r8 registers its count returns (all three when the count is not an adjacent constant), since a caller reads
// them as values after the call.
// local
func xavAmirBlkArgSum(imap XaiInstVec, idx int64, end int64, l2b XaiStrIntMap, isJtbl bool, trapSucc bool, entryP bool, ngc int64, used int64, defd int64, callees []any) (any, any, any) {
	if (idx >= end) {
		return used, defd, callees
	} else {
		ins := alAt(imap, idx)
		op := alHead(ins)
		avail := (53199 & (defd ^ 65535))
		__xar_case_k := op
		switch __xar_case_k {
		case 5, 6, 7, 8:
			if alHas(l2b, xavLblKey(func() any { if ((op == 5) || (op == 6)) { return xavI2(ins) }; return xavI1(ins) }())) {
				return xavAmirBlkArgSum(
					imap,
					alWrap((idx + 1)),
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
				)
			} else {
				return xavAmirBlkArgXfer(
					imap,
					ins,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		case 9, 59, 60:
			return xavAmirBlkArgXfer(
				imap,
				ins,
				idx,
				end,
				l2b,
				isJtbl,
				trapSucc,
				entryP,
				ngc,
				used,
				defd,
				callees,
				avail,
			)
		case 21:
			return xavAmirBlkArgSum(
				imap,
				alWrap((idx + 1)),
				end,
				l2b,
				isJtbl,
				trapSucc,
				entryP,
				ngc,
				(used | (1 & avail)),
				defd,
				callees,
			)
		case 18:
			if ((alWrap((idx + 20)) == end) && alTruthy(xavAmirCatchArenaUnwindP(imap, idx, end))) {
				return (used | (512 & avail)), defd, callees
			} else {
				return xavAmirBlkArgPlain(
					imap,
					ins,
					op,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		case 4:
			if ((alWrap((idx + 11)) == end) && alTruthy(xavAmirCatchRetTailP(imap, idx, end))) {
				k := xavI2(ins)
				rm := func() any {
					if (k >= 4) {
						return 902
					} else if (k == 3) {
						return 646
					} else {
						return 644
					}
				}()
				return (used | (rm & avail)), defd, callees
			} else {
				return xavAmirBlkArgPlain(
					imap,
					ins,
					op,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		case 71:
			if alEqual(xavI1(ins), 216) {
				r := xavI2(ins)
				prv := func() any { if (idx > 0) { return alAt(imap, alWrap((idx - 1))) }; return nil }()
				k := func() any { if (pairp(prv) && (alHead(prv) == 4) && alEqual(xavI1(prv), r) && alTruthy(fixnump(xavI2(prv)))) { return xavI2(prv) }; return 4 }()
				rm := (xavBitm(r) | xavAmirMvNeedMask(k))
				return xavAmirBlkArgSum(
					imap,
					alWrap((idx + 1)),
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					(used | (rm & avail)),
					defd,
					callees,
				)
			} else {
				return xavAmirBlkArgPlain(
					imap,
					ins,
					op,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		case 150:
			if alEqual(xavI1(ins), 216) {
				iv := xavI2(ins)
				rm := xavAmirMvNeedMask(func() any { if alTruthy(fixnump(iv)) { return iv }; return 4 }())
				return xavAmirBlkArgSum(
					imap,
					alWrap((idx + 1)),
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					(used | (rm & avail)),
					defd,
					callees,
				)
			} else {
				return xavAmirBlkArgPlain(
					imap,
					ins,
					op,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		case 140:
			if ((alWrap((idx + 1)) < end) && alTruthy(xavAmirSetccZextP(alAt(imap, alWrap((idx + 1))), ins))) {
				return xavAmirBlkArgSum(
					imap,
					alWrap((idx + 2)),
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					(defd | (xavBitm(xavI2(ins)) & 53199)),
					callees,
				)
			} else {
				return xavAmirBlkArgPlain(
					imap,
					ins,
					op,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		case 78, 139:
			if ((alWrap((idx + 1)) < end) && alTruthy(xavAmirBsxCmoveP(alAt(imap, alWrap((idx + 1))), ins))) {
				rm := (xavBitm(xavI2(ins)) | xavBitm(nth(3, alAt(imap, alWrap((idx + 1))))))
				return xavAmirBlkArgSum(
					imap,
					alWrap((idx + 2)),
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					(used | (rm & avail)),
					(defd | (xavBitm(xavI1(ins)) & 53199)),
					callees,
				)
			} else {
				return xavAmirBlkArgPlain(
					imap,
					ins,
					op,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		case 3:
			if (alEqual(xavI1(ins), 5) &&
				(alTruthy(trapSucc) ||
					(alTruthy(fixnump(xavI2(ins))) &&
						alTruthy(fixnump(xavI3(ins))) &&
						(!((xavBitm(xavI3(ins)) & 4038) == 0)) &&
						((alTruthy(entryP) &&
								alTruthy(xavAmirIsrProOkP(imap, 0, idx, xavI2(ins))) &&
								alTruthy(xavAmirIsrSlotOkP(imap, alWrap((idx + 1)), alLen(imap), idx, xavI2(ins), xavI3(ins), nil))) ||
							((!((xavBitm(xavI3(ins)) & avail) == 0)) &&
								alTruthy(xavAmirTsvSaveP(imap, idx, xavI2(ins), xavI3(ins), ngc))))))) {
				return xavAmirBlkArgSum(
					imap,
					alWrap((idx + 1)),
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
				)
			} else {
				return xavAmirBlkArgPlain(
					imap,
					ins,
					op,
					idx,
					end,
					l2b,
					isJtbl,
					trapSucc,
					entryP,
					ngc,
					used,
					defd,
					callees,
					avail,
				)
			}
		default:
			return xavAmirBlkArgPlain(
				imap,
				ins,
				op,
				idx,
				end,
				l2b,
				isJtbl,
				trapSucc,
				entryP,
				ngc,
				used,
				defd,
				callees,
				avail,
			)
		}
	}
}

// xav-amir-blk-arg-sum step for a non-local transfer (xav-amir-xfer-arg-use): its argument uses, return-register
// definitions and user callee edge.
// local
func xavAmirBlkArgXfer(imap XaiInstVec, ins []any, idx int64, end int64, l2b XaiStrIntMap, isJtbl bool, trapSucc bool, entryP bool, ngc int64, used int64, defd int64, callees []any, avail int64) any {
	rm, dm, callee := xavAmirXferArgUse(imap, ins, idx, isJtbl)
	return xavAmirBlkArgSum(
		imap,
		alWrap((idx + 1)),
		end,
		l2b,
		isJtbl,
		trapSucc,
		entryP,
		ngc,
		(used | (rm & avail)),
		(defd | (dm & 53199)),
		func() any { if (callee == nil) { return callees }; return alCons(alCons(callee, avail), callees) }(),
	)
}

// xav-amir-blk-arg-sum step for any other instruction: its GPR reads are uses, and only a full write (never cmov,
// setcc, bsf/bsr or syscall) defines its destination.
// local
func xavAmirBlkArgPlain(imap XaiInstVec, ins []any, op int64, idx int64, end int64, l2b XaiStrIntMap, isJtbl bool, trapSucc bool, entryP bool, ngc int64, used int64, defd int64, callees []any, avail int64) any {
	rm, wm, _, _ := xavAmirRwMasks(ins)
	fullW := (!((op == 76) || (op == 140) || (op == 78) || (op == 139) || (op == 53)))
	return xavAmirBlkArgSum(
		imap,
		alWrap((idx + 1)),
		end,
		l2b,
		isJtbl,
		trapSucc,
		entryP,
		ngc,
		(used | (rm & avail)),
		func() any { if alTruthy(fullW) { return (defd | (wm & 53199)) }; return defd }(),
		callees,
	)
}

// Summarize every block `b` in `[b, nb)` of one MIR function into `!vec` slot `b` = `(vec use-mask def-mask succs callees)`.
// local
// !unique: acc: (!vec any)
func xavAmirFnArgBlks(b int64, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string, ngc int64, hasJtbl bool, jtblMap XaiJtblMap, acc []any, acyc bool, cl []any) (any, any, any, any) {
	if (b >= nb) {
		return true, acc, acyc, cl
	} else {
		succs, isJtbl, err, _ := xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jtblMap)
		if (!(err == nil)) {
			return xavAmirFnArgBlks(
				alWrap((b + 1)),
				nb,
				bmap,
				imap,
				llist,
				l2b,
				fnName,
				ngc,
				hasJtbl,
				jtblMap,
				alPut(acc, b, []any{53199, 0, nil, nil}),
				acyc,
				cl,
			)
		} else {
			br := alAt(bmap, b)
			trapSucc := alAnd(
				pairp(succs),
				func() any {
					return alAnd(
						(alTail(succs) == nil),
						func() any {
							return func() any {
								sbr := alAt(bmap, alHead(succs))
								return xavAmirTrapLeafBlkP(imap, alHead(sbr), alTail(sbr), nil)
							}()
						},
					)
				},
			)
			u, d, cs := xavAmirBlkArgSum(imap, alHead(br), alTail(br), l2b, isJtbl, trapSucc, (b == 0), ngc, 0, 0, nil)
			return xavAmirFnArgBlks(
				alWrap((b + 1)),
				nb,
				bmap,
				imap,
				llist,
				l2b,
				fnName,
				ngc,
				hasJtbl,
				jtblMap,
				alPut(acc, b, []any{u, d, succs, cs}),
				alAnd(acyc, func() any { return xavAmirSuccsAfterP(succs, b) }),
				func() any {
					cl1 := func() any { if (cs == nil) { return cl }; return xavAmirCsTgts(cs, cl) }()
					if alTruthy(xavAmirHasBlkP(succs, 0)) {
						return alCons(fnName, cl1)
					} else {
						return cl1
					}
				}(),
			)
		}
	}
}

// True when block id `k` is in `succs`.
// local
func xavAmirHasBlkP(succs XaiIntList, k int64) bool {
	if (succs == nil) {
		return nil
	} else if (alHead(succs) == k) {
		return true
	} else {
		return xavAmirHasBlkP(alTail(succs), k)
	}
}

// True when every successor block id in `succs` is greater than `b` (no back edge or self loop).
// local
func xavAmirSuccsAfterP(succs XaiIntList, b int64) bool {
	if (succs == nil) {
		return true
	} else if (alHead(succs) <= b) {
		return nil
	} else {
		return xavAmirSuccsAfterP(alTail(succs), b)
	}
}

// Live-on-entry mask of block 0 under the current callee masks using a flat `!i64-vec` (slot `nb` = changed flag).
// local
func xavAmirFnLiveIn(nb int64, bsum []any, masks XaiStrIntMap, acyc bool) int64 {
	if (nb <= 0) {
		return 0
	} else if alTruthy(acyc) {
		return alVecRef(xavAmirFnLivenessPass(alWrap((nb - 1)), nb, bsum, masks, i64VecMake(alWrap((nb + 1)), 0)), 0)
	} else {
		return xavAmirFnLivenessFix(nb, bsum, masks, i64VecMake(alWrap((nb + 1)), 0), alWrap((24 + nb)))
	}
}

// Union the live-in masks `lin` (borrowed `&i64-vec`) of successor blocks `succs`.
// local
// &borrow: lin: &i64-vec
func xavAmirSuccLiveOr(succs XaiIntList, lin []int64, acc int64) int64 {
	if (succs == nil) {
		return acc
	} else {
		return xavAmirSuccLiveOr(alTail(succs), lin, (acc | alVecRef(lin, alHead(succs))))
	}
}

// Fold the current callee masks `masks` over one block's `(tgt . avail)` callee list.
// local
func xavAmirArgEdgesOr(cs []any, masks XaiStrIntMap, acc int64) int64 {
	if (cs == nil) {
		return acc
	} else {
		c := alHead(cs)
		return xavAmirArgEdgesOr(alTail(cs), masks, (acc | (alMapGetOr(masks, alHead(c), 53199) & alTail(c))))
	}
}

// One in-place backward liveness pass over blocks `b` down to 0 on `!i64-vec` `lin` (sets `lin[nb] = 1` on change).
// local
// !unique: lin: !i64-vec, -> !i64-vec
func xavAmirFnLivenessPass(b int64, nb int64, bsum []any, masks XaiStrIntMap, lin []int64) []int64 {
	if (b < 0) {
		return lin
	} else {
		v := alAt(bsum, b)
		cs := alAt(v, 3)
		u := func() any { if (cs == nil) { return alAt(v, 0) }; return xavAmirArgEdgesOr(cs, masks, alAt(v, 0)) }()
		nv := (u | (xavAmirSuccLiveOr(alAt(v, 2), lin, 0) & (53199 & (alAt(v, 1) ^ 65535))))
		ov := alVecRef(lin, b)
		if (nv == ov) {
			return xavAmirFnLivenessPass(alWrap((b - 1)), nb, bsum, masks, lin)
		} else {
			return xavAmirFnLivenessPass(alWrap((b - 1)), nb, bsum, masks, i64VecSet(i64VecSet(lin, b, nv), nb, 1))
		}
	}
}

// Iterate intra-procedural liveness to its fixed point in place on `!i64-vec` and return block 0's live-in mask.
// local
// !unique: lin: !i64-vec
func xavAmirFnLivenessFix(nb int64, bsum []any, masks XaiStrIntMap, lin []int64, steps int64) int64 {
	if (steps <= 0) {
		return 53199
	} else {
		var lin2 []int64 = xavAmirFnLivenessPass(alWrap((nb - 1)), nb, bsum, masks, i64VecSet(lin, nb, 0)) // !unique
		if (alVecRef(lin2, nb) == 1) {
			return xavAmirFnLivenessFix(nb, bsum, masks, lin2, alWrap((steps - 1)))
		} else {
			return alVecRef(lin2, 0)
		}
	}
}

// True when some block in `[b, nb)` has a user callee.
// local
func xavAmirFnHasCalleesP(b int64, nb int64, bsum []any) bool {
	if (b >= nb) {
		return nil
	} else if (!(alAt(alAt(bsum, b), 3) == nil)) {
		return true
	} else {
		return xavAmirFnHasCalleesP(alWrap((b + 1)), nb, bsum)
	}
}

// Minimum straight-line MV count over every `ret` of a function and its non-local tail callees: (values k callees);
// an indirect tail jump that is no verified jump-table dispatch, or a tail transfer into the runtime, proves only 1.
// local
func xavAmirFnMvScan(imap XaiInstVec, i int64, n int64, l2b XaiStrIntMap, mink int64, tcallees []any) (any, any) {
	if ((i >= n) || (mink <= 1)) {
		return mink, tcallees
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (op == 21) {
			k := xavAmirRetMvKLoop(imap, alWrap((i - 1)), 16, nil, nil, 0)
			return xavAmirFnMvScan(
				imap,
				alWrap((i + 1)),
				n,
				l2b,
				func() any { if (k < mink) { return k }; return mink }(),
				tcallees,
			)
		} else if ((op == 7) || (op == 8) || (op == 5) || (op == 6)) {
			tgt := func() any { if ((op == 5) || (op == 6)) { return xavI2(ins) }; return xavI1(ins) }()
			if (alHas(l2b, xavLblKey(tgt)) || alTruthy(xavTrapLabelP(tgt))) {
				return xavAmirFnMvScan(imap, alWrap((i + 1)), n, l2b, mink, tcallees)
			} else if (stringp(tgt) && (!(alTruthy(stringEqAt(tgt, 0, "rt_"))))) {
				return xavAmirFnMvScan(imap, alWrap((i + 1)), n, l2b, mink, alCons(tgt, tcallees))
			} else {
				return 1, nil
			}
		} else if (op == 60) {
			_, tlbl := xavAmirJtblLoadSite(imap, 0, alWrap((i - 1)), xavI1(ins), 3)
			if (tlbl == nil) {
				return 1, nil
			} else {
				return xavAmirFnMvScan(imap, alWrap((i + 1)), n, l2b, mink, tcallees)
			}
		} else {
			return xavAmirFnMvScan(imap, alWrap((i + 1)), n, l2b, mink, tcallees)
		}
	}
}

// Targets of one block's `(tgt . avail)` callee list consed onto `acc`, a self transfer included (a function that
// reads r10 and calls or jumps to itself is a closure-environment sink, xav-amir-env-callers).
// local
func xavAmirCsTgts(cs []any, acc any) []any {
	if (cs == nil) {
		return acc
	} else {
		return xavAmirCsTgts(alTail(cs), alCons(alHead(alHead(cs)), acc))
	}
}

// Per-function pre-pass: index one well-formed MIR function entry (kept in `icache` for xav-amir-verify-fn) and fold
// its argument-liveness block summaries, local live-in mask and MV-count scan into `(masks cfgs mvmap edges)`, and
// its references to other user functions (direct transfers, lea-rip entry addresses) and static closure records into
// `xrefs` as `(fn callees erefs crefs)` (xav-amir-env-callers, xav-env-ungrounded, xav-sclo-roots).
// local
func xavAmirInterprocFn(fe any, masks XaiStrIntMap, cfgs []any, mvmap XaiStrIntMap, edges []any, icache map[any]any, xrefs []any) (any, any, any, any, any, any) {
	fnName := alStr(nth(0, fe))
	idxRes := xavIndexFn(nth(4, fe))
	n := nth(0, idxRes)
	imap := nth(1, idxRes)
	bmap := nth(2, idxRes)
	nb := nth(3, idxRes)
	l2b := nth(4, idxRes)
	llist := nth(5, idxRes)
	hasJtbl := (xavListLen(fe) == 6)
	jmap := func() any {
		if alTruthy(hasJtbl) {
			jok, _, jm, _ := xavAmirBuildJtblMap(nth(5, fe), l2b, fnName, map[any]any{}, map[any]any{})
			if alTruthy(jok) {
				return jm
			} else {
				return map[any]any{}
			}
		} else {
			return map[any]any{}
		}
	}()
	okS, bsum, acyc, cl := xavAmirFnArgBlks(
	0,
	nb,
	bmap,
	imap,
	llist,
	l2b,
	fnName,
	nth(1, fe),
	hasJtbl,
	jmap,
	vecMake(nb, nil),
	true,
	nil,
)
	mk, tcs := xavAmirFnMvScan(imap, 0, n, l2b, 5, nil)
	m0 := func() any { if alTruthy(okS) { return xavAmirFnLiveIn(nb, bsum, masks, acyc) }; return 53199 }()
	initK := func() any {
		if (mk <= 1) {
			return 1
		} else if (mk > 4) {
			if (tcs == nil) {
				return 1
			} else {
				return 4
			}
		} else {
			return mk
		}
	}()
	er := nth(9, idxRes)
	cr := nth(10, idxRes)
	return alPut(masks, fnName, m0), func() any { if (alTruthy(okS) && alTruthy(xavAmirFnHasCalleesP(0, nb, bsum))) { return alCons([]any{fnName, nb, bsum, acyc}, cfgs) }; return cfgs }(), func() any { if (initK > 1) { return alPut(mvmap, fnName, initK) }; return mvmap }(), func() any { if ((initK > 1) && (!(tcs == nil))) { return alCons(alCons(fnName, tcs), edges) }; return edges }(), alPut(icache, fnName, idxRes), func() any { if ((cl == nil) && (er == nil) && (cr == nil)) { return xrefs }; return alCons([]any{fnName, cl, er, cr}, xrefs) }()
}

// Run the Analysis 1 bounds check (xav-amir-fn-bounds-err with the local labels of `llmaps`, rt context `bx` =
// `(fn-entries code-lbls strict-p)`) and then xav-amir-interproc-fn over every function entry in order, so each
// function's code is walked while it is cache-hot and the summaries only ever read operands that passed the check:
// (values berr masks cfgs mvmap edges icache xrefs), berr the first bounds error (the walk stops there).
// local
func xavAmirInterprocInit(fents []any, llmaps []any, bx []any, masks XaiStrIntMap, cfgs []any, mvmap XaiStrIntMap, edges []any, icache map[any]any, xrefs []any) (any, any, any, any, any, any, any) {
	if (fents == nil) {
		return nil, masks, cfgs, mvmap, edges, icache, xrefs
	} else {
		berr := xavAmirFnBoundsErr(
			alHead(fents),
			func() any { if pairp(llmaps) { return alHead(llmaps) }; return nil }(),
			nth(0, bx),
			nth(1, bx),
			nth(2, bx),
			func() any { if (xavListLen(bx) >= 4) { return nth(3, bx) }; return nil }(),
		)
		if (!(berr == nil)) {
			return berr, masks, cfgs, mvmap, edges, icache, xrefs
		} else {
			m1, c1, v1, e1, i1, x1 := xavAmirInterprocFn(alHead(fents), masks, cfgs, mvmap, edges, icache, xrefs)
			return xavAmirInterprocInit(
				alTail(fents),
				func() any { if pairp(llmaps) { return alTail(llmaps) }; return nil }(),
				bx,
				m1,
				c1,
				v1,
				e1,
				i1,
				x1,
			)
		}
	}
}

// One inter-procedural least-fixed-point pass of the argument masks over the summaries `cfgs`: (values masks chg).
// local
func xavAmirArgMasksPass(cfgs []any, masks XaiStrIntMap, chg bool) (any, any) {
	if (cfgs == nil) {
		return masks, chg
	} else {
		e := alHead(cfgs)
		fn := nth(0, e)
		ov := alMapGetOr(masks, fn, 0)
		nv := (ov | xavAmirFnLiveIn(nth(1, e), nth(2, e), masks, nth(3, e)))
		if (nv == ov) {
			return xavAmirArgMasksPass(alTail(cfgs), masks, chg)
		} else {
			return xavAmirArgMasksPass(alTail(cfgs), alPut(masks, fn, nv), true)
		}
	}
}

// Set every function of `cfgs` to the all-GPR mask 53199 (fail closed when the fixed point is not reached).
// local
func xavAmirArgMasksTop(cfgs []any, masks XaiStrIntMap) XaiStrIntMap {
	if (cfgs == nil) {
		return masks
	} else {
		return xavAmirArgMasksTop(alTail(cfgs), alPut(masks, nth(0, alHead(cfgs)), 53199))
	}
}

// Iterate the argument masks to their least fixed point; each pass grows some mask by a bit, so 16 bits per function
// plus one bound it, and an unconverged result fails closed to 53199 for every function with callees.
// local
func xavAmirArgMasksFix(cfgs []any, masks XaiStrIntMap, steps int64) XaiStrIntMap {
	if (steps <= 0) {
		return xavAmirArgMasksTop(cfgs, masks)
	} else {
		m2, chg := xavAmirArgMasksPass(cfgs, masks, nil)
		if alTruthy(chg) {
			return xavAmirArgMasksFix(cfgs, m2, alWrap((steps - 1)))
		} else {
			return m2
		}
	}
}

// Minimum MV count over the tail callees `tcs` (an unknown callee counts as 1).
// local
func xavAmirMvMinTcs(tcs []any, mvmap XaiStrIntMap, acc int64) int64 {
	if ((tcs == nil) || (acc <= 1)) {
		return acc
	} else {
		ck := alMapGetOr(mvmap, alHead(tcs), 1)
		return xavAmirMvMinTcs(alTail(tcs), mvmap, func() any { if (ck < acc) { return ck }; return acc }())
	}
}

// One greatest-fixed-point pruning pass of `fn-mv-min` over the tail-call edges: (values mvmap chg).
// local
func xavAmirMvMinPass(edges []any, mvmap XaiStrIntMap, chg bool) (any, any) {
	if (edges == nil) {
		return mvmap, chg
	} else {
		e := alHead(edges)
		fn := alHead(e)
		ov := alMapGetOr(mvmap, fn, 1)
		nv := xavAmirMvMinTcs(alTail(e), mvmap, ov)
		if (nv == ov) {
			return xavAmirMvMinPass(alTail(edges), mvmap, chg)
		} else {
			return xavAmirMvMinPass(
				alTail(edges),
				func() any { if (nv <= 1) { return alDel(mvmap, fn) }; return alPut(mvmap, fn, nv) }(),
				true,
			)
		}
	}
}

// Iterate `fn-mv-min` pruning to convergence; an unconverged result fails closed to the empty map (every count 1).
// local
func xavAmirMvMinFix(edges []any, mvmap XaiStrIntMap, steps int64) XaiStrIntMap {
	if (steps <= 0) {
		return map[any]any{}
	} else {
		m2, chg := xavAmirMvMinPass(edges, mvmap, nil)
		if alTruthy(chg) {
			return xavAmirMvMinFix(edges, m2, alWrap((steps - 1)))
		} else {
			return m2
		}
	}
}

// Seed every function of the dump with mask 0 (the least-fixed-point bottom); callees outside the dump default to 53199.
// It runs before the bounds check of xav-amir-interproc-init, so a malformed (non-list) entry is skipped here.
// local
func xavAmirArgMasksSeed(fents []any, masks XaiStrIntMap) XaiStrIntMap {
	if (!pairp(fents)) {
		return masks
	} else if (!pairp(alHead(fents))) {
		return xavAmirArgMasksSeed(alTail(fents), masks)
	} else {
		return xavAmirArgMasksSeed(alTail(fents), alPut(masks, alStr(nth(0, alHead(fents))), 0))
	}
}

// True when `masks` marks user function `lbl` of this dump as reading r10 on entry (live-on-entry bit 1024).
// local
func xavAmirReadsR10P(lbl any, masks XaiStrIntMap) bool {
	return (stringp(lbl) && alHas(masks, lbl) && (!((alGet(masks, lbl) & 1024) == 0)))
}

// True when some target in `ts` reads r10 on entry (xav-amir-reads-r10-p).
// local
func xavAmirAnyR10ReaderP(ts []any, masks XaiStrIntMap) bool {
	if (ts == nil) {
		return nil
	} else if alTruthy(xavAmirReadsR10P(alHead(ts), masks)) {
		return true
	} else {
		return xavAmirAnyR10ReaderP(alTail(ts), masks)
	}
}

// Functions of the `(fn callees erefs)` references `xrefs` with a direct transfer (a self transfer included) into
// an r10-reading closure body under the final masks: CFI sinks, so their CFI words are tracked (xav-amir-verify-fn).
// local
func xavAmirEnvCallers(xrefs []any, masks XaiStrIntMap, callers XaiStrSet) XaiStrSet {
	if (xrefs == nil) {
		return callers
	} else {
		x := alHead(xrefs)
		return xavAmirEnvCallers(
			alTail(xrefs),
			masks,
			func() any { if alTruthy(xavAmirAnyR10ReaderP(nth(1, x), masks)) { return alPut(callers, nth(0, x), true) }; return callers }(),
		)
	}
}

// Reference graph `(fn . targets)` of every function entry of `fents`, the targets its direct transfers name and the
// entries whose exact address it takes (the `xrefs` of xav-amir-interproc-fn), for xav-env-ungrounded.
// local
func xavAmirEnvAdjl(fents []any, xm map[any]any, acc []any) []any {
	if (!pairp(fents)) {
		return acc
	} else {
		fn := func() any { if pairp(alHead(fents)) { return alStr(nth(0, alHead(fents))) }; return "" }()
		return xavAmirEnvAdjl(alTail(fents), xm, alCons(alCons(fn, alMapGetOr(xm, fn, nil)), acc))
	}
}

// Map from each function of `xrefs` to its callee and entry-address targets.
// local
func xavAmirXrefsMap(xrefs []any, m map[any]any) map[any]any {
	if (xrefs == nil) {
		return m
	} else {
		x := alHead(xrefs)
		return xavAmirXrefsMap(alTail(xrefs), alPut(m, nth(0, x), xavAppendFast(nth(1, x), nth(2, x))))
	}
}

// Functions of `fents` that read r10 on entry (xav-amir-reads-r10-p), as a set.
// local
func xavAmirR10Readers(fents []any, masks XaiStrIntMap, acc XaiStrSet) XaiStrSet {
	if (!pairp(fents)) {
		return acc
	} else {
		fn := func() any { if pairp(alHead(fents)) { return alStr(nth(0, alHead(fents))) }; return "" }()
		return xavAmirR10Readers(
			alTail(fents),
			masks,
			func() any { if alTruthy(xavAmirReadsR10P(fn, masks)) { return alPut(acc, fn, true) }; return acc }(),
		)
	}
}

// True when `lbl` names the program's synthetic top-level entry, which the runtime start code calls by name
// (`xfn___air_top_init*`, or the XAO `xa_top_*` / `xfn_xa_top_*` init of an object module).
func xavAmirTopEntryLblP(lbl any) bool {
	return (stringp(lbl) &&
		((stringFind(lbl, "__air_top_init", 0) >= 0) ||
			alTruthy(stringEqAt(lbl, 0, "xa_top_")) ||
			alTruthy(stringEqAt(lbl, 0, "xfn_xa_top_"))))
}

// True when `lbl` names an externally callable entry (`xfn:*` bare or object-prefixed, non-lambda `<objpfx>xfn_*`,
// or C-ABI `alien_*`) whose entry or 0-capture static closure record another unit or C caller may invoke without a
// verified closure environment (matching the cross-unit complement of xav-sclo-same-unit-p).
func xavEnvExtEntryP(lbl any) bool {
	return (stringp(lbl) &&
		(alTruthy(xavAmirUserNsP(lbl, "xfn:")) ||
			alTruthy(xavStrStartsWithP(lbl, "alien_")) ||
			((xavAmirObjpfxLen(lbl) > 0) &&
				alTruthy(xavAmirUserNsP(lbl, "xfn_")) &&
				(!(alTruthy(xavAmirUserNsP(lbl, "xfn_lam_")))))))
}

// True when another Tier A unit may branch to, call, or take the entry address of undefined code label `lbl`:
// an externally callable Alien entry (xav-env-ext-entry-p), never a C-ABI `alien_*` wrapper, `rt_*`, or a
// runtime-reserved namespace. Exact caller-side dual of xav-env-ext-entry-p.
func xavEnvExtCallP(lbl any) bool {
	return (stringp(lbl) &&
		(!(alTruthy(xavStrStartsWithP(lbl, "rt_")))) &&
		(!(alTruthy(xavStrStartsWithP(lbl, "alien_")))) &&
		(!alTruthy(xavAmirRtReservedLblP(lbl))) &&
		alTruthy(xavEnvExtEntryP(lbl)))
}

// True when `lbl` may be defined as a function entry in an AArch64 MIR dump: user code namespaces (`xfn_*` / `xfn:*`,
// bare or behind an XAO object prefix), or (only for Tier B `a64-alien-s` Layer-0 leaf modules, `s-mode-p`) non-data,
// non-local identifiers; never `rt_*`, runtime-reserved namespaces, or C/M4b trampolines (`main`, `alien_*`).
func xavA64FnLblOkP(lbl any, sModeP bool) bool {
	return (stringp(lbl) &&
		(alLen(lbl) > 0) &&
		(!(alTruthy(xavStrStartsWithP(lbl, "rt_")))) &&
		(!alTruthy(xavAmirRtReservedLblP(lbl))) &&
		(!alTruthy(xavAmirRtTrampCodeLblP(lbl))) &&
		alTruthy(func() any { if alTruthy(sModeP) { return ((!alTruthy(xavA64DataLblP(lbl))) && (!alTruthy(xavA64LocalLblP(lbl)))) }; return alOr(xavAmirUserNsP(lbl, "xfn_"), func() any { return xavAmirUserNsP(lbl, "xfn:") }) }()))
}

// Reverse edges of the reference graph `adjl` (`(fn . targets)` pairs) restricted to the functions of `nset`: a map
// from each such target to its referrers other than itself.
// local
func xavEnvRev(adjl []any, nset XaiStrSet, rev map[any]any) map[any]any {
	if (adjl == nil) {
		return rev
	} else {
		return xavEnvRev(
			alTail(adjl),
			nset,
			xavEnvRevTgts(alTail(alHead(adjl)), alHead(alHead(adjl)), nset, rev),
		)
	}
}

// xav-env-rev over the targets `ts` of function `fn`.
// local
func xavEnvRevTgts(ts []any, fn any, nset XaiStrSet, rev map[any]any) map[any]any {
	if (!pairp(ts)) {
		return rev
	} else if (alEqual(alHead(ts), fn) || (!(alHas(nset, alHead(ts))))) {
		return xavEnvRevTgts(alTail(ts), fn, nset, rev)
	} else {
		return xavEnvRevTgts(
			alTail(ts),
			fn,
			nset,
			alPut(rev, alHead(ts), alCons(fn, alMapGetOr(rev, alHead(ts), nil))),
		)
	}
}

// True when every label of `ls` is in `m`.
// local
func xavEnvAllInP(ls []any, m any) bool {
	if (ls == nil) {
		return true
	} else if (!(alHas(m, alHead(ls)))) {
		return nil
	} else {
		return xavEnvAllInP(alTail(ls), m)
	}
}

// One pass of the dead-lambda greatest fixed point over the lambda names `ls`: drop from `dead` every lambda with a
// referrer outside `dead`; (values dead changed).
// local
func xavEnvDeadPass(ls []any, rev map[any]any, dead XaiStrSet, chg bool) (XaiStrSet, bool) {
	if (ls == nil) {
		return dead, chg
	} else if (alHas(dead, alHead(ls)) && (!(alTruthy(xavEnvAllInP(alMapGetOr(rev, alHead(ls), nil), dead))))) {
		return xavEnvDeadPass(alTail(ls), rev, alDel(dead, alHead(ls)), true)
	} else {
		return xavEnvDeadPass(alTail(ls), rev, dead, chg)
	}
}

// Iterate xav-env-dead-pass until no lambda leaves `dead` (at most one pass per lambda plus one).
// local
func xavEnvDeadFix(ls []any, rev map[any]any, dead XaiStrSet, k int64) XaiStrSet {
	d2, chg := xavEnvDeadPass(ls, rev, dead, nil)
	if (alTruthy(chg) && (k > 0)) {
		return xavEnvDeadFix(ls, rev, d2, alWrap((k - 1)))
	} else {
		return d2
	}
}

// Forward closure of the grounded set `g` from the worklist `wl` over the reference map `adj`.
// local
func xavEnvGround(wl []any, adj map[any]any, g XaiStrSet) XaiStrSet {
	if (wl == nil) {
		return g
	} else {
		g2, wl2 := xavEnvGroundTgts(alMapGetOr(adj, alHead(wl), nil), g, alTail(wl))
		return xavEnvGround(wl2, adj, g2)
	}
}

// Add the targets `ts` not yet in `g` to `g` and to the worklist `wl`: (values g wl).
// local
func xavEnvGroundTgts(ts []any, g XaiStrSet, wl []any) (XaiStrSet, []any) {
	if (!pairp(ts)) {
		return g, wl
	} else if alHas(g, alHead(ts)) {
		return xavEnvGroundTgts(alTail(ts), g, wl)
	} else {
		return xavEnvGroundTgts(alTail(ts), alPut(g, alHead(ts), true), alCons(alHead(ts), wl))
	}
}

// Environment readers of the reference graph `adjl` (`(fn . targets)` for every function of the dump) with no verified
// producer: maps each refused reader name (`readers`) to `t` when it is the named program entry
// (xav-amir-top-entry-lbl-p), an externally callable entry (xav-env-ext-entry-p), or ungrounded (no non-reader outside
// the dead lambdas reaches it, unless dead itself), and to `'wp-top` when it is a locally grounded bare whole-program
// top-level function (`xfn_*` outside `xfn_lam_*`, which the host can enter via its static closure record or C/lib
// trampoline). O(V + E) apart from the dead-lambda fixpoint.
func xavEnvUngrounded(adjl []any, readers XaiStrSet) map[any]any {
	nset := xavListFold(
		func(acc XaiStrSet, c any) XaiStrSet {
			return alNarrow[XaiStrSet](alPut(acc, alHead(c), true))
		},
		map[any]any{},
		adjl,
	)
	adj := xavListFold(
		func(acc map[any]any, c any) map[any]any {
			return alNarrow[map[any]any](alPut(acc, alHead(c), alTail(c)))
		},
		map[any]any{},
		adjl,
	)
	rev := xavEnvRev(adjl, nset, map[any]any{})
	lams := xavListFold(
		func(acc []any, c any) []any {
			if alTruthy(xavAmirUserNsP(alHead(c), "xfn_lam_")) {
				return alCons(alHead(c), acc)
			} else {
				return acc
			}
		},
		nil,
		adjl,
	)
	dead := xavEnvDeadFix(
		lams,
		rev,
		xavListFold(
			func(acc XaiStrSet, l any) XaiStrSet {
				return alNarrow[XaiStrSet](alPut(acc, l, true))
			},
			map[any]any{},
			lams,
		),
		alWrap((xavListLen(lams) + 1)),
	)
	seeds := xavListFold(
		func(acc []any, c any) []any {
			if (alHas(readers, alHead(c)) || alHas(dead, alHead(c))) {
				return acc
			} else {
				return alCons(alHead(c), acc)
			}
		},
		nil,
		adjl,
	)
	g := xavEnvGround(
		seeds,
		adj,
		xavListFold(
			func(acc XaiStrSet, l any) XaiStrSet {
				return alNarrow[XaiStrSet](alPut(acc, l, true))
			},
			map[any]any{},
			seeds,
		),
	)
	return xavListFold(
		func(acc map[any]any, c any) map[any]any {
			fn := alHead(c)
			if (!(alHas(readers, fn))) {
				return acc
			} else if (alTruthy(xavAmirTopEntryLblP(fn)) ||
				alTruthy(xavEnvExtEntryP(fn)) ||
				((!(alHas(g, fn))) && (!(alHas(dead, fn))))) {
				return alNarrow[map[any]any](alPut(acc, fn, true))
			} else if (alTruthy(xavAmirUserNsP(fn, "xfn_")) && (!(alTruthy(xavAmirUserNsP(fn, "xfn_lam_"))))) {
				return alNarrow[map[any]any](alPut(acc, fn, alSym("wp-top")))
			} else {
				return acc
			}
		},
		map[any]any{},
		adjl,
	)
}

// True when `lbl` names a static closure record of the user namespace (`xclo_*` / `xclo:*`, bare or behind an object
// prefix, xav-amir-user-ns-p).
func xavScloLblP(lbl any) bool {
	return (stringp(lbl) &&
		(alTruthy(xavAmirUserNsP(lbl, "xclo_")) || alTruthy(xavAmirUserNsP(lbl, "xclo:"))))
}

// Index `k` of the `<digits>` that end `lbl` at `n` when its rest from `i` is `lam_t_<digits>` or
// `lam_f<digits>_<digits>` (a lifted-lambda record), else -1.
// local
func xavScloLamIdx(lbl string, i int64, n int64) int64 {
	if (!((alWrap((i + 5)) < n) && alTruthy(stringEqAt(lbl, i, "lam_")))) {
		return -1
	} else if alTruthy(stringEqAt(lbl, alWrap((i + 4)), "t_")) {
		k := alWrap((i + 6))
		if ((k < n) && (xavAmirDigitEnd(lbl, k, n) == n)) {
			return k
		} else {
			return -1
		}
	} else if alTruthy(stringEqAt(lbl, alWrap((i + 4)), "f")) {
		e := xavAmirDigitEnd(lbl, alWrap((i + 5)), n)
		if ((e > alWrap((i + 5))) &&
			(alWrap((e + 1)) < n) &&
			(alAt(lbl, e) == 95) &&
			(xavAmirDigitEnd(lbl, alWrap((e + 1)), n) == n)) {
			return alWrap((e + 1))
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Function labels static closure record `lbl` may hold under the compiler's naming (the lambda body and, for an
// `xclo_lam_*` record, also the plain `xfn_lam_*` reading, so either spelling is checked), or nil when `lbl` is no
// static closure record (xav-sclo-lbl-p).
func xavScloCodeLbls(lbl any) []any {
	if (!alTruthy(xavScloLblP(lbl))) {
		return nil
	} else {
		p := xavAmirObjpfxLen(lbl)
		n := alLen(lbl)
		pf := alSub(lbl, 0, p)
		rest := alSub(lbl, alWrap((p + 5)), n)
		if alTruthy(stringEqAt(lbl, p, "xclo:")) {
			return []any{alCat(pf, "xfn:", rest)}
		} else {
			k := xavScloLamIdx(lbl, alWrap((p + 5)), n)
			direct := alCat(pf, "xfn_", rest)
			if (k < 0) {
				return []any{direct}
			} else {
				return []any{alCat(pf, "xfn_lam_", alSub(lbl, k, n)), direct}
			}
		}
	}
}

// First label of `ls` in `m`, or nil.
// local
func xavScloFirstIn(ls any, m any) any {
	if (ls == nil) {
		return nil
	} else if alHas(m, alHead(ls)) {
		return alHead(ls)
	} else {
		return xavScloFirstIn(alTail(ls), m)
	}
}

// True when static closure record `lbl` must hold a function of the dump itself: any lambda record (`<pfx>xclo_lam_*`,
// since the entire lambda namespace is private to its unit and never externally callable) or an unprefixed `xclo_*`
// record. Exact complement of xav-env-ext-entry-p on user static closure records: only non-lambda `<pfx>xclo_*` or
// exported `xclo:` records may name code outside the dump in Tier A.
// local
func xavScloSameUnitP(lbl string) bool {
	p := xavAmirObjpfxLen(lbl)
	return (alTruthy(stringEqAt(lbl, p, "xclo_")) &&
		((p == 0) || alTruthy(stringEqAt(lbl, p, "xclo_lam_"))))
}

// Why the dump may not materialize static closure record `lbl`, or nil: its function (xav-sclo-code-lbls) reads the
// closure environment register `env` on entry (`readers`), or it is none of the dump's functions `fns` while the record
// is a same-unit one (xav-sclo-same-unit-p) or Tier B (`strict-p`) is on. In Tier A a top-level record of another unit
// names an externally callable entry (xav-env-ext-entry-p), which that unit forbids from reading the environment.
func xavScloErr(lbl any, fns any, readers XaiStrSet, env string, strictP bool) *string {
	cs := xavScloCodeLbls(lbl)
	rd := xavScloFirstIn(cs, readers)
	if (cs == nil) {
		return nil
	} else if (!(rd == nil)) {
		return alCat("static closure record ", lbl, " materialized for ", rd, ", which reads ", env, " as its closure environment (its captured slots lie past the 0-capture static record)")
	} else if ((xavScloFirstIn(cs, fns) == nil) && (alTruthy(strictP) || alTruthy(xavScloSameUnitP(lbl)))) {
		return alCat("static closure record ", lbl, " of a function this dump does not define")
	} else {
		return nil
	}
}

// First refusal (xav-sclo-err) among the static closure labels `ls` (a function's lea-rip `(idx . lbl)` records when
// `pairs`, else its AArch64 transfer and `adr-lbl` targets, of which only static closure records count), or nil.
// local
func xavScloFirstErr(ls []any, pairs bool, fns any, readers XaiStrSet, env string, strictP bool) *string {
	if (ls == nil) {
		return nil
	} else {
		l := func() any { if alTruthy(pairs) { return alTail(alHead(ls)) }; return alHead(ls) }()
		e := func() any { if (stringp(l) && (stringFind(l, "xclo", 0) >= 0)) { return xavScloErr(l, fns, readers, env, strictP) }; return nil }()
		if (e == nil) {
			return xavScloFirstErr(alTail(ls), pairs, fns, readers, env, strictP)
		} else if alTruthy(pairs) {
			return alCat("@", alStr(alHead(alHead(ls))), ": ", e)
		} else {
			return alCat(": ", e)
		}
	}
}

// Environment roots `roots` (xav-env-ungrounded) plus every function of `refs` (`(fn . labels)` pairs, see
// xav-sclo-first-err) that materializes a refused static closure record, mapped to its diagnostic suffix; a function
// already rejected as a root keeps that diagnostic (xav-amir-verify-fn, xav-a64-verify-fns-loop report both after
// the function's own body verifies).
func xavScloRoots(refs []any, pairs bool, fns any, readers XaiStrSet, env string, strictP bool, roots any) map[any]any {
	if (refs == nil) {
		return roots
	} else {
		fn := alHead(alHead(refs))
		e := func() any { if alHas(roots, fn) { return nil }; return xavScloFirstErr(alTail(alHead(refs)), pairs, fns, readers, env, strictP) }()
		return xavScloRoots(
			alTail(refs),
			pairs,
			fns,
			readers,
			env,
			strictP,
			func() any { if (e == nil) { return roots }; return alPut(roots, fn, e) }(),
		)
	}
}

// Module-wide Analysis 1 bounds check fused with the inter-procedural summaries of a dump whose shape and labels
// passed (xav-amir-dump-pre; `llmaps` its local label maps, `bx` = `(fn-entries code-lbls strict-p)`): (values berr
// fn-amasks fn-mv-min icache env-callers env-roots env-ext), berr nil or the first bounds error (then no summary is
// used), `icache` each function's xav-index-fn result, reused by xav-amir-verify-fn instead of indexing the function
// twice, `env-callers` (xav-amir-env-callers), `env-roots` the r10 readers with no verified producer
// (xav-env-ungrounded, value t) plus the functions materializing a refused static closure record (xav-sclo-roots,
// value its diagnostic), and `env-ext` each r10 reader's capture extent (xav-amir-env-extents).
func xavAmirComputeInterproc(fents []any, llmaps []any, bx []any) (*string, XaiStrIntMap, XaiStrIntMap, map[any]any, XaiStrSet, map[any]any, XaiStrIntMap) {
	berr, masks0, cfgs, mvmap, edges, icache, xrefs := xavAmirInterprocInit(
	fents,
	llmaps,
	bx,
	xavAmirArgMasksSeed(fents, map[any]any{}),
	nil,
	map[any]any{},
	nil,
	map[any]any{},
	nil,
)
	if (!(berr == nil)) {
		return berr, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}
	} else {
		nf := xavListLen(fents)
		masks := func() any { if (cfgs == nil) { return masks0 }; return xavAmirArgMasksFix(cfgs, masks0, alWrap((2 + alWrap((16 * nf))))) }()
		readers := xavAmirR10Readers(fents, masks, map[any]any{})
		return nil, masks, func() any { if (edges == nil) { return mvmap }; return xavAmirMvMinFix(edges, mvmap, alWrap((2 + alWrap((3 * nf))))) }(), icache, xavAmirEnvCallers(xrefs, masks, map[any]any{}), xavScloRoots(
			xavAmirScloRefs(xrefs, nil),
			true,
			masks,
			readers,
			"r10",
			nth(2, bx),
			xavEnvUngrounded(xavAmirEnvAdjl(fents, xavAmirXrefsMap(xrefs, map[any]any{}), nil), readers),
		), func() any { if (alLen(readers) == 0) { return map[any]any{} }; return xavAmirEnvExtents(fents, readers, icache, masks, map[any]any{}) }()
	}
}

// `(fn . crefs)` pairs of the functions of `xrefs` (`(fn callees erefs crefs)`) that materialize static closure records.
// local
func xavAmirScloRefs(xrefs []any, acc []any) []any {
	if (xrefs == nil) {
		return acc
	} else {
		x := alHead(xrefs)
		return xavAmirScloRefs(
			alTail(xrefs),
			func() any { if (nth(3, x) == nil) { return acc }; return alCons(alCons(nth(0, x), reverse(nth(3, x))), acc) }(),
		)
	}
}

// Capture extent no allocation satisfies (an environment read at an unknown offset, or escaping): fail closed.
func xavEnvUnbounded() int64 {
	return 1073741824
}

// Byte offset of an environment-derived pointer whose offset is unknown (xav-env-acc-ext makes any access unbounded).
// local
func xavEnvUnk() int64 {
	return 1099511627776
}

// Extent `ext` widened by an access of `w` bytes at byte offset `a` from the tagged environment pointer: the head
// `[env - 4, env + 36)` holds no captured slot and slot k covers `[env + 36 + 8k, env + 44 + 8k)`; an access below the
// head or at an unknown or huge offset is unbounded.
// local
func xavEnvAccExt(ext int64, a int64, w int64) int64 {
	if ((a < -4) || (a >= 1000000000)) {
		return xavEnvUnbounded()
	} else if (alWrap((a + w)) <= 36) {
		return ext
	} else {
		k := alShr(alWrap((alWrap((a + w)) + -29)), 3)
		if (k > ext) {
			return k
		} else {
			return ext
		}
	}
}

// Environment byte offset of GPR `r` in extent state `s` (`(vec mask offsets)` over x0..x30 / rax..r15), or nil.
// local
func xavEnvOff(s []any, r any) any {
	if (alTruthy(fixnump(r)) && (r >= 0) && (r < 31) && (!((alAt(s, 0) & xavBit(r)) == 0))) {
		return alGet(alAt(s, 1), r)
	} else {
		return nil
	}
}

// Extent state `s` with GPR `r` holding an environment pointer at offset `o` (none when `o` is nil); `s` itself when
// nothing changes, so a join that adds nothing is recognized by identity (xav-env-prop).
// local
func xavEnvPut(s []any, r int64, o any) []any {
	b := xavBit(r)
	if (!(o == nil)) {
		if alEqual(xavEnvOff(s, r), o) {
			return s
		} else {
			return []any{(alAt(s, 0) | b), alPut(alAt(s, 1), r, o)}
		}
	} else if ((alAt(s, 0) & b) == 0) {
		return s
	} else {
		return []any{(alAt(s, 0) & (b ^ -1)), alDel(alAt(s, 1), r)}
	}
}

// Extent state `s` with no environment pointer left in the GPRs of mask `k`.
// local
func xavEnvKill(s []any, k int64) []any {
	hit := (alAt(s, 0) & k)
	if (hit == 0) {
		return s
	} else {
		return []any{(alAt(s, 0) & (hit ^ -1)), xavA64DelMaskLoop(alAt(s, 1), hit, 0)}
	}
}

// Extent state `s` with every GPR of mask `m` (from bit `r` up) holding an environment pointer of unknown offset.
// local
func xavEnvUnkMask(s []any, m int64, r int64) []any {
	if ((m == 0) || (r >= 31)) {
		return s
	} else if ((m & 1) == 0) {
		return xavEnvUnkMask(s, alShr(m, 1), alWrap((r + 1)))
	} else {
		return xavEnvUnkMask(xavEnvPut(s, r, xavEnvUnk()), alShr(m, 1), alWrap((r + 1)))
	}
}

// Environment offset `o` (nil: none) shifted by the immediate `k`: unknown once it leaves [-10^9, 10^9] (an access there
// is unbounded anyway, xav-env-acc-ext) or `k` is no fixnum, so no chain of shifts walks an unknown offset back.
// local
func xavEnvShift(o any, k any) any {
	if (o == nil) {
		return nil
	} else if (!(alTruthy(fixnump(k)) && (k < 1000000000) && (k > -1000000000))) {
		return xavEnvUnk()
	} else {
		r := alWrap((o + k))
		if ((r > 1000000000) || (r < -1000000000)) {
			return xavEnvUnk()
		} else {
			return r
		}
	}
}

// Join of two environment offsets (a CFG merge or a conditional move): one side's when the other holds none, else
// the common offset or unknown.
// local
func xavEnvJoinOff(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else if (a == b) {
		return a
	} else {
		return xavEnvUnk()
	}
}

// Extent state `a` joined with `b` from GPR `r` up (xav-env-join-off per register of `b`); `a` itself when it already
// covers `b`.
// local
func xavEnvJoin(a []any, b []any, r int64) []any {
	if ((r >= 31) || (alShr(alAt(b, 0), r) == 0)) {
		return a
	} else if ((alAt(b, 0) & xavBit(r)) == 0) {
		return xavEnvJoin(a, b, alWrap((r + 1)))
	} else {
		return xavEnvJoin(xavEnvPut(a, r, xavEnvJoinOff(xavEnvOff(a, r), xavEnvOff(b, r))), b, alWrap((r + 1)))
	}
}

// Merge the post-block state `s` into the in-states `ins-m` of successors `succs`, pushing each that grew onto `wl`.
// local
func xavEnvProp(succs []any, s []any, insM map[any]any, wl []any) (map[any]any, []any) {
	if (succs == nil) {
		return insM, wl
	} else {
		sb := alHead(succs)
		old := alMapGetOr(insM, sb, nil)
		j := func() any { if (old == nil) { return s }; return xavEnvJoin(old, s, 0) }()
		if alEq(j, old) {
			return xavEnvProp(alTail(succs), s, insM, wl)
		} else {
			return xavEnvProp(alTail(succs), s, alPut(insM, sb, j), alCons(sb, wl))
		}
	}
}

// Extent step of a call (9 call / 59 call-r at `imap[i]`) from `s` (`masks` the live-on-entry masks of the dump's
// functions): the caller-saved GPRs lose their environment pointers, and one passed in a register the callee reads (a
// runtime routine's arguments, xav-amir-rt-use-mask; a user function's live-on-entry mask; a closure call's arguments,
// xav-amir-clo-arity-mask, all six unless an arity guard proves fewer; never r10, whose closure environment only the
// reader itself reads) may come back in the result registers rax, rcx, rdx and r8 at an unknown offset. A call
// through an environment pointer is unbounded.
// local
func xavEnvXCall(ins []any, s []any, ext int64, masks XaiStrIntMap, imap XaiInstVec, i int64) ([]any, int64) {
	tgt := func() any { if (alHead(ins) == 9) { return xavI1(ins) }; return nil }()
	use := func() any {
		if (!stringp(tgt)) {
			if alTruthy(fixnump(xavI1(ins))) {
				return xavAmirCloArityMask(imap, alWrap((i - 1)), xavI1(ins))
			} else {
				return 966
			}
		} else if alTruthy(stringEqAt(tgt, 0, "rt_")) {
			return xavAmirRtUseMask(tgt)
		} else {
			return (alMapGetOr(masks, tgt, 3015) & 3015)
		}
	}()
	if alEqual(tgt, "rt_x64_wr_slow") {
		if (!(xavEnvOff(s, 10) == nil)) {
			return s, xavEnvUnbounded()
		} else {
			return xavEnvKill(s, 3072), ext
		}
	} else if ((alHead(ins) == 59) && (!(xavEnvOff(s, xavI1(ins)) == nil))) {
		return s, xavEnvUnbounded()
	} else if ((alAt(s, 0) & use) == 0) {
		return xavEnvKill(s, 4039), ext
	} else {
		return xavEnvUnkMask(xavEnvKill(s, 4039), 263, 0), ext
	}
}

// Environment registers written by non-memory instruction `ins` that reads one: `mov` copies the source's offset,
// `lea d, [b + k]` and `add` / `sub d, imm` shift it, `cmov` joins both sides, and any other write (ALU, setcc,
// partial or implicit, over the fail-closed write superset) may hold an environment-derived word of unknown offset.
// local
func xavEnvXDef(ins []any, op int64, s []any) []any {
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		return xavEnvPut(s, xavI1(ins), xavEnvOff(s, xavI2(ins)))
	case 14:
		return xavEnvPut(s, xavI1(ins), xavEnvShift(xavEnvOff(s, xavI2(ins)), xavI3(ins)))
	case 11:
		return xavEnvPut(s, xavI1(ins), xavEnvShift(xavEnvOff(s, xavI1(ins)), xavI2(ins)))
	case 12:
		return xavEnvPut(
			s,
			xavI1(ins),
			xavEnvShift(
				xavEnvOff(s, xavI1(ins)),
				func() any { if alTruthy(fixnump(xavI2(ins))) { return alWrap((0 - xavI2(ins))) }; return nil }(),
			),
		)
	case 76:
		return xavEnvPut(s, xavI2(ins), xavEnvJoinOff(xavEnvOff(s, xavI2(ins)), xavEnvOff(s, xavI3(ins))))
	default:
		return xavEnvUnkMask(s, xavGprWriteSuperset(ins), 0)
	}
}

// GPR mask of the value operand x86-64 store `ins` (opcode `op`, xav-amir-mem-info kinds 3 and 4) writes to memory:
// the source of a qword, partial, exchange or add store, rax too for cmpxchg, so a store of the base register itself
// (`mov [r10 + 36], r10`) still stores that value.
// local
func xavEnvXStoreSrc(ins []any, op int64) int64 {
	src := func() any { if alTruthy(fixnump(xavI3(ins))) { return xavBit(xavI3(ins)) }; return 0 }()
	__xar_case_k := op
	switch __xar_case_k {
	case 3, 39, 136, 144, 72, 73:
		return src
	case 74:
		return (1 | src)
	default:
		return 0
	}
}

// xav-env-x-step for an instruction reading an environment register (GPR read mask `rm`, write mask `wm`, XMM write
// mask `xw`): an access through one widens the extent (indexed: unbounded), an environment value stored (its own
// base register included, xav-env-x-store-src), pushed, copied block-wise or moved into a vector register is
// unbounded, a memory access defines its destinations with loaded words, and any other instruction derives its writes
// (xav-env-x-def).
// local
func xavEnvXRead(ins []any, op int64, s []any, ext int64, rm int64, wm int64, xw int64) ([]any, int64) {
	mk, base, disp, w := xavAmirMemInfo(ins)
	bd := alAnd((mk >= 1), func() any { return alAnd((mk <= 5), func() any { return fixnump(base) }) })
	bo := func() any { if alTruthy(bd) { return xavEnvOff(s, base) }; return nil }()
	vt := (alAt(s, 0) & ((rm & (func() any { if alTruthy(bd) { return xavBit(base) }; return 0 }() ^ -1)) | func() any { if ((mk == 3) || (mk == 4)) { return xavEnvXStoreSrc(ins, op) }; return 0 }()))
	ext1 := func() any {
		if ((mk == 6) || (mk == 7)) {
			return xavEnvUnbounded()
		} else if (bo == nil) {
			return ext
		} else {
			return xavEnvAccExt(ext, xavEnvShift(bo, disp), w)
		}
	}()
	if ((!(vt == 0)) &&
		((mk == 3) ||
			(mk == 4) ||
			(mk == 5) ||
			(op == 17) ||
			(op == 18) ||
			(op == 71) ||
			(op == 54) ||
			(op == 55) ||
			(op == 243) ||
			(op == 244) ||
			(!(xw == 0)))) {
		return s, xavEnvUnbounded()
	} else if (mk >= 1) {
		return xavEnvKill(s, wm), ext1
	} else {
		return xavEnvXDef(ins, op, s), ext1
	}
}

// Extent step of x86-64 instruction `ins` = `imap[i]` from state `s` with extent `ext`: (values state extent).
// local
func xavEnvXStep(ins []any, s []any, ext int64, masks XaiStrIntMap, imap XaiInstVec, i int64) ([]any, int64) {
	op := alHead(ins)
	if ((op == 9) || (op == 59)) {
		return xavEnvXCall(ins, s, ext, masks, imap, i)
	} else if (((op == 7) || (op == 8)) && alEqual(xavI1(ins), "rt_x64_wr_slow")) {
		return s, xavEnvUnbounded()
	} else if (op == 53) {
		if ((alAt(s, 0) & 1989) == 0) {
			return xavEnvKill(s, 2051), ext
		} else {
			return s, xavEnvUnbounded()
		}
	} else {
		rm, wm, _, xw := xavAmirRwMasks(ins)
		if ((alAt(s, 0) & rm) == 0) {
			return xavEnvKill(s, wm), ext
		} else {
			return xavEnvXRead(ins, op, s, ext, rm, wm, xw)
		}
	}
}

// xav-env-x-step over the instructions `imap[i..e)` of one block; a state without environment pointers stays so.
// local
func xavEnvXBlk(imap XaiInstVec, i int64, e int64, s []any, ext int64, masks XaiStrIntMap) ([]any, int64) {
	if ((i >= e) || (alAt(s, 0) == 0) || (ext >= xavEnvUnbounded())) {
		return s, ext
	} else {
		s2, e2 := xavEnvXStep(alAt(imap, i), s, ext, masks, imap, i)
		return xavEnvXBlk(imap, alWrap((i + 1)), e, s2, e2, masks)
	}
}

// Worklist of the x86-64 capture extent over the blocks of `cx` = `(vec imap bmap nb l2b llist fn-name has-jtbl
// jtbl-map masks)` (in-states `ins-m`): the extent, unbounded when a reached block's successors are unresolved or `steps`
// runs out.
// local
func xavEnvXWl(wl []any, insM map[any]any, ext int64, cx []any, steps int64) int64 {
	if (wl == nil) {
		return ext
	} else if ((steps <= 0) || (ext >= xavEnvUnbounded())) {
		return xavEnvUnbounded()
	} else {
		b := alHead(wl)
		br := alAt(alAt(cx, 1), b)
		s2, e2 := xavEnvXBlk(alAt(cx, 0), alHead(br), alTail(br), alGet(insM, b), ext, alAt(cx, 8))
		if (alAt(s2, 0) == 0) {
			return xavEnvXWl(alTail(wl), insM, e2, cx, alWrap((steps - 1)))
		} else {
			succs, _, err, _ := xavAmirBlockSuccs(
	b,
	alAt(cx, 2),
	alAt(cx, 1),
	alAt(cx, 0),
	alAt(cx, 4),
	alAt(cx, 3),
	alAt(cx, 5),
	alAt(cx, 6),
	alAt(cx, 7),
)
			if (!(err == nil)) {
				return xavEnvUnbounded()
			} else {
				m2, wl2 := xavEnvProp(succs, s2, insM, alTail(wl))
				return xavEnvXWl(wl2, m2, e2, cx, alWrap((steps - 1)))
			}
		}
	}
}

// Capture extent of the x86-64 r10 reader `fe` (its xav-index-fn result `idx-res`, `masks` the dump's live-on-entry
// masks): r10 holds the environment at offset 0 on entry.
// local
func xavAmirEnvExtent(fe any, idxRes any, masks XaiStrIntMap) int64 {
	fnName := alStr(nth(0, fe))
	nb := nth(3, idxRes)
	l2b := nth(4, idxRes)
	hasJtbl := (xavListLen(fe) == 6)
	jmap := func() any {
		if alTruthy(hasJtbl) {
			jok, _, jm, _ := xavAmirBuildJtblMap(nth(5, fe), l2b, fnName, map[any]any{}, map[any]any{})
			if alTruthy(jok) {
				return jm
			} else {
				return map[any]any{}
			}
		} else {
			return map[any]any{}
		}
	}()
	if (nb <= 0) {
		return xavEnvUnbounded()
	} else {
		return xavEnvXWl(
			[]any{0},
			alPut(map[any]any{}, 0, []any{xavBit(10), alPut(map[any]any{}, 10, 0)}),
			0,
			[]any{nth(1, idxRes), nth(2, idxRes), nb, l2b, nth(5, idxRes), fnName, hasJtbl, jmap, masks},
			alWrap((64 + alWrap((40 * nb)))),
		)
	}
}

// Capture extents of the r10 readers `readers` among the function entries `fents` (their xav-index-fn results in
// `icache`, `masks` the live-on-entry masks), folded into `acc`: rt-tbls slot 12, read by xav-amir-alloc-clo-err.
// local
func xavAmirEnvExtents(fents []any, readers XaiStrSet, icache map[any]any, masks XaiStrIntMap, acc XaiStrIntMap) XaiStrIntMap {
	if (!pairp(fents)) {
		return acc
	} else {
		fn := func() any { if pairp(alHead(fents)) { return alStr(nth(0, alHead(fents))) }; return "" }()
		return xavAmirEnvExtents(
			alTail(fents),
			readers,
			icache,
			masks,
			func() any { if (alHas(readers, fn) && alHas(icache, fn)) { return alPut(acc, fn, xavAmirEnvExtent(alHead(fents), alGet(icache, fn), masks)) }; return acc }(),
		)
	}
}

// AArch64 memory operand of `ins` for the capture extent: (values base off width wb), `base` -1 when no GPR addresses
// memory, `width` -1 for a register-offset, acquire / release, exclusive or atomic access (unbounded through an
// environment pointer) and `wb` the base writeback of `ldp-post` / `stp-pre` (else 0).
// local
func xavEnvAMem(ins []any) (int64, int64, int64, int64) {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("ldr-s"), alSym("ldr-q"), alSym("ldur-x"), alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("ldur-s"), alSym("ldur-q"):
		return xavI2(ins), xavI3(ins), xavA64LoadWidth(op), 0
	case alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off"):
		return xavI3(ins), xavA64LoadOff(ins), xavA64LoadWidth(op), 0
	case alSym("ldp-post"):
		return xavI3(ins), 0, 16, alWrap((8 * xavI4(ins)))
	case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
		return xavI2(ins), 0, -1, 0
	case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return xavI3(ins), 0, -1, 0
	default:
		isSt, base, lo, hi := xavA64StoreSpan(ins)
		if alTruthy(isSt) {
			return base, lo, alWrap((hi - lo)), func() any { if alEq(op, alSym("stp-pre")) { return lo }; return 0 }()
		} else {
			return -1, 0, 0, 0
		}
	}
}

// AArch64 argument registers x0..x7 a direct call to `tgt` may read: the arguments of a runtime routine (its SysV
// mask, xav-amir-rt-use-mask, mapped to x0..x5; a rax or r11 operand stands for all eight), else all eight.
// local
func xavEnvAUseMask(tgt any) int64 {
	if (!(stringp(tgt) && alTruthy(stringEqAt(tgt, 0, "rt_")))) {
		return 255
	} else if alEqual(tgt, "rt_tail_guard_chk") {
		return 1
	} else {
		m := xavAmirRtUseMask(tgt)
		if (!((m & 2049) == 0)) {
			return 255
		} else {
			return ((func() any { if ((m & 128) == 0) { return 0 }; return 1 }() | func() any { if ((m & 64) == 0) { return 0 }; return 2 }()) | ((func() any { if ((m & 4) == 0) { return 0 }; return 4 }() | func() any { if ((m & 2) == 0) { return 0 }; return 8 }()) | (func() any { if ((m & 256) == 0) { return 0 }; return 16 }() | func() any { if ((m & 512) == 0) { return 0 }; return 32 }())))
		}
	}
}

// Argument registers x0..x(K-1) of the closure call through `r` (code word phase `code`) before `imap[i + 1]`, the
// analog of xav-amir-clo-arity-mask: `r` last written by the code-word load `ldur-x r c 4`, then `c` (followed through
// `mov-rr` copies) past the arity guard `ldur-x t c 12; cmp-i t K; bcond ne` (K 0..8) or the zero-arity guard
// `ldur-x t c 12; cbnz t` proves K arguments; a label, call, other write or the scan limit `rem` first leaves all
// eight (255).
func xavEnvACloUse(imap []any, i int64, rem int64, r int64, code bool) int64 {
	if ((i < 0) || (rem < 0)) {
		return 255
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alEq(op, alSym("lbl")) || alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
			return 255
		} else if ((!alTruthy(code)) && alEq(op, alSym("bcond")) && alEqual(xavI1(ins), "ne") && (i >= 2)) {
			cmp := alAt(imap, alWrap((i - 1)))
			ld := alAt(imap, alWrap((i - 2)))
			if (alEq(alHead(cmp), alSym("cmp-i")) &&
				alEq(alHead(ld), alSym("ldur-x")) &&
				alEqual(xavI1(cmp), xavI1(ld)) &&
				alEqual(xavI2(ld), r) &&
				alEqual(xavI3(ld), 12) &&
				(!(alEqual(xavI1(ld), r))) &&
				alTruthy(fixnump(xavI2(cmp))) &&
				(xavI2(cmp) >= 0) &&
				(xavI2(cmp) <= 8)) {
				return alWrap((xavBit(xavI2(cmp)) - 1))
			} else {
				return xavEnvACloUse(imap, alWrap((i - 1)), alWrap((rem - 1)), r, code)
			}
		} else if ((!alTruthy(code)) &&
			alEq(op, alSym("cbnz")) &&
			(i >= 1) &&
			alTruthy(func() any {
				ld := alAt(imap, alWrap((i - 1)))
				return (alEq(alHead(ld), alSym("ldur-x")) &&
					alEqual(xavI1(ld), xavI1(ins)) &&
					alEqual(xavI2(ld), r) &&
					alEqual(xavI3(ld), 12) &&
					(!(alEqual(xavI1(ld), r))))
			}())) {
			return 0
		} else if ((xavA64GprWriteMask(ins) & xavBit(r)) == 0) {
			return xavEnvACloUse(imap, alWrap((i - 1)), alWrap((rem - 1)), r, code)
		} else if (alTruthy(code) &&
			alEq(op, alSym("ldur-x")) &&
			alEqual(xavI1(ins), r) &&
			alEqual(xavI3(ins), 4) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) < 31) &&
			(!(alEqual(xavI2(ins), r)))) {
			return xavEnvACloUse(imap, alWrap((i - 1)), alWrap((rem - 1)), xavI2(ins), nil)
		} else if ((!alTruthy(code)) &&
			alEq(op, alSym("mov-rr")) &&
			alEqual(xavI1(ins), r) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) < 31)) {
			return xavEnvACloUse(imap, alWrap((i - 1)), alWrap((rem - 1)), xavI2(ins), nil)
		} else {
			return 255
		}
	}
}

// AArch64 analog of xav-env-x-call for `bl` / `blr` at `imap[i]`: the call clobbers its write mask, an environment
// pointer in an argument register the callee may read (a runtime routine's arguments, a closure call's guarded arity,
// else all eight; never x9) comes back in x0..x7 at an unknown offset, and a `blr` through one is unbounded.
// local
func xavEnvACall(ins []any, s []any, ext int64, imap []any, i int64) ([]any, int64) {
	use := func() any {
		if alEq(alHead(ins), alSym("bl")) {
			return xavEnvAUseMask(xavI1(ins))
		} else if alTruthy(fixnump(xavI1(ins))) {
			return xavEnvACloUse(imap, alWrap((i - 1)), 32, xavI1(ins), true)
		} else {
			return 255
		}
	}()
	k := xavEnvKill(s, xavA64GprWriteMask(ins))
	if (alEq(alHead(ins), alSym("blr")) && (!(xavEnvOff(s, xavI1(ins)) == nil))) {
		return s, xavEnvUnbounded()
	} else if ((alAt(s, 0) & use) == 0) {
		return k, ext
	} else {
		return xavEnvUnkMask(k, 255, 0), ext
	}
}

// Environment registers written by AArch64 instruction `ins` that reads one as a value and accesses no memory:
// `mov-rr` copies, `add` / `sub` immediates shift (x31 is sp, never an environment pointer), `csel` joins both
// sources, and any other write may hold an environment-derived word of unknown offset.
// local
func xavEnvADef(ins []any, s []any) []any {
	op := alHead(ins)
	d := xavI1(ins)
	if (!(alTruthy(fixnump(d)) && (d >= 0) && (d < 31))) {
		return xavEnvUnkMask(s, xavA64GprWriteMask(ins), 0)
	} else if alEq(op, alSym("mov-rr")) {
		return xavEnvPut(s, d, xavEnvOff(s, xavI2(ins)))
	} else if (alEq(op, alSym("add-i")) ||
		alEq(op, alSym("sub-i")) ||
		alEq(op, alSym("add-i12")) ||
		alEq(op, alSym("sub-i12"))) {
		k := xavI3(ins)
		mag := func() any { if (alTruthy(fixnump(k)) && (alEq(op, alSym("add-i12")) || alEq(op, alSym("sub-i12")))) { return alWrap((k * 4096)) }; return k }()
		return xavEnvPut(
			s,
			d,
			xavEnvShift(
				xavEnvOff(s, xavI2(ins)),
				func() any {
					if (!alTruthy(fixnump(mag))) {
						return nil
					} else if (alEq(op, alSym("add-i")) || alEq(op, alSym("add-i12"))) {
						return mag
					} else {
						return alWrap((0 - mag))
					}
				}(),
			),
		)
	} else if alEq(op, alSym("csel")) {
		return xavEnvPut(s, d, xavEnvJoinOff(xavEnvOff(s, xavI2(ins)), xavEnvOff(s, xavI3(ins))))
	} else {
		return xavEnvUnkMask(s, xavA64GprWriteMask(ins), 0)
	}
}

// Extent step of AArch64 instruction `ins` = `imap[i]` from state `s` (xav-env-x-step's analog): an access through an
// environment pointer widens the extent (register-offset, ordered or atomic ones: unbounded), one stored, moved to a
// global or into an FP/SIMD register is unbounded, a memory access defines its destinations with loaded words (a
// writeback base keeps its pointer, shifted), and a value read defines through xav-env-a-def.
// local
func xavEnvAStep(ins []any, s []any, ext int64, imap []any, i int64) ([]any, int64) {
	op := alHead(ins)
	if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
		return xavEnvACall(ins, s, ext, imap, i)
	} else {
		base, off, w, wb := xavEnvAMem(ins)
		tv := (alAt(s, 0) & xavA64GprValReadMask(ins))
		bo := xavEnvOff(s, base)
		ti := xavEnvOff(s, xavA64DynIndex(ins))
		if ((tv == 0) && (bo == nil) && (ti == nil)) {
			return xavEnvKill(s, xavA64GprWriteMask(ins)), ext
		} else if ((w < 0) || (!(ti == nil))) {
			return s, xavEnvUnbounded()
		} else if ((!(tv == 0)) &&
			((base >= 0) ||
				alEq(op, alSym("adr-str-x")) ||
				alEq(op, alSym("fmov-dx")) ||
				alEq(op, alSym("fmov-sx")) ||
				alEq(op, alSym("scvtf-dx")) ||
				alEq(op, alSym("v-dup-gpr")))) {
			return s, xavEnvUnbounded()
		} else if (base >= 0) {
			k := xavEnvKill(s, xavA64GprWriteMask(ins))
			return func() any { if ((wb == 0) || (bo == nil) || (base == 31)) { return k }; return xavEnvPut(k, base, xavEnvShift(bo, wb)) }(), func() any { if (bo == nil) { return ext }; return xavEnvAccExt(ext, xavEnvShift(bo, off), w) }()
		} else {
			return xavEnvADef(ins, s), ext
		}
	}
}

// xav-env-a-step over `imap[i..e)` of one AArch64 block (a state without environment pointers stays so).
// local
func xavEnvABlk(imap []any, i int64, e int64, s []any, ext int64) ([]any, int64) {
	if ((i >= e) || (alAt(s, 0) == 0) || (ext >= xavEnvUnbounded())) {
		return s, ext
	} else {
		s2, e2 := xavEnvAStep(alAt(imap, i), s, ext, imap, i)
		return xavEnvABlk(imap, alWrap((i + 1)), e, s2, e2)
	}
}

// Worklist of the AArch64 capture extent over liveness CFG `cfg` (xav-a64-x9-cfg; its successors xav-a64-x9-succs,
// every address-taken handler block included, so a handler sees what any block may hold).
// local
func xavEnvAWl(wl []any, insM map[any]any, ext int64, cfg []any, steps int64) int64 {
	if (wl == nil) {
		return ext
	} else if ((steps <= 0) || (ext >= xavEnvUnbounded())) {
		return xavEnvUnbounded()
	} else {
		b := alHead(wl)
		imap := nth(0, cfg)
		bmap := nth(1, cfg)
		br := alAt(bmap, b)
		s2, e2 := xavEnvABlk(imap, alHead(br), alTail(br), alGet(insM, b), ext)
		if (alAt(s2, 0) == 0) {
			return xavEnvAWl(alTail(wl), insM, e2, cfg, alWrap((steps - 1)))
		} else {
			m2, wl2 := xavEnvProp(
	xavA64X9Succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)),
	s2,
	insM,
	alTail(wl),
)
			return xavEnvAWl(wl2, m2, e2, cfg, alWrap((steps - 1)))
		}
	}
}

// Capture extents of the x9 readers of `cfgs` (`(name . cfg)` pairs; `env` marks the readers, xav-a64-env-fn-p),
// folded into `acc`: x9 holds the environment at offset 0 on entry.
func xavA64EnvExtents(cfgs []any, env XaiStrSet, acc XaiStrIntMap) XaiStrIntMap {
	if (cfgs == nil) {
		return acc
	} else {
		nm := alHead(alHead(cfgs))
		cfg := alTail(alHead(cfgs))
		return xavA64EnvExtents(
			alTail(cfgs),
			env,
			func() any {
				if (pairp(cfg) && alTruthy(xavA64EnvFnP(nm, env)) && (nth(2, cfg) > 0)) {
					return alPut(acc, nm, xavEnvAWl(
						[]any{0},
						alPut(map[any]any{}, 0, []any{xavBit(9), alPut(map[any]any{}, 9, 0)}),
						0,
						cfg,
						alWrap((64 + alWrap((40 * nth(2, cfg))))),
					))
				} else {
					return acc
				}
			}(),
		)
	}
}

// The value the last same-block write of GPR `r` before `imap[i]` gave it (scanning back at most `rem` instructions,
// following `mov-rr` copies): the label of an `adr-lbl` (`want-lbl`) or the constant of a `movz`, else nil (a label,
// branch, call, any other write or the limit first).
func xavA64BlkRegSrc(imap []any, i int64, r int64, rem int64, wantLbl bool) any {
	if ((i < 0) || (rem < 0)) {
		return nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alTruthy(xavA64TermOpP(op))) {
			return nil
		} else if ((xavA64GprWriteMask(ins) & xavBit(r)) == 0) {
			return xavA64BlkRegSrc(imap, alWrap((i - 1)), r, alWrap((rem - 1)), wantLbl)
		} else if (alEq(op, alSym("mov-rr")) && alTruthy(fixnump(xavI2(ins))) && (xavI2(ins) < 31)) {
			return xavA64BlkRegSrc(imap, alWrap((i - 1)), xavI2(ins), alWrap((rem - 1)), wantLbl)
		} else if (alTruthy(wantLbl) && alEq(op, alSym("adr-lbl")) && stringp(xavI2(ins))) {
			return xavI2(ins)
		} else if ((!alTruthy(wantLbl)) &&
			alEq(op, alSym("movz")) &&
			alTruthy(fixnump(xavI2(ins))) &&
			alTruthy(fixnump(xavI3(ins)))) {
			return alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins)))))
		} else {
			return nil
		}
	}
}

// GPR mask (x0..x30) of the registers AArch64 `ins` reads: its value operands plus its memory base and index.
// local
func xavA64ArgReadMask(ins []any) int64 {
	base, _, _, _ := xavEnvAMem(ins)
	di := xavA64DynIndex(ins)
	return (xavA64GprValReadMask(ins) | (func() any { if ((base >= 0) && (base < 31)) { return xavBit(base) }; return 0 }() | func() any { if ((di >= 0) && (di < 31)) { return xavBit(di) }; return 0 }()))
}

// True when `imap[i..i+13)` (inside `[i, e)`) is the exact AArch64 `h.catch-ret` save/restore bracket around
// `rt_arena_unwind_to` (`stp-pre` x0..x7 + x9/x30, `ldr-x 0 9 8; mov-rr 1 9; bl rt_arena_unwind_to`, `ldp-post` back),
// which preserves `x0..x7` identically without consuming dead argument lanes.
func xavA64ArenaUwBracketP(imap []any, i int64, e int64) bool {
	return ((alWrap((i + 13)) <= e) &&
		alEqual(alAt(imap, i), []any{alSym("stp-pre"), 0, 1, 31, -2}) &&
		alEqual(alAt(imap, alWrap((i + 1))), []any{alSym("stp-pre"), 2, 3, 31, -2}) &&
		alEqual(alAt(imap, alWrap((i + 2))), []any{alSym("stp-pre"), 4, 5, 31, -2}) &&
		alEqual(alAt(imap, alWrap((i + 3))), []any{alSym("stp-pre"), 6, 7, 31, -2}) &&
		alEqual(alAt(imap, alWrap((i + 4))), []any{alSym("stp-pre"), 9, 30, 31, -2}) &&
		alEqual(alAt(imap, alWrap((i + 5))), []any{alSym("ldr-x"), 0, 9, 8}) &&
		alEqual(alAt(imap, alWrap((i + 6))), []any{alSym("mov-rr"), 1, 9}) &&
		alEqual(alAt(imap, alWrap((i + 7))), []any{alSym("bl"), "rt_arena_unwind_to"}) &&
		alEqual(alAt(imap, alWrap((i + 8))), []any{alSym("ldp-post"), 9, 30, 31, 2}) &&
		alEqual(alAt(imap, alWrap((i + 9))), []any{alSym("ldp-post"), 6, 7, 31, 2}) &&
		alEqual(alAt(imap, alWrap((i + 10))), []any{alSym("ldp-post"), 4, 5, 31, 2}) &&
		alEqual(alAt(imap, alWrap((i + 11))), []any{alSym("ldp-post"), 2, 3, 31, 2}) &&
		alEqual(alAt(imap, alWrap((i + 12))), []any{alSym("ldp-post"), 0, 1, 31, 2}))
}

// True when `imap[s..i)` contains a multi-value count store `[x28 + 216]` (whose delivered lanes `x1..x(K-1)` were
// already recorded by `xav-a64-arg-xfer-use`).
// local
func xavA64BlkHasMvCntStoreP(imap []any, s int64, i int64) bool {
	if (s >= i) {
		return nil
	} else {
		ins := alAt(imap, s)
		if (pairp(ins) &&
			(alEq(alHead(ins), alSym("str-x")) || alEq(alHead(ins), alSym("stur-x"))) &&
			alEqual(xavI2(ins), 28) &&
			alEqual(xavI3(ins), 216)) {
			return true
		} else {
			return xavA64BlkHasMvCntStoreP(imap, alWrap((s + 1)), i)
		}
	}
}

// Argument registers (x0..x7 mask) the transfer `ins` = `imap[i]` of the block starting at `s` passes beyond its value
// operands to a non-user target: a runtime routine's arguments (rt_tail_guard: the arity guard of the code word in
// x10), a closure call or tail its guarded arity (a verified jump-table `br` none; an inline catch unwind tail `x0`
// once `[x28 + 216]` was stored in the block, else all eight), `ret` x0, a multi-value count store [x28 + 216] of an
// adjacent `movz` count K x1..x(K-1) (else x1..x7); 0 for anything else.
// local
func xavA64ArgXferUse(imap []any, s int64, i int64, ins []any, op any, tgt any, rt bool) int64 {
	if (alTruthy(rt) && alEqual(tgt, "rt_tail_guard")) {
		return xavEnvACloUse(imap, alWrap((i - 1)), 32, 10, true)
	} else if alTruthy(rt) {
		return xavEnvAUseMask(tgt)
	} else if alEq(op, alSym("blr")) {
		if alTruthy(fixnump(xavI1(ins))) {
			return xavEnvACloUse(imap, alWrap((i - 1)), 32, xavI1(ins), true)
		} else {
			return 255
		}
	} else if alEq(op, alSym("br")) {
		jt, _, _ := xavA64MatchJtblBr(imap, s, i, xavI1(ins))
		if alTruthy(jt) {
			return 0
		} else if (xavA64CatchUnwindLen(imap, s, alWrap((i + 1))) > 0) {
			if alTruthy(xavA64BlkHasMvCntStoreP(imap, s, i)) {
				return 1
			} else {
				return 255
			}
		} else if alTruthy(fixnump(xavI1(ins))) {
			return xavEnvACloUse(imap, alWrap((i - 1)), 32, xavI1(ins), true)
		} else {
			return 255
		}
	} else if alEq(op, alSym("ret")) {
		return 1
	} else if ((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) &&
		alEqual(xavI2(ins), 28) &&
		alEqual(xavI3(ins), 216)) {
		k := func() any { if (i > 0) { return xavA64BlkRegSrc(imap, alWrap((i - 1)), xavI1(ins), 64, nil) }; return nil }()
		if (alTruthy(fixnump(k)) && (k >= 1) && (k <= 8)) {
			return alWrap((xavBit(k) - 2))
		} else {
			return 254
		}
	} else {
		return 0
	}
}

// Return the bitmask of `x1..x7` saved by an ISR prologue store `ins = imap[i]` whose private frame slot is only
// restored verbatim in pure epilogue tails (never read/aliased in the body, no `[x28 + 216]` MV count store).
// local
func xavA64ArgProSkip(imap []any, i int64, ins []any, bmap []any, l2b XaiStrIntMap) int64 {
	op := alHead(ins)
	n := alLen(imap)
	if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
		alEqual(xavI2(ins), 29) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alTruthy(fixnump(xavI3(ins)))) {
		r := xavI1(ins)
		sl := xavI3(ins)
		if ((r >= 1) &&
			(r <= 7) &&
			(sl >= -4096) &&
			(sl <= -8) &&
			alTruthy(xavA64RegSlotOkP(imap, 0, n, i, sl, r, nil, 0, bmap, l2b))) {
			return xavBit(r)
		} else {
			return 0
		}
	} else if (alEq(op, alSym("stp-off")) &&
		alEqual(xavI3(ins), 29) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alTruthy(fixnump(xavI2(ins))) &&
		alTruthy(fixnump(xavI4(ins))) &&
		(!(alEqual(xavI1(ins), xavI2(ins))))) {
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		sl := alWrap((8 * xavI4(ins)))
		m1 := func() any {
			if ((r1 >= 1) &&
				(r1 <= 7) &&
				(sl >= -4096) &&
				(sl <= -8) &&
				alTruthy(xavA64RegSlotOkP(imap, 0, n, i, sl, r1, nil, 0, bmap, l2b))) {
				return xavBit(r1)
			} else {
				return 0
			}
		}()
		m2 := func() any {
			if ((r2 >= 1) &&
				(r2 <= 7) &&
				(alWrap((sl + 8)) >= -4096) &&
				(alWrap((sl + 8)) <= -8) &&
				alTruthy(xavA64RegSlotOkP(imap, 0, n, i, alWrap((sl + 8)), r2, nil, 0, bmap, l2b))) {
				return xavBit(r2)
			} else {
				return 0
			}
		}()
		return (m1 | m2)
	} else {
		return 0
	}
}

// Argument summary of AArch64 block `imap[i..e)` (start `s`): (values use def callees), `use` the x0..x7 it reads before
// writing them, `def` those it writes (a call all eight) and `callees` its `(user-target . available-mask)` calls and
// tail transfers (an `rt_tail_guard` to a same-block `adr-lbl x10` of a user function counts as one; a verified
// `rt_arena_unwind_to` save/restore bracket is a transparent identity on `x0..x7`; pure ISR prologue saves of `x1..x7`
// in block 0 restored only in epilogue tails do not count as argument reads).
// local
func xavA64ArgBlk(imap []any, s int64, i int64, e int64, bmap []any, l2b XaiStrIntMap, entryP bool, use int64, def_2 int64, cs []any) (int64, int64, []any) {
	if (i >= e) {
		return use, def_2, cs
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alEq(op, alSym("stp-pre")) && alTruthy(xavA64ArenaUwBracketP(imap, i, e))) {
			return xavA64ArgBlk(imap, s, alWrap((i + 13)), e, bmap, l2b, entryP, use, def_2, cs)
		} else {
			avail := (255 & (def_2 ^ -1))
			tgt := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("b"), alSym("bl"):
					return xavI1(ins)
				case alSym("bcond"), alSym("cbz"), alSym("cbnz"):
					return xavI2(ins)
				case alSym("tbz"), alSym("tbnz"):
					return xavI3(ins)
				default:
					return nil
				}
			}()
			far := (stringp(tgt) && (!(alHas(l2b, xavLblKey(tgt)))))
			rt := alAnd(far, func() any { return stringEqAt(tgt, 0, "rt_") })
			tg := func() any { if (alTruthy(rt) && alEqual(tgt, "rt_tail_guard")) { return xavA64BlkRegSrc(imap, alWrap((i - 1)), 10, 256, true) }; return nil }()
			tgu := (stringp(tg) && (!(alTruthy(stringEqAt(tg, 0, "rt_")))))
			xu := func() any { if alTruthy(tgu) { return 0 }; return xavA64ArgXferUse(imap, s, i, ins, op, tgt, rt) }()
			pskip := func() any { if alTruthy(entryP) { return xavA64ArgProSkip(imap, i, ins, bmap, l2b) }; return 0 }()
			rm := ((xavA64ArgReadMask(ins) & 255) & (pskip ^ -1))
			u1 := (use | ((rm | xu) & avail))
			return xavA64ArgBlk(
				imap,
				s,
				alWrap((i + 1)),
				e,
				bmap,
				l2b,
				entryP,
				u1,
				func() any { if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) { return (def_2 | 255) }; return (def_2 | (xavA64GprWriteMask(ins) & 255)) }(),
				func() any {
					if alTruthy(tgu) {
						return alCons(alCons(tg, avail), cs)
					} else if (alTruthy(far) && (!alTruthy(rt))) {
						return alCons(alCons(tgt, avail), cs)
					} else {
						return cs
					}
				}(),
			)
		}
	}
}

// Block summaries `(vec use def succs callees)` of liveness CFG `cfg` (xav-a64-x9-cfg) from block `b` up, consed onto
// `acc` in reverse block order.
// local
func xavA64ArgSums(cfg []any, b int64, acc []any) []any {
	if (b >= nth(2, cfg)) {
		return acc
	} else {
		imap := nth(0, cfg)
		bmap := nth(1, cfg)
		br := alAt(bmap, b)
		u, d, cs := xavA64ArgBlk(imap, alHead(br), alHead(br), alTail(br), bmap, nth(3, cfg), (b == 0), 0, 0, nil)
		return xavA64ArgSums(
			cfg,
			alWrap((b + 1)),
			alCons([]any{
				u,
				d,
				xavA64X9Succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)),
				cs,
			}, acc),
		)
	}
}

// Union of the argument masks of successors `succs` in `lin` (catch handlers of `addr` excluded: the unwinder enters
// them with its own x0..x7) and of the `(callee . available)` contributions `cs` under the callee masks `masks`.
// local
func xavA64ArgOut(succs []any, addr []any, lin map[any]any, cs []any, masks XaiStrIntMap) int64 {
	return (xavListFold(
		func(acc int64, sb int64) int64 {
			if alTruthy(xavAmirHasBlkP(addr, sb)) {
				return acc
			} else {
				return (acc | alMapGetOr(lin, sb, 0))
			}
		},
		0,
		succs,
	) | xavListFold(
		func(acc int64, c any) int64 {
			return (acc | (alMapGetOr(masks, alHead(c), 255) & alTail(c)))
		},
		0,
		cs,
	))
}

// One backward pass over the summaries `bs` (block `b` down to 0): (values lin changed).
// local
func xavA64ArgPass(bs []any, b int64, addr []any, masks XaiStrIntMap, lin map[any]any, chg bool) (map[any]any, bool) {
	if (b < 0) {
		return lin, chg
	} else {
		v := alAt(bs, b)
		out := xavA64ArgOut(alAt(v, 2), addr, lin, nil, masks)
		nv := (alAt(v, 0) | (xavA64ArgOut(nil, addr, lin, alAt(v, 3), masks) | (out & (alAt(v, 1) ^ -1))))
		if ((nv & 255) == alMapGetOr(lin, b, 0)) {
			return xavA64ArgPass(bs, alWrap((b - 1)), addr, masks, lin, chg)
		} else {
			return xavA64ArgPass(bs, alWrap((b - 1)), addr, masks, alPut(lin, b, (nv & 255)), true)
		}
	}
}

// Entry argument mask of one function's summaries `bs` (`addr` its handler blocks) under callee masks `masks`: the
// iterated backward passes, all eight when `k` passes do not converge.
// local
func xavA64ArgFn(bs []any, addr []any, masks XaiStrIntMap, lin map[any]any, k int64) int64 {
	l2, chg := xavA64ArgPass(bs, alWrap((alLen(bs) - 1)), addr, masks, lin, nil)
	if (!alTruthy(chg)) {
		return alNarrow[int64](alMapGetOr(l2, 0, 0))
	} else if (k > 0) {
		return xavA64ArgFn(bs, addr, masks, l2, alWrap((k - 1)))
	} else {
		return 255
	}
}

// Add unique valid in-module callees from `tgts` of caller `nm` into `callers` map and count them into `deg`.
// local
func xavA64CgAddEdges(nm string, tgts []any, cfgm map[any]any, seen XaiStrSet, callers map[any]any, deg int64) (map[any]any, int64) {
	if (tgts == nil) {
		return callers, deg
	} else {
		t0 := alHead(tgts)
		if ((!stringp(t0)) || alEqual(t0, nm) || alHas(seen, t0) || (!(alHas(cfgm, t0)))) {
			return xavA64CgAddEdges(nm, alTail(tgts), cfgm, seen, callers, deg)
		} else {
			return xavA64CgAddEdges(
				nm,
				alTail(tgts),
				cfgm,
				alPut(seen, t0, true),
				alPut(callers, t0, alCons(nm, alMapGetOr(callers, t0, nil))),
				alWrap((deg + 1)),
			)
		}
	}
}

// Build `(values callers outdeg)` across `cfgs` over in-module direct/address-taken edges (`nth 6 cfg`).
// local
func xavA64CgBuild(cfgs []any, cfgm map[any]any, callers map[any]any, outdeg XaiStrIntMap) (map[any]any, XaiStrIntMap) {
	if (cfgs == nil) {
		return callers, outdeg
	} else {
		c := alHead(cfgs)
		nm := alHead(c)
		cfg := alTail(c)
		if (!pairp(cfg)) {
			return xavA64CgBuild(alTail(cfgs), cfgm, callers, outdeg)
		} else {
			c1, d := xavA64CgAddEdges(nm, nth(6, cfg), cfgm, map[any]any{}, callers, 0)
			return xavA64CgBuild(alTail(cfgs), cfgm, c1, alPut(outdeg, nm, d))
		}
	}
}

// Decrement Kahn out-degrees for `cs` (callers of a finished callee), pushing newly zero-degree callers onto `qb`.
// local
func xavA64CgKahnDec(cs []any, outdeg XaiStrIntMap, qb []any) (XaiStrIntMap, []any) {
	if (cs == nil) {
		return outdeg, qb
	} else {
		c := alHead(cs)
		d := alWrap((alMapGetOr(outdeg, c, 1) - 1))
		return xavA64CgKahnDec(
			alTail(cs),
			alPut(outdeg, c, d),
			func() any { if (d == 0) { return alCons(c, qb) }; return qb }(),
		)
	}
}

// Kahn callee-first topological sort loop over FIFO queue `(qf, qb)`, returning `(values ord-rev done)`.
// local
func xavA64CgKahnLoop(qf []any, qb []any, callers map[any]any, outdeg XaiStrIntMap, ordRev []any, done XaiStrSet) ([]any, XaiStrSet) {
	if ((qf == nil) && (qb == nil)) {
		return ordRev, done
	} else if (qf == nil) {
		return xavA64CgKahnLoop(reverse(qb), nil, callers, outdeg, ordRev, done)
	} else {
		u := alHead(qf)
		if alHas(done, u) {
			return xavA64CgKahnLoop(alTail(qf), qb, callers, outdeg, ordRev, done)
		} else {
			od1, qb1 := xavA64CgKahnDec(alMapGetOr(callers, u, nil), outdeg, qb)
			return xavA64CgKahnLoop(alTail(qf), qb1, callers, od1, alCons(u, ordRev), alPut(done, u, true))
		}
	}
}

// Append any cyclic functions of `cfgs` not yet in `done` to `ord-rev` and return callee-first list.
// local
func xavA64CgAppendRem(cfgs []any, done XaiStrSet, ordRev []any) []any {
	if (cfgs == nil) {
		return reverse(ordRev)
	} else {
		c := alHead(cfgs)
		nm := alHead(c)
		return xavA64CgAppendRem(
			alTail(cfgs),
			done,
			func() any { if (pairp(alTail(c)) && (!(alHas(done, nm)))) { return alCons(nm, ordRev) }; return ordRev }(),
		)
	}
}

// Compute `(values order callers)` in O(V + E): `order` lists functions callee-before-caller via Kahn's algorithm
// (appending cycle members last), and `callers` maps each callee name to its unique in-module callers.
func xavA64CgOrderCallers(cfgs []any, cfgm map[any]any) ([]any, map[any]any) {
	callers, outdeg := xavA64CgBuild(cfgs, cfgm, map[any]any{}, map[any]any{})
	q0 := xavListFold(
		func(acc []any, c any) []any {
			if (pairp(alTail(c)) && (alMapGetOr(outdeg, alHead(c), 1) == 0)) {
				return alCons(alHead(c), acc)
			} else {
				return acc
			}
		},
		nil,
		cfgs,
	)
	ordRev, done := xavA64CgKahnLoop(q0, nil, callers, outdeg, nil, map[any]any{})
	return xavA64CgAppendRem(cfgs, done, ordRev), callers
}

// Enqueue callers `cs` that exist in `smap` and are not yet in `inq` onto FIFO tail `qb`.
// local
func xavA64WlPushNames(cs []any, smap map[any]any, qb []any, inq XaiStrSet) ([]any, XaiStrSet) {
	if (cs == nil) {
		return qb, inq
	} else {
		c := alHead(cs)
		if (alHas(inq, c) || (!(alHas(smap, c)))) {
			return xavA64WlPushNames(alTail(cs), smap, qb, inq)
		} else {
			return xavA64WlPushNames(alTail(cs), smap, alCons(c, qb), alPut(inq, c, true))
		}
	}
}

// Amortized-O(1) FIFO worklist computing entry argument masks (x0..x7) in callee-first order; fails closed to 255 on
// fuel exhaustion.
// local
func xavA64ArgWl(qf []any, qb []any, inq XaiStrSet, smap map[any]any, callers map[any]any, masks XaiStrIntMap, order []any, fuel int64) XaiStrIntMap {
	if ((qf == nil) && (qb == nil)) {
		return masks
	} else if (fuel <= 0) {
		return xavListFold(
			func(acc XaiStrIntMap, nm any) XaiStrIntMap {
				return alNarrow[XaiStrIntMap](alPut(acc, nm, 255))
			},
			masks,
			order,
		)
	} else if (qf == nil) {
		return xavA64ArgWl(reverse(qb), nil, inq, smap, callers, masks, order, fuel)
	} else {
		nm := alHead(qf)
		qf1 := alTail(qf)
		inq1 := alDel(inq, nm)
		e := alGet(smap, nm)
		ov := alMapGetOr(masks, nm, 0)
		nv := (ov | xavA64ArgFn(alHead(e), alTail(e), masks, map[any]any{}, alWrap((2 + alLen(alHead(e))))))
		if (nv == ov) {
			return xavA64ArgWl(qf1, qb, inq1, smap, callers, masks, order, alWrap((fuel - 1)))
		} else {
			qb1, inq2 := xavA64WlPushNames(alMapGetOr(callers, nm, nil), smap, qb, inq1)
			return xavA64ArgWl(qf1, qb1, inq2, smap, callers, alPut(masks, nm, nv), order, alWrap((fuel - 1)))
		}
	}
}

// Entry argument masks (x0..x7) of every function of the liveness CFGs `cfgs` (`(name . cfg)` pairs) in linear time.
func xavA64ArgMasks(cfgs []any) XaiStrIntMap {
	cfgm := xavListFold(
		func(acc map[any]any, c any) map[any]any {
			if pairp(alTail(c)) {
				return alNarrow[map[any]any](alPut(acc, alHead(c), alTail(c)))
			} else {
				return acc
			}
		},
		map[any]any{},
		cfgs,
	)
	smap := xavListFold(
		func(acc map[any]any, c any) map[any]any {
			if pairp(alTail(c)) {
				return alNarrow[map[any]any](alPut(acc, alHead(c), alCons(alApply(vec, reverse(xavA64ArgSums(alTail(c), 0, nil))), nth(4, alTail(c)))))
			} else {
				return acc
			}
		},
		map[any]any{},
		cfgs,
	)
	order, callers := xavA64CgOrderCallers(cfgs, cfgm)
	inq0 := xavListFold(
		func(acc XaiStrSet, nm any) XaiStrSet {
			return alNarrow[XaiStrSet](alPut(acc, nm, true))
		},
		map[any]any{},
		order,
	)
	m0 := xavListFold(
		func(acc XaiStrIntMap, nm any) XaiStrIntMap {
			return alNarrow[XaiStrIntMap](alPut(acc, nm, 0))
		},
		map[any]any{},
		order,
	)
	return xavA64ArgWl(
		order,
		nil,
		inq0,
		smap,
		callers,
		m0,
		order,
		alWrap((64 + alWrap((16 * xavListLen(order))))),
	)
}

// Number of argument registers x0..x(K-1) up to the last one x0..x7 mask `m` holds.
// local
func xavA64ArityNeed(m int64) int64 {
	if ((m & 255) == 0) {
		return 0
	} else {
		return alWrap((1 + xavA64HiBit((m & 255), 7)))
	}
}

// Index of the highest set bit of `m` at or below `b` (`m` non-zero).
// local
func xavA64HiBit(m int64, b int64) int64 {
	if ((b <= 0) || (!((m & xavBit(b)) == 0))) {
		return b
	} else {
		return xavA64HiBit(m, alWrap((b - 1)))
	}
}

// Why the transfer to rt_alloc_clo at `imap[i]` may not allocate its closure (xav-amir-alloc-clo-err's AArch64 analog
// over the dump's x9 readers `env`, their extents `ext` and the entry argument masks `am`), or nil: x0 must be a
// same-block `adr-lbl` of a function entry, x1 (arity) a same-block constant covering the argument registers its body
// reads, and x2 (nenv) a same-block constant covering the captured slots it reads.
// local
func xavA64AllocCloErr(imap []any, i int64, env XaiStrSet, ext XaiStrIntMap, am XaiStrIntMap, strictP bool) *string {
	l := xavA64BlkRegSrc(imap, alWrap((i - 1)), 0, 256, true)
	k := func() any { if stringp(l) { return alMapGetOr(ext, l, 0) }; return 0 }()
	need := func() any { if (stringp(l) && alHas(am, l)) { return xavA64ArityNeed(alGet(am, l)) }; return 0 }()
	arity := func() any { if (need > 0) { return xavA64BlkRegSrc(imap, alWrap((i - 1)), 1, 256, nil) }; return 0 }()
	nenv := func() any { if (k > 0) { return xavA64BlkRegSrc(imap, alWrap((i - 1)), 2, 256, nil) }; return 0 }()
	if (!stringp(l)) {
		return alCat("@", alStr(i), ": rt_alloc_clo code pointer x0 is not a same-block adr-lbl of a function entry")
	} else if ((!(alHas(env, l))) && (alTruthy(strictP) || alTruthy(xavAmirFnSameUnitP(l)))) {
		return alCat("@", alStr(i), ": rt_alloc_clo of ", l, ", a closure body this dump does not define (its captured slots are unknown)")
	} else if ((need > 0) && ((!alTruthy(fixnump(arity))) || (arity < need))) {
		return alCat("@", alStr(i), ": rt_alloc_clo of ", l, " declares arity ", func() any { if alTruthy(fixnump(arity)) { return alStr(arity) }; return "<no same-block constant>" }(), " in x1, but its body reads ", alStr(need), " argument registers")
	} else if (k == 0) {
		return nil
	} else if (k >= xavEnvUnbounded()) {
		return alCat("@", alStr(i), ": rt_alloc_clo of ", l, ", whose closure environment escapes or is read at an unknown offset")
	} else if (!alTruthy(fixnump(nenv))) {
		return alCat("@", alStr(i), ": rt_alloc_clo of ", l, " (its body reads ", alStr(k), " captured slots) with no same-block constant nenv in x2")
	} else if (nenv < k) {
		return alCat("@", alStr(i), ": rt_alloc_clo of ", l, " allocates ", alStr(nenv), " captured slots, but its body reads ", alStr(k))
	} else {
		return nil
	}
}

// First refusal (xav-a64-alloc-clo-err) among the rt_alloc_clo transfer sites of a function's `scl` list (the fixnum
// instruction indexes xav-a64-addr-tgts records next to its static closure labels), or nil.
// local
func xavA64AllocFirstErr(scl []any, imap []any, env XaiStrSet, ext XaiStrIntMap, am XaiStrIntMap, strictP bool) *string {
	if (scl == nil) {
		return nil
	} else if (!alTruthy(fixnump(alHead(scl)))) {
		return xavA64AllocFirstErr(alTail(scl), imap, env, ext, am, strictP)
	} else {
		e := xavA64AllocCloErr(imap, alHead(scl), env, ext, am, strictP)
		if (e == nil) {
			return xavA64AllocFirstErr(alTail(scl), imap, env, ext, am, strictP)
		} else {
			return e
		}
	}
}

// Loop of xav-a64-alloc-roots over the remaining `cfgs` with the entry argument masks `am`.
// local
func xavA64AllocRootsLoop(cfgs []any, env XaiStrSet, ext XaiStrIntMap, am XaiStrIntMap, strictP bool, roots any) map[any]any {
	if (cfgs == nil) {
		return roots
	} else {
		nm := alHead(alHead(cfgs))
		cfg := alTail(alHead(cfgs))
		e := func() any { if ((!pairp(cfg)) || alHas(roots, nm)) { return nil }; return xavA64AllocFirstErr(nth(8, cfg), nth(0, cfg), env, ext, am, strictP) }()
		return xavA64AllocRootsLoop(
			alTail(cfgs),
			env,
			ext,
			am,
			strictP,
			func() any { if (e == nil) { return roots }; return alPut(roots, nm, e) }(),
		)
	}
}

// Environment roots `roots` (xav-a64-env-roots) plus every function of `cfgs` whose rt_alloc_clo under-declares the
// arity or the captured slots of its closure body (xav-a64-alloc-first-err), mapped to the diagnostic suffix; reported
// like a root once the function's own body verifies (xav-a64-verify-fns-loop). Reuses precomputed argument masks `am`
// when non-nil, else computes them only for a dump with an rt_alloc_clo site.
func xavA64AllocRootsWithAm(cfgs []any, env XaiStrSet, ext XaiStrIntMap, am any, strictP bool, roots any) map[any]any {
	if (!(alTruthy(xavListFold(
		func(acc bool, c any) bool {
			return (alTruthy(acc) ||
				(pairp(alTail(c)) &&
					alTruthy(xavListFold(
						func(a bool, x any) bool {
							return (alTruthy(a) || alTruthy(fixnump(x)))
						},
						nil,
						nth(8, alTail(c)),
					))))
		},
		nil,
		cfgs,
	)))) {
		return roots
	} else {
		return xavA64AllocRootsLoop(
			cfgs,
			env,
			ext,
			func() any { if (am == nil) { return xavA64ArgMasks(cfgs) }; return am }(),
			strictP,
			roots,
		)
	}
}

// Compatibility wrapper for `xav-a64-alloc-roots-with-am` computing argument masks lazily only when `rt_alloc_clo` is present.
func xavA64AllocRoots(cfgs []any, env XaiStrSet, ext XaiStrIntMap, strictP bool, roots any) map[any]any {
	return xavA64AllocRootsWithAm(cfgs, env, ext, nil, strictP, roots)
}

// Compute `(values roots am)` where `am` is the dump's entry argument-mask map when `rt_alloc_clo` is present, else nil.
func xavA64AllocRootsAm(cfgs []any, env XaiStrSet, ext XaiStrIntMap, strictP bool, roots any) (map[any]any, any) {
	if (!(alTruthy(xavListFold(
		func(acc bool, c any) bool {
			return (alTruthy(acc) ||
				(pairp(alTail(c)) &&
					alTruthy(xavListFold(
						func(a bool, x any) bool {
							return (alTruthy(a) || alTruthy(fixnump(x)))
						},
						nil,
						nth(8, alTail(c)),
					))))
		},
		nil,
		cfgs,
	)))) {
		return roots, nil
	} else {
		am := xavA64ArgMasks(cfgs)
		return xavA64AllocRootsLoop(cfgs, env, ext, am, strictP, roots), am
	}
}

// Collect the `(name . cfg)` subgraph of `cfgm` reachable from worklist `wl` via each CFG's `tgts` (slot 6).
// local
func xavA64ReachCfgs(wl []any, cfgm map[any]any, seen XaiStrSet, acc []any) []any {
	if (wl == nil) {
		return acc
	} else {
		nm := alHead(wl)
		if ((!stringp(nm)) || alHas(seen, nm) || (!(alHas(cfgm, nm)))) {
			return xavA64ReachCfgs(alTail(wl), cfgm, seen, acc)
		} else {
			cfg := alGet(cfgm, nm)
			if (!pairp(cfg)) {
				return xavA64ReachCfgs(alTail(wl), cfgm, alPut(seen, nm, true), acc)
			} else {
				return xavA64ReachCfgs(
					append(nth(6, cfg), alTail(wl)),
					cfgm,
					alPut(seen, nm, true),
					alCons(alCons(nm, cfg), acc),
				)
			}
		}
	}
}

// Exact entry `x0..x7` live-in bitmask of `tgt` on demand over the reachable subgraph of `cfgm` (255 if absent).
func xavA64ArgMaskFor(tgt string, cfgm map[any]any) int64 {
	if (!(alHas(cfgm, tgt))) {
		return 255
	} else {
		return alNarrow[int64](alMapGetOr(xavA64ArgMasks(xavA64ReachCfgs([]any{tgt}, cfgm, map[any]any{}, nil)), tgt, 255))
	}
}

// True when function label `lbl` must name a function of the dump itself: a lifted lambda (`xfn_lam_*`, private to
// its unit behind any object prefix) or an unprefixed `xfn_*` function; only another unit's exports may be missing.
func xavAmirFnSameUnitP(lbl string) bool {
	p := xavAmirObjpfxLen(lbl)
	return (alTruthy(stringEqAt(lbl, p, "xfn_")) &&
		((p == 0) || alTruthy(stringEqAt(lbl, alWrap((p + 4)), "lam_"))))
}

// True when transfer target `lbl` is a function of the dump that reads x9 on entry: fn-entries holds the key
// newline + `lbl` (xav-a64-env-cfgs; no function label starts with a newline, and a stray key could only add checks).
// Only a function entry of the dump can carry the mark, so other labels skip building the key.
// local
func xavA64EnvFnP(lbl any, env XaiStrSet) bool {
	return (stringp(lbl) && alHas(env, lbl) && alHas(env, alCat("\n", lbl)))
}

// True when x9 of `st` still holds the closure this x9 reader was entered with (env-w EN, slot 30).
// local
func xavA64EnvEnP(st []any) bool {
	return (!((alAt(st, 30) & 288230376151711744) == 0))
}

// Why state `st` may not enter an x9 reader (xav-a64-sink-err; `self-p` a self transfer): guard, static record, then
// identity (another closure, even a guarded one, may hold fewer captured slots than the body reads).
// local
func xavA64EnvEntryWhy(st []any, selfP bool) string {
	if ((alAt(st, 11) & 512) == 0) {
		return "with an x9 that is not a guarded closure"
	} else if (!((alAt(st, 25) & 549755814400) == 0)) {
		return "with a static closure record in x9 (no captured slots)"
	} else if alTruthy(selfP) {
		return "again with an x9 other than its unmodified entry closure"
	} else {
		return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
	}
}

// Marker value in `consts` of a register holding the address of the current x9 reader's own entry (xav-a64-step-consts):
// a rt_tail_guard target only while x9 is still its unmodified entry closure (xav-a64-env-en-p).
// local
func xavA64SelfEntryMark() int64 {
	return -1152921504606846967
}

// True when `ins` may read GPR x9: as a value operand (xav-a64-gpr-val-read-mask), a memory base or index register, or
// by a direct transfer to a function of `env` that reads x9 on entry.
// local
func xavA64X9ReadP(ins []any, env XaiStrSet) bool {
	op := alHead(ins)
	return ((!((xavA64GprValReadMask(ins) & 512) == 0)) ||
		alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("ldr-x"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("ldr-s"), alSym("ldr-q"), alSym("ldur-x"), alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("ldur-s"), alSym("ldur-q"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("str-d"), alSym("str-s"), alSym("str-q"), alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("stur-d"), alSym("stur-s"), alSym("stur-q"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
				return alEqual(xavI2(ins), 9)
			case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
				return (alEqual(xavI2(ins), 9) || alEqual(xavI3(ins), 9))
			case alSym("stp-pre"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("ldp-post"), alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
				return alEqual(xavI3(ins), 9)
			case alSym("b"), alSym("bl"):
				return xavA64EnvFnP(xavI1(ins), env)
			case alSym("bcond"), alSym("cbz"), alSym("cbnz"):
				return xavA64EnvFnP(xavI2(ins), env)
			case alSym("tbz"), alSym("tbnz"):
				return xavA64EnvFnP(xavI3(ins), env)
			default:
				return nil
			}
		}()))
}

// Frame slot (x29-relative byte offset, at least -4096) a store `ins` spills x9 into (`stur-x 9 29 off`, or x9 in an
// `stp-off` pair through x29), else -1000000: a spill the same block restores untouched (xav-a64-x9-restored-p) only
// saves x9 around a call (the compiler's slow-path allocation spills) and reads no environment.
// local
func xavA64X9SpillSlot(ins []any) int64 {
	op := alHead(ins)
	if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
		alEqual(xavI1(ins), 9) &&
		alEqual(xavI2(ins), 29) &&
		alTruthy(fixnump(xavI3(ins)))) {
		return xavI3(ins)
	} else if (alEq(op, alSym("stp-off")) &&
		alEqual(xavI3(ins), 29) &&
		alTruthy(fixnump(xavI4(ins))) &&
		(!(alEqual(xavI1(ins), xavI2(ins))))) {
		if alEqual(xavI1(ins), 9) {
			return alWrap((8 * xavI4(ins)))
		} else if alEqual(xavI2(ins), 9) {
			return alWrap((alWrap((8 * xavI4(ins))) + 8))
		} else {
			return -1000000
		}
	} else {
		return -1000000
	}
}

// Frame byte range `(lo . hi)` accessed through x29 by a 64-bit or pair load/store `ins` (`nil` for any other op):
// used by xav-a64-x9-restore-idx to verify that nothing between an x9 save and its reload aliases or reads `slot`.
// local
func xavA64X29SlotRange(ins []any) any {
	op := alHead(ins)
	if ((alEq(op, alSym("ldur-x")) ||
			alEq(op, alSym("ldr-x")) ||
			alEq(op, alSym("ldur-d")) ||
			alEq(op, alSym("ldr-d")) ||
			alEq(op, alSym("stur-x")) ||
			alEq(op, alSym("str-x")) ||
			alEq(op, alSym("stur-d")) ||
			alEq(op, alSym("str-d"))) &&
		alEqual(xavI2(ins), 29) &&
		alTruthy(fixnump(xavI3(ins)))) {
		return alCons(xavI3(ins), alWrap((xavI3(ins) + 8)))
	} else if ((alEq(op, alSym("ldp-off")) ||
			alEq(op, alSym("ldp-d-off")) ||
			alEq(op, alSym("stp-off")) ||
			alEq(op, alSym("stp-d-off"))) &&
		alEqual(xavI3(ins), 29) &&
		alTruthy(fixnump(xavI4(ins)))) {
		lo := alWrap((8 * xavI4(ins)))
		return alCons(lo, alWrap((lo + 16)))
	} else {
		return nil
	}
}

// True when `ins` is any AArch64 memory load or store instruction (other than the safe x29 64-bit/pair forms checked
// separately): rejecting all other memory ops inside an x9 save/reload window blocks partial-width loads/stores and
// pre-aliased-base reads of `slot`.
// local
func xavA64AnyMemP(ins []any) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("ldr-s"), alSym("ldr-q"), alSym("ldur-x"), alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("ldur-s"), alSym("ldur-q"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("ldp-post"), alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("str-d"), alSym("str-s"), alSym("str-q"), alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("stur-d"), alSym("stur-s"), alSym("stur-q"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stp-pre"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return true
	default:
		return nil
	}
}

// Instruction index in `imap[i..e)` of the matching reload of x9 from frame slot `slot` (x29-relative), or -1 when
// not cleanly restored: rejects any overlapping x29 load/store, any other memory op (blocking partial-width and
// aliased-x29 accesses to `slot`), any x9 read, any x29 write/alias, rt_tail_guard, or control-flow op in between.
// local
func xavA64X9RestoreIdx(imap []any, i int64, e int64, slot int64, env XaiStrSet) int64 {
	if (i >= e) {
		return -1
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		rng := xavA64X29SlotRange(ins)
		lo := func() any { if pairp(rng) { return alHead(rng) }; return -1000000 }()
		hi := func() any { if pairp(rng) { return alTail(rng) }; return -1000000 }()
		if ((alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) &&
			alEqual(xavI1(ins), 9) &&
			(lo == slot)) {
			return i
		} else if (alEq(op, alSym("ldp-off")) &&
			alEqual(xavI1(ins), 9) &&
			(!(alEqual(xavI2(ins), 9))) &&
			(lo == slot)) {
			return i
		} else if (alEq(op, alSym("ldp-off")) &&
			alEqual(xavI2(ins), 9) &&
			(!(alEqual(xavI1(ins), 9))) &&
			(alWrap((lo + 8)) == slot)) {
			return i
		} else if (pairp(rng) && (lo < alWrap((slot + 8))) && (hi > slot)) {
			return -1
		} else if ((!pairp(rng)) && alTruthy(xavA64AnyMemP(ins))) {
			return -1
		} else if ((!pairp(rng)) && (!((xavA64GprValReadMask(ins) & xavBit(29)) == 0))) {
			return -1
		} else if alTruthy(xavA64X9ReadP(ins, env)) {
			return -1
		} else if (alEq(op, alSym("adr-lbl")) && alEqual(xavI1(ins), 10)) {
			return -1
		} else if ((alEq(op, alSym("b")) || alEq(op, alSym("bl"))) && alEqual(xavI1(ins), "rt_tail_guard")) {
			return -1
		} else if (!((xavA64GprWriteMask(ins) & xavBit(29)) == 0)) {
			return -1
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz"))) {
			return -1
		} else {
			return xavA64X9RestoreIdx(imap, alWrap((i + 1)), e, slot, env)
		}
	}
}

// True when instruction `ins` may matter to the x9 liveness of xav-a64-x9-blk-eff: it names register 9 or 10 in some
// operand (every explicit GPR read, write, spill and `adr-lbl x10` does), or it is a call (bl / blr clobber x9 and
// x10 implicitly) or a branch whose target may read x9. Any other instruction neither reads nor writes x9 or x10.
// local
func xavA64X9CandP(ins []any) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("b"), alSym("bl"), alSym("blr"), alSym("br"), alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
		return true
	default:
		return xavA64Names910P(alTail(ins))
	}
}

// True when some element of operand list `xs` is the register number 9 or 10.
// local
func xavA64Names910P(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (alEq(alHead(xs), 9) || alEq(alHead(xs), 10)) {
		return true
	} else {
		return xavA64Names910P(alTail(xs))
	}
}

// True when `imap[i..n)` is a pure AArch64 epilogue restore tail ending in `mov sp, x29; ldp x29, x30, [sp], #16; ret`,
// crossing shared epilogue labels `(lbl L)` and bounded local branches `(b L)` to tail-merged epilogues.
// local
func xavA64X9EpiTailP(imap []any, i int64, n int64, bmap []any, l2b XaiStrIntMap, hops int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alEq(op, alSym("mov-rr")) &&
			alEqual(xavI1(ins), 31) &&
			alEqual(xavI2(ins), 29) &&
			(alWrap((i + 2)) < n) &&
			alEqual(alAt(imap, alWrap((i + 1))), []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
			alEqual(alAt(imap, alWrap((i + 2))), []any{alSym("ret")})) {
			return true
		} else if alEq(op, alSym("lbl")) {
			return xavA64X9EpiTailP(imap, alWrap((i + 1)), n, bmap, l2b, hops)
		} else if (alEq(op, alSym("b")) && (hops > 0) && alHas(l2b, xavLblKey(xavI1(ins)))) {
			tb := alGet(l2b, xavLblKey(xavI1(ins)))
			return xavA64X9EpiTailP(imap, alHead(alAt(bmap, tb)), n, bmap, l2b, alWrap((hops - 1)))
		} else if ((alEq(op, alSym("ldp-off")) ||
				alEq(op, alSym("ldp-d-off")) ||
				alEq(op, alSym("ldur-x")) ||
				alEq(op, alSym("ldr-x")) ||
				alEq(op, alSym("ldur-d")) ||
				alEq(op, alSym("ldr-d"))) &&
			alEqual(func() any { if (alEq(op, alSym("ldp-off")) || alEq(op, alSym("ldp-d-off"))) { return xavI3(ins) }; return xavI2(ins) }(), 29)) {
			return xavA64X9EpiTailP(imap, alWrap((i + 1)), n, bmap, l2b, hops)
		} else {
			return nil
		}
	}
}

// True when `ins` is a load from x29-relative `slot` exclusively into `reg` (and not aliasing `reg` with another reg).
// local
func xavA64RegSlotReloadP(ins []any, slot int64, reg int64) bool {
	op := alHead(ins)
	if ((alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) &&
		alEqual(xavI1(ins), reg) &&
		alEqual(xavI2(ins), 29) &&
		alEqual(xavI3(ins), slot)) {
		return true
	} else if (alEq(op, alSym("ldp-off")) &&
		alEqual(xavI3(ins), 29) &&
		alTruthy(fixnump(xavI4(ins))) &&
		(!(alEqual(xavI1(ins), xavI2(ins))))) {
		return ((alEqual(xavI1(ins), reg) && (alWrap((8 * xavI4(ins))) == slot)) ||
			(alEqual(xavI2(ins), reg) && (alWrap((alWrap((8 * xavI4(ins))) + 8)) == slot)))
	} else {
		return nil
	}
}

// Base GPR index for any instruction matched by `xav-a64-any-mem-p`, or -1 for non-memory ops.
// local
func xavA64AnyMemBase(ins []any) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldp-post"), alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("stp-pre"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return xavI3(ins)
	case alSym("ldr-x"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("ldr-s"), alSym("ldr-q"), alSym("ldur-x"), alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("ldur-s"), alSym("ldur-q"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("str-d"), alSym("str-s"), alSym("str-q"), alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("stur-d"), alSym("stur-s"), alSym("stur-q"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
		return xavI2(ins)
	default:
		return -1
	}
}

// True when `imap[i..n)` never escapes `x29` or aliases `[x29 + slot]` via `sp`, only accesses `[x29 + slot]`
// via epilogue reloads into `reg`, balances any scratch `(stp-pre r1 r2 31 -2)`/`(ldp-post r1 r2 31 2)` pairs below
// `sp` (`depth` tracks push depth and must return to 0), sees at least one such epilogue reload (`seen-reload`), and
// for `reg != 9` (ISR callee-saves of `x1..x7`) never stores a multi-value count `[x28 + 216]`.
// local
func xavA64RegSlotOkP(imap []any, i int64, n int64, saveIdx int64, slot int64, reg int64, seenReload bool, depth int64, bmap []any, l2b XaiStrIntMap) bool {
	if (i >= n) {
		return (alTruthy(seenReload) && (depth == 0))
	} else if (i == saveIdx) {
		return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		rng := xavA64X29SlotRange(ins)
		if ((!(reg == 9)) &&
			(alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) &&
			alEqual(xavI2(ins), 28) &&
			alEqual(xavI3(ins), 216)) {
			return nil
		} else if (!(rng == nil)) {
			if ((alHead(rng) < alWrap((slot + 8))) && (alTail(rng) > slot)) {
				return (alTruthy(xavA64RegSlotReloadP(ins, slot, reg)) &&
					alTruthy(xavA64X9EpiTailP(imap, alWrap((i + 1)), n, bmap, l2b, 4)) &&
					alTruthy(xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, true, depth, bmap, l2b)))
			} else {
				return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
			}
		} else if alEq(op, alSym("lbl")) {
			return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
		} else if ((i < saveIdx) &&
			(alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) ||
				alEqual(ins, []any{alSym("mov-rr"), 29, 31}) ||
				((alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12")) || alEq(op, alSym("sub-ext"))) &&
					alEqual(xavI1(ins), 31) &&
					alEqual(xavI2(ins), 31)))) {
			return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
		} else if ((i > saveIdx) &&
			alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			(alWrap((i + 2)) < n) &&
			alEqual(alAt(imap, alWrap((i + 1))), []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
			alEqual(alAt(imap, alWrap((i + 2))), []any{alSym("ret")})) {
			return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
		} else if ((i > saveIdx) &&
			alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
			(i > 0) &&
			alEqual(alAt(imap, alWrap((i - 1))), []any{alSym("mov-rr"), 31, 29}) &&
			(alWrap((i + 1)) < n) &&
			alEqual(alAt(imap, alWrap((i + 1))), []any{alSym("ret")})) {
			return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
		} else if ((i > saveIdx) &&
			alEq(op, alSym("stp-pre")) &&
			alEqual(xavI3(ins), 31) &&
			alEqual(xavI4(ins), -2) &&
			(!(alEqual(xavI1(ins), 29))) &&
			(!(alEqual(xavI2(ins), 29))) &&
			(!(alEqual(xavI1(ins), 31))) &&
			(!(alEqual(xavI2(ins), 31)))) {
			return xavA64RegSlotOkP(
				imap,
				alWrap((i + 1)),
				n,
				saveIdx,
				slot,
				reg,
				seenReload,
				alWrap((depth + 1)),
				bmap,
				l2b,
			)
		} else if ((i > saveIdx) &&
			(depth > 0) &&
			alEq(op, alSym("ldp-post")) &&
			alEqual(xavI3(ins), 31) &&
			alEqual(xavI4(ins), 2) &&
			(!(alEqual(xavI1(ins), 29))) &&
			(!(alEqual(xavI2(ins), 29))) &&
			(!(alEqual(xavI1(ins), 31))) &&
			(!(alEqual(xavI2(ins), 31)))) {
			return xavA64RegSlotOkP(
				imap,
				alWrap((i + 1)),
				n,
				saveIdx,
				slot,
				reg,
				seenReload,
				alWrap((depth - 1)),
				bmap,
				l2b,
			)
		} else if (alEq(op, alSym("stp-pre")) || alEq(op, alSym("ldp-post"))) {
			return nil
		} else if alTruthy(xavA64AnyMemP(ins)) {
			b := xavA64AnyMemBase(ins)
			ix := xavA64AnyMemIdxReg(ins)
			if ((b == 29) ||
				(b == 31) ||
				(ix == 29) ||
				(!((xavA64GprValReadMask(ins) & (xavBit(29) | xavBit(31))) == 0)) ||
				(!((xavA64GprWriteMask(ins) & xavBit(29)) == 0))) {
				return nil
			} else {
				return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
			}
		} else if ((!((xavA64GprValReadMask(ins) & (xavBit(29) | xavBit(31))) == 0)) ||
			(!((xavA64GprWriteMask(ins) & xavBit(29)) == 0)) ||
			(alTruthy(func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("mov-rr"), alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("add-ext"), alSym("sub-ext"):
						return true
					default:
						return nil
					}
				}()) &&
				alEqual(xavI1(ins), 31))) {
			return nil
		} else {
			return xavA64RegSlotOkP(imap, alWrap((i + 1)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b)
		}
	}
}

// Index GPR for register-indexed AArch64 loads/stores (`ldr-r*`/`str-r*`), or -1 for all other instructions.
// local
func xavA64AnyMemIdxReg(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return xavI3(ins)
	default:
		return -1
	}
}

// x9 effect of the instructions `imap[i..e)` of a block: 1 when one may read the x9 the block was entered with
// (xav-a64-x9-read-p, or a rt_tail_guard transfer while x10 holds a same-block `adr-lbl` of an x9 reader, `x10e`),
// 2 when x9 is overwritten first, 0 when neither; a frame spill of x9 cleanly restored in the same block (or an ISR
// prologue callee-save in block 0 restored only in epilogue tails) is treated as a pass-through.
// local
func xavA64X9BlkEff(imap []any, i int64, e int64, env XaiStrSet, x10e bool, entryP bool, bmap []any, l2b XaiStrIntMap) int64 {
	if (i >= e) {
		return 0
	} else if (!(alTruthy(xavA64X9CandP(alAt(imap, i))))) {
		return xavA64X9BlkEff(imap, alWrap((i + 1)), e, env, x10e, entryP, bmap, l2b)
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		wm := xavA64GprWriteMask(ins)
		sl := xavA64X9SpillSlot(ins)
		ri := func() any { if (sl >= -4096) { return xavA64X9RestoreIdx(imap, alWrap((i + 1)), e, sl, env) }; return -1 }()
		if (ri >= 0) {
			return xavA64X9BlkEff(imap, alWrap((ri + 1)), e, env, x10e, entryP, bmap, l2b)
		} else if (alTruthy(entryP) &&
			(sl >= -4096) &&
			(sl <= -8) &&
			alTruthy(xavA64RegSlotOkP(imap, 0, alLen(imap), i, sl, 9, nil, 0, bmap, l2b))) {
			return xavA64X9BlkEff(imap, alWrap((i + 1)), e, env, x10e, nil, bmap, l2b)
		} else if (alTruthy(xavA64X9ReadP(ins, env)) ||
			(alTruthy(x10e) &&
				(alEq(op, alSym("b")) || alEq(op, alSym("bl"))) &&
				alEqual(xavI1(ins), "rt_tail_guard"))) {
			return 1
		} else if (!((wm & 512) == 0)) {
			return 2
		} else {
			return xavA64X9BlkEff(
				imap,
				alWrap((i + 1)),
				e,
				env,
				func() any {
					if (alEq(op, alSym("adr-lbl")) && alEqual(xavI1(ins), 10)) {
						return xavA64EnvFnP(xavI2(ins), env)
					} else if (!((wm & 1024) == 0)) {
						return nil
					} else {
						return x10e
					}
				}(),
				entryP,
				bmap,
				l2b,
			)
		}
	}
}

// CFG successors of block `b` (of `nb`, `bmap` holding `(s . e)` ranges) for the x9 liveness pre-pass: its local branch
// targets and fallthrough, the jump-table arms after a `br` (xav-a64-br-arms; a `br` outside a verified dispatch
// leaves the function), and the address-taken blocks `addr` (catch handlers, entered by the unwinder from any throw point).
// local
func xavA64X9Succs(imap []any, bmap []any, b int64, nb int64, l2b XaiStrIntMap, addr []any, jt []any) []any {
	ins := alAt(imap, alWrap((alTail(alAt(bmap, b)) - 1)))
	op := alHead(ins)
	tl := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("b"):
			return xavI1(ins)
		case alSym("bcond"), alSym("cbz"), alSym("cbnz"):
			return xavI2(ins)
		case alSym("tbz"), alSym("tbnz"):
			return xavI3(ins)
		default:
			return nil
		}
	}()
	tb := func() any { if ((!(tl == nil)) && alHas(l2b, xavLblKey(tl))) { return []any{alGet(l2b, xavLblKey(tl))} }; return nil }()
	fall := func() any { if (alWrap((b + 1)) < nb) { return []any{alWrap((b + 1))} }; return nil }()
	return append(
		addr,
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("b"):
				return tb
			case alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
				return append(tb, fall)
			case alSym("br"):
				return xavA64BrArms(imap, alHead(alAt(bmap, b)), alWrap((alTail(alAt(bmap, b)) - 1)), jt)
			case alSym("ret"), alSym("brk"):
				return nil
			default:
				return fall
			}
		}(),
	)
}

// Successor blocks of the `br` at `imap[i0]` (its block starts at `s`) under the arms `jt` (xav-a64-jt-blks): a
// dispatch through table T (xav-a64-match-jtbl-br; xav-a64-verify-fn proves its index inside T's span) reaches only
// T's own arms, and any other `br` keeps every arm of every table.
// local
func xavA64BrArms(imap []any, s int64, i0 int64, jt []any) []any {
	r := xavI1(alAt(imap, i0))
	if (!alTruthy(fixnump(r))) {
		return alAt(jt, 0)
	} else {
		isJt, tlbl, _ := xavA64MatchJtblBr(imap, s, i0, r)
		if (alTruthy(isJt) && alHas(alAt(jt, 1), tlbl)) {
			return alNarrow[[]any](alGet(alAt(jt, 1), tlbl))
		} else {
			return alAt(jt, 0)
		}
	}
}

// Arm blocks of the function's jump-table metadata `jtbls` (`(xjtbl_* lbl ...)` lists) as `#(all by)`: `all` those of
// every table and `by` each table label's own (the union over repeated metadata entries of one label).
// local
func xavA64JtBlks(jtbls any, l2b XaiStrIntMap, all []any, by any) []any {
	if (!pairp(jtbls)) {
		return []any{all, by}
	} else {
		tb := alHead(jtbls)
		bs := func() any {
			if pairp(tb) {
				return xavListFold(
					func(a []any, l any) []any {
						if alHas(l2b, xavLblKey(l)) {
							return alCons(alGet(l2b, xavLblKey(l)), a)
						} else {
							return a
						}
					},
					nil,
					alTail(tb),
				)
			} else {
				return nil
			}
		}()
		return xavA64JtBlks(
			alTail(jtbls),
			l2b,
			append(bs, all),
			func() any { if (pairp(tb) && stringp(alHead(tb))) { return alPut(by, alHead(tb), append(bs, alMapGetOr(by, alHead(tb), nil))) }; return by }(),
		)
	}
}

// One backward pass of the x9 liveness of a function: the blocks from `b` down to 0 joining `live` (a set), returning
// `(values live changed)`.
// local
func xavA64X9Pass(cfg []any, b int64, env XaiStrSet, live XaiIntSet, changed bool) (XaiIntSet, bool) {
	if (b < 0) {
		return live, changed
	} else {
		imap := nth(0, cfg)
		bmap := nth(1, cfg)
		nb := nth(2, cfg)
		l2b := nth(3, cfg)
		addr := nth(4, cfg)
		jt := nth(5, cfg)
		eff := func() any {
			if alHas(live, b) {
				return 3
			} else {
				return xavA64X9BlkEff(
					imap,
					alHead(alAt(bmap, b)),
					alTail(alAt(bmap, b)),
					env,
					nil,
					(b == 0),
					bmap,
					l2b,
				)
			}
		}()
		on := alOr(
			(eff == 1),
			func() any {
				return alAnd(
					(eff == 0),
					func() any {
						return xavListFold(
							func(acc bool, sb int64) bool {
								return (alTruthy(acc) || alHas(live, sb))
							},
							nil,
							xavA64X9Succs(imap, bmap, b, nb, l2b, addr, jt),
						)
					},
				)
			},
		)
		if ((!(eff == 3)) && alTruthy(on)) {
			return xavA64X9Pass(cfg, alWrap((b - 1)), env, alPut(live, b, true), true)
		} else {
			return xavA64X9Pass(cfg, alWrap((b - 1)), env, live, changed)
		}
	}
}

// True when the function of `cfg` (xav-a64-x9-cfg) may read the x9 it was entered with on some path (backward passes
// until no block changes; a pass budget `k` that runs out answers t, fail closed).
// local
func xavA64X9LiveInP(cfg []any, env XaiStrSet, live XaiIntSet, k int64) bool {
	nlive, ch := xavA64X9Pass(cfg, alWrap((nth(2, cfg) - 1)), env, live, nil)
	if alHas(nlive, 0) {
		return true
	} else if (!alTruthy(ch)) {
		return nil
	} else if (k > 0) {
		return xavA64X9LiveInP(cfg, env, nlive, alWrap((k - 1)))
	} else {
		return true
	}
}

// Liveness CFG `(imap bmap nb l2b addr jt tgts llbls scl)` of the function entry `fe`, or nil when it is malformed or
// fails the operand pre-check (xav-a64-verify-fn rejects it then); `tgts` the labels its transfers and `adr-lbl`s name
// and `scl` the static closure records its `adr-lbl`s name (xav-a64-addr-tgts), and the whole CFG is reused by
// xav-a64-verify-fn instead of indexing the function twice.
// local
func xavA64X9Cfg(fe any, strictP bool) []any {
	if (!(pairp(fe) && (xavListLen(fe) >= 5) && stringp(nth(0, fe)) && pairp(nth(4, fe)))) {
		return nil
	} else {
		insts := nth(4, fe)
		imap := alApply(vec, insts)
		n := alLen(imap)
		if (!(alEqual(xavA64PrecheckLoop(imap, 0, n, nil, nth(0, fe), strictP), ""))) {
			return nil
		} else {
			ix := xavA64IndexLoop(insts, 0, 0, 0, nil, nil, map[any]any{}, map[any]any{})
			bmap := alApply(vec, nth(0, ix))
			l2b := nth(1, ix)
			addr, tgts, scl := xavA64AddrTgts(imap, 0, n, l2b, nth(0, fe), nil, nil, nil)
			return []any{
				imap,
				bmap,
				alLen(bmap),
				l2b,
				addr,
				xavA64JtBlks(
					func() any { if (xavListLen(fe) >= 6) { return nth(5, fe) }; return nil }(),
					l2b,
					nil,
					map[any]any{},
				),
				tgts,
				nth(2, ix),
				reverse(scl),
			}
		}
	}
}

// One walk over `imap[i..n)` (function `fn`): (values addr tgts scl), `addr` the blocks of the local labels that
// `adr-lbl` / `adr-lbl-add` take the address of (catch handlers, xav-a64-x9-succs), `tgts` the labels other than `fn`
// that the transfers (b, bl, b.cond, cbz/cbnz, tbz/tbnz) and `adr-lbl`s name: the functions whose x9 summary can change
// this function's (its callees and rt_tail_guard targets), and the references that give a function a verified caller
// (xav-a64-env-roots), and `scl` the static closure records (`xclo_*` / `xclo:*`) the `adr-lbl`s name (xav-sclo-roots)
// and the indexes of the transfers to rt_alloc_clo (xav-a64-alloc-roots).
// local
func xavA64AddrTgts(imap []any, i int64, n int64, l2b XaiStrIntMap, fn string, addr []any, tgts []any, scl []any) (any, any, any) {
	if (i >= n) {
		return addr, tgts, scl
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		l := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("b"), alSym("bl"):
				return xavI1(ins)
			case alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("adr-lbl"), alSym("adr-lbl-add"):
				return xavI2(ins)
			case alSym("tbz"), alSym("tbnz"):
				return xavI3(ins)
			default:
				return nil
			}
		}()
		adr := (alEq(op, alSym("adr-lbl")) || alEq(op, alSym("adr-lbl-add")))
		return xavA64AddrTgts(
			imap,
			alWrap((i + 1)),
			n,
			l2b,
			fn,
			func() any { if (alTruthy(adr) && alHas(l2b, xavLblKey(l))) { return alCons(alGet(l2b, xavLblKey(l)), addr) }; return addr }(),
			func() any { if (stringp(l) && (!(alEqual(l, fn)))) { return alCons(l, tgts) }; return tgts }(),
			func() any {
				if (alTruthy(adr) && stringp(l) && (stringFind(l, "xclo", 0) >= 0)) {
					return alCons(l, scl)
				} else if ((!alTruthy(adr)) && alEqual(l, "rt_alloc_clo")) {
					return alCons(i, scl)
				} else {
					return scl
				}
			}(),
		)
	}
}

// True when some label of `ts` is in `fresh` (the functions the previous round marked).
// local
func xavA64AnyFreshP(ts []any, fresh XaiStrSet) bool {
	if (ts == nil) {
		return nil
	} else if alHas(fresh, alHead(ts)) {
		return true
	} else {
		return xavA64AnyFreshP(alTail(ts), fresh)
	}
}

// One round of the inter-procedural x9 summary: mark in `env` (xav-a64-env-fn-p) every function of `cfgs` (`(name . cfg)` pairs)
// that reads x9 on entry, transfers to such a function included; `(values env added)`. Only the first round (`fresh`
// nil) evaluates every function: a later one re-evaluates only a function naming one that the previous round added
// (`fresh`), since nothing else its liveness reads has changed.
// local
func xavA64EnvRound(cfgs []any, env XaiStrSet, fresh any, added XaiStrSet) (XaiStrSet, XaiStrSet) {
	if (cfgs == nil) {
		return env, added
	} else {
		nm := alHead(alHead(cfgs))
		cfg := alTail(alHead(cfgs))
		if ((cfg == nil) ||
			alTruthy(xavA64EnvFnP(nm, env)) ||
			((!(fresh == nil)) && (!(alTruthy(xavA64AnyFreshP(nth(6, cfg), fresh))))) ||
			(!(alTruthy(xavA64X9LiveInP(cfg, env, map[any]any{}, alWrap((nth(2, cfg) + 2))))))) {
			return xavA64EnvRound(alTail(cfgs), env, fresh, added)
		} else {
			return xavA64EnvRound(alTail(cfgs), alPut(env, alCat("\n", nm), true), fresh, alPut(added, nm, true))
		}
	}
}

// First round of the inter-procedural x9 summary fused with building the liveness CFGs, so each function's code is
// walked while it is still cache-hot: (values cfgs env added), `cfgs` the `(name . cfg)` pairs (xav-a64-x9-cfg) of the
// dump functions `fents`, `env` the function entries with every function found to read x9 on entry marked
// (xav-a64-env-fn-p, as in xav-a64-env-round), and `added` the functions this round marked.
func xavA64EnvCfgs(fents any, env XaiStrSet, strictP bool) ([]any, XaiStrSet, XaiStrSet) {
	return xavA64EnvCfgsLoop(
		func() any { if pairp(fents) { return fents }; return nil }(),
		nil,
		env,
		map[any]any{},
		strictP,
	)
}

// Loop of xav-a64-env-cfgs over the remaining entries `fents`.
// local
func xavA64EnvCfgsLoop(fents []any, cfgs []any, env XaiStrSet, added XaiStrSet, strictP bool) ([]any, XaiStrSet, XaiStrSet) {
	if (!pairp(fents)) {
		return cfgs, env, added
	} else {
		fe := alHead(fents)
		nm := func() any { if pairp(fe) { return alHead(fe) }; return nil }()
		cfg := xavA64X9Cfg(fe, strictP)
		if (pairp(cfg) &&
			stringp(nm) &&
			(!(alTruthy(xavA64EnvFnP(nm, env)))) &&
			alTruthy(xavA64X9LiveInP(cfg, env, map[any]any{}, alWrap((nth(2, cfg) + 2))))) {
			return xavA64EnvCfgsLoop(
				alTail(fents),
				alCons(alCons(nm, cfg), cfgs),
				alPut(env, alCat("\n", nm), true),
				alPut(added, nm, true),
				strictP,
			)
		} else {
			return xavA64EnvCfgsLoop(alTail(fents), alCons(alCons(nm, cfg), cfgs), env, added, strictP)
		}
	}
}

// Environment readers of an AArch64 dump with no verified producer (xav-env-ungrounded over the liveness CFGs `cfgs`,
// whose targets are the labels each function transfers to or takes the address of; `env` the x9 readers of
// xav-a64-env-fix-rounds), value t, plus the functions whose `adr-lbl` / `adr-lbl-add` name a refused static closure
// record (xav-sclo-roots over each CFG's `scl`, value its diagnostic), as on x86-64.
func xavA64EnvRoots(cfgs []any, env XaiStrSet, strictP bool) map[any]any {
	adjl := xavListFold(
		func(acc []any, c any) []any {
			return alCons(alCons(alHead(c), func() any { if pairp(alTail(c)) { return nth(6, alTail(c)) }; return nil }()), acc)
		},
		nil,
		cfgs,
	)
	refs := xavListFold(
		func(acc []any, c any) []any {
			if (pairp(alTail(c)) && pairp(nth(8, alTail(c)))) {
				return alCons(alCons(alHead(c), nth(8, alTail(c))), acc)
			} else {
				return acc
			}
		},
		nil,
		cfgs,
	)
	readers := xavListFold(
		func(acc XaiStrSet, c any) XaiStrSet {
			if alTruthy(xavA64EnvFnP(alHead(c), env)) {
				return alNarrow[XaiStrSet](alPut(acc, alHead(c), true))
			} else {
				return acc
			}
		},
		map[any]any{},
		cfgs,
	)
	return xavScloRoots(refs, nil, env, readers, "x9", strictP, xavEnvUngrounded(adjl, readers))
}

// Function entries `env` marked (xav-a64-env-fn-p) for each function of `cfgs` that reads x9 (its closure
// environment) on entry, a least fixed point over direct and tail transfers: after the first round (xav-a64-env-cfgs),
// iterate xav-a64-env-round from the functions `fresh` the previous round added until a round adds none or `k` rounds
// ran. A function that loads through or computes from its entry x9 is found in the first round; a summary that has not
// converged can only miss functions that merely forward x9 to a reader, whose own forwarding transfer then fails
// xav-a64-sink-err, so it never accepts more.
func xavA64EnvFixRounds(cfgs []any, env XaiStrSet, fresh any, k int64) XaiStrSet {
	env2, added := xavA64EnvRound(cfgs, env, fresh, map[any]any{})
	if ((alLen(added) > 0) && (k > 0)) {
		return xavA64EnvFixRounds(cfgs, env2, added, alWrap((k - 1)))
	} else {
		return env2
	}
}

// Scan one `mir-nhr` function's instruction list for IPRA eligibility and local written caller-saved GPR mask:
// returns `(values w0 deps)` with `w0 = -1` if disqualified.
// local
func xavAmirIpraScanInsts(insts []any, idx int64, blkStart int64, imap any, l2b XaiStrIntMap, mirNhr XaiStrIntMap, jtbls any, w0 int64, deps []any) (int64, []any) {
	if (insts == nil) {
		return w0, deps
	} else if (!pairp(alHead(insts))) {
		return -1, nil
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		nextBs := func() any { if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 21) || (op == 60)) { return alWrap((idx + 1)) }; return blkStart }()
		_, _, xrm, xwm := xavAmirRwMasks(ins)
		if ((op == 53) ||
			(op == 54) ||
			(op == 55) ||
			(op == 243) ||
			(op == 244) ||
			(op == 59) ||
			(op == 70) ||
			(op == 71) ||
			(op == 103) ||
			(op == 104) ||
			(op == 105) ||
			(op == 150) ||
			(op == 177) ||
			(op == 178) ||
			(op == 180) ||
			(!((xrm | xwm) == 0))) {
			return -1, nil
		} else if (op == 60) {
			tlbl := func() any { if (pairp(jtbls) && (!(imap == nil))) { return xavAmirJtblFindMov(imap, blkStart, alWrap((idx - 1)), xavI1(ins), 3) }; return nil }()
			if ((!(tlbl == nil)) && alTruthy(xavAmirJtblMetaLocalP(jtbls, tlbl, l2b))) {
				return xavAmirIpraScanInsts(
					alTail(insts),
					alWrap((idx + 1)),
					nextBs,
					imap,
					l2b,
					mirNhr,
					jtbls,
					w0,
					deps,
				)
			} else {
				return -1, nil
			}
		} else if ((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9)) {
			tgt := func() any { if ((op == 5) || (op == 6)) { return xavI2(ins) }; return xavI1(ins) }()
			if ((!(op == 9)) && alHas(l2b, xavLblKey(tgt))) {
				return xavAmirIpraScanInsts(
					alTail(insts),
					alWrap((idx + 1)),
					nextBs,
					imap,
					l2b,
					mirNhr,
					jtbls,
					w0,
					deps,
				)
			} else if (stringp(tgt) && alTruthy(xavAmirIpraNoreturnP(tgt))) {
				return xavAmirIpraScanInsts(
					alTail(insts),
					alWrap((idx + 1)),
					nextBs,
					imap,
					l2b,
					mirNhr,
					jtbls,
					w0,
					deps,
				)
			} else if (stringp(tgt) && alHas(mirNhr, tgt)) {
				return xavAmirIpraScanInsts(
					alTail(insts),
					alWrap((idx + 1)),
					nextBs,
					imap,
					l2b,
					mirNhr,
					jtbls,
					w0,
					alCons(tgt, deps),
				)
			} else {
				return -1, nil
			}
		} else {
			iw := (xavGprWriteSuperset(ins) & 4039)
			return xavAmirIpraScanInsts(
				alTail(insts),
				alWrap((idx + 1)),
				nextBs,
				imap,
				l2b,
				mirNhr,
				jtbls,
				(w0 | iw),
				deps,
			)
		}
	}
}

// Collect optimistic IPRA candidates (`wmap`: fn -> local caller-saved write mask) and callee edges across `fents`.
// local
func xavAmirIpraInit(fents []any, mirNhr XaiStrIntMap, icache map[any]any, wmap XaiStrIntMap, edges []any) (XaiStrIntMap, []any) {
	if (fents == nil) {
		return wmap, edges
	} else {
		fe := alHead(fents)
		flen := func() any { if pairp(fe) { return xavListLen(fe) }; return -1 }()
		nm := func() any { if (flen >= 5) { return alStr(nth(0, fe)) }; return nil }()
		if ((nm == nil) || (!(alHas(mirNhr, nm))) || (icache == nil) || (!(alHas(icache, nm)))) {
			return xavAmirIpraInit(alTail(fents), mirNhr, icache, wmap, edges)
		} else {
			ix := alGet(icache, nm)
			imap := nth(1, ix)
			l2b := nth(4, ix)
			jtbls := func() any { if (flen == 6) { return nth(5, fe) }; return nil }()
			w0, deps := xavAmirIpraScanInsts(nth(4, fe), 0, 0, imap, l2b, mirNhr, jtbls, 0, nil)
			if (w0 < 0) {
				return xavAmirIpraInit(alTail(fents), mirNhr, icache, wmap, edges)
			} else {
				return xavAmirIpraInit(
					alTail(fents),
					mirNhr,
					icache,
					alPut(wmap, nm, w0),
					func() any { if (deps == nil) { return edges }; return alCons(alCons(nm, deps), edges) }(),
				)
			}
		}
	}
}

// True when every callee target in `ds` remains in IPRA map `wmap`.
// local
func xavAmirIpraDepsOkP(ds []any, wmap XaiStrIntMap) bool {
	if (ds == nil) {
		return true
	} else if (!(alHas(wmap, alHead(ds)))) {
		return nil
	} else {
		return xavAmirIpraDepsOkP(alTail(ds), wmap)
	}
}

// One GFP eligibility pruning pass over IPRA callee edges: drops any function calling a disqualified callee.
// local
func xavAmirIpraPrunePass(edges []any, wmap XaiStrIntMap, keep []any, chg bool) (XaiStrIntMap, []any, bool) {
	if (edges == nil) {
		return wmap, keep, chg
	} else {
		e := alHead(edges)
		nm := alHead(e)
		if (!(alHas(wmap, nm))) {
			return xavAmirIpraPrunePass(alTail(edges), wmap, keep, chg)
		} else if alTruthy(xavAmirIpraDepsOkP(alTail(e), wmap)) {
			return xavAmirIpraPrunePass(alTail(edges), wmap, alCons(e, keep), chg)
		} else {
			return xavAmirIpraPrunePass(alTail(edges), alDel(wmap, nm), keep, true)
		}
	}
}

// Iterate IPRA GFP pruning until all surviving functions call only surviving IPRA functions.
// local
func xavAmirIpraPruneFix(edges []any, wmap XaiStrIntMap) (XaiStrIntMap, []any) {
	w2, k2, chg := xavAmirIpraPrunePass(edges, wmap, nil, nil)
	if alTruthy(chg) {
		return xavAmirIpraPruneFix(k2, w2)
	} else {
		return w2, k2
	}
}

// Bitwise OR of `wmap[t]` over all callee labels `ds`.
// local
func xavAmirIpraUnionDeps(ds []any, wmap XaiStrIntMap, acc int64) int64 {
	if (ds == nil) {
		return acc
	} else {
		return xavAmirIpraUnionDeps(alTail(ds), wmap, (acc | alMapGetOr(wmap, alHead(ds), 4039)))
	}
}

// One LFP pass propagating transitive caller-saved GPR write masks across surviving IPRA edges.
// local
func xavAmirIpraLfpPass(edges []any, wmap XaiStrIntMap, chg bool) (XaiStrIntMap, bool) {
	if (edges == nil) {
		return wmap, chg
	} else {
		e := alHead(edges)
		nm := alHead(e)
		ov := alMapGetOr(wmap, nm, 4039)
		nv := xavAmirIpraUnionDeps(alTail(e), wmap, ov)
		if (nv == ov) {
			return xavAmirIpraLfpPass(alTail(edges), wmap, chg)
		} else {
			return xavAmirIpraLfpPass(alTail(edges), alPut(wmap, nm, nv), true)
		}
	}
}

// Iterate IPRA LFP write-mask propagation to convergence, failing closed to empty map if the step cap expires.
// local
func xavAmirIpraLfpFix(edges []any, wmap XaiStrIntMap, steps int64) XaiStrIntMap {
	if (steps <= 0) {
		return map[any]any{}
	} else {
		w2, chg := xavAmirIpraLfpPass(edges, wmap, nil)
		if alTruthy(chg) {
			return xavAmirIpraLfpFix(edges, w2, alWrap((steps - 1)))
		} else {
			return w2
		}
	}
}

// Independently compute per-function conservative caller-saved GPR clobber masks (`0..4039`) for closed `no-tc`
// integer-only `mir-nhr` functions in `fents` (rt-tbls slot 13).
func xavAmirComputeIpra(fents []any, mirNhr XaiStrIntMap, icache map[any]any) XaiStrIntMap {
	if ((fents == nil) || (alLen(mirNhr) == 0)) {
		return map[any]any{}
	} else {
		w0, edges0 := xavAmirIpraInit(fents, mirNhr, icache, map[any]any{}, nil)
		if (edges0 == nil) {
			return w0
		} else {
			w1, edges1 := xavAmirIpraPruneFix(edges0, w0)
			if (edges1 == nil) {
				return w1
			} else {
				return xavAmirIpraLfpFix(edges1, w1, alWrap((2 + alWrap((16 * alLen(w1))))))
			}
		}
	}
}

// True when TC byte span `[lo, hi)` overlaps any user-writable data TC slot (`extra-argc` 200, `mv-count` 216,
// `mv-roots` [232, 264), `extra-args` [512, 8704), or FFI scratch [70016, 70064)).
func xavA64TcWrOverlapP(lo int64, hi int64) bool {
	return (((lo < 208) && (hi > 200)) ||
		((lo < 224) && (hi > 216)) ||
		((lo < 264) && (hi > 232)) ||
		((lo < 8704) && (hi > 512)) ||
		((lo < 70064) && (hi > 70016)))
}

// True when TC word map `tcf` holds static-label taint in any writable TC slot (or callee sentinel `-16`).
func xavA64TcfHasSaP(tcf XaiIntIntMap) bool {
	return ((alLen(tcf) > 0) &&
		(alHas(tcf, -16) ||
			alTruthy(alMapFold(func(acc bool, k int64, v int64) bool {
				return (alTruthy(acc) || ((k >= 0) && (!((v & 2) == 0))))
			}, nil, tcf))))
}

// Format diagnostic when static-label-tainted input mask `hit` (bits 0..7 GPR, bit 8 FP, bit 9 TC) enters `who`.
func xavA64SaSinkMsg(hit int64, who string, fnName string, idx int64) string {
	return alCat(fnName, "@", alStr(idx), ": forbidden static code/data label address passed in ", func() any {
		if (!((hit & 255) == 0)) {
			return alCat("x", alStr(xavA64FirstBit((hit & 255), 0)))
		} else if (!((hit & 256) == 0)) {
			return "fp"
		} else {
			return "tc"
		}
	}(), " to ", who, " (stores through parameter)")
}

// Clear clean-overwrite bit 16 on every key in `tcf` when a callee sets sentinel `-16` (`tc-out`).
func xavA64TcfClrOvr(tcf XaiIntIntMap) XaiIntIntMap {
	if (alLen(tcf) == 0) {
		return tcf
	} else {
		return alMapFold(func(m XaiIntIntMap, k int64, v int64) XaiIntIntMap {
			if ((v & 16) == 0) {
				return m
			} else {
				nv := (v & 15)
				if (nv == 0) {
					return alNarrow[XaiIntIntMap](alDel(m, k))
				} else {
					return alNarrow[XaiIntIntMap](alPut(m, k, nv))
				}
			}
		}, tcf, tcf)
	}
}

// Join two packed TC-read masks `a` and `b`: bitwise OR on bits 0..50 and `max` on the 8-bit `hi-n` slot count (bits 51..58).
func xavA64SaTrOr(a int64, b int64) int64 {
	ha := (alShr(a, 51) & 255)
	hb := (alShr(b, 51) & 255)
	hm := func() any { if (ha > hb) { return ha }; return hb }()
	return (((a & 2251799813685247) | (b & 2251799813685247)) | alWrap(alShl(hm, 51)))
}

// True when `tcf` has static-label taint on any high TC extra-arg slot `k` in `[k, end)` (`[512+8*k]`).
// local
func xavA64TcfHitsHiP(tcf XaiIntIntMap, k int64, end int64) bool {
	if (k >= end) {
		return nil
	} else {
		lo := alWrap((512 + alWrap((k * 8))))
		v := alMapGetOr(tcf, lo, 0)
		if ((!((v & 2) == 0)) || (alHas(tcf, -16) && ((v & 16) == 0))) {
			return true
		} else {
			return xavA64TcfHitsHiP(tcf, alWrap((k + 1)), end)
		}
	}
}

// True when `tcf` has static-label taint on any TC slot read by mask `tcrd` (bits 0..31 = `[512+8k]`, bit 32 = wildcard,
// bits 51..58 = high slots `32..32+hi-n-1`); respects bit 16 clean overwrites performed after a callee set sentinel `-16`.
func xavA64TcfHitsRdP(tcf XaiIntIntMap, tcrd int64) bool {
	hn := (alShr(tcrd, 51) & 255)
	if ((tcrd == 0) || (alLen(tcf) == 0)) {
		return nil
	} else if (!((tcrd & 4294967296) == 0)) {
		return xavA64TcfHasSaP(tcf)
	} else if ((hn > 0) && alTruthy(xavA64TcfHitsHiP(tcf, 32, alWrap((32 + hn))))) {
		return true
	} else {
		lo32 := (tcrd & 4294967295)
		if (lo32 == 0) {
			return nil
		} else {
			k := xavA64FirstBit(lo32, 0)
			lo := alWrap((512 + alWrap((k * 8))))
			v := alMapGetOr(tcf, lo, 0)
			if ((!((v & 2) == 0)) || (alHas(tcf, -16) && ((v & 16) == 0))) {
				return true
			} else {
				return xavA64TcfHitsRdP(tcf, (lo32 & alWrap((lo32 - 1))))
			}
		}
	}
}

// Read the 12-bit provenance mask of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 regs per word).
// Extract 12-bit provenance of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 lanes per word) via balanced split.
func xavA64PGet(r int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64) int64 {
	if (r < 15) {
		if (r < 5) {
			if ((r < 0) || (p0 == 0)) {
				return 0
			} else {
				return (alShr(p0, alWrap((r * 12))) & 4095)
			}
		} else if (r < 10) {
			if (p1 == 0) {
				return 0
			} else {
				return (alShr(p1, alWrap((alWrap((r - 5)) * 12))) & 4095)
			}
		} else {
			if (p2 == 0) {
				return 0
			} else {
				return (alShr(p2, alWrap((alWrap((r - 10)) * 12))) & 4095)
			}
		}
	} else if (r < 20) {
		if (p3 == 0) {
			return 0
		} else {
			return (alShr(p3, alWrap((alWrap((r - 15)) * 12))) & 4095)
		}
	} else if (r < 25) {
		if (p4 == 0) {
			return 0
		} else {
			return (alShr(p4, alWrap((alWrap((r - 20)) * 12))) & 4095)
		}
	} else if (r < 30) {
		if (p5 == 0) {
			return 0
		} else {
			return (alShr(p5, alWrap((alWrap((r - 25)) * 12))) & 4095)
		}
	} else {
		return 0
	}
}

// Replace 12-bit slot `idx` (0..4) in packed 60-bit word `w` with `v`.
func xavA64PPutW(w int64, idx int64, v int64) int64 {
	sh := alWrap((idx * 12))
	clr := (alWrap(alShl(4095, sh)) ^ 1152921504606846975)
	return ((w & clr) | alWrap(alShl((v & 4095), sh)))
}

// Return updated `(p0..p5)` with GPR `r` (0..29) set to 12-bit provenance `v`.
func xavA64PSet(r int64, v int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64) (int64, int64, int64, int64, int64, int64) {
	if ((r < 0) || (r >= 30)) {
		return p0, p1, p2, p3, p4, p5
	} else if (r < 5) {
		return xavA64PPutW(p0, r, v), p1, p2, p3, p4, p5
	} else if (r < 10) {
		return p0, xavA64PPutW(p1, alWrap((r - 5)), v), p2, p3, p4, p5
	} else if (r < 15) {
		return p0, p1, xavA64PPutW(p2, alWrap((r - 10)), v), p3, p4, p5
	} else if (r < 20) {
		return p0, p1, p2, xavA64PPutW(p3, alWrap((r - 15)), v), p4, p5
	} else if (r < 25) {
		return p0, p1, p2, p3, xavA64PPutW(p4, alWrap((r - 20)), v), p5
	} else {
		return p0, p1, p2, p3, p4, xavA64PPutW(p5, alWrap((r - 25)), v)
	}
}

// Union of 12-bit provenances across all GPRs set in 30-bit mask `rm`.
func xavA64PReadMask(rm int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, acc int64) int64 {
	if (rm == 0) {
		return acc
	} else {
		r := xavA64FirstBit(rm, 0)
		return xavA64PReadMask(
			(rm & alWrap((rm - 1))),
			p0,
			p1,
			p2,
			p3,
			p4,
			p5,
			(acc | xavA64PGet(r, p0, p1, p2, p3, p4, p5)),
		)
	}
}

// Write 12-bit provenance `v` into every GPR set in 30-bit mask `wm`.
func xavA64PSetMask(wm int64, v int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64) (int64, int64, int64, int64, int64, int64) {
	if (wm == 0) {
		return p0, p1, p2, p3, p4, p5
	} else {
		r := xavA64FirstBit(wm, 0)
		q0, q1, q2, q3, q4, q5 := xavA64PSet(r, v, p0, p1, p2, p3, p4, p5)
		return xavA64PSetMask((wm & alWrap((wm - 1))), v, q0, q1, q2, q3, q4, q5)
	}
}

// Read 12-bit provenance of FP register `d` (0..31) from `(fp0, fp1, fph)`.
func xavA64FpGet(d int64, fp0 int64, fp1 int64, fph int64) int64 {
	if ((d < 0) || (d >= 32)) {
		return 0
	} else if (d < 5) {
		return (alShr(fp0, alWrap((d * 12))) & 4095)
	} else if (d < 8) {
		return (alShr(fp1, alWrap((alWrap((d - 5)) * 12))) & 4095)
	} else if (d < 16) {
		return (alShr(fp1, 48) & 4095)
	} else {
		return (func() any { if ((fph & xavBit(alWrap((d - 16)))) == 0) { return 0 }; return (alShr(fp1, 36) & 4095) }() | func() any { if ((fph & xavBit(d)) == 0) { return 0 }; return 256 }())
	}
}

// Union of 12-bit provenances across all FP registers set in 32-bit mask `fm`.
func xavA64FpReadMask(fm int64, fp0 int64, fp1 int64, fph int64, acc int64) int64 {
	if (fm == 0) {
		return acc
	} else {
		d := xavA64FirstBit(fm, 0)
		return xavA64FpReadMask((fm & alWrap((fm - 1))), fp0, fp1, fph, (acc | xavA64FpGet(d, fp0, fp1, fph)))
	}
}

// Write 12-bit provenance `v` into FP register `d` (0..31) in `(fp0, fp1, fph)`.
func xavA64FpSet(d int64, v int64, fp0 int64, fp1 int64, fph int64) (int64, int64, int64) {
	if ((d < 0) || (d >= 32)) {
		return fp0, fp1, fph
	} else if (d < 5) {
		return xavA64PPutW(fp0, d, v), fp1, fph
	} else if (d < 8) {
		return fp0, xavA64PPutW(fp1, alWrap((d - 5)), v), fph
	} else if (d < 16) {
		return fp0, (fp1 | alWrap(alShl((v & 4095), 48))), fph
	} else {
		gb := xavBit(alWrap((d - 16)))
		ib := xavBit(d)
		h0 := (fph & (ib ^ 4294967295))
		if (v == 0) {
			return fp0, fp1, (h0 & (gb ^ 4294967295))
		} else {
			return fp0, (fp1 | alWrap(alShl((v & 4095), 36))), (h0 | gb)
		}
	}
}

// Write 12-bit provenance `v` into every FP register set in 32-bit mask `dm`.
func xavA64FpSetMask(dm int64, v int64, fp0 int64, fp1 int64, fph int64) (int64, int64, int64) {
	if (dm == 0) {
		return fp0, fp1, fph
	} else {
		d := xavA64FirstBit(dm, 0)
		q0, q1, qh := xavA64FpSet(d, v, fp0, fp1, fph)
		return xavA64FpSetMask((dm & alWrap((dm - 1))), v, q0, q1, qh)
	}
}

// Union of all caller-saved FP provenances (`d0..d7` and active `d16..d31`) for passing `fp-in` into a callee.
func xavA64FpCallerUnion(fp0 int64, fp1 int64, fph int64) int64 {
	return ((fp0 & 4095) | ((alShr(fp0, 12) & 4095) | ((alShr(fp0, 24) & 4095) | ((alShr(fp0, 36) & 4095) | ((alShr(fp0, 48) & 4095) | ((fp1 & 4095) | ((alShr(fp1, 12) & 4095) | ((alShr(fp1, 24) & 4095) | (func() any { if ((fph & 65535) == 0) { return 0 }; return (alShr(fp1, 36) & 4095) }() | func() any { if (alShr(fph, 16) == 0) { return 0 }; return 256 }())))))))))
}

// Apply a 10-bit callee input dependency mask `dep` to caller's current `(p0, p1, afp, atc)` -> 12-bit provenance.
func xavA64SaApplyDep(dep int64, p0 int64, p1 int64, afp int64, atc int64) int64 {
	if (dep == 0) {
		return 0
	} else {
		return ((func() any { if ((dep & 1) == 0) { return 0 }; return (p0 & 4095) }() | (func() any { if ((dep & 2) == 0) { return 0 }; return (alShr(p0, 12) & 4095) }() | (func() any { if ((dep & 4) == 0) { return 0 }; return (alShr(p0, 24) & 4095) }() | (func() any { if ((dep & 8) == 0) { return 0 }; return (alShr(p0, 36) & 4095) }() | func() any { if ((dep & 16) == 0) { return 0 }; return (alShr(p0, 48) & 4095) }())))) | (func() any { if ((dep & 32) == 0) { return 0 }; return (p1 & 4095) }() | (func() any { if ((dep & 64) == 0) { return 0 }; return (alShr(p1, 12) & 4095) }() | (func() any { if ((dep & 128) == 0) { return 0 }; return (alShr(p1, 24) & 4095) }() | (func() any { if ((dep & 256) == 0) { return 0 }; return afp }() | func() any { if ((dep & 512) == 0) { return 0 }; return atc }())))))
	}
}

// Union of 12-bit provenances in `x29`-slot map `sp-sa` whose 8-byte word overlaps `[lo, lo + w)`, plus `sp-unk`.
func xavA64SaStkRead(spSa any, spUnk int64, lo int64, w int64) int64 {
	if (spSa == nil) {
		return spUnk
	} else {
		hi := alWrap((lo + w))
		return alMapFold(func(acc int64, k int64, v int64) int64 {
			if ((k < hi) && (alWrap((k + 8)) > lo)) {
				return (acc | v)
			} else {
				return acc
			}
		}, spUnk, spSa)
	}
}

// Union of all 12-bit provenances stored anywhere in `sp-sa` plus `sp-unk` (for unknown-offset `sp`/`spm` loads).
func xavA64SaStkAll(spSa any, spUnk int64) int64 {
	if (spSa == nil) {
		return spUnk
	} else {
		return alMapFold(func(acc int64, _k any, v int64) int64 {
			return (acc | v)
		}, spUnk, spSa)
	}
}

// Update one exact 8-byte `x29` stack slot `lo` in `sp-sa` to 12-bit provenance `v` (dropping 0 entries).
func xavA64SaStkPut(spSa any, lo int64, v int64) any {
	if (v == 0) {
		if ((!(spSa == nil)) && alHas(spSa, lo)) {
			m1 := alDel(spSa, lo)
			if (alLen(m1) == 0) {
				return nil
			} else {
				return m1
			}
		} else {
			return spSa
		}
	} else if (spSa == nil) {
		return alPut(map[any]any{}, lo, v)
	} else {
		return alPut(spSa, lo, v)
	}
}

// Join two `x29`-slot provenance maps by pointwise bitwise OR of 12-bit masks.
func xavA64SaStkJoin(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else if alEq(a, b) {
		return a
	} else {
		return alMapFold(func(acc map[any]any, k int64, v int64) map[any]any {
			ov := alMapGetOr(acc, k, 0)
			if ((ov | v) == ov) {
				return acc
			} else {
				return alNarrow[map[any]any](alPut(acc, k, (ov | v)))
			}
		}, a, b)
	}
}

// Exact equality of two `x29`-slot provenance maps.
func xavA64SaStkEqP(a any, b any) bool {
	if alEq(a, b) {
		return true
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else if (!(alLen(a) == alLen(b))) {
		return nil
	} else {
		return alMapFold(func(acc bool, k int64, v int64) bool {
			return (alTruthy(acc) && (alMapGetOr(b, k, -1) == v))
		}, true, a)
	}
}

// Accumulate a single 12-bit provenance `v` for return GPR lane `r` (0..7) into `(gen, g0, g1)`.
func xavA64SaAccGpr(r int64, v int64, gen int64, g0 int64, g1 int64) (int64, int64, int64) {
	if (v == 0) {
		return gen, g0, g1
	} else {
		ng := func() any { if ((v & 1024) == 0) { return gen }; return (gen | xavBit(r)) }()
		d := ((v & 1023) | func() any { if ((v & 2048) == 0) { return 0 }; return 512 }())
		if (r < 4) {
			return ng, (g0 | alWrap(alShl(d, alWrap((r * 10))))), g1
		} else {
			return ng, g0, (g1 | alWrap(alShl(d, alWrap((alWrap((r - 4)) * 10)))))
		}
	}
}

// Accumulate a single 12-bit provenance `v` for return FP lane `d` (0..7) into `(gen, f0, f1)`.
func xavA64SaAccFp(d int64, v int64, gen int64, f0 int64, f1 int64) (int64, int64, int64) {
	if (v == 0) {
		return gen, f0, f1
	} else {
		ng := func() any { if ((v & 1024) == 0) { return gen }; return (gen | xavBit(alWrap((d + 8)))) }()
		dep := ((v & 1023) | func() any { if ((v & 2048) == 0) { return 0 }; return 512 }())
		if (d < 4) {
			return ng, (f0 | alWrap(alShl(dep, alWrap((d * 10))))), f1
		} else {
			return ng, f0, (f1 | alWrap(alShl(dep, alWrap((alWrap((d - 4)) * 10)))))
		}
	}
}

// Union of all 12-bit provenances written to TC slots in `tc` (`nil` or `(cons tc-map tc-unk)`).
func xavA64SaTcOut(tc any) int64 {
	if (tc == nil) {
		return 0
	} else {
		return alMapFold(func(acc int64, _k any, v int64) int64 {
			return (acc | v)
		}, alTail(tc), alHead(tc))
	}
}

// Convert TC read `[lo, lo + w)` to a 33-bit read mask (bits 0..31 = exact 8B slots `[512..768)`, bit 32 = any other);
// `[216, 224)` (`mv-count`) is tracked lazily via provenance bit 11 (`2048`) and promotes to bit 32 only if it reaches
// a store, call argument, or return.
func xavA64SaTcRdBit(lo int64, w int64) int64 {
	if (!(alTruthy(xavA64TcWrOverlapP(lo, alWrap((lo + w)))))) {
		return 0
	} else if ((lo == 216) && (w == 8)) {
		return 0
	} else if ((w == 8) && (lo >= 512) && (lo < 768) && ((lo & 7) == 0)) {
		return xavBit(alShr(alWrap((lo - 512)), 3))
	} else if ((w == 8) && (lo >= 768) && (lo < 2808) && ((lo & 7) == 0)) {
		return alWrap(alShl(alWrap((alShr(alWrap((lo - 512)), 3) - 31)), 51))
	} else {
		return 4294967296
	}
}

// Fold high TC extra-arg slots `k` in `[k, end)` (`lo = 512 + 8*k >= 768`) against caller TC state `tc`.
// local
func xavA64SaTcArgHi(tc any, k int64, end int64, accV int64, accR int64) (int64, int64) {
	if (k >= end) {
		return accV, accR
	} else {
		lo := alWrap((512 + alWrap((k * 8))))
		if ((!(tc == nil)) && alHas(alHead(tc), lo)) {
			return xavA64SaTcArgHi(tc, alWrap((k + 1)), end, (accV | (alGet(alHead(tc), lo) | alTail(tc))), accR)
		} else {
			return xavA64SaTcArgHi(
				tc,
				alWrap((k + 1)),
				end,
				(accV | (512 | func() any { if (tc == nil) { return 0 }; return alTail(tc) }())),
				xavA64SaTrOr(accR, alWrap(alShl(alWrap((k - 31)), 51))),
			)
		}
	}
}

// Compute `(values atc pass-tcrd)` for a callee reading TC slot mask `tcrd` under caller TC state `tc`: slots
// overwritten in `tc` pass their stored provenance (not `tc-in`), while unwritten slots pass `512` (or exact slot bit
// `1 << k` when `tc-probe` is set for `k < 8`) and propagate upward.
func xavA64SaTcArgFor(tc any, tcrd int64, accV int64, accR int64, tcProbe int64) (int64, int64) {
	hn := (alShr(tcrd, 51) & 255)
	if (tcrd == 0) {
		return accV, accR
	} else if (!((tcrd & 4294967296) == 0)) {
		return (accV | (512 | xavA64SaTcOut(tc))), xavA64SaTrOr(accR, 4294967296)
	} else if (hn > 0) {
		av1, ar1 := xavA64SaTcArgHi(tc, 32, alWrap((32 + hn)), accV, accR)
		return xavA64SaTcArgFor(tc, (tcrd & 4294967295), av1, ar1, tcProbe)
	} else {
		k := xavA64FirstBit(tcrd, 0)
		lo := alWrap((512 + alWrap((k * 8))))
		rest := (tcrd & alWrap((tcrd - 1)))
		ib := func() any {
			if ((tcProbe == 1) && (k < 8)) {
				return xavBit(k)
			} else if ((tcProbe == 2) && (k >= 8) && (k < 16)) {
				return xavBit(alWrap((k - 8)))
			} else {
				return 512
			}
		}()
		if ((!(tc == nil)) && alHas(alHead(tc), lo)) {
			return xavA64SaTcArgFor(tc, rest, (accV | (alGet(alHead(tc), lo) | alTail(tc))), accR, tcProbe)
		} else {
			return xavA64SaTcArgFor(
				tc,
				rest,
				(accV | (ib | func() any { if (tc == nil) { return 0 }; return alTail(tc) }())),
				xavA64SaTrOr(accR, xavBit(k)),
				tcProbe,
			)
		}
	}
}

// Read `(values prov rd-bit)` for TC bytes `[lo, lo + w)` under `tc`: overwritten exact slots yield their stored
// provenance and `rd-bit = 0`, `[216, 224)` yields lazy bit 11 (`2048`), and other untouched writable slots yield `512`
// (or exact slot bit `1 << (k - 8*(tc-probe - 1))` when `tc-probe` is `1` for `0..7` or `2` for `8..15`).
func xavA64SaTcReadInfo(tc any, lo int64, w int64, tcProbe int64) (int64, int64) {
	isMv := ((lo == 216) && (w == 8))
	inEa := xavA64TcWrOverlapP(lo, alWrap((lo + w)))
	inBit := func() any {
		if alTruthy(isMv) {
			return 2048
		} else if ((tcProbe == 1) && (w == 8) && (lo >= 512) && (lo < 576) && ((lo & 7) == 0)) {
			return xavBit(alShr(alWrap((lo - 512)), 3))
		} else if ((tcProbe == 2) && (w == 8) && (lo >= 576) && (lo < 640) && ((lo & 7) == 0)) {
			return xavBit(alWrap((alShr(alWrap((lo - 512)), 3) - 8)))
		} else if alTruthy(inEa) {
			return 512
		} else {
			return 0
		}
	}()
	if (tc == nil) {
		if (inBit == 0) {
			return 0, 0
		} else {
			return inBit, xavA64SaTcRdBit(lo, w)
		}
	} else if ((w == 8) && alHas(alHead(tc), lo)) {
		return (alGet(alHead(tc), lo) | alTail(tc)), 0
	} else {
		return (inBit | alTail(tc)), func() any { if (inBit == 0) { return 0 }; return xavA64SaTcRdBit(lo, w) }()
	}
}

// Record an exact 8-byte TC extra-arg store at `lo` with provenance `v` (preserving 0 to clear `tc-in` at `lo`).
func xavA64SaTcPut(tc any, lo int64, v int64) any {
	if (tc == nil) {
		return alCons(alPut(map[any]any{}, lo, v), 0)
	} else {
		return alCons(alPut(alHead(tc), lo, v), alTail(tc))
	}
}

// Record an unknown-offset or callee-returned TC taint `v` into `tc`.
func xavA64SaTcOrUnk(tc any, v int64) any {
	if (v == 0) {
		return tc
	} else if (tc == nil) {
		return alCons(map[any]any{}, v)
	} else {
		return alCons(alHead(tc), (alTail(tc) | v))
	}
}

// Sound join of two TC state representations `a` and `b` (an extra-arg slot overwritten on only one edge keeps `512`).
func xavA64SaTcJoin(a any, b any) any {
	if alEq(a, b) {
		return a
	} else if (a == nil) {
		return alCons(alMapFold(func(m map[any]any, k int64, v int64) map[any]any {
			return alNarrow[map[any]any](alPut(m, k, (v | 512)))
		}, map[any]any{}, alHead(b)), alTail(b))
	} else if (b == nil) {
		return alCons(alMapFold(func(m map[any]any, k int64, v int64) map[any]any {
			return alNarrow[map[any]any](alPut(m, k, (v | 512)))
		}, map[any]any{}, alHead(a)), alTail(a))
	} else {
		ma := alHead(a)
		mb := alHead(b)
		m1 := alMapFold(func(m map[any]any, k int64, va int64) map[any]any {
			return alNarrow[map[any]any](alPut(m, k, (va | func() any { if alHas(mb, k) { return alGet(mb, k) }; return 512 }())))
		}, map[any]any{}, ma)
		m2 := alMapFold(func(m map[any]any, k int64, vb int64) map[any]any {
			if alHas(m, k) {
				return m
			} else {
				return alNarrow[map[any]any](alPut(m, k, (vb | 512)))
			}
		}, m1, mb)
		return alCons(m2, (alTail(a) | alTail(b)))
	}
}

// Exact equality of two TC state representations `a` and `b`.
func xavA64SaTcEqP(a any, b any) bool {
	if alEq(a, b) {
		return true
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else if (!(alTail(a) == alTail(b))) {
		return nil
	} else {
		return xavA64SaStkEqP(alHead(a), alHead(b))
	}
}

// Flat-lattice join for `err-k` (slot 6 of 7-vec summary): `-281474976710658` = empty (no tainted-`x1` return yet),
// any 48-bit constant (`xav-a64-k48-p`) = single proven `x0` discriminant, `-281474976710657` = multiple/unknown.
func xavA64SaErrkJoin(a int64, b int64) int64 {
	if (a == -281474976710658) {
		return b
	} else if (b == -281474976710658) {
		return a
	} else if (a == b) {
		return a
	} else {
		return -281474976710657
	}
}

// Update tracked exact 48-bit `x0` constant `x0k` (`-281474976710657` = unknown) across `movz`/`movk` on `x0`.
func xavA64SaStepX0k(op AlSym, ins []any, x0k int64) int64 {
	if (!(alEqual(xavI1(ins), 0))) {
		return x0k
	} else if (alEq(op, alSym("movz")) && (xavI3(ins) <= 2)) {
		return alWrap(alShl(xavI2(ins), alWrap((xavI3(ins) * 16))))
	} else if (alEq(op, alSym("movk")) && alTruthy(xavA64K48P(x0k)) && (xavI3(ins) <= 2)) {
		hw := xavI3(ins)
		lo := (x0k & 281474976710655)
		nlo := ((lo & (alWrap(alShl(65535, alWrap((hw * 16)))) ^ 281474976710655)) | alWrap(alShl(xavI2(ins), alWrap((hw * 16)))))
		if (x0k < 0) {
			return alWrap((nlo - 281474976710656))
		} else {
			return nlo
		}
	} else {
		return -281474976710657
	}
}

